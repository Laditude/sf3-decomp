/* The code block's test function (cart_map.h, OPT_CART_CODE_TEST; cart1, 6 Dec 2026): the proof that code runs from the
 * RAM cartridge. Built into _CART.BIN (decomp/s3/cart_code.c: the table's entry 0); on the PC the caller compiles the body
 * (CART_FN static inline). No game change: X013's test hook (x013_turn_end) calls it and logs what it returns.
 *
 * The sum of the n bytes at p. Position-independent on purpose (no literal pool, no call, no PC-relative data: cart_build.py
 * checks its instructions), so the test can run the very same bytes from a copy in work RAM-H and time both places. */
#ifndef CART_TEST_H
#define CART_TEST_H

#include "cart_map.h"

#define CART_TEST_COPY          64                      /* the bytes the test copies (the function is shorter: cart_build.py) */
#define CART_TEST_BYTES         64                      /* the record bytes summed */
#define CART_TEST_LOOPS         16                      /* calls a place, timed together */

CART_FN s32 cart_test_sum(const u8 *p, s32 n)
{
    s32 s = 0;
    while (n-- > 0)
        s += *p++;
    return s;
}

/* The turn-end test (x13r2, 10 Dec 2026; table entry 7; it was X013's x013_cart_test, inlined into x013_turn_end: 350 bytes of a module with
 * no room): the block's test function (entry 0) is called on the unit's first CART_TEST_BYTES record bytes from three places,
 * CART_TEST_LOOPS calls each, timed by the free-running timer (FRC 0xFFFFFE12, phi / 128 as SGL sets it) with the interrupts masked: the
 * cartridge's cached mirror (0x0242xxxx, the table's address), its cache-through mirror (0x2242xxxx: every fetch over the A-bus) and a copy
 * of the function's first CART_TEST_COPY bytes on the stack (work RAM-H). The log (CART_LOG, the block's header +16): 0 turn ends tested,
 * 1-3 the three sums of the last, 4 turn ends where they differed, 5-7 the ticks summed per place, 8 the stack copy's address, 9 the
 * function's address, 10 turn ends without the block (X013 counts them), 11 the last unit. The sums are only logged: no game change. The
 * PC: one plain call, its sum logged. X013 calls it only when the block is there (CART_CODE_READY) */
#define CT_FRC()            ((MEM8(0xFFFFFE12) << 8) | MEM8(0xFFFFFE13))
#if OPT_CART_CODE_TEST
CART_FN void cart_turn_test(s32 unit, const u8 *r)
{
#ifndef PLATFORM_PC
    typedef s32 (*ct_fn)(const u8 *, s32);
    u32 buf[CART_TEST_COPY / 4], fn, sr, t0, t1, t2, t3;
    s32 i, a = 0, b = 0, c = 0;
    fn = CART_FN_ADDR(cart_test_sum);
    for (i = 0; i < CART_TEST_COPY / 4; i++)
        buf[i] = ((const volatile u32 *)fn)[i];
    __asm__ volatile ("stc sr,%0" : "=r"(sr) : : "memory");
    __asm__ volatile ("ldc %0,sr" : : "r"(sr | 0xF0) : "memory");
    t0 = CT_FRC();
    for (i = 0; i < CART_TEST_LOOPS; i++) a += ((ct_fn)fn)(r, CART_TEST_BYTES);
    t1 = CT_FRC();
    for (i = 0; i < CART_TEST_LOOPS; i++) b += ((ct_fn)(fn | 0x20000000))(r, CART_TEST_BYTES);
    t2 = CT_FRC();
    for (i = 0; i < CART_TEST_LOOPS; i++) c += ((ct_fn)(u32)buf)(r, CART_TEST_BYTES);
    t3 = CT_FRC();
    __asm__ volatile ("ldc %0,sr" : : "r"(sr) : "memory");
    CART_LOG(0) = CART_LOG(0) + 1;
    CART_LOG(1) = a;
    CART_LOG(2) = b;
    CART_LOG(3) = c;
    if (a != b || a != c) CART_LOG(4) = CART_LOG(4) + 1;
    CART_LOG(5) = CART_LOG(5) + ((t1 - t0) & 0xFFFF);
    CART_LOG(6) = CART_LOG(6) + ((t2 - t1) & 0xFFFF);
    CART_LOG(7) = CART_LOG(7) + ((t3 - t2) & 0xFFFF);
    CART_LOG(8) = (u32)buf;
    CART_LOG(9) = fn;
    CART_LOG(11) = unit;
#else
    CART_LOG(1) = CART_CALL(cart_test_sum, s32, (const u8 *, s32))(r, CART_TEST_BYTES);
    CART_LOG(11) = unit;
#endif
}
#else
CART_FN void cart_turn_test(s32 unit, const u8 *r) { (void)unit; (void)r; }      /* (a build without the test has no caller) */
#endif

#endif
