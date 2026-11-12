/* The specials' effect type 26 (EFFECT.BIN block 25, 7 specials: ef_variant 1 Dark Raven, 2 Apocalypse, Saint Flame,
 * 3 Road to Hades, 4 Elemental Flare, Tail Bomb, 8 Umi Zato; tools/decomp/effects.py, the library in lib_effect.c and
 * lib_fx.c; Blaze's block 6 (e06.c) without its circle and glow, the same grid, rings and tongues): no magic circle;
 * the start waits for the near side's hit (ef_hit_wait) and makes the textures the DSP draws: the sea's (16 x 32, kind
 * 1; the wave job, fx_dsp_wave, through 128 blue colours at CRAM 0x100, e25_pal) and two flickering ones (64 x 62, kind
 * 2; variant 1 32 x 62, kind 1; fx_dsp_flicker, through 128 colours at CRAM 0x180, e25_pal2: dark to red, yellow and
 * white; variant 4 green, 8 blue, 1 grey), with 48-row parts of them from row 14 and eight 6-row strips of the first.
 * It builds the sea (16 x 16 points 20.0 apart, 15 x 15 quads with a Gouraud entry each), the ring (8 quads round two
 * circles of 8 points, the flickering textures in turn; variant 1 flat grey, the others Gouraud-shaded), a flat disc
 * of radius 30.0 and four tongues of 8 quads on the strips (both never drawn: e25_tongues_move, Blaze's tongue
 * motion, is not called), zooms to 20 degrees and lights the scene 0.4, 0.2, 0.2 (1 grey 0.4, 8 0.4, 0.4, 0.8).
 * The frame task: the scene's colour ramps from e25_ramp when its counter moved; for variants 3 and 4 the camera
 * (e25_cam: fitted round both sides each frame, the near side put out in front of the target swaying from side to
 * side and turned back to it; variant 4's heading turning 0x100 a frame from the camera's at the start, 3's 0); the
 * scene's light circling the target (100 out, 50 up); the sea's heights and corners' colours from the wave job's table
 * (its edges colour 0). By the variant:
 *   1-4, 8: the ring at the target, 30.0 round: at the near side's first hit (+0xF7, the hit flag a frame late) 20.0
 *     high with sound 0x220 (8: 0x241 at every hit and no height); at the last a white flash (+192 for 1 frame, back
 *     in 60), 100.0 high, sound 0x25E, and it widens (1.0 a frame, 2.0 faster each) until past 200.0, when the hits
 *     land (the near side's +0xF1, every frame from then). It is drawn while it has a height and a target is shown.
 *   8 (Umi Zato): at the first hit the near side's model data kept (ef_near_away, back at the end) and its quads given
 *     the sea's texture (e25_skin_near, e25_obj_skin), and the sea drawn at the target, growing from 0.1 to 2.0 by 0.1
 *     a frame.
 *   others (no special): the ring wobbling with the wave job's table (Blaze's: 20.0 / 60.0 round in x, 10.0 / 30.0 in
 *     z, 65.0 high), turning.
 * The flicker job ticks every frame, the wave job from variant 3 up. The end (stub 2): X014's place (1, 0); variant 8
 * a fade (0, 0, 255) and the near side's data back; the Gouraud entries freed, ef_end_fade2, sound 0x220. */
#include "effect.h"

typedef struct {
    s32 seed;                       /* 0x0604CF88: the tongues' phase (random at first; e25_tongues_move, not called) */
    s8 started;                     /* 0x0604CF8C: the start ran (once only) */
    s32 flip;                       /* 0x0604CF90: (never set: 0) the sway only flips with it */
    s32 sway;                       /* 0x0604CF94: e25_cam's calls (the near side's sway) */
    s32 fits;                       /* 0x0604CF98: e25_cam's fits (not read) */
    s16 yaw;                        /* 0x0604CF9C: the fit's heading (the camera's at first) */
    u8 turned;                      /* 0x0604CF9E: the heading kept */
    s32 ring_h;                     /* 0x0604CFA0: the ring's height (0: not drawn) */
    s32 orbit;                      /* 0x0604CFA4: the scene's light's angle (<< 12; 2 more a frame) */
    s16 spin;                       /* 0x0604CFA8: the ring's turn (other variants; 0xA8 more a frame) */
    s32 hits;                       /* 0x0604CFAC: the near side's hits seen */
    s32 ring_r;                     /* 0x0604CFB0: the ring's radius (30.0 at first) */
    s32 ring_v;                     /* 0x0604CFB4: its growth (from the last hit) */
    s16 flash[3];                   /* 0x0604CFB8: the flash's colour offset (192 each) */
    s16 flash_back[3];              /* 0x0604CFBE: and back (0) */
    s32 unused[2];                  /* 0x0604CFC4 */
    s32 sea_s;                      /* 0x0604CFCC: variant 8: the sea's scale (0: not drawn) */
    s32 sea_hits;                   /* 0x0604CFD0: variant 8: the hits seen (the sea at the first) */
    s32 ticks;                      /* 0x0604CFD4: the wave job's ticks */
    s16 end_rgb[3];                 /* 0x0604CFD8: variant 8's fade at the end (0, 0, 255) */
} E25Vars;
#define E25V            ((E25Vars *)0x0604CF88)

#define E25_SKIN_LIM    (*(s32 *)0x0604CE7C)        /* e25_obj_skin: every n-th quad given attributes (1) */
#define E25_SKIN_CNT    (*(s32 *)0x0604CE80)        /* and its count */
#define E25_JOB_WAVE    0x0604CE84                  /* DSP job records: the sea's wave (17; fx_dsp_wave) */
#define E25_JOB_SEA     0x0604CEAC                  /* the sea's texture (34; +48 its VDP1 address) */
#define E25_JOB_FLICK   0x0604CEE8                  /* the flicker (17; fx_dsp_flicker) */
#define E25_JOB_A       0x0604CF10                  /* the flickering textures' (34) */
#define E25_JOB_B       0x0604CF4C
#define E25_DSP         ((s32 *)0x0604D4D0)         /* the wave's and the flicker's DSP jobs */
#define E25_TEX         ((u16 *)0x0604D4D8)         /* texture handles: the sea's, the two flickering, their parts */
#define E25_PAL         ((u16 *)0x0604D4E8)         /* the sea's colours (CRAM 0x100) */
#define E25_PAL2        ((u16 *)0x0604D5E8)         /* the flames' (CRAM 0x180) */
#define E25_GOU         ((u16 *)0x0604FEE8)         /* the sea's Gouraud entries (225; the ring's first 8) */
#define E25_TEX8        ((u16 *)0x060500B0)         /* the tongues' texture handles (strips of E25_TEX[1]) */
#define E25_TONGUE_POLY ((EfPoly *)0x06050100)
#define E25_DISC_OBJ    ((EfObj *)0x060501A0)
#define E25_SEA_OBJ     ((EfObj *)0x060501C0)
#define E25_DISC_ATTR   ((EfAttr *)0x060501E0)
#define E25_RING_ATTR   ((EfAttr *)0x06050240)
#define E25_RING_OBJ    ((EfObj *)0x060502A0)
#define E25_TONGUE_OBJ  ((EfObj *)0x060502C0)       /* four */
#define E25_SEA_POLY    ((EfPoly *)0x06050310)
/* past the block's 32 KB */
#define E25_PAL_IX      ((u16 *)0x060514B0)         /* the sea's colours' indices (i in both bytes; 0 for black) */
#define E25_PAL2_IX     ((u16 *)0x060515B0)         /* the flames': 0x80 + i, 0x80 + i - 1 (variant 1: the colour) */
#define E25_SEA_PTS     ((s32 (*)[3])0x060516B0)
#define E25_RING_POLY   ((EfPoly *)0x060522B0)
#define E25_RING_PTS    ((s32 (*)[3])0x06052350)
#define E25_DISC_POLY   ((EfPoly *)0x06052410)
#define E25_TONGUE_ATTR ((EfAttr *)0x060524B0)
#define E25_TONGUE_PTS  ((s32 (*)[18][3])0x06052510)
#define E25_SEA_ATTR    ((EfAttr *)0x06052870)
#define E25_DISC_PTS    ((s32 (*)[3])0x06053300)

#define NO_BIT_TESTS    __attribute__((optimize("no-bit-tests")))   /* a chain of == lowered to a bit mask needs
                                                                 * libgcc's variable shift */
#define E25_SHADE(n)    ((fx_wave[n][1] / 64 + 64) & 127)   /* a sea point's colour from the wave job's table */

/* an object's quads skinned (fx_obj_skin's kin, fx_tree_skin's callback in block 25): each quad's points through the
 * matrix, its corners turned so that the two lowest on the screen come first; then every E25_SKIN_LIM-th quad (the
 * count going on from call to call) gets the sea's texture and new attributes: variants 1, 4, 5 untextured (sort &
 * ~4), colour 0x8210 (5: 0x8000), 0x14E4, dir 4; the others textured (sort | 4; variant 2 double-sided), 0xC210,
 * 0x14AC, flipped but for variant 3 (only variant 8 calls it) */
ORIG(0x0604B0AC) NO_BIT_TESTS void e25_obj_skin(EfObj *o)
{
    s32 tp[4][3], k, hi, hi2, y1, y2, y;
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
        if (++E25_SKIN_CNT < E25_SKIN_LIM)
            continue;
        E25_SKIN_CNT = 0;
        k = ef_variant;
        if (k == 1 || (u32)(k - 4) <= 1) {
            t->sort &= ~4;
            t->col = ef_variant == 5 ? 0x8000 : 0x8210;
            t->atr = 0x14E4;
            t->dir = 4;
        } else {
            if (k == 2)
                t->flag = 1;
            t->sort |= 4;
            t->col = 0xC210;
            t->atr = 0x14AC;
            t->dir = ef_variant == 3 ? 2 : 34;
        }
        t->tex = E25_TEX[0];
    }
}

/* variant 8: the near side's model skinned through its part tree (fx_tree_skin, e25_obj_skin) */
ORIG(0x0604B3A4) void e25_skin_near(void)
{
    s1st_15676();
    if (ef_variant == 8)
        fx_tree_skin((u8 *)F32(EF_SIDE0, 16));
    s1st_15650();
}

/* the colour ramp (for ef_ramps_fn): even k 3k/2 (at most 31), odd k k/2, k/4: variant 1 grey (even 3k/2, odd k/2);
 * 4 green (even red and blue k, green 3k/2; odd red k/2, green k, blue k/4); 8 blue (even red and green k, blue 3k/2;
 * odd red k/4, green k/2, blue k); the others red (fx_ramp_fire: even blue and green k, red 3k/2; odd blue k/4, green
 * k/2, red k) */
ORIG(0x0604B3E4) s32 e25_ramp(s32 k)
{
    s32 a = k * 3 / 2, h = k / 2, q = k / 4, r, g, b;
    if (a > 31)
        a = 31;
    switch (ef_variant) {
    case 1:
        r = g = b = k & 1 ? h : a;
        break;
    case 4:
        if (k & 1) {
            r = h;
            g = k;
            b = q;
        } else {
            r = b = k;
            g = a;
        }
        break;
    case 8:
        if (k & 1) {
            r = q;
            g = h;
            b = k;
        } else {
            r = g = k;
            b = a;
        }
        break;
    default:
        if (k & 1) {
            r = k;
            g = h;
            b = q;
        } else {
            r = a;
            g = b = k;
        }
    }
    return (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
}

/* the sea's colours: 128 of them (blue i/4 + i%2 + 8 + 2 x variant, green (i - 48)/2, red |i%32 - 16| but at most
 * blue/4; e06_pal_fire's with red and blue swapped) to CRAM 0x100, their indices (i in both bytes; 0 for black) */
ORIG(0x0604B594) void e25_pal(void)
{
    s32 i, r, g, b, c;
    for (i = 0; i <= 127; i++) {
        g = (i - 48) / 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = i / 4 + i % 2 + 8 + ef_variant * 2;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        r = i % 32 - 16;
        if (r < 0)
            r = 16 - i % 32;
        if (r * 4 >= b)
            r = b / 4;
        c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        E25_PAL_IX[i] = c == 0x8000 ? 0 : i << 8 | i;
        E25_PAL[i] = c;
    }
    s1st_cram_queue((u32)E25_PAL, 0x100, 0x80);
}

/* the flames' colours: 128 (x = i - 96 from 97, y = 2(i - 96), z = 3/2 (i + 7 x (variant - 1) - 90), clamped; red z,
 * green y, blue x; variant 4 red y, green z, blue x; 8 red x, green y, blue z; 1 grey i - 90; black 0) to CRAM 0x180,
 * their indices (0x80 + i, 0x80 + i - 1; 0 for black; variant 1 the colours themselves: its textures are kind 1) */
ORIG(0x0604B6C4) void e25_pal2(void)
{
    s32 i, x, y, z, c;
    for (i = 0; i <= 127; i++) {
        if (ef_variant == 1) {
            x = i - 90;
            if (x < 0)
                x = 0;
            if (x > 31)
                x = 31;
            y = z = x;
        } else {
            x = i > 96 ? i - 96 : 0;
            y = (i - 96) * 2;
            if (y < 0)
                y = 0;
            if (y > 31)
                y = 31;
            z = (i + (ef_variant - 1) * 7 - 90) * 3 / 2;
            if (z > 31)
                z = 31;
            if (z < 0)
                z = 0;
        }
        if (ef_variant == 8)
            c = (z & 31) << 10 | (y & 31) << 5 | (x & 31);
        else if (ef_variant == 4)
            c = (x & 31) << 10 | (z & 31) << 5 | (y & 31);
        else
            c = (x & 31) << 10 | (y & 31) << 5 | (z & 31);
        c |= 0x8000;
        if (c == 0x8000)
            c = 0;
        E25_PAL2[i] = c;
        if (ef_variant == 1)
            E25_PAL2_IX[i] = c;
        else
            E25_PAL2_IX[i] = c ? (i + 0x80) << 8 | (i ? i + 0x7F : 0x80) : 0;
    }
    s1st_cram_queue((u32)E25_PAL2, 0x180, 0x80);
}

/* the tongues' set-up (e06_tongues_init's, the points left as they are): 8 texture handles, 6-row strips of the first
 * flickering texture from row 14; four objects of 18 points and the 8 strips between them, their attributes */
ORIG(0x0604BA48) void e25_tongues_init(void)
{
    s32 i;
    EfObj *o;
    EfAttr *t;
    EfPoly *q;
    for (i = 0; i <= 7; i++) {
        E25_TEX8[i] = ef_handle_new();
        ef_tex_part(E25_TEX8[i], E25_TEX[1], 14 + 6 * i, 6, 2);
    }
    for (i = 0, o = E25_TONGUE_OBJ; i <= 3; i++, o++) {
        o->pts = (u32)E25_TONGUE_PTS[i];
        o->npts = 18;
        o->polys = (u32)E25_TONGUE_POLY;
        o->npolys = 8;
        o->attrs = (u32)E25_TONGUE_ATTR;
    }
    for (i = 0, t = E25_TONGUE_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E25_TEX8[7 - i];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 34;
    }
    for (i = 0, q = E25_TONGUE_POLY; i <= 7; i++, q++) {
        q->v[0] = 2 * i;
        q->v[1] = 2 * i + 1;
        q->v[2] = 2 * i + 2;
        q->v[3] = 2 * i + 3;
    }
}

/* (not called in block 25) the tongues moved (e06_tongues_move's): each point eased towards the one before (by 0.4 or
 * 0.8), the heads on a 50-unit Lissajous */
ORIG(0x0604BB5C) void e25_tongues_move(void)
{
    s32 j, k, f, g, a;
    s32 *p, *q, (*h)[3];
    E25Vars *e = E25V;
    if (!e->seed)
        e->seed = sgl_rand16();
    e->seed++;
    for (j = 0; j <= 3; j++) {
        h = E25_TONGUE_PTS[j];
        for (k = 17; k > 0; k--) {
            f = k & 1 ? 0xCCCC : 0x6666;
            g = 0x10000 - f;
            p = h[k - 1];
            q = h[k];
            a = sgl_mulfx(f, p[0]);
            q[0] = a + sgl_mulfx(g, q[0]);
            a = sgl_mulfx(f, p[1]);
            q[1] = a + sgl_mulfx(g, q[1]);
            a = sgl_mulfx(f, p[2]);
            q[2] = a + sgl_mulfx(g, q[2]);
        }
        h[0][0] = sgl_cos((s16)(e->seed * (j * 0x90 + 0x400))) * 50;
        h[0][1] = sgl_sin((s16)(e->seed * (j * 80 + 0x600))) * 50;
        h[0][2] = sgl_cos((s16)(e->seed * ((j << 8) + 0x200))) * 50;
    }
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code, the textures and their
 * DSP jobs, the sea (16 x 16 points 20 apart, 225 quads with a Gouraud entry each), its colours, the ring (two circles
 * of 8 points, radius 15, 25 apart in height), the disc (two circles in x and y, radius 0 and 30), the flames'
 * colours, the tongues, the zoom to 20 degrees, the lights (the file's header). -1 if it ran already */
ORIG(0x0604BCD0) NO_BIT_TESTS s32 e25_start(void)
{
    s32 i, j, k, a, w, rad;
    s32 *p;
    EfObj *o;
    EfAttr *t;
    EfPoly *q;
    u16 *tx = E25_TEX;
    E25Vars *e = E25V;
    if (e->started)
        return -1;
    e->started = 1;
    ef_hit_wait(EF_CODE);
    E25_DSP[0] = ef_dsp_new(17, E25_JOB_WAVE, (u32)fx_dsp_wave, 0);
    tx[0] = ef_handle_new();
    s1st_tex_set(tx[0], 16, 32, 1, 0, 16);
    F32(E25_JOB_SEA, 48) = s1st_tex_addr(tx[0]);
    s1st_dsp_job_chain(34, E25_JOB_SEA, 0);
    w = ef_variant == 1 ? 32 : 64;
    tx[1] = ef_handle_new();
    s1st_tex_set(tx[1], w, 62, w / 32, 0, 16);
    tx[2] = ef_handle_new();
    s1st_tex_set(tx[2], w, 62, w / 32, 0, 16);
    tx[3] = ef_handle_new();
    ef_tex_part(tx[3], tx[1], 14, 48, 2);
    tx[4] = ef_handle_new();
    ef_tex_part(tx[4], tx[2], 14, 48, 2);
    F32(E25_JOB_A, 48) = s1st_tex_addr(tx[1]);
    F32(E25_JOB_B, 48) = s1st_tex_addr(tx[2]);
    E25_DSP[1] = ef_dsp_new(17, E25_JOB_FLICK, (u32)fx_dsp_flicker, 0);
    s1st_dsp_job_chain(17, E25_JOB_FLICK, (u32)fx_dsp_flicker);
    s1st_dsp_job_chain(34, E25_JOB_A, 0);
    s1st_dsp_job_chain(34, E25_JOB_B, 0);
    /* the sea */
    for (i = 0, q = E25_SEA_POLY; i <= 0xE0; i++, q++) {
        k = i / 15 * 16 + i % 15;
        q->v[0] = k;
        q->v[1] = k + 1;
        q->v[2] = k + 17;
        q->v[3] = k + 16;
    }
    o = E25_SEA_OBJ;
    o->pts = (u32)E25_SEA_PTS;
    o->npts = 0x100;
    o->polys = (u32)E25_SEA_POLY;
    o->npolys = 0xE1;
    o->attrs = (u32)E25_SEA_ATTR;
    for (i = 0; i <= 0xE0; i++)
        E25_GOU[i] = s1st_gou_new(0, 0, 0, 0);
    for (i = 0, t = E25_SEA_ATTR; i <= 0xE0; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = tx[0];
        t->atr = 0x14AC;
        t->col = 0;
        t->gou = E25_GOU[i];
        t->dir = 2;
    }
    for (j = 0; j <= 15; j++)
        for (k = 0; k <= 15; k++) {
            E25_SEA_PTS[j * 16 + k][0] = (k - 8) * 0x140000;
            E25_SEA_PTS[j * 16 + k][2] = (j - 8) * 0x140000;
        }
    e25_pal();
    /* the ring's and the disc's quads */
    for (i = 0; i <= 7; i++) {
        k = (i + 1) % 8;
        E25_RING_POLY[i].v[3] = E25_DISC_POLY[i].v[3] = i;
        E25_RING_POLY[i].v[2] = E25_DISC_POLY[i].v[2] = k;
        E25_RING_POLY[i].v[1] = E25_DISC_POLY[i].v[1] = k + 8;
        E25_RING_POLY[i].v[0] = E25_DISC_POLY[i].v[0] = i + 8;
    }
    o = E25_RING_OBJ;
    o->pts = (u32)E25_RING_PTS;
    o->npts = 16;
    o->polys = (u32)E25_RING_POLY;
    o->npolys = 8;
    o->attrs = (u32)E25_RING_ATTR;
    for (i = 0, t = E25_RING_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = i & 1 ? tx[2] : tx[1];
        if (ef_variant == 1) {
            t->atr = 0x14A8;
            t->col = 0xC210;
            t->gou = 0;
        } else {
            t->atr = 0x14A0;
            t->col = 0x4100;
            t->gou = E25_GOU[i];
        }
        t->dir = 2;
    }
    for (j = 0; j <= 1; j++)
        for (k = 0, a = 0; k <= 7; k++, a += 0x2000) {
            p = E25_RING_PTS[j * 8 + k];
            p[1] = -j * 0x190000;
            p[0] = sgl_mulfx(sgl_cos((s16)a), 0xF0000);
            p[2] = sgl_mulfx(sgl_sin((s16)a), 0xF0000);
        }
    o = E25_DISC_OBJ;
    o->pts = (u32)E25_DISC_PTS;
    o->npts = 16;
    o->polys = (u32)E25_DISC_POLY;
    o->npolys = 8;
    o->attrs = (u32)E25_DISC_ATTR;
    for (i = 0, t = E25_DISC_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->tex = i & 1 ? tx[4] : tx[3];
        t->sort = 71;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (j = 0, rad = 0; j <= 1; j++, rad += 0x1E0000)
        for (k = 0, a = 0; k <= 7; k++, a += 0x2000) {
            p = E25_DISC_PTS[j * 8 + k];
            p[2] = 0;
            p[0] = sgl_mulfx(sgl_cos((s16)a), rad);
            p[1] = sgl_mulfx(sgl_sin((s16)a), rad);
        }
    e25_pal2();
    e25_tongues_init();
    ef_zoom_to(20);                 /* (the original passes a second argument, 3, that ef_zoom_to doesn't read) */
    k = ef_variant;
    ef_light_set(0x6666, k == 1 || k == 8 ? 0x6666 : 0x3333, k == 1 ? 0x6666 : k == 8 ? 0xCCCC : 0x3333);
    return 0;
}

/* variants 3, 4: the camera fitted round both sides with the near side put d (ef_view's distance) out from the target
 * towards the centre, turned by a sway (half the sine of 64 x the call count, on alternate sides each call) and its
 * point (+0.75 of its own height more up) added to the fit (radius |+0x84| / 4), the near side turned to face back; a
 * heading of 0 (3) or the camera's at the first call turning 0x100 a call (4); x014_cam_fit 0, eased by 0.15 */
ORIG(0x0604C448) void e25_cam(void)
{
    s32 p[3], d, a, x, z;
    u8 **side0 = (u8 **)X014_VAR(95), *m;
    E25Vars *e = E25V;
    if ((u32)(ef_variant - 3) > 1)
        return;
    x014_fit_clear();
    ef_fit_far();
    ef_fit_near();
    if (e->flip)
        e->sway ^= 1;
    else
        e->sway++;
    d = ef_view(1, 0);
    a = (s16)(sgl_sin((s16)(e->sway << 6)) / 2);
    if (e->sway & 1)
        a = (s16)-a;
    z = sgl_mulfx(d, sgl_cos(a));
    x = sgl_mulfx(d, sgl_sin(a));
    sgl_transform_point(x, 0, z, p);
    x014_model_pos(*side0, p[0], p[1], p[2]);
    m = *side0;
    p[0] += F32(m, 116);
    x = F32(m, 120);
    p[1] += x + x * 3 / 4;
    p[2] += F32(m, 124);
    x = F32(m, 0x84) / 4;
    x014_fit_add(p, x < 0 ? -x : x);
    x014_model_turn(*side0, 0, (s16)(a + 0x8000), 0);
    s1st_15650();
    if (!e->turned) {
        e->turned = 1;
        e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    e->fits++;
    x014_fit_angles(0, ef_variant == 3 ? 0 : e->yaw);
    x014_cam_fit(0);
    ef_cam_ease(0x2666, 0, 0x640000);
    e->yaw += ef_variant == 2 ? 32 : 0x100;     /* (2 not reached here) */
    F8(EF_SCENE, 28) = 1;
}

/* the frame task (ef_begin adds it): the ramps, the camera, the scene's light, the sea, the ring (the file's header) */
ORIG(0x0604C664) NO_BIT_TESTS void e25_main_task(void)
{
    s32 i, j, k, n, a, s, w, y, amp, row, col;
    s32 *p;
    u8 **side0 = (u8 **)X014_VAR(95), *m;
    E25Vars *e = E25V;
    if (ef_scene_step())
        ef_ramps_fn(e25_ramp);
    e25_cam();
    m = EF_SCENE;
    F32(m, 12) = sgl_cos((s16)(e->orbit << 12)) * 100 + ef_mid[0];
    F32(m, 16) = -0x320000;
    F32(m, 20) = sgl_sin((s16)(e->orbit << 12)) * 100 + ef_mid[2];
    F8(m, 25) = 1;
    e->orbit += 2;
    s1st_15620();
    for (i = 0; i <= 0xFF; i++)
        E25_SEA_PTS[i][1] = fx_wave[i][0] * 0x80;
    for (i = 0; i <= 0xE0; i++) {
        row = i / 15;
        col = i % 15;
        n = row * 16 + col;
        s1st_gou_set(E25_GOU[i], E25_PAL[col && row ? E25_SHADE(n) : 0],
                     E25_PAL[col != 14 && row ? E25_SHADE(n + 1) : 0],
                     E25_PAL[col != 14 && row != 14 ? E25_SHADE(n + 17) : 0],
                     E25_PAL[col && row != 14 ? E25_SHADE(n + 16) : 0]);
    }
    k = ef_variant;
    if ((u32)(k - 1) <= 1 || (u32)(k - 3) <= 1 || k == 8) {
        if (F8(*side0, 0xF7)) {
            e->hits++;
            if (ef_variant == 8)
                s1st_sound(0x241);
            else if (e->hits == 1) {
                e->ring_h = 0x140000;
                s1st_sound(0x220);
            }
            if (e->hits == x014_hit_count(*side0, EF_ANIM0)) {
                s1st_fade(95, 1, e->flash);
                s1st_fade(95, 60, e->flash_back);
                e->ring_v = 0x10000;
                e->ring_h = 0x640000;
                s1st_sound(0x25E);
            }
        }
        if (e->ring_v) {
            e->ring_r += e->ring_v;
            e->ring_v += 0x20000;
            if (e->ring_r > 0xC7FFFF)
                F8(*side0, 0xF1) = x014_hit_count(*side0, EF_ANIM0);
        }
        for (j = 0; j <= 1; j++)
            for (k = 0, a = 0; k <= 7; k++, a += 0x2000) {
                p = E25_RING_PTS[j * 8 + k];
                p[1] = -j * e->ring_h;
                p[0] = sgl_mulfx(sgl_cos((s16)a), e->ring_r);
                p[2] = sgl_mulfx(sgl_sin((s16)a), e->ring_r);
            }
    } else {
        for (j = 0, s = 0x140000, w = 10, y = 0, amp = 0; j <= 1;
             j++, s += 0x280000, w += 20, y -= 0x410000, amp += 0x320000)
            for (k = 0, a = 0; k <= 7; k++, a += 0x2000) {
                n = j * 8 + k;
                p = E25_RING_PTS[n];
                p[1] = y + sgl_mulfx(sgl_sin(fx_wave[n][1]), amp);
                p[0] = sgl_mulfx(sgl_cos((s16)(e->spin + a)), s);
                p[2] = sgl_mulfx(sgl_sin((s16)(e->spin + a)), w << 16);
            }
    }
    e->spin += 0xA8;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(3, 1);
    s1st_15650();
    ef_view(1, 1);
    s1st_dsp_tick(E25_DSP[1]);
    s1st_15620();
    if (ef_variant == 8 && F8(*side0, 0xF7) && ++e->sea_hits == 1) {
        e->sea_s = 0x1999;
        ef_near_away();
        e25_skin_near();
    }
    if (ef_variant == 8 && e->sea_s) {
        s1st_15620();
        sgl_matrix_scale(e->sea_s, e->sea_s, e->sea_s);
        sgl_cmd_queue_obj((u32)E25_SEA_OBJ);
        s1st_15650();
        e->sea_s += 0x1999;
        if (e->sea_s > 0x20000)
            e->sea_s = 0x20000;
    }
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47) && e->ring_h)
        sgl_cmd_queue_obj((u32)E25_RING_OBJ);
    s1st_15650();
    s1st_15650();
    s1st_15650();
    if (ef_variant > 2) {
        s1st_dsp_tick(E25_DSP[0]);
        e->ticks++;
    }
    s1st_15650();
}

/* the end (stub 2): X014's place (1, 0); variant 8 a fade (0, 0, 255) and the near side's model data back; the sea's
 * Gouraud entries freed, ef_end_fade2, sound 0x220; 0 */
ORIG(0x0604CC8C) s32 e25_end(void)
{
    s32 i;
    x014_place(1, 0);
    if (ef_variant == 8) {
        s1st_fade(95, 1, E25V->end_rgb);
        ef_near_back();
    }
    for (i = 0; i <= 0xE0; i++)
        s1st_gou_free(E25_GOU[i]);
    ef_end_fade2();
    s1st_sound(0x220);
    return 0;
}
