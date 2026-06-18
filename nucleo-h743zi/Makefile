NAME     := rtt-counter
BOARD    := NUCLEO-H743ZI
LDSCRIPT := stm32h743.ld

# STM32H743ZI: Cortex-M7 with double-precision FPU, hard-float ABI.
MCU_FLAGS := -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard

SRCS := main.c startup_stm32h743.c

include ../common.mk
