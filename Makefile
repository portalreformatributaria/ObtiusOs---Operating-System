CROSS_COMPILE ?= aarch64-linux-gnu-
CC = $(CROSS_COMPILE)gcc
BUILD_DIR ?= build

KERNEL_CFLAGS := -std=c11 -ffreestanding -fno-builtin -nostdlib \
	-Wall -Wextra -Werror -Ikernel/include
ASM_CFLAGS := -ffreestanding -nostdlib

OBJECTS := $(BUILD_DIR)/kernel.o $(BUILD_DIR)/start.o

.PHONY: all check-c clean

all: $(OBJECTS)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/kernel.o: kernel/kernel.c kernel/include/obtius/kernel.h | $(BUILD_DIR)
	$(CC) $(KERNEL_CFLAGS) -c $< -o $@

$(BUILD_DIR)/start.o: boot/arm64/start.S | $(BUILD_DIR)
	$(CC) $(ASM_CFLAGS) -c $< -o $@

check-c:
	$${HOST_CC:-cc} $(KERNEL_CFLAGS) -fsyntax-only kernel/kernel.c

clean:
	rm -f $(OBJECTS)
