#pragma once

#include <defs.h>

static inline byte inb(u16 port) {
    byte result;
    asm volatile("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

static inline void outb(u16 port, byte value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}
