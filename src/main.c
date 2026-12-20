#include <limine.h>
#include <halt.h>
#include <defs.h>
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

    fb_fill_rect(&fb, rect(.x = 100, .y = 100, .w = 180, .h = 180), color(240, 20,  20));
    fb_fill_rect(&fb, rect(.x = 300, .y = 100, .w = 100, .h = 100), color(20,  240, 20));
    fb_fill_rect(&fb, rect(.x = 420, .y = 100, .w = 50,  .h = 50),  color(20,  20,  240));
    fb_fill_rect(&fb, rect(.x = 490, .y = 100, .w = 25,  .h = 25),  color(240, 240, 20));


    halt();
}
