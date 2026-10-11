    .section .text.start
    .global _start
_start:
    mov.l   r0p,r0
    jmp     @r0
    nop
    .align 2
r0p: .long _entry
_entry:
    sts.l   pr,@-r15
    mov.l   r1p,r1
    jsr     @r1
    nop
    lds.l   @r15+,pr
    mov.l   r2p,r0
    jmp     @r0
    nop
    .align 2
r1p: .long _cdtest
r2p: .long 0x06004440
