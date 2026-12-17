/* The specials' effect type 27 (EFFECT.BIN block 29, 13 specials: variant 1 Fairy Lover, 2 Dazzle Shot, 3 Triangle,
 * Pentagram, 4 Power Slash, Sky High, Eagle Dive, Power Feint, Double Feint, Danse Macabre, 5 Penguin Flash, 6
 * Crescent Moon, Full Moon Blade; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): no magic circle;
 * the start waits for the near side's hit (ef_hit_wait) and makes, by the variant (ef_variant, the special's variant +
 * 1), variant 1 the glow (a 320 x 240 hook polygon, a 224 x 64 texture over the screen at the near side with its DSP
 * grid and colour cycle, 128 colours at CRAM 0x200: dark, then purple to pink; drawn every frame by fx_glow_draw2),
 * then for all a ring (32 quads between radius 14 and 24, upright, a 32 x 1 texture over 32 greys), a streak (8 quads
 * widening along x, 72 long; the 4-row strips of a 16 x 32 texture, 128 colours at CRAM 0x100 by fx_pal_glow, 32
 * orange to white at 0x1A0), a cone (40 quads, 6 rings of 8 points, radius 2.0 and 25.0 further in z a ring; two
 * flickering textures A and B, 32 x 124, in five 24-row strips, A and B in turn) and four ribbons of 8 quads (8 strips
 * of 15 rows of A; their points never set), with 128 fire colours at CRAM 0x180 and their map: none of these objects is
 * drawn in this block. Then the camera's angles kept (ef_after_begin); variant 3 sets X014's 0x0609D36A to 0x28C;
 * variant 5 makes the near side's colour ramps 16-31 a grey ramp (2k - 16) and its items flat, the lights grey 0.7;
 * variant 6 the lights dim blue (0.2, 0.2, 0.5). The frame task, by the variant:
 *   1: the glow; at the near side's cast moment (its +0xEE) a magenta fade (0x80, 0, 0x80 in 30 frames) and the near
 *     side held (+0x100) spinning 60 frames (its turn +0x1600 + sin / 32 a frame); then all its hits counted at once
 *     (+0xF1), released, X014's place (1, 0).
 *   2, 5: at the last hit (the near side's +0xF7) a white flash (+0xFF for a frame, back in 120) and the hits counted.
 *   3: each hit counted (+0xF1 one more).
 *   4, 6: each hit counted (+0xF1 = 1); the camera fitted round both sides at a pitch of -20 degrees (4; 6: 0),
 *     heading turning 2 degrees a frame from the first frame's (4; 6: 150 degrees), the angles moved 12 and 11 degrees
 *     a frame at most (ef_cam_clamp), x014_cam_fit -50.0 (6: 0), eased by 0.1, the scene's +28 set. Variant 4's flag
 *     for it is 1 in the data, so the near side's cast moment (+0xEA) that sets it changes nothing.
 *   5: the scene's light (its +0 point, +24 set) circling the near side's position (ef_centre) 500 out (a turn in 5.3
 *     frames), bobbing 500 up and down about -50 (a bob in 9.5 frames).
 * The end (stub 2): 30 frames (variant 1 drawing the glow), ef_end_fade2. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604CAEC: the start ran (once only) */
    s32 spin_t;                     /* 0x0604CAF0: variant 1: the near side's spin, frames left (-1 before it) */
    s32 spin_n;                     /* 0x0604CAF4: and its frames (the sway's phase) */
    s32 hits2;                      /* 0x0604CAF8: variant 2: the hits */
    s16 flash2[3];                  /* 0x0604CAFC: its flash (0xFF, 0xFF, 0xFF) */
    s16 back2[3];                   /* 0x0604CB02: and the colour back (0) */
    s32 yaw4;                       /* 0x0604CB08: variant 4: the camera's heading (0x1555 at first) */
    s32 cam4;                       /* 0x0604CB0C: the camera follows (1 at first) */
    u8 yaw4_set;                    /* 0x0604CB10: the heading taken from the camera */
    s32 hits5;                      /* 0x0604CB14: variant 5: the hits */
    s32 t5;                         /* 0x0604CB18: the light's frames x 3 */
    s16 flash5[3];                  /* 0x0604CB1C: the flash (0xFF, 0xFF, 0xFF) */
    s16 back5[3];                   /* 0x0604CB22: and back (0) */
} E29Vars;
#define E29V            ((E29Vars *)0x0604CAEC)

#define E29_JOB_GRID    0x0604C998                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E29_JOB_TEX     0x0604C9C0                  /* the glow's texture (34; +48 its VDP1 address) */
#define E29_JOB_FLICK   0x0604CA4C                  /* the cone's textures' flicker (17; fx_dsp_flicker4) */
#define E29_JOB_A       0x0604CA74                  /* texture A's (34; +48 its VDP1 address) */
#define E29_JOB_B       0x0604CAB0                  /* texture B's */
#define E29_HOOK        ((u16 *)0x0604D018)         /* the glow's hook command (VDP1) */
#define E29_RAMP        ((u16 *)0x0604D058)         /* variant 5: the near side's colour ramp */
#define E29_PITCH4      (*(s32 *)0x0604D098)        /* variant 4: the camera's pitch (set, not read) */
#define E29_GLOW_PAL    ((u16 *)0x0604D9A0)         /* the glow's colours (CRAM 0x200) */
#define E29_TEX_A       ((u16 *)0x0604FD60)         /* texture A's handle, [1-5] five strips of 24 rows */
#define E29_TEX_B       ((u16 *)0x0604FD70)         /* texture B's (the same) */
#define E29_STRIP15     ((u16 *)0x0604FD80)         /* 8 handles: strips of 15 rows of texture A */
#define E29_RIB_POLY    ((EfPoly *)0x0604FDE0)      /* the ribbons' 8 quads (shared) */
#define E29_RING_TEX    (*(s32 *)0x0604FE80)        /* the ring's texture handle */
#define E29_STREAK_TEX  (*(s32 *)0x0604FE84)        /* the streak's (8 x 1; made, not used) */
#define E29_RING_PTS    ((s32 (*)[3])0x0604FE90)    /* 32 x 2 points */
#define E29_CONE_ATTR   ((EfAttr *)0x06050190)      /* 40 */
#define E29_CONE_OBJ    ((EfObj *)0x06050370)
#define E29_RING_ATTR   ((EfAttr *)0x06050390)      /* 32 */
#define E29_RIB_OBJ     ((EfObj *)0x06050510)       /* the four ribbons */
#define E29_RING_OBJ    ((EfObj *)0x060505C0)
#define E29_STREAK_PTS  ((s32 (*)[3])0x060507E0)    /* 9 x 2 points */
#define E29_CONE_POLY   ((EfPoly *)0x060508C0)      /* 40 */
#define E29_CONE_PTS    ((s32 (*)[3])0x06050BF0)    /* 6 rings of 8 points */
#define E29_RIB_ATTR    ((EfAttr *)0x06050E30)      /* the ribbons' 8 (shared) */
#define E29_RIB_PTS     ((s32 (*)[18][3])0x06050E90) /* per ribbon 9 x 2 points */
#define E29_RING_POLY   ((EfPoly *)0x060511F0)      /* 32 */
#define E29_STREAK_POLY ((EfPoly *)0x06051470)      /* 8 */
#define E29_STREAK_OBJ  ((EfObj *)0x06051510)
#define E29_ATTR_FLAT   0x0604C274                  /* the block's second copy of ef_attr_flat */

/* variant 1's glow: the hook command (a 320 x 240 polygon), the glow's texture (224 x 64) and its DSP jobs (the grid,
 * fx_dsp_grid16c; the colour cycle, fx_cycle6), the cycle's table, 128 colours (k = |i - 64| + 64: red b = (k - 64)/2,
 * blue b x 3/4, green (k - 96)/2, each 0-31; a green 2(k - 96) is worked out and not used) to CRAM 0x200 */
ORIG(0x0604B1AC) void e29_glow_init(void)
{
    u16 *c = E29_HOOK;
    s32 i, k, g, b;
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
    fx_glow2_tex = ef_handle_new();
    F32(E29_JOB_TEX, 48) = s1st_tex_set(fx_glow2_tex, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E29_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E29_JOB_TEX, (u32)fx_cycle6);
    fx_cycle6();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        g = k > 96 ? k - 96 : 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        b = (k - 64) / 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        E29_GLOW_PAL[i] = (b * 3 / 4 & 31) << 10 | (g / 2 & 31) << 5 | (b & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E29_GLOW_PAL, 0x200, 0x80);
}

/* the ring (e50_ring_init's kin): the greys (fx_pal_grey2), a 32 x 1 texture (colours 0x80 up to 0x93, then 0x94 down
 * to 0x80), 32 quads round the ring (2i, 2i + 1 and the next pair, the last back to the first) with it, order 70; the
 * points at radius 14 and 24 every 0x800, upright (x, y) */
ORIG(0x0604B868) void e29_ring_init(void)
{
    s8 t[32];
    s32 i, j, a, r, v, w, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_grey2();
    for (i = 0; i <= 31; i++)
        t[i] = i > 19 ? -108 - (i * 20 - 400) / 11 : i - 128;
    E29_RING_TEX = h = ef_handle_new();
    s1st_tex_set(h, 32, 1, 2, (u32)t, 16);
    for (i = 0, q = E29_RING_POLY; i <= 31; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        w = (v + 2) % 64;
        q->v[2] = w + 1;
        q->v[3] = w;
    }
    o = E29_RING_OBJ;
    o->pts = (u32)E29_RING_PTS;
    o->npts = 64;
    o->polys = (u32)E29_RING_POLY;
    o->npolys = 32;
    o->attrs = (u32)E29_RING_ATTR;
    for (i = 0, at = E29_RING_ATTR; i <= 31; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = E29_RING_TEX;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, a = 0; i <= 31; i++, a += 0x800)
        for (j = 0, r = 0; j <= 1; j++, r += 0xA0000) {
            E29_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r + 0xE0000);
            E29_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r + 0xE0000);
            E29_RING_PTS[2 * i + j][2] = 0;
        }
}

/* the streak (fx_streak_init's kin): the orange colours (fx_pal_yellow), an 8 x 1 texture (colours 0xA8-0xBF; its
 * handle kept, not used), the strips (fx_strips_init5: their 4-row parts are the quads' textures), 8 quads along x (the
 * points i (i + 1) out, i/4 above and below: 72 long), order 71 */
ORIG(0x0604BABC) void e29_streak_init(void)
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
    E29_STREAK_TEX = h = ef_handle_new();
    s1st_tex_set(h, 8, 1, 2, (u32)t, 16);
    fx_strips_init5();
    for (i = 0, q = E29_STREAK_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E29_STREAK_OBJ;
    o->pts = (u32)E29_STREAK_PTS;
    o->npts = 18;
    o->polys = (u32)E29_STREAK_POLY;
    o->npolys = 8;
    o->attrs = (u32)fx_strip_attr5;
    for (i = 0, at = fx_strip_attr5; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->atr = 0x4A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 1; j++) {
            E29_STREAK_PTS[2 * i + j][0] = i * (i + 1) << 16;
            E29_STREAK_PTS[2 * i + j][1] = sgl_mulfx((j << 16) - 0x8000, i * 0x8000);
            E29_STREAK_PTS[2 * i + j][2] = 0;
        }
}

/* the cone and the ribbons: textures A and B (32 x 124) with their DSP jobs and the flicker job, five 24-row strips of
 * each; the cone's 40 quads (row r, column m: points 8r + m, 8r + m + 1 and the same 8 further, the columns wrapping
 * round) textured from the top strip down, A and B in turn, order 71; its points: 6 rings of 8, radius 2.0 r, 25.0 r
 * out in z; the fire colours and their map (fx_pal_fire); 8 strips of 15 rows of A; four ribbons of 8 quads sharing
 * their quads (2i, 2i + 1, 2i + 2, 2i + 3) and attributes (the strips bottom up, order 71, dir 34) */
ORIG(0x0604BE98) void e29_cone_init(void)
{
    s32 i, j, a, r, b, m;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    E29_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E29_TEX_A[0], 32, 124, 2, 0, 16);
    E29_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E29_TEX_B[0], 32, 124, 2, 0, 16);
    F32(E29_JOB_A, 48) = s1st_tex_addr(E29_TEX_A[0]);
    F32(E29_JOB_B, 48) = s1st_tex_addr(E29_TEX_B[0]);
    ef_dsp_new(17, E29_JOB_FLICK, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(17, E29_JOB_FLICK, (u32)fx_dsp_flicker4);
    s1st_dsp_job_chain(34, E29_JOB_A, 0);
    s1st_dsp_job_chain(34, E29_JOB_B, 0);
    for (i = 0; i <= 4; i++) {
        E29_TEX_A[1 + i] = ef_handle_new();
        ef_tex_part(E29_TEX_A[1 + i], E29_TEX_A[0], 24 * i, 24, 2);
    }
    for (i = 0; i <= 4; i++) {
        E29_TEX_B[1 + i] = ef_handle_new();
        ef_tex_part(E29_TEX_B[1 + i], E29_TEX_B[0], 24 * i, 24, 2);
    }
    for (i = 0, q = E29_CONE_POLY; i <= 39; i++, q++) {
        b = i / 8 * 8;
        m = i % 8;
        q->v[3] = b + m;
        q->v[2] = b + (m + 1) % 8;
        q->v[1] = b + (m + 1) % 8 + 8;
        q->v[0] = b + m + 8;
    }
    o = E29_CONE_OBJ;
    o->pts = (u32)E29_CONE_PTS;
    o->npts = 48;
    o->polys = (u32)E29_CONE_POLY;
    o->npolys = 40;
    o->attrs = (u32)E29_CONE_ATTR;
    for (i = 0, at = E29_CONE_ATTR; i <= 39; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = i & 1 ? E29_TEX_B[5 - i / 8] : E29_TEX_A[5 - i / 8];
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, r = 0; i <= 5; i++, r += 0x20000)
        for (j = 0, a = 0; j <= 7; j++, a += 0x2000) {
            E29_CONE_PTS[i * 8 + j][2] = i * 0x190000;
            E29_CONE_PTS[i * 8 + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E29_CONE_PTS[i * 8 + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
        }
    fx_pal_fire(0);
    fx_pal_fire(1);
    for (i = 0; i <= 7; i++) {
        E29_STRIP15[i] = ef_handle_new();
        ef_tex_part(E29_STRIP15[i], E29_TEX_A[0], 15 * i, 15, 2);
    }
    for (i = 0, o = E29_RIB_OBJ; i <= 3; i++, o++) {
        o->pts = (u32)E29_RIB_PTS[i];
        o->npts = 18;
        o->polys = (u32)E29_RIB_POLY;
        o->npolys = 8;
        o->attrs = (u32)E29_RIB_ATTR;
    }
    for (i = 0, at = E29_RIB_ATTR; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = E29_STRIP15[7 - i];
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 34;
    }
    for (i = 0, q = E29_RIB_POLY; i <= 7; i++, q++) {
        q->v[0] = 2 * i;
        q->v[1] = 2 * i + 1;
        q->v[2] = 2 * i + 2;
        q->v[3] = 2 * i + 3;
    }
}

/* variant 5: the near side's colour ramps 16-31 set to a grey ramp (2k - 16, 0-31), its items made flat */
ORIG(0x0604C284) void e29_ramps_near(void)
{
    s32 k, c;
    for (k = 16; k <= 31; k++)
        x014_ramp_set(k, E29_RAMP);
    for (k = 0; k <= 31; k++) {
        c = k * 2 - 16;
        if (c > 31)
            c = 31;
        if (c < 0)
            c = 0;
        c &= 31;
        E29_RAMP[k] = c << 10 | c << 5 | c | 0x8000;
    }
    x014_model_items(EF_SIDE0, E29_ATTR_FLAT);
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code; the glow (variant 1),
 * the ring, the streak, the cone and ribbons; the camera's angles kept; by the variant X014's 0x0609D36A (3), the near
 * side's ramps and the lights (5, 6). -1 if it ran already */
ORIG(0x0604C308) s32 e29_start(void)
{
    if (E29V->started)
        return -1;
    E29V->started = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 1)
        e29_glow_init();
    e29_ring_init();
    e29_streak_init();
    e29_cone_init();
    ef_after_begin();
    if (ef_variant == 3)
        EF_VAR126 = 0x28C;
    if (ef_variant == 5) {
        e29_ramps_near();
        ef_light_set(0xB333, 0xB333, 0xB333);
        ef_light_rgb(0xB333, 0xB333, 0xB333);
    }
    if (ef_variant == 6) {
        ef_light_set(0x3333, 0x3333, 0x8000);
        ef_light_rgb(0x3333, 0x3333, 0x8000);
    }
    return 0;
}

/* the frame task (ef_begin adds it): by the variant (the file's header). s0: X014's word for the near side's model */
ORIG(0x0604C3EC) void e29_main_task(void)
{
    E29Vars *e = E29V;
    u8 **s0 = (u8 **)X014_VAR(95), *sc;
    s16 rgb[3];
    s32 v = ef_variant, n, *hits;
    s16 *flash, *back;

    if (v == 1) {
        fx_glow_draw2();
        if (e->spin_t == -1 && F8(*s0, 0xEE)) {
            rgb[0] = 0x80;
            rgb[1] = 0;
            rgb[2] = 0x80;
            e->spin_t = 60;
            F8(*s0, 0x100) = 1;
            s1st_fade(95, 30, rgb);
        }
        if (e->spin_t <= 0)
            return;
        n = ++e->spin_n;
        e->spin_t--;
        n = sgl_sin((s16)(n << 11));
        F16(*s0, 58) = F16(*s0, 58) + 0x1600 + n / 32;
        if (e->spin_t)
            return;
        F8(*s0, 0xF1) = x014_hit_count(*s0, EF_ANIM0);
        F8(*s0, 0x100) = 0;
        x014_place(1, 0);
        return;
    }
    if (v == 2) {
        hits = &e->hits2;
        flash = e->flash2;
        back = e->back2;
    } else if (v == 3) {
        if (F8(*s0, 0xF7))
            F8(*s0, 0xF1)++;
        return;
    } else if (v == 4) {
        if (!e->yaw4_set) {
            e->yaw4_set = 1;
            e->yaw4 = (s16)ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
        }
        if (F8(*s0, 0xF7))
            F8(*s0, 0xF1) = 1;
        if (F8(*s0, 0xEA))
            e->cam4 = 1;
        if (!e->cam4)
            return;
        x014_fit_clear();
        ef_fit_both();
        E29_PITCH4 = -0xE38;
        ef_cam_clamp(-0xE38, 0x888, (s16)e->yaw4, 0x7D2);
        x014_cam_fit(-0x320000);
        ef_cam_ease(0x1999, 0, 0x640000);
        F8(EF_SCENE, 28) = 1;
        e->yaw4 += 0x16C;
        return;
    } else if (v == 5) {
        sc = EF_SCENE;
        F32(sc, 0) = ef_centre[0] + sgl_mulfx(sgl_sin((s16)(e->t5 << 12)), 0x1F40000);
        F32(sc, 4) = sgl_mulfx(sgl_sin((s16)(e->t5 * 0x900)), 0x1F40000) - 0x320000;
        F32(sc, 8) = ef_centre[2] + sgl_mulfx(sgl_cos((s16)(e->t5 << 12)), 0x1F40000);
        F8(sc, 24) = 1;
        e->t5 += 3;
        hits = &e->hits5;
        flash = e->flash5;
        back = e->back5;
    } else {
        if (v != 6)
            return;
        if (F8(*s0, 0xF7))
            F8(*s0, 0xF1) = 1;
        x014_fit_clear();
        ef_fit_both();
        ef_cam_clamp(0, 0x888, 0x6AAA, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
        F8(EF_SCENE, 28) = 1;
        return;
    }
    /* variants 2, 5: at the last hit a white flash for a frame, back in 120 frames; the hits counted */
    if (!F8(*s0, 0xF7))
        return;
    n = ++*hits;
    if (n != x014_hit_count(*s0, EF_ANIM0))
        return;
    s1st_fade(95, 1, flash);
    s1st_fade(95, 120, back);
    F8(*s0, 0xF1) = *hits;
}

/* the end (stub 2): 30 frames (variant 1 drawing the glow each), ef_end_fade2; 0 */
ORIG(0x0604C7D4) s32 e29_end(void)
{
    s32 i;
    if (ef_variant == 1)
        for (i = 0; i < 30; i++) {
            fx_glow_draw2();
            s1st_frame_wait(1);
        }
    else
        s1st_frame_wait(30);
    ef_end_fade2();
    return 0;
}
