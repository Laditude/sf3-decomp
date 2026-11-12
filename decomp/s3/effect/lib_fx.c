/* Effect code a few blocks share (tools/decomp/effects.py), beside the library every block carries (lib_effect.c).
 * Written from block 6's copies (Blaze); LIB(E06, addr) / LIBSYM(E06, addr) give block 6's addresses and the build
 * finds the other blocks' by lining up the literal pools. A fire colour ramp, DSP jobs' callbacks (called with the
 * job's record and its call count n: 0 the first time, from ef_dsp_new), a colour cycle, the glow round the near
 * side, the camera eased to X014's fit. */
#include "effect.h"

LIBSYM(E06, 0x0604CF40) extern s32 fx_cycle_pos;               /* the colour cycle's position */
LIBSYM(E06, 0x06050398) extern u16 fx_cycle_map[128];          /* (i + position) & 127, in both bytes */
LIBSYM(E06, 0x0604FF18) extern s16 fx_grid[144][2];            /* a DSP job's 12 x 12 entries */
LIBSYM(E06, 0x06050158) extern s16 fx_grid_b[144][2];          /* (a second table, set once) */
LIBSYM(E06, 0x060507D0) extern u16 fx_glow_tex;                /* the glow's texture handle */
LIBSYM(E06, 0x0604D478) extern u16 fx_glow_cmd[16];            /* the glow's VDP1 command */
LIBSYM(E06, 0x0604DF18) extern s16 fx_flick[1024][2];          /* a DSP job's 1024 entries */
LIBSYM(E06, 0x0604EF18) extern s16 fx_flick_b[1024][2];        /* (a second table, set once) */
LIBSYM(E06, 0x0604D718) extern s16 fx_wave[256][2];            /* a DSP job's 256 entries (block 6: the fire grid's
                                                                 * heights and colours) */
LIBSYM(E06, 0x0604DB18) extern s16 fx_wave_b[256][2];          /* (a second table, set once) */

/* the fire ramp (for ef_ramps_fn): even k blue and green k, red 3k/2 (at most 31); odd k blue k/4, green k/2, red k */
LIB(E06, 0x0604B0AC) s32 fx_ramp_fire(s32 k)
{
    s32 r;
    if (!(k & 1)) {
        r = k * 3 / 2;
        if (r > 31)
            r = 31;
        return (k & 31) << 10 | (k & 31) << 5 | (r & 31) | 0x8000;
    }
    return ((k / 4) & 31) << 10 | ((k / 2) & 31) << 5 | (k & 31) | 0x8000;
}

/* a DSP job's callback: the first call sets the 12 x 12 entries ({0, 0}; the second table {255, 1000}, {128, 0} in
 * the last column, entry 1 {128, 512}); later calls a random height (0-7 << 8, times n x 0x1B4 up to 1.0) into
 * entry 0 */
LIB(E06, 0x0604B39C) void fx_dsp_grid(u32 rec, s32 n)
{
    s32 i, j, k = 0, s;
    if (!n) {
        for (i = 0; i <= 11; i++)
            for (j = 0; j <= 11; j++, k++) {
                fx_grid[k][0] = 0;
                fx_grid[k][1] = 0;
                if (j == 11) {
                    fx_grid_b[k][0] = 0x80;
                    fx_grid_b[k][1] = 0;
                } else {
                    fx_grid_b[k][0] = 0xFF;
                    fx_grid_b[k][1] = 0x3E8;
                }
            }
        fx_grid_b[1][1] = 0x200;
        fx_grid_b[1][0] = 0x80;
        return;
    }
    s = n * 0x1B4;
    if (s > 0xFFFF)
        s = 0x10000;
    fx_grid[0][1] = sgl_mulfx((sgl_rand16() & 7) << 8, s);
}

/* the colour cycle's table: (i + position) & 127 in both bytes; the position 6 on once the circle is complete (a DSP
 * job's callback too) */
LIB(E06, 0x0604B460) void fx_cycle_step(void)
{
    s32 i, c;
    for (i = 0; i <= 127; i++) {
        c = (i + fx_cycle_pos) & 127;
        fx_cycle_map[i] = c << 8 | c;
    }
    if (ef_circle_t > 15)
        fx_cycle_pos += 6;
}

/* the glow round the near side: its point (part 9, else 1, else its position; none: 0, 0, 0) on the screen, kept
 * within 160 x 100 of the centre, and four quads of the glow's texture about it (320 x 200 each), in front */
LIB(E06, 0x0604B67C) void fx_glow_draw(void)
{
    s32 pt[3], scr[2], xo, yo, x, y;
    u16 *c = fx_glow_cmd;
    u8 *m = EF_SIDE0;
    u32 a;
    if (!m || !F8(m, 0x105)) {
        pt[0] = 0;
        pt[1] = 0;
        pt[2] = 0;
    } else if (x014_part_count(m, 9))
        x014_model_pt(EF_SIDE0, 9, pt);
    else if (x014_part_count(EF_SIDE0, 1))
        x014_model_pt(EF_SIDE0, 1, pt);
    else {
        m = EF_SIDE0;
        pt[0] = F32(m, 32);
        pt[1] = F32(m, 36);
        pt[2] = F32(m, 40);
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_project_hi(pt, scr);
    s1st_15650();
    if (scr[0] < -0xA0)
        scr[0] = -0xA0;
    else if (scr[0] > 0x9F)
        scr[0] = 0xA0;
    if (scr[1] < -100)
        scr[1] = -100;
    else if (scr[1] > 99)
        scr[1] = 100;
    a = s1st_tex_addr(fx_glow_tex);
    c[0] = 2;
    c[1] = 0;
    c[2] = 0x4E0;
    c[3] = 0x4200;
    c[4] = a >> 3;
    c[5] = 0x1530;
    c[14] = -1;
    for (yo = -0xC8; yo <= 0xC8; yo += 0x190)
        for (xo = -0x140; xo <= 0x140; xo += 0x280) {
            x = scr[0];
            y = scr[1];
            c[6] = x;
            c[7] = y;
            c[8] = x + xo;
            c[9] = y;
            c[10] = x + xo;
            c[11] = y + yo;
            c[12] = x;
            c[13] = y + yo;
            sgl_cmd_dma(c, (SGL_DEPTH0 << 16) - 0x10000);
        }
}

/* a DSP job's callback: the first call clears the 1024 entries (entry 0's first word random, 0-15 << 7) and sets
 * the second table ({255, 1024}; {250, 16} past 959; first word 200 below 32); every 4th call two random pairs of
 * entries from 960 on get random second words, two more random first words (0xD80 + 0-31 << 6), twice */
LIB(E06, 0x0604B860) void fx_dsp_flicker(u32 rec, s32 n)
{
    s32 i, p;
    if (!n) {
        for (i = 0; i <= 0x3FF; i++) {
            fx_flick[i][0] = 0;
            fx_flick[i][1] = 0;
        }
        fx_flick[0][0] = (sgl_rand16() & 15) << 7;
        for (i = 0; i <= 0x3FF; i++) {
            fx_flick_b[i][0] = 0xFF;
            fx_flick_b[i][1] = 0x400;
            if (i > 0x3BF) {
                fx_flick_b[i][0] = 0xFA;
                fx_flick_b[i][1] = 16;
            }
            if (i <= 31)
                fx_flick_b[i][0] = 0xC8;
        }
        return;
    }
    if (n & 3)
        return;
    for (i = 0; i <= 1; i++) {
        p = (sgl_rand16() & 30) + 0x3C0;
        fx_flick[p & 0x3FF][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        fx_flick[(p + 1) & 0x3FF][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        p = (sgl_rand16() & 30) + 0x3C0;
        fx_flick[p & 0x3FF][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
        fx_flick[(p + 1) & 0x3FF][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
    }
}

/* a DSP job's callback: the first call clears the 256 entries and sets the second table to {255, 128}; every 10th
 * call a random entry's second word random (0xB40 + 0-31 << 6) */
LIB(E06, 0x0604B9CC) void fx_dsp_wave(u32 rec, s32 n)
{
    s32 i, a, b;
    if (!n) {
        for (i = 0; i <= 0xFF; i++) {
            fx_wave_b[i][0] = 0xFF;
            fx_wave_b[i][1] = 0x80;
        }
        for (i = 0; i <= 0xFF; i++) {
            fx_wave[i][0] = 0;
            fx_wave[i][1] = 0;
        }
        return;
    }
    if (n % 10)
        return;
    a = sgl_rand16();
    b = sgl_rand16();
    fx_wave[a % 256][1] = ((b & 31) << 6) + 0xB40;
}

/* the camera eased by t (16.16) towards X014's fitted target and position */
LIB(E06, 0x0604C30C) void fx_cam_follow(s32 t)
{
    s32 *ct = (s32 *)CAM_TARGET, *cp = (s32 *)CAM_POS, i, a;
    for (i = 0; i <= 2; i++) {
        a = sgl_mulfx(ct[i], 0x10000 - t);
        ct[i] = a + sgl_mulfx(EF_FIT_TGT[i], t);
    }
    for (i = 0; i <= 2; i++) {
        a = sgl_mulfx(cp[i], 0x10000 - t);
        cp[i] = a + sgl_mulfx(EF_FIT_POS[i], t);
    }
}

/* ---- written from block 28's copies (Freeze) and block 32's (Heal): LIB(E28/E32, addr), LIBSYM(E28/E32, addr).
 * The build lines a copy's literals up only against declarations of its model block, so the library functions and
 * variables these name (lib_effect.c's, written from block 6) are declared again at blocks 28's and 32's addresses. */
LIBSYM(E28, 0x06049E6C) extern s32 ef_dsp_new(s32 kind, u32 params, u32 cb, s32 period);
LIBSYM(E28, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E28, 0x0604B178) extern void fx_cycle_step(void);
LIBSYM(E28, 0x0604C844) extern s32 ef_variant;
LIBSYM(E28, 0x0604C924) extern s32 fx_ice_job_grid[10];       /* DSP job records: the glow's grid (17) */
LIBSYM(E28, 0x0604C94C) extern s32 fx_ice_job_tex[15];        /* its texture (34; +48 its VDP1 address) */
LIBSYM(E28, 0x0604C98C) extern s32 fx_ice_pos;                 /* the ice colours' cycle position */
LIBSYM(E28, 0x0604CF80) extern u16 fx_ice_hook[16];            /* the glow's hook command (VDP1) */
LIBSYM(E28, 0x0604CFA0) extern u16 fx_glow2_cmd[16];           /* the glow's VDP1 command (fx_glow_draw2) */
LIBSYM(E28, 0x0604CFC0) extern s16 fx_g16[256][2];             /* a DSP job's 16 x 16 entries */
LIBSYM(E28, 0x0604D3C0) extern s16 fx_g16_b[256][2];           /* (a second table, set once) */
LIBSYM(E28, 0x0604D8C0) extern u16 fx_ice_glow_pal[128];       /* the glow's colours (CRAM 0x200) */
LIBSYM(E28, 0x0604D9C0) extern u16 fx_ice_ix[128];             /* the ice colours' indices, cycled */
LIBSYM(E28, 0x0604DAC0) extern u16 fx_ice_pal[128];            /* the ice colours (CRAM 0x180) */
LIBSYM(E28, 0x0604FBC0) extern s32 fx_frost_y;                 /* the frost line (a height after the matrix) */
LIBSYM(E28, 0x0604FBC8) extern u16 fx_frost_pal[32];           /* the frost colours (CRAM 0x100) */
LIBSYM(E28, 0x06050610) extern u16 fx_glow2_tex;               /* the glow's texture handle */
LIBSYM(E28, 0x06050882) extern u16 fx_frost_tex[4];            /* four texture handles: the frost's strips */
LIBSYM(E32, 0x06049E6C) extern s32 ef_dsp_new(s32 kind, u32 params, u32 cb, s32 period);
LIBSYM(E32, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E32, 0x0604A910) extern void ef_tex_part(s32 dst, s32 src, s32 a, s32 h, s32 b);
LIBSYM(E32, 0x0604B640) extern void fx_pal_hook(void);         /* the block's own colours (block 32: e32_pal_init) */
LIBSYM(E32, 0x0604C430) extern s32 ef_variant;
LIBSYM(E32, 0x0604C57C) extern s32 fx_strip_job[15];           /* the strips' texture's DSP job (34; +48 VDP1) */
LIBSYM(E32, 0x0604C5B8) extern EfAttr fx_strip_attr[8];        /* attributes with the strips' handles */
LIBSYM(E32, 0x0604C618) extern s32 fx_strip_k[16];             /* 16 factors (16.16) */
LIBSYM(E32, 0x0604CBD8) extern s16 fx_g16c[256][2];            /* a DSP job's 16 x 16 entries */
LIBSYM(E32, 0x0604CFD8) extern s16 fx_g16c_b[256][2];          /* (a second table, set once) */
LIBSYM(E32, 0x0604D6D8) extern s16 fx_strip_tbl[16][2];        /* the factors x 1/8, in the first words */
LIBSYM(E32, 0x0604E0B0) extern u16 fx_strip_tex;               /* the strips' texture handle (32 x 64) */

#define FX_TBL(rec, o)      ((s16 (*)[2])F32(rec, o))           /* a DSP job record's tables (+0, +20) */

/* a DSP job's callback (the glow's grid): the first call sets the 16 x 16 entries ({0, 0}; the second table {255,
 * 1000}, {128, 0} in the last column); later calls a random height (0-7 << 8) into entry 0, times n x 0x1B4 (up to
 * 1.0) x the variant / 4 */
LIB(E28, 0x0604B0AC) void fx_dsp_grid16(u32 rec, s32 n)
{
    s32 i, j, k = 0, s;
    if (!n) {
        for (i = 0; i <= 15; i++)
            for (j = 0; j <= 15; j++, k++) {
                fx_g16[k][0] = 0;
                fx_g16[k][1] = 0;
                if (j == 15) {
                    fx_g16_b[k][0] = 0x80;
                    fx_g16_b[k][1] = 0;
                } else {
                    fx_g16_b[k][0] = 0xFF;
                    fx_g16_b[k][1] = 0x3E8;
                }
            }
        return;
    }
    s = n * 0x1B4;
    if (s > 0xFFFF)
        s = 0x10000;
    s = s * ef_variant / 4;
    fx_g16[0][1] = sgl_mulfx((sgl_rand16() & 7) << 8, s);
}

/* the glow's set-up, ice-blue (blocks 28, 58): the hook command (a 320 x 240 polygon), the glow's texture (224 x 64)
 * and its DSP jobs (the colour cycle with variant 4), the cycle's table, 128 colours (a ramp from the middle out:
 * blue (k - 64)/2, green 2(k - 96), red k - 96, each x 3/4) to CRAM 0x200 */
LIB(E28, 0x0604B1BC) void fx_glow_init_ice(void)
{
    u16 *c = fx_ice_hook;
    s32 i, k, r, g, b;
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
    fx_glow2_tex = ef_handle_new();
    F32(fx_ice_job_tex, 48) = s1st_tex_set(fx_glow2_tex, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, (u32)fx_ice_job_grid, (u32)fx_dsp_grid16, 1);
    s1st_dsp_job_chain(34, (u32)fx_ice_job_tex, ef_variant == 4 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        r = k > 96 ? k - 96 : 0;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = (k - 64) / 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        fx_ice_glow_pal[i] = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (r * 3 / 4 & 31) | 0x8000;
    }
    s1st_cram_queue((u32)fx_ice_glow_pal, 0x200, 0x80);
}

/* fx_glow_draw with a 224 x 64 texture (14 blocks) */
LIB(E28, 0x0604B394) void fx_glow_draw2(void)
{
    s32 pt[3], scr[2], xo, yo, x, y;
    u16 *c = fx_glow2_cmd;
    u8 *m = EF_SIDE0;
    u32 a;
    if (!m || !F8(m, 0x105)) {
        pt[0] = 0;
        pt[1] = 0;
        pt[2] = 0;
    } else if (x014_part_count(m, 9))
        x014_model_pt(EF_SIDE0, 9, pt);
    else if (x014_part_count(EF_SIDE0, 1))
        x014_model_pt(EF_SIDE0, 1, pt);
    else {
        m = EF_SIDE0;
        pt[0] = F32(m, 32);
        pt[1] = F32(m, 36);
        pt[2] = F32(m, 40);
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_project_hi(pt, scr);
    s1st_15650();
    if (scr[0] < -0xA0)
        scr[0] = -0xA0;
    else if (scr[0] > 0x9F)
        scr[0] = 0xA0;
    if (scr[1] < -100)
        scr[1] = -100;
    else if (scr[1] > 99)
        scr[1] = 100;
    a = s1st_tex_addr(fx_glow2_tex);
    c[0] = 2;
    c[1] = 0;
    c[2] = 0x4E0;
    c[3] = 0x4200;
    c[4] = a >> 3;
    c[5] = 0x1C40;
    c[14] = -1;
    for (yo = -0xC8; yo <= 0xC8; yo += 0x190)
        for (xo = -0x140; xo <= 0x140; xo += 0x280) {
            x = scr[0];
            y = scr[1];
            c[6] = x;
            c[7] = y;
            c[8] = x + xo;
            c[9] = y;
            c[10] = x + xo;
            c[11] = y + yo;
            c[12] = x;
            c[13] = y + yo;
            sgl_cmd_dma(c, (SGL_DEPTH0 << 16) - 0x10000);
        }
}

/* the ice colours (blocks 9, 28, 36): cycle 0 sets 128 colours (k = |i - 63.5| + 63.5: blue (k - 80) x 3/2, green
 * 2(k - 96), red k - 96, at most 31; black 0) to CRAM 0x180; else their indices from the cycle position on ((k +
 * 0x17F) << 8 | k + 0x180; 0 for black) */
LIB(E28, 0x0604B578) void fx_pal_ice(s32 cycle)
{
    s32 i, k, r, g, b, c;
    if (!cycle) {
        for (i = 0; i <= 127; i++) {
            k = i > 63 ? i : 127 - i;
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
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            fx_ice_pal[i] = c;
        }
        s1st_cram_queue((u32)fx_ice_pal, 0x180, 0x80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        k = (i + fx_ice_pos) & 127;
        if (!fx_ice_pal[k])
            fx_ice_ix[i] = 0;
        else if (k)
            fx_ice_ix[i] = (k + 0x17F) << 8 | (k + 0x180);
        else
            fx_ice_ix[i] = (k + 0x180) << 8 | (k + 0x180);
    }
}

/* an object's polygons frosted: each whose first point lies above the frost line after the matrix gets order 70 and
 * one of the frost's four strips (by its height), the attributes the effect's own */
LIB(E28, 0x0604B6A8) void fx_obj_frost(EfObj *o)
{
    s32 out[3], y;
    u32 i, pts = o->pts;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
    for (i = 0; i < (u32)o->npolys; i++, q++, t++) {
        s1st_13224(pts + (s16)q->v[0] * 12, out);
        if (out[1] > fx_frost_y) {
            t->sort = 70;
            y = out[1];
            if (y < 0)
                y = -y;
            t->tex = fx_frost_tex[(y >> 16) & 3];
            t->atr = 0x14A0;
            t->col = 0x4100;
            t->dir = 2;
        }
    }
}

/* a model's part tree frosted (9 blocks): each part's matrix (its position unless 0, its turn, its scale), each of
 * its objects (fx_obj_frost), its children inside the matrix and its next part after it */
LIB(E28, 0x0604B75C) void fx_tree_frost(u8 *n)
{
    s32 m[12];
    u8 *p;
    s1st_15620();
    s1st_142CC(F32(n, 16), F32(n, 20), F32(n, 24));
    x014_quat_matrix(n + 96, m);
    sgl_matrix_mul(m);
    sgl_matrix_scale(F32(n, 56), F32(n, 60), F32(n, 64));
    for (p = (u8 *)F32(n, 12); p; p = (u8 *)F32(p, 8)) {
        s1st_15620();
        if (F32(p, 4))
            fx_obj_frost((EfObj *)F32(p, 4));
        s1st_15650();
    }
    if (F32(n, 4))
        fx_tree_frost((u8 *)F32(n, 4));
    s1st_15650();
    if (F32(n, 8))
        fx_tree_frost((u8 *)F32(n, 8));
}

/* the frost colours: black and 31 pale blues (blue and green i, red i - 3) to CRAM 0x100 */
LIB(E28, 0x0604B808) void fx_pal_frost(void)
{
    s32 i, r;
    fx_frost_pal[0] = 0;
    for (i = 1; i <= 31; i++) {
        r = i - 3;
        if (r < 0)
            r = 0;
        fx_frost_pal[i] = (i & 31) << 10 | (i & 31) << 5 | (r & 31) | 0x8000;
    }
    s1st_cram_queue((u32)fx_frost_pal, 0x100, 32);
}

/* a DSP job's callback (its record's tables, +0 and +20): the first call clears the 1024 entries (entry 0's first
 * word random, 0-15 << 7) and sets the second table ({255, 1024}; {250, 16} past 959; first word 200 below 32); every
 * call two random pairs of entries from 960 on get random second words, two more random first words (0xD80 + 0-31 <<
 * 6), twice (fx_dsp_flicker on its own tables and every call) */
LIB(E28, 0x0604BA94) void fx_dsp_spark(u32 rec, s32 n)
{
    s32 i, p;
    if (!n) {
        for (i = 0; i <= 0x3FF; i++) {
            if (!i)
                FX_TBL(rec, 0)[0][0] = (sgl_rand16() & 15) << 7;
            else
                FX_TBL(rec, 0)[i][0] = 0;
            FX_TBL(rec, 0)[i][1] = 0;
        }
        for (i = 0; i <= 0x3FF; i++) {
            FX_TBL(rec, 20)[i][0] = 0xFF;
            FX_TBL(rec, 20)[i][1] = 0x400;
            if (i > 0x3BF) {
                FX_TBL(rec, 20)[i][0] = 0xFA;
                FX_TBL(rec, 20)[i][1] = 16;
            }
            if (i <= 31)
                FX_TBL(rec, 20)[i][0] = 0xC8;
        }
        return;
    }
    for (i = 0; i <= 1; i++) {
        p = (sgl_rand16() & 30) + 0x3C0;
        FX_TBL(rec, 0)[p][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        FX_TBL(rec, 0)[p + 1][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        p = (sgl_rand16() & 30) + 0x3C0;
        FX_TBL(rec, 0)[p][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
        FX_TBL(rec, 0)[p + 1][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
    }
}

/* a DSP job's callback (its record's w x h tables, +32 w, +36 h): the first call sets the entries' first words
 * random (-512..511) and the second table ({255, 128}; {240, 180} in the first and last rows); then on every (0x1400
 * / (w x h))th call two random entries get random second words (-0x1F0 + 0-31 << 5) */
LIB(E28, 0x0604BBE0) void fx_dsp_drops(u32 rec, s32 n)
{
    s32 w = F32(rec, 32), h = F32(rec, 36), i, k, p, q, r;
    if (!n) {
        for (i = 0; i < w * h; i++) {
            FX_TBL(rec, 0)[i][0] = (sgl_rand16() & 0x3FF) - 0x200;
            FX_TBL(rec, 0)[i][1] = 0;
        }
        for (i = 0; i < w * h; i++) {
            FX_TBL(rec, 20)[i][0] = 0xFF;
            FX_TBL(rec, 20)[i][1] = 0x80;
            if (i < w || i >= (h - 1) * w) {
                FX_TBL(rec, 20)[i][1] = 0xB4;
                FX_TBL(rec, 20)[i][0] = 0xF0;
            }
        }
        return;
    }
    k = s1st_div(0x1400, w * h);
    if (n - s1st_div(n, k) * k)
        return;
    for (i = 0; i <= 1; i++) {
        p = sgl_rand16();
        q = s1st_div(p, w * h);
        r = sgl_rand16();
        FX_TBL(rec, 0)[p - q * (w * h)][1] = ((r & 31) << 5) - 0x1F0;
    }
}

/* fx_dsp_grid16 with n x 0x222 and the variant (3 at least) (blocks 32, 38) */
LIB(E32, 0x0604B0AC) void fx_dsp_grid16b(u32 rec, s32 n)
{
    s32 i, j, k = 0, s, v;
    if (!n) {
        for (i = 0; i <= 15; i++)
            for (j = 0; j <= 15; j++, k++) {
                fx_g16c[k][0] = 0;
                fx_g16c[k][1] = 0;
                if (j == 15) {
                    fx_g16c_b[k][0] = 0x80;
                    fx_g16c_b[k][1] = 0;
                } else {
                    fx_g16c_b[k][0] = 0xFF;
                    fx_g16c_b[k][1] = 0x3E8;
                }
            }
        return;
    }
    s = n * 0x222;
    if (s > 0xFFFF)
        s = 0x10000;
    v = ef_variant;
    if (v < 3)
        v = 3;
    s = s * v / 4;
    fx_g16c[0][1] = sgl_mulfx((sgl_rand16() & 7) << 8, s);
}

/* a colour's brightness (8 blocks): (5 green + 3 red + blue) x 0xEA, at most 1.0 */
LIB(E32, 0x0604B5F4) s32 fx_lum(s32 c)
{
    s32 r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31, v;
    v = (g * 5 + r * 3 + b) * 0xEA;
    if (v > 0x10000)
        v = 0x10000;
    return v;
}

/* the strips' set-up (blocks 13, 32): 16 factors x 1/8 into a table, the block's own colours (fx_pal_hook), the
 * strips' texture (32 x 64) and its DSP job (ticked once), 8 handles of 8-row strips of it into the attributes */
LIB(E32, 0x0604B7E8) void fx_strips_init(void)
{
    s32 i, h, k;
    for (i = 0; i <= 15; i++)
        fx_strip_tbl[i][0] = sgl_mulfx(0x1FFF, fx_strip_k[i]);
    fx_pal_hook();
    h = ef_handle_new();
    fx_strip_tex = h;
    F32(fx_strip_job, 48) = s1st_tex_set(h, 32, 64, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, (u32)fx_strip_job, 0, 0));
    for (i = 0; i <= 7; i++) {
        k = ef_handle_new();
        ef_tex_part(k, h, i * 8, 8, 2);
        fx_strip_attr[i].tex = k;
    }
}

/* a colour ramp (for ef_ramps_fn; blocks 13, 32, 38, 41): grey k */
LIB(E32, 0x0604B8CC) s32 fx_ramp_white(s32 k)
{
    k &= 31;
    return k << 10 | k << 5 | k | 0x8000;
}
