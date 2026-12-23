CROSS_COMPILE ?= aarch64-linux-gnu-
CC = $(CROSS_COMPILE)gcc
HOST_CC ?= cc
BUILD_DIR ?= build

KERNEL_CFLAGS := -std=c11 -ffreestanding -fno-builtin -nostdlib \
	-Wall -Wextra -Werror -Ikernel/include
ASM_CFLAGS := -ffreestanding -nostdlib

KERNEL_SOURCES := kernel/entry.c kernel/kernel.c
KERNEL_HEADERS := $(wildcard kernel/include/obtius/*.h) \
	$(wildcard kernel/include/obtius/arch/arm64/*.h)
KERNEL_OBJECTS := $(patsubst kernel/%.c,$(BUILD_DIR)/%.o,$(KERNEL_SOURCES))
OBJECTS := $(KERNEL_OBJECTS) $(BUILD_DIR)/start.o

.PHONY: all check-c clean

all: $(OBJECTS)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: kernel/%.c $(KERNEL_HEADERS) | $(BUILD_DIR)
	$(CC) $(KERNEL_CFLAGS) -c $< -o $@

$(BUILD_DIR)/start.o: boot/arm64/start.S | $(BUILD_DIR)
	$(CC) $(ASM_CFLAGS) -c $< -o $@

check-c:
	$(HOST_CC) $(KERNEL_CFLAGS) -fsyntax-only $(KERNEL_SOURCES)

clean:
	rm -f $(OBJECTS)
