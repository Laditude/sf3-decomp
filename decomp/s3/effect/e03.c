/* The specials' effect type 8 (EFFECT.BIN block 3, 13 specials, e.g. Heat Wave, Vortex; tools/decomp/effects.py, the
 * library in lib_effect.c and lib_fx.c): no magic circle; the start waits for the near side's hit (ef_hit_wait), makes
 * the two flickering textures (A and B, 64 x 124, each with a part of its top 120 rows and four strips of 31 rows;
 * fx_dsp_flicker3; its job chained again but for variant 3), four ribbons of 8 quads (9 x 2 points, the textures'
 * 120-row parts A and B in turn; order 71 for the first, 70 the others) and 128 colours at CRAM 0x180 (e03_pal: dark,
 * then blue from 81, green and red from 97, up to white; variants 1, 5-8 red first, a fire ramp; 4 hues from cosines),
 * zooms to 55 degrees and lights the scene red (0.6, 0.4, 0.4; variant 4 grey, 0.6). The frame task (run every other
 * frame) puts the scene's light circling the target (its point 9, 100 out, at height 50, a turn in 8 calls); from its
 * fourth call the colours go through the cycle map (variants 2, 3: cycling, 4 a call). By the variant (ef_variant,
 * the special's variant + 1; 2 and 3 no special uses):
 *   4, 5, 7, 8: a trail of 9 positions. At the near side's cast moment (its +0xEA; 7 and 8 at the first hit as well)
 *     sound 0x21A and the trail laid at the near side's point (fx_near_point); its head then follows that point, from
 *     the last hit circling the target (10 out, a turn in 8 calls, bobbing 15 high) while the trail narrows (15.0,
 *     0.5 less a call); four ribbons through the positions, a quarter turn apart round the trail's line, 15.0 wide
 *     (none at its ends). The hits counted on the near side (+0xF1): 4, 5 one each; 7 all at the last; 8 2 at the
 *     last, 1 between (none at the first).
 *   1, 2, 3, 6: a blade. At each hit a white flash (+192 for 1 frame, back in 15) and the near side's point 17 kept,
 *     the hits taking two slots in turn; at every second hit (and a single one, its second point 30.0 nearer in z, the
 *     target's point 150.0 out in z) sound 0x21A and the blade's 121 calls: at 14 the near side's +0xF1 = 2 and sound
 *     0x220; one ribbon from the middle of the two points towards the target, its far end out by the distance x
 *     call / 10, its strips stepping every 4 calls, drawn three times (turned 0, +90 and -90 degrees about its line)
 *     scaled in x and y by a height falling from 1.0 to 0 from call 15 in 20 calls (variant 6: two such sets, 10.0 to
 *     either side, the second copy of each 0.3 high and turned the other way on the second side).
 * The end (stub 2): 15 frames, ef_end_fade2 (fx_end_wait15). */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604CB70: the start ran (once only) */
    s32 orbit;                      /* 0x0604CB74: the light's angle (<< 12; 2 more a frame) */
    s8 frames;                      /* 0x0604CB78: the frame task's frames up to 4 */
    s32 cyc;                        /* 0x0604CB7C: variants 2, 3: the colour cycle's frames (its position / 4) */
    s32 trail_n;                    /* 0x0604CB80: 4, 5, 7, 8: the frames (the trail's head at trail_n % 9) */
    s32 hits;                       /* 0x0604CB84: the hits landed */
    s8 state;                       /* 0x0604CB88: 0 waiting, 1 the trail following the near side, 2 circling the
                                     * target */
    s32 nhits;                      /* 0x0604CB8C: the hits in the near side's animation */
    s32 narrow;                     /* 0x0604CB90: the frames in state 2 (the trail 0.5 narrower each) */
    s32 slot;                       /* 0x0604CB94: 1, 2, 3, 6: the hits mod 2 (the kept point's slot) */
    s16 flash[3];                   /* 0x0604CB98: the flash's colour offset (192 each) */
    s16 flash_back[3];              /* 0x0604CB9E: and back (0) */
    s32 height;                     /* 0x0604CBA4: the blade's height x -10 (-10.0, 0.5 more a frame from frame 15) */
} E03Vars;
#define E03V            ((E03Vars *)0x0604CB70)

#define E03_POS         (*(s32 *)0x0604CACC)        /* the colour cycle's position */
#define E03_JOB_FLICK   0x0604CAD0                  /* DSP job records: the textures' flicker (17; fx_dsp_flicker3) */
#define E03_JOB_A       0x0604CAF8                  /* texture A's (34; +48 its VDP1 address) */
#define E03_JOB_B       0x0604CB34                  /* texture B's */
#define E03_TRAIL       ((s32 (*)[3])0x0604D098)    /* the trail's 9 positions */
#define E03_TEX_A       ((u16 *)0x0604D108)         /* texture A's handle, [1] its top 120 rows, [2-5] four strips */
#define E03_TEX_B       ((u16 *)0x0604D118)         /* texture B's (the same) */
#define E03_CYCLE_MAP   ((u16 *)0x0604D228)         /* 0x180 + (i + position) & 127 in both bytes, 0 if no colour */
#define E03_PAL         ((u16 *)0x0604D328)         /* the colours (CRAM 0x180) */
#define E03_ATTR        ((EfAttr (*)[8])0x0604F470) /* the four ribbons' attributes */
#define E03_KEPT        ((s32 (*)[3])0x0604F5F0)    /* the blade's two points (the near side's point 17 at hits) */
#define E03_OBJ         ((EfObj *)0x0604F610)       /* the four ribbons */
#define E03_BLADE_T     ((s32 *)0x0604F660)         /* [0] the blade's frame (-1: none) */
#define E03_POLY        ((EfPoly (*)[8])0x0604F670)
#define E03_PTS         ((s32 (*)[18][3])0x0604F8F0) /* per ribbon 9 outer points, then 9 on its line */

/* the colours: with 0 128 to CRAM 0x180, i: red i - 96 (from 97), green 2i - 192, blue (3i - 240) / 2, each 0-31
 * (variants 1, 5-8 red and blue the other way round; 4: red 8 + 16 (1 + cos of 3i/128 turn), green 16 (1 + cos of
 * i/128 turn), blue 8 + 16 (1 + sin of 13i/512 turn), after three dead calls of the same kind), black 0; else the
 * cycle map: 0x180 + (i + position) & 127 in both bytes, 0 where that colour is 0 */
ORIG(0x0604B60C) void e03_pal(s32 cycle)
{
    s32 i, j, r, g, b, a, c;
    if (cycle) {
        for (i = 0; i <= 127; i++) {
            j = (i + E03_POS) & 127;
            c = j + 0x180;
            E03_CYCLE_MAP[i] = E03_PAL[j] ? c << 8 | c : 0;
        }
        return;
    }
    for (i = 0; i <= 127; i++) {
        r = i > 96 ? i - 96 : 0;
        g = 2 * i - 0xC0;
        b = (3 * i - 0xF0) / 2;
        j = ef_variant;
        if (j == 1 || (u32)(j - 6) <= 1 || j == 5 || j == 8) {
            c = r;
            r = b;
            b = c;
        }
        if (ef_variant == 4) {
            sgl_mulfx(16, sgl_cos((s16)(i << 11)) + 0x10000);   /* (overwritten at once) */
            a = (s16)(i << 10);
            sgl_mulfx(16, sgl_cos(a) + 0x10000);
            sgl_mulfx(16, sgl_sin(a) + 0x10000);
            r = sgl_mulfx(16, sgl_cos((s16)(i * 0x600)) + 0x10000) + 8;
            g = sgl_mulfx(16, sgl_cos((s16)(i << 9)) + 0x10000);
            b = sgl_mulfx(16, sgl_sin((s16)(i * 0x680)) + 0x10000) + 8;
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
        E03_PAL[i] = c == 0x8000 ? 0 : c;
    }
    s1st_cram_queue((u32)E03_PAL, 0x180, 0x80);
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code; the two textures
 * (64 x 124) with their DSP jobs and the flicker job (chained but for variant 3), each's part of its top 120 rows and
 * four strips of 31 rows; the four ribbons (quads i, i + 1, i + 10, i + 9; the textures' 120-row parts A, B in turn,
 * 0x14A0, 0x4100, dir 2), their points 0; no blade; the colours; zoom to 55 degrees; the scene's light and its rgb
 * (0.6, 0.4, 0.4; variant 4 0.6 each). -1 if it ran already */
ORIG(0x0604B9B8) s32 e03_start(void)
{
    s32 i, j;
    u16 *t;
    EfAttr *a;
    EfPoly *q;
    EfObj *o;
    if (E03V->started)
        return -1;
    E03V->started = 1;
    ef_hit_wait(EF_CODE);
    E03_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E03_TEX_A[0], 64, 124, 2, 0, 16);
    E03_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E03_TEX_B[0], 64, 124, 2, 0, 16);
    F32(E03_JOB_A, 48) = s1st_tex_addr(E03_TEX_A[0]);
    F32(E03_JOB_B, 48) = s1st_tex_addr(E03_TEX_B[0]);
    ef_dsp_new(17, E03_JOB_FLICK, (u32)fx_dsp_flicker3, 1);
    if (ef_variant != 3)
        s1st_dsp_job_chain(17, E03_JOB_FLICK, (u32)fx_dsp_flicker3);
    s1st_dsp_job_chain(34, E03_JOB_A, 0);
    s1st_dsp_job_chain(34, E03_JOB_B, 0);
    E03_TEX_A[1] = ef_handle_new();
    ef_tex_part(E03_TEX_A[1], E03_TEX_A[0], 0, 120, 2);
    E03_TEX_B[1] = ef_handle_new();
    ef_tex_part(E03_TEX_B[1], E03_TEX_B[0], 0, 120, 2);
    for (j = 0, t = E03_TEX_A; j <= 1; j++, t = E03_TEX_B)
        for (i = 0; i <= 3; i++) {
            t[2 + i] = ef_handle_new();
            ef_tex_part(t[2 + i], t[0], 31 * i, 31, 2);
        }
    for (j = 0; j <= 3; j++) {
        for (i = 0, q = E03_POLY[j]; i <= 7; i++, q++) {
            q->v[0] = i;
            q->v[1] = i + 1;
            q->v[2] = i + 10;
            q->v[3] = i + 9;
        }
        o = &E03_OBJ[j];
        o->pts = (u32)E03_PTS[j];
        o->npts = 18;
        o->polys = (u32)E03_POLY[j];
        o->npolys = 8;
        o->attrs = (u32)E03_ATTR[j];
        for (i = 0, a = E03_ATTR[j]; i <= 7; i++, a++) {
            a->flag = 1;
            a->sort = j ? 70 : 71;      /* (the first ribbon's: the original tests ef_variant for 1 or 6, then sets
                                         * 71 either way) */
            a->tex = i & 1 ? E03_TEX_B[1] : E03_TEX_A[1];
            a->atr = 0x14A0;
            a->col = 0x4100;
            a->gou = 0;
            a->dir = 2;
        }
    }
    for (j = 0; j <= 3; j++)
        for (i = 0; i <= 17; i++)
            E03_PTS[j][i][0] = E03_PTS[j][i][1] = E03_PTS[j][i][2] = 0;
    E03_BLADE_T[0] = -1;
    e03_pal(0);
    ef_zoom_to(55);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
    j = ef_variant == 4 ? 0x9999 : 0x6666;
    ef_light_set(0x9999, j, j);
    ef_light_rgb(0x9999, j, j);
    return 0;
}

/* the frame task (ef_begin adds it): the light, the colour cycle and the trail or the blade by the variant (the file's
 * header) */
ORIG(0x0604BE00) void e03_main_task(void)
{
    s32 p[3], i, j, k, a, d, t, s;
    E03Vars *e = E03V;
    u8 **side0 = (u8 **)X014_VAR(95), *sc;
    x014_model_pt(*side0, 32, ef_centre);
    k = ef_variant;
    if (k != 1 && k != 6)
        x014_model_pt(EF_FAR, 9, ef_mid);
    sc = EF_SCENE;
    s = sgl_mulfx(sgl_cos((s16)(e->orbit << 12)), 0x640000);
    F32(sc, 12) = ef_mid[0] + s;
    F32(sc, 16) = 0xFFCE0000;
    s = sgl_mulfx(sgl_sin((s16)(e->orbit << 12)), 0x640000);
    F32(sc, 20) = ef_mid[2] + s;
    F8(sc, 25) = 1;
    e->orbit += 2;
    if (e->frames <= 2)
        e->frames++;
    if (e->frames == 3) {
        e->frames = 4;
        e03_pal(1);
        fx_pal_ember(1);
    } else {
        k = ef_variant;
        if (k != 1 && (u32)(k - 4) > 1 && (u32)(k - 6) > 1 && k != 8 && e->frames == 4) {
            E03_POS = e->cyc << 2;
            e03_pal(1);
            e->cyc++;
        }
    }
    k = ef_variant;
    if ((u32)(k - 7) <= 1 || (u32)(k - 4) <= 1) {
        /* 4, 5, 7, 8: the trail */
        e->trail_n++;
        fx_near_point(p);
        if (F8(*side0, 0xF7)) {
            e->hits++;
            e->nhits = x014_hit_count(*side0, EF_ANIM0);
            k = ef_variant;
            if (k == 7) {
                if (e->hits == e->nhits)
                    F8(*side0, 0xF1) = e->nhits;
            } else if (k != 8)
                F8(*side0, 0xF1) = 1;
            else if (e->hits != 1)
                F8(*side0, 0xF1) = e->hits == e->nhits ? 2 : 1;
            if (e->hits == e->nhits)
                e->state = 2;
        }
        /* (the original's second test reads ef_variant != 8 || ef_variant != 7, always true: so 7 and 8 start at
         * the cast moment as well) */
        if (((u32)(ef_variant - 7) <= 1 && F8(*side0, 0xF7) && e->hits == 1) || F8(*side0, 0xEA)) {
            ef_sound_once(0x21A, 2);
            e->state = 1;
            for (i = 0; i <= 8; i++) {
                k = i % 9;
                E03_TRAIL[k][0] = p[0];
                E03_TRAIL[k][1] = p[1];
                E03_TRAIL[k][2] = p[2];
            }
        }
        d = e->trail_n;
        if (e->state == 1) {
            k = d % 9;
            E03_TRAIL[k][0] = p[0];
            E03_TRAIL[k][1] = p[1];
            E03_TRAIL[k][2] = p[2];
        } else if (e->state == 2) {
            e->narrow++;
            s = sgl_mulfx(sgl_cos((s16)(d << 13)), 0xA0000);
            E03_TRAIL[d % 9][0] = ef_mid[0] + s;
            s = sgl_mulfx(sgl_sin((s16)(d << 11)), 0xF0000);
            E03_TRAIL[d % 9][1] = ef_mid[1] + s;
            s = sgl_mulfx(sgl_sin((s16)(d << 13)), 0xA0000);
            E03_TRAIL[d % 9][2] = ef_mid[2] + s;
        }
        ef_centre_save();
        ef_mid_save();
        for (i = 0; i <= 8; i++) {
            k = (e->trail_n - i) % 9;
            a = (e->trail_n - i - 1) % 9;
            ef_centre[0] = E03_TRAIL[k][0];
            ef_centre[1] = E03_TRAIL[k][1];
            ef_centre[2] = E03_TRAIL[k][2];
            ef_mid[0] = E03_TRAIL[a][0];
            ef_mid[1] = E03_TRAIL[a][1];
            ef_mid[2] = E03_TRAIL[a][2];
            ef_view(2, 0);
            for (j = 0; j <= 3; j++) {
                if (i == 0 || i == 8)
                    s = 0;
                else if (e->narrow) {
                    s = 0xF0000 - (s32)((u32)e->narrow << 8 >> 1 << 8);
                    if (s < 0)
                        s = 0;
                } else
                    s = 0xF0000;
                sgl_transform_point(s, 0, 0, E03_PTS[j][i]);
                sgl_transform_point(0, 0, 0, E03_PTS[j][i + 9]);
                sgl_rot_z(0x4000);
            }
            s1st_15650();
        }
        ef_centre_load();
        ef_mid_load();
        if (!e->state)
            return;
        s1st_15676();
        sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
        for (j = 0; j <= 3; j++)
            sgl_cmd_queue_obj((u32)&E03_OBJ[j]);
        s1st_15650();
        return;
    }
    /* 1, 2, 3, 6: the blade */
    if (F8(*side0, 0xF7)) {
        s1st_fade(95, 1, e->flash);
        s1st_fade(95, 15, e->flash_back);
        k = e->slot;
        x014_model_pt(*side0, 17, E03_KEPT[k / 2 * 2 + (k & 1)]);
        k = e->slot;
        if (k & 1) {
            E03_BLADE_T[k / 2] = 0;
            s1st_sound(0x21A);
        }
        if (x014_hit_count(*side0, EF_ANIM0) == 1) {
            E03_BLADE_T[0] = 0;
            s1st_sound(0x21A);
            E03_KEPT[1][0] = E03_KEPT[0][0];
            E03_KEPT[1][1] = E03_KEPT[0][1];
            E03_KEPT[1][2] = E03_KEPT[0][2] - 0x1E0000;
            ef_mid[2] = 0x960000;
        }
        e->slot = (e->slot + 1) % 2;
    }
    t = E03_BLADE_T[0];
    if (t == -1)
        return;
    E03_BLADE_T[0] = t + 1;
    if (t > 120)
        E03_BLADE_T[0] = -1;
    if (t == 14) {
        F8(*side0, 0xF1) = 2;
        s1st_sound(0x220);
    }
    if (t > 14) {
        e->height += 0x8000;
        if (e->height >= 0)
            e->height = 0;
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_centre[0] = (E03_KEPT[0][0] + E03_KEPT[1][0]) / 2;
    ef_centre[1] = (E03_KEPT[0][1] + E03_KEPT[1][1]) / 2;
    ef_centre[2] = (E03_KEPT[0][2] + E03_KEPT[1][2]) / 2;
    d = ef_view(0, 1);
    {
        /* one ribbon (the original loops over the first only): its quads from (8 - (t/4) % 9) on, cycling over the 9
         * positions, the textures A and B in turn by t/4 + i */
        s32 (*pt)[3] = E03_PTS[0];
        s32 s5 = 8 - t / 4 % 9, s6 = (9 - t / 4 % 9) % 9, s7 = 8 - (t / 4 + 1) % 9, s8 = 8 - (t / 4 + 2) % 9;
        EfObj *o = E03_OBJ;
        for (i = 0; i <= 7; i++) {
            EfPoly *q = &E03_POLY[0][i];
            j = (s5 + i + 9) % 9;
            k = (s5 + i + 10) % 9;
            q->v[0] = j;
            q->v[1] = k;
            q->v[2] = k + 9;
            q->v[3] = j + 9;
            E03_ATTR[0][i].tex = (t / 4 + i) & 1 ? E03_TEX_B[1] : E03_TEX_A[1];
        }
        pt[s5][0] = 0;
        pt[s5][2] = sgl_mulfx(d, t * 0x1999);
        pt[s5][1] = 0;
        pt[s5 + 9][0] = 0;
        pt[s5 + 9][2] = pt[s5][2];
        pt[s5 + 9][1] = 0;
        pt[s6][1] = (t % 4 + 1) * e->height;
        pt[s7][1] = 0;
        pt[s8][1] = (3 - t % 4) * e->height;
        if (ef_variant == 6) {
            for (k = 0, a = 0; k <= 1; k++, a += 0x140000) {
                s1st_15620();
                sgl_translate(a - 0xA0000, 0, 0);
                s = -e->height / 10;
                sgl_matrix_scale(s, s, 0x10000);
                sgl_cmd_queue_obj((u32)o);
                sgl_matrix_scale(0x10000, 0x10000, 0x10000);
                sgl_rot_z(k ? -0x4000 : 0x4000);
                s1st_15620();
                sgl_matrix_scale(0x10000, 0x4CCC, 0x10000);
                sgl_cmd_queue_obj((u32)o);
                s1st_15650();
                sgl_rot_z(-0x8000);
                sgl_cmd_queue_obj((u32)o);
                s1st_15650();
            }
        } else {
            s1st_15620();
            s = -e->height / 10;
            sgl_matrix_scale(s, s, 0x10000);
            sgl_cmd_queue_obj((u32)o);
            sgl_matrix_scale(0x10000, 0x10000, 0x10000);
            sgl_rot_z(0x4000);
            sgl_cmd_queue_obj((u32)o);
            sgl_rot_z(-0x8000);
            sgl_cmd_queue_obj((u32)o);
            s1st_15650();
        }
    }
    s1st_15650();
    s1st_15650();
}
