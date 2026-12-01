#include "msg.h"
#include "can_frame.h"
#include "config.h"
#include "status.h"
#include "device.h"
#include "lin.h"
#include "lin_input.h"


uint8_t nHeartbeat = 0;

/*
stMsg.frame.data8[3] = (GetFlasherVal(3) << 3) + (GetFlasherVal(2) << 2) +
                           (GetFlasherVal(1) << 1) + GetFlasherVal(0);
*/
CANTxMsg TxMsg0()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 0 ()
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 0);
    stMsg.frame.DLC = 8; // Bytes to send
    stMsg.frame.data8[0] = 0;
    stMsg.frame.data8[1] = 0;
    stMsg.frame.data8[2] = 0;
    stMsg.frame.data8[3] = 0;
    stMsg.frame.data8[4] = 0;
    stMsg.frame.data8[5] = 0;
    stMsg.frame.data8[6] = 0;
    stMsg.frame.data8[7] = nHeartbeat;

    nHeartbeat++; // Increment heartbeat for each msg sent

    stMsg.bSend = true; // Always send this message

    return stMsg;
}

CANTxMsg TxMsg1()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 1 ()
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 1);
    stMsg.frame.DLC = 8; // Bytes to send
    
    stMsg.bSend = GetAnyCanInEnable() || GetAnyVirtInEnable();

    return stMsg;
}

CANTxMsg TxMsg2()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 2 ()
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 2);
    stMsg.frame.DLC = 8; // Bytes to send
    
    stMsg.bSend = GetAnyCanInEnable() || GetAnyVirtInEnable();

    return stMsg;
}

CANTxMsg TxMsg3()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 3 (CAN Inputs and Virtual Inputs)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 3);
    stMsg.frame.DLC = 8; // Bytes to send
    stMsg.frame.data32[0] = GetCanInOutputs();
    stMsg.frame.data32[1] = GetVirtIns();

    stMsg.bSend = GetAnyCanInEnable() || GetAnyVirtInEnable();

    return stMsg;
}

CANTxMsg TxMsg4()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 4 (Counters and Conditions)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 4);
    stMsg.frame.DLC = 8; // Bytes to send
    stMsg.frame.data8[0] = (uint8_t)GetCounterVal(0);
    stMsg.frame.data8[1] = (uint8_t)GetCounterVal(1);
    stMsg.frame.data8[2] = (uint8_t)GetCounterVal(2);
    stMsg.frame.data8[3] = (uint8_t)GetCounterVal(3);
    stMsg.frame.data32[1] = GetConditions();

    stMsg.bSend = GetAnyCounterEnable() || GetAnyConditionEnable();

    return stMsg;
}

CANTxMsg TxMsg5()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 5 (CAN Input Values 1-2)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 5);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(0), 0, 32, GetCanInFactor(0), GetCanInOffset(0));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(1), 32, 32, GetCanInFactor(1), GetCanInOffset(1));

    stMsg.bSend = GetCanInEnable(0) || GetCanInEnable(1);

    return stMsg;
}

CANTxMsg TxMsg6()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 6 (CAN Input Values 3-4)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 6);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(2), 0, 32, GetCanInFactor(2), GetCanInOffset(2));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(3), 32, 32, GetCanInFactor(3), GetCanInOffset(3));

    stMsg.bSend = GetCanInEnable(2) || GetCanInEnable(3);

    return stMsg;
}

CANTxMsg TxMsg7()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 7 (CAN Input Values 5-6)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 7);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(4), 0, 32, GetCanInFactor(4), GetCanInOffset(4));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(5), 32, 32, GetCanInFactor(5), GetCanInOffset(5));

    stMsg.bSend = GetCanInEnable(4) || GetCanInEnable(5);

    return stMsg;
}

CANTxMsg TxMsg8()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 8 (CAN Input Values 7-8)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 8);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(6), 0, 32, GetCanInFactor(6), GetCanInOffset(6));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(7), 32, 32, GetCanInFactor(7), GetCanInOffset(7));

    stMsg.bSend = GetCanInEnable(6) || GetCanInEnable(7);

    return stMsg;
}

CANTxMsg TxMsg9()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 9 ()
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 9);
    stMsg.frame.DLC = 8; // Bytes to send
    
    stMsg.bSend = GetAnyCanInEnable() || GetAnyVirtInEnable();

    return stMsg;
}

CANTxMsg TxMsg10()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 10 ()
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 10);
    stMsg.frame.DLC = 8; // Bytes to send
    
    stMsg.bSend = GetAnyCanInEnable() || GetAnyVirtInEnable();

    return stMsg;
}

CANTxMsg TxMsg11()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 11 (CAN Input Values 9-10)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 11);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(8), 0, 32, GetCanInFactor(8), GetCanInOffset(8));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(9), 32, 32, GetCanInFactor(9), GetCanInOffset(9));

    stMsg.bSend = GetCanInEnable(8) || GetCanInEnable(9);

    return stMsg;
}

CANTxMsg TxMsg12()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 12 (CAN Input Values 11-12)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 12);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(10), 0, 32, GetCanInFactor(10), GetCanInOffset(10));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(11), 32, 32, GetCanInFactor(11), GetCanInOffset(11));

    stMsg.bSend = GetCanInEnable(10) || GetCanInEnable(11);

    return stMsg;
}

CANTxMsg TxMsg13()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 13 (CAN Input Values 13-14)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 13);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(12), 0, 32, GetCanInFactor(12), GetCanInOffset(12));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(13), 32, 32, GetCanInFactor(13), GetCanInOffset(13));

    stMsg.bSend = GetCanInEnable(12) || GetCanInEnable(13);

    return stMsg;
}

CANTxMsg TxMsg14()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 14 (CAN Input Values 15-16)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 14);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(14), 0, 32, GetCanInFactor(14), GetCanInOffset(14));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(15), 32, 32, GetCanInFactor(15), GetCanInOffset(15));

    stMsg.bSend = GetCanInEnable(14) || GetCanInEnable(15);

    return stMsg;
}

CANTxMsg TxMsg15()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 15 (CAN Input Values 17-18)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 15);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(16), 0, 32, GetCanInFactor(16), GetCanInOffset(16));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(17), 32, 32, GetCanInFactor(17), GetCanInOffset(17));

    stMsg.bSend = GetCanInEnable(16) || GetCanInEnable(17);

    return stMsg;
}

CANTxMsg TxMsg16()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 16 (CAN Input Values 19-20)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 16);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(18), 0, 32, GetCanInFactor(18), GetCanInOffset(18));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(19), 32, 32, GetCanInFactor(19), GetCanInOffset(19));

    stMsg.bSend = GetCanInEnable(18) || GetCanInEnable(19);

    return stMsg;
}

CANTxMsg TxMsg17()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 17 (CAN Input Values 21-22)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 17);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(20), 0, 32, GetCanInFactor(20), GetCanInOffset(20));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(21), 32, 32, GetCanInFactor(21), GetCanInOffset(21));

    stMsg.bSend = GetCanInEnable(20) || GetCanInEnable(21);

    return stMsg;
}

CANTxMsg TxMsg18()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 18 (CAN Input Values 23-24)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 18);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(22), 0, 32, GetCanInFactor(22), GetCanInOffset(22));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(23), 32, 32, GetCanInFactor(23), GetCanInOffset(23));

    stMsg.bSend = GetCanInEnable(22) || GetCanInEnable(23);

    return stMsg;
}

CANTxMsg TxMsg19()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 19 (CAN Input Values 25-26)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 19);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(24), 0, 32, GetCanInFactor(24), GetCanInOffset(24));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(25), 32, 32, GetCanInFactor(25), GetCanInOffset(25));

    stMsg.bSend = GetCanInEnable(24) || GetCanInEnable(25);

    return stMsg;
}

CANTxMsg TxMsg20()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 20 (CAN Input Values 27-28)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 20);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(26), 0, 32, GetCanInFactor(26), GetCanInOffset(26));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(27), 32, 32, GetCanInFactor(27), GetCanInOffset(27));

    stMsg.bSend = GetCanInEnable(26) || GetCanInEnable(27);

    return stMsg;
}

CANTxMsg TxMsg21()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 21 (CAN Input Values 29-30)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 21);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(28), 0, 32, GetCanInFactor(28), GetCanInOffset(28));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(29), 32, 32, GetCanInFactor(29), GetCanInOffset(29));

    stMsg.bSend = GetCanInEnable(28) || GetCanInEnable(29);

    return stMsg;
}

CANTxMsg TxMsg22()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 22 (CAN Input Values 31-32)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 22);
    stMsg.frame.DLC = 8; // Bytes to send
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(30), 0, 32, GetCanInFactor(30), GetCanInOffset(30));
    Dbc::EncodeFloat(stMsg.frame.data8, GetCanInVal(31), 32, 32, GetCanInFactor(31), GetCanInOffset(31));

    stMsg.bSend = GetCanInEnable(30) || GetCanInEnable(31);

    return stMsg;
}

CANTxMsg TxMsg27()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 27 (Timer outputs and running states)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 27);
    stMsg.frame.DLC = 8;
    stMsg.frame.data8[0] = GetTimerOutputs();
    stMsg.frame.data8[1] = GetTimersRunning();
    stMsg.frame.data16[1] = 0;
    stMsg.frame.data32[1] = 0;

    stMsg.bSend = GetAnyTimerEnable();

    return stMsg;
}

CANTxMsg TxMsg28()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 28 (Timer 1-4 Elapsed, 10ms units)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 28);
    stMsg.frame.DLC = 8;
    stMsg.frame.data16[0] = GetTimerElapsed(0);
    stMsg.frame.data16[1] = GetTimerElapsed(1);
    stMsg.frame.data16[2] = GetTimerElapsed(2);
    stMsg.frame.data16[3] = GetTimerElapsed(3);

    stMsg.bSend = GetAnyTimerEnable();

    return stMsg;
}

CANTxMsg TxMsg29()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 29 (Timer 5-8 Elapsed, 10ms units)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 29);
    stMsg.frame.DLC = 8;
    stMsg.frame.data16[0] = GetTimerElapsed(4);
    stMsg.frame.data16[1] = GetTimerElapsed(5);
    stMsg.frame.data16[2] = GetTimerElapsed(6);
    stMsg.frame.data16[3] = GetTimerElapsed(7);

    stMsg.bSend = GetAnyTimerEnable();

    return stMsg;
}

CANTxMsg TxMsg30()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 30 (Math Block 1-2 Values, x1000)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 30);
    stMsg.frame.DLC = 8;
    stMsg.frame.data32[0] = (int32_t)(GetMathVal(0) * 1000.0f);
    stMsg.frame.data32[1] = (int32_t)(GetMathVal(1) * 1000.0f);

    stMsg.bSend = GetMathEnable(0) || GetMathEnable(1);

    return stMsg;
}

CANTxMsg TxMsg31()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 31 (Math Block 3-4 Values, x1000)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 31);
    stMsg.frame.DLC = 8;
    stMsg.frame.data32[0] = (int32_t)(GetMathVal(2) * 1000.0f);
    stMsg.frame.data32[1] = (int32_t)(GetMathVal(3) * 1000.0f);

    stMsg.bSend = GetMathEnable(2) || GetMathEnable(3);

    return stMsg;
}

CANTxMsg TxMsg32()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 32 (Math Block 5-6 Values, x1000)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 32);
    stMsg.frame.DLC = 8;
    stMsg.frame.data32[0] = (int32_t)(GetMathVal(4) * 1000.0f);
    stMsg.frame.data32[1] = (int32_t)(GetMathVal(5) * 1000.0f);

    stMsg.bSend = GetMathEnable(4) || GetMathEnable(5);

    return stMsg;
}

CANTxMsg TxMsg33()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 33 (Math Block 7-8 Values, x1000)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 33);
    stMsg.frame.DLC = 8;
    stMsg.frame.data32[0] = (int32_t)(GetMathVal(6) * 1000.0f);
    stMsg.frame.data32[1] = (int32_t)(GetMathVal(7) * 1000.0f);

    stMsg.bSend = GetMathEnable(6) || GetMathEnable(7);

    return stMsg;
}

//=======================================================
// LIN (Msg 34-50)
//=======================================================
extern LinInput linIn[NUM_LIN_INPUTS];

// Values are written by the LIN thread, read them once per message
static inline float VolatileRead(const float &value) { return *const_cast<const volatile float *>(&value); }

static bool LinInEnabled(uint8_t n) { return stConfig.stLinInput[n].bEnabled; }

CANTxMsg TxMsg34()
{
    CANTxMsg stMsg;
    //=======================================================
    // Build Msg 34 (LIN input states, LIN frame OK flags)
    //=======================================================
    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 34);
    stMsg.frame.DLC = 8;

    uint32_t nStates = 0;
    bool bAny = false;
    for (uint8_t i = 0; i < NUM_LIN_INPUTS; i++)
    {
        nStates |= ((uint32_t)VolatileRead(linIn[i].fOutput) & 0x01) << i;
        bAny |= LinInEnabled(i);
    }

    uint16_t nFramesOk = 0;
    for (uint8_t i = 0; i < NUM_LIN_FRAMES; i++)
    {
        nFramesOk |= ((uint16_t)VolatileRead(fLinFrameOk[i]) & 0x01) << i;
        bAny |= stConfig.stLinFrame[i].bEnabled;
    }

    stMsg.frame.data32[0] = nStates;
    stMsg.frame.data16[2] = nFramesOk;
    stMsg.frame.data16[3] = 0;

    stMsg.bSend = bAny;

    return stMsg;
}

// Msg 35-50: LIN input values in pairs, x1000 like the math blocks.
// Only sent while one of the pair is enabled, so unused inputs add nothing to the TX burst.
template <uint8_t nPair>
CANTxMsg TxLinValues()
{
    CANTxMsg stMsg;
    const uint8_t a = nPair * 2, b = nPair * 2 + 1;

    CanSetId(stMsg.frame, stConfig.stDevice.nBaseId + CYCLIC_TX_OFFSET + 35 + nPair);
    stMsg.frame.DLC = 8;
    stMsg.frame.data32[0] = (int32_t)(VolatileRead(linIn[a].fVal) * 1000.0f);
    stMsg.frame.data32[1] = (int32_t)(VolatileRead(linIn[b].fVal) * 1000.0f);

    stMsg.bSend = LinInEnabled(a) || LinInEnabled(b);

    return stMsg;
}

template CANTxMsg TxLinValues<0>();  template CANTxMsg TxLinValues<1>();
template CANTxMsg TxLinValues<2>();  template CANTxMsg TxLinValues<3>();
template CANTxMsg TxLinValues<4>();  template CANTxMsg TxLinValues<5>();
template CANTxMsg TxLinValues<6>();  template CANTxMsg TxLinValues<7>();
template CANTxMsg TxLinValues<8>();  template CANTxMsg TxLinValues<9>();
template CANTxMsg TxLinValues<10>(); template CANTxMsg TxLinValues<11>();
template CANTxMsg TxLinValues<12>(); template CANTxMsg TxLinValues<13>();
template CANTxMsg TxLinValues<14>(); template CANTxMsg TxLinValues<15>();
