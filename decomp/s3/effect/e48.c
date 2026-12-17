/* Bolt (EFFECT.BIN block 48; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the magic circle and
 * the usual start (ef_start), the glow round the near side in the level's colours, eight bolts coming down beside
 * each other (each a zigzag of 17 segments growing a step every frame from a random place near the last, shrinking
 * towards the middle as they age; drawn over the target only), two arcs waving between the sides, a ring of 9
 * jagged spokes (new random arms every 10 frames; with variant 1 they appear one a frame) spun 20 times as sparks
 * over the target (variant 2 up), the light flashing at random with a crackle (sound 0x248), the scene's light
 * orbiting the target. Variant (ef_variant, the level + 1) 5 up is the discharge (the variant less 4): the camera on
 * the near side first, then fitted round both sides at a fixed angle, the bolts drawn without a target, a closer
 * zoom; with variant 8 the arcs are drawn three times turned. */
#include "effect.h"

typedef struct {
    s32 bolt_t;                     /* 0x0604D010: e48_bolts_draw's frames */
    s32 strip_k[4];                 /* fx_strips_init4's factors */
    s8 started;                     /* 0x0604D024: the start ran (once only) */
    s32 near_on;                    /* the near side's model showed (its +0xEE): the discharge's camera moves on */
    u8 zoomed;                      /* the discharge's zoom to 100 degrees was asked */
    s32 fit_t;                      /* the main task's frames (the fit round both sides) */
    s16 yaw;                        /* the fit's y angle (the camera's at first, then turning) */
    s8 yaw_set;
    s32 orbit_t;                    /* the scene's light orbiting the target (+2 a frame) */
    s32 wave_t;                     /* the arcs' wave */
    s32 ring_t;                     /* the ring's frame, 0-9 (new random spokes at 0) */
    s32 spin_t;                     /* the sparks' spin */
} E48Vars;
#define E48V            ((E48Vars *)0x0604D010)

#define E48_JOB_GRID    0x0604CF08                  /* DSP job records: the glow's grid (17; fx_dsp_grid16c) */
#define E48_JOB_TEX     0x0604CF30                  /* its texture (34; +48 its VDP1 address) */
#define E48_DISCHARGE   (*(s32 *)0x0604CF70)        /* the discharge (variant 5 up, the start's) */
#define E48_STRIP_ATTR  ((EfAttr *)0x0604CF74)      /* fx_strips_init4's 8 attributes: the strips' handles */
#define E48_HOOK        ((u16 *)0x0604D538)         /* the glow's hook command (VDP1) */
#define E48_RING_A      ((s32 *)0x0604D578)         /* the ring's 9 spokes: angles */
#define E48_RING_DA     ((s16 *)0x0604D5A0)         /* their turn (x 32) */
#define E48_RING_R      ((s32 *)0x0604D5B8)         /* their lengths */
#define E48_RING_DR     ((s32 *)0x0604D5E0)         /* their growth (x 8) */
#define E48_SPIN_Z      ((s16 *)0x0604D608)         /* the 20 sparks' z turns */
#define E48_SPIN_Y      ((s16 *)0x0604D630)         /* and y turns */
#define E48_GLOW_PAL    ((u16 *)0x0604DF58)         /* the glow's colours (CRAM 0x200) */
#define E48_PAL         ((u16 *)0x0604E058)         /* the bolts' colours (CRAM 0x100) */
#define E48_GLOW_TEX    (*(u16 *)0x0604E1E0)        /* the glow's texture handle */
#define E48_RING_OBJ    ((EfObj *)0x0604E1F0)
#define E48_BOLT_OBJ    ((EfObj *)0x0604E210)       /* 8 bolts */
#define E48_BOLT_POLY   ((EfPoly *)0x0604E2B0)      /* 16 */
#define E48_ARC_PTS     ((s32 (*)[3])0x0604E3F0)    /* 2 arcs x 48 points (26 used) */
#define E48_ARC_ATTR    ((EfAttr *)0x0604E870)      /* 12 */
#define E48_DIST        (*(s32 *)0x0604E900)        /* from the near side to the target at the start */
#define E48_RING_ATTR   ((EfAttr *)0x0604E910)      /* 8 */
#define E48_RING_POLY   ((EfPoly *)0x0604E970)      /* 8 */
#define E48_BOLT_PTS    ((s32 (*)[3])0x0604EA10)    /* 8 bolts x 34 points */
#define E48_BRIGHT      ((u16 *)0x0604F6D0)         /* per colour: i << 8 | i where bright, else 0 */
#define E48_ARC_OBJ     ((EfObj *)0x0604F8D0)       /* 2 arcs */
#define E48_ARC_POLY    ((EfPoly *)0x0604F900)      /* 12 */
#define E48_RING_PTS    ((s32 (*)[3])0x0604F9F0)    /* 9 spokes x 2 points */
#define E48_BOLT_ATTR   ((EfAttr *)0x0604FB70)      /* 16 */

#define E48_TARGET(m)   ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */

/* the glow's set-up (fx_glow_init_ice's with the level's colours): the hook command (a 320 x 240 polygon), the glow's
 * texture (224 x 64) and its DSP jobs (the colour cycle with variant 4), 128 colours (a ramp from the middle out:
 * blue (k - 64)/2, green 2(k - 96), red k - 96, each x 3/4, the channels swapped by the variant) to CRAM 0x200 */
ORIG(0x0604B1BC) void e48_glow_init(void)
{
    u16 *c = E48_HOOK;
    s32 i, k, r, g, b, col = 0;         /* (a variant outside 1-4: the last colour, the original a register) */
    c[0] = 4;
    c[1] = 0;
    c[2] = 0x6C0;
    c[3] = 0;
    c[4] = 0;
    c[5] = 0;
    c[14] = -1;
    c[6] = WIDE_FX_X0;
    c[7] = -120;
    c[8] = WIDE_FX_X1;
    c[9] = -120;
    c[10] = WIDE_FX_X1;
    c[11] = 119;
    c[12] = WIDE_FX_X0;
    c[13] = 119;
    s1st_hook_set((u32)c);
    E48_GLOW_TEX = ef_handle_new();
    F32(E48_JOB_TEX, 48) = s1st_tex_set(E48_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E48_JOB_GRID, (u32)fx_dsp_grid16c, 1);
    s1st_dsp_job_chain(34, E48_JOB_TEX, ef_variant == 4 ? (u32)fx_cycle_step : 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        r = k > 96 ? k - 96 : 0;
        if (r > 31)
            r = 31;
        if (r < 0)
            r = 0;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = (k - 64) / 2;
        if (b < 0)
            b = 0;
        if (b > 31)
            b = 31;
        r = r * 3 / 4 & 31;
        g = g * 3 / 4 & 31;
        b = b * 3 / 4 & 31;
        switch (ef_variant) {
        case 1:
            col = b << 10 | g << 5 | b | 0x8000;
            break;
        case 2:
            col = r << 10 | g << 5 | r | 0x8000;
            break;
        case 3:
            col = b << 10 | r << 5 | g | 0x8000;
            break;
        case 4:
            col = b << 10 | g << 5 | r | 0x8000;
            break;
        }
        E48_GLOW_PAL[i] = col;
    }
    s1st_cram_queue((u32)E48_GLOW_PAL, 0x200, 0x80);
}

/* the bolts' colours (fx_pal_hook2 for fx_strips_init4): 128 to CRAM 0x100, from the middle out (k); the first half
 * violet-white (k/2 in red and blue, green k/8, from k 48 6 + 3/2 of the rest), the second by the variant (with blue
 * k/4, from k 32 8 + 3/4 of the rest); and which are bright: the first half all but black, the second where the
 * brightness (fx_lum) is over 0x2665 */
ORIG(0x0604B720) void e48_pal_init(void)
{
    s32 i, k, g, b, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        if (i <= 63) {
            c = (k / 2 & 31) << 10 | (g & 31) << 5 | (k / 2 & 31) | 0x8000;
            E48_PAL[i] = c;
            E48_BRIGHT[i] = c == 0x8000 ? 0 : i << 8 | i;
            continue;
        }
        b = k > 31 ? (k - 32) * 3 / 4 + 8 : k / 4;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        switch (ef_variant) {
        case 1:
            c = (k / 2 & 31) << 10 | (g & 31) << 5 | (k / 2 & 31);
            break;
        case 2:
            c = (g & 31) << 10 | (k / 2 & 31) << 5 | (g & 31);
            break;
        case 3:
            c = (b & 31) << 10 | (b & 31) << 5 | (k / 2 & 31);
            break;
        default:
            c = (k / 2 & 31) << 10 | (k / 2 & 31) << 5 | (g & 31);
            break;
        }
        E48_PAL[i] = c | 0x8000;
        E48_BRIGHT[i] = fx_lum(E48_PAL[i]) > 0x2665 ? i << 8 | i : 0;
    }
    s1st_cram_queue((u32)E48_PAL, 0x100, 0x80);
}

/* the bolts' set-up: 8 objects of 34 points (zeroed) and 16 quads between them (2i, 2i + 1, 2i + 3, 2i + 2), the
 * strips' textures two quads each, order 71 */
ORIG(0x0604B954) void e48_bolts_init(void)
{
    s32 i, j, v;
    EfPoly *q;
    EfObj *o;
    EfAttr *t;
    for (i = 0, q = E48_BOLT_POLY; i <= 15; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    for (i = 0, o = E48_BOLT_OBJ; i <= 7; i++, o++) {
        o->pts = (u32)&E48_BOLT_PTS[i * 34];
        o->npts = 34;
        o->polys = (u32)E48_BOLT_POLY;
        o->npolys = 16;
        o->attrs = (u32)E48_BOLT_ATTR;
    }
    for (i = 0, t = E48_BOLT_ATTR; i <= 15; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E48_STRIP_ATTR[i / 2].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 7; i++)
        for (j = 0; j <= 33; j++) {
            E48_BOLT_PTS[i * 34 + j][0] = 0;
            E48_BOLT_PTS[i * 34 + j][1] = 0;
            E48_BOLT_PTS[i * 34 + j][2] = 0;
        }
}

/* the bolts drawn: each bolt b (frame + 4b) mod 17 segments long; its newest segment from a random place near the
 * last one's end (x, z within 40, y within 60 below), as long as 10 / (b + 1) and turned away from the middle; the
 * older ones drawn in towards it (x 0.95) and down a little each; the rest of the 34 points repeat the newest pair.
 * Bolt b at x 10b, 240 up, half scale in x and y; drawn with the discharge or over a shown target */
ORIG(0x0604BA5C) void e48_bolts_draw(void)
{
    s32 b, m, i, j, x, y, z, a, d;
    s32 (*p)[3];
    u8 *s;
    E48V->bolt_t++;
    ef_view(1, 1);
    for (b = 0; b <= 7; b++) {
        p = &E48_BOLT_PTS[b * 34];
        m = (E48V->bolt_t + b * 4) % 17;
        if (!m) {
            x = 0;
            y = 0;
            z = 0;
        } else {
            x = p[2 * (m - 1)][0] + (sgl_rand16() - 0x8000) * 40;
            z = p[2 * (m - 1)][2] + (sgl_rand16() - 0x8000) * 40;
            y = p[2 * (m - 1)][1] + (sgl_rand16() - 0x4000) * 60;
        }
        a = (s16)sgl_atan2(x, z);
        p[2 * m][0] = x;
        p[2 * m][1] = y;
        p[2 * m][2] = z;
        d = s1st_div(0xA0000, b + 1);
        p[2 * m + 1][0] = x + sgl_mulfx(sgl_cos(a), d);
        p[2 * m + 1][1] = y;
        p[2 * m + 1][2] = z + sgl_mulfx(sgl_sin(a), d);
        for (i = 0; i < 2 * m; i++) {
            p[i][0] = sgl_mulfx(p[i][0], 0xF333);
            p[i][2] = sgl_mulfx(p[i][2], 0xF333);
            p[i][1] = sgl_mulfx(p[i][1], 0xF333) + i / 2 * 0xC000;
        }
        for (j = 2 * m + 2; j <= 33; j++) {
            p[j][0] = p[j - 2][0];
            p[j][1] = p[j - 2][1];
            p[j][2] = p[j - 2][2];
        }
        s1st_15620();
        sgl_matrix_scale(0x8000, 0x8000, 0x10000);
        sgl_translate(b * 0xA0000, -0xF00000, 0);
        s = EF_SIDE1;
        if (E48_DISCHARGE || E48_TARGET(s))
            sgl_cmd_queue_obj((u32)&E48_BOLT_OBJ[b]);
        s1st_15650();
    }
    s1st_15650();
}

/* the effect's start (stub 0; once): ef_start with X014's effect code, the discharge from variant 5 (the variant less
 * 4), the glow, the strips, the distance to the target; the ring (9 x 2 points 30 apart, 8 quads), the two arcs (26
 * points, 12 quads), the bolts; the zoom to 80 degrees (45 the discharge), the lights. -1 if it ran already */
ORIG(0x0604BEB4) s32 e48_start(void)
{
    E48Vars *e = E48V;
    s32 i, j, a, r, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (e->started)
        return -1;
    e->started = 1;
    ef_start(EF_CODE);
    if (ef_variant > 4) {
        ef_variant -= 4;
        E48_DISCHARGE = 1;
    }
    e48_glow_init();
    fx_strips_init4();
    E48_DIST = fx_dist(ef_mid, ef_centre);
    for (i = 0, q = E48_RING_POLY; i <= 7; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E48_RING_OBJ;
    o->pts = (u32)E48_RING_PTS;
    o->npts = 18;
    o->polys = (u32)E48_RING_POLY;
    o->npolys = 8;
    o->attrs = (u32)E48_RING_ATTR;
    for (i = 0, t = E48_RING_ATTR; i <= 7; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E48_STRIP_ATTR[i].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, r = 0; i <= 8; i++, r += 0x1E0000)
        for (j = 0, a = 0; j <= 1; j++, a += 0x800) {
            E48_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E48_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
            E48_RING_PTS[2 * i + j][2] = 0;
        }
    for (i = 0, q = E48_ARC_POLY; i <= 11; i++, q++) {
        v = (s16)(2 * i);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    for (i = 0, o = E48_ARC_OBJ; i <= 1; i++, o++) {
        o->pts = (u32)&E48_ARC_PTS[i * 48];
        o->npts = 26;
        o->polys = (u32)E48_ARC_POLY;
        o->npolys = 12;
        o->attrs = (u32)E48_ARC_ATTR;
    }
    for (i = 0, t = E48_ARC_ATTR; i <= 11; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E48_STRIP_ATTR[i / 4].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    e48_bolts_init();
    ef_zoom_to(E48_DISCHARGE ? 45 : 80);
    ef_light_rgb(0xB333, 0xB333, 0xB333);
    ef_light_set(0x6666, 0x6666, 0x6666);
    return 0;
}

/* the frame task: the glow (the colour ramps redone when the scene's counter moves). The camera: the discharge's on
 * the near side (its point 32's height) until its model shows, then (zoom 100) fitted round both sides at fixed
 * angles; else fitted round both at a y angle turning by 0x100 a frame once the zoom is done. With the circle
 * complete: the bolts; 40 in 100 frames a white flash (31-62; 60 in 100 of them with the crackle); the scene's light
 * orbiting the target (100 out, 50 up); the arcs' points (13 pairs waving by sine); the ring's spokes; over a shown
 * target (variant 2 up) the 20 sparks spinning; the arcs drawn along the view to the target (variant 3 up) */
ORIG(0x0604C18C) void e48_main_task(void)
{
    E48Vars *e = E48V;
    s16 rgb[3];
    s32 pt[3], mp[3];
    s32 d, w, i, j, k, x, y, z, a, h, r, n, ph;
    s32 (*p)[3];
    u8 *m;
    d = (s8)ef_scene_step();
    fx_glow_draw2();
    if (d)
        ef_ramps_fn(fx_ramp_bolt);
    if (E48_DISCHARGE) {
        x014_fit_clear();
        if (F8(EF_SIDE0, 0xEE))
            e->near_on = 1;
        if (!e->near_on) {
            x014_model_pt(EF_SIDE0, 32, mp);
            w = x014_cam_point(EF_SIDE0, pt, 2);
            pt[1] = mp[1];
            x014_fit_add(pt, sgl_mulfx(w, 0x6666));
            ef_cam_clamp(0, 0x888, -0x8000, 0x888);
            x014_cam_fit(0);
            ef_cam_ease(0x1999, 0, 0x640000);
            F8(EF_SCENE, 28) = 1;
            return;
        }
        if (!e->zoomed) {
            e->zoomed = 1;
            ef_zoom_to(100);
        }
        w = x014_cam_point(EF_SIDE0, pt, 2);
        x014_fit_add(pt, sgl_mulfx(w, 0x4CCC));
        m = EF_SIDE1;
        if (E48_TARGET(m)) {
            w = x014_cam_point(EF_FAR, pt, 2);
            x014_model_mid(EF_FAR, pt);
        } else {
            pt[0] = 0;
            pt[1] = -0xF0000;
            pt[2] = 0x320000;
            w = 0xA0000;
        }
        x014_fit_add(pt, w);
        ef_cam_clamp(0xE38, 0x888, -0x78E4, 0x888);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else {
        x014_fit_clear();
        ef_fit_both();
        if (!e->yaw_set) {
            e->yaw_set = 1;
            e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
        }
        e->fit_t++;
        x014_fit_angles(0, e->yaw);
        x014_cam_fit(0);
        if (ef_zoom_busy())
            ef_cam_ease(0x4CCC, 0, 0x640000);
        else {
            ef_cam_ease(0x2666, 0, 0x640000);
            e->yaw += 0x100;
        }
    }
    F8(EF_SCENE, 28) = 1;
    if (ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    e48_bolts_draw();
    n = 0;
    if (s1st_random(100) <= 39) {
        n = (sgl_rand16() & 31) + 31;
        if (s1st_random(100) <= 59)
            ef_sound_every(0x248, 15);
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
    /* the arcs: 13 pairs of points, z 2/3 apart, x and y waving (sines of sines) with the wave's frame */
    for (k = 0; k <= 1; k++) {
        ph = k * 16;
        p = &E48_ARC_PTS[k * 48];
        for (j = 0; j <= 12; j++) {
            if (!j) {
                x = 0;
                y = 0;
                z = sgl_mulfx(j << 16, 0xAAAA);
            } else {
                r = sgl_sin((s16)(j * 0x9D8)) * 15;
                z = sgl_mulfx(j << 16, 0xAAAA);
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
    /* the ring's spokes: every 10 frames new random angles, turns, lengths (20 apart) and growth, else turned and
     * grown (twice a frame); with variant 1 spoke i shows from the ring's frame i on (the last one's points till then) */
    for (i = 0; i <= 8; i++) {
        if (!e->ring_t) {
            r = sgl_rand16() & 0xFFF;
            E48_RING_A[i] = r;
            E48_RING_DA[i] = sgl_mulfx(sgl_rand16(), 0x7FF - r);
        } else
            E48_RING_A[i] += (s16)(E48_RING_DA[i] / 32);
        for (j = 0, a = 0; j <= 1; j++, a += 0x200) {
            if (!e->ring_t) {
                E48_RING_R[i] = sgl_rand16() * 40 + i * 0x140000;
                E48_RING_DR[i] = sgl_rand16();
            } else
                E48_RING_R[i] += E48_RING_DR[i] / 8;
            if (ef_variant != 1 || e->ring_t >= i) {
                E48_RING_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)(E48_RING_A[i] + a)), E48_RING_R[i]);
                E48_RING_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)(E48_RING_A[i] + a)), E48_RING_R[i]);
            } else {
                E48_RING_PTS[2 * i + j][0] = E48_RING_PTS[2 * i + j - 2][0];
                E48_RING_PTS[2 * i + j][1] = E48_RING_PTS[2 * i + j - 2][1];
            }
            E48_RING_PTS[2 * i + j][2] = 0;
        }
    }
    e->ring_t = (e->ring_t + 1) % 10;
    ef_view(3, 1);
    /* the sparks: the ring drawn 20 times at half scale, circling 5 round the target (50 up but with variant 4),
     * every other one flipped, turned by random amounts with the spin's frame, every other one smaller (0.3) */
    m = EF_SIDE1;
    if (ef_variant > 1 && E48_TARGET(m)) {
        if (!e->spin_t)
            for (i = 0; i <= 19; i++) {
                E48_SPIN_Z[i] = sgl_rand16() * 2;
                E48_SPIN_Y[i] = sgl_rand16() * 2;
            }
        s1st_15620();
        if (ef_variant <= 3)
            sgl_translate(0, -0x320000, 0);
        x = sgl_mulfx(0x50000, sgl_cos((s16)(e->spin_t << 11)));
        y = sgl_mulfx(0x50000, sgl_sin((s16)(e->spin_t << 11)));
        sgl_translate(y, 0, x);
        for (i = 0; i <= 19; i++) {
            s1st_scale_diag(0x8000, 0x8000, 0x8000);
            if (i & 1)
                sgl_rot_x(-0x8000);
            sgl_rot_z((s16)sgl_sin((s16)sgl_sin((s16)(E48_SPIN_Z[i] * e->spin_t / 256))));
            sgl_rot_y((s16)sgl_sin((s16)sgl_sin((s16)(E48_SPIN_Y[i] * e->spin_t / 256))));
            if ((e->spin_t ^ i) & 1)
                sgl_matrix_scale(0x4CCC, 0x4CCC, 0x4CCC);
            sgl_cmd_queue_obj((u32)E48_RING_OBJ);
        }
        s1st_15650();
        e->spin_t++;
    }
    s1st_15650();
    /* the arcs along the view from the near side to the target (or to 40 above the near side; the discharge without
     * a target: to 10 above the middle), z scaled to its length / 8, each twice (the second turned half round); with
     * variant 4 of the discharge twice more, turned a third and twice as wide */
    ef_near_point(ef_centre);
    m = EF_SIDE1;
    if (E48_TARGET(m))
        ef_far_point(ef_mid);
    else if (E48_DISCHARGE) {
        ef_mid[0] = 0;
        ef_mid[1] = -0xA0000;
        ef_mid[2] = 0;
    } else
        x014_model_mid(EF_SIDE0, ef_mid);
    ef_mid_save();
    m = EF_SIDE1;
    if (!E48_TARGET(m)) {
        ef_mid[0] = ef_centre[0];
        ef_mid[1] = ef_centre[1] - 0x280000;
        ef_mid[2] = ef_centre[2];
    }
    h = ef_view(2, 1);
    ef_mid_load();
    if (ef_variant > 2)
        for (k = 0; k <= 1; k++)
            for (j = 0, a = 0; j <= 1; j++, a += 0x8000) {
                s1st_15620();
                sgl_rot_z((s16)a);
                sgl_matrix_scale(0x10000, 0x10000, h / 8);
                sgl_cmd_queue_obj((u32)&E48_ARC_OBJ[k]);
                if (ef_variant == 4 && E48_DISCHARGE) {
                    sgl_rot_z(0x5555);
                    sgl_matrix_scale(0x20000, 0x20000, 0x10000);
                    sgl_cmd_queue_obj((u32)&E48_ARC_OBJ[k]);
                    sgl_rot_z(0x5555);
                    sgl_matrix_scale(0x20000, 0x20000, 0x10000);
                    sgl_cmd_queue_obj((u32)&E48_ARC_OBJ[k]);
                }
                s1st_15650();
            }
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): a white fade, ef_end_fade; 0 */
ORIG(0x0604CD60) s32 e48_end(void)
{
    s16 rgb[3];
    rgb[0] = 0x80;
    rgb[1] = 0x80;
    rgb[2] = 0x80;
    s1st_fade(29, 1, rgb);
    ef_end_fade();
    return 0;
}
