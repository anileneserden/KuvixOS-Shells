.global _start
.extern shell_main

.section .text._start
_start:
    xor %rbp, %rbp
    andq $-16, %rsp
    call shell_main

.loop:
    cli
    hlt
    jmp .loop