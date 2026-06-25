NAME     := rtt-counter
BOARD    := NUCLEO-WB55RG
LDSCRIPT := stm32wb55.ld

# STM32WB55RG: Cortex-M4 with single-precision FPU, hard-float ABI.
MCU_FLAGS := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

SRCS := main.c startup_stm32wb55.c

include ../common.mk
