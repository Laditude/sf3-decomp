/* A spell effect (EFFECT.BIN block 68; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c; captured as
 * spell 35 with ef_variant 3-4): a ring of eight quads spinning round the near side and a cone-shaped mesh of 17
 * rings x 16 faces, in a ramp of 128 colours. Variants 5-8 are the first four again with the block's second flag
 * (E68_SECOND) set: the mesh turns about its own axis (a ring angle plus a drift) and is wider, the camera fits both
 * sides' points at another pitch.
 * The start (once) runs ef_hit_wait, makes a 32 x 128 texture with 16 slices of it (E68_TEX; slices 4 rows tall at row
 * 24 + 4k, or 48 + 4k in the second flag), the flickering colour job (fx_dsp_flicker4), the colour table and its
 * 16 x 16-word table, the mesh and the ring, the scene's light 0.7. The frame task counts E68_T through 0 (the near
 * side's event 0xEA), 1 (the ramps at the near side's event; sound 0x215), 2 (event 0xEE; sound 0x214), 3 (30 frames,
 * then the near side's hit count), draws the mesh (e68_mesh_draw, scale growing) and the ring (e68_ring_draw), swings
 * the scene's two light points about the near side's centre and fits the camera. The end (stub 2) sets the near
 * side's flag +0x103 and the usual fade. */
#include "effect.h"

#define E68_SECOND      (*(u8 *)0x0604C338)         /* variants 5-8 (the variant is reduced by 4) */
#define E68_JOB_TEX     0x0604C33C                  /* DSP job record: the 16 x 32 texture (+48 its VDP1 address) */
#define E68_COEF        ((s32 *)0x0604C378)         /* 4 constants (the block's data) */
#define E68_JOB_FLICK   0x0604C388                  /* the flicker job (17) */
#define E68_JOB_A       0x0604C3B0                  /* the big texture's (34; +48 its VDP1 address) */
#define E68_MESH_T      (*(s32 *)0x0604C3EC)        /* e68_mesh_draw's frames */
#define E68_RING_T      (*(s32 *)0x0604C3F0)        /* e68_ring_draw's frames */
#define E68_STARTED     (*(s8 *)0x0604C3F4)
#define E68_T           (*(s32 *)0x0604C3F8)        /* the frame task's stage */
#define E68_ON_A        (*(u8 *)0x0604C3FC)         /* the mesh is drawn */
#define E68_ON_B        (*(u8 *)0x0604C3FD)         /* the ring is drawn */
#define E68_WAIT        (*(s32 *)0x0604C400)        /* stage 3's frames */
#define E68_SC_T        (*(s32 *)0x0604C404)        /* the mesh's frames */
#define E68_SC          (*(s32 *)0x0604C408)        /* the mesh's scale (16.16) */
#define E68_ANG         (*(s32 *)0x0604C40C)        /* the lights' angle (x 0x1000; +2 a frame) */
#define E68_TEX         ((u16 *)0x0604C940)         /* [0] the 32 x 128 texture's handle, [1-16] its slices */
#define E68_PAL         ((u16 *)0x0604C980)         /* 128 colours (CRAM 0x100) */
#define E68_TAB         0x0604CA80                  /* 16 pairs of halves (the first of each is set; e68_wave_init) */
#define E68_MID         ((s32 *)0x0604EAD0)         /* the near side's centre ([1] = -20.0) */
#define E68_MID2        ((s32 *)0x0604EAF0)
#define E68_RING_PTS    ((s32 (*)[3])0x0604EB00)    /* 2 x 17 */
#define E68_RING_POLY   ((EfPoly *)0x0604ECA0)      /* 16 */
#define E68_RING_OBJ    ((EfObj *)0x0604EDE0)
#define E68_RING_ATTR   ((EfAttr *)0x0604EE00)      /* 16 */
#define E68_MESH_ATTR   ((EfAttr *)0x0604EEC0)      /* 256 */
#define E68_MESH_OBJ    ((EfObj *)0x0604FAC0)
#define E68_IDX         ((u16 *)0x0604FAE0)         /* 128: the colour index map (0 for the empty colour) */
#define E68_MESH_POLY   ((EfPoly *)0x0604FCE0)      /* 256 */
#define E68_MESH_PTS    ((s32 (*)[3])0x060510E0)    /* 17 x 16 */

#define E68_CL(e)       ((e) < 0 ? 0 : (e) > 31 ? 31 : (e))

/* the ramp of 128 colours, CRAM 0x100: grey for the first 64 (k = |i - 64|, at most 63, /2), then per variant, with
 * v = k/8 below a knee and rising 3/2 a step above it (knee 48 and +6 in variants 1-2, 32 and +4 otherwise):
 * 1: red v, green and blue k/2; 2: red and green v, blue 2k; 3: red and green 3k/4, blue v; 4: red and blue v,
 * green 3k/4 */
ORIG(0x0604B0AC) void e68_pal(void)
{
    s32 i, k, v, r, g, b;
    u16 c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        if (i <= 63) {
            r = E68_CL(k / 2);
            g = E68_CL(k / 2);
            b = E68_CL(k / 2);
        } else if (ef_variant == 1) {
            v = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
            r = E68_CL(v);
            g = E68_CL(k / 2);
            b = E68_CL(k / 2);
        } else if (ef_variant == 2) {
            v = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
            r = E68_CL(v);
            g = E68_CL(v);
            b = E68_CL(k * 2);
        } else if (ef_variant == 3) {
            v = k > 31 ? (k - 32) * 3 / 2 + 4 : k / 8;
            r = E68_CL(k * 3 / 4);
            g = E68_CL(k * 3 / 4);
            b = E68_CL(v);
        } else {
            v = k > 31 ? (k - 32) * 3 / 2 + 4 : k / 8;
            r = E68_CL(v);
            g = E68_CL(k * 3 / 4);
            b = E68_CL(v);
        }
        c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        E68_PAL[i] = c;
        E68_IDX[i] = c == 0x8000 ? 0 : i << 8 | i;
    }
    s1st_cram_queue((u32)E68_PAL, 0x100, 0x80);
}

/* the 4 x 4 table (word [4a + b] = constant b x (1.0 - 0.0305 a)), the colours, a 16 x 32 texture and the job that
 * shows it (shared with block 65) */
ORIG(0x0604B404) void e68_wave_init(void)
{
    s32 a, b, d = 0, h;
    for (a = 0; a <= 3; a++, d += 0x7D0)
        for (b = 0; b <= 3; b++)
            ((s16 (*)[2])E68_TAB)[a * 4 + b][0] = sgl_mulfx(0x2000 - d, E68_COEF[b]);
    e68_pal();
    h = ef_handle_new();
    F32(E68_JOB_TEX, 48) = s1st_tex_set(h, 16, 32, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, E68_JOB_TEX, 0, 0));
}

/* the ramp function passed to ef_ramps_fn and fx_ramps_near (the finder missed it until 13 Nov: effects.py _uses):
 * an odd argument gives 0x8000; else by ef_variant 1: 0xFFF0, 2: 0xFE10, 3: 0xC3FF, otherwise 0xC3F0 */
ORIG(0x0604B5FC) s32 e68_ramp_fn(s32 k)
{
    if (k & 1)
        return 0x8000;
    if (ef_variant == 1)
        return 0xFFF0;
    if (ef_variant == 2)
        return 0xFE10;
    if (ef_variant == 3)
        return 0xC3FF;
    return 0xC3F0;
}

/* the mesh: 17 rings of 16 points (radius the near side's +0x84 plus 3.0, or 10.0 in the second flag; ring a at
 * z = 16.0 a, turned a x 22.5 degrees in the first, else by a drift of 0x0C00 a ring) and 256 faces (2 triangles'
 * worth of quad each, the texture slice 16 - j/16); the radius is also shown in the debug text */
ORIG(0x0604B6C0) void e68_mesh_init(void)
{
    s32 j, m, row, b, a, p, r, th, drift = 0, base = 0, ang;
    EfPoly *pl = E68_MESH_POLY;
    EfAttr *at = E68_MESH_ATTR;
    for (j = 0; j <= 255; j++, pl++, at++) {
        m = (s16)(j - (j / 16) * 16);
        row = (s16)(j / 16 * 16);
        b = (m + 1) - (m + 1) / 16 * 16 + row;
        if (!(j & 1)) {
            pl->v[3] = row + m;
            pl->v[2] = b;
            pl->v[1] = b + 16;
            pl->v[0] = m % 16 + row + 16;
        } else {
            pl->v[2] = row + m;
            pl->v[3] = b;
            pl->v[0] = b + 16;
            pl->v[1] = m % 16 + row + 16;
        }
        at->flag = 1;
        at->sort = 71;
        at->tex = E68_TEX[16 - j / 16];
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = 0;
        at->dir = 2;
    }
    for (a = 0; a <= 16; a++) {
        r = F32(EF_SIDE0, 0x84) + (E68_SECOND ? 0xA0000 : 0x30000);
        sgl_num_to_cells(r, s1st_text_cell(10, 9));
        ang = 0;
        for (j = 0; j <= 15; j++) {
            p = base + j;
            if (E68_SECOND) {
                E68_MESH_PTS[p][2] = a * 0x100000;
                th = (s16)(drift + ang);
            } else {
                E68_MESH_PTS[p][2] = a * 0x100000;
                th = (s16)((j + a) << 12);
            }
            E68_MESH_PTS[p][0] = sgl_mulfx(sgl_cos(th), r);
            E68_MESH_PTS[p][1] = sgl_mulfx(sgl_sin(th), r);
            ang += 0x1000;
        }
        base += 16;
        drift += 0xC00;
    }
    E68_MESH_OBJ->pts = (u32)E68_MESH_PTS;
    E68_MESH_OBJ->npts = 0x110;
    E68_MESH_OBJ->polys = (u32)E68_MESH_POLY;
    E68_MESH_OBJ->npolys = 0x100;
    E68_MESH_OBJ->attrs = (u32)E68_MESH_ATTR;
}

/* the mesh drawn: turned 3 x frames x 256 about z, stretched in z in the second flag */
ORIG(0x0604B95C) void e68_mesh_draw(void)
{
    s1st_15620();
    sgl_rot_z((s16)(E68_MESH_T * 3 << 8));
    if (E68_SECOND)
        sgl_matrix_scale(0x10000, 0x10000, 0x16666);
    sgl_cmd_queue_obj((u32)E68_MESH_OBJ);
    s1st_15650();
    E68_MESH_T++;
}

/* the ring: 16 faces over 2 x 17 points (made by e68_ring_draw's init below: this sets the faces and the object) */
ORIG(0x0604B9CC) void e68_ring_init(void)
{
    s32 j;
    for (j = 0; j <= 15; j++) {
        E68_RING_ATTR[j].flag = 1;
        E68_RING_ATTR[j].sort = 70;
        E68_RING_ATTR[j].tex = E68_TEX[0];
        E68_RING_ATTR[j].atr = 0x14A0;
        E68_RING_ATTR[j].col = 0x4100;
        E68_RING_ATTR[j].gou = 0;
        E68_RING_ATTR[j].dir = 2;
        E68_RING_POLY[j].v[0] = j + 18;
        E68_RING_POLY[j].v[1] = j + 17;
        E68_RING_POLY[j].v[2] = j;
        E68_RING_POLY[j].v[3] = j + 1;
    }
    E68_RING_OBJ->pts = (u32)E68_RING_PTS;
    E68_RING_OBJ->npts = 34;
    E68_RING_OBJ->polys = (u32)E68_RING_POLY;
    E68_RING_OBJ->npolys = 16;
    E68_RING_OBJ->attrs = (u32)E68_RING_ATTR;
}

/* the ring drawn: the points (a circle of 1.0 and one of 2.0, 2.0 up) remade, then eight copies, each moved 16.0 along
 * z, the first 5.0 plus (frames % 4) x 0.25 out, the object turned 0x1000 x frames about z */
ORIG(0x0604BA78) void e68_ring_draw(void)
{
    s32 j, a = 0, d, n;
    for (j = 0; j <= 16; j++, a += 0x1000) {
        E68_RING_PTS[j][0] = sgl_mulfx(sgl_cos((s16)a), 0x10000);
        E68_RING_PTS[j][1] = sgl_mulfx(sgl_sin((s16)a), 0x10000);
        E68_RING_PTS[j][2] = 0;
        E68_RING_PTS[17 + j][0] = sgl_mulfx(sgl_cos((s16)a), 0x20000);
        E68_RING_PTS[17 + j][1] = sgl_mulfx(sgl_sin((s16)a), 0x20000);
        E68_RING_PTS[17 + j][2] = -0x20000;
    }
    n = E68_RING_T;
    d = sgl_mulfx(0x100000, n % 4 * 0x4000) + 0x50000;
    s1st_15620();
    sgl_rot_z((s16)(E68_RING_T * 0x1000));
    sgl_translate(0, 0, d);
    for (j = 1; j <= 8; j++) {
        s1st_15620();
        sgl_cmd_queue_obj((u32)E68_RING_OBJ);
        s1st_15650();
        sgl_translate(0, 0, 0x100000);
    }
    s1st_15650();
    E68_RING_T++;
}

/* the start (stub 0; once) */
ORIG(0x0604BBC8) s32 e68_start(void)
{
    s32 j, h;
    u16 *t;
    if (E68_STARTED)
        return -1;
    E68_STARTED = 1;
    ef_hit_wait(EF_CODE);
    if (ef_variant > 4) {
        ef_variant -= 4;
        E68_SECOND = 1;
    }
    E68_TEX[0] = ef_handle_new();
    s1st_tex_set(E68_TEX[0], 32, 128, 2, 0, 16);
    F32(E68_JOB_A, 48) = s1st_tex_addr(E68_TEX[0]);
    ef_dsp_new(17, E68_JOB_FLICK, (u32)fx_dsp_flicker4, 1);
    s1st_dsp_job_chain(34, E68_JOB_A, 0);
    t = E68_TEX + 1;
    for (j = 0; j <= 15; j++, t++) {
        *t = ef_handle_new();
        ef_tex_part(*t, E68_TEX[0], (E68_SECOND ? 48 : 24) + 4 * j, 4, 2);
    }
    e68_wave_init();
    e68_mesh_init();
    e68_ring_init();
    ef_light_set(0xB333, 0xB333, 0xB333);
    x014_model_mid(EF_SIDE0, E68_MID);
    E68_MID[1] = -0x140000;
    ef_zoom_to(90);
    return 0;
}

/* the frame task (stub 1; see the top) */
ORIG(0x0604BD38) void e68_main_task(void)
{
    u8 *sc;
    s32 a, n, v[3], w[3], *q;
    F8(EF_SIDE0, 0x100) = 1;
    s1st_debug_number(E68_T, 10, 10);
    if (E68_T == 0) {
        if (F8(EF_SIDE0, 0xEA)) {
            if (E68_SECOND)
                F8(EF_SIDE0, 0x103) = 0;
            E68_T++;
        }
    } else if (E68_T == 1) {
        if (!F8(EF_SCENE, 38)) {
            ef_ramps_fn(e68_ramp_fn);
            fx_ramps_near(e68_ramp_fn);
            s1st_sound(0x215);
            E68_ON_A = 1;
            E68_T++;
        }
    } else if (E68_SECOND) {
        /* (the second flag stops at stage 1) */
    } else if (E68_T == 2) {
        if (F8(EF_SIDE0, 0xEE)) {
            s1st_sound(0x214);
            E68_ON_B = 1;
            E68_T++;
        }
    } else if (E68_T == 3) {
        n = E68_WAIT++;
        if (n == 30) {
            F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
            E68_T++;
        }
    }
    if (E68_SECOND && F8(EF_SIDE0, 0xEE))
        F8(EF_SIDE0, 0xF1) = 1;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (E68_ON_A) {
        ef_view(2, 1);
        sgl_translate(0, 0, -0x300000);
        if (E68_SC > 0xFFFF)
            E68_SC = 0x10000;
        else if (E68_SECOND)
            E68_SC = E68_SC + E68_SC_T * E68_SC_T * 8;
        else
            E68_SC = E68_SC + E68_SC_T * E68_SC_T * 16;
        sgl_matrix_scale(0x10000, 0x10000, E68_SC);
        e68_mesh_draw();
        s1st_15650();
        E68_SC_T++;
    }
    if (E68_ON_B) {
        ef_centre_save();
        x014_model_pt(EF_SIDE0, 17, E68_MID);
        ef_view(2, 1);
        ef_centre_load();
        e68_ring_draw();
        s1st_15650();
    }
    s1st_15650();
    sc = EF_SCENE;
    a = (s16)(E68_ANG << 12);
    F32(sc, 12) = E68_MID2[0] + sgl_mulfx(sgl_sin(a), 0x640000);
    F32(sc, 16) = -0x320000;
    F32(sc, 20) = E68_MID2[2] + sgl_mulfx(sgl_cos(a), 0x640000);
    F8(sc, 25) = 1;
    q = E68_MID;
    F32(sc, 0) = q[0] + sgl_mulfx(sgl_sin(a), 0x640000);
    F32(sc, 4) = -0x320000;
    F32(sc, 8) = q[2] + sgl_mulfx(sgl_cos(a), 0x640000);
    F8(sc, 24) = 1;
    E68_ANG += 2;
    if (E68_SECOND) {
        x014_fit_clear();
        n = x014_cam_point(EF_SIDE0, v, 2);
        v[1] = q[1];
        x014_fit_add(v, sgl_mulfx(n, 0xE666));
        ef_cam_clamp(-0x71C, 0x888, 0xAAA, 0x888);
        x014_cam_fit(0);
        ef_cam_ease(0x1999, 0, 0x640000);
        F8(EF_SCENE, 28) = 1;
    } else {
        x014_fit_clear();
        n = x014_cam_point(EF_SIDE0, w, 2);
        x014_fit_add(q, sgl_mulfx(n, 0xE666));
        n = x014_cam_point(EF_FAR, w, 2);
        x014_fit_add(E68_MID2, n);
        ef_cam_clamp(0, 0x888, -0x38E, 0x888);
        x014_cam_fit(0);
        ef_cam_ease(0x3333, 0, 0x640000);
        F8(EF_SCENE, 28) = 1;
    }
}

/* the end (stub 2) */
ORIG(0x0604C1A4) s32 e68_end(void)
{
    F8(EF_SIDE0, 0x103) = 1;
    ef_end_fade2();
    return 0;
}
