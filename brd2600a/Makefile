NAME     := rtt-counter
BOARD    := BRD2600A
LDSCRIPT := efr32fg23.ld

# EFR32FG23 (Series 2): Cortex-M33 with single-precision FPU, hard-float ABI.
MCU_FLAGS := -mcpu=cortex-m33 -mthumb -mfpu=fpv5-sp-d16 -mfloat-abi=hard

SRCS := main.c startup_efr32fg23.c

include ../common.mk
