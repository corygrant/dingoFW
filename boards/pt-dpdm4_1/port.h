#pragma once

#include "hal.h"
#include "enums.h"

#define DEVICE_TYPE 2

#define PROCESS_STACK 0x1000

#define HAS_SE_LEDS TRUE
#define HAS_OTHER_LEDS FALSE
#define HAS_ADC TRUE
#define HAS_USB TRUE
#define HAS_I2C1 TRUE
#define HAS_I2C2 FALSE
#define HAS_EXT_TEMP_SENSOR TRUE
#define HAS_EXT_MEMORY TRUE
#define EXT_MEMORY_I2C I2CD1
#define HAS_BATT_VOLT_SENSE TRUE
#define CAN_SLEEP TRUE
#define HAS_LIN FALSE
#define LIN_UART UARTD2

#define NUM_OUTPUTS 4
#define NUM_DIG_OUTPUTS 0
#define NUM_DIG_INPUTS 2
#define NUM_ANALOG_INPUTS 2
#define NUM_VIRT_INPUTS 16
#define NUM_CAN_INPUTS 32
#define NUM_CAN_OUTPUTS 32
#define NUM_LIN_INPUTS 0
#define NUM_LIN_OUTPUTS 0
#define NUM_LIN_FRAMES 0
#define NUM_CAN_BUSES 1
#define NUM_FLASHERS 4
#define NUM_WIPER_INTER_DELAYS 6
#define NUM_WIPER_SPEED_MAP 8
#define NUM_COUNTERS 4
#define NUM_CONDITIONS 32
#define NUM_MATH 8
#define NUM_TIMERS 8
#define NUM_KEYPADS 2
#define HAS_WIPERS TRUE
#define HAS_STARTER_DISABLE TRUE

#define KEYPAD_MAX_BUTTONS 20
#define KEYPAD_MAX_ANALOG_INPUTS 4
#define KEYPAD_MAX_DIALS 2

// Lua keeps its script in FRAM (core/lua_script.h)
#define HAS_LUA TRUE
#define NUM_LUA_OUTPUTS 32
#define LUA_HEAP_SIZE (40 * 1024)
#define EXT_MEMORY_SIZE 0x4000 // MB85RC128A, the smallest FRAM fitted (no device ID, see MB85RC::CheckId)

#define HAS_NEOPIXELS TRUE
#define NUM_INT_NEOPIXELS 8
#define MAX_NEOPIXELS 16
// TIM1 clock = 72MHz, CCR counts for 0.4µs / 0.8µs high time
#define NEO_T0H 29
#define NEO_T1H 58
// TIM1 Update → DMA2 Stream 5 Channel 6 (STM32F4 DMA request mapping)
#define NEO_DMA_STREAM_ID STM32_DMA_STREAM_ID(2, 5)
#define NEO_DMA_CHANNEL 6

//Always false
//Always true
//State
//Temperature sensor
//Battery voltage
#define VAR_MAP_SYS_VARS 5
#define VAR_MAP_WIPER_VARS 6

#define VAR_MAP_SIZE ( \
    VAR_MAP_SYS_VARS + \
    (NUM_DIG_INPUTS * 3) + \
    (NUM_CAN_INPUTS * 2) + \
    (NUM_ANALOG_INPUTS * 4) + \
    (NUM_DIG_OUTPUTS * 1) + \
    (NUM_VIRT_INPUTS * 1) + \
    (NUM_OUTPUTS * 4) + \
    (NUM_FLASHERS * 1) + \
    (NUM_CONDITIONS * 1) + \
    (NUM_COUNTERS * 1) + \
    (NUM_TIMERS * 2) + \
    (NUM_MATH * 1) + \
    (NUM_LUA_OUTPUTS * 1) + \
    VAR_MAP_WIPER_VARS + \
    (NUM_KEYPADS * (KEYPAD_MAX_BUTTONS + KEYPAD_MAX_DIALS + KEYPAD_MAX_ANALOG_INPUTS)) \
)   

#define MAILBOX_SIZE 256
#define DEVICE_THREAD_STACK 2048
#define CAN_THREAD_STACK 512

#define NUM_TX_MSGS 52
#define DEFAULT_BASE_ID 0x0DE

#define ADC1_NUM_CHANNELS 9
#define ADC1_BUF_DEPTH 1

#define BTS7002_1EPP_KILIS 22950
#define BTS7008_2EPA_KILIS 5950
#define BTS70012_1ESP_KILIS 35000

#define SLEEP_TIMEOUT 30000

// Milliseconds from the 64-bit timestamp, truncated to 32 bits so it wraps cleanly
// every ~49.7 days. Always compare as (SYS_TIME - start), never as absolute times.
#define SYS_TIME ((uint32_t)(chVTGetTimeStamp() / (CH_CFG_ST_FREQUENCY / 1000)))

static const float ALWAYS_FALSE = 0.0f;
static const float ALWAYS_TRUE = 1.0f;

enum class AnalogChannel
{
    IS1 = 0,
    IS2,
    IS3,
    IS4,
    BattVolt,
    TempSensor,
    VRefInt,
    AnIn1,
    AnIn2
};

enum class LedType
{
    Status,
    Error
};

const CANConfig &GetCanConfig(CanBitrate bitrate);

const I2CConfig i2cConfig = {
    OPMODE_I2C,
    400000,
    FAST_DUTY_CYCLE_2,
};

msg_t InitAdc();
void DeInitAdc();
uint16_t GetAdcRaw(AnalogChannel channel);
float GetAdcVolts(AnalogChannel channel);
float GetBattVolt();
float GetTemperature();
float GetVDDA();

#if HAS_NEOPIXELS
void UpdateNeopixels();
#endif