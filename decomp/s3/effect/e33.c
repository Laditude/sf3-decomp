/* Tornado (EFFECT.BIN block 33; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the magic circle
 * and the usual start (ef_start), a glow round the near side, the wind's colours cycling, twelve pieces of debris
 * (kites round random points) on two flickering textures (variant 2 up; variant 1 a small 8 x 8 one and the wind
 * ramp), an object of 64 quads; the frame task lifts the target (spinning, or tumbling from variant 3) and draws the
 * debris in a rising column. Variant: ef_variant (the level + 1). */
#include "effect.h"

typedef struct {
    u8 started;                     /* 0x0604CB74: the start ran (once only) */
    s32 cyc;                        /* 0x0604CB78: the wind colours' cycle (e33_pal(1)) */
    s32 light_t;                    /* 0x0604CB7C: the light's pulse (+0x900 a frame) */
    s32 pad80;
    s32 fit_t;                      /* 0x0604CB84: the main task's frames over a target */
    s16 yaw;                        /* 0x0604CB88: the fit's y angle */
    u8 snd;                         /* 0x0604CB8A: the sound 0x21B to play */
    s32 spin;                       /* 0x0604CB8C: the debris column's frames (with the circle complete) */
    s32 grow;                       /* 0x0604CB90: x 1.1 + 1 a frame (0 while spin is; read by nothing) */
    s32 wob;                        /* 0x0604CB94: the lifted target's frames */
} E33Vars;
#define E33V            ((E33Vars *)0x0604CB74)

#define E33_JOB_GRID    0x0604CA68                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E33_JOB_TEX     0x0604CA90                  /* its texture (34; +48 its VDP1 address) */
#define E33_PAL_POS     (*(s32 *)0x0604CAD0)        /* e33_pal(1)'s cycle position */
#define E33_JOB_FLICK   0x0604CAD4                  /* the textures' flicker (17; fx_dsp_flicker2) */
#define E33_JOB_A       0x0604CAFC                  /* texture A's (34; +48 its VDP1 address) */
#define E33_JOB_B       0x0604CB38                  /* texture B's */
#define E33_HOOK        ((u16 *)0x0604D088)         /* the glow's hook command (VDP1) */
#define E33_GLOW_PAL    ((u16 *)0x0604D9C8)         /* the glow's colours (CRAM 0x200) */
#define E33_TEX_A       ((u16 *)0x0604DAC8)         /* texture A (64 x 124), its upper 120 rows, 4 strips of 31 */
#define E33_TEX_B       ((u16 *)0x0604DAD8)         /* texture B, the same */
#define E33_CYCLED      ((u16 *)0x0604DAE8)         /* the wind colours' indices, cycled */
#define E33_PAL         ((u16 *)0x0604DBE8)         /* the wind colours (CRAM 0x180) */
#define E33_GLOW_TEX    (*(u16 *)0x0604FD70)        /* the glow's texture handle */
#define E33_DEBRIS_PTS  ((s32 (*)[3])0x0604FDA0)    /* 12 pieces x 4 points */
#define E33_SMALL_TEX   (*(s32 *)0x0604FFE0)        /* variant 1's 8 x 8 texture (fx_quads64_init's) */
#define E33_DEBRIS_OBJ  ((EfObj *)0x0604FFF0)
#define E33_DEBRIS_POLY ((EfPoly *)0x06050010)      /* 12 */
#define E33_TARGET_POS  ((s32 *)0x06050900)         /* the far side's position at the start */
#define E33_DEBRIS_ATTR ((EfAttr *)0x06050910)      /* 12 */

#define E33_TARGET(m)   ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */
#define E33_ABS(x)      ((x) >= 0 ? (x) : -(x))     /* (the original's evaluates x twice) */

/* the glow's set-up (fx_glow_init_ice's with other colours): the hook command (a 320 x 240 polygon), the glow's
 * texture (224 x 64) and its DSP jobs (the colour cycle with variant 4), 128 colours (a ramp from the middle out: k -
 * 96 in blue, (k - 64)/2 in green, 2(k - 96) in red, each x 3/4) to CRAM 0x200 */
ORIG(0x0604B1BC) void e33_glow_init(void)
{
    u16 *c = E33_HOOK;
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
    E33_GLOW_TEX = ef_handle_new();
    F32(E33_JOB_TEX, 48) = s1st_tex_set(E33_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E33_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E33_JOB_TEX, ef_variant == 4 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        r = k > 96 ? k - 96 : 0;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = (k - 64) / 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        E33_GLOW_PAL[i] = (r * 3 / 4 & 31) << 10 | (b * 3 / 4 & 31) << 5 | (g * 3 / 4 & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E33_GLOW_PAL, 0x200, 0x80);
}

/* the wind colours. cycle 0: 128 to CRAM 0x180, i (with variant 4: 127 down to 64, then 64 up) as a sine's angle
 * (i << 10): 32 - |32 sin| in green and red, 5 less in blue; those not bright (fx_lum up to 0x4CCB) black. cycle 1:
 * the indices from the cycle position on, (0x180 + k) in both bytes where colour k isn't black, else 0 */
ORIG(0x0604B5C8) void e33_pal(s32 cycle)
{
    s32 i, k, v, b, g, r, c;
    if (!cycle) {
        for (i = 0; i <= 127; i++) {
            k = ef_variant == 4 ? (i > 63 ? i : 127 - i) : i;
            k = (s16)(k << 10);
            v = 32 - E33_ABS(sgl_mulfx(32, sgl_sin(k)));
            g = b = v;
            r = v - 5;
            if (b > 31)
                b = 31;
            if (b < 0)
                b = 0;
            if (v > 31)
                g = 31;
            if (g < 0)
                g = 0;
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            c = (r & 31) << 10 | (g & 31) << 5 | (b & 31) | 0x8000;
            if (fx_lum(c) <= 0x4CCB)
                c = 0;
            E33_PAL[i] = c;
        }
        s1st_cram_queue((u32)E33_PAL, 0x180, 0x80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        k = (i + E33_PAL_POS) & 127;
        E33_CYCLED[i] = E33_PAL[k] ? (k + 0x180) << 8 | (k + 0x180) : 0;
    }
}

/* the debris: (variant 2 up) the wind colours, textures A and B (64 x 124) and their DSP jobs (the flicker), each's
 * upper 120 rows and 4 strips of 31 rows; (variant 1) the wind ramp and an 8 x 8 texture from a table (127 + 2(16 -
 * row - column)). 12 quads at order 70 (texture A's strips, variant 1 the small one) over 12 pieces of 4 points: a
 * kite at a random angle a (its ends at a and a + 30 degrees, the middle two at a + 10 degrees, 0.4 in or out (even
 * pieces) or up and down (odd ones)), 5 + 20 random out, up to 2 random down */
ORIG(0x0604B8D8) void e33_debris_init(void)
{
    u8 tex[64];
    s32 i, j, k, q, a, h, r, b;
    EfPoly *pl;
    EfAttr *t;
    EfObj *o;
    s32 *p;
    if (ef_variant > 1) {
        e33_pal(0);
        E33_TEX_A[0] = ef_handle_new();
        s1st_tex_set(E33_TEX_A[0], 64, 124, 2, 0, 16);
        E33_TEX_B[0] = ef_handle_new();
        s1st_tex_set(E33_TEX_B[0], 64, 124, 2, 0, 16);
        F32(E33_JOB_A, 48) = s1st_tex_addr(E33_TEX_A[0]);
        F32(E33_JOB_B, 48) = s1st_tex_addr(E33_TEX_B[0]);
        ef_dsp_new(17, E33_JOB_FLICK, (u32)fx_dsp_flicker2, 1);
        s1st_dsp_job_chain(34, E33_JOB_A, 0);
        s1st_dsp_job_chain(34, E33_JOB_B, 0);
        E33_TEX_A[1] = ef_handle_new();
        ef_tex_part(E33_TEX_A[1], E33_TEX_A[0], 0, 120, 2);
        E33_TEX_B[1] = ef_handle_new();
        ef_tex_part(E33_TEX_B[1], E33_TEX_B[0], 0, 120, 2);
        for (i = 0; i <= 3; i++) {
            E33_TEX_A[2 + i] = ef_handle_new();
            ef_tex_part(E33_TEX_A[2 + i], E33_TEX_A[0], i * 31, 31, 2);
        }
        for (i = 0; i <= 3; i++) {
            E33_TEX_B[2 + i] = ef_handle_new();
            ef_tex_part(E33_TEX_B[2 + i], E33_TEX_B[0], i * 31, 31, 2);
        }
    } else {
        fx_ramp_wind();
        for (i = 0, k = 0; i <= 7; i++)
            for (j = 0; j <= 7; j++, k++)
                tex[k] = (16 - (i + j)) * 2 + 127;
        E33_SMALL_TEX = ef_handle_new();
        s1st_tex_set(E33_SMALL_TEX, 8, 8, 2, (u32)tex, 16);
    }
    for (i = 0, pl = E33_DEBRIS_POLY; i <= 11; i++, pl++) {
        pl->v[0] = 4 * i;
        pl->v[1] = 4 * i + 1;
        pl->v[2] = 4 * i + 3;
        pl->v[3] = 4 * i + 2;
    }
    o = E33_DEBRIS_OBJ;
    o->pts = (u32)E33_DEBRIS_PTS;
    o->npts = 48;
    o->polys = (u32)E33_DEBRIS_POLY;
    o->npolys = 12;
    o->attrs = (u32)E33_DEBRIS_ATTR;
    for (i = 0, t = E33_DEBRIS_ATTR; i <= 11; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = ef_variant > 1 ? E33_TEX_A[2 + i % 4] : E33_SMALL_TEX;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, q = 0; i <= 11; i++) {
        a = sgl_rand16();
        h = -sgl_rand16() * 2;
        r = sgl_rand16() * 20 + 0x50000;
        b = (s16)(a + 0x71C);
        for (j = 0; j <= 3; j++, q++) {
            p = E33_DEBRIS_PTS[q];
            if (!j || j == 3) {
                p[0] = sgl_mulfx(sgl_cos(j ? (s16)(a + 0x1555) : (s16)a), r);
                p[2] = sgl_mulfx(sgl_sin(j ? (s16)(a + 0x1555) : (s16)a), r);
                p[1] = h;
            } else if (i & 1) {
                p[0] = sgl_mulfx(sgl_cos(b), r);
                p[2] = sgl_mulfx(sgl_sin(b), r);
                p[1] = j == 1 ? h + 0x6666 : h - 0x6666;
            } else {
                p[0] = sgl_mulfx(sgl_cos(b), j == 1 ? r + 0x6666 : r - 0x6666);
                p[2] = sgl_mulfx(sgl_sin(b), j == 1 ? r + 0x6666 : r - 0x6666);
                p[1] = h;
            }
        }
    }
}

/* the effect's start (stub 0; once): the far side's position kept (when its model shows), ef_start with X014's effect
 * code, the glow, the zoom to 60 degrees, the debris, the 64 quads; the scene's +33 set. -1 if it ran already */
ORIG(0x0604BE78) s32 e33_start(void)
{
    u8 *m;
    if (E33V->started)
        return -1;
    E33V->started = 1;
    m = EF_SIDE1;
    if (E33_TARGET(m)) {
        E33_TARGET_POS[0] = F32(EF_FAR, 32);
        E33_TARGET_POS[1] = F32(EF_FAR, 36);
        E33_TARGET_POS[2] = F32(EF_FAR, 40);
    }
    ef_start(EF_CODE);
    e33_glow_init();
    ef_zoom_to(60);
    e33_debris_init();
    fx_quads64_init();
    F8(EF_SCENE, 33) = 1;
    return 0;
}

/* the frame task: the glow, the wind colours cycling (4 a frame), the light (full with variant 2 up, else half). The
 * camera eased (0.1 a frame) to a fit round both sides at a y angle (-135 degrees on the enemy's side, else 30,
 * turning 0x100 a frame) and the pitch (10 halving steps from -10 degrees, up to 40) that keeps it 2 up; without a
 * shown target halfway to a fit from behind. With the circle complete: the wind's sound once; the shown target (its
 * record's +0x9A top bit clear) lifted: variant 3 up tumbling (its z angle -0x1634 a frame, wobbling) round a circle
 * of its +120, else spinning (its y angle +0x1634) up to 40 up, circling 8 round its centre; the debris (over a shown
 * target) drawn in a column of 8 layers (2 apart in x, rising 2 a frame through 60, turning, widening as they rise),
 * variant 3 up twice (10 apart) at the near side, stood up and twice as high */
ORIG(0x0604BF54) void e33_main_task(void)
{
    E33Vars *e = E33V;
    s16 rgb[3];
    s32 *ct = (s32 *)CAM_TARGET, *cp = (s32 *)CAM_POS;
    s32 i, j, k, a, b, w, x, y, pitch, step;
    u8 *m;
    fx_glow_draw2();
    E33_PAL_POS = e->cyc << 2;
    e33_pal(1);
    e->cyc++;
    /* (a colour offset worked out but never used) */
    rgb[0] = 10;
    rgb[1] = -12;
    rgb[2] = -12;
    rgb[0] = rgb[1] = rgb[2] = sgl_mulfx(sgl_sin((s16)e->light_t), 64) + 64;
    (void)rgb;
    if (ef_variant > 1)
        ef_light_set(0x10000, 0x10000, 0xCCCC);
    else
        ef_light_set(0x8000, 0x8000, 0x6666);
    e->light_t += 0x900;
    x014_fit_clear();
    ef_fit_both();
    k = 0x1999;
    m = EF_SIDE1;
    if (E33_TARGET(m)) {
        sgl_sin((s16)(e->fit_t * 83));             /* (its result unused) */
        e->yaw = EF_NEAR_ENEMY ? -0x6000 : 0x1555;
        pitch = step = -0x71C;
        e->fit_t++;
        for (i = 0; i <= 9; i++) {
            x014_fit_angles(pitch, e->yaw);
            x014_cam_fit(-0x140000);
            step = (s16)(step / 2);
            if (EF_FIT_POS[1] >= -0x20000)
                pitch = (s16)(pitch - step);
            else {
                if (pitch > 0x1C70)
                    break;
                pitch = (s16)(pitch + step);
            }
        }
    } else {
        e->yaw = -0x8000;
        x014_fit_angles(0, -0x8000);
        x014_cam_fit(-0xA0000);
        k = 0x8000;
    }
    w = 0x10000 - k;
    for (i = 0; i <= 2; i++) {
        x = sgl_mulfx(ct[i], w);
        ct[i] = x + sgl_mulfx(EF_FIT_TGT[i], k);
    }
    for (i = 0; i <= 2; i++) {
        x = sgl_mulfx(cp[i], w);
        cp[i] = x + sgl_mulfx(EF_FIT_POS[i], k);
    }
    e->yaw += 0x100;
    F8(EF_SCENE, 28) = 1;
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    if (e->snd) {
        e->snd = 0;
        s1st_sound(0x21B);
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(1, 1);
    if (F16(EF_SCENE, 48))
        F8(EF_SCENE, 46) = 1;
    if (!e->spin)
        e->grow = 0;
    /* the target lifted */
    m = EF_SIDE1;
    if (E33_TARGET(m)) {
        m = EF_SIDE1;
        if (!E33_TARGET(m) || FS8(x002_record(F16(EF_FAR, 68)), 0x9A) >= 0) {
            if (ef_variant > 2) {
                x = sgl_sin((s16)(e->wob << 11));
                F16(EF_FAR, 60) = F16(EF_FAR, 60) - 0x1634 - x / 32;
                x = sgl_mulfx(sgl_sin(F16(EF_FAR, 60)), F32(EF_FAR, 120));
                F32(EF_FAR, 32) = x + sgl_mulfx(0x80000, sgl_sin((s16)(e->wob * 0x1500)));
                x = sgl_mulfx(sgl_cos(F16(EF_FAR, 60)), -F32(EF_FAR, 120));
                y = sgl_mulfx(0x80000, sgl_cos((s16)(e->wob * 0x1500)));
                F32(EF_FAR, 36) = F32(EF_FAR, 120) + x + y - 0x80000;
            } else {
                x = sgl_sin((s16)(e->wob << 11));
                F16(EF_FAR, 58) = F16(EF_FAR, 58) + 0x1634 + x / 32;
                F32(EF_FAR, 36) = sgl_mulfx(-0x140000, sgl_sin((s16)(e->wob << 9)) + 0x10000);
                F32(EF_FAR, 32) = ef_mid[0] + sgl_mulfx(0x80000, sgl_sin((s16)(e->wob * 0x1500)));
                F32(EF_FAR, 40) = ef_mid[2] + sgl_mulfx(0x80000, sgl_cos((s16)(e->wob * 0x1500)));
            }
            e->wob++;
        }
    }
    e->grow = sgl_mulfx(e->grow, 0x11999) + 0x10000;
    if (ef_variant > 2) {
        s1st_15650();
        ef_centre_save();
        ef_near_point(ef_centre);
        ef_view(2, 1);
        sgl_rot_x(-0x4000);
        sgl_matrix_scale(0x10000, 0x20000, 0x10000);
        ef_centre_load();
    }
    /* the debris column (the k == 1 and k == 3 cases never come: k is 0 with variant 2, at most 1 with 4) */
    for (k = 0; k <= (ef_variant > 2); k++) {
        s1st_15620();
        switch (ef_variant) {
        case 2:
            if (k == 1)
                sgl_matrix_scale(0x20000, 0x20000, 0x20000);
            break;
        case 4:
            if (k == 3) {
                sgl_matrix_scale(0x30000, 0x30000, 0x30000);
                break;
            }
            /* fall through */
        case 3:
            sgl_translate(k * 0xA0000 - 0xA0000, 0, 0);
            break;
        }
        for (j = 0, a = 0, b = 0; j <= 7; j++, a += 0x234, b += 0x60000) {
            s1st_155F0();
            y = -(s32)(((u32)b + ((u32)e->spin << 17)) % 0x3C0000);
            sgl_translate((j << 17) - 0xA0000, y, 0);
            sgl_rot_y((s16)((a + 0x5C2) * e->spin + (j << 16) / 10));
            x = -y;
            sgl_matrix_scale(x / 16 + 0x10000, x / 32 + 0x10000, x / 16 + 0x10000);
            m = EF_SIDE1;
            if (E33_TARGET(m))
                sgl_cmd_queue_obj((u32)E33_DEBRIS_OBJ);
        }
        s1st_15650();
    }
    e->spin++;
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): the shown target put back (its start position, z angle 0), the light back to white, ef_end_fade,
 * sound 0x220; 0 */
ORIG(0x0604C814) s32 e33_end(void)
{
    u8 *m = EF_SIDE1;
    if (E33_TARGET(m)) {
        F32(EF_FAR, 32) = E33_TARGET_POS[0];
        F32(EF_FAR, 36) = E33_TARGET_POS[1];
        F32(EF_FAR, 40) = E33_TARGET_POS[2];
        F16(EF_FAR, 60) = 0;
    }
    ef_light_rgb(0x10000, 0x10000, 0x10000);
    ef_light_set(0x10000, 0x10000, 0x10000);
    ef_end_fade();
    s1st_sound(0x220);
    return 0;
}
