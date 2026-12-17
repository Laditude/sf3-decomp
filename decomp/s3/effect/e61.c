/* A special's effect (EFFECT.BIN block 61; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): a ring of
 * light with sparks. The start (no magic circle: ef_hit_wait) makes two 32 x 124 flickering textures A and B (DSP jobs,
 * fx_dsp_flicker2) with a 60-row and a 32-row part, a ring object of 32 quads over 66 points (two circles of 33, the
 * inner one at radius 0 that grows, fx_ring33), 12 one-quad arc objects (eight round the near side's model and four
 * more, drawn by e61_arcs_a and e61_arcs_b through turns that oscillate), a burst of 96 quads (e61_burst: eight new
 * ones a frame from the near and far sides, falling, pulling at their tails), the 256 colours of fx_pal256, the glow
 * (a 224 x 64 texture with a DSP grid and, for variant 4, the colour cycle; 128 colours), the zoom to 45 degrees and
 * the bolt ramp. The frame task is a stage machine (0: wait for the near side's hit, +0xE8; 1: 15 frames; 2: the ring
 * grown; 3-4: the arcs and burst on at frame 20 with the light; 5: they grow; 6: 60 frames then the effect's moment;
 * 7: the scene step) with a random fade, the scene's light circling the far side's centre and a camera fitted round
 * both sides. The end (stub 2) puts the light and fade back. */
#include "effect.h"

#define E61_STARTED     (*(s8 *)0x0604CF04)         /* the start ran (once only) */
#define E61_SND_N       (*(s32 *)0x0604CF00)        /* e61_burst's calls (a sound on the third) */
#define E61_Q           (*(s32 *)0x0604CEFC)        /* the burst's next quad (mod 96) */
#define E61_RING_ON     (*(s32 *)0x0604CF08)        /* the ring: 1 growing, 2 done */
#define E61_RING_T      (*(s32 *)0x0604CF0C)        /* its frames */
#define E61_Z           (*(s32 *)0x0604CF10)        /* the camera's phase (0 near side, 1 both sides) */
#define E61_S           (*(s32 *)0x0604CF14)        /* the stage */
#define E61_C2          (*(s32 *)0x0604CF18)        /* the stage's frames */
#define E61_H           (*(s8 *)0x0604CF1C)         /* the arcs and burst are on */
#define E61_W           (*(s32 *)0x0604CF20)        /* the arcs' growth (0 - 1.0) */
#define E61_G           (*(s8 *)0x0604CF24)         /* the random fade is on */
#define E61_X           (*(s32 *)0x0604CF28)        /* the scene's light angle (x 0x1000; +2 a frame) */
#define E61_J           (*(s8 *)0x0604CF2C)         /* counted down (30 at first; never read) */
#define E61_HOOK        ((u16 *)0x0604D420)         /* the glow's hook command (VDP1) */
#define E61_GLOW_PAL    ((u16 *)0x0604DD80)         /* the glow's 128 colours (CRAM 0x200) */
#define E61_GLOW_TEX    (*(u16 *)0x06050100)        /* the glow's texture handle */
#define E61_JOB_GRID    0x0604CDF0                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E61_JOB_TEX     0x0604CE18                  /* its texture (34; +48 its VDP1 address) */
#define E61_JOB_FLICK   0x0604CE5C                  /* the flicker (17; fx_dsp_flicker2) */
#define E61_JOB_A       0x0604CE84                  /* texture A's (34; +48 its VDP1 address) */
#define E61_JOB_B       0x0604CEC0                  /* texture B's */
#define E61_TA          ((u16 *)0x0604E080)         /* texture A's handle, [1] its 60-row part */
#define E61_TB          ((u16 *)0x0604E090)         /* texture B's, [1] a 32-row part (of A's) */
#define E61_RING_OBJ    ((EfObj *)0x060502B0)       /* 66 points, 32 quads */
#define E61_RING_ATTR   ((EfAttr *)0x06050130)
#define E61_RING_POLY   ((EfPoly *)0x06051490)
#define E61_RING_PTS    ((s32 (*)[3])0x06051710)
#define E61_RING_PT     ((s32 *)0x0604D460)         /* the ring's centre (the near side's part 32) */
#define E61_SC_R2       (*(s32 *)0x0604D470)        /* the second circle's radius */
#define E61_SC_R1       (*(s32 *)0x0604D46C)        /* the first's */
#define E61_SC_X        (*(s32 *)0x0604D474)        /* the ring's scale */
#define E61_SC_Y        (*(s32 *)0x0604D478)
#define E61_ROT         (*(s16 *)0x060500DC)        /* the arcs' last turn: this is the library's ef_cam_pitch at block 61's address (ef_after_begin and ef_cam_clamp write
 * it each frame; this block never does). NOTE (13 Nov 2026): the arcs' first turn, `ang' in e61_arcs_a and e61_arcs_b, is
 * atan2 (0, 0) when the near side's parts 9 and 32 stand over each other: a divide by zero whose quotient indexes
 * 0x8600A7A2, the SH-2's cache data array, so the original's angle is whatever the cache holds there (0xA776 in the
 * original's run, 0 in the C's): not reproducible, not a bug in the C */
#define E61_NEAR_PT     ((s32 *)0x060500D0)         /* the near side's point */
#define E61_V0          ((s32 *)0x060500F0)         /* the far side's centre */
#define E61_BURST_A     ((s32 *)0x060500A0)         /* a point the arcs give the burst (arc 4) */
#define E61_BURST_B     ((s32 *)0x060500B0)         /* and another (arc 10) */
#define E61_QOBJ        ((EfObj *)0x060502D0)       /* 12 arc objects of one quad */
#define E61_QPTS        ((s32 (*)[3])0x060503C0)    /* their points, 4 each */
#define E61_QATTR       ((EfAttr *)0x06051460)
#define E61_QPOLY       ((EfPoly *)0x06051470)
#define E61_BOBJ        ((EfObj *)0x06050110)       /* the burst: 96 quads, 384 points */
#define E61_BATTR       ((EfAttr *)0x06050600)
#define E61_BPOLY       ((EfPoly *)0x06050A80)      /* (the normals are the quads' velocities) */
#define E61_BPTS        ((s32 (*)[3])0x06051A30)

typedef struct { s32 a; s16 b; s16 pad; } E61Tab;
#define E61_QTAB        ((E61Tab *)0x06051200)      /* [12]: .b the arcs' phase */

/* the glow's set-up (e13_glow_init's kin: the colour cycle only for variant 4; run once here): the hook command (a 320 x
 * 240 polygon), the glow's texture (224 x 64) and its DSP jobs (the grid, fx_dsp_grid16c), 128 colours to CRAM 0x200
 * (k = |i - 64| + 64; d = (k - 64)/2, b = 2(k - 96), a = k - 96, each 0-31, each x 3/4 into blue, green and red:
 * variant 1 d, b, d; 2 a, b, a; 3 d, a, b; 4 d, b, a; no colour for any other) */
#define E61_C3(x) ((((x) * 3) / 4) & 31)
ORIG(0x0604B1BC) void e61_glow_init(void)
{
    u16 *c = E61_HOOK;
    s32 i, k, a, b, d, col;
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
    E61_GLOW_TEX = ef_handle_new();
    F32(E61_JOB_TEX, 48) = s1st_tex_set(E61_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E61_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E61_JOB_TEX, ef_variant == 4 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        a = k > 96 ? k - 96 : 0;
        if (a > 31)
            a = 31;
        if (a < 0)
            a = 0;
        b = (k - 96) * 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        d = (k - 64) / 2;
        if (d > 31)
            d = 31;
        if (d < 0)
            d = 0;
        col = 0;
        switch (ef_variant) {
        case 1:
            col = E61_C3(d) << 10 | E61_C3(b) << 5 | E61_C3(d) | 0x8000;
            break;
        case 2:
            col = E61_C3(a) << 10 | E61_C3(b) << 5 | E61_C3(a) | 0x8000;
            break;
        case 3:
            col = E61_C3(d) << 10 | E61_C3(a) << 5 | E61_C3(b) | 0x8000;
            break;
        case 4:
            col = E61_C3(d) << 10 | E61_C3(b) << 5 | E61_C3(a) | 0x8000;
            break;
        }
        E61_GLOW_PAL[i] = col;
    }
    s1st_cram_queue((u32)E61_GLOW_PAL, 0x200, 0x80);
}

/* the 12 arc objects: one quad (points 0, 1, 3, 2) in texture A's 60-row part, 48 bytes of points each, their phases 0 */
ORIG(0x0604B8F4) void e61_quads_init(void)
{
    s32 j;
    E61_QPOLY->v[0] = 0;
    E61_QPOLY->v[1] = 1;
    E61_QPOLY->v[2] = 3;
    E61_QPOLY->v[3] = 2;
    E61_QATTR->flag = 1;
    E61_QATTR->sort = 71;
    E61_QATTR->tex = E61_TA[1];
    E61_QATTR->atr = 0x14A8;
    E61_QATTR->col = 0xC210;
    E61_QATTR->gou = 0;
    E61_QATTR->dir = 34;
    for (j = 0; j <= 11; j++) {
        E61_QOBJ[j].pts = (u32)E61_QPTS + 48 * j;
        E61_QOBJ[j].npts = 48;
        E61_QOBJ[j].polys = (u32)E61_QPOLY;
        E61_QOBJ[j].npolys = 1;
        E61_QOBJ[j].attrs = (u32)E61_QATTR;
    }
    for (j = 0; j <= 11; j++) {
        E61_QTAB[j].a = 0;
        E61_QTAB[j].b = 0;
    }
}

/* the burst's object: 96 quads (points 4q, 4q + 1, 4q + 3, 4q + 2; velocity 0) in texture A's part over 384 points,
 * every point parked at y = 1000.0 */
ORIG(0x0604B9A4) void e61_burst_init(void)
{
    s32 j, q;
    for (j = 0; j <= 95; j++) {
        q = (s16)(j * 4);
        E61_BPOLY[j].norm[0] = 0;
        E61_BPOLY[j].norm[1] = 0;
        E61_BPOLY[j].norm[2] = 0;
        E61_BPOLY[j].v[0] = q;
        E61_BPOLY[j].v[1] = q + 1;
        E61_BPOLY[j].v[2] = q + 3;
        E61_BPOLY[j].v[3] = q + 2;
    }
    E61_BOBJ->pts = (u32)E61_BPTS;
    E61_BOBJ->npts = 0x180;
    E61_BOBJ->polys = (u32)E61_BPOLY;
    E61_BOBJ->npolys = 96;
    E61_BOBJ->attrs = (u32)E61_BATTR;
    for (j = 0; j <= 95; j++) {
        E61_BATTR[j].flag = 1;
        E61_BATTR[j].sort = 71;
        E61_BATTR[j].tex = E61_TA[0];
        E61_BATTR[j].atr = 0x14A8;
        E61_BATTR[j].col = 0xC210;
        E61_BATTR[j].gou = 0;
        E61_BATTR[j].dir = 34;
    }
    for (j = 0; j <= 0x17F; j++) {
        E61_BPTS[j][0] = 0;
        E61_BPTS[j][1] = 0x3E80000;
        E61_BPTS[j][2] = 0;
    }
}

/* the burst: a sound (0x23A) on the third call and every sixth; eight new quads a frame (the first four at p0, the
 * rest at p1; points 1 up to 4.0 off in x and y, 2 and 3 at the point; a velocity of a random length (1.0-2.0 x 10)
 * along a random upward angle (-abs of a random half) in x-y, z -9.0), each point 0.8 towards the one before it
 * (3 from 2, 2 from 1 at 0.5, 1 from 0), the head moved on while its y is under 1000.0 (kept at or under 0), the
 * velocities x 0.6; then the object drawn */
ORIG(0x0604BA78) void e61_burst(s32 *p0, s32 *p1)
{
    s32 i, j, q, k, x, y, z, r, len, a, t, u;
    s32 *p, *v, *h1, *h2, *h3;
    if (++E61_SND_N == 3)
        s1st_sound(0x23A);
    ef_sound_every(0x23A, 5);
    for (i = 0; i <= 7; i++) {
        q = E61_Q;
        E61_Q = (q + 1) % 96;
        p = i >= 4 ? p1 : p0;
        x = p[0];
        y = p[1];
        z = p[2];
        E61_BPTS[4 * q][0] = x;
        E61_BPTS[4 * q][1] = y;
        E61_BPTS[4 * q][2] = z;
        r = sgl_rand16();
        E61_BPTS[4 * q + 1][0] = x + (r - 0x8000) * 8;
        r = sgl_rand16();
        E61_BPTS[4 * q + 1][1] = y + (r - 0x8000) * 8;
        E61_BPTS[4 * q + 1][2] = z;
        E61_BPTS[4 * q + 2][0] = x;
        E61_BPTS[4 * q + 2][1] = y;
        E61_BPTS[4 * q + 2][2] = z;
        E61_BPTS[4 * q + 3][0] = x;
        E61_BPTS[4 * q + 3][1] = y;
        E61_BPTS[4 * q + 3][2] = z;
        len = (sgl_rand16() + 0x10000) * 10;
        a = (s16)sgl_rand16();
        if (a > 0)
            a = (s16)-a;
        t = sgl_cos(a);
        E61_BPOLY[q].norm[0] = sgl_mulfx(len, t);
        t = sgl_sin(a);
        E61_BPOLY[q].norm[1] = sgl_mulfx(len, t);
        E61_BPOLY[q].norm[2] = -0x90000;
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    for (j = 0; j <= 95; j++) {
        h1 = E61_BPTS[4 * j];
        h2 = E61_BPTS[4 * j + 1];
        h3 = E61_BPTS[4 * j + 2];
        p = E61_BPTS[4 * j + 3];
        for (k = 0; k <= 2; k++) {
            t = sgl_mulfx(h3[k], 0xCCCC);
            u = sgl_mulfx(p[k], 0x3333);
            p[k] = u + t;
        }
        for (k = 0; k <= 2; k++) {
            t = sgl_mulfx(h2[k], 0x8000);
            u = sgl_mulfx(h3[k], 0x8000);
            h3[k] = u + t;
        }
        for (k = 0; k <= 2; k++) {
            t = sgl_mulfx(h1[k], 0xCCCC);
            u = sgl_mulfx(h2[k], 0x3333);
            h2[k] = u + t;
        }
        v = E61_BPOLY[j].norm;
        if (h1[1] <= 0x3E7FFFF) {
            h1[0] += v[0];
            h1[1] += v[1];
            h1[2] += v[2];
            if (h1[1] >= 0)
                h1[1] = 0;
        }
        for (k = 0; k <= 2; k++)
            v[k] = sgl_mulfx(v[k], 0x9999);
    }
    sgl_cmd_queue_obj((u32)E61_BOBJ);
    s1st_15650();
}

/* the start (stub 0; once): ef_hit_wait with X014's effect code; textures A and B (32 x 124), the flicker job and
 * their jobs (ticked with the flicker's), A's 60-row part and a 32-row part (of A) as B's second handle; the ring
 * object (32 quads over two circles of 33 points), the colours, the arcs and the burst, the zoom to 45 degrees, the
 * bolt ramp, the lights at 0.7 and 0.4, the scene's flags +35 and +45 on, +27 off; 0 (-1 if it ran already) */
ORIG(0x0604BDE8) s32 e61_start(void)
{
    s32 k;
    if (E61_STARTED)
        return -1;
    E61_STARTED = 1;
    ef_hit_wait(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    E61_TA[0] = ef_handle_new();
    s1st_tex_set(E61_TA[0], 32, 124, 1, 0, 16);
    E61_TB[0] = ef_handle_new();
    s1st_tex_set(E61_TB[0], 32, 124, 1, 0, 16);
    F32(E61_JOB_A, 48) = s1st_tex_addr(E61_TA[0]);
    F32(E61_JOB_B, 48) = s1st_tex_addr(E61_TB[0]);
    ef_dsp_new(17, E61_JOB_FLICK, (u32)fx_dsp_flicker2, 1);
    s1st_dsp_job_chain(34, E61_JOB_A, 0);
    s1st_dsp_job_chain(34, E61_JOB_B, 0);
    E61_TA[1] = ef_handle_new();
    ef_tex_part(E61_TA[1], E61_TA[0], 64, 60, 2);
    E61_TB[1] = ef_handle_new();
    ef_tex_part(E61_TB[1], E61_TA[0], 32, 32, 2);
    E61_RING_OBJ->pts = (u32)E61_RING_PTS;
    E61_RING_OBJ->npts = 66;
    E61_RING_OBJ->polys = (u32)E61_RING_POLY;
    E61_RING_OBJ->npolys = 32;
    E61_RING_OBJ->attrs = (u32)E61_RING_ATTR;
    for (k = 0; k <= 31; k++) {
        E61_RING_ATTR[k].flag = 1;
        E61_RING_ATTR[k].sort = 71;
        E61_RING_ATTR[k].tex = E61_TA[0];
        E61_RING_ATTR[k].atr = 0x14A8;
        E61_RING_ATTR[k].col = 0xC210;
        E61_RING_ATTR[k].gou = 0;
        E61_RING_ATTR[k].dir = 34;
        E61_RING_POLY[k].v[0] = k;
        E61_RING_POLY[k].v[1] = k + 1;
        E61_RING_POLY[k].v[2] = k + 34;
        E61_RING_POLY[k].v[3] = k + 33;
    }
    fx_pal256(0);
    e61_quads_init();
    e61_burst_init();
    ef_zoom_to(45);                 /* (the original passes a second argument, 3, that ef_zoom_to doesn't read) */
    ef_ramps_fn(fx_ramp_bolt);
    ef_light_rgb(0xB333, 0xB333, 0xB333);
    ef_light_set(0x6666, 0x6666, 0x6666);
    F8(EF_SCENE, 35) = 1;
    F8(EF_SCENE, 27) = 0;
    F8(EF_SCENE, 45) = 1;
    return 0;
}

/* the ring drawn (first time: sound 0x213 and the centre from the near side's part 32; the circles 0 and 3.0 wide,
 * fx_ring33); for 30 frames the scale (x 1.0 + (29 - T) x 0.533, y T / 30) eases, then 1.0 both and the ring marked
 * done (2); at the centre, turned a quarter about x */
ORIG(0x0604C0F0) void e61_ring_draw(void)
{
    s32 t;
    if (!E61_RING_ON)
        return;
    if (!E61_RING_T) {
        s1st_sound(0x213);
        E61_SC_R2 = 0x30000;
        E61_SC_R1 = 0;
        x014_model_pt(EF_SIDE0, 32, E61_RING_PT);
    }
    fx_ring33(&E61_RING_OBJ->pts, E61_SC_R1, E61_SC_R2);
    t = E61_RING_T;
    if (t > 29) {
        E61_SC_X = 0x10000;
        E61_SC_Y = 0x10000;
        E61_RING_ON = 2;
    } else {
        E61_SC_X = ((29 - t) << 20) / 30 + 0x10000;
        E61_SC_Y = (t << 16) / 30;
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_translate(E61_RING_PT[0], E61_RING_PT[1], E61_RING_PT[2]);
    sgl_matrix_scale(E61_SC_X, E61_SC_Y, 0x10000);
    sgl_rot_x(0x4000);
    sgl_cmd_queue_obj((u32)E61_RING_OBJ);
    s1st_15650();
    E61_RING_T++;
}

/* arcs 0-7 (e61_arcs_b is arcs 8-11): each at the near side's part 9 (its y the part 32's), turned to face the part 32
 * (+ 0x2000 k), a point `dist' out along that (the two parts' distance in x-z), then lifted by (180.0 + 60.0 cos (phase
 * x 512)) x the growth W, scaled flat, turned by +-phase x 2048 (even arcs the other way) and sent 50.0 out; y x (1 - W);
 * its four points: its start twice, and +-12.0 across the matrix there; the object drawn; at full growth arc 4's end
 * kept for the burst; each phase + 1 */
ORIG(0x0604C25C) void e61_arcs_a(void)
{
    s32 a[3], b[3], v[3];
    s32 k, dx, dz, dist, ang, t, h;
    E61Tab *tab;
    s32 *pt;
    x014_model_pt(EF_SIDE0, 9, a);
    x014_model_pt(EF_SIDE0, 32, b);
    a[1] = b[1];
    dx = (a[0] - b[0]) >> 8;
    dz = (a[2] - b[2]) >> 8;
    t = sgl_mulfx(dx, dx);
    h = sgl_mulfx(dz, dz);
    dist = sgl_sqrt8(t + h) << 8;
    ang = (s16)ef_angle_xz(a, b);
    for (k = 0; k <= 7; k++) {
        tab = &E61_QTAB[k];
        s1st_15676();
        sgl_translate(a[0], a[1], a[2]);
        sgl_rot_y((s16)(ang + 0x2000 * k));
        sgl_transform_point(0, 0, dist, v);
        pt = E61_QPTS[4 * k];
        pt[0] = v[0];
        pt[3] = v[0];
        pt[1] = v[1];
        pt[4] = v[1];
        pt[2] = v[2];
        pt[5] = v[2];
        h = E61_W;
        t = sgl_cos((s16)(tab->b << 9));
        t = sgl_mulfx(t, 0x3C0000);
        t = sgl_mulfx(t + 0xB40000, h);
        sgl_translate(0, 0, dist + t);
        sgl_matrix_scale(0x10000, 0x10000, 0);
        if (k & 1)
            sgl_rot_y((s16)(tab->b << 11));
        else
            sgl_rot_y((s16)-(tab->b << 11));
        sgl_transform_point(0, 0, 0x320000, v);
        v[1] = sgl_mulfx(v[1], 0x10000 - E61_W);
        s1st_1568A(0);
        sgl_translate(v[0], v[1], v[2]);
        sgl_rot_y(E61_ROT);
        sgl_matrix_get_pos(v);
        sgl_transform_point(0xC0000, 0, 0, E61_QPTS[4 * k + 2]);
        sgl_transform_point(-0xC0000, 0, 0, E61_QPTS[4 * k + 3]);
        s1st_15650();
        sgl_cmd_queue_obj((u32)&E61_QOBJ[k]);
        if (E61_W == 0x10000 && k == 4) {
            E61_BURST_A[0] = v[0];
            E61_BURST_A[1] = v[1];
            E61_BURST_A[2] = v[2];
        }
        tab->b++;
    }
}

/* arcs 8-11 (e61_arcs_a's kin): at the near side's part 9 facing part 33, the turn starting at +0x20000 and +0x4000
 * an arc; lifted by 180.0 + 120.0 cos (phase x 0x333), not by W; sent 50.0 out, y 0; arc 10's end kept for the burst */
ORIG(0x0604C4C0) void e61_arcs_b(void)
{
    s32 a[3], b[3], v[3];
    s32 k, dx, dz, dist, ang, t, h;
    E61Tab *tab;
    s32 *pt;
    x014_model_pt(EF_SIDE0, 9, a);
    x014_model_pt(EF_SIDE0, 33, b);
    a[1] = b[1];
    dx = (a[0] - b[0]) >> 8;
    dz = (a[2] - b[2]) >> 8;
    t = sgl_mulfx(dx, dx);
    h = sgl_mulfx(dz, dz);
    dist = sgl_sqrt8(t + h) << 8;
    ang = (s16)ef_angle_xz(a, b) + 0x20000;
    for (k = 8; k <= 11; k++, ang += 0x4000) {
        tab = &E61_QTAB[k];
        s1st_15676();
        sgl_translate(a[0], a[1], a[2]);
        sgl_rot_y((s16)ang);
        sgl_transform_point(0, 0, dist, v);
        pt = E61_QPTS[4 * k];
        pt[0] = v[0];
        pt[3] = v[0];
        pt[1] = v[1];
        pt[4] = v[1];
        pt[2] = v[2];
        pt[5] = v[2];
        t = sgl_cos((s16)(tab->b * 0x333));
        t = sgl_mulfx(t, 0x780000);
        sgl_translate(0, 0, dist + (t + 0xB40000));
        sgl_matrix_scale(0x10000, 0x10000, 0);
        if (k & 1)
            sgl_rot_y((s16)(tab->b << 11));
        else
            sgl_rot_y((s16)-(tab->b << 11));
        sgl_transform_point(0, 0, 0x320000, v);
        s1st_1568A(0);
        sgl_translate(v[0], 0, v[2]);
        sgl_rot_y(E61_ROT);
        sgl_matrix_get_pos(v);
        sgl_transform_point(0xC0000, 0, 0, E61_QPTS[4 * k + 2]);
        sgl_transform_point(-0xC0000, 0, 0, E61_QPTS[4 * k + 3]);
        s1st_15650();
        sgl_cmd_queue_obj((u32)&E61_QOBJ[k]);
        if (k == 10) {
            E61_BURST_B[0] = v[0];
            E61_BURST_B[1] = v[1];
            E61_BURST_B[2] = v[2];
        }
        tab->b++;
    }
}

/* the frame task: (with the random fade on: 40% of the frames a grey fade of 31-62, else none); the scene's light 100.0
 * round the far side's centre (X x 0x1000, +2 a frame) 50.0 up; the stage machine (see the top); the camera: the
 * arcs, arcs and burst when on; the ring; the fit (near side's part 32 alone, then both sides) and the ease */
ORIG(0x0604C6F8) void e61_main_task(void)
{
    s16 fade[3];
    s32 w[3], p[3];
    s32 prev, c2, v, size;
    u8 *m;
    fade[0] = -70;
    fade[1] = -70;
    fade[2] = -70;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (E61_G) {
        if (s1st_random(100) > 39)
            v = 0;
        else
            v = (sgl_rand16() & 31) + 31;
        fade[0] = v >> 1;
        fade[1] = v >> 1;
        fade[2] = v;
        s1st_fade(31, 1, fade);
    }
    v = sgl_mulfx(sgl_sin((s16)(E61_X << 12)), 0x640000);
    F32(EF_SCENE, 12) = E61_V0[0] + v;
    F32(EF_SCENE, 16) = -0x320000;
    v = sgl_mulfx(sgl_cos((s16)(E61_X << 12)), 0x640000);
    F32(EF_SCENE, 20) = E61_V0[2] + v;
    F8(EF_SCENE, 25) = 1;
    E61_X += 2;
    ef_near_point(E61_NEAR_PT);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        ef_far_point(E61_V0);
    else
        x014_model_mid(EF_SIDE0, E61_V0);
    s1st_15650();
    s1st_debug_number(E61_S, 10, 10);
    c2 = ++E61_C2;
    prev = E61_S;
    if (prev == 0) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105) && F8(m, 0xE8))
            E61_S = prev + 1;
    } else if (prev == 1) {
        if (c2 == 15) {
            E61_RING_ON = 1;
            E61_RING_T = 0;
            E61_S = prev + 1;
        }
    } else if (prev == 2) {
        if (E61_RING_ON == 2)
            E61_S = prev + 1;
    } else if (prev == 3) {
        if (c2 == 1)
            E61_S = prev + 1;
    } else if (prev == 4) {
        if (c2 == 20) {
            x014_model_light(EF_SIDE0, 0);
            m = EF_SIDE0;
            if (m && F8(m, 0x105))
                F16(m, 0x116) = 1;
            E61_G = 1;
            E61_H = 1;
            E61_W = 0;
            E61_S++;
        }
    } else if (prev == 5) {
        E61_W += 0x28F;
        if (E61_W > 0x3333) {
            E61_W = 0x10000;
            E61_Z = 1;
            ef_zoom_to(100);
            E61_C2 = 0;
            E61_S++;
        }
    } else if (prev == 6) {
        if (c2 == 60) {
            x014_effect_done();
            E61_S++;
        }
    } else if (prev == 7) {
        if (ef_scene_step() < 0) {
            ef_ramps_fn(fx_ramp_bolt);
            E61_C2 = 30;
            E61_S--;
            prev = E61_S;
        }
    }
    if (E61_S != prev)
        E61_C2 = 0;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_after_begin();
    if (E61_H) {
        if (E61_J)
            E61_J--;
        e61_arcs_a();
        e61_arcs_b();
        e61_burst(E61_BURST_A, E61_BURST_B);
    }
    s1st_15650();
    e61_ring_draw();
    x014_fit_clear();
    if (!E61_Z) {
        x014_model_pt(EF_SIDE0, 32, p);
        size = x014_cam_point(EF_SIDE0, w, 2);
        w[1] = p[1];
        x014_fit_add(w, sgl_mulfx(size, 0x6666));
        ef_cam_clamp(0, 0x888, -0x8000, 0x888);
        x014_cam_fit(0);
    } else if (E61_Z == 1) {
        size = x014_cam_point(EF_SIDE0, w, 2);
        x014_fit_add(w, sgl_mulfx(size, 0x4CCC));
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            size = x014_cam_point(EF_FAR, w, 2);
            x014_model_mid(EF_FAR, w);
        } else {
            w[0] = 0;
            w[1] = -0xF0000;
            w[2] = 0x320000;
            size = 0xA0000;
        }
        x014_fit_add(w, size);
        ef_cam_clamp(0xE38, 0x888, -0x78E4, 0x888);
        x014_cam_fit(0);
    }
    ef_cam_ease(0x1999, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
}

/* the end (stub 2): the arcs and burst off, the near side's light table back (-1), a grey fade (0x80 each, mode 29),
 * ef_end_fade2; 0 */
ORIG(0x0604CC2C) s32 e61_end(void)
{
    s16 fade[3];
    E61_H = 0;
    x014_model_light(EF_SIDE0, -1);
    fade[0] = 0x80;
    fade[1] = 0x80;
    fade[2] = 0x80;
    s1st_fade(29, 1, fade);
    ef_end_fade2();
    return 0;
}
