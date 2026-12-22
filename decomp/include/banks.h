/* The scenario layer: one engine running four scene sets (docs/SCENARIO_BANKS.md).
 *
 * A bank is one scenario's content: its scene table, the map from its own disc's file numbers to this disc's, its
 * story flags, its monsters, portraits, shops and new-game data. Bank 0 is S3's (the engine's own tables); banks 1-3
 * are S1's, S2's and the Premium Disc's, whose scene C (decomp/s1, s2, pd/scenes) keeps its own scene numbers, file
 * numbers, flag ids and monster ids. The layer switches the bank at New Game and at the chronological cut's
 * transitions, keeps the inactive banks' story flags and each force's gold and storage, and serves the ported scene
 * C's file loads, which SF3X sent through thunks in cartridge RAM.
 *
 * Behind OPT_SCENARIO_BANKS (options.h). Off, every name below that the scene C uses is the SF3X thunk's own address
 * (0x02431200 + 8 x (8 x source + routine)), so a file rewritten by tools/decomp/unthunk.py compiles to the same code
 * as before; on, it is the layer's function in work RAM (decomp/s3/banks.c). Nothing calls the layer yet: the module
 * hooks are listed in docs/SCENARIO_BANKS.md section 10.
 *
 * Every name here starts with bank_ / BANK_ / Bank, so the header can be included by any module or scene file.
 *
 * With the option on (12 Nov 2026), the layer is its own file, linked at BANK_LAYER_ADDR (tools/decomp/banks_build.py
 * `layer`), and every other build names its functions by the addresses of that link: banks_map.h (BANKSYM_<name>),
 * found on the include path the build adds (as 1st_map.h for GAME_LINKED). banks.c itself compiles with BANKS_SELF. */
#ifndef BANKS_H
#define BANKS_H

#include "sf3.h"
#include "registry_items.h"    /* the items' ids (ITEM_S1_*: BANK_ITEM_S1) */

/* ---- where the layer lives (docs/SCENARIO_BANKS.md section 8, 13.11) -------------------------------------------
 * The layer (code, state, the resident buffer) takes 1ST's directory table, 15,600 bytes, loaded by X002's main loop
 * at its start from file BANK_LAYER_FILE (the first file after S3's own on the disc: the builder puts it there).
 * GFS's directory table (12 bytes an entry, by file id) moves from there (0x514 entries) to BANK_DIR_TABLE:
 * - work RAM-L 0x0020B400-0x0020FFFF when every text bank on the disc ends before it (the translation's banks, at most
 *   0xB35C bytes). Text banks are the only loads into 0x00200000-0x0020FFFF (X002's scene loader, 1ST's X5SAMPLE at
 *   boot, X001's, X025-X027's and X046's banks); tools/decomp/banks_build.py checks every one on the disc;
 * - (17 Nov 2026) work RAM-L from 0x0020B800, BANK_DIR_HIGH (1ST built with it: banks_build.py high1st), when a bank
 *   ends past 0x0020B400 but by 0x0020B800 and the disc's files fit its 1,536 entries: Definitive S2 from the
 *   translation, its largest bank (_2T02D2) laid out tight (tools/text/x5lib.py compact: 47,068 bytes) and S2's files
 *   in S3's unused sprite-sheet places too (1,508 entries). The table starts on a sector's boundary, so a bank's load
 *   ends before it even if the read wrote its last sector whole;
 * - else (the original Japanese banks reach 0xFFD0) the RAM cartridge, BANK_DIR_ON_CART (the builder's choice, 1ST
 *   built with it): no 19 KB of work RAM, sound RAM or VDP RAM is free in every state of the original discs (measured
 *   12 Nov 2026 over 1,458 states, SCENARIO_BANKS.md 13.11), and S3 never uses the cartridge.
 * The layer finds the table and its size through GFS's directory descriptor (BANK_DIR_NOW, BANK_DIR_COUNT, which
 * s1st_cd_init fills), so one layer build serves every place */
#define BANK_LAYER_ADDR     0x06024620
#define BANK_LAYER_BYTES    0x3CF0                  /* to 0x06028310, 1ST's next variable */
#define BANK_LAYER_MAGIC    0x424E4B4C              /* 'BNKL': the layer's first word, once it is loaded */
#define BANK_LAYER_FILE     1186                    /* S3's files are 2-1185 */
#ifndef BANK_DIR_ON_CART
#define BANK_DIR_ON_CART    0
#endif
#ifndef BANK_DIR_HIGH
#define BANK_DIR_HIGH       0
#endif
#define BANK_DIR_RAML       (BANK_DIR_HIGH ? 0x0020B800 : 0x0020B400)   /* the table in work RAM-L: text banks end before it */
#define BANK_DIR_CART       0x22400000              /* the table on the RAM cartridge (A-bus CS0, cache-through) */
#define BANK_DIR_TABLE      (BANK_DIR_ON_CART ? BANK_DIR_CART : BANK_DIR_RAML)
#define BANK_DIR_ENTRIES    ((0x00210000 - BANK_DIR_RAML) / 12)     /* 1,621; 1,536 with BANK_DIR_HIGH (the cartridge: as RAM-L) */
#include "cart_map.h"       /* (the cartridge's place of the table: CART_GFS_DIR) */
_Static_assert(BANK_DIR_CART == CART_GFS_DIR_ADDR && BANK_DIR_ENTRIES * 12 <= CART_GFS_DIR_BYTES,
               "GFS's directory table left its range in cart_map.h");
#define BANK_DIR_NOW        MEM32(0x06024618)       /* GFS's descriptor {0, entries, table} at 0x06024610: its table */
#define BANK_DIR_COUNT      MEM32(0x06024614)       /* ... and its entries (1ST's BANK_DIR_ENTRIES; GFS leaves it) */
#define BANK_LAYER_READY    (MEM32(BANK_LAYER_ADDR) == BANK_LAYER_MAGIC)

/* ---- the scenarios' own items (data/registry/items.json, docs/REGISTRY.md: ids 0x12C-0x13D) -------------------
 * Their rows (24 bytes each, the source disc's own) sit at the end of X002's code region in the image's X002 build
 * (tools/decomp/banks_build.py writes them; the relink leaves nops there): X002's item-row look-up (export 41) reads
 * ids 300 and up from there. The S1 scene C names S1's items by the registry's ids with the option and by SF3X's
 * port's (0x1D0-0x1DB, which the port's data and the option-off builds keep) without.
 * (21 Dec 2026, xit1: the Extended items' step 1, options.h OPT_EXTENDED_ITEMS) One count: BANK_ITEM_COUNT, the ids the item tables
 * know: the merged 318 (registry_items.h ITEM_COUNT_MERGED: S3's 300, then S1's 12 and S2's 6), or with the Extension's 512 step every
 * id the item word holds (ITEM_ID_LIMIT). Every BANK_ITEM_* that depends on how many items there are follows it */
#define BANK_ITEM_FIRST     ITEM_COUNT_REFERENCE    /* 300, 0x12C: the first id past S3's table (0x0602D54C, 300 rows) */
#define BANK_ITEM_COUNT     (OPT_EXTENDED_ITEMS ? ITEM_ID_LIMIT : ITEM_COUNT_MERGED)
/* (22 Dec 2026, xit2: the Extension's step 2, its rows) the ids past S3's 300 come in two parts. The resident ones, S1's and S2's
 * 18 (BANK_ITEM_ROWS_N, the same with the Extension or without): their rows at the end of X002's code region, their text in X003's
 * table (BANK_ITEM_TEXT_*), their icon entries (BANK_X026_ITEM_ICONS), their counts a byte each (BANK_ITEM_COUNT_AT). And with the
 * Extension the block's (item_block.h, on the 4 MB cartridge): ids BANK_ITEM_BLOCK_FIRST to 511, BANK_ITEM_BLOCK_N rows: 318-511
 * (194) with the scenario layer, 300-511 (212, rows 300-317 empty) without it: the builds without the layer (the Definitive S3
 * single, S3's Base) have no resident rows */
#define BANK_ITEM_ROWS_N    (ITEM_COUNT_MERGED - BANK_ITEM_FIRST)   /* 18: S1's 12 (0x12C-0x137) and S2's 6 (0x138-0x13D) */
#define BANK_ITEM_ROWS      (0x0602D38C - BANK_ITEM_ROWS_N * 24)   /* X002's relinked code region ends at 0x0602D38C */
#define BANK_ITEM_BLOCK_FIRST (OPT_SCENARIO_BANKS ? ITEM_COUNT_MERGED : ITEM_COUNT_REFERENCE)
#define BANK_ITEM_BLOCK_N   (OPT_EXTENDED_ITEMS ? ITEM_ID_LIMIT - BANK_ITEM_BLOCK_FIRST : 0)
#define BANK_ITEM_S1(id)    (OPT_SCENARIO_BANKS ? (id) : (id) - 0x12C + 0x1D0)
#define BANK_ITEM_S2(id)    (OPT_SCENARIO_BANKS ? (id) : (id) - 0x138 + 0x1E0)   /* S2's 6 (SF3X's 0x1E0-0x1E5) */
/* the lists' last (the deals, the depot: X023, X026, X027, bprep, the layer's store merge): the last id the counts hold, 0x13D with the
 * layer, 0x12B without. (xit2) It stays there with the Extension until its step 3 gives ids 300-511 their counts: x002_count answers
 * -1 for an id it holds no count of, and the lists take any count that is not 0 (x023_deals_list's weapons, x026_depot_count's
 * items: every new id would be listed, past the lists' buffers) */
#define BANK_ITEM_LAST      ((OPT_SCENARIO_BANKS ? ITEM_COUNT_MERGED : ITEM_COUNT_REFERENCE) - 1)

/* Their text (12 Nov 2026). S3's item names (0x51C + id) run into the monster names at 0x648 and its descriptions
 * (0x3A6 + id) into the spell names, so the ids past 299 have no messages there; and the text banks can't take a
 * block of their own (the largest end 148 bytes before 0x0020B400, where the option puts GFS's directory table).
 * The name sites add BANK_ITEM_NAME_MSG to the id and the description sites BANK_ITEM_DESC_MSG: S3's bases without
 * the option; with it, marks (0x6000 + id, 0x6200 + id) that X003's message opening resolves (x003_open, x003_open2):
 * S3's ids to S3's messages, ids 300 on to the id's own text in X003's table, codes as they are (each its source
 * disc's own text, the builder's copy), which X003's two readers then return without decoding (a stream address in
 * work RAM-H, where a bank's is in work RAM-L). The table, near the end of X003's relinked code region (before the
 * data the relink keeps at 0x0603ACA4): u16 offsets from
 * its start of the names of ids 300-317, their descriptions, and an empty text (any later id); then the texts, each
 * 0-ended */
#define BANK_ITEM_NAME_MSG  (OPT_SCENARIO_BANKS ? 0x6000 : 0x51C)
#define BANK_ITEM_DESC_MSG  (OPT_SCENARIO_BANKS || OPT_WEAPON_RANK ? 0x6200 : 0x3A6)   /* (with OPT_WEAPON_RANK the mark
                                                       without the banks too: x003_open adds a weapon's ranks) */
#define BANK_ITEM_MARK      0x6000                  /* msg >= this: an item's text mark */
#define BANK_ITEM_TEXT_AT   (0x0603ACA4 - 0x6A0)    /* before X003's data island 0x0603ACA4 (its relinked region); 27 Nov 2026
                                                     * 0x620 -> 0x6A0: the US S1 disc's texts of ids 300-317 take 1,600 bytes */
#define BANK_ITEM_TEXT_N    (2 * BANK_ITEM_ROWS_N + 1)
/* a mark's text: S3's message (msg changed, 0 returned) or the address of the id's codes */
#define BANK_ITEM_OPEN(msg)                                                                                        \
    ((u32)(((msg) & ITEM_ID_MASK) - BANK_ITEM_FIRST) >= ITEM_ID_LIMIT - BANK_ITEM_FIRST                           \
     ? ((msg) = ((msg) & ITEM_ID_MASK) + ((msg) & 0x200 ? 0x3A6 : 0x51C), 0u)                                     \
     : BANK_ITEM_TEXT_AT + ((const u16 *)BANK_ITEM_TEXT_AT)[(u32)(((msg) & ITEM_ID_MASK) - BANK_ITEM_FIRST) < BANK_ITEM_ROWS_N \
                                                             ? ((msg) & ITEM_ID_MASK) - BANK_ITEM_FIRST + ((msg) & 0x200 ? BANK_ITEM_ROWS_N : 0) \
                                                             : 2 * BANK_ITEM_ROWS_N])

/* Their icons. ITEM_CG.DAT's offset tables (X011's and X021's, read through their data words 4 and 5, and X026's
 * own) have 300 entries, each followed by the module's variables; the builder gives each table 318: the spells'
 * table (300 bytes, just before the items') moves to the end of the module's code region and the items' table
 * starts 72 bytes earlier, ending where it ended. X011 and X021 by their data words alone; X026 names both tables
 * in its C (these addresses with the option). (X032's copy of the icon-menu library has no item table: its words
 * there are X032's own data, and its item menu is unused.) The appended icons: each its source disc's own, from
 * that disc's ITEM_CG.DAT; where S3's ITEM_CG.DAT has an icon with the same bytes the table points at it, the rest
 * follow S3's icons in the image's ITEM_CG.DAT (to 0x002E8000, where the leader's field sprite sheet loads) */
#define BANK_X026_SPELL_ICONS  (0x0607D5E4 - 300)   /* X026's code region ends at 0x0607D5E4 */
#define BANK_X026_ITEM_ICONS   (0x0607D758 - 4 * BANK_ITEM_ROWS_N)   /* 72 bytes earlier: the 18 appended entries */

/* Their counts in the depot and the deals (256 bytes each: S3's nibbles for 0-299 in bytes 0-149, byte counters
 * from 150 for the 22 items with row flag 0x80): ids 300 on take a byte each from the table's end down, 0-9 as
 * S3's other items (S3's counters reach 171) */
#define BANK_ITEM_COUNT_AT(k)  (255 + BANK_ITEM_FIRST - (k))

/* ---- banks --------------------------------------------------------------------------------------------------- */

/* (23 Nov 2026) the Synchronology's phase 1 (docs/SYNC_BATTLES.md "Phase 1"): the all-in-one built with its switch
 * table (banks_build.py BANKS_SYNC=1, in every stage's flags): the layer's switches at scene and battle ends in the
 * chronological order (BankTransition's `after`, BANK_TR_ANY), a bank's first entry with its new game's start
 * (BANK_TR_NEW_GAME), the new-game portal that starts the cut (BANK_PORTAL_CUT); the Campaign select's Synchronology
 * entry (campsel.h CAMPSEL_ACT_SYNC) and X002's new game following it (x002.c). 0 in every other build */
#ifndef BANK_SYNC
#define BANK_SYNC           0
#endif

#define BANK_S3             0       /* Scenario 3: the engine's own scene table and data */
#define BANK_S1             1       /* Scenario 1 (MK-81383) */
#define BANK_S2             2       /* Scenario 2 (GS-9188) */
#define BANK_PD             3       /* the Premium Disc (6106979) */
#define BANK_COUNT          4

/* the scenes X002 starts at: a boot (x002_main(1)) and a new game (export 10, entry 4): S3's title (0) and opening
 * (0x2B). The Premium Disc Standalone's X002 build takes the PD's own, read from the player's PD X002 by
 * tools/decomp/banks_build.py (27: its Mode Select, 14: X1HNSNOP), so it boots as the PD does (docs/PD_STANDALONE.md,
 * provisional: question 8.2). Every other build: these defaults, the original's constants */
#ifndef BANK_TITLE_SCENE
#define BANK_TITLE_SCENE    0
#endif
#ifndef BANK_NEW_GAME_SCENE
#define BANK_NEW_GAME_SCENE 0x2B
#endif

/* The Premium Disc's own behaviour where the user chose it for the PD content (docs/DECISIONS.md, "Premium Disc engine
 * differences", 20 Nov 2026; Work/analysis/pd_engine_differences_2026-11-17.md): 1 in the PD Standalone's builds
 * (tools/decomp/banks_build.py SCENARIOS['PD'] `defines`), 0 in every other build (the original's code, byte for byte).
 * - BANK_PD_MUSIC_PAUSE, difference 1 (1ST 0x0601293C, the sound pump): sound commands 0xF6 / 0xF7 pause and resume the
 *   music (the PD's: the sound library's hold and release of slot 0) instead of S3's overlay (the music ducked to volume
 *   1, songs on slot 1 over it, then faded back). The PD's own scenes send them only from its sound test (X1SEWIN).
 * - BANK_PD_IMPORT, difference 7 (X002 0x0602B3D4, export 32, the carry-over of an earlier scenario's save): a
 *   Scenario 3 save (0xF33x) copies its flag bytes 0-0x1FF whole and characters 0-58 (the PD's 59; character 59 stays
 *   the new game's), with no story set-up: S3's battle-won flags are not cleared, characters 7, 31 and 32 are not put in
 *   force 3, character 42 doesn't leave (PD X002 0x0602B3E0) */
#ifndef BANK_PD_MUSIC_PAUSE
#define BANK_PD_MUSIC_PAUSE 0
#endif

/* the first place name (scene k's: this + k; X003's text code 23, X018's debug scene select, X032's file details):
 * S3's 0x20A. The PD Standalone's text holds the PD's own numbering from 0x20A to 0x228 (tools/decomp/pd_base.py
 * TEXT_OWN): 0x20A is class 0x6B's name (Jane's, message 0x19F + class), its 30 scenes' names follow from 0x20B, as
 * on the PD (its X003 0x06039BE6, its X032); so its build sets 0x20B (docs/PD_STANDALONE.md 9.5) */
#ifndef BANK_PLACE_MSG
#define BANK_PLACE_MSG      0x20A
#endif
#ifndef BANK_PD_IMPORT
#define BANK_PD_IMPORT      0
#endif
/* BANK_PD_COMBAT, the PD's combat content (PD_STANDALONE.md 9.7, differences 32, 37, 38): X014's stage choice for the
 * Special Battles (map 0x16A: the PD's pairs {battle number, map} behind its stage records at 0x06099F9C), the effect
 * table of 78 spells (the PD's spells 74-77 at 0x06099F... see x014_effect_slot) and the model count 0x3C0; 1 in the PD
 * Standalone's build only (the Definitive's PD content will test the active bank instead) */
#ifndef BANK_PD_COMBAT
#define BANK_PD_COMBAT      0
#endif
/* BANK_PD_COMBAT: the Special Battles' map in this image's numbering (game state +0x1A). The PD's own is its file 0x16A
 * (PD_MAP.MPD); the Standalone's scene rows name the port's copy _PM016A.MPD, a file in an S3-only place (0x227 on the
 * 3 Dec 2026 build), so banks_build.py gives the id in the flags (plan.json's ids) and x014_stage_of tests it. Without the
 * flag the PD's own 0x16A */
#ifndef BANK_PD_STAGE_MAP
#define BANK_PD_STAGE_MAP   0x16A
#endif
/* (22 Nov 2026) a spell's name, message 0x4D2 + spell (X013's cast message, X003's text code 21). The PD has 77 spells
 * and S3's text 74 names, with the items' names right behind them (0x51C + item), so for the PD's spells 74-76 (Demon
 * Breath, Iom Beam, Poison Blow; the PD's own messages 0x3C0 + spell, 1034-1036) 0x4D2 + spell is an item's name. With
 * BANK_PD_COMBAT their names are BANK_PD_SPELL_MSG + spell - 74, ids the PD bank's text gives them (tools/port/
 * port_scenes.py, SOURCES['PD'] `spell_names`, from each bank's own copy of the PD's text): 0x2D1-0x2D3 are S3's debug
 * names of its scenes 30-32 (X018's debug scene select, 0x2B3 + scene: the PD's scenes are 0-29), which have no PD
 * counterpart (data/pd_standalone/shared_text.json: empty in the PD Standalone's text) and which no other code reads.
 * Off: 0x4D2 + spell, the original's code. In the Definitive (the PD's content a bank) the test becomes the active
 * bank's, as BANK_PD_COMBAT's (docs/PD_STANDALONE.md 9.7) */
#ifndef BANK_PD_SPELL_MSG
#define BANK_PD_SPELL_MSG   0x2D1
#endif
static inline __attribute__((always_inline)) s32 bank_spell_msg(s32 sp)
{
#if OPT_EXTENDED_SPELLS
    if (sp >= 74) return sp + (0x2D1 - 74);         /* (phase 5, EXTENDED_SPELLS.md 4.1: registry_spells.h SPELL_MSG_NAME_EXT; the PD's 74-76 are the same ids) */
#elif BANK_PD_COMBAT
    if ((u32)(sp - 74) < 3) return sp + (BANK_PD_SPELL_MSG - 74);
#endif
    return sp + 0x4D2;
}

/* SF3X's thunk source index of a scene set (patches/sf3x/src/cart/hooks.s): 0 S2, 1 S1, 2 PD */
#define BANK_THUNK_S2       0
#define BANK_THUNK_S1       1
#define BANK_THUNK_PD       2
#define BANK_THUNK(src, routine)  ((s32 (*)())(0x02431200 + 8 * (8 * (src) + (routine))))

/* the routines behind the thunks (unthunk.py's table) */
#define BANK_RT_LOAD_CB     0       /* 1ST 0x06012238 (id, to, offset, bytes, callback, argument) */
#define BANK_RT_WHOLE_CB    1       /* 1ST 0x0601249C (id, to, callback, argument) */
#define BANK_RT_LOAD        2       /* 1ST 0x060124BC (id, to): queued */
#define BANK_RT_PART        3       /* 1ST 0x060124DC (id, to, offset, bytes): queued */
#define BANK_RT_LOAD_WAIT   4       /* 1ST 0x060124F4 (id, to): loaded now */
#define BANK_RT_PART_WAIT   5       /* 1ST 0x06012510 (id, to, offset, bytes): loaded now */
#define BANK_RT_FORCE_LIST  6       /* X002 export 20 (mode, out), at most BANK_LIST_ROOM entries */
#define BANK_RT_VOICE       7       /* X039 export 0 (id, sector offset): a voice clip */

/* ---- the scene C's calls (tools/decomp/unthunk.py writes these names) ----------------------------------------
 * bank_<set>_<routine>: a file of that scene set's own disc, by its own number (mapped to this disc's by the layer).
 * bank_<set>_s3_<routine>: the same call where the number came from the engine (X002 export 6, the chapter file), so
 * it is S3's numbering already. SF3X's thunks mapped those too, as if they were the source disc's numbers (S1
 * X1DREAM, X1OPMOV; PD X1DREAM, X1F3BKUP, X1BTLPRE, X1OPMOV, X1OPPREM: the window palette from another file).
 * bank_<set>_x039_base: X039's load address as a value, which port_scenes.py turned into the voice thunk (PD
 * X1ENDING, X1SEWIN load X039 to 0x024312B8, over SF3X's scene API). */
#if OPT_SCENARIO_BANKS
#ifdef BANKS_SELF
s32 bank_s1_file_load_cb();
s32 bank_s1_file_load_whole_cb();
s32 bank_s1_file_load();
s32 bank_s1_file_load_part();
s32 bank_s1_file_load_wait();
s32 bank_s1_file_load_part_wait();
s32 bank_s1_voice_play();
s32 bank_s2_file_load_cb();
s32 bank_s2_file_load_whole_cb();
s32 bank_s2_file_load();
s32 bank_s2_file_load_part();
s32 bank_s2_file_load_wait();
s32 bank_s2_file_load_part_wait();
s32 bank_s2_voice_play();
s32 bank_pd_file_load_cb();
s32 bank_pd_file_load_whole_cb();
s32 bank_pd_file_load();
s32 bank_pd_file_load_part();
s32 bank_pd_file_load_wait();
s32 bank_pd_file_load_part_wait();
s32 bank_pd_voice_play();
s32 bank_force_list();
#else
#include "banks_map.h"
#define BANK_FN(name)                   ((s32 (*)())BANKSYM_##name)
#define bank_s1_file_load_cb            BANK_FN(bank_s1_file_load_cb)
#define bank_s1_file_load_whole_cb      BANK_FN(bank_s1_file_load_whole_cb)
#define bank_s1_file_load               BANK_FN(bank_s1_file_load)
#define bank_s1_file_load_part          BANK_FN(bank_s1_file_load_part)
#define bank_s1_file_load_wait          BANK_FN(bank_s1_file_load_wait)
#define bank_s1_file_load_part_wait     BANK_FN(bank_s1_file_load_part_wait)
#define bank_s1_voice_play              BANK_FN(bank_s1_voice_play)
#define bank_s2_file_load_cb            BANK_FN(bank_s2_file_load_cb)
#define bank_s2_file_load_whole_cb      BANK_FN(bank_s2_file_load_whole_cb)
#define bank_s2_file_load               BANK_FN(bank_s2_file_load)
#define bank_s2_file_load_part          BANK_FN(bank_s2_file_load_part)
#define bank_s2_file_load_wait          BANK_FN(bank_s2_file_load_wait)
#define bank_s2_file_load_part_wait     BANK_FN(bank_s2_file_load_part_wait)
#define bank_s2_voice_play              BANK_FN(bank_s2_voice_play)
#define bank_pd_file_load_cb            BANK_FN(bank_pd_file_load_cb)
#define bank_pd_file_load_whole_cb      BANK_FN(bank_pd_file_load_whole_cb)
#define bank_pd_file_load               BANK_FN(bank_pd_file_load)
#define bank_pd_file_load_part          BANK_FN(bank_pd_file_load_part)
#define bank_pd_file_load_wait          BANK_FN(bank_pd_file_load_wait)
#define bank_pd_file_load_part_wait     BANK_FN(bank_pd_file_load_part_wait)
#define bank_pd_voice_play              BANK_FN(bank_pd_voice_play)
#define bank_force_list                 BANK_FN(bank_force_list)
#endif
#define bank_s1_force_list              bank_force_list
#define bank_s2_force_list              bank_force_list
#define bank_pd_force_list              bank_force_list
/* S3-numbered ids: 1ST's loaders themselves */
#define BANK_1ST_LOAD_CB                ((s32 (*)())FN1ST(0x06012238))
#define BANK_1ST_WHOLE_CB               ((s32 (*)())FN1ST(0x0601249C))
#define BANK_1ST_LOAD                   ((s32 (*)())FN1ST(0x060124BC))
#define BANK_1ST_PART                   ((s32 (*)())FN1ST(0x060124DC))
#define BANK_1ST_LOAD_WAIT              ((s32 (*)())FN1ST(0x060124F4))
#define BANK_1ST_PART_WAIT              ((s32 (*)())FN1ST(0x06012510))
#define bank_s1_s3_file_load            BANK_1ST_LOAD
#define bank_s1_s3_file_load_wait       BANK_1ST_LOAD_WAIT
#define bank_s1_s3_file_load_part_wait  BANK_1ST_PART_WAIT
#define bank_s2_s3_file_load            BANK_1ST_LOAD
#define bank_s2_s3_file_load_wait       BANK_1ST_LOAD_WAIT
#define bank_s2_s3_file_load_part_wait  BANK_1ST_PART_WAIT
#define bank_pd_s3_file_load            BANK_1ST_LOAD
#define bank_pd_s3_file_load_wait       BANK_1ST_LOAD_WAIT
#define bank_pd_s3_file_load_part_wait  BANK_1ST_PART_WAIT
#define bank_s1_x039_base               0x060C0100
#define bank_s2_x039_base               0x060C0100
#define bank_pd_x039_base               0x060C0100
#else
#define bank_s1_file_load_cb            BANK_THUNK(BANK_THUNK_S1, BANK_RT_LOAD_CB)
#define bank_s1_file_load_whole_cb      BANK_THUNK(BANK_THUNK_S1, BANK_RT_WHOLE_CB)
#define bank_s1_file_load               BANK_THUNK(BANK_THUNK_S1, BANK_RT_LOAD)
#define bank_s1_file_load_part          BANK_THUNK(BANK_THUNK_S1, BANK_RT_PART)
#define bank_s1_file_load_wait          BANK_THUNK(BANK_THUNK_S1, BANK_RT_LOAD_WAIT)
#define bank_s1_file_load_part_wait     BANK_THUNK(BANK_THUNK_S1, BANK_RT_PART_WAIT)
#define bank_s1_force_list              BANK_THUNK(BANK_THUNK_S1, BANK_RT_FORCE_LIST)
#define bank_s1_voice_play              BANK_THUNK(BANK_THUNK_S1, BANK_RT_VOICE)
#define bank_s2_file_load_cb            BANK_THUNK(BANK_THUNK_S2, BANK_RT_LOAD_CB)
#define bank_s2_file_load_whole_cb      BANK_THUNK(BANK_THUNK_S2, BANK_RT_WHOLE_CB)
#define bank_s2_file_load               BANK_THUNK(BANK_THUNK_S2, BANK_RT_LOAD)
#define bank_s2_file_load_part          BANK_THUNK(BANK_THUNK_S2, BANK_RT_PART)
#define bank_s2_file_load_wait          BANK_THUNK(BANK_THUNK_S2, BANK_RT_LOAD_WAIT)
#define bank_s2_file_load_part_wait     BANK_THUNK(BANK_THUNK_S2, BANK_RT_PART_WAIT)
#define bank_s2_force_list              BANK_THUNK(BANK_THUNK_S2, BANK_RT_FORCE_LIST)
#define bank_s2_voice_play              BANK_THUNK(BANK_THUNK_S2, BANK_RT_VOICE)
#define bank_pd_file_load_cb            BANK_THUNK(BANK_THUNK_PD, BANK_RT_LOAD_CB)
#define bank_pd_file_load_whole_cb      BANK_THUNK(BANK_THUNK_PD, BANK_RT_WHOLE_CB)
#define bank_pd_file_load               BANK_THUNK(BANK_THUNK_PD, BANK_RT_LOAD)
#define bank_pd_file_load_part          BANK_THUNK(BANK_THUNK_PD, BANK_RT_PART)
#define bank_pd_file_load_wait          BANK_THUNK(BANK_THUNK_PD, BANK_RT_LOAD_WAIT)
#define bank_pd_file_load_part_wait     BANK_THUNK(BANK_THUNK_PD, BANK_RT_PART_WAIT)
#define bank_pd_force_list              BANK_THUNK(BANK_THUNK_PD, BANK_RT_FORCE_LIST)
#define bank_pd_voice_play              BANK_THUNK(BANK_THUNK_PD, BANK_RT_VOICE)
#define bank_s1_s3_file_load            bank_s1_file_load
#define bank_s1_s3_file_load_wait       bank_s1_file_load_wait
#define bank_s1_s3_file_load_part_wait  bank_s1_file_load_part_wait
#define bank_s2_s3_file_load            bank_s2_file_load
#define bank_s2_s3_file_load_wait       bank_s2_file_load_wait
#define bank_s2_s3_file_load_part_wait  bank_s2_file_load_part_wait
#define bank_pd_s3_file_load            bank_pd_file_load
#define bank_pd_s3_file_load_wait       bank_pd_file_load_wait
#define bank_pd_s3_file_load_part_wait  bank_pd_file_load_part_wait
#define bank_s1_x039_base               (0x02431200 + 8 * (8 * BANK_THUNK_S1 + BANK_RT_VOICE))
#define bank_s2_x039_base               (0x02431200 + 8 * (8 * BANK_THUNK_S2 + BANK_RT_VOICE))
#define bank_pd_x039_base               (0x02431200 + 8 * (8 * BANK_THUNK_PD + BANK_RT_VOICE))
#endif

/* S1's engine functions S3 lacks that the S1 scene C calls (docs/SCENARIO_BANKS.md 9.3: SF3X's port copied them to
 * cartridge RAM 0x02718000+, tools/port/transplant.py). The prototype's are C in the layer (banks.c; the doc's
 * section 10 places them in the S1 scene library: a resident copy costs about 400 bytes). Off, each name is SF3X's
 * address (tools/decomp/unthunk.py rewrites only the callee). The battle ones (S1 X007 0x060566C4, X012 0x0607230C,
 * 0x0607997C, the battle headers' terrain rules) are not done yet */
/* (22 Nov 2026) the active bank from another module: the layer's state byte (bank_campaign.bank, offset 1: the layer
 * exports the variable, banks_map.h), as a plain read; 0 (S3) with the layer off */
#if OPT_SCENARIO_BANKS && !defined(BANKS_SELF)
#define BANK_ACTIVE         (*(volatile u8 *)(BANKSYM_bank_campaign + 1))
#else
#define BANK_ACTIVE         0
#endif
/* (26 Nov 2026) the Synchronology's phase 2, line cuts (docs/SYNC_BATTLES.md "Phase 2"): a switch after a given line of
 * one scene, the other scenario's scene entered in the middle. The scene C holds both halves (no layer code: the layer's
 * switch is the move's, as in phase 1):
 * - the leaving scene, after its last line: bank_cut_out(k) is 1 when switch k (its done index, sync_cuts.h, from the
 *   table) is the next one of the cut (the Synchronology's mode, switch k - 1 fired, k not yet), and marks the cut's
 *   other half due (the campaign block's `cut` = k + 1: saved with the game, so a save made between the halves keeps
 *   it); the scene then writes what its skipped tail would have saved and makes the switch's move (bank_cut_move: the
 *   scene and entry, mode 999 in the leader's region word 1, as the scenes' own scripted changes do);
 * - the entering scene: bank_cut_in(k) (1 once, the mark cleared) at its cutscene's start, which then runs from its
 *   start with X022's skip flag holding the message it resumes at and the display off (bank_ff_start: x022.c ends it at
 *   that message, or the scene at its own point with bank_ff_end); bank_cut_due(k) tests the mark without clearing it.
 * 0 (no code) in every build without BANK_SYNC */
#if BANK_SYNC && OPT_SCENARIO_BANKS && !defined(BANKS_SELF)
#include "sync_cuts.h"
#define BANK_CAMP8(o)       (*(volatile u8 *)(BANKSYM_bank_campaign + (o)))
#define BANK_CUT_MARK       BANK_CAMP8(__builtin_offsetof(BankCampaign, cut))
#define BANK_DONE_BYTE(k)   BANK_CAMP8(__builtin_offsetof(BankCampaign, done) + ((k) >> 3))
#define BANK_DONE_BIT(k)    (BANK_DONE_BYTE(k) & (1 << ((k) & 7)))
/* switch k next: k - 1 fired, k not (one read when both bits share a byte: the scene files' room is tight) */
#define BANK_CUT_NEXT(k)    ((k) < 1 ? !BANK_DONE_BIT(k) : ((k) - 1) >> 3 == (k) >> 3 \
                             ? (BANK_DONE_BYTE(k) & (3 << (((k) - 1) & 7))) == 1 << (((k) - 1) & 7) \
                             : BANK_DONE_BIT((k) - 1) && !BANK_DONE_BIT(k))
#define bank_cut_out(k)     ((k) < BANK_TRANSITIONS && BANK_CAMP8(2) == BANK_MODE_CUT && BANK_CUT_NEXT(k) \
                             && (BANK_CUT_MARK = (u8)((k) + 1)))
#define bank_cut_due(k)     ((k) < BANK_TRANSITIONS && BANK_CUT_MARK == (k) + 1)
#define bank_cut_in(k)      (bank_cut_due(k) && !(BANK_CUT_MARK = 0))
/* (30 Nov 2026) any cut's other half due (the mark is not 0): a scene that ends only when none waits (S2's HQ: its
 * conversation has two out halves, the generals' blackout and Crewart's walk-off) */
#define bank_cut_pending()  (BANK_CUT_MARK)
/* (27 Nov 2026) bank_cut_out without the mark: switch k next (k - 1 fired, k not), for a cut whose two halves need no
 * mark: one with no other half (S2's switching point: the scene's own end, then the other bank from its resume point)
 * or an other half that knows itself by the switches done (S2's post-battle scene after switch k - 1 brought it in) */
#define bank_cut_next(k)    ((k) < BANK_TRANSITIONS && BANK_CAMP8(2) == BANK_MODE_CUT && BANK_CUT_NEXT(k))
/* (28 Nov 2026) bank_cut_next for a switch armed early (the table's armed_with: its `after` another switch's, a = that
 * done bit, sync_cuts.h SYNC_ARM_<cut>): bit a set, k not (S1's chapter cut, also in the waterfall's fallback) */
#define bank_cut_armed(k, a) ((k) < BANK_TRANSITIONS && BANK_CAMP8(2) == BANK_MODE_CUT && BANK_DONE_BIT(a) && !BANK_DONE_BIT(k))
/* (27 Nov 2026) the Synchronology's mode at all (a scene it drops: S2's scene 103) */
#define bank_sync_on()      (BANK_CAMP8(2) == BANK_MODE_CUT)
#else
#define bank_cut_out(k)     0
#define bank_cut_due(k)     0
#define bank_cut_in(k)      0
#define bank_cut_pending()  0
#define bank_cut_next(k)    0
#define bank_cut_armed(k, a) 0
#define bank_sync_on()      0
#endif
#define BANK_SKIP_MSG       (*(volatile s32 *)0x06023AF8)           /* X022's skip flag (FADE[2]) */
#define bank_cut_move(s, e) (*(volatile s16 *)(MEM32(0x0602A054) + 0x10) = (s), *(volatile s16 *)(MEM32(0x0602A054) + 0x12) = (e), \
                             ((volatile u32 *)MEM32(0x0602A06C))[1] = 999)
/* the scene's exit n from its set-up (slot 5): x008_field returns region word 1 at once, as the exit */
#define bank_cut_exit(n)    (((volatile u32 *)MEM32(0x0602A06C))[1] = (n))
#define bank_ff_start(m)    (BANK_SKIP_MSG = (m), ((void (*)(void))FN1ST(0x0600E6F2))())   /* SGL: the display off */
#define bank_ff_end()       (BANK_SKIP_MSG = 0, ((void (*)(void))FN1ST(0x0600E6E8))())     /* the display on */
#if OPT_SCENARIO_BANKS && !defined(BANKS_SELF)
#define bank_s1_x008_stat_pair          BANK_FN(bank_s1_x008_stat_pair)
#define bank_s1_x008_tex_free           BANK_FN(bank_s1_x008_tex_free)
#define bank_s1_x022_join               BANK_FN(bank_s1_x022_join)
#define bank_s1_x022_obj_lit            BANK_FN(bank_s1_x022_obj_lit)
#define bank_s1_zero                    BANK_FN(bank_s1_zero)
#endif
/* S1 X008 slot 10's data: the force members' field sprite parts (52 bytes a character: per promotion tier a file of
 * S1's own numbering, an offset and a size), which SF3X put at cartridge 0x027191DC behind the word 0x027191D8. On,
 * S1's X008 build (a swap) carries characters 0-20's (S1's whole roster, 1,092 bytes) at the end of X008's code
 * region, which ends at 0x0605B09C (tools/decomp/banks_build.py banks) */
#if OPT_SCENARIO_BANKS
#define BANK_S1_X008_PARTS              0x0605AC58
#define bank_s1_x008_parts              ((u32)BANK_S1_X008_PARTS)
#else
#define bank_s1_x008_parts              (*(volatile u32 *)0x027191D8)
#endif
#if !OPT_SCENARIO_BANKS
#define bank_s1_x008_stat_pair          ((s32 (*)())0x02718000)     /* S1 X008 0x0605B5CC */
#define bank_s1_x008_tex_free           ((s32 (*)())0x02718098)     /* S1 X008 0x0605B700 */
#define bank_s1_x022_join               ((s32 (*)())0x027180E0)     /* S1 X022 0x0607082C */
#define bank_s1_x022_obj_lit            ((s32 (*)())0x02718428)     /* S1 X022 0x0607140C */
#define bank_s1_zero                    ((s32 (*)())0x027191D4)     /* the port's return-0 stub */
#endif

/* the ported scene C lists the force into stack buffers of 60 entries: a full list has no end mark (SF3X enum_short) */
#define BANK_LIST_ROOM      60

/* ---- the game-state bytes and flags a bank keeps ------------------------------------------------------------- */

#define BANK_GS_LEADER      0x100   /* game state +0x100: the leader (X007 loses the battle when it falls) */
#define BANK_GS_SCENARIO    0x101   /* +0x101: the scenario the engine runs as (1 Synbios, 2 Medion, 3 Julian) */
#define BANK_GS_FORCE       0x102   /* +0x102: the controlled force */
#define BANK_GS_FRONT       0x103   /* +0x103: the front mode (from the scene row; kept for a mid-battle switch) */
#define BANK_GS_GOLD        0x0C    /* +0x0C: gold (u32), the controlled force's */
#define BANK_FLAGS_ADDR     0x06030FA0      /* the event flags: 4,096 bits */
#define BANK_DEPOT_ADDR     0x060311A0      /* the storage counts (256 bytes): the controlled force's */
#define BANK_STORY_FIRST    0x400   /* flags kept per bank: 0x400-0xFFF (0x000-0x0EF force nibbles, 0x100-0x1FF system and */
#define BANK_STORY_BYTES    384     /* 0x380-0x3FF battles won are shared; 0x200-0x37F are cleared on entry) */
#define BANK_TRANSITIONS    128     /* the chronological cut's transitions, each fired once */
#define BANK_FORCES         4       /* force values 1-4 (S3's 1-3 and a fourth group) */
#define BANK_STORES         4
/* (27 Nov 2026, SF3PC request 36) BANK_BB_SLOTS: the slot fields (owner, slot) are in the block; BANK_BB_OLD: the
 * game-state, story and pad fields of the build without the switch are. On the Saturn exactly one of them, as the
 * switch is; under PLATFORM_PC both always (the PC build holds the one layout, and OPT(BANK_BATTLES) at run time
 * chooses which fields the code uses: 0 the old ones, 1 and 2 the slots; the block's bytes are the sum of both) */
#if OPT_BANK_BATTLES || defined(PLATFORM_PC)
#define BANK_BB_SLOTS       1
#else
#define BANK_BB_SLOTS       0
#endif
#if !OPT_BANK_BATTLES || defined(PLATFORM_PC)
#define BANK_BB_OLD         1
#else
#define BANK_BB_OLD         0
#endif
#if BANK_BB_SLOTS
/* per-bank battle numbering (options.h OPT_BANK_BATTLES; docs/SCENARIO_BANKS.md section 15): the flags kept per bank
 * start at the battle-won flags 0x380 (the bytes 0x70-0x1FF of the flags, one run with the story flags), and at 2 the
 * rounds table (game state +0x120, by battle id & 0x7F) follows them in the slot; the game-state bytes +0x100..+0x103
 * (BankGame) come first in it. One slot per inactive bank: the active bank's are the live ones. A bank file's shared
 * list may name won flags then (0x380-0xFFF) */
#define BANK_WON_FIRST      0x380
#define BANK_SLOT_FLAGS     ((0x1000 - BANK_WON_FIRST) / 8)          /* 400 */
#define BANK_GS_ROUNDS      0x120
#define BANK_SLOT_ROUNDS    (OPT(BANK_BATTLES) >= 2 ? 128 : 0)
#define BANK_SLOT_GAME      4                                         /* the game-state bytes +0x100..+0x103 first */
#define BANK_SLOT_BYTES    (BANK_SLOT_GAME + BANK_SLOT_FLAGS + BANK_SLOT_ROUNDS)
#ifdef PLATFORM_PC
#define BANK_SLOT_BYTES_MAX (BANK_SLOT_GAME + BANK_SLOT_FLAGS + 128)  /* the PC block's slot size (level 2's) */
#else
#define BANK_SLOT_BYTES_MAX BANK_SLOT_BYTES
#endif
#define BANK_SLOTS          (BANK_COUNT - 1)
#endif

/* the game-state bytes +0x100..+0x103 of an inactive bank */
typedef struct {
    u8 leader, scenario, force, front;
} BankGame;

/* where a bank resumes when the cut comes back to it: scene + 1 (0: nowhere yet) and entry */
typedef struct {
    u16 scene1, entry;
} BankPlace;

/* a force's gold and storage while it isn't the controlled one */
typedef struct {
    u32 gold;
    u8 depot[256];          /* X002's counts: a nibble per item, a byte from 150 on for row flag 0x80 */
} BankStore;

/* (PWC1) the colour[] field is in the block: with OPT_SCENARIO_COLOURS on the Saturn, always on the PC (OPT(SCENARIO_COLOURS) chooses at
 * run time, as OPT(BANK_BATTLES) chooses the fields of its layouts) */
#ifdef PLATFORM_PC
#define BANK_COLOURS        1
#else
#define BANK_COLOURS        OPT_SCENARIO_COLOURS
#endif
/* a scenario's own start settings (OPT_CFG_START_WIN_COLOUR / _BRIGHT / _TRANS _<scenario>, the builder's Scenario Colours rows; 12, 8 and 8
 * on every original disc). The Premium Disc has no rows of its own: it starts with the System ones (the owner, 12 Dec 2026) */
#define BANK_START_WIN(b, what) ((b) == BANK_S1 ? OPT(CFG_START_WIN_##what##_S1) : (b) == BANK_S2 ? OPT(CFG_START_WIN_##what##_S2) \
                                 : (b) == BANK_PD ? OPT(CFG_START_WIN_##what) : OPT(CFG_START_WIN_##what##_S3))

/* (PWC2, the owner WC4 B) one scenario's window settings: the game state's Window Colour +0xF5, Brightness +0xF6, Transparency +0xF9 */
typedef struct { u8 colour, bright, trans; } BankWindow;

/* what the layer keeps between scenes, saved with the game (the save's campaign block, docs/SAVE_FORMAT.md 3.3) */
typedef struct {
    u8 version;                             /* BANK_CAMPAIGN_VERSION */
    u8 bank;                                /* the active bank */
    u8 mode;                                /* BANK_MODE_* */
    u8 entered;                             /* bit b: bank b entered at least once (its slots below hold its own) */
#if BANK_BB_OLD
    BankGame game[BANK_COUNT];              /* each bank's game-state bytes while inactive (in the slots with the switch) */
#endif
    BankPlace resume[BANK_COUNT];           /* each bank's resume point */
    u8 done[BANK_TRANSITIONS / 8];          /* transition k fired: bit k */
    u8 bind[BANK_FORCES + 1];               /* force f's store (0-3); [0] unused */
    u8 live;                                /* the store the live gold and storage belong to */
#if BANK_BB_SLOTS
    u8 owner[BANK_SLOTS];                   /* slot s holds bank owner[s] - 1's tables (0: free) */
    u8 slot[BANK_SLOTS][BANK_SLOT_BYTES_MAX]; /* an inactive bank's game-state bytes, flags 0x380-0xFFF and rounds */
#endif
#if BANK_BB_SLOTS && !BANK_BB_OLD
    u8 cut;                                 /* (BANK_SYNC) a line cut's other half due: its switch's done + 1, 0 none
                                             * (a padding byte before: the layout and size unchanged) */
#else
    u8 cut;                                 /* (BANK_SYNC) as above (was the first pad byte) */
    u8 pad[1];
    u8 story[BANK_COUNT][BANK_STORY_BYTES]; /* each bank's flags 0x400-0xFFF while inactive */
#endif
    BankStore store[BANK_STORES];
#if BANK_COLOURS
    BankWindow win[BANK_COUNT];             /* (PWC1/PWC2, OPT_SCENARIO_COLOURS) each INACTIVE bank's window settings (game state +0xF5 colour,
                                             * +0xF6 brightness, +0xF9 transparency); the active bank's are the live bytes. Last, so a block of
                                             * the layout before is a prefix: su_camp reads it with these bytes 0xFF, which bank_after_load
                                             * fills with the file's own settings */
#endif
} BankCampaign;
#define BANK_COLOUR_BYTES   (BANK_COLOURS ? BANK_COUNT * 3 : 0)

#ifdef PLATFORM_PC
#define BANK_CAMPAIGN_VERSION   (1 + OPT(BANK_BATTLES))   /* PC: one layout, so the version names the mode: 1 off, 2 and 3 the levels */
#elif OPT_BANK_BATTLES
#define BANK_CAMPAIGN_VERSION   2       /* the slots' layout: a block of another layout is not read (bank_after_load) */
#else
#define BANK_CAMPAIGN_VERSION   1
#endif
#define BANK_MODE_SINGLE    0       /* one scenario: transitions to other banks are off (detours still run) */
#define BANK_MODE_CUT       1       /* the chronological cut: transitions on */

/* ---- a bank's data (the bank file on the disc, docs/SCENARIO_BANKS.md section 3) ------------------------------ */

/* The file's head; offsets from the file's start, 0 for none. The resident part (the head up to `resident` bytes) is
 * read into the layer's buffer when the bank becomes active; the rest (new game, place names) when it is needed.
 * Big-endian, 4-aligned blocks, as the engine reads them with mov.l */
typedef struct {
    u32 magic;              /* BANK_MAGIC */
    u16 version;            /* BANK_FILE_VERSION */
    u8 bank;                /* BANK_S3 .. BANK_PD */
    u8 source;              /* the scene set whose file numbers the map takes (BANK_S1 ..; BANK_S3: no map) */
    BankGame first;         /* the game-state bytes on the bank's first entry */
    u32 resident;           /* bytes of the file the layer keeps while the bank is active */
    u16 rows;               /* scene table rows */
    u16 transitions;        /* transitions out of this bank */
    u16 portals;            /* scene numbers that lead into another bank or place */
    u16 swaps;              /* engine files the bank replaces */
    u16 shared;             /* story flags every bank shares (the outcomes one scenario passes on, CAMPAIGN.md) */
    u16 dir;                /* the bank's directory: its file id in the root directory, 0 = the root */
    u32 rows_at;            /* the scene table: rows x 16 bytes (X002's row: area, X1, battle id, X5, music, MPD,
                             * front mode, CHR; file ids of this disc) */
    u32 map_at;             /* {u16 runs, u16 pad, runs x {u16 first, u16 id}}: the source disc's files first ..
                             * (the next run's first - 1) are this disc's id, id + 1, .. (id 0xFFFF: not on this disc),
                             * runs by first, the first run's 0, the last run's past the source disc's last file with
                             * id 0xFFFF (12 Nov 2026: runs instead of one id a file, so S2's map fits the buffer) */
    u32 swaps_at;           /* swaps x {u16 engine file, u16 the bank's file}: X019 (monster stats), X022 (faces),
                             * X023 (shops), X033 (new-game rows), X007/X013/X014 (battle tables), FACE64M.DAT ... */
    u32 fronts_at;          /* {u16 count, u16 pad, count x 40 bytes}: X002's per-front maps (0x06030264's layout) */
    u32 npc_faces_at;       /* X002 export 67's {s16 key, u16 face, u16 face} table, key -1 ends it */
    u32 leader_faces_at;    /* {u16 S3 face, u16 the bank's face}, 0xFFFF ends it */
    u32 transitions_at;     /* transitions x BankTransition */
    u32 portals_at;         /* portals x BankPortal */
    u32 shared_at;          /* shared x u16 flag ids (0x400-0xFFF) */
    u32 new_game_at;        /* BankNewGame (not resident) */
    u32 places_at;          /* place names for the file menu: {u16 count, u16 offset per scene} (not resident) */
    u32 actor_faces_at;     /* {u16 actor, u16 the bank's face}, 0xFFFF ends it: speakers 0-60 whose portrait is the
                             * scene set's own (S1's actor 0x18, Benetram), X002 export 67 */
    u32 dirtab_at;          /* (1 Dec 2026, BANK_ALL) the bank's directory table baked in: 12-byte GFS entries (the
                             * layout GFS parses the ISO records into), sector-aligned, in the file's end; 0 without */
    u32 dirtab_n;           /* its entries (0: the switch reads the directory itself, as before) */
} BankFile;

#define BANK_MAGIC          0x42414E4B      /* 'BANK' */
#define BANK_FILE_VERSION   1

/* a transition of the chronological cut: the first time the game moves in this bank from scene `from` to `to` (a
 * warp or a scripted change), it goes to `bank`'s scene and entry instead, or (BANK_TR_RESUME) where `bank` was
 * left; the move it replaced becomes this bank's resume point. Same bank: a detour. With flag + 1 not 0, only while
 * that flag is set. A store action can come with it (the forces joining or parting at that point of the story).
 * (23 Nov 2026, the Synchronology's phase 1, BANK_SYNC: docs/SYNC_BATTLES.md "Phase 1") every switch is a scene's or
 * battle's end in the chronological order: `after` chains each to the one before it (its done index + 1), so only the
 * next switch is armed; `to` BANK_TR_ANY takes any move out of `from` (the end of a scripted scene); BANK_TR_NEW_GAME
 * in `bank` is the target bank's first entry, with its new game's start (bank_new_game, the campaign kept). Phase 2's
 * line cuts and phase 3's split battles are data of their own (a scene's cut list, the battle's continuation record);
 * the bank byte's bits 0x04-0x20 stay free for them */
typedef struct {
    u16 from, to;
    u16 scene, entry;
    u16 flag1;              /* flag + 1, 0 = no condition */
    u8 bank;                /* target bank | BANK_TR_RESUME | BANK_TR_NEW_GAME */
    u8 done;                /* its bit in BankCampaign.done */
    u8 store_action;        /* BANK_STORE_* or 0 */
    u8 store_a, store_b;    /* the forces it acts on */
    u8 after;               /* (BANK_SYNC) the transition that fires first: its done + 1; 0 none (was a pad byte, 0) */
} BankTransition;

/* (22 Dec 2026, wfi1) the Synchronology's transitions (BANK_SYNC: every transition is the switch table's, banks_build.py
 * sync_blocks) in 12 bytes instead of BankTransition's 16: the table sets no flag condition (flag1 was always 0) and its one
 * store action is BANK_STORE_MERGE_ALL on a move that keeps its scene and entry (SY4; store_b was always 0), so `merge` is
 * that merge's force a, 0 none. The same data, denser: with the owner's new waterfall order (its ends E1, E2' and the
 * alternation's A2) S2's resident part and its new game no longer fitted the layer's buffer (BANK_BUFFER_BYTES, 3 sectors:
 * S2's new game ended at 6,160 with 16-byte records, at 6,064 with these; docs/SCENARIO_BANKS.md section 13.5) */
typedef struct {
    u16 from, to;
    u16 scene, entry;
    u8 bank;                /* target bank | BANK_TR_RESUME | BANK_TR_NEW_GAME | BANK_TR_HOLD */
    u8 done;                /* its bit in BankCampaign.done */
    u8 merge;               /* BANK_STORE_MERGE_ALL into this force (with `entry` BANK_TR_KEEP), 0 none */
    u8 after;               /* the transition that fires first: its done + 1; 0 none */
} BankSyncTransition;

#define BANK_TR_RESUME      0x80
#define BANK_TR_NEW_GAME    0x40    /* (BANK_SYNC) the target bank's first entry: its new game's start, the campaign kept */
#define BANK_TR_ANY         0xFFFF  /* (BANK_SYNC) `to`: any move out of `from` */
/* (BANK_SYNC, 27 Nov 2026: the Synchronology's phase 3, split battles) with BANK_TR_RESUME: the leaving bank resumes at the
 * transition's own scene and entry (unused by a RESUME target) instead of the move's target: a battle cut to wait comes
 * back as itself (its continuation record, split.h), a scene cut in the middle comes back to its other half, a scene the
 * plan drops is passed over. The move only names the switch (the cut's scene sets one the original never makes) */
#define BANK_TR_HOLD        0x20
#define BANK_STORE_MERGE    1       /* force b's store joins force a's */
#define BANK_STORE_SPLIT    2       /* force a gets a store of its own again */
#define BANK_STORE_MERGE_ALL 3      /* (BANK_SYNC) every other force's store joins force a's, forces 1 up (the Synchronology's merge at
                             * Remotest, SY4); as a detour (the transition's bank is the active one) with `entry` BANK_TR_KEEP
                             * it only acts on the move, the scene and entry the game chose stay */
#define BANK_TR_KEEP        0xFFFF

/* a portal: scene number `number` in this bank leads to another bank's (or this bank's) scene and entry; with
 * BANK_PORTAL_NEW_GAME the target bank's new game runs first, and the portal opens only while a new game is armed
 * (X002's new game since the last save read: Complete's start from S3's name entry, 12 Nov 2026) */
typedef struct {
    u16 number;
    u8 bank, flags;
    u16 scene, entry;
} BankPortal;

#define BANK_PORTAL_NEW_GAME    1
#define BANK_PORTAL_CUT         2   /* (BANK_SYNC) with NEW_GAME: the new game is the chronological cut's (the Synchronology) */

/* a bank's new game: where it starts, who joins, the starting gold, the game state's version word (+0: the save's
 * layout, X002 0x0602B1D4); X033's start rows (32 bytes each, 0xFF ends them) are in the bank's own X033 build (a
 * swap), whose export 0 runs again when x033 names X033's file (the characters' names kept) */
typedef struct {
    u16 scene, entry;
    u32 gold;
    u32 version;            /* game state +0 (S1 0xF310, S2 0xF320, S3 0xF331) */
    u16 x033;               /* X033's file id (the engine's: the swap gives the bank's build), 0: not run */
    u8 joins;               /* how many ids follow */
    u8 ids[1];              /* (more follow, padded to 4) */
} BankNewGame;

/* ---- a bank's battle block (12 Nov 2026) -------------------------------------------------------------------------
 * The monster tables the battle modules read that a bank replaces and that don't fit in place in its builds of those
 * modules (docs/SCENARIO_BANKS.md section 13.8): in the bank's build of X007 (a swap; X007 runs every battle and stays
 * in memory through it), at a fixed place at the end of its code region. The modules read it while its magic is there,
 * so S3's own X007 (whose code region ends in nops there) and X008 in the field (its data there) leave every reader on
 * the engine's tables. Pointers are absolute; 0 = the engine's own. Big-endian, 4-aligned (tools/decomp/banks_build.py
 * `banks` writes it) */
#define BANK_BATTLE_ADDR    0x0605C400      /* X007's code region ends at 0x0605C608: 520 bytes */
#define BANK_BATTLE_MAGIC   0x42544C42      /* 'BTLB' */
typedef struct {
    u32 magic;              /* BANK_BATTLE_MAGIC */
    u16 bank;               /* BANK_S1 .. */
    u16 flags;              /* BANK_BT_* */
    u16 hud_file;           /* 0 (the bank's own HUD figures are appended to its build of ENEMY.CHP, file 0xC3: a swap) */
    u16 model_first;        /* the bank's own combat models: model_first .. + model_count - 1 (S3's are 0-0xD1, files
                             * 0x353 + m) are files model_files_at[m - model_first] (X014 0x06098CC4, export 76) */
    u16 model_count;
    u16 pad;
    u32 alias_at;           /* monster -> sprite alias byte pairs, 0xFF ends them (X005 export 39; S3's 0x06041824) */
    u32 sounds_at;          /* monster -> sound byte pairs, 0xFF ends them (X007 0x06056698; S3's 0x0605D6D4) */
    u32 models_at;          /* monster -> combat model byte pairs, 0xFF ends them (X014 0x06099DE0; S3's 0x0609CED0) */
    u32 model_files_at;     /* model_count u16 file ids */
} BankBattle;

#define BANK_BT_S1_RULES    1       /* S1's battles on S3's engine, as SF3X ran them: actors numbered as S1 does (X007
                                     * export 2), the key characters (0, 20, 31, 7) lose the battle only when deployed
                                     * (X007), S1's Titan breaks its arms (X013), front mode 2 deploys and loads the
                                     * whole force (X012, X007: S1's battle 28) */
#define BANK_BT_NO_SETS     2       /* the bank has no sprite sets of its own (S1: no ENEMYS.CHP, every monster's map
                                     * sprite is in its battle's sheet): no extra monsters preloaded (X007 0x06054A30) */
#define BANK_BT_S2_RULES    4       /* S2's battles on S3's engine (12 Nov 2026): S3's barrier for its bosses' class ids
                                     * (145, 162, 164, 166, 185, 187: X013 0x0608030C) not given, as S2's own X013 has no
                                     * such rule (those ids are S2 monsters of its own; SF3X's battle.c did the same);
                                     * (16 Nov 2026) S2's own rules of battles 68 and 77 (docs/S2_BATTLE_RULES.md B-E):
                                     * battle 68's table 4 deployed from the benched (X012), its spawn point and the
                                     * whole force's sprite sets (X012, X007's list), 68's and 77's returns by round
                                     * (X012); battle 69's (section 8 there: X007's mode-7 sprite list, X012's
                                     * stand-in look-up and S1's spells); a battle lost by the leader alone (the
                                     * layer's bank_key_record) */
#define BANK_BT_SLOTS_40    8       /* the bank's battle files end their slots at 40 (12 Nov 2026; S2's: S2's engine calls
                                     * none past it, and the file's own code begins where S3's files have slots 41-44):
                                     * X012's hooks 41, 43 and 44 take the answers S3's files give by default (-1; -1;
                                     * the unit), as SF3X's port did (its bank stubs). S3's engine called into S2's code
                                     * there: battle 201's endless talk and its stack overrun. (X007 calls slot 42 only in
                                     * front mode 4, which no S2 battle has: S2's are 0, 1, 2 and 7) */
#define BANK_BATTLE         ((const BankBattle *)BANK_BATTLE_ADDR)
#define BANK_BATTLE_READY   (OPT_SCENARIO_BANKS && BANK_BATTLE->magic == BANK_BATTLE_MAGIC)
#define BANK_BATTLE_S1      (BANK_BATTLE_READY && (BANK_BATTLE->flags & BANK_BT_S1_RULES))
#define BANK_BATTLE_S2      (BANK_BATTLE_READY && (BANK_BATTLE->flags & BANK_BT_S2_RULES))
#define BANK_BATTLE_SLOTS_40 (BANK_BATTLE_READY && (BANK_BATTLE->flags & BANK_BT_SLOTS_40))
/* (17 Nov 2026) an S1 or S2 battle: S3's rules keyed by a monster id that are no rule of S1's or S2's own engine stay
 * off there, as those ids are other monsters in their numbering (docs/BUGS_AND_FIXES.md section 2): no X019 ally pass
 * (X012 x012_battle_deploy: S2's Dessheren is 0xB7), no class-119 stage pick and no action shown on another unit (X007
 * x007_pick_class119, x007_action_subject: S1/S2's Masked Mage is 119, S2's Hedva 0xA3) */
#define BANK_BATTLE_S1S2    (BANK_BATTLE_READY && (BANK_BATTLE->flags & (BANK_BT_S1_RULES | BANK_BT_S2_RULES)))

/* (22 Nov 2026, the user, round 19: "if we know the gaiden will need it, worth resolving now") With per-bank battle numbering
 * (OPT_BANK_BATTLES, docs/SCENARIO_BANKS.md section 15) a Gaiden's or S1's / S2's battle may take an id S3's engine keys a rule
 * on (X012's battles 90, 99, 100, 101 and above 109, X019's 98 and 108, the won flags of S3's battles 95 and 107 in X027 and
 * X023): those rules (BANK_S3_RULES) then apply in S3's bank only. BANK_S3_PD_RULES: the rule on a monster id the Premium
 * Disc's own engine has too (X019's "Ally Dragon" pass, 0xB7), kept in the PD's bank as BANK_BATTLE_S1S2 keeps it (17 Nov).
 * Both are 1 without the option, so every build without it compiles to what it did */
#ifdef PLATFORM_PC
#define BANK_S3_RULES       (!OPT(BANK_BATTLES) || BANK_ACTIVE == BANK_S3)
#define BANK_S3_PD_RULES    (!OPT(BANK_BATTLES) || BANK_ACTIVE == BANK_S3 || BANK_ACTIVE == BANK_PD)
#elif OPT_BANK_BATTLES
#define BANK_S3_RULES       (BANK_ACTIVE == BANK_S3)
#define BANK_S3_PD_RULES    (BANK_ACTIVE == BANK_S3 || BANK_ACTIVE == BANK_PD)
#else
#define BANK_S3_RULES       1
#define BANK_S3_PD_RULES    1
#endif

/* (22 Nov 2026, OPT_FIX_BANK_VOICES) the monsters of S1's and S2's battles that are a character in the combat scenes,
 * of the four ids S3 gives X045's voice table and X014's party-model swap (0x70 White Dragon, 0x80 Edmund, 0x9C Marky,
 * 0xA7 Produn): the character the monster id is, or -1 for no voice and no swap. S2: Produn (0xA7) only; S1: Spiriel
 * (0x80; x045_bank_key reads her other S1 entry 0x54 as 0x80 since 23 Nov 2026, so S2's 0x54 has none, as S2's 0x80)
 * as character 0x35, her voice only (her model, since 23 Nov 2026 S3's party model, is the bank's data: the port
 * gives her character 0x35's halberd sub-model as a model of the bank's own, tools/port/port_scenes.py party_model,
 * SCENARIO_BANKS.md 16.4; no swap here). S3 and the Premium Disc (no battle block): all four.
 * id: MON_ID of the unit (the 16-bit id with OPT_WIDE_MONSTER_IDS) */
#define BANK_VOICE_CHR(id)  (BANK_BATTLE_S1 ? ((id) == 0x80 ? 0x35 : -1) : ((id) == 0xA7 ? 0x32 : -1))

/* ---- the layer ------------------------------------------------------------------------------------------------- */

#define BANK_SWAPS_MAX      16      /* engine files a bank replaces (their directory entries are swapped) */

#if !OPT_SCENARIO_BANKS
/* off: the names still declared (the hooks' code is dead, `if (OPT_SCENARIO_BANKS ...)`, and compiled away) */
#define BANKSYM_bank_reset          0
#define BANKSYM_bank_scene_request  0
#define BANKSYM_bank_new_game_arm   0
#define BANKSYM_bank_before_save    0
#define BANKSYM_bank_after_load     0
#define BANKSYM_bank_fronts         0
#define BANKSYM_bank_npc_faces      0
#define BANKSYM_bank_leader_face    0
#define BANKSYM_bank_actor_face     0
#define BANKSYM_bank_s1_numbering   0
#define BANKSYM_bank_s1_leave_out   0
#define BANKSYM_bank_s1_left_out    0
#define BANKSYM_bank_sound_pairs    0
#define BANKSYM_bank_extra_monster  0
#define BANKSYM_bank_sheet_members 0
#define BANKSYM_bank_key_record     0
#endif
#if !defined(BANKS_SELF)
/* the engine's calls (modules): the layer's functions at their link addresses, each called only once the layer is
 * loaded (BANK_LAYER_READY; X002's main loop loads it at its start) */
#define bank_reset          ((void (*)(void))BANKSYM_bank_reset)
#define bank_scene_request  ((s32 (*)(void))BANKSYM_bank_scene_request)
#define bank_new_game_arm   ((void (*)(void))BANKSYM_bank_new_game_arm)
#define bank_before_save    ((void (*)(void))BANKSYM_bank_before_save)
#define bank_after_load     ((s32 (*)(const BankCampaign *, u32))BANKSYM_bank_after_load)
#define bank_fronts         ((const u8 *(*)(u32 *))BANKSYM_bank_fronts)
#define bank_npc_faces      ((const u8 *(*)(void))BANKSYM_bank_npc_faces)
#define bank_leader_face    ((u32 (*)(u32))BANKSYM_bank_leader_face)
#define bank_actor_face     ((s32 (*)(u32))BANKSYM_bank_actor_face)
#define bank_s1_numbering   ((s32 (*)(void))BANKSYM_bank_s1_numbering)
#define bank_s1_leave_out   ((void (*)(u32, u32, u32))BANKSYM_bank_s1_leave_out)
#define bank_s1_left_out    ((s32 (*)(u32, u32))BANKSYM_bank_s1_left_out)
/* X007's battle reads (12 Nov 2026; through the layer, so X007's own code hardly grows: its relink keeps a function
 * before each data island it fits) */
#define bank_sound_pairs    ((const u8 *(*)(void))BANKSYM_bank_sound_pairs)
#define bank_extra_monster  ((s32 (*)(s32))BANKSYM_bank_extra_monster)
#define bank_sheet_members  ((s32 (*)(s32, s16 *))BANKSYM_bank_sheet_members)
#define bank_key_record     ((u8 *(*)(s32))BANKSYM_bank_key_record)
#endif

#if OPT_SCENARIO_BANKS && defined(BANKS_SELF)
/* S1's engine extras (above) */
s32 bank_s1_x008_stat_pair(s32 list, s32 now, s32 was, s32 row, s32 first, s32 y);
s32 bank_s1_x008_tex_free(void);
void bank_s1_x022_join(s32 id, s32 how);
void bank_s1_x022_obj_lit(s32 id, s32 on);
s32 bank_s1_zero(void);
/* X002's new game (export 10) arms the portals that start a bank's new game (BANK_PORTAL_NEW_GAME); reading a save
 * disarms them */
void bank_new_game_arm(void);
/* a speaker 0-60 whose portrait is the active bank's own (actor faces), else -1 */
s32 bank_actor_face(u32 actor);
/* S1's numbering of a scene's actors (X008 export 2 and its look-up by id): 1 in a bank of S1's scene set; X008 notes
 * which records of statics list i (0x06023AA0's four) it left out, frozen at placement as S1 numbered them */
s32 bank_s1_numbering(void);
void bank_s1_leave_out(u32 list, u32 record, u32 left);
s32 bank_s1_left_out(u32 list, u32 record);
/* X007's battle reads (the bank's battle block, BANK_BATTLE): a unit's sound by monster, the pairs (X007 0x06056698;
 * S3's 0x0605D6D4); the battle's extra monster kind k (X002 export 79; none in a bank without sprite sets of its own);
 * the members whose sheets a battle of front mode 0-2 loads (0, 1: the active members; 2: none, S1 and S2 the whole
 * force, benched too); a key character's
 * record for X007's defeat checks (0, 20, 31, 7: in S1's battles one not deployed reads as standing, in S2's every one
 * but the leader) */
const u8 *bank_sound_pairs(void);
s32 bank_extra_monster(s32 k);
s32 bank_sheet_members(s32 mode, s16 *list);
u8 *bank_key_record(s32 id);
/* the state (resident; banks.c) */
extern BankCampaign bank_campaign;

/* power-on and reset: bank 0 active, everything cleared */
void bank_reset(void);
/* the active bank */
u32 bank_current(void);
/* go to bank b at (scene, entry): the switch (section 7 of the doc). 0, or -1 when b has no bank file */
s32 bank_enter(u32 b, u32 scene, u32 entry);
/* X002's scene loop, before it reads the row: the cut's transitions and portals for the move from the scene that
 * ran last to game state +0x10. 2 when the bank changed, or its swapped files did since the last request (a save read
 * into a bank: X002 loads its module set again, the bank's builds), 1 when the move went elsewhere in the bank, else 0 */
s32 bank_scene_request(void);
/* a new game in bank b (after X002's own new-game clear and X033's set-up): the bank's start, joins, gold; `other`: X002's
 * new game ran another bank's X033 (the records cleared and the bank's X033 run; else it is not run again) */
void bank_new_game(u32 b, u32 mode, u32 other);
/* the save's campaign block: before a save is written (the live store written back), after one is read */
void bank_before_save(void);
s32 bank_after_load(const BankCampaign *saved, u32 version);
/* file ids: a source disc's id to this disc's (the map of the active bank, if it maps that source) */
u32 bank_file(u32 source, u32 id);
/* an engine file the active bank replaces, else id itself. (The prototype swaps the files' directory entries in GFS's
 * table instead, so no loader needs a hook: bank_swaps()) */
u32 bank_swap_file(u32 id);
/* the live gold and storage follow the controlled force (game state +0x102): after anything that changes it */
void bank_store_sync(void);
/* the scene event (the user, 11 Nov 2026): force b's store joins force a's (gold and items added); a split gives
 * force a a store of its own again, with the gold and items the scene names (none by default) */
void bank_store_merge(u32 a, u32 b);
void bank_store_split(u32 a, u32 gold);
/* the active bank's tables for the engine (0: the engine's own) */
const u8 *bank_rows(void);
const u8 *bank_fronts(u32 *count);
const u8 *bank_npc_faces(void);
u32 bank_leader_face(u32 s3_face);
#endif

#endif
