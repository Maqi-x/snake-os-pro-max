#include <text.h>
#include <fb.h>

static inline bool pixel(glyph_t* glyph, u8 x, u8 y) {
    return (glyph->cols[x] >> y) & 1;
}

void text_render(fb_t* fb, text_t* text, point_t point, u8 scale) {
    if (fb == 0 || text == 0 || text->content == 0 || text->font == 0)
        return;

    for (u32 i = 0; i < text->len; ++i) {
        uchar character = text->content[i];

        if (character < FONT_GLYPH_SHIFT || character >= FONT_LAST_INDEX)
            continue; // we (probably) don't need to support any control codes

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
