// Host check of the LIN protocol helpers in comms/lin_proto.h
//   g++ -std=c++17 -Icore -Icomms tests/lin_check.cpp -o lin_check && ./lin_check
#include <cassert>
#include <cstdio>
#include "lin_proto.h"

int main()
{
    // Protected IDs
    assert(LinPid(0x00) == 0x80);
    assert(LinPid(0x01) == 0xC1);
    assert(LinPid(0x30) == 0xF0);
    assert(LinPid(0x31) == 0xB1);
    assert(LinPid(0x3C) == 0x3C);
    assert(LinPid(0x3D) == 0x7D);
    assert(LinPid(0xF0) == 0xF0); // Already a PID: masked to 0x30 first
    assert(LinPid(0xB1) == 0xB1);

    // Checksum example from the LIN 2.x spec: PID 0x4A, data 55 93 E5 -> E6
    const uint8_t aData[] = {0x55, 0x93, 0xE5};
    assert(LinCalcChecksum(0x4A, aData, 3, LinChecksum::Enhanced) == 0xE6);
    // Classic leaves the PID out
    const uint8_t aClassic[] = {0x4A, 0x55, 0x93, 0xE5};
    assert(LinCalcChecksum(0x00, aClassic, 4, LinChecksum::Classic) == 0xE6);
    assert(LinCalcChecksum(0x4A, aData, 3, LinChecksum::Classic) != 0xE6);
    // Diagnostic frames are always classic
    assert(LinCalcChecksum(LinPid(0x3C), aData, 3, LinChecksum::Enhanced) ==
           LinCalcChecksum(LinPid(0x3C), aData, 3, LinChecksum::Classic));
    // All 0xFF folds to 0xFF, inverted 0x00
    const uint8_t aFF[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    assert(LinCalcChecksum(0x00, aFF, 8, LinChecksum::Classic) == 0x00);

    // Frame timing at 19.2k
    assert(LinFrameMaxUs(1) == 3938);
    assert(LinFrameMaxUs(8) == 9042);
    assert(LinMinSlotMs(1) == 4);
    assert(LinMinSlotMs(8) == 10);

    // Rolling counter wraps after its max
    assert(LinNextCount(14, 15) == 15 && LinNextCount(15, 15) == 0);
    assert(LinNextCount(3, 3) == 0 && LinNextCount(0, 0) == 0);
    assert(LinNextCount(254, 255) == 255 && LinNextCount(255, 255) == 0);
    assert(LinNextCount(20, 15) == 0); // Max lowered below the current count

    // Output rounding: the wiper's byte 0 sequence 0x30 + 15n (uint8 wrap) from the 0-15 frame counter
    for (int n = 0; n < 16; n++)
        assert((uint8_t)LinOutputRaw((float)n, 1.0f / 15.0f, -3.2f) == (uint8_t)(0x30 + n * 0x0F));
    assert(LinOutputRaw(0.0f, 1.0f, -48.0f) == 0x30);
    assert(LinOutputRaw(-2.6f, 1.0f, 0.0f) == -3);

    // Bytes a signal reaches into
    assert(LinSignalBytes(0, 8, ByteOrder::LittleEndian) == 1);
    assert(LinSignalBytes(4, 8, ByteOrder::LittleEndian) == 2);
    assert(LinSignalBytes(32, 32, ByteOrder::LittleEndian) == 8);
    assert(LinSignalBytes(7, 8, ByteOrder::BigEndian) == 1);  // MSB at bit 7: byte 0 only
    assert(LinSignalBytes(7, 16, ByteOrder::BigEndian) == 2); // 0x1234 in bytes 0-1
    assert(LinSignalBytes(3, 4, ByteOrder::BigEndian) == 1);
    assert(LinSignalBytes(3, 5, ByteOrder::BigEndian) == 2);

    // Frame and signal validation
    Config_LinFrame aFrames[3] = {
        {true, 0x30, LinDirection::Publish, 5, LinChecksum::Enhanced, 0, 15},
        {true, 0x31, LinDirection::Subscribe, 2, LinChecksum::Classic, 0, 15},
        {true, 0x3C, LinDirection::Publish, 8, LinChecksum::Classic, 0, 15}, // Diagnostic ID
    };
    assert(LinFrameValid(aFrames[0]));
    assert(!LinFrameValid(aFrames[2]));
    assert(LinSignalValid(aFrames, 3, 0, LinDirection::Publish, 32, 8, ByteOrder::LittleEndian));
    assert(!LinSignalValid(aFrames, 3, 0, LinDirection::Publish, 33, 8, ByteOrder::LittleEndian)); // Past byte 5
    assert(!LinSignalValid(aFrames, 3, 0, LinDirection::Subscribe, 0, 8, ByteOrder::LittleEndian)); // Wrong direction
    assert(LinSignalValid(aFrames, 3, 1, LinDirection::Subscribe, 7, 16, ByteOrder::BigEndian));
    assert(!LinSignalValid(aFrames, 3, 1, LinDirection::Subscribe, 15, 16, ByteOrder::BigEndian));
    assert(!LinSignalValid(aFrames, 3, 2, LinDirection::Publish, 0, 8, ByteOrder::LittleEndian)); // Invalid frame
    assert(!LinSignalValid(aFrames, 3, 3, LinDirection::Publish, 0, 8, ByteOrder::LittleEndian)); // Out of range
    assert(!LinSignalValid(aFrames, 3, 0, LinDirection::Publish, 0, 0, ByteOrder::LittleEndian)); // No bits

    // Schedule entries: enabled and naming a valid frame
    assert(LinScheduleEntryValid(aFrames, 3, {true, 1, 10}));
    assert(!LinScheduleEntryValid(aFrames, 3, {false, 1, 10})); // Disabled
    assert(!LinScheduleEntryValid(aFrames, 3, {true, 2, 10}));  // Invalid frame
    assert(!LinScheduleEntryValid(aFrames, 3, {true, 3, 10}));  // Out of range

    aFrames[0].bEnabled = false;
    assert(!LinSignalValid(aFrames, 3, 0, LinDirection::Publish, 0, 8, ByteOrder::LittleEndian));
    assert(!LinScheduleEntryValid(aFrames, 3, {true, 0, 10})); // Frame disabled

    printf("lin_check OK\n");
    return 0;
}
