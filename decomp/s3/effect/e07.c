/* The specials' effect type 6 (EFFECT.BIN block 7, 17 specials; tools/decomp/effects.py, the library in lib_effect.c
 * and lib_fx.c): rings shooting out at the hits. No magic circle; the start waits for the near side's hit
 * (ef_hit_wait), zooms to 60 degrees and makes a ring standing up (fx_ring2_init: 32 quads between radius 20 and 30, 21
 * with variant 7, textured with the block's colours: greys, red with variants 2 and 9, a circle of hues with 6 and
 * 8) and a streak (fx_streak_init; never drawn here). The frame task starts a ring at each of the near side's hits (+
 * 0xF7; up to 16 at once) with a flash (+0xC0 grey, back in 30 frames), from the near side's hand (point 17) towards
 * the target's middle, and draws each ring 61 frames growing (x and y x 0.04 t^2), placed by ef_view; the hit is
 * counted on the near side (+0xF1) at the ring's frame 1. By the variant (ef_variant, the special's variant + 1):
 *   1 (Power Crash, Stun Palm, Hyper Boom), 2 (Stun Bomb, Heavenly Fire, Star Bomb), 4 (Energy Fall, Meteor), 6 (Mist
 *     Feint, Panic Palm, Spell Virus), 7 (Armour Shot): the rings at the target, turned to the hand; 4 lying flat.
 *   1-3: X014's 0x0609D36A 0x25E from the start; 2: 0x218 at the last hit.
 *   3 (Earthquake): the rings at the hand lying flat, counted at frame 9; each hit sound 0x21F, and from the first the
 *     camera shakes (x, y, z +- 2.5 a frame).
 *   5 (Rainbow Edge): one ring, at the last hit.
 *   7: rings from the near side's middle to its hand, a new one every frame from an odd hit to the next (no flash);
 *     every second hit counted (+0xF1 = 2).
 *   8 (Holy Silence): the flash magenta (0xC0, 0, 0xC0) back in 90 frames with sound 0x261; the rings at the target
 *     at the hand's height lying flat, counted at frame 15; from the cast's moment (the near side's +0xEA) the camera
 *     fitted round both sides at a pitch of -20 degrees, turning 3 degrees a frame from 30.
 *   9 (Conquer King, Soul Gun): no flash; the rings at the target turned to the hand in height too, not counted (the
 *     task counts the hits itself); the camera fitted round both sides, turning 1.76 degrees a frame once the zoom is
 *     done; the target rises (4 a frame to 20 up) at the first hit, bumps up 6 at each hit between and falls (5 a
 *     frame) back to the floor from the last but one.
 * The end (stub 2, fx_end_wait30): 30 frames, ef_end_fade2. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604C520: the start ran (once only) */
    s32 yaw8;                       /* 0x0604C524: variant 8: the camera's turn (0x1555 at first) */
    s32 cam8;                       /* 0x0604C528: variant 8: the camera follows (from the cast's moment) */
    s32 frames9;                    /* 0x0604C52C: variant 9: frames (not used) */
    s16 yaw9;                       /* 0x0604C530: variant 9: the camera's turn */
    s8 yaw9_set;                    /* its start taken */
    s8 hit7;                        /* 0x0604C533: variant 7: an odd hit was the last */
    s16 flash[3];                   /* 0x0604C534: a hit's colour offset (0xC0 grey) */
    s16 back[3];                    /* 0x0604C53A: and the one it fades back to (0) */
    s32 hits;                       /* 0x0604C540: the hits (variant 5's) */
    s16 flash8[3];                  /* 0x0604C544: variant 8's (0xC0, 0, 0xC0) */
    s16 pad[3];
    s32 hits2;                      /* 0x0604C550: variant 2: the hits */
    s32 shake;                      /* 0x0604C554: variant 3: the hits (the camera shakes from the first) */
} E07Vars;
#define E07V            ((E07Vars *)0x0604C520)

typedef struct { s32 a[3], b[3], t; } E07Ring;      /* a ring: from (ef_centre), towards (ef_mid), its frame (-1:
                                                     * free) */
#define E07_RINGS       ((E07Ring *)0x0604D0A0)     /* 16 */

#define E07_PITCH8      (*(s32 *)0x0604CA48)        /* variant 8: the camera's pitch (set, not read) */
#define E07_PAL         ((u16 *)0x0604CBE8)         /* the block's colours (lib_fx.c's fx_pal128) */
#define E07_RISE9       (*(u8 *)0x0604CD70)         /* variant 9: the target rising */
#define E07_NHITS9      (*(s32 *)0x0604D440)        /* its hits in the near side's animation */
#define E07_RING_OBJ    ((EfObj *)0x0604D4B0)       /* the standing ring (fx_ring2_init) */
#define E07_FALL9       (*(u8 *)0x0604D570)         /* variant 9: the target falling */
#define E07_HITS9       (*(s32 *)0x0604D658)        /* the hits landed */

/* the block's colours (fx_ring2_init's hook): 32 at CRAM 0x180, black, then grey i (variants 2 and 9: red i) */
ORIG(0x0604B3E0) void e07_pal_init(void)
{
    s32 i, c;
    E07_PAL[0] = 0;
    for (i = 1; i <= 31; i++) {
        c = i & 31;
        if (ef_variant != 2 && ef_variant != 9)
            c = c << 10 | c << 5 | c;
        E07_PAL[i] = c | 0x8000;
    }
    s1st_cram_queue((u32)E07_PAL, 0x180, 32);
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code; variant 9: the
 * target's +0x1A4 cleared, the near side's hits counted, X014's 0x0609D1B0 (the camera's ease) 0x3333; the 16 rings
 * free; variants 1-3: X014's 0x0609D36A 0x25E; the zoom to 60 degrees, the ring and the streak. -1 if it ran already */
ORIG(0x0604B9C0) s32 e07_start(void)
{
    s32 i;
    if (E07V->started)
        return -1;
    E07V->started = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 9) {
        F8(EF_FAR, 0x1A4) = 0;
        E07_HITS9 = 0;
        E07_NHITS9 = x014_hit_count(EF_SIDE0, EF_ANIM0);
        F32(EF_VAR120, 0) = 0x3333;
        E07_RISE9 = 0;
        E07_FALL9 = 0;
    }
    for (i = 0; i <= 15; i++)
        E07_RINGS[i].t = -1;
    if (ef_variant <= 3 && ef_variant >= 1)
        EF_VAR126 = 0x25E;
    ef_zoom_to(60);                 /* (the original passes a second argument, 3, that ef_zoom_to doesn't read) */
    fx_ring2_init();
    fx_streak_init();
    return 0;
}

/* the frame task (ef_begin adds it): the camera (variants 8, 9), the target lifted (9), the rings started at the hits
 * and drawn, the hit sound (2), the camera shaken (3); the file's header. s0, s1: X014's words for the two sides'
 * models, read once (the original reads them for every use, the far side four times per x014_model_pos) */
ORIG(0x0604BAC4) void e07_main_task(void)
{
    E07Vars *e = E07V;
    E07Ring *r;
    s32 i, t, v;
    s32 *cp;
    u8 *f;
    u8 **s0 = (u8 **)X014_VAR(95), **s1 = (u8 **)X014_VAR(96);

    if (ef_variant == 8) {
        if (F8(*s0, 0xEA))
            e->cam8 = 1;
        if (e->cam8) {
            /* the camera fitted round both sides at a pitch of -20 degrees, turning */
            x014_fit_clear();
            ef_fit_both();
            E07_PITCH8 = -0xE38;
            ef_cam_clamp(-0xE38, 0x888, (s16)e->yaw8, 0x7D2);
            x014_cam_fit(-0x320000);
            ef_cam_ease(0x1999, 0, 0x640000);
            F8(EF_SCENE, 28) = 1;
            e->yaw8 += 0x222;
        }
    }
    if (ef_variant == 9) {
        if (F8(*s0, 0xF7)) {
            if (!E07_HITS9)
                E07_RISE9 = 1;
            if (E07_HITS9 == E07_NHITS9 - 1)
                E07_FALL9 = 1;
            if (E07_HITS9 && E07_HITS9 != E07_NHITS9 - 1) {
                f = *s1 ? *s1 : *s0;
                x014_model_pos(f, F32(f, 32), F32(f, 36) - 0x60000, F32(f, 40));
            }
            F8(*s0, 0xF1) = 1;
            E07_HITS9++;
        }
        /* the camera fitted round both sides, turning once the zoom is done */
        x014_fit_clear();
        ef_fit_both();
        if (!e->yaw9_set) {
            e->yaw9_set = 1;
            e->yaw9 = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
        }
        e->frames9++;
        x014_fit_angles(0, e->yaw9);
        x014_cam_fit(0);
        if (ef_zoom_busy())
            ef_cam_ease(0x4CCC, 0, 0x640000);
        else {
            ef_cam_ease(0x2666, 0, 0x640000);
            e->yaw9 += 0x140;
        }
        F8(EF_SCENE, 28) = 1;
        if (E07_RISE9) {
            f = *s1 ? *s1 : *s0;
            x014_model_pos(f, F32(f, 32), F32(f, 36) - 0x40000, F32(f, 40));
            f = *s1 ? *s1 : *s0;
            if (F32(f, 36) <= -0x140000) {
                E07_RISE9 = 0;
                x014_model_pos(f, F32(f, 32), -0x140000, F32(f, 40));
            }
        }
        if (E07_FALL9) {
            f = *s1 ? *s1 : *s0;
            x014_model_pos(f, F32(f, 32), F32(f, 36) + 0x50000, F32(f, 40));
            f = *s1 ? *s1 : *s0;
            if (F32(f, 36) >= 0) {
                E07_FALL9 = 0;
                x014_model_pos(f, F32(f, 32), 0, F32(f, 40));
                E07_HITS9 = 0;
            }
        }
    }

    /* the centre: the near side's hand; the target: the far side's point 9 (or the near side's middle) */
    x014_model_pt(*s0, 17, ef_centre);
    if (!*s1 || !F8(*s1, 0x105) || F8(EF_SCENE, 47))
        x014_model_mid(*s0, ef_mid);
    else
        x014_model_pt(*s1 ? *s1 : *s0, 9, ef_mid);

    /* a new ring */
    if (ef_variant == 7) {
        if (F8(*s0, 0xF7)) {
            if (e->hit7) {
                F8(*s0, 0xF1) = 2;
                e->hit7 = 0;
            } else
                e->hit7 = 1;
        }
        if (e->hit7) {
            for (i = 0; i <= 15; i++)
                if (E07_RINGS[i].t == -1)
                    break;
            if (i != 16) {
                r = &E07_RINGS[i];
                r->t = 0;
                x014_model_mid(*s0, r->a);
                x014_model_pt(*s0, 17, r->b);
            }
        }
    } else if (F8(*s0, 0xF7)) {
        e->hits++;
        for (i = 0; i <= 15; i++)
            if (E07_RINGS[i].t == -1)
                break;
        if (ef_variant == 5) {
            if (e->hits == x014_hit_count(*s0, EF_ANIM0))
                F8(*s0, 0xF1)++;
            else
                i = 16;
        }
        if (i != 16) {
            if (ef_variant == 8) {
                s1st_fade(95, 1, e->flash8);
                s1st_fade(95, 90, e->back);
                s1st_sound(0x261);
            } else {
                s1st_fade(95, 1, e->flash);
                s1st_fade(95, 30, e->back);
            }
            r = &E07_RINGS[i];
            r->t = 0;
            x014_model_pt(*s0, 17, r->a);
            /* (with no far side the target stays the ring's last one) */
            if (*s1 && F8(*s1, 0x105) && !F8(EF_SCENE, 47))
                x014_model_mid(*s1 ? *s1 : *s0, r->b);
        }
    }

    /* the rings: each placed by ef_view (the centre and target set to its own), growing for 61 frames */
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    for (i = 0, r = E07_RINGS; i <= 15; i++, r++) {
        if (r->t == -1)
            continue;
        ef_centre_save();
        ef_mid_save();
        ef_centre[0] = r->a[0];
        ef_centre[1] = r->a[1];
        ef_centre[2] = r->a[2];
        ef_mid[0] = r->b[0];
        ef_mid[1] = r->b[1];
        ef_mid[2] = r->b[2];
        v = ef_variant;
        if (v == 9)
            ef_view(3, 1);
        else if (v == 3) {
            ef_view(0, 1);
            sgl_rot_x(0x4000);
        } else if (v == 8) {
            /* (this second save overwrites the first: after the loop ef_mid is the last ring's target) */
            ef_mid_save();
            ef_mid[1] = ef_centre[1];
            ef_view(2, 1);
            ef_mid_load();
            sgl_rot_x(0x4000);
        } else {
            ef_view(1, 1);
            if (ef_variant == 4)
                sgl_rot_x(0x4000);
            sgl_translate(0, ef_mid[1], 0);
        }
        ef_mid_load();
        ef_centre_load();
        t = r->t++;
        v = ef_variant;
        if (v == 3) {
            if (t == 9)
                F8(*s0, 0xF1) = 1;
        } else if (v == 8) {
            if (t == 15)
                F8(*s0, 0xF1) = 1;
        } else if (v != 9 && v != 7 && t == 1)
            F8(*s0, 0xF1)++;
        if (t > 60)
            r->t = -1;
        sgl_matrix_scale(t * t * 0xA3D, t * t * 0xA3D, 0x10000);
        sgl_cmd_queue_obj((u32)E07_RING_OBJ);
        s1st_15650();
    }
    s1st_15650();

    if (ef_variant == 2) {
        if (F8(*s0, 0xF7) && ++e->hits2 == x014_hit_count(*s0, EF_ANIM0))
            EF_VAR126 = 0x218;
    }
    if (ef_variant != 3)
        return;
    if (F8(*s0, 0xF7)) {
        e->shake++;
        ef_sound_once(0x21F, 2);
    }
    if (e->shake) {
        cp = (s32 *)CAM_POS;
        cp[0] += (sgl_rand16() - 0x8000) * 5;
        cp[1] += (sgl_rand16() - 0x8000) * 5;
        cp[2] += (sgl_rand16() - 0x8000) * 5;
    }
}
