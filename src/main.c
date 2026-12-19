#include <bootinfo.h>
#include <halt.h>
#include <defs.h>

#define VGA ((short*)0xB8000)

void smain(u32 magic, u32 info) {
    unsigned i;

    for (i = 0; i < 80 * 10; ++i)
        if (magic == MB2_MAGIC)
            VGA[i] = 'Y' | (0x0F << 8);
        else
            VGA[i] = 'N' | (0x0F << 8);

    mb2_bootinfo_t* mb2bi = mb2_get(magic, info);
    bootinfo_t bi = bootinfo_from_mb2(mb2bi);

    ++i;
    for (const char* c = bi.bootloader.name; *c != '\0'; ++c) {
        VGA[i++] = *c | (0x0F << 8);
    }

    halt();
}
