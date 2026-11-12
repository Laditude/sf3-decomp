/* The specials' effect type 14 (EFFECT.BIN block 4, 13 specials: variant 1 Soul Shot, Demon Circle, 2 Fist O' Fury,
 * Soul Smash, 3 Light Sphere, 4 Planet Dance, Schwarchshilt, Photon Rage, 5 Backstep Fist, Lunatic, 6 Nova Shot, 7
 * Thorn Crown; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): no magic circle; the start waits for
 * the near side's hit (ef_hit_wait), zooms to 70 degrees and makes eight round glow textures (32 x 32, brighter to the
 * middle, the k-th 4k brighter) over 32 colours at CRAM 0x100 (variant 7 red to orange, else blue to white), a chain of
 * 16 quads, two on each glow texture (fx_chain_init; never moved or drawn in this block) and four ribbons of 4 quads
 * (10 points each); variants 3-6 give the ribbons the 12-row strips (from row 14) of a flickering texture (A and B, 64
 * x 62, fx_dsp_flicker) over 128 colours at CRAM 0x180 and their map (e04_pal_fire), the others glow textures 4-7; the
 * lights 0.5. The frame task (by the variant, ef_variant = the special's variant + 1) turns the view from the near side to the
 * target (ef_view) and moves each ribbon's points after the one before (alternately 0.8 and 0.4 of the way a call)
 * behind a head, the four heads a quarter turn apart:
 *   1, 2, 7: circling the near side 5.0 out (cos, sin, cos at their own rates), after a hit 20.0 out at the target's
 *     distance.
 *   3: from the last hit a circle about the view's line (x, y) widening from 10.0, 2.0 a call.
 *   4, 6: from the last hit a sphere-like orbit (x, z, y at three rates) from 10.0, 1.0 a call, sound 0x24F every 40
 *     calls; drawn four times, turned about z by a spin (0x80 a call) between; 4 keeps the near point's z at its
 *     lowest.
 *   5: circling 20.0 out, from the last hit rising 1.0 a call.
 * (The heads are moved once per ribbon, so these grow four steps a call.) The ribbons are drawn from the near side's
 * cast moment (its +0xEA; variants 4 and 5 only after a hit). Variant 5: at the last hit a flash (0xC0 for a frame,
 * back in 60) and all the hits counted (+0xF1); the others: each hit flashes 3 calls later, +0xF1 = 1. The end (stub
 * 2): up to 600 frames until the growth is done (3: 640.0, 4 and 6: 320.0, 5: 150.0; 1, 2 and 7 at once: the flag is 1
 * in the data), ef_end_fade2. Block 4 never calls e04_dglow_init (a 16 x 64 texture with fx_dsp_glow) or
 * fx_chain_step. */
#include "effect.h"

typedef struct {
    s32 state;                      /* 0x0604CA40: 0, 1 the cast moment, 2 a hit, 3 a hit's flash (not variant 5) */
    s32 t;                          /* 0x0604CA44: the calls (from a random start) */
    u8 last;                        /* 0x0604CA48: the last hit landed */
    s32 hits;                       /* 0x0604CA4C: the hits (e04_ribbons) */
    s32 rise;                       /* 0x0604CA50: variant 5: the heads' rise */
    s32 dist;                       /* 0x0604CA54: variants 4, 6: the orbit's radius (1.0 in the data) */
    s32 r3;                         /* 0x0604CA58: variant 3: the circle's radius (1.0) */
    s32 spin;                       /* 0x0604CA5C: variants 4, 6: the copies' turn (0x80 a call) */
    s32 hits5;                      /* 0x0604CA60: variant 5: the hits (the frame task) */
    s16 flash[3];                   /* 0x0604CA64: its flash (0xC0 each) */
    s16 back[3];                    /* 0x0604CA6A: and back (0) */
    s32 n;                          /* 0x0604CA70: the others: the calls (-1 in the data) */
    s16 flash2[3];                  /* 0x0604CA74: their flash (0xC0) */
    s16 back2[3];                   /* 0x0604CA7A: and back */
} E04Vars;
#define E04V            ((E04Vars *)0x0604CA40)

#define E04_DONE        (*(u8 *)0x0604C870)         /* the growth is done (the end's wait; 1 in the data) */
#define E04_DG_ATTR     ((EfAttr *)0x0604C872)      /* e04_dglow_init's 8 attributes */
#define E04_JOB_DG      0x0604C8D8                  /* DSP job records: e04_dglow_init's (17; fx_dsp_glow) */
#define E04_JOB_DGTEX   0x0604C900                  /* its texture's (34; +48 its VDP1 address) */
#define E04_JOB_FLICK   0x0604C9A0                  /* the flickering textures' (17; fx_dsp_flicker) */
#define E04_JOB_A       0x0604C9C8                  /* texture A's (34; +48 its VDP1 address) */
#define E04_JOB_B       0x0604CA04                  /* texture B's */
#define E04_PAL32       ((u16 *)0x0604CF74)         /* the glow's 32 colours (CRAM 0x100) */
#define E04_MARK        ((u8 *)0x0604CFB4)          /* 32 calls: a hit in it (by the call count mod 32) */
#define E04_GLOW_TEX    ((u16 *)0x0604CFF4)         /* the 8 glow textures' handles */
#define E04_TEX_A       (*(u16 *)0x0604D1C6)        /* the flickering textures' handles (64 x 62) */
#define E04_TEX_B       (*(u16 *)0x0604D1C8)
#define E04_STRIP       ((u16 *)0x0604D1CC)         /* 4 strips of A, 12 rows each from row 14 */
#define E04_PAL         ((u16 *)0x0604D1D4)         /* e04_pal_fire's colours (CRAM 0x180) */
#define E04_RIB_POLY    ((EfPoly *)0x0604FC60)      /* the ribbons' 4 quads (shared) */
#define E04_DG_ID       (*(s32 *)0x06050208)        /* e04_dglow_init's DSP job */
#define E04_RIB_OBJ     ((EfObj *)0x06050210)       /* the four ribbons */
#define E04_MAP         ((u16 *)0x06050460)         /* e04_pal_fire's map */
#define E04_RIB_ATTR    ((EfAttr *)0x06050920)      /* the ribbons' 4 attributes (shared) */
#define E04_RIB_PTS     ((s32 (*)[10][3])0x06050950) /* per ribbon 10 points (the head first) */

/* the lights 0.5 (ef_light_rgb, ef_light_set) */
ORIG(0x0604B0AC) void e04_lights(void)
{
    ef_light_rgb(0x8000, 0x8000, 0x8000);
    ef_light_set(0x8000, 0x8000, 0x8000);
}

/* the glow's 32 colours to CRAM 0x100: variant 7 red 3i/2, green and blue i - 16; else red i - 16, green 7i/8, blue i
 * (each 0-31) */
ORIG(0x0604B0D8) void e04_pal32(void)
{
    s32 i, r, g, c;
    for (i = 0; i <= 31; i++) {
        if (ef_variant == 7) {
            r = i * 3 / 2;
            if (r < 0)
                r = 0;
            else if (r > 31)
                r = 31;
            g = i - 16;
            if (g < 0)
                g = 0;
            else if (g > 31)
                g = 31;
            c = (g & 31) << 10 | (g & 31) << 5 | (r & 31);
        } else {
            r = i - 16;
            if (r < 0)
                r = 0;
            if (r > 31)
                r = 31;
            c = (i & 31) << 10 | (i * 7 / 8 & 31) << 5 | (r & 31);
        }
        E04_PAL32[i] = c | 0x8000;
    }
    s1st_cram_queue((u32)E04_PAL32, 0x100, 32);
}

/* the 8 glow textures (32 x 32, built in a stack buffer): (15 - the distance from (15, 15)) / 2 + 4k, 0 past 15 out,
 * at most 31 */
ORIG(0x0604B1C4) void e04_glow_tex(void)
{
    u8 buf[32 * 32], *p;
    s32 k, x, y, d, v, h;
    for (k = 0; k <= 7; k++) {
        p = buf;
        for (y = 0; y <= 31; y++)
            for (x = 0; x <= 31; x++) {
                d = sgl_isqrt((y - 15) * (y - 15) + (x - 15) * (x - 15));
                v = d > 15 ? 0 : (15 - d) / 2 + 4 * k;
                if (v > 31)
                    v = 31;
                *p++ = v;
            }
        h = ef_handle_new();
        E04_GLOW_TEX[k] = h;
        s1st_tex_set(h, 32, 32, 2, (u32)buf, 16);
    }
}

/* (not called in block 4) a 16 x 64 texture (1) with its DSP jobs (fx_dsp_glow, chained once), its eight 8-row parts
 * into E04_DG_ATTR's textures */
ORIG(0x0604B738) void e04_dglow_init(void)
{
    s32 h, k, i;
    h = ef_handle_new();
    F32(E04_JOB_DGTEX, 48) = s1st_tex_set(h, 16, 64, 1, 0, 16);
    E04_DG_ID = ef_dsp_new(17, E04_JOB_DG, (u32)fx_dsp_glow, 1);
    s1st_dsp_job_chain(34, E04_JOB_DGTEX, 0);
    for (i = 0; i <= 7; i++) {
        k = ef_handle_new();
        ef_tex_part(k, h, 8 * i, 8, 1);
        E04_DG_ATTR[i].tex = k;
    }
}

/* variants 3-6: 128 colours to CRAM 0x180 and their map ((i + 0x80) << 8 | i + 0x7F, 0x8080 for 0, 0 for black): 5
 * blue i - 96, green 2i - 192, red 3(i - 62)/2 (the formula's 7(variant - 1) - 90); from k = |i - 56| (3: |i - 46|)
 * and f = k/8 (from 48 on 6 + 3(k - 48)/2): 6 blue f, red and green k/2; 3, 4 red f, green and blue k/2; each 0-31 */
ORIG(0x0604B7EC) void e04_pal_fire(void)
{
    s32 i, k, r, g, b, c;
    for (i = 0; i <= 127; i++) {
        b = i > 96 ? i - 96 : 0;
        g = (i - 96) * 2;
        r = (i + 7 * (ef_variant - 1) - 90) * 3 / 2;
        if (ef_variant == 6) {
            k = i - 56 >= 0 ? i - 56 : 56 - i;
            b = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
            r = g = k / 2;
        }
        if (ef_variant == 4) {
            k = i - 56 >= 0 ? i - 56 : 56 - i;
            r = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
            g = b = k / 2;
        }
        if (ef_variant == 3) {
            k = i - 46 >= 0 ? i - 46 : 46 - i;
            r = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
            g = b = k / 2;
        }
        if (r < 0)
            r = 0;
        if (r > 31)
            r = 31;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        if (c == 0x8000)
            c = 0;
        E04_PAL[i] = c;
        E04_MAP[i] = !c ? 0 : i ? (i + 0x80) << 8 | (i + 0x7F) : (i + 0x80) << 8 | (i + 0x80);
    }
    s1st_cram_queue((u32)E04_PAL, 0x180, 0x80);
}

/* the ribbons' set-up: variants 3-6 the fire colours, the flickering textures A and B (64 x 62) with their DSP jobs
 * (fx_dsp_flicker chained again) and 4 strips of A (12 rows from row 14); four ribbons of 10 points sharing 4 quads
 * (2i, 2i + 1, 2i + 2, 2i + 3) and attributes (order 71, dir 34; 3-6 the strips bottom up, else glow textures 4-7), the
 * points 0 */
ORIG(0x0604BB48) void e04_ribbons_init(void)
{
    s32 i, j, k;
    EfObj *o;
    EfAttr *a;
    EfPoly *q;
    k = ef_variant;
    if ((u32)(k - 3) <= 1 || (u32)(k - 5) <= 1) {
        e04_pal_fire();
        E04_TEX_A = ef_handle_new();
        s1st_tex_set(E04_TEX_A, 64, 62, 2, 0, 16);
        E04_TEX_B = ef_handle_new();
        s1st_tex_set(E04_TEX_B, 64, 62, 2, 0, 16);
        F32(E04_JOB_A, 48) = s1st_tex_addr(E04_TEX_A);
        F32(E04_JOB_B, 48) = s1st_tex_addr(E04_TEX_B);
        ef_dsp_new(17, E04_JOB_FLICK, (u32)fx_dsp_flicker, 1);
        s1st_dsp_job_chain(17, E04_JOB_FLICK, (u32)fx_dsp_flicker);
        s1st_dsp_job_chain(34, E04_JOB_A, 0);
        s1st_dsp_job_chain(34, E04_JOB_B, 0);
        for (i = 0; i <= 3; i++) {
            E04_STRIP[i] = ef_handle_new();
            ef_tex_part(E04_STRIP[i], E04_TEX_A, 14 + 12 * i, 12, 2);
        }
    }
    for (i = 0, o = E04_RIB_OBJ; i <= 3; i++, o++) {
        o->pts = (u32)E04_RIB_PTS[i];
        o->npts = 10;
        o->polys = (u32)E04_RIB_POLY;
        o->npolys = 4;
        o->attrs = (u32)E04_RIB_ATTR;
    }
    for (i = 0, a = E04_RIB_ATTR; i <= 3; i++, a++) {
        a->flag = 1;
        a->sort = 71;
        k = ef_variant;
        a->tex = (u32)(k - 3) <= 1 || (u32)(k - 5) <= 1 ? E04_STRIP[3 - i] : E04_GLOW_TEX[4 + i % 4];
        a->atr = 0x14A0;
        a->col = 0x4100;
        a->gou = 0;
        a->dir = 34;
    }
    for (i = 0, q = E04_RIB_POLY; i <= 3; i++, q++) {
        q->v[0] = 2 * i;
        q->v[1] = 2 * i + 1;
        q->v[2] = 2 * i + 2;
        q->v[3] = 2 * i + 3;
    }
    for (j = 0; j <= 3; j++)
        for (i = 0; i <= 9; i++)
            E04_RIB_PTS[j][i][0] = E04_RIB_PTS[j][i][1] = E04_RIB_PTS[j][i][2] = 0;
}

/* the ribbons (the frame task's first part): the near point (variant 4: fx_near_point, its z kept at the lowest) and
 * the target's, the view turned (ef_view; its distance d), the hits counted (the last kept), then per ribbon its points
 * moved after the one before and its head by the variant (the file's header), the head offset (0, 0, d) in states 2
 * and 3; the ribbons drawn (from state 1; 4, 5 from 2), 4 and 6 four times turned by the spin. The view's matrix is
 * left pushed here and popped at the end */
ORIG(0x0604BE94) void e04_ribbons(void)
{
    s32 off[3], sz[3], j, k, a, b, t, d, ang, *p;
    s32 (*pts)[3];
    u8 **side0 = (u8 **)X014_VAR(95);
    E04Vars *e = E04V;
    if (!e->t)
        e->t = sgl_rand16();
    ef_mid_save();
    ef_centre_save();
    if (ef_variant == 4) {
        t = ef_centre[2];
        fx_near_point(ef_centre);
        if (t < ef_centre[2])
            ef_centre[2] = t;
    } else
        ef_near_point(ef_centre);
    ef_far_point(ef_mid);
    d = ef_variant == 5 ? ef_view(1, 1) : ef_view(2, 1);
    ef_centre_load();
    ef_mid_load();
    off[0] = off[1] = 0;
    if ((u32)(e->state - 2) <= 1) {
        off[2] = d;
        k = 0x140000;
    } else {
        off[2] = 0;
        k = 0x50000;
    }
    sz[0] = sz[1] = sz[2] = k;
    e->t++;
    if (F8(*side0, 0xF7)) {
        e->hits++;
        if (e->hits == x014_hit_count(*side0, EF_ANIM0))
            e->last = 1;
    }
    for (j = 0, ang = 0; j <= 3; j++, ang += 0x4000) {
        pts = E04_RIB_PTS[j];
        for (k = 9; k > 0; k--) {
            a = k & 1 ? 0xCCCC : 0x6666;
            b = 0x10000 - a;
            t = sgl_mulfx(a, pts[k - 1][0]);
            pts[k][0] = sgl_mulfx(b, pts[k][0]) + t;
            t = sgl_mulfx(a, pts[k - 1][1]);
            pts[k][1] = sgl_mulfx(b, pts[k][1]) + t;
            t = sgl_mulfx(a, pts[k - 1][2]);
            pts[k][2] = sgl_mulfx(b, pts[k][2]) + t;
        }
        p = pts[0];
        switch (ef_variant) {
        case 5:
            if (e->last && F8(*side0, 0xF7)) {
                e->rise = 0;
                E04_DONE = 0;
            }
            if (e->last) {
                e->rise += 0x10000;
                if (e->rise > 0x960000)
                    E04_DONE = 1;
            }
            p[0] = sgl_mulfx(sgl_cos((s16)((e->t << 11) + ang)), 0x140000);
            p[2] = sgl_mulfx(sgl_sin((s16)((e->t << 11) + ang)), 0x140000);
            p[1] = -e->rise;
            break;
        case 4:
        case 6:
            if (e->last && F8(*side0, 0xF7)) {
                e->dist = 0xA0000;
                E04_DONE = 0;
            }
            if (e->last) {
                ef_sound_every(0x24F, 40);
                e->dist += 0x10000;
                if (e->dist > 0x1400000)
                    E04_DONE = 1;
            }
            p[0] = off[0] + sgl_mulfx(sgl_cos((s16)((e->t << 10) + ang)), e->dist);
            p[2] = off[2] + sgl_mulfx(sgl_cos((s16)(e->t * 0x555 + ang)), e->dist);
            p[1] = off[1] + sgl_mulfx(sgl_sin((s16)(e->t * 0x700 + ang)), e->dist);
            break;
        case 3:
            if (e->last && F8(*side0, 0xF7)) {
                e->r3 = 0xA0000;
                E04_DONE = 0;
            }
            if (e->last) {
                e->r3 += 0x20000;
                if (e->r3 > 0x2800000)
                    E04_DONE = 1;
            }
            p[0] = off[0] + sgl_mulfx(sgl_cos((s16)((e->t << 10) + ang)), e->r3);
            p[2] = off[2];
            p[1] = off[1] + sgl_mulfx(sgl_sin((s16)((e->t << 10) + ang)), e->r3);
            break;
        default:
            p[0] = off[0] + sgl_mulfx(sgl_cos((s16)(e->t * (j * 0x90 + 0x1000))), sz[0]);
            p[1] = off[1] + sgl_mulfx(sgl_sin((s16)(e->t * (j * 80 + 0x1200))), sz[1]);
            p[2] = off[2] + sgl_mulfx(sgl_cos((s16)(e->t * ((j << 8) + 0x800))), sz[2]);
        }
    }
    if (e->state) {
        k = ef_variant;
        if ((k == 5 || k == 4) && e->state == 1)
            goto out;
        a = k == 4 || k == 6 ? 4 : 1;
        for (b = 0; b < a; b++) {
            for (j = 0; j <= 3; j++)
                sgl_cmd_queue_obj((u32)&E04_RIB_OBJ[j]);
            sgl_rot_z((s16)(e->spin << 7));
        }
        e->spin++;
    }
out:
    s1st_15650();
}

/* the effect's start (stub 0): the wait for the near side's hit with X014's effect code, zoom to 70 degrees, the chain
 * (its textures and colours: e04_glow_tex, e04_pal32), the ribbons, the lights; 0 */
ORIG(0x0604C460) s32 e04_start(void)
{
    ef_hit_wait(EF_CODE);
    ef_zoom_to(70);                 /* (the original passes a second argument, 4, that ef_zoom_to doesn't read) */
    fx_chain_init();
    e04_ribbons_init();
    e04_lights();
    return 0;
}

/* the frame task (ef_begin adds it): the camera's matrix, the ribbons, the view; the state by the near side's flags
 * (+0xEA the cast moment: 1; +0xF7 a hit); variant 5 flashes at the last hit and counts all the hits; the others mark
 * each hit's call (32 kept by the call count mod 32; the count starts at -1, so the first call's mark goes to the
 * byte before the table: the last glow colour's low byte, sent already) and flash 3 calls after it, one hit counted.
 * (The original also fills a local colour offset with -70 and never uses it.) */
ORIG(0x0604C4A8) void e04_main_task(void)
{
    s32 i;
    u8 **side0 = (u8 **)X014_VAR(95);
    E04Vars *e = E04V;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    e04_ribbons();
    ef_view(2, 1);
    if (ef_variant == 5) {
        if (F8(*side0, 0xF7)) {
            e->hits5++;
            if (e->hits5 == x014_hit_count(*side0, EF_ANIM0)) {
                s1st_fade(95, 1, e->flash);
                s1st_fade(95, 60, e->back);
                F8(*side0, 0xF1) = e->hits5;
                e->state = 2;
            }
        }
        if (F8(*side0, 0xEA))
            e->state = 1;
    } else {
        if (F8(*side0, 0xEA))
            e->state = 1;
        if (e->n == -1)
            for (i = 0; i <= 31; i++)
                E04_MARK[i] = 0;
        if (F8(*side0, 0xF7)) {
            e->state = 2;
            E04_MARK[e->n % 32] = 1;
        } else
            E04_MARK[e->n % 32] = 0;
        if (E04_MARK[(e->n + 29) % 32]) {
            s1st_fade(95, 1, e->flash2);
            s1st_fade(95, 60, e->back2);
            F8(*side0, 0xF1) = 1;
            e->state = 3;
        }
        e->n++;
    }
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): up to 600 frames while the growth is not done, ef_end_fade2; 0 */
ORIG(0x0604C6C0) s32 e04_end(void)
{
    s32 i;
    for (i = 0; !E04_DONE && i <= 0x257; i++)
        s1st_frame_wait(1);
    ef_end_fade2();
    return 0;
}
