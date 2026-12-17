/* Heal, Aura, Blessing (EFFECT.BIN block 32; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the
 * magic circle and the usual start (ef_start), a glow round the near side (blue; golden for the holy variants), the
 * scene's light circling the target, ten beams of light turning round the target and flickering in length, and
 * then either sparkles rising round it (variant 2 up: 32 a frame, more with the variant) or, for the holy variants
 * (variant 5 up, played as variant - 4), a stack of four rings of light rising (variant 4: drifting up) and, with
 * holy variant 4, the target's model swaying and breathing. Variant: ef_variant (the level + 1). */
#include "effect.h"

typedef struct {
    s32 ring_t;                     /* 0x0604C658: the rings' rise */
    s8 started;                     /* the start ran (once only) */
    s32 fit_t;                      /* the main task's frames */
    s16 yaw;                        /* the fit's y angle (the camera's at first, then turning) */
    s8 yaw_set;
    s32 light_a;                    /* the scene light's angle round the target */
    s32 beam_t;                     /* the beams' turn */
    s32 spark_t;                    /* the sparkles' rise */
    s32 sway_t;                     /* the target's sway */
} E32Vars;
#define E32V            ((E32Vars *)0x0604C658)

#define E32_HOLY        (*(u8 *)0x0604C510)         /* the holy variants (5 up, played as variant - 4) */
#define E32_JOB_GRID    0x0604C514                  /* DSP job records: the glow's grid (17) */
#define E32_JOB_GLOW    0x0604C53C                  /* the glow's texture (34; +48 its VDP1 address) */
#define E32_STRIP_TEX4  (*(u16 *)0x0604C5EA)        /* fx_strip_attr[4].tex */
#define E32_STRIP_ATTR  ((EfAttr *)0x0604C5B8)      /* fx_strips_init's attributes (8): the strips' handles */
#define E32_RAND_A      ((s16 *)0x0604CBA8)         /* random words x 2 (10 each; nothing reads them) */
#define E32_RAND_B      ((s16 *)0x0604CBC0)
#define E32_HOOK        ((u16 *)0x0604CB68)         /* the glow's hook command (VDP1) */
#define E32_GLOW_PAL    ((u16 *)0x0604D4D8)         /* the glow's 128 colours (CRAM 0x200) */
#define E32_PAL         ((u16 *)0x0604D5D8)         /* 128 colours (CRAM 0x100) */
#define E32_GLOW_TEX    (*(u16 *)0x0604D760)        /* the glow's texture handle (fx_glow_draw2's) */
#define E32_SPARK_OBJ   ((EfObj *)0x0604D770)       /* a quad of the strips' texture */
#define E32_BEAM_OBJ    ((EfObj *)0x0604D790)       /* a beam: 8 quads up a 9 x 2 strip */
#define E32_RING_OBJ    ((EfObj *)0x0604D7B0)       /* a ring: 32 quads, radius 18 to 22 */
#define E32_RING_PTS    ((s32 (*)[3])0x0604D7D0)    /* 33 inner, 33 outer */
#define E32_SPARK_ATTR  ((EfAttr *)0x0604DAF0)
#define E32_BEAM_ATTR   ((EfAttr *)0x0604DB00)
#define E32_BEAM_POLY   ((EfPoly *)0x0604DB60)
#define E32_PAL_IX      ((u16 *)0x0604DC00)         /* the colours' indices (i in both bytes; 0 for the dark) */
#define E32_SPARK_PTS   ((s32 (*)[3])0x0604DE00)
#define E32_RING_POLY   ((EfPoly *)0x0604DE30)
#define E32_STRIP_TEX   (*(u16 *)0x0604E0B0)        /* the strips' texture handle */
#define E32_SPARK_POLY  ((EfPoly *)0x0604E0C0)
#define E32_RING_ATTR   ((EfAttr *)0x0604E0E0)
#define E32_BEAM_PTS    ((s32 (*)[3])0x0604E260)

/* x / 10 as SHC divides by a constant (a multiply-high: GCC would call libgcc) */
#define E32_DIV10(x)    (((s32)(((long long)(x) * (s32)0x66666667) >> 32) >> 2) - ((x) >> 31))

/* the glow's set-up: as fx_glow_init_ice (the 16 x 16 grid job fx_dsp_grid16b), its colours (a ramp from the middle
 * out) blue (k - 64)/2, green 2(k - 96), red k - 96; holy: red and green k - 70, blue k - 96; each x 3/4 */
ORIG(0x0604B1C4) void e32_glow_init(void)
{
    u16 *c = E32_HOOK;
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
    E32_GLOW_TEX = ef_handle_new();
    F32(E32_JOB_GLOW, 48) = s1st_tex_set(E32_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E32_JOB_GRID, (u32)fx_dsp_grid16b, 1);
    s1st_dsp_job_chain(34, E32_JOB_GLOW, ef_variant == 4 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        if (E32_HOLY) {
            r = k - 70;
            if (r < 0)
                r = 0;
            else if (r > 31)
                r = 31;
            g = k - 70;
            if (g < 0)
                g = 0;
            else if (g > 31)
                g = 31;
            b = k > 96 ? k - 96 : 0;
            if (b < 0)
                b = 0;
            if (b > 31)
                b = 31;
        } else {
            r = k > 96 ? k - 96 : 0;
            if (r < 0)
                r = 0;
            if (r > 31)
                r = 31;
            g = (k - 96) * 2;
            if (g < 0)
                g = 0;
            else if (g > 31)
                g = 31;
            b = (k - 64) / 2;
            if (b < 0)
                b = 0;
            else if (b > 31)
                b = 31;
        }
        E32_GLOW_PAL[i] = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (r * 3 / 4 & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E32_GLOW_PAL, 0x200, 0x80);
}

/* the block's colours (fx_strips_init's hook): 128 from the middle out (k = |i - 64|, at most 63; a ramp g from k / 8
 * to (k - 48) x 3/2 + 6): the first half magenta (red and blue k/2, green g; indices but for black), the second
 * cyan (blue and green k/2, red g; holy: yellow, red and green k/2, blue g; indices where it is bright, fx_lum over
 * 0.3) to CRAM 0x100 */
ORIG(0x0604B640) void e32_pal_init(void)
{
    s32 i, k, g, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64;
        if (k < 0)
            k = 64 - i;
        if (k > 63)
            k = 63;
        if (k > 47)
            g = (k - 48) * 3 / 2 + 6;
        else
            g = k / 8;
        if (i <= 63) {
            c = (k / 2 & 31) << 10 | (g & 31) << 5 | (k / 2 & 31) | 0x8000;
            E32_PAL[i] = c;
            E32_PAL_IX[i] = (u16)c == 0x8000 ? 0 : i << 8 | i;
        } else {
            if (E32_HOLY)
                E32_PAL[i] = (g & 31) << 10 | (k / 2 & 31) << 5 | (k / 2 & 31) | 0x8000;
            else
                E32_PAL[i] = (k / 2 & 31) << 10 | (k / 2 & 31) << 5 | (g & 31) | 0x8000;
            E32_PAL_IX[i] = fx_lum(E32_PAL[i]) > 0x4CCC ? i << 8 | i : 0;
        }
    }
    s1st_cram_queue((u32)E32_PAL, 0x100, 0x80);
}

/* the ring's set-up: 32 quads between an inner and an outer circle of 33 points, the strips' fifth handle */
ORIG(0x0604B8F0) void e32_ring_init(void)
{
    s32 i;
    EfAttr *t;
    EfPoly *q;
    EfObj *o;
    for (i = 0; i <= 31; i++) {
        t = &E32_RING_ATTR[i];
        t->flag = 1;
        t->sort = 71;
        t->tex = E32_STRIP_TEX4;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
        q = &E32_RING_POLY[i];
        q->v[0] = i + 1;
        q->v[1] = i + 34;
        q->v[2] = i + 33;
        q->v[3] = i;
    }
    o = E32_RING_OBJ;
    o->pts = (u32)E32_RING_PTS;
    o->npts = 66;
    o->polys = (u32)E32_RING_POLY;
    o->npolys = 32;
    o->attrs = (u32)E32_RING_ATTR;
}

/* the holy rings: the ring's points (radius 18 and 22), four rings 20 apart rising through 16 frames (variant 4: from
 * 10 below, drawn after each step up; else stepping down from the top) */
ORIG(0x0604B9A4) void e32_rings_draw(void)
{
    s32 i, a;
    s32 (*p)[3] = E32_RING_PTS;
    for (i = 0, a = 0; i <= 32; i++, a += 0x800) {
        p[i][0] = sgl_mulfx(sgl_cos((s16)a), 0x120000);
        p[i][2] = sgl_mulfx(sgl_sin((s16)a), 0x120000);
        p[i][1] = 0;
        p[i + 33][0] = sgl_mulfx(sgl_cos((s16)a), 0x160000);
        p[i + 33][2] = sgl_mulfx(sgl_sin((s16)a), 0x160000);
        p[i + 33][1] = 0;
    }
    s1st_15620();
    if (ef_variant == 4) {
        sgl_translate(0, E32V->ring_t % 16 * 0x14000 - 0xA0000, 0);
        for (i = 0; i <= 3; i++) {
            sgl_translate(0, -0x140000, 0);
            sgl_cmd_queue_obj((u32)E32_RING_OBJ);
        }
    } else {
        sgl_translate(0, E32V->ring_t % 16 * -0x140000 / 16, 0);
        for (i = 0; i <= 3; i++) {
            sgl_cmd_queue_obj((u32)E32_RING_OBJ);
            sgl_translate(0, -0x140000, 0);
        }
    }
    s1st_15650();
    E32V->ring_t++;
}

/* the effect's start (stub 0; once): ef_start with X014's effect code, the holy variants (5 up) taken as variant - 4,
 * the glow, the beam (8 quads up 9 x 2 points, 4 wide, 40 apart, the top at 15 cut to 0), the strips, the sparkle
 * (a 1 x 1 quad), the lights halved, the zoom to 70 degrees, the ring. -1 if it ran already */
ORIG(0x0604BB38) s32 e32_start(void)
{
    s32 i, j, k, x, y;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    s32 *p;
    if (E32V->started)
        return -1;
    E32V->started = 1;
    ef_start(EF_CODE);
    if (ef_variant > 4) {
        ef_variant -= 4;
        E32_HOLY = 1;
    }
    e32_glow_init();
    for (i = 0, q = E32_BEAM_POLY; i <= 7; i++, q++) {
        q->v[0] = 2 * i;
        q->v[1] = 2 * i + 1;
        q->v[2] = 2 * i + 3;
        q->v[3] = 2 * i + 2;
    }
    o = E32_BEAM_OBJ;
    o->pts = (u32)E32_BEAM_PTS;
    o->npts = 18;
    o->polys = (u32)E32_BEAM_POLY;
    o->npolys = 8;
    o->attrs = (u32)E32_BEAM_ATTR;
    fx_strips_init();
    for (i = 0, t = E32_BEAM_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E32_STRIP_ATTR[i].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (j = 0, y = 0; j <= 8; j++, y -= 0x280000)
        for (k = 0, x = -0x20000; k <= 1; k++, x += 0x40000) {
            p = E32_BEAM_PTS[2 * j + k];
            p[0] = x;
            p[1] = y + 0xF0000;
            if (y + 0xF0000 > 0)
                p[1] = 0;
            p[2] = 0;
        }
    q = E32_SPARK_POLY;
    q->v[0] = 0;
    q->v[1] = 1;
    q->v[2] = 3;
    q->v[3] = 2;
    o = E32_SPARK_OBJ;
    o->pts = (u32)E32_SPARK_PTS;
    o->npts = 4;
    o->polys = (u32)E32_SPARK_POLY;
    o->npolys = 1;
    o->attrs = (u32)E32_SPARK_ATTR;
    t = E32_SPARK_ATTR;
    t->flag = 1;
    t->sort = 71;
    t->tex = E32_STRIP_TEX;
    t->atr = 0x14A0;
    t->col = 0x4100;
    t->gou = 0;
    t->dir = 2;
    for (j = 0; j <= 1; j++)
        for (k = 0, x = -0x8000; k <= 1; k++, x += 0x10000) {
            p = E32_SPARK_PTS[2 * j + k];
            p[0] = x;
            p[1] = j << 16;
            p[2] = 0;
        }
    ef_light_set(0x8000, 0x8000, 0x8000);
    ef_zoom_to(70);
    e32_ring_init();
    return 0;
}

/* the frame task: the glow; the camera fitted round both sides at a y angle turning by 0x100 a frame once the zoom
 * is done, eased to it. Once the circle is complete: the floors queued, the scene's light circling the far side (else
 * the near side) 40 out, the target's centre (the far side's, else the near side's), the view towards it; unless the
 * scene hides the models, the ten beams turning (their lengths random); holy: the rings; else from variant 2 the 32
 * sparkles rising, the faster the higher the variant; holy variant 4: the far side's model swaying and breathing */
ORIG(0x0604BD98) void e32_main_task(void)
{
    E32Vars *e = E32V;
    s32 i, y, d, s, c;
    u8 *m;
    fx_glow_draw2();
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
    F8(EF_SCENE, 28) = 1;
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
        F32(EF_SCENE, 12) = sgl_mulfx(sgl_sin((s16)(e->light_a << 12)), 0) + ef_mid[0];
        F32(EF_SCENE, 16) = sgl_mulfx(sgl_sin((s16)(e->light_a << 12)), 0x280000) + ef_mid[1];
        F32(EF_SCENE, 20) = sgl_mulfx(sgl_cos((s16)(e->light_a << 12)), 0x280000) + ef_mid[2];
        F8(EF_SCENE, 25) = 1;
    } else {
        F32(EF_SCENE, 0) = sgl_mulfx(sgl_sin((s16)(e->light_a << 12)), 0) + ef_centre[0];
        F32(EF_SCENE, 4) = sgl_mulfx(sgl_sin((s16)(e->light_a << 12)), 0x280000) + ef_centre[1];
        F32(EF_SCENE, 8) = sgl_mulfx(sgl_cos((s16)(e->light_a << 12)), 0x280000) + ef_centre[2];
        F8(EF_SCENE, 24) = 1;
    }
    e->light_a += 2;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        ef_far_point(ef_mid);
    else {
        ef_mid[0] = ef_centre[0];
        ef_mid[1] = ef_centre[1];
        ef_mid[2] = ef_centre[2];
    }
    ef_view(1, 1);
    if (!F8(EF_SCENE, 47)) {
        if (!e->beam_t)
            for (i = 0; i <= 9; i++) {
                E32_RAND_A[i] = sgl_rand16() * 2;
                E32_RAND_B[i] = sgl_rand16() * 2;
            }
        for (i = 0; i <= 9; i++) {
            s1st_15620();
            sgl_rot_y((s16)(e->beam_t * 0x850 + E32_DIV10(i << 16)));
            sgl_translate(0x140000, 0, 0);
            s = sgl_rand16();
            sgl_matrix_scale(0x10000, s / 8 + 0x3333, 0x10000);
            sgl_cmd_queue_obj((u32)E32_BEAM_OBJ);
            s1st_15650();
        }
        e->beam_t++;
    }
    if (E32_HOLY) {
        if (!F8(EF_SCENE, 47))
            e32_rings_draw();
    } else if (ef_variant > 1 && !F8(EF_SCENE, 47)) {
        for (i = 0; i <= 31; i++) {
            y = -((((e->spark_t & 0x3FFF) - i * 2) << 16) & 0x3FFFFF);
            if (y < 0) {
                s1st_15620();
                sgl_rot_y((s16)(i * 0x1000 + (e->spark_t << 10)));
                sgl_translate(0x230000, y, 0);
                if (E32_HOLY)
                    sgl_matrix_scale(0x20000, 0x20000, 0x20000);
                sgl_cmd_queue_obj((u32)E32_SPARK_OBJ);
                s1st_15650();
            }
        }
        e->spark_t = e->spark_t - 1 + ef_variant;
    }
    s1st_15650();
    s1st_15650();
    if (!E32_HOLY || ef_variant != 4)
        return;
    if (sgl_mulfx(sgl_sin((s16)(e->sway_t * 0x222)), 0x2000) < 0)
        d = 0x800 - sgl_mulfx(sgl_sin((s16)(e->sway_t * 0x222)), 0x2000);
    else
        d = 0x800 + sgl_mulfx(sgl_sin((s16)(e->sway_t * 0x222)), 0x2000);
    d = (s16)d;
    x014_model_turn(EF_FAR, F16(EF_FAR, 56), (s16)(F16(EF_FAR, 58) + d), F16(EF_FAR, 60));
    s = sgl_mulfx(sgl_sin((s16)(e->sway_t << 11)), 0x3333) + 0x10000;
    c = sgl_mulfx(sgl_cos((s16)(e->sway_t << 11)), 0x3333) + 0xE666;
    x014_model_scale(EF_FAR, s, c, s);
    e->sway_t++;
}

/* the end (stub 2): X014's place 0 (1), ef_end_fade; 0 */
ORIG(0x0604C380) s32 e32_end(void)
{
    x014_place(0, 1);
    ef_end_fade();
    return 0;
}
