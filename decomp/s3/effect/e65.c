/* A spell effect (EFFECT.BIN block 65; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c; captured as
 * spell 9, level 0): block 68's kin. A mesh of 16 rings x 16 points (240 faces) turning about z, a ring of 12 faces
 * over 13 + 13 points drawn eight times a frame in a train, and a second ring of 32 faces over 33 + 33 points at the
 * centre, in two 32 x 128 flickering textures A and B (15 slices of 8 rows each) and a 128-colour ramp; with the
 * first four variants a glow (block 28's kind) as well. Variants 5-8 are 1-4 again with the second flag
 * (E65_SECOND): no magic circle or glow, the animation slowed at stage 1 and no camera work.
 * The start (once) works out the variant, runs the usual begin (ef_start and the glow, or ef_hit_wait in the second
 * flag), makes the textures, their flicker job, the wave table and the ramp (fx_wave_init, shared with block 68),
 * the mesh, the two rings, the scene's light 0.7 and the zoom 90. The frame task (E65_T): without the second flag it
 * waits 30 frames (stage 0: ring-train A on, sound 0x214), 70 (1: mesh B on, sound 0x280), 25 (2: the glow C on, the
 * colour ramps, the camera mode 1) and 40 (3: the effect's moment), and stage 4 puts the far side's centre and
 * goes back to 3 (when the scene steps on); with the second flag it waits for the near side's event 0xEE
 * (the animation slowed 3 frames in, to normal after 30). Each frame it swings the scene's two light points about
 * the centre and fits the camera by the camera mode. The end (stub 2) is the usual fade, ef_end_fade2 in the second
 * flag. */
#include "effect.h"

#define E65_SECOND      (*(u8 *)0x0604CA30)         /* variants 5-8 (the variant is reduced by 4) */
#define E65_JOB_GRID    0x0604CA34                  /* DSP job records: the glow's grid (17) */
#define E65_JOB_TEX     0x0604CA5C                  /* the glow's texture (34; +48 its VDP1 address) */
#define E65_JOB_FLICK   0x0604CAE8                  /* the textures' flicker job (17; fx_dsp_flicker4) */
#define E65_JOB_A       0x0604CB10                  /* texture A's (34) */
#define E65_JOB_B       0x0604CB4C                  /* texture B's */
#define E65_MESH_T      (*(s32 *)0x0604CB88)        /* e65_mesh_draw's frames */
#define E65_RING_C      (*(s32 *)0x0604CB8C)        /* e65_ring_draw's frames */
#define E65_RING2_S     (*(s32 *)0x0604CB94)        /* the second ring's scale (16.16; +0x400 a frame to 1.0) */
#define E65_STARTED     (*(s8 *)0x0604CB98)
#define E65_CAM         (*(s32 *)0x0604CB9C)        /* the camera mode: 0 first, 1 from stage 2, 2 in the second flag */
#define E65_T           (*(s32 *)0x0604CBA0)        /* the frame task's stage */
#define E65_U           (*(s32 *)0x0604CBA4)        /* stage 3's frames (and stage 4's: set to 20) */
#define E65_ON_A        (*(u8 *)0x0604CBA8)         /* the second ring is drawn */
#define E65_ON_B        (*(u8 *)0x0604CBA9)         /* the mesh and ring train are drawn */
#define E65_ON_C        (*(u8 *)0x0604CBAA)         /* the glow is drawn */
#define E65_ANG         (*(s32 *)0x0604CBAC)        /* the lights' angle (x 0x1000; +2 a frame) */
#define E65_W           (*(s32 *)0x0604CBB0)        /* the second flag's stage 1 frames */
#define E65_CNT0        (*(s32 *)0x0604CBB4)        /* stage 0's frames */
#define E65_CNT1        (*(s32 *)0x0604CBB8)        /* stage 1's */
#define E65_CNT2        (*(s32 *)0x0604CBBC)        /* stage 2's */
#define E65_K           (*(s32 *)0x0604CBC0)        /* the mesh's frames */
#define E65_SC          (*(s32 *)0x0604CBC4)        /* the mesh's scale (16.16) */
#define E65_HOOK        ((u16 *)0x0604D0B8)         /* the glow's hook command (VDP1) */
#define E65_TA          ((u16 *)0x0604DAF8)         /* texture A's handles: [0] 32 x 128, [1-15] its slices */
#define E65_TB          ((u16 *)0x0604DB38)         /* texture B's */
#define E65_GLOW_PAL    ((u16 *)0x0604D9F8)         /* the glow's colours (CRAM 0x200) */
#define E65_PAL         ((u16 *)0x0604DB78)         /* 128 colours (CRAM 0x100) */
#define E65_GLOW_TEX    (*(u16 *)0x0604FE38)        /* the glow's texture handle */
#define E65_MID         ((s32 *)0x0604FCD0)         /* the near side's centre ([1] = -20.0) */
#define E65_BUF         ((s32 *)0x0604FCF0)         /* the far side's centre */
#define E65_RING_PTS    ((s32 (*)[3])0x0604FD00)    /* 13 + 13 */
#define E65_RING2_ATTR  ((EfAttr *)0x0604FE40)      /* 32 */
#define E65_RING2_POLY  ((EfPoly *)0x0604FFC0)      /* 32 */
#define E65_RING_POLY   ((EfPoly *)0x06050240)      /* 12 */
#define E65_RING_OBJ    ((EfObj *)0x06050330)
#define E65_RING_ATTR   ((EfAttr *)0x06050350)      /* 12 */
#define E65_MESH_ATTR   ((EfAttr *)0x060503E0)      /* 240 */
#define E65_MESH_OBJ    ((EfObj *)0x06050F20)
#define E65_RING2_PTS   ((s32 (*)[3])0x06050F40)    /* 33 + 33 */
#define E65_IDX         ((u16 *)0x06051260)         /* 128: the colour index map (0 for the empty colour) */
#define E65_MESH_POLY   ((EfPoly *)0x06051460)      /* 240 */
#define E65_MESH_PTS    ((s32 (*)[3])0x06052720)    /* 16 x 16 */
#define E65_RING2_OBJ   ((EfObj *)0x06053320)

#define E65_CL(e)       ((e) < 0 ? 0 : (e) > 31 ? 31 : (e))
#define E65_G(k)        ((k) > 96 ? ((k) - 96 > 31 ? 31 : (k) - 96) : 0)

/* the glow's set-up (block 28's fx_glow_init_ice, with the colour cycle always chained): 128 colours from the middle
 * out (k = |i - 64| + 64 in 64-127), r/g/b each x 1/2, per variant: 1: red G(k), green 2 (k - 96), blue (k - 64)/2;
 * 2: red (k - 64)/2, green and blue G(k); else red and green 2 (k - 80), blue G(k) (G: k - 96 above 96, to 31) */
ORIG(0x0604B1BC) void e65_glow_init(void)
{
    u16 *c = E65_HOOK;
    s32 i, k, r, g, b;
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
    E65_GLOW_TEX = ef_handle_new();
    F32(E65_JOB_TEX, 48) = s1st_tex_set(E65_GLOW_TEX, 0xE0, 64, 2, 0, 16);
    ef_dsp_new(17, E65_JOB_GRID, (u32)fx_dsp_grid16, 1);
    s1st_dsp_job_chain(34, E65_JOB_TEX, (u32)fx_cycle_step);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        if (ef_variant == 1) {
            r = E65_G(k);
            g = (k - 96) * 2;
            g = E65_CL(g);
            b = (k - 64) / 2;
            b = E65_CL(b);
        } else if (ef_variant == 2) {
            r = (k - 64) / 2;
            r = E65_CL(r);
            g = E65_G(k);
            b = E65_G(k);
        } else {
            r = (k - 80) * 2;
            r = E65_CL(r);
            g = r;
            b = E65_G(k);
        }
        E65_GLOW_PAL[i] = ((b / 2) & 31) << 10 | ((g / 2) & 31) << 5 | ((r / 2) & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E65_GLOW_PAL, 0x200, 0x80);
}

/* the ramp of 128 colours, CRAM 0x100 (block 68's e68_pal with another set of variants): grey k/2 for the first 64
 * (k = |i - 64|, at most 63), then with v = k/8 below 48 and 3/2 (k - 48) + 6 above: 1: red v, green and blue k/2;
 * 2: red k/2, green and blue v; else red and green k/2, blue v */
ORIG(0x0604B640) void e65_pal(void)
{
    s32 i, k, v, r, g, b;
    u16 c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        if (i <= 63) {
            r = E65_CL(k / 2);
            g = E65_CL(k / 2);
            b = E65_CL(k / 2);
        } else {
            v = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
            if (ef_variant == 1) {
                r = E65_CL(v);
                g = E65_CL(k / 2);
                b = E65_CL(k / 2);
            } else if (ef_variant == 2) {
                r = E65_CL(k / 2);
                g = E65_CL(v);
                b = E65_CL(v);
            } else {
                r = E65_CL(k / 2);
                g = E65_CL(k / 2);
                b = E65_CL(v);
            }
        }
        c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        E65_PAL[i] = c;
        E65_IDX[i] = c == 0x8000 ? 0 : i << 8 | i;
    }
    s1st_cram_queue((u32)E65_PAL, 0x100, 0x80);
}

/* the ramp function passed to ef_ramps_fn: an odd argument k gives grey k/2; even gives blue and green 3k/2 (at most
 * 31) with k as red */
ORIG(0x0604BA60) s32 e65_ramp_fn(s32 k)
{
    s32 c;
    if (k & 1) {
        c = k / 2;
        return (c & 31) << 10 | (c & 31) << 5 | (c & 31) | 0x8000;
    }
    c = k * 3 / 2;
    if (c > 31)
        c = 31;
    return (c & 31) << 10 | (c & 31) << 5 | (k & 31) | 0x8000;
}

/* the mesh: 240 faces over 16 rings of 16 points (ring i at z = 10.0 i, turned i x 16.9 degrees; radius 3.0), the
 * faces' attributes (the textures' slices 15 - j/16 of A and B in turn) and the object */
ORIG(0x0604BAD0) void e65_mesh_init(void)
{
    s32 j, m, row, i, a, b, ang, drift = 0, p = 0;
    EfPoly *pl = E65_MESH_POLY;
    EfAttr *at = E65_MESH_ATTR;
    for (j = 0; j <= 239; j++, pl++) {
        m = (s16)(j - (j / 16) * 16);
        row = (s16)(j / 16 * 16);
        b = (m + 1) - (m + 1) / 16 * 16 + row;
        pl->v[3] = row + m;
        pl->v[2] = b;
        pl->v[1] = b + 16;
        pl->v[0] = m % 16 + row + 16;
    }
    E65_MESH_OBJ->pts = (u32)E65_MESH_PTS;
    E65_MESH_OBJ->npts = 0x100;
    E65_MESH_OBJ->polys = (u32)E65_MESH_POLY;
    E65_MESH_OBJ->npolys = 0xF0;
    E65_MESH_OBJ->attrs = (u32)E65_MESH_ATTR;
    for (j = 0; j <= 239; j++, at++) {
        at->flag = 1;
        at->sort = 71;
        at->tex = (j & 1) ? E65_TB[15 - j / 16] : E65_TA[15 - j / 16];
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (i = 0; i <= 15; i++) {
        ang = 0;
        for (a = 0; a <= 15; a++) {
            p = i * 16 + a;
            E65_MESH_PTS[p][2] = i * 0xA0000;
            b = (s16)(ang + drift);
            E65_MESH_PTS[p][0] = sgl_mulfx(sgl_cos(b), 0x30000);
            E65_MESH_PTS[p][1] = sgl_mulfx(sgl_sin(b), 0x30000);
            ang += 0x1000;
        }
        drift += 0xC00;
    }
}

/* the mesh drawn: turned about z by -512 x frames */
ORIG(0x0604BCB0) void e65_mesh_draw(void)
{
    sgl_rot_z((s16)-(E65_MESH_T << 9));
    sgl_cmd_queue_obj((u32)E65_MESH_OBJ);
    E65_MESH_T++;
}

/* the ring train's 12 faces (j, j + 1, j + 14, j + 13 round 13 + 13 points; textures A and B in turn) */
ORIG(0x0604BCE8) void e65_ring_init(void)
{
    s32 j;
    for (j = 0; j <= 11; j++) {
        E65_RING_ATTR[j].flag = 1;
        E65_RING_ATTR[j].sort = 70;
        E65_RING_ATTR[j].tex = (j & 1) ? E65_TB[0] : E65_TA[0];
        E65_RING_ATTR[j].atr = 0x14A0;
        E65_RING_ATTR[j].col = 0x4100;
        E65_RING_ATTR[j].gou = 0;
        E65_RING_ATTR[j].dir = 2;
        E65_RING_POLY[j].v[0] = j + 14;
        E65_RING_POLY[j].v[1] = j + 13;
        E65_RING_POLY[j].v[2] = j;
        E65_RING_POLY[j].v[3] = j + 1;
    }
    E65_RING_OBJ->pts = (u32)E65_RING_PTS;
    E65_RING_OBJ->npts = 26;
    E65_RING_OBJ->polys = (u32)E65_RING_POLY;
    E65_RING_OBJ->npolys = 12;
    E65_RING_OBJ->attrs = (u32)E65_RING_ATTR;
}

/* the ring train: two circles of 13 points (radius 4.0 at z = 0, 7.0 at -2.0), then turned by (frames mod 4) /4 of
 * a step and drawn eight times a frame, each time 16.0 further on (scaled frames/64 (to 1.0), or 3.0 in the
* second flag) */
ORIG(0x0604BDB0) void e65_ring_draw(void)
{
    s32 i, a, c, z0, sc;
    for (i = 0, a = 0; i <= 12; i++, a += 0x1555) {
        E65_RING_PTS[i][0] = sgl_mulfx(sgl_cos((s16)a), 0x40000);
        E65_RING_PTS[i][1] = sgl_mulfx(sgl_sin((s16)a), 0x40000);
        E65_RING_PTS[i][2] = 0;
        E65_RING_PTS[13 + i][0] = sgl_mulfx(sgl_cos((s16)a), 0x70000);
        E65_RING_PTS[13 + i][1] = sgl_mulfx(sgl_sin((s16)a), 0x70000);
        E65_RING_PTS[13 + i][2] = -0x20000;
    }
    z0 = sgl_mulfx(0x100000, (E65_RING_C % 4) * 0x4000) + 0x30000;
    if (E65_SECOND) {
        sc = 0x30000;
    } else {
        sc = E65_RING_C << 10;
        if (sc > 0x10000)
            sc = 0x10000;
    }
    sgl_rot_z((s16)(E65_RING_C << 12));
    sgl_translate(0, 0, z0);
    for (c = 1; c <= 8; c++) {
        s1st_15620();
        sgl_matrix_scale(sc, sc, sc);
        sgl_cmd_queue_obj((u32)E65_RING_OBJ);
        s1st_15650();
        sgl_translate(0, 0, 0x100000);
    }
    E65_RING_C++;
}

/* the second ring: 32 faces (j, j + 1, j + 34, j + 33) over 33 + 33 points, textures A and B in turn */
ORIG(0x0604BF28) void e65_ring2_init(void)
{
    s32 j;
    for (j = 0; j <= 31; j++) {
        E65_RING2_ATTR[j].flag = 1;
        E65_RING2_ATTR[j].sort = 70;
        E65_RING2_ATTR[j].tex = (j & 1) ? E65_TB[0] : E65_TA[0];
        E65_RING2_ATTR[j].atr = 0x14A0;
        E65_RING2_ATTR[j].col = 0x4100;
        E65_RING2_ATTR[j].gou = 0;
        E65_RING2_ATTR[j].dir = 2;
        E65_RING2_POLY[j].v[0] = j + 34;
        E65_RING2_POLY[j].v[1] = j + 33;
        E65_RING2_POLY[j].v[2] = j;
        E65_RING2_POLY[j].v[3] = j + 1;
    }
    E65_RING2_OBJ->pts = (u32)E65_RING2_PTS;
    E65_RING2_OBJ->npts = 66;
    E65_RING2_OBJ->polys = (u32)E65_RING2_POLY;
    E65_RING2_OBJ->npolys = 32;
    E65_RING2_OBJ->attrs = (u32)E65_RING2_ATTR;
}

/* the second ring's points (radius 2.0 at z = 0 and 24.0 at -12.0, 33 each) and the drawing at the growing scale */
ORIG(0x0604BFF0) void e65_ring2_draw(void)
{
    s32 i, a;
    for (i = 0, a = 0; i <= 32; i++, a += 0x800) {
        E65_RING2_PTS[i][0] = sgl_mulfx(sgl_cos((s16)a), 0x20000);
        E65_RING2_PTS[i][1] = sgl_mulfx(sgl_sin((s16)a), 0x20000);
        E65_RING2_PTS[i][2] = 0;
        E65_RING2_PTS[33 + i][0] = sgl_mulfx(sgl_cos((s16)a), 0x180000);
        E65_RING2_PTS[33 + i][1] = sgl_mulfx(sgl_sin((s16)a), 0x180000);
        E65_RING2_PTS[33 + i][2] = -0xC0000;
    }
    s1st_15620();
    sgl_matrix_scale(E65_RING2_S, E65_RING2_S, E65_RING2_S);
    sgl_cmd_queue_obj((u32)E65_RING2_OBJ);
    s1st_15650();
    if (E65_RING2_S > 0xFFFF)
        E65_RING2_S = 0x10000;
    else
        E65_RING2_S += 0x400;
}

/* the start (stub 0; once) */
ORIG(0x0604C0FC) s32 e65_start(void)
{
    s32 j, h;
    ef_variant = (EF_CODE >> 8) & 15;
    if (ef_variant < 0)
        ef_variant = 0;
    if (ef_variant > 15)
        ef_variant = 15;
    ef_variant++;
    E65_SECOND = ef_variant > 4;
    if (E65_STARTED)
        return -1;
    E65_STARTED = 1;
    if (E65_SECOND) {
        ef_hit_wait(EF_CODE);
    } else {
        ef_start(EF_CODE);
        e65_glow_init();
    }
    F8(EF_SCENE, 26) = 1;
    if (ef_variant > 4)
        ef_variant -= 4;
    E65_TA[0] = ef_handle_new();
    s1st_tex_set(E65_TA[0], 32, 128, 2, 0, 16);
    E65_TB[0] = ef_handle_new();
    s1st_tex_set(E65_TB[0], 32, 128, 2, 0, 16);
    F32(E65_JOB_A, 48) = s1st_tex_addr(E65_TA[0]);
    F32(E65_JOB_B, 48) = s1st_tex_addr(E65_TB[0]);
    ef_dsp_new(17, E65_JOB_FLICK, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(34, E65_JOB_A, 0);
    s1st_dsp_job_chain(34, E65_JOB_B, 0);
    for (j = 1; j <= 15; j++) {
        E65_TA[j] = ef_handle_new();
        ef_tex_part(E65_TA[j], E65_TA[0], 8 * (j - 1), 8, 2);
    }
    for (j = 1; j <= 15; j++) {
        E65_TB[j] = ef_handle_new();
        ef_tex_part(E65_TB[j], E65_TB[0], 8 * (j - 1), 8, 2);
    }
    fx_wave_init();
    e65_mesh_init();
    e65_ring_init();
    e65_ring2_init();
    ef_light_set(0xB333, 0xB333, 0xB333);
    x014_model_mid(EF_SIDE0, E65_MID);
    E65_MID[1] = -0x140000;
    E65_MID[2] += 0x140000;
    ef_zoom_to(90);
    return 0;
}

/* the frame task (stub 1; see the top) */
ORIG(0x0604C334) void e65_main_task(void)
{
    u8 *sc, *m;
    s32 a, n, v[3];
    m = EF_SIDE0;
    F8(m, 0x100) = 1;
    if (!E65_SECOND && ef_circle_t <= 15)
        return;
    a = (s16)(E65_ANG << 12);
    sc = EF_SCENE;
    F32(sc, 12) = E65_BUF[0] + sgl_mulfx(sgl_sin(a), 0x640000);
    F32(sc, 16) = -0x320000;
    F32(sc, 20) = E65_BUF[2] + sgl_mulfx(sgl_cos(a), 0x640000);
    F8(sc, 25) = 1;
    E65_ANG += 2;
    s1st_debug_number(E65_T, 10, 10);
    if (E65_SECOND) {
        if (E65_T == 0) {
            E65_CAM = 2;
            if (F8(m, 0xEE)) {
                x014_model_pt(m, 17, E65_MID);
                E65_ON_B = 1;
                E65_T++;
            }
        } else if (E65_T == 1) {
            n = E65_W;
            E65_W = n + 1;
            if (n == 3) {
                x014_anim_speed(m, 0);
            } else if (n + 1 == 30) {
                F8(m, 0xF1) = 1;
                E65_ON_B = 0;
                x014_anim_speed(m, 0x10000);
                E65_T++;
            }
        }
    } else if (E65_T == 0) {
        n = E65_CNT0++;
        if (n == 30) {
            E65_ON_A = 1;
            s1st_sound(0x214);
            E65_T++;
        }
        E65_U++;
    } else if (E65_T == 1) {
        n = E65_CNT1++;
        if (n == 70) {
            E65_ON_B = 1;
            s1st_sound(0x280);
            E65_T++;
        }
        E65_U++;
    } else if (E65_T == 2) {
        n = E65_CNT2++;
        if (n == 25) {
            E65_ON_C = 1;
            ef_ramps_fn(e65_ramp_fn);
            E65_CAM = 1;
            E65_T++;
            E65_U = 0;
            E65_U++;
        } else {
            E65_U++;
        }
    } else if (E65_T == 3) {
        ef_stage_requeue();
        if (E65_U == 40) {
            x014_effect_done();
            E65_T++;
        }
        E65_U++;
    } else if (E65_T == 4) {
        if (ef_scene_step() < 0) {
            x014_model_mid(EF_FAR, E65_BUF);
            ef_ramps_fn(e65_ramp_fn);
            E65_U = 20;
            E65_U++;
            E65_T--;
        } else {
            E65_U++;
        }
    } else {
        E65_U++;
    }
    if (E65_ON_C)
        fx_glow_draw2();
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (E65_ON_A) {
        s1st_15620();
        sgl_translate(E65_MID[0], E65_MID[1], E65_MID[2]);
        e65_ring2_draw();
        s1st_15650();
    }
    if (E65_ON_B) {
        ef_view(2, 1);
        if (E65_SECOND) {
            sgl_matrix_scale(0x8000, 0x8000, 0x20000);
            if (E65_SC > 0xFFFF)
                E65_SC = 0x10000;
            else
                E65_SC = E65_SC + (E65_K << 13);
        } else {
            if (E65_SC > 0xFFFF)
                E65_SC = 0x10000;
            else
                E65_SC = E65_SC + E65_K * E65_K * 32;
        }
        sgl_matrix_scale(0x10000, 0x10000, E65_SC);
        e65_mesh_draw();
        e65_ring_draw();
        if (E65_K > 20 && s1st_random(100) <= 59)
            ef_sound_every(0x248, 15);
        s1st_15650();
        E65_K++;
    }
    s1st_15650();
    if (E65_SECOND)
        return;
    x014_fit_clear();
    if (E65_CAM == 0) {
        n = x014_cam_point(m, v, 2);
        x014_fit_add(E65_MID, sgl_mulfx(n, 0xCCCC));
        ef_cam_clamp(0, 0x888, 0x71C7, 0x888);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
    } else if (E65_CAM == 1 || E65_CAM == 2) {
        n = x014_cam_point(m, v, 2);
        x014_fit_add(v, sgl_mulfx(n, 0x10000));
        if (EF_SIDE1 && F8(EF_SIDE1, 0x105) && !F8(EF_SCENE, 47)) {
            n = x014_cam_point(EF_FAR, v, 2);
            x014_fit_add(v, sgl_mulfx(n, 0x10000));
        }
        ef_cam_clamp(0, 0x888, 0x6AAA, 0x7D2);
        x014_cam_fit(0);
        ef_cam_ease(0x4CCC, 0, 0x640000);
    }
    F8(EF_SCENE, 28) = 1;
}

/* the end (stub 2) */
ORIG(0x0604C898) s32 e65_end(void)
{
    if (E65_SECOND)
        ef_end_fade2();
    else
        ef_end_fade();
    return 0;
}
