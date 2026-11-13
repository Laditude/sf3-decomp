/* A summon's effect (EFFECT.BIN block 30; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Golem
 * (spell 0x36; ef_variant 1 is the first level, the others add a shock). Like blocks 59 and 62 the near side's model is
 * kept (ef_keep_side0) and swapped for the creature's (model 0x20C4), here a stone figure: it is shown scaled to
 * nothing, placed where the near side's model had point 17 (e30_main_task stage 4), and grows back to full size in
 * stage 7 while its 32 grey colours (fx_stone_ramps, fx_stone_fade) are faded in from white, its items' attributes
 * saved and set to a flat shaded look (fx_items_toggle with e30_item_attrs: sort | 4, 0xC210, 0x14AC, one of the
 * strips of texture B). The light circles the scene (its centre + 100.0 x cos / sin). Three rings of 16 quads
 * (e30_start: 17 points on two circles of tab[n], tab[n+1] radii, textured by the 120-row part of texture A or B) and a
 * disc of 32 quads in two radii (e30_objects, a 32 x 1 texture made from a 32-byte table) are drawn by the DSP jobs
 * that flicker the textures. e30_palette is the 256 colours of the texture jobs (CRAM by ef_variant). The frame task
 * is a stage machine: 0: the magic circle complete, the model kept; 1: next; 2: the model drawn slice by slice
 * (fx_vis_slice, shared by the ten summons), then freed; 3: the creature's model made; 4: it is turned and given its
 * animation; 5, 6: the sound and the items' attributes set; 7: the grey colours and the grow (40 frames, then a sine
 * fade of the white); 8: the animation started; 9: ninety frames (a shake of the camera, in variants other than 1 the
 * shock: scale of the far side's model and its animation); 10: the scene's step, back to 9 for 30 frames; the end
 * (stub 2) is fx_summon_end, shared with block 22. */
#include "effect.h"

#define x014_anim_load  CALLF(0x06088018, void, (u8 *, s32))   /* export 2: a model's animation file set (0x80 / 0xA0) */

#define E30_S           (*(s32 *)0x0604CD74)        /* the stage */
#define E30_STARTED     (*(s8 *)0x0604CD78)         /* the start ran (once only) */
#define E30_RADII       ((s32 *)0x0604CD7C)         /* the rings' radii (4, data) */
#define E30_A           (*(s32 *)0x0604CD8C)        /* the light's angle (x 0x1000) */
#define E30_WARM        (*(s8 *)0x0604CD90)         /* frames since the start, to 4 */
#define E30_FR          (*(s32 *)0x0604CD94)        /* the texture jobs' frame, from the fourth task call */
#define E30_SHK         (*(s32 *)0x0604CD98)        /* the shock rings' clock (-1: waiting) */
#define E30_CNT         (*(s32 *)0x0604CD9C)        /* stage 9's countdown */
#define E30_A3          (*(s32 *)0x0604CDA0)        /* stage 7's white fade angle */
#define E30_N7          (*(s32 *)0x0604CDA4)        /* stage 7's frames */
#define E30_ANG         (*(s16 *)0x0604CDA8)        /* the camera's swing in stages 9-10 */
#define E30_PH          (*(s16 *)0x0604D2A0)        /* the shock's phase (variants other than 1) */
#define E30_PH2         (*(s16 *)0x0604D2A2)        /* (cleared, not used) */
#define E30_JPH         (*(s32 *)0x0604CCD0)        /* the palette phase of the texture jobs */
#define E30_JOB_A       0x0604CCD4                  /* DSP job: the flicker (fx_dsp_flicker2) */
#define E30_JOB_TA      0x0604CCFC                  /* texture A's job (34; +4 its colours, +48 its VDP1 address) */
#define E30_JOB_TB      0x0604CD38                  /* B's */
#define E30_TA          ((u16 *)0x0604D2F0)         /* texture A: [0] the 32 x 124 texture, [1] its top 120 rows, [2-5] four strips of 31 */
#define E30_TB          ((u16 *)0x0604D300)
#define E30_PAL256      ((u16 *)0x0604D350)         /* 256 colours (e30_palette) */
#define E30_PT          ((s32 *)0x0604F560)         /* the model's point 17: the creature's place */
#define E30_LC          ((s32 *)0x0604F584)         /* the light's circle's centre (x, z) */
#define E30_RTEX        (*(s32 *)0x060508C8)        /* the disc's texture handle */
#define E30_PTS         ((s32 (*)[3])0x060508D0)    /* the disc's 64 points */
#define E30_ATTR        ((EfAttr *)0x06050E50)      /* its 32 attributes */
#define E30_OBJ0        ((EfObj *)0x06050FD0)       /* its object */
#define E30_POLY        ((EfPoly *)0x06051880)      /* its 32 quads */
#define E30_OBJS        ((EfObj *)0x06050E10)       /* the three rings' objects */
#define E30_RATTR       ((EfAttr *)0x06050BD0)      /* their attributes (16 each) */
#define E30_RPOLY       ((EfPoly *)0x06050FF0)      /* their quads (16 each) */
#define E30_RPTS        ((s32 (*)[3])0x060513B0)    /* their points (34 each) */

/* the disc object: a 32 x 1 texture made from a table of 32 bytes (i - 128 for the first 20, then falling by 20 / 11 from
 * -108 - (-400 + 20 i) / 11), 32 quads (2j, 2j + 1, (2j + 2) % 64 + 1, (2j + 2) % 64) on 64 points: two circles of radius
 * 20.0 and 30.0 (20.0 and 21.0 in variant 7) at 32 angles, attributes (sort 70, 0x14A0, 0x4100, flip 2) */
ORIG(0x0604B100) void e30_objects(void)
{
    s8 buf[32];
    s32 i, j, m, a, ang;
    s32 *p;
    EfPoly *q;
    EfAttr *t;
    fx_pal_grey();
    for (i = 0; i <= 31; i++)
        buf[i] = i > 19 ? -108 - (-400 + 20 * i) / 11 : i - 128;
    E30_RTEX = ef_handle_new();
    s1st_tex_set(E30_RTEX, 32, 1, 2, (u32)buf, 16);
    for (j = 0; j <= 31; j++) {
        q = &E30_POLY[j];
        q->v[0] = 2 * j;
        q->v[1] = 2 * j + 1;
        m = (2 * j + 2) % 64;
        q->v[2] = m + 1;
        q->v[3] = m;
    }
    E30_OBJ0->pts = (u32)E30_PTS;
    E30_OBJ0->npts = 64;
    E30_OBJ0->polys = (u32)E30_POLY;
    E30_OBJ0->npolys = 32;
    E30_OBJ0->attrs = (u32)E30_ATTR;
    for (j = 0; j <= 31; j++) {
        t = &E30_ATTR[j];
        t->flag = 1;
        t->sort = 70;
        t->tex = E30_RTEX;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 31; i++) {
        ang = (s16)(i * 0x800);
        for (j = 0; j <= 1; j++) {
            a = (ef_variant == 7 ? 0x10000 : 0xA0000) * j + 0x140000;
            p = E30_PTS[2 * i + j];
            p[0] = sgl_mulfx(sgl_cos(ang), a);
            p[1] = 0;
            p[2] = sgl_mulfx(sgl_sin(ang), a);
        }
    }
}

/* a model item's object given the stone look (x014_model_items's callback, through fx_items_toggle): with the flag on each
 * quad's 12 attribute bytes saved at the cursor and the quad set (sort | 4, col 0xC210, atr 0x14AC, flip 34, texture
 * B's strip n % 4); with it off they are put back (the Gouraud word kept as it is now) */
ORIG(0x0604B7C8) void e30_item_attrs(u8 *it)
{
    EfAttr *t;
    u16 *d, *s;
    u32 n;
    u16 gou;
    if (!F32(it, 4))
        return;
    t = (EfAttr *)((EfObj *)F32(it, 4))->attrs;
    for (n = 0; n < (u32)((EfObj *)F32(it, 4))->npolys; n++, t++) {
        gou = t->gou;
        if (fx_item_save) {
            d = fx_item_cur;
            fx_item_cur += 6;
            s = (u16 *)t;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
            d[4] = s[4];
            d[5] = s[5];
            t->sort |= 4;
            t->col = 0xC210;
            t->atr = 0x14AC;
            t->dir = 34;
            t->tex = fx_skin4_b[2 + (n & 3)];
        } else {
            s = fx_item_cur;
            fx_item_cur += 6;
            d = (u16 *)t;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
            d[4] = s[4];
            d[5] = s[5];
            t->gou = gou;
        }
    }
}

/* the 256 colours (E30_PAL256) of the texture jobs, brightened by d: k = i & 127 (variant 4: folded, 127 - k below 64);
 * red k - 96 (above 96), green 2 (k - 96), blue 3 (k - 80) / 2, each clamped to 0-31; variant 1: all three
 * 12 + 10 sin(k x 0x400) (green with bit 0 flipped on odd i); variant 2: 16 (1.0 + cos / sin (k x 0x800)), green 20;
 * variant 3: red 16 (1.0 + cos (k x 0x800)), green and blue 16 (1.0 + cos / sin (k x 0x400)); + d, clamped, bit 15 */
ORIG(0x0604BABC) void e30_palette(s32 d)
{
    s32 i, k, r, g, b, ang;
    for (i = 0; i <= 255; i++) {
        k = 127 & i;
        if (ef_variant == 4 && k <= 63)
            k = 127 - k;
        r = 0;
        if (k > 96)
            r = k - 96;
        g = (k - 96) * 2;
        if (g < 0)
            g = 0;
        if (g > 31)
            g = 31;
        b = 3 * (k - 80) / 2;
        if (b > 31)
            b = 31;
        if (b < 0)
            b = 0;
        if (ef_variant == 1) {
            r = 12 + sgl_mulfx(10, sgl_sin((s16)(k << 10)));
            b = r;
            g = (i & 1) ? (r ^ 1) : r;
        }
        if (ef_variant == 2) {
            ang = (s16)(k << 11);
            r = sgl_mulfx(16, 0x10000 + sgl_cos(ang));
            g = 20;
            b = sgl_mulfx(16, 0x10000 + sgl_sin(ang));
        }
        if (ef_variant == 3) {
            r = sgl_mulfx(16, 0x10000 + sgl_cos((s16)(k << 11)));
            ang = (s16)(k << 10);
            g = sgl_mulfx(16, 0x10000 + sgl_cos(ang));
            b = sgl_mulfx(16, 0x10000 + sgl_sin(ang));
        }
        r += d;
        g += d;
        b += d;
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
        E30_PAL256[i] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
}

/* the start (stub 0): the two 32 x 124 textures (A, B), their VDP1 addresses into the DSP jobs, the flicker job and
 * the two texture jobs, the 120-row part and four 31-row strips of each, then three ring objects (16 quads
 * (j, j + 1, j + 18, j + 17) on 34 points: 17 on a circle of radius tab[n], 17 on tab[n + 1], sort 71 for the first ring,
 * 70 for the others, textures A / B alternating), the colours (-32), the model ramp, the disc, zoom 55, the light
 * and a sound */
ORIG(0x0604BDE8) s32 e30_start(void)
{
    s32 n, i, j, ang, rad;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (E30_STARTED)
        return -1;
    E30_STARTED = 1;
    ef_start(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    E30_TA[0] = ef_handle_new();
    s1st_tex_set(E30_TA[0], 32, 124, 1, 0, 16);
    E30_TB[0] = ef_handle_new();
    s1st_tex_set(E30_TB[0], 32, 124, 1, 0, 16);
    F32(E30_JOB_TA, 48) = s1st_tex_addr(E30_TA[0]);
    F32(E30_JOB_TB, 48) = s1st_tex_addr(E30_TB[0]);
    ef_dsp_new(17, E30_JOB_A, (u32)fx_dsp_flicker2, 1);
    s1st_dsp_job_chain(34, E30_JOB_TA, 0);
    s1st_dsp_job_chain(34, E30_JOB_TB, 0);
    E30_TA[1] = ef_handle_new();
    ef_tex_part(E30_TA[1], E30_TA[0], 0, 120, 2);
    E30_TB[1] = ef_handle_new();
    ef_tex_part(E30_TB[1], E30_TB[0], 0, 120, 2);
    for (i = 0; i <= 3; i++) {
        E30_TA[i + 2] = ef_handle_new();
        ef_tex_part(E30_TA[i + 2], E30_TA[0], 31 * i, 31, 2);
    }
    for (i = 0; i <= 3; i++) {
        E30_TB[i + 2] = ef_handle_new();
        ef_tex_part(E30_TB[i + 2], E30_TB[0], 31 * i, 31, 2);
    }
    for (n = 0; n <= 2; n++) {
        for (j = 0; j <= 15; j++) {
            q = &E30_RPOLY[n * 16 + j];
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 18;
            q->v[3] = j + 17;
        }
        o = &E30_OBJS[n];
        o->pts = (u32)E30_RPTS[n * 34];
        o->npts = 34;
        o->polys = (u32)&E30_RPOLY[n * 16];
        o->npolys = 16;
        o->attrs = (u32)&E30_RATTR[n * 16];
        for (j = 0; j <= 15; j++) {
            t = &E30_RATTR[n * 16 + j];
            t->flag = 1;
            t->sort = n ? 70 : 71;
            t->tex = (j & 1) ? E30_TB[1] : E30_TA[1];
            t->atr = 0x14A8;
            t->col = 0xC210;
            t->gou = 0;
            t->dir = 34;
            q = &E30_RPOLY[n * 16 + j];
            q->v[0] = j;
            q->v[1] = j + 1;
            q->v[2] = j + 18;
            q->v[3] = j + 17;
        }
        for (j = 0; j <= 16; j++) {
            ang = (s16)(j * 0x1000);
            rad = E30_RADII[n];
            E30_RPTS[n * 34 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
            rad = E30_RADII[n];
            E30_RPTS[n * 34 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
            E30_RPTS[n * 34 + j][1] = 0;
            rad = E30_RADII[n + 1];
            E30_RPTS[n * 34 + 17 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
            rad = E30_RADII[n + 1];
            E30_RPTS[n * 34 + 17 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
            E30_RPTS[n * 34 + 17 + j][1] = 0;
        }
    }
    e30_palette(-32);
    ef_ramps_fn(fx_ramp_stone);
    e30_objects();
    E30_PH = 0;
    E30_PH2 = 0;
    ef_zoom_to(55);
    ef_light_set(0x6666, 0x6666, 0x6666);
    ef_sound_once(0x21F, 2);
    return 0;
}

/* the frame task (see the top for the stages) */
ORIG(0x0604C234) void e30_main_task(void)
{
    s32 buf[9];
    s32 s, i, k, a, t;
    u8 *m;
    if (ef_variant != 1 && (u32)(E30_S - 9) <= 1) {
        if (F8(EF_SIDE0, 0xF7)) {
            x014_effect_done();
            x014_model_scale(EF_SIDE1 ? EF_SIDE1 : EF_SIDE0, 0x20000, 0x8000, 0x20000);
            E30_PH = 1;
        }
        if (E30_PH == 1) {
            if (F8(EF_SCENE, 47) == 1 && F16(EF_SCENE, 48) > 1)
                E30_PH = 2;
        } else if (E30_PH == 2) {
            if (!F8(EF_SCENE, 47)) {
                E30_PH = 0;
                s1st_sound(0x253);
                x014_anim_a(EF_SIDE0, 0xA0);
                x014_exp19(EF_SIDE0, 25);
            }
        }
    }
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        F8(EF_FAR, 0x103) = 0;
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = E30_LC[0] + sgl_mulfx(sgl_cos((s16)(E30_A << 12)), 0x640000);
    F32(EF_SCENE, 20) = E30_LC[1] + sgl_mulfx(sgl_sin((s16)(E30_A << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    E30_A++;
    if (E30_WARM <= 2)
        E30_WARM++;
    if (E30_WARM == 3)
        E30_WARM = 4;
    else if (E30_WARM == 4) {
        E30_JPH = E30_FR;
        E30_FR++;
    }
    F32(E30_JOB_TB, 4) = (u32)E30_PAL256 + 4 * (E30_JPH & 63);
    F32(E30_JOB_TA, 4) = (u32)E30_PAL256 + 4 * (E30_JPH & 63);
    if (ef_variant == 1) {
        s1st_15676();
        sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
        ef_centre_save();
        x014_model_pt(EF_SIDE0, 17, E30_PT);
        ef_view(0, 1);
        ef_centre_load();
        if ((u32)(E30_S - 9) <= 1 && F8(EF_SIDE0, 0xEE) && E30_SHK < 0) {
            s1st_sound(0x254);
            E30_SHK = 0;
        }
        for (i = 0; i <= 7; i++) {
            if (E30_SHK < 0)
                break;
            k = i * 4 + E30_SHK - 28;
            if (k >= 0) {
                a = (k & 31) * (k & 31) * 0x51E;
                s1st_15620();
                sgl_matrix_scale(a, a, a);
                sgl_cmd_queue_obj((u32)E30_OBJ0);
                s1st_15650();
            }
        }
        if (E30_SHK >= 0) {
            E30_SHK++;
            if (E30_SHK > 0x7530)
                E30_SHK = 0;
        }
        s1st_15650();
        ef_view(0, 1);
        s1st_15650();
        s1st_15650();
    }
    s = E30_S;
    if ((u32)s <= 10) {
        if (s == 0) {
            if (ef_circle_t > 15) {
                E30_S = 1;
                ef_keep_side0();
                x014_preload(0x20C4);
            }
        } else if (s == 1) {
            E30_S = 2;
        } else if (s == 2) {
            if (fx_vis_slice()) {
                E30_S = 3;
                x014_side_free(0);
            }
        } else if (s == 3) {
            x014_side_new(0, ef_keep_unit, 0x20C4, 0, 1);
            E30_S = 4;
        } else if (s == 4) {
            m = EF_SIDE0;
            if (m && F8(m, 0x105)) {
                E30_S = 5;
                F8(EF_SIDE0, 0x103) = 0;
                x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
                x014_model_pos(EF_SIDE0, E30_PT[0], E30_PT[1], E30_PT[2]);
                x014_model_scale(EF_SIDE0, 0, 0, 0);
                x014_anim_load(EF_SIDE0, ef_variant == 1 ? 0x80 : 0xA0);
            }
        } else if (s == 5 || s == 6) {
            s1st_sound(0x227);
            fx_items_stone();
            E30_S = 7;
        } else if (s == 7) {
            if (E30_N7 <= 30) {
                e30_palette(2 * E30_N7 - 32);
                if (E30_N7 == 30)
                    fx_items_stone();
                fx_stone_ramps();
                fx_stone_fade(0x10000);
                sgl_word416_f1(3);
            } else {
                if (E30_N7 == 40)
                    sgl_word416_f1(1);
                fx_stone_ramps();
                t = sgl_sin((s16)(E30_A3 - 0x4000));
                t = t / 2 + 0x8000;
                E30_A3 += 0x444;
                if (E30_A3 > 0x7FFF) {
                    t = 0x10000;
                    E30_S = 8;
                }
                fx_stone_fade(t);
            }
            E30_N7++;
            x014_model_pos(EF_SIDE0, E30_PT[0], E30_PT[1], E30_PT[2] - 0x320000);
            x014_model_scale(EF_SIDE0, 0x10000, 0x10000, 0x10000);
        } else if (s == 8) {
            if (!MEMS16(X014_VAR(116))) {
                if (ef_variant == 1)
                    x014_anim_b(EF_SIDE0, 0x80);
                else {
                    x014_anim_b(EF_SIDE0, 0xA0);
                    s1st_sound(0x253);
                }
                F8(EF_SIDE0, 0x100) = 1;
                E30_S = 9;
                E30_CNT = 90;
            }
        } else if (s == 9) {
            ef_keep_preload();
            ef_stage_requeue();
            ef_fit_far();
            if (--E30_CNT == 0) {
                if (ef_variant == 1)
                    x014_effect_done();
                E30_S = 10;
            }
        } else {
            if (ef_scene_step() < 0) {
                E30_S = 9;
                ef_ramps_fn(fx_ramp_stone);
                E30_CNT = 30;
            }
        }
    }
    x014_fit_clear();
    m = EF_SIDE0;
    if (m && F8(m, 0x105)) {
        x014_cam_point(m, buf, 2);
        x014_fit_add(buf, 0xA0000);
    }
    s = E30_S;
    if ((u32)s <= 2 || (u32)(s - 5) <= 3) {
        if ((u32)s <= 2)
            ef_fit_near();
        else if (s == 8)
            ef_fit_far();
        ef_cam_clamp(-0x1555, 0, 0x71C7, 0x7D2);
        x014_cam_fit(0);
    } else if ((u32)(s - 9) <= 1) {
        x014_cam_point(EF_SIDE0, buf + 6, 2);
        a = 0;
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            x014_cam_point(EF_FAR, buf + 3, 2);
            x014_fit_add(buf + 3, F32(EF_FAR, 0x84) / 2);
            a = (s16)ef_angle_y(buf + 3, buf + 6);
        }
        E30_ANG += 0x16C;
        a = (s16)sgl_mulfx(sgl_cos((s16)E30_ANG), a);
        x014_fit_angles(a, E30_ANG);
        x014_cam_fit(0);
    }
    ef_cam_ease(0x1999, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    if ((u32)(E30_S - 9) <= 1) {
        MEMS32(CAM_POS) += 2 * (sgl_rand16() - 0x8000);
        MEMS32(CAM_POS + 4) += 2 * (sgl_rand16() - 0x8000);
        MEMS32(CAM_POS + 8) += 2 * (sgl_rand16() - 0x8000);
    }
}
