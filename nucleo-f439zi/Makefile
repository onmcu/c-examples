NAME     := rtt-counter
BOARD    := NUCLEO-F439ZI
LDSCRIPT := stm32f439.ld

# STM32F439ZI: Cortex-M4 with single-precision FPU, hard-float ABI.
MCU_FLAGS := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

SRCS := main.c startup_stm32f439.c

include ../common.mk
