/* The cartridge code block, _CART.BIN (cart_map.h "the code block"; switch OPT_CART_CODE; cart1, 6 Dec 2026): linked at
 * CART_CODE_RUN (0x02424000, the cartridge's cached mirror) by tools/decomp/cart_build.py with the build's switches, loaded
 * by x002_main into CART_CODE_ADDR (0x22424000). Its first 64 bytes are the header, then the jump table: one word a
 * function, in cart_map.h's CART_FUNCS order. Each function's body is in its own header (CART_FN), so that the PC compiles
 * the same body into its caller. Nothing of the disc's is in it. */
#define CART_CODE_BUILD 1
#include "sf3.h"
#include "cart_map.h"
#include "cart_test.h"          /* entry 0: cart_test_sum; entry 10: cart_turn_test (x13m: after x03r's 7-9; its table slot comes from CART_FUNCS, X013 calls it) */
#if OPT_SKILL_TREE
#include "skill_tab.h"           /* entry 1: skill_tab (the SKILL tab) */
#else
CART_FN s32 skill_tab(u32 win, s32 unit, s32 mode, s32 arg) { (void)win; (void)unit; (void)mode; (void)arg; return 0; }   /* (a build without the Skill Tree has no caller) */
#endif
/* entries 2-4 (ssr2, 8 Dec 2026): the bodies X002 and 1ST had no room for with every cartridge switch and Spell Slots on; the callers
 * (x002_spell_row, x002_main, x002_new_game) test CART_CODE_READY() first */
#if OPT_EXTENDED_SPELLS
#include "registry_spells.h"
CART_FN u8 *cart_spell_row_ext(s32 id) { return spell_row_ext(id); }          /* entry 2 */
CART_FN void cart_spell_rows_install(void) { spell_rows_install(); }          /* entry 3 */
CART_FN s32 cart_spell_x(s32 id, s32 f) { return spell_x(id, f); }            /* entry 7 (x03r, 10 Dec 2026: X003's x003_spell_x, 164 bytes, is a hook) */
CART_FN const u32 *cart_spell_icons(const u32 *game) { return spell_icon_table(game); }   /* entry 8 (x003_spell_icons) */
#else
CART_FN u8 *cart_spell_row_ext(s32 id) { (void)id; return 0; }                /* (a build without the Extended Spells has no caller) */
CART_FN void cart_spell_rows_install(void) { }
CART_FN s32 cart_spell_x(s32 id, s32 f) { (void)id; (void)f; return 0; }
CART_FN const u32 *cart_spell_icons(const u32 *game) { return game; }
#endif
/* entry 9 (x03r): the retail debug menu's body, X003's x003_debug_menu a hook */
#if OPT_DEBUG_ROOM && !OPT_STRIP_DEBUG
#include "debug_room.h"
#else
CART_FN void cart_debug_menu(void) { }
#endif
#if OPT_SKILL_TREE
CART_FN void cart_sk_clear(void) { sk_clear(); }                              /* entry 4 (skill_state.h comes in with skill_tab.h) */
#else
CART_FN void cart_sk_clear(void) { }
#endif

/* entries 5-6 (ssr2, 8 Dec 2026): Spell Slots' accessor with the cartridge in the build: 1ST's two HELPERs (248 bytes of the sound library's
 * dead tail, which its relink needs as free parts) are not compiled then, and SS_GET / SS_LIST (spell_slots.h) call these. Same bodies */
#if OPT_SPELL_SLOTS
#include "spell_slots.h"
CART_FN u32 cart_ss_slot(s32 unit, s32 k) { return ss_slot(unit, CALLF(0x0602A084, u8 *, (s32))(unit), k); }
CART_FN s32 cart_ss_list(s32 unit, ss_entry_t *list)
{
    s32 k, n = 0;
    u32 v;
    for (k = 0; k < 8; k++) {
        v = cart_ss_slot(unit, k);
        list[k].id = (spell_t)v;
        list[k].lv = (u8)(v >> 16);
        if ((spell_t)v) n++;
    }
    return n;
}
#else
CART_FN u32 cart_ss_slot(s32 unit, s32 k) { (void)unit; (void)k; return 0; }
CART_FN s32 cart_ss_list(s32 unit, void *list) { (void)unit; (void)list; return 0; }
#endif

/* entries 7-8 (cex2, 9 Dec 2026): the Extended characters' header and clear (char_ext.h); X002's x002_main, x002_new_game and banks.c's
 * bank_enter call them (CHX_INIT_CALL, CHX_CLEAR_CALL) once the block is loaded */
#if OPT_EXTENDED_CHARS
#include "char_ext.h"
CART_FN void cart_chx_init(void) { chx_init(); }
CART_FN void cart_chx_clear(void) { chx_clear(); }
#else
CART_FN void cart_chx_init(void) { }
CART_FN void cart_chx_clear(void) { }
#endif

#if OPT_BESTIARY_TRACKERS
#include "bestiary_trackers.h"    /* entries 13 and 14: bt_hit, bt_rec (the Bestiary Trackers' counters) */
#else
CART_FN s32 bt_hit(s32 scen, s32 kind, s32 mon, s32 chr, s32 amount, s32 died) { (void)scen; (void)kind; (void)mon; (void)chr; (void)amount; (void)died; return 0; }   /* (a build without the Trackers has no caller) */
CART_FN u8 *bt_rec(s32 scen, s32 id) { (void)scen; (void)id; return 0; }
#endif

#if OPT_FX_SHARED_HOOK
#include "effect/fx_hook.h"      /* entry 15: fxh_cram (the shared colour hook for the effects) */
#else
CART_FN u32 fxh_cram(u32 src, s32 i, s32 n) { (void)i; (void)n; return src; }   /* (a build without the hook has no caller) */
#endif

/* entries 16-26 (rcc2, 16 Dec 2026): RAMCART_CACHE's read cache, which had no room left in 1ST (1ST's load queue keeps the hooks that call
 * them; 1ST's boot loads this block for them and starts the cache: cart_map.h RC_START) */
#if OPT_RAMCART_CACHE
#include "ramcart_cache.h"
#else
CART_FN void rc_start(void) { }                                               /* (a build without the cache has no caller) */
CART_FN u32 rc_job_active(void) { return 0; }
CART_FN u32 rc_job_copy(s32 *stat, s32 *bytes) { (void)stat; (void)bytes; return 0; }
CART_FN void rc_job_store(u32 rec, s32 bytes) { (void)rec; (void)bytes; }
CART_FN u32 rc_job_hit(u32 rec) { (void)rec; return 0; }
CART_FN u32 rc_cb_lookup(u32 rec, u32 slot) { (void)rec; (void)slot; return 0; }
CART_FN s32 rc_cb_nsct(u32 rec, u32 slot, s32 h, s32 nsct) { (void)rec; (void)slot; (void)h; return nsct; }
CART_FN void rc_cb_end(u32 rec, u32 slot) { (void)rec; (void)slot; }
CART_FN void rc_flush(void) { }
CART_FN void rc_drop(s32 id) { (void)id; }
CART_FN void rc_vdrop(s32 id) { (void)id; }
#endif

/* entries 27-29 (snow7, 17 Dec 2026): Changing Weather's code, which the all-in-one's X039 and X013 had no room for with the owner's plan
 * (weather.h WX_CART: the builder brings the code block with Changing Weather in the Definitive). The same bodies as the modules' (weather.h
 * wx_set and wx_resist_of, snow_ground.h snow_tex_of); X039's x039_weather, X013's x013_wx_resist and x013_snow_target call them */
#include "first_person.h"       /* fp_kind (wx_set) */
#define WX_DEFINE_SET 1
#include "weather.h"
#include "snow_ground.h"
#if WX_CART
CART_FN void wx_cart_set(s32 at) { wx_set(at); }
CART_FN s32 wx_cart_resist(s32 e) { return wx_resist_of(e); }
/* the cell part of X013's x013_snow_target (its snapshot tests stay there): the unit with record r stands on a cell of the block grid
 * (*0x060489AC: 16 x 16 blocks of 4 x 4 tile words, texture in the low byte) whose texture shows snow for the battle's map (game state
 * +0x1A), and is no flier (movement types 5 and 6) */
__attribute__((optimize("no-bit-tests")))
CART_FN s32 wx_snow_cell(const u8 *r)
{
    const u16 *g = (const u16 *)MEM32(0x060489AC);
    u32 x = r[0x7C], z = r[0x7E];
    if (!g || x > 63 || z > 63 || (u32)(r[0x51] - 5) < 2) return 0;
    return snow_tex_of(MEMS16(MEM32(0x0602A054) + 0x1A), g[((z >> 2) * 16 + (x >> 2)) * 16 + (z & 3) * 4 + (x & 3)] & 0xFF);
}
#else
CART_FN void wx_cart_set(s32 at) { (void)at; }                                 /* (a build without WX_CART has no caller) */
CART_FN s32 wx_cart_resist(s32 e) { (void)e; return 0; }
CART_FN s32 wx_snow_cell(const u8 *r) { (void)r; return 0; }
#endif

/* entry 30 (xit2, 22 Dec 2026), with OPT_EXTENDED_ITEMS only (cart_map.h CART_FUNCS_ITEMS: no entry, no stub without it): Extended
 * items' block read and checked (item_block.h); x002_main calls it at each start */
#if OPT_EXTENDED_ITEMS
#include "item_block.h"
CART_FN void cart_item_block(void) { item_block_load(); }
#endif

#define CART_ENTRY_(name)       (u32)name,

/* the header (cart_build.py writes +8, the bytes used) and the table */
__attribute__((section(".head"), used)) const u32 cart_code_head[CART_CODE_HDR / 4 + CART_FN_COUNT] = {
    CART_CODE_MAGIC, (CART_CODE_VERSION << 16) | CART_FN_COUNT, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,                        /* +16: the run-time log (CART_LOG) */
    CART_FUNCS(CART_ENTRY_)
};
