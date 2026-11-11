/* Scene functions two battle files share (batch scn_05: X1BTL313-318's pairs; tools/decomp/scenes.py): a turn hook
 * that only asks the join question (X1BTL314/399), the scene set-up of X1BTL314 and X1SIGERU (map header, scenery
 * table, object lists, scenery tags, light, a palette tint), a hidden-object stop (X1BTL316/323), and X1BTL316 and
 * X1BTL96's swaying light with their set-up (the lists of front 4 without the map hooks). */
#include "scene.h"

#define S05_GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +0x101 the front */
#define s05_cos                 CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's slCos (16.16) */
#define s05_mulfx               CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* SGL's slMulFX */
#define s05_light_vector        CALLF(0x06043E44, void, (s32, s32, s32))   /* X006 export 27 */
#define s05_set_hooks           CALLF(0x06043D24, void, (const void *))    /* X006 export 3: the map's hooks */
#define S05_FRONT_ALT           4                                      /* the front with its own object lists */

LIBSYM(X1BTL314, 0x060626AC) extern s32 sc_join_ask(s32 who);
LIBSYM(X1BTL314, 0x0605FDDC) extern void sc_mobjs_init(void);
LIBSYM(X1BTL314, 0x0605FE5C) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL314, 0x06060514) extern void sc_palette_shift(s32 dr, s32 dg, s32 db);
LIBSYM(X1BTL314, 0x06060680) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL314, 0x06060F64) extern void sc_light_fetch(void);
LIBSYM(X1BTL314, 0x06062D60) extern SceneList sc_scene_lists[];        /* the scene's object lists */
LIBSYM(X1BTL314, 0x06065400) extern s16 sc_scenery_main_count;
LIBSYM(X1BTL314, 0x06065404) extern u8 *sc_scenery_main;              /* the scenery records where X006 reads them */
LIBSYM(X1BTL314, 0x06065408) extern u8 *sc_map_header;                /* the map's header (MPD), *(*0x00290000) */
LIBSYM(X1BTL316, 0x06060598) extern void sc_mobjs_init(void);
LIBSYM(X1BTL316, 0x06060618) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL316, 0x06060AF4) extern u32 sc_obj_stop_at(s32 id, s32 x, s32 z);
LIBSYM(X1BTL316, 0x06060E5C) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL316, 0x06066060) extern s16 sc_scenery_main_count;
LIBSYM(X1BTL316, 0x06066850) extern u8 *sc_scenery_main;
LIBSYM(X1BTL316, 0x06066854) extern u8 *sc_map_header;
LIBSYM(X1BTL316, 0x06063694) extern SceneList sc_scene_lists_316[];    /* the object lists, and front 4's */
LIBSYM(X1BTL316, 0x060636F8) extern SceneList sc_scene_lists_316f4[];
LIBSYM(X1BTL316, 0x060639B4) extern s16 sc_sway_t;                     /* the light's sway: frame count */
LIBSYM(X1BTL316, 0x060639B8) extern s32 sc_sway_vz;                    /*   and its vector's drifting parts */
LIBSYM(X1BTL316, 0x060639BC) extern s32 sc_sway_vx;
LIBSYM(X1BTL316, 0x060639C0) extern const u8 sc_map_hooks_316[];      /* the map's hooks (X006 3) */
LIBSYM(X1BTL316, 0x06065FE4) extern s32 sc_sway_h;                     /* the sway's height (16.16) */

/* a turn hook: the join question only */
LIB(X1BTL314, 0x0605E8F0) s32 sc_turn_join(s32 who)
{
    sc_join_ask(who);
    return 0;
}

/* the scene set up: the map's header and the scenery table X006 reads (the copy at 0x060A0000 when the header has
 * bit 1 and not bit 7, else the MPD's in place), the model objects, the object lists, the scenery tags, the light,
 * the palette tinted (0, 2, 1) */
LIB(X1BTL314, 0x060603A4) void sc_setup_314(void)
{
    u8 *h = *(u8 **)MEM32(0x00290000);
    s16 *count;
    u8 b;

    sc_map_header = h;
    b = *h;
    if ((b & 2) && !(b & 0x80)) {
        sc_scenery_main = (u8 *)0x060A000C;
        count = (s16 *)0x060A0008;
    } else {
        sc_scenery_main = (u8 *)0x0029210C;
        count = (s16 *)0x00292108;
    }
    sc_scenery_main_count = *count;
    sc_mobjs_init();
    sc_lists_start(sc_scene_lists);
    sc_scenery_tags((s8)MEMS16(MEM32(sc_map_header + 12) + 12));
    sc_light_fetch();
    sc_palette_shift(0, 2, 1);
}

/* unless flag 0x302: scene object -2 stopped far off the map (hidden) */
LIB(X1BTL316, 0x0605E69C) void sc_hide_obj2(void)
{
    if (!x002_flag_test(0x302))
        sc_obj_stop_at(-2, 0x10000000, 0x10000000);
}

/* a task: the light's height sways on a 90-frame cosine (1.5 x (1 + cos)), its vector set from the map's light
 * height (header +78) and two parts that drift (reset past 0x75300000) */
LIB(X1BTL316, 0x06060B60) void sc_light_sway(void)
{
    s16 t = sc_sway_t;
    s32 h, vz, vx;

    sc_sway_t = t + 1;
    h = s05_mulfx(0x18000, s05_cos((s16)((s16)(t % 90) * 0x2D8)) + 0x10000);
    sc_sway_h = h;
    s05_light_vector(sc_sway_vx, ((*(s16 *)(sc_map_header + 78) + 6) << 16) - h / 2, sc_sway_vz);
    vz = sc_sway_vz + (s16)0xF334;
    sc_sway_vz = vz;
    vx = sc_sway_vx + 0x147A;
    sc_sway_vx = vx;
    if (vz > 0x75300000)
        sc_sway_vz = 0;
    if (vx > 0x75300000)
        sc_sway_vx = 0;
}

/* the scene set up: the map's header and scenery table (as sc_setup_314), the model objects, the object lists
 * (front 4's own, else the others and the map's hooks), the scenery tags */
LIB(X1BTL316, 0x06060C34) void sc_setup_316(void)
{
    u8 *h = *(u8 **)MEM32(0x00290000);
    s16 *count;
    u8 b;

    sc_map_header = h;
    b = *h;
    if ((b & 2) && !(b & 0x80)) {
        sc_scenery_main = (u8 *)0x060A000C;
        count = (s16 *)0x060A0008;
    } else {
        sc_scenery_main = (u8 *)0x0029210C;
        count = (s16 *)0x00292108;
    }
    sc_scenery_main_count = *count;
    sc_mobjs_init();
    if (S05_GS[0x101] == S05_FRONT_ALT)
        sc_lists_start(sc_scene_lists_316f4);
    else {
        sc_lists_start(sc_scene_lists_316);
        s05_set_hooks(sc_map_hooks_316);
    }
    sc_scenery_tags((s8)MEMS16(MEM32(sc_map_header + 12) + 12));
}
