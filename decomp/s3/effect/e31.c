/* The specials' effect type 7 (EFFECT.BIN block 31, 4 specials: variant 1 Judgement, 2 Jewel Palm, 3 Light Cross, 7
 * Apostle Descent; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c). ef_variant is the special's
 * variant + 1: 2, 3, 4 or 8. No magic circle: the start waits for the near side's hit (ef_hit_wait) and makes, for
 * Light Cross (4) only, the glow (a 320 x 240 hook polygon; a 224 x 64 texture with its DSP grid, fx_dsp_grid16c, and
 * colour cycle, fx_cycle_step; 128 colours at CRAM 0x200, black through dark blue to grey), then for all block 29's
 * ring (32 quads over 32 greys; never drawn), the rays (block 29's streak: 8 quads widening along x, 72 long, the 4-row
 * strips of a 16 x 32 texture over 128 colours at CRAM 0x100, e31_pal: magenta to white, the upper half by the variant,
 * green for 2, red for 3, cyan for 4 and 8) and the beam (block 29's cone: 40 quads round 6 rings of 8 points, 25.0
 * apart in z, 2.2 wider each; two flickering 32 x 124 textures, fx_dsp_flicker4, in 24-row strips; 128 fire colours at
 * CRAM 0x180) with four ribbons of 8 quads (their points moved by e31_ribbons, which nothing calls); the camera's
 * angles kept. Block 29's 16 sparkle kites (e31_sparks_init) are never made.
 * The frame task: Light Cross draws the glow (four 224 x 64 quads about the near side's part 17, else 9, else 1, else
 * its position, on the screen). 14 frames after the near side's +0xEA (it is held then, +0x100) the beam is on: the
 * camera (not 8) fitted round both sides, its angles clamped (12 and 11 degrees a frame; Light Cross a pitch of -70 and
 * heading 80 degrees, the others 0 and 175 degrees, -140 when the near side is the enemy's), x014_cam_fit -30.0, eased
 * by 0.1; the scene's +28 set (cleared while the beam is off). Everything is drawn at the near side's part 17 (Apostle
 * Descent: the far side's point, coming down from 100.0 above at 1.0 a frame) turned to face the camera (ef_view(2,
 * 1)): while the beam is on, the 8 rays (each on the unit matrix, turned at random about z and y: sin(sin(r t / 128)));
 * from the near side's cast moment (+0xEE) sound 0x21D every 11 frames (Apostle Descent 0x25C once, closed by 0x25D)
 * and the beam, scaled (2s, 2s, s) with s growing 0.2 a frame to 1.5 (from its 8th frame), drawn while on; the frames
 * it is drawn with the first of its two equal attribute sets (every frame until s is 1.5, then every other frame) the
 * screen's colour offset is 0x20 (Judgement green, Jewel Palm red, Light Cross green and blue; Apostle Descent none),
 * else 0 (set every frame). At the beam's 34th frame the near side's hits are counted at once (+0xF1), it is released
 * and the beam is off.
 * The end (stub 2): the hook reset, 30 frames, ef_end_fade2. */
#include "effect.h"

typedef struct {
    s32 rib_t;                      /* 0x0604D008: the ribbons' frames (e31_ribbons, never called) */
    s8 started;                     /* 0x0604D00C: the start ran (once only) */
    u8 on;                          /* 0x0604D00D: the beam on (the camera fitted, the rays drawn) */
    s32 wait;                       /* 0x0604D010: 15 (idle), from the near side's +0xEA counting down to 0 (on) */
    s32 cast_t;                     /* 0x0604D014: the frames with the near side's +0xEA set */
    s32 cam_n;                      /* 0x0604D018: the frames the camera was fitted (the angles kept at the first) */
    s32 drop;                       /* 0x0604D01C: Apostle Descent: the point's height offset (-100.0 up to 0) */
    s32 rays_t;                     /* 0x0604D020: the rays' frames (their turns new at 0) */
    s32 beam_t;                     /* 0x0604D024: the beam's frames (-1 before the near side's cast moment) */
    s32 fire_t;                     /* 0x0604D028: the frames with the near side's +0xEE set */
    s32 frames;                     /* 0x0604D02C: (counted, not read) */
} E31Vars;
#define E31V            ((E31Vars *)0x0604D008)

#define E31_JOB_GRID    0x0604CEB4                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E31_JOB_TEX     0x0604CEDC                  /* the glow's texture (34; +48 its VDP1 address) */
#define E31_STRIP_JOB   0x0604CF1C                  /* the strips' texture (34; +48 its VDP1 address) */
#define E31_STRIP_K     ((s32 *)0x0604CF58)         /* 4 factors (16.16) */
#define E31_JOB_FLICK   0x0604CF68                  /* the beam's textures' flicker (17; fx_dsp_flicker4) */
#define E31_JOB_A       0x0604CF90                  /* texture A's (34; +48 its VDP1 address) */
#define E31_JOB_B       0x0604CFCC                  /* texture B's */
#define E31_HOOK        ((u16 *)0x0604D528)         /* the glow's hook command (VDP1) */
#define E31_GLOW_CMD    ((u16 *)0x0604D548)         /* the glow's VDP1 command */
#define E31_RAY_Z       ((s16 *)0x0604D568)         /* the 8 rays' random turns (x 2): about z */
#define E31_RAY_Y       ((s16 *)0x0604D578)         /* and about y */
#define E31_GLOW_PAL    ((u16 *)0x0604DE90)         /* the glow's colours (CRAM 0x200) */
#define E31_PAL         ((u16 *)0x0604DF90)         /* e31_pal's colours (CRAM 0x100) */
#define E31_STRIP_TBL   ((s16 (*)[2])0x0604E090)    /* 4 rows of the factors x (0x2000 - 0x7D0 row) */
#define E31_FIRE_PAL    ((u16 *)0x0604E150)         /* e31_pal_fire's colours (CRAM 0x180) */
#define E31_TEX_A       ((u16 *)0x06050250)         /* texture A's handle, [1-5] five strips of 24 rows */
#define E31_TEX_B       ((u16 *)0x06050260)         /* texture B's (the same) */
#define E31_STRIP15     ((u16 *)0x06050270)         /* 8 handles: strips of 15 rows of texture A */
#define E31_GLOW_TEX    (*(u16 *)0x060502C0)        /* the glow's texture handle */
#define E31_RIB_POLY    ((EfPoly *)0x060502D0)      /* the ribbons' 8 quads (shared) */
#define E31_RING_TEX    (*(s32 *)0x06050370)        /* the ring's texture handle */
#define E31_STREAK_TEX  (*(s32 *)0x06050374)        /* the rays' (8 x 1; made, not used) */
#define E31_RING_PTS    ((s32 (*)[3])0x06050380)    /* 32 x 2 points */
#define E31_SPARK_PTS   ((s32 (*)[3])0x06050680)    /* 16 x 4 points */
#define E31_SPARK_TEX   (*(s32 *)0x06050980)        /* the sparkles' texture handle (8 x 8) */
#define E31_SPARK_OBJ   ((EfObj *)0x06050990)
#define E31_CONE_ATTR   ((EfAttr *)0x060509B0)      /* 80: two equal sets of 40 */
#define E31_CONE_OBJ    ((EfObj *)0x06050D70)       /* the beam */
#define E31_RING_ATTR   ((EfAttr *)0x06050D90)      /* 32 */
#define E31_RIB_OBJ     ((EfObj *)0x06050F10)       /* the four ribbons */
#define E31_STRIP_ATTR  ((EfAttr *)0x06050F60)      /* 8, with the strips' handles (the rays') */
#define E31_SPARK_POLY  ((EfPoly *)0x06050FC0)      /* 16 */
#define E31_RING_OBJ    ((EfObj *)0x06051100)
#define E31_PAL_MAP     ((u16 *)0x06051120)         /* e31_pal's map: i in both bytes where bright, else 0 */
#define E31_FIRE_MAP    ((u16 *)0x06051220)         /* e31_pal_fire's map */
#define E31_SPARK_ATTR  ((EfAttr *)0x06051320)      /* 16 */
#define E31_STREAK_PTS  ((s32 (*)[3])0x060513E0)    /* 9 x 2 points */
#define E31_CONE_POLY   ((EfPoly *)0x060514C0)      /* 40 */
#define E31_STRIP_TEX   (*(s16 *)0x060517E0)        /* the strips' texture handle (16 x 32) */
#define E31_CONE_PTS    ((s32 (*)[3])0x060517F0)    /* 6 rings of 8 points */
#define E31_RIB_ATTR    ((EfAttr *)0x06051A30)      /* the ribbons' 8 (shared) */
#define E31_RIB_PTS     ((s32 (*)[18][3])0x06051A90) /* per ribbon 9 x 2 points */
#define E31_RING_POLY   ((EfPoly *)0x06051DF0)      /* 32 */
#define E31_STREAK_POLY ((EfPoly *)0x06052070)      /* 8 */
#define E31_STREAK_OBJ  ((EfObj *)0x06052110)       /* the rays */

void e31_pal(void);
void e31_glow_draw(void);
void e31_pal_fire(s32 map);

/* Light Cross's glow: the hook command (a 320 x 240 polygon), the glow's texture (224 x 64) and its DSP jobs (the grid,
 * fx_dsp_grid16c; the colour cycle, fx_cycle_step, chained only for variant 5, run once here), 128 colours to CRAM
 * 0x200 (k = |i - 64| + 64; g = k - 96, g2 = 2(k - 96), b = (k - 64)/2, each 0-31): variant 1 blue and red 3b/4,
 * green 3g2/4; 2 blue and red 3g/4, green 3g2/4; 3 blue 3b/4, green 3g/4, red 3g2/4; 4 blue b/2, green g2/2, red g/2.
 * (Only variant 4 makes it; for one past 4 the original would store the caller's r9 uncoloured: 0 here) */
ORIG(0x0604B1BC) void e31_glow_init(void)
{
    u16 *c = E31_HOOK;
    s32 i, k, g, g2, b, v;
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
    E31_GLOW_TEX = ef_handle_new();
    F32(E31_JOB_TEX, 48) = s1st_tex_set(E31_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E31_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E31_JOB_TEX, ef_variant == 5 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        g = k > 96 ? k - 96 : 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        g2 = (k - 96) * 2;
        if (g2 < 0)
            g2 = 0;
        if (g2 > 31)
            g2 = 31;
        b = (k - 64) / 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        switch (ef_variant) {
        case 1:
            v = (b * 3 / 4 & 31) << 10 | (g2 * 3 / 4 & 31) << 5 | (b * 3 / 4 & 31) | 0x8000;
            break;
        case 2:
            v = (g * 3 / 4 & 31) << 10 | (g2 * 3 / 4 & 31) << 5 | (g * 3 / 4 & 31) | 0x8000;
            break;
        case 3:
            v = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (g2 * 3 / 4 & 31) | 0x8000;
            break;
        case 4:
            v = (b / 2 & 31) << 10 | (g2 / 2 & 31) << 5 | (g / 2 & 31) | 0x8000;
            break;
        default:
            v = 0;
        }
        E31_GLOW_PAL[i] = v;
    }
    s1st_cram_queue((u32)E31_GLOW_PAL, 0x200, 0x80);
}

/* fx_glow_draw2 at the near side's part 17 first (then 9, 1, else its position; none: 0): four 224 x 64 quads from its
 * screen point (x clamped to -160..160, y to -100..100) out to 320 and 200 each way, at the depth less 1.0 */
ORIG(0x0604B488) void e31_glow_draw(void)
{
    s32 pt[3], scr[2], xo, yo, x, y;
    u16 *c = E31_GLOW_CMD;
    u8 *m = EF_SIDE0;
    u32 a;
    if (!m || !F8(m, 0x105)) {
        pt[0] = 0;
        pt[1] = 0;
        pt[2] = 0;
    } else if (x014_part_count(m, 17))
        x014_model_pt(EF_SIDE0, 17, pt);
    else if (x014_part_count(EF_SIDE0, 9))
        x014_model_pt(EF_SIDE0, 9, pt);
    else if (x014_part_count(EF_SIDE0, 1))
        x014_model_pt(EF_SIDE0, 1, pt);
    else {
        m = EF_SIDE0;
        pt[0] = F32(m, 32);
        pt[1] = F32(m, 36);
        pt[2] = F32(m, 40);
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_project_hi(pt, scr);
    s1st_15650();
    if (scr[0] < WIDE_FX_X0)                 /* the PC: the wide edges (widescreen.h) */
        scr[0] = WIDE_FX_X0;
    else if (scr[0] > WIDE_FX_X1)
        scr[0] = WIDE_FX_X1 + 1;
    if (scr[1] < -100)
        scr[1] = -100;
    else if (scr[1] > 99)
        scr[1] = 100;
    a = s1st_tex_addr(E31_GLOW_TEX);
    c[0] = 2;
    c[1] = 0;
    c[2] = 0x4E0;
    c[3] = 0x4200;
    c[4] = a >> 3;
    c[5] = 0x1C40;
    c[14] = -1;
    for (yo = -0xC8; yo <= 0xC8; yo += 0x190)
        for (xo = -0x140; xo <= 0x140; xo += 0x280) {
            x = scr[0];
            y = scr[1];
            c[6] = x;
            c[7] = y;
            c[8] = x + WIDE_FX_REACH(x, xo);
            c[9] = y;
            c[10] = x + WIDE_FX_REACH(x, xo);
            c[11] = y + yo;
            c[12] = x;
            c[13] = y + yo;
            sgl_cmd_dma(c, (SGL_DEPTH0 << 16) - 0x10000);
        }
}

/* 128 colours to CRAM 0x100 and their map (fx_pal_glow's colours): k = |i - 64| (at most 63), g = k/8 (from 48 on 6 +
 * 3(k - 48)/2), h = k/2; the first 64 blue and red h, green g; the others by the variant (1 the same; 2 blue and red g,
 * green h; 3 blue and green g, red h; others blue and green h, red g); the map i in both bytes where the colour's
 * brightness (fx_lum) is over 0x1998, else 0 */
ORIG(0x0604B6CC) void e31_pal(void)
{
    s32 i, k, g, h, c, v;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        h = k / 2;
        v = ef_variant;
        if (i <= 63 || v == 1)
            c = (h & 31) << 10 | (g & 31) << 5 | (h & 31);
        else if (v == 2)
            c = (g & 31) << 10 | (h & 31) << 5 | (g & 31);
        else if (v == 3)
            c = (g & 31) << 10 | (g & 31) << 5 | (h & 31);
        else
            c = (h & 31) << 10 | (h & 31) << 5 | (g & 31);
        c |= 0x8000;
        E31_PAL[i] = c;
        E31_PAL_MAP[i] = fx_lum(c) > 0x1998 ? i << 8 | i : 0;
    }
    s1st_cram_queue((u32)E31_PAL, 0x100, 0x80);
}

/* the strips' set-up (fx_strips_init5's copy with e31_pal): 4 x 4 factors x (0x2000 - 0x7D0 row) into a table, the
 * colours, the strips' texture (16 x 32, its handle kept) and its DSP job (ticked once), 8 handles of 4-row strips of
 * it into the attributes */
ORIG(0x0604B8C8) void e31_strips_init(void)
{
    s32 i, j, a, k;
    for (i = 0, a = 0; i <= 3; i++, a += 0x7D0)
        for (j = 0; j <= 3; j++)
            E31_STRIP_TBL[i * 4 + j][0] = sgl_mulfx(0x2000 - a, E31_STRIP_K[j]);
    e31_pal();
    E31_STRIP_TEX = ef_handle_new();
    F32(E31_STRIP_JOB, 48) = s1st_tex_set(E31_STRIP_TEX, 16, 32, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, E31_STRIP_JOB, 0, 0));
    for (i = 0; i <= 7; i++) {
        k = ef_handle_new();
        ef_tex_part(k, E31_STRIP_TEX, i * 4, 4, 2);
        E31_STRIP_ATTR[i].tex = k;
    }
}

/* the ring (e29_ring_init's copy; not drawn): the greys (fx_pal_grey2), a 32 x 1 texture (colours 0x80 up to 0x93, then
 * 0x94 down to 0x80), 32 quads round the ring with it, order 70; the points at radius 14 and 24 every 0x800 (x, y) */
ORIG(0x0604BA18) void e31_ring_init(void)
{
    s8 t[32];
    s32 i, j, a, r, v, w, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_grey2();
    for (i = 0; i <= 31; i++)
        t[i] = i > 19 ? -108 - (i * 20 - 400) / 11 : i - 128;
    E31_RING_TEX = h = ef_handle_new();
    s1st_tex_set(h, 32, 1, 2, (u32)t, 16);
    for (i = 0, q = E31_RING_POLY; i <= 31; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        w = (v + 2) % 64;
        q->v[2] = w + 1;
        q->v[3] = w;
    }
    o = E31_RING_OBJ;
    o->pts = (u32)E31_RING_PTS;
    o->npts = 64;
    o->polys = (u32)E31_RING_POLY;
    o->npolys = 32;
    o->attrs = (u32)E31_RING_ATTR;
    for (i = 0, at = E31_RING_ATTR; i <= 31; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = E31_RING_TEX;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, a = 0; i <= 31; i++, a += 0x800)
        for (j = 0, r = 0; j <= 1; j++, r += 0xA0000) {
            E31_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r + 0xE0000);
            E31_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r + 0xE0000);
            E31_RING_PTS[2 * i + j][2] = 0;
        }
}

/* the rays (e29_streak_init's copy with e31_strips_init): the orange colours (fx_pal_yellow), an 8 x 1 texture (its
 * handle kept, not used), the strips, 8 quads along x (the points i (i + 1) out, i/4 above and below), order 71 */
ORIG(0x0604BC6C) void e31_streak_init(void)
{
    s8 t[8];
    s32 i, j, v, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    t[0] = 10;
    t[1] = 16;
    t[2] = 20;
    t[3] = 31;
    t[4] = 25;
    t[5] = 18;
    t[6] = 12;
    t[7] = 8;
    fx_pal_yellow();
    for (i = 0; i <= 7; i++)
        t[i] -= 96;
    E31_STREAK_TEX = h = ef_handle_new();
    s1st_tex_set(h, 8, 1, 2, (u32)t, 16);
    e31_strips_init();
    for (i = 0, q = E31_STREAK_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E31_STREAK_OBJ;
    o->pts = (u32)E31_STREAK_PTS;
    o->npts = 18;
    o->polys = (u32)E31_STREAK_POLY;
    o->npolys = 8;
    o->attrs = (u32)E31_STRIP_ATTR;
    for (i = 0, at = E31_STRIP_ATTR; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->atr = 0x4A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 1; j++) {
            E31_STREAK_PTS[2 * i + j][0] = i * (i + 1) << 16;
            E31_STREAK_PTS[2 * i + j][1] = sgl_mulfx((j << 16) - 0x8000, i * 0x8000);
            E31_STREAK_PTS[2 * i + j][2] = 0;
        }
}

/* (nothing calls it) 16 sparkle kites: an 8 x 8 texture (colour 0x80 + 3(14 - x - y)/2, brightest at the top left
 * corner), 16 quads (points 4i, 4i + 1, 4i + 3, 4i + 2), order 70; each kite at a random point (x, z -10.0..10.0, y
 * -20.0..0) from there 1.0 down, its sides 0.3 down and 0.5 either way in z (kite 1 alone in x) */
ORIG(0x0604BE20) void e31_sparks_init(void)
{
    s8 t[64];
    s32 i, j, n, v, h, x, y, z, *p;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    for (i = 0, n = 0; i <= 7; i++)
        for (j = 0; j <= 7; j++, n++)
            t[n] = (14 - (i + j)) * 3 / 2 - 128;
    E31_SPARK_TEX = h = ef_handle_new();
    s1st_tex_set(h, 8, 8, 2, (u32)t, 16);
    for (i = 0, q = E31_SPARK_POLY; i <= 15; i++, q++) {
        v = (s16)(4 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E31_SPARK_OBJ;
    o->pts = (u32)E31_SPARK_PTS;
    o->npts = 64;
    o->polys = (u32)E31_SPARK_POLY;
    o->npolys = 16;
    o->attrs = (u32)E31_SPARK_ATTR;
    for (i = 0, at = E31_SPARK_ATTR; i <= 15; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = E31_SPARK_TEX;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 15; i++) {
        x = (s16)(sgl_rand16() * 2) * 10;
        y = (s16)(sgl_rand16() * 2) * 10 - 0xA0000;
        z = (s16)(sgl_rand16() * 2) * 10;
        for (j = 0; j <= 3; j++) {
            p = E31_SPARK_PTS[4 * i + j];
            if (j == 0 || j == 3) {
                p[0] = x;
                p[2] = z;
                p[1] = j ? y + 0x10000 : y;
            } else {
                p[1] = y + 0x4CCC;
                if (i == 1) {
                    p[0] = x + ((j - 1) << 16) - 0x8000;
                    p[2] = z;
                } else {
                    p[0] = x;
                    p[2] = z + ((j - 1) << 16) - 0x8000;
                }
            }
        }
    }
}

/* 128 colours to CRAM 0x180 (fx_pal_fire's copy): blue i - 96 (from 97), green 2i - 192, red (3i - 225)/2, each 0-31,
 * black 0; with map instead their indices into the map: (i + 0x7F) << 8 | i + 0x80 (0x8080 for 0), 0 for black */
ORIG(0x0604C01C) void e31_pal_fire(s32 map)
{
    s32 i, r, g, b, c;
    if (!map) {
        for (i = 0; i <= 127; i++) {
            b = i > 96 ? i - 96 : 0;
            g = i * 2 - 192;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            r = (i * 3 - 225) / 2;
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            E31_FIRE_PAL[i] = c;
        }
        s1st_cram_queue((u32)E31_FIRE_PAL, 0x180, 0x80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        if (!E31_FIRE_PAL[i])
            E31_FIRE_MAP[i] = 0;
        else if (i)
            E31_FIRE_MAP[i] = (i + 0x7F) << 8 | (i + 0x80);
        else
            E31_FIRE_MAP[i] = (i + 0x80) << 8 | (i + 0x80);
    }
}

/* the beam (e29_cone_init's kin): textures A and B (32 x 124) with their DSP jobs and the flicker job, five 24-row
 * strips of each; 40 quads (row r, column m: points 8r + m, 8r + m + 1 and the same 8 further, the columns wrapping
 * round); 80 attributes, twice the same 40 (textured from the top strip down, A and B in turn, order 71, 0x15A0), the
 * object pointing at the first; its points: 6 rings of 8, radius 2.2 r, 25.0 r out in z; the fire colours and their
 * map (e31_pal_fire); 8 strips of 15 rows of A; four ribbons of 8 quads sharing their quads (2i, 2i + 1, 2i + 2, 2i + 3)
 * and attributes (the strips bottom up, order 71, dir 34) */
ORIG(0x0604C244) void e31_cone_init(void)
{
    s32 i, j, a, r, b, m;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    E31_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E31_TEX_A[0], 32, 124, 2, 0, 16);
    E31_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E31_TEX_B[0], 32, 124, 2, 0, 16);
    F32(E31_JOB_A, 48) = s1st_tex_addr(E31_TEX_A[0]);
    F32(E31_JOB_B, 48) = s1st_tex_addr(E31_TEX_B[0]);
    ef_dsp_new(17, E31_JOB_FLICK, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(17, E31_JOB_FLICK, (u32)fx_dsp_flicker4);
    s1st_dsp_job_chain(34, E31_JOB_A, 0);
    s1st_dsp_job_chain(34, E31_JOB_B, 0);
    for (i = 0; i <= 4; i++) {
        E31_TEX_A[1 + i] = ef_handle_new();
        ef_tex_part(E31_TEX_A[1 + i], E31_TEX_A[0], 24 * i, 24, 2);
    }
    for (i = 0; i <= 4; i++) {
        E31_TEX_B[1 + i] = ef_handle_new();
        ef_tex_part(E31_TEX_B[1 + i], E31_TEX_B[0], 24 * i, 24, 2);
    }
    for (i = 0, q = E31_CONE_POLY; i <= 39; i++, q++) {
        b = i / 8 * 8;
        m = i % 8;
        q->v[3] = b + m;
        q->v[2] = b + (m + 1) % 8;
        q->v[1] = b + (m + 1) % 8 + 8;
        q->v[0] = b + m + 8;
    }
    o = E31_CONE_OBJ;
    o->pts = (u32)E31_CONE_PTS;
    o->npts = 48;
    o->polys = (u32)E31_CONE_POLY;
    o->npolys = 40;
    o->attrs = (u32)E31_CONE_ATTR;
    for (i = 0, at = E31_CONE_ATTR; i <= 79; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = i & 1 ? E31_TEX_B[5 - i % 40 / 8] : E31_TEX_A[5 - i % 40 / 8];
        at->atr = 0x15A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, r = 0; i <= 5; i++, r += 0x23333)
        for (j = 0, a = 0; j <= 7; j++, a += 0x2000) {
            E31_CONE_PTS[i * 8 + j][2] = i * 0x190000;
            E31_CONE_PTS[i * 8 + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E31_CONE_PTS[i * 8 + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
        }
    e31_pal_fire(0);
    e31_pal_fire(1);
    for (i = 0; i <= 7; i++) {
        E31_STRIP15[i] = ef_handle_new();
        ef_tex_part(E31_STRIP15[i], E31_TEX_A[0], 15 * i, 15, 2);
    }
    for (i = 0, o = E31_RIB_OBJ; i <= 3; i++, o++) {
        o->pts = (u32)E31_RIB_PTS[i];
        o->npts = 18;
        o->polys = (u32)E31_RIB_POLY;
        o->npolys = 8;
        o->attrs = (u32)E31_RIB_ATTR;
    }
    for (i = 0, at = E31_RIB_ATTR; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = E31_STRIP15[7 - i];
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 34;
    }
    for (i = 0, q = E31_RIB_POLY; i <= 7; i++, q++) {
        q->v[0] = 2 * i;
        q->v[1] = 2 * i + 1;
        q->v[2] = 2 * i + 2;
        q->v[3] = 2 * i + 3;
    }
}

/* (nothing calls it) the four ribbons moved: every point (17 down to 1) to the one before it, 0.8 of the way (odd) or
 * 0.4 (even); each head on a Lissajous path of size 50.0 (frequencies 0x400 + 0x90 n, 0x600 + 80 n, 0x200 + 0x100 n
 * times the frame count) */
ORIG(0x0604C660) void e31_ribbons(void)
{
    s32 n, k, f, g, t, u;
    s32 (*p)[3];
    E31V->rib_t++;
    for (n = 0; n <= 3; n++) {
        p = E31_RIB_PTS[n];
        for (k = 17; k > 0; k--) {
            f = k & 1 ? 0xCCCC : 0x6666;
            g = 0x10000 - f;
            t = sgl_mulfx(f, p[k - 1][0]);
            p[k][0] = t + sgl_mulfx(g, p[k][0]);
            t = sgl_mulfx(f, p[k - 1][1]);
            p[k][1] = t + sgl_mulfx(g, p[k][1]);
            t = sgl_mulfx(f, p[k - 1][2]);
            u = sgl_mulfx(g, p[k][2]);
            p[k][2] = t + u;
        }
        p[0][0] = sgl_cos((s16)(E31V->rib_t * (n * 0x90 + 0x400))) * 50;
        p[0][1] = sgl_sin((s16)(E31V->rib_t * (n * 80 + 0x600))) * 50;
        p[0][2] = sgl_cos((s16)(E31V->rib_t * ((n << 8) + 0x200))) * 50;
    }
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code; Light Cross's glow, the
 * ring, the rays, the beam and ribbons; the camera's angles kept. -1 if it ran already */
ORIG(0x0604C7C4) s32 e31_start(void)
{
    if (E31V->started)
        return -1;
    E31V->started = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 4)
        e31_glow_init();
    e31_ring_init();
    e31_streak_init();
    e31_cone_init();
    ef_after_begin();
    return 0;
}

/* the frame task (ef_begin adds it): the file's header. The beam's scale starts in the original from r13, which it
 * never sets (an uninitialised local): its caller's, 1ST's s1st_frame_wait's frame counter (0 in a one-frame wait, as
 * X014's while the effect runs; X046's effect test leaves an address there): read here as the original does. The fade
 * colour is set to -70 each before it is cleared (dead stores, left out) */
ORIG(0x0604C834) void e31_main_task(void)
{
    E31Vars *e = E31V;
    s16 rgb[3];
    s32 i, s, lit;
    SF3_CALLER_R13(s);    /* the caller's r13 (clobber: nothing else lives there) */
    if (ef_variant == 4)
        e31_glow_draw();
    if (e->wait != 15 && --e->wait == 0)
        e->on = 1;
    if (F8(EF_SIDE0, 0xEA) && ++e->cast_t == 1) {
        e->wait--;
        F8(EF_SIDE0, 0x100) = 1;
    }
    if (ef_variant != 8) {
        if (e->on) {
            x014_fit_clear();
            ef_fit_both();
            if (!e->cam_n)
                ef_after_begin();
            if (ef_variant == 4)
                ef_cam_clamp(-0x31C7, 0x888, 0x38E3, 0x7D2);
            else
                ef_cam_clamp(0, 0x888, EF_NEAR_ENEMY ? -0x638E : 0x7C71, 0x7D2);
            x014_cam_fit(-0x1E0000);
            ef_cam_ease(0x1999, 0, 0x640000);
            EF_SCENE[28] = 1;
            e->cam_n++;
        } else
            EF_SCENE[28] = 0;
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (ef_variant == 8) {
        ef_far_point(ef_centre);
        ef_centre[1] += e->drop;
        if (e->drop < 0)
            e->drop += 0x10000;
    } else
        x014_model_pt(EF_SIDE0, 17, ef_centre);
    ef_mid[0] = MEMS32(CAM_POS);
    ef_mid[1] = MEMS32(CAM_POS + 4);
    ef_mid[2] = MEMS32(CAM_POS + 8);
    ef_view(2, 1);
    if (e->on) {
        s1st_15620();
        if (!e->rays_t)
            for (i = 0; i <= 7; i++) {
                E31_RAY_Z[i] = sgl_rand16() * 2;
                E31_RAY_Y[i] = sgl_rand16() * 2;
            }
        for (i = 0; i <= 7; i++) {
            sgl_matrix_identity(0);
            sgl_rot_z((s16)sgl_sin((s16)sgl_sin((s16)(E31_RAY_Z[i] * e->rays_t / 128))));
            sgl_rot_y((s16)sgl_sin((s16)sgl_sin((s16)(E31_RAY_Y[i] * e->rays_t / 128))));
            sgl_cmd_queue_obj((u32)E31_STREAK_OBJ);
        }
        e->rays_t++;
        s1st_15650();
    }
    if (F8(EF_SIDE0, 0xEE)) {
        if (e->fire_t >= 0)
            e->fire_t++;
        if (e->fire_t == 1)
            e->beam_t = 0;
    }
    if (e->fire_t > 0) {
        if (ef_variant == 8)
            ef_sound_once(0x25C, 3);
        else
            ef_sound_every(0x21D, 10);
    }
    lit = 0;
    if (e->beam_t >= 0) {
        s += ++e->beam_t * 0x3333;
        if (s > 0x17FFF) {
            s = 0x18000;
            lit = 1;
        }
        sgl_matrix_scale(s * 2, s * 2, s);
        if (!e->on)
            lit = 0;
        else if (!lit || e->beam_t & 1) {
            E31_CONE_OBJ->attrs = (u32)E31_CONE_ATTR;
            sgl_cmd_queue_obj((u32)E31_CONE_OBJ);
            lit = 1;
        } else {
            E31_CONE_OBJ->attrs = (u32)(E31_CONE_ATTR + 40);
            sgl_cmd_queue_obj((u32)E31_CONE_OBJ);
            lit = 0;
        }
        if (e->beam_t == 34) {
            F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
            e->on = 0;
            F8(EF_SIDE0, 0x100) = 0;
        }
    }
    rgb[0] = 0;
    rgb[1] = 0;
    rgb[2] = 0;
    if (lit)
        switch (ef_variant) {
        case 1:
            rgb[0] += 64;
            rgb[2] += 64;
            break;
        case 2:
            rgb[1] += 0x80;
            break;
        case 3:
            rgb[0] += 0x80;
            break;
        case 4:
            rgb[2] += 0x80;
            rgb[1] += 0x80;
            break;
        }
    e->frames++;
    rgb[0] /= 4;
    rgb[1] /= 4;
    rgb[2] /= 4;
    s1st_fade(95, 1, rgb);
    s1st_15650();
    ef_view(1, 1);
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): the hook reset, 30 frames, ef_end_fade2; 0 */
ORIG(0x0604CD1C) s32 e31_end(void)
{
    s1st_hook_reset();
    s1st_frame_wait(30);
    ef_end_fade2();
    return 0;
}
