#pragma once

#include "port.h"
#include "config.h"
#include "hal.h"
#include "lin_output.h"

extern float *pVarMap[VAR_MAP_SIZE];

// LIN outputs are packed into the Publish frame they name. The schedule thread
// calls Encode() for a frame just before it goes on the bus, so data is current at its slot.
class LinOutputs
{
public:
    static const uint16_t nBaseIndex = 0x2300;

    static void SetConfig(Config_LinOutput config[], const Config_LinFrame* pFrames);
    static void Encode(uint8_t nFrame, uint8_t *pData);

private:
    static Config_LinOutput* pConfigs[NUM_LIN_OUTPUTS];
    static float *pInput[NUM_LIN_OUTPUTS];
    static bool bValid[NUM_LIN_OUTPUTS];
};
