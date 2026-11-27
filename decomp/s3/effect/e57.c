/* A summon's effect (EFFECT.BIN block 57; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the Demon
 * King (spell 0x3F), ef_variant 1 and 2 in the effect test's fires (captured s63l0 / s63l1; the block's own code never
 * reads the variant), fired from the effect test, not from a battle cast. Like blocks 21-24 and 30 the near side's model
 * is kept (ef_keep_side0) and swapped for the creature's (model 0x20C7), shown from stage 5 at 5.0 beyond the centre
 * (E57_V). The block's own drawing: a flat ring of 32 quads on 33 + 33 points (e57_start) whose two radii E57_RAD1 /
 * E57_RAD2 the frame task writes each frame (fx_ring33; stage 2 grows the outer to 100.0, stage 3 the inner to 50.0, the
 * end brings both down), textured by the flickering 32 x 124 texture and lit by a 256-colour palette (fx_pal256); a second
 * ring object of the same shape, drawn by the shock task (e57_task2) from the creature's parts 17 and 16, textured by a
 * 32 x 1 colour strip laid out on the stack; 32 sparks (e57_init / e57_sparks: block 22's, launched from a circle of
 * radius E57_RAD1 round the centre and without the variant clamp); up to 40 billboard puffs of four 80 x 80 pictures
 * unpacked from the block's data (e57_init_b / e57_particles; they start at the creature's part 32 once the animation's
 * flag +0xE8 is set); two ribbons of 10 points between the creature's parts 34 and 35, each link blended from the one
 * before (e57_lines with e57_lerp; their 32 x 64 texture, the four 16-row strips and the 128-colour palette are set up
 * by e57_tabs / e57_pal). Stages 0-10 are block 22's kind (stage 9 counts 60 frames before X014's effect-done; stage 10
 * goes back to 9 for 30 frames when the scene's step goes down); the camera has three shapes (E57_MODE: round E57_V,
 * round the creature's part 0 point, round both models); the flash of colour (E57_EC) is from stage 8; the end (stub 2)
 * shows the creature a moment, hides it, brings the radii down and puts the near side's model back.
 *
 * Like block 21 the block's library has twelve functions whose copies name variables beyond the area end (ef_centre
 * 0x06051C80 ...), so the build's signature does not match them to the library: ef_fade_task, ef_fade_start,
 * ef_circle_task, ef_circle_draw, ef_begin, ef_centre_save / load, ef_mid_save / load, ef_view, ef_after_begin and
 * ef_cam_clamp. Their instructions are block 21's word for word (only the literals differ: the variables 0x734 lower
 * inside the area, 0x890 higher beyond it), so they are written below as block 21's text with this block's addresses
 * (the unresolved variables as macros). */
#include "effect.h"

#define x014_anim_find   CALLF(0x06088120, u8 *, (u8 *, s32))   /* export 24: an animation file of a model */
#define x014_anim_frames CALLF(0x0608812C, s32, (u8 *))        /* export 25: a part of an animation file (its frame count) */

/* the library's variables this block names beyond the area end (lib_effect.c's names at this block's addresses; the
 * ones in the area (ef_circle_t, ef_orbit_step ...) are resolved by the build) */
#define ef_fade_n       (*(s32 *)0x0604D490)
#define ef_fade_done    (*(s32 *)0x0604D494)
#define ef_circle_wall  (*(u8 *)0x0604D49C)
#define ef_variant      (*(s32 *)0x0604D3FC)
#define ef_orbit_on     (*(u8 *)0x0604D4A4)
#define ef_circle_spin  (*(s32 *)0x0604D4A8)
#define ef_orbit_a      (*(s32 *)0x0604D4AC)
#define ef_mid2         ((s32 *)0x06051C70)
#define ef_cam_pitch    (*(s16 *)0x06051C7C)
#define ef_centre       ((s32 *)0x06051C80)
#define ef_cam_yaw      (*(s16 *)0x06051C8C)
#define ef_centre2      ((s32 *)0x06051C90)
#define ef_zoom0        (*(s32 *)0x06051C9C)
#define ef_mid          ((s32 *)0x06051CA0)
#define ef_lights_on    (*(s32 *)0x06051CAC)

#define E57_RAD1        (*(s32 *)0x0604D4E4)        /* the near ring's outer radius (stage 3 grows it to 50.0), the sparks' start radius */
#define E57_RAD2        (*(s32 *)0x0604D4E8)        /* the far ring's (stage 2 grows it to 100.0) */
#define E57_EC          (*(u8 *)0x0604D4EC)         /* from stage 8: the flash of colour */
#define E57_ED          (*(u8 *)0x0604D4ED)         /* from stage 8: the puffs (2 in the end: no new ones) */
#define E57_SPK         (*(s32 *)0x0604D4F0)        /* the next spark (0-31) */
#define E57_SPK2        (*(s32 *)0x0604D4F4)        /* the sparks' calls (counted, not read) */
#define E57_JPH         (*(s32 *)0x0604D4F8)        /* the palette phase of the texture jobs */
#define E57_JOB_A       0x0604D4FC                  /* DSP job: the flicker (fx_dsp_flicker2) */
#define E57_JOB_TA      0x0604D524                  /* texture A's job (+4 its colours, +48 its VDP1 address) */
#define E57_JOB_TB      0x0604D560                  /* (its colours only) */
#define E57_PACKED      0x0604D59C                  /* the four 80 x 80 pictures, packed */
#define E57_CRAM8A      ((u16 *)0x0604F08A)         /* the pictures' 256 colours (CRAM 0x100) */
#define E57_JOB_X       0x0604F28C                  /* DSP job (+48 the 32 x 64 texture's VDP1 address; ef_dsp_new kind 34) */
#define E57_DT          ((s32 *)0x0604F2C8)         /* the puffs' four scales (data) */
#define E57_COPY        (*(u8 *)0x0604F2D8)         /* the ribbons' ends are to be copied once (data) */
#define E57_STARTED     (*(s8 *)0x0604F2D9)         /* the start ran (once only) */
#define E57_RADII       ((s32 *)0x0604F2DC)         /* the rings' radii (3, data) */
#define E57_T2C         (*(s32 *)0x0604F2E8)        /* the shock rings' frames */
#define E57_MODE        (*(s32 *)0x0604F2EC)        /* the camera: 0 fit round E57_V, 1 round part 0's point, 2 round both models */
#define E57_S           (*(s32 *)0x0604F2F0)        /* the stage */
#define E57_CNT         (*(s32 *)0x0604F2F4)        /* the stages' counter */
#define E57_A           (*(s32 *)0x0604F2F8)        /* the light's angle (x 0x1000) */
#define E57_WARM        (*(s8 *)0x0604F2FC)         /* frames since the start, to 4 */
#define E57_FR          (*(s32 *)0x0604F300)        /* the texture jobs' frame, from the fourth task call */
#define E57_FADEC       (*(s32 *)0x0604F304)        /* the shake's fades */
#define E57_ANGS        ((s16 *)0x0604F7F8)         /* the 32 sparks' headings */
#define E57_RAMP        ((u16 *)0x0604F8B8)         /* 32 grey colours (CRAM 0x280) */
#define E57_PT17        ((s32 *)0x0604F8F8)         /* the creature's part 17 point */
#define E57_PT16        ((s32 *)0x0604F908)         /* and part 16's */
#define E57_R4          (*(s32 *)0x0604F914)        /* the shock rings' radii */
#define E57_R3          (*(s32 *)0x0604F918)
#define E57_TEX         ((u16 *)0x0604F920)         /* texture A: [0] the 32 x 124 texture, [1] its top 120 rows, [2-5] (never set) */
#define E57_PAL256      ((u16 *)0x0604F930)         /* 256 colours (fx_pal256) */
#define E57_V           ((s32 *)0x06051CB0)         /* where the creature stands */
#define E57_LC          ((s32 *)0x06051CA4)         /* the light circle's centre (x, z): ef_mid + 4 */
#define E57_TEXB        (*(u16 *)0x06052098)        /* the 32 x 1 colour strip's handle */
#define E57_TEXC        ((u16 *)0x06052010)         /* the four 80 x 80 pictures' handles */
#define E57_SP_OBJ      ((EfObj *)0x06051CC0)       /* the sparks' object: 128 points, 32 quads */
#define E57_SP_POLY     ((EfPoly *)0x06052260)      /* its quads (norm = the spark's speed) */
#define E57_SP_ATTR     ((EfAttr *)0x060520E0)
#define E57_SP_PTS      ((s32 (*)[3])0x06053790)
#define E57_OBJS        ((EfObj *)0x06051FE0)       /* the two rings' objects: 66 points, 32 quads */
#define E57_RATTR       ((EfAttr *)0x06051CE0)      /* their attributes (32 each) */
#define E57_RPOLY       ((EfPoly *)0x06052C60)      /* their quads (32 each) */
#define E57_RPTS        ((s32 (*)[3])0x06053160)    /* their points (66 each) */
#define E57_CLUT        ((u16 *)0x06051B30)         /* 128 colours (e57_pal; CRAM 0x200) */
#define E57_LUM         ((u16 *)0x060529E0)         /* and which of them are bright */
#define E57_TAB         ((s16 *)0x06051C30)         /* 16 scales (the high half of each word) */
#define E57_PART        ((u8 *)0x060524E0)          /* the 40 puffs, 32 bytes each */
#define E57_LA          ((s32 (*)[3])0x06053D90)    /* the ribbons' 10 points (pairs: part 34, 35 at the ends) */
#define E57_LB          ((s32 (*)[3])0x06052020)
#define E57_QATTR       ((EfAttr *)0x06052BE0)      /* the four 16-row strips of the 32 x 64 texture */
#define E57_QPOLY       ((EfPoly *)0x06052C10)      /* their quads */
#define E57_OBJA        ((EfObj *)0x060520A0)       /* the ribbons' objects */
#define E57_OBJB        ((EfObj *)0x060520C0)

/* the fade task: the stage's colours down a step a frame; the scene told the circle is done at -25 (or once it is
 * complete), the task ended past -32; with the lights on, the light colour follows */
ORIG(0x060495F0) void ef_fade_task(void)
{
    s32 v;
    ef_fade_n--;
    ef_ramp_dim(ef_fade_n);
    if (ef_fade_n == -25 || ef_circle_t > 15)
        F8(EF_SCENE, 34) = 1;
    if (ef_fade_n < -32) {
        ef_fade_done = 1;
        s1st_task_remove((u32)ef_fade_task);
    }
    if (ef_lights_on) {
        v = (ef_fade_n << 11) + 0x10000;
        if (v < 0)
            v = 0;
        ef_light_rgb(v, v, v);
    }
}

ORIG(0x06049684) void ef_fade_start(void)
{
    ef_lights_on = 1;
    s1st_task_add((u32)ef_fade_task, 0x100);
    ef_fade_n = 10;
    ef_fade_done = 0;
}

/* the circle task: once the file is in, the lights off, VDP2's rotation plane on, the scene told (+27), the circle
 * unpacked; then 16 frames counted and the task ended */
ORIG(0x060496BC) void ef_circle_task(void)
{
    if (!ef_circle_state) {
        if (!ef_circle_loaded())
            return;
        ef_circle_t = 0;
        ef_lights_on = 0;
        sgl_set_224w(0x100000);
        F8(EF_SCENE, 27) = 1;
        ef_circle_unpack();
        ef_circle_state = 1;
    }
    if (ef_circle_t > 15) {
        ef_circle_t = 16;
        s1st_task_remove((u32)ef_circle_task);
    } else
        ef_circle_t++;
}

/* the circle's draw task: with the orbit on, the scene's light (its first three words, +24 set) circling the centre
 * at 500; once the scene shows the circle (+27), the camera's roll eased, the view set and the rotation plane laid
 * where the near side stood (or stood up as a wall), turning, its size pulsing and its colours tinted from the
 * circle's own palette entry */
ORIG(0x06049744) void ef_circle_draw(void)
{
    s32 a, b, sx, sy, k;
    u32 c;
    if (ef_orbit_on) {
        a = sgl_mulfx(sgl_sin((s16)ef_orbit_a), 0x1F40000);
        ((s32 *)EF_SCENE)[0] = ef_centre[0] + a;
        a = sgl_mulfx(sgl_sin((s16)(ef_orbit_a * 7 / 8)), 0x1F40000);
        ((s32 *)EF_SCENE)[1] = a - 0x320000;
        a = sgl_mulfx(sgl_cos((s16)ef_orbit_a), 0x1F40000);
        ((s32 *)EF_SCENE)[2] = ef_centre[2] + a;
        F8(EF_SCENE, 24) = 1;
        ef_orbit_a += ef_orbit_step;
    }
    if (!F8(EF_SCENE, 27))
        return;
    a = sgl_mulfx(CAM_ROLL, 0xFD70);
    b = sgl_mulfx(-0x71D, 0x28F);
    CAM_ROLL = a + b;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_rot_y(-0x4000);
    sgl_rot_x(-0x4000);
    sgl_translate(ef_pos[2], ef_pos[0], 0);
    if (ef_circle_wall) {
        sgl_translate(-0x14A0000, 0, -0x320000);
        sgl_rot_y(0x4000);
    }
    sgl_rot_z((s16)(ef_circle_spin << 9));
    k = ++ef_circle_spin;
    sx = sgl_sin((s16)(k << 12)) * 6 / 8 + 0x10000;
    sy = sgl_sin((s16)((ef_circle_spin << 11) - 0x8000)) / 2 + 0x11999;
    c = ef_pal[MEM8(0x25E7FFFF)];
    if (!ef_circle_wall) {
        ef_tint[2] = (c >> 10) & 31;
        ef_tint[1] = (c >> 5) & 31;
        ef_tint[0] = c & 31;
    }
    ef_light_floor(sx, sx, sx);
    ef_light_top(sy, sy, sy);
    ef_tint[2] = 0;
    ef_tint[1] = 0;
    ef_tint[0] = 0;
    k = ef_circle_t * 0x9999 / 16;
    if (ef_circle_wall)
        k += k;
    sgl_matrix_scale(k, k, k);
    sgl_translate(-0x1800000, -0x800000, 0);
    sgl_set_250_mid(2);
    sgl_set_record(0);
    sgl_matrix_flip_z();
    sgl_plane_setup();
    sgl_set_224(1);
    sgl_byte_FDAD_set(80);
    sgl_set_224w(16);
    s1st_15650();
}

/* the effect begun: the zoom kept, the variant (bits 8-11 of the code, + 1), X014's zoom reset, the centre (the near
 * side's position) and the target model's centre, the block's main task added, palette 97 copied, the camera's angles */
ORIG(0x06049BEC) void ef_begin(s32 code)
{
    u8 *m;
    ef_zoom0 = VIEW_ZOOM;
    ef_variant = (code >> 8) & 15;
    if (ef_variant < 0)
        ef_variant = 0;
    if (ef_variant > 15)
        ef_variant = 15;
    ef_variant++;
    x014_zoom_to(0, 0);
    ef_centre[0] = F32(EF_SIDE0, 32);
    ef_centre[1] = F32(EF_SIDE0, 36);
    ef_centre[2] = F32(EF_SIDE0, 40);
    m = EF_SIDE1;
    if (!m || !F8(m, 0x105) || F8(EF_SCENE, 47))
        x014_model_mid(EF_SIDE0, ef_mid);
    else
        x014_model_mid(EF_FAR, ef_mid);
    s1st_task_add((u32)ef_main_task, 0x100);
    if (F16(EF_STAGE, 12))
        x014_fade_back(20);
    s1st_memcpy(ef_pal, EF_PAL97, 0x200);
    ef_after_begin();
}

/* the centre and the target's centre kept and given back */
ORIG(0x0604A250) void ef_centre_save(void)
{
    ef_centre2[0] = ef_centre[0];
    ef_centre2[1] = ef_centre[1];
    ef_centre2[2] = ef_centre[2];
}

ORIG(0x0604A26C) void ef_centre_load(void)
{
    ef_centre[0] = ef_centre2[0];
    ef_centre[1] = ef_centre2[1];
    ef_centre[2] = ef_centre2[2];
}

ORIG(0x0604A288) void ef_mid_save(void)
{
    ef_mid2[0] = ef_mid[0];
    ef_mid2[1] = ef_mid[1];
    ef_mid2[2] = ef_mid[2];
}

ORIG(0x0604A2A4) void ef_mid_load(void)
{
    ef_mid[0] = ef_mid2[0];
    ef_mid[1] = ef_mid2[1];
    ef_mid[2] = ef_mid2[2];
}

/* the matrix put at the centre (kinds 0, 2) or the target (1, 3) and turned towards the other (kinds 2, 3 in height
 * too); mul 1: the matrix multiplied by itself after 1ST 0x060155F0; the distance (16.16) returned */
ORIG(0x0604A2C0) s32 ef_view(s32 kind, s32 mul)
{
    s32 y1, y0, dx, dy, dz, d, h, s, c;
    s16 sx, sy, sz;
    s32 m[16];
    s1st_15676();
    if ((u32)(kind - 2) <= 1) {
        y1 = ef_mid[1];
        y0 = ef_centre[1];
    } else {
        y1 = 0;
        y0 = 0;
    }
    if (kind > 3 || kind < 0) {
        dz = 0;
        dy = 0;
        dx = 0;
    } else {
        dx = ef_mid[0] - ef_centre[0];
        dy = y1 - y0;
        dz = ef_mid[2] - ef_centre[2];
    }
    sx = dx / 4096;
    sy = dy / 4096;
    sz = dz / 4096;
    d = (s16)sgl_isqrt(sx * sx + sz * sz);
    switch (kind) {
    case 0:
    case 2:
        sgl_translate(ef_centre[0], y0, ef_centre[2]);
        break;
    case 1:
    case 3:
        sgl_translate(ef_mid[0], y1, ef_mid[2]);
        dx = -dx;
        dy = -dy;
        dz = -dz;
        break;
    }
    if (d) {
        c = s1st_div(dz << 4, d);
        s = s1st_div(dx << 4, d);
        sgl_rot_y_sc(s, c);
    }
    h = d;
    if (dy) {
        h = (s16)sgl_isqrt(sy * sy + d * d);
        if (h) {
            c = s1st_div(d << 16, h);
            s = s1st_div(-dy << 4, h);
            sgl_rot_x_sc(s, c);
        }
    }
    if (mul == 1) {
        sgl_matrix_get(m);
        s1st_155F0();
        sgl_matrix_mul(m);
    }
    return h * 0x1000;
}

/* the camera's pitch and heading kept (from the target to the position) */
ORIG(0x0604AE98) void ef_after_begin(void)
{
    ef_cam_pitch = ef_angle_y((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    ef_cam_yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
}

/* the camera's kept angles moved towards (pitch, yaw) by at most dp and dy, and given to X014's fit (export 89) */
ORIG(0x0604AEDC) void ef_cam_clamp(s32 pitch, s32 dp, s32 yaw, s32 dy)
{
    s32 a = (s16)pitch, b = (s16)dp, c = (s16)yaw, e = (s16)dy, lim;
    s32 p = ef_cam_pitch;
    if ((s16)(a - p) < 0) {
        lim = p - b;
        ef_cam_pitch = a - lim >= 0 ? a : lim;
    } else if ((s16)(a - p) > 0) {
        lim = p + b;
        ef_cam_pitch = a - lim > 0 ? lim : a;
    }
    p = ef_cam_yaw;
    if ((s16)(c - p) < 0) {
        lim = p - e;
        ef_cam_yaw = c - lim >= 0 ? c : lim;
    } else if ((s16)(c - p) > 0) {
        lim = p + e;
        ef_cam_yaw = c - lim > 0 ? lim : c;
    }
    x014_fit_angles(ef_cam_pitch, ef_cam_yaw);
}

/* the sparks' set-up (block 22's e22_init with the last loop over all 128 points): 32 quads of 4 points (4i, 4i + 1,
 * 4i + 3, 4i + 2) with zero normals, the object (128 points, 32 quads), the attributes (sort 71, texture E57_TEX[2 +
 * i % 4], 0x14A8, 0xC210, flip 2), and the 128 points zeroed */
ORIG(0x0604B258) void e57_init(void)
{
    s32 i, j, k;
    EfPoly *q;
    EfAttr *t;
    s32 (*p)[3];
    for (i = 0; i <= 31; i++) {
        s16 b = (s16)(i << 2);
        q = &E57_SP_POLY[i];
        q->norm[0] = 0;
        q->norm[1] = 0;
        q->norm[2] = 0;
        q->v[0] = b;
        q->v[1] = b + 1;
        q->v[2] = b + 3;
        q->v[3] = b + 2;
    }
    E57_SP_OBJ->pts = (u32)E57_SP_PTS;
    E57_SP_OBJ->npts = 128;
    E57_SP_OBJ->polys = (u32)E57_SP_POLY;
    E57_SP_OBJ->npolys = 32;
    E57_SP_OBJ->attrs = (u32)E57_SP_ATTR;
    for (i = 0; i <= 31; i++) {
        t = &E57_SP_ATTR[i];
        t->flag = 1;
        t->sort = 71;
        t->tex = E57_TEX[2 + i % 4];
        t->atr = 0x14A8;
        t->col = 0xC210;
        t->gou = 0;
        t->dir = 2;
    }
    p = E57_SP_PTS;
    for (j = 0; j <= 31; j++)
        for (k = 0; k <= 3; k++) {
            p[4 * j + k][0] = 0;
            p[4 * j + k][1] = 0;
            p[4 * j + k][2] = 0;
        }
}

/* the sparks (block 22's e22_sparks): two launched a frame from the next two of 32, their head on a ring of radius
 * E57_RAD1 round the centre (x = cos * E57_RAD1, z = sin * E57_RAD1), the second point (random - 0x8000) * 8 away in x
 * and y, heading (s16)rand, speed 10 x (1.0 + rand/2) as the quad's norm; every spark's tail pulled 0.8/0.2, 0.6/0.4
 * towards the head, the head moved by the norm (no clamp here), the norm += 3.0 (cos, sin)(heading + 0x1000) and 2.0
 * down; drawn */
ORIG(0x0604B360) void e57_sparks(void)
{
    s32 k, n, a, r, t, x, z;
    s32 *p0, *p1, *p2, *p3, *nr;
    s32 (*P)[3] = E57_SP_PTS;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(0, 1);
    for (k = 0; k <= 1; k++) {
        a = (s16)sgl_rand16();
        n = E57_SPK;
        E57_SPK = (n + 1) % 32;
        x = sgl_mulfx(sgl_cos((s16)(a - 0x8000)), E57_RAD1);
        z = sgl_mulfx(sgl_sin((s16)(a - 0x8000)), E57_RAD1);
        P[4 * n][0] = x;
        P[4 * n][1] = 0;
        P[4 * n][2] = z;
        P[4 * n + 1][0] = (sgl_rand16() - 0x8000) * 8 + x;
        P[4 * n + 1][1] = (sgl_rand16() - 0x8000) * 8;
        P[4 * n + 1][2] = z;
        P[4 * n + 2][0] = x;
        P[4 * n + 2][1] = 0;
        P[4 * n + 2][2] = z;
        P[4 * n + 3][0] = x;
        P[4 * n + 3][1] = 0;
        P[4 * n + 3][2] = z;
        r = (sgl_rand16() / 2 + 0x10000) * 10;
        E57_ANGS[n] = a;
        nr = E57_SP_POLY[n].norm;
        nr[0] = sgl_mulfx(sgl_cos((s16)(a - 0x8000)), r);
        nr[1] = 0;
        nr[2] = sgl_mulfx(sgl_sin((s16)(E57_ANGS[n] - 0x8000)), r);
    }
    for (k = 0; k <= 31; k++) {
        p0 = P[4 * k];
        p1 = P[4 * k + 1];
        p2 = P[4 * k + 2];
        p3 = P[4 * k + 3];
        nr = E57_SP_POLY[k].norm;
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
        p0[2] += nr[2];
        nr[0] += sgl_mulfx(sgl_cos((s16)(E57_ANGS[k] + 0x1000)), 0x30000);
        nr[1] += -0x20000;
        nr[2] += sgl_mulfx(sgl_sin((s16)(E57_ANGS[k] + 0x1000)), 0x30000);
    }
    sgl_cmd_queue_obj((u32)E57_SP_OBJ);
    s1st_15650();
    s1st_15650();
    E57_SPK2++;
}

/* the puffs' pictures and set-up: four 80 x 80 pictures unpacked from the block's data to 0x060A8000 + 0x1900 i
 * (texture handles E57_TEXC, 2 bytes a pixel), their 256 colours to CRAM 0x100, and the 40 puffs' records cleared (the
 * point and the speed 0, the age 0, the delay = the puff's number) */
ORIG(0x0604B9B8) void e57_init_b(void)
{
    s32 i;
    u32 dst = 0x060A8000;
    u8 *p;
    s1st_decompress(E57_PACKED, dst);
    for (i = 0; i <= 3; i++) {
        E57_TEXC[i] = ef_handle_new();
        s1st_tex_set((s16)E57_TEXC[i], 80, 80, 2, dst, 16);
        dst += 0x1900;
    }
    s1st_cram_queue((u32)E57_CRAM8A, 0x100, 0x100);
    for (i = 0; i <= 39; i++) {
        p = E57_PART + 32 * i;
        F32(p, 0) = 0;
        F32(p, 4) = 0;
        F32(p, 8) = 0;
        F32(p, 24) = 0;
        F16(p, 30) = 0;
        F16(p, 28) = i;
    }
}

/* the puffs (40 billboards of the pictures E57_TEXC): once the stage 8 flag E57_ED is set; a 50% chance a call of the
 * sound 0x227 every 14 calls; each puff waits its delay (+28) then starts at the creature's part 32 with a speed
 * (0.5 cos, 2.1 + 0.5 sin, 3.0) (the speed's third word, +24, is its size; the end sets the flag to 2: the puff then waits
 * 10000 frames), is drawn as a billboard of size +24 with the picture TEXC[T1[age % 12]] (the flip 18 where T2) and
 * moves: y -= 0.1, the size grows by 1.0 up to 12.0, the age wraps at 40 */
ORIG(0x0604BA60) void e57_particles(void)
{
    s16 at[30];
    s32 i, a;
    s32 idx;
    u8 *p;
    at[0] = 0;
    at[1] = 0x1420;
    at[2] = 0x4100;
    at[3] = 0;
    at[4] = 2;
    at[6] = 0; at[7] = 1; at[8] = 2; at[9] = 3; at[10] = 2; at[11] = 1;
    at[12] = 0; at[13] = 1; at[14] = 2; at[15] = 3; at[16] = 2; at[17] = 1;
    at[18] = 0; at[19] = 0; at[20] = 0; at[21] = 0;
    at[22] = 1; at[23] = 1; at[24] = 1; at[25] = 1; at[26] = 1; at[27] = 1;
    at[28] = 0; at[29] = 0;
    if (!E57_ED)
        return;
    if (s1st_random(100) <= 49)
        ef_sound_every(0x227, 14);
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    for (i = 0; i <= 39; i++) {
        p = E57_PART + 32 * i;
        if (F16(p, 28)) {
            F16(p, 28)--;
            continue;
        }
        if (!F16(p, 30)) {
            a = (s16)sgl_rand16();
            F32(p, 12) = sgl_mulfx(sgl_cos(a), 0x8000);
            F32(p, 16) = 0x21999 + sgl_mulfx(sgl_sin(a), 0x8000);
            F32(p, 20) = 0x30000;
            F32(p, 24) = 0;
            x014_model_pt(EF_SIDE0, 32, (s32 *)p);
            if (E57_ED == 2) {
                F16(p, 28) = 10000;
                continue;
            }
        }
        idx = F16(p, 30) % 12;
        at[0] = E57_TEXC[at[6 + idx]];
        at[4] = at[18 + idx] ? 18 : 2;
        x014_billboard((s32 *)p, (u32)at, 0, F32(p, 24), F32(p, 24));
        F32(p, 16) += -0x1999;
        F32(p, 0) += F32(p, 12);
        F32(p, 4) += F32(p, 16);
        F32(p, 8) += F32(p, 20);
        if (F32(p, 24) <= 0xBFFFF)
            F32(p, 24) += 0x10000;
        F16(p, 30) = F16(p, 30) + 1;
        if (F16(p, 30) == 40)
            F16(p, 30) = 0;
    }
    s1st_15650();
}

/* the 128 colours (E57_CLUT, CRAM 0x200) and which are bright (E57_LUM: the colour index twice where fx_lum is above
 * 0x2665): the colour i is from the distance d = min(|i - 64|, 63) to the middle, red and blue (d - 48) * 3 / 2 + 6
 * above 47 and d / 8 below, green d / 2 (the original has an unused second ramp and an i < 0 copy that never runs) */
ORIG(0x0604BD50) void e57_pal(void)
{
    s32 i, d, r, c;
    for (i = 0; i <= 127; i++) {
        d = i - 64;
        if (d < 0)
            d = 64 - i;
        if (d > 63)
            d = 63;
        if (d > 47)
            r = (d - 48) * 3 / 2 + 6;
        else
            r = d / 8;
        c = ((r & 31) << 10) | (((d / 2) & 31) << 5) | (r & 31) | 0x8000;
        E57_CLUT[i] = c;
        if (fx_lum((u16)c) > 0x2665)
            E57_LUM[i] = (i << 8) | i;
        else
            E57_LUM[i] = 0;
    }
    s1st_cram_queue((u32)E57_CLUT, 0x200, 0x80);
}

/* the scales (E57_TAB, the high half of 16 words: (0x1555 - 4000 a / 3) x the data scale b), the palette, the 32 x 64
 * texture with its DSP job (ef_dsp_new kind 34, no callback) and its four 16-row strips (E57_QATTR, sort 71, 0x14A0,
 * 0x4200), the four quads of two rows of 5 points and the two ribbons' objects (E57_OBJA / OBJB: 10 points, 4 quads) */
ORIG(0x0604BEDC) void e57_tabs(void)
{
    s32 a, b, i, h, h2, id;
    s32 d = 0;
    for (a = 0; a <= 3; a++) {
        for (b = 0; b <= 3; b++)
            E57_TAB[2 * (4 * a + b)] = (s16)sgl_mulfx(0x1555 - d / 3, E57_DT[b]);
        d += 0xFA0;
    }
    e57_pal();
    h = ef_handle_new();
    F32(E57_JOB_X, 48) = s1st_tex_set(h, 32, 64, 2, 0, 16);
    id = ef_dsp_new(34, E57_JOB_X, 0, 0);
    s1st_dsp_tick(id);
    for (i = 0; i <= 3; i++) {
        EfPoly *q = &E57_QPOLY[i];
        q->v[0] = 2 * i;
        q->v[1] = 2 * i + 1;
        q->v[2] = 2 * i + 3;
        q->v[3] = 2 * i + 2;
    }
    for (i = 0; i <= 3; i++) {
        EfAttr *t = &E57_QATTR[i];
        h2 = ef_handle_new();
        ef_tex_part(h2, h, 16 * i, 16, 2);
        t->flag = 1;
        t->sort = 71;
        t->tex = h2;
        t->atr = 0x14A0;
        t->col = 0x4200;
        t->gou = 0;
        t->dir = 2;
    }
    E57_OBJA->pts = (u32)E57_LA;
    E57_OBJA->npts = 10;
    E57_OBJA->polys = (u32)E57_QPOLY;
    E57_OBJA->npolys = 4;
    E57_OBJA->attrs = (u32)E57_QATTR;
    E57_OBJB->pts = (u32)E57_LB;
    E57_OBJB->npts = 10;
    E57_OBJB->polys = (u32)E57_QPOLY;
    E57_OBJB->npolys = 4;
    E57_OBJB->attrs = (u32)E57_QATTR;
}

/* out = a x t + b x (1.0 - t), a component at a time with t = (t0, t1, t2) */
ORIG(0x0604C084) void e57_lerp(s32 *a, s32 *b, s32 t0, s32 t1, s32 t2, s32 *out)
{
    s32 u;
    u = sgl_mulfx(a[0], t0);
    out[0] = u + sgl_mulfx(b[0], 0x10000 - t0);
    u = sgl_mulfx(a[1], t1);
    out[1] = u + sgl_mulfx(b[1], 0x10000 - t1);
    u = sgl_mulfx(a[2], t2);
    out[2] = u + sgl_mulfx(b[2], 0x10000 - t2);
}

/* the two ribbons (E57_LA / E57_LB: 10 points each, in pairs): with the creature's animation shown, each of the four
 * links is blended from the one before (e57_lerp 0.8 / 1.2 / 0.8) in the four point rows, the z of both rows of the
 * link and the next raised by 0.3; the ends are the parts 34 and 35 +- 0.6 in x; the first time the ends are copied
 * to the rest; drawn */
ORIG(0x0604C104) void e57_lines(void)
{
    s32 n, k, v[3];
    u8 *m = EF_SIDE0;
    if (!m)
        return;
    if (!F8(m, 0x105))
        return;
    if (!F8(m, 0x111))
        return;
    for (n = 4; n; n--) {
        e57_lerp(E57_LA[2 * (n - 1)], E57_LA[2 * n], 0xCCCC, 0x13333, 0xCCCC, E57_LA[2 * n]);
        e57_lerp(E57_LA[2 * (n - 1) + 1], E57_LA[2 * n + 1], 0xCCCC, 0x13333, 0xCCCC, E57_LA[2 * n + 1]);
        e57_lerp(E57_LB[2 * (n - 1)], E57_LB[2 * n], 0xCCCC, 0x13333, 0xCCCC, E57_LB[2 * n]);
        e57_lerp(E57_LB[2 * (n - 1) + 1], E57_LB[2 * n + 1], 0xCCCC, 0x13333, 0xCCCC, E57_LB[2 * n + 1]);
        E57_LA[2 * n][2] += 0x4CCC;
        E57_LA[2 * n + 1][2] += 0x4CCC;
        E57_LB[2 * n][2] += 0x4CCC;
        E57_LB[2 * n + 1][2] += 0x4CCC;
    }
    x014_model_pt(EF_SIDE0, 34, v);
    E57_LA[0][0] = v[0] - 0x9999;
    E57_LA[0][1] = v[1];
    E57_LA[0][2] = v[2];
    E57_LA[1][0] = v[0] + 0x9999;
    E57_LA[1][1] = v[1];
    E57_LA[1][2] = v[2];
    x014_model_pt(EF_SIDE0, 35, v);
    E57_LB[0][0] = v[0] - 0x9999;
    E57_LB[0][1] = v[1];
    E57_LB[0][2] = v[2];
    E57_LB[1][0] = v[0] + 0x9999;
    E57_LB[1][1] = v[1];
    E57_LB[1][2] = v[2];
    if (E57_COPY) {
        E57_COPY = 0;
        for (k = 0; k <= 3; k++) {
            E57_LA[8 - 2 * k][0] = E57_LA[0][0];
            E57_LA[8 - 2 * k][1] = E57_LA[0][1];
            E57_LA[8 - 2 * k][2] = E57_LA[0][2];
            E57_LA[9 - 2 * k][0] = E57_LA[1][0];
            E57_LA[9 - 2 * k][1] = E57_LA[1][1];
            E57_LA[9 - 2 * k][2] = E57_LA[1][2];
            E57_LB[8 - 2 * k][0] = E57_LA[0][0];
            E57_LB[8 - 2 * k][1] = E57_LA[0][1];
            E57_LB[8 - 2 * k][2] = E57_LA[0][2];
            E57_LB[9 - 2 * k][0] = E57_LA[1][0];
            E57_LB[9 - 2 * k][1] = E57_LA[1][1];
            E57_LB[9 - 2 * k][2] = E57_LA[1][2];
        }
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_cmd_queue_obj((u32)E57_OBJA);
    sgl_cmd_queue_obj((u32)E57_OBJB);
    s1st_15650();
}

/* the start (stub 0; block 22's kind): the 32 x 124 texture with its flicker job (ef_dsp_new kind 17, fx_dsp_flicker2)
 * and top-120-row part, 32 grey colours to CRAM 0x280, a 32 x 1 texture from 32 bytes laid out on the stack (b[i] = i -
 * 128 up to 19, then -108 - (20 i - 400) / 11), the two rings of 32 quads on 33 + 33 points at the radii E57_RADII[n]
 * and [n + 1], the palette (fx_pal256), the stone colour ramp, the sparks and puffs set-up, zoom 40, light 0x6666,
 * sound 0x21F; -1 when it ran already */
ORIG(0x0604C448) s32 e57_start(void)
{
    s8 buf[32];
    s32 n, i, j, ang, t, a, b, c, d, ox;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    s32 *pts;
    if (E57_STARTED)
        return -1;
    E57_STARTED = 1;
    ef_start(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    E57_TEX[0] = ef_handle_new();
    s1st_tex_set(E57_TEX[0], 32, 124, 1, 0, 16);
    F32(E57_JOB_TA, 48) = s1st_tex_addr(E57_TEX[0]);
    ef_dsp_new(17, E57_JOB_A, (u32)fx_dsp_flicker2, 1);
    s1st_dsp_job_chain(34, E57_JOB_TA, 0);
    E57_TEX[1] = ef_handle_new();
    ef_tex_part(E57_TEX[1], E57_TEX[0], 0, 120, 2);
    for (i = 0; i <= 31; i++)
        E57_RAMP[i] = 0x8000 | (i << 10) | (i << 5) | i;
    s1st_cram_queue((u32)E57_RAMP, 0x280, 32);
    t = -400;
    for (i = 0; i <= 31; i++) {
        if (i > 19)
            buf[i] = -108 - t / 11;
        else
            buf[i] = i - 128;
        t += 20;
    }
    E57_TEXB = ef_handle_new();
    s1st_tex_set((s16)E57_TEXB, 32, 1, 2, (u32)buf, 16);
    a = 0;
    b = 0;
    c = 0;
    d = 0;
    for (n = 0; n <= 1; n++) {
        for (j = 0; j <= 31; j++) {
            q = (EfPoly *)((u8 *)E57_RPOLY + 20 * j + b);
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 34;
            q->v[3] = j + 33;
        }
        o = (EfObj *)((u8 *)E57_OBJS + d);
        o->pts = (u32)E57_RPTS + a;
        o->npts = 66;
        o->polys = (u32)E57_RPOLY + b;
        o->npolys = 32;
        o->attrs = (u32)E57_RATTR + c;
        for (j = 0; j <= 31; j++) {
            at = (EfAttr *)((u8 *)E57_RATTR + c + 12 * j);
            at->flag = 1;
            q = (EfPoly *)((u8 *)E57_RPOLY + b + 20 * j);
            if (n == 0) {
                at->sort = 71;
                at->tex = E57_TEX[1];
                at->atr = 0x14A8;
                at->col = 0xC210;
                at->gou = 0;
                at->dir = (j & 1) ? 50 : 34;
                q->v[0] = j;
                q->v[1] = j + 1;
                q->v[2] = j + 34;
                q->v[3] = j + 33;
            } else {
                at->sort = 70;
                at->tex = E57_TEXB;
                at->atr = 0x14A0;
                at->col = 0x4200;
                at->gou = 0;
                at->dir = 2;
                q->v[0] = j + 1;
                q->v[1] = j + 34;
                q->v[2] = j + 33;
                q->v[3] = j;
            }
        }
        ox = 0;
        ang = 0;
        for (j = 0; j <= 32; j++) {
            pts = (s32 *)((u8 *)E57_RPTS + a + ox);
            pts[0] = sgl_mulfx(sgl_cos((s16)ang), E57_RADII[n]);
            pts[2] = sgl_mulfx(sgl_sin((s16)ang), E57_RADII[n]);
            pts[1] = 0;
            pts = (s32 *)((u8 *)E57_RPTS + a + 0x18C + ox);
            pts[0] = sgl_mulfx(sgl_cos((s16)ang), E57_RADII[n + 1]);
            pts[2] = sgl_mulfx(sgl_sin((s16)ang), E57_RADII[n + 1]);
            pts[1] = 0;
            ox += 12;
            ang += 0x800;
        }
        a += 0x318;
        b += 0x280;
        c += 0x180;
        d += 20;
    }
    fx_pal256(0);
    ef_ramps_fn(fx_ramp_stone);
    e57_init();
    e57_init_b();
    e57_tabs();
    ef_zoom_to(40);
    ef_light_set(0x6666, 0x6666, 0x6666);
    ef_sound_once(0x21F, 2);
    return 0;
}

/* the shock rings' task (added by the main task each frame the creature shows its flag +0xFC; removes itself after 5
 * calls): the first call sounds 0x26C, takes the creature's parts 16 and 17 points and sets the first radius R3 to
 * 24.0; R4 grows by 4.0 a call for the first five; the second ring object (fx_ring33 with R4 and R3) drawn turned a
 * quarter about x at part 17's point and again at part 16's */
ORIG(0x0604C9A8) void e57_task2(void)
{
    if (E57_T2C == 0) {
        s1st_sound(0x26C);
        E57_R3 = 0;
        E57_R4 = 0;
        x014_model_pt(EF_SIDE0, 16, E57_PT16);
        x014_model_pt(EF_SIDE0, 17, E57_PT17);
    }
    if (E57_T2C <= 0)
        E57_R3 += 0x180000;
    if (E57_T2C <= 4)
        E57_R4 += 0x40000;
    fx_ring33((u32 *)&E57_OBJS[1], E57_R4, E57_R3);
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    s1st_15620();
    sgl_translate(E57_PT17[0], E57_PT17[1], E57_PT17[2]);
    sgl_rot_x(0x4000);
    sgl_cmd_queue_obj((u32)&E57_OBJS[1]);
    s1st_15650();
    s1st_15620();
    sgl_translate(E57_PT16[0], E57_PT16[1], E57_PT16[2]);
    sgl_rot_x(0x4000);
    sgl_cmd_queue_obj((u32)&E57_OBJS[1]);
    s1st_15650();
    s1st_15650();
    E57_T2C++;
    if (E57_T2C == 5)
        s1st_task_remove((u32)e57_task2);
}

/* the frame task: the sparks; the far side's hidden flag cleared; the light circling the scene's centre; the texture
 * jobs' palettes (the phase from the fourth call); the rings (fx_ring33 on the first) and the sparks drawn; the sounds
 * 0x253 at two frames of the creature's animation; the shock task added once the creature's flag +0xFC is set;
 * stages 0-10; the camera (E57_MODE) and the shake; the fade (from stage 8); the puffs and the ribbons */
ORIG(0x0604CB1C) void e57_main_task(void)
{
    s32 buf[9];
    s16 col[3];
    s32 s, v, fr;
    u8 *m;
    e57_sparks();
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        F8(EF_FAR, 0x103) = 0;
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = E57_LC[0] + sgl_mulfx(sgl_cos((s16)(E57_A << 12)), 0x640000);
    F32(EF_SCENE, 20) = E57_LC[1] + sgl_mulfx(sgl_sin((s16)(E57_A << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    E57_A++;
    if (E57_WARM <= 2)
        E57_WARM++;
    if (E57_WARM == 3)
        E57_WARM = 4;
    else if (E57_WARM == 4) {
        E57_JPH = E57_FR;
        E57_FR++;
    }
    F32(E57_JOB_TB, 4) = (u32)E57_PAL256 + 4 * (E57_JPH & 63);
    F32(E57_JOB_TA, 4) = (u32)E57_PAL256 + 4 * (E57_JPH & 63);
    fx_ring33((u32 *)&E57_OBJS[0], E57_RAD1, E57_RAD2);
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(0, 1);
    sgl_cmd_queue_obj((u32)&E57_OBJS[0]);
    s1st_15650();
    s1st_15650();
    m = EF_SIDE0;
    if (m && F8(m, 0x105)) {
        fr = x014_anim_frames(x014_anim_find(m, F16(m, 102)));
        if (fr + F16(EF_SIDE0, 92) == 0x87)
            s1st_sound(0x253);
        if (fr + F16(EF_SIDE0, 92) == 0x12C)
            s1st_sound(0x253);
    }
    m = EF_SIDE0;
    if (m && F8(m, 0x105) && F8(m, 0xFC))
        s1st_task_add((u32)e57_task2, 0x100);
    s1st_debug_number(E57_S, 10, 10);
    E57_CNT++;
    s = E57_S;
    if (s == 0) {
        if (ef_circle_t > 15) {
            ef_keep_side0();
            x014_preload(0x20C7);
            E57_V[0] = ef_centre[0];
            E57_V[1] = 0;
            E57_V[2] = ef_centre[2] + 0x50000;
            E57_S = s + 1;
        }
    } else if (s == 1) {
        if (fx_vis_slice()) {
            x014_side_free(0);
            s1st_sound(0x230);
            E57_S = s + 1;
        }
    } else if (s == 2) {
        E57_RAD2 += 0x18000;
        if (E57_RAD2 > 0x63FFFF) {
            sgl_byte_ffdb8_set(5, 0);
            E57_S = s + 1;
        }
    } else if (s == 3) {
        E57_RAD1 += 0x18000;
        if (E57_RAD1 > 0x31FFFF)
            E57_S = s + 1;
    } else if (s == 4) {
        x014_side_new(0, ef_keep_unit, 0x20C7, 0, 1);
        E57_S = s + 1;
    } else if (s == 5) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105)) {
            F8(m, 0x103) = 0;
            F8(EF_SIDE0, 0x100) = 1;
            x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
            x014_model_pos(EF_SIDE0, E57_V[0], E57_V[1], E57_V[2]);
            fx_ramp2_init();
            s1st_sound(0x226);
            E57_S = s + 1;
        }
    } else if (s == 6) {
        x014_cam_point(EF_SIDE0, buf, 2);
        if (buf[1] < 0) {
            E57_MODE = 1;
            E57_CNT = 0;
            E57_S = s + 1;
        }
    } else if (s == 7) {
        if (E57_CNT == 120) {
            E57_MODE = 2;
            E57_CNT = 0;
            E57_S = s + 1;
        }
    } else if (s == 8) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105) && F8(m, 0xE8)) {
            E57_ED = 1;
            E57_EC = 1;
            E57_CNT = 0;
            E57_S = s + 1;
        }
    } else if (s == 9) {
        ef_keep_preload();
        ef_stage_requeue();
        if (E57_CNT == 60) {
            x014_effect_done();
            E57_S = s + 1;
        }
    } else if (s == 10) {
        if (ef_scene_step() < 0) {
            ef_ramps_fn(fx_ramp_stone);
            E57_CNT = 30;
            E57_S = s - 1;
        }
    }
    x014_fit_clear();
    if (E57_MODE == 0) {
        x014_fit_add(E57_V, 0x1E0000);
        ef_cam_clamp(-0x1555, 0x71C, 0x71C7, 0x5B0);
        x014_cam_fit(0);
    } else if (E57_MODE == 1) {
        x014_cam_point(EF_SIDE0, buf + 3, 2);
        x014_fit_add(buf + 3, 0xD0000);
        ef_cam_clamp(0xE38, 0x888, 0x71C7, 0x7D2);
        x014_cam_fit(0);
    } else if (E57_MODE == 2) {
        v = x014_cam_point(EF_SIDE0, buf + 3, 2);
        x014_fit_add(buf + 3, sgl_mulfx(v, 0x4CCC));
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            v = x014_cam_point(EF_FAR, buf + 3, 2);
            x014_fit_add(buf + 3, v);
        }
        ef_cam_clamp(0x71C, 0x888, 0x71C7, 0x7D2);
        x014_cam_fit(0);
    }
    ef_cam_ease(0x1999, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    if (E57_EC) {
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
        s = E57_FADEC;
        if (s & 1) {
            col[2] = 0x80 | v;
            col[1] = col[2];
        }
        col[2] = col[2] / 4;
        col[0] = v >> 2;
        col[1] = col[1] / 4;
        E57_FADEC = s + 1;
        s1st_fade(95, 1, col);
    }
    e57_particles();
    e57_lines();
}

/* the end (stub 2): the creature's flag +0x100 set for 20 frames and cleared, waited for its animation to stop, hidden
 * (scale 0, 100.0 up), the two ring radii brought down by 2.0 a frame (the byte of SGL's table 5 set to 2 between),
 * the frame task removed, the near side's model put back (ef_keep_restore), the fade */
ORIG(0x0604D20C) s32 e57_end(void)
{
    u8 *m = EF_SIDE0;
    if (m && F8(m, 0x105))
        F8(m, 0x100) = 1;
    E57_ED = 2;
    s1st_frame_wait(20);
    E57_ED = 0;
    m = EF_SIDE0;
    if (m && F8(m, 0x105))
        F8(m, 0x100) = 0;
    s1st_frame_wait(1);
    E57_MODE = 0;
    m = EF_SIDE0;
    if (m && F8(m, 0x105)) {
        PC_WAIT_DECL(pcw)
        while (PC_WAIT_WHILE(pcw, "e57_end_anim", F32(EF_SIDE0, 92)))
            s1st_frame_wait(1);
    }
    x014_model_scale(EF_SIDE0, 0, 0, 0);
    x014_model_pos(EF_SIDE0, 0, 0x640000, 0);
    for (;;) {
        E57_RAD1 += -0x20000;
        if (E57_RAD1 < 0)
            break;
        s1st_frame_wait(1);
    }
    E57_RAD1 = 0;
    sgl_byte_ffdb8_set(5, 2);
    for (;;) {
        E57_RAD2 += -0x20000;
        if (E57_RAD2 < 0)
            break;
        s1st_frame_wait(1);
    }
    E57_RAD2 = 0;
    s1st_task_remove((u32)e57_main_task);
    ef_keep_restore();
    PC_WAIT_DECL(pcw2)
    for (;;) {
        s1st_frame_wait(1);
        m = EF_SIDE0;
        if (m && F8(m, 0x105))
            break;
        PC_WAIT_BREAK(pcw2, "e57_end_model")
    }
    ef_end_fade();
    return 0;
}
