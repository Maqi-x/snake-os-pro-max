#pragma once

#include <limine.h>
#include <defs.h>

#define FB_WIDTH  1280
#define FB_HEIGHT 720

typedef struct {
    volatile u32* buffer;

    u8  bpp;
    u16 pitch;

    u32 actual_width;
    u32 actual_height;

    struct {
        u8 r, g, b;
    } mask_size;
    struct {
        u8 r, g, b;
    } mask_shift;
} fb_t;

typedef struct {
    u32 x, y;
} point_t;

typedef struct {
    u32 x, y;
    u32 w, h;
} rect_t;

// (235, 0, 254) is a sentinel value "transparent"
typedef struct {
    u8 r, g, b;
} color_t;

bool fb_from_limine(fb_t* fb, volatile const struct limine_framebuffer* lfb);
bool fb_from_limine_resp(fb_t* fb, volatile const struct limine_framebuffer_response* resp);

void fb_draw_pixel(fb_t* fb, point_t point, color_t color);
void fb_draw_rect (fb_t* fb, rect_t  rect,  color_t color);
void fb_fill_rect (fb_t* fb, rect_t  rect,  color_t color);

void fb_paint(fb_t* fb, color_t color);

#define point(...) ((point_t) { __VA_ARGS__ })
#define rect(...)  ((rect_t)  { __VA_ARGS__ })
#define color(...) ((color_t) { __VA_ARGS__ })

#define FB_TRANSPARENT color(235, 0, 254)
static inline bool fb_is_transparent(color_t c) {
    return c.r == 235 && c.g == 0 && c.b == 254;
}

static inline color_t fb_colormod(color_t x, color_t y) {
    if (fb_is_transparent(x)) return FB_TRANSPARENT;
    if (fb_is_transparent(y)) return FB_TRANSPARENT;

    return color(
        .r = (u8)(((u16)x.r * y.r) / 255),
        .g = (u8)(((u16)x.g * y.g) / 255),
        .b = (u8)(((u16)x.b * y.b) / 255),
    );
}

#define FB_WHITE  color(255, 255, 255)
#define FB_BLACK  color(0,   0,   0  )
#define FB_RED    color(255, 0,   0  )
#define FB_GREEN  color(0,   255, 0  )
#define FB_BLUE   color(0,   0,   255)
#define FB_YELLOW color(255, 255, 0  )
#define FB_ORANGE color(255, 165, 0  )
#define FB_PURPLE color(128, 0,   128)
#define FB_CYAN   color(0,   255, 255)
#define FB_PINK   color(255, 192, 203)
#define FB_GRAY   color(128, 128, 128)
