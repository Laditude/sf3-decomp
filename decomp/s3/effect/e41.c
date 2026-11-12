/* The specials' effect type 25 (EFFECT.BIN block 41, 3 specials: ef_variant 1 Rune Magic, 2 Dominion Ray and Ninth
 * Gate; no spell uses it; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): rings of light pillars.
 * The start (no magic circle) waits for the near side's hit (ef_hit_wait), sets X014's 0x0609D36A to 0x261, builds a
 * pillar (9 rows of 2 points, 4.0 wide, y 0 to -305.0; 8 quads of the strips' textures, fx_strips_init2,
 * in the block's own colours: violet-white, the second half yellow-white), the light at 0.5, the zoom to 70 degrees,
 * a grey ramp (fx_ramp_white). Each frame:
 * - at each hit event of the near side (+0xEE) its +0xF1 counted up and a ring started (8 at most at once): each ring
 *   lives 29 frames, drawn as 10 pillars about the y axis (36 degrees apart, all turning by 0x850 a frame of a ring
 *   drawn), 2.0 further out each frame, their heights at random 0.2 to 0.325 every frame (while the scene's +47 is
 *   clear);
 * - the scene's light circling up and down, 40 out, round the target's centre (ef_mid; its +12 point) with a shown
 *   target, else round the near side's position (ef_centre; its +0 point), as block 0's;
 * - Dominion Ray and Ninth Gate (2): from the cast's moment (+0xEA) to the hit (+0xEE) a gate: 10 pillars 10 times
 *   as wide (full height), on a circle of radius the sides' distance + 200.0 round (0, 20.0, distance / 2) in a
 *   second ef_view's frame (at the target, facing the centre: halfway between them), turning by 0x100 a frame.
 * The end (stub 2) is fx_end_fade2 (ef_end_fade2). */
#include "effect.h"

typedef struct {
    u8 started;                     /* 0x0604BB20: the start ran (once only) */
    s32 orbit_t;                    /* 0x0604BB24: the scene's light circling (+2 a frame) */
    s32 spin_t;                     /* 0x0604BB28: the rings' turn (+1 for each ring drawn) */
    u8 gate;                        /* 0x0604BB2C: the gate shown (variant 2) */
    s32 gate_r;                     /* 0x0604BB30: 200.0 (its initial value; nothing writes it) */
    s32 gate_t;                     /* 0x0604BB34: the gate's frames (its turn) */
} E41Vars;
#define E41V            ((E41Vars *)0x0604BB20)

#define E41_RAND_A      ((s16 *)0x0604C028)         /* 10 random words (x 2), set once; nothing reads them */
#define E41_RAND_B      ((s16 *)0x0604C040)         /* (10 more) */
#define E41_PAL         ((u16 *)0x0604C058)         /* the strips' colours (CRAM 0x100) */
#define E41_RING        ((s32 *)0x0604C198)         /* 8 rings: their frames (-1: none) */
#define E41_OBJ         ((EfObj *)0x0604C200)       /* the pillar: 18 points, 8 quads */
#define E41_ATTR        ((EfAttr *)0x0604C220)      /* 8 */
#define E41_POLY        ((EfPoly *)0x0604C280)      /* 8 */
#define E41_BRIGHT      ((u16 *)0x0604C320)         /* per colour: i << 8 | i but black, else 0 (nothing reads it) */
#define E41_PTS         ((s32 (*)[3])0x0604C520)    /* 9 rows x 2 points */

#define E41_TARGET(m)   ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */

/* the strips' colours (fx_pal_cyan's kin, called from fx_strips_init2): 128 to CRAM 0x100, from the middle out (k, at
 * most 63); g k/8, from k 48 6 + 3/2 of the rest, h k/2: the first half violet (h, g, h in blue, green, red), the
 * second yellow (g, h, h); and which are bright: all but black (i << 8 | i) */
ORIG(0x0604B0AC) void e41_pal(void)
{
    s32 i, k, g, h, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = (k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8) & 31;
        h = k / 2 & 31;
        c = (i <= 63 ? h << 10 | g << 5 | h : g << 10 | h << 5 | h) | 0x8000;
        E41_PAL[i] = c;
        E41_BRIGHT[i] = c == 0x8000 ? 0 : i << 8 | i;
    }
    s1st_cram_queue((u32)E41_PAL, 0x100, 0x80);
}

/* the effect's start (stub 0; once): ef_hit_wait with X014's effect code, X014's 0x0609D36A = 0x261, the rings
 * cleared, the pillar's 8 quads (2i, 2i + 1, 2i + 3, 2i + 2) and object, the strips, the quads' attributes (the
 * strips' textures, order 71), its 9 x 2 points (x -2.0 and 2.0, y 15 - 40 i but 0 above 0, z 0); the light at 0.5,
 * the zoom to 70 degrees, the grey ramp. 0; -1 if it ran already */
ORIG(0x0604B2F0) s32 e41_start(void)
{
    E41Vars *e = E41V;
    s32 i, j, v, y, y0;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (e->started)
        return -1;
    e->started = 1;
    ef_hit_wait(EF_CODE);
    EF_VAR126 = 0x261;
    for (i = 0; i <= 7; i++)
        E41_RING[i] = -1;
    for (i = 0, q = E41_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E41_OBJ;
    o->pts = (u32)E41_PTS;
    o->npts = 18;
    o->polys = (u32)E41_POLY;
    o->npolys = 8;
    o->attrs = (u32)E41_ATTR;
    fx_strips_init2();
    for (i = 0, t = E41_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = fx_strip_attr2[i].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, y0 = 0; i <= 8; i++, y0 -= 0x280000)
        for (j = 0; j <= 1; j++) {
            E41_PTS[2 * i + j][0] = -0x20000 + j * 0x40000;
            y = y0 + 0xF0000;
            E41_PTS[2 * i + j][1] = y > 0 ? 0 : y;
            E41_PTS[2 * i + j][2] = 0;
        }
    ef_light_set(0x8000, 0x8000, 0x8000);
    ef_zoom_to(70);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
    ef_ramps_fn(fx_ramp_white);
    return 0;
}

/* the frame task (above): the rings started and aged, the scene's light, the view (ef_view at the target, turned
 * towards the centre), the rings drawn, variant 2's gate */
ORIG(0x0604B48C) void e41_main_task(void)
{
    E41Vars *e = E41V;
    u8 *m;
    s32 i, j, a, d, z;
    m = EF_SIDE0;
    if (F8(m, 0xEE)) {
        F8(m, 0xF1)++;
        for (i = 0; i <= 7; i++)
            if (E41_RING[i] == -1)
                break;
        if (i != 8)
            E41_RING[i] = 0;
    }
    for (i = 0; i <= 7; i++) {
        if (E41_RING[i] >= 0)
            E41_RING[i]++;
        if (E41_RING[i] == 30)
            E41_RING[i] = -1;
    }
    m = EF_SIDE1;
    if (E41_TARGET(m)) {
        a = (s16)(e->orbit_t << 12);
        F32(EF_SCENE, 12) = ef_mid[0] + sgl_mulfx(sgl_sin(a), 0);
        a = (s16)(e->orbit_t << 12);
        F32(EF_SCENE, 16) = ef_mid[1] + sgl_mulfx(sgl_sin(a), 0x280000);
        a = (s16)(e->orbit_t << 12);
        F32(EF_SCENE, 20) = ef_mid[2] + sgl_mulfx(sgl_cos(a), 0x280000);
        F8(EF_SCENE, 25) = 1;
    } else {
        a = (s16)(e->orbit_t << 12);
        F32(EF_SCENE, 0) = ef_centre[0] + sgl_mulfx(sgl_sin(a), 0);
        a = (s16)(e->orbit_t << 12);
        F32(EF_SCENE, 4) = ef_centre[1] + sgl_mulfx(sgl_sin(a), 0x280000);
        a = (s16)(e->orbit_t << 12);
        F32(EF_SCENE, 8) = ef_centre[2] + sgl_mulfx(sgl_cos(a), 0x280000);
        F8(EF_SCENE, 24) = 1;
    }
    e->orbit_t += 2;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    m = EF_SIDE1;
    if (E41_TARGET(m))
        ef_far_point(ef_mid);
    else {
        ef_mid[0] = ef_centre[0];
        ef_mid[1] = ef_centre[1];
        ef_mid[2] = ef_centre[2];
    }
    ef_view(1, 1);
    for (i = 0; i <= 7; i++) {
        if (E41_RING[i] == -1 || F8(EF_SCENE, 47))
            continue;
        if (!e->spin_t)
            for (j = 0; j <= 9; j++) {
                E41_RAND_A[j] = sgl_rand16() * 2;
                E41_RAND_B[j] = sgl_rand16() * 2;
            }
        for (j = 0; j <= 9; j++) {
            s1st_15620();
            sgl_rot_y((s16)(e->spin_t * 0x850 + (j << 16) / 10));
            sgl_translate(E41_RING[i] << 17, 0, 0);
            sgl_matrix_scale(0x10000, sgl_rand16() / 8 + 0x3333, 0x10000);
            sgl_cmd_queue_obj((u32)E41_OBJ);
            s1st_15650();
        }
        e->spin_t++;
    }
    if (ef_variant == 2) {
        if (F8(EF_SIDE0, 0xEA))
            e->gate = 1;
        if (F8(EF_SIDE0, 0xEE))
            e->gate = 0;
        if (e->gate) {
            e->gate_t++;
            d = ef_view(1, 1);
            sgl_translate(0, 0x140000, d / 2);
            z = d + e->gate_r;
            for (j = 0; j <= 9; j++) {
                s1st_15620();
                sgl_rot_y((s16)((e->gate_t << 8) + (j << 16) / 10));
                sgl_translate(0, 0, z);
                sgl_matrix_scale(0xA0000, 0x10000, 0x10000);
                sgl_cmd_queue_obj((u32)E41_OBJ);
                s1st_15650();
            }
            s1st_15650();
        }
    }
    s1st_15650();
    s1st_15650();
}
