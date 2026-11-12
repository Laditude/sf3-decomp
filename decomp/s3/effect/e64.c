/* EFFECT.BIN block 64 (no spell, special or monster effect type uses it; tools/decomp/effects.py, the library in
 * lib_effect.c): an effect that draws nothing. The start waits for the near side's hit (ef_hit_wait) and sets the
 * scene's +26 flag; the main task ends the effect (x014_effect_done) once the far side's model is shown (+0x105) and
 * the near side has a hit event (+0xEE). The end (stub 2) waits 20 frames and runs ef_end_fade2. */
#include "effect.h"

#define E64_STARTED     (*(u8 *)0x0604B2B4)

/* (stub 0) the start, once (later calls -1); the code comes from X014 (EF_CODE) */
ORIG(0x0604B0AC) s32 e64_start(void)
{
    if (E64_STARTED)
        return -1;
    E64_STARTED = 1;
    ef_hit_wait(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    return 0;
}

/* (ef_main_task) the frame: done at the first hit event with the far side shown */
ORIG(0x0604B0EC) void e64_main_task(void)
{
    u8 *m = EF_SIDE0;
    if (m && F8(m, 0x105) && F8(m, 0xEE))
        x014_effect_done();
}

/* (stub 2) the end: 20 frames, ef_end_fade2; 0 */
ORIG(0x0604B128) s32 e64_end(void)
{
    s1st_frame_wait(20);
    ef_end_fade2();
    return 0;
}
