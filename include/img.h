#pragma once

#include <defs.h>
#include <fb.h>

// a very inefficient format
// though it works for pixel art
typedef struct {
    u32 w, h;
    color_t* data;
} img_t;

static inline void img_render(
    fb_t* fb, img_t* img, point_t point,
    u8 scale, color_t mod
) {
    if (scale == 0) scale = 1;

    for (u32 x = 0; x < img->w; ++x)
        for (u32 y = 0; y < img->h; ++y)
            fb_fill_rect(fb,
                rect(point.x + x * scale, point.y + y * scale,
                     scale, scale),
                fb_colormod(img->data[y * img->w + x], mod)
            );
}

extern img_t
    img_snake,
    img_panic;
