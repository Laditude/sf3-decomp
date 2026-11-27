/* The specials' effect type 32 (EFFECT.BIN block 63, 4 specials: ef_variant 1 Phase Inversion, 2 Gold Rush, 3 Gorgon
 * Buster, 9 Absolute Zero; no spell uses it; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c):
 * nothing drawn of its own; the target's model changes, hit by hit, from its feet up, and shatters when the last hit
 * leaves it at 0 HP. The start waits for the near side's hit (ef_hit_wait); Absolute Zero (9) plays as 1 over the
 * background in colour mode 2 (lib_fx.c's fx_bg_*: the blue plane; its camera fx_bg_cam's). At each hit event of the
 * near side (+0xEE; its +0xF1 = 1, the hit shown) a line (a height after the matrix; at the first, the far side's
 * centre plus half its height, +0x1AC: its feet) rises by its height / (hits - 1), and from the hit before the last
 * lies at -999.0 (all); the far side's polygons whose first point lies below it (fx_tree_frost, its objects through
 * e63_obj_coat) take the variant's look:
 *   1: the block's 32 x 8 texture (0x0604C788);
 *   2, 3: untextured, gold (colour 0x8210: red, green 16) or grey stone (0xC210), the far side's parts' light table 4
 *     (+0x118, x014_model_light) from the first hit to the end.
 * At the last hit with the far side's HP (+0x19E) at 0 or less: its knock-back (+0x1A4) and fall (+0x1A5 set) off,
 * X014's 0x0609D36A (EF_VAR126) 0x261, and the model shatters for 32 frames: hidden (+0x106) and stopped, every second
 * polygon of its placed items (alternating through the model) becomes a fragment (its 4 points, a 1-polygon object over
 * the model's polygon, made double-sided; 266 at most) that spins about its centre (heading 0x800, pitch 0x1000 more a
 * frame) and flies along the polygon's normal, 1.0 to 7.0 more a frame at random. The far side's model data are kept
 * at the start (ef_far_away); the end (stub 2) waits for the fragments, gives a surviving target (HP above 0) its data
 * back (ef_far_back: the changed look undone), shown, at animation speed 1.0, the light table back (-1), the
 * background's end, ef_end_fade2. */
#include "effect.h"

#define E63_OVER_TEXT   0x0604B0BC                  /* "Over CEMODEL" (in the code area) */
#define E63_TICK        (*(s32 *)0x0604C784)        /* the fragments' frames (their spin) */
#define E63_TEX_DATA    0x0604C788                  /* the 32 x 8 texture (the block's data) */
#define E63_BG          (*(u8 *)0x0604C988)         /* Absolute Zero: the background shown */
#define E63_STARTED     (*(u8 *)0x0604C989)
#define E63_SHATTER     (*(u8 *)0x0604C98A)         /* the fragments flying */
#define E63_SHATTER_T   (*(s32 *)0x0604C98C)        /* their frames */
#define E63_LINE        (*(s32 *)0x0604CE98)        /* the line: polygons whose first point lies below it changed */
#define E63_FRAG_PTS    ((s32 (*)[4][3])0x0604D100) /* per fragment its 4 points */
#define E63_FRAG_OBJ    ((EfObj *)0x060502E0)       /* per fragment its object (1 polygon: the model's own) */
#define E63_HITS_N      (*(s32 *)0x060517A8)        /* the near side's hits (at least 1) */
#define E63_TEX         (*(u16 *)0x060517B0)        /* the texture's handle */
#define E63_FLIP        (*(u8 *)0x060517BA)         /* every second polygon a fragment */
#define E63_HITS        (*(s32 *)0x060517BC)        /* the hits seen */
#define E63_NFRAG       (*(s16 *)0x060517C0)        /* the fragments */
#define E63_FRAG_MOVE   ((s32 (*)[6])0x060517D0)    /* per fragment its centre and its offset */
#define E63_FRAG_MAX    0x109

#define E63_FAR_SHOWN(m)    ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */

/* (x014_model_items_placed's callback) an item's object split: every second polygon (E63_FLIP) made double-sided and
 * a fragment: its 4 points copied, the polygon's point indices 0-3, an object of that polygon over the copies, their
 * centre, offset 0; past 0x109 fragments "Over CEMODEL" (debug mode) and the last slot reused (volatile: the stores in
 * the original's order, as funcdiff compares them where a junk count puts them on hardware) */
ORIG(0x0604B0CC) void e63_split(u8 *it)
{
    EfObj *o = (EfObj *)F32(it, 4);
    volatile EfObj *f;
    EfPoly *q;
    volatile s32 (*p)[3], *c;
    s32 *s, n, k;
    u32 i, pts;
    if (!o)
        return;
    pts = o->pts;
    q = (EfPoly *)o->polys;
    for (i = 0; i < (u32)o->npolys; i++, q++) {
        if (E63_FLIP) {
            ((EfAttr *)o->attrs)[i].flag = 1;
            n = E63_NFRAG;
            p = E63_FRAG_PTS[n];
            for (k = 0; k <= 3; k++) {
                s = (s32 *)(pts + (u16)q->v[k] * 12);
                p[k][0] = s[0];
                p[k][1] = s[1];
                p[k][2] = s[2];
            }
            q->v[0] = 0;
            q->v[1] = 1;
            q->v[2] = 2;
            q->v[3] = 3;
            f = &E63_FRAG_OBJ[n];
            f->pts = (u32)p;
            f->npts = 4;
            f->polys = o->polys + i * 20;
            f->npolys = 1;
            f->attrs = o->attrs + i * 12;
            c = E63_FRAG_MOVE[n];
            c[0] = (p[0][0] + p[1][0] + p[2][0] + p[3][0]) / 4;
            c[1] = (p[0][1] + p[1][1] + p[2][1] + p[3][1]) / 4;
            c[2] = (p[0][2] + p[1][2] + p[2][2] + p[3][2]) / 4;
            c[3] = 0;
            c[4] = 0;
            c[5] = 0;
            E63_NFRAG = n + 1;
            if ((s16)(n + 1) > E63_FRAG_MAX) {
                s1st_debug_print(E63_OVER_TEXT, 10, 8);
                E63_NFRAG = E63_FRAG_MAX;
            }
        }
        E63_FLIP ^= 1;
    }
}

/* the shatter's start (the far side's model shown): the model hidden (+0x106) and its animation stopped, its placed
 * items split into fragments (e63_split) */
ORIG(0x0604B2B4) void e63_shatter_begin(void)
{
    u8 *m = EF_SIDE1;
    if (!E63_FAR_SHOWN(m))
        return;
    F8(EF_FAR, 0x106) = 0;
    x014_anim_speed(EF_FAR, 0);
    E63_NFRAG = 0;
    E63_FLIP = 0;
    s1st_15620();
    x014_model_items_placed(EF_FAR, (u32)e63_split);
    s1st_15650();
}

/* (x014_model_items_placed's callback) an item's fragments drawn: the item's matrix (kind 48: its position unless 0,
 * its turn, its scale); each fragment (every second polygon, as e63_split made them) moved by its offset and turned
 * about its centre (heading 0x800, pitch 0x1000 a frame), drawn, its offset then 1.0 to 7.0 (sgl_rand16) of the
 * polygon's normal further */
ORIG(0x0604B368) void e63_frag_draw(u8 *it)
{
    s32 m[12], *c, r, d;
    EfObj *o;
    EfPoly *q;
    u32 i;
    s1st_15620();
    if (F8(it, 0) == 48) {
        s1st_142CC(F32(it, 12), F32(it, 16), F32(it, 20));
        x014_quat_matrix(it + 24, m);
        sgl_matrix_mul(m);
        sgl_matrix_scale(F32(it, 40), F32(it, 44), F32(it, 48));
    }
    o = (EfObj *)F32(it, 4);
    if (o) {
        q = (EfPoly *)o->polys;
        for (i = 0; i < (u32)o->npolys; i++, q++) {
            if (E63_FLIP) {
                s1st_15620();
                c = E63_FRAG_MOVE[E63_NFRAG];
                sgl_translate(c[3], c[4], c[5]);
                c = E63_FRAG_MOVE[E63_NFRAG];
                sgl_translate(c[0], c[1], c[2]);
                sgl_rot_y((s16)(E63_TICK << 11));
                sgl_rot_x((s16)(E63_TICK << 12));
                c = E63_FRAG_MOVE[E63_NFRAG];
                sgl_translate(-c[0], -c[1], -c[2]);
                sgl_cmd_queue_obj((u32)&E63_FRAG_OBJ[E63_NFRAG]);
                s1st_15650();
                r = sgl_rand16();
                d = sgl_mulfx(q->norm[0], r * 6 + 0x10000);
                E63_FRAG_MOVE[E63_NFRAG][3] += d;
                r = sgl_rand16();
                d = sgl_mulfx(q->norm[1], r * 6 + 0x10000);
                E63_FRAG_MOVE[E63_NFRAG][4] += d;
                r = sgl_rand16();
                d = sgl_mulfx(q->norm[2], r * 6 + 0x10000);
                E63_FRAG_MOVE[E63_NFRAG][5] += d;
                E63_NFRAG++;
            }
            E63_FLIP ^= 1;
        }
    }
    s1st_15650();
}

/* the fragments' frame (the far side's model shown): its placed items' fragments drawn (e63_frag_draw), their spin a
 * step on */
ORIG(0x0604B540) void e63_frags(void)
{
    u8 *m = EF_SIDE1;
    if (!E63_FAR_SHOWN(m))
        return;
    E63_NFRAG = 0;
    E63_FLIP = 0;
    s1st_15620();
    x014_model_items_placed(EF_FAR, (u32)e63_frag_draw);
    s1st_15650();
    E63_TICK++;
}

/* (fx_tree_frost's objects here) an object's polygons whose first point, after the matrix, lies below the line: 1
 * textured (order 0xC6, the block's texture, attribute 0x14AC, colour 0, dir 2); else untextured (order bit 2 off,
 * attribute 0x14E4, dir 4) in colour 0x8210 (2), 0xC210 (3) or 0xC214 (any other: none plays it) */
ORIG(0x0604B5C8) void e63_obj_coat(EfObj *o)
{
    s32 out[3];
    u32 i, pts = o->pts;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
    for (i = 0; i < (u32)o->npolys; i++, q++, t++) {
        s1st_13224(pts + (s16)q->v[0] * 12, out);
        if (out[1] <= E63_LINE)
            continue;
        if (ef_variant == 1) {
            t->sort = 0xC6;
            t->tex = E63_TEX;
            t->atr = 0x14AC;
            t->col = 0;
            t->dir = 2;
            continue;
        }
        t->sort &= ~4;
        t->atr = 0x14E4;
        t->dir = 4;
        t->col = 0xC214;
        if (ef_variant == 2)
            t->col = 0x8210;
        if (ef_variant == 3)
            t->col = 0xC210;
    }
}

/* the effect's start (stub 0; -1 if started already): ef_hit_wait with X014's effect code; Absolute Zero (9) with the
 * background, played as 1; the texture (32 x 8 from the block's data); the near side's hits counted (at least 1); the
 * far side's model data kept (ef_far_away); the background's start (mode 2); 0 */
ORIG(0x0604B764) s32 e63_start(void)
{
    s32 h, n;
    if (E63_STARTED)
        return -1;
    E63_STARTED = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 9) {
        E63_BG = 1;
        ef_variant = 1;
    }
    h = ef_handle_new();
    E63_TEX = h;
    s1st_tex_set((u16)h, 32, 8, 1, E63_TEX_DATA, 16);
    E63_HITS = 0;
    n = x014_hit_count(EF_SIDE0, EF_ANIM0);
    E63_HITS_N = n;
    if (n <= 0)
        E63_HITS_N = 1;
    ef_far_away();
    if (E63_BG)
        fx_bg_begin(2);
    return 0;
}

/* the frame task (ef_begin adds it): the background's frame and camera; at each hit event of the near side the line
 * (the first: at the far side's feet; 2, 3: its light table 4) a step up, the far side's model changed below it
 * (fx_tree_frost), the shatter armed at the last hit with its HP at 0 or less, the hit shown (+0xF1); the shatter's 32
 * frames */
ORIG(0x0604B834) void e63_main_task(void)
{
    s32 mid[3], n;
    u8 *m, *m0;
    if (E63_BG) {
        fx_bg_frame();
        fx_bg_cam();
    }
    m0 = EF_SIDE0;
    if (F8(m0, 0xEE)) {
        if (!E63_HITS) {
            m = EF_SIDE1;
            x014_model_mid(m ? m : m0, mid);
            E63_LINE = mid[1] + F32(EF_FAR, 0x1AC);
            if ((u32)(ef_variant - 2) <= 1) {
                F16(EF_FAR, 0x118) = 4;
                x014_model_light(EF_FAR, 4);
            }
        }
        n = E63_HITS_N - 1;
        if (n <= 0)
            n = 1;
        n = s1st_div(F32(EF_FAR, 0x1AC) * 2, n);
        E63_LINE -= n;
        if (E63_HITS >= E63_HITS_N - 2)
            E63_LINE = (s32)0xFC190000;
        s1st_15676();
        m = EF_SIDE1;
        if (E63_FAR_SHOWN(m))
            fx_tree_frost((u8 *)F32(EF_FAR, 16));
        s1st_15650();
        if (E63_HITS == E63_HITS_N - 1 && F16(EF_FAR, 0x19E) <= 0) {
            F8(EF_FAR, 0x1A4) = 0;
            F8(EF_FAR, 0x1A5) = 1;
            EF_VAR126 = 0x261;
            E63_SHATTER = 1;
        }
        F8(EF_SIDE0, 0xF1) = 1;
        E63_HITS++;
    }
    if (E63_SHATTER) {
        if (!E63_SHATTER_T)
            e63_shatter_begin();
        e63_frags();
        if (E63_SHATTER_T++ > 30)
            E63_SHATTER = 0;
    }
}

/* the end (stub 2): the shatter waited for; a surviving target (shown, HP above 0) shown, at animation speed 1.0, its
 * model data back (ef_far_back); 2, 3: its light table back (-1); the background's end; ef_end_fade2; 0 */
ORIG(0x0604BAB0) s32 e63_end(void)
{
    u8 *m;
    PC_WAIT_DECL(pcw)
    while (PC_WAIT_WHILE(pcw, "e63_end", E63_SHATTER))
        s1st_frame_wait(1);
    m = EF_SIDE1;
    if (E63_FAR_SHOWN(m) && F16(EF_FAR, 0x19E) > 0) {
        F8(EF_FAR, 0x106) = 1;
        x014_anim_speed(EF_FAR, 0x10000);
        ef_far_back();
    }
    if ((u32)(ef_variant - 2) <= 1) {
        F16(EF_FAR, 0x118) = -1;
        x014_model_light(EF_FAR, -1);
    }
    if (E63_BG)
        fx_bg_end();
    ef_end_fade2();
    return 0;
}
