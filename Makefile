CC     ?= gcc
NASM   ?= nasm
LD     ?= ld
LIMINE ?= limine

WARNINGS := -Wall -Wextra -Werror=implicit-fallthrough
INCLUDES := -Iinclude -Ideps/limine

CFLAGS  := -std=gnu11 -m64 -ffreestanding -nostdinc -fno-pie -fno-pic \
           -fno-stack-protector -fno-unwind-tables -mno-red-zone \
           -mcmodel=kernel $(INCLUDES) $(WARNINGS)

ASFLAGS := -f elf64
LDFLAGS := -m elf_x86_64 -T linker.ld --build-id=none

LIMINE_SHARE ?= /usr/share/limine
LIMINE_BOOT  := limine-bios.sys limine-bios-cd.bin limine-uefi-cd.bin
LIMINE_FILES := $(addprefix $(LIMINE_SHARE)/, $(LIMINE_BOOT) BOOTX64.EFI)

XORRISO_FLAGS :=                                    \
	-as mkisofs -R -r -J                            \
	-b boot/limine/limine-bios-cd.bin -no-emul-boot \
	-boot-load-size 4 -boot-info-table              \
	-hfsplus -apm-block-size 2048                   \
	--efi-boot boot/limine/limine-uefi-cd.bin       \
	-efi-boot-part --efi-boot-image                 \
	--protective-msdos-label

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

$(ISO): $(KERNEL) boot/limine.conf $(LIMINE_FILES)
	@mkdir -p $(ISO_DIR)/boot/limine $(ISO_DIR)/EFI/BOOT $(OUT_DIR)
	cp $(KERNEL) $(ISO_DIR)/boot/snake-os.bin
	cp boot/limine.conf $(addprefix $(LIMINE_SHARE)/,$(LIMINE_BOOT)) $(ISO_DIR)/boot/limine/
	cp $(LIMINE_SHARE)/BOOTX64.EFI $(ISO_DIR)/EFI/BOOT/BOOTX64.EFI
	xorriso $(XORRISO_FLAGS) $(ISO_DIR) -o $(ISO)
	$(LIMINE) bios-install $(ISO)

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
	qemu-system-x86_64 -cdrom $(ISO)
