#pragma once

static inline void halt() {
    while (1) asm volatile ("hlt");
}
