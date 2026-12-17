/* A summon's effect (EFFECT.BIN block 21; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): Tiamat
 * (spell 0x28) and Hell Dragon (spell 0x37), ef_variant 1 and 2 in the effect test's fires (the code's level + 1); the
 * variants above 4 are never fired by the effect test's levels, but the code for them is here. Fired from the effect
 * test (captured s40l0/s40l1 and s55l0/s55l1), not from a battle cast. The near side's model is kept
 * (ef_keep_side0) and swapped for the creature's (model 0x20C0, 0x20C6 for variant 5), shown scaled to nothing at the
 * near side's centre and shown in stage 7 (variants up to 4: grown as in block 22, a sine from 0.5 to 1.0 in its
 * height only; above 4: all at once after a white flash and a model colour ramp, e21_ramp). Block 22's drawing (the
 * 32 sparks of e21_init / e21_sparks, three rings of 16 quads, four wavy curves) is replaced here by six stacked
 * circles of eight points (e21_start: 40 quads of a 64 x 124 textured column, bent by a cosine every frame in
 * e21_main_task) turned about the creature; variants above 4 also have the overlay and flash of block 24
 * (e21_screen_init, e21_flash) instead of the sparks.
 *
 * Block 21's library has twelve functions of its own (the effect library's copies that name this block's variables
 * beyond the area end, so the build's signature does not match them to the library): ef_fade_task, ef_fade_start,
 * ef_circle_task, ef_circle_draw, ef_begin, ef_centre_save / load, ef_mid_save / load, ef_view, ef_after_begin and
 * ef_cam_clamp; they are written below as lib_effect.c's text at this block's addresses (the variables with no name
 * resolved by the build as macros). The twin fx_tree_skin copy 0x0604C1D8 is lib_fx.c's fx_tree_skin4 walk with this
 * block's own object function (e21_obj_skin: fx_obj_skin4 with a first test of the quad's colour word), written as
 * e21_tree_skin. */
#include "effect.h"

#define x014_anim_load  CALLF(0x06088018, void, (u8 *, s32))   /* export 2: a model's animation file set */

/* the library's variables this block names beyond the area end (lib_effect.c's names at this block's addresses) */
#define ef_fade_n       (*(s32 *)0x0604DBC4)
#define ef_fade_done    (*(s32 *)0x0604DBC8)
#define ef_circle_wall  (*(u8 *)0x0604DBD0)
#define ef_orbit_step   (*(s32 *)0x0604DBD4)
#define ef_orbit_on     (*(u8 *)0x0604DBD8)
#define ef_circle_spin  (*(s32 *)0x0604DBDC)
#define ef_orbit_a      (*(s32 *)0x0604DBE0)
#define ef_mid2         ((s32 *)0x060513E0)
#define ef_cam_pitch    (*(s16 *)0x060513EC)
#define ef_centre       ((s32 *)0x060513F0)
#define ef_cam_yaw      (*(s16 *)0x060513FC)
#define ef_centre2      ((s32 *)0x06051400)
#define ef_zoom0        (*(s32 *)0x0605140C)
#define ef_mid          ((s32 *)0x06051410)
#define ef_lights_on    (*(s32 *)0x0605141C)

#define E21_HOOK        ((s16 *)0x0604E39C)         /* a VDP1 command (full-screen polygon) given to s1st_hook_set */
#define E21_SPR         ((s16 *)0x0604E3BC)         /* the flash's VDP1 command (e21_flash) */
#define E21_JOB_S       0x0604DC38                  /* DSP job (+48 the overlay texture's VDP1 address) */
#define E21_JOB_G       0x0604DC10                  /* DSP job: the grid (fx_dsp_grid16c) */
#define E21_P           ((s32 *)0x0604DC78)         /* the model's point the flash is at */
#define E21_W84         (*(s32 *)0x0604DC84)        /* the flash's wait */
#define E21_SPK         (*(s32 *)0x0604DD3C)        /* the next spark (0-31) */
#define E21_SPK2        (*(s32 *)0x0604DD40)        /* the sparks' calls (counted, not read) */
#define E21_JPH         (*(s32 *)0x0604DD48)        /* the palette phase of the texture jobs */
#define E21_JOB_A       0x0604DD4C                  /* DSP job: the flicker (fx_dsp_flicker2) */
#define E21_JOB_TA      0x0604DD74                  /* texture A's job (+4 its colours, +48 its VDP1 address) */
#define E21_JOB_TB      0x0604DDB0
#define E21_JOB_T2      0x0604DDEC                  /* the 64 x 124 textures' two jobs (+48 / +108 the VDP1 addresses) */
#define E21_S           (*(s32 *)0x0604DE64)        /* the stage */
#define E21_STARTED     (*(s8 *)0x0604DE68)         /* the start ran (once only) */
#define E21_RADII       ((s32 *)0x0604DE6C)         /* the rings' radii (4, data) */
#define E21_RS          (*(s32 *)0x0604DE7C)        /* the six circles' scale (data; stage 10 raises it to 1.0) */
#define E21_A           (*(s32 *)0x0604DE80)        /* the light's angle (x 0x1000) */
#define E21_WARM        (*(s8 *)0x0604DE84)         /* frames since the start, to 4 */
#define E21_FR          (*(s32 *)0x0604DE88)        /* the texture jobs' frame, from the fourth task call */
#define E21_SPIN        (*(s16 *)0x0604DE90)        /* the circles' turn (+0xA8 a frame) */
#define E21_C94         (*(s32 *)0x0604DE94)        /* the task's calls (counted, not read) */
#define E21_CNT         (*(s32 *)0x0604DE9C)        /* stage 11 countdown */
#define E21_A3          (*(s32 *)0x0604DEA0)        /* stage 7's grow angle */
#define E21_ANG         (*(s16 *)0x0604DEA4)        /* the camera's swing in stages 11-12 (variants above 4) */
#define E21_FLAG        (*(s8 *)0x0604DEA6)         /* the swing's start angle was taken */
#define E21_FADEC       (*(s32 *)0x0604DEA8)        /* the shake's fades */
#define E21_ANGS        ((s16 *)0x0604E3DC)         /* the 32 sparks' headings */
#define E21_PAL128      ((u16 *)0x0604ED5C)         /* the overlay's 128 colours (CRAM 0x200) */
#define E21_CYAN        ((u16 *)0x0604EE5C)         /* the strips' 128 colours (CRAM 0x100) */
#define E21_RAMP        ((u16 *)0x0604E41C)         /* the model's colour ramp (32 colours) */
#define E21_TA          ((u16 *)0x0604EFA4)         /* texture A: [0] the 32 x 124 texture, [1] its top 120 rows, [2-5] four strips of 31 */
#define E21_TB          ((u16 *)0x0604EFB4)
#define E21_PAL256      ((u16 *)0x0604EFC4)         /* 256 colours (e21_palette_a) */
#define E21_TEX         (*(u16 *)0x06051420)        /* the overlay texture's handle */
#define E21_LC          ((s32 *)0x06051414)         /* the light circle's centre (x, z): ef_mid + 4 */
#define E21_BRIGHT      ((u16 *)0x060524B0)         /* which of the strips' colours are bright */
#define E21_SP_OBJ      ((EfObj *)0x06051430)       /* the sparks' object: 128 points, 32 quads */
#define E21_SP_POLY     ((EfPoly *)0x060520B0)      /* its quads (norm = the spark's speed) */
#define E21_SP_ATTR     ((EfAttr *)0x06051F30)
#define E21_SP_PTS      ((s32 (*)[3])0x060532B0)
#define E21_OBJB        ((EfObj *)0x060526B0)       /* the wavy ribbons' objects (e21_init_a; never called) */
#define E21_BPTS        ((s32 (*)[3])0x060516F0)
#define E21_BPOLY       ((EfPoly *)0x06052700)
#define E21_BATTR       ((EfAttr *)0x06051ED0)
#define E21_OBJS        ((EfObj *)0x060516B0)       /* the three rings' objects */
#define E21_RATTR       ((EfAttr *)0x06051470)      /* the rings' attributes (16 each) */
#define E21_RPOLY       ((EfPoly *)0x06052A20)      /* their quads (16 each) */
#define E21_RPTS        ((s32 (*)[3])0x06052DE0)    /* their points (34 each) */
#define E21_TA2         ((u16 *)0x060513C4)         /* the 64 x 124 textures' handles: A [0] (this one), B [1] (0x060513C6) */
#define E21_TA2S        ((u16 *)0x060513CC)         /* A's four strips of 31 rows */
#define E21_TB2S        ((u16 *)0x060513D4)         /* and B's */
#define E21_COL         ((EfObj *)0x06051450)       /* the six circles' object: 48 points, 32 quads */
#define E21_CPTS        ((s32 (*)[3])0x06051CF0)
#define E21_CPOLY       ((EfPoly *)0x060527A0)
#define E21_CATTR       ((EfAttr *)0x06052330)

/* the fade task: the stage's colours down a step a frame; the scene told the circle is done at -25 (or once it is
 * complete), the task ended past -32; with the lights on, the light colour follows */
ORIG(0x060495F0) void ef_fade_task(void)
{
    s32 v;
    ef_fade_n--;
    ef_ramp_dim(ef_fade_n);
    if (ef_fade_n == -25 || ef_circle_t > 15)
        F8(EF_SCENE, 34) = 1;
    if (ef_fade_n < -32) {
        ef_fade_done = 1;
        s1st_task_remove((u32)ef_fade_task);
    }
    if (ef_lights_on) {
        v = (ef_fade_n << 11) + 0x10000;
        if (v < 0)
            v = 0;
        ef_light_rgb(v, v, v);
    }
}

ORIG(0x06049684) void ef_fade_start(void)
{
    ef_lights_on = 1;
    s1st_task_add((u32)ef_fade_task, 0x100);
    ef_fade_n = 10;
    ef_fade_done = 0;
}

/* the circle task: once the file is in, the lights off, VDP2's rotation plane on, the scene told (+27), the circle
 * unpacked; then 16 frames counted and the task ended */
ORIG(0x060496BC) void ef_circle_task(void)
{
    if (!ef_circle_state) {
        if (!ef_circle_loaded())
            return;
        ef_circle_t = 0;
        ef_lights_on = 0;
        sgl_set_224w(0x100000);
        F8(EF_SCENE, 27) = 1;
        ef_circle_unpack();
        ef_circle_state = 1;
    }
    if (ef_circle_t > 15) {
        ef_circle_t = 16;
        s1st_task_remove((u32)ef_circle_task);
    } else
        ef_circle_t++;
}

/* the circle's draw task: with the orbit on, the scene's light (its first three words, +24 set) circling the centre
 * at 500; once the scene shows the circle (+27), the camera's roll eased, the view set and the rotation plane laid
 * where the near side stood (or stood up as a wall), turning, its size pulsing and its colours tinted from the
 * circle's own palette entry */
ORIG(0x06049744) void ef_circle_draw(void)
{
    s32 a, b, sx, sy, k;
    u32 c;
    if (ef_orbit_on) {
        a = sgl_mulfx(sgl_sin((s16)ef_orbit_a), 0x1F40000);
        ((s32 *)EF_SCENE)[0] = ef_centre[0] + a;
        a = sgl_mulfx(sgl_sin((s16)(ef_orbit_a * 7 / 8)), 0x1F40000);
        ((s32 *)EF_SCENE)[1] = a - 0x320000;
        a = sgl_mulfx(sgl_cos((s16)ef_orbit_a), 0x1F40000);
        ((s32 *)EF_SCENE)[2] = ef_centre[2] + a;
        F8(EF_SCENE, 24) = 1;
        ef_orbit_a += ef_orbit_step;
    }
    if (!F8(EF_SCENE, 27))
        return;
    a = sgl_mulfx(CAM_ROLL, 0xFD70);
    b = sgl_mulfx(-0x71D, 0x28F);
    CAM_ROLL = a + b;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_rot_y(-0x4000);
    sgl_rot_x(-0x4000);
    sgl_translate(ef_pos[2], ef_pos[0], 0);
    if (ef_circle_wall) {
        sgl_translate(-0x14A0000, 0, -0x320000);
        sgl_rot_y(0x4000);
    }
    sgl_rot_z((s16)(ef_circle_spin << 9));
    k = ++ef_circle_spin;
    sx = sgl_sin((s16)(k << 12)) * 6 / 8 + 0x10000;
    sy = sgl_sin((s16)((ef_circle_spin << 11) - 0x8000)) / 2 + 0x11999;
    c = ef_pal[MEM8(0x25E7FFFF)];
    if (!ef_circle_wall) {
        ef_tint[2] = (c >> 10) & 31;
        ef_tint[1] = (c >> 5) & 31;
        ef_tint[0] = c & 31;
    }
    ef_light_floor(sx, sx, sx);
    ef_light_top(sy, sy, sy);
    ef_tint[2] = 0;
    ef_tint[1] = 0;
    ef_tint[0] = 0;
    k = ef_circle_t * 0x9999 / 16;
    if (ef_circle_wall)
        k += k;
    sgl_matrix_scale(k, k, k);
    sgl_translate(-0x1800000, -0x800000, 0);
    sgl_set_250_mid(2);
    sgl_set_record(0);
    sgl_matrix_flip_z();
    sgl_plane_setup();
    sgl_set_224(1);
    sgl_byte_FDAD_set(80);
    sgl_set_224w(16);
    s1st_15650();
}

/* the effect begun: the zoom kept, the variant (bits 8-11 of the code, + 1), X014's zoom reset, the centre (the near
 * side's position) and the target model's centre, the block's main task added, palette 97 copied, the camera's angles */
ORIG(0x06049BEC) void ef_begin(s32 code)
{
    u8 *m;
    ef_zoom0 = VIEW_ZOOM;
    ef_variant = (code >> 8) & 15;
    if (ef_variant < 0)
        ef_variant = 0;
    if (ef_variant > 15)
        ef_variant = 15;
    ef_variant++;
    x014_zoom_to(0, 0);
    ef_centre[0] = F32(EF_SIDE0, 32);
    ef_centre[1] = F32(EF_SIDE0, 36);
    ef_centre[2] = F32(EF_SIDE0, 40);
    m = EF_SIDE1;
    if (!m || !F8(m, 0x105) || F8(EF_SCENE, 47))
        x014_model_mid(EF_SIDE0, ef_mid);
    else
        x014_model_mid(EF_FAR, ef_mid);
    s1st_task_add((u32)ef_main_task, 0x100);
    if (F16(EF_STAGE, 12))
        x014_fade_back(20);
    s1st_memcpy(ef_pal, EF_PAL97, 0x200);
    ef_after_begin();
}

/* the centre and the target's centre kept and given back */
ORIG(0x0604A250) void ef_centre_save(void)
{
    ef_centre2[0] = ef_centre[0];
    ef_centre2[1] = ef_centre[1];
    ef_centre2[2] = ef_centre[2];
}

ORIG(0x0604A26C) void ef_centre_load(void)
{
    ef_centre[0] = ef_centre2[0];
    ef_centre[1] = ef_centre2[1];
    ef_centre[2] = ef_centre2[2];
}

ORIG(0x0604A288) void ef_mid_save(void)
{
    ef_mid2[0] = ef_mid[0];
    ef_mid2[1] = ef_mid[1];
    ef_mid2[2] = ef_mid[2];
}

ORIG(0x0604A2A4) void ef_mid_load(void)
{
    ef_mid[0] = ef_mid2[0];
    ef_mid[1] = ef_mid2[1];
    ef_mid[2] = ef_mid2[2];
}

/* the matrix put at the centre (kinds 0, 2) or the target (1, 3) and turned towards the other (kinds 2, 3 in height
 * too); mul 1: the matrix multiplied by itself after 1ST 0x060155F0; the distance (16.16) returned */
ORIG(0x0604A2C0) s32 ef_view(s32 kind, s32 mul)
{
    s32 y1, y0, dx, dy, dz, d, h, s, c;
    s16 sx, sy, sz;
    s32 m[16];
    s1st_15676();
    if ((u32)(kind - 2) <= 1) {
        y1 = ef_mid[1];
        y0 = ef_centre[1];
    } else {
        y1 = 0;
        y0 = 0;
    }
    if (kind > 3 || kind < 0) {
        dz = 0;
        dy = 0;
        dx = 0;
    } else {
        dx = ef_mid[0] - ef_centre[0];
        dy = y1 - y0;
        dz = ef_mid[2] - ef_centre[2];
    }
    sx = dx / 4096;
    sy = dy / 4096;
    sz = dz / 4096;
    d = (s16)sgl_isqrt(sx * sx + sz * sz);
    switch (kind) {
    case 0:
    case 2:
        sgl_translate(ef_centre[0], y0, ef_centre[2]);
        break;
    case 1:
    case 3:
        sgl_translate(ef_mid[0], y1, ef_mid[2]);
        dx = -dx;
        dy = -dy;
        dz = -dz;
        break;
    }
    if (d) {
        c = s1st_div(dz << 4, d);
        s = s1st_div(dx << 4, d);
        sgl_rot_y_sc(s, c);
    }
    h = d;
    if (dy) {
        h = (s16)sgl_isqrt(sy * sy + d * d);
        if (h) {
            c = s1st_div(d << 16, h);
            s = s1st_div(-dy << 4, h);
            sgl_rot_x_sc(s, c);
        }
    }
    if (mul == 1) {
        sgl_matrix_get(m);
        s1st_155F0();
        sgl_matrix_mul(m);
    }
    return h * 0x1000;
}

/* the camera's pitch and heading kept (from the target to the position) */
ORIG(0x0604AE98) void ef_after_begin(void)
{
    ef_cam_pitch = ef_angle_y((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    ef_cam_yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
}

/* the camera's kept angles moved towards (pitch, yaw) by at most dp and dy, and given to X014's fit (export 89) */
ORIG(0x0604AEDC) void ef_cam_clamp(s32 pitch, s32 dp, s32 yaw, s32 dy)
{
    s32 a = (s16)pitch, b = (s16)dp, c = (s16)yaw, e = (s16)dy, lim;
    s32 p = ef_cam_pitch;
    if ((s16)(a - p) < 0) {
        lim = p - b;
        ef_cam_pitch = a - lim >= 0 ? a : lim;
    } else if ((s16)(a - p) > 0) {
        lim = p + b;
        ef_cam_pitch = a - lim > 0 ? lim : a;
    }
    p = ef_cam_yaw;
    if ((s16)(c - p) < 0) {
        lim = p - e;
        ef_cam_yaw = c - lim >= 0 ? c : lim;
    } else if ((s16)(c - p) > 0) {
        lim = p + e;
        ef_cam_yaw = c - lim > 0 ? lim : c;
    }
    x014_fit_angles(ef_cam_pitch, ef_cam_yaw);
}


/* the overlay (block 24's e24_screen_init with the green and red colours swapped and no variant test for the chain): a
 * full-screen VDP1 polygon command given to the hook (160 x 120 either way, 0x6C0), the 224 x 64 texture (its VDP1
 * address into the grid job's record), the grid job and the cycle step, then 128 colours (k = i for i >= 64, else 128 -
 * i; blue 3/4 (k - 96), green 3/4 (2 (k - 96)), red 3/4 ((k - 64) / 2), clamped to 0-31) to CRAM 0x200 */
ORIG(0x0604B1BC) s32 e21_screen_init(void)
{
    s16 *r = E21_HOOK;
    s32 i, k, c1, c2, c3;
    r[0] = 4;
    r[1] = 0;
    r[2] = 0x6C0;
    r[3] = 0;
    r[4] = 0;
    r[5] = 0;
    r[14] = -1;
    r[6] = WIDE_FX_X0;
    r[7] = -120;
    r[8] = WIDE_FX_X1;
    r[9] = -120;
    r[10] = WIDE_FX_X1;
    r[11] = 119;
    r[12] = WIDE_FX_X0;
    r[13] = 119;
    s1st_hook_set((u32)r);
    E21_TEX = ef_handle_new();
    F32(E21_JOB_S, 48) = s1st_tex_set(E21_TEX, 224, 64, 2, 0, 16);
    ef_dsp_new(17, E21_JOB_G, (u32)fx_dsp_grid16, 1);
    s1st_dsp_job_chain(34, E21_JOB_S, 0);
    fx_cycle_step();
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i : 128 - i;
        c3 = k > 96 ? k - 96 : 0;
        if (c3 > 31)
            c3 = 31;
        if (c3 < 0)
            c3 = 0;
        c2 = (k - 96) * 2;
        if (c2 < 0)
            c2 = 0;
        if (c2 > 31)
            c2 = 31;
        c1 = (k - 64) / 2;
        if (c1 > 31)
            c1 = 31;
        if (c1 < 0)
            c1 = 0;
        E21_PAL128[i] = ((3 * c3 / 4) & 31) << 10 | ((3 * c2 / 4) & 31) << 5 | ((3 * c1 / 4) & 31) | 0x8000;
    }
    return s1st_cram_queue((u32)E21_PAL128, 0x200, 0x80);
}

/* the flash (block 24's e24_flash with the parts tried the other way round: part 1, else part 9): while the near
 * side's model is there and its wait is over, the point of its part 1 (else part 9, else the model tree's first three
 * words) is kept; the camera looked through, the point projected and clamped on the screen (x -160..160, y -100..100)
 * and four quads of the sprite command drawn round it (+-320 x +-200, depth just in front); without the model the wait
 * is 2 */
ORIG(0x0604B384) void e21_flash(void)
{
    s32 buf[2];
    s32 a, b, x0, y0, dx, dy;
    u8 *m, *p;
    u32 addr;
    s16 *r = E21_SPR;
    m = EF_SIDE0;
    if (!m || !F8(m, 0x105)) {
        E21_W84 = 2;
    } else if (E21_W84) {
        E21_W84--;
    } else if (F32(m, 44) || F32(m, 48) || F32(m, 52)) {
        if (x014_part_count(EF_SIDE0, 1))
            x014_model_pt(EF_SIDE0, 1, E21_P);
        else if (x014_part_count(EF_SIDE0, 9))
            x014_model_pt(EF_SIDE0, 9, E21_P);
        else {
            p = (u8 *)F32(EF_SIDE0, 0);
            E21_P[0] = F32(p, 32);
            E21_P[1] = F32(p, 36);
            E21_P[2] = F32(p, 40);
        }
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    sgl_project_hi(E21_P, buf);
    s1st_15650();
    if (buf[0] < WIDE_FX_X0)                 /* the PC: the wide edges (widescreen.h) */
        buf[0] = WIDE_FX_X0;
    else if (buf[0] > WIDE_FX_X1)
        buf[0] = WIDE_FX_X1 + 1;
    if (buf[1] < -100)
        buf[1] = -100;
    else if (buf[1] > 99)
        buf[1] = 100;
    addr = s1st_tex_addr(E21_TEX);
    r[0] = 2;
    r[1] = 0;
    r[2] = 0x4E0;
    r[3] = 0x4200;
    r[4] = (s32)addr >> 3;
    r[5] = 0x1C40;
    r[14] = -1;
    dy = -200;
    for (a = -1; a <= 1; a += 2) {
        dx = -320;
        for (b = -1; b <= 1; b += 2) {
            x0 = buf[0];
            y0 = buf[1];
            r[6] = x0;
            r[7] = y0;
            r[8] = x0 + WIDE_FX_REACH(x0, dx);
            r[9] = y0;
            r[10] = x0 + WIDE_FX_REACH(x0, dx);
            r[11] = y0 + dy;
            r[12] = x0;
            r[13] = y0 + dy;
            sgl_cmd_dma(r, (SGL_DEPTH0 << 16) - 0x10000);
            dx += 640;
        }
        dy += 400;
    }
}

/* the strips' 128 colours to CRAM 0x100 (fx_strips_init4's colour hook, fx_pal_hook2; block 23's e23_pal_cyan with the
 * green of the second half k / 2 like the blue): k = |i - 64| (at most 63); A = (k - 48) 3 / 2 + 6 for k above 47 else
 * k / 8; h = k / 2; the first half i <= 63: blue h, green A, red h; the second: blue h, green h, red A (each & 31, bit
 * 15); and which colours are bright: all but black (i << 8 | i) */
ORIG(0x0604B59C) s32 e21_pal_cyan(void)
{
    s32 i, k, a, h, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        a = k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8;
        h = k / 2 & 31;
        if (i <= 63)
            c = h << 10 | (a & 31) << 5 | h | 0x8000;
        else
            c = h << 10 | h << 5 | (a & 31) | 0x8000;
        E21_CYAN[i] = c;
        E21_BRIGHT[i] = c == 0x8000 ? 0 : i << 8 | i;
    }
    return s1st_cram_queue((u32)E21_CYAN, 0x100, 0x80);
}

/* four wavy ribbons' set-up (block 23's e23_init_a; NOTHING calls it in this block): after fx_strips_init4, 8 quads
 * (2i, 2i + 1, 2i + 3, 2i + 2) on 18 points, four objects (0x180 bytes of points each) and the attributes (sort 71, the
 * strips' textures, 0x14A0, 0x4100, flip 2) */
ORIG(0x0604B7D4) void e21_init_a(void)
{
    s32 i, j;
    EfObj *o;
    EfAttr *t;
    fx_strips_init4();
    for (i = 0; i <= 7; i++) {
        s16 b = (s16)(i << 1);
        E21_BPOLY[i].v[0] = b;
        E21_BPOLY[i].v[1] = b + 1;
        E21_BPOLY[i].v[2] = b + 3;
        E21_BPOLY[i].v[3] = b + 2;
    }
    for (i = 0; i <= 3; i++) {
        o = &E21_OBJB[i];
        o->pts = (u32)E21_BPTS + 0x180 * i;
        o->npts = 18;
        o->polys = (u32)E21_BPOLY;
        o->npolys = 8;
        o->attrs = (u32)E21_BATTR;
    }
    for (j = 0; j <= 7; j++) {
        t = &E21_BATTR[j];
        t->flag = 1;
        t->sort = 71;
        t->tex = fx_strip_attr4[j].tex;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
}

/* the sparks' set-up (block 22's e22_init): 32 quads of 4 points (4i, 4i + 1, 4i + 3, 4i + 2) with zero normals, the
 * object (128 points, 32 quads), the attributes (sort 71, texture strip i % 4 of texture A, 0x14A8, 0xC210, flip 2),
 * and 20 points zeroed */
ORIG(0x0604BA50) void e21_init(void)
{
    s32 i, j, k;
    EfPoly *q;
    EfAttr *t;
    s32 (*p)[3];
    for (i = 0; i <= 31; i++) {
        s16 b = (s16)(i << 2);
        q = &E21_SP_POLY[i];
        q->norm[0] = 0;
        q->norm[1] = 0;
        q->norm[2] = 0;
        q->v[0] = b;
        q->v[1] = b + 1;
        q->v[2] = b + 3;
        q->v[3] = b + 2;
    }
    E21_SP_OBJ->pts = (u32)E21_SP_PTS;
    E21_SP_OBJ->npts = 128;
    E21_SP_OBJ->polys = (u32)E21_SP_POLY;
    E21_SP_OBJ->npolys = 32;
    E21_SP_OBJ->attrs = (u32)E21_SP_ATTR;
    for (i = 0; i <= 31; i++) {
        t = &E21_SP_ATTR[i];
        t->flag = 1;
        t->sort = 71;
        t->tex = E21_TA[2 + i % 4];
        t->atr = 0x14A8;
        t->col = 0xC210;
        t->gou = 0;
        t->dir = 2;
    }
    p = E21_SP_PTS;
    for (j = 0; j <= 8; j++)
        for (k = 0; k <= 3; k++) {
            p[2 * j + k][0] = 0;
            p[2 * j + k][1] = 0;
            p[2 * j + k][2] = 0;
        }
}

/* the sparks (block 22's e22_sparks): two launched a frame (the next two of 32: the head point at the centre, the
 * second 8.0 x a random offset away, a heading and a speed 10 x (1.0 + random / 2) as the quad's normal), then every
 * spark's tail points pulled towards the head (the fourth towards the third 0.8, the third towards the second 0.6, the
 * second towards the first 0.8), the head moved by the normal (variant 4: kept at or below 0), the normal changed by
 * 3.0 x (cos, sin) of the heading + 0x1000 and 2.0 down; drawn (the camera put back first) */
ORIG(0x0604BB58) void e21_sparks(void)
{
    s32 k, n, a, r, t;
    s32 *p0, *p1, *p2, *p3, *nr;
    s32 (*P)[3] = E21_SP_PTS;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(0, 1);
    for (k = 0; k <= 1; k++) {
        n = E21_SPK;
        E21_SPK = (n + 1) % 32;
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        sgl_mulfx(0xA0000, -sgl_rand16());
        sgl_mulfx(0xA0000, sgl_rand16() - 0x8000);
        P[4 * n][0] = 0;
        P[4 * n][1] = 0;
        P[4 * n][2] = 0;
        P[4 * n + 1][0] = (sgl_rand16() - 0x8000) * 8;
        P[4 * n + 1][1] = (sgl_rand16() - 0x8000) * 8;
        P[4 * n + 1][2] = 0;
        P[4 * n + 2][0] = 0;
        P[4 * n + 2][1] = 0;
        P[4 * n + 2][2] = 0;
        P[4 * n + 3][0] = 0;
        P[4 * n + 3][1] = 0;
        P[4 * n + 3][2] = 0;
        a = (s16)sgl_rand16();
        r = (sgl_rand16() / 2 + 0x10000) * 10;
        E21_ANGS[n] = a;
        nr = E21_SP_POLY[n].norm;
        nr[0] = sgl_mulfx(sgl_cos((s16)(a - 0x8000)), r);
        nr[1] = 0;
        nr[2] = sgl_mulfx(sgl_sin((s16)(E21_ANGS[n] - 0x8000)), r);
    }
    for (k = 0; k <= 31; k++) {
        p0 = P[4 * k];
        p1 = P[4 * k + 1];
        p2 = P[4 * k + 2];
        p3 = P[4 * k + 3];
        nr = E21_SP_POLY[k].norm;
        t = sgl_mulfx(p2[0], 0xCCCC);
        p3[0] = sgl_mulfx(p3[0], 0x3333) + t;
        t = sgl_mulfx(p2[1], 0xCCCC);
        p3[1] = sgl_mulfx(p3[1], 0x3333) + t;
        t = sgl_mulfx(p2[2], 0xCCCC);
        p3[2] = sgl_mulfx(p3[2], 0x3333) + t;
        t = sgl_mulfx(p1[0], 0x9999);
        p2[0] = sgl_mulfx(p2[0], 0x6666) + t;
        t = sgl_mulfx(p1[1], 0x9999);
        p2[1] = sgl_mulfx(p2[1], 0x6666) + t;
        t = sgl_mulfx(p1[2], 0x9999);
        p2[2] = sgl_mulfx(p2[2], 0x6666) + t;
        t = sgl_mulfx(p0[0], 0xCCCC);
        p1[0] = sgl_mulfx(p1[0], 0x3333) + t;
        t = sgl_mulfx(p0[1], 0xCCCC);
        p1[1] = sgl_mulfx(p1[1], 0x3333) + t;
        t = sgl_mulfx(p0[2], 0xCCCC);
        p1[2] = sgl_mulfx(p1[2], 0x3333) + t;
        p0[0] += nr[0];
        p0[1] += nr[1];
        if (ef_variant == 4 && p0[1] >= 0)
            p0[1] = 0;
        p0[2] += nr[2];
        nr[0] += sgl_mulfx(sgl_cos((s16)(E21_ANGS[k] + 0x1000)), 0x30000);
        nr[1] += -0x20000;
        nr[2] += sgl_mulfx(sgl_sin((s16)(E21_ANGS[k] + 0x1000)), 0x30000);
    }
    sgl_cmd_queue_obj((u32)E21_SP_OBJ);
    s1st_15650();
    s1st_15650();
    E21_SPK2++;
}

/* an object's quads given the summon's textures (lib_fx.c's fx_obj_skin4 with a first test of each quad's colour word:
 * a word with the low 15 bits all set is made 0x801F and the quad left alone): the quad's corners turned so that the
 * two lowest on the screen come first, a quad whose first and last points lie over 5.0 apart in height gets the tall
 * texture, else one of four strips by its first point's height (|y| / 8192, cycling); A for even quads, B for odd;
 * sort | 4, atr 0x14AC, col 0xC210, dir 34 */
ORIG(0x0604BF30) void e21_obj_skin(EfObj *o)
{
    s32 tp[4][3], k, hi, hi2, y1, y2, y, d;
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
        if ((t->col & 0x7FFF) == 0x7FFF || t->col == 0xFFFF) {
            t->col = 0x801F;
            continue;
        }
        t->sort |= 4;
        t->col = 0xC210;
        t->atr = 0x14AC;
        t->dir = 34;
        y = F32(pts, (u16)q->v[0] * 12 + 4);
        d = y - F32(pts, (u16)q->v[3] * 12 + 4);
        if (d < 0)
            d = F32(pts, (u16)q->v[3] * 12 + 4) - y;
        if (d > 0x4FFFF) {
            t->tex = n & 1 ? E21_TB[1] : E21_TA[1];
            continue;
        }
        y = F32(pts, (u16)q->v[0] * 12 + 4);
        if (y < 0)
            y = -y;
        k = y / 8192 % 4;
        t->tex = n & 1 ? E21_TB[2 + k] : E21_TA[2 + k];
    }
}

/* the twin fx_tree_skin copy (lib_fx.c's fx_tree_skin4 walk, the same code, with this block's object function): each
 * part's matrix (its position unless 0, its turn, its scale), each of its objects (e21_obj_skin), its children inside
 * the matrix and its next part after it; the part tree walk of fx_tree_near (fx_tree_fn) */
ORIG(0x0604C1D8) void e21_tree_skin(u8 *n)
{
    s32 m[12];
    u8 *p;
    s1st_15620();
    s1st_142CC(F32(n, 16), F32(n, 20), F32(n, 24));
    x014_quat_matrix(n + 96, m);
    sgl_matrix_mul(m);
    sgl_matrix_scale(F32(n, 56), F32(n, 60), F32(n, 64));
    s1st_15620();
    for (p = (u8 *)F32(n, 12); p; p = (u8 *)F32(p, 8))
        if (F32(p, 4))
            e21_obj_skin((EfObj *)F32(p, 4));
    s1st_15650();
    if (F32(n, 4))
        e21_tree_skin((u8 *)F32(n, 4));
    s1st_15650();
    if (F32(n, 8))
        e21_tree_skin((u8 *)F32(n, 8));
}

/* the 256 colours (E21_PAL256) of the texture jobs, the start's first palette (block 22's e22_palette: the argument is
 * unused): k = i & 127 (variant 4: folded, 127 - k below 64); red k - 96 (above 96), green 2 (k - 96), blue 3 (k - 80)
 * / 2, each clamped to 0-31; for the variants up to 4: red 16 (1.0 + cos (k x 0x800)), green 16 (1.0 + cos (k x
 * 0x400)), blue 16 (1.0 + sin (k x 0x400)); bit 15 */
ORIG(0x0604C38C) void e21_palette_a(s32 unused)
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
        if (ef_variant <= 4) {
            r = sgl_mulfx(16, 0x10000 + sgl_cos((s16)(k << 11)));
            ang = (s16)(k << 10);
            g = sgl_mulfx(16, 0x10000 + sgl_cos(ang));
            b = sgl_mulfx(16, 0x10000 + sgl_sin(ang));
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
        E21_PAL256[i] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
}

/* the strips' second palette: 128 colours to CRAM 0x100 (E21_CYAN's table at 0x0604F1C4: E21_PAL2) and which are bright
 * (E21_BRIGHT as e21_pal_cyan's: all but black, i << 8 | i): k = i; for the variants up to 4 red 12 + 10 sin (k x
 * 0x1000), green 2 (k - 96), blue 3 (k - 80) / 2; above 4 blue k - 96 (above 96), green 2 (k - 96), red 3 (k - 80) / 2;
 * each clamped to 0-31; bit 15 */
#define E21_PAL2        ((u16 *)0x0604F1C4)
ORIG(0x0604C4CC) void e21_palette_b(s32 unused)
{
    s32 i, k, r, g, b;
    for (i = 0; i <= 127; i++) {
        k = 127 & i;
        if (ef_variant <= 4) {
            r = sgl_mulfx(10, sgl_sin((s16)(k << 12))) + 12;
            g = (k - 96) * 2;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            b = 3 * (k - 80) / 2;
        } else {
            b = 0;
            if (k > 96)
                b = k - 96;
            g = (k - 96) * 2;
            if (g < 0)
                g = 0;
            if (g > 31)
                g = 31;
            r = 3 * (k - 80) / 2;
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
        E21_PAL2[i] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        E21_BRIGHT[i] = E21_PAL2[i] == 0x8000 ? 0 : i << 8 | i;
    }
    s1st_cram_queue((u32)E21_PAL2, 0x100, 0x80);
}

/* the start (stub 0; block 22's kind, with a second set of textures): the flicker job (set up and chained), then for the
 * variants up to 4 the two 32 x 124 textures (A, B), their VDP1 addresses into the DSP jobs and the two texture jobs,
 * the 120-row part and four 31-row strips of each, and three ring objects (16 quads (j, j + 1, j + 18, j + 17) on 34
 * points: 17 on a circle of radius tab[n], 17 on tab[n + 1], sort 71 for the first ring, 70 for the others, textures A
 * / B alternating), above 4 the overlay (e21_screen_init); then for all: the two 64 x 124 textures (their VDP1
 * addresses, chained jobs, four strips of 31 rows each), the six circles' column (32 quads over 48 points: band k / 8,
 * (k % 8, k % 8 + 1) on it and the circle above; the textures alternate A / B and run from the top strip down; atr
 * 0x14A0, or 0x15A0 for the variants up to 4; six circles of eight points 25.0 apart, radius 15.0), the palettes, the
 * model ramp, the sparks, the zoom (60), the light, the camera's angles and a sound */
ORIG(0x0604C770) s32 e21_start(void)
{
    s32 n, i, j, ang, rad;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    if (E21_STARTED)
        return -1;
    E21_STARTED = 1;
    ef_start(EF_CODE);
    F8(EF_SCENE, 26) = 1;
    ef_dsp_new(17, E21_JOB_A, (u32)fx_dsp_flicker2, 1);
    s1st_dsp_job_chain(17, E21_JOB_A, (u32)fx_dsp_flicker2);
    if (ef_variant <= 4) {
        E21_TA[0] = ef_handle_new();
        s1st_tex_set(E21_TA[0], 32, 124, 1, 0, 16);
        E21_TB[0] = ef_handle_new();
        s1st_tex_set(E21_TB[0], 32, 124, 1, 0, 16);
        F32(E21_JOB_TA, 48) = s1st_tex_addr(E21_TA[0]);
        F32(E21_JOB_TB, 48) = s1st_tex_addr(E21_TB[0]);
        s1st_dsp_job_chain(34, E21_JOB_TA, 0);
        s1st_dsp_job_chain(34, E21_JOB_TB, 0);
        E21_TA[1] = ef_handle_new();
        ef_tex_part(E21_TA[1], E21_TA[0], 0, 120, 2);
        E21_TB[1] = ef_handle_new();
        ef_tex_part(E21_TB[1], E21_TB[0], 0, 120, 2);
        for (i = 0; i <= 3; i++) {
            E21_TA[i + 2] = ef_handle_new();
            ef_tex_part(E21_TA[i + 2], E21_TA[0], 31 * i, 31, 2);
        }
        for (i = 0; i <= 3; i++) {
            E21_TB[i + 2] = ef_handle_new();
            ef_tex_part(E21_TB[i + 2], E21_TB[0], 31 * i, 31, 2);
        }
        for (n = 0; n <= 2; n++) {
            for (j = 0; j <= 15; j++) {
                q = &E21_RPOLY[n * 16 + j];
                q->v[0] = j;
                q->v[1] = j + 1;
                q->v[2] = j + 18;
                q->v[3] = j + 17;
            }
            o = &E21_OBJS[n];
            o->pts = (u32)E21_RPTS[n * 34];
            o->npts = 34;
            o->polys = (u32)&E21_RPOLY[n * 16];
            o->npolys = 16;
            o->attrs = (u32)&E21_RATTR[n * 16];
            for (j = 0; j <= 15; j++) {
                t = &E21_RATTR[n * 16 + j];
                t->flag = 1;
                t->sort = n ? 70 : 71;
                t->tex = (j & 1) ? E21_TB[1] : E21_TA[1];
                t->atr = 0x14A8;
                t->col = 0xC210;
                t->gou = 0;
                t->dir = 34;
                q = &E21_RPOLY[n * 16 + j];
                q->v[0] = j;
                q->v[1] = j + 1;
                q->v[2] = j + 18;
                q->v[3] = j + 17;
            }
            for (j = 0; j <= 16; j++) {
                ang = (s16)(j * 0x1000);
                rad = E21_RADII[n];
                E21_RPTS[n * 34 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
                rad = E21_RADII[n];
                E21_RPTS[n * 34 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
                E21_RPTS[n * 34 + j][1] = 0;
                rad = E21_RADII[n + 1];
                E21_RPTS[n * 34 + 17 + j][0] = sgl_mulfx(sgl_cos(ang), rad);
                rad = E21_RADII[n + 1];
                E21_RPTS[n * 34 + 17 + j][2] = sgl_mulfx(sgl_sin(ang), rad);
                E21_RPTS[n * 34 + 17 + j][1] = 0;
            }
        }
    } else
        e21_screen_init();
    E21_TA2[0] = ef_handle_new();
    F32(E21_JOB_T2, 48) = s1st_tex_set(E21_TA2[0], 64, 124, 2, 0, 16);
    s1st_dsp_job_chain(34, E21_JOB_T2, 0);
    E21_TA2[1] = ef_handle_new();
    F32(E21_JOB_T2, 108) = s1st_tex_set(E21_TA2[1], 64, 124, 2, 0, 16);
    s1st_dsp_job_chain(34, E21_JOB_T2 + 60, 0);
    for (i = 0; i <= 3; i++) {
        E21_TA2S[i] = ef_handle_new();
        ef_tex_part(E21_TA2S[i], E21_TA2[0], 31 * i, 31, 2);
        E21_TB2S[i] = ef_handle_new();
        ef_tex_part(E21_TB2S[i], E21_TA2[1], 31 * i, 31, 2);
    }
    for (i = 0; i <= 31; i++) {
        s16 b = (s16)(8 * (i / 8));
        s16 m = (s16)(i % 8);
        q = &E21_CPOLY[i];
        q->v[3] = b + m;
        q->v[2] = b + (m + 1) % 8;
        q->v[1] = q->v[2] + 8;
        q->v[0] = b + m + 8;
    }
    E21_COL->pts = (u32)E21_CPTS;
    E21_COL->npts = 48;
    E21_COL->polys = (u32)E21_CPOLY;
    E21_COL->npolys = 32;
    E21_COL->attrs = (u32)E21_CATTR;
    for (i = 0; i <= 31; i++) {
        t = &E21_CATTR[i];
        t->flag = 1;
        t->sort = 71;
        t->tex = ((i & 1) ? E21_TB2S : E21_TA2S)[3 - i / 8];
        t->atr = ef_variant > 4 ? 0x14A0 : 0x15A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0; i <= 5; i++)
        for (j = 0; j <= 7; j++) {
            s32 *p = E21_CPTS[8 * i + j];
            p[1] = -i * 0x190000;
            ang = (s16)(j * 0x2000);
            p[0] = sgl_mulfx(sgl_cos(ang), 0xF0000);
            p[2] = sgl_mulfx(sgl_sin(ang), 0xF0000);
        }
    e21_palette_a(0);
    ef_ramps_fn(fx_ramp_stone);
    e21_init();
    e21_palette_b(0);
    ef_zoom_to(60);
    ef_light_set(0x6666, 0x6666, 0x6666);
    ef_after_begin();
    ef_sound_once(0x21F, 2);
    return 0;
}

/* the model's colour ramp (ramps 16-31, the same 32 colours; given to x014_ramp_set before they are made) and the model
 * items made flat (the library's second ef_attr_flat copy): an even k has blue and green k / 2, red k; an odd k blue and
 * green k / 4, red k / 2 (each & 31, bit 15) */
ORIG(0x0604CE84) void e21_ramp(void)
{
    s32 k;
    for (k = 16; k <= 31; k++)
        x014_ramp_set(k, E21_RAMP);
    for (k = 0; k <= 31; k++) {
        if (!(k & 1))
            E21_RAMP[k] = ((k / 2) & 31) << 10 | ((k / 2) & 31) << 5 | (k & 31) | 0x8000;
        else
            E21_RAMP[k] = ((k / 4) & 31) << 10 | ((k / 4) & 31) << 5 | ((k / 2) & 31) | 0x8000;
    }
    x014_model_items(EF_SIDE0, 0x0604CE74);
}

/* the frame task: the sparks (variants up to 4) or the flash (above), the light circling the scene's centre, the texture
 * jobs' palette, the six circles (each turned about x and y, scaled by E21_RS and its two random offsets, its eight
 * points bent by a cosine of their height once above the floor) drawn with the column object in stages 9-12, the sparks'
 * object and the rings drawn for the variants up to 4, the stages (0: the circle complete, the model kept and its file
 * queued; 1: next; 2: the model drawn slice by slice, then freed; 3: the creature's model made; 4: turned, placed 5.0 up
 * and given its animation; 5: next; 6: fx_tree_near (variants up to 4) and a sound; 7: grow (a sine from 0.5 to 1.0 in
 * height; above 4 after a white fade and the ramp, all at once); 8: the animation started; 9: the animation's moment; 10:
 * the circles' scale up to 1.0; 11: the effect done after 60 frames; 12: the scene's step, back to 11 for 30 frames),
 * the camera, the shake's fades in stages 11-12 */
ORIG(0x0604CF40) void e21_main_task(void)
{
    s32 buf[3], buf2[3], buf3[3], buf4[3];
    s16 col[3], rgb[3], rgb2[3];
    s32 i, j, s, a, v, d, ang, y;
    s32 *pt;
    u8 *m;
    if (ef_variant > 4)
        e21_flash();
    else
        e21_sparks();
    m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        F8(EF_FAR, 0x103) = 0;
    F32(EF_SCENE, 12) = 0;
    F32(EF_SCENE, 16) = E21_LC[0] + sgl_mulfx(sgl_cos((s16)(E21_A << 12)), 0x640000);
    F32(EF_SCENE, 20) = E21_LC[1] + sgl_mulfx(sgl_sin((s16)(E21_A << 12)), 0x640000);
    F8(EF_SCENE, 25) = 1;
    E21_A++;
    if (E21_WARM <= 2)
        E21_WARM++;
    if (E21_WARM == 3)
        E21_WARM = 4;
    else if (E21_WARM == 4) {
        E21_JPH = E21_FR;
        E21_FR++;
    }
    F32(E21_JOB_TB, 4) = (u32)E21_PAL256 + 4 * (E21_JPH & 63);
    F32(E21_JOB_TA, 4) = (u32)E21_PAL256 + 4 * (E21_JPH & 63);
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_centre_save();
    ef_near_point(ef_centre);
    d = ef_view(2, 0);
    d += 0x280000;
    ef_centre_load();
    sgl_rot_x(0x4000);
    sgl_rot_y(E21_SPIN);
    y = 0;
    for (i = 0; i <= 5; i++) {
        s1st_15620();
        sgl_matrix_scale(E21_RS, E21_RS, E21_RS);
        a = y + sgl_rand16();
        v = y + sgl_rand16();
        sgl_matrix_scale(v, 0, a);
        for (j = 0; j <= 7; j++) {
            ang = (s16)(j * 0x2000);
            pt = E21_CPTS[8 * i + j];
            s = sgl_sin(ang);
            sgl_transform_point(sgl_cos(ang), 0, s, pt);
            if (pt[1] >= 0)
                pt[1] = sgl_mulfx(0x20000, sgl_cos((s16)(pt[1] >> 3)) - 0x10000);
        }
        s1st_15650();
        v = sgl_mulfx(d, 0x6666);
        v += sgl_rand16();
        sgl_translate(0, sgl_mulfx(E21_RS, v), 0);
        y += 0xE0000;
    }
    E21_SPIN += 0xA8;
    s1st_15650();
    if ((u32)(E21_S - 9) <= 3)
        sgl_cmd_queue_obj((u32)E21_COL);
    s1st_15650();
    E21_C94++;
    if (ef_variant <= 4) {
        s1st_15676();
        sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
        ef_view(0, 1);
        sgl_cmd_queue_obj((u32)&E21_OBJS[0]);
        sgl_cmd_queue_obj((u32)&E21_OBJS[1]);
        s1st_15650();
        s1st_15650();
    }
    s = E21_S;
    if ((u32)s <= 12) {
        if (s == 0) {
            if (ef_circle_t > 15) {
                E21_S = 1;
                ef_keep_side0();
                x014_preload(ef_variant == 5 ? 0x20C6 : 0x20C0);
            }
        } else if (s == 1) {
            E21_S = 2;
        } else if (s == 2) {
            if (fx_vis_slice()) {
                E21_S = 3;
                x014_side_free(0);
            }
        } else if (s == 3) {
            x014_side_new(0, ef_keep_unit, ef_variant == 5 ? 0x20C6 : 0x20C0, 0, 1);
            E21_S = 4;
        } else if (s == 4) {
            m = EF_SIDE0;
            if (m && F8(m, 0x105)) {
                E21_S = 5;
                F8(EF_SIDE0, 0x103) = 0;
                x014_model_turn(EF_SIDE0, 0, -0x8000, 0);
                x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1] + 0x50000, ef_centre[2]);
                x014_model_scale(EF_SIDE0, 0, 0, 0);
                x014_anim_load(EF_SIDE0, 64);
            }
        } else if (s == 5) {
            E21_S = 6;
        } else if (s == 6) {
            if (ef_variant <= 4)
                fx_tree_near();
            s1st_sound(0x227);
            E21_S = 7;
        } else if (s == 7) {
            if (ef_variant > 4) {
                rgb[0] = 0xFF;
                rgb[1] = 0xFF;
                rgb[2] = 0xFF;
                rgb2[0] = 0;
                rgb2[1] = 0;
                rgb2[2] = 0;
                if (!E21_A3) {
                    s1st_fade(95, 1, rgb);
                    s1st_fade(95, 120, rgb2);
                    e21_ramp();
                }
                E21_A3 += 0x222;
                if (E21_A3 > 0x7FFF)
                    E21_S = 8;
                x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1], ef_centre[2]);
                x014_model_scale(EF_SIDE0, 0x10000, 0x10000, 0x10000);
            } else {
                v = sgl_sin((s16)(E21_A3 - 0x4000));
                v = v / 2 + 0x8000;
                E21_A3 += 0x222;
                if (E21_A3 > 0x7FFF) {
                    v = 0x10000;
                    E21_S = 8;
                }
                x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1] - (sgl_mulfx(0x50000, v) - 0x50000), ef_centre[2]);
                x014_model_scale(EF_SIDE0, 0x10000, v, 0x10000);
            }
        } else if (s == 8) {
            if (!MEMS16(X014_VAR(116))) {
                x014_anim_b(EF_SIDE0, 64);
                F8(EF_SIDE0, 0x100) = 1;
                s1st_sound(0x226);
                E21_S = 9;
                if (ef_variant > 4)
                    s1st_sound(0x21A);
            }
            ef_fit_far();
        } else if (s == 9) {
            if (F8(EF_SIDE0, 0xF7))
                E21_S = 10;
        } else if (s == 10) {
            E21_RS += 0x71C;
            if (E21_RS > 0xFFFF) {
                E21_RS = 0x10000;
                E21_S = 11;
                E21_CNT = 60;
            }
        } else if (s == 11) {
            ef_keep_preload();
            ef_stage_requeue();
            ef_fit_far();
            if (ef_variant <= 4)
                ef_sound_every(0x255, 90);
            if (--E21_CNT == 0) {
                x014_effect_done();
                E21_S = 12;
            }
        } else {
            if (ef_variant <= 4)
                ef_sound_every(0x255, 90);
            if (ef_scene_step() < 0) {
                ef_ramps_fn(fx_ramp_stone);
                E21_S = 11;
                E21_CNT = 30;
            }
        }
    }
    x014_fit_clear();
    m = EF_SIDE0;
    if (m && F8(m, 0x105)) {
        x014_model_mid(m, buf);
        x014_fit_add(buf, 0x140000);
    }
    s = E21_S;
    if ((u32)s <= 12) {
        if (s <= 2 || (s >= 5 && s <= 9)) {
            if (s <= 2)
                ef_fit_near();
            if (ef_variant == 6) {
                m = EF_SIDE0;
                if (m && F8(m, 0x105)) {
                    x014_model_mid(m, buf2);
                    x014_fit_add(buf2, 0x280000);
                }
            }
            ef_cam_clamp(-0x1555, 0x888, 0x71C7, 0x7D2);
            x014_cam_fit(0);
        } else if (s == 10) {
            ef_fit_far();
            ef_cam_clamp(0, 0x888, 0x7FA4, 0x7D2);
            x014_cam_fit(0);
        } else if (s >= 11) {
            if (ef_variant > 4) {
                if (!E21_FLAG) {
                    E21_FLAG = 1;
                    E21_ANG = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
                }
                x014_cam_point(EF_SIDE0, buf4, 2);
                a = 0;
                m = EF_SIDE1;
                if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
                    x014_cam_point(EF_FAR, buf3, 2);
                    x014_fit_add(buf3, F32(EF_FAR, 0x84) / 2);
                    a = (s16)ef_angle_y(buf3, buf4);
                }
                E21_ANG += 0x16C;
                a = (s16)sgl_mulfx(sgl_cos((s16)E21_ANG), a);
                if (a > 0)
                    a = 0;
                x014_fit_angles(a, E21_ANG);
                x014_cam_fit(0);
            } else {
                m = EF_SIDE1;
                if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
                    ef_fit_far();
                    ef_cam_clamp(0, 0x888, 0x7FA4, 0x7D2);
                } else {
                    ef_fit_far();
                    ef_cam_clamp(0, 0x888, 0x4000, 0xEEE);
                }
                x014_cam_fit(0);
            }
        }
    }
    ef_cam_ease(0x1999, 0, 0x640000);
    F8(EF_SCENE, 28) = 1;
    if ((u32)(E21_S - 11) <= 1) {
        col[0] = -70;
        col[1] = -70;
        col[2] = -70;
        if (s1st_random(100) <= 39)
            v = sgl_rand16() & 127;
        else
            v = 0;
        col[0] = v;
        col[1] = v;
        col[2] = v;
        s = E21_FADEC;
        if (s & 1) {
            col[2] = v - 128;
            col[0] = col[2];
        }
        col[2] = col[2] / 4;
        col[0] = col[0] / 4;
        col[1] = v >> 2;
        E21_FADEC = s + 1;
        s1st_fade(95, 1, col);
    }
}

/* the end (stub 2): the creature put at the near side's place and its scale back, the frame task removed, the kept
 * model put back (ef_keep_restore), wait for the model (the flash drawn meanwhile for the variants above 4), the fade */
ORIG(0x0604D9F8) s32 e21_end(void)
{
    u8 *m;
    x014_model_pos(EF_SIDE0, ef_centre[0], ef_centre[1], ef_centre[2]);
    x014_model_scale(EF_SIDE0, 0x10000, 0x10000, 0x10000);
    s1st_task_remove((u32)e21_main_task);
    ef_keep_restore();
    PC_WAIT_DECL(pcw)
    while (PC_WAIT_WHILE(pcw, "e21_end", !(m = EF_SIDE0) || !F8(m, 0x105))) {
        if (ef_variant > 4)
            e21_flash();
        s1st_frame_wait(1);
    }
    ef_end_fade();
    return 0;
}
