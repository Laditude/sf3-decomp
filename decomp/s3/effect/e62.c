/* A summon's effect (EFFECT.BIN block 62; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the near
 * side's model is kept (ef_keep_side0) and swapped for the creature's (model 0x2082, or 0x20C9 for the other variants),
 * which rises out of a magic ring on the floor (a ring of 33 points over 33 more, 32 quads, drawn by e62_ring_draw
 * with a growing wobble) and is lowered back into it again; the creature then plays its animation (48 or 64). Variant
 * 1 draws six turned discs of eight rays (e62_rays_draw, 40 quads on 48 points, in two flickering 64 x 62 textures'
 * ten-strip copies), the others a spiral ribbon of 16 quads (e62_ribbon_draw); the scene's light circles round the
 * model. Two 128-colour palettes (e62_pal; CRAM 0x100 and 0x180) are built per variant, and e62_ramp is the colour
 * ramp the block gives the model (ef_ramps_fn). The start (stub 0) makes the textures, the DSP jobs and the objects;
 * the frame task is a stage machine (0: the near side's model kept and the creature's file queued; 1: 25 frames and
 * the ring on; 2: the ring up; 3: the creature in place; 4: the ring down; 5: its animation; 6: the effect starts;
 * 7: its moment; 8-11: the ring up again, the near side's own model back, the ring down); the end (stub 2) waits for
 * the flag the last stage sets. */
#include "effect.h"

#define x014_anim_load  CALLF(0x06088018, void, (u8 *, s32))   /* export 2: a model's animation file set (48 / 64) */
#define E62_RUN         MEMS16(X014_VAR(116))       /* X014's flag: the near side's turn / animation going */

#define E62_Y           (*(s32 *)0x0604CB20)        /* the ring's height (0 - 70.0) */
#define E62_RING_T      (*(s32 *)0x0604CB24)        /* e62_ring_draw's calls */
#define E62_RAYS_T      (*(s32 *)0x0604CB28)        /* e62_rays_draw's calls (the discs grow to 30) */
#define E62_RAYS_SPIN   (*(s16 *)0x0604CB2C)        /* the rays' turn (+0xA8 a frame) */
#define E62_RIB_T       (*(s32 *)0x0604CB30)        /* e62_ribbon_draw's calls */
#define E62_STARTED     (*(s8 *)0x0604CB34)         /* the start ran (once only) */
#define E62_Z           (*(s32 *)0x0604CB38)        /* the camera's phase (0 near side, 1 + the model's size, 2 both) */
#define E62_S           (*(s32 *)0x0604CB3C)        /* the stage */
#define E62_RING_ON     (*(s8 *)0x0604CB40)         /* the ring is drawn */
#define E62_RAYS_ON     (*(s8 *)0x0604CB41)         /* the rays are drawn (variant 1) */
#define E62_RIB_ON      (*(s8 *)0x0604CB42)         /* the ribbon is drawn (the others) */
#define E62_DONE        (*(s8 *)0x0604CB43)         /* the last stage ran (the end waits for it) */
#define E62_N1          (*(s32 *)0x0604CB44)        /* stage 1's frames */
#define E62_N7          (*(s32 *)0x0604CB48)        /* stage 7's frames */
#define E62_N8          (*(s32 *)0x0604CB4C)        /* stage 8's frames */
#define E62_RAYS_A      (*(s32 *)0x0604CB50)        /* the light's angle (x 0x1000) while the rays are drawn */
#define E62_RIB_A       (*(s32 *)0x0604CB54)        /* and while the ribbon is */
#define E62_NEAR        ((s32 *)0x0604F480)         /* the near side's point (ef_near_point) */
#define E62_LC          ((s32 *)0x0604F4A4)         /* the light's circle's centre (x, z) */
#define E62_MID         ((s32 *)0x0604F910)         /* the near side's centre (x014_model_mid) */
#define E62_TEX         ((u16 *)0x0604D048)         /* [0] texture A (64 x 62), [1] B, [2] A's 32 x 32 part, [3] B's */
#define E62_TA          ((u16 *)0x0604D050)         /* six 32 x 124 handles: [0] the texture, [1-5] its 24-row strips */
#define E62_TB          ((u16 *)0x0604D060)         /* and a second six */
#define E62_PAL1        ((u16 *)0x0604D070)         /* 128 colours (CRAM 0x100) and the map for them */
#define E62_MAP1        ((u16 *)0x0604FE60)
#define E62_PAL2        ((u16 *)0x0604D270)         /* (CRAM 0x180) */
#define E62_MAP2        ((u16 *)0x0604FC40)
#define E62_JOB_A       0x0604CA08                  /* DSP job: the flicker (fx_dsp_flicker4) */
#define E62_JOB_TA      0x0604CA30                  /* texture A's (34; +48 its VDP1 address) */
#define E62_JOB_TB      0x0604CA6C                  /* B's */
#define E62_JOB_SA      0x0604CAA8                  /* the 32 x 124 texture's */
#define E62_JOB_SB      0x0604CAE4                  /* the second's */
#define E62_RING_OBJ    ((EfObj *)0x0604F630)       /* 66 points, 32 quads */
#define E62_RING_PTS    ((s32 (*)[3])0x0604F920)
#define E62_RING_POLY   ((EfPoly *)0x06050060)
#define E62_RING_ATTR   ((EfAttr *)0x06050840)
#define E62_RAYS_OBJ    ((EfObj *)0x0604F830)       /* 48 points, 40 quads */
#define E62_RAYS_PTS    ((s32 (*)[3])0x06050600)
#define E62_RAYS_POLY   ((EfPoly *)0x060502E0)
#define E62_RAYS_ATTR   ((EfAttr *)0x0604F650)
#define E62_RIB_OBJ     ((EfObj *)0x0604FE40)       /* 32 points, 16 quads */
#define E62_RIB_PTS     ((s32 (*)[3])0x0604F4B0)
#define E62_RIB_POLY    ((EfPoly *)0x060509C0)
#define E62_RIB_ATTR    ((EfAttr *)0x0604F850)

/* the model's colour ramp (ef_ramps_fn): a colour for k; variant 1 grey up to 13 (k / 8 in all three channels), then
 * k / 8 and k / 4 in two of them, then a violet (31 in the third); the others (k even / odd) 3k/2 clamped, k, ... */
ORIG(0x0604B0AC) s32 e62_ramp(s32 k)
{
    s32 a, c;
    if (ef_variant == 1) {
        if (k <= 13) {
            a = (k / 8) & 31;
            return (a << 10 | a << 5 | a) | 0x8000;
        }
        if (k <= 27) {
            a = (k / 4) & 31;
            return (((k / 8) & 31) << 10 | a << 5 | a) | 0x8000;
        }
        return (((k / 2) & 31) << 10 | (k & 31) << 5) | 0x801F;
    }
    if (ef_variant == 2) {
        if (!(k & 1)) {
            c = k * 3 / 2;
            if (c > 31)
                c = 31;
            c &= 31;
            return (c << 10 | c << 5 | (k & 31)) | 0x8000;
        }
        return ((k & 31) << 10 | ((k * 3 / 4) & 31) << 5 | ((k / 2) & 31)) | 0x8000;
    }
    if (!(k & 1)) {
        c = k * 3 / 2;
        if (c > 31)
            c = 31;
        c &= 31;
        return (c << 10 | (k & 31) << 5 | (k & 31)) | 0x8000;
    }
    return ((k & 31) << 10 | ((k / 2) & 31) << 5 | ((k / 4) & 31)) | 0x8000;
}

/* the two 128-colour palettes, per variant (x clamped to 0-31 each; a colour of 0 stays 0, the others get bit 15; the
 * map holds, for each colour that is not 0, index pairs (i - 1, i) / (i + 128, i + 127) in a halfword). The first
 * (CRAM 0x100): variant 1 (i - 80, i - 88, i - 72) in bits 10, 5, 0; the others (i - 72, i - 88, i - 88). The second
 * (CRAM 0x180): b = 2 i - 192, t = (3 i - 255) / 2, u = i - 96 (0 up to 96): variant 1 (u, b, t), 2 (t, u, b), 3 (t, b, u),
 * the others no colour. The argument is not read */
#define E62_CL(x)   ((x) < 0 ? 0 : (x) > 31 ? 31 : (x))
ORIG(0x0604B228) void e62_pal(s32 unused)
{
    s32 i, c, x, y, z, t;
    for (i = 0; i <= 127; i++) {
        x = i - 72;
        y = i - 88;
        if (ef_variant == 1) {
            z = i - 80;
            c = E62_CL(z) << 10 | E62_CL(y) << 5 | E62_CL(x);
        } else
            c = E62_CL(x) << 10 | E62_CL(y) << 5 | E62_CL(y);
        c = (c | 0x8000) == 0x8000 ? 0 : (c | 0x8000);
        E62_PAL1[i] = c;
        E62_MAP1[i] = c ? (i ? (i << 8 | (i - 1)) : (i << 8 | i)) : 0;
    }
    s1st_cram_queue((u32)E62_PAL1, 0x100, 0x80);
    for (i = 0; i <= 127; i++) {
        x = i * 2 - 192;
        y = i * 3 - 255;
        t = y / 2;
        z = i > 96 ? i - 96 : 0;
        if (ef_variant == 1)
            c = E62_CL(z) << 10 | E62_CL(x) << 5 | E62_CL(t);
        else if (ef_variant == 2)
            c = E62_CL(t) << 10 | E62_CL(z) << 5 | E62_CL(x);
        else if (ef_variant == 3)
            c = E62_CL(t) << 10 | E62_CL(x) << 5 | E62_CL(z);
        else
            c = 0;
        c = (c | 0x8000) == 0x8000 ? 0 : (c | 0x8000);
        E62_PAL2[i] = c;
        E62_MAP2[i] = c ? ((i + 128) | (i + 127) << 8) : 0;
    }
    s1st_cram_queue((u32)E62_PAL2, 0x180, 0x80);
}

/* the ring object: 32 quads over 66 points (0..32 the first circle, 33..65 the second), textures A and B alternating */
ORIG(0x0604B5F8) void e62_ring_init(void)
{
    s32 i;
    for (i = 0; i <= 31; i++) {
        E62_RING_ATTR[i].flag = 1;
        E62_RING_ATTR[i].sort = 71;
        E62_RING_ATTR[i].tex = (i & 1) ? E62_TEX[1] : E62_TEX[0];
        E62_RING_ATTR[i].atr = 0x14A0;
        E62_RING_ATTR[i].col = 0x4100;
        E62_RING_ATTR[i].gou = 0;
        E62_RING_ATTR[i].dir = 2;
        E62_RING_POLY[i].v[0] = i + 34;
        E62_RING_POLY[i].v[1] = i + 33;
        E62_RING_POLY[i].v[2] = i;
        E62_RING_POLY[i].v[3] = i + 1;
    }
    E62_RING_OBJ->pts = (u32)E62_RING_PTS;
    E62_RING_OBJ->npts = 66;
    E62_RING_OBJ->polys = (u32)E62_RING_POLY;
    E62_RING_OBJ->npolys = 32;
    E62_RING_OBJ->attrs = (u32)E62_RING_ATTR;
}

/* the ring: 33 points of the first circle (radius 18.0, the angle j x 0x800 + the frame x 0x100, wobbling by 0.1875
 * cos (3 x frame x 0x100)) at y 0 and 33 of the second (no wobble, y = -the ring's height); at the model's centre (x,
 * z), variant 1 doubled in size; the frame count up */
ORIG(0x0604B6C0) void e62_ring_draw(void)
{
    s32 i, a, w[3];
    s32 (*p)[3] = E62_RING_PTS;
    for (i = 0; i <= 32; i++) {
        a = (s16)(i * 0x800 + (E62_RING_T << 8));
        p[i][0] = sgl_mulfx(sgl_cos((s16)(a + sgl_mulfx(sgl_cos((s16)(E62_RING_T * 3 << 8)), 0x3000))), 0x120000);
        p[i][2] = sgl_mulfx(sgl_sin((s16)(a + sgl_mulfx(sgl_cos((s16)(E62_RING_T * 3 << 8)), 0x3000))), 0x120000);
        p[i][1] = 0;
        p[i + 33][0] = sgl_mulfx(sgl_cos(a), 0x120000);
        p[i + 33][2] = sgl_mulfx(sgl_sin(a), 0x120000);
        p[i + 33][1] = -E62_Y;
    }
    w[0] = E62_MID[0];
    w[1] = 0;
    w[2] = E62_MID[2];
    s1st_15620();
    sgl_translate(w[0], w[1], w[2]);
    if (ef_variant == 1)
        sgl_matrix_scale(0x20000, 0x20000, 0x20000);
    sgl_cmd_queue_obj((u32)E62_RING_OBJ);
    s1st_15650();
    E62_RING_T++;
}

/* the rays' object: 6 rings of 8 points (radius 15.0, ring k at y = -25.0 k), 40 quads between neighbouring rings
 * (a quad: point m of ring n + 8, m + 1 mod 8 + 8, the same without the 8, m), textures from the two six-handle
 * tables (ring 5 - n) alternating */
ORIG(0x0604B83C) void e62_rays_init(void)
{
    s32 i, j, k, n, m, a;
    for (i = 0; i <= 39; i++) {
        n = i / 8 * 8;
        m = i - n;
        E62_RAYS_POLY[i].v[3] = n + m;
        E62_RAYS_POLY[i].v[2] = n + (m + 1) % 8;
        E62_RAYS_POLY[i].v[1] = n + (m + 1) % 8 + 8;
        E62_RAYS_POLY[i].v[0] = n + m % 8 + 8;
    }
    E62_RAYS_OBJ->pts = (u32)E62_RAYS_PTS;
    E62_RAYS_OBJ->npts = 48;
    E62_RAYS_OBJ->polys = (u32)E62_RAYS_POLY;
    E62_RAYS_OBJ->npolys = 40;
    E62_RAYS_OBJ->attrs = (u32)E62_RAYS_ATTR;
    for (i = 0; i <= 39; i++) {
        E62_RAYS_ATTR[i].flag = 1;
        E62_RAYS_ATTR[i].sort = 71;
        if (!(i & 1))
            E62_RAYS_ATTR[i].tex = E62_TA[5 - i / 8];
        else
            E62_RAYS_ATTR[i].tex = E62_TB[5 - i / 8];
        E62_RAYS_ATTR[i].atr = 0x14A0;
        E62_RAYS_ATTR[i].col = 0x4100;
        E62_RAYS_ATTR[i].gou = 0;
        E62_RAYS_ATTR[i].dir = 2;
    }
    for (k = 0; k <= 5; k++) {
        a = 0;
        for (j = 0; j <= 7; j++) {
            E62_RAYS_PTS[k * 8 + j][1] = -k * 0x190000;
            E62_RAYS_PTS[k * 8 + j][0] = sgl_mulfx(sgl_cos((s16)a), 0xF0000);
            E62_RAYS_PTS[k * 8 + j][2] = sgl_mulfx(sgl_sin((s16)a), 0xF0000);
            a += 0x2000;
        }
    }
}

/* the rays: six discs of eight points, each turned (x then y) and put through the matrix (a point through cos, 0,
 * sin of its angle), then, if above the plane (y >= 0), lowered by 2.0 (cos (y/8) - 1.0); after each disc a
 * translation up by half the viewing scale; the discs grow for 30 frames (scale 0x888 per frame); jittered scales */
ORIG(0x0604BA00) void e62_rays_draw(void)
{
    s32 f, sc, k, j, off, a, c, s, t, r1, r2;
    s32 *p;
    if (E62_RAYS_T <= 29)
        E62_RAYS_T++;
    sc = 0x888 * E62_RAYS_T;
    f = ef_view(2, 0);
    sgl_rot_x(0x4000);
    sgl_rot_y(E62_RAYS_SPIN);
    off = 0;
    for (k = 0; k <= 5; k++) {
        s1st_15620();
        sgl_matrix_scale(sc, sc, sc);
        r1 = sgl_rand16();
        r2 = sgl_rand16();
        sgl_matrix_scale(off + r2, 0, off + r1);
        a = 0;
        for (j = 0; j <= 7; j++) {
            p = E62_RAYS_PTS[k * 8 + j];
            s = sgl_sin((s16)a);
            c = sgl_cos((s16)a);
            sgl_transform_point(c, 0, s, p);
            if (p[1] >= 0)
                p[1] = sgl_mulfx(0x20000, sgl_cos((s16)(p[1] >> 3)) - 0x10000);
            a += 0x2000;
        }
        s1st_15650();
        t = sgl_mulfx(f, sc);
        sgl_translate(0, t / 2 + sgl_rand16(), 0);
        off += 0xC0000;
    }
    s1st_15650();
    s1st_15620();
    sgl_cmd_queue_obj((u32)E62_RAYS_OBJ);
    s1st_15650();
    E62_RAYS_SPIN += 0xA8;
}

/* the ribbon's object: 16 steps of 2 points (a circle in x-y, step n at angle n x 0x1000, radii 20.0 and 21.0, z 0 and
 * 5.0), 16 quads (2n, 2n + 1, (2n + 2 mod 32) + 1, 2n + 2 mod 32), textures D04E / D04C alternating */
ORIG(0x0604BB90) void e62_ribbon_init(void)
{
    s32 i, j, k, r, z, a, m;
    for (i = 0; i <= 15; i++) {
        m = i * 2;
        E62_RIB_POLY[i].v[0] = m;
        E62_RIB_POLY[i].v[1] = m + 1;
        E62_RIB_POLY[i].v[2] = (m + 2) % 32 + 1;
        E62_RIB_POLY[i].v[3] = (m + 2) % 32;
    }
    E62_RIB_OBJ->pts = (u32)E62_RIB_PTS;
    E62_RIB_OBJ->npts = 32;
    E62_RIB_OBJ->polys = (u32)E62_RIB_POLY;
    E62_RIB_OBJ->npolys = 16;
    E62_RIB_OBJ->attrs = (u32)E62_RIB_ATTR;
    for (i = 0; i <= 15; i++) {
        E62_RIB_ATTR[i].flag = 1;
        E62_RIB_ATTR[i].sort = 70;
        if (!(i & 1))
            E62_RIB_ATTR[i].tex = E62_TEX[3];
        else
            E62_RIB_ATTR[i].tex = E62_TEX[2];
        E62_RIB_ATTR[i].atr = 0x14A0;
        E62_RIB_ATTR[i].col = 0x4100;
        E62_RIB_ATTR[i].gou = 0;
        E62_RIB_ATTR[i].dir = 2;
    }
    a = 0;
    for (k = 0; k <= 15; k++) {
        z = 0;
        for (j = 0; j <= 1; j++) {
            r = (j << 16) + 0x140000;
            E62_RIB_PTS[k * 2 + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E62_RIB_PTS[k * 2 + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
            E62_RIB_PTS[k * 2 + j][2] = z;
            z += 0x50000;
        }
        a += 0x1000;
    }
}

/* the ribbon: 16 copies of the object, copy n scaled by (the frame count up to 20 / 20), turned about z by 0xF00 n +
 * 0x1400 x frames, moved along z and stretched by w = ((frames + 5 n) mod 60) x 0x28F; the frame count up */
ORIG(0x0604BD0C) void e62_ribbon_draw(void)
{
    s32 u = 0x10000, n, w, ang = 0;
    if (E62_RIB_T <= 19)
        u = (E62_RIB_T << 16) / 20;
    for (n = 0; n <= 15; n++) {
        w = ((E62_RIB_T + n * 5) % 60) * 0x28F;
        (void)ef_view(2, 1);
        sgl_matrix_scale(u, u, u);
        sgl_rot_z((s16)(ang + E62_RIB_T * 0x1400));
        sgl_translate(0, 0, w * 0xF0);
        sgl_matrix_scale(w, w, 0);
        sgl_cmd_queue_obj((u32)E62_RIB_OBJ);
        ang += 0xF00;
        s1st_15650();
    }
    E62_RIB_T++;
}

/* the start (stub 0): the first call only (-1 after); the effect's hit wait, the scene's flag +26, two 64 x 62 textures
 * A and B with 32 x 32 parts, two 32 x 124 textures with five 24-row strips each, the flicker's DSP job
 * (fx_dsp_flicker4), the palettes, the near side's centre, the objects, the zoom to 40 degrees and the lights; 0 */
ORIG(0x0604BE18) s32 e62_start(void)
{
    s32 i;
    if (E62_STARTED)
        return -1;
    E62_STARTED = 1;
    ef_hit_wait(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    E62_TEX[0] = ef_handle_new();
    s1st_tex_set(E62_TEX[0], 64, 62, 2, 0, 16);
    E62_TEX[1] = ef_handle_new();
    s1st_tex_set(E62_TEX[1], 64, 62, 2, 0, 16);
    E62_TEX[2] = ef_handle_new();
    ef_tex_part(E62_TEX[2], E62_TEX[0], 32, 32, 2);
    E62_TEX[3] = ef_handle_new();
    ef_tex_part(E62_TEX[3], E62_TEX[1], 32, 32, 2);
    E62_TA[0] = ef_handle_new();
    s1st_tex_set(E62_TA[0], 32, 124, 2, 0, 16);
    E62_TB[0] = ef_handle_new();
    s1st_tex_set(E62_TB[0], 32, 124, 2, 0, 16);
    for (i = 0; i <= 4; i++) {
        E62_TA[i + 1] = ef_handle_new();
        ef_tex_part(E62_TA[i + 1], E62_TA[0], 24 * i, 24, 2);
    }
    for (i = 0; i <= 4; i++) {
        E62_TB[i + 1] = ef_handle_new();
        ef_tex_part(E62_TB[i + 1], E62_TB[0], 24 * i, 24, 2);
    }
    F32(E62_JOB_TA, 48) = s1st_tex_addr(E62_TEX[0]);
    F32(E62_JOB_TB, 48) = s1st_tex_addr(E62_TEX[1]);
    ef_dsp_new(17, E62_JOB_A, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(34, E62_JOB_TA, 0);
    s1st_dsp_job_chain(34, E62_JOB_TB, 0);
    F32(E62_JOB_SA, 48) = s1st_tex_addr(E62_TA[0]);
    F32(E62_JOB_SB, 48) = s1st_tex_addr(E62_TB[0]);
    s1st_dsp_job_chain(34, E62_JOB_SA, 0);
    s1st_dsp_job_chain(34, E62_JOB_SB, 0);
    e62_pal(0);
    x014_model_mid(EF_SIDE0, E62_MID);
    e62_ring_init();
    e62_rays_init();
    e62_ribbon_init();
    ef_zoom_to(40);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
    ef_light_set(0x6666, 0x6666, 0x6666);
    ef_light_rgb(0x6666, 0x6666, 0x6666);
    return 0;
}

/* the frame task (see the top for the stages) */
ORIG(0x0604C07C) void e62_main_task(void)
{
    s32 buf[3];
    s32 s, size, lim;
    u8 *m;
    ef_near_point(E62_NEAR);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        F8(EF_FAR, 0x103) = 0;
    s1st_debug_number(E62_S, 10, 10);
    s = E62_S;
    if (s == 0) {
        ef_keep_side0();
        x014_preload(ef_variant == 1 ? 0x2082 : 0x20C9);
        E62_S++;
    } else if (s == 1) {
        if (E62_N1++ == 25) {
            E62_RING_ON = 1;
            E62_Y = 0;
            s1st_sound(ef_variant == 1 ? 0x290 : 0x292);
            E62_S++;
        }
    } else if (s == 2) {
        E62_Y += 0x20000;
        if (E62_Y > 0x45FFFF) {
            x014_side_free(0);
            x014_side_new(0, ef_keep_unit, ef_variant == 1 ? 0x2082 : 0x20C9, 0, 1);
            E62_S++;
        }
    } else if (s == 3) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105)) {
            F8(m, 0x100) = 1;
            x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
            x014_model_pos(EF_SIDE0, E62_MID[0], 0, E62_MID[2]);
            x014_anim_load(EF_SIDE0, ef_variant == 1 ? 64 : 48);
            E62_S++;
        }
    } else if (s == 4) {
        E62_Y -= 0x20000;
        if (E62_Y <= 0) {
            E62_RING_ON = 0;
            E62_Z = 1;
            E62_S++;
        }
    } else if (s == 5) {
        if (!E62_RUN) {
            x014_anim_a(EF_SIDE0, ef_variant == 1 ? 64 : 48);
            F8(EF_SIDE0, 0x100) = 1;
            E62_S++;
        }
    } else if (s == 6) {
        if (F8(EF_SIDE0, 0xE8)) {
            if (ef_variant == 1)
                E62_RAYS_ON = 1;
            else
                E62_RIB_ON = 1;
            ef_ramps_fn(e62_ramp);
            E62_Z = 2;
            if (ef_variant == 1) {
                ef_light_set(0x9999, 0x6666, 0x6666);
                ef_light_rgb(0x9999, 0x6666, 0x6666);
                ef_sound_once(0x21A, 1);
            } else {
                ef_light_set(0x9999, 0xCCCC, 0xE666);
                ef_light_rgb(0x9999, 0xCCCC, 0xE666);
            }
            E62_S++;
        }
    } else if (s == 7) {
        lim = ef_variant == 1 ? 70 : 100;
        if (E62_N7++ == lim) {
            s1st_sound(0xFB);
            E62_RAYS_ON = 0;
            E62_RIB_ON = 0;
            m = EF_SIDE1;
            x014_model_items(m ? m : EF_SIDE0, (u32)ef_attr_clear);
            F8(EF_SIDE0, 0x100) = 0;
            x014_effect_done();
            E62_S++;
        }
    } else if (s == 8) {
        if (E62_N8++ == 30) {
            E62_RING_ON = 1;
            E62_Y = 0;
            s1st_sound(ef_variant == 1 ? 0x291 : 0x292);
            E62_S++;
        }
    } else if (s == 9) {
        E62_Y += 0x20000;
        if (E62_Y > 0x45FFFF) {
            ef_keep_restore();
            E62_S++;
        }
    } else if (s == 10) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105))
            E62_S++;
    } else if (s == 11) {
        E62_Y -= 0x20000;
        if (E62_Y <= 0) {
            E62_DONE = 1;
            E62_RING_ON = 0;
            E62_S++;
        }
    }
    x014_fit_clear();
    if (E62_Z == 0) {
        x014_fit_add(E62_MID, ef_variant == 1 ? 0x160000 : 0xD0000);
        ef_cam_clamp(0, 0x888, 0x71C7, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (E62_Z == 1) {
        size = x014_cam_point(EF_SIDE0, buf, 2);
        x014_fit_add(E62_MID, sgl_mulfx(size, ef_variant == 1 ? 0x10000 : 0xB333));
        ef_cam_clamp(0, 0x888, 0x71C7, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (E62_Z == 2) {
        size = x014_cam_point(EF_SIDE0, buf, 2);
        x014_fit_add(buf, sgl_mulfx(size, 0x4CCC));
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            size = x014_cam_point(EF_FAR, buf, 2);
            x014_fit_add(buf, size);
        }
        ef_cam_clamp(0, 0x888, 0x71C7, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0xA3D, 0, 0x640000);
    }
    F8(EF_SCENE, 28) = 1;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (E62_RING_ON)
        e62_ring_draw();
    if (E62_RAYS_ON) {
        F32(EF_SCENE, 12) = 0;
        F32(EF_SCENE, 16) = E62_LC[0] + sgl_mulfx(sgl_cos((s16)(E62_RAYS_A << 12)), 0x640000);
        F32(EF_SCENE, 20) = E62_LC[1] + sgl_mulfx(sgl_sin((s16)(E62_RAYS_A << 12)), 0x640000);
        F8(EF_SCENE, 25) = 1;
        E62_RAYS_A++;
        e62_rays_draw();
    }
    if (E62_RIB_ON) {
        F32(EF_SCENE, 12) = 0;
        F32(EF_SCENE, 16) = E62_LC[0] + sgl_mulfx(sgl_cos((s16)(E62_RIB_A << 12)), 0x640000);
        F32(EF_SCENE, 20) = E62_LC[1] + sgl_mulfx(sgl_sin((s16)(E62_RIB_A << 12)), 0x640000);
        F8(EF_SCENE, 25) = 1;
        E62_RIB_A++;
        m = EF_FAR;
        x014_model_turn(m, F16(m, 56), (s16)(F16(m, 58) + 0x2600), F16(m, 60));
        ef_sound_every(0x264, 10);
        e62_ribbon_draw();
    }
    s1st_15650();
}

/* the end (stub 2): waits (a frame at a time) for the last stage's flag, showing it at text cell (10, 12) (after the
 * first frame the cell is the wait's return value, 1ST's r0), then ef_end_fade2; 0 */
#define e62_frame_wait  CALLF(FN1ST(0x060111C0), s32, (s32))
ORIG(0x0604C848) s32 e62_end(void)
{
    s32 cell = s1st_text_cell(10, 12);
    PC_WAIT_DECL(pcw)
    for (;;) {
        sgl_hex_to_cells(E62_DONE, cell);
        if (E62_DONE == 1)
            break;
        PC_WAIT_BREAK(pcw, "e62_end")
        cell = e62_frame_wait(1);
    }
    ef_end_fade2();
    return 0;
}
