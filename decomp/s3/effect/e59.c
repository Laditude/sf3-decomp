/* A summon's effect (EFFECT.BIN block 59; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Penko and
 * Penn (spells 0x40, 0x41; ef_variant 1 Penko, else Penn). Like block 62 the near side's model is kept (ef_keep_side0)
 * and swapped for the creature's (model 0xE4, or 0x264), but here it drops from above (y -10.0) onto the floor, bounces
 * (e59_main_task stage 4: the speed halves and reverses at each landing, 0xCCC faster down every frame) and settles,
 * then plays its animation (0xA0 or 0x90); the light circles the scene (its centre + 100.0 x cos / sin). A ring of 6
 * stacked circles of 8 points (e59_objects: 48 points, 40 quads, textures A and B alternating in 24-row strips)
 * is drawn each frame (e59_ring_draw: turned, each circle scaled and moved by random amounts, the points bent by
 * cos) for the first stage's slices (fx_vis_slice, shared by the ten summons) and after. e59_ramp is the model's colour
 * ramp (ef_ramps_fn), e59_pal one 128-colour palette (CRAM 0x180) and its map. The start (stub 0) makes the textures,
 * the DSP jobs and the objects; the frame task is a stage machine (0: the magic circle complete, the model kept and
 * the near side's position noted; 1: the model drawn slice by slice, then freed; 2: the creature's model made;
 * 3: it is turned, placed above the floor and given its animation; 4: the bounce; 5: its animation waits, then starts
 * (Penn goes on to stage 20); 6: its moment: colours, the ring on; 7: ten frames; 8: the effect done after 60 frames;
 * 9: back to 8 when the scene's step says so; 20: the kept model's file queued, the animation's own signals); the end
 * (stub 2) lowers the creature 16 steps and puts the kept model back. */
#include "effect.h"

#define x014_anim_load  CALLF(0x06088018, void, (u8 *, s32))   /* export 2: a model's animation file set (0xA0 / 0x90) */
#define x014_exp49_4    CALLF(0x0608824C, void, (s32, s32, s32, s32))   /* export 49 with its fourth argument (10) */
#define E59_RUN         MEMS16(X014_VAR(116))       /* X014's flag: the near side's turn / animation going */

#define E59_SPIN        (*(s16 *)0x0604C504)        /* the ring's turn (+0xA8 a frame) */
#define E59_RING_T      (*(s32 *)0x0604C508)        /* e59_ring_draw's calls (the circles grow to 30) */
#define E59_STARTED     (*(s8 *)0x0604C50C)         /* the start ran (once only) */
#define E59_Z           (*(s32 *)0x0604C510)        /* the camera's phase */
#define E59_S           (*(s32 *)0x0604C514)        /* the stage */
#define E59_T           (*(s32 *)0x0604C518)        /* the frame task's calls */
#define E59_SPEED       (*(s32 *)0x0604C51C)        /* the creature's fall (16.16 a frame) */
#define E59_RING_ON     (*(s8 *)0x0604C520)         /* the ring is drawn */
#define E59_A           (*(s32 *)0x0604C524)        /* the light's angle (x 0x1000) */
#define E59_N7          (*(s32 *)0x0604C528)        /* stage 7's frames */
#define E59_ANG         (*(s16 *)0x0604C52C)        /* the camera's turn for phase 3 (never set) */
#define E59_NEAR        ((s32 *)0x0604EB60)         /* the near side's point (ef_near_point) */
#define E59_FAR         ((s32 *)0x0604EB80)         /* the far side's (ef_far_point) */
#define E59_LC          ((s32 *)0x0604EB84)         /* the light's circle's centre (x, z) */
#define E59_POS         ((s32 *)0x0604EB90)         /* the creature's position */
#define E59_TA          ((u16 *)0x0604CA28)         /* six 32 x 124 handles: [0] the texture, [1-5] its 24-row strips */
#define E59_TB          ((u16 *)0x0604CA38)         /* and a second six */
#define E59_PAL         ((u16 *)0x0604CA48)         /* 128 colours (CRAM 0x180) and the map for them */
#define E59_MAP         ((u16 *)0x0604EDA0)
#define E59_JOB_A       0x0604C464                  /* DSP job: the flicker (fx_dsp_flicker4) */
#define E59_JOB_TA      0x0604C48C                  /* texture A's (34; +48 its VDP1 address) */
#define E59_JOB_TB      0x0604C4C8                  /* B's */
#define E59_OBJ         ((EfObj *)0x0604ED80)       /* 48 points, 40 quads */
#define E59_PTS         ((s32 (*)[3])0x0604F2C0)
#define E59_POLY        ((EfPoly *)0x0604EFA0)
#define E59_ATTR        ((EfAttr *)0x0604EBA0)
#define E59_CL(x)       ((x) < 0 ? 0 : (x) > 31 ? 31 : (x))

/* the model's colour ramp (ef_ramps_fn): a colour for k; grey up to 13 (k / 8 in all three channels), then k / 8 and
 * k / 4 in two of them, then a violet (31 in the third) */
ORIG(0x0604B258) s32 e59_ramp(s32 k)
{
    s32 a;
    if (k <= 13) {
        a = (k / 8) & 31;
        return (a << 10 | a << 5 | a) | 0x8000;
    }
    if (k <= 27) {
        a = (k / 4) & 31;
        return (((k / 8) & 31) << 10 | a << 5 | a) | 0x8000;
    }
    return (((k / 2) & 31) << 10 | (k & 31) << 5) | 0x801F;
}

/* the palette (CRAM 0x180): colour i has red (3i - 255) / 2, green 2i - 192 and blue i - 96, each clamped to 0-31; a
 * colour of 0 stays 0, the others get bit 15; the map holds (i + 128) | (i + 127) << 8 for each colour that is not 0 */
ORIG(0x0604B2F0) void e59_pal(void)
{
    s32 i, x, y, z, c;
    for (i = 0; i <= 127; i++) {
        x = i * 2 - 192;
        y = i * 3 - 255;
        z = y / 2;
        y = i - 96;
        c = E59_CL(y) << 10 | E59_CL(x) << 5 | E59_CL(z);
        c = (c | 0x8000) == 0x8000 ? 0 : (c | 0x8000);
        E59_PAL[i] = c;
        E59_MAP[i] = c ? ((i + 128) | (i + 127) << 8) : 0;
    }
    s1st_cram_queue((u32)E59_PAL, 0x180, 0x80);
}

/* the ring object: six circles of eight points (the circle i at height -25.0 i, radius 15.0), 40 quads over them
 * (quad i joins point i and its neighbour on the circle to the same on the next: v = i + 8, the next + 8, the next, i),
 * textures A (even quads) and B (odd) by the circle's strip (5 - i / 8) */
ORIG(0x0604B534) void e59_objects(void)
{
    s32 i, j, a, base, m;
    EfPoly *q;
    EfAttr *t;
    s32 *p;
    for (i = 0; i <= 39; i++) {
        q = &E59_POLY[i];
        base = (i / 8) * 8;
        m = i - base;
        q->v[3] = base + m;
        a = base + (m + 1) % 8;
        q->v[2] = a;
        q->v[1] = a + 8;
        q->v[0] = base + m % 8 + 8;
    }
    E59_OBJ->pts = (u32)E59_PTS;
    E59_OBJ->npts = 48;
    E59_OBJ->polys = (u32)E59_POLY;
    E59_OBJ->npolys = 40;
    E59_OBJ->attrs = (u32)E59_ATTR;
    for (i = 0; i <= 39; i++) {
        t = &E59_ATTR[i];
        t->flag = 1;
        t->sort = 71;
        t->tex = (i & 1) ? E59_TB[5 - i / 8] : E59_TA[5 - i / 8];
        if (ef_variant == 5) {
            t->atr = 0x14A8;
            t->col = 0xC210;
        } else {
            t->atr = 0x14A0;
            t->col = 0x4100;
        }
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 5; i++) {
        for (j = 0; j <= 7; j++) {
            p = E59_PTS[i * 8 + j];
            p[1] = -i * 0x190000;
            p[0] = sgl_mulfx(sgl_cos((s16)(j * 0x2000)), 0xF0000);
            p[2] = sgl_mulfx(sgl_sin((s16)(j * 0x2000)), 0xF0000);
        }
    }
}

/* the ring drawn: the view (ef_view 2, 0) kept, turned a quarter about x and by the spin about y; each of the six
 * circles scaled by the call count x 0x888, then by 12.0 i plus random numbers (x and z; y 0), its eight points
 * (cos, 0, sin) through the matrix (the ones above the middle bent: 2.0 x (cos(y / 8) - 1.0)), and the next circle
 * moved up by the view x the scale / 2 plus a random number; the spin +0xA8; the object queued */
ORIG(0x0604B718) void e59_ring_draw(void)
{
    s32 v, s, i, j, z, a, b, ang, sn, cs;
    s32 *p;
    if (E59_RING_T <= 29)
        E59_RING_T++;
    s = E59_RING_T * 0x888;
    v = ef_view(2, 0);
    sgl_rot_x(0x4000);
    sgl_rot_y(E59_SPIN);
    z = 0;
    for (i = 0; i <= 5; i++) {
        s1st_15620();
        sgl_matrix_scale(s, s, s);
        a = sgl_rand16();
        b = sgl_rand16();
        sgl_matrix_scale(z + b, 0, z + a);
        for (j = 0, ang = 0; j <= 7; j++, ang += 0x2000) {
            p = E59_PTS[i * 8 + j];
            sn = sgl_sin((s16)ang);
            cs = sgl_cos((s16)ang);
            sgl_transform_point(cs, 0, sn, p);
            if (p[1] >= 0)
                p[1] = sgl_mulfx(0x20000, sgl_cos((s16)(p[1] >> 3)) - 0x10000);
        }
        s1st_15650();
        a = sgl_mulfx(v, s);
        b = sgl_rand16();
        sgl_translate(0, a / 2 + b, 0);
        z += 0xC0000;
    }
    E59_SPIN += 0xA8;
    s1st_15650();
    sgl_cmd_queue_obj((u32)E59_OBJ);
}

/* the start (stub 0): the two 32 x 124 textures (A, B), their VDP1 addresses into the DSP jobs, the flicker job
 * (fx_dsp_flicker4) and the two texture jobs, the 24-row strips of each (the attribute flag 1 for ef_variant 5, else 2),
 * the objects and the palette; the camera zoom 40 and the scene's light */
ORIG(0x0604B89C) s32 e59_start(void)
{
    s32 i;
    if (E59_STARTED)
        return -1;
    E59_STARTED = 1;
    ef_start(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    E59_TA[0] = ef_handle_new();
    s1st_tex_set(E59_TA[0], 32, 124, 2, 0, 16);
    E59_TB[0] = ef_handle_new();
    s1st_tex_set(E59_TB[0], 32, 124, 2, 0, 16);
    F32(E59_JOB_TA, 48) = s1st_tex_addr(E59_TA[0]);
    F32(E59_JOB_TB, 48) = s1st_tex_addr(E59_TB[0]);
    ef_dsp_new(17, E59_JOB_A, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(34, E59_JOB_TA, 0);
    s1st_dsp_job_chain(34, E59_JOB_TB, 0);
    for (i = 0; i <= 4; i++) {
        E59_TA[i + 1] = ef_handle_new();
        ef_tex_part(E59_TA[i + 1], E59_TA[0], 24 * i, 24, ef_variant == 5 ? 1 : 2);
    }
    for (i = 0; i <= 4; i++) {
        E59_TB[i + 1] = ef_handle_new();
        ef_tex_part(E59_TB[i + 1], E59_TB[0], 24 * i, 24, ef_variant == 5 ? 1 : 2);
    }
    e59_objects();
    e59_pal();
    ef_zoom_to(40);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
    ef_light_set(0xCCCC, 0x6666, 0x9999);
    return 0;
}

/* the frame task (see the top for the stages) */
ORIG(0x0604BA3C) void e59_main_task(void)
{
    s32 buf[3];
    s32 s, size;
    u8 *m;
    ef_near_point(E59_NEAR);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        ef_far_point(E59_FAR);
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = E59_LC[0] + sgl_mulfx(sgl_cos((s16)(E59_A << 12)), 0x640000);
    F32(EF_SCENE, 20) = E59_LC[1] + sgl_mulfx(sgl_sin((s16)(E59_A << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    E59_A++;
    s1st_debug_number(E59_S, 10, 10);
    s = E59_S;
    if (s == 0) {
        if (ef_circle_t > 15) {
            ef_keep_side0();
            x014_preload(ef_variant == 1 ? 0xE4 : 0x264);
            E59_POS[0] = E59_NEAR[0];
            E59_POS[1] = -0xA00000;
            E59_POS[2] = E59_LC[1] + (ef_variant == 1 ? -0x960000 : -0xC80000);
            E59_S++;
        }
    } else if (s == 1) {
        if (fx_vis_slice()) {
            x014_side_free(0);
            E59_S++;
        }
    } else if (s == 2) {
        x014_side_new(0, ef_keep_unit, ef_variant == 1 ? 0xE4 : 0x264, 0, 1);
        E59_S++;
    } else if (s == 3) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105)) {
            x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
            x014_model_pos(EF_SIDE0, E59_POS[0], E59_POS[1], E59_POS[2]);
            x014_model_scale(EF_SIDE0, 0x40000, 0x40000, 0x40000);
            x014_anim_speed(EF_SIDE0, 0);
            F8(EF_SIDE0, 0x103) = 0;
            x014_anim_load(EF_SIDE0, ef_variant == 1 ? 0xA0 : 0x90);
            E59_Z = 1;
            E59_SPEED = 0x20000;
            s1st_sound(0x28D);
            E59_S++;
        }
    } else if (s == 4) {
        E59_POS[1] += E59_SPEED;
        if (E59_POS[1] >= 0) {
            E59_POS[1] = 0;
            E59_SPEED = -(E59_SPEED / 2);
            s1st_sound(0x222);
            if (E59_SPEED > -0x10000) {
                E59_SPEED = 0;
                x014_anim_speed(EF_SIDE0, 0x10000);
                E59_S++;
            }
        } else
            E59_SPEED += 0xCCCC;
        x014_model_pos(EF_SIDE0, E59_POS[0], E59_POS[1], E59_POS[2]);
    } else if (s == 5) {
        if (!E59_RUN) {
            s1st_sound(0x24D);
            if (ef_variant == 1) {
                x014_anim_a(EF_SIDE0, 0xA0);
                F8(EF_SIDE0, 0x100) = 1;
                E59_S++;
            } else {
                x014_anim_a(EF_SIDE0, 0x90);
                E59_S = 20;
            }
        }
    } else if (s == 6) {
        if (F8(EF_SIDE0, 0xEE)) {
            ef_sound_once(0x21A, 2);
            ef_ramps_fn(e59_ramp);
            ef_light_set(0x9999, 0x6666, 0x6666);
            ef_light_rgb(0x9999, 0x6666, 0x6666);
            E59_RING_ON = 1;
            E59_S++;
        }
    } else if (s == 7) {
        if (E59_N7++ == 10) {
            E59_Z = 2;
            E59_T = 0;
            E59_S++;
        }
    } else if (s == 8) {
        ef_keep_preload();
        ef_stage_requeue();
        if (E59_T == 60) {
            x014_effect_done();
            E59_S++;
        }
    } else if (s == 9) {
        if (ef_scene_step() < 0) {
            ef_ramps_fn(e59_ramp);
            E59_T = 30;
            E59_S--;
        }
    } else if (s == 20) {
        ef_keep_preload();
        ef_stage_requeue();
        m = EF_SIDE0;
        if (F8(m, 0xEA))
            x014_exp49_4(0, 48, 0xF28C, 10);
        else if (F8(m, 0xEB))
            x014_exp50(0, 0);
        if (F8(EF_SIDE0, 0xEE)) {
            x014_effect_done();
            E59_S++;
        }
    }
    E59_T++;
    x014_fit_clear();
    if (E59_Z == 0) {
        size = x014_cam_point(EF_SIDE0, buf, 2);
        x014_fit_add(buf, size);
        ef_cam_clamp(0, 0xB6, 0x638E, 0x5B0);
        x014_cam_fit(0);
        ef_cam_ease(0x170A, 0, 0x640000);
    } else if (E59_Z == 1) {
        size = x014_cam_point(EF_SIDE0, buf, 2);
        x014_fit_add(buf, sgl_mulfx(size, F32(EF_SIDE0, 48) / 2));
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            size = x014_cam_point(EF_FAR, buf, 2);
            x014_fit_add(buf, size);
        }
        ef_cam_clamp(0x71C, 0x888, 0x71C7, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (E59_Z == 2) {
        size = x014_cam_point(EF_SIDE0, buf, 2);
        x014_fit_add(buf, sgl_mulfx(size, F32(EF_SIDE0, 48) / 2));
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            size = x014_cam_point(EF_FAR, buf, 2);
            x014_fit_add(buf, size);
        }
        ef_cam_clamp(0, 0x888, 0x7C71, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (E59_Z == 3) {
        size = x014_cam_point(EF_SIDE0, buf, 2);
        x014_fit_add(buf, sgl_mulfx(size, F32(EF_SIDE0, 48) / 2));
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            size = x014_cam_point(EF_FAR, buf, 2);
            x014_fit_add(buf, size);
        }
        x014_fit_angles(0x180, E59_ANG);
        x014_cam_fit(0);
        ef_cam_ease(0x2666, 0, 0x640000);
    }
    F8(EF_SCENE, 28) = 1;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (E59_RING_ON)
        e59_ring_draw();
    s1st_15650();
}

/* the end (stub 2): the ring off and the model's turn flag cleared; waits for its animation to finish (+92), stops
 * it, lowers the creature 16 steps (-16.0 a frame), puts the kept near side's model back (ef_keep_restore), waits for
 * the model to be there again, then the fade */
ORIG(0x0604C21C) void e59_end(void)
{
    s32 i;
    u8 *m;
    E59_RING_ON = 0;
    F8(EF_SIDE0, 0x100) = 0;
    PC_WAIT_DECL(pcw)
    while (PC_WAIT_WHILE(pcw, "e59_end_anim", F32(EF_SIDE0, 92)))
        s1st_frame_wait(1);
    x014_anim_speed(EF_SIDE0, 0);
    for (i = 0; i <= 15; i++) {
        E59_POS[1] -= 0x100000;
        x014_model_pos(EF_SIDE0, E59_POS[0], E59_POS[1], E59_POS[2]);
        s1st_frame_wait(1);
    }
    ef_keep_restore();
    PC_WAIT_DECL(pcw2)
    while (PC_WAIT_WHILE(pcw2, "e59_end_model", !(m = EF_SIDE0) || !F8(m, 0x105)))
        s1st_frame_wait(1);
    ef_end_fade();
}
