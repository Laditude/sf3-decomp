/* X009 (S3 V1.001): the opening movie player's library, part 4 (0x0603B6A4-0x0603D2A6, the end of the module): the
 * per-clip task table and its start/stop, the film header reader, the pixel row converters, the memory moves, the
 * sound-slot poll, the CD-block position commands, the stream ring bookkeeping, the codebook builders and the
 * block decoders (32-bit and 16-bit pixels), and the SCU DSP helpers at the end. */
#include "sf3.h"
#include "x009_lib.h"

/* starts our list misses (the second fill function in 0x0603C1E0's slot, and four SCU DSP helpers in the slot of
 * 0x0603CB10 after it) */
ENTRY(0x0603C1FC)
ENTRY(0x0603CB70)
ENTRY(0x0603CB8C)
ENTRY(0x0603CBA2)
ENTRY(0x0603CBB0)
/* data the original keeps inside slots: the bit-mask tables after 0x0603BE70 (32 words 1<<n, then 8 bytes 1<<n),
 * the bit-count table (256 bytes) after 0x0603C310, the DSP program (32 words) after the DSP helpers in 0x0603CB10's
 * slot, and two words of state (1, 1) after 0x0603D2A6 */
KEEP(0x0603C158)
KEEP(0x0603C360)
KEEP(0x0603CBE0)
KEEP(0x0603D3C4)

/* ---- memory the movie library works in (ours) ---- */
#define MV4_TASKS       0x060BA0E0          /* the task table: 0x80 bytes a task (clip part), see mv_film_setup */
#define MV4_RINGS       0x060B9A00          /* 16 bytes a task: (1, end y, start y, rows) */
#define MV4_TRACE_FLAG  (*(u32 *)(0x060B96D0 + 0x10))   /* nonzero: the position commands log their words */
#define MV4_TRACE_ID    (*(u32 *)0x060B9600)    /* low half goes into the log words */
#define MV4_MODE        (*(u32 *)0x060B960C)    /* 3: the clip has a second plane (two task parts run) */
#define MV4_SND_LAST    0x060BA2C0          /* the 8 sound-slot bytes seen last */
#define MV4_BUSY        0x0603D3E8          /* nonzero while a task start is running (read uncached) */
#define MV4_BUSY_FN     0x0603D3EC          /* the function to call when it is done */
#define MV4_SNDREG      0x25A00404          /* sound RAM: pointer to the slot table */
#define MV4_SNDTAB      0x25A000A0          /* sound RAM: slot bytes */
#define MV4_BITBYTE     0x0603C1D8          /* kept table: 1<<n, 8 bytes */
#define MV4_LOG2TAB     0x0603C360          /* kept table: bit count of n, 256 bytes */
#define MV4_DSP         0x25FE0080          /* SCU DSP control */
#define MV4_DSP_PROG    0x0603CBE0          /* kept: the DSP program, 32 words */

/* an object's fields as the stream commands use them: rec = *obj; its working area is rec + 0x38 */
#define mv4_f(rec, off) (*(s32 *)((u32)(rec) + (off)))
#define mv4_len(p)      ((((s32)*(s16 *)(p) << 16) | (*(s16 *)((p) + 2) & 0xFFFF)) & 0xFFFFFF)

#define MV4_SR_GET() ({ u32 _s; __asm__ volatile("stc sr,%0" : "=r"(_s)); _s; })
#define MV4_SR_SET(v) __asm__ volatile("ldc %0,sr" : : "r"(v) : "memory")

/* calls into other parts */
#define mv4_ring_prep   CALLF(0x0603B638, void, (u32))       /* ring entry: (the 16-byte entry) */
#define mv4_task_run    CALLF(0x0603B668, void, (u32))       /* the first two callbacks of a task */
#define mv4_task_after  CALLF(0x0603B6A4, void, (u32))
#define mv4_task_last   CALLF(0x0603B700, void, (u32))
#define mv4_init        CALLF(0x0603B5E8, void, (void))
#define mv4_clear       CALLF(FN1ST(0x0600F0B4), void, (u32, u32))  /* (area, bytes) */
#define mv4_div         CALLF(0x06020E14, s32, (s32, s32))   /* signed a / b (the compiler's helper) */
#define mv4_shr         CALLF(0x06020D3C, u32, (u32, s32))   /* a >> b, unsigned (the compiler's helper) */
#define mv4_delay       CALLF(0x0603C460, void, (s32))
#define mv4_slot        CALLF(0x06039A20, u32 *, (u32))      /* object n of the 32, or 0 */
#define mv4_notify      CALLF(0x0603A7D8, void, (u32 *))
#define mv4_snd_notify  CALLF(0x0603C474, void, (u32))
#define mv4_pos         CALLF(0x0603C588, void, (u32 *, s32 *, s32 *))
#define mv4_latch       CALLF(0x0603C4F4, u32, (u32))
#define mv4_cdcmd2      CALLF(FN1ST(0x060184B0), u8, (u8 *))        /* a CD command word set; 1: busy */
#define mv4_cdcmd3      CALLF(FN1ST(0x06018230), u8, (u8 *, u8 *))
#define mv4_cdcmd1      CALLF(FN1ST(0x06018424), u8, (u32))
#define mv4_log         CALLF(0x0603B3A8, void, (u32))
#define mv4_move8       CALLF(0x0603C2C4, void, (u32, u32, u32, u32))
#define mv4_move32      CALLF(0x0603C310, void, (u32, u32, u32, u32))
#define mv4_copy8       CALLF(0x0603C23C, void, (u32, u32, s32))
#define mv4_copy32      CALLF(0x0603C280, void, (u32, u32, s32))
#define mv4_tasks_b     CALLF(0x0603BA2C, void, (u32))
#define mv4_tasks_a     CALLF(0x0603B764, void, (u32))

/* ---- the task table ---- */

/* the two follow-up callbacks of a task (flag at +0x28 with function +0x2C and four arguments, flag +0x40 with +0x44
 * and four): each runs once, its flag is cleared */
ORIG(0x0603B6A4) void mv_task_after(u32 *t)
{
    if (t[10]) {
        ((void (*)(u32, u32, u32, u32))t[11])(t[12], t[13], t[14], t[15]);
        t[10] = 0;
    }
    if (t[16]) {
        ((void (*)(u32, u32, u32, u32))t[17])(t[18], t[19], t[20], t[21]);
        t[16] = 0;
    }
}

/* the task's last callback (flag +0x58, function +0x5C, eight arguments), run once */
ORIG(0x0603B700) void mv_task_last(u32 *t)
{
    if (t[22]) {
        ((void (*)(u32, u32, u32, u32, u32, u32, u32, u32))t[23])(t[24], t[25], t[26], t[27], t[28], t[29], t[30], t[31]);
        t[22] = 0;
    }
}

/* runs the first n tasks of the table: each one's first callbacks and follow-ups (preparing the ring entry of the
 * one before the last), then every last callback */
ORIG(0x0603B764) void mv_tasks_run(s32 n)
{
    s32 i;
    for (i = 0; ; i++) {
        mv4_task_run(MV4_TASKS + i * 0x80);
        mv4_task_after(MV4_TASKS + i * 0x80);
        if (i == n - 1) break;
        mv4_ring_prep(MV4_RINGS + i * 16);
    }
    for (i = 0; i < n; i++)
        mv4_task_last(MV4_TASKS + i * 0x80);
}

/* runs the first task alone */
ORIG(0x0603B7F0) void mv_task_one(void)
{
    mv4_task_run(MV4_TASKS);
    mv4_task_after(MV4_TASKS);
    mv4_task_last(MV4_TASKS);
}

/* the hook a started run calls: clears the task table and ring area, calls the function that was set (read
 * uncached), and marks the run done */
ORIG(0x0603B828) void mv_run_hook(void)
{
    mv4_clear(MV4_TASKS, 0x180);
    mv4_clear(MV4_RINGS, 0x20);
    ((void (*)(void))MEM32(MV4_BUSY_FN | 0x20000000))();
    *(u32 *)MV4_BUSY = 0;
}

/* starts a run: busy flag, the function to call afterwards, the hook, and a write to the slave CPU's input */
ORIG(0x0603B874) void mv_run_start(u32 fn)
{
    *(u32 *)MV4_BUSY = 1;
    *(u32 *)MV4_BUSY_FN = fn;
    *(u32 *)0x06010010 = FN(0x0603B828);
    MEM16(0x21000000) = 0xFFFF;
}

/* waits until the run is done (the flag read uncached) */
ORIG(0x0603B8A8) void mv_run_wait(void)
{
    while (MEM32(MV4_BUSY | 0x20000000))
        ;
}

/* a run of the second task alone: its ring, callbacks, then the third task's */
ORIG(0x0603B8CC) void mv_run_second_body(void)
{
    mv4_ring_prep(MV4_RINGS);
    mv4_task_run(MV4_TASKS + 0x80);
    mv4_task_after(MV4_TASKS + 0x80);
    mv4_task_last(MV4_TASKS + 0x80);
}

/* task one through the run: first callbacks, then the second body started as a run, the last callback, wait */
ORIG(0x0603B910) void mv_task_two(void)
{
    mv4_task_run(MV4_TASKS);
    mv4_task_after(MV4_TASKS);
    mv_run_start(FN(0x0603B8CC));
    mv4_task_last(MV4_TASKS);
    mv_run_wait();
}

/* the body of a run for tasks 2 and 3 */
ORIG(0x0603B960) void mv_run_third_body(void)
{
    mv4_ring_prep(MV4_RINGS);
    mv4_task_run(MV4_TASKS + 0x80);
    mv4_task_after(MV4_TASKS + 0x80);
    mv4_ring_prep(MV4_RINGS + 0x10);
    mv4_task_run(MV4_TASKS + 0x100);
    mv4_task_after(MV4_TASKS + 0x100);
    mv4_task_last(MV4_TASKS + 0x100);
}

/* three tasks: the first with its callbacks, the next two as a run, then the last callbacks and the wait */
ORIG(0x0603B9CC) void mv_task_three(void)
{
    mv4_task_run(MV4_TASKS);
    mv4_task_after(MV4_TASKS);
    mv_run_start(FN(0x0603B960));
    mv4_task_last(MV4_TASKS);
    mv4_task_last(MV4_TASKS + 0x80);
    mv_run_wait();
}

/* runs the tasks the film has: 1, 2 or 3 parts (other counts: nothing) */
ORIG(0x0603BA2C) void mv_tasks_by_count(s32 n)
{
    if (n == 1) mv_task_one();
    else if (n == 2) mv_task_two();
    else if (n == 3) mv_task_three();
}

/* ---- the film header ---- */

/* reads a film header (hdr, the header's first byte must be 0 or 1) and fills the task table: for each frame-part
 * (chunk type 0x10 or 0x11) its sub-chunks 0x20-0x23 (codebooks) and 0x30-0x32 (frame data) become task callbacks
 * (a 0x80-byte task each: +0x00 codebook builder with its argument at +0x04.., +0x14 the second book, +0x28/+0x40
 * their follow-ups, +0x58 the frame decoder with eight arguments), the rows of each part go to the 16-byte ring
 * entries. depth 24 picks the 32-bit pixel functions, else the 16-bit ones. dst 0: nothing to do, returns 0; first
 * byte above 1: 0x401; no frame chunk found: 0x402. flags bit 31 adds the follow-up callbacks (flags, arg9). Then
 * the tasks are run: by count when the mode word is 3, else all of them */
ORIG(0x0603BA78) s32 mv_film_setup(u8 *hdr, u32 dst, s32 stride, u32 a4, s32 depth, s32 y0, u32 a7, u32 flags,
                                   u32 arg9)
{
    u32 inc20, inc24, f36, f48, f40, f44;
    u32 dpos, count, i, flag52;
    s32 w, h, ytop, ybot;
    u8 *p, *end, *cend;
    u32 *e, *r;
    dpos = 0;
    if (dst == 0) return 0;
    if (hdr[0] > 1) return 0x401;
    mv4_init();
    if (depth == 24) {
        inc20 = 0x1000; inc24 = 0x2000;
        f36 = FN(0x0603CC60); f48 = FN(0x0603B494); f40 = FN(0x0603CF44); f44 = FN(0x0603D168);
    } else {
        inc20 = 0x800; inc24 = 0x1000;
        f36 = FN(0x0603CDD4); f48 = FN(0x0603B52C); f40 = FN(0x0603D066); f44 = FN(0x0603D2A6);
    }
    end = hdr + mv4_len(hdr);
    count = *(u16 *)(hdr + 8);
    p = hdr + 12;
    for (i = 0; i < count; i = (i + 1) & 0xFFFF) {
        while ((u8)(*p - 16) > 1) {
            p += mv4_len(p);
            if (p >= end) return 0x402;
        }
        h = *(s16 *)(p + 10) - *(s16 *)(p + 6);
        w = *(s16 *)(p + 8) - *(s16 *)(p + 4);
        if (dpos == 0) {
            dpos = *(s16 *)(p + 4) * stride + dst + *(s16 *)(p + 6) * 2;
            ytop = y0;
        } else {
            dpos += w * stride;
            if (hdr[0] == 0) {
                r = (u32 *)(MV4_RINGS + (i - 1) * 16);
                r[0] = 1;
                r[1] = y0 + inc24;
                r[2] = y0;
                r[3] = inc24;
            }
            ytop = y0 + inc24;
        }
        ybot = ytop + inc20;
        cend = p + mv4_len(p);
        p += 12;
        if (p < cend) {
            flag52 = flags & 0x80000000;
            do {
                e = (u32 *)(MV4_TASKS + i * 0x80);
                switch (*p) {
                case 0x20: case 0x21:
                    e[0] = 1; e[1] = f36; e[2] = (u32)p; e[3] = ytop; e[4] = 0x0603D3F0;
                    if (flag52) {
                        e[10] = 1; e[11] = f48; e[12] = flags; e[13] = arg9; e[14] = ytop; e[15] = 0x0603D3F0;
                    }
                    break;
                case 0x22: case 0x23:
                    e[5] = 1; e[6] = f36; e[7] = (u32)p; e[8] = ybot; e[9] = 0x0603D3F0;
                    if (flag52) {
                        e[16] = 1; e[17] = f48; e[18] = flags; e[19] = arg9; e[20] = ybot; e[21] = 0x0603D3F0;
                    }
                    break;
                case 0x30: case 0x31: case 0x32:
                    e[22] = 1;
                    e[23] = (*p == 0x31) ? f44 : f40;
                    e[24] = dpos; e[25] = stride; e[26] = h; e[27] = w;
                    e[28] = (u32)(p + 4); e[29] = ytop; e[30] = ybot;
                    e[31] = (*p == 0x30);
                    break;
                default:
                    break;
                }
                p += mv4_len(p);
            } while (p < cend);
        }
    }
    if (MV4_MODE == 3) mv4_tasks_b(count);
    else mv4_tasks_a(count);
    return 0;
}

/* ---- pixel row converters ---- */

/* wraps a read pointer that reached the ring's end back to its start */
#define MV4_WRAP(p) do { if ((u8 *)(p) >= end) (p) = start; } while (0)

/* copies rows x width pixels from a source in depth 24 (3 bytes, B G R order read as b0 b1 b2) or 15 or 8 bits to
 * dst (stride bytes a row) in outdepth 8 (a luma-like byte), 15 or 32 bits; the source is a ring (start..end): a row
 * that might cross the end is read with the wrap checks. dst 0 or an unknown depth: nothing. Returns 0 */
ORIG(0x0603BE70) s32 mv_convert_rows(u8 *src, u8 *dst, s32 stride, u32 depth, u32 outdepth, u32 rows, u32 width,
                                     u8 *start, u8 *end)
{
    u32 r, x, a, b, c, gap, v;
    depth = (u8)depth;
    if (dst == 0) return 0;
    if (depth == 24) {
        if (outdepth == 8) {
            gap = stride - width;
            for (r = 0; r < rows; r++) {
                if (src + width * 3 < end) {
                    for (x = 0; x < width; x++) {
                        src++;
                        a = *src++;
                        b = *src++;
                        *dst++ = (a * 2 + b) >> 2;
                    }
                } else {
                    for (x = 0; x < width; x++) {
                        src++;
                        MV4_WRAP(src);
                        a = *src++;
                        MV4_WRAP(src);
                        b = *src++;
                        MV4_WRAP(src);
                        *dst++ = (a * 2 + b) >> 2;
                    }
                }
                dst += gap;
            }
        } else if (outdepth == 15) {
            gap = (u32)(stride - width * 2) >> 1;
            for (r = 0; r < rows; r++) {
                if (src + width * 3 < end) {
                    for (x = 0; x < width; x++) {
                        a = *src++;
                        b = *src++;
                        c = *src++;
                        v = 0x8000 | (a >> 3) | ((b >> 3) << 5) | ((c >> 3) << 10);
                        *(u16 *)dst = v;
                        dst += 2;
                    }
                } else {
                    for (x = 0; x < width; x++) {
                        a = *src++;
                        v = 0x8000 | (a >> 3);
                        MV4_WRAP(src);
                        b = *src++;
                        v |= (b >> 3) << 5;
                        MV4_WRAP(src);
                        c = *src++;
                        v |= (c >> 3) << 10;
                        MV4_WRAP(src);
                        *(u16 *)dst = v;
                        dst += 2;
                    }
                }
                dst += gap * 2;
            }
        } else {
            gap = (u32)(stride - width * 4) >> 2;
            for (r = 0; r < rows; r++) {
                if (src + width * 3 < end) {
                    for (x = 0; x < width; x++) {
                        a = *src++;
                        b = *src++;
                        c = *src++;
                        *(u32 *)dst = 0x80000000 | a | (b << 8) | (c << 16);
                        dst += 4;
                    }
                } else {
                    for (x = 0; x < width; x++) {
                        a = *src++;
                        v = 0x80000000 | a;
                        MV4_WRAP(src);
                        b = *src++;
                        v |= b << 8;
                        MV4_WRAP(src);
                        c = *src++;
                        v |= c << 16;
                        MV4_WRAP(src);
                        *(u32 *)dst = v;
                        dst += 4;
                    }
                }
                dst += gap * 4;
            }
        }
    } else if (depth == 15) {
        gap = (u32)(stride - width * 2) >> 1;
        for (r = 0; r < rows; r++) {
            if (src + width * 2 < end) {
                for (x = 0; x < width; x++) {
                    v = *(s16 *)src;
                    src += 2;
                    *(u16 *)dst = v | 0xFFFF8000;
                    dst += 2;
                }
            } else {
                for (x = 0; x < width; x++) {
                    v = *(s16 *)src;
                    *(u16 *)dst = v | 0xFFFF8000;
                    src += 2;
                    dst += 2;
                    MV4_WRAP(src);
                }
            }
            dst += gap * 2;
        }
    } else if (depth == 8) {
        gap = stride - width;
        for (r = 0; r < rows; r++) {
            if (src + width < end) {
                for (x = 0; x < width; x++)
                    *dst++ = *src++;
            } else {
                for (x = 0; x < width; x++) {
                    *dst++ = *src++;
                    MV4_WRAP(src);
                }
            }
            dst += gap;
        }
    }
    return 0;
}

/* ---- fills and moves ---- */

/* fills n halfwords at dst with v, from the end backward */
ORIG(0x0603C1E0) void mv_fill16(u16 *dst, u32 v, s32 n)
{
    u16 *p = dst + n;
    if (n > 0)
        do {
            *--p = (u16)v;
        } while (--n);
}

/* fills n words at dst with v, from the end backward */
ORIG(0x0603C1FC) void mv_fill32(u32 *dst, u32 v, s32 n)
{
    u32 *p = dst + n;
    if (n > 0)
        do {
            *--p = v;
        } while (--n);
}

/* copies n words from src to dst, from the end backward */
ORIG(0x0603C218) void mv_copy32_back(u32 *dst, u32 *src, s32 n)
{
    dst += n;
    src += n;
    if (n > 0)
        do {
            *--dst = *--src;
        } while (--n);
}

/* moves n bytes (an overlapping move: forward when dst is below src, backward when above) */
ORIG(0x0603C23C) void mv_move8(u8 *dst, u8 *src, s32 n)
{
    if (dst < src) {
        if (n > 0)
            do {
                *dst++ = *src++;
            } while (--n);
    } else if (dst > src) {
        dst += n;
        src += n;
        if (n > 0)
            do {
                *--dst = *--src;
            } while (--n);
    }
}

/* the same for n words */
ORIG(0x0603C280) void mv_move32(u32 *dst, u32 *src, s32 n)
{
    if (dst < src) {
        if (n > 0)
            do {
                *dst++ = *src++;
            } while (--n);
    } else if (dst > src) {
        dst += n;
        src += n;
        if (n > 0)
            do {
                *--dst = *--src;
            } while (--n);
    }
}

/* rotates a ring of n bytes held at b (n bytes) by m with a scratch area a (m bytes): a = b[0..m), then b slides
 * down by m, and a goes to the end */
ORIG(0x0603C2C4) void mv_rotate8(u32 a, u32 b, s32 n, s32 m)
{
    n -= m;
    mv4_copy8(a, b, m);
    mv4_copy8(b, b + m, n);
    b += n;
    mv4_copy8(b, a, m);
}

/* the same on words */
ORIG(0x0603C310) void mv_rotate32(u32 a, u32 b, s32 n, s32 m)
{
    n -= m;
    mv4_copy32(a, b, m);
    mv4_copy32(b, b + m * 4, n);
    b += n * 4;
    mv4_copy32(b, a, m);
}

/* a timing loop: n passes */
ORIG(0x0603C460) void mv_spin(s32 n)
{
    volatile s32 k = n;
    do {
        k--;
    } while (k > 0);
}

/* ---- sound slots ---- */

/* for each of the 32 objects whose type is 4, whose sound-slot byte (table at 0x0603C1D8) has a bit in mask and
 * whose two counters (+0x140 and +0x150) are more than 2 apart: counts it at +0xC8 and notifies it */
ORIG(0x0603C474) void mv_snd_notify(u32 mask)
{
    u32 i, rec;
    u32 *pp;
    mask = (u8)mask;
    for (i = 0; i < 32; i++) {
        pp = mv4_slot(i);
        if (pp) {
            rec = *pp;
            if (mv4_f(rec, 0x3C) == 4
                && (*(u8 *)(MV4_BITBYTE + mv4_f(rec, 0x20)) & mask) != 0
                && mv4_f(rec, 0x38 + 0x108) - mv4_f(rec, 0x38 + 0x118) > 2) {
                mv4_f(rec, 0x38 + 0x90) = mv4_f(rec, 0x38 + 0x90) + 1;
                mv4_notify(pp);
            }
        }
    }
}

/* takes slot i's byte from sound RAM into the table of last-seen bytes (returns the slot number as the original
 * leaves it) */
ORIG(0x0603C4F4) u32 mv_snd_latch(u32 i)
{
    *(u8 *)(MV4_SND_LAST + i) = MEM8(MV4_SNDTAB + i * 2 + MEM32(MV4_SNDREG));
    return i;
}

/* reads the 8 slot bytes; those that changed are kept and their bits (table at 0x0603C1D8) collected; if any,
 * the notify function runs with them */
ORIG(0x0603C520) void mv_snd_poll(void)
{
    u32 i, mask;
    u8 c;
    u8 *last;
    mask = 0;
    last = (u8 *)MV4_SND_LAST;
    for (i = 0; i < 8; i++) {
        c = MEM8(MV4_SNDTAB + i * 2 + MEM32(MV4_SNDREG));
        if (*last != c) {
            *last = c;
            mask = (u8)(*(u8 *)(MV4_BITBYTE + i) | mask);
        }
        last++;
    }
    if (mask != 0) mv4_snd_notify(mask);
}

/* ---- the stream's position ---- */

/* reads an object's position: out1 = the sample counter scaled (counter at +0xC4 times the divisor at +0x158 / 1024,
 * or the counter alone when the divisor is 0); out2 = +0x30 of the object when there is no divisor or the flag at
 * +0x15C is 1, else 0 */
ORIG(0x0603C588) void mv_stream_pos(u32 *pp, u32 *out1, u32 *out2)
{
    u32 rec = *pp;
    s32 div = mv4_f(rec, 0x38 + 0x120);
    if (div == 0) {
        *out1 = mv4_f(rec, 0x38 + 0x8C);
        *out2 = mv4_f(rec, 0x30);
    } else {
        *out1 = (u32)(mv4_f(rec, 0x38 + 0x8C) * div) >> 10;
        if (mv4_f(rec, 0x38 + 0x124) == 1) *out2 = mv4_f(rec, 0x30);
        else *out2 = 0;
    }
}

/* sends a position command to the CD block (the command words are built from the stream's position: the count
 * scaled by a division and a shift table, the object's byte 0x23, the given a and b (-1: the stream's own), and
 * zeros), with interrupts masked and retried while the block is busy (a timing loop in between) */
ORIG(0x0603C5D4) void mv_cd_send_pos(u32 *pp, s32 a, s32 b)
{
    u32 rec, lvl, cmdw[3];
    u8 *c = (u8 *)cmdw;
    s32 o1, o2, d, sh, q, v;
    rec = *pp;
    if (mv4_f(rec, 0xB4) == 0) return;
    mv4_pos(pp, (u32 *)&o1, (u32 *)&o2);
    d = mv4_div(44100, o1 + 1);
    sh = *(s8 *)(MV4_LOG2TAB + d);
    q = mv4_shr(44100, sh);
    v = mv4_div((o1 - q) << 10, q);
    c[0] = *(u8 *)(rec + 0x23);
    if (a == -1) c[1] = (u8)o2;
    else c[1] = (u8)a;
    if (b == -1) c[2] = *(u8 *)(rec + 4 + 0x2B);
    else c[2] = (u8)b;
    *(u16 *)(c + 4) = (((-sh) & 15) << 11) | (v & 0x3FF);
    c[6] = 0;
    c[7] = 0;
    c[8] = 0;
    c[9] = 0;
    lvl = (MV4_SR_GET() & 0xF0) >> 4;
    MV4_SR_SET(MV4_SR_GET() | 0xF0);
    while (mv4_cdcmd2(c) == 1) {
        MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | (lvl << 4));
        mv4_delay(100);
        MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | 0xF0);
    }
    MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | (lvl << 4));
}

/* the long form of that command: 10 command words (flags from the track record at +0x180: 0x80 unless its byte
 * 0x25 is 1, 0x10 unless its byte 0x26 is 0x10; the object's position fields), sent the same way; when the trace
 * flag is set the words go to the log; ends by latching the slot byte of the object's id. Returns what the latch
 * returns (the id), or the record pointer when the object is not ready */
ORIG(0x0603C724) u32 mv_cd_send_full(u32 *pp)
{
    u32 rec, tr, lvl, cmdw[6];
    u8 *c = (u8 *)cmdw;
    u8 *r = c + 8;
    s32 o1, o2, d, sh, q, v;
    u32 fl, x;
    rec = *pp;
    tr = mv4_f(rec, 0x180);
    if (mv4_f(rec, 0xB4) == 0) return tr;
    mv4_pos(pp, (u32 *)&o1, (u32 *)&o2);
    d = mv4_div(44100, o1 + 1);
    sh = *(s8 *)(MV4_LOG2TAB + d);
    q = mv4_shr(44100, sh);
    v = mv4_div((o1 - q) << 10, q);
    r[0] = *(u8 *)(rec + 0x23);
    r[1] = (u8)o2;
    r[2] = *(u8 *)(rec + 0x2F);
    *(u16 *)(r + 4) = (((-sh) & 15) << 11) | (v & 0x3FF);
    r[6] = 0;
    r[7] = 0;
    r[8] = 0;
    r[9] = 0;
    fl = (*(u8 *)(tr + 0x25) == 1) ? 0 : 0x80;
    x = (*(u8 *)(tr + 0x26) == 16) ? fl : (16 | fl);
    c[0] = x;
    *(u16 *)(c + 2) = *(u32 *)(rec + 4 + 0x20) >> 4;
    *(u16 *)(c + 4) = *(u16 *)(rec + 4 + 0x26);
    lvl = (MV4_SR_GET() & 0xF0) >> 4;
    MV4_SR_SET(MV4_SR_GET() | 0xF0);
    while (mv4_cdcmd3(c, r) == 1) {
        MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | (lvl << 4));
        mv4_delay(100);
        MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | 0xF0);
    }
    if (MV4_TRACE_FLAG) {
        mv4_log(0x50636D53);
        mv4_log(((c[0] << 8 | r[0]) << 16) | (u16)MV4_TRACE_ID);
        mv4_log((u32)pp);
        mv4_log((*(s16 *)(c + 2) << 16) | *(u16 *)(c + 4));
    }
    x = mv4_latch(*(u32 *)(rec + 4 + 0x1C));
    MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | (lvl << 4));
    return x;
}

/* the short command: the object's id byte (+0x23) sent until the block takes it, then logged when the trace flag is
 * set */
ORIG(0x0603C910) void mv_cd_wait_ready(u32 *pp)
{
    u32 rec, lvl;
    rec = *pp;
    if (mv4_f(rec, 0xB4) == 0) return;
    lvl = (MV4_SR_GET() & 0xF0) >> 4;
    MV4_SR_SET(MV4_SR_GET() | 0xF0);
    while (mv4_cdcmd1(*(u8 *)(rec + 4 + 31)) == 1) {
        MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | (lvl << 4));
        mv4_delay(100);
        MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | 0xF0);
    }
    if (MV4_TRACE_FLAG) {
        mv4_log(0x50636D45);
        mv4_log((*(u32 *)(rec + 4 + 28) << 16) | (u16)MV4_TRACE_ID);
        mv4_log((u32)pp);
        mv4_log(0);
    }
    MV4_SR_SET((MV4_SR_GET() & 0xFFFFFF0F) | (lvl << 4));
}

/* ---- the ring buffers ---- */

/* moves n bytes of the ring held at c (size d) at address a (aligned up to 4, b reduced to match and rounded down
 * to 4) in pieces of at most b bytes: a word move when the piece is a multiple of 4, else a byte move */
ORIG(0x0603C9DC) void mv_ring_move(u32 a, u32 b, u32 c, u32 d, s32 n)
{
    s32 piece;
    if (a & 3) {
        a = (a + 3) & ~3;
        b -= 4;
    }
    b &= ~3;
    while (n > 0) {
        piece = b;
        if (piece > n) piece = n;
        if ((piece & 3) == 0)
            mv4_move32(a, c, d >> 2, piece >> 2);
        else
            mv4_move8(a, c, d, piece);
        n -= piece;
    }
}

/* how much of the object's ring is free: out5 = the free bytes (the ring size minus what the reader has taken, the
 * count in words doubled unless the byte at the track is 8), out3/out2 = where the free part starts and, when it
 * runs past the ring end, the part that fits; all 0 when the ring is full */
ORIG(0x0603CA68) void mv_ring_free(u32 *pp, u32 *out2, u32 *out3, u32 *out4, s32 *out5)
{
    u32 rec = *pp;
    u32 tr = mv4_f(rec, 0x180);
    s32 taken, free_, a, b;
    u32 area = rec + 0x38;
    taken = mv4_f(area, 0xA0) + mv4_f(area, 0x90) * 0x1000;
    if (*(u8 *)(tr + 0x26) == 8) taken = mv4_f(area, 0x98) - taken;
    else taken = (mv4_f(area, 0x98) - taken) * 2;
    free_ = mv4_f(area, 0x80) - taken;
    *out5 = free_;
    if (free_ == 0) {
        *out4 = 0;
        *out2 = 0;
        *out3 = 0;
    } else {
        a = mv4_f(area, 0x88);
        b = mv4_f(area, 0x84);
        if ((u32)(a + free_) > (u32)b) *out4 = b - a;
        else *out4 = free_;
        *out2 = mv4_f(area, 0x88);
        *out3 = mv4_f(area, 0x88) + (((u32)mv4_f(area, 0x80) >> 1) << 1);
    }
}

/* moves the ring's write position on by n bytes (the count at +0xD0 by n, or n / 2 unless the track's byte 0x26 is
 * 8; the position at +0xC0 by n rounded down to even, back by the ring size when it reached the end) */
ORIG(0x0603CB10) void mv_ring_advance(u32 *pp, u32 n)
{
    u32 rec = *pp;
    u32 area = rec + 0x38;
    u32 tr = mv4_f(rec, 0x180);
    u32 cnt, pos;
    cnt = (*(u8 *)(tr + 0x26) == 8) ? n : (n >> 1);
    mv4_f(area, 0x98) = cnt + mv4_f(area, 0x98);
    pos = mv4_f(area, 0x88) + (((n >> 1) << 1));
    mv4_f(area, 0x88) = pos;
    if (pos >= (u32)mv4_f(area, 0x84))
        mv4_f(area, 0x88) = pos - (((u32)mv4_f(area, 0x80) >> 1) << 1);
}

/* ---- the SCU DSP helpers (a program of 32 words is kept in the module, loaded here) ---- */

/* loads the DSP program: control cleared, load mode, the 32 words written to the program port; returns the pointer
 * past the program */
ORIG(0x0603CB70) u32 *mv_dsp_load(void)
{
    volatile u32 *d = (volatile u32 *)MV4_DSP;
    u32 *p;
    u32 n;
    d[0] = 0;
    (void)d[0];
    p = (u32 *)MV4_DSP_PROG;
    d[0] = 0x8000;
    for (n = 32; n != 0; n--)
        d[1] = *p++;
    return p;
}

/* starts the DSP with three parameters (a and b in words, c): the data pointers go to the data port, then the
 * control word. Returns 0 */
ORIG(0x0603CB8C) u32 mv_dsp_start(u32 a, u32 b, u32 c)
{
    volatile u32 *d = (volatile u32 *)MV4_DSP;
    d[2] = 0;
    d[3] = b >> 2;
    d[3] = a >> 2;
    d[3] = c;
    d[0] = 0x18000;
    return 0;
}

/* waits until the DSP is no longer busy (control bit 16); returns the last control word */
ORIG(0x0603CBA2) u32 mv_dsp_wait(void)
{
    u32 v;
    do {
        v = MEM32(MV4_DSP);
    } while (v & 0x10000);
    return v;
}

/* 1 when the DSP is not busy, else 0 */
ORIG(0x0603CBB0) u32 mv_dsp_idle(void)
{
    return (MEM32(MV4_DSP) & 0x10000) ? 0 : 1;
}

/* ---- codebook builders ---- */

/* builds one codebook of 32-bit pixels from a chunk at src (type 0x20 or 0x22: every entry; 0x21 or 0x23: only the
 * entries whose bit is set in the 32-bit masks that interleave with the data): each entry is four luma bytes and a
 * chroma pair (6 bytes) made into four words (colour tables at 0x060B9CE0, 0x80000000 set). The end of what was
 * written goes to *outp */
ORIG(0x0603CC60) void mv_codebook32(u8 *src, u32 *dst, u32 **outp)
{
    u32 type, len, mask, k;
    s32 cnt;
    u8 *p, *end;
    s32 b4, b5, y2;
    u8 *tu, *tv, *tm;
    type = (*(u16 *)src >> 8) & 0xFF;
    len = ((*(u16 *)src & 0xFF) << 16) | *(u16 *)(src + 2);
    p = src + 4;
    end = p + len - 10;
    if (p > end) {
        *outp = dst;
        return;
    }
#define MV4_BLK32 do { \
        b4 = *(s8 *)(p + 4); b5 = *(s8 *)(p + 5); \
        tu = (u8 *)(0x060B9CE0 + b4 * 4); tv = (u8 *)(0x060B9CE0 + b5 * 4); \
        tm = (u8 *)(0x060B9CE0 + (((-b4 - b5 * 2) >> 1) << 1)); \
        for (k = 0; k < 4; k++) { \
            y2 = p[k] * 2; \
            dst[k] = (u32)*(s16 *)(tv + y2) | ((u32)*(s16 *)(tu + y2) << 16) | ((u32)*(s16 *)(tm + y2) << 8) \
                     | 0x80000000; \
        } \
        p += 6; \
    } while (0)
    if (type == 0x20 || type == 0x22) {
        do {
            MV4_BLK32;
            dst += 4;
        } while (p <= end);
    } else {
        cnt = 1;
        mask = 0;
        do {
            if (--cnt == 0) {
                mask = ((u32)*(u16 *)p << 16) | *(u16 *)(p + 2);
                p += 4;
                cnt = 32;
            }
            if (mask & 0x80000000) MV4_BLK32;
            mask <<= 1;
            dst += 4;
        } while (p <= end);
    }
    *outp = dst;
}
#undef MV4_BLK32

/* the same for 16-bit pixels (colour tables at 0x060B9800, bytes), four halfwords an entry, 0x8000 set */
ORIG(0x0603CDD4) void mv_codebook16(u8 *src, u16 *dst, u16 **outp)
{
    u32 type, len, mask, k;
    s32 cnt;
    u8 *p, *end;
    s32 b4, b5, y;
    u8 *tu, *tv, *tm;
    type = (*(u16 *)src >> 8) & 0xFF;
    len = ((*(u16 *)src & 0xFF) << 16) | *(u16 *)(src + 2);
    p = src + 4;
    end = p + len - 10;
    if (p > end) {
        *outp = dst;
        return;
    }
#define MV4_BLK16 do { \
        b4 = *(s8 *)(p + 4); b5 = *(s8 *)(p + 5); \
        tu = (u8 *)(0x060B9800 + b4 * 2); tv = (u8 *)(0x060B9800 + b5 * 2); \
        tm = (u8 *)(0x060B9800 + ((-b4 - b5 * 2) >> 1)); \
        for (k = 0; k < 4; k++) { \
            y = p[k]; \
            dst[k] = (u32)*(s8 *)(tv + y) | (((*(s8 *)(tm + y) << 3) | (*(s8 *)(tu + y) << 8)) << 2) | 0xFFFF8000; \
        } \
        p += 6; \
    } while (0)
    if (type == 0x20 || type == 0x22) {
        do {
            MV4_BLK16;
            dst += 4;
        } while (p <= end);
    } else {
        cnt = 1;
        mask = 0;
        do {
            if (--cnt == 0) {
                mask = ((u32)*(u16 *)p << 16) | *(u16 *)(p + 2);
                p += 4;
                cnt = 32;
            }
            if (mask & 0x80000000) MV4_BLK16;
            mask <<= 1;
            dst += 4;
        } while (p <= end);
    }
    *outp = dst;
}
#undef MV4_BLK16

/* ---- block decoders ---- */

/* the next 32-bit mask word of the byte stream (big endian) */
#define MV4_MASK_READ(ix, mask) do { \
        (mask) = ((u32)(ix)[0] << 24) | ((u32)(ix)[1] << 16) | ((u32)(ix)[2] << 8) | (u32)(ix)[3]; \
        (ix) += 4; \
    } while (0)
/* a 4x4 block of 32-bit pixels from four 2x2 pieces of the V4 book (the first piece's index already read) */
#define MV4_V4_32(q, i0, ix, cb) do { \
        q = (u32 *)((cb) + (i0) * 16); \
        ((u32 *)p0)[0] = q[0]; ((u32 *)p0)[1] = q[1]; ((u32 *)p1)[0] = q[2]; ((u32 *)p1)[1] = q[3]; \
        q = (u32 *)((cb) + *(ix)++ * 16); \
        ((u32 *)p0)[2] = q[0]; ((u32 *)p0)[3] = q[1]; ((u32 *)p1)[2] = q[2]; ((u32 *)p1)[3] = q[3]; \
        q = (u32 *)((cb) + *(ix)++ * 16); \
        ((u32 *)p2)[0] = q[0]; ((u32 *)p2)[1] = q[1]; ((u32 *)p3)[0] = q[2]; ((u32 *)p3)[1] = q[3]; \
        q = (u32 *)((cb) + *(ix)++ * 16); \
        ((u32 *)p2)[2] = q[0]; ((u32 *)p2)[3] = q[1]; ((u32 *)p3)[2] = q[2]; ((u32 *)p3)[3] = q[3]; \
    } while (0)
/* ... or one piece of the V1 book spread over the block */
#define MV4_V1_32(q, idx, cb) do { \
        q = (u32 *)((cb) + (idx) * 16); \
        a = q[0]; b = q[1]; \
        ((u32 *)p0)[0] = a; ((u32 *)p0)[1] = a; ((u32 *)p1)[0] = a; ((u32 *)p1)[1] = a; \
        ((u32 *)p0)[2] = b; ((u32 *)p0)[3] = b; ((u32 *)p1)[2] = b; ((u32 *)p1)[3] = b; \
        a = q[2]; b = q[3]; \
        ((u32 *)p2)[0] = a; ((u32 *)p2)[1] = a; ((u32 *)p3)[0] = a; ((u32 *)p3)[1] = a; \
        ((u32 *)p2)[2] = b; ((u32 *)p2)[3] = b; ((u32 *)p3)[2] = b; ((u32 *)p3)[3] = b; \
    } while (0)
/* the same for 16-bit pixels (8-byte book entries: two words) */
#define MV4_V4_16(q, i0, ix, cb) do { \
        q = (u32 *)((cb) + (i0) * 8); \
        ((u32 *)p0)[0] = q[0]; ((u32 *)p1)[0] = q[1]; \
        q = (u32 *)((cb) + *(ix)++ * 8); \
        ((u32 *)p0)[1] = q[0]; ((u32 *)p1)[1] = q[1]; \
        q = (u32 *)((cb) + *(ix)++ * 8); \
        ((u32 *)p2)[0] = q[0]; ((u32 *)p3)[0] = q[1]; \
        q = (u32 *)((cb) + *(ix)++ * 8); \
        ((u32 *)p2)[1] = q[0]; ((u32 *)p3)[1] = q[1]; \
    } while (0)
#define MV4_V1_16(q, idx, cb) do { \
        q = (u32 *)((cb) + (idx) * 8); \
        a = q[0]; \
        b = (a & 0xFFFF0000) | (a >> 16); \
        a = (a << 16) | (a & 0xFFFF); \
        ((u32 *)p0)[0] = b; ((u32 *)p1)[0] = b; ((u32 *)p0)[1] = a; ((u32 *)p1)[1] = a; \
        a = q[1]; \
        b = (a & 0xFFFF0000) | (a >> 16); \
        a = (a << 16) | (a & 0xFFFF); \
        ((u32 *)p2)[0] = b; ((u32 *)p3)[0] = b; ((u32 *)p2)[1] = a; ((u32 *)p3)[1] = a; \
    } while (0)
/* the mask-bit counter: one bit is taken per block; the counter reaching 0 reads the next mask word */
#define MV4_NEXT_BIT(ix, cnt, mask) do { \
        if (--(cnt) == 0) { MV4_MASK_READ(ix, mask); (cnt) = 32; } \
    } while (0)

/* decodes a w x h area of 32-bit pixels (stride bytes a row) in 4x4 blocks from the byte stream ix with the V4 book
 * cb4 and the V1 book cb1: when mflag is set a 32-bit mask word per 32 blocks says V4 (1) or V1 (0) for each, else
 * every block is V1 */
ORIG(0x0603CF44) void mv_blocks32(u8 *dst, u32 stride, u32 w, u32 h, u8 *ix, u8 *cb4, u8 *cb1, u32 mflag)
{
    u8 *p0, *p1, *p2, *p3;
    u32 adv, rows, cols, mask, c, a, b, idx;
    s32 cnt;
    u32 *q;
    p0 = dst;
    p1 = p0 + stride;
    p2 = p1 + stride;
    p3 = p2 + stride;
    adv = (stride - w) << 2;
    rows = h >> 2;
    cols = w >> 2;
    if (rows == 0 || cols == 0) return;
    mask = 0;
    cnt = 1;
    if (!mflag) cnt = -1;
    do {
        c = cols;
        do {
            MV4_NEXT_BIT(ix, cnt, mask);
            idx = *ix++;
            if (mask & 0x80000000) {
                mask <<= 1;
                MV4_V4_32(q, idx, ix, cb4);
            } else {
                mask <<= 1;
                MV4_V1_32(q, idx, cb1);
            }
            p0 += 16; p1 += 16; p2 += 16; p3 += 16;
        } while (--c);
        p0 += adv; p1 += adv; p2 += adv; p3 += adv;
    } while (--rows);
}

/* the same for 16-bit pixels */
ORIG(0x0603D066) void mv_blocks16(u8 *dst, u32 stride, u32 w, u32 h, u8 *ix, u8 *cb4, u8 *cb1, u32 mflag)
{
    u8 *p0, *p1, *p2, *p3;
    u32 adv, rows, cols, mask, c, a, b, idx;
    s32 cnt;
    u32 *q;
    p0 = dst;
    p1 = p0 + stride;
    p2 = p1 + stride;
    p3 = p2 + stride;
    w >>= 1;
    adv = (stride - w) << 2;
    rows = h >> 2;
    cols = w >> 1;
    if (rows == 0 || cols == 0) return;
    mask = 0;
    cnt = 1;
    if (!mflag) cnt = -1;
    do {
        c = cols;
        do {
            MV4_NEXT_BIT(ix, cnt, mask);
            idx = *ix++;
            if (mask & 0x80000000) {
                mask <<= 1;
                MV4_V4_16(q, idx, ix, cb4);
            } else {
                mask <<= 1;
                MV4_V1_16(q, idx, cb1);
            }
            p0 += 8; p1 += 8; p2 += 8; p3 += 8;
        } while (--c);
        p0 += adv; p1 += adv; p2 += adv; p3 += adv;
    } while (--rows);
}

/* the inter-frame form for 32-bit pixels: each block takes two mask bits, the first (0) leaves the block as it is,
 * the second picks V4 (1) or V1 (0) */
ORIG(0x0603D168) void mv_blocks32_inter(u8 *dst, u32 stride, u32 w, u32 h, u8 *ix, u8 *cb4, u8 *cb1)
{
    u8 *p0, *p1, *p2, *p3;
    u32 adv, rows, cols, mask, c, a, b, idx;
    s32 cnt;
    u32 *q;
    p0 = dst;
    p1 = p0 + stride;
    p2 = p1 + stride;
    p3 = p2 + stride;
    adv = (stride - w) << 2;
    rows = h >> 2;
    cols = w >> 2;
    if (rows == 0 || cols == 0) return;
    cnt = 1;
    do {
        c = cols;
        do {
            MV4_NEXT_BIT(ix, cnt, mask);
            if (mask & 0x80000000) {
                mask <<= 1;
                MV4_NEXT_BIT(ix, cnt, mask);
                idx = *ix++;
                if (mask & 0x80000000) {
                    mask <<= 1;
                    MV4_V4_32(q, idx, ix, cb4);
                } else {
                    mask <<= 1;
                    MV4_V1_32(q, idx, cb1);
                }
            } else {
                mask <<= 1;
            }
            p0 += 16; p1 += 16; p2 += 16; p3 += 16;
        } while (--c);
        p0 += adv; p1 += adv; p2 += adv; p3 += adv;
    } while (--rows);
}

/* the inter-frame form for 16-bit pixels */
ORIG(0x0603D2A6) void mv_blocks16_inter(u8 *dst, u32 stride, u32 w, u32 h, u8 *ix, u8 *cb4, u8 *cb1)
{
    u8 *p0, *p1, *p2, *p3;
    u32 adv, rows, cols, mask, c, a, b, idx;
    s32 cnt;
    u32 *q;
    p0 = dst;
    p1 = p0 + stride;
    p2 = p1 + stride;
    p3 = p2 + stride;
    w >>= 1;
    adv = (stride - w) << 2;
    rows = h >> 2;
    cols = w >> 1;
    if (rows == 0 || cols == 0) return;
    cnt = 1;
    do {
        c = cols;
        do {
            MV4_NEXT_BIT(ix, cnt, mask);
            if (mask & 0x80000000) {
                mask <<= 1;
                MV4_NEXT_BIT(ix, cnt, mask);
                idx = *ix++;
                if (mask & 0x80000000) {
                    mask <<= 1;
                    MV4_V4_16(q, idx, ix, cb4);
                } else {
                    mask <<= 1;
                    MV4_V1_16(q, idx, cb1);
                }
            } else {
                mask <<= 1;
            }
            p0 += 8; p1 += 8; p2 += 8; p3 += 8;
        } while (--c);
        p0 += adv; p1 += adv; p2 += adv; p3 += adv;
    } while (--rows);
}
