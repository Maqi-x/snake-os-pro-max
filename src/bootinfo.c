#include <bootinfo.h>

bootinfo_t bootinfo_from_mb2(mb2_bootinfo_t* mb2bi) {
    bootinfo_t bi;

    // do not ask me how this works, please.
    for (mb2_tag_t* tag = (mb2_tag_t*)((u8*)mb2bi + 8);
         tag->type != MB2_TAG_END;
         tag = (mb2_tag_t*)((u8*)tag + ((tag->size + 7) & ~7)))

        switch (tag->type) {
        case MB2_TAG_BOOTLOADER_NAME:
            bi.bootloader.name = (char*)tag->data;
        //case MB2_TAG_FRAMEBUFFER:
            // TODO
        }

    return bi;
}
