/* The specials' effect type 15 (EFFECT.BIN block 47: ef_variant 1 Soul Blast; 2 Fool Prayer, Soul Grapple; 4 Dragon
 * Breath, Volcano; 5 Demon Breath; 6 Expander; 7 Muzzle Blast; tools/decomp/effects.py, the library in lib_effect.c
 * and lib_fx.c): a flickering tube from the near side towards the target. The start waits for the near side's hit
 * (ef_hit_wait; with variant 9 up (not the specials') the magic circle, ef_start, and the variant less 8) and makes
 * two flickering textures A and B (32 x 124, fx_dsp_flicker4) cut in ten 12-row strips, the tube (80 quads round 11
 * rings of 8 points, A and B in turn round a ring, the strip by the band: 0x14A0, 0x4100, dir 2), 128 fire colours by
 * the variant at CRAM 0x180 and their map, the lights (0.6, 0.4, 0.4; variant 2 0.4, 0.4, 0.6). The frame task: the
 * near side's point 17 (variant 7 its part 36, else 32; variant 6 part 34) as the centre, the target's centre, the
 * near side held (+0x100); variants 5 and 7 (6) from the near side's cast moment (+0xEA) the camera fitted round both
 * sides heading 160 (150) degrees, x014_cam_fit -30.0 (0), eased by 0.1; variants 4, 5, 7 sound 0x21A at a hit
 * (+0xF7). At the near side's hit event (+0xEE) the tube fires once: sound 0x265 with variants 1, 2 and 6, the
 * colour ramps by e47_ramp, and it shows for 35 frames (variants 1, 2 60, 50 for unit 57; variant 6 110), the hits
 * landing (+0xF1) as it ends. While it shows: variant 7 holds the near side's animation from its hit event until
 * the hits land; variant 6 (Expander) after 21 frames shrinks the far side (1 - 0.6 n/90) and swells the near side
 * (1 + 3 n/90, y 0.9 of it), the end easing both back over 8 frames (to 7/8 of the way); the scene's light circles
 * the target 100.0 out at a height of 50.0 (+2 a frame); the tube is built in the view from the near side towards
 * the target (ef_view 2), stood along it and spinning (+0xA8 a frame), full size in 16 frames: ring j's radius 5j
 * (variants 4, 5, 7: a cone, rings half the distance x the growth apart) or 3 (2 + a wave) sin(j x 0xBA2) (a
 * wobbling spindle, rings a tenth of the distance x the square root of the growth apart); points under the floor at
 * 2 (cos(y / 8) - 1). With variant 9 up the glow as well (fx_glow_draw2; red-orange, else blue, cycled back), the
 * camera fitted round both sides turning a little each frame, nothing until the circle is complete, and the tube
 * then shows until the end. The end (stub 2): variant 6's scales back, ef_end_fade (variant 9 up) or ef_end_fade2. */
#include "effect.h"

typedef struct {
    u8 started;                     /* 0x0604C968: the start ran (once only) */
    s32 left;                       /* 0x0604C96C: the tube's frames left (0: not shown) */
    s32 fit_t;                      /* 0x0604C970: variant 9 up: the camera's fit frames */
    s16 yaw;                        /* 0x0604C974: its heading (the camera's at first, then turning) */
    u8 yaw_set;                     /* 0x0604C976 */
    u8 cast;                        /* 0x0604C977: variants 5, 7: the near side's cast moment seen */
    s32 cam_t;                      /* 0x0604C978: their camera's frames */
    u8 cast6;                       /* 0x0604C97C: variant 6's */
    s32 cam6_t;                     /* 0x0604C980 */
    s16 state6;                     /* 0x0604C984: variant 6: 0 waiting, 1 scaling */
    s32 wait6;                      /* 0x0604C988: its wait (21 frames) */
    s32 n6;                         /* 0x0604C98C: and the scaling's frames */
    s32 orbit_t;                    /* 0x0604C990: the scene's light circling the target (+2 a frame) */
    s16 spin;                       /* 0x0604C994: the tube's turn */
    s32 grow_t;                     /* 0x0604C998: its growth's frames (1.0 at 15) */
} E47Vars;
#define E47V            ((E47Vars *)0x0604C968)

#define E47_JOB_GRID    0x0604C860                  /* DSP job records: the glow's grid (17; e47_dsp_grid) */
#define E47_JOB_TEX     0x0604C888                  /* the glow's texture (34; +48 its VDP1 address) */
#define E47_JOB_FLICK   0x0604C8C8                  /* textures A and B's flicker (17; fx_dsp_flicker4) */
#define E47_JOB_A       0x0604C8F0                  /* texture A's (34; +48 its VDP1 address) */
#define E47_JOB_B       0x0604C92C                  /* texture B's */
#define E47_HOOK        ((u16 *)0x0604CE8C)         /* the glow's hook command (VDP1) */
#define E47_GRID        ((s16 (*)[2])0x0604CECC)    /* the glow's DSP job's 16 x 16 entries */
#define E47_GRID_B      ((s16 (*)[2])0x0604D2CC)    /* (a second table, set once) */
#define E47_GLOW_PAL    ((u16 *)0x0604D7CC)         /* the glow's colours (CRAM 0x200) */
#define E47_FIRE_PAL    ((u16 *)0x0604D8CC)         /* the fire colours (CRAM 0x180) */
#define E47_TEX_A       ((u16 *)0x0604F9CC)         /* texture A's handle, [1-10] its 12-row strips */
#define E47_TEX_B       ((u16 *)0x0604F9E4)         /* texture B's */
#define E47_FIRED       (*(u8 *)0x0604F9FC)         /* the tube fired */
#define E47_BIG         (*(u8 *)0x0604F9FD)         /* variant 9 up: the circle and the glow */
#define E47_GLOW_TEX    (*(u16 *)0x0604FA40)        /* the glow's texture handle */
#define E47_ATTR        ((EfAttr *)0x0604FA50)      /* 80 */
#define E47_OBJ         ((EfObj *)0x0604FE10)
#define E47_FIRE_MAP    ((u16 *)0x0604FE30)         /* the fire colours' indices (0 for black) */
#define E47_POLY        ((EfPoly *)0x06050030)      /* 80 */
#define E47_PTS         ((s32 (*)[3])0x06050670)    /* 11 rings x 8 points */

#define E47_TARGET(m)   ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */

/* a DSP job's callback (the glow's grid; fx_dsp_grid16c without the variant): the first call sets the 16 x 16 entries
 * ({0, 0}; the second table {255, 1000}, {128, 0} in the last column); later calls a random height (0-7 << 8) into
 * entry 0, times n x 0x222 (up to 1.0) */
ORIG(0x0604B0AC) void e47_dsp_grid(u32 rec, s32 n)
{
    s32 i, j, k = 0, s;
    if (!n) {
        for (i = 0; i <= 15; i++)
            for (j = 0; j <= 15; j++, k++) {
                E47_GRID[k][0] = 0;
                E47_GRID[k][1] = 0;
                if (j == 15) {
                    E47_GRID_B[k][0] = 0x80;
                    E47_GRID_B[k][1] = 0;
                } else {
                    E47_GRID_B[k][0] = 0xFF;
                    E47_GRID_B[k][1] = 0x3E8;
                }
            }
        return;
    }
    s = n * 0x222;
    if (s > 0xFFFF)
        s = 0x10000;
    E47_GRID[0][1] = sgl_mulfx((sgl_rand16() & 7) << 8, s);
}

/* the glow's set-up (variant 9 up; e48_glow_init's kin): the hook command (a 320 x 240 polygon), the glow's texture
 * (224 x 64) and its DSP jobs (the colour cycle backwards, fx_cycle_back), 128 colours to CRAM 0x200 from the middle
 * out (k): a = k - 88, b = k - 96, each 0-31; variant 1 red a, green b/2, blue b; the others red b/2, green b, blue a */
ORIG(0x0604B1A4) void e47_glow_init(void)
{
    u16 *c = E47_HOOK;
    s32 i, k, a, b;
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
    E47_GLOW_TEX = ef_handle_new();
    F32(E47_JOB_TEX, 48) = s1st_tex_set(E47_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E47_JOB_GRID, (u32)e47_dsp_grid, 1);
    s1st_dsp_job_chain(34, E47_JOB_TEX, (u32)fx_cycle_back);
    fx_cycle_back();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        a = k - 88;
        if (a < 0)
            a = 0;
        if (a > 31)
            a = 31;
        b = k - 96;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        if (ef_variant == 1)
            E47_GLOW_PAL[i] = b << 10 | (b / 2) << 5 | a | 0x8000;
        else
            E47_GLOW_PAL[i] = a << 10 | b << 5 | b / 2 | 0x8000;
    }
    s1st_cram_queue((u32)E47_GLOW_PAL, 0x200, 0x80);
}

/* a colour ramp (for ef_ramps_fn, at the fire): even k 3k/2 (at most 31) in red and blue, k in green; odd k k/4 in
 * blue, k/2 in green, k in red (variant 2: red and blue swapped) */
ORIG(0x0604B5C0) s32 e47_ramp(s32 k)
{
    s32 h;
    if ((k & 1) > 0) {
        if (ef_variant == 2)
            return (k & 31) << 10 | (k / 2 & 31) << 5 | (k / 4 & 31) | 0x8000;
        return (k / 4 & 31) << 10 | (k / 2 & 31) << 5 | (k & 31) | 0x8000;
    }
    h = k * 3 / 2;
    if (h > 31)
        h = 31;
    h &= 31;
    return h << 10 | (k & 31) << 5 | h | 0x8000;
}

/* the fire colours (map 0): 128 to CRAM 0x180, three waves along the ramp, each 16 (1 + cos/sin): blue (+0x600 a
 * colour) + 8, green (+0x200), red (sin, +0x680) + 8; variant 2 without red; variant 4 a ramp instead (blue i - 96
 * from 97, green (2i - 192), red (3i - 255)/2); variants 5 and 7 the waves without the 8s; each 0-31, black 0. With
 * map their indices into the map: (i + 0x7F) << 8 | i + 0x80 (0x8080 for 0), 0 for black (fx_pal_fire's) */
ORIG(0x0604B68C) void e47_pal_fire(s32 map)
{
    s32 i, a1 = 0, a2 = 0, a3 = 0, u = -0xFF, v = -0xC0, r, g, b, c;
    if (map) {
        for (i = 0; i <= 127; i++) {
            if (!E47_FIRE_PAL[i])
                E47_FIRE_MAP[i] = 0;
            else if (i)
                E47_FIRE_MAP[i] = (i + 0x7F) << 8 | (i + 0x80);
            else
                E47_FIRE_MAP[i] = 0x8080;
        }
        return;
    }
    for (i = 0; i <= 127; i++) {
        b = sgl_mulfx(16, sgl_cos((s16)a3) + 0x10000) + 8;
        g = sgl_mulfx(16, sgl_cos((s16)a2) + 0x10000);
        r = sgl_mulfx(16, sgl_sin((s16)a1) + 0x10000) + 8;
        if (ef_variant == 2) {
            b = sgl_mulfx(16, sgl_cos((s16)a3) + 0x10000) + 8;
            g = sgl_mulfx(16, sgl_cos((s16)a2) + 0x10000);
            r = 0;
        }
        if (ef_variant == 4) {
            b = i > 96 ? i - 96 : 0;
            g = v < 0 ? 0 : v > 31 ? 31 : v;
            r = u / 2;
        }
        if (ef_variant == 5 || ef_variant == 7) {
            b = sgl_mulfx(16, sgl_cos((s16)a3) + 0x10000);
            g = sgl_mulfx(16, sgl_cos((s16)a2) + 0x10000);
            r = sgl_mulfx(16, sgl_sin((s16)a1) + 0x10000);
        }
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        if (c == 0x8000)
            c = 0;
        E47_FIRE_PAL[i] = c;
        a1 += 0x680;
        a2 += 0x200;
        a3 += 0x600;
        u += 3;
        v += 2;
    }
    s1st_cram_queue((u32)E47_FIRE_PAL, 0x180, 0x80);
}

/* the effect's start (stub 0; once): the variant from X014's effect code (bits 8-11, + 1), variant 9 up the magic
 * circle (ef_start, the variant less 8, the glow), else the wait for the near side's hit; textures A and B (32 x 124)
 * with their DSP jobs and the flicker job, ten 12-row strips of each; the tube's quads (ring row r, corner c: r + c,
 * r + c + 1 (mod 8), and those + 8 on the next ring), object and attributes; its points (rings of radius 15.0, 25.0
 * apart up); the fire colours and their map; the lights. -1 if it ran already */
ORIG(0x0604BA2C) s32 e47_start(void)
{
    E47Vars *e = E47V;
    s16 *code = &EF_CODE;
    s32 i, j, a, r, c;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    s32 *p;
    ef_variant = (*code >> 8) & 15;
    if (ef_variant < 0)
        ef_variant = 0;
    if (ef_variant > 15)
        ef_variant = 15;
    ef_variant++;
    E47_BIG = ef_variant > 8;
    if (e->started)
        return -1;
    e->started = 1;
    if (E47_BIG)
        ef_start(*code);
    else
        ef_hit_wait(*code);
    if (ef_variant > 8)
        ef_variant -= 8;
    if (E47_BIG)
        e47_glow_init();
    E47_FIRED = 0;
    E47_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E47_TEX_A[0], 32, 124, 2, 0, 16);
    E47_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E47_TEX_B[0], 32, 124, 2, 0, 16);
    F32(E47_JOB_A, 48) = s1st_tex_addr(E47_TEX_A[0]);
    F32(E47_JOB_B, 48) = s1st_tex_addr(E47_TEX_B[0]);
    ef_dsp_new(17, E47_JOB_FLICK, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(17, E47_JOB_FLICK, (u32)fx_dsp_flicker4);
    s1st_dsp_job_chain(34, E47_JOB_A, 0);
    s1st_dsp_job_chain(34, E47_JOB_B, 0);
    for (i = 1; i <= 10; i++) {
        E47_TEX_A[i] = ef_handle_new();
        ef_tex_part(E47_TEX_A[i], E47_TEX_A[0], (i - 1) * 12, 12, 2);
    }
    for (i = 1; i <= 10; i++) {
        E47_TEX_B[i] = ef_handle_new();
        ef_tex_part(E47_TEX_B[i], E47_TEX_B[0], (i - 1) * 12, 12, 2);
    }
    for (i = 0, q = E47_POLY; i <= 79; i++, q++) {
        r = i / 8 * 8;
        c = i % 8;
        q->v[3] = r + c;
        q->v[2] = r + (c + 1) % 8;
        q->v[1] = r + (c + 1) % 8 + 8;
        q->v[0] = r + c + 8;
    }
    o = E47_OBJ;
    o->pts = (u32)E47_PTS;
    o->npts = 88;
    o->polys = (u32)E47_POLY;
    o->npolys = 80;
    o->attrs = (u32)E47_ATTR;
    for (i = 0, t = E47_ATTR; i <= 79; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = i & 1 ? E47_TEX_B[10 - i / 8] : E47_TEX_A[10 - i / 8];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (j = 0; j <= 10; j++)
        for (i = 0, a = 0; i <= 7; i++, a += 0x2000) {
            p = E47_PTS[j * 8 + i];
            p[1] = -j * 0x190000;
            p[0] = sgl_mulfx(sgl_cos((s16)a), 0xF0000);
            p[2] = sgl_mulfx(sgl_sin((s16)a), 0xF0000);
        }
    e47_pal_fire(0);
    e47_pal_fire(1);
    if (ef_variant == 2) {
        ef_light_set(0x6666, 0x6666, 0x9999);
        ef_light_rgb(0x6666, 0x6666, 0x9999);
    } else {
        ef_light_set(0x9999, 0x6666, 0x6666);
        ef_light_rgb(0x9999, 0x6666, 0x6666);
    }
    return 0;
}

/* the frame task (ef_begin adds it): see the header. Nothing is drawn while the tube is not shown (and, variant 9 up,
 * until the circle is complete) */
ORIG(0x0604BDF4) void e47_main_task(void)
{
    E47Vars *e = E47V;
    u8 **side0 = (u8 **)X014_VAR(95);
    u8 *m;
    s32 v, j, i, a, x, w, s, sc, d, dist;
    s32 *p;
    ef_near_point(ef_centre);
    if (E47_BIG) {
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
    }
    x014_model_pt(*side0, 17, ef_centre);
    if (ef_variant == 7) {
        if (x014_part_count(*side0, 36))
            x014_model_pt(*side0, 36, ef_centre);
        else if (x014_part_count(*side0, 32))
            x014_model_pt(*side0, 32, ef_centre);
    }
    if (ef_variant == 6)
        x014_model_pt(*side0, 34, ef_centre);
    m = EF_SIDE1;
    if (E47_TARGET(m))
        ef_far_point(ef_mid);
    else
        x014_model_mid(*side0, ef_mid);
    F8(*side0, 0x100) = 1;
    v = ef_variant;
    if (v == 5 || v == 7) {
        if (F8(*side0, 0xEA))
            e->cast = 1;
        if (e->cast) {
            x014_fit_clear();
            ef_fit_both();
            if (!e->cam_t)
                ef_after_begin();
            ef_cam_clamp(0, 0x888, 0x71C7, 0x7D2);
            x014_cam_fit(-0x1E0000);
            ef_cam_ease(0x1999, 0, 0x640000);
            F8(EF_SCENE, 28) = 1;
            e->cam_t++;
        }
    }
    if (ef_variant == 6) {
        if (F8(*side0, 0xEA))
            e->cast6 = 1;
        if (e->cast6) {
            x014_fit_clear();
            ef_fit_both();
            if (!e->cam6_t)
                ef_after_begin();
            ef_cam_clamp(0, 0x888, 0x6AAA, 0x7D2);
            x014_cam_fit(0);
            ef_cam_ease(0x1999, 0, 0x640000);
            F8(EF_SCENE, 28) = 1;
            e->cam6_t++;
        }
    }
    if (E47_BIG) {
        if (ef_circle_t <= 15)
            return;
        ef_stage_requeue();
    }
    v = ef_variant;
    if ((v == 4 || v == 5 || v == 7) && F8(*side0, 0xF7))
        ef_sound_once(0x21A, 2);
    if ((F8(*side0, 0xEE) || E47_BIG) && !E47_FIRED) {
        E47_FIRED = 1;
        e->left = 35;
        if (ef_variant == 1 || ef_variant == 2) {
            ef_sound_once(0x265, 2);
            e->left = 60;
            if (F16(*side0, 68) == 57)
                e->left = 50;
        }
        if (ef_variant == 6) {
            ef_sound_once(0x265, 2);
            e->left = 110;
        }
        if (E47_BIG)
            e->left = 99999;
        ef_ramps_fn(e47_ramp);
    }
    if (!e->left)
        return;
    if (!--e->left)
        F8(*side0, 0xF1) = 1;
    if (ef_variant == 7) {
        if (F8(*side0, 0xEE))
            x014_anim_speed(*side0, 0);
        if (F8(*side0, 0xF1))
            x014_anim_speed(*side0, 0x10000);
    }
    if (ef_variant == 6) {
        if (!e->state6) {
            if (e->wait6++ == 20)
                e->state6 = 1;
        } else if (e->state6 == 1) {
            s = ++e->n6 * -0x999A / 90 + 0x10000;
            x014_model_scale(EF_FAR, s, sgl_mulfx(s, 0xE666), s);
            s = e->n6 * 0x30000 / 90 + 0x10000;
            x014_model_scale(*side0, s, sgl_mulfx(s, 0xE666), s);
        }
    }
    a = (s16)(e->orbit_t << 12);
    F32(EF_SCENE, 12) = ef_mid[0] + sgl_mulfx(sgl_cos(a), 0x640000);
    F32(EF_SCENE, 16) = -0x320000;
    F32(EF_SCENE, 20) = ef_mid[2] + sgl_mulfx(sgl_sin(a), 0x640000);
    F8(EF_SCENE, 25) = 1;
    e->orbit_t += 2;
    sc = e->grow_t * 0x1111;
    if (sc > 0x10000)
        sc = 0x10000;
    e->grow_t++;
    dist = ef_view(2, 0);
    sgl_rot_x(0x4000);
    sgl_rot_y(e->spin);
    for (j = 0; j <= 10; j++) {
        s1st_15620();
        v = ef_variant;
        if (v == 4 || v == 5 || v == 7)
            x = j * 5 << 16;
        else {
            w = (sgl_sin((s16)(e->grow_t * 0x1200 + j * 0x2F00)) + 0x20000) * 3;
            x = sgl_mulfx(sgl_sin((s16)(j * 0xBA2)), w);
        }
        sgl_matrix_scale(x, 0, x);
        sgl_matrix_scale(sc, sc, sc);
        for (i = 0, a = 0; i <= 7; i++, a += 0x2000) {
            p = E47_PTS[j * 8 + i];
            s = sgl_sin((s16)a);
            sgl_transform_point(sgl_cos((s16)a), 0, s, p);
            if (p[1] >= 0)
                p[1] = sgl_mulfx(0x20000, sgl_cos((s16)(p[1] >> 3)) - 0x10000);
        }
        s1st_15650();
        v = ef_variant;
        if (v == 4 || v == 5 || v == 7)
            d = sgl_mulfx(dist, sc / 2);
        else {
            d = sgl_mulfx(dist, 0x1999);
            d = sgl_mulfx(sgl_sqrt8(sc), d);
        }
        sgl_translate(0, d, 0);
    }
    e->spin += 0xA8;
    s1st_15650();
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_cmd_queue_obj((u32)E47_OBJ);
    ef_view(0, 1);
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): variant 6 frees the near side (+0x100) and eases both sides' scales (+44) back towards 1.0 (y 0.9
 * of it) over 8 frames, i/8 of the way each (the last 7/8); ef_end_fade with variant 9 up, else ef_end_fade2; 0 */
ORIG(0x0604C5E8) s32 e47_end(void)
{
    u8 **side0 = (u8 **)X014_VAR(95);
    u8 *n, *m;
    s32 i, a, b, s;
    if (ef_variant == 6) {
        n = *side0;
        m = EF_SIDE1 ? EF_SIDE1 : n;
        a = F32(n, 44);
        b = F32(m, 44);
        F8(n, 0x100) = 0;
        for (i = 0; i <= 7; i++) {
            s = a + (0x10000 - a) * i / 8;
            x014_model_scale(*side0, s, sgl_mulfx(s, 0xE666), s);
            s = b + (0x10000 - b) * i / 8;
            x014_model_scale(EF_FAR, s, sgl_mulfx(s, 0xE666), s);
            s1st_frame_wait(1);
        }
    }
    if (E47_BIG)
        ef_end_fade();
    else
        ef_end_fade2();
    return 0;
}
