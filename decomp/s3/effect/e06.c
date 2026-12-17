/* Blaze (EFFECT.BIN block 6; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the magic circle
 * and the usual start (ef_start), then a burning grid of 15 x 15 Gouraud-shaded squares on the floor (its heights and
 * colours from a DSP job's table), two rings of fire round the target (sparks of them with variant 4), four flame
 * tongues (variant 3 up), the glow round the near side, and the camera fitted round both sides and eased to it.
 * Variant: ef_variant (the level + 1). */
#include "effect.h"

typedef struct {
    s32 tongue_t;                   /* 0x0604CF44: the tongues' frame count (from a random start) */
    s8 started;                     /* the start ran (once only) */
    s32 fit_t;                      /* the main task's frames with a far side shown */
    s32 yaw;                        /* the fit's y angle, eased */
    s32 light_a;                    /* the scene light's angle round the target */
    s16 ring_a;                     /* the rings' turn */
    s32 tongue_a;                   /* the tongues' turn */
    s32 t;                          /* frames since the circle was complete */
    s32 ticks;                      /* the wave job's ticks */
} E06Vars;
#define E06V            ((E06Vars *)0x0604CF44)

#define E06_JOB_WAVE    0x0604CDD8                  /* DSP job records: the grid's wave (17) */
#define E06_JOB_GRID    0x0604CE00                  /* the grid's texture (34; +48 its VDP1 address) */
#define E06_JOB_FLICK   0x0604CE3C                  /* the rings' flicker (17) */
#define E06_JOB_RING_B  0x0604CE64                  /* the rings' two textures (34) */
#define E06_JOB_RING_C  0x0604CEA0
#define E06_JOB_GLOW_A  0x0604CEDC                  /* the glow's (17) */
#define E06_JOB_GLOW    0x0604CF04                  /* the glow's texture (34) */
#define E06_HOOK        ((u16 *)0x0604D458)         /* the glow's hook command (VDP1) */
#define E06_SPARK       ((s32 (*)[3])0x0604D498)    /* the sparks' positions (variant 4) */
#define E06_SPARK_T     ((s32 *)0x0604D4F8)         /* their frames (0-29) */
#define E06_FIRE        ((u16 *)0x0604D518)         /* the fire colours: CRAM 0x180, the upper half of the colour
                                                     * bank 0x100 the objects' attributes name (0x4100) */
#define E06_LOW         ((u16 *)0x0604D618)         /* its lower half (CRAM 0x100) */
#define E06_GLOW_PAL    ((u16 *)0x06050498)         /* 128 colours to CRAM 0x200 */
#define E06_GOU         ((u16 *)0x06050598)         /* the grid's Gouraud entries (225) */
#define E06_TEX8        ((u16 *)0x06050760)         /* the tongues' texture handles (parts of E06_TEX[1]) */
#define E06_DSP         ((s32 *)0x06050770)         /* the wave's and the flicker's DSP jobs */
#define E06_TEX         ((u16 *)0x06050778)         /* texture handles: the grid's, the rings' two, their parts */
#define E06_TONGUE_POLY ((EfPoly *)0x060507E0)
#define E06_RING2_OBJ   ((EfObj *)0x06050880)
#define E06_GRID_OBJ    ((EfObj *)0x060508A0)
#define E06_RING2_ATTR  ((EfAttr *)0x060508C0)
#define E06_RING1_ATTR  ((EfAttr *)0x06050920)
#define E06_RING1_OBJ   ((EfObj *)0x06050980)
#define E06_TONGUE_OBJ  ((EfObj *)0x060509A0)       /* four */
#define E06_GRID_POLY   ((EfPoly *)0x060509F0)
#define E06_LOW_IX      ((u16 *)0x06051B90)         /* the colours' indices in the bank (0 for black) */
#define E06_FIRE_IX     ((u16 *)0x06051C90)
#define E06_GRID_PTS    ((s32 (*)[3])0x06051D90)
#define E06_RING1_POLY  ((EfPoly *)0x06052990)
#define E06_RING1_PTS   ((s32 (*)[3])0x06052A30)
#define E06_RING2_POLY  ((EfPoly *)0x06052AF0)
#define E06_TONGUE_ATTR ((EfAttr *)0x06052B90)
#define E06_TONGUE_PTS  ((s32 (*)[3])0x06052BF0)    /* 4 x 18 */
#define E06_GRID_ATTR   ((EfAttr *)0x06052F50)
#define E06_RING2_PTS   ((s32 (*)[3])0x060539E0)

/* the fire colours: 128 of them (red i/4 + i%2 + 8 + 2 x variant, green (i - 48)/2, blue |i%32 - 16| but at most
 * red/4; variant 5 swaps red and blue) to CRAM 0x180, their indices ((i + 128) in both bytes; 0 for black) */
ORIG(0x0604B130) void e06_pal_fire(void)
{
    s32 i, j, r, g, b, c;
    u16 *p;
    for (i = 0; i < 1; i++) {
        p = E06_FIRE + i * 128;
        for (j = 0; j <= 127; j++) {
            g = (j - 48) / 2;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            r = j / 4 + j % 2 + 8 + ef_variant * 2;
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            b = j % 32 - 16;
            if (b < 0)
                b = 16 - j % 32;
            if (b * 4 >= r)
                b = r / 4;
            if (ef_variant == 5)
                c = (r & 31) << 10 | (g & 31) << 5 | (b & 31);
            else
                c = (b & 31) << 10 | (g & 31) << 5 | (r & 31);
            c |= 0x8000;
            E06_FIRE_IX[j] = c == 0x8000 ? 0 : (j + 0x80) << 8 | (j + 0x80);
            *p++ = c;
        }
    }
    s1st_cram_queue((u32)E06_FIRE, 0x180, 0x80);
}

/* the bank's lower half: 128 colours (blue i - 96, green 2(i - 96), red 3/2 (i + 7 x (variant - 1) - 90), clamped;
 * variant 5 swaps red and blue; black 0) to CRAM 0x100, their indices (i << 8 | i - 1) */
ORIG(0x0604B298) void e06_pal_low(void)
{
    s32 j, r, g, b, c;
    for (j = 0; j <= 127; j++) {
        b = j > 96 ? j - 96 : 0;
        g = (j - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        r = (j + (ef_variant - 1) * 7 - 90) * 3 / 2;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        if (ef_variant == 5)
            c = (r & 31) << 10 | (g & 31) << 5 | (b & 31);
        else
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31);
        c |= 0x8000;
        if (c == 0x8000)
            c = 0;
        E06_LOW[j] = c;
        E06_LOW_IX[j] = c && j ? j << 8 | (j - 1) : 0;
    }
    s1st_cram_queue((u32)E06_LOW, 0x100, 0x80);
}

/* the glow's set-up: a hook command for VDP1 (a 320 x 240 polygon), the glow's texture (168 x 48) and its DSP jobs
 * (the colour cycle with variant 4), the cycle's table, 128 colours (a ramp from the middle out) to CRAM 0x200 */
ORIG(0x0604B4A4) void e06_glow_init(void)
{
    u16 *c = E06_HOOK;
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
    fx_glow_tex = ef_handle_new();
    F32(E06_JOB_GLOW, 48) = s1st_tex_set(fx_glow_tex, 0xA8, 48, 2, 0, 16);
    ef_dsp_new(17, E06_JOB_GLOW_A, (u32)fx_dsp_grid, 1);
    s1st_dsp_job_chain(34, E06_JOB_GLOW, ef_variant == 4 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        b = k > 96 ? k - 96 : 0;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        r = (k - 64) / 2;
        if (r < 0)
            r = 0;
        if (r > 31)
            r = 31;
        E06_GLOW_PAL[i] = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (r * 3 / 4 & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E06_GLOW_PAL, 0x200, 0x80);
}

/* the tongues' set-up: 8 texture handles, 6-row strips of the rings' first texture; four objects of 18 points (all
 * 0) and the 8 strips between them, their attributes */
ORIG(0x0604BA8C) void e06_tongues_init(void)
{
    s32 i, k;
    EfObj *o;
    EfAttr *t;
    for (i = 0; i <= 7; i++) {
        E06_TEX8[i] = ef_handle_new();
        ef_tex_part(E06_TEX8[i], E06_TEX[1], 14 + 6 * i, 6, 2);
    }
    for (i = 0, o = E06_TONGUE_OBJ; i <= 3; i++, o++) {
        o->pts = (u32)E06_TONGUE_PTS[i * 18];
        o->npts = 18;
        o->polys = (u32)E06_TONGUE_POLY;
        o->npolys = 8;
        o->attrs = (u32)E06_TONGUE_ATTR;
    }
    for (i = 0, t = E06_TONGUE_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E06_TEX8[7 - i];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 34;
    }
    for (i = 0; i <= 3; i++)
        for (k = 0; k <= 17; k++) {
            E06_TONGUE_PTS[i * 18 + k][0] = 0;
            E06_TONGUE_PTS[i * 18 + k][1] = 0;
            E06_TONGUE_PTS[i * 18 + k][2] = 0;
        }
    for (i = 0; i <= 7; i++) {
        E06_TONGUE_POLY[i].v[0] = 2 * i;
        E06_TONGUE_POLY[i].v[1] = 2 * i + 1;
        E06_TONGUE_POLY[i].v[2] = 2 * i + 2;
        E06_TONGUE_POLY[i].v[3] = 2 * i + 3;
    }
}

/* the tongues moved: each point eased towards the one before (by 0.4 or 0.8), the heads on a 50-unit Lissajous */
ORIG(0x0604BBD0) void e06_tongues_move(void)
{
    s32 j, k, f, g, a;
    s32 *p, *q, (*h)[3];
    if (!E06V->tongue_t)
        E06V->tongue_t = sgl_rand16();
    E06V->tongue_t++;
    for (j = 0; j <= 3; j++) {
        h = E06_TONGUE_PTS + j * 18;
        for (k = 17; k > 0; k--) {
            f = k & 1 ? 0xCCCC : 0x6666;
            g = 0x10000 - f;
            p = h[k - 1];
            q = h[k];
            a = sgl_mulfx(f, p[0]);
            q[0] = a + sgl_mulfx(g, q[0]);
            a = sgl_mulfx(f, p[1]);
            q[1] = a + sgl_mulfx(g, q[1]);
            a = sgl_mulfx(f, p[2]);
            q[2] = a + sgl_mulfx(g, q[2]);
        }
        h[0][0] = sgl_cos((s16)(E06V->tongue_t * (j * 0x90 + 0x400))) * 50;
        h[0][1] = sgl_sin((s16)(E06V->tongue_t * (j * 80 + 0x600))) * 50;
        h[0][2] = sgl_cos((s16)(E06V->tongue_t * ((j << 8) + 0x200))) * 50;
    }
}

/* the effect's start (stub 0; once): ef_start with X014's effect code, the glow, the grid (its wave and texture's DSP
 * jobs, 16 x 16 points 20 apart, 225 squares with a Gouraud entry each), the rings (two textures and their parts, the
 * flicker job; two rings of 8 points, radius 15, 25 apart in height; and two in x and y, radius 0 and 30), the bank's
 * colours, the tongues, the zoom to 90 degrees, the lights dimmed. -1 if it ran already */
ORIG(0x0604BD44) s32 e06_start(void)
{
    s32 i, j, k, a, v, rad;
    EfObj *o;
    EfAttr *t;
    EfPoly *q;
    s32 *p;
    if (E06V->started)
        return -1;
    E06V->started = 1;
    ef_start(EF_CODE);
    e06_glow_init();
    E06_DSP[0] = ef_dsp_new(17, E06_JOB_WAVE, (u32)fx_dsp_wave, 0);
    E06_TEX[0] = ef_handle_new();
    s1st_tex_set(E06_TEX[0], 32, 32, 2, 0, 16);
    F32(E06_JOB_GRID, 48) = s1st_tex_addr(E06_TEX[0]);
    s1st_dsp_job_chain(34, E06_JOB_GRID, 0);
    E06_TEX[1] = ef_handle_new();
    s1st_tex_set(E06_TEX[1], 64, 62, 2, 0, 16);
    E06_TEX[2] = ef_handle_new();
    s1st_tex_set(E06_TEX[2], 64, 62, 2, 0, 16);
    E06_TEX[3] = ef_handle_new();
    ef_tex_part(E06_TEX[3], E06_TEX[1], 14, 48, 2);
    E06_TEX[4] = ef_handle_new();
    ef_tex_part(E06_TEX[4], E06_TEX[2], 14, 48, 2);
    F32(E06_JOB_RING_B, 48) = s1st_tex_addr(E06_TEX[1]);
    F32(E06_JOB_RING_C, 48) = s1st_tex_addr(E06_TEX[2]);
    E06_DSP[1] = ef_dsp_new(17, E06_JOB_FLICK, (u32)fx_dsp_flicker, 0);
    s1st_dsp_job_chain(17, E06_JOB_FLICK, (u32)fx_dsp_flicker);
    s1st_dsp_job_chain(34, E06_JOB_RING_B, 0);
    s1st_dsp_job_chain(34, E06_JOB_RING_C, 0);
    /* the grid */
    for (i = 0; i <= 0xE0; i++) {
        v = i / 15 * 16 + i % 15;
        q = &E06_GRID_POLY[i];
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 17;
        q->v[3] = v + 16;
    }
    o = E06_GRID_OBJ;
    o->pts = (u32)E06_GRID_PTS;
    o->npts = 0x100;
    o->polys = (u32)E06_GRID_POLY;
    o->npolys = 0xE1;
    o->attrs = (u32)E06_GRID_ATTR;
    for (i = 0; i <= 0xE0; i++)
        E06_GOU[i] = s1st_gou_new(0, 0, 0, 0);
    for (i = 0, t = E06_GRID_ATTR; i <= 0xE0; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = E06_TEX[0];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = E06_GOU[i];
        t->dir = 2;
    }
    for (j = 0; j <= 15; j++)
        for (k = 0; k <= 15; k++) {
            E06_GRID_PTS[j * 16 + k][0] = (k - 8) * 0x140000;
            E06_GRID_PTS[j * 16 + k][2] = (j - 8) * 0x140000;
        }
    e06_pal_fire();
    /* the first rings: two of 8 points, radius 15, 25 apart in height */
    for (i = 0, q = E06_RING1_POLY; i <= 7; i++, q++) {
        q->v[3] = i;
        q->v[2] = (i + 1) % 8;
        q->v[1] = (i + 1) % 8 + 8;
        q->v[0] = i % 8 + 8;
    }
    o = E06_RING1_OBJ;
    o->pts = (u32)E06_RING1_PTS;
    o->npts = 16;
    o->polys = (u32)E06_RING1_POLY;
    o->npolys = 8;
    o->attrs = (u32)E06_RING1_ATTR;
    for (i = 0, t = E06_RING1_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = i & 1 ? E06_TEX[2] : E06_TEX[1];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = E06_GOU[i];
        t->dir = 2;
    }
    for (j = 0; j <= 1; j++)
        for (k = 0, a = 0; k <= 7; k++, a += 0x2000) {
            p = E06_RING1_PTS[j * 8 + k];
            p[1] = -j * 0x190000;
            p[0] = sgl_mulfx(sgl_cos((s16)a), 0xF0000);
            p[2] = sgl_mulfx(sgl_sin((s16)a), 0xF0000);
        }
    /* the flat rings: radius 0 and 30 */
    for (i = 0, q = E06_RING2_POLY; i <= 7; i++, q++) {
        q->v[3] = i;
        q->v[2] = (i + 1) % 8;
        q->v[1] = (i + 1) % 8 + 8;
        q->v[0] = i % 8 + 8;
    }
    o = E06_RING2_OBJ;
    o->pts = (u32)E06_RING2_PTS;
    o->npts = 16;
    o->polys = (u32)E06_RING2_POLY;
    o->npolys = 8;
    o->attrs = (u32)E06_RING2_ATTR;
    for (i = 0, t = E06_RING2_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->tex = i & 1 ? E06_TEX[4] : E06_TEX[3];
        t->sort = 71;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (j = 0, rad = 0; j <= 1; j++, rad += 0x1E0000)
        for (k = 0, a = 0; k <= 7; k++, a += 0x2000) {
            p = E06_RING2_PTS[j * 8 + k];
            p[2] = 0;
            p[0] = sgl_mulfx(sgl_cos((s16)a), rad);
            p[1] = sgl_mulfx(sgl_sin((s16)a), rad);
        }
    e06_pal_low();
    e06_tongues_init();
    ef_zoom_to(90);
    ef_light_set(0x9999, 0x4CCC, 0x4CCC);
    return 0;
}

/* the frame task: the glow; the fire ramp (ef_ramps_fn) when the scene's counter moved; the camera fitted round both
 * sides (the far one's centre at floor height) for a y angle eased towards +-0x271C (by side) and an x angle from a
 * slow sine (variant 1: 0x1C71, then up to 10 halving steps that bring the fitted camera's height towards 2.0), and
 * eased to the fit. Once the circle is complete: the floors queued, the scene's light circling the target, the grid's
 * heights and colours from the wave job's table, the rings' points (wobbling with the table, twice as wide below
 * variant 4) turning, the tongues (variant 3 up), the flicker job ticked from frame 11; from frame 12 the sound
 * (once), the grid (variant 3 up) and, with a far side, the rings (variant 2 up three of them; variant 4 eight sparks
 * instead, growing and turning for 30 frames each at random places); the wave job ticked (variant 3 up) */
ORIG(0x0604C3E8) void e06_main_task(void)
{
    s32 pt[3], d, i, j, k, v, a, s, y, rad, amp, n, step, lim;
    s32 *p;
    u8 *m;
    E06Vars *e = E06V;
    d = ef_scene_step();
    fx_glow_draw();
    if (d)
        ef_ramps_fn(fx_ramp_fire);
    x014_fit_clear();
    ef_fit_both();
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
        x014_model_mid(EF_FAR, pt);
        pt[1] = 0;
        x014_fit_add(pt, 0);
    }
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
        if (!e->fit_t && EF_NEAR_ENEMY)
            e->yaw = -0x6AAA;
        m = EF_SIDE1;
        if (!m || !F8(m, 0x105) || F8(EF_SCENE, 47)) {
            e->yaw = -0x8000;
            x014_fit_angles(0, -0x8000);
            x014_cam_fit(0xFFF60000);
        } else {
            if (ef_variant > 1)
                v = (s16)(-(sgl_sin((s16)(e->fit_t * 0x153)) + 0x10000) / 16);
            else
                v = 0x1C71;
            lim = EF_NEAR_ENEMY ? -0x271C : 0x271C;
            if (lim > e->yaw) {
                e->yaw += 0x38E;
                if (e->yaw >= lim)
                    e->yaw = lim;
            } else {
                e->yaw -= 0x38E;
                if (e->yaw <= lim)
                    e->yaw = lim;
            }
            e->fit_t++;
            step = v;
            for (n = 0;;) {
                x014_fit_angles(v, (s16)e->yaw);
                x014_cam_fit(ef_variant > 2 ? 0xFFEC0000 : 0);
                if (ef_variant > 1)
                    break;
                step = (s16)(step / 2);
                if (EF_FIT_POS[1] >= -0x20000)
                    v = (s16)(v - step);
                else {
                    if (v > 0x1C70)
                        break;
                    v = (s16)(v + step);
                }
                if (++n > 9)
                    break;
            }
        }
        fx_cam_follow(0x1999);
    }
    F8(EF_SCENE, 28) = 1;
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    a = sgl_cos((s16)(e->light_a << 12)) * 100;
    F32(EF_SCENE, 12) = a + ef_mid[0];
    F32(EF_SCENE, 16) = -0x320000;
    a = sgl_sin((s16)(e->light_a << 12)) * 100;
    F32(EF_SCENE, 20) = a + ef_mid[2];
    F8(EF_SCENE, 25) = 1;
    e->light_a += 2;
    s1st_15620();
    for (i = 0; i <= 0xFF; i++)
        E06_GRID_PTS[i][1] = fx_wave[i][0] * 0x80;
    for (i = 0; i <= 0xE0; i++) {
        v = (s16)(i / 15 * 16 + i % 15);
        a = E06_FIRE[(fx_wave[v + 17][1] / 64 + 0xB0) & 127];
        s = E06_FIRE[(fx_wave[v + 1][1] / 64 + 0xB0) & 127];
        y = E06_FIRE[(fx_wave[v][1] / 64 + 0xB0) & 127];
        s1st_gou_set(E06_GOU[i], y, s, a, E06_FIRE[(fx_wave[v + 16][1] / 64 + 0xB0) & 127]);
    }
    for (j = 0, rad = 0xA0000, y = 0, amp = 0; j <= 1; j++, rad += 0x140000, y -= 0x410000, amp += 0x320000)
        for (k = 0, a = 0; k <= 7; k++, a += 0x2000) {
            n = j * 8 + k;
            p = E06_RING1_PTS[n];
            p[1] = y + sgl_mulfx(sgl_sin(fx_wave[n][1]), amp);
            s = sgl_mulfx(sgl_cos((s16)(e->ring_a + a)), rad);
            if (ef_variant <= 3)
                s += s;
            p[0] = s;
            p[2] = sgl_mulfx(sgl_sin((s16)(e->ring_a + a)), rad);
        }
    e->ring_a += 0xA8;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(3, 1);
    if (ef_variant > 2) {
        e06_tongues_move();
        for (j = 0; j <= 1; j++) {
            for (i = 0; i <= 3; i++)
                sgl_cmd_queue_obj((u32)&E06_TONGUE_OBJ[i]);
            sgl_rot_x((s16)(e->tongue_a << 7));
            sgl_rot_y((s16)(e->tongue_a * 0x90));
        }
        e->tongue_a++;
    }
    s1st_15650();
    ef_view(1, 1);
    if (e->t > 10)
        s1st_dsp_tick(E06_DSP[1]);
    if (e->t > 11) {
        if (e->t == 12)
            s1st_sound(0x21A);
        s1st_15620();
        if (ef_variant > 2)
            sgl_cmd_queue_obj((u32)E06_GRID_OBJ);
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            if (ef_variant > 3) {
                if (e->t == 12)
                    for (i = 0; i <= 7; i++) {
                        E06_SPARK_T[i] = sgl_rand16() & 31;
                        E06_SPARK[i][1] = 0;
                        E06_SPARK[i][0] = (sgl_rand16() - 0x8000) * 100;
                        E06_SPARK[i][2] = (sgl_rand16() - 0x8000) * 100;
                    }
                for (i = 0; i <= 7; i++) {
                    s1st_15620();
                    sgl_translate(E06_SPARK[i][0], E06_SPARK[i][1], E06_SPARK[i][2]);
                    k = E06_SPARK_T[i] * 0x888;
                    sgl_matrix_scale(k, sgl_sin((s16)(E06_SPARK_T[i] * 0x444)), k);
                    sgl_rot_y((s16)(E06_SPARK_T[i] * 0x222));
                    sgl_cmd_queue_obj((u32)E06_RING1_OBJ);
                    s1st_15650();
                    if (++E06_SPARK_T[i] > 29) {
                        E06_SPARK_T[i] = 0;
                        E06_SPARK[i][1] = 0;
                        E06_SPARK[i][0] = (sgl_rand16() - 0x8000) * 100;
                        E06_SPARK[i][2] = (sgl_rand16() - 0x8000) * 100;
                    }
                }
            } else {
                sgl_cmd_queue_obj((u32)E06_RING1_OBJ);
                if (ef_variant > 1) {
                    sgl_translate(0x320000, 0, 0);
                    sgl_cmd_queue_obj((u32)E06_RING1_OBJ);
                    s1st_155F0();
                    sgl_translate(-0x320000, 0, 0);
                    sgl_cmd_queue_obj((u32)E06_RING1_OBJ);
                }
            }
        }
        s1st_15650();
    }
    e->t++;
    s1st_15650();
    s1st_15650();
    if (ef_variant > 2) {
        s1st_dsp_tick(E06_DSP[0]);
        e->ticks++;
    }
    s1st_15650();
}

/* the end (stub 2): the grid's Gouraud entries freed, a red fade, ef_end_fade, a sound; 0 */
ORIG(0x0604CBF8) s32 e06_end(void)
{
    s16 rgb[3];
    s32 i;
    for (i = 0; i <= 0xE0; i++)
        s1st_gou_free(E06_GOU[i]);
    rgb[0] = 0x80;
    rgb[1] = 0;
    rgb[2] = 0;
    s1st_fade(29, 1, rgb);
    ef_end_fade();
    s1st_sound(0x220);
    return 0;
}
