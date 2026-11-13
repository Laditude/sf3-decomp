/* The specials' effect type for EFFECT.BIN block 45 (tools/decomp/effects.py, the library in lib_effect.c and
 * lib_fx.c): block 42's rings with a glow. The start (no hit wait) runs the usual ef_start, the glow (fx_glow_init_red:
 * red to white, its colours cycling with ef_variant 3), marks 8 table entries, makes the two colour ramps for
 * ef_variant 5 (fx_ramp2_init), zooms to 60 degrees and makes the ring (fx_ring3_init) and the streak (fx_streak2_init,
 * never drawn here). Each frame: the glow (fx_glow_draw2); with ef_variant 4 or less the camera fitted round both
 * sides at a y angle (the camera's at first) that turns 0x100 a frame once the zoom is done, eased 0.3 or 0.15 of the
 * way to it; the near side's part 17 as the centre, the target's part 9 (the near side's middle when the target is
 * not shown) as ef_mid. Once the circle is complete (block 42's rings): ef_variant 3 or less 8 rings in the view (each
 * turned 0xF00 on from the last and all by 0x1200 a frame, flying out and growing with the scale (n % 60) x 0.07, 60
 * frames a cycle, variants 2 and 3 5.0 off to the side); ef_variant 4 16 rings lying flat round the target, sinking,
 * widening with the square of the distance below the floor (as block 42's); and the scene's light pulsing (red 1.0 +
 * 0.4 sin(0x500 t), green 0.5 + 0.4 sin(0x900 t), blue 1.0 + 0.8 sin(0x1000 t)). The end (stub 2) is the library's. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604C388: the start ran (once only) */
    s32 frames;                     /* 0x0604C38C: the camera task's frames (counted, not read) */
    s16 yaw;                        /* 0x0604C390: the fit's y angle (the camera's at first, then turning) */
    s8 yaw_set;
    s32 spin;                       /* 0x0604C394: the rings' frames (variants 1-3) */
    s32 fall;                       /* 0x0604C398: variant 4's frames */
    s32 light_t;                    /* 0x0604C39C: the light's frames */
} E45Vars;
#define E45V            ((E45Vars *)0x0604C388)
#define E45_TAB         ((s32 (*)[7])0x0604D680)    /* 8 entries of 28 bytes (+24 set to -1 at the start; not read) */

/* the effect's start (stub 0; once): -1 if it ran already, else 0 */
ORIG(0x0604BC4C) s32 e45_start(void)
{
    E45Vars *e = E45V;
    s32 i;
    if (e->started)
        return -1;
    e->started = 1;
    ef_start(EF_CODE);
    fx_glow_init_red();
    for (i = 0; i <= 7; i++)
        E45_TAB[i][6] = -1;
    if (ef_variant == 5)
        fx_ramp2_init();
    ef_zoom_to(60);                 /* (the original passes a second argument, 3, that ef_zoom_to doesn't read) */
    fx_ring3_init();
    fx_streak2_init();
    return 0;
}

/* the frame task (above) */
ORIG(0x0604BCD4) void e45_main_task(void)
{
    E45Vars *e = E45V;
    u8 *m;
    s32 i, n, s, x, a, v, y, lo, r, g, b, w, q;
    fx_glow_draw2();
    if (ef_variant <= 4) {
        x014_fit_clear();
        ef_fit_both();
        if (!e->yaw_set) {
            e->yaw_set = 1;
            e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
        }
        e->frames++;
        x014_fit_angles(0, e->yaw);
        x014_cam_fit(0);
        if (ef_zoom_busy())
            ef_cam_ease(0x4CCC, 0, 0x640000);
        else {
            ef_cam_ease(0x2666, 0, 0x640000);
            e->yaw += 0x100;
        }
        F8(EF_SCENE, 28) = 1;
    }
    x014_model_pt(EF_SIDE0, 17, ef_centre);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        x014_model_pt(EF_FAR, 9, ef_mid);
    else
        x014_model_mid(EF_SIDE0, ef_mid);
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (ef_variant <= 3) {
        for (i = 0, a = 0; i <= 7; i++, a += 0xF00) {
            v = ef_view(2, 1);
            n = e->spin + 5 * i;
            x = ef_variant > 1 ? 0x50000 : 0;
            s = (n % 60) * 0x11EB;
            sgl_rot_z((s16)(a + e->spin * 0x1200));
            sgl_translate(x, 0, v / 2 + s * 5);
            sgl_matrix_scale(s, s, 0);
            sgl_cmd_queue_obj((u32)&fx_ring3_obj);
            s1st_15650();
        }
        e->spin++;
    }
    if (ef_variant == 4) {
        e->fall++;
        ef_view(1, 1);
        for (i = 0; i <= 15;) {
            n = e->fall + 12 * i;
            y = (s32)((u32)(n % 192) << 15) - 0x320000;
            lo = -0xF0000 - F32(EF_FAR, 0x84);
            if (y >= 0) {
                r = sgl_mulfx(y, y);
                r += F32(EF_FAR, 0x80) * 2 + 0x50000;
                y = 0;
            } else if (y > lo) {
                w = F32(EF_FAR, 0x80) * 2;
                q = sgl_div16(-lo, y - lo);
                r = sgl_mulfx(sgl_sin((s16)(q / 4)), w) + 0x50000;
            } else
                r = 0x50000;
            r = sgl_div16(0x140000, r);
            i++;
            s1st_15620();
            sgl_translate(0, y, 0);
            sgl_rot_x(0x4000);
            sgl_matrix_scale(r, r, 0);
            sgl_rot_z((s16)sgl_mulfx(sgl_mulfx(y, y), 0x28F));
            sgl_cmd_queue_obj((u32)&fx_ring3_obj);
            s1st_15650();
        }
        s1st_15650();
    }
    s1st_15650();
    n = e->light_t;
    g = sgl_mulfx(sgl_sin((s16)(n * 0x900)), 0x6666) + 0x8000;
    b = sgl_mulfx(sgl_sin((s16)(n << 12)), 0xCCCC) + 0x10000;
    r = sgl_mulfx(sgl_sin((s16)(n * 0x500)), 0x6666) + 0x10000;
    ef_light_set(r, g, b);
    e->light_t++;
}

/* the end (stub 2): ef_end_fade (the circle's fade, not ef_end_fade2: this block's end calls 0x0604A114); 0 */
ORIG(0x0604C19C) s32 e45_end(void)
{
    ef_end_fade();
    return 0;
}
