/* A summon's effect (EFFECT.BIN block 24; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Zephyrus
 * (spell 0x35). Fired from the effect test (captured fires), not from a battle cast. Block 30's kind of stage machine
 * (the near side's model kept and swapped for the creature's, 0x20C3, shown scaled to nothing, grown back in stage 7
 * with the grey stone look of fx_items_stone / fx_stone_ramps / fx_stone_fade), here with a full-screen overlay quad
 * (e24_screen_init), a flash of four screen quads at a point of the near side's model (e24_flash) and 32 wind sparks
 * (e24_init2, e24_draw: each a 4-point quad turned and scaled by its place in a cycle of 32). Three rings of 16 quads
 * (e24_start) are textured by the flickering texture jobs (e24_flicker, e24_palette); the end (stub 2) is e24_end. */
#include "effect.h"

#define x014_anim_load  CALLF(0x06088018, void, (u8 *, s32))   /* export 2: a model's animation file set */

#define E24_HOOK        ((s16 *)0x0604D860)         /* a VDP1 command (full-screen polygon) given to s1st_hook_set */
#define E24_SPR         ((s16 *)0x0604D880)         /* the flash's VDP1 command (e24_flash) */
#define E24_JOB_S       0x0604D22C                  /* DSP job (+48 the overlay texture's VDP1 address) */
#define E24_JOB_G       0x0604D204                  /* DSP job: the grid (fx_dsp_grid16c) */
#define E24_P           ((s32 *)0x0604D26C)         /* the model's point the flash is at */
#define E24_W278        (*(s32 *)0x0604D278)        /* the flash's wait */
#define E24_S           (*(s32 *)0x0604D284)        /* the stage */
#define E24_C288        (*(s32 *)0x0604D288)        /* e24_draw's calls */
#define E24_JPH         (*(s32 *)0x0604D294)        /* the palette phase of the texture jobs */
#define E24_JOB_A       0x0604D298                  /* DSP job: the flicker (e24_flicker) */
#define E24_JOB_TA      0x0604D2C0                  /* texture A's job (+4 its colours, +48 its VDP1 address) */
#define E24_JOB_TB      0x0604D2FC
#define E24_STARTED     (*(s8 *)0x0604D338)         /* the start ran (once only) */
#define E24_RADII       ((s32 *)0x0604D33C)         /* the rings' radii (4, data) */
#define E24_A           (*(s32 *)0x0604D34C)        /* the light's angle (x 0x1000) */
#define E24_WARM        (*(s8 *)0x0604D350)         /* frames since the start, to 4 */
#define E24_FR          (*(s32 *)0x0604D354)        /* the texture jobs' frame, from the fourth task call */
#define E24_CNT         (*(s32 *)0x0604D358)        /* stage 9 / 10 countdown */
#define E24_A3          (*(s32 *)0x0604D35C)        /* stage 7's grow angle */
#define E24_N7          (*(s32 *)0x0604D360)        /* stage 7's frames */
#define E24_SND         (*(s32 *)0x0604D364)        /* stage 7's sound was made */
#define E24_ANG         (*(s16 *)0x0604D368)        /* the camera's swing in stages 9-10 */
#define E24_FADEC       (*(s32 *)0x0604D36C)        /* the shake's fades */
#define E24_PAL128      ((u16 *)0x0604E1A0)         /* the overlay's 128 colours (CRAM 0x200) */
#define E24_TA          ((u16 *)0x0604E2A8)         /* texture A: [0] the 32 x 62 texture, [1] its top 60 rows, [2-5] four strips of 15 */
#define E24_TB          ((u16 *)0x0604E2B8)
#define E24_MAP         ((u16 *)0x0604E308)         /* 256 colour index pairs (e24_palette's second table) */
#define E24_PAL256      ((u16 *)0x0604E508)         /* 256 colours (e24_palette; the first 128 to CRAM 0x180) */
#define E24_FLK1        ((s16 *)0x0604E708)         /* the flicker's table: 256 pairs */
#define E24_FLK2        ((u16 *)0x0604EB08)         /* 256 pairs */
#define E24_TEX         (*(u16 *)0x0604EF50)        /* the overlay texture's handle */
#define E24_LC          ((s32 *)0x0604EF44)         /* the light's circle's centre (x, z) */
#define E24_SOBJ        ((EfObj *)0x060508E0)       /* the wind sparks' object: 16 points, 4 quads */
#define E24_SPTS        ((s32 (*)[3])0x060514D0)
#define E24_SPOLY       ((EfPoly *)0x06050BB0)
#define E24_SATTR       ((EfAttr *)0x06050B80)
#define E24_PARTS       ((s32 (*)[3])0x06050760)    /* the 32 sparks' places */
#define E24_PANG        ((s16 *)0x06050C00)         /* and their turns */
#define E24_OBJS        ((EfObj *)0x06050B40)       /* the three rings' objects */
#define E24_RATTR       ((EfAttr *)0x06050900)      /* the rings' attributes (16 each) */
#define E24_RPOLY       ((EfPoly *)0x06050C40)      /* their quads (16 each) */
#define E24_RPTS        ((s32 (*)[3])0x06051000)    /* their points (34 each) */

/* the model items' callback (fx_items_stone through x014_model_items; e30_item_attrs's kin): with the flag on each
 * quad's 12 attribute bytes saved at the cursor and the quad set (sort | 4, col 0x4100, atr 0x14A0, flip 34, texture
 * B's strip n % 4); with it off they are put back (the Gouraud word kept as it is now) */
ORIG(0x0604BD80) void e24_item_attrs(u8 *it)
{
    EfAttr *t;
    u16 *d, *s;
    u32 n;
    u16 gou;
    if (!F32(it, 4))
        return;
    t = (EfAttr *)((EfObj *)F32(it, 4))->attrs;
    for (n = 0; n < (u32)((EfObj *)F32(it, 4))->npolys; n++, t++) {
        gou = t->gou;
        if (fx_item_save) {
            d = fx_item_cur;
            fx_item_cur += 6;
            s = (u16 *)t;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
            d[4] = s[4];
            d[5] = s[5];
            t->sort |= 4;
            t->atr = 0x14A0;
            t->dir = 34;
            t->col = 0x4100;
            t->tex = fx_skin4_b[2 + (n & 3)];
        } else {
            s = fx_item_cur;
            fx_item_cur += 6;
            d = (u16 *)t;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
            d[4] = s[4];
            d[5] = s[5];
            t->gou = gou;
        }
    }
}

/* the overlay: a full-screen VDP1 polygon command given to the hook (160 x 120 either way, 0x6C0), the 224 x 64
 * texture (its VDP1 address into the grid job's record), the grid job and the cycle step, then 128 colours (k = i for
 * i >= 64, else 128 - i; blue 3/4 (k - 96), green 3/4 (k - 64) / 2, red 3/4 2 (k - 96), clamped to 0-31) to CRAM 0x200 */
ORIG(0x0604B1BC) s32 e24_screen_init(void)
{
    s16 *r = E24_HOOK;
    s32 i, k, c1, c2, c3;
    r[0] = 4;
    r[1] = 0;
    r[2] = 0x6C0;
    r[3] = 0;
    r[4] = 0;
    r[5] = 0;
    r[14] = -1;
    r[6] = WIDE_FX_X0;
    r[7] = -120;
    r[8] = WIDE_FX_X1;
    r[9] = -120;
    r[10] = WIDE_FX_X1;
    r[11] = 119;
    r[12] = WIDE_FX_X0;
    r[13] = 119;
    s1st_hook_set((u32)r);
    E24_TEX = ef_handle_new();
    F32(E24_JOB_S, 48) = s1st_tex_set(E24_TEX, 224, 64, 2, 0, 16);
    ef_dsp_new(17, E24_JOB_G, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E24_JOB_S, ef_variant == 2 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        c3 = k > 96 ? k - 96 : 0;
        c1 = (k - 96) * 2;
        if (c1 < 0)
            c1 = 0;
        if (c1 > 31)
            c1 = 31;
        c2 = (k - 64) / 2;
        if (c2 > 31)
            c2 = 31;
        if (c2 < 0)
            c2 = 0;
        if (c3 > 31)
            c3 = 31;
        if (c3 < 0)
            c3 = 0;
        E24_PAL128[i] = ((3 * c3 / 4) & 31) << 10 | ((3 * c2 / 4) & 31) << 5 | ((3 * c1 / 4) & 31) | 0x8000;
    }
    return s1st_cram_queue((u32)E24_PAL128, 0x200, 0x80);
}

/* the flash: while the near side's model is there and its wait is over, the point of its part 9 (else part 1, else
 * the model tree's first three words) is kept; the camera looked through, the point projected and clamped on the
 * screen (x -160..160, y -100..100) and four quads of the sprite command drawn round it (+-320 x +-200, depth just in
 * front); without the model the wait is 2 */
ORIG(0x0604B398) void e24_flash(void)
{
    s32 buf[2];
    s32 a, b, x0, y0, dx, dy;
    u8 *m, *p;
    u32 addr;
    s16 *r = E24_SPR;
    m = EF_SIDE0;
    if (!m || !F8(m, 0x105)) {
        E24_W278 = 2;
    } else if (E24_W278) {
        E24_W278--;
    } else if (F32(m, 44) || F32(m, 48) || F32(m, 52)) {
        if (x014_part_count(EF_SIDE0, 9))
            x014_model_pt(EF_SIDE0, 9, E24_P);
        else if (x014_part_count(EF_SIDE0, 1))
            x014_model_pt(EF_SIDE0, 1, E24_P);
        else {
            p = (u8 *)F32(EF_SIDE0, 0);
            E24_P[0] = F32(p, 32);
            E24_P[1] = F32(p, 36);
            E24_P[2] = F32(p, 40);
        }
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_project_hi(E24_P, buf);
    s1st_15650();
    if (buf[0] < WIDE_FX_X0)                 /* the PC: the wide edges (widescreen.h) */
        buf[0] = WIDE_FX_X0;
    else if (buf[0] > WIDE_FX_X1)
        buf[0] = WIDE_FX_X1 + 1;
    if (buf[1] < -100)
        buf[1] = -100;
    else if (buf[1] > 99)
        buf[1] = 100;
    addr = s1st_tex_addr(E24_TEX);
    r[0] = 2;
    r[1] = 0;
    r[2] = 0x4E0;
    r[3] = 0x4200;
    r[4] = (s32)addr >> 3;
    r[5] = 0x1C40;
    r[14] = -1;
    dy = -200;
    for (a = -1; a <= 1; a += 2) {
        dx = -320;
        for (b = -1; b <= 1; b += 2) {
            x0 = buf[0];
            y0 = buf[1];
            r[6] = x0;
            r[7] = y0;
            r[8] = x0 + WIDE_FX_REACH(x0, dx);
            r[9] = y0;
            r[10] = x0 + WIDE_FX_REACH(x0, dx);
            r[11] = y0 + dy;
            r[12] = x0;
            r[13] = y0 + dy;
            sgl_cmd_dma(r, (SGL_DEPTH0 << 16) - 0x10000);
            dx += 640;
        }
        dy += 400;
    }
}

/* the sparks' set-up: 32 places ((r - 0x8000) 80, (r - 0x8000) 40, r 40) and turns (random), 4 quads (4i, 4i + 1,
 * 4i + 3, 4i + 2) on 16 points, the object, the attributes (sort 71, textures B / A [1] alternating, 0x14A0, 0x4100,
 * flip 2), and the points of quad i: (x, y, 0), (x + 1, y + 1, -10), (x - 1, y - 1, -20), (x, y, -40) with x = -50.0 +
 * 25.0 i and y = -20 r */
ORIG(0x0604B75C) void e24_init2(void)
{
    s32 i, x, y, b;
    EfPoly *q;
    EfAttr *t;
    s32 (*p)[3] = E24_SPTS;
    for (i = 0; i <= 31; i++) {
        E24_PARTS[i][0] = (sgl_rand16() - 0x8000) * 80;
        E24_PARTS[i][1] = (sgl_rand16() - 0x8000) * 40;
        E24_PARTS[i][2] = sgl_rand16() * 40;
        E24_PANG[i] = sgl_rand16();
    }
    for (i = 0; i <= 3; i++) {
        b = (s16)(i << 2);
        q = &E24_SPOLY[i];
        q->norm[0] = 0;
        q->norm[1] = 0;
        q->norm[2] = 0;
        q->v[0] = b;
        q->v[1] = b + 1;
        q->v[2] = b + 3;
        q->v[3] = b + 2;
    }
    E24_SOBJ->pts = (u32)E24_SPTS;
    E24_SOBJ->npts = 16;
    E24_SOBJ->polys = (u32)E24_SPOLY;
    E24_SOBJ->npolys = 4;
    E24_SOBJ->attrs = (u32)E24_SATTR;
    for (i = 0; i <= 3; i++) {
        t = &E24_SATTR[i];
        t->flag = 1;
        t->sort = 71;
        t->tex = (i & 1) ? E24_TA[1] : E24_TB[1];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    x = -0x320000;
    for (i = 0; i <= 3; i++) {
        y = sgl_rand16() * -20;
        p[4 * i][0] = x;
        p[4 * i][1] = y;
        p[4 * i][2] = 0;
        p[4 * i + 1][0] = x + 0x10000;
        p[4 * i + 1][1] = y + 0x10000;
        p[4 * i + 1][2] = -0xA0000;
        p[4 * i + 2][0] = x - 0x10000;
        p[4 * i + 2][1] = y - 0x10000;
        p[4 * i + 2][2] = -0x140000;
        p[4 * i + 3][0] = x;
        p[4 * i + 3][1] = y;
        p[4 * i + 3][2] = -0x280000;
        x += 0x190000;
    }
}

/* the sparks drawn: at the near side's point (y, z only), each of the 32 pushed, moved by (0, 5n - 0.0x.. n n, n 4 + n n)
 * of n = (3 calls + 15 i) % 32 (A = n 0x40000 + 0x4CCC n n, B = 5 n 0x10000 - 0xCCC n n: translate (0, B, A)), put at
 * its place, turned by its angle (+0x100 a call) and scaled (n 0x400 + 0x8000, n 0x800 + 0x3333) */
ORIG(0x0604B928) void e24_draw(void)
{
    s32 buf[3];
    s32 i, n, sq, a, b;
    u8 *m;
    E24_C288++;
    m = EF_SIDE0;
    if (!m || !F8(m, 0x105))
        return;
    ef_near_point(buf);
    sgl_translate(0, buf[1], buf[2]);
    for (i = 0; i <= 31; i++) {
        n = (3 * E24_C288 + 15 * i) & 31;
        sq = n * n;
        a = (n << 18) + 0x4CCC * sq;
        b = (5 * n << 16) - 0xCCC * sq;
        s1st_15620();
        sgl_translate(0, b, a);
        sgl_translate(E24_PARTS[i][0], E24_PARTS[i][1], E24_PARTS[i][2]);
        E24_PANG[i] += 0x100;
        sgl_rot_z(E24_PANG[i]);
        sgl_matrix_scale((n << 10) + 0x8000, (n << 10) + 0x8000, (n << 11) + 0x3333);
        sgl_cmd_queue_obj((u32)E24_SOBJ);
        s1st_15650();
    }
}

/* the 256 colours (E24_PAL256) of the texture jobs, brightened by d (e30_palette's kin): k = i & 127 (variant 4: folded,
 * 127 - k below 64); red k - 96 (above 96), green 2 (k - 96), blue 3 (k - 80) / 2, each clamped to 0-31; variants 1 and
 * 2: red 20 + 10 sin(k x 0x400), blue 16 + that, green red (bit 0 flipped on odd i); variant 3: red 16 (1.0 + cos (k x
 * 0x800)), green and blue 16 (1.0 + cos / sin (k x 0x400)); + d, clamped, bit 15; the first 128 to CRAM 0x180; then a
 * table of 256 colour pairs: for the colour n = (j + the jobs' phase) % 128 brighter than 0x4CCB (fx_lum) the index
 * 0x180 + n in both bytes, else 0 */
ORIG(0x0604C0C0) void e24_palette(s32 d)
{
    s32 i, k, r, g, b, ang, j, n, v;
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
        if ((u32)(ef_variant - 1) <= 1) {
            v = sgl_mulfx(10, sgl_sin((s16)(k << 10)));
            r = v + 20;
            g = r;
            b = v + 16;
            if (i & 1)
                g = 1 ^ r;
        }
        if (ef_variant == 3) {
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
        E24_PAL256[i] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E24_PAL256, 0x180, 0x80);
    for (j = 0; j <= 255; j++) {
        n = (j + E24_JPH) & 127;
        if (fx_lum(E24_PAL256[n]) > 0x4CCB)
            E24_MAP[j] = (0x180 + n) | (0x180 + n) << 8;
        else
            E24_MAP[j] = 0;
    }
}

/* the flicker job's callback (rec, n): the first call (n = 0) clears the 256 pairs and sets the first one's first half to
 * (r & 15) 128, and fills the second table (0xFF, 0x400; 0xC8 for the first 16, 0xFA / 16 past 239); every other call
 * two flickers: two neighbouring second halves (random places 240-255) and two neighbouring first halves (240-254)
 * set to (r & 31) 64 + 0xD80 */
ORIG(0x0604C29C) void e24_flicker(u32 rec, s32 n)
{
    s32 i, j, k, a, b;
    if (n == 0) {
        for (i = 0; i <= 255; i++) {
            if (i == 0)
                E24_FLK1[i * 2] = (sgl_rand16() & 15) << 7;
            else
                E24_FLK1[i * 2] = 0;
            E24_FLK1[i * 2 + 1] = 0;
        }
        for (j = 0; j <= 255; j++) {
            E24_FLK2[j * 2] = 0xFF;
            E24_FLK2[j * 2 + 1] = 0x400;
            if (j > 0xEF) {
                E24_FLK2[j * 2] = 0xFA;
                E24_FLK2[j * 2 + 1] = 16;
            }
            if (j <= 15)
                E24_FLK2[j * 2] = 0xC8;
        }
        return;
    }
    for (k = 0; k <= 1; k++) {
        a = (sgl_rand16() & 15) + 0xF0;
        E24_FLK1[(a & 255) * 2 + 1] = (sgl_rand16() & 31) * 64 + 0xD80;
        E24_FLK1[((a + 1) & 255) * 2 + 1] = (sgl_rand16() & 31) * 64 + 0xD80;
        b = (sgl_rand16() & 30) + 0xF0;
        E24_FLK1[(b & 255) * 2] = (sgl_rand16() & 31) * 64 + 0xD80;
        E24_FLK1[((b + 1) & 255) * 2] = (sgl_rand16() & 31) * 64 + 0xD80;
    }
}

/* the start (stub 0; blocks 22 and 30's kind): the overlay, the two 32 x 62 textures (A, B), their VDP1 addresses into the
 * DSP jobs, the flicker job and the two texture jobs, the 60-row part and four 15-row strips of each, then three ring
 * objects (16 quads (j, j + 1, j + 18, j + 17) on 34 points: 17 on a circle of radius tab[n], 17 on tab[n + 1], sort 71
 * for the first ring, 70 for the others, textures A / B alternating), the colours (-32), the light, the model ramp,
 * the sparks, zoom 65 and a sound */
ORIG(0x0604C3EC) s32 e24_start(void)
{
    s32 n, i, j, ang, rad;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (E24_STARTED)
        return -1;
    E24_STARTED = 1;
    ef_start(EF_CODE);
    e24_screen_init();
    F8(EF_SCENE, 26) = 1;
    E24_TA[0] = ef_handle_new();
    s1st_tex_set(E24_TA[0], 32, 62, 2, 0, 16);
    E24_TB[0] = ef_handle_new();
    s1st_tex_set(E24_TB[0], 32, 62, 2, 0, 16);
    F32(E24_JOB_TA, 48) = s1st_tex_addr(E24_TA[0]);
    F32(E24_JOB_TB, 48) = s1st_tex_addr(E24_TB[0]);
    ef_dsp_new(17, E24_JOB_A, (u32)e24_flicker, 1);
    s1st_dsp_job_chain(34, E24_JOB_TA, 0);
    s1st_dsp_job_chain(34, E24_JOB_TB, 0);
    E24_TA[1] = ef_handle_new();
    ef_tex_part(E24_TA[1], E24_TA[0], 0, 60, 2);
    E24_TB[1] = ef_handle_new();
    ef_tex_part(E24_TB[1], E24_TB[0], 0, 60, 2);
    for (i = 0; i <= 3; i++) {
        E24_TA[i + 2] = ef_handle_new();
        ef_tex_part(E24_TA[i + 2], E24_TA[0], 15 * i, 15, 2);
    }
    for (i = 0; i <= 3; i++) {
        E24_TB[i + 2] = ef_handle_new();
        ef_tex_part(E24_TB[i + 2], E24_TB[0], 15 * i, 15, 2);
    }
    for (n = 0; n <= 2; n++) {
        for (j = 0; j <= 15; j++) {
            q = &E24_RPOLY[n * 16 + j];
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 18;
            q->v[3] = j + 17;
        }
        o = &E24_OBJS[n];
        o->pts = (u32)E24_RPTS[n * 34];
        o->npts = 34;
        o->polys = (u32)&E24_RPOLY[n * 16];
        o->npolys = 16;
        o->attrs = (u32)&E24_RATTR[n * 16];
        for (j = 0; j <= 15; j++) {
            t = &E24_RATTR[n * 16 + j];
            t->flag = 1;
            t->sort = n ? 70 : 71;
            t->tex = (j & 1) ? E24_TB[1] : E24_TA[1];
            t->atr = 0x14A8;
            t->col = 0xC210;
            t->gou = 0;
            t->dir = 34;
            q = &E24_RPOLY[n * 16 + j];
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 18;
            q->v[3] = j + 17;
        }
        for (j = 0; j <= 16; j++) {
            ang = (s16)(j * 0x1000);
            rad = E24_RADII[n];
            E24_RPTS[n * 34 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
            rad = E24_RADII[n];
            E24_RPTS[n * 34 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
            E24_RPTS[n * 34 + j][1] = 0;
            rad = E24_RADII[n + 1];
            E24_RPTS[n * 34 + 17 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
            rad = E24_RADII[n + 1];
            E24_RPTS[n * 34 + 17 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
            E24_RPTS[n * 34 + 17 + j][1] = 0;
        }
    }
    e24_palette(-32);
    ef_light_set(0xB333, 0xB333, 0x6666);
    ef_ramps_fn(fx_ramp_stone);
    e24_init2();
    ef_zoom_to(65);
    ef_sound_once(0x25C, 2);
    return 0;
}

/* the frame task: the flash first, then block 22's light and texture-job palette (the second colour table), the camera
 * looked through, the sparks (stages above 8), the stages (0: the circle complete; 1: next; 2: the model drawn slice
 * by slice, then freed; 3: the creature's model made; 4: turned, placed and given its animation (48 in variant 1, else
 * 64); 5: wait for the animation; 6: fx_items_stone; 7: grey colours and grow (the palette 2n - 32, a white fade at
 * n = 30, then a sine scale 0.5 -> 1.0 and the sound 0x25D; the model placed 9.0 up and 150 back, 7.0 big; 8: the
 * sound and 9; 9: 60 frames, then the effect's moment; 10: the scene's step, back to 9 for 30 frames), the camera */
ORIG(0x0604C838) void e24_main_task(void)
{
    s32 buf[15];
    s16 col[6];
    s32 s, a, t, n;
    u8 *m;
    e24_flash();
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = E24_LC[0] + sgl_mulfx(sgl_cos((s16)(E24_A << 12)), 0x640000);
    F32(EF_SCENE, 20) = E24_LC[1] + sgl_mulfx(sgl_sin((s16)(E24_A << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    E24_A++;
    if (E24_WARM <= 2)
        E24_WARM++;
    if (E24_WARM == 3)
        E24_WARM = 4;
    else if (E24_WARM == 4) {
        E24_JPH = E24_FR;
        E24_FR++;
    }
    F32(E24_JOB_TB, 4) = (u32)E24_MAP + 4 * (E24_JPH & 63);
    F32(E24_JOB_TA, 4) = (u32)E24_MAP + 4 * (E24_JPH & 63);
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if ((u32)E24_S > 8)
        e24_draw();
    s1st_15650();
    s = E24_S;
    if ((u32)s <= 10) {
        if (s == 0) {
            if (ef_circle_t > 15) {
                E24_S = 1;
                ef_keep_side0();
                x014_preload(0x20C3);
            }
        } else if (s == 1) {
            E24_S = 2;
        } else if (s == 2) {
            if (fx_vis_slice()) {
                E24_S = 3;
                x014_side_free(0);
            }
        } else if (s == 3) {
            x014_side_new(0, ef_keep_unit, 0x20C3, 0, 1);
            E24_S = 4;
        } else if (s == 4) {
            m = EF_SIDE0;
            if (m && F8(m, 0x105)) {
                E24_S = 5;
                F8(EF_SIDE0, 0x103) = 0;
                x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
                x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1], ef_centre[2]);
                x014_model_scale(EF_SIDE0, 0, 0, 0);
                x014_anim_load(EF_SIDE0, ef_variant == 1 ? 48 : 64);
            }
        } else if (s == 5) {
            if (!MEMS16(X014_VAR(116))) {
                F8(EF_SIDE0, 0x100) = 1;
                E24_S = 6;
                E24_CNT = 60;
            }
        } else if (s == 6) {
            fx_items_stone();
            E24_S = 7;
        } else if (s == 7) {
            n = E24_N7;
            if (n <= 30) {
                e24_palette(2 * n - 32);
                if (n == 30) {
                    col[0] = 0xFF;
                    col[1] = 0xFF;
                    col[2] = 0xFF;
                    col[3] = 0;
                    col[4] = 0;
                    col[5] = 0;
                    s1st_fade(95, 1, col);
                    s1st_fade(95, 90, col + 3);
                    fx_items_stone();
                }
                fx_stone_ramps();
                fx_stone_fade(0x10000);
                sgl_word416_f1(3);
            } else {
                if (n == 40)
                    sgl_word416_f1(1);
                fx_stone_ramps();
                t = sgl_sin((s16)(E24_A3 - 0x4000));
                t = t / 2 + 0x8000;
                E24_A3 += 0x1B4;
                if (E24_A3 > 0x3FFF && !E24_SND) {
                    E24_SND = 1;
                    s1st_sound(0x25D);
                }
                if (E24_A3 > 0x7FFF) {
                    t = 0x10000;
                    E24_S = 8;
                    e24_palette(8);
                }
                fx_stone_fade(t);
            }
            E24_N7++;
            x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1] + 0x5A0000, ef_centre[2] - 0x960000);
            x014_model_scale(EF_SIDE0, 0x70000, 0x70000, 0x70000);
        } else if (s == 8 || s == 9) {
            if (s == 8) {
                s1st_sound(0x21B);
                E24_S = 9;
            }
            ef_keep_preload();
            ef_stage_requeue();
            ef_fit_far();
            if (--E24_CNT == 0) {
                x014_effect_done();
                E24_S = 10;
            }
        } else {
            if (ef_scene_step() < 0) {
                E24_S = 9;
                ef_ramps_fn(fx_ramp_stone);
                E24_CNT = 30;
            }
        }
    }
    x014_fit_clear();
    if (E24_S != 7) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105)) {
            x014_cam_point(m, buf + 3, 2);
            x014_fit_add(buf + 3, 0x280000);
        }
    }
    s = E24_S;
    if ((u32)s <= 2 || (u32)(s - 5) <= 3 || s == 7) {
        if (s == 7) {
            m = EF_SIDE0;
            if (m && F8(m, 0x105)) {
                if (x014_part_count(m, 9)) {
                    x014_model_pt(EF_SIDE0, 9, buf + 6);
                    buf[7] += -0x50000;
                    x014_fit_add(buf + 6, 0);
                } else
                    ef_fit_near();
                ef_cam_clamp(0, 0xB60, 0x71C7, -0x7D2);
                x014_cam_fit(-0x190000);
            } else {
                ef_fit_near();
                ef_cam_clamp(-0x1555, 0x888, 0x71C7, 0x7D2);
                x014_cam_fit(0);
            }
        } else {
            if ((u32)s <= 2)
                ef_fit_near();
            else if (s == 8)
                ef_fit_far();
            ef_cam_clamp(-0x1555, 0x888, 0x71C7, 0x7D2);
            x014_cam_fit(0);
        }
    } else if ((u32)(s - 9) <= 1) {
        x014_cam_point(EF_SIDE0, buf + 12, 2);
        a = 0;
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            x014_cam_point(EF_FAR, buf + 9, 2);
            x014_fit_add(buf + 9, F32(EF_FAR, 0x84));
            x014_fit_add(buf + 9, 0x140000);
            a = (s16)ef_angle_y(buf + 9, buf + 12);
        }
        E24_ANG += 0x16C;
        a = (s16)sgl_mulfx(sgl_cos((s16)E24_ANG), a);
        if (a > 0)
            a = (s16)(a / 2);
        x014_fit_angles(a, E24_ANG);
        x014_cam_fit(0);
    }
    ef_cam_ease(0x1999, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    if ((u32)(E24_S - 9) <= 1) {
        col[0] = -70;
        col[1] = -70;
        col[2] = -70;
        if (s1st_random(100) <= 39)
            t = sgl_rand16() & 127;
        else
            t = 0;
        col[0] = t;
        col[1] = t;
        col[2] = t;
        s = E24_FADEC;
        if (s & 1) {
            col[2] = 0x80 | t;
            col[1] = col[2];
        }
        col[2] = col[2] / 8;
        col[1] = col[1] / 8;
        col[0] = t >> 3;
        E24_FADEC = s + 1;
        s1st_fade(95, 1, col);
    }
}

/* the end (stub 2): the creature put at the near side's place and its scale back, the frame task and the hook removed, the
 * kept model put back (ef_keep_restore), wait for the model, the fade */
ORIG(0x0604CFFC) s32 e24_end(void)
{
    u8 *m;
    x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1], ef_centre[2]);
    x014_model_scale(EF_SIDE0, 0x10000, 0x10000, 0x10000);
    s1st_task_remove((u32)e24_main_task);
    s1st_hook_reset();
    ef_keep_restore();
    PC_WAIT_DECL(pcw2)
    while (PC_WAIT_WHILE(pcw2, "e24_end", !(m = EF_SIDE0) || !F8(m, 0x105)))
        s1st_frame_wait(1);
    ef_end_fade();
    return 0;
}
