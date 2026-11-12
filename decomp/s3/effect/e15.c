/* EFFECT.BIN block 15 (no spell, special or monster effect type uses it; tools/decomp/effects.py, the library in
 * lib_effect.c; block 14's twin): a launch. No magic circle, no fade: the near side's attack animation plays and the
 * block counts its hit events (+0xEE) into the near side's model (+0xF1: the hits landed). Each hit event moves the
 * models (x014_model_pos):
 *   the first: the far side's model (or the near side's, without one) to y = -20.0 at once;
 *   the ones between the first and the last: the far side's model a further 6.0 up (y less 6.0), the near side's 5.0 up;
 *   the last: the coming down begins.
 * The coming down: each frame the far side's model 6.0 and the near side's 3.0 lower (y plus), until the far side's y
 * is 0 or more: both are set at y = 0, the coming down stops and the hit count is cleared.
 * The start (stub 0) does not wait for the hit; the end (stub 2) waits (at most 300 frames) for the count to be
 * cleared, removes the main task and does not fade. */
#include "effect.h"

typedef struct { s32 hits; u8 down; s32 n; } E15Var;
extern void e15_main_task(void);
#define E15_STARTED     (*(u8 *)0x0604B4EC)
#define E15_V           ((E15Var *)0x0604BA20)      /* hits: the animation's; down: coming down; n: hits seen */

/* (stub 0) the start, once (later calls -1) */
ORIG(0x0604B0AC) s32 e15_start(void)
{
    if (E15_STARTED)
        return -1;
    E15_STARTED = 1;
    F8(EF_SCENE, 35) = 1;
    F8(EF_SCENE, 45) = 1;
    E15_V->n = 0;
    E15_V->hits = x014_hit_count(EF_SIDE0, EF_ANIM0);
    E15_V->down = 0;
    s1st_task_add((u32)e15_main_task, 0x100);
    return 0;
}

/* (the main task) each frame, above */
ORIG(0x0604B128) void e15_main_task(void)
{
    E15Var *v = E15_V;
    u8 *f, *n;
    if (F8(EF_SIDE0, 0xEE)) {
        if (!v->n) {
            f = EF_FAR;
            x014_model_pos(f, F32(f, 32), (s32)0xFFEC0000, F32(f, 40));
        }
        if (v->n == v->hits - 1)
            v->down = 1;
        if (v->n && v->n != v->hits - 1) {
            f = EF_FAR;
            x014_model_pos(f, F32(f, 32), F32(f, 36) + (s32)0xFFFA0000, F32(f, 40));
            n = EF_SIDE0;
            x014_model_pos(n, F32(n, 32), F32(n, 36) + (s32)0xFFFB0000, F32(n, 40));
        }
        F8(EF_SIDE0, 0xF1) = 1;
        v->n++;
    }
    if (v->down) {
        f = EF_FAR;
        x014_model_pos(f, F32(f, 32), F32(f, 36) + 0x60000, F32(f, 40));
        n = EF_SIDE0;
        x014_model_pos(n, F32(n, 32), F32(n, 36) + 0x30000, F32(n, 40));
        f = EF_FAR;
        if (F32(f, 36) >= 0) {
            v->down = 0;
            f = EF_FAR;
            x014_model_pos(f, F32(f, 32), 0, F32(f, 40));
            n = EF_SIDE0;
            x014_model_pos(n, F32(n, 32), 0, F32(n, 40));
            v->n = 0;
        }
    }
}

/* (stub 2) the end: waits (300 frames at most) for the hit count to be cleared, removes the main task; 0 */
ORIG(0x0604B334) s32 e15_end(void)
{
    s32 i;
    for (i = 0; E15_V->n; ) {
        s1st_frame_wait(1);
        i++;
        if (i > 299)
            break;
    }
    s1st_task_remove((u32)e15_main_task);
    return 0;
}
