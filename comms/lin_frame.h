#pragma once

#include <cstdint>
#include "enums.h"

static const uint16_t LIN_FRAME_BASE_INDEX = 0x1D00;
static const uint16_t LIN_SCHEDULE_BASE_INDEX = 0x1F00;

// A LIN frame definition. Signals (LIN inputs/outputs) and schedule entries reference a frame by index.
struct Config_LinFrame {
    bool bEnabled;
    uint8_t nId;             // 6-bit frame ID, 0-63 (not the PID)
    LinDirection eDirection;
    uint8_t nLength;         // 1-8 bytes
    LinChecksum eChecksum;
    uint8_t nBus;            // Only used when NUM_LIN_BUSES > 1
    uint8_t nCounterMax;     // Rolling counter runs 0..nCounterMax, then wraps to 0
};

// One slot in the master schedule. Enabled entries run in table order, then repeat.
// A frame may appear in several entries.
struct Config_LinScheduleEntry {
    bool bEnabled;
    uint8_t nFrame;          // Index into the LIN frame table
    uint16_t nDelay;         // ms from the start of this slot to the start of the next
};
