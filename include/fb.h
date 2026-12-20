#pragma once

#include <limine.h>
#include <defs.h>

typedef struct {
    volatile u32* buffer;
    u32 width;
    u32 height;
    u8  bpp;
    u16 pitch;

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

typedef struct {
    u8 r, g, b;
} color_t;

bool fb_from_limine(fb_t* fb, volatile const struct limine_framebuffer* lfb);
bool fb_from_limine_resp(fb_t* fb, volatile const struct limine_framebuffer_response* resp);

void fb_draw_pixel(fb_t* fb, point_t point, color_t color);
void fb_draw_rect (fb_t* fb, rect_t rect,   color_t color);
void fb_fill_rect (fb_t* fb, rect_t rect,   color_t color);

#define point(...) ((point_t) { __VA_ARGS__ })
#define rect(...)  ((rect_t)  { __VA_ARGS__ })
#define color(...) ((color_t) { __VA_ARGS__ })
