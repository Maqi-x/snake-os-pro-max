#pragma once

#include <defs.h>
#include <font.h>
#include <str.h>
#include <fb.h>

typedef struct {
    const char* content;
    u32 len;
    color_t color;
    font_t* font;
    u8 scale;
} text_t;

#define T(FONT, COLOR, CONTENT, ...) \
    ((text_t) {                      \
        .content = (CONTENT ""),     \
        .len = sizeof(CONTENT) - 1,  \
        .color = (COLOR),            \
        .font = (FONT),              \
        __VA_ARGS__                  \
    })

#define Td(FONT, COLOR, CONTENT, ...) \
    ((text_t) {                       \
        .content = (CONTENT),         \
        .len = strlen(CONTENT),       \
        .color = (COLOR),             \
        .font = (FONT),               \
        __VA_ARGS__                   \
    })

// if scale is 2, each glyph's pixel is drawn as a 2x2 square
void text_render(fb_t* fb, text_t* text, point_t point);

// Returns the rendered width of the text in pixels at the given scale.
u32 text_width(text_t* text);
