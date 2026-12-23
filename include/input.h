#pragma once

#include <ports.h>

typedef byte scancode_t;
typedef byte keycode_t;

// https://stanislavs.org/helppc/make_codes.html
enum {
    KEYCODE_ENTER = 0x1C,
    KEYCODE_SPACE = 0x39,
    KEYCODE_ESC   = 0x01,

    KEYCODE_W     = 0x11,
    KEYCODE_A     = 0x1E,
    KEYCODE_S     = 0x1F,
    KEYCODE_D     = 0x20,

    KEYCODE_UP    = 0x48,
    KEYCODE_DOWN  = 0x50,
    KEYCODE_LEFT  = 0x4B,
    KEYCODE_RIGHT = 0x4D,
};

static inline scancode_t scan() {
    return inb(0x60);
}

static inline keycode_t released(scancode_t sc) {
    if (sc & 0x80) {
        return sc & 0x7F;
    }
    return 0x0;
}

static inline keycode_t pressed(scancode_t sc) {
    if (sc & 0x80) {
        return 0x0;
    }
    return sc & 0x7F;
}
