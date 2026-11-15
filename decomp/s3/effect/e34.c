/* A spell effect (EFFECT.BIN block 34; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): block 31's
 * beam effect with another frame task (the same ring, rays, sparks and beam kit, written from the same source:
 * e31.c's comments describe it). No magic circle and no glow: the start waits for the near side's hit (ef_hit_wait),
 * makes block 29's ring (32 quads over 32 greys; never drawn), the rays (8 quads along x over 128 yellow colours,
 * fx_strips_init5) and the beam (40 quads round 6 rings of 8 points, 25.0 apart in z, 2.2 wider each; two flickering
 * 32 x 124 textures, fx_dsp_flicker4, in 24-row strips; fire colours, fx_pal_fire) with four ribbons of 8 quads
 * (e34_ribbons moves their points; nothing calls it, and nothing calls e34_sparks_init either).
 * The frame task: sound 0x21D every 57 frames; the beam is on 24 frames after the near side's +0xEA (that holds the
 * near side, +0x100), counted down from 25 (idle), or at once at the near side's cast moment (+0xEE, or the 3rd frame);
 * the camera fitted round both sides (and the far side's point), the heading it had at the first call kept and turned
 * 0x100 a call once its zoom has finished, eased by 0.15 (0.3 while the zoom runs). From the cast moment the beam grows
 * (0x3333 x its frames added a frame, to 1.5) and is drawn scaled (2s, 2s, distance / 100) at the near side's point;
 * while it is on, 8 rays (each on the unit matrix, turned at random about z and y: sin(sin(r t / 128))) are drawn;
 * the screen's colour offset is 0x80 on the frames the beam is drawn (variant 1 red and blue, 2 green, 3 red, 4 blue
 * and green), else 0. The end (stub 2) is the library's. */
#include "effect.h"

/* the screen's colour offset on a lit frame: 0x80 as the disc has it; with option FIX_ELBESEMS_LIGHT (the Elbesem Orb's light, the
 * only spell on this block: spell 44, X014 slot 34) ELBESEMS_LIGHT_PERCENT of it. The timing (which frames are lit) is unchanged */
#if OPT_FIX_ELBESEMS_LIGHT
#define E34_FLASH_PEAK  (0x80 * ELBESEMS_LIGHT_PERCENT / 100)
#else
#define E34_FLASH_PEAK  0x80
#endif

typedef struct {
    s32 rib_t;                      /* 0x0604C840: the ribbons' frames (e34_ribbons, never called) */
    s8 started;                     /* 0x0604C844: the start ran (once only) */
    u8 on;                          /* 0x0604C845: the beam on (the rays and the beam are drawn) */
    s32 wait;                       /* 0x0604C848: 25 (idle), from the near side's +0xEA counting down to 0 (on) */
    s32 cam_n;                      /* 0x0604C84C: the frame task's calls (counted, not read) */
    s16 yaw;                        /* 0x0604C850: the camera's heading kept at the first call */
    u8 yaw_set;                     /* 0x0604C852: it was taken */
    s32 spare;                      /* 0x0604C854: (never used) */
    s32 rays_t;                     /* 0x0604C858: the rays' frames (their turns new at 0) */
    s32 beam_t;                     /* 0x0604C85C: the beam's frames (-1 before the near side's cast moment) */
    s32 t860;                       /* 0x0604C860: the frame task's calls (the cast moment at the 3rd at the latest) */
    s32 fire_t;                     /* 0x0604C864: the frames from the cast moment (-1: not yet) */
    s32 frames;                     /* 0x0604C868: (counted, not read) */
} E34Vars;
#define E34V            ((E34Vars *)0x0604C840)

#define E34_JOB_FLICK   0x0604C7A0                  /* the beam's textures' flicker (17; fx_dsp_flicker4) */
#define E34_JOB_A       0x0604C7C8                  /* texture A's (34; +48 its VDP1 address) */
#define E34_JOB_B       0x0604C804                  /* texture B's */
#define E34_RAY_Z       ((s16 *)0x0604CD64)         /* the 8 rays' random turns (x 2): about z */
#define E34_RAY_Y       ((s16 *)0x0604CD74)         /* and about y */
#define E34_TEX_A       ((u16 *)0x0604F04C)         /* texture A's handle, [1-5] five strips of 24 rows */
#define E34_TEX_B       ((u16 *)0x0604F05C)         /* texture B's (the same) */
#define E34_STRIP15     ((u16 *)0x0604F06C)         /* 8 handles: strips of 15 rows of texture A */
#define E34_RIB_POLY    ((EfPoly *)0x0604F0C0)      /* the ribbons' 8 quads (shared) */
#define E34_RING_TEX    (*(s32 *)0x0604F160)        /* the ring's texture handle */
#define E34_STREAK_TEX  (*(s32 *)0x0604F164)        /* the rays' (8 x 1; made, not used) */
#define E34_RING_PTS    ((s32 (*)[3])0x0604F170)    /* 32 x 2 points */
#define E34_SPARK_PTS   ((s32 (*)[3])0x0604F470)    /* 16 x 4 points */
#define E34_SPARK_TEX   (*(s32 *)0x0604F770)        /* the sparkles' texture handle (8 x 8) */
#define E34_SPARK_OBJ   ((EfObj *)0x0604F780)
#define E34_CONE_ATTR   ((EfAttr *)0x0604F7A0)      /* 40 */
#define E34_CONE_OBJ    ((EfObj *)0x0604F980)       /* the beam */
#define E34_RING_ATTR   ((EfAttr *)0x0604F9A0)      /* 32 */
#define E34_RIB_OBJ     ((EfObj *)0x0604FB20)       /* the four ribbons */
#define E34_STRIP_ATTR  ((EfAttr *)0x0604FB70)      /* 8, with the strips' handles (the rays') */
#define E34_SPARK_POLY  ((EfPoly *)0x0604FBD0)      /* 16 */
#define E34_RING_OBJ    ((EfObj *)0x0604FD10)
#define E34_SPARK_ATTR  ((EfAttr *)0x0604FF30)      /* 16 */
#define E34_STREAK_PTS  ((s32 (*)[3])0x0604FFF0)    /* 9 x 2 points */
#define E34_CONE_POLY   ((EfPoly *)0x060500D0)      /* 40 */
#define E34_CONE_PTS    ((s32 (*)[3])0x06050400)    /* 6 rings of 8 points */
#define E34_RIB_ATTR    ((EfAttr *)0x06050640)      /* the ribbons' 8 (shared) */
#define E34_RIB_PTS     ((s32 (*)[18][3])0x060506A0) /* per ribbon 9 x 2 points */
#define E34_RING_POLY   ((EfPoly *)0x06050A00)      /* 32 */
#define E34_STREAK_POLY ((EfPoly *)0x06050C80)      /* 8 */
#define E34_STREAK_OBJ  ((EfObj *)0x06050D20)       /* the rays */

/* the ring (not drawn): the greys (fx_pal_grey2), a 32 x 1 texture (colours 0x80 up to 0x93, then 0x94 down to 0x80),
 * 32 quads round the ring with it, order 70; the points at radius 14 and 24 every 0x800 (x, y) */
ORIG(0x0604B3D4) void e34_ring_init(void)
{
    s8 t[32];
    s32 i, j, a, r, v, w, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_grey2();
    for (i = 0; i <= 31; i++)
        t[i] = i > 19 ? -108 - (i * 20 - 400) / 11 : i - 128;
    E34_RING_TEX = h = ef_handle_new();
    s1st_tex_set(h, 32, 1, 2, (u32)t, 16);
    for (i = 0, q = E34_RING_POLY; i <= 31; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        w = (v + 2) % 64;
        q->v[2] = w + 1;
        q->v[3] = w;
    }
    o = E34_RING_OBJ;
    o->pts = (u32)E34_RING_PTS;
    o->npts = 64;
    o->polys = (u32)E34_RING_POLY;
    o->npolys = 32;
    o->attrs = (u32)E34_RING_ATTR;
    for (i = 0, at = E34_RING_ATTR; i <= 31; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = E34_RING_TEX;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, a = 0; i <= 31; i++, a += 0x800)
        for (j = 0, r = 0; j <= 1; j++, r += 0xA0000) {
            E34_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r + 0xE0000);
            E34_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r + 0xE0000);
            E34_RING_PTS[2 * i + j][2] = 0;
        }
}

/* the rays: the orange colours (fx_pal_yellow), an 8 x 1 texture (its handle kept, not used), the strips
 * (fx_strips_init5), 8 quads along x (the points i (i + 1) out, 0.5 i above and below), order 70 */
ORIG(0x0604B628) void e34_streak_init(void)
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
    E34_STREAK_TEX = h = ef_handle_new();
    s1st_tex_set(h, 8, 1, 2, (u32)t, 16);
    fx_strips_init5();
    for (i = 0, q = E34_STREAK_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E34_STREAK_OBJ;
    o->pts = (u32)E34_STREAK_PTS;
    o->npts = 18;
    o->polys = (u32)E34_STREAK_POLY;
    o->npolys = 8;
    o->attrs = (u32)E34_STRIP_ATTR;
    for (i = 0, at = E34_STRIP_ATTR; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->atr = 0x4A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 1; j++) {
            E34_STREAK_PTS[2 * i + j][0] = i * (i + 1) << 16;
            E34_STREAK_PTS[2 * i + j][1] = sgl_mulfx((j << 16) - 0x8000, i * 0x8000);
            E34_STREAK_PTS[2 * i + j][2] = 0;
        }
}

/* (nothing calls it) 16 sparkle kites: an 8 x 8 texture (colour 0x80 + 3(14 - x - y)/2, brightest at the top left
 * corner), 16 quads (points 4i, 4i + 1, 4i + 3, 4i + 2), order 70; each kite at a random point (x, z -10.0..10.0, y
 * -20.0..0) from there 1.0 down, its sides 0.3 down and 0.5 either way in z (kite 1 alone in x) */
ORIG(0x0604B7DC) void e34_sparks_init(void)
{
    s8 t[64];
    s32 i, j, n, v, h, x, y, z, *p;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    for (i = 0, n = 0; i <= 7; i++)
        for (j = 0; j <= 7; j++, n++)
            t[n] = (14 - (i + j)) * 3 / 2 - 128;
    E34_SPARK_TEX = h = ef_handle_new();
    s1st_tex_set(h, 8, 8, 2, (u32)t, 16);
    for (i = 0, q = E34_SPARK_POLY; i <= 15; i++, q++) {
        v = (s16)(4 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E34_SPARK_OBJ;
    o->pts = (u32)E34_SPARK_PTS;
    o->npts = 64;
    o->polys = (u32)E34_SPARK_POLY;
    o->npolys = 16;
    o->attrs = (u32)E34_SPARK_ATTR;
    for (i = 0, at = E34_SPARK_ATTR; i <= 15; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = E34_SPARK_TEX;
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
            p = E34_SPARK_PTS[4 * i + j];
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

/* the beam: textures A and B (32 x 124) with their DSP jobs and the flicker job, five 24-row strips of each; 40 quads
 * (row r, column m: points 8r + m, 8r + m + 1 and the same 8 further, the columns wrapping round); 40 attributes
 * (textured from the top strip down, A and B in turn, order 71, 0x15A0); its points: 6 rings of 8, radius 2.2 r, 25.0 r
 * out in z; the fire colours and their map (fx_pal_fire); 8 strips of 15 rows of A; four ribbons of 8 quads sharing
 * their quads (2i, 2i + 1, 2i + 2, 2i + 3) and attributes (the strips bottom up, order 71, dir 34) */
ORIG(0x0604BC00) void e34_cone_init(void)
{
    s32 i, j, a, r, b, m;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    E34_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E34_TEX_A[0], 32, 124, 2, 0, 16);
    E34_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E34_TEX_B[0], 32, 124, 2, 0, 16);
    F32(E34_JOB_A, 48) = s1st_tex_addr(E34_TEX_A[0]);
    F32(E34_JOB_B, 48) = s1st_tex_addr(E34_TEX_B[0]);
    ef_dsp_new(17, E34_JOB_FLICK, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(17, E34_JOB_FLICK, (u32)fx_dsp_flicker4);
    s1st_dsp_job_chain(34, E34_JOB_A, 0);
    s1st_dsp_job_chain(34, E34_JOB_B, 0);
    for (i = 0; i <= 4; i++) {
        E34_TEX_A[1 + i] = ef_handle_new();
        ef_tex_part(E34_TEX_A[1 + i], E34_TEX_A[0], 24 * i, 24, 2);
    }
    for (i = 0; i <= 4; i++) {
        E34_TEX_B[1 + i] = ef_handle_new();
        ef_tex_part(E34_TEX_B[1 + i], E34_TEX_B[0], 24 * i, 24, 2);
    }
    for (i = 0, q = E34_CONE_POLY; i <= 39; i++, q++) {
        b = i / 8 * 8;
        m = i % 8;
        q->v[3] = b + m;
        q->v[2] = b + (m + 1) % 8;
        q->v[1] = b + (m + 1) % 8 + 8;
        q->v[0] = b + m + 8;
    }
    o = E34_CONE_OBJ;
    o->pts = (u32)E34_CONE_PTS;
    o->npts = 48;
    o->polys = (u32)E34_CONE_POLY;
    o->npolys = 40;
    o->attrs = (u32)E34_CONE_ATTR;
    for (i = 0, at = E34_CONE_ATTR; i <= 39; i++, at++) {
        at->flag = 1;
        at->sort = 69;
        at->tex = i & 1 ? E34_TEX_B[5 - i / 8] : E34_TEX_A[5 - i / 8];
        at->atr = 0x15A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, r = 0; i <= 5; i++, r += 0x23333)
        for (j = 0, a = 0; j <= 7; j++, a += 0x2000) {
            E34_CONE_PTS[i * 8 + j][2] = i * 0x190000;
            E34_CONE_PTS[i * 8 + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E34_CONE_PTS[i * 8 + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
        }
    fx_pal_fire(0);
    fx_pal_fire(1);
    for (i = 0; i <= 7; i++) {
        E34_STRIP15[i] = ef_handle_new();
        ef_tex_part(E34_STRIP15[i], E34_TEX_A[0], 15 * i, 15, 2);
    }
    for (i = 0, o = E34_RIB_OBJ; i <= 3; i++, o++) {
        o->pts = (u32)E34_RIB_PTS[i];
        o->npts = 18;
        o->polys = (u32)E34_RIB_POLY;
        o->npolys = 8;
        o->attrs = (u32)E34_RIB_ATTR;
    }
    for (i = 0, at = E34_RIB_ATTR; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = E34_STRIP15[7 - i];
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 34;
    }
    for (i = 0, q = E34_RIB_POLY; i <= 7; i++, q++) {
        q->v[0] = 2 * i;
        q->v[1] = 2 * i + 1;
        q->v[2] = 2 * i + 2;
        q->v[3] = 2 * i + 3;
    }
}

/* (nothing calls it) the four ribbons moved: every point (17 down to 1) to the one before it, 0.8 of the way (odd) or
 * 0.4 (even); each head on a Lissajous path of size 50.0 (frequencies 0x400 + 0x90 n, 0x600 + 80 n, 0x200 + 0x100 n
 * times the frame count) */
ORIG(0x0604BFE0) void e34_ribbons(void)
{
    s32 n, k, f, g, t, u;
    s32 (*p)[3];
    E34V->rib_t++;
    for (n = 0; n <= 3; n++) {
        p = E34_RIB_PTS[n];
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
        p[0][0] = sgl_cos((s16)(E34V->rib_t * (n * 0x90 + 0x400))) * 50;
        p[0][1] = sgl_sin((s16)(E34V->rib_t * (n * 80 + 0x600))) * 50;
        p[0][2] = sgl_cos((s16)(E34V->rib_t * ((n << 8) + 0x200))) * 50;
    }
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code; the ring, the rays and
 * the beam with its ribbons; the camera's angles kept. -1 if it ran already */
ORIG(0x0604C144) s32 e34_start(void)
{
    if (E34V->started)
        return -1;
    E34V->started = 1;
    ef_hit_wait(EF_CODE);
    e34_ring_init();
    e34_streak_init();
    e34_cone_init();
    ef_after_begin();
    return 0;
}

/* the frame task (ef_begin adds it): the file's header. The beam's scale starts in the original from r13, which it
 * never sets (an uninitialised local): its caller's (as block 31's), read here as the original does. The fade colour is
 * set to -70 each before it is cleared (dead stores, left out) */
ORIG(0x0604C1A0) void e34_main_task(void)
{
    E34Vars *e = E34V;
    s16 rgb[3];
    s32 pt[3];
    s32 i, s, lit, dist;
    __asm__ volatile ("mov r13,%0" : "=r"(s) : : "r13");    /* the caller's r13 (clobber: nothing else lives there) */
    ef_sound_every(0x21D, 56);
    if (e->wait != 25 && --e->wait == 0)
        e->on = 1;
    if (F8(EF_SIDE0, 0xEA)) {
        e->wait--;
        F8(EF_SIDE0, 0x100) = 1;
    }
    x014_fit_clear();
    ef_fit_both();
    if (EF_SIDE0 && F8(EF_SIDE0, 0x105)) {
        x014_cam_point(EF_SIDE0, pt, 2);
        x014_fit_add(pt, F32(EF_SIDE0, 0x88));
    }
    if (!e->yaw_set) {
        e->yaw_set = 1;
        e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    e->cam_n++;
    x014_fit_angles(0, e->yaw);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x4CCC, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        e->yaw += 0x100;
    }
    F8(EF_SCENE, 28) = 1;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_near_point(ef_centre);
    ef_mid[0] = MEMS32(CAM_POS);
    ef_mid[1] = MEMS32(CAM_POS + 4);
    ef_mid[2] = MEMS32(CAM_POS + 8);
    dist = ef_view(2, 1);
    if (e->on) {
        s1st_15620();
        if (!e->rays_t)
            for (i = 0; i <= 7; i++) {
                E34_RAY_Z[i] = sgl_rand16() * 2;
                E34_RAY_Y[i] = sgl_rand16() * 2;
            }
        for (i = 0; i <= 7; i++) {
            sgl_matrix_identity(0);
            sgl_rot_z((s16)sgl_sin((s16)sgl_sin((s16)(E34_RAY_Z[i] * e->rays_t / 128))));
            sgl_rot_y((s16)sgl_sin((s16)sgl_sin((s16)(E34_RAY_Y[i] * e->rays_t / 128))));
            sgl_cmd_queue_obj((u32)E34_STREAK_OBJ);
        }
        e->rays_t++;
        s1st_15650();
    }
    e->t860++;
    if (F8(EF_SIDE0, 0xEE) || e->t860 == 3) {
        if (e->fire_t >= 0)
            e->fire_t++;
        if (e->fire_t == 1) {
            e->beam_t = 0;
            e->on = 1;
        }
    }
    lit = 0;
    if (e->beam_t >= 0) {
        s += ++e->beam_t * 0x3333;
        if (s > 0x17FFF)
            s = 0x18000;
        sgl_matrix_scale(s * 2, s * 2, dist / 100);
        if (e->on) {
            sgl_cmd_queue_obj((u32)E34_CONE_OBJ);
            lit = 1;
        }
    }
    rgb[0] = 0;
    rgb[1] = 0;
    rgb[2] = 0;
    if (lit)
        switch (ef_variant) {
        case 1:
            rgb[0] += E34_FLASH_PEAK;
            rgb[2] += E34_FLASH_PEAK;
            break;
        case 2:
            rgb[1] += E34_FLASH_PEAK;
            break;
        case 3:
            rgb[0] += E34_FLASH_PEAK;
            break;
        case 4:
            rgb[2] += E34_FLASH_PEAK;
            rgb[1] += E34_FLASH_PEAK;
            break;
        }
    e->frames++;
    s1st_fade(95, 1, rgb);
    s1st_15650();
    ef_view(1, 1);
    s1st_15650();
    s1st_15650();
}
