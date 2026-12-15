/* X033 (S3 V1.001, base 0x06078000, file 0x1DF, 23,656 bytes; one of the overlays at 0x06078000, loaded for Gabriel's
 * room (the new game) and the churches (classes) among others): X031's twin. The same 14 functions and the same data
 * as X031 (decomp/s3/x031.c, from which this file was made by scratch make_x033.py: every address inside the module
 * moved by 0x0002B83C), with 7 export slots (0x06078000 + 12 k): 0 the new game (0x0607807C), 1 a class set
 * (0x060785CC), 2 levels set (0x06078D90), 3 EXP checked (0x06078054), 4 the weapon skill (0x06078068), 5 a class's
 * bonuses (0x06078F20), 6 the earlier scenarios' members and flags (0x06078354). Code 0x06078054-0x06079020, then
 * the data: the weapon skills' thresholds (0x06079020), the class rows (0x06079030), the new game's force
 * (0x0607D4E6); after the file, the result blocks (0x0607DC68, 0x0607DC78, 0x0607DC80). The class rows and the
 * rules: x031.c. */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: BANK_ACTIVE (PD_START_PROMOTED) */
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC, the tier tests (the PC's 16-bit classes) */
#include "save_global.h"   /* OPT_SAVE_UNIFIED: SF3GLOBAL's options for a new campaign (stage i) */
#include "config_page.h"   /* OPT_CFG_START_*: the options a new game starts with (x033_new_game, x033_cfg_start) */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (the class rows' spells' high bytes, the record slots') */
#include "skill_state.h"   /* OPT_SKILL_TREE: sk_gained (+1 point a level through EXP) */
#include "rogan_joins.h"   /* OPT_ROGAN_JOINS: his record made for a Scenario 3 that carries a Scenario 2 save without him (RG2 B) */
#include "campsel.h"      /* OPT_CAMPAIGN_SELECT: CAMPSEL_CHOICE, the Synchronology or Scenario 2 chosen (x033_earlier_force) */
#if OPT_ROGAN_JOINS
#define x002_get_unit_record x002_record   /* (the names rogan_joins.h's macro uses in the scenes) */
#define x033_level_to        x033_set_level
#endif

#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* X002 export 11: a character's record */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_flag_set       CALLF(0x0602A09C, s32, (u32))          /* export 13 */
#define x002_flag_clear     CALLF(0x0602A0A8, s32, (u32))          /* export 14 */
#define x002_nibble_set     CALLF(0x0602A108, s32, (u32, u32))     /* export 22: a character's force nibble (4 x id) set */
#define x002_force_join     CALLF(0x0602A114, s32, (u32))          /* export 23 */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a character's current stats recomputed */
#define x002_item_row       CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's row */
#define x003_decode         CALLF(0x06036974, s32, (u32, u16 *))   /* X003 export 31: a message decoded into codes */
#define s1st_random         CALLF(FN1ST(0x060137BC), s32, (s32))          /* 0 .. n-1 */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define GS                  ((u8 *)MEM32(0x0602A054))
#define SKILL_STEPS         ((s32 *)0x06079020)    /* a weapon skill's points for its next level: 70, 150, 250, 9999 */
#define CLASS_ROWS          0x06079030             /* 123-byte rows (+0 the character, -1 ends; +1 the class) */
#define START_FORCE         0x0607D4E6             /* the new game's force: 32-byte entries (+0 the character, -1 ends) */
#define LEVEL_UP            ((s16 *)0x0607DC68)    /* a level gained: the level, the spell slot (-1), five gains */
#define SKILL_UP            ((s16 *)0x0607DC78)    /* a weapon skill gained: the type, its level, the skill */
#define PROMOTION           ((s16 *)0x0607DC80)    /* a class's bonuses: the level, -1, five gains */

/* OPT_FIX_GAROSH_GROWTH (options.h): Garosh's class 0x4C HP curve entry 6 (the level-30 value), 12 on the disc, becomes 121 (0x79):
 * row 0x24/0x4C of the class rows (CLASS_ROWS + 123 x 119 = 0x0607C95D; the row's +2 is its HP promotion bonus, the curve at +3..+9) + 8. Data, no function's text */
#if OPT_FIX_GAROSH_GROWTH
DATA_AT(0x0607C965) const u8 x033_garosh_hp30[1] = { 0x79 };
#endif

ORIG(0x06078054) u8 *x033_exp_check_(s32 c);
ORIG(0x06078068) s16 *x033_weapon_exp_(s32 c);
ORIG(0x0607807C) void x033_new_game(void);
ORIG(0x06078354) void x033_earlier_force(void);
ORIG(0x06078594) u8 *x033_class_row(s32 c, s32 cls);
ORIG(0x060785CC) s32 x033_set_class(s32 c, s32 cls);
ORIG(0x0607871C) s32 x033_growth_promoted(s32 lv, s32 cur, u8 *curve, s32 cap);
ORIG(0x06078874) s32 x033_growth(s32 lv, s32 cur, u8 *curve, s32 cap);
ORIG(0x060789BC) s16 *x033_level_up(s32 c);
ORIG(0x06078D2C) s16 *x033_exp_check(s32 c);
ORIG(0x06078D90) void x033_set_level(s32 c, s32 lv);
ORIG(0x06078DD8) s16 *x033_weapon_exp(s32 c);
ORIG(0x06078E0C) s16 *x033_weapon_skill(s32 c, s32 type);
ORIG(0x06078F20) s16 *x033_promotion(s32 c, s32 cls);

/* export 3: EXP checked (X031 export 0) */
ORIG(0x06078054) u8 *x033_exp_check_(s32 c)
{
    return (u8 *)x033_exp_check(c);
}

/* export 4: a weapon skill raised for the weapon (X031 export 1) */
ORIG(0x06078068) s16 *x033_weapon_exp_(s32 c)
{
    return x033_weapon_exp(c);
}

/* (CF1, 10 Dec 2026) a start value V into the event-flag field K of the options pages' new rows (config_page.h CFG_F_*: byte,
 * width, shift; the field holds V + 1, 0 the build's default) */
static inline __attribute__((always_inline)) void x033_cfg_start(u32 k, s32 v)
{
    u8 *b = CFG_FLAGS + (k >> 8);
    u32 w = k >> 4 & 15, sh = k & 15;
    *b = (u8)((*b & ~(((1u << w) - 1) << sh)) | ((u32)(v + 1) << sh));
}

/* export 0, a new game: the 60 characters' names (message 0x13A + c, 14 characters at most); the starting force
 * (each entry: +3 to the record's +15, the class (+1), +4 two words to +44, +8 four to +48, the level (+2), four
 * weapon types with their points (+16 {type, -, points}) at +98 {type, level 0, points}, each skill raised up to three
 * times, the stats recomputed and HP and MP full); the game state: 0xF331 at +0, gold 500, the button map, the
 * options, sound mode from the Saturn's setting (bit 0x200 of *(*0x06004F10 + 16): mono, sound command 0xF5, else
 * 0xF4); characters 7, 31, 32, 40 and 42 joined, 7 the leader */
ORIG(0x0607807C) void x033_new_game(void)
{
    u16 buf[16];
    u8 *r, *e;
    s32 i, k;
#if OPT_PD_START_PROMOTED
    u8 *p;
    s32 cls, lv;
#define START_CLASS cls
#define START_LEVEL lv
#else
#define START_CLASS CLS_START(e, START_FORCE)
#define START_LEVEL e[2]
#endif
    for (i = 0; i <= 59; i++) {
        r = x002_record(i);
        x003_decode(i + 0x13A, buf);
        for (k = 0; k <= 13; k++) {
            r[k] = buf[k];
            if (!buf[k])
                break;
        }
        r[14] = 0;
    }
    for (e = (u8 *)START_FORCE; (s8)e[0] != -1; e += 32) {
        r = x002_record((s8)e[0]);
        r[15] = e[3];
#if OPT_PD_START_PROMOTED
        lv = e[2];
        cls = CLS_START(e, START_FORCE);
        if (OPT_SCENARIO_BANKS && BANK_ACTIVE == BANK_PD) {
            /* the Premium Disc's new game: every row at the character's second promotion (the first class row of
             * the character at class 0x48 or more: the PD has one each, the default path) at level 10 */
            for (p = (u8 *)CLASS_ROWS; (s8)p[0] != -1; p += 123)
                if ((s8)p[0] == (s8)e[0] && p[1] >= 0x48) {
                    cls = CLS_ROW_CLS(p, CLASS_ROWS);
                    lv = 10;
                    break;
                }
        }
#endif
        x033_set_class((s8)e[0], START_CLASS);
        for (k = 0; k <= 1; k++)
            MEM16(r + 44 + k * 2) = MEM16(e + 4 + k * 2);
        for (k = 0; k <= 3; k++)
            MEM16(r + 48 + k * 2) = MEM16(e + 8 + k * 2);
        x033_set_level((s8)e[0], START_LEVEL);
        for (k = 0; k <= 3; k++) {
            r[98 + k * 4] = e[16 + k * 4];
            MEM16(r + 100 + k * 4) = MEM16(e + 18 + k * 4);
            r[99 + k * 4] = 0;
            x033_weapon_skill((s8)e[0], e[16 + k * 4]);
            x033_weapon_skill((s8)e[0], e[16 + k * 4]);
            x033_weapon_skill((s8)e[0], e[16 + k * 4]);
        }
        x002_recompute((s8)e[0]);
        MEM16(r + 0x82) = MEM16(r + 16);
        r[0x84] = r[18];
    }
    MEM32(GS) = 0xF331;
    MEM32(GS + 12) = 500;
    MEM32(GS + 4) = 0;
    MEM32(GS + 8) = 0;
    GS[0x102] = 3;
    GS[0x101] = 3;
    MEM16(GS + 0x104) = 0x600;
    MEM16(GS + 0x106) = 0x100;
    MEM16(GS + 0x108) = 0x400;
    MEM16(GS + 0x10A) = 64;
    MEM16(GS + 0x10C) = 32;
    MEM16(GS + 0x10E) = 16;
    MEM16(GS + 0x110) = 0x800;
    GS[0xFC] = OPT(CFG_START_MSG_SPEED);            /* (options.h CFG_START_*: the Config page's starting values; the defaults are the original's constants) */
    GS[0x11E] = 0;
    GS[0x11D] = OPT(CFG_START_BTL_GUIDE);
    GS[0xFB] = OPT(CFG_START_BTL_MSG);
    GS[0xFA] = OPT(CFG_START_SND_VOICE);
    GS[0x11B] = OPT(CFG_START_AUTO_ANGLE);
    if (!OPT(CFG_START_AUTO_ANGLE))
        x002_flag_set(0x125);                       /* (X018's rule: Auto Camera off sets flag 0x125; the original's 1 leaves it) */
    if (OPT(CFG_START_DIFFICULTY) & 1)
        x002_flag_set(OPT(FIX_DIFFICULTY_ORDER) ? 0x11D : 0x11C);   /* (X018's DIFF_BIT0 and DIFF_BIT1: the menu then shows the same choice) */
    if (OPT(CFG_START_DIFFICULTY) & 2)
        x002_flag_set(OPT(FIX_DIFFICULTY_ORDER) ? 0x11C : 0x11D);
    GS[0xF5] = OPT(SCENARIO_COLOURS) ? BANK_START_WIN(BANK_ACTIVE, COLOUR) : OPT(CFG_START_WIN_COLOUR);   /* (PWC1: the scenario's own start settings) */
    GS[0xF6] = OPT(SCENARIO_COLOURS) ? BANK_START_WIN(BANK_ACTIVE, BRIGHT) : OPT(CFG_START_WIN_BRIGHT);
    GS[0xF8] = OPT(CFG_START_MSG_SHADOW);
    GS[0xF9] = OPT(SCENARIO_COLOURS) ? BANK_START_WIN(BANK_ACTIVE, TRANS) : OPT(CFG_START_WIN_TRANS);
    GS[0x119] = -1;
    if (MEM32(MEM32(0x06004F10) + 16) & 0x200)
        GS[0xFD] = 0;
    else
        GS[0xFD] = 1;
    if (OPT(CFG_START_SND_CHANNEL))
        GS[0xFD] = OPT(CFG_START_SND_CHANNEL) - 1;  /* (0 the Saturn's own setting, else Mono 1, Stereo 2, Mute 3) */
    /* the pages' new rows hold value + 1 in their field, 0 the build's default (config_page.h): only a start other than the
     * default is written (a build with no choice keeps the cleared field, so this code is gone from it) */
    if (OPT(CFG_START_TEXT_PAUSE) != CFG_DEF_TEXT_PAUSE)
        GS[CFG_B_D] = (GS[CFG_B_D] & 0xF0) | (OPT(CFG_START_TEXT_PAUSE) + 1);
    if (OPT(CFG_START_BTL_SKIP) != CFG_DEF_BATTLE_SKIP)
        x033_cfg_start(CFG_F_BATTLE_SKIP, OPT(CFG_START_BTL_SKIP));
    if (OPT(CFG_START_SMART_TARGET) != CFG_DEF_SMART_TARGET)
        x033_cfg_start(CFG_F_SMART_TARGET, OPT(CFG_START_SMART_TARGET));
    if (OPT(CFG_START_AUTO_ZOOM) != CFG_DEF_AUTO_ZOOM)
        x033_cfg_start(CFG_F_AUTO_ZOOM, OPT(CFG_START_AUTO_ZOOM));
    if (OPT(CFG_START_AUTO_ORIENT) != CFG_DEF_ORIENTATE)
        x033_cfg_start(CFG_F_ORIENTATE, OPT(CFG_START_AUTO_ORIENT));
    if (OPT(CFG_START_SKY_TINT) != CFG_DEF_SKY_TINT)
        x033_cfg_start(CFG_F_SKY_TINT, OPT(CFG_START_SKY_TINT));
    if (OPT(CFG_START_TINT_STR) != CFG_DEF_STRENGTH)
        x033_cfg_start(CFG_F_STRENGTH, OPT(CFG_START_TINT_STR));
    if (OPT(CFG_START_SND_BATTLE) != CFG_DEF_SOUNDS)
        x033_cfg_start(CFG_F_BATTLE_SOUNDS, OPT(CFG_START_SND_BATTLE));
    if (OPT(CFG_START_SND_MENU) != CFG_DEF_SOUNDS)
        x033_cfg_start(CFG_F_MENU_SOUNDS, OPT(CFG_START_SND_MENU));
    if (OPT(CFG_START_SND_MAP) != CFG_DEF_SOUNDS)
        x033_cfg_start(CFG_F_MAP_SOUNDS, OPT(CFG_START_SND_MAP));
#if OPT_SAVE_UNIFIED
    if (MEM32(0x060C0100) == SG_X039_STUB)
        sg_apply();                     /* (stage i) SF3GLOBAL's options (X039), once x002_main has read the file (the
                                         * Sound only when the main menu set it); the hard-wired values above otherwise.
                                         * X039 isn't in at a boot's first new game (X001's, before x002_main) */
#endif
    s1st_sound(GS[0xFD] ? 0xF4 : 0xF5);
    x002_force_join(7);
    x002_force_join(31);
    x002_force_join(32);
    x002_force_join(40);
    x002_force_join(42);
    GS[0x100] = 7;
    MEM32(0x060214CC) = 0;
}

/* export 6: the earlier scenarios' members and flags for a game without them: flag 0x160 clear: characters 0-3,
 * 5, 8-10, 18 and 19 joined as scenario 1's (game state +0x102 1 meanwhile) and its flags; flag 0x161 clear: 20-23,
 * 27 and 29 as scenario 2's, 36 (flag 0x412 clear, then flag 0x8DA) or 37 (0x8DB), and its flags; +0x102 kept */
ORIG(0x06078354) void x033_earlier_force(void)
{
    u8 sc = GS[0x102];
    /* (15 Dec 2026, playtest P21 "HQ Chicken is there in both Medion and Synbios Saraband HQ"; round 105 P21b: "it should
     * only be in Scn2 if the event in Rhineside is completed where the chicken is given feed and follows Medion to HQ.")
     * the Synchronology (BANK_SYNC; S3's Gabriel's room calls this for it as for Scenario 3) plays Scenarios 1 and 2, so the
     * Chicken's three shared outcomes come from its play, not from here: 0x45E S1's Chicken fed on the train (X1GDI4; the HQs
     * show her), 0x463 S1's Large Egg bought (X1BAKAIN, the egg's only seller: set, the egg is gone and Penn cannot hatch),
     * 0x831 S2's Chicken fed in Rhineside (X1LINE). (15 Dec 2026, later) So do the other shared outcomes S1's or S2's own play sets
     * (data/sync/phase1_switches.json shared_flags; the scene that sets each is named at its call below): the owner's rule
     * (CAMPAIGN.md, 13 Oct 2026) "The campaign tracks event flags as one scenario ... what happened in S1 or S2 is simply true
     * later, with no save import", Synbios's story starting "with none". Preset, they were true from S1's first scene on: the
     * battles' own lines (X1BTL102's 0x9A2, X1BTL216's) never showed and later scenes read every outcome as happened.
     * Unchanged for the Synchronology: the clears, the joins (bank_new_game clears the nibbles at its S2 start) and
     * the flags not shared, which stay in S3's bank (0x46F: S2's Storich reads S1's own copy in the Synchronology, P21b A,
     * decomp/s2/scenes/x1st2old.c) */
    u8 sync = BANK_SYNC && OPT_CAMPAIGN_SELECT && OPT_SCENARIO_BANKS && MEM8(CAMPSEL_CHOICE) == CAMPSEL_ACT_SYNC;
    /* (15 Dec 2026, playtest P21, as above; parity with the original Scenario 2) the Campaign select's Scenario 2: S3's room
     * calls this where the S2 disc's room calls S2's own X033 export 6, which is the first block below only, with two
     * differences: character 19 (Fynnding) put in force 1's reserve (nibble 9) instead of joined (S2's battle list with him
     * as a guest fields him from there; in the active part he is listed but never placed: ENGINE_NOTES), and neither 0x45E
     * nor 0x52D. S2's own outcomes (the second block: members 20-29 and 36 or 37, 0x831 S2's Chicken in Medion's HQ,
     * 0x88A-0x88E, ...) come from play */
    u8 s2 = OPT_CAMPAIGN_SELECT && OPT_SCENARIO_BANKS && MEM8(CAMPSEL_CHOICE) == CAMPSEL_ACT_BANK + BANK_S2;
#if OPT_ROGAN_JOINS
    u8 carried = x002_flag(0x161);              /* (before the branches below: a Scenario 2 game was carried in) */
#endif
    if (!x002_flag(0x160)) {
        GS[0x102] = 1;
        x002_force_join(0);
        x002_force_join(1);
        x002_force_join(2);
        x002_force_join(3);
        x002_force_join(5);
        x002_force_join(8);
        x002_force_join(9);
        x002_force_join(10);
        x002_force_join(18);
        if (s2)
            x002_nibble_set(19 * 4, 1 | 8);     /* (S2's: group 1, the reserve) */
        else
            x002_force_join(19);
        if (!sync)
            x002_flag_set(0x412);               /* (S1 X1BTL102) */
        x002_flag_clear(0x405);
        if (!sync)
            x002_flag_set(0x420);               /* (S1 X1TWN08B / X1TWN108) */
        x002_flag_clear(0x421);
        x002_flag_clear(0x422);
        if (!sync) {
            x002_flag_set(0x423);               /* (S1 X1BTL108) */
            x002_flag_set(0x424);
            x002_flag_set(0x425);
            x002_flag_set(0x426);
            x002_flag_set(0x427);
            x002_flag_set(0x42A);               /* (S1 X1BTL115) */
            x002_flag_set(0x489);               /* (S1 X1BTL118) */
        }
        x002_flag_clear(0x518);
        if (!sync) {
            if (!s2)
                x002_flag_set(0x45E);
            x002_flag_set(0x463);
        }
        x002_flag_set(0x46F);
        x002_flag_clear(0x46D);
        if (!s2 && !sync)
            x002_flag_set(0x52D);               /* (S1 X1BTL127) */
    }
    if (!s2 && !x002_flag(0x161)) {
        GS[0x102] = 2;
        x002_force_join(20);
        x002_force_join(21);
        x002_force_join(22);
        x002_force_join(23);
        x002_force_join(27);
        x002_force_join(29);
        if (!sync && !x002_flag(0x412)) {       /* (the Synchronology: 37 and 0x8DB in S3's bank as before; S2's own X1SAR_C5 sets
                                                 * 0x8DA, a shared flag, or 0x8DB by S1's 0x412 in play) */
            x002_force_join(36);
            x002_flag_set(0x8DA);
        } else {
            x002_force_join(37);
            x002_flag_set(0x8DB);
        }
        x002_flag_clear(0x81B);
        if (!sync) {
            x002_flag_set(0x88A);               /* (S2 X1BTL216) */
            x002_flag_set(0x88B);
            x002_flag_set(0x88C);
            x002_flag_set(0x88D);
            x002_flag_set(0x88E);
            x002_flag_set(0x831);
        }
        x002_flag_set(0x841);
        x002_flag_set(0x8A4);
        x002_flag_clear(0x8A5);
        x002_flag_clear(0x8DD);
        x002_flag_clear(0x8DE);
        x002_flag_set(0x8E7);
        x002_flag_clear(0x8EA);
        x002_flag_clear(0x8FC);
        x002_flag_clear(0x8FD);
        x002_flag_clear(0x909);
        x002_flag_set(0x90A);
        x002_flag_set(0x90B);
        x002_flag_clear(0x90C);
        x002_flag_clear(0x946);
        x002_flag_clear(0x947);
        x002_flag_set(0x951);
    }
#if OPT_ROGAN_JOINS
    /* RG2 B (the owner, 10 Dec 2026): Scenario 3 started from a carried Scenario 2 game. A save made with the mod already holds
     * Rogan in his force (the nibble of character 41 = flags 0xA4-0xA7, set by su_carry): his record is kept as it is (the carry heals
     * characters 0-39 only, x002_carry_over's loop, and nothing here changes that). Otherwise, when that game shows he was saved
     * (event flag 0x518, S1's ship key, which the S2 departure scene tests) and he has not joined (flag 0xFBD clear): his record is
     * made as in the departure (ROGAN_BUILD_RECORD: a level-5 Commander by the game's own level-ups, the weapon skills, the gear of
     * data/rogan_joins.csv) and he joins Medion's force (group 2, as x002_force_join puts Scenario 2's members above) */
    if (sc == 3 && !(OPT_SCENARIO_BANKS && BANK_ACTIVE == BANK_PD) && carried && x002_flag(0x518) && !x002_flag(ROGAN_JOINED_FLAG)
        && !(x002_flag(0xA4) || x002_flag(0xA5) || x002_flag(0xA6) || x002_flag(0xA7))) {    /* (the Premium Disc has him of its own) */
        u8 *rr = x002_record(ROGAN_ID);
        (void)rr;
        ROGAN_BUILD_RECORD();
        GS[0x102] = 2;
        x002_force_join(ROGAN_ID);
        x002_flag_set(ROGAN_JOINED_FLAG);
    }
#endif
    GS[0x102] = sc;
}

/* a character's row for a class (0: none) */
ORIG(0x06078594) u8 *x033_class_row(s32 c, s32 cls)
{
    u8 *p;
    for (p = (u8 *)CLASS_ROWS; (s8)p[0] != -1; p += 123)
        if ((s8)p[0] == c && CLS_ROW_IS(p, CLASS_ROWS, cls))
            return p;
    return 0;
}

/* export 1: a character's class set from its row (none: -1): +120 the class, level (+19) and EXP (+0x95) 0,
 * +24 and +23 from the row if 0, +25..+35, +78..+97 from it, then level 1 gained (a new character, HP 0, gets the
 * row's first values; one with HP the class's bonuses: a promotion), HP and MP full: 0 */
ORIG(0x060785CC) s32 x033_set_class(s32 c, s32 cls)
{
    u8 *r = x002_record(c), *w = x033_class_row(c, cls);
    s32 k;
    if (!w)
        return -1;
    CLS_PUT(r, cls);
    r[19] = 0;
    r[0x95] = 0;
    if (!r[24])
        r[24] = w[90];
    if (!r[23])
        r[23] = w[91];
    r[25] = w[92];
    r[26] = w[93];
    r[27] = w[94];
    for (k = 0; k <= 7; k++)
        r[28 + k] = w[95 + k];
    r[78] = w[103];
    r[79] = w[104];
    r[81] = w[106];
    r[82] = w[107];
    r[83] = w[108];
    for (k = 0; k <= 5; k++)
        r[84 + k] = w[109 + k];
    for (k = 0; k <= 7; k++)
        r[90 + k] = w[115 + k];
    r[80] = w[105];
    x033_level_up(c);
    MEM16(r + 0x82) = MEM16(r + 16);
    r[0x84] = r[18];
    return 0;
}

/* a stat's gain at a promoted class's level lv from its curve (lv -1: the promotion's bonus, curve[0]; 0: the first
 * value, curve[1]; then the curve's steps per level over levels 1-4, 5-9, 10-14, 15-19, 20-29 and 30-99, in 1/256,
 * plus two random 0-127), no more than up to cap */
ORIG(0x0607871C) s32 x033_growth_promoted(s32 lv, s32 cur, u8 *curve, s32 cap)
{
    s32 d, g;
    if (lv == -1)
        g = curve[0];
    else if (!lv)
        g = curve[1];
    else {
        if (lv <= 4)
            d = (curve[2] - curve[1]) << 6;
        else if (lv <= 9)
            d = ((curve[3] - curve[2]) << 8) / 5;
        else if (lv <= 14)
            d = ((curve[4] - curve[3]) << 8) / 5;
        else if (lv <= 19)
            d = ((curve[5] - curve[4]) << 8) / 5;
        else if (lv <= 29)
            d = ((curve[6] - curve[5]) << 8) / 10;
        else
            d = ((curve[7] - curve[6]) << 8) / 69;
        g = d + s1st_random(0x80);
        g = (g + s1st_random(0x80)) / 256;
    }
    if (cur + g > cap)
        g = cap - cur;
    return g;
}

/* the same for an unpromoted class (levels 1-4, 5-9, 10-11, 12-13, 14-16, 17-29); past cap it answers the excess, cur
 * + gain - cap, instead of what's left (sic; an unpromoted class stops at level 20, well under the caps) */
ORIG(0x06078874) s32 x033_growth(s32 lv, s32 cur, u8 *curve, s32 cap)
{
    s32 d, g;
    if (lv == -1)
        g = curve[0];
    else if (!lv)
        g = curve[1];
    else {
        if (lv <= 4)
            d = (curve[2] - curve[1]) << 6;
        else if (lv <= 9)
            d = ((curve[3] - curve[2]) << 8) / 5;
        else if (lv <= 11)
            d = (curve[4] - curve[3]) << 7;
        else if (lv <= 13)
            d = (curve[5] - curve[4]) << 7;
        else if (lv <= 16)
            d = ((curve[6] - curve[5]) << 8) / 3;
        else
            d = ((curve[7] - curve[6]) << 8) / 13;
        g = d + s1st_random(0x80);
        g = (g + s1st_random(0x80)) / 256;
    }
    if (cur + g > cap) {
        /* option FIX_STAT_CAP: what is left, cap - cur, as the promoted rule above, so the stat ends at the cap. The
         * original's excess, cur + g - cap (the else), is added to the stat by the caller: it ends at 2 cur + g - cap,
         * a sharp drop from a stat near the cap (200 + 60 -> 210) or over it (249 + 10 -> 258) */
        if (OPT_FIX_STAT_CAP)
            g = cap - cur;
        else
            g = cur + g - cap;
    }
    return g;
}

/* a level gained (none past 20 for classes up to 31, past 99 for the rest: 0): +19 + 1; at level 1 the first values
 * (curve[1], or with HP already set the promotion's bonus added), else the gains for the old level (classes up to 31
 * the unpromoted rule); HP up to 999, the rest 250; then the first spell of the row's 12 the new level has reached
 * and the record lacks at that level (raised in its slot, or a free one of 3; none free: the next), one at most; the
 * stats recomputed (X002 export 36). The result block: the level, the spell's slot (-1 none), the five gains */
ORIG(0x060789BC) s16 *x033_level_up(s32 c)
{
    u8 *r = x002_record(c), *w, *s;
    s32 cls = CLS_REC(r), lv = r[19], i, k, lvl, sp, sl;
    s32 (*grow)(s32, s32, u8 *, s32);
    LEVEL_UP[0] = lv;
    LEVEL_UP[1] = -1;
    LEVEL_UP[2] = 0;
    LEVEL_UP[3] = 0;
    LEVEL_UP[4] = 0;
    LEVEL_UP[5] = 0;
    LEVEL_UP[6] = 0;
    if (CLS_LE31(cls) && lv > 19)
        return 0;
    if (lv > 98)
        return 0;
    r[19] = r[19] + 1;
    LEVEL_UP[0] = LEVEL_UP[0] + 1;
    w = x033_class_row(c, cls);
    if (!w)
        goto done;
    if (r[19] == 1) {
        if (!MEM16(r + 16)) {
            LEVEL_UP[2] = x033_growth_promoted(0, MEMS16(r + 16), w + 2, 999);
            MEM16(r + 16) = LEVEL_UP[2];
            LEVEL_UP[3] = x033_growth_promoted(0, r[18], w + 10, 250);
            r[18] = LEVEL_UP[3];
            LEVEL_UP[4] = x033_growth_promoted(0, r[20], w + 18, 250);
            r[20] = LEVEL_UP[4];
            LEVEL_UP[5] = x033_growth_promoted(0, r[21], w + 26, 250);
            r[21] = LEVEL_UP[5];
            LEVEL_UP[6] = x033_growth_promoted(0, r[22], w + 34, 250);
            r[22] = LEVEL_UP[6];
            goto spells;
        }
        lv = -1;
        grow = x033_growth_promoted;
    } else if (CLS_GT31(cls))
        grow = x033_growth_promoted;
    else
        grow = x033_growth;
    LEVEL_UP[2] = grow(lv, MEMS16(r + 16), w + 2, 999);
    MEM16(r + 16) = MEM16(r + 16) + LEVEL_UP[2];
    LEVEL_UP[3] = grow(lv, r[18], w + 10, 250);
    r[18] = r[18] + LEVEL_UP[3];
    LEVEL_UP[4] = grow(lv, r[20], w + 18, 250);
    r[20] = r[20] + LEVEL_UP[4];
    LEVEL_UP[5] = grow(lv, r[21], w + 26, 250);
    r[21] = r[21] + LEVEL_UP[5];
    LEVEL_UP[6] = grow(lv, r[22], w + 34, 250);
    r[22] = r[22] + LEVEL_UP[6];
spells:
    s = w + 42;
    for (i = 0; i <= 11; i++) {
        lvl = (s8)*s++;
        sp = (s8)*s++;
        sl = (s8)*s++;
#ifdef PLATFORM_PC
        /* OPT_WIDE_SPELLS: the row's spell byte as an unsigned id with its high byte (SPELL_PL_CLASS, the row's number * 16 + i) */
        if (OPT(WIDE_SPELLS)) sp = pc_spell_get(SPELL_PL_CLASS, (u32)(w - (u8 *)CLASS_ROWS) / 123 * 16 + i, s - 2);
#endif
        if (!lvl || lvl > r[19])
            continue;
        if ((SPELL_UGETI(r, 36) == sp && r[37] >= sl) || (SPELL_UGETI(r, 38) == sp && r[39] >= sl) || (SPELL_UGETI(r, 40) == sp && r[41] >= sl))
            continue;
        for (k = 0; k <= 2; k++)
            if (SPELL_UGETI(r, 36 + k * 2) == sp)
                break;
        if (k > 2) {
            for (k = 0; k <= 2; k++)
                if (!SPELL_UGETI(r, 36 + k * 2))
                    break;
            if (k == 3)
                continue;
        } else if (r[37 + k * 2] >= sl)
            continue;
        SPELL_UPUT(&r[36 + k * 2], sp);
        r[37 + k * 2] = sl;
        LEVEL_UP[1] = k;
        break;
    }
done:
    x002_recompute(c);
    return LEVEL_UP;
}

/* X031 export 0 (here through export 3): EXP (+0x95) past 99 gives a level (export: the result block) and leaves 7/10 of what is past 100; at the
 * cap it stays at 99 */
ORIG(0x06078D2C) s16 *x033_exp_check(s32 c)
{
    u8 *e = x002_record(c) + 0x95;
    s16 *u = 0;
    if (*e > 99) {
        u = x033_level_up(c);
        if (u) {
            *e = (u8)(*e - 100) * 7 / 10;
#if OPT_SKILL_TREE
            sk_gained(c, e - 0x95);                 /* 1 skill point (skill_state.h) */
#endif
        } else
            *e = 99;
    }
    return u;
}

/* export 2: levels gained from the record's level up to lv, then the stats recomputed */
ORIG(0x06078D90) void x033_set_level(s32 c, s32 lv)
{
    s32 n = x002_record(c)[19];
    for (; n < lv; n++)
        x033_level_up(c);
    x002_recompute(c);
}

/* X031 export 1 (here through export 4): a weapon skill raised for the type of the item at +44 (the weapon) */
ORIG(0x06078DD8) s16 *x033_weapon_exp(s32 c)
{
    u8 *r = x002_record(c);
    return x033_weapon_skill(c, x002_item_row(MEMS16(r + 44))[2]);
}

/* a weapon type's skill (one of the four +98 {type, level, points}) raised a level if its points reach the level's
 * step (70, 150, 250, 9999): the class row's skill for that type and level to the record's +56 + 3 x the row's type
 * slot + level - 1, the stats recomputed; the result block (type, level, skill), or 0 */
ORIG(0x06078E0C) s16 *x033_weapon_skill(s32 c, s32 type)
{
    u8 *r = x002_record(c), *p, *w;
    s32 k, j, v = 0, n;
    for (k = 0, p = r + 98; k <= 3; k++, p += 4)
        if (p[0] == type)
            break;
    if (k == 4)
        return 0;
    if ((u16)MEM16(p + 2) < SKILL_STEPS[p[1]])
        return 0;
    p[1] = p[1] + 1;
    w = x033_class_row(c, CLS_REC(r));
    if (!w)
        return 0;
    for (j = 0; j <= 3; j++)
        if (w[115 + j] == type) {
            v = w[77 + j * 3 + p[1]];
            break;
        }
    if (j == 4)
        return 0;
    n = j * 3 + p[1] - 1;
    r[56 + n] = w[78 + n];                         /* the low byte (a character's high bits are data: SPEC_CHAR_HI) */
    SKILL_UP[0] = type;
    SKILL_UP[1] = p[1];
#if OPT_EXTENDED_SPECIALS
    SKILL_UP[2] = SPEC_CLASS(c, n, v);              /* the special learnt, its full id (registry_specials.h) */
#else
    SKILL_UP[2] = v;
#endif
    x002_recompute(c);
    return SKILL_UP;
}

/* export 5: what a class would add (its promotion bonuses, up to the caps): the result block (the level, -1,
 * the five), zeros when it is the record's class or the character has no row for it */
ORIG(0x06078F20) s16 *x033_promotion(s32 c, s32 cls)
{
    u8 *r = x002_record(c), *w;
    PROMOTION[0] = r[19];
    PROMOTION[1] = -1;
    PROMOTION[2] = 0;
    PROMOTION[3] = 0;
    PROMOTION[4] = 0;
    PROMOTION[5] = 0;
    PROMOTION[6] = 0;
    if (CLS_REC(r) == cls)
        return PROMOTION;
    w = x033_class_row(c, cls);
    if (!w)
        return PROMOTION;
    PROMOTION[2] = x033_growth_promoted(-1, MEMS16(r + 16), w + 2, 999);
    PROMOTION[3] = x033_growth_promoted(-1, r[18], w + 10, 250);
    PROMOTION[4] = x033_growth_promoted(-1, r[20], w + 18, 250);
    PROMOTION[5] = x033_growth_promoted(-1, r[21], w + 26, 250);
    PROMOTION[6] = x033_growth_promoted(-1, r[22], w + 34, 250);
    return PROMOTION;
}
