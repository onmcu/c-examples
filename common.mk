# Shared build rules for the OnMCU C examples.
#
# A board Makefile sets NAME, BOARD, LDSCRIPT, MCU_FLAGS and SRCS, then includes
# this file. Semihosting is compiled in for every board; RTT is too unless the
# board opts out with USE_RTT = 0 (e.g. a serial-only example), so new examples
# only describe what is board specific.

TOOLCHAIN ?= arm-none-eabi-
CC      := $(TOOLCHAIN)gcc
OBJCOPY := $(TOOLCHAIN)objcopy
SIZE    := $(TOOLCHAIN)size

# Directory holding this file, i.e. the repository root.
ROOT   := $(dir $(lastword $(MAKEFILE_LIST)))
LIBDIR := $(ROOT)lib

# Reusable libraries shared by every example. RTT is included by default; a
# serial-only example sets USE_RTT = 0 to leave it (and its RAM block) out.
USE_RTT ?= 1

LIB_SRCS := $(LIBDIR)/semihosting/semihosting.c
INCLUDES += -I$(LIBDIR)/semihosting

ifeq ($(USE_RTT),1)
LIB_SRCS += $(LIBDIR)/rtt/rtt.c
INCLUDES += -I$(LIBDIR)/rtt
endif

CFLAGS  += $(MCU_FLAGS) $(INCLUDES) -std=c11 -Os -g3 \
  -ffreestanding -fno-common -ffunction-sections -fdata-sections \
  -Wall -Wextra
LDFLAGS += $(MCU_FLAGS) -T$(LDSCRIPT) -nostartfiles \
  -Wl,--gc-sections -Wl,--nmagic -Wl,-Map=$(BUILDDIR)/$(NAME).map

BUILDDIR := build
ELF      := $(BUILDDIR)/$(NAME).elf
BIN      := $(BUILDDIR)/$(NAME).bin

ALL_SRCS := $(SRCS) $(LIB_SRCS)
OBJS     := $(addprefix $(BUILDDIR)/,$(notdir $(ALL_SRCS:.c=.o)))
VPATH    := $(sort $(dir $(ALL_SRCS)))

.PHONY: all run flash clean
all: $(ELF) $(BIN)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(BUILDDIR)/%.o: %.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(ELF): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

# Build, flash and run on real hardware via OnMCU; exits 0 on success. A board
# may pass extra flags via ONMCU_FLAGS (e.g. --logging serial).
run: $(ELF)
	onmcu run --board $(BOARD) $(ONMCU_FLAGS) --file $(ELF)

flash: run

clean:
	rm -rf $(BUILDDIR)
