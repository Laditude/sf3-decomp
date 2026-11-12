/* EFFECT.BIN block 8 (no spell, no special; a "punch" effect: its debug text reads "b_panch!!", block 35's twin;
 * tools/decomp/effects.py, lib_fx.c "written from block 35's copies"): draws nothing itself. The start (fx_pn_start)
 * waits for the near side's hit and starts the main task; the end (fx_pn_end) removes it. The main task, each frame:
 *   at the near side's first hit (+0xF7): x014_effect_done, an X014 object (e08_orbit_fn) on the far side's model (or
 *     the near side's, without one) starting at the model's heading less 0x4000 (90 degrees), the model's animation
 *     speed 0; state 1, the hits counted;
 *   state 1: when the scene's +47 byte is 1, state 2; state 2: when it is 0 again, state 0 and X014's export 18 on the
 *     near side (its animation);
 *   the far side's model, once shown (+0x105) and while +47 is 0, has its +0x100 and +0x102 cleared (as block 35).
 * e08_orbit_fn: step 1 carries the model round on a circle of radius 4.0 (angle o+16) until the object's +14 reaches
 * 4 (then +14 = 0, step 2); step 2 gives the model its animation speed 1.0 at +14 = 15 and frees the object at 19;
 * every frame the model is turned a further 0x2000 (45 degrees) about y. */
#include "effect.h"

#define E08_STATE       (*(s16 *)0x0604BA2C)
#define E08_N           (*(s32 *)0x0604BA74)

ORIG(0x0604B0AC) void e08_orbit_fn(u8 *o, u8 *m)
{
    s32 ang = (s16)F32(o, 16);
    if (!m)
        return;
    if (F16(o, 8) == 1) {
        s1st_15676();
        sgl_translate(F32(m, 32), F32(m, 36), F32(m, 40));
        sgl_rot_y(ang);
        sgl_transform_point(0, 0, 0x40000, (s32 *)(m + 32));
        s1st_15650();
        if (F16(o, 14) == 4) {
            F16(o, 14) = 0;
            F16(o, 8)++;
        }
    } else if (F16(o, 8) == 2) {
        if (F16(o, 14) == 15)
            x014_anim_speed(m, 0x10000);
        if (F16(o, 14) == 19)
            x014_obj_free(o);
    }
    x014_model_turn(m, F16(m, 56), (s16)(F16(m, 58) + 0x2000), F16(m, 60));
}

ORIG(0x0604B258) void e08_main_task(void)
{
    u8 *o, *m, *sc = EF_SCENE, *far = EF_FAR;
    if (F8(EF_SIDE0, 0xF7)) {
        x014_effect_done();
        o = x014_obj_new(far, (u32)e08_orbit_fn);
        if (o) {
            F32(o, 16) = F16(far, 58) - 0x4000;
            x014_anim_speed(far, 0);
        }
        E08_STATE = 1;
        E08_N++;
    }
    if (E08_STATE == 1) {
        if (F8(sc, 47) == 1)
            E08_STATE = 2;
    } else if (E08_STATE == 2) {
        if (!F8(sc, 47)) {
            E08_STATE = 0;
            x014_anim_b(EF_SIDE0, EF_ANIM0);
        }
    }
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(sc, 47)) {
        F8(far, 0x100) = 0;
        F8(far, 0x102) = 0;
    }
}
