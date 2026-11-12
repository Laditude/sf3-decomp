/* The specials' effect type 9 (EFFECT.BIN block 54, 6 specials: ef_variant 1 Kamaitachi, Tornado; 2 Desert Storm,
 * Mist Storm, Storm Fang; 3 Hell Wind; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c): block 33's
 * Tornado (e33.c) without its magic circle, glow, camera fit and lifted target. The start waits for the near side's hit
 * (ef_hit_wait), zooms to 60 degrees and makes Tornado's debris: twelve kites (the even ones' middle points 0.3 out,
 * 0.4 in rather than 0.4 either way) on the strips of two flickering textures (64 x 124, fx_dsp_flicker2) through the
 * wind colours (CRAM 0x180, e54_pal: 32 - |32 sin| in green and red, 5 less in blue), and the 64 quads (fx_quads64_init).
 * The frame task cycles the wind colours (4 a frame) and lights the scene (ef_variant 1 half, 2 and 3 full). From the
 * near side's first hit (+0xF7) the debris column (8 layers 2 apart, rising 2 a frame through 60, turning, widening as
 * they rise, mirrored in x) travels from the near side towards the target, the whole way in 32 frames (on past it),
 * drawn while the target is shown; each later hit is counted (+0xF1 one more), and one more at the 35th frame. The
 * wind's sound (0x21B) once. Every frame the near side's +0xF7, the column's frames and its +0xF1 go to the debug text
 * layer as hex (cells 10, 10-12; written whether or not the debug mode is on). The end (stub 2): 25 frames, the
 * target's x and y put back (nothing moves it), white light, sound 0x220, ef_end_fade2. The variant changes only the
 * light: the small 8 x 8 texture (ef_variant 0 or less) and e54_pal's variant-4 ramp are never used, and the block's
 * fx_gusts64 (lib_fx.c) is never called. */
#include "effect.h"

typedef struct {
    u8 started;                     /* 0x0604C4F4: the start ran (once only) */
    s32 gust_slot, gust_t;          /* 0x0604C4F8, 0x0604C4FC: fx_gusts64's (lib_fx.c) */
    s32 pad500;
    s32 col_t;                      /* 0x0604C504: the column's frames since the first hit (-1: none yet) */
    s32 cyc;                        /* 0x0604C508: the wind colours' cycle (e54_pal(1)) */
    s32 light_t;                    /* 0x0604C50C: a pulse (+0x900 a frame; its colour offset is not used) */
    s32 hit_n;                      /* 0x0604C510: the frames with the near side's +0xF7 set */
    u8 snd;                         /* 0x0604C514: the sound 0x21B to play (1 at first) */
    s32 spin;                       /* 0x0604C518: the column's frames drawn */
    s32 grow;                       /* 0x0604C51C: x 1.1 + 1 a frame (0 while spin is; read by nothing) */
} E54Vars;
#define E54V            ((E54Vars *)0x0604C4F4)

#define E54_PAL_POS     (*(s32 *)0x0604C450)        /* e54_pal(1)'s cycle position */
#define E54_JOB_FLICK   0x0604C454                  /* the textures' flicker (17; fx_dsp_flicker2) */
#define E54_JOB_A       0x0604C47C                  /* texture A's (34; +48 its VDP1 address) */
#define E54_JOB_B       0x0604C4B8                  /* texture B's */
#define E54_NEAR_MID    ((s32 *)0x0604CA94)         /* the near side's centre at its first hit (not read) */
#define E54_TEX_A       ((u16 *)0x0604CAA4)         /* texture A (64 x 124), its upper 120 rows, 4 strips of 31 */
#define E54_TEX_B       ((u16 *)0x0604CAB4)         /* texture B, the same */
#define E54_CYCLED      ((u16 *)0x0604CAC4)         /* the wind colours' indices, cycled */
#define E54_PAL         ((u16 *)0x0604CBC4)         /* the wind colours (CRAM 0x180) */
#define E54_DEBRIS_PTS  ((s32 (*)[3])0x0604ED70)    /* 12 pieces x 4 points */
#define E54_SMALL_TEX   (*(s32 *)0x0604EFB0)        /* the 8 x 8 texture (fx_quads64_init's, never made) */
#define E54_DEBRIS_OBJ  ((EfObj *)0x0604EFC0)
#define E54_DEBRIS_POLY ((EfPoly *)0x0604EFE0)      /* 12 */
#define E54_TARGET_POS  ((s32 *)0x0604F8D0)         /* the far side's position at the start */
#define E54_DEBRIS_ATTR ((EfAttr *)0x0604F8E0)      /* 12 */

#define E54_TARGET(m)   ((m) && F8(m, 0x105) && !F8(EF_SCENE, 47))   /* the far side's model is shown */
#define E54_ABS(x)      ((x) >= 0 ? (x) : -(x))     /* (the original's evaluates x twice) */

/* the wind colours (e33_pal's but for the black test). cycle 0: 128 to CRAM 0x180, i (with variant 4: 127 down to 64,
 * then 64 up) as a sine's angle (i << 10): 32 - |32 sin| in green and red, 5 less in blue; all three 0 black. cycle 1:
 * the indices from the cycle position on, (0x180 + k) in both bytes where colour k isn't black, else 0 */
ORIG(0x0604B0AC) void e54_pal(s32 cycle)
{
    s32 i, k, v, b, g, r, c;
    if (!cycle) {
        for (i = 0; i <= 127; i++) {
            k = ef_variant == 4 ? (i > 63 ? i : 127 - i) : i;
            k = (s16)(k << 10);
            v = 32 - E54_ABS(sgl_mulfx(32, sgl_sin(k)));
            g = b = v;
            r = v - 5;
            if (b > 31)
                b = 31;
            if (b < 0)
                b = 0;
            if (v > 31)
                g = 31;
            if (g < 0)
                g = 0;
            if (r > 31)
                r = 31;
            if (r < 0)
                r = 0;
            c = (r & 31) << 10 | (g & 31) << 5 | (b & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            E54_PAL[i] = c;
        }
        s1st_cram_queue((u32)E54_PAL, 0x180, 0x80);
        return;
    }
    for (i = 0; i <= 127; i++) {
        k = (i + E54_PAL_POS) & 127;
        E54_CYCLED[i] = E54_PAL[k] ? (k + 0x180) << 8 | (k + 0x180) : 0;
    }
}

/* the debris (e33_debris_init's): (ef_variant 1 up, always) the wind colours, textures A and B (64 x 124) and their DSP
 * jobs (the flicker), each's upper 120 rows and 4 strips of 31 rows; (else) the wind ramp and an 8 x 8 texture from a
 * table (127 + 2(16 - row - column)). 12 quads at order 70 (texture A's strips, else the small one) over 12 pieces of 4
 * points: a kite at a random angle a (its ends at a and a + 30 degrees, the middle two at a + 10 degrees: the odd
 * pieces' 0.4 up and down, the even ones' 0.3 out and 0.4 in), 5 + 20 random out, up to 2 random down */
ORIG(0x0604B3AC) void e54_debris_init(void)
{
    u8 tex[64];
    s32 i, j, k, q, a, h, r, b;
    EfPoly *pl;
    EfAttr *t;
    EfObj *o;
    s32 *p;
    if (ef_variant > 0) {
        e54_pal(0);
        E54_TEX_A[0] = ef_handle_new();
        s1st_tex_set(E54_TEX_A[0], 64, 124, 2, 0, 16);
        E54_TEX_B[0] = ef_handle_new();
        s1st_tex_set(E54_TEX_B[0], 64, 124, 2, 0, 16);
        F32(E54_JOB_A, 48) = s1st_tex_addr(E54_TEX_A[0]);
        F32(E54_JOB_B, 48) = s1st_tex_addr(E54_TEX_B[0]);
        ef_dsp_new(17, E54_JOB_FLICK, (u32)fx_dsp_flicker2, 1);
        s1st_dsp_job_chain(34, E54_JOB_A, 0);
        s1st_dsp_job_chain(34, E54_JOB_B, 0);
        E54_TEX_A[1] = ef_handle_new();
        ef_tex_part(E54_TEX_A[1], E54_TEX_A[0], 0, 120, 2);
        E54_TEX_B[1] = ef_handle_new();
        ef_tex_part(E54_TEX_B[1], E54_TEX_B[0], 0, 120, 2);
        for (i = 0; i <= 3; i++) {
            E54_TEX_A[2 + i] = ef_handle_new();
            ef_tex_part(E54_TEX_A[2 + i], E54_TEX_A[0], i * 31, 31, 2);
        }
        for (i = 0; i <= 3; i++) {
            E54_TEX_B[2 + i] = ef_handle_new();
            ef_tex_part(E54_TEX_B[2 + i], E54_TEX_B[0], i * 31, 31, 2);
        }
    } else {
        fx_ramp_wind();
        for (i = 0, k = 0; i <= 7; i++)
            for (j = 0; j <= 7; j++, k++)
                tex[k] = (16 - (i + j)) * 2 + 127;
        E54_SMALL_TEX = ef_handle_new();
        s1st_tex_set(E54_SMALL_TEX, 8, 8, 2, (u32)tex, 16);
    }
    for (i = 0, pl = E54_DEBRIS_POLY; i <= 11; i++, pl++) {
        pl->v[0] = 4 * i;
        pl->v[1] = 4 * i + 1;
        pl->v[2] = 4 * i + 3;
        pl->v[3] = 4 * i + 2;
    }
    o = E54_DEBRIS_OBJ;
    o->pts = (u32)E54_DEBRIS_PTS;
    o->npts = 48;
    o->polys = (u32)E54_DEBRIS_POLY;
    o->npolys = 12;
    o->attrs = (u32)E54_DEBRIS_ATTR;
    for (i = 0, t = E54_DEBRIS_ATTR; i <= 11; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = ef_variant > 0 ? E54_TEX_A[2 + i % 4] : E54_SMALL_TEX;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, q = 0; i <= 11; i++) {
        a = sgl_rand16();
        h = -sgl_rand16() * 2;
        r = sgl_rand16() * 20 + 0x50000;
        b = (s16)(a + 0x71C);
        for (j = 0; j <= 3; j++, q++) {
            p = E54_DEBRIS_PTS[q];
            if (!j || j == 3) {
                p[0] = sgl_mulfx(sgl_cos(j ? (s16)(a + 0x1555) : (s16)a), r);
                p[2] = sgl_mulfx(sgl_sin(j ? (s16)(a + 0x1555) : (s16)a), r);
                p[1] = h;
            } else if (i & 1) {
                p[0] = sgl_mulfx(sgl_cos(b), r);
                p[2] = sgl_mulfx(sgl_sin(b), r);
                p[1] = j == 1 ? h + 0x6666 : h - 0x6666;
            } else {
                p[0] = sgl_mulfx(sgl_cos(b), j == 1 ? r + 0x4CCC : r - 0x6666);
                p[2] = sgl_mulfx(sgl_sin(b), j == 1 ? r + 0x4CCC : r - 0x6666);
                p[1] = h;
            }
        }
    }
}

/* the effect's start (stub 0; once): the far side's position kept (when its model shows), ef_hit_wait with X014's
 * effect code, the zoom to 60 degrees, the debris, the 64 quads. -1 if it ran already */
ORIG(0x0604B990) s32 e54_start(void)
{
    u8 *m;
    if (E54V->started)
        return -1;
    E54V->started = 1;
    m = EF_SIDE1;
    if (E54_TARGET(m)) {
        E54_TARGET_POS[0] = F32(EF_FAR, 32);
        E54_TARGET_POS[1] = F32(EF_FAR, 36);
        E54_TARGET_POS[2] = F32(EF_FAR, 40);
    }
    ef_hit_wait(EF_CODE);
    ef_zoom_to(60);                 /* (the original passes a second argument, 3, that ef_zoom_to doesn't read) */
    e54_debris_init();
    fx_quads64_init();
    return 0;
}

/* the frame task: the wind colours cycling (4 a frame), the light (full with ef_variant 2 up, else half); the near
 * side's +0xF7 as hex at text cell (10, 10). At its first frame with +0xF7 the column starts (its frames 0, the near
 * side's centre kept), at each later one its +0xF1 one more. Then, once started: the column's frames at (10, 11); the
 * wind's sound once; the view at the near side turned to the target (ef_view(0, 1)), moved on frames / 32 of the
 * distance (+0xF1 one more at frame 35); the debris in a column of 8 layers (2 apart in x, rising 2 a frame through
 * 60, turning, widening as they rise, mirrored in x) over a shown target; its +0xF1 at (10, 12) */
ORIG(0x0604BE98) void e54_main_task(void)
{
    E54Vars *e = E54V;
    s16 rgb[3];
    s32 j, a, b, d, x, y;
    u32 cell;
    u8 *m;
    E54_PAL_POS = e->cyc << 2;
    e54_pal(1);
    e->cyc++;
    /* (a colour offset worked out but never used) */
    rgb[0] = 10;
    rgb[1] = -12;
    rgb[2] = -12;
    rgb[0] = rgb[1] = rgb[2] = sgl_mulfx(sgl_sin((s16)e->light_t), 64) + 64;
    (void)rgb;
    if (ef_variant > 1)
        ef_light_set(0x10000, 0x10000, 0xCCCC);
    else
        ef_light_set(0x8000, 0x8000, 0x6666);
    e->light_t += 0x900;
    cell = s1st_text_cell(10, 10);
    sgl_hex_to_cells(FS8(EF_SIDE0, 0xF7), cell);
    if (F8(EF_SIDE0, 0xF7)) {
        if (++e->hit_n == 1) {
            e->col_t = 0;
            x014_model_mid(EF_SIDE0, E54_NEAR_MID);
        } else
            F8(EF_SIDE0, 0xF1)++;
    }
    if (e->col_t == -1)
        return;
    e->col_t++;
    cell = s1st_text_cell(10, 11);
    sgl_hex_to_cells(e->col_t, cell);
    if (e->snd) {
        e->snd = 0;
        s1st_sound(0x21B);
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    d = ef_view(0, 1);
    if (!e->spin)
        e->grow = 0;
    sgl_translate(0, 0, e->col_t * d / 32);
    if (e->col_t == 35)
        F8(EF_SIDE0, 0xF1)++;
    e->grow = sgl_mulfx(e->grow, 0x11999) + 0x10000;
    s1st_15620();
    for (j = 0, a = 0, b = 0; j <= 7; j++, a += 0x234, b += 0x60000) {
        s1st_155F0();
        y = -(s32)(((u32)b + ((u32)e->spin << 17)) % 0x3C0000);
        sgl_translate((j << 17) - 0xA0000, y, 0);
        sgl_rot_y((s16)((a + 0x5C2) * e->spin + (j << 16) / 10));
        x = -y;
        sgl_matrix_scale(-(x / 16 + 0x10000), x / 32 + 0x10000, x / 16 + 0x10000);
        m = EF_SIDE1;
        if (E54_TARGET(m))
            sgl_cmd_queue_obj((u32)E54_DEBRIS_OBJ);
    }
    s1st_15650();
    e->spin++;
    s1st_15650();
    s1st_15650();
    cell = s1st_text_cell(10, 12);
    sgl_hex_to_cells(FS8(EF_SIDE0, 0xF1), cell);
}

/* the end (stub 2): 25 frames; the shown target's x and y put back (its start position; z is not), the light back to
 * white, sound 0x220, ef_end_fade2; 0 */
ORIG(0x0604C228) s32 e54_end(void)
{
    u8 *m;
    s1st_frame_wait(25);
    m = EF_SIDE1;
    if (E54_TARGET(m)) {
        F32(EF_FAR, 32) = E54_TARGET_POS[0];
        F32(EF_FAR, 36) = E54_TARGET_POS[1];
    }
    ef_light_rgb(0x10000, 0x10000, 0x10000);
    ef_light_set(0x10000, 0x10000, 0x10000);
    s1st_sound(0x220);
    ef_end_fade2();
    return 0;
}
