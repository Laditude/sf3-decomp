/* The spell Negative Flash (spell 0x21, levels 1-2) and the specials' effect type 13 (EFFECT.BIN block 39, 8 specials:
 * variant 0 Hypno Arrow, Laser Edge, 1 Flash Kill, 2 Seal of Sin, Unicorn Ray, 3 Das Ende, 4 Plasma Shell, 5 Heavenly
 * Light; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c). ef_variant is the spell's level (1, 2) or
 * the special's variant + 1 (1-6), so Negative Flash 1 runs as variant 1, 2 as variant 2; nothing sets 7 or 8.
 * No magic circle: the start waits for the near side's hit (ef_hit_wait) and makes block 29's ring (32 quads, 32 greys),
 * streak (8 quads, orange colours, 8 strips of a 16 x 32 texture over 128 colours at CRAM 0x100, e39_pal) and, as its
 * cone, the beam: 40 quads round 6 rings of 8 points of radius 0.5, 55.0 apart along z (a tube 275 long), the 5 24-row
 * strips of two flickering textures A and B (32 x 124, fx_dsp_flicker4) bottom up, A and B in turn, 128 fire colours at
 * CRAM 0x180 and their map; and 8 sprites (24 x 24, unpacked from the block to 0x060A8000). Only the beam and the
 * sprites are drawn (the ring and the streak never; a ring's matrix, its scale growing, is set up and dropped each
 * frame). Variants 7, 8 add the wave task, 4 sets X014's 0x0609D36A to 0x21E; the lights grey 0.7. The frame task holds
 * the near side (+0x100) and, by the variant:
 *   1, 2: at each hit frame (the near side's +0xF7) the beam is put on (its near end ef_near_point, sound 0x21E; the
 *     near side's parts of kind 48 and 0x81 get their offsets cleared first, e39_tree_zero) or off again (the hits
 *     counted, +0xF1 = 2): on from one hit to the next; its far end the far side's point, every other frame the near
 *     side's part 17 instead when it has one and no part 16.
 *   3, 5: at the first hit the beam on (sound 0x21E) to the far point; 30 frames on, the hits counted.
 *   4: bolts: at each hit (counted, +0xF1 1 then the count at the last) a free one of 32 is aimed at the far point
 *     (from the third hit put off by a random half of the far side's size, +0x80 across, +0x84 / 2 up) and lives 30
 *     frames; the newest's start is the near side's part 9; each is drawn as the beam at double size from its start, 20
 *     on, turned round; a flash at each hit (colour offsets of the block's data, in 1 then over 60 frames).
 *   6: the near side's parts 34, 35 at its cast moment (+0xEE); the far side's +0x106 cleared before it; then frame 5
 *     +0x106 set, the sparks (the 8 sprites in turn, 3.0 square, at the parts 34 and 35) and sound 0x21D; frame 17 two
 *     beams on (the parts to the far point raised by the far side's +0x84 / 4; 0.3 wide), sound 0x21E; frame 20 the
 *     camera's stage 5; frame 55 the hits counted. The camera: stages 0-3 (one more with sound 0x217 at each +0xFA)
 *     fitted round the near side's camera point at 21.0, 17.0, 13.0 and 9.0, stage 4 at 7.0 and 3.0 lower, stage 5 round
 *     both sides at X014's angles 1 and 20 degrees (a heading worked out from the camera, then 0x300 less a frame, is
 *     never used); a pitch of 0 and a half turn's heading (ef_cam_clamp), eased by 1.0.
 *   7: from the cast moment the two beams from the parts 16 and 17 (0.3 wide, the first half as long), sound 0x21E, then
 *     every 21 frames; at each step of the scene's +48 the colour ramps (e39_ramp) and the far point.
 *   8: the same as a sequence: at the cast moment the ramps and the far point; the next frame the parts and the beams,
 *     at its 40th frame X014's effect moment (export 42), at a step back of the scene's +48 the ramps, the far point and
 *     10 frames back. 7 and 8: the camera fitted round the near side (x 0.3; 8 before the cast moment 30.0 higher, x 0.5
 *     and a pitch of 5 degrees) and the far side (x 0.8; when both are shown), eased by 0.2, and a fade at the cast
 *     moment (the block's colour offset, 30 frames).
 *   Not 4, 7, 8: from the cast moment a flicker: every frame a colour offset of a random grey (0-127, 0 three times in
 *     five), every other frame variant 1 its red and blue 64 more, 2 its green, 3 its red | 128.
 * The end (stub 2): variants 7, 8 the wave task removed; ef_end_fade2. */
#include "effect.h"

typedef struct {
    u8 pad0[2];                     /* 0x0604D410 */
    u8 sparks;                      /* 0x0604D412: the sparks drawn (e39_spark_draw) */
    s32 spark_n;                    /* 0x0604D414: and their frame */
    s32 cam6;                       /* 0x0604D418: variant 6: the camera's stage */
    s32 draw;                       /* 0x0604D41C: the beam drawn */
    s16 state8;                     /* 0x0604D420: variant 8: 0, 1, then 9 and 10 in turn */
    s32 t8;                         /* 0x0604D424: and its frames */
    s16 state7;                     /* 0x0604D428: variant 7: the beams on */
    s16 state6;                     /* 0x0604D42A: variant 6: 1 from the cast moment, 2 done */
    s32 t6;                         /* 0x0604D42C: and its frames */
    s32 init4;                      /* 0x0604D430: variant 4: the bolts cleared */
    s32 cur4;                       /* 0x0604D434: the free bolt (-1: none) */
    s32 hits4;                      /* 0x0604D438: the hits */
    s32 hits35;                     /* 0x0604D43C: variants 3, 5: the hits */
    s32 t35;                        /* 0x0604D440: the frames from the first */
    s16 flash4[3];                  /* 0x0604D444: variant 4's flash: colour offsets */
    s16 back4[3];                   /* 0x0604D44A: and back */
    s16 fade78[3];                  /* 0x0604D450: variants 7, 8's fade */
    s32 flick_t;                    /* 0x0604D458: the flicker's frames */
    s32 flick_on;                   /* 0x0604D45C: the frames from the cast moment (the flicker on) */
    s32 alt12;                      /* 0x0604D460: variants 1, 2: the frames with the beam on */
    s32 drawn;                      /* 0x0604D464: (counted, not read) */
    s32 rot;                        /* 0x0604D468: the ring's turn (0-31) */
    s16 yaw6;                       /* 0x0604D46C: variant 6: a heading (not used) */
    u8 yaw6_set;                    /* 0x0604D46E */
    s32 cam8;                       /* 0x0604D470: variant 8: the cast moment seen */
} E39Vars;
#define E39V            ((E39Vars *)0x0604D410)

typedef struct {
    s32 near[3];                    /* 0x0604D964: the beam's ends */
    s32 far[3];                     /* 0x0604D970 */
    s32 p16[3];                     /* 0x0604D97C: the near side's part 16 (variant 6: 34) */
    s32 pad;
    s32 p17[3];                     /* 0x0604D98C: part 17 (35) */
    s32 scale;                      /* 0x0604D998: the ring's scale */
    s32 speed;                      /* 0x0604D99C: and its growth */
} E39Pts;
#define E39P            ((E39Pts *)0x0604D964)

typedef struct { s32 src[3]; s32 pos[3]; s32 life; } E39Bolt;    /* 28 bytes: start, target, frames (-1: free) */
#define E39_BOLT        ((E39Bolt *)0x06050930)     /* 32 */

#define E39_STRIP_JOB   0x0604D12C                  /* DSP job records: the strips' texture (34; +48 its VDP1 address) */
#define E39_STRIP_K     ((s32 *)0x0604D168)         /* 4 factors (16.16) */
#define E39_JOB_FLICK   0x0604D178                  /* the beam's textures' flicker (17; fx_dsp_flicker4) */
#define E39_JOB_A       0x0604D1A0                  /* texture A's (34; +48 its VDP1 address) */
#define E39_JOB_B       0x0604D1DC                  /* texture B's */
#define E39_SPARK_PACK  0x0604D218                  /* the sprites, packed */
#define E39_PAL         ((u16 *)0x0604D9A4)         /* e39_pal's colours (CRAM 0x100) */
#define E39_STRIP_TBL   ((s16 (*)[2])0x0604DAA4)    /* 4 rows of the factors x (0x2000 - 0x7D0 row) */
#define E39_FIRE_PAL    ((u16 *)0x0604DB64)         /* e39_pal_fire's colours (CRAM 0x180) */
#define E39_TEX_A       ((u16 *)0x0604FC64)         /* texture A's handle, [1-5] five strips of 24 rows */
#define E39_TEX_B       ((u16 *)0x0604FC74)         /* texture B's (the same) */
#define E39_RING_TEX    (*(s32 *)0x0604FDC0)        /* the ring's texture handle */
#define E39_STREAK_TEX  (*(s32 *)0x0604FDC4)        /* the streak's (8 x 1; made, not used) */
#define E39_RING_PTS    ((s32 (*)[3])0x0604FDD0)    /* 32 x 2 points */
#define E39_SPARK_TEX   ((s16 *)0x060503E0)         /* the 8 sprites' handles */
#define E39_CONE_ATTR   ((EfAttr *)0x06050410)      /* 40 */
#define E39_CONE_OBJ    ((EfObj *)0x060505F0)       /* the beam */
#define E39_RING_ATTR   ((EfAttr *)0x06050610)      /* 32 */
#define E39_STRIP_ATTR  ((EfAttr *)0x06050790)      /* 8, with the strips' handles (the streak's) */
#define E39_RING_OBJ    ((EfObj *)0x06050CB0)
#define E39_PAL_MAP     ((u16 *)0x06050CD0)         /* e39_pal's map: i in both bytes, 0 for black */
#define E39_FIRE_MAP    ((u16 *)0x06050DD0)         /* e39_pal_fire's map */
#define E39_STREAK_PTS  ((s32 (*)[3])0x06050F90)    /* 9 x 2 points */
#define E39_CONE_POLY   ((EfPoly *)0x06051070)      /* 40 */
#define E39_STRIP_TEX   (*(s16 *)0x06051390)        /* the strips' texture handle (16 x 32) */
#define E39_CONE_PTS    ((s32 (*)[3])0x060513A0)    /* 6 rings of 8 points */
#define E39_RING_POLY   ((EfPoly *)0x060515E0)      /* 32 */
#define E39_STREAK_POLY ((EfPoly *)0x06051860)      /* 8 */
#define E39_STREAK_OBJ  ((EfObj *)0x06051900)

#define NO_BIT_TESTS    __attribute__((optimize("no-bit-tests")))   /* a chain of == lowered to a bit mask needs
                                                                 * libgcc's variable shift */

void e39_pal(void);
void e39_strips_init(void);
void e39_pal_fire(s32 map);

/* a colour ramp (variants 7, 8: ef_ramps_fn's): even k blue and green k, red 3k/2 (at most 31); odd k blue and green
 * k/4, red k */
ORIG(0x0604B0AC) s32 e39_ramp(s32 k)
{
    s32 r;
    if (k & 1)
        return (k / 4 & 31) << 10 | (k / 4 & 31) << 5 | (k & 31) | 0x8000;
    r = k * 3 / 2;
    if (r > 31)
        r = 31;
    return (k & 31) << 10 | (k & 31) << 5 | (r & 31) | 0x8000;
}

/* fx_tree_skin's kin (fx_tree_near's walk in this block): each part's matrix as there, and in each of its items of kind
 * 48 or 0x81 that has an object the offsets (+40, +44, +48) cleared; its children and its next part */
ORIG(0x0604B120) void e39_tree_zero(u8 *n)
{
    s32 m[12];
    u8 *p;
    s1st_15620();
    s1st_142CC(F32(n, 16), F32(n, 20), F32(n, 24));
    x014_quat_matrix(n + 96, m);
    sgl_matrix_mul(m);
    sgl_matrix_scale(F32(n, 56), F32(n, 60), F32(n, 64));
    s1st_15620();
    for (p = (u8 *)F32(n, 12); p; p = (u8 *)F32(p, 8))
        if (F32(p, 4) && (F8(p, 0) == 0x30 || F8(p, 0) == 0x81))
            F32(p, 48) = F32(p, 44) = F32(p, 40) = 0;
    s1st_15650();
    if (F32(n, 4))
        e39_tree_zero((u8 *)F32(n, 4));
    s1st_15650();
    if (F32(n, 8))
        e39_tree_zero((u8 *)F32(n, 8));
}

/* 128 colours to CRAM 0x100 and their map (fx_pal_glow's kin): k = |i - 64| (at most 63), g = k/8 (from 48 on 6 +
 * 3(k - 48)/2), h = k/2; the first 64 blue and red h, green g; the others by the variant (1, 6 the same; 2 blue and red
 * g, green h; 4, 5 blue and green h, red g; others blue and green g, red h); the map i in both bytes, 0 for black */
ORIG(0x0604B1EC) NO_BIT_TESTS void e39_pal(void)
{
    s32 i, k, g, h, c, v;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        h = k / 2;
        v = ef_variant;
        if (i <= 63 || v == 1 || v == 6)
            c = (h & 31) << 10 | (g & 31) << 5 | (h & 31);
        else if (v == 2)
            c = (g & 31) << 10 | (h & 31) << 5 | (g & 31);
        else if ((u32)(v - 4) <= 1)
            c = (h & 31) << 10 | (h & 31) << 5 | (g & 31);
        else
            c = (g & 31) << 10 | (g & 31) << 5 | (h & 31);
        c |= 0x8000;
        E39_PAL[i] = c;
        E39_PAL_MAP[i] = c == 0x8000 ? 0 : i << 8 | i;
    }
    s1st_cram_queue((u32)E39_PAL, 0x100, 0x80);
}

/* the strips' set-up (fx_strips_init5's copy with e39_pal): 4 x 4 factors x (0x2000 - 0x7D0 row) into a table, the
 * colours, the strips' texture (16 x 32, its handle kept) and its DSP job (ticked once), 8 handles of 4-row strips of
 * it into the attributes */
ORIG(0x0604B3D4) void e39_strips_init(void)
{
    s32 i, j, a, k;
    for (i = 0, a = 0; i <= 3; i++, a += 0x7D0)
        for (j = 0; j <= 3; j++)
            E39_STRIP_TBL[i * 4 + j][0] = sgl_mulfx(0x2000 - a, E39_STRIP_K[j]);
    e39_pal();
    E39_STRIP_TEX = ef_handle_new();
    F32(E39_STRIP_JOB, 48) = s1st_tex_set(E39_STRIP_TEX, 16, 32, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, E39_STRIP_JOB, 0, 0));
    for (i = 0; i <= 7; i++) {
        k = ef_handle_new();
        ef_tex_part(k, E39_STRIP_TEX, i * 4, 4, 2);
        E39_STRIP_ATTR[i].tex = k;
    }
}

/* the ring (e29_ring_init's copy; not drawn): the greys (fx_pal_grey2), a 32 x 1 texture (colours 0x80 up to 0x93, then
 * 0x94 down to 0x80), 32 quads round the ring with it, order 70; the points at radius 14 and 24 every 0x800 (x, y) */
ORIG(0x0604B524) void e39_ring_init(void)
{
    s8 t[32];
    s32 i, j, a, r, v, w, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    fx_pal_grey2();
    for (i = 0; i <= 31; i++)
        t[i] = i > 19 ? -108 - (i * 20 - 400) / 11 : i - 128;
    E39_RING_TEX = h = ef_handle_new();
    s1st_tex_set(h, 32, 1, 2, (u32)t, 16);
    for (i = 0, q = E39_RING_POLY; i <= 31; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        w = (v + 2) % 64;
        q->v[2] = w + 1;
        q->v[3] = w;
    }
    o = E39_RING_OBJ;
    o->pts = (u32)E39_RING_PTS;
    o->npts = 64;
    o->polys = (u32)E39_RING_POLY;
    o->npolys = 32;
    o->attrs = (u32)E39_RING_ATTR;
    for (i = 0, at = E39_RING_ATTR; i <= 31; i++, at++) {
        at->flag = 1;
        at->sort = 70;
        at->tex = E39_RING_TEX;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0, a = 0; i <= 31; i++, a += 0x800)
        for (j = 0, r = 0; j <= 1; j++, r += 0xA0000) {
            E39_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r + 0xE0000);
            E39_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r + 0xE0000);
            E39_RING_PTS[2 * i + j][2] = 0;
        }
}

/* the streak (e29_streak_init's copy with e39_strips_init; not drawn): the orange colours (fx_pal_yellow), an 8 x 1
 * texture (its handle kept, not used), the strips, 8 quads along x (the points i (i + 1) out, i/4 above and below),
 * order 71 */
ORIG(0x0604B778) void e39_streak_init(void)
{
    s8 t[8];
    s32 i, j, v, h;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    t[0] = 10;
    t[1] = 16;
    t[2] = 20;
    t[3] = 31;
    t[4] = 25;
    t[5] = 18;
    t[6] = 12;
    t[7] = 8;
    fx_pal_yellow();
    for (i = 0; i <= 7; i++)
        t[i] -= 96;
    E39_STREAK_TEX = h = ef_handle_new();
    s1st_tex_set(h, 8, 1, 2, (u32)t, 16);
    e39_strips_init();
    for (i = 0, q = E39_STREAK_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E39_STREAK_OBJ;
    o->pts = (u32)E39_STREAK_PTS;
    o->npts = 18;
    o->polys = (u32)E39_STREAK_POLY;
    o->npolys = 8;
    o->attrs = (u32)E39_STRIP_ATTR;
    for (i = 0, at = E39_STRIP_ATTR; i <= 7; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->atr = 0x4A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 8; i++)
        for (j = 0; j <= 1; j++) {
            E39_STREAK_PTS[2 * i + j][0] = i * (i + 1) << 16;
            E39_STREAK_PTS[2 * i + j][1] = sgl_mulfx((j << 16) - 0x8000, i * 0x8000);
            E39_STREAK_PTS[2 * i + j][2] = 0;
        }
}

/* 128 colours to CRAM 0x180 (fx_pal_fire's copy): blue i - 96 (from 97), green 2i - 192, red (3i - 225)/2, each 0-31,
 * black 0; with map instead their indices into the map: (i + 0x7F) << 8 | i + 0x80 (0x8080 for 0), 0 for black */
ORIG(0x0604B92C) void e39_pal_fire(s32 map)
{
    s32 i, r, g, b, c;
    if (!map) {
        for (i = 0; i <= 127; i++) {
            b = i > 96 ? i - 96 : 0;
            g = i * 2 - 192;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            r = (i * 3 - 225) / 2;
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            E39_FIRE_PAL[i] = c;
        }
        s1st_cram_queue((u32)E39_FIRE_PAL, 0x180, 0x80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        if (!E39_FIRE_PAL[i])
            E39_FIRE_MAP[i] = 0;
        else if (i)
            E39_FIRE_MAP[i] = (i + 0x7F) << 8 | (i + 0x80);
        else
            E39_FIRE_MAP[i] = (i + 0x80) << 8 | (i + 0x80);
    }
}

/* the beam (e29_cone_init's kin): textures A and B (32 x 124) with their DSP jobs and the flicker job, five 24-row
 * strips of each; 40 quads (row r, column m: points 8r + m, 8r + m + 1 and the same 8 further, the columns wrapping
 * round) textured from the top strip down, A and B in turn, order 71, colour 0x100; its points: 6 rings of 8, radius
 * 0.5, 55.0 apart in z; the fire colours and their map */
ORIG(0x0604BB54) void e39_cone_init(void)
{
    s32 i, j, a, b, m;
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    E39_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E39_TEX_A[0], 32, 124, 2, 0, 16);
    E39_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E39_TEX_B[0], 32, 124, 2, 0, 16);
    F32(E39_JOB_A, 48) = s1st_tex_addr(E39_TEX_A[0]);
    F32(E39_JOB_B, 48) = s1st_tex_addr(E39_TEX_B[0]);
    ef_dsp_new(17, E39_JOB_FLICK, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(17, E39_JOB_FLICK, (u32)fx_dsp_flicker4);
    s1st_dsp_job_chain(34, E39_JOB_A, 0);
    s1st_dsp_job_chain(34, E39_JOB_B, 0);
    for (i = 0; i <= 4; i++) {
        E39_TEX_A[1 + i] = ef_handle_new();
        ef_tex_part(E39_TEX_A[1 + i], E39_TEX_A[0], 24 * i, 24, 2);
    }
    for (i = 0; i <= 4; i++) {
        E39_TEX_B[1 + i] = ef_handle_new();
        ef_tex_part(E39_TEX_B[1 + i], E39_TEX_B[0], 24 * i, 24, 2);
    }
    for (i = 0, q = E39_CONE_POLY; i <= 39; i++, q++) {
        b = i / 8 * 8;
        m = i % 8;
        q->v[3] = b + m;
        q->v[2] = b + (m + 1) % 8;
        q->v[1] = b + (m + 1) % 8 + 8;
        q->v[0] = b + m + 8;
    }
    o = E39_CONE_OBJ;
    o->pts = (u32)E39_CONE_PTS;
    o->npts = 48;
    o->polys = (u32)E39_CONE_POLY;
    o->npolys = 40;
    o->attrs = (u32)E39_CONE_ATTR;
    for (i = 0, at = E39_CONE_ATTR; i <= 39; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = i & 1 ? E39_TEX_B[5 - i / 8] : E39_TEX_A[5 - i / 8];
        at->atr = 0x14A0;
        at->col = 0x100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 5; i++)
        for (j = 0, a = 0; j <= 7; j++, a += 0x2000) {
            E39_CONE_PTS[i * 8 + j][2] = i * 0x370000;
            E39_CONE_PTS[i * 8 + j][0] = sgl_mulfx(sgl_cos((s16)a), 0x8000);
            E39_CONE_PTS[i * 8 + j][1] = sgl_mulfx(sgl_sin((s16)a), 0x8000);
        }
    e39_pal_fire(0);
    e39_pal_fire(1);
}

/* the sprites: unpacked to 0x060A8000, 8 textures of 24 x 24 (0x240 bytes each) */
ORIG(0x0604BE28) void e39_spark_init(void)
{
    s32 i, h;
    u32 src = 0x060A8000;
    s1st_decompress(E39_SPARK_PACK, 0x060A8000);
    for (i = 0; i <= 7; i++, src += 0x240) {
        E39_SPARK_TEX[i] = h = ef_handle_new();
        s1st_tex_set((s16)h, 24, 24, 2, src, 16);
    }
}

/* variant 6's sparks: sprite n % 8 (0x1420, 0x4300) 3.0 square at the near side's parts 34 and 35 facing the camera;
 * off after 8 frames */
ORIG(0x0604BE94) void e39_spark_draw(void)
{
    E39Vars *e = E39V;
    u16 rec[5];
    s32 pt[3];
    rec[1] = 0x1420;
    rec[2] = 0x4300;
    rec[3] = 0;
    rec[4] = 2;
    rec[0] = E39_SPARK_TEX[e->spark_n % 8];
    x014_model_pt(EF_SIDE0, 34, pt);
    x014_billboard(pt, (u32)rec, 0, 0x30000, 0x30000);
    x014_model_pt(EF_SIDE0, 35, pt);
    x014_billboard(pt, (u32)rec, 0, 0x30000, 0x30000);
    if (++e->spark_n == 8) {
        e->spark_n = 0;
        e->sparks = 0;
    }
}

/* the effect's start (stub 0): the wait for the near side's hit with X014's effect code; variant 8 sets the scene's +26;
 * the ring, streak, beam and sprites; variants 7, 8 the wave task (0x10A), 4 X014's 0x0609D36A 0x21E; the lights 0.7 */
ORIG(0x0604BF70) s32 e39_start(void)
{
    ef_hit_wait(EF_CODE);
    if (ef_variant == 8)
        F8(EF_SCENE, 26) = 1;
    e39_ring_init();
    e39_streak_init();
    e39_cone_init();
    e39_spark_init();
    if ((u32)(ef_variant - 7) <= 1)
        s1st_task_add((u32)ef_wave_task, 0x10A);
    if (ef_variant == 4)
        EF_VAR126 = 0x21E;
    ef_light_set(0xB333, 0xB333, 0xB333);
    return 0;
}

/* the frame task (ef_begin adds it): the variants' states, the colour offsets, the beams, the ring's matrix, the
 * sparks and the camera (the file's header) */
ORIG(0x0604C018) NO_BIT_TESTS void e39_main_task(void)
{
    E39Vars *e = E39V;
    E39Pts *p = E39P;
    E39Bolt *b;
    u8 *s0 = EF_SIDE0, *s1;
    s32 v = ef_variant, i, n, first;
    s16 rgb[3];
    s32 pt[3];
    F8(s0, 0x100) = 1;
    if (v == 8) {
        switch (e->state8) {
        case 0:
            if (F8(s0, 0xEE)) {
                ef_ramps_fn(e39_ramp);
                ef_far_point(p->far);
                e->state8++;
            }
            break;
        case 1:
            x014_model_pt(s0, 16, p->p16);
            x014_model_pt(s0, 17, p->p17);
            ef_sound_every(0x21E, 20);
            e->draw = 1;
            e->t8 = 0;
            e->state8 = 9;
            break;
        case 9:
            if (e->t8 == 40) {
                x014_effect_done();
                e->state8++;
            }
            ef_sound_every(0x21E, 20);
            break;
        case 10:
            if (ef_scene_step() < 0) {
                ef_ramps_fn(e39_ramp);
                ef_far_point(p->far);
                e->t8 = 10;
                e->state8--;
            }
            ef_sound_every(0x21E, 20);
            break;
        }
        e->t8++;
    } else if (v == 7) {
        if (!e->state7) {
            if (F8(s0, 0xEE)) {
                x014_model_pt(s0, 16, p->p16);
                x014_model_pt(s0, 17, p->p17);
                e->draw = 1;
                s1st_sound(0x21E);
                e->state7++;
            }
        } else if (e->state7 == 1)
            ef_sound_every(0x21E, 20);
        if (ef_scene_step()) {
            ef_ramps_fn(e39_ramp);
            ef_far_point(p->far);
        }
    } else if (v == 6) {
        if ((u32)e->cam6 <= 3 && F8(s0, 0xFA)) {
            s1st_sound(0x217);
            e->cam6++;
        }
        if (!e->state6) {
            if (F8(s0, 0xEE)) {
                x014_model_pt(s0, 34, p->p16);
                x014_model_pt(s0, 35, p->p17);
                e->state6++;
            }
            F8(EF_FAR, 0x106) = 0;
        } else if (e->state6 == 1) {
            n = e->t6;
            if (n == 5) {
                F8(EF_FAR, 0x106) = 1;
                e->sparks = 1;
                s1st_sound(0x21D);
            } else if (n == 17) {
                e->draw = 1;
                s1st_sound(0x21E);
            } else if (n == 20)
                e->cam6 = 5;
            else if (n == 55) {
                F8(s0, 0xF1) = x014_hit_count(s0, EF_ANIM0);
                e->state6++;
            }
            e->t6++;
        }
    } else if (v == 4) {
        if (!e->init4) {
            e->init4 = 1;
            for (i = 0; i <= 31; i++)
                E39_BOLT[i].life = -1;
        }
        if (F8(s0, 0xF7)) {
            e->hits4++;
            F8(s0, 0xF1) = 1;
            if (e->hits4 == x014_hit_count(s0, EF_ANIM0))
                F8(s0, 0xF1) = e->hits4;
        }
        if (e->cur4 >= 0 && F8(s0, 0xF7)) {
            b = &E39_BOLT[e->cur4];
            ef_far_point(b->pos);
            if (e->hits4 > 2) {
                b->pos[0] += sgl_mulfx(F32(EF_FAR, 0x80), sgl_rand16() - 0x8000);
                b->pos[1] += sgl_mulfx(F32(EF_FAR, 0x84) / 2, sgl_rand16() - 0x8000);
            }
            b->life = 0;
            for (i = 0; i <= 31; i++)
                if (E39_BOLT[i].life == -1)
                    break;
            e->cur4 = i == 32 ? -1 : i;
        }
        for (i = 0, b = E39_BOLT; i <= 31; i++, b++)
            if (b->life >= 0 && ++b->life > 29) {
                b->life = -1;
                if (e->cur4 < 0)
                    e->cur4 = i;
            }
        if (e->cur4 >= 0)
            x014_model_pt(s0, 9, E39_BOLT[e->cur4].src);
    } else if (v == 3 || v == 5) {
        if (F8(s0, 0xF7) && ++e->hits35 == 1) {
            ef_near_point(p->near);
            e->draw = 1;
            s1st_sound(0x21E);
        }
        if (e->hits35)
            e->t35++;
        if (e->t35 > 30)
            F8(s0, 0xF1) = x014_hit_count(s0, EF_ANIM0);
    } else if (F8(s0, 0xF7)) {
        if (e->draw) {
            F8(s0, 0xF1) = 2;
            e->draw = 0;
        } else {
            fx_tree_near();
            ef_near_point(p->near);
            e->draw = 1;
            s1st_sound(0x21E);
        }
    }

    /* the colour offsets */
    if (v == 4) {
        if (F8(s0, 0xF7)) {
            s1st_fade(95, 1, e->flash4);
            s1st_fade(95, 60, e->back4);
        }
    } else if ((u32)(v - 7) <= 1) {
        if (F8(s0, 0xEE))
            s1st_fade(95, 30, e->fade78);
    } else {
        /* (the original first sets the three to -70, then overwrites them) */
        if (F8(s0, 0xEE))
            e->flick_on++;
        n = s1st_random(100) > 39 ? 0 : sgl_rand16() & 127;
        rgb[0] = rgb[1] = rgb[2] = n;
        if (e->flick_t & 1) {
            if (v == 2)
                rgb[1] = n | 128;
            else if (v == 3)
                rgb[0] = n | 128;
            else if (v == 1)
                rgb[0] = rgb[2] = n + 64;
        }
        e->flick_t++;
        if (e->flick_on)
            s1st_fade(95, 1, rgb);
    }

    /* the beams */
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if ((u32)(v - 6) <= 1 || v == 8) {
        if (e->draw) {
            if (v == 6) {
                ef_far_point(p->far);
                p->far[1] += F32(EF_FAR, 0x84) / 4;
            }
            ef_centre_save();
            ef_mid_save();
            /* (the original sets ef_mid to the far point, then its x again to the part's: the target is the part's x
             * with the far point's y and z) */
            ef_mid[0] = p->p16[0];
            ef_mid[1] = p->far[1];
            ef_mid[2] = p->far[2];
            ef_centre[0] = p->p16[0];
            ef_centre[1] = p->p16[1];
            ef_centre[2] = p->p16[2];
            ef_view(2, 1);
            sgl_matrix_scale(0x4CCC, 0x4CCC, v == 6 ? 0x10000 : 0x8000);
            sgl_cmd_queue_obj((u32)E39_CONE_OBJ);
            s1st_15650();
            ef_mid[0] = p->p17[0];
            ef_centre[0] = p->p17[0];
            ef_centre[1] = p->p17[1];
            ef_centre[2] = p->p17[2];
            ef_view(2, 1);
            sgl_matrix_scale(0x4CCC, 0x4CCC, 0x10000);
            sgl_cmd_queue_obj((u32)E39_CONE_OBJ);
            s1st_15650();
            ef_centre_load();
            ef_mid_load();
        }
    } else if (v == 4) {
        for (i = 0, b = E39_BOLT; i <= 31; i++, b++)
            if (b->life >= 0) {
                ef_centre_save();
                ef_mid_save();
                ef_centre[0] = b->pos[0];
                ef_centre[1] = b->pos[1];
                ef_centre[2] = b->pos[2];
                ef_mid[0] = b->src[0];
                ef_mid[1] = b->src[1];
                ef_mid[2] = b->src[2];
                ef_view(2, 1);
                ef_centre_load();
                ef_mid_load();
                sgl_translate(0, 0, 0x140000);
                sgl_rot_x(-0x8000);
                sgl_matrix_scale(0x20000, 0x20000, 0x20000);
                sgl_cmd_queue_obj((u32)E39_CONE_OBJ);
                s1st_15650();
            }
    } else {
        if (v == 3 || v == 5)
            ef_far_point(p->far);
        else if (e->draw) {
            if (e->alt12 & 1 && x014_part_count(s0, 17) && !x014_part_count(s0, 16))
                x014_model_pt(s0, 17, p->far);
            else
                ef_far_point(p->far);
            e->alt12++;
        }
        ef_centre_save();
        ef_mid_save();
        ef_centre[0] = p->near[0];
        ef_centre[1] = p->near[1];
        ef_centre[2] = p->near[2];
        ef_mid[0] = p->far[0];
        ef_mid[1] = p->far[1];
        ef_mid[2] = p->far[2];
        ef_view(2, 1);
        ef_centre_load();
        ef_mid_load();
        if (e->draw) {
            e->drawn++;
            s1st_15620();
            sgl_cmd_queue_obj((u32)E39_CONE_OBJ);
            s1st_15650();
        }
        s1st_15650();
    }

    /* the ring's matrix (nothing drawn with it) */
    ef_view(1, 1);
    if (!e->rot)
        p->scale = p->speed = 0;
    s1st_15620();
    sgl_rot_x(0x4000);
    sgl_matrix_scale(p->scale, p->scale, 0x10000);
    sgl_rot_z((s16)(e->rot << 10));
    s1st_15650();
    p->speed += 0x3333;
    p->scale += p->speed;
    e->rot = (e->rot + 1) % 32;
    s1st_15650();
    s1st_15650();
    if (e->sparks)
        e39_spark_draw();

    /* the camera */
    if (v == 6) {
        x014_fit_clear();
        n = e->cam6;
        if ((u32)n <= 5) {
            if (n <= 3) {
                x014_cam_point(s0, pt, 2);
                x014_fit_add(pt, 0x150000 - n * 0x40000);
                ef_cam_clamp(0, 0xB6, -0x8000, 0x5B0);
            } else if (n == 4) {
                x014_cam_point(s0, pt, 2);
                pt[1] -= 0x30000;
                x014_fit_add(pt, 0x70000);
                ef_cam_clamp(0, 0xB6, -0x8000, 0x5B0);
            } else {
                if (!e->yaw6_set) {
                    e->yaw6_set = 1;
                    e->yaw6 = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
                }
                ef_fit_both();
                e->yaw6 -= 0x300;
                x014_fit_angles(0xB6, 0xE38);
            }
            x014_cam_fit(0);
            ef_cam_ease(0x10000, 0, 0x640000);
        }
        F8(EF_SCENE, 28) = 1;
    } else if ((u32)(v - 7) <= 1) {
        first = v == 8 && !e->cam8;
        x014_fit_clear();
        n = x014_cam_point(s0, pt, 2);
        if (first)
            pt[1] -= 0x1E0000;
        x014_fit_add(pt, sgl_mulfx(n, first ? 0x8000 : 0x4CCC));
        s1 = EF_SIDE1;
        if (s1 && F8(s1, 0x105) && !F8(EF_SCENE, 47))
            x014_fit_add(pt, sgl_mulfx(x014_cam_point(s1, pt, 2), 0xCCCC));
        ef_cam_clamp(first ? 0x38E : 0, 0xB6, -0x7C72, 0x5B0);
        if (first && F8(s0, 0xEE))
            e->cam8++;
        x014_cam_fit(0);
        ef_cam_ease(0x3333, 0, 0x640000);
        F8(EF_SCENE, 28) = 1;
    }
}

/* the effect's end (stub 2): variants 7, 8 the wave task removed; ef_end_fade2 */
ORIG(0x0604CF88) s32 e39_end(void)
{
    if ((u32)(ef_variant - 7) <= 1)
        s1st_task_remove((u32)ef_wave_task);
    ef_end_fade2();
    return 0;
}
