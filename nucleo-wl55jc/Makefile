NAME     := rtt-counter
BOARD    := NUCLEO-WL55JC
LDSCRIPT := stm32wl55.ld

# STM32WL55JC: Cortex-M4 without FPU, soft-float ABI.
MCU_FLAGS := -mcpu=cortex-m4 -mthumb -mfloat-abi=soft

SRCS := main.c startup_stm32wl55.c

include ../common.mk
