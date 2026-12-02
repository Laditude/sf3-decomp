/* 1ST (S3 V1.001): the graphics library, part 3 (0x0600C8FC-0x0600E0FC): dot product and point projection with
 * clip tests (hardware divider), number to text cells, the command queue for the slave CPU, palette and window
 * registers, the video chip set-up (DMA, font expansion, colour RAM), the reciprocal table */
#include "sf3.h"
#include "1st_sgl.h"

typedef long long s64;                /* the 64-bit products of the multiply-accumulate and the divider */
typedef unsigned long long u64;

/* ---- shared pieces ---- */

/* the hardware divider (SH-2 on-chip): divisor, 64-bit dividend high and low (the low write starts it), quotient */
#define SGL_DVSR     MEM32(0xFFFFFF00)
#define SGL_DVDNTH   MEM32(0xFFFFFF10)
#define SGL_DVDNTL   MEM32(0xFFFFFF14)
#define SGL_DVQ      MEM32(0xFFFFFF1C)

/* DMA channel 0 (on-chip): source, destination, count, control; DMA operation register, request select, cache control */
#define SGL_DMA_SAR   MEM32(0xFFFFFF80)
#define SGL_DMA_DAR   MEM32(0xFFFFFF84)
#define SGL_DMA_TCR   MEM32(0xFFFFFF88)
#define SGL_DMA_CHCR  MEM32(0xFFFFFF8C)
#define SGL_DMA_OR    MEM32(0xFFFFFFB0)
#define SGL_DMA_RS    MEM8(0xFFFFFE71)
#define SGL_CACHE_CR  MEM8(0xFFFFFE92)

/* waits for DMA channel 0 to finish (enabled, not yet complete) */
#define SGL_DMA_WAIT()  while ((SGL_DMA_CHCR & 3) == 1)

/* starts a DMA transfer: channel off, request select cleared, addresses, count, control, operation register on */
#define SGL_DMA_START(src, dst, cnt, ctl) do { \
        (void)SGL_DMA_OR; SGL_DMA_CHCR = 0; SGL_DMA_RS = 0; \
        SGL_DMA_SAR = (src); SGL_DMA_DAR = (dst); SGL_DMA_TCR = (cnt); SGL_DMA_CHCR = (ctl); SGL_DMA_OR = 9; } while (0)

/* the high 32 bits of a 32 x 32 signed product; the middle 32 bits (16.16 fixed point); the sum of three products' middle */
#define SGL_MULHI(a, b)  ((s32)(((s64)(s32)(a) * (s32)(b)) >> 32))
#define SGL_MULFX(a, b)  ((s32)(((s64)(s32)(a) * (s32)(b)) >> 16))
#define SGL_DOT3(a, b)   ((s32)((u64)((s64)(a)[0] * (b)[0]) + (u64)((s64)(a)[1] * (b)[1]) + (u64)((s64)(a)[2] * (b)[2]) >> 16))

/* the current matrix: 3 rows of 4 words (SGL work area +28 holds its address), the queue pointer for the slave (+72) */
#define SGL_MATRIX  ((s32 *)SGL_G32(28))

/* functions of other parts, by address */
#define sgl_isqrt64      CALLF(0x0600FAB4, u32, (u32, u32))       /* square root of the 64-bit value hi:lo */
#define sgl_tan          CALLF(FN(0x060170A4), s32, (s32))            /* 1ST's tangent (1st.c s1st_tan) */
#define sgl_mask_set     CALLF(FN(0x0600FF3E), u32, (u32, u32))
#define sgl_pal_set_b    CALLF(0x0600FEAC, void, (u32))
#define sgl_pal_set_a    CALLF(FN(0x0600CEE4), void, (u32))
#define sgl_dma_cfg      CALLF(FN(0x0600DEDC), s32, (u32, u32, u32, u32))
#define sgl_dma_copy     CALLF(FN(0x0600D4D4), void, (u32, u32, u32))
#define sgl_dma_copy_ln  CALLF(FN(0x0600D470), void, (u32, u32, u32))
#define sgl_font_1bpp    CALLF(FN(0x0600D410), void, (const u8 *, u32, volatile u16 *, u32))
#define sgl_font_4bpp    CALLF(FN(0x0600D440), void, (const u8 *, u32, volatile u16 *, u32))
#define sgl_cram_load    CALLF(FN(0x0600D770), void, (void))
#define sgl_df_init      CALLF(FN(0x0600DFB0), s32, (u32 *, u32, u32))

/* a logical shift right by a variable count (0-31) as the original does it: a test of each bit of the count */
#define SGL_SHR(x, n)  ({ u32 x_ = (x), n_ = (n);         if (n_ & 16) x_ >>= 16; if (n_ & 8) x_ >>= 8; if (n_ & 4) x_ >>= 4; if (n_ & 2) x_ >>= 2; if (n_ & 1) x_ >>= 1; x_; })

/* ---- dot product, clip tests ---- */

/* the dot product of two 3-vectors of 16.16 numbers */
ORIG(0x0600C8FC) s32 sgl_dot3(const s32 *a, const s32 *b)
{
    return SGL_DOT3(a, b);
}

/* waits until DMA channel 0 is no longer in progress; returns its control bits 0-1 */
ORIG(0x0600C90C) u32 sgl_dma_idle_wait(void)
{
    u32 v;
    do
        v = SGL_DMA_CHCR & 3;
    while (v == 1);
    return v;
}

/* the delay loop: n passes (SGL work area +172), shifting the value right each pass */
#define SGL_SHIFT_WAIT(val)  do { volatile u32 w_ = (u32)(s32)(s8)SGL_G8(172); do { (val) >>= 1; } while (--w_); } while (0)

/* the point (3 words) through the current matrix: its depth (row 3) is tested against the near limit (the work
 * area's +104 shifted by the wait count) and its screen position against the four limits (+112, +120, +122, +124,
 * +126, halfwords) widened by the half size; -1 when too near, -2 when outside, else the depth less the limit.
 * Starts the divider (limit +104 << 16) / depth for the perspective factor. */
ORIG(0x0600C91C) s32 sgl_clip_test(const s32 *p, s32 half)
{
    const s32 *m = SGL_MATRIX;
    u32 d = SGL_G32(104);
    s32 z = SGL_DOT3(p, m + 8) + m[11];
    u32 lim = d;
    s32 t, x, y, q, a, b, r, lo;
    SGL_DVDNTH = (s32)(s16)(d >> 16);
    SGL_SHIFT_WAIT(lim);
    if (z < (s32)lim)
        return -1;
    SGL_DVSR = z;
    t = z - lim;
    SGL_DVDNTL = d << 16;
    if ((u32)t > ((u32)(s32)(s16)SGL_G16(112) << 16))
        return -2;
    x = SGL_DOT3(p, m) + m[3];
    y = SGL_DOT3(p, m + 4) + m[7];
    half >>= 1;
    q = SGL_DVQ;
    a = SGL_MULFX(x, q);
    b = (s32)(((u64)(u32)half * (u32)q) >> 16);
    r = a + b;
    lo = (s32)((u32)(s32)(s16)SGL_G16(120) << 16);
    if (r < lo)
        return -2;
    r -= b;
    r -= b;
    if (r > (s32)((u32)(s32)(s16)SGL_G16(124) << 16))
        return -2;
    r = SGL_MULFX(y, q) + b;
    if (r < (s32)((u32)(s32)(s16)SGL_G16(122) << 16))
        return -2;
    r -= b;
    r -= b;
    if (r >= (s32)((u32)(s32)(s16)SGL_G16(126) << 16))
        return -2;
    return t;
}

/* the point through the current matrix to screen position: out[0], out[1] = x, y times the perspective factor
 * (the divider's quotient), the high 32 bits of the 64-bit products; returns the depth, 0 when nearer than the limit */
ORIG(0x0600C9F4) s32 sgl_project_hi(const s32 *p, s32 *out)
{
    const s32 *m = SGL_MATRIX;
    u32 d = SGL_G32(104);
    s32 z = SGL_DOT3(p, m + 8) + m[11];
    u32 lim = d;
    s32 x, y, q;
    SGL_SHIFT_WAIT(lim);
    if (z < (s32)lim)
        return 0;
    SGL_DVSR = z;
    SGL_DVDNTH = (s32)(s16)(d >> 16);
    SGL_DVDNTL = d << 16;
    y = SGL_DOT3(p, m + 4) + m[7];
    x = SGL_DOT3(p, m) + m[3];
    q = SGL_DVQ;
    out[1] = SGL_MULHI(q, y);
    out[0] = SGL_MULHI(q, x);
    return z;
}

/* the same with the middle 32 bits of the products (16.16 results) */
ORIG(0x0600CA84) s32 sgl_project_fx(const s32 *p, s32 *out)
{
    const s32 *m = SGL_MATRIX;
    u32 d = SGL_G32(104);
    s32 z = SGL_DOT3(p, m + 8) + m[11];
    u32 lim = d;
    s32 x, y, q;
    SGL_SHIFT_WAIT(lim);
    if (z < (s32)lim)
        return 0;
    SGL_DVSR = z;
    SGL_DVDNTH = (s32)(s16)(d >> 16);
    SGL_DVDNTL = d << 16;
    y = SGL_DOT3(p, m + 4) + m[7];
    x = SGL_DOT3(p, m) + m[3];
    q = SGL_DVQ;
    out[1] = SGL_MULFX(q, y);
    out[0] = SGL_MULFX(q, x);
    return z;
}

/* stores the value halved (arithmetic) at work area +408 and returns it */
ORIG(0x0600CB1C) s32 sgl_set_half_408(s32 a)
{
    s32 v = a >> 1;
    SGL_G32(408) = v;
    return v;
}

/* one byte of the table at work area +400 */
ORIG(0x0600CB28) void sgl_poke_400(u32 i, u32 v)
{
    *(volatile u8 *)(0x060FFD90 + i) = v;
}

/* the powers of ten (10000, 1000, 100, 10) at 0x0600CC04 and the five fraction tables of eight halfwords after
 * (decimal parts of 1/65536 steps, 0x0600CC0C-0x0600CC5B), the rounding constant 0xC350 at 0x0600CC5C */
KEEP(0x0600CC04)

/* the 16.16 number as text cells in 12 halfwords: the integer part right-aligned in 6 (the sign cell before the first
 * digit, cleared cells before it), the point in the 7th, five fraction digits (cleared after the last non-zero
 * one). A cell is the character code (digit * 2 + 0x60, plus the work area's byte +33 as its high byte). */
ORIG(0x0600CB34) void sgl_num_to_cells(s32 v, u16 *out)
{
    const u16 *pw = (const u16 *)0x0600CC04;
    const u16 *tb = (const u16 *)0x0600CC0C;
    u32 g = (u32)(s32)(s8)SGL_G8(33) << 8;
    u32 hdr = g, base = g + 96, r3 = 0, r6, f, acc, w, c, n;
    u16 *p, *q;
    s32 i;
    if (v < 0) {
        v = -v;
        hdr |= 90;
    }
    r6 = (u32)v >> 16;
    f = (u32)v & 0xFFFF;
    for (i = 0; i < 4; i++) {
        w = pw[i];
        c = 0;
        while (r6 >= w) {
            r6 -= w;
            c++;
        }
        r3 = (r3 << 4) + c;
    }
    p = out + 6;
    *--p = base + 2 * r6;
    for (n = 4; n != 0 && r3 != 0; n--) {
        *--p = base + 2 * (r3 & 15);
        r3 >>= 4;
    }
    *--p = hdr;
    for (; n != 0; n--)
        *--p = 0;
    out[6] = base - 4;
    acc = (f & 0x8000) ? 50000 : 0;
    for (i = 0; i < 5; i++) {
        acc += tb[i * 8 + (f & 7)];
        f >>= 3;
    }
    q = out + 7;
    for (n = 4; n != 0; n--) {
        w = pw[4 - n];
        c = 0;
        while (acc >= w) {
            acc -= w;
            c++;
        }
        *q++ = base + 2 * c;
        if (acc == 0) {
            for (; n != 0; n--)
                *q++ = 0;
            return;
        }
    }
    *q = base - 2 + 2 * acc;
}

/* loads the current matrix (3 rows of 4) from 12 words given as 4 columns of 3 */
ORIG(0x0600CC60) void sgl_matrix_set_cols(const s32 *s)
{
    s32 *m = SGL_MATRIX;
    s32 i;
    for (i = 0; i < 4; i++) {
        m[i] = s[0];
        m[4 + i] = s[1];
        m[8 + i] = s[2];
        s += 3;
    }
}

/* the slave's queue (pointer at work area +72): puts a command 12 and the absolute value, tells the slave (a halfword
 * to 0x21000000), keeps the value at +104, writes its high half (halved if +176 bit 3 is set) into four halfwords */
#define SGL_Q_FINISH(q, a) do { \
        u32 v_ = (a), h_; \
        SGL_G32(72) = (u32)((q) + 2); \
        MEM16(0x21000000) = (u16)(u32)((q) + 2); \
        SGL_G32(104) = v_; \
        if (SGL_G8(176) & 8) v_ >>= 1; \
        h_ = v_ >> 16; \
        MEM16(0x060FFE54) = h_; MEM16(0x060FFE5C) = h_; MEM16(0x060FFEBC) = h_; MEM16(0x060FFEC4) = h_; } while (0)

ORIG(0x0600CC7C) void sgl_queue_cmd12(s32 a)
{
    u32 *q = (u32 *)SGL_G32(72);
    if (a < 0)
        a = -a;
    q[0] = 12;
    q[1] = a;
    SGL_Q_FINISH(q, a);
}

/* four window values packed in pairs (doubled when work area +192 bit 1 is clear) at +384, +388; +408 cleared */
ORIG(0x0600CCB8) s32 sgl_window_a(u32 a, u32 b, u32 c, u32 d)
{
    if (!(SGL_G16(192) & 2)) {
        a <<= 1;
        c <<= 1;
    }
    SGL_G32(384) = (a << 16) | (b & 0xFFFF);
    SGL_G32(388) = (c << 16) | (d & 0xFFFF);
    SGL_G32(408) = 0;
    return 0;
}

/* the same for the second window: +392, +396, +412 */
ORIG(0x0600CCD4) s32 sgl_window_b(u32 a, u32 b, u32 c, u32 d)
{
    if (!(SGL_G16(192) & 2)) {
        a <<= 1;
        c <<= 1;
    }
    SGL_G32(392) = (a << 16) | (b & 0xFFFF);
    SGL_G32(396) = (c << 16) | (d & 0xFFFF);
    SGL_G32(412) = 0;
    return 0;
}

/* the slave command 12 with the distance from 1ST's tangent function: the divider's (+128 halfword << 15) / |tan(a/2)|
 * is the value; queued as for sgl_queue_cmd12 */
ORIG(0x0600CCF0) void sgl_queue_cmd12_div(s32 a)
{
    s32 d = sgl_tan(a >> 1);
    u32 r, qv;
    u32 *q;
    if (d < 0)
        d = -d;
    r = (u32)((s32)(s16)SGL_G16(128) << 16) >> 1;
    SGL_DVSR = d;
    SGL_DVDNTH = (s32)(s16)(r >> 16);
    SGL_DVDNTL = r << 16;
    q = (u32 *)SGL_G32(72);
    q[0] = 12;
    qv = SGL_DVQ;
    q[1] = qv;
    SGL_Q_FINISH(q, qv);
}

/* stores the byte at +224, returns the argument */
ORIG(0x0600CD5C) u32 sgl_set_224(u32 a)
{
    SGL_G8(224) = a;
    return a;
}

/* the unit normal of the triangle a, b, c (3 words each): the cross product of b - a and c - b scaled down by 2^24,
 * divided by its length (64-bit divides, 16.16 results) into out[0..2]; returns the last component */
ORIG(0x0600CD64) s32 sgl_triangle_normal(const s32 *a, const s32 *b, const s32 *c, s32 *out)
{
    s32 nx = (s32)(((s64)(s32)(b[1] - a[1]) * (s32)(c[2] - b[2]) - (s64)(s32)(b[2] - a[2]) * (s32)(c[1] - b[1])) >> 24);
    s32 ny = (s32)(((s64)(s32)(b[2] - a[2]) * (s32)(c[0] - b[0]) - (s64)(s32)(b[0] - a[0]) * (s32)(c[2] - b[2])) >> 24);
    s32 nz = (s32)(((s64)(s32)(b[0] - a[0]) * (s32)(c[1] - b[1]) - (s64)(s32)(b[1] - a[1]) * (s32)(c[0] - b[0])) >> 24);
    u64 s = (u64)((s64)nx * nx) + (u64)((s64)ny * ny) + (u64)((s64)nz * nz);
    u32 len = sgl_isqrt64((u32)(s >> 32), (u32)s);
    s32 q;
    SGL_DVSR = len;
    SGL_DVDNTH = (s32)(s16)((u32)nx >> 16);
    SGL_DVDNTL = (u32)nx << 16;
    q = SGL_DVQ;
    SGL_DVSR = len;
    SGL_DVDNTH = (s32)(s16)((u32)ny >> 16);
    SGL_DVDNTL = (u32)ny << 16;
    out[0] = q;
    q = SGL_DVQ;
    SGL_DVSR = len;
    SGL_DVDNTH = (s32)(s16)((u32)nz >> 16);
    SGL_DVDNTL = (u32)nz << 16;
    out[1] = q;
    q = SGL_DVQ;
    out[2] = q;
    return q;
}

/* 8 halfwords at 0x060FFD10 (+16 for the first variant) from 16 bytes: two bytes make a halfword (the second in the
 * high byte), each scaled down by 2 bits when work area +234 bit 0 is clear and by 1 more when +248 bit 15 is clear */
#define SGL_PAL_COPY(src, dst) do { \
        u32 f_ = ((SGL_G8(234) & 1) << 1) | (SGL_G16(248) >> 15); \
        const u8 *s_ = (src); \
        u16 *d_ = (dst); \
        s32 i_; \
        for (i_ = 8; i_ != 0; i_--) { \
            u32 x_ = s_[0], y_ = s_[1]; \
            s_ += 2; \
            if (!(f_ & 2)) { x_ >>= 2; y_ >>= 2; } \
            if (!(f_ & 1)) { x_ >>= 1; y_ >>= 1; } \
            *d_++ = x_ | (y_ << 8); \
        } } while (0)

/* a signed first byte (shifted up 11 bits) sent to the palette set-up at 0x0600CEE4, then the 16 bytes copied to
 * 0x060FFD20 */
ORIG(0x0600CE6C) void sgl_pal_load_a(const s8 *p)
{
    sgl_pal_set_a((u32)((s32)p[0] << 11));
    SGL_PAL_COPY((const u8 *)p, (u16 *)(0x060FFD10 + 16));
}

/* the same with an unsigned first byte and the palette set-up at 0x0600FEAC; copied to 0x060FFD10 */
ORIG(0x0600CE84) void sgl_pal_load_b(const u8 *p)
{
    sgl_pal_set_b((u32)p[0] << 11);
    SGL_PAL_COPY(p, (u16 *)0x060FFD10);
}

/* a halfword at +376 */
ORIG(0x0600CEDC) u32 sgl_set_376(u32 a)
{
    SGL_G16(376) = a;
    return a;
}

/* the palette set-up: the value kept at +528, the mask routine told, then the bit counts from the work area's flags
 * (+248 bit 15, +234 bit 8) pick shifts: 3 bits of the value into the high nibble of +255, 6 bits into 8 halfwords at +288 */
ORIG(0x0600CEE4) void sgl_pal_set_a_impl(u32 v)
{
    u32 r3 = 11, s, t;
    s32 i;
    SGL_G32(528) = v;
    sgl_mask_set(v, 2);
    if (!(SGL_G16(248) & 0x8000))
        r3 += 1;
    if (!((SGL_G16(234) >> 8) & 1))
        r3 += 2;
    s = r3 + 6;
    SGL_G8(255) = (SGL_G8(255) & 15) | ((SGL_SHR(v, s) & 7) << 4);
    t = SGL_SHR(v, r3) & 63;
    t = (t << 8) | t;
    for (i = 0; i < 8; i++)
        SGL_G16(288 + 2 * i) = t;
}

/* two flag fields: +232 keeps its mask 0xFF81 or'd with a and b, +508 gets c, +253 low nibble gets c bits 17-20 */
ORIG(0x0600CF84) void sgl_flags_a(u32 a, u32 b, u32 c)
{
    SGL_G16(232) = (SGL_G16(232) & 0xFF81) | a | b;
    SGL_G32(508) = c;
    SGL_G8(253) = (SGL_G8(253) & 0xF0) | ((c >> 17) & 15);
}

/* the same on the byte at +234, +524 and the halfword +254 */
ORIG(0x0600CFA8) void sgl_flags_b(u32 a, u32 b, u32 c)
{
    SGL_G8(234) = (SGL_G8(234) & 0x81) | a | b;
    SGL_G32(524) = c;
    SGL_G16(254) = c >> 17;
}

/* the box test for a point at the matrix's translation (row values 3, 7, 11): as sgl_clip_test with the half size
 * halved and the divider started first; -1 too near, -2 outside, else the depth */
ORIG(0x0600CFC0) s32 sgl_clip_test_origin(s32 half)
{
    const s32 *m = SGL_MATRIX;
    u32 d = SGL_G32(104);
    s32 z = m[11];
    u32 lim = d;
    s32 q, a, b, c, r;
    half >>= 1;
    SGL_DVSR = z;
    SGL_DVDNTH = (s32)(s16)(d >> 16);
    SGL_DVDNTL = d << 16;
    SGL_SHIFT_WAIT(lim);
    if (z < (s32)lim)
        return -1;
    if ((u32)(z - lim) > ((u32)(s32)(s16)SGL_G16(112) << 16))
        return -2;
    q = SGL_DVQ;
    a = SGL_MULHI(half, q);
    b = SGL_MULHI(m[3], q);
    r = b - a;
    if (r > (s32)(s16)SGL_G16(124))
        return -2;
    r += a + a;
    if ((s32)(s16)SGL_G16(120) > r)
        return -2;
    c = SGL_MULHI(m[7], q);
    r = c - a;
    if (r > (s32)(s16)SGL_G16(126))
        return -2;
    r += a + a;
    if ((s32)(s16)SGL_G16(122) > r)
        return -2;
    return z;
}

/* two spheres (centre of 3 words, radius): -1 when apart, else the square root of the difference of the squared
 * radius sum and the squared distance (64-bit) */
ORIG(0x0600D04C) s32 sgl_sphere_gap(const s32 *p, s32 ra, const s32 *q, s32 rb)
{
    s32 sum = ra + rb;
    s32 dx = q[0] - p[0], dy = q[1] - p[1], dz = q[2] - p[2];
    u64 s2 = (u64)((s64)sum * sum);
    u64 d2 = (u64)((s64)dz * dz) + (u64)((s64)dx * dx) + (u64)((s64)dy * dy);
    u64 g;
    if (s2 < d2)
        return -1;
    g = s2 - d2;
    return sgl_isqrt64((u32)(g >> 32), (u32)g);
}

/* does nothing */
ORIG(0x0600D090) void sgl_empty_d090(void)
{
}

/* 2 when a transfer state allows (byte +184: state 1 checks +185 and the DMA control, else +187), else 0 */
ORIG(0x0600D094) s32 sgl_xfer_ready_a(void)
{
    u32 b;
    if (SGL_G8(184) == 1) {
        b = SGL_G8(185);
        if (!(b & 16) || (b & 4))
            return 0;
        if (SGL_DMA_CHCR & 2)
            return 0;
        return 2;
    }
    b = SGL_G8(187);
    if (!(b & 16) || (b & 4))
        return 0;
    return 2;
}

/* the DMA set-up (0x0600DEDC) with the arguments swapped, count << 4 and size class 21 */
ORIG(0x0600D0C8) s32 sgl_dma_cfg_a(u32 a, u32 b, u32 c)
{
    return sgl_dma_cfg(b, a, c << 4, 21);
}

/* 2 when +185 bit 4 is set and the DMA's complete bit is clear, else 0 */
ORIG(0x0600D0DC) s32 sgl_xfer_ready_b(void)
{
    if ((SGL_G8(185) & 16) && !(SGL_DMA_CHCR & 2))
        return 2;
    return 0;
}

/* the same with count << 2 and size class 14 */
ORIG(0x0600D0F4) s32 sgl_dma_cfg_b(u32 a, u32 b, u32 c)
{
    return sgl_dma_cfg(b, a, c << 2, 14);
}

/* one byte of the table at 0x060FFD5A */
ORIG(0x0600D108) void sgl_poke_d5a(u32 i, u32 v)
{
    *(volatile u8 *)(0x060FFD5A + i) = v;
}

/* the argument halved into the word at GBR+352 (and returned); the next two the same for +356 and +348 (26 Nov
 * 2026: in C; 8-byte slots, which a packed build's bra reaches where GCC's code is longer) */
ORIG(0x0600D114) u32 sgl_half_g352(u32 v)
{
    v >>= 1;
    SGL_G32(352) = v;
    return v;
}
ENTRY(0x0600D11C)
ORIG(0x0600D11C) u32 sgl_half_g356(u32 v)
{
    v >>= 1;
    SGL_G32(356) = v;
    return v;
}
ENTRY(0x0600D124)
ORIG(0x0600D124) u32 sgl_half_g348(u32 v)
{
    v >>= 1;
    SGL_G32(348) = v;
    return v;
}

/* eight decimal digits in a word (two per byte, first byte high) to the number */
ORIG(0x0600D12C) u32 sgl_bcd_to_bin(u32 v)
{
    u32 acc = 0, b;
    s32 i;
    for (i = 0; i < 4; i++) {
        b = v >> 24;
        v <<= 8;
        acc = acc * 10 + (b >> 4);
        acc = acc * 10 + (b & 15);
    }
    return acc;
}

/* the identity (1.0 on the diagonal) in the given matrix, or in the current one when none is given (the given one
 * gets its ones in the first column of each row: the original's layout) */
ORIG(0x0600D160) void sgl_matrix_identity(s32 *m)
{
    if (m != 0) {
        m[0] = 0x10000;
        m[4] = 0x10000;
        m[8] = 0x10000;
        m[1] = 0;
        m[2] = 0;
        m[3] = 0;
        m[5] = 0;
        m[6] = 0;
        m[7] = 0;
    } else {
        m = SGL_MATRIX;
        m[0] = 0x10000;
        m[5] = 0x10000;
        m[10] = 0x10000;
        m[4] = 0;
        m[8] = 0;
        m[1] = 0;
        m[9] = 0;
        m[2] = 0;
        m[6] = 0;
    }
}

/* the current matrix's translation (words 3, 7, 11) to three words */
ORIG(0x0600D198) void sgl_matrix_get_pos(s32 *out)
{
    const s32 *m = SGL_MATRIX;
    out[0] = m[3];
    out[1] = m[7];
    out[2] = m[11];
}

/* the video chip's RAM control field (bits 12-13 of +206 and of the register at 0x25F8000E) */
ORIG(0x0600D1A8) u32 sgl_vdp2_ramctl(u32 v)
{
    u32 r = ((u32)(s32)(s16)SGL_G16(206) & 0xFFFFCFFF) | (v << 12);
    SGL_G16(206) = r;
    MEM16(0x25F8000E) = r;
    return r;
}

/* four words to the shadow copy at 0x060FFCD0 and the video chip's registers at 0x25F80010 */
ORIG(0x0600D1C8) void sgl_vdp2_regs4(u32 a, u32 b, u32 c, u32 d)
{
    volatile u32 *s = (volatile u32 *)0x060FFCD0;
    volatile u32 *r = (volatile u32 *)0x25F80010;
    s[0] = a;
    s[1] = b;
    s[2] = c;
    s[3] = d;
    r[0] = a;
    r[1] = b;
    r[2] = c;
    r[3] = d;
}

/* the low two bits of the byte at +206 */
ORIG(0x0600D1E8) void sgl_set_206_low(u32 a)
{
    SGL_G8(206) = (SGL_G8(206) & 0xFC) | a;
}

/* the cubic curve through four points (3 words each; the second and third are control points) at t (16.16): the
 * Bernstein weights u^3, 3u^2 t, t^3, 3 t^2 u (u = 1 - t) on a, b, d, c; the three results to out */
ORIG(0x0600D1F4) void sgl_bezier(const s32 *a, const s32 *b, const s32 *c, const s32 *d, s32 t, s32 *out)
{
    s32 u = 0x10000 - t;
    s32 t2 = SGL_MULFX(t, t);
    s32 t3 = SGL_MULFX(t, t2);
    s32 u2 = SGL_MULFX(u, u);
    s32 u3 = SGL_MULFX(u, u2);
    s32 w1 = SGL_MULFX(t, u2 + u2 + u2);
    s32 w3 = SGL_MULFX(u, t2 + t2 + t2);
    s32 k;
    for (k = 0; k < 3; k++)
        out[k] = (s32)(((u64)((s64)u3 * a[k]) + (u64)((s64)w1 * b[k]) + (u64)((s64)t3 * d[k]) + (u64)((s64)w3 * c[k])) >> 16);
}

/* the callback at +20: the given function, or the empty one at 0x0600D294 when none */
KEEP(0x0600D294)
ORIG(0x0600D288) void sgl_set_callback(u32 f)
{
    SGL_G32(20) = f != 0 ? f : 0x0600D294;
}

/* a text string to cells: each character * 2 plus the high byte from +33, until the zero byte */
ORIG(0x0600D298) void sgl_text_to_cells(const u8 *s, u16 *out)
{
    u32 g = (u32)(s32)(s8)SGL_G8(33) << 8;
    u32 c;
    while ((c = *s++) != 0)
        *out++ = (c << 1) | g;
}

/* the number in hexadecimal as 8 cells (right-aligned, cleared cells in front of the first digit), a digit as
 * (digit + 7 for A-F) * 2 + 0x60 plus the high byte from +33 */
ORIG(0x0600D2B4) void sgl_hex_to_cells(u32 v, u16 *out)
{
    u32 base = ((u32)(s32)(s8)SGL_G8(33) << 8) + 96;
    u32 n = 8, d;
    u16 *p = out + 8;
    do {
        d = v & 15;
        if (d >= 10)
            d += 7;
        *--p = base + 2 * d;
        v >>= 4;
        n--;
    } while (v != 0 && n != 0);
    if (n != 0) {
        do
            *--p = 0;
        while (--n != 0);
    }
}

/* the video chip's set-up for a mode (0-31): the screen size table entry to +128, the register images copied by DMA
 * to the registers and the work area, the video RAM cleared, the 8x8 fonts expanded into it and copied, the colour
 * RAM loaded */
ORIG(0x0600D2F0) void sgl_vdp2_init(u32 mode)
{
    u32 idx = mode & 31;
    SGL_G8(176) = (SGL_G8(176) & 0x80) | idx;
    SGL_G32(128) = *(const u32 *)(0x0600D550 + idx * 4);
    sgl_dma_copy(0x0600D650, 0x060FFCC0, 0x90);
    sgl_dma_copy_ln(0x0600D5F0, 0x060FFE1C, 48);
    sgl_dma_copy_ln(0x0600D5F0, 0x060FFE1C + 104, 48);
    SGL_G32(532) = 0x25E3FF00;
    SGL_G32(480) = 0x060FFE1C;
    SGL_G8(193) = *(const s8 *)(0x0600D5D0 + idx);
    if (idx & 8)
        SGL_G16(416) = 12;
    sgl_dma_copy(0x060FFCC0, 0x25F80000, 0x90);
    SGL_DMA_WAIT();
    SGL_DMA_WAIT();
    SGL_DMA_START(0x0600D544, 0x25E00000, 0x40000, 0x4601);
    SGL_DMA_WAIT();
    SGL_G32(484) = 0x25E60000;
    SGL_G32(488) = 0x25E60000;
    sgl_font_1bpp((const u8 *)0x0600D7A8, 128, (volatile u16 *)0x25E60000, 0);
    sgl_font_4bpp((const u8 *)0x0600DBC0, 24, (volatile u16 *)(0x25E60000 + 128 * 64), 0);
    sgl_font_1bpp((const u8 *)0x0600DBA8, 3, (volatile u16 *)0x25E63F40, 0);
    SGL_G32(500) = 0x25E00000;
    SGL_G32(504) = 0x25E00000;
    SGL_DMA_WAIT();
    SGL_DMA_START(0x25E60000, 0x25E00000, 0x980, 0x5A01);
    SGL_G32(508) = 0x25E76000;
    SGL_G32(512) = 0x25E78000;
    SGL_G32(524) = 0x25E40000;
    SGL_G32(528) = 0x25E60000;
    SGL_G32(748) = 0;
    SGL_G32(752) = 0;
    SGL_G32(756) = 0;
    SGL_G32(760) = 0;
    SGL_G8(33) = 0;
    MEM16(0x25E3FFFE) = 0;
    sgl_cram_load();
    SGL_G16(192) = (u32)(s32)(s16)SGL_G16(192) | 0xFFFF8000;
}

/* the font expansion for 1 bit a pixel: n tiles of 8 bytes; each byte becomes 4 halfwords (2 pixels each, the bit
 * plus c in each byte) */
ORIG(0x0600D410) void sgl_font_1bpp_impl(const u8 *s, u32 n, volatile u16 *d, u32 c)
{
    u32 b, row, k;
    c &= 0xFF;
    do {
        for (row = 8; row != 0; row--) {
            b = *s++;
            for (k = 4; k != 0; k--) {
                *d++ = (((b >> 7) & 1) + c) * 256 + ((b >> 6) & 1) + c;
                b <<= 2;
            }
        }
    } while (--n != 0);
}

/* the expansion for 4 bits a pixel: n tiles of 32 bytes, each byte one halfword (high nibble in the high byte) plus
 * c in both bytes */
ORIG(0x0600D440) void sgl_font_4bpp_impl(const u8 *s, u32 n, volatile u16 *d, u32 c)
{
    u32 b, row, k;
    c &= 0xFF;
    c |= c << 8;
    do {
        for (row = 8; row != 0; row--) {
            for (k = 4; k != 0; k--) {
                b = *s++;
                *d++ = (((b >> 4) << 8) | (b & 15)) + c;
            }
        }
    } while (--n != 0);
}

/* a DMA copy (control 0x5601) waiting for the last one; then the two display offsets: the work area word +128 halved
 * gives (256 - high half) << 16 and (256 - low half) << 16 at dst[0] and dst[1], and 0x01000100 / 256 into the
 * words and halfwords at +52, +56, +60, +64 */
ORIG(0x0600D470) void sgl_dma_copy_ln_impl(u32 src, u32 *dst, u32 cnt)
{
    u32 r1;
    SGL_DMA_WAIT();
    SGL_DMA_START(src, (u32)dst, cnt, 0x5601);
    SGL_DMA_WAIT();
    r1 = SGL_G32(128) >> 1;
    dst[13] = 0x01000100;
    dst[15] = 0x01000100;
    *(u16 *)((u8 *)dst + 56) = 256;
    *(u16 *)((u8 *)dst + 64) = 256;
    dst[1] = (256 - r1) << 16;
    dst[0] = (256 - (r1 >> 16)) << 16;
}

/* the data from here to 0x0600D500 is the code's literals, and from there to the end of the font data (0x0600DEC0)
 * tables: sizes at 0x0600D550, the register images, the clear source, fonts */
KEEP(0x0600D500)

/* a DMA copy (control 0x5601) after the last one finished, not waiting for its own end */
ORIG(0x0600D4D4) void sgl_dma_copy_impl(u32 src, u32 dst, u32 cnt)
{
    SGL_DMA_WAIT();
    SGL_DMA_START(src, dst, cnt, 0x5601);
}

/* the 8 words at 0x0600D788 to the video chip's colour RAM start (0x25F00000) */
KEEP(0x0600D788)
ORIG(0x0600D770) void sgl_cram_load_impl(void)
{
    const u32 *s = (const u32 *)0x0600D788;
    volatile u32 *d = (volatile u32 *)0x25F00000;
    s32 i;
    for (i = 0; i < 8; i++)
        d[i] = s[i];
}

/* bits the halfword at +224 gets set by the low half of the argument and cleared by the high half */
ORIG(0x0600DEC0) void sgl_set_224w(u32 a)
{
    SGL_G16(224) = (((u32)(s32)(s16)SGL_G16(224) | a) & ~(a >> 16));
}

/* the halfword a stored at address r4 (a video chip register) and the address halved at +364 */
ORIG(0x0600DED0) void sgl_poke16_364(u32 addr, u32 v)
{
    MEM16(addr) = v;
    SGL_G32(364) = addr >> 1;
}

/* the sizes of the DMA control words by the size class at 0x0600DF50 (22 halfwords) */
KEEP(0x0600DF50)

/* sets up DMA channel 0 for a copy: the size class sel (0-21; others give 0) picks the control word and the address
 * mask (classes 7-13 round to 2 bytes and halve the count, 14-21 to 4 bytes and quarter it); waits for the last
 * transfer, programs source, destination, count, control, starts it, notes it in +185 and purges the cache when the
 * destination is cached; returns 1 */
ORIG(0x0600DEDC) s32 sgl_dma_cfg_impl(u32 src, u32 dst, u32 cnt, u32 sel)
{
    u32 mask = ~0u;
    u32 ctl;
    if (sel >= 22)
        return 0;
    if ((s32)sel >= 7) {
        mask = ~1u;
        cnt >>= 1;
        if ((s32)sel >= 14) {
            cnt >>= 1;
            mask = ~3u;
        }
    }
    ctl = (u32)(s32)((const s16 *)0x0600DF50)[sel];
    src &= mask;
    dst &= mask;
    SGL_DMA_WAIT();
    (void)SGL_DMA_OR;
    SGL_DMA_CHCR = 0;
    SGL_DMA_RS = 0;
    SGL_DMA_SAR = src;
    SGL_DMA_DAR = dst;
    SGL_DMA_TCR = cnt;
    SGL_DMA_CHCR = ctl;
    SGL_G8(185) = 16;
    SGL_DMA_OR = 9;
    if (dst < 0x20000000)
        SGL_CACHE_CR = 17;
    return 1;
}

/* sets the +532 and +380 values and clears two work records at 0x060FFE1C and 0x060FFE84 */
ORIG(0x0600DF7C) void sgl_work_reset(u32 a)
{
    u32 r2, r3;
    SGL_G32(532) = a;
    SGL_G32(380) = a >> 1;
    r2 = SGL_G32(128) >> 1;
    r3 = SGL_G32(104);
    SGL_G32(480) = 0x060FFE1C;
    sgl_df_init((u32 *)0x060FFE1C, r2, r3);
    sgl_df_init((u32 *)0x060FFE84, r2, r3);
}

/* a work record (words at 0x060FFE1C...): clears, sets the one entries (1.0), r2 into words 13 and 15 and r3's high
 * half into halfwords at +56 and +64. The original takes the record's address in the GBR register (r0) and the
 * values in r2, r3: its only callers are in sgl_work_reset, which is C here. */
ORIG(0x0600DFB0) s32 sgl_work_record_init(u32 *rec, u32 r2, u32 r3)
{
    rec[0] = 0;
    rec[1] = 0;
    rec[2] = 0;
    rec[3] = 0;
    rec[6] = 0;
    rec[8] = 0;
    rec[9] = 0;
    rec[10] = 0;
    rec[12] = 0;
    rec[17] = 0;
    rec[18] = 0;
    rec[4] = 0x10000;
    rec[5] = 0x10000;
    rec[7] = 0x10000;
    rec[11] = 0x10000;
    rec[19] = 0x10000;
    rec[20] = 0x10000;
    rec[13] = r2;
    rec[15] = r2;
    *(u16 *)((u8 *)rec + 56) = r3 >> 16;
    *(u16 *)((u8 *)rec + 64) = r3 >> 16;
    *(u16 *)((u8 *)rec + 100) = 0;
    return 0;
}

/* the reciprocal table at t: 16386 words of 0xFF000000, then 16382 words of 2^32 / (0x200 * (i + 2)) (the divider's
 * quotient) in the low 23 bits and a falling exponent byte in the high ones */
#if OPT_COMBAT_FAST_LOAD
/* OPT_COMBAT_FAST_LOAD: the same 32,768 words without 13,483 of the divisions. The word for k = i + 2 is q = floor(2^23 / k) (the divider's 2^32 / (0x200 k)),
 * and 2^23 = q k + r with 0 <= r < k carries from k to k + 1 with one subtraction: r - q >= 0 keeps q, a negative one takes q - 1 and adds k + 1 (a
 * loop, which is one pass from k = 2,896 up, where q <= k + 1). The first 2,899 words still come from the divider (q is large there), the rest from
 * the carry; the exponent bytes and the 0xFF000000 words are stored as before, the latter 8 to a pass. */
ORIG(0x0600DFEC) void sgl_recip_table(u32 *t)
{
    u32 *p = t;
    u32 e = 0x7F000000, v, q = 0, r;
    s32 i, k, c;
    SGL_G32(536) = (u32)t;
    for (i = 0x800; i != 0; i--) {
        p[0] = 0xFF000000;
        p[1] = 0xFF000000;
        p[2] = 0xFF000000;
        p[3] = 0xFF000000;
        p[4] = 0xFF000000;
        p[5] = 0xFF000000;
        p[6] = 0xFF000000;
        p[7] = 0xFF000000;
        p += 8;
    }
    p[0] = 0xFF000000;
    p[1] = 0xFF000000;
    p += 2;
    for (k = 2; k <= 2900; k++) {
        SGL_DVSR = (u32)k << 9;
        SGL_DVDNTH = 1;
        SGL_DVDNTL = 0;
        q = SGL_DVQ;
        v = q & 0x7FFFFF;
        if (!(0x200000 > (s32)e)) {
            e -= 0x200000;
            v |= e & 0x7F000000;
        }
        *p++ = v;
    }
    r = 0x800000 - q * 2900;
    for (k = 2901; k <= 0x3FFF; k++) {
        c = (s32)(r - q);
        if (c < 0) {
            do {
                q--;
                c += k;
            } while (c < 0);
        }
        r = (u32)c;
        v = q;
        if (!(0x200000 > (s32)e)) {
            e -= 0x200000;
            v |= e & 0x7F000000;
        }
        *p++ = v;
    }
}
#else
ORIG(0x0600DFEC) void sgl_recip_table(u32 *t)
{
    u32 *p = t;
    u32 r7 = 0x200, e = 0x7F000000, v;
    s32 i;
    SGL_G32(536) = (u32)t;
    for (i = 0x4002; i != 0; i--)
        *p++ = 0xFF000000;
    for (i = 0x3FFE; i != 0; i--) {
        r7 += 0x200;
        SGL_DVSR = r7;
        SGL_DVDNTH = 1;
        SGL_DVDNTL = 0;
        v = SGL_DVQ & 0x7FFFFF;
        if (!(0x200000 > (s32)e)) {
            e -= 0x200000;
            v |= e & 0x7F000000;
        }
        *p++ = v;
    }
}
#endif

/* bits 2-3 of the byte at +250 */
ORIG(0x0600E06C) void sgl_set_250_mid(u32 a)
{
    SGL_G8(250) = (SGL_G8(250) & 0xF3) | (a << 2);
}

/* the window scroll values, first set: +372 low byte, a register image at 0x060FFE80, the value at +636, its fields
 * into +374 and +624, the one-bit fields of +206 cleared; with bit 5 of b the mask routine is told */
ORIG(0x0600E078) u32 sgl_scroll_a(u32 a, u32 b)
{
    u32 t, r;
    s32 k;
    SGL_G16(372) = (SGL_G16(372) & 0xFF00) | b;
    MEM16(0x060FFE80) = b;
    SGL_G32(636) = a;
    t = a >> 1;
    if (!(b & 2))
        t >>= 1;
    SGL_G16(374) = (SGL_G16(374) & 0xFF00) | ((t >> 16) & 7);
    SGL_G32(624) = t << 16;
    r = (u32)(s32)(s16)SGL_G16(206);
    for (k = 0; k < 8; k += 2)
        if ((r & (3 << k)) == (1u << k))
            r &= ~(3u << k);
    SGL_G16(206) = r;
    if (b & 32)
        return sgl_mask_set(a, 1);
    return 32;
}

/* bits 6-7 of the byte at +250 from the argument's low bits */
ORIG(0x0600E0EC) void sgl_set_250_top(u32 a)
{
    SGL_G8(250) = (SGL_G8(250) & 0x3F) | ((a << 8) >> 2);
}

/* the same as sgl_scroll_a on the high bytes: +372, the register image 0x060FFEE8, the value at 0x060FFEE4, +374, +728 */
ORIG(0x0600E0FC) u32 sgl_scroll_b(u32 a, u32 b)
{
    u32 t;
    SGL_G16(372) = (SGL_G16(372) & 0xFF) | (b << 8);
    MEM16(0x060FFEE8) = b;
    MEM32(0x060FFEE4) = a;
    t = a >> 1;
    if (!(b & 2))
        t >>= 1;
    SGL_G16(374) = (SGL_G16(374) & 0xFF) | (((t >> 16) & 7) << 8);
    SGL_G32(728) = t << 16;
    if (b & 32)
        return sgl_mask_set(a, 1);
    return 32;
}
