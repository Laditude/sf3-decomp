/* A summon's effect (EFFECT.BIN block 23; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Thor
 * (spell 0x34). Fired from the effect test (captured fires), not from a battle cast. Block 24's kind of summon (the near
 * side's model kept and swapped for the creature's, 0x20C2, shown scaled to nothing, grown back in stage 7 with the grey
 * stone look of fx_items_stone / fx_stone_ramps / fx_stone_fade), with the same full-screen overlay quad
 * (e23_screen_init) and flash of four screen quads at a point of the near side's model (e23_flash). The block's own
 * drawing is lightning: 4 jagged bolts of 9 segments made fresh every frame from random points (e23_main_task) and drawn
 * as 4 ribbon objects turned about the creature's body (their ribbons: 8 quads on 18 points, e23_init_b) and 4 wavy
 * ribbons of sines of the frame count (e23_init_a) drawn from stages 9-10. Three rings of 16 quads (e23_start) are
 * textured by the flickering texture jobs (e23_flicker, e23_palette); e23_init is e22_init's 32 spark quads (e23_sparks
 * moves them, but this block never draws them); the end (stub 2) is e23_end. */
#include "effect.h"

#define x014_anim_load  CALLF(0x06088018, void, (u8 *, s32))   /* export 2: a model's animation file set */

#define E23_HOOK        ((s16 *)0x0604E8EC)         /* a VDP1 command (full-screen polygon) given to s1st_hook_set */
#define E23_SPR         ((s16 *)0x0604E90C)         /* the flash's VDP1 command (e23_flash) */
#define E23_JOB_S       0x0604E1E4                  /* DSP job (+48 the overlay texture's VDP1 address) */
#define E23_JOB_G       0x0604E1BC                  /* DSP job: the grid (fx_dsp_grid16c) */
#define E23_P           ((s32 *)0x0604E224)         /* the model's point the flash is at */
#define E23_W230        (*(s32 *)0x0604E230)        /* the flash's wait */
#define E23_JPH         (*(s32 *)0x0604E2FC)        /* the palette phase of the texture jobs */
#define E23_JOB_A       0x0604E300                  /* DSP job: the flicker (e23_flicker) */
#define E23_JOB_TA      0x0604E328                  /* texture A's job (+4 its colours, +48 its VDP1 address) */
#define E23_JOB_TB      0x0604E364
#define E23_SPK         (*(s32 *)0x0604E2E8)        /* the next spark (0-31) */
#define E23_SPK2        (*(s32 *)0x0604E2EC)        /* the sparks' calls (counted, not read) */
#define E23_S           (*(s32 *)0x0604E3A0)        /* the stage */
#define E23_STARTED     (*(s8 *)0x0604E3A4)         /* the start ran (once only) */
#define E23_RADII       ((s32 *)0x0604E3A8)         /* the rings' radii (4, data) */
#define E23_ANIM        (*(s32 *)0x0604E3B8)        /* the creature's animation is running (set in stage 5) */
#define E23_X           (*(s32 *)0x0604E3BC)        /* counts the frames the animation has been at its event (the bolts show from the first) */
#define E23_A           (*(s32 *)0x0604E3C0)        /* the light's angle (x 0x1000) */
#define E23_WARM        (*(s8 *)0x0604E3C4)         /* frames since the start, to 4 */
#define E23_FR          (*(s32 *)0x0604E3C8)        /* the texture jobs' frame, from the fourth task call */
#define E23_T           (*(s32 *)0x0604E3CC)        /* the ribbons' frame count */
#define E23_C2          (*(s32 *)0x0604E3D0)        /* the bolts' frame count */
#define E23_W3D4        (*(s32 *)0x0604E3D4)        /* the bolts' roll's frame count */
#define E23_FLAG        (*(s8 *)0x0604E3D8)         /* the animation's moment came (stages 9-10) */
#define E23_DRAWN       (*(s32 *)0x0604E3E0)        /* stage 9-10 drawing calls (bit 0 alternates the ribbons) */
#define E23_C3E4        (*(s32 *)0x0604E3E4)        /* the second drawing's calls (counted, not read) */
#define E23_CNT         (*(s32 *)0x0604E3E8)        /* stage 9 / 10 countdown */
#define E23_A3          (*(s32 *)0x0604E3EC)        /* stage 7's grow angle */
#define E23_N7          (*(s32 *)0x0604E3F0)        /* stage 7's frames */
#define E23_ANG         (*(s16 *)0x0604E3F4)        /* the camera's swing in stages 9-10 */
#define E23_FADEC       (*(s32 *)0x0604E3F8)        /* the shake's fades */
#define E23_ANGS        ((s16 *)0x0604E92C)         /* the 32 sparks' headings */
#define E23_TA          ((u16 *)0x0604F4B4)         /* texture A: [0] the 16 x 62 texture, [1] its top 60 rows, [2-5] four strips of 15 */
#define E23_TB          ((u16 *)0x0604F4C4)
#define E23_PAL128      ((u16 *)0x0604F26C)         /* the overlay's 128 colours (CRAM 0x200) */
#define E23_CYAN        ((u16 *)0x0604F36C)         /* the strips' 128 colours (CRAM 0x100) */
#define E23_PAL256      ((u16 *)0x0604F514)         /* 256 colours (e23_palette) */
#define E23_FLK1        ((u16 *)0x0604F714)         /* the flicker's table: 256 pairs */
#define E23_FLK2        ((u16 *)0x0604FB14)         /* 256 pairs */
#define E23_TEX         (*(u16 *)0x0604FF60)        /* the overlay texture's handle */
#define E23_LC          (ef_mid + 1)                /* (the light circle's centre (x, z): the original reads ef_mid + 4) */
#define E23_BRIGHT      ((u16 *)0x060522C0)         /* which of the strips' colours are bright */
#define E23_SP_OBJ      ((EfObj *)0x06050FC0)       /* the sparks' object: 128 points, 32 quads */
#define E23_SP_POLY     ((EfPoly *)0x06052040)      /* its quads (norm = the spark's speed) */
#define E23_SP_ATTR     ((EfAttr *)0x06051EC0)
#define E23_SP_PTS      ((s32 (*)[3])0x06052EE0)
#define E23_OBJA        ((EfObj *)0x06050F70)       /* the four bolts' objects (e23_init_b): 18 points, 8 quads */
#define E23_APTS        ((s32 (*)[3])0x060518C0)    /* their points (0x180 bytes each) */
#define E23_APOLY       ((EfPoly *)0x060524C0)
#define E23_AATTR       ((EfAttr *)0x060534E0)
#define E23_OBJB        ((EfObj *)0x06052560)       /* the four wavy ribbons' objects (e23_init_a) */
#define E23_BPTS        ((s32 (*)[3])0x06051260)
#define E23_BPOLY       ((EfPoly *)0x060525B0)
#define E23_BATTR       ((EfAttr *)0x06051860)
#define E23_OBJS        ((EfObj *)0x06051220)       /* the three rings' objects */
#define E23_RATTR       ((EfAttr *)0x06050FE0)      /* the rings' attributes (16 each) */
#define E23_RPOLY       ((EfPoly *)0x06052650)      /* their quads (16 each) */
#define E23_RPTS        ((s32 (*)[3])0x06052A10)    /* their points (34 each) */

/* the overlay: a full-screen VDP1 polygon command given to the hook (160 x 120 either way, 0x6C0), the 192 x 64
 * texture (its VDP1 address into the grid job's record), the grid job and the cycle step, then 128 colours (k = i for
 * i >= 64, else 128 - i; blue 3/4 ((k - 64) / 2), green 3/4 (2 (k - 96)), red 3/4 (k - 96), clamped to 0-31) to CRAM
 * 0x200. (The original switches on the variant 1-4 round the same three numbers: the cases change nothing.) */
ORIG(0x0604B1BC) s32 e23_screen_init(void)
{
    s16 *r = E23_HOOK;
    s32 i, k, c1, c2, c3;
    r[0] = 4;
    r[1] = 0;
    r[2] = 0x6C0;
    r[3] = 0;
    r[4] = 0;
    r[5] = 0;
    r[14] = -1;
    r[6] = -0xA0;
    r[7] = -120;
    r[8] = 0x9F;
    r[9] = -120;
    r[10] = 0x9F;
    r[11] = 119;
    r[12] = -0xA0;
    r[13] = 119;
    s1st_hook_set((u32)r);
    E23_TEX = ef_handle_new();
    F32(E23_JOB_S, 48) = s1st_tex_set(E23_TEX, 192, 64, 2, 0, 16);
    ef_dsp_new(17, E23_JOB_G, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E23_JOB_S, ef_variant == 2 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        c1 = 0;
        if (k > 96)
            c1 = k - 96;
        if (c1 > 31)
            c1 = 31;
        if (c1 < 0)
            c1 = 0;
        c2 = (k - 96) * 2;
        if (c2 < 0)
            c2 = 0;
        if (c2 > 31)
            c2 = 31;
        c3 = (k - 64) / 2;
        if (c3 < 0)
            c3 = 0;
        if (c3 > 31)
            c3 = 31;
        E23_PAL128[i] = ((3 * c3 / 4) & 31) << 10 | ((3 * c2 / 4) & 31) << 5 | ((3 * c1 / 4) & 31) | 0x8000;
    }
    return s1st_cram_queue((u32)E23_PAL128, 0x200, 0x80);
}

/* the flash (block 24's e24_flash with the sprite's attribute word 0x1840): while the near side's model is there and its
 * wait is over, the point of its part 9 (else part 1, else the model tree's first three words) is kept; the camera
 * looked through, the point projected and clamped on the screen (x -160..160, y -100..100) and four quads of the
 * sprite command drawn round it (+-320 x +-200, depth just in front); without the model the wait is 2 */
ORIG(0x0604B408) void e23_flash(void)
{
    s32 buf[2];
    s32 a, b, x0, y0, dx, dy;
    u8 *m, *p;
    u32 addr;
    s16 *r = E23_SPR;
    m = EF_SIDE0;
    if (!m || !F8(m, 0x105)) {
        E23_W230 = 2;
    } else if (E23_W230) {
        E23_W230--;
    } else if (F32(m, 44) || F32(m, 48) || F32(m, 52)) {
        if (x014_part_count(EF_SIDE0, 9))
            x014_model_pt(EF_SIDE0, 9, E23_P);
        else if (x014_part_count(EF_SIDE0, 1))
            x014_model_pt(EF_SIDE0, 1, E23_P);
        else {
            p = (u8 *)F32(EF_SIDE0, 0);
            E23_P[0] = F32(p, 32);
            E23_P[1] = F32(p, 36);
            E23_P[2] = F32(p, 40);
        }
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_project_hi(E23_P, buf);
    s1st_15650();
    if (buf[0] < -0xA0)
        buf[0] = -0xA0;
    else if (buf[0] > 0x9F)
        buf[0] = 0xA0;
    if (buf[1] < -100)
        buf[1] = -100;
    else if (buf[1] > 99)
        buf[1] = 100;
    addr = s1st_tex_addr(E23_TEX);
    r[0] = 2;
    r[1] = 0;
    r[2] = 0x4E0;
    r[3] = 0x4200;
    r[4] = (s32)addr >> 3;
    r[5] = 0x1840;
    r[14] = -1;
    dy = -200;
    for (a = -1; a <= 1; a += 2) {
        dx = -320;
        for (b = -1; b <= 1; b += 2) {
            x0 = buf[0];
            y0 = buf[1];
            r[6] = x0;
            r[7] = y0;
            r[8] = x0 + dx;
            r[9] = y0;
            r[10] = x0 + dx;
            r[11] = y0 + dy;
            r[12] = x0;
            r[13] = y0 + dy;
            sgl_cmd_dma(r, (SGL_DEPTH0 << 16) - 0x10000);
            dx += 640;
        }
        dy += 400;
    }
}

/* the strips' 128 colours to CRAM 0x100 (blocks 22, 38, 67's fx_pal_cyan with a different second half): k = |i - 64| (at
 * most 63); A = (k - 48) 3 / 2 + 6 for k above 47 else k / 8; h = k / 2; the first half i <= 63: blue h, green A, red h; the
 * second: blue h, green 3 k / 8, red A (each & 31, bit 15); and which colours are bright: all but black (i << 8 | i) */
ORIG(0x0604B620) s32 e23_pal_cyan(void)
{
    s32 i, k, a, h, g, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        a = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        h = k / 2 & 31;
        if (i <= 63) {
            c = h << 10 | (a & 31) << 5 | h | 0x8000;
        } else {
            g = 3 * k / 8 & 31;
            c = h << 10 | g << 5 | (a & 31) | 0x8000;
        }
        E23_CYAN[i] = c;
        E23_BRIGHT[i] = c == 0x8000 ? 0 : i << 8 | i;
    }
    return s1st_cram_queue((u32)E23_CYAN, 0x100, 0x80);
}

/* the four wavy ribbons' set-up (after fx_strips_init4: the strips' handles are in fx_strip_attr4): 8 quads (2i, 2i + 1,
 * 2i + 3, 2i + 2) on 18 points, four objects (0x180 bytes of points each, the same quads and attributes) and the
 * attributes (sort 71, the strips' textures, 0x14A0, 0x4100, flip 2) */
ORIG(0x0604B874) void e23_init_a(void)
{
    s32 i, j;
    EfObj *o;
    EfAttr *t;
    fx_strips_init4();
    for (i = 0; i <= 7; i++) {
        s16 b = (s16)(i << 1);
        E23_BPOLY[i].v[0] = b;
        E23_BPOLY[i].v[1] = b + 1;
        E23_BPOLY[i].v[2] = b + 3;
        E23_BPOLY[i].v[3] = b + 2;
    }
    for (i = 0; i <= 3; i++) {
        o = &E23_OBJB[i];
        o->pts = (u32)E23_BPTS + 0x180 * i;
        o->npts = 18;
        o->polys = (u32)E23_BPOLY;
        o->npolys = 8;
        o->attrs = (u32)E23_BATTR;
    }
    for (j = 0; j <= 7; j++) {
        t = &E23_BATTR[j];
        t->flag = 1;
        t->sort = 71;
        t->tex = fx_strip_attr4[j].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
}

/* the four bolts' set-up (e23_init_a's kin on other tables): 8 quads (2i, 2i + 1, 2i + 3, 2i + 2) on 18 points, four
 * objects and the attributes (sort 71, the strips' textures, 0x14A0, 0x4100, flip 2) */
ORIG(0x0604B944) void e23_init_b(void)
{
    s32 i, j;
    EfObj *o;
    EfAttr *t;
    for (i = 0; i <= 7; i++) {
        s16 b = (s16)(i << 1);
        E23_APOLY[i].v[0] = b;
        E23_APOLY[i].v[1] = b + 1;
        E23_APOLY[i].v[2] = b + 3;
        E23_APOLY[i].v[3] = b + 2;
    }
    for (i = 0; i <= 3; i++) {
        o = &E23_OBJA[i];
        o->pts = (u32)E23_APTS + 0x180 * i;
        o->npts = 18;
        o->polys = (u32)E23_APOLY;
        o->npolys = 8;
        o->attrs = (u32)E23_AATTR;
    }
    for (j = 0; j <= 7; j++) {
        t = &E23_AATTR[j];
        t->flag = 1;
        t->sort = 71;
        t->tex = fx_strip_attr4[j].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
}

/* the sparks' set-up (e22_init's twin): 32 quads of 4 points (4i, 4i + 1, 4i + 3, 4i + 2) with zero normals, the object
 * (128 points, 32 quads), the attributes (sort 71, texture strip i % 4 of texture A, 0x14A8, 0xC210, flip 2), and 20
 * points zeroed */
ORIG(0x0604BBB4) void e23_init(void)
{
    s32 i, j, k;
    EfPoly *q;
    EfAttr *t;
    s32 (*p)[3];
    for (i = 0; i <= 31; i++) {
        s16 b = (s16)(i << 2);
        q = &E23_SP_POLY[i];
        q->norm[0] = 0;
        q->norm[1] = 0;
        q->norm[2] = 0;
        q->v[0] = b;
        q->v[1] = b + 1;
        q->v[2] = b + 3;
        q->v[3] = b + 2;
    }
    E23_SP_OBJ->pts = (u32)E23_SP_PTS;
    E23_SP_OBJ->npts = 128;
    E23_SP_OBJ->polys = (u32)E23_SP_POLY;
    E23_SP_OBJ->npolys = 32;
    E23_SP_OBJ->attrs = (u32)E23_SP_ATTR;
    for (i = 0; i <= 31; i++) {
        t = &E23_SP_ATTR[i];
        t->flag = 1;
        t->sort = 71;
        t->tex = E23_TA[2 + i % 4];
        t->atr = 0x14A8;
        t->col = 0xC210;
        t->gou = 0;
        t->dir = 2;
    }
    p = E23_SP_PTS;
    for (j = 0; j <= 8; j++)
        for (k = 0; k <= 3; k++) {
            p[2 * j + k][0] = 0;
            p[2 * j + k][1] = 0;
            p[2 * j + k][2] = 0;
        }
}

/* the sparks (e22_sparks's twin; this block's task never draws them, unless option FIX_THOR_SPARKS): two launched a frame (the next two of 32: the head
 * point at the centre, the second 8.0 x a random offset away, a heading and a speed 10 x (1.0 + random / 2) as the
 * quad's normal), then every spark's tail points pulled towards the head (the fourth towards the third 0.8, the third
 * towards the second 0.6, the second towards the first 0.8), the head moved by the normal (variant 4: kept at or below
 * 0), the normal changed by 3.0 x (cos, sin) of the heading + 0x1000 and 2.0 down; the camera looked through first */
ORIG(0x0604BCBC) void e23_sparks(void)
{
    s32 k, n, a, r, t;
    s32 *p0, *p1, *p2, *p3, *nr;
    s32 (*P)[3] = E23_SP_PTS;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(0, 1);
    for (k = 0; k <= 1; k++) {
        n = E23_SPK;
        E23_SPK = (n + 1) % 32;
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        sgl_mulfx(0xA0000, -sgl_rand16());
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        P[4 * n][0] = 0;
        P[4 * n][1] = 0;
        P[4 * n][2] = 0;
        P[4 * n + 1][0] = (sgl_rand16() - 0x8000) * 8;
        P[4 * n + 1][1] = (sgl_rand16() - 0x8000) * 8;
        P[4 * n + 1][2] = 0;
        P[4 * n + 2][0] = 0;
        P[4 * n + 2][1] = 0;
        P[4 * n + 2][2] = 0;
        P[4 * n + 3][0] = 0;
        P[4 * n + 3][1] = 0;
        P[4 * n + 3][2] = 0;
        a = (s16)sgl_rand16();
        r = (sgl_rand16() / 2 + 0x10000) * 10;
        E23_ANGS[n] = a;
        nr = E23_SP_POLY[n].norm;
        nr[0] = sgl_mulfx(sgl_cos((s16)(a - 0x8000)), r);
        nr[1] = 0;
        nr[2] = sgl_mulfx(sgl_sin((s16)(E23_ANGS[n] - 0x8000)), r);
    }
    for (k = 0; k <= 31; k++) {
        p0 = P[4 * k];
        p1 = P[4 * k + 1];
        p2 = P[4 * k + 2];
        p3 = P[4 * k + 3];
        nr = E23_SP_POLY[k].norm;
        t = sgl_mulfx(p2[0], 0xCCCC);
        p3[0] = sgl_mulfx(p3[0], 0x3333) + t;
        t = sgl_mulfx(p2[1], 0xCCCC);
        p3[1] = sgl_mulfx(p3[1], 0x3333) + t;
        t = sgl_mulfx(p2[2], 0xCCCC);
        p3[2] = sgl_mulfx(p3[2], 0x3333) + t;
        t = sgl_mulfx(p1[0], 0x9999);
        p2[0] = sgl_mulfx(p2[0], 0x6666) + t;
        t = sgl_mulfx(p1[1], 0x9999);
        p2[1] = sgl_mulfx(p2[1], 0x6666) + t;
        t = sgl_mulfx(p1[2], 0x9999);
        p2[2] = sgl_mulfx(p2[2], 0x6666) + t;
        t = sgl_mulfx(p0[0], 0xCCCC);
        p1[0] = sgl_mulfx(p1[0], 0x3333) + t;
        t = sgl_mulfx(p0[1], 0xCCCC);
        p1[1] = sgl_mulfx(p1[1], 0x3333) + t;
        t = sgl_mulfx(p0[2], 0xCCCC);
        p1[2] = sgl_mulfx(p1[2], 0x3333) + t;
        p0[0] += nr[0];
        p0[1] += nr[1];
        if (ef_variant == 4 && p0[1] >= 0)
            p0[1] = 0;
        p0[2] += nr[2];
        nr[0] += sgl_mulfx(sgl_cos((s16)(E23_ANGS[k] + 0x1000)), 0x30000);
        nr[1] += -0x20000;
        nr[2] += sgl_mulfx(sgl_sin((s16)(E23_ANGS[k] + 0x1000)), 0x30000);
    }
    /* option FIX_THOR_SPARKS: the sparks' object queued for drawing, as e22_sparks does at this point (the camera looked
     * through above, the two matrix calls below put it back). The original never queues it: the 32 sparks are moved
     * every frame and nothing is drawn */
    if (OPT_FIX_THOR_SPARKS)
        sgl_cmd_queue_obj((u32)E23_SP_OBJ);
    s1st_15650();
    s1st_15650();
    E23_SPK2++;
}

/* the model items' callback (fx_items_stone through x014_model_items; e24_item_attrs's kin, saving 8 bytes of each quad:
 * sort, atr, dir, tex): with the flag on each quad's four fields are saved at the cursor and the quad set (sort | 4,
 * atr 0x14AC, flip 34, texture B's strip n % 4); with it off they are put back */
ORIG(0x0604C3B0) void e23_item_attrs(u8 *it)
{
    EfAttr *t;
    u16 *d, *s;
    u32 n;
    if (!F32(it, 4))
        return;
    t = (EfAttr *)((EfObj *)F32(it, 4))->attrs;
    for (n = 0; n < (u32)((EfObj *)F32(it, 4))->npolys; n++, t++) {
        if (fx_item_save) {
            d = fx_item_cur;
            *(u8 *)d = t->sort;
            d[1] = t->atr;
            d[2] = t->dir;
            d[3] = t->tex;
            fx_item_cur += 4;
            t->sort |= 4;
            t->atr = 0x14AC;
            t->dir = 34;
            t->tex = E23_TB[2 + (n & 3)];
        } else {
            s = fx_item_cur;
            t->sort = *(u8 *)s;
            t->atr = s[1];
            t->dir = s[2];
            t->tex = s[3];
            fx_item_cur += 4;
        }
    }
}

/* the 256 colours (E23_PAL256) of the texture jobs, brightened by d: k = i & 127 (variant 4: folded, 127 - k below 64);
 * red k - 96 (above 96), green 2 (k - 96), blue 3 (k - 80) / 2, each clamped to 0-31; variant 1: red and blue 12 + 10 sin
 * (k x 0x400), green the same (bit 0 flipped on odd i); variant 3: red 16 (1.0 + cos (k x 0x800)), green 20, blue 16 (1.0
 * + sin (k x 0x800)); variant 2: red 16 (1.0 + cos (k x 0x800)), green and blue 16 (1.0 + cos / sin (k x 0x400)); + d,
 * clamped, bit 15 */
ORIG(0x0604C66C) void e23_palette(s32 d)
{
    s32 i, k, r, g, b, ang;
    for (i = 0; i <= 255; i++) {
        k = 127 & i;
        if (ef_variant == 4 && k <= 63)
            k = 127 - k;
        r = 0;
        if (k > 96)
            r = k - 96;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = 3 * (k - 80) / 2;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        if (ef_variant == 1) {
            r = 12 + sgl_mulfx(10, sgl_sin((s16)(k << 10)));
            b = r;
            g = (i & 1) ? (r ^ 1) : r;
        }
        if (ef_variant == 3) {
            ang = (s16)(k << 11);
            r = sgl_mulfx(16, 0x10000 + sgl_cos(ang));
            g = 20;
            b = sgl_mulfx(16, 0x10000 + sgl_sin(ang));
        }
        if (ef_variant == 2) {
            r = sgl_mulfx(16, 0x10000 + sgl_cos((s16)(k << 11)));
            ang = (s16)(k << 10);
            g = sgl_mulfx(16, 0x10000 + sgl_cos(ang));
            b = sgl_mulfx(16, 0x10000 + sgl_sin(ang));
        }
        r += d;
        g += d;
        b += d;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        E23_PAL256[i] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
}

/* the flicker job's callback (rec, n): the first call (n = 0) clears the 256 pairs and sets the first one's first half to
 * (r & 15) 128, and fills the second table (0xFF, 0x400; 0xC8 for the first 16, 0xFA / 16 past 239); every other call
 * two flickers: two neighbouring second halves (random places 192-222) and two neighbouring first halves (192-222) set
 * to (r & 31) 64 + 0xD80 (e24_flicker's kin, the places in other ranges) */
ORIG(0x0604C834) void e23_flicker(u32 rec, s32 n)
{
    s32 i, j, k, a, b;
    if (n == 0) {
        for (i = 0; i <= 255; i++) {
            if (i == 0)
                E23_FLK1[i * 2] = (sgl_rand16() & 15) << 7;
            else
                E23_FLK1[i * 2] = 0;
            E23_FLK1[i * 2 + 1] = 0;
        }
        for (j = 0; j <= 255; j++) {
            E23_FLK2[j * 2] = 0xFF;
            E23_FLK2[j * 2 + 1] = 0x400;
            if (j > 0xEF) {
                E23_FLK2[j * 2] = 0xFA;
                E23_FLK2[j * 2 + 1] = 16;
            }
            if (j <= 15)
                E23_FLK2[j * 2] = 0xC8;
        }
        return;
    }
    for (k = 0; k <= 1; k++) {
        a = (sgl_rand16() & 30) + 0x3C0;
        E23_FLK1[(a & 255) * 2 + 1] = (sgl_rand16() & 31) * 64 + 0xD80;
        E23_FLK1[((a + 1) & 255) * 2 + 1] = (sgl_rand16() & 31) * 64 + 0xD80;
        b = (sgl_rand16() & 30) + 0x3C0;
        E23_FLK1[(b & 255) * 2] = (sgl_rand16() & 31) * 64 + 0xD80;
        E23_FLK1[((b + 1) & 255) * 2] = (sgl_rand16() & 31) * 64 + 0xD80;
    }
}

/* the start (stub 0; block 24's kind): the overlay, the two 16 x 62 textures (A, B), their VDP1 addresses into the DSP
 * jobs, the flicker job and the two texture jobs, the 60-row part and four 15-row strips of each, then three ring
 * objects (16 quads (j, j + 1, j + 18, j + 17) on 34 points: 17 on a circle of radius tab[n], 17 on tab[n + 1], sort 71
 * for the first ring, 70 for the others, textures A / B alternating), the colours (-32), the model ramp, the sparks and
 * the ribbons and bolts, zoom 55, the light 0.4 and a sound */
ORIG(0x0604C984) s32 e23_start(void)
{
    s32 n, i, j, ang, rad;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (E23_STARTED)
        return -1;
    E23_STARTED = 1;
    ef_start(EF_CODE);
    e23_screen_init();
    F8(EF_SCENE, 26) = 1;
    E23_TA[0] = ef_handle_new();
    s1st_tex_set(E23_TA[0], 16, 62, 1, 0, 16);
    E23_TB[0] = ef_handle_new();
    s1st_tex_set(E23_TB[0], 16, 62, 1, 0, 16);
    F32(E23_JOB_TA, 48) = s1st_tex_addr(E23_TA[0]);
    F32(E23_JOB_TB, 48) = s1st_tex_addr(E23_TB[0]);
    ef_dsp_new(17, E23_JOB_A, (u32)e23_flicker, 1);
    s1st_dsp_job_chain(34, E23_JOB_TA, 0);
    s1st_dsp_job_chain(34, E23_JOB_TB, 0);
    E23_TA[1] = ef_handle_new();
    ef_tex_part(E23_TA[1], E23_TA[0], 0, 60, 2);
    E23_TB[1] = ef_handle_new();
    ef_tex_part(E23_TB[1], E23_TB[0], 0, 60, 2);
    for (i = 0; i <= 3; i++) {
        E23_TA[i + 2] = ef_handle_new();
        ef_tex_part(E23_TA[i + 2], E23_TA[0], 15 * i, 15, 2);
    }
    for (i = 0; i <= 3; i++) {
        E23_TB[i + 2] = ef_handle_new();
        ef_tex_part(E23_TB[i + 2], E23_TB[0], 15 * i, 15, 2);
    }
    for (n = 0; n <= 2; n++) {
        for (j = 0; j <= 15; j++) {
            q = &E23_RPOLY[n * 16 + j];
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 18;
            q->v[3] = j + 17;
        }
        o = &E23_OBJS[n];
        o->pts = (u32)E23_RPTS[n * 34];
        o->npts = 34;
        o->polys = (u32)&E23_RPOLY[n * 16];
        o->npolys = 16;
        o->attrs = (u32)&E23_RATTR[n * 16];
        for (j = 0; j <= 15; j++) {
            t = &E23_RATTR[n * 16 + j];
            t->flag = 1;
            t->sort = n ? 70 : 71;
            t->tex = (j & 1) ? E23_TB[1] : E23_TA[1];
            t->atr = 0x14A8;
            t->col = 0xC210;
            t->gou = 0;
            t->dir = 34;
            q = &E23_RPOLY[n * 16 + j];
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 18;
            q->v[3] = j + 17;
        }
        for (j = 0; j <= 16; j++) {
            ang = (s16)(j * 0x1000);
            rad = E23_RADII[n];
            E23_RPTS[n * 34 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
            rad = E23_RADII[n];
            E23_RPTS[n * 34 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
            E23_RPTS[n * 34 + j][1] = 0;
            rad = E23_RADII[n + 1];
            E23_RPTS[n * 34 + 17 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
            rad = E23_RADII[n + 1];
            E23_RPTS[n * 34 + 17 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
            E23_RPTS[n * 34 + 17 + j][1] = 0;
        }
    }
    e23_palette(-32);
    ef_ramps_fn(fx_ramp_stone);
    e23_init();
    e23_init_a();
    e23_init_b();
    ef_zoom_to(55);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
    ef_light_set(0x6666, 0x6666, 0x6666);
    ef_sound_once(0x21F, 2);
    return 0;
}

/* the camera's extra fit: the near side's part 17's point (while the model is there) added with 5.0 */
ORIG(0x0604CDE0) void e23_cam_extra(void)
{
    s32 buf[3];
    u8 *m = EF_SIDE0;
    if (m && F8(m, 0x105)) {
        x014_model_pt(EF_SIDE0, 17, buf);
        x014_fit_add(buf, 0x50000);
    }
}

/* the frame task: the flash first, the sparks (not drawn), the light and texture-job palette, the ribbons' 4 curves of
 * 9 segments (e22's: the head point at (sin sin, sin sin) of the frame count x its group's speeds, 0.05 x (0.5 i) ..., z
 * = i; the second point 3.0 / (group + 1) away along the head's heading), the bolts' 4 curves (each point from a random
 * x of +-5.0, y 10 cos (0.1 ..) and z 20 (sin + 0.2 t) with t = (4 (count % 32) + 11 group) % 64 - segment; the second
 * point 8.0 / (group + 1) away along the heading), then, from the animation's event, the bolts drawn (four turned 0x4000
 * apiece, each mirrored through the creature, at its size / 256, the matrix rolled by a sine), stages 9-10 the four
 * ribbons' sets (every third as the count's parity picks, shown big when the far side is there), then the stages (0:
 * the circle complete; 1: next; 2: the model drawn slice by slice, then freed; 3: the creature's model made; 4: turned,
 * placed and given its animation (48 in variant 1, else 64); 5: wait for the animation; 6: fx_items_stone; 7: grey colours
 * and grow (the palette 2n - 32, a white fade at n = 30 in variant 2, then a sine scale 0.5 -> 1.0, 3.2 up in z); 8 / 9: 60
 * frames, then the effect's moment; 10: the scene's step, back to 9 for 30 frames) and the camera */
ORIG(0x0604CE24) void e23_main_task(void)
{
    s32 buf[15];
    s16 col[6];
    s32 q, i, j, k, s, a, w, x, y, z, amp, p1, p2, v, ang, ang2, flip, t, n, half, fl, v64, sc;
    s32 *pt;
    u8 *m;
    half = 0;
    e23_flash();
    e23_sparks();
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        F8(EF_FAR, 0x103) = 0;
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = E23_LC[0] + sgl_mulfx(sgl_cos((s16)(E23_A << 12)), 0x640000);
    F32(EF_SCENE, 20) = E23_LC[1] + sgl_mulfx(sgl_sin((s16)(E23_A << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    E23_A++;
    if (E23_WARM <= 2)
        E23_WARM++;
    if (E23_WARM == 3)
        E23_WARM = 4;
    else if (E23_WARM == 4) {
        E23_JPH = E23_FR;
        E23_FR++;
    }
    F32(E23_JOB_TB, 4) = (u32)E23_PAL256 + 4 * (E23_JPH & 63);
    F32(E23_JOB_TA, 4) = (u32)E23_PAL256 + 4 * (E23_JPH & 63);
    for (q = 0; q <= 3; q++) {
        p1 = 16 * q;
        p2 = 0x300 + 16 * q;
        for (i = 0; i <= 8; i++) {
            x = 0;
            y = 0;
            if (i == 0) {
                z = sgl_mulfx(i << 16, 0x10000);
            } else {
                amp = sgl_mulfx(i * 0x320000, 0x2000);
                z = sgl_mulfx(i << 16, 0x10000);
                x = sgl_mulfx(sgl_sin((s16)sgl_sin((s16)(-E23_T * p2 + (0x400 + p1) * i))), amp);
                y = sgl_mulfx(sgl_sin((s16)sgl_sin((s16)(-E23_T * (0x250 + p1) + p2 * i))), amp);
            }
            pt = E23_BPTS[0] + 96 * q + 6 * i;
            pt[0] = x;
            pt[1] = y;
            pt[2] = z;
            a = (s16)sgl_atan2(x, y);
            w = s1st_div(0x30000, q + 1);
            pt[3] = x + sgl_mulfx(sgl_cos(a), w);
            pt[4] = y + sgl_mulfx(sgl_sin(a), w);
            pt[5] = z;
        }
    }
    E23_T++;
    s = E23_C2 % 32;
    for (k = 0; k <= 3; k++) {
        for (j = 0; j <= 8; j++) {
            n = (4 * s + 11 * k) % 64 - j;
            x = (sgl_rand16() - 0x8000) * 10;
            t = sgl_sin((s16)(n << 12));
            z = sgl_mulfx(t + 0x3333 * n, 0x140000);
            y = sgl_mulfx(sgl_cos((s16)(0x2800 * n)), 0xA0000);
            pt = E23_APTS[0] + 96 * k + 6 * j;
            pt[0] = x;
            pt[1] = y;
            pt[2] = z;
            a = (s16)sgl_atan2(x, y);
            w = s1st_div(0x80000, k + 1);
            pt[3] = x + sgl_mulfx(sgl_cos(a), w);
            pt[4] = sgl_mulfx(sgl_sin(a), w) + y;
            pt[5] = z;
        }
    }
    E23_C2++;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(0, 1);
    s1st_15650();
    if (E23_ANIM && F8(EF_SIDE0, 0xEE)) {
        E23_X++;
        s1st_sound(0x260);
    }
    if (E23_X) {
        ef_centre_save();
        ef_mid_save();
        ef_near_point(ef_centre);
        if (x014_part_count(EF_SIDE0, 16))
            x014_model_pt(EF_SIDE0, 16, ef_mid);
        v = ef_view(2, 1);
        ef_centre_load();
        ef_mid_load();
        s1st_15620();
        sgl_rot_z((s16)sgl_sin((s16)(E23_W3D4 << 9)));
        E23_W3D4++;
        ang = 0;
        for (k = 0; k <= 3; k++) {
            s1st_15620();
            sgl_rot_z((s16)ang);
            sgl_translate(0, 0x80000, 0);
            sc = v / 256;
            sgl_matrix_scale(sc, sc, sc);
            sgl_cmd_queue_obj((u32)&E23_OBJA[k]);
            s1st_155F0();
            sgl_rot_z((s16)(ang - 0x6000));
            sgl_translate(0, 0x80000, v);
            sgl_matrix_scale(sc, sc, -v / 256);
            sgl_cmd_queue_obj((u32)&E23_OBJA[k]);
            s1st_15650();
            ang += 0x4000;
        }
        s1st_15650();
        s1st_15650();
    }
    if ((u32)(E23_S - 9) <= 1) {
        ef_centre_save();
        ef_mid_save();
        ef_near_point(ef_centre);
        v64 = ef_view(2, 1);
        ef_centre_load();
        ef_mid_load();
        if (F8(EF_SIDE0, 0xF7) || (u32)(E23_S - 9) <= 1)
            E23_FLAG = 1;
        E23_DRAWN++;
        fl = 0;
        if (ef_variant == 2 && E23_DRAWN <= 15)
            fl = 1;
        half = fl;
        if (ef_variant == 2) {
            if (E23_DRAWN == 18)
                s1st_sound(0x248);
            if (E23_DRAWN == 73)
                s1st_sound(0x260);
        }
        flip = E23_DRAWN & 1;
        for (k = 0; k <= 3; k++) {
            z = 0;
            ang = 0;
            for (j = 0; j <= 2; j++) {
                flip ^= 1;
                if (flip == 0) {
                    s1st_15620();
                    sgl_rot_z((s16)ang);
                    m = EF_SIDE1;
                    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47) && E23_FLAG && !fl)
                        sgl_matrix_scale(0x10000, 0x10000, z + v64 / 8);
                    else
                        sgl_matrix_scale(0x8000, 0x8000, 0);
                    sgl_cmd_queue_obj((u32)&E23_OBJB[k]);
                    s1st_15650();
                }
                z += 0x40000;
                ang += 0x5555;
            }
        }
        s1st_15650();
        ef_centre_save();
        ef_near_point(ef_centre);
        ef_view(0, 1);
        ef_centre_load();
        E23_C3E4++;
        ang2 = 0;
        for (k = 0; k <= 3; k++) {
            ang = 0;
            for (j = 0; j <= 2; j++) {
                s1st_15620();
                sgl_rot_y((s16)(ang2 + ang));
                m = EF_SIDE1;
                if (m && F8(m, 0x105) && !F8(EF_SCENE, 47) && E23_FLAG)
                    sgl_matrix_scale(0x10000, 0x10000, 0x10000);
                else
                    sgl_matrix_scale(0x8000, 0x8000, 0);
                sgl_cmd_queue_obj((u32)&E23_OBJA[k]);
                s1st_15650();
                ang += 0x5555;
            }
            ang2 += 0x2000;
        }
        s1st_15650();
    }
    s1st_15650();
    s = E23_S;
    if ((u32)s <= 10) {
        if (s == 0) {
            if (ef_circle_t > 15) {
                E23_S = 1;
                ef_keep_side0();
                x014_preload(0x20C2);
            }
        } else if (s == 1) {
            E23_S = 2;
        } else if (s == 2) {
            if (fx_vis_slice()) {
                E23_S = 3;
                x014_side_free(0);
            }
        } else if (s == 3) {
            x014_side_new(0, ef_keep_unit, 0x20C2, 0, 1);
            E23_S = 4;
        } else if (s == 4) {
            m = EF_SIDE0;
            if (m && F8(m, 0x105)) {
                E23_S = 5;
                F8(EF_SIDE0, 0x103) = 0;
                x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
                x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1], ef_centre[2]);
                x014_model_scale(EF_SIDE0, 0, 0, 0);
                x014_anim_load(EF_SIDE0, ef_variant == 1 ? 48 : 64);
            }
        } else if (s == 5) {
            if (!MEMS16(X014_VAR(116))) {
                x014_anim_b(EF_SIDE0, ef_variant == 1 ? 48 : 64);
                E23_ANIM = 1;
                F8(EF_SIDE0, 0x100) = 1;
                E23_S = 6;
                E23_CNT = 60;
            }
        } else if (s == 6) {
            s1st_sound(0x227);
            fx_items_stone();
            E23_S = 7;
        } else if (s == 7) {
            n = E23_N7;
            if (n <= 30) {
                e23_palette(2 * n - 32);
                if (n == 30) {
                    if (ef_variant == 2) {
                        col[0] = 0xFF;
                        col[1] = 0xFF;
                        col[2] = 0xFF;
                        col[3] = 0;
                        col[4] = 0;
                        col[5] = 0;
                        s1st_fade(95, 1, col);
                        s1st_fade(95, 60, col + 3);
                    }
                    fx_items_stone();
                }
                fx_stone_ramps();
                fx_stone_fade(0x10000);
                sgl_word416_f1(3);
            } else {
                half = 1;
                if (n == 40)
                    sgl_word416_f1(1);
                fx_stone_ramps();
                t = sgl_sin((s16)(E23_A3 - 0x4000));
                t = t / 2 + 0x8000;
                E23_A3 += 0x222;
                if (E23_A3 > 0x7FFF) {
                    t = 0x10000;
                    E23_S = 8;
                }
                fx_stone_fade(t);
            }
            E23_N7++;
            x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1], ef_centre[2] - 0x320000);
            x014_model_scale(EF_SIDE0, 0x10000, 0x10000, 0x10000);
        } else if (s == 8 || s == 9) {
            if (s == 8)
                E23_S = 9;
            ef_keep_preload();
            ef_stage_requeue();
            ef_fit_far();
            if (--E23_CNT == 0) {
                x014_effect_done();
                E23_S = 10;
            }
        } else {
            if (ef_scene_step() < 0) {
                E23_S = 9;
                ef_ramps_fn(fx_ramp_stone);
                E23_CNT = 30;
            }
        }
    }
    x014_fit_clear();
    m = EF_SIDE0;
    if (m && F8(m, 0x105) && (ef_variant == 1 || E23_S != 7)) {
        x014_cam_point(m, buf + 3, 2);
        x014_fit_add(buf + 3, 0x140000);
    }
    s = E23_S;
    if ((u32)s <= 10) {
        if (s == 3 || s == 4) {
            /* no camera work */
        } else if ((u32)(s - 9) <= 1) {
            e23_cam_extra();
            x014_cam_point(EF_SIDE0, buf + 12, 2);
            a = 0;
            m = EF_SIDE1;
            if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
                x014_cam_point(EF_FAR, buf + 9, 2);
                x014_fit_add(buf + 9, F32(EF_FAR, 0x84) / 2);
                a = (s16)ef_angle_y(buf + 9, buf + 12);
            }
            E23_ANG += 0x16C;
            a = (s16)sgl_mulfx(sgl_cos((s16)E23_ANG), a);
            if (a > 0)
                a = (s16)(a / 2);
            x014_fit_angles(a, E23_ANG);
            x014_cam_fit(0);
        } else if (s == 8) {
            e23_cam_extra();
            ef_fit_far();
            ef_cam_clamp(-0x1555, 0x888, 0x71C7, 0x7D2);
            x014_cam_fit(0);
        } else {
            if (s <= 2)
                ef_fit_near();
            m = EF_SIDE0;
            if (s == 7 && ef_variant == 2 && m && F8(m, 0x105)) {
                if (x014_part_count(m, 9)) {
                    x014_model_pt(EF_SIDE0, 9, buf + 6);
                    buf[7] += half ? -0xC0000 : -0x50000;
                    x014_fit_add(buf + 6, 0);
                } else
                    ef_fit_near();
                if (half)
                    ef_cam_clamp(0x11C7, 0x11C7, 0x71C7, -0x7D2);
                else
                    ef_cam_clamp(0x38E, 0xB60, 0x71C7, -0x7D2);
                x014_cam_fit(-0x190000);
            } else {
                e23_cam_extra();
                ef_cam_clamp(-0x1555, 0x888, 0x71C7, 0x7D2);
                x014_cam_fit(0);
            }
        }
    }
    ef_cam_ease(0x1999, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    if ((u32)(E23_S - 9) <= 1) {
        col[0] = -70;
        col[1] = -70;
        col[2] = -70;
        if (s1st_random(100) <= 39)
            v = sgl_rand16() & 127;
        else
            v = 0;
        col[0] = v;
        col[1] = v;
        col[2] = v;
        s = E23_FADEC;
        if (s & 1) {
            col[2] = 0x80 | v;
            col[1] = col[2];
        }
        col[2] = col[2] / 4;
        col[1] = col[1] / 4;
        col[0] = v >> 2;
        E23_FADEC = s + 1;
        s1st_fade(95, 1, col);
    }
}

/* the end (stub 2): the animation stopped, up to 70 frames wait for the animation's flag, the hook and the frame task
 * removed, 10 frames, the creature put at the near side's place and its scale back, the frame task removed again, the
 * kept model put back (ef_keep_restore), wait for the model, the fade */
ORIG(0x0604DF64) s32 e23_end(void)
{
    s32 i;
    u8 *m;
    F8(EF_SIDE0, 0x100) = 0;
    for (i = 0; i <= 69 && !F8(EF_SIDE0, 0xF7); i++)
        s1st_frame_wait(1);
    s1st_hook_reset();
    s1st_task_remove((u32)e23_main_task);
    s1st_frame_wait(10);
    x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1], ef_centre[2]);
    x014_model_scale(EF_SIDE0, 0x10000, 0x10000, 0x10000);
    s1st_task_remove((u32)e23_main_task);
    ef_keep_restore();
    while (!(m = EF_SIDE0) || !F8(m, 0x105))
        s1st_frame_wait(1);
    ef_end_fade();
    return 0;
}
