/* A spell effect (EFFECT.BIN block 60; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): sparks
 * over a background. No magic circle and no glow: the start (no hit wait) is the usual ef_start, the background of
 * blocks 10, 44, 60 and 63 in colour mode 4 (fx_bg_begin), a colour ramp (e60_colour) and the zoom to 60 degrees.
 * Four 64 x 64 frames and two 24 x 24 ones (the sparks' and the flashes' pictures, from two packed blobs) are laid
 * out in VDP1's memory. The main task (after the circle's 16 frames) runs a small state machine: it plays a sound
 * (0x253) and shows the flashes for 40 calls, then waits for the near side's hit event, then 60 more calls before
 * ending the effect (x014_effect_done); the camera (fitted round the near side, then the far side) and the scene's
 * light circling the target's middle (a radius of 100.0) go with it. The flashes (e60_flashes): every other frame
 * one of 16 slots starts at a random turn about the centre, 1.5 in front; its point decays by 7/8 a frame and the
 * quad is drawn (at six model parts, e60_flash_draw) for 8 frames. The sparks (e60_sparks): 40 records start after
 * k frames at the near side's part 32, flying out with a random heading, falling 0x1999 a frame, their quads
 * growing 1.0 a frame up to 16.0 and cycling through 4 pictures; 40 frames a life, and over again. The end (stub 2)
 * is lib_fx.c's (blocks 1, 60: ef_far_back, ef_end_fade). */
#include "effect.h"

typedef struct {
    u8 started;                     /* 0x0604E9F8: the start ran (once only) */
    s32 cam_mode;                   /* 0x0604E9FC: the camera (0 near side then both, 1 near side, 2 near side lifted) */
    s32 stage;                      /* 0x0604EA00: 0 sound, 1 wait for the hit, 9 count, 10 the scene step */
    s32 timer;                      /* 0x0604EA04: the calls since the hit */
    u8 flash_on;                    /* 0x0604EA08: the flashes are drawn */
    s32 spin_t;                     /* 0x0604EA0C: the light's calls */
    s32 sound_n;                    /* 0x0604EA10: stage 0's calls */
} E60Vars;
#define E60V            ((E60Vars *)0x0604E9F8)

typedef struct {
    s32 pos[3];
    s32 vel[3];
    s32 size;                       /* the quad's width and height */
    s16 delay;                      /* frames to wait first */
    s16 life;                       /* frames since it started (0: to start) */
} E60Spark;
#define E60_SPARK       ((E60Spark *)0x0604F1A0)

typedef struct {
    s32 pos[3];                     /* the start, turned at random */
    s32 vel[3];                     /* pos x timer / 8 */
    s32 pt[3];                      /* the point drawn */
    s16 timer;                      /* frames left (0: free) */
    s16 flag;                       /* which of two pictures */
} E60Flash;
#define E60_FLASH       ((E60Flash *)0x0604F6A0)

#define E60_STATE       (*(s8 *)0x0604C784)             /* the sparks run (2 would stop new ones: nothing sets it) */
#define E60_REC_A       0x0604C786                      /* two sprite records, the first field a handle */
#define E60_REC_B       0x0604C790
#define E60_T           (*(s32 *)0x0604C79C)            /* the flashes' calls */
#define E60_TEX_A       ((s16 *)0x0604F180)             /* the sparks' 4 frames' handles */
#define E60_TEX_B       ((s16 *)0x0604F190)             /* the flashes' 2 */

/* the colour ramp (for ef_ramps_fn): odd k blue k, green k/4, red k; even k blue and red 3k/2 (at most 31), green k */
ORIG(0x0604B0AC) s32 e60_colour(s32 k)
{
    s32 v, w;
    if (k & 1) {
        v = k & 31;
        w = (k / 4) & 31;
        return v << 10 | w << 5 | v | 0x8000;
    }
    v = k * 3 / 2;
    if (v > 31)
        v = 31;
    v &= 31;
    return v << 10 | (k & 31) << 5 | v | 0x8000;
}

/* the flashes' two pictures' handles taken from the table, all 16 slots free */
ORIG(0x0604B120) void e60_flash_init(void)
{
    s32 i;
    *(s16 *)E60_REC_A = E60_TEX_B[0];
    *(s16 *)E60_REC_B = E60_TEX_B[1];
    for (i = 0; i <= 15; i++)
        E60_FLASH[i].timer = 0;
}

/* the flashes drawn: the camera view 2, each live slot's point through the matrix, then each a quad (2.0 x 2.0) at
 * it with its picture (by the slot's flag) */
ORIG(0x0604B158) void e60_flash_draw(s32 t)
{
    s32 i;
    E60Flash *p;
    (void)t;
    ef_view(2, 0);
    for (i = 0; i <= 15; i++) {
        p = &E60_FLASH[i];
        if (p->timer)
            sgl_transform_point(p->vel[0], p->vel[1], p->vel[2], p->pt);
    }
    s1st_15650();
    for (i = 0; i <= 15; i++) {
        p = &E60_FLASH[i];
        if (p->timer)
            x014_billboard(p->pt, p->flag ? E60_REC_A : E60_REC_B, 0, 0x20000, 0x20000);
    }
}

/* the flashes' frame: on odd calls slot t % 16 starts (8 frames, a random picture; the matrix turned about z by a
 * random angle and about y by 0x1000, the point (0, 0, -1.5) through it); every live slot counts down and its
 * point is pos x timer / 8; then the flash drawn at the near side's parts 39, 34-38 (the centre and middle kept
 * round it and put back) */
ORIG(0x0604B214) void e60_flashes(void)
{
    s32 i, k;
    E60Flash *p;
    if (E60_T & 1) {
        p = &E60_FLASH[E60_T % 16];
        p->timer = 8;
        p->flag = sgl_rand16() & 1;
        s1st_15676();
        sgl_rot_z((s16)sgl_rand16());
        sgl_rot_y(0x1000);
        sgl_rand16();
        sgl_transform_point(0, 0, -0x180000, p->pos);
        s1st_15650();
    }
    for (i = 0; i <= 15; i++) {
        p = &E60_FLASH[i];
        if (p->timer) {
            p->timer--;
            p->vel[0] = p->pos[0] * p->timer / 8;
            p->vel[1] = p->pos[1] * p->timer / 8;
            p->vel[2] = p->pos[2] * p->timer / 8;
        }
    }
    ef_centre_save();
    ef_mid_save();
    x014_model_pt(EF_SIDE0, 1, ef_mid);
    for (k = 0; k <= 5; k++) {
        x014_model_pt(EF_SIDE0, k ? 33 + k : 39, ef_centre);
        e60_flash_draw(E60_T);
    }
    ef_centre_load();
    ef_mid_load();
    E60_T++;
}

/* the textures: blob 0x0604C7A0 unpacked to 0x060A8000 as four 64 x 64 (8 bit) pictures, blob 0x0604E6E2 after them
 * as two 24 x 24, the palette 0x0604E7F8 queued for CRAM 0x100 (256 colours); the 40 sparks cleared, spark k
 * waiting k frames */
ORIG(0x0604B3D8) void e60_textures(void)
{
    s32 i, n;
    u32 src = 0x060A8000;
    s1st_decompress(0x0604C7A0, src);
    for (i = 0; i <= 3; i++) {
        n = ef_handle_new();
        E60_TEX_A[i] = n;
        s1st_tex_set((s16)n, 64, 64, 2, src, 16);
        src += 0x1000;
    }
    s1st_decompress(0x0604E6E2, src);
    for (i = 0; i <= 1; i++) {
        n = ef_handle_new();
        E60_TEX_B[i] = n;
        s1st_tex_set((s16)n, 24, 24, 2, src, 16);
        src += 0x240;
    }
    s1st_cram_queue(0x0604E7F8, 0x100, 0x100);
    for (i = 0; i <= 39; i++) {
        E60Spark *p = &E60_SPARK[i];
        p->pos[0] = 0;
        p->pos[1] = 0;
        p->pos[2] = 0;
        p->size = 0;
        p->life = 0;
        p->delay = i;
    }
}

/* the sparks: while E60_STATE is set, half the frames (random) a sound (0x275, every 8th at most); each spark waits
 * its delay, starts (a random heading: velocity (0.5 cos, 0.5 sin + 2.1, 3.0), from the near side's part 32), then
 * each frame is drawn (the 6-step cycle of the 4 pictures, the last two steps with the other attribute) as a quad of
 * its size, falls 0x1999 a frame, moves, grows 1.0 a frame until 16.0, and after 40 frames starts over */
ORIG(0x0604B4C4) void e60_sparks(void)
{
    u16 rec[30];
    s32 i, k, a;
    E60Spark *p;
    rec[0] = 0;
    rec[1] = 0x1420;
    rec[2] = 0x4100;
    rec[3] = 0;
    rec[4] = 2;
    if (!E60_STATE)
        return;
    if (s1st_random(100) < 50)
        ef_sound_every(0x275, 8);
    for (i = 0; i <= 39; i++) {
        p = &E60_SPARK[i];
        if (p->delay) {
            p->delay--;
            continue;
        }
        if (!p->life) {
            a = (s16)sgl_rand16();
            p->vel[0] = sgl_mulfx(sgl_cos(a), 0x8000);
            p->vel[1] = sgl_mulfx(sgl_sin(a), 0x8000) + 0x21999;
            p->vel[2] = 0x30000;
            p->size = 0;
            x014_model_pt(EF_SIDE0, 32, p->pos);
            if (E60_STATE == 2) {
                p->delay = 10000;
                continue;
            }
        }
        k = p->life % 6;
        rec[0] = E60_TEX_A[k <= 3 ? k : 6 - k];
        rec[4] = k >= 4 ? 18 : 2;
        x014_billboard(p->pos, (u32)rec, 0, p->size, p->size);
        p->vel[1] -= 0x1999;
        p->pos[0] += p->vel[0];
        p->pos[1] += p->vel[1];
        p->pos[2] += p->vel[2];
        if (p->size <= 0xFFFFF)
            p->size += 0x10000;
        p->life++;
        if (p->life == 40)
            p->life = 0;
    }
}

/* the start (stub 0; once): the usual ef_start, the scene's +26 set, the colour ramp, the textures, the flashes,
 * the background (mode 4), the wave task removed, the zoom to 60 degrees; 0, or -1 if it has run */
ORIG(0x0604B740) s32 e60_start(void)
{
    if (E60V->started)
        return -1;
    E60V->started = 1;
    ef_start(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    ef_ramps_fn(e60_colour);
    e60_textures();
    e60_flash_init();
    fx_bg_begin(4);
    s1st_task_remove((u32)ef_wave_task);
    ef_zoom_to(60);
    return 0;
}

/* the frame task (stub 1) */
ORIG(0x0604B7CC) void e60_main_task(void)
{
    s32 buf[3], d;
    u8 *m;
    if (ef_circle_t > 15) {
        fx_bg_frame();
        F32(EF_SCENE, 12) = 0;
        F32(EF_SCENE, 16) = ef_mid[1] + sgl_mulfx(sgl_cos((s16)(E60V->spin_t << 12)), 0x640000);
        F32(EF_SCENE, 20) = ef_mid[2] + sgl_mulfx(sgl_sin((s16)(E60V->spin_t << 12)), 0x640000);
        F8(EF_SCENE, 25) = 1;
        E60V->spin_t++;
        if (!E60V->stage) {
            E60V->flash_on = 1;
            d = E60V->sound_n;
            E60V->sound_n = d + 1;
            if (!d)
                s1st_sound(0x253);
            else if (d + 1 == 40) {
                E60V->cam_mode = 1;
                E60V->stage++;
            }
        } else if (E60V->stage == 1) {
            if (F8(EF_SIDE0, 0xEE)) {
                E60_STATE = 1;
                E60V->cam_mode = 2;
                E60V->timer = 0;
                E60V->stage = 9;
            }
        } else if (E60V->stage == 9) {
            ef_keep_preload();
            ef_stage_requeue();
            if (E60V->timer == 60) {
                x014_effect_done();
                E60V->stage++;
            }
        } else if (E60V->stage == 10) {
            if (ef_scene_step() < 0) {
                ef_ramps_fn(e60_colour);
                m = EF_FAR;
                F8(m, 0x103) = 0;
                E60V->timer = 30;
                E60V->stage--;
            }
        }
        E60V->timer++;
        s1st_15676();
        sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
        e60_sparks();
        if (E60V->flash_on)
            e60_flashes();
        s1st_15650();
        x014_fit_clear();
        if (!E60V->cam_mode) {
            d = x014_cam_point(EF_SIDE0, buf, 2);
            buf[1] += -0x280000;
            x014_fit_add(buf, sgl_mulfx(d, 0x6666));
            m = EF_SIDE1;
            if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
                m = EF_FAR;
                d = x014_cam_point(m, buf, 2);
                x014_fit_add(buf, sgl_mulfx(d, 0x10000));
            }
            ef_cam_clamp(0, 0x888, -0x71C8, 0x7D2);
            x014_cam_fit(0);
            ef_cam_ease(0x1999, 0, 0x640000);
        } else if (E60V->cam_mode == 1) {
            d = x014_cam_point(EF_SIDE0, buf, 2);
            x014_fit_add(buf, sgl_mulfx(d, 0x8000));
            buf[1] += -0x460000;
            ef_cam_clamp(0x1555, 0x5B0, -0x71C8, 0x7D2);
            x014_cam_fit(0);
            ef_cam_ease(0x1999, 0, 0x640000);
        } else if (E60V->cam_mode == 2) {
            d = x014_cam_point(EF_SIDE0, buf, 2);
            x014_fit_add(buf, sgl_mulfx(d, 0x6666));
            buf[1] += 0x1E0000;
            m = EF_SIDE1;
            if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
                m = EF_FAR;
                d = x014_cam_point(m, buf, 2);
                x014_fit_add(buf, sgl_mulfx(d, 0x10000));
            }
            ef_cam_clamp(0, 0x888, -0x71C8, 0x7D2);
            x014_cam_fit(0);
            ef_cam_ease(0x3333, 0, 0x640000);
        }
        F8(EF_SCENE, 28) = 1;
    }
}

/* the end (stub 2): the background's end (fx_bg_end, not ef_far_back), ef_end_fade; 0 */
ORIG(0x0604BBF8) s32 e60_end(void)
{
    fx_bg_end();
    ef_end_fade();
    return 0;
}
