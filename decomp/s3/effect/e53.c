/* The specials' effect type 10 (EFFECT.BIN block 53, 6 specials: variant 2 Lightning; 3 Thunder Array, Thunder Blow,
 * Thunder Fall, Thunder Shock, Thunder Storm; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): block
 * 48's Bolt cut down. No magic circle: the start waits for the near side's hit (ef_hit_wait), makes the strips
 * (fx_strips_init4, their colours fx_pal_glow: the upper half red with variant 2, cyan with 3), the six bolts
 * (fx_bolts6_init), the lights and the far side's colour ramps (fx_ramp_bolt). Every frame: the near side's +0x100
 * set, the scene's light orbiting the target (100 out, 50 up); from the near side's cast (its +0xEE; its +0xF1 is set
 * then) six bolts zigzag down onto the target, growing 4 segments a frame and smoothed (fx_bolts6), and 40 in 100
 * frames a white flash (64-191; 60 in 100 of them with the crackle, ef_sound_every(0x248, 10)). Block 48's
 * ring of 9 spokes and its four waving arcs (17 pairs of points) are set up at the start and moved every frame but
 * never drawn. The variant (ef_variant = variant + 1: 3 or 4) only picks the colours here (the spokes' variant 1 case
 * is never run). The end (stub 2) is fx_end_wait30. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604C644: the start ran (once only) */
    u8 bolts_on;                    /* 0x0604C645: the near side's cast came (its +0xEE): the bolts and flashes */
    s32 orbit_t;                    /* 0x0604C648: the scene's light orbiting the target (+2 a frame) */
    s32 wave_t;                     /* 0x0604C64C: the arcs' wave */
    s32 ring_t;                     /* 0x0604C650: the ring's frame, 0-9 (new random spokes at 0) */
} E53Vars;
#define E53V            ((E53Vars *)0x0604C644)

#define E53_STRIP_ATTR  ((EfAttr *)0x0604C590)      /* fx_strips_init4's 8 attributes: the strips' handles */
#define E53_RING_A      ((s32 *)0x0604CB44)         /* the ring's 9 spokes: angles */
#define E53_RING_DA     ((s16 *)0x0604CB6C)         /* their turn (x 32) */
#define E53_RING_R      ((s32 *)0x0604CB84)         /* their lengths */
#define E53_RING_DR     ((s32 *)0x0604CBAC)         /* their growth (x 8) */
#define E53_RING_OBJ    ((EfObj *)0x0604CD60)
#define E53_ARC_PTS     ((s32 (*)[3])0x0604CF40)    /* 4 arcs x 64 points (34 used) */
#define E53_ARC_ATTR    ((EfAttr *)0x0604DB40)      /* 16 */
#define E53_DIST        (*(s32 *)0x0604DC00)        /* from the near side to the target at the start (not read) */
#define E53_RING_ATTR   ((EfAttr *)0x0604DC10)      /* 8 */
#define E53_RING_POLY   ((EfPoly *)0x0604DC70)      /* 8 */
#define E53_ARC_OBJ     ((EfObj *)0x0604E8A0)       /* 4 arcs */
#define E53_ARC_POLY    ((EfPoly *)0x0604E8F0)      /* 16 */
#define E53_RING_PTS    ((s32 (*)[3])0x0604EA30)    /* 9 spokes x 2 points */

/* the effect's start (stub 0; once): ef_hit_wait with X014's effect code, the strips, the distance to the target; the
 * ring (9 x 2 points 30 apart, 8 quads), the four arcs (34 points, 16 quads), the bolts; the lights, the colour ramps.
 * -1 if it ran already */
ORIG(0x0604BBF8) s32 e53_start(void)
{
    E53Vars *e = E53V;
    s32 i, j, a, r, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (e->started)
        return -1;
    e->started = 1;
    ef_hit_wait(EF_CODE);
    fx_strips_init4();
    E53_DIST = fx_dist(ef_mid, ef_centre);
    for (i = 0, q = E53_RING_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E53_RING_OBJ;
    o->pts = (u32)E53_RING_PTS;
    o->npts = 18;
    o->polys = (u32)E53_RING_POLY;
    o->npolys = 8;
    o->attrs = (u32)E53_RING_ATTR;
    for (i = 0, t = E53_RING_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E53_STRIP_ATTR[i].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, r = 0; i <= 8; i++, r += 0x1E0000)
        for (j = 0, a = 0; j <= 1; j++, a += 0x800) {
            E53_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E53_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
            E53_RING_PTS[2 * i + j][2] = 0;
        }
    for (i = 0, q = E53_ARC_POLY; i <= 15; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    for (i = 0, o = E53_ARC_OBJ; i <= 3; i++, o++) {
        o->pts = (u32)&E53_ARC_PTS[i * 64];
        o->npts = 34;
        o->polys = (u32)E53_ARC_POLY;
        o->npolys = 16;
        o->attrs = (u32)E53_ARC_ATTR;
    }
    for (i = 0, t = E53_ARC_ATTR; i <= 15; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E53_STRIP_ATTR[i / 4].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    fx_bolts6_init();
    ef_light_rgb(0xB333, 0xB333, 0xB333);
    ef_light_set(0x6666, 0x6666, 0x6666);
    ef_ramps_fn(fx_ramp_bolt);
    return 0;
}

/* the frame task: the near side's +0x100 set; with the bolts on, 40 in 100 frames a white flash (64-191; 60 in 100 of
 * them with the crackle); the scene's light orbiting the target (100 out, 50 up); the arcs' points (17 pairs, z 0.5
 * apart, x and y waving by sines of sines within 5.0 j, 5.0 (16 - j) from the middle on); the ring's spokes (as block
 * 48's: every 10 frames new random angles, turns, lengths and growth, else turned and grown; with variant 1 spoke i
 * from the ring's frame i on); neither drawn. Then the camera's matrix, the bolts on from the near side's cast, and
 * the bolts drawn. (The original sets the flash's colour to -70 first, overwritten on every path, and works out
 * (ring frame + 1) x 0x1999 > 0xFFFF after the spokes' angles without using it.) */
ORIG(0x0604BE94) void e53_main_task(void)
{
    E53Vars *e = E53V;
    s16 rgb[3];
    s32 n, i, j, k, x, y, z, a, h, r, ph;
    s32 (*p)[3];
    F8(EF_SIDE0, 0x100) = 1;
    n = 0;
    if (e->bolts_on && s1st_random(100) <= 39) {
        n = (sgl_rand16() & 127) + 64;
        if (s1st_random(100) <= 59)
            ef_sound_every(0x248, 10);
    }
    rgb[0] = n;
    rgb[1] = n;
    rgb[2] = n;
    s1st_fade(95, 1, rgb);
    F32(EF_SCENE, 12) = ef_mid[0] + sgl_mulfx(sgl_sin((s16)(e->orbit_t << 12)), 0x640000);
    F32(EF_SCENE, 16) = -0x320000;
    F32(EF_SCENE, 20) = ef_mid[2] + sgl_mulfx(sgl_cos((s16)(e->orbit_t << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    e->orbit_t += 2;
    for (k = 0; k <= 3; k++) {
        ph = k * 16;
        p = &E53_ARC_PTS[k * 64];
        for (j = 0; j <= 16; j++) {
            z = sgl_mulfx(j << 16, 0x8000);
            if (!j) {
                x = 0;
                y = 0;
            } else {
                r = (j >= 8 ? 16 - j : j) * 0x50000;
                x = sgl_mulfx(sgl_sin((s16)sgl_sin((s16)(-e->wave_t * (ph + 0x300) + j * (ph + 0x200)))), r);
                y = sgl_mulfx(sgl_sin((s16)sgl_sin((s16)(-e->wave_t * (ph + 0x250) + j * (ph + 0x180)))), r);
            }
            p[2 * j][0] = x;
            p[2 * j][1] = y;
            p[2 * j][2] = z;
            a = (s16)sgl_atan2(x, y);
            h = s1st_div(0x10000, k + 1);
            p[2 * j + 1][0] = x + sgl_mulfx(sgl_cos(a), h);
            p[2 * j + 1][1] = y + sgl_mulfx(sgl_sin(a), h);
            p[2 * j + 1][2] = z;
        }
    }
    e->wave_t++;
    for (i = 0; i <= 8; i++) {
        if (!e->ring_t) {
            r = sgl_rand16() & 0xFFF;
            E53_RING_A[i] = r;
            E53_RING_DA[i] = sgl_mulfx(sgl_rand16(), 0x7FF - r);
        } else
            E53_RING_A[i] += (s16)(E53_RING_DA[i] / 32);
        for (j = 0, a = 0; j <= 1; j++, a += 0x200) {
            if (!e->ring_t) {
                E53_RING_R[i] = sgl_rand16() * 40 + i * 0x140000;
                E53_RING_DR[i] = sgl_rand16();
            } else
                E53_RING_R[i] += E53_RING_DR[i] / 8;
            if (ef_variant != 1 || e->ring_t >= i) {
                E53_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)(E53_RING_A[i] + a)), E53_RING_R[i]);
                E53_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)(E53_RING_A[i] + a)), E53_RING_R[i]);
            } else {
                E53_RING_PTS[2 * i + j][0] = E53_RING_PTS[2 * i + j - 2][0];
                E53_RING_PTS[2 * i + j][1] = E53_RING_PTS[2 * i + j - 2][1];
            }
            E53_RING_PTS[2 * i + j][2] = 0;
        }
    }
    e->ring_t = (e->ring_t + 1) % 10;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (F8(EF_SIDE0, 0xEE)) {
        e->bolts_on = 1;
        F8(EF_SIDE0, 0xF1) = 1;
    }
    if (e->bolts_on)
        fx_bolts6();
    s1st_15650();
}
