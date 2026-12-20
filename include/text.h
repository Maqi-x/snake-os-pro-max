#pragma once

#include <defs.h>
#include <font.h>
#include <fb.h>

typedef struct {
    const char* content;
    u32 len;
    color_t color;
    font_t* font;
} text_t;

#define T(FONT, COLOR, CONTENT)     \
    ((text_t) {                     \
        .content = (CONTENT ""),    \
        .len = sizeof(CONTENT) - 1, \
        .color = (COLOR),           \
        .font = (FONT),             \
    })

// if scale is 2, each glyph's pixel is drawn as a 2x2 square
void text_render(fb_t* fb, text_t* text, point_t point, u8 scale);
