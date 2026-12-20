#include <text.h>
#include <fb.h>

static inline bool pixel(glyph_t* glyph, u8 x, u8 y) {
    return (glyph->cols[x] >> y) & 1;
}

u32 text_width(text_t* text) {
    u32 width = 0;
    for (u32 i = 0; i < text->len; ++i) {
        uchar character = text->content[i];

        if (character < FONT_GLYPH_SHIFT) continue;
        if (character >= FONT_LAST_INDEX) continue;

        width += text->font->glyphs[character - FONT_GLYPH_SHIFT].width;
    }

    u8 scale = text->scale != 0 ? text->scale : 1;
    return width * scale;
}

void text_render(fb_t* fb, text_t* text, point_t point) {
    u8 scale = text->scale != 0 ? text->scale : 1;
    for (u32 i = 0; i < text->len; ++i) {
        uchar character = text->content[i];

        // we (probably) don't need to support any control codes
        if (character < FONT_GLYPH_SHIFT) continue;
        if (character >= FONT_LAST_INDEX) continue;

        glyph_t* glyph = &text->font->glyphs[character - FONT_GLYPH_SHIFT];

        for (u32 x = 0; x < glyph->width; ++x)
            for (u32 y = 0; y < FONT_HEIGHT; ++y)
                if (pixel(glyph, x, y))
                    fb_fill_rect(fb,
                        rect(point.x + x * scale, point.y + y * scale,
                             scale, scale),
                        text->color);

        point.x += glyph->width * scale;
    }
}
