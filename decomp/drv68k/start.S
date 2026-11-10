| The sound driver's start-up: the only assembly of the C driver (decomp/drv68k/README.md "The whole driver").
| C can't set the stack pointer, so the reset vector (and the fault handlers' "start again", top.c) come here: interrupts
| off, the stack at 0xA000 (the top of the work area, below the area lists), then the C reset, which never returns.
| The original's reset (0x1000) also zeroes D0-D7/A0-A4 first; nothing reads them, so C has no need to.
        .section .text.start,"ax"
        .globl  drv_start
drv_start:
        move.w  #0x2700,%sr
        lea     0xA000,%sp
        jmp     drv_reset
