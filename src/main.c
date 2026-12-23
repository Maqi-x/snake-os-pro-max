#include <limine.h>
#include <halt.h>
#include <time.h>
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

void snake_game(fb_t* fb);
void menu_screen(fb_t* fb);

void start() {
    init_timer();

    fb_t fb;
    if (!fb_from_limine_resp(&fb, framebuffer_request.response))
        halt();

    menu_screen(&fb);
    snake_game(&fb);

    panic(&fb, "Main game loop exited");
}
