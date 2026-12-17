/* A spell effect (EFFECT.BIN block 37; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): a cone of
 * light on the floor round the target and four ribbons that follow eight orbiting quads, with Blaze's glow and colour
 * kit (block 6). The start (no hit wait) runs the usual ef_start, the glow (e37_glow_init: block 6's with another
 * colour scaling and no cycle job), two 64 x 62 textures A and B (flickered by a DSP job) and 28-row parts of both,
 * then the colours (e37_pal_low), the cone's 32 quads (e37_ribs_init: 33 x 2 points, faces taking A and B in turn),
 * the eight quads' object (e37_quads_init) and four ribbons of 16 faces (e37_ribbons_init), zoom 90. The frame task
 * runs a stage counter (0: 60 frames, the camera on the near side's point; 1: wait 15, sound 0x252; 2: the cone's
 * radius grows 0x4CCC a frame to 20.0, sound 0x280, the quads and ribbons start; 3: wait 15, camera mode 2; 6: stage
 * requeue, at 50 frames x014_effect_done; 7: the scene step, then fire colours and back to 6 for 20 frames), the
 * scene's light-point circling a point 100.0 out, and once the circle is complete the camera: the near side's point
 * and the far side's centre (the quads' orbit centre), three modes (0: round the near side; 1: round the orbit's
 * points; 2: both sides). The end (stub 2) is e37_end. */
#include "effect.h"

typedef struct {
    s32 spin;                       /* 0x0604C864: the quads' turn (counted up a frame) */
    s8 started;                     /* the start ran (once only) */
    s32 mode;                       /* the camera's mode (0-2) */
    s32 stage;                      /* the stage counter (0-3, 6, 7) */
    s32 timer;                      /* the frames in this stage */
    s32 prev;                       /* the stage at the start of the frame */
    s32 radius;                     /* the cone's radius (0: not drawn) */
    s8 on;                          /* the quads and ribbons are drawn */
    s32 ang;                        /* the scene light's angle (x 0x1000; +2 a frame) */
    s32 turn;                       /* the orbit points' turn (counts while on) */
} E37Vars;
#define E37V            ((E37Vars *)0x0604C864)

#define E37_JOB_GLOW_A  0x0604C75C                  /* DSP job records: the glow's grid (17) */
#define E37_JOB_GLOW    0x0604C784                  /* the glow's texture (34; +48 its VDP1 address) */
#define E37_JOB_FLICK   0x0604C7C4                  /* the textures' flicker (17) */
#define E37_JOB_A       0x0604C7EC                  /* texture A's (34) */
#define E37_JOB_B       0x0604C828                  /* texture B's (34) */
#define E37_HOOK        ((u16 *)0x0604CD7C)         /* the glow's hook command (VDP1) */
#define E37_GLOW_PAL    ((u16 *)0x0604D33C)         /* the glow's 128 colours (CRAM 0x200) */
#define E37_LOW         ((u16 *)0x0604D43C)         /* e37_pal_low's 128 colours (CRAM 0x100) */
#define E37_DSP         ((s32 *)0x0604F53C)         /* [1]: the flicker job */
#define E37_TEX_A       (*(u16 *)0x0604F544)        /* the textures' handles */
#define E37_TEX_B       (*(u16 *)0x0604F546)
#define E37_TEX_C       (*(u16 *)0x0604F548)        /* a 28-row part of A (from row 34) */
#define E37_TEX_D       (*(u16 *)0x0604F54A)        /* and of B */
#define E37_ROT         (*(s16 *)0x0604F56C)        /* the quads' turn (never set) */
#define E37_BUF         ((s32 *)0x0604F580)         /* a point the scene's light circles (never set) */
#define E37_CONE_PTS    ((s32 (*)[3])0x0604F590)    /* 33 points at the centre, then 33 on a circle */
#define E37_GLOW_TEX    (*(u16 *)0x0604F8A8)        /* the glow's texture handle */
#define E37_QUAD_POLY   ((EfPoly *)0x0604F8B0)      /* 1 */
#define E37_RIB_POLY    ((EfPoly *)0x0604F8D0)      /* 16 */
#define E37_CONE_POLY   ((EfPoly *)0x0604FA10)      /* 32 */
#define E37_QUAD_OBJ    ((EfObj *)0x0604FC90)       /* 8 */
#define E37_CONE_OBJ    ((EfObj *)0x0604FD30)
#define E37_CONE_ATTR   ((EfAttr *)0x0604FD50)      /* 32 */
#define E37_RIB_OBJ     ((EfObj *)0x0604FED0)       /* 4 */
#define E37_RIB_PTS     ((s32 (*)[34][3])0x0604FF20)    /* 4 ribbons of 17 x 2 points */
#define E37_RIB_ATTR    ((EfAttr *)0x06050580)      /* 16 */
#define E37_QUAD_PTS    ((s32 (*)[3])0x06050640)    /* 8 x 4 */
#define E37_B           ((s32 *)0x060507C0)         /* the far side's centre */
#define E37_A           ((s32 (*)[3])0x060507D0)    /* the near side's point, and two points round the far side's centre */
#define E37_LOW_IX      ((u16 *)0x06050800)         /* the colours' indices in the bank (0 for black) */
#define E37_QUAD_ATTR   ((EfAttr *)0x06050A00)      /* 1 */

/* the glow's set-up (block 6's e06_glow_init; no cycle job): a hook command for VDP1 (a 320 x 240 polygon), the glow's
 * texture (168 x 48) and its DSP jobs, the cycle's table, 128 colours (a ramp from the middle out, each 2/3 then 3/4)
 * to CRAM 0x200 */
ORIG(0x0604B238) void e37_glow_init(void)
{
    u16 *c = E37_HOOK;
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
    E37_GLOW_TEX = ef_handle_new();
    F32(E37_JOB_GLOW, 48) = s1st_tex_set(E37_GLOW_TEX, 0xA8, 48, 2, 0, 16);
    ef_dsp_new(17, E37_JOB_GLOW_A, (u32)fx_dsp_grid, 1);
    s1st_dsp_job_chain(34, E37_JOB_GLOW, 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        b = k > 96 ? k - 96 : 0;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        r = (k - 64) / 2;
        if (r < 0)
            r = 0;
        if (r > 31)
            r = 31;
        b = b * 2 / 3;
        g = g * 2 / 3;
        r = r * 2 / 3;
        E37_GLOW_PAL[i] = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (r * 3 / 4 & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E37_GLOW_PAL, 0x200, 0x80);
}

/* the bank's lower half (block 6's e06_pal_low): 128 colours (blue i - 96, green 2(i - 96), red 3/2 (i + 7 x (variant
 * - 1) - 90), clamped; variant 5 swaps red and blue; black 0) to CRAM 0x100, their indices (i << 8 | i - 1) */
ORIG(0x0604B640) void e37_pal_low(void)
{
    s32 j, r, g, b, c;
    for (j = 0; j <= 127; j++) {
        b = j > 96 ? j - 96 : 0;
        g = (j - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        r = (j + (ef_variant - 1) * 7 - 90) * 3 / 2;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        if (ef_variant == 5)
            c = (r & 31) << 10 | (g & 31) << 5 | (b & 31);
        else
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31);
        c |= 0x8000;
        if (c == 0x8000)
            c = 0;
        E37_LOW[j] = c;
        E37_LOW_IX[j] = c && j ? j << 8 | (j - 1) : 0;
    }
    s1st_cram_queue((u32)E37_LOW, 0x100, 0x80);
}

/* the cone's quads: 32 attributes (A and B in turn, order 70), faces (i + 34, i + 33, i, i + 1) over 33 x 2 points,
 * and their object */
ORIG(0x0604B880) void e37_ribs_init(void)
{
    s32 i;
    EfObj *o;
    EfAttr *at = E37_CONE_ATTR;
    for (i = 0; i <= 31; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = i & 1 ? E37_TEX_B : E37_TEX_A;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
        E37_CONE_POLY[i].v[0] = i + 34;
        E37_CONE_POLY[i].v[1] = i + 33;
        E37_CONE_POLY[i].v[2] = i;
        E37_CONE_POLY[i].v[3] = i + 1;
    }
    o = E37_CONE_OBJ;
    o->pts = (u32)E37_CONE_PTS;
    o->npts = 66;
    o->polys = (u32)E37_CONE_POLY;
    o->npolys = 32;
    o->attrs = (u32)E37_CONE_ATTR;
}

/* the cone at a radius: 33 points at the centre and 33 round it (every 0x800 in x, y); drawn at the near side's point,
 * and with variant 2 up also at the two points round the far side's centre, turned to face it, at 0.4 the size */
ORIG(0x0604B948) void e37_cone(s32 radius)
{
    s32 i, a;
    for (i = 0, a = 0; i <= 32; i++, a += 0x800) {
        E37_CONE_PTS[i][0] = 0;
        E37_CONE_PTS[i][1] = 0;
        E37_CONE_PTS[i][2] = 0;
        E37_CONE_PTS[33 + i][0] = sgl_mulfx(sgl_cos((s16)a), radius);
        E37_CONE_PTS[33 + i][1] = sgl_mulfx(sgl_sin((s16)a), radius);
        E37_CONE_PTS[33 + i][2] = 0;
    }
    s1st_15620();
    sgl_translate(E37_A[0][0], E37_A[0][1], E37_A[0][2]);
    sgl_cmd_queue_obj((u32)E37_CONE_OBJ);
    s1st_15650();
    if (ef_variant > 1) {
        s1st_15620();
        sgl_translate(E37_A[1][0], E37_A[1][1], E37_A[1][2]);
        sgl_rot_y((s16)ef_angle_xz(E37_A[1], E37_B));
        sgl_matrix_scale(0x6666, 0x6666, 0x6666);
        sgl_cmd_queue_obj((u32)E37_CONE_OBJ);
        s1st_15650();
        s1st_15620();
        sgl_translate(E37_A[2][0], E37_A[2][1], E37_A[2][2]);
        sgl_rot_y((s16)ef_angle_xz(E37_A[2], E37_B));
        sgl_matrix_scale(0x6666, 0x6666, 0x6666);
        sgl_cmd_queue_obj((u32)E37_CONE_OBJ);
        s1st_15650();
    }
}

/* the four ribbons: 16 attributes (A and B in turn, order 70), faces (i, i + 1, i + 18, i + 17) and four objects of 34
 * points each */
ORIG(0x0604BAA4) void e37_ribbons_init(void)
{
    s32 i, k;
    EfObj *o;
    EfAttr *at = E37_RIB_ATTR;
    for (i = 0; i <= 15; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = i & 1 ? E37_TEX_B : E37_TEX_A;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
        E37_RIB_POLY[i].v[0] = i;
        E37_RIB_POLY[i].v[1] = i + 1;
        E37_RIB_POLY[i].v[2] = i + 18;
        E37_RIB_POLY[i].v[3] = i + 17;
    }
    for (k = 0, o = E37_RIB_OBJ; k <= 3; k++, o++) {
        o->pts = (u32)E37_RIB_PTS[k];
        o->npts = 0x88;
        o->polys = (u32)E37_RIB_POLY;
        o->npolys = 16;
        o->attrs = (u32)E37_RIB_ATTR;
    }
}

/* a ribbon k moves on: each of its 16 points takes the one before's x and z (its y falls 25.0 over the length, 0 at
 * the end), the second row the same at y 0, and the head is the point v (y -25.0 above the second row's 0) */
ORIG(0x0604BB84) void e37_ribbon_step(s32 k, s32 *v)
{
    s32 j;
    for (j = 16; j != 0; j--) {
        E37_RIB_PTS[k][j][0] = E37_RIB_PTS[k][j - 1][0];
        E37_RIB_PTS[k][j][2] = E37_RIB_PTS[k][j - 1][2];
        E37_RIB_PTS[k][j][1] = (16 - j) * -0x190000 / 16;
        E37_RIB_PTS[k][j + 17][0] = E37_RIB_PTS[k][j + 16][0];
        E37_RIB_PTS[k][j + 17][2] = E37_RIB_PTS[k][j + 16][2];
        E37_RIB_PTS[k][j + 17][1] = 0;
    }
    E37_RIB_PTS[k][0][0] = v[0];
    E37_RIB_PTS[k][0][1] = -0x190000;
    E37_RIB_PTS[k][0][2] = v[2];
    E37_RIB_PTS[k][17][0] = v[0];
    E37_RIB_PTS[k][17][1] = 0;
    E37_RIB_PTS[k][17][2] = v[2];
}

/* the four ribbons drawn */
ORIG(0x0604BC50) void e37_ribbons_draw(void)
{
    s32 k;
    for (k = 0; k <= 3; k++)
        sgl_cmd_queue_obj((u32)&E37_RIB_OBJ[k]);
}

/* the eight quads' set-up: one attribute (texture C, order 70), one face (0, 1, 3, 2) and eight objects of 4 points
 * (32 counted) */
ORIG(0x0604BC80) void e37_quads_init(void)
{
    s32 k;
    EfObj *o;
    EfAttr *at = E37_QUAD_ATTR;
    at->flag = 1;
    at->sort = 70;
    at->tex = E37_TEX_C;
    at->atr = 0x14A0;
    at->col = 0x4100;
    at->gou = 0;
    at->dir = 2;
    E37_QUAD_POLY->v[0] = 0;
    E37_QUAD_POLY->v[1] = 1;
    E37_QUAD_POLY->v[2] = 3;
    E37_QUAD_POLY->v[3] = 2;
    for (k = 0, o = E37_QUAD_OBJ; k <= 7; k++, o++) {
        o->pts = (u32)E37_QUAD_PTS[k * 4];
        o->npts = 32;
        o->polys = (u32)E37_QUAD_POLY;
        o->npolys = 1;
        o->attrs = (u32)E37_QUAD_ATTR;
    }
}

/* the eight quads: quad k orbits the far side's centre (radius 30.0 + 10.0 x (k % 4), a heading of the turn and a
 * random 0-255, k odd the other way), its two points at +-12.0 along the turned x, its other two the near side's point
 * (quads 0-3, which also move ribbon k on), the first orbit point (4, 5) or the second (6, 7); drawn (variant 1: quads
 * 0-3 only) */
ORIG(0x0604BD14) void e37_quads(void)
{
    s32 k, ang, ang2, rad, c, t;
    s32 pos[3];
    s32 (*q)[3];
    ang = 0;
    ang2 = 0;
    q = E37_QUAD_PTS;
    for (k = 0; k <= 7; k++, q += 4, ang += 0x1000, ang2 += 0x1800) {
        rad = (k & 3) * 0xA0000 + 0x1E0000;
        c = sgl_mulfx(sgl_cos((s16)(ang + (E37V->spin << 10))), rad);
        t = (s16)((E37V->spin << 8) + ang2 + s1st_random(0x100));
        if (k & 1)
            t = (s16)-t;
        pos[0] = E37_B[0] + sgl_mulfx(sgl_cos(t), c);
        pos[1] = 0;
        pos[2] = E37_B[2] + sgl_mulfx(sgl_sin(t), c);
        s1st_15676();
        sgl_translate(pos[0], pos[1], pos[2]);
        sgl_rot_y(E37_ROT);
        sgl_matrix_get_pos(pos);
        sgl_transform_point(0xC0000, 0, 0, q[0]);
        sgl_transform_point(-0xC0000, 0, 0, q[1]);
        s1st_15650();
        if (k <= 3)
            e37_ribbon_step(k, pos);
        q[2][0] = E37_A[0][0];
        q[2][1] = E37_A[0][1];
        q[2][2] = E37_A[0][2];
        q[3][0] = E37_A[0][0];
        q[3][1] = E37_A[0][1];
        q[3][2] = E37_A[0][2];
        if ((u32)(k - 4) <= 1) {
            q[2][0] = E37_A[1][0];
            q[2][1] = E37_A[1][1];
            q[2][2] = E37_A[1][2];
            q[3][0] = E37_A[1][0];
            q[3][1] = E37_A[1][1];
            q[3][2] = E37_A[1][2];
        }
        if ((u32)(k - 6) <= 1) {
            q[2][0] = E37_A[2][0];
            q[2][1] = E37_A[2][1];
            q[2][2] = E37_A[2][2];
            q[3][0] = E37_A[2][0];
            q[3][1] = E37_A[2][1];
            q[3][2] = E37_A[2][2];
        }
        sgl_cmd_queue_obj((u32)&E37_QUAD_OBJ[k]);
        if (ef_variant == 1 && k == 3)
            break;
    }
    E37V->spin++;
}

/* the effect's start (stub 0; once): -1 if it ran already, else 0 */
ORIG(0x0604BF40) s32 e37_start(void)
{
    u16 *t;                          /* the registers hold the variables' base: fewer literal words */
    u8 *ja, *jb;
    if (E37V->started)
        return -1;
    E37V->started = 1;
    ef_start(EF_CODE);
    e37_glow_init();
    F8(EF_SCENE, 26) = 1;
    t = &E37_TEX_A;
    __asm__("" : "+r"(t));
    t[0] = ef_handle_new();
    s1st_tex_set(t[0], 64, 62, 2, 0, 16);
    t[1] = ef_handle_new();
    s1st_tex_set(t[1], 64, 62, 2, 0, 16);
    t[2] = ef_handle_new();
    ef_tex_part(t[2], t[0], 34, 28, 2);
    t[3] = ef_handle_new();
    ef_tex_part(t[3], t[1], 34, 28, 2);
    ja = (u8 *)E37_JOB_A;
    jb = (u8 *)E37_JOB_B;
    __asm__("" : "+r"(ja), "+r"(jb));
    F32(ja, 48) = s1st_tex_addr(t[0]);
    F32(jb, 48) = s1st_tex_addr(t[1]);
    ((s32 *)t)[-1] = ef_dsp_new(17, E37_JOB_FLICK, (u32)fx_dsp_flicker3, 0);
    s1st_dsp_job_chain(17, E37_JOB_FLICK, (u32)fx_dsp_flicker3);
    s1st_dsp_job_chain(34, (u32)ja, 0);
    s1st_dsp_job_chain(34, (u32)jb, 0);
    e37_pal_low();
    e37_ribs_init();
    e37_quads_init();
    e37_ribbons_init();
    ef_zoom_to(90);
    return 0;
}

/* the frame task (stub 1; see the top) */
ORIG(0x0604C0B0) void e37_main_task(void)
{
    E37Vars *e = E37V;
    u8 *sc;
    s32 v[9], dx, dz, d, size;
    fx_glow_draw();
    sc = EF_SCENE;
    F32(sc, 12) = sgl_cos((s16)(e->ang << 12)) * 100 + E37_BUF[0];
    F32(sc, 16) = -0x320000;
    F32(sc, 20) = sgl_sin((s16)(e->ang << 12)) * 100 + E37_BUF[2];
    F8(sc, 25) = 1;
    e->ang += 2;
    s1st_dsp_tick(E37_DSP[1]);
    e->prev = e->stage;
    s1st_debug_number(e->stage, 10, 3);
    s1st_debug_number(e->timer, 10, 4);
    switch (e->stage) {
    case 0:
        if (e->timer == 60) {
            e->mode = 1;
            e->stage++;
        }
        break;
    case 1:
        if (e->timer == 15) {
            s1st_sound(0x252);
            e->stage++;
        }
        break;
    case 2:
        e->radius += 0x4CCC;
        if (e->radius > 0x13FFFF) {
            e->radius = 0x140000;
            e->on = 1;
            s1st_sound(0x280);
            e->stage++;
        }
        break;
    case 3:
        if (e->timer == 15) {
            e->mode = 2;
            e->stage = 6;
        }
        break;
    case 6:
        ef_stage_requeue();
        if (e->timer == 50) {
            x014_effect_done();
            e->stage++;
        }
        break;
    case 7:
        if (ef_scene_step() < 0) {
            ef_ramps_fn(fx_ramp_fire);
            e->timer = 30;
            e->stage--;
            e->prev = e->stage;
        }
        break;
    }
    e->timer++;
    if (e->prev != e->stage)
        e->timer = 0;
    if (ef_circle_t <= 15)
        return;
    x014_model_pt(EF_SIDE0, 32, v);
    v[1] = -0x370000;
    x014_model_mid(EF_FAR, v + 3);
    dx = (v[3] - v[0]) >> 8;
    dz = (v[5] - v[2]) >> 8;
    d = sgl_sqrt8(sgl_mulfx(dx, dx) + sgl_mulfx(dz, dz)) << 8;
    E37_A[0][0] = v[0];
    E37_A[0][1] = v[1];
    E37_A[0][2] = v[2];
    E37_B[0] = v[3];
    E37_B[1] = v[4];
    E37_B[2] = v[5];
    s1st_15676();
    sgl_translate(v[3], v[1], v[5]);
    sgl_rot_y((s16)(e->turn * 3 << 8));
    sgl_transform_point(0, 0, d, E37_A[1]);
    sgl_rot_y((s16)(e->turn * -0x800));
    sgl_transform_point(0, 0, d, E37_A[2]);
    s1st_15650();
    if (e->on)
        e->turn++;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (e->radius)
        e37_cone(e->radius);
    if (e->on) {
        e37_quads();
        e37_ribbons_draw();
    }
    s1st_15650();
    x014_fit_clear();
    if (e->mode == 0) {
        x014_cam_point(EF_SIDE0, v + 6, 2);
        x014_fit_add(v + 6, 0xD0000);
        ef_cam_clamp(0xE38, 0x888, 0x71C7, 0x888);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (e->mode == 1) {
        x014_fit_add(E37_A[0], 0x70000);
        ef_cam_clamp(0xE38, 0x888, 0x78E3, 0x888);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (e->mode == 2) {
        size = x014_cam_point(EF_SIDE0, v + 6, 2);
        x014_fit_add(v + 6, sgl_mulfx(size, 0x10000));
        if (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47)) {
            size = x014_cam_point(EF_FAR, v + 6, 2);
            x014_model_mid(EF_FAR, v + 6);
            x014_fit_add(v + 6, sgl_mulfx(size, 0xE666));
        }
        ef_cam_clamp(0x71C, 0x888, 0x6AAA, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0x4CCC, 0, 0x640000);
    }
    F8(EF_SCENE, 28) = 1;
}

/* the end (stub 2): a red fade, ef_end_fade, a sound; 0 */
ORIG(0x0604C5A4) s32 e37_end(void)
{
    s16 rgb[3];
    rgb[0] = 0x80;
    rgb[1] = 0;
    rgb[2] = 0;
    s1st_fade(29, 1, rgb);
    ef_end_fade();
    s1st_sound(0x220);
    return 0;
}
