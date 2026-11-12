/* The specials' effect type 12 (EFFECT.BIN block 12, 3 specials, all ef_variant 1: Lance Charge, Super Charge, Mega
 * Charge; no spell uses it; tools/decomp/effects.py, the library in lib_effect.c): the charge's camera and speed lines.
 * The start waits for the near side's hit (ef_hit_wait) and keeps the near side's point 9 (x014_model_pt) and its hits
 * (x014_hit_count; never read again). Each frame:
 *   the camera (e12_cam): phase 1 fits the near side at pitch 0x38E (5 degrees) and the camera's kept heading
 *     (ef_cam_yaw), eased 0.3 a frame, until the camera lies below its target (y greater); phase 2 turns to heading
 *     0x7555 (165 degrees), 50.0 further back, eased 0.1, for 46 frames; phase 3 fits both sides from there, 30.0 back;
 *   sound 0x206 while the near side's +0xEF is set;
 *   once point 9 has moved more than 10.0 along z from the start (the unit charging), four white streaks a frame
 *     (x014_streak_new, head over 2 frames, tail 2 behind; none while X014's flash runs) round point 9: in a frame at
 *     point 9 turned by a random roll (z) and -45 degrees of pitch (x), from (0, -65.0, 0) to (0, -5.0 .. -9.0 at
 *     random, -20.0) (y down): speed lines;
 *   at each hit event of the near side (+0xEE) its +0xF1 = 1 (the hit shown) and the hits counted; the first one
 *     stops the streaks for good (also when they never began).
 * The end (stub 2) is the library's ef_end_fade2. */
#include "effect.h"

#define E12_PHASE       (*(s16 *)0x0604B578)        /* the camera's phase (1-3) */
#define E12_T           (*(s16 *)0x0604B57A)        /* phase 2's frames */
#define E12_STARTED     (*(u8 *)0x0604B57C)
#define E12_STATE       (*(s8 *)0x0604BAB0)         /* 0 waiting for the charge, 1 streaks, 2 hit */
#define E12_HITS_N      (*(s32 *)0x0604BAB4)        /* the near side's hits (kept, never read) */
#define E12_HITS        (*(s32 *)0x0604BAB8)        /* the hits seen */
#define E12_PT          ((s32 *)0x0604BAC0)         /* the near side's point 9 at the start */

/* the camera (above); phase 1's x014_cam_fit(30) is 30 / 65536 (the others' 50.0 and 30.0 are 16.16) */
ORIG(0x0604B0AC) void e12_cam(void)
{
    s32 ph;
    F8(EF_SCENE, 28) = 1;
    x014_fit_clear();
    ph = E12_PHASE;
    if (ph == 1) {
        ef_fit_near();
        x014_fit_angles(0x38E, ef_cam_yaw);
        x014_cam_fit(30);
        ef_cam_ease(0x4CCC, 0, 0x640000);
        if (MEMS32(CAM_POS + 4) > MEMS32(CAM_TARGET + 4)) {
            E12_T = 0;
            E12_PHASE++;
        }
    } else if (ph == 2) {
        ef_fit_near();
        x014_fit_angles(0, 0x7555);
        x014_cam_fit(0x320000);
        ef_cam_ease(0x1999, 0, 0x640000);
        if (E12_T++ == 45)
            E12_PHASE++;
    } else if (ph == 3) {
        ef_fit_both();
        x014_fit_angles(0, 0x7555);
        x014_cam_fit(0x1E0000);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else
        ef_fit_both();
}

/* (stub 0) the start, once (later calls -1); the code comes from X014 (EF_CODE), not the argument */
ORIG(0x0604B1B4) s32 e12_start(void)
{
    if (E12_STARTED)
        return -1;
    E12_STARTED = 1;
    ef_hit_wait(EF_CODE);
    E12_HITS = 0;
    E12_HITS_N = x014_hit_count(EF_SIDE0, EF_ANIM0);
    E12_STATE = 0;
    E12_PHASE = 1;
    x014_model_pt(EF_SIDE0, 9, E12_PT);
    return 0;
}

/* (ef_main_task) the frame: the camera, the sound, the streaks, the hits, the charge's start (above) */
ORIG(0x0604B240) void e12_main_task(void)
{
    s32 p[3], a[3], b[3], q[3], k, len, ang;
    u8 *r;
    e12_cam();
    if (F8(EF_SIDE0, 0xEF))
        s1st_sound(0x206);
    if (E12_STATE == 1 && !x014_flash_on()) {
        x014_model_pt(EF_SIDE0, 9, p);
        for (k = 0; k <= 3; k++) {
            len = 0x50000 + (s1st_random(5) << 16);
            ang = s1st_random(0x100) << 8;
            s1st_15676();
            sgl_translate(p[0], p[1], p[2]);
            sgl_rot_z((s16)ang);
            sgl_rot_x(-0x2000);
            sgl_transform_point(0, -0x410000, 0, a);
            sgl_transform_point(0, -len, -0x140000, b);
            s1st_15650();
            r = x014_streak_new(a, b, 0xFFFF, 0);
            if (r) {
                F16(r, 0x44) = 2;
                F16(r, 0x48) = 2;
            }
        }
    }
    if (F8(EF_SIDE0, 0xEE)) {
        if (!E12_HITS)
            E12_STATE = 2;
        F8(EF_SIDE0, 0xF1) = 1;
        E12_HITS++;
    }
    if (!E12_STATE) {
        x014_model_pt(EF_SIDE0, 9, q);
        if (E12_PT[2] - q[2] >= 0 ? E12_PT[2] - q[2] > 0xA0000 : q[2] - E12_PT[2] > 0xA0000)
            E12_STATE = 1;
    }
}
