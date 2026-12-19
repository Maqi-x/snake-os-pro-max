CC   ?= gcc
NASM ?= nasm
LD   ?= ld

WARNINGS := -Wall -Wextra -Werror=implicit-fallthrough
INCLUDES := -Iinclude

CFLAGS  := -std=gnu11 -m32 -ffreestanding -nostdinc -fno-pie -fno-pic \
           -fno-stack-protector -fno-unwind-tables $(INCLUDES) $(WARNINGS)

ASFLAGS := -f elf32
LDFLAGS := -m elf_i386 -T linker.ld --build-id=none

BUILD_DIR := build
OUT_DIR   := out
OBJ_DIR   := $(BUILD_DIR)/obj
ISO_DIR   := $(BUILD_DIR)/iso

SRC_C   := $(wildcard src/*.c)
SRC_ASM := $(wildcard src/*.asm)

OBJS := $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(SRC_C)) \
		$(patsubst src/%.asm,$(OBJ_DIR)/%.o,$(SRC_ASM))

KERNEL := $(BUILD_DIR)/snake-os.bin
ISO    := $(OUT_DIR)/snake-os.iso

.PHONY: all clean run

all: $(ISO)

$(ISO): $(KERNEL) boot/grub.cfg
	@mkdir -p $(ISO_DIR)/boot/grub $(OUT_DIR)
	cp $(KERNEL) $(ISO_DIR)/boot/snake-os.bin
	cp boot/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) $(ISO_DIR)

$(KERNEL): $(OBJS) linker.ld
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)/%.o: src/%.asm
	@mkdir -p $(dir $@)
	$(NASM) $(ASFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(OUT_DIR)

run: $(ISO)
	qemu-system-i386 -cdrom $(ISO)
