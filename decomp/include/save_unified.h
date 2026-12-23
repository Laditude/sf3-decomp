/* The unified Definitive save (OPT_SAVE_UNIFIED; docs/SAVE_FORMAT.md section 11, the user's decisions of 23 Nov 2026,
 * rounds 21-23): one layout for every Definitive save, each scenario keeping its own version word (S1 0xF310, S2 0xF321,
 * S3 0xF331, the PD's Special Battle games 0xF332), compacted, not compressed: every field that is static disc data or
 * that the stat recompute writes is left out and rebuilt on load. The model, the census against the user's saves and
 * the builder's sizes: tools/save_unified.py (keep the two equal).
 *
 *   +0x0000  S3's layout as it is: the head (size - 8, the byte sum from +8, the word), the game state (0x1A0), the
 *            flags (0x200), the depot and deals (0x100 each), the friendship (0x6EA), 2 spare, the 60 monster records
 *            (0x2940, verbatim: a battle save's enemies)
 *   +0x35D8  60 character records of 83 bytes: each record's kept and battle bytes and its sex, in record order (su_runs)
 *   +0x494C  the mark, 32 bytes: "SF3D", format 2, layout 1, the scenario (the word's digit), bits (0 a battle save),
 *            8 Extension steps and 16 bytes of content bits (all 0 until those are built)
 *   +0x496C  the leader's name (14: the file menu's row and the directory comment), then the heroes' names (0, 7, 20:
 *            14 each; the only names a player gives)
 *   +0x49A4  the place's name (24: ASCII, 0-ended; format 2, 24 Nov 2026), the save's scene in its own scenario's names
 *            (round 19: "each scenarios own place names must show correctly"): the file menu shows it in any build
 *   +0x49BC  the build's blocks (SU_BLOCK_BYTES): 18,876 bytes without, 326 internal-memory blocks (S3's 421). Built: the
 *            storage block (stage h, the Storage Extension: SU_KEEP), then the waiting battle's continuation record
 *            (stage g, OPT_SPLIT_BATTLE: su_cont)
 *
 * Left out of each record (93 bytes) and rebuilt on load (su_load): +0x19-+0x23 (the class row's), the name (the text's, message 0x13A + id, as X033's new
 * game writes it; a hero's from the save), the specials +0x38-+0x43 (the class row's, for
 * each weapon skill's levels: x033_weapon_skill's rule), the class row's block +0x4E-+0x61, the zero fields (+0x44,
 * +0x46, +0x48-+0x4D, +0x72, +0x73, +0x7F, +0x9A, +0xAD) and, by X002's recompute, +0x2A, +0x2B, +0x85-+0x94, +0xA6,
 * +0xAA, +0xAB, +0xAE. The class rows come from X033's file (id 0x1DF, the active bank's build after X002's load has
 * switched the bank), read into the save buffer once its records are in RAM. Sex (+0x0F) is static too but kept: a
 * bank's X033 build holds only its own scenario's start rows (S1's 21: banks_build.py), so in the S1 and S2 banks
 * characters 21-59 have no start row to rebuild it from (their sex comes from S3's new game, run first).
 * An original S3 file (24,344 bytes, no mark) still loads as it is; an original S1 or S2 file (its own layout) is widened
 * into S3's (su_widen, stage c); a carry-over goes through su_import / su_carry (stage d: SAVE_FORMAT.md 11.2, 11.3). */
#ifndef SAVE_UNIFIED_H
#define SAVE_UNIFIED_H

#include "skill_state.h"                                /* OPT_SKILL_TREE: the characters' skill state (block 4) */
#include "registry_items.h"                             /* ITEM_ID_MASK (su_widen_body) */
#if OPT_BESTIARY_TRACKERS
#include "bestiary_trackers.h"                          /* OPT_BESTIARY_TRACKERS: the Bestiary's counters (block 5) */
#endif

#define SU_S3_BYTES     0x5F18                          /* the original S3 layout */
#define SU_CHARS_AT     0x35D8                          /* the character records (S3's place) */
#define SU_REC          0xB0
#define SU_CREC         83                              /* a record's kept and battle bytes, and its sex */
#define SU_C_LEVEL      4                               /* +0x13 in the 83 bytes (the file menu's reads) */
#define SU_C_CLASS      50                              /* +0x78 */
#define SU_MARK_AT      (SU_CHARS_AT + 60 * SU_CREC)    /* 0x494C */
#define SU_MARK         0x53463344                      /* "SF3D" */
#define SU_FORMAT       2                               /* (2: the place's name; 1, 23 Nov 2026, had none: refused) */
#define SU_LAYOUT       1                               /* the unified layout, 60 characters */
#define SU_NAME         14                              /* a name's bytes (+14 is always 0) */
#define SU_LEADER_AT    (SU_MARK_AT + 32)
#define SU_HERO_AT      (SU_LEADER_AT + SU_NAME)        /* characters 0, 7, 20 */
#define SU_PLACE_AT     (SU_HERO_AT + 3 * SU_NAME)      /* 0x49A4: the place's name */
#define SU_PLACE        24                              /* its bytes (23 characters and the 0) */
#define SU_BLOCKS_AT    (SU_PLACE_AT + SU_PLACE)        /* 0x49BC */
#define SU_PLACE_SCRATCH 0x4A00                         /* su_place: the bank file's sectors read into the buffer from here
                                                           (4 KB, behind the file before its blocks are written) */
/* x032_list: each listed unified file's place name, SU_PLACE bytes a record, in X032's 1,024 dead bytes behind its buffer
 * (SAVE_FORMAT.md 11.5.3: nothing reads or writes them); SU_PLACES_N records with room there (the record's +26: its entry
 * + 1). (22 Dec 2026, wfw1: the owner's WX3 A) in a build whose file is larger than the buffer (SU_BIG, below: the file is
 * read into those bytes) in the chapter sector instead, with the file menu's other lists (SU_LARGE_*) */
#define SU_PLACES       (SU_BIG ? SU_LARGE_PLACES : 0x06096674)
#define SU_PLACES_N     (SU_BIG ? 41 : 42)
/* the Storage Extension (stage h; options.h OPT_SAVE_KEEP_*, the user's decisions of 23 Nov 2026): the field groups
 * left out of the record that the build keeps instead of rebuilding, a bit each (record offset, bytes a character):
 *     1 the non-heroes' names +0x00 15 (characters but 0, 7, 20: the file holds theirs at SU_HERO_AT)
 *     2 the specials +0x38 12                       4 turns, HP and MP regeneration +0x19 3
 *     8 the resistances +0x1C 8                    16 the element row (the elemental damage bonus) +0x50 1
 *    32 the weapon types +0x5A 4                   64 the accessory types +0x5E 4
 *   128 the rest of the class row's block: slow and boost % +0x4E 2, movement type, AI class, weight, slots +0x51 9
 * (groups 4 and 8 the class row's +0x5C-+0x66, 16-128 its +0x67-+0x7A: su_fix_row's). In the file: the storage block,
 * the first of the build's blocks, {SU_BLK_STORAGE, version 1, u16 its data's bytes} then each group's bytes for every
 * character in turn (the groups in bit order), and the groups in the mark's first Extension step byte (+8): a build
 * without one of them refuses the file (su_refused); a file with fewer groups than the build is read, the others
 * rebuilt */
#define SU_KEEP         ((OPT_SAVE_KEEP_NAMES ? 1 : 0) | (OPT_SAVE_KEEP_SPECIALS ? 2 : 0) | \
                         (OPT_SAVE_KEEP_TURNS_REGEN ? 4 : 0) | (OPT_SAVE_KEEP_RESISTANCES ? 8 : 0) | \
                         (OPT_SAVE_KEEP_ELEMENT ? 16 : 0) | (OPT_SAVE_KEEP_WEAPON_TYPES ? 32 : 0) | \
                         (OPT_SAVE_KEEP_ACCESSORY_TYPES ? 64 : 0) | (OPT_SAVE_KEEP_CLASS_REST ? 128 : 0))
#define SU_KEEP_BYTES(g) (((g) & 1 ? 57 * 15 : 0) + ((g) & 2 ? 60 * 12 : 0) + ((g) & 4 ? 60 * 3 : 0) + \
                          ((g) & 8 ? 60 * 8 : 0) + ((g) & 16 ? 60 : 0) + ((g) & 32 ? 60 * 4 : 0) + \
                          ((g) & 64 ? 60 * 4 : 0) + ((g) & 128 ? 60 * 11 : 0))
/* the groups' runs in the record, as words {offset << 16 | bytes << 8 | group}, through the stack (stores, not a
 * .rodata block: the modules link none), in the file's order */
#define SU_KEEP_RUNS(t) do { \
    t[0] = 0x000F01; __asm__("" ::: "memory"); t[1] = 0x380C02; __asm__("" ::: "memory"); \
    t[2] = 0x190304; __asm__("" ::: "memory"); t[3] = 0x1C0808; __asm__("" ::: "memory"); \
    t[4] = 0x500110; __asm__("" ::: "memory"); t[5] = 0x5A0420; __asm__("" ::: "memory"); \
    t[6] = 0x5E0440; __asm__("" ::: "memory"); t[7] = 0x4E0280; __asm__("" ::: "memory"); \
    t[8] = 0x510980; __asm__("" ::: "memory"); } while (0)
#define SU_KEEP_N       9
#define SU_BLK_STORAGE  1                               /* a block's id (the campaign block, the continuation record: later) */
#define SU_MARK_KEEP    8                               /* the mark's byte of the stored groups */
#define SU_SCRATCH      0x060312A0                      /* the monster records in RAM: the storage block's data waits there
                                                           while the records unpack over it (X002's load rewrites them; a
                                                           new game's are 0 until a battle: su_carry clears them after) */
/* the waiting battle's continuation record (stage g; SAVE_FORMAT.md 11.1.2; the user, round 22: "we need the save to
 * always be availale"; decomp/include/split.h, decomp/s3/splitbtl.c, OPT_SPLIT_BATTLE, the Synchronology's split battles):
 * at run time in X039's reserved home (tools/decomp/x039_map.json: relinked builds, X039's code ends below it), in the file
 * as a block {SU_BLK_CONT, version 1, u16 SU_CONT_BYTES} after the storage block, copied whole on every save (byte 0 is
 * its state: 0 none, split.h's SPLIT_ARMED or SPLIT_VERSION), put back on every Continue, cleared by a carry-over and by a
 * file without one.
 * (22 Dec 2026, wfw1: the owner's WX3 "A)": the waterfall's restart point kept whole in a save) the block's version 2 holds
 * the waterfall's restart copy too (split.h SPLIT_RST, sync_fall.h: Synbios's battle B15 as it stood right after the
 * ambush's tail, 1,600 bytes), after the record: {SU_BLK_CONT, 2, u16 SU_CONT_BYTES + SU_RST_BYTES}, the record, the copy.
 * Saved on every save as the record is (byte 0 its state: 0 none, SPLIT_VERSION), put back on every Continue; a version 1
 * block (a file made before) puts back the record and clears the copy, as do a carry-over and a file without the block.
 * The layer's clear at a load (banks.c bank_after_load) leaves it to this for a Continue */
#define SU_BLK_CONT     3
#if OPT_SPLIT_BATTLE
#define SU_CONT_BYTES   1600                            /* split.h SPLIT_REC_MAX */
#define SU_RST_BYTES    1600                            /* the restart copy (split.h SPLIT_RST: SPLIT_REC_MAX) */
#define SU_CONT_VERSION 2                               /* 2: the record and the restart copy (wfw1); 1: the record only */
#ifdef SPLIT_REC_ADDR
#define SU_CONT_REC     SPLIT_REC_ADDR
#else
#define SU_CONT_REC     0x060C6D4C                      /* X039's reserved home (x039_map.json "reservations") */
#endif
#if defined(SPLIT_RST_ADDR)
#define SU_RST_REC      SPLIT_RST_ADDR
#elif defined(SPLIT_TMP_ADDR)
#define SU_RST_REC      (SPLIT_TMP_ADDR + 1600)         /* split.h SPLIT_RST_ADDR (the PC's -D place) */
#else
#define SU_RST_REC      (0x06001000 + 1600)             /* split.h SPLIT_RST_ADDR: the slave stack's unused depth */
#endif
#define SU_CONT_BLOCK   (4 + SU_CONT_BYTES + SU_RST_BYTES)
#else
#define SU_CONT_BYTES   0
#define SU_RST_BYTES    0
#define SU_CONT_REC     0
#define SU_RST_REC      0
#define SU_CONT_BLOCK   0
#endif
/* the campaign block (the Synchronology, BANK_SYNC; SAVE_FORMAT.md 11.1, the user's naming of 24 Nov 2026, round 31: its
 * games are SF3SYNC_nn): the scenario layer's campaign (banks.h BankCampaign: the active bank and the mode, the banks
 * entered, each inactive bank's game-state bytes, resume point and story flags, the switches done, the stores) as a block
 * {SU_BLK_CAMP, version 1, u16 its bytes} after the others, on every save of the build (every save of one build is one
 * size), read back on a Continue only when it is the cut's (su_camp). Its bytes in the file are the layer's, so a build
 * with another BankCampaign (OPT_BANK_BATTLES) reads no block of another size */
#define SU_BLK_CAMP     2
#if BANK_SYNC && OPT_SCENARIO_BANKS
#define SU_CAMP_BYTES   sizeof(BankCampaign)
#define SU_CAMP_BLOCK   (4 + SU_CAMP_BYTES)
#define SU_CAMP         ((u8 *)BANKSYM_bank_campaign)   /* +0 version, +1 the active bank, +2 the mode */
#define SU_SYNC         5                               /* the Synchronology's games as X032's scenario: SF3SYNC_nn */
#define SU_CUT          (BANK_LAYER_READY && SU_CAMP[2] == BANK_MODE_CUT)   /* the game is the cut's */
#else
#define SU_CAMP_BYTES   0
#define SU_CAMP_BLOCK   0
#endif
/* the Skill Tree's block (OPT_SKILL_TREE; Skill Tree phase 2, 6 Dec 2026; skill_state.h): the characters' skill state, {SU_BLK_SKILL,
 * version 1, u16 SU_SKILL_BYTES} + the 540 bytes the cartridge's SKILL_STATE holds after its head, on every save of the build
 * (the last block; written zero without the cartridge, so a file's size never changes), read back on every load: a file
 * without the block (an older game, an original file) clears the state, and the force's points are set by the rule of
 * skill_state.h (su_skill op 2). The mark's content byte SU_CONTENT_AT has SU_CONTENT's bit 0 */
#define SU_BLK_SKILL    4
#define SU_CONTENT_AT   16                              /* the mark's 16 content bytes (+16..+31) */
#if OPT_SKILL_TREE
#define SU_SKILL_BYTES  SK_DATA
#define SU_SKILL_BLOCK  (4 + SU_SKILL_BYTES)
#define SU_CONTENT      1
#else
#define SU_SKILL_BYTES  0
#define SU_SKILL_BLOCK  0
#define SU_CONTENT      0
#endif
/* the Bestiary Trackers' block (OPT_BESTIARY_TRACKERS; fu3, 8 Dec 2026; bestiary_trackers.h): the counters of the three scenarios' listed monsters,
 * {SU_BLK_BT, version 1, u16 SU_BT_BYTES} + the BT_DATA bytes the cartridge's CART_BT holds after its head, after the skill block (the last one),
 * on every save of the build (zeros without the cartridge), read back on every load and carry-over; a file without it clears the state. The
 * mark's content byte has bit 1 (value 2). The mark's format word SU_FORMAT is unchanged: a block is {id, version, size}, and a reader that
 * does not know an id steps over it by its size (the format version note, docs/SAVE_FORMAT.md 11.1) */
#define SU_BLK_BT       5
/* (16 Dec 2026, sm1, the owner's BT1 "Make trackers PC exclusive for now, so where ever works"; PC Native's option B, the lead's choice)
 * the PC (PLATFORM_PC) leaves the block out of the game save: X032's C runs at the Saturn addresses there, and the file with it (26,278
 * bytes in the all-in-one) would overrun its buffer as on the Saturn. The PC's save stays the size without the Trackers (a Saturn
 * image's file still) and the counters go in the .sf3sav container's wide key (SF3PC's savewide, a "bt_records" row) */
#if OPT_BESTIARY_TRACKERS && !defined(PLATFORM_PC)
#define SU_BT_BYTES     BT_DATA
#define SU_BT_BLOCK     (4 + SU_BT_BYTES)
#define SU_CONTENT_BT   2
#else
#define SU_BT_BYTES     0
#define SU_BT_BLOCK     0
#define SU_CONTENT_BT   0
#endif
#define SU_BLOCK_BYTES  ((SU_KEEP ? 4 + SU_KEEP_BYTES(SU_KEEP) : 0) + SU_CONT_BLOCK + SU_CAMP_BLOCK + SU_SKILL_BLOCK + SU_BT_BLOCK)
#define SU_BYTES        (SU_BLOCKS_AT + SU_BLOCK_BYTES) /* the file: 18,876 bytes */
/* (22 Dec 2026, wfw1: the owner's WX3 "A)", the restart copy in the save; the "larger-save route") X032's room for the file.
 * Its buffer is 24,344 bytes (0x0609075C-0x06096673, SU_BUF_BYTES); a file larger than that (SU_BIG: the Synchronology with
 * the record and the restart copy, 24,732 bytes with the owner's plan) is read and written over what lies behind it, so a
 * build with such a file moves what the file menu keeps there into the chapter sector (0x06097040, 2,048 bytes: X032 writes
 * it only at the end of its load menu and the layer only in bank_after_load, both after the file is read and taken; nothing
 * reads it while the file menu runs: SAVE_FORMAT.md 11.5.4): the place names (SU_PLACES, 41 records instead of 42), the
 * list's order table (ORDER, 328), the directory read (DIR, 720: 20 entries, the room the FIX_SAVE_DIR_ROOM fix asks for,
 * which this layout always takes) and the free name (NEW_NAME, 12). The file then has the 1,024 dead bytes and those
 * variables' 1,060 to FM_RECS (0x06096E98, which stays): 26,428 bytes, SU_ROOM. A build whose file is larger is not built
 * (the builder refuses it: catalog.py's save check) */
#define SU_BUF_BYTES    0x5F18                          /* X032's buffer: 24,344 bytes from 0x0609075C */
#define SU_BIG          (SU_BYTES > SU_BUF_BYTES)
#define SU_LARGE_PLACES 0x06097040                      /* the chapter sector: the place names, 41 x 24 */
#define SU_LARGE_ORDER  (SU_LARGE_PLACES + 41 * SU_PLACE)   /* 0x06097418: the order table, 328 */
#define SU_LARGE_DIR    (SU_LARGE_ORDER + 328)          /* 0x06097560: the directory read, 20 x 36 */
#define SU_LARGE_NAME   (SU_LARGE_DIR + 720)            /* 0x06097830: the free name, 12 (to 0x0609783B; FM_FORCE at 0x06097840) */
#define SU_ROOM         (SU_BIG ? 0x06096E98 - 0x0609075C : SU_BUF_BYTES)   /* 26,428 bytes, else 24,344 */
_Static_assert(SU_LARGE_NAME + 12 <= 0x06097840, "the file menu's moved lists run into FM_FORCE");
_Static_assert(SU_BYTES <= (0x06096E98 - 0x0609075C), "the save is larger than X032's room (26,428 bytes with the file menu's lists moved)");
#define SU_BLOCKS       ((SU_BYTES + 30 + 57) / 58)     /* internal memory's blocks for it: a 30-byte entry, 2 bytes a
                                                           block in its list, 58 of each 64 (S3's 24,344: 421) */
#define SU_X033         0x1DF                           /* X033's file (the bank's build through its swap) */
#define SU_X033_FROM    0x1000                          /* read from here (a sector): the class rows at +0x30 */
#define SU_X033_ROWS    (0x06079030 - 0x06078000 - SU_X033_FROM)   /* X033's CLASS_ROWS: 123-byte rows, 0xFF ends */
#define SU_X033_BYTES   (0x0607D4E6 - 0x06078000 - SU_X033_FROM)   /* to START_FORCE (not needed: sex is kept) */
#define SU_X033_PLACES  0x6000                          /* S1's and S2's X033 builds: their place-name block (on a sector,
                                                           banks_build.py place_block: 'PLC1', u16 count, u16 offsets) */
#define SU_PLACE_MAGIC  0x504C4331                      /* 'PLC1' */
#define SU_PLACE_READ   4096                            /* su_place's one read of the block (its first two sectors, into
                                                           SU_PLACE_SCRATCH's 4 KB; banks_build.py keeps the block in it) */

#define SU_X002_SAVE    CALLF(0x0602A168, s32, (u8 *))  /* X002 export 30: the game into the buffer, S3's layout */
#define SU_X002_LOAD    CALLF(0x0602A174, s32, (u8 *))  /* export 31: the buffer (S3's layout) into the game */
#define SU_X002_CARRY   CALLF(0x0602A180, s32, (u8 *))  /* export 32: an earlier scenario's save carried over (its word's
                                                           layout) */
#define SU_FLAGS        0x06030FA0                      /* the event flags (bytes 0-0x1D: the force nibbles) */
#define SU_RECORD       CALLF(0x0602A084, u8 *, (s32))  /* export 11: a character's record */
#define SU_RECOMPUTE    CALLF(0x0602A1B0, void, (s32))  /* export 36: the current stats recomputed */
#define SU_FLAG         CALLF(0x0602A090, s32, (u32))   /* export 12 */
#define SU_DECODE       CALLF(0x06036974, s32, (u32, u16 *))   /* X003 export 31: a message decoded into codes */
#define SU_LOAD_AT      CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* 1ST: part of a file loaded now */

#define SU_MEMCPY       CALLF(0x06020F08, void, (void *, const void *, u32))   /* 1ST's library: memcpy, memset */
#define SU_MEMSET       CALLF(0x06020EB4, void *, (void *, s32, u32))
#define SU_STRNCPY      CALLF(0x060210F0, u8 *, (u8 *, u8 *, s32))   /* strncpy (the rest zeroed) */
#define SU_COUNT_SET    CALLF(0x0602C1A0, s32, (u8 *, s32, s32))   /* X002: an item's count set in a counts table
                                                                     (the build's nibbles, rare bytes, own items) */
#define SU_COUNT        CALLF(0x0602C140, s32, (u8 *, s32))        /* X002: an item's count in one */
#define SU_ORIG_CHARS   0x23F8                          /* an original S1 or S2 file: its 21 or 40 character records,
                                                           after its 34 monster records at +0xC98 (X002 0x0602B1D4) */


/* The helpers live in X039 (decomp/s3/x039.c, HELPER() in the dead tails of pcm_feed_a's and pcm_channel_open's slots):
 * X039 is loaded by x002_main before any scene and stays (measured 23 Nov 2026, SAVE_FORMAT.md 11.5: written by nothing
 * from its load through the title, the file menu and a new game), so it is there whenever X032 runs, the PD's X032 too;
 * X032 has no packed room for them (its free bytes are pieces of 84 at most once its own changes are in). The ones X032
 * calls are named here by address (the relink pins a HELPER another build names: relink_modules.helper_pins), so each
 * must fit its slot in the packed build; the others (su_runs, su_fix, su_fix_row, su_widen, su_bytes, su_prepare,
 * su_rebuild: x039.c) are called by name inside X039 and may move. Keep the addresses equal to x039.c's HELPER marks */
#define SU_AT_SAVE      0x060C141C
#define SU_AT_LOAD      0x060C2DB0
#define SU_AT_PREFIX    0x060C1650
#define SU_AT_SUM_ADD   0x060C16A0
#define SU_AT_IMPORT    0x060C1BF0                      /* (pcm_make's dead tail: its C 332 of 664 bytes) */
#define SU_AT_REFUSED   0x060C1CB0                      /* (the same tail, after su_import's 192) */
#define SU_AT_CARRY     0x060C37C8                      /* (pcm_service's dead tail: its C 492 of 960 bytes, with
                                                           FIX_PCM_RETURN 500; 452 bytes) */
#define SU_AT_SLOT      0x060C1930                      /* (stage e; pcm_skip_a's dead tail after su_store: 104 bytes) */
#define SU_AT_PLACE_OUT 0x060C1998                      /* (the place names; the same tail after su_slot: 68 bytes) */
#ifdef SU_HELPERS                                       /* X039: the helpers' own C */
void su_runs(u8 *rec, u8 *cmp, s32 pack);
void su_fix(s32 c, u8 *buf, u8 *names);
void su_fix_row(s32 c, u8 *r, u8 *buf, u32 keep);
void su_keep(u8 *blk, u32 groups, u8 *recs);
void su_store(u8 *buf);
void su_prefix(u8 *name, s32 n, s32 orig);
u32 su_sum_add(const u8 *s);
void su_widen(u8 *buf, s32 counts);
void su_bytes(u8 *buf);
s32 su_prepare(u8 *buf, u8 *names, s32 mode);
void su_rebuild(u8 *buf, u8 *names);
void su_slot(u8 *sys, s32 n);
void su_place(u8 *buf);
void su_place_out(u32 w, const u8 *t);
void su_cont(u8 *buf, s32 op);
void su_camp(u8 *buf, s32 op);
void su_skill(u8 *buf, s32 op);
void su_bt(u8 *buf, s32 op);
#else                                                   /* X032: by address */
#define su_save         CALLF(SU_AT_SAVE, s32, (u8 *))
#define su_load         CALLF(SU_AT_LOAD, s32, (u8 *))
#define su_prefix       CALLF(SU_AT_PREFIX, void, (u8 *, s32, s32))
#define su_sum_add      CALLF(SU_AT_SUM_ADD, u32, (const u8 *))
#define su_refused      CALLF(SU_AT_REFUSED, s32, (const u8 *))
#define su_import       CALLF(SU_AT_IMPORT, s32, (u8 *))
#define su_carry        CALLF(SU_AT_CARRY, s32, (u8 *))
#define su_slot         CALLF(SU_AT_SLOT, void, (u8 *, s32))
#define su_place_out    CALLF(SU_AT_PLACE_OUT, void, (u32, const u8 *))
#endif

/* a file in the save buffer in the unified layout (an original S3 file has character 28's item words 3 and 4 there) */
static inline __attribute__((always_inline)) s32 su_is_unified(const u8 *s)
{
    return MEM32(s + SU_MARK_AT) == SU_MARK;
}

/* a listed file refused (greyed): an original file (no mark) of another size than its word names (SAVE_FORMAT.md
 * 11.3, 1: S1 12,904, S2 16,248, S3 24,344 bytes; SF3X's compressed saves have the originals' names and other sizes).
 * An original S1 or S2 file of its size is widened on load (stage c: su_widen) */
#define SU_REFUSED(s)   su_refused(s)                   /* (X039: X032's own room is short) */
static inline __attribute__((always_inline)) s32 su_refused_body(const u8 *s)
{
    u32 d = s[11] & 0xF0, n;
    if (su_is_unified(s))                               /* another format (1: no place's name; a newer one), or
                                                         * stored groups the build lacks */
        return s[SU_MARK_AT + 4] != SU_FORMAT || (s[SU_MARK_AT + SU_MARK_KEEP] & ~SU_KEEP) != 0;
    n = d == 0x10 ? 0x3268 : d == 0x20 ? 0x3F78 : d == 0x30 ? SU_S3_BYTES : 0;
    return n && MEM32(s) + 8 != n;
}

/* the Definitive's own sum for the PD's Special Battle saves (SF3_PREM_nn, word 0xF332; round 22: the original PD
 * refuses them): the byte sum from +8 plus "SF3D", for a unified file of that word only; an original SF3_PREM file
 * (no mark) keeps the original's sum, so the Definitive still reads it, and the original PD finds a unified one's sum
 * wrong (its broken entry) */
#define SU_SUM_ADD(s)   su_sum_add(s)                   /* (X039: X032's own room is short) */
#define SU_SUM_ADD_BODY(s) (MEM32((s) + 8) == 0xF332 && su_is_unified(s) ? SU_MARK : 0)

#ifdef SU_HELPERS                                       /* the helpers' bodies (X039) */
#include "wide_units.h"                                 /* the wide ids' unit planes where records are imported (su_import, su_carry) and the class compare */
/* su_prefix: a file name's prefix into NAME (stage c, names by game; SAVE_FORMAT.md 11.1.1): ORIG 0 the Definitive's
 * "SF3DEF", 1 the originals' "SFORCE3", then the scenario digit N (none for 0: every scenario's), ended. A byte at a
 * time (no string: the modules link no .rodata) */
static inline __attribute__((always_inline)) void su_prefix_body(u8 *name, s32 n, s32 orig)
{
    u8 *p = name;
    *p++ = 'S';
    *p++ = 'F';
    if (orig) {
        *p++ = 'O'; *p++ = 'R'; *p++ = 'C'; *p++ = 'E'; *p++ = '3';
    } else {
        *p++ = '3'; *p++ = 'D'; *p++ = 'E'; *p++ = 'F';
    }
    if (n) *p++ = n + '0';
    *p = 0;
}

/* su_runs: one record's kept and battle bytes and its sex (SAVE_FORMAT.md section 2 and 11.1: the bits of the six words
 * below, byte o of the record bit o) between the record and its 83 bytes: PACK 1 into cmp, 0 out of it. The words go through the stack, a
 * bit at a time (no variable shift: the SH-2's needs a libgcc helper the modules don't link) */
static inline __attribute__((always_inline)) void su_runs_body(u8 *rec, u8 *cmp, s32 pack)
{
    u32 bm[6], w = 0;
    s32 o;
    bm[0] = 0x01FF8000; __asm__("" ::: "memory");       /* (stores, not a .rodata block) */
    bm[1] = 0x00FFF3F0; __asm__("" ::: "memory");
    bm[2] = 0x000000A0; __asm__("" ::: "memory");
    bm[3] = 0x7FF3FFFC; __asm__("" ::: "memory");
    bm[4] = 0xFBE0001F; __asm__("" ::: "memory");
    bm[5] = 0x000093BF; __asm__("" ::: "memory");
    for (o = 0; o < SU_REC; o++, w >>= 1) {
        if (!(o & 31)) w = bm[o >> 5];
        if (w & 1) {
            if (pack) *cmp++ = rec[o];
            else rec[o] = *cmp++;
        }
    }
}

/* su_save: the game saved into buf (X002 export 30, S3's layout for every word with the option) and packed: the
 * leader's and the heroes' names kept, each record's 93 bytes after the first 0x35D8 (in place: each lands at or below
 * where it was read), the mark, the names. X002's result (-1: a word it doesn't know, nothing packed) */
static inline __attribute__((always_inline)) s32 su_save_body(u8 *buf)
{
    u8 names[4 * SU_NAME], *d = buf + SU_CHARS_AT;
    s32 res = SU_X002_SAVE(buf), c;
    if (res) return res;
#ifdef SU_SYNC
    /* (the Synchronology, P14 / P15 of 25 Nov 2026) the file's word the active scenario's, at +8 and in the game state
     * (+12): the cut's game state keeps the word of its first new game (S2's 0xF321) through every switch, so a save as
     * Synbios in S1's bank was listed "Scen. 2" and a load without the campaign block read it into S2's bank. The file
     * menu's "Scen." and the place, and the bank a reader without the block takes, are the active scenario's */
    if (SU_CUT)
        MEM32(buf + 8) = MEM32(buf + 12) = BANK_ACTIVE == BANK_S1 ? 0xF310 : BANK_ACTIVE == BANK_S2 ? 0xF321 : 0xF331;
#endif
    SU_MEMCPY(names, d + SU_REC * buf[12 + 0x100], SU_NAME);   /* the leader (one of the 60) */
    SU_MEMCPY(names + SU_NAME, d, SU_NAME);
    SU_MEMCPY(names + 2 * SU_NAME, d + SU_REC * 7, SU_NAME);
    SU_MEMCPY(names + 3 * SU_NAME, d + SU_REC * 20, SU_NAME);
    for (c = 0; c < 60; c++) su_runs(buf + SU_CHARS_AT + SU_REC * c, d + SU_CREC * c, 1);
    d = buf + SU_MARK_AT;
    SU_MEMSET(d, 0, 32);
    MEM32(d) = SU_MARK;
    if (SU_CONTENT | SU_CONTENT_BT) d[SU_CONTENT_AT] = SU_CONTENT | SU_CONTENT_BT;      /* (the skill tree's and the Bestiary Trackers' content bits) */
    d[4] = SU_FORMAT;
    d[5] = SU_LAYOUT;
    d[6] = (MEM32(buf + 8) >> 4) & 15;                  /* the scenario */
    d[7] = SU_FLAG(0x103) ? 1 : 0;                      /* a battle save */
    SU_MEMCPY(d + 32, names, 4 * SU_NAME);
    su_place(buf);                                      /* the place's name (before any block: its scratch) */
    if (SU_KEEP) su_store(buf);                         /* the storage block (stage h) */
    if (SU_CONT_BLOCK) su_cont(buf, 1);                 /* the continuation record (stage g) */
    if (SU_CAMP_BLOCK) su_camp(buf, 1);                 /* the campaign block (the Synchronology) */
    if (SU_SKILL_BLOCK) su_skill(buf, 1);               /* the skill tree's block */
    if (SU_BT_BLOCK) su_bt(buf, 1);                     /* the Bestiary Trackers' block (the last one) */
    return 0;
}

/* su_camp (the Synchronology, BANK_SYNC): OP 1 the layer's campaign into the file's block, after the others (a save). OP
 * 0 a Continue, before the records unpack over the blocks: the file's block (found among them by the file's size) into
 * the layer's campaign when it is the cut's (mode BANK_MODE_CUT, the layer's version), the area unknown when it names
 * another bank (as bank_after_load sets it for a bank change); X002's load then hands the layer its own campaign
 * (x002_load with BANK_SYNC), which it keeps. Otherwise, and OP 2 (an import's load, an original file), the campaign is
 * marked unread (version 0), so the layer takes the bank by the version word as before. The sizes read a byte at a time
 * (a storage block of odd size leaves the next one unaligned) */
#ifdef SU_SYNC
static inline __attribute__((always_inline)) void su_camp_body(u8 *buf, s32 op)
{
    u8 *p = buf + SU_BLOCKS_AT, *end = buf + MEM32(buf) + 8;
    u32 n;
    if (op == 1) {
        p += (SU_KEEP ? 4 + SU_KEEP_BYTES(SU_KEEP) : 0) + SU_CONT_BLOCK;
        p[0] = SU_BLK_CAMP;
        p[1] = 1;
        p[2] = SU_CAMP_BYTES >> 8;
        p[3] = SU_CAMP_BYTES & 0xFF;
        SU_MEMCPY(p + 4, SU_CAMP, SU_CAMP_BYTES);
        return;
    }
    for (; !op && p + 4 <= end; p += 4 + n) {
        n = p[2] << 8 | p[3];
        /* (PWC1) a block of the layout before the per-scenario window settings (BANK_COLOUR_BYTES fewer: win[] is the last field) is read too, its
         * bytes 0xFF: bank_after_load gives every scenario the file's own settings */
        /* (13 Dec 2026, review) and, in a build without the window settings, a block of the layout with them (BANK_COUNT * 3 more: a
         * PC save's, or a build's with Scenario Colours): its first SU_CAMP_BYTES, the rest being win[] */
        if (p[0] == SU_BLK_CAMP && (n == SU_CAMP_BYTES || (BANK_COLOUR_BYTES && n == SU_CAMP_BYTES - BANK_COLOUR_BYTES)
                                    || (!BANK_COLOUR_BYTES && n == SU_CAMP_BYTES + BANK_COUNT * 3))
            && p[4] == BANK_CAMPAIGN_VERSION && p[6] == BANK_MODE_CUT) {
            if (p[5] != SU_CAMP[1])
                MEMS32(0x060303DC) = -1;                /* X002's area of the scene before: none */
            if (n > SU_CAMP_BYTES) n = SU_CAMP_BYTES;
            SU_MEMCPY(SU_CAMP, p + 4, n);
            if (n != SU_CAMP_BYTES) SU_MEMSET(SU_CAMP + n, 0xFF, SU_CAMP_BYTES - n);
            return;
        }
    }
    SU_CAMP[0] = 0;
}
#endif

/* su_cont (stage g): OP 1 the continuation record from its home into the file's block, after the storage block (a save);
 * 0 the file's block (found among its blocks, by the file's size) back into its home, or the home cleared when the file
 * has none (a Continue); 2 the home cleared (a carry-over: the new game has no waiting battle). (wfw1, WX3 A) The restart
 * copy with it each time: after the record in the block (version 2), back on a Continue of such a file, else cleared */
#if OPT_SPLIT_BATTLE
static inline __attribute__((always_inline)) void su_cont_body(u8 *buf, s32 op)
{
    u8 *p = buf + SU_BLOCKS_AT, *end = buf + MEM32(buf) + 8;
    u32 n;
    if (op == 1) {
        p += SU_KEEP ? 4 + SU_KEEP_BYTES(SU_KEEP) : 0;
        p[0] = SU_BLK_CONT;
        p[1] = SU_CONT_VERSION;
        /* (13 Dec 2026, review) the size a byte at a time: after a storage block of odd size (the names, 855 bytes) p + 2 is odd,
         * and a word store there is an address error on the Saturn */
        p[2] = (SU_CONT_BYTES + SU_RST_BYTES) >> 8;
        p[3] = (SU_CONT_BYTES + SU_RST_BYTES) & 0xFF;
        SU_MEMCPY(p + 4, (u8 *)SU_CONT_REC, SU_CONT_BYTES);
        SU_MEMCPY(p + 4 + SU_CONT_BYTES, (u8 *)SU_RST_REC, SU_RST_BYTES);     /* (wfw1, WX3 A) the restart copy */
        return;
    }
    for (; !op && p + 4 <= end; p += 4 + n) {
        n = p[2] << 8 | p[3];
        if (p[0] == SU_BLK_CONT && (n == SU_CONT_BYTES || n == SU_CONT_BYTES + SU_RST_BYTES)) {
            SU_MEMCPY((u8 *)SU_CONT_REC, p + 4, SU_CONT_BYTES);
            if (n == SU_CONT_BYTES)                     /* (a version 1 block: no restart copy) */
                *(u8 *)SU_RST_REC = 0;
            else
                SU_MEMCPY((u8 *)SU_RST_REC, p + 4 + SU_CONT_BYTES, SU_RST_BYTES);
            return;
        }
    }
    *(u8 *)SU_CONT_REC = 0;
    *(u8 *)SU_RST_REC = 0;
}
#else
/* (wfw1) a build without SPLIT_BATTLE (the Standalones) never calls su_cont (SU_CONT_BLOCK 0), but X039 compiles it as its
 * own function: the body before WX3, unchanged, so that those builds' X039 stays as it was (the version 2 block above needs
 * SU_CONT_VERSION and SU_RST_REC, which only SPLIT_BATTLE has) */
static inline __attribute__((always_inline)) void su_cont_body(u8 *buf, s32 op)
{
    u8 *p = buf + SU_BLOCKS_AT, *end = buf + MEM32(buf) + 8;
    if (op == 1) {
        p += SU_KEEP ? 4 + SU_KEEP_BYTES(SU_KEEP) : 0;
        p[0] = SU_BLK_CONT;
        p[1] = 1;
        /* (13 Dec 2026, review) the size a byte at a time: after a storage block of odd size (the names, 855 bytes) p + 2 is odd,
         * and a word store there is an address error on the Saturn */
        p[2] = SU_CONT_BYTES >> 8;
        p[3] = SU_CONT_BYTES & 0xFF;
        SU_MEMCPY(p + 4, (u8 *)SU_CONT_REC, SU_CONT_BYTES);
        return;
    }
    for (; !op && p + 4 <= end; p += 4 + (p[2] << 8 | p[3]))
        if (p[0] == SU_BLK_CONT && (p[2] << 8 | p[3]) == SU_CONT_BYTES) {
            SU_MEMCPY((u8 *)SU_CONT_REC, p + 4, SU_CONT_BYTES);
            return;
        }
    *(u8 *)SU_CONT_REC = 0;
}
#endif

/* su_skill (Skill Tree phase 2): OP 1 the cartridge's skill state into the file's block, after the others (a save; zeros without
 * the cartridge). OP 0 (a Continue or a carry-over, before the records unpack over the blocks): the file's block (found among
 * them by id and size) into the state, or the state cleared when the file has none (an older game, an original file). OP 2
 * (after the game is loaded, the records in place): each character in the force whose points were never set has them set (the
 * rule of skill_state.h: level - 1, +9 / +19 after a promotion), so a loaded old game starts with its points and a level gained
 * then gives exactly 1 */
static inline __attribute__((always_inline)) void su_skill_body(u8 *buf, s32 op)
{
    u8 *p = buf + SU_BLOCKS_AT, *end = buf + MEM32(buf) + 8, f;
    s32 c;
    if (op == 1) {
        p += (SU_KEEP ? 4 + SU_KEEP_BYTES(SU_KEEP) : 0) + SU_CONT_BLOCK + SU_CAMP_BLOCK;
        p[0] = SU_BLK_SKILL;
        p[1] = 1;
        p[2] = SU_SKILL_BYTES >> 8;
        p[3] = SU_SKILL_BYTES & 0xFF;
        if (CART_PRESENT()) {
            sk_valid();
            SU_MEMCPY(p + 4, (u8 *)(SK_ADDR + SK_HEAD), SU_SKILL_BYTES);
        } else {
            SU_MEMSET(p + 4, 0, SU_SKILL_BYTES);
        }
        return;
    }
    if (!CART_PRESENT()) return;
    if (op == 2) {
        for (c = 0; c < SK_CHARS; c++) {
            f = ((u8 *)SU_FLAGS)[c >> 1];
            if ((c & 1 ? f >> 4 : f & 15) != 0) sk_ensure(c, SU_RECORD(c));
        }
        return;
    }
    sk_clear();
    if (!su_is_unified(buf)) return;
    for (; p + 4 <= end; p += 4 + (p[2] << 8 | p[3]))
        if (p[0] == SU_BLK_SKILL && (p[2] << 8 | p[3]) == SU_SKILL_BYTES) {
            SU_MEMCPY((u8 *)(SK_ADDR + SK_HEAD), p + 4, SU_SKILL_BYTES);
            return;
        }
}

#if OPT_BESTIARY_TRACKERS && !defined(PLATFORM_PC)     /* (ag2b, the R7 merge: bestiary_trackers.h is included with the switch only, so
                                                         * the body is too; X039's HELPER su_bt has the same condition. Not on the PC,
                                                         * whose save has no block: BT1, above) */
/* su_bt (Bestiary Trackers): OP 1 the cartridge's counters into the file's block, after the others (a save; zeros without the cartridge).
 * OP 0 (a Continue or a carry-over, before the records unpack over the blocks): the file's block (found among them by id and size) into the
 * state, or the state cleared when the file has none (an older game, an original file, a build without the Trackers) */
static inline __attribute__((always_inline)) void su_bt_body(u8 *buf, s32 op)
{
    u8 *p = buf + SU_BLOCKS_AT, *end = buf + MEM32(buf) + 8;
    if (op == 1) {
        p += (SU_KEEP ? 4 + SU_KEEP_BYTES(SU_KEEP) : 0) + SU_CONT_BLOCK + SU_CAMP_BLOCK + SU_SKILL_BLOCK;
        p[0] = SU_BLK_BT;
        p[1] = 1;
        p[2] = SU_BT_BYTES >> 8;
        p[3] = SU_BT_BYTES & 0xFF;
        if (CART_PRESENT()) {
            bt_valid();
            SU_MEMCPY(p + 4, (u8 *)(BT_ADDR + BT_HEAD), SU_BT_BYTES);
        } else {
            SU_MEMSET(p + 4, 0, SU_BT_BYTES);
        }
        return;
    }
    if (!CART_PRESENT()) return;
    bt_clear();
    if (!su_is_unified(buf)) return;
    for (; p + 4 <= end; p += 4 + (p[2] << 8 | p[3]))
        if (p[0] == SU_BLK_BT && (p[2] << 8 | p[3]) == SU_BT_BYTES) {
            SU_MEMCPY((u8 *)(BT_ADDR + BT_HEAD), p + 4, SU_BT_BYTES);
            return;
        }
}
#endif

/* su_place_out: a stored place's name T (ASCII) right-aligned at x 0xC4, row 13, of the file menu's details window W
 * (x032_fm_detail), as S3's original draws its message 0x20A + scene: its width the loaded text bank's font's (26 bytes a
 * code from 32, the width first: X003's own table, as the Campaign select measures); X003 export 16, an ASCII string */
static inline __attribute__((always_inline)) void su_place_out_body(u32 w, const u8 *t)
{
    s32 x = 0xC4;
    const u8 *p;
    for (p = t; *p; p++)
        x -= MEM16(MEM32(0x00200000) + (*p - 32) * 26);
    CALLF(0x060368C0, s32, (u32, u32, s32, s32))((u32)t, w, x, 13);
}

/* su_place: the save's scene's place name at SU_PLACE_AT (24 Nov 2026; round 19: "each scenarios own place names must
 * show correctly"): in S1's and S2's banks their own (the block their X033 build carries: the translated discs' text S1
 * 0x593 + row, S2 0x1E5 + row), else the text's (BANK_PLACE_MSG + scene: S3's 0x20A, the PD Standalone's 0x20B; S3's
 * text banks hold S3's), as ASCII */
static inline __attribute__((always_inline)) void su_place_body(u8 *buf)
{
    u8 *p = buf + SU_PLACE_AT;
    u16 txt[40];
    s32 k, row = MEMS16(buf + 12 + 0x10);
    SU_MEMSET(p, 0, SU_PLACE);
#if OPT_SCENARIO_BANKS
    u8 *t = buf + SU_PLACE_SCRATCH;
    u32 off;
    if (BANK_LAYER_READY && (u32)(BANK_ACTIVE - 1) <= 1) {
        /* S1's or S2's bank: the place-name block its X033 build carries (file 0x1DF through the bank's swap;
         * banks_build.py place_block), its table and names in ONE read of SU_PLACE_READ (18 Dec 2026, usv2): 1ST counts
         * a part read done once its bytes are in, before GFS's handle is idle, and a second read of the file started in
         * that frame never gets its sectors (ENGINE_NOTES "Two reads of one file in a row"): O81's read of the name's
         * sector after the table's stopped every S1 save whose name is past 0x800 (S1 116 Flagard HQ, Beetle) on 1ST's
         * CD error screen; S2's passed only when the second read started a frame later. The builder keeps the block
         * inside the read (banks_build.py); the read inside the file (it pads a sector past the block) */
        SU_LOAD_AT(SU_X033, (u32)t, SU_X033_PLACES, SU_PLACE_READ);
        if (MEM32(t) == SU_PLACE_MAGIC && (u32)row < MEM16(t + 4) && (off = MEM16(t + 6 + 2 * row)))
            for (k = 0; k < SU_PLACE - 1 && off + k < SU_PLACE_READ && t[off + k]; k++)
                p[k] = t[off + k];
        return;
    }
#endif
    SU_DECODE(BANK_PLACE_MSG + row, txt);
    for (k = 0; k < SU_PLACE - 1 && txt[k]; k++)
        p[k] = txt[k];
}

/* su_store: the storage block (stage h) after the names, from the game's records, and its groups in the mark */
static inline __attribute__((always_inline)) void su_store_body(u8 *buf)
{
    u8 *d = buf + SU_BLOCKS_AT;
    buf[SU_MARK_AT + SU_MARK_KEEP] = SU_KEEP;
    d[0] = SU_BLK_STORAGE;
    d[1] = 1;
    MEM16(d + 2) = SU_KEEP_BYTES(SU_KEEP);
    su_keep(d + 4, SU_KEEP, 0);
}

/* su_keep: the storage block's GROUPS between BLK and the records: RECS 0 the game's (a save: the records into BLK), else
 * the unpacked records at RECS (a load: BLK into them). The groups in bit order, each character's bytes in turn (the
 * names but the heroes', which the file holds at SU_HERO_AT) */
static inline __attribute__((always_inline)) void su_keep_body(u8 *blk, u32 groups, u8 *recs)
{
    u32 t[SU_KEEP_N], k, c, o, n;
    u8 *r;
    SU_KEEP_RUNS(t);
    for (k = 0; k < SU_KEEP_N; k++) {
        if (!(groups & t[k] & 0xFF)) continue;
        o = t[k] >> 16;
        n = (t[k] >> 8) & 0xFF;
        for (c = 0; c < 60; c++) {
            if (!o && !(c * (c - 7) * (c - 20))) continue;   /* (a hero: 0, 7, 20; a product, not a bit test GCC
                                                                 * would make a variable shift of) */
            r = (recs ? recs + SU_REC * c : SU_RECORD(c)) + o;
            if (recs) SU_MEMCPY(r, blk, n);
            else SU_MEMCPY(blk, r, n);
            blk += n;
        }
    }
}

/* the build's id of an original S1 (s2 0) or S2 file's item k (0-0x1FF): the scenario's own items to their merged ids
 * (registry_items.h ITEM_S1_*, ITEM_S2_*: data/registry/items.json, Work/registry/items_remap.csv "own"); every other id
 * is the same item in each scenario ("same") or one the registry lacks ("absent": kept, for the import check). The
 * merged ids exist with the scenario banks only (banks.h BANK_ITEM_FIRST); tools/save_unified.py checks the rule
 * against the registry */
static inline __attribute__((always_inline)) u32 su_item_id(u32 k, s32 s2)
{
#if OPT_SCENARIO_BANKS
    if (s2) {
        if (k - 0xE9 <= 0xEE - 0xE9) return k - 0xE9 + 0x138;   /* S2's ruin maps: ITEM_S2_RUIN_MAP_1-6 */
    } else if (k - 0xE7 <= 0xEE - 0xE7) {
        return k - 0xE7 + 0x130;                                   /* Negate Cane, Spark Blade, the ruin maps */
    } else if (k == 0x43) {
        return 0x12C;                                              /* Gladius */
    } else if (k == 0x7D) {
        return 0x12D;                                              /* Dark Rapier */
    } else if (k == 0xC4) {
        return 0x12E;                                              /* Pulsar Shot */
    } else if (k == 0xE5) {
        return 0x12F;                                              /* S1's Elbesem Orb */
    }
#endif
    return k;
}

/* (dfx1, 22 Dec 2026) su_julian: S2's Julian between 31 (an S2 file's) and 7 (the unified game's, where the S2 bank's
 * scenes name him: tools/port/charmap.py; X002's F320 does the same into S3). KEEP 0, widening an S2 file: 31's record to
 * 7, the force nibbles (the high halves of bytes 3 and 15) and the friendships with the others swapped (pair (lo, hi) at
 * (hi - 1) hi / 2 + lo: 7's from 21, 31's from 465, each a step of 1 up to the character, then of c), 31's then 0.
 * KEEP ~0, su_carry's for a unified S2 file: 7's record to 31, the nibbles and friendships swapped, as the original file
 * holds him (X002 writes 7 and 31 after). Pair (7, 31) as it is (0 in every file: X002's F320 sets it 0). Its one copy
 * in su_widen, which su_carry calls with COUNTS -1 for it */
static inline __attribute__((always_inline)) void su_julian_body(u8 *buf, u32 keep)
{
    u8 *d = buf + SU_CHARS_AT + SU_REC * 7, *p, *t;
    u32 w, c;
    SU_MEMCPY(keep ? d + SU_REC * 24 : d, keep ? d : d + SU_REC * 24, SU_REC);
    p = buf + 0x1AC + 3;
    w = (p[0] ^ p[12]) & 0xF0;
    p[0] ^= w;
    p[12] = (p[12] ^ w) & (0x0F | keep);
    for (p = buf + 0x5AC + 21, t = buf + 0x5AC + 465, c = 0; c < 60; c++) {
        if (c != 7 && c != 31) {
            w = *t;
            *t = *p & keep;
            *p = w;
        }
        p += c < 7 ? 1 : c;
        t += c < 31 ? 1 : c;
    }
}

/* su_widen: an original S1 or S2 file in buf (its own layout, its word's size: su_refused) into S3's, as X002's load
 * takes it for every word with the option (SAVE_FORMAT.md 11.3, 3): its 21 or 40 character records moved to +0x35D8 (the
 * last byte first: S2's overlap), monsters 34-59 cleared, the characters past the file's taken from the game as it is
 * (the build's new game's: the S1 and S2 banks keep S3's X033 records for them, run at power-on), and the scenario's own
 * items given the build's ids: the item words of the file's characters and monsters (+0x2C-+0x37) and, with COUNTS (a
 * Continue), the depot and deals, which S1 and S2 keep a byte per item id (0-255), into the build's counts (X002's count
 * set: S3's nibbles and rare bytes, the own items' bytes). Without (a carry-over) they stay a byte per id: the next
 * scenario's X1DREAM reads them so (S3's 0x06060584, S2's 0x0605F84C: the carry table's items into flags, the rest
 * sold, the tables cleared).
 * (dfx1, 22 Dec 2026) An S2 file's Julian moved from its 31 to 7, where the unified game and the S2 bank's scenes keep
 * him (tools/port/charmap.py; X002's F320 does the same into S3): his record, force nibble and friendships; 31 takes the
 * game's (S3's Gracia, as for the characters past the file), 31's nibble and friendships 0. The file's 7 (S1's Julian,
 * which the S2 disc copies in at its import and never uses) goes. With COUNTS below 0 only the other way, for su_carry:
 * a unified S2 file's (unpacked) 7 to 31 (record; force nibbles and friendships swapped), as the original file holds
 * him; not a file an earlier build saved from a continued original S2 game, its Julian still at 31 (class 0x20, 0x48) */
static inline __attribute__((always_inline)) void su_widen_body(u8 *buf, s32 counts)
{
    u8 cnt[0x100], *d = buf + SU_CHARS_AT, *t, *p;
    s32 s2 = (buf[11] & 0xF0) == 0x20, n = s2 ? 40 : 21, k, c;
    u32 w;
    if (counts >= 0) {                                  /* (below 0: su_carry's, S2's Julian only: dfx1) */
        if ((MEM32(buf + 8) >> 4) - 0xF31 > 1) return;  /* (an original S3 file: as it is) */
        for (k = n * SU_REC - 1; k >= 0; k--) d[k] = buf[SU_ORIG_CHARS + k];
        SU_MEMSET(buf + SU_ORIG_CHARS, 0, SU_CHARS_AT - SU_ORIG_CHARS);
        for (c = 0; c < n + 34; c++) {
            p = (c < n ? d + SU_REC * c : buf + 0xC98 + SU_REC * (c - n)) + 0x2C;
            for (k = 0; k < 12; k += 2) {
                w = MEM16(p + k);
                if (w) MEM16(p + k) = (w & ~ITEM_ID_MASK) | su_item_id(w & ITEM_ID_MASK, s2);
            }
        }
    }
    if (s2) {                                           /* (dfx1) S2's Julian, 31, to 7 (su_julian), 31 the game's */
        su_julian_body(buf, counts >> 31);
        if (counts < 0) return;
        SU_MEMCPY(d + SU_REC * 31, SU_RECORD(31), SU_REC);
    }
    for (c = n; c < 60; c++)                            /* the characters past the file */
        SU_MEMCPY(d + SU_REC * c, SU_RECORD(c), SU_REC);
    for (t = buf + 0x3AC; counts && t <= buf + 0x4AC; t += 0x100) {
        SU_MEMCPY(cnt, t, 0x100);
        SU_MEMSET(t, 0, 0x100);
        for (k = 1; k < 0x100; k++)
            if (cnt[k]) SU_COUNT_SET(t, su_item_id(k, s2), cnt[k]);
    }
}

/* su_bytes: a unified S1 or S2 file's depot and deals (the build's counts) back into a byte per S1 / S2 item id, as the
 * original file holds them, for a carry-over (su_widen's COUNTS) */
static inline __attribute__((always_inline)) void su_bytes_body(u8 *buf)
{
    u8 cnt[0x100], *t;
    s32 s2 = (buf[11] & 0xF0) == 0x20, k;
    for (t = buf + 0x3AC; t <= buf + 0x4AC; t += 0x100) {
        SU_MEMCPY(cnt, t, 0x100);
        for (k = 0; k < 0x100; k++) t[k] = k ? SU_COUNT(cnt, su_item_id(k, s2)) : 0;
    }
}

/* su_prepare: a file in buf put into S3's layout in place: an original S1 or S2 file widened (su_widen), an original S3
 * file as it is (0 returned); a unified one's names kept in NAMES and its records unpacked from the last down (each
 * record's 83 bytes to the stack first: the record's place covers its own 83 and later ones only), their left-out bytes
 * 0 until su_rebuild (1 returned). MODE 0 a Continue (the depot and deals in the build's counts), else a carry-over
 * (S1's and S2's in their files' own byte per id: su_widen, su_bytes) */
static inline __attribute__((always_inline)) s32 su_prepare_body(u8 *buf, u8 *names, s32 mode)
{
    u8 tmp[SU_CREC], *r;
    s32 c;
    u32 keep;
    names[4 * SU_NAME] = 0;
    if (SU_SKILL_BLOCK)                                 /* (Skill Tree) the same: the state from the file's block, or cleared */
        su_skill(buf, 0);
    if (SU_BT_BLOCK)                                    /* (Bestiary Trackers) likewise */
        su_bt(buf, 0);
    if (SU_CONT_BLOCK)                                  /* (stage g) before the records unpack over the blocks */
        su_cont(buf, mode || !su_is_unified(buf) ? 2 : 0);
#ifdef SU_SYNC
    if (BANK_LAYER_READY && mode < 2)                   /* (the Synchronology) the same; the loads X002 export 31 ends */
        su_camp(buf, mode || !su_is_unified(buf) ? 2 : 0);
#endif
    if (!su_is_unified(buf)) {
        su_widen(buf, !mode);
        return 0;
    }
    names[4 * SU_NAME] = keep = buf[SU_MARK_AT + SU_MARK_KEEP] & SU_KEEP;   /* the stored groups (stage h) */
    if (keep) SU_MEMCPY((u8 *)SU_SCRATCH, buf + SU_BLOCKS_AT + 4, MEM16(buf + SU_BLOCKS_AT + 2));
    SU_MEMCPY(names, buf + SU_LEADER_AT, 4 * SU_NAME);
    for (c = 59; c >= 0; c--) {
        SU_MEMCPY(tmp, buf + SU_CHARS_AT + SU_CREC * c, SU_CREC);
        r = buf + SU_CHARS_AT + SU_REC * c;
        SU_MEMSET(r, 0, SU_REC);
        su_runs(r, tmp, 0);
    }
    if (keep) {                                         /* into the records; the scratch 0 again (X002's load rewrites
                                                         * it anyway; a carry-over's new game has it 0) */
        su_keep((u8 *)SU_SCRATCH, keep, buf + SU_CHARS_AT);
        SU_MEMSET((u8 *)SU_SCRATCH, 0, SU_KEEP_BYTES(SU_KEEP));
    }
    if (mode && (u32)(buf[11] & 0xF0) - 0x10 <= 0x10) su_bytes(buf);
    return 1;
}

/* su_rebuild: after a unified file's records are in the game, each character's left-out bytes rebuilt (su_fix) from
 * X033's class rows, read into the buffer (over the file) */
static inline __attribute__((always_inline)) void su_rebuild_body(u8 *buf, u8 *names)
{
    s32 c;
    SU_LOAD_AT(SU_X033, (u32)buf, SU_X033_FROM, SU_X033_BYTES);
    for (c = 0; c < 60; c++) su_fix(c, buf, names);
}

/* su_load: a file in buf loaded into the game (X032's Continue: X002 export 31 on S3's layout, su_prepare and
 * su_rebuild around it). X002's result */
static inline __attribute__((always_inline)) s32 su_load_body(u8 *buf)
{
    u8 names[4 * SU_NAME + 4];                          /* (+56: the stored groups, su_prepare's) */
    s32 uni = su_prepare(buf, names, 0), res = SU_X002_LOAD(buf);
    if (SU_SKILL_BLOCK) su_skill(buf, 2);               /* (Skill Tree) the force's points set */
    if (uni) su_rebuild(buf, names);
    return res;
}

/* character c's force nibble in a file's flags (+0x1AC; an odd c the high nibble, as x032_list reads them) */
#define SU_NIBBLE(s, c)     ((c) & 1 ? (s)[0x1AC + ((c) >> 1)] >> 4 : (s)[0x1AC + ((c) >> 1)] & 15)

/* su_import (stage d; X032's new game taking the scenario before's COMPLETE file whole, fm_do load k 0: S2's import of
 * an S1 game, as S2's X1DREAM has it): the file loaded as su_load does, but the characters past the file's own
 * records (S1 21, S2 40) that the source game never had in a force keep the new game's records (X033's, just made): an
 * original file's leave them so (su_widen takes them from the game), and a unified file holds the source game's
 * records of them, which it never played (S3's X033 at power-on). Unity (round 21): every character the source game
 * had in a force comes over */
static inline __attribute__((always_inline)) s32 su_import_body(u8 *buf)
{
    u8 names[4 * SU_NAME + 4];
#ifdef PLATFORM_PC
    WIDE_KEEP_DECL(wk);                                 /* (the PC: the kept records' planes, which the load's pc_save_in restores from the file) */
#endif
    s32 uni = su_prepare(buf, names, 1), res, c, d = buf[11] & 0xF0;
    for (c = d == 0x10 ? 21 : d == 0x20 ? 40 : 60; c < 60; c++)
        if (!SU_NIBBLE(buf, c)) {
            SU_MEMCPY(buf + SU_CHARS_AT + SU_REC * c, SU_RECORD(c), SU_REC);
            WIDE_KEEP_NOTE(wk, c);
        }
    res = SU_X002_LOAD(buf);
    if (SU_SKILL_BLOCK) su_skill(buf, 2);
#ifdef PLATFORM_PC
    for (c = d == 0x10 ? 21 : d == 0x20 ? 40 : 60; c < 60; c++)
        if (!SU_NIBBLE(buf, c)) WIDE_KEEP_BACK(wk, c);
#endif
    if (uni) su_rebuild(buf, names);
    return res;
}

/* su_carry (stage d; X032's carry-over, fm_do k 9: S3's X1DREAM and the PD's import, X002 export 32): the file put
 * into S3's layout (su_prepare), then unity (round 21): each character outside the original's carried range (S1 0-20;
 * S2 20-39, and 0-19 with flag 0x160, its S1 import; S3 all) that the source game had in a force comes over, its record
 * and force nibble; the records back into the word's own layout (S1 21, S2 40 at +0x23F8, the first byte first) and
 * X002's export 32 as the original runs it (the flags, the original's ranges, S2's 31 into 7, the heals); a unified
 * file's characters rebuilt after. X002's result. A unified file's buffer then holds X033's bytes in its first 17,638
 * (su_rebuild): S3's X1DREAM reads the file again before it reads the word or carries it a second time (dream_import;
 * dfx2, 22 Dec 2026).
 * (dfx1, 22 Dec 2026) A unified S2 file holds S2's Julian at 7 (the S2 bank's scenes name him 7: tools/port/charmap.py)
 * and S3's Gracia's record at 31, where the original S2 file holds its Julian at 31 and X002's F320 makes 31 S3's 7:
 * 7 to 31 (su_widen with COUNTS -1: the record; force nibbles and friendships swapped) as they go back into the original
 * layout, so X002 carries the file as the original's (S3's 7 the file's Julian, his friendships moved with X002's group
 * test, his heal; S3's 31 its own Gracia: X002 writes 7 and 31 whole, 31's friendships 0); after it the PC's planes of
 * 7 from the file. A unified file saved by an earlier build from a continued original S2 game (su_widen then kept its
 * Julian at 31: 31 of class 0x20 or 0x48, Julian's rows in X033) as it is */
static inline __attribute__((always_inline)) s32 su_carry_body(u8 *buf)
{
    u8 names[4 * SU_NAME + 4], *f;
    s32 uni, res, c, d = buf[11] & 0xF0;
    u32 n, lo = d == 0x20 && !(buf[0x1AC + (0x160 >> 3)] & 1) ? 20 : 0, hi = d == 0x10 ? 20 : d == 0x20 ? 39 : 59;
    if (!su_is_unified(buf)) {                          /* an original file: as the original carries it */
        if (SU_SKILL_BLOCK) su_skill(buf, 0);           /* (Skill Tree: no block: the state cleared, the force's points set) */
        if (SU_BT_BLOCK) su_bt(buf, 0);                 /* (Bestiary Trackers: no block: the counters cleared) */
        res = SU_X002_CARRY(buf);
        if (SU_SKILL_BLOCK) su_skill(buf, 2);
        return res;
    }
    uni = su_prepare(buf, names, 2);
    for (c = 0; c < 60; c++) {
        if ((u32)c - lo <= hi - lo || !(n = SU_NIBBLE(buf, c))) continue;
        SU_MEMCPY(SU_RECORD(c), buf + SU_CHARS_AT + SU_REC * c, SU_REC);
        WIDE_CHAR_IN(buf, c);                           /* (the PC) its hi bytes, from the file's container */
        f = (u8 *)SU_FLAGS + (c >> 1);
        *f = c & 1 ? (*f & 0x0F) | (n << 4) : (*f & 0xF0) | n;
    }
    n = 0;
    if (d == 0x20) {                                    /* (dfx1) a unified S2 file's Julian, 7, to 31 (su_julian); not */
        n = buf[SU_CHARS_AT + SU_REC * 31 + 0x78];      /* when 31 has Julian's class: a file an earlier build saved */
        n = n != 0x20 && n != 0x48;
        if (n) su_widen(buf, -1);
    }
    if (d == 0x10 || d == 0x20)
        for (c = 0; c < (d == 0x10 ? 21 : 40) * SU_REC; c++) buf[SU_ORIG_CHARS + c] = buf[SU_CHARS_AT + c];
    res = SU_X002_CARRY(buf);
#ifdef PLATFORM_PC
    if (n) WIDE_CHAR_IN(buf, 7);                        /* X002 gave 7 the file's 31's planes */
#endif
    if (SU_SKILL_BLOCK) su_skill(buf, 2);
    if (uni) su_rebuild(buf, names);
    return res;
}

/* su_slot (stage e, SAVE_FORMAT.md 11.7: the COMPLETE file as a save slot; x032_save_menu's "save here?" answered yes):
 * the slot SYS (X002's system bytes: +0 the file's name, +12 its device) a Definitive file of another scenario than N
 * (SF3DEF<m>_nn, m 1-3, not N: the COMPLETE file this game's new game imported) is deleted and the slot named this
 * scenario's next free name (SF3DEF<n>_nn), which the save then writes: the file replaced under the next scenario's
 * name. Through X032's export slots (fixed in every layout): 21 x032_delete, 23 x032_free_name */
static inline __attribute__((always_inline)) void su_slot_body(u8 *sys, s32 n)
{
    s32 dev = (s8)sys[12];
    if (sys[3] != 'D' || (u32)(sys[6] - '1') > 2 || sys[6] == n + '0')
        return;
    CALLF(0x060880FC, s32, (s32, u32))(dev, (u32)sys);
    SU_STRNCPY(sys, CALLF(0x06088114, u8 *, (s32, s32))(dev, n), 11);
}

/* su_fix: character c's left-out bytes: its name (a hero's from the save, else the text's, message 0x13A + c, as X033's
 * new game writes it), then su_fix_row, then its stats recomputed (X002 export 36: +0x2A, +0x2B, +0x85-+0x94, +0xA6,
 * +0xAA, +0xAB, +0xAE) */
static inline __attribute__((always_inline)) void su_fix_body(s32 c, u8 *buf, u8 *names)
{
    u8 *r = SU_RECORD(c);
    u16 txt[16];
    s32 k = c == 0 ? 1 : c == 7 ? 2 : c == 20 ? 3 : 0, o;
    if (k) {
        SU_MEMCPY(r, names + k * SU_NAME, SU_NAME);
    } else if (!(names[4 * SU_NAME] & 1)) {             /* (a stored name stays: stage h) */
        SU_DECODE(c + 0x13A, txt);
        for (o = 0; o <= 13; o++) {
            r[o] = txt[o];
            if (!txt[o]) break;
        }
    }
    su_fix_row(c, r, buf, names[4 * SU_NAME]);
    SU_RECOMPUTE(c);
}

/* su_fix_row: the character's class row (none: nothing): +0x19-+0x23 from the row's +0x5C-+0x66, +0x4E-+0x61 from the
 * row's +0x67-+0x7A, the specials of each weapon skill up to its level (x033_weapon_skill's rule: the row's slot j of the
 * skill's type, +0x38 + 3 j + level - 1 from the row's +0x4E + 3 j + level - 1) */
static inline __attribute__((always_inline)) void su_fix_row_body(s32 c, u8 *r, u8 *buf, u32 keep)
{
    u8 *w;
    s32 k, j, l, t;
    if (c == 31 && ((*(u8 **)0x0602A054)[3] & 0xF0) == 0x20)
        c = 7;                                          /* an S2 game's Julian (31) is S3's 7: his class rows */
    for (w = buf + SU_X033_ROWS; w[0] != c || CLS_ROW_CLS(w, buf + SU_X033_ROWS) != CLS_REC(r); w += 123)
        if (w[0] == 0xFF) return;
    u32 x[SU_KEEP_N], o;
    SU_KEEP_RUNS(x);
    for (k = 2; k < SU_KEEP_N; k++) {                   /* the class row's runs, but the groups the file stored (KEEP) */
        if (keep & x[k] & 0xFF) continue;
        o = x[k] >> 16;
        SU_MEMCPY(r + o, w + o + (o < 0x30 ? 0x5C - 0x19 : 0x67 - 0x4E), (x[k] >> 8) & 0xFF);
    }
    for (k = 0; k < 4 && !(keep & 2); k++) {
        t = r[0x62 + 4 * k];
        for (j = 0; j < 4 && w[0x73 + j] != t; j++);
        if (j == 4) continue;
        for (l = 0; l < r[0x63 + 4 * k] && l < 3; l++) r[0x38 + 3 * j + l] = w[0x4E + 3 * j + l];
    }
}

#endif                                                  /* SU_HELPERS */

#endif
