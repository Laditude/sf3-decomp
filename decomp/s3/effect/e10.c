/* The specials' effect type 20 (EFFECT.BIN block 10, 7 specials: ef_variant 1 Mirage Fist, Fata Morgana; 2 Chaos
 * Cauldron; 3 Centurion, Death Gate; 4 Helical Spin; 9 Mirage Round; tools/decomp/effects.py, the library in
 * lib_effect.c and lib_fx.c): nothing drawn of its own; the near side's model is moved round the target. Each frame
 * (from variant 3's cast moment, +0xEA; variant 4's first hit event, +0xEE) it is put on the circle round the target
 * through the near side's start (ef_view 1: the target's distance), at an angle off that line, facing the target:
 *   1, 3: sin(0x40 t) (as 16 bits; above 0x4000 0x4000), on alternate frames mirrored: two images flickering apart;
 *   2: sin(0x40 t) / 8, mirrored the same (a shiver);
 *   4, 9: 0 until the first hit event, then 0x600 (9: 0x400) more a frame while the far side spins (+0x1800 a frame
 *     on its heading): circling the target.
 * t counts frames until the first hit event (+0xEE: each lands one hit, +0xF1 = 1), then only flips its low bit, so
 * the spread freezes. The camera (not 4) is fitted round both sides and the moved model at pitch 0 and a heading from
 * the camera's own turning 0x100 a frame (2: 0x20, also fitting the near side's camera point; 3: heading 0), eased
 * 0.15 of the way. Mirage Round (9) plays over the background in colour mode 1 (lib_fx.c's fx_bg_*: the orange plane;
 * its camera fx_bg_cam's). Variants 3, 4 set X014's 0x0609D36A (EF_VAR126) to 0x28C. The end (stub 2): the
 * background's end, the sides placed back (the far one at x 0, unturned), ef_end_fade2. */
#include "effect.h"

#define E10_BG          (*(u8 *)0x0604C180)         /* Mirage Round: the background shown */
#define E10_STARTED     (*(u8 *)0x0604C181)
#define E10_HIT         (*(s32 *)0x0604C184)        /* the first hit event seen */
#define E10_CAST3       (*(u8 *)0x0604C188)         /* variant 3: the cast moment seen */
#define E10_CAST4       (*(u8 *)0x0604C189)         /* variant 4: the first hit event seen */
#define E10_T           (*(s32 *)0x0604C18C)        /* the frames (after the hit: its low bit flipping) */
#define E10_ANG         (*(s16 *)0x0604C190)        /* the near side's angle round the target */
#define E10_CAM_T       (*(s32 *)0x0604C194)        /* the camera's calls */
#define E10_YAW         (*(s16 *)0x0604C198)        /* its heading */
#define E10_YAW_SET     (*(u8 *)0x0604C19A)         /* the heading taken from the camera */
#define E10_PT          ((s32 *)0x0604C6A4)         /* variant 2: the near side's camera point (the last frame's) */
#define E10_MID         ((s32 *)0x0604C8E0)         /* the near side's centre at the start (never read) */

/* the effect's start (stub 0; -1 if started already): the wait for the near side's hit with X014's effect code;
 * Mirage Round (9) with the background; the near side's centre; variants 3, 4 EF_VAR126 0x28C; the background's start
 * (mode 1) or zoom to 70 degrees; 0 */
ORIG(0x0604B0AC) s32 e10_start(void)
{
    if (E10_STARTED)
        return -1;
    E10_STARTED = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 9)
        E10_BG = 1;
    x014_model_mid(EF_SIDE0, E10_MID);
    if (ef_variant == 3)
        EF_VAR126 = 0x28C;
    if (ef_variant == 4)
        EF_VAR126 = 0x28C;
    if (E10_BG)
        fx_bg_begin(1);             /* (the original passes a second argument, 0, that fx_bg_begin doesn't read) */
    else
        ef_zoom_to(70);             /* (and 1 here) */
    return 0;
}

/* the frame task (ef_begin adds it): the background's frame; the hits; the near side's angle by the variant and its
 * place round the target (the file's header), added to the camera's fit (its height x 7/4, radius its +0x84 / 4); the
 * camera: the background's or the block's */
ORIG(0x0604B158) void e10_main_task(void)
{
    s32 v[3], d, a, w;
    u8 **side0 = (u8 **)X014_VAR(95);
    u8 *m;
    if (E10_BG)
        fx_bg_frame();
    m = *side0;
    if (F8(m, 0xEE)) {
        F8(m, 0xF1) = 1;
        E10_HIT = 1;
    }
    if (ef_variant == 3) {
        if (F8(*side0, 0xEA))
            E10_CAST3 = 1;
        if (!E10_CAST3)
            return;
    }
    if (ef_variant == 4) {
        if (F8(*side0, 0xEE))
            E10_CAST4 = 1;
        if (!E10_CAST4)
            return;
    }
    if (E10_HIT)
        E10_T ^= 1;
    else
        E10_T++;
    d = ef_view(1, 0);
    if (ef_variant == 2) {
        a = sgl_sin((s16)(E10_T << 6)) / 8;
        E10_ANG = E10_T & 1 ? -a : a;
    } else if (ef_variant == 4 || ef_variant == 9) {
        if (E10_HIT) {
            E10_ANG += ef_variant == 4 ? 0x600 : 0x400;
            m = EF_FAR;
            x014_model_turn(m, F16(m, 56), (s16)(F16(m, 58) + 0x1800), F16(m, 60));
        }
    } else {
        a = sgl_sin((s16)(E10_T << 6));
        E10_ANG = (s16)a > 0x4000 ? 0x4000 : a;
        if (E10_T & 1)
            E10_ANG = -E10_ANG;
    }
    w = sgl_mulfx(d, sgl_cos(E10_ANG));
    sgl_transform_point(sgl_mulfx(d, sgl_sin(E10_ANG)), 0, w, v);
    x014_model_pos(*side0, v[0], v[1], v[2]);
    m = *side0;
    v[0] += F32(m, 116);
    w = F32(m, 120);
    v[1] += w + w * 3 / 4;
    v[2] += F32(m, 124);
    a = F32(m, 0x84) / 4;
    x014_fit_add(v, a < 0 ? -a : a);
    x014_model_turn(*side0, 0, (s16)(E10_ANG + 0x8000), 0);
    s1st_15650();
    if (E10_BG) {
        fx_bg_cam();
        return;
    }
    if (ef_variant == 4)
        return;
    x014_fit_clear();
    ef_fit_far();
    ef_fit_near();
    if (ef_variant == 2) {
        if (E10_CAM_T)
            x014_fit_add(E10_PT, F32(*side0, 0x84) * 3 / 4);
        x014_cam_point(*side0, E10_PT, 2);
    }
    if (!E10_YAW_SET) {
        E10_YAW_SET = 1;
        E10_YAW = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    E10_CAM_T++;
    x014_fit_angles(0, (u32)(ef_variant - 3) <= 1 ? 0 : E10_YAW);
    x014_cam_fit(0);
    ef_cam_ease(0x2666, 0, 0x640000);
    E10_YAW += ef_variant == 2 ? 0x20 : 0x100;
    F8(EF_SCENE, 28) = 1;
}

/* the end (stub 2): the background's end (Mirage Round), the near side placed back (x014_place), the far side at x 0
 * (its y, z kept) and unturned, ef_end_fade2; 0 */
ORIG(0x0604B578) s32 e10_end(void)
{
    u8 *m;
    if (E10_BG)
        fx_bg_end();
    x014_place(1, 0);
    m = EF_FAR;
    x014_model_pos(m, 0, F32(m, 36), F32(m, 40));
    x014_model_turn(EF_FAR, 0, 0, 0);
    ef_end_fade2();
    return 0;
}
