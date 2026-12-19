; The bootloader entry

bits 32

; Multiboot 2 related shit
section .multiboot
  header_start:
    dd 0xe85250d6
    dd 0
    dd header_end - header_start
    dd 0x100000000 - (0xe85250d6 + 0 + (header_end - header_start))

    ; Framebuffer tag
    align 8
    dw 5           ; Type = 5
    dw 0           ; Flags = 0
    dd 20          ; Size = 20
    dd 1600        ; Preferred width
    dd 900         ; Preferred height
    dd 32          ; Preferred bpp

    ; End tag
    align 8
    dw 0           ; Type = 0
    dw 0           ; Flags = 0
    dd 8           ; Size = 8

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
