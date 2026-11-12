/* EFFECT.BIN block 35 (no spell; a "punch" effect: its debug text reads "h_panch!!"; tools/decomp/effects.py, the library
 * in lib_effect.c, lib_fx.c "written from block 35's copies"): draws nothing itself. The start (fx_pn_start) waits for
 * the near side's hit and starts the main task; the end (fx_pn_end) removes it. The main task, each frame:
 *   at the near side's first hit (+0xF7): x014_effect_done, the far side's model (or the near side's, without one) set
 *     on a circle of radius 4.0 (fx_orbit_new: sound 0x23E) and given the scale object (e35_scale_fn: for 2 steps the
 *     model is stretched to 0.5 high, then grows 0x7AE a step in y, until it is a whole 1.0 high and set at 0.9, the
 *     object freed); state 1, the hits counted;
 *   state 1: when the scene's +47 byte is 1, state 2; state 2: when it is 0 again, state 0 and X014's export 17 on the
 *     near side (its animation);
 *   the far side's model, once shown (+0x105) and while +47 is 0, has its +0x100 and +0x102 cleared. */
#include "effect.h"

#define E35_STATE       (*(s16 *)0x0604BA84)
#define E35_N           (*(s32 *)0x0604BAD4)

/* the scale object's frame (o+8: its step 1, 2; o+16: the y scale, 16.16); then freed at its +14 = 4 (never here) */
ORIG(0x0604B0AC) void e35_scale_fn(u8 *o, u8 *m)
{
    if (F16(o, 8) == 1) {
        F32(o, 16) = 0x8000;
        x014_model_scale(m, 0x10000, 0x8000, 0x10000);
        F16(o, 8)++;
    } else if (F16(o, 8) == 2) {
        F32(o, 16) += 0x7AE;
        x014_model_scale(m, 0x10000, F32(o, 16), 0x10000);
        if (F32(o, 16) > 0xFFFF) {
            x014_model_scale(m, 0x10000, 0xE666, 0x10000);
            x014_obj_free(o);
        }
    }
}

ORIG(0x0604B2D0) void e35_main_task(void)
{
    u8 *m;
    if (F8(EF_SIDE0, 0xF7)) {
        x014_effect_done();
        fx_orbit_new(EF_FAR, 0x40000);
        x014_obj_new(EF_FAR, (u32)e35_scale_fn);
        E35_STATE = 1;
        E35_N++;
    }
    if (E35_STATE == 1) {
        if (F8(EF_SCENE, 47) == 1)
            E35_STATE = 2;
    } else if (E35_STATE == 2) {
        if (!F8(EF_SCENE, 47)) {
            E35_STATE = 0;
            x014_anim_a(EF_SIDE0, EF_ANIM0);
        }
    }
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
        F8(EF_FAR, 0x100) = 0;
        F8(EF_FAR, 0x102) = 0;
    }
}
