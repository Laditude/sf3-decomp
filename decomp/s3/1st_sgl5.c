/* 1ST (S3 V1.001): the graphics library, part 5 (0x0600EFA8-0x06016F6C): the end of the SGL area and 1ST's other
 * hand-written pieces: the SCU DMA channel set-up (3 parameter blocks of 5 longs at 0x0600EFF0), the cache purge, the
 * peripheral (pad, mouse) report decoders and their press/release edges, the three SMPC input setters, the matrix
 * inverse, the status-register level, the slave CPU's start and idle loop, the screen set-up, the DMA copy (10 Nov 2026)
 * and fill (11 Nov 2026); since 26 Nov 2026 (the PC groundwork) also the 64-bit square root 0x0600FAB4, palette
 * set-up B 0x0600FEAC, and the matrix push / identity / diagonal 0x06015676 / 0x0601568A / 0x060156D8.
 *
 * Left as the original binary (reasons in the notes at each KEEP): the polygon clipper after the SMPC
 * setters (0x0600F5F4-0x0600FAB3: never run, jump tables into its middle), the command dispatcher with its handlers
 * (0x060157E4-0x06016DFB: the argument in r0, the stream pointer returned in r4; C for the PC only in 1st_sgl7.c), the
 * cache-on routine 0x06015B80 (callers keep r4), and 0x06016F6C (a failure exit that pops the caller's PR).
 *
 * The SGL work area (GBR = 0x060FFC00, 1st_sgl.h) fields used here: +28 the current matrix pointer, +185..189 the DMA
 * end flags (bit 2 set by the end interrupts, 16 set here when a transfer starts). */
#include "sf3.h"
#include "1st_sgl.h"

/* ---- SH-2 on-chip registers ---- */
#define DMA0_SAR    MEM32(0xFFFFFF80)
#define DMA0_DAR    MEM32(0xFFFFFF84)
#define DMA0_TCR    MEM32(0xFFFFFF88)
#define DMA0_CHCR   MEM32(0xFFFFFF8C)
#define DMA_DMAOR   MEM32(0xFFFFFFB0)
#define DMA0_DRCR   MEM8(0xFFFFFE71)
#define SH_CCR      MEM8(0xFFFFFE92)
#define DIVU_DVSR   MEM32(0xFFFFFF00)
#define DIVU_DVDNTH MEM32(0xFFFFFF10)
#define DIVU_DVDNTL MEM32(0xFFFFFF14)
#define DIVU_Q      MEM32(0xFFFFFF1C)
#define SCU_IST     MEM32(0x25FE007C)           /* the interrupt/DMA status the end flags are tested against */

/* ---- SCU DMA channels: the parameter blocks (5 longs each) in the code area at 0x0600EFF0 ---- */
KEEP(0x0600EFF0)
#define SGL_DMA_IDX(ch)     ((ch) ? ((ch) == 1 ? 1 : 2) : 0)       /* channels above 2 use the third block */
#define SGL_DMA_BLOCK(ch)   ((volatile u32 *)(0x0600EFF0 + 20 * SGL_DMA_IDX(ch)))
#define SGL_DMA_ENDBIT(ch)  (*(volatile u32 *)(0x0600F09C + 4 * (ch)))      /* 0x00010030, 0x00020300, 0x00003000 */

/* sets channel ch's parameter block from a record of 10 longs: [0] read address (when the flag word's bit 0 is set),
 * [1] write address (bit 1), [2] kept as is, [3] and [4..8] merged (long [4] | [3], then [5], [6]<<16, [7]<<8, [8]
 * or'ed into the last long); the flag word is long 9; returns the last long */
ORIG(0x0600EFA8) u32 sgl_dma_params_set(const u32 *rec, u32 ch)
{
    volatile u32 *b = SGL_DMA_BLOCK(ch);
    u32 fl = rec[9];
    u32 v;
    b[2] = rec[2];
    if (fl & 1) b[0] = rec[0];
    if (fl & 2) b[1] = rec[1];
    b[3] = rec[4] | rec[3];
    v = rec[8] | (rec[5] | (rec[6] << 16) | (rec[7] << 8));
    b[4] = v;
    return v;
}

/* starts channel ch from its parameter block: waits (with a 48-count delay between looks) until the end flag has
 * its bit 2 or the status no longer holds the channel's busy bits, then with interrupts masked (level 15) zeroes the
 * enable, loads the block, enables, and sets the flag byte to 16 */
ORIG(0x0600F02C) void sgl_dma_start(u32 ch)
{
    volatile u8 *flag = (volatile u8 *)(0x060FFCBB + ch);
    volatile u32 *b;
    volatile u32 *r;
    u32 sr, i, v;
    while (!(*flag & 4) && (SCU_IST & SGL_DMA_ENDBIT(ch))) {
        volatile u32 w;
        for (w = 48; w; w--) ;
    }
    SGL_SR_GET(sr);
    SGL_SR_SET(0xF0);
    b = SGL_DMA_BLOCK(ch);
    r = (volatile u32 *)(0x25FE0000 + 32 * SGL_DMA_IDX(ch));
    r[4] = 0;
    r[0] = b[0];
    r[1] = b[1];
    r[2] = b[2];
    r[3] = b[3];
    r[5] = b[4];
    r[4] = 0x101;
    *flag = 16;
    (void)i; (void)v;
    SGL_SR_SET(sr);
}

/* purges the cache lines of [addr, addr + len): a long 0 written at each 16 bytes through the cache-purge mirror
 * (0x40000000 | address) */
ORIG(0x0600F0B4) void sgl_cache_purge(u32 addr, u32 len)
{
    volatile u32 *p = (volatile u32 *)((addr & 0x1FFFFFF0) | 0x40000000);
    s32 end = (s32)p + (s32)len;
    do {
        *p = 0;
        p += 4;
    } while (end > (s32)p);
}

/* 1 when channel ch's end status is up (not while its flag byte has bit 2); stored at *out too */
ORIG(0x0600F0D4) u32 sgl_dma_done(u32 *out, u32 ch)
{
    u32 r = 0;
    if (!(SGL_G8((u8)(ch - 69)) & 4))
        r = (SCU_IST & SGL_DMA_ENDBIT(ch)) == 0;
    *out = r;
    return r;
}

/* the SH-2 DMA channel 0 is busy (enabled, not finished) */
ORIG(0x0600F108) u32 sgl_dma0_busy(void)
{
    return (DMA0_CHCR & 3) == 1;
}

/* ---- peripheral reports: the state record (r5) holds the id byte [0], the length byte [1], three halfwords [2]
 * the buttons now, [4] pressed and [6] released edges (active low), data from [8] ---- */

/* forgets the edges (0x0600F114, a 10-byte start too small for an overflow jump: left as the original, the C inlines it) */
#define sgl_per_reset(unused, st)  do { u16 *w_ = (u16 *)(st); w_[1] = 0xFFFF; w_[2] = 0xFFFF; w_[3] = 0xFFFF; } while (0)

/* the buttons v (active low): the edges against the last */
ORIG(0x0600F11E) u32 sgl_per_edges(u32 v, u8 *st)
{
    s32 old = *(s16 *)(st + 2);
    *(u16 *)(st + 4) = ~(old & ~v);
    *(u16 *)(st + 6) = ~(~old & v);
    *(u16 *)(st + 2) = v;
    return v;
}

/* the data copy after the header of a report: n bytes of count (2 are the buttons) to st + 8 */
#define SGL_PER_TAIL(p, st, n)   if ((u32)(n) > 2) {        u32 k_ = 8;        u32 c_ = (n) - 2;        do { (st)[k_++] = *(p)++; } while (--c_);    }

/* the first report byte decides if the device changed (its id byte differs from the last): on a change the edges
 * are forgotten, otherwise the buttons come through the edges */
ORIG(0x0600F136) u8 *sgl_per_generic(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    u32 n;
    st[0] = h;
    if (h == old) {
        s32 b1 = (s8)*p++;
        s32 b2 = -1;
        n = h & 15;
        if (n != 1) b2 = (s8)*p++;
        sgl_per_edges((u32)((b1 << 8) | (u8)b2), st);
    } else {
        sgl_per_reset(0, (u16 *)st);
        n = h & 15;
        p++;
        if (n != 1) p++;
    }
    SGL_PER_TAIL(p, st, n);
    return p;
}

/* a 16-button pad (two bytes) */
ORIG(0x0600F190) u8 *sgl_per_pad16(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    st[0] = h;
    if (h == old) {
        s32 b1 = (s8)*p++;
        s32 b2 = (s8)*p++;
        sgl_per_edges((u32)((b1 << 8) | (u8)b2), st);
    } else {
        sgl_per_reset(0, (u16 *)st);
        p += 2;
    }
    return p;
}

/* a pad with one more byte */
ORIG(0x0600F1BC) u8 *sgl_per_pad16_1(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    st[0] = h;
    if (h == old) {
        s32 b1 = (s8)*p++;
        s32 b2 = (s8)*p++;
        sgl_per_edges((u32)((b1 << 8) | (u8)b2), st);
        st[8] = *p++;
    } else {
        st[8] = 127;
        sgl_per_reset(0, (u16 *)st);
        p += 3;
    }
    st[9] = 127;
    st[10] = 127;
    return p;
}

/* a pad with three more bytes (analog sticks and triggers) */
ORIG(0x0600F1F8) u8 *sgl_per_pad16_3(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    st[0] = h;
    if (h == old) {
        s32 b1 = (s8)*p++;
        s32 b2 = (s8)*p++;
        sgl_per_edges((u32)((b1 << 8) | (u8)b2), st);
        st[8] = *p++;
        st[9] = *p++;
        st[10] = *p++;
    } else {
        st[8] = 127;
        st[9] = 127;
        st[10] = 127;
        sgl_per_reset(0, (u16 *)st);
        p += 5;
    }
    return p;
}

/* the mouse: button nibble through a table of masks (a halfword table at 0x0600F2E8 kept), then x and y bytes with
 * sign and overflow bits in the first byte; the movement is summed into the two halfwords [8] and [10] */
KEEP(0x0600F2E8)
ENTRY(0x0600F23A)
ORIG(0x0600F23A) u8 *sgl_per_mouse(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    s32 a, x, y;
    u32 m, e;
    st[0] = h;
    if (h != old) {
        *(u16 *)(st + 8) = 0;
        *(u16 *)(st + 10) = 0;
        sgl_per_reset(0, (u16 *)st);
        return p + 3;
    }
    a = (s8)*p++;
    m = (s32)*(s16 *)(0x0600F2E8 + ((a & 15) << 1));
    x = (u8)*p++;
    if (!(a & 16)) {
        e = 0xFFFF8000;
        if ((u32)x < 2) e = 0;
    } else {
        x |= 0xFFFFFF00;
        e = 0x4000;
        if (x == -1) e = 0;
    }
    m ^= e;
    if (a & 64) x ^= 0x100;
    *(u16 *)(st + 8) = *(s16 *)(st + 8) + x;
    y = (u8)*p++;
    if (!(a & 32)) {
        e = 0x1000;
        if ((u32)y < 2) e = 0;
    } else {
        y |= 0xFFFFFF00;
        e = 0x2000;
        if (y == -1) e = 0;
    }
    m ^= e;
    if (a & 128) y ^= 0x100;
    *(u16 *)(st + 10) = *(s16 *)(st + 10) - y;
    sgl_per_edges(m, st);
    return p;
}

/* a device with a two-bit button field (table of four masks at 0x0600F360, kept) and two 16-bit values */
KEEP(0x0600F360)
ORIG(0x0600F312) u8 *sgl_per_axes(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    s32 a, b;
    st[0] = h;
    if (h != old) {
        *(u16 *)(st + 8) = 0;
        *(u16 *)(st + 10) = 0;
        sgl_per_reset(0, (u16 *)st);
        return p + 5;
    }
    a = (s8)*p++;
    sgl_per_edges((s32)*(s16 *)(0x0600F360 + ((a & 0x30) >> 3)), st);
    a = (s8)*p++;
    b = (s8)*p++;
    *(u16 *)(st + 8) = (a << 8) | (u8)b;
    a = (s8)*p++;
    b = (s8)*p++;
    *(u16 *)(st + 10) = (a << 8) | (u8)b;
    return p;
}

/* a pad with two more bytes (the first is 6 on a change) */
ORIG(0x0600F368) u8 *sgl_per_pad16_2(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    st[0] = h;
    if (h == old) {
        s32 b1 = (s8)*p++;
        s32 b2 = (s8)*p++;
        sgl_per_edges((u32)((b1 << 8) | (u8)b2), st);
        st[8] = *p++;
        st[9] = *p++;
    } else {
        st[8] = 6;
        st[9] = 0;
        sgl_per_reset(0, (u16 *)st);
        p += 4;
    }
    return p;
}

/* one byte of buttons (the low byte reads as set) */
ORIG(0x0600F3A6) u8 *sgl_per_pad8(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    st[0] = h;
    if (h == old) {
        s32 b1 = (s8)*p++;
        sgl_per_edges((u32)((b1 << 8) | 0xFF), st);
    } else {
        sgl_per_reset(0, (u16 *)st);
        p += 1;
    }
    return p;
}

/* the same with the low byte read too (two bytes) */
ORIG(0x0600F3D2) u8 *sgl_per_pad16b(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    st[0] = h;
    if (h == old) {
        s32 b1 = (s8)*p++;
        s32 b2 = (s8)*p++;
        sgl_per_edges((u32)((b1 << 8) | (u8)b2), st);
    } else {
        sgl_per_reset(0, (u16 *)st);
        p += 2;
    }
    return p;
}

/* a report of id byte, length byte and data: the data is copied from [8] up to the limit lim (st + 8 + n, n < lim) */
ORIG(0x0600F3FE) u8 *sgl_per_data(u8 *p, u8 *st, u32 lim)
{
    s32 h = (s8)*p++;
    s32 old = (s8)st[0];
    u32 n;
    st[0] = h;
    n = (u8)*p++;
    st[1] = n;
    if (h == old) {
        s32 b1 = (s8)*p++;
        s32 b2 = (s8)*p++;
        sgl_per_edges((u32)((b1 << 8) | (u8)b2), st);
    } else {
        sgl_per_reset(0, (u16 *)st);
        p += 2;
    }
    if (n > 2) {
        u32 k = 8;
        n -= 2;
        while (k < lim) {
            st[k] = *p++;
            k++;
            if (!--n) break;
        }
    }
    return p;
}
/* 0x0600F450 is a 4-byte `branch to 0x0600F3FE`, kept as it is */
KEEP(0x0600F450)

/* a report with only the id and length: the data is copied the same way, no buttons */
ORIG(0x0600F454) u8 *sgl_per_data_only(u8 *p, u8 *st, u32 lim)
{
    u32 n;
    st[0] = *p++;
    n = (u8)*p++;
    st[1] = n;
    sgl_per_reset(0, (u16 *)st);
    if (n) {
        u32 k = 8;
        while (k < lim) {
            st[k] = *p++;
            k++;
            if (!--n) break;
        }
    }
    return p;
}
/* 0x0600F480 and 0x0600F484 are two more such branches */
KEEP(0x0600F480)

/* two reports that hold only the id byte (the identical code twice) */
ORIG(0x0600F488) u8 *sgl_per_id(u8 *p, u8 *st, u32 lim)
{
    st[0] = *p++;
    sgl_per_reset(0, (u16 *)st);
    return p;
}

ORIG(0x0600F496) u8 *sgl_per_id2(u8 *p, u8 *st, u32 lim)
{
    st[0] = *p++;
    sgl_per_reset(0, (u16 *)st);
    return p;
}
/* the dispatch tables after it: 16 sub-tables of 16 offsets at 0x0600F4A4, the pointer tables at 0x0600F514 and
 * 0x0600F554 */
KEEP(0x0600F4A4)

/* ---- the three SMPC input-register setters (called from the SMPC command routine through a table at 0x06004C70):
 * the longs at 0x060FFFA8, 0x060FFFAC and 0x060FFFB0/B4 spread over the register bytes (0x20100001 + 2k), the high
 * byte first at the lowest address ---- */
#define SMPC_IREG(k)  MEM8(0x20100001 + (k))
ENTRY(0x0600F5A8)
ENTRY(0x0600F5BE)
ORIG(0x0600F594) void sgl_smpc_in3(void)
{
    u32 v = MEM32(0x060FFFA8);
    v >>= 8;  SMPC_IREG(4) = v;
    v >>= 8;  SMPC_IREG(2) = v;
    v >>= 8;  SMPC_IREG(0) = v;
}

ORIG(0x0600F5A8) void sgl_smpc_in4(void)
{
    u32 v = MEM32(0x060FFFAC);
    SMPC_IREG(6) = v;
    v >>= 8;  SMPC_IREG(4) = v;
    v >>= 8;  SMPC_IREG(2) = v;
    v >>= 8;  SMPC_IREG(0) = v;
}

ORIG(0x0600F5BE) void sgl_smpc_in7(void)
{
    volatile u32 *p = (volatile u32 *)0x060FFFB0;
    u32 v = p[0];
    u32 w = p[1];
    SMPC_IREG(6) = v;
    v >>= 8;  SMPC_IREG(4) = v;
    v >>= 8;  SMPC_IREG(2) = v;
    v >>= 8;  SMPC_IREG(0) = v;
    w >>= 8;  SMPC_IREG(12) = w;
    w >>= 8;  SMPC_IREG(10) = w;
    w >>= 8;  SMPC_IREG(8) = w;
}
/* 0x0600F5F4-0x0600FAB3 stays the original binary: a polygon clipper (never run in the traces) whose pieces are
 * reached through jump tables into its middle (0x0600F868, 0x0600F87C, ...), and the entry 0x0600F70C a table word
 * at 0x060057DC holds */
KEEP(0x0600F5F4)

/* the square root of the 64-bit value hi:lo, bit by bit (two bits of the value a step: 16 steps over hi, then 15 over
 * the top 30 bits of lo); the result as the original leaves it (the callers scale it). 26 Nov 2026: in C; the
 * original's callers kept r6 and r7 across it, its callers are all C now (1st_sgl2.c, 1st_sgl3.c: CALLF, which
 * assumes nothing kept) */
ENTRY(0x0600FAB4)
ORIG(0x0600FAB4) u32 sgl_root64(u32 hi, u32 lo)
{
    u32 root = 0, rem = 0, x = hi;
    s32 n = 16, pass = 2;
    for (;;) {
        do {
            rem = (rem << 2) | (x >> 30);
            x <<= 2;
            root = 2 * root + 1;
            if (root > rem) root--;
            else { rem -= root; root++; }
        } while (--n);
        if (--pass == 0) return root;
        x = lo;
        n = 15;
    }
}

/* ---- the current matrix inverted (3 rows of 4 longs, 16.16, the last column the translation), by the divide unit:
 * three elimination stages, each picking the larger of the column's entries as the pivot (the swaps are undone at
 * the end), every quotient (n << 16 or n << 8 or 1 << 32) / pivot read back from the unit ---- */
#define SGL_ABS(x)      ((x) < 0 ? -(u32)(x) : (u32)(x))
#define DIV_SET(d, h, l)  do { DIVU_DVSR = (d); DIVU_DVDNTH = (h); DIVU_DVDNTL = (l); } while (0)
#define DIV_MAC(d)        DIV_SET(d, (u32)((unsigned long long)mac >> 32), (u32)mac)
#define DIV_SH16(d, x)    do { u32 hi_ = (u32)((s32)(x) >> 16); DIVU_DVSR = (d); DIVU_DVDNTH = hi_; DIVU_DVDNTL = (u32)(x) << 16; } while (0)
#define SGL_MAC8(mac)     ((u32)((unsigned long long)(mac) >> 8))
ORIG(0x0600FAE8) void sgl_matrix_invert(void)
{
    s32 *m = (s32 *)SGL_G32(28);
    s32 r0 = m[0], r1 = m[4], r2 = m[8], r3, r4, r5, r7, r8, r9;
    u32 a3 = SGL_ABS(r0), a4 = SGL_ABS(r1), a5;
    long long mac;
    r9 = 0;
    if (a3 < a4) { a3 = a4; r9 = 1; }
    a5 = SGL_ABS(r2);
    r8 = m[1];
    if (a3 < a5) {
        r9 = m[2]; r3 = m[3]; r4 = m[11]; r7 = m[10]; r5 = m[9];
        m[11] = r3; m[3] = r4; m[10] = r9; m[2] = r7; m[9] = r8;
        r3 = r2; r2 = r0; r9 = 2; r8 = r5; r0 = r3;
    } else if (r9 != 0) {
        s32 t = m[2];
        r3 = m[3]; r4 = m[7]; r7 = m[6]; r5 = m[5];
        m[7] = r3; m[3] = r4; m[6] = t; m[2] = r7; m[5] = r8;
        r3 = r1; r1 = r0; r9 = 1; r8 = r5; r0 = r3;
    }
    /* stage 1: column 0 eliminated (pivot r0 in the first column of the three rows) */
    mac = (long long)r1 * r8;
    DIV_MAC(r0);
    r5 = m[5]; r4 = DIVU_Q;
    mac = (long long)r2 * r8;
    m[5] = r5 - r4;
    DIV_MAC(r0);
    r5 = m[9];
    r4 = DIVU_Q;
    DIV_SH16(r0, r8);
    m[9] = r5 - r4;
    r8 = m[2];
    r3 = DIVU_Q;
    mac = (long long)r1 * r8;
    m[1] = -r3;
    DIV_MAC(r0);
    r5 = m[6]; r4 = DIVU_Q;
    mac = (long long)r2 * r8;
    m[6] = r5 - r4;
    DIV_MAC(r0);
    r5 = m[10]; r4 = DIVU_Q;
    DIV_SH16(r0, r8);
    m[10] = r5 - r4;
    r8 = m[3];
    r3 = DIVU_Q;
    DIV_SET(r0, (u32)((s32)r8 >> 24), (u32)r8 << 8);
    m[2] = -r3;
    r8 = DIVU_Q;
    mac = (long long)r1 * r8;
    r5 = m[7];
    m[7] = r5 - SGL_MAC8(mac);
    mac = (long long)r2 * r8;
    r5 = m[11];
    m[11] = r5 - SGL_MAC8(mac);
    m[3] = -r8 << 8;
    DIV_SH16(r0, r1);
    r8 = DIVU_Q;
    DIV_SH16(r0, r2);
    m[4] = r8;
    r5 = DIVU_Q;
    DIV_SET(r0, 1, 0);
    m[8] = r5;
    /* stage 2: column 1, rows 1 and 2 (pivot the larger of m[5], m[9]) */
    r0 = m[5];
    r2 = m[9];
    r3 = 0;
    a4 = SGL_ABS(r0);
    a5 = SGL_ABS(r2);
    r8 = m[4];
    if (a4 < a5) {
        r3 = m[7]; r4 = m[11]; r5 = m[6]; r1 = m[10];
        m[11] = r3; m[7] = r4; m[10] = r5; m[6] = r1;
        r5 = m[8]; m[8] = r8; r8 = r5;
        r3 = r2; r2 = r0; r0 = r3; r3 = 2;
    }
    r1 = m[1];
    r9 = (r9 << 8) | r3;
    mac = (long long)r1 * r8;
    r3 = DIVU_Q;
    DIVU_DVSR = r0;
    m[0] = r3;
    DIVU_DVDNTH = (u32)((unsigned long long)mac >> 32);
    DIVU_DVDNTL = (u32)mac;
    r4 = DIVU_Q;
    mac = (long long)r2 * r8;
    r3 -= r4;
    m[0] = r3;
    DIV_MAC(r0);
    r5 = m[8];
    r4 = DIVU_Q;
    DIV_SH16(r0, r8);
    m[8] = r5 - r4;
    r8 = m[6];
    r3 = DIVU_Q;
    mac = (long long)r1 * r8;
    m[4] = -r3;
    DIV_MAC(r0);
    r5 = m[2]; r4 = DIVU_Q;
    mac = (long long)r2 * r8;
    m[2] = r5 - r4;
    DIV_MAC(r0);
    r5 = m[10];
    r4 = DIVU_Q;
    DIV_SH16(r0, r8);
    m[10] = r5 - r4;
    r8 = m[7];
    r3 = DIVU_Q;
    DIV_SET(r0, (u32)((s32)r8 >> 24), (u32)r8 << 8);
    m[6] = -r3;
    r8 = DIVU_Q;
    mac = (long long)r1 * r8;
    r5 = m[3];
    m[3] = r5 - SGL_MAC8(mac);
    mac = (long long)r2 * r8;
    r5 = m[11];
    m[11] = r5 - SGL_MAC8(mac);
    DIV_SH16(r0, r1);
    m[7] = -r8 << 8;
    r1 = DIVU_Q;
    DIVU_DVSR = r0;
    m[1] = r1;
    DIVU_DVDNTH = (u32)((s32)r2 >> 16);
    DIVU_DVDNTL = (u32)r2 << 16;
    r2 = DIVU_Q;
    DIV_SET(r0, 1, 0);
    m[9] = r2;
    /* stage 3: column 2 (row 2 only) */
    r0 = m[10]; r8 = m[8]; r1 = m[2]; r2 = m[6];
    mac = (long long)r1 * r8;
    r3 = DIVU_Q;
    m[5] = r3;
    DIV_MAC(r0);
    r5 = m[0]; r4 = DIVU_Q;
    mac = (long long)r2 * r8;
    m[0] = r5 - r4;
    DIV_MAC(r0);
    r5 = m[4];
    r4 = DIVU_Q;
    DIV_SH16(r0, r8);
    m[4] = r5 - r4;
    r8 = m[9];
    r3 = DIVU_Q;
    mac = (long long)r1 * r8;
    m[8] = -r3;
    DIV_MAC(r0);
    r5 = m[1]; r4 = DIVU_Q;
    mac = (long long)r2 * r8;
    m[1] = r5 - r4;
    DIV_MAC(r0);
    r5 = m[5];
    r4 = DIVU_Q;
    DIV_SH16(r0, r8);
    m[5] = r5 - r4;
    r8 = m[11];
    r3 = DIVU_Q;
    DIV_SET(r0, (u32)((s32)r8 >> 24), (u32)r8 << 8);
    m[9] = -r3;
    r8 = DIVU_Q;
    mac = (long long)r1 * r8;
    r5 = m[3];
    r5 -= SGL_MAC8(mac);
    mac = (long long)r2 * r8;
    m[3] = r5;
    r5 = m[7];
    m[7] = r5 - SGL_MAC8(mac);
    DIV_SH16(r0, r1);
    m[11] = -r8 << 8;
    r1 = DIVU_Q;
    DIVU_DVSR = r0;
    DIVU_DVDNTH = (u32)((s32)r2 >> 16);
    m[2] = r1;
    DIVU_DVDNTL = (u32)r2 << 16;
    r2 = DIVU_Q;
    DIV_SET(r0, 1, 0);
    m[6] = r2;
    r8 = DIVU_Q;
    /* undo the pivot swaps */
    if ((r9 & 0xFF) != 0) {
        r0 = m[1]; r1 = m[2]; r2 = m[5]; r3 = m[6]; r4 = m[9];
        m[2] = r0; m[1] = r1; m[6] = r2; m[5] = r3; m[9] = r8;
        r8 = r4;
    }
    r9 = (u32)r9 >> 8;
    if (r9 != 0) {
        r9--;
        r0 = m[0]; r1 = m[4]; r2 = m[8];
        if (r9 != 0) {
            r3 = m[2]; r4 = m[6]; r5 = r8;
            m[2] = r0; m[6] = r1;
            r8 = r2;
        } else {
            r3 = m[1]; r4 = m[5]; r5 = m[9];
            m[1] = r0; m[5] = r1; m[9] = r2;
        }
        m[0] = r3; m[4] = r4; m[8] = r5;
    }
    m[10] = r8;
}

/* v kept at GBR+524 and given as the code-2 field of the halfword at GBR+206 (0x0600FF3E below); then a shift of 11,
 * one more when bit 15 of the halfword at GBR+248 is clear, two more when bit 8 of GBR+234 is clear: bits 0-2 of
 * v >> (shift + 6) into the low nibble of the byte at GBR+255, and k = (v >> shift) & 63 as k * 0x101 into the eight
 * halfwords at GBR+272..286; returns that halfword. The shifts are the original's, by 16, 8, 4, 2, 1 as the count's
 * bits say. 26 Nov 2026: in C; the original's caller 0x0600CE92 read r6 across it, its callers are C now (1st_sgl3.c,
 * x006.c: CALLF) */
s32 sgl_field_set(u32 sel, u32 code);
ENTRY(0x0600FEAC)
ORIG(0x0600FEAC) u32 sgl_pal_setup_b(u32 v)
{
    u32 n = 11, s, t, k;
    SGL_G32(524) = v;
    sgl_field_set(v, 2);
    if (!(SGL_G16(248) & 0x8000)) n++;
    if (!(SGL_G16(234) & 0x100)) n += 2;
    s = n + 6;
    t = v;
    if (s & 16) t >>= 16;
    if (s & 8) t >>= 8;
    if (s & 4) t >>= 4;
    if (s & 2) t >>= 2;
    if (s & 1) t >>= 1;
    SGL_G8(255) = (SGL_G8(255) & 0xF0) | (t & 7);
    t = v;
    if (n & 16) t >>= 16;
    if (n & 8) t >>= 8;
    if (n & 4) t >>= 4;
    if (n & 2) t >>= 2;
    if (n & 1) t >>= 1;
    k = t & 63;
    k |= k << 8;
    SGL_G16(272) = k;
    SGL_G16(274) = k;
    SGL_G16(276) = k;
    SGL_G16(278) = k;
    SGL_G16(280) = k;
    SGL_G16(282) = k;
    SGL_G16(284) = k;
    SGL_G16(286) = k;
    return k;
}

/* ---- the 2-bit fields of the halfword at GBR+206 (four fields of 2 bits): every field holding the code in r5 (a
 * code shifted into each field's place) is cleared, then the field picked by bits 17-18 of r4 is set to r5; returns
 * the new halfword (sign-extended as the original left it) ---- */
ORIG(0x0600FF3E) s32 sgl_field_set(u32 sel, u32 code)
{
    s32 w = (s16)SGL_G16(206);
    u32 mask = 3, c = code, k;
    s32 v;
    for (k = 4; k; k--) {
        if (((u32)w & mask) == c) w &= ~mask;
        mask <<= 2;
        c <<= 2;
    }
    mask = 3;
    c = code;
    if ((sel >> 16) & 4) { mask <<= 4; c <<= 4; }
    if ((sel >> 16) & 2) { mask <<= 2; c <<= 2; }
    v = (w & ~mask) | c;
    SGL_G16(206) = v;
    return v;
}

/* sets the interrupt mask level (bits 4-7 of the status register) to the low nibble of lvl */
ORIG(0x0600FF80) void sgl_sr_level_set(u32 lvl)
{
    u32 sr;
    SGL_SR_GET(sr);
    sr = (sr & 0xFFFFFF0F) | ((lvl & 15) << 4);
    SGL_SR_SET(sr);
}

/* the interrupt mask level */
ENTRY(0x0600FF94)
ORIG(0x0600FF94) u32 sgl_sr_level_get(void)
{
    u32 sr;
    SGL_SR_GET(sr);
    return (sr >> 4) & 15;
}

/* ---- the slave CPU: the BIOS vector for its start is pointed at 0x0600FFC0 (the original binary, which sets its
 * own stack and SR and idles on the timer flag, running the function in the mailbox at 0x06010010), after two
 * system commands (2, 1) and (1, 0); left: 0x0600FFC0 sets r15 ---- */
ORIG(0x0600FFA0) s32 sgl_slave_start(void)
{
    MEM32(0x06010014) = 0;
    CALLF(FN(0x06004EA0), s32, (s32, s32))(2, 1);
    MEM32(0x06000250) = 0x0600FFC0;
    return CALLF(FN(0x06004EA0), s32, (s32, s32))(1, 0);
}
KEEP(0x0600FFC0)

/* ---- the screen set-up: mode (low 5 bits) and the list pointer; fills the work area and the first VDP1 command ---- */
KEEP(0x06010150)
ORIG(0x0601001C) void sgl_screen_init(u32 mode, u32 listp)
{
    volatile u32 *c;
    u32 r0, p, r2, r1, r3, t, m;
    p = *(volatile u32 *)0x0602149C | 0x20000000;
    SGL_G32(68) = p;
    SGL_G32(72) = p;
    MEM16(0x25C00000) = 0x8000;
    m = SGL_G8(176);
    mode &= 31;
    r0 = (m & 0x80) | mode;
    if (r0 & 16) r0 &= 127;
    SGL_G8(176) = r0;
    mode <<= 2;
    MEM16(0x25D00000) = (r0 >> 3) & 1;
    c = (volatile u32 *)p;
    c[1] = mode;
    c[0] = 8;
    SGL_G32(72) = p + 8;
    MEM16(0x21000000) = (u16)(p + 8);
    SGL_G32(60) = listp;
    r2 = *(volatile u32 *)(0x0600D550 + mode);
    r1 = 0x10000;
    SGL_G32(104) = r2 & 0xFFFF0000;
    SGL_G32(120) = -r2 + r1;
    r1 += 1;
    SGL_G32(152) = 0x01400200 + r2;
    SGL_G32(144) = r2;
    SGL_G32(124) = r2 - r1;
    r2 += r2;
    SGL_G32(128) = r2;
    SGL_G32(132) = r2;
    MEM32(0x25C00014) = r2 - r1;
    SGL_G32(896) = 0;
    SGL_G32(904) = 0;
    SGL_G32(888) = 1;
    SGL_G32(772) = 0x02000140;
    t = (p << 16) | 0x02000140;
    t += t;
    SGL_G32(140) = r2 + t;
    MEM16(0x25C00020) = 0x8000;
    r0 = *(volatile u32 *)0x06021490;
    r3 = *(volatile u32 *)0x06010158;
    SGL_G32(48) = r0 - 36 + (r3 >> 1);
    SGL_G32(64) = 0;
    MEM32(0x25C00000) = 0x10090004;
    MEM16(0x25D00002) = 0;
    MEM16(0x25D00004) = 2;
    SGL_G16(114) = 0;
    MEM16(0x25D00006) = 0;
    MEM16(0x25D00008) = 0;
    MEM16(0x25D0000A) = 0x58FF;
    SGL_G32(36) = *(volatile u32 *)0x06021494;
#ifdef PLATFORM_PC
    r1 = sgl_cap_points;   /* PLATFORM_PC: the caps are the platform's variables (sgl_cmd_queue_obj and SGL_RESERVE read GBR+136's copy) */
    r3 = sgl_cap_polys;
#else
    r1 = (u32)(s32)*(volatile s16 *)0x06010150;
    r3 = (u32)(s32)*(volatile s16 *)0x06010152;
#endif
    SGL_G32(136) = (r3 << 16) | (r1 & 0xFFFF);
    SGL_G16(112) = 0x3FFF;
    SGL_G8(168) = 0;
    SGL_G32(116) = 0;
    SGL_G32(76) = 0;
    SGL_G32(80) = 0;
    SGL_G8(166) = 0xFF;
    SGL_G32(84) = 0xFFFF0000;
    SGL_G8(166) = 1;
    SGL_G8(172) = 1;
}

/* ---- the cache purge (CCR = 0x11: enable and purge) with the wait the original made with nine nops ---- */
#define SGL_CCR_PURGE()  do { volatile u32 w_; SH_CCR = 0x11; for (w_ = 2; w_; w_--) ; } while (0)
ORIG(0x06016F42) void sgl_cache_purge_all(void)
{
    SGL_CCR_PURGE();
}

/* ---- copy by the SH-2's own DMA channel 0 (src, dst, bytes): the unit by the alignment of the three, interrupts
 * masked while the channel is set up, the cache purged when the destination is cached ---- */
ORIG(0x06016ED4) void sgl_cpu_copy(u32 src, u32 dst, u32 n)
{
    u32 sr, any, mode;
    if (!n) return;
    SGL_SR_GET(sr);
    SGL_SR_SET(0xF0);
    SGL_SR_SET(sr);
    for (;;) {
        SGL_SR_GET(sr);
        SGL_SR_SET(0xF0);
        if ((DMA0_CHCR & 3) != 1) break;
        SGL_SR_SET(sr);
    }
    any = src | dst | n;
    if (!(any & 15)) { mode = 0x5E01; n >>= 2; }
    else if (!(any & 3)) { mode = 0x5A01; n >>= 2; }
    else if (!(any & 1)) { mode = 0x5601; n >>= 1; }
    else mode = 0x5201;
    (void)DMA_DMAOR;
    DMA0_CHCR = 0;
    DMA0_DRCR = 0;
    DMA0_SAR = src;
    DMA0_DAR = dst;
    DMA0_TCR = n;
    SGL_G8(185) = 16;
    DMA0_CHCR = mode;
    DMA_DMAOR = 9;
    SGL_SR_SET(sr);
    if (dst < 0x20000000) SGL_CCR_PURGE();
}

/* ---- the SCU's DMA (dst, src, bytes) with the add value the halfword at 0x06016EA8 holds: the body the copy
 * (0x06016E04: the default add value, 0x0101 from 0x06016EAA: source and destination advance) and the fill
 * (0x06016DFC: 1, the source held) both enter once they have set it; the original's copy falls into it, its fill
 * branches to it (11 Nov 2026: with no entry of its own here, the packed build's jump stub took the copy's slot and
 * that branch landed in the stub's address word). Falls back to the CPU copy when either end is in low work RAM
 * (0x200000-0x2FFFFF or its mirror), else waits for the channel's status bits with interrupts masked, sets the
 * channel up (the write mode a halfword less when the destination is in the A/B bus area, 0x05A00000-0x05FDFFFF or
 * its mirror) and starts it; returns 3, or 1 after the fallback (also stored at GBR+184) ---- */
KEEP(0x06016EA8)
#define SGL_IN(x, lo, hi)  (((x) >= (lo) && (x) < (hi)) || ((x) >= (lo) + 0x20000000 && (x) < (hi) + 0x20000000))
ORIG(0x06016E0C) u32 sgl_scu_dma(u32 dst, u32 src, u32 n)
{
    u32 sr, mode, w;
    volatile u32 *r;
    if (SGL_IN(src, 0x200000, 0x300000) || SGL_IN(dst, 0x200000, 0x300000)) {
        sgl_cpu_copy(src, dst, n);
        SGL_G8(184) = 1;
        return 1;
    }
    mode = 0x102;
    if (SGL_IN(dst, 0x05A00000, 0x05FE0000)) mode--;
    for (;;) {
        SGL_SR_GET(sr);
        SGL_SR_SET(0xF0);
        (void)SGL_G8(187);
        if (!(SCU_IST & 0x10033)) break;
        SGL_SR_SET(sr);
        for (w = 48; w; w--) ;
    }
    r = (volatile u32 *)0x25FE0000;
    r[0] = src;
    r[1] = dst;
    r[2] = n;
    r[3] = mode;
    r[5] = 7;
    w = (s32)(s16)MEM16(0x06016EA8);
    SGL_G8(187) = 16;
    r[4] = w;
    SGL_G8(184) = 3;
    SGL_SR_SET(sr);
    return 3;
}

/* copy by the SCU's DMA (dst, src, bytes): the add value its default, then the body */
ORIG(0x06016E04) u32 sgl_scu_copy(u32 dst, u32 src, u32 n)
{
    MEM16(0x06016EA8) = MEM16(0x06016EAA);
    return sgl_scu_dma(dst, src, n);
}

/* fill by the SCU's DMA (dst, the address of the fill word, bytes): the add value 1 (the source address held), then
 * the body, as the original does (the add value stays 1 until the next copy). The original's race kept: the frame
 * interrupt's own copies (the gouraud tables, the transfer queue) set the add value back, so one taken between this
 * store and the body's read of it turns the fill into a copy; and the body's fallback for low work RAM copies */
ORIG(0x06016DFC) u32 sgl_scu_fill(u32 dst, u32 src, u32 n)
{
    MEM16(0x06016EA8) = 1;
    return sgl_scu_dma(dst, src, n);
}

/* ---- the matrix stack and the command list (cursor at GBR+72, as in part 2) ---- */

/* resets the matrix stack: the stack depth byte (GBR+32) to 0, the current matrix pointer to the base the pointer at
 * 0x060214A8 gives, and that matrix to the identity; returns 1 (the original branches into 0x0601568A's identity at
 * 0x06015692; the push, the identity and the diagonal follow it, in C since 26 Nov 2026) */
ORIG(0x0601566A) u32 sgl_matrix_reset(void)
{
    volatile s32 *m;
    SGL_G8(32) = 0;
    m = (volatile s32 *)*(volatile u32 *)0x060214A8;
    SGL_G32(28) = (u32)m;
    m[0] = 0x10000;
    m[4] = 0;
    m[8] = 0;
    m[1] = 0;
    m[5] = 0x10000;
    m[9] = 0;
    m[2] = 0;
    m[6] = 0;
    m[10] = 0x10000;
    m[3] = 0;
    m[7] = 0;
    m[11] = 0;
    return 1;
}

/* the identity: into m (4 rows of 3, 16.16: 1.0 at [0], [4], [8]), returning m; or with m 0 into the current matrix
 * (3 rows of 4: 1.0 at [0], [5], [10], the translation 0), returning 1. Called by the modules, the scenes and the
 * effects by address (26 Nov 2026: in C) */
ENTRY(0x0601568A)
ORIG(0x0601568A) u32 sgl_matrix_unit(s32 *m)
{
    if (!m) {
        m = (s32 *)SGL_G32(28);
        m[0] = 0x10000; m[4] = 0; m[8] = 0;
        m[1] = 0; m[5] = 0x10000; m[9] = 0;
        m[2] = 0; m[6] = 0; m[10] = 0x10000;
        m[3] = 0; m[7] = 0; m[11] = 0;
        return 1;
    }
    m[0] = 0x10000; m[1] = 0; m[2] = 0; m[3] = 0;
    m[4] = 0x10000; m[5] = 0; m[6] = 0; m[7] = 0;
    m[8] = 0x10000; m[9] = 0; m[10] = 0; m[11] = 0;
    return (u32)m;
}

/* pushes the matrix stack and makes the new current matrix the identity, returning 1: the depth byte (GBR+32) up by
 * one and the current matrix pointer (GBR+28) on by 48 bytes. At a depth of 40 or more SGL stops (trapa #32, the
 * exception screen 1ST sets for it) and 0 is returned. The original falls into 0x0601568A with 0 (26 Nov 2026: in C;
 * the modules, scenes and effects call it by address) */
ENTRY(0x06015676)
ORIG(0x06015676) u32 sgl_matrix_push_unit(void)
{
    s32 d = (s8)SGL_G8(32);
    if (d >= 40) {
        SF3_TRAPA(32);
        return 0;
    }
    SGL_G8(32) = d + 1;
    SGL_G32(28) = SGL_G32(28) + 48;
    return sgl_matrix_unit(0);
}

/* the current matrix's rotation part made the diagonal x, y, z ([0], [5], [10]; the other six 0, the translation
 * kept); returns the matrix (26 Nov 2026: in C; the effects call it by address) */
ENTRY(0x060156D8)
ORIG(0x060156D8) u32 sgl_matrix_diag(s32 x, s32 y, s32 z)
{
    s32 *m = (s32 *)SGL_G32(28);
    m[0] = x;
    m[5] = y;
    m[10] = z;
    m[1] = 0;
    m[2] = 0;
    m[4] = 0;
    m[6] = 0;
    m[8] = 0;
    m[9] = 0;
    return (u32)m;
}

/* each of the current matrix's three rows has column col multiplied by f (16.16) */
ENTRY(0x0601571C)
ORIG(0x0601571C) void sgl_matrix_col_scale(s32 *col, s32 f)
{
    col[0] = (s32)(((long long)f * col[0]) >> 16);
    col[4] = (s32)(((long long)f * col[4]) >> 16);
    col[8] = (s32)(((long long)f * col[8]) >> 16);
}

/* scales the current matrix's columns 0, 1, 2 by x, y, z (16.16, 1.0 skipped); returns 0. 0x0601571A (two bytes:
 * `load the first row's entry`, which falls into the column routine) is left, its only callers were in here */
ORIG(0x060156F0) u32 sgl_matrix_scale(s32 x, s32 y, s32 z)
{
    s32 *m = (s32 *)SGL_G32(28);
    if (x != 0x10000) sgl_matrix_col_scale(m, x);
    if (y != 0x10000) sgl_matrix_col_scale(m + 1, y);
    if (z != 0x10000) sgl_matrix_col_scale(m + 2, z);
    return 0;
}
KEEP(0x0601571A)

/* the object at obj (a header: [1] a first count, [3] a second, [0] [2] [4] three record pointers) is tested against the
 * window in the work area (GBR+136: two limits, GBR+116: the running position) and, if it fits, queued as a command
 * (type 20, 18 longs: the header, the current matrix copy); counts every call at GBR+170; returns 1 queued, 0 not */
ORIG(0x06015740) u32 sgl_cmd_queue_obj(u32 *obj)
{
    u32 a = obj[1];
    u32 lim, pos, r5, b, hi;
    u32 *m, *c;
    u32 i;
    SGL_G8(115) = 1;
    SGL_G16(170) = SGL_G16(170) + 1;
    lim = SGL_G32(136);
    pos = SGL_G32(116);
    if (a > (lim & 0xFFFF)) return 0;
    r5 = ((pos & 0xFFFF) + a) << 16;
    b = obj[3];
    hi = (pos >> 16) + b;
    if (hi > (lim >> 16)) return 0;
    r5 = (hi << 16) | (r5 >> 16);
    m = (u32 *)SGL_G32(28);
    c = (u32 *)SGL_G32(72);
    (void)SGL_G32(36);
    c[1] = a;
    c[3] = b;
    obj = (u32 *)((u32)obj & ~3u);
    c[2] = obj[0] & ~3u;
    c[4] = obj[2] & ~3u;
    c[5] = obj[4] & ~1u;
    c[0] = 20;
    SGL_G32(116) = r5;
    for (i = 0; i < 12; i++) c[6 + i] = m[i];
    SGL_G32(72) = (u32)(c + 18);
    MEM16(0x21000000) = (u16)(u32)(c + 18);
    return 1;
}
KEEP(0x060157E4)
