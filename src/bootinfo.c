#include <bootinfo.h>

void bootinfo_from_mb2(bootinfo_t* bi, mb2_bootinfo_t* mb2bi) {
    // do not ask me how this works, please.
    for (mb2_tag_t* tag = (mb2_tag_t*)((u8*)mb2bi + 8);
         tag->type != MB2_TAG_END;
         tag = (mb2_tag_t*)((u8*)tag + ((tag->size + 7) & ~7)))

        switch (tag->type) {
        case MB2_TAG_BOOTLOADER_NAME:
            bi->bootloader.name = (char*)tag->data;
            break;
        case MB2_TAG_FRAMEBUFFER:
            bi->fb.buffer = (u32*)(uptr)tag->fb.addr;
            bi->fb.pitch  = tag->fb.pitch / 4;
            bi->fb.width  = tag->fb.width;
            bi->fb.height = tag->fb.height;
            bi->fb.bpp    = tag->fb.bpp;
            bi->fb.type   = tag->fb.type;
            break;
        }
}
