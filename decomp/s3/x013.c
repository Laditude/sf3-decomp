/* X013 (S3 V1.001, base 0x06080000, 32,364 bytes + variables to 0x06087F54): battle results. Hit, critical and
 * counter rolls, damage and spell effects, statuses, EXP and friendship; the outcome of an action is written as a
 * command script that X014 (combat scenes) replays (docs/MODULES.md, ENGINE_NOTES "Statuses", "Spell damage").
 * Callers outside use the 12 export stubs (X007 the turn, X002/X014/X017/X046 the rest) and a few direct addresses
 * (X046 0x0608009C, X048 0x06080090), which stay valid because every function keeps its address.
 * Functions not in this file are still the original machine code (tools/decomp/hybrid.py). */
#include "sf3.h"

/* entry points the disassembler doesn't find (reached through registers, no prologue; from the traces' call edges
 * and the code no found function covers), not decompiled yet: slots end there (sf3.h ENTRY). Data among the code:
 * 0x06080090 (12 bytes X048 reads), 0x060813CC (0x060813DC's debug text). */

/* X002 */
#define x002_members       CALLF(0x0602A0F0, s32, (s32, s16 *))  /* export 20: the force's ids by mode, -1 ended */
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

/* X012 (battle set-up and library) */
#define x012_terrain       CALLF(0x06070084, s32, (u32, s32, s32)) /* export 11: (map 0x060B6000, x, z) -> terrain */

/* X003 (text and windows) */
#define x003_text_params_reset CALLF(0x06036908, void, (void))  /* export 22: message parameters cleared */
#define x003_text_param    CALLF(0x06036914, void, (u32, s32))     /* export 23: a message parameter (value, kind) */
#define x003_say           CALLF(0x060368A8, void, (s32, s32, s32, s32)) /* export 14: a message (id, x, y, flags) */

/* 1ST */
#define s1st_random      CALLF(0x060137BC, s32, (s32))            /* 0 .. n-1 (0 for n <= 0) */
#define s1st_div         CALLF(0x06020E14, s32, (s32, s32))       /* signed a / b */
#define s1st_sound       CALLF(0x060128E8, void, (s32))           /* queues a sound command */
#define s1st_debug_print CALLF(0x060142E8, void, (u32, s32, s32)) /* (text, x, y); only in debug mode */
#define DEBUG_MODE       MEM8(0x06023A1E)

/* X013's own functions defined further down */
s32 x013_power_attack(s32 spell, s32 level, s32 caster, s32 target);
s32 x013_power_heal(s32 spell, s32 level, s32 caster);
s32 x013_in_reach(s32 a, s32 b, s32 n);

/* X013's own functions not decompiled yet */
#define x013_exp_award    CALLF(0x06082710, void, (s32))                 /* (1 critical / 2 counter) (?) */
#define x013_spell5_exp   CALLF(0x06081FA8, void, (void))                /* spell 5's EXP */
#define x013_hit_roll     CALLF(0x06082F64, void, (s32))                 /* sets 0x06087EA2 on a miss (?) */
#define x013_damage       CALLF(0x06082B2C, s32, (s32))                  /* a hit's damage */
#define x013_ko           CALLF(0x0608009C, void, (s32))                 /* a unit down (X046 calls it too) */
#define x013_cure_more    CALLF(0x06084B74, s32, (u8 *))                 /* Cure above level 1: (record) */

/* unit record fields (ENGINE_NOTES "Unit records") */
#define U_MAXHP(r)   (*(s16 *)((r) + 0x10))
#define U_MAXMP(r)   ((r)[0x12])
#define U_ELEMENT(r) ((r)[0x50])        /* row of the element table 0x06086A40 */
#define U_WEAPON(r)  (*(s16 *)((r) + 0x2C))  /* equipped weapon (item id) */
#define U_4C(r)      (*(s16 *)((r) + 0x4C))  /* 14: (?) halves the damage (0x060824E0), no counter (0x06082DDC) */
#define U_HP(r)      (*(s16 *)((r) + 0x82))
#define U_MOVETYPE(r) ((r)[0x51])       /* movement type (5, 6 fly) */
#define U_CLASS(r)   ((r)[0x78])        /* class (monsters: monster id) */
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
#define ACT_LEVEL    VAR16S(0x06087E94)   /* its level, 0-based */
#define ACT_TARGET   VAR32(0x06087E98)    /* the target */
#define ACT_CRIT     VAR8(0x06087EA0)     /* critical: x1.25 spell damage (ENGINE_NOTES); for attacks too (?) */
#define ACT_COUNTER  VAR8(0x06087EA1)     /* the counter roll succeeded (0x06082DDC) */
#define ACT_E90      VAR32S(0x06087E90)
#define NO_BONUS     VAR16S(0x06087F3E)   /* non-zero: spell power without element and weapon bonuses (?) */
#define ACT_EA2      VAR8(0x06087EA2)
#define ACT_EA4      VAR8(0x06087EA4)
#define ACT_HITS     VAR16S(0x06087EB8)   /* targets hit so far; their ids from 0x06087EBA (s16 each) */
#define ACT_F4C    VAR32(0x06087F4C)    /* pointer; +6 (s16) read by 0x0608249C, 0x06083D7C */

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

/* a unit's HP in the snapshot changed by delta, kept within 0 .. its max HP */
ORIG(0x06081498) void x013_snap_hp_add(s32 unit, s32 delta)
{
    s32 i = x013_snap_find(unit);
    s32 max;
    SNAP_HP(i) += delta;
    max = U_MAXHP(s3_unit_record(unit));
    if (SNAP_HP(i) < 0) SNAP_HP(i) = 0;
    if (SNAP_HP(i) > max) SNAP_HP(i) = max;
}

/* HP regeneration due: alive, below max HP, with a regeneration rate */
ORIG(0x060812E8) s32 x013_hp_regen_due(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    s32 hp = U_HP(r);
    if (hp < U_MAXHP(r) && hp > 0 && U_HPREGEN(r)) return 1;
    return 0;
}

/* MP regeneration due: below max MP, alive, with a regeneration rate */
ORIG(0x06081320) s32 x013_mp_regen_due(s32 unit)
{
    u8 *r = s3_unit_record(unit);
    if (U_MP(r) >= U_MAXMP(r) || U_HP(r) <= 0) return 0;
    return U_MPREGEN(r) != 0;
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
    return rate > room ? room : rate;
}

/* export 8: a unit's modifier `k` (signed) from its element's row of 0x06086A40 (8 per row) */
ORIG(0x06081AA8) s32 x013_element_mod(s32 unit, s32 k)
{
    return MEMS8(0x06086A40 + U_ELEMENT(s3_unit_record(unit)) * 8 + k);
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

/* 1 up to 6, 2 up to 13, else 0 (from 0x06086318) */
ORIG(0x06086470) s32 x013_band_6_13(s32 v)
{
    if (v <= 6) return 1;
    if (v <= 13) return 2;
    return 0;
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

/* a unit's support bonus of `type` (ENGINE_NOTES "Support (friendship) bonuses"): the type's value at the best
 * partner's level (*(0x06087330 + 4 type), 5 signed bytes); the party's side only */
ORIG(0x060863E4) s32 x013_support_bonus(s32 unit, s32 type)
{
    if (x013_team(unit)) return 0;
    return ((const s8 *)MEM32(0x06087330 + type * 4))[x013_best_partner(unit, type)];
}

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
    if (cls == 3 || cls == 6 || cls == 35 || cls == 38 || cls == 52 || cls == 54 || cls == 62 || cls == 88
        || cls == 95 || cls == 103 || cls == 75 || cls == 80) return 1;
    return 0;
}

/* whether `id` is in a zero-ended byte list (specials lists 0x060871C0, 0x060871C8 ...) */
ORIG(0x06082608) s32 x013_in_list(s32 id, const u8 *list)
{
    for (; *list; list++)
        if (*list == id) return 1;
    return 0;
}

/* 30 % of the target's defence when `unit` has a special of list 0x060871C0, else 0 */
ORIG(0x0608288C) s32 x013_defence_pierce(s32 unit)
{
    if (!x013_in_list(unit, (const u8 *)0x060871C0)) return 0;
    return U_DEFENSE(s3_unit_record(ACT_TARGET)) * 30 / 100;
}

/* a spell's effect code: table 0x06087A58 of 45 {u8 spell, u8 level, u16 code}, else spell | level << 8 */
ORIG(0x06086978) u32 x013_fx_code(const u8 *pair)
{
    const u8 *t = (const u8 *)0x06087A58;
    u32 code = 0;
    s32 i;
    for (i = 0; i <= 44; i++, t += 4)
        if (t[0] == pair[0] && t[1] == pair[1]) { code = *(const u16 *)(t + 2); break; }
    if (i == 45) code = pair[0] | pair[1] << 8;
    return code;
}

/* the effect code of the action's spell and level */
ORIG(0x06083D14) u32 x013_spell_fx(void)
{
    u8 pair[4];
    pair[0] = ACT_SPELL;
    pair[1] = ACT_LEVEL;
    return (u16)x013_fx_code(pair);
}

/* whether a spell's damage is divided among its targets: the zero-ended list 0x060871EC (the 12 summons, Negative
 * Flash, X-Laser; ENGINE_NOTES "Spell damage per target") */
ORIG(0x06083D44) s32 x013_split_spell(s32 spell)
{
    const s8 *p;
    for (p = (const s8 *)0x060871EC; *p; p++)
        if (*p == spell) return 1;
    return 0;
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
        out[1] = ((const s8 *)MEM32(0x06087330 + t[i] * 4))[lv];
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
ORIG(0x06082584) void x013_after_hit(void)
{
}

/* an effect handler that does nothing (0x0608687C's dispatch for some spells) */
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
    n = (s16)(U_HPREGEN(r) + extra);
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

/* the cast message: command 39 with message 0x4D2 + spell when the spell row's byte 3 is set, else commands 37
 * (spell, 34, *(ACT_F4C + 4)) and 39 (message 0x89E) */
ORIG(0x06083CAC) void x013_cast_message(void)
{
    if (x002_spell(ACT_SPELL)[3]) {
        x013_cmd2(39, ACT_SPELL + 0x4D2);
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
    if (t > 60 || (r[0x78] <= 31 && r[0x13] == 20) || r[0x13] == 99) ACT_EA2 = 1;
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

/* 0x06082710 with 2 after a counter, else with 1 after a critical */
ORIG(0x06082858) void x013_award_extra(void)
{
    if (ACT_COUNTER) x013_exp_award(2);
    else if (ACT_CRIT) x013_exp_award(1);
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
    for (i = 0; i <= 0xD7; i++)
        if (t[i * 2] == id) break;
    if (i == 0xD8) return -1;
    return (u16)(t[i * 2 + 1] | 0x8000);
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
    s32 j, lv;
    for (j = 0; j <= 59; j++) {
        lv = x013_friend_level(unit, j);
        if (lv && x013_in_reach(unit, j, lv == 4 ? 2 : 1)) *out++ = j;
    }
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
 * type 6; message 0x8F3 */
ORIG(0x06085D00) void x013_status_64(s32 x)
{
    u8 *r = s3_unit_record(ACT_TARGET);
    s32 t = (s16)x012_terrain(0x060B6000, U_MAPX(r), U_MAPZ(r));
    if (!x && t != 11) return;
    if (U_MOVETYPE(r) == 6) return;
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
 * row starts with 2; spell 5 its own way (0x06081FA8, then the jitter). None with NO_BONUS once 0x06087EA2 is set */
ORIG(0x060821C8) void x013_spell_exp(void)
{
    s32 n, e;
    if (!x013_is_character(ACT_ATTACKER)) return;
    if (NO_BONUS && ACT_EA2) return;
    if (ACT_SPELL == 5) {
        x013_spell5_exp();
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
    if (U_CLASS(r) != 118 && r[0x46] == 1) {
        x013_cmd31(0x8C5);
        x013_ko(ACT_TARGET);
        return;
    }
    if (ACT_SPELL == 44 && U_CLASS(r) == 70) return;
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
    s32 sp = ACT_SPELL;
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
    U_HP(r) -= d;
    if (U_HP(r) > 0) return;
    x003_text_param(unit, 1);
    x003_text_param(d, 5);
    x003_say(0x918, 0xA0, 0x98, 1);
    x013_ko_friendship(unit, 0);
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
        if (U_CLASS(s3_unit_record(unit)) != 118 && s3_unit_record(unit)[0x46] == 1) {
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
    if (U_CLASS(r) <= 31) {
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

/* points (0x06087E90) for damage dealt: by the attacker's level (+10 per promotion: class above 31, above 63) minus
 * the target's, + 2, within 0..7, a value from 650, 550, 500, 440, 390, 330, 280, 160; the damage x that over the
 * target's max HP, + the value again when the target is down */
ORIG(0x06082268) void x013_damage_points(void)
{
    s32 t[9], lv, d, f, x;
    u8 *ra = s3_unit_record(ACT_ATTACKER), *rt = s3_unit_record(ACT_TARGET);
    t[0] = 650; t[1] = 550; t[2] = 500; t[3] = 440; t[4] = 390; t[5] = 330; t[6] = 280; t[7] = 160; t[8] = 0;
    lv = ra[0x13];
    if (U_CLASS(ra) > 31) lv = (s16)(lv + 10);
    if (U_CLASS(ra) > 63) lv = (s16)(lv + 10);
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
    s32 cls = U_CLASS(s3_unit_record(ACT_ATTACKER));
    if (ACT_EA2) return;
    if (!x013_is_healer_class(cls)) return;
    ACT_E90 += s1st_div(ACT_AMOUNT * 400, U_MAXHP(s3_unit_record(ACT_TARGET)));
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
        sp = ACT_SPELL;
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
