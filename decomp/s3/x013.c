/* X013 (S3 V1.001, base 0x06080000, 32,364 bytes + variables to 0x06087F54): battle results. Hit, critical and
 * counter rolls, damage and spell effects, statuses, EXP and friendship; the outcome of an action is written as a
 * command script that X014 (combat scenes) replays (docs/MODULES.md, ENGINE_NOTES "Statuses", "Spell damage").
 * Callers outside use the 12 export stubs (X007 the turn, X002/X014/X017/X046 the rest) and a few direct addresses
 * (X046 0x0608009C, X048 0x06080090), which stay valid because every function keeps its address.
 * Functions not in this file are still the original machine code (tools/decomp/hybrid.py). */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: a bank's battle block (BANK_BATTLE) */
#include "guest_control.h"  /* GUEST_CONTROL_ANY, x007_guest_control: the guests a Control Tweak gives the player (x013_ko) */
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC, the tier tests (the PC's 16-bit classes) */
#include "snow_textures.h"  /* OPT_SNOW_FREEZE: the textures that show snow, by battle map */
#include "snow_ground.h"    /* SNOW_ON_GROUND: a snow twin's own list of cells that show snow (x013_snow_tex; SN2 A) */
#include "weather.h"        /* OPT_CHANGING_WEATHER: the weather in force (WX_NOW), its resistances */
#include "wide_spells.h"    /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC */
#include "spell_pack.h"     /* OPT_SPELL_PACK: spell_pack_fx_level, the level a new level's animation shows (x013_fx_code) */
#include "cart_test.h"      /* OPT_CART_CODE_TEST: the cartridge code block's test function (x013_turn_end) */
#if OPT_BESTIARY_TRACKERS
#include "bestiary_trackers.h" /* the cartridge block's bt_hit (x013_snap_hp_add) */
#endif
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 4): SPX_*, a spell's behaviour id, look, split flag and after-hit status */

/* OPT_PD_FRIENDSHIP_RATES (options.h): the friendship rate table, the higher of S3's and the Premium Disc's for each pair; the 1,770
 * bytes come from friendship_gen.h (tools/builder/friend_rates.py, from the player's discs: game data, not in the repository).
 * Data over X013's own table at 0x0608736C, no function's text; no file, no change */
#if OPT_PD_FRIENDSHIP_RATES && defined(__has_include)
#if __has_include("friendship_gen.h")
DATA_AT(0x0608736C) const u8 x013_friend_rates[1770] = {
#include "friendship_gen.h"
};
#endif
#endif

/* OPT_PD_SPECIALS (options.h): the Premium Disc's data for specials 0xFE (Cursed Siren) and 0xFF (Dazzle Curse): rows 254 and 255 of the
 * special table 0x06086D18 (trigger byte 1: attack; power bytes 0), 0xFE at the end of the antimagic list 0x060871AC (its zero pad after the 5th
 * id 0x8B) and 0xFF at the end of the slow list 0x06087160 (after the 8th id 0xF3; both lists are zero-ended and 4-byte padded, so the byte
 * after each was a pad zero and the terminator is the next one). Data over X013's own tables, no function's text */
#if OPT_PD_SPECIALS
DATA_AT(0x06087110) const u8 x013_pds_rows[8] = { 1, 0, 0, 0, 1, 0, 0, 0 };    /* 0x06086D18 + 254 x 4 */
DATA_AT(0x06087168) const u8 x013_pds_slow[1] = { 0xFF };                       /* the slow list 0x06087160 + 8 */
DATA_AT(0x060871B1) const u8 x013_pds_antimagic[1] = { 0xFE };                  /* the antimagic list 0x060871AC + 5 */
#endif

/* OPT_FIX_PENGUIN_ILLUSION (options.h): Penguin Flash (special 0xC1) on the Illusion list 0x0608719C, kept ascending: the list's 14 ids
 * (06 14 17 23 5D 62 80 8F B4 BD C3 D2 EC F2) with 0xC1 before 0xC3, and the terminating zero in the byte that was the list's second pad */
#if OPT_FIX_PENGUIN_ILLUSION
DATA_AT(0x0608719C) const u8 x013_illusion_list[16] = { 0x06, 0x14, 0x17, 0x23, 0x5D, 0x62, 0x80, 0x8F, 0xB4, 0xBD, 0xC1, 0xC3, 0xD2, 0xEC, 0xF2, 0x00 };
#endif

#if OPT_RESTORED_FRIENDSHIPS
/* OPT_RESTORED_FRIENDSHIPS (options.h): the values of the friendship types 15-24 (rf_levels, restored_friends.h from data/restored_friendships/types.csv,
 * or the build's own restored_friends_gen.h) and, when a character has a restored column, X013's support types 0x06087278 (2 bytes a character)
 * with the restored types in their slots (restored_types_gen.h: from the player's disc at build time, tools/builder/restored_friends.py) */
#if defined(__has_include) && __has_include("restored_friends_gen.h")
#include "restored_friends_gen.h"
#else
#include "restored_friends.h"
#endif
#include "rf_guard_mark.h"
#if defined(__has_include) && __has_include("restored_types_gen.h")
DATA_AT(0x06087278) const u8 x013_support_types_table[120] = {
#include "restored_types_gen.h"
};
#endif
#endif

#if OPT_ROGAN_JOINS && !(OPT_RESTORED_FRIENDSHIPS && defined(__has_include) && __has_include("restored_types_gen.h"))
/* OPT_ROGAN_JOINS (options.h): Rogan (character 41) gives the friendship type Attack, 1 (the user, 9 Dec 2026: "Friendship type should
 * be Attack"): the first of his two support bytes, 0x06087278 + 2 x 41 (S3's row has 0). One byte of data, no function's text. When the
 * restored-types table above is in the build it holds all 60 rows and its generator carries the value (restored_friends.py merged_types
 * with the build's switches, review rev3 P11); that table is written only when a character has a restored column */
DATA_AT(0x060872CA) const u8 x013_rogan_support[1] = { 1 };
#endif

/* entry points the disassembler doesn't find (reached through registers, no prologue; from the traces' call edges
 * and the code no found function covers), not decompiled yet: slots end there (sf3.h ENTRY). Data among the code:
 * 0x06080090 (12 bytes X048 reads), 0x060813CC (0x060813DC's debug text). */

/* X002 */
#define x002_flag          CALLF(0x0602A090, s32, (s32))        /* export 12: event flag n set */
#define x002_flag_set_bank CALLF(0x0602A09C, void, (s32))       /* export 13: event flag n set (OPT_SCENARIO_BANKS) */
#define x002_members       CALLF(0x0602A0F0, s32, (s32, s16 *))  /* export 20: the force's ids by mode, -1 ended */
#define x002_hp_add_export CALLF(0x0602A294, s32, (s32, s32))   /* export 55: a unit's HP + n, kept within 0..max (OPT_FIX_POISON_FLOOR) */
#define x002_friend_points CALLF(0x0602A150, s32, (s32, s32))   /* export 28: friendship points of a pair */
#define x002_friend_add    CALLF(0x0602A15C, void, (s32, s32, s32)) /* export 29: points of a pair changed by n */
#define x002_spell         CALLF(0x0602A1D4, u8 *, (s32))       /* export 39: a spell's 20-byte row */
#define x002_item          CALLF(0x0602A1EC, u8 *, (s32))       /* export 41: an item's 24-byte row (id & 0x1FF) */
#define x002_recompute     CALLF(0x0602A1B0, void, (s32))       /* export 36: a unit's current stats recomputed */
#define x002_max_mp_up     CALLF(0x0602A2B8, void, (s32, s32))  /* export 58: max MP + n (0..250) */
#define x002_attack_up     CALLF(0x0602A2C4, void, (s32, s32))  /* export 59: base attack + n (at most 250) */
#define x002_defence_up    CALLF(0x0602A2D0, void, (s32, s32))  /* export 60: base defence + n */
#define x002_agility_up    CALLF(0x0602A2DC, void, (s32, s32))  /* export 61: base agility + n */
#define x002_move_up       CALLF(0x0602A2E8, void, (s32, s32))  /* export 62: base move + n (at most 9) */
#define x002_luck_up       CALLF(0x0602A2F4, void, (s32, s32))  /* export 63: base luck + n (at most 9) */
#define x002_skill_add     CALLF(0x0602A288, s32, (s32, s32))   /* export 54: weapon-skill points + n (at most 9999) */
#define x002_weapon_skill  CALLF(0x0602A27C, u8 *, (s32))       /* export 53: the unit's skill entry (record +0x62, 4
                                                                   bytes each) for its weapon's type, added if missing */
#define x002_item_remove   CALLF(0x0602A228, void, (s32, s32))  /* export 46: a unit's item n taken out (the rest move up) */
#define x002_item_crack    CALLF(0x0602A234, void, (s32, s32))  /* export 47: a unit's carried item n marked broken
                                                                   (0x4000) */
#define x002_weapon_slot   CALLF(0x0602A300, s32, (s32))        /* export 64: which of the unit's weapon types (record
                                                                   +0x5A..+0x5D) its weapon's is, 0-3; 0 for none */

/* the battle file (X007's scene file at 0x0605DC00 on) */
#define battle_land_effect CALLF(0x0605E1C8, s32, (s32, s32))  /* export slot 38: a unit's land effect % on a terrain
                                                                   (battle 1: 0, 15 or 30 by movement type) */

/* X012 (battle set-up and library) */
#define x012_terrain       CALLF(0x06070084, s32, (u32, s32, s32)) /* export 11: (map 0x060B6000, x, z) -> terrain */
#define x012_is_boss       CALLF(0x060702AC, s32, (s32))        /* export 57: a boss (s16) */
#define x012_reach         CALLF(0x060700FC, s32, (s32, s32))   /* export 21: -1 when a can't reach b (the counter) */

/* X003 (text and windows) */
#define x003_text_params_reset CALLF(0x06036908, void, (void))  /* export 22: message parameters cleared */
#define x003_text_param    CALLF(0x06036914, void, (u32, s32))     /* export 23: a message parameter (value, kind) */
#define x003_say           CALLF(0x060368A8, void, (s32, s32, s32, s32)) /* export 14: a message (id, x, y, flags) */

/* 1ST */
#define s1st_random      CALLF(FN1ST(0x060137BC), s32, (s32))            /* 0 .. n-1 (0 for n <= 0) */
#define s1st_div         CALLF(0x06020E14, s32, (s32, s32))       /* signed a / b */
#define s1st_sound       CALLF(FN1ST(0x060128E8), void, (s32))           /* queues a sound command */
#define s1st_debug_print CALLF(FN1ST(0x060142E8), void, (u32, s32, s32)) /* (text, x, y); only in debug mode */
#define s1st_debug_value CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))  /* (value, x, y); only in debug mode */
#define s1st_debug_number CALLF(FN1ST(0x06014354), void, (s32, s32, s32)) /* (signed value, x, y) in decimal; debug mode */
#define s1st_wait_frames CALLF(FN1ST(0x060111C0), void, (s32))
/* the action's own frame waits (x013_action's two, x013_cast's one): in the dark before X014's first command; left out with COMBAT_FAST_LOAD
 * (options.h): nothing runs in them but 1ST's frame jobs */
#if OPT_COMBAT_FAST_LOAD
#define ACT_WAIT(n) ((void)0)
#else
#define ACT_WAIT(n) s1st_wait_frames(n)
#endif
#define DEBUG_MODE       DEBUG_ONLY(MEM8(0x06023A1E))
/* (x13r, 4 Dec 2026) Room for the retail debug code (OPT_DEBUG_ROOM, on only with the Tweak Retail debug mode, STRIP_DEBUG off): the
 * debug tests put back about 660 bytes (relinked), and with Enemy Levelling and Changing Weather beside them the relinked X013 no longer
 * laid out (12-24 bytes of slack, too little for the layout). Two functions nothing reaches are emptied (an rts each): x013_partners
 * (0x06085E68) and x013_heal_points (0x060823C4). Evidence: all 146 of X013's functions are in C and none calls them; no C of any module
 * names either address; the relink's reference scan (relink_modules.py scan: every word of every module, 1ST and the scene files) finds
 * no word naming either. Off: the original's code, token for token */
#define X013_DEAD_EMPTY  (OPT_DEBUG_ROOM && !OPT_STRIP_DEBUG)

/* X013's own functions defined further down */
s32 x013_power_attack(s32 spell, s32 level, s32 caster, s32 target);
s32 x013_power_heal(s32 spell, s32 level, s32 caster);
s32 x013_in_reach(s32 a, s32 b, s32 n);
void x013_pick_special(s32 mode);
void x013_hit_roll(s32 x);
void x013_damage_exp(void);
s32 x013_special_side(s32 unused, s32 sp, s32 side);
void x013_confuse(s32 x);
s32 x013_cure_more(u8 *r);
void x013_special_thaw(s32 sid);     /* a helper under OPT_FIRE_THAW (below); a call with the option off is never compiled */
void x013_snow_freeze(s32 sid);      /* a helper under OPT_SNOW_FREEZE or OPT_CHANGING_WEATHER (SNOW_CODE, below), likewise */
s32 x013_look_cats(const u8 *r);     /* helpers under OPT_WIDE_MONSTER_IDS (below), likewise */
s32 x013_cat_listed(const u8 *r, const u8 *l);
void x013_spell5_fx(void);
void x013_spell19_fx(void);
void x013_spell58_fx(void);
s32 x013_ko(s32 unit);
s32 x013_damage(s32 x);
s32 x013_support_bonus(s32 unit, s32 type);

/* X013's own functions not decompiled yet */

/* unit record fields (ENGINE_NOTES "Unit records") */
#define U_MAXHP(r)   (*(s16 *)((r) + 0x10))
#define U_MAXMP(r)   ((r)[0x12])
#define U_ELEMENT(r) ((r)[0x50])        /* row of the element table 0x06086A40 */
#define U_WEAPON(r)  (*(s16 *)((r) + 0x2C))  /* equipped weapon (item id) */
#define U_4C(r)      (*(s16 *)((r) + 0x4C))  /* 14: (?) halves the damage (0x060824E0), no counter (0x06082DDC) */
#define U_HP(r)      (*(s16 *)((r) + 0x82))
#define U_MOVETYPE(r) ((r)[0x51])       /* movement type (5, 6 fly) */
#define U_CLASS(r)   CLS_REC(r)         /* class (monsters: monster id; OPT_WIDE_CLASSES: the PC's 16 bits for a character) */
#define U_MAPX(r)    ((r)[0x7C])        /* map position */
#define U_HEIGHT(r)  ((r)[0x7D])
#define U_MAPZ(r)    ((r)[0x7E])
#define U_GROUP(r)   ((r)[0x98])        /* battle group (placement table) */
#define U_DEFENSE(r) ((r)[0x86])        /* current defence */
#define U_RESIST(r, e) ((s8)(r)[0x8D + (e)])  /* resistance to element e, percent (signed) */
#define U_LUCK(r)    ((r)[0x89])        /* current luck */
#define U_MP(r)      ((r)[0x84])
#define U_HPREGEN(r) ((r)[0x8B])
#define U_MPREGEN(r) ((r)[0x8C])
#define U_SIDE(r)    ((r)[0x97])
#define U_BARRIER(r) ((r)[0x9A])        /* low nibble: 2 half damage, 3 can't die, 6 damage 1, 7 none */

/* the command script X014 replays: a write pointer to 16-bit words (interpreter X014 0x0609143E) */
#define SCRIPT_PTR MEM32(0x06087E74)
#define PUT(v) do { s16 *p_ = (s16 *)SCRIPT_PTR; SCRIPT_PTR = (u32)(p_ + 1); *p_ = (v); } while (0)

/* X013's variables (after the file, 0x06087E6C on): plain, not volatile, accesses (nothing else changes them while
 * a function runs; GCC keeps volatile loads out of delay slots, which costs a slot 2 bytes a call) */
#define VAR8(a)   (*(u8 *)(a))
#define VAR16S(a) (*(s16 *)(a))
#define VAR32(a)  (*(u32 *)(a))
#define VAR32S(a) (*(s32 *)(a))

/* the action being resolved (as SF3X's cart code names them: cart/specials.c, spells.c) */
#define ACT_AMOUNT   VAR32S(0x06087E78)   /* the hit's damage (or healing) */
#define ACT_EXP      VAR16S(0x06087E80)   /* EXP the attacker gets (ENGINE_NOTES, EXP_PROMOTION.md) */
#define ACT_ATTACKER VAR32(0x06087E84)    /* the acting unit */
#define ACT_SPELL    VAR16S(0x06087E8A)   /* the spell being resolved */
/* OPT_EXTENDED_SPELLS (phase 4, docs/EXTENDED_SPELLS.md 2.2): the id the spell's id-keyed rules follow (itself below 74; a new spell's "behaves as"). A
 * function with several tests reads it once (BEH_DECL, X003's helper) and tests BEH; with the switch off BEH is ACT_SPELL's own read and
 * the declaration is empty, so the code is the original's. The spell's own id still picks its record (x002_spell(ACT_SPELL)) */
#define BEH_DECL     s32 bs_ __attribute__((unused)) = OPT(EXTENDED_SPELLS) ? SPX_BEH(ACT_SPELL) : 0;
#define BEH_NOW      (OPT(EXTENDED_SPELLS) ? SPX_BEH(ACT_SPELL) : ACT_SPELL)   /* a function with one test reads it where it tests */
#define BEH          (OPT(EXTENDED_SPELLS) ? bs_ : ACT_SPELL)
#define ACT_LEVEL    VAR16S(0x06087E94)   /* its level, 0-based */
#define ACT_TARGET   VAR32(0x06087E98)    /* the target */
#define ACT_CRIT     VAR8(0x06087EA0)     /* critical: x1.25 spell damage (ENGINE_NOTES); for attacks too (?) */
#define ACT_COUNTER  VAR8(0x06087EA1)     /* the counter roll succeeded (0x06082DDC) */
#define ACT_E90      VAR32S(0x06087E90)
#define NO_BONUS     VAR16S(0x06087F3E)   /* the item whose spell is used (0x06083F64; 0 for a cast): spell power
                                            without element and weapon bonuses then */
#define ACT_EA2      VAR8(0x06087EA2)
#define ACT_EA4      VAR8(0x06087EA4)
#define ACT_HITS     VAR16S(0x06087EB8)   /* targets hit so far; their ids from 0x06087EBA (s16 each) */
#define ACT_F4C    VAR32(0x06087F4C)    /* the action (0x0605DC00): +0 kind, +2 spell or item slot, +4 level,
                                          +6 number of targets, +8 the targets (s16 each) */

/* the combat snapshot: *SNAP points to 120 entries of 24 bytes, {s16 unit, s16 HP after the action, ...} */
#define SNAP MEM32(0x06086A0C)
#define SNAP_HP(i) (*(s16 *)(SNAP + (i) * 24 + 2))

/* ---- the command script ------------------------------------------------------------------------------------ */

ORIG(0x06081508) void x013_cmd1(s32 a) { PUT(a); }
ORIG(0x0608151C) void x013_cmd2(s32 a, s32 b) { PUT(a); PUT(b); }
ORIG(0x06081538) void x013_cmd3(s32 a, s32 b, s32 c) { PUT(a); PUT(b); PUT(c); }
ORIG(0x06081560) void x013_cmd4(s32 a, s32 b, s32 c, s32 d) { PUT(a); PUT(b); PUT(c); PUT(d); }

/* command 30 with a value, or command 33 alone for -1 */
ORIG(0x06081590) void x013_cmd30(s32 v)
{
    if ((s16)v == -1) { PUT(33); return; }
    PUT(30); PUT(v);
}

/* command 31 with a message id (0x8D1, 0x8D3 ...), or command 33 alone for -1 */
ORIG(0x060815C4) void x013_cmd31(s32 v)
{
    if ((s16)v == -1) { PUT(33); return; }
    PUT(31); PUT(v);
}

/* command 36 with the attacker, then message 0x8D3 (from the spell-cast handler 0x06083D7C) */
ORIG(0x06083C80) void x013_say_8D3(void)
{
    x013_cmd2(36, ACT_ATTACKER);
    x013_cmd31(0x8D3);
}

/* the same with the target and message 0x8D1: two copies, called from 0x06084650 and 0x06084A38 */
ORIG(0x06084410) void x013_say_8D1(void)
{
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8D1);
}

ORIG(0x06084A0C) void x013_say_8D1b(void)
{
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8D1);
}

/* ---- units -------------------------------------------------------------------------------------------------- */

/* the snapshot entry of a unit (120 when it has none: a debug print and, in debug mode, a beep) */
ORIG(0x060813DC) s32 x013_snap_find(s32 unit)
{
    s16 *e = (s16 *)SNAP;
    s32 i = 0;
    do {
        if (*e == unit) break;
        e += 12;
    } while (++i < 120);
    if (i == 120) {
        s1st_debug_print(0x060813CC, 10, 11);
        if (DEBUG_MODE) s1st_sound(0x202);
    }
    return i;
}

#if OPT_BESTIARY_TRACKERS
s32 x013_team(s32 unit);
/* BESTIARY_TRACKERS (bestiary_trackers.h): one hit noted: `unit` took `amount` (the whole blow, overkill too: the owner's BT2) from the action's
 * attacker; `died` when its snapshot HP went from above 0 to 0. A force member (a character with a force nibble, on the player's side) hitting an
 * enemy monster (kind 1), or an enemy monster hitting a force member (kind 2): nothing else counts (a guest, monster on monster, a charmed
 * unit's blows), as the owner's "Only attacks by force members who are part of the roster count". The code block's bt_hit does the rest */
static inline __attribute__((always_inline)) void x013_bt_note(s32 unit, s32 amount, s32 died)
{
    s32 a = ACT_ATTACKER, mon, chr, kind;
    u8 *rm;
    if (!CART_CODE_READY()) return;
    if (a <= 59 && unit > 127) { kind = 1; chr = a; mon = unit; }
    else if (a > 127 && unit <= 59) { kind = 2; chr = unit; mon = a; }
    else return;
    if (x013_team(chr) != 0 || x013_team(mon) != 1) return;
    {   /* the save's flags: the force nibble (a conditional shift: the SH-2 has no variable shift and the link has no libgcc) */
        u32 fb = ((u8 *)0x06030FA0)[chr >> 1];
        if (!((chr & 1 ? fb >> 4 : fb) & 15)) return;
    }
    rm = s3_unit_record(mon);
    CART_CALL(bt_hit, s32, (s32, s32, s32, s32, s32, s32))(BANK_ACTIVE, kind, CLS_REC(rm), chr, amount, died);
}
#endif

/* a unit's HP in the snapshot changed by delta, kept within 0 .. its max HP */
ORIG(0x06081498) void x013_snap_hp_add(s32 unit, s32 delta)
{
    s32 i = x013_snap_find(unit);
    s32 max;
#if OPT_BESTIARY_TRACKERS
    s32 before = SNAP_HP(i);
#endif
    SNAP_HP(i) += delta;
    max = U_MAXHP(s3_unit_record(unit));
    if (SNAP_HP(i) < 0) SNAP_HP(i) = 0;
    if (SNAP_HP(i) > max) SNAP_HP(i) = max;
#if OPT_BESTIARY_TRACKERS
    if (delta < 0) x013_bt_note(unit, -delta, before > 0 && SNAP_HP(i) <= 0);
#endif
}

/* OPT_RESTORED_FRIENDSHIPS: the regeneration a unit's partners add (support types 15, HP, and 16, MP; at its turn end, in the rate's place
 * where it has none); 0 with the option off */
#if OPT_RESTORED_FRIENDSHIPS
#define RF_REGEN(unit, type) x013_support_bonus(unit, type)
#else
#define RF_REGEN(unit, type) 0
#endif

/* HP regeneration due: alive, below max HP, with a regeneration rate */
ORIG(0x060812E8) s32 x013_hp_regen_due(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s32 hp = U_HP(r);
#if OPT_RESTORED_FRIENDSHIPS
    if (hp < U_MAXHP(r) && hp > 0 && (U_HPREGEN(r) || RF_REGEN(unit, 15))) return 1;
#else
    if (hp < U_MAXHP(r) && hp > 0 && U_HPREGEN(r)) return 1;
#endif
    return 0;
}

/* MP regeneration due: below max MP, alive, with a regeneration rate */
ORIG(0x06081320) s32 x013_mp_regen_due(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    if (U_MP(r) >= U_MAXMP(r) || U_HP(r) <= 0) return 0;
#if OPT_RESTORED_FRIENDSHIPS
    return U_MPREGEN(r) != 0 || RF_REGEN(unit, 16) != 0;
#else
    return U_MPREGEN(r) != 0;
#endif
}

/* a percentage roll from table 0x06086A30 (6 columns per row) by |d| - 1, at most 5; never for a dead unit or d 0 */
ORIG(0x06081360) s32 x013_roll_by_distance(s32 unit, s32 d, s32 row)
{
    s32 i = (d < 0 ? -d : d) - 1;
    u8 *r = s3_unit_record(unit);
    s32 roll;
    if (U_HP(r) <= 0 || d == 0) return 0;
    if (i > 5) i = 5;
    roll = s1st_random(100);
    return MEM8(0x06086A30 + row * 6 + i) > roll;
}

/* 0 the player's side, 1 the enemy (side 1, or a monster on any other side), 2 a character on another side;
 * -1 no record */
ORIG(0x06081438) s32 x013_team(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    if (!r) return -1;
    if (U_SIDE(r) == 0) return 0;
    if (U_SIDE(r) == 1) return 1;
    return unit > 127 ? 1 : 2;
}

/* a character (id 0-59 with a record) */
ORIG(0x06081474) s32 x013_is_character(s32 unit)
{
    if (!s3_unit_record(unit)) return 0;
    return unit <= 59;
}

/* MP regained this turn: the rate, at most what is missing */
ORIG(0x06081658) s32 x013_mp_regain(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s32 rate = U_MPREGEN(r), room = U_MAXMP(r) - U_MP(r);
#if OPT_RESTORED_FRIENDSHIPS
    rate += RF_REGEN(unit, 16);
#endif
    return rate > room ? room : rate;
}

/* export 8: a unit's modifier `k` (signed) from its element's row of 0x06086A40 (8 per row) */
ORIG(0x06081AA8) s32 x013_element_mod(s32 unit, s32 k)
{
    s32 row = U_ELEMENT(s3_unit_record(unit));
#if BANK_PD_COMBAT
    if (row == 75)                      /* the PD's row 75 (class 0x6B, Jane's): S3's 75 rows end where the monster table begins; the PD
                                         * Standalone's base file holds it in X002's data after the spell rows 74-76 (pd_base.py ELEMENT_ROW_AT) */
        return MEMS8(0x0602FF3C + k);
#endif
    return MEMS8(0x06086A40 + row * 8 + k);
}

/* a unit's barrier (record +0x9A, low nibble; 8-15 read as 0-7) */
ORIG(0x06082588) s32 x013_barrier(s32 unit)
{
    s32 b = U_BARRIER(s3_unit_record(unit)) & 15;
    return b > 7 ? b - 8 : b;
}

/* Fake Charm: one of the 12 summons, at random (the split-damage list 0x060871EC). 28 bytes for a 24-byte slot (GCC
 * never fills rts's delay slot with the load that sets r0): in the overflow area */
ORIG(0x06083D64) s32 x013_random_summon(void)
{
    return ((const s8 *)0x060871EC)[s1st_random(12)];
}

/* ---- support (friendship) ---------------------------------------------------------------------------------- */

/* export 7: a character's support types (table 0x06087278, 2 signed bytes per id 0-59, 0 none) into out, then a
 * 0 when there is one and a -1 end; returns how many (0 for ids above 59) */
ORIG(0x06086428) s32 x013_support_types(u32 unit, s32 *out)
{
    s32 n = 0, k;
    if (unit > 59) return 0;
    for (k = 0; k <= 1; k++) {
        s32 t = ((const s8 *)0x06087278)[unit * 2 + k];
        if (t) { *out++ = t; n++; }
    }
    if (n == 1) *out++ = 0;
    *out = -1;
    return n;
}

/* 1 up to 6, 2 up to 13, else 0 (from 0x06086318). OPT_COLOURED_FRIENDSHIPS: a type without an icon (above 13, or none
 * of 1-13) is band 2, so its partner gets a marker, the shield as a placeholder (band 0 made none). OPT_RESTORED_FRIENDSHIPS alone:
 * the types 15-24 are band 2 (RF2) */
ORIG(0x06086470) s32 x013_band_6_13(s32 v)
{
#if OPT_COLOURED_FRIENDSHIPS
    return (u32)(v - 1) < 6 ? 1 : 2;
#else
    if (v <= 6) return 1;
    if (v <= 13) return 2;
#if OPT_RESTORED_FRIENDSHIPS
    /* OPT_RESTORED_FRIENDSHIPS without Coloured Friendships (the user, round 81 RF2 "A), this would just be the placeholder icon art for
     * the friendship icons right?"): the new types 15-24 show the shield as their placeholder too (the other types above 13 stay without) */
    if (v >= 15 && v <= 24) return 2;
#endif
    return 0;
#endif
}

/* whether character `unit` gives support `type` */
ORIG(0x060862E0) s32 x013_gives_support(s32 unit, s32 type)
{
    s32 t[3], n = x013_support_types(unit, t), i;
    for (i = 0; i < n; i++)
        if (t[i] == type) return 1;
    return 0;
}

/* export 11: the friendship level 0-4 of a and b: X002's points against the thresholds 0x06087270 (0, 10, 20, 30,
 * 45), each taken relative to the first */
ORIG(0x06085EC0) s32 x013_friend_level(s32 a, s32 b)
{
    s32 p = (s8)x002_friend_points(a, b);
    const u8 *t = (const u8 *)0x06087270;
    if (p >= t[4] - t[0]) return 4;
    if (p >= t[3] - t[0]) return 3;
    if (p >= t[2] - t[0]) return 2;
    return p >= t[1] - t[0];
}

/* a unit's friendship level with each character 0-59 */
ORIG(0x060860B4) void x013_friend_levels(s32 unit, s32 *out)
{
    s32 i;
    for (i = 0; i <= 59; i++) out[i] = x013_friend_level(unit, i);
}

/* called by address: GCC, knowing the result is 0 or 1, would keep it for the 1 below across a call (8 bytes) */
#define X013_GIVES_SUPPORT CALLF(0x060862E0, s32, (s32, s32))

/* the best friendship level a unit has with a character that gives support `type` and stands close enough
 * (0x06085DC8: 1 square, 2 at level 4); 0 for none */
ORIG(0x06086368) s32 x013_best_partner(s32 unit, s32 type)
{
    s32 best = 0, j, lv;
    for (j = 0; j <= 59; j++) {
        if (j == unit || !X013_GIVES_SUPPORT(j, type)) continue;
        lv = x013_friend_level(unit, j);
        if (lv == 0 || best >= lv) continue;
        if (x013_in_reach(unit, j, lv == 4 ? 2 : 1)) best = lv;
    }
    return best;
}

/* a support type's value at friendship level lv (0-4): *(0x06087330 + 4 type), 5 signed bytes. OPT_RESTORED_FRIENDSHIPS: the types 15-24 are
 * not in that table (its 15 pointers end at 0x0608736C, the pair rates): their four levels come from rf_levels (restored_friends.h) */
#if OPT_RESTORED_FRIENDSHIPS
/* (x13r2, 10 Dec 2026) The restored types' branch is one shared function (HELPER, in the dead tail of 0x06085010's slot, its C ends at
 * 0x0608517C), not inlined into both callers (x013_pair_support, x013_support_bonus): the same code once */
HELPER(0x0608517C)
__attribute__((noinline, noclone))
ORIG(0x0608517C) s32 x013_rf_value(s32 type, s32 lv)
{                                                   /* (a constant shift a step: SH-2 has no variable one) */
    u32 w = rf_levels(type);
    if (lv == 0) return 0;
    while (--lv) w >>= 8;
    return (s8)w;
}
static inline __attribute__((always_inline)) s32 x013_support_value(s32 type, s32 lv)
{
    if (type >= 15) return x013_rf_value(type, lv);
    return ((const s8 *)MEM32(0x06087330 + type * 4))[lv];
}
#else
#define x013_support_value(type, lv) (((const s8 *)MEM32(0x06087330 + (type) * 4))[lv])
#endif

/* a unit's support bonus of `type` (ENGINE_NOTES "Support (friendship) bonuses"): the type's value at the best
 * partner's level (*(0x06087330 + 4 type), 5 signed bytes); the party's side only */
ORIG(0x060863E4) s32 x013_support_bonus(s32 unit, s32 type)
{
    if (x013_team(unit)) return 0;
    return x013_support_value(type, x013_best_partner(unit, type));
}

#if OPT_RESTORED_FRIENDSHIPS
/* OPT_RESTORED_FRIENDSHIPS: the target's added resistance to element e (1 fire, 2 ice, 3 spark, 4 wind, 5 light, 6 dark; earth and the
 * unused row: none): the type of its own element (16 + e) and the group's (fire, spark, light odd: 23; ice, wind, dark even: 24) */
/* (x13r2, 10 Dec 2026) One shared function (HELPER, in the dead tail of x013_height_hit's slot, its C ends at 0x060819A0), not inlined into
 * the four resistance sites (three spell formulas and the special damage): the same two sums, the code once */
HELPER(0x060819A0)
__attribute__((noinline, noclone))
ORIG(0x060819A0) s32 x013_rf_resist(s32 target, s32 e)
{
    if ((u32)(e - 1) > 5) return 0;
    return x013_support_bonus(target, 16 + e) + x013_support_bonus(target, (e & 1) ? 23 : 24);
}
#define RF_ADD_RESIST(res, target, e) ((res) += x013_rf_resist(target, e))
#else
#define RF_ADD_RESIST(res, target, e) ((void)0)
#endif

/* Snow Freeze's code is built with OPT_SNOW_FREEZE or with OPT_CHANGING_WEATHER (snow weather turns the check on, on cells with snow
 * textures only); the check runs with the tweak, or while the weather is snow */
#define SNOW_CODE   (OPT_SNOW_FREEZE || OPT_CHANGING_WEATHER)
#define SNOW_ON     (OPT_SNOW_FREEZE || (OPT_CHANGING_WEATHER && WX_NOW == WX_SNOW))

#if OPT_CHANGING_WEATHER
/* option CHANGING_WEATHER (weather.h): the weather's change to every unit's resistance to element e (1 fire, 2 ice, 3 spark), in
 * percent, added where the resistance is read (RESISTED, x013_special_damage). A helper (HELPER, 0x06080650: in the dead tail of
 * x013_snapshot's slot, whose C ends at 0x06080594; the callers have no room for the switch inline) */
HELPER(0x06080650)
ORIG(0x06080650) s32 x013_wx_resist(s32 e)
{
#if OPT_CART_CODE && !defined(PLATFORM_PC)
    /* (snow7, 17 Dec 2026) the body is the cartridge code block's wx_cart_resist (weather.h WX_CART): X013 keeps the hook */
    return CART_CALL(wx_cart_resist, s32, (s32))(e);
#else
    s32 w = WX_NOW;
    if (w == WX_STORM) return (u32)(e - 1) < 2 ? WX_STORM_FIRE : 0;
    if (w != WX_RAIN) return 0;
    return e == 1 ? WX_RAIN_FIRE : e == 2 ? WX_RAIN_ICE : e == 3 ? WX_RAIN_SPARK : 0;
#endif
}
#define WX_ADD_RESIST(res, e) ((res) += x013_wx_resist(e))
#else
#define WX_ADD_RESIST(res, e) ((void)0)
#endif

/* ---- the action ------------------------------------------------------------------------------------------- */

/* the luck level of ACT_TARGET: current luck, for a character plus its support of type 12, at most 9 */
ORIG(0x06085BA0) s32 x013_luck_level(void)
{
    s32 l = U_LUCK(s3_unit_record(ACT_TARGET));
    if (x013_is_character(ACT_TARGET)) {
        l += x013_support_bonus(ACT_TARGET, 12);
        if (l > 9) l = 9;
    }
    return l;
}

/* a roll against the luck table (*0x06087268 = 0x06087244: 100, 75, 65 ... 15, 0, 0 by luck level, every other
 * byte): true when the roll is under it (SPECIALS.md: the "death roll") */
ORIG(0x060828E8) s32 x013_luck_roll(void)
{
    s32 c = ((const s8 *)MEM32(0x06087268))[x013_luck_level() * 2];
    return c > s1st_random(100);
}

/* ACT_EA4 set when ACT_TARGET's HP in the snapshot is 0 */
ORIG(0x060843D4) void x013_mark_if_down(void)
{
    if (SNAP_HP(x013_snap_find(ACT_TARGET)) == 0) ACT_EA4 = 1;
}

/* commands 63 (ACT_TARGET, 3) and 36 (ACT_TARGET), then message 0x8F2 */
ORIG(0x06085D88) void x013_say_8F2(void)
{
    x013_cmd3(63, ACT_TARGET, 3);
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8F2);
}

/* ACT_E90: 1 when the action's spell row starts with 2, else 3 when *(ACT_F4C + 6) is above 2, else 2 */
ORIG(0x0608249C) void x013_set_E90(void)
{
    if (*x002_spell(ACT_SPELL) == 2) ACT_E90 = 1;
    else ACT_E90 = *(s16 *)(ACT_F4C + 6) > 2 ? 3 : 2;
}

/* the damage halved (+1) when the target's record +0x4C is 14 and +0x30 is not 0 */
ORIG(0x060824E0) void x013_halve_damage(void)
{
    u8 *r = s3_unit_record(ACT_TARGET);
    if (U_4C(r) == 14 && *(s16 *)(r + 0x30) != 0) ACT_AMOUNT = ACT_AMOUNT / 2 + 1;
}

/* ---- batch 3 ----------------------------------------------------------------------------------------------- */

/* a unit's record +0x9A, high nibble */
ORIG(0x060825B0) s32 x013_9A_high(s32 unit)
{
    return (U_BARRIER(s3_unit_record(unit)) & 0xF0) >> 4;
}

/* the healer classes (they get EXP for healing; SF3X build 45 adds Irene's 0x4E through its hook x013_healer) */
__attribute__((optimize("no-jump-tables", "no-bit-tests")))
ORIG(0x060825CC) s32 x013_is_healer_class(s32 cls)
{
#ifdef PLATFORM_PC
    if (OPT(WIDE_CLASSES) && cls >= 256) return pc_cls_healer(cls);    /* a wide class: the table's flag (the list below is the original's ids) */
#endif
    if (cls == 3 || cls == 6 || cls == 35 || cls == 38 || cls == 52 || cls == 54 || cls == 62 || cls == 88
        || cls == 95 || cls == 103 || cls == 75 || cls == 80) return 1;
#if OPT_FIX_HEALER_CLASSES
    if (cls == 0x4E || cls == 0x6B) return 1;               /* Irene's final class, Jane's (Premium Disc) */
#endif
    return 0;
}

/* whether `id` is in a zero-ended byte list (specials lists 0x060871C0, 0x060871C8 ...) */
ORIG(0x06082608) s32 x013_in_list(s32 id, const u8 *list)
{
#if OPT_EXTENDED_SPECIALS
    /* OPT_EXTENDED_SPECIALS (phase 4): X003's helper, the same loop below 256 and the specials block's status flags past 255
     * (registry_specials.h spec_in_list) */
    return SPEC_IN_LIST(id, list);
#else
    for (; *list; list++)
        if (*list == id) return 1;
    return 0;
#endif
}

/* 30 % of the target's defence when `unit` has a special of list 0x060871C0, else 0 */
ORIG(0x0608288C) s32 x013_defence_pierce(s32 unit)
{
    if (!x013_in_list(unit, (const u8 *)0x060871C0)) return 0;
    return U_DEFENSE(s3_unit_record(ACT_TARGET)) * 30 / 100;
}

/* a spell's effect code: table 0x06087A58 of 45 {u8 spell, u8 level, u16 code}, else spell | level << 8.
 * OPT_SPELL_PACK: a level the spell pack added is looked up as the level whose animation it shows (spell_pack.h, the CSV's
 * anim_level), so a new level 3 or 4 gets an existing level's code, never a variant its EFFECT.BIN block was not written for */
ORIG(0x06086978) u32 x013_fx_code(const spell_t *pair)
{
    const u8 *t = (const u8 *)0x06087A58;
    u32 code = 0;
    s32 i;
    spell_t mapped[2];
    spell_t shown[2] __attribute__((unused));   /* outside the #if: the PC turns option blocks into if blocks */
    if (OPT(EXTENDED_SPELLS) && pair[0] >= SPELL_NEW_FIRST) {
        /* OPT_EXTENDED_SPELLS (phase 4, EXTENDED_SPELLS.md 6): a new spell plays the look of its animation spell at the animation level its own
         * level names, so the effect word is one the game already makes (X014's slot lookup reads its low byte) */
        mapped[0] = SPX_ANIM(pair[0]);
        mapped[1] = SPX_ANIM_LV(pair[0], pair[1]);
        /* FX4 A (round 100): an animation from 0x80 is a special's effect type: the word a special has (0x8000 | type) with the variant 1 + the
         * animation level, so the block knows a spell played it (E36 starts its shards from the cast) */
        if (mapped[0] >= SPX_ANIM_SPECIAL) return 0x8000 | (mapped[0] & 0x7F) | ((mapped[1] + 1) << 8);
        pair = mapped;
    }
#if OPT_SPELL_PACK
#if BANK_PD_COMBAT
    /* the PD keeps its own Confuse level 3 (0x0D, 2 -> 0x020E below): only levels that never had a look are remapped (spell_pack.h; review rev3 decompC 2) */
    if (!(pair[0] == 0x0D && pair[1] == 2))
#endif
    {
    shown[0] = pair[0];
    shown[1] = (spell_t)spell_pack_fx_level(pair[0], pair[1]);
    pair = shown;
    }
#endif
#ifdef PLATFORM_PC
    /* OPT_WIDE_SPELLS: the word keeps the low byte; the full id goes where X014 and X044's slot lookup reads it (wide_spells.h) */
    if (OPT(WIDE_SPELLS)) PC_SPELL_FXID = pair[0];
#endif
    for (i = 0; i <= 44; i++, t += 4)
        if (t[0] == pair[0] && t[1] == pair[1]) { code = *(const u16 *)(t + 2); break; }
    if (i == 45) {
        code = WIDE_SEL(SPELLS, pair[0], (u8)pair[0]) | pair[1] << 8;
#if BANK_PD_COMBAT
        /* the PD's four more rows of its 49 (difference 23, PD 0x06087934): Confuse level 3 (0x0D, 2) 0x020E, Iom Beam (75)
         * 0x034B, Poison Blow (76) 0x0604, Demon Breath level 3 (74, 2) 0x024D; its debug print of the code is left out */
        if (WIDE_SEL(SPELLS, 0, pair[0] > 255)) return code;      /* a wide id is never one of the PD's four */
        if (code == (13 | 2 << 8)) code = 0x020E;
        else if (code == 75) code = 0x034B;
        else if (code == 76) code = 0x0604;
        else if (code == (74 | 2 << 8)) code = 0x024D;
#endif
    }
    return code;
}

/* the effect code of the action's spell and level */
ORIG(0x06083D14) u32 x013_spell_fx(void)
{
    spell_t pair[4];
    pair[0] = ACT_SPELL;
    pair[1] = ACT_LEVEL;
    return (u16)x013_fx_code(pair);
}

/* whether a spell's damage is divided among its targets: the zero-ended list 0x060871EC (the 12 summons, Negative
 * Flash, X-Laser; ENGINE_NOTES "Spell damage per target") */
ORIG(0x06083D44) s32 x013_split_spell(s32 spell)
{
    const s8 *p;
    s32 b = OPT(EXTENDED_SPELLS) ? SPX_BEH(spell) : spell;
    for (p = (const s8 *)0x060871EC; *p; p++)
        if (*p == b) return 1;
    /* OPT_EXTENDED_SPELLS (phase 4): a spell past 73 that behaves as one of the list splits as it does; its row's split flag adds the others */
    return OPT(EXTENDED_SPELLS) && SPX_SPLIT(spell);
}

/* whether character `unit` gives a support type of band `band` (0x06086470: types 1-6 band 1, 7-13 band 2) */
ORIG(0x06086318) s32 x013_support_band(s32 unit, s32 band)
{
    s32 t[3], n = x013_support_types(unit, t), i;
    for (i = 0; i < n; i++)
        if (x013_band_6_13(t[i]) == band) return 1;
    return 0;
}

/* 15 % of a unit's max HP, 30 % when record +0xA3 is above 4; at least 1 */
ORIG(0x0608168C) s32 x013_status_damage(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s32 d = U_MAXHP(r) * ((s8)r[0xA3] > 4 ? 30 : 15) / 100;
    return d > 0 ? d : 1;
}

/* export 9: table 0x06086D04 (5 per row): the row byte 1 of the unit's weapon-skill entry, the column its weapon's
 * item byte 9 */
ORIG(0x06081A54) s32 x013_weapon_table(s32 unit)
{
    s32 row = x002_weapon_skill(unit)[1];
    s32 col = x002_item(U_WEAPON(s3_unit_record(unit)))[9];
    return ((const u8 *)0x06086D04)[row * 5 + col];
}

/* commands 36 (attacker, 34, damage), message 0x8C1, then 40 (attacker, -damage) */
ORIG(0x06083450) void x013_say_8C1(void)
{
    x013_cmd4(36, ACT_ATTACKER, 34, ACT_AMOUNT);
    x013_cmd31(0x8C1);
    x013_cmd3(40, ACT_ATTACKER, -ACT_AMOUNT);
}

/* ACT_CRIT (x1.25 spell damage) at a 1 in 12 - 3 x (the attacker's weapon-skill byte 1) chance, party side only */
ORIG(0x0608434C) void x013_roll_crit_spell(void)
{
    s32 lv = x002_weapon_skill(ACT_ATTACKER)[1];
    if (x013_team(ACT_ATTACKER) == 0 && s1st_random(12 - 3 * lv) == 0) ACT_CRIT = 1;
}

/* byte 3 of the action spell's level row (+4 + 4 level), plus 0 or 1, minus 0 or 1, at random */
ORIG(0x06086580) s32 x013_spell_jitter(void)
{
    s32 v = x002_spell(ACT_SPELL)[ACT_LEVEL * 4 + 7];
    s32 a = s1st_random(2);
    return v + a - s1st_random(2);
}

/* ---- batch 4 ----------------------------------------------------------------------------------------------- */

/* export 6: the friendship level of a and b, and for each support type b gives {type, its value at that level}
 * into out (two words each) */
ORIG(0x06086524) s32 x013_pair_support(s32 a, s32 b, s32 *out)
{
    s32 t[3], lv = x013_friend_level(a, b), n = x013_support_types(b, t), i;
    for (i = 0; i < n; i++) {
        out[0] = t[i];
        out[1] = x013_support_value(t[i], lv);
        out += 2;
    }
    return lv;
}

/* export 2: a spell's power from the formula of its kind (spell row byte 1: 0 attack, 2 healing; others 0) */
ORIG(0x06081DA8) s32 x013_spell_power(s32 spell, s32 a, s32 b, s32 c)
{
    s32 k = x002_spell((s16)spell)[1];
    if (k == 0) return x013_power_attack(spell, a, b, c);
    if (k == 2) return x013_power_heal(spell, a, b);
    return 0;
}

/* the action's x-th target (*(ACT_F4C + 8 + 2 x)) becomes ACT_TARGET, damage and 0x06087EA2 cleared; from the
 * second on, commands 32 (10, target), 0 (20, 11) and 0 (10) */
ORIG(0x06082524) void x013_next_target(s32 x)
{
    s32 t = *(s16 *)(ACT_F4C + 8 + x * 2);
    ACT_TARGET = t;
    ACT_AMOUNT = 0;
    ACT_EA2 = 0;
    if (x) {
        x013_cmd3(32, 10, t);
        x013_cmd3(0, 20, 11);
        x013_cmd2(0, 10);
    }
}

/* called after every hit (0x060833D0, 0x06084750, 0x060853D8) and does nothing: S1's Titan barrier code has no S3
 * counterpart (ENGINE_NOTES "Titan"); SF3X hooks it as x013_after_hit */
__attribute__((noipa))     /* empty: GCC would otherwise drop the calls to it, and SF3X hooks them */
ORIG(0x06082584) void x013_after_hit(void)
{
    s32 t, hp;
    u8 *r;
    /* OPT_SCENARIO_BANKS: S1's Titan (monster 0x6A, its battle 28) breaks its arms as S1's X013 0x0608256C does, in
     * SF3X's form (its rules.c, build 40): the right arm at 5000 HP left after a hit, the left at 4000, each once
     * (flags 0x2F0, 0x2F1: the scene shows the arms from them), with the cut-in (commands 26 and 36) and message
     * 0x94E / 0x94F (S1's 0x820 / 0x821 as the port numbers them); the left arm raises S3's no-damage barrier (+0x9A
     * low nibble 7), which the Orb clears. (S1 compares 4999 / 3999 against the HP before the hit, so one hit past
     * both breaks only the right arm and the left one never: SF3X's community fix) */
    if (!BANK_BATTLE_S1) return;
    t = ACT_TARGET;
    if (t < 0x80 || !(r = s3_unit_record(t)) || MON_LEGACY(r) != 0x6A) return;
    hp = SNAP_HP(x013_snap_find(t));
    if (!x002_flag(0x2F0) && hp <= 5000) {
        x002_flag_set_bank(0x2F0);
        x013_cmd2(26, 1);
        x013_cmd2(36, t);
        x013_cmd31(0x94E);
    }
    if (!x002_flag(0x2F1) && hp <= 4000) {
        x002_flag_set_bank(0x2F1);
        x013_cmd2(26, 1);
        x013_cmd2(36, t);
        x013_cmd31(0x94F);
        r[0x9A] = (r[0x9A] & 0xF0) | 7;
    }
}

/* an effect handler that does nothing (0x0608687C's dispatch for some spells) */
__attribute__((noipa))     /* empty: kept as a call (as above) */
ORIG(0x060865D0) void x013_no_effect(void)
{
}

/* ---- batch 5 ----------------------------------------------------------------------------------------------- */

/* HP regained this turn: the rate (+0x8B), plus +0xAC while the timer +0xA7 runs (counted down here; at 0 the bonus
 * is cleared), at most what is missing */
ORIG(0x060815F8) s32 x013_hp_regain(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s32 extra = 0, n, room;
    s8 c = r[0xA7];
    if (c) {
        extra = r[0xAC];
        r[0xA7] = c - 1;
    } else {
        r[0xAC] = 0;
    }
#if OPT_RESTORED_FRIENDSHIPS
    n = (s16)(U_HPREGEN(r) + extra + RF_REGEN(unit, 15));
#else
    n = (s16)(U_HPREGEN(r) + extra);
#endif
    room = (s16)(U_MAXHP(r) - U_HP(r));
    return n > room ? room : n;
}

/* HP regeneration at the turn's end: "<unit> recovers <n> HP" (message 0x916), HP up */
ORIG(0x06081208) void x013_hp_regen(s32 unit)
{
    s32 n;
    if (!x013_hp_regen_due(unit)) return;
    n = x013_hp_regain(unit);
    x003_text_param(unit, 1);
    x003_text_param(n, 5);
    x003_say(0x916, 0xA0, 0x98, 1);
    U_HP(s3_unit_record(unit)) += n;
}

/* MP regeneration at the turn's end: message 0x917, MP up */
ORIG(0x06081278) void x013_mp_regen(s32 unit)
{
    s32 n;
    if (!x013_mp_regen_due(unit)) return;
    n = x013_mp_regain(unit);
    x003_text_param(unit, 1);
    x003_text_param(n, 5);
    x003_say(0x917, 0xA0, 0x98, 1);
    U_MP(s3_unit_record(unit)) += n;
}

/* bytes 10-13 of the items at record +0x2C and +0x2E into out[0..7]; returns 0 */
ORIG(0x060816E0) s32 x013_equip_bytes(s32 unit, u8 *out)
{
    u8 *r = s3_unit_record(unit);
    s32 k;
    for (k = 0; k <= 1; k++) {
        const u8 *it = x002_item(*(s16 *)(r + 0x2C + k * 2));
        out[0] = it[10];
        out[1] = it[11];
        out[2] = it[12];
        out[3] = it[13];
        out += 4;
    }
    return 0;
}

/* the item or action messages: 0x930 + 2 k and 0x931 + 2 k for k = *(ACT_F4C + 2), each after command 36 with the
 * attacker; then command 32 */
ORIG(0x06080D98) void x013_say_use(void)
{
    x013_cmd2(36, ACT_ATTACKER);
    x013_cmd31(*(s16 *)(ACT_F4C + 2) * 2 + 0x930);
    x013_cmd2(36, ACT_ATTACKER);
    x013_cmd31(*(s16 *)(ACT_F4C + 2) * 2 + 0x931);
    x013_cmd1(32);
}

/* 1 at a 1 in 4 chance when the attacker is alive in the snapshot, its entry's byte 21 is above 0 and a quarter of
 * the damage is at least 1 */
ORIG(0x06083198) s32 x013_roll_quarter(void)
{
    s32 i = x013_snap_find(ACT_ATTACKER);
    u8 *e = (u8 *)(SNAP + i * 24);
    if (*(s16 *)(e + 2) == 0 || (s8)e[21] <= 0 || ACT_AMOUNT / 4 <= 0) return 0;
    return s1st_random(4) == 0;
}

/* the cast message: command 39 with message 0x4D2 + spell (the spell's name; banks.h bank_spell_msg: the PD's spells
 * 74-76 their own) when the spell row's byte 3 is set, else commands 37 (spell, 34, *(ACT_F4C + 4)) and 39 (message
 * 0x89E, which names the spell by X003's text code 21) */
ORIG(0x06083CAC) void x013_cast_message(void)
{
    if (x002_spell(ACT_SPELL)[3]) {
        x013_cmd2(39, bank_spell_msg(ACT_SPELL));
        return;
    }
    x013_cmd4(37, ACT_SPELL, 34, *(s16 *)(ACT_F4C + 4));
    x013_cmd2(39, 0x89E);
}

/* a KO's friendship loss: a pair with a level drops to the middle of the level below (points over that are taken
 * off); 0 when they have no level */
ORIG(0x06085F28) s32 x013_friend_drop(s32 a, s32 b)
{
    const u8 *t = (const u8 *)0x06087270;
    s32 lv = x013_friend_level(a, b), d;
    if (!lv) return 0;
    d = x002_friend_points(a, b) - (t[lv - 1] + (t[lv] - t[lv - 1]) / 2);
    if (d > 0) x002_friend_add(a, b, -d);
    return 1;
}

/* a level-up for the target (command 3), unless it can't level: an id above 60, level 20 in a base class (0-31) or
 * level 99, which set 0x06087EA2 instead */
ORIG(0x06086818) void x013_level_up(void)
{
    u8 *r = s3_unit_record(ACT_TARGET);
    s32 t = ACT_TARGET;
    if (t > 60 || (CLS_LE31(U_CLASS(r)) && r[0x13] == 20) || r[0x13] == 99) ACT_EA2 = 1;
    else x013_cmd2(3, t);
}

/* ---- batch 6 ----------------------------------------------------------------------------------------------- */

/* 0x06087EA2 set when the hit did no damage */
ORIG(0x06084940) void x013_mark_no_damage(void)
{
    if (ACT_AMOUNT == 0) ACT_EA2 = 1;
}

/* 0x06087EB4 set to 1 after a critical, if it is still 0 */
ORIG(0x06083570) void x013_mark_crit(void)
{
    if (ACT_CRIT && VAR16S(0x06087EB4) == 0) VAR16S(0x06087EB4) = 1;
}

/* the special shown: a counter's after a counter, else a critical's after a critical (0x06082710) */
ORIG(0x06082858) void x013_award_extra(void)
{
    if (ACT_COUNTER) x013_pick_special(2);
    else if (ACT_CRIT) x013_pick_special(1);
}

/* 0x06087EA2 set when the hit did no damage and the target's barrier isn't 7 */
ORIG(0x060843A0) void x013_mark_no_damage_b(void)
{
    if (ACT_AMOUNT <= 0 && x013_barrier(ACT_TARGET) != 7) ACT_EA2 = 1;
}

/* a special's effect code: table 0x06087B0C of 216 {u16 id, u16 code}, the code | 0x8000; -1 for none (SF3X
 * sp_effect jumps here) */
ORIG(0x060869CC) s32 x013_special_fx(u32 id)
{
    const u16 *t = (const u16 *)0x06087B0C;
    u32 i;
    id = (u16)id;
#if OPT_EXTENDED_SPECIALS
    /* OPT_EXTENDED_SPECIALS (phase 4): an id past 255 reads its specials block row (X003's helper: registry_specials.h
     * spec_fx), so table E's key 0x103 stays unreached; below 256 the same search, as a pointer loop (the room for the call) */
    if (id >= SPEC_FIRST_WIDE) return SPEC_FX(id);
    for (; t < (const u16 *)0x06087B0C + 0xD8 * 2; t += 2)
        if (*t == id) return (u16)(t[1] | 0x8000);
    (void)i;
    return -1;
#else
    for (i = 0; i <= 0xD7; i++)
        if (t[i * 2] == id) break;
    if (i == 0xD8) return -1;
    return (u16)(t[i * 2 + 1] | 0x8000);
#endif
}

/* ---- batch 7 ----------------------------------------------------------------------------------------------- */

/* whether a has a level-4 friendship (Soulmate) with a character other than b */
ORIG(0x06085F98) s32 x013_has_soulmate(s32 a, s32 b)
{
    s32 j;
    for (j = 0; j <= 59; j++)
        if (j != b && x013_friend_level(a, j) == 4) return 1;
    return 0;
}

/* a pair's friendship growth rate: the triangle table 0x0608736C (signed bytes, pair (a < b) at b (b - 1) / 2 + a);
 * 0 for a unit with itself, -1 for an id above 59 (SF3X hooks it as x013_pair_rate) */
ORIG(0x06085FDC) s32 x013_pair_rate(u32 a, u32 b)
{
    u32 t;
    if (a == b) return 0;
    if (a > 59 || b > 59) return -1;
    if ((s32)a > (s32)b) { t = a; a = b; b = t; }
    return ((const s8 *)0x0608736C)[(s32)((b - 1) * b) / 2 + a];
}

/* the characters a unit has a friendship level with and stands close enough to (as 0x06086368) into out; returns 0.
 * Nothing refers to it (dead code) */
ORIG(0x06085E68) s32 x013_partners(s32 unit, s32 *out)
{
#if X013_DEAD_EMPTY                            /* dead code (nothing reaches it): empty for room */
    (void)unit; (void)out;
#else
    s32 j, lv;
    for (j = 0; j <= 59; j++) {
        lv = x013_friend_level(unit, j);
        if (lv && x013_in_reach(unit, j, lv == 4 ? 2 : 1)) *out++ = j;
    }
#endif
    return 0;
}

/* 0x06087E90 / 100 rounded away from 0 (a remainder adds 1), within 1..3 */
ORIG(0x0608243C) void x013_e90_hundreds(void)
{
    s32 v = ACT_E90, n = v / 100 + (v % 100 != 0);
    ACT_E90 = n > 3 ? 3 : n;
    if (ACT_E90 <= 0) ACT_E90 = 1;
}

/* ---- batch 8: spell power ------------------------------------------------------------------------------------ */

/* the level's base power (spell row +4 + 4 level + 3) scaled by the target's resistance to the spell's element
 * (row byte 2), within -100..100 percent */
#define RESISTED(v, target, e, bonus) do {                                    \
        s32 res_ = U_RESIST(s3_unit_record(target), e);                     \
        if (bonus) res_ += x013_support_bonus(target, 11);                  \
        RF_ADD_RESIST(res_, target, e);                                     \
        WX_ADD_RESIST(res_, e);                                             \
        if (res_ > 100) res_ = 100;                                           \
        if (res_ < -100) res_ = -100;                                         \
        v = (100 - res_) * (v) / 100;                                         \
    } while (0)

/* formula 0 (attack spells): base + the caster's element modifier and weapon value (unless NO_BONUS) + its support
 * of type 3; the target's resistance + its support of type 11 */
ORIG(0x06081B50) s32 x013_power_0(s32 spell, s32 level, s32 caster, s32 target)
{
    u8 *p = x002_spell((s16)spell);
    s32 e = p[2], v = p[level * 4 + 7];
    if (!NO_BONUS) v += x013_element_mod(caster, e);
    if (!NO_BONUS) v += x013_weapon_table(caster);
    v += x013_support_bonus(caster, 3);
    RESISTED(v, target, e, 1);
    return v;
}

/* formula 1: base; the target's resistance + its support of type 11 */
ORIG(0x06081C20) s32 x013_power_1(s32 spell, s32 level, s32 caster, s32 target)
{
    u8 *p = x002_spell((s16)spell);
    s32 e = p[2], v = p[level * 4 + 7];
    RESISTED(v, target, e, 1);
    return v;
}

/* formula 2: base; the target's resistance */
ORIG(0x06081CB4) s32 x013_power_2(s32 spell, s32 level, s32 caster, s32 target)
{
    u8 *p = x002_spell((s16)spell);
    s32 e = p[2], v = p[level * 4 + 7];
    RESISTED(v, target, e, 0);
    return v;
}

/* attack spells' power: the formula by spell row byte 3 (0, 1, 2; others 0) */
ORIG(0x06081AD8) s32 x013_power_attack(s32 spell, s32 level, s32 caster, s32 target)
{
    s32 k = x002_spell((s16)spell)[3];
    if (k == 1) return x013_power_1(spell, level, caster, target);
    if (k == 0) return x013_power_0(spell, level, caster, target);
    if (k == 2) return x013_power_2(spell, level, caster, target);
    return 0;
}

/* healing power: base + the caster's element modifier, weapon value and support of type 3, each unless NO_BONUS */
ORIG(0x06081D34) s32 x013_power_heal(s32 spell, s32 level, s32 caster)
{
    u8 *p = x002_spell((s16)spell);
    s32 v = p[level * 4 + 7];
    if (!NO_BONUS) v += x013_element_mod(caster, p[2]);
    if (!NO_BONUS) v += x013_weapon_table(caster);
    if (!NO_BONUS) v += x013_support_bonus(caster, 3);
    return v;
}

/* ---- batch 9 ----------------------------------------------------------------------------------------------- */

/* a status's turns, counted toward 0 (d > 0 down, d < 0 up); 0 at once when the recovery roll (0x06081360 by |d|,
 * table row `row`, the fifth argument) succeeds, with message `msg` about the unit. r6 isn't read */
ORIG(0x06080EAC) s32 x013_status_tick(s32 unit, s32 d, s32 unused, s32 msg, s32 row)
{
    x003_text_params_reset();
    if (x013_roll_by_distance(unit, d, row)) {
        x003_text_param(unit, 1);
        x003_say(msg, 0xA0, 0x98, 1);
        return 0;
    }
    if (d > 0) return d - 1;
    if (d >= 0) return 0;
    return d + 1;
}

/* b's height above a's (record +0x7D) as a class: above 50 3, 31-50 2, 11-30 1, -30..10 0, below -30 1; 0 for a
 * unit with itself */
ORIG(0x060819D4) s32 x013_height_class(s32 a, s32 b)
{
    u8 *rb;
    s32 d;
    if (a == b) return 0;
    rb = s3_unit_record(b);
    d = U_HEIGHT(rb) - U_HEIGHT(s3_unit_record(a));
    if (d > 50) return 3;
    if (d > 30) return 2;
    if (d > 10) return 1;
    if (d >= -30) return 0;
    return 1;
}

/* a sure hit: a critical, the target down in the snapshot, its entry's bytes 14 or 18 set, or its record +0x9E or
 * +0xA2 (statuses) set */
ORIG(0x06083110) s32 x013_sure_hit(void)
{
    s32 i = x013_snap_find(ACT_TARGET);
    u8 *r = s3_unit_record(ACT_TARGET);
    u8 *e = (u8 *)(SNAP + i * 24);
    if (ACT_CRIT || *(s16 *)(e + 2) == 0 || e[14] || e[18] || r[0x9E] || r[0xA2]) return 1;
    return 0;
}

/* ---- batch 10: status commands --------------------------------------------------------------------------- */

/* the luck table's second byte for the target's luck level (*0x06087264, 2 bytes per level) */
#define LUCK_B1() (((const s8 *)MEM32(0x06087264))[x013_luck_level() * 2 + 1])

/* status command 58 on the target: its snapshot value (entry byte 18) + the luck table's second byte, at most 5;
 * message 0x8EC. Nothing when that byte is 0 */
ORIG(0x06085BEC) void x013_status_58(void)
{
    s32 i = x013_snap_find(ACT_TARGET);
    s32 cur = ((s8 *)SNAP)[i * 24 + 18];
    s32 n = LUCK_B1();
    if (!n) return;
    n += cur;
    if (n > 5) n = 5;
    x013_cmd3(58, ACT_TARGET, n);
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8EC);
}

/* status command 59 on the target, 1 (x 0) or 5, when the luck table's second byte isn't 0 and the snapshot value
 * (entry byte 19) is below that; message 0x8ED */
ORIG(0x06085C74) void x013_status_59(s32 x)
{
    s32 n, i;
    if (!LUCK_B1()) return;
    n = x ? 5 : 1;
    i = x013_snap_find(ACT_TARGET);
    if (((s8 *)SNAP)[i * 24 + 19] >= n) return;
    x013_cmd3(59, ACT_TARGET, n);
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8ED);
}

/* status command 64 (ENGINE_NOTES "status 0x40") on the target: only on terrain 11 unless x, never for movement
 * type 6 (option PD_FLYERS_STATUS40: 5 and 6); message 0x8F3 */
ORIG(0x06085D00) void x013_status_64(s32 x)
{
    u8 *r = s3_unit_record(ACT_TARGET);
    s32 t = (s16)x012_terrain(0x060B6000, U_MAPX(r), U_MAPZ(r));
    if (!x && t != 11) return;
    if (OPT_PD_FLYERS_STATUS40 ? (u32)(U_MOVETYPE(r) - 5) < 2 : U_MOVETYPE(r) == 6) return;
    x013_cmd3(64, ACT_TARGET, 1);
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8F3);
}

/* ---- batch 11 ---------------------------------------------------------------------------------------------- */

/* the Soulmate roll: with the pair's points at the top threshold, a roll against the pair's rate; a miss takes 10
 * points off (0), a hit counts (1) when neither has a soulmate already */
ORIG(0x06086020) s32 x013_soulmate_roll(s32 a, s32 b)
{
    const u8 *t = (const u8 *)0x06087270;
    s32 sa = x013_has_soulmate(a, b), sb = x013_has_soulmate(b, a), rate;
    if (x002_friend_points(a, b) < t[4] - t[0]) return 0;
    rate = x013_pair_rate(a, b);
    if (s1st_random(100) >= rate) {
        x002_friend_add(a, b, -10);
        return 0;
    }
    return !sa && !sb;
}

/* export 3: the force members (X002 export 20, mode 3; a 30-entry buffer) a unit has a friendship level with, as
 * {id, band} pairs of s16 for each support band (1, 2) they give; returns how many pairs */
ORIG(0x0608648C) s32 x013_support_partners(s32 unit, s16 *out)
{
    s16 ids[30];
    s32 n = x002_members(3, ids), k = 0, i, j;
    for (i = 0; i < n; i++) {
        j = ids[i];
        if (j == unit || !x013_friend_level(unit, j)) continue;
        if (x013_support_band(j, 1)) { out[0] = j; out[1] = 1; out += 2; k++; }
        if (x013_support_band(j, 2)) { out[0] = j; out[1] = 2; out += 2; k++; }
    }
    return k;
}

/* a KO's friendship loss with every character (0x06085F28); when any dropped, command 32 (36, unit) and messages
 * 0x8F4, 0x92E in a combat scene, else message 0x92F about the unit (SF3X hooks it as x013_poison_down) */
ORIG(0x0608116C) void x013_ko_friendship(s32 unit, s32 in_combat)
{
    s32 j, n = 0;
    for (j = 0; j <= 59; j++)
        if (x013_friend_drop(unit, j)) n++;
    if (!n) return;
    if (in_combat) {
        x013_cmd3(32, 36, unit);
        x013_cmd31(0x8F4);
        x013_cmd31(0x92E);
    } else {
        x003_text_param(unit, 1);
        x003_say(0x92F, 0xA0, 0x98, 1);
    }
}

/* ---- batch 12 ---------------------------------------------------------------------------------------------- */

#define ABSDIFF(a, b) ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))

/* whether b is within n squares of a (x and z) in the same battle group, at most 64 apart in height (support
 * partners: 1, 2 for Soulmates) */
ORIG(0x06085DC8) s32 x013_in_reach(s32 a, s32 b, s32 n)
{
    u8 *ra = s3_unit_record(a), *rb = s3_unit_record(b);
    s32 dx, dy, dz;
    if (U_GROUP(ra) != U_GROUP(rb)) return 0;
    dx = ABSDIFF(U_MAPX(ra), U_MAPX(rb));
    dy = ABSDIFF(U_HEIGHT(ra), U_HEIGHT(rb));
    dz = ABSDIFF(U_MAPZ(ra), U_MAPZ(rb));
    if (dx + dz > n || dy > 64) return 0;
    return 1;
}

/* EXP for healing: the amount x 20 (healer classes) or 5, over the target's max HP; at least 1 for a single target
 * (*(ACT_F4C + 6) == 1) healed by any amount. Characters only */
ORIG(0x06081F0C) void x013_heal_exp(void)
{
    s32 cls = U_CLASS(s3_unit_record(ACT_ATTACKER)), mult, q;
    u8 *t;
    if (!x013_is_character(ACT_ATTACKER)) return;
    mult = x013_is_healer_class(cls) ? 20 : 5;
    t = s3_unit_record(ACT_TARGET);
    q = (s16)s1st_div(ACT_AMOUNT * mult, U_MAXHP(t));
    if (*(s16 *)(ACT_F4C + 6) == 1 && ACT_AMOUNT > 0 && q == 0) ACT_EXP = 1;
    ACT_EXP += q;
}

/* EXP +1 or -1 at 1 in 16 each when the target's HP changed (snapshot against record), then within 1..49;
 * characters only */
ORIG(0x0608212C) void x013_exp_jitter(void)
{
    s16 *e;
    if (!x013_is_character(ACT_ATTACKER)) return;
    e = (s16 *)(SNAP + x013_snap_find(ACT_TARGET) * 24 + 2);
    if (*e == U_HP(s3_unit_record(ACT_TARGET))) return;
    if (s1st_random(16) == 1) ACT_EXP++;
    else if (s1st_random(16) == 1) ACT_EXP--;
    if (ACT_EXP > 49) ACT_EXP = 49;
    if (ACT_EXP <= 0) ACT_EXP = 1;
}

/* ---- batch 13 ---------------------------------------------------------------------------------------------- */

/* a stacking status on the target: its snapshot value (entry byte `b`) + 3, or 4 at spell level 0, within 0..5,
 * written back; command `cmd` (target, value), 36 (target), message `msg` */
#define STATUS_STACK(b, cmd, msg) do {                                        \
        s32 n_ = ACT_LEVEL ? 3 : 4;                                           \
        n_ += ((s8 *)SNAP)[x013_snap_find(ACT_TARGET) * 24 + (b)];            \
        if (n_ > 5) n_ = 5;                                                   \
        if (n_ < 0) n_ = 0;                                                   \
        ((s8 *)SNAP)[x013_snap_find(ACT_TARGET) * 24 + (b)] = n_;             \
        x013_cmd3(cmd, ACT_TARGET, n_);                                       \
        x013_cmd2(36, ACT_TARGET);                                            \
        x013_cmd31(msg);                                                      \
    } while (0)

/* status command 51 (snapshot byte 11), message 0x8E4 */
ORIG(0x06084ED8) void x013_status_51(void)
{
    STATUS_STACK(11, 51, 0x8E4);
}

/* status command 52 (snapshot byte 12), message 0x8E5 */
ORIG(0x06084F74) void x013_status_52(void)
{
    STATUS_STACK(12, 52, 0x8E5);
}

/* EXP for a spell (characters): the number of targets *(ACT_F4C + 6) + 2, 10 above 7, doubled unless the spell
 * row starts with 2; spell 5 as damage (0x06081FA8, then the jitter). None with NO_BONUS once 0x06087EA2 is set */
ORIG(0x060821C8) void x013_spell_exp(void)
{
    s32 n, e;
    if (!x013_is_character(ACT_ATTACKER)) return;
    if (NO_BONUS && ACT_EA2) return;
    if (BEH_NOW == 5) {
        x013_damage_exp();
        x013_exp_jitter();
        return;
    }
    n = *(s16 *)(ACT_F4C + 6);
    e = n > 7 ? 10 : (s16)(n + 2);
    if (*x002_spell(ACT_SPELL) != 2) e = (s16)(e * 2);
    ACT_EXP += e;
}

/* ---- batch 14 ---------------------------------------------------------------------------------------------- */

/* one hit (x: 0 for the first?): the hit roll; on a miss (0x06087EA2) only 0x06083570; else the critical / counter
 * EXP, the damage (0x06082B2C, s16) halved when it applies, the target's snapshot HP down by it, 0x06083570 for x 0,
 * and the target added to the hit list */
ORIG(0x06083934) void x013_attack_hit(s32 x)
{
    s32 n;
    ACT_EA2 = 0;
    x013_hit_roll(x);
    if (ACT_EA2) {
        x013_mark_crit();
        return;
    }
    x013_award_extra();
    ACT_AMOUNT = (s16)x013_damage(x);
    x013_halve_damage();
    x013_snap_hp_add(ACT_TARGET, -ACT_AMOUNT);
    if (!x) x013_mark_crit();
    n = ACT_HITS;
    ACT_HITS = n + 1;
    ((s16 *)0x06087EBA)[n] = ACT_TARGET;
}

/* a lost turn: status +0xA2 at 1 in 2 (message 0x8D4), status +0xA6 (above 0) at 1 in 4 (0x8D5, the later wins):
 * commands 36 (unit), the message, 32; EXP 1, the action cleared (-1, one target) */
ORIG(0x06080E08) void x013_turn_lost(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s32 lost = 0, msg = 0;
    if (r[0xA2] && s1st_random(2) == 1) { lost = 1; msg = 0x8D4; }
    if ((s8)r[0xA6] > 0 && s1st_random(4) == 1) { lost = 1; msg = 0x8D5; }
    if (!lost) return;
    x013_cmd2(36, unit);
    x013_cmd31(msg);
    x013_cmd1(32);
    ACT_EXP = 1;
    *(s16 *)ACT_F4C = -1;
    *(s16 *)(ACT_F4C + 6) = 1;
}

/* the target down: commands 26 (1) and 36 (target); message 0x8C5 for record +0x46 == 1 (not class 118), else 0x8BD
 * unless 0x06087EA5; then 0x0608009C, except for Orb (spell 44) on class 70 (ENGINE_NOTES "Spell damage") */
ORIG(0x060845AC) void x013_target_down(void)
{
    u8 *r = s3_unit_record(ACT_TARGET);
    x013_cmd2(26, 1);
    x013_cmd2(36, ACT_TARGET);
    if (MON_LEGACY(r) != 118 && r[0x46] == 1) {
        x013_cmd31(0x8C5);
        x013_ko(ACT_TARGET);
        return;
    }
    if (BEH_NOW == 44 && MON_LEGACY(r) == 70) return;
    if (!VAR8(0x06087EA5)) x013_cmd31(0x8BD);
    x013_ko(ACT_TARGET);
}

/* ---- batch 15 ---------------------------------------------------------------------------------------------- */

/* a permanent stat raise on the target (stat items?): by 0x06086580's amount, attack at level 0, defence at 1,
 * agility at 2; stats recomputed; commands 2 (0x211), 36 (target, 34, n), message 0x8DB + level. Characters only
 * (an id above 60 sets 0x06087EA2) */
ORIG(0x060865D4) void x013_stat_up(void)
{
    s32 n;
    if ((s32)ACT_TARGET > 60) {
        ACT_EA2 = 1;
        return;
    }
    n = x013_spell_jitter();
    if (ACT_LEVEL == 2) x002_agility_up(ACT_TARGET, n);
    else if (ACT_LEVEL == 1) x002_defence_up(ACT_TARGET, n);
    else x002_attack_up(ACT_TARGET, n);
    x002_recompute(ACT_TARGET);
    x013_cmd2(2, 0x211);
    x013_cmd4(36, ACT_TARGET, 34, n);
    x013_cmd31(ACT_LEVEL + 0x8DB);
}

/* a hit modifier from half b's height above a's: -20 above 45, -15 from 36, -10 from 26, -5 from 16, 0 from -19,
 * 5 from -29, 0 at -30, 10 below; 0 for a unit with itself */
ORIG(0x06081928) s32 x013_height_hit(s32 a, s32 b)
{
    u8 *rb;
    s32 h;
    if (a == b) return 0;
    rb = s3_unit_record(b);
    h = (U_HEIGHT(rb) - U_HEIGHT(s3_unit_record(a))) / 2;
    if (h > 45) return -20;
    if (h >= 36) return -15;
    if (h >= 26) return -10;
    if (h >= 16) return -5;
    if (h >= -19) return 0;
    if (h >= -29) return 5;
    if (h >= -30) return 0;
    return 10;
}

/* the HP-change messages of spells: 23 (commands 2 (0x20F), 41 (target, amount), 36 (target, 34, amount), message
 * 0x8C8 by command 30); 17, 18, 22, 51, 70 (40 (target, amount), 36, message 0x8C7) */
ORIG(0x0608495C) void x013_hp_message(void)
{
    s32 sp = BEH_NOW;
    if (sp == 23) {
        x013_cmd2(2, 0x20F);
        x013_cmd3(41, ACT_TARGET, ACT_AMOUNT);
        x013_cmd4(36, ACT_TARGET, 34, ACT_AMOUNT);
        x013_cmd30(0x8C8);
        return;
    }
    if (sp == 22 || (u16)(sp - 17) <= 1 || sp == 70 || sp == 51) {
        x013_cmd3(40, ACT_TARGET, ACT_AMOUNT);
        x013_cmd4(36, ACT_TARGET, 34, ACT_AMOUNT);
        x013_cmd30(0x8C7);
    }
}

/* ---- batch 16 ---------------------------------------------------------------------------------------------- */

/* max HP (level 0: command 42 (target, n), message 0x8E0) or max MP (level 1: X002 export 58, message 0x8E1) raised
 * by 0x06086580's amount, with commands 2 (0x211) and 36 (target, 34, n); characters only (an id above 60 sets
 * 0x06087EA2) */
ORIG(0x06086768) void x013_max_up(void)
{
    s32 n = x013_spell_jitter(), t = ACT_TARGET;
    if (t > 60) {
        ACT_EA2 = 1;
        return;
    }
    if (ACT_LEVEL == 1) {
        x002_max_mp_up(t, n);
        x013_cmd2(2, 0x211);
        x013_cmd4(36, ACT_TARGET, 34, n);
        x013_cmd31(0x8E1);
        return;
    }
    if (ACT_LEVEL == 0) {
        x013_cmd3(42, t, n);
        x013_cmd2(2, 0x211);
        x013_cmd4(36, ACT_TARGET, 34, n);
        x013_cmd31(0x8E0);
    }
}

#if OPT_FIX_COUNTER_ITEMS
/* (10 Dec 2026, aud2; the owner, D17 "A)") a monster that falls to poison at its own turn's end gives up its items as a kill does
 * (x013_ko), but no character killed it: the drop list's entry is the force leader's tag (0x7F00 + id), so X007's
 * x007_items_receive (which runs after this turn end, x007 0x0605BF1C) hands the items to the leader, a full bag's to the
 * deals (HQ), as for the Ruins gift. Same roll as x013_ko's for an ordinary monster (the drop rate of its +0x4C, no
 * killer's support bonus), all of a container's items (+0x4C 14). The list (X002's *0x0602A360, s16, 0-ended; its first
 * word -1 when this action made none) is appended to. Characters are not changed */
#define GS_LEADER (*(u8 *)(MEM32(0x0602A054) + 0x100))      /* the game state: the force leader's id */
static void x013_poison_drop(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s16 *l = *(s16 **)0x0602A360;
    s32 n = 0, k, item;
    if (x013_is_character(unit)) return;
    if (*l != -1)
        while (*l) l++;
    if (U_4C(r) == 14) {
        for (k = 0; k <= 3; k++) {
            item = *(s16 *)(r + 0x30) & ITEM_ID_MASK;
            if (!item) continue;
            if (!n) *l++ = 0x7F00 + GS_LEADER;
            *l++ = item;
            n++;
            x002_item_remove(unit, 0);
        }
    } else {
        item = *(s16 *)(r + 0x4A);
        if (item == -1 || item == 0) return;
        if (s1st_random(((s16 *)0x06086A12)[U_4C(r)])) return;
        *l++ = 0x7F00 + GS_LEADER;
        *l++ = item;
        n++;
        x002_item_remove(unit, 0);
    }
    if (n) *l = 0;
}
#endif

/* poison at the turn's end (record +0xA3 above 0): 15 or 30 % of max HP (0x0608168C), message 0x919; at 0 HP message
 * 0x918 and a KO's friendship loss (outside a combat scene) */
ORIG(0x060810B8) void x013_poison_tick(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s32 d;
    if ((s8)r[0xA3] <= 0) return;
    d = x013_status_damage(unit);
    if (!d) return;
    x003_text_param(unit, 1);
    x003_text_param(d, 5);
    x003_say(0x919, 0xA0, 0x98, 1);
#if OPT_FIX_POISON_FLOOR
    x002_hp_add_export(unit, -d);                       /* the PD's: kept at 0 */
#else
    U_HP(r) -= d;
#endif
    if (U_HP(r) > 0) return;
    x003_text_param(unit, 1);
    x003_text_param(d, 5);
    x003_say(0x918, 0xA0, 0x98, 1);
    x013_ko_friendship(unit, 0);
#if OPT_FIX_COUNTER_ITEMS
    if (r[0x97]) x013_poison_drop(unit);                /* (+0x97 0: the player's side, a friendly guest) */
#endif
}

/* ---- batch 17 ---------------------------------------------------------------------------------------------- */

/* Cure (status commands 51-64 write record +0x9B on): at level 0 poison (+0xA3, command 59 with 0, message 0x8FE)
 * and +0xA2 (command 58, 0x8FD); 0x06087EA2 set when there was neither. Higher levels through 0x06084B74, which
 * takes the record (0x06087EA2 set when it returns 0) */
ORIG(0x060851B8) void x013_cure(void)
{
    s32 ok = 1;
    if (ACT_LEVEL) {
        if ((s16)x013_cure_more(s3_unit_record(ACT_TARGET)) == 0) ACT_EA2 = 1;
        return;
    }
    if (s3_unit_record(ACT_TARGET)[0xA3]) {
        x013_cmd3(59, ACT_TARGET, 0);
        x013_cmd2(36, ACT_TARGET);
        x013_cmd31(0x8FE);
        ok = 0;
    }
    if (s3_unit_record(ACT_TARGET)[0xA2]) {
        x013_cmd3(58, ACT_TARGET, 0);
        x013_cmd2(36, ACT_TARGET);
        x013_cmd31(0x8FD);
        ok = 0;
    }
    ACT_EA2 = ok;
}

/* the damage of an instant-death effect `id` on the target: its whole HP when a death roll (0x060828E8) succeeds,
 * one roll for the ids in list 0x06087128, two for those in 0x06087140; id 13 the whole HP and id 17 all but 1 when
 * the target's snapshot HP is above `limit`; else 0 */
ORIG(0x06082920) s32 x013_death_damage(s32 id, s32 limit)
{
    u8 *r = s3_unit_record(ACT_TARGET);
    s32 i = x013_snap_find(ACT_TARGET), n, j;
    if (x013_in_list(id, (const u8 *)0x06087128)) n = 1;
    else if (x013_in_list(id, (const u8 *)0x06087140)) n = 2;
    else {
        if (*(s16 *)(SNAP + i * 24 + 2) > limit) {
            if (id == 13) return U_HP(r);
            if (id == 17) return (s16)(U_HP(r) - 1);
        }
        return 0;
    }
    for (j = 0; j < n; j++)
        if ((s16)x013_luck_roll()) return U_HP(r);
    return 0;
}

/* ---- batch 18 ---------------------------------------------------------------------------------------------- */

/* a unit down (any unit; 0x060845AC is the target's): when its snapshot HP is 0 or less, command 36 (unit) and
 * message 0x8C5 for record +0x46 == 1 (not class 118), else 0x8BD or, with 0x06087EA6 (the attacker) / 0x06087EA5
 * (others) set, 0x8C4; then 0x0608009C in any case */
ORIG(0x060834A4) void x013_unit_down(s32 unit)
{
    s32 f = unit == ACT_ATTACKER ? VAR8(0x06087EA6) : VAR8(0x06087EA5);
    if (*(s16 *)(SNAP + x013_snap_find(unit) * 24 + 2) <= 0) {
        if (MON_LEGACY(s3_unit_record(unit)) != 118 && s3_unit_record(unit)[0x46] == 1) {
            x013_cmd2(36, unit);
            x013_cmd31(0x8C5);
        } else if (!f) {
            x013_cmd2(36, unit);
            x013_cmd31(0x8BD);
        } else {
            x013_cmd2(36, unit);
            x013_cmd31(0x8C4);
        }
    }
    x013_ko(unit);
}

/* weapon-skill EXP (0x06087E90 points) for the attacker, or after a counter for the target, characters only: in a
 * base class (0-31) at most what takes the skill to 150, none at 999 or more; X002 export 54 adds them */
ORIG(0x06080A8C) void x013_weapon_exp(void)
{
    u8 *skill, *r;
    s32 u;
    if (x013_is_character(ACT_ATTACKER)) {
        skill = x002_weapon_skill(ACT_ATTACKER);
        r = s3_unit_record(ACT_ATTACKER);
        u = ACT_ATTACKER;
    } else if (ACT_COUNTER && x013_is_character(ACT_TARGET)) {
        skill = x002_weapon_skill(ACT_TARGET);
        r = s3_unit_record(ACT_TARGET);
        u = ACT_TARGET;
    } else {
        return;
    }
    if (!skill) return;
    if (CLS_LE31(U_CLASS(r))) {
        s32 lim = 150 - *(u16 *)(skill + 2);
        if (ACT_E90 > lim) ACT_E90 = lim;
    }
    if (*(u16 *)(skill + 2) > 999) ACT_E90 = 0;
    x002_skill_add(u, ACT_E90);
}

/* ---- batch 19 ---------------------------------------------------------------------------------------------- */

/* a status by the target's luck row (*0x06087264, 2 bytes per luck level: chance, amount): with x 0 or a chance of
 * 0 a roll of 1-100 above the chance resists (0x06087EA2 set); else 0x06087EA2 cleared. Unless resisted (and, when
 * `need`, with an amount), the snapshot stack (entry byte `b`) + the amount within 0..5 as command `cmd` (target,
 * value), 36 (target) and message `msg` */
#define STATUS_LUCK(x, b, cmd, msg, need) do {                                  \
        const s8 *row_ = (const s8 *)MEM32(0x06087264) + x013_luck_level() * 2; \
        s32 c_ = row_[0], a_ = row_[1], v_;                                     \
        if ((x) == 0 || c_ == 0) {                                              \
            if ((s16)(s1st_random(100) + 1) > c_) ACT_EA2 = 1;                  \
        } else {                                                                \
            ACT_EA2 = 0;                                                        \
        }                                                                       \
        if (ACT_EA2 || ((need) && !a_)) return;                                 \
        v_ = ((s8 *)SNAP)[x013_snap_find(ACT_TARGET) * 24 + (b)] + a_;          \
        if (v_ > 5) v_ = 5;                                                     \
        if (v_ < 0) v_ = 0;                                                     \
        x013_cmd3(cmd, ACT_TARGET, v_);                                         \
        x013_cmd2(36, ACT_TARGET);                                              \
        x013_cmd31(msg);                                                        \
    } while (0)

/* status command 54 (snapshot byte 14), message 0x8E8; nothing with an amount of 0 */
ORIG(0x060855D0) void x013_status_54(s32 x)
{
    STATUS_LUCK(x, 14, 54, 0x8E8, 1);
}

/* status command 60 (snapshot byte 20), message 0x8EE */
ORIG(0x060856A0) void x013_status_60(s32 x)
{
    STATUS_LUCK(x, 20, 60, 0x8EE, 0);
}

/* ---- batch 20 ---------------------------------------------------------------------------------------------- */

#define SNAP_B(i, b) (((s8 *)SNAP)[(i) * 24 + (b)])

/* status command 53 (snapshot byte 13): a positive value is cleared (command 53 with 0, message 0x8F7); otherwise
 * it goes down by 4, within -5..5 (message 0x8E7) */
ORIG(0x06084E00) void x013_status_53(void)
{
    s32 n;
    if (SNAP_B(x013_snap_find(ACT_TARGET), 13) > 0) {
        SNAP_B(x013_snap_find(ACT_TARGET), 13) = 0;
        x013_cmd3(53, ACT_TARGET, 0);
        x013_cmd2(36, ACT_TARGET);
        x013_cmd31(0x8F7);
        return;
    }
    n = (s8)(SNAP_B(x013_snap_find(ACT_TARGET), 13) - 4);
    if (n > 5) n = 5;
    if (n < -5) n = -5;
    SNAP_B(x013_snap_find(ACT_TARGET), 13) = n;
    x013_cmd3(53, ACT_TARGET, n);
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8E7);
}

/* status command 57 (snapshot byte 17) by the target's row of the second luck table (*0x06087260: chance, amount):
 * with x 0 a roll of 1-100 above the chance resists, else 0x06087EA2 is cleared; a unit without MP (max MP 0)
 * always resists; with a positive amount the stack + amount within 0..5, message 0x8EB */
ORIG(0x0608576C) void x013_status_57(s32 x)
{
    const s8 *row = (const s8 *)MEM32(0x06087260) + x013_luck_level() * 2;
    s32 c = row[0], a = row[1], v;
    if (x == 0) {
        if ((s16)(s1st_random(100) + 1) > c) ACT_EA2 = 1;
    } else {
        ACT_EA2 = 0;
    }
    if (U_MAXMP(s3_unit_record(ACT_TARGET)) == 0) ACT_EA2 = 1;
    if (ACT_EA2 || a <= 0) return;
    v = SNAP_B(x013_snap_find(ACT_TARGET), 17) + a;
    if (v > 5) v = 5;
    if (v < 0) v = 0;
    x013_cmd3(57, ACT_TARGET, v);
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8EB);
}

/* ---- batch 21 ---------------------------------------------------------------------------------------------- */

/* status command 53 the other way (see 0x06084E00): a negative value is cleared (command 53 with 0, message 0x8F8);
 * otherwise it goes up by 3, 4 at spell level 0, within -5..5 (message 0x8E6) */
ORIG(0x06084D1C) void x013_status_53_up(void)
{
    s32 n;
    if (SNAP_B(x013_snap_find(ACT_TARGET), 13) < 0) {
        SNAP_B(x013_snap_find(ACT_TARGET), 13) = 0;
        x013_cmd3(53, ACT_TARGET, 0);
        x013_cmd2(36, ACT_TARGET);
        x013_cmd31(0x8F8);
        return;
    }
    n = ACT_LEVEL ? 3 : 4;
    n += SNAP_B(x013_snap_find(ACT_TARGET), 13);
    if (n > 5) n = 5;
    if (n < -5) n = -5;
    SNAP_B(x013_snap_find(ACT_TARGET), 13) = n;
    x013_cmd3(53, ACT_TARGET, n);
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8E6);
}

/* base move (level 0, record +0x17) or luck (level 1, +0x18) raised by the level's byte 3 (spell row +7 + 4 level),
 * the total at most 9 (X002 exports 62, 63), stats recomputed; commands 2 (0x211), 36 (target, 34, n), message
 * 0x8DE + level. Characters only, and not at 9 already (else 0x06087EA2) */
ORIG(0x0608667C) void x013_move_luck_up(void)
{
    u8 *r = s3_unit_record(ACT_TARGET);
    s32 n, cur;
    if ((s32)ACT_TARGET > 60) {
        ACT_EA2 = 1;
        return;
    }
    n = x002_spell(ACT_SPELL)[ACT_LEVEL * 4 + 7];
    cur = ACT_LEVEL ? r[0x18] : r[0x17];
    if (cur >= 9) {
        ACT_EA2 = 1;
        return;
    }
    if (cur + n > 9) n = 9 - cur;
    if (ACT_LEVEL) x002_luck_up(ACT_TARGET, n);
    else x002_move_up(ACT_TARGET, n);
    x002_recompute(ACT_TARGET);
    x013_cmd2(2, 0x211);
    x013_cmd4(36, ACT_TARGET, 34, n);
    x013_cmd31(ACT_LEVEL + 0x8DE);
}

/* ---- batch 22 ---------------------------------------------------------------------------------------------- */

/* points (0x06087E90) for damage dealt: by the attacker's level (+10 per promotion: class above 31, above 63, sic:
 * S1/S2's boundary; option FIX_EXP_TIERS: 20 more above 71, S3's) minus the target's, + 2, within 0..7, a value from
 * 650, 550, 500, 440, 390, 330, 280, 160; the damage x that over the target's max HP, + the value again when the
 * target is down */
ORIG(0x06082268) void x013_damage_points(void)
{
    s32 t[9], lv, d, f, x;
    u8 *ra = s3_unit_record(ACT_ATTACKER), *rt = s3_unit_record(ACT_TARGET);
    t[0] = 650; t[1] = 550; t[2] = 500; t[3] = 440; t[4] = 390; t[5] = 330; t[6] = 280; t[7] = 160; t[8] = 0;
    lv = ra[0x13];
    if (CLS_GT31(U_CLASS(ra))) lv = (s16)(lv + 10);
    if (OPT(FIX_EXP_TIERS)) {
        if (CLS_GT71(U_CLASS(ra))) lv = (s16)(lv + 20);
    } else if (U_CLASS(ra) > 63)
        lv = (s16)(lv + 10);
    d = (s16)(lv - rt[0x13] + 2);
    if (d < 0) d = 0;
    if (d > 7) d = 7;
    f = t[d];
    x = (s16)s1st_div(ACT_AMOUNT * f, U_MAXHP(rt));
    if (U_HP(rt) == 0) x = (s16)(x + f);
    ACT_E90 += x;
}

/* 0x06087E90 / 100 rounded away from 0, within 1..5 (as 0x0608243C, which takes 1..3), unless 0x06087EA2 is set */
ORIG(0x06082358) void x013_e90_hundreds5(void)
{
    s32 v, n;
    if (ACT_EA2) return;
    v = ACT_E90;
    n = v / 100 + (v % 100 != 0);
    ACT_E90 = n > 5 ? 5 : n;
    if (ACT_E90 <= 0) ACT_E90 = 1;
}

/* points (0x06087E90) for a healer class's healing: the amount x 400 over the target's max HP (nothing after
 * 0x06087EA2) */
ORIG(0x060823C4) void x013_heal_points(void)
{
#if !X013_DEAD_EMPTY                           /* dead code (nothing reaches it): empty for room with X013_DEAD_EMPTY */
    s32 cls = U_CLASS(s3_unit_record(ACT_ATTACKER));
    if (ACT_EA2) return;
    if (!x013_is_healer_class(cls)) return;
    ACT_E90 += s1st_div(ACT_AMOUNT * 400, U_MAXHP(s3_unit_record(ACT_TARGET)));
#endif
}

/* ---- batch 23 ---------------------------------------------------------------------------------------------- */

/* the spells of kind "other" (0x06083D7C's dispatch; SF3X hooks it as spell_other): for each target (skipping
 * units with record +0x45 bit 1) spell 26 raises a stat, 27 move or luck, 28 max HP or MP, 29 a level, 21 and 25
 * nothing; then message 0x8D1 when it had no effect (0x06087EA2), else the target goes on the hit list */
ORIG(0x0608687C) void x013_spell_other(void)
{
    s32 i, sp, n;
    for (i = 0; i < *(s16 *)(ACT_F4C + 6); i = (s16)(i + 1)) {
        x013_next_target(i);
        if (s3_unit_record(ACT_TARGET)[0x45] & 2) continue;
        sp = BEH_NOW;
        if (sp == 26) x013_stat_up();
        else if (sp == 27) x013_move_luck_up();
        else if (sp == 28) x013_max_up();
        else if (sp == 29) x013_level_up();
        else if (sp == 21 || sp == 25) x013_no_effect();
        if (ACT_EA2) {
            x013_cmd2(36, ACT_TARGET);
            x013_cmd31(0x8D1);
            continue;
        }
        n = ACT_HITS;
        ACT_HITS = n + 1;
        ((s16 *)0x06087EBA)[n] = ACT_TARGET;
    }
}

/* ---- batch 24 ---------------------------------------------------------------------------------------------- */

/* the specials a unit has ready of the kinds in `mask` (table 0x06086D18, 4 bytes a special, byte 0 its kinds) into
 * out (unless 0): a character's from its weapon type's three (record +0x38 + 3 x the slot), as many as its weapon-skill
 * level, a monster's four (+0x38..+0x3B), then the one at +0xAE; returns how many */
ORIG(0x060839D4) s32 x013_specials(s32 unit, s32 mask, s32 *out)
{
    u8 *r = s3_unit_record(unit);
    s32 t[14], base, n, k, c = 0, sp;
    if (unit > 59) {
        base = 0;
        n = 4;
    } else {
        base = (s16)(x002_weapon_slot(unit) * 3);
        n = x002_weapon_skill(unit)[1];
    }
    for (k = 0; k <= n; k++) {                      /* the last one: +0xAE */
#if OPT_EXTENDED_SPECIALS                           /* the full id, its kinds from its row (X003's helpers, registry_specials.h) */
        sp = SPEC_FULL(unit, r, k < n ? base + k : SPEC_K_WEAPON);
        if (sp && (SPEC_ROW(sp)[0] & mask)) t[c++] = sp;
#else
        sp = k < n ? r[0x38 + base + k] : r[0xAE];
        if (sp && (((const u8 *)0x06086D18)[sp * 4] & mask)) t[c++] = sp;
#endif
    }
    if (out)
        for (k = 0; k < c; k++) out[k] = t[k];
    return c;
}

/* ---- batch 25 ---------------------------------------------------------------------------------------------- */

/* debug prints of the target's +0x9A (twice), class and +0x9A high nibble; with that nibble 15 (and, with flag 0x129,
 * a 20-frame wait) the specials of `list` (n of them) that are in the zero-ended list 0x060871C8 are taken out;
 * returns how many are left (n when the nibble isn't 15) */
ORIG(0x06082624) s32 x013_drop_specials(s32 *list, s32 n)
{
    s32 i, k = 0;
    s1st_debug_value((s8)U_BARRIER(s3_unit_record(ACT_TARGET)), 15, 15);
    s1st_debug_number((s8)U_BARRIER(s3_unit_record(ACT_TARGET)), 15, 16);
    s1st_debug_number(U_CLASS(s3_unit_record(ACT_TARGET)), 15, 13);
    s1st_debug_number(x013_9A_high(ACT_TARGET), 15, 18);
    if (x013_9A_high(ACT_TARGET) != 15) return n;
    if (x002_flag(0x129)) s1st_wait_frames(20);
    for (i = 0; i < n; i++)                         /* (the original copies the list first: same result) */
        if (!x013_in_list(list[i], (const u8 *)0x060871C8)) list[k++] = list[i];
    return k;
}

/* the special a critical (mode 1, into 0x06087EB4) or a counter (mode 2, 0x06087EB6) is shown with: with 0x06087F40
 * set and that roll made, 0x06087F44 / 0x06087F46; else one of the attacker's ready specials of that kind
 * (0x060839D4, less those 0x06082624 takes out), the later ones likelier (of 2: 40, 60 %; of 3: 30, 30, 40 %; of 4:
 * 20, 20, 25, 35 %); with none (or more than 4) 1 for a critical, 15 when berserk (record +0xA8), and 2 for a
 * counter */
ORIG(0x06082710) void x013_pick_special(s32 mode)
{
    s32 t[14], n = x013_specials(ACT_ATTACKER, mode, t), roll, v;
    if (DEBUG_ONLY(VAR8(0x06087F40))) {
        if (mode == 1 && ACT_CRIT) { VAR16S(0x06087EB4) = VAR16S(0x06087F44); return; }
        if (mode == 2 && ACT_COUNTER) { VAR16S(0x06087EB6) = VAR16S(0x06087F46); return; }
    }
    if (s3_unit_record(ACT_ATTACKER)[0xA8] && mode == 1 && n == 0) {
        VAR16S(0x06087EB4) = 15;
        return;
    }
    n = x013_drop_specials(t, n);
    roll = s1st_random(100);
    if (n == 1) v = t[0];
    else if (n == 2) v = roll > 59 ? t[0] : t[1];
    else if (n == 3) v = roll <= 39 ? t[2] : roll <= 69 ? t[1] : t[0];
    else if (n == 4) v = roll <= 34 ? t[3] : roll <= 59 ? t[2] : roll <= 79 ? t[1] : t[0];
    else if (mode != 1) v = 2;
    else v = s3_unit_record(ACT_ATTACKER)[0xA8] ? 15 : 1;
    if (mode == 1) VAR16S(0x06087EB4) = v;
    else VAR16S(0x06087EB6) = v;
}

/* ---- batch 26 ---------------------------------------------------------------------------------------------- */

/* a class list a kind 5-8 equipment bonus counts against (zero-ended) */
#define BONUS_LIST(k) ((const u8 *)((k) == 5 ? 0x06086C98 : (k) == 6 ? 0x06086CB8 : (k) == 7 ? 0x06086CDC : 0x06086CF8))

/* the best bonus a's equipment has against b, from the two equipped items' {kind, value} pairs (item bytes 10-13,
 * 0x060816E0): kind 1, 2, 3 counts against a unit whose items have a pair of kind 3, 1, 2, kind 4 against movement
 * types 5 and 6 (fliers), kinds 5-8 against a monster (id above 127) whose class is in BONUS_LIST; 0 for none, -1
 * when either has no record (no switch conversion: GCC would make BONUS_LIST a table in .rodata) */
__attribute__((optimize("no-tree-switch-conversion")))
ORIG(0x06081754) s32 x013_equip_bonus(s32 a, s32 b)
{
    u8 ea[8], eb[8], *rb;
#if !OPT_WIDE_MONSTER_IDS
    const u8 *l;
#endif
    s32 best = 0, i, j, k, hit;
    if (!s3_unit_record(a)) return -1;
    rb = s3_unit_record(b);
    if (!rb) return -1;
    x013_equip_bytes(a, ea);
    x013_equip_bytes(b, eb);
#if OPT_WIDE_MONSTER_IDS
    /* OPT_WIDE_MONSTER_IDS: the categories of kinds 5-8 (bit k - 5) read once: a monster's look row (phase 5: no 0-ended lists),
     * for a type without one the lists; 0 for a character, which no kind 5-8 counts against (the helpers: below) */
    s32 cats = 0;
    if (b > 127 && (cats = x013_look_cats(rb)) < 0)
        for (cats = 0, j = 8; j >= 5; j--) cats = cats << 1 | x013_cat_listed(rb, BONUS_LIST(j));
#endif
    for (i = 0; i <= 3; i++) {
        k = ea[i * 2];
        if (!k) continue;
        hit = 0;
        if (k <= 3) {
            for (j = 0; j <= 3; j++)
                if (eb[j * 2] == (k == 1 ? 3 : k - 1)) hit = 1;
        } else if (k == 4) {
            hit = (u8)(rb[0x51] - 5) <= 1;
#if OPT_WIDE_MONSTER_IDS
        } else if (k <= 8) {                    /* (cats is 0 for a character) */
            for (hit = cats; k > 5; k--) hit >>= 1;
            hit &= 1;
#else
        } else if (b > 127 && k <= 8) {
            for (l = BONUS_LIST(k); *l; l++)
                if (*l == MON_ID(rb)) { hit = 1; break; }
#endif
        }
        if (hit && ea[i * 2 + 1] > best) best = ea[i * 2 + 1];
    }
    return best;
}

#if OPT_WIDE_MONSTER_IDS
/* OPT_WIDE_MONSTER_IDS, x013_equip_bonus's two helpers (HELPER: not original functions; the packed build has no room for the look
 * inside x013_equip_bonus, whose slot holds x013_snow_tex too with SNOW_FREEZE). The creature category bits of a monster record's
 * base type from the battle's look row (bit k - 5 for kind k, 5-8), -1 for a type without a row: in the dead tail of
 * x013_friend_end's slot (its C ends at 0x06080A1C). That tail is in X013's first 4 KB, which holds combat data during a combat
 * scene; x013_equip_bonus's callers (the action's critical, damage and counter rolls, X007's target cursor) run on the battle map,
 * as x013_friend_end does, after the game has loaded X013 again */
HELPER(0x06080A1C)
__attribute__((noinline, noclone))
ORIG(0x06080A1C) s32 x013_look_cats(const u8 *r)
{
    const MonLook *l = mon_look_row(MON_ID(r));
    return l ? l->cats : -1;
}

/* whether a monster record's id is in a zero-ended class list (BONUS_LIST), as x013_equip_bonus reads them for a type without a
 * look row: in the dead tail of x013_attack_script's slot (its C ends at 0x06083408) */
HELPER(0x06083408)
__attribute__((noinline, noclone))
ORIG(0x06083408) s32 x013_cat_listed(const u8 *r, const u8 *l)
{
    for (; *l; l++)
        if (*l == MON_ID(r)) return 1;
    return 0;
}
#endif

/* an attack's critical roll (ACT_CRIT): always when the attacker is berserk (record +0xA8); never on a target with
 * record +0x46 == 1, or by an enemy without a critical special; else a roll under a chance by its number of ready
 * critical specials (0x060871DC: 3, 20, 30, 40, 50 %, at most 4) + its record +0xAA, +20 when its equipment has a
 * bonus against the target, -20 the other way round, + its support of type 2, - the target's of type 8, at most 100 */
ORIG(0x06082CE4) void x013_crit_roll(void)
{
    s32 t[16], n, c;
    if (!s3_unit_record(ACT_ATTACKER)[0xA8]) {
        if (s3_unit_record(ACT_TARGET)[0x46] == 1 && !(OPT(BARREL_SPECIALS) && MON_ID(s3_unit_record(ACT_TARGET)) == 0x5F))
            return;                                 /* (options.h BARREL_SPECIALS: a barrel, 0x5F, may take one) */
        n = (s16)x013_specials(ACT_ATTACKER, 1, t);
        if (x013_team(ACT_ATTACKER) == 1 && n == 0) return;
        if (n > 4) n = 4;
        c = ((const s8 *)0x060871DC)[n] + (s8)s3_unit_record(ACT_ATTACKER)[0xAA];
        if (x013_equip_bonus(ACT_ATTACKER, ACT_TARGET)) c += 20;
        if (x013_equip_bonus(ACT_TARGET, ACT_ATTACKER)) c -= 20;
        c += x013_support_bonus(ACT_ATTACKER, 2);
        c -= x013_support_bonus(ACT_TARGET, 8);
        if (c > 100) c = 100;
        if (s1st_random(100) >= c) return;
    }
    ACT_CRIT = 1;
}

/* ---- batch 27 ---------------------------------------------------------------------------------------------- */

/* export 1: an attack's base damage: the attacker's attack (+0x85) + its support of type 1, less the target's defence
 * and its supports of types 7 and 14, at least 0, x (10 - land effect / 15) / 10 (the battle file's slot 38 for the
 * target's terrain), at least 1, + the attacker's equipment bonus against the target (kept in 0x06087EAB too). The
 * height modifier (0x06081928) is worked out and not used */
ORIG(0x06081E0C) s32 x013_attack_damage(s32 a, s32 b)
{
    u8 *rb = s3_unit_record(b);
    s32 at = s3_unit_record(a)[0x85], df, m, bonus, d;
    at += x013_support_bonus(a, 1);
    x013_height_hit(a, b);
    df = U_DEFENSE(rb);
    df += x013_support_bonus(b, 7);
    df += x013_support_bonus(b, 14);
    m = 10 - (s16)((s16)battle_land_effect((s16)b, (s16)x012_terrain(0x060B6000, U_MAPX(rb), U_MAPZ(rb))) / 15);
    bonus = x013_equip_bonus(a, b);
    VAR8(0x06087EAB) = bonus;
    d = at - df;
    if (d < 0) d = 0;
    d = d * m / 10;
    if (d <= 0) d = 1;
    return d + bonus;
}

/* a special's damage (x 0: the critical's special 0x06087EB4, else the counter's 0x06087EB6), from its row of
 * 0x06086D18 (4 signed bytes): byte 1 100: byte 3 less the target's resistance to element byte 2 (+ its support of
 * type 11, within -100..100), in percent; else a value peaked at byte 2 between bytes 1 and 3 (two rolls of 0-7: up
 * to 7 from byte 1 toward byte 2, above that from byte 2 toward byte 3); then + 30 % of the target's defence for the
 * specials of list 0x060871C0 (0x0608288C) */
ORIG(0x060829F0) s32 x013_special_damage(s32 x)
{
    s32 id = x ? VAR16S(0x06087EB6) : VAR16S(0x06087EB4);
#if OPT_EXTENDED_SPECIALS
    const s8 *t = SPEC_ROW(id);                     /* past 255: the specials block's row */
#else
    const s8 *t = (const s8 *)0x06086D18 + id * 4;
#endif
    s32 lo = t[1], mid = t[2], hi = t[3], v, r;
    if (lo == 100) {
        r = U_RESIST(s3_unit_record(ACT_TARGET), mid);
        r = (s16)(r + x013_support_bonus(ACT_TARGET, 11));
        RF_ADD_RESIST(r, ACT_TARGET, mid);
        WX_ADD_RESIST(r, mid);
        if (r > 100) r = 100;
        if (r < -100) r = -100;
        v = (s16)(100 - r) * hi / 100;
    } else {
        r = s1st_random(8);
        r = (s8)(r + s1st_random(8));
        if (r > 7) v = (hi - mid) * (r - 7) / 7 + mid;
        else v = (mid - lo) * r / 7 + lo;
    }
    return (s16)((s16)v + x013_defence_pierce(id));
}

/* a heal's amount (ACT_AMOUNT): the spell's power (export 2) +- up to 15 % of it (two rolls), or in full for power
 * 0xFF (max HP; max MP for spell 23); then at most what the target is missing: HP for spells 17, 18, 22, 43, 51, 70,
 * MP for 23, and 0 for any other spell (ENGINE_NOTES "Spell effects keyed by id") */
__attribute__((optimize("no-bit-tests")))
ORIG(0x06084804) void x013_heal_amount(void)
{
    u8 *r = s3_unit_record(ACT_TARGET);
    s32 p = x013_spell_power(ACT_SPELL, ACT_LEVEL, ACT_ATTACKER, ACT_TARGET), cap = 0, sp, a;
    BEH_DECL
    if (p == 0xFF) {
        if (BEH == 23) ACT_AMOUNT = U_MAXMP(r);
        else ACT_AMOUNT = U_MAXHP(r);
    } else {
        a = s1st_random(p * 15);
        ACT_AMOUNT = p + a / 100 - s1st_random(p * 15) / 100;
    }
    sp = BEH;
    if (sp == 23) cap = U_MAXMP(r) - U_MP(r);
    else if (sp == 22 || (u16)(sp - 17) <= 1 || sp == 70 || sp == 43 || sp == 51) cap = U_MAXHP(r) - U_HP(r);
    if (ACT_AMOUNT > cap) ACT_AMOUNT = cap;
}

/* the healing spells (0x06083D7C's dispatch for spell row byte 1 == 2; SF3X hooks it): for each target (skipping
 * units with record +0x45 bit 1) the amount; message 0x8D1 when it is 0, else the target on the hit list and the
 * HP-change messages; the healing EXP each time. With anyone healed the EXP is kept within 10..20 for a healer class
 * (and 0x06087E90 in hundreds, 1..3), else within 1..5 (0x06087E90 cleared) */
ORIG(0x06084A38) void x013_spell_heal(void)
{
    s32 i, n;
    for (i = 0; i < *(s16 *)(ACT_F4C + 6); i = (s16)(i + 1)) {
        x013_next_target(i);
        if (s3_unit_record(ACT_TARGET)[0x45] & 2) continue;
        x013_heal_amount();
        ACT_EA2 = 0;
        x013_mark_no_damage();
        if (ACT_EA2) {
            x013_say_8D1b();
        } else {
            n = ACT_HITS;
            ACT_HITS = n + 1;
            ((s16 *)0x06087EBA)[n] = ACT_TARGET;
            x013_hp_message();
        }
        x013_heal_exp();
    }
    if (!ACT_HITS) return;
    if (x013_is_healer_class(WIDE_SEL(CLASSES, (s8)U_CLASS(s3_unit_record(ACT_ATTACKER)), U_CLASS(s3_unit_record(ACT_ATTACKER))))) {
        if (ACT_EXP <= 9) ACT_EXP = 10;
        if (ACT_EXP > 20) ACT_EXP = 20;
        x013_e90_hundreds();
    } else {
        if (ACT_EXP <= 0) ACT_EXP = 1;
        if (ACT_EXP > 5) ACT_EXP = 5;
        ACT_E90 = 0;
    }
}

/* the status spells (0x06083D7C's dispatch for spell row byte 1 == 1; SF3X hooks it): for each target (skipping
 * units with record +0x45 bit 1) the spell's effect by id: 5, 19, 58 their own (0x06085280, 0x06085010,
 * 0x06085850), 7 / 8 status 53 up / down, 10 and 11 statuses 51, 52, 12 status 57, 13 0x06085458, 14 status 54, 15
 * status 60 (those four with 0), 20 and 24 Cure, 42 status 63 (0x06085D88); then message 0x8D1 when it had no
 * effect (0x06087EA2), else the target on the hit list; at the end the spell's EXP and 0x06087E90 */
__attribute__((optimize("no-jump-tables")))
ORIG(0x06085A18) void x013_spell_status(void)
{
    s32 i, sp, n;
    for (i = 0; i < *(s16 *)(ACT_F4C + 6); i = (s16)(i + 1)) {
        x013_next_target(i);
        if (s3_unit_record(ACT_TARGET)[0x45] & 2) continue;
        sp = BEH_NOW;
        if (sp == 5) x013_spell5_fx();
        else if (sp == 7) x013_status_53_up();
        else if (sp == 8) x013_status_53();
        else if (sp == 10) x013_status_51();
        else if (sp == 11) x013_status_52();
        else if (sp == 12) x013_status_57(0);
        else if (sp == 13) x013_confuse(0);
        else if (sp == 14) x013_status_54(0);
        else if (sp == 15) x013_status_60(0);
        else if (sp == 19) x013_spell19_fx();
        else if (sp == 20 || sp == 24) x013_cure();
        else if (sp == 42) x013_say_8F2();
        else if (sp == 58) x013_spell58_fx();
#if BANK_PD_COMBAT
        else if (sp == 76) x013_status_59(1);           /* the PD's case for Poison Blow (PD 0x06085980) */
#endif
        if (ACT_EA2) {
            x013_cmd2(36, ACT_TARGET);
            x013_cmd31(0x8D1);
            continue;
        }
        n = ACT_HITS;
        ACT_HITS = n + 1;
        ((s16 *)0x06087EBA)[n] = ACT_TARGET;
    }
    x013_spell_exp();
    x013_set_E90();
}

/* ---- batch 28: an attack's rolls ---------------------------------------------------------------------------- */

/* the counter roll (ACT_COUNTER; ENGINE_NOTES "The counter roll"): none when the target's record +0x46 is 1, it has
 * no weapon, both are on the party's side, after a critical or a sure hit, when it can't reach the attacker (X012
 * export 21) or the attacker's +0x4C is 14, or (off the party's side) it has no counter special; else a roll under
 * a chance by its number of counter specials (0x060871E4: 3, 20, 30, 40, 50 %, at most 4) + its +0xAB, +20 when its
 * equipment has a bonus against the attacker, -20 the other way round, +20 with a counter support (type 10), at
 * most 100. Debug: 0x06087F40 set and 0x06087F41 3 or 4 counter at once (after a frame), 0x06087F46 always */
ORIG(0x06082DDC) void x013_counter_roll(void)
{
    s32 t[16], team, n, c;
#if ATTACK_AREA_B
    if (*(s16 *)(ACT_F4C + 10) == -2) {                  /* a follow-up scene of a weapon's area: only the aimed unit counters (NA5) */
        ACT_COUNTER = 0;
        return;
    }
#endif
    if (DEBUG_ONLY(VAR8(0x06087F40)) && (u8)(VAR8(0x06087F41) - 3) <= 1) {
        ACT_COUNTER = 1;
        s1st_wait_frames(1);
        return;
    }
    ACT_COUNTER = 0;
#if OPT_RESTORED_FRIENDSHIPS
    if (((s16 *)ACT_F4C)[RF_GUARD_MARK_WORD] == RF_GUARD_MARK) return;      /* Guard (X007's x007_rf_guard): the friend only takes the hit, no counter and so no EXP */
#endif
    team = (s16)x013_team(ACT_TARGET);
    if (s3_unit_record(ACT_TARGET)[0x46] == 1) return;
    if (!U_WEAPON(s3_unit_record(ACT_TARGET))) return;
    if (!team && !x013_team(ACT_ATTACKER)) return;
    if (ACT_CRIT || x013_sure_hit()) return;
    if ((s16)x012_reach((s16)ACT_TARGET, (s16)ACT_ATTACKER) == -1) return;
    if (U_4C(s3_unit_record(ACT_ATTACKER)) == 14) return;
    n = (s16)x013_specials(ACT_TARGET, 2, t);
    if (team && !n) return;
    if (n > 4) n = 4;
    c = ((const s8 *)0x060871E4)[n] + (s8)s3_unit_record(ACT_TARGET)[0xAB];
    if (x013_equip_bonus(ACT_TARGET, ACT_ATTACKER)) c += 20;
    if (x013_equip_bonus(ACT_ATTACKER, ACT_TARGET)) c -= 20;
    if (x013_support_bonus(ACT_TARGET, 10)) c += 20;
    if (c > 100) c = 100;
    if (s1st_random(100) < c) ACT_COUNTER = 1;
    if (DEBUG_ONLY(VAR16S(0x06087F46))) ACT_COUNTER = 1;
}

/* 1 in n from a level (1..4) by the table 16, 8, 6, 4 read from the end: 0 for none */
#define ONE_IN(lv, a, b, c, d) ((lv) == 4 ? (d) : (lv) == 3 ? (c) : (lv) == 2 ? (b) : (lv) == 1 ? (a) : 0)

/* an attack's hit roll (x 0 the attack, else the counter: the roles swapped); a miss sets 0x06087EA2. No miss on a
 * target with record +0x46 == 1, a defender asleep (+0x9E) or paralysed (+0xA2), after a critical or a counter.
 * An attacker with +0xA0 or +0x9F misses at 75 %; a defender of movement type 6 makes a non-flier miss at 25 % (and
 * nothing else is rolled); else a miss at 1 in 32, and at 1 in 16, 8, 6, 4 by a character defender's dodge support
 * (type 9) level 1-4, and at 1 in 16, 8, 6 when the defender stands 1-3 height classes above (0x060819D4).
 * Debug: 0x06087F41 2 or 4 makes one miss */
__attribute__((optimize("no-tree-switch-conversion")))
ORIG(0x06082F64) void x013_hit_roll(s32 x)
{
    u8 *ra, *rd;
    s32 att, def, n;
    if (DEBUG_ONLY(VAR8(0x06087F41) == 2 || VAR8(0x06087F41) == 4)) {
        ACT_EA2 = 1;
        VAR8(0x06087F41) = 0;
        return;
    }
    if (s3_unit_record(ACT_TARGET)[0x46] == 1) return;
    if (x) { att = ACT_TARGET; def = ACT_ATTACKER; }
    else { att = ACT_ATTACKER; def = ACT_TARGET; }
    ra = s3_unit_record(att);
    rd = s3_unit_record(def);
    if (rd[0x9E] || rd[0xA2] || ACT_CRIT || ACT_COUNTER) return;
    if (ra[0xA0] || ra[0x9F]) {
        if (s1st_random(100) <= 74) ACT_EA2 = 1;
        return;
    }
    if (U_MOVETYPE(rd) == 6) {
        if ((u8)(ra[0x51] - 5) > 1 && s1st_random(100) <= 24) ACT_EA2 = 1;
        return;
    }
    if (x013_is_character(def)) {
        n = x013_best_partner(def, 9);
        n = ONE_IN(n, 16, 8, 6, 4);
        if (n && s1st_random(n) == 0) ACT_EA2 = 1;
    }
    n = x013_height_class(att, def);
    n = ONE_IN(n, 16, 8, 6, 0);
    if (n && s1st_random(n) == 0) ACT_EA2 = 1;
    if (s1st_random(32) == 0) ACT_EA2 = 1;
}

/* a hit's damage (x 0 the attack, else the counter): export 1's base damage, when a special other than 2 is shown
 * at least a tenth of the target's max HP (that at most 10); +- up to 15 % (two rolls); + the special's damage
 * (0x060829F0). The target's barrier: 2 halves it, 3 leaves 1 HP, 7 makes it 0 and 6 makes it 1 (the special's
 * damage and death then 0). The special's instant death (0x06082920) takes the HP instead, setting 0x06087EA5 /
 * 0x06087EA6 (attack / counter) unless it is special 17. Kept for the scene: the special's damage (0x06087EAC /
 * EAD), the damage (0x06087EB0 / EB2) and the equipment bonus (0x06087EAB into EAE / EAF) */
ORIG(0x06082B2C) s32 x013_damage(s32 x)
{
    u8 *rt = s3_unit_record(ACT_TARGET);
    s32 b = x013_barrier(ACT_TARGET), sid, cap, d, sd, r, a, death;
    sid = x ? VAR16S(0x06087EB6) : VAR16S(0x06087EB4);
    cap = (s16)(U_MAXHP(rt) / 10);
    if (cap > 10) cap = 10;
    d = (s16)x013_attack_damage(ACT_ATTACKER, ACT_TARGET);
    if (sid && sid != 2 && d < cap) d = cap;
    sd = (s16)x013_special_damage(x);
    r = d * 15 / 100;
    a = s1st_random(r);
    d = (s16)(d + a - s1st_random(r));
    d = (s16)(d + sd);
    death = x013_death_damage(sid, d);
    if (b == 2) d = (s16)(d / 2);
    if (d >= U_HP(rt) - 1 && b == 3) d = (s16)(U_HP(rt) - 1);
    if (b == 7) { sd = 0; death = 0; d = 0; }
    if (b == 6) { d = 1; sd = 0; death = 0; }
    if (death) {
        d = (s16)death;
        if (sid != 17) VAR8(x ? 0x06087EA6 : 0x06087EA5) = 1;
    }
    if (!x) {
        VAR8(0x06087EAC) = sd;
        VAR16S(0x06087EB0) = d;
        VAR8(0x06087EAE) = VAR8(0x06087EAB);
    } else {
        VAR8(0x06087EAD) = sd;
        VAR16S(0x06087EB2) = d;
        VAR8(0x06087EAF) = VAR8(0x06087EAB);
    }
    return d;
}

/* ---- batch 29: an attack ------------------------------------------------------------------------------------- */

/* X014 (the combat scenes, resident in battle) */
#define x014_miss_kind     CALLF(0x060883C0, s32, (s32))        /* export 80: the kind of a unit's miss message (0-2) */
#define X014_FX_WORD       (*(s16 *)MEM32(0x06088588))          /* the special effect X014 shows (through its pointer) */
#define X014_MISS          (*(u8 *)MEM32(0x06088504))           /* X014's miss flag (through its pointer) */

/* EXP for damage (characters; none when the target's snapshot HP is still its record's: no damage): by the
 * attacker's level (+10 for a class above 31, +20 more above 71) less the target's (likewise for a character), + 2,
 * within 0..7, a value from 50, 40, 30, 20, 15, 10, 5, 0; the damage x that over the target's max HP, + the value
 * again when the target is down; 5 for a target with record +0x46 == 1 */
ORIG(0x06081FA8) void x013_damage_exp(void)
{
    u8 *ra = s3_unit_record(ACT_ATTACKER), *rt = s3_unit_record(ACT_TARGET);
    s16 t[8];
    s32 la, lt, d, v, x;
    t[0] = 50; t[1] = 40; t[2] = 30; t[3] = 20; t[4] = 15; t[5] = 10; t[6] = 5; t[7] = 0;
    if (!x013_is_character(ACT_ATTACKER)) return;
    if (SNAP_HP(x013_snap_find(ACT_TARGET)) == U_HP(s3_unit_record(ACT_TARGET))) return;
    la = ra[0x13];
    lt = rt[0x13];
    if (CLS_GT31(U_CLASS(ra))) la = (s16)(la + 10);
    if (CLS_GT71(U_CLASS(ra))) la = (s16)(la + 20);
    if ((s32)ACT_TARGET <= 59) {
        if (CLS_GT31(U_CLASS(rt))) lt = (s16)(lt + 10);
        if (CLS_GT71(U_CLASS(rt))) lt = (s16)(lt + 20);
    }
    d = (s16)(la - lt + 2);
    if (d < 0) d = 0;
    if (d > 7) d = 7;
    v = t[d];
    x = (s16)s1st_div(ACT_AMOUNT * v, U_MAXHP(rt));
    if (!SNAP_HP(x013_snap_find(ACT_TARGET))) x = (s16)(x + v);
    if (s3_unit_record(ACT_TARGET)[0x46] == 1) x = 5;
    ACT_EXP += x;
}

/* an attack's commands in the combat script: the specials shown on both sides (0x06083AAC), the critical special's
 * effect code (0x06087E7E, and X014's unless -1), X014's miss flag cleared. Damage to the target (or its barrier 7):
 * command 27 (damage, counter damage, special) and the messages 0x8BE about each side hurt (the target's unless
 * 0x06087EA5); a special of list 0x0608711C hurts the attacker too (its special damage: 0x8D7, command 40); then
 * the after-hit call. No damage: a counter's command 27 and messages (0x8A3 about the target, 0x8BE about the
 * attacker), else a miss (X014's flag set, command 27 with zeros, message 0x8D6 for 0x06087F50 == 96, else 0x8CF +
 * X014 export 80's kind for the target, 2 as 0), without the after-hit call. Then command 32 */
ORIG(0x06083204) void x013_attack_script(void)
{
    s32 b = x013_barrier(ACT_TARGET), fx, k;
    x013_special_side(ACT_ATTACKER, VAR16S(0x06087EB4), 0);
    x013_special_side(ACT_TARGET, VAR16S(0x06087EB6), 1);
    fx = x013_special_fx((u16)VAR16S(0x06087EB4));
    VAR16S(0x06087E7E) = fx;
    if ((s16)fx != -1) X014_FX_WORD = fx;
    X014_MISS = 0;
    if (b != 7 && !VAR16S(0x06087EB0)) {
        if (VAR16S(0x06087EB2) > 0) {
            x013_cmd4(27, 0, VAR16S(0x06087EB2), VAR16S(0x06087EB6));
            x013_cmd2(36, ACT_TARGET);
            x013_cmd30(0x8A3);
            x013_cmd4(36, ACT_ATTACKER, 34, VAR16S(0x06087EB2));
            x013_cmd30(0x8BE);
        } else {
            X014_MISS = 1;
            x013_cmd4(27, 0, 0, 0);
            if (VAR16S(0x06087F50) == 96) {
                x013_cmd2(36, ACT_ATTACKER);
                k = 0x8D6;
            } else {
                k = x014_miss_kind(ACT_TARGET);
                x013_cmd2(36, ACT_TARGET);
                if (k == 2) k = 0;
                k += 0x8CF;
            }
            x013_cmd30(k);
        }
    } else {
        if (VAR16S(0x06087EB4) > 0) {
            x013_cmd4(27, VAR16S(0x06087EB0), 0, VAR16S(0x06087EB4));
            if (!VAR8(0x06087EA5)) {
                x013_cmd4(36, ACT_TARGET, 34, VAR16S(0x06087EB0));
                x013_cmd30(0x8BE);
            }
            if (x013_in_list(VAR16S(0x06087EB4), (const u8 *)0x0608711C)) {
                x013_cmd4(36, ACT_ATTACKER, 34, (s8)VAR8(0x06087EAC));
                x013_cmd31(0x8D7);
                x013_cmd3(40, ACT_ATTACKER, (s8)VAR8(0x06087EAC));
            }
        } else if (VAR16S(0x06087EB2) > 0) {
            x013_cmd4(27, VAR16S(0x06087EB0), VAR16S(0x06087EB2), VAR16S(0x06087EB6));
            x013_cmd4(36, ACT_TARGET, 34, VAR16S(0x06087EB0));
            x013_cmd30(0x8BE);
            x013_cmd4(36, ACT_ATTACKER, 34, VAR16S(0x06087EB2));
            x013_cmd30(0x8BE);
        } else {
            x013_cmd4(27, VAR16S(0x06087EB0), 0, 0);
            x013_cmd4(36, ACT_TARGET, 34, VAR16S(0x06087EB0));
            x013_cmd30(0x8BE);
        }
        x013_after_hit();
    }
    x013_cmd1(32);
}

/* option SNOW_FREEZE (the Snow Freeze tweak): the target, a living non-flier (movement types 5 and 6 fly) whose +0xA9 copy
 * in the snapshot is still 0, stands on a cell whose surface tile shows snow or ice. The tile word is read from the block
 * grid (*0x060489AC: 16 x 16 blocks of 4 x 4 tile words, texture in the low byte) at the unit's map cell, and the texture
 * looked up for the battle's map file id (game state +0x1A) in snow_textures.h (data/snow_textures.csv) */

#if SNOW_CODE
/* the option's code is three helpers (HELPER: not original functions), each in the dead tail of another function's slot, as no
 * single tail holds it all and x013_spell_hit and x013_special_status (pinned in the packed build) have no room for it:
 * x013_snow_target 0x060805AC (the tail of x013_snapshot's slot), x013_snow_tex 0x06081870 (x013_equip_bonus's; 0x0608188C with
 * OPT_WIDE_MONSTER_IDS, whose x013_equip_bonus is 308 bytes), x013_snow_freeze 0x06084C5C (x013_cure_more's, after
 * x013_special_thaw's part). (snow7, 17 Dec 2026) With Changing Weather's code in the cartridge code block (weather.h WX_CART) the cell
 * part of x013_snow_target and all of x013_snow_tex are the block's wx_snow_cell: X013 keeps the snapshot's tests and the call */
/* (the condition spelled out, not weather.h's WX_CART: the PC's switch rewrite reads the names of a module's conditionals) */
#if defined(PLATFORM_PC) || !(OPT_CHANGING_WEATHER && OPT_CART_CODE)
#if OPT_WIDE_MONSTER_IDS
HELPER(0x0608188C)
__attribute__((noinline, noclone, optimize("no-bit-tests")))
ORIG(0x0608188C) s32 x013_snow_tex(s32 map, s32 t)
#else
HELPER(0x06081870)
__attribute__((noinline, noclone, optimize("no-bit-tests")))
ORIG(0x06081870) s32 x013_snow_tex(s32 map, s32 t)
#endif
{
    /* (SN2 A, snow_ground.h snow_tex_of) on a snow twin (read in snow weather only) a cell counts when its texture is at least half
     * snow: the twin's 32-byte list at SNOW_LIST_AT, which its directory entry 31 names (any other entry 31: no list); else
     * snow_textures.h's list */
    return snow_tex_of(map, t);
}
#endif

HELPER(0x060805AC)
__attribute__((noinline, noclone, optimize("no-bit-tests")))
ORIG(0x060805AC) s32 x013_snow_target(u8 *r)
{
#if OPT_CHANGING_WEATHER && OPT_CART_CODE && !defined(PLATFORM_PC)
    /* (snow7) the snapshot's tests here (x013_snap_find is X013's), the cell's in the block: wx_snow_cell (cart_code.c) */
    s32 i = x013_snap_find(ACT_TARGET);
    if (i >= 120 || SNAP_HP(i) <= 0 || SNAP_B(i, 10)) return 0;
    return CART_CALL(wx_snow_cell, s32, (const u8 *))(r);
#else
    u16 *g = (u16 *)MEM32(0x060489AC);
    u32 x = U_MAPX(r), z = U_MAPZ(r);
    s32 i = x013_snap_find(ACT_TARGET);
    if (!g || x > 63 || z > 63 || i >= 120) return 0;      /* 120: the target has no snapshot entry (the next read would be past the table) */
    if ((u32)(U_MOVETYPE(r) - 5) < 2) return 0;
    if (SNAP_HP(i) <= 0 || SNAP_B(i, 10)) return 0;
    return x013_snow_tex(MEMS16(MEM32(0x0602A054) + 0x1A), g[((z >> 2) * 16 + (x >> 2)) * 16 + (z & 3) * 4 + (x & 3)] & 0xFF);
#endif
}
#endif

#if OPT_FIRE_THAW
/* option FIRE_THAW, a helper (not an original function: HELPER, 0x06084C00 lies in the dead tail of x013_cure_more's slot, whose C
 * ends at 0x06084BFC; the packed build has no free part for x013_special_status with the thaw inside it). A fire special (a
 * fixed-damage row of 0x06086D18 whose element, byte 2, is 1) that did damage clears the target's frozen feet (record +0xA9)
 * and shows message 0x904, whether the target stays up or falls. Called from x013_special_status with the special's id */
HELPER(0x06084C00)
ORIG(0x06084C00) void x013_special_thaw(s32 sid)
{
#if OPT_EXTENDED_SPECIALS
    const s8 *t = SPEC_ROW(sid);                    /* past 255: the specials block's row */
    if (VAR16S(0x06087EB0) > 0 && t[1] == 100 && t[2] == 1) {
#else
    if (VAR16S(0x06087EB0) > 0 && ((const s8 *)0x06086D18)[sid * 4 + 1] == 100 &&
        ((const s8 *)0x06086D18)[sid * 4 + 2] == 1) {
#endif
        u8 *rf = s3_unit_record(ACT_TARGET);
        if (rf[0xA9]) {
            rf[0xA9] = 0;
            x013_cmd31(0x904);
        }
    }
}
#endif

#if SNOW_CODE
/* option SNOW_FREEZE, the third helper (HELPER, 0x06084C5C: in the dead tail of x013_cure_more's slot, after x013_special_thaw's slot part;
 * x013_spell_hit and x013_special_status are pinned in the packed build and had no room for the logic). sid < 0: x013_spell_hit's
 * call: an ice spell (element 2 in its row) that did damage (ACT_AMOUNT above 0: a hit through barrier 7 reaches x013_spell_hit with 0) freezes a non-flier standing on snow, as Keppyoudo (68, which already
 * freezes any target) does: command 64, 36 and message 0x8F3 through 0x06085D00. sid >= 0: x013_special_status's call, after the
 * status effects: an ice special (a fixed-damage row of 0x06086D18 with element 2, as x013_special_damage reads it) that did damage
 * freezes a non-flier standing on snow, as the specials of 0x06087150 do (those already froze above) */
HELPER(0x06084C5C)
__attribute__((noinline, noclone, optimize("no-bit-tests")))
ORIG(0x06084C5C) void x013_snow_freeze(s32 sid)
{
    u8 *rt = s3_unit_record(ACT_TARGET);
    if (sid < 0) {
        if (BEH_NOW == 68 || x002_spell(ACT_SPELL)[2] != 2 || ACT_AMOUNT <= 0) return;
#if OPT_EXTENDED_SPECIALS
    } else {
        const s8 *t = SPEC_ROW(sid);                /* past 255: the specials block's row */
        if (x013_in_list(sid, (const u8 *)0x06087150) || VAR16S(0x06087EB0) <= 0 || t[1] != 100 || t[2] != 2)
            return;
    }
#else
    } else if (x013_in_list(sid, (const u8 *)0x06087150) || VAR16S(0x06087EB0) <= 0 ||
               ((const s8 *)0x06086D18)[sid * 4 + 1] != 100 || ((const s8 *)0x06086D18)[sid * 4 + 2] != 2)
        return;
#endif
    if (x013_snow_target(rt)) x013_status_64(1);
}
#endif

/* a special's status effect on the target after an attack (not when the target is down in the snapshot or has
 * barrier 7), by the special's list: 0x06087160 status 53 down, 0x06087158 status 54, 0x06087188 / 0x0608719C
 * Confuse at level 1 / 0, 0x060871AC status 57 (0x06087EA2 cleared after it), 0x0608716C status 58, special 9
 * status 59 (1), 0x060871B4 status 59 (5), 0x06087180 status 60, 0x060871BC status 63, 0x06087150 status 64 (the
 * last three only while the snapshot's byte 20 / 23 / 10 is 0). The specials of 0x0608711C set 0x06087EA7 first */
#if SNOW_CODE
/* with the option the closing call to x013_snow_freeze would be a tail call that copies the epilogue (12 bytes over the 496-byte slot) */
__attribute__((optimize("no-bit-tests,no-optimize-sibling-calls")))
#else
__attribute__((optimize("no-bit-tests")))
#endif
ORIG(0x06083590) void x013_special_status(void)
{
    s32 sid = VAR16S(0x06087EB4);
    if (x013_in_list(sid, (const u8 *)0x0608711C)) VAR8(0x06087EA7) = 1;
    /* option FIRE_THAW: the thaw is x013_special_thaw's (a helper: this function has no room for it in its slot) */
    if (OPT_FIRE_THAW) x013_special_thaw(sid);
    if (!SNAP_HP(x013_snap_find(ACT_TARGET))) return;
    if (x013_barrier(ACT_TARGET) == 7) return;
    if (x013_in_list(sid, (const u8 *)0x06087160)) x013_status_53();
    else if (x013_in_list(sid, (const u8 *)0x06087158)) x013_status_54(1);
    else if (x013_in_list(sid, (const u8 *)0x06087188)) { ACT_LEVEL = 1; x013_confuse(1); }
    else if (x013_in_list(sid, (const u8 *)0x0608719C)) { ACT_LEVEL = 0; x013_confuse(1); }
    else if (x013_in_list(sid, (const u8 *)0x060871AC)) { x013_status_57(1); ACT_EA2 = 0; }
    else if (x013_in_list(sid, (const u8 *)0x0608716C)) x013_status_58();
    else if (sid == 9) x013_status_59(0);
    else if (x013_in_list(sid, (const u8 *)0x060871B4)) x013_status_59(1);
    else if (x013_in_list(sid, (const u8 *)0x06087180)) {
        if (!SNAP_B(x013_snap_find(ACT_TARGET), 20)) x013_status_60(1);
    } else if (x013_in_list(sid, (const u8 *)0x060871BC)) {
        if (!SNAP_B(x013_snap_find(ACT_TARGET), 23)) x013_say_8F2();
    } else if (x013_in_list(sid, (const u8 *)0x06087150)) {
        if (!SNAP_B(x013_snap_find(ACT_TARGET), 10)) x013_status_64(1);
    }
    /* option SNOW_FREEZE: an ice special that did damage freezes a non-flier standing on snow (x013_snow_freeze's) */
    if (SNOW_ON) x013_snow_freeze(sid);
}

#if ATTACK_AREA_A
/* (ATTACK_AREA, mode A; the user's NA1-NA6, CP4 "B", CP7 of 3 Dec 2026) the other units a weapon's area covers (act +6 the count, +8 the
 * units: X007 worked the list out) are worked out after the aimed unit's whole attack, but the combat scene shows the aimed unit
 * alone: what happens to each other unit is written as a short script of its own (not into the scene's, SCRIPT_PTR pointed at the
 * action's +0x20 on) which X012 plays on the battle map after the scene (x012_area_notes, its damage taken off by x013_area_apply): x013_next_target's {32} {10, unit} {0, 20} {11} {0, 10},
 * then {99, damage} (a hit:
 * "{unit} took {damage} Cleave damage from {attacker}!") or {36, unit} {31, 0x8CF / 0x8D0} (the unit blocks / dodges: its own line,
 * X014's miss kind as the scene's lines choose it), then the unit down's lines (x013_unit_down: {36, unit} {31, message}, a drop's
 * {36} {38} {31}); -1 ends it. The hit is a plain weapon one (the hit roll, the damage, the snapshot HP; no critical, no special, no
 * counter: those are the aimed unit's, put back after). The other units' hits earn no EXP and no weapon skill points (CP9: the aimed
 * unit's alone, in the scene); the gold of a monster they defeat is written into the script's head {97, gold}. A helper (HELPER, in a dead tail) */
HELPER(0x06083BC4)
ORIG(0x06083BC4) s32 x013_area_one(s32 i)
{
    s32 n = ACT_COUNTER, b4 = VAR16S(0x06087EB4);
    x013_next_target(i);
    if (s3_unit_record(ACT_TARGET)[0x45] & 2) return 0;       /* a unit that can't be attacked: nothing */
    ACT_CRIT = 0;                                             /* the critical, the special and the counter are the aimed unit's */
    ACT_COUNTER = 0;
    VAR16S(0x06087EB4) = 0;
    VAR8(0x06087EA5) = 0;
    x013_attack_hit(0);
    ACT_COUNTER = n;
    VAR16S(0x06087EB4) = b4;
    if (ACT_EA2) {
        x013_cmd1(98);                                        /* CP4 "B": its own line, blocks or dodges (X007 chooses it) */
        return 0;
    }
    x013_cmd2(99, ACT_AMOUNT);
    x013_unit_down(ACT_TARGET);
    return 1;
}

HELPER(0x060805AC)
ORIG(0x060805AC) void x013_area_hits(void)
{
    s32 i, sp = SCRIPT_PTR, e0 = ACT_EXP, p0 = ACT_E90, m0 = ACT_EA2;
    s16 *h = (s16 *)(ACT_F4C + 0x20);
    if (ACT_COUNTER && SNAP_HP(x013_snap_find(*(s16 *)(ACT_F4C + 8))) > 0) return;     /* the aimed unit counters: no Cleave / Pierce effect (CP7) */
    SCRIPT_PTR = ACT_F4C + 0x24;                              /* the side script's first two words are {97, gold} (CP8 B, CP9) */
    h[0] = 97;
    h[1] = 0;                                                 /* their gold: x013_results adds a monster down's here, not to the scene's */
    for (i = 1; i < *(s16 *)(ACT_F4C + 6); i++) x013_area_one(i);
    SCRIPT_PTR = sp;
    ACT_TARGET = *(s16 *)(ACT_F4C + 8);
    ACT_EXP = e0;                                             /* CP9: the other units' hits earn no EXP and no weapon skill points: only the aimed unit's */
    ACT_E90 = p0;
    ACT_EA2 = m0;                                             /* the aimed unit's own miss flag, as its attack left it */
}

/* (CP7) the damage of the other units' hits taken off their HP (X002 export 55, kept within 0..max) from the side script, once the action's
 * results are worked out (x013_results reads the records as they were: "alive before"): the scene shows the aimed unit alone and X014 changes
 * no other unit's HP, so the battle file's hook 7 and the victory tests see them as down as a scene would have left them; x012_area_notes
 * shows the notices on the map. Only a weapon action with more than one unit; the script ends at the -1 X007's x007_area_list left. A
 * helper (HELPER, in the dead tail of x013_equip_bonus's slot, after x013_snow_tex's) */
HELPER(0x060818C0)
ORIG(0x060818C0) void x013_area_apply(void)
{
    s16 *p = (s16 *)(ACT_F4C + 0x20);
    s32 un = -1, c;
    if (*(s16 *)ACT_F4C || *(s16 *)(ACT_F4C + 6) < 2) return;
    while ((c = *p++) != -1) {
        if (c == 10) un = *p++;
        else if (c == 99) x002_hp_add_export(un, -*p++);
        else if (c == 0 || c == 31 || c == 36 || c == 38) p++;
        else if (c == 97) p++;
    }
}
#endif

#if ATTACK_AREA_B
/* (ATTACK_AREA, mode B; the user's NA2 "B": one combat scene per unit hit) X007 runs a scene for each unit the weapon's area covers, the
 * aimed unit's first and then each other unit's as a follow-up: the action's second target slot (+10) is -2 for a follow-up (-1 for the first
 * scene; the list holds one unit and X013 reads nothing past its count). Every scene is X013's own whole attack (x013_attack: the unit's
 * own critical and weapon special, CP3 "B"), the aimed unit's alone with a counter (NA5: x013_counter_roll gives none in a follow-up) and no
 * new lost-turn roll (x013_action). EXP and weapon-skill points are held to what mode A gives (NA6: added, within the action's 49 and 5):
 * action +12 holds what the scenes before gave (EXP in its low byte, points in its high), x013_b_cap cuts this scene's to what is left and
 * writes the new total. A helper (HELPER, in a dead tail) */
HELPER(0x060805AC)
ORIG(0x060805AC) void x013_b_cap(void)
{
    s16 *a = (s16 *)ACT_F4C;
    s32 e = 0, p = 0;
    if (a[5] == -2) {
        e = a[6] & 0xFF;
        p = (u16)a[6] >> 8;
        if (ACT_EXP > 49 - e) ACT_EXP = 49 - e;
        if (ACT_E90 > 5 - p) ACT_E90 = 5 - p;
    }
    a[6] = (e + ACT_EXP) | (p + ACT_E90) << 8;
}
#endif

/* an attack by `unit` on the action's first target (*(ACT_F4C + 8)). A target that can't be attacked (record +0x45
 * bit 1): command 27 with zeros (0x06087F50 = 48). Else the critical and counter rolls, the hit (0x06083934), EXP
 * for the damage and its jitter, and, unless missed, the damage points; a counter (the target still standing) with
 * the roles swapped, EXP and points for a character; then the script, the special's status effect, each side down
 * at 0 HP, and at 1 in 4 (0x06083198) a quarter of the damage back to the attacker (message 0x8C1). No tail calls:
 * each copied the epilogue, and the slot is 436 bytes */
__attribute__((optimize("no-optimize-sibling-calls")))
ORIG(0x06083780) void x013_attack(s32 unit)
{
    ACT_CRIT = 0;
    ACT_ATTACKER = unit;
    ACT_TARGET = *(s16 *)(ACT_F4C + 8);
    if (s3_unit_record(ACT_TARGET)[0x45] & 2) {
        VAR16S(0x06087F50) = 48;
        x013_cmd4(27, 0, 0, 0);
        return;
    }
    x013_crit_roll();
    x013_counter_roll();
    x013_attack_hit(0);
    x013_damage_exp();
    x013_exp_jitter();
    if (!ACT_EA2) {
        x013_damage_points();
        x013_e90_hundreds5();
    }
    if (SNAP_HP(x013_snap_find(ACT_TARGET)) > 0 && ACT_COUNTER) {
        ACT_TARGET = unit;
        ACT_ATTACKER = *(s16 *)(ACT_F4C + 8);
        x013_attack_hit(1);
        if (x013_is_character(ACT_ATTACKER)) {
            x013_damage_exp();
            x013_exp_jitter();
            x013_damage_points();
            x013_e90_hundreds5();
        }
    }
    ACT_ATTACKER = unit;
    ACT_TARGET = *(s16 *)(ACT_F4C + 8);
    x013_attack_script();
    ACT_EA4 = 0;
    x013_special_status();
    x013_unit_down(ACT_ATTACKER);
    x013_unit_down(ACT_TARGET);
    if (x013_roll_quarter()) {
        ACT_AMOUNT = ACT_AMOUNT / 4;
        SNAP_HP(x013_snap_find(ACT_ATTACKER)) -= ACT_AMOUNT;
        x013_say_8C1();
        ACT_EA4 = 0;
        x013_unit_down(ACT_ATTACKER);
    }
}

/* ---- batch 30 ---------------------------------------------------------------------------------------------- */

/* the special a side shows (0x06083204: the critical's on side 0, the counter's on side 1): where the attacker's
 * specials hold it, returned: its position in a weapon's three (the 12 slots from record +0x38: 0-2), 3 for +0xAE, else
 * -1 (always for ids 0-2); and the scene's code for it into 0x06087F50 (side 0) or 0x06087E7C (side 1): 0x80, 0x90,
 * 0xA0, 0xF0 by that; with none 96 when the target's class is 86, 106 or 164 (option FIX_BOSS_RULES: an enemy's) and
 * flag 0x135 is set, when 0x06087F48 is set or when X012 export 21 (attacker, target) is above 1, else 112 for special
 * 2 and 48. The first argument isn't read. Debug: with 0x06087F40 and flag 0x128 the counter's and the critical's
 * specials become 0x06087F46 / 0x06087F44 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x06083AAC) s32 x013_special_side(s32 unused, s32 sp, s32 side)
{
    u8 *ra = s3_unit_record(ACT_ATTACKER), *rt = s3_unit_record(ACT_TARGET);
    s16 *dst;
    s32 k = -1, i, c;
    if (DEBUG_ONLY(VAR8(0x06087F40))) {
        if (x002_flag(0x128) && ACT_COUNTER) VAR16S(0x06087EB6) = sp = VAR16S(0x06087F46);
        if (x002_flag(0x128) && ACT_CRIT) VAR16S(0x06087EB4) = sp = VAR16S(0x06087F44);
    }
    dst = side == 1 ? (s16 *)0x06087E7C : (s16 *)0x06087F50;
    if (sp > 2) {
#if OPT_EXTENDED_SPECIALS                           /* the full ids (X003's helper): the twelve, then the weapon's */
        for (i = 0; i <= SPEC_K_WEAPON; i++)
            if (SPEC_FULL(ACT_ATTACKER, ra, i) == sp) { k = i == SPEC_K_WEAPON ? 3 : i % 3; break; }
#else
        for (i = 0; i <= 11; i++)
            if (ra[0x38 + i] == sp) { k = i % 3; break; }
        if (k == -1 && ra[0xAE] == sp) k = 3;
#endif
    }
    if (k == 0) *dst = 0x80;
    else if (k == 1) *dst = 0x90;
    else if (k == 2) *dst = 0xA0;
    else if (k == 3) *dst = 0xF0;
    else {
        c = U_CLASS(rt);
        if ((!OPT_FIX_BOSS_RULES || (ACT_TARGET & 0x80)) && (c == 86 || c == 106 || c == 164))
            *dst = x002_flag(0x135) ? 96 : 48;
        else if (DEBUG_ONLY(VAR16S(0x06087F48))) *dst = 96;
        else if ((s16)x012_reach((s16)ACT_ATTACKER, (s16)ACT_TARGET) > 1) *dst = 96;
        else *dst = sp == 2 ? 112 : 48;
    }
    return k;
}

/* ---- batch 31 ---------------------------------------------------------------------------------------------- */

/* a luck table's {chance, amount} row for a luck level: *0x0608725C (row 0), *0x06087264 (row 2) */
#define LUCK_ROW(row, ll) ((const s8 *)MEM32(0x0608725C + (row) * 4) + (ll) * 2)

/* the Confuse family's "level 2" test: == 1, or with OPT_PD_CONFUSE_LEVELS above 0 (levels 3-4 as level 2) */
#define CONFUSE_L2 (OPT_PD_CONFUSE_LEVELS ? ACT_LEVEL > 0 : ACT_LEVEL == 1)

/* the Confuse family (spell 13; specials through 0x06083590): by the target's luck level in the table of the cast
 * level (*0x06087264 at level 1, else *0x0608725C): with x 0 or a chance of 0, a roll of 1-100 above the chance
 * resists (0x06087EA2). A resisted level-1 cast with an amount still works as level 0 (the level is set to 0) when
 * the roll is under level 0's chance. Then the snapshot stack (byte 15 at level 1, else 16) + the amount, within 0..5,
 * as command 55 / 56 (target, value), 36 (target) and message 0x8E9 / 0x8EA (SF3X build 52 makes the level test
 * "above 0" for levels 3-4: option PD_CONFUSE_LEVELS) */
ORIG(0x06085458) void x013_confuse(s32 x)
{
    s32 roll = 0, ll, row, c, a, v;
    ACT_EA2 = 0;
    ll = x013_luck_level();
    row = CONFUSE_L2 ? 2 : 0;
    c = LUCK_ROW(row, ll)[0];
    a = LUCK_ROW(row, ll)[1];
    if (x == 0 || c == 0) {
        roll = s1st_random(100) + 1;
        if (roll > c) ACT_EA2 = 1;
    }
    if (ACT_EA2 && CONFUSE_L2 && a && roll < LUCK_ROW(0, ll)[0]) {
        ACT_EA2 = 0;
        ACT_LEVEL = 0;
        row = 0;
    }
    if (ACT_EA2) return;
    a = LUCK_ROW(row, ll)[1];
    if (CONFUSE_L2) {
        v = SNAP_B(x013_snap_find(ACT_TARGET), 15) + a;
        if (v > 5) v = 5;
        if (v < 0) v = 0;
        x013_cmd3(55, ACT_TARGET, v);
        x013_cmd2(36, ACT_TARGET);
        x013_cmd31(0x8E9);
    } else {
        v = SNAP_B(x013_snap_find(ACT_TARGET), 16) + a;
        if (v > 5) v = 5;
        if (v < 0) v = 0;
        x013_cmd3(56, ACT_TARGET, v);
        x013_cmd2(36, ACT_TARGET);
        x013_cmd31(0x8EA);
    }
}

/* ---- batch 32: the attack spells ----------------------------------------------------------------------------- */

/* a spell's damage to the target (ACT_AMOUNT; ENGINE_NOTES "Spell damage per target"): its power (export 2; x 1.25
 * after a critical) +- up to 15 % (two rolls), divided among the targets for the split spells (0x06083D44). Orb (44)
 * takes a class-70 target's whole HP (giving it barrier 1) and clears a barrier of 1-7 (command 36, message 0x8E3);
 * Shining (9) adds the caster's MP; barrier 2 halves it, 6 makes it 1, 3 leaves 1 HP */
ORIG(0x0608418C) void x013_spell_damage(void)
{
    u8 *rt = s3_unit_record(ACT_TARGET);
    s32 n = *(s16 *)(ACT_F4C + 6), p, r, a, b, hp;
    BEH_DECL
    p = x013_spell_power(ACT_SPELL, ACT_LEVEL, ACT_ATTACKER, ACT_TARGET);
    if (ACT_CRIT) p = p * 125 / 100;
    r = p * 15 / 100;
    a = s1st_random(r);
    ACT_AMOUNT = p + a - s1st_random(r);
    if (x013_split_spell(ACT_SPELL)) ACT_AMOUNT = s1st_div(ACT_AMOUNT, n);
    if (BEH == 44) {
        if (MON_LEGACY(rt) == 70) {
            ACT_AMOUNT = U_HP(rt);
            U_BARRIER(rt) = 1;
        }
        b = (s8)U_BARRIER(rt);
        if ((b & 15) && (b & 15) <= 7) {
            U_BARRIER(rt) = b & 0xF0;
            x013_cmd2(36, ACT_TARGET);
            x013_cmd31(0x8E3);
        }
    }
    if (BEH == 9) ACT_AMOUNT += U_MP(s3_unit_record(ACT_ATTACKER));
    b = x013_barrier(ACT_TARGET);
    if (b == 2) ACT_AMOUNT = ACT_AMOUNT / 2;
    else if (b == 6) ACT_AMOUNT = 1;
    hp = U_HP(rt);
    if (ACT_AMOUNT >= hp && b == 3) ACT_AMOUNT = hp - 1;
}

/* a spell's hit on the target (after its damage; SF3X's spell_hit wraps it): command 33; then Orb (44) on class 70
 * command 23 (0x8C6, 0) only; Drain (16) at level 0 the damage at most the target's HP, commands 23 (0x8D8, damage) and
 * 40 (the caster healed by it), at level 1 at most its MP, commands 28 (0x8DA), 2 (0x20F) and 41 (the caster's MP up by
 * it); else command 23 (0x8BE, damage) and the spell's extra: Keppyoudo (68) status 64 (command 36, message 0x8F3,
 * command 64; option PD_SPELL68_CHECK: through 0x06085D00 with no terrain test), Acid Breath (36) status 53 down, Panic
 * (48) Confuse at level 1, Black Breath (57) at level 0; option FIX_BLAZE_THAW: Blaze (1) clears the target's frozen feet;
 * option FIRE_THAW: any fire spell (element 1) does too; option SNOW_FREEZE: an ice spell freezes a non-flier on snow;
 * option SPELL_PACK (the owner's SPL8 A, 6 Dec 2026): Drain's new level 2 takes HP as level 0, level 3 MP as level 1
 * (OPT_ as an expression: the off build folds to the original compares) */
__attribute__((optimize("no-bit-tests")))
ORIG(0x0608443C) void x013_spell_hit(void)
{
    u8 *rt = s3_unit_record(ACT_TARGET);
    BEH_DECL
    x013_cmd1(33);
    if (BEH == 44 && MON_LEGACY(s3_unit_record(ACT_TARGET)) == 70) {
        x013_cmd3(23, 0x8C6, 0);
        return;
    }
    if (BEH == 16) {
        if (ACT_LEVEL == 0 || (OPT_SPELL_PACK && ACT_LEVEL == 2)) {
            if (ACT_AMOUNT > U_HP(rt)) ACT_AMOUNT = U_HP(rt);
            x013_cmd3(23, 0x8D8, ACT_AMOUNT);
            x013_cmd3(40, ACT_ATTACKER, ACT_AMOUNT);
            return;
        }
        if (ACT_LEVEL == 1 || (OPT_SPELL_PACK && ACT_LEVEL == 3)) {
            if (ACT_AMOUNT > U_MP(rt)) ACT_AMOUNT = U_MP(rt);
            x013_cmd3(28, 0x8DA, ACT_AMOUNT);
            x013_cmd2(2, 0x20F);
            x013_cmd3(41, ACT_ATTACKER, ACT_AMOUNT);
            return;
        }
    }
    x013_cmd3(23, 0x8BE, ACT_AMOUNT);
    if (BEH == 68) {
        if (OPT_PD_SPELL68_CHECK)
            x013_status_64(1);
        else {
            x013_cmd2(36, ACT_TARGET);
            x013_cmd31(0x8F3);
            x013_cmd3(64, ACT_TARGET, 1);
        }
    }
    if (BEH == 36) x013_status_53();
    if (BEH == 48) { ACT_LEVEL = 1; x013_confuse(0); }
    if (BEH == 57) { ACT_LEVEL = 0; x013_confuse(0); }
#if BANK_PD_COMBAT
    if (!OPT(EXTENDED_SPELLS) && ACT_SPELL == 76) x013_status_59(1);   /* the PD's Poison Blow: strong poison after each hit (PD 0x06084560) */
#endif
    if (OPT(EXTENDED_SPELLS)) {
        /* OPT_EXTENDED_SPELLS (phase 4, EXTENDED_SPELLS.md 5): the spell's after-hit status, its level's else its row's, through X013's own
         * status routines: 1 weak and 2 strong poison (status 59), 3 paralysis (58), 4 slow (53), 5 confusion (as Black Breath: level 0),
         * 6 frozen feet (64). The PD's Poison Blow is the row "76: strong poison" */
        s32 af = SPX_AFTER(ACT_SPELL, ACT_LEVEL);
        if (af == 1) x013_status_59(0);
        else if (af == 2) x013_status_59(1);
        else if (af == 3) x013_status_58();
        else if (af == 4) x013_status_53();
        else if (af == 5) { ACT_LEVEL = 0; x013_confuse(0); }
        else if (af == 6) x013_status_64(1);
    }
    /* option FIX_BLAZE_THAW: S1's (0x06084644) and S2's (0x06084808) Blaze (1) thaws frozen feet: a target with +0xA9 set
     * has it cleared (record, at once, no command) and message 0x904 shown (S1's 0x7D7, S2's 0x86B; S3's text bank
     * still has it, "'s frozen feet thaw!", unused). Every level, whatever the damage, a living target or one going down */
    if (OPT_FIX_BLAZE_THAW && BEH == 1 && rt[0xA9]) {
        rt[0xA9] = 0;
        x013_cmd31(0x904);
    }
    /* option FIRE_THAW (the Fire Thaw item): any fire spell (element byte 2 == 1 in its row: Blaze, Inferno, Fire Breath, Acid
     * Breath, Phoenix, Hell Dragon, Penn) clears a target's frozen feet and shows the thaw message, on its own (FIX_BLAZE_THAW
     * above covers Blaze alone; with both on, whichever comes first clears it and the second finds it clear: one message) */
    if (OPT_FIRE_THAW && x002_spell(ACT_SPELL)[2] == 1 && rt[0xA9]) {
        rt[0xA9] = 0;
        x013_cmd31(0x904);
    }
    /* option SNOW_FREEZE: an ice spell that did damage freezes a non-flier standing on snow (x013_snow_freeze's) */
    if (SNOW_ON) x013_snow_freeze(-1);
}

/* the attack spells (0x06083D7C's dispatch for spell row byte 1 == 0; SF3X hooks it): the spell's critical roll;
 * for each target: one that can't be hit (record +0x45 bit 1) gets command 23 (0x8BE, 0); else its damage, none
 * (0x06087EA2) for Drain at level 1 (MP) on a target without MP (a target with MP: no halving, mark or HP change at all), else halved where that applies, marked when 0
 * (unless barrier 7), 0 for barrier 7, taken off the snapshot HP; then message 0x8D1 when it had no effect, else the
 * hit, the hit list and the target down (0x060845AC) or not (0x0608009C, the after-hit call); EXP and points for the
 * damage each time, the EXP jitter and the points in hundreds once anyone was hit. The barrier is also read once
 * before each target's test, for nothing */
ORIG(0x06084650) void x013_spell_attack(void)
{
    s32 i, b, n;
    u8 *r;
    BEH_DECL
    ACT_CRIT = 0;
    x013_roll_crit_spell();
    for (i = 0; i < *(s16 *)(ACT_F4C + 6); i = (s16)(i + 1)) {
        x013_next_target(i);
        r = s3_unit_record(ACT_TARGET);
        x013_barrier(ACT_TARGET);
        if (r[0x45] & 2) {
            x013_cmd3(23, 0x8BE, 0);
            continue;
        }
        x013_spell_damage();
        if (BEH == 16 && (ACT_LEVEL == 1 || (OPT_SPELL_PACK && ACT_LEVEL == 3))) {
            /* Drain's MP level: a target with MP skips the rest (the disc's 0x060846CC branches over the halving, the
             * mark and the snapshot HP change: nothing is taken off its HP); one without has no effect (7 Dec 2026: the
             * else used to bind to the whole test, so the MP drain halved, marked and took HP off the snapshot) */
            if (!U_MP(r)) {
                ACT_EA2 = 1;
                ACT_AMOUNT = 0;
            }
        } else {
            x013_halve_damage();
            b = x013_barrier(ACT_TARGET);
            ACT_EA2 = 0;
            x013_mark_no_damage_b();
            if (b == 7) ACT_AMOUNT = 0;
            x013_snap_hp_add(ACT_TARGET, -ACT_AMOUNT);
        }
        if (ACT_EA2) {
            x013_say_8D1();
        } else {
            x013_spell_hit();
            n = ACT_HITS;
            ACT_HITS = n + 1;
            ((s16 *)0x06087EBA)[n] = ACT_TARGET;
            ACT_EA4 = 0;
            x013_mark_if_down();
            if (ACT_EA4) {
                x013_target_down();
            } else {
                x013_ko(ACT_TARGET);
                x013_after_hit();
            }
        }
        x013_damage_exp();
        x013_damage_points();
    }
    if (ACT_HITS) {
        x013_exp_jitter();
        x013_e90_hundreds5();
    }
}

/* ---- batch 33: status-spell effects ------------------------------------------------------------------------- */

/* Cure above level 1 (0x060851B8, with the target's record): every status the record holds is cleared: +0x9E..+0xA4
 * by commands 54-60 with 0 (messages 0x8F9-0x8FF) and +0xA8 by command 63 (message 0x903), each with command 36
 * (the target); returns whether there was any */
ORIG(0x06084B74) s32 x013_cure_more(u8 *r)
{
    s32 any = 0, k;
    for (k = 0; k <= 7; k++) {
        if (!r[k < 7 ? 0x9E + k : 0xA8]) continue;
        any = 1;
        x013_cmd3(k < 7 ? 54 + k : 63, ACT_TARGET, 0);
        x013_cmd2(36, ACT_TARGET);
        x013_cmd31(k < 7 ? 0x8F9 + k : 0x903);
    }
    return any;
}

/* spell 19's effect (regeneration): status command 62 (record +0xA7, the turns) at the snapshot's byte 22 + 4, within
 * 0..5 (command 36, message 0x8F1); record +0xAC (HP a turn) = 5 + two rolls of 0-74 over 100, so 5 (the spell's power
 * is worked out and not used); half of it at once, at most the HP missing in the snapshot (command 40, command 36 with
 * the amount, message 0x8C7) */
ORIG(0x06085010) void x013_spell19_fx(void)
{
    s32 v, a, n, miss, h;
    u8 *rt;
    v = SNAP_B(x013_snap_find(ACT_TARGET), 22) + 4;
    if (v > 5) v = 5;
    if (v < 0) v = 0;
    x013_spell_power(ACT_SPELL, ACT_LEVEL, ACT_ATTACKER, ACT_TARGET);
    a = s1st_random(75);
    n = a / 100 + 5 - s1st_random(75) / 100;
    x013_cmd3(62, ACT_TARGET, v);
    x013_cmd2(36, ACT_TARGET);
    x013_cmd31(0x8F1);
    s3_unit_record(ACT_TARGET)[0xAC] = n;
    rt = s3_unit_record(ACT_TARGET);
    miss = U_MAXHP(rt) - SNAP_HP(x013_snap_find(ACT_TARGET));
    if (!n || !miss) return;
    h = n / 2;
    if (h > miss) h = miss;
    SNAP_HP(x013_snap_find(ACT_TARGET)) += h;
    x013_cmd3(40, ACT_TARGET, h);
    x013_cmd4(36, ACT_TARGET, 34, h);
    x013_cmd30(0x8C7);
}

/* spell 5's effect: a roll of 1-100 by the target's luck level in the death table (*0x06087268) not above the
 * chance takes its whole HP, else the attack formula's damage (0x06081AD8) +- up to 15 %; halved where that applies;
 * barrier 7 makes it 0, 2 halves it, 3 leaves 1 HP; off the snapshot HP. Down: command 23 (0x8C2, damage), command 26
 * (1, 36, target), message 0x8BD, 0x06087EA4 and 0x06087EA5 set; else command 23 (0x8BE, damage) and the after-hit
 * call; then 0x0608009C */
ORIG(0x06085280) void x013_spell5_fx(void)
{
    u8 *rt = s3_unit_record(ACT_TARGET);
    s32 c = ((const s8 *)MEM32(0x06087268))[x013_luck_level() * 2], p, a, b, hp;
    if (s1st_random(100) + 1 > c) {
        p = x013_power_attack(ACT_SPELL, ACT_LEVEL, ACT_ATTACKER, ACT_TARGET);
        a = s1st_random(p * 15);
        ACT_AMOUNT = p + a / 100 - s1st_random(p * 15) / 100;
    } else {
        ACT_AMOUNT = U_HP(rt);
    }
    b = x013_barrier(ACT_TARGET);
    x013_halve_damage();
    if (b == 7) ACT_AMOUNT = 0;
    else if (b == 2) ACT_AMOUNT = ACT_AMOUNT / 2;
    hp = U_HP(rt);
    if (ACT_AMOUNT >= hp && b == 3) ACT_AMOUNT = hp - 1;
    x013_snap_hp_add(ACT_TARGET, -ACT_AMOUNT);
    if (!SNAP_HP(x013_snap_find(ACT_TARGET))) {
        x013_cmd3(23, 0x8C2, ACT_AMOUNT);
        ACT_EA4 = 1;
        x013_cmd4(26, 1, 36, ACT_TARGET);
        x013_cmd31(0x8BD);
        VAR8(0x06087EA5) = 1;
    } else {
        x013_cmd3(23, 0x8BE, ACT_AMOUNT);
        x013_after_hit();
    }
    x013_ko(ACT_TARGET);
}

/* spell 58's effect: on another unit the attack formula's damage +- up to 15 % (command 23 (0x8BE, damage), off the
 * snapshot HP; down: command 26 (1) and nothing more); then (or cast on itself) the stacks of statuses 52 and 53 up
 * (snapshot bytes 12, 13; messages 0x8E5, 0x8E6) */
ORIG(0x06085850) void x013_spell58_fx(void)
{
    s32 p, a;
    if (ACT_ATTACKER != ACT_TARGET) {
        p = x013_power_attack(ACT_SPELL, ACT_LEVEL, ACT_ATTACKER, ACT_TARGET);
        a = s1st_random(p * 15);
        ACT_AMOUNT = p + a / 100 - s1st_random(p * 15) / 100;
        x013_cmd3(23, 0x8BE, ACT_AMOUNT);
        x013_snap_hp_add(ACT_TARGET, -ACT_AMOUNT);
        if (!SNAP_HP(x013_snap_find(ACT_TARGET))) {
            x013_cmd2(26, 1);
            return;
        }
    }
    STATUS_STACK(12, 52, 0x8E5);
    STATUS_STACK(13, 53, 0x8E6);
}

/* ---- batch 34 ---------------------------------------------------------------------------------------------- */

#define DROP_PTR VAR32(0x06087E70)      /* the items given up this action: a write pointer, s16 each */
#define DROP_N   VAR16S(0x06086A10)     /* how many */

/* a unit's items given up when it is hit or down (X046 calls it too), only when the attacker is a character (or, in
 * battle 103 (game state +0x18), of class 181). A container (record +0x4C 14) with items (+0x30, 4 x s16, 9 bits
 * the id): hit but standing (snapshot HP below its HP) its first item, down all of them, each into the list (X002
 * export 46 taking it out); then command 36 (unit) and message 0x8C3, or for class 108 command 38 (the item) and
 * 0x91E; returns 1. Any other unit, down: 0x06087F3C counted; unless the attacker is AI-controlled (+0x96 == 1),
 * something was given up already this action, or it carries nothing (+0x4A 0 or -1): at 1 in
 * 0x06086A12[+0x4C - the attacker's support of type 6] its +0x4A item; commands 36 (the attacker for a unit with
 * +0x46 == 1, else the unit) and 38 (item), message 0x923 / 0x91E. Returns 0 then */
ORIG(0x0608009C) s32 x013_ko(s32 unit)
{
    s32 ret = 0, i = x013_snap_find(unit), k, item = 0;
    u8 *r = s3_unit_record(unit);
    s16 *p;
    s32 gc = 0;
#if OPT_FIX_COUNTER_ITEMS
    s32 atk = ACT_ATTACKER, hp = SNAP_HP(i);
#define KILLER atk
#define HPI hp
#else
#define KILLER ACT_ATTACKER
#define HPI SNAP_HP(i)
#endif
#if GUEST_CONTROL_ANY
    /* (r85 CT1, the owner: "the drop is received by the Guest") a guest a Control Tweak gives to the player drops what it defeats as a
     * force member does: it counts as a character here and its AI flag (+0x96, kept for the turn order) no longer stops the drop.
     * x007_items_receive then gives the items to the acting unit, the guest; a full bag takes the force member's route */
    gc = x007_guest_control(KILLER, s3_unit_record(KILLER));
#endif
    if (!x013_is_character(KILLER) && !gc) {
#if OPT_FIX_COUNTER_ITEMS
        /* the acting unit fell to a counter: the character who countered is the killer; a tag entry names it in the drop list
         * (X007 gives the list's items to it, X022 the Ruins of the Wise gift) */
        if (unit == atk && ACT_COUNTER && HPI <= 0 && x013_is_character(ACT_TARGET)) {
            atk = ACT_TARGET;
            *(s16 *)DROP_PTR = 0x7F00 + atk;
            DROP_PTR += 2;
        } else
#endif
        {
            if (*(s16 *)(MEM32(0x0602A054) + 24) != 103) return 0;
            if (MON_LEGACY(s3_unit_record(KILLER)) != 181) return 0;
        }
    }
    if (U_4C(r) == 14) {
        if (!*(s16 *)(r + 0x30)) return 0;
        if (HPI > 0) {
            if (HPI >= U_HP(r)) return 0;
            p = (s16 *)DROP_PTR;
            DROP_PTR = (u32)(p + 1);
            *p = item = *(s16 *)(r + 0x30) & ITEM_ID_MASK;
            DROP_N++;
            x002_item_remove(unit, 0);
            ret = 1;
        } else {
            VAR16S(0x06087F3C)++;
            for (k = 0; k <= 3; k++) {
                if (!(*(s16 *)(r + 0x30) & ITEM_ID_MASK)) continue;
                p = (s16 *)DROP_PTR;
                DROP_PTR = (u32)(p + 1);
                *p = item = *(s16 *)(r + 0x30) & ITEM_ID_MASK;
                DROP_N++;
                ret = 1;
                x002_item_remove(unit, 0);
            }
            if (!ret) return 0;
        }
        x013_cmd2(36, unit);
        if (MON_LEGACY(r) == 108) {
            x013_cmd2(38, item);
            x013_cmd31(0x91E);
        } else {
            x013_cmd31(0x8C3);
        }
        return ret;
    }
    if (HPI > 0) return 0;
    VAR16S(0x06087F3C)++;
    if (s3_unit_record(KILLER)[0x96] == 1 && !gc) return 0;
    item = *(s16 *)(r + 0x4A);
    if (item == -1 || item == 0) return 0;
    if (DROP_N) return 0;
    if (s1st_random(((s16 *)0x06086A12)[U_4C(r) - x013_support_bonus(KILLER, 6)])) return 0;
    p = (s16 *)DROP_PTR;
    DROP_PTR = (u32)(p + 1);
    *p = *(s16 *)(r + 0x4A);
    DROP_N++;
    x002_item_remove(unit, 0);
    if (s3_unit_record(unit)[0x46] == 1) {
        x013_cmd2(36, KILLER);
        x013_cmd2(38, *(s16 *)(r + 0x4A));
        x013_cmd31(0x923);
    } else {
        x013_cmd2(36, unit);
        x013_cmd2(38, *(s16 *)(r + 0x4A));
        x013_cmd31(0x91E);
    }
    return 0;
#undef HPI
#undef KILLER
}

/* ---- batch 35 ---------------------------------------------------------------------------------------------- */

/* friendship after an action: a healing spell gives the caster +1 point with each unit it healed; any other action,
 * for each enemy hit, +1 (+2 when it went down) with the living unit that hit that enemy last (record +0xAF, which
 * then becomes the attacker); only while their level is below 4, each followed by the Soulmate roll. The characters
 * whose level with the attacker rose go into out as {id, level} pairs, then -1 (just -1 for an attacker above 60).
 * The attacker's record is fetched once for nothing */
ORIG(0x060860EC) void x013_friend_gain(s32 *out)
{
    s32 before[61], after[61], i, j, t, n, sp, k;
    if ((s32)ACT_ATTACKER > 60) {
        *out = -1;
        return;
    }
    x013_friend_levels(ACT_ATTACKER, before);
    s3_unit_record(ACT_ATTACKER);
    k = *(s16 *)ACT_F4C;
    sp = k > 3 || k < 1 ? -1 : ACT_SPELL;
    if (sp != -1 && (x002_spell((s16)sp)[1] & 15) == 2) {
        for (i = 0; i < ACT_HITS; i++) {
            j = ((s16 *)0x06087EBA)[i];
            if (j == 0xFF || x013_friend_level(ACT_ATTACKER, j) > 3) continue;
            x002_friend_add(ACT_ATTACKER, j, 1);
            x013_soulmate_roll(ACT_ATTACKER, j);
        }
    } else {
        for (i = 0; i < ACT_HITS; i++) {
            t = ((s16 *)0x06087EBA)[i];
            if (!x013_team(t)) continue;
            j = s3_unit_record(t)[0xAF];
            s3_unit_record(t)[0xAF] = ACT_ATTACKER;
            if (j == 0xFF) continue;
            n = SNAP_HP(x013_snap_find(t)) ? 1 : 2;
            if (!U_HP(s3_unit_record(j))) continue;
            if (x013_friend_level(ACT_ATTACKER, j) > 3) continue;
            x002_friend_add(ACT_ATTACKER, j, n);
            x013_soulmate_roll(ACT_ATTACKER, j);
        }
    }
    x013_friend_levels(ACT_ATTACKER, after);
    for (i = 0; i <= 59; i++)
        if (after[i] > before[i]) {
            *out++ = i;
            *out++ = after[i];
        }
    *out = -1;
}

/* CART_CODE_TEST (options.h; cart_map.h "the code block", cart_test.h): the cartridge code block's proof at each turn's end.
 * The block's test function (table entry 0: the sum of n bytes) is called on the turn unit's first CART_TEST_BYTES record
 * bytes from three places, CART_TEST_LOOPS calls each, timed by the free-running timer (FRC 0xFFFFFE12, phi / 128 as SGL sets
 * it) with the interrupts masked: the cartridge's cached mirror (0x0242xxxx, the table's address), its cache-through mirror
 * (0x2242xxxx: every fetch over the A-bus) and a copy of the function's first CART_TEST_COPY bytes on the stack (work RAM-H).
 * The log (CART_LOG, the block's header +16): 0 turn ends tested, 1-3 the three sums of the last, 4 turn ends where they
 * differed, 5-7 the ticks summed per place, 8 the stack copy's address, 9 the function's address, 10 turn ends without the
 * block, 11 the last unit. The sums are only logged: no game change. The PC: one plain call, its sum logged */
/* (x13r2, 10 Dec 2026) The body is the code block's own function (cart_test.h cart_turn_test, table entry 10): X013 had no room for its
 * 350 bytes with the Extended Spells, Restored Friendships and Enemy Levelling beside it. What is left here: the call, and the count of
 * the turn ends that found no block */
static inline __attribute__((always_inline)) void x013_cart_test(s32 unit, const u8 *r)
{
    if (CART_CODE_READY()) CART_CALL(cart_turn_test, void, (s32, const u8 *))(unit, r);
#ifndef PLATFORM_PC
    else if (CART_PRESENT()) CART_LOG(10) = CART_LOG(10) + 1;      /* (no cartridge: nothing written to the empty A-bus) */
#endif
}

/* export 4: a unit's turn ends (X007 calls it after the unit's action): HP and MP regeneration, poison; its statuses
 * counted toward 0 (0x06080EAC, each with its wear-off message and recovery row): +0x9B, +0x9C (messages 0x906, 0x907,
 * row 0), +0x9D either way (0x908 down from above, row 0; 0x909 up from below, row 1), +0x9E (0x90A; message 0x91A
 * while still asleep), +0x9F, +0xA0, +0xA1, +0xA4, +0xA8, +0xA9 (0x90B-0x90D, 0x910, 0x914, 0x915, row 1); then its
 * stats recomputed */
ORIG(0x06080F20) void x013_turn_end(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s8 v;
    x013_hp_regen(unit);
    x013_mp_regen(unit);
    x013_poison_tick(unit);
    r[0x9B] = x013_status_tick(unit, (s8)r[0x9B], 51, 0x906, 0);
    r[0x9C] = x013_status_tick(unit, (s8)r[0x9C], 52, 0x907, 0);
    v = r[0x9D];
    if (v > 0) r[0x9D] = x013_status_tick(unit, v, 53, 0x908, 0);
    else if (v < 0) r[0x9D] = x013_status_tick(unit, v, 53, 0x909, 1);
    r[0x9E] = v = x013_status_tick(unit, (s8)r[0x9E], 54, 0x90A, 1);
    if (v > 0) {
        x003_text_param(unit, 1);
        x003_say(0x91A, 0xA0, 0x98, 1);
    }
    r[0x9F] = x013_status_tick(unit, (s8)r[0x9F], 55, 0x90B, 1);
    r[0xA0] = x013_status_tick(unit, (s8)r[0xA0], 56, 0x90C, 1);
    r[0xA1] = x013_status_tick(unit, (s8)r[0xA1], 57, 0x90D, 1);
    r[0xA4] = x013_status_tick(unit, (s8)r[0xA4], 60, 0x910, 1);
    r[0xA8] = x013_status_tick(unit, (s8)r[0xA8], 63, 0x914, 1);
    r[0xA9] = x013_status_tick(unit, (s8)r[0xA9], 64, 0x915, 1);
    x002_recompute(unit);
    if (OPT(CART_CODE_TEST)) x013_cart_test(unit, r);     /* the cartridge code block's test call (cart_test.h) */
}

/* the handler of a spell's kind (spell row byte 1 & 15: 0 attack, 1 status, 2 heal, else other) */
#define SPELL_HANDLER() do {                                                  \
        s32 k_ = x002_spell(ACT_SPELL)[1] & 15;                               \
        if (k_ == 0) x013_spell_attack();                                     \
        else if (k_ == 1) x013_spell_status();                                \
        else if (k_ == 2) x013_spell_heal();                                  \
        else x013_spell_other();                                              \
    } while (0)

/* a spell cast by `unit` (the action: +2 spell, +4 level from 1, +6 targets, +8 the first): Fake Charm (59) becomes a
 * random summon, Blessing (70) on a target of a side other than 0 and 8 becomes 73; the effect code; the MP cost (the
 * level's byte 2; Shining (9) all the caster's MP). Unless 0x06087F40 (debug): too little MP gives message 0x8D2 and
 * nothing more; else command 41 (the cost off), and a silenced caster (record +0xA1, read from the record of the unit
 * whose id is the caster's snapshot index: an S3 slip) message 0x8D3 and nothing more. Then X014's effect word, the
 * cast message, command 22, the handler of the spell's kind (no targets: command 0 (80)) and command 12 */
ORIG(0x06083D7C) void x013_cast(s32 unit)
{
    ACT_ATTACKER = unit;
    ACT_TARGET = *(s16 *)(ACT_F4C + 8);
    ACT_SPELL = *(s16 *)(ACT_F4C + 2);
    ACT_LEVEL = *(s16 *)(ACT_F4C + 4) - 1;
    if (BEH_NOW == 59) ACT_SPELL = x013_random_summon();
    if (BEH_NOW == 70 && U_SIDE(s3_unit_record(ACT_TARGET)) && U_SIDE(s3_unit_record(ACT_TARGET)) != 8)
        ACT_SPELL = 73;
    VAR16S(0x06087E7E) = x013_spell_fx();
    VAR16S(0x06087E88) = x002_spell(ACT_SPELL)[ACT_LEVEL * 4 + 6];
    if (BEH_NOW == 9) VAR16S(0x06087E88) = U_MP(s3_unit_record(ACT_ATTACKER));
    ACT_WAIT(1);
    if (!DEBUG_ONLY(VAR8(0x06087F40))) {
        if (U_MP(s3_unit_record(ACT_ATTACKER)) < VAR16S(0x06087E88)) {
            x013_cmd31(0x8D2);
            return;
        }
        x013_cmd3(41, ACT_ATTACKER, -VAR16S(0x06087E88));
        if (s3_unit_record(x013_snap_find(ACT_ATTACKER))[0xA1]) {
            x013_say_8D3();
            return;
        }
    }
    if (VAR16S(0x06087E7E)) X014_FX_WORD = VAR16S(0x06087E7E);
    x013_cast_message();
    x013_cmd1(22);
    if (!*(s16 *)(ACT_F4C + 6)) x013_cmd2(0, 80);
    else SPELL_HANDLER();
    x013_cmd1(12);
}

/* X014 */
#define x014_fx_is_38      CALLF(0x060883FC, s32, (s32))        /* export 85: an effect code's animation slot is 38 */

/* an item (or a weapon's spell) used by `unit` (the action: +0 kind, +2 the item's slot): the item into 0x06087F3E
 * (kind 2 a carried item, record +0x30; kind 3 equipment, +0x2C, 9 bits; slot -1 none (0); with 0x06087F40 == 1 the
 * slot word is the item itself; another kind leaves it as it was) gives the spell and level (item row bytes 22, 23);
 * Fake Charm (59) becomes a random summon at level 2; the effect code (and X014's; 0x06087F50 = 64 when its animation
 * slot isn't 38); commands 38 (item, 39, 0x89F) and 24; the handler of the spell's kind; then by the item's byte 3:
 * bit 4 it is used up (X002 export 46) when it hit anyone, else bit 2 it breaks at 20 % (a carried item through X002
 * export 47, equipment by bit 0x4000 here; command 38 (item), message 0x8A9); command 12 */
ORIG(0x06083F64) void x013_use_item(s32 unit)
{
    s32 slot = *(s16 *)(ACT_F4C + 2), fx;
    u8 *r = s3_unit_record(unit), *row;
    if (DEBUG_ONLY(VAR8(0x06087F40) == 1)) NO_BONUS = *(s16 *)(ACT_F4C + 2);
    else if (*(s16 *)(ACT_F4C + 2) == -1) NO_BONUS = 0;
    else if (*(s16 *)ACT_F4C == 2) NO_BONUS = *(s16 *)(r + 0x30 + slot * 2);
    else if (*(s16 *)ACT_F4C == 3) NO_BONUS = *(s16 *)(r + 0x2C + slot * 2) & ITEM_ID_MASK;
    row = x002_item(NO_BONUS);
    ACT_SPELL = SPELL_XGET(SPELL_PL_ITEM, NO_BONUS & ITEM_ID_MASK, &row[22]);
    ACT_LEVEL = row[23] - 1;
    if (BEH_NOW == 59) {
        ACT_SPELL = x013_random_summon();
        ACT_LEVEL = 1;
    }
    fx = x013_spell_fx();
    VAR16S(0x06087E7E) = fx;
    if ((s16)fx) X014_FX_WORD = fx;
    if (VAR16S(0x06087E7E) && !x014_fx_is_38(VAR16S(0x06087E7E))) VAR16S(0x06087F50) = 64;
    x013_cmd4(38, NO_BONUS, 39, 0x89F);
    x013_cmd1(24);
    SPELL_HANDLER();
    if (row[3] & 4) {
        if (ACT_HITS) x002_item_remove(ACT_ATTACKER, slot);
    } else if ((row[3] & 2) && s1st_random(100) <= 19) {
        if (*(s16 *)ACT_F4C == 2) x002_item_crack(ACT_ATTACKER, slot);
        else *(s16 *)(s3_unit_record(ACT_ATTACKER) + 0x2C + slot * 2) |= 0x4000;
        x013_cmd2(38, NO_BONUS);
        x013_cmd31(0x8A9);
    }
    x013_cmd1(12);
}

/* ---- batch 36: an action, start to end ----------------------------------------------------------------------- */

/* the combat snapshot (export 0, at an action's start): the action's variables cleared (EXP, points, gold, rolls,
 * specials and their damage, the debug words 0x06087F40-0x06087F48, X014's copies), the drop list started at X002's
 * buffer (*0x0602A360) and the command script at 0x060C8000; X014's flag 0x06088510 set for a target of class 86, 106
 * or 164 (option FIX_BOSS_RULES: an enemy's) with flag 0x135, else for one the attacker reaches from beyond 1 (X012
 * export 21; or 0x06087F48); then for every unit with a record (characters 0-59, monsters 0x80-0xBB) an entry of 24
 * bytes: id, HP, MP, the regeneration rates, its statuses (record +0x9B..+0xA9); a unit of class 145, 162, 166, 185 or
 * 187 (164 while flag 0 is clear) gets barrier high nibble 15 (0x06082624; OPT_SCENARIO_BANKS: not in an S2 battle,
 * banks.h BANK_BT_S2_RULES). The force list (X002 export 20, mode 3) is fetched for nothing */
__attribute__((optimize("no-bit-tests")))
ORIG(0x0608030C) void x013_snapshot(void)
{
    s16 ids[72];
    s32 k, unit, c;
    u8 *r, *e;
    x002_members(3, ids);
    DROP_N = 0;
    DROP_PTR = MEM32(0x0602A360);
    SCRIPT_PTR = 0x060C8000;
    VAR16S(0x06087E8C) = 0;
    ACT_EXP = 0;
    ACT_E90 = 0;
    VAR16S(0x06087F3C) = 0;
    ACT_CRIT = 0;
    ACT_COUNTER = 0;
    VAR8(0x06087EA3) = 0;
    ACT_EA4 = 0;
    VAR8(0x06087EA5) = 0;
    VAR8(0x06087EA6) = 0;
    VAR8(0x06087EA7) = 0;
    VAR8(0x06087EA8) = 0;
    VAR8(0x06087EAB) = 0;
    VAR8(0x06087EAC) = 0;
    VAR8(0x06087EAD) = 0;
    VAR8(0x06087EAE) = 0;
    VAR8(0x06087EAF) = 0;
    VAR16S(0x06087EB0) = 0;
    VAR16S(0x06087EB2) = 0;
    VAR16S(0x06087EB4) = 0;
    VAR16S(0x06087EB6) = 0;
    ACT_HITS = 0;
    NO_BONUS = 0;
    VAR8(0x06087F40) = 0;
    VAR8(0x06087F41) = 0;
    VAR16S(0x06087F44) = 0;
    VAR16S(0x06087F46) = 0;
    VAR16S(0x06087F48) = 0;
    *(s16 *)MEM32(0x060885DC) = 0;
    *(s16 *)MEM32(0x060885D0) = 0;
    *(s16 *)MEM32(0x060885C4) = 0;
    *(s16 *)MEM32(0x060884C8) = 0;
    *(s16 *)MEM32(0x060884BC) = 0;
    *(s16 *)MEM32(0x060884B0) = 0;
    *(s16 *)MEM32(0x060885B8) = 0;
    *(s16 *)MEM32(0x060885AC) = 0;
    if (ACT_TARGET != (u32)-1) {
        r = s3_unit_record(ACT_TARGET);
        *(u8 *)MEM32(0x06088510) = 0;
        c = U_CLASS(r);
        if ((!OPT_FIX_BOSS_RULES || (ACT_TARGET & 0x80)) && (c == 86 || c == 106 || c == 164)) {
            if (x002_flag(0x135)) *(u8 *)MEM32(0x06088510) = 1;
        } else if (DEBUG_ONLY(VAR16S(0x06087F48)) || x012_reach(ACT_ATTACKER, ACT_TARGET) > 1) {
            *(u8 *)MEM32(0x06088510) = 1;
        }
    }
    VAR16S(0x06087E7C) = 0;
    VAR16S(0x06087F50) = 0;
    for (k = 0; k <= 119; k++) {
        e = (u8 *)(SNAP + k * 24);
        *(s16 *)e = -1;
        unit = k > 59 ? k + 68 : k;
        r = s3_unit_record(unit);
        if (!r) continue;
        *(s16 *)e = unit;
        *(s16 *)(e + 2) = U_HP(r);
        *(s16 *)(e + 4) = U_MP(r);
        *(s16 *)(e + 6) = U_HPREGEN(r);
        *(s16 *)(e + 8) = U_MPREGEN(r);
        e[10] = r[0xA9];
        e[11] = r[0x9B];
        e[12] = r[0x9C];
        e[13] = r[0x9D];
        e[14] = r[0x9E];
        e[15] = r[0x9F];
        e[16] = r[0xA0];
        e[17] = r[0xA1];
        e[18] = r[0xA2];
        e[19] = r[0xA3];
        e[20] = r[0xA4];
        e[21] = r[0xA6];
        e[22] = r[0xA7];
        c = U_CLASS(r);
#if OPT_FIX_PARTY_STATUS_NIBBLES
        if (unit <= 127) {                              /* the PD's: a party unit's +0x9A reset, no boss rule */
            r[0x9A] = 0;
            continue;
        }
#endif
        if (BANK_BATTLE_S2) continue;                   /* OPT_SCENARIO_BANKS: S2's battles, S2's rule (banks.h) */
#if BANK_PD_COMBAT
        /* the PD's list (difference 22, PD 0x060805E6): the PD's bosses, monsters 0x49-0x4D, 0x7B-0x7F, 0x91 and 0xA4, whatever
         * flag 0 is; S3's 162, 166, 185 and 187 (Ice Pillar, Bulzome, the Fortress Gate, Dark Staff) the PD's list dropped: with
         * them Yasha (the PD's 185) would get barrier 15 (PD_STANDALONE.md 9.7: the Definitive's PD content decides) */
        if ((u32)(c - 73) < 5 || (u32)(c - 123) < 5 || c == 145 || c == 164)
            U_BARRIER(r) |= 0xF0;
#else
        /* option FIX_PD_YASHA_RULE: the PD's Yasha (id 0xB9 = 185, battle 122) is not S3's Fortress Gate: no barrier in the PD's bank */
        if (c == 145 || c == 166 || c == 162 || (c == 185 && !(OPT_FIX_PD_YASHA_RULE && OPT_SCENARIO_BANKS && BANK_ACTIVE == BANK_PD)) ||
            c == 187 || (c == 164 && !x002_flag(0)))
            U_BARRIER(r) |= 0xF0;
#endif
    }
}

/* an action's results: a character attacker down (snapshot) but alive in its record: +0x79 (times down) + 1; each
 * target (up to the first -1) alive before: a character down +0x79 + 1, a monster down its gold (+0x48) x (100 + the
 * attacker's support of type 5) % added to 0x06087E8C (at most 0x7FF4). The EXP x (100 + support of type 4) %; a
 * character attacker's kills (+0x7A) + 0x06087F3C, else (after a counter) the target's kills + 1 when the attacker
 * went down, each then commands 33 and 9 (EXP, gold) */
ORIG(0x0608067C) void x013_results(void)
{
    s32 j, t, v;
    s16 *gp;
    u8 *r;
    if (SNAP_HP(x013_snap_find(ACT_ATTACKER)) <= 0 && U_HP(s3_unit_record(ACT_ATTACKER))
        && x013_is_character(ACT_ATTACKER))
        s3_unit_record(ACT_ATTACKER)[0x79]++;
    for (j = 0; j < *(s16 *)(ACT_F4C + 6); j++) {
        t = *(s16 *)(ACT_F4C + 8 + j * 2);
        ACT_TARGET = t;
        if (t == -1) break;
        if (!U_HP(s3_unit_record(t))) continue;
        if (x013_is_character(ACT_TARGET)) {
            if (SNAP_HP(x013_snap_find(ACT_TARGET)) <= 0) s3_unit_record(ACT_TARGET)[0x79]++;
        } else if (SNAP_HP(x013_snap_find(ACT_TARGET)) <= 0) {
            r = s3_unit_record(ACT_TARGET);
            v = (s16)(*(u16 *)(r + 0x48) * (x013_support_bonus(ACT_ATTACKER, 5) + 100) / 100);
            gp = &VAR16S(0x06087E8C);
#if ATTACK_AREA_A
            if (j && !*(s16 *)ACT_F4C && *(s16 *)(ACT_F4C + 0x20) == 97) gp = (s16 *)(ACT_F4C + 0x22);    /* (CP8 B, CP10) the other units' gold: the map's gold line's (the side script's head) */
#endif
            v += *gp;
            if (v > 0x7FF4) v = 0x7FF4;
            *gp = v;
        }
    }
    ACT_EXP = ACT_EXP * (x013_support_bonus(ACT_ATTACKER, 4) + 100) / 100;
    if (x013_is_character(ACT_ATTACKER)) {
        *(s16 *)(s3_unit_record(ACT_ATTACKER) + 0x7A) += VAR16S(0x06087F3C);
    } else {
        if (!ACT_COUNTER) return;
        /* ATTACK_AREA: the unit that countered is the aimed one (the loop above left ACT_TARGET on the last unit hit) */
        if (SNAP_HP(x013_snap_find(ACT_ATTACKER)) <= 0)
            *(s16 *)(s3_unit_record(ATTACK_AREA_ON ? *(s16 *)(ACT_F4C + 8) : ACT_TARGET) + 0x7A) += 1;
    }
    x013_cmd4(33, 9, ACT_EXP, VAR16S(0x06087E8C));
}

/* friendship at an action's end. A party-side attacker still standing: the friendship gain (0x060860EC) and command
 * 33, then for each character whose level with it rose commands 36 (id), 49 (level) and message 0x92C (levels 1-2),
 * or 49 (level), 36 (id) and 0x92D (3-4). Else each target that was alive and is down (snapshot) loses friendship
 * (0x0608116C, in the scene); a -1 target makes the attacker the target and ends the loop at the next living one; and
 * each party-side unit hit gets the attacker as the last to hit it (record +0xAF) */
ORIG(0x060808A4) void x013_friend_end(void)
{
    s32 list[121], k, j, t, stop = 0;
    for (k = 0; k <= 120; k++) list[k] = -1;
    if (!x013_team(ACT_ATTACKER) && SNAP_HP(x013_snap_find(ACT_ATTACKER)) > 0) {
        x013_friend_gain(list);
        x013_cmd1(33);
        for (k = 0; list[k] != -1; k += 2) {
            if ((s16)list[k + 1] > 2) {
                x013_cmd4(49, (s16)list[k + 1], 36, (s16)list[k]);
                x013_cmd31(0x92D);
            } else {
                x013_cmd4(36, (s16)list[k], 49, (s16)list[k + 1]);
                x013_cmd31(0x92C);
            }
        }
        return;
    }
    for (j = 0; j < *(s16 *)(ACT_F4C + 6); j = (s16)(j + 1)) {
        t = *(s16 *)(ACT_F4C + 8 + j * 2);
        ACT_TARGET = t;
        if (t == -1) {
            ACT_TARGET = ACT_ATTACKER;
            stop = 1;
            continue;
        }
        if (!U_HP(s3_unit_record(t))) continue;
        if (SNAP_HP(x013_snap_find(ACT_TARGET)) <= 0) x013_ko_friendship(ACT_TARGET, 1);
        if (stop) break;
    }
    for (k = 0; k < ACT_HITS; k = (s16)(k + 1)) {
        ACT_TARGET = ((s16 *)0x06087EBA)[k];
        if (!x013_team(ACT_TARGET)) s3_unit_record(ACT_TARGET)[0xAF] = ACT_ATTACKER;
    }
}

/* 1ST's file loading, and X014's model files */
#define s1st_debug_mark    CALLF(FN1ST(0x060146C4), void, (void))      /* a debug text window (debug mode only) */
#define s1st_load_flush    CALLF(FN1ST(0x06011F7C), void, (void))      /* the load queue flushed (half-read files closed) */
#define s1st_queue_load    CALLF(FN1ST(0x060124BC), void, (s32, u32))  /* a file queued (id, address; 0 its own) */
#define s1st_load_wait     CALLF(FN1ST(0x060120D8), void, (void))      /* until the queue is empty */
#define x014_model         CALLF(0x0608836C, s32, (s32))        /* export 73: a unit's combat model */
#define x014_model_file    CALLF(0x06088378, s32, (s32))        /* export 74: a model's file */

#if OPT_ENEMY_LEVELLING
/* option ENEMY_LEVELLING (the Enemy Levelling tweak; the user's spec, answers_2 / answers_8, and 10 Dec 2026): a monster (unit id above 59: enemies, allied
 * monsters and dragons) that initiated a combat action of any kind (x013_action, called after the action's results, the friendship and the area's damage)
 * and is still standing levels up on ELV_STD_PCT in 100, a boss (X012 export 57: a side-1 unit whose placement slot has flag 0x10) on ELV_BOSS_PCT.
 * Level +1 up to 99 (record +0x13); base attack, defence and agility (+0x14, +0x15, +0x16) each + ELV_PCT % of themselves, at least 1, up to 250 (the stand-in
 * growth of 4 Dec, until a per-monster growth column exists); x002_recompute (export 36) puts them into the current values the next damage rolls read.
 * HP, MP and spell levels stay. The scene is X014's own level-up scene (the camera on the monster, its animation, the sound, "<name> is now Level n" 0x91F
 * and a line per gain 0x926-0x928): command 65 {unit, level, -1, 0, 0, attack gain, defence gain, agility gain}, run by X014's runner (the words are
 * X031's gains layout). The EXP a unit gets for hurting or downing it follows the level by the game's own rule (x013_damage_exp reads the target's
 * record +0x13). A helper (HELPER, in a dead tail of X013's slots) */
HELPER(0x06081078)
__attribute__((noinline, noclone))
ORIG(0x06081078) void x013_enemy_level(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s32 i, g, d[3];
    /* (13 Dec 2026, review) standing after the action: the record still holds the HP from before it (the results read it as
     * such), the snapshot the HP after, so a monster the counter defeated doesn't level up. A monster's snapshot entry is its
     * unit - 68 (x013_snapshot: entry k is unit k + 68 above 59), read directly: x013_snap_find's call made X013 too big (r5c_fit) */
    if (unit <= 59 || !r || r[0x13] > 98 || SNAP_HP(unit - 68) <= 0) return;
    if (s1st_random(100) >= ((s16)x012_is_boss((s16)unit) == 1 ? ELV_BOSS_PCT : ELV_STD_PCT)) return;
    r[0x13]++;
    for (i = 0x14; i <= 0x16; i++) {
        g = r[i] * ELV_PCT / 100;
        if (g < 1) g = 1;
        g += r[i];
        if (g > 250) g = 250;
        d[i - 0x14] = g - r[i];
        r[i] = g;
    }
    x002_recompute(unit);
    PUT(65); PUT(unit); PUT(r[0x13]); PUT(-1); PUT(0); PUT(0); PUT(d[0]); PUT(d[1]); PUT(d[2]);
}
#endif

/* export 0: an action of `unit` (X007's turn; act the action, 0x0605DC00): the snapshot; then, unless its kind (+0)
 * is -1, the command script's start (command 1), the lost-turn roll and by kind 0 an attack, 1 a cast (0x06087F50 =
 * 64), 2 or 3 an item (80), 4 the use messages; then command 4 (9), weapon-skill EXP, friendship, the results, the
 * drop list ended, command 32 (-1), and the action's results handed to X014 (0x060884B0 / BC / C8, 0x060885AC / B8;
 * the spell and level (and item) after a cast (an item) to 0x060885C4 / D0 (/ DC)). With flag 0x128 (debug) file
 * 0x1E5 is loaded to 0x06048D00 and run (action, unit) first, and the unit's model file queued */
ORIG(0x06080B5C) void x013_action(s32 unit, u32 act)
{
    s32 k, f;
    s1st_debug_mark();
    ACT_F4C = act;
    ACT_ATTACKER = unit;
    ACT_TARGET = *(s16 *)(act + 8);
    X014_FX_WORD = -1;
    x013_snapshot();
    if (DEBUG_ONLY(x002_flag(0x128))) {                /* the action editor (X048): debug only */
        s1st_load_flush();
        s1st_queue_load(0x1E5, 0x06048D00);
        s1st_load_wait();
        CALLF(0x06048D00, void, (u32, u32))(ACT_F4C, ACT_ATTACKER);
        f = x014_model_file(x014_model(unit));
        if (f > 0) s1st_queue_load(f, 0);
    }
    s1st_debug_mark();
    ACT_WAIT(1);
    if (*(s16 *)ACT_F4C != -1) {
        ACT_TARGET = *(s16 *)(ACT_F4C + 8);
        PUT(1);
#if ATTACK_AREA_B
        if (*(s16 *)act || *(s16 *)(act + 10) != -2)             /* not a weapon's follow-up scene (ATTACK_AREA mode B: no new lost-turn roll) */
#endif
        x013_turn_lost(ACT_ATTACKER);
        k = *(s16 *)ACT_F4C;
        if (k == 0) {
#if ATTACK_AREA_B
#endif
            x013_attack(unit);
#if ATTACK_AREA_A
            if (*(s16 *)(ACT_F4C + 6) > 1) x013_area_hits();     /* ATTACK_AREA: the other units the weapon's area covers */
#endif
#if ATTACK_AREA_B
            x013_b_cap();
#endif
        } else if (k == 1) {
            VAR16S(0x06087F50) = 64;
            x013_cast(unit);
            *(s16 *)MEM32(0x060885C4) = SPX_LOOK_SPELL(ACT_SPELL);   /* (phase 4) X014's id checks and X045's cast voice see the look's spell */
            *(s16 *)MEM32(0x060885D0) = SPX_ANIM_LV(ACT_SPELL, ACT_LEVEL);
        } else if (k == 2 || k == 3) {
            VAR16S(0x06087F50) = 80;
            x013_use_item(unit);
            *(s16 *)MEM32(0x060885C4) = SPX_LOOK_SPELL(ACT_SPELL);   /* (phase 4) X014's id checks and X045's cast voice see the look's spell */
            *(s16 *)MEM32(0x060885D0) = SPX_ANIM_LV(ACT_SPELL, ACT_LEVEL);
            *(s16 *)MEM32(0x060885DC) = NO_BONUS;
        } else if (k == 4) {
            x013_say_use();
        }
    }
    x013_cmd2(4, 9);
    x013_weapon_exp();
    x013_friend_end();
    x013_results();
#if OPT_RESTORED_FRIENDSHIPS
    if (!*(s16 *)ACT_F4C) ((s16 *)ACT_F4C)[RF_GUARD_MARK_WORD] = 0;        /* the Guard's mark for this attack is spent (an attack has one target: word 8 is free) */
#endif
#if ATTACK_AREA_A
    x013_area_apply();                                           /* (CP7) the other units' damage taken, after the results read the records */
#endif
#if OPT_ENEMY_LEVELLING
    if (*(s16 *)ACT_F4C != -1) x013_enemy_level(unit);           /* ENEMY_LEVELLING: the monster that acted rolls its level-up, its scene after the results */
#endif
    *(s16 *)DROP_PTR = 0;
    x013_cmd2(32, -1);
    s1st_debug_mark();
    ACT_WAIT(1);
    *(s16 *)MEM32(0x060884B0) = VAR16S(0x06087F50);
    *(s16 *)MEM32(0x060884BC) = VAR16S(0x06087E7C);
#if ATTACK_AREA_A
    *(s16 *)MEM32(0x060884C8) = *(s16 *)ACT_F4C ? *(s16 *)(ACT_F4C + 6) : 1;      /* (CP7) the scene shows a weapon's aimed unit alone: X014's target count is 1 */
#else
    *(s16 *)MEM32(0x060884C8) = *(s16 *)(ACT_F4C + 6);
#endif
    *(s16 *)MEM32(0x060885AC) = VAR16S(0x06087EB4);
    *(s16 *)MEM32(0x060885B8) = VAR16S(0x06087EB6);
}
