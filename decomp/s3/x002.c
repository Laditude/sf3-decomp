/* X002 (S3 V1.001, base 0x0602A000, 25,600 bytes): the game's data library, resident from boot. Its 77 export stubs
 * (0x0602A000-0x0602A3F7, 12 bytes each: mov.l, jmp) lead to the functions: unit records, event flags, items,
 * spells, classes, friendship, the stat recompute, and the tables behind them (the spell table 0x0602F16C, ...).
 * Every other module calls through the stubs, which stay as they are. Functions not in this file are still the
 * original machine code (tools/decomp/hybrid.py).
 * OPT_SCENARIO_BANKS (docs/SCENARIO_BANKS.md section 10): the main loop loads the scenario layer and asks it before
 * each scene's row is read; the per-front maps, the portraits' tables, the load and the new game consult it (banks.h;
 * each only once the layer is loaded, BANK_LAYER_READY). The save's hook (bank_before_save) waits for the save's
 * campaign block: a single scenario's save needs none (the bank is its version word). */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC, the tier tests (the PC's 16-bit classes) */
#include "banks.h"
#include "single_weapon.h"   /* OPT_SINGLE_WEAPON: SW_REFUSES (X039's draw; x002_can_equip) */
#include "config_page.h"  /* CFG_HAS_TOWNS: Unbroken Music's towns */
#include "town_song.h"    /* CFG_TOWN_SONG (x039_town_song) */
#include "campsel.h"     /* OPT_CAMPAIGN_SELECT: the choice the new game follows (x002_new_game) */
#include "save_global.h" /* OPT_SAVE_UNIFIED: SF3GLOBAL read at boot (x002_main) */
#include "sprite_portrait.h"   /* OPT_SPRITE_PORTRAITS: a speaker without a face (x002_portrait) */
#define RL_DEFINE_NEXT 1
#include "reserve_next.h"      /* OPT_RESERVES_ALWAYS: the next battle's deployment limit (x002_force_fit_export) */
#include "title_wait.h"        /* PLATFORM_PC: the title music's end as long as on the discs (x002_title_out) */
#include "battle_prep.h"       /* OPT_BATTLE_PREP: the screen armed (x002_main: BPREP_ARMED), a joiner marked (BPREP_JOINED) */
#include "sync_emblem.h"       /* OPT_SYNC_EMBLEM: the Synchronology's switch emblem (x002_main, after a switch) */
#include "sync_chapters.h"     /* BANK_SYNC: the Synchronology's chapter ends and cards (x002_main, after a switch) */
#include "hq_sell.h"           /* OPT_HQ_SELL: the pending sales paid at a scene change (x002_main) */
#include "wide_ids.h"         /* pc_save_out / pc_save_in (PLATFORM_PC) */
#include "wide_spells.h"       /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (the slots' high bytes, the rows past the original) */
#include "wide_units.h"        /* the unit planes where records are cleared or imported whole (WIDE_UNITS_CLEAR, WIDE_CHARS_IN) */
#include "split.h"              /* OPT_SPLIT_BATTLE: no waiting battle in a new game (x002_new_game) */
#include "skill_state.h"        /* OPT_SKILL_TREE: no skills in a new game (x002_new_game) */
#if OPT_BESTIARY_TRACKERS
#include "bestiary_trackers.h"  /* the Bestiary Trackers' counters (bt_clear in a new game) */
#endif
#include "first_person.h"       /* fp_kind: the project's indoor battles (wx_set) */
#include "widescreen.h"         /* the PC's widescreen (W2): the side bars cleared between scenes, set for the title picture */
#define WX_DEFINE_SET 1
#include "weather.h"            /* OPT_CHANGING_WEATHER: the roll and the indoor mark (wx_set) */
#include "snow_ground.h"        /* SNOW_ON_GROUND: the scene's map through 1ST's s1st_snow_load (x002_scene_files 1 and 2, x002_prefetch_map) */
#include "blacksmith.h"         /* OPT_BLACKSMITH: the Temper mark (x002_recompute) */
#include "spell_slots.h"        /* OPT_SPELL_SLOTS: the accessory spell (slot 5) of x002_recompute */
#include "cart_map.h"           /* OPT_CART_CODE: the cartridge code block loaded (x002_main) */
#include "registry_spells.h"    /* OPT_EXTENDED_SPELLS: the rows of the ids past 73 (x002_spell_row) */
#include "char_ext.h"          /* OPT_EXTENDED_CHARS: the records of the ids past 60 on the cartridge (x002_record, x002_new_game, x002_main) */
#include "item_block.h"        /* OPT_EXTENDED_ITEMS: the rows of the ids past the resident ones on the cartridge (x002_item_row, x002_main) */
/* the scene a new game of bank b goes to when the Campaign select chose it: BANK_CHOICE_SCENE + b (0x1F1 S1, 0x1F2 S2),
 * numbers no scene table has (9 bits: a warp can name them), each a new-game portal of S3's bank file
 * (tools/decomp/banks_build.py all_s3_bank) */
#define BANK_CHOICE_SCENE   0x1F0
#if defined(PLATFORM_PC) || !OPT_CHANGING_WEATHER
void x002_weather(s32 at);                 /* a helper under OPT_CHANGING_WEATHER (below); a call with the option off is never compiled */
#else
#define x002_weather(at) CALLF(WX_AT_SET, void, (s32))(at)      /* X039's x039_weather */
#endif

/* 1ST */
#define s1st_shl         CALLF(0x06020C6C, s32, (s32, s32))     /* r4 << r5 (the original compiler's shift helper) */
#define s1st_debug_print CALLF(FN1ST(0x060142E8), void, (u32, s32, s32)) /* (text, x, y); only in debug mode */
#define s1st_debug_value CALLF(FN1ST(0x0601431C), void, (s32, s32, s32)) /* (value, x, y); only in debug mode */
#define s1st_shr         CALLF(0x06020D3C, u32, (u32, s32))     /* r4 >> r5, unsigned */

/* the game state (0x06030C50; ENGINE_NOTES "Game state") */
#define GS ((u8 *)MEM32(0x0602A054))

/* Functions the original's callers might take a result from return what the original leaves in r0, even where it
 * is incidental (a flag's bit mask, the end of a copy): scene event handlers end with calls to them and return that
 * r0 to their dispatcher (a scan of every S3 code file found no call site that reads r0 directly, 27 Oct 2026) */

/* OPT_FIX_ACID_BREATH_ELEMENT (options.h): spell 36 Acid Breath's element byte (row +2 of the spell table 0x0602F16C + 20 x 36)
 * is 1 (fire) on the disc; it takes 6 (Dark). Data, no function's text */
/* OPT_BLACKSMITH (options.h; the owner's round 88 BS5): the attack bonus by weapon rank (0x0602D39C, 5 rows by attack rank of 4 by
 * weapon skill level) gets row 4, rank S, the one no item has ({0, 8, 15, 30} on all four discs), as {0, 6, 12, 21}: a tempered
 * rank-A weapon (blacksmith.h) reaches it. Data, no function's text */
#if OPT_BLACKSMITH
DATA_AT(0x0602D3AC) const s8 x002_rank_s_bonus[4] = { 0, 6, 12, 21 };     /* 0x0602D39C + 4 x 4 */
#endif

/* OPT_POISON_ELEMENT (options.h): the owner's Poison spells' element bytes (7), generated from data/spells/poison_element.csv (the
 * switch inside the header). Acid Breath's byte is the Poison element's with the switch (the header writes the fix's Dark itself
 * when the CSV leaves Acid Breath out), so FIX_ACID_BREATH_ELEMENT's DATA_AT is only without it. Data, no function's text */
#include "poison_element.h"

#if OPT_FIX_ACID_BREATH_ELEMENT && !OPT_POISON_ELEMENT
DATA_AT(0x0602F43E) const u8 x002_acid_breath_element[1] = { 6 };     /* 0x0602F16C + 20 x 36 + 2 */
#endif

/* OPT_SPELL_PACK (options.h): the owner's values over the spell table where the Spells sheet differs from the game (new levels,
 * Soul Steal's levels 1-2, Aura's level-4 MP, six elements); the lines are made from data/spells/spell_pack_changes.csv by
 * tools/data/spell_pack.py. Data, no function's text */
#if OPT_SPELL_PACK
#include "x002_spell_pack.h"
#endif

/* X002's own functions not decompiled yet */

/* exports reached through their stubs, as some functions call them (SF3X redirects stubs) */
#define x002_record_stub        CALLF(0x0602A084, u8 *, (s32))   /* export 11 */
#define x002_flag_stub          CALLF(0x0602A090, s32, (u32))    /* export 12 */
#define x002_members_stub       CALLF(0x0602A0F0, s32, (s32, s16 *)) /* export 20 */
#define x002_flag_byte_stub     CALLF(0x0602A0C0, u32, (u32))    /* export 16 */
#define x002_flag_byte_set_stub CALLF(0x0602A0CC, s32, (u32, u32)) /* export 17 */
#define x002_flag_set_stub      CALLF(0x0602A09C, void, (u32))   /* export 13 */
#define x002_flag_clear_stub    CALLF(0x0602A0A8, void, (u32))   /* export 14 */
#define x002_item_row_stub      CALLF(0x0602A1EC, u8 *, (s32))   /* export 41 */

/* X002's own functions defined further down */
s32 x002_members(u32 mode, s16 *out);
s32 x002_force_fit(s32 want);
s32 x002_force_fit_export(s32 want);
u8 *x002_item_row(s32 kind);
s32 x002_recompute(s32 id);
void x002_rare_init(void);

/* unit records (0xB0 bytes; ENGINE_NOTES "Unit records") */
#define CHAR_REC(id)  (0x06033BE0 + (id) * 0xB0)    /* characters 0-59 */
#define MON_REC(id)   (NUMBER(0x0602BAA0) + (id) * 0xB0)    /* monsters 0x80-0xBB (0x060312A0 on) */
#define SCRATCH_REC   ((u32 *)0x06030EF0)           /* unit 127: a record copy (exports 34, 35) */

/* event flags: 512 bytes, flag f in byte (f & 0xFFF) >> 3, bit f & 7 */
#define FLAGS         ((u8 *)0x06030FA0)
#define FLAG_BYTE(f)  FLAGS[((f) & 0xFFF) >> 3]

/* ---- unit records ------------------------------------------------------------------------------------------ */

/* export 11: a unit's record: characters 0-59, monsters 0x80-0xBB, 127 the copy at 0x06030EF0; any other id debug
 * prints and gives 0x06030400 (the byte after this module), never 0. OPT_EXTENDED_CHARS: ids 61 to CHAR_COUNT are records on the
 * cartridge (char_ext.h CHAR_EXT_REC), as the others in size; with no cartridge, or past the step, the fall-through as before */
ORIG(0x0602A3F8) u8 *x002_record(u32 id)
{
    u8 *r = (u8 *)0x06030400;
    if (id <= 59) {
        r = (u8 *)CHAR_REC(id);
    } else if (id - 128 <= 59) {
        r = (u8 *)MON_REC(id);
    } else if (id == 127) {
        r = (u8 *)SCRATCH_REC;
#if CHX_ON
    } else if (CHAR_EXT_ID(id) && CART_PRESENT()) {      /* (Extended characters: ids 61 to CHAR_COUNT, the cartridge's records; none without it) */
        r = CHAR_EXT_REC(id);
#endif
    } else {
        s1st_debug_value(id, 10, 10);
        s1st_debug_print(0x0602A3F0, 1, 10);
    }
    return r;
}

/* export 34: a unit's record copied to unit 127's; returns the end of the record */
__attribute__((optimize("no-ivopts")))      /* (its loop as the original's, 40 bytes) */
ORIG(0x0602A46C) u32 *x002_record_save(u32 id)
{
    u32 *s = (u32 *)x002_record(id), *d = SCRATCH_REC;
    u32 *e = d + 44;
#ifdef PLATFORM_PC
    if (OPT(WIDE_SPELLS)) pc_spell_unit_copy((u8 *)s, (u8 *)d);     /* the slots' high bytes follow the record */
    if (OPT(WIDE_CLASSES)) pc_cls_unit_copy((u8 *)s, (u8 *)d);     /* the class's high byte follows the record */
#endif
    do *d++ = *s++; while (d != e);
    return s;
}

/* export 35: unit 127's record copied back to a unit's; returns the end of the record */
__attribute__((optimize("no-ivopts")))      /* (its loop as the original's, 40 bytes) */
ORIG(0x0602A494) u32 *x002_record_load(u32 id)
{
    u32 *d = (u32 *)x002_record(id), *s = SCRATCH_REC;
    u32 *e = d + 44;
#ifdef PLATFORM_PC
    if (OPT(WIDE_SPELLS)) pc_spell_unit_copy((u8 *)s, (u8 *)d);
    if (OPT(WIDE_CLASSES)) pc_cls_unit_copy((u8 *)s, (u8 *)d);
#endif
    do *d++ = *s++; while (d != e);
    return d;
}

/* ---- event flags ------------------------------------------------------------------------------------------- */

/* export 12: flag f set */
ORIG(0x0602A4BC) s32 x002_flag(u32 f)
{
    s32 bit = s1st_shl(1, f & 7);
    return (FLAG_BYTE(f) & bit) != 0;
}

/* export 13: flag f set to 1; returns its bit mask */
ORIG(0x0602A4FC) s32 x002_flag_set(u32 f)
{
    s32 bit = s1st_shl(1, f & 7);
    FLAG_BYTE(f) |= bit;
    return bit;
}

/* export 14: flag f cleared; returns the mask that keeps the others */
ORIG(0x0602A530) s32 x002_flag_clear(u32 f)
{
    s32 keep = s1st_shl(1, f & 7) ^ 0xFF;
    FLAG_BYTE(f) &= keep;
    return keep;
}

/* export 15: flag f flipped; returns its new value */
ORIG(0x0602A568) s32 x002_flag_toggle(u32 f)
{
    s32 bit = s1st_shl(1, f & 7);
    u8 v = FLAG_BYTE(f) ^ bit;
    FLAG_BYTE(f) = v;
    return (v & bit) != 0;
}

/* export 16: the flag byte holding flag f (eight flags read as a number) */
ORIG(0x0602A5A8) u32 x002_flag_byte(u32 f)
{
    return FLAG_BYTE(f);
}

/* export 17: the flag byte holding flag f set; returns its index */
ORIG(0x0602A5C4) u32 x002_flag_byte_set(u32 f, u32 v)
{
    u32 i = (f & 0xFFF) >> 3;
    FLAGS[i] = v;
    return i;
}

/* export 18: the flag byte holding flag f counted up (at most 255); returns it */
ORIG(0x0602A5DC) u32 x002_flag_byte_inc(u32 f)
{
    u8 *p = &FLAG_BYTE(f);
    if (*p <= 0xFE) *p += 1;
    return *p;
}

/* export 19: the flag byte holding flag f counted down (not below 0); returns it */
ORIG(0x0602A608) u32 x002_flag_byte_dec(u32 f)
{
    u8 *p = &FLAG_BYTE(f);
    if (*p) *p -= 1;
    return *p;
}

/* ---- the force (characters' nibbles: flag byte 0x06030FA0 + id / 2, 4 bits a character) ----------------------- */

/* export 21: the 4-bit field of flag f's byte (f & 4: the high half): a character's force nibble at 4 x id (bits 0-2
 * its group, bit 3 the reserve) */
ORIG(0x0602A630) u32 x002_nibble(u32 f)
{
    s32 s = f & 4;
    s32 mask = s1st_shl(15, s);
    return s1st_shr(FLAG_BYTE(f) & mask, s);
}

/* export 22: that field set to v (0-15); returns v in place */
ORIG(0x0602A678) s32 x002_nibble_set(u32 f, u32 v)
{
    s32 s = f & 4;
    s32 keep = s1st_shl(15, s) ^ 0xFF;
    u8 *p = &FLAG_BYTE(f);
    u8 b = *p & keep;
    s32 put = s1st_shl(v & 15, s);
    *p = b | put;
    return put;
}

/* export 23: a character joins the force: its nibble cleared, then the current group (game state +0x102), in the
 * reserve when more than 11 are active (the nibble is also read first, for nothing). OPT_RESERVES_ALWAYS: in the
 * reserve when the active force is at the next battle's limit (export 26's 0x200). OPT_BATTLE_PREP (13 Dec 2026): one
 * put in the reserve is marked for the next battle's preparation screen (battle_prep.h BPREP_JOINED), which takes it
 * when there is room; not a guest on the field while the battle's fight runs (14 Dec 2026: +0x98 set and BPREP_LIVE; before,
 * any +0x98 a past battle left kept the mark away, S1 battle 2's Hayward's) */
ORIG(0x0602A6D0) s32 x002_force_join(u32 id)
{
    u32 n = id * 4;
    x002_nibble(n);
    x002_nibble_set(n, 0);
    if (x002_members(1, 0) > (OPT(RESERVES_ALWAYS) ? x002_force_fit_export(0x200) - 1 : 11)) {
#if OPT_BATTLE_PREP
        u8 *r = x002_record(id);
        if (OPT(BATTLE_PREP) && BPREP_FILE && (!r[0x98] || *(u16 *)BPREP_PICKS != BPREP_LIVE)) r[0x98] = BPREP_JOINED;
#endif
        return x002_nibble_set(n, (u8)(GS[0x102] | 8));
    }
    return x002_nibble_set(n, GS[0x102]);
}

/* export 24: a character out of the reserve: when it is in it (more than 11 active: 0x0602A840 first brings them to
 * 11). OPT_RESERVES_ALWAYS: at the next battle's limit, first brought to one fewer */
ORIG(0x0602A730) s32 x002_reserve_leave(u32 id)
{
    u32 n = id * 4;
    u32 v = x002_nibble(n);
    if (!(v & 8)) return v;
    if (OPT(RESERVES_ALWAYS)) {
        s32 lim = x002_force_fit_export(0x200);
        if (x002_members(1, 0) >= lim) x002_force_fit(lim - 1);
    } else if (x002_members(1, 0) > 11)
        x002_force_fit(11);
    return x002_nibble_set(n, v & 7);
}

/* export 25: a character into the reserve */
ORIG(0x0602A784) s32 x002_reserve_enter(u32 id)
{
    u32 n = id * 4;
    u32 v = x002_nibble(n);
    if (v & 8) return v | 8;
    return x002_nibble_set(n, v | 8);
}

/* export 26: 0x0602A840. OPT_RESERVES_ALWAYS (Reserves always accessible): 12 asked (the HQ's party screen, X026 export
 * 0; the scenes' resize after a member leaves) is the deployment limit of the next battle the story's flags lead to (the
 * user, round 41, R2 a; reserve_next.h). 0x100 + n
 * is exactly n (X012's battle start); 0x200 returns that limit and moves nobody (exports 23, 24). */
#if defined(PLATFORM_PC) || !OPT_RESERVES_ALWAYS
static inline s32 x002_reserve_next(u32 bank) { return reserve_next(bank); }
#else
/* X039's x039_reserve_next, once X039 is in memory; 12 before (13 Dec 2026, review: a boot's first new game, X001's through
 * x002_reset before x002_main, joins the opening force while X039 isn't loaded, x033.c; the call would jump into cleared RAM) */
#define x002_reserve_next(bank) (MEM32(0x060C0100) == SG_X039_STUB ? CALLF(RL_AT_NEXT, s32, (u32))(bank) : 12)
#endif
__attribute__((optimize("no-optimize-sibling-calls", "no-tree-switch-conversion", "no-jump-tables")))   /* a call, as the original's (callsets.py) */
ORIG(0x0602A7B4) s32 x002_force_fit_export(s32 want)
{
    if (OPT(RESERVES_ALWAYS)) {
        if (want == 12 || want == 0x200) {
            s32 lim = x002_reserve_next(BANK_ACTIVE);
            if (want == 0x200) return lim;
            want = lim;
        }
        want &= 0xFF;
    }
    return x002_force_fit(want);
}

/* export 27: a character's group set, its reserve bit kept */
ORIG(0x0602A7C8) s32 x002_force_group(u32 id, u32 g)
{
    u32 n = id * 4;
    return x002_nibble_set(n, (x002_nibble(n) & 8) | g);
}

/* export 78: a unit's effective level: its level (+0x13), for a character +10 in a class above 31 and 20 more above
 * 71 */
ORIG(0x0602A7F8) s32 x002_eff_level(s32 id)
{
    u8 *r = x002_record(id);
    s32 lv = r[0x13], cls = CLS_REC(r);
    if (id <= 59) {
        if (CLS_GT31(cls)) lv += 10;
        if (CLS_GT71(cls)) lv += 20;
    }
    return lv;
}

/* the active force (members mode 1) brought to `want`, a character a pass for up to 21 passes (then a debug print):
 * too many sends the active one of lowest effective level (the last of equals; never the leader, game state +0x100,
 * or character 31) to the reserve; too few brings back the reserve one of highest level (the last of equals); it
 * stops when the count is right or the reserve is empty */
ORIG(0x0602A840) s32 x002_force_fit(s32 want)
{
    s16 ids[62];
    s32 k, n, i, best, lv, bl, id, add;
    u32 v;
    for (k = 0; k <= 20; k++) {
        n = x002_members(1, ids);
        if (want == n) return want;
        add = want >= n;
        if (add) {
            n = x002_members(2, ids);
            if (!n) return 0;
        }
        best = -1;
        bl = add ? 0 : 100;
        for (i = 0; i < n; i++) {
            id = ids[i];
            if (!add && (id == GS[0x100] || id == 31)) continue;
            lv = x002_eff_level(id);
            if (add ? lv < bl : lv > bl) continue;
            best = id;
            bl = lv;
        }
        if ((u32)best > 59) continue;
        v = x002_nibble(best * 4);
        x002_nibble_set(best * 4, add ? v & 7 : v | 8);
    }
    return CALLF(FN1ST(0x060142E8), s32, (u32, s32, s32))(0x0602A834, 1, 2);
}

/* export 81: the monsters (0x80-0xBB) on side 0 (record +0x97) into out (s16, -1 ended; when not 0); returns how
 * many */
__attribute__((optimize("no-ivopts")))
ORIG(0x0602A958) s32 x002_side0_monsters(s16 *out)
{
    s32 id, n = 0;
    for (id = 0x80; id <= 0xBB; id++) {
#if OPT_FIX_DEAD_GUESTS_LIST
        if (*(s16 *)(x002_record(id) + 0x82) <= 0) continue;   /* the PD's: no dead guests */
#endif
        if (x002_record(id)[0x97]) continue;
        if (out) *out++ = id;
        n++;
    }
    if (out) *out = -1;
    return n;
}

/* export 20: the characters (0-59) of a kind into out (s16, -1 ended; when not 0); returns how many; none while game
 * state +0x101 is 0. By the force nibble (group g, reserve bit) against game state +0x102 (the current group): mode
 * 0 in the group, 1 active in it, 2 in its reserve, 3 in it and in battle group +0x101 (record +0x98), 4 on the field
 * (+0x99), 5 in any group, above 5 active in group mode & 7 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x0602A9AC) s32 x002_members(u32 mode, s16 *out)
{
    s32 n = 0, id, v, g, hit;
    u8 *r;
#if OPT_FIX_SLOWDOWN
    {
        /* the same list and count: the force nibbles read in place (x002_nibble's f = id * 4: byte id >> 1, the high half for an odd id), the
         * game state's bytes read once and the mode tested once, outside the loop. Modes 0, 1, 2 and 6 up are one compare of the nibble
         * (mask 7 or 15) with a target (a group above 7 matches nothing, as g == group never holds for g <= 7); mode 5 any group; modes 3
         * and 4 read the character's record (id <= 59: CHAR_REC) */
        u8 *gs = GS;
        s32 front = gs[0x101], grp = gs[0x102], mask, tv;
        if (front) {
            const u8 *fl = FLAGS;
            if (mode == 3 || mode == 4) {
                const u8 *rec = (const u8 *)CHAR_REC(0);
                for (id = 0; id <= 59; id++, rec += 0xB0) {
                    v = id & 1 ? fl[id >> 1] >> 4 : fl[id >> 1] & 15;
                    g = v & 7;
                    hit = mode == 3 ? g == grp && rec[0x98] == front : rec[0x99] != 0;
                    if (hit) {
                        n++;
                        if (out) *out++ = id;
                    }
                }
            } else if (mode == 5) {
                for (id = 0; id <= 59; id++) {
                    v = id & 1 ? fl[id >> 1] >> 4 : fl[id >> 1] & 15;
                    if (v & 7) {
                        n++;
                        if (out) *out++ = id;
                    }
                }
            } else {
                mask = mode == 0 ? 7 : 15;
                tv = mode > 5 ? (s32)(mode & 7) : grp > 7 ? 0x100 : mode == 2 ? grp | 8 : grp;
                for (id = 0; id <= 59; id += 2) {
                    s32 bb = fl[id >> 1];
                    if ((bb & mask) == tv) {
                        n++;
                        if (out) *out++ = id;
                    }
                    if (((bb >> 4) & mask) == tv) {
                        n++;
                        if (out) *out++ = id + 1;
                    }
                }
            }
        }
        if (out) *out = -1;
        return n;
    }
#endif
    if (GS[0x101]) {
        for (id = 0; id <= 59; id++) {
            v = x002_nibble(id * 4);
            g = v & 7;
            r = x002_record(id);
            if (mode == 0) hit = g == GS[0x102];
            else if (mode == 1) hit = g == GS[0x102] && !(v & 8);
            else if (mode == 2) hit = g == GS[0x102] && (v & 8);
            else if (mode == 3) hit = g == GS[0x102] && r[0x98] == GS[0x101];
            else if (mode == 4) hit = r[0x99] != 0;
            else if (mode == 5) hit = g != 0;
            else hit = g == (mode & 7) && !(v & 8);
            if (hit) {
                n++;
                if (out) *out++ = id;
            }
        }
    }
    if (out) *out = -1;
    return n;
}

/* ---- friendship, saves --------------------------------------------------------------------------------------- */

/* friendship points: a byte per pair of characters a < b at (b - 1) b / 2 + a */
#define FRIEND_AT(a, b) ((u8 *)0x060304E0)[((b) - 1) * (b) / 2 + (a)]

/* export 37: a unit's class tier: 2 above class 71, 1 above 31, else 0 */
ORIG(0x0602B044) s32 x002_class_tier(s32 id)
{
    s32 c = CLS_REC(x002_record(id));
    if (CLS_GT71(c)) return 2;
    return CLS_GT31(c);
}

/* export 28: the friendship points of two characters in the same group (force nibble bits 0-2); 0 for a character
 * with itself or two groups, -1 for an id above 59 */
ORIG(0x0602B074) s32 x002_friend_points(u32 a, u32 b)
{
    s32 g, lo, hi;
    if (a == b) return 0;
    if (a > 59 || b > 59) return -1;
    g = x002_nibble(a * 4) & 7;
    if ((x002_nibble(b * 4) & 7) != g) return 0;
    lo = (s32)a > (s32)b ? b : a;
    hi = (s32)a > (s32)b ? a : b;
    return FRIEND_AT(lo, hi);
}

/* export 29: a pair's friendship points + d, within -100..100 (kept in a byte); returns them (0 for a character with
 * itself, -1 for an id above 59) */
ORIG(0x0602B0F0) s32 x002_friend_add(u32 a, u32 b, s32 d)
{
    s32 lo, hi, v;
    u8 *p;
    if (a == b) return 0;
    if (a > 59 || b > 59) return -1;
    lo = (s32)a > (s32)b ? b : a;
    hi = (s32)a > (s32)b ? a : b;
    p = &FRIEND_AT(lo, hi);
    v = *p + d;
    if (v < -100) v = -100;
    if (v > 100) v = 100;
    *p = v;
    return v;
}

/* a pair's friendship points set to v, within -100..100 (0x0602B3D4); returns them (0 / -1 as export 29) */
ORIG(0x0602B14C) s32 x002_friend_set(u32 a, u32 b, s32 v)
{
    s32 lo, hi;
    if (a == b) return 0;
    if (a > 59 || b > 59) return -1;
    lo = (s32)a > (s32)b ? b : a;
    hi = (s32)a > (s32)b ? a : b;
    if (v < -100) v = -100;
    if (v > 100) v = 100;
    FRIEND_AT(lo, hi) = v;
    return v;
}

/* n bytes copied from a to b (dir not 0) or from b to a */
__attribute__((optimize("no-ivopts")))
ORIG(0x0602B1A4) void x002_copy(u8 *a, u8 *b, s32 n, s32 dir)
{
    u8 *s = dir ? a : b, *d = dir ? b : a;
    s32 i;
    for (i = 0; i < n; i++) *d++ = *s++;
}

/* a save's game data into (dir 1) or out of (dir 0) buf: the game state (0x1A0 bytes, at +12), the event flags
 * (+0x1AC), 0x060311A0 (+0x3AC), 0x06030DF0 (+0x4AC), the friendship points (+0x5AC); then by the save's version
 * word +8 (& 0xFFF0) the character and monster records: 0xF310 21 characters (+0x23F8) and 34 monsters (+0xC98),
 * 0xF320 40 and 34, 0xF330 60 characters (+0x35D8) and 60 monsters. Returns 0, or -1 for no buffer or another
 * version (the records then not copied) */
ORIG(0x0602B1D4) s32 x002_save_data(u8 *buf, s32 dir)
{
    s32 v, n;
    if (!buf) return -1;
    x002_copy((u8 *)0x06030C50, buf + 12, 0x1A0, dir);
    x002_copy((u8 *)0x06030FA0, buf + 0x1AC, 0x200, dir);
    x002_copy((u8 *)0x060311A0, buf + 0x3AC, 0x100, dir);
    x002_copy((u8 *)0x06030DF0, buf + 0x4AC, 0x100, dir);
    x002_copy((u8 *)0x060304E0, buf + 0x5AC, 0x6EA, dir);
    v = *(u32 *)(buf + 8) & 0xFFF0;
    if (v == 0xF330 || (OPT_SAVE_UNIFIED && (v == 0xF310 || v == 0xF320))) {   /* (the unified save: S3's layout for
                                                                                   every scenario, save_unified.h) */
        x002_copy((u8 *)0x06033BE0, buf + 0x35D8, 0x2940, dir);
        x002_copy((u8 *)0x060312A0, buf + 0xC98, 0x2940, dir);
        return 0;
    }
    if (v == 0xF320) n = 0x1B80;
    else if (v == 0xF310) n = 0xE70;
    else return -1;
    x002_copy((u8 *)0x06033BE0, buf + 0x23F8, n, dir);
    x002_copy((u8 *)0x060312A0, buf + 0xC98, 0x1760, dir);
    return 0;
}

/* the map module's export 1 (X007 / X008 at 0x06054500): a unit's map object, 0 for none */
#define map_object CALLF(0x0605450C, u8 *, (s32))

/* export 30: a save made into buf: the play time (1ST's frame count 0x060214CC, at most 0x0CDFE5C4) into game state
 * +4, the game state's first word into buf +8 (the save's version), the leader's map position and facing (its map
 * object's words +12..+20 and +8) into game state +28..+40; then the data (0x0602B1D4, into buf) */
ORIG(0x0602B304) s32 x002_save(u8 *buf)
{
    u32 t = MEM32(0x060214CC);
    u8 *v = map_object(GS[0x100]);
    u8 *g = GS;
    *(u32 *)(buf + 8) = *(u32 *)g;
    if (t > 0x0CDFE5C4) t = 0x0CDFE5C4;
    *(u32 *)(g + 4) = t;
    if (v) {
        *(u32 *)(g + 28) = *(u32 *)(v + 12);
        *(u32 *)(g + 32) = *(u32 *)(v + 16);
        *(u32 *)(g + 36) = *(u32 *)(v + 20);
        *(s16 *)(g + 40) = *(s16 *)(v + 8);
    }
#ifdef PLATFORM_PC
    {
        s32 r = x002_save_data(buf, 1);
        pc_save_out(buf);                       /* the wide ids' unit planes into the save's container (wide_ids.h) */
        return r;
    }
#else
    return x002_save_data(buf, 1);
#endif
}

/* 1ST: n words cleared */
#define s1st_clear_words CALLF(FN1ST(0x0601706C), void, (u32, s32))

/* POISON_ELEMENT (the owner's SPL9, 6 Dec 2026: "apply to player characters and enemy units alike"): after a save's
 * characters are in the game (export 31, a load; export 32, a carry-over), each character whose base Poison resistance
 * (record +0x23) is 0 gets the average of its base Dark, Wind and Ice (+0x22, +0x20, +0x1E), rounded to the nearest
 * percent as the build's pass rounds the class rows (tools/data/poison_res.py: a third toward zero, two thirds away), and
 * its current stats are recomputed (+0x94 from +0x23). The base resistances are the class row's (x031_set_class copies
 * them), so this is the class row's value: a game saved before the switch gets what a new game has. A byte that is not 0
 * stays; a 0 result writes nothing.
 * A HELPER (8 Dec 2026, x002fit): one copy in the dead tail of x002_recompute's slot (whose C ends at 0x0602AED8; the Changing
 * Weather helper is at 0x0602AEE0, the first 128 bytes of the tail, and this one at 0x0602AF60 up to the slot's end 0x0602B044),
 * called from x002_load and x002_carry_over. It was inlined into both (always_inline: x002_load 96 -> 176 bytes, x002_carry_over
 * +8), and in the all-in-one layout with the cartridge switches X002's functions needed 68 bytes more than its code region has
 * (relink: "finds no free part"; the S1 and S2 layouts fit) */
#if OPT_POISON_ELEMENT
HELPER(0x0602AF60)
ORIG(0x0602AF60) void x002_poison_fill(void)
{
    s32 c, s, q;
    s8 *r;
    for (c = 0; c < 60; c++) {
        r = (s8 *)x002_record(c);
        if (r[0x23]) continue;
        s = r[0x22] + r[0x20] + r[0x1E];
        q = (s + ((s >> 31) | 1)) / 3;          /* sign(s) x ((|s| + 1) / 3): C division truncates toward zero */
        if (!q) continue;
        r[0x23] = q;
        x002_recompute(c);
    }
}
#endif

/* export 31: a save loaded from buf: the monster records cleared (0xA50 words: 60 records), the data (out of buf),
 * and game state +0xFD from the Saturn's sound setting (BIOS area word +0x10 bit 0x200, mono: 0; else 1; SF3X build
 * 85 makes it always 1, Battle Scenes On); returns the data's result */
ORIG(0x0602B374) s32 x002_load(u8 *buf)
{
    s32 r;
    s1st_clear_words(0x060312A0, 0xA50);
    WIDE_UNITS_CLEAR(PC_WU_MON0, 60);           /* (the PC) the monsters' planes with their records */
    r = x002_save_data(buf, 0);
#ifdef PLATFORM_PC
    pc_save_in(buf);                            /* the wide ids' unit planes of units 0-59 from the save's container */
#endif
    GS[0xFD] = (*(u32 *)(MEM32(0x06004F10) + 16) & 0x200) ? 0 : 1;
#if BANK_SYNC && OPT_SAVE_UNIFIED
    /* (the Synchronology's save, 25 Nov 2026) the layer handed its own campaign: a Continue of the cut's file has put
     * the file's campaign block there (save_unified.h su_camp, in su_load before this), which the layer then keeps;
     * every other load marked it unread (version 0), so the bank is the version word's as below */
    if (OPT_SCENARIO_BANKS && BANK_LAYER_READY) bank_after_load((const BankCampaign *)BANKSYM_bank_campaign, *(u32 *)GS);
#else
    if (OPT_SCENARIO_BANKS && BANK_LAYER_READY) bank_after_load(0, *(u32 *)GS);   /* the bank by the version word */
#endif
#if OPT_POISON_ELEMENT
    x002_poison_fill();                         /* (a game saved before the switch: the characters' Poison resistance) */
#endif
    return r;
}

/* export 38: the leader (game state +0x100) */
ORIG(0x0602B788) u32 x002_leader(void)
{
    return GS[0x100];
}

/* export 64: which of a character's weapon types (record +0x5A..+0x5D) its weapon's (item row byte 2) is, 0-3; 0 for
 * no weapon, no match or an id above 127 */
ORIG(0x0602B79C) s32 x002_weapon_slot(s32 id)
{
    u8 *r = x002_record_stub(id);
    s32 item, type, k;
    if (id > 127) return 0;
    item = *(s16 *)(r + 0x2C);
    if (!item) return 0;
    type = x002_item_row(item)[2];
    for (k = 0; k <= 3; k++)
        if (r[0x5A + k] == type) break;
    return k == 4 ? 0 : k;
}

/* ---- the force restored, portraits, overlays, groups, a new game ---------------------------------------------- */

/* export 65: force members restored (members mode 0, by list index; -1 all): HP and MP to their maxima (a member at
 * 0 HP keeps 0 and its MP), statuses +0x9B..+0xA2, +0xA4, +0xA5, +0xA7..+0xAB, +0xAD cleared, +0xAF (the last to hit
 * it) -1, the stats recomputed; poison (+0xA3) and +0xA6 are kept. Returns how many */
ORIG(0x0602B7FC) s32 x002_force_restore(s32 which)
{
    s16 ids[60];
    s32 n = x002_members_stub(0, ids), i, k = 0;
    u8 *r;
    for (i = 0; i < n; i++) {
        if (which != -1 && i != which) continue;
        r = x002_record(ids[i]);
        if (*(s16 *)(r + 0x82) > 0) {
            *(s16 *)(r + 0x82) = *(s16 *)(r + 0x10);
            r[0x84] = r[0x12];
        } else {
            *(s16 *)(r + 0x82) = 0;
        }
        r[0x9B] = 0; r[0x9C] = 0; r[0x9D] = 0; r[0x9E] = 0; r[0x9F] = 0; r[0xA0] = 0; r[0xA1] = 0; r[0xA2] = 0;
        r[0xA4] = 0; r[0xA7] = 0; r[0xA8] = 0; r[0xA9] = 0; r[0xAA] = 0; r[0xAB] = 0; r[0xAD] = 0;
        r[0xAF] = 0xFF;
        r[0xA5] = 0;
        x002_recompute(ids[i]);
        k++;
    }
    return k;
}

/* export 67: a unit's portrait id: 0x800 | n is n itself; a character its id + 60 x its class tier; 60 by the current
 * group (1 0xF6, 2 0xF0, 3 0xB4 once past scene 93 (game state +0x18) else 0xD9, others 0); a monster through its
 * map object (+92 low nibble 1; its model, *(+88) + 34) in the table 0x0602D3B0 ({model, portrait, ?}, -1 ended); -1
 * for a negative id or none.
 * (22 Dec 2026, ptf1: the owner saw Palsis's portrait for Benetram's lines in S1's battle 15) In S1's bank, actor 60 (group
 * 1's adviser) takes S1's own rule, S1 X002 0x06029BA0, by the battle id (game state +0x18), where S3's engine gives group 1
 * face 0xF6 (Palsis) whatever the battle: above 90 (S1's 0x79-0x7B) and 2-15 Benetram, S1's face 120 (KAO026, the file
 * of S3's face 0xB4, KAO060); 23-90 Palsis, S1's face 0xBA (KAO057, S3's 0xF6, KAO121); 1 and 16-22 Dantares, character
 * 1's own portrait (S1's code goes on with id 1); 0 (the field) Benetram too. The S1 bank's leader faces number those two
 * files as S1 does (0xB4 -> 120, 0xF6 -> 186), so the picture and the number are S1's. The S2 and PD banks keep S3's
 * rule: their own X002 give their group the same file (S2 0x0602B614: face 0xB4 = S3's 0xF0, KAO115; the PD's is S3's) */
__attribute__((optimize("no-tree-switch-conversion")))
#define LEADER_FACE(f)  (OPT_SCENARIO_BANKS && BANK_LAYER_READY ? bank_leader_face(f) : (f))
ORIG(0x0602B918) s32 x002_portrait(s32 id)
{
    const s16 *t = (const s16 *)0x0602D3B0;
    u8 *g = GS, *o;
    s32 sc = *(s16 *)(g + 24), k;
    if (id < 0) return -1;
    if (id & 0x800) return id & 0x7FF;
    if (id == 60) {
        k = g[0x102];
        if (OPT_SCENARIO_BANKS && k == 1 && BANK_LAYER_READY && BANK_ACTIVE == BANK_S1) {
            if (sc > 90) return bank_leader_face(0xB4);
            if (sc > 22) return bank_leader_face(0xF6);
            if (sc <= 15 && sc != 1) return bank_leader_face(0xB4);
            id = 1;
        } else {
            if (k == 2) return LEADER_FACE(0xF0);
            if (k > 2) {
                if (k != 3) return 0;
                return sc > 93 ? LEADER_FACE(0xB4) : LEADER_FACE(0xD9);
            }
            return k == 1 ? LEADER_FACE(0xF6) : 0;
        }
    }
    if (id <= 60) {
        if (OPT_SCENARIO_BANKS && BANK_LAYER_READY && (k = bank_actor_face(id)) >= 0) return k;
        return id + x002_class_tier(id) * 60;
    }
    if (OPT_SCENARIO_BANKS && BANK_LAYER_READY && bank_npc_faces()) t = (const s16 *)bank_npc_faces();
    o = map_object(id);
    if (!o) return -1;
    if ((o[92] & 15) != 1) return -1;
    k = *(s16 *)(*(u32 *)(o + 88) + 34);
    for (; *t != -1; t += 3)
        if (*t == k) return (u16)t[1];
    /* OPT_SPRITE_PORTRAITS (sprite_portrait.h): a monster, boss or guest who speaks gets its sprite portrait: a battle
     * unit (ids 128-191: monsters, bosses, the side-0 guests) or an actor drawn with a battle unit's sprite (200 + X007's
     * sheet row); the townspeople's sprites (60-199) and a sheet's own poses (0x189 up) keep none */
    if (OPT(SPRITE_PORTRAITS) && (u32)k < 0x400 && (id >= 128 || SP_MON(k))) return SP_FACE(k);
    return -1;
}

/* 1ST: a file loaded (id, address) and waited for */
#define s1st_load_file CALLF(FN1ST(0x060124F4), s32, (s32, u32))

/* export 68: with flag 0x103 file 0x1D7 loaded to 0x06070000; then that module's export 1 (0x0607000C), whose result
 * it returns */
ORIG(0x0602BA24) s32 x002_overlay_in(void)
{
    if (x002_flag_stub(0x103)) s1st_load_file(0x1D7, 0x06070000);
    return CALLF(0x0607000C, s32, (void))();
}

/* export 69: the module at 0x06070000's export 2 (0x06070018); then with flag 0x103 file 0x1CE loaded there (the
 * load's result returned; else 0) */
ORIG(0x0602BA60) s32 x002_overlay_out(void)
{
    CALLF(0x06070018, void, (void))();
    if (x002_flag_stub(0x103)) return s1st_load_file(0x1CE, 0x06070000);
    return 0;
}

/* the first flag of the current group's block of counters (game state +0x102 & 3: groups 2 and 3 at 0x180 and 0xE80,
 * the others at 0) */
__attribute__((optimize("no-tree-switch-conversion")))
ORIG(0x0602BA9C) u32 x002_group_block(void)
{
    s32 k = GS[0x102] & 3;
    return k == 2 ? 0x180 : k == 3 ? 0xE80 : 0;
}

/* export 79: counter k of the current group's block (a flag byte) */
ORIG(0x0602BACC) u32 x002_group_counter(s32 k)
{
    return x002_flag_byte_stub(x002_group_block() + k * 8);
}

/* export 80: counter k of the current group's block set to v */
ORIG(0x0602BAF0) s32 x002_group_counter_set(s32 k, u32 v)
{
    return x002_flag_byte_set_stub(x002_group_block() + k * 8, v);
}

/* export 83: the scenario (game state +0x101) set to s, or with 0 the next (1-3 round); then its leader and group
 * (+0x100, +0x102): 1 character 0 and group 1, 2 character 20 and 2, 3 character 7 and 3 */
ORIG(0x0602BB1C) u32 x002_scenario(u32 s)
{
    if (!s) {
        GS[0x101]++;
        if (GS[0x101] > 3) GS[0x101] = 1;
        s = GS[0x101];
    } else {
        GS[0x101] = s;
    }
    if (s == 1) {
        GS[0x100] = 0;
        GS[0x102] = 1;
    } else if (s == 2) {
        GS[0x100] = 20;
        GS[0x102] = 2;
    } else if (s == 3) {
        GS[0x100] = 7;
        GS[0x102] = 3;
    } else {
        return s;
    }
    return 0x102;
}

/* export 10: a new game's data: the game state, event flags, 0x060311A0, 0x06030DF0, all unit records and the
 * friendship points cleared (the last as 0x6EA words: past the table, over what was cleared already), the rare-item index,
 * X033's export 0 (0x06078000), then scene 43 entry 4 (game state +0x10, +0x12); returns X033's result */
ORIG(0x0602BBB4) s32 x002_new_game(void)
{
    s32 r;
    s1st_clear_words(0x06030C50, 104);
    s1st_clear_words(0x06030FA0, 128);
    s1st_clear_words(0x060311A0, 64);
    s1st_clear_words(0x06030DF0, 64);
#ifdef PLATFORM_PC
    {                                           /* (P1b A) the counts above the two tables' with them (pc_sizes.h PC_SZ_DEPOT_COUNTS) */
        u32 *a = (u32 *)PC_SZ_DEPOT_COUNTS, *b = (u32 *)PC_SZ_DEALS_COUNTS, i;
        for (i = 0; i < PC_SZ_COUNTS_USED / 4; i++) a[i] = b[i] = 0;
    }
#endif
    s1st_clear_words(0x060312A0, 0xA50);
    s1st_clear_words(0x06033BE0, 0xA50);
#if CHX_ON
    CHX_CLEAR_CALL();                              /* (Extended characters: the records of ids 61 up, their nibbles and points, on the cartridge) */
#endif
    WIDE_UNITS_CLEAR(PC_WU_MON0, 120);          /* (the PC) the planes of the 120 records cleared above: a loaded game's wide ids must not read on */
    s1st_clear_words(0x060304E0, 0x6EA);
    x002_rare_init();
#if OPT_SKILL_TREE
    SK_CLEAR_CALL();                               /* (with the cartridge present: the skill state on the cartridge, skill_state.h: no skills, no points; a carried-in game's block is read after) */
#endif
#if OPT_BESTIARY_TRACKERS
    if (CART_PRESENT()) bt_clear();             /* (the Bestiary Trackers' counters on the cartridge, bestiary_trackers.h: a new game counts from 0; a carried-in game's block is read after) */
#endif
    if (OPT(SPLIT_BATTLE)) {                        /* (the Synchronology's split battles) no battle waits in a new game */
        SPLIT_REC[0] = 0;
        SPLIT_TMP[0] = 0;
        SPLIT_ARM = 0;
    }
    r = CALLF(0x06078000, s32, (void))();
    *(s16 *)(GS + 16) = BANK_NEW_GAME_SCENE;        /* (banks.h: 0x2B, the PD Standalone's 14) */
    /* (23 Nov 2026, the all-in-one Definitive: OPT_CAMPAIGN_SELECT with the layer) Scenario 1 or 2 chosen on the
     * Campaign select (campsel.h CAMPSEL_CHOICE, 0x10 + the bank): the scene number BANK_CHOICE_SCENE + bank, past S3's
     * rows, which S3's bank file holds a new-game portal for (that bank's new game); Scenario 3, or no choice: 0x2B */
    if (OPT_CAMPAIGN_SELECT && OPT_SCENARIO_BANKS
        && (u32)(MEM8(CAMPSEL_CHOICE) - (CAMPSEL_ACT_BANK + 1)) < BANK_COUNT - 1)
        *(s16 *)(GS + 16) = BANK_CHOICE_SCENE + (MEM8(CAMPSEL_CHOICE) - CAMPSEL_ACT_BANK);
    /* (BANK_SYNC, the Synchronology: S3's room, where the list's CAMPSEL_ACT_SYNC leaves; BANK_CHOICE_SCENE + 4, whose
     * portal starts the cut) */
    if (BANK_SYNC && OPT_CAMPAIGN_SELECT && OPT_SCENARIO_BANKS && MEM8(CAMPSEL_CHOICE) == CAMPSEL_ACT_SYNC)
        *(s16 *)(GS + 16) = BANK_CHOICE_SCENE + 4;
    *(s16 *)(GS + 18) = 4;
    if (OPT_SCENARIO_BANKS && BANK_LAYER_READY) bank_new_game_arm();   /* a bank's new-game portal may open */
    return r;
}

/* ---- items ----------------------------------------------------------------------------------------------------- */

/* item rows (24 bytes, 0x0602D54C + 24 x kind; ENGINE_NOTES): +2 type (0-9 not worn; 10-99 weapons, type / 10 > 9
 * accessories; 0x81 any class), +3 flags (0x10 counted when sold, 0x20 / 0x30 listed, 0x80 counted past 9), +4 equip
 * rules (1 promoted, 2 twice promoted, 4 listed characters, 8 male, 16 female), +22 the spell it casts.
 * A unit carries 4 items (+0x30, s16 each: kind | 0x4000 cracked) and wears a weapon (+0x2C) and an accessory (+0x2E) */
#define ITEMS(r)  ((s16 *)((r) + 0x30))
#define WORN(r)   ((s16 *)((r) + 0x2C))

/* export 41: an item's row. OPT_SCENARIO_BANKS: the ids past S3's 300 (the scenarios' own items) from the rows the
 * image's builder puts at the end of X002's code region (banks.h BANK_ITEM_ROWS). (xit2, 22 Dec 2026) OPT_EXTENDED_ITEMS: the
 * ids from banks.h BANK_ITEM_BLOCK_FIRST (318 with the layer, 300 without) to 511 from the item block's rows on the cartridge
 * (item_block.h), which x002_main reads at its start; a build with the switch does not start without the cartridge */
ORIG(0x0602BC48) u8 *x002_item_row(s32 kind)
{
#if ITEM_BLOCK_ON
    if ((u32)(kind & ITEM_ID_MASK) >= BANK_ITEM_BLOCK_FIRST)
        return (u8 *)ITEM_BLOCK_ROWS + ((kind & ITEM_ID_MASK) - BANK_ITEM_BLOCK_FIRST) * ITEM_ROW_SIZE;
#endif
    if (OPT_SCENARIO_BANKS && (u32)((kind & ITEM_ID_MASK) - BANK_ITEM_FIRST) < BANK_ITEM_ROWS_N)
        return (u8 *)BANK_ITEM_ROWS + ((kind & ITEM_ID_MASK) - BANK_ITEM_FIRST) * 24;
    return (u8 *)ITEM_ROWS_REFERENCE + (kind & ITEM_ID_MASK) * 24;
}

/* is the unit in the list at 0x0602D544 (0xFF ended) of who may use items with rule 4 */
ORIG(0x0602BC60) s32 x002_item_listed(s32 id)
{
    const u8 *p = (const u8 *)0x0602D544;
    for (; *p != 0xFF; p++)
        if (*p == id) return 1;
    return 0;
}

/* export 42: may the unit equip kind: 0 yes; -1 not equipment, -2 not its weapon types (the 8 at record +0x5A),
 * -3 not listed, -4 the wrong sex (record +0x0F: 1 male, 2 female), -5 not promoted (class +0x78 to 31), -6 not
 * twice promoted (to 71) */
ORIG(0x0602BC84) s32 x002_can_equip(s32 id, s32 kind)
{
    u8 *r = x002_record(id);
    u32 cls = CLS_REC(r);
    u8 *e = x002_item_row(kind);
    u32 t = e[2], f = e[4];
    s32 i;
    if (t <= 9) return -1;
    if (t != 0x81) {
        for (i = 0; i < 8; i++)
            if (r[0x5A + i] == t) break;
        if (i == 8) return -2;
#if OPT_SINGLE_WEAPON
        if (SW_REFUSES(r, id, t)) return -2;   /* weapons: only the drawn type */
#endif
    }
    if ((f & 4) && !x002_item_listed(id)) return -3;
    if ((f & 8) && r[0x0F] != 1) return -4;
    if ((f & 16) && r[0x0F] != 2) return -4;
    if ((f & 1) && CLS_LE31(cls)) return -5;
    if ((f & 2) && CLS_LE71(cls)) return -6;
    return 0;
}

/* export 43: kind put in the unit's first free item slot; the slot, or -1 when it carries 4 */
ORIG(0x0602BD6C) s32 x002_item_add(s32 id, s32 kind)
{
    s16 *it = ITEMS(x002_record(id));
    s32 i;
    for (i = 0; i < 4; i++)
        if (!it[i]) {
            it[i] = kind;
            return i;
        }
    return -1;
}

/* export 44: kind given to the leader (0x06030D50), else the first active member, else the first other member, with
 * room; who took it, or -1 */
ORIG(0x0602BDA4) s32 x002_item_give(s32 kind)
{
    s16 ids[62];
    s32 n, i;
    if (x002_item_add(*(u8 *)0x06030D50, kind) >= 0) return *(u8 *)0x06030D50;
    n = x002_members(1, ids);
    for (i = 0; i < n; i++)
        if (x002_item_add(ids[i], kind) >= 0) return ids[i];
    n = x002_members(2, ids);
    for (i = 0; i < n; i++)
        if (x002_item_add(ids[i], kind) >= 0) return ids[i];
    return -1;
}

/* export 66: where kind is worn: 0 weapon, 1 accessory, -1 not worn */
ORIG(0x0602BE40) s32 x002_equip_slot(s32 kind)
{
    u32 q = (u8)(x002_item_row(kind)[2] / 10);
    if (!q) return -1;
    return q > 9;
}

s32 x002_item_remove(s32 id, s32 slot);

/* export 45: the item in slot put on (what was worn takes its slot); -1 when the unit can't, else 0 */
ORIG(0x0602BE80) s32 x002_equip(s32 id, s32 slot)
{
    u8 *r = x002_record(id);
    s16 *it = ITEMS(r) + slot, *w;
    s32 v = *it, kind = v & ITEM_ID_MASK, q = x002_equip_slot(kind);
    if (x002_can_equip(id, kind)) return -1;
    w = WORN(r) + q;
    if (!*w) {
        *w = v;
        x002_item_remove(id, slot);
    } else {
        *it = *w;
        *w = v;
    }
    x002_recompute(id);
    return 0;
}

/* export 46: the item in slot dropped, the others moved up */
ORIG(0x0602BF18) s32 x002_item_remove(s32 id, s32 slot)
{
    s16 *it = ITEMS(x002_record(id)), *d = it;
    s32 i, n = 0;
    it[slot] = 0;
    for (i = 0; i < 4; i++)
        if (it[i]) {
            *d++ = it[i];
            n++;
        }
    for (; n < 4; n++) it[n] = 0;
    x002_recompute(id);
    return 0;
}

/* export 47: the item in slot cracked (0x4000); -1 for an empty slot */
ORIG(0x0602BF84) s32 x002_item_crack(s32 id, s32 slot)
{
    s16 *it = ITEMS(x002_record(id)) + slot;
    if (!*it) return -1;
    *it |= 0x4000;
    return 0;
}

/* export 48: the item in slot repaired */
ORIG(0x0602BFB4) s32 x002_item_repair(s32 id, s32 slot)
{
    s16 *it = ITEMS(x002_record(id)) + slot;
    if (!*it) return -1;
    *it &= ~0x4000;
    return 0;
}

u8 *x002_spell_row(s16 sp);

/* export 49: the type (spell row +0: 1 attack, 2 heal) of the spell kind casts */
ORIG(0x0602BFE4) u32 x002_item_spell_type(s32 kind)
{
    u8 *e = x002_item_row(kind);
    return *x002_spell_row(SPELL_XGET(SPELL_PL_ITEM, kind & ITEM_ID_MASK, &e[22]));
}

/* export 53: the unit's skill entry for its weapon's type (4 at +0x62: {type, ?, u16 points}), taken when missing;
 * 0 when all 4 hold other types */
ORIG(0x0602C008) u8 *x002_skill_entry(s32 id)
{
    u8 *r = x002_record(id), *p = r + 0x62;
    u32 t = x002_item_row(WORN(r)[0])[2];
    s32 i;
    for (i = 0; i < 4; i++, p += 4) {
        if (*p == t) break;
        if (!*p) {
            *p = t;
            break;
        }
    }
    if (i == 4) return 0;
    return p;
}

/* export 54: n points added to the weapon type's skill (to 9,999); -1 with no entry */
ORIG(0x0602C060) s32 x002_skill_add(s32 id, s32 n)
{
    u8 *p = x002_skill_entry(id);
    u32 v;
    if (!p) return -1;
    v = (u16)(*(s16 *)(p + 2) + n);
    *(u16 *)(p + 2) = v;
    if (v > 9999) *(u16 *)(p + 2) = 9999;
    return 0;
}

/* item counts (256 bytes each: the deals 0x06030DF0, rare items sold to shops; the depot 0x060311A0, items sent to
 * storage when a bag is full): a nibble per item (0-9; item k in byte k / 2, even high), or a byte (0-99) from 150 on
 * for items with row flag 0x80, by the index at 0x06036520 */
#define RARE_INDEX ((u8 *)ITEM_RARE_INDEX_REFERENCE)   /* 0x06036520 (registry_items.h) */
#define DEALS      ((u8 *)ITEM_DEALS_REFERENCE)        /* 0x06030DF0 */
#define DEPOT      ((u8 *)ITEM_DEPOT_REFERENCE)        /* 0x060311A0 */
#define s1st_sound        CALLF(FN1ST(0x060128E8), void, (s32))
#define s1st_debug_number CALLF(FN1ST(0x06014354), void, (s32, s32, s32))

/* the rare-item index built (items 0-299, S3's table: registry_items.h ITEM_COUNT_REFERENCE; the counters from byte 150,
 * ITEM_RARE_FIRST_REFERENCE, to the table's end); too many flagged items debug print "ERROR EXTENDED ITEMS TOO MANY." with
 * a sound; the count is debug printed */
ORIG(0x0602C0B4) void x002_rare_init(void)
{
    u8 *f = (u8 *)ITEM_ROWS_REFERENCE + ITEM_ROW_FLAGS, *x = RARE_INDEX;
    s32 next = ITEM_RARE_FIRST_REFERENCE, i;
    for (i = 0; i < ITEM_COUNT_REFERENCE; i++, f += ITEM_ROW_SIZE, x++) {
        if (*f & ITEM_F_BYTE_COUNT) {
            if (next > ITEM_COUNTS_BYTES_REFERENCE - 1) {
                s1st_debug_print(0x0602C094, 10, 10);
                s1st_sound(0x202);
                continue;
            }
            *x = next++;
        } else {
            *x = 0;
        }
    }
    s1st_debug_number(next - ITEM_RARE_FIRST_REFERENCE, 10, 11);     /* (void: its only caller, new game, calls X033 next) */
}

#ifdef PLATFORM_PC
/* (P1b A, 15 Dec 2026: the owner's SF3PC answers P1 "B) 99" and P1b "A)", every edition but Base; docs/PC_SIZES.md section 7) the PC
 * keeps up to PC_DEPOT_MOST (99; the Base editions 9) of an item in the live depot and the live deals. The 256-byte tables stay the
 * Saturn's view of the counts: a nibble up to 9, a rare item's byte up to 99, a scenario item's byte up to 9, so the game's save, the bank
 * layer's copies and an older program read them as ever. A count the table cannot hold (10 or more of an item without a rare byte) is in
 * the table's count plane (PC_SZ_DEPOT_COUNTS, PC_SZ_DEALS_COUNTS), with 9 in the table; the plane's byte is 0 for every other count.
 * The planes go into the save's container (SF3PC savewide.cpp, through pc_save_out / pc_save_in) and are 0 when a save has none */
#define PC_COUNTS(t)    ((t) == DEPOT ? (u8 *)PC_SZ_DEPOT_COUNTS : (t) == DEALS ? (u8 *)PC_SZ_DEALS_COUNTS : (u8 *)0)
#endif

/* an item's count in a table; -1 past item 299 (OPT_SCENARIO_BANKS: the scenarios' own items, ids 300-317, a byte
 * each from the table's end down: banks.h BANK_ITEM_COUNT_AT) */
ORIG(0x0602C140) s32 x002_count(u8 *t, s32 kind)
{
    s32 k = kind & ITEM_ID_MASK, x;
#ifdef PLATFORM_PC
    u8 *c = PC_COUNTS(t);
    if (c && c[k]) return c[k];                 /* (P1b A) 10 or more: the plane's (only an item the table counts has a byte there) */
#endif
    if (k >= BANK_ITEM_FIRST) {
        if (!OPT_SCENARIO_BANKS || k > BANK_ITEM_LAST) return -1;
        return t[BANK_ITEM_COUNT_AT(k)];
    }
    x = RARE_INDEX[k];
    if (x) return t[x];
    if (k & 1) return t[k / 2] & 15;
    return t[k / 2] >> 4;
}

/* an item's count set (clamped to 0-9 or 0-99: -1 then, and past item 299; OPT_SCENARIO_BANKS: ids 300-317 in their
 * bytes, 0-9) */
ORIG(0x0602C1A0) s32 x002_count_set(u8 *t, s32 kind, s32 v)
{
    s32 k = kind & ITEM_ID_MASK, x, ret = 0;
    u8 *p;
    if (k >= BANK_ITEM_FIRST && (!OPT_SCENARIO_BANKS || k > BANK_ITEM_LAST)) return -1;
    if (v < 0) {
        v = 0;
        ret = -1;
    }
#ifdef PLATFORM_PC
    if ((p = PC_COUNTS(t)) != 0) {
        /* (P1b A) the live depot or deals: up to PC_DEPOT_MOST of an item without a rare byte (a rare item's byte keeps 99, as on the
         * Saturn). A count already above the most (a game saved with 99, played on with 9: the Base edition) is not cut: only a raise
         * past both is refused. Above 9 the plane holds the count and the table 9 (the table's own clamp below then changes nothing) */
        s32 rare = k < BANK_ITEM_FIRST && RARE_INDEX[k], most = rare ? 99 : PC_DEPOT_MOST, had = p[k];
        if (v > most && v > had) {
            v = most > had ? most : had;
            ret = -1;
        }
        if (!rare && v > 9) {
            p[k] = v;
            v = 9;
        } else {
            p[k] = 0;
        }
    }
#endif
    if (OPT_SCENARIO_BANKS && k >= BANK_ITEM_FIRST) {
        if (v > 9) {
            v = 9;
            ret = -1;
        }
        t[BANK_ITEM_COUNT_AT(k)] = v;
        return ret;
    }
    x = RARE_INDEX[k];
    if (x) {
        if (v > 99) {
            v = 99;
            ret = -1;
        }
        t[x] = v;
        return ret;
    }
    if (v > 9) {
        v = 9;
        ret = -1;
    }
    p = t + k / 2;
    if (k & 1) *p = (*p & 0xF0) | v;
    else *p = (*p & 0x0F) | (v << 4);
    return ret;
}

/* export 50: an item sold: with row flag 0x10 its deals count raised */
ORIG(0x0602C220) s32 x002_deal_add(s32 kind)
{
    s32 k = kind & ITEM_ID_MASK;
    if (!(x002_item_row(k)[3] & 0x10)) return 0;
    return x002_count_set(DEALS, k, x002_count(DEALS, k) + 1);
}

/* export 51: kind's deals count (mode 0; mode 1 only for row flags 0x30; else 0) */
ORIG(0x0602C270) s32 x002_deal_count(s32 kind, s32 mode)
{
    s32 k = kind & ITEM_ID_MASK;
    u8 *e = x002_item_row(k);
    if (mode == 0 || (mode == 1 && (e[3] & 0x30))) return x002_count(DEALS, k);
    return 0;
}

/* export 52: kind's deals count lowered (bought back) */
ORIG(0x0602C2C4) s32 x002_deal_take(s32 kind)
{
    return x002_count_set(DEALS, kind, x002_count(DEALS, kind) - 1);
}

/* export 73: kind's depot count raised */
ORIG(0x0602C2F8) s32 x002_depot_add(s32 kind)
{
    return x002_count_set(DEPOT, kind, x002_count(DEPOT, kind) + 1);
}

/* export 74: kind's depot count, as export 51 (0 for item 0) */
ORIG(0x0602C32C) s32 x002_depot_count(s32 kind, s32 mode)
{
    s32 k = kind & ITEM_ID_MASK;
    u8 *e = x002_item_row(k);
    if (!k) return 0;
    if (mode == 0 || (mode == 1 && (e[3] & 0x30))) return x002_count(DEPOT, k);
    return 0;
}

/* export 75: kind's depot count lowered */
ORIG(0x0602C38C) s32 x002_depot_take(s32 kind)
{
    return x002_count_set(DEPOT, kind, x002_count(DEPOT, kind) - 1);
}

/* ---- spells and stats ------------------------------------------------------------------------------------------ */

/* export 39: a spell's 20-byte row (0x0602F16C + 20 x spell; ids past 255 read spell 0; OPT_EXTENDED_SPELLS: ids 74-127 from the cartridge). BANK_PD_COMBAT (PD_STANDALONE.md 9.7,
 * difference 38): the PD has 77 spells, S3's table 74 (the weapon spells follow it): rows 74-76 (the PD's boss spells, Demon
 * Breath, Iom Beam, Poison Blow) are at 0x0602FF00, in the file's data S3's scene rows had (the PD bank's own come from its
 * bank file, so those 2,704 bytes are unused: pd_base.py CHOICES moves the PD's three rows there) */
ORIG(0x0602C3C0) u8 *x002_spell_row(s16 sp)
{
#if BANK_PD_COMBAT
    if ((u16)(sp - 74) < 3) return (u8 *)0x0602FF00 + (sp - 74) * 20;
#endif
#ifdef PLATFORM_PC
    /* OPT_WIDE_SPELLS: the ids from the original's count up are rows of the PC's table (PC_SZ_SPELL_ROWS, docs/PC_SIZES.md P16) */
    if (OPT(WIDE_SPELLS) && (u16)sp >= PC_SPELL_ORIG_N) return (u8 *)PC_SZ_SPELL_ROWS + (u16)sp * 20;
#endif
    /* OPT_EXTENDED_SPELLS (EXTENDED_SPELLS.md 3.2, phase 2): the ids 74-127 are rows of the cartridge's spell block
     * (registry_spells.h), spell 0's row when the block has none */
    if (OPT(EXTENDED_SPELLS) && SPELL_IS_EXT(sp)) return SPELL_ROW_EXT_CALL(sp);
    if ((u16)sp > 255) sp = 0;
    return (u8 *)0x0602F16C + sp * 20;
}

/* export 40: spell sp learned: a known one a level up (to level 3, 0-based), else into the first free of the 3 slots
 * at level 0; the slot, or -1 */
ORIG(0x0602C3E0) s32 x002_spell_learn(s16 id, s16 sp)
{
    u8 *r = x002_record(id);
    s32 i;
    for (i = 0; i < 3; i++)
        if (SPELL_UGET(&r[0x24 + i * 2]) == (WIDE_SEL(SPELLS, sp, (u16)sp))) {
            if (r[0x25 + i * 2] <= 2) r[0x25 + i * 2]++;
            return i;
        }
    for (i = 0; i < 3; i++)
        if (!SPELL_UGET(&r[0x24 + i * 2])) {
            SPELL_UPUT(&r[0x24 + i * 2], sp);
            r[0x25 + i * 2] = 0;
            return i;
        }
    return -1;
}

static inline s32 x002_clamp(s32 v, s32 hi)
{
    if (v > hi) return hi;
    if (v < 0) return 0;
    return v;
}

/* exports 55-63: a stat changed by d and clamped, the new value returned (the record fetched for each access, as
 * the original does). 55 HP (to max HP), 56 MP (to max MP) */
ORIG(0x0602C450) s32 x002_hp_add(s32 id, s32 d)
{
    s32 hi = *(s16 *)(x002_record(id) + 0x10);
    s32 v = x002_clamp(*(s16 *)(x002_record(id) + 0x82) + d, hi);
    *(s16 *)(x002_record(id) + 0x82) = v;
    return v;
}

ORIG(0x0602C4A0) s32 x002_mp_add(s32 id, s32 d)
{
    s32 hi = x002_record(id)[0x12];
    s32 v = x002_clamp(x002_record(id)[0x84] + d, hi);
    x002_record(id)[0x84] = v;
    return v;
}

/* 57 max HP (to 999), 58 max MP, 59 attack, 60 defence, 61 agility (to 250), 62 move, 63 +0x18 (to 9) */
ORIG(0x0602C4F4) s32 x002_max_hp_add(s32 id, s32 d)
{
    s32 v = x002_clamp(*(s16 *)(x002_record(id) + 0x10) + d, 999);
    *(s16 *)(x002_record(id) + 0x10) = v;
    return v;
}

ORIG(0x0602C53C) s32 x002_max_mp_add(s32 id, s32 d)
{
    s32 v = x002_clamp(x002_record(id)[0x12] + d, 250);
    x002_record(id)[0x12] = v;
    return v;
}

ORIG(0x0602C584) s32 x002_attack_add(s32 id, s32 d)
{
    s32 v = x002_clamp(x002_record(id)[0x14] + d, 250);
    x002_record(id)[0x14] = v;
    return v;
}

ORIG(0x0602C5CC) s32 x002_defence_add(s32 id, s32 d)
{
    s32 v = x002_clamp(x002_record(id)[0x15] + d, 250);
    x002_record(id)[0x15] = v;
    return v;
}

ORIG(0x0602C614) s32 x002_agility_add(s32 id, s32 d)
{
    s32 v = x002_clamp(x002_record(id)[0x16] + d, 250);
    x002_record(id)[0x16] = v;
    return v;
}

ORIG(0x0602C65C) s32 x002_move_add(s32 id, s32 d)
{
    s32 v = x002_clamp(x002_record(id)[0x17] + d, 9);
    x002_record(id)[0x17] = v;
    return v;
}

ORIG(0x0602C6A4) s32 x002_stat18_add(s32 id, s32 d)
{
    s32 v = x002_clamp(x002_record(id)[0x18] + d, 9);
    x002_record(id)[0x18] = v;
    return v;
}

/* export 82: the loaded scene file forgotten (0x0603664C = -1): export 1 loads it again */
ORIG(0x0602C6EC) void x002_scene_cache_clear(void)
{
    *(s32 *)0x0603664C = -1;
}

/* ---- scenes ---------------------------------------------------------------------------------------------------- */

/* the scene table: 16-byte rows (pointer at 0x06030260, SF3X moves it): +0 area, +2 the scene file (X1, to
 * 0x0605E000), +4 battle id, +6 the text bank (X5, to 0x00200000), +8 music, +10 map (MPD, to 0x00290000), +12
 * multi-front mode, +14 sprite sheet (CHR, to 0x00210000) */
#define SCENE_ROW   ((u8 *)(*(u32 *)0x06030260 + *(s16 *)(GS + 16) * 16))
/* what export 1 loaded last: the scene file, sprite sheet, text bank, and the scene prefetched */
#define LOADED_X1   (*(s32 *)0x0603664C)
#define LOADED_CHR  (*(s32 *)0x06036650)
#define LOADED_X5   (*(s32 *)0x06036658)
#define PREFETCHED  (*(s32 *)0x0603665C)

#define s1st_queue_load  CALLF(FN1ST(0x060124BC), void, (s32, u32))   /* a file queued (id, address; 0 its own) */
#if SNOW_ON_GROUND
/* (snow_ground.h) the scene's map: 1ST's s1st_snow_load (SNOW_AT_LOAD), its snow twin on a snow day, else the map as queued */
#define s1st_map_load    CALLF(FN1ST(0x060181C0), void, (s32, u32))
#else
#define s1st_map_load    s1st_queue_load
#endif
#define s1st_load_flush  CALLF(FN1ST(0x06011F7C), void, (void))
#define s1st_load_wait   CALLF(FN1ST(0x060120D8), void, (void))
#define s1st_sound_pump  CALLF(FN1ST(0x0601293C), void, (void))

/* export 2: the warp taken. 999 does nothing (the caller set the scene); 0x309 is scene 1 entry 2 (the title);
 * otherwise the current scene's section of its warp table (scene header +0x18, 0x0605E018: u32 words; a word with
 * bits 9-14 clear starts a section, bits 0-8 its scene, 0x1FF ends the table) gives the first warp with this id
 * (bits 9-14; 63 any) whose guard flag (bits 15-26; 0x7FF none) is clear: scene bits 0-8, entry bits 27-31; with
 * none, the section's first warp's scene, entry 0. The scene and entry go to game state +0x10 / +0x12; returns the
 * scene (999 when the table has no section for this scene) */
ORIG(0x0602C6F8) s32 x002_warp(s32 warp)
{
    s32 scene = *(s16 *)(GS + 16), to = 999, entry = 0;
    u32 *p = *(u32 **)0x0605E018, *first, w, id, flag;
    if (warp == 999) return 999;
    if (warp == 0x309) {
        to = 1;
        entry = 2;
    } else {
        for (;;) {
            w = *p++;
            if (w & 0x7E00) continue;
            w &= 0x1FF;
            if (w == 0x1FF) return 999;
            if (w == scene) break;
        }
        first = p;
        for (;;) {
            w = *p++;
            id = (w & 0x7E00) >> 9;
            flag = (w << 5) >> 20;
            if ((w & 0x1FF) == 0x1FF || !id) {
                to = *first & 0x1FF;
                break;
            }
            if (id != 63 && id != warp) continue;
            if (flag == 0x7FF || !x002_flag_stub(flag)) {
                to = w & 0x1FF;
                entry = w >> 27;
                break;
            }
        }
    }
    *(s16 *)(GS + 16) = to;
    *(s16 *)(GS + 18) = entry;
    return to;
}

/* export 5: a battle row's map, music and sprite sheet by the active scenario (game state +0x101, 1-4), from the
 * table at 0x06030264 (9 x 40 bytes: u32 scene, u8 music[4], u32 map[4], u32 sheet[4]; 0 keeps, an unset scenario
 * takes scenario 1's): the map also to game state +0x1A. 0 for no entry (or not a battle row), 2 when the sheet was
 * set, else 1 */
ORIG(0x0602CDC0) s32 x002_front_row(void)
{
    s32 scene = *(s16 *)(GS + 16), sc = GS[0x101], i;
    u8 *row = (u8 *)(*(u32 *)0x06030260 + scene * 16), *e = (u8 *)0x06030264;
    u32 v, n = 9;
    if (!*(s16 *)(row + 4)) return 0;
    if ((u32)(sc - 1) > 3) return 0;
    if (OPT_SCENARIO_BANKS && BANK_LAYER_READY && bank_fronts(&n)) e = (u8 *)bank_fronts(&n);   /* the bank's */
    for (i = 0; *(s32 *)e != scene; e += 40)
        if (++i >= (s32)n) return 0;
    v = e[3 + sc];
    if (!v) v = e[4];
    if (v) *(s16 *)(row + 8) = v;
    v = *(u32 *)(e + 4 + sc * 4);
    if (!v) v = *(u32 *)(e + 8);
    if (v) {
        *(s16 *)(row + 10) = v;
        *(s16 *)(GS + 26) = v;
    }
    v = *(u32 *)(e + 20 + sc * 4);
    if (!v) v = *(u32 *)(e + 24);
    if (!v) return 1;
    *(s16 *)(row + 14) = v;
    return 2;
}

/* export 1: the current scene's files: 0 the scene file, text bank and sheet prefetched (to their own buffers;
 * once per scene while flag 0x107 is set, which it sets), 1 the map prefetched, 2 the map loaded, 3 the scene file,
 * text bank and sheet loaded where they run (each only when not already there) and flag 0x107 set, 11 the sheet
 * prefetched, 12 the sheet loaded, 93 the text bank loaded, 99 file 0xE5 to 0x002D0000. Queued: 1ST 0x060120D8
 * waits. Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x0602CE78) s32 x002_scene_files(s32 mode)
{
    s32 scene = *(s16 *)(GS + 16);
    u8 *row = (u8 *)(*(u32 *)0x06030260 + scene * 16);
    if (mode == 0) {
        if (!x002_flag_stub(0x107)) PREFETCHED = -1;
        if (PREFETCHED == scene) return 0;
        s1st_load_flush();
        if (*(s16 *)(row + 2) != LOADED_X1) s1st_queue_load(*(s16 *)(row + 2), 0);
        if (*(s16 *)(row + 6) != LOADED_X5) s1st_queue_load(*(s16 *)(row + 6), 0);
        if (*(s16 *)(row + 14) != LOADED_CHR) s1st_queue_load(*(s16 *)(row + 14), 0);
        x002_flag_set_stub(0x107);
        PREFETCHED = scene;
    } else if (mode == 1) {
        s1st_map_load(*(s16 *)(row + 10), 0);
    } else if (mode == 2) {
        s1st_map_load(*(s16 *)(row + 10), 0x00290000);
    } else if (mode == 3) {
        if (*(s16 *)(row + 2) != LOADED_X1) {
            s1st_queue_load(*(s16 *)(row + 2), 0x0605E000);
            LOADED_X1 = *(s16 *)(row + 2);
        }
        if (*(s16 *)(row + 6) != LOADED_X5) {
            s1st_queue_load(*(s16 *)(row + 6), 0x00200000);
            LOADED_X5 = *(s16 *)(row + 6);
        }
        if (*(s16 *)(row + 14) != LOADED_CHR) {
            s1st_queue_load(*(s16 *)(row + 14), 0x00210000);
            LOADED_CHR = *(s16 *)(row + 14);
        }
        x002_flag_set_stub(0x107);
    } else if (mode == 11) {
        s1st_queue_load(*(s16 *)(row + 14), 0);
    } else if (mode == 12) {
        s1st_queue_load(*(s16 *)(row + 14), 0x00210000);
    } else if (mode == 93) {
        s1st_queue_load(*(s16 *)(row + 6), 0x00200000);
    } else if (mode == 99) {
        s1st_queue_load(0xE5, 0x002D0000);
    }
    return 0;
}

/* export 4: the scene's map and file 0xE5 prefetched */
ORIG(0x0602D02C) void x002_prefetch_map(void)
{
    s1st_map_load(*(s16 *)(SCENE_ROW + 10), 0);
    s1st_queue_load(0xE5, 0);
}

/* export 6: the chapter's file id (0x060303CC, 4 words, by game state +0xF4 & 3) */
ORIG(0x0602D068) u32 x002_chapter_file(void)
{
    return ((u32 *)0x060303CC)[GS[0xF4] & 3];
}

/* (the scene loop) the scene's area (row +0) noted at 0x060303DC; unless keep, first flags 0x200-0x2FF cleared and,
 * in a new area, flags 0x300-0x37F too, flag 0x12F set and game state +0x119 = 0xFF; then flag 0x144 cleared */
ORIG(0x0602D088) void x002_area(s32 unused, s32 keep)
{
    s32 area = *(s16 *)SCENE_ROW, f;
    if (!keep) {
        for (f = 0x200; f <= 0x2FF; f++) x002_flag_clear_stub(f);
        if (*(s32 *)0x060303DC != area) {
            for (f = 0x300; f <= 0x37F; f++) x002_flag_clear_stub(f);
            x002_flag_set_stub(0x12F);
            GS[0x119] = 0xFF;
        }
        x002_flag_clear_stub(0x144);
    }
    *(s32 *)0x060303DC = area;
}

/* export 3: the scene's music started */
ORIG(0x0602D120) s32 x002_scene_music(void)
{
    s1st_sound(*(s16 *)(SCENE_ROW + 8));
    return CALLF(FN1ST(0x0601293C), s32, (void))();
}

/* export 70: the files of where warp leads prefetched (export 1 mode 0), the scene and entry kept; 999 when the warp
 * leads nowhere, else export 1's 0 */
ORIG(0x0602D15C) s32 x002_prefetch_warp(s32 warp)
{
    s32 scene = *(s16 *)(GS + 16), entry = *(s16 *)(GS + 18), r = x002_warp(warp);
    if (r != 999) r = x002_scene_files(0);
    *(s16 *)(GS + 16) = scene;
    *(s16 *)(GS + 18) = entry;
    return r;
}

/* the opening's task (registered by export 71): 1ST 0x06005544(0x060303E0, *0x06023A18 + 0xA0000) */
ORIG(0x0602D1A8) s32 x002_opening_task(void)
{
    return CALLF(FN1ST(0x06005544), s32, (u32, u32))(0x060303E0, *(u32 *)0x06023A18 + 0xA0000);
}

#define s1st_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))   /* the frame callbacks (0x06024340, 20) cleared */
#define s1st_task_off    CALLF(FN1ST(0x060150CC), void, (void))
#define s1st_fade_black  CALLF(FN1ST(0x0601423C), void, (s32, s32))   /* (mask, frames) */
#define s1st_fade_in     CALLF(FN1ST(0x06014260), void, (s32, s32))
#define s1st_fade_white  CALLF(FN1ST(0x06014284), void, (s32, s32))
#define s1st_wait_frames CALLF(FN1ST(0x060111C0), void, (s32))
#define s1st_memcpy      CALLF(0x06020F08, void, (void *, const void *, u32))
#define s1st_task_add    CALLF(FN1ST(0x06010C64), void, (u32, s32))     /* (function, mode) */
#define s1st_dma         CALLF(FN1ST(0x0600DEDC), void, (u32, u32, u32, s32))
#define movie            CALLF(0x06037000, void, (s32, s32))     /* file 0x1CC's entry: a movie */

#if OPT_FILM_PICK
/* OPT_FILM_PICK (options.h; the builder's Films section, 20 Nov 2026): the opening films and the Sega logo films the
 * build placed (tools/disc/films.py: the first in S3's place 0xC8 / 0x1AD, the others at their own file ids), one of
 * each picked at random every time the title routine runs (1ST's random number, 0 .. n-1); none placed: none played.
 * (In the code, no table: the packed build takes no data outside the functions) */
#define film_pick(n, a, b, c) ({ s32 k_ = (n) > 1 ? CALLF(FN1ST(0x060137BC), s32, (s32))(n) : 0;                                  k_ == 0 ? (a) : k_ == 1 ? (b) : (c); })
#endif

/* export 71: the opening: the movie player (0x1CC) to 0x06037000; unless the debug byte 0x060214D0 is set, movies
 * 0x1AD (not on the first run: 0x06036654) and 0xC8 between fades; then file 0x191 (LOGO.SPR, the title's 320 x 224
 * picture) to VDP1 RAM 0x25C30000, the opening task (which draws it), sound 39, the scene file loaded; the 0x120 bytes at
 * 0x060FFCC0 kept across it. (S3's picture has a mauve column 0: FIX_TITLE_COLUMN mends the file at build time,
 * tools/disc/title_logo.py. The clear of 0x25E40000-0x25E5FFFF below also zeroes NBG1's line window table, 0x25E57C00:
 * with FIX_TITLE_COLUMN S3's title scene X1OPMOV gives it X003's "no window" span before it fills NBG1.) Returns 0 */
ORIG(0x0602D1D0) s32 x002_opening(void)
{
    u8 keep[0x120];
    u8 *row = SCENE_ROW;
    s1st_callbacks_reset();
    s1st_task_off();
    CALLF(FN1ST(0x060150F0), void, (void))();
    s1st_queue_load(0x1CC, 0x06037000);
    s1st_fade_black(115, 1);
    s1st_wait_frames(2);
    s1st_memcpy(keep, (void *)0x060FFCC0, 0x120);
    if (!*(u8 *)0x060214D0) {
        CALLF(FN1ST(0x0600DED0), void, (u32, s32))(0x25E59E00, 0);
        *(u32 *)0x060B0000 = 0;
        s1st_dma(0x060B0000, 0x25E00000, 0x80000, 17);
        CALLF(FN1ST(0x0600C90C), void, (void))();
        s1st_load_wait();
        s1st_fade_in(115, 1);
#if OPT_FILM_PICK
        if (*(s32 *)0x06036654 && FILM_LOGO_N) movie(film_pick(FILM_LOGO_N, FILM_LOGO_ID0, FILM_LOGO_ID1, FILM_LOGO_ID2), 0);
        if (FILM_OPEN_N) movie(film_pick(FILM_OPEN_N, FILM_OPEN_ID0, FILM_OPEN_ID1, FILM_OPEN_ID2), -1);
#else
        if (*(s32 *)0x06036654) movie(0x1AD, 0);
        movie(0xC8, -1);
#endif
        s1st_fade_white(115, 30);
    }
    *(s32 *)0x06036654 = 1;
    *(u8 *)0x060214D0 = 0;
    WIDE_BARS(1);           /* (W2, the PC) LOGO.SPR, the title's 320 x 224 picture: black side bars (off at x002_main's next scene) */
    s1st_load_file(0x191, 0x25C30000);
    s1st_task_add(0x0602D1A8, 0x100);
    s1st_sound(39);
    s1st_sound_pump();
    s1st_queue_load(*(s16 *)(row + 2), 0x0605E000);
    s1st_wait_frames(1);
    *(u32 *)0x060B0000 = 0;
    s1st_dma(0x060B0000, 0x25E40000, 0x20000, 17);
    CALLF(FN1ST(0x0600C90C), void, (void))();
    s1st_wait_frames(1);
    s1st_fade_in(115, 30);
    s1st_memcpy((void *)0x060FFCC0, keep, 0x120);
    s1st_load_wait();
    return 0;
}

/* ---- current stats, carried-over saves ------------------------------------------------------------------------- */

/* export 36: a unit's current stats (+0x85-+0x94: attack, defence, agility, +0x17-+0x1B, 8 resistances) from its
 * base stats (+0x14-+0x23), recomputed:
 *  - the weapon and accessory (+0x2C, +0x2E): row +6 attack, +7 defence, row flag 1 sets +0xA6 bit 0; then four
 *    {kind, value} at row +14: 1-16 add to those 16 stats; 17 a weapon spell (0x0602F734 + 5 x value: {spell, its
 *    level by weapon skill level 0-3}) to +0x2A / +0x2B, characters only, by the skill entry of the item's type;
 *    18 +0xAE = value (characters); 19 +0xAA (critical) + value; 21 +0xA6 bit 7 (OPT_EXTENDED_SPECIALS: 22, a weapon
 *    special past 255, row `value` of the specials block's table; the weapon special's high bits in +0x7F bits 0-1)
 *  - a character's weapon skill: attack + 0x0602D39C[4 x weapon row +8 + skill level] (export 53 makes the entry; with
 *    OPT_BLACKSMITH a tempered weapon's rank + 1)
 *  - statuses: +0xA7 adds +0xAC to +0x1A; +0x9C attack +15; +0xA8 attack + base attack; +0x9D > 0 (boost) / < 0
 *    (slow) defence and agility +/- base x +0x4F / +0x4E percent; +0x9B resistances +30
 *  - clamped: attack, defence, agility, +0x18 0-250; move 0-15; +0x19 0-3; +0x1A 0-10000 (stored as a byte); +0x1B
 *    0-200; resistances -100-100
 * then a skill entry made for the weapon's type when missing and a slot is free. Returns the index of that entry
 * when it was there, else 4 */
#if OPT_EXTENDED_SPECIALS
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))   /* the clamps' limits as compares, not a table in .rodata */
#endif
ORIG(0x0602AB00) s32 x002_recompute(s32 id)
{
    u8 *r = x002_record(id), *e, *m;
    const u8 *ws;
    s32 st[16], k, j, i, t, v, w, lv;
#if OPT_EXTENDED_SPECIALS
    u32 sw = 0;                     /* the weapon's special, the full id: stored after the items (kinds 18 and 22) */
#endif
    SPELL_UPUT(&r[0x2A], 0);
    r[0x2B] = 0;
#if OPT_SPELL_SLOTS
    SS_EXT_SET(id, SS_K_ACCESSORY, 0, 0);       /* the accessory spell (slot 5), rebuilt below (characters only: ss_ext) */
#endif
    for (i = 0; i < 8; i++) st[i] = r[0x14 + i];
    st[5] &= 15;
    for (i = 0; i < 8; i++) st[8 + i] = (s8)r[0x1C + i];
    r[0xA6] = 0;
    r[0xAE] = 0;
    r[0xAA] = 0;
    r[0xAB] = 0;
    for (k = 0; k < 2; k++) {
        w = WORN(r)[k];
        if (!w) continue;
        e = x002_item_row(w);
        if (e[3] & 1) r[0xA6] |= 1;
        st[0] += (s8)e[6];
        st[1] += (s8)e[7];
        for (j = 0; j < 4; j++) {
            t = e[14 + j * 2];
            v = (s8)e[15 + j * 2];
            if (t >= 1 && t <= 16) {
                st[t - 1] += v;
            } else if (t == 17) {
                if (id > 59) continue;
                ws = (const u8 *)0x0602F734 + v * 5;
#if OPT_SPELL_SLOTS
                /* the accessory's spell (slot 5; SS1 A, SS14): the weapon-spell row's spell at one of its four breakpoint levels
                 * (ws[1..4], the row's levels for weapon skill level 0-3; an accessory has no weapon skill) by the wearer's
                 * level (record +0x13) and tier: breakpoint 1 below level 10 unpromoted, 2 from level 10 unpromoted, 3 from
                 * level 10 promoted once (P1), 4 from level 20 P1 and always in the second promotion (SS_ACC_P2_BP). A 0 at
                 * the breakpoint: the highest non-zero below it. The weapon keeps the original's slot 3 */
                if (k == 1) {
                    lv = CLS_REC(r);
                    i = CLS_GT71(lv) ? SS_ACC_P2_BP : CLS_GT31(lv) ? (r[0x13] >= 20 ? 4 : r[0x13] >= 10 ? 3 : 2) : (r[0x13] >= 10 ? 2 : 1);
                    for (; i > 1 && !ws[i]; i--) ;
                    if (ws[i]) SS_EXT_SET(id, SS_K_ACCESSORY, SPELL_XGET(SPELL_PL_WSPELL, v, &ws[0]), ws[i]);
                    continue;
                }
#endif
                for (m = r + 0x62, i = 0; i < 4; i++, m += 4)
                    if (*m == e[2]) {
                        lv = ws[m[1] + 1];
                        if (lv) {
                            SPELL_UPUT(&r[0x2A], SPELL_XGET(SPELL_PL_WSPELL, v, &ws[0]));
                            r[0x2B] = lv;
                        }
                        break;
                    }
            } else if (t == 18) {
#if OPT_EXTENDED_SPECIALS
                if (id <= 59) sw = (u8)v;                       /* the byte (v is signed) */
#else
                if (id <= 59) r[0xAE] = v;
#endif
#if OPT_EXTENDED_SPECIALS
            } else if (t == SPEC_ITEM_KIND_WIDE) {              /* kind 22 (phase 3): row v of the block's weapon specials */
                if (id <= 59) sw = spec_weapon_row((u8)v);
#endif
            } else if (t == 19) {
                r[0xAA] += v;
            } else if (OPT_FIX_ITEM_COUNTER && t == 20) {
                r[0xAB] += v;           /* the counter bonus the original never applied (options.h) */
            } else if (t == 21) {
                r[0xA6] |= 0x80;
            }
        }
    }
#if OPT_EXTENDED_SPECIALS
    SPEC_SET_WEAPON(id, r, sw);     /* +0xAE, and a character's high bits of it (+0x7F bits 0-1; a monster's +0x7F kept) */
#endif
    if (id <= 59) {
        lv = x002_skill_entry(id)[1];
#if OPT_BLACKSMITH
        /* a tempered weapon (blacksmith.h: item word bit 12) one attack rank up; Temper takes ranks 1-3 only, so at most 4 */
        st[0] += ((s8 *)0x0602D39C)[(x002_item_row(WORN(r)[0])[8] + ((WORN(r)[0] >> 12) & 1)) * 4 + lv];
#else
        st[0] += ((s8 *)0x0602D39C)[x002_item_row(WORN(r)[0])[8] * 4 + lv];
#endif
    }
    if (r[0xA7]) st[6] += r[0xAC];
    if (r[0x9C]) st[0] += 15;
    if (r[0xA8]) st[0] += r[0x14];
    v = (s8)r[0x9D];
    if (v > 0) {
        st[1] += r[0x15] * r[0x4F] / 100;
        st[2] += r[0x16] * r[0x4F] / 100;
    }
    if (v < 0) {
        st[1] -= r[0x15] * r[0x4E] / 100;
        st[2] -= r[0x16] * r[0x4E] / 100;
    }
    if (r[0x9B])
        for (i = 8; i < 16; i++) st[i] += 30;
#if OPT_EXTENDED_SPECIALS
    /* the same eight clamps, as a loop: shorter, the room kind 22 takes (in the packed builds this slot's tail holds
     * x002_members, 356 bytes with FIX_SLOWDOWN, and no other part of X002 is big enough for it) */
    for (i = 0; i < 8; i++)
        st[i] = x002_clamp(st[i], i == 3 ? 15 : i == 5 ? 3 : i == 6 ? 10000 : i == 7 ? 200 : 250);
#else
    st[0] = x002_clamp(st[0], 250);
    st[1] = x002_clamp(st[1], 250);
    st[2] = x002_clamp(st[2], 250);
    st[3] = x002_clamp(st[3], 15);
    st[4] = x002_clamp(st[4], 250);
    st[5] = x002_clamp(st[5], 3);
    st[6] = x002_clamp(st[6], 10000);
    st[7] = x002_clamp(st[7], 200);
#endif
    for (i = 8; i < 16; i++) {
        if (st[i] < -100) st[i] = -100;
        if (st[i] > 100) st[i] = 100;
    }
    for (i = 0; i < 16; i++) r[0x85 + i] = st[i];
    t = x002_item_row_stub(WORN(r)[0])[2];
    for (m = r + 0x62, i = 0; i < 4; i++, m += 4)
        if (*m == t) return i;
    for (m = r + 0x62, i = 0; i < 4; i++, m += 4)
        if (!*m) {
            *m = t;
            break;
        }
    return 4;
}

/* export 32: an earlier scenario's save carried over (buf as exports 30 / 31 hold it; none: -1): the game state's
 * play time (+12), bytes +0xF4-+0xFC, +0xFE, +0x118-+0x11B, +0x11D, +0x11E, +0x102 and the 128 battle rounds, the
 * depot, deals and friendship; then by the save's version (buf +8 & 0xFFF0):
 *  - F310 (scenario 1): flag bytes 0-9 and 0x70-0xFF, characters 0-19 and character 20's name; flag 0x160 set
 *  - F320 (scenario 2): flag bytes 0-0x13 and 0x20-0x17F, characters 0-19 (with flag 0x160; else only character
 *    0's name) and 20-39; its character 31 becomes character 7 (31's friendships moved to 7), 31 kept; flag 0x161
 *  - F330: flag bytes as F320, all 60 characters, S3's battle-won flags (0x3D1-0x3F7) cleared; flag 0x162
 *  - another: -1
 * then characters 7, 31 and 32 are in force 3 (32's AI flag cleared), 42 leaves with flag 0x81B, and characters 0-39
 * are healed to full HP on side 0 (flag 0xE00 + id set for each that was down). Returns 0 or -1.
 * With banks.h BANK_PD_IMPORT (the PD Standalone; the user, 20 Nov 2026, difference 7), the Premium Disc's: F330 copies
 * flag bytes 0-0x1FF and characters 0-58, clears no battle-won flag, and nothing is put in force 3 or leaves */
ORIG(0x0602B3D4) s32 x002_carry_over(u8 *buf)
{
    u8 *g = buf + 12, *r;
    s32 ret = 0, i;
    u32 v;
    if (!buf) return -1;
    *(u32 *)(GS + 12) = *(u32 *)(buf + 24);
    GS[0xF4] = g[0xF4];
    GS[0xF5] = g[0xF5];                             /* (PWC2, WC3 B: the file's window colour, brightness and transparency carry over, as in the originals) */
    GS[0xF6] = g[0xF6];
    GS[0xF7] = g[0xF7];
    GS[0xF8] = g[0xF8];
    GS[0xF9] = g[0xF9];
    GS[0xFA] = g[0xFA];
    GS[0xFB] = g[0xFB];
    GS[0xFC] = g[0xFC];
    GS[0xFE] = g[0xFE];
    GS[0x118] = g[0x118];
    GS[0x119] = g[0x119];
    GS[0x11A] = g[0x11A];
    GS[0x11B] = g[0x11B];
    GS[0x11D] = g[0x11D];
    GS[0x11E] = g[0x11E];
    GS[0x102] = g[0x102];
    for (i = 0; i < 128; i++) GS[0x120 + i] = g[0x120 + i];
    x002_copy(DEPOT, buf + 0x3AC, 0x100, 0);
    x002_copy(DEALS, buf + 0x4AC, 0x100, 0);
    x002_copy((u8 *)0x060304E0, buf + 0x5AC, 0x6EA, 0);
    v = *(u32 *)(buf + 8) & 0xFFF0;
    if (v == 0xF310) {
        x002_copy(FLAGS, buf + 0x1AC, 10, 0);
        x002_copy(FLAGS + 0x70, buf + 0x21C, 0x90, 0);
        x002_copy((u8 *)CHAR_REC(0), buf + 0x23F8, 20 * 0xB0, 0);
        x002_copy((u8 *)CHAR_REC(20), buf + 0x31B8, 15, 0);
        WIDE_CHARS_IN(buf, 0, 20);              /* (the PC) the carried characters' hi bytes, from the file's container: 0-19 only */
#if OPT_SAVE_UNIFIED
        /* (US1 A, 3 Dec 2026, answers_85: "A) sounds more stable, go for it") S3 takes the S1 file's characters and every outcome
         * flag of 0x380-0x7FF, except the two flags Scenario 1 AND Scenario 2 both write (the scene C of both discs; no other
         * flag of the range has a writer in S2 but 0x3B2, S2's own won flag, clear in S1's file too): 0x406, set by S1's X1BAL_6 and S2's X12BAL_6 (the same scene, once, then
         * set), and 0x46F, S1's X1ASPI_H / X1STRI_H and S2's X1ANAJI. They keep S3's assumed Scenario 2 value, which is what
         * S2's own play leaves: set (0x46F: X033 export 6's list for a game with no import; 0x406: S2's scene sets it
         * whenever it runs, S3 reads it nowhere). The file's value of them is S1's alone, without the S2 play S3 assumes */
        if (!BANK_PD_IMPORT && (*(u32 *)GS & 0xF0) == 0x30) {
            x002_flag_set_stub(0x406);
            x002_flag_set_stub(0x46F);
        }
#endif
        x002_flag_set_stub(0x160);
    } else if (v == 0xF320) {
        x002_copy(FLAGS, buf + 0x1AC, 20, 0);
        x002_copy(FLAGS + 0x20, buf + 0x1CC, 0x160, 0);
        x002_copy((u8 *)MON_REC(0x80), (u8 *)CHAR_REC(31), 0xB0, 0);       /* (x002_copy(a, b, n, 0) copies b to a: 31 into the monster record) */
#ifdef PLATFORM_PC
        if (OPT(WIDE_SPELLS)) pc_spell_unit_copy((u8 *)CHAR_REC(31), (u8 *)MON_REC(0x80));    /* (pc_*_unit_copy(src, dst): the same direction) */
        if (OPT(WIDE_CLASSES)) pc_cls_unit_copy((u8 *)CHAR_REC(31), (u8 *)MON_REC(0x80));
#endif
        x002_copy((u8 *)CHAR_REC(0), buf + 0x23F8, x002_flag_stub(0x160) ? 20 * 0xB0 : 15, 0);
        x002_copy((u8 *)CHAR_REC(20), buf + 0x31B8, 20 * 0xB0, 0);
        WIDE_CHARS_IN(buf, x002_flag_stub(0x160) ? 0 : 20, x002_flag_stub(0x160) ? 40 : 20);   /* (the PC) 0-39 (20-39 without the flag), before the copies of 31 below */
        x002_copy((u8 *)CHAR_REC(7), (u8 *)CHAR_REC(31), 0xB0, 0);
#ifdef PLATFORM_PC
        if (OPT(WIDE_SPELLS)) pc_spell_unit_copy((u8 *)CHAR_REC(31), (u8 *)CHAR_REC(7));
        if (OPT(WIDE_CLASSES)) pc_cls_unit_copy((u8 *)CHAR_REC(31), (u8 *)CHAR_REC(7));
#endif
        x002_copy((u8 *)CHAR_REC(31), (u8 *)MON_REC(0x80), 0xB0, 0);
#ifdef PLATFORM_PC
        if (OPT(WIDE_SPELLS)) pc_spell_unit_copy((u8 *)MON_REC(0x80), (u8 *)CHAR_REC(31));
        if (OPT(WIDE_CLASSES)) pc_cls_unit_copy((u8 *)MON_REC(0x80), (u8 *)CHAR_REC(31));
#endif
        for (i = 0; i < 60; i++) x002_friend_set(7, i, x002_friend_points(31, i));
        for (i = 0; i < 60; i++) x002_friend_set(31, i, 0);
        x002_flag_set_stub(0x161);
    } else if (v == 0xF330) {
        if (BANK_PD_IMPORT) {                   /* (banks.h) the PD's: copied, no set-up (PD 0x0602B668) */
            x002_copy(FLAGS, buf + 0x1AC, 0x200, 0);
            x002_copy((u8 *)CHAR_REC(0), buf + 0x35D8, 59 * 0xB0, 0);
            WIDE_CHARS_IN(buf, 0, 59);          /* (the PC) */
        } else {
            x002_copy(FLAGS, buf + 0x1AC, 20, 0);
            x002_copy(FLAGS + 0x20, buf + 0x1CC, 0x160, 0);
            x002_copy((u8 *)CHAR_REC(0), buf + 0x35D8, 60 * 0xB0, 0);
            WIDE_CHARS_IN(buf, 0, 60);          /* (the PC) */
            for (i = 81; i <= 119; i++) x002_flag_clear_stub(0x380 + i);
        }
        x002_flag_set_stub(0x162);
    } else {
        ret = -1;
    }
    if (!BANK_PD_IMPORT) {
        x002_nibble_set(7 * 4, 3);
        x002_nibble_set(31 * 4, 3);
        x002_nibble_set(32 * 4, 3);
    }
    x002_record(32)[0x96] = 0;
    if (!BANK_PD_IMPORT && x002_flag_stub(0x81B)) x002_nibble_set(42 * 4, 0);
#if OPT_ROGAN_JOINS
    for (i = 0; i < 42; i++) {
        if (i == 40) {                          /* RG2 B: Rogan (41), when a carried game holds him in a force, gets the same treatment as 0-39 */
            if (BANK_PD_IMPORT || !x002_nibble(41 * 4)) break;
            i = 41;                             /* (in the loop, not a copy of its body: X002 has no room to spare) */
        }
#else
    for (i = 0; i < 40; i++) {
#endif
        r = x002_record(i);
        if (*(s16 *)(r + 0x82) <= 0) x002_flag_set_stub(0xE00 + i);
        *(s16 *)(r + 0x82) = *(s16 *)(r + 0x10);
        r[0x97] = 0;
    }
#if OPT_POISON_ELEMENT
    x002_poison_fill();                         /* (the carried characters' Poison resistance: x002_load's) */
#endif
    return ret;
}

/* ---- the main loop --------------------------------------------------------------------------------------------- */

#define X003(k)          (0x06036800 + 12 * (k))   /* X003's slots (resident) */
#define X032(k)          (0x06088000 + 12 * (k))   /* X032's slots (file 0x1DE, the save menus) */
#define SCENE_RUN        CALLF(0x06054500, s32, (s32))   /* X008 (rooms, the entry) / X007 (battles, 0): the scene
                                                            run to its end; the exit taken, 9999 ends the loop */
#define s1st_fade_wait   CALLF(FN1ST(0x06014090), void, (void))

/* (OPT_BATTLE_PREP: whether a battle's screen is read, and the overlay's load and call, are X007's since 13 Dec 2026:
 * x007_battle, after the battle's opening) */

#if OPT_CHANGING_WEATHER && defined(PLATFORM_PC)
/* option CHANGING_WEATHER, SELECT_WEATHER (weather.h wx_set), called from x002_main. The Saturn's copy is X039's x039_weather, called by
 * address (12 Dec 2026: X002 was 408 bytes over its room with it in the all-in-one) */
HELPER(0x0602AEE0)
ORIG(0x0602AEE0) void x002_weather(s32 at)
{
    wx_set(at);
}
#endif

/* Unbroken Music, Continues in towns: the song an arrival requests, x002_main's call below (town_song.h CFG_TOWN_SONG: X039's
 * x039_town_song on the Saturn since 4 Dec 2026, x2s, which was a HELPER of this file at 0x0602AF60 in the dead tail of
 * x002_recompute's slot until X002's code region had no room for it with the Synchronology) */

/* (the Start held after a soft reset, 10 Dec 2026) which files the reload lists. After a reset GS+0x102 is 0, so X032's list was asked
 * for n 0 (SF3DEF and SFORCE3 files) and a Synchronology game (SF3SYNC_nn) was never found. The all-in-one's Continue asks the list for
 * n 4 (x032.c SU_N, x032_list's third pass, SU_SYNC): the same guard here, so the newest save of any kind loads, and its file's campaign
 * block (su_camp, inside su_load, which export 25 runs as the Continue's x032_fm_do does) puts the game back in the Synchronology's
 * bank. Builds without the Synchronology ask GS+0x102 as before */
#if BANK_SYNC && OPT_SAVE_UNIFIED && OPT_SCENARIO_BANKS && BANK_ALL
#define X002_RELOAD_LIST    4
#else
#define X002_RELOAD_LIST    GS[0x102]
#endif

#ifdef PLATFORM_PC
/* (title_wait.h) the scene after the title: its song waits, the screen black, until the title's music has played and rung out as on the discs */
static void x002_title_out(void)
{
    u32 from = sf3_pc_title_out - 1;
    if (!sf3_pc_title_out) return;
    sf3_pc_title_out = 0;
    if (MEM32(0x060214CC) - from >= TITLE_OUT_SONG) return;     /* (long past: flag 0x11A kept the music) */
    while (MEM32(0x060214CC) - from < TITLE_OUT_STOP) s1st_wait_frames(1);
    s1st_sound(0);                          /* (slots 0 and 1 stopped, as the song's own request does) */
    s1st_sound_pump();
    while (MEM32(0x060214CC) - from < TITLE_OUT_SONG) s1st_wait_frames(1);
}
#else
#define x002_title_out()    ((void)0)
#endif

/* export 0: the game's main loop (X001 calls it at boot; new != 0 starts at scene 0 entry 1).
 *  - set-up: the scene file caches forgotten, the play-time task off (0x060214C8), 99 at the system bytes +12
 *    (export 8's data), X032 (0x1DE) to 0x06088000 and file 0x1E1 to 0x060C0100 queued, the chapter's file loaded to
 *    0x002E0000, X003 slots 1 and 0, X032 slot 11. With the debug byte 0x060214D0 and pad bit 0x800 (0x060214AC)
 *    a debug continue: X032 slots 27, 17 and 25, then the play-time task (0x06011684), the sound output (+0xFD:
 *    0xF4 stereo, 0xF5 mono) and the play time from the game state. The scene's files prefetched; without the debug
 *    byte, X032 slot 14 between fades; X032 slot 17(9)
 *  - each scene: a fade (to white with flag 0x100, which it clears), sound 0xFB unless flag 0x101 (cleared), sound
 *    0xFE. Flag 0x119 (cleared; a lost battle): the force at 1 HP without poison, then healed (export 65), sound
 *    12, file 0x19D (X003 slot 14) and its slot 12, the save menu (X032 slot 9) when that returns 0, sound 0xF0,
 *    flags 0x10F, 0x113 cleared. Then the scene's files (export 1 modes 0 and 3), multi-front mode (row +12 to
 *    +0x103), area flags (flag 0x109 keeps them), the front row (export 5), its music unless flag 0x11A (cleared),
 *    battle id and map to +0x18 / +0x1A; the room modules (X008 0x1CB, 0x1CF, X017 0x1D3, 0x1D6, X022 0x1D7) or the
 *    battle modules (X007 0x1CA, 0x1CD, X012 0x1CE, X013 0x1CF, X014 0x1D0, X015 0x1D1) loaded when the other set
 *    (or none) is in, flag 0x103 set in battle; the scene run (a room gets the entry); 9999 ends the loop, any other
 *    exit warps (export 2)
 * Returns what file 0x19D's slot 12 returned last (0 when it never ran) */
ORIG(0x0602C7E4) s32 x002_main(s32 new)
{
    s16 ids[62];
    s32 ret = 0, set = -1, n, i, exit, entry;
    u8 *row, *p;
    *(s32 *)0x06036654 = 0;
    if (new) {
        *(s16 *)(GS + 16) = BANK_TITLE_SCENE;           /* (banks.h: 0, the PD Standalone's 27) */
        *(s16 *)(GS + 18) = 1;
    }
    if (OPT_SCENARIO_BANKS) {                     /* the scenario layer in, its state reset (bank 0) */
        s1st_load_file(BANK_LAYER_FILE, BANK_LAYER_ADDR);
        if (BANK_LAYER_READY) bank_reset();
    }
    if (OPT_EXTENDED_SPECIALS) SPEC_BLOCK_LOAD();   /* the specials block, resident from here (registry_specials.h) */
    if (OPT(CART_CODE)) CART_CODE_LOAD();           /* the cartridge code block, resident from here (cart_map.h) */
#if CHX_ON
    CHX_INIT_CALL();                                /* the Extended characters' header on the cartridge (char_ext.h) */
#endif
    if (OPT(EXTENDED_SPELLS)) SPELL_ROWS_INSTALL_CALL(); /* the Extended Spells' rows, from the block's tail (registry_spells.h) */
#if ITEM_BLOCK_ON
    ITEM_BLOCK_LOAD_CALL();             /* (xit2) the item block read into the cartridge's free tail and checked (item_block.h) */
#endif
    *(u32 *)0x060214C8 = 0;
    PREFETCHED = -1;
    LOADED_X1 = -1;
    LOADED_CHR = -1;
    LOADED_X5 = -1;
    (*(u8 **)0x0602A060)[12] = 99;
    s1st_queue_load(0x1DE, 0x06088000);
    s1st_queue_load(0x1E1, 0x060C0100);
    s1st_load_file(x002_chapter_file(), 0x002E0000);
    s1st_fade_black(115, 1);
    s1st_callbacks_reset();
    s1st_wait_frames(1);
    CALLF(X003(1), void, (void))();
    CALLF(X003(0), void, (s32))(0);
    s1st_wait_frames(1);
    CALLF(X032(11), void, (void))();
    /* (OPT_SAVE_UNIFIED, stage i) SF3GLOBAL read into its resident copy and the game state (X032 export 2,
     * save_global.h); the PD Standalone's own X032 has no such export yet */
    if (OPT_SAVE_UNIFIED && !BANK_PD_IMPORT) SG_CALL(SG_READ);
    /* (the Start held after a soft reset: S2's 0x0602C20A-0x0602C234, S3's 0x0602C882-0x0602C8CE and the PD's 0x0602C83A-0x0602C88C
     * have this branch, S1's X002 (0x0602A71C, from 0x0602A7C0) has none: its reset goes on to the title.) Export 25 is given the
     * file entry p as its name (r5, as the original passes it: 0x0602C8C0 mov.l @r0,r5, kept to the jsr at 0x0602C8CE); it was
     * called with one argument, and x032_load_game read whatever r5 held as the name. SOFT_RESET_RELOAD off: S1 (the S1 Standalone's
     * bank, or a newest file whose version word 0xF31x is S1's, the Definitive's) takes no reload, as the original S1 */
    if ((*(u16 *)0x060214AC & 0x800) && *(u8 *)0x060214D0 && (OPT(SOFT_RESET_RELOAD) || BANK_ACTIVE != BANK_S1)) {
        s1st_fade_in(115, 1);
        CALLF(X032(27), void, (u32))((*(u32 *)GS & 0xF0) >> 4);
        s1st_fade_black(115, 1);
        p = *CALLF(X032(17), u8 **, (u32))(X002_RELOAD_LIST);
        if (*p && (OPT(SOFT_RESET_RELOAD) || (*(u16 *)(p + 74) & 0xFFF0) != 0xF310)
            && !CALLF(X032(25), s32, (s32, u8 *))((s8)p[27], p)) {
            *(u32 *)0x060214C8 = FN1ST(0x06011684);
            CALLF(X003(41), void, (u32))(0x002E0000);
            s1st_sound(GS[0xFD] ? 0xF4 : 0xF5);
            *(u32 *)0x060214CC = *(u32 *)(GS + 4);
        }
    }
    x002_scene_files(0);
    if (!*(u8 *)0x060214D0) {
        s1st_fade_in(115, 1);
        CALLF(X032(14), void, (u32))((*(u32 *)GS & 0xF0) >> 4);
        s1st_fade_black(115, 1);
    }
    CALLF(X032(17), void, (s32))(9);
    s1st_callbacks_reset();
    s1st_wait_frames(1);
    CALLF(FN1ST(0x06011718), void, (void))();
    if (OPT(HQ_SELL)) row = 0;                          /* (Sell from HQ storage: no scene has run yet, HQS_LEAVE below) */
    for (;;) {
        if (x002_flag_stub(0x100)) s1st_fade_white(115, 30);
        else s1st_fade_black(115, 30);
        x002_flag_clear_stub(0x100);
        if (x002_flag_stub(0x101)) {
            x002_flag_clear_stub(0x101);
        } else {
            s1st_sound(0xFB);
            s1st_sound_pump();
        }
        s1st_wait_frames(1);
        s1st_sound(0xFE);
        s1st_sound_pump();
        if (OPT(HQ_SELL)) HQS_LEAVE(row);               /* (Sell from HQ storage: the pending sales paid, the leave window; row:
                                                         * the scene that ran, as the HQ's inner door leads to it: HQI1 A) */
        if (x002_flag_stub(0x119)) {
            x002_flag_clear_stub(0x119);
            s1st_load_flush();
            n = x002_members_stub(0, ids);
            for (i = 0; i < n; i++) {
                p = x002_record(ids[i]);
                *(s16 *)(p + 0x82) = 1;
                p[0xA3] = 0;
            }
            x002_force_restore(-1);
            s1st_sound(12);
            s1st_sound_pump();
            s1st_fade_wait();
            s1st_callbacks_reset();
            CALLF(FN1ST(0x06009D0C), void, (s32, s32))(5, 0);
            CALLF(X003(0), void, (s32))(0);
            s1st_wait_frames(1);
            s1st_fade_in(115, 1);
            s1st_queue_load(0x1DE, 0x06088000);
            CALLF(X003(14), void, (s32, s32, s32, s32))(0x19D, 0xA0, 0x90, 1);
            s1st_load_wait();
            ret = CALLF(0x06068090, s32, (void))();
            CALLF(X003(39), void, (void))();
            if (!ret) CALLF(X032(9), void, (void))();
            x002_flag_set_stub(0x107);
            set = -1;
            s1st_sound(0xF0);
            s1st_fade_black(115, 30);
            x002_flag_clear_stub(0x10F);
            x002_flag_clear_stub(0x113);
            s1st_fade_wait();
        }
        /* the cut's moves and portals; after a switch the module set is loaded again (the bank's builds) */
        u32 was = BANK_ACTIVE;                      /* (the switch emblem: the bank before the move) */
#if SYNC_CH_ON
        u32 chd = SYNC_CH_DONE();                   /* (the chapters: their ends' switches done before the move) */
#endif
        if (OPT_SCENARIO_BANKS && BANK_LAYER_READY && bank_scene_request() > 1) set = -1;
        row = SCENE_ROW;
        entry = *(s16 *)(GS + 18);
        x002_scene_files(0);
        s1st_fade_wait();
        WIDE_BARS(0);                               /* (W2, the PC) the screen is black: no side bars from the scene that ran */
        s1st_task_off();
        s1st_callbacks_reset();
        /* (OPT_SYNC_EMBLEM, sync_emblem.h) a move into another bank in the Synchronology's mode: the emblem of the force
         * switched to, its overlay over the field's overlay slot (both module sets are read again below: set -1). Not at
         * the cut's start (switch 0 not done yet: Medion on the pier) nor at the meeting's switch (S1's X1SARA3 marked
         * SYNC_CUT_S1_MEETING; S2's bank_cut_in clears it after this): the owner, 14 Dec 2026, P16 (reverses EM5 A) */
#if SYNC_CH_ON
        /* (16 Dec 2026, sycl; sync_chapters.h) the Synchronology's screens, in the emblem's overlay: the chapter end the
         * switch just made (its done bit turned on by bank_scene_request: the summaries, the card with "End" and its jingle,
         * both forces healed, the save offer), the emblem (as below), then chapter 1's card at the cut's start (the portal
         * into S2's new game) or a waiting card (after its chapter's end, or as a game saved there loads) */
        if (EMBLEM_FILE && bank_sync_on()) {        /* (bank_cut_next(0) below: switch 0 not done, the mode tested here) */
            u32 b = BANK_ACTIVE, a = b == was ? 0 : !BANK_DONE_BIT(0) ? EMB_SYNC_FIRST
                                     : OPT(SYNC_EMBLEM) && !bank_cut_due(SYNC_CUT_S1_MEETING) ? EMB_SYNC_EMBLEM : 0;
            chd = SYNC_CH_DONE() & ~chd;
            if (a || chd || SYNC_CH_PEND) {
                CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))(EMBLEM_FILE, EMBLEM_BASE, 0, EMBLEM_CODE_BYTES);
                EMBLEM_ENTRY(a | b, chd, &SYNC_CH_PEND);
            }
        }
#else
        if (OPT(SYNC_EMBLEM) && EMBLEM_FILE && BANK_ACTIVE != was && bank_sync_on()
            && !bank_cut_next(0) && !bank_cut_due(SYNC_CUT_S1_MEETING)) {
            CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))(EMBLEM_FILE, EMBLEM_BASE, 0, EMBLEM_CODE_BYTES);
            EMBLEM_ENTRY(BANK_ACTIVE, 0, 0);
        }
#endif
        GS[0x103] = *(s16 *)(row + 12);
        x002_area(*(s16 *)(GS + 16), x002_flag_stub(0x109));
        x002_front_row();
        x002_scene_files(3);
        if (x002_flag_stub(0x11A)) {
            x002_flag_clear_stub(0x11A);
        } else {
            s1st_load_wait();
            x002_title_out();
            s32 song = CFG_HAS_TOWNS ? CFG_TOWN_SONG(row) : *(s16 *)(row + 8);    /* (Unbroken Music: continues in towns) */
            if (!CFG_HAS_TOWNS || song >= 0) s1st_sound(song);
            s1st_sound_pump();
        }
        *(s16 *)(GS + 24) = *(s16 *)(row + 4);
        *(s16 *)(GS + 26) = *(s16 *)(row + 10);
        if (!*(s16 *)(row + 4)) {
#if OPT_BATTLE_PREP
            /* (14 Dec 2026, battle_prep.h BPREP_LIVE) no battle's fight runs in a field scene (a soft reset or a load may have
             * left X007's mark): a member joining here is marked whatever +0x98 a past battle left */
            if (OPT(BATTLE_PREP) && BPREP_FILE) *(u16 *)BPREP_PICKS = 0;
#endif
            if (set) {
                set = 0;
                s1st_queue_load(0x1CB, 0x06054500);
                s1st_queue_load(0x1CF, 0x06080000);
                s1st_queue_load(0x1D3, 0x06088000);
                s1st_queue_load(0x1D6, 0x06068000);
                s1st_queue_load(0x1D7, 0x06070000);
            }
            x002_scene_files(1);
            s1st_load_wait();
            CALLF(FN1ST(0x060150F0), void, (void))();
            x002_flag_clear_stub(0x103);
            exit = SCENE_RUN(entry);
        } else {
            /* (OPT_BATTLE_PREP, battle_prep.h) the battle preparation screen is armed here and shown by X007 after the battle's
             * own opening, right before the deployment (13 Dec 2026, the owner: "right before the battle transition itself,
             * after every scene before it is done"; x007_battle). Armed after a field scene (the battle set not in), or after a
             * battle a battle's end led into unless BATTLE_PREP_PARTS is 1 (BP7: "the second parts have none"); X007 asks
             * the rest (a fresh battle, no held battle's continuation, Start not held, the force over the slots). Written at
             * every battle's load, so BP22's pick list is cleared too: only this battle's screen may leave one for X012 */
            if (OPT(BATTLE_PREP) && BPREP_FILE)
                *(u16 *)BPREP_PICKS = set != 1 || OPT(BATTLE_PREP_PARTS) != 1 ? BPREP_ARMED : 0;
            if (set != 1) {
                set = 1;
                s1st_queue_load(0x1CA, 0x06054500);
                s1st_queue_load(0x1CD, 0x06068000);
                s1st_queue_load(0x1CE, 0x06070000);
                s1st_queue_load(0x1CF, 0x06080000);
                s1st_queue_load(0x1D0, 0x06088000);
                s1st_queue_load(0x1D1, 0x0609D800);
            }
            s1st_load_wait();
            CALLF(FN1ST(0x060150F0), void, (void))();
            x002_flag_set_stub(0x103);
            if (OPT_CHANGING_WEATHER) x002_weather(1);      /* (the battle set is in: this map has a sky or not) */
            exit = SCENE_RUN(0);
        }
        if (exit == 9999) return ret;
        x002_warp(exit);
        /* option CHANGING_WEATHER: the battle that ended is followed by a scene with no battle row: the weather rolls */
        if (OPT_CHANGING_WEATHER) x002_weather((s32)row);       /* (wx_set asks: room) */
        *(s32 *)0x06036654 = 1;
    }
}
