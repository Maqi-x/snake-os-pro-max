#pragma once

#include <defs.h>

#define FONT_HEIGHT 24
#define FONT_MAX_WIDTH 24

#define ASCII_CTRL_CODES 33
#define FONT_GLYPH_COUNT (128 - ASCII_CTRL_CODES)
#define FONT_GLYPH_SHIFT (ASCII_CTRL_CODES - 1) // excluding DEL (127)
                                                // I HATE ASCII.

#define FONT_LAST_INDEX (FONT_GLYPH_SHIFT + FONT_GLYPH_COUNT)

typedef struct {
    u8 width; // <= FONT_MAX_WIDTH

    // each bit is one pixel
    // requires FONT_HEIGHT <= 32
    // (and wastes 8 bytes per column)
    u32 cols[FONT_MAX_WIDTH];
} glyph_t;

// indexing: font[(uchar)c - FONT_GLYPH_SHIFT]
typedef struct {
    glyph_t glyphs[FONT_GLYPH_COUNT];
} font_t;

extern font_t font_zcool;
extern font_t font_sixtyfour;
