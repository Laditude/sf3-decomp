/* The status spells (EFFECT.BIN block 1; effects 7, 8, 10, 11, 12 and 13 in the captures, levels 1-2; tools/decomp/
 * effects.py, the library in lib_effect.c and lib_fx.c): the magic circle and the usual start, the glow round the
 * near side (fx_glow_draw2; colours by the variant: a wave in two channels for variants 1-3, an ice ramp for 4) with
 * its colour cycle (backwards for variant 3), an object of 64 quads with the effect's two textures (its points past
 * the block's 32 KB, at 0x060514B0), the far side's model drawn with those textures over its polygons (fx_tree_skin,
 * fx_obj_skin), a flicker DSP job (fx_dsp_flicker2). The two textures (A and B, 64 x 124) each have a part of their
 * top 120 rows and four strips of 31 rows. Still original (part B): 0x0604B84C (the quads' frame: their points
 * moved, the object drawn), 0x0604C0D8, 0x0604C460 (the start: textures, DSP jobs, the quads) and 0x0604C898. */
#include "effect.h"

#define E01_JOB_GRID    0x0604CE14                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E01_JOB_TEX     0x0604CE3C                  /* its texture (34; +48 its VDP1 address) */
#define E01_CYCLE_POS   (*(s32 *)0x0604CE78)        /* the colour cycle's position */
#define E01_HOOK        ((u16 *)0x0604D448)         /* the glow's hook command (VDP1) */
#define E01_CYCLE_MAP   ((u16 *)0x0604DD08)         /* (i + position) & 127, in both bytes */
#define E01_GLOW_PAL    ((u16 *)0x0604DE08)         /* the glow's colours (CRAM 0x200) */
#define E01_TEX_A       ((u16 *)0x0604DF08)         /* texture A's handle, [1] its top 120 rows, [2-5] four strips */
#define E01_TEX_B       ((u16 *)0x0604DF18)         /* texture B's (the same) */
#define E01_GLOW_TEX    (*(u16 *)0x06050170)        /* the glow's texture handle (224 x 64) */
#define E01_Q_OBJ       ((EfObj *)0x06050180)       /* the 64 quads */
#define E01_Q_ATTR      ((EfAttr *)0x06050420)      /* 64 */
#define E01_Q_POLY      ((EfPoly *)0x06050720)      /* 64 */
#define E01_Q_PTS       ((s32 (*)[3])0x060514B0)    /* 256 points (past the block's 32 KB) */

/* the colour cycle's table (fx_cycle_step's kin; a DSP job's callback): (i + position) & 127 in both bytes; once the
 * circle is complete the position 6 on, back with variant 3 */
ORIG(0x0604B178) void e01_cycle_step(void)
{
    s32 i, c;
    for (i = 0; i <= 127; i++) {
        c = (i + E01_CYCLE_POS) & 127;
        E01_CYCLE_MAP[i] = c << 8 | c;
    }
    if (ef_circle_t > 15) {
        if (ef_variant == 3)
            E01_CYCLE_POS -= 6;
        else
            E01_CYCLE_POS += 6;
    }
}

/* the glow's set-up (e48_glow_init's kin): the hook command (a 320 x 240 polygon), the glow's texture (224 x 64) and
 * its DSP jobs (the colour cycle with variants 3 and 4), 128 colours to CRAM 0x200: a ramp from the middle out (k;
 * variant 4 from the ends in below 64): red k - 96, green 2(k - 96), blue 3/2 (k - 80), at most 31; variants 1-3 a
 * wave instead (a = k x 0x800): 1 red 20, green 16(1 + cos a), blue 16(1 + sin a); 2 red 16(1 + cos a), green 20,
 * blue as 1; 3 red 16(1 + cos a), green and blue 16(1 + cos, sin a/2); each x 3/4. (The original works out block
 * 48's ramp and the variant's colour first and drops them: nothing of it is stored.) */
ORIG(0x0604B1D4) void e01_glow_init(void)
{
    u16 *c = E01_HOOK;
    s32 i, k, r, g, b, a;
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
    E01_GLOW_TEX = ef_handle_new();
    F32(E01_JOB_TEX, 48) = s1st_tex_set(E01_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E01_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E01_JOB_TEX, (u32)(ef_variant - 3) <= 1 ? (u32)e01_cycle_step : 0);
    e01_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = ef_variant == 4 && i <= 63 ? 127 - i : i;
        r = k > 96 ? k - 96 : 0;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = (k - 80) * 3 / 2;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        if (ef_variant == 1) {
            r = 20;
            a = (s16)(k << 11);
            g = sgl_mulfx(16, sgl_cos(a) + 0x10000);
            b = sgl_mulfx(16, sgl_sin(a) + 0x10000);
        }
        if (ef_variant == 2) {
            a = (s16)(k << 11);
            r = sgl_mulfx(16, sgl_cos(a) + 0x10000);
            g = 20;
            b = sgl_mulfx(16, sgl_sin(a) + 0x10000);
        }
        if (ef_variant == 3) {
            r = sgl_mulfx(16, sgl_cos((s16)(k << 11)) + 0x10000);
            a = (s16)(k << 10);
            g = sgl_mulfx(16, sgl_cos(a) + 0x10000);
            b = sgl_mulfx(16, sgl_sin(a) + 0x10000);
        }
        E01_GLOW_PAL[i] = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (r * 3 / 4 & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E01_GLOW_PAL, 0x200, 0x80);
}

/* the 64 quads' set-up (fx_quads64_init's kin): quads (4i, 4i + 1, 4i + 3, 4i + 2; normals 0) over 256 points,
 * texture A's four strips in turn at order 71; the first 20 points zeroed */
ORIG(0x0604B744) void e01_quads_init(void)
{
    s32 i, j, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o = E01_Q_OBJ;
    for (i = 0, q = E01_Q_POLY; i <= 63; i++, q++) {
        v = (s16)(i << 2);
        q->norm[0] = 0;
        q->norm[1] = 0;
        q->norm[2] = 0;
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o->pts = (u32)E01_Q_PTS;
    o->npts = 0x100;
    o->polys = (u32)E01_Q_POLY;
    o->npolys = 64;
    o->attrs = (u32)E01_Q_ATTR;
    for (i = 0, t = E01_Q_ATTR; i <= 63; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E01_TEX_A[2 + i % 4];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 3; j++) {
            E01_Q_PTS[2 * i + j][0] = 0;
            E01_Q_PTS[2 * i + j][1] = 0;
            E01_Q_PTS[2 * i + j][2] = 0;
        }
}

/* an object's points x 10 (not called in block 1) */
ORIG(0x0604BC24) void e01_obj_x10(EfObj *o)
{
    u32 i;
    s32 (*p)[3] = (s32 (*)[3])o->pts;
    for (i = 0; i < (u32)o->npts; i++, p++) {
        (*p)[0] *= 10;
        (*p)[1] *= 10;
        (*p)[2] *= 10;
    }
}

/* the far side's model (the near side's without one) drawn with the effect's textures: its part tree (fx_tree_skin) */
ORIG(0x0604C028) void e01_far_skin(void)
{
    u8 *m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    fx_tree_skin((u8 *)F32(m, 16));
}
