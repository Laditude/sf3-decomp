/* X039 (S3 V1.001): the PCM voice library, part 3 (0x060C3B08-0x060C4F9C, 10 Nov 2026).
 * A voice object is reached through a handle h (a pointer to a pointer): o = *h. Its fields (offsets from o):
 *   +0x04/+0x08 the buffer start and size, +0x0C/+0x10 the data start and the chunk size, +0x38 the state
 *   (-1 or 0 none, 1 open, 2 header read, 3 ready, 4 playing, 5 finishing), +0x4C the open mode (1 = a plain
 *   file), +0x58/+0x5C channels and bits, +0x60 the sample rate, +0x70/+0x74 bytes read and wanted, +0x7C/+0x80 the
 *   read and write cursors, +0x98/+0xA0/+0xA8 play counters, +0xAC/+0xB0 the timer origin and the ticks of a unit,
 *   +0x16C the per-frame step function, +0x178 the frame counter, +0x19C the sub-state of the header read. */
#include "sf3.h"
#include "x039_lib.h"

ENTRY(0x060C3D90)
ENTRY(0x060C3DC8)
ENTRY(0x060C4200)
KEEP(0x060C3B00)    /* the word 'FORM' (the tail of the part 2 function before 0x060C3B08), read by pcm_header_ready */
KEEP(0x060C4AB8)    /* the word 'NONE' in pcm_sr_get's slot, read by pcm_header_parse */

/* work areas (RAM, plain pointers) */
#define pcm3_cur        (*(u32 *)0x060C7EA0)        /* the current voice handle (0: none) */
#define pcm3_flagmask   (*(u32 *)0x060C7E9C)        /* the bit mask of used voice slots */
#define pcm3_slotbit    ((u32 *)0x060C5954)         /* one bit a voice slot */
#define pcm3_slots      0x060C7E1C                  /* the voice slot array (4 bytes each) */
#define pcm3_stop_req   (*(u32 *)0x060C7EE0)        /* a stop request: the per-frame steps cancel */
#define pcm3_init_pos   (*(u32 *)0x060C7EEC)        /* the value the play counters start from */
#define pcm3_region     (*(u32 *)0x06000324)        /* 0: one frame-time table, else the other */
#define pcm3_ops        0x060C7EB4                  /* three words: the service table (+8 a function) */
#define pcm3_tm_acc     (*(u32 *)0x060C7EC0)        /* the timer's wraps, 0x100 each */
#define pcm3_tm_last    (*(u16 *)0x060C7EC4)        /* the timer's last 16-bit value */

/* the word at byte offset off of the object o (signed) */
#define pcm3_w(o, off)  (*(s32 *)((u32)(o) + (off)))

#define pcm3_c25B4      CALLF(0x060C25B4, void, (s32))                  /* report an error code */
#define pcm3_c33F0      CALLF(0x060C33F0, void, (u32 *, s32))
#define pcm3_c3470      CALLF(0x060C3470, void, (u32 *, s32))
#define pcm3_c3554      CALLF(0x060C3554, s32, (u32 *))
#define pcm3_c3580      CALLF(0x060C3580, s32, (u32 *, s32))
#define pcm3_c3B08      CALLF(0x060C3B08, s32, (u32 *))
#define pcm3_c3C54      CALLF(0x060C3C54, void, (u32 *))
#define pcm3_c3EF4      CALLF(0x060C3EF4, s32, (u32 *, u32))
#define pcm3_c4094      CALLF(0x060C4094, s32, (u32 *, s32))
#define pcm3_c422C      CALLF(0x060C422C, s32, (u32 *))
#define pcm3_c42C0      CALLF(0x060C42C0, s32, (u32 *))
#define pcm3_c4480      CALLF(0x060C4480, s32, (u32 *))
#define pcm3_c44E4      CALLF(0x060C44E4, s32, (void))
#define pcm3_c451C      CALLF(0x060C451C, s32, (s32))
#define pcm3_c4568      CALLF(0x060C4568, void, (u32))
#define pcm3_c4578      CALLF(0x060C4578, u32, (void))
#define pcm3_c45E0      CALLF(0x060C45E0, s32, (void))
#define pcm3_c4694      CALLF(0x060C4694, s32, (u32 *))
#define pcm3_c46F0      CALLF(0x060C46F0, s32, (u32 *))
#define pcm3_c4758      CALLF(0x060C4758, s32, (u32 *))
#define pcm3_c4974      CALLF(0x060C4974, void, (u32 *, s32 *))
#define pcm3_c4A08      CALLF(0x060C4A08, u32, (void))
#define pcm3_c4A40      CALLF(0x060C4A40, u32, (u32))
#define pcm3_c4A8C      CALLF(0x060C4A8C, void, (u32))
#define pcm3_c4A9C      CALLF(0x060C4A9C, u32, (void))
#define pcm3_c4AC0      CALLF(0x060C4AC0, s32, (u32 *))
#define pcm3_c5538      CALLF(0x060C5538, s32, (u32 *))
#define pcm3_c600C      CALLF(0x060C600C, s32, (u32 *, s32, s32))
#define pcm3_c6200      CALLF(0x060C6200, void, (u32 *))
#define pcm3_c644C      CALLF(0x060C644C, s32, (u32 *))
#define pcm3_div        CALLF(0x06020E14, s32, (s32, s32))              /* signed a / b (the compiler's helper) */
#define pcm3_shr        CALLF(0x06020D3C, u32, (u32, s32))              /* r4 >> r5, unsigned (the compiler's helper) */

/* the stream's header is in the buffer (state 1 or 2 ahead): when the buffer starts with 'FORM' and the first
 * chunk is read (a plain file at once), the sizes are set up (the buffer halves) and the state becomes 3;
 * returns 0, or -1 (not yet / wrong data: error 0x303) */
ORIG(0x060C3B08) s32 pcm_header_ready(u32 *h)
{
    u32 o = *h;
    s32 r;
    if (pcm3_w(o, 0x4C) == 1) {
        if (pcm3_w(o, 0x40) != 0)
            return -1;
        pcm3_w(o, 0x38) = 3;
        return 0;
    }
    if (pcm3_w(o, 0x70) <= 3)
        return -1;
    if (*(u32 *)pcm3_w(o, 4) != *(u32 *)0x060C3B00) {
        pcm3_c25B4(0x303);
        return -1;
    }
    if (pcm3_c5538(h) != 0)
        return -1;
    pcm3_w(o, 0x19C) = 3;
    r = pcm3_w(o, 0x10);
    if (pcm3_w(o, 0x5C) > 8)
        r *= 2;
    pcm3_w(o, 0x90) = r;
    pcm3_w(o, 0x8C) = pcm3_w(o, 0xC) + pcm3_w(o, 0x90);
    pcm3_c33F0(h, pcm3_w(o, 0x84));
    pcm3_c3470(h, pcm3_w(o, 0x84));
    r = pcm3_w(o, 0xC4);
    if (pcm3_w(o, 0x5C) > 8)
        r *= 2;
    pcm3_w(o, 0xC8) = r;
    pcm3_w(o, 0x38) = 3;
    return 0;
}

/* state 3 to 4: once enough data is read (bytes read >= the wanted start amount, the counter at the threshold) the
 * interrupt level is raised, the frame time chosen from the video mode and region (0x32E, 0x364, 0x334, 0x36A),
 * two setup calls made, the play counters set from the start value and the level restored */
ORIG(0x060C3C54) void pcm_play_start(u32 *h)
{
    u32 o = *h;
    s32 lvl, t;
    if (pcm3_w(o, 0x190) == 0) {
        if (pcm3_w(o, 0x70) < pcm3_w(o, 0x28))
            return;
    } else {
        pcm3_w(o, 0x1A8) = 0;
        if (pcm3_w(o, 0x1A4) == 0)
            return;
    }
    if (pcm3_w(o, 0xA0) < pcm3_w(o, 0x2C))
        return;
    lvl = pcm3_c44E4();
    pcm3_c451C(15);
    if (MEM16(0x25F80004) & 1)
        t = pcm3_region == 0 ? 0x32E : 0x364;
    else
        t = pcm3_region == 0 ? 0x334 : 0x36A;
    pcm3_w(o, 0xB0) = t;
    pcm3_c6200(h);
    pcm3_c4694(h);
    pcm3_w(o, 0x38) = 4;
    pcm3_w(o, 0x98) = 0;
    t = pcm3_init_pos;
    pcm3_w(o, 0x168) = t;
    pcm3_w(o, 0x160) = t;
    pcm3_c451C(lvl);
}

/* 1 when the open mode is a plain file (1), else 0 */
ORIG(0x060C3D90) s32 pcm_is_plain(u32 *h)
{
    return pcm3_w(*h, 0x40) == 1;
}

/* sets the open mode flags: bit 0 the channel count code (1 or 2), bit 2 which sample rate (0x49D4 / 0x93A8);
 * the field at +0x40 cleared */
ORIG(0x060C3DC8) void pcm_set_flags(u32 *h, u8 flags)
{
    u32 o = *h;
    pcm3_w(o, 0x58) = (flags & 1) ? 2 : 1;
    pcm3_w(o, 0x60) = (flags & 4) ? 0x49D4 : 0x93A8;
    pcm3_w(o, 0x40) = 0;
}

/* sets the field at +0x1C */
ORIG(0x060C3E54) void pcm_set_f1c(u32 *h, s32 v)
{
    pcm3_w(*h, 0x1C) = v;
}

/* sets the level at +0x20 and the value derived from it at +0x24: (7 - level) * 16 */
ORIG(0x060C3E7C) void pcm_set_level(u32 *h, s32 v)
{
    u32 o = *h;
    pcm3_w(o, 0x20) = v;
    pcm3_w(o, 0x24) = (7 - v) << 4;
}

/* playing (state 4): one step with both arguments -1; returns the state, or that step's result */
ORIG(0x060C3EB4) s32 pcm_step_playing(u32 *h)
{
    s32 r = pcm3_w(*h, 0x38);
    if (r == 4)
        r = pcm3_c600C(h, -1, -1);
    return r;
}

/* takes the setup of the voice h over into the idle voice h2 when both describe the same data (the same
 * +0x18, +0x0C, +0x10, +0x58, +0x5C, +0x60) and h2 is idle (state 0), then h2 is state 4 with h's counters;
 * returns 0, or -1 with an error: 0x601 h2 busy, 0x602 different data */
ORIG(0x060C3EF4) s32 pcm_take_over(u32 *h, u32 *h2)
{
    u32 o = *h;
    u32 o2 = *h2;
    if (pcm3_w(o2, 0x38) != 0) {
        pcm3_c25B4(0x601);
        return -1;
    }
    pcm3_c3554(h2);
    if (pcm3_c3B08(h2) != 0)
        return -1;
    if (pcm3_w(o, 0x18) != pcm3_w(o2, 0x18) || pcm3_w(o, 0xC) != pcm3_w(o2, 0xC) ||
        pcm3_w(o, 0x10) != pcm3_w(o2, 0x10) || pcm3_w(o, 0x58) != pcm3_w(o2, 0x58) ||
        pcm3_w(o, 0x5C) != pcm3_w(o2, 0x5C) || pcm3_w(o, 0x60) != pcm3_w(o2, 0x60)) {
        pcm3_c25B4(0x602);
        return -1;
    }
    pcm3_w(o2, 0x1C) = pcm3_w(o, 0x1C);
    pcm3_w(o2, 0x20) = pcm3_w(o, 0x20);
    pcm3_w(o2, 0x94) = pcm3_w(o, 0x94);
    pcm3_w(o2, 0xA0) = pcm3_w(o, 0xA0);
    pcm3_w(o2, 0xA8) = pcm3_w(o, 0xA8);
    pcm3_w(o2, 0xA4) = pcm3_w(o2, 0xA0);
    pcm3_w(o2, 0x160) = pcm3_init_pos;
    pcm3_w(o2, 0x168) = pcm3_w(o, 0x168);
    pcm3_w(o2, 0x98) = pcm3_w(o, 0x98);
    pcm3_w(o2, 0xAC) = pcm3_w(o, 0xAC);
    pcm3_w(o2, 0xB0) = pcm3_w(o, 0xB0);
    pcm3_w(o2, 0x38) = 4;
    return 0;
}

/* sets the field at +0x44 */
ORIG(0x060C4094) void pcm_set_f44(u32 *h, s32 v)
{
    pcm3_w(*h, 0x44) = v;
}

/* sets the current voice handle */
ORIG(0x060C40BC) void pcm_cur_set(u32 v)
{
    pcm3_cur = v;
}

/* returns the current voice handle */
ORIG(0x060C40D8) u32 pcm_cur_get(void)
{
    return pcm3_cur;
}

/* the current voice's read state: 2 no voice, 1 nothing read yet or less than the start amount, 0 enough read */
ORIG(0x060C40F0) s32 pcm_cur_ready(void)
{
    u32 o;
    if (pcm3_cur == 0)
        return 2;
    o = *(u32 *)pcm3_cur;
    if (pcm3_w(o, 0x70) > 0 && pcm3_w(o, 0x70) >= pcm3_w(*(u32 *)pcm3_cur, 0x28))
        return 0;
    return 1;
}

/* releases the voice h (when given: stop, clear field +0x44) and then the current voice; the current voice is
 * cleared; */
ORIG(0x060C4158) void pcm_release(u32 *h)
{
    if (h != 0) {
        pcm3_c3580(h, 0);
        pcm3_c4094(h, 0);
    }
    pcm3_c3554((u32 *)pcm3_cur);
    pcm3_cur = 0;
}

/* the voice slot n's address when its bit is used, else 0 */
ORIG(0x060C41AC) u32 pcm_slot_addr(s32 n)
{
    if ((pcm3_flagmask & pcm3_slotbit[n]) == 0)
        return 0;
    return pcm3_slots + n * 4;
}

/* the index of the voice slot at address p */
ORIG(0x060C4200) s32 pcm_slot_index(u32 p)
{
    return (s32)(p - pcm3_slots) >> 2;
}

/* finishing a voice: with a current voice that is taken over by h (or without one) h is stopped by the step
 * 0x060C644C; the current voice is cleared; the state becomes 5; returns the last call's result */
ORIG(0x060C422C) s32 pcm_finish(u32 *h)
{
    u32 o = *h;
    s32 r;
    if (pcm3_cur == 0 || (r = pcm3_c3EF4(h, pcm3_cur)) != 0)
        r = pcm3_c644C(h);
    if (pcm3_cur != 0) {
        pcm3_cur = 0;
        r = pcm3_c4094(h, 0);
    }
    pcm3_w(o, 0x38) = 5;
    return r;
}

/* 1 when the voice is at its end: the bytes read equal the wanted (+0x70, +0x74) and the two cursors at +0x1B8 /
 * +0x1BC agree, or the limit at +0x64 is set and passed by the counter at +0x9C; else 0 */
ORIG(0x060C42C0) s32 pcm_at_end(u32 *h)
{
    u32 o = *h;
    if (pcm3_w(o, 0x70) == pcm3_w(o, 0x74) && pcm3_w(o, 0x1BC) == pcm3_w(o, 0x1B8))
        return 1;
    if (pcm3_w(o, 0x64) == -1 || pcm3_w(o, 0x64) > pcm3_w(o, 0x9C))
        return 0;
    return 1;
}

/* calls the function at +8 of the service table with a; returns its result */
ORIG(0x060C4338) void pcm_service_call(u32 a)
{
    ((void (*)(u32))*(u32 *)(pcm3_ops + 8))(a);
}

/* the per-frame step of a voice: counts the frame (+0x178); in states 2-4: with a stop request the voice is
 * released (state -1); else state 2 runs the header check (0x060C3B08, done: stop here), the step function at
 * +0x16C runs, a playing voice at its end whose end position (0x060C4974 + the field at +0x30) lies past the
 * counter at +0xA0 is finished, and state 3 starts playing */
ORIG(0x060C4360) void pcm_frame_step(u32 *h)
{
    u32 o = *h;
    s32 pos;
    pcm3_w(o, 0x178) = pcm3_w(o, 0x178) + 1;
    if (pcm3_w(o, 0x38) > 1 && pcm3_w(o, 0x38) <= 4) {
        if (pcm3_stop_req == 0) {
            if (pcm3_w(o, 0x38) == 2 && pcm3_c3B08(h) != 0)
                return;
            ((void (*)(u32 *))pcm3_w(o, 0x16C))(h);
            if (pcm3_w(o, 0x38) == 4 && pcm3_c42C0(h) != 0) {
                pcm3_c4974(h, &pos);
                if (pcm3_w(o, 0xA0) < pos + pcm3_w(*h, 0x30))
                    pcm3_c422C(h);
            }
            if (pcm3_w(o, 0x38) == 3)
                pcm3_c3C54(h);
        } else {
            pcm3_c3580(h, 0);
            pcm3_w(o, 0x38) = -1;
        }
    }
}

/* copies three words from src to the service table */
ORIG(0x060C4480) void pcm_ops_set(u32 *src)
{
    u32 *d = (u32 *)pcm3_ops;
    d[0] = src[0];
    d[1] = src[1];
    d[2] = src[2];
}

/* installs the default service table (the words at 0x060C73C4) */
ORIG(0x060C44B8) void pcm_ops_default(void)
{
    pcm3_c4480((u32 *)0x060C73C4);
}

/* the CPU's interrupt level (status register bits 4-7) */
ORIG(0x060C44E4) u32 pcm_irq_get(void)
{
    return (pcm3_c4578() & 0xF0) >> 4;
}

/* sets the interrupt level; returns the old status register */
ORIG(0x060C451C) u32 pcm_irq_set(s32 level)
{
    u32 old = pcm3_c4578();
    pcm3_c4568((old & 0xFFFFFF0F) | level << 4);
    return old;
}

/* the status register set */
ORIG(0x060C4568) void pcm_sr_set(u32 sr)
{
    __asm__ volatile("ldc %0,sr" : : "r"(sr) : "memory");
}

/* the status register */
ORIG(0x060C4578) u32 pcm_sr_get(void)
{
    u32 sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

/* starts the timer: the free-running timer's clock select set to 2 (a slower clock), the wrap count and the last
 * value cleared */
ORIG(0x060C4594) void pcm_timer_init(void)
{
    MEM8(0xFFFFFE16) = (MEM8(0xFFFFFE16) & 0xFC) | 2;
    pcm3_tm_acc = 0;
    pcm3_tm_last = 0;
}

/* the timer's count in 256-tick units: the high byte of the free-running counter plus 0x100 a wrap (a wrap is
 * seen when the counter is below the last value read); read with the interrupts masked */
ORIG(0x060C45E0) s32 pcm_timer_read(void)
{
    u32 lvl = pcm3_c4A08();
    u32 hi, lo;
    u16 now;
    pcm3_c4A40(15);
    hi = MEM8(0xFFFFFE12);
    lo = MEM8(0xFFFFFE13);
    now = hi << 8 | lo;
    if (now < pcm3_tm_last)
        pcm3_tm_acc = pcm3_tm_acc + 0x100;
    pcm3_tm_last = now;
    hi = pcm3_tm_acc + (now >> 8 & 0xFF);
    pcm3_c4A40(lvl);
    return hi;
}

/* notes the timer's value in the voice (+0xAC) as the origin of its play time; returns the interrupt level call's
 * result */
ORIG(0x060C4694) void pcm_timer_mark(u32 *h)
{
    u32 o = *h;
    u32 lvl = pcm3_c4A08();
    pcm3_c4A40(15);
    pcm3_w(o, 0xAC) = pcm3_c45E0();
    pcm3_c4A40(lvl);
}

/* the timer's units since the voice's origin (+0xAC) */
ORIG(0x060C46F0) s32 pcm_timer_since(u32 *h)
{
    u32 o = *h;
    u32 lvl = pcm3_c4A08();
    s32 t, d;
    pcm3_c4A40(15);
    t = pcm3_c45E0();
    d = t - pcm3_w(o, 0xAC);
    pcm3_c4A40(lvl);
    return d;
}

/* the bytes played since the start from the timer: counter +0x98 * 0x1000 + rate (+0x60) * units / unit ticks
 * (+0xB0), the quotient split in whole and remainder parts to keep it in range, rounded down to a multiple of 4;
 * the units are 0 in state 1, the timer since the origin in states 2-5; -1 in state -1 or 0 */
ORIG(0x060C4758) s32 pcm_play_bytes(u32 *h)
{
    u32 o = *h;
    s32 v, a, t0, t1, q1, q2, q3, q4, q5, rem1, rem2, rem1b;
    switch (pcm3_w(o, 0x38)) {
    case -1:
    case 0:
        return -1;
    case 2:
    case 3:
    case 4:
    case 5:
        v = pcm3_c46F0(h);
        break;
    default:
        v = 0;
        break;
    }
    a = pcm3_w(o, 0x98) * 0x1000;
    q1 = pcm3_div(v, pcm3_w(o, 0xB0));
    t0 = q1 * pcm3_w(o, 0x60);
    q2 = pcm3_div(pcm3_w(o, 0x60), pcm3_w(o, 0xB0));
    q3 = pcm3_div(v, pcm3_w(o, 0xB0));
    rem1 = v - q3 * pcm3_w(o, 0xB0);
    t1 = rem1 * q2;
    q4 = pcm3_div(pcm3_w(o, 0x60), pcm3_w(o, 0xB0));
    rem2 = pcm3_w(o, 0x60) - q4 * pcm3_w(o, 0xB0);
    q5 = pcm3_div(v, pcm3_w(o, 0xB0));
    rem1b = v - q5 * pcm3_w(o, 0xB0);
    q1 = pcm3_div(rem1b * rem2, pcm3_w(o, 0xB0));
    return (a + t0 + t1 + q1) & ~3;
}

/* the play position behind the counters: *out is -1 in state -1 or 0, +0xA8 - +0xA4 in state 1, 0 in states 2
 * and 3, and the played bytes (0x060C4758) + +0xA8 - +0xA4 in states 4 and 5 */
ORIG(0x060C48C4) void pcm_pos_rel(u32 *h, s32 *out)
{
    u32 o = *h;
    switch (pcm3_w(o, 0x38)) {
    case -1:
    case 0:
        *out = -1;
        break;
    case 1:
        *out = pcm3_w(o, 0xA8) - pcm3_w(o, 0xA4);
        break;
    case 2:
    case 3:
        *out = 0;
        break;
    case 4:
    case 5:
        *out = pcm3_c4758(h) + pcm3_w(o, 0xA8) - pcm3_w(o, 0xA4);
        break;
    }
}

/* the play position: *out is -1 in state -1 or 0, +0xA8 in state 1, the played bytes + +0xA8 in states 2-5 */
ORIG(0x060C4974) void pcm_pos_abs(u32 *h, s32 *out)
{
    u32 o = *h;
    switch (pcm3_w(o, 0x38)) {
    case -1:
    case 0:
        *out = -1;
        break;
    case 1:
        *out = pcm3_w(o, 0xA8);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        *out = pcm3_w(o, 0xA8) + pcm3_c4758(h);
        break;
    }
}

/* the interrupt level (the status register bits 4-7), read through the second copy of the status access */
ORIG(0x060C4A08) u32 pcm_irq_get2(void)
{
    return (pcm3_c4A9C() & 0xF0) >> 4;
}

/* sets the interrupt level (second copy); returns the old status register */
ORIG(0x060C4A40) u32 pcm_irq_set2(u32 level)
{
    u32 old = pcm3_c4A9C();
    pcm3_c4A8C((old & 0xFFFFFF0F) | level << 4);
    return old;
}

/* the status register set (second copy) */
ORIG(0x060C4A8C) void pcm_sr_set2(u32 sr)
{
    __asm__ volatile("ldc %0,sr" : : "r"(sr) : "memory");
}

/* the status register (second copy) */
ORIG(0x060C4A9C) u32 pcm_sr_get2(void)
{
    u32 sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

/* reads the format chunk the buffer holds (pointer at +0x194, state 2 of the sub-state at +0x19C, then 3): frames,
 * channels (1-2), bits (the byte count 1-2); the sample rate from the chunk's 80-bit extended number (its high
 * 16 bits shifted by 0x400E minus the exponent); the compression word 'NONE'; the buffer is cut into halves of
 * the chunk size times the byte count and the cursors, sizes and counters set up (the sizes doubled for more than
 * 8 bits or 2 channels); the two setup calls made; returns 0, or -1 (not state 2 / unsupported format) */
ORIG(0x060C4AC0) s32 pcm_header_parse(u32 *h)
{
    u32 o = *h;
    u32 *q;
    s32 a, b, n, r;
    if (pcm3_w(o, 0x19C) != 2)
        return -1;
    pcm3_w(o, 0x19C) = 3;
    q = (u32 *)pcm3_w(o, 0x194);
    a = q[1];
    b = (s32)q[2] >> 3;
    if (a <= 0 || a > 2 || b <= 0 || b > 2)
        return -1;
    pcm3_w(o, 0x54) = a * b * q[0];
    pcm3_w(o, 0x58) = q[1];
    pcm3_w(o, 0x5C) = q[2];
    pcm3_w(o, 0x60) = pcm3_shr(*(u16 *)((u32)q + 14), 0x400E - *(s16 *)((u32)q + 12));
    pcm3_w(o, 0x64) = q[0];
    pcm3_w(o, 0x68) = *(u32 *)0x060C4AB8;
    n = 0x1000;
    if (pcm3_w(o, 0x5C) <= 16 && pcm3_w(o, 0x5C) > 8)
        n *= 2;
    pcm3_w(o, 0x1B0) = n;
    if (pcm3_w(o, 0x58) == 2)
        n *= 2;
    pcm3_w(o, 0x1B4) = n;
    pcm3_w(o, 0x84) = 0;
    pcm3_w(o, 0x16C) = 0x060C7278;
    pcm3_w(o, 4) = pcm3_w(o, 0xC);
    pcm3_w(o, 8) = pcm3_w(o, 0x10) * b;
    pcm3_w(o, 0x7C) = pcm3_w(o, 4);
    pcm3_w(o, 0x80) = pcm3_w(o, 4);
    pcm3_w(o, 0x78) = pcm3_w(o, 4) + pcm3_w(o, 8);
    pcm3_w(o, 0x1C0) = pcm3_w(o, 0x78);
    pcm3_w(o, 0x1C4) = pcm3_w(o, 0x78);
    r = pcm3_w(o, 0x10);
    if (pcm3_w(o, 0x5C) > 8)
        r *= 2;
    pcm3_w(o, 0x90) = r;
    pcm3_w(o, 0x8C) = pcm3_w(o, 0xC) + pcm3_w(o, 0x90);
    pcm3_c33F0(h, pcm3_w(o, 0x84));
    pcm3_c3470(h, pcm3_w(o, 0x84));
    r = pcm3_w(o, 0xC4);
    if (pcm3_w(o, 0x5C) > 8)
        r *= 2;
    pcm3_w(o, 0xC8) = r;
    return 0;
}

/* the buffer's next readable run: *a4 the free bytes (the buffer size plus the wanted minus the read, or for
 * 2 channels with the second cursor pair the equivalent), *a3 the length of the first run (all, or up to the
 * buffer end), *a2 the position to read at (the cursor); 0 and 0 when nothing is free; returns the channel
 * count (+0x58) */
ORIG(0x060C4D3C) s32 pcm_free_run(u32 *h, u32 *a2, s32 *a3, s32 *a4)
{
    u32 o = *h;
    s32 ch = pcm3_w(o, 0x58);
    if (ch == 2 && pcm3_w(o, 0x1A0) == 0) {
        *a4 = pcm3_w(o, 8) + pcm3_w(o, 0x1B8) - pcm3_w(o, 0x1BC);
        if (*a4 <= 0) {
            *a3 = 0;
            *a2 = 0;
        } else {
            if ((u32)pcm3_w(o, 0x1C0) < (u32)pcm3_w(o, 0x1C4))
                *a3 = *a4;
            else
                *a3 = pcm3_w(o, 0x78) + pcm3_w(o, 8) - pcm3_w(o, 0x1C0);
            *a2 = pcm3_w(o, 0x1C0);
        }
    } else {
        *a4 = pcm3_w(o, 8) + pcm3_w(o, 0x74) - pcm3_w(o, 0x70);
        if (*a4 <= 0) {
            *a3 = 0;
            *a2 = 0;
        } else {
            if ((u32)pcm3_w(o, 0x7C) < (u32)pcm3_w(o, 0x80))
                *a3 = *a4;
            else
                *a3 = pcm3_w(o, 0x78) - pcm3_w(o, 0x7C);
            *a2 = pcm3_w(o, 0x7C);
        }
    }
    return ch;
}

/* advances the read side by n bytes (n > 0): with 2 channels and +0x1A0 clear the pair of cursors at +0x1BC /
 * +0x1C0, else the count +0x70 and the cursor +0x7C; a cursor that reaches the buffer end wraps back by the
 * buffer size (+8) */
ORIG(0x060C4E90) void pcm_read_advance(u32 *h, s32 n)
{
    u32 o = *h;
    if (n <= 0)
        return;
    if (pcm3_w(o, 0x58) == 2 && pcm3_w(o, 0x1A0) == 0) {
        pcm3_w(o, 0x1BC) = pcm3_w(o, 0x1BC) + n;
        pcm3_w(o, 0x1C0) = pcm3_w(o, 0x1C0) + n;
        if ((u32)pcm3_w(o, 0x1C0) >= (u32)(pcm3_w(o, 0x78) + pcm3_w(o, 8)))
            pcm3_w(o, 0x1C0) = pcm3_w(o, 0x1C0) - pcm3_w(o, 8);
    } else {
        pcm3_w(o, 0x70) = pcm3_w(o, 0x70) + n;
        pcm3_w(o, 0x7C) = pcm3_w(o, 0x7C) + n;
        if ((u32)pcm3_w(o, 0x7C) >= (u32)pcm3_w(o, 0x78))
            pcm3_w(o, 0x7C) = pcm3_w(o, 0x7C) - pcm3_w(o, 8);
    }
}

/* the per-frame step of a stream voice (the same as 0x060C4360 with the header parse for state 2): counts the
 * frame; in states 2-4: a stop request releases the voice (state -1); state 2 runs the header parse and moves to
 * 3 once the sub-state is 4; else a playing voice runs the step function at +0x16C and, at its end (sub-state +0x19C set
 * to 5), whose end position lies past the counter +0xA0 is finished; state 3 starts playing */
ORIG(0x060C4F9C) void pcm_stream_step(u32 *h)
{
    u32 o = *h;
    s32 pos;
    pcm3_w(o, 0x178) = pcm3_w(o, 0x178) + 1;
    if (pcm3_w(o, 0x38) > 1 && pcm3_w(o, 0x38) <= 4) {
        if (pcm3_stop_req == 0) {
            if (pcm3_w(o, 0x38) == 2) {
                pcm3_c4AC0(h);
                if (pcm3_w(o, 0x19C) == 4)
                    pcm3_w(o, 0x38) = 3;
            } else {
                if (pcm3_w(o, 0x38) == 4) {
                    ((void (*)(u32 *))pcm3_w(o, 0x16C))(h);
                    if (pcm3_c42C0(h) != 0) {
                        pcm3_w(o, 0x19C) = 5;
                        pcm3_c4974(h, &pos);
                        if (pcm3_w(o, 0xA0) < pos + pcm3_w(*h, 0x30))
                            pcm3_c422C(h);
                    }
                }
                if (pcm3_w(o, 0x38) == 3)
                    pcm3_c3C54(h);
            }
        } else {
            pcm3_c3580(h, 0);
            pcm3_w(o, 0x38) = -1;
        }
    }
}
