/* The specials' effect type 0 (EFFECT.BIN block 44, 10 specials: ef_variant 1 Sonic Wave, Twin Wave, 2 Vacuum Wave, 3
 * Sky Claw, Air Fang, Claw Wave, 4 Dazzle Edge, Dimension, 5 Prism Ray, 9 Force Edge; tools/decomp/effects.py, the
 * library in lib_effect.c and lib_fx.c): no magic circle; blades of light flying from the near side to the target.
 * The start waits for the near side's hit (ef_hit_wait); Force Edge (9) plays as 4 over the background in colour mode
 * 3 (lib_fx.c's fx_bg_*: the green plane and the cycling fan). 16 blade slots, each a 5 x 4 grid of points (10.0 wide,
 * 12 quads, order 71, dir 2), row j of quad k textured with part j (of 3) of texture k:
 *   1-3: one 32 x 64 texture from a DSP job (ticked once) over a 4 x 4 level table (0.2, 0.8, 1.0, 0.3 across, fading
 *     down the rows), 128 colours at CRAM 0x100 (e44_pal_a: by the variant cyan-white, orange, red; purple below 64).
 *   4, 5: four 32 x 255 textures from a flame DSP job (e44_dsp_fire) in rainbow colours (CRAM 0x180, e44_pal_b).
 * A blade starts from two recorded points of the near side's model: 1-4 its point 17 at each hit (+0xF7), a blade per
 * second hit; 5 its point 9 every call from the first hit to the last, the second point 8.0 off at random. Each start
 * sounds 0x24F. A blade lives 61 calls: row j at w = 1.8 t - 2j - 1 (4: - 6j), at least 0; its points x -5.0 to 5.0, y
 * 4w - (w/2)^2 (4, 5: flat), z 12 sin(k x 45 degrees) + w^2 / 2; at its 9th call the near side's +0xF1 = 2 (the hit
 * shown). Drawn at the two points' middle, turned to the target (ef_view 2; 4, 5 at the middle's height), rolled by
 * the points' line (4: blade 0 upright, 1 flat; 5 spinning with the scene's +68 counter), x scaled by the points'
 * distance / 10.0, z by the target's distance / 90.0. Each hit flashes (0xA2 for a frame, back in 50). Variant 4 from
 * the near side's cast moment (+0xEA): the camera fitted round both sides, its heading eased to 0x6AAA (the enemy's:
 * -0x638E). The end (stub 2): 15 frames, the background's end, ef_end_fade2. */
#include "effect.h"

#define E44_JOB_WAVE    0x0604CE78                  /* DSP job record: the wave texture's (34; +0 E44_LEVEL, +4
                                                     * E44_MAP_A, +48 its VDP1 address) */
#define E44_JOB_FIRE    0x0604CEB4                  /* the flames' (17, e44_dsp_fire: +0 E44_FIRE_A, +20 E44_FIRE_B) */
#define E44_JOB_TEX     ((s32 (*)[15])0x0604CEDC)   /* the 4 flame textures' (34; the first copied to the others; +24
                                                     * the row, +32 the rows, +48 the VDP1 address) */
#define E44_NTEX        (*(s32 *)0x0604CFCC)        /* the handles in E44_TEX */
#define E44_SCALE       ((s32 *)0x0604CFD0)         /* the levels across: 0.2, 0.8, 1.0, 0.3 */
#define E44_BG          (*(u8 *)0x0604CFE0)         /* Force Edge: the background shown */
#define E44_STARTED     (*(u8 *)0x0604CFE1)
#define E44_RING        (*(s32 *)0x0604CFE4)        /* E44_TRAIL's next entry (0-31) */
#define E44_CAM         (*(s32 *)0x0604CFE8)        /* variant 4: the camera moving (from the cast moment) */
#define E44_CAM_T       (*(s32 *)0x0604CFEC)        /* its calls */
#define E44_SHOTS       (*(s32 *)0x0604CFF0)        /* the points recorded (mod 32: blade n / 2, point n & 1) */
#define E44_HITS        (*(s32 *)0x0604CFF4)        /* the hits seen */
#define E44_FLASH       ((s16 *)0x0604CFF8)         /* a hit's flash (0xA2 each) */
#define E44_BACK        ((s16 *)0x0604CFFE)         /* and back (0) */
#define E44_PART        ((u16 *)0x0604D50C)         /* 12 handles: part j of texture k at 4j + k (1-3: all texture 0) */
#define E44_PAL         ((u16 *)0x0604D524)         /* 128 colours (e44_pal_a or e44_pal_b) */
#define E44_LEVEL       ((s16 (*)[2])0x0604D624)    /* the wave job's 4 x 4 entries */
#define E44_FIRE_A      ((s16 (*)[2])0x0604D664)    /* the flame job's 32 x 32 entries */
#define E44_FIRE_B      ((s16 (*)[2])0x0604E664)    /* (a second table, set once) */
#define E44_TEX         ((u16 *)0x0604F664)         /* the texture handles made */
#define E44_TEX_JOB     ((s32 *)0x0604F6AC)         /* the flame textures' chained jobs */
#define E44_BLADE       ((s32 (*)[2][3])0x0604F990) /* per blade its two recorded points */
#define E44_STATE       ((s32 *)0x0604FB10)         /* per blade its calls (-1: none) */
#define E44_PTS         ((s32 (*)[20][3])0x0604FB50)    /* per blade 20 points */
#define E44_MAP_A       ((u16 *)0x06050A50)         /* e44_pal_a's map (i in both bytes, 0 for black) */
#define E44_MAP_B       ((u16 *)0x06050B50)         /* e44_pal_b's (i + 0x80 in both bytes) */
#define E44_OBJ         ((EfObj *)0x06050C50)       /* the 16 blades */
#define E44_ATTR        ((EfAttr (*)[12])0x06050D90)
#define E44_POLY        ((EfPoly (*)[12])0x06051690)
#define E44_TRAIL       ((s32 (*)[3])0x06052590)    /* the near side's point 17, the last 32 calls (never read) */

/* 128 colours to CRAM 0x100 and their map: from k = |i - 64| (at most 63) and f = k / 8 (from 48 on 6 + 3(k - 48)/2):
 * below 64 red and blue k/2, green f; above, variant 3 red k/2, green and blue f; 2 red k/2, green k/4, blue f; else
 * red f, green and blue k/2 */
ORIG(0x0604B0AC) void e44_pal_a(void)
{
    s32 i, k, f, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        f = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        if (i <= 63)
            c = (k / 2 & 31) << 10 | (f & 31) << 5 | (k / 2 & 31);
        else if (ef_variant == 3)
            c = (f & 31) << 10 | (f & 31) << 5 | (k / 2 & 31);
        else if (ef_variant == 2)
            c = (f & 31) << 10 | (k / 4 & 31) << 5 | (k / 2 & 31);
        else
            c = (k / 2 & 31) << 10 | (k / 2 & 31) << 5 | (f & 31);
        E44_PAL[i] = c | 0x8000;
        E44_MAP_A[i] = c ? i << 8 | i : 0;
    }
    s1st_cram_queue((u32)E44_PAL, 0x100, 128);
}

/* 128 rainbow colours to CRAM 0x180 and their map: blue 16 (cos(i x 0xC00) + 1), green the same of i x 0x400, red 16
 * (sin(i x 0xD00) + 1), each 0-31 (black 0) */
ORIG(0x0604B244) void e44_pal_b(void)
{
    s32 i, a, b, r, g, c;
    for (i = 0, a = 0, b = 0; i <= 127; i++, a += 0xD00, b += 0xC00) {
        c = sgl_mulfx(16, sgl_cos((s16)b) + 0x10000);
        g = sgl_mulfx(16, sgl_cos((s16)(i << 10)) + 0x10000);
        r = sgl_mulfx(16, sgl_sin((s16)a) + 0x10000);
        if (c > 31)
            c = 31;
        if (c < 0)
            c = 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        c = (c & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        if (c == 0x8000)
            c = 0;
        E44_PAL[i] = c;
        E44_MAP_B[i] = c ? (i + 0x80) << 8 | (i + 0x80) : 0;
    }
    s1st_cram_queue((u32)E44_PAL, 0x180, 128);
}

/* the flames' DSP job callback (record, call count): the first call sets the 1024 entries to a ramp ({(1024 - i) x
 * 0x1B0 / 128, 0}) and the second table ({255, 1024}; {250, 16} below 64; first word 200 past 991); every call two
 * random pairs of entries from 32 on get random second words, two more random first words (0xD80 + 0-31 << 6), twice */
ORIG(0x0604B35C) void e44_dsp_fire(u32 rec, s32 n)
{
    s32 i, p;
    if (!n) {
        for (i = 0; i <= 0x3FF; i++) {
            E44_FIRE_A[i][0] = (0x400 - i) * 0x1B0 / 128;
            E44_FIRE_A[i][1] = 0;
        }
        for (i = 0; i <= 0x3FF; i++) {
            E44_FIRE_B[i][0] = 0xFF;
            E44_FIRE_B[i][1] = 0x400;
            if (i <= 63) {
                E44_FIRE_B[i][0] = 0xFA;
                E44_FIRE_B[i][1] = 16;
            }
            if (i > 0x3DF)
                E44_FIRE_B[i][0] = 0xC8;
        }
        return;
    }
    for (i = 0; i <= 1; i++) {
        p = (sgl_rand16() & 30) + 32;
        E44_FIRE_A[p][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        E44_FIRE_A[p + 1][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        p = (sgl_rand16() & 30) + 32;
        E44_FIRE_A[p][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
        E44_FIRE_A[p + 1][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
    }
}

/* variants 4, 5: the rainbow colours, the flames' DSP job (chained again), four 32 x 255 textures each with a texture
 * job (the first record copied, row 8k, 8 rows), each cut in three 85-row parts (E44_PART[4j + k]) */
ORIG(0x0604B4B0) void e44_fire_init(void)
{
    s32 n0 = E44_NTEX, i, j, k, h, *r;
    e44_pal_b();
    ef_dsp_new(17, E44_JOB_FIRE, (u32)e44_dsp_fire, 1);
    s1st_dsp_job_chain(17, E44_JOB_FIRE, (u32)e44_dsp_fire);
    for (i = 0; i <= 3; i++) {
        h = ef_handle_new();
        E44_TEX[E44_NTEX++] = h;
        r = E44_JOB_TEX[i];
        for (k = 0; k < 15; k++)
            r[k] = E44_JOB_TEX[0][k];
        r[12] = s1st_tex_set((u16)h, 32, 255, 2, 0, 16);
        r[6] = 8 * i;
        r[8] = 8;
        E44_TEX_JOB[i] = s1st_dsp_job_chain(34, (u32)r, 0);
    }
    for (j = 0; j <= 2; j++)
        for (i = 0; i <= 3; i++) {
            h = ef_handle_new();
            E44_TEX[E44_NTEX++] = h;
            E44_PART[4 * j + i] = h;
            ef_tex_part((u16)h, E44_TEX[n0 + i], j * 255 / 3, 255 / 3, 2);
        }
}

/* variants 1-3: the 4 x 4 levels ((0x2000 - 2000 j) x E44_SCALE), e44_pal_a, one 32 x 64 texture from them (a DSP job
 * ticked once), cut in three 21-row parts (each four times in E44_PART) */
ORIG(0x0604B66C) void e44_wave_init(void)
{
    s32 i, j, k, h, t;
    for (j = 0; j <= 3; j++)
        for (i = 0; i <= 3; i++)
            E44_LEVEL[4 * j + i][0] = sgl_mulfx(0x2000 - j * 0x7D0, E44_SCALE[i]);
    e44_pal_a();
    t = ef_handle_new();
    E44_TEX[E44_NTEX++] = t;
    t = (u16)t;
    F32(E44_JOB_WAVE, 48) = s1st_tex_set(t, 32, 64, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, E44_JOB_WAVE, 0, 0));
    for (k = 0, j = 0; j <= 2; j++)
        for (i = 0; i <= 3; i++) {
            h = ef_handle_new();
            E44_TEX[E44_NTEX++] = h;
            ef_tex_part(h, t, j * 64 / 3, 64 / 3, 2);
            E44_PART[k++] = h;
        }
}

/* the effect's start (stub 0; -1 if started already): the wait for the near side's hit with X014's effect code;
 * Force Edge (9) is variant 4 with the background; the textures (4, 5 the flames, else the wave); the 16 blades (none
 * live): their objects (20 points, 12 quads), quads (a 5 x 4 grid), attributes (E44_PART[4j + k]) and points (x -5.0
 * to 5.0, y 0, z 2 sin(k x 45 degrees)); the background's start (mode 3: the loop's r4 left in the original) or zoom
 * to 60 degrees; 0 */
ORIG(0x0604B7BC) s32 e44_start(void)
{
    s32 i, j, k, n, a, *p;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (E44_STARTED)
        return -1;
    E44_STARTED = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 9) {
        E44_BG = 1;
        ef_variant = 4;
    }
    if ((u32)(ef_variant - 4) <= 1)
        e44_fire_init();
    else
        e44_wave_init();
    for (i = 0; i <= 15; i++)
        E44_STATE[i] = -1;
    for (i = 0; i <= 15; i++)
        for (n = 0, j = 0; j <= 2; j++)
            for (k = 0; k <= 3; k++, n++) {
                q = &E44_POLY[i][n];
                q->v[0] = 5 * j + k;
                q->v[1] = 5 * j + k + 1;
                q->v[2] = 5 * j + k + 6;
                q->v[3] = 5 * j + k + 5;
            }
    for (i = 0, o = E44_OBJ; i <= 15; i++, o++) {
        o->pts = (u32)E44_PTS[i];
        o->npts = 20;
        o->polys = (u32)E44_POLY[i];
        o->npolys = 12;
        o->attrs = (u32)E44_ATTR[i];
    }
    for (i = 0; i <= 15; i++)
        for (n = 0, j = 0; j <= 2; j++)
            for (k = 0; k <= 3; k++, n++) {
                t = &E44_ATTR[i][n];
                t->flag = 1;
                t->sort = 71;
                t->tex = E44_PART[4 * j + k];
                t->atr = 0x14A0;
                t->col = 0x4100;
                t->gou = 0;
                t->dir = 2;
            }
    for (i = 0; i <= 15; i++)
        for (j = 0; j <= 3; j++)
            for (k = 0, a = 0; k <= 4; k++, a += 0x2000) {
                p = E44_PTS[i][5 * j + k];
                p[0] = k * 0x28000 - 0x50000;
                p[1] = 0;
                p[2] = sgl_sin((s16)a) * 2;
            }
    if (E44_BG)
        fx_bg_begin(3);             /* (the original's r4, left 3 by the points' loop: Force Edge's mode) */
    else
        ef_zoom_to(60);             /* (the original passes a second argument, 1, that ef_zoom_to doesn't read) */
    return 0;
}

/* the roll of the line from b to a (points / 32): the angle of the height against the length across the floor (signed
 * by the heading), folded into -0x4000..0x4000 */
ORIG(0x0604BA5C) s32 e44_roll(s32 *a, s32 *b)
{
    s32 s[6], sg, d, r;
    s[0] = a[0] / 32;
    s[1] = a[1] / 32;
    s[2] = a[2] / 32;
    s[3] = b[0] / 32;
    s[4] = b[1] / 32;
    s[5] = b[2] / 32;
    sg = (s16)sgl_atan2(s[2] - s[5], s[0] - s[3]) >= 0 ? 1 : -1;
    d = sgl_mulfx(s[0] - s[3], s[0] - s[3]);
    d += sgl_mulfx(s[2] - s[5], s[2] - s[5]);
    r = (s16)sgl_atan2(sgl_sqrt8(d) * sg, s[1] - s[4]);
    if ((s16)(r + 0x4000) < 0)
        r = (s16)(r - 0x8000);
    return r;
}

/* the distance from b to a (through points / 32) */
ORIG(0x0604BB60) s32 e44_dist(s32 *a, s32 *b)
{
    s32 s[6], x, y;
    s[0] = a[0] / 32;
    s[1] = a[1] / 32;
    s[2] = a[2] / 32;
    s[3] = b[0] / 32;
    s[4] = b[1] / 32;
    s[5] = b[2] / 32;
    x = sgl_mulfx(s[0] - s[3], s[0] - s[3]);
    y = sgl_mulfx(s[1] - s[4], s[1] - s[4]);
    return sgl_sqrt8(x + y + sgl_mulfx(s[2] - s[5], s[2] - s[5])) * 32;
}

/* the frame task (ef_begin adds it): the background's frame; variant 4's camera; the near side's point 17 to the
 * trail; a hit's flash; the points recorded and blades started (the file's header); each live blade's points a call on
 * (dead after 61 calls), then drawn in the camera's matrix */
ORIG(0x0604BC30) void e44_main_task(void)
{
    s32 i, j, k, n, t, w, a, s, d, *p, *q;
    u8 **side0 = (u8 **)X014_VAR(95);
    if (E44_BG)
        fx_bg_frame();
    if (ef_variant == 4 && F8(*side0, 0xEA))
        E44_CAM = 1;
    if (E44_CAM) {
        x014_fit_clear();
        ef_fit_both();
        if (!E44_CAM_T)
            ef_after_begin();
        ef_cam_clamp(0, 0x888, EF_NEAR_ENEMY ? -0x638E : 0x6AAA, 0x7D2);
        x014_cam_fit(-0x1E0000);
        ef_cam_ease(0x8000, 0, 0x640000);
        F8(EF_SCENE, 28) = 1;
        E44_CAM_T++;
    } else
        F8(EF_SCENE, 28) = 0;
    x014_model_pt(*side0, 17, E44_TRAIL[E44_RING]);
    E44_RING = (E44_RING + 1) & 31;
    if (F8(*side0, 0xF7)) {
        s1st_fade(95, 1, E44_FLASH);
        s1st_fade(95, 50, E44_BACK);
        E44_HITS++;
    }
    if (ef_variant == 5) {
        if (E44_HITS > 0 && E44_HITS < x014_hit_count(*side0, EF_ANIM0)) {
            n = E44_SHOTS;
            if (n & 1) {
                a = (s16)sgl_rand16();
                p = E44_BLADE[n / 2][n & 1];
                x014_model_pt(*side0, 9, p);
                p[0] += sgl_mulfx(sgl_cos(a), 0x80000);
                p[1] += sgl_mulfx(sgl_sin(a), 0x80000);
                E44_STATE[n / 2] = 0;
                s1st_sound(0x24F);
            } else
                x014_model_pt(*side0, 9, E44_BLADE[n / 2][0]);
            E44_SHOTS = (n + 1) % 32;
        }
    } else if (F8(*side0, 0xF7)) {
        n = E44_SHOTS;
        x014_model_pt(*side0, 17, E44_BLADE[n / 2][n & 1]);
        if (n & 1) {
            E44_STATE[n / 2] = 0;
            s1st_sound(0x24F);
        }
        E44_SHOTS = (n + 1) % 32;
    }
    for (i = 0; i <= 15; i++) {
        t = E44_STATE[i];
        if (t < 0)
            continue;
        E44_STATE[i] = t + 1;
        if (t == 9)
            F8(*side0, 0xF1) = 2;
        if (t > 60) {
            E44_STATE[i] = -1;
            continue;
        }
        for (j = 0; j <= 3; j++) {
            w = t * 0x1CCCC - (ef_variant == 4 ? j * 0x60000 : j * 0x20000) - 0x10000;
            if (w < 0)
                w = 0;
            for (k = 0, a = 0; k <= 4; k++, a += 0x2000) {
                p = E44_PTS[i][5 * j + k];
                p[0] = k * 0x28000 - 0x50000;
                if ((u32)(ef_variant - 4) <= 1)
                    p[1] = 0;
                else {
                    s = sgl_mulfx(w / 2, w / 2);
                    p[1] = sgl_mulfx(w, 0x40000) - s;
                }
                s = sgl_sin((s16)a);
                p[2] = s * 12 + sgl_mulfx(w, w / 2);
            }
        }
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    for (i = 0; i <= 15; i++) {
        if (E44_STATE[i] == -1)
            continue;
        p = E44_BLADE[i][0];
        q = E44_BLADE[i][1];
        ef_centre[0] = (p[0] + q[0]) / 2;
        ef_centre[1] = (p[1] + q[1]) / 2;
        ef_centre[2] = (p[2] + q[2]) / 2;
        d = e44_dist(p, q);
        a = (s16)e44_roll(p, q);
        if (ef_variant == 4 || ef_variant == 5) {
            if (ef_variant == 4) {
                if (i == 0)
                    a = 0x4000;
                if (i == 1)
                    a = 0;
            } else
                a = (s16)((F32(EF_SCENE, 68) << 12) + a);
            ef_mid_save();
            ef_mid[1] = ef_centre[1];
            s = ef_view(2, 1);
            ef_mid_load();
        } else
            s = ef_view(2, 1);
        sgl_rot_z(a);
        s = sgl_div16(0x5A0000, s);
        sgl_matrix_scale(sgl_div16(0xA0000, d), 0x10000, s);
        sgl_cmd_queue_obj((u32)&E44_OBJ[i]);
        s1st_15650();
    }
    s1st_15650();
}

/* the end (stub 2): 15 frames, the background's end (Force Edge), ef_end_fade2; 0 */
ORIG(0x0604C2D4) s32 e44_end(void)
{
    s1st_frame_wait(15);
    if (E44_BG)
        fx_bg_end();
    ef_end_fade2();
    return 0;
}
