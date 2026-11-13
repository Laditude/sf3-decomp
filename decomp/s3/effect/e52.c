/* An unused effect (EFFECT.BIN block 52; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c). NO SPELL OR
 * EFFECT TYPE USES THIS BLOCK and the game never fires it; its tests are on a SYNTHETIC fire (emu/effect_capture.py's
 * method with spell 1's table entry pointed at the block, plus the made-up font, the moved model items and the enable
 * word of Work/runs/effect/e52_capture.py) and on --set runs.
 * What it is: a "Shining Force 3" title effect, never finished. The start renders the string at 0x0604BC54 (" ShiningForce3
 * " twice) from the font at *0x00200000 (glyphs of 32 bytes: a width and 15 row words) into a 16-row byte bitmap at
 * 0x060B0000 (e52_text: a lit-from-above shading table, a shadow, a 4-row stripe), makes it a texture of 16 x width, cuts
 * it in eight pieces (ef_tex_part) and stretches them over a fan of eight quads (nine rings of two points 30.0 apart);
 * three other bitmaps (a 32-byte ramp, an 8-byte one, an 8 x 8 one) become textures for a 64-point ring, a ten-point
 * stripe and sixteen random quads (e52_ring_a, e52_ring_b, e52_ring_c); a 128-colour palette (e52_pal) to CRAM 0x100.
 * The frame task (e52_main) does nothing unless its enable word (0x0604C5A0) is set, and nothing in the block sets it:
 * with it, it draws the fan eight times a frame turned by sines of two counters, the 64-point ring turned about and the
 * stripes spinning at nine places, and moves the scene's light. The block writes its bitmaps over 0x060B0000 (X014's
 * model items live there in this build), which is why the effect cannot run in a battle. Also in the block, never
 * called: e52_blit8 (an 8 x 8 font glyph bitmap) and fx_tex_shade (the block's copy of blocks 7 and 18's colour textures
 * with 1ST's handle allocator, called by the shared fx_item_shade). */
#include "effect.h"

#define E52_EN          (*(u32 *)0x0604C5A0)            /* the frame task's enable word (never set) */
#define E52_SHADE_N     (*(s32 *)0x0604C5E8)            /* fx_tex_shade's textures kept */
#define E52_ROWS        ((u8 *)0x0604C5EC)              /* e52_blit8's brightness by row (2D 32 37 3C 3C 37 2F 2A) */
#define E52_TEXT        (*(const u8 **)0x0604C5F4)      /* the string (0x0604BC54) */
#define E52_T           (*(s32 *)0x0604C5FC)            /* the frame task's calls mod 10 */
#define E52_U           (*(s32 *)0x0604C600)            /* the first pass's counter */
#define E52_V           (*(s32 *)0x0604C604)            /* the second's */
#define E52_W           (*(s32 *)0x0604C608)            /* mod 30 */
#define E52_X           (*(s32 *)0x0604C60C)            /* mod 27 */
#define E52_Y           (*(s32 *)0x0604C610)            /* the stripes' scale */
#define E52_Z           (*(s32 *)0x0604C614)            /* the light's phase */
#define E52_BELL        ((u8 *)0x0604CB08)              /* [16] e52_text's brightness by row */
#define E52_A           ((s32 *)0x0604CB18)             /* [8] */
#define E52_B           ((s16 *)0x0604CB40)             /* [8] */
#define E52_C           ((s32 *)0x0604CB58)             /* [8] */
#define E52_D           ((s32 *)0x0604CB80)             /* [8] */
#define E52_E1          ((s16 *)0x0604CBA8)             /* [8] turns of the first pass (about z) */
#define E52_E2          ((s16 *)0x0604CBB8)             /* [8] (about y) */
#define E52_E3          ((s16 *)0x0604CBC8)             /* [8] the second pass's */
#define E52_E4          ((s16 *)0x0604CBD8)             /* [8] */
#define E52_F           (*(s32 *)0x0604CBE8)            /* the stripes' scale (and growth) */
#define E52_G           (*(s32 *)0x0604CBEC)
#define E52_SHADE_COL   ((u16 *)0x0604CBF0)             /* [100] */
#define E52_SHADE_TEX   ((u16 *)0x0604CCB8)             /* [100] */
#define E52_PAL         ((u16 *)0x0604CE50)             /* [128] CRAM 0x100 */
#define E52_TEX_A       (*(s32 *)0x0604CF50)            /* e52_ring_a's texture */
#define E52_TEX_B       (*(s32 *)0x0604CF54)            /* e52_ring_b's */
#define E52_OBJ_T       ((EfObj *)0x0604CF60)           /* the text fan: 18 points, 8 quads */
#define E52_PTS_A       ((s32 (*)[3])0x0604CF80)        /* [64] */
#define E52_PTS_C       ((s32 (*)[3])0x0604D280)        /* [64] e52_ring_c's quads' points (16 x 4) */
#define E52_TEX_C       (*(s32 *)0x0604D580)            /* e52_ring_c's texture */
#define E52_OBJ_C       ((EfObj *)0x0604D590)
#define E52_ATTR_A      ((EfAttr *)0x0604D5B0)          /* [32] */
#define E52_ATTR_B      ((EfAttr *)0x0604D730)          /* [8] */
#define E52_POLY_C      ((EfPoly *)0x0604D790)          /* [16] */
#define E52_TEX_T       (*(s32 *)0x0604D8D0)            /* the text's texture */
#define E52_ATTR_T      ((EfAttr *)0x0604D8E0)          /* [8] */
#define E52_OBJ_A       ((EfObj *)0x0604D940)
#define E52_POLY_T      ((EfPoly *)0x0604D960)          /* [8] */
#define E52_ATTR_C      ((EfAttr *)0x0604DA00)          /* [16] */
#define E52_PTS_B       ((s32 (*)[3])0x0604DAC0)        /* [18] */
#define E52_PTS_T       ((s32 (*)[3])0x0604DBA0)        /* [18] */
#define E52_POLY_A      ((EfPoly *)0x0604DD20)          /* [32] */
#define E52_POLY_B      ((EfPoly *)0x0604DFA0)          /* [8] */
#define E52_OBJ_B       ((EfObj *)0x0604E040)
#define E52_BUF         0x060B0000                      /* where the bitmaps are built (X014's model items here) */
#define E52_FONT        ((u8 *)MEM32(0x00200000))       /* the text font's base: glyph of code c at + (c - 32) * 32 */
#define E52_FONT8       ((const u8 *)0x0600D7A8)        /* 1ST's 8 x 8 font */

/* the colour texture of a colour (blocks 7, 18: lib_fx.c's fx_tex_shade, this block's copy with its own variables): one
 * per colour, kept (100); a new one is 32 x 32 (colour mode 1) and meant to shade the colour, but every texel is
 * 0x89D5: the shaded components are computed (the sgl_mulfx calls stay) and dropped */
ORIG(0x0604B0AC) s32 fx_tex_shade(s32 col)
{
    u16 buf[1024];
    u32 c = (u16)col;
    s32 i, j, n, k, m, s, a, b, r, g, bl, h;
    u16 *p;
    n = E52_SHADE_N;
    for (i = 0; i < n; i++)
        if (E52_SHADE_COL[i] == c)
            break;
    if (i != E52_SHADE_N)
        return E52_SHADE_TEX[i];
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
    h = s1st_handle_alloc();
    s1st_tex_set(h, 32, 32, 1, (u32)buf, 16);
    n = E52_SHADE_N;
    E52_SHADE_COL[n] = c;
    E52_SHADE_TEX[n] = h;
    if (n <= 98)
        E52_SHADE_N = n + 1;
    return h;
}

/* the palette (CRAM 0x100, 128 colours): the index i clamped to 63 is t; the colour has blue t / 2, green t / 8 (above 47
 * 3 (t - 48) / 2 + 6) and red t / 2 (the first colour worked out is written over by the second: blue t / 4, green t /
 * 2, red half the green above) */
ORIG(0x0604B3E0) void e52_pal(void)
{
    s32 i, t, v, w, c;
    for (i = 0; i <= 127; i++) {
        t = i > 63 ? 63 : i;
        if (t > 47)
            v = 3 * (t - 48) / 2 + 6;
        else
            v = t / 8;
        w = (t / 2) & 31;
        c = w << 10 | (v & 31) << 5 | w | 0x8000;
        E52_PAL[i] = c;
        c = ((t / 4) & 31) << 10 | w << 5 | ((v / 2) & 31) | 0x8000;
        E52_PAL[i] = c;
    }
    s1st_cram_queue((u32)E52_PAL, 0x100, 0x80);
}

/* the ring (the grey ramp fx_pal_grey2 first): a 32 x 1 texture of the bytes i - 128 up to 19, then -108 - (20 i -
 * 400) / 11, built at 0x060B0000; 32 quads (2j, 2j + 1, the next two (the last back to the first) the second way
 * round) on 64 points (two rings of 32: 20.0 and 30.0 out, the angle 0x800 apart) */
ORIG(0x0604B504) void e52_ring_a(void)
{
    s32 i, j, k, a, r, c;
    u8 *bm = (u8 *)E52_BUF;
    fx_pal_grey2();
    for (i = 0; i <= 31; i++) {
        if (i > 19)
            c = -108 - (20 * i - 400) / 11;
        else
            c = i - 128;
        bm[i] = c;
    }
    E52_TEX_A = s1st_handle_alloc();
    s1st_tex_set(E52_TEX_A, 32, 1, 2, E52_BUF, 16);
    for (i = 0; i <= 31; i++) {
        k = (s16)(2 * i);
        E52_POLY_A[i].v[0] = k;
        E52_POLY_A[i].v[1] = k + 1;
        E52_POLY_A[i].v[2] = (k + 2) % 64 + 1;
        E52_POLY_A[i].v[3] = (k + 2) % 64;
    }
    E52_OBJ_A->pts = (u32)E52_PTS_A;
    E52_OBJ_A->npts = 64;
    E52_OBJ_A->polys = (u32)E52_POLY_A;
    E52_OBJ_A->npolys = 32;
    E52_OBJ_A->attrs = (u32)E52_ATTR_A;
    for (i = 0; i <= 31; i++) {
        E52_ATTR_A[i].flag = 1;
        E52_ATTR_A[i].sort = 70;
        E52_ATTR_A[i].tex = E52_TEX_A;
        E52_ATTR_A[i].atr = 0x14A0;
        E52_ATTR_A[i].col = 0x4100;
        E52_ATTR_A[i].gou = 0;
        E52_ATTR_A[i].dir = 2;
    }
    for (i = 0; i <= 31; i++) {
        a = (s16)(i * 0x800);
        for (j = 0; j <= 1; j++) {
            r = 0x140000 + j * 0xA0000;
            E52_PTS_A[2 * i + j][0] = sgl_mulfx(sgl_cos(a), r);
            E52_PTS_A[2 * i + j][1] = sgl_mulfx(sgl_sin(a), r);
            E52_PTS_A[2 * i + j][2] = 0;
        }
    }
}

/* the stripe (the cyan ramp fx_pal_cyan2 first): an 8 x 1 texture of -80 - 4 u, u = 4 3 2 1 0 1 2 3 (-96 ... -80 ...
 * -92), built at 0x060B0000; 8 quads (2k, 2k + 1, 2k + 3, 2k + 2) on 18 points (nine of two: x 5 i (i + 1), y -1.0 and
 * 1.0, z 0) */
ORIG(0x0604B740) void e52_ring_b(void)
{
    s32 i, j, u;
    u8 *bm = (u8 *)E52_BUF;
    fx_pal_cyan2();
    for (i = 0; i <= 7; i++) {
        u = i < 4 ? 4 - i : i - 4;
        bm[i] = -80 - 4 * u;
    }
    E52_TEX_B = s1st_handle_alloc();
    s1st_tex_set(E52_TEX_B, 8, 1, 2, E52_BUF, 16);
    for (i = 0; i <= 7; i++) {
        j = (s16)(2 * i);
        E52_POLY_B[i].v[0] = j;
        E52_POLY_B[i].v[1] = j + 1;
        E52_POLY_B[i].v[2] = j + 3;
        E52_POLY_B[i].v[3] = j + 2;
    }
    E52_OBJ_B->pts = (u32)E52_PTS_B;
    E52_OBJ_B->npts = 18;
    E52_OBJ_B->polys = (u32)E52_POLY_B;
    E52_OBJ_B->npolys = 8;
    E52_OBJ_B->attrs = (u32)E52_ATTR_B;
    for (i = 0; i <= 7; i++) {
        E52_ATTR_B[i].flag = 1;
        E52_ATTR_B[i].sort = 71;
        E52_ATTR_B[i].tex = E52_TEX_B;
        E52_ATTR_B[i].atr = 0x14A0;
        E52_ATTR_B[i].col = 0x4100;
        E52_ATTR_B[i].gou = 0;
        E52_ATTR_B[i].dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 1; j++) {
            E52_PTS_B[2 * i + j][0] = (u32)(5 * i * (i + 1)) << 16;
            E52_PTS_B[2 * i + j][1] = 0xFFFF0000 + j * 0x20000;
            E52_PTS_B[2 * i + j][2] = 0;
        }
}

/* the quads: an 8 x 8 texture ((3 (14 - r - c)) / 2 - 128), 16 quads (4k ... 4k + 3) on 64 points: per quad a random
 * x, y (-10.0 up to) and z (each (s16)(2 r) x 10), four points (x, y, z), (x, y + 0.3, z -+ ...), with the second quad's
 * x moved instead of z */
ORIG(0x0604B8D4) void e52_ring_c(void)
{
    s32 i, j, k, d1, d2, d3, x, y, z, y1, y2, o, m;
    u8 *bm = (u8 *)E52_BUF;
    s32 (*p)[3] = E52_PTS_C;
    for (i = 0; i <= 7; i++)
        for (j = 0; j <= 7; j++)
            bm[8 * i + j] = 3 * (14 - i - j) / 2 - 128;
    E52_TEX_C = s1st_handle_alloc();
    s1st_tex_set(E52_TEX_C, 8, 8, 2, E52_BUF, 16);
    for (k = 0; k <= 15; k++) {
        i = (s16)(4 * k);
        E52_POLY_C[k].v[0] = i;
        E52_POLY_C[k].v[1] = i + 1;
        E52_POLY_C[k].v[2] = i + 3;
        E52_POLY_C[k].v[3] = i + 2;
    }
    E52_OBJ_C->pts = (u32)E52_PTS_C;
    E52_OBJ_C->npts = 64;
    E52_OBJ_C->polys = (u32)E52_POLY_C;
    E52_OBJ_C->npolys = 16;
    E52_OBJ_C->attrs = (u32)E52_ATTR_C;
    for (k = 0; k <= 15; k++) {
        E52_ATTR_C[k].flag = 1;
        E52_ATTR_C[k].sort = 70;
        E52_ATTR_C[k].tex = E52_TEX_C;
        E52_ATTR_C[k].atr = 0x14A0;
        E52_ATTR_C[k].col = 0x4100;
        E52_ATTR_C[k].gou = 0;
        E52_ATTR_C[k].dir = 2;
    }
    for (k = 0; k <= 15; k++) {
        d1 = sgl_rand16();
        x = (s16)(2 * d1) * 10;
        d2 = sgl_rand16();
        y = (s16)(2 * d2) * 10 + 0xFFF60000;
        d3 = sgl_rand16();
        z = (s16)(2 * d3) * 10;
        y1 = y + 0x10000;
        y2 = y + 0x4CCC;
        o = -0x10000;
        for (j = 0; j <= 3; j++, o += 0x10000) {
            m = 4 * k + j;
            if (j == 0 || j == 3) {
                p[m][0] = x;
                p[m][2] = z;
                p[m][1] = j == 0 ? y : y1;
            } else {
                p[m][1] = y2;
                if (k == 1) {
                    p[m][0] = x + o - 0x8000;
                    p[m][2] = z;
                } else {
                    p[m][0] = x;
                    p[m][2] = z + o - 0x8000;
                }
            }
        }
    }
}

/* the string rendered (e52_start's): a text of codes below 128 (0 ends it) into a bitmap of 16-byte columns (the row 0
 * at the top: byte 15 - row), the glyph's columns 1 + its width (a width above 15 as it is) of a 15-row word bitmap (a
 * set bit gets the row's brightness e52_text first tabled, 64 + 3 (row distance from the middle)); an unset bit
 * after the first column and row takes half the pixel diagonally up-left, and 20 on every fourth row when that is 0
 * too; the last row is blank. Returns the columns */
ORIG(0x0604BB3C) s32 e52_text(const u8 *text, u8 *buf)
{
    s32 i, ch, w, row, col, total, v;
    u32 bits;
    u8 *q;
    total = 0;
    for (i = 0; i <= 15; i++) {
        if (i - 7 >= 0)
            v = 64 - (3 * i - 21);
        else
            v = 64 - 3 * (7 - i);
        E52_BELL[i] = v;
    }
    for (;;) {
        ch = *text++ & 127;
        if (!ch)
            break;
        w = *(u16 *)(E52_FONT + ch * 32 - 0x400);
        if (w <= 15)
            w++;
        for (row = 0; row <= 15; row++) {
            q = buf + 15 - row;
            if (row == 15)
                bits = 0;
            else
                bits = (u32)*(u16 *)(E52_FONT + (ch - 32) * 32 + row * 2 + 2) << 16;
            for (col = 0; col < w; col++) {
                *q = 0;
                if ((s32)bits >= 0) {
                    if (col > 0 && row > 0) {
                        v = q[-15] >> 1;
                        *q = v;
                        if (!v && (row & 3) == 0)
                            *q = 20;
                    }
                } else
                    *q = E52_BELL[row];
                q += 16;
                bits <<= 1;
            }
        }
        buf += 16 * w;
        total += w;
    }
    return total;
}

/* an 8 x 8 bitmap of a string in 1ST's font (the glyph of code c at 0x0600D7A8 + 8 c: 8 row bytes): 64 bytes a
 * character, column by column, 8 rows a column (row r at byte 7 - r), a set pixel the table's brightness of its row
 * (E52_ROWS), else 0. Never called */
ORIG(0x0604BACC) s32 e52_blit8(const u8 *text, u8 *dst)
{
    s32 ch, row, col;
    u32 bits;
    u8 *p;
    for (;;) {
        ch = *text++ & 127;
        if (!ch)
            return 0;
        for (row = 0; row <= 7; row++) {
            p = dst + 7 - row;
            bits = (u32)(s8)E52_FONT8[ch * 8 + row] << 24;
            for (col = 0; col <= 7; col++, p += 8, bits <<= 1) {
                if ((s32)bits >= 0)
                    *p = 0;
                else
                    *p = E52_ROWS[row];
            }
        }
        dst += 64;
    }
}

/* the start (stub 0): the usual ef_start, the string's texture 16 x width cut in 8 pieces (ef_tex_part), the fan of 8
 * quads on nine rings of two points (30.0 apart, angles 0 and 0x800), the palette, zoom 80, the three other textures */
ORIG(0x0604BC74) s32 e52_start(void)
{
    s32 h[8];
    s32 i, j, w, n8, a, r;
    EfPoly *pl;
    EfAttr *at;
    ef_start(EF_CODE);
    E52_TEX_T = s1st_handle_alloc();
    w = e52_text(E52_TEXT, (u8 *)E52_BUF);
    s1st_tex_set(E52_TEX_T, 16, w, 2, E52_BUF, 16);
    n8 = (w + 7) / 8;
    for (i = 0; i <= 7; i++) {
        h[i] = s1st_handle_alloc();
        ef_tex_part(h[i], E52_TEX_T, n8 * i, n8 - 1, 2);
    }
    for (i = 0; i <= 7; i++) {
        pl = &E52_POLY_T[i];
        a = (s16)(2 * i);
        pl->v[0] = a;
        pl->v[1] = a + 1;
        pl->v[2] = a + 3;
        pl->v[3] = a + 2;
    }
    E52_OBJ_T->pts = (u32)E52_PTS_T;
    E52_OBJ_T->npts = 18;
    E52_OBJ_T->polys = (u32)E52_POLY_T;
    E52_OBJ_T->npolys = 8;
    E52_OBJ_T->attrs = (u32)E52_ATTR_T;
    for (i = 0; i <= 7; i++) {
        at = &E52_ATTR_T[i];
        at->flag = 1;
        at->sort = 71;
        at->tex = h[i];
        at->atr = 0x4A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    r = 0;
    for (i = 0; i <= 8; i++, r += 0x1E0000) {
        a = 0;
        for (j = 0; j <= 1; j++, a += 0x800) {
            E52_PTS_T[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E52_PTS_T[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
            E52_PTS_T[2 * i + j][2] = 0;
        }
    }
    e52_pal();
    ef_zoom_to(80);
    e52_ring_a();
    e52_ring_b();
    e52_ring_c();
    return 0;
}

/* the frame task (task 0x100), only with the enable word: SGL's settings; per i (nine): the first call's random values
 * (T = 0) or the older ones' drift, the two points of ring i's stripe (x 100.0 i + 20.0 j, y the row's, z 0); the camera
 * (look at the target, ef_view(1, 1)); the fan eight times, each turned about z and y by sines of sines of the counter
 * U times its random turns (odd ones turned half a turn about x first) and drawn when (k ^ U) is odd; the same with V
 * and the stripe object; the ring turned and scaled by F and drawn, the nine places of the stripes (a 3 x 3 grid of
 * 100.0, turned by X x 256 and scaled by Y); the counters; the light round 0.5 by a sine of Z */
ORIG(0x0604BE84) void e52_main(void)
{
    s32 i, j, k, a, b, q, d;
    s32 (*p)[3];
    if (!E52_EN)
        return;
    sgl_word428_lo(0x140);
    sgl_byte_FDAD_set(64);
    sgl_word416_f1(1);
    sgl_byte_ffdb8_set(-5, 3);
    sgl_word416_f2(3);
    for (i = 0; i <= 8; i++) {
        if (E52_T == 0) {
            a = sgl_rand16();
            E52_A[i] = a & 0x1FF;
            d = sgl_rand16();
            E52_B[i] = sgl_mulfx(d, 0xFF - E52_A[i]);
        } else
            E52_A[i] = E52_A[i] + E52_B[i] / 32;
        E52_A[i] = 0;
        for (j = 0; j <= 1; j++) {
            if (E52_T == 0) {
                E52_C[i] = 0x640000 * i;
                E52_D[i] = sgl_rand16();
            }
            p = &E52_PTS_T[2 * i + j];
            p[0][0] = E52_C[i] + 0x140000 * j;
            p[0][1] = (j << 16) * (i + 20) - ((10 - i / 2) << 16);
            p[0][2] = 0;
        }
    }
    E52_T = (E52_T + 1) % 10;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(1, 1);
    s1st_15620();
    if (E52_U == 0)
        for (k = 0; k <= 7; k++) {
            a = sgl_rand16();
            E52_E1[k] = 2 * a;
            b = sgl_rand16();
            E52_E2[k] = 2 * b;
        }
    for (k = 0; k <= 7; k++) {
        sgl_matrix_identity(0);
        if (k & 1)
            sgl_rot_x(-0x8000);
        sgl_rot_z((s16)sgl_sin((s16)sgl_sin((s16)(E52_E1[k] * E52_U / 1024))));
        sgl_rot_y((s16)sgl_sin((s16)sgl_sin((s16)(E52_E2[k] * E52_U / 1024))));
        if ((k ^ E52_U) & 1)
            sgl_cmd_queue_obj((u32)E52_OBJ_T);
    }
    E52_U = E52_U + 1;
    s1st_15650();
    s1st_15620();
    if (E52_V == 0)
        for (k = 0; k <= 7; k++) {
            a = sgl_rand16();
            E52_E3[k] = 2 * a;
            b = sgl_rand16();
            E52_E4[k] = 2 * b;
        }
    for (k = 0; k <= 7; k++) {
        sgl_matrix_identity(0);
        sgl_rot_z((s16)sgl_sin((s16)sgl_sin((s16)(E52_E3[k] * E52_V / 128))));
        sgl_rot_y((s16)sgl_sin((s16)sgl_sin((s16)(E52_E4[k] * E52_V / 128))));
        sgl_cmd_queue_obj((u32)E52_OBJ_B);
    }
    E52_V = E52_V + 1;
    s1st_15650();
    if (E52_W == 0) {
        E52_F = 0;
        E52_G = 0;
    }
    s1st_15620();
    sgl_rot_x(0x4000);
    sgl_matrix_scale(E52_F, E52_F, 0x10000);
    sgl_cmd_queue_obj((u32)E52_OBJ_A);
    s1st_15650();
    E52_G = E52_G + 0x3333;
    E52_F = E52_F + E52_G;
    E52_W = (E52_W + 1) % 30;
    if (E52_X == 0)
        E52_Y = 0;
    E52_Y = sgl_mulfx(E52_Y, 0x11999) + 0x10000;
    s1st_15620();
    for (k = 0; k <= 8; k++) {
        s1st_155F0();
        q = k / 3;
        sgl_translate((k % 3 - 1) * 0x640000, 0, (q - 1) * 0x640000);
        sgl_rot_y((s16)(E52_X << 8));
        sgl_matrix_scale(0xA0000, E52_Y, 0xA0000);
        sgl_cmd_queue_obj((u32)E52_OBJ_C);
    }
    s1st_15650();
    E52_X = (E52_X + 1) % 27;
    s1st_15650();
    s1st_15650();
    d = sgl_mulfx(sgl_sin((s16)E52_Z), 0x6666) + 0x8000;
    ef_light_set(d, d, d);
    E52_Z = E52_Z + 0x900;
}

/* (0x0604C42C is ef_stub1) the end (stub 2): the text's texture given back, the scene's light and the circle's fade as
 * the library's end has them */
ORIG(0x0604C430) s32 e52_end(void)
{
    s1st_tex_free(E52_TEX_T);
    ef_light_rgb(0x10000, 0x10000, 0x10000);
    ef_light_set(0x10000, 0x10000, 0x10000);
    ef_end_fade();
    return 0;
}
