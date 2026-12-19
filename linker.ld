OUTPUT_FORMAT(elf64-x86-64)
ENTRY(start)

PHDRS
 {
   text PT_LOAD FLAGS(5); /* r-x */
   data PT_LOAD FLAGS(6); /* rw- */
 }

SECTIONS
 {
   . = 0xffffffff80000000;
   . = ALIGN(CONSTANT(MAXPAGESIZE));

   .limine_requests : ALIGN(8) {
     KEEP(*(.limine_requests_start))
     KEEP(*(.limine_requests))
     KEEP(*(.limine_requests_end))
   } :text

   .text : ALIGN(CONSTANT(MAXPAGESIZE)) {
     *(.text*)
     *(.rodata*)
   } :text

   .data : ALIGN(CONSTANT(MAXPAGESIZE)) {
     *(.data*)
   } :data

   .bss : ALIGN(CONSTANT(MAXPAGESIZE)) {
     *(.bss*)
     *(COMMON)
   } :data
 }
