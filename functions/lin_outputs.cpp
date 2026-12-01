#include "lin_outputs.h"
#include "lin_proto.h"
#include "dbc.h"

Config_LinOutput* LinOutputs::pConfigs[NUM_LIN_OUTPUTS];
float* LinOutputs::pInput[NUM_LIN_OUTPUTS];
bool LinOutputs::bValid[NUM_LIN_OUTPUTS];

void LinOutputs::SetConfig(Config_LinOutput config[], const Config_LinFrame* pFrames)
{
    for (uint8_t i = 0; i < NUM_LIN_OUTPUTS; i++)
    {
        pConfigs[i] = &config[i];
        pInput[i] = pVarMap[config[i].nInput];
        bValid[i] = config[i].bEnabled &&
                    LinSignalValid(pFrames, NUM_LIN_FRAMES, config[i].nFrame, LinDirection::Publish,
                                   config[i].nStartBit, config[i].nBitLength, config[i].eByteOrder);
    }
}

void LinOutputs::Encode(uint8_t nFrame, uint8_t *pData)
{
    for (uint8_t i = 0; i < NUM_LIN_OUTPUTS; i++)
    {
        if (!bValid[i] || (pConfigs[i]->nFrame != nFrame))
            continue;

        Dbc::EncodeInt(pData, LinOutputRaw(*pInput[i], pConfigs[i]->fFactor, pConfigs[i]->fOffset),
                       pConfigs[i]->nStartBit, pConfigs[i]->nBitLength, pConfigs[i]->eByteOrder);
    }
}
