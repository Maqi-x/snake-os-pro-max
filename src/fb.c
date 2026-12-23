#include <fb.h>

bool fb_from_limine(fb_t* fb, volatile const struct limine_framebuffer* lfb) {
    if (lfb->memory_model != LIMINE_FRAMEBUFFER_RGB)
        return false;

    if (lfb->bpp != 32)
        return false;

    fb->buffer = (volatile u32*)lfb->address;

    fb->bpp   = (u8)lfb->bpp;
    fb->pitch = lfb->pitch / 4;

    fb->actual_width  = (u32)lfb->width;
    fb->actual_height = (u32)lfb->height;

    fb->mask_size.r = lfb->red_mask_size;
    fb->mask_size.g = lfb->green_mask_size;
    fb->mask_size.b = lfb->blue_mask_size;

    fb->mask_shift.r = lfb->red_mask_shift;
    fb->mask_shift.g = lfb->green_mask_shift;
    fb->mask_shift.b = lfb->blue_mask_shift;

    return true;
}

bool fb_from_limine_resp(fb_t* fb, volatile const struct limine_framebuffer_response* resp) {
    if (resp->framebuffer_count == 0) return false;
    return fb_from_limine(fb, resp->framebuffers[0]);
}

// source: https://wiki.osdev.org/Limine_Bare_Bones
static uint32_t fb_channel(uint8_t value, uint8_t mask_size, uint8_t mask_shift) {
    uint64_t max = ((uint64_t)1 << mask_size) - 1;
    return (uint32_t)((value * max / 255) << mask_shift);
}

static inline u32 c(fb_t* fb, color_t color) {
    return fb_channel(color.r, fb->mask_size.r, fb->mask_shift.r)
         | fb_channel(color.g, fb->mask_size.g, fb->mask_shift.g)
         | fb_channel(color.b, fb->mask_size.b, fb->mask_shift.b);
}

static u32 s(u32 component, u32 actual_size, u32 logical_size) {
    return component * actual_size / logical_size;
}

void fb_draw_pixel(fb_t* fb, point_t point, color_t color) {
    if (fb_is_transparent(color)) return;

    u32 sx = s(point.x,     fb->actual_width,  FB_WIDTH);
    u32 sy = s(point.y,     fb->actual_height, FB_HEIGHT);
    u32 w  = s(point.x + 1, fb->actual_width,  FB_WIDTH)  - sx;
    u32 h  = s(point.y + 1, fb->actual_height, FB_HEIGHT) - sy;

    u32 pixel = c(fb, color);

    for (u32 x = sx; x < sx + w; ++x)
        for (u32 y = sy; y < sy + h; ++y)
            fb->buffer[y * fb->pitch + x] = pixel;
}

void fb_draw_rect(fb_t* fb, rect_t rect, color_t color); // TODO

void fb_fill_rect(fb_t* fb, rect_t rect, color_t color) {
    for (u32 x = rect.x; x < rect.x + rect.w; ++x)
        for (u32 y = rect.y; y < rect.y + rect.h; ++y)
            fb_draw_pixel(fb, point(x, y), color);
}

void fb_paint(fb_t* fb, color_t color) {
    fb_fill_rect(fb, rect(0, 0, FB_WIDTH, FB_HEIGHT), color);
}
