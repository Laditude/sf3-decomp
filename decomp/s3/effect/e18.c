/* A spell effect (EFFECT.BIN block 18; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the earth
 * quake (Tremor). The start (no magic circle: ef_hit_wait) clears the quake's state, counts the animation's hits
 * (x014_hit_count), marks the 16 rings' table free, zooms to 60 degrees and sets up the two shared kits: the rings'
 * object (fx_ring2_init) and the streak's colours (fx_streak_init). Each frame: the camera fitted round both sides
 * (the far side's second, only when it shows and the scene +47 flag is clear) at pitch -0x1555 and a heading that
 * turns 0x16C a frame (the scene +47 case: fixed at -0x8000), a random shake of the camera by up to 5 * 0x8000
 * (16.16 units) a frame with a sound (0x21F) once; on the near side's attack frames (+0xF7) the far side's model sunk
 * by 4.0 (6.0 and a flag on the first hit; the last hit lifts it 5.0 a frame until it is back at 0); a new ring from
 * the near side's centre to its part 17 every 4 frames (a table of 16: each ring grows 0xA3D * n^2 for 60 frames,
 * drawn with fx_ring2_obj at the near side's part; variant 3 and 1 also count the near side's flag +0xF1 at frames
 * 9 and 1). The end (stub 2) is the library's. */
#include "effect.h"

#define E18_STARTED     (*(s8 *)0x0604C28C)         /* the start ran (once only) */
#define E18_YAW         (*(s16 *)0x0604C28E)        /* the fit's heading */
#define E18_RING_T      (*(s8 *)0x0604C290)         /* the frame count mod 4 (a ring when 0) */
#define E18_SINK        (*(u8 *)0x0604CAA0)         /* the far side is sinking */
#define E18_HITS        (*(s32 *)0x0604D388)        /* the near side's attack frames done */
#define E18_HIT_TOTAL   (*(s32 *)0x0604D170)        /* the animation's hits */
#define E18_RISE        (*(u8 *)0x0604D2A0)         /* the far side is rising */

typedef struct {
    s32 a[3];                       /* the ring's start (the near side's centre) */
    s32 b[3];                       /* and its end (the near side's part 17) */
    s32 age;                        /* -1: free, else frames */
} E18Ring;
#define E18_RINGS       ((E18Ring *)0x0604CDD0)     /* 16 */

/* an object's per-frame hook (nothing in the block names it): step 1 sets the pitch word 4 / yaw words, turns +14 by
 * 0x500 a frame and ends at +42 == 12 */
ORIG(0x0604B9A8) void e18_hook(u8 *o)
{
    if (F16(o, 38) == 1) {
        F16(o, 18) = 4;
        F16(o, 12) = 0x71C;
        F16(o, 14) += 0x500;
        F32(o, 24) = 0x1999;
        if (F16(o, 42) == 12)
            F16(o, 38) = 0;
    }
}

ORIG(0x0604B9EC) s32 e18_start(void)
{
    s32 i;
    u8 *far;
    if (E18_STARTED)
        return -1;
    E18_STARTED = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 9) {
        far = EF_FAR;
        F8(far, 0x1A4) = 0;
        E18_HITS = 0;
        E18_HIT_TOTAL = x014_hit_count(EF_SIDE0, EF_ANIM0);
        E18_SINK = 0;
        E18_RISE = 0;
    }
    for (i = 0; i <= 15; i++)
        E18_RINGS[i].age = -1;
    ef_zoom_to(60);
    fx_ring2_init();
    fx_streak_init();
    return 0;
}

ORIG(0x0604BAC4) void e18_main_task(void)
{
    s32 b1[3], b2[3];
    s32 i, n;
    u8 *far;
    E18Ring *r;
    x014_fit_clear();
    x014_cam_point(EF_SIDE0, b2, 2);
    x014_fit_add(b2, F32(EF_SIDE0, 0x84) / 2);
    if (!F8(EF_SCENE, 47)) {
        if (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47)) {
            x014_cam_point(EF_FAR, b1, 2);
            x014_fit_add(b1, F32(EF_FAR, 0x84) / 2);
        }
        E18_YAW += 0x16C;
        x014_fit_angles(-0x1555, E18_YAW);
    } else
        x014_fit_angles(0, -0x8000);
    x014_cam_fit(-sgl_rand16() * 10);
    F8(EF_SCENE, 28) = 1;
    ef_cam_ease(0x4CCC, 0, 0x640000);
    ((s32 *)CAM_POS)[0] += (sgl_rand16() - 0x8000) * 5;
    ((s32 *)CAM_POS)[1] += (sgl_rand16() - 0x8000) * 5;
    ((s32 *)CAM_POS)[2] += (sgl_rand16() - 0x8000) * 5;
    ef_sound_once(0x21F, 2);
    if (ef_variant == 9) {
        if (F8(EF_SIDE0, 0xF7)) {
            if (E18_HITS == 0)
                E18_SINK = 1;
            if (E18_HITS == E18_HIT_TOTAL - 1)
                E18_RISE = 1;
            if (E18_HITS != 0 && E18_HITS != E18_HIT_TOTAL - 1) {
                far = EF_FAR;
                x014_model_pos(far, F32(far, 32), F32(far, 36) - 0x60000, F32(far, 40));
            }
            F8(EF_SIDE0, 0xF1) = 1;
            E18_HITS++;
        }
        if (E18_SINK) {
            far = EF_FAR;
            x014_model_pos(far, F32(far, 32), F32(far, 36) - 0x40000, F32(far, 40));
            if (F32(EF_FAR, 36) <= -0x140000) {
                E18_SINK = 0;
                far = EF_FAR;
                x014_model_pos(far, F32(far, 32), -0x140000, F32(far, 40));
            }
        }
        if (E18_RISE) {
            far = EF_FAR;
            x014_model_pos(far, F32(far, 32), F32(far, 36) + 0x50000, F32(far, 40));
            if (F32(EF_FAR, 36) >= 0) {
                E18_RISE = 0;
                far = EF_FAR;
                x014_model_pos(far, F32(far, 32), 0, F32(far, 40));
                E18_HITS = 0;
            }
        }
    }
    x014_model_pt(EF_SIDE0, 17, ef_centre);
    if (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47))
        x014_model_pt(EF_FAR, 9, ef_mid);
    else
        x014_model_mid(EF_SIDE0, ef_mid);
    if (!E18_RING_T) {
        for (i = 0; i <= 15; i++)
            if (E18_RINGS[i].age == -1)
                break;
        if (i != 16) {
            r = &E18_RINGS[i];
            r->age = 0;
            x014_model_mid(EF_SIDE0, r->a);
            x014_model_pt(EF_SIDE0, 17, r->b);
        }
    }
    n = E18_RING_T + 1;
    E18_RING_T = n % 4;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    for (i = 0, r = E18_RINGS; i <= 15; i++, r++) {
        if (r->age == -1)
            continue;
        ef_centre_save();
        ef_mid_save();
        ef_centre[0] = r->a[0];
        ef_centre[1] = r->a[1];
        ef_centre[2] = r->a[2];
        ef_mid[0] = r->b[0];
        ef_mid[1] = r->b[1];
        ef_mid[2] = r->b[2];
        if (ef_variant == 1)
            x014_model_pt(EF_SIDE0, 17, ef_mid);
        else
            x014_model_pt(EF_SIDE0, 16, ef_mid);
        ef_view(1, 1);
        sgl_rot_x(0x4000);
        ef_mid_load();
        ef_centre_load();
        n = r->age;
        r->age = n + 1;
        if (ef_variant == 3) {
            if (n == 9)
                F8(EF_SIDE0, 0xF1) = 1;
        } else if (ef_variant != 9 && n == 1)
            F8(EF_SIDE0, 0xF1)++;
        if (n > 60)
            r->age = -1;
        sgl_matrix_scale(n * n * 0xA3D, n * n * 0xA3D, 0x10000);
        sgl_cmd_queue_obj((u32)&fx_ring2_obj);
        s1st_15650();
    }
    s1st_15650();
}
