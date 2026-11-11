/* 1ST (S3 V1.001): the graphics library, part 1 (0x06004030-0x06004D53): the interrupt handlers of the video and DMA
 * ends, the SMPC (system manager and peripheral control) command queue, the shadow copies of its port registers and the
 * lock around them (10 Nov 2026). Mostly assembly in the original; the C keeps every hardware access and its order.
 * What can't be written in C (the original's tas.b, or.b @(r0,gbr) read-modify-write, MACH/MACL and GBR saves around
 * the callbacks) is listed in the report.
 *
 * The work area's fields used here (SGL_GBR + offset, 1st_sgl.h):
 *   +18/+19  two bytes from the display set-up (sgl_init): the frame period and the count down of it (+19: 0 while a
 *            frame is "due", counted down by the V-blank-out handler, up again by its end)
 *   +20      callback of the V-blank-in handler (called after the DMA starts), +832 the one after the SMPC work
 *   +24, +26, +27, +34, +176, +182, +196  frame state: bit 4/7 of +176 the display mode, +27 bit 0/1 "hold" flags
 *   +185..+189  DMA end flags (bit 2 set by the end interrupt of channels 0-2: +187, +188, +189)
 *   0x060FFF90/F94  head and tail of the SMPC command ring (32 bytes at 0x06004F20)
 *   0x060FFFB8  the lock (bit 7), 0xFFBA SMPC status bits, 0xFFC0..FFC4 shadows of the port registers
 * The variables at 0x06004F10.. (buffer pointers, stride) belong to the next part's data. */
#include "sf3.h"
#include "1st_sgl.h"

/* words the code reads or rewrites in the original's code area */
KEEP(0x060042CC)
KEEP(0x0600433C)
/* the table of SMPC command records (4 bytes each) after sgl_cmd_entry, the table of routines after sgl_smpc_cmd */
KEEP(0x06004608)
KEEP(0x06004C70)
/* words a scene patches by address (10 Nov 2026): the DMA test (sc_dma_level2, lib_town2.c; S3 X1DREAM 0x060609F4,
 * X1ENDING, X1SAMPLE, S2's and PD's copies; run at the scene's start only with flag 0x151, a debug flag) copies the
 * halfword at 0x06004062 over 0x06004074 and makes any of the words 0x06004328-0x06004334 holding 0x25FE0020 (SCU DMA
 * level 1) 0x25FE0040 (level 2). Written for an older SGL (S1's 1ST: the DMA 1 end handler's mov #1,r0 over the DMA 2
 * one's mov #2,r0, and the V-blank-out handler's level 1 literal); in S3 it copies sgl_isr_dma1_end's rts over
 * sgl_isr_dma2_end's mov #2,r0 (a handler never entered after it: SGL starts no level 2 DMA there, +189 stays 4) and
 * the four words are code (the literal is at 0x0600437C). With the C at 0x06004074 the copy (a nop from 0x06004042's
 * emptied slot) took sgl_isr_dma2_end's rts: so both words stay the original's, sgl_isr_dma2_end's C moves (a bra in
 * its 8 bytes) and the copy lands in its kept original tail. The S1 port's copy (lib_scnpipe_s1.c) reads 0x0600404A:
 * its target is the same kept word. The four words are kept already from 0x060042CC on: marked for the test too. */
KEEP(0x06004062)
KEEP(0x06004074)
KEEP(0x06004328)

/* the work area at its fixed address, for the handlers that set GBR themselves (SGL_G* follow the caller's GBR) */
#define SGA8(d)  (*(volatile u8 *)(SGL_GBR + (d)))
#define SGA16(d) (*(volatile u16 *)(SGL_GBR + (d)))
#define SGA32(d) (*(volatile u32 *)(SGL_GBR + (d)))

/* on-chip registers (SH7604): free-running timer, DMA controller channel 1 */
#define SGL_FRC() ({ u32 h_ = MEM8(0xFFFFFE12); u32 l_ = MEM8(0xFFFFFE13); (s16)((h_ << 8) | l_); })
#define DMA1_SAR    MEM32(0xFFFFFF90)
#define DMA1_DAR    MEM32(0xFFFFFF94)
#define DMA1_TCR    MEM32(0xFFFFFF98)
#define DMA1_CHCR   MEM32(0xFFFFFF9C)
#define DMA_DMAOR   MEM32(0xFFFFFFB0)
#define DMA1_DRCR   MEM8(0xFFFFFE72)
/* VDP1 and VDP2 */
#define VDP1_FBCR   MEM16(0x25D00002)
#define VDP1_EDSR   MEMS16(0x25D00010)
#define VDP2_TVSTAT MEM16(0x25F80004)
#define VDP2_HCNT   MEMS16(0x25F80008)
#define VDP2_VCNT   MEMS16(0x25F8000A)
/* SCU: DMA levels 1 and 2 (write address, add value, enable, mode), the DSP's program control and the interrupt status */
#define SCU_D1W     MEM32(0x25FE0024)
#define SCU_D1AD    MEM32(0x25FE002C)
#define SCU_D1EN    MEM32(0x25FE0030)
#define SCU_D1MD    MEM32(0x25FE0034)
#define SCU_D2W     MEM32(0x25FE0044)
#define SCU_D2AD    MEM32(0x25FE004C)
#define SCU_D2EN    MEM32(0x25FE0050)
#define SCU_D2MD    MEM32(0x25FE0054)
#define SCU_PPAF    MEM32(0x25FE0080)
#define SCU_IST     MEM32(0x25FE00A4)
/* SMPC: status flag, command register, the port registers */
#define SMPC_SR     MEM8(0x20100061)
#define SMPC_SF     MEM8(0x20100063)
#define SMPC_COMREG MEM8(0x2010001F)
#define SMPC_PDR1   MEM8(0x20100075)
#define SMPC_PDR2   MEM8(0x20100077)
#define SMPC_DDR1   MEM8(0x20100079)
#define SMPC_DDR2   MEM8(0x2010007B)
#define SMPC_IOSEL  MEM8(0x2010007D)
#define SMPC_EXLE   MEM8(0x2010007F)

/* this part's own state */
#define SGL_LOCK        MEM8(0x060FFFB8)      /* bit 7: held */
#define SGL_RING_HEAD   MEM32(0x060FFF90)     /* the SMPC command ring: head (next free), */
#define SGL_RING_TAIL   MEM32(0x060FFF94)     /*  tail (next to run); 32 command bytes at 0x06004F20, 0xFF ends */
#define SGL_RING(i)     (*(volatile s8 *)(0x06004F20 + (i)))
#define SGL_CMD_BYTE    MEM8(0x060FFFBC)      /* the byte the ring's push appends after its mark */
#define SGL_STATUS      MEM8(0x060FFFBA)      /* bit 0 (cleared by the tick), bit 1 busy, bit 2 toggled per queue run */
#define SGL_TICKS       MEM8(0x060FFFBB)
#define SGL_PENDING     MEM8(0x060FFFB9)
#define SGL_FLAGS       MEM8(0x060FFFBF)
#define SGL_SHADOW_DDR1 MEM8(0x060FFFC0)
#define SGL_SHADOW_DDR2 MEM8(0x060FFFC1)
#define SGL_SHADOW_IO   MEM8(0x060FFFC2)      /* IOSEL's shadow */
#define SGL_SHADOW_EX   MEM8(0x060FFFC3)      /* EXLE's shadow */
#define SGL_SHADOW_MODE MEM8(0x060FFFC4)
#define SGL_REC_COUNT   MEM32(0x060FFF9C)     /* bytes of the 7-byte records written so far this frame */
#define SGL_BUF         MEM32(0x06004F14)     /* the record buffer */
#define SGL_DST         MEM32(0x06004F18)     /* the 15-cell destination */
#define SGL_STRIDE      MEM16(0x06004F1C)     /*  and its stride */
#define SGL_CNT_A       MEM8(0x06004F1E)
#define SGL_CNT_B       MEM8(0x06004F1F)
#define SGL_DSP_STATUS  MEM16(0x060042CC)     /* the DSP's state (1st.c): 0 idle, 1 and 2 after its end */
#define SGL_HOOK        MEM32(0x0600433C)     /* one-shot function the V-blank-out handler runs once */

#define sgl_irq_set     ((void (*)(s32, u32))MEM32(0x06000300))   /* the BIOS: a function for an interrupt vector */
#define sgl_dsp_irq     CALLF(FN(0x060103EC), void, (void))
#define sgl_sound_poll  CALLF(0x0602137C, s32, (s32, s32))
#define sgl_f5488       FN(0x06005488)
#define SGL_VT          MEM32(0x06000300)

ORIG(0x060041A6) void sgl_dma1_start(u32 src, u32 dst, u32 count);
ORIG(0x0600443C) void sgl_nop(void);
ORIG(0x06004440) s32 sgl_lock_try(void);
ORIG(0x0600444A) s32 sgl_lock_release(s32 v);
ORIG(0x060044CC) u8 sgl_port1_get(void);
ORIG(0x060044D4) u8 sgl_port2_get(void);
ORIG(0x060044F8) s32 sgl_iosel_bit0_clear(void);
ORIG(0x06004502) s32 sgl_iosel_bit1_clear(void);
ORIG(0x0600457C) s32 sgl_ex_bit0_clear(void);
ORIG(0x06004586) s32 sgl_ex_bit1_clear(void);
ORIG(0x06004590) s32 sgl_ex_bit0_set(u32 on);
ORIG(0x060045C0) s32 sgl_ex_bit1_set(u32 on);
ORIG(0x060045F8) u32 sgl_cmd_entry(u32 idx);
ORIG(0x060046CC) void sgl_record_put(u32 b);
ORIG(0x06004734) void sgl_port_poll(void);
ORIG(0x0600479C) void sgl_cells_clear(void);
ORIG(0x060048C6) s32 sgl_status_bit2_set(void);
ORIG(0x060048D2) s32 sgl_status_busy(void);
ORIG(0x06004938) void sgl_tick(void);
ORIG(0x06004960) s32 sgl_cells_run(u32 *srcp, u32 *dstp);
ORIG(0x06004A00) s32 sgl_cells_frame_a(void);
ORIG(0x06004A62) s32 sgl_cells_frame_b(void);
ORIG(0x06004AD8) void sgl_isr_work(void);
ORIG(0x06004BB0) void sgl_flush_work(void);
ORIG(0x06004C34) s32 sgl_smpc_cmd(u32 rec, u32 wait);
ORIG(0x06004C96) s32 sgl_mode_bit1_set(u32 on);
ORIG(0x06004CD6) s32 sgl_mode_lo_set(u32 v);
ORIG(0x06004D14) s32 sgl_mode_hi_set(u32 v);

/* DMA end interrupts (channels 0 and 1 and 2 of the SCU): the end flag, bit 1 and 2 of its byte */
ORIG(0x06004030) void sgl_isr_dma0_end(void)
{
    SGA8(187) |= 6;
}

/* channel 1's end also calls the DSP's interrupt routine when the DSP's state is set */
ORIG(0x06004042) void sgl_isr_dma1_end(void)
{
    SGA8(188) |= 6;
    if (SGL_DSP_STATUS) sgl_dsp_irq();
}

ORIG(0x0600406C) void sgl_isr_dma2_end(void)
{
    SGA8(189) |= 6;
}

/* V-blank-in interrupt: with interrupts open (SR 0), the timer read, the VDP2 copy (the table at 0x060FFCC0 into
 * VDP2's registers) and the two 48-word VDP1 copies when the frame is due, the SCU DMA of level 2 started (after
 * waiting for the last one's end flag), the callback at +20, the port poll; then, once the frame time has gone
 * (a wait of 68-count loops on the timer), the queue work and the callback at +832. The original also saves
 * MACH, MACL and sets GBR to the work area for the callbacks: the C can't (report). */
SAVEMAC(0x0600407E)
ORIG(0x0600407E) void sgl_isr_vblank_in(void)
{
    u32 sr;
    void *gbr = __builtin_thread_pointer();
    SGL_SR_GET(sr);
    SGL_SR_SET(0);
    __builtin_set_thread_pointer((void *)SGL_GBR);
    SGA16(182) = (u16)SGL_FRC();
    if (!SGA8(19) && !(SGA8(27) & 1)) {
        sgl_dma1_start(0x060FFCC0, 0x25F80000, 0x90);
        if ((SGA16(224) & 0x30) && (SGA8(204) & 1)) {
            u32 src = SGA32(532);
            sgl_dma1_start(0x060FFE1C, src, 48);
            sgl_dma1_start(0x060FFE1C + 104, src + 0x80, 48);
        }
        while ((DMA1_CHCR & 3) == 1) ;
    }
    if (SGA8(26)) {
        while (!(SGA8(189) & 4)) {
            volatile u32 w;
            for (w = 48; w; w--) ;
        }
        SCU_D2EN = 0;
        SCU_D2W = MEM32(0x060214A4);
        SCU_D2AD = 0x101;
        SCU_D2MD = 0x01000007;
        SGA8(189) = 8;
        SCU_D2EN = 0x101;
        SGA16(24) = 0;
        SGA8(26) = 0;
    }
    ((void (*)(void))SGA32(20))();
    sgl_port_poll();
    if (!SGA8(19)) {
        for (;;) {
            volatile u32 w;
            s32 d = SGL_FRC();
            if ((u32)(d - (s16)SGA16(182)) >= 68) break;
            for (w = 68; w; w--) ;
        }
        sgl_isr_work();
    }
    ((void (*)(void))SGA32(832))();
    __builtin_set_thread_pointer(gbr);
    SGL_SR_SET(sr);
}

/* starts the SH-2's DMA channel 1 (word copies, count in words) after the last one ended */
ORIG(0x060041A6) void sgl_dma1_start(u32 src, u32 dst, u32 count)
{
    while ((DMA1_CHCR & 3) == 1) ;
    (void)DMA_DMAOR;
    DMA1_CHCR = 0;
    DMA1_DRCR = 0;
    DMA1_SAR = src;
    DMA1_DAR = dst;
    DMA1_TCR = count;
    DMA1_CHCR = 0x5601;
    DMA_DMAOR = 9;
}

/* V-blank-out interrupt (SR 0 while it runs): sets VDP1's frame-buffer change mode for the display mode (+176: bit 4
 * interlace, bit 7 draw end wait) and the count down in +19, starts the SCU DMA of level 1 when due (waiting for the
 * last end flag, restarting the DSP when its state is set), runs the queue flush, counts the frame, reads the
 * horizontal counter, and runs the one-shot hook once. */
SAVEMAC(0x060041D4)
ORIG(0x060041D4) void sgl_isr_vblank_out(void)
{
    u32 sr;
    u8 mode;
    void *gbr = __builtin_thread_pointer();
    SGL_SR_GET(sr);
    SGL_SR_SET(0);
    __builtin_set_thread_pointer((void *)SGL_GBR);
    mode = SGA8(176);
    if (mode & 0x10) {
        VDP1_FBCR = ((VDP2_TVSTAT & 2) + 4) << 1;
        if (SGA8(27) & 2) goto done;
        goto due;
    }
    if (mode & 0x80) {
        s32 edsr;
        if (SGA8(19)) goto done;
        edsr = VDP1_EDSR;
        if (SGA8(27) & 2) goto done;
        if (!(edsr & 2)) goto count;
        if (!MEMS8(0x260FFCA8)) goto count;
        VDP1_FBCR = 3;
        goto start;
    }
    if (SGA8(27) & 2) goto done;
    if ((s8)SGA8(18) == 1) {
        VDP1_FBCR = 0;
        goto due;
    }
    if ((s8)SGA8(19) == 1) {
        VDP1_FBCR = 2;
        goto done;
    }
    if ((s8)SGA8(19) > 0) goto done;
    VDP1_FBCR = 3;
    goto start;
due:
    if (SGA8(19)) goto done;
    if (!MEMS8(0x260FFCA8)) goto count;
start:
    while (!(SGA8(188) & 4)) {
        volatile u32 w;
        for (w = 48; w; w--) ;
    }
    if (MEMS16(0x06021516)) {
        u32 st;
        SCU_PPAF = 0;
        while (SCU_PPAF & 0x08010000) ;
        (void)SCU_PPAF;
        st = (SCU_IST & 0x20) ? 2 : 1;
        SGL_DSP_STATUS = st;
        MEM16(0x06021516) = st;
    }
    SCU_D1EN = 0;
    SGA8(168) = 0;
    SCU_D1W = MEM32(0x06021488);
    SCU_D1AD = 0x101;
    SCU_D1MD = 0x01000007;
    SGA8(188) = 8;
    SCU_D1EN = 0x101;
    goto done;
count:
    SGA8(19) = ((SGA8(176) & 0x10) >> 4) + 1;
done:
    sgl_flush_work();
    SGL_SR_SET(sr);
    SGA8(19) = SGA8(19) - 1;
    SGA16(196) = (u16)VDP2_HCNT;
    SGA16(34) = SGA16(34) + 1;
    if (SGL_HOOK) {
        u32 f = SGL_HOOK;
        SGL_HOOK = 0;
        ((void (*)(void))f)();
    }
    __builtin_set_thread_pointer(gbr);
}

/* the display set-up (called once at boot with the display mode and frame period): the period (a negative one sets
 * +176 bit 7) into +18/+19 as (period, period - 1), an even one when the mode is 16 or more; the interrupt vectors
 * of the V-blank ends (64 and 65), the DMA ends (75, 74, 73) and the SMPC (71) through the BIOS; the end flags to 4,
 * the frame counters cleared, the free-running timer's flag cleared and its clock select set to 2, the callbacks to
 * the empty function */
ORIG(0x0600438C) void sgl_init(s32 mode, s32 period)
{
    u32 m = SGL_G8(176) & 31;
    if (period < 0) {
        m |= 128;
        period = -period;
    }
    SGL_G8(176) = m;
    if (!period) period = 1;
    if (mode >= 16) period = (period + 1) & ~1;
    SGL_G16(18) = (u16)((((u32)period & 0xFF) << 8) | (period - 1));
    sgl_irq_set(64, FN(0x0600407E));
    sgl_irq_set(65, FN(0x060041D4));
    sgl_irq_set(75, FN(0x06004030));
    sgl_irq_set(74, FN(0x06004042));
    sgl_irq_set(73, FN(0x0600406C));
    SGL_G8(185) = 4;
    SGL_G8(186) = 4;
    SGL_G8(187) = 4;
    SGL_G8(188) = 4;
    SGL_G8(189) = 4;
    SGL_G32(852) = 0;
    SGL_G32(872) = 0;
    sgl_irq_set(71, sgl_f5488);
    SGL_G8(26) = 0;
    SGL_G16(24) = 0;
    SGL_G16(34) = 0;
    SGL_G8(27) = 0;
    MEM8(0xFFFFFE11) = 0;
    MEM8(0xFFFFFE16) = 2;
    SGL_G32(832) = FN(0x0600443C);
    SGL_G32(20) = FN(0x0600443C);
    SGL_G32(972) = FN(0x0600443C);
}

/* the empty function every callback starts as */
ORIG(0x0600443C) void sgl_nop(void)
{
}

/* the lock's try: bit 7 set (the original's tas.b), 0 when it was free, -1 when held */
ORIG(0x06004440) s32 sgl_lock_try(void)
{
    return SGL_TAS(0x060FFFB8) ? -1 : 0;
}

/* frees the lock; returns its argument (the callers pass their result through) */
ORIG(0x0600444A) s32 sgl_lock_release(s32 v)
{
    SGL_LOCK = 0;
    return v;
}

/* the shadows of the two direction registers, bits 0-6 */
ORIG(0x06004458) u8 sgl_ddr1_shadow(void)
{
    return SGL_SHADOW_DDR1 & 127;
}

ORIG(0x06004460) u8 sgl_ddr2_shadow(void)
{
    return SGL_SHADOW_DDR2 & 127;
}

/* port 1's direction register (and its shadow) set to bits 0-6 of v when the lock is free and the SMPC isn't busy:
 * 0 done, -1 not */
ORIG(0x06004468) s32 sgl_ddr1_set(u32 v)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    r = sgl_status_busy();
    if (!r) {
        SGL_SHADOW_DDR1 = v & 127;
        SMPC_DDR1 = v & 127;
    }
    return sgl_lock_release(r);
}

ORIG(0x06004492) s32 sgl_ddr2_set(u32 v)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    r = sgl_status_busy();
    if (!r) {
        SGL_SHADOW_DDR2 = v & 127;
        SMPC_DDR2 = v & 127;
    }
    return sgl_lock_release(r);
}

/* the ports' data registers, bits 0-6 */
ORIG(0x060044CC) u8 sgl_port1_get(void)
{
    return SMPC_PDR1 & 127;
}

ORIG(0x060044D4) u8 sgl_port2_get(void)
{
    return SMPC_PDR2 & 127;
}

ORIG(0x060044DC) void sgl_port1_put(u32 v)
{
    SMPC_PDR1 = v & 127;
}

ORIG(0x060044E6) void sgl_port2_put(u32 v)
{
    SMPC_PDR2 = v & 127;
}

/* IOSEL's shadow: 1 when bit 0 (bit 1) is clear */
ORIG(0x060044F8) s32 sgl_iosel_bit0_clear(void)
{
    return !(SGL_SHADOW_IO & 1);
}

ORIG(0x06004502) s32 sgl_iosel_bit1_clear(void)
{
    return !(SGL_SHADOW_IO & 2);
}

/* IOSEL bit 0 (bit 1) set for 0, cleared for non-zero; the shadow and the register written; 0 done, -1 busy or the
 * lock held */
ORIG(0x0600450C) s32 sgl_iosel_bit0_set(u32 on)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    r = sgl_status_busy();
    if (!r) {
        u8 v = SGL_SHADOW_IO;
        v |= 1;
        if ((u8)on) v ^= 1;
        SGL_SHADOW_IO = v;
        SMPC_IOSEL = v;
    }
    return sgl_lock_release(r);
}

ORIG(0x06004540) s32 sgl_iosel_bit1_set(u32 on)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    r = sgl_status_busy();
    if (!r) {
        u8 v = SGL_SHADOW_IO;
        v |= 2;
        if ((u8)on) v ^= 2;
        SGL_SHADOW_IO = v;
        SMPC_IOSEL = v;
    }
    return sgl_lock_release(r);
}

/* the same for EXLE's shadow */
ORIG(0x0600457C) s32 sgl_ex_bit0_clear(void)
{
    return !(SGL_SHADOW_EX & 1);
}

ORIG(0x06004586) s32 sgl_ex_bit1_clear(void)
{
    return !(SGL_SHADOW_EX & 2);
}

ORIG(0x06004590) s32 sgl_ex_bit0_set(u32 on)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    sgl_status_busy();          /* called, its result not looked at: the original writes the bit and releases
                                 * the lock with 0 even while a command is in progress */
    {
        u8 v = SGL_SHADOW_EX;
        v |= 1;
        if ((u8)on) v ^= 1;
        SGL_SHADOW_EX = v;
        SMPC_EXLE = v;
    }
    return sgl_lock_release(0);
}

ORIG(0x060045C0) s32 sgl_ex_bit1_set(u32 on)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    sgl_status_busy();          /* called, its result not looked at: the original writes the bit and releases
                                 * the lock with 0 even while a command is in progress */
    {
        u8 v = SGL_SHADOW_EX;
        v |= 2;
        if ((u8)on) v ^= 2;
        SGL_SHADOW_EX = v;
        SMPC_EXLE = v;
    }
    return sgl_lock_release(0);
}

/* the address of command record idx (4 bytes each, the table at 0x06004608) */
ORIG(0x060045F8) u32 sgl_cmd_entry(u32 idx)
{
    return 0x06004608 + 4 * (u8)idx;
}

/* 0 when port 1's and port 2's settings allow the command, else -1 */
ORIG(0x0600464C) s32 sgl_ports_check(void)
{
    if (sgl_iosel_bit0_clear() == 1) {
        if (sgl_ddr1_shadow() != 0) return -1;
        if (sgl_ex_bit0_clear() != 1) return -1;
    }
    if (sgl_iosel_bit1_clear() == 1) {
        if (sgl_ddr2_shadow() != 0) return -1;
        if (sgl_ex_bit1_clear() != 1) return -1;
    }
    return 0;
}

/* 0 when either IOSEL bit is clear, else -1 */
ORIG(0x0600468E) s32 sgl_iosel_check(void)
{
    if (sgl_iosel_bit0_clear() == 1) return 0;
    if (sgl_iosel_bit1_clear() == 1) return 0;
    return -1;
}

/* v with bits 4-5 added when IOSEL's bit 0 is set and bits 6-31 when bit 1 is */
ORIG(0x060046AC) u32 sgl_iosel_mask(u32 v)
{
    if (sgl_iosel_bit0_clear() != 1) v |= 0x30;
    if (sgl_iosel_bit1_clear() != 1) v |= 0xFFFFFFC0;
    return v;
}

/* a 7-byte record in the buffer (at +0x100 and the running count): F1 25 b, the horizontal counter and the vertical
 * counter (10 bits each, high byte first) when VDP2's status bit 9 is set, zeros when not */
ORIG(0x060046CC) void sgl_record_put(u32 b)
{
    u8 *p;
    u32 c = SGL_REC_COUNT + 7;
    SGL_REC_COUNT = c;
    p = (u8 *)(SGL_BUF + c + 0x100);
    if (!(VDP2_TVSTAT & 0x200)) {
        *--p = 0;
        *--p = 0;
        *--p = 0;
        *--p = 0;
    } else {
        u32 v = (u16)VDP2_VCNT & 0x3FF;
        *--p = v;
        *--p = v >> 8;
        v = (u16)VDP2_HCNT & 0x3FF;
        *--p = v;
        *--p = v >> 8;
    }
    *--p = b;
    *--p = 0x25;
    *--p = 0xF1;
}

/* the port poll (once a frame): the port-1 and port-2 settings follow the count-down in +19 (0: the first frame) */
ORIG(0x06004734) void sgl_port_poll(void)
{
    s32 c = (s8)SGA8(19);
    if (sgl_iosel_bit0_clear() != 1) {
        if (c) {
            sgl_ex_bit0_set(1);
            sgl_record_put(sgl_port1_get());
        } else {
            sgl_ex_bit0_set(0);
        }
    }
    if (sgl_iosel_bit1_clear() != 1) {
        if (c != 1) {
            sgl_ex_bit1_set(1);
            sgl_record_put(sgl_port2_get());
        } else {
            sgl_ex_bit1_set(0);
        }
    }
}

/* 30 bytes of 0xFF at the destination, a stride apart */
ORIG(0x0600479C) void sgl_cells_clear(void)
{
    u8 *p = (u8 *)SGL_DST;
    s32 stride = (s16)SGL_STRIDE;
    s32 i;
    for (i = 30; i; i--) {
        *p = 0xFF;
        p += stride;
    }
}

/* the set-up (called once at boot): the buffers' addresses and the stride, the lock held and then freed, the work
 * variables zero, the ring cleared, the cells cleared, and the port and command settings started */
ORIG(0x060047B4) void sgl_ports_init(void)
{
    u32 i;
    SGL_BUF = 0x06004F54;
    MEM32(0x06004F10) = 0x06004F40;
    SGL_DST = 0x06005154;
    SGL_STRIDE = 0x18;
    SGL_LOCK = 0x80;
    SGL_CNT_A = 0;
    SGL_CNT_B = 0;
    for (i = 1; i <= 12; i++) MEM8(0x060FFFB8 + i) = 0;
    for (i = 0; i < 10; i++) MEM32(0x060FFF90 + 4 * i) = 0;
    SGL_RING(0) = -1;
    sgl_cells_clear();
    sgl_lock_release(0);
    sgl_ddr1_set(0);
    sgl_ddr2_set(0);
    sgl_iosel_bit0_set(1);
    sgl_iosel_bit1_set(1);
    sgl_ex_bit0_set(1);
    sgl_ex_bit1_set(1);
    sgl_mode_bit1_set(1);
    sgl_mode_lo_set(0);
    sgl_mode_hi_set(0);
}

/* the cells' buffer (r4), destination (r5) and stride (r6) set when free: 0 done, -1 busy */
ORIG(0x06004846) s32 sgl_cells_set(u32 buf, u32 dst, u32 stride)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    r = sgl_status_busy();
    if (!r) {
        SGL_BUF = buf;
        SGL_DST = dst;
        SGL_STRIDE = stride;
        sgl_cells_clear();
        r = 0;
    }
    return sgl_lock_release(r);
}

/* pushes SGL_CMD_BYTE onto the command ring unless flag is set or the ring is full: 0 done, -1 not (the first
 * argument isn't used) */
ORIG(0x06004872) s32 sgl_ring_push(u32 unused, u32 flag)
{
    u32 head, next;
    if (flag) return -1;
    head = SGL_RING_HEAD;
    next = (head + 1) & 31;
    if (next == SGL_RING_TAIL) return -1;
    SGL_RING_HEAD = next;
    SGL_RING(next) = -1;
    SGL_RING(head) = SGL_CMD_BYTE;
    return 0;
}

/* -1 when the status byte's bit 2 is set, else 0 */
ORIG(0x060048C6) s32 sgl_status_bit2_set(void)
{
    return (SGL_STATUS & 4) ? -1 : 0;
}

/* -1 when its bit 1 (busy) is set, else 0 */
ORIG(0x060048D2) s32 sgl_status_busy(void)
{
    return (SGL_STATUS & 2) ? -1 : 0;
}

/* busy cleared under the lock: 0, or -1 when the lock is held */
ORIG(0x060048DE) s32 sgl_status_busy_clear(void)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    SGL_STATUS = (SGL_STATUS | 2) ^ 2;
    return sgl_lock_release(0);
}

/* busy set; returns the new byte */
ORIG(0x060048FE) s32 sgl_status_busy_set(void)
{
    s8 v = SGL_STATUS;
    v |= 2;
    SGL_STATUS = v;
    return v;
}

/* 1 when bit 0 is clear */
ORIG(0x06004908) s32 sgl_status_bit0_clear_q(void)
{
    return !(SGL_STATUS & 1);
}

/* bit 0 cleared and the tick count zeroed under the lock */
ORIG(0x06004912) s32 sgl_status_bit0_clear(void)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    {
        u8 v = SGL_STATUS;
        SGL_TICKS = 0;
        SGL_STATUS = (v | 1) ^ 1;
    }
    return sgl_lock_release(0);
}

/* once a frame while the SMPC reports (status bit 4): counts up to 3, then sets status bit 0 */
ORIG(0x06004938) void sgl_tick(void)
{
    if (SMPC_SR & 0x10) {
        s32 n = (s8)SGL_TICKS + 1;
        if ((u32)n >= 3) {
            SGL_STATUS = SGL_STATUS | 1;
            n = 0;
        }
        SGL_TICKS = n;
    }
}

/* decodes 15 cells from *srcp to *dstp (a stride apart): a count byte (low nibble: bytes in use, 0xF0 none) and
 * per cell a routine picked through two tables by the byte's nibbles; the pointers move on; returns how many used
 * bytes weren't 0xFF */
ORIG(0x06004960) s32 sgl_cells_run(u32 *srcp, u32 *dstp)
{
    u8 *p = (u8 *)*srcp;
    u8 *q = (u8 *)*dstp;
    s32 stride = (s16)SGL_STRIDE;
    s32 n = 0, cnt, i, v;
    s32 b = (s8)*p++;
    cnt = b & 15;
    if (b != -16 && cnt == 0) {
        p--;
        *p = (*p >> 4) | 0xF0;
        cnt = 1;
    }
    for (i = 15; i; i--) {
        u32 fn;
        if (cnt) {
            v = (s8)*p;
            cnt--;
            if (v != -1) n++;
        } else {
            p--;
            v = -1;
            *p = 0xFF;
        }
        fn = *(u32 *)(0x0600F554 + *(u8 *)(*(u32 *)(0x0600F514 + ((v & 0xF0) >> 2)) + (v & 15)));
        p = ((u8 *(*)(u8 *, u8 *, s32))fn)(p, q, stride);
        q += stride;
    }
    *srcp = (u32)p;
    *dstp = (u32)q;
    return n;
}

/* the first frame buffer half: pointers at 0x060FFFA0/A4 set, the two groups of 15 cells run unless the flags
 * (+0xFFBE bits 0-1, 2-3) are both set; the counts go to the two bytes; returns the second */
ORIG(0x06004A00) s32 sgl_cells_frame_a(void)
{
    u32 dst, f;
    s32 r;
    MEM32(0x060FFFA0) = SGL_BUF;
    dst = SGL_DST;
    MEM32(0x060FFFA4) = dst;
    dst += (u32)(u16)SGL_STRIDE * 15;
    f = (s8)MEM8(0x060FFFBE);
    if ((f & 3) != 3) {
        r = sgl_cells_run((u32 *)0x060FFFA0, (u32 *)0x060FFFA4);
        dst = MEM32(0x060FFFA4);
    } else {
        r = 0;
    }
    MEM32(0x060FFFA4) = dst;
    SGL_CNT_A = r;
    if ((f & 12) != 12) r = sgl_cells_run((u32 *)0x060FFFA0, (u32 *)0x060FFFA4);
    else r = 0;
    SGL_CNT_B = r;
    return r;
}

/* the second half (the buffer +0x100), each group run unless IOSEL's bit is set */
ORIG(0x06004A62) s32 sgl_cells_frame_b(void)
{
    u32 dst;
    s32 r;
    MEM32(0x060FFFA0) = SGL_BUF + 0x100;
    dst = SGL_DST;
    MEM32(0x060FFFA4) = dst;
    dst += (u32)(u16)SGL_STRIDE * 15;
    r = sgl_iosel_bit0_clear();
    if (r != 1) {
        r = sgl_cells_run((u32 *)0x060FFFA0, (u32 *)0x060FFFA4);
        dst = MEM32(0x060FFFA4);
        SGL_CNT_A = r;
    }
    MEM32(0x060FFFA4) = dst;
    r = sgl_iosel_bit1_clear();
    if (r != 1) {
        r = sgl_cells_run((u32 *)0x060FFFA0, (u32 *)0x060FFFA4);
        SGL_CNT_B = r;
    }
    return r;
}

/* the queue work of the V-blank-in handler: the sound poll, then (lock free) the SMPC commands run from the ring
 * until the free-running timer passes its wrap point, the cells decoded and the busy bit follow */
ORIG(0x06004AD8) void sgl_isr_work(void)
{
    u32 t;
    sgl_sound_poll(0x80, 0);
    if (sgl_lock_try()) return;
    if (!(MEM8(0x0600552C) & 0x20)) {
        u8 v = SGL_FLAGS | 0x40;
        SGL_FLAGS = v;
        SGL_PENDING = v;
        while (SMPC_SF & 1) ;
    }
    t = SGL_RING_TAIL;
    for (;;) {
        s32 e = SGL_RING(t);
        if (e == -1) break;
        t = (t + 1) & 31;
        SGL_RING_TAIL = t;
        sgl_smpc_cmd(sgl_cmd_entry(e), 0);
        if (SGL_FRC() >= -52) break;
        t = SGL_RING_TAIL;
    }
    {
        s32 f;
        sgl_status_bit2_set();
        f = (s8)SGL_PENDING;
        SGL_PENDING = 0;
        SGL_STATUS = SGL_STATUS ^ 4;
        if (!f) {
            SGL_CNT_A = 0;
            SGL_CNT_B = 0;
        } else {
            sgl_cells_frame_a();
            SGL_REC_COUNT = 0;
            sgl_cells_frame_b();
            if (sgl_status_busy()) {
                SGL_STATUS = SGL_STATUS | 4;
                MEM32(0x060FFF98) = 0;
                SGL_FLAGS = 0;
                sgl_smpc_cmd(sgl_cmd_entry((s8)MEM8(0x060FFFBD)), 0);
            }
        }
    }
    sgl_lock_release(0);
}

/* the queue flush of the V-blank-out handler: (lock free) the commands left in the ring run, then the tick */
ORIG(0x06004BB0) void sgl_flush_work(void)
{
    u32 t;
    if (sgl_lock_try()) return;
    t = SGL_RING_TAIL;
    if (!sgl_status_bit2_set() || (s8)SGL_PENDING) {
        for (;;) {
            s32 e = SGL_RING(t);
            if (e == -1) break;
            t = (t + 1) & 31;
            SGL_RING_TAIL = t;
            sgl_smpc_cmd(sgl_cmd_entry(e), 0);
            t = SGL_RING_TAIL;
        }
    }
    sgl_tick();
    sgl_lock_release(0);
}

/* one SMPC command from a record: waits for the last to end, marks the flag busy, runs the record's preparing
 * routine (the table at 0x06004C70, by the record's third byte), writes the command byte, waits again when asked */
ORIG(0x06004C34) s32 sgl_smpc_cmd(u32 rec, u32 wait)
{
    u32 fn;
    while (SMPC_SF & 1) ;
    SMPC_SF = 1;
    fn = *(u32 *)(0x06004C70 + (s8)*(u8 *)(rec + 2));
    if (fn) ((void (*)(u32))fn)(rec);
    SMPC_COMREG = *(u8 *)rec;
    if ((u8)wait)
        while (SMPC_SF & 1) ;
    return 0;
}

/* 1 when the mode shadow's bit 1 is clear */
ORIG(0x06004C8C) s32 sgl_mode_bit1_clear(void)
{
    return !(SGL_SHADOW_MODE & 2);
}

/* bit 1 of the mode shadow cleared for non-zero else set, under the lock */
ORIG(0x06004C96) s32 sgl_mode_bit1_set(u32 on)
{
    s32 r = sgl_lock_try();
    u8 v;
    if (r) return r;
    v = SGL_SHADOW_MODE;
    v |= 2;
    if ((u8)on) v ^= 2;
    SGL_SHADOW_MODE = v;
    return sgl_lock_release(0);
}

/* its bits 4-5 and bits 6-7 */
ORIG(0x06004CBC) u32 sgl_mode_lo_get(void)
{
    return (SGL_SHADOW_MODE & 0x30) >> 4;
}

ORIG(0x06004CC8) u32 sgl_mode_hi_get(void)
{
    return (SGL_SHADOW_MODE & 0xC0) >> 6;
}

/* bits 4-5 set to v (0-3; above 3 is 0; 2 is refused: -1) under the lock */
ORIG(0x06004CD6) s32 sgl_mode_lo_set(u32 v)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    if ((u8)v == 2) return sgl_lock_release(-1);
    v = (u8)v;
    if (v > 3) v = 0;
    SGL_SHADOW_MODE = (SGL_SHADOW_MODE & ~0x30) | ((v << 4) & 0x30);
    return sgl_lock_release(0);
}

ORIG(0x06004D14) s32 sgl_mode_hi_set(u32 v)
{
    s32 r = sgl_lock_try();
    if (r) return r;
    if ((u8)v == 2) return sgl_lock_release(-1);
    v = (u8)v;
    if (v > 3) v = 0;
    SGL_SHADOW_MODE = (SGL_SHADOW_MODE & 0x3F) | ((v << 6) & 0xC0);
    return sgl_lock_release(0);
}
