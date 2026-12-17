/* Chant, Antidote (EFFECT.BIN block 0; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the usual
 * start (ef_start), a glow round the near side (fx_glow_draw2) in a red-to-white ramp, its colours cycling once the
 * circle is complete; the light at 0.5 grey, the zoom to 70 degrees, a grey ramp (ef_ramps_fn); the camera fitted
 * round both sides at a y angle turning by 0x100 a frame once the zoom is done. Once the circle is complete: the
 * scene's light circling the target's centre up and down (40 out), and a spiral stair (9 rows of 2 points, radius 20
 * and 24, 22.5 degrees and 40 up a row; 8 quads of the strips' textures) drawn 10 times about the y axis, flattened
 * to 0.2, turning. The strips' colours: violet-white, variant 3 (ef_variant) the second half yellow-white. */
#include "effect.h"

typedef struct {
    u8 started;                     /* 0x0604C198: the start ran (once only) */
    s32 fit_t;                      /* the main task's frames */
    s16 yaw;                        /* the fit's y angle (the camera's at first, then turning) */
    u8 yaw_set;
    s32 orbit_t;                    /* the scene's light circling (+2 a frame) */
    s32 spin_t;                     /* the stair's turn (frames once the circle is complete) */
} E00Vars;
#define E00V            ((E00Vars *)0x0604C198)

#define E00_JOB_GRID    0x0604C054                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E00_JOB_TEX     0x0604C07C                  /* its texture (34; +48 its VDP1 address) */
#define E00_STRIP_JOB   0x0604C0BC                  /* the strips' texture (34; +48 its VDP1 address) */
#define E00_STRIP_ATTR  ((EfAttr *)0x0604C0F8)      /* 8 attributes: the strips' handles */
#define E00_STRIP_K     ((s32 *)0x0604C158)         /* 16 factors (16.16) */
#define E00_HOOK        ((u16 *)0x0604C69C)         /* the glow's hook command (VDP1) */
#define E00_RAND_A      ((s16 *)0x0604C6DC)         /* 10 random words (x 2), set once; nothing reads them */
#define E00_RAND_B      ((s16 *)0x0604C6F4)         /* (10 more) */
#define E00_GLOW_PAL    ((u16 *)0x0604D00C)         /* the glow's colours (CRAM 0x200) */
#define E00_PAL         ((u16 *)0x0604D10C)         /* the strips' colours (CRAM 0x100) */
#define E00_STRIP_TBL   ((s16 (*)[2])0x0604D20C)    /* the factors x 1/8, in the first words */
#define E00_GLOW_TEX    (*(u16 *)0x0604D290)        /* the glow's texture handle (fx_glow2_tex) */
#define E00_OBJ         ((EfObj *)0x0604D2A0)       /* the stair: 18 points, 8 quads */
#define E00_ATTR        ((EfAttr *)0x0604D2C0)      /* 8 */
#define E00_POLY        ((EfPoly *)0x0604D320)      /* 8 */
#define E00_BRIGHT      ((u16 *)0x0604D3C0)         /* per colour: i << 8 | i where bright, else 0 */
#define E00_PTS         ((s32 (*)[3])0x0604D5E0)    /* 9 rows x 2 points */

#define E00_TARGET(m)   ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */

/* the glow's set-up (fx_glow_init_ice's with other colours): the hook command (a 320 x 240 polygon), the glow's
 * texture (224 x 64) and its DSP jobs (the colour cycle with variant 4), 128 colours from the middle out (k): red
 * (k - 64)/2, green k - 96, blue 2(k - 96) (each 0-31, x 3/4) to CRAM 0x200 */
ORIG(0x0604B1BC) void e00_glow_init(void)
{
    u16 *c = E00_HOOK;
    s32 i, k, r, g, b;
    c[0] = 4;
    c[1] = 0;
    c[2] = 0x6C0;
    c[3] = 0;
    c[4] = 0;
    c[5] = 0;
    c[14] = -1;
    c[6] = WIDE_FX_X0;
    c[7] = -120;
    c[8] = WIDE_FX_X1;
    c[9] = -120;
    c[10] = WIDE_FX_X1;
    c[11] = 119;
    c[12] = WIDE_FX_X0;
    c[13] = 119;
    s1st_hook_set((u32)c);
    E00_GLOW_TEX = ef_handle_new();
    F32(E00_JOB_TEX, 48) = s1st_tex_set(E00_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E00_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E00_JOB_TEX, ef_variant == 4 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        g = k > 96 ? k - 96 : 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        b = (k - 96) * 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        r = (k - 64) / 2;
        if (r < 0)
            r = 0;
        if (r > 31)
            r = 31;
        E00_GLOW_PAL[i] = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (r * 3 / 4 & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E00_GLOW_PAL, 0x200, 0x80);
}

/* the strips' colours (variant not 3): 128 to CRAM 0x100, from the middle out (k), violet-white (k/2 in red and blue,
 * green k/8, from k 48 6 + 3/2 of the rest); and which are bright: the first half all but black, the second where
 * the brightness (fx_lum) is over 0x3333 */
ORIG(0x0604B5C4) void e00_pal_init(void)
{
    s32 i, k, g, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        c = (k / 2 & 31) << 10 | (g & 31) << 5 | (k / 2 & 31) | 0x8000;
        E00_PAL[i] = c;
        if (i <= 63)
            E00_BRIGHT[i] = c == 0x8000 ? 0 : i << 8 | i;
        else
            E00_BRIGHT[i] = fx_lum(c) > 0x3333 ? i << 8 | i : 0;
    }
    s1st_cram_queue((u32)E00_PAL, 0x100, 0x80);
}

/* the strips' colours, variant 3: as e00_pal_init, but the second half yellow-white (k/2 in blue and green, red as
 * green above) and bright over 0x4CCC */
ORIG(0x0604B720) void e00_pal_init3(void)
{
    s32 i, k, g, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        if (i <= 63) {
            c = (k / 2 & 31) << 10 | (g & 31) << 5 | (k / 2 & 31) | 0x8000;
            E00_PAL[i] = c;
            E00_BRIGHT[i] = c == 0x8000 ? 0 : i << 8 | i;
        } else {
            c = (k / 2 & 31) << 10 | (k / 2 & 31) << 5 | (g & 31) | 0x8000;
            E00_PAL[i] = c;
            E00_BRIGHT[i] = fx_lum(c) > 0x4CCC ? i << 8 | i : 0;
        }
    }
    s1st_cram_queue((u32)E00_PAL, 0x100, 0x80);
}

/* the strips' set-up (fx_strips_init's kin): 16 factors x 1/8 into a table, the colours (by the variant), the
 * strips' texture (32 x 64) and its DSP job (ticked once), 8 handles of 8-row strips of it into the attributes */
ORIG(0x0604B87C) void e00_strips_init(void)
{
    s32 i, h, k;
    for (i = 0; i <= 15; i++)
        E00_STRIP_TBL[i][0] = sgl_mulfx(0x1FFF, E00_STRIP_K[i]);
    if (ef_variant == 3)
        e00_pal_init3();
    else
        e00_pal_init();
    h = ef_handle_new();
    F32(E00_STRIP_JOB, 48) = s1st_tex_set(h, 32, 64, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, E00_STRIP_JOB, 0, 0));
    for (i = 0; i <= 7; i++) {
        k = ef_handle_new();
        ef_tex_part(k, h, i * 8, 8, 2);
        E00_STRIP_ATTR[i].tex = k;
    }
}

/* a colour ramp (for ef_ramps_fn): grey k (the original tests k's low bit, both ways the same) */
ORIG(0x0604B96C) s32 e00_ramp(s32 k)
{
    k &= 31;
    return k << 10 | k << 5 | k | 0x8000;
}

/* the effect's start (stub 0; once): ef_start with X014's effect code, the glow, the stair's 8 quads (2i, 2i + 1,
 * 2i + 3, 2i + 2) and object, the strips, the quads' attributes (the strips' textures, order 71), its 9 x 2 points
 * (row i at 22.5 i degrees, radius 20 and 24, y 15 - 40 i); the light at 0.5, the zoom to 70 degrees, the grey ramp.
 * 0; -1 if it ran already */
ORIG(0x0604B9B0) s32 e00_start(void)
{
    E00Vars *e = E00V;
    s32 i, j, v, r, y0, a;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (e->started)
        return -1;
    e->started = 1;
    ef_start(EF_CODE);
    e00_glow_init();
    for (i = 0, q = E00_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E00_OBJ;
    o->pts = (u32)E00_PTS;
    o->npts = 18;
    o->polys = (u32)E00_POLY;
    o->npolys = 8;
    o->attrs = (u32)E00_ATTR;
    e00_strips_init();
    for (i = 0, t = E00_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E00_STRIP_ATTR[i].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, y0 = 0, a = 0; i <= 8; i++, y0 -= 0x280000, a += 0x1000)
        for (j = 0; j <= 1; j++) {
            r = 0x140000 + j * 0x40000;
            E00_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E00_PTS[2 * i + j][1] = y0 + 0xF0000;
            E00_PTS[2 * i + j][2] = sgl_mulfx(sgl_sin((s16)a), r);
        }
    ef_light_set(0x8000, 0x8000, 0x8000);
    ef_zoom_to(70);
    ef_ramps_fn(e00_ramp);
    return 0;
}

/* the frame task: the glow; the camera fitted round both sides at a y angle (the camera's at first) turning by 0x100
 * a frame once the zoom is done. Once the circle is complete: the scene's light circling up and down, 40 out, round
 * the target's centre (ef_mid; its +12 point) with a shown target, else round the near side's position (ef_centre;
 * its +0 point); ef_mid the far point (else ef_centre); the view; with the scene shown (its +47 clear) the stair
 * drawn 10 times about the y axis (36 degrees apart, turning by -0x550 a frame), flattened to 0.2 */
ORIG(0x0604BB84) void e00_main_task(void)
{
    E00Vars *e = E00V;
    u8 *m;
    s32 i, a;
    fx_glow_draw2();
    F8(EF_SCENE, 28) = 1;
    x014_fit_clear();
    ef_fit_both();
    if (!e->yaw_set) {
        e->yaw_set = 1;
        e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    e->fit_t++;
    x014_fit_angles(0, e->yaw);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x4CCC, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        e->yaw += 0x100;
    }
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    m = EF_SIDE1;
    a = (s16)(e->orbit_t << 12);
    if (E00_TARGET(m)) {
        F32(EF_SCENE, 12) = ef_mid[0] + sgl_mulfx(sgl_sin(a), 0);
        F32(EF_SCENE, 16) = ef_mid[1] + sgl_mulfx(sgl_sin(a), 0x280000);
        F32(EF_SCENE, 20) = ef_mid[2] + sgl_mulfx(sgl_cos(a), 0x280000);
        F8(EF_SCENE, 25) = 1;
    } else {
        F32(EF_SCENE, 0) = ef_centre[0] + sgl_mulfx(sgl_sin(a), 0);
        F32(EF_SCENE, 4) = ef_centre[1] + sgl_mulfx(sgl_sin(a), 0x280000);
        F32(EF_SCENE, 8) = ef_centre[2] + sgl_mulfx(sgl_cos(a), 0x280000);
        F8(EF_SCENE, 24) = 1;
    }
    e->orbit_t += 2;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    m = EF_SIDE1;
    if (E00_TARGET(m))
        ef_far_point(ef_mid);
    else {
        ef_mid[0] = ef_centre[0];
        ef_mid[1] = ef_centre[1];
        ef_mid[2] = ef_centre[2];
    }
    ef_view(1, 1);
    if (!F8(EF_SCENE, 47)) {
        if (!e->spin_t)
            for (i = 0; i <= 9; i++) {
                E00_RAND_A[i] = sgl_rand16() * 2;
                E00_RAND_B[i] = sgl_rand16() * 2;
            }
        for (i = 0; i <= 9; i++) {
            s1st_15620();
            sgl_rot_y((s16)(-e->spin_t * 0x550 + (i << 16) / 10));
            sgl_matrix_scale(0x10000, 0x3333, 0x10000);
            sgl_cmd_queue_obj((u32)E00_OBJ);
            s1st_15650();
        }
        e->spin_t++;
    }
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): ef_end_fade (the circle's fade, not ef_end_fade2: this block's end calls 0x0604A114); 0 */
ORIG(0x0604BED0) s32 e00_end(void)
{
    ef_end_fade();
    return 0;
}
