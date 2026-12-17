/* Item heals, Egress, *Cure (EFFECT.BIN block 38; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c):
 * the usual start (ef_hit_wait), a glow round the near side's highest point (its head: the least y of its points 32,
 * 17, 48, 0x81 and 9) in a grey-cyan ramp, its colours cycling; the colours brightened (+32 grey over 120 frames);
 * the zoom to 60 degrees; the camera fitted round both sides at a y angle turning by 0x100 a frame once the zoom is
 * done; the scene's light circling the target's centre up and down (40 out). The start also sets up the strips
 * (fx_strips_init2, cyan colours) and an object of 9 x 2 points (a column 4 wide, rows 40 apart going up) with 8 of
 * their quads, which no code of this block draws. */
#include "effect.h"

typedef struct {
    u8 started;                     /* 0x0604BFAC: the start ran (once only) */
    s32 fit_t;                      /* the main task's frames */
    s16 yaw;                        /* the fit's y angle (the camera's at first, then turning) */
    u8 yaw_set;
    s32 orbit_t;                    /* the scene's light circling (+2 a frame) */
} E38Vars;
#define E38V            ((E38Vars *)0x0604BFAC)

#define E38_JOB_GRID    0x0604BE68                  /* DSP job records: the glow's grid (17; fx_dsp_grid16b) */
#define E38_JOB_TEX     0x0604BE90                  /* its texture (34; +48 its VDP1 address) */
#define E38_STRIP_ATTR  ((EfAttr *)0x0604BF0C)      /* fx_strips_init2's 8 attributes: the strips' handles */
#define E38_HOOK        ((u16 *)0x0604C4AC)         /* the glow's hook command (VDP1) */
#define E38_GLOW_CMD    ((u16 *)0x0604C4CC)         /* the glow's VDP1 command */
#define E38_GLOW_PAL    ((u16 *)0x0604CDEC)         /* the glow's colours (CRAM 0x200) */
#define E38_GLOW_TEX    (*(u16 *)0x0604D070)        /* the glow's texture handle */
#define E38_OBJ         ((EfObj *)0x0604D080)       /* the column: 18 points, 8 quads */
#define E38_ATTR        ((EfAttr *)0x0604D0A0)      /* 8 */
#define E38_POLY        ((EfPoly *)0x0604D100)      /* 8 */
#define E38_PTS         ((s32 (*)[3])0x0604D3A0)    /* 9 rows x 2 points */

/* the glow's set-up (fx_glow_init_ice's kin): the hook command (a 320 x 240 polygon), the glow's texture (224 x 64)
 * and its DSP jobs (the grid; the colour cycle fx_cycle6 after the texture's), 128 colours from the middle out (k):
 * v = (k - 96) * 2 (0-31) / 4 in blue and green, red one less on even colours (v over 0), to CRAM 0x200 */
ORIG(0x0604B1B4) void e38_glow_init(void)
{
    u16 *c = E38_HOOK;
    s32 i, k, g, v, w;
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
    E38_GLOW_TEX = ef_handle_new();
    F32(E38_JOB_TEX, 48) = s1st_tex_set(E38_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E38_JOB_GRID, (u32)fx_dsp_grid16b, 1);
    s1st_dsp_job_chain(34, E38_JOB_TEX, (u32)fx_cycle6);
    fx_cycle6();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        v = g / 4;                      /* (the original works out red and blue as well, then drops them) */
        w = v;
        if (v > 0 && !(i & 1))
            w--;
        E38_GLOW_PAL[i] = (v & 31) << 10 | (v & 31) << 5 | (w & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E38_GLOW_PAL, 0x200, 0x80);
}

/* the glow's point (p): the highest (least y) of the near side's points 32, 17, 48, 0x81 and 9 that it has (9 with
 * the height of its position less its +0x84, 13 up, and 10 on in z); none: its position plus its +116 / +124 in x and
 * z and that height. All 0 without a shown near side */
ORIG(0x0604B368) void e38_glow_point(s32 *p)
{
    s32 t[3], i, k;
    u8 *m = EF_SIDE0;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    if (!m || !F8(m, 0x105))
        return;
    for (i = 0; i <= 4; i++) {
        k = i == 0 ? 32 : i == 1 ? 17 : i == 2 ? 48 : i == 3 ? 0x81 : 9;
        if (!x014_part_count(m, k))
            continue;
        x014_model_pt(m, k, t);
        if (k == 9) {
            t[1] = F32(m, 36) - F32(m, 0x84) - 0xD0000;
            t[2] += 0xA0000;
        }
        if (t[1] < p[1]) {
            p[0] = t[0];
            p[1] = t[1];
            p[2] = t[2];
        }
    }
    if (!p[0] && !p[1] && !p[2]) {
        p[0] = F32(m, 32) + F32(m, 116);
        p[1] = F32(m, 36) - F32(m, 0x84) - 0xD0000;
        p[2] = F32(m, 40) + F32(m, 124) + 0xA0000;
    }
}

/* the glow drawn (fx_glow_draw's kin): its point (e38_glow_point; none: 0, 0, 0) on the screen, kept within 160 x 100
 * of the centre, and four quads of the glow's texture about it (320 x 200 each), in front */
ORIG(0x0604B518) void e38_glow_draw(void)
{
    s32 pt[3], scr[2], xo, yo, x, y;
    u16 *c = E38_GLOW_CMD;
    u8 *m = EF_SIDE0;
    u32 a;
    if (m && F8(m, 0x105))
        e38_glow_point(pt);
    else {
        pt[0] = 0;
        pt[1] = 0;
        pt[2] = 0;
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
    a = s1st_tex_addr(E38_GLOW_TEX);
    c[0] = 2;
    c[1] = 0;
    c[2] = 0x4E0;
    c[3] = 0x4200;
    c[4] = (s32)a >> 3;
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

/* the effect's start (stub 0; once): ef_hit_wait with X014's effect code, the glow, the column's 8 quads (2i, 2i + 1,
 * 2i + 3, 2i + 2) and object, the strips, the quads' attributes (the strips' textures, order 71), its 9 x 2 points
 * (x -2 and 2, y 15 - 40 row but at most 0, z 0); the zoom to 60 degrees, the colours brightened (+32 grey over 120
 * frames: s1st_fade's value returned). -1 if it ran already */
ORIG(0x0604B924) s32 e38_start(void)
{
    E38Vars *e = E38V;
    s32 i, j, v, x, y, y0;
    s16 rgb[6];
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (e->started)
        return -1;
    e->started = 1;
    ef_hit_wait(EF_CODE);
    e38_glow_init();
    for (i = 0, q = E38_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E38_OBJ;
    o->pts = (u32)E38_PTS;
    o->npts = 18;
    o->polys = (u32)E38_POLY;
    o->npolys = 8;
    o->attrs = (u32)E38_ATTR;
    fx_strips_init2();
    for (i = 0, t = E38_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E38_STRIP_ATTR[i].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, y0 = 0; i <= 8; i++, y0 -= 0x280000)
        for (j = 0, x = -0x20000; j <= 1; j++, x += 0x40000) {
            y = y0 + 0xF0000;
            E38_PTS[2 * i + j][0] = x;
            E38_PTS[2 * i + j][1] = y > 0 ? 0 : y;
            E38_PTS[2 * i + j][2] = 0;
        }
    ef_zoom_to(60);
    rgb[0] = 32;
    rgb[1] = 32;
    rgb[2] = 32;
    rgb[3] = 0;
    rgb[4] = 0;
    rgb[5] = 0;
    return s1st_fade_r(95, 120, rgb);
}

/* the frame task: the glow; the camera fitted round both sides at a y angle (the camera's at first) turning by 0x100
 * a frame once the zoom is done; the scene's light circling the target's centre (ef_mid) up and down, 40 out (its
 * +12 point with a shown target, else its +0 one) */
ORIG(0x0604BAB8) void e38_main_task(void)
{
    E38Vars *e = E38V;
    u8 *m;
    s32 a, o;
    e38_glow_draw();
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
    ef_stage_requeue();
    m = EF_SIDE1;
    o = m && F8(m, 0x105) && !F8(EF_SCENE, 47) ? 12 : 0;
    a = (s16)(e->orbit_t << 12);
    F32(EF_SCENE, o) = ef_mid[0] + sgl_mulfx(sgl_sin(a), 0);
    F32(EF_SCENE, o + 4) = ef_mid[1] + sgl_mulfx(sgl_sin(a), 0x280000);
    F32(EF_SCENE, o + 8) = ef_mid[2] + sgl_mulfx(sgl_cos(a), 0x280000);
    F8(EF_SCENE, o ? 25 : 24) = 1;
    e->orbit_t += 2;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(1, 1);
    s1st_15650();
    s1st_15650();
}
