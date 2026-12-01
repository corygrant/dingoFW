#pragma once

#include <cstdint>
#include "port.h"
#include "enums.h"
#include "mailbox.h"
#include "device_config.h"    

struct CANTxMsg
{
    CANTxFrame frame;
    bool bSend;
};

CANTxMsg TxMsg0();
CANTxMsg TxMsg1();
CANTxMsg TxMsg2();
CANTxMsg TxMsg3();
CANTxMsg TxMsg4();
CANTxMsg TxMsg5();
CANTxMsg TxMsg6();
CANTxMsg TxMsg7();
CANTxMsg TxMsg8();
CANTxMsg TxMsg9();
CANTxMsg TxMsg10();
CANTxMsg TxMsg11();
CANTxMsg TxMsg12();
CANTxMsg TxMsg13();
CANTxMsg TxMsg14();
CANTxMsg TxMsg15();
CANTxMsg TxMsg16();
CANTxMsg TxMsg17();
CANTxMsg TxMsg18();
CANTxMsg TxMsg19();
CANTxMsg TxMsg20();
CANTxMsg TxMsg21();
CANTxMsg TxMsg22();
CANTxMsg TxMsg27();
CANTxMsg TxMsg28();
CANTxMsg TxMsg29();
CANTxMsg TxMsg30();
CANTxMsg TxMsg31();
CANTxMsg TxMsg32();
CANTxMsg TxMsg33();
CANTxMsg TxMsg34();
template <uint8_t nPair> CANTxMsg TxLinValues(); // Msgs 35-50

// Msgs 23-26 are unused CAN ID offsets. Unsized so a function left out of the list is a build error, not a null call
[[maybe_unused]] static CANTxMsg (*TxMsgs[])() = {
    TxMsg0,
    TxMsg1,
    TxMsg2,
    TxMsg3,
    TxMsg4,
    TxMsg5,
    TxMsg6,
    TxMsg7,
    TxMsg8,
    TxMsg9,
    TxMsg10,
    TxMsg11,
    TxMsg12,
    TxMsg13,
    TxMsg14,
    TxMsg15,
    TxMsg16,
    TxMsg17,
    TxMsg18,
    TxMsg19,
    TxMsg20,
    TxMsg21,
    TxMsg22,
    TxMsg27,
    TxMsg28,
    TxMsg29,
    TxMsg30,
    TxMsg31,
    TxMsg32,
    TxMsg33,
    TxMsg34,
    TxLinValues<0>,  TxLinValues<1>,  TxLinValues<2>,  TxLinValues<3>,
    TxLinValues<4>,  TxLinValues<5>,  TxLinValues<6>,  TxLinValues<7>,
    TxLinValues<8>,  TxLinValues<9>,  TxLinValues<10>, TxLinValues<11>,
    TxLinValues<12>, TxLinValues<13>, TxLinValues<14>, TxLinValues<15>};

static_assert(sizeof(TxMsgs) / sizeof(TxMsgs[0]) == NUM_TX_MSGS, "TxMsgs must list NUM_TX_MSGS functions");

