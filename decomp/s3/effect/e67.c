/* The effect type 34 (EFFECT.BIN block 67, spell 0x20 Thunder Breath; tools/decomp/effects.py, the library in
 * lib_effect.c and lib_fx.c): four spiralling ribbons round the target. No magic circle: the start waits for the near
 * side's hit (ef_hit_wait), makes the strips and the four rings (fx_ring4_init) and sets the lights to 0.4
 * (0x6666). The main task, every frame: the near side's +0x100 set; the scene's light orbits the target in the y-z
 * plane (100 out, x 0); the first +0xF7 flag puts the colour ramp e67_ramp on the far side's palette (fx_ramps) and
 * turns the drawing on, 50 frames later the near side's +0xF1 gets the animation's hit count; the camera fitted round
 * both models (the near side's point, ef_view's) and eased to a yaw taken from the first camera, +0x130 a frame
 * until the zoom is not busy. When on, e67_draw: four rings (one per k) of 9 point pairs, point j at 50.0 j
 * (x 2000 hex) along a spiral whose angle is the sine of a sine of (-t (0x300 + 16 k) + j (16 k + 0x400)) (x) and
 * (-t (16 k + 0x250) + j (0x300 + 16 k)) (y), the partner point 3.0 / (k + 1) further along the direction of the
 * point; drawn in six copies per ring turned 0x5555 apart, alternate copies each frame, thickening in z over the first
 * 15 frames when the far side is shown (else flat at half size). Neither stub 1 nor the end is here: the end is
 * fx_end_wait30. */
#include "effect.h"

typedef struct {
    s32 t;              /* 0x0604BC04: the spirals' time (+1 a frame drawn) */
    s32 spin;           /* 0x0604BC08: the drawing's frames */
    s8 started;         /* 0x0604BC0C: the start ran (once only) */
    u8 pad1[3];
    s32 phase;          /* 0x0604BC10: 0 waiting for the cast, 1 counting 50 frames, 2 done */
    u8 on;              /* 0x0604BC14: the drawing on */
    u8 pad2[3];
    s32 orbit;          /* 0x0604BC18: the scene's light orbiting (+1 a frame, x 4096) */
    s32 wait;           /* 0x0604BC1C: the 50 frames */
    s32 camn;           /* 0x0604BC20: frames counted, not read */
    s16 camang;         /* 0x0604BC24: the camera's yaw */
    u8 camset;          /* 0x0604BC26: the yaw is taken */
} E67Vars;
#define E67V            ((E67Vars *)0x0604BC04)

/* the ramp for the far side's palette (ef_ramps_fn): even k grey-blue 3k/2 (at most 31), odd k blue and green k/2 and
 * red k/4 (from 0x8000, black not special) */
ORIG(0x0604B0AC) s32 e67_ramp(s32 k)
{
    s32 c, t;
    if (k & 1) {
        c = (k / 2) & 31;
        return 0x8000 | c << 10 | c << 5 | (((u32)(k < 0 ? k + 3 : k) >> 2) & 31);
    }
    t = k * 3 / 2;
    if (t > 31)
        t = 31;
    c = t & 31;
    return 0x8000 | c << 10 | c << 5 | ((t / 2) & 31);
}

/* (the drawing) four rings of 9 pairs of points (see the header), then 6 copies of each ring queued */
ORIG(0x0604B438) void e67_draw(void)
{
    E67Vars *e = E67V;
    s32 k, j, m, x, y, z, a, h, d, v, r, sx;
    s32 (*p)[3];
    u32 q;
    for (k = 0; k <= 3; k++) {
        p = fx_ring4_pts[k];
        for (j = 0; j <= 8; j++) {
            if (!j) {
                x = 0;
                y = 0;
                z = sgl_mulfx(j << 16, 0x10000);
            } else {
                h = sgl_mulfx(j * 0x320000, 0x2000);
                z = sgl_mulfx(j << 16, 0x10000);
                x = sgl_mulfx(sgl_sin((s16)sgl_sin((s16)(-e->t * (0x300 + 16 * k) + (16 * k + 0x400) * j))), h);
                y = sgl_mulfx(sgl_sin((s16)sgl_sin((s16)((16 * k + 0x250) * -e->t + (0x300 + 16 * k) * j))), h);
            }
            p[2 * j][0] = x;
            p[2 * j][1] = y;
            p[2 * j][2] = z;
            a = (s16)sgl_atan2(x, y);
            d = s1st_div(0x30000, k + 1);
            p[2 * j + 1][0] = x + sgl_mulfx(sgl_cos(a), d);
            p[2 * j + 1][1] = y + sgl_mulfx(sgl_sin(a), d);
            p[2 * j + 1][2] = z;
        }
    }
    e->t++;
    ef_near_point(ef_centre);
    v = ef_view(2, 1);
    if (s1st_random(100) <= 59)
        ef_sound_every(0x248, 15);
    r = e->spin & 1;
    for (k = 0, q = (u32)fx_ring4_obj; k <= 3; k++, q += 20) {
        z = 0;
        a = 0;
        for (m = 0; m <= 5; m++) {
            r ^= 1;
            if (!r) {
                s1st_15620();
                sgl_rot_z((s16)a);
                if (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47)) {
                    sx = e->spin > 14 ? 0x10000 : (e->spin << 16) / 15;
                    sgl_matrix_scale(0x10000, 0x10000, sgl_mulfx(z + v / 8, sx));
                } else
                    sgl_matrix_scale(0x8000, 0x8000, 0);
                sgl_cmd_queue_obj(q);
                s1st_15650();
            }
            z += 0x40000;
            a += 0x5555;
        }
    }
    s1st_15650();
    e->spin++;
}

/* (stub 0) the start, once (later calls -1): waits for the near side's hit, the rings, the lights at 0.4; 0 */
ORIG(0x0604B748) s32 e67_start(void)
{
    s32 c = 0x6666;
    if (E67V->started)
        return -1;
    E67V->started = 1;
    ef_hit_wait(EF_CODE);
    fx_ring4_init();
    ef_light_set(c, c, c);
    ef_light_rgb(c, c, c);
    return 0;
}

/* the main task (see the header) */
ORIG(0x0604B7A4) void e67_main_task(void)
{
    E67Vars *e = E67V;
    s32 buf[3];
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = ef_mid[1] + sgl_mulfx(sgl_cos((s16)(e->orbit << 12)), 0x640000);
    F32(EF_SCENE, 20) = ef_mid[2] + sgl_mulfx(sgl_sin((s16)(e->orbit << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    e->orbit++;
    if (!e->phase) {
        F8(EF_SIDE0, 0x100) = 1;
        if (F8(EF_SIDE0, 0xF7)) {
            ef_ramps_fn(e67_ramp);
            e->on = 1;
            e->phase++;
        }
    } else if (e->phase == 1) {
        if (e->wait++ == 50) {
            F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
            e->phase++;
        }
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (e->on)
        e67_draw();
    s1st_15650();
    x014_fit_clear();
    ef_fit_both();
    if (EF_SIDE0 && F8(EF_SIDE0, 0x105)) {
        x014_cam_point(EF_SIDE0, buf, 2);
        x014_fit_add(buf, F32(EF_SIDE0, 0x88));
    }
    if (!e->camset) {
        e->camset = 1;
        e->camang = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    e->camn++;
    x014_fit_angles(0, e->camang);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x4CCC, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        e->camang += 0x130;
    }
    F8(EF_SCENE, 28) = 1;
}
