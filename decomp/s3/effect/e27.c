/* The breaths (EFFECT.BIN block 27; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): the spells Fire
 * Breath (0x1E, 3 levels), Blizzard Breath (0x1F, 3), Bubble Breath (0x23, 2), Acid Breath (0x24, 2) and the specials of
 * effect type 29: variant 5 Fire Breath, 7 Acid Breath, 8 Blizzard Breath, 10 Breath Geyser.
 *
 * The variants: the start turns ef_variant (the effect code's variant + 1: a spell's level + 1, a special's variant + 1)
 * into the breath's colours: 11 (Breath Geyser) -> 1 with the geyser; 6-10 -> 1-5 (Fire Breath 1, Acid Breath 3,
 * Blizzard Breath 4) with the special's flag, which 5 sets too. Colours by the result: 1 fire, 2 fire (paler), 3 purple
 * (acid), 4 blue (ice), 5 grey (no breath has it). The spells' colours follow their level alone (the block never reads
 * the spell's number): Fire, Blizzard, Bubble and Acid Breath all show fire at level 1, paler fire at 2, purple at 3.
 *
 * The start (stub 0; no magic circle: ef_hit_wait) makes two flickering fire textures A and B (32 x 124; variant 5: 16 x
 * 124, kind 1) with their DSP jobs (fx_dsp_flicker4), five 24-row strips of each, a cone of 40 quads (6 rings of 8
 * points; the strips from the top ring down, A and B in turn, order 71) and 128 fire colours at CRAM 0x180 with their
 * map (e27_pal, by the variant); the lights (variants 1, 2: 0.6, 0.4, 0.4; 3: 0.6, 0.4, 0.6; 4: 0.4, 0.4, 0.6); for the
 * spells the far side's colour ramps (32-38, e27_ramp), variant 1 the near side's too (16-31: e27_fire_ramp) and the
 * breath's sound (0x21A; variant 4 0x21B); an empty task (the block's copy of ef_nop) until the end. The frame task:
 * - the cone, every frame from the near side's point (ef_near_point) towards the target (ef_view 2): 6 rings, ring i of
 *   radius 12.0 i plus a random part of 1.0 (flattened onto the ring's plane), spinning 0.92 degrees a frame, points
 *   below the plane bent back (2.0 (cos(y / 8) - 1)), the rings spaced by half the target's distance times the growth
 *   plus a random part; the growth 1/30 more a frame up to 1.0 (specials: times a factor easing by 0.1 a frame to 1.0
 *   while the far side is shown, else to 0.1; Breath Geyser: 0.66 of it, turned from the near side's point 1 to 32
 *   less 11 degrees); the scene's light circling the target's centre (radius 100.0, 50.0 up, a turn in 8 frames) and
 *   its second point 30.0 out from the near side, turning about z (8 frames a turn).
 * - the camera: spells fitted round both sides at the angles the start kept (ef_cam_pitch, ef_cam_yaw), eased 0.3; the
 *   specials (and variant 5) round both sides and the near side's camera point 2, pitch 0, heading taken from the
 *   camera once, turning 1.4 degrees a frame (variant 5 the other way), eased 0.15 once the zoom is done (else 0.3).
 * - variant 5: the breath's sound; the far side's ramps again when the scene's +48 counter steps up.
 * - the specials but the Geyser: the near side held (+0x100) until its first hit (+0xF7) or 90 frames, then the sound,
 *   the ramps (once) and, from 61 frames on, all its hits counted at once (+0xF1 = x014_hit_count) and +0x100 cleared
 *   (it is set again at the top of every frame).
 * - Breath Geyser, in steps: at the near side's hit (+0xF7) +0xF1 = 1; X014's camera (EF_VAR120 +0 = 1.0, +14 = 1) and at
 *   the next hit +0xF1 = 1; the far side thrown up (y = 0.2 t^2 - 14.5 t, 16.16: its top 263 up at frame 36) until the
 *   next hit, which holds the near side (+0x100); bobbing 15.0 for 51 frames, then +0xF1 = 1; falling 5.0 a frame to the
 *   floor, then the near side released. From the near side's +0x107 on the sound and the ramps (once).
 * The end (stub 2; e27_end): the Geyser waits until the far side is down (its y, +36, not above 0); the lights back to
 * 1.0, ef_end_fade2, the task removed.
 *
 * After the effect's code (0x0604C6B8-0x0604E37E, but the library's ef_nop and ef_lshr) the block carries GCC's
 * software floating point (libgcc's dp-bit: pack_d 0x0604C6B8, unpack_d 0x0604C830, _fpadd_parts 0x0604C91C, __adddf3
 * 0x0604CAF8, __subdf3 0x0604CB58, _fpmul_parts 0x0604CBDC, __muldf3 0x0604CF80, __floatsidf 0x0604D528, __fixdfsi
 * 0x0604D5B4, ...): only the Geyser's throw uses it, for one constant worked out every frame (E27_FLY_V below). The
 * compiler's runtime stays the original's code (as ef_lshr). */
#include "effect.h"

/* Spell looks (OPT_SPELL_LOOKS, fx_look.h; the rows in fx_looks.h): this block's colour sites are A the breath's colours
 * (E27_PAL, CRAM 0x180), RAMPS the far side's colour ramps (ef_ramp_fn, from e27_ramp) and variant 1's near side's
 * (E27_RAMP), LIGHT the variant's light (ef_light_set and ef_light_rgb alike); its own object (the cone) takes the look's
 * scale, mirror and offset. Only the spells' path has the hooks (a special's code carries no look). The engine sits in the
 * dead soft-float range (DEAD, tools/decomp/effects.py: zeros in the C build), at the slots of pack_d, unpack_d,
 * _fpadd_parts, __subdf3 and the routine after __muldf3 (0x0604CFE8; none has a caller in the C build) */
#if OPT_SPELL_LOOKS
#include "fx_look.h"
ORIG(0x0604C6B8) s32 fxl_get(u32 *w)
{
    return fxl_get_body(w);
}

ORIG(0x0604C91C) u32 fxl_col(const u32 *w, u32 c, s32 k)
{
    return fxl_col_body(w, c, k);
}

ORIG(0x0604C830) void fxl_pal(u16 *p, s32 n, s32 site)
{
    FXL_PAL_BODY(fxl_get, fxl_col, p, n, site);
}

ORIG(0x0604CFE8) s32 fxl_light(s32 *v)
{
    FXL_LIGHT_BODY(fxl_get, fxl_col, v);
    return 0;
}

ORIG(0x0604CB58) void fxl_geom(void)
{
    FXL_GEOM_BODY(fxl_get);
}
#define E27_LOOK_PAL(p, n, site)    fxl_pal(p, n, site)
#define E27_LOOK_GEOM()             fxl_geom()
/* the variant's light (e27_start's switch) kept, then through the look and set after the switch: the stage's and the
 * units' alike */
#define E27_LIGHT(r, g, b)          (lt[0] = (r), lt[1] = (g), lt[2] = (b))
#define E27_LIGHT_SET()             (fxl_light(lt), ef_light_set(lt[0], lt[1], lt[2]), ef_light_rgb(lt[0], lt[1], lt[2]))
#else
#define E27_LOOK_PAL(p, n, site)
#define E27_LOOK_GEOM()
#define E27_LIGHT(r, g, b)          (ef_light_set(r, g, b), ef_light_rgb(r, g, b))
#define E27_LIGHT_SET()
#endif

#define NO_BIT_TESTS    __attribute__((optimize("no-bit-tests")))   /* a chain of == lowered to a bit mask needs
                                                                 * libgcc's variable shift */

typedef struct { s32 n; s16 yaw; u8 set; } E27Cam;     /* the camera's heading (taken from the camera once), frames */

typedef struct {
    s32 special;                    /* 0x0604E500: a special (or variant 5): no sound or far ramps at the start */
    s32 geyser;                     /* 0x0604E504: Breath Geyser */
    u8 started;                     /* 0x0604E508: the start ran (once only) */
    E27Cam cam5;                    /* 0x0604E50C: variant 5's camera (frames counted, not read) */
    s32 fly_y;                      /* 0x0604E514: the Geyser: the far side's height (16.16, up is less) */
    u8 ramps_on;                    /* 0x0604E518: the Geyser: the sound and ramps done */
    s8 step;                        /* 0x0604E519: the Geyser's step (0-5) */
    s32 fly_t;                      /* 0x0604E51C: the throw's frames */
    s32 bob_t;                      /* 0x0604E520: the bob's frames (51) */
    s32 hits;                       /* 0x0604E524: the specials: the near side's hits seen */
    s32 frames;                     /* 0x0604E528: their frames */
    s32 cast_t;                     /* 0x0604E52C: the frames since the breath began */
    E27Cam cam;                     /* 0x0604E530: the specials' camera */
    s32 light_t;                    /* 0x0604E538: the scene light's angle / 0x1000 (2 a frame) */
    s32 spin_z;                     /* 0x0604E53C: its second point's (2 a frame) */
    s16 spin_y;                     /* 0x0604E540: the cone's spin (0xA8 a frame) */
    s32 grow;                       /* 0x0604E544: the cone's growth, frames (0-30) */
    s32 k;                          /* 0x0604E548: the specials' size factor (16.16) */
} E27Vars;
#define E27V            ((E27Vars *)0x0604E500)

#define E27_JOB_FLICK   0x0604E460                  /* DSP job records: the textures' flicker (17; fx_dsp_flicker4) */
#define E27_JOB_A       0x0604E488                  /* texture A's (34; +48 its VDP1 address) */
#define E27_JOB_B       0x0604E4C4                  /* texture B's */
#define E27_RAMP        ((u16 *)0x0604EA3C)         /* variant 1: the near side's colour ramp (32) */
#define E27_PAL         ((u16 *)0x0604EA7C)         /* the fire colours (128, CRAM 0x180) */
#define E27_TEX_A       ((u16 *)0x06050B7C)         /* texture A's handle, [1-5] five strips of 24 rows */
#define E27_TEX_B       ((u16 *)0x06050B8C)         /* texture B's (the same) */
#define E27_CONE_ATTR   ((EfAttr *)0x06050C00)      /* the cone's 40 attributes */
#define E27_CONE_OBJ    ((EfObj *)0x06050DE0)       /* the cone */
#define E27_MAP         ((u16 *)0x06050E00)         /* the fire colours' map (128; variant 5: the colours) */
#define E27_CONE_POLY   ((EfPoly *)0x06051000)      /* its 40 quads */
#define E27_CONE_PTS    ((s32 (*)[3])0x06051320)    /* its 48 points (6 rings of 8) */
#define E27_ATTR_FLAT   0x0604B0AC                  /* the block's second copy of ef_attr_flat */
#define E27_NOP         0x0604C578                  /* the block's copy of ef_nop (the task) */
#define E27_FLY_V       (-950257)                   /* the throw's speed: (s32)(0x3333 * -72.5), which the original
                                                     * works out every frame through libgcc (__floatsidf, __muldf3,
                                                     * __fixdfsi) */

s32 e27_ramp(s32 k);

/* variant 1: the near side's colour ramps 16-31 set to e27_ramp's fire ramp, its items made flat */
ORIG(0x0604B0BC) void e27_fire_ramp(void)
{
    s32 k;
    if (ef_variant != 1)
        return;
    for (k = 16; k <= 31; k++)
        x014_ramp_set(k, E27_RAMP);
    for (k = 0; k <= 31; k++)
        E27_RAMP[k] = e27_ramp(k);      /* (the original works variant 1's out here again) */
    x014_model_items(EF_SIDE0, E27_ATTR_FLAT);
}

/* colour k of a ramp of 32 (ef_ramps_fn) by the variant; h = 3k/2 at most 31:
 *   1: up to 13 grey k/8; up to 27 red and green k/4, blue k/8; then red 31, green k, blue k/2 (fire)
 *   2: even k red h, green and blue k; odd red k, green k/2, blue k/4
 *   3: even red and blue h, green k; odd red and blue k, green k/2 (purple)
 *   4: even red and green k, blue h; odd red k/4, green k/2, blue k (blue)
 *   others grey k/4 */
ORIG(0x0604B1B0) NO_BIT_TESTS s32 e27_ramp(s32 k)
{
    s32 r, g, b, h;
    h = k * 3 / 2;
    if (h > 31)
        h = 31;
    switch (ef_variant) {
    case 1:
        if (k <= 13)
            r = g = b = k / 8;
        else if (k <= 27) {
            r = g = k / 4;
            b = k / 8;
        } else {
            r = 31;
            g = k;
            b = k / 2;
        }
        break;
    case 2:
        if (!(k & 1)) {
            r = h;
            g = b = k;
        } else {
            r = k;
            g = k / 2;
            b = k / 4;
        }
        break;
    case 3:
        if (!(k & 1)) {
            r = b = h;
            g = k;
        } else {
            r = b = k;
            g = k / 2;
        }
        break;
    case 4:
        if (!(k & 1)) {
            r = g = k;
            b = h;
        } else {
            r = k / 4;
            g = k / 2;
            b = k;
        }
        break;
    default:
        r = g = b = k / 4;
    }
    return (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
}

/* the fire colours (map 0): 128 to E27_PAL and CRAM 0x180; with a = i - 96 from 97 (else 0), c = 2i - 192, d = (3i -
 * 255)/2: variants 1, 2 blue a, green c, red d; 3 blue d, green a, red c; 4 blue d, green c, red a; others grey (i -
 * 79)/2; each 0-31, black 0. Variant 5 writes them to E27_MAP instead (and still queues E27_PAL: no breath has it).
 * With map: their map (variant 5 none): (i + 0x7F) << 8 | i + 0x80 (0x8080 for 0), 0 for black */
ORIG(0x0604B3CC) NO_BIT_TESTS void e27_pal(s32 map)
{
    s32 i, a, c, d, r, g, b;
    if (!map) {
        for (i = 0; i <= 127; i++) {
            a = i > 96 ? i - 96 : 0;
            c = i * 2 - 192;
            d = (i * 3 - 255) / 2;
            switch (ef_variant) {
            case 1:
            case 2:
                b = a;
                g = c;
                r = d;
                break;
            case 3:
                b = d;
                g = a;
                r = c;
                break;
            case 4:
                b = d;
                g = c;
                r = a;
                break;
            default:
                r = g = b = (i - 79) / 2;
            }
            if (r < 0)
                r = 0;
            if (r > 31)
                r = 31;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            if (b < 0)
                b = 0;
            if (b > 31)
                b = 31;
            c = b << 10 | g << 5 | r | 0x8000;
            if (c == 0x8000)
                c = 0;
            if (ef_variant == 5)
                E27_MAP[i] = c;
            else
                E27_PAL[i] = c;
        }
        E27_LOOK_PAL(E27_PAL, 128, FXL_PAL_A);
        s1st_cram_queue((u32)E27_PAL, 0x180, 0x80);
        return;
    }
    if (ef_variant == 5)
        return;
    for (i = 0; i <= 127; i++) {
        if (!E27_PAL[i])
            E27_MAP[i] = 0;
        else if (i)
            E27_MAP[i] = (i + 0x7F) << 8 | (i + 0x80);
        else
            E27_MAP[i] = 0x8080;
    }
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code; the variant turned into
 * the colours (the header); textures A and B, their jobs and strips; the cone's quads (row r, column m: points 8r + m,
 * 8r + m + 1 and the same 8 further, the columns wrapping round), attributes and points (6 rings of radius 15.0, 25.0
 * apart down y); the fire colours and map; the spells' ramps; the task; the lights and the spells' sound. -1 if it ran
 * already, else 0 */
ORIG(0x0604B698) s32 e27_start(void)
{
    E27Vars *v = E27V;
    s32 i, j, a, b, m, w;
#if OPT_SPELL_LOOKS
    s32 lt[3];
#endif
    EfPoly *q;
    EfAttr *at;
    EfObj *o;
    s32 *p;
    if (v->started)
        return -1;
    v->started = 1;
    ef_hit_wait(EF_CODE);
    i = ef_variant;
    if (i == 11) {
        v->geyser = 1;
        v->special = 1;
        ef_variant = 1;
    } else if (i > 5) {
        v->special = 1;
        ef_variant = i - 5;
    }
    w = ef_variant == 5;
    if (w)
        v->special = 1;
    E27_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E27_TEX_A[0], w ? 16 : 32, 124, w ? 1 : 2, 0, 16);
    E27_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E27_TEX_B[0], w ? 16 : 32, 124, w ? 1 : 2, 0, 16);
    F32(E27_JOB_A, 48) = s1st_tex_addr(E27_TEX_A[0]);
    F32(E27_JOB_B, 48) = s1st_tex_addr(E27_TEX_B[0]);
    ef_dsp_new(17, E27_JOB_FLICK, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(17, E27_JOB_FLICK, (u32)fx_dsp_flicker4);
    s1st_dsp_job_chain(34, E27_JOB_A, 0);
    s1st_dsp_job_chain(34, E27_JOB_B, 0);
    for (i = 0; i <= 4; i++) {
        E27_TEX_A[1 + i] = ef_handle_new();
        ef_tex_part(E27_TEX_A[1 + i], E27_TEX_A[0], 24 * i, 24, w ? 1 : 2);
    }
    for (i = 0; i <= 4; i++) {
        E27_TEX_B[1 + i] = ef_handle_new();
        ef_tex_part(E27_TEX_B[1 + i], E27_TEX_B[0], 24 * i, 24, w ? 1 : 2);
    }
    for (i = 0, q = E27_CONE_POLY; i <= 39; i++, q++) {
        b = i / 8 * 8;
        m = i % 8;
        q->v[3] = b + m;
        q->v[2] = b + (m + 1) % 8;
        q->v[1] = b + (m + 1) % 8 + 8;
        q->v[0] = b + m + 8;
    }
    o = E27_CONE_OBJ;
    o->pts = (u32)E27_CONE_PTS;
    o->npts = 48;
    o->polys = (u32)E27_CONE_POLY;
    o->npolys = 40;
    o->attrs = (u32)E27_CONE_ATTR;
    for (i = 0, at = E27_CONE_ATTR; i <= 39; i++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = i & 1 ? E27_TEX_B[5 - i / 8] : E27_TEX_A[5 - i / 8];
        at->atr = w ? 0x14A8 : 0x14A0;
        at->col = w ? 0xC210 : 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 5; i++)
        for (j = 0, a = 0; j <= 7; j++, a += 0x2000) {
            p = E27_CONE_PTS[i * 8 + j];
            p[1] = -i * 0x190000;
            p[0] = sgl_mulfx(sgl_cos((s16)a), 0xF0000);
            p[2] = sgl_mulfx(sgl_sin((s16)a), 0xF0000);
        }
    e27_pal(0);
    e27_pal(1);
    if (!v->special)
        ef_ramps_fn(e27_ramp);
    if (!v->special)
        e27_fire_ramp();
    if (!v->special) {
        E27_LOOK_PAL(ef_ramp_fn, 32, FXL_RAMPS);
        if (ef_variant == 1)
            E27_LOOK_PAL(E27_RAMP, 32, FXL_RAMPS);
    }
    s1st_task_add(E27_NOP, 0x102);
    switch (ef_variant) {
    case 1:
    case 2:
        E27_LIGHT(0x9999, 0x6666, 0x6666);
        i = 0x21A;
        break;
    case 3:
        E27_LIGHT(0x9999, 0x6666, 0x9999);
        i = 0x21A;
        break;
    case 4:
        E27_LIGHT(0x6666, 0x6666, 0x9999);
        i = 0x21B;
        break;
    default:
        return 0;
    }
    E27_LIGHT_SET();
    if (!v->special)
        ef_sound_once(i, 2);
    return 0;
}

/* the frame task (the library's ef_main_task): the sides' points, by the kind the specials' steps and the camera (the
 * header), the scene's light, the cone */
ORIG(0x0604BB80) void e27_main_task(void)
{
    E27Vars *v = E27V;
    E27Cam *c = 0;
    s32 pt[3], p1[3], p2[3];
    s32 i, j, a, t, k, d = 0, view, z, r1, r2;
    s32 *p;
    u8 *m, *f;
    ef_near_point(ef_centre);
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        ef_far_point(ef_mid);
    else if (!v->special)
        x014_model_mid(EF_SIDE0, ef_mid);
    if (ef_variant == 5) {
        ef_sound_once(0x21A, 2);
        if (ef_scene_step())
            ef_ramps_fn(e27_ramp);
        c = &v->cam5;
        d = -0x100;
    } else if (v->special) {
        if (v->geyser) {
            m = EF_SIDE0;
            switch (v->step) {
            case 0:
                if (F8(m, 0xF7)) {
                    F8(m, 0xF1) = 1;
                    v->step++;
                }
                break;
            case 1:
                F32(EF_VAR120, 0) = 0x10000;
                F8(EF_VAR120, 14) = 1;
                m = EF_SIDE0;
                if (F8(m, 0xF7)) {
                    F8(m, 0xF1) = 1;
                    v->step++;
                }
                break;
            case 2:
                t = v->fly_t;
                v->fly_y = t * t * 0x3333 + E27_FLY_V * t;
                f = EF_FAR;
                x014_model_pos(f, F32(f, 32), v->fly_y, F32(f, 40));
                v->fly_t++;
                m = EF_SIDE0;
                if (F8(m, 0xF7)) {
                    F8(m, 0x100) = 1;
                    v->step++;
                }
                break;
            case 3:
                a = sgl_mulfx(sgl_sin((s16)(v->bob_t << 12)), 0xF0000);
                f = EF_FAR;
                x014_model_pos(f, F32(f, 32), v->fly_y + a, F32(f, 40));
                if (++v->bob_t == 51) {
                    F8(EF_SIDE0, 0xF1) = 1;
                    v->step++;
                }
                break;
            case 4:
                if (v->fly_y < 0)
                    v->fly_y += 0x50000;
                else {
                    v->fly_y = 0;
                    F8(EF_SIDE0, 0x100) = 0;
                    v->step++;
                }
                f = EF_FAR;
                x014_model_pos(f, F32(f, 32), v->fly_y, F32(f, 40));
                break;
            }
            if (!F8(EF_SIDE0, 0x107))
                return;
            if (!v->ramps_on) {
                v->ramps_on = 1;
                ef_sound_once(0x21A, 2);
                ef_ramps_fn(e27_ramp);
                e27_fire_ramp();
            }
        } else {
            v->frames++;
            F8(EF_SIDE0, 0x100) = 1;
            if (F8(EF_SIDE0, 0xF7))
                v->hits++;
            if (!v->hits && v->frames <= 89)
                return;
            i = ef_variant;
            if ((u32)(i - 1) <= 2)
                ef_sound_once(0x21A, 2);
            else if (i == 4)
                ef_sound_once(0x21B, 2);
            if (!v->cast_t)
                ef_ramps_fn(e27_ramp);
            if (!v->cast_t)
                e27_fire_ramp();
            if (++v->cast_t > 60) {
                F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
                F8(EF_SIDE0, 0x100) = 0;
            }
        }
        c = &v->cam;
        d = 0x100;
    }
    x014_fit_clear();
    ef_fit_both();
    if (!c)
        x014_fit_angles(ef_cam_pitch, ef_cam_yaw);
    else {
        m = EF_SIDE0;
        if (m && F8(m, 0x105)) {
            x014_cam_point(m, pt, 2);
            x014_fit_add(pt, F32(EF_SIDE0, 0x88));
        }
        if (!c->set) {
            c->set = 1;
            c->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
        }
        c->n++;
        x014_fit_angles(0, c->yaw);
    }
    x014_cam_fit(0);
    if (c && !ef_zoom_busy()) {
        ef_cam_ease(0x2666, 0, 0x640000);
        c->yaw += d;
    } else
        ef_cam_ease(0x4CCC, 0, 0x640000);
    /* the scene's light: circling the target's centre; its second point (+0) 30.0 from the near side */
    F8(EF_SCENE, 28) = 1;
    a = sgl_mulfx(sgl_cos((s16)(v->light_t << 12)), 0x640000);
    F32(EF_SCENE, 12) = ef_mid[0] + a;
    F32(EF_SCENE, 16) = (s32)0xFFCE0000;
    a = sgl_mulfx(sgl_sin((s16)(v->light_t << 12)), 0x640000);
    F32(EF_SCENE, 20) = ef_mid[2] + a;
    F8(EF_SCENE, 25) = 1;
    v->light_t += 2;
    s1st_15676();
    sgl_translate(ef_centre[0], ef_centre[1], ef_centre[2]);
    sgl_rot_z((s16)(v->spin_z << 12));
    sgl_rot_y(-0x3400);
    sgl_transform_point(0x1E0000, 0, 0, (s32 *)EF_SCENE);
    s1st_15650();
    F8(EF_SCENE, 24) = 1;
    v->spin_z += 2;
    /* the cone */
    if (v->grow <= 29)
        v->grow++;
    k = v->grow * 0x888;
    if (v->special) {
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
            a = sgl_mulfx(0x10000, 0x1999);
            v->k = a + sgl_mulfx(v->k, 0xE666);
        } else {
            a = sgl_mulfx(0x1999, 0x4CCC);
            v->k = a + sgl_mulfx(v->k, 0xB333);
        }
        k = sgl_mulfx(k, v->k);
    }
    view = ef_view(2, 0);
    E27_LOOK_GEOM();
    if (v->geyser) {
        x014_model_pt(EF_SIDE0, 1, p1);
        x014_model_pt(EF_SIDE0, 32, p2);
        a = (s16)((s16)ef_angle_y(p2, p1) - 0x800);
        s1st_15650();
        s1st_15676();
        sgl_translate(ef_centre[0], ef_centre[1], ef_centre[2]);
        sgl_rot_x(a);
        k = sgl_mulfx(k, 0xA8F5);
    }
    sgl_rot_x(0x4000);
    sgl_rot_y(v->spin_y);
    for (i = 0, z = 0; i <= 5; i++, z += 0xC0000) {
        s1st_15620();
        sgl_matrix_scale(k, k, k);
        r1 = sgl_rand16();
        r2 = sgl_rand16();
        sgl_matrix_scale(z + r2, 0, z + r1);
        for (j = 0, a = 0; j <= 7; j++, a += 0x2000) {
            p = E27_CONE_PTS[i * 8 + j];
            r1 = sgl_sin((s16)a);
            r2 = sgl_cos((s16)a);
            sgl_transform_point(r2, 0, r1, p);
            if (p[1] >= 0)
                p[1] = sgl_mulfx(0x20000, sgl_cos((s16)(p[1] >> 3)) - 0x10000);
        }
        s1st_15650();
        t = sgl_mulfx(view, k);
        sgl_translate(0, t / 2 + sgl_rand16(), 0);
    }
    v->spin_y += 0xA8;
    s1st_15650();
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_cmd_queue_obj((u32)E27_CONE_OBJ);
    ef_view(0, 1);
    s1st_15650();
    s1st_15650();
}

/* the effect's end (stub 2): the Geyser waits for the far side to come down (its y not above the floor); the lights
 * back to 1.0, ef_end_fade2, the task removed; 0 */
ORIG(0x0604C580) s32 e27_end(void)
{
    u8 *m;
    if (E27V->geyser)
        while ((m = EF_SIDE1) && F8(m, 0x105) && !F8(EF_SCENE, 47) && F32(m, 36) < 0)
            s1st_frame_wait(1);
    ef_light_rgb(0x10000, 0x10000, 0x10000);
    ef_end_fade2();
    s1st_task_remove(E27_NOP);
    return 0;
}
