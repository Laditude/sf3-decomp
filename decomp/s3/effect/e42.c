/* The spell Panic (0x30, 1 level) and the specials' effect type 30 (EFFECT.BIN block 42, 2 specials: ef_variant 5
 * Panic, 9 Pendolf Vacuum; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): rings flying between
 * the near side and the target. The start (no magic circle) waits for the near side's hit (ef_hit_wait); ef_variant 9
 * on is Pendolf Vacuum's (8 taken off), 5-8 Panic's (4 taken off), so all three play ef_variant 1; it zooms to 60
 * degrees, makes the ring (fx_ring3_init: 16 quads between radius 20 and 21, the grey ramp's 32 x 1 texture: a white
 * band; variants 3 on 32 x 32 in 128 hues, not used here) and the streak (fx_streak2_init, never drawn here). Each
 * frame:
 * - Panic (the special): the near side held (+0x100) and nothing else done until its hit (+0xF7) or 60 frames; 60
 *   frames on the target is hit (the near side's +0xF1 = its animation's hit count) and the near side let go.
 * - Pendolf Vacuum: the near side held; at its hit (+0xF7) sound 0x265 (once) and the target's animation stopped;
 *   nothing else done until then. The target then wobbles (x and z 1.0 - k, y 0.9 + k, k = 0.1 x (frame % 4)); at
 *   its 60th frame the target is hit (+0xF1), the near side let go, the target's animation back to speed 1.0 and its
 *   scale to 1.0, 0.9 (y), 1.0.
 * - sound 0x225 every 11 frames (not Pendolf Vacuum); the camera fitted round both sides (ef_fit_both, X014's fit)
 *   and eased 0.3 of the way to it; the near side's part 17 as the centre, the shown target's middle as ef_mid.
 * - (variants 1-3) 8 rings in the view from the centre to the target (ef_view(2, 1)), each turned 0xF00 on from the
 *   last and all by 0x1200 a frame, flying out 50 x their scale along the view and growing with it (scale (n % 60) x
 *   0.07, n the frames + 5 per ring: 60-frame cycles, 0 to 4.1, 207 out); Pendolf Vacuum's instead shrink back in
 *   (scale (15 - n % 15) x 0.07, 15-frame cycles); variants 2 and 3 5.0 off to the side.
 * - (variant 4, not played by any spell or special) 16 rings lying flat round the target (ef_view(1, 1)), 6.0 apart,
 *   sinking 0.5 a frame from 50 above the floor (192-frame cycles): their radius 5 plus twice the target's +0x80 by a
 *   quarter sine over its height (+0x84 + 15; above it 5), on reaching the floor kept there, widening with the square
 *   of the distance below it; each turned by that square x 0.01.
 * - the scene's light pulsing: red 1.0 + 0.4 sin(0x500 t), green 0.5 + 0.4 sin(0x900 t), blue 1.0 + 0.8 sin(0x1000 t).
 * The end (stub 2) is fx_end_fade2 (ef_end_fade2). */
#include "effect.h"

typedef struct {
    s32 panic;                      /* 0x0604BECC: Panic's (the special; ef_variant 5-8) */
    s32 vacuum;                     /* 0x0604BED0: Pendolf Vacuum's (ef_variant 9 on) */
    u8 started;                     /* 0x0604BED4: the start ran (once only) */
    s32 hits;                       /* 0x0604BED8: (Panic) frames of the near side's hit (+0xF7) */
    s32 t;                          /* 0x0604BEDC: (Panic) frames */
    s32 after;                      /* 0x0604BEE0: (Panic) frames since the hit or the 60th frame */
    s32 held;                       /* 0x0604BEE4: (Pendolf Vacuum) the target stopped */
    s32 vt;                         /* 0x0604BEE8: (Pendolf Vacuum) its frames stopped */
    s32 spin;                       /* 0x0604BEEC: the rings' frames (variants 1-3) */
    s32 fall;                       /* 0x0604BEF0: variant 4's frames */
    s32 light_t;                    /* 0x0604BEF4: the light's frames */
} E42Vars;
#define E42V            ((E42Vars *)0x0604BECC)

/* the effect's start (stub 0; once): ef_hit_wait with X014's effect code, the specials' variants taken back to 1
 * (flags kept), the zoom to 60 degrees, the ring and the streak. 0; -1 if it ran already */
ORIG(0x0604B678) s32 e42_start(void)
{
    E42Vars *e = E42V;
    s32 v;
    if (e->started)
        return -1;
    e->started = 1;
    ef_hit_wait(EF_CODE);
    v = ef_variant;
    if (v > 8) {
        ef_variant = v - 8;
        e->vacuum = 1;
    } else if (v > 4) {
        ef_variant = v - 4;
        e->panic = 1;
    }
    ef_zoom_to(60);                 /* (the original passes a second argument, 3, that ef_zoom_to doesn't read) */
    fx_ring3_init();
    fx_streak2_init();
    return 0;
}

/* the frame task (above): the specials' holds, the sound, the camera, the rings by the variant, the light */
ORIG(0x0604B6FC) void e42_main_task(void)
{
    E42Vars *e = E42V;
    u8 *m;
    s32 i, k, n, s, x, a, y, lo, r, g, b, w, q;
    if (e->panic) {
        e->t++;
        F8(EF_SIDE0, 0x100) = 1;
        if (F8(EF_SIDE0, 0xF7))
            e->hits++;
        if (!e->hits && e->t <= 59)
            return;
        if (++e->after > 59) {
            F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
            F8(EF_SIDE0, 0x100) = 0;
        }
    } else if (e->vacuum) {
        F8(EF_SIDE0, 0x100) = 1;
        if (F8(EF_SIDE0, 0xF7)) {
            ef_sound_once(0x265, 2);
            x014_anim_speed(EF_FAR, 0);
            e->held = 1;
        }
        if (!e->held)
            return;
        k = e->vt % 4 * 0x1999;
        x014_model_scale(EF_FAR, 0x10000 - k, 0xE666 + k, 0x10000 - k);
        if (e->vt++ == 60) {
            F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
            F8(EF_SIDE0, 0x100) = 0;
            x014_anim_speed(EF_FAR, 0x10000);
            x014_model_scale(EF_FAR, 0x10000, 0xE666, 0x10000);   /* (y left at 0.9) */
            e->held = 0;
        }
    }
    if (!e->vacuum)
        ef_sound_every(0x225, 10);
    x014_model_pt(EF_SIDE0, 17, ef_centre);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        x014_model_mid(EF_FAR, ef_mid);
    else
        x014_model_mid(EF_SIDE0, ef_mid);
    x014_fit_clear();
    ef_fit_both();
    x014_fit_angles(ef_cam_pitch, ef_cam_yaw);
    x014_cam_fit(0);
    ef_cam_ease(0x4CCC, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (ef_variant <= 3) {
        for (i = 0, a = 0, k = 0; i <= 7; i++, a += 0xF00, k += 5) {
            x = ef_variant > 1 ? 0x50000 : 0;
            ef_view(2, 1);
            n = e->spin + k;
            s = (e->vacuum ? 15 - n % 15 : n % 60) * 0x11EB;
            sgl_rot_z((s16)(a + e->spin * 0x1200));
            sgl_translate(x, 0, s * 50);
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
