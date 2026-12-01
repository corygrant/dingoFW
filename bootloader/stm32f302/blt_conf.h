// LINBoard v1, F302xC: 256KB flash, 40KB SRAM, no CCM. Config is in FRAM, so the app owns the rest of flash
#ifndef BLT_CONF_H
#define BLT_CONF_H

#define DINGO_DEVICE_H        "stm32f3xx.h"
#define DINGO_DEFAULT_BASE_ID (0x0DEu)       // port.h DEFAULT_BASE_ID
#define DINGO_HANDOFF_ADDR    (0x20009FF0u) // Top of SRAM (no CCM on the F302), bootloader RAM stops well below
#define DINGO_SYSTEM_MEMORY   (0x1FFFD800u) // ST ROM bootloader, USB DFU (AN2606)
#define DINGO_RAM_START       (0x20000000u)
#define DINGO_RAM_END         (0x2000A000u)
#define DINGO_APP_END         (0x08040000u)

#define BOOT_NVM_SIZE_KB      (256)

#include "dingo_blt.h"

#endif
