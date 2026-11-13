/* A summon's effect (EFFECT.BIN block 22; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Thanatos
 * (spell 0x29). Fired from the effect test (captured s41l0 ...), not from a battle cast. Like blocks 30, 59 and 62 the
 * near side's model is kept (ef_keep_side0) and swapped for the creature's (model 0x20C1), shown scaled to nothing at
 * the near side's centre, and grown back (stage 7, a sine from 0.5 to 1.0 with the grey stone colours of block 30's
 * kind, here fx_ramp_stone only). The block's own drawing: 32 sparks (e22_init: 32 quads of 4 points, 20-byte
 * records; e22_sparks launches two a frame from the centre, each flying on its own heading, the tail points pulled
 * along by 0.8 / 0.2 mixes), the three rings of 16 quads (e22_start; the first two drawn every frame) textured by the
 * flickering texture jobs (e22_palette: the 256 colours of the jobs, variant 4), and four wavy curves of 9 segments
 * (e22_main_task) made from sines of the frame count. Stages 0-10 like block 30's, the camera in 5 shapes; the end
 * (stub 2) is fx_summon_end, shared with block 30. */
#include "effect.h"

#define x014_anim_load  CALLF(0x06088018, void, (u8 *, s32))   /* export 2: a model's animation file set */

#define E22_SPK         (*(s32 *)0x0604D2C8)        /* the next spark (0-31) */
#define E22_SPK2        (*(s32 *)0x0604D2CC)        /* the sparks' calls (counted, not read) */
#define E22_JPH         (*(s32 *)0x0604D2D4)        /* the palette phase of the texture jobs */
#define E22_JOB_A       0x0604D2D8                  /* DSP job: the flicker (fx_dsp_flicker2) */
#define E22_JOB_TA      0x0604D300                  /* texture A's job (+4 its colours, +48 its VDP1 address) */
#define E22_JOB_TB      0x0604D33C
#define E22_S           (*(s32 *)0x0604D378)        /* the stage */
#define E22_STARTED     (*(s8 *)0x0604D37C)         /* the start ran (once only) */
#define E22_RADII       ((s32 *)0x0604D380)         /* the rings' radii (4, data) */
#define E22_A           (*(s32 *)0x0604D390)        /* the light's angle (x 0x1000) */
#define E22_WARM        (*(s8 *)0x0604D394)         /* frames since the start, to 4 */
#define E22_FR          (*(s32 *)0x0604D398)        /* the texture jobs' frame, from the fourth task call */
#define E22_T           (*(s32 *)0x0604D39C)        /* the curves' frame count */
#define E22_FLAG        (*(s8 *)0x0604D3A0)         /* the animation's moment came (stages 9-10) */
#define E22_DRAWN       (*(s32 *)0x0604D3A4)        /* stage 9-10 drawing calls (bit 0 alternates the shells) */
#define E22_CNT         (*(s32 *)0x0604D3A8)        /* stage 9 / 10 countdown */
#define E22_A3          (*(s32 *)0x0604D3AC)        /* stage 7's grow angle */
#define E22_ANG         (*(s16 *)0x0604D3B0)        /* the camera's swing in stages 9-10 */
#define E22_FADEC       (*(s32 *)0x0604D3B4)        /* the shake's fades */
#define E22_ANGS        ((s16 *)0x0604D8A8)         /* the 32 sparks' headings */
#define E22_TA          ((u16 *)0x0604DA30)         /* texture A: [0] the 32 x 124 texture, [1] its top 120 rows, [2-5] four strips of 31 */
#define E22_TB          ((u16 *)0x0604DA40)
#define E22_PAL256      ((u16 *)0x0604DA50)         /* 256 colours (e22_palette) */
#define E22_LC          ((s32 *)0x0604FC84)         /* the light's circle's centre (x, z) */
#define E22_SP_OBJ      ((EfObj *)0x0604FC90)       /* the sparks' object: 128 points, 32 quads */
#define E22_SP_POLY     ((EfPoly *)0x06050710)      /* its quads (norm = the spark's speed) */
#define E22_SP_ATTR     ((EfAttr *)0x06050590)
#define E22_SP_PTS      ((s32 (*)[3])0x06051510)
#define E22_OBJS        ((EfObj *)0x0604FEF0)       /* the three rings' objects */
#define E22_SEG         ((s32 *)0x0604FF30)         /* the curves' points (4 x 0x180 bytes) */
#define E22_RATTR       ((EfAttr *)0x0604FCB0)      /* the rings' attributes (16 each) */
#define E22_RPOLY       ((EfPoly *)0x06050C80)      /* their quads (16 each) */
#define E22_RPTS        ((s32 (*)[3])0x06051040)    /* their points (34 each) */

/* the sparks' set-up: 32 quads of 4 points (4i, 4i + 1, 4i + 3, 4i + 2) with zero normals, the object (128 points, 32
 * quads), the attributes (sort 71, texture strip i % 4 of texture A, 0x14A8, 0xC210, flip 2), and 20 points zeroed */
ORIG(0x0604B560) void e22_init(void)
{
    s32 i, j, k;
    EfPoly *q;
    EfAttr *t;
    s32 (*p)[3];
    for (i = 0; i <= 31; i++) {
        s16 b = (s16)(i << 2);
        q = &E22_SP_POLY[i];
        q->norm[0] = 0;
        q->norm[1] = 0;
        q->norm[2] = 0;
        q->v[0] = b;
        q->v[1] = b + 1;
        q->v[2] = b + 3;
        q->v[3] = b + 2;
    }
    E22_SP_OBJ->pts = (u32)E22_SP_PTS;
    E22_SP_OBJ->npts = 128;
    E22_SP_OBJ->polys = (u32)E22_SP_POLY;
    E22_SP_OBJ->npolys = 32;
    E22_SP_OBJ->attrs = (u32)E22_SP_ATTR;
    for (i = 0; i <= 31; i++) {
        t = &E22_SP_ATTR[i];
        t->flag = 1;
        t->sort = 71;
        t->tex = E22_TA[2 + i % 4];
        t->atr = 0x14A8;
        t->col = 0xC210;
        t->gou = 0;
        t->dir = 2;
    }
    p = E22_SP_PTS;
    for (j = 0; j <= 8; j++)
        for (k = 0; k <= 3; k++) {
            p[2 * j + k][0] = 0;
            p[2 * j + k][1] = 0;
            p[2 * j + k][2] = 0;
        }
}

/* the sparks: two launched a frame (the next two of 32: the head point at the centre, the second 8.0 x a random
 * offset away, a heading and a speed 10 x (1.0 + random / 2) as the quad's normal), then every spark's tail points
 * pulled towards the head (the fourth towards the third 0.8, the third towards the second 0.6, the second towards the
 * first 0.8), the head moved by the normal (variant 4: kept at or below 0), the normal changed by 3.0 x (cos, sin) of
 * the heading + 0x1000 and 2.0 down; drawn (the camera put back first) */
ORIG(0x0604B668) void e22_sparks(void)
{
    s32 k, n, a, r, t;
    s32 *p0, *p1, *p2, *p3, *nr;
    s32 (*P)[3] = E22_SP_PTS;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(0, 1);
    for (k = 0; k <= 1; k++) {
        n = E22_SPK;
        E22_SPK = (n + 1) % 32;
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        sgl_mulfx(0xA0000, -sgl_rand16());
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        P[4 * n][0] = 0;
        P[4 * n][1] = 0;
        P[4 * n][2] = 0;
        P[4 * n + 1][0] = (sgl_rand16() - 0x8000) * 8;
        P[4 * n + 1][1] = (sgl_rand16() - 0x8000) * 8;
        P[4 * n + 1][2] = 0;
        P[4 * n + 2][0] = 0;
        P[4 * n + 2][1] = 0;
        P[4 * n + 2][2] = 0;
        P[4 * n + 3][0] = 0;
        P[4 * n + 3][1] = 0;
        P[4 * n + 3][2] = 0;
        a = (s16)sgl_rand16();
        r = (sgl_rand16() / 2 + 0x10000) * 10;
        E22_ANGS[n] = a;
        nr = E22_SP_POLY[n].norm;
        nr[0] = sgl_mulfx(sgl_cos((s16)(a - 0x8000)), r);
        nr[1] = 0;
        nr[2] = sgl_mulfx(sgl_sin((s16)(E22_ANGS[n] - 0x8000)), r);
    }
    for (k = 0; k <= 31; k++) {
        p0 = P[4 * k];
        p1 = P[4 * k + 1];
        p2 = P[4 * k + 2];
        p3 = P[4 * k + 3];
        nr = E22_SP_POLY[k].norm;
        t = sgl_mulfx(p2[0], 0xCCCC);
        p3[0] = sgl_mulfx(p3[0], 0x3333) + t;
        t = sgl_mulfx(p2[1], 0xCCCC);
        p3[1] = sgl_mulfx(p3[1], 0x3333) + t;
        t = sgl_mulfx(p2[2], 0xCCCC);
        p3[2] = sgl_mulfx(p3[2], 0x3333) + t;
        t = sgl_mulfx(p1[0], 0x9999);
        p2[0] = sgl_mulfx(p2[0], 0x6666) + t;
        t = sgl_mulfx(p1[1], 0x9999);
        p2[1] = sgl_mulfx(p2[1], 0x6666) + t;
        t = sgl_mulfx(p1[2], 0x9999);
        p2[2] = sgl_mulfx(p2[2], 0x6666) + t;
        t = sgl_mulfx(p0[0], 0xCCCC);
        p1[0] = sgl_mulfx(p1[0], 0x3333) + t;
        t = sgl_mulfx(p0[1], 0xCCCC);
        p1[1] = sgl_mulfx(p1[1], 0x3333) + t;
        t = sgl_mulfx(p0[2], 0xCCCC);
        p1[2] = sgl_mulfx(p1[2], 0x3333) + t;
        p0[0] += nr[0];
        p0[1] += nr[1];
        if (ef_variant == 4 && p0[1] >= 0)
            p0[1] = 0;
        p0[2] += nr[2];
        nr[0] += sgl_mulfx(sgl_cos((s16)(E22_ANGS[k] + 0x1000)), 0x30000);
        nr[1] += -0x20000;
        nr[2] += sgl_mulfx(sgl_sin((s16)(E22_ANGS[k] + 0x1000)), 0x30000);
    }
    sgl_cmd_queue_obj((u32)E22_SP_OBJ);
    s1st_15650();
    s1st_15650();
    E22_SPK2++;
}

/* the 256 colours (E22_PAL256) of the texture jobs (e30_palette's, brightened by nothing; the argument is unused):
 * k = i & 127 (variant 4: folded, 127 - k below 64); red k - 96 (above 96), green 2 (k - 96), blue 3 (k - 80) / 2,
 * each clamped to 0-31; variant 1: all three 12 + 10 sin(k x 0x400) (green with bit 0 flipped on odd i); variant 2:
 * 16 (1.0 + cos / sin (k x 0x800)), green 20; variant 3: red 16 (1.0 + cos (k x 0x800)), green and blue 16 (1.0 + cos /
 * sin (k x 0x400)); bit 15 */
ORIG(0x0604BE7C) void e22_palette(s32 unused)
{
    s32 i, k, r, g, b, ang;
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
        if (ef_variant == 1) {
            r = 12 + sgl_mulfx(10, sgl_sin((s16)(k << 10)));
            b = r;
            g = (i & 1) ? (r ^ 1) : r;
        }
        if (ef_variant == 2) {
            ang = (s16)(k << 11);
            r = sgl_mulfx(16, 0x10000 + sgl_cos(ang));
            g = 20;
            b = sgl_mulfx(16, 0x10000 + sgl_sin(ang));
        }
        if (ef_variant == 3) {
            r = sgl_mulfx(16, 0x10000 + sgl_cos((s16)(k << 11)));
            ang = (s16)(k << 10);
            g = sgl_mulfx(16, 0x10000 + sgl_cos(ang));
            b = sgl_mulfx(16, 0x10000 + sgl_sin(ang));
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
        E22_PAL256[i] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
}

/* the start (stub 0; block 30's kind): the two 32 x 124 textures (A, B), their VDP1 addresses into the DSP jobs, the
 * flicker job and the two texture jobs, the 120-row part and four 31-row strips of each, then three ring objects (16
 * quads (j, j + 1, j + 18, j + 17) on 34 points: 17 on a circle of radius tab[n], 17 on tab[n + 1], sort 71 for the
 * first ring, 70 for the others, textures A / B alternating), then the variant forced to 4, the colours, the model
 * ramp, the sparks, the four rings, zoom 40, the light and a sound */
ORIG(0x0604C19C) s32 e22_start(void)
{
    s32 n, i, j, ang, rad;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (E22_STARTED)
        return -1;
    E22_STARTED = 1;
    ef_start(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    ef_variant = 4;
    E22_TA[0] = ef_handle_new();
    s1st_tex_set(E22_TA[0], 32, 124, 1, 0, 16);
    E22_TB[0] = ef_handle_new();
    s1st_tex_set(E22_TB[0], 32, 124, 1, 0, 16);
    F32(E22_JOB_TA, 48) = s1st_tex_addr(E22_TA[0]);
    F32(E22_JOB_TB, 48) = s1st_tex_addr(E22_TB[0]);
    ef_dsp_new(17, E22_JOB_A, (u32)fx_dsp_flicker2, 1);
    s1st_dsp_job_chain(34, E22_JOB_TA, 0);
    s1st_dsp_job_chain(34, E22_JOB_TB, 0);
    E22_TA[1] = ef_handle_new();
    ef_tex_part(E22_TA[1], E22_TA[0], 0, 120, 2);
    E22_TB[1] = ef_handle_new();
    ef_tex_part(E22_TB[1], E22_TB[0], 0, 120, 2);
    for (i = 0; i <= 3; i++) {
        E22_TA[i + 2] = ef_handle_new();
        ef_tex_part(E22_TA[i + 2], E22_TA[0], 31 * i, 31, 2);
    }
    for (i = 0; i <= 3; i++) {
        E22_TB[i + 2] = ef_handle_new();
        ef_tex_part(E22_TB[i + 2], E22_TB[0], 31 * i, 31, 2);
    }
    for (n = 0; n <= 2; n++) {
        for (j = 0; j <= 15; j++) {
            q = &E22_RPOLY[n * 16 + j];
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 18;
            q->v[3] = j + 17;
        }
        o = &E22_OBJS[n];
        o->pts = (u32)E22_RPTS[n * 34];
        o->npts = 34;
        o->polys = (u32)&E22_RPOLY[n * 16];
        o->npolys = 16;
        o->attrs = (u32)&E22_RATTR[n * 16];
        for (j = 0; j <= 15; j++) {
            t = &E22_RATTR[n * 16 + j];
            t->flag = 1;
            t->sort = n ? 70 : 71;
            t->tex = (j & 1) ? E22_TB[1] : E22_TA[1];
            t->atr = 0x14A8;
            t->col = 0xC210;
            t->gou = 0;
            t->dir = 34;
            q = &E22_RPOLY[n * 16 + j];
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 18;
            q->v[3] = j + 17;
        }
        for (j = 0; j <= 16; j++) {
            ang = (s16)(j * 0x1000);
            rad = E22_RADII[n];
            E22_RPTS[n * 34 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
            rad = E22_RADII[n];
            E22_RPTS[n * 34 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
            E22_RPTS[n * 34 + j][1] = 0;
            rad = E22_RADII[n + 1];
            E22_RPTS[n * 34 + 17 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
            rad = E22_RADII[n + 1];
            E22_RPTS[n * 34 + 17 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
            E22_RPTS[n * 34 + 17 + j][1] = 0;
        }
    }
    e22_palette(0);
    ef_ramps_fn(fx_ramp_stone);
    e22_init();
    fx_ring4_init();
    ef_zoom_to(40);
    ef_light_set(0x6666, 0x6666, 0x6666);
    ef_sound_once(0x21F, 2);
    return 0;
}

/* the frame task: the sparks and the light as block 30's (the light circling the scene's centre), the texture jobs'
 * palette, the curves (4 groups of 9 segments: the head point at (sin sin, sin sin) of the frame count x its group's
 * speeds, scaled by 0.05 x (0.5 x i) .. , z = i; the second point 3.0 / (group + 1) away along the head's heading
 * from the centre), the rings and curves drawn, the stages (0: the circle complete; 1: next; 2: the model drawn slice
 * by slice, then freed; 3: the creature's model made; 4: turned, placed 5.0 up and given its animation; 5: next; 6:
 * the sound and fx_tree_near; 7: grow (sine scale 0.5 -> 1.0, sinking 5.0); 8: the animation started; 9: shells of the
 * rings drawn, the animation's sparks; 10: the scene's step, back to 9 for 30 frames), the camera */
ORIG(0x0604C5EC) void e22_main_task(void)
{
    s32 buf[9];
    s16 col[3];
    s32 q, i, j, k, s, a, w, x, y, z, amp, p1, p2, v64, ang, flip, v;
    s32 *pt;
    u8 *m;
    e22_sparks();
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        F8(EF_FAR, 0x103) = 0;
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = E22_LC[0] + sgl_mulfx(sgl_cos((s16)(E22_A << 12)), 0x640000);
    F32(EF_SCENE, 20) = E22_LC[1] + sgl_mulfx(sgl_sin((s16)(E22_A << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    E22_A++;
    if (E22_WARM <= 2)
        E22_WARM++;
    if (E22_WARM == 3)
        E22_WARM = 4;
    else if (E22_WARM == 4) {
        E22_JPH = E22_FR;
        E22_FR++;
    }
    F32(E22_JOB_TB, 4) = (u32)E22_PAL256 + 4 * (E22_JPH & 63);
    F32(E22_JOB_TA, 4) = (u32)E22_PAL256 + 4 * (E22_JPH & 63);
    for (q = 0; q <= 3; q++) {
        p1 = 16 * q;
        p2 = 0x300 + 16 * q;
        for (i = 0; i <= 8; i++) {
            x = 0;
            y = 0;
            if (i == 0) {
                z = sgl_mulfx(i << 16, 0x10000);
            } else {
                amp = sgl_mulfx(i * 0x320000, 0x2000);
                z = sgl_mulfx(i << 16, 0x10000);
                x = sgl_mulfx(sgl_sin((s16)sgl_sin((s16)(-E22_T * p2 + (0x400 + p1) * i))), amp);
                y = sgl_mulfx(sgl_sin((s16)sgl_sin((s16)(-E22_T * (0x250 + p1) + p2 * i))), amp);
            }
            pt = &E22_SEG[96 * q + 6 * i];
            pt[0] = x;
            pt[1] = y;
            pt[2] = z;
            a = (s16)sgl_atan2(x, y);
            w = s1st_div(0x30000, q + 1);
            pt[3] = x + sgl_mulfx(sgl_cos(a), w);
            pt[4] = y + sgl_mulfx(sgl_sin(a), w);
            pt[5] = z;
        }
    }
    E22_T++;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(0, 1);
    sgl_cmd_queue_obj((u32)&E22_OBJS[0]);
    sgl_cmd_queue_obj((u32)&E22_OBJS[1]);
    s1st_15650();
    if ((u32)(E22_S - 9) <= 1) {
        ef_centre_save();
        ef_near_point(ef_centre);
        v64 = ef_view(2, 1);
        ef_centre_load();
        if (F8(EF_SIDE0, 0xF7))
            E22_FLAG = 1;
        E22_DRAWN++;
        flip = E22_DRAWN & 1;
        for (k = 0; k <= 3; k++) {
            z = 0;
            ang = 0;
            for (j = 0; j <= 2; j++) {
                flip ^= 1;
                if (flip == 0) {
                    s1st_15620();
                    sgl_rot_z((s16)ang);
                    m = EF_SIDE1;
                    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47) && E22_FLAG)
                        sgl_matrix_scale(0x10000, 0x10000, z + v64 / 8);
                    else
                        sgl_matrix_scale(0x8000, 0x8000, 0);
                    sgl_cmd_queue_obj((u32)&fx_ring4_obj[k]);
                    s1st_15650();
                }
                z += 0x40000;
                ang += 0x5555;
            }
        }
        s1st_15650();
    }
    s1st_15650();
    s = E22_S;
    if ((u32)s <= 10) {
        if (s == 0) {
            if (ef_circle_t > 15) {
                E22_S = 1;
                ef_keep_side0();
                x014_preload(0x20C1);
            }
        } else if (s == 1) {
            E22_S = 2;
        } else if (s == 2) {
            if (fx_vis_slice()) {
                E22_S = 3;
                x014_side_free(0);
            }
        } else if (s == 3) {
            x014_side_new(0, ef_keep_unit, 0x20C1, 0, 1);
            E22_S = 4;
        } else if (s == 4) {
            m = EF_SIDE0;
            if (m && F8(m, 0x105)) {
                E22_S = 5;
                F8(EF_SIDE0, 0x103) = 0;
                x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
                x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1] + 0x50000, ef_centre[2]);
                x014_model_scale(EF_SIDE0, 0, 0, 0);
                x014_anim_load(EF_SIDE0, 64);
            }
        } else if (s == 5) {
            E22_S = 6;
        } else if (s == 6) {
            s1st_sound(0x227);
            fx_tree_near();
            E22_S = 7;
        } else if (s == 7) {
            v = sgl_sin((s16)(E22_A3 - 0x4000));
            v = v / 2 + 0x8000;
            E22_A3 += 0x222;
            if (E22_A3 > 0x7FFF) {
                v = 0x10000;
                E22_S = 8;
            }
            x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1] - (sgl_mulfx(0x50000, v) - 0x50000), ef_centre[2]);
            x014_model_scale(EF_SIDE0, 0x30000, v + v + v, 0x30000);
        } else if (s == 8) {
            if (!MEMS16(X014_VAR(116))) {
                x014_anim_b(EF_SIDE0, 64);
                F8(EF_SIDE0, 0x100) = 1;
                E22_S = 9;
                s1st_sound(0x260);
                E22_CNT = 60;
            }
        } else if (s == 9) {
            ef_keep_preload();
            ef_stage_requeue();
            ef_fit_far();
            E22_CNT--;
            if (s1st_random(100) <= 49)
                ef_sound_every(0x259, 5);
            if (E22_CNT == 0) {
                x014_effect_done();
                E22_S = 10;
            }
        } else {
            if (s1st_random(100) <= 49)
                ef_sound_every(0x259, 5);
            if (ef_scene_step() < 0) {
                E22_S = 9;
                ef_ramps_fn(fx_ramp_stone);
                E22_CNT = 30;
            }
        }
    }
    x014_fit_clear();
    m = EF_SIDE0;
    if (m && F8(m, 0x105)) {
        x014_cam_point(m, buf, 2);
        x014_fit_add(buf, 0x140000);
    }
    s = E22_S;
    if ((u32)s <= 2 || (u32)(s - 5) <= 3) {
        if ((u32)s <= 2)
            ef_fit_near();
        else if (s == 8)
            ef_fit_far();
        ef_cam_clamp(-0x1555, 0x888, 0x71C7, 0x7D2);
        x014_cam_fit(0);
    } else if ((u32)(s - 9) <= 1) {
        x014_cam_point(EF_SIDE0, buf + 6, 2);
        a = 0;
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            x014_cam_point(EF_FAR, buf + 3, 2);
            x014_fit_add(buf + 3, F32(EF_FAR, 0x84) / 2);
            a = (s16)ef_angle_y(buf + 3, buf + 6);
        }
        E22_ANG += 0x16C;
        a = (s16)sgl_mulfx(sgl_cos((s16)E22_ANG), a);
        x014_fit_angles(a, E22_ANG);
        x014_cam_fit(0);
    }
    ef_cam_ease(0x1999, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    if ((u32)(E22_S - 9) <= 1) {
        col[0] = -70;
        col[1] = -70;
        col[2] = -70;
        if (s1st_random(100) <= 39)
            v = sgl_rand16() & 127;
        else
            v = 0;
        col[0] = v;
        col[1] = v;
        col[2] = v;
        s = E22_FADEC;
        if (s & 1) {
            col[2] = 0x80 | v;
            col[1] = col[2];
        }
        col[2] = col[2] / 4;
        col[0] = v >> 2;
        col[1] = col[1] / 4;
        E22_FADEC = s + 1;
        s1st_fade(95, 1, col);
    }
}
