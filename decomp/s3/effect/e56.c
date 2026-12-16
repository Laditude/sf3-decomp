/* A spell effect (EFFECT.BIN block 56; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): falling
 * flakes. The glow (fx_glow_init_red, shared with block 45) is made at the start, with five small pictures from a
 * packed blob in the block (0x0604BE88; 96 x 64, 48 x 72, 48 x 64, 48 x 64, 48 x 56, 8 bit; palette 0x0604E21A to CRAM
 * 0x100), each cut into 8 strips (ef_tex_part) that are the 8 faces of a 9 x 2 point ribbon (XPDATA records at
 * 0x0604F6F0, one a picture) whose points wave on a cosine of the frame count. 32 flakes (records of 32 bytes at
 * 0x0604FD80) start after k / 4 frames, each at a random place round the near side's centre, 20.0 above it and 40.0
 * out, falling faster by 0xCCC a frame until below -80.0 and starting again; one of the 5 ribbons chosen at random is
 * drawn at each, its width 2.0 less 0xCCC a frame (at least 1.0) and its height 0xCCC a frame (at most 1.0), turned
 * to face the camera. The camera fits both sides at pitch 0; once the zoom is done the light circles with the frame
 * count. */
#include "effect.h"

typedef struct {
    s32 t;                          /* 0x0604E430: the ribbons' calls */
    s8 started;                     /* 0x0604E434: the start ran (once only) */
    s32 cam_t;                      /* 0x0604E438: the camera's calls */
    s16 yaw;                        /* 0x0604E43C: its heading */
    u8 yaw_set;                     /* 0x0604E43E: the heading taken from the camera */
    s32 light_t;                    /* 0x0604E440: the light's calls */
} E56Vars;
#define E56V            ((E56Vars *)0x0604E430)

typedef struct {
    s32 pos[3];
    s32 vel[3];
    s16 spr;                        /* the ribbon drawn (0-4) */
    s16 life;                       /* frames since it started (0: to start) */
    s32 delay;                      /* frames to wait first */
} E56Flake;
#define E56_FLAKE       ((E56Flake *)0x0604FD80)

#define E56_GLOW_CMD    ((u16 *)0x0604E954)             /* the glow's VDP1 command */
#define E56_GLOW_TEX    (*(u16 *)0x0604F3C0)            /* the glow's texture handle */
#define E56_SIZES       ((s16 *)0x0604E41A)             /* the pictures' widths and heights */
#define E56_TEX         ((s16 *)0x06050180)             /* their texture handles */
#define E56_PTS         ((s32 *)0x0604F760)             /* the ribbons' points: 5 x 18 x (x, y, z) */
#define E56_FACES       ((u8 *)0x0604F3D0)              /* their faces: 5 x 8 x 20 bytes */
#define E56_ATTR        ((u8 *)0x0604FBA0)              /* their sprite records: 5 x 8 x 12 bytes */
#define E56_XP          ((u8 *)0x0604F6F0)              /* their XPDATA: 5 x 20 bytes */

/* the glow, as fx_glow_draw2 with a quad half the size: the near side's chest (part 9, else 1, else its +32), drawn
 * round the point's screen place four times, offset +-0xA0 across and +-100 down */
ORIG(0x0604B394) void e56_glow_draw(void)
{
    s32 pt[3], scr[2], xo, yo, x, y;
    u16 *c = E56_GLOW_CMD;
    u8 *m = EF_SIDE0;
    u32 a;
    if (!m || !F8(m, 0x105)) {
        pt[0] = 0;
        pt[1] = 0;
        pt[2] = 0;
    } else if (x014_part_count(m, 9))
        x014_model_pt(EF_SIDE0, 9, pt);
    else if (x014_part_count(EF_SIDE0, 1))
        x014_model_pt(EF_SIDE0, 1, pt);
    else {
        m = EF_SIDE0;
        pt[0] = F32(m, 32);
        pt[1] = F32(m, 36);
        pt[2] = F32(m, 40);
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_project_hi(pt, scr);
    s1st_15650();
    if (scr[0] < WIDE_FX_X0)                 /* the PC: the wide edges (widescreen.h) */
        scr[0] = WIDE_FX_X0;
    else if (scr[0] > WIDE_FX_X1)
        scr[0] = WIDE_FX_X1 + 1;
    if (scr[1] < -100)
        scr[1] = -100;
    else if (scr[1] > 99)
        scr[1] = 100;
    a = s1st_tex_addr(E56_GLOW_TEX);
    c[0] = 2;
    c[1] = 0;
    c[2] = 0x4E0;
    c[3] = 0x4200;
    c[4] = a >> 3;
    c[5] = 0x1C40;
    c[14] = -1;
    for (yo = -100; yo <= 100; yo += 200)
        for (xo = -0xA0; xo <= 0xA0; xo += 0x140) {
            x = scr[0];
            y = scr[1];
            c[6] = x;
            c[7] = y;
            c[8] = x + xo;
            c[9] = y;
            c[10] = x + xo;
            c[11] = y + yo;
            c[12] = x;
            c[13] = y + yo;
            sgl_cmd_dma(c, (SGL_DEPTH0 << 16) - 0x10000);
        }
}

/* the pictures: the blob unpacked to 0x060A0000 and each laid out as a texture (8 bit, 16 colours' stride) after the
 * one before, the palette queued for CRAM 0x100; then every picture cut into 8 strips (each a texture of its own, a
 * height / 8 high part of the picture), each a sprite record (type 1, 71, the strip's handle, 0x14A0, 0x4100, 0, 2)
 * and a face (the four point numbers j + 9, j, j + 1, j + 10 of the 18-point ribbon); the five XPDATA records; and
 * the 32 flakes cleared, flake k waiting k / 4 frames */
ORIG(0x0604B574) void e56_textures(void)
{
    s32 i, j, w, h, n, hp;
    u32 src = 0x060A0000;
    s32 acc_pts = 0, acc_faces = 0, acc_attr = 0;
    u8 *a;
    u16 *f;
    s1st_decompress(0x0604BE88, src);
    for (i = 0; i <= 4; i++) {
        w = E56_SIZES[i * 2];
        h = E56_SIZES[i * 2 + 1];
        n = ef_handle_new();
        E56_TEX[i] = n;
        s1st_tex_set((s16)n, w, h, 2, src, 16);
        src += w * h;
    }
    s1st_cram_queue(0x0604E21A, 0x100, 0x80);
    for (i = 0; i <= 4; i++) {
        for (j = 0; j <= 7; j++) {
            h = E56_SIZES[i * 2 + 1];
            n = ef_handle_new();
            hp = h / 8;
            ef_tex_part(n, E56_TEX[i], hp * j, hp, 2);
            a = E56_ATTR + j * 12 + i * 0x60;
            a[0] = 1;
            a[1] = 71;
            *(s16 *)(a + 2) = n;
            *(u16 *)(a + 4) = 0x14A0;
            *(u16 *)(a + 6) = 0x4100;
            *(u16 *)(a + 8) = 0;
            *(u16 *)(a + 10) = 2;
            f = (u16 *)(E56_FACES + j * 20 + i * 0xA0);
            f[6] = j + 9;
            f[7] = j;
            f[8] = j + 1;
            f[9] = j + 10;
        }
        F32(E56_XP, i * 20) = (s32)E56_PTS + acc_pts;
        F32(E56_XP, i * 20 + 4) = 18;
        F32(E56_XP, i * 20 + 8) = (s32)E56_FACES + acc_faces;
        F32(E56_XP, i * 20 + 12) = 8;
        F32(E56_XP, i * 20 + 16) = (s32)E56_ATTR + acc_attr;
        acc_pts += 0xD8;
        acc_faces += 0xA0;
        acc_attr += 0x60;
    }
    for (i = 0; i <= 31; i++) {
        E56Flake *p = &E56_FLAKE[i];
        p->pos[0] = 0;
        p->pos[1] = 0;
        p->pos[2] = 0;
        p->vel[0] = 0;
        p->vel[1] = 0;
        p->vel[2] = 0;
        p->life = 0;
        p->spr = 0;
        p->delay = i / 4;
    }
}

/* the ribbons' points (two columns of 9, +-10.0 about a cosine of 0x1000 t + 0x2000 row, 2.0 across, a row 2.5 above
 * the one before, from -10.0) and the flakes: one waiting counts down; one to start is put at a random place (the
 * centre turned a random way about the vertical, 40.0 out, 20.0 up: sgl_transform_point of (0, 0, 40.0) after a
 * translation of (mid x, a random -20.0 to about +4.0, mid z)) with a ribbon chosen at random; the flake is drawn
 * (width and height as above) and falls on */
ORIG(0x0604B780) void e56_flakes(void)
{
    s32 i, j, a, y, x, sx, sy, g, k;
    s32 mid[3];
    s32 *v;
    E56Flake *p;
    u8 *m;
    E56V->t++;
    for (i = 0; i <= 4; i++) {
        v = E56_PTS + i * 54;
        a = 0;
        y = 0;
        for (j = 0; j <= 8; j++) {
            x = sgl_mulfx(sgl_cos((s16)(E56V->t * 0x1000 + a)), 0x20000);
            v[j * 3] = x - 0xA0000;
            v[j * 3 + 1] = y - 0xA0000;
            v[j * 3 + 2] = 0;
            x = sgl_mulfx(sgl_cos((s16)(E56V->t * 0x1000 + a)), 0x20000);
            v[27 + j * 3] = x + 0xA0000;
            v[27 + j * 3 + 1] = y - 0xA0000;
            v[27 + j * 3 + 2] = 0;
            y += 0x28000;
            a += 0x2000;
        }
    }
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    x014_model_mid(m, mid);
    for (k = 0; k <= 31; k++) {
        p = &E56_FLAKE[k];
        if (p->delay) {
            p->delay--;
            continue;
        }
        if (!p->life) {
            s1st_15676();
            sgl_translate(mid[0], sgl_rand16() * 100 - 0x140000, mid[2]);
            sgl_rot_y((s16)sgl_rand16());
            sgl_transform_point(0, 0, 0x280000, p->pos);
            s1st_15650();
            p->vel[2] = 0;
            p->vel[1] = 0;
            p->vel[0] = 0;
            p->spr = s1st_random(5);
        }
        g = p->life * 0xCCC;
        sx = 0x20000 - g;
        if (sx <= 0xFFFF)
            sx = 0x10000;
        sy = g;
        if (sy > 0x10000)
            sy = 0x10000;
        s1st_15620();
        sgl_translate(p->pos[0], p->pos[1], p->pos[2]);
        sgl_rot_y((s16)ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS));
        sgl_matrix_scale(sx, sy, 0x10000);
        s1st_170DC((u32)E56_XP + p->spr * 20);
        s1st_15650();
        p->pos[0] += p->vel[0];
        p->pos[1] += p->vel[1];
        p->pos[2] += p->vel[2];
        p->vel[1] -= 0xCCC;
        p->life++;
        if (p->pos[1] < -0x500000)
            p->life = 0;
    }
}

/* the start (stub 0; no hit wait): the usual ef_start, the glow, the pictures, zoom to 60 degrees; 0, or -1 if it has
 * run (once only) */
ORIG(0x0604BA14) s32 e56_start(void)
{
    if (E56V->started)
        return -1;
    E56V->started = 1;
    ef_start(EF_CODE);
    fx_glow_init_red();
    e56_textures();
    ef_zoom_to(60);                 /* (the original passes a second argument, 3, that ef_zoom_to doesn't read) */
    return 0;
}

/* the frame task (stub 1): the glow, the camera as block 45's (fitted at pitch 0, the heading taken from the camera
 * and turned a step a frame once the zoom is done), the near side's chest and the target's point kept for the
 * library, and, after the circle's 16 frames, the flakes with a sound every 10th frame on average (1 in 3 calls; 0x253
 * every 10th of those), the stage requeued and the light circling (three sines of the calls) */
ORIG(0x0604BA64) void e56_main_task(void)
{
    s32 a, b, c;
    u8 *m;
    e56_glow_draw();
    x014_fit_clear();
    ef_fit_both();
    if (!E56V->yaw_set) {
        E56V->yaw_set = 1;
        E56V->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    E56V->cam_t++;
    x014_fit_angles(0, E56V->yaw);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x4CCC, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        E56V->yaw += 0x100;
    }
    F8(EF_SCENE, 28) = 1;
    x014_model_pt(EF_SIDE0, 17, ef_centre);
    m = EF_SIDE1;
    if (!m || !F8(m, 0x105) || F8(EF_SCENE, 47))
        x014_model_mid(EF_SIDE0, ef_mid);
    else {
        m = EF_SIDE1;
        if (!m)
            m = EF_SIDE0;
        x014_model_pt(m, 9, ef_mid);
    }
    if (ef_circle_t > 15) {
        s1st_15676();
        sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
        e56_flakes();
        if (!s1st_random(3))
            ef_sound_every(0x253, 10);
        ef_stage_requeue();
        a = sgl_mulfx(sgl_sin((s16)(E56V->light_t * 0x900)), 0x6666) + 0x8000;
        b = sgl_mulfx(sgl_sin((s16)(E56V->light_t << 12)), 0xCCCC) + 0x10000;
        c = sgl_mulfx(sgl_sin((s16)(E56V->light_t * 5 << 8)), 0x6666) + 0x10000;
        ef_light_set(c, a, b);
        E56V->light_t++;
        s1st_15650();
    }
}

/* the end (stub 2): ef_end_fade (the circle's fade, not ef_end_fade2: this block's end calls 0x0604A114); 0 */
ORIG(0x0604BC9C) s32 e56_end(void)
{
    ef_end_fade();
    return 0;
}
