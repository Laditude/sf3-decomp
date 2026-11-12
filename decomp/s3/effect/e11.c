/* EFFECT.BIN block 11 (tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the spells Captured by Whip
 * (0x3A) and Fake Charm (0x3B), one level each, and the specials' effect type 21: ef_variant 1 Butterfly Dance, 2 Fairy
 * Soul. The spells (level 0) run as ef_variant 1, so all three of those look the same; ef_variant tells the rest apart:
 *
 * - 1 (Captured by Whip, Fake Charm, Butterfly Dance): a swarm of 16 butterflies on an 8 x 8 texture (127 + 2(16 - row -
 *   column)) through a purple ramp (CRAM 0x180, e11_ramp: red and blue i, green i - 8), lit half, round the target
 *   (ef_view kind 1); a fade to (0x80, 0, 0x80) at the near side's first hit (+0xF7).
 * - 2 (Fairy Soul): the butterflies on the first of two flickering 64 x 124 textures (fx_dsp_flicker2) through block
 *   54's wind colours (e11_pal, 24 rather than 32: 32 - |24 sin| in red and green, 5 less in blue; cycled once at the
 *   start, not every frame), lit full, round the near side (kind 0); a fade to (0x80, 0x80, 0) at its first hit.
 *
 * The butterflies: two triangle wings each (2 x 2 from the body, 30 degrees up), sized 0.5 to 1.2 (i % 8), each with a
 * position that wanders (+-0.5 a frame on each axis), a heading that drifts and a flap (+-45 degrees, 0x1800 and a
 * random up to 0x800 a frame). From the moment they are shown (ef_variant 1: the near side's first hit frame (+0xEE),
 * later ones set its +0xF1 to 2; 2: its +0xEA or a hit frame, each adding one to +0xF1) the swarm is drawn six times,
 * 5 apart in x (-5 to 20), each copy turning at its own speed, growing in over 10 frames; once the near side's hit
 * frames reach its animation's hits (x014_hit_count) the swarm flies off along z, 10 a frame. The start (stub 0, once)
 * keeps the far side's position, waits for the hit (ef_hit_wait) and makes the textures and the objects (with block
 * 54's debris, twelve kites that nothing in this block draws, and the 64 quads of fx_quads64_init; the block's
 * fx_gusts64 is never called). The end (stub 2): the frame task removed, white light, ef_end_fade2. No sound.
 *
 * ef_variant 4 (nothing plays it: no spell level or special variant reaches it) is a different effect: a purple fade at
 * the start, then a trail of 32 drops (X014's drop texture, 10 x 10) behind a head at the near side, each following
 * the one before (0.9 of the way a frame), larger towards the head; the camera fitted to both sides and the near side's
 * camera point, pitched down and turning; the near side's hits set +0xF1 to 1. At the end (30 frames more) the head
 * circles the target (radius 10, bobbing) with the trail in its steps, drawn at 29/30 size: the end's flag only ever
 * holds 1, so the shrink (30 - flag) never runs on. e11_pal's variant-4 ramp is likewise never used. */
#include "effect.h"

typedef struct {
    u8 shown;                       /* 0x0604CC2C: the swarm shown */
    s32 spin;                       /* 0x0604CC30: its frames drawn */
    s32 rise;                       /* 0x0604CC34: its frames flying off (-1: not yet) */
    s32 hits;                       /* 0x0604CC38: the near side's hit frames (+0xEE) since shown */
    s32 end;                        /* 0x0604CC3C: (variant 4) the end begun */
    s32 drop_hits;                  /* 0x0604CC40: (variant 4) the near side's +0xF7 frames (read by nothing) */
    s32 drop_t;                     /* 0x0604CC44: (variant 4) the frames (read by nothing) */
    s16 yaw;                        /* 0x0604CC48: (variant 4) the camera's heading */
    u8 yaw_set;                     /* 0x0604CC4A */
    s32 reset;                      /* 0x0604CC4C: (variant 4) the trail to be put at the near side (1 at first) */
    s32 ang;                        /* 0x0604CC50: (variant 4) the head's angle round the target */
    u8 started;                     /* 0x0604CC54: the start ran (once only) */
    s32 gust_slot, gust_t, pad60;   /* 0x0604CC58, 0x0604CC5C: fx_gusts64's (lib_fx.c) */
    s32 hit1, hit2;                 /* 0x0604CC64, 0x0604CC68: the near side's +0xF7 frames (ef_variant 1, 2) */
    s32 light_t;                    /* 0x0604CC6C: a pulse (+0x900 a frame; its colour offset is not used) */
} E11Vars;
#define E11V            ((E11Vars *)0x0604CC2C)

/* a butterfly: its two wings' polygons (points 5i, 5i + 1 and 5i + 2, 5i + 3, each to the body 5i + 4), their normals
 * holding its position, flap and heading */
typedef struct { s32 pos[3]; u16 v[4]; s32 flap, head, zero; u16 v2[4]; } E11Bfly;
typedef struct { s32 v[3]; s32 t; } E11Drop;    /* (variant 4) a drop of the trail: its position, frames (to 30) */

#define E11_PAL_POS     (*(s32 *)0x0604CB88)        /* e11_pal(1)'s cycle position */
#define E11_JOB_FLICK   0x0604CB8C                  /* the textures' flicker (17; fx_dsp_flicker2) */
#define E11_JOB_A       0x0604CBB4                  /* texture A's (34; +48 its VDP1 address) */
#define E11_JOB_B       0x0604CBF0                  /* texture B's */
#define E11_TEX_A       ((u16 *)0x0604D1E0)         /* texture A (64 x 124), its upper 120 rows, 4 strips of 31 */
#define E11_TEX_B       ((u16 *)0x0604D1F0)         /* texture B, the same */
#define E11_CYCLED      ((u16 *)0x0604D200)         /* the wind colours' indices, cycled (the flicker's) */
#define E11_PAL         ((u16 *)0x0604D300)         /* the wind colours (CRAM 0x180) */
#define E11_RAMP        ((u16 *)0x0604F400)         /* the purple ramp (CRAM 0x180) */
#define E11_DEBRIS_PTS  ((s32 (*)[3])0x0604F4A0)    /* 12 pieces x 4 points */
#define E11_SMALL_TEX   (*(s32 *)0x0604F6E0)        /* the 8 x 8 texture (fx_quads64_init's too) */
#define E11_BFLY        ((E11Bfly *)0x0604F6F0)     /* 16 */
#define E11_DROP_OBJ    ((EfObj *)0x0604F970)
#define E11_DEBRIS_OBJ  ((EfObj *)0x0604F990)
#define E11_DROP_ATTR   ((EfAttr *)0x0604F9B0)
#define E11_BFLY_ATTR   ((EfAttr *)0x0604F9C0)      /* 32 */
#define E11_DROP_POLY   ((EfPoly *)0x0604FB40)
#define E11_DEBRIS_POLY ((EfPoly *)0x0604FB60)      /* 12 */
#define E11_TRAIL       ((E11Drop *)0x0604FC50)     /* 32, the head first */
#define E11_DROP_PTS    ((s32 (*)[3])0x0604FE50)    /* 4 */
#define E11_BFLY_PTS    ((s32 (*)[3])0x0604FE80)    /* 80 */
#define E11_TARGET_POS  ((s32 *)0x06050A40)         /* the far side's position at the start (not read) */
#define E11_BFLY_OBJ    ((EfObj *)0x06050A50)
#define E11_DEBRIS_ATTR ((EfAttr *)0x06050A70)      /* 12 */

#define E11_TARGET(m)   ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */
#define E11_ABS(x)      ((x) >= 0 ? (x) : -(x))     /* (the original's evaluates x twice) */

/* the wind colours (e54_pal's with 24 for 32). cycle 0: 128 to CRAM 0x180, i (with variant 4: 127 down to 64, then 64
 * up) as a sine's angle (i << 10): 32 - |24 sin| in red and green, 5 less in blue; all three 0 black. cycle 1: the
 * indices from the cycle position on, (0x80 + k) in both bytes where colour k isn't black, else 0 */
ORIG(0x0604B0AC) void e11_pal(s32 cycle)
{
    s32 i, k, v, b, g, r, c;
    if (!cycle) {
        for (i = 0; i <= 127; i++) {
            k = ef_variant == 4 ? (i > 63 ? i : 127 - i) : i;
            k = (s16)(k << 10);
            v = 32 - E11_ABS(sgl_mulfx(24, sgl_sin(k)));
            g = b = v;
            r = v - 5;
            if (b > 31)
                b = 31;
            if (b < 0)
                b = 0;
            if (v > 31)
                g = 31;
            if (g < 0)
                g = 0;
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            c = (r & 31) << 10 | (g & 31) << 5 | (b & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            E11_PAL[i] = c;
        }
        s1st_cram_queue((u32)E11_PAL, 0x180, 0x80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        k = (i + E11_PAL_POS) & 127;
        E11_CYCLED[i] = E11_PAL[k] ? (k | 0x80) << 8 | (k | 0x80) : 0;
    }
}

/* 32 colours to CRAM 0x180 (fx_ramp_wind's with blue and green swapped): black, then red and blue i, green i - 8 */
ORIG(0x0604B350) void e11_ramp(void)
{
    s32 i, g;
    E11_RAMP[0] = 0;
    for (i = 1; i <= 31; i++) {
        g = i - 8;
        if (g < 0)
            g = 0;
        E11_RAMP[i] = (i & 31) << 10 | (g & 31) << 5 | (i & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E11_RAMP, 0x180, 32);
}

/* the debris (e54_debris_init's but from ef_variant 2 up, and cycling the wind colours once): (ef_variant 2 up) the wind
 * colours, textures A and B (64 x 124) and their DSP jobs (the flicker), each's upper 120 rows and 4 strips of 31 rows;
 * (else) the purple ramp and an 8 x 8 texture from a table (127 + 2(16 - row - column)). 12 quads at order 70 (texture
 * A's strips, else the small one) over 12 pieces of 4 points: a kite at a random angle a (its ends at a and a + 30
 * degrees, the middle two at a + 10 degrees: the odd pieces' 0.4 up and down, the even ones' 0.3 out and 0.4 in), 5 + 20
 * random out, up to 2 random down. (Nothing in this block draws them.) */
ORIG(0x0604B3AC) void e11_debris_init(void)
{
    u8 tex[64];
    s32 i, j, k, q, a, h, r, b;
    EfPoly *pl;
    EfAttr *t;
    EfObj *o;
    s32 *p;
    if (ef_variant > 1) {
        e11_pal(0);
        e11_pal(1);
        E11_TEX_A[0] = ef_handle_new();
        s1st_tex_set(E11_TEX_A[0], 64, 124, 2, 0, 16);
        E11_TEX_B[0] = ef_handle_new();
        s1st_tex_set(E11_TEX_B[0], 64, 124, 2, 0, 16);
        F32(E11_JOB_A, 48) = s1st_tex_addr(E11_TEX_A[0]);
        F32(E11_JOB_B, 48) = s1st_tex_addr(E11_TEX_B[0]);
        ef_dsp_new(17, E11_JOB_FLICK, (u32)fx_dsp_flicker2, 1);
        s1st_dsp_job_chain(34, E11_JOB_A, 0);
        s1st_dsp_job_chain(34, E11_JOB_B, 0);
        E11_TEX_A[1] = ef_handle_new();
        ef_tex_part(E11_TEX_A[1], E11_TEX_A[0], 0, 120, 2);
        E11_TEX_B[1] = ef_handle_new();
        ef_tex_part(E11_TEX_B[1], E11_TEX_B[0], 0, 120, 2);
        for (i = 0; i <= 3; i++) {
            E11_TEX_A[2 + i] = ef_handle_new();
            ef_tex_part(E11_TEX_A[2 + i], E11_TEX_A[0], i * 31, 31, 2);
        }
        for (i = 0; i <= 3; i++) {
            E11_TEX_B[2 + i] = ef_handle_new();
            ef_tex_part(E11_TEX_B[2 + i], E11_TEX_B[0], i * 31, 31, 2);
        }
    } else {
        e11_ramp();
        for (i = 0, k = 0; i <= 7; i++)
            for (j = 0; j <= 7; j++, k++)
                tex[k] = (16 - (i + j)) * 2 + 127;
        E11_SMALL_TEX = ef_handle_new();
        s1st_tex_set(E11_SMALL_TEX, 8, 8, 2, (u32)tex, 16);
    }
    for (i = 0, pl = E11_DEBRIS_POLY; i <= 11; i++, pl++) {
        pl->v[0] = 4 * i;
        pl->v[1] = 4 * i + 1;
        pl->v[2] = 4 * i + 3;
        pl->v[3] = 4 * i + 2;
    }
    o = E11_DEBRIS_OBJ;
    o->pts = (u32)E11_DEBRIS_PTS;
    o->npts = 48;
    o->polys = (u32)E11_DEBRIS_POLY;
    o->npolys = 12;
    o->attrs = (u32)E11_DEBRIS_ATTR;
    for (i = 0, t = E11_DEBRIS_ATTR; i <= 11; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = ef_variant > 1 ? E11_TEX_A[2 + i % 4] : E11_SMALL_TEX;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, q = 0; i <= 11; i++) {
        a = sgl_rand16();
        h = -sgl_rand16() * 2;
        r = sgl_rand16() * 20 + 0x50000;
        b = (s16)(a + 0x71C);
        for (j = 0; j <= 3; j++, q++) {
            p = E11_DEBRIS_PTS[q];
            if (!j || j == 3) {
                p[0] = sgl_mulfx(sgl_cos(j ? (s16)(a + 0x1555) : (s16)a), r);
                p[2] = sgl_mulfx(sgl_sin(j ? (s16)(a + 0x1555) : (s16)a), r);
                p[1] = h;
            } else if (i & 1) {
                p[0] = sgl_mulfx(sgl_cos(b), r);
                p[2] = sgl_mulfx(sgl_sin(b), r);
                p[1] = j == 1 ? h + 0x6666 : h - 0x6666;
            } else {
                p[0] = sgl_mulfx(sgl_cos(b), j == 1 ? r + 0x4CCC : r - 0x6666);
                p[2] = sgl_mulfx(sgl_sin(b), j == 1 ? r + 0x4CCC : r - 0x6666);
                p[1] = h;
            }
        }
    }
}

/* the butterflies: 16, each at a random point (+-20 across, up to 40 up), a random flap and heading, two wings (5i,
 * 5i + 1, 5i + 4 twice; 5i + 2, 5i + 3, 5i + 4 twice); one object of their 80 points (zeroed) and 32 polygons at order
 * 71, on the small texture with ef_variant 1, else texture A */
ORIG(0x0604B98C) void e11_bfly_init(void)
{
    s32 i, v;
    E11Bfly *f;
    EfAttr *t;
    EfObj *o = E11_BFLY_OBJ;
    for (i = 0, f = E11_BFLY; i <= 15; i++, f++) {
        v = (s16)(i * 5);
        f->pos[0] = (sgl_rand16() - 0x8000) * 40;
        f->pos[1] = -sgl_rand16() * 40;
        f->pos[2] = (sgl_rand16() - 0x8000) * 40;
        f->v[0] = v;
        f->v[1] = v + 1;
        f->v[2] = v + 4;
        f->v[3] = v + 4;
        f->flap = sgl_rand16();
        f->head = sgl_rand16();
        f->zero = 0;
        f->v2[0] = v + 2;
        f->v2[1] = v + 3;
        f->v2[2] = v + 4;
        f->v2[3] = v + 4;
    }
    o->pts = (u32)E11_BFLY_PTS;
    o->npts = 80;
    o->polys = (u32)E11_BFLY;
    o->npolys = 32;
    o->attrs = (u32)E11_BFLY_ATTR;
    for (i = 0, t = E11_BFLY_ATTR; i <= 31; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = ef_variant == 1 ? E11_SMALL_TEX : (s16)E11_TEX_A[0];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 79; i++) {
        E11_BFLY_PTS[i][0] = 0;
        E11_BFLY_PTS[i][1] = 0;
        E11_BFLY_PTS[i][2] = 0;
    }
}

/* the butterflies each frame (the matrix at ef_view's): each wanders, is placed (size 0.5 + 0.1 (i % 8), its heading,
 * 30 degrees up) and its wings' points worked out (flapped by +-sin(flap) / 8), its flap and heading moved on. Then
 * whether they are shown (ef_variant 2: the near side's +0xEA, or a hit frame (+0xEE) adding one to its +0xF1; else the
 * first hit frame, later ones setting +0xF1 to 2); once shown, its hit frames counted, the flight off begun at the
 * animation's last hit, and the swarm drawn six times (5 apart in x, each turning at its own speed, grown in over 10
 * frames, flown off along z 10 a frame) */
ORIG(0x0604BAEC) void e11_bfly_draw(void)
{
    E11Vars *e = E11V;
    E11Bfly *f;
    s32 i, s, a, x;
    s32 (*p)[3];
    u8 *m;
    for (i = 0, f = E11_BFLY; i <= 15; i++, f++) {
        s = (i % 8) * 0x1999 + 0x8000;
        f->pos[0] += sgl_rand16() - 0x8000;
        f->pos[1] += sgl_rand16() - 0x8000;
        f->pos[2] += sgl_rand16() - 0x8000;
        s1st_15676();
        sgl_translate(f->pos[0], f->pos[1], f->pos[2]);
        sgl_matrix_scale(s, s, s);
        sgl_rot_y((s16)f->head);
        sgl_rot_x(0x1555);
        s1st_15620();
        sgl_rot_z((s16)(sgl_sin((s16)f->flap) / 8));
        p = &E11_BFLY_PTS[5 * i];
        sgl_transform_point(0, 0, 0, p[4]);
        sgl_transform_point(0x20000, 0, 0x20000, p[0]);
        sgl_transform_point(0x20000, 0, -0x20000, p[1]);
        s1st_15650();
        sgl_rot_z((s16)(-sgl_sin((s16)f->flap) / 8));
        sgl_transform_point(-0x20000, 0, 0x20000, p[2]);
        sgl_transform_point(-0x20000, 0, -0x20000, p[3]);
        s1st_15650();
        f->flap += 0x1800 + sgl_rand16() / 32;
        f->head += (sgl_rand16() - 0x8000) / 16;
    }
    m = EF_SIDE0;
    if (ef_variant == 2) {
        if (F8(m, 0xEA))
            e->shown = 1;
        if (F8(m, 0xEE)) {
            F8(m, 0xF1)++;
            e->shown = 1;
        }
    } else if (F8(m, 0xEE)) {
        if (e->shown)
            F8(m, 0xF1) = 2;
        else
            e->shown = 1;
    }
    if (!e->shown)
        return;
    if (F8(m, 0xEE)) {
        e->hits++;
        if (e->hits == x014_hit_count(m, EF_ANIM0))
            e->rise = 0;
    }
    if (e->rise >= 0)
        e->rise++;
    for (i = 0, a = 64, x = 0; i <= 5; i++, a += 0x178, x += 0x50000) {
        s = e->spin * 0x1999;
        if (s > 0x10000)
            s = 0x10000;
        s1st_15620();
        sgl_rot_y((s16)(e->spin * a + (e->spin << 10)));
        sgl_matrix_scale(s, s, s);
        sgl_translate(x - 0x50000, 0, 0);
        if (e->rise >= 0)
            sgl_translate(0, 0, e->rise * 0xA0000);
        sgl_cmd_queue_obj((u32)E11_BFLY_OBJ);
        s1st_15650();
    }
    e->spin++;
}

/* (variant 4) the drop: one 10 x 10 quad (x -5 to 5, y -8 to 2) at order 71 on X014's first drop texture */
ORIG(0x0604BE5C) void e11_drop_init(void)
{
    EfPoly *q = E11_DROP_POLY;
    EfObj *o = E11_DROP_OBJ;
    EfAttr *t = E11_DROP_ATTR;
    s32 i, j;
    q->v[0] = 0;
    q->v[1] = 1;
    q->v[2] = 3;
    q->v[3] = 2;
    o->pts = (u32)E11_DROP_PTS;
    o->npts = 4;
    o->polys = (u32)q;
    o->npolys = 1;
    o->attrs = (u32)t;
    t->flag = 1;
    t->sort = 71;
    t->tex = EF_DROP_TEX;
    t->atr = 0x14A0;
    t->col = 0x300;
    t->gou = 0;
    t->dir = 2;
    for (i = 0; i <= 1; i++)
        for (j = 0; j <= 1; j++) {
            E11_DROP_PTS[2 * i + j][0] = j * 0xA0000 - 0x50000;
            E11_DROP_PTS[2 * i + j][1] = i * 0xA0000 - 0x80000;
            E11_DROP_PTS[2 * i + j][2] = 0;
        }
}

/* (variant 4) the frame task: the camera fitted to both sides and the near side's camera point, pitched -0xE38 at a
 * heading (first the camera's own) that turns 0x100 a frame once the zoom is done, eased there; the trail put at the
 * near side once; the near side's hits (+0xF7) set its +0xF1 to 1. The 32 drops from the tail: each moves 0.9 of the way
 * to the one before (at the end all the way), the head kept at the near side (at the end circling the target: 0x2000 a
 * frame, radius 10, bobbing at a quarter of the rate); each drawn (size (32 - k) / 64, at the end x (30 - flag) / 30) */
ORIG(0x0604BF34) void e11_drops_task(void)
{
    E11Vars *e = E11V;
    s32 pt[3], pos[3];
    s32 k, j, a, s, n, k1, k2;
    E11Drop *d, *p;
    u8 *m;
    x014_fit_clear();
    ef_fit_both();
    m = EF_SIDE0;
    if (m && F8(m, 0x105)) {
        x014_cam_point(m, pt, 2);
        x014_fit_add(pt, F32(EF_SIDE0, 0x88));
    }
    if (!e->yaw_set) {
        e->yaw_set = 1;
        e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    e->drop_t++;
    x014_fit_angles(-0xE38, e->yaw);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x4CCC, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        e->yaw -= 0x100;
    }
    EF_SCENE[28] = 1;
    if (e->reset) {
        ef_near_point(pos);
        e->reset = 0;
        for (k = 0, d = E11_TRAIL; k <= 31; k++, d++) {
            d->t = -1;
            d->v[0] = pos[0];
            d->v[1] = pos[1];
            d->v[2] = pos[2];
        }
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    m = EF_SIDE0;
    if (F8(m, 0xF7)) {
        F8(m, 0xF1) = 1;
        e->drop_hits++;
    }
    for (k = 31, d = &E11_TRAIL[31]; k >= 0; k--, d--) {
        if (!k) {
            if (e->end) {
                e->ang += 0x2000;
                ef_far_point(pos);
                E11_TRAIL[0].v[0] = sgl_sin((s16)e->ang) * 10 + pos[0];
                E11_TRAIL[0].v[1] = sgl_sin((s16)(e->ang / 4)) * 10 + pos[1];
                E11_TRAIL[0].v[2] = sgl_cos((s16)e->ang) * 10 + pos[2];
            } else
                ef_near_point(E11_TRAIL[0].v);
        } else {
            p = d - 1;
            k1 = e->end ? 0 : 0x1999;
            k2 = e->end ? 0x10000 : 0xE666;
            for (j = 0; j <= 2; j++) {
                a = sgl_mulfx(d->v[j], k1);
                d->v[j] = a + sgl_mulfx(p->v[j], k2);
            }
        }
        if (e->end) {
            n = 30 - e->end;
            if (n < 0)
                n = 0;
            s = sgl_mulfx(((32 - k) << 10) * n, 0x888);
        } else
            s = (32 - k) << 10;
        s1st_15620();
        sgl_translate(d->v[0], d->v[1], d->v[2]);
        s1st_scale_diag(s, s, s);
        sgl_cmd_queue_obj((u32)E11_DROP_OBJ);
        s1st_15650();
        if (++d->t > 30)
            d->t = -1;
    }
    s1st_15650();
}

/* the effect's start (stub 0; once): the far side's position kept (when its model shows), ef_hit_wait with X014's
 * effect code; (variant 4) a fade to (0x80, 0, 0x80) and the drop, (else) the debris, the 64 quads and the
 * butterflies; the scene's +33 set. -1 if it ran already */
ORIG(0x0604C2C4) s32 e11_start(void)
{
    s16 rgb[3];
    u8 *m;
    if (E11V->started)
        return -1;
    E11V->started = 1;
    m = EF_SIDE1;
    if (E11_TARGET(m)) {
        E11_TARGET_POS[0] = F32(EF_FAR, 32);
        E11_TARGET_POS[1] = F32(EF_FAR, 36);
        E11_TARGET_POS[2] = F32(EF_FAR, 40);
    }
    ef_hit_wait(EF_CODE);
    if (ef_variant == 4) {
        rgb[0] = 0x80;
        rgb[1] = 0;
        rgb[2] = 0x80;
        s1st_fade(95, 15, rgb);
        e11_drop_init();
    } else {
        e11_debris_init();
        fx_quads64_init();
        e11_bfly_init();
    }
    EF_SCENE[33] = 1;
    return 0;
}

/* the frame task (variant 4: e11_drops_task): at the near side's first frame with +0xF7 a fade (ef_variant 1 to (0x80,
 * 0, 0x80), 2 to (0x80, 0x80, 0)); the light (full with ef_variant 2 up, else half); the view at the target (ef_variant
 * 1) or the near side turned to the other (ef_view), the butterflies */
ORIG(0x0604C810) void e11_main_task(void)
{
    E11Vars *e = E11V;
    s16 rgb[3];
    if (ef_variant == 4) {
        e11_drops_task();
        return;
    }
    if (ef_variant == 1 && F8(EF_SIDE0, 0xF7) && ++e->hit1 == 1) {
        rgb[0] = 0x80;
        rgb[1] = 0;
        rgb[2] = 0x80;
        s1st_fade(95, 15, rgb);
    }
    if (ef_variant == 2 && F8(EF_SIDE0, 0xF7) && ++e->hit2 == 1) {
        rgb[0] = 0x80;
        rgb[1] = 0x80;
        rgb[2] = 0;
        s1st_fade(95, 15, rgb);
    }
    /* (a colour offset worked out but never used) */
    rgb[0] = 10;
    rgb[1] = -12;
    rgb[2] = -12;
    rgb[0] = rgb[1] = rgb[2] = sgl_mulfx(sgl_sin((s16)e->light_t), 64) + 64;
    (void)rgb;
    if (ef_variant > 1)
        ef_light_set(0x10000, 0x10000, 0xCCCC);
    else
        ef_light_set(0x8000, 0x8000, 0x6666);
    e->light_t += 0x900;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(ef_variant == 1, 1);
    e11_bfly_draw();
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): (variant 4) the end's flag set and 30 frames; the frame task removed, a frame, the light back to
 * white, ef_end_fade2; 0 */
ORIG(0x0604C9A8) s32 e11_end(void)
{
    if (ef_variant == 4) {
        E11V->end = 1;
        s1st_frame_wait(30);
    }
    s1st_task_remove((u32)ef_main_task);
    s1st_frame_wait(1);
    ef_light_rgb(0x10000, 0x10000, 0x10000);
    ef_light_set(0x10000, 0x10000, 0x10000);
    ef_end_fade2();
    return 0;
}
