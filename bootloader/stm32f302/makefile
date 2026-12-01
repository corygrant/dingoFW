# OpenBLT has no F302 demo. The F303xC CMSIS header matches the F302xC for everything the bootloader touches
# (RCC, GPIO, CAN, FLASH, SYSCFG), the F303-only parts (CCM, ADC3/4) are never used
DEMO      := ../openblt/Target/Demo/ARMCM4_STM32F3_Olimexino_STM32F3_CubeIDE/Boot
PROJ      := openblt_stm32f302
FAMILY    := F3
DEVICE    := STM32F303xC
HAL_DIR   := $(DEMO)/Drivers/STM32F3xx_HAL_Driver
HAL_CONF  := $(DEMO)/Core/Inc
CMSIS_DIR := $(DEMO)/Drivers/CMSIS
SYSTEM_C  := $(DEMO)/Core/Src/system_stm32f3xx.c
STARTUP_S := $(DEMO)/Core/Startup/startup_stm32f303rctx.s

include ../common/rules.mk
