/* The specials' effect type 19 (EFFECT.BIN block 26: ef_variant 2 Flash Gazer, Meta Dream; 3 Poison Arrow; 4
 * Pressure Bomb, Fine Mist; 5 Explode, Zero Count, Hell Napalm; 8 Gestalt; tools/decomp/effects.py, the library in
 * lib_effect.c and lib_fx.c; block 3 (e03.c) is a close relative): a whirl standing at the target. The start waits for
 * the near side's hit (ef_hit_wait) and makes two flickering textures A and B (32 x 124, kind 1, fx_dsp_flicker3), each
 * with a part of its top 120 rows and eight 16-row strips (from every 15.5 rows); four ribbons of 8 quads as block 3's
 * (only variant 7 draws them); the whirl: three spiral arms of 9 points (e26_whirl_pts) joined by 16 quads, the first
 * band on A's strips, the second on B's (sort 71, 0x14A8, variant 4 0x15A8, colour 0xC210, dir 2); 128 colours at CRAM
 * 0x180 by the variant (e26_pal); the scene's light 0.6, 0.4, 0.4 (variant 4 grey, 0.6) and X014's sound word (+126)
 * 0x25E. The frame task (run every other frame), by the variant:
 *   all: the near side's point 32 as the centre, the target's point 9 (with one side only its centre) as the middle;
 *     at the third call the colours' cycle map (and fx_pal_ember's map), then for all but 1, 6, 7 the colours cycle
 *     (4 a call); at each hit event of the near side (+0xEE) a white flash (+192 for 1 frame, back in 35) and the near
 *     side's point 17 kept in two slots in turn (block 3's blade's points: nothing here reads them).
 *   2, 3, 4, 5, 8 (the specials'): from the near side's cast moment (+0xEA) on, every call the camera fitted round both
 *     sides and turned (by at most 12 degrees in pitch, 10 in heading a call) to a pitch of -40 (2), -15 (3, 5), -25
 *     (4), -30 (8) degrees, variant 5 heading 30 degrees, the others the camera's heading at the cast; x014_cam_fit
 *     -30.0, eased by 0.1. The whirl appears at the target's middle (variants 2, 4 at the first hit; 3, 5, 8 at the last
 *     hit, with sound 0x223 and X014's sound word 0x220): it widens by 1.0 a call (x and z, mirrored), its height the
 *     square root of that (at most 4.0, the arms scaled by half of it), drawn four times a quarter turn apart about y.
 *     When the hits land on the near side (+0xF1; 2, 4 at the last hit, 3, 5, 8 15 calls after it) it sinks by 0.1 a
 *     call; at 0 the end may go on.
 *   7 (no special): block 3's trail without its narrowing: 9 positions following the near side's point (ef_near_point;
 *     a circle of 50.0 at a height of -20.0 is worked out first and overwritten), four ribbons through them, a quarter
 *     turn apart, 15.0 wide (none at the ends).
 * The end (stub 2): up to 30 frames for the whirl to sink, ef_end_fade2. e26_skin_far is not called in block 26. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604CAC0: the start ran (once only) */
    u8 done;                        /* 0x0604CAC1: the whirl has sunk (1 at first; 0 from its start) */
    u8 cast;                        /* 0x0604CAC2: the near side's cast moment seen */
    s32 fits;                       /* 0x0604CAC4: the camera's fits */
    u8 turned;                      /* 0x0604CAC8: the heading kept */
    s32 unused;                     /* 0x0604CACC */
    s8 frames;                      /* 0x0604CAD0: the frame task's calls up to 4 */
    s32 cyc;                        /* 0x0604CAD4: the colour cycle's calls (its position / 4) */
    s32 slot;                       /* 0x0604CAD8: the hits mod 2 (the kept point's slot) */
    s16 flash[3];                   /* 0x0604CADC: the flash's colour offset (192 each) */
    s16 flash_back[3];              /* 0x0604CAE2: and back (0) */
    s32 trail_n;                    /* 0x0604CAE8: variant 7: the calls (the trail's head at trail_n % 9) */
    s32 hits;                       /* 0x0604CAEC: the hit events seen */
    s32 grow;                       /* 0x0604CAF0: the whirl's calls (-1: none) */
    s32 sink;                       /* 0x0604CAF4: its sinking's calls (-1: not yet) */
    s32 delay;                      /* 0x0604CAF8: 3, 5, 8: the calls until the hits land (-1: none) */
} E26Vars;
#define E26V            ((E26Vars *)0x0604CAC0)

#define E26_POS         (*(s32 *)0x0604CA1C)        /* the colour cycle's position */
#define E26_JOB_FLICK   0x0604CA20                  /* DSP job records: the textures' flicker (17; fx_dsp_flicker3) */
#define E26_JOB_A       0x0604CA48                  /* texture A's (34; +48 its VDP1 address) */
#define E26_JOB_B       0x0604CA84                  /* texture B's */
#define E26_PITCH       (*(s32 *)0x0604CFEC)        /* the camera's pitch and heading to turn to */
#define E26_YAW         (*(s32 *)0x0604CFF0)
#define E26_TRAIL       ((s32 (*)[3])0x0604CFF4)    /* variant 7: the trail's 9 positions */
#define E26_AT          ((s32 *)0x0604D064)         /* the whirl's place (the target's middle at its start) */
#define E26_TEX_A       ((u16 *)0x0604D074)         /* texture A's handle, [1] its top 120 rows, [2-9] eight strips */
#define E26_TEX_B       ((u16 *)0x0604D08C)         /* texture B's (the same) */
#define E26_CYCLE_MAP   ((u16 *)0x0604D1A4)         /* 0x180 + (i + position) & 127 in both bytes, 0 if no colour */
#define E26_PAL         ((u16 *)0x0604D2A4)         /* the colours (CRAM 0x180) */
#define E26_W_ATTR      ((EfAttr *)0x0604F3F0)      /* the whirl's 16 quads' attributes */
#define E26_W_PTS       ((s32 (*)[3])0x0604F4B0)    /* its points (three arms of 9; room for 34) */
#define E26_W_POLY      ((EfPoly *)0x0604F650)
#define E26_ATTR        ((EfAttr (*)[8])0x0604F790) /* the four ribbons' attributes */
#define E26_KEPT        ((s32 (*)[3])0x0604F910)    /* the near side's point 17 at hits (not read) */
#define E26_OBJ         ((EfObj *)0x0604F930)       /* the four ribbons */
#define E26_BLADE_T     ((s32 *)0x0604F980)         /* (block 3's blade frame: -1, 0 at every second hit; not read) */
#define E26_W_OBJ       ((EfObj *)0x0604F990)       /* the whirl */
#define E26_POLY        ((EfPoly (*)[8])0x0604F9B0)
#define E26_PTS         ((s32 (*)[18][3])0x0604FC30) /* per ribbon 9 outer points, then 9 on its line */

/* (not called in block 26) the far side's model (the near side's without one) given the effect's attributes
 * (fx_model_attrs: fx_item_attrs2 on its items) and its part tree frosted (fx_tree_frost, its objects through
 * fx_obj_skin3 here) */
ORIG(0x0604B430) void e26_skin_far(void)
{
    fx_model_attrs(EF_FAR);         /* (the original passes a second argument, 0, that fx_model_attrs doesn't read) */
    fx_tree_frost((u8 *)F32(EF_FAR, 16));
}

/* the colours: with 0 128 to CRAM 0x180, k = i from 64 up, 127 - i below (dark in the middle, bright at both ends):
 * red k - 96 (from 97), green 2k - 192, blue (3k - 240) / 2; variant 2 red and green the other way round; 1, 5, 6, 7
 * red (3k - 240) / 2, green 2k - 192, blue i - 96 (from 97); 3 green n/2 ^ odd + 4 (1 + sin), red and blue n/4 ^ odd
 * - 8 (1 + sin), n = i - 64, the sine of i/32 turn; 4 grey: green 3's (after three dead calls of 8's kind); 8 red 8 +
 * 16 (1 + cos of 3i/128 turn), green 8 + 16 (1 + cos of i/128 turn), blue 8 + 16 (1 + sin of 13i/512 turn); each 0-31,
 * black 0. Else the cycle map: 0x180 + (i + position) & 127 in both bytes, 0 where that colour is 0 */
ORIG(0x0604B670) void e26_pal(s32 cycle)
{
    s32 i, j, k, n, r, g, b, v, a0, a1, a2, c;
    if (cycle) {
        for (i = 0; i <= 127; i++) {
            j = (i + E26_POS) & 127;
            c = j + 0x180;
            E26_CYCLE_MAP[i] = E26_PAL[j] ? c << 8 | c : 0;
        }
        return;
    }
    for (i = 0, n = -64, a0 = a1 = a2 = 0; i <= 127; i++, n++, a0 += 0x680, a1 += 0x600, a2 += 0x800) {
        k = i > 63 ? i : 127 - i;
        r = k > 96 ? k - 96 : 0;
        g = 2 * (k - 96);
        b = 3 * (k - 80) / 2;
        v = ef_variant;
        if (v == 2) {
            g = r;
            r = 2 * (k - 96);
        } else if (v == 3) {
            g = (n / 2 ^ (i & 1)) + sgl_mulfx(4, sgl_sin((s16)a2) + 0x10000);
            r = b = (n / 4 ^ (i & 1)) + sgl_mulfx(-8, sgl_sin((s16)a2) + 0x10000);
        } else if (v == 1 || (u32)(v - 5) <= 2) {
            r = b;
            b = i > 96 ? k - 96 : 0;
        } else if (v == 4) {
            sgl_mulfx(16, sgl_cos((s16)a1) + 0x10000);         /* (dead: 8's three calls) */
            sgl_mulfx(16, sgl_cos((s16)(i << 9)) + 0x10000);
            sgl_mulfx(16, sgl_sin((s16)a0) + 0x10000);
            r = g = b = (n / 2 ^ (i & 1)) + sgl_mulfx(4, sgl_sin((s16)a2) + 0x10000);
        } else if (v == 8) {
            r = sgl_mulfx(16, sgl_cos((s16)a1) + 0x10000) + 8;
            g = sgl_mulfx(16, sgl_cos((s16)(i << 9)) + 0x10000) + 8;
            b = sgl_mulfx(16, sgl_sin((s16)a0) + 0x10000) + 8;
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
        E26_PAL[i] = c == 0x8000 ? 0 : c;
    }
    s1st_cram_queue((u32)E26_PAL, 0x180, 0x80);
}

/* the whirl's points at a scale: three spiral arms (y turned 0, 45, 90 degrees, z 22.5, 10.0 out in x, scaled by s),
 * point i of each at i x (cos a, sin a, 0), a from -90 degrees in steps of 33.75 */
ORIG(0x0604BB00) void e26_whirl_pts(s32 s)
{
    s32 i, j, a, sn, cs, *p = E26_W_PTS[0];
    for (j = 0; j <= 2; j++) {
        s1st_15676();
        sgl_rot_y((s16)(j << 13));
        sgl_rot_z(0x1000);
        sgl_translate(0xA0000, 0, 0);
        sgl_matrix_scale(s, s, s);
        for (i = 0, a = -0x4000; i <= 8; i++, a += 0x1800, p += 3) {
            sn = sgl_sin((s16)a);
            cs = sgl_cos((s16)a);
            sgl_transform_point(i * cs, i * sn, 0, p);
        }
        s1st_15650();
    }
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code; the two textures
 * (32 x 124, kind 1) with their DSP jobs and the flicker job, each's part of its top 120 rows and eight strips of 16
 * rows; the four ribbons (block 3's: quads i, i + 1, i + 10, i + 9; the 120-row parts A, B in turn, 0x14A0, 0x4100, dir
 * 2; sort 71 for the first, 70 the others), their points 0; the whirl (quads k, k + 9, k + 10, k + 1 for k = 9 (i / 8)
 * + i % 8; A's strips for the first 8, B's for the others), its points at scale 1.0; the colours; the lights (0.6,
 * 0.4, 0.4; variant 4 0.6 each); X014's sound word 0x25E. -1 if it ran already */
ORIG(0x0604BBEC) s32 e26_start(void)
{
    s32 i, j, k;
    EfAttr *a;
    EfPoly *q;
    EfObj *o;
    E26Vars *e = E26V;
    if (e->started)
        return -1;
    e->started = 1;
    ef_hit_wait(EF_CODE);
    E26_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E26_TEX_A[0], 32, 124, 1, 0, 16);
    E26_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E26_TEX_B[0], 32, 124, 1, 0, 16);
    F32(E26_JOB_A, 48) = s1st_tex_addr(E26_TEX_A[0]);
    F32(E26_JOB_B, 48) = s1st_tex_addr(E26_TEX_B[0]);
    ef_dsp_new(17, E26_JOB_FLICK, (u32)fx_dsp_flicker3, 1);
    s1st_dsp_job_chain(34, E26_JOB_A, 0);
    s1st_dsp_job_chain(34, E26_JOB_B, 0);
    E26_TEX_A[1] = ef_handle_new();
    ef_tex_part(E26_TEX_A[1], E26_TEX_A[0], 0, 120, 1);
    E26_TEX_B[1] = ef_handle_new();
    ef_tex_part(E26_TEX_B[1], E26_TEX_B[0], 0, 120, 1);
    for (i = 0; i <= 7; i++) {
        E26_TEX_A[2 + i] = ef_handle_new();
        ef_tex_part(E26_TEX_A[2 + i], E26_TEX_A[0], 31 * i / 2, 16, 1);
    }
    for (i = 0; i <= 7; i++) {
        E26_TEX_B[2 + i] = ef_handle_new();
        ef_tex_part(E26_TEX_B[2 + i], E26_TEX_B[0], 31 * i / 2, 16, 1);
    }
    for (j = 0; j <= 3; j++) {
        for (i = 0, q = E26_POLY[j]; i <= 7; i++, q++) {
            q->v[0] = i;
            q->v[1] = i + 1;
            q->v[2] = i + 10;
            q->v[3] = i + 9;
        }
        o = &E26_OBJ[j];
        o->pts = (u32)E26_PTS[j];
        o->npts = 18;
        o->polys = (u32)E26_POLY[j];
        o->npolys = 8;
        o->attrs = (u32)E26_ATTR[j];
        for (i = 0, a = E26_ATTR[j]; i <= 7; i++, a++) {
            a->flag = 1;
            a->sort = j ? 70 : 71;
            a->tex = i & 1 ? E26_TEX_B[1] : E26_TEX_A[1];
            a->atr = 0x14A0;
            a->col = 0x4100;
            a->gou = 0;
            a->dir = 2;
        }
    }
    for (j = 0; j <= 3; j++)
        for (i = 0; i <= 17; i++)
            E26_PTS[j][i][0] = E26_PTS[j][i][1] = E26_PTS[j][i][2] = 0;
    for (i = 0, q = E26_W_POLY, a = E26_W_ATTR; i <= 15; i++, q++, a++) {
        k = i / 8 * 9 + i % 8;
        q->v[0] = k;
        q->v[1] = k + 9;
        q->v[2] = k + 10;
        q->v[3] = k + 1;
        a->flag = 1;
        a->sort = 71;
        a->tex = i / 8 & 1 ? E26_TEX_B[2 + i % 8] : E26_TEX_A[2 + i % 8];
        a->atr = ef_variant == 4 ? 0x15A8 : 0x14A8;
        a->col = 0xC210;
        a->gou = 0;
        a->dir = 2;
    }
    o = E26_W_OBJ;
    o->pts = (u32)E26_W_PTS;
    o->npts = 34;
    o->polys = (u32)E26_W_POLY;
    o->npolys = 16;
    o->attrs = (u32)E26_W_ATTR;
    e26_whirl_pts(0x10000);
    E26_BLADE_T[0] = -1;
    e26_pal(0);
    j = ef_variant == 4 ? 0x9999 : 0x6666;
    ef_light_set(0x9999, j, j);
    ef_light_rgb(0x9999, j, j);
    EF_VAR126 = 0x25E;
    return 0;
}

/* the whirl drawn four times, a quarter turn apart about y */
ORIG(0x0604C078) void e26_whirl_draw(void)
{
    s32 i, a;
    for (i = 0, a = 0; i <= 3; i++, a += 0x4000) {
        s1st_15620();
        sgl_rot_y((s16)a);
        sgl_cmd_queue_obj((u32)E26_W_OBJ);
        s1st_15650();
    }
}

/* the frame task (ef_begin adds it): the camera, the colours, the flash, then the whirl or (variant 7) the trail (the
 * file's header) */
ORIG(0x0604C0D0) __attribute__((optimize("no-bit-tests"))) void e26_main_task(void)  /* (no bit mask for the variant
                                                                 * tests: it needs libgcc's variable shift) */
{
    s32 p[3], i, j, k, a, h, w;
    E26Vars *e = E26V;
    u8 **side0 = (u8 **)X014_VAR(95), *m;
    k = ef_variant;
    if ((u32)(k - 2) <= 1 || (u32)(k - 4) <= 1 || k == 8) {
        if (F8(*side0, 0xEA))
            e->cast = 1;
        if (e->cast) {
            x014_fit_clear();
            ef_fit_both();
            if (!e->fits)
                ef_after_begin();
            if (!e->turned) {
                e->turned = 1;
                E26_YAW = (s16)ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
            }
            switch (ef_variant) {
            case 2:
                E26_PITCH = -0x1C71;
                break;
            case 3:
                E26_PITCH = -0xAAA;
                break;
            case 4:
                E26_PITCH = -0x11C7;
                break;
            case 5:
                E26_YAW = 0x1555;
                E26_PITCH = -0xAAA;
                break;
            case 8:
                E26_PITCH = -0x1555;
                break;
            default:                    /* (6 and 7 in the original's table: not reached here) */
                E26_PITCH = 0;
            }
            ef_cam_clamp((s16)E26_PITCH, 0x888, (s16)E26_YAW, 0x71C);
            x014_cam_fit(0xFFE20000);
            ef_cam_ease(0x1999, 0, 0x640000);
            F8(EF_SCENE, 28) = 1;
            e->fits++;
        }
    }
    x014_model_pt(*side0, 32, ef_centre);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        x014_model_pt(m, 9, ef_mid);
    else
        x014_model_mid(*side0, ef_mid);
    if (e->frames <= 2)
        e->frames++;
    if (e->frames == 3) {
        e->frames = 4;
        e26_pal(1);
        fx_pal_ember(1);
    } else {
        k = ef_variant;
        if (k != 1 && (u32)(k - 6) > 1 && e->frames == 4) {
            E26_POS = e->cyc << 2;
            e26_pal(1);
            e->cyc++;
        }
    }
    if (F8(*side0, 0xEE)) {
        s1st_fade(95, 1, e->flash);
        s1st_fade(95, 35, e->flash_back);
        k = e->slot;
        x014_model_pt(*side0, 17, E26_KEPT[k / 2 * 2 + (k & 1)]);
        k = e->slot;
        if (k & 1)
            E26_BLADE_T[k / 2] = 0;
        e->slot = (e->slot + 1) % 2;
    }
    if (ef_variant == 7) {
        /* the trail */
        e->trail_n++;
        p[0] = sgl_cos((s16)(e->trail_n << 11)) * 50;
        p[2] = sgl_sin((s16)(e->trail_n << 11)) * 50;
        p[1] = 0xFFEC0000;
        ef_near_point(p);
        k = e->trail_n % 9;
        E26_TRAIL[k][0] = p[0];
        E26_TRAIL[k][1] = p[1];
        E26_TRAIL[k][2] = p[2];
        ef_centre_save();
        ef_mid_save();
        for (i = 0; i <= 8; i++) {
            k = (e->trail_n - i) % 9;
            a = (e->trail_n - i - 1) % 9;
            ef_centre[0] = E26_TRAIL[k][0];
            ef_centre[1] = E26_TRAIL[k][1];
            ef_centre[2] = E26_TRAIL[k][2];
            ef_mid[0] = E26_TRAIL[a][0];
            ef_mid[1] = E26_TRAIL[a][1];
            ef_mid[2] = E26_TRAIL[a][2];
            ef_view(2, 0);
            for (j = 0; j <= 3; j++) {
                sgl_transform_point(i == 0 || i == 8 ? 0 : 0xF0000, 0, 0, E26_PTS[j][i]);
                sgl_transform_point(0, 0, 0, E26_PTS[j][i + 9]);
                sgl_rot_z(0x4000);
            }
            s1st_15650();
        }
        ef_centre_load();
        ef_mid_load();
        s1st_15676();
        sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
        for (j = 0; j <= 3; j++)
            sgl_cmd_queue_obj((u32)&E26_OBJ[j]);
        s1st_15650();
        return;
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    k = ef_variant;
    if ((u32)(k - 2) <= 1 || (u32)(k - 4) <= 1 || k == 8) {
        /* the whirl */
        if (e->delay >= 0 && --e->delay == 0) {
            F8(*side0, 0xF1) = x014_hit_count(*side0, EF_ANIM0);
            e->sink = 0;
        }
        if (F8(*side0, 0xEE)) {
            i = ++e->hits;
            k = ef_variant;
            if (k == 3 || k == 5 || k == 8) {
                if (e->hits == x014_hit_count(*side0, EF_ANIM0)) {
                    e->grow = 0;
                    E26_AT[0] = ef_mid[0];
                    E26_AT[1] = ef_mid[1];
                    E26_AT[2] = ef_mid[2];
                    e->done = 0;
                    s1st_sound(0x223);
                    EF_VAR126 = 0x220;
                    e->delay = 15;
                }
            } else {
                if (i == 1) {
                    e->grow = 0;
                    E26_AT[0] = ef_mid[0];
                    E26_AT[1] = ef_mid[1];
                    E26_AT[2] = ef_mid[2];
                    e->done = 0;
                }
                if (e->hits == x014_hit_count(*side0, EF_ANIM0)) {
                    F8(*side0, 0xF1) = e->hits;
                    e->sink = 0;
                }
            }
        }
        if (e->grow >= 0)
            e->grow++;
        if (e->sink >= 0)
            e->sink++;
        w = e->grow << 16;
        h = sgl_sqrt8(w);
        if (h > 0x3FFFF)
            h = 0x40000;
        if (e->sink >= 0)
            h -= e->sink * 0x1999;
        if (h < 0) {
            h = 0;
            e->done = 1;
        }
        e26_whirl_pts(h / 2);
        ef_mid[0] = ef_centre[0] = E26_AT[0];
        ef_mid[1] = ef_centre[1] = E26_AT[1];
        ef_mid[2] = ef_centre[2] = E26_AT[2];
        ef_view(1, 1);
        sgl_matrix_scale(-w, -h, -w);
        if (e->grow >= 0)
            e26_whirl_draw();
        s1st_15650();
    }
    s1st_15650();
}

/* the effect's end (stub 2): up to 30 frames until the whirl has sunk, ef_end_fade2; 0 */
ORIG(0x0604C86C) s32 e26_end(void)
{
    s32 i;
    for (i = 0; !E26V->done && i <= 29; i++)
        s1st_frame_wait(1);
    ef_end_fade2();
    return 0;
}
