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

#endif
