/* EFFECT.BIN block 14 (no spell, special or monster effect type uses it; tools/decomp/effects.py, the library in
 * lib_effect.c): a launch. No magic circle, no fade: the near side's attack animation plays and the block counts its
 * hit events (+0xEE) into the near side's model (+0xF1: the hits landed). The first hit launches the far side's model
 * (or the near side's, without one): each frame it is moved 10.0 up (y less 10.0) until y is -50.0 or less, and there
 * it is set at y = 2.5 times the near side's +120 (a height). The last hit brings it back down 10.0 a frame until y is
 * 0 or more, where it is set at y = 0 and the hit count is cleared.
 * The start (stub 0) does not wait for the hit; the end (stub 2) waits (at most 300 frames) for the count to be
 * cleared, removes the main task and does not fade. */
#include "effect.h"

typedef struct { u8 up; s32 hits; u8 down; s32 n; } E14Var;
extern void e14_main_task(void);
#define E14_STARTED     (*(u8 *)0x0604B4F8)
#define E14_V           ((E14Var *)0x0604BA30)      /* up: launching; hits: the animation's; down: coming back; n: hits seen */

/* (stub 0) the start, once (later calls -1) */
ORIG(0x0604B0AC) s32 e14_start(void)
{
    if (E14_STARTED)
        return -1;
    E14_STARTED = 1;
    F8(EF_SCENE, 35) = 1;
    F8(EF_SCENE, 45) = 1;
    E14_V->n = 0;
    E14_V->hits = x014_hit_count(EF_SIDE0, EF_ANIM0);
    E14_V->up = 0;
    E14_V->down = 0;
    s1st_task_add((u32)e14_main_task, 0x100);
    return 0;
}

/* (the main task) each frame, above */
ORIG(0x0604B130) void e14_main_task(void)
{
    E14Var *v = E14_V;
    u8 *f;
    if (F8(EF_SIDE0, 0xEE)) {
        if (!v->n)
            v->up = 1;
        if (v->n == v->hits - 1)
            v->down = 1;
        F8(EF_SIDE0, 0xF1) = 1;
        v->n++;
    }
    if (v->up) {
        f = EF_FAR;
        x014_model_pos(f, F32(f, 32), F32(f, 36) - 0xA0000, F32(f, 40));
        f = EF_FAR;
        if (F32(f, 36) <= (s32)0xFFCE0000) {
            s32 y = sgl_mulfx(F32(EF_SIDE0, 120), 0x28000);
            v->up = 0;
            f = EF_FAR;
            x014_model_pos(f, F32(f, 32), y, F32(f, 40));
        }
    }
    if (v->down) {
        f = EF_FAR;
        x014_model_pos(f, F32(f, 32), F32(f, 36) + 0xA0000, F32(f, 40));
        f = EF_FAR;
        if (F32(f, 36) >= 0) {
            v->down = 0;
            f = EF_FAR;
            x014_model_pos(f, F32(f, 32), 0, F32(f, 40));
            v->n = 0;
        }
    }
}

/* (stub 2) the end: waits (300 frames at most) for the hit count to be cleared, removes the main task; 0 */
ORIG(0x0604B340) s32 e14_end(void)
{
    s32 i;
    for (i = 0; E14_V->n; ) {
        s1st_frame_wait(1);
        i++;
        if (i > 299)
            break;
    }
    s1st_task_remove((u32)e14_main_task);
    return 0;
}
