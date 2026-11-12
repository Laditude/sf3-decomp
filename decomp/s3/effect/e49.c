/* The specials' effect type 16 (EFFECT.BIN block 49, 2 specials: variant 0 Sniper Bolt, variant 3 Drill Smash;
 * tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): block 53's Thunder cut down to one spiral. The
 * start is block 53's (e53_start) with one arc of 33 point pairs (66 points, 32 quads, one object) in place of the
 * four arcs: ef_hit_wait, the strips (fx_strips_init4), the ring of 9 spokes and its quads (set up, never drawn here),
 * the bolts (fx_bolts6_init, never run), the lights and the far side's colour ramps (fx_ramp_bolt).
 * Every frame: the scene's light orbits the target (100 out, 50 up) as in block 53; with the state on (the near side's
 * +0xF7 flag turns it on and off) 40 in 100 frames a white flash (64-191); the spiral is rebuilt, a cone round the
 * z axis: point pair j (z = j x 4.0) has the inner point at radius sqrt(z) (angle j x 0x800) and the outer point
 * 0x3333 / (arc + 1) further out along the line from the axis (angle of the point, atan2); and once the state has been
 * on a frame (2) and the far side is shown the spiral is drawn three times, turned about z by a third of a turn each
 * (and a turn every 16 frames). The state: the near side's +0xF7 (a hit) toggles 0 <-> 1, going back to 0 sets the
 * near side's +0xF1 to 2; 1 becomes 2 at the next frame. The end (stub 2) is fx_end_wait30. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604C554: the start ran (once only) */
    s8 state;                       /* 0x0604C555: 0 off; 1 just on; 2 on (the flash and the drawing) */
    s16 pad;
    s32 orbit_t;                    /* 0x0604C558: the scene's light orbiting the target (+2 a frame) */
    s32 frames;                     /* 0x0604C55C: counted, not read */
    s32 spin_t;                     /* 0x0604C560: the drawing's turn (a frame each time drawn) */
} E49Vars;
#define E49V            ((E49Vars *)0x0604C554)

#define E49_STRIP_ATTR  ((EfAttr *)0x0604C4A0)      /* fx_strips_init4's 8 attributes: the strips' handles */
#define E49_RING_OBJ    ((EfObj *)0x0604CBE0)
#define E49_ARC_PTS     ((s32 (*)[3])0x0604CDC0)    /* 66 points */
#define E49_ARC_ATTR    ((EfAttr *)0x0604D3C0)      /* 32 */
#define E49_DIST        (*(s32 *)0x0604D540)        /* from the near side to the target at the start (not read) */
#define E49_RING_ATTR   ((EfAttr *)0x0604D550)      /* 8 */
#define E49_RING_POLY   ((EfPoly *)0x0604D5B0)      /* 8 */
#define E49_ARC_OBJ     ((EfObj *)0x0604E1E0)
#define E49_ARC_POLY    ((EfPoly *)0x0604E200)      /* 32 */
#define E49_RING_PTS    ((s32 (*)[3])0x0604E480)    /* 9 spokes x 2 points */

/* the effect's start (stub 0; once): block 53's, with the one arc. -1 if it ran already */
ORIG(0x0604BBF8) s32 e49_start(void)
{
    E49Vars *e = E49V;
    s32 i, j, a, r, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (e->started)
        return -1;
    e->started = 1;
    ef_hit_wait(EF_CODE);
    fx_strips_init4();
    E49_DIST = fx_dist(ef_mid, ef_centre);
    for (i = 0, q = E49_RING_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E49_RING_OBJ;
    o->pts = (u32)E49_RING_PTS;
    o->npts = 18;
    o->polys = (u32)E49_RING_POLY;
    o->npolys = 8;
    o->attrs = (u32)E49_RING_ATTR;
    for (i = 0, t = E49_RING_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E49_STRIP_ATTR[i].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, r = 0; i <= 8; i++, r += 0x1E0000)
        for (j = 0, a = 0; j <= 1; j++, a += 0x800) {
            E49_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E49_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
            E49_RING_PTS[2 * i + j][2] = 0;
        }
    for (i = 0, q = E49_ARC_POLY; i <= 31; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    for (i = 0, o = E49_ARC_OBJ; i <= 0; i++, o++) {
        o->pts = (u32)&E49_ARC_PTS[i * 64];
        o->npts = 66;
        o->polys = (u32)E49_ARC_POLY;
        o->npolys = 32;
        o->attrs = (u32)E49_ARC_ATTR;
    }
    for (i = 0, t = E49_ARC_ATTR; i <= 31; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E49_STRIP_ATTR[i / 4].tex;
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

/* the frame task: the flash; the scene's light orbiting the target (100 out, 50 up); the camera; the state (the near
 * side's +0xF7); the target's middle, the near side's point (fx_near_point), the camera fitted (ef_view 2, 1); the
 * spiral's 33 point pairs; and, in state 2 with the far side shown and the scene's +47 clear, the spiral drawn three
 * times, turned by (spin_t << 12) + a third of a turn x copy. (The original sets the flash's colour to -70 first,
 * overwritten on every path.) */
ORIG(0x0604BF9C) void e49_main_task(void)
{
    E49Vars *e = E49V;
    s16 rgb[3];
    s32 n, j, k, m, x, y, z, a, h, ang, zz, o1, o2, row;
    u8 *side;
    n = 0;
    if (e->state && s1st_random(100) <= 39)
        n = (sgl_rand16() & 127) + 64;
    rgb[0] = n;
    rgb[1] = n;
    rgb[2] = n;
    s1st_fade(95, 1, rgb);
    F32(EF_SCENE, 12) = ef_mid[0] + sgl_mulfx(sgl_sin((s16)(e->orbit_t << 12)), 0x640000);
    F32(EF_SCENE, 16) = -0x320000;
    F32(EF_SCENE, 20) = ef_mid[2] + sgl_mulfx(sgl_cos((s16)(e->orbit_t << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    e->orbit_t += 2;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (e->state == 1)
        e->state = 2;
    side = EF_SIDE0;
    if (F8(side, 0xF7)) {
        if (e->state) {
            F8(side, 0xF1) = 2;
            e->state = 0;
        } else
            e->state = 1;
    }
    x014_model_mid(EF_SIDE0, ef_mid);
    fx_near_point(ef_centre);
    ef_view(2, 1);
    for (k = 0, row = 0; k <= 0; k++, row += 0x600) {
        ang = 0;
        zz = 0;
        o1 = 0;
        o2 = 12;
        for (j = 0; j <= 32; j++) {
            if (!j) {
                x = 0;
                y = 0;
                z = 0;
            } else {
                z = sgl_mulfx(zz, 0x10000);
                h = sgl_sqrt8(z);
                a = (s16)ang;
                x = sgl_mulfx(sgl_sin(a), h);
                y = sgl_mulfx(sgl_cos(a), h);
            }
            *(s32 *)((u8 *)E49_ARC_PTS + o1 + row) = x;
            ((s32 *)((u8 *)E49_ARC_PTS + o1 + row))[1] = y;
            ((s32 *)((u8 *)E49_ARC_PTS + o1 + row))[2] = z;
            a = (s16)sgl_atan2(x, y);
            h = s1st_div(0x3333, k + 1);
            *(s32 *)((u8 *)E49_ARC_PTS + o2 + row) = x + sgl_mulfx(sgl_cos(a), h);
            ((s32 *)((u8 *)E49_ARC_PTS + o2 + row))[1] = y + sgl_mulfx(sgl_sin(a), h);
            ((s32 *)((u8 *)E49_ARC_PTS + o2 + row))[2] = z;
            o1 += 24;
            o2 += 24;
            ang += 0x800;
            zz += 0x40000;
        }
    }
    e->frames++;
    if (e->state == 2 && EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47)) {
        e->spin_t++;
        for (k = 0; k <= 0; k++)
            for (m = 0; m <= 2; m++) {
                s1st_15620();
                sgl_rot_z((s16)((e->spin_t << 12) + (m << 16) / 3));
                sgl_matrix_scale(0x10000, 0x10000, 0x10000);
                sgl_cmd_queue_obj((u32)&E49_ARC_OBJ[k]);
                s1st_15650();
            }
    }
    s1st_15650();
    s1st_15650();
}
