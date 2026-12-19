#define MB2_MAGIC 0x36D76289

void smain(unsigned magic, unsigned info) {
    (void) info;

    for (unsigned i = 0; i < 80 * 25; ++i)
        if (magic == MB2_MAGIC)
            ((short*)0xB8000)[i] = 'Y' | (0x0F << 8);
        else
            ((short*)0xB8000)[i] = 'N' | (0x0F << 8);

    while (1) asm volatile ("hlt");
}
