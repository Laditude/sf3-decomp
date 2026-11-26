/* 1ST (S3 V1.001): the compiler's runtime (0x06020C6C, 0x06020D3C-0x0602111B): the variable shifts, SHC's fixed
 * shifts of r4, the two divides, memset, memcpy, memcmp, a string compare and strncpy (26 Nov 2026, the PC groundwork:
 * Work/sf3pc/requests_for_saturn_session.md item 5).
 *
 * On the Saturn these stay the original's hand-written code (byte-identical builds): code compiled by SHC calls them
 * with conventions of their own (the fixed shifts take and return r4 and leave r0 alone; the divides use only r0-r3),
 * and the decomp's C reaches them by address (CALLF). Under PLATFORM_PC each is this C, which SF3PC's dispatch finds by
 * address as any ORIG() function. The C gives the original's result for every input, the odd ones included: a shift
 * count past 31 gives 0 (both shifts; the right shift is arithmetic), a zero divisor gives 0 for the signed divide and
 * the DIV1 steps' own value for the unsigned one, and memset/memcpy make the original's stores (bytes, then a halfword,
 * then longs, by the destination's alignment; memcpy reads the source by longs and merges them where its alignment
 * differs), so a copy into VDP memory writes what the original writes, in its order.
 *
 * Tests: emu/pcground_test.py --rt runs this C compiled for the SH-2 (this file alone with -DPLATFORM_PC_TEST, linked
 * in free RAM) against the original's code, call by call from the same memory. Names are ours (rt_). */
#include "sf3.h"
#include "1st_cdfs.h"

#if defined(PLATFORM_PC) || defined(PLATFORM_PC_TEST)

/* the SH-2's DIV1 and ROTCL, step by step as the manual defines them, so that the divides below follow the original's
 * sequences exactly (always_inline: a test build must have no code outside ORIG() sections) */
#define RT_INLINE static inline __attribute__((always_inline))

/* rn = (rn << 1 | T) minus rm when the old Q equals M, else plus rm; Q = the bit shifted out ^ the borrow or carry ^ M;
 * T = (Q == M) */
RT_INLINE u32 rt_div1(u32 *q, u32 *t, u32 m, u32 rn, u32 rm)
{
    u32 top = rn >> 31, c;
    rn = (rn << 1) | *t;
    if (*q == m) {
        c = rn < rm;
        rn -= rm;
    } else {
        rn += rm;
        c = rn < rm;
    }
    *q = top ^ c ^ m;
    *t = *q == m;
    return rn;
}

RT_INLINE u32 rt_rotcl(u32 *t, u32 r)
{
    u32 out = r >> 31;
    r = (r << 1) | *t;
    *t = out;
    return r;
}

/* x << n; 0 for n past 31 (unsigned: a negative count too). The original jumps into a chain of shifts */
ORIG(0x06020C6C) u32 rt_shl(u32 x, u32 n)
{
    if (n > 31) return 0;
    if (n & 16) x <<= 16;
    if (n & 8) x <<= 8;
    if (n & 4) x <<= 4;
    if (n & 2) x <<= 2;
    if (n & 1) x <<= 1;
    return x;
}

/* x >> n, arithmetic; 0 for n past 31 (not the sign: the original's out-of-range path computes 0) */
ORIG(0x06020D3C) s32 rt_ashr(s32 x, u32 n)
{
    if (n > 31) return 0;
    if (n & 16) x >>= 16;
    if (n & 8) x >>= 8;
    if (n & 4) x >>= 4;
    if (n & 2) x >>= 2;
    if (n & 1) x >>= 1;
    return x;
}

/* SHC's fixed arithmetic shifts of r4 that have marks of their own (entries into the chain 0x06020DEE-0x06020E0C, the
 * result in r4): GCC's code calls the chain as ___ashiftrt_r4_N (tools/decomp/hybrid.py LIBGCC), so on the Saturn they
 * stay the chain; here plain functions */
ORIG(0x06020DF6) s32 rt_ashiftrt_r4_11(s32 x) { return x >> 11; }
ORIG(0x06020DFC) s32 rt_ashiftrt_r4_8(s32 x) { return x >> 8; }
ORIG(0x06020E00) s32 rt_ashiftrt_r4_6(s32 x) { return x >> 6; }

/* a / b, signed, truncated (the overflow 0x80000000 / -1 as the DIV1 steps leave it); 0 for b = 0 */
ORIG(0x06020E14) s32 rt_sdiv(s32 a, s32 b)
{
    u32 n = (u32)a, d = (u32)b, r, q, m, t, k;
    if (d == 0) return 0;
    t = n >> 31;                         /* DIV0S with 0: T = the dividend's sign */
    r = 0 - t;                           /* SUBC: the dividend's top word */
    n -= t;                              /* SUBC: a negative dividend one less (T then 0) */
    q = r >> 31;                         /* DIV0S d, r */
    m = d >> 31;
    t = q ^ m;
    for (k = 0; k < 32; k++) {
        n = rt_rotcl(&t, n);
        r = rt_div1(&q, &t, m, r, d);
    }
    n = rt_rotcl(&t, n);
    return (s32)(n + t);                 /* ADDC */
}

/* memset: n > 7 bytes: the byte four times, a byte and a halfword to align, then longs while more than 3 are left;
 * the rest (or all of n <= 7) bytes. Returns dst */
ORIG(0x06020EB4) void *rt_memset(void *dst, s32 c, s32 n)
{
    volatile u8 *p = dst;
    u32 v;
    if (n > 7) {
        v = (u8)c;
        v |= v << 8;
        v |= v << 16;
        if ((u32)p & 1) { n--; *p++ = v; }
        if ((u32)p & 2) { n -= 2; *(volatile u16 *)p = v; p += 2; }
        do {
            *(volatile u32 *)p = v;
            n -= 4;
            p += 4;
        } while (n > 3);
    }
    while (n > 0) {
        n--;
        *p++ = c;
    }
    return dst;
}

/* memcpy: n <= 7 bytes one by one; else the destination aligned (a byte, then two bytes), then by the source's
 * alignment: aligned, 16 bytes a step and then longs; otherwise longs read from the aligned source and merged with the
 * bytes kept from the one before (the source then set back by the bytes held); the rest bytes. Returns dst */
ORIG(0x06020F08) void *rt_memcpy(void *dst, const void *src, s32 n)
{
    volatile u8 *d = dst;
    const volatile u8 *s = src;
    u32 end, w, prev;
    if (n <= 7) {
        while (n > 0) {
            *d++ = *s++;
            n--;
        }
        return dst;
    }
    end = (u32)dst + n;
    if ((u32)d & 1) *d++ = *s++;
    if ((u32)d & 2) { *d++ = *s++; *d++ = *s++; }
    switch ((u32)s & 3) {
    case 0:
        while (end - 16 >= (u32)d) {
            ((volatile u32 *)d)[0] = ((const volatile u32 *)s)[0];
            ((volatile u32 *)d)[1] = ((const volatile u32 *)s)[1];
            ((volatile u32 *)d)[2] = ((const volatile u32 *)s)[2];
            ((volatile u32 *)d)[3] = ((const volatile u32 *)s)[3];
            d += 16;
            s += 16;
        }
        while (end - 4 >= (u32)d) {
            *(volatile u32 *)d = *(const volatile u32 *)s;
            d += 4;
            s += 4;
        }
        break;
    case 1:
        prev = (u32)*s++ << 16;
        prev |= *(const volatile u16 *)s;
        s += 2;
        while (end - 4 >= (u32)d) {
            w = *(const volatile u32 *)s;
            s += 4;
            *(volatile u32 *)d = (prev << 8) | (w >> 24);
            d += 4;
            prev = w;
        }
        s -= 3;
        break;
    case 2:
        prev = *(const volatile u16 *)s;
        s += 2;
        while (end - 4 >= (u32)d) {
            w = *(const volatile u32 *)s;
            s += 4;
            *(volatile u32 *)d = (prev << 16) | (w >> 16);
            d += 4;
            prev = w;
        }
        s -= 2;
        break;
    default:
        prev = *s++;
        while (end - 4 >= (u32)d) {
            w = *(const volatile u32 *)s;
            s += 4;
            *(volatile u32 *)d = (prev << 24) | (w >> 8);
            d += 4;
            prev = w;
        }
        s -= 1;
        break;
    }
    while (end > (u32)d) *d++ = *s++;
    return dst;
}

/* a / b, unsigned, by 32 DIV1 steps (b = 0 gives what the steps give) */
ORIG(0x06021024) u32 rt_udiv(u32 n, u32 d)
{
    u32 r = 0, q = 0, t = 0, k;          /* DIV0U */
    for (k = 0; k < 32; k++) {
        n = rt_rotcl(&t, n);
        r = rt_div1(&q, &t, 0, r, d);
    }
    return rt_rotcl(&t, n);
}

/* memcmp: the first differing bytes' difference (unsigned bytes), 0 when n bytes agree or n <= 0 */
ORIG(0x060210B0) s32 rt_memcmp(const void *a, const void *b, s32 n)
{
    const volatile u8 *p = a, *q = b;
    while (n > 0) {
        u32 x = *p++, y = *q++;
        n--;
        if (x != y) return (s32)(x - y);
    }
    return 0;
}

/* strncmp: as memcmp, but a terminating zero both share ends it equal */
ORIG(0x060210CC) s32 rt_strncmp(const void *a, const void *b, s32 n)
{
    const volatile u8 *p = a, *q = b;
    while (n > 0) {
        u32 x = *p++, y = *q++;
        n--;
        if (x != y) return (s32)(x - y);
        if (x == 0) return 0;
    }
    return 0;
}

/* strncpy: up to n bytes of src (its zero included), the rest of the n zeroed; nothing when dst + n wraps below dst
 * (the original compares the addresses unsigned). Returns dst */
ORIG(0x060210F0) void *rt_strncpy(void *dst, const void *src, s32 n)
{
    volatile u8 *d = dst;
    const volatile u8 *s = src;
    u32 end = (u32)dst + n;
    if ((u32)d < end) {
        do {
            u8 c = *s++;
            *d++ = c;
            if (c == 0) break;
        } while ((u32)d < end);
    }
    while ((u32)d < end) *d++ = 0;
    return dst;
}

#endif /* PLATFORM_PC || PLATFORM_PC_TEST */
