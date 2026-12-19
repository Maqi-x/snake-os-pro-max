#pragma once

#include <defs.h>
#include <mb2.h>

typedef struct {
    struct {
        const char* name;
    } bootloader;
    struct {
        // TODO
    } fb;
} bootinfo_t;

bootinfo_t bootinfo_from_mb2(mb2_bootinfo_t* mb2bi);
