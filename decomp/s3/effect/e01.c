/* The status spells (EFFECT.BIN block 1; effects 7, 8, 10, 11, 12 and 13 in the captures, levels 1-2; tools/decomp/
 * effects.py, the library in lib_effect.c and lib_fx.c): the magic circle and the usual start, the glow round the
 * near side (fx_glow_draw2; colours by the variant: a wave in two channels for variants 1-3, an ice ramp for 4) with
 * its colour cycle (backwards for variant 3), an object of 64 quads with the effect's two textures (its points past
 * the block's 32 KB, at 0x060514B0), the far side's model drawn with those textures over its polygons (fx_tree_skin,
 * fx_obj_skin), a flicker DSP job (fx_dsp_flicker2). The two textures (A and B, 64 x 124) each have a part of their
 * top 120 rows and four strips of 31 rows. The quads are trails flying out of the centre (three started a frame,
 * falling), a second ramp of colours (CRAM 0x180) with its cycle table (cycling from the main task's fourth frame),
 * three flat rings of 16 quads round the target (two drawn, scaled by the far model's size), the scene's light
 * circling the target, the far side's model skinned with the textures for a while when the scene's counter moves.
 * The block is wholly in C. */
#include "effect.h"

/* Spell looks (OPT_SPELL_LOOKS, fx_look.h; the rows in fx_looks.h): this block's colour sites are A the glow (E01_GLOW_PAL, CRAM
 * 0x200), B the second ramp (E01_PAL2, CRAM 0x180: the trails, the rings and the far side's skin; its cycle map tests the
 * colours for 0, which a look keeps); its own objects (the trails, the rings) take the look's scale, mirror and offset. The
 * engine sits at the slots of five library copies this block never calls (nothing in the block names them; no captured
 * call): ef_near_point, ef_far_point, ef_keep_side0, ef_keep_preload, ef_keep_restore */
#if OPT_SPELL_LOOKS
#include "fx_look.h"
ORIG(0x06048D70) s32 fxl_get(u32 *w)
{
    return fxl_get_body(w);
}

ORIG(0x06048E78) u32 fxl_col(const u32 *w, u32 c, s32 k)
{
    return fxl_col_body(w, c, k);
}

ORIG(0x06049068) void fxl_pal(u16 *p, s32 n, s32 site)
{
    FXL_PAL_BODY(fxl_get, fxl_col, p, n, site);
}

ORIG(0x06049024) s32 fxl_light(s32 *v)
{
    FXL_LIGHT_BODY(fxl_get, fxl_col, v);
    return 0;
}

ORIG(0x06048FC8) void fxl_geom(void)
{
    FXL_GEOM_BODY(fxl_get);
}
#define E01_LOOK_PAL(p, n, site)    fxl_pal(p, n, site)
#define E01_LOOK_GEOM()             fxl_geom()
#else
#define E01_LOOK_PAL(p, n, site)
#define E01_LOOK_GEOM()
#endif

#define E01_JOB_GRID    0x0604CE14                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E01_JOB_TEX     0x0604CE3C                  /* its texture (34; +48 its VDP1 address) */
#define E01_CYCLE_POS   (*(s32 *)0x0604CE78)        /* the colour cycle's position */
#define E01_Q_NEXT      (*(s32 *)0x0604CE7C)        /* the next quad started (0-63, three a frame) */
#define E01_Q_FRAMES    (*(s32 *)0x0604CE80)        /* the quads' frames */
#define E01_CYCLE2_POS  (*(s32 *)0x0604CE88)        /* the second colour cycle's position */
#define E01_JOB_FLICK   0x0604CE8C                  /* DSP job records: the flicker (17; fx_dsp_flicker2) */
#define E01_JOB_TEX_A   0x0604CEB4                  /* texture A (34; +48 its VDP1 address) */
#define E01_JOB_TEX_B   0x0604CEF0                  /* texture B (34) */
#define E01_STARTED     (*(s8 *)0x0604CF2C)         /* the start ran (once only) */
#define E01_RING_R      ((s32 *)0x0604CF30)         /* the rings' radii: 0, 50.0, 80.0, 0 (ring k: [k] to [k + 1]) */
#define E01_FIT_T       (*(s32 *)0x0604CF40)        /* the main task's frames */
#define E01_YAW         (*(s16 *)0x0604CF44)        /* the fit's y angle (the camera's at first, then turning) */
#define E01_YAW_SET     (*(s8 *)0x0604CF46)
#define E01_ORBIT_T     (*(s32 *)0x0604CF48)        /* the scene's light circling the target (+2 a frame) */
#define E01_PAL2_T      (*(s8 *)0x0604CF4C)         /* the main task's frames up to 4 (the second cycle from 4) */
#define E01_CYCLE2_STEP (*(s32 *)0x0604CF50)        /* the second cycle's frames (its position / 4) */
#define E01_SKIN_T      (*(s8 *)0x0604CF54)         /* the far side's skin countdown (30 when the scene's counter
                                                     * moves; at 20 skinned, at 0 back; -1 idle) */
#define E01_SKIN_NEAR   (*(u8 *)0x0604CF55)         /* skinned without a shown target: the near side's model back */
#define E01_Q_ANGLE     ((s16 *)0x0604D488)         /* 64: each quad's direction */
#define E01_HOOK        ((u16 *)0x0604D448)         /* the glow's hook command (VDP1) */
#define E01_CYCLE_MAP   ((u16 *)0x0604DD08)         /* (i + position) & 127, in both bytes */
#define E01_GLOW_PAL    ((u16 *)0x0604DE08)         /* the glow's colours (CRAM 0x200) */
#define E01_TEX_A       ((u16 *)0x0604DF08)         /* texture A's handle, [1] its top 120 rows, [2-5] four strips */
#define E01_TEX_B       ((u16 *)0x0604DF18)         /* texture B's (the same) */
#define E01_CYCLE2_MAP  ((u16 *)0x0604DF28)         /* 0x180 + (i + position) & 127 in both bytes, 0 if no colour */
#define E01_PAL2        ((u16 *)0x0604E028)         /* the second ramp's colours (CRAM 0x180) */
#define E01_GLOW_TEX    (*(u16 *)0x06050170)        /* the glow's texture handle (224 x 64) */
#define E01_Q_OBJ       ((EfObj *)0x06050180)       /* the 64 quads */
#define E01_RING_ATTR   ((EfAttr *)0x060501A0)      /* the 3 rings x 16 */
#define E01_RING_OBJ    ((EfObj *)0x060503E0)       /* the 3 rings */
#define E01_Q_ATTR      ((EfAttr *)0x06050420)      /* 64 */
#define E01_Q_POLY      ((EfPoly *)0x06050720)      /* 64 */
#define E01_RING_POLY   ((EfPoly *)0x06050C20)      /* the 3 rings x 16 */
#define E01_RING_PTS    ((s32 (*)[3])0x06050FE0)    /* the 3 rings x 34 points (past the block's 32 KB) */
#define E01_Q_PTS       ((s32 (*)[3])0x060514B0)    /* 256 points (past the block's 32 KB) */

#define E01_TARGET(m)   ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */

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
    E01_LOOK_PAL(E01_GLOW_PAL, 128, FXL_PAL_A);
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

/* the 64 quads' frame (the camera, ef_view): three quads started at the centre (point 1 a random offset in x and y,
 * the rest 0; a random direction and a speed of 10-15 as their velocity, kept in the polygons' normals), then each
 * quad's trail: point 3 0.8 of the way to point 2, 2 0.6 to 1, 1 0.8 to 0; point 0 moved by the velocity (variant 4:
 * not below the floor, y 0), the velocity turned (3.0 along direction + 0x1000) and falling 2.0; the object drawn */
ORIG(0x0604B84C) void e01_quads_frame(void)
{
    s32 n, i, k, idx, a, speed;
    s32 (*p)[3];
    s32 *v;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(1, 1);
    E01_LOOK_GEOM();
    for (n = 0; n <= 2; n++) {
        idx = E01_Q_NEXT;
        E01_Q_NEXT = (idx + 1) % 64;
        /* three random numbers scaled by 10.0 and dropped (the original makes the calls) */
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        sgl_mulfx(0xA0000, -sgl_rand16());
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        p = E01_Q_PTS + 4 * idx;
        p[0][0] = 0;
        p[0][1] = 0;
        p[0][2] = 0;
        p[1][0] = (sgl_rand16() - 0x8000) * 8;
        p[1][1] = (sgl_rand16() - 0x8000) * 8;
        p[1][2] = 0;
        for (k = 0; k <= 2; k++) {
            p[2][k] = 0;
            p[3][k] = 0;
        }
        a = (s16)sgl_rand16();
        speed = (sgl_rand16() / 2 + 0x10000) * 10;
        E01_Q_ANGLE[idx] = a;
        v = E01_Q_POLY[idx].norm;
        v[0] = sgl_mulfx(sgl_cos((s16)(a - 0x8000)), speed);
        v[1] = 0;
        v[2] = sgl_mulfx(sgl_sin((s16)(a - 0x8000)), speed);
    }
    for (i = 0, p = E01_Q_PTS; i <= 63; i++, p += 4) {
        v = E01_Q_POLY[i].norm;
        for (k = 0; k <= 2; k++)
            p[3][k] = sgl_mulfx(p[2][k], 0xCCCC) + sgl_mulfx(p[3][k], 0x3333);
        for (k = 0; k <= 2; k++)
            p[2][k] = sgl_mulfx(p[1][k], 0x9999) + sgl_mulfx(p[2][k], 0x6666);
        for (k = 0; k <= 2; k++)
            p[1][k] = sgl_mulfx(p[0][k], 0xCCCC) + sgl_mulfx(p[1][k], 0x3333);
        p[0][0] += v[0];
        p[0][1] += v[1];
        if (ef_variant == 4 && p[0][1] >= 0)
            p[0][1] = 0;
        p[0][2] += v[2];
        v[0] += sgl_mulfx(sgl_cos((s16)(E01_Q_ANGLE[i] + 0x1000)), 0x30000);
        v[1] -= 0x20000;
        v[2] += sgl_mulfx(sgl_sin((s16)(E01_Q_ANGLE[i] + 0x1000)), 0x30000);
    }
    sgl_cmd_queue_obj((u32)E01_Q_OBJ);
    s1st_15650();
    s1st_15650();
    E01_Q_FRAMES++;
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

/* the second ramp: with 0 its 128 colours to CRAM 0x180 (e01_glow_init's ramp and waves by the variant, not x 3/4;
 * black is 0, transparent); else its cycle table: 0x180 + (i + position) & 127 in both bytes, 0 where that colour
 * is 0 */
ORIG(0x0604C0D8) void e01_pal2_step(s32 cycle)
{
    s32 i, j, k, r, g, b, a, c;
    if (cycle) {
        for (i = 0; i <= 127; i++) {
            j = (i + E01_CYCLE2_POS) & 127;
            c = j + 0x180;
            E01_CYCLE2_MAP[i] = E01_PAL2[j] ? c << 8 | c : 0;
        }
        return;
    }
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
        E01_PAL2[i] = c == 0x8000 ? 0 : c;
    }
    E01_LOOK_PAL(E01_PAL2, 128, FXL_PAL_B);
    s1st_cram_queue((u32)E01_PAL2, 0x180, 0x80);
}

/* the effect's start (stub 0; once): ef_start with X014's effect code, the glow, the scene's +33 set; the two
 * textures (64 x 124) with their DSP jobs, the flicker job (chained again but with variant 3), each texture's part of
 * its top 120 rows and four strips of 31 rows; the three rings (each 17 x 2 points in the xz plane, 0x1000 apart,
 * from radius [k] to [k + 1]; 16 quads with the textures' top parts in turn, sort 71 for the first, 70 the others);
 * the second ramp, the 64 quads, the zoom to 70 degrees. -1 if it ran already */
ORIG(0x0604C460) s32 e01_start(void)
{
    s32 i, k, a;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    s32 (*p)[3];
    if (E01_STARTED)
        return -1;
    E01_STARTED = 1;
    ef_start(EF_CODE);
    e01_glow_init();
    F8(EF_SCENE, 33) = 1;
    E01_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E01_TEX_A[0], 64, 124, 2, 0, 16);
    E01_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E01_TEX_B[0], 64, 124, 2, 0, 16);
    F32(E01_JOB_TEX_A, 48) = s1st_tex_addr(E01_TEX_A[0]);
    F32(E01_JOB_TEX_B, 48) = s1st_tex_addr(E01_TEX_B[0]);
    ef_dsp_new(17, E01_JOB_FLICK, (u32)fx_dsp_flicker2, 1);
    if (ef_variant != 3)
        s1st_dsp_job_chain(17, E01_JOB_FLICK, (u32)fx_dsp_flicker2);
    s1st_dsp_job_chain(34, E01_JOB_TEX_A, 0);
    s1st_dsp_job_chain(34, E01_JOB_TEX_B, 0);
    E01_TEX_A[1] = ef_handle_new();
    ef_tex_part(E01_TEX_A[1], E01_TEX_A[0], 0, 120, 2);
    E01_TEX_B[1] = ef_handle_new();
    ef_tex_part(E01_TEX_B[1], E01_TEX_B[0], 0, 120, 2);
    for (i = 0; i <= 3; i++) {
        E01_TEX_A[2 + i] = ef_handle_new();
        ef_tex_part(E01_TEX_A[2 + i], E01_TEX_A[0], 31 * i, 31, 2);
    }
    for (i = 0; i <= 3; i++) {
        E01_TEX_B[2 + i] = ef_handle_new();
        ef_tex_part(E01_TEX_B[2 + i], E01_TEX_B[0], 31 * i, 31, 2);
    }
    for (k = 0; k <= 2; k++) {
        /* (the original writes the quads' corners twice, the same values) */
        for (i = 0, q = E01_RING_POLY + 16 * k; i <= 15; i++, q++) {
            q->v[0] = i;
            q->v[1] = i + 1;
            q->v[2] = i + 18;
            q->v[3] = i + 17;
        }
        o = &E01_RING_OBJ[k];
        o->pts = (u32)(E01_RING_PTS + 34 * k);
        o->npts = 34;
        o->polys = (u32)(E01_RING_POLY + 16 * k);
        o->npolys = 16;
        o->attrs = (u32)(E01_RING_ATTR + 16 * k);
        for (i = 0, t = E01_RING_ATTR + 16 * k; i <= 15; i++, t++) {
            t->flag = 1;
            t->sort = k ? 70 : 71;
            t->tex = i & 1 ? E01_TEX_B[1] : E01_TEX_A[1];
            t->atr = 0x14A0;
            t->col = 0x4100;
            t->gou = 0;
            t->dir = 34;
        }
        p = E01_RING_PTS + 34 * k;
        for (i = 0, a = 0; i <= 16; i++, a += 0x1000) {
            p[i][0] = sgl_mulfx(sgl_cos((s16)a), E01_RING_R[k]);
            p[i][2] = sgl_mulfx(sgl_sin((s16)a), E01_RING_R[k]);
            p[i][1] = 0;
            p[17 + i][0] = sgl_mulfx(sgl_cos((s16)a), E01_RING_R[k + 1]);
            p[17 + i][2] = sgl_mulfx(sgl_sin((s16)a), E01_RING_R[k + 1]);
            p[17 + i][1] = 0;
        }
    }
    e01_pal2_step(0);
    e01_quads_init();
    ef_zoom_to(70);
    return 0;
}

/* the frame task: the glow; the camera fitted round both sides at a y angle turning by 0x100 a frame once the zoom
 * is done; the near side's point 32 as the centre, the target's point 9 (or the near side's centre) as the middle,
 * the target's +0x103 cleared; the scene's light circling the middle (y and z, 100 out; x 0). The second ramp's
 * cycle from the fourth frame (its position 4 on a frame). With the circle complete: the quads (but with the
 * scene's +47); when the scene's counter moves a countdown of 30: at 20 the far side's model moved away and skinned
 * with the textures, at 0 (the counter past 1) back (the near side's if there was no shown target), the scene's +46
 * set; the first two rings drawn with ef_view(1, 1), scaled by (the far model's +0x80 + 10.0) / 80 */
ORIG(0x0604C898) void e01_main_task(void)
{
    s32 d, s;
    u8 *m;
    fx_glow_draw2();
    x014_fit_clear();
    ef_fit_both();
    if (!E01_YAW_SET) {
        E01_YAW_SET = 1;
        E01_YAW = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    E01_FIT_T++;
    x014_fit_angles(0, E01_YAW);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x4CCC, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        E01_YAW += 0x100;
    }
    F8(EF_SCENE, 28) = 1;
    x014_model_pt(EF_SIDE0, 32, ef_centre);
    m = EF_SIDE1;
    if (E01_TARGET(m))
        x014_model_pt(EF_FAR, 9, ef_mid);
    else
        x014_model_mid(EF_SIDE0, ef_mid);
    m = EF_SIDE1;
    if (E01_TARGET(m))
        F8(EF_FAR, 0x103) = 0;
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = ef_mid[1] + sgl_mulfx(sgl_cos((s16)(E01_ORBIT_T << 12)), 0x640000);
    F32(EF_SCENE, 20) = ef_mid[2] + sgl_mulfx(sgl_sin((s16)(E01_ORBIT_T << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    E01_ORBIT_T += 2;
    if (E01_PAL2_T <= 2)
        E01_PAL2_T++;
    if (E01_PAL2_T == 3) {
        E01_PAL2_T = 4;
        e01_pal2_step(1);
    } else if (E01_PAL2_T == 4) {
        E01_CYCLE2_POS = E01_CYCLE2_STEP * 4;
        e01_pal2_step(1);
        E01_CYCLE2_STEP++;
    }
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    d = ef_scene_step();
    if (!F8(EF_SCENE, 47))
        e01_quads_frame();
    if (d)
        E01_SKIN_T = 30;
    if (E01_SKIN_T >= 0)
        E01_SKIN_T--;
    if (!E01_SKIN_T && F16(EF_SCENE, 48) > 1) {
        if (E01_SKIN_NEAR) {
            ef_near_back();
            E01_SKIN_NEAR = 0;
        } else
            ef_model_away_reset();
        F8(EF_SCENE, 46) = 1;
    }
    if (E01_SKIN_T == 20) {
        ef_far_away();
        e01_far_skin();
        m = EF_SIDE1;
        if (!E01_TARGET(m))
            E01_SKIN_NEAR = 1;
    }
    if (F8(EF_SCENE, 47))
        return;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(1, 1);
    E01_LOOK_GEOM();
    s = (F32(EF_FAR, 0x80) + 0xA0000) / 80;
    sgl_matrix_scale(s, s, s);
    sgl_cmd_queue_obj((u32)&E01_RING_OBJ[0]);
    sgl_cmd_queue_obj((u32)&E01_RING_OBJ[1]);
    s1st_15650();
    s1st_15650();
}
