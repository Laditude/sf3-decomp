/* 1ST (S3 V1.001): the graphics library, part 4 (0x0600E158-0x0600EFA7): the shadow copies of the video registers
 * (colour and window set-ups kept in the work area and merged into register images), the projection window, the
 * frame's synch with the slave CPU, the random number, the digit conversions and the matrix helpers (10 Nov 2026).
 * Mostly assembly in the original. Not in C (left, see the report): the polygon-command handlers 0x0600E984,
 * 0x0600EB22, 0x0600EB88 and their shared start 0x0600EAC4: the command loop at 0x06015808 reads r4 after the call
 * (the handlers return the new read pointer in r4 and 0x0600EAC4 returns through its caller's frame). C for the PC only:
 * 1st_sgl7.c. */
#include "sf3.h"
#include "1st_sgl.h"

/* starts inside the batch's slots that the lists miss: the BCD angle (called by 1ST's C), the first command handler
 * (left), two small helpers after the last handler */
ENTRY(0x0600E950)
ENTRY(0x0600E984)
ENTRY(0x0600EF3C)
ENTRY(0x0600EF68)

/* data the code reads or rewrites in the original's code area: the digit divisors after sgl_to_bcd, and the 16 bytes
 * of variables after the last helper (sgl_gouraud_set writes them; other code points at them) */
KEEP(0x0600E8D4)
KEEP(0x0600EF98)

/* the bit pairs of the two 16-bit halves of the work area's tables (see the functions) */
#define SGL4_TAB(o)    (*(u32 *)(0x060FFDE0 + (o)))     /* the table of 32-bit colour words */
#define SGL4_REG(o)    (*(u16 *)(0x060FFCC0 + (o)))     /* the register images */
#define SGL4_QUEUE     SGL_G32(72)                      /* write pointer of the command queue shared with the slave */
#define SGL4_SLAVE_GO  MEM16(0x21000000)                /* a write here wakes the slave CPU */
#define SGL4_XTR(m, n) ((((u32)(m)) << 16) | (((u32)(n)) >> 16))   /* xtrct m,n */
#define SGL4_SWPW(x)   ((((u32)(x)) << 16) | (((u32)(x)) >> 16))   /* swap.w */

/* x shifted by n (0-31) in the original's steps of 16, 8, 4, 2, 1 (a variable shift would call a helper) */
#define SGL4_SHR(x, n) do { if ((n) & 16) (x) >>= 16; if ((n) & 8) (x) >>= 8; if ((n) & 4) (x) >>= 4; \
                            if ((n) & 2) (x) >>= 2; if ((n) & 1) (x) >>= 1; } while (0)
#define SGL4_SHL(x, n) do { if ((n) & 16) (x) <<= 16; if ((n) & 8) (x) <<= 8; if ((n) & 4) (x) <<= 4; \
                            if ((n) & 2) (x) <<= 2; if ((n) & 1) (x) <<= 1; } while (0)

#define sgl4_rate_set  CALLF(FN(0x0600FF3E), void, (u32, u32))

ORIG(0x0600E230) void sgl_pair_merge(u32 sel, u32 o1, u32 o2);

/* sets a 16-bit word of the work area */
ORIG(0x0600E158) void sgl_word170_set(u32 v)
{
    SGL_G16(368) = v;
}

/* three byte-wide settings (a OR b) of the work area, each also merged into its register image by sgl_pair_merge */
ORIG(0x0600E160) void sgl_set_a(u32 a, u32 b)
{
    u32 v = a | b;
    SGL_G8(234) = v;
    sgl_pair_merge(v, 20, 56);
}

ORIG(0x0600E16C) void sgl_set_b(u32 a, u32 b)
{
    u32 v = a | b;
    SGL_G8(233) = v;
    sgl_pair_merge(v, 4, 48);
}

ORIG(0x0600E178) void sgl_set_c(u32 a, u32 b)
{
    u32 v = a | b;
    SGL_G8(232) = v;
    sgl_pair_merge(v, 8, 50);
}

/* the high nibble of the shared byte at +235 is kept, a>>3 and b merged in */
ORIG(0x0600E184) void sgl_set_d(u32 a, u32 b)
{
    u32 v = (SGL_G8(235) & 0xF0) | (a >> 3) | b;
    SGL_G8(235) = v;
    sgl_pair_merge(v, 12, 52);
}

/* the low nibble is kept, a*2 and b*16 merged in */
ORIG(0x0600E19A) void sgl_set_e(u32 a, u32 b)
{
    u32 v = (SGL_G8(235) & 0x0F) | (a << 1) | (b << 4);
    SGL_G8(235) = v;
    sgl_pair_merge(b << 4, 16, 54);
}

/* the same job as the group below (the colour word a, with b and c merged into a register image at +o2), the shared
 * end of the original (0x0600E1EA, bit = which of two layouts) written out in each */
#define SGL4_TAIL(bit, o1, o2) do {                                      \
        u32 x_, m_ = 31;                                                 \
        SGL4_TAB(o1) = a;                                                \
        if (bit) { c |= (a >> 5) & 3; m_ = 28; }                         \
        x_ = (m_ & ((a << 1) >> 16)) | c;                                \
        b = (b >> 8) >> 1;                                               \
        if (SGL_G16(206) & 0x2000) b >>= 1;                              \
        x_ |= (b & 7) << 5;                                              \
        SGL4_REG(o2) = x_;                                               \
    } while (0)

/* first sets the rate (a, 3), then as the others with the byte at +234 */
ORIG(0x0600E1B2) void sgl_color_a(u32 a, u32 b, u32 c)
{
    u32 bit;
    sgl4_rate_set(a, 3);
    bit = SGL_G8(234) & 1;
    SGL4_TAIL(bit, 20, 56);
}

/* the next two have 8-byte slots (and sgl_display_flag_set 10): no room for the overflow jump, so this file builds
 * only with --pack (the code moves and the slot keeps a 4-byte branch) */
ORIG(0x0600E1C8) void sgl_color_b(u32 a, u32 b, u32 c)
{
    u32 bit = SGL_G8(232) & 1;
    SGL4_TAIL(bit, 8, 50);
}

ORIG(0x0600E1D0) void sgl_color_c(u32 a, u32 b, u32 c)
{
    u32 bit = SGL_G8(235) & 1;
    SGL4_TAIL(bit, 12, 52);
}

ORIG(0x0600E1D8) void sgl_color_d(u32 a, u32 b, u32 c)
{
    u32 bit = (SGL_G8(235) >> 4) & 1;
    SGL4_TAIL(bit, 16, 54);
}

ORIG(0x0600E1E4) void sgl_color_e(u32 a, u32 b, u32 c)
{
    u32 bit = SGL_G8(233) & 1;
    SGL4_TAIL(bit, 4, 48);
}

/* merges 5 bits (bit 0 of sel clear: bits 15-19 of the table's word) or 2 bits (set: bits 5-6) into the second byte
 * of the register image at +o2; the original is entered with sel in r0, o1 in r1, o2 in r2 from the six above */
ORIG(0x0600E230) void sgl_pair_merge(u32 sel, u32 o1, u32 o2)
{
    u32 t = SGL4_TAB(o1);
    u8 *p = (u8 *)(0x060FFCC0 + o2);
    if (sel & 1)
        p[1] = (p[1] & 0xFC) | ((t >> 5) & 3);
    else
        p[1] = (p[1] & 0xE0) | (((t << 1) >> 16) & 31);
}

/* the two-bit fields of the byte at +251 */
ORIG(0x0600E274) void sgl_field251_0(u32 v)
{
    SGL_G8(251) = (SGL_G8(251) & 0xFC) | v;
}

ORIG(0x0600E280) void sgl_field251_1(u32 v)
{
    SGL_G8(251) = (SGL_G8(251) & 0xF3) | (v << 2);
}

ORIG(0x0600E28C) void sgl_field251_2(u32 v)
{
    SGL_G8(251) = (SGL_G8(251) & 0xCF) | (v << 4);
}

ORIG(0x0600E29C) void sgl_field251_3(u32 v)
{
    SGL_G8(251) = (SGL_G8(251) & 0x3F) | (v << 6);
}

/* the low nibble of the word at +416 */
ORIG(0x0600E2AC) void sgl_word416_lo(u32 v)
{
    SGL_G16(416) = (SGL_G16(416) & 0xFFF0) | v;
}

/* four colour-offset set-ups: the packed colour word a is kept at +o32, the shift sh = 11 (+1 when the bit tested
 * in the word at +ta is clear, +2 when the bit tested in the word at +tb is clear) scales the four colours to 6 bits
 * each (packed into two words at +o1, +o1+2) and a>>(sh+6) (3 bits) goes into the nibble of the byte at +ob */
#define SGL4_RGB(o32, ta, tbexp, ob, keep, shl, o1) do {                 \
        u32 sh_ = 11, a_ = a, b_ = b, c_ = c, d_ = d, e_ = a, k_;        \
        SGL_G32(o32) = a;                                                \
        if (!(SGL_G16(ta) & 0x8000)) sh_++;                              \
        if (!(tbexp)) sh_ += 2;                                          \
        k_ = sh_ + 6;                                                    \
        SGL4_SHR(e_, k_);                                                \
        SGL_G8(ob) = (SGL_G8(ob) & (keep)) | ((e_ & 7) << (shl));        \
        SGL4_SHR(a_, sh_); SGL4_SHR(b_, sh_); SGL4_SHR(c_, sh_); SGL4_SHR(d_, sh_); \
        SGL_G16(o1) = (a_ & 63) | ((b_ & 63) << 8);                      \
        SGL_G16((o1) + 2) = (c_ & 63) | ((d_ & 63) << 8);                \
    } while (0)

ORIG(0x0600E2B8) void sgl_rgb_set_0(u32 a, u32 b, u32 c, u32 d)
{
    SGL4_RGB(508, 240, SGL_G16(232) & 1, 253, 0xF0, 0, 256);
}

ORIG(0x0600E368) void sgl_rgb_set_1(u32 a, u32 b, u32 c, u32 d)
{
    SGL4_RGB(512, 242, SGL_G16(232) & 0x100, 253, 0x0F, 4, 260);
}

ORIG(0x0600E41C) void sgl_rgb_set_2(u32 a, u32 b, u32 c, u32 d)
{
    SGL4_RGB(516, 244, SGL_G16(234) & 1, 252, 0xF0, 0, 264);
}

ORIG(0x0600E4CC) void sgl_rgb_set_3(u32 a, u32 b, u32 c, u32 d)
{
    SGL4_RGB(520, 246, SGL_G16(234) & 0x10, 252, 0x0F, 4, 268);
}

/* the low 12 bits of the word at +428 */
ORIG(0x0600E580) void sgl_word428_lo(u32 v)
{
    SGL_G16(428) = (SGL_G16(428) & 0xF000) | v;
}

/* a byte at 0x060FFDAD, and a byte of the table at 0x060FFDC8 */
ORIG(0x0600E590) void sgl_byte_FDAD_set(u32 v)
{
    *(u8 *)0x060FFDAD = v;
}

ORIG(0x0600E59C) void sgl_byte_FDC8_set(u32 i, u32 v)
{
    *(u8 *)(0x060FFDC8 + i) = v;
}

/* two bit fields of the word at +416, in its swapped bytes (bits 12-13 and 8-10 of the word) */
ORIG(0x0600E5A8) void sgl_word416_f1(u32 v)
{
    u16 s = __builtin_bswap16(SGL_G16(416));
    s = (s & 0xFFCF) | (u16)(v << 4);
    SGL_G16(416) = __builtin_bswap16(s);
}

ORIG(0x0600E5BC) void sgl_word416_f2(u32 v)
{
    u16 s = __builtin_bswap16(SGL_G16(416));
    s = (s & 0xFFF8) | (u16)v;
    SGL_G16(416) = __builtin_bswap16(s);
}

/* two words kept at +748/+752 (+756/+760), and the high halves of both packed into one at +336 (+340) */
ORIG(0x0600E5CC) void sgl_pair_a_set(u32 a, u32 b)
{
    SGL_G32(748) = a;
    SGL_G32(752) = b;
    SGL_G32(336) = SGL4_XTR(a >> 16, b);
}

ORIG(0x0600E5DC) void sgl_pair_b_set(u32 a, u32 b)
{
    SGL_G32(756) = a;
    SGL_G32(760) = b;
    SGL_G32(340) = SGL4_XTR(a >> 16, b);
}

/* the projection window: corners (x0,y0) (x1,y1) put in order, a5 the scale (kept in the work area when not
 * positive, at most 0x3FFF), (a6,a7) the centre. Queues a command (16) for the slave and recomputes the window's
 * matrix words at +120..+152. 1 done, 0 when a second request came in the same frame */
ORIG(0x0600E5EC) u32 sgl_window_set(s32 x0, s32 y0, s32 x1, s32 y1, s32 a5, u32 a6, u32 a7)
{
    s32 r4, r5, r6, r7, r0, t;
    u32 *q, p0, p1, pk, r3, m, u;
    r4 = (s16)x0;
    if ((s8)SGL_G8(115) != 0) {
        r0 = (s8)SGL_G8(114);
        if (r0 == 1)
            return 0;
        SGL_G8(114) = r0 + 1;
    }
    SGL_G8(115) = 0;
    r5 = (s16)y0;
    r7 = (s16)y1;
    r6 = (s16)x1;
    if (r5 > r7) { t = r5; r5 = r7; r7 = t; }
    if (r4 > r6) { t = r4; r4 = r6; r6 = t; }
    q = (u32 *)SGL4_QUEUE;
    p0 = ((u32)r4 << 16) | ((u32)r5 & 0xFFFF);
    q[2] = p0;
    p1 = ((u32)r6 << 16) | ((u32)r7 & 0xFFFF);
    q[3] = p1;
    r0 = (s16)a5;
    if (!(r0 > 0))
        r0 = (s16)SGL_G16(112);
    if (r0 > 0x3FFF)
        r0 = 0x3FFF;
    SGL_G16(112) = r0;
    ((u16 *)q)[3] = r0;
    pk = (a6 << 16) | (a7 & 0xFFFF);
    q[4] = pk;
    ((u16 *)q)[2] = (s8)SGL_G8(114);
    q[0] = 16;
    q += 5;
    SGL4_QUEUE = (u32)q;
    SGL4_SLAVE_GO = (u16)(u32)q;
    m = SGL_G32(772);
    r3 = 0x10001 + p1 - p0;
    SGL_G32(140) = SGL4_SWPW(m) * 2 + r3;
    SGL_G32(132) = r3;
    r4 -= a6;
    r5 = p0 - pk;
    SGL_G32(120) = ((u32)r4 << 16) | ((u32)r5 & 0xFFFF);
    u = p1 - pk;
    r6 -= a6;
    SGL_G32(124) = ((u32)r6 << 16) | (u & 0xFFFF);
    m = SGL_G32(772);
    r6 = -r4;
    r3 = (u32)(-r5) << 16;
    SGL_G32(144) = SGL4_XTR(r6, r3);
    r6 += m;
    r3 += m;
    SGL_G32(152) = SGL4_XTR(r6, r3);
    return 1;
}

/* queues the slave command 52 with parameter n (1-7), 1 done, 0 when n is out of range */
ORIG(0x0600E6BC) u32 sgl_slave_mode_set(s32 n)
{
    u32 *q;
    if (n <= 0 || (u32)n >= 8)
        return 0;
    SGL_G8(172) = n;
    q = (u32 *)SGL4_QUEUE;
    q[0] = 52;
    q[1] = n;
    q += 2;
    SGL4_QUEUE = (u32)q;
    SGL4_SLAVE_GO = (u16)(u32)q;
    return 1;
}

/* the display-enable bit of the TV mode image at +192 set, and cleared (also written to the video chip) */
ORIG(0x0600E6E8) void sgl_display_flag_set(void)
{
    SGL_G16(192) |= 0x8000;
}

ORIG(0x0600E6F2) void sgl_display_flag_clear(void)
{
    u32 v = SGL_G16(192) & 0x7FFF;
    SGL_G16(192) = v;
    MEM16(0x25F80000) = v;
}

ORIG(0x0600E722) void sgl_frame_synch(void);
ORIG(0x0600E820) s32 sgl_rand16(void);

/* waits for the vertical blank, sets the frame countdown to period-1, clears the frame-buffer control unless
 * bit 4 of the byte at +176 is set; falls through into sgl_frame_synch */
ORIG(0x0600E708) void sgl_vblank_synch(void)
{
    while ((MEM16(0x25F80004) & 2) == 0)
        ;
    SGL_G8(19) = SGL_G8(18) - 1;
    if (!(SGL_G8(176) & 16))
        MEM16(0x25D00002) = 0;
    sgl_frame_synch();
}

/* the frame's synch: queues the slave command 48 (the function at 0x06016F42, parameter 0) and 4/44, wakes the slave,
 * steps the random number, waits through the callback at +972 until the frame countdown at +19 goes negative, then
 * sets up the frame: the queue for the next frame, the window words (+120..+152) from the defaults at 0x060FFEFC, and
 * the countdown for the next one */
ORIG(0x0600E722) void sgl_frame_synch(void)
{
    u32 *q, *w;
    u32 a, b, r0, r1, r2, r3, r4, r5, r6;
    SGL_G8(168) = 0;
    SGL_G8(166) = 0;
    q = (u32 *)SGL4_QUEUE;
    q[2] = 0;
    q[0] = 48;
    q[1] = FN(0x06016F42);
    q[3] = 4;
    q[4] = 44;
    q += 4;
    SGL4_QUEUE = (u32)q;
    SGL4_SLAVE_GO = (u16)(u32)q;
    sgl_rand16();
    do {
        CALLF(SGL_G32(972), void, (void))();
    } while ((s8)SGL_G8(19) >= 0);
    a = *(u32 *)0x06010158;
    b = *(u32 *)0x06021490;
    a >>= 1;
    r0 = SGL_G32(64) ^ a;
    SGL_G32(64) = r0;
    SGL_G32(48) = r0 + (b + a) - 36;
    SGL_G32(36) = *(u32 *)0x06021494 + 16;
    r0 = *(u32 *)0x0602149C | 0x20000000;
    SGL4_QUEUE = r0;
    SGL4_SLAVE_GO = (u16)r0;
    SGL_G32(116) = 0;
    SGL_G16(170) = 0;
    SGL_G32(36) = *(u32 *)0x06021494 + 16;
    w = (u32 *)0x260FFEFC;
    SGL_G8(172) = ((s16 *)w)[15];
    r4 = w[3];
    SGL_G16(112) = ((s16 *)w)[14];
    r5 = w[5];
    SGL_G32(104) = w[9];
    r2 = w[14];
    r6 = SGL_G32(772);
    r1 = (r2 - r4) << 16;
    r3 = SGL4_SWPW(r2) - SGL4_SWPW(r4);
    SGL_G32(144) = SGL4_XTR(r3, r1);
    r0 = r6 + r1;
    r3 += r6;
    SGL_G32(152) = SGL4_XTR(r3, r0);
    r0 = 0x10001 + r5 - r4;
    SGL_G32(132) = r0;
    SGL_G32(140) = r0 + SGL4_SWPW(r6) * 2;
    r1 = SGL4_SWPW(r5) - SGL4_SWPW(r2);
    r5 -= r2;
    SGL_G32(124) = SGL4_XTR(r1, SGL4_SWPW(r5));
    r1 = SGL4_SWPW(r4) - SGL4_SWPW(r2);
    r4 -= r2;
    SGL_G32(120) = SGL4_XTR(r1, SGL4_SWPW(r4));
    SGL_G16(114) = 0;
    SGL_G16(162) = 0;
    SGL_G8(19) = (s8)SGL_G8(19) + (s8)SGL_G8(18);
}

/* the original keeps MACL (saved and restored around its multiply) */
SAVEMAC(0x0600E820)

/* the random number: a linear congruential step of the state at +828, the top 16 bits rounded by bit 15 */
ORIG(0x0600E820) s32 sgl_rand16(void)
{
    u32 s = SGL_G32(828) * 0x41C64E6D + 0x3039;
    SGL_G32(828) = s;
    return (s >> 16) + ((s >> 15) & 1);
}

/* queues the slave command 48: run the function f with parameter p; returns the new queue pointer */
ORIG(0x0600E86C) u32 sgl_slave_call(u32 f, u32 p)
{
    u32 *q = (u32 *)SGL4_QUEUE;
    q[1] = f;
    q[2] = p;
    q[0] = 48;
    q += 3;
    SGL4_QUEUE = (u32)q;
    SGL4_SLAVE_GO = (u16)(u32)q;
    return (u32)q;
}

/* the 8 hex digits of n as character codes (base +33 byte * 256 + 0x60, two per digit, a-f 7 further), written
 * backwards to the 8 halfwords at dst */
ORIG(0x0600E884) void sgl_hex_codes(u32 n, u16 *dst)
{
    u32 base = ((s8)SGL_G8(33) << 8) + 0x60;
    s32 i;
    dst += 8;
    for (i = 8; i != 0; i--) {
        u32 d = n & 15;
        if ((s32)d >= 10)
            d += 7;
        *--dst = d * 2 + base;
        n >>= 4;
    }
}

/* n as 8 BCD digits (the digit counts by subtraction of the divisors in the table after the code) */
ORIG(0x0600E8B0) u32 sgl_to_bcd(u32 n)
{
    const u32 *t = (const u32 *)0x0600E8D4;
    u32 s = 0, q, d;
    s32 i;
    for (i = 7; i != 0; i--) {
        d = *t++;
        q = 0;
        while (n >= d) {
            n -= d;
            q++;
        }
        s = (s << 4) + (q << 2);
    }
    return (s << 2) + n;
}

/* the current matrix (at +28) transposed in place (3x3 part) with the translation column cleared */
ORIG(0x0600E8F0) void sgl_matrix_transpose(void)
{
    s32 *m = (s32 *)SGL_G32(28);
    s32 x, y;
    m[3] = 0;
    m[7] = 0;
    m[11] = 0;
    x = m[4]; y = m[1]; m[1] = x; m[4] = y;
    x = m[8]; y = m[2]; m[2] = x; m[8] = y;
    x = m[9]; y = m[6]; m[6] = x; m[9] = y;
}

/* out[i] = the matrix's row i (at +28, rows of 4 words) dotted with the vector v, 16.16 fixed point */
ORIG(0x0600E914) void sgl_matrix_apply(const s32 *v, s32 *out)
{
    const s32 *m = (const s32 *)SGL_G32(28);
    s32 i;
    for (i = 0; i < 3; i++) {
        long long acc = (long long)m[0] * v[0] + (long long)m[1] * v[1] + (long long)m[2] * v[2];
        *out++ = (s32)(acc >> 16);
        m += 4;
    }
}

/* two words of the work area */
ORIG(0x0600E938) void sgl_word464_set(u32 v)
{
    SGL_G16(464) = v;
}

ORIG(0x0600E940) void sgl_words468_set(u32 a, u32 b, u32 c)
{
    SGL_G16(468) = a;
    SGL_G16(470) = b;
    SGL_G16(472) = c;
}

/* an angle (0-65535 for a full turn) as 3 BCD digits of degrees */
ORIG(0x0600E950) u32 sgl_angle_bcd(u32 a)
{
    u32 deg = ((a & 0xFFFF) * 360) >> 16;
    u32 h = 0, t = 0;
    while (deg >= 100) { deg -= 100; h++; }
    while (deg >= 10) { deg -= 10; t++; }
    return (h << 8) | (t << 4) | deg;
}

/* the gouraud-style table: variables at 0x0600EF98: +0 a, +4 mask of n bits, +8 n-m, +10 mask of m bits */
ORIG(0x0600EF3C) void sgl_bits_set(u32 a, u32 n, u32 m)
{
    u32 *v = (u32 *)0x0600EF98;
    u32 x = (n - 1 < 31) ? 1 : 0, y = (m - 1 < 31) ? 1 : 0;
    v[0] = a;
    SGL4_SHL(x, n);
    v[1] = x - 1;
    SGL4_SHL(y, m);
    ((u16 *)v)[5] = y - 1;
    ((u16 *)v)[4] = n - m;
}

/* count colour words from src copied four times each into the table at 0x25C00000 + index*8; the index is kept */
ORIG(0x0600EF68) void sgl_gouraud_set(const u16 *src, u32 index, u32 count)
{
    volatile u16 *d;
    ((u16 *)0x0600EF98)[6] = index;
    d = (volatile u16 *)(0x25C00000 + ((index & 0xFFFF) << 3));
    do {
        u16 c = *src++;
        d[0] = c;
        d[1] = c;
        d[2] = c;
        d[3] = c;
        d += 4;
    } while (--count != 0);
}
