#include <limine.h>
#include <halt.h>
#include <defs.h>
#include <text.h>
#include <img.h>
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

#define BG_COLOR color(4, 128, 37)

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

void start() {
    fb_t fb;
    fb_from_limine_resp(&fb, framebuffer_request.response);

    fb_fill_rect(&fb, rect(0, 0, fb.width, fb.height), BG_COLOR);

    text_t title = T(&font_sixtyfour, FB_WHITE, "SnakeOS Pro Max", .scale = 2);
    text_t subtitle = T(&font_zcool,  FB_WHITE, "(Extended 2027 edition)");

    u32 width = text_width(&title);
    u32 x = fb.width / 2 - width / 2;

    text_render(&fb, &title,    point(.x = x,     .y = 25));
    text_render(&fb, &subtitle, point(.x = x + 5, .y = 95));

    img_render(&fb, &img_snake, point(fb.width - img_snake.w * 12 - 35, fb.height - img_snake.h * 12 - 45), 12);

    halt();
}
