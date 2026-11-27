/* A summon's effect (EFFECT.BIN block 20; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Wendigo
 * (spell 0x27). Fired from the effect test (captured fires), not from a battle cast. Block 16's kind of scene (it is
 * the same code with a summon's model swap): a 16 x 16 grid of points (20.0 apart) whose heights are the first field
 * of a table of 256 {height, speed} pairs (fx_job_sparkle, shared with block 19, sets the speeds), lit per quad from a
 * 128-colour table by Gouraud entries (e20_pal1, e20_pal2), with a cone-shaped column of 8 rings of 8 points under it
 * and two small rings, all drawn each frame by the frame task (e20_main_task); the near side's model is kept
 * (ef_keep_side0), swapped for the creature's (model 0x20BF), shown in 9 parts that turn on 9 sine angles and are
 * brought together in stages 6-10. Textures: a 48 x 48 and two 64 x 64 / 64 x 62 flickering ones (e20_job_a), the
 * model's colours e20_ramp (ef_ramps_fn), the camera e20_camera (stages 0-10), the end (stub 2) e20_end. */
#include "effect.h"

#define x014_exp32          CALLF(0x06088180, void, (u32))      /* export 32: given the near side's +16 */
#define sgl_matrix_set_cols CALLF(FN1ST(0x0600CC60), void, (s32 *))

typedef struct { s16 a, b; } E20Pair;

#define E20_STARTED     (*(s8 *)0x0604CE98)         /* the start ran */
#define E20_COLV        (*(u16 *)0x0604CEE0)        /* the first colour word seen by the items' callback */
#define E20_PAR1        0x0604CEE4                  /* DSP job parameters (fx_job_sparkle) */
#define E20_JOB_T0      0x0604CF0C                  /* texture 0's job (+48 its VDP1 address) */
#define E20_PAR2        0x0604CF48                  /* DSP job parameters (e20_job_a) */
#define E20_JOB_T1      0x0604CF70
#define E20_JOB_T2      0x0604CFAC
#define E20_JOB_T5      0x0604CFE8
#define E20_S           (*(s32 *)0x0604D024)        /* the stage */
#define E20_SC          (*(s32 *)0x0604D028)        /* the creature's y scale */
#define E20_SB          (*(s32 *)0x0604D02C)        /* its drop */
#define E20_CAMF        (*(s8 *)0x0604D030)         /* the camera's first call */
#define E20_SB2         (*(s32 *)0x0604D034)        /* the parts' spread */
#define E20_N           (*(s32 *)0x0604D038)        /* the stage's frames */
#define E20_INIT        (*(s8 *)0x0604D03C)         /* the frame task's first call (initial data 1) */
#define E20_T           (*(s32 *)0x0604D040)        /* the sine angles' time (random start from stage 5) */
#define E20_ANGC        (*(s32 *)0x0604D044)        /* the light's angle (x 0x1000) */
#define E20_CNTW        (*(s32 *)0x0604D048)        /* the grid's frames (to 1000) */
#define E20_CNTX        (*(s32 *)0x0604D04C)        /* counted, not read */
#define E20_CNTY        (*(s32 *)0x0604D050)
#define E20_JOB         ((s32 *)0x0604D624)         /* DSP job ids */
#define E20_A           ((s32 (*)[3])0x0604D544)    /* the 9 parts' turns */
#define E20_V           ((s32 (*)[3])0x0604D5B4)    /* and what they are brought to */
#define E20_H           ((u16 *)0x0604D664)         /* texture handles */
#define E20_PAL1        ((u16 *)0x0604D674)         /* 128 colours (the Gouraud entries') */
#define E20_PAL2        ((u16 *)0x0604D774)         /* 128 colours (CRAM 0x100) */
#define E20_PAL3        ((u16 *)0x0604D874)         /* 128 colours (not queued) */
#define E20_T2          ((E20Pair *)0x0604D974)     /* [256] the grid's heights (a) and speeds (b) */
#define E20_FA          ((E20Pair *)0x0604E174)     /* [1024] flicker table A */
#define E20_FB          ((E20Pair *)0x0604F174)     /* [1024] and B */
#define E20_GOU         ((u16 *)0x06050174)         /* 225 Gouraud handles */
#define E20_POS         ((s32 *)0x0605033C)         /* the 9th part's place (matrix translation) */
#define E20_LC          ((s32 *)0x06050380)         /* the light's circle's centre (x, y, z) */
#define E20_OBJ_COL     ((EfObj *)0x06050390)       /* 72 points, 64 quads */
#define E20_OBJ_GRID    ((EfObj *)0x060508D0)       /* 256 points, 225 quads */
#define E20_OBJ_C1      ((EfObj *)0x060509F0)       /* 16 points, 8 quads */
#define E20_OBJ_C2      ((EfObj *)0x060508B0)       /* 16 points, 8 quads */
#define E20_MAP2        ((u16 *)0x06051F10)         /* index map of PAL2 */
#define E20_MAP1        ((u16 *)0x06052010)         /* index map of PAL3 */
#define E20_GPTS        ((s32 (*)[3])0x06052110)    /* the grid's points */
#define E20_C1PTS       ((s32 (*)[3])0x06052F30)
#define E20_C1POLY      ((EfPoly *)0x06052E50)
#define E20_C2POLY      ((EfPoly *)0x06052FF0)
#define E20_COLPTS      ((s32 (*)[3])0x06053EE0)
#define E20_C2PTS       ((s32 (*)[3])0x06054240)
#define E20_GATTR       ((EfAttr *)0x06053450)
#define E20_GPOLY       ((EfPoly *)0x06050D70)
#define E20_C1ATTR      ((EfAttr *)0x06050960)
#define E20_C2ATTR      ((EfAttr *)0x060508F0)
#define E20_COLATTR     ((EfAttr *)0x06053150)
#define E20_COLPOLY     ((EfPoly *)0x060503B0)
#define E20_CL(x)       ((x) < 0 ? 0 : (x) > 31 ? 31 : (x))

/* the model's colour ramp (ef_ramps_fn): even k: 3k/2 clamped to 31 in the top two channels, k in the low; odd k: k
 * in the top two, k / 4 in the low */
ORIG(0x0604B258) s32 e20_ramp(s32 k)
{
    s32 c;
    if (!(k & 1)) {
        c = k * 3 / 2;
        if (c > 31)
            c = 31;
        c &= 31;
        return (c << 10 | c << 5 | (k & 31)) | 0x8000;
    }
    return ((k & 31) << 10 | (k & 31) << 5 | ((k / 4) & 31)) | 0x8000;
}

/* the model items' callback (fx_model_attrs through x014_model_items): the quads not yet touched (sort bit 4 clear) get
 * texture 1 when their colour word is the first one seen (kept in COLV) and texture 5 otherwise; col 0x4100, atr 0x14A0,
 * flip 2, sort | 4 */
ORIG(0x0604B2C8) void e20_item_attrs(u8 *it)
{
    EfAttr *t;
    u32 n;
    if (!F32(it, 4))
        return;
    t = (EfAttr *)((EfObj *)F32(it, 4))->attrs;
    for (n = 0; n < (u32)((EfObj *)F32(it, 4))->npolys; n++, t++) {
        if (!(t->sort & 4)) {
            if (E20_COLV == 0) {
                E20_COLV = t->col;
                t->tex = E20_H[1];
            } else if (E20_COLV == t->col)
                t->tex = E20_H[1];
            else
                t->tex = E20_H[5];
            t->flag = 1;
            t->sort |= 4;
            t->col = 0x4100;
            t->atr = 0x14A0;
            t->dir = 2;
        }
    }
}

/* the Gouraud colours (PAL1, 128 entries): blue i / 4 + i % 2 + 8 (to 31), green (i - 32) / 2 (0-31), red i - 80 (0-31) */
ORIG(0x0604B388) void e20_pal1(void)
{
    s32 i, r, g, b;
    for (i = 0; i <= 127; i++) {
        g = (i - 32) / 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = i / 4 + i % 2 + 8;
        if (b > 31)
            b = 31;
        r = i - 80;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        E20_PAL1[i] = ((b & 31) << 10 | (g & 31) << 5 | (r & 31)) | 0x8000;
    }
}

/* two more palettes: PAL3 (blue i / 4, green (i - 32) / 2 - 2, red i - 96 above 96; 0x8000 -> 0) with its index map MAP1
 * (((0x80 + i) << 8) | (i + 127), i = 0: 0x8080; 0 for a 0 colour) and PAL2 (red i - 96 on top, green, blue i / 4; the
 * map MAP2 (i << 8) | i) queued to CRAM 0x100 */
ORIG(0x0604B420) s32 e20_pal2(void)
{
    s32 i, c1, c2, c3, c, m;
    for (i = 0; i <= 127; i++) {
        c3 = i > 96 ? i - 96 : 0;
        c2 = i / 2 - 34;
        if (c2 < 0)
            c2 = 0;
        if (c2 > 31)
            c2 = 31;
        c1 = i / 4;
        if (c1 > 31)
            c1 = 31;
        if (c1 < 0)
            c1 = 0;
        c = ((c1 & 31) << 10 | (c2 & 31) << 5 | (c3 & 31)) | 0x8000;
        if (c == 0x8000)
            c = 0;
        E20_PAL3[i] = c;
        if (c) {
            m = 0x80 + i;
            if (i == 0)
                E20_MAP1[i] = m | m << 8;
            else
                E20_MAP1[i] = (i + 127) | m << 8;
        } else
            E20_MAP1[i] = 0;
    }
    for (i = 0; i <= 127; i++) {
        c3 = i > 96 ? i - 96 : 0;
        c2 = i / 2 - 34;
        if (c2 < 0)
            c2 = 0;
        if (c2 > 31)
            c2 = 31;
        c1 = i / 4;
        if (c1 > 31)
            c1 = 31;
        if (c1 < 0)
            c1 = 0;
        c = ((c3 & 31) << 10 | (c2 & 31) << 5 | (c1 & 31)) | 0x8000;
        if (c == 0x8000)
            c = 0;
        E20_PAL2[i] = c;
        E20_MAP2[i] = c ? (i << 8 | i) : 0;
    }
    return s1st_cram_queue((u32)E20_PAL2, 0x100, 0x100);
}

/* the flicker job's callback (rec, n): n = 0 clears the 1024-pair table A and sets B to {0xFA, 0x400}; otherwise, every
 * 34th call, two flickers of 0xD80-0x1540 (x 64) in A: two pairs' b, then two pairs' a, at random even places */
ORIG(0x0604B588) void e20_job_a(u32 rec, s32 n)
{
    s32 i, c, k, n1, n2, n3, n4, n5, n6;
    if (n == 0) {
        for (i = 0; i <= 0x3FF; i++) {
            E20_FA[i & 0x3FF].a = 0;
            E20_FA[i & 0x3FF].b = 0;
        }
        for (i = 0; i <= 0x3FF; i++) {
            E20_FB[i].a = 0xFA;
            E20_FB[i].b = 0x400;
        }
    } else if (n % 34 == 0) {
        for (c = 1; c <= 2; c++) {
            n1 = sgl_rand16();
            k = n1 & 0x3FE;
            n2 = sgl_rand16();
            E20_FA[k & 0x3FF].b = (n2 & 31) * 64 + 0xD80;
            n3 = sgl_rand16();
            E20_FA[(k + 1) & 0x3FF].b = (n3 & 31) * 64 + 0xD80;
            n4 = sgl_rand16();
            k = n4 & 0x3FE;
            n5 = sgl_rand16();
            E20_FA[k & 0x3FF].a = (n5 & 31) * 64 + 0xD80;
            n6 = sgl_rand16();
            E20_FA[(k + 1) & 0x3FF].a = (n6 & 31) * 64 + 0xD80;
        }
    }
}

/* the start (stub 0): the jobs (fx_job_sparkle on the grid's heights, textures 0 (48 x 48), 1 (64 x 64), 2 and 5 (64 x
 * 62) with the flicker job on 1 and 2), strips 3 and 4 cut from textures 1 and 2 (rows 14-61), the grid (16 x 16 points
 * 20.0 apart, 225 quads, Gouraud entries), two rings of 8 points (radius 15.0, 25.0 apart) as a column of 8 quads and
 * another as a 64-quad column of 8 rings, and a ring of radii 0 and 30.0; then the palettes, the model's ramp, zoom 25,
 * the light, sound 0x21F */
ORIG(0x0604B794) s32 e20_start(void)
{
    s32 i, j, k, a, q, m;
    EfPoly *pl;
    EfAttr *at;
    E20_STARTED = 1;
    ef_start(EF_CODE);
    E20_LC[0] = ef_centre[0];
    F8(EF_SCENE, 34) = 1;
    F8(EF_SCENE, 26) = 1;
    F8(EF_SCENE, 45) = 0;
    E20_JOB[0] = ef_dsp_new(17, E20_PAR1, (u32)fx_job_sparkle, 4);
    E20_H[0] = ef_handle_new();
    s1st_tex_set(E20_H[0], 48, 48, 1, 0, 16);
    F32(E20_JOB_T0, 48) = s1st_tex_addr(E20_H[0]);
    E20_JOB[1] = s1st_dsp_job_chain(34, E20_JOB_T0, 0);
    E20_H[1] = ef_handle_new();
    s1st_tex_set(E20_H[1], 64, 64, 2, 0, 16);
    E20_H[2] = ef_handle_new();
    s1st_tex_set(E20_H[2], 64, 62, 2, 0, 16);
    E20_H[3] = ef_handle_new();
    ef_tex_part(E20_H[3], E20_H[1], 14, 48, 2);
    E20_H[4] = ef_handle_new();
    ef_tex_part(E20_H[4], E20_H[2], 14, 48, 2);
    *(u16 *)0x06050950 = E20_H[3];
    F32(E20_JOB_T1, 48) = s1st_tex_addr(E20_H[1]);
    F32(E20_JOB_T2, 48) = s1st_tex_addr(E20_H[2]);
    E20_JOB[2] = ef_dsp_new(17, E20_PAR2, (u32)e20_job_a, 4);
    E20_JOB[5] = s1st_dsp_job_chain(17, E20_PAR2, (u32)e20_job_a);
    E20_JOB[3] = s1st_dsp_job_chain(34, E20_JOB_T1, 0);
    E20_JOB[4] = s1st_dsp_job_chain(34, E20_JOB_T2, 0);
    E20_H[5] = ef_handle_new();
    s1st_tex_set(E20_H[5], 64, 62, 2, 0, 16);
    F32(E20_JOB_T5, 48) = s1st_tex_addr(E20_H[5]);
    s1st_dsp_job_chain(34, E20_JOB_T5, 0);
    for (i = 0; i <= 0xE0; i++) {
        q = i / 15;
        m = i % 15;
        a = (s16)(q * 16 + m);
        pl = &E20_GPOLY[i];
        pl->v[0] = a;
        pl->v[1] = a + 1;
        pl->v[2] = a + 17;
        pl->v[3] = a + 16;
    }
    E20_OBJ_GRID->pts = (u32)E20_GPTS;
    E20_OBJ_GRID->npts = 0x100;
    E20_OBJ_GRID->polys = (u32)E20_GPOLY;
    E20_OBJ_GRID->npolys = 0xE1;
    E20_OBJ_GRID->attrs = (u32)E20_GATTR;
    for (i = 0; i <= 0xE0; i++)
        E20_GOU[i] = s1st_gou_new(0, 0, 0, 0);
    for (i = 0; i <= 0xE0; i++) {
        at = &E20_GATTR[i];
        at->flag = 1;
        at->sort = 70;
        at->tex = E20_H[0];
        at->atr = 0x14AC;
        at->col = 0;
        at->gou = E20_GOU[i];
        at->dir = 2;
    }
    for (i = 0; i <= 15; i++) {
        for (j = 0; j <= 15; j++) {
            E20_GPTS[16 * i + j][0] = -0x960000 + 0x140000 * j;
            E20_GPTS[16 * i + j][2] = -0x960000 + 0x140000 * i;
        }
    }
    e20_pal1();
    for (k = 0; k <= 7; k++) {
        pl = &E20_C1POLY[k];
        pl->v[3] = k;
        pl->v[2] = (k + 1) % 8;
        pl->v[1] = (k + 1) % 8 + 8;
        pl->v[0] = k % 8 + 8;
    }
    *(u16 *)0x06052EFC = 0;
    *(u16 *)0x06052EFE = 1;
    *(u16 *)0x06052F00 = 6;
    *(u16 *)0x06052F02 = 7;
    *(u16 *)0x06052F10 = 1;
    *(u16 *)0x06052F12 = 2;
    *(u16 *)0x06052F14 = 5;
    *(u16 *)0x06052F16 = 6;
    *(u16 *)0x06052F24 = 2;
    *(u16 *)0x06052F26 = 3;
    *(u16 *)0x06052F28 = 4;
    *(u16 *)0x06052F2A = 5;
    E20_OBJ_C1->pts = (u32)E20_C1PTS;
    E20_OBJ_C1->npts = 16;
    E20_OBJ_C1->polys = (u32)E20_C1POLY;
    E20_OBJ_C1->npolys = 8;
    E20_OBJ_C1->attrs = (u32)E20_C1ATTR;
    for (i = 0; i <= 10; i++) {
        at = &E20_C1ATTR[i];
        at->flag = 1;
        at->tex = (i & 1) ? E20_H[2] : E20_H[1];
        if (i > 7) {
            at->sort = 70;
            at->atr = 0x14E0;
        } else {
            at->sort = 71;
            at->atr = 0x14A0;
        }
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 34;
    }
    for (a = 0; a <= 1; a++) {
        for (j = 0; j <= 7; j++) {
            E20_C1PTS[8 * a + j][1] = -a * 0x190000;
            E20_C1PTS[8 * a + j][0] = sgl_mulfx(sgl_cos((s16)(0x2000 * j)), 0xF0000);
            E20_C1PTS[8 * a + j][2] = sgl_mulfx(sgl_sin((s16)(0x2000 * j)), 0xF0000);
        }
    }
    for (i = 0; i <= 63; i++) {
        pl = &E20_COLPOLY[i];
        pl->v[0] = i;
        pl->v[1] = i / 8 * 8 + (i + 1) % 8;
        pl->v[2] = pl->v[1] + 8;
        pl->v[3] = i + 8;
    }
    E20_OBJ_COL->pts = (u32)E20_COLPTS;
    E20_OBJ_COL->npts = 72;
    E20_OBJ_COL->polys = (u32)E20_COLPOLY;
    E20_OBJ_COL->npolys = 64;
    E20_OBJ_COL->attrs = (u32)E20_COLATTR;
    for (i = 0; i <= 63; i++) {
        at = &E20_COLATTR[i];
        at->flag = 1;
        at->tex = E20_H[1];
        at->sort = 71;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (a = 0; a <= 1; a++) {
        for (j = 0; j <= 7; j++) {
            E20_COLPTS[8 * a + j][1] = -a * 0x190000;
            E20_COLPTS[8 * a + j][0] = sgl_mulfx(sgl_cos((s16)(0x2000 * j)), 0xF0000);
            E20_COLPTS[8 * a + j][2] = sgl_mulfx(sgl_sin((s16)(0x2000 * j)), 0xF0000);
        }
    }
    for (k = 0; k <= 7; k++) {
        pl = &E20_C2POLY[k];
        pl->v[3] = k;
        pl->v[2] = (k + 1) % 8;
        pl->v[1] = (k + 1) % 8 + 8;
        pl->v[0] = k % 8 + 8;
    }
    E20_OBJ_C2->pts = (u32)E20_C2PTS;
    E20_OBJ_C2->npts = 16;
    E20_OBJ_C2->polys = (u32)E20_C2POLY;
    E20_OBJ_C2->npolys = 8;
    E20_OBJ_C2->attrs = (u32)E20_C2ATTR;
    for (i = 0; i <= 7; i++) {
        at = &E20_C2ATTR[i];
        at->flag = 1;
        at->tex = (i & 1) ? E20_H[4] : E20_H[3];
        at->sort = 70;
        at->atr = 0x14E0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 34;
    }
    for (a = 0; a <= 1; a++) {
        for (j = 0; j <= 7; j++) {
            E20_C2PTS[8 * a + j][2] = 0;
            E20_C2PTS[8 * a + j][0] = sgl_mulfx(sgl_cos((s16)(0x2000 * j)), a * 0x1E0000);
            E20_C2PTS[8 * a + j][1] = sgl_mulfx(sgl_sin((s16)(0x2000 * j)), a * 0x1E0000);
        }
    }
    e20_pal2();
    ef_ramps_fn(e20_ramp);
    ef_zoom_to(25);
    ef_light_set(0x1999, 0x4CCC, 0x9999);
    s1st_sound(0x21F);
    return 0;
}

/* the camera (called by the frame task): the first call ef_after_begin, then by stage: 0-1 the near side fitted,
 * pitch 0, yaw 0x78E3; 2-6 the 9th part's place (not above -5.0) fitted, yaw 0x71C7, -30.0; 7-8 the far side's centre
 * (y 10.0-45.0 up) fitted as well, yaw 0x7FA4; 9-10 the place fitted, yaw 0x71C7; the rest yaw 0x1555 */
ORIG(0x0604BF88) void e20_camera(void)
{
    s32 buf[6];
    u8 *m;
    if (E20_CAMF) {
        E20_CAMF = 0;
        ef_after_begin();
    }
    x014_fit_clear();
    if ((u32)E20_S > 10) {
        ef_cam_clamp(0, 0x888, 0x1555, 0x7D2);
        x014_cam_fit(0);
    } else {
        if (E20_S <= 1) {
            ef_cam_clamp(0, 0x888, 0x78E3, 0x7D2);
            ef_fit_near();
            x014_cam_fit(0);
        } else if (E20_S <= 6) {
            buf[0] = E20_POS[0];
            buf[1] = E20_POS[1];
            if (buf[1] > -0x50000)
                buf[1] = -0x50000;
            buf[2] = E20_POS[2];
            x014_fit_add(buf, 0x140000);
            ef_cam_clamp(0, 0x888, 0x71C7, 0x7D2);
            x014_cam_fit(-0x1E0000);
            ef_cam_ease(0x8000, 0, 0x640000);
            F8(EF_SCENE, 28) = 1;
            return;
        } else if (E20_S <= 8) {
            m = EF_SIDE1;
            if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
                x014_model_mid(EF_FAR, buf + 3);
                if (buf[4] < -0x2D0000)
                    buf[4] = -0x2D0000;
                if (buf[4] > -0xA0000)
                    buf[4] = -0xA0000;
                x014_fit_add(buf + 3, F32(EF_FAR, 0x84) / 2);
            }
            ef_cam_clamp(0, 0x888, 0x7FA4, 0x7D2);
            x014_cam_fit(0);
            ef_cam_ease(0x3333, 0, 0x640000);
            F8(EF_SCENE, 28) = 1;
            return;
        } else {
            x014_fit_add(E20_POS, 0x140000);
            ef_cam_clamp(0, 0x888, 0x71C7, 0x7D2);
            x014_cam_fit(0);
        }
        ef_cam_ease(0x1999, 0, 0x640000);
    }
    F8(EF_SCENE, 28) = 1;
}

/* a mix of a and b: a t + b (1 - t) (16.16) */
ORIG(0x0604C170) s32 e20_mix(s32 a, s32 b, s32 t)
{
    s32 r;
    r = sgl_mulfx(a, t);
    return r + sgl_mulfx(b, 0x10000 - t);
}

/* the frame task: the 9 parts' turns (A[i] = sin of the time x 24 i, 0x98 i, 0x180 i, / 16; V the rest values, set on the
 * first call), the stage machine 0-10 (0: the magic circle complete, the near side's model kept, the creature's model
 * queued; 1: slices of the near side drawn, then freed; 2: the creature made; 3: it is turned and placed above the floor;
 * 4: it grows into the scene (SC 7.5 up to 15.0, SB 0 from -90.0); 5: its parts rise (SB2 3.0 a frame for 30 frames); 6:
 * the parts' turns brought to V and the effect moment; 7: they are put back and the effect done; 8: waits for the far
 * side; 9: they swing back; 10 -> 5), the light circling the scene, then the drawing: the grid's heights into its
 * points, the Gouraud entries from them, the grid scaled up from frame 72, the 8 rings of the column through the matrix
 * (9 parts, each its turns and spread) and the column, then the camera */
ORIG(0x0604C1A4) void e20_main_task(void)
{
    s32 buf[12];
    s32 m, i, k, j, p, q, g, t, u, v, c0, c1, c2, c3, ang, r, s1, c;
    u8 *side;
    sgl_word416_f1(3);
    if (E20_INIT) {
        E20_INIT = 0;
        for (i = 0; i <= 8; i++) {
            E20_V[i][0] = 0;
            E20_V[i][1] = 0;
            E20_V[i][2] = 0;
        }
        E20_V[1][0] = -0x222;
        E20_V[2][0] = 0xB6;
        E20_V[3][0] = 0xB6;
        E20_V[4][0] = 0xB6;
    }
    for (i = 0; i <= 8; i++) {
        E20_A[i][0] = sgl_sin((s16)(E20_T * (24 * i))) / 16;
        E20_A[i][1] = sgl_sin((s16)(E20_T * (0x98 * i))) / 16;
        E20_A[i][2] = sgl_sin((s16)(E20_T * (0x180 * i))) / 16;
    }
    if (E20_S > 4) {
        if (E20_T == 0)
            E20_T = sgl_rand16();
        E20_T++;
    }
    switch (E20_S) {
    case 0:
        if (ef_circle_t > 15) {
            E20_S = 1;
            ef_keep_side0();
            x014_preload(0x20BF);
        }
        break;
    case 1:
        if (fx_vis_slice()) {
            E20_S = 2;
            x014_side_free(0);
        }
        break;
    case 2:
        x014_side_new(0, ef_keep_unit, 0x20BF, 0, 1);
        F8(EF_SIDE0, 0x106) = 0;
        E20_S = 3;
        break;
    case 3:
        side = EF_SIDE0;
        if (side && F8(side, 0x105)) {
            E20_S = 4;
            fx_model_attrs(EF_SIDE0);
            F8(EF_SIDE0, 0x103) = 0;
            x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
            x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1] + 0x50000, ef_centre[2]);
            x014_model_scale(EF_SIDE0, 0, 0, 0);
            E20_N = 0;
        }
        break;
    case 4:
        E20_N++;
        if (E20_N == 30)
            s1st_sound(0x227);
        if (E20_N > 29) {
            E20_SC = (E20_N - 30) * 0x6000 + 0x78000;
            E20_SB = 0;
            if (E20_SC > 0xEFFFF) {
                E20_SC = 0xF0000;
                E20_S = 5;
                E20_N = 0;
                s1st_sound(0x226);
            }
        } else {
            E20_SC = 0x78000;
            E20_SB = (E20_N - 30) * 3 << 16;
        }
        break;
    case 5:
        E20_N++;
        E20_SB2 = E20_N * 3 << 16;
        if (E20_N > 30) {
            E20_N = 0;
            E20_S = 6;
            s1st_sound(0x226);
        }
        break;
    case 6:
        ef_keep_preload();
        ef_stage_requeue();
        E20_N++;
        E20_SB2 += -0x30000;
        for (i = 0; i <= 8; i++) {
            t = 0x10000 - E20_N * 0x888;
            E20_A[i][0] = e20_mix(E20_A[i][0], E20_V[i][0], t);
            E20_A[i][1] = e20_mix(E20_A[i][1], E20_V[i][1], t);
            E20_A[i][2] = e20_mix(E20_A[i][2], E20_V[i][2], t);
        }
        if (E20_N > 30) {
            E20_N = 0;
            E20_S = 7;
        }
        break;
    case 7:
        E20_SB2 += 0x50000;
        for (i = 0; i <= 8; i++) {
            E20_A[i][0] = E20_V[i][0];
            E20_A[i][1] = E20_V[i][1];
            E20_A[i][2] = E20_V[i][2];
        }
        E20_N++;
        if (E20_N == 15)
            s1st_sound(0x241);
        if (E20_N > 29) {
            E20_N = 0;
            E20_S = 8;
            x014_effect_done();
        }
        break;
    case 8:
        side = EF_SIDE1;
        if (!(side && F8(side, 0x105) && !F8(EF_SCENE, 47))) {
            E20_S = 9;
            s1st_sound(0x226);
        }
        for (i = 0; i <= 8; i++) {
            E20_A[i][0] = sgl_mulfx(E20_A[i][0], 0) + sgl_mulfx(E20_V[i][0], 0x10000);
            E20_A[i][1] = sgl_mulfx(E20_A[i][1], 0) + sgl_mulfx(E20_V[i][1], 0x10000);
            E20_A[i][2] = sgl_mulfx(E20_A[i][2], 0) + sgl_mulfx(E20_V[i][2], 0x10000);
        }
        break;
    case 9:
        E20_SB2 += -0x50000;
        for (i = 0; i <= 8; i++) {
            u = E20_N * 0x888;
            t = 0x10000 - u;
            E20_A[i][0] = sgl_mulfx(E20_A[i][0], u) + sgl_mulfx(E20_V[i][0], t);
            E20_A[i][1] = sgl_mulfx(E20_A[i][1], u) + sgl_mulfx(E20_V[i][1], t);
            E20_A[i][2] = sgl_mulfx(E20_A[i][2], u) + sgl_mulfx(E20_V[i][2], t);
        }
        E20_N++;
        if (E20_N > 30) {
            E20_N = 0;
            E20_S = 10;
        }
        break;
    case 10:
        E20_S = 5;
        s1st_sound(0x226);
        break;
    default:
        break;
    }
    r = sgl_mulfx(sgl_cos((s16)(E20_ANGC << 12)), 0x640000);
    F32(EF_SCENE, 12) = E20_LC[0] + r;
    F32(EF_SCENE, 16) = -0x320000;
    r = sgl_mulfx(sgl_sin((s16)(E20_ANGC << 12)), 0x640000);
    F32(EF_SCENE, 20) = E20_LC[2] + r;
    if (E20_ANGC > 0x8C)
        F8(EF_SCENE, 25) = 1;
    E20_ANGC += 2;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    g = ef_view(0, 1);
    s1st_15620();
    for (i = 0; i <= 255; i++)
        E20_GPTS[i][1] = E20_T2[i].a * 0x80;
    for (i = 0; i <= 0xE0; i++) {
        q = i / 15;
        m = i % 15;
        p = (s16)(q * 16 + m);
        if (m != 0 && q != 0)
            c0 = (E20_T2[p].b / 64 + 64) & 127;
        else
            c0 = 0;
        if (m != 14 && q != 0)
            c1 = (E20_T2[p + 1].b / 64 + 64) & 127;
        else
            c1 = 0;
        if (m != 14 && q != 14)
            c2 = (E20_T2[(u8)(p + 17)].b / 64 + 64) & 127;
        else
            c2 = 0;
        if (m != 0 && q != 14)
            c3 = (E20_T2[(u8)(p + 16)].b / 64 + 64) & 127;
        else
            c3 = 0;
        s1st_gou_set(E20_GOU[i], (s16)E20_PAL1[c0], (s16)E20_PAL1[c1], (s16)E20_PAL1[c2], (s16)E20_PAL1[c3]);
    }
    s1st_dsp_tick(E20_JOB[2]);
    if (E20_CNTW > 71) {
        v = (E20_CNTW - 70) << 12;
        if (v > 0x13332)
            v = 0x13333;
        s1st_15620();
        sgl_translate(0, 0, g / 2);
        sgl_matrix_scale(v + v, v + v, v + v);
        sgl_cmd_queue_obj((u32)E20_OBJ_GRID);
        s1st_15650();
    }
    E20_CNTW = E20_CNTW + 1 > 1000 ? 1000 : E20_CNTW + 1;
    s1st_15650();
    E20_CNTX++;
    ef_view(0, 1);
    s1st_15676();
    sgl_rot_x(0x4000);
    m = 0;
    for (k = 0; k <= 8; k++) {
        s1st_15620();
        if (k != 0 && k != 8)
            sgl_matrix_scale(0x10000 + 8 * E20_T2[k].b, 0x10000, 0x10000 + 8 * E20_T2[k + 16].b);
        for (j = 0; j <= 7; j++) {
            if (k == 0)
                sgl_transform_point(0, 0, 0, E20_COLPTS[m + j]);
            else {
                ang = (s16)(0x2000 * j + 0x1000);
                s1 = sgl_sin(ang) * 46;
                c = sgl_cos(ang) * 46;
                sgl_transform_point(c, 0, s1, E20_COLPTS[m + j]);
            }
        }
        s1st_15650();
        if (k == 8) {
            sgl_translate(0, 0x460000, -0xF0000);
            sgl_matrix_get_pos(E20_POS);
            sgl_translate(0, -0x460000, 0xF0000);
            E20_POS[1] += -0x320000;
            E20_POS[2] = E20_POS[2] + -0x1040000 + ef_centre[2];
            sgl_matrix_get(buf);
            s1st_155F0();
            sgl_translate(0, -0x320000, -0x1040000);
            sgl_matrix_mul(buf);
            sgl_translate(0, E20_SB, 0);
            sgl_matrix_scale(0xC4CCC, E20_SC, 0xC4CCC);
            sgl_rot_x(0x4000);
            sgl_rot_z(-0x8000);
            if ((u32)E20_S > 3)
                x014_exp32(F32(EF_SIDE0, 16));
            sgl_matrix_set_cols(buf);
        }
        sgl_rot_x((s16)E20_A[k][0]);
        sgl_rot_y((s16)E20_A[k][1]);
        sgl_rot_z((s16)E20_A[k][2]);
        if (k != 0)
            sgl_translate(0, sgl_mulfx(E20_SB2, 0x8000), 0);
        m += 8;
    }
    s1st_15650();
    sgl_translate(0, -0x320000, -0x1040000);
    sgl_cmd_queue_obj((u32)E20_OBJ_COL);
    s1st_15650();
    s1st_15650();
    s1st_dsp_tick(E20_JOB[0]);
    E20_CNTY++;
    s1st_15650();
    e20_camera();
}

/* the end (stub 2): the 225 Gouraud entries given back, the frame task removed, the kept model put back and waited
 * for, a blue fade (0, 0, 255) over a frame, the usual end fade, sound 0x220 */
ORIG(0x0604CCB4) s32 e20_end(void)
{
    s32 i;
    s16 col[3];
    u8 *m;
    for (i = 0; i <= 0xE0; i++)
        s1st_gou_free(E20_GOU[i]);
    s1st_task_remove((u32)e20_main_task);
    ef_keep_restore();
    PC_WAIT_DECL(pcw2)
    while (PC_WAIT_WHILE(pcw2, "e20_end", !(m = EF_SIDE0) || !F8(m, 0x105)))
        s1st_frame_wait(1);
    col[0] = 0;
    col[1] = 0;
    col[2] = 0xFF;
    s1st_fade(29, 1, col);
    ef_end_fade();
    s1st_sound(0x220);
    return 0;
}
