NAME     := serial-hello
BOARD    := NUCLEO-F401RE
LDSCRIPT := stm32f401.ld

# STM32F401RE: Cortex-M4 with single-precision FPU, hard-float ABI.
MCU_FLAGS := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

# Serial-only example: no RTT. Log over USART2 and have OnMCU capture the
# board's serial output instead of scanning RAM for an RTT block.
USE_RTT     := 0
ONMCU_FLAGS := --logging serial

SRCS := main.c startup_stm32f401.c

include ../common.mk
