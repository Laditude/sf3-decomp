/* The effect library: the code every EFFECT.BIN block carries (tools/decomp/effects.py; docs/ENGINE_NOTES.md
 * "EFFECT.BIN"). Written from block 6's copies (Blaze); each copy in another block names that block's variables, which
 * lie after its code: LIB(E06, addr) / LIBSYM(E06, addr) give block 6's addresses and the build finds the others by
 * lining up the literal pools.
 *
 * What it does, roughly: an effect's start (ef_start) puts the magic circle on the floor (MGCIRCLE.BIN, file 0x19C,
 * loaded to 0x00290000 and unpacked into VDP2's rotation plane: the circle task and its draw task), fades the stage's
 * colours (the CRAM palettes through colour ramps), waits for the near side's cast animation and starts the block's
 * own main task (ef_main_task); the clean-up (ef_cleanup) removes the tasks and puts the scene back. Around them: the
 * points of the two sides' models, the camera's fit, the view turned towards the target, the summons' model swap (the
 * near side's model kept and given back), sound once or every n frames, DSP jobs, texture handles. */
#include "effect.h"

LIBSYM(E06, 0x06048D24) extern const u8 ef_err_text[];          /* "EFC-ERR" */
LIBSYM(E06, 0x0604CCF8) extern s32 ef_variant;                  /* the effect code's variant + 1 (1-16) */
LIBSYM(E06, 0x0604CCFC) extern s16 ef_keep_unit;                /* the near side's model while a summon's is shown */
LIBSYM(E06, 0x0604CCFE) extern s16 ef_keep_model;               /* (-1: none kept) */
LIBSYM(E06, 0x0604CD00) extern s16 ef_keep_74;
LIBSYM(E06, 0x0604CD02) extern s8 ef_keep_state;                /* 0 kept, 1 its file queued, 2 given back */
LIBSYM(E06, 0x0604CD04) extern u16 ef_ramp_grey[64];            /* two colour ramps (x014_ramp_set) */
LIBSYM(E06, 0x0604CF68) extern u16 ef_ramp_fn[32];
LIBSYM(E06, 0x0604CD84) extern s32 ef_wave_t;                   /* the wave task's frame count */
typedef struct { s32 a, da, amp, slope, e, f, z; } EfWave;     /* the wave's phase, step, amplitude, slope... */
LIBSYM(E06, 0x0604CFA8) extern EfWave ef_wave;
LIBSYM(E06, 0x0604CFC8) extern u16 ef_ramp_fade[32];
LIBSYM(E06, 0x0604CD88) extern s32 ef_circle_state;             /* 0 loading, 1 unpacked */
LIBSYM(E06, 0x0604CD8C) extern s32 ef_fade_n;
LIBSYM(E06, 0x0604CD90) extern s32 ef_fade_done;
LIBSYM(E06, 0x0604CD94) extern s32 ef_circle_t;                 /* the circle's frames (16: complete) */
LIBSYM(E06, 0x0604CD98) extern u8 ef_circle_wall;               /* the circle stood up (a wall, not the floor) */
LIBSYM(E06, 0x0604CD99) extern s8 ef_tint[3];                   /* r, g, b added to the colour ramps (ef_ramp_mix) */
LIBSYM(E06, 0x0604CD9C) extern s32 ef_orbit_step;
LIBSYM(E06, 0x0604CDA0) extern u8 ef_orbit_on;                  /* the scene's light circling the centre */
LIBSYM(E06, 0x0604CDA4) extern s32 ef_circle_spin;
LIBSYM(E06, 0x0604CDA8) extern s32 ef_orbit_a;
LIBSYM(E06, 0x0604CDAC) extern s32 ef_zoom_cur;
LIBSYM(E06, 0x0604CDB0) extern s32 ef_zoom_end;
LIBSYM(E06, 0x0604CDB4) extern s32 ef_zoom_k;
LIBSYM(E06, 0x0604CDB8) extern s32 ef_hit_n;
LIBSYM(E06, 0x0604CDBC) extern s8 ef_dsp_n;
LIBSYM(E06, 0x0604CDBD) extern s8 ef_snd_kind;
LIBSYM(E06, 0x0604CDBE) extern u8 ef_snd_armed;
LIBSYM(E06, 0x0604CDC0) extern s32 ef_snd_wait;
LIBSYM(E06, 0x0604CDC4) extern s16 ef_fade_rgb[3];
LIBSYM(E06, 0x0604CDCA) extern s16 ef_fade_rgb2[3];
LIBSYM(E06, 0x0604CDD0) extern u8 ef_stage_pending;
LIBSYM(E06, 0x0604CDD2) extern u16 ef_handle_n;
LIBSYM(E06, 0x0604D008) extern u16 ef_pal[256];                 /* X014's palette 97 as the effect shows it */
LIBSYM(E06, 0x0604D208) extern s32 ef_pos[3];                   /* the near side's position at the start */
LIBSYM(E06, 0x0604D218) extern s16 ef_dsp_ids[32];
LIBSYM(E06, 0x0604D258) extern u16 ef_cram[128];                /* palette 98 as shown (CRAM 0x25F00800) */
LIBSYM(E06, 0x0604D358) extern u16 ef_cram_hi[64];              /* (its +0x100: CRAM 0x25F00900) */
LIBSYM(E06, 0x0604D3D8) extern u16 ef_cram_top[64];             /* (its +0x180: CRAM 0x25F00980) */
LIBSYM(E06, 0x06050790) extern s32 ef_mid2[3];
LIBSYM(E06, 0x060507A0) extern s32 ef_centre[3];                /* the near side's position (ef_begin) */
LIBSYM(E06, 0x060507B0) extern s32 ef_centre2[3];
LIBSYM(E06, 0x060507BC) extern s32 ef_zoom0;                    /* the zoom at the start */
LIBSYM(E06, 0x060507C0) extern s32 ef_mid[3];                   /* the target model's centre */
LIBSYM(E06, 0x060507CC) extern s32 ef_lights_on;
LIBSYM(E06, 0x0604C3E8) extern void ef_main_task(void);         /* the block's own frame task */
LIBSYM(E06, 0x0605079C) extern s16 ef_cam_pitch;                /* the camera's angles (ef_cam_clamp) */
LIBSYM(E06, 0x060507AC) extern s16 ef_cam_yaw;
LIBSYM(E06, 0x0604CDD4) extern s16 ef_scene48;                  /* the scene's +48 counter last seen */
LIBSYM(E06, 0x0604CDD6) extern s8 ef_model_away;                /* a model's data moved to 0x060A0000 */
u32 ef_lshr(u32 v, s32 n);                               /* SHC's logical shift right (below) */

void ef_light_rgb(s32 r, s32 g, s32 b);
void ef_light_set(s32 r, s32 g, s32 b);
void ef_light_floor(s32 r, s32 g, s32 b);
void ef_light_top(s32 r, s32 g, s32 b);
void ef_handles_free(void);
void ef_after_begin(void);

/* a fatal error in debug mode: "EFC-ERR" and the code on the debug layer, and a stop */
LIB(E06, 0x06048D2C) void ef_fatal(s32 code)
{
    if (DEBUG_MODE) {
        sgl_text_to_cells(ef_err_text, 0x25E58514);
        sgl_hex_to_cells(code, 0x25E58522);
        for (;;)
            ;
    }
}

/* a point on the near side's model: its part 32, else 17, 48 or 0x81; else part 9 lowered by its height and 13
 * (y) and moved 10 on (z); else its position and offset, likewise (0, 0, 0 with no model) */
LIB(E06, 0x06048D70) void ef_near_point(s32 *out)
{
    u8 *m = EF_SIDE0;
    if (!m || !F8(m, 0x105)) {
        out[2] = 0;
        out[1] = 0;
        out[0] = 0;
        return;
    }
    if (x014_part_count(EF_SIDE0, 32)) {
        x014_model_pt(EF_SIDE0, 32, out);
        return;
    }
    if (x014_part_count(EF_SIDE0, 17)) {
        x014_model_pt(EF_SIDE0, 17, out);
        return;
    }
    if (x014_part_count(EF_SIDE0, 48)) {
        x014_model_pt(EF_SIDE0, 48, out);
        return;
    }
    if (x014_part_count(EF_SIDE0, 0x81)) {
        x014_model_pt(EF_SIDE0, 0x81, out);
        return;
    }
    if (x014_part_count(EF_SIDE0, 9)) {
        x014_model_pt(EF_SIDE0, 9, out);
        m = EF_SIDE0;
    } else {
        m = EF_SIDE0;
        out[0] = F32(m, 32) + F32(m, 116);
        out[2] = F32(m, 40) + F32(m, 124);
    }
    out[1] = F32(m, 36) - F32(m, 0x84) - 0xD0000;
    out[2] += 0xA0000;
}

/* a point on the far side's model (the near side's when there is no far model): part 9, else 1, else its position
 * and offset (0, 0, 0 with no far model loaded, or when the scene has one side only: +47) */
LIB(E06, 0x06048E78) void ef_far_point(s32 *out)
{
    u8 *m = EF_SIDE1;
    if (!m || !F8(m, 0x105) || F8(EF_SCENE, 47)) {
        out[2] = 0;
        out[1] = 0;
        out[0] = 0;
        return;
    }
    if (x014_part_count(EF_FAR, 9)) {
        x014_model_pt(EF_FAR, 9, out);
        return;
    }
    if (x014_part_count(EF_FAR, 1)) {
        x014_model_pt(EF_FAR, 1, out);
        return;
    }
    m = EF_FAR;
    out[0] = F32(m, 32) + F32(m, 116);
    out[1] = F32(m, 36) + F32(m, 120);
    out[2] = F32(m, 40) + F32(m, 124);
}

/* a summon: the near side's model kept (unit, model, +74) before the block swaps in the creature's */
LIB(E06, 0x06048FC8) void ef_keep_side0(void)
{
    u8 *m;
    if (ef_keep_model != -1)
        return;
    m = EF_SIDE0;
    if (!m || !F8(m, 0x105))
        return;
    ef_keep_model = F16(m, 70);
    ef_keep_unit = F16(EF_SIDE0, 68);
    ef_keep_74 = F16(EF_SIDE0, 74);
    ef_keep_state = 0;
}

/* the kept model's file queued again once the scene's +48 counter is down to 1 */
LIB(E06, 0x06049024) void ef_keep_preload(void)
{
    s16 k = ef_keep_model;
    if (k == -1 || ef_keep_state)
        return;
    if (F16(EF_SCENE, 48) > 1)
        return;
    x014_preload(k);
    ef_keep_state = 1;
}

/* the kept model given back to the near side (its file queued first if it wasn't) */
LIB(E06, 0x06049068) void ef_keep_restore(void)
{
    s16 k = ef_keep_model;
    if (k != -1 && !ef_keep_state) {
        x014_preload(k);
        ef_keep_state = 1;
    }
    if (ef_keep_model != -1 && ef_keep_state == 1) {
        x014_side_free(0);
        x014_side_new(0, ef_keep_unit, ef_keep_model, ef_keep_74, 1);
        x014_place(1, 0);
        ef_keep_state = 2;
    }
    ef_keep_model = -1;
}

/* x014_model_items callbacks: an item's attribute byte (+1) made flat (bit 4), smooth (bit 5) or plain */
LIB(E06, 0x060490F0) void ef_attr_flat(u8 *p)
{
    p[1] = (p[1] & ~0x20) | 0x10;
}

/* colour ramps 16-31 set to the grey ramp (18-20 to its second row), the ramp made (row 0: 2k - 15 clamped to 0-31,
 * as grey), the near side's items made flat */
LIB(E06, 0x06049100) void ef_ramps_grey(void)
{
    s32 k, i, j, c;
    for (k = 16; k <= 31; k++)
        x014_ramp_set(k, ef_ramp_grey + ((u32)(k - 18) <= 1 || k == 20 ? 32 : 0));
    for (i = 0; i < 1; i++)
        for (j = 0; j <= 31; j++) {
            if (i == 0 || !(j & 1)) {
                c = 2 * j - 15;
                if (c > 31)
                    c = 31;
                if (c < 0)
                    c = 0;
            } else
                c = j / 2;
            c &= 31;
            ef_ramp_grey[i * 32 + j] = c << 10 | c << 5 | c | 0x8000;
        }
    x014_model_items(EF_SIDE0, (u32)ef_attr_flat);
}

LIB(E06, 0x060491D0) void ef_attr_smooth(u8 *p)
{
    p[1] = (p[1] & ~0x10) | 0x20;
}

/* colour ramps 32-38 set to a ramp of 32 made by fn(k) (none: grey, odd k at half), the far side's items smooth */
LIB(E06, 0x060491E0) void ef_ramps_fn(s32 (*fn)(s32))
{
    s32 k, c;
    for (k = 32; k <= 38; k++)
        x014_ramp_set(k, ef_ramp_fn);
    if (fn) {
        for (k = 0; k <= 31; k++)
            ef_ramp_fn[k] = fn(k);
    } else {
        for (k = 0; k <= 31; k++) {
            c = (k & 1) ? (k / 2) & 31 : k & 31;
            ef_ramp_fn[k] = c << 10 | c << 5 | c | 0x8000;
        }
    }
    x014_model_items(EF_FAR, (u32)ef_attr_smooth);
}

/* the wave task: the 240 rows of the line table at 0x060B5000 ({x, y << 16, z}), x waving with a sine whose
 * amplitude grows over the first 32 frames (double with one side only); the scene told to use it (+35 = 2) */
LIB(E06, 0x060492B0) void ef_wave_task(void)
{
    EfWave *w = &ef_wave;
    s32 t = ef_wave_t, i, a, s;
    s32 *p;
    w->a = t << 4;
    w->da = sgl_mulfx(0x38E, sgl_sin((s16)(t << 9))) + 0xAAA;
    w->amp = sgl_mulfx(0xF0000, sgl_sin((s16)(ef_wave_t * 0x213))) + 0x140000;
    s = sgl_mulfx(0x20000, sgl_sin((s16)(ef_wave_t << 8)));
    w->slope = s;
    t = ef_wave_t;
    if (t <= 31) {
        w->amp = w->amp * t / 32;
        w->slope = s * t / 32;
    }
    w->e = ef_wave_t * 0xE0;
    w->f = sgl_mulfx(0x1999, sgl_sin((s16)(ef_wave_t << 8))) + 0x3333;
    if (F8(EF_SCENE, 47))
        w->amp = w->amp * 2 + 0x140000;
    w->z = 0x10000;
    p = (s32 *)0x060B5000;
    for (i = 0; i <= 0xEF; i++, p += 3) {
        a = sgl_mulfx(sgl_sin((s16)w->a), w->amp);
        p[0] = w->slope * i + a;
        w->a += w->da;
        p[1] = i << 16;
        p[2] = w->z;
    }
    F8(EF_SCENE, 35) = 2;
    ef_wave_t++;
}

/* the magic circle's file (MGCIRCLE.BIN, 0x19C) queued to 0x00290000, after the PCM stream and a sound */
LIB(E06, 0x06049440) void ef_circle_load(void)
{
    x039_pcm_wait();
    s1st_sound(0x213);
    s1st_frame_wait(1);
    s1st_queue_load(0x19C, 0x00290000);
}

/* the circle's file loaded */
LIB(E06, 0x06049484) s32 ef_circle_loaded(void)
{
    return s1st_file_busy(0x19C) == 0;
}

/* the circle unpacked: its palette (0x200 bytes) to palette 98, its picture (word LZSS) to 0x060A0000 and from there
 * into VDP2's VRAM, 256 rows of 512 bytes, each row's first half zero */
LIB(E06, 0x060494A4) void ef_circle_unpack(void)
{
    u32 zero[64];
    u32 v, src;
    s32 i;
    for (i = 0; i <= 63; i++)
        zero[i] = 0;
    sgl_cpu_copy(0x00290000, (u32)EF_PAL98, 0x200);
    s1st_decompress(0x00290000 + 0x202, 0x060A0000);
    v = 0x25E00000;
    src = 0x060A0000;
    for (i = 0; i <= 0xFF; i++) {
        sgl_scu_copy(v, (u32)zero, 0x100);
        v += 0x100;
        sgl_scu_copy(v, src, 0x100);
        v += 0x100;
        src += 0x100;
    }
}

/* colour ramp 48: ramp 15's colours made grey from their blue (+ d, clamped to 0-31) */
LIB(E06, 0x06049544) void ef_ramp_dim(s32 d)
{
    u16 *p, *q = ef_ramp_fade;
    s32 i, c;
    u32 v;
    x014_ramp_set(48, ef_ramp_fade);
    p = x014_ramp_of(15);
    for (i = 0; i <= 31; i++) {
        v = *p++;
        c = (((s32)v >> 10) & 31) + d;
        if (c < 0)
            c = 0;
        else if (c > 31)
            c = 31;
        c &= 31;
        *q++ = c << 10 | c << 5 | c | 0x8000;
    }
    x014_set_D2B8(48);
}

/* the fade task: the stage's colours down a step a frame; the scene told the circle is done at -25 (or once it is
 * complete), the task ended past -32; with the lights on, the light colour follows */
LIB(E06, 0x060495F0) void ef_fade_task(void)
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

LIB(E06, 0x06049684) void ef_fade_start(void)
{
    ef_lights_on = 1;
    s1st_task_add((u32)ef_fade_task, 0x100);
    ef_fade_n = 10;
    ef_fade_done = 0;
}

/* the circle task: once the file is in, the lights off, VDP2's rotation plane on, the scene told (+27), the circle
 * unpacked; then 16 frames counted and the task ended */
LIB(E06, 0x060496BC) void ef_circle_task(void)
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
LIB(E06, 0x06049744) void ef_circle_draw(void)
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

/* the circle started: the near side's position kept, the circle's file queued, the wave, circle and draw tasks */
LIB(E06, 0x06049A20) void ef_circle_start(void)
{
    ef_pos[0] = F32(EF_SIDE0, 32);
    ef_pos[1] = F32(EF_SIDE0, 36);
    ef_pos[2] = F32(EF_SIDE0, 40);
    ef_circle_state = 0;
    ef_circle_load();
    s1st_task_add((u32)ef_wave_task, 0x10A);
    s1st_task_add((u32)ef_circle_task, 0x100);
    s1st_task_add((u32)ef_circle_draw, 0x110);
    x014_stages_flag();
    if (F16(EF_STAGE, 12))
        x014_fade_back(20);
}

/* the zoom task: the zoom eased towards its end by ef_zoom_k a frame, snapped within 3.0 */
LIB(E06, 0x06049AB4) void ef_zoom_task(void)
{
    s32 a, d;
    if (ef_zoom_cur == ef_zoom_end) {
        s1st_task_remove((u32)ef_zoom_task);
        return;
    }
    a = sgl_mulfx(ef_zoom_cur, 0x10000 - ef_zoom_k);
    ef_zoom_cur = a + sgl_mulfx(ef_zoom_end, ef_zoom_k);
    d = ef_zoom_cur - ef_zoom_end;
    if (d >= 0 ? d <= 0x2FFFF : ef_zoom_end - ef_zoom_cur <= 0x2FFFF)
        ef_zoom_cur = ef_zoom_end;
    sgl_queue_cmd12(ef_zoom_cur);
}

LIB(E06, 0x06049B54) s32 ef_zoom_busy(void)
{
    return ef_zoom_cur != ef_zoom_end;
}

/* the zoom eased to a view angle of deg degrees */
LIB(E06, 0x06049B6C) void ef_zoom_to(s32 deg)
{
    s32 x, q;
    s1st_task_add((u32)ef_zoom_task, 0x132);
    ef_zoom_cur = VIEW_ZOOM;
    x = deg << 16;                              /* x / 360, as SHC divides by a constant */
    q = (s32)(((long long)x * (s32)0xB60B60B7) >> 32);
    q = ((q + x) >> 8) - (x >> 31);
    sgl_queue_cmd12_div((s16)q);
    ef_zoom_end = VIEW_ZOOM;
    sgl_queue_cmd12(ef_zoom_cur);
    ef_zoom_k = 0x2666;
}

/* the effect begun: the zoom kept, the variant (bits 8-11 of the code, + 1), X014's zoom reset, the centre (the near
 * side's position) and the target model's centre, the block's main task added, palette 97 copied, the camera's angles */
LIB(E06, 0x06049BEC) void ef_begin(s32 code)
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

/* the hit task: counts ef_hit_n down while the near side plays the scene's animation; at 0 its +0xEA and +0xEB set */
LIB(E06, 0x06049D08) void ef_hit_task(void)
{
    s32 n = ef_hit_n;
    u8 *m;
    if (n > 0) {
        m = EF_SIDE0;
        if (m && F8(m, 0x105) && F16(m, 102) == EF_ANIM0)
            ef_hit_n = n - 1;
    }
    if (ef_hit_n)
        return;
    m = EF_SIDE0;
    if (!m || !F8(m, 0x105))
        return;
    F8(m, 0xEA) = 1;
    F8(EF_SIDE0, 0xEB) = 1;
    s1st_task_remove((u32)ef_hit_task);
}

/* without the animation's events 4 and 5 the hit task counts instead; then ef_begin, X014's 0x0609D1BC at least 3 */
LIB(E06, 0x06049D90) void ef_hit_wait(s32 code)
{
    if (!x014_event_count(EF_SIDE0, EF_ANIM0, 4) && !x014_event_count(EF_SIDE0, EF_ANIM0, 5))
        s1st_task_add((u32)ef_hit_task, 0x101);
    ef_begin(code);
    if (!F16(EF_VAR120, 12))
        F16(EF_VAR120, 12) = 3;
}

/* an effect's usual start: the circle, the begin, the scene's flags, the fade, the grey ramps */
LIB(E06, 0x06049E10) void ef_start(s32 code)
{
    ef_circle_start();
    ef_hit_wait(code);
    F8(EF_SCENE, 35) = 1;
    F8(EF_SCENE, 27) = 0;
    F8(EF_SCENE, 45) = 1;
    ef_fade_start();
    ef_ramps_grey();
}

LIB(E06, 0x06049E60) void ef_attr_clear(u8 *p)
{
    p[1] &= 15;
}

/* a DSP job (1ST) whose id is kept for the clean-up (32 at most: EFC-ERR 2) */
LIB(E06, 0x06049E6C) s32 ef_dsp_new(s32 kind, u32 params, u32 cb, s32 period)
{
    s32 id;
    s16 *p;
    if (ef_dsp_n > 31) {
        ef_fatal(2);
        return s1st_dsp_job_new(kind, params, cb, period);
    }
    id = s1st_dsp_job_new(kind, params, cb, period);
    p = &ef_dsp_ids[ef_dsp_n];
    *p = id;
    ef_dsp_n++;
    return *p;
}

LIB(E06, 0x06049EDC) void ef_dsp_kill_all(void)
{
    s32 i;
    for (i = 0; i < ef_dsp_n; i++)
        s1st_dsp_job_kill(ef_dsp_ids[i]);
}

/* the clean-up's closing sound for the kind ef_sound_once played */
LIB(E06, 0x06049F18) void ef_sound_end(void)
{
    if (ef_snd_kind == 1)
        s1st_sound(0xFB);
    if (ef_snd_kind == 2)
        s1st_sound(0x220);
    if (ef_snd_kind == 3)
        s1st_sound(0x25D);
}

/* a sound once (while armed), its kind kept for ef_sound_end; 1 if played */
LIB(E06, 0x06049F60) s32 ef_sound_once(s32 id, s32 kind)
{
    if (!ef_snd_armed)
        return 0;
    ef_snd_armed = 0;
    s1st_sound(id);
    ef_snd_kind = kind;
    return 1;
}

/* a sound every n + 1 calls; 1 if played */
LIB(E06, 0x06049F94) s32 ef_sound_every(s32 id, s32 n)
{
    if (ef_snd_wait) {
        ef_snd_wait--;
        return 0;
    }
    s1st_sound(id);
    ef_snd_wait = n;
    return 1;
}

/* the clean-up: the tasks removed, the scene's flags back, the models' attributes plain, the stage's floors loaded
 * again if the circle had replaced them, the lights back, the effect's texture handles, DSP jobs and sound ended */
LIB(E06, 0x06049FC8) void ef_cleanup(void)
{
    u8 *sc = EF_SCENE;
    s1st_task_remove((u32)ef_main_task);
    s1st_task_remove((u32)ef_zoom_task);
    s1st_task_remove((u32)ef_circle_draw);
    s1st_task_remove((u32)ef_fade_task);
    s1st_task_remove((u32)ef_circle_task);
    s1st_task_remove((u32)ef_wave_task);
    s1st_task_remove((u32)ef_hit_task);
    F8(sc, 35) = 1;
    F8(sc, 28) = 0;
    x014_set_D2B8(15);
    F8(sc, 24) = 0;
    F8(sc, 25) = 0;
    x014_model_items(EF_SIDE0, (u32)ef_attr_clear);
    x014_model_items(EF_FAR, (u32)ef_attr_clear);
    if (FS8(sc, 34) == 1 || FS8(sc, 27) == 1) {
        F8(sc, 34) = 1;
        sgl_set_224w(0x100000);
        F8(sc, 27) = 1;
        x014_stages_load(EF_STAGE_A, EF_STAGE_B);
    }
    ef_light_set(0x10000, 0x10000, 0x10000);
    ef_handles_free();
    ef_dsp_kill_all();
    ef_sound_end();
    CAM_ROLL = 0;
    s1st_hook_reset();
}

/* the end: once the circle is complete, a fade (colour ef_fade_rgb), the clean-up, the stage's fade or VDP2's */
LIB(E06, 0x0604A114) void ef_end_fade(void)
{
    while (ef_circle_t <= 15)
        s1st_frame_wait(1);
    s1st_fade(95, 31, ef_fade_rgb);
    ef_cleanup();
    sgl_byte_FDAD_set(64);
    if (F16(EF_STAGE, 12))
        x014_fade(1);
    else {
        sgl_word416_f1(1);
        sgl_word416_f2(3);
    }
}

LIB(E06, 0x0604A1A4) void ef_end_fade2(void)
{
    s1st_fade(95, 31, ef_fade_rgb2);
    ef_cleanup();
    if (F16(EF_STAGE, 12))
        x014_fade(10);
    else {
        sgl_word416_f1(1);
        sgl_word416_f2(3);
    }
}

/* the floors queued again (once) when the scene asks (+34) and its +48 counter is down to 1 */
LIB(E06, 0x0604A1FC) void ef_stage_requeue(void)
{
    if (!ef_stage_pending || !F8(EF_SCENE, 34) || F16(EF_SCENE, 48) > 1)
        return;
    ef_stage_pending = 0;
    x014_stage_queue(EF_STAGE_A, EF_STAGE_B);
}

/* the centre and the target's centre kept and given back */
LIB(E06, 0x0604A250) void ef_centre_save(void)
{
    ef_centre2[0] = ef_centre[0];
    ef_centre2[1] = ef_centre[1];
    ef_centre2[2] = ef_centre[2];
}

LIB(E06, 0x0604A26C) void ef_centre_load(void)
{
    ef_centre[0] = ef_centre2[0];
    ef_centre[1] = ef_centre2[1];
    ef_centre[2] = ef_centre2[2];
}

LIB(E06, 0x0604A288) void ef_mid_save(void)
{
    ef_mid2[0] = ef_mid[0];
    ef_mid2[1] = ef_mid[1];
    ef_mid2[2] = ef_mid[2];
}

LIB(E06, 0x0604A2A4) void ef_mid_load(void)
{
    ef_mid[0] = ef_mid2[0];
    ef_mid[1] = ef_mid2[1];
    ef_mid[2] = ef_mid2[2];
}

/* the matrix put at the centre (kinds 0, 2) or the target (1, 3) and turned towards the other (kinds 2, 3 in height
 * too); mul 1: the matrix multiplied by itself after 1ST 0x060155F0; the distance (16.16) returned */
LIB(E06, 0x0604A2C0) s32 ef_view(s32 kind, s32 mul)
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

/* n colours from src to dst through three 32-step ramps: r, g and b scaled by fr, fg, fb (16.16) and ef_tint added
 * (at most 31); with mode set, a factor over 1.0 goes towards white instead */
LIB(E06, 0x0604A494) void ef_ramp_mix(u16 *src, u16 *dst, s32 n, s32 fr, s32 fg, s32 fb, s32 mode)
{
    s8 tr[32], tg[32], tb[32];
    s32 i, t;
    u32 v;
    for (i = 0; i <= 31; i++) {
        if (mode && fr > 0x10000) {
            t = sgl_mulfx(i, 0x20000 - fr);
            tr[31 - i] = 31 - t;
            if (tr[31 - i] < 0)
                tr[31 - i] = 0;
        } else {
            t = sgl_mulfx(i, fr);
            tr[i] = ef_tint[0] + t;
            if (tr[i] > 31)
                tr[i] = 31;
        }
        if (mode && fg > 0x10000) {
            t = sgl_mulfx(i, 0x20000 - fg);
            tg[31 - i] = 31 - t;
            if (tg[31 - i] < 0)
                tg[31 - i] = 0;
        } else {
            t = sgl_mulfx(i, fg);
            tg[i] = ef_tint[1] + t;
            if (tg[i] > 31)
                tg[i] = 31;
        }
        if (mode && fb > 0x10000) {
            t = sgl_mulfx(i, 0x20000 - fb);
            tb[31 - i] = 31 - t;
            if (tb[31 - i] < 0)
                tb[31 - i] = 0;
        } else {
            t = sgl_mulfx(i, fb);
            tb[i] = ef_tint[2] + t;
            if (tb[i] > 31)
                tb[i] = 31;
        }
    }
    for (i = 0; i < n; i++) {
        v = *src++;
        *dst++ = tb[(v >> 10) & 31] << 10 | 0x8000 | tg[(v >> 5) & 31] << 5 | tr[v & 31];
    }
}

/* the stage's lights: palettes 98 (CRAM 0x800-0xBFF, in parts) and 97 (0xA00) mixed and queued to VDP2 */
LIB(E06, 0x0604A684) void ef_light_rgb(s32 r, s32 g, s32 b)
{
    ef_ramp_mix(EF_PAL98, ef_cram, 0x100, r, g, b, 1);
    s1st_vdp_queue((u32)ef_cram, 0x25F00800, 0x200);
}

LIB(E06, 0x0604A6D0) void ef_light_lo(s32 r, s32 g, s32 b)
{
    ef_ramp_mix(EF_PAL98, ef_cram, 0x80, r, g, b, 0);
    s1st_vdp_queue((u32)ef_cram, 0x25F00800, 0x100);
}

LIB(E06, 0x0604A71C) void ef_light_hi(s32 r, s32 g, s32 b)
{
    ef_ramp_mix(EF_PAL98 + 0x80, ef_cram_hi, 0x80, r, g, b, 0);
    s1st_vdp_queue((u32)ef_cram_hi, 0x25F00900, 0x100);
}

LIB(E06, 0x0604A770) void ef_light_set(s32 r, s32 g, s32 b)
{
    ef_ramp_mix(EF_PAL97, ef_pal, 0x100, r, g, b, 1);
    s1st_vdp_queue((u32)ef_pal, 0x25F00A00, 0x200);
}

LIB(E06, 0x0604A7BC) void ef_light_floor(s32 r, s32 g, s32 b)
{
    ef_ramp_mix(EF_PAL98, ef_cram, 0xC0, r, g, b, 0);
    ef_cram[0] = 0;
    s1st_vdp_queue((u32)ef_cram, 0x25F00800, 0x180);
}

LIB(E06, 0x0604A80C) void ef_light_top(s32 r, s32 g, s32 b)
{
    ef_ramp_mix(EF_PAL98 + 0xC0, ef_cram_top, 64, r, g, b, 0);
    s1st_vdp_queue((u32)ef_cram_top, 0x25F00980, 0x80);
}

/* a texture handle of the effect's (50-99; EFC-ERR 1 past them: then one of 1ST's). The original returns the count
 * before it was raised, the handle */
LIB(E06, 0x0604A858) s32 ef_handle_new(void)
{
    u16 n = ef_handle_n;
    if (n <= 99) {
        ef_handle_n = n + 1;
        return n;
    }
    ef_fatal(1);
    return s1st_handle_alloc();
}

/* the effect's texture handles (from 50) given back to SGL's table */
LIB(E06, 0x0604A88C) void ef_handles_free(void)
{
    s32 i;
    u16 *e;
    for (i = 50; i < ef_handle_n; i++) {
        e = (u16 *)(TEX_TABLE + i * 8);
        s1st_tex_unmark(i);
        e[0] = 0;
        e[1] = 0;
        e[2] = 0;
        e[3] = 0;
        MEM8(TEX_KIND + i) = 0xFF;
        ((u16 *)TEX_CG)[i] = 0xFFFF;
    }
}

/* handle dst made a part of handle src's texture: the same width, height h, its CG (a * 4 * width >> b) / 8 further */
LIB(E06, 0x0604A910) void ef_tex_part(s32 dst, s32 src, s32 a, s32 h, s32 b)
{
    u32 t = TEX_TABLE;
    volatile u16 *e = (u16 *)(t + dst * 8);        /* (written in the original's order: a junk handle's entry can
                                                      lie on hardware) */
    u16 *s = (u16 *)(t + src * 8);
    u32 w = s[0], cg = s[2];
    cg += ef_lshr(a * 4 * w, b) >> 3;
    ((volatile u16 *)TEX_CG)[dst] = cg;
    e[0] = w;
    e[1] = h;
    e[2] = cg;
    e[3] = (w >> 3) << 8 | h;
    MEM8(TEX_KIND + dst) = MEM8(TEX_KIND + src);
}

/* the camera's fit given the far side's point (its height x 3/4, or its +0x88 if more) */
LIB(E06, 0x0604A9A8) void ef_fit_far(void)
{
    s32 pt[3], v;
    u8 *m = EF_SIDE1;
    if (!m || !F8(m, 0x105) || F8(EF_SCENE, 47))
        return;
    x014_cam_point(EF_FAR, pt, 2);
    m = EF_FAR;
    v = F32(m, 0x84) * 3 / 4;
    if (v < F32(m, 0x88))
        v = F32(m, 0x88);
    x014_fit_add(pt, v);
}

LIB(E06, 0x0604AA6C) void ef_fit_near(void)
{
    s32 pt[3], v;
    u8 *m = EF_SIDE0;
    if (!m || !F8(m, 0x105))
        return;
    x014_cam_point(m, pt, 2);
    m = EF_SIDE0;
    v = F32(m, 0x84) * 3 / 4;
    if (v < F32(m, 0x88))
        v = F32(m, 0x88);
    x014_fit_add(pt, v);
}

LIB(E06, 0x0604AAD4) void ef_fit_both(void)
{
    ef_fit_near();
    ef_fit_far();
}

/* the camera eased by t towards X014's fitted position and target (0x0609D4E0, 0x0609D4D0): the position kept at
 * least lo from the target across the floor, and moved at most step a call (t scaled down) */
LIB(E06, 0x0604AAF0) void ef_cam_ease(s32 t, s32 lo, s32 step)
{
    s32 p[3], d[3], q[3], a, x, y, k, dist;
    s32 *cp = (s32 *)CAM_POS, *ct = (s32 *)CAM_TARGET;
    a = sgl_mulfx(((s32 *)X014_VAR(93))[0], t);
    p[0] = a + sgl_mulfx(cp[0], 0x10000 - t);
    a = sgl_mulfx(((s32 *)X014_VAR(93))[1], t);
    p[1] = a + sgl_mulfx(cp[1], 0x10000 - t);
    a = sgl_mulfx(((s32 *)X014_VAR(93))[2], t);
    p[2] = a + sgl_mulfx(cp[2], 0x10000 - t);
    d[0] = (p[0] - ct[0]) / 256;
    d[1] = (p[1] - ct[1]) / 256;
    d[2] = (p[2] - ct[2]) / 256;
    x = sgl_mulfx(d[0], d[0]);
    y = sgl_mulfx(d[1], d[1]);
    dist = sgl_sqrt8(x + y + sgl_mulfx(d[2], d[2])) << 8;
    if (dist < lo && dist > 0x28E) {
        k = sgl_div16(dist, lo) << 8;
        q[0] = sgl_mulfx(d[0], k) + ct[0];
        q[1] = p[1];
        q[2] = sgl_mulfx(d[2], k) + ct[2];
    } else {
        q[0] = p[0];
        q[1] = p[1];
        q[2] = p[2];
    }
    d[0] = (q[0] - cp[0]) / 256;
    d[1] = (q[1] - cp[1]) / 256;
    d[2] = (q[2] - cp[2]) / 256;
    x = sgl_mulfx(d[0], d[0]);
    y = sgl_mulfx(d[1], d[1]);
    dist = sgl_sqrt8(x + y + sgl_mulfx(d[2], d[2])) << 8;
    k = t;
    if (dist > step) {
        k = sgl_mulfx(t, sgl_div16(dist, step));
        a = sgl_mulfx(q[0], k);
        cp[0] = a + sgl_mulfx(cp[0], 0x10000 - k);
        a = sgl_mulfx(q[1], k);
        cp[1] = a + sgl_mulfx(cp[1], 0x10000 - k);
        a = sgl_mulfx(q[2], k);
        cp[2] = a + sgl_mulfx(cp[2], 0x10000 - k);
    } else {
        cp[0] = q[0];
        cp[1] = q[1];
        cp[2] = q[2];
    }
    a = sgl_mulfx(((s32 *)X014_VAR(92))[0], k);
    ct[0] = a + sgl_mulfx(ct[0], 0x10000 - k);
    a = sgl_mulfx(((s32 *)X014_VAR(92))[1], k);
    ct[1] = a + sgl_mulfx(ct[1], 0x10000 - k);
    a = sgl_mulfx(((s32 *)X014_VAR(92))[2], k);
    ct[2] = a + sgl_mulfx(ct[2], 0x10000 - k);
}

/* the pitch from a to b (s16): their height difference against their distance across the floor (both / 32) */
LIB(E06, 0x0604ADA8) s32 ef_angle_y(s32 *a, s32 *b)
{
    s32 p[3], q[3], dy, x;
    p[0] = a[0] / 32;
    p[1] = a[1] / 32;
    p[2] = a[2] / 32;
    q[0] = b[0] / 32;
    q[1] = b[1] / 32;
    q[2] = b[2] / 32;
    dy = q[1] - p[1];
    x = sgl_mulfx(p[0] - q[0], p[0] - q[0]);
    return (s16)sgl_atan2(sgl_sqrt8(x + sgl_mulfx(p[2] - q[2], p[2] - q[2])), dy);
}

/* the heading from b to a across the floor (s16) */
LIB(E06, 0x0604AE78) s32 ef_angle_xz(s32 *a, s32 *b)
{
    return (s16)sgl_atan2(a[2] - b[2], a[0] - b[0]);
}

/* the camera's pitch and heading kept (from the target to the position) */
LIB(E06, 0x0604AE98) void ef_after_begin(void)
{
    ef_cam_pitch = ef_angle_y((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    ef_cam_yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
}

/* the camera's kept angles moved towards (pitch, yaw) by at most dp and dy, and given to X014's fit (export 89) */
LIB(E06, 0x0604AEDC) void ef_cam_clamp(s32 pitch, s32 dp, s32 yaw, s32 dy)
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

/* the scene's +48 counter against the last call's: 1 up, 0 the same, -1 down */
LIB(E06, 0x0604AF74) s32 ef_scene_step(void)
{
    s32 c = F16(EF_SCENE, 48), r;
    if (c > ef_scene48)
        r = 1;
    else if (c >= ef_scene48)
        r = 0;
    else
        r = -1;
    ef_scene48 = F16(EF_SCENE, 48);
    return r;
}

/* a model's data moved out to 0x060A0000 and back (the near side's; the far side's) */
LIB(E06, 0x0604AFA8) void ef_near_away(void)
{
    if (ef_model_away)
        return;
    x014_model_move(*(u32 *)EF_SIDE0, 0x060A0000);
    ef_model_away = 1;
}

LIB(E06, 0x0604AFE0) void ef_near_back(void)
{
    if (ef_model_away != 1)
        return;
    x014_model_move(0x060A0000, *(u32 *)EF_SIDE0);
    ef_model_away = 0;
}

LIB(E06, 0x0604B018) void ef_far_away(void)
{
    u8 *m;
    if (ef_model_away)
        return;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    x014_model_move(*(u32 *)m, 0x060A0000);
    ef_model_away = 1;
}

LIB(E06, 0x0604B05C) void ef_far_back(void)
{
    u8 *m;
    if (ef_model_away != 1)
        return;
    m = EF_SIDE1;
    if (!m)
        m = EF_SIDE0;
    x014_model_move(0x060A0000, *(u32 *)m);
    ef_model_away = 0;
}

LIB(E06, 0x0604B0A0) void ef_model_away_reset(void)
{
    ef_model_away = 0;
}

/* stub 1's target (0x06048D0C) in every block: 0 */
LIB(E06, 0x0604CBF4) s32 ef_stub1(void)
{
    return 0;
}

/* SHC's logical shift right, linked into every block after its code (r4 >> r5, 0 for a count over 31 taken as unsigned,
 * so also for a negative one): the original is a computed jump (mova, a byte table, jmp) into a chain of shlr / shlr2 /
 * shlr8 / shlr16 ending in rts, the count's bits 16, 8, 4, 2, 1 in turn. The C does the same steps in the same
 * order (the SH-2 has no variable shift: a shift by a variable would call this very helper). */
LIB(E06, 0x0604CC68) u32 ef_lshr(u32 v, s32 n)
{
    if ((u32)n > 31)
        return 0;
    if (n & 16) v >>= 16;
    if (n & 8) v >>= 8;
    if (n & 4) v >>= 4;
    if (n & 2) v >>= 2;
    if (n & 1) v >>= 1;
    return v;
}

LIB(E06, 0x0604CCF4) void ef_nop(void)
{
}
