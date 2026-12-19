#include <bootinfo.h>
#include <halt.h>
#include <defs.h>

#define VGA ((short*)0xB8000)

void smain(u32 magic, u32 info) {
    mb2_bootinfo_t* mb2bi = mb2_get(magic, info);

    bootinfo_t bi;
    bootinfo_from_mb2(&bi, mb2bi);

    if (bi.fb.type != 1) halt();
    bi.fb.buffer[123 * bi.fb.pitch + 321] = 0xFF0000;

    halt();
}
