.section .text.init
.globl _start
.type _start, @function
_start:
    la sp, _stack_top
    call main
    beqz a0, 1f
    li a0, 0x3333
    j 2f
1:
    li a0, 0x5555
2:
    li t0, 0x100000
    sw a0, 0(t0)
1:
    wfi
    j 1b
