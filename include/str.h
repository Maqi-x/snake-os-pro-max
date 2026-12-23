#pragma once

#include <defs.h>

static inline u32 strlen(const char* s) {
    const char* p = s;
    while (*p++);
    return p - s - 1;
}
