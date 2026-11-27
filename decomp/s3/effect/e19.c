/* A summon's effect (EFFECT.BIN block 19; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Phoenix
 * (spell 0x26). Fired from the effect test (captured fires), not from a battle cast. The scene of block 20 (the 16 x 16
 * grid of points lit per quad by Gouraud entries from a table of 256 {height, speed} pairs, fx_job_sparkle shared with
 * it; two flat rings of 8 points; the near side's model kept (ef_keep_side0) and swapped for the creature's, 0x20BE)
 * with a different drawing: the grid grows into the scene, a ring of light (8 points) opens round the creature and rises,
 * the creature itself (the near side's model, grown from nothing) flies down a z axis from -150.0 to its place by the
 * floor (e19_main_task stages 0-5), and the camera follows it (e19_fit and e19_cam_move work out where it must stand so
 * that the creature fits; the other camera is X014's fit when the far side is gone). e19_quads_orient turns each quad
 * of an object so that its two nearest points come first (fx_obj_frost's callback in fx_tree_frost); the end (stub 2)
 * is e19_end. */
#include "effect.h"

typedef struct { s16 a, b; } E19Pair;

#define E19_STARTED     (*(s8 *)0x0604D150)         /* the start ran */
#define E19_PAR1        0x0604D198                  /* DSP job parameters (fx_job_sparkle) */
#define E19_JOB_T0      0x0604D1C0                  /* texture 0's job (+48 its VDP1 address) */
#define E19_PAR2        0x0604D1FC                  /* DSP job parameters (e19_job_a) */
#define E19_JOB_T1      0x0604D224
#define E19_JOB_T2      0x0604D260
#define E19_END         (*(s32 *)0x0604D29C)        /* the end ran */
#define E19_P           (*(s32 *)0x0604D2A0)        /* 0 normal, 1 / 2 the far side is gone (or the scene's step) */
#define E19_ANG         (*(s16 *)0x0604D2A4)        /* the alternate camera's swing (+0xB6 a frame) */
#define E19_N           (*(s32 *)0x0604D2A8)        /* stage 4's frames */
#define E19_ANGC        (*(s32 *)0x0604D2AC)        /* the light's angle (x 0x1000) */
#define E19_A           (*(s16 *)0x0604D2B0)        /* the ring's turn (never set) */
#define E19_FLAG        (*(s32 *)0x0604D2B4)        /* the magic circle was seen complete */
#define E19_CNT1        (*(s32 *)0x0604D2B8)        /* the ring of light's frames (to 100) */
#define E19_CNTW        (*(s32 *)0x0604D2BC)        /* the grid's frames (to 1000) */
#define E19_CNT2        (*(s32 *)0x0604D2C0)        /* the circle's frames (to 200) */
#define E19_V           ((s32 *)0x0604D7F4)         /* the creature's place (x, y, z): z flies in */
#define E19_A2          (*(s16 *)0x0604D800)
#define E19_A1          (*(s16 *)0x0604D802)
#define E19_SC4         (*(s32 *)0x0604D804)        /* the creature's scale (copies, not read) */
#define E19_SC8         (*(s32 *)0x0604D808)
#define E19_SC          (*(s32 *)0x0604D80C)        /* the creature's scale (0 up to 2.0) */
#define E19_PAL         ((u16 *)0x0604D814)         /* 128 grey colours (CRAM 0x100; the Gouraud entries') */
#define E19_PAL2        ((u16 *)0x0604D914)         /* 128 colours (CRAM 0x180) */
#define E19_T2          ((E19Pair *)0x0604DA14)     /* [256] the grid's heights (a) and speeds (b) */
#define E19_FA          ((E19Pair *)0x0604E214)     /* [1024] flicker table A */
#define E19_FB          ((E19Pair *)0x0604F214)     /* [1024] and B */
#define E19_RAMP        ((u16 *)0x0604D7B4)         /* the model's ramp (32 colours, ramps 16-31) */
#define E19_JOB         ((s32 *)0x060503DC)         /* DSP job ids */
#define E19_H           ((u16 *)0x060503E4)         /* texture handles */
#define E19_GOU         ((u16 *)0x06050214)         /* 225 Gouraud handles */
#define E19_ITEMTEX     (*(u16 *)0x060504D0)        /* the items' texture */
#define E19_OBJ_C2      ((EfObj *)0x06050430)       /* 16 points, 8 quads */
#define E19_OBJ_GRID    ((EfObj *)0x06050450)       /* 256 points, 225 quads */
#define E19_OBJ_C1      ((EfObj *)0x06050570)       /* 16 points, 8 quads */
#define E19_C2ATTR      ((EfAttr *)0x06050470)
#define E19_C1ATTR      ((EfAttr *)0x060504E0)
#define E19_GPOLY       ((EfPoly *)0x06050590)
#define E19_LC          ((s32 *)0x06050420)         /* the light's circle's centre (x, y, z) */
#define E19_S           (*(s32 *)0x06050584)        /* the stage */
#define E19_PAL1        ((u16 *)0x06051730)         /* 128 colours (not queued) */
#define E19_MAP         ((u16 *)0x06051830)         /* index map of PAL2 */
#define E19_GPTS        ((s32 (*)[3])0x06051930)    /* the grid's points */
#define E19_GATTR       ((EfAttr *)0x06052770)
#define E19_C1POLY      ((EfPoly *)0x06052530)
#define E19_C1PTS       ((s32 (*)[3])0x06052610)
#define E19_C2POLY      ((EfPoly *)0x060526D0)
#define E19_C2PTS       ((s32 (*)[3])0x06053200)
#define E19_CL(x)       ((x) < 0 ? 0 : (x) > 31 ? 31 : (x))

/* an object's quads turned (fx_obj_frost, through fx_tree_frost): each quad's points through the matrix, the two of the
 * greatest depth (z) found; when they are the corners (1, 2), (2, 3) or (3, 0) the quad's four indices are turned by 1,
 * 2 or 3 places so that those two come first; (0, 1) and the corners across are left */
ORIG(0x0604B258) void e19_quads_orient(EfObj *o)
{
    s32 buf[12];
    s16 vi[4];
    s32 *pts = (s32 *)o->pts;
    EfPoly *pl;
    u32 n;
    s32 k, a, b, ma, mb, r;
    for (n = 0, pl = (EfPoly *)o->polys; n < (u32)o->npolys; n++, pl++) {
        for (k = 0; k <= 3; k++) {
            vi[k] = pl->v[k];
            sgl_transform_point(pts[3 * vi[k]], pts[3 * vi[k] + 1], pts[3 * vi[k] + 2], buf + 3 * k);
        }
        a = -1;
        b = -1;
        ma = -0x27100000;
        mb = -0x27100000;
        for (k = 0; k <= 3; k++) {
            r = buf[3 * k + 2];
            if (ma >= r) {
                if (mb < r) {
                    mb = r;
                    b = k;
                }
            } else {
                mb = ma;
                b = a;
                ma = r;
                a = k;
            }
        }
        if ((a == 0 && b == 1) || (a == 1 && b == 0))
            continue;
        if ((a == 1 && b == 2) || (a == 2 && b == 1)) {
            for (k = 0; k <= 3; k++)
                pl->v[k] = vi[(k + 1) & 3];
        } else if ((a == 2 && b == 3) || (a == 3 && b == 2)) {
            for (k = 0; k <= 3; k++)
                pl->v[k] = vi[(k + 2) & 3];
        } else if ((a == 3 && b == 0) || (a == 0 && b == 3)) {
            for (k = 0; k <= 3; k++)
                pl->v[k] = vi[(k + 3) & 3];
        }
    }
}

/* the model items' callback (fx_model_attrs through x014_model_items): the quads not yet touched (sort bit 4 clear) get
 * texture ITEMTEX (strip 3's handle), col 0x4100, atr 0x14A0, flip 2, sort | 4 */
ORIG(0x0604B518) void e19_item_attrs(u8 *it)
{
    EfAttr *t;
    u32 n;
    if (!F32(it, 4))
        return;
    t = (EfAttr *)((EfObj *)F32(it, 4))->attrs;
    for (n = 0; n < (u32)((EfObj *)F32(it, 4))->npolys; n++, t++) {
        if (!(t->sort & 4)) {
            t->sort |= 4;
            t->tex = E19_ITEMTEX;
            t->col = 0x4100;
            t->atr = 0x14A0;
            t->dir = 2;
        }
    }
}

/* a callback on the near side's items (e19_ramp_init): sort | 16 */
ORIG(0x0604B5A4) void e19_item_flag(u8 *it)
{
    it[1] |= 16;
}

/* the model's ramps 16-31 set to a 32-colour table (even i: top two channels 3i/2 (to 31) and i, the low i; odd i: i, 3i/4
 * and i/2), the near side's items flagged */
ORIG(0x0604B5B0) void e19_ramp_init(void)
{
    s32 i, c;
    for (i = 16; i <= 31; i++)
        x014_ramp_set(i, E19_RAMP);
    for (i = 0; i <= 31; i++) {
        if (!(i & 1)) {
            c = i * 3 / 2;
            if (c > 31)
                c = 31;
            E19_RAMP[i] = ((c & 31) << 10 | (i & 31) << 5 | (i & 31)) | 0x8000;
        } else
            E19_RAMP[i] = ((i & 31) << 10 | ((i * 3 / 4) & 31) << 5 | ((i / 2) & 31)) | 0x8000;
    }
    x014_model_items(EF_SIDE0, (u32)e19_item_flag);
}

/* two palettes: PAL1 (red i - 80, green (i - 32) / 2, blue i / 4 + i % 2 + 8, each to 31) and PAL (grey i - 48 (0-31),
 * the Gouraud entries' colours) queued to CRAM 0x100 */
ORIG(0x0604B688) s32 e19_pal1(void)
{
    s32 i, r, g, b, v;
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
        E19_PAL1[i] = ((r & 31) << 10 | (g & 31) << 5 | (b & 31)) | 0x8000;
        v = i - 48;
        if (v < 0)
            v = 0;
        if (v > 31)
            v = 31;
        E19_PAL[i] = ((v & 31) << 10 | (v & 31) << 5 | (v & 31)) | 0x8000;
    }
    return s1st_cram_queue((u32)E19_PAL, 0x100, 0x80);
}

/* PAL2 (red i - 96 on top above 96, green 2i - 192 (0-31), blue (3i - 261) / 2 (0-31); 0x8000 -> 0), its index map
 * ((0x80 + i) x 0x101, 0 for a 0 colour) and CRAM 0x180 */
ORIG(0x0604B770) s32 e19_pal2(void)
{
    s32 i, c1, c2, c3, c, m;
    for (i = 0; i <= 127; i++) {
        c3 = i > 96 ? i - 96 : 0;
        c2 = 2 * i - 0xC0;
        if (c2 < 0)
            c2 = 0;
        if (c2 > 31)
            c2 = 31;
        c1 = (3 * i - 0x105) / 2;
        if (c1 > 31)
            c1 = 31;
        if (c1 < 0)
            c1 = 0;
        c = ((c3 & 31) << 10 | (c2 & 31) << 5 | (c1 & 31)) | 0x8000;
        if (c == 0x8000)
            c = 0;
        E19_PAL2[i] = c;
        if (c) {
            m = 0x80 + i;
            E19_MAP[i] = m << 8 | m;
        } else
            E19_MAP[i] = 0;
    }
    return s1st_cram_queue((u32)E19_PAL2, 0x180, 0x80);
}

/* the flicker job's callback (rec, n): n = 0 sets table A's firsts to i x 0x1B0 / 128 (its seconds 0) and B to {0xFF,
 * 0x400} ({0xFA, 16} above 0x3BF, first 32 {0xC8, ..}); otherwise two flickers of 0xD80-0x1540 (x 64) in A: two pairs' b,
 * then two pairs' a, at random even places from 0x3C0 on */
ORIG(0x0604B830) void e19_job_a(u32 rec, s32 n)
{
    s32 i, c, k, n1, n2, n3, n4, n5, n6;
    if (n == 0) {
        for (i = 0; i <= 0x3FF; i++) {
            E19_FA[i & 0x3FF].a = (i * 0x1B0) / 128;
            E19_FA[i & 0x3FF].b = 0;
        }
        for (i = 0; i <= 0x3FF; i++) {
            E19_FB[i].a = 0xFF;
            E19_FB[i].b = 0x400;
            if (i > 0x3BF) {
                E19_FB[i].a = 0xFA;
                E19_FB[i].b = 16;
            }
            if (i <= 31)
                E19_FB[i].a = 0xC8;
        }
    } else {
        for (c = 1; c <= 2; c++) {
            n1 = sgl_rand16();
            k = (n1 & 30) + 0x3C0;
            n2 = sgl_rand16();
            E19_FA[k & 0x3FF].b = (n2 & 31) * 64 + 0xD80;
            n3 = sgl_rand16();
            E19_FA[(k + 1) & 0x3FF].b = (n3 & 31) * 64 + 0xD80;
            n4 = sgl_rand16();
            k = (n4 & 30) + 0x3C0;
            n5 = sgl_rand16();
            E19_FA[k & 0x3FF].a = (n5 & 31) * 64 + 0xD80;
            n6 = sgl_rand16();
            E19_FA[(k + 1) & 0x3FF].a = (n6 & 31) * 64 + 0xD80;
        }
    }
}

/* the start (stub 0): block 20's (e20_start) with block 19's own textures (0: 48 x 48, 1 and 2: 64 x 62 with the flicker
 * job on both, strips 3 and 4 cut from them, rows 14-61), the grid of 16 x 16 points and 225 quads, a ring of 8 points
 * (two rings, radius 15.0, 25.0 apart, 8 quads), another (radii 0 and 30.0, 8 quads), the palettes, the model's ramp,
 * zoom 85, the light, sound 0x21F */
ORIG(0x0604BA4C) s32 e19_start(void)
{
    s32 i, j, k, a, q, m;
    EfPoly *pl;
    EfAttr *at;
    E19_STARTED = 1;
    ef_start(EF_CODE);
    E19_LC[0] = ef_centre[0];
    F8(EF_SCENE, 26) = 1;
    F8(EF_SCENE, 45) = 0;
    E19_S = 0;
    E19_JOB[0] = ef_dsp_new(17, E19_PAR1, (u32)fx_job_sparkle, 0);
    E19_H[0] = ef_handle_new();
    s1st_tex_set(E19_H[0], 48, 48, 1, 0, 16);
    F32(E19_JOB_T0, 48) = s1st_tex_addr(E19_H[0]);
    s1st_dsp_job_chain(34, E19_JOB_T0, 0);
    E19_H[1] = ef_handle_new();
    s1st_tex_set(E19_H[1], 64, 62, 2, 0, 16);
    E19_H[2] = ef_handle_new();
    s1st_tex_set(E19_H[2], 64, 62, 2, 0, 16);
    E19_H[3] = ef_handle_new();
    ef_tex_part(E19_H[3], E19_H[1], 14, 48, 2);
    E19_H[4] = ef_handle_new();
    ef_tex_part(E19_H[4], E19_H[2], 14, 48, 2);
    E19_ITEMTEX = E19_H[3];
    F32(E19_JOB_T1, 48) = s1st_tex_addr(E19_H[1]);
    F32(E19_JOB_T2, 48) = s1st_tex_addr(E19_H[2]);
    E19_JOB[1] = ef_dsp_new(17, E19_PAR2, (u32)e19_job_a, 0);
    s1st_dsp_job_chain(17, E19_PAR2, (u32)e19_job_a);
    s1st_dsp_job_chain(34, E19_JOB_T1, 0);
    s1st_dsp_job_chain(34, E19_JOB_T2, 0);
    for (i = 0; i <= 0xE0; i++) {
        q = i / 15;
        m = i % 15;
        a = (s16)(q * 16 + m);
        pl = &E19_GPOLY[i];
        pl->v[0] = a;
        pl->v[1] = a + 1;
        pl->v[2] = a + 17;
        pl->v[3] = a + 16;
    }
    E19_OBJ_GRID->pts = (u32)E19_GPTS;
    E19_OBJ_GRID->npts = 0x100;
    E19_OBJ_GRID->polys = (u32)E19_GPOLY;
    E19_OBJ_GRID->npolys = 0xE1;
    E19_OBJ_GRID->attrs = (u32)E19_GATTR;
    for (i = 0; i <= 0xE0; i++)
        E19_GOU[i] = s1st_gou_new(0, 0, 0, 0);
    for (i = 0; i <= 0xE0; i++) {
        at = &E19_GATTR[i];
        at->flag = 1;
        at->sort = 70;
        at->tex = E19_H[0];
        at->atr = 0x14AC;
        at->col = 0;
        at->gou = E19_GOU[i];
        at->dir = 2;
    }
    for (i = 0; i <= 15; i++) {
        for (j = 0; j <= 15; j++) {
            E19_GPTS[16 * i + j][0] = -0x960000 + 0x140000 * j;
            E19_GPTS[16 * i + j][2] = -0x960000 + 0x140000 * i;
        }
    }
    e19_pal1();
    for (k = 0; k <= 7; k++) {
        pl = &E19_C1POLY[k];
        pl->v[3] = k;
        pl->v[2] = (k + 1) % 8;
        pl->v[1] = (k + 1) % 8 + 8;
        pl->v[0] = k % 8 + 8;
    }
    *(u16 *)0x060525DC = 0;
    *(u16 *)0x060525DE = 1;
    *(u16 *)0x060525E0 = 6;
    *(u16 *)0x060525E2 = 7;
    *(u16 *)0x060525F0 = 1;
    *(u16 *)0x060525F2 = 2;
    *(u16 *)0x060525F4 = 5;
    *(u16 *)0x060525F6 = 6;
    *(u16 *)0x06052604 = 2;
    *(u16 *)0x06052606 = 3;
    *(u16 *)0x06052608 = 4;
    *(u16 *)0x0605260A = 5;
    E19_OBJ_C1->pts = (u32)E19_C1PTS;
    E19_OBJ_C1->npts = 16;
    E19_OBJ_C1->polys = (u32)E19_C1POLY;
    E19_OBJ_C1->npolys = 8;
    E19_OBJ_C1->attrs = (u32)E19_C1ATTR;
    for (i = 0; i <= 10; i++) {
        at = &E19_C1ATTR[i];
        at->flag = 1;
        at->tex = (i & 1) ? E19_H[2] : E19_H[1];
        if (i > 7) {
            at->sort = 70;
            at->atr = 0x14E0;
        } else {
            at->sort = 71;
            at->atr = 0x14A0;
        }
        at->col = 0x4100;
        at->gou = E19_GOU[i];
        at->dir = 2;
    }
    for (a = 0; a <= 1; a++) {
        for (j = 0; j <= 7; j++) {
            E19_C1PTS[8 * a + j][1] = -a * 0x190000;
            E19_C1PTS[8 * a + j][0] = sgl_mulfx(sgl_cos((s16)(0x2000 * j)), 0xF0000);
            E19_C1PTS[8 * a + j][2] = sgl_mulfx(sgl_sin((s16)(0x2000 * j)), 0xF0000);
        }
    }
    for (k = 0; k <= 7; k++) {
        pl = &E19_C2POLY[k];
        pl->v[3] = k;
        pl->v[2] = (k + 1) % 8;
        pl->v[1] = (k + 1) % 8 + 8;
        pl->v[0] = k % 8 + 8;
    }
    E19_OBJ_C2->pts = (u32)E19_C2PTS;
    E19_OBJ_C2->npts = 16;
    E19_OBJ_C2->polys = (u32)E19_C2POLY;
    E19_OBJ_C2->npolys = 8;
    E19_OBJ_C2->attrs = (u32)E19_C2ATTR;
    for (i = 0; i <= 7; i++) {
        at = &E19_C2ATTR[i];
        at->flag = 1;
        at->tex = (i & 1) ? E19_H[4] : E19_H[3];
        at->sort = 71;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (a = 0; a <= 1; a++) {
        for (j = 0; j <= 7; j++) {
            E19_C2PTS[8 * a + j][2] = 0;
            E19_C2PTS[8 * a + j][0] = sgl_mulfx(sgl_cos((s16)(0x2000 * j)), a * 0x1E0000);
            E19_C2PTS[8 * a + j][1] = sgl_mulfx(sgl_sin((s16)(0x2000 * j)), a * 0x1E0000);
        }
    }
    e19_pal2();
    e19_ramp_init();
    ef_ramps_fn(fx_ramp_fire2);
    ef_zoom_to(85);
    ef_light_set(0x4CCC, 0x1999, 0x1999);
    s1st_sound(0x21F);
    return 0;
}

/* how far the camera must stand from (c) turned by (a1, a2) for the point p (margin m) to fit: the larger of d and what
 * each of the point's four screen-edge conditions needs (zoom / 8, and the zoom's share at 0x9600 / -0x9600 / 0x4000 /
 * -0x4000 for the sides) less the point's depth */
ORIG(0x0604CD7C) s32 e19_fit(s32 *p, s32 m, s32 *c, s32 d, s32 a1, s32 a2)
{
    s32 buf[3];
    s32 zoom, r, t, u, k;
    zoom = MEMS32(0x060FFC6C);
    s1st_15676();
    sgl_rot_x((s16)-(s16)a1);
    sgl_rot_y((s16)-(s16)a2);
    sgl_translate(-c[0], -c[1], -c[2]);
    sgl_transform_point(p[0], p[1], p[2], buf);
    s1st_15650();
    t = zoom / 8 - buf[2] + m;
    if (d < t)
        d = t;
    for (k = 0; k <= 3; k++) {
        u = buf[k >> 1] + ((k & 1) ? -m : m);
        if ((k & 1) ? u < 0 : u > 0) {
            r = sgl_mulfx(zoom / 16, u / 16);
            t = sgl_div16(((k & 1) ? -1 : 1) * (k < 2 ? 0x9600 : 0x4000), r) - buf[2];
            if (d < t)
                d = t;
        }
    }
    return d;
}

/* the camera eased towards a place d (to 342.0) behind v at the angles (a1, a2) (its y at most -10.0): a quarter of the
 * way for the camera, the same for its target towards v */
ORIG(0x0604CC50) void e19_cam_move(s32 *v, s32 d, s32 a1, s32 a2)
{
    s32 buf[3], k;
    s1st_15676();
    sgl_translate(v[0], v[1], v[2]);
    sgl_rot_y((s16)a2);
    sgl_rot_x((s16)a1);
    if (d > 0x157C0000)
        d = 0x157C0000;
    sgl_transform_point(0, 0, -d, buf);
    if (buf[1] >= -0xA0000)
        buf[1] = -0xA0000;
    for (k = 0; k <= 2; k++)
        ((s32 *)CAM_POS)[k] = (buf[k] + 3 * ((s32 *)CAM_POS)[k]) / 4;
    s1st_15650();
    for (k = 0; k <= 2; k++)
        ((s32 *)CAM_TARGET)[k] = (v[k] + 3 * ((s32 *)CAM_TARGET)[k]) / 4;
}

#define E19_SIDE1_OK() ((m = EF_SIDE1) && F8(m, 0x105) && !F8(EF_SCENE, 47))

/* the frame task: stages 0 (the magic circle complete, then the grid's rise (CNT2 x 20.0 - 750.0 > 0): the near side's
 * model kept and its file queued), 1 (slices of it drawn, then freed and the creature's made), 2 (the creature kept
 * hidden and turned, its items marked, drawn once to flag its quads: stage 3), 3 (scaled up to 2.0 at its place, flying
 * down V.z from -150.0 at 8.0 a frame (x014_model_pos each frame)), 4 (18 frames, sound 0x225), 5 (the effect done as
 * it passes the floor); the grid (heights into its points, the Gouraud entries from the speeds), two rings, the ring of
 * light and the camera (X014's fit while the scene's step or the far side's absence says so, else e19_cam_move on
 * the creature and the far side) */
ORIG(0x0604C0D0) void e19_main_task(void)
{
    s32 b0[3], b2[3], b3[3];
    s32 g, i, j, k, p, q, r, s1, c0, c1, c2, c3, t, v, z, s9, r10, r11, d, step;
    s16 ang;
    u8 *m;
    EfObj *o;
    s32 r14;
    r14 = (s8)ef_scene_step();
    if (E19_END)
        return;
    if (E19_P == 0) {
        if (E19_S != 5)
            goto normal;
        if (E19_SIDE1_OK())
            goto normal;
    }
    if (!E19_SIDE1_OK()) {
        E19_P = 2;
        ef_sound_every(0x225, 50);
    }
    if (E19_P == 1 && E19_V[2] >= 0)
        E19_P = 0;
    if (r14)
        E19_P = 1;
    E19_ANG += 0xB6;
    x014_fit_clear();
    x014_cam_point(EF_SIDE0, b0, 2);
    x014_fit_add(b0, 0x140000);
    x014_fit_angles(-0x222, E19_ANG);
    x014_cam_fit(0);
    ef_cam_ease(0x10000, 0, 0x23280000);
    goto draw;
normal:
    ef_view(0, 0);
    F8(EF_SCENE, 28) = 1;
    if (E19_S <= 1) {
        sgl_transform_point(0x1E0000, -0xA0000, 0x640000, (s32 *)CAM_POS);
        sgl_transform_point(0, -0x3C0000, -0x640000, (s32 *)CAM_TARGET);
    }
    s1st_15650();
    if (E19_S != 5)
        goto draw;
    if (E19_V[2] < 0)
        goto draw;
    E19_A2 = (s16)0xE38F;
    E19_A1 = 0x71C;
    b2[1] = F32(EF_SIDE0, 36);
    b2[2] = F32(EF_SIDE0, 40);
    b2[0] = F32(EF_FAR, 32);
    b2[1] = F32(EF_FAR, 36) + 2 * F32(EF_FAR, 120);
    b2[2] = F32(EF_FAR, 40);
    E19_A2 = ef_angle_y((s32 *)(EF_FAR + 32), (s32 *)(EF_SIDE0 + 32));
    ef_angle_xz((s32 *)(EF_FAR + 32), (s32 *)(EF_SIDE0 + 32));
    E19_A2 = 0xE38;
    d = e19_fit(b2, 0, b2, 0, 0xE38, -0x78E4);
    d = e19_fit((s32 *)(EF_SIDE0 + 32), 0x320000, b2, d, E19_A2, -0x78E4);
    if (d > 0x780000)
        d = 0x780000;
    e19_cam_move(b2, d, E19_A2, -0x78E4);
draw:
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    g = ef_view(0, 1);
    ef_view(0, 0);
    if (E19_S == 1) {
        if (fx_vis_slice()) {
            x014_side_free(0);
            x014_side_new(0, ef_keep_unit, 0x20BE, 0, 1);
            E19_S = 2;
        }
    }
    if (E19_S == 2) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105)) {
            E19_N = 0;
            F8(EF_SIDE0, 0x103) = 0;
            fx_model_attrs(EF_SIDE0);
            x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
            s1st_15676();
            fx_tree_frost((u8 *)F32(EF_SIDE0, 16));
            s1st_15650();
            E19_V[0] = 0;
            E19_V[1] = -0x320000;
            E19_V[2] = 0;
            E19_SC = 0;
            E19_S = 3;
        }
    }
    if (E19_S == 4) {
        if (E19_N > 18) {
            E19_S = 5;
            s1st_sound(0x225);
        }
        E19_N++;
    }
    if (E19_S == 5) {
        ef_keep_preload();
        ef_stage_requeue();
        F8(EF_SCENE, 45) = 1;
        if (E19_V[2] <= 0x176FFFFF)
            E19_V[2] += 0x80000;
        if (E19_V[2] >= g && E19_V[2] < g + 0x80000)
            x014_effect_done();
        if (E19_V[2] > g && r14)
            E19_V[2] = -0x2580000;
    }
    sgl_transform_point(E19_V[0], E19_V[1], E19_V[2], b3);
    if (E19_S > 2)
        x014_model_pos(EF_SIDE0, b3[0], b3[1], b3[2]);
    if (E19_S == 3) {
        E19_SC += 0x147A;
        if (E19_SC > 0x20000) {
            E19_SC = 0x20000;
            E19_S = 4;
        }
        E19_SC4 = E19_SC;
        E19_SC8 = E19_SC;
        x014_model_scale(EF_SIDE0, E19_SC, E19_SC, E19_SC);
    }
    s1st_15650();
    s1st_15620();
    r = sgl_mulfx(sgl_cos((s16)(E19_ANGC << 12)), 0x640000);
    F32(EF_SCENE, 12) = E19_LC[0] + r;
    F32(EF_SCENE, 16) = -0x320000;
    r = sgl_mulfx(sgl_sin((s16)(E19_ANGC << 12)), 0x640000);
    F32(EF_SCENE, 20) = E19_LC[2] + r;
    if (E19_ANGC > 0x8C)
        F8(EF_SCENE, 25) = 1;
    E19_ANGC += 2;
    for (i = 0; i <= 255; i++)
        E19_GPTS[i][1] = E19_T2[i].a << 8;
    for (i = 0; i <= 0xE0; i++) {
        q = i / 15;
        j = i % 15;
        p = (s16)(q * 16 + j);
        if (j != 0 && q != 0)
            c0 = (E19_T2[p].b / 64 + 64) & 127;
        else
            c0 = 0;
        if (j != 14 && q != 0)
            c1 = (E19_T2[p + 1].b / 64 + 64) & 127;
        else
            c1 = 0;
        if (j != 14 && q != 14)
            c2 = (E19_T2[(u8)(p + 17)].b / 64 + 64) & 127;
        else
            c2 = 0;
        if (j != 0 && q != 14)
            c3 = (E19_T2[(u8)(p + 16)].b / 64 + 64) & 127;
        else
            c3 = 0;
        s1st_gou_set(E19_GOU[i], (s16)E19_PAL[c0], (s16)E19_PAL[c1], (s16)E19_PAL[c2], (s16)E19_PAL[c3]);
    }
    if (E19_FLAG == 0 && ef_circle_t <= 15)
        E19_CNT1 = 0;
    else
        E19_FLAG = 1;
    /* the ring of light: ring 0 (8 points at radius 23.0) */
    for (j = 0; j <= 7; j++) {
        s9 = sgl_mulfx(sgl_sin(E19_T2[j].b), 0);
        E19_C1PTS[j][1] = 0 + s9;
        E19_C1PTS[j][0] = sgl_mulfx(sgl_cos((s16)(E19_A + 0x2000 * j)), 23 << 16);
        E19_C1PTS[j][2] = sgl_mulfx(sgl_sin((s16)(E19_A + 0x2000 * j)), 23 << 16);
    }
    /* and ring 1 (rising and widening with the frames) */
    t = E19_CNT1 - 20;
    if (t < 0)
        t = 0;
    r10 = t * -0x140000;
    if (r10 < -0xA00000) {
        r10 = -0xA00000;
        E19_OBJ_C1->npolys = 11;
    }
    r11 = (t - 8) << 18;
    if (r11 < 0)
        r11 = 0;
    if (r11 > 0x190000)
        r11 = 0x190000;
    for (j = 0; j <= 7; j++) {
        s9 = sgl_mulfx(sgl_sin(E19_T2[8 + j].b), r10 / 4);
        E19_C1PTS[8 + j][1] = r10 + s9;
        E19_C1PTS[8 + j][0] = sgl_mulfx(sgl_cos((s16)(E19_A + 0x2000 * j)), r11);
        E19_C1PTS[8 + j][2] = sgl_mulfx(sgl_sin((s16)(E19_A + 0x2000 * j)), r11);
    }
    E19_CNT1 = E19_CNT1 + 1 > 100 ? 100 : E19_CNT1 + 1;
    s1st_dsp_tick(E19_JOB[1]);
    if (ef_circle_t != 0) {
        v = ef_circle_t * 0x2000;
        s1st_15620();
        sgl_translate(0, -0x320000, -0x14A0000);
        sgl_rot_x(-0x4000);
        sgl_matrix_scale(v, v, v);
        sgl_cmd_queue_obj((u32)E19_OBJ_C1);
        s1st_15650();
    }
    if (E19_CNTW > 71) {
        v = (E19_CNTW - 70) << 12;
        if (v > 0x13332)
            v = 0x13333;
        s1st_15620();
        sgl_translate(0, 0, g / 2);
        sgl_matrix_scale(v, v, v);
        sgl_cmd_queue_obj((u32)E19_OBJ_GRID);
        s1st_15650();
    }
    if (ef_circle_t > 15) {
        z = E19_CNT2 * 0x140000 + -0x2EE0000;
        if (z > 0) {
            if (E19_S == 0) {
                E19_S = 1;
                ef_keep_side0();
                x014_preload(0x20BE);
                s1st_sound(0x223);
            }
            z = 0;
        }
        s1st_15620();
        step = 0;
        if (E19_S == 5) {
            z = E19_V[2];
            if (z > g && E19_P == 0) {
                z = g;
                v = (E19_V[2] - g) / 1024;
                if (v <= 0xFFFF) {
                    step = 3 * sgl_sin((s16)v);
                    if (step < 0)
                        step = step / 4;
                }
            }
            sgl_translate(E19_V[0], E19_V[1], z);
        } else
            sgl_translate(0, -0x320000, z);
        s1st_scale_diag(step + 0x20000, step + 0x20000, step + 0x20000);
        sgl_rot_z((s16)(E19_CNT2 << 10));
        sgl_cmd_queue_obj((u32)E19_OBJ_C2);
        s1st_15650();
        E19_CNT2 = E19_CNT2 + 1 > 0xC8 ? 0xC8 : E19_CNT2 + 1;
    }
    E19_CNTW = E19_CNTW + 1 > 1000 ? 1000 : E19_CNTW + 1;
    s1st_15650();
    s1st_15650();
    s1st_dsp_tick(E19_JOB[0]);
    s1st_15650();
}

/* the end (stub 2): the model put back at the near side's centre and its scale 1.0, the 225 Gouraud entries given back,
 * the end flag set, the kept model put back and waited for, a fade (255, 128, 0) over a frame, the usual end fade, sound
 * 0x220 */
ORIG(0x0604CF38) s32 e19_end(void)
{
    s32 i;
    s16 col[3];
    u8 *m;
    x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1], ef_centre[2]);
    x014_model_scale(EF_SIDE0, 0x10000, 0x10000, 0x10000);
    for (i = 0; i <= 0xE0; i++)
        s1st_gou_free(E19_GOU[i]);
    E19_END = 1;
    ef_keep_restore();
    PC_WAIT_DECL(pcw2)
    while (PC_WAIT_WHILE(pcw2, "e19_end", !(m = EF_SIDE0) || !F8(m, 0x105)))
        s1st_frame_wait(1);
    col[0] = 0xFF;
    col[1] = 0x80;
    col[2] = 0;
    s1st_fade(29, 1, col);
    ef_end_fade();
    s1st_sound(0x220);
    return 0;
}
