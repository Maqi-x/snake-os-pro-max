; The bootloader entry

bits 64

section .bss
  align 16
  stack_bottom:
    resb 16384
  stack_top:

section .text
  global start
  extern smain

start:
  cli
  mov rsp, stack_top
  and rsp, -16
  call smain

  cli
.halt:
  hlt
  jmp .halt
