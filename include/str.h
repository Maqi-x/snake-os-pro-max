#pragma once

#include <defs.h>

static inline u32 strlen(const char* s) {
    const char* p = s;
    while (*p++);
    return p - s - 1;
}

void* memset(void* ptr, int value, u64 num);
void* memcpy(void* dst, const void* src, u64 n);
