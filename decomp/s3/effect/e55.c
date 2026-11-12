/* A spell effect (EFFECT.BIN block 55; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): block 44's
 * background (lib_fx.c's fx_bg_*, written for the specials' effect type 0) played on its own, the colour mode being
 * ef_variant (1-3, else the default colours). A VDP2 plane whose 512 x 8 byte bitmap (0-127-0 ramps) scrolls through
 * the line table at 0x060B5000, waving across (x: 32.0 cos(0xC00 t + 0x200 row) less 80.0 sin(0x300 t) plus 3.0 t) and
 * in depth (z 0x28F plus 16 (row / 4 x row / 4)), with a fan of 32 sprite wedges round the screen's middle (the 256 x 1
 * ramp texture of fx_bg_tex) drawn over it; ef_variant 3 cycles the fan's colours a step a frame. The start (no magic
 * circle) waits for the near side's hit (ef_hit_wait), makes the fan's colours and texture, shows the plane (the
 * scene's +34, SGL's table byte 5 = 0), hides both sides' models (+0x103 = 0, +0x109 = 1), zoom to 90 degrees. Each
 * frame: the near side's +0xF1 = 1 once its +0xEE is set, the fan, the line table, the colours' step, and the camera
 * (block 44's fx_bg_cam inline: X014's fit round both sides at pitch 0x1000 sin(0x180 calls) and the heading taken
 * from the camera, +0x140 a call, x014_cam_fit(-50), eased 0.15 of the way). The debug pad bends the plane: with
 * button 0x40 held the x term runs the other way; with 0x20 held z = 0x28F + 0x106 a row. The end (stub 2) puts the
 * settings back (+34 0, the byte 2, models shown, +0x109 0) and ends with ef_end_fade2. */
#include "effect.h"

typedef struct {
    s32 t;                          /* 0x0604BBC4: the line table's calls */
    s8 started;                     /* 0x0604BBC8: the start ran (once only) */
    s32 cyc;                        /* 0x0604BBCC: the fan colours' cycle position (ef_variant 3) */
    s32 cam_t;                      /* 0x0604BBD0: the camera's calls */
    s16 yaw;                        /* 0x0604BBD4: its heading */
    u8 yaw_set;                     /* 0x0604BBD6: the heading taken from the camera */
} E55Vars;
#define E55V            ((E55Vars *)0x0604BBC4)
#define E55_FAN_PAL     ((u16 *)0x0604C0C8)         /* the fan's colours (CRAM 0x100) */
#define E55_PAL         ((u16 *)0x0604C1C8)         /* the plane's colours (CRAM 0x500) */
#define E55_FAN_TEX     (*(u16 *)0x0604C2C8)        /* the fan's texture handle (fx_bg_tex) */
#define E55_PAD         MEM16(0x060214AC)           /* the pad's held buttons */
#define E55_CL31(x)     ((x) < 0 ? 0 : (x) > 31 ? 31 : (x))

/* the fan's 128 colours (CRAM 0x100), colour i from k = (t + i) & 127: variant 1 red k - 64, green k - 80, blue k - 96
 * (0 to 31 each); 2 red and blue swapped; 3 red 12 (cos(k x 0x400) + 1), green the same of k x 0x800, blue 12 (sin(k x
 * 0xC00) + 1); else, from the angle k x 0x400: red and blue 12 (cos + 1), green 8 (sin + 1) */
ORIG(0x0604B0AC) void e55_fan_cols(s32 t)
{
    s32 i, k, r, g, b, v;
    for (i = 0; i <= 127; i++) {
        k = (t + i) & 127;
        v = ef_variant;
        if (v == 1) {
            r = E55_CL31(k - 64);
            g = E55_CL31(k - 80);
            b = E55_CL31(k - 96);
        } else if (v == 2) {
            r = E55_CL31(k - 96);
            g = E55_CL31(k - 80);
            b = E55_CL31(k - 64);
        } else if (v == 3) {
            r = sgl_mulfx(12, sgl_cos((s16)(k << 10)) + 0x10000);
            g = sgl_mulfx(12, sgl_cos((s16)(k << 11)) + 0x10000);
            b = sgl_mulfx(12, sgl_sin((s16)(k * 0xC00)) + 0x10000);
        } else {
            k = (s16)(k << 10);
            r = sgl_mulfx(12, sgl_cos(k) + 0x10000);
            g = sgl_mulfx(8, sgl_sin(k) + 0x10000);
            b = sgl_mulfx(12, sgl_cos(k) + 0x10000);
        }
        E55_FAN_PAL[i] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
    s1st_cram_queue((u32)E55_FAN_PAL, 0x100, 128);
}

/* the fan (block 44's fx_bg_fan with the sprite record on the stack and attribute 0x4100): 32 wedges (the screen's
 * middle, a point, the one before, the middle) round the middle out to 320 across and 160 up and down, at SGL_DEPTH
 * less 1.0 */
ORIG(0x0604B2B0) void e55_fan(void)
{
    s32 q[8], p[3], o[3], i, a;
    u16 s[5];
    s[0] = E55_FAN_TEX;
    s[1] = 0x14A0;
    s[2] = 0x4100;
    s[3] = 0;
    s[4] = 2;
    q[0] = q[1] = q[6] = q[7] = 0;
    for (i = 0, a = 0; i <= 32; i++, a += 0x800) {
        s1st_15676();
        sgl_matrix_scale(0x20000, 0x10000, 0x10000);
        sgl_rot_z((s16)a);
        sgl_transform_point(0, -0xA00000, 0, p);
        s1st_15650();
        if (i) {
            q[2] = p[0];
            q[3] = p[1];
            q[4] = o[0];
            q[5] = o[1];
            s1st_05708(q, SGL_DEPTH - 0x10000, (u32)s);
        }
        o[0] = p[0];
        o[1] = p[1];
    }
}

/* the plane's 128 colours (CRAM 0x500), each of red, green, blue 3/4 of (i - its offset), 0 to 31: offsets 8, 24, 64
 * with variant 1 (orange), 64, 24, 8 with 2 (blue), 64, 16, 48 with 3 (green); else red and blue (i - 32)/2, green (i -
 * 64)/2; then its bitmap in VDP2's VRAM (0x25E60000): 8 rows of 512 bytes, each (x & 255) folded at 127 (0-127-0, twice) */
ORIG(0x0604B3A4) __attribute__((optimize("no-tree-switch-conversion"))) void e55_floor(void)
{
    s32 i, k, r, a, b, c, v, x, y;
    volatile u8 *p;
    for (i = 0; i <= 127; i++) {
        v = ef_variant;
        if (v == 1 || v == 2 || v == 3) {
            if (v == 1) {
                a = 8; b = 24; c = 64;
            } else if (v == 2) {
                a = 64; b = 24; c = 8;
            } else {
                a = 64; b = 16; c = 48;
            }
            E55_PAL[i] = (E55_CL31((i - c) * 3 / 4) & 31) << 10 | (E55_CL31((i - b) * 3 / 4) & 31) << 5
                         | (E55_CL31((i - a) * 3 / 4) & 31) | 0x8000;
        } else {
            x = (i - 32) / 2;
            y = (i - 64) / 2;
            E55_PAL[i] = (E55_CL31(x) & 31) << 10 | (E55_CL31(y) & 31) << 5 | (E55_CL31(x) & 31) | 0x8000;
        }
    }
    s1st_cram_queue((u32)E55_PAL, 0x500, 128);
    for (i = 0, p = (volatile u8 *)0x25E60000; i <= 0x1FF; i++, p++) {
        k = i & 255;
        if (k > 127)
            k = 255 - k;
        for (r = 0; r < 0x1000; r += 0x200)
            p[r] = k;
    }
}

/* the plane's line table (0x060B5000, 240 rows {x, y, z}; the first call also e55_floor): x 32.0 cos(0xC00 t + 0x200
 * row) less 80.0 sin(0x300 t) plus 3.0 t (less, with pad button 0x40); y 4.0 less SGL_FFD34; z 0x28F plus 16 (row / 4
 * x row / 4) (0x106 a row with pad button 0x20); the scene's +40 set (each row), +35 cleared */
ORIG(0x0604B68C) void e55_scroll(void)
{
    E55Vars *e = E55V;
    s32 i, x, n, z, *p = (s32 *)0x060B5000;
    if (!e->t)
        e55_floor();
    for (i = 0, z = 0; i <= 0xEF; i++, p += 3, z += 0x106) {
        n = e->t;
        x = sgl_mulfx(sgl_cos((s16)(n * 0xC00 + (i << 9))), 0x200000);
        if (E55_PAD & 64)
            p[0] = x - sgl_mulfx(sgl_sin((s16)(n * 3 << 8)), 0x500000) - (n * 3 << 16);
        else
            p[0] = x - sgl_mulfx(sgl_sin((s16)(n * 3 << 8)), 0x500000) + (n * 3 << 16);
        if (E55_PAD & 32)
            p[2] = z + 0x28F;
        else
            p[2] = (i / 4 * i / 4 << 4) + 0x28F;
        p[1] = 0x40000 - SGL_FFD34;
        F8(EF_SCENE, 40) = 1;
    }
    F8(EF_SCENE, 35) = 0;
    e->t++;
}

/* the effect's start (stub 0; once): -1 if it ran already, else 0 */
ORIG(0x0604B7F4) s32 e55_start(void)
{
    E55Vars *e = E55V;
    u8 *m;
    if (e->started)
        return -1;
    e->started = 1;
    ef_hit_wait(EF_CODE);
    fx_bg_tex();
    F8(EF_SCENE, 34) = 1;
    sgl_byte_ffdb8_set(5, 0);
    F8(EF_SIDE0, 0x103) = 0;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    F8(m, 0x103) = 0;
    F8(EF_SIDE0, 0x109) = 1;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    F8(m, 0x109) = 1;
    ef_zoom_to(90);                 /* (the original passes a second argument, 2, that ef_zoom_to doesn't read) */
    return 0;
}

/* the frame task (above) */
ORIG(0x0604B8B0) void e55_main_task(void)
{
    E55Vars *e = E55V;
    u8 *m = EF_SIDE0;
    if (F8(m, 0xEE))
        F8(m, 0xF1) = 1;
    e55_fan();
    e55_scroll();
    if (ef_variant == 3) {
        e->cyc++;
        e55_fan_cols(e->cyc);
    }
    x014_fit_clear();
    ef_fit_both();
    if (!e->yaw_set) {
        e->yaw_set = 1;
        e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    x014_fit_angles((s16)sgl_mulfx(sgl_sin((s16)(e->cam_t * 0x180)), 0x1000), e->yaw);
    x014_cam_fit(-50);
    ef_cam_ease(0x2666, 0, 0x640000);
    e->yaw += 0x140;
    e->cam_t++;
    F8(EF_SCENE, 28) = 1;
}

/* the end (stub 2): the settings back, ef_end_fade2; 0 */
ORIG(0x0604B9CC) s32 e55_end(void)
{
    u8 *m;
    F8(EF_SCENE, 34) = 0;
    sgl_byte_ffdb8_set(5, 2);
    F8(EF_SIDE0, 0x103) = 1;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    F8(m, 0x103) = 1;
    F8(EF_SIDE0, 0x109) = 0;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    F8(m, 0x109) = 0;
    ef_end_fade2();
    return 0;
}
