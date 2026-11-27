/* The specials' effect type 28 (EFFECT.BIN block 17, 3 specials: ef_variant 1 Destruction, 2 Instant Kill, 3 Blood
 * Sucker; no spell uses it; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): nothing drawn of its
 * own; the target breaks into its parts when the last hit leaves it at 0 HP. The start waits for the near side's hit
 * (ef_hit_wait), keeps the far side's model data (ef_far_away) and, for Instant Kill, turns the scene's light to black
 * (ef_light_set, ef_light_rgb 0, 0, 0). Each frame:
 * - at each frame of the near side's hit (+0xF7) the hits are counted and its +0xF1 = 1 (the hit shown); Blood Sucker
 *   (3) instead, at every second one: +0xF1 = 2, the far side's parts' light table 4 (+0x118, x014_model_light) and,
 *   when it is shown, its model's polygons (fx_tree_frost, each object through e17_obj_blood) turned random dark reds
 *   (red 16-19, green and blue 4-7 of 31), one-sided cleared;
 * - when the far side's HP (+0x19E) is 0 or less at the hit that ends the near side's animation (the count equal to
 *   its hits, x014_hit_count): the far side's model is measured (each part's matrix in the model and the centre of its
 *   objects' box, 128 parts at most), hidden (+0x106 = 0) and kept from falling (+0x1A5), and from then on each part is
 *   drawn on its own (the model's own placement, the part's matrix, then its offset, turn and scale about its centre):
 *   every part flies out from the model's origin through its centre at 4.0 a frame, spins at random (up to 0.1 turn a
 *   frame on each axis), falls 0.3 a frame faster, slows to 0.95 a frame in x and z, shrinks to 0.99 a frame, and on
 *   the floor bounces back at half its speed (stopped below 0.5; its spin halved) until it lies there, still;
 * - Instant Kill (2): the camera fitted round both sides (ef_fit_both) at pitch 0 (moved 0x888 a frame at most) and
 *   heading 0x6AAA (150 degrees; 0x7D2), eased 0.1 a frame (the scene's +28 set).
 * The end (stub 2) waits until no part moves, gives a surviving, shown target (HP above 0) its model back (+0x106 = 1,
 * animation speed 1.0, ef_far_back: Blood Sucker's colours undone, its own light table: -1), then ef_end_fade2. A
 * broken target's model stays hidden and its data are not put back. */
#include "effect.h"
#include "widescreen.h"    /* OPT_WIDESCREEN_3D: the light of light table 2 (as X014's x014_model_render) */

typedef struct {
    s32 n;                          /* 0x0604C05C: the parts measured (records used); while drawing, the part's record */
    s32 draw;                       /* 0x0604C060: e17_model_draw's pass: 0 measure, else draw */
    u8 started;                     /* 0x0604C064: the start ran (once only) */
    s32 moving;                     /* 0x0604C068: a part still moved this frame (the end waits for it) */
    u8 flying;                      /* 0x0604C06C: the target broke: its parts drawn and flown */
    s32 hits;                       /* 0x0604C070: the near side's hit frames seen (+0xF7) */
} E17Vars;
#define E17V            ((E17Vars *)0x0604C05C)

typedef struct {
    s32 scale[4];                   /* 0x0604C564: the target's scale, x and z eased towards scale0 while it flies */
    s32 scale0[4];                  /* 0x0604C574: its scale when it broke */
    s32 light_s[4];                 /* 0x0604C584: the light through the matrix over the model's scale (the lists' light) */
    s32 light[3];                   /* 0x0604C594: the light (1/2, 1/2, 1/2; lists with light table 2) */
    u8 *model;                      /* 0x0604C5A0: the model being drawn */
} E17Draw;
#define E17D            ((E17Draw *)0x0604C564)

typedef struct {
    s32 mtx[12];                    /* +0: the part's matrix in the model (measured) */
    s32 pos[3];                     /* +48: its offset (flown) */
    s32 mid[3];                     /* +60: the centre of its objects' box (the part's own space) */
    s32 wmid[3];                    /* +72: that centre in the model */
    s32 v[3];                       /* +84: its speed */
    s32 spin[3];                    /* +96: its turn a frame (x, y, z) */
    s16 ang[3];                     /* +108: its angles (x, y, z) */
    s16 pad;
    s32 scale;                      /* +116 */
} E17Part;
#define E17_PART        ((E17Part *)0x0604C5F0)     /* 128 */

typedef struct { s32 min_y, max_z, min_z, max_y, min_x, max_x; } E17Box;
#define E17_BOX         ((E17Box *)0x060501F0)      /* a part's objects' points: the least and greatest on each axis */

/* (fx_tree_frost's call for each of the target's objects) Blood Sucker's colours: each polygon's first point through
 * the matrix (into a local nothing reads; the original also keeps the point's index there), its attribute's sort bit 2
 * cleared, atr 0x14E4, dir 4, colour red 16-19, green and blue 4-7 at random */
ORIG(0x0604B0AC) void e17_obj_blood(EfObj *o)
{
    s32 pt[3];
    s32 r, g, b;
    u32 i, pts = o->pts;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
    for (i = 0; i < (u32)o->npolys; i++, q++, t++) {
        s1st_13224(pts + (s16)q->v[0] * 12, pt);
        t->sort &= ~4;
        t->atr = 0x14E4;
        t->dir = 4;
        r = s1st_random(4) + 16;
        g = s1st_random(4) + 4;
        b = s1st_random(4) + 4;
        t->col = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
}

/* an object's points into the box */
ORIG(0x0604B224) void e17_obj_box(EfObj *o)
{
    E17Box *x = E17_BOX;
    s32 (*p)[3] = (s32 (*)[3])o->pts;
    u32 i;
    for (i = 0; i < (u32)o->npts; i++, p++) {
        if (x->max_x < (*p)[0])
            x->max_x = (*p)[0];
        if (x->max_y < (*p)[1])
            x->max_y = (*p)[1];
        if (x->max_z < (*p)[2])
            x->max_z = (*p)[2];
        if (x->min_x > (*p)[0])
            x->min_x = (*p)[0];
        if (x->min_y > (*p)[1])
            x->min_y = (*p)[1];
        if (x->min_z > (*p)[2])
            x->min_z = (*p)[2];
    }
}

/* a part, its children and its later siblings (X014's x014_part_draw changed; nothing of it or its children when a
 * scale is 0), each part taking the next record. Measuring: its placement (+0x10 position, +0x60 turn, +0x38 scale),
 * the matrix kept, the centre of its objects' box (from -10000.0 / 10000.0) and that centre through the matrix.
 * Drawing: the record's offset, matrix, then its turn (z, y, x) and scale about its centre (the part's own placement
 * not applied), its items as X014 draws them (polygon lists 0 and 0x80 counted in the model's +0x70 / +0x72, light by
 * +1, 2 the light itself; placed items 48 and 0x81 their place kept in +0xCC, not drawn with +0x108; other items only
 * moved), no point kept but 48's and no check of the model's +0x106 */
ORIG(0x0604B2A8) void e17_part_draw(u8 *n)
{
    s32 mtx[12];
    u8 *m, *it;
    E17Part *r;
    E17Box *x;
    u32 c;
    if (!F32(n, 56) || !F32(n, 60) || !F32(n, 64))
        goto siblings;
    m = E17D->model;
    if (E17V->draw) {
        s1st_15620();
        s1st_15620();
        r = &E17_PART[E17V->n];
        sgl_translate(r->pos[0], r->pos[1], r->pos[2]);
        sgl_matrix_mul(r->mtx);
        sgl_translate(r->mid[0], r->mid[1], r->mid[2]);
        sgl_rot_z(r->ang[2]);
        sgl_rot_y(r->ang[1]);
        sgl_rot_x(r->ang[0]);
        sgl_matrix_scale(r->scale, r->scale, r->scale);
        sgl_translate(-r->mid[0], -r->mid[1], -r->mid[2]);
        for (it = (u8 *)F32(n, 12); it; it = (u8 *)F32(it, 8)) {
            c = it[0];
            if (c == 0 || c == 0x80) {
                if (!F32(it, 4))
                    continue;
                F16(m, 112) += F32(F32(it, 4), 12);
                F16(m, 114) += F32(F32(it, 4), 4);
                s1st_13424(x014_ramp_of((s8)it[1]));
                s1st_13374(F32(it, 4), (u32)((s8)it[1] == 2 ? E17D->light : E17D->light_s));
                continue;
            }
            s1st_15620();
            s1st_142CC(F32(it, 12), F32(it, 16), F32(it, 20));
            if (c == 48 || c == 0x81) {
                sgl_matrix_get_pos((s32 *)(m + 0xCC));
                x014_quat_matrix(it + 24, mtx);
                sgl_matrix_mul(mtx);
                sgl_matrix_scale(F32(it, 40), F32(it, 44), F32(it, 48));
                if (!F32(it, 4) || F8(m, 0x108))
                    goto pop;
            } else if (!F32(it, 4))
                goto pop;
            F16(m, 112) += F32(F32(it, 4), 12);
            F16(m, 114) += F32(F32(it, 4), 4);
            s1st_13424(x014_ramp_of((s8)it[1]));
            s1st_13374(F32(it, 4), (u32)E17D->light_s);
        pop:
            s1st_15650();
        }
        s1st_15650();
    } else {
        s1st_15620();
        s1st_142CC(F32(n, 16), F32(n, 20), F32(n, 24));
        x014_quat_matrix(n + 96, mtx);
        sgl_matrix_mul(mtx);
        sgl_matrix_scale(F32(n, 56), F32(n, 60), F32(n, 64));
        sgl_matrix_get(E17_PART[E17V->n].mtx);
        x = E17_BOX;
        x->max_z = x->max_y = x->max_x = -0x27100000;
        x->min_z = x->min_y = x->min_x = 0x27100000;
        for (it = (u8 *)F32(n, 12); it; it = (u8 *)F32(it, 8))
            if (F32(it, 4))
                e17_obj_box((EfObj *)F32(it, 4));
        r = &E17_PART[E17V->n];
        r->mid[0] = (x->max_x + x->min_x) / 2;
        r->mid[1] = (x->max_y + x->min_y) / 2;
        r->mid[2] = (x->max_z + x->min_z) / 2;
        s1st_13224((u32)r->mid, r->wmid);
    }
    E17V->n++;
    if (F32(n, 4))
        e17_part_draw((u8 *)F32(n, 4));
    s1st_15650();
siblings:
    if (F32(n, 8))
        e17_part_draw((u8 *)F32(n, 8));
}

/* a model measured (draw 0: the records reset, under the unit matrix) or drawn in parts (else: its position, turn z,
 * y, x where not 0, scale): the lights (as X014's x014_model_render), the parts from the first record */
ORIG(0x0604B65C) void e17_model_draw(u8 *m, s32 draw)
{
    s32 v[3], lv[3], i;
    E17Draw *d = E17D;
    E17Part *r;
    E17V->n = 0;
    E17V->draw = draw;
    v[0] = v[1] = v[2] = 0x8000;
    sgl_matrix_apply(v, lv);
    d->light_s[0] = sgl_div16(F32(m, 44), lv[0]);
    d->light_s[1] = sgl_div16(F32(m, 48), lv[1]);
    d->light_s[2] = sgl_div16(F32(m, 52), lv[2]);
    d->light[0] = v[0];
    /* OPT_WIDESCREEN_3D (widescreen.h): the parts lit by the light itself (light table 2) take it as given; its x made 3/4, as
     * the lights made through the camera are, so 1ST's 16/9 in sgl_gour_draw leaves it at the 4/3 the 3/4 matrix needs */
    if (WIDE_3D_ON)
        d->light[0] = (s32)(((long long)v[0] * WIDE_X) >> 16);
    d->light[1] = v[1];
    d->light[2] = v[2];
    if (draw) {
        s1st_15620();
        sgl_translate(F32(m, 32), F32(m, 36), F32(m, 40));
        if (F16(m, 60))
            sgl_rot_z(F16(m, 60));
        if (F16(m, 58))
            sgl_rot_y(F16(m, 58));
        if (F16(m, 56))
            sgl_rot_x(F16(m, 56));
        sgl_matrix_scale(F32(m, 44), F32(m, 48), F32(m, 52));
    } else {
        for (i = 0, r = E17_PART; i <= 127; i++, r++) {
            r->pos[2] = r->pos[1] = r->pos[0] = 0;
            r->ang[2] = r->ang[1] = r->ang[0] = 0;
            r->scale = 0x10000;
        }
        s1st_15676();
    }
    d->model = m;
    e17_part_draw((u8 *)F32(m, 16));
    s1st_15650();
}

/* the effect's start (stub 0; once, else -1): ef_hit_wait with X014's effect code; Instant Kill: the scene's light
 * black; the far side's model data kept (ef_far_away); 0 */
ORIG(0x0604B7A8) s32 e17_start(void)
{
    if (E17V->started)
        return -1;
    E17V->started = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 2) {
        ef_light_set(0, 0, 0);
        ef_light_rgb(0, 0, 0);
    }
    ef_far_away();
    return 0;
}

/* the parts' flight: each one's speed 4.0 along its centre in the model (from the model's origin), its spin up to
 * 0.1 turn either way on each axis at random */
ORIG(0x0604B80C) void e17_fly_init(void)
{
    s32 i, x, y, z, a, b, s;
    E17Part *r;
    for (i = 0; i < E17V->n; i++) {
        r = &E17_PART[i];
        x = r->wmid[0];
        y = r->wmid[1];
        z = r->wmid[2];
        a = sgl_mulfx(x, x);
        b = sgl_mulfx(y, y);
        a += b;
        s = sgl_div16(sgl_sqrt8(a + sgl_mulfx(z, z)), 0x40000);
        r->v[0] = sgl_mulfx(x, s);
        r->v[1] = sgl_mulfx(y, s);
        r->v[2] = sgl_mulfx(z, s);
        r->spin[0] = sgl_mulfx(0x1999, sgl_rand16() - 0x8000);
        r->spin[1] = sgl_mulfx(0x1999, sgl_rand16() - 0x8000);
        r->spin[2] = sgl_mulfx(0x1999, sgl_rand16() - 0x8000);
    }
}

/* the frame task (the header): the hits and Blood Sucker's colours, the break, the parts drawn and moved, the
 * target's scale, Instant Kill's camera */
ORIG(0x0604B918) void e17_main_task(void)
{
    E17Vars *e = E17V;
    E17Draw *d = E17D;
    E17Part *r;
    u8 *m;
    s32 i, a, v;
    if (F8(EF_SIDE0, 0xF7)) {
        if (ef_variant == 3) {
            if (!(++e->hits & 1)) {
                F8(EF_SIDE0, 0xF1) = 2;
                F16(EF_FAR, 0x118) = 4;
                x014_model_light(EF_FAR, 4);
                s1st_15676();
                m = EF_SIDE1;
                if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
                    fx_tree_frost((u8 *)F32(m, 16));
                s1st_15650();
            }
        } else {
            e->hits++;
            F8(EF_SIDE0, 0xF1) = 1;
        }
        if (F16(EF_FAR, 0x19E) <= 0 && e->hits == x014_hit_count(EF_SIDE0, EF_ANIM0)) {
            m = EF_FAR;
            d->scale[0] = d->scale0[0] = F32(m, 44);
            d->scale[1] = d->scale0[1] = F32(m, 48);
            d->scale[2] = d->scale0[2] = F32(m, 52);
            e17_model_draw(m, 0);
            m = EF_FAR;
            F8(m, 0x106) = 0;
            F8(m, 0x1A5) = 1;
            for (i = 0, r = E17_PART; i <= 127; i++, r++) {
                r->pos[2] = r->pos[1] = r->pos[0] = 0;
                r->ang[2] = r->ang[1] = r->ang[0] = 0;
                r->scale = 0x10000;
            }
            e17_fly_init();
            e->flying = 1;
        }
    }
    if (e->flying) {
        s1st_15676();
        sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
        e17_model_draw(EF_FAR, 1);
        s1st_15650();
        e->moving = 0;
        for (i = 0; i < e->n; i++) {
            r = &E17_PART[i];
            r->pos[0] += r->v[0];
            r->pos[1] += r->v[1];
            r->pos[2] += r->v[2];
            r->v[0] = sgl_mulfx(r->v[0], 0xF333);
            r->v[2] = sgl_mulfx(r->v[2], 0xF333);
            r->ang[0] += r->spin[0];
            r->ang[1] += r->spin[1];
            r->ang[2] += r->spin[2];
            r->scale = sgl_mulfx(r->scale, 0xFD70);
            if (r->pos[1] + r->wmid[1] < 0) {
                r->v[1] += 0x4CCC;
                e->moving = 1;
            } else if (r->v[1] <= 0) {
                r->pos[1] = -r->wmid[1];
                r->spin[0] = r->spin[1] = r->spin[2] = 0;
            } else {
                e->moving = 1;
                v = r->v[1];
                if (v < 0)
                    v = -v;
                if (v <= 0x7FFF)
                    r->v[1] = 0;
                r->v[1] = -r->v[1] / 2;
                r->spin[0] /= 2;
                r->spin[1] /= 2;
                r->spin[2] /= 2;
            }
        }
        a = sgl_mulfx(d->scale0[0], 0x8000);
        d->scale[0] = a + sgl_mulfx(d->scale[0], 0x8000);
        a = sgl_mulfx(d->scale0[2], 0x8000);
        d->scale[2] = a + sgl_mulfx(d->scale[2], 0x8000);
        x014_model_scale(EF_FAR, d->scale[0], d->scale[1], d->scale[2]);
    }
    if (ef_variant == 2) {
        x014_fit_clear();
        ef_fit_both();
        ef_cam_clamp(0, 0x888, 0x6AAA, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
        F8(EF_SCENE, 28) = 1;
    }
}

/* the end (stub 2): until no part moves; a surviving, shown target its model back (above); ef_end_fade2; 0 */
ORIG(0x0604BDEC) s32 e17_end(void)
{
    u8 *m;
    PC_WAIT_DECL(pcw)
    while (PC_WAIT_WHILE(pcw, "e17_end", E17V->moving))
        s1st_frame_wait(1);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47) && F16(m, 0x19E) > 0) {
        F8(m, 0x106) = 1;
        x014_anim_speed(m, 0x10000);
        ef_far_back();
        F16(m, 0x118) = -1;
        x014_model_light(m, -1);
    }
    ef_end_fade2();
    return 0;
}
