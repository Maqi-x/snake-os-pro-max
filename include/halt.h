#pragma once

#include <fb.h>

_Noreturn static inline void halt() {
    while (1) asm volatile ("hlt");
}

_Noreturn void panic(fb_t* fb, const char* msg);
