/* The 4 MB RAM cartridge's map (cart1, 6 Dec 2026; docs/ENGINE_NOTES.md "The cartridge map"; the spells / skills plan
 * Work/runs/agents/2026-12-06_sspl_plan.md 4.0, phase P1). One owner per range; every user of the cartridge takes its
 * place from here, and its own header asserts that it stays inside it.
 *
 * The cartridge (Sega's 4 MB Extended RAM cartridge, ID byte 0x5C at 0x24FFFFFF) is A-bus CS0: 0x22400000-0x227FFFFF
 * cache-through, the same RAM cached at 0x02400000-0x027FFFFF. Data is read and written through the cache-through
 * addresses (a load by the CD's copy or by DMA never updates the SH-2's cache); code runs from the cached mirror. A range
 * a file is loaded into starts on a 2,048-byte boundary and is whole sectors long: 1ST's loads write whole sectors.
 *
 *   0x22400000  64 KB   CART_GFS_DIR      GFS's directory table when the text banks leave work RAM-L no room
 *                                         (BANK_DIR_ON_CART, banks.h BANK_DIR_CART; 1,621 entries x 12 = 19,452 B)
 *   0x22410000  64 KB   CART_SPECIALS     the Extended specials block, steps 1-3 (OPT_SPECIALS_CART; registry_specials.h
 *                                         SPEC_CART_ADDR: 6 / 14 / 22 KB used)
 *   0x22420000   4 KB   CART_SPELL_ROWS   Extended Spells phase 2: the spell records and extra rows (EXTENDED_SPELLS.md
 *                                         3.2: 1,296-1,528 B), a builder file loaded at boot
 *   0x22421000   2 KB   CART_SKILL_STATE  the Skill Tree: the working copy of the tree's state (skill tree spec v2 9.2: 544 B,
 *                                         save block 4) and the HQ abilities' once-per-battle flags (about 60 B)
 *   0x22421800   4 KB   CART_SKILL_TABLE  the Skill Tree: the static per-character effect table (60 x 15 steps, about
 *                                         1.4 KB), a builder file loaded at boot
 *   0x22422800   6 KB   CART_BATTLE       battle scope (plan 4.0, families F5 / K5 / F10): the timed effects, 64 units x
 *                                         CART_BATTLE_UNIT_BYTES, then the dead units' cells; cleared at a battle's start
 *   0x22424000 112 KB   CART_CODE         the code block (below): code that has no room in its module, from _CART.BIN
 *   0x22440000 3.5 MB   CART_RC           RAMCART_CACHE's read cache: header, entries, the ring (1st.c RC_HDR to RC_END); with
 *                                         OPT_EXTENDED_CHARS it ends 80 KB lower, at 0x227DC000 (CART_RC_END)
 *   0x227DC000  80 KB   CART_CHARS        Extended characters (OPT_EXTENDED_CHARS, char_ext.h): the records of ids 61 up, their
 *                                         force nibbles and friendship points, then the character data part (the build's _CHARS.BIN)
 *   0x227F0000  64 KB   (free tail)       the set-up's test cells (0x227F0000, 0x227FFFFC); 0x227F0800 is the Bestiary Trackers' (below)
 *   0x227F0800   6 KB   CART_BT           the Bestiary Trackers' counters (OPT_BESTIARY_TRACKERS; bestiary_trackers.h: 8 + 339 x 14 =
 *                                         4,754 B, save block 5), inside the free tail
 *   0x227F2000  54 KB   CART_ITEMS        Extended items' block (OPT_EXTENDED_ITEMS; item_block.h, xit2 22 Dec 2026): the rest of the free
 *                                         tail to 0x227FF800, whole sectors (the last sector keeps the set-up's test cell 0x227FFFFC); a
 *                                         file read whole at each start (step 2: the rows of ids 300 / 318-511, 4,688-5,120 B used, 3 sectors)
 *
 * 0x22420000-0x2243FFFF was proven unused before this map gave it out (cart1: the cart-watch tracing core's read, write and
 * execute marks over real play on the Definitive with every cartridge switch; docs/ENGINE_NOTES.md "The cartridge map").
 * NOT VERIFIED ON REAL HARDWARE: the cartridge's set-up is RAMCART_CACHE's rc_init (1st.c, Sega's Technical Bulletin 47);
 * a build with a cartridge user but without RAMCART_CACHE does no set-up (Beetle needs none). */
#ifndef CART_MAP_H
#define CART_MAP_H

#define CART_ID_BYTE            (*(volatile u8 *)0x24FFFFFF)      /* 0x5C: the 4 MB cartridge (0x5A 1 MB; anything else: none) */
#define CART_ID_4MB             0x5C
#define CART_PRESENT()          (CART_ID_BYTE == CART_ID_4MB)
#define CART_CACHED(a)          ((u32)(a) & 0x0FFFFFFF)  /* a cache-through cartridge address's cached mirror */

#define CART_GFS_DIR_ADDR       0x22400000
#define CART_GFS_DIR_BYTES      0x10000
#define CART_SPECIALS_ADDR      0x22410000
#define CART_SPECIALS_BYTES     0x10000
#define CART_SPELL_ROWS_ADDR    0x22420000
#define CART_SPELL_ROWS_BYTES   0x1000
#define CART_SKILL_STATE_ADDR   0x22421000
#define CART_SKILL_STATE_BYTES  0x0800
#define CART_SKILL_TABLE_ADDR   0x22421800
#define CART_SKILL_TABLE_BYTES  0x1000
#define CART_BATTLE_ADDR        0x22422800
#define CART_BATTLE_BYTES       0x1800
#define CART_BATTLE_UNITS       64
#define CART_BATTLE_UNIT_BYTES  64                      /* a unit's timed effects (P7 sets the layout); 4 KB of the 6 */
#define CART_CODE_ADDR          0x22424000
#define CART_CODE_BYTES         0x1C000
#define CART_SS_EXT_BYTES       0x800                   /* the code range's LAST 2 KB are not the block's (_CART.BIN stays under CART_CODE_USABLE): Spell Slots' record */
#define CART_CODE_USABLE        (CART_CODE_BYTES - CART_SS_EXT_BYTES)  /* extension when the build has the cartridge code block (spell_slots.h SS_EXT_ADDR, 360 B of them; ssr2, 8 Dec 2026) */
#define CART_SS_EXT_ADDR        (CART_CODE_ADDR + CART_CODE_USABLE)    /* 0x2243F800, cache-through; cleared once at the boot (1st.c s1st_cd_init) */
#define CART_RC_ADDR           0x22440000              /* 1st.c RC_HDR */
#define CART_CHARS_ADDR         0x227DC000              /* the top 80 KB of the read cache's room (cex2, 9 Dec 2026) */
#define CART_CHARS_BYTES        0x14000
#define CART_FREE_ADDR          0x227F0000              /* the free tail; with the switch off the read cache runs up to here */
#if OPT_EXTENDED_CHARS
#define CART_RC_END             CART_CHARS_ADDR         /* 1st.c RC_END */
#else
#define CART_RC_END             CART_FREE_ADDR
#endif
#define CART_END                0x22800000
#define CART_BT_ADDR            0x227F0800              /* the Bestiary Trackers' state, inside the free tail (above the set-up's test cell) */
#define CART_BT_BYTES           0x1800
#define CART_ITEMS_ADDR         0x227F2000              /* (xit2, 22 Dec 2026) Extended items' block (item_block.h): the free tail after the Trackers' */
#define CART_ITEMS_BYTES        0xD800                  /* to 0x227FF800: the last sector keeps the set-up's test cell (0x227FFFFC) */

/* who may use a range (ca3, 7 Dec 2026): the build switches that own it, space-separated. emu/cart_watch.py reads these lines as text
 * (with the range names above) and holds every range whose owners are all off in the build untouched: no read, write or run. The
 * free tail's owners are the users of the shared cart_setup() (its write and read-back at 0x227F0000 and 0x227FFFFC). The battle
 * store has no owner until its first user (plan 4.0, P7) names its switch here. Only these defines; nothing else uses them. */
#define CART_OWNERS_GFS_DIR     "BANK_DIR_ON_CART"
#define CART_OWNERS_SPECIALS    "SPECIALS_CART"
#define CART_OWNERS_SPELL_ROWS  "EXTENDED_SPELLS"
#define CART_OWNERS_SKILL_STATE "SKILL_TREE"
#define CART_OWNERS_SKILL_TABLE "SKILL_TREE"
#define CART_OWNERS_BATTLE      ""
#define CART_OWNERS_CODE        "CART_CODE RAMCART_CACHE"   /* (rcc2: the read cache's code is the block's, loaded without CART_CODE too) */
#define CART_OWNERS_RC          "RAMCART_CACHE"
#define CART_OWNERS_CHARS       "EXTENDED_CHARS"        /* (the read cache's, not this range's, with the switch off: emu/cart_watch.py joins them) */
#define CART_OWNERS_BT          "BESTIARY_TRACKERS"
#define CART_OWNERS_ITEMS       "EXTENDED_ITEMS"
#define CART_OWNERS_FREE        "RAMCART_CACHE SPECIALS_CART BANK_DIR_ON_CART CART_CODE EXTENDED_ITEMS"   /* (xit2: the item block is in it, CART_ITEMS) */

/* every range follows the one before, whole sectors, inside the cartridge */
_Static_assert(CART_GFS_DIR_ADDR + CART_GFS_DIR_BYTES == CART_SPECIALS_ADDR, "cart map: GFS directory / specials");
_Static_assert(CART_SPECIALS_ADDR + CART_SPECIALS_BYTES == CART_SPELL_ROWS_ADDR, "cart map: specials / spell rows");
_Static_assert(CART_SPELL_ROWS_ADDR + CART_SPELL_ROWS_BYTES == CART_SKILL_STATE_ADDR, "cart map: spell rows / skill state");
_Static_assert(CART_SKILL_STATE_ADDR + CART_SKILL_STATE_BYTES == CART_SKILL_TABLE_ADDR, "cart map: skill state / skill table");
_Static_assert(CART_SKILL_TABLE_ADDR + CART_SKILL_TABLE_BYTES == CART_BATTLE_ADDR, "cart map: skill table / battle store");
_Static_assert(CART_BATTLE_ADDR + CART_BATTLE_BYTES == CART_CODE_ADDR, "cart map: battle store / code block");
_Static_assert(CART_CODE_ADDR + CART_CODE_BYTES == CART_RC_ADDR, "cart map: code block / read cache");
_Static_assert(CART_RC_END <= CART_END, "cart map: the read cache past the cartridge");
_Static_assert(CART_CHARS_ADDR + CART_CHARS_BYTES == CART_FREE_ADDR, "cart map: Extended characters / free tail");
_Static_assert(CART_RC_ADDR < CART_CHARS_ADDR && ((CART_CHARS_ADDR | CART_CHARS_BYTES) & 0x7FF) == 0, "cart map: the characters' range off whole sectors");
_Static_assert(CART_BT_ADDR >= CART_FREE_ADDR + 4 && CART_BT_ADDR + CART_BT_BYTES <= CART_END - 4 && (CART_BT_ADDR & 0x7FF) == 0 &&
               (CART_BT_BYTES & 0x7FF) == 0, "cart map: the Bestiary Trackers' range: inside the free tail, off the set-up's test cells");
_Static_assert(CART_ITEMS_ADDR == CART_BT_ADDR + CART_BT_BYTES && CART_ITEMS_ADDR + CART_ITEMS_BYTES <= CART_END - 0x800 &&
               ((CART_ITEMS_ADDR | CART_ITEMS_BYTES) & 0x7FF) == 0, "cart map: Extended items' range: after the Trackers', whole sectors, off the set-up's last test cell");
_Static_assert(((CART_SPELL_ROWS_ADDR | CART_SPELL_ROWS_BYTES | CART_SKILL_STATE_ADDR | CART_SKILL_STATE_BYTES
                 | CART_SKILL_TABLE_ADDR | CART_SKILL_TABLE_BYTES | CART_BATTLE_ADDR | CART_BATTLE_BYTES
                 | CART_CODE_ADDR | CART_CODE_BYTES) & 0x7FF) == 0, "cart map: a range not on whole sectors");
_Static_assert(CART_BATTLE_UNITS * CART_BATTLE_UNIT_BYTES <= CART_BATTLE_BYTES, "cart map: the battle store's units");
/* the sizes the plan needs, with room (EXTENDED_SPELLS 3.2's largest, spec v2 9.2's 544 + 60, about 1.4 KB) */
_Static_assert(1528 <= CART_SPELL_ROWS_BYTES && 544 + 60 <= CART_SKILL_STATE_BYTES && 1440 <= CART_SKILL_TABLE_BYTES,
               "cart map: a range smaller than its user's plan");

/* ---- the code block (CART_CODE) ------------------------------------------------------------------------------------
 * Code that has no room in its module (X013, X007 are nearly full) is built into one file, _CART.BIN (decomp/s3/
 * cart_code.c, linked at the cached mirror CART_CODE_RUN by tools/decomp/cart_build.py with the build's switches), which
 * x002_main loads at each start into CART_CODE_ADDR (OPT_CART_CODE; the file id -DCART_CODE_FILE, as the specials block's),
 * and modules call its functions through the jump table at its start:
 *   +0    u32 CART_CODE_MAGIC 'CRTC'
 *   +4    u16 CART_CODE_VERSION, u16 the table's entries
 *   +8    u32 the bytes the block uses (header, table, code, read-only data; cart_build.py writes it)
 *   +12   u32 the file offset of the Extended Spells' rows (whole sectors, 2,048 bytes: tools/data/spells_block.py's block, which
 *         tools/decomp/cart_build.py appends after the code; x002_main copies it into CART_SPELL_ROWS_ADDR: registry_spells.h
 *         SPELL_ROWS_INSTALL); 0: none
 *   +16   48 bytes of run-time log, 0 in the file (the test switch OPT_CART_CODE_TEST writes CART_LOG; else unused)
 *   +64   u32 the table: function n's address (in the cached mirror), n = its CART_FUNCS position
 * The block has no state of its own (no .data, no .bss: the builder refuses them): its state goes in the map's data ranges
 * through their cache-through addresses. Its code may call 1ST by FN1ST, X002 / X003 by their export tables, and a module
 * only while that module is loaded (the block stays resident; the modules come and go). A scenario bank switch does not
 * reload it: the block is the same file in every directory of an image.
 * The PC (PLATFORM_PC) has no SH-2 code on the cartridge: CART_CALL is a plain call of the function, whose body the caller
 * includes (the CART_FN headers: static inline there), and CART_CODE_READY() is 1. */
#define CART_CODE_RUN           CART_CACHED(CART_CODE_ADDR)     /* 0x02424000: the block's link address */
#define CART_CODE_MAGIC         0x43525443u                     /* 'CRTC' */
#define CART_CODE_VERSION       1
#define CART_CODE_HDR           64                              /* the table's offset */
#define CART_LOG(i)             MEM32(CART_CODE_ADDR + 16 + 4 * (i))   /* the test log's words 0-11 */
#ifndef CART_CODE_FILE
#define CART_CODE_FILE          1208                            /* the file's id on the image (the builder names it:
                                                                   -DCART_CODE_FILE=N; this default is only so that the
                                                                   switch's code is compiled and measured without a build) */
#endif

/* the block's functions, in table order (append only: a module built with an older list must find its entries) */
#define CART_FUNCS(X) \
    X(cart_test_sum)            /* 0: the test function (cart_test.h; OPT_CART_CODE_TEST) */ \
    X(skill_tab)                /* 1: the status window's SKILL tab (skill_tab.h; OPT_SKILL_TREE; a stub without it) */ \
    X(cart_spell_row_ext)       /* 2: the 20-byte row of a spell id 74-127 (registry_spells.h spell_row_ext; OPT_EXTENDED_SPELLS; a stub without it) */ \
    X(cart_spell_rows_install)  /* 3: the Extended Spells' rows copied in from the block's tail (registry_spells.h; a stub without it) */ \
    X(cart_sk_clear)            /* 4: the skill state on the cartridge cleared (skill_state.h sk_clear; OPT_SKILL_TREE; a stub without it) */ \
    X(cart_ss_slot)             /* 5: a unit's spell slot k, id | level << 16 (spell_slots.h ss_slot; OPT_SPELL_SLOTS; a stub without it) */ \
    X(cart_ss_list)             /* 6: a unit's 8-entry slot list (spell_slots.h ss_list; OPT_SPELL_SLOTS; a stub without it) */ \
    X(cart_spell_x)             /* 7: the extra row's byte f of a spell id (registry_spells.h spell_x; OPT_EXTENDED_SPELLS; X003's x003_spell_x is the hook; a stub without it) */ \
    X(cart_spell_icons)         /* 8: the menu icon table (registry_spells.h spell_icon_table; X003's x003_spell_icons is the hook; a stub without OPT_EXTENDED_SPELLS) */ \
    X(cart_debug_menu)          /* 9: the retail debug menu (debug_room.h; OPT_DEBUG_ROOM; X003's x003_debug_menu is the hook; a stub without it) */ \
    X(cart_turn_test)           /* 10: X013's turn-end test (cart_test.h; OPT_CART_CODE_TEST; X013 has no call without it) */ \
    X(cart_chx_init)            /* 11: the Extended characters' header written, the state cleared if it is not this build's (char_ext.h; OPT_EXTENDED_CHARS; a stub without it) */ \
    X(cart_chx_clear)           /* 12: the Extended characters' state cleared and the header written (char_ext.h; a stub without it) */ \
    X(bt_hit)                   /* 13: a hit noted for the Bestiary Trackers (bestiary_trackers.h; OPT_BESTIARY_TRACKERS; a stub without it) */ \
    X(bt_rec)                   /* 14: a monster's counters record, for the Bestiary's page (a stub without it) */ \
    X(fxh_cram)                 /* 15: the shared colour hook for the effects (effect/fx_hook.h; OPT_FX_SHARED_HOOK; a stub without it) */ \
    X(rc_start)                 /* 16-26 (rcc2, 16 Dec 2026): RAMCART_CACHE's read cache (ramcart_cache.h; stubs without it): 16 the cache started (1ST's boot, RC_START) */ \
    X(rc_job_active)            /* 17: 1ST's s1st_load_job: the cached read under way */ \
    X(rc_job_copy)              /* 18: s1st_load_job: the cartridge's copy, a chunk a frame */ \
    X(rc_job_store)             /* 19: s1st_load_job: a finished first read kept */ \
    X(rc_job_hit)               /* 20: s1st_load_job: a cached read started */ \
    X(rc_cb_lookup)             /* 21: s1st_load_cb: the cache's decisions for a queued read */ \
    X(rc_cb_nsct)               /* 22: s1st_load_cb: the sectors a stream reads */ \
    X(rc_cb_end)                /* 23: s1st_load_cb: the stream's key, the read marked to be kept */ \
    X(rc_flush)                 /* 24: s1st_load_flush */ \
    X(rc_drop)                  /* 25: s1st_load_drop */ \
    X(rc_vdrop)                 /* 26: s1st_load_cb with SCENE_REREAD_SKIP: a read-ahead not started */ \
    X(wx_cart_set)              /* 27-29 (snow7, 17 Dec 2026): Changing Weather's code (weather.h WX_CART; stubs without it): 27 the roll and the indoor mark (X039's x039_weather is the hook) */ \
    X(wx_cart_resist)           /* 28: the weather's resistance change (X013's x013_wx_resist is the hook) */ \
    X(wx_snow_cell)             /* 29: whether a unit's map cell shows snow, the snow ground's list included (X013's x013_snow_target calls it) */ \
    CART_FUNCS_ITEMS(X)         /* 30 (xit2, 22 Dec 2026) with OPT_EXTENDED_ITEMS only: cart_item_block (below) */

/* (xit2, 22 Dec 2026) an entry only a switch's build has: CART_FUNCS's last, so a build without the switch keeps its table and block as
 * before (byte-identical). cart_build.py reads the #if below for the build's list. Entries appended later go before it. The PC has no
 * code block and keeps the switch off (item_block.h ITEM_BLOCK_ON): its run-time switch model cannot follow a macro with a value per arm */
#if OPT_EXTENDED_ITEMS && !defined(PLATFORM_PC)
#define CART_FUNCS_ITEMS(X)     X(cart_item_block)      /* Extended items' block read into CART_ITEMS and its header checked (item_block.h item_block_load; x002_main is the hook) */
#else
#define CART_FUNCS_ITEMS(X)
#endif

#define CART_ID_(name)          CART_ID_##name,
enum { CART_FUNCS(CART_ID_) CART_FN_COUNT };
#undef CART_ID_
_Static_assert(CART_CODE_HDR + 4 * CART_FN_COUNT <= 0x400, "cart map: the code block's table");

#ifdef CART_CODE_BUILD
/* cart_code.c: the block's own functions are ordinary (linked into the block) */
#define CART_FN                 __attribute__((noinline, used))
#elif defined(PLATFORM_PC)
/* the PC: the caller includes the body and calls it */
#define CART_FN                 static inline __attribute__((unused))
#else
/* a Saturn module: the body is not compiled in (the call goes through the table) */
#define CART_FN                 static inline __attribute__((unused))
#endif

#ifdef PLATFORM_PC
#define CART_CODE_READY()       1
#define CART_HOOK_READY()       1
#define CART_CALL(name, ret, args)      name
#define CART_CODE_LOAD()        ((void)0)
#else
/* the block is there: the 4 MB cartridge and the block's magic (no cartridge: the ID byte reads otherwise, nothing else is
 * read). A call site tests it before CART_CALL */
#define CART_CODE_READY()       (CART_PRESENT() && MEM32(CART_CODE_ADDR) == CART_CODE_MAGIC)
/* function `name`'s address (the table read through the cached mirror) and the call: CART_CALL(name, ret, (types))(args) */
#define CART_FN_ADDR(name)      (((const volatile u32 *)(CART_CODE_RUN + CART_CODE_HDR))[CART_ID_##name])
#define CART_CALL(name, ret, args)      ((ret (*) args)CART_FN_ADDR(name))
/* the block loaded (x002_main, with OPT_CART_CODE, after the specials block): 1ST's whole-file load (0x060124F4: id,
 * address; waited for) into CART_CODE_ADDR when the 4 MB cartridge is there. cart_build.py pads the file to whole sectors
 * and keeps it within CART_CODE_BYTES. Nothing in the SH-2's cache can be stale: nothing runs from or reads the block's
 * cached mirror before the first load, and a later load (the debug new game's second x002_main) writes the same bytes */
/* (xsfit, 18 Dec 2026) CART_CODE_AT_BOOT: 1ST's boot loads the block (RC_START below, s1st_main before its first read) in every build
 * with the code block (snow7 did it first for Changing Weather; the read cache, RAMCART_CACHE, loads it there in every build). Then:
 *   - x002_main does not load it again (CART_CODE_LOAD empty): the second load wrote the same bytes (the block is the same file in
 *     every directory); one whole-file read less at each start;
 *   - a hook may call the block without CART_CODE_READY's test (CART_HOOK_READY 1, as weather.h's hooks): such a build goes back to
 *     the system menu at the boot without the 4 MB cartridge (1st.c CART_ONLY_USERS: OPT_CART_CODE), and with it the block is in
 *     place before any module runs. With the owner's plan + Extended Spells + the read cache the all-in-one's X002 and X003 had no room
 *     for x002_main's load and the hooks' tests (X002 8 bytes, X003 4 bytes short: Work/runs/agents/2026-12-18_xsfit_handover.md).
 * Without the code block nothing calls it: CART_CODE_LOAD and RC_START are as before */
#if OPT_CART_CODE
#define CART_CODE_AT_BOOT       1
#else
#define CART_CODE_AT_BOOT       0
#endif
#define CART_HOOK_READY()       (CART_CODE_AT_BOOT || CART_CODE_READY())
#if CART_CODE_AT_BOOT
#define CART_CODE_LOAD()        ((void)0)       /* (snow7, xsfit) 1ST's boot loads the block in this build: RC_START below */
#else
#define CART_CODE_LOAD()        do { if (CART_CODE_FILE && CART_PRESENT())                                         \
                                         ((s32 (*)(s32, u32))FN1ST(0x060124F4))(CART_CODE_FILE, CART_CODE_ADDR); } while (0)
#endif
#endif

/* (rcc2, 16 Dec 2026) RAMCART_CACHE's code is the block's (ramcart_cache.h, entries 16-26). 1ST's boot (s1st_main, once the load
 * queue runs and before its first read) loads the block and starts the cache (rc_start: 1ST's hooks do nothing before), so the cache
 * sees every read of the boot as it did when its code was 1ST's (the first start, in x002_main, missed the boot's reads: the resident
 * modules X003 X005 X006 X025, read again at the first scene load, were then CD reads, about 50 + 16 frames: Work/jobq/rcc2_img_on2.log).
 * The read cache alone does not bring OPT_CART_CODE (that switch also moves the debug menu and Spell Slots' accessor to the block and
 * sends a build without the cartridge back to the system menu; the read cache is safe without one), so the block is loaded here for it
 * in every build; with OPT_CART_CODE x002_main loads it again later, as before (the same bytes). Without the 4 MB cartridge (its ID
 * byte) nothing is read, loaded or called. The PC has no cartridge (RAMCART_CACHE is fixed off there) */
#define CART_RC_MAGIC           0x52434331              /* 'RCC1': the read cache's header word 0 while it runs (ramcart_cache.h RC_MAGIC) */
#if OPT_RAMCART_CACHE && !defined(PLATFORM_PC)
#define RC_START()              do { if (CART_PRESENT() && CART_CODE_FILE) {                                       \
                                         ((s32 (*)(s32, u32))FN1ST(0x060124F4))(CART_CODE_FILE, CART_CODE_ADDR);    \
                                         if (MEM32(CART_CODE_ADDR) == CART_CODE_MAGIC)                              \
                                             CART_CALL(rc_start, void, (void))(); } } while (0)
#elif OPT_CART_CODE && !defined(PLATFORM_PC)
/* (snow7, 17 Dec 2026) Changing Weather's code in the block (weather.h WX_CART: the Definitive and the Enhanced edition): 1ST's boot
 * (s1st_main, the read cache's place above) loads the block and x002_main does not (CART_CODE_LOAD above is empty): with the owner's
 * plan, the debug menu and Changing Weather the all-in-one's X002 had no room for x002_main's load (fitcheck ALL: 136 bytes over,
 * Work/jobq/snow7_fit.log). The same file, read once per start as before, only earlier; nothing calls the block before x002_main.
 * (xsfit, 18 Dec 2026) every build with the code block (CART_CODE_AT_BOOT above): the Extended Spells beside the owner's plan had
 * the same lack of room in X002 and X003 without the read cache */
#define RC_START()              do { if (CART_PRESENT() && CART_CODE_FILE)                                          \
                                         ((s32 (*)(s32, u32))FN1ST(0x060124F4))(CART_CODE_FILE, CART_CODE_ADDR); } while (0)
#else
#define RC_START()              ((void)0)
#endif

#ifndef PLATFORM_PC
/* THE CARTRIDGE'S SET-UP (cart2, 6 Dec 2026; run once at the boot by 1ST's s1st_cd_init when any cartridge user is on, before
 * GFS): Sega's Saturn Technical Bulletin 47, "Extended RAM cartridge": the ID byte reads 0x5C for the 4 MB one (0x5A the 1 MB,
 * anything else none: then NOTHING more is read or written, the empty A-bus is left alone), 1 written as a word to the
 * initialisation address 0x257EFFFE, the A-bus set register 0x25FE00B0 = 0x23301FF0 (CS0 and CS1 only), the refresh register
 * 0x25FE00B8 = 0x13, then a write and read-back at both ends of the map's free top (0x227F0000, 0x227FFFFC). Returns 1 when the
 * cartridge is ready. UNVERIFIED ON REAL HARDWARE (Beetle needs none of it) */
/* (the pointer casts spelled out: this header can come in before sf3.h's MEM macros) */
#define CART_INIT_WORD          (*(volatile u16 *)0x257EFFFE)   /* the cartridge's initialisation address: 1 written as a word */
#define CART_ASR0               (*(volatile u32 *)0x25FE00B0)   /* SCU's A-bus set register */
#define CART_AREF               (*(volatile u32 *)0x25FE00B8)   /* SCU's A-bus refresh register */
static inline __attribute__((always_inline, unused)) s32 cart_setup(void)
{
    volatile u32 *lo = (volatile u32 *)0x227F0000, *hi = (volatile u32 *)0x227FFFFC;
    if (*(volatile u8 *)0x24FFFFFF != CART_ID_4MB)
        return 0;
    CART_INIT_WORD = 1;
    CART_ASR0 = 0x23301FF0;
    CART_AREF = 0x13;
    *lo = 0x12345678;
    *hi = 0x9ABCDEF0;
    return *lo == 0x12345678 && *hi == 0x9ABCDEF0;
}
#endif

#endif
