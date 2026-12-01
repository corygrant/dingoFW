#pragma once

// LIN protocol helpers with no HAL dependency, checked on the host by tests/lin_check.cpp

#include <cstdint>
#include "enums.h"
#include "lin_frame.h"

#define LIN_BAUD 19200U
#define LIN_DIAG_ID_MASTER 0x3C
#define LIN_DIAG_ID_SLAVE 0x3D

// 6-bit frame ID -> protected ID (parity in bits 6 and 7)
inline uint8_t LinPid(uint8_t nId)
{
    nId &= 0x3F;
    uint8_t p0 = (nId >> 0) ^ (nId >> 1) ^ (nId >> 2) ^ (nId >> 4);
    uint8_t p1 = ~((nId >> 1) ^ (nId >> 3) ^ (nId >> 4) ^ (nId >> 5));
    return nId | ((p0 & 1) << 6) | ((p1 & 1) << 7);
}

// Inverted carry-folded 8-bit sum. Enhanced includes the PID; diagnostic frames are always classic.
inline uint8_t LinCalcChecksum(uint8_t nPid, const uint8_t *pData, uint8_t nLen, LinChecksum eType)
{
    bool bDiag = (nPid & 0x3F) >= LIN_DIAG_ID_MASTER; // 0x3E/0x3F are reserved, treat the same
    uint16_t nSum = (eType == LinChecksum::Enhanced && !bDiag) ? nPid : 0;

    for (uint8_t i = 0; i < nLen; i++)
    {
        nSum += pData[i];
        if (nSum > 0xFF)
            nSum -= 0xFF; // Fold the carry back in
    }

    return ~nSum & 0xFF;
}

// TFrame_Max = 1.4 x (34 header bits + 10 x (N data + 1 checksum) bits), in microseconds, rounded up
inline uint32_t LinFrameMaxUs(uint8_t nLen)
{
    uint32_t nBitsX10 = 14U * (34U + 10U * (nLen + 1U));
    return (nBitsX10 * 1000000U + 10U * LIN_BAUD - 1U) / (10U * LIN_BAUD);
}

// Shortest slot time a frame of this length fits in, whole ms
inline uint16_t LinMinSlotMs(uint8_t nLen)
{
    return (LinFrameMaxUs(nLen) + 999U) / 1000U;
}

//=============================================================================
// Config validation
//=============================================================================
// Number of data bytes a signal reaches into, DBC bit numbering (a Motorola start bit is the MSB)
inline uint8_t LinSignalBytes(uint8_t nStartBit, uint8_t nBitLength, ByteOrder eByteOrder)
{
    if (eByteOrder == ByteOrder::LittleEndian)
        return (nStartBit + nBitLength - 1) / 8 + 1;

    uint8_t nFirstBits = nStartBit % 8 + 1; // Bits from the start bit down to bit 0 of its byte
    uint8_t nLastByte = nStartBit / 8;
    if (nBitLength > nFirstBits)
        nLastByte += (nBitLength - nFirstBits + 7) / 8;
    return nLastByte + 1;
}

// Enabled, user ID range (0x3C-0x3F are diagnostic/reserved), 1-8 bytes
inline bool LinFrameValid(const Config_LinFrame &f)
{
    return f.bEnabled && (f.nId < LIN_DIAG_ID_MASTER) && (f.nLength >= 1) && (f.nLength <= 8);
}

// Next value of a frame's rolling counter: 0..nMax, then back to 0
inline uint8_t LinNextCount(uint8_t nCount, uint8_t nMax)
{
    return (nCount >= nMax) ? 0 : nCount + 1;
}

// LIN output raw value: (value - offset) / factor, rounded. Rounding (not truncation) keeps
// fractional factors exact, e.g. counter n with factor 1/15, offset -3.2 -> 0x30 + 15n
inline int32_t LinOutputRaw(float fValue, float fFactor, float fOffset)
{
    if (fFactor == 0.0f)
        return 0;
    float fRaw = (fValue - fOffset) / fFactor;
    return (int32_t)(fRaw < 0.0f ? fRaw - 0.5f : fRaw + 0.5f);
}

// A schedule entry must be enabled and name a valid frame
inline bool LinScheduleEntryValid(const Config_LinFrame *pFrames, uint8_t nNumFrames, const Config_LinScheduleEntry &e)
{
    return e.bEnabled && (e.nFrame < nNumFrames) && LinFrameValid(pFrames[e.nFrame]);
}

// A signal must sit inside a valid frame of the right direction: inputs on Subscribe, outputs on Publish
inline bool LinSignalValid(const Config_LinFrame *pFrames, uint8_t nNumFrames, uint8_t nFrame, LinDirection eDirection,
                           uint8_t nStartBit, uint8_t nBitLength, ByteOrder eByteOrder)
{
    if (nFrame >= nNumFrames)
        return false;

    const Config_LinFrame &f = pFrames[nFrame];
    return LinFrameValid(f) && (f.eDirection == eDirection) &&
           (nBitLength >= 1) && (nBitLength <= 32) &&
           (LinSignalBytes(nStartBit, nBitLength, eByteOrder) <= f.nLength);
}
