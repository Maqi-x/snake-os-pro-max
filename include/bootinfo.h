#pragma once

#include <defs.h>
#include <mb2.h>

typedef struct {
    struct {
        const char* name;
    } bootloader;
    struct {
        u8   type;
        u32* buffer;
        u32  pitch;
        u32  width;
        u32  height;
        u8   bpp;
    } fb;
} bootinfo_t;

void bootinfo_from_mb2(bootinfo_t* bi, mb2_bootinfo_t* mb2bi);
