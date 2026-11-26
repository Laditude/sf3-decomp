/* EFFECT.BIN block 66 (spell 0x32, Rockfall: X014's spell table 0x0609B0D0; an enemy's in battle 9, O106;
 * tools/decomp/effects.py, the library in lib_effect.c,
 * lib_fx.c "written from block 35's copies": fx_orbit_fn / fx_orbit_new): a camera-only effect round one hit. The
 * start waits for the near side's hit, counts its hits (x014_hit_count; never read again) and plays sound 0x253; the
 * end (stub 2) is the library's ef_end_fade2. The main task keeps a phase (E66_PHASE) and a camera mode (E66_CAM):
 *   phase 0: when the near side's cast has begun (+0xEA): X014's exports 49 (x014_hit_flash: 0, 48, 0xC3FF, 11) and
 *     50 (30, 1); phase 1;
 *   phase 1: 30 frames later camera mode 1; at 60 the camera shake on and sound 0x21F (ef_sound_once); phase 2;
 *   phase 2: at the near side's first hit (+0xF7): x014_effect_done, the far side's model (or the near side's) carried
 *     on a circle of radius 8.0 (fx_orbit_new) and stretched to 2.0 wide, 0.5 high; camera mode 2; phase 3;
 *   phase 3: when ef_scene_step() goes negative: X014's exports 17 (the near side's animation) and 19 (25); camera
 *     mode 3; back to phase 2 (so the next hit does it again).
 * Every frame: the far side's model, once shown (+0x105) and while the scene's +47 is 0, has its +0x100 and +0x102
 * cleared (as blocks 8, 35); the phase and the mode written to the debug text layer (cells (10, 10), (10, 11)); the camera
 * fitted (x014_fit_*) on the near side (mode 0: 5.0 up, the clamp at pitch 0xE38), the far side (1, 2: 1.3 times its
 * size, 3) with ef_cam_clamp; ef_cam_ease; the scene's +28; while the shake is on, each camera coordinate gets a random
 * -1.0 .. 1.0 (-0x10000 .. 0xFFFE). */
#include "effect.h"

#define E66_STARTED     (*(u8 *)0x0604B710)
#define E66_CAM         (*(s32 *)0x0604B714)        /* the camera mode */
#define E66_PHASE       (*(s32 *)0x0604B718)
#define E66_SHAKE       (*(u8 *)0x0604B71C)
#define E66_T           (*(s32 *)0x0604B720)        /* phase 1's frames */
typedef struct { s32 hits, n; } E66Cnt;           /* the near side's hits (kept, never read); (cleared, never read) */
#define E66_CNT         ((E66Cnt *)0x0604BC60)

/* (stub 0) the start, once (later calls -1); the code comes from X014 (EF_CODE) */
ORIG(0x0604B17C) s32 e66_start(void)
{
    if (E66_STARTED)
        return -1;
    E66_STARTED = 1;
    ef_hit_wait(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    E66_CNT->n = 0;
    E66_CNT->hits = x014_hit_count(EF_SIDE0, EF_ANIM0);
    s1st_sound(0x253);
    return 0;
}

ORIG(0x0604B1F8) void e66_main_task(void)
{
    s32 buf[3], n, i, t;
    u8 *m;
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
        F8(EF_FAR, 0x100) = 0;
        F8(EF_FAR, 0x102) = 0;
    }
    s1st_debug_number(E66_PHASE, 10, 10);
    s1st_debug_number(E66_CAM, 10, 11);
    if (E66_PHASE == 0) {
        if (F8(EF_SIDE0, 0xEA)) {
            x014_exp49(0, 48, 0xC3FF, 11);         /* (0x0604B282 mov #11,r7 in the bf/s's slot) */
            x014_exp50(30, 1);
            E66_PHASE++;
        }
    } else if (E66_PHASE == 1) {
        t = E66_T++;
        if (t == 30)
            E66_CAM = 1;
        else if (t + 1 == 60) {
            E66_SHAKE = 1;
            ef_sound_once(0x21F, 2);
            E66_PHASE++;
        }
    } else if (E66_PHASE == 2) {
        if (F8(EF_SIDE0, 0xF7)) {
            x014_effect_done();
            fx_orbit_new(EF_FAR, 0x80000);
            x014_model_scale(EF_FAR, 0x20000, 0x8000, 0x20000);
            E66_CAM = 2;
            E66_PHASE++;
        }
    } else if (E66_PHASE == 3) {
        if (ef_scene_step() < 0) {
            x014_anim_a(EF_SIDE0, EF_ANIM0);
            x014_exp19(EF_SIDE0, 25);
            E66_CAM = 3;
            E66_PHASE--;
        }
    }
    x014_fit_clear();
    if (E66_CAM == 0) {
        x014_cam_point(EF_SIDE0, buf, 2);
        buf[1] += (s32)0xFFFB0000;
        x014_fit_add(buf, 0x100000);
        ef_cam_clamp(0xE38, 0x5B0, -0x71C8, 0x7D2);
    } else if (E66_CAM == 1) {
        n = x014_cam_point(EF_FAR, buf, 2);
        x014_fit_add(buf, n);
        ef_cam_clamp(0, 0x888, -0x78E4, 0x7D2);
    } else if (E66_CAM == 2) {
        n = x014_cam_point(EF_FAR, buf, 2);
        x014_fit_add(buf, sgl_mulfx(n, 0x13333));
        ef_cam_clamp(-0x38E, 0x888, -0x2AAB, 0x7D2);
    } else if (E66_CAM == 3) {
        n = x014_cam_point(EF_FAR, buf, 2);
        x014_fit_add(buf, n);
        ef_cam_clamp(0, 0x888, -0x6000, 0x7D2);
    }
    x014_cam_fit(0);
    ef_cam_ease(0x1999, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    if (E66_SHAKE) {
        for (i = 0; i < 3; i++) {
            t = 2 * (sgl_rand16() - 0x8000);
            MEMS32(CAM_POS + 4 * i) += t;
        }
    }
}
