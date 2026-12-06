/* A spell effect (EFFECT.BIN block 46; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): sparks
 * falling through three ribbon rings, with a glow. The start (no hit wait) runs the usual ef_start, the glow (block
 * 28's 320 x 240 hook polygon and 224 x 64 texture; the colour cycle runs with variant 2; 128 colours at CRAM 0x200,
 * red-brown: block 28's ice ramp with green left out), two 64 x 124 textures (A and B; each flickers, fx_dsp_flicker;
 * a 120-row copy and four 31-row strips of each), the three ribbon rings (17 points x 2 rows, 16 faces each; rows 0
 * to 0.8 apart per radius table at 0x0604CB58; the third ring's second row 30.0 up; faces take A and B in turn), the
 * colours (e46_pal: 128 blue ramp at CRAM 0x180), the colour ramps (e46_ramp) and 64 spark quads (e46_sparks_init),
 * zoom 50, the scene's light 0.3, 0.3, 0.6. Each frame: the glow; the camera fitted round both sides at pitch -0xE38
 * (heading 0x1C71, or -0x638E when the near side is the enemy's); after the circle's 16 frames: sound 0x22C every
 * time, 3 new sparks (e46_sparks: gust quads that fly along their heading and keep falling a little), the scene's
 * light-point on a circle of 100.0 round the far side's point (or the near one's centre), the ribbon rings drawn when
 * the scene shows the far side, the stage requeued. Colours: the third call shifts to the fire map (fx_pal_ember(1)),
 * from the fourth the ramp cycles (a position 5 x the frames). The end (stub 2) is the library's. */
#include "effect.h"

/* Spell looks (OPT_SPELL_LOOKS, fx_look.h; the rows in fx_looks.h): this block's colour sites are A the glow (E46_GLOW_PAL, CRAM
 * 0x200), B the ribbon colours (E46_PAL, CRAM 0x180), RAMPS the far side's colour ramps (e46_ramp's), LIGHT the stage's tint
 * (0.3, 0.3, 0.6); its own objects (the sparks, the ribbon rings) take the look's scale, mirror and offset. The engine sits at
 * the slots of five library copies this block never calls (nothing in the block names them; no captured call):
 * ef_near_point, ef_far_point, ef_keep_side0, ef_keep_preload, ef_keep_restore */
#if OPT_SPELL_LOOKS
#include "fx_look.h"
ORIG(0x06048D70) s32 fxl_get(u32 *w)
{
    return fxl_get_body(w);
}

ORIG(0x06048E78) u32 fxl_col(const u32 *w, u32 c, s32 k)
{
    return fxl_col_body(w, c, k);
}

ORIG(0x06049068) void fxl_pal(u16 *p, s32 n, s32 site)
{
    FXL_PAL_BODY(fxl_get, fxl_col, p, n, site);
}

ORIG(0x06049024) s32 fxl_light(s32 *v)
{
    FXL_LIGHT_BODY(fxl_get, fxl_col, v);
    return 0;
}

ORIG(0x06048FC8) void fxl_geom(void)
{
    FXL_GEOM_BODY(fxl_get);
}
#define E46_LOOK_PAL(p, n, site)    fxl_pal(p, n, site)
#define E46_LOOK_GEOM()             fxl_geom()
#else
#define E46_LOOK_PAL(p, n, site)
#define E46_LOOK_GEOM()
#endif

typedef struct {
    s32 slot;                       /* 0x0604CAA4: the next spark quad (0-63) */
    s32 t;                          /* 0x0604CAA8: the sparks' frames */
} E46Spark;
#define E46_SPARK       ((E46Spark *)0x0604CAA4)
#define E46_CYC_POS     (*(s32 *)0x0604CAB0)    /* the colour cycle's position */
#define E46_STARTED     (*(s8 *)0x0604CB54)     /* the start ran (once only) */
#define E46_RAD         ((s32 *)0x0604CB58)     /* 4 radii: ring k takes [k] and [k + 1] for its two rows */
#define E46_CAM_T       (*(s32 *)0x0604CB68)    /* the frame task's calls */
#define E46_PHASE       (*(s8 *)0x0604CB6C)     /* 0-2 counting up, 3 -> 4 (the colour step), then 4 */
#define E46_CYC_T       (*(s32 *)0x0604CB70)    /* the colour cycle's frames */
#define E46_ANG         (*(s32 *)0x0604CB74)    /* the light-point's angle (x 0x1000; +2 a frame) */

#define E46_JOB_GRID    0x0604CA3C                  /* DSP job records: the glow's grid (17) */
#define E46_JOB_TEX     0x0604CA64                  /* the glow's texture (34; +48 its VDP1 address) */
#define E46_JOB_FLICK   0x0604CAB4                  /* the textures' flicker (17; fx_dsp_flicker) */
#define E46_JOB_A       0x0604CADC                  /* texture A's (34) */
#define E46_JOB_B       0x0604CB18                  /* texture B's */
#define E46_HOOK        ((u16 *)0x0604D068)         /* the glow's hook command (VDP1) */
#define E46_HEAD        ((s16 *)0x0604D0A8)         /* the 64 sparks' headings */
#define E46_GLOW_PAL    ((u16 *)0x0604DA28)         /* the glow's colours (CRAM 0x200) */
#define E46_HA          ((u16 *)0x0604DB28)         /* texture A's handles: [0] 64 x 124, [1] 120 rows, [2-5] 4 strips */
#define E46_HB          ((u16 *)0x0604DB38)         /* texture B's */
#define E46_IX          ((u16 *)0x0604DC48)         /* the cycling colours' index map */
#define E46_PAL         ((u16 *)0x0604DD48)         /* e46_pal's colours (CRAM 0x180) */
#define E46_BUF_A       ((s32 *)0x0604FE60)         /* a point of the near side */
#define E46_BUF_B       ((s32 *)0x0604FE80)         /* the far side's (else the near side's centre) */
#define E46_GLOW_TEX    (*(u16 *)0x0604FE90)        /* the glow's texture handle */
#define E46_SPK_OBJ     ((EfObj *)0x0604FEA0)       /* the sparks' object (256 points, 64 quads) */
#define E46_RIB_ATTR    ((EfAttr *)0x0604FEC0)      /* 3 x 16 */
#define E46_RIB_OBJ     ((EfObj *)0x06050100)       /* the three rings */
#define E46_SPK_ATTR    ((EfAttr *)0x06050140)      /* 64 */
#define E46_SPK_POLY    ((EfPoly *)0x06050440)      /* 64 (their normals: the sparks' speeds) */
#define E46_RIB_POLY    ((EfPoly *)0x06050940)      /* 3 x 16 */
#define E46_RIB_PTS     ((s32 (*)[3])0x06050D00)    /* 3 x 34 */
#define E46_SPK_PTS     ((s32 (*)[3])0x060511D0)    /* 64 x 4 */

/* the far side shows (the scene's both sides) */
#define E46_FAR_SHOWN   (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47))

/* the glow's set-up: block 28's (fx_glow_init_ice) with the cycle on variant 2 and these colours: 128 from the middle
 * out (k = |i - 64| + 64): high bits red (k - 64)/2, low bits (k - 96), each x 3/4 and 0-31 */
ORIG(0x0604B1BC) void e46_glow_init(void)
{
    u16 *c = E46_HOOK;
    s32 i, k, r, g;
    c[0] = 4;
    c[1] = 0;
    c[2] = 0x6C0;
    c[3] = 0;
    c[4] = 0;
    c[5] = 0;
    c[14] = -1;
    c[6] = -0xA0;
    c[7] = -120;
    c[8] = 0x9F;
    c[9] = -120;
    c[10] = 0x9F;
    c[11] = 119;
    c[12] = -0xA0;
    c[13] = 119;
    s1st_hook_set((u32)c);
    E46_GLOW_TEX = ef_handle_new();
    F32(E46_JOB_TEX, 48) = s1st_tex_set(E46_GLOW_TEX, 0xE0, 64, 2, -1, 16);
    ef_dsp_new(17, E46_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E46_JOB_TEX, ef_variant == 2 ? (u32)fx_cycle_back : 0);
    fx_cycle_back();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        g = k > 96 ? k - 96 : 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        r = (k - 64) / 2;
        if (r < 0)
            r = 0;
        if (r > 31)
            r = 31;
        E46_GLOW_PAL[i] = (r * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) | 0x8000;
    }
    E46_LOOK_PAL(E46_GLOW_PAL, 128, FXL_PAL_A);
    s1st_cram_queue((u32)E46_GLOW_PAL, 0x200, 0x80);
}

/* the sparks' quads: 64 faces over 4 points each, attributes with texture A's four strips in turn, and the first 20
 * points cleared */
ORIG(0x0604B558) void e46_sparks_init(void)
{
    s32 j, a, b;
    EfObj *o;
    EfAttr *at;
    for (j = 0; j <= 63; j++) {
        E46_SPK_POLY[j].norm[0] = 0;
        E46_SPK_POLY[j].norm[1] = 0;
        E46_SPK_POLY[j].norm[2] = 0;
        E46_SPK_POLY[j].v[0] = j * 4;
        E46_SPK_POLY[j].v[1] = j * 4 + 1;
        E46_SPK_POLY[j].v[2] = j * 4 + 3;
        E46_SPK_POLY[j].v[3] = j * 4 + 2;
    }
    o = E46_SPK_OBJ;
    o->pts = (u32)E46_SPK_PTS;
    o->npts = 0x100;
    o->polys = (u32)E46_SPK_POLY;
    o->npolys = 64;
    o->attrs = (u32)E46_SPK_ATTR;
    at = E46_SPK_ATTR;
    for (j = 0; j <= 63; j++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = E46_HA[2 + j % 4];
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (a = 0; a <= 8; a++)
        for (b = 0; b <= 3; b++) {
            E46_SPK_PTS[a * 2 + b][0] = 0;
            E46_SPK_PTS[a * 2 + b][1] = 0;
            E46_SPK_PTS[a * 2 + b][2] = 0;
        }
}

/* the sparks (block 54's gusts: fx_gusts64 with another speed and the quads' own motion): 3 new a frame (quads in
 * turn), each with its points 0, 2 and 3 at the centre and 1 up to 4.0 off in x and y, heading a random way (its
 * quad's normal: 4 x (1.0 + 0.5 x random) along x and z; the heading kept in e46's table); every frame each one's tail
 * follows its head (point 3 0.8 of the way to 2, 2 0.6 to 1, 1 0.8 to 0), the head moves on (variant 4 never below 0 in
 * y) and its speed sways: along the heading turned 0x1000, 1.0 more in y. Drawn at the target (ef_view(1, 1)) */
ORIG(0x0604B660) void e46_sparks(void)
{
    s32 k, i, q, a, r, x;
    s32 (*p)[3];
    EfPoly *v;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(1, 1);
    E46_LOOK_GEOM();
    for (k = 0; k <= 2; k++) {
        i = E46_SPARK->slot;
        E46_SPARK->slot = (i + 1) % 64;
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        sgl_mulfx(0xA0000, -sgl_rand16());
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        p = &E46_SPK_PTS[4 * i];
        p[0][0] = 0;
        p[0][1] = 0;
        p[0][2] = 0;
        p[1][0] = (sgl_rand16() - 0x8000) * 8;
        p[1][1] = (sgl_rand16() - 0x8000) * 8;
        p[1][2] = 0;
        p[2][0] = 0;
        p[2][1] = 0;
        p[2][2] = 0;
        p[3][0] = 0;
        p[3][1] = 0;
        p[3][2] = 0;
        a = (s16)sgl_rand16();
        r = (sgl_rand16() / 2 + 0x10000) * 4;
        E46_HEAD[i] = a;
        v = &E46_SPK_POLY[i];
        v->norm[0] = sgl_mulfx(sgl_cos((s16)(a - 0x8000)), r);
        v->norm[1] = 0;
        v->norm[2] = sgl_mulfx(sgl_sin((s16)(a - 0x8000)), r);
    }
    for (q = 0, p = E46_SPK_PTS, v = E46_SPK_POLY; q <= 63; q++, p += 4, v++) {
        for (k = 0; k <= 2; k++) {
            x = sgl_mulfx(p[2][k], 0xCCCC);
            p[3][k] = sgl_mulfx(p[3][k], 0x3333) + x;
        }
        for (k = 0; k <= 2; k++) {
            x = sgl_mulfx(p[1][k], 0x9999);
            p[2][k] = sgl_mulfx(p[2][k], 0x6666) + x;
        }
        for (k = 0; k <= 2; k++) {
            x = sgl_mulfx(p[0][k], 0xCCCC);
            p[1][k] = sgl_mulfx(p[1][k], 0x3333) + x;
        }
        p[0][0] += v->norm[0];
        p[0][1] += v->norm[1];
        if (ef_variant == 4 && p[0][1] >= 0)
            p[0][1] = 0;
        p[0][2] += v->norm[2];
        v->norm[0] += sgl_mulfx(sgl_cos((s16)(E46_HEAD[q] + 0x1000)), 0x10000);
        v->norm[1] += 0x10000;
        v->norm[2] += sgl_mulfx(sgl_sin((s16)(E46_HEAD[q] + 0x1000)), 0x10000);
    }
    sgl_cmd_queue_obj((u32)E46_SPK_OBJ);
    s1st_15650();
    s1st_15650();
    E46_SPARK->t++;
}

/* the colour ramps' function (ef_ramps_fn): v 0-31 as red-blue (v at bit 10), v/2 in the green and the low bits */
ORIG(0x0604BD70) s32 e46_ramp(s32 v)
{
    return (v & 31) << 10 | ((v / 2) & 31) << 5 | ((v / 2) & 31) | 0x8000;
}

/* 128 colours: without cycle a blue ramp (16 (1 + sin of i/64 of a turn), 0-31; black where it is 0) to CRAM 0x180
 * (the red and green sines are worked out and dropped); with cycle the index map: (position + i) mod 128 + 0x180 in both
 * bytes (nothing sent) */
ORIG(0x0604BF14) void e46_pal(s32 cycle)
{
    s32 i, a, b, c;
    s16 t;
    if (!cycle) {
        for (i = 0, a = 0; i <= 127; i++, a += 0x800) {
            sgl_mulfx(16, sgl_cos((s16)a) + 0x10000);
            t = (s16)(i << 10);
            sgl_mulfx(8, sgl_cos(t) + 0x10000);
            b = sgl_mulfx(16, sgl_sin(t) + 0x10000);
            if (b > 31)
                b = 31;
            if (b < 0)
                b = 0;
            c = (b & 31) << 10 | 0x8000;
            if (c == 0x8000)
                c = 0;
            E46_PAL[i] = c;
        }
        E46_LOOK_PAL(E46_PAL, 128, FXL_PAL_B);
        s1st_cram_queue((u32)E46_PAL, 0x180, 0x80);
    } else {
        for (i = 0; i <= 127; i++) {
            c = (i + E46_CYC_POS & 127) + 0x180;
            E46_IX[i] = c | c << 8;
        }
    }
}

/* the start */
ORIG(0x0604C1AC) s32 e46_start(void)
{
    s32 j, k, m;
    EfPoly *pl;
    EfAttr *at;
    EfObj *o;
    s32 (*pt)[3];
    s32 ang;
    if (E46_STARTED)
        return -1;
    E46_STARTED = 1;
    ef_start(EF_CODE);
    e46_glow_init();
    E46_HA[0] = ef_handle_new();
    s1st_tex_set(E46_HA[0], 64, 124, 2, 0, 16);
    E46_HB[0] = ef_handle_new();
    s1st_tex_set(E46_HB[0], 64, 124, 2, 0, 16);
    F32(E46_JOB_A, 48) = s1st_tex_addr(E46_HA[0]);
    F32(E46_JOB_B, 48) = s1st_tex_addr(E46_HB[0]);
    ef_dsp_new(17, E46_JOB_FLICK, (u32)fx_dsp_flicker2, 1);
    s1st_dsp_job_chain(34, E46_JOB_A, 0);
    s1st_dsp_job_chain(34, E46_JOB_B, 0);
    E46_HA[1] = ef_handle_new();
    ef_tex_part(E46_HA[1], E46_HA[0], 0, 120, 2);
    E46_HB[1] = ef_handle_new();
    ef_tex_part(E46_HB[1], E46_HB[0], 0, 120, 2);
    for (m = 0; m <= 3; m++) {
        E46_HA[2 + m] = ef_handle_new();
        ef_tex_part(E46_HA[2 + m], E46_HA[0], 31 * m, 31, 2);
    }
    for (m = 0; m <= 3; m++) {
        E46_HB[2 + m] = ef_handle_new();
        ef_tex_part(E46_HB[2 + m], E46_HB[0], 31 * m, 31, 2);
    }
    for (k = 0; k <= 2; k++) {
        pl = E46_RIB_POLY + 16 * k;
        for (j = 0; j <= 15; j++) {
            pl[j].v[0] = j;
            pl[j].v[1] = j + 1;
            pl[j].v[2] = j + 18;
            pl[j].v[3] = j + 17;
        }
        o = &E46_RIB_OBJ[k];
        o->pts = (u32)&E46_RIB_PTS[34 * k];
        o->npts = 34;
        o->polys = (u32)pl;
        o->npolys = 16;
        o->attrs = (u32)&E46_RIB_ATTR[16 * k];
        at = &E46_RIB_ATTR[16 * k];
        for (j = 0; j <= 15; j++, at++) {
            at->flag = 1;
            at->sort = 70;
            at->tex = (j & 1) ? E46_HB[1] : E46_HA[1];
            at->atr = 0x14A0;
            at->col = 0x4100;
            at->gou = 0;
            at->dir = k == 2 ? 34 : 2;
            pl[j].v[0] = j;
            pl[j].v[1] = j + 1;
            pl[j].v[2] = j + 18;
            pl[j].v[3] = j + 17;
        }
        pt = &E46_RIB_PTS[34 * k];
        for (m = 0, ang = 0; m <= 16; m++, ang += 0x1000) {
            pt[m][0] = sgl_mulfx(sgl_cos((s16)ang), E46_RAD[k]);
            pt[m][2] = sgl_mulfx(sgl_sin((s16)ang), E46_RAD[k]);
            pt[m][1] = 0;
            pt[17 + m][0] = sgl_mulfx(sgl_cos((s16)ang), E46_RAD[k + 1]);
            pt[17 + m][2] = sgl_mulfx(sgl_sin((s16)ang), E46_RAD[k + 1]);
            pt[17 + m][1] = k == 2 ? 0x1E0000 : 0;
        }
    }
    e46_pal(0);
    ef_ramps_fn(e46_ramp);
    E46_LOOK_PAL(ef_ramp_fn, 32, FXL_RAMPS);
    e46_sparks_init();
    ef_zoom_to(50);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
#if OPT_SPELL_LOOKS
    {
        s32 l[3];
        l[0] = 0x4CCC;
        l[1] = 0x4CCC;
        l[2] = 0x9999;
        fxl_light(l);
        ef_light_set(l[0], l[1], l[2]);
    }
#else
    ef_light_set(0x4CCC, 0x4CCC, 0x9999);
#endif
    return 0;
}

/* the frame task (stub 1; see the top) */
ORIG(0x0604C5CC) void e46_main_task(void)
{
    u8 *sc;
    s32 a;
    fx_glow_draw2();
    x014_model_pt(EF_SIDE0, 32, E46_BUF_A);
    if (E46_FAR_SHOWN)
        x014_model_pt(EF_FAR, 9, E46_BUF_B);
    else
        x014_model_mid(EF_SIDE0, E46_BUF_B);
    x014_fit_clear();
    ef_fit_both();
    if (!E46_CAM_T)
        ef_after_begin();
    ef_cam_clamp(-0xE38, 0x16C, EF_NEAR_ENEMY ? -0x638E : 0x1C71, 0xB6);
    x014_cam_fit(0);
    ef_cam_ease(0x4CCC, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    E46_CAM_T++;
    if (E46_PHASE <= 2)
        E46_PHASE++;
    if (E46_PHASE == 3) {
        E46_PHASE = 4;
        e46_pal(1);
        fx_pal_ember(1);
    } else if (E46_PHASE == 4) {
        E46_CYC_POS = E46_CYC_T * 5;
        e46_pal(1);
        E46_CYC_T++;
    }
    if (ef_circle_t <= 15)
        return;
    ef_sound_once(0x22C, 2);
    e46_sparks();
    if (E46_FAR_SHOWN)
        F8(EF_FAR, 0x103) = 0;
    sc = EF_SCENE;
    F32(sc, 12) = 0;
    a = (s16)(E46_ANG << 12);
    F32(sc, 16) = E46_BUF_B[1] + sgl_mulfx(sgl_cos(a), 0x640000);
    F32(sc, 20) = E46_BUF_B[2] + sgl_mulfx(sgl_sin(a), 0x640000);
    F8(sc, 25) = 1;
    E46_ANG += 2;
    if (E46_FAR_SHOWN) {
        s1st_15676();
        sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
        ef_view(1, 1);
        E46_LOOK_GEOM();
        sgl_cmd_queue_obj((u32)&E46_RIB_OBJ[0]);
        sgl_cmd_queue_obj((u32)&E46_RIB_OBJ[1]);
        sgl_cmd_queue_obj((u32)&E46_RIB_OBJ[2]);
        s1st_15650();
        s1st_15650();
    }
    ef_stage_requeue();
}

/* the end (stub 2): ef_end_fade (the circle's fade, not ef_end_fade2: this block's end calls 0x0604A114); 0 */
ORIG(0x0604C8B8) s32 e46_end(void)
{
    ef_end_fade();
    return 0;
}
