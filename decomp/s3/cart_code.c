/* The cartridge code block, _CART.BIN (cart_map.h "the code block"; switch OPT_CART_CODE; cart1, 6 Dec 2026): linked at
 * CART_CODE_RUN (0x02424000, the cartridge's cached mirror) by tools/decomp/cart_build.py with the build's switches, loaded
 * by x002_main into CART_CODE_ADDR (0x22424000). Its first 64 bytes are the header, then the jump table: one word a
 * function, in cart_map.h's CART_FUNCS order. Each function's body is in its own header (CART_FN), so that the PC compiles
 * the same body into its caller. Nothing of the disc's is in it. */
#define CART_CODE_BUILD 1
#include "sf3.h"
#include "cart_map.h"
#include "cart_test.h"          /* entry 0: cart_test_sum */
#if OPT_SKILL_TREE
#include "skill_tab.h"           /* entry 1: skill_tab (the SKILL tab) */
#else
CART_FN s32 skill_tab(u32 win, s32 unit, s32 mode, s32 arg) { (void)win; (void)unit; (void)mode; (void)arg; return 0; }   /* (a build without the Skill Tree has no caller) */
#endif

#if OPT_BESTIARY_TRACKERS
#include "bestiary_trackers.h"    /* entries 2 and 3: bt_hit, bt_rec (the Bestiary Trackers' counters) */
#else
CART_FN s32 bt_hit(s32 scen, s32 kind, s32 mon, s32 chr, s32 amount, s32 died) { (void)scen; (void)kind; (void)mon; (void)chr; (void)amount; (void)died; return 0; }   /* (a build without the Trackers has no caller) */
CART_FN u8 *bt_rec(s32 scen, s32 id) { (void)scen; (void)id; return 0; }
#endif

#define CART_ENTRY_(name)       (u32)name,

/* the header (cart_build.py writes +8, the bytes used) and the table */
__attribute__((section(".head"), used)) const u32 cart_code_head[CART_CODE_HDR / 4 + CART_FN_COUNT] = {
    CART_CODE_MAGIC, (CART_CODE_VERSION << 16) | CART_FN_COUNT, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,                        /* +16: the run-time log (CART_LOG) */
    CART_FUNCS(CART_ENTRY_)
};
