! frame counter: the 1ST frame routine's call to 0x0600E722 (literal at 0x06011484) comes here
    .text
    .global _start
_start:
    mov.l   cnt,r0
    mov.l   @r0,r1
    add     #1,r1
    mov.l   r1,@r0
    mov.l   orig,r0
    jmp     @r0
    nop
    .align 2
cnt:  .long 0x22791000
orig: .long 0x0600E722
