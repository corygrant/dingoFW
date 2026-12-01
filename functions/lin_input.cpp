#include "lin_input.h"
#include "dbc.h"

void LinInput::SetConfig(Config_LinInput* config, const Config_LinFrame* pFrames)
{
    pConfig = config;
    bValid = config->bEnabled &&
             LinSignalValid(pFrames, NUM_LIN_FRAMES, config->nFrame, LinDirection::Subscribe,
                            config->nStartBit, config->nBitLength, config->eByteOrder);
}

bool LinInput::CheckMsg(uint8_t nFrame, const uint8_t *pData)
{
    if (!bValid || (pConfig->nFrame != nFrame))
        return false;

    nLastRxTime = SYS_TIME;

    fVal = Dbc::DecodeFloat(pData, pConfig->nStartBit, pConfig->nBitLength,
                            pConfig->fFactor, pConfig->fOffset,
                            pConfig->eByteOrder, pConfig->bSigned);

    // Use Input to enable momentary/latching
    switch (pConfig->eOperator)
    {
    case Operator::Equal:
        fOutput = input.Check(pConfig->eMode, false, fVal == pConfig->fOperand);
        break;

    case Operator::NotEqual:
        fOutput = input.Check(pConfig->eMode, false, fVal != pConfig->fOperand);
        break;

    case Operator::GreaterThan:
        fOutput = input.Check(pConfig->eMode, false, fVal > pConfig->fOperand);
        break;

    case Operator::LessThan:
        fOutput = input.Check(pConfig->eMode, false, fVal < pConfig->fOperand);
        break;

    case Operator::GreaterThanOrEqual:
        fOutput = input.Check(pConfig->eMode, false, fVal >= pConfig->fOperand);
        break;

    case Operator::LessThanOrEqual:
        fOutput = input.Check(pConfig->eMode, false, fVal <= pConfig->fOperand);
        break;

    case Operator::BitwiseAnd:
        fOutput = input.Check(pConfig->eMode, false, ((uint32_t)fVal & (uint32_t)pConfig->fOperand) > 0);
        break;

    case Operator::BitwiseNand:
        fOutput = input.Check(pConfig->eMode, false, !(((uint32_t)fVal & (uint32_t)pConfig->fOperand) > 0));
        break;
    }

    return true;
}

void LinInput::CheckTimeout()
{
    if (!bValid || !pConfig->bTimeoutEnabled)
        return;

    if ((SYS_TIME - nLastRxTime) > pConfig->nTimeout)
    {
        fVal = 0;
        fOutput = 0;
    }
}