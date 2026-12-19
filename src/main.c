#include <halt.h>
#include <defs.h>
#include <limine.h>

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

void smain(void) {
    volatile struct limine_framebuffer_response* response = framebuffer_request.response;

    if (!response || response->framebuffer_count == 0) halt();

    struct limine_framebuffer* framebuffer = response->framebuffers[0];
    if (framebuffer->memory_model != LIMINE_FRAMEBUFFER_RGB || framebuffer->bpp != 32)
        halt();

    u32* buffer = (u32*)framebuffer->address;
    u32 pitch = framebuffer->pitch / 4;

    for (u32 x = 0; x < 200; ++x)
        for (u32 y = 0; y < 200; ++y)
            buffer[y * pitch + x] = 0xFF0000;

    halt();
}
