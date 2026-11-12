/* The specials' effect type 23 (EFFECT.BIN block 51, 15 specials: variant 1 Alchemy, 2 Death Charge, Sky Dance, Hell
 * Dive, 3 Soul Eater, Melt Armour, Drain Arrow, Shadow Loom, 4 Midas Strike, Stone Circle, 5 Shadow Edge, 6 Hammer
 * Throw, 7 Dark Demon, 8 Metal Jacket; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): no magic circle; the start waits for the near side's hit (ef_hit_wait), makes
 * the two flickering textures (A and B, 64 x 124, each with a part of its top 120 rows and four strips of 31 rows;
 * fx_dsp_flicker2) and 128 colours at CRAM 0x180 (e51_pal: a fire ramp, dark to red, yellow and white; variant 4 the
 * same mirrored; 1 red 20 with green and blue round a circle; 3 and 6 a circle of hues), and lights the scene by the
 * variant (ef_variant, the special's variant + 1; 7 is run as 2 with a few changes). At the moment of the hit a model
 * is "skinned" (its data saved away first, put back at the end): each of its quads turned so that its two lowest
 * corners come first and given new attributes (e51_obj_skin): the effect's textures by height (variants 2, 3, 6, 7;
 * 2 and 7 double-sided), or a flat colour (1, 4: dark yellow, 5: black, 8: grey). By the variant:
 *   1, 4: the target skinned a share at each hit (every n-th quad, n the hits in the near side's animation, the count
 *     going on from hit to hit: each quad once over all the hits; the colours cycling), the far side's colour ramps
 *     from the block's table at the first, X014's 0x0609D36A 0x261 (1 sets 0x219 at the start).
 *   3, 6: the target skinned at the last hit (colours cycling); 6: until the first hit the near side spins, faster and
 *     faster (0x1C7 more a frame), then is set to a half turn (0x8000).
 *   5: the target skinned black at the last hit.
 *   2, 7: the near side skinned from its cast's moment (+0xEA) with sound 0x21A; at the first hit the target is put 20
 *     up, at each hit between the first and the last both go up (the target 6, 4 with 7; the near side 5), from the
 *     last both fall (6 and 3 a frame) until the target reaches the floor, then both are put on it; 7: the camera
 *     fitted round the target from the first hit (a pitch of 0x5B0, a yaw of 0xE38 by 0x9F4).
 *   8: the near side skinned grey at its +0xEB with sound 0x261; once the scene's +38 has been set and cleared again
 *     the near side's ramps from the block's table (fx_ramps_near); at the next hit X014's camera ease (0x0609D1B0)
 *     1.0 and the target thrown up in an arc (210 up, back in 41 frames) from the near side's height, set there at
 *     the hit after.
 * The end (stub 2): (1-6, 8) 15 frames and the skinned model's data back, ef_end_fade2. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604C4D8: the start ran (once only) */
    s32 hits6;                      /* 0x0604C4DC: variant 6: the hits */
    s16 spin6;                      /* 0x0604C4E0: the near side's turn before the first (0x8000 at first) */
    s16 spin6_v;                    /* and its speed */
    s16 state8;                     /* 0x0604C4E4: variant 8: 0 the scene's +38 awaited, 1 its end, 2 the hit, 3 the
                                     * arc, 4 down */
    s32 y8;                         /* 0x0604C4E8: the arc's base (the near side's height) */
    s32 t8;                         /* 0x0604C4EC: its frame */
    u8 fit7;                        /* 0x0604C4F0: variant 7: the camera fitted (from the first hit) */
    s8 pal_t;                       /* 0x0604C4F1: the main task's frames up to 4 (the colour cycle from 4) */
    s32 cyc_n;                      /* 0x0604C4F4: the cycle's frames (its position / 4) */
    s32 hits5;                      /* 0x0604C4F8: variant 5: the hits */
    s32 hits14;                     /* 0x0604C4FC: variants 1, 4 */
    s32 hits36;                     /* 0x0604C500: variants 3, 6 */
} E51Vars;
#define E51V            ((E51Vars *)0x0604C4D8)

typedef struct {
    s32 nhits;                      /* 0x0604EF2C: variants 2, 7: the hits in the near side's animation */
    u8 fall;                        /* 0x0604EF30: both falling (from the last hit) */
    s32 hits;                       /* 0x0604EF34: the hits landed (0 again once down) */
} E51Hop;
#define E51_HOP         ((E51Hop *)0x0604EF2C)

#define E51_SKIN_LIM    (*(s32 *)0x0604C3EC)        /* e51_obj_skin: every n-th quad given attributes (1 at first) */
#define E51_SKIN_CNT    (*(s32 *)0x0604C3F0)        /* and its count */
#define E51_POS         (*(s32 *)0x0604C434)        /* the colour cycle's position */
#define E51_JOB_FLICK   0x0604C438                  /* DSP job records: the textures' flicker (17; fx_dsp_flicker2) */
#define E51_JOB_A       0x0604C460                  /* texture A's (34; +48 its VDP1 address) */
#define E51_JOB_B       0x0604C49C                  /* texture B's */
#define E51_TEX_A       ((u16 *)0x0604CA34)         /* texture A's handle, [1] its top 120 rows, [2-5] four strips */
#define E51_TEX_B       ((u16 *)0x0604CA44)         /* texture B's (the same) */
#define E51_CYCLE_MAP   ((u16 *)0x0604CA54)         /* 0x180 + (i + position) & 127 in both bytes, 0 if no colour */
#define E51_PAL         ((u16 *)0x0604CB54)         /* the colours (CRAM 0x180) */
#define E51_V7          (*(u8 *)0x0604ECA0)         /* variant 7 (run as 2) */

#define NO_BIT_TESTS    __attribute__((optimize("no-bit-tests")))   /* a chain of == lowered to a bit mask needs
                                                                 * libgcc's variable shift */

void e51_pal(s32 cycle);

/* an object's quads skinned (fx_obj_skin's kin, fx_tree_skin's callback in block 51): each quad's points through the
 * matrix, its corners turned so that the two lowest on the screen come first; then every E51_SKIN_LIM-th quad (the
 * count going on from call to call) gets new attributes: variants 1, 4, 5, 8 untextured (sort & ~4), colour 0x8210
 * (5: 0x8000, 8: 0xC214), 0x14E4, dir 4; others textured (sort | 4; variant 2 double-sided), 0x4100, 0x14A0, flipped
 * but for variants 3 and 6; the texture: a quad over 5.0 high the textures' 120-row part, else a strip by its first
 * point's height (|y| / 0.125, cycling), A for even quads, B for odd (variant 7: the strips all A's 120-row part) */
ORIG(0x0604B0AC) void e51_obj_skin(EfObj *o)
{
    s32 tp[4][3], k, hi, hi2, y1, y2, y, d;
    s16 sv[4];
    u32 n;
    u8 *pts = (u8 *)o->pts;
    EfPoly *q = (EfPoly *)o->polys;
    EfAttr *t = (EfAttr *)o->attrs;
    for (n = 0; n < (u32)o->npolys; n++, q++, t++) {
        for (k = 0; k <= 3; k++) {
            sv[k] = q->v[k];
            s1st_13224((u32)(pts + sv[k] * 12), tp[k]);
        }
        hi = hi2 = -1;
        y1 = y2 = (s32)0xD8F00000;
        for (k = 0; k <= 3; k++) {
            y = tp[k][1];
            if (y > y1) {
                y2 = y1;
                hi2 = hi;
                y1 = y;
                hi = k;
            } else if (y > y2) {
                y2 = y;
                hi2 = k;
            }
        }
        if ((hi == 1 && hi2 == 2) || (hi == 2 && hi2 == 1)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 1) & 3];
        } else if ((hi == 2 && hi2 == 3) || (hi == 3 && hi2 == 2)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 2) & 3];
        } else if ((hi == 3 && hi2 == 0) || (hi == 0 && hi2 == 3)) {
            for (k = 0; k <= 3; k++)
                q->v[k] = sv[(k + 3) & 3];
        }
        if (++E51_SKIN_CNT < E51_SKIN_LIM)
            continue;
        E51_SKIN_CNT = 0;
        k = ef_variant;
        if (k == 1 || (u32)(k - 4) <= 1 || k == 8) {
            t->sort &= ~4;
            t->col = k == 5 ? 0x8000 : k == 8 ? 0xC214 : 0x8210;
            t->atr = 0x14E4;
            t->dir = 4;
        } else {
            if (k == 2)
                t->flag = 1;
            t->sort |= 4;
            t->col = 0x4100;
            t->atr = 0x14A0;
            t->dir = ef_variant == 3 || ef_variant == 6 ? 2 : 34;
        }
        y = F32(pts, (u16)q->v[0] * 12 + 4);
        d = y - F32(pts, (u16)q->v[3] * 12 + 4);
        if (d < 0)
            d = F32(pts, (u16)q->v[3] * 12 + 4) - y;
        if (d > 0x4FFFF) {
            t->tex = n & 1 ? E51_TEX_B[1] : E51_TEX_A[1];
            continue;
        }
        if (y < 0)
            y = -y;
        k = y / 8192 % 4;
        t->tex = n & 1 ? E51_TEX_B[2 + k] : E51_TEX_A[2 + k];
        if (E51_V7)
            t->tex = E51_TEX_A[1];
    }
}

/* the skin: variants 1, 3-6 the far side's model (the near side's without one), 2 and 8 the near side's, through its
 * part tree (fx_tree_skin, e51_obj_skin) */
ORIG(0x0604B48C) void e51_skin(void)
{
    s1st_15676();
    switch (ef_variant) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        fx_tree_skin((u8 *)F32(EF_FAR, 16));
        break;
    case 2:
    case 8:
        fx_tree_skin((u8 *)F32(EF_SIDE0, 16));
        break;
    }
    s1st_15650();
}

/* the colours: with 0 128 to CRAM 0x180, i (variant 4: 127 down to 64, then 64 up): red i - 64, green 2 (i - 96),
 * blue i - 96, each 0-31 (variant 1: red 20, green and blue 16 (1 + cos, sin of i/32 turn); 3, 6: red 16 (1 + cos of
 * i/32 turn), green and blue 16 (1 + cos, sin of i/64 turn)), black 0; else the cycle table: 0x180 + (i + position) &
 * 127 in both bytes, 0 where that colour is 0 */
ORIG(0x0604B57C) void e51_pal(s32 cycle)
{
    s32 i, j, k, r, g, b, a, c;
    if (cycle) {
        for (i = 0; i <= 127; i++) {
            j = (i + E51_POS) & 127;
            c = j + 0x180;
            E51_CYCLE_MAP[i] = E51_PAL[j] ? c << 8 | c : 0;
        }
        return;
    }
    for (i = 0; i <= 127; i++) {
        k = ef_variant == 4 && i <= 63 ? 127 - i : i;
        b = k > 96 ? k - 96 : 0;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        r = k - 64;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        if (ef_variant == 1) {
            r = 20;
            a = (s16)(k << 11);
            g = sgl_mulfx(16, sgl_cos(a) + 0x10000);
            b = sgl_mulfx(16, sgl_sin(a) + 0x10000);
        }
        if (ef_variant == 3 || ef_variant == 6) {
            r = sgl_mulfx(16, sgl_cos((s16)(k << 11)) + 0x10000);
            a = (s16)(k << 10);
            g = sgl_mulfx(16, sgl_cos(a) + 0x10000);
            b = sgl_mulfx(16, sgl_sin(a) + 0x10000);
        }
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        if (g > 31)
            g = 31;
        if (g < 0)
            g = 0;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        E51_PAL[i] = c == 0x8000 ? 0 : c;
    }
    s1st_cram_queue((u32)E51_PAL, 0x180, 0x80);
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code; variant 7 noted and run
 * as 2; the near side's hits counted; the two textures (64 x 124) with their DSP jobs and the flicker job, each's part
 * of its top 120 rows and four strips of 31 rows; the colours; the scene's light by the variant (1: red 1.3, green and
 * blue 0.7, X014's 0x0609D36A 0x219; 2: red 0.7, green and blue 0.3; 3: red and blue 1.3, green 0.7; 4: red 0.7, green
 * and blue 1.3). -1 if it ran already */
ORIG(0x0604B8B0) s32 e51_start(void)
{
    s32 i, j;
    u16 *t;
    if (E51V->started)
        return -1;
    E51V->started = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant == 7) {
        E51_V7 = 1;
        ef_variant = 2;
    }
    E51_HOP->hits = 0;
    E51_HOP->nhits = x014_hit_count(EF_SIDE0, EF_ANIM0);
    E51_HOP->fall = 0;
    E51_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E51_TEX_A[0], 64, 124, 2, 0, 16);
    E51_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E51_TEX_B[0], 64, 124, 2, 0, 16);
    F32(E51_JOB_A, 48) = s1st_tex_addr(E51_TEX_A[0]);
    F32(E51_JOB_B, 48) = s1st_tex_addr(E51_TEX_B[0]);
    ef_dsp_new(17, E51_JOB_FLICK, (u32)fx_dsp_flicker2, 1);
    s1st_dsp_job_chain(17, E51_JOB_FLICK, (u32)fx_dsp_flicker2);
    s1st_dsp_job_chain(34, E51_JOB_A, 0);
    s1st_dsp_job_chain(34, E51_JOB_B, 0);
    E51_TEX_A[1] = ef_handle_new();
    ef_tex_part(E51_TEX_A[1], E51_TEX_A[0], 0, 120, 2);
    E51_TEX_B[1] = ef_handle_new();
    ef_tex_part(E51_TEX_B[1], E51_TEX_B[0], 0, 120, 2);
    for (j = 0, t = E51_TEX_A; j <= 1; j++, t = E51_TEX_B)
        for (i = 0; i <= 3; i++) {
            t[2 + i] = ef_handle_new();
            ef_tex_part(t[2 + i], t[0], 31 * i, 31, 2);
        }
    e51_pal(0);
    switch (ef_variant) {
    case 1:
        ef_light_set(0x14CCC, 0xB333, 0xB333);
        EF_VAR126 = 0x219;
        break;
    case 2:
        ef_light_set(0xB333, 0x4CCC, 0x4CCC);
        break;
    case 3:
        ef_light_set(0x14CCC, 0xB333, 0x14CCC);
        break;
    case 4:
        ef_light_set(0xB333, 0x14CCC, 0x14CCC);
        break;
    }
    return 0;
}

/* the frame task (ef_begin adds it): the models moved and skinned by the variant (the file's header); the colour
 * cycle (from the fourth frame; position + 4 a frame for variants 1, 3, 4, 6) */
ORIG(0x0604BAFC) NO_BIT_TESTS void e51_main_task(void)
{
    E51Vars *e = E51V;
    E51Hop *h = E51_HOP;
    u8 *s0 = EF_SIDE0, *f = EF_FAR;         /* (the sides' records: no call here changes them) */
    s32 v = ef_variant;
    s32 pt[3], n, t;

    if (v == 2) {
        if (F8(s0, 0xEE)) {
            if (!h->hits)
                x014_model_pos(f, F32(f, 32), -0x140000, F32(f, 40));
            if (h->hits == h->nhits - 1)
                h->fall = 1;
            if (h->hits && h->hits != h->nhits - 1) {
                /* a hit between: both up */
                n = E51_V7 ? -0x40000 : -0x60000;
                x014_model_pos(f, F32(f, 32), F32(f, 36) + n, F32(f, 40));
                x014_model_pos(s0, F32(s0, 32), F32(s0, 36) - 0x50000, F32(s0, 40));
            }
            F8(s0, 0xF1) = 1;
            h->hits++;
        }
        if (h->fall) {
            x014_model_pos(f, F32(f, 32), F32(f, 36) + 0x60000, F32(f, 40));
            x014_model_pos(s0, F32(s0, 32), F32(s0, 36) + 0x30000, F32(s0, 40));
            if (F32(f, 36) >= 0) {
                /* down: both on the floor */
                h->fall = 0;
                x014_model_pos(f, F32(f, 32), 0, F32(f, 40));
                x014_model_pos(s0, F32(s0, 32), 0, F32(s0, 40));
                h->hits = 0;
            }
        }
    }
    if (v == 6) {
        if (F8(s0, 0xF7) && ++e->hits6 == 1)
            x014_model_turn(s0, 0, -0x8000, 0);
        if (!e->hits6) {
            x014_model_turn(s0, 0, e->spin6, 0);
            e->spin6 -= e->spin6_v;
            e->spin6_v += 0x1C7;
        }
    }
    if (v == 8) {
        if (F8(s0, 0xEE))
            F8(s0, 0xF1) = 1;
        if (e->state8 == 0) {
            if (F8(EF_SCENE, 38))
                e->state8++;
        } else if (e->state8 == 1) {
            if (!F8(EF_SCENE, 38)) {
                fx_ramps_near(fx_ramp_table);
                e->state8++;
            }
        } else if (e->state8 == 2) {
            if (F8(s0, 0xEE)) {
                F32(EF_VAR120, 0) = 0x10000;
                F8(EF_VAR120, 14) = 1;
                e->y8 = F32(s0, 36);
                e->state8++;
            }
        } else if (e->state8 == 3) {
            /* the arc (t^2 / 2 - 20.5 t: 210 up at t 20.5), there at the next hit */
            t = e->t8;
            x014_model_pos(f, F32(f, 32), e->y8 + (t * t * 0x8000 - t * 0x148000), F32(f, 40));
            e->t8++;
            if (F8(s0, 0xEE)) {
                x014_model_pos(f, F32(f, 32), e->y8, F32(f, 40));
                e->state8++;
            }
        }
    }
    if (E51_V7) {
        /* the camera fitted round the target from the first hit */
        if (F8(s0, 0xEE))
            e->fit7 = 1;
        if (e->fit7) {
            x014_fit_clear();
            n = x014_cam_point(f, pt, 2);
            x014_fit_add(pt, sgl_mulfx(n, 0x20000));
            ef_cam_clamp(0, 0x5B0, 0xE38, 0x9F4);
            x014_cam_fit(0);
            ef_cam_ease(0x1999, 0, 0x640000);
            F8(EF_SCENE, 28) = 1;
        }
    }
    if (e->pal_t <= 2)
        e->pal_t++;
    if (e->pal_t == 3) {
        e->pal_t = 4;
        e51_pal(1);
    } else if (e->pal_t == 4) {
        if (v == 1 || v == 3 || v == 6 || v == 4) {
            E51_POS = e->cyc_n << 2;
            e51_pal(1);
        }
        e->cyc_n++;
    }
    switch (v) {
    case 5:
        /* the target skinned at the last hit */
        if (!F8(s0, 0xEE))
            return;
        n = x014_hit_count(s0, EF_ANIM0);
        if (++e->hits5 != n)
            return;
        F8(s0, 0xF1) = n;
        ef_far_away();
        e51_skin();
        break;
    case 1:
    case 4:
        /* the target skinned a share at each hit */
        if (!F8(s0, 0xEE))
            return;
        E51_SKIN_LIM = x014_hit_count(s0, EF_ANIM0);
        E51_SKIN_CNT = e->hits14;
        if (!e->hits14)
            ef_ramps_fn(fx_ramp_table);
        e->hits14++;
        ef_far_away();
        e51_skin();
        EF_VAR126 = 0x261;
        F8(s0, 0xF1) = 1;
        break;
    case 3:
    case 6:
        /* the target skinned at the last hit (+0xF7) */
        if (!F8(s0, 0xF7))
            return;
        e->hits36++;
        if (e->hits36 != x014_hit_count(s0, EF_ANIM0))
            return;
        ef_far_away();
        e51_skin();
        F8(s0, 0xF1) = e->hits36;
        break;
    case 2:
        /* the near side skinned from its cast's moment */
        if (F8(s0, 0xEA)) {
            ef_sound_once(0x21A, 2);
            ef_near_away();
            e51_skin();
        }
        if (F8(s0, 0xEE))
            F8(s0, 0xF1) = 1;
        break;
    case 8:
        if (F8(s0, 0xEB)) {
            s1st_sound(0x261);
            ef_near_away();
            e51_skin();
        }
        break;
    }
}

/* the end (stub 2): variants 1, 3-6 15 frames and the far side's model's data back, 2 and 8 the near side's;
 * ef_end_fade2; 0 */
ORIG(0x0604C218) s32 e51_end(void)
{
    switch (ef_variant) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        s1st_frame_wait(15);
        ef_far_back();
        break;
    case 2:
    case 8:
        s1st_frame_wait(15);
        ef_near_back();
        break;
    }
    ef_end_fade2();
    return 0;
}
