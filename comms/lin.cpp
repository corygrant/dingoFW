#include "lin.h"
#include "lin_proto.h"
#include "port.h"
#include "config.h"
#include "config_handler.h"
#include "lin_input.h"
#include "lin_outputs.h"
#include <cstring>

#define LIN_RX_ACTIVE_MS 500 // LinRxIsActive() window
#define LIN_IDLE_MS 10       // Schedule pause when no frame is enabled

extern DeviceConfig stConfig;
extern LinInput linIn[NUM_LIN_INPUTS];

float fLinFrameOk[NUM_LIN_FRAMES];
float fLinFrameCount[NUM_LIN_FRAMES];
static volatile uint32_t nLastRxTime;
static MUTEX_DECL(busMutex); // Held for each bus transfer, LinSleep() takes it for good

static void SendBreak()
{
    LIN_UART.usart->RQR = USART_RQR_SBKRQ;

    // Break is 13 bits (~680us). Its echo is a framing error, handled by the
    // driver's idle receive before the frame's receive below is armed.
    while (LIN_UART.usart->ISR & USART_ISR_SBKF)
        chThdSleepMicroseconds(10);
}

// One frame on the bus. The transceiver echoes everything we send, so a single
// receive collects sync + PID (+ our data) and then any slave response.
// Our own bytes are compared on the way back (bit errors), a response is checksum checked.
static bool Transfer(const Config_LinFrame &f, uint8_t *pData)
{
    uint8_t nPid = LinPid(f.nId);
    bool bPublish = f.eDirection == LinDirection::Publish;

    uint8_t aTx[11]; // Sync, PID, up to 8 data, checksum
    uint8_t aRx[11];
    size_t nFrame = 2 + f.nLength + 1;
    size_t nTx = bPublish ? nFrame : 2;
    size_t nRx = nFrame;

    aTx[0] = 0x55;
    aTx[1] = nPid;
    if (bPublish)
    {
        memcpy(&aTx[2], pData, f.nLength);
        aTx[2 + f.nLength] = LinCalcChecksum(nPid, pData, f.nLength, f.eChecksum);
    }

    SendBreak();

    // First echo byte arrives ~520us after the send starts, so the receive is armed in time
    uartStartSend(&LIN_UART, nTx, aTx);
    msg_t msg = uartReceiveTimeout(&LIN_UART, &nRx, aRx, chTimeUS2I(LinFrameMaxUs(f.nLength)) + 1);

    if (msg != MSG_OK)
    {
        uartStopSend(&LIN_UART); // Timeout (no slave response) or line error
        return false;
    }

    if (memcmp(aRx, aTx, nTx) != 0)
        return false;

    if (!bPublish)
    {
        if (aRx[2 + f.nLength] != LinCalcChecksum(nPid, &aRx[2], f.nLength, f.eChecksum))
            return false;
        memcpy(pData, &aRx[2], f.nLength);
    }

    return true;
}

// Master schedule: enabled schedule entries in table order, each given its delay.
// A frame may be in several entries.
static THD_WORKING_AREA(waLinThread, 1024);
static THD_FUNCTION(LinThread, arg)
{
    (void)arg;
    chRegSetThreadName("lin_master");

    static_assert(NUM_LIN_FRAMES <= 32, "nSent is a 32-bit mask");

    while (true)
    {
        uint32_t nSent = 0; // Frames sent this cycle

        for (uint8_t nEntry = 0; nEntry < NUM_LIN_SCHEDULE_ENTRIES; nEntry++)
        {
            systime_t tStart = chVTGetSystemTime();
            uint8_t aData[8] = {0};

            // Config is only read under its lock, the bus transfer runs without it
            LockConfig();
            Config_LinScheduleEntry e = stConfig.stLinSchedule[nEntry];
            bool bValid = LinScheduleEntryValid(stConfig.stLinFrame, NUM_LIN_FRAMES, e);
            uint8_t nFrame = e.nFrame;
            Config_LinFrame f = bValid ? stConfig.stLinFrame[nFrame] : Config_LinFrame{};
            if (bValid)
            {
                // Alive counter: stepped before encoding so this send carries the new value
                fLinFrameCount[nFrame] = LinNextCount((uint8_t)fLinFrameCount[nFrame], f.nCounterMax);
                if (f.eDirection == LinDirection::Publish)
                    LinOutputs::Encode(nFrame, aData);
            }
            UnlockConfig();

            if (!bValid)
                continue;
            nSent |= 1UL << nFrame;

            chMtxLock(&busMutex);
            bool bOk = Transfer(f, aData);
            chMtxUnlock(&busMutex);

            if (bOk && (f.eDirection == LinDirection::Subscribe))
            {
                LockConfig();
                for (uint8_t i = 0; i < NUM_LIN_INPUTS; i++)
                    linIn[i].CheckMsg(nFrame, aData);
                UnlockConfig();

                nLastRxTime = SYS_TIME;
            }
            fLinFrameOk[nFrame] = bOk;

            uint16_t nSlot = e.nDelay;
            if (nSlot < LinMinSlotMs(f.nLength))
                nSlot = LinMinSlotMs(f.nLength);
            chThdSleepUntilWindowed(tStart, tStart + chTimeMS2I(nSlot));
        }

        // Disabled or unscheduled frames don't keep a stale OK
        for (uint8_t i = 0; i < NUM_LIN_FRAMES; i++)
            if (!(nSent & (1UL << i)))
                fLinFrameOk[i] = 0;

        if (!nSent)
            chThdSleepMilliseconds(LIN_IDLE_MS);
    }
}

bool LinRxIsActive(void)
{
    return (SYS_TIME - nLastRxTime) < LIN_RX_ACTIVE_MS;
}

// Stops the schedule after the frame in progress, sends the go-to-sleep command
// and puts the transceiver to sleep. Never undone: wake from stop mode resets the MCU.
void LinSleep(void)
{
    chMtxLock(&busMutex);

    // LIN 2.x go-to-sleep: master request 0x3C, byte 0 = 0x00, rest 0xFF, classic checksum.
    // Transfer() returns once the echo is back, so the frame is fully on the bus before the UART stops.
    static const Config_LinFrame stGoToSleep = {true, LIN_DIAG_ID_MASTER, LinDirection::Publish, 8,
                                                LinChecksum::Classic, 0, 0};
    uint8_t aData[8] = {0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    Transfer(stGoToSleep, aData);

    uartStop(&LIN_UART);
    palClearLine(LINE_LIN_STANDBY); // TJA1029T to sleep
}

void InitLin(void)
{
    nLastRxTime = SYS_TIME - LIN_RX_ACTIVE_MS;
    
    palSetLine(LINE_LIN_STANDBY); // TJA1029T to normal mode

    uartStart(&LIN_UART, &lin_config);

    chThdCreateStatic(waLinThread, sizeof(waLinThread), NORMALPRIO, LinThread, nullptr);
}
