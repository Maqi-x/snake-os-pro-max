#pragma once

#include <defs.h>

typedef struct {
    u32 total_size;
    u32 reserved;
    byte tags[];
} mb2_bootinfo_t;

enum {
    MB2_TAG_END             = 0,
    MB2_TAG_BOOTLOADER_NAME = 2,
    MB2_TAG_FRAMEBUFFER     = 8,
};

typedef union {
    struct {
        u32 type;
        u32 size;
        byte data[];
    };
    struct {
        u32 _[2];
        u64 addr;
        u32 pitch;
        u32 width;
        u32 height;
        u8  bpp;
        u8  type;
        u16 reserved;
    } fb;
} mb2_tag_t;

#define MB2_MAGIC 0x36D76289

mb2_bootinfo_t* mb2_get(u32 magic, u32 info);
