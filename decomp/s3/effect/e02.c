/* The specials' effect type 22 (EFFECT.BIN block 2, 5 specials: ef_variant 1 Ragnarok, Ruled Heaven; 2 Corona Wheel;
 * 3 Reincarnation; 4 Heat Cyclone; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the near side's
 * weapon on fire. No magic circle and no zoom: the start waits for the near side's hit (ef_hit_wait), makes two
 * flickering fire textures (64 x 124, fx_dsp_flicker2; their 120-row parts and 4 strips of 31 rows are made but not
 * used) through a fire ramp (CRAM 0x180: black up to 64, then red, then green and blue up to white), sets the light
 * (variant 1: 0.9, 0.7, 0.9; else 1.3, 0.7, 0.7) and X014's hit sound (EF_VAR126 = 0x223), and moves the near side's
 * model data out (ef_near_away) so the weapon can be changed. The weapon is the near side's parts of kind 48 or 0x81
 * (X014's held-item list: x014_parts_parse). By the variant:
 * - 1, 2 (Ragnarok, Ruled Heaven; Corona Wheel): at each frame of the cast (+0xEE) the target is hit (+0xF1 = 1); from
 *   the cast's moment (+0xEA) the weapon grows 1.1 times a frame, until 20 frames after the last frame with +0xEA,
 *   and X014's camera distance (EF_VAR120 +4) is 2.0 meanwhile.
 * - 2, 3, 4: at the first walk of the weapon's tree its polygons take the fire textures (A on even, B on odd quads,
 *   each turned so its two lowest corners on the screen come first).
 * - 3, 4 (Reincarnation; Heat Cyclone): at each frame of the cast the target is hit (3: +0xF1 = 1; 4: every second
 *   frame, +0xF1 = 2); every frame of +0xEA walks the weapon's tree (the textures once); afterimages: every frame the
 *   weapon's placement goes into a ring of 5, each drawn there for 5 frames (the weapon's first object, through the
 *   block's copy of SGL's lit-polygon routine, white light).
 * The end (stub 2): 20 frames of the weapon shrinking 0.9 a frame (variants 1, 2), the model data moved back
 * (ef_near_back), ef_end_fade2.
 *
 * Block 2's layout differs: after the stubs comes SGL's Gouraud extension (0x06048D24-0x06049043, hand-written SH-2
 * with its own variables at 0x06049050-0x060491EB inside the code area: an init at 0x06048D24, a shading pass
 * 0x06048D68, the lit-polygon draw 0x06048E28, a table copy to VDP1 0x06048E6E, setters 0x06048EC6, 0x06048ECC,
 * 0x06048F44, a table builder 0x06048F68), then "EFC-ERR" and the library 0x4C8 further on than in the other blocks.
 * Only 0x06048E28 is called (e02_trail_draw); the init is never called, so its shading pass (when an object has
 * normals at +20) writes into address 0 up (the BIOS ROM: ignored). All nine routines are C below (22 Nov 2026). */
#include "effect.h"

#define sgl_matrix_transpose CALLF(FN1ST(0x0600E8F0), void, (void))   /* (1ST's C: the matrix's rotation transposed) */

/* ---- SGL's Gouraud extension in the block (0x06048D24-0x06049043): the hand-written SH-2's C, from the disassembly ----
 * Written once for this block: 1ST's own real-time Gouraud library (0x06013224-0x060137BB) is another version of it
 * (16-bit MAC, a 32-entry table through a mask; not the same code), so the two don't share a source. The variables lie
 * inside the code area at 0x06049050 (the struct below; initial values zero, as the original's bytes); the original's
 * `mova` makes their address. A normal's brightness is the dot product with the light (MAC.L, 64 bits; the C adds the
 * same 64-bit products: the S bit's 48-bit saturation is not modelled, SR's S is 0 in the game). The light comes from
 * the caller's matrix (e02_sgl_put_lit), the brightness 0-31 goes per normal to a byte table (the init's r7) and the
 * 16-bit colours of each polygon's four points, looked up through the ramp, to the table at the init's r4 (copied to
 * VDP1 later: e02_gour_flush; every call of it but the draw is dead code here). */
typedef struct {
    u32 dirty;                      /* 0x0604904C: the table at +124 changed (e02_gour_table; copied by e02_gour_flush) */
    u32 base;                       /* +4: the table's first record's number (the init's r6) */
    u8 *verts;                      /* +8: the colour table (8 bytes a point; the init's r4) */
    u32 end;                        /* +12: base + the count */
    u16 *ramp;                      /* +16: the brightness -> colour ramp in use (32 words) */
    s8 *shade;                      /* +20: the brightness per normal (the init's r7) */
    u32 hi;                         /* +24: the highest point's record seen since the last copy */
    u32 lo;                         /* +28: the lowest (-1: none) */
    s32 off[3];                     /* +32: the colour's lowest r, g, b of the ramps (e02_gour_floor) */
    s32 light[3];                   /* +44: the light through the matrix (16.16) */
    s32 pad;                        /* +56: unused */
    u16 ramp0[32];                  /* +60 (0x06049088): the ramp the init makes (0x0421 a step) */
    u16 table[128];                 /* +124 (0x060490C8): the 32 x 4 colours e02_gour_table makes (to VDP1 0x25C7FF00) */
} E02Gour;
#define E02G            ((E02Gour *)0x0604904C)      /* (the original's variables start at 0x06049050, its flag word just before) */

ORIG(0x06048D24) void e02_gour_init(u32 verts, u32 count, u32 base, u32 shade)
{
    E02Gour *g = E02G;
    u32 i;
    u16 v;
    if (MEM8(0x0600402C) != 1)
        __asm__ volatile("trapa #9");
    g->verts = (u8 *)verts;
    g->base = base;
    g->end = count + base;
    g->shade = (s8 *)shade;
    g->off[0] = g->off[1] = g->off[2] = 0;
    g->hi = 0;
    g->lo = (u32)-1;
    g->ramp = g->ramp0;
    for (i = 0, v = 0; i < 32; i++, v += 0x421)
        g->ramp0[i] = v;
}

/* each normal's brightness (dot product with the light, 16.16 x 16.16 >> 16, negated: past +-1.0 clamped, else the
 * 5 bits (value >> 12) + 16) to the byte table, then each lit polygon's four points' colours through the ramp */
ORIG(0x06048D68) void e02_gour_shade(u8 *obj)
{
    E02Gour *g = E02G;
    u32 n = F32(obj, 4);
    const s32 *nr = (const s32 *)F32(obj, 20);
    s8 *out = g->shade;
    s32 d;
    u32 acc, k;
    u8 *face, *pt;
    u16 *dst;
    u32 lo, hi, i;
    do {
        acc = (u32)((unsigned long long)((long long)g->light[0] * nr[0] + (long long)g->light[1] * nr[1] + (long long)g->light[2] * nr[2]) >> 16);
        d = -(s32)acc;
        nr += 3;
        if (d >= 0x10000)
            *out = 31;
        else if (d <= -0x10000)
            *out = 0;
        else
            *out = (s8)(((u32)d >> 12) + 16) & 31;
        out++;
    } while (--n);
    n = F32(obj, 12);
    face = (u8 *)F32(obj, 8);
    pt = (u8 *)F32(obj, 16);
    lo = g->lo;
    hi = g->hi;
    do {
        if (pt[1] & 0x80) {
            i = FU16(pt, 8) - g->base;
            if (i < lo)
                lo = i;
            if (i > hi)
                hi = i;
            dst = (u16 *)(g->verts + i * 8);
            for (k = 0; k < 4; k++)
                dst[k] = g->ramp[g->shade[F16(face, 12 + 2 * k)]];
        }
        face += 20;
        pt += 12;
    } while (--n);
    g->hi = hi;
    g->lo = lo;
}

/* an object drawn (SGL's queue) and, with normals (+20), lit: the light is the vector m through the matrix's
 * transpose, the brightness and colours made (e02_gour_shade) */
ORIG(0x06048E28) void e02_sgl_put_lit(u32 obj, s32 *m)
{
    sgl_cmd_queue_obj(obj);
    if (F32(obj, 20)) {
        s1st_15620();
        sgl_matrix_transpose();
        sgl_matrix_apply(m, E02G->light);
        e02_gour_shade((u8 *)obj);
        s1st_15650();
    }
}

/* the colour records changed since the last copy (lo..hi) to VDP1's table (SCU DMA), then the 32 x 4 table to
 * VDP1 0x25C7FF00 if it was made (e02_gour_table) */
ORIG(0x06048E6E) void e02_gour_flush(void)
{
    E02Gour *g = E02G;
    u32 lo = g->lo, bytes = (g->hi - lo + 1) << 3;
    if (lo != (u32)-1) {
        g->hi = 0;
        g->lo = (u32)-1;
        lo <<= 3;
        sgl_scu_copy((g->base << 3) + lo + 0x25C00000, (u32)g->verts + lo, bytes);
    }
    if (g->dirty & 1) {
        sgl_scu_copy(0x25C7FF00, (u32)g->table, 0x100);
        g->dirty = 0;
    }
}

ORIG(0x06048EC6) void e02_gour_set_ramp(u16 *ramp)
{
    E02G->ramp = ramp;
}

/* the ramp in use (the init's ramp0) made for a colour: 32 steps of (i - the colour's r, g, b complement), each kept
 * to the floors e02_gour_floor set, as a 15-bit colour */
ORIG(0x06048ECC) void e02_gour_ramp_make(u32 c)
{
    E02Gour *g = E02G;
    s32 r = 31 - (c & 31), gg = 31 - ((c >> 5) & 31), b = 31 - ((c >> 10) & 31);
    s32 o0 = g->off[0], o1 = g->off[1], o2 = g->off[2];
    s32 i, x, y, z;
    g->ramp = g->ramp0;
    for (i = 0; i < 32; i++) {
        x = i - r;
        if (x < o0)
            x = o0;
        y = i - gg;
        if (y < o1)
            y = o1;
        z = i - b;
        if (z < o2)
            z = o2;
        g->ramp0[i] = (u16)((u32)x | (u32)y << 5 | (u32)z << 10);
    }
}

/* the floors of the ramps: a colour's r, g, b */
ORIG(0x06048F44) void e02_gour_floor(u32 c)
{
    E02Gour *g = E02G;
    g->off[0] = c & 31;
    g->off[1] = (c >> 5) & 31;
    g->off[2] = (c >> 10) & 31;
}

/* the 32 x 32 tables of the Gouraud colour (SGL's table at GBR+100, three planes of 0x400 bytes, rows a = -16..15 of
 * 32 steps b): each channel b - (the colour's complement) + a within its floor and 31; then the row a = 0's 32
 * colours, four times each, in g->table (VDP1's gouraud table). (The original makes the three channels together; the
 * planes one after the other make the same bytes and fit its slot.) */
ORIG(0x06048F68) void e02_gour_table(u32 c)
{
    E02Gour *g = E02G;
    u8 *t = (u8 *)MEM32(0x060FFC64);
    u16 *tab = g->table;
    s32 ch, i, x;
    u16 p;
    for (ch = 0; ch < 3; ch++, c >>= 5) {
        s32 comp = 31 - (c & 31), fl = g->off[ch];
        for (i = 0; i < 0x400; i++) {
            x = (i & 31) + (i >> 5) - 16 - comp;
            if (x < fl)
                x = fl;
            if (x > 31)
                x = 31;
            t[ch * 0x400 + i] = x;
        }
    }
    for (i = 0; i < 32; i++) {
        p = (u16)(t[512 + i] | t[0x400 + 512 + i] << 5 | t[0x800 + 512 + i] << 10);
        *tab++ = p;
        *tab++ = p;
        *tab++ = p;
        *tab++ = p;
    }
    g->dirty = 1;
}

typedef struct {
    s32 skin_every;                 /* 0x0604C168: every n-th quad textured (1) */
    s32 skin_n;                     /* 0x0604C16C: the count of quads to it */
    s32 skin_on;                    /* 0x0604C170: the textures go on at the next tree walk (1; cleared after it) */
    s32 pal_pos;                    /* 0x0604C174: e02_pal(1)'s position (0; nothing changes it) */
} E02Skin;
#define E02S            ((E02Skin *)0x0604C168)

typedef struct {
    s16 trail_i;                    /* 0x0604C218: the afterimages' next record (0-4) */
    u32 trail_obj;                  /* 0x0604C21C: the weapon's first object seen (the afterimages draw it) */
    u8 started;                     /* 0x0604C220: the start ran (once only) */
    s8 grow_t;                      /* 0x0604C221: the frames left to grow (variants 1, 2) */
    s32 flip;                       /* 0x0604C224: the cast's frames, mod 2 (variant 4) */
} E02Vars;
#define E02V            ((E02Vars *)0x0604C218)

typedef struct {
    u16 a[8];                       /* 0x0604C718: texture A's handle, [1] its upper 120 rows, [2-5] 4 strips of 31 */
    u16 b[6];                       /* 0x0604C728: texture B's (the same) */
    s32 k;                          /* 0x0604C734: the weapon's scale a frame (16.16) */
} E02Tex;
#define E02T            ((E02Tex *)0x0604C718)

typedef struct { s32 m[12]; s16 n, pad; } E02Trail;     /* an afterimage: its matrix, the frames left to draw it */

#define E02_JOB_FLICK   0x0604C178                  /* the textures' flicker (17; fx_dsp_flicker2) */
#define E02_JOB_A       0x0604C1A0                  /* texture A's (34; +48 its VDP1 address) */
#define E02_JOB_B       0x0604C1DC                  /* texture B's */
#define E02_CYCLED      ((u16 *)0x0604C738)         /* the fire colours' indices (the textures' DSP jobs read it) */
#define E02_PAL         ((u16 *)0x0604C838)         /* the fire colours (CRAM 0x180) */
#define E02_TRAIL       ((E02Trail *)0x0604E980)    /* 5 */

#define E02_WEAPON(p)   (F8(p, 0) == 48 || F8(p, 0) == 0x81)    /* a part of the held item */

/* an object fire-textured (fx_obj_skin's kin, block 1): each quad's points through the matrix, its corners turned so
 * that the two lowest on the screen (the largest y; a pair of neighbours) come first; every skin_every-th quad (a count
 * kept across calls) gets flag 1, sort | 4, the effect's attributes, flipped vertically, and texture A's whole (even
 * quads) or B's (odd). (The original first tests the pair 0, 1 that needs no turn.) */
ORIG(0x0604B574) void e02_obj_skin(EfObj *o)
{
    s32 tp[4][3], k, hi, hi2, y1, y2, y, r;
    s16 sv[4];
    u32 n;
    u8 *pts = (u8 *)o->pts;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
    E02Skin *s = E02S;
    for (n = 0; n < (u32)o->npolys; n++, q++, t++) {
        for (k = 0; k <= 3; k++) {
            sv[k] = q->v[k];
            s1st_13224((u32)(pts + sv[k] * 12), tp[k]);
        }
        hi = hi2 = -1;
        y1 = y2 = (s32)0xD8F00000;
        for (k = 0; k <= 3; k++) {
            y = tp[k][1];
            if (y > y1) {
                y2 = y1;
                hi2 = hi;
                y1 = y;
                hi = k;
            } else if (y > y2) {
                y2 = y;
                hi2 = k;
            }
        }
        r = 0;
        if ((hi == 1 && hi2 == 2) || (hi == 2 && hi2 == 1))
            r = 1;
        else if ((hi == 2 && hi2 == 3) || (hi == 3 && hi2 == 2))
            r = 2;
        else if ((hi == 3 && hi2 == 0) || (hi == 0 && hi2 == 3))
            r = 3;
        if (r)
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + r) & 3];
        if (++s->skin_n >= s->skin_every) {
            s->skin_n = 0;
            t->flag = 1;
            t->sort |= 4;
            t->col = 0x4100;
            t->atr = 0x14A0;
            t->dir = 34;
            t->tex = n & 1 ? E02T->b[0] : E02T->a[0];
        }
    }
}

/* an object's points scaled by E02T->k */
ORIG(0x0604B76C) void e02_obj_scale(EfObj *o)
{
    u32 i;
    s32 *p = (s32 *)o->pts;
    for (i = 0; i < (u32)o->npts; i++, p += 3) {
        p[0] = sgl_mulfx(p[0], E02T->k);
        p[1] = sgl_mulfx(p[1], E02T->k);
        p[2] = sgl_mulfx(p[2], E02T->k);
    }
}

/* a model's part tree (fx_tree_skin's walk): each part's matrix (its position unless 0, its turn, its scale), each
 * of its weapon objects scaled (variants 1, 2) and, while skin_on, textured (variants 2-4); its children inside the
 * matrix and its next part after it */
ORIG(0x0604B7D0) void e02_tree(u8 *n)
{
    s32 m[12], v;
    u8 *p;
    EfObj *o;
    s1st_15620();
    s1st_142CC(F32(n, 16), F32(n, 20), F32(n, 24));
    x014_quat_matrix(n + 96, m);
    sgl_matrix_mul(m);
    sgl_matrix_scale(F32(n, 56), F32(n, 60), F32(n, 64));
    s1st_15620();
    for (p = (u8 *)F32(n, 12); p; p = (u8 *)F32(p, 8)) {
        o = (EfObj *)F32(p, 4);
        if (!o || !E02_WEAPON(p))
            continue;
        v = ef_variant;
        if ((u32)(v - 1) <= 1)
            e02_obj_scale(o);
        if ((u32)(v - 2) <= 2 && E02S->skin_on)    /* (2, 3 or 4) */
            e02_obj_skin(o);
    }
    s1st_15650();
    if (F32(n, 4))
        e02_tree((u8 *)F32(n, 4));
    s1st_15650();
    if (F32(n, 8))
        e02_tree((u8 *)F32(n, 8));
}

/* the near side's tree walked (e02_tree), the textures then off */
ORIG(0x0604B8BC) void e02_side0_tree(void)
{
    e02_tree((u8 *)F32(EF_SIDE0, 16));
    E02S->skin_on = 0;
}

/* the fire colours. cycle 0: 128 to CRAM 0x180, colour i blue i - 96, green 2i - 192, red i - 64 (each 0-31), all
 * three 0 black. cycle 1: the indices from the position on, (0x180 + k) in both bytes where colour k isn't black,
 * else 0 */
ORIG(0x0604B8E4) void e02_pal(s32 cycle)
{
    s32 i, k, r, g, b, c;
    if (!cycle) {
        for (i = 0; i <= 127; i++) {
            b = i > 96 ? i - 96 : 0;
            g = 2 * i - 192;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            r = i - 64;
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            c = b << 10 | g << 5 | r | 0x8000;
            if (c == 0x8000)
                c = 0;
            E02_PAL[i] = c;
        }
        s1st_cram_queue((u32)E02_PAL, 0x180, 0x80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        k = (i + E02S->pal_pos) & 127;
        E02_CYCLED[i] = E02_PAL[k] ? (k + 0x180) << 8 | (k + 0x180) : 0;
    }
}

/* the afterimages emptied */
ORIG(0x0604BB2C) void e02_trail_clear(void)
{
    s32 i;
    for (i = 0; i <= 4; i++)
        E02_TRAIL[i].n = 0;
}

/* (x014_model_items_placed's callback) a weapon item's placement (position, turn, scale) kept in the next
 * afterimage, drawn 5 frames; its object kept as the afterimages' first */
ORIG(0x0604BB4C) void e02_trail_rec(u8 *it)
{
    s32 m[12];
    E02Vars *e = E02V;
    s1st_15620();
    if (E02_WEAPON(it)) {
        s1st_142CC(F32(it, 12), F32(it, 16), F32(it, 20));
        x014_quat_matrix(it + 24, m);
        sgl_matrix_mul(m);
        sgl_matrix_scale(F32(it, 40), F32(it, 44), F32(it, 48));
        sgl_matrix_get(E02_TRAIL[e->trail_i].m);
        E02_TRAIL[e->trail_i].n = 5;
        if (++e->trail_i > 4)
            e->trail_i = 0;
        if (!e->trail_obj)
            e->trail_obj = F32(it, 4);
    }
    s1st_15650();
}

/* the afterimages drawn (each with frames left, one less; SGL's lit draw, white light) and the near side's weapon
 * placements kept (e02_trail_rec) */
ORIG(0x0604BC0C) void e02_trail_draw(void)
{
    s32 light[3], i;
    E02Trail *r;
    light[0] = light[1] = light[2] = 0x10000;
    for (i = 0, r = E02_TRAIL; i <= 4; i++, r++) {
        if (!r->n)
            continue;
        r->n--;
        s1st_15620();
        sgl_matrix_mul(r->m);
        e02_sgl_put_lit(E02V->trail_obj, light);
        s1st_15650();
    }
    s1st_15676();
    x014_model_items_placed(EF_SIDE0, (u32)e02_trail_rec);
    s1st_15650();
}

/* the effect's start (stub 0; once): ef_hit_wait with X014's effect code; textures A and B (64 x 124) and their DSP
 * jobs (the flicker, run once now and chained), each's upper 120 rows and 4 strips of 31 rows; the fire colours; the
 * light; X014's hit sound 0x223; the afterimages emptied; the near side's model data moved out. -1 if it ran already */
ORIG(0x0604BCB8) s32 e02_start(void)
{
    s32 i;
    E02Tex *x = E02T;
    if (E02V->started)
        return -1;
    E02V->started = 1;
    ef_hit_wait(EF_CODE);
    x->a[0] = ef_handle_new();
    s1st_tex_set(x->a[0], 64, 124, 2, 0, 16);
    x->b[0] = ef_handle_new();
    s1st_tex_set(x->b[0], 64, 124, 2, 0, 16);
    F32(E02_JOB_A, 48) = s1st_tex_addr(x->a[0]);
    F32(E02_JOB_B, 48) = s1st_tex_addr(x->b[0]);
    ef_dsp_new(17, E02_JOB_FLICK, (u32)fx_dsp_flicker2, 1);
    s1st_dsp_job_chain(17, E02_JOB_FLICK, (u32)fx_dsp_flicker2);
    s1st_dsp_job_chain(34, E02_JOB_A, 0);
    s1st_dsp_job_chain(34, E02_JOB_B, 0);
    x->a[1] = ef_handle_new();
    ef_tex_part(x->a[1], x->a[0], 0, 120, 2);
    x->b[1] = ef_handle_new();
    ef_tex_part(x->b[1], x->b[0], 0, 120, 2);
    for (i = 0; i <= 3; i++) {
        x->a[2 + i] = ef_handle_new();
        ef_tex_part(x->a[2 + i], x->a[0], i * 31, 31, 2);
    }
    for (i = 0; i <= 3; i++) {
        x->b[2 + i] = ef_handle_new();
        ef_tex_part(x->b[2 + i], x->b[0], i * 31, 31, 2);
    }
    e02_pal(0);
    e02_pal(1);
    if (ef_variant == 1)
        ef_light_set(0xE666, 0xB333, 0xE666);
    else
        ef_light_set(0x14CCC, 0xB333, 0xB333);
    EF_VAR126 = 0x223;
    e02_trail_clear();
    ef_near_away();
    return 0;
}

/* the frame task. Variants 1, 2: each frame of the cast (+0xEE) hits (+0xF1 = 1); +0xEA sets 20 frames of growth, each
 * 1.1 (e02_side0_tree) with X014's camera distance 2.0. Variants 3, 4: each frame of the cast hits (3: +0xF1 = 1; 4:
 * every second, = 2); while +0xEA the tree walked; the afterimages */
ORIG(0x0604BEAC) void e02_main_task(void)
{
    s32 v = ef_variant;
    u8 **side0 = (u8 **)X014_VAR(95);
    E02Vars *e = E02V;
    if ((u32)(v - 1) <= 1) {
        if (F8(*side0, 0xEE))
            F8(*side0, 0xF1) = 1;
        if (F8(*side0, 0xEA))
            e->grow_t = 20;
        if (e->grow_t) {
            e->grow_t--;
            E02T->k = 0x11999;
            e02_side0_tree();
            F32(EF_VAR120, 4) = 0x20000;
        }
        return;
    }
    if ((u32)(v - 3) > 1)
        return;
    if (F8(*side0, 0xEE)) {
        if (v == 4) {
            if (!(e->flip = (e->flip + 1) % 2))
                F8(*side0, 0xF1) = 2;
        } else
            F8(*side0, 0xF1) = 1;
    }
    if (F8(*side0, 0xEA))
        e02_side0_tree();
    e02_trail_draw();
}

/* the end (stub 2): 20 frames of the tree walked at 0.9 (the weapon shrinking: variants 1, 2), the near side's model
 * data moved back, ef_end_fade2; 0 */
ORIG(0x0604BFA0) s32 e02_end(void)
{
    s32 i;
    for (i = 0; i <= 19; i++) {
        E02T->k = 0xE666;
        e02_side0_tree();
        s1st_frame_wait(1);
    }
    ef_near_back();
    ef_end_fade2();
    return 0;
}
