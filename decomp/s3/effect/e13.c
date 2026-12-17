/* A spell effect (EFFECT.BIN block 13; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): flickering
 * strips with a glow. The start (no hit wait) runs the usual ef_start, the glow (a 320 x 240 hook polygon, a 224 x 64
 * texture with its DSP grid, fx_dsp_grid16c, and colour cycle; 128 colours at CRAM 0x200), the strips (fx_strips_init,
 * its colours e13_pal_init at CRAM 0x100), the flicker table (e13_flicker: 32 x 32 cells of brightness from 15 rings
 * of points, and the texture 64 x 64 for it), a ribbon of 9 x 2 points whose 8 faces carry the strips' handles, a
 * second ribbon of 4 points with the drops' texture, the scene's light at 0.5 and the zoom to 70 degrees. Each frame:
 * the glow (fx_glow_draw2); the camera fitted round both sides (and a point 30.0 round the target's camera point when
 * the far side shows) at pitch -0x71C and a heading that turns 0x100 a frame once the zoom is done, eased 0.2 or 0.15
 * of the way; after the circle's 16 frames the stage requeued, a sound (0x25D) every 1 to 3 times of a table of three
 * waits, the scene's light-point moved on a circle of 40.0 round the far side's point (or the near one's), and, if the
 * scene shows both sides, 10 sparks' matrices (random tables, drawn by nothing) and 32 objects (the second ribbon)
 * pulsing on sines. The end (stub 2) is the library's. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604C688: the start ran (once only) */
    s32 cam_t;                      /* 0x0604C68C: the camera task's frames (counted, not read) */
    s16 yaw;                        /* 0x0604C690: the fit's heading (the camera's at first, then turning) */
    u8 yaw_set;                     /* 0x0604C692 */
    s32 wait_tab[3];                /* 0x0604C694: the sound's waits */
    s32 wait_i;                     /* 0x0604C6A0: which one comes next */
    s32 wait;                       /* 0x0604C6A4: frames to the next sound */
    s32 ang;                        /* 0x0604C6A8: the light-point's angle (x 0x1000; +2 a frame) */
    s32 spark_n;                    /* 0x0604C6AC: the sparks' frames (random tables new at 0) */
    s32 pulse_t;                    /* 0x0604C6B0: the objects' frames' count (steps by [0x0604C428]) */
} E13Vars;
#define E13V            ((E13Vars *)0x0604C688)
#define E13_STEP        (*(s32 *)0x0604C428)    /* the pulse's step a frame */

#define E13_JOB_GRID    0x0604C508                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E13_JOB_TEX     0x0604C530                  /* the glow's texture (34; +48 its VDP1 address) */
#define E13_JOB_FLICK   0x0604C5AC                  /* the flicker texture's (34; +48 its VDP1 address) */
#define E13_STRIP_ATTR  ((EfAttr *)0x0604C5E8)      /* fx_strips_init's attributes (8): the strips' handles */
#define E13_HOOK        ((u16 *)0x0604CBA4)         /* the glow's hook command (VDP1) */
#define E13_SPARK_A     ((s16 *)0x0604CBE4)         /* 10 random words x 2 (nothing reads them) */
#define E13_SPARK_B     ((s16 *)0x0604CBFC)
#define E13_GLOW_PAL    ((u16 *)0x0604D514)         /* the glow's colours (CRAM 0x200) */
#define E13_PAL         ((u16 *)0x0604D614)         /* e13_pal_init's colours (CRAM 0x100) */
#define E13_FLICK       ((s16 (*)[2])0x0604D754)    /* the flicker table: 32 x 32 cells, a word each (stride 4) */
#define E13_BUF_NEAR    ((s32 *)0x0604E770)         /* a point (the near side's, kept) */
#define E13_BUF_FAR     ((s32 *)0x0604E790)         /* the far side's (else the same) */
#define E13_RIB2_OBJ    0x0604E7B0                  /* the second ribbon's object */
#define E13_RIB2_ATTR   ((EfAttr *)0x0604E7F0)
#define E13_RIB_OBJ     ((EfObj *)0x0604E7D0)       /* the strips' ribbon's */
#define E13_GLOW_TEX    (*(u16 *)0x0604E7A0)        /* the glow's texture handle */
#define E13_FLICK_TEX   (*(u16 *)0x0604E7E4)        /* the flicker texture's handle */
#define E13_RIB_ATTR    ((EfAttr *)0x0604E800)      /* 8 */
#define E13_RIB_FACES   ((EfPoly *)0x0604E860)      /* 8 */
#define E13_RIB2_FACE   ((EfPoly *)0x0604EB40)
#define E13_RIB2_PTS    ((s32 (*)[3])0x0604EB00)
#define E13_RIB_PTS     ((s32 (*)[3])0x0604EB60)    /* 9 x 2 */
#define E13_BRIGHT      ((u16 *)0x0604E900)         /* e13_pal_init's map: i in both bytes where bright, else 0 */

/* the glow's set-up: the hook command (a 320 x 240 polygon), the glow's texture (224 x 64) and its DSP jobs (the grid,
 * fx_dsp_grid16c; the colour cycle, fx_cycle_step, chained at all times, run once here), 128 colours to CRAM 0x200
 * (k = |i - 64| + 64: red (k - 64)/2, green (k - 96)/2, blue 3(k - 64)/8, each 0-31 before) */
ORIG(0x0604B1BC) void e13_glow_init(void)
{
    u16 *c = E13_HOOK;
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
    E13_GLOW_TEX = ef_handle_new();
    F32(E13_JOB_TEX, 48) = s1st_tex_set(E13_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E13_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E13_JOB_TEX, (u32)fx_cycle_step);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        r = (k - 64) / 2;
        if (r < 0)
            r = 0;
        else if (r > 31)
            r = 31;
        g = k > 96 ? k - 96 : 0;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = (k - 64) / 2;
        if (b < 0)
            b = 0;
        else if (b > 31)
            b = 31;
        E13_GLOW_PAL[i] = (b * 3 / 4 & 31) << 10 | (g / 2 & 31) << 5 | (r & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E13_GLOW_PAL, 0x200, 0x80);
}

/* the block's colours (fx_strips_init's hook): 128 from the middle out (k = |i - 64|, at most 63; a ramp g from k / 8
 * to (k - 48) x 3/2 + 6) to CRAM 0x100: the first half magenta (red and blue k/2, green g), the second blue and
 * red k/2... (red k/2, green k/8, blue k at most 31); and the map of the bright ones: i in both bytes where the first
 * half is not black and the second half's brightness (fx_lum) is over 0.3 */
ORIG(0x0604B5C4) void e13_pal_init(void)
{
    s32 i, k, g, h, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        if (i <= 63) {
            g = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
            c = (k / 2 & 31) << 10 | (g & 31) << 5 | (k / 2 & 31) | 0x8000;
            E13_PAL[i] = c;
            E13_BRIGHT[i] = (u16)c == 0x8000 ? 0 : i << 8 | i;
        } else {
            g = k / 8;
            h = k;
            if (h > 31)
                h = 31;
            c = (k / 2 & 31) << 10 | (g & 31) << 5 | (h & 31) | 0x8000;
            E13_PAL[i] = c;
            E13_BRIGHT[i] = fx_lum(c) > 0x4CCB ? i << 8 | i : 0;
        }
    }
    s1st_cram_queue((u32)E13_PAL, 0x100, 0x80);
}

/* the flicker table: 15 rings (radius n x 1.0, steps of 16 - n in a 256-step turn) of points on a sine and cosine,
 * each spread bilinearly over 4 of the 32 x 32 cells as 0x800 x the weights (a cell at most 0x1FFF); then the colours
 * (e13_pal_init) and the 64 x 64 texture with its DSP job, ticked once */
ORIG(0x0604B7F4) void e13_flicker(void)
{
    s32 i, n, a, x, y, fx, fy, cx, cy, idx, w, u;
    s16 t;
    for (i = 0; i <= 1023; i++)
        E13_FLICK[i][0] = 0;
    for (n = 1; n <= 15; n++) {
        for (a = 0; a <= 255; a += 16 - n) {
            t = (s16)(a << 8);
            u = t >= 0 ? t : (s16)-t;
            x = sgl_mulfx(sgl_sin(t), n << 16) + 0x100000;
            y = sgl_mulfx(sgl_cos((s16)(u + 0x1C00)), n << 16) + 0x100000;
            fx = x & 0xFFFF;
            fy = y & 0xFFFF;
            cx = (s16)(x >> 16);
            cy = (s16)(y >> 16);
            idx = cy * 32 + cx;
            if ((u32)idx <= 0x3FF) {
                w = sgl_mulfx(sgl_mulfx(0x800, 0x10000 - fx), 0x10000 - fy);
                E13_FLICK[idx][0] += w;
                if (E13_FLICK[idx][0] > 0x1FFF)
                    E13_FLICK[idx][0] = 0x1FFF;
            }
            idx = cy * 32 + cx + 1;
            if ((u32)idx <= 0x3FF) {
                w = sgl_mulfx(sgl_mulfx(0x800, fx), 0x10000 - fy);
                E13_FLICK[idx][0] += w;
                if (E13_FLICK[idx][0] > 0x1FFF)
                    E13_FLICK[idx][0] = 0x1FFF;
            }
            idx = (cy + 1) * 32 + cx;
            if ((u32)idx <= 0x3FF) {
                w = sgl_mulfx(sgl_mulfx(0x800, 0x10000 - fx), fy);
                E13_FLICK[idx][0] += w;
                if (E13_FLICK[idx][0] > 0x1FFF)
                    E13_FLICK[idx][0] = 0x1FFF;
            }
            idx = (cy + 1) * 32 + cx + 1;
            if ((u32)idx <= 0x3FF) {
                w = sgl_mulfx(sgl_mulfx(0x800, fx), fy);
                E13_FLICK[idx][0] += w;
                if (E13_FLICK[idx][0] > 0x1FFF)
                    E13_FLICK[idx][0] = 0x1FFF;
            }
        }
    }
    e13_pal_init();
    E13_FLICK_TEX = ef_handle_new();
    F32(E13_JOB_FLICK, 48) = s1st_tex_set(E13_FLICK_TEX, 64, 64, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, E13_JOB_FLICK, 0, 0));
}

/* the effect's start (stub 0; once): -1 if it ran already, else 0 */
ORIG(0x0604BB78) s32 e13_start(void)
{
    s32 i, j;
    EfObj *o;
    EfAttr *at;
    if (E13V->started)
        return -1;
    E13V->started = 1;
    ef_start(EF_CODE);
    e13_glow_init();
    for (i = 0; i <= 7; i++) {
        E13_RIB_FACES[i].v[0] = i * 2;
        E13_RIB_FACES[i].v[1] = i * 2 + 1;
        E13_RIB_FACES[i].v[2] = i * 2 + 3;
        E13_RIB_FACES[i].v[3] = i * 2 + 2;
    }
    o = E13_RIB_OBJ;
    o->pts = (u32)E13_RIB_PTS;
    o->npts = 18;
    o->polys = (u32)E13_RIB_FACES;
    o->npolys = 8;
    o->attrs = (u32)E13_RIB_ATTR;
    fx_strips_init();
    e13_flicker();
    for (i = 0, at = E13_RIB_ATTR; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = E13_STRIP_ATTR[i].tex;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 1; j++) {
            E13_RIB_PTS[i * 2 + j][0] = -0x20000 + j * 0x40000;
            E13_RIB_PTS[i * 2 + j][1] = 0xF0000 - i * 0x280000;
            if (E13_RIB_PTS[i * 2 + j][1] > 0)
                E13_RIB_PTS[i * 2 + j][1] = 0;
            E13_RIB_PTS[i * 2 + j][2] = 0;
        }
    E13_RIB2_FACE->v[0] = 0;
    E13_RIB2_FACE->v[1] = 1;
    E13_RIB2_FACE->v[2] = 3;
    E13_RIB2_FACE->v[3] = 2;
    o = (EfObj *)E13_RIB2_OBJ;
    o->pts = (u32)E13_RIB2_PTS;
    o->npts = 4;
    o->polys = (u32)E13_RIB2_FACE;
    o->npolys = 1;
    o->attrs = (u32)E13_RIB2_ATTR;
    at = E13_RIB2_ATTR;
    at->flag = 1;
    at->sort = 71;
    at->tex = EF_DROP_TEX;
    at->atr = 0x14A0;
    at->col = 0x4300;
    at->gou = 0;
    at->dir = 2;
    for (i = 0; i <= 1; i++)
        for (j = 0; j <= 1; j++) {
            E13_RIB2_PTS[i * 2 + j][0] = -0x50000 + j * 0xA0000;
            E13_RIB2_PTS[i * 2 + j][1] = -0x80000 + i * 0xA0000;
            E13_RIB2_PTS[i * 2 + j][2] = 0;
        }
    ef_light_set(0x8000, 0x8000, 0x8000);
    ef_zoom_to(70);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
    ef_ramps_fn(fx_ramp_white);
    return 0;
}

/* the frame task (stub 1; see the top) */
ORIG(0x0604BDDC) void e13_main_task(void)
{
    E13Vars *e = E13V;
    u8 *sc;
    s32 buf[3], i, j, x, a, b, t, s;
    fx_glow_draw2();
    x014_fit_clear();
    ef_fit_both();
    if (!e->yaw_set) {
        e->yaw_set = 1;
        e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    e->cam_t++;
    if (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47)) {
        x014_cam_point(EF_FAR, buf, 2);
        x014_fit_add(buf, 0x1E0000);
    }
    x014_fit_angles(-0x71C, e->yaw);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x3333, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        e->yaw += 0x100;
    }
    F8(EF_SCENE, 28) = 1;
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    if (!e->wait) {
        s1st_sound(0x25D);
        e->wait = e->wait_tab[e->wait_i];
        i = e->wait_i + 1;
        e->wait_i = i - 3 * (s32)(((unsigned long long)(u32)i * 0xAAAAAAABull) >> 33);
    } else
        e->wait--;
    sc = EF_SCENE;
    if (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(sc, 47)) {
        F32(sc, 12) = E13_BUF_FAR[0] + sgl_mulfx(sgl_sin((s16)(e->ang << 12)), 0);
        F32(sc, 16) = E13_BUF_FAR[1] + sgl_mulfx(sgl_sin((s16)(e->ang << 12)), 0x280000);
        F32(sc, 20) = E13_BUF_FAR[2] + sgl_mulfx(sgl_cos((s16)(e->ang << 12)), 0x280000);
        F8(sc, 25) = 1;
    } else {
        F32(sc, 0) = E13_BUF_NEAR[0] + sgl_mulfx(sgl_sin((s16)(e->ang << 12)), 0);
        F32(sc, 4) = E13_BUF_NEAR[1] + sgl_mulfx(sgl_sin((s16)(e->ang << 12)), 0x280000);
        F32(sc, 8) = E13_BUF_NEAR[2] + sgl_mulfx(sgl_cos((s16)(e->ang << 12)), 0x280000);
        F8(sc, 24) = 1;
    }
    e->ang += 2;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47))
        ef_far_point(E13_BUF_FAR);
    else {
        E13_BUF_FAR[0] = E13_BUF_NEAR[0];
        E13_BUF_FAR[1] = E13_BUF_NEAR[1];
        E13_BUF_FAR[2] = E13_BUF_NEAR[2];
    }
    ef_view(1, 1);
    if (!F8(EF_SCENE, 47)) {
        if (!e->spark_n)
            for (i = 0; i <= 9; i++) {
                E13_SPARK_A[i] = sgl_rand16() * 2;
                E13_SPARK_B[i] = sgl_rand16() * 2;
            }
        for (i = 0; i <= 9; i++) {
            s1st_15620();
            sgl_rot_y((s16)(e->spark_n * 0x850 + (s32)((((long long)(i << 16)) * (s32)0x66666667) >> 32 >> 2) -
                            ((i << 16) >> 31)));
            sgl_translate(0x140000, 0, 0);
            sgl_matrix_scale(0x10000, sgl_rand16() / 8 + 0x3333, 0x10000);
            s1st_15650();
        }
        e->spark_n++;
    }
    if (E13_STEP > 0 && !F8(EF_SCENE, 47)) {
        for (j = 2; j <= 2; j++) {
            s1st_15620();
            s = (j + 1) * 0x5555;
            sgl_matrix_scale(s, s, s);
            for (i = 0; i <= 31; i++) {
                x = -((((e->pulse_t & 0x3FFF) - 10 * i) * 0x3333) & 0x3FFFFF);
                if (x >= 0)
                    continue;
                s1st_15620();
                sgl_rot_y((s16)(e->pulse_t << 8));
                a = (s16)(x / 64);
                b = a >= 0 ? a : (s16)-a;
                x = sgl_mulfx(sgl_sin(a), 0x2D0000);
                t = sgl_mulfx(sgl_cos((s16)(b + 0x1C00)), 0x320000);
                sgl_translate(x, t, 0);
                s = (sgl_sin((s16)((i + e->pulse_t) << 12)) + 0x10000) / 4 + 0x4000;
                sgl_matrix_scale(s, s, s);
                sgl_rot_y((s16)sgl_sin((s16)((e->pulse_t << 8) + i * 0x700)));
                sgl_cmd_queue_obj(E13_RIB2_OBJ);
                s1st_15650();
            }
            s1st_15650();
        }
        e->pulse_t += E13_STEP;
    }
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): ef_end_fade (the circle's fade, not ef_end_fade2: this block's end calls 0x0604A114); 0 */
ORIG(0x0604C384) s32 e13_end(void)
{
    ef_end_fade();
    return 0;
}
