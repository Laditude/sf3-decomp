/* A summon's effect (EFFECT.BIN block 58; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Proserpina
 * (spell 0x3E). Fired from the effect test (captured s62l0, s62l1), not from a battle cast. All 14 functions are the
 * block's own (none shared). */
#include "effect.h"

#define s1st_direction_  CALLF(FN1ST(0x0601464C), void, (s32 *, s32 *, s32 *))   /* 1ST's direction between two points */
#define s1st_16CE6_      CALLF(0x06016CE6, void, (u32))                          /* (1ST's library, no C) */
#define sgl_cmd_origin_  CALLF(FN1ST(0x06009CC8), void, (s32 *))                 /* the light's direction through the camera */

#define e58_udiv        CALLF(0x06021024, u32, (u32, u32, u32))   /* s1st_udiv; the third register (the dividend again) is what the original leaves in r6 */
#define E58_THRESH      MEMS32(0x0604D2B4)          /* depth beyond which the model's quads are re-skinned (e58_obj_cb) */
#define E58_DRAW_T      MEMS32(0x0604D2B8)          /* e58_rings' calls */
#define E58_MODE        MEMS16(0x0604D2BC)          /* the grid's animation: 1, 2, 3 or 0 */
#define E58_NA          MEMS16(0x0604D2BE)          /* its first counter */
#define E58_NB          MEMS16(0x0604D2C0)          /* its second counter */
#define E58_T           MEMS32(0x0604D2C4)          /* its calls (bit 0: the counters wait) */
#define E58_ANG         MEMS32(0x0604D2C8)          /* the light's angle (x 0x1000) */
#define E58_SKIN_TEX    MEMS16(0x0604F9E0)          /* the texture of the model's re-skinned quads */
#define E58_PAL         ((u16 *)0x0604F544)         /* 32 colours (CRAM 0x100) */
#define E58_BUF         ((u8 *)0x0604F5A0)          /* e58_rings' near point (ef_near_point's out) */
#define E58_LC          ((s32 *)0x0604F5C0)         /* the light's circle's centre */
#define E58_DIR         ((s32 *)0x0604F5E0)         /* a point and its direction (s1st_direction) */
#define E58_OBJ_A       ((EfObj *)0x0604F5F0)       /* 48 points, 12 quads (the rings' sprites) */
#define E58_OBJ_B       ((EfObj *)0x0604F610)       /* 200 points, 168 quads (the grid) */
#define E58_A_PTS       ((s32 (*)[3])0x06050930)
#define E58_A_ATTR      ((EfAttr *)0x06050B70)
#define E58_A_POLY      ((EfPoly *)0x06051D40)
#define E58_B_PTS       ((s32 (*)[3])0x06050C00)
#define E58_B_POLY      ((EfPoly *)0x0604FC00)
#define E58_B_ATTR      ((EfAttr *)0x06051560)
#define E58_A_TEX       MEMS32(0x0604FBFC)          /* the 8 x 8 texture's handle */
#define E58_B_TEX       MEMS16(0x06050920)          /* the grid's texture */
#define E58_TAB         ((s16 (*)[2])0x0604ED44)    /* per grid point: a wave height */
/* the near side model's colour table in VDP1's memory (its +76). While the grid rises there is no near side model (stages 1-2 of
 * e58_main_task): the Saturn then reads its BIOS's word at 0x4C, 0x2000, and the colours go to 0x25C10000; on the PC that word is
 * 0 and they went over the start of the drawing list, and nothing VDP1 draws showed for the rest of the summon (found 13 Dec 2026
 * in SF3PC's recorded game story_ch7). The PC takes the table x014_model_load gives the near side, the creature's a moment later */
#ifdef PLATFORM_PC
#define E58_PAL_SLOT    (EF_SIDE0 ? FU16(EF_SIDE0, 76) : 0xFE00)
#else
#define E58_PAL_SLOT    FU16(EF_SIDE0, 76)
#endif

/* the model's object callback (fx_tree_skin's): each quad's first point through the matrix; deeper than E58_THRESH the
 * quad is given sort 0xC6, the texture E58_SKIN_TEX, atr 0x14AC, colour 0 and direction 2 */
ORIG(0x0604B848) void e58_obj_cb(EfObj *o)
{
    s32 pt[3];
    u32 i;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
    for (i = 0; i < (u32)o->npolys; i++, q++, t++) {
        s1st_13224(o->pts + (s16)q->v[0] * 12, pt);
        if (pt[1] > E58_THRESH) {
            t->sort = 0xC6;
            t->tex = E58_SKIN_TEX;
            t->atr = 0x14AC;
            t->col = 0;
            t->dir = 2;
        }
    }
}

/* 31 colours (CRAM 0x100, 32 entries, the first 0): colour i has bits 0-4 i / 2, bits 5-9 3i / 2, bits 10-14 4i, each
 * clamped to 0-31, and bit 15 */
ORIG(0x0604B994) void e58_pal(void)
{
    s32 i, a, b, c;
    E58_PAL[0] = 0;
    for (i = 1; i <= 31; i++) {
        a = i / 2;
        b = i * 3 / 2;
        c = i * 4;
        a = a < 0 ? 0 : a > 31 ? 31 : a;
        b = b < 0 ? 0 : b > 31 ? 31 : b;
        c = c < 0 ? 0 : c > 31 ? 31 : c;
        E58_PAL[i] = (c & 31) << 10 | (b & 31) << 5 | (a & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E58_PAL, 0x100, 32);
}

/* the rings' sprites (e58_pal first): an 8 x 8 texture (byte 3 (16 - (x + y)) / 2), the object of 12 quads over 48 points (each quad
 * 4i, 4i+1, 4i+3, 4i+2; sort 70, texture A_TEX, atr 0x14A0, col 0x100, dir 2), the points of each a random centre
 * (x 20, y 10, z 20 times a number in -0x8000..0x7FFF) and its corners (-1.0 and +1.0 about x, 0.5 above, the last
 * 1.0 deeper, and (but for the first quad) 1.0 higher) */
ORIG(0x0604BA34) void e58_objects(void)
{
    u8 buf[64];
    s32 i, j, h, x, y, z, k;
    s32 *p;
    EfPoly *q;
    EfAttr *t;
    e58_pal();
    for (j = 0, k = 0; j <= 7; j++)
        for (i = 0; i <= 7; i++)
            buf[k++] = (3 * (16 - (j + i))) / 2;
    h = ef_handle_new();
    E58_A_TEX = h;
    s1st_tex_set(h, 8, 8, 2, (u32)buf, 16);
    for (i = 0; i <= 11; i++) {
        q = &E58_A_POLY[i];
        q->v[0] = i * 4;
        q->v[1] = i * 4 + 1;
        q->v[2] = i * 4 + 3;
        q->v[3] = i * 4 + 2;
    }
    E58_OBJ_A->pts = (u32)E58_A_PTS;
    E58_OBJ_A->npts = 48;
    E58_OBJ_A->polys = (u32)E58_A_POLY;
    E58_OBJ_A->npolys = 12;
    E58_OBJ_A->attrs = (u32)E58_A_ATTR;
    for (i = 0; i <= 11; i++) {
        t = &E58_A_ATTR[i];
        t->flag = 1;
        t->sort = 70;
        t->tex = E58_A_TEX;
        t->atr = 0x14A0;
        t->col = 0x100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 11; i++) {
        p = E58_A_PTS[i * 4];
        x = (sgl_rand16() - 0x8000) * 20;
        y = (sgl_rand16() - 0x8000) * 10;
        z = (sgl_rand16() - 0x8000) * 20;
        p[0] = x;
        p[2] = z;
        p[1] = y;
        p[3] = x - 0x10000;
        p[3 + 1] = y + 0x8000;
        p[3 + 2] = z;
        p[6] = x + 0x10000;
        p[6 + 1] = y + 0x8000;
        p[6 + 2] = z;
        p[9] = x;
        p[9 + 2] = z + 0x10000;
        p[9 + 1] = i == 0 ? y : y + 0x10000;
    }
}

/* the sprites drawn: ten times a matrix pushed, moved by (x 2.0 a sprite - 10.0, 0, z = (the calls x 35.0 + 60.0 a
 * sprite) mod 4 x the view), turned a quarter about x, then about y and z by the calls and the sprite, scaled 2.5,
 * and the object queued */
ORIG(0x0604BC4C) void e58_rings(void)
{
    s32 n, view, x, ang;
    u32 z, m, a;
    ef_near_point((s32 *)E58_BUF);
    view = ef_view(2, 1);
    sgl_translate(0, 0, 0x140000);
    s1st_15620();
    for (n = 0, x = 0, z = 0; n <= 9; n++, x += 0x20000, z += 0x3C0000) {
        s1st_155F0();
        m = (u32)view * 4;
        a = (u32)(E58_DRAW_T * 0x230000) + z;
        sgl_translate(x - 0xA0000, 0, a - e58_udiv(a, m, a) * m);
        sgl_rot_x(-0x4000);
        sgl_rot_y((s16)(E58_DRAW_T * 0xCDE + x / 10));
        ang = (n << 16) / 10;
        sgl_rot_z((s16)(E58_DRAW_T * 512 + ang));
        sgl_matrix_scale(0x28000, 0x28000, 0x28000);
        sgl_cmd_queue_obj((u32)E58_OBJ_A);
    }
    s1st_15650();
    s1st_15650();
    E58_DRAW_T++;
}

/* the grid: 168 quads (the quad i joins the points 8 (i / 7) + i % 7 and its neighbour on that and the next row; random
 * normals) over 25 x 8 points (x 8.0 a column, z 7.0 (row - 7), y random -8.0..+8.0, the last column's x up to 16.0
 * more), textured with E58_B_TEX (sort 127, atr 0x14E8) */
ORIG(0x0604BD9C) void e58_grid_init(void)
{
    s32 i, j, b;
    EfPoly *q;
    EfAttr *t;
    s32 *p;
    for (i = 0; i <= 167; i++) {
        q = &E58_B_POLY[i];
        b = i / 7 * 8 + i % 7;
        q->v[0] = b;
        q->v[1] = b + 1;
        q->v[2] = b + 9;
        q->v[3] = b + 8;
        q->norm[0] = sgl_rand16();
        q->norm[1] = sgl_rand16();
        q->norm[2] = sgl_rand16();
    }
    E58_OBJ_B->pts = (u32)E58_B_PTS;
    E58_OBJ_B->npts = 200;
    E58_OBJ_B->polys = (u32)E58_B_POLY;
    E58_OBJ_B->npolys = 168;
    E58_OBJ_B->attrs = (u32)E58_B_ATTR;
    for (i = 0; i <= 167; i++) {
        t = &E58_B_ATTR[i];
        t->flag = 1;
        t->sort = 127;
        t->tex = E58_B_TEX;
        t->atr = 0x14E8;
        t->col = 0;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 24; i++) {
        for (j = 0; j <= 7; j++) {
            p = E58_B_PTS[i * 8 + j];
            p[0] = j * 0x80000;
            p[2] = (i - 7) * 0x70000;
            p[1] = (sgl_rand16() << 4) - 0x80000;
            if (j == 7)
                p[0] += sgl_rand16() << 4;
        }
    }
}

/* the grid's per-frame work. E58_MODE 1, 2 or 3 counts a counter (NA: 15 or 24 steps, NB: 24 steps, a sound now and
 * then) on every second call and then ends. Rows below NA get the sort 70; rows below NB the skin texture and sort | 8.
 * The wave: the points of the rows from NB on are lifted by their table value x -0x800 (rows over 18: x 3 - 10.0; the row
 * NB: - 5.0; the others half it - 8.0), a positive height quartered, the last column, the last row and the first row
 * 0. Then the light circles (centre + 100.0 x cos / sin of the angle x 0x1000, 50.0 up), its direction from the
 * grid's point, the model's 32 colours (ramp 2) copied into CRAM (the near side's +76), and the grid drawn twice
 * (once mirrored in x) at that point */
ORIG(0x0604BF84) void e58_grid_step(void)
{
    s32 lp[3], dir[3], w[3];
    u16 pal[32][4];
    u16 *ramp;
    s32 i, j, k, p, v, t, base;
    if (E58_MODE == 1) {
        if (!(E58_T & 1))
            E58_NA++;
        if (E58_NA == 15) {
            E58_MODE = 0;
            E58_T = 0;
        }
    } else if (E58_MODE == 2) {
        if (!(E58_T & 1))
            E58_NA++;
        if (E58_NA == 24) {
            E58_MODE = 0;
            E58_T = 0;
        }
    } else if (E58_MODE == 3) {
        if (!(E58_T & 1))
            E58_NB++;
        if (s1st_random(2) == 0)
            ef_sound_every(0x21D, 2);
        if (E58_NB == 24) {
            E58_MODE = 0;
            E58_T = 0;
        }
    }
    for (k = 0, base = 0; k <= 23; k++, base += 7) {
        if (k < E58_NA)
            for (j = 0; j <= 6; j++)
                E58_B_ATTR[base + j].sort = 70;
        if (k < E58_NB)
            for (j = 0; j <= 6; j++) {
                E58_B_ATTR[base + j].tex = E58_SKIN_TEX;
                E58_B_ATTR[base + j].sort |= 8;
            }
    }
    for (k = 0; k <= 24; k++) {
        if (k < E58_NB)
            continue;
        for (j = 0; j <= 7; j++) {
            p = k * 8 + j;
            t = E58_TAB[p][0] * -0x800;
            if (k > 18)
                v = t * 3 - 0xA0000;
            else if (k == E58_NB)
                v = t - 0x50000;
            else
                v = t / 2 - 0x80000;
            if (v > 0)
                v /= 4;
            if (j == 7)
                v = 0;
            if (k == 24)
                v = 0;
            if (k == 0)
                v = 0;
            E58_B_PTS[p][1] = v;
        }
    }
    E58_T++;
    lp[0] = E58_LC[0] + sgl_cos((s16)(E58_ANG << 12)) * 100;
    lp[1] = -0x320000;
    lp[2] = E58_LC[2] + sgl_sin((s16)(E58_ANG << 12)) * 100;
    E58_ANG += 2;
    s1st_direction_(lp, E58_DIR, dir);
    ramp = x014_ramp_of(2);
    for (i = 0; i <= 31; i++) {
        pal[i][0] = ramp[i];
        pal[i][1] = ramp[i];
        pal[i][2] = ramp[i];
        pal[i][3] = ramp[i];
    }
    sgl_scu_copy(0x25C00000 + E58_PAL_SLOT * 8, (u32)pal, 0x100);
    s1st_16CE6_(E58_PAL_SLOT);
    s1st_15620();
    sgl_translate(E58_DIR[0], E58_DIR[1], E58_DIR[2]);
    sgl_matrix_apply(dir, w);
    sgl_cmd_origin_(w);
    sgl_cmd_queue_obj((u32)E58_OBJ_B);
    sgl_matrix_scale(-0x10000, 0x10000, 0x10000);
    sgl_cmd_queue_obj((u32)E58_OBJ_B);
    s1st_15650();
}

#define E58_TRI         ((s32 (*)[9])0x0604F630)    /* a triangle's three points copied (36 bytes each) */
#define E58_TRI_OBJ     ((EfObj *)0x0604F9F0)       /* an object each (1 quad of 3 points) */
#define E58_CEN         ((s32 (*)[6])0x06051E30)    /* a triangle's centre and its drift (24 bytes each) */
#define E58_NTRI        MEMS16(0x0604FBF8)          /* the model's triangles */
#define E58_SPIN        MEMS32(0x0604D2CC)          /* the triangles' turn (+1 a call) */
#define E58_ITEMS_N     MEMS32(0x0604D2D0)          /* e58_items_step's calls */
#define E58_STARTED     MEM8(0x0604DDD4)            /* the start ran (once only) */

/* the model, once it is there (side0 +0x105): its first object's quads become 1-quad objects of three points copied
 * (E58_TRI, the original quad's v = 0, 1, 2, 0), each with the centre of its points and a zero drift (E58_CEN); the
 * model's flag +0x108 is set, a point of it (48) fetched (unused) */
ORIG(0x0604C2E8) void e58_model_prep(void)
{
    s32 pt[4];
    s32 i;
    EfObj *ob;
    EfPoly *q;
    u8 *pts;
    s32 *c;
    s32 *tr;
    if (!EF_SIDE0)
        return;
    if (!F8(EF_SIDE0, 0x105))
        return;
    ob = (EfObj *)F32(F32(F32(EF_SIDE0, 0), 0), 4);
    F8(EF_SIDE0, 0x108) = 1;
    x014_model_pt(EF_SIDE0, 48, pt);
    if (!ob)
        return;
    pts = (u8 *)ob->pts;
    q = (EfPoly *)ob->polys;
    E58_NTRI = ob->npolys;
    if ((s16)ob->npolys <= 0)
        return;
    c = E58_CEN[0];
    tr = E58_TRI[0];
    for (i = 0; i < (s16)E58_NTRI; i++, q++, tr += 9, c += 6) {
        tr[0] = F32(pts, q->v[0] * 12);
        tr[1] = F32(pts, q->v[0] * 12 + 4);
        tr[2] = F32(pts, q->v[0] * 12 + 8);
        tr[3] = F32(pts, q->v[1] * 12);
        tr[4] = F32(pts, q->v[1] * 12 + 4);
        tr[5] = F32(pts, q->v[1] * 12 + 8);
        tr[6] = F32(pts, q->v[2] * 12);
        tr[7] = F32(pts, q->v[2] * 12 + 4);
        tr[8] = F32(pts, q->v[2] * 12 + 8);
        q->v[0] = 0;
        q->v[1] = 1;
        q->v[2] = 2;
        q->v[3] = 0;
        E58_TRI_OBJ[i].pts = (u32)tr;
        E58_TRI_OBJ[i].npts = 3;
        E58_TRI_OBJ[i].polys = (u32)q;
        E58_TRI_OBJ[i].npolys = 1;
        E58_TRI_OBJ[i].attrs = ob->attrs + i * 12;
        c[0] = (tr[0] + tr[3] + tr[6]) / 3;
        c[1] = (tr[1] + tr[4] + tr[7]) / 3;
        c[2] = (tr[2] + tr[5] + tr[8]) / 3;
        c[3] = 0;
        c[4] = 0;
        c[5] = 0;
    }
}

/* a model item's callback (e58_items_step; x014_model_items_placed): for the item of kind 48 each triangle object
 * (E58_TRI_OBJ) is drawn turned about y by the spin x 256 and about x by the spin x 1024 about its centre and moved by
 * its drift, and the drift grows by the triangle's normal x (8 x a random number + 1.0) per axis; the spin +1 on any
 * item */
ORIG(0x0604C488) void e58_item_cb(u8 *it)
{
    s32 i, a, r;
    s32 *e;
    s32 *nm;
    if (it[0] == 48 && (s16)E58_NTRI > 0) {
        nm = (s32 *)F32(F32(it, 4), 8);
        for (i = 0, e = E58_CEN[0]; i < (s16)E58_NTRI; i++, e += 6, nm += 5) {
            s1st_15620();
            sgl_translate(e[3], e[4], e[5]);
            sgl_translate(e[0], e[1], e[2]);
            sgl_rot_y((s16)(E58_SPIN << 8));
            sgl_rot_x((s16)(E58_SPIN << 10));
            sgl_translate(-e[0], -e[1], -e[2]);
            sgl_cmd_queue_obj((u32)&E58_TRI_OBJ[i]);
            s1st_15650();
            for (a = 0; a < 3; a++) {
                r = sgl_rand16();
                e[3 + a] += sgl_mulfx(nm[a], r * 8 + 0x10000);
            }
        }
    }
    E58_SPIN++;
}

/* the model's items drawn through e58_item_cb for the first 30 calls */
ORIG(0x0604C5B0) void e58_items_step(void)
{
    if (E58_ITEMS_N++ <= 29) {
        s1st_15620();
        x014_model_items_placed(EF_SIDE0, (u32)e58_item_cb);
        s1st_15650();
    }
}

/* (x014_model_items's callback, through the shared 0x0604C610) an item of kind 48 gets sort byte 2 */
ORIG(0x0604C5FC) void e58_item_mark(u8 *it)
{
    if (it[0] == 48)
        it[1] = 2;
}

/* the model's first object's attributes: bits 0-1 of every atr word set */
ORIG(0x0604C62C) void e58_atr_set(void)
{
    EfObj *ob;
    EfAttr *t;
    u32 i;
    if (!EF_SIDE0)
        return;
    if (!F8(EF_SIDE0, 0x105))
        return;
    ob = (EfObj *)F32(F32(F32(EF_SIDE0, 0), 0), 4);
    if (!ob)
        return;
    t = (EfAttr *)ob->attrs;
    for (i = 0; i < (u32)ob->npolys; i++, t++)
        t->atr |= 3;
}

/* the start (stub 0): once only; ef_start, fx_glow_init_ice, two 32 x 32 textures from X014's data (0x0604D92E: the
 * model's skin, handle at 0x0604F9E0; 0x0604D2D4: the grid's), the ripple job (17, fx_dsp_drops), zoom 60, the light
 * 0x8000 each, the grid and the sprites */
ORIG(0x0604C670) s32 e58_start(void)
{
    s32 h;
    if (E58_STARTED)
        return -1;
    E58_STARTED = 1;
    ef_start(EF_CODE);
    fx_glow_init_ice();
    F8(EF_SCENE, 26) = 1;
    s1st_decompress(0x0604D92E, 0x060A8000);
    h = ef_handle_new();
    E58_SKIN_TEX = h;
    s1st_tex_set((u16)h, 32, 32, 1, 0x060A8000, 16);
    s1st_decompress(0x0604D2D4, 0x060A8000);
    h = ef_handle_new();
    E58_B_TEX = h;
    s1st_tex_set((u16)h, 32, 32, 1, 0x060A8000, 16);
    ef_dsp_new(17, 0x0604D28C, (u32)fx_dsp_drops, 1);
    ef_zoom_to(60);
    ef_light_set(0x8000, 0x8000, 0x8000);
    e58_grid_init();
    e58_objects();
    return 0;
}

#define E58_S           MEMS16(0x0604DDDC)          /* the frame task's stage */
#define E58_Z           MEMS32(0x0604DDD8)          /* the camera's phase */
#define E58_ITEMS_ON    MEM8(0x0604DDDE)            /* e58_items_step runs */
#define E58_RINGS_ON    MEM8(0x0604DDDF)            /* e58_rings runs */
#define E58_PH4         MEMS32(0x0604DDE0)          /* stage 4 phase (x 0x222 a frame) */
#define E58_C4          MEMS32(0x0604DDE4)          /* stage 4 frames */
#define E58_C5          MEMS32(0x0604DDE8)          /* stage 5 frames */
#define E58_C6          MEMS32(0x0604DDEC)          /* stage 6 frames */
#define E58_F0          MEMS32(0x0604DDF0)          /* (cleared when stage 8 ends) */
#define E58_LA          MEMS32(0x0604DDF4)          /* the light angle (x 0x800) */
#define E58_LB          MEMS32(0x0604DDF8)          /* the light colour phase */
#define E58_CAMANG      MEMS16(0x0604DDFC)          /* the camera heading */
#define E58_C2          MEMS32(0x0604DE00)          /* the camera phase 2 frames */
#define E58_CAMINIT     MEM8(0x0604DE04)            /* the heading was taken */
#define E58_C3          MEMS32(0x0604DE08)          /* the camera phase 3 frames */

/* the frame task (Proserpina, spell 0x3E). The stages: 0: the creature model (file 0x20C8) queued once the
 * circle is complete (the near side model kept), its position noted (near point, 5.0 deeper); 1: the model drawn
 * slice by slice (fx_vis_slice), then freed and the grid rising (E58_MODE 1); 2: the creature model made; 3: it is
 * turned, placed 5.0 up, scaled 0, its items marked, the sound 0x230; 4: it rises (its scale grows with a sine
 * phase, 0x222 a frame, 5.0 of height), camera phase 1 after 20 frames; 5: 25 frames, sound 0x259 and
 * e58_atr_set, then at 55 e58_model_prep, sound 0x261 and the items drawn; 6: at 10 frames the camera phase 2, at 70
 * the rings on and sound 0x21B, at 100 the grid in mode 2; 7: when the grid is idle, mode 3 and the threshold 0;
 * 8: the effect done when the threshold has risen; 9: back to 8 when the scene step says so. Every frame
 * after the fade: the grid, the items and the rings drawn, the threshold moved by the model centre, the light
 * (circling the centre, its colour waving), the camera by phase */
ORIG(0x0604C774) void e58_main_task(void)
{
    u8 **ps0 = (u8 **)X014_VAR(95);
    u8 **ps1 = (u8 **)X014_VAR(96);
    u8 *sc = EF_SCENE;
    s32 mid[3];
    s32 pt[3];
    s32 r, size;
    u8 *m;
    fx_glow_draw2();
    s1st_debug_number(E58_S, 10, 10);
    if (E58_S == 0) {
        if (ef_circle_t > 15) {
            ef_keep_side0();
            x014_preload(0x20C8);
            E58_DIR[0] = ((s32 *)E58_BUF)[0];
            E58_DIR[1] = 0;
            E58_DIR[2] = ((s32 *)E58_BUF)[2] + 0x50000;
            E58_S++;
        }
    } else if (E58_S == 1) {
        if (fx_vis_slice()) {
            x014_side_free(0);
            E58_MODE = 1;
            E58_S++;
        }
    } else if (E58_S == 2) {
        if (E58_MODE == 0) {
            x014_side_new(0, ef_keep_unit, 0x20C8, E58_MODE == 0, E58_MODE == 0);
            E58_S++;
        }
    } else if (E58_S == 3) {
        m = (*ps0);
        if (m && F8(m, 0x105)) {
            F8((*ps0), 0x103) = 0;
            x014_model_turn((*ps0), 0, -0x8000, 0);
            x014_model_pos((*ps0), E58_DIR[0], E58_DIR[1] + 0x50000, E58_DIR[2]);
            x014_model_scale((*ps0), 0, 0, 0);
            fx_model_attrs((*ps0));
            s1st_sound(0x230);
            ef_scene_step();
            ef_model_away_reset();
            ef_far_away();
            E58_S++;
        }
    } else if (E58_S == 4) {
        r = 0x8000 + sgl_sin((s16)(E58_PH4 - 0x4000)) / 2;
        E58_PH4 += 0x222;
        if (E58_PH4 > 0x7FFF) {
            E58_S++;
            r = 0x10000;
        }
        x014_model_pos((*ps0), E58_DIR[0], E58_DIR[1] - (sgl_mulfx(0x50000, r) - 0x50000), E58_DIR[2]);
        x014_model_scale((*ps0), 0x10000, r, 0x10000);
        if (E58_C4++ == 20)
            E58_Z = 1;
    } else if (E58_S == 5) {
        r = E58_C5++;
        if (r == 25) {
            s1st_sound(0x259);
            e58_atr_set();
        } else if (r + 1 == 55) {
            F8((*ps0), 0x108) = 1;
            e58_model_prep();
            s1st_sound(0x261);
            E58_ITEMS_ON = 1;
            E58_S++;
        }
    } else if (E58_S == 6) {
        r = E58_C6++;
        if (r == 10) {
            E58_Z = 2;
        } else if (r + 1 == 70) {
            E58_Z = 3;
            E58_RINGS_ON = 1;
            ef_sound_once(0x21B, 1);
        } else if (r + 1 == 100) {
            E58_MODE = 2;
            E58_S++;
        }
    } else if (E58_S == 7) {
        if (E58_MODE == 0) {
            E58_MODE = 3;
            E58_THRESH = 0;
            E58_S++;
        }
    } else if (E58_S == 8) {
        ef_keep_preload();
        ef_stage_requeue();
        x014_anim_speed((*ps1 ? *ps1 : *ps0), 0);
        if (E58_THRESH > 0) {
            E58_F0 = 0;
            x014_effect_done();
            E58_S++;
        }
    } else if (E58_S == 9) {
        if (ef_scene_step() < 0) {
            ef_model_away_reset();
            ef_far_away();
            E58_THRESH = 0;
            E58_S--;
        }
    }
    if (!ef_fade_done)
        return;
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    e58_grid_step();
    if (E58_ITEMS_ON)
        e58_items_step();
    if (E58_RINGS_ON)
        e58_rings();
    s1st_15650();
    if (E58_THRESH <= 0) {
        x014_model_mid((*ps1 ? *ps1 : *ps0), mid);
        E58_THRESH -= F32((*ps1 ? *ps1 : *ps0), 0x1AC) / 16;
        s1st_15676();
        m = (*ps1);
        if (m && F8(m, 0x105) && !F8(sc, 47))
            fx_tree_frost((u8 *)F32((*ps1 ? *ps1 : *ps0), 16));
        s1st_15650();
        if (mid[1] - F32((*ps1 ? *ps1 : *ps0), 0x1AC) - 0x50000 > E58_THRESH)
            E58_THRESH = 0x10000;
    }
    F32(sc, 12) = E58_LC[0] + sgl_cos((s16)(E58_LA << 11)) * 100;
    F32(sc, 16) = -0x320000;
    F32(sc, 20) = E58_LC[2] + sgl_sin((s16)(E58_LA << 11)) * 100;
    F8(sc, 25) = 1;
    E58_LA++;
    sgl_mulfx(sgl_sin((s16)(E58_LB * 0x900)), 0x6666);
    r = sgl_mulfx(sgl_sin((s16)(E58_LB << 12)), 0x6666) + 0x13333;
    sgl_mulfx(sgl_sin((s16)(E58_LB * 5 << 8)), 0x6666);
    ef_light_set(0x9999, 0x9999, r);
    E58_LB++;
    x014_fit_clear();
    if (E58_Z == 0) {
        x014_fit_add(E58_DIR, 0x1E0000);
        ef_cam_clamp(-0xE38, 0x71C, 0x638E, 0x5B0);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (E58_Z == 1) {
        size = x014_cam_point((*ps0), pt, 2);
        x014_fit_add(pt, sgl_mulfx(size, 0xB333));
        ef_cam_clamp(-0x71C, 0xB6, 0x638E, 0x5B0);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (E58_Z == 2 || E58_Z == 3) {
        size = x014_cam_point((*ps0), pt, 2);
        if (E58_Z == 2) {
            x014_fit_add(pt, sgl_mulfx(size, 0x4CCC));
            if (!E58_CAMINIT) {
                E58_CAMINIT = 1;
                E58_CAMANG = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
            }
            if (E58_C2++ > 12)
                E58_CAMANG += 0x100;
        } else {
            x014_fit_add(pt, sgl_mulfx(size, 0xE666));
            m = (*ps1);
            if (m && F8(m, 0x105) && !F8(sc, 47)) {
                size = x014_cam_point((*ps1 ? *ps1 : *ps0), pt, 2);
                x014_fit_add(pt, sgl_mulfx(size, 0xB333));
            }
            if (E58_C3++ > 50)
                E58_CAMANG += 0x100;
            else
                E58_CAMANG += 96;
        }
        x014_fit_angles(0, E58_CAMANG);
        x014_cam_fit(0);
        ef_cam_ease(0x2666, 0, 0x640000);
    }
    F8(sc, 28) = 1;
}

/* the end (stub 2): the far side animation back to speed (if it is shown), the model put at its place and scaled
 * (1.0, 0.9, 1.0), the frame task removed, the kept model put back and waited for, the fade; returns 0 */
ORIG(0x0604CFCC) s32 e58_end(void)
{
    u8 **ps0 = (u8 **)X014_VAR(95);
    u8 **ps1 = (u8 **)X014_VAR(96);
    u8 *sc = EF_SCENE;
    u8 *m;
    m = (*ps1);
    if (m && F8(m, 0x105) && !F8(sc, 47)) {
        ef_far_back();
        x014_anim_speed((*ps1 ? *ps1 : *ps0), 0x10000);
    }
    x014_model_pos((*ps0), E58_DIR[0], E58_DIR[1], E58_DIR[2]);
    x014_model_scale((*ps0), 0x10000, 0xE666, 0x10000);
    s1st_task_remove((u32)e58_main_task);
    ef_keep_restore();
    PC_WAIT_DECL(pcw)
    while (PC_WAIT_WHILE(pcw, "e58_end", !(m = (*ps0)) || !F8(m, 0x105)))
        s1st_frame_wait(1);
    ef_end_fade();
    return 0;
}
