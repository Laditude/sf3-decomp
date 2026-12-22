/* X012 (S3 V1.001, base 0x06070000, file 0x1CE, 47,832 bytes): the battle library, loaded for the whole battle (X022
 * takes its place in cutscenes): the movement-cost flood fill and range maps, pathfinding, reach and target lists,
 * the occupancy map, placement tables and deployment, the AI. 75 export slots (0x06070000 + 12 k; slot 5 is a data
 * word, the move-cost table 0x0607FF10). Exports by slot: docs/SCENE_API.md "X012". All 206 functions are here
 * (tools/decomp/hybrid.py builds them in place; 26 in the overflow area). Where the original reads stack slots it
 * never set, x012_ai_wander and x012_ai_magic keep the original's frames and read the same words, their callers calling
 * them at the original's depth (STACK_DOWN below; decomp/README.md, "Stack arguments and unset stack slots").
 *
 * Exports return what the original leaves in r0 (battle scenes and X007/X013 call them; see X002's note). */
/* OPT_WIDE_MONSTER_IDS: three of the bank loader's steps are this module's HELPER functions (registry_monsters.h; x012_bank_load) */
#define MON_LOOK_PUT_FN     x012_look_put
#define MON_LOOK_LOAD_FN    x012_look_load
#define MON_NAME_LOAD_FN    x012_name_load
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: a bank's battle block (BANK_BATTLE) */
#include "battle_prep.h"   /* OPT_BATTLE_PREP: the screen's pick list (BP22, x012_deploy_members) */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (spell_t, SPELL_UGET, SPELL_ITEM) */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 4): SPX_BEH, SPX_SPLIT (EXTENDED_SPELLS.md 2.2) */
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: a monster record's class plane cleared with it (x012_monster_init) */
#include "config_page.h"   /* OPT_MENU_SMART_TARGET: the S1 / S3 targeting row (x012_spell_mark) */
/* the heal strategy's plan record (x012_ai_heal, x012_compact_lists): {s16 flag, spell, level, s16}; spell_t is u8 on the Saturn (6 bytes) */
#define HR_SP   2
#define HR_LV   (2 + (int)sizeof(spell_t))
#define HR_W    (2 + 2 * (int)sizeof(spell_t))
#define HR_SZ   (4 + 2 * (int)sizeof(spell_t))

/* the battle's id (game state +24) for S3's rules keyed by it (battles 90, 99, 100, 101, above 109): -1 outside S3's bank with
 * per-bank battle numbering (banks.h BANK_S3_RULES, 1 without it: the plain read) */
#define S3_BATTLE           (BANK_S3_RULES ? *(s16 *)(GS + 24) : -1)

/* X002 exports through their stubs (as the original calls them) */
#define x002_record_stub    CALLF(0x0602A084, u8 *, (s32))      /* export 11: a unit's record */
#define x002_spell_row_stub CALLF(0x0602A1D4, u8 *, (s32))      /* export 39: a spell's 20-byte row */
#define x002_item_row_stub  CALLF(0x0602A1EC, u8 *, (s32))      /* export 41: an item's 24-byte row */

/* X002 */
#define GS ((u8 *)MEM32(0x0602A054))                             /* the game state: +0x18 battle id, +0x101 scenario */
#define x002_flag_stub      CALLF(0x0602A090, s32, (u32))        /* export 12: an event flag */
#define x002_leader_stub    CALLF(0x0602A1C8, s32, (void))       /* export 38: the force's leader */
#define s1st_shl            CALLF(0x06020C6C, s32, (s32, s32))
#define s1st_shr            CALLF(0x06020D3C, u32, (u32, s32))   /* r4 >> r5, unsigned */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))   /* signed a / b */
#define s1st_random         CALLF(FN1ST(0x060137BC), s32, (s32))        /* 0 .. n-1 */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))        /* n frames */
#define x002_flag_set_stub  CALLF(0x0602A09C, s32, (u32))        /* export 13: returns the flag's bit */
#define x002_recompute_stub CALLF(0x0602A1B0, void, (s32))       /* export 36: a unit's current stats recomputed */
#define x002_give_item_stub CALLF(0x0602A204, s32, (s32, s32))   /* export 43: an item into the first free slot */
#define s1st_text_cell      CALLF(FN1ST(0x06013C7C), void *, (s32, s32)) /* the debug text layer's cell (x, y) */
#define s1st_print_hex      CALLF(FN1ST(0x0600D2B4), void, (u32, void *)) /* a number in hex there, right-aligned */
#define x002_flag_clear_stub CALLF(0x0602A0A8, s32, (u32))       /* export 14: returns the mask keeping the others */
#define x002_members_stub   CALLF(0x0602A0F0, s32, (s32, s16 *)) /* export 20: characters of a kind (4 on the field) */
#define x013_base_damage    CALLF(0x0608000C, s32, (s32, s32))    /* X013 export 1: an attack's base damage */
#define x002_class_tier_stub CALLF(0x0602A1BC, s32, (s32))       /* export 37: 2 above class 71, 1 above 31 */
#define x002_nibble_stub    CALLF(0x0602A0FC, u32, (u32))        /* export 21: a 4-bit field (a character's force) */
#define x002_reserve_enter_stub CALLF(0x0602A12C, s32, (u32))    /* export 25: a character into the reserve */
#define x002_force_fit_stub CALLF(0x0602A138, s32, (s32))        /* export 26: the active force brought to n (OPT_RESERVES_ALWAYS:
                                                                    0x100 + n exactly n) */
#define x002_flag_byte_stub CALLF(0x0602A0C0, u32, (u32))        /* export 16: the flag byte holding flag f */
#define x019_deploy_a       CALLF(0x060A000C, s32, (s32, s16 *)) /* the monster data module's exports 1 and 2 */
#define x019_deploy_b       CALLF(0x060A0018, s32, (s32, s16 *))
#define scene_hook26 CALLF(0x0605E138, s32, (void))   /* before deployment: 0 skips it */
#define scene_hook27 CALLF(0x0605E144, s32, (void))   /* after deployment */

/* the battle scene's header (X1BTL*, 0x0605E000): its placement tables P (+0x24 -> P+0 an array of 5 table pointers)
 * and its hooks 43 (a monster's alternate slot) and 44 (a unit id remapped; the identity in most scenes) */
#define SCENE_TABLES (*(u32 **)*(u32 *)0x0605E024)
#define scene_hook43 CALLF(0x0605E204, s32, (s32, s32))
#define scene_hook44 CALLF(0x0605E210, s32, (s32))
#define scene_hook40 CALLF(0x0605E1E0, s32, (s32, s32))     /* a move score's scene bonus (target, unit) */
#define scene_hook19 CALLF(0x0605E0E4, s32, (s32, s32, s32, s32, s32))   /* a unit's AI override; 1 handled */
#define SCENE_P      (*(u8 **)0x0605E024)            /* the scene header's placement structure P (+0x24) */
#define scene_hook29 CALLF(0x0605E15C, s32, (s32, s32, s32, s32, s32, s32, s16 *, u8 *, s32, const u16 *))
                                                     /* the range collector's override; -1 none */
#define scene_hook41 CALLF(0x0605E1EC, s32, (s16 *, s32, u32))   /* a side's unit list (out, side, front); -1 none */
#define scene_hook35 CALLF(0x0605E1A4, s32, (s32, u16 *, s32))   /* around a move range (unit, attr, 1 before, 0 after) */
#define scene_hook37 CALLF(0x0605E1BC, s32, (s32, u16 *))        /* a unit's terrain costs (unit, the cost table) */
#define scene_hook33 CALLF(0x0605E18C, s32, (s32, u16 *, u16 *, void *, void *))   /* an AI strategy */
#define scene_hook20 CALLF(0x0605E0F0, s32, (s32, u16 *, u16 *, s16 *, s16 *))   /* action slot kind 3 (boss specials) */
#define scene_hook34 CALLF(0x0605E198, s32, (s32, u16 *, u16 *, s16 *, s16 *))   /* action slot kind 5 */
#define scene_hook36 CALLF(0x0605E1B0, s32, (s32, s16 *, s16 *, s32, u16 *))   /* the AI's target scores adjusted
                                                                            (unit, cands, scores, n, cost) */
#define scene_hook39 CALLF(0x0605E1D4, s32, (s32, s32))   /* a tied target's rank (unit, target): the lowest kept */
#define scene_hook31 CALLF(0x0605E174, s32, (s16 *, u16 *, u16 *))   /* the round hook (list, cost, attr); nonzero:
                                                                    no reinforcements, returned */
#define scene_hook22 CALLF(0x0605E108, s32, (s32, u8 *, u16 *, u16 *))   /* arrival kinds 4 and 5 (unit, slot, cost,
                                                                        attr): 0 not now, else the placement size */
#define scene_hook25 CALLF(0x0605E12C, s32, (s32, s32, s32))   /* a placement allowed (unit, x, y): 1 yes */
#define scene_hook30 CALLF(0x0605E168, s32, (s32, s32, s16 *, s32, const u16 *))   /* a spell's area; -1 none */
#define SCENE_EVENTS (*(const s16 **)0x0605E00C)     /* the scene header's event list: 12-byte entries {code, id,
                                                        flag, ...}, code -1 ended */


/* the range map: 64 x 64 bytes, 0xFF unreachable; the attribute map: 64 x 64 u16 (low nibble terrain, 0x80 blocked,
 * high byte height); the cost map: 64 x 64 u16 (0xFFFF unreachable) */
#define CELL(x, y) ((s16)(y) * 64 + (s16)(x))

/* Where the original reads stack it never wrote (x012_ai_wander's weights), what it reads is what 1ST's frame wait
 * left there just before (the V-blank handler's CD pass), so the C must call at the original's depth relative to that
 * wait (23 Nov 2026). The original pushes a call's stack arguments right before it, where GCC stores them in an area
 * of its frame that every call shares (-maccumulate-outgoing-args, SH's default): these lower r15 by the original's
 * pushes for the calls that follow. Each is a dynamic allocation (the size is hidden from GCC, which would otherwise
 * fold it into the frame); STACK_DOWN's lasts until the function returns, STACK_DOWN_IN's until its block ends.
 * STACK_AT(d): r15 at d below the r15 this function was called with (the original's frame and pushes there), by the
 * frame pointer the allocation makes GCC keep (the static frame's bottom; nothing when that is lower already). */
/* PLATFORM_PC (25 Nov 2026): no stack depths to keep (the stale-stack policy is the platform's), and the pushed-argument
 * calls are ordinary calls (the arguments are 32-bit values on the i686 PC build, as on the SH-2). The Saturn text below
 * is unchanged. */
#ifdef PLATFORM_PC
#define STACK_DOWN(n)           do { } while (0)
#define STACK_DOWN_IN(n, pad)   ((void)0)
#define STACK_AT(d)             do { } while (0)
#define CALL5_PUSHED(f, a, b, c, d, e) \
    (((s32 (*)(s32, s32, s32, s32, s32))(f))((s32)(a), (s32)(b), (s32)(c), (s32)(d), (s32)(e)))
#define CALL6_PUSHED(f, a, b, c, d, e, g) \
    (((s32 (*)(s32, s32, s32, s32, s32, s32))(f))((s32)(a), (s32)(b), (s32)(c), (s32)(d), (s32)(e), (s32)(g)))
#else
#define STACK_DOWN(n) do { u32 n_ = (n); __asm__("" : "+r"(n_)); \
                           __asm__ volatile("" : : "r"(__builtin_alloca(n_)) : "memory"); } while (0)
#define STACK_DOWN_IN(n, pad) u32 pad##_n = (n); __asm__("" : "+r"(pad##_n)); u8 pad[pad##_n]; \
                              __asm__ volatile("" : : "r"(pad) : "memory")
#define STACK_AT(d) do { s32 n_ = (u8 *)__builtin_frame_address(0) - ((u8 *)__builtin_dwarf_cfa() - (d)); \
                         if (n_ > 0) __asm__ volatile("" : : "r"(__builtin_alloca(n_)) : "memory"); } while (0)
/* f(a, b, c, d, e) with e pushed right before the call and popped after it, as SHC's code does: the callee runs 4 below
 * r15 here (23 Nov 2026). The same depth as STACK_DOWN_IN(4) around a call whose fifth argument GCC stores in its frame,
 * without the dynamic allocation (r14 kept as a frame pointer, r15 saved and put back each time: x012_ai_choose was
 * 292 bytes for its 268-byte slot and found no free part below 0x06078000 with WIDE_MONSTER_IDS, EXTENDED_SPECIALS and
 * SCENARIO_BANKS). The callee keeps r8-r14 (SH's convention); r0-r7, PR, MACH, MACL and T are lost */
#define CALL5_PUSHED(f, a, b, c, d, e) ({ \
    register s32 r4_ __asm__("r4") = (s32)(a); register s32 r5_ __asm__("r5") = (s32)(b); \
    register s32 r6_ __asm__("r6") = (s32)(c); register s32 r7_ __asm__("r7") = (s32)(d); register s32 r0_ __asm__("r0"); \
    __asm__ volatile("mov.l %6,@-r15\n\tjsr @%5\n\tnop\n\tadd #4,r15" \
                     : "=r"(r0_), "+r"(r4_), "+r"(r5_), "+r"(r6_), "+r"(r7_) : "r"(f), "r"((s32)(e)) \
                     : "r1", "r2", "r3", "pr", "mach", "macl", "t", "memory"); \
    r0_; })
/* f(a, b, c, d, e, g) with g, then e pushed right before the call and both popped after it: the callee 8 below r15 here */
#define CALL6_PUSHED(f, a, b, c, d, e, g) ({ \
    register s32 r4_ __asm__("r4") = (s32)(a); register s32 r5_ __asm__("r5") = (s32)(b); \
    register s32 r6_ __asm__("r6") = (s32)(c); register s32 r7_ __asm__("r7") = (s32)(d); register s32 r0_ __asm__("r0"); \
    __asm__ volatile("mov.l %7,@-r15\n\tmov.l %6,@-r15\n\tjsr @%5\n\tnop\n\tadd #8,r15" \
                     : "=r"(r0_), "+r"(r4_), "+r"(r5_), "+r"(r6_), "+r"(r7_) : "r"(f), "r"((s32)(e)), "r"((s32)(g)) \
                     : "r1", "r2", "r3", "pr", "mach", "macl", "t", "memory"); \
    r0_; })
#endif

u8 *x012_slot(s16 unit);
u32 x012_field_u32(s32 unit, s32 off);
u32 x012_field_u8(s32 unit, s32 off);
s32 x012_field_s16(s32 unit, s32 off);
u32 x012_ai_bits16(s16 unit);
u32 x012_ai_byte3(s16 unit);
u8 *x012_table(s16 k);
s32 x012_find_boss(void);
u8 *x012_field(s32 unit, s32 off);
s32 x012_range_cell_clear(u8 *range, s16 x, s16 y);
s32 x012_dirs_to_xy(const s16 *dirs, s16 *out, s16 x, s16 y);
s32 x012_weapon_range(s16 unit, s16 *far, s16 *near);
u32 x012_map_height(const u16 *attr, s16 x, s16 y);
s32 x012_mark_weapon_from(s16 unit, s16 x, s16 y, s16 h, s16 *list, u8 *range, const u16 *attr);
s32 x012_mark_spell_range(s16 unit, s16 sp, s16 level, s16 *list, u8 *range, const u16 *attr);
s32 x012_mark_shape(s16 x, s16 y, s16 h, s16 radius, s32 unused, u8 *range, const u16 *attr);
s32 x012_collect(s16 unit, s16 x, s16 y, s16 h, s16 far, s16 near, s16 *list, u8 *range, s16 type, const u16 *attr);
s32 x012_spell_mark(s16 unit, s16 x, s16 y, s16 h, s16 sp, s16 level, s16 *list, u8 *range, const u16 *attr);
s32 x012_side_units(s16 *out, s16 side, u8 front);
s32 x012_occ_mark_big(s16 unit, s16 x, s16 y, s16 mode);
s32 x012_cost_fill(s32 x, s32 y, s32 mp, const u16 *attr, u16 *cost, s16 mode);
s32 x012_path_search(s16 x, s16 y, s16 *dirs, const u16 *cost, const u16 *attr);
s32 x012_region_check(s16 k, s16 *ally_ids, s16 *ally_n, s16 *other_ids, s16 *other_n);
s32 x012_list_spell_targets(s16 unit, s16 sp, s16 level, s16 *out, const u16 *attr);
s32 x012_ai_return_home_ex(s16 unit, u16 *cost, u16 *attr, void *act, void *ctx, s16 mode);
s32 x012_near_point(s16 unit, s16 x, s16 y, s16 px, s16 py, const u16 *cost);
s32 x012_near_mode_target(s16 unit, s16 x, s16 y, s16 mode);
s32 x012_ai_approach(s16 unit, u16 *cost, u16 *attr, void *act, void *ctx, s16 mode);
s32 x012_ai_target_reached(s16 unit, s16 x, s16 y, u16 *cost, u16 *attr, s16 mode);
s32 x012_list_targets_for(s16 unit, s16 sp, s16 level, u16 *cost, const u16 *attr, s16 *cands, s16 *costs);
s32 x012_cell_ok_for_kind(s16 unit, s16 x, s16 y, s16 kind, u16 *cost, u16 *attr);
s32 x012_reach_from_mode_target(s16 unit, s16 x, s16 y, s32 unused, u16 *cost, u16 *attr);
s32 x012_range_cell_set(u8 *range, s16 x, s16 y);
s32 x012_ai_mode(s16 unit);
s32 x012_ai_action_slots(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx);
s32 x012_ai_member_turn(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx);
s32 x012_ai_pick_target(s16 unit, s16 *cands, s16 *scores, s16 n, u16 *cost);
s32 x012_ai_wander(s16 unit, u16 *cost, u16 *attr, s16 *ctx, s16 *xo, s16 *yo, s16 mode);
s32 x012_ai_magic(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx, s16 mode);
s32 x012_ai_heal(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx);
s32 x012_ai_move_and_act(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx, s16 tx, s16 ty, s16 ux, s16 uy,
                         s16 how, s16 mode);
s32 x012_ai_item(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx);
void x012_deploy_monsters(s16 k);
void x012_vote_low_hp_pct(const s16 *ids, s16 n, s16 *votes);

/* ---- small helpers --------------------------------------------------------------------------------------------- */

/* export 62: AI point k (0 or 1; 0x0607BAE8 + 4 k: s16 x, y), the targets the AI's target bytes 0 and 1 name */
ORIG(0x060707F4) s32 x012_ai_set_point(s16 k, s16 x, s16 y)
{
    s16 *p = (s16 *)0x0607BAE8 + k * 2;
    p[0] = x;
    p[1] = y;
    return k * 4;
}

/* a 64 x 64 u16 map set to 0xFFFF */
ORIG(0x0607080C) void x012_map_fill(u16 *m)
{
    s32 i;
    for (i = 0; i <= 0xFFF; i++) *m++ = 0xFFFF;
}

/* the 2,048 u16 at *0x0607B8E8 set to 0xFFFF */
ORIG(0x06070824) void x012_table_fill(void)
{
    s32 i;
    for (i = 0; i <= 0x7FF; i++) (*(u16 **)0x0607B8E8)[i] = 0xFFFF;
}

/* export 1: every cell of a range map 0xFF (each through export 2) */
ORIG(0x06070E3C) s32 x012_range_clear(u8 *range)
{
    s16 x, y;
    for (y = 0; y <= 63; y++)
        for (x = 0; x <= 63; x++) x012_range_cell_clear(range, x, y);
    return CELL(63, 63);
}

/* export 2: a range-map cell 0xFF (unreachable); returns its index */
ORIG(0x06070E84) s32 x012_range_cell_clear(u8 *range, s16 x, s16 y)
{
    s32 i = CELL(x, y);
    range[i] = 0xFF;
    return i;
}

/* export 3: a range-map cell 1 (reachable); returns its index */
ORIG(0x06070E98) s32 x012_range_cell_set(u8 *range, s16 x, s16 y)
{
    s32 i = CELL(x, y);
    range[i] = 1;
    return i;
}

/* export 4: a range map from a cost map: cleared, then 1 where the cost isn't 0xFFFF. Returns the last cell's index
 * when it was reachable, else twice that (the original's leftover r0) */
ORIG(0x06070EAC) s32 x012_range_from_cost(u8 *range, const u16 *cost)
{
    s16 x, y;
    s32 r = 0;
    x012_range_clear(range);
    for (y = 0; y <= 63; y++)
        for (x = 0; x <= 63; x++) {
            r = CELL(x, y) * 2;
            if (cost[CELL(x, y)] != 0xFFFF) r = x012_range_cell_set(range, x, y);
        }
    return r;
}

/* (x, y) on the 64 x 64 map: 1, else 0 */
ORIG(0x06071848) s32 x012_on_map(s32 x, s32 y)
{
    if ((u16)x > 63) return 0;
    if ((u16)(s16)y > 63) return 0;
    return 1;
}

/* a path's direction codes (-1 ended) reversed in place, each turned around (0-3: ^2; 4-7: 11 - d; others -1);
 * returns -1 (the original's r0 on every path) */
ORIG(0x06071868) s32 x012_path_reverse(s16 *dirs)
{
    s16 buf[256], n, k, j = 0;
    u16 d;
    for (n = 0; dirs[n] != -1; n++) buf[n] = dirs[n];
    for (k = n - 1; k >= 0; k--) {
        d = buf[k];
        dirs[j++] = d > 7 ? -1 : d < 4 ? d ^ 2 : 11 - d;
    }
    return -1;
}

/* the cost map's value at (x, y) */
ORIG(0x06071908) u32 x012_cost_at(s16 x, s16 y, const u16 *cost)
{
    return cost[CELL(x, y)];
}

/* export 54: the occupancy map (*0x0607B9F0, 64 x 64 unit ids) all 0xFF; returns the last index */
ORIG(0x06072FBC) s32 x012_occ_clear(void)
{
    s16 x, y;
    for (y = 0; y <= 63; y++)
        for (x = 0; x <= 63; x++) (*(u8 **)0x0607B9F0)[x * 64 + y] = 0xFF;
    return 63 * 64 + 63;
}

/* export 56: the unit at (x, y) in the occupancy map; 0xFF off the map */
ORIG(0x060731D4) u32 x012_occ_get(s16 x, s16 y)
{
    if (!(s16)x012_on_map(x, y)) return 0xFF;
    return (*(u8 **)0x0607B9F0)[CELL(x, y)];
}

/* a spell level's reach (spell row +4 + 4 (level - 1): high nibble the farthest, low the nearest); returns the
 * nearest */
ORIG(0x060733FC) s32 x012_spell_reach(s16 sp, s16 level, s16 *far, s16 *near)
{
    u8 *p = x002_spell_row_stub(sp) + (level - 1) * 4 + 4;
    *far = *p >> 4;
    return *near = *p & 15;
}

/* a spell's type (row +0: 1 attack, 2 heal) */
ORIG(0x0607343C) u32 x012_spell_type(s16 sp)
{
    return *x002_spell_row_stub(sp);
}

/* an item's reach: that of the spell it casts (row +22, level row +23); -1 for both when it casts none (then the
 * item row's address is left in r0, returned) */
ORIG(0x06073450) u32 x012_item_reach(s32 kind, s16 *far, s16 *near)
{
    u8 *e = x002_item_row_stub(kind & ITEM_ID_MASK);
    if (!SPELL_ITEM(e, kind)) {
        *near = -1;
        *far = -1;
        return (u32)e;
    }
    return x012_spell_reach(SPELL_ITEM(e, kind), e[23], far, near);
}

/* a unit's placement slot's byte 35 + 3 k (25 + 3 k of its table entry) */
ORIG(0x06073954) u32 x012_slot_b35(s16 unit, s16 k)
{
#ifdef PLATFORM_PC
    /* a unit the AI drives with no slot (x012_slot 0) reads 0x50 on a Saturn: the BIOS ROM (0x20 at 0x00000050 in all
     * six dumps; PC memory there is 0). Only that mode-15 address is known, other modes read the plain null offset */
    if (!x012_slot(unit) && k == 15) return 0x20;
#endif
    return x012_slot(unit)[35 + k * 3];
}

/* a unit's placement slot's byte 36 + 3 k */
ORIG(0x0607397C) u32 x012_slot_b36(s16 unit, s16 k)
{
#ifdef PLATFORM_PC
    if (!x012_slot(unit) && k == 15) return 0x00;           /* the BIOS byte at 0x00000051 (see x012_slot_b35) */
#endif
    return x012_slot(unit)[36 + k * 3];
}

/* ---- the AI word (record +0x74): bits 0-3 the AI mode (15 default), 4 a flag, 8-11 the trigger mask, 12-14, 15,
 *      16-17, 24-31 a byte the strategies set ----------------------------------------------------------------------- */

#define AI_WORD(u) x012_field_u32(u, -12)
#define AI_PUT(u, w) (*(u32 *)x012_field(u, -12) = (w))

ORIG(0x06073C3C) u32 x012_ai_bits12(s16 unit)
{
    return (AI_WORD(unit) >> 12) & 7;
}

ORIG(0x06073C58) void x012_ai_set_bits12(s16 unit, s16 v)
{
    u32 w = (AI_WORD(unit) & 0xFFFF8FFF) | (v << 12);
    AI_PUT(unit, w);
}

/* the AI mode (0-3 the order sets, 15 default) */
ORIG(0x06073C9C) s32 x012_ai_mode(s16 unit)
{
    return AI_WORD(unit) & 15;
}

/* export 37: the AI mode set (the value ORed in as given); returns the AI word's address */
ORIG(0x06073CB0) u32 *x012_ai_set_mode(s16 unit, s16 mode)
{
    u32 w = (AI_WORD(unit) & ~15) | mode;
    u32 *p = (u32 *)x012_field(unit, -12);
    *p = w;
    return p;
}

ORIG(0x06073CEC) u32 x012_ai_bit4(s16 unit)
{
    return (AI_WORD(unit) >> 4) & 1;
}

/* bit 4 "set": v << 4 ORed in, then bit 4 cleared (it can't set the bit; the original's) */
ORIG(0x06073D04) void x012_ai_set_bit4(s16 unit, s16 v)
{
    u32 w = ((v << 4) | AI_WORD(unit)) & ~0x10;
    AI_PUT(unit, w);
}

/* export 41: the trigger mask (bits 8-11) */
ORIG(0x06073D98) u32 x012_ai_trigger_mask(s16 unit)
{
    return (AI_WORD(unit) >> 8) & 15;
}

/* export 42: the trigger mask set; returns the AI word's address */
ORIG(0x06073DB0) u32 *x012_ai_set_trigger_mask(s16 unit, s16 m)
{
    u32 w = (AI_WORD(unit) & 0xFFFFF0FF) | (m << 8);
    u32 *p = (u32 *)x012_field(unit, -12);
    *p = w;
    return p;
}

ORIG(0x06073DF0) u32 x012_ai_bits16(s16 unit)
{
    return (AI_WORD(unit) >> 16) & 3;
}

ORIG(0x06073E08) void x012_ai_set_bits16(s16 unit, s16 v)
{
    u32 w = (AI_WORD(unit) & 0xFFFCFFFF) | (v << 16);
    AI_PUT(unit, w);
}

ORIG(0x06073E4C) u32 x012_ai_byte3(s16 unit)
{
    return AI_WORD(unit) >> 24;
}

/* export 72: byte 3 set; returns the AI word's address */
ORIG(0x06073E64) u32 *x012_ai_set_byte3(s16 unit, s16 v)
{
    u32 w = (AI_WORD(unit) & 0x00FFFFFF) | (v << 24);
    u32 *p = (u32 *)x012_field(unit, -12);
    *p = w;
    return p;
}

ORIG(0x06073EA8) u32 x012_ai_bit15(s16 unit)
{
    return (AI_WORD(unit) >> 15) & 1;
}

ORIG(0x06073EC4) void x012_ai_set_bit15(s16 unit, s16 v)
{
    u32 w = (AI_WORD(unit) & 0xFFFF7FFF) | ((((u32)v << 8) >> 1) << 8);
    AI_PUT(unit, w);
}

/* ---- placement-slot AI data ------------------------------------------------------------------------------------ */

/* export 36: trigger k's action (slot +20 + 4 k, low nibble) */
ORIG(0x06073F0C) u32 x012_trigger_action(s16 unit, s16 k)
{
    return x012_slot(unit)[20 + k * 4] & 15;
}

/* export 38: trigger k's parameter (slot +21 + 4 k) */
ORIG(0x06073F30) u32 x012_trigger_param(s16 unit, s16 k)
{
    return x012_slot(unit)[21 + k * 4];
}

/* the slot's byte 16 (flags: 0x10 boss) */
ORIG(0x06074284) u32 x012_slot_b16(s16 unit)
{
    return x012_slot(unit)[16];
}

/* the current AI mode's parameter (slot +37 + 3 mode); 0 in the default mode 15 */
ORIG(0x0607429C) u32 x012_mode_param(s16 unit)
{
    s16 m = x012_ai_mode(unit);
    if (m == 15) return 0;
    return x012_slot(unit)[37 + m * 3];
}

/* ---- the attribute map ----------------------------------------------------------------------------------------- */

/* export 12: a cell's height (the attribute's high byte) */
ORIG(0x06074370) u32 x012_map_height(const u16 *attr, s16 x, s16 y)
{
    return ((const u8 *)attr)[(s16)(CELL(x, y) * 2)];
}

/* export 11: a cell's terrain (low nibble) */
ORIG(0x06074388) s32 x012_map_terrain(const u16 *attr, s16 x, s16 y)
{
    return *(const s16 *)((const u8 *)attr + (s16)(CELL(x, y) * 2)) & 15;
}

/* a cell marked blocked (0x80) */
ORIG(0x060743A0) void x012_cell_block(u16 *attr, s16 x, s16 y)
{
    attr[(s16)CELL(x, y)] |= 0x80;
}

/* a cell's blocked mark cleared */
ORIG(0x060743BC) void x012_cell_unblock(u16 *attr, s16 x, s16 y)
{
    attr[(s16)CELL(x, y)] &= 0xFF7F;
}

/* ---- record fields (record + 0x80 + off; X002 export 11) ------------------------------------------------------- */

ORIG(0x0607AE34) u8 *x012_field(s32 unit, s32 off)
{
    return x002_record_stub(unit) + off + 0x80;
}

ORIG(0x0607AE50) u32 x012_field_u16(s32 unit, s32 off)
{
    return *(u16 *)x012_field(unit, off);
}

ORIG(0x0607AE64) u32 x012_field_u8(s32 unit, s32 off)
{
    return *x012_field(unit, off);
}

ORIG(0x0607AE78) s32 x012_field_s16(s32 unit, s32 off)
{
    return *(s16 *)x012_field(unit, off);
}

ORIG(0x0607AE8C) s32 x012_field_s8(s32 unit, s32 off)
{
    return *(s8 *)x012_field(unit, off);
}

/* (the same as 0x0607AEB4) */
ORIG(0x0607AEA0) u32 x012_field_u32b(s32 unit, s32 off)
{
    return *(u32 *)x012_field(unit, off);
}

ORIG(0x0607AEB4) u32 x012_field_u32(s32 unit, s32 off)
{
    return *(u32 *)x012_field(unit, off);
}

/* ---- battle tables (BATTLE_TABLES.md): table k = an s16 count, then 52-byte entries from +10. An entry (its
 *      "slot"): +0 s16 code (91 a guest character, -3 an alternate entry, -1 unused, else a monster), +2 s16 (-1: not
 *      placed), +12 the guest's character id, +16 flags (0x10 boss), +20 four triggers {action, param, ...}, +35
 *      per-mode bytes (3 a mode), +48 s16 flags (0x40 inert), +50 s16 the AI's target unit / an event flag ----------- */

#define ENTRY_AT(t, i) ((t) + (i) * 52)
#define E_CODE(e)  (*(s16 *)((e) + 10))
#define E_PLACED(e) (*(s16 *)((e) + 12))
#define E_CHAR(e)  ((e)[22])

/* the active table: for battle ids above 109 game state +0x102; else the first of tables 1-4 the scene has; 0 */
ORIG(0x06075F0C) s32 x012_active_table(void)
{
    u8 *g = GS;
    u32 *p;
    s16 i;
    if (*(s16 *)(g + 24) > 109) return g[0x102];
    p = SCENE_TABLES;
    for (i = 0; i <= 3; i++)
        if (p[i]) return (s16)(i + 1);
    return 0;
}

/* table k as the battle uses it: 5 in place of the active table while flag 0x244 is set */
ORIG(0x06075F58) s32 x012_table_index(s16 k)
{
    if (k == (s16)x012_active_table() && x002_flag_stub(0x244)) k = 5;
    return k;
}

/* battle table k's address (P+0[k - 1], through 0x06075F58); for battle ids above 109 0 for all but the active
 * group's */
ORIG(0x06075F88) u8 *x012_table(s16 k)
{
    u8 *g = GS;
    u32 *p;
    if (*(s16 *)(g + 24) > 109 && k != g[0x102]) return 0;
    p = SCENE_TABLES;
    return (u8 *)p[x012_table_index(k) - 1];
}

/* export 46: does the unit have a placement slot */
ORIG(0x060757FC) s32 x012_has_slot(s16 unit)
{
    return x012_slot(unit) ? 1 : 0;
}

/* export 9: bit k set for each table k + 1 (0-3) the battle has */
ORIG(0x060759EC) u32 x012_tables_mask(void)
{
    u8 m = 0;
    s16 k;
    for (k = 0; k <= 3; k++)
        if (x012_table(k + 1)) m |= s1st_shl(1, k);
    return m;
}

s32 x012_is_boss(s16 unit);

/* export 27: the first monster 0x80-0xBB that is a boss, else 0x80 */
ORIG(0x06075A3C) s32 x012_find_boss(void)
{
    s16 i, u;
    for (i = 0; i <= 59; i++) {
        u = 0x80 + i;
        if ((s16)x012_is_boss(u) == 1) return u;
    }
    return 0x80;
}

/* export 57: a boss: not on side 0 and slot flag 0x10 */
ORIG(0x06075A7C) s32 x012_is_boss(s16 unit)
{
    u8 *s;
    if (!x002_record_stub(unit)[0x97]) return 0;
    s = x012_slot(unit);
    if (!s) return 0;
    return (s[16] & 0x10) ? 1 : 0;
}

/* OPT_SCENARIO_BANKS: S2's battle 69 (X1BTL229): a character, or a monster of side 0, is looked up as the stand-in
 * 0x84-0x8A whose record +8 names it (the scene's hook 27, X1BTL229 0x06061668, puts each of S1's characters it fields
 * on a stand-in's cell, with its AI, side and front, takes the stand-in off and links it by +8): S2 X012 0x060760E0,
 * which S2's slot look-up (0x06075870) and unit -> table (0x06075B1C) call first in battle 69, as S3's look-up calls
 * the scene's hook 44 (none in S2's files: BANK_BT_SLOTS_40); S2_BATTLE_RULES.md case H */
#if OPT_SCENARIO_BANKS
#define S2_BATTLE69()       (BANK_BATTLE_S2 && *(s16 *)(GS + 24) == 69)
#define S2_STANDIN(u)       do { s16 s_; if (S2_BATTLE69() && !(x012_field_u8(u, 23) && (u) > 127))           \
                                 for (s_ = 0x84; s_ <= 0x8A; s_++)                                            \
                                     if (x002_record_stub(s_)[8] == (u8)(u)) { (u) = s_; break; } } while (0)
#endif

/* export 66: the table (1-4) a unit was placed from: a character by the guest entries (code 91, +12 its id), a
 * monster by counting 0x80 on over the placed entries with another code above -1; -1 if none */
ORIG(0x06075AC0) s32 x012_home_table(s16 unit)
{
    s16 k, i, n, mon = 0, code;
    u8 *t, *e;
#if OPT_SCENARIO_BANKS
    S2_STANDIN(unit);                                    /* (above) */
#endif
    for (k = 0; k <= 3; k++) {
        t = x012_table(k + 1);
        if (!t) continue;
        n = *(s16 *)t;
        for (i = 0; i < n; i++) {
            e = ENTRY_AT(t, i);
            code = E_CODE(e);
            if (code <= -1) continue;
            if (E_PLACED(e) <= -1) continue;
            if (code == 91) {
                if (E_CHAR(e) == unit) return k + 1;
            } else {
                if (0x80 + mon == unit) return k + 1;
                mon++;
            }
        }
    }
    return -1;
}

/* export 67: the first monster id of a table: 0x80 + the monsters (placed, code above -1, not 91) of the tables
 * before it */
ORIG(0x06075B6C) s32 x012_table_first_monster(s16 table)
{
    s16 last = table - 1, k, i, n, mon = 0, code;
    u8 *t, *e;
    for (k = 0; k <= 3; k++) {
        if (k == last) break;
        t = x012_table(k + 1);
        if (!t) continue;
        n = *(s16 *)t;
        for (i = 0; i < n; i++) {
            e = ENTRY_AT(t, i);
            code = E_CODE(e);
            if (code > -1 && E_PLACED(e) > -1 && code != 91) mon++;
        }
    }
    return (s16)(0x80 + mon);
}

/* a table's count less 12 */
ORIG(0x06075C04) s32 x012_table_count12(s16 k)
{
    return (s16)(*(s16 *)x012_table(k) - 12);
}

/* a unit's alternate slot in table k (entries with code -3): a character's by its id (+12); a monster's by the
 * scene's hook 43 (an entry index, -1 none), else by its rank among its home table's monsters; 0 if none */
ORIG(0x06075C1C) u8 *x012_alt_slot(s16 unit, s16 k)
{
    u8 *t = x012_table(k);
    s16 n, i, idx, cnt;
    s32 h;
    if (!t) return 0;
    if (unit <= 127) {
        n = *(s16 *)t;
        for (i = 0; i < n; i++)
            if (E_CODE(ENTRY_AT(t, i)) == -3 && E_CHAR(ENTRY_AT(t, i)) == unit) return ENTRY_AT(t, i) + 10;
        return 0;
    }
    h = BANK_BATTLE_SLOTS_40 ? -1 : (s16)scene_hook43(unit, k);   /* OPT_SCENARIO_BANKS: no slot 43 (banks.h) */
    if (h != -1) return ENTRY_AT(t, h) + 10;
    idx = unit - x012_table_first_monster((s16)x012_home_table(unit));
    n = *(s16 *)t;
    for (i = 0, cnt = -1; i < n; i++)
        if (E_CODE(ENTRY_AT(t, i)) == -3 && ++cnt == idx) return ENTRY_AT(t, i) + 10;
    return 0;
}

/* a unit's placement slot (its table entry + 10), after the scene's id remap (hook 44): when its home table isn't the
 * active scenario's (game state +0x101), its alternate slot there if any; a character's guest entry (code 91,
 * placed, +12 its id); a monster's by counting 0x80 on over the placed entries (code above -1, not 91); 0 */
ORIG(0x06075818) u8 *x012_slot(s16 unit)
{
    s32 u = BANK_BATTLE_SLOTS_40 ? unit : scene_hook44(unit);     /* OPT_SCENARIO_BANKS: no slot 44 (banks.h) */
    s16 k, i, n, code, mon;
    u8 *t, *e, *r;
#if OPT_SCENARIO_BANKS
    S2_STANDIN(u);                                       /* S2's battle 69 (x012_home_table) */
#endif
    if ((s16)x012_home_table(u) != GS[0x101]) {
        r = x012_alt_slot(u, GS[0x101]);
        if (r) return r;
    }
    if (u <= 127) {
        for (k = 0; k <= 3; k++) {
            t = x012_table(k + 1);
            if (!t) continue;
            n = *(s16 *)t;
            for (i = 0; i < n; i++) {
                e = ENTRY_AT(t, i);
                if (E_CODE(e) == 91 && E_PLACED(e) > -1 && E_CHAR(e) == u) return e + 10;
            }
        }
        return 0;
    }
    mon = 0x80;
    for (k = 0; k <= 3; k++) {
        t = x012_table(k + 1);
        if (!t) continue;
        n = *(s16 *)t;
        for (i = 0; i < n; i++) {
            e = ENTRY_AT(t, i);
            code = E_CODE(e);
            if (code <= -1 || code == 91) continue;
            if (E_PLACED(e) <= -1) continue;
            if (mon == u) return e + 10;
            mon++;
        }
    }
    return 0;
}

/* export 34: the slot's flags (+48; 0x40 inert, not counted for victory); 0 without a slot */
ORIG(0x06075ECC) s32 x012_slot_flags(s16 unit)
{
    u8 *s = x012_slot(unit);
    return s ? *(s16 *)(s + 48) : 0;
}

/* export 44: the slot's parameter (+50: the AI's target unit; scripts use it as a per-monster flag) */
ORIG(0x06075EEC) s32 x012_slot_param(s16 unit)
{
    u8 *s = x012_slot(unit);
    return s ? *(s16 *)(s + 50) : 0;
}

/* ---- AI targets: a target byte names a cell -------------------------------------------------------------------- */

#define AI_POINT0 ((s16 *)0x0607BAE8)
#define AI_POINT1 ((s16 *)0x0607BAEC)
#define U_HP(u)   x012_field_s16(u, 2)          /* record +0x82 */
#define U_X(u)    x012_field_u8(u, -4)          /* +0x7C */
#define U_Y(u)    x012_field_u8(u, -2)          /* +0x7E */

/* what a target byte is: 0 a unit (0-49, 128-160) or AI point 0-2, 1 a point of the table (50-82), 2 a point of the
 * table by AI field 16 (192-224), else 1 */
ORIG(0x06073A20) s32 x012_target_kind(s16 v)
{
    if (v <= 49) return 0;
    if ((u16)(v - 128) <= 32) return 0;
    if ((u16)(v - 50) <= 32) return 1;
    if ((u16)(v - 192) <= 32) return 2;
    return 1;
}

/* the default target: a monster's is AI point 1 (returns 1); a player unit's the first boss's cell (returns the
 * boss; -1 when it is down) */
ORIG(0x060739A4) s32 x012_ai_default_target(s16 unit, s16 *x, s16 *y)
{
    s16 b;
    if (x002_record_stub(unit)[0x97]) {
        *x = AI_POINT1[0];
        *y = AI_POINT1[1];
        return 1;
    }
    b = x012_find_boss();
    if (U_HP(b) <= 0) return -1;
    *x = U_X(b);
    *y = U_Y(b);
    return b;
}

/* target byte v's cell for a unit (returns v; the default target's result when v names nothing): 0 and 1 the AI
 * points; 2 the slot's target unit (+50); 3-49 and 128-160 that unit (while its HP is above 0); 50-82 the active
 * table's points (+0xBBA + 4 (v - 50)); 192-224 its points by AI field 16 (+0xC40 + 4 field + 22 (v - 192)); a point
 * with x -1 is none */
ORIG(0x06073ACC) s32 x012_ai_target(s16 unit, s16 v, s16 *x, s16 *y)
{
    u8 *t = x012_table(GS[0x101]), *p;
    s16 k = x012_target_kind(v), u;
    if (k == 1) {
        p = t + (s16)(v - 50) * 4;
        *x = *(s16 *)(p + 0xBBA);
        *y = *(s16 *)(p + 0xBBC);
        if (*x != -1) return v;
    } else if (k > 1) {
        if (k != 2) return v;
        p = t + (s16)x012_ai_bits16(unit) * 4 + (s16)(v - 192) * 22;
        *x = *(s16 *)(p + 0xC40);
        *y = *(s16 *)(p + 0xC42);
        if (*x != -1) return v;
    } else {
        if (k != 0) return v;
        if (v == 0) {
            *x = AI_POINT0[0];
            *y = AI_POINT0[1];
            return v;
        }
        if (v == 1) {
            *x = AI_POINT1[0];
            *y = AI_POINT1[1];
            return v;
        }
        u = v == 2 ? *(s16 *)(x012_slot(unit) + 50) : v;
        if (U_HP(u) > 0) {
            *x = U_X(u);
            *y = U_Y(u);
            return v;
        }
    }
    return (s16)x012_ai_default_target(unit, x, y);
}

/* the target of the unit's current AI mode (slot byte 35 + 3 mode; 0xFF none, returned); the default in mode 15 */
ORIG(0x06073A5C) s32 x012_ai_mode_target(s16 unit, s16 *x, s16 *y)
{
    s16 m = x012_ai_mode(unit), v;
    if (m == 15) return (s16)x012_ai_default_target(unit, x, y);
    v = x012_slot_b35(unit, m);
    if (v == 0xFF) return 0xFF;
    return (s16)x012_ai_target(unit, v, x, y);
}

/* AI bit 5 */
ORIG(0x06073D40) u32 x012_ai_bit5(s16 unit)
{
    return (AI_WORD(unit) >> 5) & 1;
}

/* bit 5 "set": v << 5 ORed in, then bit 5 cleared (as bit 4's) */
ORIG(0x06073D5C) void x012_ai_set_bit5(s16 unit, s16 v)
{
    u32 w = ((v << 5) | AI_WORD(unit)) & ~0x20;
    AI_PUT(unit, w);
}

/* every cell's blocked mark cleared */
ORIG(0x06074554) void x012_unblock_all(u16 *attr)
{
    s16 x, y;
#if OPT_FIX_SLOWDOWN
    {
        /* OPT_FIX_SLOWDOWN: the same 4,096 halfwords each with bit 7 cleared, two at a time as words (4,096 calls of x012_cell_unblock were
         * about 170,000 cycles); an attribute table on a halfword boundary starts with one halfword, as the words must be aligned */
        u16 *h = attr;
        u32 *w;
        s32 i, n = 4096;
        if ((u32)h & 2) {
            *h++ &= 0xFF7F;
            n--;
        }
        w = (u32 *)h;
        for (i = n >> 3; i > 0; i--, w += 4) {
            w[0] &= 0xFF7FFF7F;
            w[1] &= 0xFF7FFF7F;
            w[2] &= 0xFF7FFF7F;
            w[3] &= 0xFF7FFF7F;
        }
        for (i = (n >> 1) & 3; i > 0; i--, w++) *w &= 0xFF7FFF7F;
        if (n & 1) *(u16 *)w &= 0xFF7F;
        return;
    }
#endif
    for (y = 0; y <= 63; y++)
        for (x = 0; x <= 63; x++) x012_cell_unblock(attr, x, y);
}

/* ---- triggers: 4 at slot +19 + 4 k {condition (0xFF none; bit 7 a region), action, param, ...} --------------- */

/* any trigger set */
ORIG(0x06076844) s32 x012_has_triggers(s16 unit)
{
    u8 *s = x012_slot(unit);
    s16 k;
    if (!s) return 0;
    for (k = 0; k <= 3; k++)
        if (s[19 + k * 4] != 0xFF) return 1;
    return 0;
}

/* trigger 0 set */
ORIG(0x06076888) s32 x012_has_trigger0(s16 unit)
{
    u8 *s = x012_slot(unit);
    if (!s) return 0;
    return s[19] != 0xFF ? 1 : 0;
}

/* a trigger has fired (the trigger mask isn't 0) */
ORIG(0x060768B4) s32 x012_triggered(s16 unit)
{
    return (s16)x012_ai_trigger_mask(unit) ? 1 : 0;
}

/* export 40: a set trigger whose condition has bit 7 set (a region that holds only while a unit is inside it:
 * 0x06076740) */
ORIG(0x06076EC4) s32 x012_has_region_triggers(s16 unit)
{
    u8 *s = x012_slot(unit);
    s16 k;
    u8 c;
    if (!s) return 0;
    for (k = 0; k <= 3; k++) {
        c = s[19 + k * 4];
        if (c != 0xFF && (c & 0x80)) return 1;
    }
    return 0;
}

/* ---- move scores ----------------------------------------------------------------------------------------------- */

/* HP after d damage, at least 0 */
ORIG(0x060771E8) s32 x012_hp_after(s16 unit, s16 d)
{
    s16 v = (s16)U_HP(unit) - d;
    return v >= 0 ? v : 0;
}

/* the AI's attack scores (the table 0x0607BA04 by difficulty and class, 0x06077048): for attacking victim with hp
 * left after it by attacker. By distance: (576 - 2 dist) / 32 (at least 0), +1 when the victim is the force's leader,
 * +1, plus the scene's hook 40 (attacker, victim), a byte */
ORIG(0x06077210) s32 x012_score_distance(s16 victim, s32 hp, s16 attacker, s16 dist)
{
    s16 sc = (0x240 - dist * 2) / 32;
    if (sc < 0) sc = 0;
    if ((s16)x002_leader_stub() == victim) sc++;
    sc++;
    return (s16)((u8)scene_hook40(attacker, victim) + sc);
}

/* by focus: 1 (16 for a kill), +2 when the attacker's AI byte 3 names the victim, plus hook 40 */
ORIG(0x06077280) s32 x012_score_focus(s16 victim, s16 hp, s16 attacker)
{
    s16 sc = hp ? 1 : 16;
    if ((s16)x012_ai_byte3(attacker) == victim) sc += 2;
    return (s16)((u8)scene_hook40(attacker, victim) + sc);
}

/* by max HP: 1 (16 for a kill), +1 when the hp left is at most the victim's max HP (+0x10) / 5 */
ORIG(0x0607738C) s32 x012_score_max_hp(s16 victim, s16 hp)
{
    s16 sc = hp ? 1 : 16;
    if ((s16)((s16)x012_field_s16(victim, -112) / 5) >= hp) sc++;
    return sc;
}

/* ---- paths and target lists through spells and items ----------------------------------------------------------- */

/* export 30: a path's direction codes from the unit's cell to (x, y) into dirs (export 23, then turned into the
 * walking order); -1 -1 for none. Returns -1 */
ORIG(0x060712B8) s32 x012_path_dirs(s32 unused, s16 x, s16 y, s16 *dirs, const u16 *cost, const u16 *attr)
{
    if ((s16)x012_path_search(x, y, dirs, cost, attr) == -1) {
        dirs[0] = -1;
        dirs[1] = -1;
        return -1;
    }
    return x012_path_reverse(dirs);
}

/* export 31: a path to (x, y) as waypoints (export 23 into 0x0607BB00, then converted) */
ORIG(0x060712FC) s32 x012_path_xy(s16 x, s16 y, s16 *xy_out, const u16 *cost, const u16 *attr)
{
    x012_path_search(x, y, (s16 *)0x0607BB00, cost, attr);
    return x012_dirs_to_xy((s16 *)0x0607BB00, xy_out, (u16)x, (u16)y);
}

/* export 15: an item's reach marked: its spell (row +22) at its level (+23), through export 14 */
ORIG(0x060721C0) s32 x012_mark_item_range(s16 unit, s16 item, s16 *list, u8 *range, const u16 *attr)
{
    u8 *e = x002_item_row_stub(item & ITEM_ID_MASK);
    return (s16)x012_mark_spell_range(unit, SPELL_ITEM(e, item), e[23], list, range, attr);
}

/* export 19: an item's targets: its spell's, through export 18 */
ORIG(0x060722F0) s32 x012_list_item_targets(s16 unit, s16 item, s16 *out, const u16 *attr)
{
    u8 *e = x002_item_row_stub(item & ITEM_ID_MASK);
    return (s16)x012_list_spell_targets(unit, SPELL_ITEM(e, item), e[23], out, attr);
}

/* the scene's AI override for a unit (hook 19: 1 handled) */
ORIG(0x060787A0) s32 x012_ai_override(s16 unit, s32 cost, s32 attr, s32 act, s32 ctx)
{
    return (s16)scene_hook19(unit, cost, attr, act, ctx);
}

/* export 32: export 53 with mode 1 */
ORIG(0x0607AC74) s32 x012_ai_return_home(s16 unit, u16 *cost, u16 *attr, void *act, void *ctx)
{
    return (s16)x012_ai_return_home_ex(unit, cost, attr, act, ctx, 1);
}

/* the scene's P+12 array's entry i (u16; 0 without the array) */
ORIG(0x06074038) u32 x012_p12(s16 i)
{
    u16 *a = *(u16 **)(SCENE_P + 12);
    if (!a) return 0;
    return a[i];
}

/* the scene's P+16 array's entry i */
ORIG(0x06074058) u32 x012_p16(s16 i)
{
    u16 *a = *(u16 **)(SCENE_P + 16);
    if (!a) return 0;
    return a[i];
}

/* two small records reset: p {99, 0, 0, 0, -1}, q {-1, -1} */
ORIG(0x06074348) void x012_reset_pair(s16 *p, s16 *q)
{
    p[0] = 99;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = -1;
    q[0] = -1;
    q[1] = -1;
}

/* a record's current stats from its base: max HP (+0x10) at least 1, HP to it, MP (+0x84) to max MP, +0x85..+0x8C
 * from +0x14..+0x1B, the resistances +0x8D..+0x94 from +0x1C..+0x23 */
ORIG(0x060754F8) void x012_stats_from_base(u8 *r)
{
    s16 i;
    if (*(s16 *)(r + 16) <= 0) *(s16 *)(r + 16) = 1;
    *(s16 *)(r + 0x82) = *(s16 *)(r + 16);
    r[0x84] = r[18];
    r[0x85] = r[20];
    r[0x86] = r[21];
    r[0x87] = r[22];
    r[0x88] = r[23];
    r[0x89] = r[24];
    r[0x8A] = r[25];
    r[0x8B] = r[26];
    r[0x8C] = r[27];
    for (i = 0; i <= 7; i++) r[0x8D + i] = r[28 + i];
}

/* n bytes copied */
ORIG(0x06077910) void x012_copy_bytes(const u8 *src, u8 *dst, s16 n)
{
    s16 i;
    for (i = 0; i < n; i++) *dst++ = *src++;
}

/* ---- the flood fill's data: the terrain cost table 0x0607FF10 (16 u16 by terrain nibble), the height factors
 *      0x0607FB00 (u32 by height difference + 128: bit 0 needs movement flag 0x40, the rest x cost >> 13), and a
 *      bucket queue: buckets *0x0607B8E8 (2,048 u16 heads by cost x 2 & 0xFFF), next 0x0607BB00 and prev 0x0607DB00
 *      (u16 by cell x 2; a prev below 0 is -2 - its bucket's offset) ------------------------------------------------- */

#define COST_TABLE ((u16 *)0x0607FF10)
#define HEIGHT_F   ((u32 *)0x0607FB00)
#define Q_BUCKETS  (*(u8 **)0x0607B8E8)
#define Q_NEXT     ((u8 *)0x0607BB00)
#define Q_PREV     ((u8 *)0x0607DB00)

/* the terrain cost table: 64 for every terrain, impassable (0xFFFF) for terrain 0 */
ORIG(0x06070928) void x012_cost_table_init(void)
{
    u16 *t = COST_TABLE;
    s32 i;
    for (i = 0; i <= 15; i++) *t++ = 64;
    COST_TABLE[0] = 0xFFFF;
}

/* a cell (its offset, cell x 2) queued at cost: in front of its bucket's list; returns the bucket table */
ORIG(0x06070948) u8 *x012_q_push(s32 off, s32 cost)
{
    s32 b = (cost * 2) & 0xFFF;
    s16 head = *(s16 *)(Q_BUCKETS + b);
    *(s16 *)(Q_NEXT + off) = head;
    if (head != -1) *(s16 *)(Q_PREV + head) = off;
    *(s16 *)(Q_PREV + off) = -b - 2;
    *(s16 *)(Q_BUCKETS + b) = off;
    return Q_BUCKETS;
}

/* a cell taken out of its bucket's list; returns its successor (-1 none) */
ORIG(0x06070988) s32 x012_q_remove(s32 off)
{
    s16 prev = *(s16 *)(Q_PREV + off), next = *(s16 *)(Q_NEXT + off);
    if (prev < 0) *(s16 *)(Q_BUCKETS - (prev + 2)) = next;
    else *(s16 *)(Q_NEXT + prev) = next;
    if (next != -1) *(s16 *)(Q_PREV + next) = prev;
    return next;
}

/* a straight step's cost onto a cell (its offset) for a mover whose attribute word is `mv` (high byte its height,
 * 0x40 a flag): 0xFFFF blocked (0x80) or impassable; else the terrain's cost x the height factor >> 13, at least 1;
 * a factor with bit 0 set needs flag 0x40 in both the cell and the mover */
ORIG(0x060709C4) u32 x012_step_cost(s32 off, u32 mv, const u16 *cost, const u16 *attr)
{
    s32 a = *(s16 *)((const u8 *)attr + off), d;
    u32 c, r;
    s32 h = (u8)(mv >> 8) - 128;
    if (a & 0x80) return 0xFFFF;
    c = cost[a & 15];
    if (c == 0xFFFF) return c;
    d = ((u16)a >> 8) - h;
    if ((HEIGHT_F[d] & 1) && !(a & mv & 0x40)) return 0xFFFF;
    r = (HEIGHT_F[d] * c) >> 13;
    return r ? r : 1;
}

/* the same for a diagonal step: also 0xFFFF on terrain 0 (low byte 0); the cost x 362 / 256 (16 bits) */
ORIG(0x06070A44) u32 x012_step_cost_diag(s32 off, u32 mv, const u16 *cost, const u16 *attr)
{
    s32 a = *(s16 *)((const u8 *)attr + off), d;
    u32 c, r;
    s32 h = (u8)(mv >> 8) - 128;
    if ((a & 0x80) || !(u8)a) return 0xFFFF;
    c = cost[a & 15];
    if (c == 0xFFFF) return c;
    c = (u16)(c * 0x16A) >> 8;
    d = ((u16)a >> 8) - h;
    if ((HEIGHT_F[d] & 1) && !(a & mv & 0x40)) return 0xFFFF;
    r = (HEIGHT_F[d] * c) >> 13;
    return r ? r : 1;
}

/* is (x1, y1)'s cost in the cost map exactly (x2, y2)'s plus a straight step onto it (the step's mover attribute
 * being the attribute of (x2, y2)) */
ORIG(0x06071770) s32 x012_cost_follows(const s16 *cmap, const u16 *attr, s16 x1, s16 y1, s16 x2, s16 y2)
{
    s32 p2 = CELL(x2, y2) * 2, p1 = CELL(x1, y1) * 2;
    s16 st = x012_step_cost(p1, *(const u16 *)((const u8 *)attr + p2), COST_TABLE, attr);
    return (s16)(*(const s16 *)((const u8 *)cmap + p2) + st) == *(const s16 *)((const u8 *)cmap + p1);
}

/* ---- waypoints and reach --------------------------------------------------------------------------------------- */

/* direction codes (-1 ended) walked from (x, y) into waypoints (x, y pairs): a point where the direction changes and
 * the last cell, then -1 -1. Directions: 0 +x, 1 -y, 2 -x, 3 +y, 4 -x -y, 5 +x -y, 6 -x +y, 7 +x +y */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x06071920) s32 x012_dirs_to_xy(const s16 *dirs, s16 *out, s16 x, s16 y)
{
    u16 i = 0, j = 0;
    s16 cur = dirs[0];
    u32 d;
    if (cur != -1) {
        do {
            if (dirs[i] != cur) {
                out[j++] = x;
                out[j++] = y;
                cur = dirs[i];
            }
            d = dirs[i];
            if (d == 0) x++;
            else if (d == 1) y--;
            else if (d == 2) x--;
            else if (d == 3) y++;
            else if (d == 4) { x--; y--; }
            else if (d == 5) { x++; y--; }
            else if (d == 6) { x--; y++; }
            else if (d == 7) { x++; y++; }
            i++;
        } while (dirs[i] != -1);
    }
    out[j++] = x;
    out[j++] = y;
    out[j] = -1;
    out[(u16)(j + 1)] = -1;
    return (u16)(j + 1) * 2;
}

/* export 7: for each reachable cell (range 1) the unit's weapon reach marked around it (export 17); returns the last
 * cell's range byte, or export 17's result when it was reachable */
ORIG(0x06071098) s32 x012_attack_overlay(s16 unit, u8 *range, const u16 *attr)
{
    s16 r[2], x, y;
    s32 v = 0;
    x012_weapon_range(unit, &r[0], &r[1]);
    for (y = 0; y <= 63; y++)
        for (x = 0; x <= 63; x++) {
            v = range[y * 64 + x];
            if (v == 1) v = x012_mark_shape(x, y, (s16)x012_map_height(attr, x, y), r[0], r[1], range, attr);
        }
    return v;
}

/* export 28: waypoints from the unit's cell to (x, y) (export 23 into 0x0607BB00, reversed); -1 -1 for none */
ORIG(0x06071130) s32 x012_path_to(s16 unit, s16 x, s16 y, s16 *xy_out, const u16 *cost, const u16 *attr)
{
    if ((s16)x012_path_search(x, y, (s16 *)0x0607BB00, cost, attr) == -1) {
        xy_out[0] = -1;
        xy_out[1] = -1;
        return -1;
    }
    x012_path_reverse((s16 *)0x0607BB00);
    return x012_dirs_to_xy((s16 *)0x0607BB00, xy_out, (u16)x012_field_u8(unit, -4), (u16)x012_field_u8(unit, -2));
}

/* export 13: the unit's weapon reach from its cell marked (0x06072010) */
ORIG(0x06071FA8) s32 x012_mark_weapon_range(s16 unit, s16 *list, u8 *range, const u16 *attr)
{
    s16 x = x012_field_u8(unit, -4), y = x012_field_u8(unit, -2);
    return (s16)x012_mark_weapon_from(unit, x, y, (s16)x012_map_height(attr, x, y), list, range, attr);
}

#if ATTACK_AREA_ON
/* (ATTACK_AREA) a unit's weapon area: the first worn item of weapon type (2-119, the one x012_weapon_range reads) with a modifier of
 * kind 23 among its four {kind, value} (row +14..+21): value 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3; 0 none. Kind 23 is read by no
 * other code (x002_recompute leaves kinds it doesn't know alone; 22 is the extended specials'); row +4's top bits are not free (the
 * spell items' tier, x012_usable_items). A helper (HELPER, in a dead tail): the list, the reach filter and the AI's cell all ask */
HELPER(0x0607A7D4)
ORIG(0x0607A7D4) s32 x012_weapon_area(s16 unit)
{
    const s16 *w = (const s16 *)x012_field(unit, -84);
    const u8 *e;
    s32 j, k;
    for (k = 0; k <= 1; k++) {
        if (!w[k]) continue;
        e = x002_item_row_stub(w[k] & ITEM_ID_MASK);
        if ((u8)(e[2] - 2) > 117) continue;
        for (j = 0; j < 4; j++)
            if (e[14 + j * 2] == 23) return (u8)e[15 + j * 2] > 3 ? 0 : e[15 + j * 2];
        return 0;
    }
    return 0;
}

/* the offset (dx, dy) of a unit from the attacker is one its area weapon may aim at: Cleave (1) the four orthogonally adjacent cells,
 * Pierce (2, 3) any cell on the four orthogonal lines (the NA3 answer: no diagonals) */
static inline __attribute__((always_inline)) s32 x012_area_aims(s32 area, s32 dx, s32 dy)
{
    return (dx == 0) != (dy == 0) && (area > 1 || dx + dy == 1 || dx + dy == -1);
}

s32 x012_occ_build(s16 unit, s16 mode);
#endif

#if ATTACK_AREA_ON
/* (ATTACK_AREA) a Cleave or Pierce weapon aims only along the straight lines from its cell (x, y): the units off them leave the list (a
 * large unit counts by its own cell), the cells off them the overlay (range, when given: a 5-cell reach at most, 0xFF again). Returns the
 * count; a helper (HELPER) */
HELPER(0x0607A870)
ORIG(0x0607A870) s32 x012_area_filter(s16 unit, s16 x, s16 y, s16 *list, u8 *range, s16 n)
{
    s32 a = x012_weapon_area(unit), dx, dy, j, k, v;
    u8 *c;
    if (range)
        for (dy = -5; dy <= 5; dy++)
            for (dx = -5; dx <= 5; dx++)
                if (dx && dy && (u32)(x + dx) < 64 && (u32)(y + dy) < 64 && *(c = range + (y + dy) * 64 + x + dx) == 2) *c = 0xFF;
    if (list && n > 0) {
        for (j = k = 0; k < n; k++) {
            v = list[k];
            c = x012_field(v, -4);
            if (x012_area_aims(a, c[0] - x, c[2] - y)) list[j++] = v;
        }
        list[j] = -1;
        n = j;
    }
    return n;
}
#endif

#if ATTACK_AREA_ON
/* (ATTACK_AREA) the cells of a weapon's area as an area spell's table {dx, dy, the largest height difference} around the aimed unit tgt,
 * for the attacker att: (0, 0) first, then Cleave's two cells beside it across the line from the attacker, or Pierce's one / two behind
 * it (the plus's height limit 18; the second Pierce cell's 38, the radius-2 area's); only (0, 0) when the weapon has no area or tgt is
 * not on a line it may aim along. Returns the count; a helper (HELPER) */
HELPER(0x0607A97C)
ORIG(0x0607A97C) s32 x012_weapon_cells(s16 att, s16 tgt, s8 *w)
{
    const u8 *p = x012_field(att, -4), *q = x012_field(tgt, -4);       /* the cell: +0x7C x, +0x7E y */
    s32 a = x012_weapon_area(att), dx = q[0] - p[0], dy = q[2] - p[2];
    w[0] = w[1] = w[2] = 0;
    if (!a || !x012_area_aims(a, dx, dy)) return 1;
    dx = (dx > 0) - (dx < 0);
    dy = (dy > 0) - (dy < 0);
    w[5] = 18;
    if (a == 1) {                                    /* Cleave: the two cells beside it, across the line */
        w[3] = dy * dy;
        w[4] = dx * dx;
        w[6] = -w[3];
        w[7] = -w[4];
        w[8] = 18;
        return 3;
    }
    w[3] = dx;                                       /* Pierce: the one, and for 1x3 the second, behind it */
    w[4] = dy;
    if (a == 2) return 2;
    w[6] = dx * 2;
    w[7] = dy * 2;
    w[8] = 38;
    return 3;
}
#endif

/* a weapon's reach from a cell at a height: the range collector with the unit's reach, the unit's enemies */
ORIG(0x06072010) s32 x012_mark_weapon_from(s16 unit, s16 x, s16 y, s16 h, s16 *list, u8 *range, const u16 *attr)
{
    s16 r[2];
    x012_weapon_range(unit, &r[0], &r[1]);
#if ATTACK_AREA_ON
    r[0] = x012_collect(unit, x, y, h, r[0], r[1], list, range, 1, attr);
    return x012_weapon_area(unit) ? x012_area_filter(unit, x, y, list, range, r[0]) : r[0];
#else
    return (s16)x012_collect(unit, x, y, h, r[0], r[1], list, range, 1, attr);
#endif
}

/* export 14: a spell's reach from the unit's cell marked (0x06072100) */
ORIG(0x06072088) s32 x012_mark_spell_range(s16 unit, s16 sp, s16 level, s16 *list, u8 *range, const u16 *attr)
{
    s16 x = x012_field_u8(unit, -4), y = x012_field_u8(unit, -2);
    return (s16)x012_spell_mark(unit, x, y, (s16)x012_map_height(attr, x, y), sp, level, list, range, attr);
}

/* export 59: the reach of the first worn item (+0x2C weapon, +0x2E accessory) of type 2-119: row +5's high nibble
 * the farthest, low the nearest (returned); 1 and 1 (returning 2) without one */
ORIG(0x0607337C) s32 x012_weapon_range(s16 unit, s16 *far, s16 *near)
{
    s16 *w = (s16 *)x012_field(unit, -84), k;
    u8 *e;
    for (k = 0; k <= 1; k++) {
        if (!w[k]) continue;
        e = x002_item_row_stub(w[k] & ITEM_ID_MASK);
        if ((u8)(e[2] - 2) > 117) continue;
        *far = e[5] >> 4;
        return *near = e[5] & 15;
    }
    *near = 1;
    *far = 1;
    return 2;
}

/* ---- the range collector: reach as diamonds, the occupancy map by side ----------------------------------------- */

/* the diamonds by radius 0-3 (0x0607B97C, 8-byte entries {pointer, count}; 1/5/13/29 squares of {dx, dy, the
 * largest height difference}); radius 4 has no squares and 5 on is other data */
#define DIAMONDS     ((const u8 *)0x0607B97C)
#if OPT_NEW_ATTACK_TARGETING
/* (OPT_NEW_ATTACK_TARGETING) radius 4 (41 squares) and 5 (61): the plain |dx| + |dy| diamonds, {dx, dy, the largest height
 * difference} in the originals' order ((0, 0) first, then by row); the height difference extends the originals' 38 + 9 (R - d)
 * (d the distance from the centre, rounded); a radius above 5 has no squares. The hybrid linker has no data sections: each table is
 * the bytes of a helper function (its result their address): radius 5's in the dead tail of x012_list_spell_targets' slot (C 508
 * bytes of 836; the host's budget 520, to 0x06072640), radius 4's with x012_dia_p and x012_dia_n in x012_collect's (C 772 of 1,212;
 * the host's budget 832, to 0x06071E2C) */

#define DIAMOND(r)   x012_dia_p(r)
#define DIAMOND_N(r) x012_dia_n(r)
const s8 *x012_dia4_tab(void);
const s8 *x012_dia5_tab(void);

/* the reach diamond of radius r (its squares) and their count (calls, not inline: the collector's 1,212-byte slot has 440 spare) */
HELPER(0x06071E2C)
ORIG(0x06071E2C) const s8 *x012_dia_p(s32 r)
{
    if (r == 4) return x012_dia4_tab();
    if (r == 5) return x012_dia5_tab();
    return *(const s8 **)(DIAMONDS + r * 8);
}

HELPER(0x06071E5C)
ORIG(0x06071E5C) s32 x012_dia_n(s32 r)
{
    if (r == 4) return 41;
    if (r == 5) return 61;
    if (r > 5) return 0;
    return (s8)DIAMONDS[r * 8 + 4];
}

HELPER(0x06076CC8)
ORIG(0x06076CC8) const s8 *x012_dia5_tab(void)
{
#ifdef PLATFORM_PC
    static const s8 t[183] = {
        0, 0, 0, 0, -5, 38, -1, -4, 46, 0, -4, 47, 1, -4, 46, -2, -3, 51,
        -1, -3, 55, 0, -3, 56, 1, -3, 55, 2, -3, 51, -3, -2, 51, -2, -2, 58,
        -1, -2, 63, 0, -2, 65, 1, -2, 63, 2, -2, 58, 3, -2, 51, -4, -1, 46,
        -3, -1, 55, -2, -1, 63, -1, -1, 70, 0, -1, 74, 1, -1, 70, 2, -1, 63,
        3, -1, 55, 4, -1, 46, -5, 0, 38, -4, 0, 47, -3, 0, 56, -2, 0, 65,
        -1, 0, 74, 1, 0, 74, 2, 0, 65, 3, 0, 56, 4, 0, 47, 5, 0, 38,
        -4, 1, 46, -3, 1, 55, -2, 1, 63, -1, 1, 70, 0, 1, 74, 1, 1, 70,
        2, 1, 63, 3, 1, 55, 4, 1, 46, -3, 2, 51, -2, 2, 58, -1, 2, 63,
        0, 2, 65, 1, 2, 63, 2, 2, 58, 3, 2, 51, -2, 3, 51, -1, 3, 55,
        0, 3, 56, 1, 3, 55, 2, 3, 51, -1, 4, 46, 0, 4, 47, 1, 4, 46,
        0, 5, 38 };
    return t;
#else
    const s8 *t;
    __asm__("mova 1f,%0\n\tbra 2f\n\tnop\n\t.align 2\n1:\n"
                "\t.byte 0, 0, 0, 0, -5, 38, -1, -4, 46, 0, -4, 47, 1, -4, 46, -2, -3, 51\n"
                "\t.byte -1, -3, 55, 0, -3, 56, 1, -3, 55, 2, -3, 51, -3, -2, 51, -2, -2, 58\n"
                "\t.byte -1, -2, 63, 0, -2, 65, 1, -2, 63, 2, -2, 58, 3, -2, 51, -4, -1, 46\n"
                "\t.byte -3, -1, 55, -2, -1, 63, -1, -1, 70, 0, -1, 74, 1, -1, 70, 2, -1, 63\n"
                "\t.byte 3, -1, 55, 4, -1, 46, -5, 0, 38, -4, 0, 47, -3, 0, 56, -2, 0, 65\n"
                "\t.byte -1, 0, 74, 1, 0, 74, 2, 0, 65, 3, 0, 56, 4, 0, 47, 5, 0, 38\n"
                "\t.byte -4, 1, 46, -3, 1, 55, -2, 1, 63, -1, 1, 70, 0, 1, 74, 1, 1, 70\n"
                "\t.byte 2, 1, 63, 3, 1, 55, 4, 1, 46, -3, 2, 51, -2, 2, 58, -1, 2, 63\n"
                "\t.byte 0, 2, 65, 1, 2, 63, 2, 2, 58, 3, 2, 51, -2, 3, 51, -1, 3, 55\n"
                "\t.byte 0, 3, 56, 1, 3, 55, 2, 3, 51, -1, 4, 46, 0, 4, 47, 1, 4, 46\n"
                "\t.byte 0, 5, 38\n"
                "\t.align 1\n2:" : "=z"(t));
    return t;
#endif
}

HELPER(0x06071E80)
ORIG(0x06071E80) const s8 *x012_dia4_tab(void)
{
#ifdef PLATFORM_PC
    static const s8 t[123] = {
        0, 0, 0, 0, -4, 38, -1, -3, 46, 0, -3, 47, 1, -3, 46, -2, -2, 49,
        -1, -2, 54, 0, -2, 56, 1, -2, 54, 2, -2, 49, -3, -1, 46, -2, -1, 54,
        -1, -1, 61, 0, -1, 65, 1, -1, 61, 2, -1, 54, 3, -1, 46, -4, 0, 38,
        -3, 0, 47, -2, 0, 56, -1, 0, 65, 1, 0, 65, 2, 0, 56, 3, 0, 47,
        4, 0, 38, -3, 1, 46, -2, 1, 54, -1, 1, 61, 0, 1, 65, 1, 1, 61,
        2, 1, 54, 3, 1, 46, -2, 2, 49, -1, 2, 54, 0, 2, 56, 1, 2, 54,
        2, 2, 49, -1, 3, 46, 0, 3, 47, 1, 3, 46, 0, 4, 38 };
    return t;
#else
    const s8 *t;
    __asm__("mova 1f,%0\n\tbra 2f\n\tnop\n\t.align 2\n1:\n"
                "\t.byte 0, 0, 0, 0, -4, 38, -1, -3, 46, 0, -3, 47, 1, -3, 46, -2, -2, 49\n"
                "\t.byte -1, -2, 54, 0, -2, 56, 1, -2, 54, 2, -2, 49, -3, -1, 46, -2, -1, 54\n"
                "\t.byte -1, -1, 61, 0, -1, 65, 1, -1, 61, 2, -1, 54, 3, -1, 46, -4, 0, 38\n"
                "\t.byte -3, 0, 47, -2, 0, 56, -1, 0, 65, 1, 0, 65, 2, 0, 56, 3, 0, 47\n"
                "\t.byte 4, 0, 38, -3, 1, 46, -2, 1, 54, -1, 1, 61, 0, 1, 65, 1, 1, 61\n"
                "\t.byte 2, 1, 54, 3, 1, 46, -2, 2, 49, -1, 2, 54, 0, 2, 56, 1, 2, 54\n"
                "\t.byte 2, 2, 49, -1, 3, 46, 0, 3, 47, 1, 3, 46, 0, 4, 38\n"
                "\t.align 1\n2:" : "=z"(t));
    return t;
#endif
}
#else
#define DIAMOND(r)   (*(const s8 **)(DIAMONDS + (r) * 8))
#define DIAMOND_N(r) ((s8)DIAMONDS[(r) * 8 + 4])
#endif
#define OCC          (*(u8 **)0x0607B9F0)

/* a range cell's mark 2 back to 0xFF; returns the cell's old byte */
ORIG(0x06071054) u32 x012_cell_unmark(u8 *range, s16 x, s16 y)
{
    u8 *c = range + CELL(x, y);
    u32 v = *c;
    if (v == 2) *c = 0xFF;
    return v;
}

/* an unreachable (0xFF) range cell marked 2 (in reach) */
ORIG(0x06071074) void x012_cell_mark(u8 *range, s16 x, s16 y)
{
    u8 *c = range + CELL(x, y);
    if (*c == 0xFF) *c = 2;
}

/* direction codes (-1 ended) walked from (x, y) into every cell passed (x, y pairs; it stops once more than 96 entries
 * are written), then -1 -1; codes above 7 stay put. Returns the second -1's index x 2 */
ORIG(0x06071A18) s32 x012_dirs_to_cells(const s16 *dirs, s16 *out, s16 x, s16 y)
{
    u16 i = 0, j = 0;
    if (dirs[0] != -1) {
        do {
            if (j > 96) break;
            switch (dirs[i]) {
            case 0: x++; break;
            case 1: y--; break;
            case 2: x--; break;
            case 3: y++; break;
            case 4: x--; y--; break;
            case 5: x++; y--; break;
            case 6: x--; y++; break;
            case 7: x++; y++; break;
            }
            out[j++] = x;
            out[j++] = y;
            i++;
        } while (dirs[i] != -1);
    }
    out[j] = -1;
    out[(u16)(j + 1)] = -1;
    return (u16)(j + 1) * 2;
}

/* a selection sort of n keys, largest first (smallest first when asc), with the same swaps made in a and b (when
 * given) */
ORIG(0x06077858) void x012_sort(s16 n, s16 *a, s16 *b, s16 *keys, s16 asc)
{
    s16 i, j, m, t;
    for (i = 0; i < n - 1; i++) {
        m = i;
        for (j = i + 1; j < n; j++)
            if (asc ? keys[j] < keys[m] : keys[j] > keys[m]) m = j;
        if (a) {
            t = a[i];
            a[i] = a[m];
            a[m] = t;
        }
        if (b) {
            t = b[i];
            b[i] = b[m];
            b[m] = t;
        }
        t = keys[i];
        keys[i] = keys[m];
        keys[m] = t;
    }
}

/* duplicates removed from a list of n ids (at most 82), in place and in order; returns the new count */
ORIG(0x06072E18) s32 x012_dedupe(s16 n, s16 *list)
{
    s16 tmp[82], i, j, m = 0;
    for (i = 0; i < n; i++) tmp[i] = list[i];
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++)
            if (list[j] == tmp[i]) break;
        if (j == m) list[m++] = tmp[i];
    }
    return m;
}

/* a target list (n ids, at most 74) reordered for a heal: the wounded (HP below max HP) first, lowest HP first, then
 * the rest in order; returns the count. FIX_HEAL_TARGET_PERCENT: the force's members lowest part of max HP first */
ORIG(0x06072EA0) s32 x012_hurt_first(s16 n, s16 *list)
{
    s16 hp[74], hurt[74], rest[74], a = 0, b = 0, i, j = 0;
    u8 *r;
    for (i = 0; i < n; i++) {
        r = x002_record_stub(list[i]);
        if (*(s16 *)(r + 0x82) != *(s16 *)(r + 0x10)) {
            hurt[a] = list[i];
            hp[a] = *(s16 *)(r + 0x82);
            /* (FIX_HEAL_TARGET_PERCENT, options.h) the force's members by the part of their max HP left, in thousandths */
            if (OPT(FIX_HEAL_TARGET_PERCENT) && list[i] < 0x80)
                hp[a] = s1st_div(hp[a] * 1000, *(s16 *)(r + 0x10));
            a++;
        } else
            rest[b++] = list[i];
    }
    if (a > 1) x012_sort(a, hurt, 0, hp, 1);
    for (i = 0; i < a; i++) list[j++] = hurt[i];
    for (i = 0; i < b; i++) list[j++] = rest[i];
    return j;
}

/* a side's units on the current front (0x060747EC) entered in the occupancy map at their cells; a large unit (record
 * +0x45 bit 2) over its other cells too (0x06073218 mode 3), +0x45 bit 5 mode 0. Returns the original's r0 */
ORIG(0x060730FC) s32 x012_occ_add_side(s16 side)
{
    s16 ids[74], n, i, x, y;
    s32 r = x012_side_units(ids, side, GS[0x101]);
    n = r;
    for (i = 0; i < n; i++) {
        x = x012_field_u8(ids[i], -4);
        y = x012_field_u8(ids[i], -2);
        OCC[y * 64 + x] = ids[i];
        r = *(s8 *)x012_field(ids[i], -59);
        if (r & 4) r = x012_occ_mark_big(ids[i], x, y, 3);
        else if ((r &= 0x20)) r = x012_occ_mark_big(ids[i], x, y, 0);
    }
    return r;
}

/* the occupancy map filled with the sides a targeting mode covers (the unit's side: record +0x97): 3 every side but
 * 3; 2 every side but its own, 3 and those in the scene's P+12 mask for its side; others (1) its own side and those
 * in the P+16 mask (battle 101: not side 9 for unit 0x80). Returns the original's r0 (10 for mode 3) */
ORIG(0x06072FF8) s32 x012_occ_build(s16 unit, s16 mode)
{
    s16 side, s;
    u16 m12, m16;
    s32 r = 0;
    if (mode == 3) {
        for (s = 0; s <= 9; s++)
            if (s != 3) x012_occ_add_side(s);
        return 10;
    }
    side = x012_field_u8(unit, 23);
    m12 = x012_p12(side);
    m16 = x012_p16(side);
    if (mode == 2) {
        for (s = 0; s <= 9; s++) {
            r = s;
            if (s == side || s == 3) continue;
            r = s1st_shr(m12, s) & 1;
            if (r) continue;
            r = x012_occ_add_side(s);
        }
        return r;
    }
    x012_occ_add_side(side);
    for (s = 0; s <= 9; s++) {
        r = s;
        if (S3_BATTLE == 101 && unit == 0x80 && s == 9) continue;
        r = s1st_shr(m16, s) & 1;
        if (r) r = x012_occ_add_side(s);
    }
    return r;
}

/* the range collector: the cells of the far diamond around (x, y) (radius far, 0-3) that are on the map, have
 * terrain and are within each square's height difference of h, less the near diamond's (radius near - 1, within its
 * squares' height difference), are marked 2 in range (when given), and their occupants gathered by side (type 1 the
 * unit's enemies, 0 and 2 its own and allied sides, 3 every side but 3; Charm (+0xA4) swaps 1 and 2, Confuse (+0x9F)
 * or berserk (+0xA8) takes both): duplicates removed, flag 0x135 set when far is above 1 and a target is a large unit
 * (+0x45 bit 2), then copied to list (when given; the unit itself last), -1 ended. Returns the count. The scene's
 * hook 29 can answer instead (anything but -1) */
ORIG(0x06071AEC) s32 x012_collect(s16 unit, s16 x, s16 y, s16 h, s16 far, s16 near, s16 *list, u8 *range, s16 type,
                                  const u16 *attr)
{
    s16 buf[82], n = 0, k, j, nx, ny, d, v, in, self;
    const s8 *fp, *np, *p, *q;
    x002_flag_clear_stub(0x135);
    v = scene_hook29(unit, x, y, h, far, near, list, range, type, attr);
    if (v != -1) return v;
    x012_occ_clear();
    switch (type) {
    case 0:
    case 2:
        if (x012_field_s8(unit, 31) || x012_field_s8(unit, 40)) {
            x012_occ_build(unit, 2);
            x012_occ_build(unit, 1);
        } else
            x012_occ_build(unit, x012_field_s8(unit, 36) ? 2 : 1);
        break;
    case 1:
        if (x012_field_s8(unit, 31) || x012_field_s8(unit, 40)) {
            x012_occ_build(unit, 2);
            x012_occ_build(unit, 1);
        } else
            x012_occ_build(unit, x012_field_s8(unit, 36) ? 1 : 2);
        break;
    case 3:
        x012_occ_build(unit, 3);
        break;
    }
    if (range) x012_range_clear(range);
    near--;
    if (near < 0) near = 0;
    fp = DIAMOND(far);
    np = DIAMOND(near);
    for (k = 0; k < DIAMOND_N(far); k++) {
        p = fp + k * 3;
        nx = p[0] + x;
        ny = p[1] + y;
        if (!(s16)x012_on_map(nx, ny)) continue;
        if (!(s16)x012_map_terrain(attr, nx, ny)) continue;
        d = h - (s16)x012_map_height(attr, nx, ny);
        if (d < 0) d = -d;
        if (d > p[2]) continue;
        in = 0;
        if (near > 0)
            for (j = 0; j < DIAMOND_N(near); j++) {
                q = np + j * 3;
                if (p[0] == q[0] && p[1] == q[1] && d <= q[2]) {
                    in = 1;
                    break;
                }
            }
        if (in) continue;
        if (range) x012_cell_mark(range, nx, ny);
        v = x012_occ_get(nx, ny);
        if (v != 0xFF) buf[n++] = v;
    }
    if (!n) return 0;
    n = x012_dedupe(n, buf);
    for (k = 0; k < n; k++)
        if ((*x012_field(buf[k], -59) & 4) && far > 1) x002_flag_set_stub(0x135);
    if (list) {
        self = 0;
        for (j = 0, k = 0; k < n; k++) {
            if (buf[k] == unit) self = 1;
            else list[j++] = buf[k];
        }
        if (self) list[j++] = unit;
        list[j] = -1;
    }
    return n;
}

/* a spell's reach from a cell at a height: the collector with the spell's reach and side type; a heal (spell row
 * byte 1 of 2) with a list of more than one target puts the wounded first */
ORIG(0x06072100) s32 x012_spell_mark(s16 unit, s16 x, s16 y, s16 h, s16 sp, s16 level, s16 *list, u8 *range,
                                     const u16 *attr)
{
    s16 r[2], t, n;
    x012_spell_reach(sp, level, &r[0], &r[1]);
    t = x012_spell_type(sp);
    n = x012_collect(unit, x, y, h, r[0], r[1], list, range, t, attr);
    if (list && n > 1 && x002_spell_row_stub(sp)[1] == 2
        /* (OPT_MENU_SMART_TARGET, 2 Dec 2026) S3 targeting (On, the default: S2, S3 and the PD's own rule) lists the wounded first;
         * S1 targeting (Off): S1's X012 has no x012_hurt_first, its heal lists stay in the collector's order (docs/ENGINE_NOTES.md) */
        && (!CFG_ON(SMART_TARGET) || CFG_V_SMART)
        )
        x012_hurt_first(n, list);
    return n;
}

/* export 16: the force members (ids up to 0x7F) next to the unit (the collector at radius 1, its own and allied
 * sides), the unit itself left out, -1 ended; returns the count */
ORIG(0x06072214) s32 x012_list_adjacent(s16 unit, s16 *out, u8 *range, const u16 *attr)
{
    s16 buf[74], x, y, n, i, j = 0, v;
    x = x012_field_u8(unit, -4);
    y = x012_field_u8(unit, -2);
    n = x012_collect(unit, x, y, (s16)x012_map_height(attr, x, y), 1, 1, buf, range, 2, attr);
    for (i = 0; i < n; i++) {
        v = buf[i];
        if (v > 127 || v == unit) continue;
        out[j++] = v;
    }
    out[j] = -1;
    return j;
}

/* export 17: the cells of the radius diamond (0-3) around (x, y) that are on the map, have terrain and are within
 * each square's height difference of h, marked 2 in range (0xFF cells only). Returns radius x 8, or the diamond's
 * pointer when it has no squares (the original's r0) */
ORIG(0x0607233C) s32 x012_mark_shape(s16 x, s16 y, s16 h, s16 radius, s32 unused, u8 *range, const u16 *attr)
{
    const s8 *p0 = DIAMOND(radius), *p;
    s16 k, nx, ny, d;
    if (DIAMOND_N(radius) <= 0) return (s32)p0;
    for (k = 0; k < DIAMOND_N(radius); k++) {
        p = p0 + k * 3;
        nx = p[0] + x;
        ny = p[1] + y;
        if ((s16)x012_on_map(nx, ny) != 1) continue;
        if (!(s16)x012_map_terrain(attr, nx, ny)) continue;
        d = (s16)x012_map_height(attr, nx, ny) - h;
        if (d < 0) d = -d;
        if (d > p[2]) continue;
        x012_cell_mark(range, nx, ny);
    }
    return radius * 8;
}

/* ---- units by side; large units; blocked cells ---------------------------------------------------------------- */

/* a side's units on a front (record +0x97 side, +0x98 front, +0x99 on the field, HP above 0): the characters on the
 * field (X002 export 20 mode 4) first, then monsters 0x80-0xBB, into out (-1 ended); returns the count. The scene's
 * hook 41 can answer instead (anything but -1) */
ORIG(0x060747EC) s32 x012_side_units(s16 *out, s16 side, u8 front)
{
    s16 ids[62], n = 0, k, i, u;
    s16 r = BANK_BATTLE_SLOTS_40 ? -1 : scene_hook41(out, side, front);   /* OPT_SCENARIO_BANKS: no slot 41 (banks.h) */
    if (r != -1) return r;
    k = x002_members_stub(4, ids);
#if OPT_FIX_SLOWDOWN
    {
        /* one record lookup a unit (the four field reads each looked it up); reads only, the same list */
        const u8 *rec;
        for (i = 0; i < k; i++) {
            u = ids[i];
            rec = x002_record_stub(u);
            if (*(const s16 *)(rec + 0x82) > 0 && rec[0x98] == front && rec[0x99] && (s32)rec[0x97] == side)
                out[n++] = u;
        }
        for (u = 0x80; u <= 0xBB; u++) {
            rec = x002_record_stub(u);
            if (rec[0x98] == front && *(const s16 *)(rec + 0x82) > 0 && rec[0x99] && (s32)rec[0x97] == side)
                out[n++] = u;
        }
        out[n] = -1;
        return n;
    }
#endif
    for (i = 0; i < k; i++) {
        u = ids[i];
        if (x012_field_s16(u, 2) > 0 && x012_field_u8(u, 24) == front && x012_field_u8(u, 25)
            && (s32)x012_field_u8(u, 23) == side)
            out[n++] = u;
    }
    for (u = 0x80; u <= 0xBB; u++)
        if (x012_field_u8(u, 24) == front && x012_field_s16(u, 2) > 0 && x012_field_u8(u, 25)
            && (s32)x012_field_u8(u, 23) == side)
            out[n++] = u;
    out[n] = -1;
    return n;
}

/* a large unit's cells in the occupancy map: the radius-2 diamond around (x, y). Returns the original's r0 (the last
 * cell's index, or 0 when it is off the map) */
ORIG(0x060732E0) s32 x012_occ_mark_diamond(s16 unit, s16 x, s16 y)
{
    s16 dy, dx, w, nx, ny;
    s32 r = 0;
    for (dy = -2; dy <= 2; dy++) {
        w = 2 - (dy >= 0 ? dy : -dy);
        for (dx = -w; dx <= w; dx++) {
            nx = x + dx;
            ny = y + dy;
            r = x012_on_map(nx, ny);
            if ((s16)r) {
                r = ny * 64 + nx;
                OCC[r] = unit;
            }
        }
    }
    return r;
}

/* a large unit's other cells in the occupancy map: mode 0 the radius-2 diamond, else the square of side mode (odd)
 * around (x, y). Returns the original's r0 (the last cell's index, 0 off the map; the caller's r0 when the square has
 * no other cells: 0 here) */
ORIG(0x06073218) s32 x012_occ_mark_big(s16 unit, s16 x, s16 y, s16 mode)
{
    s16 half, dy, dx, nx, ny;
    s32 r = 0;
    if (!mode) return x012_occ_mark_diamond(unit, x, y);
    half = (mode - 1) / 2;
    for (dy = -half; dy <= half; dy++) {
        ny = y + dy;
        for (dx = -half; dx <= half; dx++) {
            nx = x + dx;
            if (nx == x && ny == y) continue;
            r = x012_on_map(nx, ny);
            if ((s16)r) {
                r = ny * 64 + nx;
                OCC[r] = unit;
            }
        }
    }
    return r;
}

/* export 69: the units a unit can target into out (-1 ended by the last side's list): mode 2 the sides not its own,
 * not 3 and not in the scene's P+12 mask for its side; others its own side and those in the P+16 mask. Charm (+0xA4)
 * swaps the two (2 becomes 1, anything else 2); Confuse (+0x9F) or berserk (+0xA8) takes every side but 3. Returns
 * the count */
ORIG(0x06074920) s32 x012_list_candidates(s16 unit, s16 *out, s16 mode)
{
    s16 n = 0, side, s;
    u16 m12, m16;
    side = x012_field_u8(unit, 23);
    m12 = x012_p12(side);
    m16 = x012_p16(side);
    if (x012_field_s8(unit, 36))
        mode = mode == 2 ? 1 : 2;
    else if (x012_field_s8(unit, 31) || x012_field_s8(unit, 40)) {
        for (s = 0; s <= 9; s++)
            if (s != 3) n += x012_side_units(out + n, s, GS[0x101]);
        return n;
    }
    if (mode == 2) {
        for (s = 0; s <= 9; s++) {
            if (s == side || s == 3) continue;
            if (s1st_shr(m12, s) & 1) continue;
            n += x012_side_units(out + n, s, GS[0x101]);
        }
        return n;
    }
    n += x012_side_units(out + n, side, GS[0x101]);
    for (s = 0; s <= 9; s++)
        if (s1st_shr(m16, s) & 1) n += x012_side_units(out + n, s, GS[0x101]);
    return n;
}

/* the monsters (0x80-0xBB) alive on the current front */
ORIG(0x060742DC) s32 x012_monsters_alive(void)
{
    s16 u, n = 0;
    for (u = 0x80; u <= 0xBB; u++)
        if (x012_field_u8(u, 24) == GS[0x101] && x012_field_s16(u, 2) > 0) n++;
    return n;
}

/* the cells of n units blocked (on 1) or cleared */
ORIG(0x060743DC) void x012_block_units(u16 *attr, const s16 *ids, s16 n, s16 on)
{
    s16 i, x, y;
    for (i = 0; i < n; i++) {
        x = x012_field_u8(ids[i], -4);
        y = x012_field_u8(ids[i], -2);
        if (on == 1) x012_cell_block(attr, x, y);
        else x012_cell_unblock(attr, x, y);
    }
}

/* the radius-2 diamond around a unit's cell blocked (on 1) or cleared */
ORIG(0x06074724) void x012_block_diamond(s16 unit, u16 *attr, s16 on)
{
    s16 x = x012_field_u8(unit, -4), y = x012_field_u8(unit, -2), dy, dx, w, nx, ny;
    for (dy = -2; dy <= 2; dy++) {
        w = 2 - (dy >= 0 ? dy : -dy);
        for (dx = -w; dx <= w; dx++) {
            nx = x + dx;
            ny = y + dy;
            if (!(s16)x012_on_map(nx, ny)) continue;
            if (on == 1) x012_cell_block(attr, nx, ny);
            else x012_cell_unblock(attr, nx, ny);
        }
    }
}

/* a large unit's other cells blocked (on 1) or cleared: mode 0 the radius-2 diamond around its cell, else the square
 * of side mode (odd) less its own cell */
ORIG(0x06074638) void x012_block_big(s16 unit, u16 *attr, s16 on, s16 mode)
{
    s16 x = x012_field_u8(unit, -4), y = x012_field_u8(unit, -2), half, dy, dx, nx, ny;
    if (!mode) {
        x012_block_diamond(unit, attr, on);
        return;
    }
    half = (mode - 1) / 2;
    for (dy = -half; dy <= half; dy++) {
        ny = y + dy;
        for (dx = -half; dx <= half; dx++) {
            nx = x + dx;
            if (nx == x && ny == y) continue;
            if (!(s16)x012_on_map(nx, ny)) continue;
            if (on == 1) x012_cell_block(attr, nx, ny);
            else x012_cell_unblock(attr, nx, ny);
        }
    }
}

/* the other cells of the live large monsters on the current front blocked (on 1) or cleared: record +0x45 bit 2 a
 * 3 x 3 square, bit 4 5 x 5, bit 5 the radius-2 diamond */
ORIG(0x0607459C) void x012_block_big_monsters(u16 *attr, s16 on)
{
    s16 u, mode;
    s8 b;
    for (u = 0x80; u <= 0xBB; u++) {
        if (x012_field_u8(u, 24) != GS[0x101] || x012_field_s16(u, 2) <= 0) continue;
        b = *(s8 *)x012_field(u, -59);
        if (b & 4) mode = 3;
        else if (b & 0x10) mode = 5;
        else if (b & 0x20) mode = 0;
        else continue;
        x012_block_big(u, attr, on, mode);
    }
}

/* export 74: the cells of every unit the unit's side is hostile to (sides not its own and not in the scene's P+12
 * mask; side 9 always) and the large monsters' other cells blocked (on 1) or cleared, with flag 0x246 set meanwhile.
 * Returns flag 0x246's clear (X002 export 14's result) */
ORIG(0x06074468) s32 x012_block_hostiles(u16 *attr, s16 unit, s16 on)
{
    s16 ids[74], n = 0, side, s;
    u16 mask;
    x002_flag_set_stub(0x246);
    side = x012_field_u8(unit, 23);
    mask = x012_p12(side) & 0xFDFF;
    for (s = 0; s <= 9; s++) {
        if (s == side) continue;
        if (s1st_shr(mask, s) & 1) continue;
        n += x012_side_units(ids + n, s, GS[0x101]);
    }
    x012_block_units(attr, ids, n, on);
    x012_block_big_monsters(attr, on);
    return x002_flag_clear_stub(0x246);
}

/* ---- movement-cost maps (0x0607BAE0 records which kind was made last) ----------------------------------------- */

/* export 65: the movement-cost map from (x, y) for the unit with mp (64 a cell): none when flags is 1 and its slot is
 * immobile (slot flags 2, or 8 while the slot param's event flag is clear), when +0xA9 is set, or for unit 31 in
 * battle 100. Off the map the cost map is only cleared (returns 0). The unit's own large-unit cells are unblocked
 * (+0x45), the scene's hook 37 gets the terrain cost table, then the flood fill (export 0; mode 1 for movement types
 * 5 and 6, +0x51), whose result is returned */
ORIG(0x06073560) s32 x012_move_range_from(s16 unit, s16 x, s16 y, u16 *cost, u16 *attr, s32 mp, s16 flags)
{
    s32 r;
    s8 b;
    if (flags == 1) {
        if (x012_slot_flags(unit) & 2) mp = 0;
        else if ((x012_slot_flags(unit) & 8) && !x002_flag_stub((s16)x012_slot_param(unit))) mp = 0;
    }
    if (x012_field_s8(unit, 41)) mp = 0;
    if (S3_BATTLE == 100 && unit == 31) mp = 0;
    r = x012_on_map(x, y);
    if (!(s16)r) {
        x012_map_fill(cost);
        return r;
    }
    b = *(s8 *)x012_field(unit, -59);
    if (b & 4) x012_block_big(unit, attr, 0, 3);
    else if (b & 0x10) x012_block_big(unit, attr, 0, 5);
    else if (b & 0x20) x012_block_big(unit, attr, 0, 0);
    scene_hook37(unit, COST_TABLE);
    return x012_cost_fill(x, y, mp, attr, cost, (u16)(x012_field_u8(unit, -47) - 5) <= 1);
}

/* export 52: the unit's movement-cost map from its cell with its movement (+0x88) and slot limits (export 65 flags
 * 1), the cells of the units it is hostile to blocked meanwhile (export 74), inside the scene's hook 35 (1 before, 0
 * after); 0x0607BAE0 = 2. Returns hook 35's result after */
ORIG(0x060736A0) s32 x012_unit_move_range(s16 unit, u16 *cost, u16 *attr)
{
    s32 r;
    scene_hook35(unit, attr, 1);
    x012_block_hostiles(attr, unit, 1);
    x012_move_range_from(unit, x012_field_u8(unit, -4), x012_field_u8(unit, -2), cost, attr,
                         x012_field_u8(unit, 8) << 6, 1);
    x012_block_hostiles(attr, unit, 0);
    r = scene_hook35(unit, attr, 0);
    *(s16 *)0x0607BAE0 = 2;
    return r;
}

/* the same without the slot limits (export 65 flags 0; export 6's) */
ORIG(0x06073740) s32 x012_unit_move_range_free(s16 unit, u16 *cost, u16 *attr)
{
    s32 r;
    scene_hook35(unit, attr, 1);
    x012_block_hostiles(attr, unit, 1);
    x012_move_range_from(unit, x012_field_u8(unit, -4), x012_field_u8(unit, -2), cost, attr,
                         x012_field_u8(unit, 8) << 6, 0);
    x012_block_hostiles(attr, unit, 0);
    r = scene_hook35(unit, attr, 0);
    *(s16 *)0x0607BAE0 = 2;
    return r;
}

/* the unit's movement-cost map from (x, y) with a number of cells (export 65 flags 1, hostiles blocked, hook 35
 * around); 0x0607BAE0 = 0 */
ORIG(0x060737E0) s32 x012_move_range_at(s16 unit, s16 x, s16 y, s16 cells, u16 *cost, u16 *attr)
{
    s32 r;
    scene_hook35(unit, attr, 1);
    x012_block_hostiles(attr, unit, 1);
    x012_move_range_from(unit, x, y, cost, attr, cells * 64, 1);
    x012_block_hostiles(attr, unit, 0);
    r = scene_hook35(unit, attr, 0);
    *(s16 *)0x0607BAE0 = 0;
    return r;
}

/* the unit's cost map for paths: from its cell with 256 cells of movement, side 9's cells blocked and, for a unit with
 * +0x45 bit 0, its hostiles' (else every blocked mark cleared first); every mark cleared after; 0x0607BAE0 = 1 */
ORIG(0x06073868) s32 x012_unit_path_costs(s16 unit, u16 *cost, u16 *attr)
{
    s16 ids[74], n;
    s32 r;
    if (*(s8 *)x012_field(unit, -59) & 1) x012_block_hostiles(attr, unit, 1);
    else x012_unblock_all(attr);
    n = x012_side_units(ids, 9, GS[0x101]);
    scene_hook35(unit, attr, 1);
    x012_block_units(attr, ids, n, 1);
    x012_move_range_from(unit, x012_field_u8(unit, -4), x012_field_u8(unit, -2), cost, attr, 0x4000, 1);
    x012_unblock_all(attr);
    r = scene_hook35(unit, attr, 0);
    *(s16 *)0x0607BAE0 = 1;
    return r;
}

/* ---- spells a unit can cast ----------------------------------------------------------------------------------- */

/* the unit's spells (record +0x24: 3 {id, level}) of a kind (spell row byte 1; 4 any; spell 5 counts as kind 0 too)
 * whose row byte 3 is 0, into out as {id, level}; none for a silenced unit (+0xA1) of side 0 or of class 2 or 3
 * (+0x44). Returns how many */
ORIG(0x0607792C) s32 x012_unit_spells(s16 unit, s16 kind, spell_t *out)
{
    u8 *p, *e;
    s16 i, n = 0;
    if (!x012_field_u8(unit, 23) && x012_field_s8(unit, 33)) return 0;
    if ((u16)(x012_field_u8(unit, -60) - 2) <= 1 && x012_field_s8(unit, 33)) return 0;
    p = x012_field(unit, -92);
    for (i = 0; i <= 2; i++, p += 2) {
        if (!SPELL_UGET(p)) continue;
        e = x002_spell_row_stub(SPELL_UGET(p));
        if (!(e[1] == kind || kind == 4 || (SPX_BEH(SPELL_UGET(p)) == 5 && !kind))) continue;
        if (e[3]) continue;
#if OPT_SCENARIO_BANKS
        /* S2's battle 69: S1's characters (0-19) leave out spell 5 and take a level-4 spell as level 3 (S2 X012
         * 0x060779D4, 0x060779FE; S2_BATTLE_RULES.md case I) */
        if (S2_BATTLE69() && unit <= 19 && SPX_BEH(SPELL_UGET(p)) == 5) continue;
#endif
        out[n * 2] = SPELL_UGET(p);
        out[n * 2 + 1] = p[1];
#if OPT_SCENARIO_BANKS
        if (S2_BATTLE69() && unit <= 19 && p[1] == 4) out[n * 2 + 1] = 3;
#endif
        n++;
    }
    return n;
}

/* the unit's spells of a kind (0x0607792C) at every level its MP (+0x84) pays for (the level's cost: row +6 + 4
 * (level - 1)), highest first, into out as {id, level}; only the highest when best is 1. Returns how many */
ORIG(0x0607349C) s32 x012_castable(s16 unit, s16 kind, spell_t *out, s16 best)
{
    spell_t sp[8];
    u8 *e;
    s16 mp = x012_field_u8(unit, 4), n, i, m = 0, l, lv;
    n = x012_unit_spells(unit, kind, sp);
    for (i = 0; i < n; i++) {
        e = x002_spell_row_stub(sp[i * 2]);
        for (lv = sp[i * 2 + 1]; lv > 0; lv = l) {
            l = lv - 1;
            if (e[6 + l * 4] > mp) continue;
            out[m * 2] = sp[i * 2];
            out[m * 2 + 1] = lv;
            m++;
            if (best == 1) break;
        }
    }
    return m;
}

/* ---- unit lists ------------------------------------------------------------------------------------------------- */

/* the unit's own side on the current front (0x060747EC), or export 69 mode 1 when Confuse, berserk or Charm changes
 * its sides */
ORIG(0x06074AA4) s32 x012_own_side_units(s16 unit, s16 *out)
{
    if (x012_field_s8(unit, 31) || x012_field_s8(unit, 40) || x012_field_s8(unit, 36))
        return (s16)x012_list_candidates(unit, out, 1);
    return (s16)x012_side_units(out, x012_field_u8(unit, 23), GS[0x101]);
}

/* the units of a list (n, at most 74) whose HP is below a share of their max HP that depends on their level (+0x13):
 * two thirds up to level 10, a quarter up to 50, a fifth above; kept in place and in order. Returns how many */
ORIG(0x06074B20) s32 x012_filter_badly_hurt(s16 *ids, s16 n)
{
    s16 tmp[74], i, m = 0, hp, max, lv, u;
    for (i = 0; i < n; i++) tmp[i] = ids[i];
    for (i = 0; i < n; i++) {
        u = tmp[i];
        hp = x012_field_s16(u, 2);
        max = x012_field_s16(u, -112);
        lv = x012_field_u8(u, -109);
        if (hp >= (lv <= 10 ? s1st_div(max, 3) * 2 : lv <= 50 ? s1st_div(max, 4) : s1st_div(max, 5))) continue;
        ids[m++] = u;
    }
    return m;
}

/* the event map (64 x 64 bytes: high nibble a kind, low nibble an id) and the four neighbours {dx, dy} by direction */
#define EVENT_MAP  ((const u8 *)0x060B8000)
#define NEIGHBOURS ((const s16 *)0x0607B9F4)

/* the direction (0-3) of the first cell next to (x, y) of kind 3 in the event map whose scene event (code 19 with the
 * cell's id) has its flag clear; -1 none */
ORIG(0x06073F54) s32 x012_adjacent_event(s16 x, s16 y)
{
    s16 k, nx, ny;
    u8 b;
    const s16 *e;
    for (k = 0; k <= 3; k++) {
        nx = x + NEIGHBOURS[k * 2];
        ny = y + NEIGHBOURS[k * 2 + 1];
        if (!(s16)x012_on_map(nx, ny)) continue;
        b = EVENT_MAP[ny * 64 + nx];
        if (b >> 4 != 3) continue;
        for (e = SCENE_EVENTS; *e != -1; e += 6) {
            if ((*e & 0xFFF) != 19 || e[1] != (b & 15)) continue;
            if (x002_flag_stub(e[2])) break;
            return k;
        }
    }
    return -1;
}

/* ---- the flood fill (export 0) ----------------------------------------------------------------------------------- */

/* the height factors (0x0607FB00, by height difference + 128: 257 entries). Down |d|: 8 d^2 + 114 |d| + 0x1CCC (mode
 * 1: 2 d^2 + 41 |d| + 0x1CCC); up d: 16 d^2 + 327 d + 0x1CCC (mode 1: 2 d^2 + 352 d + 0x1CCC). Bit 0 (the step needs
 * movement flag 0x40) going down more than 17 or up more than 9; in mode 1 only up more than 65. A flat step on
 * cost-64 terrain costs 0x1CCC x 64 >> 13 = 57 */
ORIG(0x06070844) void x012_cost_table_build(s16 mode)
{
    s32 k, d, v;
    for (k = 0; k <= 256; k++) {
        d = k - 128;
        if (k <= 127) {
            v = (mode ? 2 * d * d - 41 * d : 8 * d * d - 114 * d) + 0x1CCC;
            HEIGHT_F[k] = mode || d >= -17 ? v & ~1 : v | 1;
        } else {
            v = (mode ? 2 * d * d + 352 * d : 16 * d * d + 327 * d) + 0x1CCC;
            HEIGHT_F[k] = d > (mode ? 65 : 9) ? v | 1 : v & ~1;
        }
    }
}

/* one neighbour of the flood fill at cost c: one with a lower cost is open (1); else the step's cost (from the
 * expanded cell's attribute mv) is added, and a total within mp and below the neighbour's cost is queued (out of its
 * old bucket) and kept (1) */
static inline __attribute__((always_inline)) s32 x012_relax(s32 n, u32 mv, s32 c, s32 mp, const u16 *attr,
                                                            u16 *cost, s32 diag)
{
    s32 cn = *(u16 *)((u8 *)cost + n), nc;
    if (cn < c) return 1;
    nc = c + (s32)(diag ? x012_step_cost_diag(n, mv, COST_TABLE, attr) : x012_step_cost(n, mv, COST_TABLE, attr));
    if (nc > mp || nc >= cn) return 0;
    if (cn != 0xFFFF) x012_q_remove(n);
    x012_q_push(n, nc);
    *(u16 *)((u8 *)cost + n) = nc;
    return 1;
}

#if OPT_FIX_SLOWDOWN
/* OPT_FIX_SLOWDOWN: x012_cost_fill with the same writes and result, quicker: the two 0xFFFF fills by words, and each neighbour's step cost
 * (x012_step_cost / _diag) and its bucket removal and insertion (x012_q_remove / x012_q_push) inline, with the cost table, the height
 * factors' row for the expanded cell's height and the queue's addresses read once. Cells off the map are read and written at the same
 * addresses as the original does (the neighbours of a border cell) */
static inline __attribute__((always_inline)) void x012_fill_ffff(u16 *p, s32 n)
{
    s32 i;
    if (!((u32)p & 3)) {
        u32 *w = (u32 *)p;
        for (i = n >> 1; i > 0; i -= 8, w += 8) {
            w[0] = 0xFFFFFFFF; w[1] = 0xFFFFFFFF; w[2] = 0xFFFFFFFF; w[3] = 0xFFFFFFFF;
            w[4] = 0xFFFFFFFF; w[5] = 0xFFFFFFFF; w[6] = 0xFFFFFFFF; w[7] = 0xFFFFFFFF;
        }
    } else
        for (i = 0; i < n; i++) p[i] = 0xFFFF;
}

static inline __attribute__((always_inline)) s32 x012_relax_fast(s32 n, s32 mvflag, s32 c, s32 mp, const u16 *attr, u16 *cost,
                                                                 const u32 *hrow, const u16 *ct, u8 *qb, u8 *qn, u8 *qp, s32 *pend, s32 diag)
{
    s32 cn = *(u16 *)((u8 *)cost + n), nc, a;
    u32 t, f, st;
    if (cn < c) return 1;
    a = *(const s16 *)((const u8 *)attr + n);
    if (a & 0x80) return 0;                 /* blocked: 0xFFFF, never within mp or below a cost */
    if (diag && !(u8)a) return 0;
    t = ct[a & 15];
    if (t == 0xFFFF) return 0;
    if (diag) t = (u16)(t * 0x16A) >> 8;
    f = hrow[(u16)a >> 8];
    if ((f & 1) && !(a & mvflag)) return 0;
    st = (f * t) >> 13;
    if (!st) st = 1;
    nc = c + (s32)st;
    if (nc > mp || nc >= cn) return 0;
    if (cn != 0xFFFF) {
        s16 prev = *(s16 *)(qp + n), next = *(s16 *)(qn + n);
        if (prev < 0) *(s16 *)(qb - (prev + 2)) = next;
        else *(s16 *)(qn + prev) = next;
        if (next != -1) *(s16 *)(qp + next) = prev;
        (*pend)--;
    }
    {
        s32 b = (nc * 2) & 0xFFF;
        s16 head = *(s16 *)(qb + b);
        *(s16 *)(qn + n) = head;
        if (head != -1) *(s16 *)(qp + head) = n;
        *(s16 *)(qp + n) = -b - 2;
        *(s16 *)(qb + b) = n;
        (*pend)++;
    }
    *(u16 *)((u8 *)cost + n) = nc;
    return 1;
}

static s32 x012_cost_fill_fast(s32 x, s32 y, s32 mp, const u16 *attr, u16 *cost, s16 mode)
{
    s32 cell = (y * 64 + x) * 2, c, open, k, pend = 1;       /* the cells queued and not yet taken */
    s16 *head;
    u32 mv;
    const u16 *ct = COST_TABLE;
    u8 *qb, *qn = Q_NEXT, *qp = Q_PREV;
    x012_fill_ffff(cost, 0x1000);
    qb = Q_BUCKETS;
    x012_fill_ffff((u16 *)qb, 0x800);
    x012_cost_table_build(mode);
    x012_q_push(cell, 0);
    *(u16 *)((u8 *)cost + cell) = 0;
    for (c = 0; c < mp; c++) {
        head = (s16 *)(qb + ((c * 2) & 0xFFF));
        cell = *head;
        if (cell == -1) continue;
        *head = -1;
        do {
            const u32 *hrow;
            pend--;
            s32 mvflag;
            mv = *(const u16 *)((const u8 *)attr + cell);
            hrow = HEIGHT_F + 128 - (u8)(mv >> 8);
            mvflag = mv & 0x40;
            open = 0;
            for (k = 0; k < 4; k++)        /* -y, +y, -x, +x */
                if (x012_relax_fast(cell + ((k & 2) ? ((k & 1) ? 2 : -2) : ((k & 1) ? 128 : -128)), mvflag, c, mp, attr, cost,
                                    hrow, ct, qb, qn, qp, &pend, 0))
                    open |= (k & 2) ? ((k & 1) ? 8 : 4) : ((k & 1) ? 2 : 1);
            for (k = 0; k < 4; k++)        /* the diagonals, each when either straight neighbour beside it is open */
                if (open & (((k & 2) ? 2 : 1) | ((k & 1) ? 8 : 4)))
                    x012_relax_fast(cell + ((k & 2) ? 128 : -128) + ((k & 1) ? 2 : -2), mvflag, c, mp, attr, cost, hrow,
                                    ct, qb, qn, qp, &pend, 1);
            cell = *(s16 *)(qn + cell);
        } while (cell != -1);
        if (!pend) break;           /* nothing queued: the buckets left are all empty, the rest of the loop reads them and writes nothing */
    }
    return mp;
}
#endif

/* export 0: the movement-cost map from (x, y) with mp: cost map cleared to 0xFFFF, the height factors for the mode
 * (0x06070844), then the cells by cost through the bucket queue: each cell's four straight neighbours (-y, +y, -x,
 * +x), then a diagonal when either straight neighbour next to it is open. Costs above mp aren't kept. Returns mp */
ORIG(0x06070AD8) s32 x012_cost_fill(s32 x, s32 y, s32 mp, const u16 *attr, u16 *cost, s16 mode)
{
    s32 cell = (y * 64 + x) * 2, c, open;
    s16 *head;
    u32 mv;
#if OPT_FIX_SLOWDOWN
    return x012_cost_fill_fast(x, y, mp, attr, cost, mode);
#endif
    x012_map_fill(cost);
    x012_table_fill();
    x012_cost_table_build(mode);
    x012_q_push(cell, 0);
    *(u16 *)((u8 *)cost + cell) = 0;
    for (c = 0; c < mp; c++) {
        head = (s16 *)(Q_BUCKETS + ((c * 2) & 0xFFF));
        cell = *head;
        if (cell == -1) continue;
        *head = -1;
        do {
            mv = *(const u16 *)((const u8 *)attr + cell);
            open = x012_relax(cell - 128, mv, c, mp, attr, cost, 0);
            open |= x012_relax(cell + 128, mv, c, mp, attr, cost, 0) << 1;
            open |= x012_relax(cell - 2, mv, c, mp, attr, cost, 0) << 2;
            open |= x012_relax(cell + 2, mv, c, mp, attr, cost, 0) << 3;
            if (open & 5) x012_relax(cell - 130, mv, c, mp, attr, cost, 1);
            if (open & 9) x012_relax(cell - 126, mv, c, mp, attr, cost, 1);
            if (open & 6) x012_relax(cell + 126, mv, c, mp, attr, cost, 1);
            if (open & 10) x012_relax(cell + 130, mv, c, mp, attr, cost, 1);
            cell = *(s16 *)(Q_NEXT + cell);
        } while (cell != -1);
    }
    return mp;
}

/* export 6: the unit's movement range: its cost map without slot limits (0x06073740), the cells under a large unit
 * set to cost 0 (+0x45 bit 2 the 3 x 3 square; bit 5 the radius-2 diamond, cells on the map), then the range map from
 * it (export 4), whose result is returned */
ORIG(0x06070F20) s32 x012_unit_move_range_maps(s16 unit, u8 *range, u16 *cost, u16 *attr)
{
    s16 dx, dy, w, x, y, nx, ny;
    s8 b;
    x012_unit_move_range_free(unit, cost, attr);
    b = *(s8 *)x012_field(unit, -59);
    if (b & 4) {
        for (dx = -1; dx <= 1; dx++)
            for (dy = -1; dy <= 1; dy++) {
                nx = dx + x012_field_u8(unit, -4);
                ny = dy + x012_field_u8(unit, -2);
                cost[ny * 64 + nx] = 0;
            }
    } else if (b & 0x20) {
        x = x012_field_u8(unit, -4);
        y = x012_field_u8(unit, -2);
        for (dy = -2; dy <= 2; dy++) {
            w = 2 - (dy >= 0 ? dy : -dy);
            for (dx = -w; dx <= w; dx++) {
                nx = x + dx;
                ny = y + dy;
                if ((s16)x012_on_map(nx, ny)) cost[ny * 64 + nx] = 0;
            }
        }
    }
    return x012_range_from_cost(range, cost);
}

/* is (x1, y1)'s cost in the cost map exactly (x2, y2)'s plus a diagonal step onto it */
ORIG(0x060717DC) s32 x012_cost_follows_diag(const s16 *cmap, const u16 *attr, s16 x1, s16 y1, s16 x2, s16 y2)
{
    s32 p2 = CELL(x2, y2) * 2, p1 = CELL(x1, y1) * 2;
    s16 st = x012_step_cost_diag(p1, *(const u16 *)((const u8 *)attr + p2), COST_TABLE, attr);
    return (s16)(*(const s16 *)((const u8 *)cmap + p2) + st) == *(const s16 *)((const u8 *)cmap + p1);
}

/* export 29: the cells from the unit's cell toward (x, y) (export 23 into 0x0607BB00, reversed, every cell passed)
 * cut after 1, 2 or 3 steps (random(140) below 50, below 90, else) and then past any cells of terrain 10; -1 -1 for no
 * path (returns -1). Returns the terrain where it stopped (-1 at the path's end) */
ORIG(0x060711B0) s32 x012_path_to_partial(s16 unit, s16 x, s16 y, s16 *xy, const u16 *cost, const u16 *attr)
{
    s16 k;
    s32 r;
    if ((s16)x012_path_search(x, y, (s16 *)0x0607BB00, cost, attr) == -1) {
        xy[0] = -1;
        xy[1] = -1;
        return -1;
    }
    r = (s16)s1st_random(140);
    k = r <= 49 ? 1 : r <= 89 ? 2 : 3;
    x012_path_reverse((s16 *)0x0607BB00);
    x012_dirs_to_cells((s16 *)0x0607BB00, xy, (u16)x012_field_u8(unit, -4), (u16)x012_field_u8(unit, -2));
    while ((r = (s16)x012_map_terrain(attr, xy[k * 2 - 2], xy[k * 2 - 1])) == 10) {
        if ((r = xy[k * 2 - 2]) == -1) break;
        k++;
    }
    xy[k * 2] = -1;
    xy[k * 2 + 1] = -1;
    return r;
}

/* ---- the path search (export 23) --------------------------------------------------------------------------------- */

/* one neighbour of a path step back from (x, y): on the map with a cost; a straight one is open (bit); taken when the
 * cost of (x, y) is exactly its cost plus the step onto (x, y) (0x06071770, diagonal 0x060717DC) and its cost is below
 * the best so far (c) */
static inline __attribute__((always_inline)) s32 x012_path_back(s16 x, s16 y, s16 nx, s16 ny, const u16 *cost,
                                                                const u16 *attr, u32 *c, s32 *open, s32 bit)
{
    u32 cn;
    if ((s16)x012_on_map(nx, ny) != 1) return 0;
    cn = (u16)x012_cost_at(nx, ny, cost);
    if (cn == 0xFFFF) return 0;
    *open |= bit;
    if ((s16)(bit ? x012_cost_follows((const s16 *)cost, attr, x, y, nx, ny)
                  : x012_cost_follows_diag((const s16 *)cost, attr, x, y, nx, ny)) != 1 || *c <= cn)
        return 0;
    *c = cn;
    return 1;
}

/* export 23: a path to (x, y) in a cost map (export 0's) back to the map's start (cost 0): from (x, y), each step to
 * the neighbour the cost came from, the lowest such cost winning (+x, -x, -y, +y, then a diagonal next to an open
 * straight neighbour: -x-y, +x-y, -x+y, +x+y), as the direction codes of the steps back into dirs, -1 ended. Returns
 * the count; -1 when (x, y) is unreachable (dirs[0] = -1) or a step finds no such neighbour (dirs not ended) */
ORIG(0x0607134C) s32 x012_path_search(s16 x, s16 y, s16 *dirs, const u16 *cost, const u16 *attr)
{
    u16 n = 0;
    u32 c;
    s32 open, best, d;
    for (;;) {
        c = (u16)x012_cost_at(x, y, cost);
        if (!c) {
            dirs[n] = -1;
            return (s16)n;
        }
        if (c == 0xFFFF) {
            dirs[0] = -1;
            return -1;
        }
        best = open = 0;
        if (x012_path_back(x, y, x + 1, y, cost, attr, &c, &open, 8)) best = 8;
        if (x012_path_back(x, y, x - 1, y, cost, attr, &c, &open, 4)) best = 4;
        if (x012_path_back(x, y, x, y - 1, cost, attr, &c, &open, 1)) best = 1;
        if (x012_path_back(x, y, x, y + 1, cost, attr, &c, &open, 2)) best = 2;
        if ((open & 5) && x012_path_back(x, y, x - 1, y - 1, cost, attr, &c, &open, 0)) best = 16;
        if ((open & 9) && x012_path_back(x, y, x + 1, y - 1, cost, attr, &c, &open, 0)) best = 32;
        if ((open & 6) && x012_path_back(x, y, x - 1, y + 1, cost, attr, &c, &open, 0)) best = 64;
        if ((open & 10) && x012_path_back(x, y, x + 1, y + 1, cost, attr, &c, &open, 0)) best = 128;
        switch (best) {
        case 8: d = 0; x++; break;
        case 1: d = 1; y--; break;
        case 4: d = 2; x--; break;
        case 2: d = 3; y++; break;
        case 16: d = 4; x--; y--; break;
        case 32: d = 5; x++; y--; break;
        case 64: d = 6; x--; y++; break;
        case 128: d = 7; x++; y++; break;
        default: return -1;
        }
        dirs[n++] = d;
    }
}

/* ---- AI helpers ------------------------------------------------------------------------------------------------ */

/* the scene's AI strategy (hook 33) for a unit that isn't berserk (+0xA8; 0 then) */
ORIG(0x060780B8) s32 x012_ai_scene_strategy(s16 unit, u16 *cost, u16 *attr, void *act, void *ctx)
{
    if (x012_field_s8(unit, 40)) return 0;
    return (s16)scene_hook33(unit, cost, attr, act, ctx);
}

/* the AI counter (AI bits 12-14) stepped: past 5 it restarts at 0 for k 3 or 5, else at -1 (7); returns the value */
ORIG(0x06078858) s32 x012_ai_count_step(s16 unit, s16 k)
{
    s16 v = x012_ai_bits12(unit) + 1;
    if (v > 5) v = k == 3 || k == 5 ? 0 : -1;
    x012_ai_set_bits12(unit, v);
    return v;
}

/* a weighted random pick 0-5 by row k (0-2) of the weights at 0x0607BAC4 (6 signed bytes; the first whose running
 * total is above random(240)); k above 2: the AI counter step (0x06078858) */
ORIG(0x060787B8) s32 x012_ai_pick(s16 unit, s16 k)
{
    s16 acc[6], r, j;
    const s8 *w = (const s8 *)0x0607BAC4 + k * 6;
    if (k > 2) return (s16)x012_ai_count_step(unit, k);
    acc[0] = w[0];
    for (j = 1; j <= 5; j++) acc[j] = acc[j - 1] + w[j];
    r = s1st_random(240);
    for (j = 0; j <= 5; j++)
        if (acc[j] > r) return j;
    return 0;
}

/* when the target of the unit's AI mode (slot byte 35 + 3 mode) is a monster with no HP left and the mode's byte 36
 * has bits 2-3 = 1, the AI mode becomes byte 36 >> 4. Returns the original's r0 */
ORIG(0x06075FD4) s32 x012_ai_next_mode_on_kill(s16 unit)
{
    s16 m = x012_ai_mode(unit), v, nb;
    s32 r;
    v = x012_slot_b35(unit, m);
    r = x012_target_kind(v);
    if ((s16)r || v <= 127) return r;
    r = x012_field_s16(v, 2);
    if (r > 0) return r;
    nb = x012_slot_b36(unit, m);
    r = (nb & 12) >> 2;
    if (r != 1) return r;
    return (s32)x012_ai_set_mode(unit, nb >> 4);
}

/* 1 added to votes[i] of each unit of the list (n) with the lowest HP (counted from 1,000) */
ORIG(0x0607B7B4) void x012_vote_lowest_hp(const s16 *ids, s16 n, s16 *votes)
{
    s16 i, low = 1000, hp;
    for (i = 0; i < n; i++) {
        hp = x012_field_s16(ids[i], 2);
        if (hp < low) low = hp;
    }
    for (i = 0; i < n; i++)
        if ((s16)x012_field_s16(ids[i], 2) == low) votes[i]++;
}

/* the unit's spells (record +0x24, 3 {id, level}) whose row has byte 1 0 and byte 3 t, into out as {id, level};
 * returns how many */
static inline __attribute__((always_inline)) s32 x012_spells_type(s16 unit, spell_t *out, u32 t)
{
    u8 *p = x012_field(unit, -92), *e;
    s16 i, n = 0;
    for (i = 0; i <= 2; i++, p += 2) {
        if (!SPELL_UGET(p)) continue;
        e = x002_spell_row_stub(SPELL_UGET(p));
        if (e[1] || e[3] != t) continue;
        out[n * 2] = SPELL_UGET(p);
        out[n * 2 + 1] = p[1];
        n++;
    }
    return n;
}

ORIG(0x06077A18) s32 x012_unit_spells_t1(s16 unit, spell_t *out)
{
    return x012_spells_type(unit, out, 1);
}

ORIG(0x06077AA4) s32 x012_unit_spells_t2(s16 unit, spell_t *out)
{
    return x012_spells_type(unit, out, 2);
}

/* export 71: the status bytes +0x9B..+0xA4 and +0xA6..+0xA9 cleared (+0xA5, the skipped turn, kept); returns the
 * last one's address */
ORIG(0x0607595C) u8 *x012_unit_clear_status(s16 unit)
{
    s32 k;
    u8 *p = 0;
    for (k = 27; k <= 41; k++) {
        if (k == 37) continue;
        p = x012_field(unit, k);
        *p = 0;
    }
    return p;
}

/* ---- regions and triggers -------------------------------------------------------------------------------------- */

/* region k's flag (0x200 + k; 0x210 + k in group 2, 0x250 + k in 3, 0x260 + k in 4: game state +0x101): tested (test
 * non-zero; returns it) or set (returns 0); 0 for k above 16 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x06076F10) s32 x012_region_flag(s16 k, s16 test)
{
    u32 g;
    s16 f;
    if (k > 16) return 0;
    g = GS[0x101] - 1;
    f = (g == 1 ? 0x210 : g == 2 ? 0x250 : g == 3 ? 0x260 : 0x200) + k;
    if (test) return (s16)x002_flag_stub(f);
    x002_flag_set_stub(f);
    return 0;
}

/* export 26: each region of the active table (count at +2) with a live side-0 unit in it (export 33) gets its flag set
 * (0x06076F10); nothing in battle 90 once game state +0x11F bit 0 is set. Returns 1 (0 without a table) */
ORIG(0x06076D90) s32 x012_region_triggers_round(void)
{
    u8 *t;
    s16 k;
    if (S3_BATTLE == 90 && (GS[0x11F] & 1)) return 1;
    t = x012_table(GS[0x101]);
    if (!t) return 0;
    for (k = 0; k < *(s16 *)(t + 2); k++)
        if ((s16)x012_region_check(k, 0, 0, 0, 0) == 1) x012_region_flag(k, 0);
    return 1;
}

/* export 68: the AI trigger mask (bits 8-11) = the set triggers whose condition (bit 7 clear) is a region whose flag
 * is set (0x06076F10). Returns the setter's result (0 without a slot) */
ORIG(0x06076E30) u32 *x012_unit_update_region_mask(s16 unit)
{
    u8 *s = x012_slot(unit), c;
    s16 k, m = 0;
    if (!s) return 0;
    for (k = 0; k <= 3; k++) {
        c = s[19 + k * 4];
        if (c == 0xFF || (c & 0x80)) continue;
        if ((s16)x012_region_flag(c & 0x7F, 1)) m |= s1st_shl(1, k);
    }
    return x012_ai_set_trigger_mask(unit, m);
}

/* the first trigger in mask (bit k) whose action has bit 4 (slot +20 + 4 k) switches the AI to its mode (+22 + 4 k;
 * 15 when that mode has no target byte); returns 1, or 0 when none (or no slot) */
ORIG(0x060768D0) s32 x012_ai_trigger_fire(s16 unit, s16 mask)
{
    u8 *s = x012_slot(unit), *t;
    s16 k, m;
    if (!s) return 0;
    for (k = 0; k <= 3; k++) {
        if (!(s1st_shr(mask, k) & 1)) continue;
        t = s + k * 4;
        if (!(t[20] & 0x10)) continue;
        m = t[22];
        if ((s16)x012_slot_b35(unit, m) == 0xFF) m = 15;
        x012_ai_set_mode(unit, m);
        return 1;
    }
    return 0;
}

/* ---- regions (the active table's +0xA9A: 18-byte entries {kind, corners}) ------------------------------------ */

/* which side of the line through a and b the point p is: 1 on the segment, 0 or 2 one side or the other (2 also on
 * the line past the segment, or when the line's crossing coordinate is below 0), 3 when a and b are the same cell.
 * The line is followed along its longer axis: its x at p's y when steep, else its y at p's x */
ORIG(0x06076654) s32 x012_line_side(s16 ax, s16 ay, s16 bx, s16 by, s16 px, s16 py)
{
    s16 dy = by - ay >= 0 ? by - ay : ay - by, dx = bx - ax >= 0 ? bx - ax : ax - bx, l, d;
    if (dy > dx || !dx) {
        if (!dy) return 3;
        l = bx + s1st_div((bx - ax) * (py - by), by - ay);
        if (l < 0) return 2;
        d = l - px;
        if (d) return d > 0 ? 0 : 2;
        if (ay >= by) return ay >= py && py >= by ? 1 : 2;
        return by >= py && py >= ay ? 1 : 2;
    }
    l = by + s1st_div((by - ay) * (px - bx), bx - ax);
    if (l < 0) return 2;
    d = l - py;
    if (d) return d > 0 ? 0 : 2;
    if (ax >= bx) return ax >= px && px >= bx ? 1 : 2;
    return bx >= px && px >= ax ? 1 : 2;
}

/* export 43: is (px, py) in the triangle (x1, y1), (x2, y2), (x3, y3) (an edge counts): for each edge the point on the
 * same side as the third corner (0x06076654; an edge of one cell passes) */
ORIG(0x0607653C) s32 x012_point_in_triangle(s16 px, s16 py, s16 x1, s16 y1, s16 x2, s16 y2, s16 x3, s16 y3)
{
    s8 v;
    v = x012_line_side(x1, y1, x2, y2, px, py);
    if (v == 1) return 1;
    if (!(v & 1) && (u8)x012_line_side(x1, y1, x2, y2, x3, y3) != v) return 0;
    v = x012_line_side(x3, y3, x1, y1, px, py);
    if (v == 1) return 1;
    if (!(v & 1) && (u8)x012_line_side(x3, y3, x1, y1, x2, y2) != v) return 0;
    v = x012_line_side(x3, y3, x2, y2, px, py);
    if (v == 1 || (v & 1)) return 1;
    return (u8)x012_line_side(x3, y3, x2, y2, x1, y1) == v;
}

/* is the unit a guest: the character id (slot +12) of a code-91 slot in tables 1-4 */
ORIG(0x06076F90) s32 x012_is_guest(s16 unit)
{
    s16 ids[74], n = 0, g, i;
    u8 *t, *e;
    for (g = 1; g <= 4; g++) {
        t = x012_table(g);
        if (!t) continue;
        for (i = 0; i < *(s16 *)t; i++) {
            e = t + i * 52;
            if (*(s16 *)(e + 10) == 91) ids[n++] = e[22];
        }
    }
    if (!n) return 0;
    for (i = 0; i < n; i++)
        if (ids[i] == unit) return 1;
    return 0;
}

/* the side-0 units alive in a triangle (export 43) appended to ally_ids (from *ally_n, written back), guests left out
 * (0x06076F90) while flag 0x139 is set; returns 1 when there is one. With other_ids, the live units of sides 1, 4, 5
 * and 6 in it appended there too (from *other_n) */
ORIG(0x06076290) s32 x012_region_tri_units(s16 x1, s16 y1, s16 x2, s16 y2, s16 x3, s16 y3, s16 *ally_ids,
                                           s16 *ally_n, s16 *other_ids, s16 *other_n)
{
    s16 own[76], oth[76], n, i, k, u, sd;
    s32 hit = 0;
    n = x012_side_units(own, 0, GS[0x101]);
    k = ally_n ? *ally_n : 0;
    for (i = 0; i < n; i++) {
        u = own[i];
        if (x012_field_s16(u, 2) <= 0) continue;
        if (x002_flag_stub(0x139) && (s16)x012_is_guest(u) == 1) continue;
        if (!(s16)x012_point_in_triangle(x012_field_u8(u, -4), x012_field_u8(u, -2), x1, y1, x2, y2, x3, y3)) continue;
        hit = 1;
        if (ally_ids) ally_ids[k++] = u;
    }
    if (ally_ids) *ally_n = k;
    if (other_ids) {
        n = 0;
        for (sd = 1; sd <= 6; sd++)
            if ((u16)(sd - 2) > 1) n += x012_side_units(oth + n, sd, GS[0x101]);
        k = *other_n;
        for (i = 0; i < n; i++) {
            u = oth[i];
            if (x012_field_s16(u, 2) <= 0) continue;
            if (!(s16)x012_point_in_triangle(x012_field_u8(u, -4), x012_field_u8(u, -2), x1, y1, x2, y2, x3, y3))
                continue;
            other_ids[k++] = u;
        }
        *other_n = k;
    }
    return hit == 1;
}

/* export 33: does region k of the active table (kind byte 3 a triangle, else a quad as two triangles: corners 1, 2, 4
 * and 3, 2, 4) hold a live side-0 unit (0x06076290; the counts cleared first, the lists filled as there). 0 for k -1,
 * no table, or k past the table's regions (+2) */
ORIG(0x06076130) s32 x012_region_check(s16 k, s16 *ally_ids, s16 *ally_n, s16 *other_ids, s16 *other_n)
{
    u8 *t, *e;
    s16 a, b;
    if (k == -1) return 0;
    t = x012_table(GS[0x101]);
    if (!t || *(s16 *)(t + 2) <= k) return 0;
    if (ally_n) *ally_n = 0;
    if (other_n) *other_n = 0;
    e = t + k * 18;
#define RC(o) (*(s16 *)(e + (o)))
    if ((s8)e[0xA9A] == 3)
        return (s16)x012_region_tri_units(RC(0xA9C), RC(0xA9E), RC(0xAA0), RC(0xAA2), RC(0xAA4), RC(0xAA6), ally_ids,
                                          ally_n, other_ids, other_n);
    a = x012_region_tri_units(RC(0xA9C), RC(0xA9E), RC(0xAA0), RC(0xAA2), RC(0xAA8), RC(0xAAA), ally_ids, ally_n,
                              other_ids, other_n);
    b = x012_region_tri_units(RC(0xAA4), RC(0xAA6), RC(0xAA0), RC(0xAA2), RC(0xAA8), RC(0xAAA), ally_ids, ally_n,
                              other_ids, other_n);
#undef RC
    return a == 1 || b == 1;
}

/* ---- placement ------------------------------------------------------------------------------------------------- */

/* export 73: no live unit of the current front (game state +0x101) stands on (x, y): the characters in the group on
 * that front (X002 export 20 mode 3), then monsters 0x80-0xBB */
ORIG(0x060753FC) s32 x012_tile_is_free(s16 x, s16 y)
{
    s16 ids[62], i, u;
    s32 n = x002_members_stub(3, ids);
    for (i = 0; i < n; i++) {
        u = ids[i];
        if (x012_field_s16(u, 2) > 0 && x012_field_u8(u, 24) == GS[0x101] && (s32)x012_field_u8(u, -4) == x
            && (s32)x012_field_u8(u, -2) == y)
            return 0;
    }
    for (i = 0, u = 0x80; i <= 59; i++, u++)
        if (x012_field_s16(u, 2) > 0 && x012_field_u8(u, 24) == GS[0x101] && (s32)x012_field_u8(u, -4) == x
            && (s32)x012_field_u8(u, -2) == y)
            return 0;
    return 1;
}

/* a random cell of the size x size square around (*x, *y) (10 tries) that is on the map, free (export 73), reachable
 * in the cost map and allowed by the scene's hook 25, written back; returns 1, or 0 when none */
ORIG(0x06076058) s32 x012_random_place(s16 unit, s16 *x, s16 *y, s16 size, const u16 *cost)
{
    s16 half = (size - 1) / 2, bx = *x - half, by = *y - half, k, nx, ny;
    for (k = 0; k <= 9; k++) {
        nx = bx + s1st_random(size);
        ny = by + s1st_random(size);
        if (!(s16)x012_on_map(nx, ny)) continue;
        if ((s16)x012_tile_is_free(nx, ny) != 1) continue;
        if ((u16)x012_cost_at(nx, ny, cost) == 0xFFFF) continue;
        if (scene_hook25(unit, nx, ny) != 1) continue;
        *x = nx;
        *y = ny;
        return 1;
    }
    return 0;
}

/* does a unit of the list (n) other than unit stand on (x, y) (a 3 x 3 unit, +0x45 bit 2, on any of its cells) */
ORIG(0x06072B48) s32 x012_unit_at(s16 unit, s16 x, s16 y, s16 n, const s16 *ids)
{
    s16 i, ux, uy, dx, dy, nx, ny;
    for (i = 0; i < n; i++) {
        if (ids[i] == unit) continue;
        ux = x012_field_u8(ids[i], -4);
        uy = x012_field_u8(ids[i], -2);
        if (*x012_field(ids[i], -59) & 4) {
            for (dx = -1; dx <= 1; dx++)
                for (dy = -1; dy <= 1; dy++) {
                    nx = ux + dx;
                    ny = uy + dy;
                    if ((s16)x012_on_map(nx, ny) && nx == x && ny == y) return 1;
                }
        } else if (ux == x && uy == y)
            return 1;
    }
    return 0;
}

/* export 58: does a live unit of any side (0-9) on the front other than unit stand on (x, y) (0x06072B48; flag 0x246
 * set while each side is listed) */
ORIG(0x06072C30) s32 x012_cell_taken(s16 unit, s16 x, s16 y, s16 front)
{
    s16 ids[74], sd, n;
    for (sd = 0; sd <= 9; sd++) {
        x002_flag_set_stub(0x246);
        n = x012_side_units(ids, sd, front);
        x002_flag_clear_stub(0x246);
        if ((s16)x012_unit_at(unit, x, y, n, ids) == 1) return 1;
    }
    return 0;
}

/* export 70: a monster's record (units from 0x80) cleared and filled from monster mid's 76-byte row (*0x060A0000):
 * +0 6, +1..+8 0, +0x10.. the row's first 75 bytes, +0x78 mid, +0xAF 0xFF */
ORIG(0x0607534C) void x012_monster_init(s16 unit, s16 mid)
{
    u8 *r, *d, *src;
    s32 i;
    if (unit <= 127) return;
    r = x002_record_stub(unit);
    for (i = 0; i <= 0xAF; i++) r[i] = 0;
    d = x002_record_stub(unit) + 16;
    r = x002_record_stub(unit);
    src = *(u8 **)0x060A0000 + mid * 76;
    r[0] = 6;
    for (i = 1; i <= 8; i++) r[i] = 0;
    r[0xAF] = 0xFF;
#if OPT_WIDE_MONSTER_IDS
    /* OPT_WIDE_MONSTER_IDS (phase 4): the row of type mid in the battle's bank (registry_monsters.h), which took the place of
     * X019's rows when the battle started; its base type id and legacy byte with it. No row (a type the battle's bank
     * does not hold): the stats stay 0, the id as phase 3's writer. No bank loaded at all: the original's row (above) */
    if (MON_BANK_LOADED()) {
        src = (u8 *)mon_bank_row(MON_BANK_BASE(), (u16)mid);
        if (src) {
            for (i = 0; i < 75; i++) d[i] = src[MON_ROW_STATS + i];
            MON_SET_BASE(r, MON_ROW_BASE(src), MON_ROW_LEGACY(src));
#if OPT_EXTENDED_SPECIALS
            /* OPT_EXTENDED_SPECIALS (phase 3): its four specials' high bits (+0x7F, EXTENDED_SPECIALS.md 3.2), the bank row's
             * column in a bank whose rows have it (the row size, +8, past it) */
            if (*(const u16 *)(MON_BANK_BASE() + 8) > MON_ROW_SPEC_HI) r[SPEC_REC_HI] = src[MON_ROW_SPEC_HI];
#endif
        } else
            MON_SET_ID(r, (u16)mid);
    } else {                                        /* no bank for this battle (mon_bank_load): X019's own row, as the original */
        if ((u16)mid < MON_COUNT_REFERENCE)         /* a wide id has no row there: stats 0, as a battle's bank without it */
            for (i = 0; i < 75; i++) d[i] = src[i];
        MON_SET_ID(r, (u16)mid);
    }
#else
    for (i = 0; i < 75; i++) d[i] = src[i];
    MON_SET_ID(r, (u16)mid);
#endif
#ifdef PLATFORM_PC
    if (OPT(WIDE_SPELLS)) pc_spell_unit_from_mon(r, (u16)mid);      /* the type's four spell slots' high bytes (the record was cleared) */
    if (OPT(WIDE_CLASSES)) pc_cls_unit_clear(r);                    /* the class's hi byte too: a monster's stays 0 (a carry-over's copy of character 31 left its own in this record's element) */
#endif
}

/* export 25: the unit moved to table g (1-4). A monster (side not 0) first gets its slot in that table (its own, or the
 * table's -3 slot, 0x06075C1C; none: returns 0), its AI word reset to the slot's mode (+15) and its region mask
 * (export 68); with more than 60 live monsters nothing happens (0). Then the first of the table's spawn points (+8
 * count, cells at +0xEFA, flag bytes in P+8's table for it) that sel accepts (sel above 0: the flag's low nibble equal
 * to sel's or bit 5 set, then bit 6 for side 0, bit 7 for others) and no other unit holds (export 58): the unit's cell
 * (+0x7C, +0x7E; +0x7D 0), +0x98 = the table, +0x99 and +0xA5 = 1. Returns 1; 0 with no point or spawn table */
ORIG(0x06075D0C) s32 x012_unit_move_to_group(s16 unit, u8 g, s16 sel)
{
    u8 *rec = x002_record_stub(unit), *sl, *spawn, *t;
    s16 i, px, py;
    s32 sel4;
    s8 b;
    if (x012_field_u8(unit, 23)) {
        if ((s16)x012_monsters_alive() > 60) return 0;
        sl = (s16)x012_home_table(unit) == g ? x012_slot(unit) : x012_alt_slot(unit, g);
        if (!sl) return 0;
        *(u32 *)(rec + 0x74) = (s8)sl[15] & 15;
        x012_unit_update_region_mask(unit);
    }
    g = x012_table_index(g);
    spawn = (*(u8 ***)(SCENE_P + 8))[g - 1];
    if (!spawn) return 0;
    t = x012_table(g);
    sel4 = sel & 15;
    for (i = 0; i < *(s16 *)(t + 8); i++) {
        if (sel > 0) {
            b = spawn[i];
            if (!(b & 32) && (b & 15) != sel4) continue;
            if (!x012_field_u8(unit, 23)) {
                if (!(spawn[i] & 0x40)) continue;
            } else if (x012_field_u8(unit, 23) && !(spawn[i] & 0x80))   /* the side read twice, as the original */
                continue;
        }
        px = *(s16 *)(t + 0xEFA + i * 4);
        py = *(s16 *)(t + 0xEFC + i * 4);
        if ((s16)x012_cell_taken(unit, px, py, g)) continue;
        rec[0x7C] = px;
        rec[0x7E] = py;
        rec[0x7D] = 0;
        rec[0x98] = g;
        rec[0x99] = 1;
        rec[0xA5] = 1;
        return 1;
    }
    return 0;
}

/* ---- targets ---------------------------------------------------------------------------------------------------- */

/* the spell areas 1-4 (0x0607B9D8, 8-byte entries {pointer to {dx, dy, largest height difference}, count}): one cell,
 * the plus (5), the radius-2 diamond (13); 4 has no cells (everyone, in code) */
#define AREAS     ((const u8 *)0x0607B9D8)

#if ATTACK_AREA_A
#include "area_text.h"      /* the notice's sentence (tools/decomp/gen_area_text.py from the wording) */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* X003 export 23: a message argument (value, kind: 1 a unit, 2 an item, 5 a number) */
#define x003_msg_size       CALLF(0x06036968, void, (s32, s32 *, s32 *))   /* export 30: a message's size (w, h), its arguments kept */
#define x003_say            CALLF(0x060368A8, void, (s32, s32, s32, s32))   /* export 14: a message (id, x, y, flags) */
#define x014_miss_kind      CALLF(0x060883C0, s32, (s32))          /* the battle file's export 80: the kind of a unit's miss message (0 blocks, 1 dodges, 2 as 0) */
/* (ATTACK_AREA mode A, the owner's CP7 of 3 Dec 2026) the battle map's notices for the other units a Cleave or Pierce weapon hit: the script
 * X013's x013_area_hits wrote at the action's +0x20 (p; words, -1 ends: {10, unit} the unit now, {99, damage} a hit, {98} a miss, {36, unit} /
 * {38, item} a message's arguments, {31, message} a message, x013_next_target's {32} {0, 20} {11} {0, 10} left alone; the damage was taken
 * off by x013_area_apply) shown one after another, as the poison lines of x013_poison_tick are (x003_say at (0xA0, 0x98), the wait flag, a
 * button or 60 frames): for a hit the owner's "{unit} took {damage} {Cleave / Pierce} damage from {attacker}!" (the codes of area_text.h
 * at an address, which X003's x003_open takes for a message; a unit's name is the first argument of kind 1 set, the attacker's the
 * second; two lines, the break marked by the generator, when it would be wider than the message window), for a miss the unit's own line
 * 0x8CF / 0x8D0 (CP4 B), then the unit down's and the drops' lines. Reached by export 18 with spell -2 (unit the attacker, out the script).
 * A helper (HELPER, in the dead tail of x012_list_spell_targets' neighbour) */
#ifndef PLATFORM_PC
#define AA_WIN_NEW      CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* X003 export 3: (centre x, y, inner w, h, kind) */
#define AA_WIN_CLOSE    CALLF(0x0603683C, void, (u32))                   /* export 5 */
#define AA_TEXT_AT      CALLF(0x060368D8, s32, (s32, u32, s32, s32))     /* export 18: a message at (x, y) of a window */
#define AA_PARAMS_RESET CALLF(0x06036908, void, (void))                  /* export 22 */
#define AA_STYLE_RESET  CALLF(0x06036920, void, (void))                  /* export 24 */
#define AA_PAD_EDGE     (*(volatile u16 *)0x060214B0)                    /* pressed this frame */

/* (CP8 B, CP10) lines {message, argument count, (value, kind) per argument} (n words) in one window on the battle map, the way Battle Skip's lines
 * are (X003's own window, text and measure: bsk_show), each line where the scene's message window puts one (a line's height from its measure: the
 * notice may be broken in two); adr, when not 0, is the one line's message as the address of its codes. The owner's CP10 "A)": the window closes
 * as Battle Skip's (SK2) after the scene's Message Speed wait (X014 0x06099E74: {45, 30, 20, 10} frames for Slow..Fastest; Instant is Fastest's),
 * a button sooner (10 frames at least, so a button held from the scene does not close it). A helper (HELPER, cut from the tail of x012_area_notes' slot) */
HELPER(0x0607AB20)
__attribute__((noinline, noclone))
ORIG(0x0607AB20) void x012_area_lines(const s16 *l, s32 n, u32 adr)
{
    s32 j, k, w = 0, h = 0, m = 0, y = 0, sw, sh, hs[9];
    const s16 *e = l;
    u32 win;
    for (; m < 9 && e < l + n; m++, e += 2 + 2 * e[1]) {
        for (k = 0; k < e[1]; k++) x003_msg_arg_set(e[2 + 2 * k], e[3 + 2 * k]);
        x003_msg_size(adr ? adr : e[0], &sw, &sh);
        AA_PARAMS_RESET();
        hs[m] = sh;
        h += sh;
        if (sw > w) w = sw;
    }
    win = AA_WIN_NEW(160, 204 - (h - 16) / 2, w + 8, h, 0);
    AA_STYLE_RESET();
    for (j = 0, e = l; j < m; j++, e += 2 + 2 * e[1]) {
        for (k = 0; k < e[1]; k++) x003_msg_arg_set(e[2 + 2 * k], e[3 + 2 * k]);
        AA_TEXT_AT(adr ? adr : e[0], win, 0, y);
        y += hs[j];
        AA_PARAMS_RESET();
    }
    for (k = 0; k < 10; k++) s1st_frame_wait(1);
    k = GS[0xFC];
    h = k < 1 ? 45 : k < 2 ? 30 : k < 3 ? 20 : 10;
    for (k = 0; !(AA_PAD_EDGE & 0x0F00) && k < h; k++) s1st_frame_wait(1);
    AA_WIN_CLOSE(win);
    s1st_frame_wait(2);
}
#endif

/* (CP8 B, CP9, CP10) after the last notice the gold of the monsters the other units' hits defeated, the script's head {97, gold}: the scene's own
 * line 0x91D with the number in one window (x012_area_lines), the gold added to the force's (GS +12, at most 999,999). The other units' hits earn
 * no EXP (CP9): no EXP line and no level-up window here. A helper (HELPER) */
HELPER(0x0607AB40)
__attribute__((noinline, noclone))
ORIG(0x0607AB40) void x012_area_gold(s32 g)
{
    s16 l[4];
    s32 v = *(s32 *)(GS + 12) + g;
#ifdef PLATFORM_PC
    x003_msg_arg_set(g, 5);
    x003_say(0x91D, 0xA0, 0x98, 1);
    (void)l;
#else
    l[0] = 0x91D; l[1] = 1; l[2] = g; l[3] = 5;
    x012_area_lines(l, 4, 0);
#endif
    *(s32 *)(GS + 12) = v > 999999 ? 999999 : v;
}

HELPER(0x0607AB00)
__attribute__((noinline, noclone))
ORIG(0x0607AB00) s32 x012_area_notes(s32 sub, const s16 *p)
{
    u32 t[ART_MAX_WORDS];
    u16 w[ART_MAX_WORDS * 4];
    s16 g = 0, l[12];
    s32 c, v, j, un = -1, kind = x012_weapon_area((s16)sub), ww, hh, na = 0;
    while ((c = *p++) != -1) {
        if (c == 97) {
            g = p[0];
            p++;
        } else if (c == 10) {
            un = *p++;
        } else if (c == 99) {
            v = *p++;
#ifdef PLATFORM_PC
            x003_msg_arg_set(un, 1);                    /* (SF3PC: X003 takes no address as a message: the game's own line until SF3PC chooses its words) */
            x003_msg_arg_set(v, 5);
            x003_say(0x8BE, 0xA0, 0x98, 1);
            (void)ww; (void)hh; (void)t; (void)w; (void)j; (void)kind; (void)l; (void)na;
#else
            if (kind == 1) { ART_SET_CLEAVE((u8 *)t); } else { ART_SET_PIERCE((u8 *)t); }
            for (j = 0; (w[j] = ((u8 *)t)[j]) != 0; j++) ;
            x003_msg_arg_set(un, 1);
            x003_msg_arg_set(v, 5);
            x003_msg_arg_set(sub, 1);
            x003_msg_size((s32)w, &ww, &hh);
            AA_PARAMS_RESET();
            if (ww > 300) w[kind == 1 ? ART_BREAK_CLEAVE : ART_BREAK_PIERCE] = 3;
            l[0] = 0; l[1] = 3; l[2] = un; l[3] = 1; l[4] = v; l[5] = 5; l[6] = sub; l[7] = 1;
            x012_area_lines(l, 8, (u32)w);
#endif
        } else if (c == 98) {                   /* a miss: the unit's own line, blocks or dodges (X014's kind of miss line, 2 as 0) */
            v = x014_miss_kind(un);
#ifdef PLATFORM_PC
            x003_msg_arg_set(un, 1);
            x003_say(0x8CF + (v == 2 ? 0 : v), 0xA0, 0x98, 1);
#else
            l[0] = 0x8CF + (v == 2 ? 0 : v); l[1] = 1; l[2] = un; l[3] = 1;
            x012_area_lines(l, 4, 0);
#endif
        } else if (c == 36 || c == 38) {
            v = *p++;
#ifdef PLATFORM_PC
            x003_msg_arg_set(v, c == 36 ? 1 : 2);
#else
            l[2 + na] = v;                      /* the line's arguments wait for its message (x012_area_lines sets them) */
            l[3 + na] = c == 36 ? 1 : 2;
            na += 2;
#endif
        } else if (c == 31) {
            v = *p++;
#ifdef PLATFORM_PC
            x003_say(v, 0xA0, 0x98, 1);
#else
            l[0] = v; l[1] = na / 2;
            x012_area_lines(l, 2 + na, 0);
            na = 0;
#endif
        } else if (c == 0) {
            p++;                                /* x013_next_target's waits for the scene ({32} {11} have no word) */
        }
    }
    if (sub > 59) g = 0;                                        /* (a monster attacker's kills pay no gold: x013_results writes no EXP and gold command for it) */
    if (g > 0) x012_area_gold(g);                               /* CP9 / CP10: the gold line of the map */
    return 0;
}
#endif

/* export 18: the units a spell's area (the level's area byte, row +5 + 4 (level - 1)) catches around the unit it is
 * aimed at. Area 4: every unit of that unit's own and allied sides (export 69 mode 1; spell type 3, row +0, also mode
 * 2). Areas 1-3: the area's cells on the map within each square's height difference of the unit's cell, through the
 * occupancy of its own and allied sides (type 3: every side but 3), duplicates removed. Into out (when given): the
 * unit first, then the others, -1 ended. Returns the count (the unit counted); 0 for an area above 4 (out[0] = -1) or
 * nothing caught. The scene's hook 30 can answer instead (anything but -1) */
ORIG(0x06072438) s32 x012_list_spell_targets(s16 unit, s16 sp, s16 level, s16 *out, const u16 *attr)
{
    s16 buf[82], n = 0, k, i, x, y, h, nx, ny, d, v;
#if ATTACK_AREA_A
    if (sp == -2) return x012_area_notes(unit, out);   /* (CP7) the battle map's notices for the weapon's other units: out is the side script */
#endif
#if ATTACK_AREA_ON
    u8 *e;
    u32 area, type;
    s8 wc[12];
    s32 cnt;
#else
    u8 *e = x002_spell_row_stub(sp);
    u32 area = e[5 + (level - 1) * 4], type = e[0];
#endif
    const s8 *p, *q;
#if ATTACK_AREA_ON
    /* ATTACK_AREA: sp -1 is a weapon attack (level: the attacker's id, unit: the aimed unit). Its area is built as the cells of an
     * area spell, around the aimed unit, and goes through the same loop below (x012_weapon_cells: the aimed unit's own cell, then
     * Cleave's two cells beside it across the line from the attacker, or Pierce's one / two behind it; the aimed unit alone when it
     * is not on a line the weapon may aim along or the weapon has no area). Only the attacker's enemies are listed (the
     * collector's type-1 occupancy) */
    if (sp < 0) {
        area = 2;
        type = 1;
        cnt = x012_weapon_cells(level, unit, wc);
        v = -1;
    } else {
        e = x002_spell_row_stub(sp);
        area = e[5 + (level - 1) * 4];
        type = e[0];
        v = scene_hook30(unit, area, out, type, attr);
    }
#else
    v = scene_hook30(unit, area, out, type, attr);
#endif
    if (v != -1) return v;
    if (area > 4) {
        *out = -1;
        return 0;
    }
    x012_occ_clear();
#if ATTACK_AREA_ON
    if (sp < 0) {
        if (x012_field_s8(level, 31) || x012_field_s8(level, 40)) {
            x012_occ_build(level, 2);
            x012_occ_build(level, 1);
        } else
            x012_occ_build(level, x012_field_s8(level, 36) ? 1 : 2);
    } else
#endif
    if (type <= 2) x012_occ_build(unit, 1);
    else if (type == 3) x012_occ_build(unit, 3);
    if (area == 4 && type >= 1 && type <= 3) {
        n = x012_list_candidates(unit, buf, 1);
        if (type == 3) n += x012_list_candidates(unit, buf + n, 2);
        if (!out) return n;
    } else {
        x = x012_field_u8(unit, -4);
        y = x012_field_u8(unit, -2);
        h = x012_map_height(attr, x, y);
#if ATTACK_AREA_ON
        if (sp < 0) p = wc;
        else {
            p = *(const s8 **)(AREAS + (area - 1) * 8);
            cnt = (s8)AREAS[(area - 1) * 8 + 4];
        }
        for (k = 0; k < cnt; k++) {
#else
        p = *(const s8 **)(AREAS + (area - 1) * 8);
        for (k = 0; k < (s8)AREAS[(area - 1) * 8 + 4]; k++) {
#endif
            q = p + k * 3;
            nx = q[0] + x;
            ny = q[1] + y;
            if (!(s16)x012_on_map(nx, ny)) continue;
            d = (s16)x012_map_height(attr, nx, ny) - h;
            if (d < 0) d = -d;
            if (d > q[2]) continue;
            v = x012_occ_get(nx, ny);
            if (v != 0xFF) buf[n++] = v;
        }
        if (!n) {
            if (out) *out = -1;
            return 0;
        }
        n = x012_dedupe(n, buf);
        if (!out) return n;
    }
    *out = unit;
    k = 1;
    for (i = 0; i < n; i++)
        if (buf[i] != unit) out[k++] = buf[i];
    out[k] = -1;
    return n;
}

/* export 20: the AI's attack position for a target at (x, y): of the cells of the far diamond (radius 0-3) around it
 * but not inside the near - 1 one, on the map, not of terrain 10 and within each square's height difference of
 * (x, y)'s, the one with the lowest cost in the cost map that no other unit holds (export 58), into *xo, *yo (-1 -1
 * none). Returns its cost (-1 none) */
ORIG(0x0607277C) s32 x012_best_attack_cell(s16 unit, s16 x, s16 y, s16 far, s16 near, s16 *xo, s16 *yo,
                                           const u16 *cost, const u16 *attr)
{
    u32 best = 0xFFFF, c;
    s32 bx = -1, by = -1;
    s16 k, j, nx, ny, d, h, in;
    const s8 *fp, *np, *p, *q;
#if ATTACK_AREA_ON
    s32 wa = 0;
    if (far & 0x100) {                           /* the weapon callers' mark: far | 0x100; a Cleave / Pierce weapon attacks from a line only */
        far &= 0xFF;
        wa = x012_weapon_area(unit);
    }
#endif
    near--;
    if (near < 0) near = 0;
    h = x012_map_height(attr, x, y);
    fp = DIAMOND(far);
    np = DIAMOND(near);
    for (k = 0; k < DIAMOND_N(far); k++) {
        p = fp + k * 3;
        nx = p[0] + x;
        ny = p[1] + y;
        if (!(s16)x012_on_map(nx, ny)) continue;
        d = (s16)x012_map_height(attr, nx, ny) - h;
        if (d < 0) d = -d;
        if ((s16)x012_map_terrain(attr, nx, ny) == 10) continue;
        if (d > p[2]) continue;
#if ATTACK_AREA_ON
        if (wa && !x012_area_aims(wa, p[0], p[1])) continue;
#endif
        in = 0;
        if (near > 0)
            for (j = 0; j < DIAMOND_N(near); j++) {
                q = np + j * 3;
                if (p[0] == q[0] && p[1] == q[1] && d <= q[2]) {
                    in = 1;
                    break;
                }
            }
        if (in) continue;
        c = (u16)x012_cost_at(nx, ny, cost);
        if (c == 0xFFFF || best <= c) continue;
        if ((s16)x012_cell_taken(unit, nx, ny, GS[0x101])) continue;
        bx = nx;
        by = ny;
        best = c;
    }
    *xo = bx;
    *yo = by;
    return (s16)best;
}

/* export 64: export 20 over a plain ring instead: the cells with |dx| + |dy| from near to far around (x, y), not of
 * terrain 10, on the map; no height test */
ORIG(0x06072CCC) s32 x012_best_ring_cell(s16 unit, s16 x, s16 y, s16 far, s16 near, s16 *xo, s16 *yo,
                                         const u16 *cost, const u16 *attr)
{
    u32 best = 0xFFFF, c;
    s32 bx = -1, by = -1;
    s16 dx, dy, w, nx, ny;
    for (dy = -far; dy <= far; dy++) {
        w = far - (dy >= 0 ? dy : -dy);
        ny = y + dy;
        for (dx = -w; dx <= w; dx++) {
            if ((dx >= 0 ? dx : -dx) + (dy >= 0 ? dy : -dy) < near) continue;
            nx = x + dx;
            if ((s16)x012_map_terrain(attr, nx, ny) == 10) continue;
            if (!(s16)x012_on_map(nx, ny)) continue;
            c = (u16)x012_cost_at(nx, ny, cost);
            if (c == 0xFFFF || best <= c) continue;
            if ((s16)x012_cell_taken(unit, nx, ny, GS[0x101])) continue;
            bx = nx;
            by = ny;
            best = c;
        }
    }
    *xo = bx;
    *yo = by;
    return (s16)best;
}

/* export 21: the radius (the unit's weapon reach near..far, export 59) at which unit a's weapon reaches unit b: b's
 * offset from a in that radius's diamond within the square's height difference (|height a - height b| on the map
 * 0x060B6000) and, for a near reach above 1, not inside the near - 1 diamond; -1 none. A large target (+0x45 bit 2)
 * gives far untested */
ORIG(0x06072984) s32 x012_weapon_reach_ring(s16 a, s16 b)
{
    s16 r[2], ax, ay, bx, by, dh, dx, dy, rad, k, j, in;
    const s8 *p, *q, *np;
    const u16 *attr = (const u16 *)0x060B6000;
    x012_weapon_range(a, &r[0], &r[1]);
    ax = x012_field_u8(a, -4);
    ay = x012_field_u8(a, -2);
    bx = x012_field_u8(b, -4);
    by = x012_field_u8(b, -2);
    dh = (s16)x012_map_height(attr, ax, ay) - (s16)x012_map_height(attr, bx, by);
    if (dh < 0) dh = -dh;
    if (x002_record_stub(b)[0x45] & 4) return r[0];
    dx = ax - bx;
    dy = ay - by;
    for (rad = r[1]; rad <= r[0]; rad++) {
        p = DIAMOND(rad);
        for (k = 0; k < DIAMOND_N(rad); k++) {
            q = p + k * 3;
            if (q[0] != dx || q[1] != dy || dh > q[2]) continue;
            in = 0;
            if (r[1] > 1) {
                np = DIAMOND(r[1] - 1);
                for (j = 0; j < DIAMOND_N(r[1] - 1); j++)
                    if (np[j * 3] == dx && np[j * 3 + 1] == dy && dh <= np[j * 3 + 2]) in = 1;
            }
            if (!in) return rad;
        }
    }
    return -1;
}

/* ---- the AI's attack scores ------------------------------------------------------------------------------------ */

/* the score functions by difficulty (flags 0x11D +1, 0x11C +2) and class (monster +0x44; side 0 class 2): difficulty
 * 0 distance, focus, HP share, max HP; 1 focus, focus, HP share, max HP; 2 and 3 HP share */
#define AI_SCORES ((s32 (**)(s32, s32, s32, s32))0x0607BA04)

/* by HP share: 1 (16 for a kill), +1 when the damage leaves at most two thirds of the victim's HP, +1 when the hp
 * left is at most a fifth of its max HP, +2 when the attacker's AI byte 3 names the victim, plus the scene's hook 40 */
ORIG(0x060772D4) s32 x012_score_hp_share(s16 victim, s16 hp, s16 attacker)
{
    s16 sc = hp ? 1 : 16;
    if ((s16)((s16)x012_field_s16(victim, 2) / 3) >= hp) sc++;
    if ((s16)((s16)x012_field_s16(victim, -112) / 5) >= hp) sc++;
    if ((s16)x012_ai_byte3(attacker) == victim) sc += 2;
    return (s16)((u8)scene_hook40(attacker, victim) + sc);
}

/* the score of a weapon attack by unit on target: the score function for the difficulty and the unit's class with the
 * target's HP after the attack's base damage (X013 export 1) */
ORIG(0x06077048) s32 x012_ai_attack_score(s16 unit, s16 target, s16 arg)
{
    s16 dmg = x013_base_damage(unit, target), cls, diff = 0, hp;
    cls = x012_field_u8(unit, 23) ? (s16)x012_field_u8(unit, -60) : 2;
    if (x002_flag_stub(0x11D)) diff = 1;
    if (x002_flag_stub(0x11C)) diff += 2;
    hp = x012_hp_after(target, dmg);
    return (s16)AI_SCORES[diff * 4 + cls](target, hp, unit, arg);
}

/* the score of a spell by caster on n targets: the sum of the class's difficulty-0 score function for each target
 * with its HP after the level's power (row +7 + 4 (level - 1)), the power split among the targets for spells 33,
 * 38-41, 43, 45, 52-55 and 62-65 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x060770EC) s32 x012_ai_spell_score(s16 caster, s16 sp, s16 level, s16 arg, const s16 *ids, s16 n)
{
    s32 (*fn)(s32, s32, s32, s32);
    s16 total = 0, i, pw, hp;
    u8 *e;
    s32 bs_ __attribute__((unused)) = OPT(EXTENDED_SPELLS) ? SPX_BEH(sp) : 0;       /* the id whose rules the spell follows (phase 4) */
#define BSP (OPT(EXTENDED_SPELLS) ? bs_ : sp)
    fn = AI_SCORES[x012_field_u8(caster, 23) ? (s16)x012_field_u8(caster, -60) : 2];
    for (i = 0; i < n; i++) {
        e = x002_spell_row_stub(sp);
        pw = e[7 + (level - 1) * 4];
        if ((u16)(BSP - 38) <= 3 || BSP == 45 || BSP == 33 || BSP == 43 || (u16)(BSP - 52) <= 3 || (u16)(BSP - 62) <= 3 || (OPT(EXTENDED_SPELLS) && SPX_SPLIT(sp)))
            pw = s1st_div(pw, n);
        hp = x012_hp_after(ids[i], pw);
        total += fn(ids[i], hp, caster, arg);
    }
    return total;
}
#undef BSP

/* an action's score for the AI: sp -1 a weapon attack on target (0x06077048); else the spell's area around target
 * (export 18) scored by 0x060770EC; 0 when it catches nobody */
ORIG(0x060773D4) s32 x012_ai_action_score(s16 unit, s16 sp, s16 level, s16 target, s16 arg, const u16 *attr)
{
    s16 ids[74], n;
    if (sp == -1) return (s16)x012_ai_attack_score(unit, target, arg);
    n = x012_list_spell_targets(target, sp, level, ids, attr);
    if (n <= 0) return 0;
    return (s16)x012_ai_spell_score(unit, sp, level, arg, ids, n);
}

/* ---- AI: levels, the mode's target, home --------------------------------------------------------------------- */

/* two units' levels (+0x13; a force member +10 at class tier 1, +30 at tier 2, X002 export 37) compared: 1 when a's
 * is more than margin above b's, -1 more than margin below, else 0 */
ORIG(0x06077CF4) s32 x012_compare_levels(s16 a, s16 b, s16 margin)
{
    s16 la = x012_field_u8(a, -109), lb = x012_field_u8(b, -109), d;
    if (!x012_field_u8(a, 23)) {
        if (x002_class_tier_stub(a) == 1) la += 10;
        else if (x002_class_tier_stub(a) == 2) la += 30;
    }
    if (!x012_field_u8(b, 23)) {
        if (x002_class_tier_stub(b) == 1) lb += 10;
        else if (x002_class_tier_stub(b) == 2) lb += 30;
    }
    d = la - lb;
    if ((d >= 0 ? d : -d) <= margin) return 0;
    return d >= 0 ? 1 : -1;
}

/* is (x, y) within the diamond of radius 2 (mode 1) or 4 (mode 2) around the target of the unit's AI mode (1 when
 * there is none); 0 for other modes */
ORIG(0x06079E04) s32 x012_near_mode_target(s16 unit, s16 x, s16 y, s16 mode)
{
    s16 t[2], r, dy, dx, w, nx, ny;
    if (mode == 1) r = 2;
    else if (mode == 2) r = 4;
    else return 0;
    if ((s16)x012_ai_mode_target(unit, &t[0], &t[1]) == -1) return 1;
    for (dy = -r; dy <= r; dy++) {
        w = r - (dy >= 0 ? dy : -dy);
        for (dx = -w; dx <= w; dx++) {
            nx = t[0] + dx;
            ny = t[1] + dy;
            if ((s16)x012_on_map(nx, ny) && nx == x && ny == y) return 1;
        }
    }
    return 0;
}

/* can the unit reach (x, y) in one move from its AI mode's target (1 when there is none): the cost map from the
 * target's cell with the unit's movement (0x060737E0), then the unit's own range rebuilt (path costs after those,
 * else export 52) */
ORIG(0x06079EB8) s32 x012_reach_from_mode_target(s16 unit, s16 x, s16 y, s32 unused, u16 *cost, u16 *attr)
{
    s16 t[2], mp = x012_field_u8(unit, 8);
    s32 r;
    if ((s16)x012_ai_mode_target(unit, &t[0], &t[1]) == -1) return 1;
    x012_move_range_at(unit, t[0], t[1], mp, cost, attr);
    r = (u16)x012_cost_at(x, y, cost) != 0xFFFF;
    if (*(s16 *)0x0607BAE0 == 1) x012_unit_path_costs(unit, cost, attr);
    else x012_unit_move_range(unit, cost, attr);
    return r;
}

/* export 53: a unit on its home table's front heads for its slot's cell (+2, +4): export 45 toward it, unless it is
 * within 4 cells of it already (0x0607AD54: 0); 0 off its home front */
ORIG(0x0607AC90) s32 x012_ai_return_home_ex(s16 unit, u16 *cost, u16 *attr, void *act, void *ctx, s16 mode)
{
    u8 *sl;
    s16 hx, hy, ux, uy;
    if ((s16)x012_home_table(unit) != (s32)x012_field_u8(unit, 24)) return 0;
    sl = x012_slot(unit);
    hx = *(s16 *)(sl + 2);
    hy = *(s16 *)(sl + 4);
    ux = x012_field_u8(unit, -4);
    uy = x012_field_u8(unit, -2);
    if ((s16)x012_near_point(unit, ux, uy, hx, hy, cost) == 1) return 0;
    return (s16)x012_ai_move_and_act(unit, cost, attr, act, ctx, hx, hy, ux, uy, mode, 0);
}

/* is (x, y) within the radius-4 diamond around (px, py) (unit and cost unused). The dead debug code after it (a "CNO
 * ERR" print at 0x0607ADFC) is never called */
ORIG(0x0607AD54) s32 x012_near_point(s16 unit, s16 x, s16 y, s16 px, s16 py, const u16 *cost)
{
    s16 dy, dx, w, nx, ny;
    for (dy = -4; dy <= 4; dy++) {
        w = 4 - (dy >= 0 ? dy : -dy);
        ny = py + dy;
        for (dx = -w; dx <= w; dx++) {
            nx = px + dx;
            if ((s16)x012_on_map(nx, ny) && nx == x && ny == y) return 1;
        }
    }
    return 0;
}

/* an AI strategy: a unit not confused or berserk, with an AI mode (not 15) whose target is a unit or point, follows
 * it (export 39, mode 0); a target from the table's points by AI field 16 (target bytes 192-224) only for sides 3
 * and 7 or a unit with +0x45 bit 0. 0 otherwise */
ORIG(0x06078104) s32 x012_ai_follow_mode_target(s16 unit, u16 *cost, u16 *attr, void *act, void *ctx)
{
    s16 m;
    u32 side;
    if (x012_field_s8(unit, 31) || x012_field_s8(unit, 40)) return 0;
    m = x012_ai_mode(unit);
    if (m == 15) return 0;
    if ((s16)x012_target_kind((s16)x012_slot_b35(unit, m)) == 2) {
        side = x012_field_u8(unit, 23);
        if (side != 3 && x012_field_u8(unit, 23) != 7 && !(*x012_field(unit, -59) & 1)) return 0;
    }
    return (s16)x012_ai_approach(unit, cost, attr, act, ctx, 0);
}

/* is (x, y) acceptable for the unit by kind: 1 near its AI mode's target (radius 2: unhurt, slot flag 0x80 or +0x45
 * bit 0; else radius 4), 2 within radius 4, 3 and 4 within one move of it (0x06079EB8); other kinds 1 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x06079D34) s32 x012_cell_ok_for_kind(s16 unit, s16 x, s16 y, s16 kind, u16 *cost, u16 *attr)
{
    s16 hp, max;
    u8 *p;
    if ((u32)(kind - 1) > 3) return 1;
    if (kind == 1) {
        hp = x012_field_s16(unit, 2);
        max = x012_field_s16(unit, -112);
        p = x012_field(unit, -59);
        if (max == hp || (x012_slot_flags(unit) & 0x80) || (*p & 1))
            return (s16)x012_near_mode_target(unit, x, y, 1);
        return (s16)x012_near_mode_target(unit, x, y, 2);
    }
    if (kind == 2) return (s16)x012_near_mode_target(unit, x, y, 2);
    return (s16)x012_reach_from_mode_target(unit, x, y, kind, cost, attr);
}

/* the unit's order moved on: when its AI mode's target is a route of the table's points (target bytes 192-224: count
 * +0xC3E, a stop flag +0xC3A, points +0xC40 + 22 (v - 192)) to the next point, or back to the first at the end
 * unless the stop flag is set; else (or then) when the mode's byte 36 has bits 2-3 and a mode in its high nibble (not
 * 15) that mode, the route from its first point. Returns 1, or 0 when nothing changed */
ORIG(0x0607AB88) s32 x012_ai_advance_order(s16 unit)
{
    s16 m = x012_ai_mode(unit), nb, v, k;
    u8 *e;
    nb = x012_slot_b36(unit, m);
    v = x012_slot_b35(unit, m);
    if ((s16)x012_target_kind(v) == 2) {
        k = x012_ai_bits16(unit) + 1;
        e = x012_table(GS[0x101]) + (s16)(v - 192) * 22;
        if (*(s16 *)(e + 0xC3E) > k) {
            x012_ai_set_bits16(unit, k);
            return 1;
        }
        if (!*(s16 *)(e + 0xC3A)) {
            x012_ai_set_bits16(unit, 0);
            return 1;
        }
    }
    if (!(nb & 12) || (nb & 0xF0) == 0xF0) return 0;
    x012_ai_set_mode(unit, (nb >> 4) & 15);
    x012_ai_set_bits16(unit, 0);
    return 1;
}

/* ---- deployment (export 8) ---------------------------------------------------------------------------------------- */

/* table g's force members: the characters whose force (X002 export 21: group bits 0-2, reserve bit 3) is g and not in
 * reserve fill its code -1 slots in order (members with no HP are skipped: +0x98 = g, +0x99 = 0): +0x7C / +0x7E the
 * slot's cell (+2, +4), +0x7D 0, AI word 15, +0x52 0, +0x98 = g, +0x99 = 1, +0x97 and +0xA5 0, +0x80 = (slot byte
 * +16 >> 5) << 13 (the facing); the members left over go to the reserve (X002 export 25; +0x97..+0x99 0) */
ORIG(0x06074CD0) void x012_deploy_members(s16 g)
{
    s16 ids[62], mem[62], n, m = 0, i, e, k = 0;
    u8 *t = x012_table(g), *sl, *rec;
    u32 v;
#if OPT_BATTLE_PREP
    s32 take;
#endif
    if (!t) return;
    n = x002_members_stub(5, ids);
    for (i = 0; i < n; i++) {
        v = x002_nibble_stub(ids[i] * 4);
        /* OPT_SCENARIO_BANKS: with front mode 2, S1 deploys table 4 (the second front) from the controlled force's
         * benched members (S1 X012 0x0607494C; its battle 28, the dam team; SF3X's rules.c did the same) */
        if (BANK_BATTLE_S1 && g == 4 && GS[0x103] == 2 && (v & 8) && (v & 7) == GS[0x102]) v = 4;
        /* OPT_SCENARIO_BANKS: S2's battle 68 (X1BTL228, front mode 2) deploys table 4 from the benched members of the
         * first table's force (the first table the battle has, 0x06075F0C) and from no one else (S2 X012
         * 0x06074C1C-0x06074C4E; S2_BATTLE_RULES.md case B) */
        if (BANK_BATTLE_S2 && g == 4 && GS[0x103] == 2 && *(s16 *)(GS + 24) == 68)
            v = (v & 8) && (s32)(v & 7) == (s16)x012_active_table() ? 4 : 8;
        if (!(v & 8) && (s32)(v & 7) == g) mem[m++] = ids[i];
    }
    if (!m) return;
#if OPT_BATTLE_PREP
    take = m;
#endif
    /* OPT_BATTLE_PREP (BP22, the user, round 42: the order members are picked in decides their starting cells): the battle
     * preparation screen's pick list for this table (battle_prep.h BPREP_PICKS: X002 clears it at every battle's load, the
     * screen writes it only when the player changed the force the game would deploy) puts those members first, in the
     * order picked; the rest keep the id order. (#if, not if (OPT()): the dead block alone changed GCC's branch choices in this
     * function's switches-off code; SF3PC splits the function per switch) */
#if OPT_BATTLE_PREP
    if (BPREP_FILE) {
        u8 *pk = (u8 *)BPREP_PICKS, *q = pk + 2;
        s32 at = 0, j, w, p;
        /* (BP8 / BP9: the records {table, n, ids} of the screens that wrote one: this table's) */
        if (*(u16 *)pk == BPREP_PICKS_MAGIC) {
            while (q < pk + 2 + BPREP_PICKS_AREA - 1 && *q && *q != g) q += 2 + q[1];
            if (q < pk + 2 + BPREP_PICKS_AREA - 1 && *q == g)
                for (p = 0; p < q[1]; p++)
                    for (j = at; j < m; j++)
                        if (mem[j] == q[2 + p]) {
                            for (w = mem[j]; j > at; j--) mem[j] = mem[j - 1];
                            mem[at++] = w;
                            break;
                        }
            /* (12 Dec 2026, the review) the second front comes from the bench (above), so the members left out on its screen are still
             * among these: only the picked ones take its places, the rest go back to the bench below */
            if (at && g == 4 && GS[0x103] == 2 && (BANK_BATTLE_S1 || (BANK_BATTLE_S2 && *(s16 *)(GS + 24) == 68))) take = at;
        }
    }
#endif
    for (e = 0; e < *(s16 *)t; e++) {
        sl = t + e * 52 + 10;
        if (*(s16 *)sl != -1) continue;
        while (k < m && x012_field_s16(mem[k], 2) <= 0) {
            rec = x002_record_stub(mem[k]);
            rec[0x99] = 0;
            rec[0x98] = g;
            k++;
        }
        if (*(s16 *)(sl + 2) == -1) continue;
#if OPT_BATTLE_PREP
        if (k >= take) break;
#endif
        if (k >= m) break;
        rec = x002_record_stub(mem[k]);
        rec[0x7C] = *(s16 *)(sl + 2);
        rec[0x7E] = *(s16 *)(sl + 4);
        rec[0x7D] = 0;
        *(u32 *)(rec + 0x74) = 15;
        rec[0x52] = 0;
        rec[0x98] = g;
        rec[0x99] = 1;
        rec[0x97] = 0;
        rec[0xA5] = 0;
        *(u16 *)(rec + 0x80) = (sl[16] >> 5) << 13;
        k++;
    }
    for (; k < m; k++) {
        x002_reserve_enter_stub(mem[k]);
        rec = x002_record_stub(mem[k]);
        rec[0x99] = 0;
        rec[0x98] = 0;
        rec[0x97] = 0;
    }
}

#if OPT_WIDE_MONSTER_IDS
/* OPT_WIDE_MONSTER_IDS (phases 4-6): the battle's bank loaded (registry_monsters.h mon_bank_load: the stats rows in X019's rows'
 * place, the look and name blocks) by four HELPER functions (not original functions), each in the dead tail of another
 * function's slot: inline, the loader is 532 bytes more than x012_battle_deploy's 216-byte slot, and the packed build has no
 * free part that size. x012_bank_load (the reads, and the wait for the file between them: mon_file_idle) 0x06079C34, in
 * x012_ai_pick_target's tail (X012's last part, which X023, X026, X027, X033 and X044 overwrite in the field; the battle
 * loads X012 whole, as the AI's code there needs); x012_name_load (the name block) 0x06078E70, in x012_ai_strategy_weapon2's
 * (the same part); x012_look_load (the look block) 0x060716B4, in x012_path_search's; x012_look_put (one row into it)
 * 0x06076484, in x012_region_tri_units'. The steps are the header's own (MON_LOOK_LOAD_FN, MON_LOOK_PUT_FN and
 * MON_NAME_LOAD_FN name these, above) */
HELPER(0x06076484)
__attribute__((noinline, noclone))
ORIG(0x06076484) u32 x012_look_put(MonLook *rows, u32 n, const u8 *rp)
{
    return mon_look_put(rows, n, rp);
}

HELPER(0x060716B4)
__attribute__((noinline, noclone))
ORIG(0x060716B4) void x012_look_load(const u8 *bank)
{
    mon_look_load(bank);
}

HELPER(0x06078E70)
__attribute__((noinline, noclone))
ORIG(0x06078E70) void x012_name_load(const u8 *bank)
{
    mon_name_load(bank);
}

HELPER(0x06079C34)
__attribute__((noinline, noclone))
ORIG(0x06079C34) void x012_bank_load(s32 battle)
{
    mon_bank_load(battle);
}
#endif

/* export 8: the battle's deployment, unless the scene's hook 26 returns 0: the next monster id (0x0607FF30) = 0x80,
 * characters 0-59 off the field (+0x98, +0x99 0, +0xAF 0xFF), then each table 1-4 that exists: its force members
 * (0x06074CD0), its monsters (0x06074EC0), the monster data module's two passes (0x060A000C, 0x060A0018); then hook
 * 27, whose result is returned. OPT_SCENARIO_BANKS: no X019 pass in an S1 or S2 battle (BANK_BATTLE_S1S2): their X019
 * is the monster rows alone and their X012 calls none, so their monsters 0xB7 and 0xBC are their own (S2's Dessheren
 * is 0xB7: S3's "Ally Dragon" pass took him off the field and won battle 62 at its first action; S2's "Monster" spots
 * 0xBC are its X012's own rule, in x012_deploy_monsters) */
ORIG(0x06074BF8) s32 x012_battle_deploy(void)
{
    s32 r, bit;
    u8 mask, *rec;
    s16 u, g;
#if OPT_WIDE_MONSTER_IDS
    x012_bank_load(*(s16 *)(*(u8 **)0x0602A054 + 24));  /* the battle's stats bank in X019's rows' place (phase 4; a HELPER, above) */
#endif
    r = scene_hook26();
    if (!r) return r;
    mask = x012_tables_mask();
    *(s16 *)0x0607FF30 = 0x80;
    for (u = 0; u <= 59; u++) {
        rec = x002_record_stub(u);
        rec[0x98] = 0;
        rec[0x99] = 0;
        rec[0xAF] = 0xFF;
    }
    /* OPT_RESERVES_ALWAYS (the user, round 41, R3: "If the force is over the limit, characters are kept in party based on
     * highest level"): a force over its table's usable force slots (code -1, x not -1: those x012_deploy_members fills)
     * is brought down to them first by X002's level rule (the lowest effective levels to the reserve, never the leader or
     * Gracia) instead of the deployment's id order. Every force a table of the battle deploys, each to its own table
     * (round 42, RA3 a: S3's three-force battle 0x6C, X1BTL328, and the PD's P05): X002's fit works on game state +0x102's
     * force and keeps +0x100, so both are set to the force and its own hero (0, 0x14 or 7 in that force; +0x100 when it
     * is in it) for its fit and put back after. Never filled up here: the HQ fills, as it does now (R4; RA1 a), and
     * scenes trim on purpose before some battles (S1's X1BTL125, battle 25: X002 export 26 with 11), which a fill would
     * undo; the PD's Battle Mode may also go with fewer */
    if (OPT(RESERVES_ALWAYS)) {
        s32 grp = GS[0x102], lead = GS[0x100], e, n, ld;
        u8 *t, *sl;
        for (g = 1; g <= 3; g++) {
            t = x012_table(g);
            if (!t) continue;
            for (n = 0, e = 0; e < *(s16 *)t; e++) {
                sl = t + e * 52 + 10;
                if (*(s16 *)sl == -1 && *(s16 *)(sl + 2) != -1) n++;
            }
            if (n <= 0 || x002_members_stub(8 | g, 0) <= n) continue;
            ld = lead;
            if ((s32)(x002_nibble_stub(ld * 4) & 7) != g) {
                if ((x002_nibble_stub(0) & 7) == (u32)g) ld = 0;
                else if ((x002_nibble_stub(0x14 * 4) & 7) == (u32)g) ld = 0x14;
                else if ((x002_nibble_stub(7 * 4) & 7) == (u32)g) ld = 7;
            }
            GS[0x102] = g;
            GS[0x100] = ld;
            x002_force_fit_stub(0x100 + n);
        }
        GS[0x102] = grp;
        GS[0x100] = lead;
    }
    for (g = 0, bit = 1; g <= 3; g++, bit <<= 1) {
        if (!(mask & bit)) continue;
        x012_deploy_members(g + 1);
        x012_deploy_monsters(g + 1);
#if OPT_SCENARIO_BANKS
        if (BANK_BATTLE_S1S2 || !BANK_S3_PD_RULES) continue;
#endif
        x019_deploy_a(g + 1, (s16 *)0x0607FF30);
        x019_deploy_b(g + 1, (s16 *)0x0607FF30);
    }
    /* OPT_RESERVES_ALWAYS in the PD's battles (BANK_PD_COMBAT, the PD Standalone; round 42, RA2: "any team should be viable
     * and the highest ID member would be the leader for those battles"): game state +0x100, the leader X007 loses the battle
     * by (and its intros' actor 0 stands for: x007_unit_obj), is the deployed character of the highest id; X007 puts the
     * hub's 0 back when the battle ends (the hub's field places +0x100's map object, which the PD's disc has only for the
     * hero) */
    if (OPT(RESERVES_ALWAYS) && BANK_PD_COMBAT)
        for (u = 59; u >= 0; u--)
            if (x002_record_stub(u)[0x99]) {
                GS[0x100] = u;
                break;
            }
    return scene_hook27();
}

/* export 39: the AI approaching the target of its mode (none, 0xFF: 0): nothing when export 63 says it is done there
 * (1); else export 45 toward the target's cell. A unit with +0x45 bit 6 that did nothing tries again with flag 0x13B
 * set (cleared after unless it was set before). Returns export 45's result */
ORIG(0x0607A13C) s32 x012_ai_approach(s16 unit, u16 *cost, u16 *attr, void *act, void *ctx, s16 mode)
{
    s16 t[2], ux, uy, r, f;
    u8 *p;
    if ((s16)x012_ai_mode_target(unit, &t[0], &t[1]) == 0xFF) return 0;
    ux = x012_field_u8(unit, -4);
    uy = x012_field_u8(unit, -2);
    if ((s16)x012_ai_target_reached(unit, ux, uy, cost, attr, mode) == 1) return 0;
    if ((s16)x012_ai_mode_target(unit, &t[0], &t[1]) == 0xFF) return 0;
    p = x012_field(unit, -59);
    r = x012_ai_move_and_act(unit, cost, attr, act, ctx, t[0], t[1], ux, uy, 0, mode);
    if (!(*p & 0x40) || r) return r;
    f = x002_flag_stub(0x13B);
    x002_flag_set_stub(0x13B);
    r = x012_ai_move_and_act(unit, cost, attr, act, ctx, t[0], t[1], ux, uy, 0, mode);
    if (!f) x002_flag_clear_stub(0x13B);
    return r;
}

/* export 51: the AI following its order. With one (a mode other than 15 whose target byte isn't 0xFF): export 39
 * toward its target (mode 1; 0 for a route of points), done when that acted (1); a target of points then ends the
 * turn (0x06074348: cmd 99) unless the slot has flag 0x800. Otherwise (no order, a unit target, or flag 0x800) a cell
 * picked by 0x060782DC: the turn ends and the path there is the plan (export 28 into ctx), 1; 0 when none */
ORIG(0x060781CC) s32 x012_ai_follow_order(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 xy[2], m, v, k;
    m = x012_ai_mode(unit);
    if (m != 15) {
        v = x012_slot_b35(unit, m);
        if (v != 0xFF) {
            k = x012_target_kind(v);
            if ((s16)x012_ai_approach(unit, cost, attr, act, ctx, k == 2 ? 0 : 1) == 1) return 1;
            if (k && !(x012_slot_flags(unit) & 0x800)) {
                x012_reset_pair(act, ctx);
                return 1;
            }
        }
    }
    STACK_AT(0x30);                             /* the original's frame (0x24) and wander's 3 pushed arguments: wander's
                                                   weights 0x22C below x012_ai_choose's frame wait, as there */
    if ((s16)x012_ai_wander(unit, cost, attr, ctx, &xy[0], &xy[1], 1) != 1) return 0;
    x012_reset_pair(act, ctx);
    x012_path_to(unit, xy[0], xy[1], ctx, cost, attr);
    return 1;
}

/* export 63: has the unit, at (x, y), reached its order's target (mode 15: yes, 1). With order byte 36 bit 1, AI bit
 * 15 clear and +0x45 bit 0 clear: a point target (kind 1) when (x, y) is it; a route (kind 2) when (x, y) is its
 * current point and no further point remains (0x0607AB88 then: bit 15 set, 1; else 0); a unit near it (radius 2).
 * Otherwise the slot's mode param picks the test (0 means 2; 1 when mode is 1 or +0x45 bit 0: 0x06079D34), a route
 * as above. Reached: AI bit 15 set and the order moved on (0x0607AB88); not reached: bit 15 cleared, 0 */
ORIG(0x06079F74) s32 x012_ai_target_reached(s16 unit, s16 x, s16 y, u16 *cost, u16 *attr, s16 mode)
{
    s16 t[2], v, nb, kind, r;
    u8 *p;
    if ((s16)x012_ai_mode(unit) == 15) return 1;
    v = x012_ai_mode_target(unit, &t[0], &t[1]);
    nb = x012_slot_b36(unit, (s16)x012_ai_mode(unit));
    p = x012_field(unit, -59);
    if ((nb & 2) && !(s16)x012_ai_bit15(unit) && !(*p & 1)) {
        kind = x012_target_kind(v);
        if (kind == 1) {
            if (x != t[0] || y != t[1]) return 0;
            x012_ai_set_bit15(unit, 1);
            x012_ai_advance_order(unit);
            return 1;
        }
        if (kind == 2) goto route;
        r = x012_near_mode_target(unit, x, y, 1);
    } else {
        kind = x012_mode_param(unit);
        if (!kind) kind = 2;
        if (mode == 1) kind = 1;
        if (*p & 1) kind = 1;
        else if ((s16)x012_target_kind(v) == 2) goto route;
        r = x012_cell_ok_for_kind(unit, x, y, kind, cost, attr);
        if (r && (s16)x012_target_kind(v) == 2) {
            if ((s16)x012_ai_advance_order(unit)) return 0;
            x012_ai_set_bit15(unit, 1);
            return 1;
        }
    }
    if (!r) {
        x012_ai_set_bit15(unit, 0);
        return 0;
    }
    x012_ai_set_bit15(unit, 1);
    x012_ai_advance_order(unit);
    return r;
route:
    if (x != t[0] || y != t[1]) return 0;
    if ((s16)x012_ai_advance_order(unit)) return 0;
    x012_ai_set_bit15(unit, 1);
    return 1;
}

/* export 48: the AI moving into reach for its chosen action (act[0]: 0 the weapon, 1 spell act[1] at level act[2],
 * 2 the carried item +0x30 [act[1]], 3 the worn one +0x2C [act[1]]; others: 0): the unit's cost map first unless it
 * is already one (0x0607BAE0 2), the attack position for the target act[4] (export 20), the path there (export 28 into
 * ctx); 1, or 0 when there is no position */
ORIG(0x06078B20) s32 x012_ai_move_to_attack(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 r[4], tgt, tx, ty;
    if (*(s16 *)0x0607BAE0 != 2) x012_unit_move_range(unit, cost, attr);
    switch ((u16)act[0]) {
    case 0:
        x012_weapon_range(unit, &r[0], &r[1]);
#if ATTACK_AREA_ON
        r[0] |= 0x100;
#endif
        break;
    case 1: x012_spell_reach(act[1], act[2], &r[0], &r[1]); break;
    case 2: x012_item_reach(((s16 *)x012_field(unit, -80))[act[1]], &r[0], &r[1]); break;
    case 3: x012_item_reach(((s16 *)x012_field(unit, -84))[act[1]], &r[0], &r[1]); break;
    default: return 0;
    }
    tgt = act[4];
    ty = x012_field_u8(tgt, -2);
    tx = x012_field_u8(tgt, -4);
    x012_best_attack_cell(unit, tx, ty, r[0], r[1], &r[2], &r[3], cost, attr);
    if (r[2] == -1) return 0;
    x012_path_to(unit, r[2], r[3], ctx, cost, attr);
    return 1;
}

/* an AI strategy by chance: up to 3 tries of the action slots (0x06077EB4; random(100) below 70) or healing (export
 * 50), a frame's wait each,
 * until one acts with no target (act[4..], act[3] of them, -1 ended) that is the force's leader, the first boss or the
 * unit itself (1); else the turn ends (0x06074348), 0 */
ORIG(0x06078C50) s32 x012_ai_random_strategy(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 leader = x002_leader_stub(), boss = x012_find_boss(), k, i, hit, r;
    for (k = 0; k <= 2; k++) {
        r = s1st_random(100);
        s1st_frame_wait(1);
        {
            STACK_DOWN_IN(4, pad);              /* the original pushes ctx: the strategy runs 4 below the frame wait's
                                                   r15, as in x012_ai_choose (magic's depth there: x012_ai_action_slots) */
            if (r <= 69) r = x012_ai_action_slots(unit, cost, attr, act, ctx);
            else r = x012_ai_heal(unit, cost, attr, act, ctx);
        }
        if (r != 1) continue;
        hit = 0;
        for (i = 0; i < act[3]; i++) {
            if (act[4 + i] == -1) break;
            if (act[4 + i] == leader) hit = 1;
            if (act[4 + i] == boss) hit = 1;
            if (act[4 + i] == unit) hit = 1;
        }
        if (!hit) return 1;
    }
    x012_reset_pair(act, ctx);
    return 0;
}

/* the targets of an action (spell sp at level; -1 -1 the weapon) the unit could take (export 47 into cands, with
 * each attack position's cost) and their scores (0x060773D4, the cost as its argument) into scores; returns how
 * many */
ORIG(0x06077470) s32 x012_ai_score_targets(s16 unit, s16 sp, s16 level, u16 *cost, const u16 *attr, s16 *scores,
                                           s16 *cands)
{
    s16 arg[74], n, i;
    n = x012_list_targets_for(unit, sp, level, cost, attr, cands, arg);
    for (i = 0; i < n; i++) scores[i] = x012_ai_action_score(unit, sp, level, cands[i], arg[i], attr);
    return n;
}

/* export 61: the weapon strategy: the targets in weapon reach scored (0x06077470), the best picked (0x06079988),
 * act = {0 the weapon, ..., 1 target, that unit, -1}; the attack position for it (export 20) and the path there
 * (export 28 into ctx); AI byte 3 = the target, 0x0607BAF8 = the first score. 1, or 0 with no target or position */
ORIG(0x06078D48) s32 x012_ai_strategy_weapon2(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 cands[74], scores[74], r[4], n, best, tx, ty;
    if (*(s16 *)0x0607BAE0 != 2) x012_unit_move_range(unit, cost, attr);
    n = x012_ai_score_targets(unit, -1, -1, cost, attr, scores, cands);
    if (!n) return 0;
    best = x012_ai_pick_target(unit, cands, scores, n, cost);
    act[0] = 0;
    act[4] = best;
    act[5] = -1;
    act[3] = 1;
    x012_weapon_range(unit, &r[0], &r[1]);
#if ATTACK_AREA_ON
    r[0] |= 0x100;
#endif
    ty = x012_field_u8(best, -2);
    tx = x012_field_u8(best, -4);
    x012_best_attack_cell(unit, tx, ty, r[0], r[1], &r[2], &r[3], cost, attr);
    if (r[2] == -1) return 0;
    x012_path_to(unit, r[2], r[3], ctx, cost, attr);
    x012_ai_set_byte3(unit, best);
    *(s16 *)0x0607BAF8 = scores[0];
    return 1;
}

/* export 47: the units an action (spell sp at level; sp -1 the weapon) could be used on: the unit's candidates (export
 * 69: mode 1 for spell type 2, row +0; 3 for type 3; else 2; the unit itself left out except in mode 1) that have an
 * attack position in reach (export 20) passing the slot's mode test (0x06079D34 with the slot's mode param): into
 * cands, with each position's cost into costs (when given); returns how many */
ORIG(0x06074078) s32 x012_list_targets_for(s16 unit, s16 sp, s16 level, u16 *cost, const u16 *attr, s16 *cands,
                                           s16 *costs)
{
    s16 buf[74], r[4], n, mode, mp, i, k = 0, c, tx, ty;
    u32 t;
    mp = x012_mode_param(unit);
    if (sp == -1)
        mode = 2;
    else {
        t = x002_spell_row_stub(sp)[0];
        mode = t == 2 ? 1 : t == 3 ? 3 : 2;
    }
    n = x012_list_candidates(unit, buf, mode);
    if (sp == -1) {
        x012_weapon_range(unit, &r[0], &r[1]);
#if ATTACK_AREA_ON
        r[0] |= 0x100;
#endif
    } else
        x012_spell_reach(sp, level, &r[0], &r[1]);
    for (i = 0; i < n; i++) {
        if (mode != 1 && buf[i] == unit) continue;
        ty = x012_field_u8(buf[i], -2);
        tx = x012_field_u8(buf[i], -4);
        c = x012_best_attack_cell(unit, tx, ty, r[0], r[1], &r[2], &r[3], cost, attr);
        if (r[2] <= -1) continue;
        if ((s16)x012_cell_ok_for_kind(unit, r[2], r[3], mp, cost, (u16 *)attr) != 1) continue;
        cands[k] = buf[i];
        if (costs) costs[k] = c;
        k++;
    }
    return k;
}

/* three parallel lists (n entries: ids a and b, 6-byte records c {s16, u8, u8, s16}) with the entries whose record
 * starts with -1 left out, in order; returns how many remain. OPT_WIDE_SPELLS (the PC): the two bytes are spell_t, u16, the
 * record 8 bytes (HR_SZ, HR_SP, HR_LV, HR_W) */
ORIG(0x0607B5C4) s32 x012_compact_lists(s16 n, s16 *a, s16 *b, u8 *c)
{
    s16 a2[74], b2[74], i, k = 0;
    u8 c2[74 * HR_SZ], *r, *d;
    for (i = 0; i < n; i++) {
        r = c + i * HR_SZ;
        if (*(s16 *)r == -1) continue;
        a2[k] = a[i];
        b2[k] = b[i];
        d = c2 + k * HR_SZ;
        *(s16 *)d = *(s16 *)r;
        *(spell_t *)(d + HR_SP) = *(spell_t *)(r + HR_SP);
        *(spell_t *)(d + HR_LV) = *(spell_t *)(r + HR_LV);
        *(s16 *)(d + HR_W) = *(s16 *)(r + HR_W);
        k++;
    }
    for (i = 0; i < k; i++) {
        a[i] = a2[i];
        b[i] = b2[i];
        r = c2 + i * HR_SZ;
        d = c + i * HR_SZ;
        *(s16 *)d = *(s16 *)r;
        *(spell_t *)(d + HR_SP) = *(spell_t *)(r + HR_SP);
        *(spell_t *)(d + HR_LV) = *(spell_t *)(r + HR_LV);
        *(s16 *)(d + HR_W) = *(s16 *)(r + HR_W);
    }
    return k;
}

/* the index in ids (n) of the first unit with the most votes after the lowest-HP vote (0x0607B7B4) and the
 * lowest-HP-percentage one (0x0607B840); 0 when none */
ORIG(0x0607B6D4) s32 x012_most_voted(s32 unused, const s16 *ids, s16 n, s32 unused2, s16 *votes)
{
    s16 top[74], i, m = 0, max = 0;
    x012_vote_lowest_hp(ids, n, votes);
    x012_vote_low_hp_pct(ids, n, votes);
    for (i = 0; i < n; i++)
        if (votes[i] > max) max = votes[i];
    for (i = 0; i < n; i++)
        if (votes[i] == max) top[m++] = ids[i];
    for (i = 0; i < n; i++)
        if (ids[i] == top[0]) return i;
    return 0;
}

/* the unit's region triggers this turn: for each set trigger (slot +19 + 4 k: region = condition & 0x7F), a live
 * side-0 unit in the region (export 33) sets the region's flag (0x06076F10) and the trigger's mask bit (AI bits 8-11).
 * A condition with bit 7 clear fires once (not tested again while its bit is set); one with bit 7 set holds only
 * while a unit is inside (its bit cleared when none is). Returns the bits that fired (0 without a slot) */
ORIG(0x06076740) s32 x012_update_region_triggers(s16 unit)
{
    u8 *sl = x012_slot(unit), fired = 0;
    s16 mask, k, reg;
    s8 c;
    if (!sl) return 0;
    mask = x012_ai_trigger_mask(unit);
    for (k = 0; k <= 3; k++) {
        c = sl[19 + k * 4];
        if ((u8)c == 0xFF) continue;
        reg = c & 0x7F;
        if (!(c & 0x80) && (s1st_shr(mask, k) & 1)) continue;
        if ((s16)x012_region_check(reg, 0, 0, 0, 0) == 1) {
            x012_region_flag(reg, 0);
            mask |= s1st_shl(1, k);
            fired |= s1st_shl(1, k);
        } else if ((sl[19 + k * 4] & 0x80) && (s1st_shr(mask, k) & 1))
            mask &= ~s1st_shl(1, k);
    }
    x012_ai_set_trigger_mask(unit, mask);
    return fired;
}

/* the strategy lists by class (0x0607BAA4: 8-byte entries {pointer to functions, count}) */
#define AI_CLASSES ((const u8 *)0x0607BAA4)

/* the AI's turn plan: act and ctx reset (0x06074348); a confused (+0x9F) or charmed (+0xA4) unit by chance
 * (0x06078C50); side 3 following its mode's target (0x06078104); others the strategies of its class (+0x52; 3 with
 * slot flags exactly 0x200; 0 for force members) in turn, a frame's wait before each, until one acts (1); 0 */
__attribute__((optimize("no-tree-dominator-opts")))
ORIG(0x06077DA8) s32 x012_ai_choose(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s32 (**fn)(s32, u16 *, u16 *, s16 *, s16 *);
    s32 cls, n;
    x012_reset_pair(act, ctx);
    /* every call with five arguments pushes ctx as the original does (CALL5_PUSHED: no frame of GCC's own beyond the
     * saved registers, as the original's; the strategies run 4 below the frame wait's r15, as there; x012_ai_follow_order
     * then calls wander at the original's depth below its own entry: STACK_AT). The strategies through a moving
     * pointer and a count down (the original's index and count): seven values for r8-r14, as there; with
     * no-tree-dominator-opts GCC doesn't keep field_s8's 0 as the return value in an eighth (256 bytes for the 268-byte
     * slot, 23 Nov 2026; before, 292 bytes moved to a free part, which WIDE_MONSTER_IDS + EXTENDED_SPECIALS +
     * SCENARIO_BANKS left none of below 0x06078000, so the original's code was kept) */
    if (x012_field_s8(unit, 31) || x012_field_s8(unit, 36))
        return (s16)CALL5_PUSHED(x012_ai_random_strategy, unit, cost, attr, act, ctx);
    if (x012_field_u8(unit, 23) == 3) return (s16)CALL5_PUSHED(x012_ai_follow_mode_target, unit, cost, attr, act, ctx);
    cls = (s16)x012_field_u8(unit, -46);
    if ((s16)x012_slot_flags(unit) == 0x200) cls = 3;
    if (unit <= 127) cls = 0;
    fn = *(s32 (***)(s32, u16 *, u16 *, s16 *, s16 *))(AI_CLASSES + cls * 8);
    for (n = *(s16 *)(AI_CLASSES + cls * 8 + 4); n > 0; n--) {
        s1st_frame_wait(1);
        if ((s16)CALL5_PUSHED(*fn++, unit, cost, attr, act, ctx) == 1) return 1;
    }
    return 0;
}

/* the AI points for a unit's turn (a frame's wait first): point 0 the force leader's cell; point 1 the cell of the
 * unit's chosen target: slot flag 0x400 record +0xAF (the slot param when that is 0xFF), flag 0x10 the slot param,
 * flag 4 +0xAF unless AI bit 5 is set or it is 0xFF. Otherwise point 1 is a cell picked by 0x060782DC (mode 0), else
 * point 0, and point 0 becomes point 1 when the leader isn't on this front */
ORIG(0x06070688) void x012_ai_set_points(s16 unit, u16 *cost, u16 *attr, s16 *ctx)
{
    s16 xy[2], leader = x002_leader_stub(), t;
    AI_POINT0[0] = x012_field_u8(leader, -4);
    AI_POINT0[1] = x012_field_u8(leader, -2);
    s1st_frame_wait(1);
    if (x012_slot_flags(unit) & 0x400) {
        t = x012_field_u8(unit, 47);
        if (t == 0xFF) t = x012_slot_param(unit);
    } else if (x012_slot_flags(unit) & 0x10)
        t = x012_slot_param(unit);
    else if (!(x012_slot_flags(unit) & 4) || (s16)x012_ai_bit5(unit) || (t = x012_field_u8(unit, 47)) == 0xFF) {
        STACK_DOWN(12);                         /* the original pushes wander's 3 stack arguments: its weights then lie
                                                   0x204 below the frame wait's r15 above, as there */
        if ((s16)x012_ai_wander(unit, cost, attr, ctx, &xy[0], &xy[1], 0) == 1) {
            AI_POINT1[0] = xy[0];
            AI_POINT1[1] = xy[1];
        } else {
            AI_POINT1[0] = AI_POINT0[0];
            AI_POINT1[1] = AI_POINT0[1];
        }
        if (x012_field_u8(leader, 24) != GS[0x101]) {
            AI_POINT0[0] = AI_POINT1[0];
            AI_POINT0[1] = AI_POINT1[1];
        }
        return;
    }
    AI_POINT1[0] = x012_field_u8(t, -4);
    AI_POINT1[1] = x012_field_u8(t, -2);
}

/* the unit's items whose spell is of a kind (spell row byte 1): kind 0 its worn weapon and accessory (+0x2C; spell 5
 * counts as kind 0 too), other kinds its carried items marked 0x2000 (+0x30). Each needs a spell (item row +22), no
 * row +3 bit 6, no crack (0x4000), and a use tier (row +4 >> 5) of 0 or above X002's nibble 0xE6. The item words into
 * out; returns how many */
ORIG(0x06077B30) s32 x012_usable_items(s16 unit, s16 kind, s16 *out)
{
    s16 *it, i, n = 0, v;
    u8 *e;
    u32 tier;
    if (!kind) {
        it = (s16 *)x012_field(unit, -84);
        for (i = 0; i <= 1; i++) {
            v = it[i];
            if (!v) continue;
            e = x002_item_row_stub(v & ITEM_ID_MASK);
            if (!SPELL_ITEM(e, v) || (e[3] & 0x40) || (it[i] & 0x4000)) continue;
            tier = e[4] >> 5;
            if (tier && x002_nibble_stub(0xE6) >= tier) continue;
            if (x002_spell_row_stub(SPELL_ITEM(e, v))[1] != kind && SPX_BEH(SPELL_ITEM(e, v)) != 5) continue;
            out[n++] = it[i];
        }
        return n;
    }
    it = (s16 *)x012_field(unit, -80);
    for (i = 0; i <= 3; i++) {
        v = it[i];
        if (!v) continue;
        e = x002_item_row_stub(v & ITEM_ID_MASK);
        if (!SPELL_ITEM(e, v) || (e[3] & 0x40) || !(it[i] & 0x2000) || (it[i] & 0x4000)) continue;
        tier = e[4] >> 5;
        if (tier && x002_nibble_stub(0xE6) >= tier) continue;
        if (x002_spell_row_stub(SPELL_ITEM(e, v))[1] != kind) continue;
        out[n++] = it[i];
    }
    return n;
}

/* 1 added to votes[i] of each unit of the list (n) with the lowest HP percentage (HP x 100 / max HP, counted from
 * 100). The percentages are kept in 12 words: a longer list would run over the original's frame */
ORIG(0x0607B840) void x012_vote_low_hp_pct(const s16 *ids, s16 n, s16 *votes)
{
    s32 pct[12], low = 100, hp, max;
    s16 i;
    for (i = 0; i < n; i++) {
        hp = x012_field_s16(ids[i], 2);
        max = x012_field_s16(ids[i], -112);
        pct[i] = s1st_div(hp * 100, max);
        if (pct[i] < low) low = pct[i];
    }
    for (i = 0; i < n; i++)
        if (pct[i] == low) votes[i]++;
}

/* the last scores of the weapon and magic strategies (0x0607BAF8 + 2 k; k 2 never set here) */
#define AI_STRATEGY_SCORE ((const s16 *)0x0607BAF8)

#if OPT_FIX_STATUS_CASTERS
/* ---- OPT_FIX_STATUS_CASTERS: S1's status-spell rule for an action slot of kind 5 (5 Dec 2026) ------------------------
 * S1's X012 has the rule inline (0x0607B098); S2 and S3 call the battle scene's stub 34 for it instead (scene_hook34),
 * and only the Premium Disc's X1BTLP02 / P03 supply one (a copy of S1's rule, P02 0x06060C64): every S2 / S3 battle's
 * stub is the default that answers 0, so S3's kind-5 monsters (Chimera Sleep, Zai Ninja, Rainblood Bishop and High
 * Shinobi Confuse; battles 313-333) never cast them. With the switch, a scene whose stub 34 is that default gets the rule
 * here; one that supplies its own keeps it (called as before). */

/* 1 when the battle scene's stub 34 (0x0605E198) is the default: its code, or its jump's (D001 402B 0009: mov.l
 * @(4,pc),r0; jmp @r0; nop, the target word at +8), is rts; mov #0,r0 (000B E000). So in every S2 and S3 battle, the PD's
 * but P02 and P03, and the S1 battles the port converts (tools/port/s1layout.py's default); anything else is the scene's */
static inline __attribute__((always_inline)) s32 x012_hook34_empty(void)
{
    const u16 *s = (const u16 *)0x0605E198;
    if (s[0] == 0xD001 && s[1] == 0x402B && s[2] == 0x0009)
        s = *(const u16 *const *)0x0605E1A0;
    return s[0] == 0x000B && s[1] == 0xE000;
}

/* Round 94 (the owner's XS7): a PRIMARY target the status can't be put on is skipped, as one that has it already is. `r` is
 * the target's record + 0x80, `id` the spell, `lv` its 0-based level. Mirrors X013 (x013_spell_status, 0x06085A18): the unit
 * can't be hit (record +0x45 bit 1: the effect loop skips it); the luck level (the record's current luck, clamped at 9 for a character only, as X013's x013_luck_level: a monster's raw luck indexes the
 * tables; the friendship bonus of x013_luck_level isn't added, so a unit this misjudges is only cast on, as before; `unit` is the id) picks a {chance, amount} row
 * and a roll of 1-100 above the chance resists, so chance 0 never lands: Dispel (X013 status 57: table *0x06087260; no max MP or
 * no amount: nothing), Sleep (54: *0x06087264; an amount of 0 does nothing), Charm (60: *0x06087264), Confuse (x013_confuse: the
 * level-2 row *0x06087264, or *0x0608725C; a level-2 cast that fails the roll still lands as Illusion when its amount isn't 0
 * and the roll is under level 0's chance, so it can land while its own chance is 0 only when level 0's chance is above 1).
 * Slow (X013 status 53) has no roll. 1 when the spell can land */
static inline __attribute__((always_inline)) s32 x012_status_can_land(const s8 *r, s32 id, s32 lv, s32 unit)
{
    s32 ll = (u8)r[9], c, a, l2;
    const s8 *t;
    if (r[-0x3B] & 2) return 0;
    if (ll > 9 && unit <= 59) ll = 9;     /* as x013_luck_level: only a character's luck is clamped (a monster's raw luck indexes the tables) */
    if (id == 8) return 1;
    if (id == 0xC) {
        t = (const s8 *)MEM32(0x06087260) + ll * 2;
        return t[0] > 0 && t[1] > 0 && r[-0x6E];            /* chance, amount, max MP (record +0x12) */
    }
    t = (const s8 *)MEM32(0x06087264) + ll * 2;
    if (id == 0xE) return t[0] > 0 && t[1] > 0;
    if (id == 0xF) return t[0] > 0;
    l2 = OPT_PD_CONFUSE_LEVELS ? lv > 0 : lv == 1;
    if (!l2 && r[32]) return 0;                             /* Illusion (+0xA0) is Confuse's level 1 effect: has it */
    if (!l2) t = (const s8 *)MEM32(0x0608725C) + ll * 2;
    c = t[0];
    a = t[1];
    if (c > 0) return 1;
    t = (const s8 *)MEM32(0x0608725C) + ll * 2;
    return l2 && a && t[0] > 1;
}

/* S1's rule (the PD's P02 copy, 0x06060C64, the reference): the unit's status spells (x012_castable kind 1), each at the
 * highest level its MP pays for, in its spell order; for Slow (8), Dispel (0xC), Confuse (0xD), Sleep (0xE) and Charm
 * (0xF) the hostile units (x012_list_candidates mode 2; the unit itself skipped) in their order, the first one whose
 * cell the spell's reach (x012_spell_reach) touches from a cell of the move range (x012_best_attack_cell) and that
 * isn't already under it: Slow its agility change (+0x9D) not below 0; Dispel not silenced (+0xA1) and with MP (+0x84);
 * Confuse (+0x9F), Sleep (+0x9E), Charm (+0xA4) clear. Then the action {1, spell, level, x012_list_spell_targets round
 * that unit} and the path to the cell (x012_path_to), 1. None: 0 (the next action slot is tried). As in S1 and the PD,
 * the other targets in the area aren't looked at. Round 94 (XS7): the primary target is
 * also skipped when the status can't land on it (x012_status_can_land) or has Confuse's level 1 effect, Illusion (+0xA0). In the dead tail of x012_deploy_monsters' slot (its C 852 bytes of 1,164; free
 * since MAGIC_RANGE_DISPLAY's x012_ring_shade moved from 0x06075218 to x012_ai_magic's tail) */
#if OPT_FIX_STATUS_CASTERS_ALL
HELPER(0x06075278)                                  /* x012_status_slot's 0x60 bytes come first (below) */
ORIG(0x06075278)
#else
HELPER(0x06075218)
ORIG(0x06075218)
#endif
s32 x012_ai_status(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    spell_t sp[8];
    s16 list[74], far, near, cx, cy;
    s32 n, m, i, j, id, lv, u;
    const s8 *r;                                    /* the target's record + 0x80 */
    n = (s16)x012_castable(unit, 1, sp, 1);
    if (!n) return 0;
    x012_unit_move_range(unit, cost, attr);
    m = (s16)x012_list_candidates(unit, list, 2);
    for (i = 0; m && i < n; i++) {
        id = sp[i * 2];
        lv = sp[i * 2 + 1];
        if (id != 8 && (id < 0xC || id > 0xF)) continue;
        x012_spell_reach(id, lv, &far, &near);
        for (j = 0; j < m; j++) {
            u = list[j];
            if (u == unit) continue;
            r = (const s8 *)x012_field(u, 0);
            x012_best_attack_cell(unit, (u8)r[-4], (u8)r[-2], far, near, &cx, &cy, cost, attr);
            if (cx < 0) continue;
            if (id == 8 ? r[29] < 0                                     /* Slow */
                : id == 0xC ? r[33] || !r[4]                            /* Dispel */
                : r[id == 0xD ? 31 : id == 0xE ? 30 : 36])              /* Confuse, Sleep, Charm */
                continue;
            if (!x012_status_can_land(r, id, lv, u)) continue;             /* the primary target only: not one it can't land on */
            act[0] = 1;
            act[1] = id;
            act[2] = lv;
            act[3] = x012_list_spell_targets(u, id, lv, act + 4, attr);
            x012_path_to(unit, cx, cy, ctx, cost, attr);
            return 1;
        }
    }
    return 0;
}
#endif

#if OPT_FIX_STATUS_CASTERS_ALL
/* ---- OPT_FIX_STATUS_CASTERS_ALL: the monsters that know a status spell but have no status action (round 92 XS6b) -------
 * Slot k of the unit's action slots (+0x54..+0x59) is the status slot when it is the LAST damage-magic slot (kind 1), the
 * unit has no kind-5 slot (those run the rule as OPT_FIX_STATUS_CASTERS has it) and one of its three spells (+0x24) is
 * Slow 8, Dispel 0xC, Confuse 0xD, Sleep 0xE or Charm 0xF. By rule, not by a list of ids: every monster of all four
 * discs' X019 tables that qualifies (Masked Mage, Master and Skull Mage, Produn, S1's Aspinia Mage, the PD's 0x7F) does.
 * x012_ai_action_slots tries the rule when that slot is picked and, when it finds nothing, goes on with the damage spell
 * as before. A helper (HELPER, the start of x012_deploy_monsters' dead tail; x012_ai_status follows it) */
HELPER(0x06075218)
__attribute__((noinline, noclone))
ORIG(0x06075218) s32 x012_status_slot(s16 unit, s16 k)
{
    const u8 *s = x012_field(unit, -44), *p = x012_field(unit, -92);
    s32 i, last = -1, id;
    for (i = 0; i < 6; i++) {
        if (s[i] == 5) return 0;
        if (s[i] == 1) last = i;
    }
    if (last != k) return 0;
    for (i = 0; i < 3; i++, p += 2) {
        id = SPELL_UGET(p);
        if (id == 8 || (id >= 0xC && id <= 0xF)) return 1;
    }
    return 0;
}
#endif

/* the monsters' action-slot strategy (third in every class list): a berserk unit (+0xA8) the weapon (export 61, 1 or
 * 0); a force member 0x060788A4; a monster up to 6 picks (0x060787B8 with its weights row +0x53; -1: 0) of an action
 * slot (+0x54..+0x59) whose kind is 0 the weapon, 1 magic (export 49 mode 0), 2 breath (mode 1), 3 scene hook 20, 4 an
 * item (export 35), 5 scene hook 34; a kind other than the weapon that found nothing isn't tried again (the original's
 * flags tried[0..5], the weapon's never set: here a bit per kind, set before the try, which returns at once when it
 * acts). 1 when one acted, else 0.
 * Every call runs at the original's depth (23 Nov 2026): its frame 0x30 below this function's entry r15 (STACK_AT
 * above: the C's own frame is smaller), the two-argument calls there, those with ctx pushed 0x34 (CALL5_PUSHED) and
 * magic with ctx and mode pushed 0x38 (CALL6_PUSHED), 0x3C below the frame wait of x012_ai_choose or
 * x012_ai_random_strategy before it, so the unset words the callees read lie where the original's do (magic's empty
 * score list, a member's plan records). Until then all ran at 0x38: those with ctx pushed 4 deeper, the others 8 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x06077EB4) s32 x012_ai_action_slots(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    u32 st = 0, c;                              /* bits 1-5 the kinds tried (kind 1 bit 2, 2 bit 4, 3 bit 0x20, 4 bit
                                                   8, 5 bit 0x10), from bit 8 the picks made (one register: the
                                                   frame stays small enough for STACK_AT) */
    s16 k, w;
    s32 r;
    STACK_AT(0x30);
    if (x012_field_s8(unit, 40)) return (s16)CALL5_PUSHED(x012_ai_strategy_weapon2, unit, cost, attr, act, ctx) == 1;
    if (unit <= 127) return (s16)CALL5_PUSHED(x012_ai_member_turn, unit, cost, attr, act, ctx);
    w = x012_field_u8(unit, -45);
    for (; st < 0x600; st += 0x100) {
        k = x012_ai_pick(unit, w);
        if (k == -1) return 0;
        c = x012_field(unit, -44)[k];
        if (c == 0) {
            if ((s16)CALL5_PUSHED(x012_ai_strategy_weapon2, unit, cost, attr, act, ctx) == 1) return 1;
            continue;
        }
        if (c > 5) continue;
#if OPT_FIX_STATUS_CASTERS_ALL
        /* OPT_FIX_STATUS_CASTERS_ALL: the monster's status slot (x012_status_slot above) first tries the status rule as a kind 5
         * (st bit 1: once a turn), and when it finds nothing the damage spell follows as before (below) */
        if (c == 1 && !(st & 1) && x012_hook34_empty() && x012_status_slot(unit, k)) {
            st |= 1;
            c = 5;
        }
#endif
        k = c == 1 ? 2 : c == 2 ? 4 : c == 3 ? 0x20 : c == 4 ? 8 : 0x10;   /* the kind's bit */
        if (st & k) continue;
        st |= k;
#if OPT_FIX_STATUS_CASTERS
        if (c == 5 && x012_hook34_empty()) {       /* the scene supplies no status rule: S1's (above), at the same depth */
            if (CALL5_PUSHED(x012_ai_status, unit, cost, attr, act, ctx) == 1) return 1;
#if OPT_FIX_STATUS_CASTERS_ALL
            if (!(st & 1)) continue;                /* a real kind-5 slot: the next pick */
            c = 1;                                  /* the status slot found no one: its damage spell, as before */
            k = 2;
            if (st & k) continue;
            st |= k;
#else
            continue;
#endif
        }
#endif
        if (c <= 2) r = CALL6_PUSHED(x012_ai_magic, unit, cost, attr, act, ctx, c - 1);   /* magic, mode 0; 2: mode 1 (breath) */
        else r = CALL5_PUSHED(c == 3 ? (void *)scene_hook20 : c == 4 ? (void *)x012_ai_item : (void *)scene_hook34,
                              unit, cost, attr, act, ctx);
        if ((c == 3 || c == 5 ? r : (s16)r) == 1) return 1;
    }
    return 0;
}

/* a force member's turn under AI: the weapon (export 61) and magic (export 49 mode 0) each planned into a 0x88-byte
 * record of its own, a frame's wait after each (a third record is never planned); neither found anything: 0. One that
 * did is taken; of two, those scoring above 14 (0x0607BAF8): one alone is taken, both the weapon; neither the weapon
 * by chance (random(8) up to 4), else magic. The record into act, then the move into reach (export 48), its result.
 * The records are on the stack and copied whole: the fields a plan leaves unset (a weapon plan's act[1], act[2] and
 * those past its targets) carry the stack's stale bytes. So the C keeps them where the original does (23 Nov 2026):
 * the original's frame is 0x1CC below the caller's r15 (r8-r14, pr and 0x1AC of locals), the three records at its
 * bottom; STACK_AT puts r15 there (GCC's own frame, 0x38 by the object code, lies above the records but for the third
 * record's last word, which nothing writes or reads: that record is never planned) and every call runs at the
 * original's depth: the weapon with ctx pushed (0x1D0), the first wait with that ctx still there (0x1D0), magic with
 * 0 and ctx pushed under it (0x1D8), the wait after it there too (0x1D8), random and the copy at 0x1CC, the move with
 * ctx pushed (0x1D0). Before, the C's frame was 0x1D8 and the records elsewhere, so their stale bytes differed */
#define MEMBER_FRAME 0x1CC                           /* the original's frame below the caller's r15 */
#ifdef PLATFORM_PC
#define MEMBER_WAIT_DOWN(n) s1st_frame_wait(1)
#else
#define MEMBER_WAIT_DOWN(n) do { register s32 r4_ __asm__("r4") = 1; \
    __asm__ volatile("add #-" #n ",r15\n\tjsr @%1\n\tnop\n\tadd #" #n ",r15" : "+r"(r4_) : "r"(s1st_frame_wait) \
                     : "r0", "r1", "r2", "r3", "r5", "r6", "r7", "pr", "mach", "macl", "t", "memory"); } while (0)
#endif
ORIG(0x060788A4) s32 x012_ai_member_turn(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    u8 (*rec)[0x88], good[3];
    s16 res[3], i, n = 0, last = 0, ng = 0;
#ifdef PLATFORM_PC
    u8 recbuf[3][0x88] = {{0}};
#endif
    STACK_AT(MEMBER_FRAME);
#ifdef PLATFORM_PC
    rec = recbuf;                                   /* the three records: the original's stale stack bytes are zero here */
#else
    rec = (u8 (*)[0x88])((u8 *)__builtin_dwarf_cfa() - MEMBER_FRAME);
#endif
    res[0] = CALL5_PUSHED(x012_ai_strategy_weapon2, unit, cost, attr, rec[0], ctx);
    MEMBER_WAIT_DOWN(4);
#ifdef PLATFORM_PC
    res[1] = CALL6_PUSHED(x012_ai_magic, unit, cost, attr, rec[1], ctx, 0);   /* ctx and 0 pushed */
#else
    {
        register s32 r4_ __asm__("r4") = unit, r5_ __asm__("r5") = (s32)cost, r6_ __asm__("r6") = (s32)attr;
        register s32 r7_ __asm__("r7") = (s32)rec[1], r0_ __asm__("r0");
        __asm__ volatile("add #-4,r15\n\tmov #0,r1\n\tmov.l r1,@-r15\n\tmov.l %6,@-r15\n\tjsr @%5\n\tnop\n\tadd #12,r15"
                         : "=r"(r0_), "+r"(r4_), "+r"(r5_), "+r"(r6_), "+r"(r7_) : "r"(x012_ai_magic), "r"(ctx)
                         : "r1", "r2", "r3", "pr", "mach", "macl", "t", "memory");
        res[1] = r0_;
    }
#endif
    MEMBER_WAIT_DOWN(12);
    res[2] = 0;
    if (!res[0] && !res[1] && !res[2]) return 0;
    for (i = 0; i <= 2; i++) {
        good[i] = 0;
        if (res[i] != 1) continue;
        n++;
        last = i;
        if (AI_STRATEGY_SCORE[i] > 14) {
            good[i] = 1;
            ng++;
        }
    }
    if (n == 1)
        x012_copy_bytes(rec[last], (u8 *)act, 0x88);
    else if (ng > 0) {
        if (ng == 1) {
            for (i = 0; i <= 2; i++)
                if (good[i] == 1) x012_copy_bytes(rec[i], (u8 *)act, 0x88);
        } else if (good[0] == 1)
            x012_copy_bytes(rec[0], (u8 *)act, 0x88);
        else if (good[1] == 1 && good[2] == 1)
            x012_copy_bytes(rec[1], (u8 *)act, 0x88);
        else
            return 0;
    } else if (res[0] == 1 && s1st_random(8) <= 4)
        x012_copy_bytes(rec[0], (u8 *)act, 0x88);
    else if (res[1] == 1)
        x012_copy_bytes(rec[1], (u8 *)act, 0x88);
    else if (res[2] == 1)
        x012_copy_bytes(rec[2], (u8 *)act, 0x88);
    else
        return 0;
    return (s16)CALL5_PUSHED(x012_ai_move_to_attack, unit, cost, attr, act, ctx);
}

/* export 22: a unit's AI turn (X007: the cost map 0x060BA000, the attribute map 0x060B6000, act, ctx). Flag 0x13B
 * cleared, the last cost-map kind (0x0607BAE0) 0. A unit with record +0x97 set, triggers and no slot flag 4: the region
 * triggers this turn (0x06076740); any that fired switch the mode (0x060768D0; trigger 0 with action 1 first drops a
 * mode whose target is a table point by AI field 16 to 15). With none fired ever and trigger 0 set: action 1 the mode
 * trigger 0's param names, else a held region trigger the slot's mode byte 15 (neither: the turn ends), then the unit
 * approaches its target (export 39; 1: 0, else the turn ends); without trigger 0 a held region trigger does the same,
 * failing on to the plan. A monster with +0x97 set counts its turns (+1); with +0x98 4, the first, and +0x45 bit 0
 * the turn ends. Then the mode after a kill (0x06075FD4), the AI points (0x06070688) and the plan (0x06077DA8); with
 * no plan act and ctx reset, and a confused unit (+0x9F) does command 4 with random(5) (+10 with +0x97 set, +5 for
 * +0x0F 2; 10). A berserk unit (+0xA8) whose plan is its weapon on itself is reset. Returns 0, or 10 when the turn
 * ends (act and ctx reset) */
ORIG(0x06070384) s32 x012_ai_turn(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    u8 fired, *p;
    s16 m;
    x002_flag_clear_stub(0x13B);
    *(s16 *)0x0607BAE0 = 0;
    if (x002_record_stub(unit)[0x97] && (s16)x012_has_triggers(unit) && !(x012_slot_b16(unit) & 4)) {
        fired = x012_update_region_triggers(unit);
        if (fired) {
            if ((s16)x012_trigger_action(unit, 0) == 1 && (m = x012_ai_mode(unit)) != 15
                && (s16)x012_target_kind(x012_slot_b35(unit, m)) == 2)
                x012_ai_set_mode(unit, 15);
            x012_ai_trigger_fire(unit, fired);
        } else if (!(s16)x012_triggered(unit)) {
            if ((s16)x012_has_trigger0(unit) == 1) {
                if ((s16)x012_trigger_action(unit, 0) == 1)
                    x012_ai_set_mode(unit, x012_trigger_param(unit, 0));
                else if ((s16)x012_has_region_triggers(unit) == 1)
                    x012_ai_set_mode(unit, x012_slot(unit)[15]);
                else
                    goto end_turn;
                if ((s16)x012_ai_approach(unit, cost, attr, act, ctx, 0) == 1) return 0;
                goto end_turn;
            }
            if ((s16)x012_has_region_triggers(unit) == 1) {
                x012_ai_set_mode(unit, x012_slot(unit)[15]);
                if ((s16)x012_ai_approach(unit, cost, attr, act, ctx, 0) == 1) return 0;
            }
        }
    }
    if (x002_record_stub(unit)[0x97] && unit > 127) {
        p = x012_field(unit, -128) + 1;
        ++*p;
        if (x012_field_u8(unit, 24) == 4 && *p <= 1 && (*x012_field(unit, -59) & 1)) goto end_turn;
    }
    x012_ai_next_mode_on_kill(unit);
    x012_ai_set_points(unit, cost, attr, ctx);
    if (!(s16)x012_ai_choose(unit, cost, attr, act, ctx)) {
        if (x012_field_s8(unit, 31)) {
            x012_reset_pair(act, ctx);
            act[0] = 4;
            act[1] = s1st_random(5);
            if (x002_record_stub(unit)[0x97]) act[1] += 10;
            else if (x012_field_u8(unit, -113) == 2) act[1] += 5;
            return 10;
        }
        x012_reset_pair(act, ctx);
    }
    if (x012_field_s8(unit, 40) && !act[0] && act[4] == unit) x012_reset_pair(act, ctx);
    return 0;
end_turn:
    x012_reset_pair(act, ctx);
    return 10;
}

/* export 10: a unit placed on the map from its placement slot (none: 0). A slot with byte 13 bit 7 is placed near the
 * target of its mode byte 14 >> 5 (export 31; battle 99 the slot's cell): the blocked marks cleared, its move range
 * there with 0x4000 points, then with flag 0x13A a random free cell within size (0x06076058), else the best cell up
 * to 25 away and size near (0 in battle 90; export 64) that the scene's hook 25 allows. Otherwise, or when that found
 * none, the slot's cell (+2, +4) when free (export 73), else 0. The record: the cell (+0x7C, +0x7E; +0x7D 0), +0xAF
 * -1, +0xA5 0, +0x80 (slot byte 16 >> 5) << 13, a monster's +0..+2 = 6, 0, 0; stats from base (0x060754F8), the AI
 * word slot byte 15's low nibble, the AI counter 6 for weights row 5 (+0x53) and random(6) for row 3, the status
 * cleared (export 71), +0x98 its table (export 66), +0x99 1 (on the field), X002's stats, AI byte 3 0xFF. Returns 1 */
ORIG(0x060755A0) s32 x012_place_unit(s16 unit, u16 *cost, u16 *attr, s16 size)
{
    s16 xy[2];
    s32 home = (s16)x012_home_table(unit);
    u8 *sl = x012_slot(unit), *r;
    if (!sl) return 0;
    if (sl[13] & 0x80) {
        x012_ai_target(unit, (s16)x012_slot_b35(unit, sl[14] >> 5), &xy[0], &xy[1]);
        if (S3_BATTLE == 99) {
            xy[0] = *(s16 *)(sl + 2);
            xy[1] = *(s16 *)(sl + 4);
        }
        /* OPT_SCENARIO_BANKS: S2's battle 68 while table 2 has the turn (+0x101): near (37, 24), after round 9 near (37,
         * 4 x round - 16) (S2 X012 0x0607564A-0x0607567C; S2_BATTLE_RULES.md case C) */
        if (BANK_BATTLE_S2 && *(s16 *)(GS + 24) == 68 && GS[0x101] == 2) {
            xy[0] = 37;
            xy[1] = GS[0x11F] > 9 ? GS[0x11F] * 4 - 16 : 24;
        }
        x012_unblock_all(attr);
        x012_move_range_from(unit, xy[0], xy[1], cost, attr, 0x4000, 1);
        if (x002_flag_stub(0x13A)) {
            if (!(s16)x012_random_place(unit, &xy[0], &xy[1], size, cost)) xy[0] = -1;
        } else {
            if (S3_BATTLE == 90) size = 0;
            x012_best_ring_cell(unit, xy[0], xy[1], 25, size, &xy[0], &xy[1], cost, attr);
            if (!scene_hook25(unit, xy[0], xy[1])) xy[0] = -1;
        }
        if (xy[0] != -1) goto place;
    }
    xy[0] = *(s16 *)(sl + 2);
    xy[1] = *(s16 *)(sl + 4);
    if (!(s16)x012_tile_is_free(xy[0], xy[1])) return 0;
place:
    r = x002_record_stub(unit);
    r[0x7C] = xy[0];
    r[0x7E] = xy[1];
    r[0x7D] = 0;
    r[0xAF] = 0xFF;
    r[0xA5] = 0;
    *(u16 *)(r + 0x80) = (sl[16] >> 5) << 13;
    if (unit > 127) {
        r[0] = 6;
        r[1] = 0;
        r[2] = 0;
    }
    x012_stats_from_base(r);
    *(u32 *)(r + 0x74) = sl[15] & 15;
    if (r[0x53] == 5) x012_ai_set_bits12(unit, 6);
    else if (r[0x53] == 3) x012_ai_set_bits12(unit, s1st_random(6));
    x012_unit_clear_status(unit);
    r[0x98] = home;
    r[0x99] = 1;
    x002_recompute_stub(unit);
    x012_ai_set_byte3(unit, 0xFF);
    return 1;
}

/* export 60: an attack from (x, y) for a unit not confused (+0x9F), berserk (+0xA8), charmed (+0xA4) or on side 3:
 * the first unit in its weapon's reach there (0x06072010) whose level is within margin of its own (0x06077CF4 gives 0;
 * margin below 0: any) into act {0, -, -, 1, that unit}; else its castable spells (0x0607349C kind 0), then its type-1
 * spells (0x06077A18), each {id, level} in turn: the first unit in the spell's reach there (0x06072100) whose level
 * differs by more than margin (below 0: any) into act {1, id, level, n, the spell's targets around it (export 26)}.
 * 1 when one is found, else 0 */
ORIG(0x0607751C) s32 x012_ai_attack_from(s16 unit, s16 x, s16 y, s16 *act, s32 unused, const u16 *attr, s16 margin)
{
    s16 list[74], n, i, j;
    spell_t spells[32], *e;
    s32 m = margin, k, ns, h;
    if (x012_field_s8(unit, 31)) return 0;
    if (x012_field_s8(unit, 40)) return 0;
    if (x012_field_s8(unit, 36)) return 0;
    if (x012_field_u8(unit, 23) == 3) return 0;
    h = (s16)x012_map_height(attr, x, y);
    n = x012_mark_weapon_from(unit, x, y, h, list, 0, attr);
    for (i = 0; i < n; i++)
        if (m <= -1 || !(s16)x012_compare_levels(unit, list[i], m)) {
            act[0] = 0;
            act[3] = 1;
            act[4] = list[i];
            return 1;
        }
    for (k = 0; k <= 1; k++) {
        ns = k ? (s16)x012_unit_spells_t1(unit, spells) : (s16)x012_castable(unit, 0, spells, 0);
        for (j = 0; j < ns; j++) {
            e = spells + j * 2;
            h = (s16)x012_map_height(attr, x, y);
            n = x012_spell_mark(unit, x, y, h, e[0], e[1], list, 0, attr);
            for (i = 0; i < n; i++) {
                if (m > -1 && !(s16)x012_compare_levels(unit, list[i], m)) continue;
                act[0] = 1;
                act[1] = e[0];
                act[2] = e[1];
                act[3] = x012_list_spell_targets(list[i], e[0], e[1], act + 4, attr);
                return 1;
            }
        }
    }
    return 0;
}

/* the AI's target among n candidates with scores (the scene's hook 36 may change them first): the slot's own choice
 * when it is a candidate (flag 4: record +0xAF unless it is 0xFF or AI bit 5 is set; flag 0x400: +0xAF, or the slot
 * param when that is 0xFF; flag 0x10: the slot param), its score into scores[0]. Otherwise the candidates sorted by
 * score (largest first) and those with the top score kept; of several, with a top score up to 14 those the scene's
 * hook 39 ranks lowest, then the nearest in the cost map, then one at random. Returns the unit */
ORIG(0x06079988) s32 x012_ai_pick_target(s16 unit, s16 *cands, s16 *scores, s16 n, u16 *cost)
{
    s16 best[74], best2[74], dist[74], rank[74], i, m = 0, k = 0, top, t;
    scene_hook36(unit, cands, scores, n, cost);
    if ((x012_slot_flags(unit) & 4) && x012_field_u8(unit, 47) != 0xFF && !(s16)x012_ai_bit5(unit))
        for (i = 0; i < n; i++)
            if (cands[i] == x012_field_u8(unit, 47)) goto chosen;
    if (x012_slot_flags(unit) & 0x400) {
        t = x012_field_u8(unit, 47);
        if (t == 0xFF) t = x012_slot_param(unit);
        for (i = 0; i < n; i++)
            if (cands[i] == t) goto chosen;
    }
    if (x012_slot_flags(unit) & 0x10) {
        t = x012_slot_param(unit);
        for (i = 0; i < n; i++)
            if (cands[i] == t) goto chosen;
    }
    x012_sort(n, cands, 0, scores, 0);
    top = scores[0];
    for (i = 0; i < n; i++)
        if (scores[i] == top) best[m++] = cands[i];
    if (m == 1) return best[0];
    if (top > 14)
        for (i = 0; i < m; i++) best2[k++] = best[i];
    else {
        for (i = 0; i < m; i++) rank[i] = (u8)scene_hook39(unit, best[i]);
        x012_sort(m, best, 0, rank, 1);
        for (i = 0; i < m; i++)
            if (rank[i] == rank[0]) best2[k++] = best[i];
    }
    if (k == 1) return best2[0];
    for (i = 0; i < k; i++) {
        t = x012_field_u8(best2[i], -2);
        dist[i] = x012_cost_at(x012_field_u8(best2[i], -4), t, cost);
    }
    x012_sort(k, best2, 0, dist, 1);
    for (i = m = 0; i < k; i++)
        if (dist[i] == dist[0]) best[m++] = best2[i];
    if (m == 1) return best[0];
    return best[s1st_random(m)];
chosen:
    scores[0] = scores[i];
    return cands[i];
}

/* export 24: the reinforcements at a round's start (flag 0x247 set meanwhile): the region triggers (export 26), a
 * frame's wait, the scene's round hook 31 (nonzero: returned at once). AI points 0 and 1 to the leader's cell. Each
 * monster of the active table (export 67 on, the table's count less 12 of them, up to 0xBB) with a slot (+0 not
 * negative) by its arrival kind (slot byte 13 & 0x7F): 1 a fallen monster (past battle 109 not with record +5 set)
 * whose countdown (record +0, 6 at placement) runs out while it has come back fewer times (+0x47 bits 0-1) than slot
 * byte 18 allows; 2 one not yet on the field (+0x98 above 4) once its region triggers fire or have fired; 3 like 1 on
 * the field, like 2 off it; 4 and 5 when the scene's hook 22 gives a size (on the field after a countdown). Once one
 * is placed, only its slot group (+10) is. Placed (export 10 with that size), kinds 2 and 3 take the fired triggers
 * as the mask and switch mode (0x060768D0), kinds 1, 3 and 4 count a return (at most 3), and the unit is listed (ended
 * -1). Battle 101 clears flag 0x2F0. Returns the first placed one's group (-1 none), or 0 when none was placed */
/* OPT_SCENARIO_BANKS: S2's battles 77 and 68 (the latter while table 2 has the turn, +0x101): kinds 1 and 4-5 come back
 * without the countdown and (kind 1) the count of returns, unless record +6 holds this round; +6 is then 0xFF (S2 X012
 * 0x06076AB0, 0x06076C24; S2_BATTLE_RULES.md case D). The battle files' own hooks write +6: 0xFF after the deployment
 * (hook 27), the round a unit is found fallen at each call's start (hook 31), so it returns the round after it fell.
 * (S2 takes kind 6 as 4 and 5, S3 not at all; no S2 battle has one) */
#define S2_ROUNDS_RULE()    (BANK_BATTLE_S2 && (*(s16 *)(GS + 24) == 77 || (*(s16 *)(GS + 24) == 68 && GS[0x101] == 2)))

ORIG(0x06076968) s32 x012_reinforcements(s16 *list, u16 *cost, u16 *attr)
{
    s16 k = 0, j, u, first, end, size, m, mask, i, n42;
    s32 r, counted;
    u8 *sl, *p27, *rec;
#if OPT_SCENARIO_BANKS
    s32 s2r = S2_ROUNDS_RULE();
#endif
    x002_flag_set_stub(0x247);
    x012_region_triggers_round();
    s1st_frame_wait(1);
    r = (s16)scene_hook31(list, cost, attr);
    if (r) {
        x002_flag_clear_stub(0x247);
        return r;
    }
    r = -1;
    u = x002_leader_stub();
    AI_POINT0[0] = x012_field_u8(u, -4);
    AI_POINT0[1] = x012_field_u8(u, -2);
    AI_POINT1[0] = x012_field_u8(u, -4);
    AI_POINT1[1] = x012_field_u8(u, -2);
    first = x012_table_first_monster(GS[0x101]);
    end = x012_table_count12(GS[0x101]);
    for (j = 0; j < end; j++) {
        u = first + j;
        if (u > 0xBB) break;
        counted = 0;
        mask = 0;
        size = 0;
        sl = x012_slot(u);
        if (!sl || *(s16 *)sl < 0) continue;
        p27 = x012_field(u, -59);
        rec = x012_field(u, -128);
        m = sl[13] & 0x7F;
        if (m == 1) {
            if (x012_field_s16(u, 2) > 0) continue;
#if OPT_SCENARIO_BANKS
            if (s2r) {                              /* (S2's rounds: above) */
                if (rec[6] == GS[0x11F]) continue;
                rec[6] = 0xFF;
                counted = 1;
                goto s2_back;
            }
#endif
            if (S3_BATTLE > 109 && x012_field(u, -128)[5]) continue;
            if (--rec[0]) continue;
            if ((p27[2] & 3) >= sl[18]) continue;
            counted = 1;
        } else if (m == 2) {
            if ((u8)x012_field_u8(u, 24) <= 4) continue;
            mask = (u8)x012_update_region_triggers(u);
            if (!mask && !(s16)x012_ai_trigger_mask(u)) continue;
        } else if (m == 3) {
            if ((u8)x012_field_u8(u, 24) <= 4) {
                if (x012_field_s16(u, 2) > 0) continue;
                if (--rec[0]) continue;
                if ((p27[2] & 3) >= sl[18]) continue;
                counted = 1;
            } else if ((u8)x012_update_region_triggers(u))
                mask = x012_ai_trigger_mask(u);
            else if (!(s16)x012_ai_trigger_mask(u))
                continue;
        } else if (m == 4 || m == 5) {
            size = scene_hook22(u, sl, cost, attr);
            if (!size) continue;
#if OPT_SCENARIO_BANKS
            if (s2r) {                              /* (S2's rounds: above) */
                if (rec[6] == GS[0x11F]) continue;
                rec[6] = 0xFF;
            } else
#endif
            if ((s32)x012_field_u8(u, 24) <= 4 && --rec[0]) continue;
            counted = 1;
        } else
            continue;
#if OPT_SCENARIO_BANKS
s2_back:
#endif
        if ((s32)x012_field_u8(u, 24) <= 4) {      /* an empty loop as long as game state +42 says */
            n42 = *(s16 *)(GS + 42);
            for (i = 0; i < n42; i++) __asm__ volatile("");
        }
        if (r > 0 && *(s16 *)(sl + 10) != r) continue;
        if ((s16)x012_place_unit(u, cost, attr, size) != 1) continue;
        if (m >= 2 && m <= 3) {
            x012_ai_set_trigger_mask(u, mask);
            x012_ai_trigger_fire(u, mask);
        }
        if ((m == 3 || m == 1 || m == 4) && counted == 1) {
            i = (p27[2] & 3) + 1;
            if (i > 3) i = 3;
            p27[2] = (p27[2] & 0xFC) | (i & 3);
        }
        if (*(s16 *)(sl + 10) && r == -1) r = *(s16 *)(sl + 10);
        list[k++] = u;
    }
    if (S3_BATTLE == 101) x002_flag_clear_stub(0x2F0);
    x002_flag_clear_stub(0x247);
    list[k] = -1;
    return k ? r : 0;
}

/* export 35: the item strategy: a unit not confused (+0x9F), after its move range (0x060736A0 unless the cost map is
 * one already), scores the targets (0x06077470) of the spell (row +22, level +23) of each worn item it can use
 * (0x06077B30 kind 0); none: 0. Each item's targets sorted by score; the first item whose top score is the best
 * picks its target (0x06079988): act = {3, the item's worn index, -, n, its targets (export 26)} (flag 0x246 set
 * meanwhile), the attack position (export 20) and the path there (export 28 into ctx), AI byte 3 the target,
 * 0x0607BAFC its score. 1, or 0 without a position */
ORIG(0x06079520) s32 x012_ai_item(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 cands[4][74], scores[4][74], cnt[4], items[4], sel[4], top[4], r[4], i, j, k, n, any, tgt;
    spell_t sp[4][2];
    u8 *e;
    s16 *worn;
    if (x012_field_s8(unit, 31)) return 0;
    if (*(s16 *)0x0607BAE0 != 2) x012_unit_move_range(unit, cost, attr);
    n = x012_usable_items(unit, 0, items);
    if (!n) return 0;
    for (i = 0; i < n; i++) {
        e = x002_item_row_stub(items[i] & ITEM_ID_MASK);
        sp[i][0] = SPELL_ITEM(e, items[i]);
        sp[i][1] = e[23];
    }
    for (i = 0; i < n; i++)
        cnt[i] = x012_ai_score_targets(unit, sp[i][0], sp[i][1], cost, attr, scores[i], cands[i]);
    for (i = any = 0; i < n; i++)
        if (cnt[i]) any = 1;
    if (!any) return 0;
    for (i = 0; i < n; i++) {
        x012_sort(cnt[i], cands[i], 0, scores[i], 0);
        top[i] = scores[i][0];
    }
    x012_sort(n, 0, 0, top, 0);
    for (i = k = 0; i < n; i++)
        if (scores[i][0] == top[0]) sel[k++] = items[i];
    for (i = 0; i < n; i++)
        if (items[i] == sel[0]) break;
    tgt = x012_ai_pick_target(unit, cands[i], scores[i], cnt[i], cost);
    act[0] = 3;
    worn = (s16 *)x012_field(unit, -84);
    for (j = 0; j <= 3; j++)
        if (worn[j] == sel[0]) break;
    act[1] = j;
    x002_flag_set_stub(0x246);
    act[3] = x012_list_spell_targets(tgt, sp[i][0], sp[i][1], act + 4, attr);
    x002_flag_clear_stub(0x246);
    x012_spell_reach(sp[i][0], sp[i][1], &r[0], &r[1]);
    j = x012_field_u8(tgt, -2);
    x012_best_attack_cell(unit, x012_field_u8(tgt, -4), j, r[0], r[1], &r[2], &r[3], cost, attr);
    if (r[2] == -1) return 0;
    x012_path_to(unit, r[2], r[3], ctx, cost, attr);
    x012_ai_set_byte3(unit, tgt);
    *(s16 *)0x0607BAFC = scores[i][0];
    return 1;
}

/* table k's monsters and guests (debug flag 0x11E: the table's number shown, 10 frames' wait). The monster records
 * from the next id (0x0607FF30) to 0xBB are cleared off the field (+0x98, +0x99, HP 0, +0xAF 0xFF); then each slot
 * (52 bytes from the table + 10; code below 0 or x -1 skipped). A monster (any code but 91) takes the next id: its
 * record from the monster data (export 70), attack and defence (+0x14, +0x15) less its worn items' row +6 and +7 (at
 * least 0), then the difficulty (flag 0x11D 1, 0x11C 2): 1 attack +1/4, 2 attack +1/2 and defence +1/4, 3 both +1/2;
 * carried items marked 0x2000; the slot's item (+6; +8 into +0x4C) given (export 43) and kept at +0x4A, else the one
 * the row names there. A guest (code 91) is character byte 12; with slot flag 0x100 it keeps its place (skipped with
 * no HP). Placed: the cell, +0x7D 0, the facing, +0x97 slot byte 17 (+0x96 1 when 0, not for a guest in an S1 battle with
 * OPT_SCENARIO_BANKS; 9 for code 95), stats from base
 * unless slot flag 0x1000. Then +0x47 0, +0x98 the table (+0x80 for arrival kinds above 1: not on the field yet),
 * +0x99 1, the AI word, the AI counter and the rest as export 10. Code 95 whose param flag is set is taken off again.
 * The next id advances per monster; past 0xBB the deployment stops */
#if CFG_HAS_DCFG || defined(PLATFORM_PC)
/* (OPT_DIFFICULTY_CONFIG, 3 Dec 2026; the user's Difficulty page, DECISIONS "Difficulty Config": enemies only, only with the AI row on
 * Custom) the page's modifiers on a monster record r just set up from its monster row, before x012_stats_from_base copies the base
 * into the current stats: max HP (+0x10, to 999, at least 1), max MP (+0x12), attack, defence and agility (+0x14-+0x16, to 250) by
 * their slider position's per cent (position p: (50 + 10 p) %, so 5 is 0 %: x (5 + p) / 10), move (+0x17, 1-15; a unit that cannot
 * move stays so) and luck (+0x18, 0-250) by the points (p - 5), the two regen rates (+0x1A and +0x1B, which stats_from_base
 * copies to +0x8B / +0x8C: x013's points per turn) by the page's points. The cap of each is the engine's own (x002 recompute's
 * clamps). Standard (Custom bit clear) leaves the record as it was. Inlined into its one caller (dfc1, 16 Dec 2026: the dead tail
 * of x012_deploy_monsters' slot, its HELPER place on 3 Dec, holds FIX_STATUS_CASTERS_ALL's helpers now; the relink places the
 * longer function).
 * (18 Dec 2026, SF3PC; the owner's DC-PC "A)") on the PC (PLATFORM_PC) always compiled: the PC has no options pages (CONFIG_PAGE is
 * fixed off there), its Escape menu's Difficulty page writes the same five flag bytes, and the call below follows DIFFICULTY_CONFIG
 * alone */
static inline __attribute__((always_inline)) void x012_dcfg(u8 *r)
{
    s32 v;
    if (!(CFG_FLAGS[CFG_FB_DC5] & CFG_DC_CUSTOM)) return;
    v = *(u16 *)(r + 16) * (5 + CFG_DC_GET(CFG_F_DC_HP, CFG_DC_DEF_PCT)) / 10;
    *(u16 *)(r + 16) = v < 1 ? 1 : v > 999 ? 999 : v;
    v = r[18] * (5 + CFG_DC_GET(CFG_F_DC_MP, CFG_DC_DEF_PCT)) / 10;
    r[18] = v > 250 ? 250 : v;
    v = r[20] * (5 + CFG_DC_GET(CFG_F_DC_ATK, CFG_DC_DEF_PCT)) / 10;
    r[20] = v > 250 ? 250 : v;
    v = r[21] * (5 + CFG_DC_GET(CFG_F_DC_DEF, CFG_DC_DEF_PCT)) / 10;
    r[21] = v > 250 ? 250 : v;
    v = r[22] * (5 + CFG_DC_GET(CFG_F_DC_AGI, CFG_DC_DEF_PCT)) / 10;
    r[22] = v > 250 ? 250 : v;
    if (r[23]) {
        v = r[23] + (s32)CFG_DC_GET(CFG_F_DC_MOVE, CFG_DC_DEF_PT) - 5;
        r[23] = v < 1 ? 1 : v > 15 ? 15 : v;
    }
    v = r[24] + (s32)CFG_DC_GET(CFG_F_DC_LUCK, CFG_DC_DEF_PT) - 5;
    r[24] = v < 0 ? 0 : v > 250 ? 250 : v;
    v = r[26] + (CFG_FLAGS[CFG_FB_DC4] >> 4 & 7);
    r[26] = v > 255 ? 255 : v;
    v = r[27] + (CFG_FLAGS[CFG_FB_DC5] & 7);
    r[27] = v > 255 ? 255 : v;
}
#endif

ORIG(0x06074EC0) void x012_deploy_monsters(s16 k)
{
    u8 *t = x012_table(k), *sl, *r, *row;
    s16 i, j, u, d, v;
    s32 kind;
#if OPT_SCENARIO_BANKS
    s16 mid, mon_n = 0, mon_m = 0;
#endif
    if (!t) return;
    if (x002_flag_stub(0x11E)) {
        s1st_print_hex(k, s1st_text_cell(10, 11));
        s1st_frame_wait(10);
    }
    for (u = *(s16 *)0x0607FF30; u <= 0xBB; u++) {
        r = x002_record_stub(u);
        r[0x98] = 0;
        r[0x99] = 0;
        *(s16 *)(r + 0x82) = 0;
        r[0xAF] = 0xFF;
    }
    for (i = 0; i < *(s16 *)t; i++) {
        sl = t + 10 + i * 52;
        if (*(s16 *)sl <= -1 || *(s16 *)(sl + 2) == -1) continue;
        kind = sl[13] & 0x7F;
        if (*(s16 *)sl == 91) {
            u = sl[12];
            r = x002_record_stub(u);
        } else {
            u = *(s16 *)0x0607FF30;
#if OPT_SCENARIO_BANKS
            /* OPT_SCENARIO_BANKS: S2's "Monster" spots (monster 0xBC; battle 68's table 4), S2's X012's own rule (S2 X012
             * 0x06074EE0-0x06074F10, 0x0607504E-0x06075090, 0x060752A6-0x060752EE; S3 moved its own form into X019
             * export 2, which an S2 battle doesn't run, x012_battle_deploy): the table's n-th spot takes the stored
             * monster in flag byte 0x180 + 8 n (S2's scene library stores them), none a plain 0xBC; a stored one with
             * attack + 15 and defence x 7 / 10; at the end of the spot it joins the force, a plain one stays off the
             * field */
            mid = *(s16 *)sl;
            if (BANK_BATTLE_S2 && mid == 0xBC && !(mid = (u8)x002_flag_byte_stub(0x180 + 8 * mon_n))) mid = 0xBC;
            x012_monster_init(u, mid);
#else
            x012_monster_init(u, *(s16 *)sl);
#endif
            r = x002_record_stub(u);
            for (j = 0; j <= 1; j++) {
                row = x002_item_row_stub(*(s16 *)(r + 44 + j * 2));
                v = r[20] - (s8)row[6];
                r[20] = v < 0 ? 0 : v;
                v = r[21] - (s8)row[7];
                r[21] = v < 0 ? 0 : v;
            }
            d = 0;
            if (x002_flag_stub(0x11D)) d = 1;
            if (x002_flag_stub(0x11C)) d += 2;
            if (d == 1)
                r[20] += r[20] >> 2;
            else if (d == 2) {
                r[20] += r[20] >> 1;
                r[21] += r[21] >> 2;
            } else if (d == 3) {
                r[20] += r[20] >> 1;
                r[21] += r[21] >> 1;
            }
#if CFG_HAS_DCFG
            if (sl[17]) x012_dcfg(r);                   /* (the enemy side only: a monster on the player's side keeps its row's stats) */
#elif defined(PLATFORM_PC)
            if (OPT(DIFFICULTY_CONFIG) && sl[17]) x012_dcfg(r);    /* (SF3PC: the switch at run time; DC-PC A) */
#endif
            for (j = 0; j <= 3; j++)
                if (*(s16 *)(r + 48 + j * 2)) *(s16 *)(r + 48 + j * 2) |= 0x2000;
#if OPT_SCENARIO_BANKS
            if (BANK_BATTLE_S2 && *(s16 *)sl == 0xBC && mid != 0xBC) {
                r[20] += 15;
                r[21] = r[21] * 7 / 10;
            }
#endif
            if (*(s16 *)(sl + 6)) {
                x002_give_item_stub(u, *(s16 *)(sl + 6));
                *(s16 *)(r + 74) = *(s16 *)(sl + 6);
                *(s16 *)(r + 76) = *(s16 *)(sl + 8);
            } else if (*(s16 *)(r + 74))
                x002_give_item_stub(u, *(s16 *)(r + 74));
        }
        if (*(s16 *)sl == 91 && (*(s16 *)(sl + 48) & 0x100)) {
            if (*(s16 *)(r + 0x82) <= 0) continue;
        } else {
            r[0x7C] = *(s16 *)(sl + 2);
            r[0x7E] = *(s16 *)(sl + 4);
            r[0x7D] = 0;
            *(u16 *)(r + 0x80) = (sl[16] >> 5) * 0x2000;
            r[0x97] = sl[17];
            /* OPT_SCENARIO_BANKS (21 Dec 2026, jul1; the owner's R8 report: Julian under the AI in S1's battle 7 after his join):
             * in an S1 battle a guest character (code 91) keeps its AI flag. S1's own X012 places a guest without it (S1 X012
             * 0x06074EE2-0x06074F3E: cell, facing and side only; its +0x96 = 1 for side 0, 0x06074C48, is on the monster path
             * alone), and S1's scenes set and clear the flag themselves (X1BTL111 Kahn, X1BTL102 Hayward, X1BTL106 Irene, X1BTL123
             * Murasame). S1's battle 7 joins Julian in its pre-fight scene (slot 4, before this deployment) with the flag cleared:
             * S3's rule gave it back here, and as nothing reads it off again until the battle's end, he stayed the AI's; S1's
             * battle 11 likewise for him (slot 29). S2's and S3's X012 set it for guests too (S2 X012 0x0607518C), so only S1's
             * battles take the exception */
            if (!sl[17] && !(BANK_BATTLE_S1 && *(s16 *)sl == 91)) r[0x96] = 1;
            if (*(s16 *)sl == 95) r[0x97] = 9;
            if (!(*(s16 *)(sl + 48) & 0x1000)) x012_stats_from_base(r);
        }
        r[71] = 0;
        r[0x98] = (u8)kind > 1 ? k - 128 : k;
        r[0x99] = 1;
        *(u32 *)(r + 0x74) = sl[15] & 15;
        if (r[0x53] == 5) x012_ai_set_bits12(u, 6);
        else if (r[0x53] == 3) x012_ai_set_bits12(u, s1st_random(6));
        x012_unit_clear_status(u);
        x002_recompute_stub(u);
        x012_ai_set_byte3(u, 0xFF);
        if (*(s16 *)sl == 91) continue;
        if (*(s16 *)sl == 95 && *(s16 *)(sl + 50) && x002_flag_stub(*(s16 *)(sl + 50))) {
            r[0x98] = 0;
            r[0x99] = 0;
            *(s16 *)(r + 0x82) = 0;
        }
#if OPT_SCENARIO_BANKS
        if (BANK_BATTLE_S2 && *(s16 *)sl == 0xBC) {     /* S2's "Monster" spot (above): a stored one joins the force (side */
            if (mid == 0xBC) {                          /* 0, the player's to command, +15 the order from 0x80), a plain */
                r[0x98] = 0;                            /* 0xBC stays off the field */
                r[0x99] = 0;
                *(s16 *)(r + 0x82) = 0;
            } else {
                r[0x97] = 0;
                r[0x96] = 0;
                r[15] = mon_m - 128;
                mon_m++;
            }
            mon_n++;
        }
#endif
        if (++*(s16 *)0x0607FF30 > 0xBB) return;
    }
}

/* a cell to wander to: none (0) for a unit with slot flag 1 or berserk (+0xA8), or without candidates (export 69 mode
 * 2). The candidates weighted by closeness in the unit's path costs (0x06073868): (0x240 - 4 cost) / 32, at least 0,
 * unreachable ones unset (below); when no weight is above 0, 256 - cost / 64 for all. Each weight + 59 - the scene's hook
 * 39 rank (+32 for a side-7 candidate in mode 0), largest first (0x06077858). Mode 0: the first reachable one's cell.
 * Else each reachable one in turn (a frame's wait every 4th): a cell 1 to 3 from it (export 20), the partial path
 * there (export 29 into ctx) to its end, the unit's move range (export 52), the best cell there (export 20, no reach),
 * which must pass the mode's test (0x06079D34 with the mode param) or have slot flag 0x800 (else 0). The cell into
 * *xo, *yo: 1.
 * The original leaves the weight of an unreachable candidate unset (0x060783EE branches over the store 0x0607844A)
 * and its any-weight test (0x06078462), the adjustment (0x060784F4) and the sort read whatever word the stack holds
 * there: the leftovers of what ran deeper before (in the user's battles mostly 1ST's CD pass from the V-blank handler
 * during the frame wait before the call, ENGINE_NOTES "X012's move picker reads scores it never wrote"). A 0 there
 * lets the any-weight test fall to the reachable ones, other values sort among them. The C keeps the original's frame
 * (WanderFrame: its locals 0x1F8 below the caller's r15, the weights at the bottom) and writes no weight the original
 * doesn't, so it reads the same stack words (23 Nov 2026; it wrote 0x0607 there before, which took the Base build's
 * AI elsewhere on the user's states 17 and 21); its callers call it at the original's depth below the frame wait
 * before (STACK_DOWN above). The C is 868 bytes of the slot's 1,220 (TURN_ORDER_STRIP's x012_ts_step sat after 876
 * until 23 Nov 2026: now in X039) */
typedef struct {                                     /* the original's frame: r8-r14 and pr pushed, then these */
    s16 w[74];                                       /* +0x000 the weights */
    s16 cands[74];                                   /* +0x094 */
    s16 ok[74];                                      /* +0x128 reachable */
    s16 c[2];                                        /* +0x1BC a cell */
    u16 *cost, *attr;                                /* +0x1C0, +0x1C4: the original keeps its arguments and kind */
    s16 *ctx;                                        /* +0x1C8  here; the C keeps them in registers and its own */
    s32 mode, kind, unit;                            /* +0x1CC, +0x1D0, +0x1D4  spills */
} WanderFrame;
#define WANDER_FRAME 0x1F8                           /* its locals' start below the caller's r15 */
ORIG(0x060782DC) s32 x012_ai_wander(s16 unit, u16 *cost, u16 *attr, s16 *ctx, s16 *xo, s16 *yo, s16 mode)
{
    /* GCC places room right under the registers it saves (its own spills below it): the original's frame lies in
     * it, and the calls below run under it. F is that frame, at the original's address whatever GCC's layout (the
     * build's object code checked: room at r15 + 0x38, F at r15 + 0x58 of a 0x250-byte frame) */
    u8 room[WANDER_FRAME];
#ifdef PLATFORM_PC
    WanderFrame *F = (WanderFrame *)room;   /* PLATFORM_PC: the frame is room itself */
    __builtin_memset(room, 0, sizeof room); /* (13 Dec 2026, review) the original's stale words are zero here, as x012_ai_member_turn's
                                             * records: an unreachable candidate's weight is read below */
#else
    WanderFrame *F = (WanderFrame *)((u8 *)__builtin_dwarf_cfa() - WANDER_FRAME);
#endif
    s16 n, i, y, v, *p;
    s32 kind;
    s16 *w = F->w, *cands = F->cands, *ok = F->ok, *c = F->c;
    u32 d;
    __asm__ volatile("" : : "r"(room) : "memory");
    if (x012_slot_flags(unit) & 1) return 0;
    if (x012_field_s8(unit, 40)) return 0;
    n = x012_list_candidates(unit, cands, 2);
    if (!n) return 0;
    x012_unit_path_costs(unit, cost, attr);
    for (i = 0; i < n; i++) {
        y = x012_field_u8(cands[i], -2);
        d = (u16)x012_cost_at(x012_field_u8(cands[i], -4), y, cost);
        if (d == 0xFFFF)
            ok[i] = 0;                            /* its weight: whatever the stack holds there */
        else {
            ok[i] = 1;
            v = 0x240 - d * 4;
            if (v < 0) v = 0;
            w[i] = v / 32;
        }
    }
    for (i = 0; i < n && !w[i]; i++);              /* any weight not 0? (the original reads them all) */
    if (i == n)
        for (i = 0; i < n; i++) {
            y = x012_field_u8(cands[i], -2);
            d = (u16)x012_cost_at(x012_field_u8(cands[i], -4), y, cost);
            w[i] = 0x100 - (d >> 6);
        }
    for (i = 0; i < n; i++) {
        w[i] = w[i] + 59 - (u8)scene_hook39(unit, cands[i]);
        if (!mode && x012_field_u8(cands[i], 23) == 7) w[i] += 32;
    }
    x012_sort(n, cands, ok, w, 0);
    kind = (s16)x012_mode_param(unit);
    for (i = 0; i < n; i++) {
        if (ok[i] != 1) continue;
        if (!mode) {
            *xo = x012_field_u8(cands[i], -4);
            *yo = x012_field_u8(cands[i], -2);
            return 1;
        }
        x012_unit_path_costs(unit, cost, attr);
        if (!(i & 3)) s1st_frame_wait(1);
        y = x012_field_u8(cands[i], -2);
        x012_best_attack_cell(unit, x012_field_u8(cands[i], -4), y, 3, 1, &c[0], &c[1], cost, attr);
        if (c[0] == -1) continue;
        x012_path_to_partial(unit, c[0], c[1], ctx, cost, attr);
        if (ctx[0] == -1) continue;
        for (p = ctx; *p != -1; p += 2) {
            c[0] = p[0];
            c[1] = p[1];
        }
        x012_unit_move_range(unit, cost, attr);
        x012_best_attack_cell(unit, c[0], c[1], 0, 0, &c[0], &c[1], cost, attr);
        if (c[0] == -1) continue;
        if (!(s16)x012_cell_ok_for_kind(unit, c[0], c[1], kind, cost, attr) && !(x012_slot_flags(unit) & 0x800))
            return 0;
        *xo = c[0];
        *yo = c[1];
        return 1;
    }
    return 0;
}

/* export 49: the magic strategy, after the unit's move range (export 52 unless the cost map is one already). Its
 * spells: mode 0 the highest castable level of each attack spell (0x0607349C kind 0), 1 the type-1 spells
 * (0x06077A18), others the type-2 ones (0x06077AA4). Each spell's targets scored (0x06077470) and sorted; none: 0.
 * The spells whose top score is the best: of several, with a best above 14 (a kill) the one cheapest at its level
 * (row +6 + 4 (level - 1)), else the strongest (+7), and then spell 5 by chance (random(2) per entry). Its target
 * (0x06079988); when that level finishes the target (0x060771E8 with the power, +7) it is lowered to one above the
 * highest that doesn't (unchanged when even level 1 does). act = {1, id, level, n, its targets (export 26)} (flag
 * 0x246 set meanwhile), the attack position (export 20) and the path there (export 28 into ctx), AI byte 3 the
 * target, 0x0607BAFA the spell's top score (after a lowering, the original takes the list of that level's number:
 * the variable is reused). 1, or 0 without a position.
 * The original leaves an empty list's first score unset (0x060790B2 stores only its key) and the lists past its
 * spells, and the choice (0x060790FE) and the score kept (0x060794E0) read whatever word the stack holds there: what
 * ran deeper before (the frame wait's V-blank handler, as for wander; or a strategy before). The C keeps the
 * original's frame (MagicFrame: its locals 0x508 below the caller's r15) and writes no score the original doesn't, so
 * it reads the same words (23 Nov 2026; it wrote the stand-in 0x0607 there before); its callers call it at the
 * original's depth (STACK_DOWN above) */
typedef struct {                                     /* the original's frame: r8-r14 and pr pushed, then these */
    s16 cands[4][74];                                /* +0x000 */
    s16 cnt[4];                                      /* +0x250 */
    s16 scores[4][74];                               /* +0x258 */
    spell_t sp[4][2];                                /* +0x4A8 the spells (id, level) */
    spell_t sel[4][2];                               /* +0x4B0 those with the best score */
    s16 key[4];                                      /* +0x4B8 */
    s16 idx[4];                                      /* +0x4C0 */
    spell_t ch[2];                                   /* +0x4C8 the spell chosen */
    u8 pad[2];
    s16 r[4];                                        /* +0x4CC its reach, the attack cell */
    s32 keep[5];                                     /* +0x4D4 the original's unit, cost, attr and act, and &sel (k > 1):
                                                        the C writes them too, the frame then holding the original's
                                                        words for whatever reads it later */
} MagicFrame;
#define MAGIC_FRAME 0x508                            /* its locals' start below the caller's r15 */
#ifdef PLATFORM_PC
typedef char x012_magic_frame_fits[sizeof(MagicFrame) <= MAGIC_FRAME ? 1 : -1];   /* the u16 spell lists still fit room[] */
#endif
ORIG(0x06078F10) s32 x012_ai_magic(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx, s16 mode)
{
    /* as wander's: room right under the registers GCC saves, the original's frame F in it at its own address */
    u8 room[MAGIC_FRAME];
#ifdef PLATFORM_PC
    MagicFrame *F = (MagicFrame *)room;   /* PLATFORM_PC: the frame is room itself */
    __builtin_memset(room, 0, sizeof room); /* (13 Dec 2026, review) zero, as wander's: a spell with no targets has its first score read */
#else
    MagicFrame *F = (MagicFrame *)((u8 *)__builtin_dwarf_cfa() - MAGIC_FRAME);
#endif
    s16 (*cands)[74] = F->cands, (*scores)[74] = F->scores, *cnt = F->cnt, *key = F->key, *idx = F->idx, *r = F->r;
    s16 i, j, k, n, any, best, tgt, ix;
    spell_t (*sp)[2] = F->sp, (*sel)[2] = F->sel, *ch = F->ch;
    u8 *row;
    __asm__ volatile("" : : "r"(room) : "memory");
    F->keep[0] = unit;
    F->keep[1] = (s32)cost;
    F->keep[2] = (s32)attr;
    F->keep[3] = (s32)act;
    if (*(s16 *)0x0607BAE0 != 2) x012_unit_move_range(unit, cost, attr);
    if (!mode) n = x012_castable(unit, 0, sp[0], 1);
    else if (mode == 1) n = x012_unit_spells_t1(unit, sp[0]);
    else n = x012_unit_spells_t2(unit, sp[0]);
    if (!n) return 0;
    for (i = 0; i < n; i++)
        cnt[i] = x012_ai_score_targets(unit, sp[i][0], sp[i][1], cost, attr, scores[i], cands[i]);
    for (i = any = 0; i < n; i++)
        if (cnt[i]) any = 1;
    if (!any) return 0;
    for (i = 0; i < n; i++)
        if (cnt[i]) {
            x012_sort(cnt[i], cands[i], 0, scores[i], 0);
            key[i] = scores[i][0];
        } else
            key[i] = 0;                               /* its first score: whatever the stack holds there */
    x012_sort(n, 0, 0, key, 0);
    best = key[0];
    for (i = k = 0; i < n; i++)
        if (scores[i][0] == best) {
            sel[k][0] = sp[i][0];
            sel[k][1] = sp[i][1];
            k++;
        }
    if (k > 1) {
        F->keep[4] = (s32)sel;
        for (j = 0; j < k; j++) {
            row = x002_spell_row_stub(sel[j][0]);
            key[j] = row[(sel[j][1] - 1) * 4 + (best > 14 ? 6 : 7)];
            idx[j] = j;
        }
        x012_sort(k, idx, 0, key, best > 14);
        ch[0] = sel[idx[0]][0];
        ch[1] = sel[idx[0]][1];
        if (best <= 14)
            for (i = 0; i < n; i++)
                if (sp[i][0] == 5 && s1st_random(2)) {
                    ch[0] = sp[i][0];
                    ch[1] = sp[i][1];
                }
    } else {
        ch[0] = sel[0][0];
        ch[1] = sel[0][1];
    }
    for (i = 0; i < n; i++)
        if (sp[i][0] == ch[0] && sp[i][1] == ch[1]) break;
    tgt = x012_ai_pick_target(unit, cands[i], scores[i], cnt[i], cost);
    row = x002_spell_row_stub(ch[0]);
    ix = i;
    if ((s16)x012_hp_after(tgt, row[(ch[1] - 1) * 4 + 7]) <= 0)
        for (ix = ch[1]; ix > 0; ix--)
            if ((s16)x012_hp_after(tgt, row[(ix - 1) * 4 + 7]) > 0) {
                ch[1] = ix + 1;
                break;
            }
    act[0] = 1;
    act[1] = ch[0];
    act[2] = ch[1];
    x002_flag_set_stub(0x246);
    act[3] = x012_list_spell_targets(tgt, ch[0], ch[1], act + 4, attr);
    x002_flag_clear_stub(0x246);
    x012_spell_reach(ch[0], ch[1], &r[0], &r[1]);
    j = x012_field_u8(tgt, -2);
    x012_best_attack_cell(unit, x012_field_u8(tgt, -4), j, r[0], r[1], &r[2], &r[3], cost, attr);
    if (r[2] == -1) return 0;
    x012_path_to(unit, r[2], r[3], ctx, cost, attr);
    x012_ai_set_byte3(unit, tgt);
    *(s16 *)0x0607BAFA = scores[ix][0];
    return 1;
}

/* export 50: the healing strategy for a unit not berserk (+0xA8): its heal spells (0x0607349C kind 2, the highest
 * castable level of each; its usable heal items are listed too, unused) and the badly hurt units of its side
 * (0x06074AA4, 0x06074B20); none: 0. After its move range (export 52 unless the cost map is one already) and the
 * occupancy map of its own side (0x06072FF8 mode 1): for each hurt unit and each spell the lowest level that brings
 * it to 7 (max HP / 8), else the highest, that has a cell in reach (export 20) passing the mode's test (0x06079D34
 * with the mode param; failing, the next level up): that unit's plan is the spell whose area covers the most badly
 * hurt units (export 26, flag 0x246 set meanwhile; then 0x06074B20), the first of equals. The units with a plan
 * compacted (0x0607B5C4), of several the most voted by those counts (0x0607B6D4). act = {1, id, level, n, its
 * targets}, the attack position (export 20) and the path there (export 28 into ctx). 1, or 0 without a position */
ORIG(0x0607AEC8) s32 x012_ai_heal(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 list[74], hv[74], tl[74], items[4], r[4], m, ns, i, j, l, k, nt, v, y;
    s32 kind, hp, mhp, lvl;
    spell_t spells[8], *e;
    u8 rec[74][HR_SZ], *row, *rr;
    if (x012_field_s8(unit, 40)) return 0;
    kind = (s16)x012_mode_param(unit);
    ns = x012_castable(unit, 2, spells, 1);
    x012_usable_items(unit, 2, items);
    if (!ns) return 0;
    m = x012_own_side_units(unit, list);
    if (!m) return 0;
    m = x012_filter_badly_hurt(list, m);
    if (!m) return 0;
    if (*(s16 *)0x0607BAE0 != 2) x012_unit_move_range(unit, cost, attr);
    x012_occ_build(unit, 1);
    for (i = 0; i <= 73; i++) {
        *(s16 *)rec[i] = -1;
        hv[i] = 0;
    }
    for (i = 0; i < m; i++) {
        *(s16 *)rec[i] = -1;
        hp = (s16)x012_field_s16(list[i], 2);
        mhp = (s16)x012_field_s16(list[i], -112);
        hv[i] = 0;
        for (j = 0; j < ns; j++) {
            e = spells + j * 2;
            row = x002_spell_row_stub(e[0]);                 /* (e: a {spell, level} pair of spells) */
            for (l = 0; l < e[1]; l++) {
                lvl = l + 1;
                if ((s16)(mhp / 8) * 7 > hp + row[l * 4 + 7] && lvl != e[1]) continue;
                x012_spell_reach(e[0], lvl, &r[0], &r[1]);
                y = x012_field_u8(list[i], -2);
                if ((s16)x012_best_attack_cell(unit, x012_field_u8(list[i], -4), y, r[0], r[1], &r[2], &r[3], cost,
                                               attr) == -1)
                    continue;
                if (!(s16)x012_cell_ok_for_kind(unit, r[2], r[3], kind, cost, attr)) continue;
                x002_flag_set_stub(0x246);
                nt = x012_list_spell_targets(list[i], e[0], lvl, tl, attr);
                x002_flag_clear_stub(0x246);
                v = x012_filter_badly_hurt(tl, nt);
                rr = rec[i];
                if (*(s16 *)rr == -1 || v > hv[i]) {
                    *(s16 *)rr = 1;
                    *(spell_t *)(rr + HR_SP) = e[0];
                    *(spell_t *)(rr + HR_LV) = lvl;
                    hv[i] = v;
                }
                break;
            }
        }
    }
    m = x012_compact_lists(m, list, hv, rec[0]);
    if (!m) return 0;
    k = m == 1 ? 0 : x012_most_voted(unit, list, m, (s32)rec, hv);
    rr = rec[k];
    if (*(s16 *)rr != 1) return 0;
    act[0] = 1;
    act[1] = *(spell_t *)(rr + HR_SP);
    act[2] = *(spell_t *)(rr + HR_LV);
    x002_flag_set_stub(0x246);
    act[3] = x012_list_spell_targets(list[k], act[1], act[2], act + 4, attr);
    x002_flag_clear_stub(0x246);
    x012_spell_reach(act[1], act[2], &r[0], &r[1]);
    y = x012_field_u8(list[k], -2);
    x012_best_attack_cell(unit, x012_field_u8(list[k], -4), y, r[0], r[1], &r[2], &r[3], cost, attr);
    if (r[2] == -1) return 0;
    x012_path_to(unit, r[2], r[3], ctx, cost, attr);
    return 1;
}

/* export 45: the AI's move toward (tx, ty) from its cell (ux, uy) and an action on the way; how 0 the normal move, 1 to
 * the end without stepping, 2 and others stepping without attacks (3 and 0 end at an attack cell, others at a ring
 * cell); mode the order's test (export 63), 2 no attack. The unit's path costs (0x06073868) and the path's direction
 * codes (export 30). With no path when how is 0: +0x45 bit 6 gives up (0), bit 0 moves its order on (0x0607AB88; 0);
 * else for mode params 1 and 2 the nearest ring cell around the target with a path (export 64, radius 1 to 4, to 2 for
 * param 1), else the default target (0x060739A4) with a path, else 0. Slot flag 0x4000 cuts the path to 1-3 steps at
 * random (not under flag 0x13B), 0x2000 to 1 while the slot param's flag is clear. Unless how is 1: the move range
 * (export 52) and the steps (0 +x, 1 -y, 2 -x, 3 +y, 4-7 diagonals) while the cells are reachable; a step onto
 * terrain 10 or a taken cell (export 58) is passed over, else it is the last cell reached, and (how 0, mode not 2, no
 * +0x45 bit 0) it and the cells beside it are tried for an attack (export 60, level margin 10): found, the path there
 * (export 28 into ctx), 1. After the walk the best cell near the last one (radius 0 to 3; none: 0) and the path
 * there; for how 0 export 63, then with +0x45 bit 0 an event cell next to it (0x06073F54) makes act {98, its x, y, 0,
 * -1} (1), else unless mode is 2 an attack from there (export 60, any level). Without one act {99, -, -, 0, -1}. 1 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x0607A284) s32 x012_ai_move_and_act(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx, s16 tx, s16 ty, s16 ux,
                                          s16 uy, s16 how, s16 mode)
{
    s16 dirs[256], c[2], kind, r, i, s, sx = 0, sy = 0, dx, dy, d, res;
    s32 lx, ly, found;
    u8 *p27 = x012_field(unit, -59);
    x012_unit_path_costs(unit, cost, attr);
    x012_path_dirs(unit, tx, ty, dirs, cost, attr);
    if (!how && dirs[0] == -1) {
        if (*p27 & 0x40) return 0;
        if (*p27 & 1) {
            x012_ai_advance_order(unit);
            return 0;
        }
        found = 0;
        kind = x012_mode_param(unit);
        if ((u16)(kind - 1) <= 1) {
            for (r = 1; r <= 4; r++) {
                if (kind == 1 && r > 2) break;
                x012_best_ring_cell(unit, tx, ty, r, r, &c[0], &c[1], cost, attr);
                if (c[0] != -1) {
                    tx = c[0];
                    ty = c[1];
                    break;
                }
            }
            if (c[0] != -1) {
                x012_path_dirs(unit, tx, ty, dirs, cost, attr);
                if (dirs[0] != -1) found = 1;
            }
        }
        if (found != 1) {
            x012_ai_default_target(unit, &tx, &ty);
            x012_path_dirs(unit, tx, ty, dirs, cost, attr);
            if (dirs[0] == -1) return 0;
        }
    }
    lx = ux;
    ly = uy;
    if ((x012_slot_flags(unit) & 0x4000) && !x002_flag_stub(0x13B)) dirs[s1st_random(3) + 1] = -1;
    if ((x012_slot_flags(unit) & 0x2000) && !x002_flag_stub((s16)x012_slot_param(unit))) dirs[1] = -1;
    if (how != 1) {
        x012_unit_move_range(unit, cost, attr);
        for (i = 0; dirs[i] != -1; i++) {
            d = dirs[i];
            if (d == 0) {
                sx = 0, sy = 1;
                ux++;
            } else if (d == 1) {
                sx = 1, sy = 0;
                uy--;
            } else if (d == 2) {
                sx = 0, sy = 1;
                ux--;
            } else if (d == 3) {
                sx = 1, sy = 0;
                uy++;
            } else if (d == 4) {
                sx = 1, sy = -1;
                ux--, uy--;
            } else if (d == 5) {
                sx = 1, sy = 1;
                ux++, uy--;
            } else if (d == 6) {
                sx = 1, sy = 1;
                ux--, uy++;
            } else if (d == 7) {
                sx = 1, sy = -1;
                ux++, uy++;
            }
            if ((u16)x012_cost_at(ux, uy, cost) == 0xFFFF) break;
            if ((s16)x012_map_terrain(attr, ux, uy) == 10) continue;
            if ((s16)x012_cell_taken(unit, ux, uy, GS[0x101]) == 1) continue;
            lx = ux;
            ly = uy;
            if (how || mode == 2 || (*p27 & 1)) continue;
            for (s = -1; s <= 1; s++) {
                dy = s * sy;
                dx = s * sx;
                if ((u16)x012_cost_at(ux + dx, uy + dy, cost) == 0xFFFF) continue;
                if ((s16)x012_cell_taken(unit, ux + dx, uy + dy, GS[0x101])) continue;
                if ((s16)x012_map_terrain(attr, ux + dx, uy + dy) == 10) continue;
                if ((s16)x012_ai_attack_from(unit, ux + dx, uy + dy, act, (s32)cost, attr, 10) == 1) {
                    x012_path_to(unit, ux + dx, uy + dy, ctx, cost, attr);
                    return 1;
                }
            }
        }
    }
    for (r = 0; r <= 3; r++) {
        if (!how || how == 3) x012_best_attack_cell(unit, lx, ly, r, 0, &ux, &uy, cost, attr);
        else x012_best_ring_cell(unit, lx, ly, r, 0, &ux, &uy, cost, attr);
        if (ux > -1) break;
    }
    if (ux == -1) return 0;
    x012_path_to(unit, ux, uy, ctx, cost, attr);
    res = 0;
    if (!how) {
        x012_ai_target_reached(unit, ux, uy, cost, attr, mode);
        if ((*p27 & 1) && (d = x012_adjacent_event(ux, uy)) != -1) {
            act[0] = 98;
            if (d == 0) ux++;
            else if (d == 1) uy--;
            else if (d == 2) ux--;
            else if (d == 3) uy++;
            act[1] = ux;
            act[2] = uy;
            act[3] = 0;
            act[4] = -1;
            return 1;
        }
        if (mode != 2) res = x012_ai_attack_from(unit, ux, uy, act, (s32)cost, attr, -1);
    }
    if (res != 1) {
        act[0] = 99;
        act[3] = 0;
        act[4] = -1;
    }
    return 1;
}

#if OPT_TURN_ORDER_STRIP
/* ---- OPT_TURN_ORDER_STRIP: the turn order strip of X007's free-look cursor (x007_map_look) ----------------------------
 * A window at the bottom of the screen (X003 export 3, kind 2: the battle windows' frame; its body two half-transparent
 * polygons instead of X003's shading, which darkens RGB sprites: turn_strip.h) with a
 * head-and-shoulders picture of each unit in this round's turn order (GS +44 from its start, the entries the battle loop
 * plays: not 60, the round's end, nor a unit down, on another front, with a skip count or slot flag 64), 13 at most, 23
 * pixels apart. The pictures are elements of the window (type 2, an image, as X016's map overview has them), which
 * X003 draws every frame; their texture (one 1ST texture slot, 24 x 18 a cell) is cut from each unit's first sprite
 * frame (the front pose), decompressed as X005 does, and drawn as the game draws its sprites (RGB, end codes on), so the
 * frame's end codes (0x7FFF) never show. The units that have acted this round are drawn at half brightness (VDP1's half
 * luminance), the unit whose turn it is gets the game's corner arrows (the texture at VDP1 0x0C700 the game draws on its
 * tile, here 26 x 25 round the cell), a unit selected (C on it, or stepped to with Z / X) X003's box as its box cursor
 * draws it (x003_box's three commands) in the free cursor's green 0xAE44. The strip keeps the selected unit (else the
 * turn unit) in the fourth cell, never scrolling past the round's end; a round shorter than 13 makes the window shorter,
 * centred. While a unit is selected the camera-mode button (GS +0x10A's mask, X) steps back instead: the mask is 0 for
 * X005's camera (x005_camera_update, which stayed the original's code in every packed build until 23 Nov 2026) until
 * the selection ends.
 * The head's place in the frame: round 6's rule, or the offsets table (data/turn_order_offsets.csv ->
 * turn_strip_offsets.h). X007 calls X039's helpers (x039_ts_show, x039_ts_select, x039_ts_step: decomp/s3/x039.c; here
 * until 23 Nov 2026, moved to give x012_ai_magic and x012_ai_wander their slots for the original's frames); these three
 * sit in the dead tails of X012's AI functions' slots (HELPER; X012 is in memory whenever the battle map runs, its end
 * too: the AI's code is there) */
#define TURN_STRIP_X012
#include "turn_strip.h"
#include "turn_strip_offsets.h"

#define x003_window_new     CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* export 3: a window (x, y, w, h, kind) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: an element (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (window, element, type) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a texture slot (0x280: none) */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), u32, (s32, s32, s32, s32, u32, s32))   /* (slot, w, h, shift, source,
                                                                      kind): its VDP1 address, 0 no room */
#define s1st_decompress2    CALLF(FN1ST(0x060130F0), s32, (u32, u32))     /* (source, destination): a sprite frame */
#define TS_UNIT_OBJ         ((u8 **)0x0605DCD0)    /* X007's units' objects by id */

/* turn_strip_offsets.h's exceptions (TS_EXCEPTIONS keys, then their values) as this function's own bytes, its result
 * their address: the hybrid linker has no data sections. In the dead tail of x012_ai_move_and_act's slot, after
 * x012_ts_head */
HELPER(0x0607AA40)
ORIG(0x0607AA40) const u32 *x012_ts_table(void)
{
#ifdef PLATFORM_PC
    /* the keys then the offset bytes (x0, top), from the same CSV (turn_strip_offsets.h's C initialisers) */
    static const struct { u32 k[TS_EXCEPTIONS]; u8 v[2 * TS_EXCEPTIONS]; } tab = { { TS_EXCEPTION_KEYS }, { TS_EXCEPTION_BYTES } };
    return tab.k;
#else
    const u32 *t;
    __asm__("mova 1f,%0\n\tbra 2f\n\tnop\n\t.align 2\n1:\n" TS_EXCEPTION_TABLE "\t.align 1\n2:" : "=z"(t));
    return t;
#endif
}

/* a cell's head (24 x 18 RGB at dst, VDP1 memory): the unit's first frame decompressed to 0x060B0000 (X005's scratch;
 * a compressed frame in low work RAM, as x005_instance_draw checks), its 18 x 17 head from (x0, top): the offsets
 * table's for a frame it lists (by a hash of its size and pixels), else round 6's rule: top the first row with a drawn
 * pixel (bit 15), x0 so that the 18 columns centre on the middle of the widest run of drawn pixels in each of the first
 * three rows, averaged (rounded half to even). Blank: no sprite object, a sprite turn_strip_offsets.h leaves blank, a
 * frame over 8 KB or with nothing drawn. In the dead tail of x012_ai_move_and_act's slot */
HELPER(0x0607A7D4)
__attribute__((optimize("no-bit-tests")))          /* (ts_blank: GCC's bit test needs libgcc's variable shift) */
ORIG(0x0607A7D4) void x012_ts_head(u16 *dst, s32 id)
{
    u8 *o = TS_UNIT_OBJ[id], *s;
    u16 *f = (u16 *)0x060B0000, *p;
    const u32 *t;
    u32 fr, key;
    s32 w, h, x, y, a, top, x0, n, sum, best, mid;
    for (x = 0; x < TS_BYTES / 2; x++)
        dst[x] = 0;
    if (!o || (o[92] & 15) != 1 || !(s = *(u8 **)(o + 88)) || !s[63] || ts_blank(*(s16 *)(s + 34)))
        return;
    fr = **(u32 **)(s + 48);
    w = *(s16 *)(s + 52);
    h = *(s16 *)(s + 54);
    if (fr - 0x210000 > 0xEFFFF || *(u16 *)fr || w * h > 0x1000)
        return;
    s1st_decompress2(fr, 0x060B0000);
    key = w << 8 | h;
    for (x = 0; x < w * h; x++)
        key = (key ^ f[x]) * 16777619;            /* FNV-1a's step, a pixel at a time */
    t = x012_ts_table();
    for (n = 0; n < TS_EXCEPTIONS && t[n] != key; n++);
    if (n < TS_EXCEPTIONS) {
        x0 = ((const u8 *)(t + TS_EXCEPTIONS))[2 * n];          /* (bytes: a shift would call libgcc) */
        top = ((const u8 *)(t + TS_EXCEPTIONS))[2 * n + 1];
    } else {
        for (top = 0, p = f; top < h; top++, p += w) {
            for (x = 0; x < w && !(p[x] & 0x8000); x++);
            if (x < w)
                break;
        }
        if (top == h)
            return;
        sum = n = 0;
        for (y = top; y < top + 3 && y < h; y++, p += w) {
            best = 0;
            for (x = 0; x < w;) {
                if (!(p[x] & 0x8000)) {
                    x++;
                    continue;
                }
                for (a = x; x < w && (p[x] & 0x8000); x++);
                if (x - a > best) {
                    best = x - a;
                    mid = a + x - 1;
                }
            }
            if (best) {
                sum += mid;
                n++;
            }
        }
        a = sum + 102 * n;                         /* (sum - 18 n) / 2n + 60: a positive quotient, a floor */
        x0 = s1st_div(a, 2 * n);
        a -= x0 * 2 * n;
        if (a > n || (a == n && (x0 & 1)))
            x0++;
        x0 -= 60;
    }
    for (y = 0; y < 17 && top + y < h; y++, dst += 24)
        for (x = 0, p = f + (top + y) * w + x0; x < 18; x++)
            if ((u32)(x0 + x) < (u32)w)
                dst[x] = p[x];
}

/* the strip opened: the round's list, the window (none for an empty round or with none free), the texture slot and the
 * elements. In the dead tail of x012_ai_heal's slot */
HELPER(0x0607B2D0)
ORIG(0x0607B2D0) void x012_ts_open(TS *t)
{
    s16 *e = (s16 *)(GS + 44);
    s32 k, id;
    u8 *r, *c;
    t->len = 0;
    t->cur = -1;
    for (k = 0; (id = e[k]) != -1 && t->len < 100; k++) {
        if (id == 60)
            continue;
        r = x002_record_stub(id);
        if (*(s16 *)(r + 0x82) <= 0 || r[0x98] != GS[0x101] || (s8)r[0xA5] || (x012_slot_flags((s16)id) & 64))
            continue;
        if (k == *(s16 *)(GS + 42))
            t->cur = t->len;
        t->id[t->len++] = id;
    }
    if ((u32)t->ref >= (u32)t->len)
        t->ref = t->cur < 0 ? 0 : t->cur;
    t->n = t->len < TS_CELLS ? t->len : TS_CELLS;
    t->first = -1;
    if (!t->n)
        return;
    k = 23 * t->n - 3;                             /* the inside's width (its frame 8 more each side) */
    t->win = x003_window_new((304 - k) / 2 + 8 + k / 2, TS_TOP + 8, k, 21, 2);   /* kind 2: the frame, no shading */
    if (!t->win)
        return;
    t->tex = s1st_handle_alloc();
    t->vram = t->tex == 0x280 ? 0 : s1st_handle_layout(t->tex, 24, 18 * t->n, 1, 0, 64);
    for (k = 0; k < TS_ELEMENTS; k++) {
        c = 0;
        if ((u32)(k - TS_HEAD) >= TS_CELLS || (k - TS_HEAD < t->n && t->vram))
            c = x003_cmd_new();
        t->el[k] = c;
        if (!c)
            continue;
        if ((u32)(k - TS_HEAD) < TS_CELLS) {       /* a cell: an image of the window */
            *(s16 *)(c + 8) = 23 * (k - TS_HEAD) + 13;
            *(s16 *)(c + 10) = 11;
            *(u32 *)(c + 12) = 0x10000;
            *(s16 *)(c + 16) = 2;
            *(s16 *)(c + 24) = ((t->vram - 0x25C00000) >> 3) + 108 * (k - TS_HEAD);
            *(u16 *)(c + 26) = 0x312;
            x003_cmd_link(t->win, c, 2);
            continue;
        }
        /* x003_box's half-transparent polygon (its shade, and the body's two), its polylines, the corner arrows (32 x 32
         * RGB, as the game draws them on the turn unit's tile) */
        *(s16 *)(c + 16) = k < TS_HEAD ? 4 : k < TS_ARROWS ? 5 : 2;
        *(s16 *)(c + 20) = k < TS_HEAD ? 0xEB : k < TS_ARROWS ? 0xE8 : 0x1428;
        *(u16 *)(c + 22) = !k ? 0xF39C : k < TS_HEAD ? *(u16 *)0x25F00E1A | 0x8000 : k < TS_ARROWS ? 0xAE44 : 0;
        *(s16 *)(c + 24) = 0x0C700 >> 3;
        *(u16 *)(c + 26) = 0x420;
        if ((u32)(k - TS_BODY) < 2)                /* the body: the window's inside (the frame round it) */
            ts_quad(c, (304 - 23 * t->n + 3) / 2 + 8, TS_TOP - 2, (304 - 23 * t->n + 3) / 2 + 23 * t->n + 4, TS_TOP + 18);
        x003_cmd_link(t->win, c, 3);
    }
}


#endif

#if OPT_MAGIC_RANGE_DISPLAY
/* ---- OPT_MAGIC_RANGE_DISPLAY: the spell ring of X007's free-cursor C display (decomp/include/magic_range.h) ------------
 * Five helpers in the dead tails of X012 functions' slots (HELPER; X012 is in memory whenever the battle map runs, and the
 * ring is only marked inside x007_map_look): x012_spell_ring (x007_map_look) with x012_ring_mark and x012_ring_colours mark
 * the ring and its glow colours; x012_ring_shade (X006's x006_ring_step, while it is shown and X012's code is still the code
 * that marked it: magic_range.h, "X012 in memory") with x012_ring_counts shade it. */
#define MAGIC_RANGE_X012
#include "magic_range.h"

s32 x012_ring_mark(s32 r, const u8 *range, const u16 *attr);
s32 x012_ring_counts(void);
void x012_ring_colours(void);

/* the C display's spell ring: x007_map_look calls it after x012_attack_overlay (export 7, whose only caller that display is),
 * so the range map holds the move range (1) and the weapon's reach (2). The unit's damage spells (x012_castable over every
 * kind: the levels its MP pays for, as the AI and the magic menu offer them; then spell row byte 1, the kind, 0) give the
 * farthest reach (x012_spell_reach's far), held to 3 (the diamonds stop there, as a weapon's reach does), marked by
 * x012_ring_mark. A unit with no weapon has x012_weapon_range's reach of 1, so its attack range shows and the ring goes
 * round it as for any unit; one with no damage spell (or silenced) gets no ring. The masks are set when a cell was marked
 * (else cleared: no ring), and MR_FRESH waits for map_look's refresh request (X006 export 6). In the dead tail of
 * x012_ai_attack_from's slot (its C 460 bytes of 828; free since TURN_ORDER_STRIP's x012_ts_select moved to X039), the
 * helper 200 bytes from 0x06077790, the host 628 (23 Nov 2026; before, x012_reinforcements' tail at 0x06076CCC, which
 * SCENARIO_BANKS' S2 round rules filled: 1,012 bytes of C there, so the host was kept original and the build refused) */
HELPER(0x06077790)
ORIG(0x06077790) void x012_spell_ring(s16 unit, const u8 *range, const u16 *attr)
{
    spell_t sp[24];
    s16 far, near;
    s32 best = 0, n, i;
    n = (s16)x012_castable(unit, 4, sp, 0);
    for (i = 0; i < n * 2; i += 2) {
        if (x002_spell_row_stub(sp[i])[1])
            continue;
        x012_spell_reach(sp[i], sp[i + 1], &far, &near);
        if (far > best)
            best = far;
    }
    if (!x012_ring_mark(best > (OPT_NEW_ATTACK_TARGETING ? 5 : 3) ? (OPT_NEW_ATTACK_TARGETING ? 5 : 3) : best, range, attr)) {
        MEM32(MR_MASKS) = 0;
        MEM32(MR_MASKS + 4) = 0;
    }
    MEM32(MR_STATE) = MR_FRESH;
}

/* the ring of reach r round every move cell into the bitmap (cleared first; the glow colours and the masks written): the
 * cells of the radius r diamond that x012_mark_shape would mark (on the map, with terrain: the attribute's low nibble, the
 * height, its high byte, within the square's difference) and that the range map leaves 0xFF (the attack reach wins where
 * both reach). The range map itself is not written (x012_collect, which x012_spell_mark uses, would clear it). Returns 1
 * when it marked a cell. In the dead tail of x012_ai_wander's slot (its C 868 bytes of 1,220; free since TURN_ORDER_STRIP's
 * x012_ts_step moved to X039), the helper 320 bytes from 0x06078660, wander 900 (23 Nov 2026; before, x012_list_spell_targets'
 * tail at 0x06072638: the helpers below 0x06078000, where X012's moved functions must go, left SCENARIO_BANKS with
 * WIDE_MONSTER_IDS or FIX_SLOWDOWN no room there. X012 is whole whenever the free cursor runs, which alone calls it) */
HELPER(0x06078660)
ORIG(0x06078660) s32 x012_ring_mark(s32 r, const u8 *range, const u16 *attr)
{
    u8 *bits = (u8 *)MR_BITS, *mask = (u8 *)MR_MASKS;
    s32 i, j, k, nx, ny, d, any = 0;
    const s8 *p;
    x012_ring_colours();
    for (i = 0; i < MR_BITS_SIZE / 4; i++)
        ((u32 *)bits)[i] = 0;
    MEM32(MR_MASKS) = 0x01020408;
    MEM32(MR_MASKS + 4) = 0x10204080;
    if (r)
        for (i = 0; i <= 0xFFF; i++) {                 /* each move cell (x, y) = (i & 63, i >> 6) */
            if (range[i] != 1)
                continue;
            p = DIAMOND(r);
            for (k = DIAMOND_N(r); k > 0; k--, p += 3) {
                nx = p[0] + (i & 63);
                ny = p[1] + ((u32)i >> 6);
                if ((u32)nx > 63 || (u32)ny > 63)
                    continue;
                j = ny * 64 + nx;
                if (!(attr[j] & 15))
                    continue;
                d = (attr[j] >> 8) - (attr[i] >> 8);
                if (d < 0)
                    d = -d;
                if (d > p[2] || range[j] != 0xFF)
                    continue;
                bits[j >> 3] |= mask[j & 7];
                any = 1;
            }
        }
    return any;
}

/* a tile's kind with the ring: a cell the range map leaves 0xFF with its bit set is kind 3; a 3 in the map itself (none is
 * ever written; the counts read the row past the map, the cost map's bytes) stays what the original makes of it, kind 1's
 * rule and not counted (4) */
#define MR_BIT(i)           (bits[(i) >> 3] & mask[(i) & 7])
#define MR_TILE(i)          (k0[i] == 0xFF ? (MR_BIT(i) ? MR_KIND : 0xFF) : k0[i] == MR_KIND ? 4 : k0[i])

/* x006_shade_tiles' step (0x0604898C) while the spell ring is shown: x006_map_colours calls it then instead of x006_shade_tiles
 * (the original's code or FIX_SLOWDOWN's), the original's steps with a third tile kind, 3: step 2 x012_ring_counts; step 1
 * (here) each tile's corners (counts c[0], c[1], c[66], c[65]) in its own kind's shades, so no tile is coloured in two: kind
 * 0xFF 5 + the count where above 0 (the fade, in the shades the point's flag picks: 6-9, 16-19 or 26-29), kind 3 20 + the
 * count (its tens dropped), kind 2 10 + the count (less 10 above 20), any other the count (less 20 above 20, 10 above 10).
 * Without a 3 about a tile, the original's result. A tile of kind 0xFF with no count at its corners is left alone (adding 0).
 * Returns 1. In the dead tail of x012_ai_magic's slot (its C 1,140 bytes of 1,552; free since TURN_ORDER_STRIP's x012_ts_show
 * moved to X039), the helper 368 bytes from 0x060793B0, magic 1,184 (23 Nov 2026; before, x012_deploy_monsters' tail at
 * 0x06075218, below 0x06078000 as x012_ring_mark's. X006 calls it only with MR_KEY equal, its first words and
 * x012_ring_counts' read where they are: an overlay at 0x06078000 or X022 there makes the key differ) */
HELPER(0x060793B0)
ORIG(0x060793B0) s32 x012_ring_shade(void)
{
    const u8 *k0 = *(const u8 **)0x060489E4, *bits = (const u8 *)MR_BITS, *mask = (const u8 *)MR_MASKS;
    s8 *c = *(s8 **)0x060489D8, *d = *(s8 **)0x06048970;
    s32 i, j, v, n, st = (s8)MEM8(0x0604898C);
    if (st == 2)
        return x012_ring_counts();
    if (st != 1)
        return 1;
    for (i = 0; i <= 0xFFF; i++, c++, d += 4) {
        if ((i & 63) == 0 && i)
            c++;                                       /* the row's 65th point */
        v = MR_TILE(i);
        if (v == 0xFF && !(c[0] | c[1] | c[66] | c[65]))
            continue;                                  /* far from any range tile (most of the map): nothing changes */
        for (j = 0; j <= 3; j++) {
            n = c[j < 2 ? j : 68 - j];
            if (v == 0xFF) {
                if (n > 0)
                    d[j] = 5;
            } else if (v == MR_KIND)
                d[j] = n > 20 ? 0 : n > 10 ? 10 : 20;
            else if (n > 20)
                d[j] = v == 2 ? -10 : -20;
            else if (n > 10 && v != 2)
                d[j] = -10;
            d[j] += n;
        }
    }
    return 1;
}

/* step 2: at each grid point (x + 1, z + 1) the tiles about it, (x, z), (x + 1, z), (x, z + 1) and (x + 1, z + 1), of kinds
 * 1-3 counted, 20 more with a 3 among them, else 10 more with a 2; as the original's (and FIX_SLOWDOWN's) the kinds are read
 * flat (x + 1 = 64 is the next row's first) with the row below the last, and the tiles of row 0, and of column 0 where it is
 * x, add nothing. Each row's tiles as classes (1 for kind 1, 9 for 2, 0x41 for 3, else 0: in a sum of four the count, the 2s
 * and the 3s keep to bits 0-2, 3-5 and 6-8), so a point is four bytes summed. Returns 1. In the dead tail of x012_ai_item's
 * slot (its C 804 bytes of 1,128) */
HELPER(0x06079848)
ORIG(0x06079848) s32 x012_ring_counts(void)
{
    const u8 *k0 = *(const u8 **)0x060489E4, *bits = (const u8 *)MR_BITS, *mask = (const u8 *)MR_MASKS;
    s8 *c = *(s8 **)0x060489D8;
    u32 *p = *(u32 **)0x06048970;
    u8 rows[2][68], *ra = rows[0], *rb = rows[1], *t;
    u32 i, x, z, v, s;
    for (i = 0; i <= 0xFFF; i++)
        p[i] = 0;
    for (i = 0; i <= 0x1080; i++)
        c[i] = 0;
    c += 66;
    for (z = 0; z <= 64; z++) {                        /* row z's classes into rb (row 0 and column 0 none) */
        for (x = 0, i = z * 64; x <= 64; x++, i++) {
            v = k0[i];
            rb[x] = !x || !z ? 0 : v == 1 ? 1 : v == 2 ? 9 : v == 0xFF && MR_BIT(i) ? 0x41 : 0;
        }
        if (z) {                                       /* the points of row z - 1's tiles' lower corners */
            for (x = 0; x <= 63; x++) {
                s = ra[x] + ra[x + 1] + rb[x] + rb[x + 1];
                *c++ = (s & 7) + (s & 0x1C0 ? 20 : s & 0x38 ? 10 : 0);
            }
            c++;                                       /* the row's 65th point */
        }
        t = ra;
        ra = rb;
        rb = t;
    }
    return 1;
}

/* the ring's glow colours (MR_RGB) at each pulse level w 0-15: each channel 16 + its peak offset (magic_range.h) x w / 15,
 * rounded, as COLOUR_BLIND_PALETTE's attack glow (x006_map_colours' CB_LEVEL; an offset of at most 15 needs no clamp). In
 * the dead tail of x012_ai_member_turn's slot (its C 432 bytes of 636; 0x06078A38 until 23 Nov 2026, when the member's magic
 * call at the original's depth made it longer) */
_Static_assert(MR_SPELL_R >= -15 && MR_SPELL_R <= 15 && MR_SPELL_G >= -15 && MR_SPELL_G <= 15 && MR_SPELL_B >= -15
               && MR_SPELL_B <= 15, "a ring glow offset beyond 15 would need a clamp");
#define MR_CHANNEL(P, W)    (16 + (((P) * (W) * 4369 + 32768) >> 16))
HELPER(0x06078A70)
ORIG(0x06078A70) void x012_ring_colours(void)
{
    s32 w;
    for (w = 0; w <= 15; w++)
        ((u16 *)MR_RGB)[w] = (MR_CHANNEL(MR_SPELL_B, w) << 10) | (MR_CHANNEL(MR_SPELL_G, w) << 5) | MR_CHANNEL(MR_SPELL_R, w);
}
#endif
