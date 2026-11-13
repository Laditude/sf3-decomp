/* A special's effect (EFFECT.BIN block 40; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c). NO SPELL
 * OR EFFECT TYPE USES THIS BLOCK: the game never fires it; its tests are on synthetic fires (emu/effect_capture.py 40
 * --fire 1:0 --remap 1: spell 1's table entry pointed at block 40) and on the --set runs of
 * Work/runs/effect/e40_runs.py. It is block 4's kit (the chain of 16 quads on eight glow textures: fx_chain_init
 * calls the block's two hooks e40_pal32 and e40_glow_tex; the lights; fx_chain_step each frame) with its own scene:
 * nine rings of two points (the k-th ring 20.0 further out, each point's angle drifting by a speed, 0x200 apart) as
 * eight quads (object 0x0604CA80) drawn through twenty random turns (the object turned about z, and about x first
 * for the odd ones; drawn when the turn number and the call count differ in the low bit), a second, ready-made object
 * (0x0604C9A0) drawn through six turns, and a 16 x 64 glow texture with a DSP job (fx_dsp_glow). The start (stub 0)
 * builds that, the frame task (added by ef_start) moves it, the end (stub 2) gives it back. */
#include "effect.h"

#define E40_T           (*(s32 *)0x0604C004)        /* the ring points' call count (mod 10; 0 sets them up) */
#define E40_U           (*(s32 *)0x0604C008)        /* the twenty turns' call count */
#define E40_V           (*(s32 *)0x0604C00C)        /* the six turns' call count */
#define E40_FADE_END    ((s16 *)0x0604C010)         /* the end's colour offset */
#define E40_PAL32       ((u16 *)0x0604C508)         /* the glow's 32 colours (CRAM 0x100) */
#define E40_A           ((s32 *)0x0604C548)         /* the rings' angles */
#define E40_AS          ((s16 *)0x0604C570)         /* their speeds (the first call's) */
#define E40_R           ((s32 *)0x0604C588)         /* the rings' radii */
#define E40_RS          ((s32 *)0x0604C5B0)         /* their speeds */
#define E40_S1          ((s16 *)0x0604C5D8)         /* [20] the first turns (about z) */
#define E40_S2          ((s16 *)0x0604C600)         /* [20] the second turns (about y; set, never read) */
#define E40_S3          ((s16 *)0x0604C628)         /* [6] the six turns' */
#define E40_S4          ((s16 *)0x0604C638)         /* [6] (set, never read) */
#define E40_GLOW_TEX    ((u16 *)0x0604C648)         /* the 8 glow textures' handles */
#define E40_TEXFREE     ((u16 *)0x0604C818)         /* [3] textures the end gives back */
#define E40_JOB         (*(s32 *)0x0604C7E0)        /* a DSP job the end kills */
#define E40_DG_ID       (*(s32 *)0x0604CEF8)        /* the glow texture's DSP job */
#define E40_JOB_DG      0x0604BFA0                  /* its record (17; fx_dsp_glow) */
#define E40_JOB_DGTEX   0x0604BFC8                  /* its texture's (34; +48 its VDP1 address) */
#define E40_DG_ATTR     ((EfAttr *)0x0604BF3C)      /* the eight glow parts' attributes (only .tex is set) */
#define E40_OBJ         ((EfObj *)0x0604CA80)       /* the rings: 18 points, 8 quads */
#define E40_OBJ2        0x0604C9A0                  /* the second, ready-made object */
#define E40_ATTR        ((EfAttr *)0x0604CF00)      /* [8] */
#define E40_POLY        ((EfPoly *)0x0604CF60)      /* [8] */
#define E40_PTS         ((s32 (*)[3])0x0604D240)    /* [18] */

/* the glow's 32 colours to CRAM 0x100: red i - 16 (0-31), green 7i/8, blue i */
ORIG(0x0604B0D8) void e40_pal32(void)
{
    s32 i, r, c;
    for (i = 0; i <= 31; i++) {
        r = i - 16;
        if (r < 0)
            r = 0;
        if (r > 31)
            r = 31;
        c = (i & 31) << 10 | (i * 7 / 8 & 31) << 5 | (r & 31);
        E40_PAL32[i] = c | 0x8000;
    }
    s1st_cram_queue((u32)E40_PAL32, 0x100, 32);
}

/* the 8 glow textures (32 x 32, built in a stack buffer): (15 - the distance from (15, 15)) / 2 + 4k, 0 past 15 out,
 * at most 31 */
ORIG(0x0604B14C) void e40_glow_tex(void)
{
    u8 buf[32 * 32];
    s32 k, n, x, y, d, v, h;
    for (k = 0; k <= 7; k++) {
        for (n = 0; n <= 1023; n++) {
            x = (n & 31) - 15;
            y = (n >> 5) - 15;
            d = sgl_isqrt(y * y + x * x);
            v = 0;
            if (d <= 15)
                v = ((15 - d) >> 1) + 4 * k;
            if (v > 31)
                v = 31;
            buf[n] = v;
        }
        h = s1st_handle_alloc();
        E40_GLOW_TEX[k] = h;
        s1st_tex_set(h, 32, 32, 2, (u32)buf, 16);
    }
}

/* a 16 x 64 texture (1) with its DSP job (fx_dsp_glow, chained once) and its eight 8-row parts into the glow parts'
 * attributes */
ORIG(0x0604B6C0) void e40_dglow_init(void)
{
    s32 h, k, i;
    h = s1st_handle_alloc();
    F32(E40_JOB_DGTEX, 48) = s1st_tex_set(h, 16, 64, 1, 0, 16);
    E40_DG_ID = s1st_dsp_job_new(17, E40_JOB_DG, (u32)fx_dsp_glow, 1);
    s1st_dsp_job_chain(34, E40_JOB_DGTEX, 0);
    for (i = 0; i <= 7; i++) {
        k = s1st_handle_alloc();
        ef_tex_part(k, h, 8 * i, 8, 1);
        E40_DG_ATTR[i].tex = k;
    }
}

/* the start (stub 0): X014's effect code, the 8 quads (quad i: points 2i, 2i + 1, 2i + 3, 2i + 2; one object, the
 * glow parts' textures, 0x14A8, 0x2100), the 18 points (ring k of two at radius k x 30.0 (0x1E0000), angle 0x800
 * further for the second; z 0), zoom to 70 degrees, the chain, the lights; 0 */
ORIG(0x0604B774) s32 e40_start(void)
{
    s32 i, j, a, r;
    EfPoly *pl;
    EfAttr *at;
    ef_start(EF_CODE);
    for (i = 0; i <= 7; i++) {
        pl = &E40_POLY[i];
        pl->v[0] = (s16)(2 * i);
        pl->v[1] = (s16)(2 * i) + 1;
        pl->v[2] = (s16)(2 * i) + 3;
        pl->v[3] = (s16)(2 * i) + 2;
    }
    E40_OBJ->pts = (u32)E40_PTS;
    E40_OBJ->npts = 18;
    E40_OBJ->polys = (u32)E40_POLY;
    E40_OBJ->npolys = 8;
    E40_OBJ->attrs = (u32)E40_ATTR;
    e40_dglow_init();
    for (i = 0; i <= 7; i++) {
        at = &E40_ATTR[i];
        at->flag = 1;
        at->sort = 71;
        at->tex = E40_DG_ATTR[i].tex;
        at->atr = 0x14A8;
        at->col = 0x2100;
        at->gou = 0;
        at->dir = 2;
    }
    r = 0;
    for (i = 0; i <= 8; i++) {
        a = 0;
        for (j = 0; j <= 1; j++) {
            E40_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)a), r);
            E40_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)a), r);
            E40_PTS[2 * i + j][2] = 0;
            a += 0x800;
        }
        r += 0x1E0000;
    }
    ef_zoom_to(70);
    fx_chain_init();
    fx_lights_dim();
    return 0;
}

/* the frame task: a colour offset (-70 each; then 0 on 60 calls in 100, else a random 0-127), SGL's settings, then for
 * the nine rings (the ring's angle A, radius R and the two speeds): on the call that finds E40_T = 0 the angle a random
 * 0-0xFFF, its speed mulfx(rand, 0x7FF - angle), the radius rand x 40 + ring x 20.0 and its speed a random; later calls
 * the angle gains its speed / 32 and the radius its speed / 8 (once per point of the ring, so twice a call); each ring's
 * two points a circle's (angle and angle + 0x200). E40_T counts mod 10. Then the camera, the view, the twenty turns of
 * the ring object (about z by the sine of the sine of the turn x the call count / 256, and about y by the second
 * table's; odd turns first about x by half a turn; drawn when the call count and the turn number differ in the low
 * bit), the chain's step, the six turns of the second object (about z, the call count / 2048) and 1ST's two
 * task calls. (The original also compares (T + 1) x 0x1999 with 0xFFFF and ignores it.) */
ORIG(0x0604B8F8) void e40_main_task(void)
{
    s16 fade[3];
    s32 i, j, a;
    fade[0] = -70;
    fade[1] = -70;
    fade[2] = -70;
    if (s1st_random(100) > 39)
        a = 0;
    else
        a = sgl_rand16() & 127;
    fade[0] = a;
    fade[1] = a;
    fade[2] = a;
    s1st_fade(95, 1, fade);
    sgl_word428_lo(0x140);
    sgl_byte_FDAD_set(64);
    sgl_word416_f1(3);
    for (i = 0; i <= 8; i++) {
        if (E40_T == 0) {
            E40_A[i] = sgl_rand16() & 0xFFF;
            a = 0x7FF - E40_A[i];
            E40_AS[i] = sgl_mulfx(sgl_rand16(), a);
        } else
            E40_A[i] += (s16)(E40_AS[i] / 32);
        for (j = 0; j <= 1; j++) {
            if (E40_T == 0) {
                E40_R[i] = sgl_rand16() * 40 + i * 0x140000;
                E40_RS[i] = sgl_rand16();
            } else
                E40_R[i] += E40_RS[i] / 8;
            E40_PTS[2 * i + j][0] = sgl_mulfx(sgl_cos((s16)(E40_A[i] + 0x200 * j)), E40_R[i]);
            E40_PTS[2 * i + j][1] = sgl_mulfx(sgl_sin((s16)(E40_A[i] + 0x200 * j)), E40_R[i]);
            E40_PTS[2 * i + j][2] = 0;
        }
    }
    E40_T = (E40_T + 1) % 10;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(1, 1);
    if (E40_U == 0) {
        for (i = 0; i <= 19; i++) {
            E40_S1[i] = sgl_rand16() * 2;
            E40_S2[i] = sgl_rand16() * 2;
        }
    }
    for (i = 0; i <= 19; i++) {
        sgl_matrix_identity(0);
        if (i & 1)
            sgl_rot_x(-0x8000);
        sgl_rot_z((s16)sgl_sin((s16)sgl_sin((s16)(E40_S1[i] * E40_U / 256))));
        sgl_rot_y((s16)sgl_sin((s16)sgl_sin((s16)(E40_S2[i] * E40_U / 256))));
        if ((E40_U ^ i) & 1)
            sgl_cmd_queue_obj((u32)E40_OBJ);
    }
    E40_U++;
    fx_chain_step();
    if (E40_V == 0) {
        for (i = 0; i <= 5; i++) {
            E40_S3[i] = sgl_rand16() * 2;
            E40_S4[i] = sgl_rand16() * 2;
        }
    }
    for (i = 0; i <= 5; i++) {
        sgl_matrix_identity(0);
        if (i & 1)
            sgl_rot_x(-0x8000);
        sgl_rot_z((s16)sgl_sin((s16)sgl_sin((s16)(E40_S3[i] * E40_V / 2048))));
        sgl_cmd_queue_obj(E40_OBJ2);
    }
    E40_V++;
    s1st_15650();
    s1st_15650();
}

/* the end (stub 2): the colour offset back (mode 31), three textures and two DSP jobs given back, the fade; 0 */
ORIG(0x0604BD54) s32 e40_end(void)
{
    s1st_fade(31, 1, E40_FADE_END);
    s1st_tex_free(E40_TEXFREE[0]);
    s1st_tex_free(E40_TEXFREE[1]);
    s1st_tex_free(E40_TEXFREE[2]);
    s1st_dsp_job_kill(E40_JOB);
    s1st_dsp_job_kill(E40_DG_ID);
    ef_end_fade();
    sgl_byte_FDAD_set(0);
    return 0;
}
