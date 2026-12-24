#pragma once

#include <ports.h>

typedef byte ps2_scancode_t;
typedef byte ps2_keycode_t;

// https://stanislavs.org/helppc/make_codes.html
enum {
    PS2_KC_ENTER = 0x1C,
    PS2_KC_SPACE = 0x39,
    PS2_KC_ESC   = 0x01,

    PS2_KC_W     = 0x11,
    PS2_KC_A     = 0x1E,
    PS2_KC_S     = 0x1F,
    PS2_KC_D     = 0x20,

    PS2_KC_UP    = 0x48,
    PS2_KC_DOWN  = 0x50,
    PS2_KC_LEFT  = 0x4B,
    PS2_KC_RIGHT = 0x4D,
};

#define PS2_STATUS 0x64
#define PS2_DATA   0x60

static inline bool ps2_data_ready() {
    return inb(PS2_STATUS) & 1;
}

static inline ps2_scancode_t ps2_scan() {
    return inb(0x60);
}

static inline ps2_keycode_t ps2_released(ps2_scancode_t sc) {
    if (sc & 0x80) {
        return sc & 0x7F;
    }
    return 0x0;
}

static inline ps2_keycode_t ps2_pressed(ps2_scancode_t sc) {
    if (sc & 0x80) {
        return 0x0;
    }
    return sc & 0x7F;
}
