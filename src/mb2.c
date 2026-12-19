#include <mb2.h>
#include <halt.h>

mb2_bootinfo_t* mb2_get(u32 magic, u32 info) {
    if (magic != MB2_MAGIC) halt();
    return (mb2_bootinfo_t*)(uptr)info;
}
