#include <limine.h>
#include <halt.h>
#include <defs.h>
#include <text.h>
#include <fb.h>

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
};

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

void start() {
    fb_t fb;
    fb_from_limine_resp(&fb, framebuffer_request.response);

    fb_fill_rect(&fb, rect(.x = 100, .y = 100, .w = 16, .h = 16), color(240, 20,  20));
    fb_fill_rect(&fb, rect(.x = 150, .y = 100, .w = 32, .h = 32), color(20,  240, 20));
    fb_fill_rect(&fb, rect(.x = 250, .y = 100, .w = 48, .h = 48), color(20,  20,  240));
    fb_fill_rect(&fb, rect(.x = 370, .y = 100, .w = 64, .h = 64), color(240, 240, 20));
    fb_fill_rect(&fb, rect(.x = 480, .y = 100, .w = 80, .h = 80), color(240, 240, 240));

    fb_fill_rect(&fb, rect(.x = 100, .y = 200, .w = 24,  .h = 24),  color(240, 20,  20));
    fb_fill_rect(&fb, rect(.x = 150, .y = 200, .w = 48,  .h = 48),  color(20,  240, 20));
    fb_fill_rect(&fb, rect(.x = 250, .y = 200, .w = 72,  .h = 72),  color(20,  20,  240));
    fb_fill_rect(&fb, rect(.x = 370, .y = 200, .w = 96,  .h = 96),  color(240, 240, 20));
    fb_fill_rect(&fb, rect(.x = 480, .y = 200, .w = 120, .h = 120), color(240, 240, 240));

    fb_fill_rect(&fb, rect(.x = 100, .y = 350, .w = 32, .h = 32), color(240, 20,  20));
    fb_fill_rect(&fb, rect(.x = 150, .y = 350, .w = 64, .h = 64), color(20,  240, 20));
    fb_fill_rect(&fb, rect(.x = 250, .y = 350, .w = 96, .h = 96), color(20,  20,  240));
    fb_fill_rect(&fb, rect(.x = 400, .y = 350, .w = 128, .h = 128), color(240, 240, 20));

    text_t hello = T(&font_zcool, color(255, 255, 255), "Hello, world!");
    text_t goodbye = T(&font_sixtyfour, color(255, 255, 255), "Goodbye, world!");

    text_render(&fb, &hello, point(.x = 100, .y = 500), 1);
    text_render(&fb, &goodbye, point(.x = 100, .y = 580), 1);

    text_render(&fb, &hello, point(.x = 300, .y = 500), 2);
    text_render(&fb, &goodbye, point(.x = 100, .y = 680), 2);

    text_render(&fb, &hello, point(.x = 500, .y = 550), 3);

    halt();
}
