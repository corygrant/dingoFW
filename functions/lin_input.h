#pragma once

#include "port.h"
#include "hal.h"
#include "input.h"
#include "enums.h"
#include "lin_frame.h"
#include "lin_proto.h"

struct Config_LinInput{
    bool bEnabled;
    bool bTimeoutEnabled;
    uint16_t nTimeout; //ms
    uint8_t nFrame;    // Index into the LIN frame table
    uint8_t nStartBit;
    uint8_t nBitLength;
    float fFactor;
    float fOffset;
    ByteOrder eByteOrder;
    bool bSigned;
    Operator eOperator;
    float fOperand;
    InputMode eMode;
};

class LinInput
{
public:
    static const uint16_t nBaseIndex = 0x1E00;

    // Frames are needed to check the signal fits a Subscribe frame, an invalid signal is ignored
    void SetConfig(Config_LinInput* config, const Config_LinFrame* pFrames);
    bool CheckMsg(uint8_t nFrame, const uint8_t *pData);
    void CheckTimeout();

    float fOutput;
    float fVal;

private:
    Config_LinInput* pConfig;
    bool bValid;
    Input input;
    uint32_t nLastRxTime;
};
