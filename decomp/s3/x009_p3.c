/* X009 (S3 V1.001): the opening movie player's library, part 3 (0x06039744-0x0603B668): the stream handle's
 * small accessors, the ring-buffer feed (mv_feed) and its end-of-data fill, the slot table, the debug trace
 * writer, and the film-chunk helpers */
#include "sf3.h"
#include "x009_lib.h"

/* a start the library header misses: the second functions inside the slots of 0x06039744 and 0x06039A20 */
ENTRY(0x06039754)
ENTRY(0x06039A50)

/* ---- shared with the other batches (own prefix mv3_) ----
 * A stream handle h (u32 *): *h = H, the stream's state block; H+4 (P4) a small block, H+0x38 (B) the work area
 * most functions use (fields named by offset from B), H[0x180] (F) the film header. */
#define mv3_w(p, o)   (*(u32 *)((u8 *)(p) + (o)))
#define mv3_s(p, o)   (*(s32 *)((u8 *)(p) + (o)))
#define mv3_b(p, o)   (*(u8 *)((u8 *)(p) + (o)))
#define mv3_cur       (*(u32 **)0x060B9614)   /* the current stream handle (pointer to a handle) */
#define mv3_slotmask  (*(u32 *)0x060B9610)    /* bit mask of the slots in use */
#define mv3_slots     0x060B9620              /* the slot array, 4 bytes a slot */
#define mv3_slotbit   ((u32 *)0x0603C158)     /* table: the mask bit of each slot */
#define mv3_trace_on  (*(u32 *)(0x060B96D0 + 0x10))   /* the debug trace switch */
#define mv3_tick      (*(u32 *)0x060B9600)    /* a counter whose low 16 bits go in the trace */
#define mv3_flag_d0   (*(u32 *)0x0603D3D0)
#define mv3_flag_d4   (*(u32 *)0x0603D3D4)
#define mv3_flag_dc   (*(u32 *)0x0603D3DC)

#define mv_err        CALLF(0x06038594, void, (s32))                /* records an error code */
#define mv_hdr        CALLF(0x06038E10, u8 *, (u32 *))              /* H+4 */
#define mv_work       CALLF(0x06038E1C, u8 *, (u32 *))              /* H+0x38 */
#define mv_film       CALLF(0x06038E28, u8 *, (u32 *))              /* the film header F */
#define mv_set_state2 CALLF(0x06038E38, void, (u32 *))              /* state 2 */
#define mv_chain_next CALLF(0x06038E48, void, (u8 *, u8 *, u8 *))   /* per-segment hook (B, P4, F) */
#define mv_close      CALLF(0x060390A8, void, (u32))
#define mv_ring_copy  CALLF(0x06038CC8, void, (u32 *, u32, u32))
#define mv_ring_done  CALLF(0x06038CFC, void, (u32 *, u32))
#define mv_same_chk   CALLF(0x06039358, s32, (u32 *))
#define mv_streams_eq CALLF(0x06039770, s32, (u32 *, u32 *))
#define mv_log        CALLF(0x0603B3A8, void, (u32))
#define mv_udiv       CALLF(0x06021024, u32, (u32, u32))
#define mv_vacancy    CALLF(0x0603CA68, void, (u32 *, u32 *, u32 *, u32 *, u32 *))
#define mv_clear      CALLF(0x0603C1E0, void, (u32, u32, u32))      /* fill n halfwords with a value */
#define mv_dma_a      CALLF(FN1ST(0x0600D0F4), void, (u32, u32, u32))
#define mv_dma_b      CALLF(0x0603CB8C, void, (u32, u32, u32))
#define mv_dma_c      CALLF(0x0603C218, void, (u32, u32, u32))
#define mv_dma_init   CALLF(0x0603CB70, void, (void))
#define mv_dma_wait   CALLF(0x0603CB10, void, (u32 *, u32))
#define mv_fn06038EF4 CALLF(0x06038EF4, void, (u32 *))
#define mv_fn06038D8C CALLF(0x06038D8C, void, (u32 *, u32))
#define mv_fn06039064 CALLF(0x06039064, void, (u32 *))
#define mv_fn060390E4 CALLF(0x060390E4, s32, (u32 *))
#define mv_fn060395A4 CALLF(0x060395A4, s32, (u32 *))
#define mv_fn0603A958 CALLF(0x0603A958, s32, (u32 *, void *, void *))   /* the free room / position pair (two outputs) */
#define mv_fn0603B09C CALLF(0x0603B09C, s32, (u32 *, void *, void *))
#define mv_fn0603C910 CALLF(0x0603C910, s32, (u32 *))
#define mv_fn0603BE70 CALLF(0x0603BE70, u32, (u32, u32, u32, u32, u32, u32, u32, u32, u32))
#define mv_fn0603BA78 CALLF(0x0603BA78, u32, (u32, u32, u32, u32, u32, u32, u32, u32, u32))
#define mv_fn0603C588 CALLF(0x0603C588, void, (u32 *, void *, void *))
#define mv_sdiv       CALLF(0x06020E14, s32, (s32, s32))
#define mv_clock      CALLF(0x0603A768, u32, (void))
#define mv_clock_since CALLF(0x0603A82C, s32, (u32 *))

/* this part's own functions, called by address */
#define mv3_c_feed     CALLF(0x06039B84, s32, (u32 *))
#define mv3_c_fill     CALLF(0x06039F34, void, (u32 *))
#define mv3_c_next     CALLF(0x0603A088, u32, (u32 *))
#define mv3_c_chunk    CALLF(0x0603A0F4, s32, (u32 *))
#define mv3_c_copy     CALLF(0x0603980C, s32, (u32 *, u32 *))
#define mv3_c_substart CALLF(0x06039A84, void, (u8 *, u32))

#define mv3_t(i)       (((u32 *)0x060B96D0)[i])   /* the trace buffer's control block (see mv_trace_buf) */
#define mv_pos_scaled_c CALLF(0x0603A884, s32, (u32 *))
#define mv3c_samples   CALLF(0x0603B174, s32, (u32 *, s32))
#define mv3c_memcpy    CALLF(0x060210F0, void, (u32, u32, u32))
#define mv3c_tset      CALLF(0x0603B270, void, (u32))
#define mv3c_tbuf      CALLF(0x0603B280, void, (u32, u32))
#define mv3c_puts      CALLF(0x0603B360, void, (u32))
#define mv3c_wrap      CALLF(0x0603B318, void, (void))

/* the status register: read, and set */
#define mv3_sr_get()  ({ u32 _s; __asm__ volatile("stc sr,%0" : "=r"(_s)); _s; })
#define mv3_sr_set(v) __asm__ volatile("ldc %0,sr" : : "r"(v) : "memory")

/* the ring buffer position of byte offset v6 (B+0x9C base, B+0xA4 origin, B+0xA8 size): the wrap done with the
 * unsigned divide helper; the result in dst (d is a scratch) */
#define MV3_RING(dst, B, v6, d)                                                       \
    do {                                                                              \
        if ((v6) < mv3_w(B, 0x70)) {                                                  \
            (dst) = mv3_w(B, 100) + ((v6) - mv3_w(B, 0x6C));                          \
        } else {                                                                      \
            (dst) = mv3_w(B, 100);                                                    \
            (d) = (v6) - mv3_w(B, 0x6C);                                              \
            if ((s32)(d) < 0)                                                         \
                (dst) = (dst) - ((mv3_w(B, 0x6C) - (v6)) -                            \
                                 mv_udiv(mv3_w(B, 0x6C) - (v6), mv3_w(B, 0x70)) *     \
                                     mv3_w(B, 0x70));                                 \
            else                                                                      \
                (dst) = (dst) + ((d) - mv_udiv((d), mv3_w(B, 0x70)) * mv3_w(B, 0x70)); \
        }                                                                             \
    } while (0)

/* stores a value in the stream's field 0x84 (the sample rate divisor of the audio) */
ORIG(0x06039744) void mv_set_f84(u32 *h, u32 v)
{
    mv3_w(*h, 0x84) = v;
}

/* stores a value in the stream's field 0x78 (a second function in the slot of the one above) */
ORIG(0x06039754) void mv_set_f78(u32 *h, u32 v)
{
    mv3_w(*h, 0x78) = v;
}

/* stores a value in the stream's field 0x0C */
ORIG(0x06039764) void mv_set_f0c(u32 *h, u32 v)
{
    mv3_w(*h, 0xC) = v;
}

/* 1 when the two streams are the same film (same open, same position block, same header sector, same length), else
 * 0 after recording error 0x602 (the open data) or 0x603 (the film header) */
ORIG(0x06039770) s32 mv_streams_match(u32 *a, u32 *b)
{
    u8 *ha = (u8 *)*a;
    u8 *hb = (u8 *)*b;
    u8 *fa = (u8 *)mv3_w(ha, 0x180);
    u8 *fb = (u8 *)mv3_w(hb, 0x180);
    if (mv3_w(ha, 0xB4) != 0 && mv3_w(hb, 0xB4) != 0) {
        if (mv3_w(ha, 0x20) == mv3_w(hb, 0x20) && mv3_w(ha, 0x24) == mv3_w(hb, 0x24)
            && mv3_w(ha, 0x28) == mv3_w(hb, 0x28)
            && (mv3_w(fa, 0x24) & 0xFFFF00) == (mv3_w(fb, 0x24) & 0xFFFF00)
            && mv3_w(ha, 0xC4) == mv3_w(hb, 0xC4)) {
            if (mv3_w(fa, 0x38) == mv3_w(fb, 0x38))
                return 1;
            mv_err(0x603);
        } else {
            mv_err(0x602);
        }
    }
    return 0;
}

/* copies the playing state of stream a to stream b when both are the same film: -1 when b's check (0x06039358)
 * fails, -2 when they are not the same film, else 0 (b's field 0x3C set to 4) */
ORIG(0x0603980C) s32 mv_copy_state(u32 *a, u32 *b)
{
    u8 *ha = (u8 *)*a;
    u8 *hb = (u8 *)*b;
    u8 *ba = ha + 0x38;
    u8 *bb = hb + 0x38;
    if (mv_same_chk(b) != 0)
        return -1;
    if (mv_streams_eq(a, b) == 0)
        return -2;
    mv3_w(hb + 4, 0x28) = mv3_w(ha + 4, 0x28);
    mv3_w(hb + 4, 0x2C) = mv3_w(ha + 4, 0x2C);
    mv3_w(bb, 0x88) = mv3_w(ba, 0x88);
    mv3_w(bb, 0x98) = mv3_w(ba, 0x98);
    mv3_w(bb, 0xA0) = mv3_w(ba, 0xA0);
    mv3_w(bb, 0x9C) = mv3_w(bb, 0x98);
    mv3_w(bb, 0x108) = mv3_w(ba, 0x108);
    mv3_w(bb, 0x10C) = mv3_w(ba, 0x10C);
    mv3_w(bb, 0x110) = mv3_w(ba, 0x108);
    mv3_w(bb, 0x118) = mv3_w(ba, 0x118);
    mv3_w(bb, 0x90) = mv3_w(ba, 0x90);
    mv3_w(bb, 0xA4) = mv3_w(ba, 0xA4);
    mv3_w(bb, 0xA8) = mv3_w(ba, 0xA8);
    mv3_w(bb, 0x120) = mv3_w(ba, 0x120);
    mv3_w(bb, 0x124) = mv3_w(ba, 0x124);
    mv3_w(bb, 4) = 4;
    return 0;
}

/* sets the current stream handle */
ORIG(0x06039918) void mv_cur_set(u32 *h)
{
    mv3_cur = h;
}

/* the current stream handle */
ORIG(0x06039928) u32 *mv_cur_get(void)
{
    return mv3_cur;
}

/* checks the current stream's buffer against its film header: 2 no stream, 1 not enough data yet (or the data
 * does not reach the end of the chunk table), 3 the first chunk is larger than the ring buffer, 0 ready */
ORIG(0x06039938) s32 mv_buf_check(void)
{
    u32 *g = mv3_cur;
    u8 *H;
    u8 *F;
    u32 first, sum, lim, t;
    u8 *e;
    if (g == 0)
        return 2;
    H = (u8 *)*g;
    F = (u8 *)mv3_w(H, 0x180);
    if (mv3_w(H, 0x8C) <= 7)
        return 1;
    first = mv3_w(F, 4);
    mv3_w(H, 0x4C) = first;
    if (first > mv3_w(H, 0xA8))
        return 3;
    if (mv3_w(H, 0x8C) < first)
        return 1;
    if (mv3_w(F, 0x3C) > 1 && mv3_w(F, 0x48) == (u32)-1 && mv3_w(F, 0x58) != (u32)-1)
        sum = mv3_w(F, 0x44) + first + mv3_w(F, 0x54);
    else
        sum = mv3_w(H, 0x4C) + mv3_w(F, 0x44);
    if (mv3_w(H, 0x8C) < sum)
        return 1;
    e = F + (mv3_w(F, 0x3C) - 1) * 16;
    t = mv3_w(F, 4) + mv3_w(e, 0x40) + mv3_w(e, 0x44);
    lim = mv3_w(H, 0xC);
    if (lim > t)
        lim = t;
    if (mv3_w(H, 0x8C) >= lim)
        return 0;
    return 1;
}

/* releases the current stream: closes it when flag is set (0x060390A8), sets its state to 2, clears the handle */
ORIG(0x060399EC) void mv_cur_free(u32 flag)
{
    if (flag != 0)
        mv_close(flag);
    mv_set_state2(mv3_cur);
    mv3_cur = 0;
}

/* the address of slot i when its bit is set in the use mask, else 0 */
ORIG(0x06039A20) u32 mv_slot_addr(u32 i)
{
    if ((mv3_slotmask & mv3_slotbit[i]) == 0)
        return 0;
    return i * 4 + mv3_slots;
}

/* 1 when the slot at address p has its bit set in the use mask, else 0 */
ORIG(0x06039A50) s32 mv_slot_used(u32 p)
{
    u32 off = (p - mv3_slots) & (u32)-4;
    if ((mv3_slotmask & *(u32 *)((u8 *)mv3_slotbit + off)) == 0)
        return 0;
    return 1;
}

/* starts a sub-stream (work area B) at position pos: records the longest wait seen (field 0x140 and the index
 * 0x144), sets its next position (0x11C) and phase, and when the trace is on writes four trace words ("DOn ") */
ORIG(0x06039A84) void mv_sub_start(u8 *B, u32 pos)
{
    u32 d = pos - mv3_w(B, 0x24);
    if (mv3_w(B, 0x140) < d) {
        mv3_w(B, 0x140) = d;
        mv3_w(B, 0x144) = mv3_w(B, 0x10) - 1;
    }
    mv3_w(B, 0x11C) = mv3_w(B, 0x24) + mv3_w(B, 0x28);
    mv3_w(B, 0x18) = mv3_w(B, 0x1C);
    mv3_w(B, 8) = 1;
    mv3_w(B, 0x20) = 0;
    if (mv3_trace_on != 0) {
        mv_log(0x444F6E20);
        mv_log(((mv3_w(B, 0x10) - 1) << 16) | (mv3_tick & 0xFFFF));
        mv_log(pos - mv3_w(B, 0x24));
        mv_log(mv3_w(B, 0x11C));
    }
}

/* stops a sub-stream (the one of handle h): clears its phase; with the trace on writes four trace words ("DOff") */
ORIG(0x06039B1C) void mv_sub_stop(u32 *h)
{
    u8 *B = mv_work(h);
    mv3_w(B, 8) = 0;
    if (mv3_trace_on != 0) {
        mv_log(0x444F6666);
        mv_log(((mv3_w(B, 0x10) - 1) << 16) | (mv3_tick & 0xFFFF));
        mv_log((u32)h);
        mv_log(mv3_w(B, 0x11C));
    }
}

/* feeds the next chunk of the film from the ring buffer to the decoder/output: works out where the next chunk
 * lies in the ring (B+0x9C base, size B+0xA8, wrapping), asks for the free room (0x0603CA68), copies the chunk
 * (0x06038CC8) and sets up the one or two transfers (B+0xD0 index, 12-byte records at B+0xD4) that carry it,
 * then starts them (mode B+0xC0: 1 and 3 hand off to the hardware, else a loop runs each record through
 * 0x0603C218 and the segment hook). -1 when the data is not there or the output is busy (counters at B+0x138 /
 * B+0x13C), else 0. The format byte F[0x25] is 1 or 2 (halfword shift of the chunk length); with another
 * value the original leaves the byte count from the caller's register (here 0). */
ORIG(0x06039B84) s32 mv_feed(u32 *a)
{
    u8 *H = (u8 *)*a;
    u8 *P4 = H + 4;
    u8 *F = (u8 *)mv3_w(H, 0x180);
    u8 *B = H + 0x38;
    u32 L[4];
    u32 v6, size, dst, d, r11, v7, n, mode, fmt, q, r2, r7;
    u8 *e;

    v6 = mv3_w(B, 20) + mv3_w(F + (mv3_w(B, 12) << 4), 0x40);
    size = mv3_w(B, 0x70);
    if (v6 < size) {
        dst = mv3_w(B, 100) + (v6 - mv3_w(B, 0x6C));
    } else {
        dst = mv3_w(B, 100);
        d = v6 - mv3_w(B, 0x6C);
        if ((s32)d < 0)
            dst = dst - ((mv3_w(B, 0x6C) - v6) - mv_udiv(mv3_w(B, 0x6C) - v6, size) * size);
        else
            dst = dst + (d - mv_udiv(d, size) * size);
    }
    r11 = mv3_w(F + (mv3_w(B, 12) << 4), 0x44);
    v7 = v6 + r11;
    if (v7 > mv3_w(B, 84)) {
        mv3_w(B, 0x13C) = mv3_w(B, 0x13C) + 1;
        return -1;
    }
    if (mv3_w(B, 0x7C) != 0) {
        mode = mv3_w(B, 0xC0);
        if ((mode == 1 && mv3_flag_d0 != 0) || (mode == 3 && mv3_flag_d4 != 0)) {
            mv3_w(B, 0x138) = mv3_w(B, 0x138) + 1;
            return -1;
        }
        fmt = mv3_b(F, 0x25);
        n = 0;
        if (fmt == 1)
            n = r11;
        else if (fmt == 2)
            n = (s32)r11 >> 1;
        mv_vacancy(a, &L[0], &L[1], &L[2], &L[3]);
        if (L[3] < n) {
            mv3_w(B, 0x138) = mv3_w(B, 0x138) + 1;
            return -1;
        }
        if (mv3_w(B, 0x80) < L[3])
            mv3_w(B, 0x130) = mv3_w(B, 0x130) + 1;
        mv_ring_copy(a, dst, r11);
        if (n <= L[2]) {
            if (mv3_b(F, 0x25) == 1) {
                mv3_w(B, 0xD0) = 0;
                mv3_w(B, 0xD4) = L[0];
                mv3_w(B, 0xD8) = dst;
            } else {
                mv3_w(B, 0xD0) = 1;
                mv3_w(B, 0xE0) = L[1];
                mv3_w(B, 0xE4) = dst;
                mv3_w(B, 0xE8) = (s32)n >> 2;
                mv3_w(B, 0xD4) = L[0];
                dst = dst + n;
                mv3_w(B, 0xD8) = dst;
            }
            mv3_w(B, 0xDC) = (s32)n >> 2;
        } else {
            r2 = L[2] >> 2;
            if (mv3_b(F, 0x25) == 1) {
                mv3_w(B, 0xD0) = 1;
                mv3_w(B, 0xE0) = L[0];
                mv3_w(B, 0xE4) = dst;
                mv3_w(B, 0xE8) = r2;
            } else {
                mv3_w(B, 0xD0) = 3;
                mv3_w(B, 0xF8) = L[1];
                mv3_w(B, 0xFC) = dst;
                mv3_w(B, 0x100) = r2;
                mv3_w(B, 0xEC) = L[0];
                mv3_w(B, 0xF0) = dst + n;
                mv3_w(B, 0xF4) = r2;
            }
            r7 = n - L[2];
            dst = dst + L[2];
            L[0] = mv3_w(P4, 32);
            L[1] = (mv3_w(B, 0x80) & ~1u) + L[0];
            if (mv3_b(F, 0x25) == 1) {
                mv3_w(B, 0xD4) = L[0];
                mv3_w(B, 0xD8) = dst;
            } else {
                mv3_w(B, 0xE0) = L[1];
                mv3_w(B, 0xE4) = dst;
                mv3_w(B, 0xE8) = (s32)r7 >> 2;
                mv3_w(B, 0xD4) = L[0];
                dst = dst + n;
                mv3_w(B, 0xD8) = dst;
            }
            mv3_w(B, 0xDC) = (s32)r7 >> 2;
        }
        mode = mv3_w(B, 0xC0);
        if (mode == 1) {
            mv3_w(B, 0xC8) = n;
            mv3_w(B, 0xCC) = r11;
            mv3_w(B, 0xC4) = mode;
            mv3_flag_d0 = mode;
            e = B + mv3_w(B, 0xD0) * 12;
            mv_dma_a(mv3_w(e, 0xD4), mv3_w(e, 0xD8), mv3_w(e, 0xDC));
            return 0;
        }
        if (mode == 3) {
            mv3_w(B, 0xC8) = n;
            mv3_w(B, 0xCC) = r11;
            mv3_w(B, 0xC4) = 1;
            mv3_flag_d4 = 1;
            if (mv3_flag_dc == 0) {
                mv3_flag_dc = 1;
                mv_dma_init();
            }
            e = B + mv3_w(B, 0xD0) * 12;
            mv_dma_b(mv3_w(e, 0xD4), mv3_w(e, 0xD8), mv3_w(e, 0xDC));
            return 0;
        }
        for (;;) {
            e = B + mv3_w(B, 0xD0) * 12;
            mv_dma_c(mv3_w(e, 0xD4), mv3_w(e, 0xD8), mv3_w(e, 0xDC));
            mv_chain_next(B, P4, F);
            if (mv3_w(B, 0xD0) == 0)
                break;
            mv3_w(B, 0xD0) = mv3_w(B, 0xD0) - 1;
        }
        mv_dma_wait(a, n);
    }
    mv_ring_done(a, r11);
    return 0;
}

/* once, when the stream has data and the guard (B+0x94) is clear: clears the two halfword output buffers
 * (0x0603C1E0) for the sample count the first block needs (F[0x26] = 8: the byte count B+0x8C over the rate;
 * else twice that, rounded down to a multiple of 4), splitting the clear around the ring's wrap */
ORIG(0x06039F34) void mv_fill_silence(u32 *a)
{
    u8 *H = (u8 *)*a;
    u8 *P4 = H + 4;
    u8 *F = (u8 *)mv3_w(H, 0x180);
    u8 *B = H + 0x38;
    u32 L[4];
    u32 n, r6, r6b;
    if (mv3_w(B, 0x7C) == 0)
        return;
    if (mv3_w(B, 0x94) != 0)
        return;
    if (mv3_b(F, 0x26) == 8) {
        n = mv_udiv(mv3_w(B, 0x8C), mv3_w(B, 76));
    } else {
        n = mv_udiv(mv3_w(B, 0x8C), mv3_w(B, 76));
        n = n + n;
    }
    n = n & (u32)-4;
    mv_vacancy(a, &L[0], &L[1], &L[2], &L[3]);
    if (L[3] < n)
        return;
    mv3_w(B, 0x94) = 1;
    if (n > L[2]) {
        r6 = L[2] >> 1;
        if (mv3_b(F, 0x25) == 1) {
            mv_clear(L[0], 0, r6);
        } else {
            mv_clear(L[1], 0, r6);
            mv_clear(L[0], 0, L[2] >> 1);
        }
        r6b = n - L[2];
        L[0] = mv3_w(P4, 32);
        L[1] = mv3_w(P4, 32) + (mv3_w(B, 0x80) & ~1u);
        if (mv3_b(F, 0x25) == 1) {
            mv_clear(L[0], 0, (s32)r6b >> 1);
        } else {
            mv_clear(L[1], 0, (s32)r6b >> 1);
            mv_clear(L[0], 0, (s32)r6b >> 1);
        }
    } else {
        if (mv3_b(F, 0x25) == 1) {
            mv_clear(L[0], 0, (s32)n >> 1);
        } else {
            mv_clear(L[1], 0, (s32)n >> 1);
            mv_clear(L[0], 0, (s32)n >> 1);
        }
    }
}

/* 1 when the next chunk of the film (index B+0x0C + 1) is complete in the buffer, else 0; the flag word of
 * that chunk (+0x48) being -1 or having its top bit set gives 0, and the case "next chunk reaches past the
 * buffered bytes" returns that flag word itself (the original leaves it in r0) */
ORIG(0x0603A088) u32 mv_next_ok(u32 *a)
{
    u8 *H = (u8 *)*a;
    u8 *F = (u8 *)mv3_w(H, 0x180);
    u8 *B = H + 0x38;
    u32 i, t;
    u8 *e;
    s32 y;
    if (mv3_w(H, 0x78) != 0)
        return 0;
    i = mv3_w(B, 12) + 1;
    if (i >= mv3_w(F, 0x3C))
        return 0;
    e = F + (i << 4);
    t = mv3_w(B, 20) + mv3_w(e, 0x40);
    y = mv3_s(e, 0x48);
    if (y == -1)
        return 0;
    if (y < 0)
        return 0;
    t = t + mv3_w(e, 0x44);
    if (t > mv3_w(B, 84))
        return y;
    return 1;
}

/* starts the next film chunk (index B+0x0C): works out its place in the ring buffer, optionally steps over a
 * finished chunk (trace "LosF"), and hands the chunk's data to the decoder (0x0603BE70 for raw audio films,
 * else a copy and 0x0603BA78), noting the chunk's flags in B+0x1C..0x28 and the busy state B+0x20. Returns -1 when
 * it cannot start (a hold flag, the data not all there, the output not ready; counters at B+0x138 / 0x13C), else 0. */
ORIG(0x0603A0F4) s32 mv_chunk_start(u32 *a)
{
    u8 *H = (u8 *)*a;
    u8 *P4 = H + 4;
    u8 *F = (u8 *)mv3_w(H, 0x180);
    u8 *B = H + 0x38;
    s32 L[2];
    u32 v6, d, dst, len, e4c, flags, ok, t, res;
    s32 lim;
    u8 *e;

    if (mv3_w(H, 0xF0) != 0)
        return -1;
    if (mv3_w(B, 8) == 1) {
        mv3_w(B, 0x138) = mv3_w(B, 0x138) + 1;
        return -1;
    }
    if (mv3_w(B, 32) != 0) {
        if (mv3_w(B, 4) != 4)
            return -1;
        mv3_w(B, 0x138) = mv3_w(B, 0x138) + 1;
        return -1;
    }
    v6 = mv3_w(B, 20) + mv3_w(F + (mv3_w(B, 12) << 4), 0x40);
    MV3_RING(dst, B, v6, d);
    e = F + (mv3_w(B, 12) << 4);
    len = mv3_w(e, 0x44);
    e4c = mv3_w(e, 0x4C);
    flags = mv3_w(e, 0x48);
    ok = (flags >> 31) ^ 1;
    flags = flags & 0x7FFFFFFF;
    if (v6 + len > mv3_w(B, 84)) {
        if (mv3_w(B, 4) != 4)
            return -1;
        mv3_w(B, 0x13C) = mv3_w(B, 0x13C) + 1;
        return -1;
    }
    mv_fn0603A958(a, &L[0], &L[1]);
    if (mv3_w(B, 60) != 0) {
        if ((s32)flags > L[0]) {
            mv3_w(B, 0x138) = mv3_w(B, 0x138) + 1;
            return -1;
        }
        if (flags == 0) {
            e = F + ((mv3_w(F, 60) - 1) << 4);
            t = mv3_w(F, 4) + mv3_w(e, 0x40) + mv3_w(e, 0x44);
            lim = mv3_w(P4, 8);
            if ((u32)lim > t)
                lim = t;
            if (mv3_w(B, 84) < (u32)lim)
                return -1;
        }
    }
    if ((s32)(e4c + flags) < L[0] && mv3_c_next(a) != 0) {
        mv_fn06038D8C(a, len);
        mv3_w(B, 0x12C) = mv3_w(B, 0x12C) + 1;
        mv3_w(B, 16) = mv3_w(B, 16) + 1;
        mv3_w(B, 12) = mv3_w(B, 12) + 1;
        v6 = mv3_w(B, 20) + mv3_w(F + (mv3_w(B, 12) << 4), 0x40);
        MV3_RING(dst, B, v6, d);
        e = F + (mv3_w(B, 12) << 4);
        len = mv3_w(e, 0x44);
        e4c = mv3_w(e, 0x4C);
        flags = mv3_w(e, 0x48);
        ok = (flags >> 31) ^ 1;
        flags = flags & 0x7FFFFFFF;
        if (mv3_trace_on != 0) {
            mv_log(0x4C6F7346);
            mv_log(((mv3_w(B, 16) - 1) << 16) | (mv3_tick & 0xFFFF));
            mv_log(mv3_w(B, 0x12C));
            mv_log(mv3_w(B, 12) - 1);
        }
    }
    if (mv3_w(F, 0x18) == 0x72617720) {
        res = mv_fn0603BE70(dst, mv3_w(P4, 12), mv3_w(P4, 16), mv3_b(F, 0x24), mv3_w(B, 52), mv3_w(F, 0x1C),
                            mv3_w(F, 0x20), mv3_w(B, 100), mv3_w(B, 104));
    } else {
        mv_ring_copy(a, dst, len);
        res = mv_fn0603BA78(dst, mv3_w(P4, 12), mv3_w(P4, 16), mv3_b(F, 0x24), mv3_w(B, 52), (u32)H + 0x1CC, 0,
                            mv3_w(F, 0x2C), mv3_w(B, 68));
    }
    if (res != 0)
        mv_err(res);
    mv3_w(B, 32) = 1;
    mv3_w(B, 28) = ok;
    mv3_w(B, 36) = flags;
    mv3_w(B, 40) = e4c;
    mv_fn06038EF4(a);
    mv_fn06038D8C(a, len);
    mv3_w(B, 16) = mv3_w(B, 16) + 1;
    return 0;
}

/* the per-frame step of a stream: trace "Task", counts the step (B+0x134), then by state B+4 (2..4 only): counts
 * down the hold (B+0x38), hands the stream over to the waiting one (mv_copy_state with the current handle), starts
 * and feeds chunks, and at the end of the film moves to state 5 and releases the handle. The return value is
 * mostly a leftover of the original (the state, a small number, a callee's result); kept the same. */
ORIG(0x0603A438) s32 mv_step(u32 *a)
{
    u8 *H = (u8 *)*a;
    u8 *F = (u8 *)mv3_w(H, 0x180);
    u8 *B = H + 0x38;
    s32 L[2];
    s32 rv, st, r8, r, off, lim;
    u32 r2, *c;
    u8 *e, *Hc;

    if (mv3_trace_on != 0) {
        mv_log(0x5461736B);
        mv_log((mv3_w(B, 4) << 16) | (mv3_tick & 0xFFFF));
        mv_log((u32)a);
        mv_log(mv3_w(B, 0x134));
    }
    mv3_w(B, 0x134) = mv3_w(B, 0x134) + 1;
    mv_fn06038EF4(a);
    st = mv3_s(B, 4);
    if ((u32)(st - 2) > 2)
        return st;
    rv = st;
    if (st == 2) {
        r = mv_same_chk(a);
        rv = 0;
        if (r != 0)
            return r;
    }
    r2 = mv3_w(B, 56);
    if (r2 != 0 && mv3_w(B, 24) != 0) {
        r8 = mv3_w(B, 8);
        if (r8 == 0) {
            if (r2 > 1) {
                mv3_w(B, 56) = r2 - 1;
                return rv;
            }
            r = mv_fn060390E4(a);
            mv3_w(B, 56) = r8;
            return r;
        }
    }
    r2 = mv3_w(B, 12);
    if (r2 > mv3_w(B, 72)) {
        mv_fn06039064(a);
        c = mv3_cur;
        if (c == 0) {
            mv3_c_fill(a);
        } else {
            r8 = mv3_c_copy(a, c);
            if ((u32)(r8 + 2) <= 1)
                mv3_c_fill(a);
            if (r8 != -1) {
                c = mv3_cur;
                Hc = (u8 *)*c;
                mv3_w(B, 0xB4) = (u32)c;
                mv3_w(Hc, 0xF0) = 1;
                mv3_cur = 0;
                mv3_w(Hc + 0x38, 56) = mv3_w(B, 56);
                mv3_w(B, 56) = 0;
            }
            if (r8 == 0) {
                mv3_w(B, 0xAC) = 1;
                mv3_w(B, 0x94) = 1;
            }
        }
        r2 = mv3_w(B, 12);
    }
    if (r2 >= mv3_w(F, 60)) {
        /* every chunk is started: wait for the output to catch up, then finish */
        if (mv3_w(B, 32) != 0) {
            mv_fn0603A958(a, &L[0], &L[1]);
            if (mv3_w(B, 36) > (u32)L[0]) {
                mv3_w(B, 0x138) = mv3_w(B, 0x138) + 1;
                return 0x138;
            }
            mv3_c_substart(B, L[0]);
            return 0;
        }
        mv_fn06039064(a);
        if (mv3_cur == 0) {
            if (mv3_w(B, 44) != 0) {
                mv_fn0603B09C(a, &L[0], &L[1]);
                r8 = L[1];
                off = 0x98;
            } else {
                mv_fn0603A958(a, &L[0], &L[1]);
                r8 = L[0];
                off = 0x11C;
            }
            if (r8 < mv3_s(B, off))
                return off;
        }
        c = mv3_cur;
        if (c == 0) {
            if (mv3_w(B, 0xAC) == 0)
                mv_fn0603C910(a);
            rv = 0xB4;
            if (mv3_w(B, 0xB4) != 0) {
                mv3_w(*(u32 *)mv3_w(B, 0xB4), 0xF0) = 0;
                rv = 0xF0;
            }
        } else {
            rv = mv3_c_copy(a, c);
            if (rv != 0)
                rv = mv_fn0603C910(a);
            mv3_cur = 0;
        }
        mv3_w(B, 4) = 5;
        return rv;
    }
    e = F + (r2 << 4);
    if (mv3_s(e, 0x48) == -1) {
        if (mv3_c_feed(a) == 0)
            mv3_w(B, 12) = mv3_w(B, 12) + 1;
    }
    r2 = mv3_w(B, 12);
    if (r2 < mv3_w(F, 60) && mv3_s(F + (r2 << 4), 0x48) != -1) {
        if (mv3_c_chunk(a) == 0)
            mv3_w(B, 12) = mv3_w(B, 12) + 1;
    }
    if (mv3_w(B, 32) != 0) {
        mv_fn0603A958(a, &L[0], &L[1]);
        if (mv3_w(B, 36) > (u32)L[0]) {
            if (mv3_w(B, 4) == 4)
                mv3_w(B, 0x138) = mv3_w(B, 0x138) + 1;
        } else if (mv3_s(B, 4) > 3) {
            mv3_c_substart(B, L[0]);
        }
    }
    st = mv3_s(B, 4);
    if (st != 3)
        return st;
    rv = 3;
    lim = 1;
    if (mv3_w(F, 60) > 1) {
        rv = mv3_s(F, 0x48);
        if (rv == -1) {
            rv = mv3_s(F, 0x58);
            if (rv != -1)
                lim = 2;
        }
    }
    if (mv3_w(B, 12) >= (u32)lim) {
        mv_fn06039064(a);
        return mv_fn060395A4(a);
    }
    return rv;
}

/* sets the free-running timer's clock select (bits 1:0 of its control byte) to 2 and clears the time counters */
ORIG(0x0603A740) void mv_clock_init(void)
{
    MEM8(0xFFFFFE16) = (MEM8(0xFFFFFE16) & 0xFC) | 2;
    *(u32 *)0x0603D3E0 = 0;
    *(u16 *)0x0603D3E4 = 0;
}

/* the time now, extended to a longer count than the timer's 16 bits: with interrupts off, reads the timer, adds
 * 0x100 to the high count (0x0603D3E0) when it has wrapped since the last read (0x0603D3E4), returns the
 * high count plus the timer's high byte; the interrupt level restored */
ORIG(0x0603A768) u32 mv_clock_read(void)
{
    u32 lvl, now, r;
    lvl = (mv3_sr_get() & 0xF0) >> 4;
    mv3_sr_set(mv3_sr_get() | 0xF0);
    now = ((u32)(u8)MEM8(0xFFFFFE12) << 8) | (u8)MEM8(0xFFFFFE13);
    if (now < *(u16 *)0x0603D3E4)
        *(u32 *)0x0603D3E0 = *(u32 *)0x0603D3E0 + 0x100;
    *(u16 *)0x0603D3E4 = now;
    r = *(u32 *)0x0603D3E0 + (now >> 8);
    mv3_sr_set((mv3_sr_get() & 0xFFFFFF0F) | (lvl << 4));
    return r;
}

/* stores the time now (mv_clock_read) in the stream's B+0xA4, with interrupts off */
ORIG(0x0603A7D8) void mv_clock_mark(u32 *h)
{
    u8 *B = (u8 *)*h + 0x38;
    u32 lvl, t;
    lvl = (mv3_sr_get() & 0xF0) >> 4;
    mv3_sr_set(mv3_sr_get() | 0xF0);
    t = mv_clock();
    mv3_w(B, 0xA4) = t;
    mv3_sr_set((mv3_sr_get() & 0xFFFFFF0F) | (lvl << 4));
}

/* the time since the stream's mark (B+0xA4), with interrupts off */
ORIG(0x0603A82C) s32 mv_clock_since_mark(u32 *h)
{
    u8 *B = (u8 *)*h + 0x38;
    u32 lvl;
    s32 t;
    lvl = (mv3_sr_get() & 0xF0) >> 4;
    mv3_sr_set(mv3_sr_get() | 0xF0);
    t = mv_clock() - mv3_w(B, 0xA4);
    mv3_sr_set((mv3_sr_get() & 0xFFFFFF0F) | (lvl << 4));
    return t;
}

/* the play position estimate in the stream's units: -1 for states -1 and 0; by state (2..5) the time since the
 * mark, else 0; scaled as (B+0x90 << 12) plus the product of that time and the (0x0603C588) pair divided by the
 * rate B+0xA8, assembled in pieces by the signed divide helper; rounded down to a multiple of 4 */
ORIG(0x0603A884) s32 mv_pos_scaled(u32 *a)
{
    u8 *B = (u8 *)*a + 0x38;
    s32 L[2];
    s32 t, x, d, q1, q2, q3, rem, rem2, sum;
    switch (mv3_s(B, 4)) {
    case -1:
    case 0:
        return -1;
    case 2:
    case 3:
    case 4:
    case 5:
        t = mv_clock_since(a);
        break;
    default:
        t = 0;
        break;
    }
    mv_fn0603C588(a, &L[0], &L[1]);
    x = L[0];
    d = mv3_s(B, 0xA8);
    q1 = mv_sdiv(t, d);
    q2 = mv_sdiv(x, d);
    rem = t - q1 * d;
    rem2 = x - q2 * d;
    q3 = mv_sdiv(rem * rem2, d);
    sum = (mv3_s(B, 0x90) << 12) + q1 * x + rem * q2 + q3;
    return sum & -4;
}

/* ---- conversion helpers for mv_pos_time (macros: no helpers outside the slots) ----
 * The original divides by constants that depend on the video mode read from the VDP2 status register (bit 0, bits
 * 7:6): 3200, 3195, 3836 or 3829, with multiply-by-reciprocal arithmetic; the same arithmetic is written out here.
 * MV3_TVS is read once per stage, as the original does (six stages). */
KEEP(0x0603A954)
#define MV3_TVS       ((s32)*(volatile s16 *)0x25F80004)
#define MV3_MAGIC     (*(u32 *)0x0603A954)   /* a reciprocal stored in the code, after mv_pos_scaled */
#define MV3_UH(x, m)  ((u32)(((unsigned long long)(u32)(x) * (unsigned long long)(u32)(m)) >> 32))
#define MV3_SH(x, m)  ((s32)(((long long)(s32)(x) * (long long)(s32)(m)) >> 32))
/* the divisor for the video mode t */
#define MV3_K(t)      (!((t) & 1) ? (((t) & 0xC0) ? 0xEFC : 0xEF5) : (((t) & 0xC0) ? 0xC80 : 0xC7B))
/* unsigned quotient of x by MV3_K(t) */
#define MV3_QU(x, t)                                                          \
    ({                                                                        \
        u32 _x = (x), _m, _q;                                                 \
        s32 _t = (t);                                                         \
        if (!(_t & 1)) {                                                      \
            if (_t & 0xC0)                                                    \
                _q = MV3_UH(_x, 0x44567D77) >> 10;                            \
            else                                                              \
                _q = MV3_UH(_x, MV3_MAGIC) >> 11;                             \
        } else if (_t & 0xC0) {                                               \
            _q = MV3_UH(_x, 0x51EB851F) >> 10;                                \
        } else {                                                              \
            _m = MV3_UH(_x, 0x48315B6D);                                      \
            _q = (_m + ((_x - _m) >> 1)) >> 11;                               \
        }                                                                     \
        _q;                                                                   \
    })
/* signed quotient of x by MV3_K(t), rounded toward zero */
#define MV3_QS(x, t)                                                          \
    ({                                                                        \
        s32 _x = (x), _t = (t), _q;                                           \
        if (!(_t & 1)) {                                                      \
            if (_t & 0xC0)                                                    \
                _q = MV3_SH(_x, 0x44567D77) >> 10;                            \
            else                                                              \
                _q = (MV3_SH(_x, (s32)0x88ECF207) + _x) >> 11;                \
        } else if (_t & 0xC0) {                                               \
            _q = MV3_SH(_x, 0x51EB851F) >> 10;                                \
        } else {                                                              \
            _q = (MV3_SH(_x, (s32)0xA418ADB7) + _x) >> 11;                    \
        }                                                                     \
        _q + (_x < 0);                                                        \
    })

/* the stream's position and elapsed amount for its state B+4: out1 gets the position (a product of the film's
 * unit F+0x38 and the elapsed amount divided by a rate), out2 the elapsed amount; -1 for states -1/0, 0 for 2/3,
 * states 1, 4 and 5 compute them: in the video-mode form (B+0x30 set) as (F+0x38 * 32) * (2 * elapsed) / mode
 * divisor, else as F+0x38 * elapsed / B+0x8C; both exactly, in pieces (quotients and remainders). Elapsed is
 * B+0xA0 - B+0x9C (state 1), that plus mv_pos_scaled (4/5), or the B+0x108/0x114 and 0x110 differences in the
 * video-mode form. States past 5 return 0x180 and write nothing. The return value is what the original leaves in
 * r0: the jump target for states -1..3, the last remainder term or the video-mode bits otherwise. */
ORIG(0x0603A958) u32 mv_pos_time(u32 *a, s32 *out1, s32 *out2)
{
    u8 *H = (u8 *)*a;
    u8 *F = (u8 *)mv3_w(H, 0x180);
    u8 *B = H + 0x38;
    s32 st = mv3_s(B, 4);
    s32 xa, t, q1, q2, q3, rem1, rem2;
    u32 X, d, rv;
    s32 Y, ru, rs, qs, tv;
    u32 P1, qu, A, C;

    if ((u32)(st + 1) > 6)
        return 0x180;
    if (st == -1 || st == 0) {
        *out2 = -1;
        *out1 = -1;
        return 0x0603A9A2;
    }
    if (st == 2 || st == 3) {
        *out2 = 0;
        *out1 = 0;
        return 0x0603A9A6;
    }
    if (mv3_w(B, 48) == 0) {
        if (st == 1) {
            xa = mv3_w(B, 0xA0) - mv3_w(B, 0x9C);
        } else {
            t = mv_pos_scaled_c(a);
            xa = mv3_w(B, 0xA0) + t - mv3_w(B, 0x9C);
        }
        *out2 = xa;
        d = mv3_w(B, 0x8C);
        X = mv3_w(F, 0x38);
        q1 = mv_udiv(xa, d);
        q2 = mv_udiv(X, d);
        rem1 = xa - q1 * d;
        rem2 = X - q2 * d;
        q3 = mv_udiv(rem1 * rem2, d);
        rv = rem1 * q2 + q3;
        *out1 = q1 * X + rv;
        return rv;
    }
    if (st == 1)
        xa = mv3_w(B, 0x114) - mv3_w(B, 0x110);
    else
        xa = mv3_w(B, 0x108) - mv3_w(B, 0x110);
    *out2 = xa;
    Y = xa + xa;
    X = mv3_w(F, 0x38) << 5;
    tv = MV3_TVS;
    ru = X - MV3_QU(X, tv) * MV3_K(tv);
    tv = MV3_TVS;
    rs = Y - MV3_QS(Y, tv) * MV3_K(tv);
    P1 = ru * rs;
    X = mv3_w(F, 0x38) << 5;
    tv = MV3_TVS;
    qu = MV3_QU(X, tv);
    Y = *out2 + *out2;
    tv = MV3_TVS;
    rs = Y - MV3_QS(Y, tv) * MV3_K(tv);
    A = qu * rs;
    Y = *out2 + *out2;
    X = mv3_w(F, 0x38) << 5;
    tv = MV3_TVS;
    qs = MV3_QS(Y, tv);
    C = qs * X;
    tv = MV3_TVS;
    qu = MV3_QU(P1, tv);
    *out1 = qu + A + C;
    return tv & 0xC0;
}

/* the same position pair as mv_pos_time for the simpler (rate only) form: out1 the position (F+0x38 times the
 * elapsed amount divided by B+0x8C, exactly, in pieces), out2 the elapsed amount, for state 1 (elapsed = B+0xA0) or
 * states 2..5 (B+0xA0 plus mv_pos_scaled) when the video-mode flag B+0x30 is clear; else, and for states -1/0, both
 * outputs -1. States past 5 write nothing and return 0x180. The return value mirrors the original's leftover r0:
 * the jump target, the work area B (state 1 with the flag set), or the remainder term of the sum. */
ORIG(0x0603B09C) u32 mv_pos_time_rate(u32 *a, s32 *out1, s32 *out2)
{
    u8 *H = (u8 *)*a;
    u8 *F = (u8 *)mv3_w(H, 0x180);
    u8 *B = H + 0x38;
    s32 st = mv3_s(B, 4);
    u32 xa, d, X, q1, q2, q3, rem1, rem2, rv;

    if ((u32)(st + 1) > 6)
        return 0x180;
    if (st == -1 || st == 0) {
        *out2 = -1;
        *out1 = -1;
        return 0x0603B0F8;
    }
    if (st == 1) {
        if (mv3_w(B, 48) != 0) {
            *out2 = -1;
            *out1 = -1;
            return (u32)B;
        }
        xa = mv3_w(B, 0xA0);
    } else {
        if (mv3_w(B, 48) != 0) {
            *out2 = -1;
            *out1 = -1;
            return 0x0603B0F2;
        }
        xa = mv3_w(B, 0xA0) + mv_pos_scaled_c(a);
    }
    *out2 = xa;
    d = mv3_w(B, 0x8C);
    X = mv3_w(F, 0x38);
    q1 = mv_udiv(xa, d);
    q2 = mv_udiv(X, d);
    rem1 = xa - q1 * d;
    rem2 = X - q2 * d;
    q3 = mv_udiv(rem1 * rem2, d);
    rv = rem1 * q2 + q3;
    *out1 = q1 * X + rv;
    return rv;
}

/* a byte count n of the stream's samples in the film's sample units: n for format F[0x25] = 1, n / 2 for 2 (else
 * the original uses a stale register), halved again unless F[0x26] is 8 */
ORIG(0x0603B174) s32 mv_samples(u32 *a, s32 n)
{
    u8 *F = (u8 *)mv3_w(*a, 0x180);
    s32 r = n;
    u32 fmt = mv3_b(F, 0x25);
    if (fmt == 2)
        r = n >> 1;
    if (mv3_b(F, 0x26) != 8)
        r = r >> 1;
    return r;
}

/* walks the film's chunk table up to the stream offset `limit`: sums the sizes (+0x44) of the chunks flagged -1
 * and the lengths (+0x4C) of the others; then, when the stream has its header (B+0x7C), the first sum converted to
 * samples (mv_samples). 0 for states -1, 0 and 2; with a rate form (B+0x30 set) the second sum; else the smaller
 * of the two */
ORIG(0x0603B1B4) s32 mv_avail_samples(u32 *a, u32 limit)
{
    u8 *H = (u8 *)*a;
    u8 *F = (u8 *)mv3_w(H, 0x180);
    u8 *B = H + 0x38;
    s32 st = mv3_s(B, 4);
    s32 sumA = 0, sumB = 0, r13 = 0;
    u32 i, count, lim;
    u8 *c;

    if (st >= -1 && (st <= 0 || st == 2))
        return 0;
    lim = limit - mv3_w(B, 20);
    count = mv3_w(F, 60);
    for (i = 1; i < count; i++) {
        c = F + 16 * i;
        if (lim < mv3_w(c, 0x40))
            break;
        c = F + 16 * (i - 1);
        if (mv3_s(c, 0x48) == -1)
            sumA += mv3_w(c, 0x44);
        else
            sumB += mv3_w(c, 0x4C);
    }
    if (mv3_w(B, 124) != 0)
        r13 = mv3c_samples(a, sumA);
    if (mv3_w(B, 44) != 0)
        return r13;
    if (mv3_w(B, 48) != 0)
        return sumB;
    if (r13 > sumB)
        return sumB;
    return r13;
}

/* ---- the debug trace buffer (0x060B96D0: +0x10 on/off, +0x14 start, +0x18 end, +0x1C write pointer, +0x20 wrap count) ---- */

/* trace on/off */
ORIG(0x0603B270) void mv_trace_set(u32 on)
{
    mv3_trace_on = on;
}

/* sets the trace buffer's start and end, the write pointer to start + 16 and the wrap count to 0; with the trace on,
 * clears the buffer */
KEEP(0x0603B2B4)
ORIG(0x0603B280) void mv_trace_buf(u32 *start, u32 *end)
{
    u32 *p;
    mv3_t(5) = (u32)start;
    mv3_t(7) = (u32)start + 16;
    mv3_t(8) = 0;
    mv3_t(6) = (u32)end;
    if (mv3_trace_on == 0)
        return;
    p = start;
    if (p >= end)
        return;
    do {
        *p = 0;
        p++;
    } while (p < end);
}

/* the trace set-up: copies the 16-byte tag string "cpk_sys_start" (stored in the code after mv_trace_buf) to the
 * trace header, switches the trace off, and gives it the buffer 0x04000000-0x047FFFF0 */
KEEP(0x0603B308)
ORIG(0x0603B2C4) void mv_trace_start(void)
{
    mv3c_memcpy(0x060B96D0, 0x0603B2B4, 16);
    mv3c_tset(0);
    mv3c_tbuf(0x04000000, 0x047FFFF0);
}

/* when the write pointer has reached the end: back to start + 16, counts the wrap, writes the tag string
 * "cnt_return_s" (stored in the code after mv_trace_start) and the wrap count */
ORIG(0x0603B318) void mv_trace_wrap(void)
{
    if (mv3_t(7) >= mv3_t(6)) {
        mv3_t(7) = mv3_t(5) + 16;
        mv3_t(8) = mv3_t(8) + 1;
        mv3c_puts(0x0603B308);
        mv_log(mv3_t(8));
    }
}

/* trace: writes the string s (without its end) at the write pointer, with the pointer's old value stored at the
 * buffer start, rounds the pointer up to a word and checks for the wrap */
ORIG(0x0603B360) void mv_trace_puts(const s8 *s)
{
    u8 *p;
    s8 c;
    if (mv3_trace_on == 0)
        return;
    *(u32 *)mv3_t(5) = mv3_t(7);
    c = *s;
    p = (u8 *)mv3_t(7);
    while (c != 0) {
        s++;
        *p = c;
        c = *s;
        p++;
    }
    mv3_t(7) = ((u32)p + 3) & ~3u;
    mv3c_wrap();
}

/* trace: writes one word at the write pointer (and the old pointer value at the buffer start), moves on 4 bytes
 * and checks for the wrap */
ORIG(0x0603B3A8) void mv_trace_word(u32 v)
{
    u32 *p;
    if (mv3_trace_on == 0)
        return;
    *(u32 *)mv3_t(5) = mv3_t(7);
    p = (u32 *)mv3_t(7);
    mv3_t(7) = (u32)p + 4;
    *p = v;
    mv3c_wrap();
}

/* sets up the colour-reduction tables: three byte tables of 32 (0x060BA260: 0; 0x060BA280: the index; 0x060BA2A0:
 * 31), three halfword tables of 32 (0x060B9A20: 0; 0x060B9A60: 8 * index; 0x060B9AA0: 0xFF), and over 256 entries
 * three halfword tables (0x060B9AE0: 0; 0x060B9CE0: the index; 0x060B9EE0: 0xFF) and three byte tables
 * (0x060B9700: 0; 0x060B9800: index / 8; 0x060B9900: 31) */
ORIG(0x0603B3DC) void mv_tables_init(void)
{
    u32 i;
    for (i = 0; i <= 31; i++) {
        *(u8 *)(0x060BA260 + i) = 0;
        *(u8 *)(0x060BA280 + i) = i;
        *(u8 *)(0x060BA2A0 + i) = 31;
        *(u16 *)(0x060B9A20 + 2 * i) = 0;
        *(u16 *)(0x060B9A60 + 2 * i) = 8 * i;
        *(u16 *)(0x060B9AA0 + 2 * i) = 0xFF;
    }
    for (i = 0; i <= 255; i++) {
        *(u16 *)(0x060B9AE0 + 2 * i) = 0;
        *(u16 *)(0x060B9CE0 + 2 * i) = i;
        *(u16 *)(0x060B9EE0 + 2 * i) = 0xFF;
        *(u8 *)(0x060B9700 + i) = 0;
        *(u8 *)(0x060B9800 + i) = i >> 3;
        *(u8 *)(0x060B9900 + i) = 31;
    }
}

/* in a table of 32-bit colour words (start .. *pend), clears the top bit of every word whose three bytes
 * (16-23, 8-15, 0-7) are within a summed distance of `limit` of those of the colour; returns the colour's low byte */
ORIG(0x0603B494) u32 mv_colour_mark(u32 colour, s32 limit, u32 *p, u32 **pend)
{
    s32 c2 = (colour >> 16) & 0xFF;
    s32 c1 = (colour >> 8) & 0xFF;
    s32 c0 = colour & 0xFF;
    u32 *end = *pend;
    u32 w;
    s32 d, e;
    if (p >= end)
        return c0;
    do {
        w = *p;
        e = (w >> 16) & 0xFF;
        d = c2 - e;
        if (d < 0)
            d = -d;
        e = (s32)w >> 8;
        e = e & 0xFF;
        e = c1 - e;
        if (e < 0)
            e = -e;
        d = d + e;
        e = c0 - (w & 0xFF);
        if (e < 0)
            e = -e;
        d = d + e;
        if (d <= limit)
            *p = w & 0x7FFFFFFF;
        p++;
    } while (p < end);
    return c0;
}

/* the same for a table of 16-bit colours (5 bits a component, the colour given as 8-bit components shifted into
 * place): clears every entry within the summed distance `limit` of the colour */
ORIG(0x0603B52C) void mv_colour_clear(u32 colour, s32 limit, u16 *p, u16 **pend)
{
    s32 c2 = (colour >> 19) & 31;
    s32 c1 = (colour >> 11) & 31;
    s32 c0 = (colour >> 3) & 31;
    u16 *end = *pend;
    s32 w, d, e;
    if (p >= end)
        return;
    do {
        w = *(s16 *)p;
        d = c2 - ((w >> 10) & 31);
        if (d < 0)
            d = -d;
        e = c1 - ((w >> 5) & 31);
        if (e < 0)
            e = -e;
        d = d + e;
        e = c0 - (w & 31);
        if (e < 0)
            e = -e;
        d = d + e;
        if (d <= limit)
            *p = 0;
        p++;
    } while (p < end);
}

/* clears the three 0x80-byte records at 0x060BA0E0 (fields 0, 0x14, 0x28, 0x40, 0x58) and two words (at +0 and
 * +16) of 0x060B9A00 */
ORIG(0x0603B5E8) void mv_slots_init(void)
{
    u32 i;
    for (i = 0; i <= 2; i++) {
        u8 *s = (u8 *)0x060BA0E0 + 0x80 * i;
        mv3_w(s, 0) = 0;
        mv3_w(s, 20) = 0;
        mv3_w(s, 40) = 0;
        mv3_w(s, 64) = 0;
        mv3_w(s, 88) = 0;
    }
    for (i = 0; i <= 16; i += 16)
        *(u32 *)(0x060B9A00 + i) = 0;
}

/* if the record p is active (p[0]): calls 0x0603C218 with its fields 1, 2 and field 3 / 4, and clears it */
ORIG(0x0603B638) void mv_rec_free_a(u32 *p)
{
    if (p[0] != 0) {
        mv_dma_c(p[1], p[2], (s32)p[3] >> 2);
        p[0] = 0;
    }
}

/* releases up to two callbacks of the record p: if p[0] is set, calls p[1](p[2], p[3], p[4]) and clears it; then
 * the same with p[5], p[6](p[7], p[8], p[9]) */
ORIG(0x0603B668) void mv_rec_free_b(u32 *p)
{
    if (p[0] != 0) {
        ((void (*)(u32, u32, u32))p[1])(p[2], p[3], p[4]);
        p[0] = 0;
    }
    if (p[5] != 0) {
        ((void (*)(u32, u32, u32))p[6])(p[7], p[8], p[9]);
        p[5] = 0;
    }
}
