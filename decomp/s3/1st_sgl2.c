/* 1ST (S3 V1.001): the graphics library, part 2 (0x06004D54-0x0600C7F0): the system-manager command handlers and their
 * input-register readers, the fixed-point divide, sine and cosine, the matrix stack and the 3D transforms */
#include "sf3.h"
#include "1st_sgl.h"

typedef long long s64;
typedef unsigned long long u64;

/* ---- the system manager's commands (SMPC, 0x2010xxxx) ---- */

/* the command table's rows (4 bytes: command, handler offset into the table at 0x06004EEC, flags: bit 0 = may be
 * issued, bit 1 = also issued by the slave) are read by 0x060045F8; the handlers' table and the 0x40-byte buffers
 * after it are variables the code rewrites */
KEEP(0x06004EEC)

#define sgl_smpc_check_a      CALLF(FN(0x0600464C), s32, (void))          /* 0 when the first command group may run, else -1 */
#define sgl_smpc_check_b      CALLF(FN(0x0600468E), s32, (void))          /* 0 when the second group may run, else -1 */
#define sgl_smpc_cmd_bits     CALLF(FN(0x060046AC), u32, (u32))           /* the parameter with the unavailable-unit bits set */
#define sgl_smpc_row          CALLF(FN(0x060045F8), u8 *, (u32))          /* a command's row in the table */
#define sgl_smpc_lock_take    CALLF(FN(0x06004440), s32, (void))          /* 0 when the command lock was free (now taken) */
#define sgl_smpc_lock_free    CALLF(FN(0x0600444A), s32, (s32))           /* releases the lock, returns its argument */
#define sgl_smpc_busy         CALLF(FN(0x060048C6), s32, (void))          /* -1 when a command is in progress (flag bit 2) */
#define sgl_smpc_flag_set     CALLF(FN(0x060048FE), void, (void))         /* sets flag bit 1 */
#define sgl_smpc_queue_put    CALLF(FN(0x06004872), s32, (u8 *, u32))     /* queues the command, 0 or -1 when the queue is full */
#define sgl_smpc_run          CALLF(FN(0x06004C34), s32, (u8 *, u32))     /* issues the command now */

#define SMPC_CMD_NO      MEM8(0x060FFFBC)      /* the command number being issued */
#define SMPC_CMD_NO2     MEM8(0x060FFFBD)
#define SMPC_BYTE_FFC4   MEM8(0x060FFFC4)
#define SMPC_WORD_FFA8   MEM32(0x060FFFA8)
#define SMPC_WORD_FFAC   MEM32(0x060FFFAC)
#define SMPC_WORD_FFB0   MEM32(0x060FFFB0)
#define SMPC_WORD_FFB4   MEM32(0x060FFFB4)
#define SMPC_OUT_WORD(i) (*(u32 *)(0x06004F40 + (i)))   /* the output registers as read by 0x06005424 */

/* the command: queued when a command is in progress, else issued now */
ORIG(0x06004D54) s32 sgl_smpc_cmd_plain(u8 *row, u32 a)
{
    if (sgl_smpc_busy() == 0)
        return sgl_smpc_run(row, a);
    return sgl_smpc_queue_put(row, a);
}

/* the same, then stops for good (the system reset) */
ORIG(0x06004D70) s32 sgl_smpc_cmd_reset(u8 *row, u32 a)
{
    if (sgl_smpc_busy() == 0) {
        sgl_smpc_run(row, a);
        for (;;)
            ;
    }
    return sgl_smpc_queue_put(row, a);
}

/* the command with a function at 0x06000320 told whether it is command 8 (the clock change?) */
ORIG(0x06004D90) s32 sgl_smpc_cmd_notify(u8 *row, u32 a)
{
    if (sgl_smpc_busy() != 0)
        return sgl_smpc_queue_put(row, 1);
    CALLF(MEM32(0x06000320), void, (u32))((s8)SMPC_CMD_NO == 8);
    return 0;
}

/* a command with parameters: the second command byte and the unit bits set in the input word */
ORIG(0x06004DC4) s32 sgl_smpc_cmd_set_on(u8 *row, u32 a)
{
    s32 r = sgl_smpc_check_a();
    u32 v, w;
    if (r != 0)
        return r;
    SMPC_CMD_NO2 = SMPC_CMD_NO;
    v = sgl_smpc_cmd_bits((u32)SMPC_BYTE_FFC4 | 0x108);
    w = ((v << 8) | 0xF0) << 8;
    SMPC_WORD_FFA8 = w;
    sgl_smpc_flag_set();
    return 0;
}

/* the same for the other group, with the high byte clear */
ORIG(0x06004DFC) s32 sgl_smpc_cmd_set_off(u8 *row, u32 a)
{
    s32 r = sgl_smpc_check_a();
    u32 v, w;
    if (r != 0)
        return r;
    r = sgl_smpc_check_b();
    if (r != 0)
        return r;
    SMPC_CMD_NO2 = SMPC_CMD_NO;
    v = sgl_smpc_cmd_bits((u32)SMPC_BYTE_FFC4 | 8);
    w = ((v << 8) | 0xF0) << 8;
    SMPC_WORD_FFA8 = w;
    sgl_smpc_flag_set();
    return 0;
}

/* a command with one word of parameters (the table's word at 0x06004F50) */
ORIG(0x06004E48) s32 sgl_smpc_cmd_word(u8 *row, u32 a)
{
    SMPC_WORD_FFAC = *(u32 *)0x06004F50;
    if (sgl_smpc_busy() == 0)
        return sgl_smpc_run(row, a);
    return sgl_smpc_queue_put(row, a);
}

/* a command with two words of parameters (the table's 0x06004F44 and 0x06004F48) */
ORIG(0x06004E6A) s32 sgl_smpc_cmd_words2(u8 *row, u32 a)
{
    SMPC_WORD_FFB0 = SMPC_OUT_WORD(4);
    SMPC_WORD_FFB4 = SMPC_OUT_WORD(8);
    if (sgl_smpc_busy() == 0)
        return sgl_smpc_run(row, a);
    return sgl_smpc_queue_put(row, a);
}

/* issues system-manager command n (0-16) through its row in the command table: -1 when the table says no (the row's
 * bit 0 clear, or on the slave with its bit 1 clear), else what the row's handler (the table at 0x06004EEC, picked by
 * the row's second byte) returns; if the command lock was taken already, its result */
ORIG(0x06004EA0) s32 sgl_smpc_command(u32 n, u32 a)
{
    s32 r = sgl_smpc_lock_take();
    u8 *row;
    if (r != 0)
        return r;
    r = -1;
    if (n < 17) {
        SMPC_CMD_NO = n;
        row = sgl_smpc_row(n);
        r = -1;
        if (row[3] & 1) {
            if (((MEM32(0xFFFFFFE0) & 0x8000) == 0) || (row[3] & 2))
                r = CALLF(MEM32(0x06004EEC + (s8)row[1]), s32, (u8 *, u32))(row, a);
        }
        n = (u32)row;
    }
    return sgl_smpc_lock_free(r);
}

/* copies the 16 input registers of the system manager (every other byte from 0x20100021) into the table at
 * 0x06004F40: the first at +0, then seven at +4, four at +0xC, four at +0x10 */
ORIG(0x06005424) void sgl_smpc_read_out(void)
{
    volatile u8 *src = (volatile u8 *)0x20100021;
    u8 *dst = (u8 *)0x06004F40;
    s32 i;
    *dst = *src;
    src += 2;
    dst += 4;
    for (i = 7; i != 0; i--) {
        *dst++ = *src;
        src += 2;
    }
    dst++;
    for (i = 4; i != 0; i--) {
        *dst++ = *src;
        src += 2;
    }
    for (i = 4; i != 0; i--) {
        *dst++ = *src;
        src += 2;
    }
}

/* appends 32 bytes of the output registers' stream (every other byte from 0x20100021) to the buffer at the pointer
 * 0x06004F14, 0x200 bytes at most; the count (0x060FFF98) is stored back, and returned */
ORIG(0x06005460) u32 sgl_smpc_read_stream(void)
{
    u32 n = MEM32(0x060FFF98);
    if (n < 0x200) {
        u8 *buf = (u8 *)MEM32(0x06004F14);
        volatile u8 *src = (volatile u8 *)0x20100021;
        s32 i;
        for (i = 32; i != 0; i--) {
            buf[n++] = *src;
            src += 2;
        }
    }
    MEM32(0x060FFF98) = n;
    return n;
}

/* the system manager's interrupt: the status byte (kept at 0x0600552C), the output registers read (as a stream when
 * its bit 7 is set), the flags at 0x060FFFB9-0x060FFFBF updated and the first input register written back */
KEEP(0x0600552C)
ORIG(0x06005488) void sgl_smpc_irq(void)
{
    u8 st = MEM8(0x20100061);
    u8 v;
    MEM8(0x0600552C) = st;
    if (st & 0x80)
        sgl_smpc_read_stream();
    else
        sgl_smpc_read_out();
    MEM8(0x060FFFBE) = st;
    if (st & 0x20) {
        v = MEM8(0x060FFFBF) ^ 0x80;
        MEM8(0x060FFFBF) = v;
        MEM8(0x20100001) = v;
    } else {
        MEM8(0x060FFFBA) = MEM8(0x060FFFBA) & ~4;
        (void)SGL_TAS(0x060FFFB9);
        if (st & 0x80) {
            v = MEM8(0x060FFFBF) | 0x40;
            MEM8(0x060FFFBF) = v;
            MEM8(0x060FFFB9) = v;
        }
    }
}

/* ---- fixed point: divide, sine, cosine ---- */

/* (n << 16) / d with the SH-2's divide unit (0xFFFFFF00), as a signed 16.16 quotient */
ORIG(0x06005530) s32 sgl_div16(s32 d, s32 n)
{
    MEM32(0xFFFFFF00) = d;
    MEM32(0xFFFFFF10) = (s32)(s16)((u32)n >> 16);
    MEM32(0xFFFFFF14) = (u32)n << 16;
    return MEM32(0xFFFFFF1C);
}

/* the sine and cosine tables stay (rows of 8 bytes by the angle's top 3 bits: table pointer, xor, add, index xor;
 * then 0x3FFE-masked halfword lookups): the sine row table at 0x0600586C, the cosine's at 0x0600587C, the pair's at
 * 0x060058BC, the table itself from 0x060058FC */
KEEP(0x06005868)
#define SGL_ROW(base, a)  ((const u8 *)((base) + (((a) >> 10) & 0x38)))

/* sine of a 16-bit angle, 16.16 */
ORIG(0x060057E0) s32 sgl_sin(u32 a)
{
    const u8 *row = SGL_ROW(0x0600586C, a);
    u32 i = (a ^ (s32)(s8)row[6]) & 0x3FFE;
    return ((u32)*(u16 *)(*(u32 *)row + i) ^ (s32)(s8)row[4]) + (s32)(s8)row[5];
}

/* cosine of a 16-bit angle, 16.16 */
ORIG(0x06005804) s32 sgl_cos(u32 a)
{
    const u8 *row = SGL_ROW(0x0600587C, a);
    u32 i = (a ^ (s32)(s8)row[6]) & 0x3FFE;
    return ((u32)*(u16 *)(*(u32 *)row + i) ^ (s32)(s8)row[4]) + (s32)(s8)row[5];
}

/* both at once: the original (0x06005828, left as it is) returns them in r4 and r5, which only 0x06009A64,
 * 0x06009ADC (both 10 bytes, left too: they call it and fall into the rotations below) and 0x06009B54 read; the C
 * of 0x06009B54 does the lookups itself */
#define SGL_SINCOS(a, s, c) do {         const u8 *row_ = SGL_ROW(0x060058BC, a);         u32 i4_ = (((a) ^ (s32)(s8)row_[0]) & 0x3FFE) + (s32)(s8)row_[2];         u32 i5_ = (((a) ^ (s32)(s8)row_[1]) & 0x3FFE) + (s32)(s8)row_[3];         u32 v4_ = *(u16 *)(0x060058FC + i4_);         u32 v5_ = *(u16 *)(0x060058FC + i5_);         (s) = (s32)((v4_ ^ (s32)(s8)row_[4]) + (s32)(s8)row_[6]);         (c) = (s32)((v5_ ^ (s32)(s8)row_[5]) + (s32)(s8)row_[7]);     } while (0)

/* ---- the matrix stack: the current matrix (3 rows of 4 longs, 16.16, the last column the translation) is at the
 * pointer in the work area ---- */
#define SGL_M            ((s32 *)SGL_G32(28))
#define SGL_FX(sum)      ((s32)((sum) >> 16))

/* rotates the current matrix around x by the sine and cosine given (columns 1 and 2) */
ORIG(0x06009A6E) void sgl_rot_x_sc(s32 s, s32 c)
{
    s32 *m = SGL_M, a, b, k;
    for (k = 0; k < 12; k += 4) {
        a = m[k + 1];
        b = m[k + 2];
        m[k + 1] = SGL_FX((s64)c * a + (s64)s * b);
        m[k + 2] = SGL_FX((s64)c * b - (s64)s * a);
    }
}

/* around y (columns 0 and 2) */
ORIG(0x06009AE6) void sgl_rot_y_sc(s32 s, s32 c)
{
    s32 *m = SGL_M, a, b, k;
    for (k = 0; k < 12; k += 4) {
        a = m[k];
        b = m[k + 2];
        m[k + 2] = SGL_FX((s64)c * b + (s64)s * a);
        m[k] = SGL_FX((s64)c * a - (s64)s * b);
    }
}

/* 0x06009A64 and 0x06009ADC (10 bytes each: no room for the jump to the C without a --pack build) are left; with --pack
 * they could be this: */
#if 0
/* around x by an angle (the lookups inline: the original calls 0x06005828 and falls into 0x06009A6E; 10 bytes, so
 * it needs a --pack build to fit) */
ORIG(0x06009A64) void sgl_rot_x(u32 angle)
{
    s32 s, c;
    SGL_SINCOS(angle, s, c);
    sgl_rot_x_sc(s, c);
}

/* around y by an angle (as above, into 0x06009AE6) */
ORIG(0x06009ADC) void sgl_rot_y(u32 angle)
{
    s32 s, c;
    SGL_SINCOS(angle, s, c);
    sgl_rot_y_sc(s, c);
}

#endif

/* around z by an angle (columns 0 and 1) */
ORIG(0x06009B54) void sgl_rot_z(u32 angle)
{
    s32 *m = SGL_M, a, b, k, s, c;
    SGL_SINCOS(angle, s, c);
    for (k = 0; k < 12; k += 4) {
        a = m[k];
        b = m[k + 1];
        m[k] = SGL_FX((s64)c * a + (s64)s * b);
        m[k + 1] = SGL_FX((s64)c * b - (s64)s * a);
    }
}

/* the point (x, y, z) through the current matrix, three results (rotation, then the translation added) stored at out */
ORIG(0x06009BCC) void sgl_transform_point(s32 x, s32 y, s32 z, s32 *out)
{
    s32 *m = SGL_M, k;
    for (k = 0; k < 12; k += 4)
        *out++ = SGL_FX((s64)m[k] * x + (s64)m[k + 1] * y + (s64)m[k + 2] * z) + m[k + 3];
}

/* moves the current matrix's origin by (x, y, z) in its own axes */
ORIG(0x060055BC) void sgl_translate(s32 x, s32 y, s32 z)
{
    s32 *m = SGL_M;
    m[3] += SGL_FX((s64)m[0] * x + (s64)m[1] * y + (s64)m[2] * z);
    m[7] += SGL_FX((s64)m[4] * x + (s64)m[5] * y + (s64)m[6] * z);
    m[11] += SGL_FX((s64)m[8] * x + (s64)m[9] * y + (s64)m[10] * z);
}

/* ---- the command list (a cursor at GBR+72; each command ends with a halfword store at 0x21000000) ---- */
#define SGL_CMD_END(p)   do { SGL_G32(72) = (u32)(p); MEM16(0x21000000) = (u16)(u32)(p); } while (0)

/* the current matrix's z column negated (after the library function at 0x0600FAE8); returns the matrix */
#define sgl_matrix_prep  CALLF(FN(0x0600FAE8), void, (void))
ORIG(0x06009D28) s32 *sgl_matrix_flip_z(void)
{
    s32 *m;
    sgl_matrix_prep();
    m = SGL_M;
    m[2] = -m[2];
    m[6] = -m[6];
    m[10] = -m[10];
    return m;
}

/* a translate command: the point at r4 (x, y, z) negated, both into the list (type 36) and the three variables at
 * GBR+76; returns the new cursor */
ORIG(0x06009CC8) u32 sgl_cmd_origin(const s32 *p)
{
    u32 *c = (u32 *)SGL_G32(72);
    s32 x = p[0], y = p[1], z = p[2];
    if (WIDE_3D_ON)
        x = SGL_FX((s64)x * WIDE_LIGHT_X);  /* OPT_WIDESCREEN_3D: the light made through the 3/4 camera, scaled back */
    c[1] = -x; SGL_G32(76) = -x;
    c[2] = -y; SGL_G32(80) = -y;
    c[3] = -z; SGL_G32(84) = -z;
    c[0] = 36;
    c += 4;
    SGL_CMD_END(c);
    return (u32)c;
}

/* sets the low nibble pair (mask 0x30 kept) of byte n at 0x060FFCEC */
ORIG(0x06009CF8) u32 sgl_byte_ffcec_set(u32 n, u32 v)
{
    u32 r = ((s32)(s8)MEM8(0x060FFCEC + n) & 0x30) | v;
    MEM8(0x060FFCEC + n) = r;
    return r;
}

/* a byte of the table at 0x060FFDB8 set */
ORIG(0x06009D0C) u32 sgl_byte_ffdb8_set(u32 n, u32 v)
{
    MEM8(0x060FFDB8 + n) = v;
    return 0x060FFDB8;
}

/* the pointer at GBR+480: the first record (0x060FFE1C), or the second (+104) when n is not 0 */
ORIG(0x06009D18) u32 sgl_set_record(u32 n)
{
    u32 r = 0x060FFE1C;
    if (n != 0)
        r += 104;
    SGL_G32(480) = r;
    return r;
}

/* ---- small setters in the work area ---- */
/* the words at GBR+304 and +308 (r4, r5); returns the second (26 Nov 2026: in C, as the next two; the PC's
 * dispatch then has them by address. 10-byte slots: a packed build's bra reaches GCC's code where it doesn't fit) */
ORIG(0x0600A234) u32 sgl_set_g304(u32 a, u32 b)
{
    SGL_G32(304) = a;
    SGL_G32(308) = b;
    return b;
}
/* the words at GBR+320 and +324; returns the second */
ENTRY(0x0600A23E)
ORIG(0x0600A23E) u32 sgl_set_g320(u32 a, u32 b)
{
    SGL_G32(320) = a;
    SGL_G32(324) = b;
    return b;
}
ENTRY(0x0600A248)
ORIG(0x0600A248) u32 sgl_set_g748(u32 a, u32 b)
{
    u32 r;
    SGL_G32(748) = a;
    SGL_G32(752) = b;
    r = (a & 0xFFFF0000) | (b >> 16);
    SGL_G32(336) = r;
    return r;
}
ENTRY(0x0600A258)
ORIG(0x0600A258) u32 sgl_set_g756(u32 a, u32 b)
{
    u32 r;
    SGL_G32(756) = a;
    SGL_G32(760) = b;
    r = (a & 0xFFFF0000) | (b >> 16);
    SGL_G32(340) = r;
    return r;
}
/* a second copy of 0x0600A23E (GBR+320, +324; nothing in the game calls this one) */
ENTRY(0x0600A268)
ORIG(0x0600A268) u32 sgl_set_g320_b(u32 a, u32 b)
{
    SGL_G32(320) = a;
    SGL_G32(324) = b;
    return b;
}

/* the current matrix transposed into out: out[k], out[k+3], out[k+6], out[k+9] from row k */
ORIG(0x0600A274) void sgl_matrix_get(s32 *out)
{
    const s32 *m = SGL_M;
    s32 k;
    for (k = 0; k < 3; k++) {
        out[k] = m[4 * k];
        out[k + 3] = m[4 * k + 1];
        out[k + 6] = m[4 * k + 2];
        out[k + 9] = m[4 * k + 3];
    }
}

/* the low two bits of byte GBR+250 replaced by v */
ORIG(0x0600A294) void sgl_set_g250(u32 v) { SGL_G8(250) = (SGL_G8(250) & 0xFC) | v; }

/* ---- fixed-point helpers ---- */

/* a * b >> 16 (64-bit product) */
ORIG(0x0600A6AC) s32 sgl_mulfx(s32 a, s32 b) { return (s32)(((s64)a * b) >> 16); }

/* integer square root of an unsigned 32-bit value (two bits at a time) */
ORIG(0x0600A6B8) u32 sgl_isqrt(u32 v)
{
    u32 root = 0, rem = 0;
    s32 i;
    for (i = 16; i != 0; i--) {
        rem = (rem << 2) | (v >> 30);
        v <<= 2;
        root = root * 2 + 1;
        if (root > rem)
            root -= 1;
        else {
            rem -= root;
            root += 1;
        }
    }
    return root >> 1;
}

/* the square root of a 16.16 value's integer, shifted up 8 */
ORIG(0x0600A6E4) u32 sgl_sqrt8(u32 v) { return sgl_isqrt(v) << 8; }

/* a command (type 60) with one word, kept also at GBR+888; and one of type 64 (GBR+896): hidden starts after the
 * arctangent's table */
ENTRY(0x0600C7A8)
ORIG(0x0600C7A8) u32 sgl_cmd_word60(u32 v)
{
    u32 *c;
    SGL_G32(888) = v;
    c = (u32 *)SGL_G32(72);
    c[1] = v;
    c[0] = 60;
    c += 2;
    SGL_CMD_END(c);
    return (u32)c;
}

ENTRY(0x0600C7BE)
ORIG(0x0600C7BE) u32 sgl_cmd_word64(u32 v)
{
    u32 *c;
    SGL_G32(896) = v;
    c = (u32 *)SGL_G32(72);
    c[1] = v;
    c[0] = 64;
    c += 2;
    SGL_CMD_END(c);
    return (u32)c;
}

/* the arctangent: the angle (16 bits, 0x4000 a quarter turn) of the vector (b, a), by octant: the smaller over the
 * larger as a 13-bit ratio from the divide unit into the table of halfwords from 0x0600A7A4 (4097 entries up to
 * 0x2000); the jump table of eight octant routines at 0x0600A784 and the tables stay */
/* the eight octant routines inside are not starts */
MIDDLE(0x0600A738)
MIDDLE(0x0600A73E)
MIDDLE(0x0600A748)
MIDDLE(0x0600A752)
MIDDLE(0x0600A75A)
MIDDLE(0x0600A764)
MIDDLE(0x0600A76C)
MIDDLE(0x0600A776)
KEEP(0x0600A784)
ORIG(0x0600A6F0) s32 sgl_atan2(s32 a, s32 b)
{
    u32 k = 0;
    s32 big, small, t;
    u32 q;
    if (a < 0) {
        a = -a;
        k = 4;
    }
    if (b < 0) {
        b = -b;
        k += 8;
    }
    if (a >= b) {
        big = a;
        small = b;
    } else {
        big = b;
        small = a;
        k += 16;
    }
    small = (s32)((u32)small >> 3);
    MEM32(0xFFFFFF00) = big;
    MEM32(0xFFFFFF10) = (s32)(s16)((u32)small >> 16);
    MEM32(0xFFFFFF14) = (u32)small << 16;
    q = MEM32(0xFFFFFF1C) & ~1u;
    t = *(s16 *)(0x0600A7A4 + q);
    switch (k) {
    case 0:  return t;
    case 4:  return 0x8000 - t;
    case 8:  return (u16)-t;
    case 12: return 0x8000 + t;
    case 16: return 0x4000 - t;
    case 20: return 0x4000 + t;
    case 24: return 0xC000 + t;
    default: return 0xC000 - t;
    }
}

/* a command (type 68) with one word, kept also at GBR+904 */
ORIG(0x0600C7D4) u32 sgl_cmd_word(u32 v)
{
    u32 *c;
    SGL_G32(904) = v;
    c = (u32 *)SGL_G32(72);
    c[1] = v;
    c[0] = 68;
    c += 2;
    SGL_CMD_END(c);
    return (u32)c;
}

/* the current matrix times the one at a (4 columns of 3: the three axes and the translation): row by row,
 * new[j] = sum of m[k] * a[3j + k] (>> 16), the translation column plus the old one */
ORIG(0x0600C7F0) void sgl_matrix_mul(const s32 *a)
{
    s32 *m = SGL_M, i, j, m0, m1, m2;
    for (i = 0; i < 12; i += 4) {
        m0 = m[i];
        m1 = m[i + 1];
        m2 = m[i + 2];
        for (j = 0; j < 3; j++)
            m[i + j] = SGL_FX((s64)m0 * a[3 * j] + (s64)m1 * a[3 * j + 1] + (s64)m2 * a[3 * j + 2]);
        m[i + 3] = SGL_FX((s64)m0 * a[9] + (s64)m1 * a[10] + (s64)m2 * a[11]) + m[i + 3];
    }
}

/* ---- polygon commands ---- */

/* the command-list reserve (the original's shared routine 0x06016F6C, entered with PR pushed and left through the
 * caller's return on failure; here a macro): room for one more command? z is the depth in (the caller reads it
 * adjusted afterwards): the count against its limit, the depth less GBR+104 shifted right by the byte at GBR+172
 * against the signed range (GBR+112 << 16); on success the count goes up by one. Returns 0 from the caller if not */
#define SGL_RESERVE(z) do { \
        u32 cnt_, lim_, sh_; s32 n_; \
        SGL_G8(115) = 1; \
        SGL_G16(170) = SGL_G16(170) + 1; \
        lim_ = SGL_G16(136); \
        cnt_ = SGL_G16(116); \
        if (cnt_ >= lim_) return 0; \
        sh_ = SGL_G32(104); \
        n_ = (s8)SGL_G8(172); \
        do { sh_ >>= 1; n_--; } while (n_ != 0); \
        if ((s32)sh_ >= (s32)(z)) return 0; \
        (z) -= sh_; \
        if ((s32)(z) > ((s32)(s16)SGL_G16(112) << 16)) return 0; \
        SGL_G16(116) = cnt_ + 1; \
    } while (0)

/* a sine/cosine pair of a 16-bit angle by quadrant, for the commands below: rows of 4 bytes (xor, xor, xor, xor)
 * at row; returns the two values in a, b */
#define SGL_QUAD_SC(angle, row, a, b) do { \
        u32 i4_ = ((angle) ^ (s32)(s8)(row)[0]) & 0x3FFE; \
        u32 i5_ = ((angle) ^ (s32)(s8)(row)[1]) & 0x3FFE; \
        u32 v4_ = *(u16 *)(0x060058FC + i4_); \
        u32 v5_ = *(u16 *)(0x060058FC + i5_); \
        (a) = (v4_ + 2) ^ (s32)(s8)(row)[2]; \
        (b) = (v5_ + 2) ^ (s32)(s8)(row)[3]; \
    } while (0)

#define SGL_DIV_START(d, n) do { \
        MEM32(0xFFFFFF00) = (d); \
        MEM32(0xFFFFFF10) = (s32)(s16)((u32)(n) >> 16); \
        MEM32(0xFFFFFF14) = (u32)(n) << 16; \
    } while (0)

/* 16 longs from src moved by DMA channel 0 to the output buffer (GBR+48), with a command
 * (type 40) pointing at it and the depth's high half in the buffer; returns 1, or 0 when there is no room */
ORIG(0x06005544) s32 sgl_cmd_dma(const void *src, s32 z)
{
    u32 *p, *next;
    u8 *buf;
    SGL_RESERVE(z);
    buf = (u8 *)SGL_G32(48);
    p = (u32 *)SGL_G32(72);
    p[0] = 40;
    p[1] = (u32)buf;
    p[2] = 1;
    p[3] = 0;
    next = p + 4;
    *(volatile u16 *)(buf + 30) = (u16)((u32)z >> 16);
    while ((MEM32(0xFFFFFF8C) & 3) == 1)
        ;
    (void)MEM32(0xFFFFFFB0);
    MEM32(0xFFFFFF8C) = 0;
    MEM8(0xFFFFFE71) = 0;
    MEM32(0xFFFFFF80) = (u32)src;
    MEM32(0xFFFFFF84) = (u32)buf;
    MEM32(0xFFFFFF88) = 15;
    MEM32(0xFFFFFF8C) = 0x5601;
    MEM32(0xFFFFFFB0) = 9;
    while ((MEM32(0xFFFFFF8C) & 3) == 1)
        ;
    SGL_CMD_END(next);
    SGL_G32(48) = (u32)buf - 36;
    return 1;
}

/* the sine/cosine row table of 0x0600560C (4 rows of 4 bytes) stays */
KEEP(0x060056F4)
ENTRY(0x0600560C)
/* a command (type 24 or 28) for a sprite: a (depth, height) record at r4+8/+12, halfword texture data at tex, the
 * position at r4, and an angle (0: type 28; else type 24 with the angle's sine and cosine); returns the new command
 * cursor, 0 when there is no room or the height is 0 */
ORIG(0x0600560C) u32 sgl_cmd_sprite(const s32 *rec, const u16 *tex, u32 angle)
{
    s32 z = rec[2], h = rec[3], vh;
    u32 *p;
    u32 w, a, b, next;
    const u16 *t;
    SGL_RESERVE(z);
    p = (u32 *)SGL_G32(72);
    if (h == 0)
        return 0;
    t = (const u16 *)((u32)tex & ~1u);
    vh = (s16)t[4];
    p[1] = ((u32)vh << 16) | ((u32)z >> 16);
    if (h > 0) {
        p[6] = h;
    } else {
        u64 prod = (u64)(u32)(-h) * SGL_G32(104);
        u32 q = (u32)(prod >> 16);
        MEM32(0xFFFFFF00) = z;
        MEM32(0xFFFFFF10) = (s32)(s16)(q >> 16);
        MEM32(0xFFFFFF14) = q << 16;
    }
    {
        s32 h0 = (s16)t[0], h1 = (s16)t[1], h2 = (s16)t[2], h3 = (s16)t[3];
        p[3] = ((u32)h1 << 16) | (u16)h2;
        p[2] = ((u32)h0 << 16) | (u16)h3;
    }
    if (h <= 0)
        p[6] = MEM32(0xFFFFFF1C);
    p[4] = rec[0];
    p[5] = rec[1];
    angle = (u16)angle;
    if (angle == 0) {
        p[0] = 28;
        next = (u32)p + 28;
    } else {
        const u8 *row = (const u8 *)(0x060056F4 + ((angle >> 12) & 12));
        SGL_QUAD_SC(angle, row, a, b);
        w = a;
        p[7] = w;
        p[8] = b;
        p[0] = 24;
        next = (u32)p + 36;
    }
    SGL_CMD_END(next);
    return next;
}

/* a distorted sprite: four screen points (16.16; pts[2k] x, pts[2k + 1] y), the depth z and five attribute halfwords
 * at at: [0] the texture's entry (8 bytes at GBR+60: its second long into the command's +8), [1] and [2] into +4,
 * [3] with the depth's high half (after the reserve) into +28, [4] the command word (+0). Every point must lie inside
 * the screen range (x + GBR+152's high half, y + its low half, as 16.16, unsigned against GBR+140's halves), else
 * nothing is queued (0; the reserve has counted it). The points go into +12..+27 as (x, y) halfword pairs: in order
 * when bit 2 of [1] is set; else the first point inside the window (GBR+144 offsets, GBR+132 limits, halfwords) leads,
 * or failing that the one nearest the origin (|x| + |y| in ones' complement, cut to 16 bits but for the first point's;
 * ties to the earlier point), the command word's flip bits xored to match (the second point first 0x10, the third
 * 0x30, the fourth 0x20). The command (36 bytes at GBR+48, which then moves 36 down) is queued as type 40 with the
 * slave's kick (SGL_CMD_END). Returns 1; 0 when there is no room or a point is off the screen. 26 Nov 2026: in C, with
 * the original's tail 0x0600F70C (in the clipper's block, which nothing else reaches) and the reserve 0x06016F6C */
#define SGL_QUAD_IN(q)   ((u32)((s16)(q) + wy) < wly && wlx > (u32)((s16)((q) >> 16) + wx))
#define SGL_QUAD_ABS(q)  ((((q) << 16 | (q) >> 16) ^ ((q) & 0x80000000 ? ~0u : 0)) + ((q) ^ ((q) & 0x8000 ? ~0u : 0)))
ORIG(0x06005708) s32 sgl_cmd_quad(const s32 *pts, s32 z, const s16 *at)
{
    u8 *c;
    u32 *p, *pt, q[4], ox, oy, lx, ly, a1, best, g, wlx, wly;
    s32 wx, wy, k, lead;
    SGL_RESERVE(z);
    c = (u8 *)SGL_G32(48);
    *(u32 *)(c + 8) = *(u32 *)(SGL_G32(60) + (s32)at[0] * 8 + 4);
    *(u32 *)(c + 4) = ((u32)at[1] << 16) | (u16)at[2];
    *(u32 *)(c + 28) = ((u32)at[3] << 16) | ((u32)z >> 16);
    *(u16 *)c = at[4];
    a1 = (u16)at[1];
    g = SGL_G32(152);
    ox = g & 0xFFFF0000;
    oy = g << 16;
    g = SGL_G32(140);
    lx = g & 0xFFFF0000;
    ly = g << 16;
    for (k = 0; k < 4; k++) {
        u32 x = pts[2 * k], y = pts[2 * k + 1];
        if (x + ox > lx || y + oy > ly) return 0;
        q[k] = (x & 0xFFFF0000) | (y >> 16);
    }
    lead = 0;
    if (!(a1 & 4)) {
        g = SGL_G32(144);
        wy = (s16)g;
        wx = (s16)(g >> 16);
        g = SGL_G32(132);
        wly = g & 0xFFFF;
        wlx = g >> 16;
        for (lead = 0; lead < 4 && !SGL_QUAD_IN(q[lead]); lead++)
            ;
        if (lead == 4) {
            lead = 3;
            best = SGL_QUAD_ABS(q[3]) & 0xFFFF;
            for (k = 2; k > 0; k--) {
                g = SGL_QUAD_ABS(q[k]) & 0xFFFF;
                if (g <= best) { best = g; lead = k; }
            }
            if ((s32)best >= (s32)SGL_QUAD_ABS(q[0])) lead = 0;
        }
    }
    /* the order: point k ^ lead in place k (1032, 2301, 3210); the flip bits 0x10, 0x30, 0x20 */
    if (lead) *(u16 *)c ^= (lead & 1 ? 0x10 : 0) ^ (lead & 2 ? 0x30 : 0);
    pt = (u32 *)(c + 12);
    for (k = 0; k < 4; k++) pt[k] = q[k ^ lead];
    p = (u32 *)SGL_G32(72);
    p[0] = 40;
    p[1] = (u32)c;
    p[2] = 1;
    p[3] = 0;
    SGL_CMD_END(p + 4);
    SGL_G32(48) = (u32)c - 36;
    return 1;
}

/* the row table of 0x06009906 (4 rows of 4 bytes) and its mask stay */
KEEP(0x06009A50)
/* a textured polygon command: the point at v (x, y, z, scale) through the current matrix, the depth tested against
 * the command-list range, then a command (type 24 or 28) with the scaled position, the texture halfwords at tex and,
 * for an angle, its sine and cosine; returns 1 (also when it did not fit: the work-area flag at GBR+115 is set) */
ORIG(0x06009906) s32 sgl_cmd_polygon(const s32 *v, const u16 *tex, u32 angle)
{
    const s32 *m = SGL_M;
    s64 sum;
    u32 sh, depth, cnt, lim, q, next;
    s32 z, n, x, y, scale;
    u32 *p;
    const u16 *t;

    SGL_G16(170) = SGL_G16(170) + 1;
    v = (const s32 *)((u32)v & ~3u);
    sum = (s64)v[0] * m[8] + (s64)v[1] * m[9] + (s64)v[2] * m[10];
    sh = SGL_G32(104);
    n = (s8)SGL_G8(172);
    do { sh >>= 1; n--; } while (n != 0);
    z = SGL_FX(sum) + m[11];
    depth = (u32)z - sh;
    if (depth > ((u32)(s32)(s16)SGL_G16(112) << 16)) {
        SGL_G8(115) = 1;
        return 1;
    }
    SGL_DIV_START(z, SGL_G32(104));
    lim = SGL_G16(136);
    cnt = SGL_G16(116);
    if (cnt >= lim) {
        SGL_G8(115) = 1;
        return 1;
    }
    SGL_G16(116) = cnt + 1;
    t = (const u16 *)((u32)tex & ~1u);
    p = (u32 *)SGL_G32(72);
    sum = (s64)v[0] * m[0] + (s64)v[1] * m[1] + (s64)v[2] * m[2];
    p[1] = ((u32)(s32)(s16)t[4] << 16) | (depth >> 16);
    x = SGL_FX(sum) + m[3];
    sum = (s64)v[0] * m[4] + (s64)v[1] * m[5] + (s64)v[2] * m[6];
    y = SGL_FX(sum) + m[7];
    scale = v[3];
    p[3] = ((u32)(s32)(s16)t[1] << 16) | (u16)t[2];
    if (scale < 0)
        scale = -scale;
    p[2] = ((u32)(s32)(s16)t[0] << 16) | (u16)t[3];
    q = MEM32(0xFFFFFF1C);
    p[6] = SGL_FX((s64)(s32)q * scale);
    p[4] = SGL_FX((s64)(s32)q * x);
    p[5] = SGL_FX((s64)(s32)q * y);
    angle = (u16)angle;
    if (angle == 0) {
        p[0] = 28;
        next = (u32)p + 28;
    } else {
        const u8 *row = (const u8 *)(0x06009A50 + ((angle >> 12) & 12));
        u32 a, b;
        SGL_QUAD_SC(angle, row, a, b);
        p[7] = a;
        p[8] = b;
        p[0] = 24;
        next = (u32)p + 36;
    }
    SGL_CMD_END(next);
    SGL_G8(115) = 1;
    return 1;
}

/* the camera: the current matrix turned to look from eye toward target, rolled by angle (z), then pitched and
 * turned by the direction's sines and cosines from the divide unit, then moved by the eye's position negated */
#define sgl_sqrt64  CALLF(0x0600FAB4, u32, (u32, u32))        /* the square root of a 64-bit value (hi, lo) */
void sgl_matrix_col_scale(s32 *col, s32 f);         /* 1st_sgl5.c (ORIG 0x0601571C; a plain declaration keeps the sections' order) */
ORIG(0x06009BF8) void sgl_look_at(const s32 *eye, const s32 *target, u32 angle)
{
    s32 dx, dy, dz;
    u64 xz, all;
    u32 len, lenxz, s, c, ex, ez;
    if (WIDE_3D_ON)
        sgl_matrix_col_scale(SGL_M, WIDE_X);   /* OPT_WIDESCREEN_3D: the view's x by 3/4 (widescreen.h) */
    sgl_rot_z(angle);
    dx = eye[0] - target[0];
    dz = target[2] - eye[2];
    xz = (u64)((s64)dx * dx) + (u64)((s64)dz * dz);
    dy = target[1] - eye[1];
    all = xz + (u64)((s64)dy * dy);
    len = sgl_sqrt64((u32)(all >> 32), (u32)all);
    SGL_DIV_START(len, dy);
    lenxz = sgl_sqrt64((u32)(xz >> 32), (u32)xz);
    s = MEM32(0xFFFFFF1C);
    SGL_DIV_START(len, lenxz);
    c = MEM32(0xFFFFFF1C);
    SGL_DIV_START(lenxz, dx);
    sgl_rot_x_sc(s, c);
    ex = MEM32(0xFFFFFF1C);
    SGL_DIV_START(lenxz, dz);
    ez = MEM32(0xFFFFFF1C);
    sgl_rot_y_sc(ex, ez);
    sgl_translate(-eye[0], -eye[1], -eye[2]);
}

/* ---- the pad/button slot allocation (0x0600A2A0, with its three helpers 0x0600A5D6, 0x0600A60E and 0x0600A642
 * folded in: only it calls them, with its registers live, so they are macros here and keep their original bytes,
 * never run) ---- */
#define TB(a)   ((s32)(s8)*(u8 *)(a))     /* a signed byte of the tables at 0x0600A664-0x0600A6AB (they stay) */

/* a list entry: type 0xFC or the given byte, the value, and the button mask from the table at 0x0600A664 */
#define SGL_ENTRY_A642(first, second) do { \
        cur[1] = (second); cur[0] = (first); \
        cur[2] = *(u8 *)(0x0600A664 + (SGL_G16(348) & 3)); cur += 4; \
    } while (0)

/* n4 entries (0xFE, v6, v7) then, for each of them, n5 entries (its offset in the list, v8, v9) */
#define SGL_ENTRY_A5D6() do { \
        u8 *b_ = cur; s32 i_ = n4, k_; \
        do { cur[0] = 0xFE; cur[1] = v6; cur[2] = v7; cur += 4; i_--; } while (i_ != 0); \
        i_ = n4; \
        do { \
            k_ = n5; \
            do { cur[0] = (u8)(b_ - lst); cur[1] = v8; cur[2] = v9; cur += 4; k_--; } while (k_ != 0); \
            b_ += 4; i_--; \
        } while (i_ != 0); \
    } while (0)

/* v7 widened to a run of bits (the table at 0x0600A698 says how many), then n4 x n5 entries (0xFD, v8, v7) */
#define SGL_ENTRY_A60E(sel) do { \
        s32 n_ = TB(0x0600A698 + (sel)), i_, k_; \
        u32 r0_ = v7; \
        do { n_--; r0_ <<= 1; if (n_ != 0) v7 |= r0_; } while (n_ != 0); \
        i_ = n4; \
        do { \
            k_ = n5; \
            do { cur[0] = 0xFD; cur[1] = v8; cur[2] = v7; cur += 4; k_--; } while (k_ != 0); \
            i_--; \
        } while (i_ != 0); \
    } while (0)

/* builds the list of button groups wanted (flags bits 0-3: the four pads' groups) and assigns each entry a slot
 * (a backtracking search over the four 8-byte rows of nibbles), then writes the eight halfwords at 0x060FFCD0 and
 * fixes up the pairs marked 0xE; returns 0, or -1 when the entries do not fit. The work area's fields it reads
 * (halfwords 232, 234, 344, 346, 348, longs 484-520, bytes 176 and 206) are the pad configuration */
ORIG(0x0600A2A0) s32 sgl_pad_alloc(u32 flags)
{
    u32 frame[0xA4 / 4];
    u8 *fr = (u8 *)frame, *lst = fr + 36, *cur = lst, *msk = fr + 32, *area = fr;
    s32 n4 = 0, n5 = 0, v6 = 0, i, k, e, m5, g176, r1, r2, r3;
    u32 v7 = 0, v8 = 0, v9 = 0, c6, i7;

    for (i = 0; i < 8; i++)
        frame[i] = 0x0E0E0E0E;
    frame[8] = 0xFFFFFFFF;
    if (flags & 1) {
        n4 = TB(0x0600A674 + (SGL_G16(344) & 3));
        n5 = TB(0x0600A678 + ((SGL_G16(232) >> 4) & 7));
        v6 = 0;
        v7 = TB(0x0600A664 + ((SGL_G32(508) >> 17) & 3));
        v9 = TB(0x0600A664 + ((SGL_G32(484) >> 17) & 3));
        v8 = 4;
        if (SGL_G16(346) & 1)
            SGL_ENTRY_A642(0xFC, 12);
        if (SGL_G16(232) & 2) {
            SGL_ENTRY_A60E((SGL_G16(232) >> 2) & 31);
        } else {
            SGL_ENTRY_A5D6();
        }
    }
    if (flags & 2) {
        n4 = TB(0x0600A674 + ((SGL_G16(344) >> 8) & 3));
        n5 = TB(0x0600A678 + ((SGL_G16(232) >> 12) & 7));
        v6 = 1;
        v7 = TB(0x0600A664 + ((SGL_G32(512) >> 17) & 3));
        v9 = TB(0x0600A664 + ((SGL_G32(488) >> 17) & 3));
        v8 = 5;
        if ((SGL_G16(346) >> 8) & 1)
            SGL_ENTRY_A642(0x64, 13);       /* (the original leaves the low byte of 0x0600A664 in r1 here) */
        if ((SGL_G16(232) >> 8) & 2) {
            SGL_ENTRY_A60E((SGL_G16(232) >> 10) & 15);
        } else {
            SGL_ENTRY_A5D6();
        }
    }
    if (flags & 4) {
        n4 = 1;
        n5 = TB(0x0600A678 + ((SGL_G16(234) >> 1) & 1));
        v6 = 2;
        v7 = TB(0x0600A664 + ((SGL_G32(516) >> 17) & 3));
        v9 = TB(0x0600A664 + ((SGL_G32(492) >> 17) & 3));
        v8 = 6;
        SGL_ENTRY_A5D6();
    }
    if (flags & 8) {
        n4 = 1;
        n5 = TB(0x0600A678 + ((SGL_G16(234) >> 5) & 1));
        v6 = 3;
        v7 = TB(0x0600A664 + ((SGL_G32(520) >> 17) & 3));
        v9 = TB(0x0600A664 + ((SGL_G32(496) >> 17) & 3));
        v8 = 7;
        SGL_ENTRY_A5D6();
    }
    cur[0] = 0xFF;
    cur = lst;

next:
    m5 = (s8)cur[2];
    c6 = 15;
    if ((SGL_G8(176) & 8) == 0)
        c6 = 255;
again:
    e = (s8)cur[0];
    if (e == -1)
        goto done;
    if (e >= 0) {
        g176 = (s8)SGL_G8(176);
        r1 = (s8)lst[e + 3];
        r2 = (s8)cur[1];
        if (r1 == 0 && (r2 == 4 || r2 == 5))
            r2 = (g176 & 8) ? 0x0F : 0xFF;
        else
            r2 = TB(0x0600A680 + r1 + (g176 & 8));
        c6 &= r2;
    } else if (e == -4) {
        c6 &= 3;
    } else if (e == -5) {
        c6 &= (SGL_G16(346) & 1) ? 6 : 7;
    }
    r1 = 1;
    for (k = 0; k < 4; k++) {
        if (m5 & r1)
            c6 &= (s32)(s8)msk[k];
        r1 <<= 1;
    }
    if (c6 == 0)
        goto fail;
    i7 = 0;
    while (!(c6 & 1)) {
        c6 >>= 1;
        i7++;
    }
    cur[3] = i7;
    r3 = (s8)cur[1];
    r2 = ~TB(0x0600A664 + i7);
    r1 = 1;
    for (k = 0; k < 4; k++) {
        if (m5 & r1) {
            msk[k] = (s32)(s8)msk[k] & r2;
            area[i7 + k * 8] = r3;
        }
        r1 <<= 1;
    }
    cur += 4;
    goto next;
fail:
    if (cur == lst)
        return -1;
    cur -= 4;
    i7 = (s8)cur[3];
    r2 = TB(0x0600A664 + i7);
    c6 = TB(0x0600A690 + i7);
    if (SGL_G8(176) & 8)
        c6 &= 15;
    m5 = (s8)cur[2];
    r1 = 1;
    for (k = 0; k < 4; k++) {
        if (m5 & r1)
            msk[k] = (s32)(s8)msk[k] | r2;
        r1 <<= 1;
    }
    if (c6 == 0)
        goto fail;
    goto again;
done:
    for (i = 0; i < 8; i++) {
        s32 r = (s8)area[i * 4];
        r = (r << 4) | (s8)area[i * 4 + 1];
        r = (r << 4) | (s8)area[i * 4 + 2];
        r = (r << 4) | (s8)area[i * 4 + 3];
        ((u16 *)0x060FFCD0)[i] = r;
    }
    {
        s32 f = (s8)SGL_G8(206);
        u32 *w = (u32 *)0x060FFCD0, bit;
        for (bit = 1; bit != 4; bit <<= 1, w += 2) {
            u32 a, b, mk = 15, t = 14, z0, z3, z7;
            s32 n;
            if (!(f & bit))
                continue;
            a = w[0];
            b = w[1];
            for (n = 8; n != 0; n--) {
                if ((a & mk) == t) {
                    if ((b & mk) != t)
                        a |= mk;
                } else if ((b & mk) == t) {
                    b |= mk;
                }
                mk <<= 4;
                t <<= 4;
            }
            z0 = 0xF0000000;
            z7 = 0xFFFFFFFF;
            z3 = 0xEEEEEEEE;
            for (n = 8; n != 0; n--) {
                z3 &= z7;
                if ((a & z7) == z3) {
                    a |= z0;
                    b |= z0;
                    break;
                }
                z7 >>= 4;
                z0 >>= 4;
            }
            w[0] = a;
            w[1] = b;
        }
    }
    SGL_G8(225) = flags;
    return 0;
}

/* ---- the ground plane: the perspective set-up for a floor/sky scan table (0x06009D50) ---- */
#define SGL_DIVQ(d, n)  ({ SGL_DIV_START((d), (n)); MEM32(0xFFFFFF1C); })
#define G2_32(d)  (*(volatile u32 *)(g2 + (d)))
#define G2_16(d)  (*(volatile u16 *)(g2 + (d)))
#define G1_8(d)   (*(volatile u8 *)(old + (d)))
#define G1_16(d)  (*(volatile u16 *)(old + (d)))

/* The original switches GBR to the second work area (the pointer at GBR+480, 0x060FFE1C or +104) and back; the C
 * keeps GBR and addresses that area through g2. The current matrix's rotation is copied into it (halfwords 52-56
 * are the plane's origin), then one of three scan tables of 512 entries is written at its output pointer
 * (GBR+96): 32-bit entries (mode bit 6 clear, bit 1 clear), halfwords (bit 1), or none but a rescaled set-up
 * (bit 6). The block between 0x06009DEE and 0x06009E52 is never reached. Returns 1 (and sets GBR+204) */
ORIG(0x06009D50) s32 sgl_plane_setup(void)
{
    u8 *old = (u8 *)SGL_GB;
    u8 *g2;
    const s32 *m;
    s32 r7, r8, r9, r10, r11, r12, i, n, g, t;
    u32 r3, r2, r1, mode;
    s64 sum;
    u8 *r4;

    SGL_G8(204) = 0;
    m = SGL_M;
    g2 = (u8 *)SGL_G32(480);
    G2_32(28) = m[0];
    G2_32(32) = m[1];
    G2_32(36) = m[2];
    G2_32(40) = m[4];
    G2_32(44) = m[5];
    G2_32(48) = m[6];
    r8 = (s32)((u32)G2_16(52) << 16);
    r9 = (s32)((u32)G2_16(54) << 16);
    r10 = (s32)((u32)G2_16(56) << 16);
    G2_32(68) = m[3] - r8;
    G2_32(72) = m[7] - r9;
    r7 = m[11];
    sum = (s64)m[8] * -r8 + (s64)(-r9) * m[9] + (s64)(-r10) * m[10];
    r11 = SGL_FX(sum);
    r8 = m[8];
    r9 = m[9];
    r4 = (u8 *)G2_32(96);
    r7 = -r7;
    mode = G2_16(100);
    if (r7 < 0) {
        r7 = -r7;
        r11 = -r11;
        r8 = -r8;
        r9 = -r9;
    }
    if (mode & 0x40) {
        /* A050: the plane's depth range from the scale, then the matrix copy shifted to fit */
        r10 = SGL_DIVQ(r7, 0x00800000);
        g = (s8)G1_8(176);
        r3 = (s16)G1_16(128);
        if (g & 8)
            r3 >>= 1;
        r3 -= 1;
        r2 = 0;
        {
            s32 p = (s32)((u32)r3 * (u32)r8);
            r3 = 0;
            if (p >= 0) r3 = p; else r2 = -p;
        }
        r1 = (s16)G1_16(130);
        if (g & 8)
            r1 >>= 1;
        r1 -= 1;
        {
            s32 p = (s32)((u32)r1 * (u32)r9);
            if (p >= 0) r3 += p; else r2 -= p;
        }
        if (r11 >= 0) r3 += r11; else r2 -= r11;
        if (r3 < r2)
            r3 = r2;
        r2 = 17;
        {
            u32 v = r3, tt, tin = 1;
            do { tt = v >> 31; v = (v << 1) | tin; tin = tt; r2--; } while (!tt);
        }
        r1 = 17;
        {
            u32 v = r10, tt, tin = 1;
            do { tt = v >> 31; v = (v << 1) | tin; tin = tt; r1--; } while (!tt);
        }
        r2 += r1;
        r12 = 0;
        for (i = 0; i < 6; i++) {
            s32 v = G2_32(28 + i * 4);
            if (v < 0) v = -v;
            r12 |= v;
        }
        r1 = 27;
        {
            u32 v = r12, tt, tin = 1;
            do { tt = v >> 31; v = (v << 1) | tin; tin = tt; r1--; } while (!tt);
        }
        if ((s32)r2 < (s32)r1)
            r2 = r1;
        r2 -= 13;
        if (r2 != 0) {
            s32 k = *(s32 *)(0x0600A1B4 + ((15 - (s32)r2) << 2));
            r10 = SGL_FX((s64)k * r10);
            G2_32(28) = SGL_FX((s64)k * m[0]);
            G2_32(32) = SGL_FX((s64)k * m[1]);
            G2_32(36) = SGL_FX((s64)k * m[2]);
            G2_32(40) = SGL_FX((s64)k * m[4]);
            G2_32(44) = SGL_FX((s64)k * m[5]);
            G2_32(48) = SGL_FX((s64)k * m[6]);
        }
        G2_32(84) = ((G2_32(96) >> 2) << 16) + (SGL_FX((s64)r10 * r11) + 0x40000000);
        G2_32(92) = SGL_FX((s64)r10 * r8);
        G2_32(88) = SGL_FX((s64)r10 * r9);
    } else if (mode & 2) {
        /* 9E54: halfword entries */
        u32 q2;
        s32 span, neg, pos;
        g = (s8)G1_8(176);
        r3 = (s16)G1_16(128);
        if (g & 8)
            r3 >>= 1;
        r3 = (r3 - 1) << 16;
        pos = 0;
        neg = 0;
        t = SGL_FX((s64)(s32)r3 * r8);
        if (t >= 0) pos = t; else neg = t;
        r1 = (s16)G1_16(130);
        if (g & 0x10)
            r1 >>= 1;
        r1 = (r1 - 1) << 16;
        t = SGL_FX((s64)(s32)r1 * r9);
        if (t >= 0) pos += t; else neg += t;
        span = pos - neg;
        r12 = SGL_DIVQ(0x01FF0000, span);
        q2 = SGL_DIVQ(r12, -neg);
        G2_32(84) = (((u32)G2_32(96) << 16) >> 2) + q2;
        r11 += neg;
        for (n = 512; n != 0; n--, r4 += 2) {
            u32 v;
            if (r11 >= 0)
                v = (SGL_DIVQ(r11, r7) >> 6) & 0x3FFF;
            else
                v = 0xFFFF8000;
            *(u16 *)r4 = v;
            r11 += r12;
        }
        G2_32(92) = SGL_DIVQ(r12, r8);
        G2_32(88) = SGL_DIVQ(r12, r9);
    } else {
        /* 9F5E: long entries */
        s32 span, neg, pos;
        g = (s8)G1_8(176);
        r3 = (s16)G1_16(128);
        if (g & 8)
            r3 >>= 1;
        r3 -= 1;
        pos = 0;
        neg = 0;
        t = (s32)((u32)r3 * (u32)r8);
        if (t >= 0) pos = t; else neg = t;
        r1 = (s16)G1_16(130);
        if (g & 8)
            r1 >>= 1;
        r1 -= 1;
        t = (s32)((u32)r1 * (u32)r9);
        if (t >= 0) pos += t; else neg += t;
        span = pos - neg;
        r12 = SGL_DIVQ(0x01FF0000, span);
        r2 = SGL_DIVQ(r12, -neg);
        G2_32(84) = ((G2_32(96) >> 2) << 16) + r2;
        r11 += neg;
        for (n = 512; n != 0; n--, r4 += 4) {
            u32 v;
            if (r11 >= 0)
                v = SGL_DIVQ(r11, r7) & 0x007FFFFF;
            else
                v = 0x80000000;
            *(u32 *)r4 = v;
            r11 += r12;
        }
        G2_32(92) = SGL_DIVQ(r12, r8);
        G2_32(88) = SGL_DIVQ(r12, r9);
    }
    SGL_G8(204) = 1;
    return 1;
}
