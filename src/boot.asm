; The bootloader entry

bits 32

; Multiboot 2 related shit
section .multiboot
  header_start:
    dd 0xe85250d6
    dd 0
    dd header_end - header_start
    dd 0x100000000 - (0xe85250d6 + 0 + (header_end - header_start))

    align 8
    dw 0
    dw 0
    dd 8
  header_end:

; The stack
section .bss
  align 16
  stack_bottom:
    resb 16384
  stack_top:

section .text
  global start
  extern smain

  start:
    cli                ; Clear interrupts
    mov esp, stack_top ; Set the stack pointer

    ; Call the main function (from /src/main.c)
    push ebx
    push eax
    call smain

    ; Halt the proccessor
    hlt
