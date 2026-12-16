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
    if (scr[0] < WIDE_FX_X0)                 /* the PC: the wide edges (widescreen.h) */
        scr[0] = WIDE_FX_X0;
    else if (scr[0] > WIDE_FX_X1)
        scr[0] = WIDE_FX_X1 + 1;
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
            c[8] = x + WIDE_FX_REACH(x, xo);
            c[9] = y;
            c[10] = x + WIDE_FX_REACH(x, xo);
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
    c[6] = WIDE_FX_X0;
    c[7] = -120;
    c[8] = WIDE_FX_X1;
    c[9] = -120;
    c[10] = WIDE_FX_X1;
    c[11] = 119;
    c[12] = WIDE_FX_X0;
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
    if (scr[0] < WIDE_FX_X0)                 /* the PC: the wide edges (widescreen.h) */
        scr[0] = WIDE_FX_X0;
    else if (scr[0] > WIDE_FX_X1)
        scr[0] = WIDE_FX_X1 + 1;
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
            c[8] = x + WIDE_FX_REACH(x, xo);
            c[9] = y;
            c[10] = x + WIDE_FX_REACH(x, xo);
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

/* ---- written from block 48's copies (Bolt): LIB(E48, addr), LIBSYM(E48, addr) (the library's names again at block
 * 48's addresses, as for blocks 28 and 32 above) */
LIBSYM(E48, 0x06049E6C) extern s32 ef_dsp_new(s32 kind, u32 params, u32 cb, s32 period);
LIBSYM(E48, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E48, 0x0604A910) extern void ef_tex_part(s32 dst, s32 src, s32 a, s32 h, s32 b);
LIBSYM(E48, 0x0604B720) extern void fx_pal_hook2(void);        /* the block's own colours (block 48: e48_pal_init) */
LIBSYM(E48, 0x0604CE28) extern s32 ef_variant;
LIBSYM(E48, 0x0604CF74) extern EfAttr fx_strip_attr4[8];       /* attributes with the strips' handles */
LIBSYM(E48, 0x0604CFD4) extern s32 fx_strip_job4[15];          /* the strips' texture's DSP job (34; +48 VDP1) */
LIBSYM(E48, 0x0604D014) extern s32 fx_strip_k4[4];             /* 4 factors (16.16) */
LIBSYM(E48, 0x0604D658) extern s16 fx_g16d[256][2];            /* a DSP job's 16 x 16 entries */
LIBSYM(E48, 0x0604DA58) extern s16 fx_g16d_b[256][2];          /* (a second table, set once) */
LIBSYM(E48, 0x0604E158) extern s16 fx_strip_tbl4[16][2];       /* 4 rows of the factors x (1/4 - row/32) */

/* fx_dsp_grid16 with n x 0x222 (13 blocks: 0, 1, 13, 23, 24, 29, 31, 33, 45, 46, 48, 56, 61) */
LIB(E48, 0x0604B0AC) void fx_dsp_grid16c(u32 rec, s32 n)
{
    s32 i, j, k = 0, s;
    if (!n) {
        for (i = 0; i <= 15; i++)
            for (j = 0; j <= 15; j++, k++) {
                fx_g16d[k][0] = 0;
                fx_g16d[k][1] = 0;
                if (j == 15) {
                    fx_g16d_b[k][0] = 0x80;
                    fx_g16d_b[k][1] = 0;
                } else {
                    fx_g16d_b[k][0] = 0xFF;
                    fx_g16d_b[k][1] = 0x3E8;
                }
            }
        return;
    }
    s = n * 0x222;
    if (s > 0xFFFF)
        s = 0x10000;
    s = s * ef_variant / 4;
    fx_g16d[0][1] = sgl_mulfx((sgl_rand16() & 7) << 8, s);
}

/* a colour ramp (for ef_ramps_fn; blocks 48, 49, 53, 61): odd k grey k/2; even k blue 3k/2 (at most 31) over green
 * and red k */
LIB(E48, 0x0604B664) s32 fx_ramp_bolt(s32 k)
{
    s32 v;
    if ((k & 1) > 0) {
        v = k / 2 & 31;
        return v << 10 | v << 5 | v | 0x8000;
    }
    v = k * 3 / 2;
    if (v > 31)
        v = 31;
    return (v & 31) << 10 | (k & 31) << 5 | (k & 31) | 0x8000;
}

/* the strips' set-up with 4 rows (blocks 21, 22, 23, 48, 49, 53, 67; fx_strips_init's kin): 4 x 4 factors x (0x2000
 * - 0x7D0 row) into a table, the block's own colours (fx_pal_hook2), the strips' texture (32 x 64) and its DSP job
 * (ticked once), 8 handles of 8-row strips of it into the attributes */
LIB(E48, 0x0604BD1C) void fx_strips_init4(void)
{
    s32 i, j, a, h, k;
    for (i = 0, a = 0; i <= 3; i++, a += 0x7D0)
        for (j = 0; j <= 3; j++)
            fx_strip_tbl4[i * 4 + j][0] = sgl_mulfx(0x2000 - a, fx_strip_k4[j]);
    fx_pal_hook2();
    h = ef_handle_new();
    F32(fx_strip_job4, 48) = s1st_tex_set(h, 32, 64, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, (u32)fx_strip_job4, 0, 0));
    for (i = 0; i <= 7; i++) {
        k = ef_handle_new();
        ef_tex_part(k, h, i * 8, 8, 2);
        fx_strip_attr4[i].tex = k;
    }
}

/* ---- written from block 33's copies (Tornado): LIB(E33, addr), LIBSYM(E33, addr) */
LIBSYM(E33, 0x0604DCE8) extern s16 fx_flick2[1024][2];         /* a DSP job's 1024 entries */
LIBSYM(E33, 0x0604ECE8) extern s16 fx_flick2_b[1024][2];       /* (a second table, set once) */
LIBSYM(E33, 0x0604FCE8) extern u16 fx_wind_ramp[32];           /* fx_ramp_wind's colours */
LIBSYM(E33, 0x0604FD80) extern EfObj fx_q64_obj;               /* fx_quads64_init's object */
LIBSYM(E33, 0x0604FFE0) extern s32 fx_q64_tex;                 /* its texture handle (the block's) */
LIBSYM(E33, 0x06050100) extern EfAttr fx_q64_attr[64];
LIBSYM(E33, 0x06050400) extern EfPoly fx_q64_poly[64];
LIBSYM(E33, 0x060509A0) extern s32 fx_q64_pts[256][3];

/* a DSP job's callback (12 blocks: 1, 2, 11, 21, 22, 30, 33, 46, 51, 54, 57, 61; fx_dsp_flicker's kin): the first
 * call sets the 1024 entries ({0, 0} but a random (0-15) << 7 in entry 0; the second table {255, 1024}, the last 64
 * {250, 16}, the first 32 200 in the first word); later calls twice: two neighbouring entries from 0x3C0 on (random,
 * even) a random second word (0-31) << 6 + 0xD80, then two more a random first word */
LIB(E33, 0x0604B718) void fx_dsp_flicker2(u32 rec, s32 n)
{
    s32 i, j, p;
    if (!n) {
        for (i = 0; i <= 0x3FF; i++) {
            if (!i)
                fx_flick2[i & 0x3FF][0] = (sgl_rand16() & 15) << 7;
            else
                fx_flick2[i & 0x3FF][0] = 0;
            fx_flick2[i & 0x3FF][1] = 0;
        }
        for (i = 0; i <= 0x3FF; i++) {
            fx_flick2_b[i][0] = 0xFF;
            fx_flick2_b[i][1] = 0x400;
            if (i > 0x3BF) {
                fx_flick2_b[i][0] = 0xFA;
                fx_flick2_b[i][1] = 16;
            }
            if (i <= 31)
                fx_flick2_b[i][0] = 0xC8;
        }
        return;
    }
    for (j = 0; j <= 1; j++) {
        p = (sgl_rand16() & 30) + 0x3C0;
        fx_flick2[p & 0x3FF][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        fx_flick2[(p + 1) & 0x3FF][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        p = (sgl_rand16() & 30) + 0x3C0;
        fx_flick2[p & 0x3FF][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
        fx_flick2[(p + 1) & 0x3FF][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
    }
}

/* 32 colours to CRAM 0x180 (blocks 33, 54): black, then green and red i, blue i - 8 */
LIB(E33, 0x0604B87C) void fx_ramp_wind(void)
{
    s32 i, b;
    fx_wind_ramp[0] = 0;
    for (i = 1; i <= 31; i++) {
        b = i - 8;
        if (b < 0)
            b = 0;
        fx_wind_ramp[i] = (b & 31) << 10 | (i & 31) << 5 | (i & 31) | 0x8000;
    }
    s1st_cram_queue((u32)fx_wind_ramp, 0x180, 32);
}

/* an object of 64 quads (blocks 11, 33, 54): quads (4i, 4i + 1, 4i + 3, 4i + 2; normals 0) over 256 points, the block's
 * texture at order 71; the first 20 points zeroed */
LIB(E33, 0x0604BD88) void fx_quads64_init(void)
{
    s32 i, j, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o = &fx_q64_obj;
    for (i = 0, q = fx_q64_poly; i <= 63; i++, q++) {
        v = (s16)(i << 2);
        q->norm[0] = 0;
        q->norm[1] = 0;
        q->norm[2] = 0;
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o->pts = (u32)fx_q64_pts;
    o->npts = 0x100;
    o->polys = (u32)fx_q64_poly;
    o->npolys = 64;
    o->attrs = (u32)fx_q64_attr;
    for (i = 0, t = fx_q64_attr; i <= 63; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = fx_q64_tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 3; j++) {
            fx_q64_pts[2 * i + j][0] = 0;
            fx_q64_pts[2 * i + j][1] = 0;
            fx_q64_pts[2 * i + j][2] = 0;
        }
}

/* the distance from b to a (16.16; each axis / 32 first, against overflow) (blocks 48, 49, 53) */
LIB(E48, 0x0604BE18) s32 fx_dist(s32 *a, s32 *b)
{
    s32 x = (a[0] - b[0]) / 32, y = (a[1] - b[1]) / 32, z = (a[2] - b[2]) / 32;
    x = sgl_mulfx(x, x);
    y = sgl_mulfx(y, y);
    z = sgl_mulfx(z, z);
    return sgl_sqrt8(x + y + z) * 32;
}

/* ---- written from block 38's copies (item heals, Egress): LIB(E38, addr), LIBSYM(E38, addr) (the library's names
 * again at block 38's addresses) */
LIBSYM(E38, 0x06049E6C) extern s32 ef_dsp_new(s32 kind, u32 params, u32 cb, s32 period);
LIBSYM(E38, 0x0604A1A4) extern void ef_end_fade2(void);
LIBSYM(E38, 0x0604A684) extern void ef_light_rgb(s32 r, s32 g, s32 b);
LIBSYM(E38, 0x0604A770) extern void ef_light_set(s32 r, s32 g, s32 b);
LIBSYM(E38, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E38, 0x0604A910) extern void ef_tex_part(s32 dst, s32 src, s32 a, s32 h, s32 b);
LIBSYM(E38, 0x0604BECC) extern s32 fx_cycle6_pos;              /* fx_cycle6's position */
LIBSYM(E38, 0x0604BED0) extern s32 fx_strip_job2[15];          /* the strips' texture's DSP job (34; +48 VDP1) */
LIBSYM(E38, 0x0604BF0C) extern EfAttr fx_strip_attr2[8];       /* attributes with the strips' handles */
LIBSYM(E38, 0x0604BF6C) extern s32 fx_strip_k2[16];            /* 16 factors (16.16) */
LIBSYM(E38, 0x0604CCEC) extern u16 fx_cycle6_map[128];         /* (i + position) & 127, in both bytes */
LIBSYM(E38, 0x0604CEEC) extern u16 fx_cyan_pal[128];           /* fx_pal_cyan's colours (CRAM 0x100) */
LIBSYM(E38, 0x0604CFEC) extern s16 fx_strip_tbl2[16][2];       /* the factors x 1/8, in the first words */
LIBSYM(E38, 0x0604D1A0) extern u16 fx_cyan_bright[128];        /* per colour: i << 8 | i but black, else 0 */

/* the colour cycle's table without the circle's wait (blocks 29, 38; fx_cycle_step's kin; a DSP job's callback):
 * (i + position) & 127 in both bytes, the position 6 on every call */
LIB(E38, 0x0604B180) void fx_cycle6(void)
{
    s32 i, c;
    for (i = 0; i <= 127; i++) {
        c = (i + fx_cycle6_pos) & 127;
        fx_cycle6_map[i] = c << 8 | c;
    }
    fx_cycle6_pos += 6;
}

/* the strips' colours (blocks 22, 38, 67; for fx_strips_init2 / fx_strips_init4): 128 to CRAM 0x100, from the middle
 * out (k, at most 63); g k/8, from k 48 6 + 3/2 of the rest, h k/2: the first half violet (h, g, h in blue, green,
 * red), the second cyan (h, h, g); and which are bright: all but black (i << 8 | i) */
LIB(E38, 0x0604B6BC) void fx_pal_cyan(void)
{
    s32 i, k, g, h, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = (k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8) & 31;
        h = k / 2 & 31;
        c = (i <= 63 ? h << 10 | g << 5 | h : h << 10 | h << 5 | g) | 0x8000;
        fx_cyan_pal[i] = c;
        fx_cyan_bright[i] = c == 0x8000 ? 0 : i << 8 | i;
    }
    s1st_cram_queue((u32)fx_cyan_pal, 0x100, 0x80);
}

/* the strips' set-up (blocks 38, 41; fx_strips_init without keeping the texture's handle): 16 factors x 1/8 into a
 * table, the block's own colours (fx_pal_cyan; the build names block 41's own function at that call so), the strips'
 * texture (32 x 64) and its DSP job (ticked once), 8 handles of 8-row strips of it into the attributes */
LIB(E38, 0x0604B7F8) void fx_strips_init2(void)
{
    s32 i, h, k;
    for (i = 0; i <= 15; i++)
        fx_strip_tbl2[i][0] = sgl_mulfx(0x1FFF, fx_strip_k2[i]);
    fx_pal_cyan();
    h = ef_handle_new();
    F32(fx_strip_job2, 48) = s1st_tex_set(h, 32, 64, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, (u32)fx_strip_job2, 0, 0));
    for (i = 0; i <= 7; i++) {
        k = ef_handle_new();
        ef_tex_part(k, h, i * 8, 8, 2);
        fx_strip_attr2[i].tex = k;
    }
}

/* the lights at 0.4 (blocks 13, 38, 40) */
LIB(E38, 0x0604B8F8) void fx_lights_dim(void)
{
    ef_light_rgb(0x6666, 0x6666, 0x6666);
    ef_light_set(0x6666, 0x6666, 0x6666);
}

/* the effect's end (stub 2; 15 blocks: 0, 12, 13, 18, 34, 38, 41, 42, 43, 45, 46, 49, 56, 66, 67): ef_end_fade2 */
LIB(E38, 0x0604BCE4) s32 fx_end_fade2(void)
{
    ef_end_fade2();
    return 0;
}

/* ---- written from block 1's copies (the status spells): LIB(E01, addr), LIBSYM(E01, addr) (the library's names
 * again at block 1's addresses) */
LIBSYM(E01, 0x0604A114) extern void ef_end_fade(void);
LIBSYM(E01, 0x0604B05C) extern void ef_far_back(void);
LIBSYM(E01, 0x0604CD34) extern s32 ef_variant;
LIBSYM(E01, 0x0604DF08) extern u16 fx_skin_a[8];               /* texture A's handle, [1] its top 120 rows, [2-5]
                                                                 * four strips of 31 rows */
LIBSYM(E01, 0x0604DF18) extern u16 fx_skin_b[8];               /* texture B's (the same) */

/* an object's quads drawn with the effect's textures (blocks 1, 46; fx_obj_frost's kin): each quad's
 * points through the matrix, its corners turned so that the two lowest on the screen (the largest y; a pair of
 * neighbours) come first, textured (sort | 4), flipped vertically but for variant 3; a quad whose first and last
 * points lie over 5.0 apart in height gets the textures' 120-row part, else one of the four strips by its first
 * point's height (|y| / 0.125, cycling); A for even quads, B for odd */
LIB(E01, 0x0604BC6C) void fx_obj_skin(EfObj *o)
{
    s32 tp[4][3], k, hi, hi2, y1, y2, y, d;
    s16 sv[4];
    u32 n;
    u8 *pts = (u8 *)o->pts;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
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
        if ((hi == 1 && hi2 == 2) || (hi == 2 && hi2 == 1)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 1) & 3];
        } else if ((hi == 2 && hi2 == 3) || (hi == 3 && hi2 == 2)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 2) & 3];
        } else if ((hi == 3 && hi2 == 0) || (hi == 0 && hi2 == 3)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 3) & 3];
        }
        t->sort |= 4;
        t->col = 0x4100;
        t->atr = 0x14A0;
        t->dir = ef_variant == 3 ? 2 : 34;
        y = F32(pts, (u16)q->v[0] * 12 + 4);
        d = y - F32(pts, (u16)q->v[3] * 12 + 4);
        if (d < 0)
            d = F32(pts, (u16)q->v[3] * 12 + 4) - y;
        if (d > 0x4FFFF) {
            t->tex = n & 1 ? fx_skin_b[1] : fx_skin_a[1];
            continue;
        }
        if (y < 0)
            y = -y;
        k = y / 8192 % 4;
        t->tex = n & 1 ? fx_skin_b[2 + k] : fx_skin_a[2 + k];
    }
}

/* a model's part tree drawn with the effect's textures (14 blocks, 19 copies; the build names each block's own
 * function for the objects at the fx_obj_skin call): each part's matrix (its position unless 0, its turn, its
 * scale), each of its objects (fx_obj_skin), its children inside the matrix and its next part after it */
LIB(E01, 0x0604BF08) void fx_tree_skin(u8 *n)
{
    s32 m[12];
    u8 *p;
    s1st_15620();
    s1st_142CC(F32(n, 16), F32(n, 20), F32(n, 24));
    x014_quat_matrix(n + 96, m);
    sgl_matrix_mul(m);
    sgl_matrix_scale(F32(n, 56), F32(n, 60), F32(n, 64));
    s1st_15620();
    for (p = (u8 *)F32(n, 12); p; p = (u8 *)F32(p, 8))
        if (F32(p, 4))
            fx_obj_skin((EfObj *)F32(p, 4));
    s1st_15650();
    if (F32(n, 4))
        fx_tree_skin((u8 *)F32(n, 4));
    s1st_15650();
    if (F32(n, 8))
        fx_tree_skin((u8 *)F32(n, 8));
}

/* a model item's object textured (blocks 1, 21, 22; x014_model_items's callback; not called in block 1): its
 * attributes sort | 4, the effect's, flipped vertically but for variant 3 */
LIB(E01, 0x0604BFAC) void fx_item_attrs(u8 *it)
{
    u32 i;
    EfAttr *t;
    if (!F32(it, 4))
        return;
    t = (EfAttr *)((EfObj *)F32(it, 4))->attrs;
    for (i = 0; i < (u32)((EfObj *)F32(it, 4))->npolys; i++, t++) {
        t->sort |= 4;
        t->col = 0x4100;
        t->atr = 0x14A0;
        t->dir = ef_variant == 3 ? 2 : 34;
    }
}

/* fx_item_attrs on each of a model's items (7 blocks; the build names each block's own callback at that call; not
 * called in block 1) */
LIB(E01, 0x0604C00C) void fx_model_attrs(u8 *m)
{
    if (m)
        x014_model_items(m, (u32)fx_item_attrs);
}

/* a colour ramp (blocks 1, 3, 19, 26; for ef_ramps_fn; not called in block 1): fx_ramp_fire's twin in other code,
 * even k blue and green k, red 3k/2 (at most 31); odd k blue k/4, green k/2, red k */
LIB(E01, 0x0604C054) s32 fx_ramp_fire2(s32 k)
{
    s32 r;
    if ((k & 1) > 0)
        return (k / 4 & 31) << 10 | (k / 2 & 31) << 5 | (k & 31) | 0x8000;
    r = k * 3 / 2;
    if (r > 31)
        r = 31;
    return (k & 31) << 10 | (k & 31) << 5 | (r & 31) | 0x8000;
}

/* the effect's end (stub 2; blocks 1, 60): the far side's model's data back in place (ef_far_back), ef_end_fade */
LIB(E01, 0x0604CC88) s32 fx_end_far_back(void)
{
    ef_far_back();
    ef_end_fade();
    return 0;
}

/* ---- written from block 50's copies (the specials' effect type 2): LIB(E50, addr), LIBSYM(E50, addr) */
LIBSYM(E50, 0x0604D4A0) extern u16 fx_grey_pal[32];             /* fx_pal_grey's colours (CRAM 0x180) */

/* 32 greys (blocks 18, 30, 50): black, then i in red, green and blue, to CRAM 0x180 */
LIB(E50, 0x0604B0AC) void fx_pal_grey(void)
{
    s32 i, c;
    fx_grey_pal[0] = 0;
    for (i = 1; i <= 31; i++) {
        c = i & 31;
        fx_grey_pal[i] = c << 10 | c << 5 | c | 0x8000;
    }
    s1st_cram_queue((u32)fx_grey_pal, 0x180, 32);
}

/* ---- written from block 7's copies (the specials' effect type 6): LIB(E07, addr), LIBSYM(E07, addr) (the library's
 * names again at block 7's addresses) */
LIBSYM(E07, 0x0604A1A4) extern void ef_end_fade2(void);
LIBSYM(E07, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E07, 0x0604B3E0) extern void fx_pal_hook3(void);        /* the block's own colours (block 7: e07_pal_init) */
LIBSYM(E07, 0x0604C43C) extern s32 ef_variant;
LIBSYM(E07, 0x0604C51C) extern s32 fx_shade_n;                 /* fx_tex_shade's textures kept (at most 100) */
LIBSYM(E07, 0x0604CA50) extern u16 fx_shade_col[100];          /* their colours */
LIBSYM(E07, 0x0604CB18) extern u16 fx_shade_tex[100];          /* and handles */
LIBSYM(E07, 0x0604CBE0) extern s32 fx_shade_arg;               /* fx_model_shade's second argument (not read) */
LIBSYM(E07, 0x0604CBE8) extern u16 fx_pal128[128];             /* colours: [0-31] CRAM 0x180 (block 7: e07_pal_init),
                                                                 * [32-63] 0x1A0, or all 128 */
LIBSYM(E07, 0x0604CD74) extern s32 fx_ring2_tex;               /* the standing ring's texture handle */
LIBSYM(E07, 0x0604CD78) extern s32 fx_streak_tex;              /* the streak's */
LIBSYM(E07, 0x0604CDA0) extern s32 fx_ring2_pts[64][3];        /* 32 x 2 points */
LIBSYM(E07, 0x0604D260) extern EfAttr fx_ring2_attr[32];
LIBSYM(E07, 0x0604D3E0) extern EfAttr fx_streak_attr[8];
LIBSYM(E07, 0x0604D4B0) extern EfObj fx_ring2_obj;
LIBSYM(E07, 0x0604D580) extern s32 fx_streak_pts[18][3];       /* 9 x 2 points */
LIBSYM(E07, 0x0604D7E0) extern EfPoly fx_ring2_poly[32];
LIBSYM(E07, 0x0604DA60) extern EfPoly fx_streak_poly[8];
LIBSYM(E07, 0x0604DB00) extern EfObj fx_streak_obj;

/* a colour's texture (blocks 7, 18; fx_item_shade's, not called in block 7): one per colour, kept (100; once full the
 * last entry is taken again); a new one is 32 x 32 (colour mode 1) and meant to shade the colour (its brightness
 * factor 0x16AB333 / (blue + 5 green + 3 red + 279), rows of sine bumps), but every texel is 0x89D5: the shaded
 * components are computed (the sgl_mulfx calls stay) and dropped */
LIB(E07, 0x0604B0AC) s32 fx_tex_shade(s32 col)
{
    u16 buf[1024];
    u32 c = (u16)col;
    s32 i, j, n, k, m, s, a, b, r, g, bl, h;
    u16 *p;
    n = fx_shade_n;
    for (i = 0; i < n; i++)
        if (fx_shade_col[i] == c)
            break;
    if (i != fx_shade_n)
        return fx_shade_tex[i];
    bl = (c >> 10) & 31;
    g = (c >> 5) & 31;
    r = c & 31;
    k = s1st_div(0x16AB333, bl + g * 5 + r * 3 + 0x117);
    p = buf;
    for (i = 0, a = 0, b = 0; i <= 31; i++, a += 0x2000, b += 0x400)
        for (j = 0; j <= 31; j++) {
            s = sgl_sin((s16)(b + j * 0x2000));
            m = sgl_mulfx(k, sgl_mulfx(sgl_sin((s16)a), s) / 8) + 0xE666;
            sgl_mulfx(m, r);
            sgl_mulfx(m, g);
            sgl_mulfx(m, bl);
            *p++ = 0x89D5;
        }
    h = ef_handle_new();
    s1st_tex_set(h, 32, 32, 1, (u32)buf, 16);
    n = fx_shade_n;
    fx_shade_col[n] = c;
    fx_shade_tex[n] = h;
    if (n <= 98)
        fx_shade_n = n + 1;
    return h;
}

/* a model item's object shaded (blocks 7, 18, 52; x014_model_items's callback, not called in block 7; block 52 names
 * its own colour texture function): each attribute not yet marked (sort | 4) gets its colour's texture
 * (fx_tex_shade), colour 0, 0x14AC, dir 2 */
LIB(E07, 0x0604B334) void fx_item_shade(u8 *it)
{
    u32 i;
    EfAttr *t;
    if (!F32(it, 4))
        return;
    t = (EfAttr *)((EfObj *)F32(it, 4))->attrs;
    for (i = 0; i < (u32)((EfObj *)F32(it, 4))->npolys; i++, t++) {
        if (t->sort & 4)
            continue;
        t->sort |= 4;
        t->tex = fx_tex_shade(t->col);
        t->col = 0;
        t->atr = 0x14AC;
        t->dir = 2;
    }
}

/* fx_item_shade on each of a model's items, v kept (blocks 7, 18, 52; not called in block 7) */
LIB(E07, 0x0604B3BC) void fx_model_shade(u8 *m, s32 v)
{
    if (m) {
        fx_shade_arg = v;
        x014_model_items(m, (u32)fx_item_shade);
    }
}

/* the standing ring (blocks 7, 18): the block's colours (fx_pal_hook3), a texture of colours from 0x80 (variants 6
 * and 8: 32 x 32, row i 4i on: j - 128 up to j 19, then -108 - (20j - 400) / 11; others 32 x 1, row 0: e50's ramp),
 * 32 quads round the ring (2i, 2i + 1 and the next pair, the last back to the first) with it, order 70; the points
 * at radius 20 and 30 (variant 7: 21) every 0x800, upright (x, y) */
LIB(E07, 0x0604B44C) void fx_ring2_init(void)
{
    s8 t[32][32], row[32];
    s32 i, j, a, r, v, w, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_hook3();
    v = ef_variant;
    if (v == 6 || v == 8) {
        for (i = 0; i <= 31; i++)
            for (j = 0; j <= 31; j++)
                t[i][j] = j > 19 ? i * 4 - (j * 20 - 400) / 11 - 108 : i * 4 + j - 128;
        fx_ring2_tex = h = ef_handle_new();
        s1st_tex_set(h, 32, 32, 2, (u32)t, 16);
    } else {
        for (j = 0; j <= 31; j++)
            row[j] = j > 19 ? -108 - (j * 20 - 400) / 11 : j - 128;
        fx_ring2_tex = h = ef_handle_new();
        s1st_tex_set(h, 32, 1, 2, (u32)row, 16);
    }
    for (i = 0, q = fx_ring2_poly; i <= 31; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        w = (v + 2) % 64;
        q->v[2] = w + 1;
        q->v[3] = w;
    }
    o = &fx_ring2_obj;
    o->pts = (u32)fx_ring2_pts;
    o->npts = 64;
    o->polys = (u32)fx_ring2_poly;
    o->npolys = 32;
    o->attrs = (u32)fx_ring2_attr;
    for (i = 0, at = fx_ring2_attr; i <= 31; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = fx_ring2_tex;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, a = 0; i <= 31; i++, a += 0x800)
        for (j = 0; j <= 1; j++) {
            r = j * (ef_variant == 7 ? 0x10000 : 0xA0000) + 0x140000;
            fx_ring2_pts[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            fx_ring2_pts[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
            fx_ring2_pts[2 * i + j][2] = 0;
        }
}

/* the block's colours (blocks 7, 18): variants 6 and 8 128 round a circle of hues to CRAM 0x180 (red 16 (1 + cos of
 * i/32 turn), green and blue 16 (1 + cos, sin of i/64 turn), each 0-31; black left 0), others a cyan ramp to 0x1A0
 * (black, then blue and green i, red i/2) */
LIB(E07, 0x0604B6DC) void fx_pal_rainbow(void)
{
    s32 i, a, r, g, b, c;
    s16 t;
    u16 *p = fx_pal128;
    if (ef_variant == 6 || ef_variant == 8) {
        for (i = 0, a = 0; i <= 127; i++, a += 0x800) {
            r = sgl_mulfx(16, sgl_cos((s16)a) + 0x10000);
            t = (s16)(i << 10);
            g = sgl_mulfx(16, sgl_cos(t) + 0x10000);
            b = sgl_mulfx(16, sgl_sin(t) + 0x10000);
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
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            p[i] = c;
        }
        s1st_cram_queue((u32)p, 0x180, 128);
        return;
    }
    p += 32;
    p[0] = 0;
    for (i = 1; i <= 31; i++) {
        c = i & 31;
        p[i] = c << 10 | c << 5 | ((i / 2) & 31) | 0x8000;
    }
    s1st_cram_queue((u32)p, 0x1A0, 32);
}

/* the streak (blocks 7, 18; made but not drawn in block 7): the colours (fx_pal_rainbow), an 8 x 1 texture (colour
 * 0xB0 - 4 |i - 4|: the cyan ramp's), 8 quads along x (the points 5 i (i + 1) out, 1 above and below: 360 long, 2
 * high), order 71 */
LIB(E07, 0x0604B828) void fx_streak_init(void)
{
    s8 t[8];
    s32 i, j, d, h, v;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_rainbow();
    for (i = 0; i <= 7; i++) {
        d = i - 4 >= 0 ? i - 4 : 4 - i;
        t[i] = -65 - d * 15 / 4;                /* (overwritten at once) */
        t[i] = -80 - d * 4;
    }
    fx_streak_tex = h = ef_handle_new();
    s1st_tex_set(h, 8, 1, 2, (u32)t, 16);
    for (i = 0, q = fx_streak_poly; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = &fx_streak_obj;
    o->pts = (u32)fx_streak_pts;
    o->npts = 18;
    o->polys = (u32)fx_streak_poly;
    o->npolys = 8;
    o->attrs = (u32)fx_streak_attr;
    for (i = 0, at = fx_streak_attr; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = fx_streak_tex;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 1; j++) {
            fx_streak_pts[2 * i + j][0] = i * (i + 1) * 5 << 16;
            fx_streak_pts[2 * i + j][1] = j * 0x20000 - 0x10000;
            fx_streak_pts[2 * i + j][2] = 0;
        }
}

/* the effect's end (stub 2; blocks 7, 53): 30 frames, ef_end_fade2; 0 */
LIB(E07, 0x0604C390) s32 fx_end_wait30(void)
{
    s1st_frame_wait(30);
    ef_end_fade2();
    return 0;
}

/* ---- written from block 51's copies (the specials' effect type 23): LIB(E51, addr), LIBSYM(E51, addr) (the
 * library's names again at block 51's addresses) */
LIBSYM(E51, 0x0604B508) extern void ef_attr_flat2(u8 *p);       /* (block 51's second copy of ef_attr_flat) */
LIBSYM(E51, 0x0604C3F4) extern u16 fx_ramp_tbl[32];             /* a ramp of 32 colours (the block's data) */
LIBSYM(E51, 0x0604C9F4) extern u16 fx_ramp_near[32];            /* fx_ramps_near's ramp */

/* a colour ramp from a table (for ef_ramps_fn; blocks 51, 63): colour k of fx_ramp_tbl */
LIB(E51, 0x0604B4F8) s32 fx_ramp_table(s32 k)
{
    return fx_ramp_tbl[k];
}

/* ef_ramps_fn for the near side (blocks 51, 68): colour ramps 16-31 set to a ramp of 32 made by fn(k) (none: left as
 * it is), the near side's items made flat */
LIB(E51, 0x0604B518) void fx_ramps_near(s32 (*fn)(s32))
{
    s32 k;
    for (k = 16; k <= 31; k++)
        x014_ramp_set(k, fx_ramp_near);
    if (fn)
        for (k = 0; k <= 31; k++)
            fx_ramp_near[k] = fn(k);
    x014_model_items(EF_SIDE0, (u32)ef_attr_flat2);
}

/* ---- written from block 3's copies (the specials' effect type 8): LIB(E03, addr), LIBSYM(E03, addr) (the library's
 * names again at block 3's addresses) */
LIBSYM(E03, 0x0604A1A4) extern void ef_end_fade2(void);
LIBSYM(E03, 0x0604D108) extern u16 fx_skin3_a[8];              /* texture A's handle, [1] its top 120 rows, [2-5]
                                                                 * four strips of 31 rows */
LIBSYM(E03, 0x0604D118) extern u16 fx_skin3_b[8];              /* texture B's (the same) */
LIBSYM(E03, 0x0604D128) extern u16 fx_ember_pal[128];          /* fx_pal_ember's colours (CRAM 0x100) */
LIBSYM(E03, 0x0604D428) extern s16 fx_flick3[1024][2];         /* a DSP job's 1024 entries */
LIBSYM(E03, 0x0604E428) extern s16 fx_flick3_b[1024][2];       /* (a second table, set once) */

/* an object's quads given the effect's textures (blocks 3, 26; fx_obj_skin's kin, fx_tree_frost's callback in block 3,
 * where nothing calls that): each quad's points through the matrix (sgl_transform_point), its corners turned so that
 * the two lowest on the screen come first; a quad whose first and last points lie over 5.0 apart in height gets the
 * textures' 120-row part, else one of the four strips by its first point's height (|y| / 0.125, cycling); A for even
 * quads, B for odd; the other attributes left as they are */
LIB(E03, 0x0604B0AC) void fx_obj_skin3(EfObj *o)
{
    s32 tp[4][3], k, hi, hi2, y1, y2, y, d, *p;
    s16 sv[4];
    u32 n;
    u8 *pts = (u8 *)o->pts;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
    for (n = 0; n < (u32)o->npolys; n++, q++, t++) {
        for (k = 0; k <= 3; k++) {
            sv[k] = q->v[k];
            p = (s32 *)(pts + sv[k] * 12);
            sgl_transform_point(p[0], p[1], p[2], tp[k]);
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
        /* (the original first tests the pair 0, 1, left as it is) */
        if ((hi == 1 && hi2 == 2) || (hi == 2 && hi2 == 1)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 1) & 3];
        } else if ((hi == 2 && hi2 == 3) || (hi == 3 && hi2 == 2)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 2) & 3];
        } else if ((hi == 3 && hi2 == 0) || (hi == 0 && hi2 == 3)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 3) & 3];
        }
        y = F32(pts, (u16)q->v[0] * 12 + 4);
        d = y - F32(pts, (u16)q->v[3] * 12 + 4);
        if (d < 0)
            d = F32(pts, (u16)q->v[3] * 12 + 4) - y;
        if (d > 0x4FFFF) {
            t->tex = n & 1 ? fx_skin3_b[1] : fx_skin3_a[1];
            continue;
        }
        if (y < 0)
            y = -y;
        k = y / 8192 % 4;
        t->tex = n & 1 ? fx_skin3_b[2 + k] : fx_skin3_a[2 + k];
    }
}

/* a model item's object given the effect's attributes (blocks 3, 26; x014_model_items's callback; not called in block
 * 3): sort | 4, 0x4100, 0x14A0, flipped vertically (fx_item_attrs without its variant 3) */
LIB(E03, 0x0604B3C0) void fx_item_attrs2(u8 *it)
{
    u32 i;
    EfAttr *t;
    if (!F32(it, 4))
        return;
    t = (EfAttr *)((EfObj *)F32(it, 4))->attrs;
    for (i = 0; i < (u32)((EfObj *)F32(it, 4))->npolys; i++, t++) {
        t->sort |= 4;
        t->col = 0x4100;
        t->atr = 0x14A0;
        t->dir = 34;
    }
}

/* 128 colours to CRAM 0x100 (blocks 3, 26, 46): red i/4 + i%2 + 8 (at most 31), green (i - 32)/2 (0-31), blue
 * |i%32 - 16| (red/4 where 4 x that is not below red; 31 at i = 80, 90, 100, 110); each x 3/4; with map instead the
 * table made a map, i (1 for 0) in both bytes, and nothing sent (block 3 calls it only so) */
LIB(E03, 0x0604B498) __attribute__((optimize("no-bit-tests"))) void fx_pal_ember(s32 map)  /* (no bit mask for the
                                                                 * four ==: it needs libgcc's variable shift) */
{
    s32 i, j, r, g, b;
    u16 *p;
    if (map) {
        for (i = 0; i <= 127; i++) {
            j = i ? i : 1;
            fx_ember_pal[i] = j << 8 | j;
        }
        return;
    }
    for (j = 0, p = fx_ember_pal; j <= 0; j++, p += 128)
        for (i = 0; i <= 127; i++) {
            g = (i - 32) / 2;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            r = i / 4 + i % 2 + 8;
            if (r > 31)
                r = 31;
            b = i % 32 - 16;
            if (b < 0)
                b = 16 - i % 32;
            if (b * 4 >= r)
                b = r / 4;
            if (i == 100 || i == 110 || i == 90 || i == 80)
                b = 31;
            p[i] = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (r * 3 / 4 & 31) | 0x8000;
        }
    s1st_cram_queue((u32)fx_ember_pal, 0x100, 0x80);
}

/* a DSP job's callback (blocks 3, 26, 37; fx_dsp_flicker's kin): the first call sets the 1024 entries ({3i, 0}) and the
 * second table ({255, 1024}, the last 64 {250, 16}, the first 32 200 in the first word); every later call twice: two
 * neighbouring entries from 0x3C0 on (random, even) a random second word (0-31) << 6 + 0xD80, then two more a random
 * first word */
LIB(E03, 0x0604B87C) void fx_dsp_flicker3(u32 rec, s32 n)
{
    s32 i, p;
    if (!n) {
        for (i = 0; i <= 0x3FF; i++) {
            fx_flick3[i & 0x3FF][0] = 3 * i;
            fx_flick3[i & 0x3FF][1] = 0;
        }
        for (i = 0; i <= 0x3FF; i++) {
            fx_flick3_b[i][0] = 0xFF;
            fx_flick3_b[i][1] = 0x400;
            if (i > 0x3BF) {
                fx_flick3_b[i][0] = 0xFA;
                fx_flick3_b[i][1] = 16;
            }
            if (i <= 31)
                fx_flick3_b[i][0] = 0xC8;
        }
        return;
    }
    for (i = 0; i <= 1; i++) {
        p = (sgl_rand16() & 30) + 0x3C0;
        fx_flick3[p & 0x3FF][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        fx_flick3[(p + 1) & 0x3FF][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        p = (sgl_rand16() & 30) + 0x3C0;
        fx_flick3[p & 0x3FF][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
        fx_flick3[(p + 1) & 0x3FF][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
    }
}

/* the near side's point (blocks 3, 4, 49): (0, 0, 0) without a model or with its +0x105 clear; else its part 17, 32, 48
 * or 0x81's point, the first it has; else part 9's, put at the model's height - its +0x84 - 13.0; else the model's
 * position + (+116, -(+0x84) - 13.0, +124); with part 9 or the position 10.0 further in z */
LIB(E03, 0x0604BCF8) void fx_near_point(s32 *out)
{
    u8 **side = (u8 **)X014_VAR(95), *m = *side;
    if (!m || !F8(m, 0x105)) {
        out[2] = out[1] = out[0] = 0;
        return;
    }
    if (x014_part_count(m, 17)) {
        x014_model_pt(*side, 17, out);
        return;
    }
    if (x014_part_count(*side, 32)) {
        x014_model_pt(*side, 32, out);
        return;
    }
    if (x014_part_count(*side, 48)) {
        x014_model_pt(*side, 48, out);
        return;
    }
    if (x014_part_count(*side, 0x81)) {
        x014_model_pt(*side, 0x81, out);
        return;
    }
    if (x014_part_count(*side, 9)) {
        x014_model_pt(*side, 9, out);
    } else {
        out[0] = F32(*side, 32) + F32(*side, 116);
        out[2] = F32(*side, 40) + F32(*side, 124);
    }
    m = *side;
    out[1] = F32(m, 36) - F32(m, 0x84) - 0xD0000;
    out[2] += 0xA0000;
}

/* the effect's end (stub 2; blocks 3, 36): 15 frames, ef_end_fade2; 0 */
LIB(E03, 0x0604C940) s32 fx_end_wait15(void)
{
    s1st_frame_wait(15);
    ef_end_fade2();
    return 0;
}

/* ---- written from block 29's copies (the specials' effect type 27): LIB(E29, addr), LIBSYM(E29, addr) (the
 * library's names again at block 29's addresses) */
LIBSYM(E29, 0x06049E6C) extern s32 ef_dsp_new(s32 kind, u32 params, u32 cb, s32 period);
LIBSYM(E29, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E29, 0x0604A910) extern void ef_tex_part(s32 dst, s32 src, s32 a, s32 h, s32 b);
LIBSYM(E29, 0x0604C8B8) extern s32 ef_variant;
LIBSYM(E29, 0x0604CA00) extern s32 fx_strip_job5[15];          /* the strips' texture's DSP job (34; +48 VDP1) */
LIBSYM(E29, 0x0604CA3C) extern s32 fx_strip_k5[4];             /* 4 factors (16.16) */
LIBSYM(E29, 0x0604DAA0) extern u16 fx_glow_pal[128];           /* fx_pal_glow's colours (CRAM 0x100) */
LIBSYM(E29, 0x0604DBA0) extern s16 fx_strip_tbl5[16][2];       /* 4 rows of the factors x (0x2000 - 0x7D0 row) */
LIBSYM(E29, 0x0604DBE0) extern u16 fx_grey_pal2[32];           /* fx_pal_grey2's colours (CRAM 0x180) */
LIBSYM(E29, 0x0604DC20) extern u16 fx_yellow_pal[32];          /* fx_pal_yellow's colours (CRAM 0x1A0) */
LIBSYM(E29, 0x0604DC60) extern u16 fx_fire_pal[128];           /* fx_pal_fire's colours (CRAM 0x180) */
LIBSYM(E29, 0x0604DD60) extern s16 fx_flick4[1024][2];         /* a DSP job's 1024 entries */
LIBSYM(E29, 0x0604ED60) extern s16 fx_flick4_b[1024][2];       /* (a second table, set once) */
LIBSYM(E29, 0x06050560) extern EfAttr fx_strip_attr5[8];       /* attributes with the strips' handles */
LIBSYM(E29, 0x060505E0) extern u16 fx_glow_map[128];           /* fx_pal_glow's map: i in both bytes, 0 for black */
LIBSYM(E29, 0x060506E0) extern u16 fx_fire_map[128];           /* fx_pal_fire's map */
LIBSYM(E29, 0x06050BE0) extern s16 fx_strip_tex5;              /* the strips' texture handle (16 x 32) */

/* 128 colours to CRAM 0x100 and their map (blocks 29, 34, 49, 53): k = |i - 64| (at most 63), g = k/8 (from 48 on 6 +
 * 3(k - 48)/2), h = k/2; the first 64 blue and red h, green g; the others by the variant (1 the same; 2 blue and red
 * g, green h; 3 blue and green g, red h; others blue and green h, red g); the map i in both bytes, 0 for black */
LIB(E29, 0x0604B540) void fx_pal_glow(void)
{
    s32 i, k, g, h, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        h = k / 2;
        if (i <= 63 || ef_variant == 1)
            c = (h & 31) << 10 | (g & 31) << 5 | (h & 31);
        else if (ef_variant == 2)
            c = (g & 31) << 10 | (h & 31) << 5 | (g & 31);
        else if (ef_variant == 3)
            c = (g & 31) << 10 | (g & 31) << 5 | (h & 31);
        else
            c = (h & 31) << 10 | (h & 31) << 5 | (g & 31);
        c |= 0x8000;
        fx_glow_pal[i] = c;
        fx_glow_map[i] = c == 0x8000 ? 0 : i << 8 | i;
    }
    s1st_cram_queue((u32)fx_glow_pal, 0x100, 0x80);
}

/* the strips' set-up (blocks 29, 34; fx_strips_init4's kin): 4 x 4 factors x (0x2000 - 0x7D0 row) into a table, the
 * colours (fx_pal_glow), the strips' texture (16 x 32, its handle kept) and its DSP job (ticked once), 8 handles of
 * 4-row strips of it into the attributes */
LIB(E29, 0x0604B718) void fx_strips_init5(void)
{
    s32 i, j, a, k;
    for (i = 0, a = 0; i <= 3; i++, a += 0x7D0)
        for (j = 0; j <= 3; j++)
            fx_strip_tbl5[i * 4 + j][0] = sgl_mulfx(0x2000 - a, fx_strip_k5[j]);
    fx_pal_glow();
    fx_strip_tex5 = ef_handle_new();
    F32(fx_strip_job5, 48) = s1st_tex_set(fx_strip_tex5, 16, 32, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, (u32)fx_strip_job5, 0, 0));
    for (i = 0; i <= 7; i++) {
        k = ef_handle_new();
        ef_tex_part(k, fx_strip_tex5, i * 4, 4, 2);
        fx_strip_attr5[i].tex = k;
    }
}

/* 32 greys (blocks 29, 31, 34, 39, 52; fx_pal_grey's twin): black, then i in red, green and blue, to CRAM 0x180 */
LIB(E29, 0x0604B818) void fx_pal_grey2(void)
{
    s32 i, c;
    fx_grey_pal2[0] = 0;
    for (i = 1; i <= 31; i++) {
        c = i & 31;
        fx_grey_pal2[i] = c << 10 | c << 5 | c | 0x8000;
    }
    s1st_cram_queue((u32)fx_grey_pal2, 0x180, 32);
}

/* 32 colours to CRAM 0x1A0 (blocks 29, 31, 34, 39): black, then red 31, green i, blue 2i - 32 (0-31) */
LIB(E29, 0x0604BA5C) void fx_pal_yellow(void)
{
    s32 i, b;
    fx_yellow_pal[0] = 0;
    for (i = 1; i <= 31; i++) {
        b = i * 2 - 32;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        fx_yellow_pal[i] = (b & 31) << 10 | (i & 31) << 5 | 0x801F;
    }
    s1st_cram_queue((u32)fx_yellow_pal, 0x1A0, 32);
}

/* 128 colours to CRAM 0x180 (blocks 29, 34): blue i - 96 (from 97), green 2i - 192, red (3i - 225)/2, each 0-31, black
 * 0; with map instead their indices into the map: (i + 0x7F) << 8 | i + 0x80 (0x8080 for 0), 0 for black */
LIB(E29, 0x0604BC70) void fx_pal_fire(s32 map)
{
    s32 i, r, g, b, c;
    if (!map) {
        for (i = 0; i <= 127; i++) {
            b = i > 96 ? i - 96 : 0;
            g = i * 2 - 192;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            r = (i * 3 - 225) / 2;
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            fx_fire_pal[i] = c;
        }
        s1st_cram_queue((u32)fx_fire_pal, 0x180, 0x80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        if (!fx_fire_pal[i])
            fx_fire_map[i] = 0;
        else if (i)
            fx_fire_map[i] = (i + 0x7F) << 8 | (i + 0x80);
        else
            fx_fire_map[i] = (i + 0x80) << 8 | (i + 0x80);
    }
}

/* a DSP job's callback (10 blocks: 27, 29, 31, 34, 39, 47, 59, 62, 65, 68; fx_dsp_flicker3 with 4i): the first call sets
 * the 1024 entries ({4i, 0}) and the second table ({255, 1024}, the last 64 {250, 16}, the first 32 200 in the first
 * word); every later call twice: two neighbouring entries from 0x3C0 on (random, even) a random second word (0-31) << 6
 * + 0xD80, then two more a random first word */
LIB(E29, 0x0604BD5C) void fx_dsp_flicker4(u32 rec, s32 n)
{
    s32 i, p;
    if (!n) {
        for (i = 0; i <= 0x3FF; i++) {
            fx_flick4[i & 0x3FF][0] = 4 * i;
            fx_flick4[i & 0x3FF][1] = 0;
        }
        for (i = 0; i <= 0x3FF; i++) {
            fx_flick4_b[i][0] = 0xFF;
            fx_flick4_b[i][1] = 0x400;
            if (i > 0x3BF) {
                fx_flick4_b[i][0] = 0xFA;
                fx_flick4_b[i][1] = 16;
            }
            if (i <= 31)
                fx_flick4_b[i][0] = 0xC8;
        }
        return;
    }
    for (i = 0; i <= 1; i++) {
        p = (sgl_rand16() & 30) + 0x3C0;
        fx_flick4[p & 0x3FF][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        fx_flick4[(p + 1) & 0x3FF][1] = ((sgl_rand16() & 31) << 6) + 0xD80;
        p = (sgl_rand16() & 30) + 0x3C0;
        fx_flick4[p & 0x3FF][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
        fx_flick4[(p + 1) & 0x3FF][0] = ((sgl_rand16() & 31) << 6) + 0xD80;
    }
}

/* ---- written from block 4's copies (the specials' effect type 14): LIB(E04, addr), LIBSYM(E04, addr) */
LIBSYM(E04, 0x0604B0D8) extern void fx_pal_hook4(void);        /* the block's own colours (block 4: e04_pal32) */
LIBSYM(E04, 0x0604B1C4) extern void fx_tex_hook4(void);        /* and textures (block 4: e04_glow_tex) */
LIBSYM(E04, 0x0604C8D4) extern s32 fx_chain_t;                 /* fx_chain_step's frames x 3 */
LIBSYM(E04, 0x0604CFF4) extern u16 fx_chain_tex[8];            /* the chain's textures (two quads each) */
LIBSYM(E04, 0x0604D004) extern u16 fx_dglow_cols[128];         /* fx_dsp_glow's colours (a DSP job's table) */
LIBSYM(E04, 0x0604D104) extern s16 fx_dglow_a[16][2];          /* and its two 16-entry tables */
LIBSYM(E04, 0x0604D144) extern s16 fx_dglow_b[16][2];
LIBSYM(E04, 0x0604FB20) extern EfPoly fx_chain_poly[16];
LIBSYM(E04, 0x0604FCB0) extern EfObj fx_chain_obj;             /* the chain: 16 quads */
LIBSYM(E04, 0x0604FCD0) extern EfAttr fx_chain_attr[16];
LIBSYM(E04, 0x0604FE30) extern s32 fx_chain_pts[64][3];
LIBSYM(E04, 0x06050130) extern s32 fx_chain_vel[18][3];        /* its 18 links' speeds */
LIBSYM(E04, 0x06050560) extern s32 fx_chain_pos[18][3];        /* and positions */

/* the chain's set-up (blocks 4, 40): the block's textures and colours (its hooks), 16 quads (4i to 4i + 3) of its
 * points, order 70 for the first two, 68 the others, quads 2k and 2k + 1 texture k, 0x14A0, 0x4100, dir 2; its 18
 * links' positions and speeds 0 */
LIB(E04, 0x0604B290) void fx_chain_init(void)
{
    s32 i;
    EfPoly *q;
    EfAttr *a;
    EfObj *o = &fx_chain_obj;
    fx_tex_hook4();
    fx_pal_hook4();
    for (i = 0, q = fx_chain_poly; i <= 15; i++, q++) {
        q->v[0] = 4 * i;
        q->v[1] = 4 * i + 1;
        q->v[2] = 4 * i + 2;
        q->v[3] = 4 * i + 3;
    }
    o->pts = (u32)fx_chain_pts;
    o->npts = 64;
    o->polys = (u32)fx_chain_poly;
    o->npolys = 16;
    o->attrs = (u32)fx_chain_attr;
    for (i = 0, a = fx_chain_attr; i <= 15; i++, a++) {
        a->flag = 1;
        a->sort = i / 2 ? 68 : 70;
        a->tex = fx_chain_tex[i / 2];
        a->atr = 0x14A0;
        a->col = 0x4100;
        a->gou = 0;
        a->dir = 2;
    }
    for (i = 0; i <= 17; i++) {
        fx_chain_pos[i][0] = fx_chain_pos[i][1] = fx_chain_pos[i][2] = 0;
        fx_chain_vel[i][0] = fx_chain_vel[i][1] = fx_chain_vel[i][2] = 0;
    }
}

/* the chain's step (blocks 4, 40; block 4 never calls it): links 0 and 1 on Lissajous paths 100.0 out (x sin of 0x280
 * t, z the same, y cos of 0x200 t; link 1 a step on); each other link moved by its speed, its speed then 0.82 of itself
 * + 0.8 of the way to the link two before; each link's 8 x 8 square (in x, y) into the points, the last link first */
LIB(E04, 0x0604B3A0) void fx_chain_step(void)
{
    s32 i, k, t, a0, a1, a2, *p, *v, *q;
    for (i = 0, a0 = a1 = a2 = 0; i <= 1; i++, a0 += 0x3000, a1 += 0x1000, a2 += 0x2000) {
        fx_chain_pos[i][0] = sgl_mulfx(sgl_sin((s16)(fx_chain_t * 0x280 + a0)), 0x640000);
        fx_chain_pos[i][1] = sgl_mulfx(sgl_cos((s16)((fx_chain_t << 9) + a2)), 0x640000);
        fx_chain_pos[i][2] = sgl_mulfx(sgl_sin((s16)(fx_chain_t * 0x280 + a1)), 0x640000);
    }
    fx_chain_t += 3;
    for (i = 2; i <= 17; i++) {
        p = fx_chain_pos[i];
        v = fx_chain_vel[i];
        q = fx_chain_pos[i - 2];
        p[0] += v[0];
        p[1] += v[1];
        p[2] += v[2];
        t = sgl_mulfx(v[0], 0xD1EB);
        v[0] = sgl_mulfx(q[0] - p[0], 0xCCCC) + t;
        t = sgl_mulfx(v[1], 0xD1EB);
        v[1] = sgl_mulfx(q[1] - p[1], 0xCCCC) + t;
        t = sgl_mulfx(v[2], 0xD1EB);
        v[2] = sgl_mulfx(q[2] - p[2], 0xCCCC) + t;
        k = 4 * (17 - i);
        fx_chain_pts[k][0] = p[0] - 0x40000;
        fx_chain_pts[k][1] = p[1] - 0x40000;
        fx_chain_pts[k][2] = p[2];
        fx_chain_pts[k + 1][0] = p[0] + 0x40000;
        fx_chain_pts[k + 1][1] = p[1] - 0x40000;
        fx_chain_pts[k + 1][2] = p[2];
        fx_chain_pts[k + 2][0] = p[0] + 0x40000;
        fx_chain_pts[k + 2][1] = p[1] + 0x40000;
        fx_chain_pts[k + 2][2] = p[2];
        fx_chain_pts[k + 3][0] = p[0] - 0x40000;
        fx_chain_pts[k + 3][1] = p[1] + 0x40000;
        fx_chain_pts[k + 3][2] = p[2];
    }
}

/* a DSP job's callback (blocks 4, 40; in block 4 only e04_dglow_init, never called, sets it): the first call sets 128
 * colours (k = |i - 64| at most 63, f = k/8, from 48 on 6 + 3(k - 48)/2; the first 64 blue and green k/2, red f, the
 * others blue and red k/2, green f) and the two tables (a 0; b by i % 4: 2 {0x100, 64}, 1 {0x80, 0x200}, else {16,
 * 0x400}); every later call table a's third entry's second word sin(n x 0x800) x 0xC80 */
LIB(E04, 0x0604B5B4) void fx_dsp_glow(u32 rec, s32 n)
{
    s32 i, k, f, h, c;
    if (n) {
        fx_dglow_a[2][1] = sgl_mulfx(sgl_sin((s16)(n << 11)), 0xC80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        f = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        h = k / 2;
        if (i > 63)
            c = (h & 31) << 10 | (f & 31) << 5 | (h & 31);
        else
            c = (h & 31) << 10 | (h & 31) << 5 | (f & 31);
        fx_dglow_cols[i] = c | 0x8000;
    }
    for (i = 0; i <= 15; i++) {
        fx_dglow_a[i][0] = fx_dglow_a[i][1] = 0;
        k = i % 4;
        if (k == 2) {
            fx_dglow_b[i][0] = 0x100;
            fx_dglow_b[i][1] = 64;
        } else if (k == 1) {
            fx_dglow_b[i][0] = 0x80;
            fx_dglow_b[i][1] = 0x200;
        } else {
            fx_dglow_b[i][0] = 16;
            fx_dglow_b[i][1] = 0x400;
        }
    }
}

/* ---- written from block 44's copies (the specials' effect type 0): LIB(E44, addr), LIBSYM(E44, addr) (the library's
 * names again at block 44's addresses). Blocks 10, 44, 60 and 63 share a background in four colour modes (fx_bg_mode
 * 1-4; block 44's Force Edge sets 3): a VDP2 plane (one of SGL's table bytes at 0x060FFDB8, 5, at 0 while it shows,
 * but in mode 4) whose 512 x 8 byte bitmap of 0-127-0 ramps scrolls through the line table at 0x060B5000, waving
 * across and in depth; a fan of 32 sprite wedges round the screen's middle in a 256 x 1 ramp texture; their 128
 * colours each (CRAM 0x200, 0x500) by the mode, the fan's cycling in modes 3 and 4. Block 55 has fx_bg_tex only. */
LIBSYM(E44, 0x06049B6C) extern void ef_zoom_to(s32 deg);
LIBSYM(E44, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E44, 0x0604AAD4) extern void ef_fit_both(void);
LIBSYM(E44, 0x0604AAF0) extern void ef_cam_ease(s32 t, s32 lo, s32 step);
LIBSYM(E44, 0x0604AE78) extern s32 ef_angle_xz(s32 *a, s32 *b);
LIBSYM(E44, 0x0604D004) extern s16 fx_bg_mode;                 /* the colour mode (fx_bg_begin's) */
LIBSYM(E44, 0x0604D008) extern s32 fx_bg_t;                    /* fx_bg_scroll's calls */
LIBSYM(E44, 0x0604D00C) extern u8 fx_bg_fan_on;                /* the fan is drawn (the block sets it) */
LIBSYM(E44, 0x0604D010) extern s32 fx_bg_cyc;                  /* the fan colours' cycle position (modes 3, 4) */
LIBSYM(E44, 0x0604D014) extern s32 fx_bg_cam_t;                /* fx_bg_cam's calls */
LIBSYM(E44, 0x0604D018) extern s16 fx_bg_yaw;                  /* its heading */
LIBSYM(E44, 0x0604D01A) extern u8 fx_bg_yaw_set;               /* the heading taken from the camera */
LIBSYM(E44, 0x0604F724) extern u16 fx_bg_fan_pal[128];         /* the fan's colours (CRAM 0x200) */
LIBSYM(E44, 0x0604F824) extern u16 fx_bg_spr[5];               /* its sprite record: texture, 0x14A0, 0x4200, 0, 2 */
LIBSYM(E44, 0x0604F834) extern u16 fx_bg_pal[128];             /* the plane's colours (CRAM 0x500) */
LIBSYM(E44, 0x0604F934) extern u16 fx_bg_fan_tex;              /* the fan's texture handle (256 x 1) */

#define FX_CL31(x)          ((x) < 0 ? 0 : (x) > 31 ? 31 : (x))

/* the fan's 128 colours (CRAM 0x200), colour i from k = (t + i) & 127: mode 1 red k - 64, green k - 80, blue k - 96
 * (0 to 31 each); mode 2 red and blue swapped; mode 3 red 12 (cos(k x 0x400) + 1), green the same of k x 0x800, blue 12
 * (sin(k x 0xC00) + 1); else red and blue twice a 0-31-0 triangle of period 64 (at most 31), green 20 lower */
LIB(E44, 0x0604C308) void fx_bg_fan_cols(s32 t)
{
    s32 i, k, r, g, b, m;
    for (i = 0; i <= 127; i++) {
        k = (t + i) & 127;
        m = fx_bg_mode;
        if (m == 1) {
            r = FX_CL31(k - 64);
            g = FX_CL31(k - 80);
            b = FX_CL31(k - 96);
        } else if (m == 2) {
            r = FX_CL31(k - 96);
            g = FX_CL31(k - 80);
            b = FX_CL31(k - 64);
        } else if (m == 3) {
            r = sgl_mulfx(12, sgl_cos((s16)(k << 10)) + 0x10000);
            g = sgl_mulfx(12, sgl_cos((s16)(k << 11)) + 0x10000);
            b = sgl_mulfx(12, sgl_sin((s16)(k * 0xC00)) + 0x10000);
        } else {
            k = k > 95 ? 127 - k : k > 63 ? k - 64 : k > 31 ? 63 - k : k;
            r = b = FX_CL31(2 * k);
            g = FX_CL31(2 * (k - 10));
        }
        fx_bg_fan_pal[i] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
    s1st_cram_queue((u32)fx_bg_fan_pal, 0x200, 128);
}

/* the fan's colours (at position 0) and texture: 256 x 1 bytes, 0 to 127 and back, from a stack buffer */
LIB(E44, 0x0604C4D4) void fx_bg_tex(void)
{
    u8 buf[256], *p = buf, *q = buf + 256;
    s32 i, h;
    fx_bg_fan_cols(0);
    for (i = 0; p != q; i++) {
        *p++ = i;
        *--q = i;
    }
    h = ef_handle_new();
    fx_bg_fan_tex = h;
    s1st_tex_set((u16)h, 0x100, 1, 2, (u32)buf, 16);
}

/* the fan: 32 wedges (sprite quads: the screen's middle, a point, the one before, the middle) round the middle out to
 * 320 across and 160 up and down, at SGL_DEPTH less 1.0, in the ramp texture */
LIB(E44, 0x0604C538) void fx_bg_fan(void)
{
    s32 q[8], p[3], o[3], i, a;
    u16 *s = fx_bg_spr;
    s[0] = fx_bg_fan_tex;
    s[1] = 0x14A0;
    s[2] = 0x4200;
    s[3] = 0;
    s[4] = 2;
    q[0] = q[1] = q[6] = q[7] = 0;
    for (i = 0, a = 0; i <= 32; i++, a += 0x800) {
        s1st_15676();
        sgl_matrix_scale(0x20000, 0x10000, 0x10000);
        sgl_rot_z((s16)a);
        sgl_transform_point(0, -0xA00000, 0, p);
        s1st_15650();
        if (i) {
            q[2] = p[0];
            q[3] = p[1];
            q[4] = o[0];
            q[5] = o[1];
            s1st_05708(q, SGL_DEPTH - 0x10000, (u32)s);
        }
        o[0] = p[0];
        o[1] = p[1];
    }
}

/* the plane's 128 colours (CRAM 0x500), each of red, green, blue 3/4 of (i - its offset), 0 to 31: offsets 8, 24, 64
 * in mode 1 (orange), 64, 24, 8 in mode 2 (blue), 64, 16, 48 in mode 3 (green), else 16, 64, 16 (purple); then its
 * bitmap in VDP2's VRAM (0x25E60000): 8 rows of 512 bytes, each (x & 255) folded at 127 (0-127-0, twice) */
LIB(E44, 0x0604C628) __attribute__((optimize("no-tree-switch-conversion"))) void fx_bg_floor(void)  /* (the offsets
                                                                 * not a table in .rodata) */
{
    s32 i, k, r, a, b, c, m = fx_bg_mode;
    volatile u8 *v;
    if (m == 1) {
        a = 8; b = 24; c = 64;
    } else if (m == 2) {
        a = 64; b = 24; c = 8;
    } else if (m == 3) {
        a = 64; b = 16; c = 48;
    } else {
        a = 16; b = 64; c = 16;
    }
    for (i = 0; i <= 127; i++)
        fx_bg_pal[i] = (FX_CL31((i - c) * 3 / 4) & 31) << 10 | (FX_CL31((i - b) * 3 / 4) & 31) << 5
                       | (FX_CL31((i - a) * 3 / 4) & 31) | 0x8000;
    s1st_cram_queue((u32)fx_bg_pal, 0x500, 128);
    for (i = 0, v = (volatile u8 *)0x25E60000; i <= 0x1FF; i++, v++) {
        k = i & 255;
        if (k > 127)
            k = 255 - k;
        for (r = 0; r < 0x1000; r += 0x200)
            v[r] = k;
    }
}

/* the bitmap's 8 rows back from the row after them (0x25E61000) */
LIB(E44, 0x0604C948) void fx_bg_restore(void)
{
    s32 i, r;
    volatile u8 *v = (volatile u8 *)0x25E60000;
    for (i = 0; i <= 0x1FF; i++, v++)
        for (r = 0; r < 0x1000; r += 0x200)
            v[r] = v[0x1000];
}

/* the plane's line table (0x060B5000, 240 rows {x, y, z}; the first call also fx_bg_floor): x 32.0 cos(0xC00 t +
 * 0x200 row) less 80.0 sin(0x300 t) plus 3.0 t; y 4.0 less SGL_FFD34; z 0x28F plus 0xC4 a row in mode 4, else plus
 * 16 (row / 4 x row / 4); the scene's +40 set (each row), +35 cleared */
LIB(E44, 0x0604C9A8) void fx_bg_scroll(void)
{
    s32 i, x, n, *p = (s32 *)0x060B5000;
    if (!fx_bg_t)
        fx_bg_floor();
    n = fx_bg_t;
    for (i = 0; i <= 0xEF; i++, p += 3) {
        x = sgl_mulfx(sgl_cos((s16)(n * 0xC00 + (i << 9))), 0x200000);
        p[0] = x - sgl_mulfx(sgl_sin((s16)(n * 3 << 8)), 0x500000) + (n * 3 << 16);
        if (fx_bg_mode == 4)
            p[2] = i * 0xC4 + 0x28F;
        else
            p[2] = (i / 4 * i / 4 << 4) + 0x28F;
        p[1] = 0x40000 - SGL_FFD34;
        F8(EF_SCENE, 40) = 1;
    }
    F8(EF_SCENE, 35) = 0;
    fx_bg_t++;
}

/* the background's start (mode 1-4): the fan's colours and texture; but in mode 4, the scene's +34 set and SGL's
 * byte 5 at 0x060FFDB8 0 (X014 has it 2); both sides' models' +0x103 cleared; the zoom eased to 90 degrees */
LIB(E44, 0x0604CAC0) void fx_bg_begin(s32 mode)
{
    u8 *m;
    fx_bg_mode = mode;
    fx_bg_tex();
    if (fx_bg_mode != 4) {
        F8(EF_SCENE, 34) = 1;
        sgl_byte_ffdb8_set(5, 0);
    }
    m = EF_SIDE0;
    F8(m, 0x103) = 0;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    F8(m, 0x103) = 0;
    ef_zoom_to(90);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
}

/* the background's end: the fan off, a frame, fx_bg_begin's settings back (+34 0, the byte 2, +0x103 1), the bitmap
 * restored */
LIB(E44, 0x0604CB38) void fx_bg_end(void)
{
    u8 *m;
    fx_bg_fan_on = 0;
    s1st_frame_wait(1);
    if (fx_bg_mode != 4) {
        F8(EF_SCENE, 34) = 0;
        sgl_byte_ffdb8_set(5, 2);
    }
    m = EF_SIDE0;
    F8(m, 0x103) = 1;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    F8(m, 0x103) = 1;
    fx_bg_restore();
}

/* the background's frame: the fan (when on), the line table, both sides' models' +0xEF and the near one's +0x107
 * cleared; in modes 3 and 4 the fan's colours a step on */
LIB(E44, 0x0604CBB4) void fx_bg_frame(void)
{
    u8 *m;
    if (fx_bg_fan_on)
        fx_bg_fan();
    fx_bg_scroll();
    m = EF_SIDE0;
    F8(m, 0xEF) = 0;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    F8(m, 0xEF) = 0;
    F8(EF_SIDE0, 0x107) = 0;
    if ((u16)(fx_bg_mode - 3) <= 1) {
        fx_bg_fan_cols(fx_bg_cyc);
        fx_bg_cyc++;
    }
}

/* the camera (block 44 doesn't call it): X014's fit round both sides at pitch 0x1000 sin(0x180 calls) and the heading
 * (the camera's the first time, then 0x140 more a call), x014_cam_fit(-50), the camera eased 0.15 of the way there */
LIB(E44, 0x0604CC44) void fx_bg_cam(void)
{
    x014_fit_clear();
    ef_fit_both();
    if (!fx_bg_yaw_set) {
        fx_bg_yaw_set = 1;
        fx_bg_yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    x014_fit_angles((s16)sgl_mulfx(sgl_sin((s16)(fx_bg_cam_t * 0x180)), 0x1000), fx_bg_yaw);
    x014_cam_fit(-50);
    ef_cam_ease(0x2666, 0, 0x640000);
    fx_bg_yaw += 0x140;
    fx_bg_cam_t++;
    F8(EF_SCENE, 28) = 1;
}

/* ---- written from block 47's copies (the specials' effect type 15): LIB(E47, addr), LIBSYM(E47, addr) (the library's
 * names again at block 47's addresses) */
LIBSYM(E47, 0x0604C81C) extern s32 ef_circle_t;
LIBSYM(E47, 0x0604C8C4) extern s32 fx_cycleb_pos;              /* fx_cycle_back's position */
LIBSYM(E47, 0x0604D6CC) extern u16 fx_cycleb_map[128];         /* (i + position) & 127, in both bytes */

/* fx_cycle_step backwards (blocks 46, 47; a DSP job's callback too): (i + position) & 127 in both bytes; the position
 * 6 back once the circle is complete */
LIB(E47, 0x0604B160) void fx_cycle_back(void)
{
    s32 i, c;
    for (i = 0; i <= 127; i++) {
        c = (i + fx_cycleb_pos) & 127;
        fx_cycleb_map[i] = c << 8 | c;
    }
    if (ef_circle_t > 15)
        fx_cycleb_pos -= 6;
}

/* ---- written from block 39's copies (Negative Flash and the specials' effect type 13): LIB(E39, addr), LIBSYM(E39,
 * addr) */
LIBSYM(E39, 0x0604B120) extern void fx_tree_fn(u8 *n);         /* the block's part tree walk (blocks 21, 22:
                                                                 * fx_tree_skin; block 39: e39_tree_zero) */

/* the block's tree walk (fx_tree_fn) on the near side's model's part tree (blocks 21, 22, 39) */
LIB(E39, 0x0604B1CC) void fx_tree_near(void)
{
    fx_tree_fn((u8 *)F32(EF_SIDE0, 16));
}

/* ---- written from block 53's copies (the specials' effect type 10): LIB(E53, addr), LIBSYM(E53, addr) (the library's
 * names again at block 53's addresses) */
LIBSYM(E53, 0x0604A2C0) extern s32 ef_view(s32 kind, s32 mul);
LIBSYM(E53, 0x0604C590) extern EfAttr fx_strip_attr4[8];       /* fx_strips_init4's attributes: the strips' handles */
LIBSYM(E53, 0x0604C62C) extern s32 fx_bolt6_t;                 /* fx_bolts6's frames */
LIBSYM(E53, 0x0604C630) extern s32 fx_bolt6_t2;                /* fx_bolts6b's (its twin, never called) */
LIBSYM(E53, 0x0604CD80) extern EfObj fx_bolt6_obj[6];          /* 6 bolts */
LIBSYM(E53, 0x0604CE00) extern EfPoly fx_bolt6_poly[16];
LIBSYM(E53, 0x0604DD10) extern s32 fx_bolt6_pts[6 * 34][3];    /* 6 bolts x 34 points */
LIBSYM(E53, 0x0604EBB0) extern EfAttr fx_bolt6_attr[16];

/* the 6 bolts' set-up (blocks 49, 53; e48_bolts_init's kin, the points not zeroed): 6 objects of 34 points and 16
 * quads between them (2i, 2i + 1, 2i + 3, 2i + 2), the strips' textures two quads each, order 71 */
LIB(E53, 0x0604B2F4) void fx_bolts6_init(void)
{
    s32 i, v;
    EfPoly *q;
    EfObj *o;
    EfAttr *t;
    for (i = 0, q = fx_bolt6_poly; i <= 15; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    for (i = 0, o = fx_bolt6_obj; i <= 5; i++, o++) {
        o->pts = (u32)&fx_bolt6_pts[i * 34];
        o->npts = 34;
        o->polys = (u32)fx_bolt6_poly;
        o->npolys = 16;
        o->attrs = (u32)fx_bolt6_attr;
    }
    for (i = 0, t = fx_bolt6_attr; i <= 15; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = fx_strip_attr4[i / 2].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
}

/* the body of fx_bolts6 and its twin fx_bolts6b (the same code, each with its own frame counter *t): per bolt b, 4
 * segments a frame, m = (4 frame + 4b + j) mod 34 for j = 0-3 (from 17 on the bolt is whole: 16): segment m from a
 * random place near the last one's end (x, z within 40, y 15 up to 45 down; segment 0 at 0), as long as 10 / (b + 1)
 * and turned away from the middle; then the points 2 to 2m - 1 smoothed (x 0.95 plus 0.05 of the points 2 before and
 * 2 after, weighted by place), the rest of the 34 repeating the last pair. Drawn round the target (ef_view(1, 1)):
 * bolt b at x 10b, 240 up, half scale in x and y */
static inline __attribute__((always_inline)) void fx_bolts6_run(s32 *t)
{
    s32 b, j, m, i, n, x, y, z, a, d, s, k, w[3];
    s32 (*p)[3];
    ++*t;
    for (b = 0; b <= 5; b++) {
        p = &fx_bolt6_pts[b * 34];
        for (j = 0; j <= 3; j++) {
            m = (*t * 4 + j + b * 4) % 34;
            if (m > 16) {
                m = 16;
                continue;
            }
            if (!m) {
                x = 0;
                y = 0;
                z = 0;
            } else {
                x = p[2 * (m - 1)][0] + (sgl_rand16() - 0x8000) * 40;
                z = p[2 * (m - 1)][2] + (sgl_rand16() - 0x8000) * 40;
                y = p[2 * (m - 1)][1] + (sgl_rand16() - 0x4000) * 60;
            }
            a = (s16)sgl_atan2(x, z);
            p[2 * m][0] = x;
            p[2 * m][1] = y;
            p[2 * m][2] = z;
            d = s1st_div(0xA0000, b + 1);
            p[2 * m + 1][0] = x + sgl_mulfx(sgl_cos(a), d);
            p[2 * m + 1][1] = y;
            p[2 * m + 1][2] = z + sgl_mulfx(sgl_sin(a), d);
        }
        s = sgl_div16(m << 17, 0xCCC);
        n = 2 * m;
        for (i = 2; i < n; i++) {
            for (k = 0; k <= 2; k++)
                w[k] = p[i - 2][k] * (n - i) + p[i + 2][k] * i;
            for (k = 0; k <= 2; k++) {
                d = sgl_mulfx(p[i][k], 0xF333);
                p[i][k] = sgl_mulfx(w[k], s) + d;
            }
        }
        for (i = 2 * m + 2; i <= 33; i++) {
            p[i][0] = p[i - 2][0];
            p[i][1] = p[i - 2][1];
            p[i][2] = p[i - 2][2];
        }
    }
    ef_view(1, 1);
    for (b = 0; b <= 5; b++) {
        s1st_15620();
        sgl_matrix_scale(0x8000, 0x8000, 0x10000);
        sgl_translate(b * 0xA0000, -0xF00000, 0);
        sgl_cmd_queue_obj((u32)&fx_bolt6_obj[b]);
        s1st_15650();
    }
    s1st_15650();
}

/* the 6 bolts drawn (blocks 49, 53; e48_bolts_draw's kin; block 53's main task from the near side's cast, never
 * called in block 49) */
LIB(E53, 0x0604B3C8) void fx_bolts6(void)
{
    fx_bolts6_run(&fx_bolt6_t);
}

/* fx_bolts6's twin with its own frame counter (blocks 49, 53: one signature, two copies a block; neither block calls
 * it) */
LIB(E53, 0x0604B714) void fx_bolts6b(void)
{
    fx_bolts6_run(&fx_bolt6_t2);
}

/* ---- written from block 54's copies (the specials' effect type 9): LIB(E54, addr), LIBSYM(E54, addr) (the library's
 * names again at block 54's addresses) */
LIBSYM(E54, 0x0604C370) extern s32 ef_variant;
LIBSYM(E54, 0x0604ED20) extern s32 ef_centre[3];
LIBSYM(E54, 0x0604ED40) extern s32 ef_mid[3];
LIBSYM(E54, 0x06048D70) extern void ef_near_point(s32 *out);
LIBSYM(E54, 0x06048E78) extern void ef_far_point(s32 *out);
LIBSYM(E54, 0x0604A250) extern void ef_centre_save(void);
LIBSYM(E54, 0x0604A26C) extern void ef_centre_load(void);
LIBSYM(E54, 0x0604A288) extern void ef_mid_save(void);
LIBSYM(E54, 0x0604A2A4) extern void ef_mid_load(void);
LIBSYM(E54, 0x0604A2C0) extern s32 ef_view(s32 kind, s32 mul);
LIBSYM(E54, 0x0604C4F8) extern s32 fx_gust_slot;               /* fx_gusts64's next quad (0-63) */
LIBSYM(E54, 0x0604C4FC) extern s32 fx_gust_t;                  /* its frames */
LIBSYM(E54, 0x0604CA14) extern s16 fx_gust_ang[64];            /* each gust's heading */
LIBSYM(E54, 0x0604ED50) extern EfObj fx_q64_obj;               /* fx_quads64_init's object */
LIBSYM(E54, 0x0604F3D0) extern EfPoly fx_q64_poly[64];         /* (their normals: the gusts' speeds) */
LIBSYM(E54, 0x0604F970) extern s32 fx_q64_pts[256][3];

/* 64 gusts on fx_quads64_init's 64 quads (blocks 11, 54; called by neither): 3 new a frame (quads in turn), each with
 * its points 0, 2 and 3 at the centre and 1 up to 4.0 off in x and y, heading a random way in x-y (its quad's normal: 10
 * to 15 a frame); every frame each one's tail follows its head (point 3 0.8 of the way to 2, 2 0.6 to 1, 1 0.8 to 0),
 * the head moves on and its speed sways (3 sin(frames x 0x100) along its heading and in z; variant 4 never below 0 in
 * y). Drawn at the target (ef_view(1, 1)); variant 1 at the near side's point turned to the far side's (ef_view(2, 1)).
 * (Three random offsets are worked out and dropped; the original's n % 64 calls 1ST's shift chain, 0x06020E00) */
LIB(E54, 0x0604BA54) void fx_gusts64(void)
{
    s32 k, i, q, a, r, x, s;
    s32 (*p)[3];
    EfPoly *v;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (ef_variant == 1) {
        ef_centre_save();
        ef_mid_save();
        ef_near_point(ef_centre);
        ef_far_point(ef_mid);
        ef_view(2, 1);
        ef_centre_load();
        ef_mid_load();
    } else
        ef_view(1, 1);
    for (k = 0; k <= 2; k++) {
        i = fx_gust_slot;
        fx_gust_slot = (i + 1) % 64;
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        sgl_mulfx(0xA0000, -sgl_rand16());
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        p = &fx_q64_pts[4 * i];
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
        r = (sgl_rand16() / 2 + 0x10000) * 10;
        fx_gust_ang[i] = a;
        v = &fx_q64_poly[i];
        v->norm[0] = sgl_mulfx(sgl_cos((s16)(a - 0x8000)), r);
        v->norm[1] = sgl_mulfx(sgl_sin((s16)(a - 0x8000)), r);
        v->norm[2] = 0;
    }
    for (q = 0, p = fx_q64_pts, v = fx_q64_poly; q <= 63; q++, p += 4, v++) {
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
        s = sgl_mulfx(0x30000, sgl_sin((s16)(fx_gust_t << 8)));
        v->norm[0] += sgl_mulfx(sgl_cos(fx_gust_ang[q]), s);
        v->norm[1] += sgl_mulfx(sgl_sin(fx_gust_ang[q]), s);
        v->norm[2] += s;
    }
    sgl_cmd_queue_obj((u32)&fx_q64_obj);
    s1st_15650();
    s1st_15650();
    fx_gust_t++;
}

/* ---- written from block 42's copies (Panic, the specials' effect type 30): LIB(E42, addr), LIBSYM(E42, addr) (the
 * library's names again at block 42's addresses) */
LIBSYM(E42, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E42, 0x0604BDEC) extern s32 ef_variant;
LIBSYM(E42, 0x0604C3E8) extern u16 fx_pal128b[128];            /* fx_pal_rainbow2's colours (CRAM 0x180) */
LIBSYM(E42, 0x0604C4E8) extern u16 fx_cyan32[32];              /* fx_pal_cyan2's (CRAM 0x1A0) */
LIBSYM(E42, 0x0604C570) extern s32 fx_ring3_tex;               /* the ring's texture handle */
LIBSYM(E42, 0x0604C574) extern s32 fx_streak2_tex;             /* the streak's */
LIBSYM(E42, 0x0604C5A0) extern s32 fx_ring3_pts[32][3];        /* 16 x 2 points */
LIBSYM(E42, 0x0604C720) extern EfAttr fx_ring3_attr[16];
LIBSYM(E42, 0x0604C7E0) extern EfAttr fx_streak2_attr[8];
LIBSYM(E42, 0x0604C8A0) extern EfObj fx_ring3_obj;
LIBSYM(E42, 0x0604C960) extern s32 fx_streak2_pts[18][3];      /* 9 x 2 points */
LIBSYM(E42, 0x0604CBC0) extern EfPoly fx_ring3_poly[16];
LIBSYM(E42, 0x0604CD00) extern EfPoly fx_streak2_poly[8];
LIBSYM(E42, 0x0604CDA0) extern EfObj fx_streak2_obj;

/* the ring's colours (blocks 42, 45; fx_pal_rainbow's kin): variants 3 on 128 round a circle of hues to CRAM 0x180
 * (red 16 (1 + cos of i/32 turn), green and blue 16 (1 + cos, sin of i/64 turn), each 0-31; black left 0), others a
 * grey ramp of 32 to 0x180 (black, then i, i, i) */
LIB(E42, 0x0604B0AC) void fx_pal_rainbow2(void)
{
    s32 i, a, r, g, b, c;
    s16 t;
    u16 *p = fx_pal128b;
    if (ef_variant > 2) {
        for (i = 0, a = 0; i <= 127; i++, a += 0x800) {
            r = sgl_mulfx(16, sgl_cos((s16)a) + 0x10000);
            t = (s16)(i << 10);
            g = sgl_mulfx(16, sgl_cos(t) + 0x10000);
            b = sgl_mulfx(16, sgl_sin(t) + 0x10000);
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
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            p[i] = c;
        }
        s1st_cram_queue((u32)p, 0x180, 128);
        return;
    }
    p[0] = 0;
    for (i = 1; i <= 31; i++) {
        c = i & 31;
        p[i] = c << 10 | c << 5 | c | 0x8000;
    }
    s1st_cram_queue((u32)p, 0x180, 32);
}

/* the ring (blocks 42, 45): its colours (fx_pal_rainbow2), a texture of colours from 0x80 (variants 3 on: 32 x 32,
 * row i 4i on: j - 128 up to j 19, then -108 - (20j - 400) / 11; others 32 x 1, row 0: the grey ramp up to 20, then
 * down to black), 16 quads round the ring (2i, 2i + 1 and the next pair, the last back to the first) with it, order
 * 70; the points every 1/16 turn at radius 20 (z 0) and 21 (z 5): a band flat in x-y, its outer edge 5 further on */
LIB(E42, 0x0604B1E4) void fx_ring3_init(void)
{
    s8 t[32][32], row[32];
    s32 i, j, a, r, z, v, w, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_rainbow2();
    if (ef_variant > 2) {
        for (i = 0; i <= 31; i++)
            for (j = 0; j <= 31; j++)
                t[i][j] = j > 19 ? i * 4 - (j * 20 - 400) / 11 - 108 : i * 4 + j - 128;
        fx_ring3_tex = h = ef_handle_new();
        s1st_tex_set(h, 32, 32, 2, (u32)t, 16);
    } else {
        for (j = 0; j <= 31; j++)
            row[j] = j > 19 ? -108 - (j * 20 - 400) / 11 : j - 128;
        fx_ring3_tex = h = ef_handle_new();
        s1st_tex_set(h, 32, 1, 2, (u32)row, 16);
    }
    for (i = 0, q = fx_ring3_poly; i <= 15; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        w = (v + 2) % 32;
        q->v[2] = w + 1;
        q->v[3] = w;
    }
    o = &fx_ring3_obj;
    o->pts = (u32)fx_ring3_pts;
    o->npts = 32;
    o->polys = (u32)fx_ring3_poly;
    o->npolys = 16;
    o->attrs = (u32)fx_ring3_attr;
    for (i = 0, at = fx_ring3_attr; i <= 15; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = fx_ring3_tex;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, a = 0; i <= 15; i++, a += 0x1000)
        for (j = 0, z = 0; j <= 1; j++, z += 0x50000) {
            r = (j << 16) + 0x140000;
            fx_ring3_pts[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            fx_ring3_pts[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
            fx_ring3_pts[2 * i + j][2] = z;
        }
}

/* a cyan ramp (blocks 42, 45, 52; fx_pal_rainbow's second half): 32 to CRAM 0x1A0, black, then blue and green i, red
 * i/2 */
LIB(E42, 0x0604B484) void fx_pal_cyan2(void)
{
    s32 i, c;
    u16 *p = fx_cyan32;
    p[0] = 0;
    for (i = 1; i <= 31; i++) {
        c = i & 31;
        p[i] = c << 10 | c << 5 | ((i / 2) & 31) | 0x8000;
    }
    s1st_cram_queue((u32)p, 0x1A0, 32);
}

/* the streak (blocks 42, 45; made but not drawn in block 42; fx_streak_init's twin on the cyan ramp alone): the
 * colours (fx_pal_cyan2), an 8 x 1 texture (colour 0xB0 - 4 |i - 4|: the ramp's), 8 quads along x (the points
 * 5 i (i + 1) out, 1 above and below: 360 long, 2 high), order 71 */
LIB(E42, 0x0604B4E0) void fx_streak2_init(void)
{
    s8 t[8];
    s32 i, j, d, h, v;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_cyan2();
    for (i = 0; i <= 7; i++) {
        d = i - 4 >= 0 ? i - 4 : 4 - i;
        t[i] = -65 - d * 15 / 4;                /* (overwritten at once) */
        t[i] = -80 - d * 4;
    }
    fx_streak2_tex = h = ef_handle_new();
    s1st_tex_set(h, 8, 1, 2, (u32)t, 16);
    for (i = 0, q = fx_streak2_poly; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = &fx_streak2_obj;
    o->pts = (u32)fx_streak2_pts;
    o->npts = 18;
    o->polys = (u32)fx_streak2_poly;
    o->npolys = 8;
    o->attrs = (u32)fx_streak2_attr;
    for (i = 0, at = fx_streak2_attr; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = fx_streak2_tex;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 1; j++) {
            fx_streak2_pts[2 * i + j][0] = i * (i + 1) * 5 << 16;
            fx_streak2_pts[2 * i + j][1] = j * 0x20000 - 0x10000;
            fx_streak2_pts[2 * i + j][2] = 0;
        }
}

/* ---- written from block 35's copies (the "punch" effects, blocks 8, 35, 66): LIB(E35, addr), LIBSYM(E35, addr) (the
 * library's names again at block 35's addresses; the block's own main task and variables as fx_pn_*) */
LIBSYM(E35, 0x06049D90) extern void ef_hit_wait(s32 code);
LIBSYM(E35, 0x0604A1A4) extern void ef_end_fade2(void);
LIBSYM(E35, 0x0604B590) extern u8 fx_pn_started;
LIBSYM(E35, 0x0604BA84) extern s16 fx_pn_state;                /* the main task's state */
LIBSYM(E35, 0x0604BA86) extern s16 fx_pn_state2;               /* (cleared, never read) */
LIBSYM(E35, 0x0604BAD0) extern s32 fx_pn_hits;                 /* the near side's hits (kept, never read) */
LIBSYM(E35, 0x0604BAD4) extern s32 fx_pn_n;                    /* first hits seen */
LIBSYM(E35, 0x0604B2D0) extern void fx_pn_main(void);          /* the block's main task */
LIBSYM(E35, 0x0604B204) extern const u8 fx_pn_text[];          /* its debug text ("h_panch!!") */

/* an X014 object (x014_obj_new: called with it and the model each frame) that carries the model round on a circle:
 * each frame the model's position is moved to (0, 0, o+20) turned by the angle in o+16 about y, round where it was
 * (blocks 35, 66; the model is moved on from its last position, so it winds out); freed at its frame 4 */
LIB(E35, 0x0604B134) void fx_orbit_fn(u8 *o, u8 *m)
{
    s32 ang = (s16)F32(o, 16);
    s32 dist = F32(o, 20);
    if (F16(o, 8) == 1) {
        s1st_15676();
        sgl_translate(F32(m, 32), F32(m, 36), F32(m, 40));
        sgl_rot_y(ang);
        sgl_transform_point(0, 0, dist, (s32 *)(m + 32));
        s1st_15650();
        if (F16(o, 14) == 4)
            x014_obj_free(o);
    }
}

/* the object (above) on a model: angle = the model's +58, distance dist; sound 0x23E; 0 for no model or no object */
LIB(E35, 0x0604B1B0) u8 *fx_orbit_new(u8 *model, s32 dist)
{
    u8 *o;
    if (!model)
        return 0;
    o = x014_obj_new(model, (u32)fx_orbit_fn);
    if (!o)
        return 0;
    F32(o, 16) = F16(model, 58);
    F32(o, 20) = dist;
    F16(o, 12) = 1;
    s1st_sound(0x23E);
    return o;
}

/* (stub 0; blocks 8, 35) the start, once (later calls -1): waits for the near side's hit; the scene's +35, +45 and
 * +26 flags; the hits counted; the block's main task (order 0x100); its debug text at the layer's cell (2, 7); 0 */
LIB(E35, 0x0604B210) s32 fx_pn_start(void)
{
    if (fx_pn_started)
        return -1;
    fx_pn_started = 1;
    ef_hit_wait(EF_CODE);
    F8(EF_SCENE, 35) = 1;
    F8(EF_SCENE, 45) = 1;
    fx_pn_n = 0;
    fx_pn_hits = x014_hit_count(EF_SIDE0, EF_ANIM0);
    F8(EF_SCENE, 26) = 1;
    fx_pn_state = 0;
    fx_pn_state2 = 0;
    s1st_task_add((u32)fx_pn_main, 0x100);
    sgl_text_to_cells(fx_pn_text, s1st_text_cell(2, 7));
    return 0;
}

/* (stub 2; blocks 8, 35) the end: ef_end_fade2, the main task removed; 0 */
LIB(E35, 0x0604B3FC) s32 fx_pn_end(void)
{
    ef_end_fade2();
    s1st_task_remove((u32)fx_pn_main);
    return 0;
}

/* ---- written from block 67's copies (the effect type 34; blocks 22, 67): LIB(E67, addr), LIBSYM(E67, addr) */
LIBSYM(E67, 0x0604B26C) extern void fx_strips_init4(void);
LIBSYM(E67, 0x0604BB58) extern EfAttr fx_strip_attr4b[8];      /* fx_strips_init4's attributes: the strips' handles */
LIBSYM(E67, 0x0604C2A0) extern s32 fx_ring4_pts[4][32][3];     /* 4 rings of 18 points (a row of 32) */
LIBSYM(E67, 0x0604C8A0) extern EfAttr fx_ring4_attr[8];
LIBSYM(E67, 0x0604CB00) extern EfObj fx_ring4_obj[4];
LIBSYM(E67, 0x0604CB50) extern EfPoly fx_ring4_poly[8];

/* the 4 rings' set-up (blocks 22, 67): the strips (fx_strips_init4), 8 quads (2i, 2i + 1, 2i + 3, 2i + 2), 4 objects of
 * 18 points (rows 0x180 bytes apart) and the 8 quads sharing 8 attributes (the strips' textures, order 71) */
LIB(E67, 0x0604B368) void fx_ring4_init(void)
{
    s32 i, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    fx_strips_init4();
    for (i = 0, q = fx_ring4_poly; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    for (i = 0, o = fx_ring4_obj; i <= 3; i++, o++) {
        o->pts = (u32)fx_ring4_pts[i];
        o->npts = 18;
        o->polys = (u32)fx_ring4_poly;
        o->npolys = 8;
        o->attrs = (u32)fx_ring4_attr;
    }
    for (i = 0, t = fx_ring4_attr; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = fx_strip_attr4b[i].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
}

/* ---- written from block 45's copies (blocks 45, 56 the glow; 45, 57 the ramp pair): LIB(E45, addr), LIBSYM(E45,
 * addr) (the library's names again at block 45's addresses) */
LIBSYM(E45, 0x06049E6C) extern s32 ef_dsp_new(s32 kind, u32 params, u32 cb, s32 period);
LIBSYM(E45, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E45, 0x0604B0AC) extern void fx_dsp_grid16c(u32 rec, s32 n);
LIBSYM(E45, 0x0604B178) extern void fx_cycle_step(void);
LIBSYM(E45, 0x0604BB44) extern void ef_attr_flat3(u8 *p);       /* (block 45's copy of ef_attr_flat) */
LIBSYM(E45, 0x0604C240) extern s32 ef_variant;
LIBSYM(E45, 0x0604C2E4) extern s32 ef_orbit_step;
LIBSYM(E45, 0x0604C320) extern s32 fx_red_job_grid[10];         /* DSP job records: the glow's grid (17) */
LIBSYM(E45, 0x0604C348) extern s32 fx_red_job_tex[15];          /* its texture (34; +48 its VDP1 address) */
LIBSYM(E45, 0x0604C890) extern u16 fx_red_hook[16];             /* the glow's hook command (VDP1) */
LIBSYM(E45, 0x0604C8D0) extern u16 fx_ramp2[64];                /* two colour ramps (x014_ramp_set) */
LIBSYM(E45, 0x0604D250) extern u16 fx_red_glow_pal[128];        /* the glow's colours (CRAM 0x200) */
LIBSYM(E45, 0x0604D4D0) extern u16 fx_red_glow_tex;             /* the glow's texture handle */

/* the glow's set-up, red to white (blocks 45, 56; block 0's e00_glow_init with the colour cycle on variant 3): the
 * hook command (a 320 x 240 polygon), the glow's texture (224 x 64) and its DSP jobs, the cycle's table, 128 colours
 * (a ramp from the middle out, k: red (k - 64)/2, green k - 96, blue 2(k - 96), each 0-31 x 3/4) to CRAM 0x200 */
LIB(E45, 0x0604B1BC) void fx_glow_init_red(void)
{
    u16 *c = fx_red_hook;
    s32 i, k, r, g, b;
    c[0] = 4;
    c[1] = 0;
    c[2] = 0x6C0;
    c[3] = 0;
    c[4] = 0;
    c[5] = 0;
    c[14] = -1;
    c[6] = WIDE_FX_X0;
    c[7] = -120;
    c[8] = WIDE_FX_X1;
    c[9] = -120;
    c[10] = WIDE_FX_X1;
    c[11] = 119;
    c[12] = WIDE_FX_X0;
    c[13] = 119;
    s1st_hook_set((u32)c);
    fx_red_glow_tex = ef_handle_new();
    F32(fx_red_job_tex, 48) = s1st_tex_set(fx_red_glow_tex, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, (u32)fx_red_job_grid, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, (u32)fx_red_job_tex, ef_variant == 3 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        g = k > 96 ? k - 96 : 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        b = (k - 96) * 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        r = (k - 64) / 2;
        if (r < 0)
            r = 0;
        if (r > 31)
            r = 31;
        fx_red_glow_pal[i] = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (r * 3 / 4 & 31) | 0x8000;
    }
    s1st_cram_queue((u32)fx_red_glow_pal, 0x200, 0x80);
}

/* two colour ramps for the near side's models (blocks 45, 57): ef_orbit_step 0x400; ramps 16-31 alternately set
 * (x014_ramp_set) to the pair's two tables of 32 colours: the first a grey rise (j - 3, from 19 on) with a light
 * green band before it (15 - (17 - j)/8 in blue and red, green 15), the second a plain grey ramp; each model's
 * attributes are then made flat (ef_attr_flat) */
LIB(E45, 0x0604BB54) void fx_ramp2_init(void)
{
    s32 i, j, k, v;
    u16 *p;
    ef_orbit_step = 0x400;
    for (i = 16; i <= 31; i++)
        x014_ramp_set(i, fx_ramp2 + (i & 1) * 32);
    for (k = 0, p = fx_ramp2; k <= 1; k++, p += 32)
        for (j = 0; j <= 31; j++) {
            if (k <= 0 && j <= 18) {
                v = 15 - (17 - j) / 8;
                if (v > 31)
                    v = 31;
                if (v < 0)
                    v = 0;
                p[j] = (v & 31) << 10 | ((v & 31) | 0x1E0) | 0x8000;
            } else {
                v = k > 0 ? j : j - 3;
                if (v > 31)
                    v = 31;
                if (v < 0)
                    v = 0;
                p[j] = (v & 31) << 10 | (v & 31) << 5 | (v & 31) | 0x8000;
            }
        }
    x014_model_items(EF_SIDE0, (u32)ef_attr_flat3);
}

/* ---- written from block 68's copy (blocks 65, 68): LIB(E68, addr), LIBSYM(E68, addr) */
LIBSYM(E68, 0x06049E6C) extern s32 ef_dsp_new(s32 kind, u32 params, u32 cb, s32 period);
LIBSYM(E68, 0x0604A858) extern s32 ef_handle_new(void);
LIBSYM(E68, 0x0604B0AC) extern void fx_wave_pal(void);          /* the block's colours (block 65's twin is its own function) */
LIBSYM(E68, 0x0604C33C) extern s32 fx_wave_job[15];             /* DSP job record: the 16 x 32 texture (+48 its VDP1 address) */
LIBSYM(E68, 0x0604C378) extern s32 fx_wave_coef[4];             /* 4 constants (the block's data) */
LIBSYM(E68, 0x0604CA80) extern s16 fx_wave_tab[16][2];          /* 16 pairs of halves (the first of each is set) */

/* the 4 x 4 table (word [4a + b] = constant b x (1.0 - 0.0305 a)), the colours, a 16 x 32 texture and the job that
 * shows it (blocks 65, 68) */
LIB(E68, 0x0604B404) void fx_wave_init(void)
{
    s32 a, b, d = 0, h;
    for (a = 0; a <= 3; a++, d += 0x7D0)
        for (b = 0; b <= 3; b++)
            fx_wave_tab[a * 4 + b][0] = sgl_mulfx(0x2000 - d, fx_wave_coef[b]);
    fx_wave_pal();
    h = ef_handle_new();
    fx_wave_job[12] = s1st_tex_set(h, 16, 32, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, (u32)fx_wave_job, 0, 0));
}

/* ---- written from block 61's copies (blocks 57, 61): LIB(E61, addr), LIBSYM(E61, addr) */
LIBSYM(E61, 0x0604DE80) extern u16 fx_pal256_tab[256];          /* fx_pal256's colours (not queued to CRAM here) */

/* 256 colours made from k = the index mod 128, folded to 64-127 (127 - k below 64): blue 3(k - 80)/2, green 2(k - 96),
 * red k - 96 (each 0-31); the argument is not read (blocks 57, 61) */
LIB(E61, 0x0604B6D4) void fx_pal256(s32 unused)
{
    s32 i, k, a, b, c;
    for (i = 0; i <= 255; i++) {
        k = i & 127;
        if (k <= 63)
            k = 127 - k;
        a = k > 96 ? k - 96 : 0;
        b = (k - 96) * 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        c = (k - 80) * 3 / 2;
        if (c > 31)
            c = 31;
        if (c < 0)
            c = 0;
        if (a > 31)
            a = 31;
        if (a < 0)
            a = 0;
        fx_pal256_tab[i] = (c & 31) << 10 | (b & 31) << 5 | (a & 31) | 0x8000;
    }
}

/* two rings of 33 points on a circle in x-z, written through *p (blocks 57, 61): point j (and j + 33) at angle
 * j x 0x800, the first ring at radius r1, the second (+0x18C) at r2, y 0 */
LIB(E61, 0x0604C01C) void fx_ring33(u32 *p, s32 r1, s32 r2)
{
    s32 j, a, o, t;
    for (j = 0, o = 0; j <= 32; j++, o += 12) {
        a = (s16)(j * 0x800);
        t = sgl_mulfx(sgl_cos(a), r1);
        F32(*p, o) = t;
        t = sgl_mulfx(sgl_sin(a), r1);
        F32(*p + o, 8) = t;
        F32(*p + o, 4) = 0;
        t = sgl_mulfx(sgl_cos(a), r2);
        F32(*p + o, 0x18C) = t;
        t = sgl_mulfx(sgl_sin(a), r2);
        F32(*p + o, 0x194) = t;
        F32(*p + o, 0x190) = 0;
    }
}

/* ---- written from block 59's copies (the ten summons, blocks 19-24, 30, 57-59): LIB(E59, addr) ---------------- */
LIBSYM(E59, 0x0604C45C) extern s32 fx_vis_near;             /* the visibility pass's near depth */
LIBSYM(E59, 0x0604C460) extern s32 fx_vis_far;              /* its far depth (near + 4.0) */
LIBSYM(E59, 0x0604B154) extern void fx_tree_skin(u8 *n);     /* (the part tree walk; its object call is fx_obj_vis) */
LIBSYM(E59, 0x0604CA20) extern s8 fx_vis_all;               /* every quad of the last object seen was inside the far depth */

/* an object's quads sorted by depth (the summons' model, drawn a slice at a time): each quad's first point through
 * the matrix; beyond the far depth its sort byte is 127, between the near and the far depth its attribute word gets
 * 0x100, and a point inside the far depth clears the flag fx_vis_all */
LIB(E59, 0x0604B0AC) void fx_obj_vis(EfObj *o)
{
    s32 pt[3];
    s32 all = 1;
    u32 i;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
    for (i = 0; i < (u32)o->npolys; i++, q++, t++) {
        s1st_13224(o->pts + (s16)q->v[0] * 12, pt);
        if (pt[1] > fx_vis_far) {
            t->sort = 127;
        } else {
            all = 0;
            if (pt[1] > fx_vis_near)
                t->atr |= 0x100;
        }
    }
    if (!all)
        fx_vis_all = 0;
}

/* one slice of the summon's model: the near depth moves back 1.0, the far depth is 4.0 beyond it, and the near
 * side's model tree is drawn (fx_tree_skin with fx_obj_vis); returns the flag (1 when nothing was inside) */
LIB(E59, 0x0604B1F8) s32 fx_vis_slice(void)
{
    fx_vis_all = 1;
    fx_vis_near -= 0x10000;
    fx_vis_far = fx_vis_near + 0x40000;
    s1st_15676();
    fx_tree_skin((u8 *)F32(EF_SIDE0, 16));
    s1st_15650();
    return fx_vis_all;
}

/* ---- written from block 30's copies (the summons Golem 30, 22, 23, 24): LIB(E30, addr) ------------------------- */
LIBSYM(E30, 0x0604D2F0) extern s16 fx_skin4_a[8];               /* texture A's handle, [1] its top 120 rows, [2-5] four strips of 31 rows */
LIBSYM(E30, 0x0604D300) extern s16 fx_skin4_b[8];               /* texture B's (the same) */

/* an object's quads given the summon's textures (fx_obj_skin3's kin, with fx_obj_vis's s1st_13224 for the points):
 * the quad's corners turned so that the two lowest on the screen come first, a quad whose first and last points lie
 * over 5.0 apart in height gets the tall texture, else one of four strips by its first point's height (|y| / 8192,
 * cycling); A for even quads, B for odd; sort | 4, atr 0x14AC, col 0xC210, dir 34 */
LIB(E30, 0x0604B49C) void fx_obj_skin4(EfObj *o)
{
    s32 tp[4][3], k, hi, hi2, y1, y2, y, d;
    s16 sv[4];
    u32 n;
    u8 *pts = (u8 *)o->pts;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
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
        if ((hi == 1 && hi2 == 2) || (hi == 2 && hi2 == 1)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 1) & 3];
        } else if ((hi == 2 && hi2 == 3) || (hi == 3 && hi2 == 2)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 2) & 3];
        } else if ((hi == 3 && hi2 == 0) || (hi == 0 && hi2 == 3)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 3) & 3];
        }
        t->sort |= 4;
        t->col = 0xC210;
        t->atr = 0x14AC;
        t->dir = 34;
        y = F32(pts, (u16)q->v[0] * 12 + 4);
        d = y - F32(pts, (u16)q->v[3] * 12 + 4);
        if (d < 0)
            d = F32(pts, (u16)q->v[3] * 12 + 4) - y;
        if (d > 0x4FFFF) {
            t->tex = n & 1 ? fx_skin4_b[1] : fx_skin4_a[1];
            continue;
        }
        y = F32(pts, (u16)q->v[0] * 12 + 4);
        if (y < 0)
            y = -y;
        k = y / 8192 % 4;
        t->tex = n & 1 ? fx_skin4_b[2 + k] : fx_skin4_a[2 + k];
    }
}

/* fx_tree_skin's twin (blocks 21, 22, 23, 24, 30), the same walk of a model's part tree with fx_obj_skin4 for the
 * objects; written from block 30's copy (its own function, as the literal pools differ at the object call) */
LIB(E30, 0x0604B724) void fx_tree_skin4(u8 *n)
{
    s32 m[12];
    u8 *p;
    s1st_15620();
    s1st_142CC(F32(n, 16), F32(n, 20), F32(n, 24));
    x014_quat_matrix(n + 96, m);
    sgl_matrix_mul(m);
    sgl_matrix_scale(F32(n, 56), F32(n, 60), F32(n, 64));
    s1st_15620();
    for (p = (u8 *)F32(n, 12); p; p = (u8 *)F32(p, 8))
        if (F32(p, 4))
            fx_obj_skin4((EfObj *)F32(p, 4));
    s1st_15650();
    if (F32(n, 4))
        fx_tree_skin4((u8 *)F32(n, 4));
    s1st_15650();
    if (F32(n, 8))
        fx_tree_skin4((u8 *)F32(n, 8));
}

LIBSYM(E30, 0x0604B988) extern void ef_attr_flat4(u8 *p);      /* (block 30's second copy of ef_attr_flat) */
LIBSYM(E30, 0x06049068) extern void ef_keep_restore(void);
LIBSYM(E30, 0x0604A114) extern void ef_end_fade(void);
LIBSYM(E30, 0x0604B7C8) extern void fx_item_cb(u8 *it);         /* the block's own callback (block 30: e30_item_attrs) */
LIBSYM(E30, 0x0604CCC8) extern u16 *fx_item_cur;                /* the callback's cursor in the saved attributes */
LIBSYM(E30, 0x0604CCCC) extern s32 fx_item_save;                /* 1: the callback saves and sets, 0: it puts back */
LIBSYM(E30, 0x0604F590) extern u16 fx_item_buf[1];              /* the saved attributes (12 bytes a quad) */
LIBSYM(E30, 0x0604D310) extern u16 fx_stone_pal[32];            /* the model's 32 grey colours (the ramps point at it) */
LIBSYM(E30, 0x0604F560) extern s32 fx_summon_pos[3];            /* the creature's place */
LIBSYM(E30, 0x0604C234) extern void fx_summon_task(void);       /* the block's frame task */

/* the stone summons' model ramp (6 blocks): even k grey (3k/2, at most 31), odd k k/2 in red and green, k/4 in blue */
LIB(E30, 0x0604B914) s32 fx_ramp_stone(s32 k)
{
    s32 a, b;
    if (!(k & 1)) {
        a = 3 * k / 2;
        if (a > 31)
            a = 31;
        a &= 31;
        return (a << 10 | a << 5 | a) | 0x8000;
    }
    a = (k / 2) & 31;
    b = (k / 4) & 31;
    return (a << 10 | a << 5 | b) | 0x8000;
}

/* the near side's model items' attributes saved (flag toggled on: the block's callback keeps each quad's attributes
 * and sets its own) or put back (toggled off); the cursor restarts at the buffer (3 blocks) */
LIB(E30, 0x0604B8C0) void fx_items_toggle(u8 *m, s32 unused)
{
    fx_item_cur = fx_item_buf;
    fx_item_save = !fx_item_save;
    if (m)
        x014_model_items(m, (u32)fx_item_cb);
}

LIB(E30, 0x0604B8F8) void fx_items_stone(void)
{
    fx_items_toggle(EF_SIDE0, 0);
}

/* the model's ramps 16-31 pointed at fx_stone_pal and its 32 grey colours made (i for even i, i/2 for odd i), the
 * model's items flat (3 blocks) */
LIB(E30, 0x0604B998) void fx_stone_ramps(void)
{
    s32 i, a;
    for (i = 16; i <= 31; i++)
        x014_ramp_set(i, fx_stone_pal);
    for (i = 0; i <= 31; i++) {
        a = (i & 1) ? (i / 2) & 31 : i & 31;
        fx_stone_pal[i] = a << 10 | a << 5 | a | 0x8000;
    }
    x014_model_items(EF_SIDE0, (u32)ef_attr_flat4);
}

/* the 32 grey colours faded to white: (i or i/2) x t + 31 x (1.0 - t) (3 blocks) */
LIB(E30, 0x0604BA38) void fx_stone_fade(s32 t)
{
    s32 i, a, b, v;
    for (i = 0; i <= 31; i++) {
        a = sgl_mulfx((i & 1) ? i / 2 : i, t);
        b = sgl_mulfx(31, 0x10000 - t);
        v = (a + b) & 31;
        fx_stone_pal[i] = v << 10 | v << 5 | v | 0x8000;
    }
}

/* a stone summon's end (stub 2; blocks 30, 22): the creature put at its place and its scale back, the frame task
 * removed, the kept model put back (ef_keep_restore), wait for the model, the fade */
LIB(E30, 0x0604CAC0) s32 fx_summon_end(void)
{
    u8 *m;
    x014_model_pos(EF_SIDE0, fx_summon_pos[0], fx_summon_pos[1], fx_summon_pos[2]);
    x014_model_scale(EF_SIDE0, 0x10000, 0x10000, 0x10000);
    s1st_task_remove((u32)fx_summon_task);
    ef_keep_restore();
    PC_WAIT_DECL(pcw)
    while (PC_WAIT_WHILE(pcw, "lib_fx_summon_end", !(m = EF_SIDE0) || !F8(m, 0x105)))
        s1st_frame_wait(1);
    ef_end_fade();
    return 0;
}

/* ---- written from block 20's copies (summons 19, 20): LIB(E20, addr) ------------------------------------------ */
LIBSYM(E20, 0x0604DD74) extern s16 fx_spk_a[256][2];        /* a DSP job's 256 pairs (set once) */
LIBSYM(E20, 0x0604D974) extern s16 fx_spk_b[256][2];        /* 256 {height, speed} pairs */

/* a DSP job's callback (rec, n) (blocks 19, 20): n = 0 sets table A to {0xFD, 0x80} (the first pair {0, 16}) and table B
 * to zero; otherwise every 10th call one random pair of B gets the speed b = 0xB40 + random 0-31 x 64. (The original's
 * / 256 for the index is 1ST's shift helper 0x06020DFC after adding 255 to a negative: a truncating division) */
LIB(E20, 0x0604B6C4) void fx_job_sparkle(u32 rec, s32 n)
{
    s32 i, a, b;
    if (n == 0) {
        for (i = 0; i <= 255; i++) {
            fx_spk_a[i][0] = 0xFD;
            fx_spk_a[i][1] = 0x80;
        }
        fx_spk_a[0][0] = 0;
        fx_spk_a[0][1] = 16;
        for (i = 0; i <= 255; i++) {
            fx_spk_b[i][0] = 0;
            fx_spk_b[i][1] = 0;
        }
    } else if (n % 10 == 0) {
        a = sgl_rand16();
        b = sgl_rand16();
        fx_spk_b[a % 256][1] = (b & 31) * 64 + 0xB40;
    }
}
