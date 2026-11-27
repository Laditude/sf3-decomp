/* The specials' effect types 2, 5 and 11 (EFFECT.BIN block 50; the 21 specials are type 2: variant 1 Cross Break, Full
 * Swing, Power Wheel and 8 more, 2 Mirage Dance, 3 Air Dance, Stampede, 4 Izuna Drop, 5 Mad Spin, 6 Carousel, 7
 * Balloon Bomb, 8 Penko Carnival, 9 Slave Dance, 10 Gigaton Press; tools/decomp/effects.py, the library in
 * lib_effect.c and lib_fx.c): no magic circle; the start waits for the near side's hit (ef_hit_wait) and makes a ring
 * (32 quads between radius 20 and 30 on the floor, a 32 x 1 texture of colours 0x80-0x94-0x80 over 32 greys). Then
 * the frame task moves the target (the far side's model) by the variant (ef_variant, the special's variant + 1), on
 * the hits the near side's animation lands (its +0xF7):
 *   1-4, 7-16: each hit a flash (1: +0x80 back in 30 frames; 2: random red and blue, green the rest of 0x80, back in
 *     45; 3, 4: +0xFF back in 30) and the hit counted on the near side (+0xF1 = 1).
 *   3, 4: the target held at the near side's hand (point 17, 2 lower but for unit 46; with variant 4 point 48 and
 *     16's x 0); 3: thrown up in an arc (168 up, down in 58 frames) at the next hit, down on the floor at the one
 *     after; 4: put down at the last hit.
 *   5: each hit turns the target a quarter more (the extra turn easing out, x 31/32 a frame), back 30 frames after.
 *   6: the target held at the hand (a swish, sound 0x208, every 21 frames) from the first hit until 13 frames after a
 *     hit 45 frames on, then put on the floor sliding 20 forward (its state 3, an arc, is never reached).
 *   7: each hit stretches the target (x and z x 3/2, eased); after the last, if it lives, 30 frames back to 1.0.
 *   8: knocked up at each hit (8 a frame, falling by 0.6 then 2.0, a floor 9 up between hits), tumbling (x turned
 *     0x2000 a frame) round its middle (its bounds' centre; its centres kept in a trail of 128), down at the last.
 *   9: hops: 11 up at the first hit, 14 at the second, falling by 0.62 then 2.0, a floor 18 up between hits.
 *   10: the target squashed flat (y 0.1) with a thud (sound 0x254) for 16 frames, growing back to 0.9; the ring
 *     spreading from the near side's hand for 60 frames (scale t^2 x 0x51E).
 * The end (stub 2) waits until the task says done (variants 7-10 hold it while the target moves). */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604C88C: the start ran (once only) */
    s16 flash[3];                   /* the hit's colour offset (r, g, b) */
    s16 back[3];                    /* and the one it fades back to (0) */
    s32 done;                       /* 0x0604C89C: the end may go on (1 at first) */
    s8 state;                       /* 0x0604C8A0: variants 3, 4, 6: 0 waiting, 2 held, 3 thrown, 4 down */
    s32 held_n;                     /* variant 6: the hits since the first */
    s32 held_t;                     /* its frames since */
    s32 drop_t;                     /* its frames to the drop (13 on; -1 dropped) */
    s32 arc6_t;                     /* its arc's frame (state 3) */
    s32 slide;                      /* its slide forward (eased to 20) */
    s16 spin;                       /* 0x0604C8B8: variant 5: the target's extra turn */
    s32 spin_t;                     /* its frames to the turn's end */
    s16 squash;                     /* 0x0604C8C0: variant 10: 1 squashed, 2 growing, 3 grown */
    s32 sy;                         /* its y scale */
    u8 ring_on;                     /* the ring shown */
    s8 squash_t;
    s32 ring_t;                     /* 0x0604C8CC: the ring's frame */
    s32 vy9;                        /* variant 9: the target's fall speed */
    s32 y9;                         /* its height */
    s32 hop9;                       /* the hits */
    s32 last9;                      /* the last hit landed */
    s32 tilt8;                      /* 0x0604C8E0: variant 8 (+0x1000 a hit, x 7/8 a frame; not used) */
    s32 vy8;                        /* the target's fall speed */
    s32 y8;                         /* its height */
    s32 hop8;                       /* the hits */
    s32 last8;                      /* the last hit landed */
    s32 trail_w;                    /* 0x0604C8F4: the trail's next entry */
    s32 trail_r;                    /* and the one turned round */
    s8 scale_set;                   /* 0x0604C8FC: variant 7: the scales kept */
    s32 shrink_t;                   /* its frames back to 1.0 (-1 at first) */
    s32 hit7;                       /* the hits */
    s32 hit34;                      /* 0x0604C908: variants 3, 4: the hits */
    s32 arc_t;                      /* the arc's frame */
} E50Vars;
#define E50V            ((E50Vars *)0x0604C88C)

typedef struct { s32 lo_y, hi_z, lo_z, hi_y, lo_x, hi_x; } E50Box;   /* the bounds (after the matrix) */
#define E50_BOX         ((E50Box *)0x0604DC70)

#define E50_OFF6        ((s32 *)0x0604CE00)         /* variant 6: the target's position less its far point */
#define E50_HAND6       ((s32 *)0x0604CE10)         /* the near side's point 17 (its hand) */
#define E50_PT6         ((s32 *)0x0604CE20)         /* its point 16 */
#define E50_FLOOR9      (*(s32 *)0x0604CE2C)        /* variant 9's floor (the target's lowest height) */
#define E50_FLOOR8      (*(s32 *)0x0604CE30)        /* variant 8's */
#define E50_TRAIL       ((s32 (*)[3])0x0604CE38)    /* variant 8: 128 of the target's centres */
#define E50_MARK        (*(s32 *)0x0604D438)        /* the trail's entry at the first hit */
#define E50_MID         ((s32 *)0x0604D440)         /* the target's middle (its bounds') */
#define E50_TOP         (*(s32 *)0x0604D44C)        /* and its top */
#define E50_SCALE       ((s32 *)0x0604D450)         /* variant 7: the target's scale */
#define E50_SCALE_TO    ((s32 *)0x0604D460)         /* and the one it eases to */
#define E50_OFF         ((s32 *)0x0604D470)         /* variants 3, 4: the target's position less its far point */
#define E50_HAND        ((s32 *)0x0604D480)         /* the near side's hand (point 17 or 48; the arc) */
#define E50_PT          ((s32 *)0x0604D490)         /* its point 16 */
#define E50_SIZE        ((s32 *)0x0604D4E0)         /* the bounds' size */
#define E50_RING_TEX    (*(s32 *)0x0604D530)        /* the ring's texture handle */
#define E50_RING_PTS    ((s32 (*)[3])0x0604D540)    /* 32 x 2 points */
#define E50_RING_ATTR   ((EfAttr *)0x0604D840)      /* 32 */
#define E50_HITS        (*(s32 *)0x0604D9C0)        /* the near side's hits at the start (not used) */
#define E50_RING_OBJ    ((EfObj *)0x0604D9D0)
#define E50_HIT_N       (*(s32 *)0x0604D9E4)        /* the hits flashed (not used) */
#define E50_RING_POLY   ((EfPoly *)0x0604D9F0)      /* 32 */

#define E50_HIT         F8(EF_SIDE0, 0xF7)          /* a hit landed (the near side's animation) */

void e50_bounds(u8 *n);

/* the ring: the greys, a 32 x 1 texture (colours 0x80 up to 0x93, then 0x94 down to 0x80), 32 quads round the
 * ring (2i, 2i + 1 and the next pair, the last back to the first) with it, order 70; the points at radius 20 and 30
 * every 0x800, on the floor */
ORIG(0x0604B100) void e50_ring_init(void)
{
    s8 t[32];
    s32 i, j, a, r, v, w, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_grey();
    for (i = 0; i <= 31; i++)
        t[i] = i > 19 ? -108 - (i * 20 - 400) / 11 : i - 128;
    E50_RING_TEX = h = ef_handle_new();
    s1st_tex_set(h, 32, 1, 2, (u32)t, 16);
    for (i = 0, q = E50_RING_POLY; i <= 31; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        w = (v + 2) % 64;
        q->v[2] = w + 1;
        q->v[3] = w;
    }
    o = E50_RING_OBJ;
    o->pts = (u32)E50_RING_PTS;
    o->npts = 64;
    o->polys = (u32)E50_RING_POLY;
    o->npolys = 32;
    o->attrs = (u32)E50_RING_ATTR;
    for (i = 0, at = E50_RING_ATTR; i <= 31; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = E50_RING_TEX;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, a = 0; i <= 31; i++, a += 0x800)
        for (j = 0, r = 0; j <= 1; j++, r += 0xA0000) {
            E50_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r + 0x140000);
            E50_RING_PTS[2 * i + j][1] = 0;
            E50_RING_PTS[2 * i + j][2] = sgl_mulfx(sgl_sin((s16)a), r + 0x140000);
        }
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code, the scene's +35 and
 * +45, the near side's hits counted, the ring. -1 if it ran already */
ORIG(0x0604B2F0) s32 e50_start(void)
{
    if (E50V->started)
        return -1;
    E50V->started = 1;
    ef_hit_wait(EF_CODE);
    F8(EF_SCENE, 35) = 1;
    F8(EF_SCENE, 45) = 1;
    E50_HIT_N = 0;
    E50_HITS = x014_hit_count(EF_SIDE0, EF_ANIM0);
    e50_ring_init();
    return 0;
}

/* a hit's flash by the variant (1: +0x80 back in 30 frames; 2: red and blue random to 127, green 0x80 less both, back
 * in 45; 3, 4: +0xFF back in 30; others none) */
ORIG(0x0604B370) void e50_flash(void)
{
    E50Vars *e = E50V;
    switch (ef_variant) {
    case 1:
        e->flash[0] = 0x80;
        e->flash[1] = 0x80;
        e->flash[2] = 0x80;
        s1st_fade(95, 1, e->flash);
        s1st_fade(95, 30, e->back);
        break;
    case 2:
        e->flash[0] = sgl_rand16() & 127;
        e->flash[2] = sgl_rand16() & 127;
        e->flash[1] = 0x80 - (e->flash[0] + e->flash[2]);
        s1st_fade(95, 1, e->flash);
        s1st_fade(95, 45, e->back);
        break;
    case 3:
    case 4:
        e->flash[0] = 0xFF;
        e->flash[1] = 0xFF;
        e->flash[2] = 0xFF;
        s1st_fade(95, 1, e->flash);
        s1st_fade(95, 30, e->back);
        break;
    }
}

/* the frame task (ef_begin adds it): the target moved by the variant (the file's header); X014's 0x0609D1B0 (the
 * camera's ease) set at the first hit of variants 3, 4 and 6 (and 10, every frame) */
ORIG(0x0604B41C) void e50_main_task(void)
{
    E50Vars *e = E50V;
    E50Box *b;
    s32 pt[3], p9[3], p8[3], c[3];
    s32 a, n;

    if (ef_variant == 6) {
        if (F8(EF_SIDE0, 0xEE) && ++e->held_n == 1) {
            e->held_t = 0;
            F8(EF_SIDE0, 0x100) = 1;
            F8(EF_SIDE0, 0xF1) = 1;
        }
        if (e->held_n)
            e->held_t++;
        if (e->held_t > 44) {
            F8(EF_SIDE0, 0x100) = 0;
            if (F8(EF_SIDE0, 0xEE))
                e->drop_t = 13;
        }
        if (e->drop_t > 0) {
            if (--e->drop_t == 4)
                F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
            if (!e->drop_t)
                e->drop_t = -1;
        }
        if (e->state == 0) {
            if (F8(EF_SIDE0, 0xEE)) {
                F32(EF_VAR120, 0) = 0x4CCC;
                e->state = 2;
            }
        } else if (e->state == 2) {
            if (e->drop_t < 0) {
                /* dropped: on the floor, sliding forward */
                a = sgl_mulfx(0x1E0000, 0x4CCC);
                e->slide = a + sgl_mulfx(e->slide, 0xB333);
                x014_model_pos(EF_FAR, E50_OFF6[0] + E50_HAND6[0], 0, e->slide + E50_OFF6[2] + E50_HAND6[2]);
                return;
            }
            /* held: its far point at the near side's hand */
            ef_sound_every(0x208, 20);
            x014_model_pt(EF_SIDE0, 17, E50_HAND6);
            x014_model_pt(EF_SIDE0, 16, E50_PT6);
            ef_far_point(pt);
            E50_OFF6[0] = F32(EF_FAR, 32) - pt[0];
            E50_OFF6[1] = F32(EF_FAR, 36) - pt[1];
            E50_OFF6[2] = F32(EF_FAR, 40) - pt[2];
            x014_model_pos(EF_FAR, E50_OFF6[0] + E50_HAND6[0], E50_OFF6[1] + E50_HAND6[1],
                           E50_OFF6[2] + E50_HAND6[2]);
        } else if (e->state == 3) {
            /* (not reached: nothing sets state 3 with variant 6) an arc, down on the floor at the next hit */
            E50_HAND6[0] = 0;
            E50_HAND6[2] = 0;
            E50_HAND6[1] = e->arc6_t * e->arc6_t * 0x3333 + e->arc6_t * -0xB998E;
            x014_model_pos(EF_FAR, E50_OFF6[0] + E50_HAND6[0], E50_OFF6[1] + E50_HAND6[1],
                           E50_OFF6[2] + E50_HAND6[2]);
            e->arc6_t++;
            if (!E50_HIT)
                return;
            e->state = 4;
            x014_model_pos(EF_FAR, E50_OFF6[0] + E50_HAND6[0], 0, E50_OFF6[2] + E50_HAND6[2]);
        }
        return;
    }
    if (ef_variant == 5) {
        if (E50_HIT) {
            e->spin -= 0x4000;
            e->spin_t = 30;
        }
        x014_model_turn(EF_FAR, 0, (s16)(F16(EF_FAR, 58) + e->spin), 0);
        e->spin = e->spin * 31 / 32;
        if (e->spin_t <= 0 || --e->spin_t)
            return;
        e->spin_t = -1;
        F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
        e->spin = 0;
        x014_model_turn(EF_FAR, 0, 0, 0);
        return;
    }
    if (E50_HIT) {
        F8(EF_SIDE0, 0xF1) = 1;
        E50_HIT_N++;
        e50_flash();
    }
    if (ef_variant == 10) {
        F8(EF_FAR, 0x1A4) = 0;
        F32(EF_VAR120, 0) = 0x8000;
        if (E50_HIT) {
            s1st_sound(0x254);
            e->ring_on = 1;
            e->squash = 1;
        }
        if (e->squash == 1) {
            if (e->squash_t++ == 15)
                e->squash = 2;
            e->done = 0;
            e->sy = 0x1999;
            x014_model_scale(EF_FAR, 0x10000, 0x1999, 0x10000);
        } else if (e->squash == 2) {
            e->sy += 0x2666;
            if (e->sy > 0xE665) {
                e->sy = 0xE666;
                e->done = 1;
                e->squash = 3;
            }
            x014_model_scale(EF_FAR, 0x10000, e->sy, 0x10000);
        }
        if (e->ring_on) {
            n = e->ring_t * e->ring_t * 0x51E;
            x014_model_pt(EF_SIDE0, 17, pt);
            s1st_15620();
            sgl_translate(pt[0], 0, pt[2]);
            sgl_matrix_scale(n, n, n);
            sgl_cmd_queue_obj((u32)E50_RING_OBJ);
            s1st_15650();
            if (e->ring_t++ == 60)
                e->ring_on = 0;
        }
    } else if (ef_variant == 9) {
        x014_model_pt(EF_SIDE0, 9, p9);     /* (not used) */
        p9[2] += 0xA0000;
        if (E50_HIT) {
            n = ++e->hop9;
            if (n == 1)
                e->vy9 = -0xB0000;
            else if (n == 2)
                e->vy9 = -0xE0000;
            else
                e->vy9 = 0;
        }
        e->vy9 += e->hop9 > 2 ? 0x20000 : 0x9EB8;
        e->y9 += e->vy9;
        a = x014_hit_count(EF_SIDE0, EF_ANIM0);
        E50_FLOOR9 = e->hop9 == a || !e->hop9 ? 0 : -0x120000;
        if (e->vy9 > 0 && e->y9 > E50_FLOOR9)
            e->y9 = E50_FLOOR9;
        a = x014_hit_count(EF_SIDE0, EF_ANIM0);
        n = e->hop9;
        if (n == a) {
            e->last9 = 1;
            F32(EF_FAR, 36) = e->y9;
            e->done = e->y9 >= E50_FLOOR9;
        } else if (n > 0)
            F32(EF_FAR, 36) = e->y9;
    }
    if (ef_variant == 8) {
        x014_model_pt(EF_SIDE0, 9, p8);
        p8[2] += 0xA0000;
        if (E50_HIT) {
            if (++e->hop8 == 1) {
                /* the first: the target's middle and top from its bounds */
                e->vy8 = -0x80000;
                s1st_15676();
                e50_bounds((u8 *)F32(EF_FAR, 16));
                s1st_15650();
                b = E50_BOX;
                E50_MID[0] = (b->hi_x + b->lo_x) / 2;
                E50_MID[1] = (b->hi_y + b->lo_y) / 2;
                E50_MID[2] = (b->hi_z + b->lo_z) / 2;
                E50_TOP = b->hi_y;
            } else {
                e->tilt8 += 0x1000;
                e->vy8 = -0x80000;
            }
        }
        e->vy8 += e->hop8 > 1 ? 0x20000 : 0x9999;
        e->y8 += e->vy8;
        a = x014_hit_count(EF_SIDE0, EF_ANIM0);
        E50_FLOOR8 = e->hop8 == a || !e->hop8 ? 0 : -0x90000;
        if (e->vy8 > 0 && e->y8 > E50_FLOOR8)
            e->y8 = E50_FLOOR8;
        if (e->hop8 <= 2) {
            x014_model_centre(EF_FAR, E50_TRAIL[e->trail_w]);
            if (e->hop8 == 1 && E50_HIT)
                E50_MARK = e->trail_w;
            e->trail_w = (e->trail_w + 1) & 127;
        }
        if (e->hop8 > 1 && E50_HIT)
            e->trail_r = E50_MARK & 127;
        a = x014_hit_count(EF_SIDE0, EF_ANIM0);
        n = e->hop8;
        if (n == a) {
            /* the last hit: upright, down */
            e->last8 = 1;
            F16(EF_FAR, 56) = 0;
            F32(EF_FAR, 36) = e->y8;
            e->done = e->y8 >= E50_FLOOR8;
            if (E50_HIT)
                F32(EF_FAR, 40) = p8[2];
        } else {
            if (n > 1)
                F16(EF_FAR, 56) += 0x2000;
            if (e->hop8 > 0) {
                /* the target's position from a matrix: up by its height less its top, at the near side's point 9
                 * + 10 in z; from the second hit turned as the target round the first hit's centre (the trail's
                 * entry shown in debug mode) */
                s1st_15676();
                sgl_translate(0, e->y8 - E50_TOP, p8[2]);
                if (e->hop8 > 1) {
                    s1st_debug_vector(E50_TRAIL[e->trail_r], s1st_text_cell(0, 21));
                    x014_model_centre(EF_FAR, c);   /* (not used) */
                    sgl_translate(E50_TRAIL[E50_MARK][0], E50_TRAIL[E50_MARK][1], E50_TRAIL[E50_MARK][2]);
                    sgl_rot_z(F16(EF_FAR, 60));
                    sgl_rot_y(F16(EF_FAR, 58));
                    sgl_rot_x(F16(EF_FAR, 56));
                    sgl_translate(-E50_TRAIL[e->trail_r][0], -E50_TRAIL[e->trail_r][1], -E50_TRAIL[e->trail_r][2]);
                    e->trail_r = (e->trail_r + 1) & 127;
                }
                sgl_matrix_get_pos((s32 *)(EF_FAR + 32));
                s1st_15650();
            }
        }
        e->tilt8 = e->tilt8 * 7 / 8;
    }
    if (ef_variant == 7) {
        if (!e->scale_set) {
            e->scale_set = 1;
            E50_SCALE[0] = E50_SCALE_TO[0] = F32(EF_FAR, 44);
            E50_SCALE[1] = E50_SCALE_TO[1] = F32(EF_FAR, 48);
            E50_SCALE[2] = E50_SCALE_TO[2] = F32(EF_FAR, 52);
        }
        if (E50_HIT) {
            e->hit7++;
            if (e->hit7 == x014_hit_count(EF_SIDE0, EF_ANIM0) && F16(EF_FAR, 0x19E) > 0) {
                /* the last hit and the target lives (its HP): back to 1.0 */
                e->done = 0;
                e->shrink_t = 30;
            }
            E50_SCALE_TO[0] = E50_SCALE_TO[0] * 3 / 2;
            E50_SCALE_TO[2] = E50_SCALE_TO[2] * 3 / 2;
        }
        if (e->shrink_t >= 0) {
            if (e->shrink_t > 0)
                e->shrink_t--;
            if (e->shrink_t == 25) {
                E50_SCALE_TO[0] = 0x10000;
                E50_SCALE_TO[2] = 0x10000;
            }
            if (e->shrink_t <= 0)
                e->done = 1;
            a = sgl_mulfx(E50_SCALE_TO[0], 0x1999);
            E50_SCALE[0] = a + sgl_mulfx(E50_SCALE[0], 0xE666);
            a = sgl_mulfx(E50_SCALE_TO[2], 0x1999);
            E50_SCALE[2] = a + sgl_mulfx(E50_SCALE[2], 0xE666);
        } else {
            a = sgl_mulfx(E50_SCALE_TO[0], 0x8000);
            E50_SCALE[0] = a + sgl_mulfx(E50_SCALE[0], 0x8000);
            a = sgl_mulfx(E50_SCALE_TO[2], 0x8000);
            E50_SCALE[2] = a + sgl_mulfx(E50_SCALE[2], 0x8000);
        }
        x014_model_scale(EF_FAR, E50_SCALE[0], E50_SCALE[1], E50_SCALE[2]);
    }
    if ((u32)(ef_variant - 3) > 1)
        return;
    /* variants 3, 4 */
    if (E50_HIT)
        e->hit34++;
    if (e->state == 0) {
        if (!E50_HIT)
            return;
        if (ef_variant == 4) {
            F32(EF_VAR120, 0) = 0x10000;
            F8(EF_VAR120, 14) = 1;
        } else
            F32(EF_VAR120, 0) = 0x4CCC;
        e->state = 2;
    } else if (e->state == 2) {
        /* held: the target's far point at the near side's hand */
        if (ef_variant == 4) {
            x014_model_point(EF_SIDE0, 48, E50_HAND);
            x014_model_point(EF_SIDE0, 16, E50_PT);
            E50_PT[0] = 0;
        } else {
            x014_model_pt(EF_SIDE0, 17, E50_HAND);
            x014_model_pt(EF_SIDE0, 16, E50_PT);
        }
        if (F16(EF_SIDE0, 68) != 46) {
            E50_HAND[0] = E50_PT[0];
            E50_HAND[1] -= 0x20000;
            E50_HAND[2] = E50_PT[2];
        }
        ef_far_point(c);
        E50_OFF[0] = F32(EF_FAR, 32) - c[0];
        E50_OFF[1] = F32(EF_FAR, 36) - c[1];
        E50_OFF[2] = F32(EF_FAR, 40) - c[2];
        x014_model_pos(EF_FAR, E50_OFF[0] + E50_HAND[0], E50_OFF[1] + E50_HAND[1], E50_OFF[2] + E50_HAND[2]);
        if (!E50_HIT)
            return;
        if (ef_variant == 4) {
            /* put down at the last hit */
            if (e->hit34 != x014_hit_count(EF_SIDE0, EF_ANIM0))
                return;
            e->state = 4;
            x014_model_pos(EF_FAR, E50_OFF[0] + E50_HAND[0], 0, E50_OFF[2] + E50_HAND[2]);
            return;
        }
        /* thrown from where it is */
        e->state = 3;
        E50_OFF[0] += E50_HAND[0];
        E50_OFF[1] += E50_HAND[1];
        E50_OFF[2] += E50_HAND[2];
    } else if (e->state == 3) {
        /* the arc (t^2 x 0x3333 - t x 0xB998E: 168 up at t 29), down on the floor at the next hit */
        E50_HAND[0] = 0;
        E50_HAND[2] = 0;
        E50_HAND[1] = e->arc_t * e->arc_t * 0x3333 + e->arc_t * -0xB998E;
        x014_model_pos(EF_FAR, E50_OFF[0] + E50_HAND[0], E50_OFF[1] + E50_HAND[1], E50_OFF[2] + E50_HAND[2]);
        e->arc_t++;
        if (!E50_HIT)
            return;
        e->state = 4;
        x014_model_pos(EF_FAR, E50_OFF[0] + E50_HAND[0], 0, E50_OFF[2] + E50_HAND[2]);
    }
}

/* the end (stub 2): once the task says done, ef_end_fade2 and the task removed; 0 */
ORIG(0x0604C4EC) s32 e50_end(void)
{
    PC_WAIT_DECL(pcw)
    while (PC_WAIT_WHILE(pcw, "e50_end", !E50V->done))
        s1st_frame_wait(1);
    ef_end_fade2();
    s1st_task_remove((u32)ef_main_task);
    return 0;
}

/* an object's points through the matrix into the bounds */
ORIG(0x0604C534) void e50_obj_bounds(EfObj *o)
{
    E50Box *b = E50_BOX;
    s32 out[3];
    s32 *p = (s32 *)o->pts;
    u32 i;
    for (i = 0; i < (u32)o->npts; i++, p += 3) {
        sgl_transform_point(p[0], p[1], p[2], out);
        if (b->hi_x < out[0])
            b->hi_x = out[0];
        if (b->hi_y < out[1])
            b->hi_y = out[1];
        if (b->hi_z < out[2])
            b->hi_z = out[2];
        if (b->lo_x > out[0])
            b->lo_x = out[0];
        if (b->lo_y > out[1])
            b->lo_y = out[1];
        if (b->lo_z > out[2])
            b->lo_z = out[2];
    }
}

/* a model's part tree into the bounds (fx_tree_frost's walk): a part with no scale 0 gets its matrix (its position
 * unless 0, its turn, its scale), its objects (but parts of kind 48 and 0x81) and its children inside it; then its
 * next part */
ORIG(0x0604C5D8) void e50_tree_bounds(u8 *n)
{
    s32 m[12];
    u8 *p;
    if (F32(n, 56) && F32(n, 60) && F32(n, 64)) {
        s1st_15620();
        s1st_142CC(F32(n, 16), F32(n, 20), F32(n, 24));
        x014_quat_matrix(n + 96, m);
        sgl_matrix_mul(m);
        sgl_matrix_scale(F32(n, 56), F32(n, 60), F32(n, 64));
        for (p = (u8 *)F32(n, 12); p; p = (u8 *)F32(p, 8))
            if (F32(p, 4) && F8(p, 0) != 48 && F8(p, 0) != 0x81)
                e50_obj_bounds((EfObj *)F32(p, 4));
        if (F32(n, 4))
            e50_tree_bounds((u8 *)F32(n, 4));
        s1st_15650();
    }
    if (F32(n, 8))
        e50_tree_bounds((u8 *)F32(n, 8));
}

/* a model's bounds after the matrix (from -10000 / 10000) and their size */
ORIG(0x0604C698) void e50_bounds(u8 *n)
{
    E50Box *b = E50_BOX;
    b->hi_z = b->hi_y = b->hi_x = -0x27100000;
    b->lo_x = b->lo_y = b->lo_z = 0x27100000;
    e50_tree_bounds(n);
    E50_SIZE[0] = b->hi_x - b->lo_x;
    E50_SIZE[1] = b->hi_y - b->lo_y;
    E50_SIZE[2] = b->hi_z - b->lo_z;
}
