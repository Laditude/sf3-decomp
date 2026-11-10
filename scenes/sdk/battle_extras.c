/* A battle's extras, from the battle editor: monsters with their own stats, the light and the weather.
 * tools/scenes/build_scenes.py (battle_code) compiles this with extras_gen.h, which holds the disc's addresses (EX_*,
 * tools/editor/original.py EXTRAS_AT) and the battle's settings, and calls it from the battle's header slots:
 *   slot 0 (the scene set up: at its start and again after each combat scene)  ex_scene_start: light, weather, tint;
 *   slot 27 (after deployment)                                                  ex_units: the units' own stats;
 *   slots 6 and 8 (before each unit's turn, after its action; after the story's ex_turn: those of units placed since;
 *   events there too)
 *   slots 9, 10, 11 (victory, defeat, retreat)                                  ex_end: the tint taken off.
 * The engine calls are X002's exports 11 (a unit's record) and 12 (a flag), X006's light-table tint and Gouraud
 * build, 1ST's fade, jobs and SGL's sprite list; docs/BATTLE_EDITOR_ORIGINAL.md "Light, weather, a unit's stats". */
#include "sf3.h"
#include "extras_gen.h"

#define EX_REC(u)        (((u8 *(*)(s32))(EX_X002 + 12 * 11))(u))

/* ---- the units' own stats ----------------------------------------------------------------------------------------
 * Each entry: the unit, the monster its slot places (the record must hold it), the level (0: its own) and what the
 * editor's numbers add to the monster's own (HP, MP, attack, defence, agility, move, luck): base and current alike,
 * as if the monster's row held them (so worn items and the harder difficulties work on them as on any other). A
 * record is changed once: EX_MARK at +0x0E (padding after the name, which X012 0x0607534C clears when it makes a
 * monster's record) marks it, and it is kept with the record in a battle save. Units placed later (reinforcements)
 * are done before the next turn. */
#if EX_NSTATS
typedef struct { u8 unit, monster, level, pad; s16 d[7]; } ExStat;
static const ExStat ex_stat[EX_NSTATS] = { EX_STATS };
#define EX_MARK 0xA5

static s32 ex_clamp(s32 v, s32 lo, s32 hi) { return v < lo ? lo : v > hi ? hi : v; }

static void ex_units(void)
{
    s32 k, j;
    for (k = 0; k < EX_NSTATS; k++) {
        const ExStat *e = &ex_stat[k];
        u8 *r = EX_REC(e->unit);
        s32 hp, top;
        if (!r || r[0x0E] == EX_MARK || r[0x78] != e->monster || !r[0x98]) continue;
        r[0x0E] = EX_MARK;
        if (e->level) r[0x13] = e->level;
        if (e->d[0]) {                                   /* max HP (+0x10) and HP (+0x82), 1-999 */
            top = ex_clamp(*(s16 *)(r + 0x10) + e->d[0], 1, 999);
            hp = *(s16 *)(r + 0x82);
            if (hp > 0) *(s16 *)(r + 0x82) = (s16)ex_clamp(hp + e->d[0], 1, top);
            *(s16 *)(r + 0x10) = (s16)top;
        }
        if (e->d[1]) {                                   /* max MP (+0x12) and MP (+0x84) */
            top = ex_clamp(r[0x12] + e->d[1], 0, 250);
            r[0x84] = (u8)ex_clamp(r[0x84] + e->d[1], 0, top);
            r[0x12] = (u8)top;
        }
        for (j = 0; j < 5; j++)                          /* attack .. luck: base +0x14.., current +0x85.. */
            if (e->d[2 + j]) {
                s32 hi = j == 3 ? 15 : 250;
                r[0x14 + j] = (u8)ex_clamp(r[0x14 + j] + e->d[2 + j], 0, hi);
                r[0x85 + j] = (u8)ex_clamp(r[0x85 + j] + e->d[2 + j], 0, hi);
            }
    }
}
#endif

/* ---- the screen's tint: the colour 1ST fades in to (as X022 72 sets it), which every fade-in after a combat scene
 * goes back to. A cutscene sets it to black (X022 export 1), and a battle's first fade-in doesn't go through it, so
 * the frame job (below) puts it back whenever no cutscene runs (flag 0x116) and goes to it from the plain colour.
 * Taken off when the battle ends (and the job stops keeping it), or the next scene would keep it */
#if EX_SCREEN
#define EX_FADE_TARGET   ((volatile s16 *)(EX_FADE_BASE - 0x1A))
#define EX_FADE_LEN      (*(volatile u16 *)(EX_FADE_BASE - 0x0C))
#define EX_FADE_SEQ      (*(volatile u32 *)(EX_FADE_BASE - 0x08))
static s32 ex_ended;
static void ex_tint_set(void)
{
    volatile s16 *base = (volatile s16 *)EX_FADE_BASE;
    base[0] = EX_SCREEN_R; base[1] = EX_SCREEN_G; base[2] = EX_SCREEN_B;
}
static void ex_tint_keep(void)
{
    volatile s16 *t = EX_FADE_TARGET;
    s16 c[3];
    if (ex_ended || ((s32 (*)(s32))(EX_X002 + 12 * 12))(0x116)) return;
    ex_tint_set();
    /* the screen at the plain colour with no fade running: after a cutscene, and on S2 at each turn's start (its engine
     * sets (0, 0, 0) outright there; Beetle, 10 Nov 2026): back to the tint in 2 frames. Other colours the game sets
     * (the dimming before a combat scene, black, white, a story's own) are left as they are */
    if (EX_FADE_LEN || EX_FADE_SEQ || t[0] || t[1] || t[2]) return;
    c[0] = c[1] = c[2] = 999;                          /* to the base colour */
    ((void (*)(u32, s32, s16 *))EX_FADE_START)(115, 2, c);
}
#endif

/* ---- the map's light: its 32-colour table (scaled by EX_LEVEL, 16.16, then tinted by X006's export, which uploads
 * it), the light's two angles (about x, about y), then the map's Gouraud colours built again from them (X006 export
 * 11). X006 sets the table and angles up from the map whenever the field starts, so this runs each time after */
#if EX_LIGHT
static void ex_light(void)
{
    u16 *t = (u16 *)EX_LIGHT_TAB;
    s32 i, c, r, g, b;
#if EX_LEVEL != 0x10000
    for (i = 0; i < 32; i++) {
        c = t[i];
        r = ((c & 31) * EX_LEVEL) >> 16; g = (((c >> 5) & 31) * EX_LEVEL) >> 16; b = (((c >> 10) & 31) * EX_LEVEL) >> 16;
        t[i] = (u16)((c & 0x8000) | (r > 31 ? 31 : r) | (g > 31 ? 31 : g) << 5 | (b > 31 ? 31 : b) << 10);
    }
#endif
    ((void (*)(s32, s32, s32))(EX_X006 + 12 * EX_X006_TINT))(EX_TINT_R, EX_TINT_G, EX_TINT_B);
#ifdef EX_ANGLE_X
    ((volatile s16 *)EX_LIGHT_ANG)[0] = EX_ANGLE_X;
    ((volatile s16 *)EX_LIGHT_ANG)[1] = EX_ANGLE_Y;
#endif
    ((void (*)(void))(EX_X006 + 12 * 11))();
}
#endif

/* ---- the frame job (1ST's frame jobs; cleared before each combat scene and scene change, so slot 0 adds it again):
 * the tint kept, and the weather: drops or flakes across the screen and putting them in SGL's sprite list just in front of the map
 * and its units, behind the windows (X003 draws those at *EX_NEAR + 0x20000): rain as lines (1 rain, 3 a storm:
 * more, faster, now and then a flash), snow (2) as small squares drifting */
#if EX_WEATHER || EX_SCREEN
#if EX_WEATHER
#define EX_N        (EX_WEATHER == 3 ? 100 : EX_WEATHER == 2 ? 72 : 64)
static s16 ex_p[EX_N][3];                              /* x, y (screen, centred), speed */
static u32 ex_seed = 0x2545F491;
static s32 ex_flash;
static s32 ex_rand(s32 n) { ex_seed = ex_seed * 1103515245u + 12345u; return (s32)((ex_seed >> 16) & 0x7FFF) % n; }

static void ex_drop_new(s16 *p, s32 top)
{
    p[0] = (s16)(ex_rand(380) - 190);
    p[1] = (s16)(top ? -130 - ex_rand(40) : ex_rand(250) - 130);
    p[2] = (s16)(EX_WEATHER == 2 ? 1 + ex_rand(2) : EX_WEATHER == 3 ? 11 + ex_rand(5) : 7 + ex_rand(4));
}

#endif
static void ex_job(void)
{
#if EX_WEATHER
    u16 c[16];
    s32 k, z = *(volatile s32 *)EX_NEAR + 0x40000;
    static u32 tick;
    tick++;
    for (k = 0; k < 16; k++) c[k] = 0;
    for (k = 0; k < EX_N; k++) {
        s16 *p = ex_p[k];
        p[1] += p[2];
        if (EX_WEATHER == 2) { if (!((tick + k) & 3)) p[0] += ((tick >> 5) + k) & 1 ? 1 : -1; }
        else p[0] -= p[2] >> 2;
        if (p[1] > 124 || p[0] < -200) ex_drop_new(p, 1);
        if (p[1] < -122) continue;
        if (EX_WEATHER == 2) {                         /* a flake: a 2 x 2 polygon */
            c[0] = 4; c[2] = 0xE8; c[3] = 0xFFFF;
            c[6] = c[12] = p[0]; c[8] = c[10] = p[0] + 1 + (k & 1);
            c[7] = c[9] = p[1]; c[11] = c[13] = p[1] + 1 + (k & 1);
        } else {                                       /* a drop: a half-transparent line */
            c[0] = 6; c[2] = 0xEB; c[3] = EX_WEATHER == 3 ? 0xEB5A : 0xF35A;
            c[6] = p[0]; c[7] = p[1];
            c[8] = p[0] - (p[2] >> 2) - 1; c[9] = p[1] + p[2] + 4;
        }
        ((void (*)(u16 *, s32))EX_SPRITE)(c, z);
    }
#if EX_WEATHER == 3
    {                                                  /* a flash: white for a few frames, then back, only while the
                                                        * screen shows its base colour and no other fade runs */
        volatile s16 *base = (volatile s16 *)EX_FADE_BASE, *target = (volatile s16 *)(EX_FADE_BASE - 0x1A);
        s32 idle = !*(volatile u16 *)(EX_FADE_BASE - 0x0C) && !*(volatile u32 *)(EX_FADE_BASE - 0x08);
        s16 w[3];
        if (ex_flash) {
            if (--ex_flash == 0 && target[0] == 110 && target[1] == 110 && target[2] == 110) {
                w[0] = w[1] = w[2] = 999;
                ((void (*)(u32, s32, s16 *))EX_FADE_START)(115, 12, w);
            }
        } else if (!ex_rand(400) && idle && target[0] == base[0] && target[1] == base[1] && target[2] == base[2]) {
            w[0] = w[1] = w[2] = 110;
            ((void (*)(u32, s32, s16 *))EX_FADE_START)(115, 2, w);
            ex_flash = 5;
        }
    }
#endif
#endif
#if EX_SCREEN
#if EX_WEATHER == 3
    if (!ex_flash)
#endif
        ex_tint_keep();
#endif
}
#endif

/* ---- what the glue calls ------------------------------------------------------------------------------------------ */
void ex_scene_start(void)
{
#if EX_LIGHT
    ex_light();
#endif
#if EX_SCREEN
    if (!ex_ended) ex_tint_set();                     /* the fade-in that follows goes to it */
#endif
#if EX_WEATHER
    {
        s32 k;
        for (k = 0; k < EX_N; k++) ex_drop_new(ex_p[k], 0);
        ex_flash = 0;
    }
#endif
#if EX_WEATHER || EX_SCREEN
    ((s32 (*)(u32, s32))EX_TASK_ADD)((u32)ex_job, 0x100);
#endif
}

void ex_after_deploy(void)
{
#if EX_NSTATS
    ex_units();
#endif
}

void ex_turn(void)
{
#if EX_NSTATS
    ex_units();
#endif
}

void ex_end(void)
{
#if EX_SCREEN
    volatile s16 *base = (volatile s16 *)EX_FADE_BASE;
    ex_ended = 1;
    base[0] = base[1] = base[2] = 0;
#endif
}
