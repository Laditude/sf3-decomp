/* A spell effect (EFFECT.BIN block 16; tools/decomp/effects.py, the library in lib_effect.c and lib_fx.c). NO SPELL OR
 * EFFECT TYPE USES THIS BLOCK: the game never fires it; its tests are on synthetic fires (emu/effect_capture.py 16
 * --fire 1:0 --remap 1: spell 1's table entry pointed at block 16) and on the --set runs of Work/runs/effect/e16_runs.py.
 * What it does: a 10 x 10 grid of points (60.0 apart in x and z) with 81 quads in an 80 x 30 texture (0x257) whose
 * heights (y) come from a table of 100 {height, speed} pairs (W2) and whose corners are lit by a 128-colour ramp
 * (e16_pal1, CRAM 0x100; e16_pal2 at CRAM 0x180 for a second look) by that height; under it a cone of six rings of
 * eight points (20.0 up per ring from a table) and 40 quads in the two ring textures. Three DSP jobs flicker the
 * textures (e16_job_a: a 1024-pair table of random 0xD80-0x1540 flickers; e16_job_b: 100 pairs sparkling), the frame
 * task (e16_main, task 0x102) runs the SGL settings, the stage counter (the colours change on the third frame), the
 * grid heights and the cone's rings (the cone turns by 0xA8 a frame), and e16_cam (task 0x100) looks at the target
 * and draws the two objects. The start (stub 0) builds all that, the end (stub 2) gives it back. */
#include "effect.h"

#define E16_STAGE       (*(s8 *)0x0604C0A0)         /* the frame task's counter (stops at 4) */
#define E16_ANG         (*(u16 *)0x0604C0A2)        /* the cone's angle (+0xA8 a frame) */
#define E16_RING_Y      ((s32 *)0x0604C0A4)         /* [6] the rings' heights (-40, -15, -5, 0, -10, 0; the image's) */
#define E16_PAL1        ((u16 *)0x0604C5AC)         /* 128 colours (CRAM 0x100) */
#define E16_PAL2        ((u16 *)0x0604C6AC)         /* 128 colours (CRAM 0x180) */
typedef struct { s16 a, b; } E16Pair;
#define E16_W2          ((E16Pair *)0x0604C7AC)     /* [100] the grid's heights (a) and speeds (b) */
#define E16_W1          ((E16Pair *)0x0604C93C)     /* [100] {0xFF, 0x80} */
#define E16_JOB_PAR1    0x0604BF9C                  /* the first flicker job's parameters (17) */
#define E16_JOB_A       0x0604BFC4                  /* texture A's job record (34; +48 its VDP1 address) */
#define E16_JOB_PAR2    0x0604C000                  /* the second flicker job's */
#define E16_JOB_B       0x0604C028                  /* the ring textures' (34) */
#define E16_JOB_C       0x0604C064
#define E16_A           ((E16Pair *)0x0604CACC)     /* [1024] */
#define E16_B           ((E16Pair *)0x0604DACC)     /* [1024] */
#define E16_GOU         ((u16 *)0x0604EACC)         /* [81] Gouraud entries */
#define E16_JOB         ((u32 *)0x0604EB74)         /* [5] the jobs */
#define E16_TEX         (*(u16 *)0x0604EBB4)        /* the grid's texture (handle 0x257) */
#define E16_TB          ((u16 *)0x0604EBBC)         /* [6] the ring textures A: whole, then 5 strips */
#define E16_TC          ((u16 *)0x0604EBCC)         /* [6] and B */
#define E16_VEC0        ((s32 *)0x0604EBF0)
#define E16_VEC1        ((s32 *)0x0604EC10)
#define E16_OBJ_G       ((EfObj *)0x0604EC20)       /* the grid: 100 points, 81 quads */
#define E16_ATTR_R      ((EfAttr *)0x0604EC40)      /* [40] */
#define E16_OBJ_R       ((EfObj *)0x0604EE20)       /* the cone: 48 points, 40 quads */
#define E16_POLY_G      ((EfPoly *)0x0604EE40)      /* [81] */
#define E16_PTS_G       ((s32 (*)[3])0x0604F4A0)    /* [100] */
#define E16_POLY_R      ((EfPoly *)0x0604F950)      /* [40] */
#define E16_PTS_R       ((s32 (*)[3])0x0604FC70)    /* [48] */
#define E16_ATTR_G      ((EfAttr *)0x0604FEB0)      /* [81] */
#define E16_REC         (*(u8 **)0x06088468)        /* a record of 1ST's whose byte +34 the effect sets while it runs */

void e16_main(void);
void e16_cam(void);

#define E16_CL(e)       ((e) < 0 ? 0 : (e) > 31 ? 31 : (e))

/* the first ramp (CRAM 0x100, 128 colours): with a = 0 a blue-green-white gradient (the channels (3/4 of a clamped
 * ramp) with four white spikes at 80, 90, 100 and 110), sent to CRAM; else a grey index map (v << 8 | v, v = i or 1) */
ORIG(0x0604B0AC) void e16_pal1(s32 a)
{
    s32 i, g, b, d, c, r;
    u16 *p;
    if (a == 0) {
        p = E16_PAL1;
        for (i = 0; i <= 127; i++) {
            g = E16_CL((i - 32) / 2);
            b = i / 4 + i % 2 + 8;
            if (b > 31)
                b = 31;
            d = i % 32 - 16;
            if (d < 0)
                d = 16 - i % 32;
            if (d * 4 >= b)
                d = b / 4;
            if (i == 100)
                d = 31;
            if (i == 110)
                d = 31;
            if (i == 90)
                d = 31;
            if (i == 80)
                d = 31;
            r = (b * 3 / 4 & 31) << 10 | (g * 3 / 4 & 31) << 5 | (d * 3 / 4 & 31) | 0x8000;
            *p++ = r;
        }
        s1st_cram_queue((u32)E16_PAL1, 0x100, 0x80);
    } else {
        for (i = 0; i <= 127; i++) {
            c = i ? i : 1;
            E16_PAL1[i] = c << 8 | c;
        }
    }
}

/* the second ramp (CRAM 0x180): with a = 0 red from 96 up, green 2i - 192 and blue i - 64, each clamped to 0-31
 * (0x8000 alone = 0), sent to CRAM; else the empty entries filled with the index map (0x180 + i) */
ORIG(0x0604B220) void e16_pal2(s32 a)
{
    s32 i, r, g, b, c, k;
    if (a == 0) {
        for (i = 0; i <= 127; i++) {
            r = i > 96 ? i - 96 : 0;
            g = 2 * i - 192;
            g = g < 0 ? 0 : g;
            g = g > 31 ? 31 : g;
            k = i - 64;
            k = k > 31 ? 31 : k;
            b = k < 0 ? 0 : k;
            c = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            if (c == 0x8000)
                c = 0;
            E16_PAL2[i] = c;
        }
        s1st_cram_queue((u32)E16_PAL2, 0x180, 0x80);
    } else {
        for (i = 0; i <= 127; i++) {
            if (E16_PAL2[i] != 0)
                E16_PAL2[i] = (0x180 + i) << 8 | (0x180 + i);
        }
    }
}

/* the first flicker job's callback (rec, n): n = 0 clears the 1024-pair table A (the first pair's a random 0-15 x
 * 128) and sets B to {256 (0xFA on the last 64 pairs, 0xC8 on the first 32), 1024 (16 on the last 64)}; otherwise,
 * every fourth call, two flickers of 0xD80-0x1540 (x 64) in the pairs A[0x3C0 + ...] (a and b, two pairs each) */
ORIG(0x0604B2D8) void e16_job_a(u32 rec, s32 n)
{
    s32 i, k, n1, n2, n3, n4, n5, n6, c;
    if (n == 0) {
        for (i = 0; i <= 0x3FF; i++) {
            if (i == 0) {
                n1 = sgl_rand16();
                E16_A[i & 0x3FF].a = (n1 & 15) << 7;
            } else
                E16_A[i & 0x3FF].a = 0;
            E16_A[i & 0x3FF].b = 0;
        }
        for (i = 0; i <= 0x3FF; i++) {
            E16_B[i].a = 0x100;
            E16_B[i].b = 0x400;
            if (i > 0x3BF) {
                E16_B[i].a = 0xFA;
                E16_B[i].b = 16;
            }
            if (i <= 31)
                E16_B[i].a = 0xC8;
        }
    } else if ((n & 3) == 0) {
        for (c = 1; c <= 2; c++) {
            n1 = sgl_rand16();
            k = (n1 & 30) + 0x3C0;
            n2 = sgl_rand16();
            E16_A[k & 0x3FF].b = (n2 & 31) * 64 + 0xD80;
            n3 = sgl_rand16();
            E16_A[(k + 1) & 0x3FF].b = (n3 & 31) * 64 + 0xD80;
            n4 = sgl_rand16();
            k = (n4 & 30) + 0x3C0;
            n5 = sgl_rand16();
            E16_A[k & 0x3FF].a = (n5 & 31) * 64 + 0xD80;
            n6 = sgl_rand16();
            E16_A[(k + 1) & 0x3FF].a = (n6 & 31) * 64 + 0xD80;
        }
    }
}

/* the second flicker job's callback (rec, n): n = 0 sets the 100 pairs W1 to {255, 128} and W2 to {0, 0}; else every
 * 15th call one random W2 pair's speed b = 0xB40 + random 0-31 x 64 */
ORIG(0x0604B444) void e16_job_b(u32 rec, s32 n)
{
    s32 i, r1, r2;
    if (n == 0) {
        for (i = 0; i <= 99; i++) {
            E16_W1[i].a = 0xFF;
            E16_W1[i].b = 0x80;
        }
        for (i = 0; i <= 99; i++) {
            E16_W2[i].a = 0;
            E16_W2[i].b = 0;
        }
    } else if (n % 15 == 0) {
        r1 = sgl_rand16();
        r2 = sgl_rand16();
        E16_W2[r1 % 100].b = (r2 & 31) * 64 + 0xB40;
    }
}

/* the start (stub 0): the jobs (flicker 17 on texture 0x257's 80 x 30 and two 64 x 62 ring textures with five 12-row
 * strips each), the grid (10 x 10 points, 81 quads, 81 Gouraud entries), the cone (six rings of eight points, 40 quads
 * alternating the two ring textures), the first ramp, the frame tasks and a fade in from black (-128 over 30 frames) */
ORIG(0x0604B514) s32 e16_start(void)
{
    s32 i, j, k, c, r, a;
    s16 fade[3];
    EfPoly *pl;
    EfAttr *at;
    E16_JOB[0] = s1st_dsp_job_new(17, E16_JOB_PAR1, (u32)e16_job_b, 0);
    E16_TEX = 0x257;
    s1st_tex_set(E16_TEX, 80, 30, 2, 0, 16);
    F32(E16_JOB_A, 48) = s1st_tex_addr(E16_TEX);
    E16_JOB[1] = s1st_dsp_job_chain(34, E16_JOB_A, 0);
    E16_TB[0] = s1st_handle_alloc();
    s1st_tex_set(E16_TB[0], 64, 62, 2, 0, 16);
    E16_TC[0] = s1st_handle_alloc();
    s1st_tex_set(E16_TC[0], 64, 62, 2, 0, 16);
    F32(E16_JOB_B, 48) = s1st_tex_addr(E16_TB[0]);
    F32(E16_JOB_C, 48) = s1st_tex_addr(E16_TC[0]);
    E16_JOB[2] = s1st_dsp_job_new(17, E16_JOB_PAR2, (u32)e16_job_a, 1);
    E16_JOB[3] = s1st_dsp_job_chain(34, E16_JOB_B, 0);
    E16_JOB[4] = s1st_dsp_job_chain(34, E16_JOB_C, 0);
    for (k = 0; k <= 4; k++) {
        E16_TB[1 + k] = s1st_handle_alloc();
        ef_tex_part(E16_TB[1 + k], E16_TB[0], 12 * k, 12, 2);
    }
    for (k = 0; k <= 4; k++) {
        E16_TC[1 + k] = s1st_handle_alloc();
        ef_tex_part(E16_TC[1 + k], E16_TC[0], 12 * k, 12, 2);
    }
    for (k = 0; k <= 80; k++) {
        c = (s16)(10 * (k / 9) + k % 9);
        pl = &E16_POLY_G[k];
        pl->v[0] = c;
        pl->v[1] = c + 1;
        pl->v[2] = c + 11;
        pl->v[3] = c + 10;
    }
    E16_OBJ_G->pts = (u32)E16_PTS_G;
    E16_OBJ_G->npts = 100;
    E16_OBJ_G->polys = (u32)E16_POLY_G;
    E16_OBJ_G->npolys = 81;
    E16_OBJ_G->attrs = (u32)E16_ATTR_G;
    for (k = 0; k <= 80; k++)
        E16_GOU[k] = s1st_gou_new(0, 0, 0, 0);
    for (k = 0; k <= 80; k++) {
        at = &E16_ATTR_G[k];
        at->flag = 1;
        at->sort = 70;
        at->tex = E16_TEX;
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = E16_GOU[k];
        at->dir = 2;
    }
    for (j = 0; j <= 9; j++) {
        for (i = 0; i <= 9; i++) {
            E16_PTS_G[10 * j + i][0] = (i - 5) * 0x3C0000;
            E16_PTS_G[10 * j + i][2] = (j - 5) * 0x3C0000;
        }
    }
    e16_pal1(0);
    for (k = 0; k <= 39; k++) {
        c = (s16)(k / 8 * 8);
        a = (s16)(k % 8);
        pl = &E16_POLY_R[k];
        pl->v[3] = c + a;
        pl->v[2] = (a + 1) % 8 + c;
        pl->v[1] = (a + 1) % 8 + c + 8;
        pl->v[0] = a % 8 + c + 8;
    }
    E16_OBJ_R->pts = (u32)E16_PTS_R;
    E16_OBJ_R->npts = 48;
    E16_OBJ_R->polys = (u32)E16_POLY_R;
    E16_OBJ_R->npolys = 40;
    E16_OBJ_R->attrs = (u32)E16_ATTR_R;
    for (k = 0; k <= 39; k++) {
        at = &E16_ATTR_R[k];
        at->flag = 1;
        at->sort = 71;
        r = 5 - k / 8;
        if ((k & 1) == 0)
            at->tex = E16_TB[r];
        else
            at->tex = E16_TC[r];
        at->atr = 0x14A0;
        at->col = 0x4100;
        at->gou = E16_GOU[k / 8 * 16 + k % 8];
        at->dir = 2;
    }
    for (j = 0; j <= 5; j++) {
        a = 0;
        for (i = 0; i <= 7; i++, a += 0x2000) {
            E16_PTS_R[8 * j + i][1] = -j * 0x190000;
            E16_PTS_R[8 * j + i][0] = sgl_mulfx(sgl_cos((s16)a), 0xF0000);
            E16_PTS_R[8 * j + i][2] = sgl_mulfx(sgl_sin((s16)a), 0xF0000);
        }
    }
    e16_pal2(0);
    E16_VEC0[0] = 0;
    E16_VEC0[1] = 0;
    E16_VEC0[2] = 0;
    E16_VEC1[0] = 0;
    E16_VEC1[1] = 0;
    E16_VEC1[2] = 0x640000;
    F8(E16_REC, 34) = 1;
    s1st_task_add((u32)e16_cam, 0x100);
    s1st_task_add((u32)e16_main, 0x102);
    fade[0] = -128;
    fade[1] = 0;
    fade[2] = 30;
    s1st_fade(31, 1, fade);
    return 0;
}

/* the frame task (task 0x102): SGL's settings; the counter (to 3: the second ramp's index map and the first ramp's
 * index map); the grid's heights (the W2 pair's a x 128); each quad's four corners lit from the first ramp by the
 * heights there (a / 64 + 192 mod 128); the cone's rings (the heights the table's plus a sine of the pair's speed x
 * the ring's radius 0 or 20.0; x and z a circle turned by the angle, the radius growing 2.0 + 2 r (r + 10) and the
 * x radius 2.0 + 10.0 r) and the angle + 0xA8 */
ORIG(0x0604BA3C) void e16_main(void)
{
    s32 i, j, k, c, ri, x, z, ry, rr;
    u32 q0, q1, q2, q3;
    sgl_word428_lo(0x140);
    sgl_byte_FDAD_set(64);
    sgl_word416_f1(1);
    sgl_byte_ffdb8_set(-5, 3);
    sgl_word416_f2(3);
    if (E16_STAGE <= 2)
        E16_STAGE = E16_STAGE + 1;
    if (E16_STAGE == 3) {
        E16_STAGE = 4;
        e16_pal2(1);
        e16_pal1(1);
    }
    for (i = 0; i <= 99; i++)
        E16_PTS_G[i][1] = E16_W2[i].a * 0x80;
    for (k = 0; k <= 80; k++) {
        c = (s16)(10 * (k / 9) + k % 9);
        q3 = E16_PAL1[(((s16)(E16_W2[c + 11].a / 64)) + 0xC0) & 127];
        q2 = E16_PAL1[(((s16)(E16_W2[c + 1].a / 64)) + 0xC0) & 127];
        q1 = E16_PAL1[(((s16)(E16_W2[c].a / 64)) + 0xC0) & 127];
        q0 = E16_PAL1[(((s16)(E16_W2[c + 10].a / 64)) + 0xC0) & 127];
        s1st_gou_set(E16_GOU[k], q1, q2, q3, q0);
    }
    ry = 0;
    for (j = 0; j <= 5; j++) {
        x = 0x20000 + j * 0xA0000;
        z = 0;
        for (i = 0; i <= 7; i++, z += 0x2000) {
            ri = 8 * j + i;
            rr = j == 0 ? 0 : 0x140000;
            E16_PTS_R[ri][1] = E16_RING_Y[j] + sgl_mulfx(sgl_sin(E16_W2[ri].b), rr);
            E16_PTS_R[ri][0] = (s32)(((long long)sgl_cos((s16)(E16_ANG + z)) * x) >> 16);
            E16_PTS_R[ri][2] = sgl_mulfx(sgl_sin((s16)(E16_ANG + z)), (2 * j * (j + 10) + 2) << 16) + ry;
        }
        ry += 0x1E0000;
    }
    E16_ANG += 0xA8;
}

/* the camera task (task 0x100): look at the target, the view at the origin, the two objects drawn, the jobs' tick */
ORIG(0x0604BCD4) void e16_cam(void)
{
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_view(0, 1);
    sgl_cmd_queue_obj((u32)E16_OBJ_G);
    sgl_cmd_queue_obj((u32)E16_OBJ_R);
    s1st_15650();
    s1st_15650();
    s1st_dsp_tick(E16_JOB[0]);
}

/* (0x0604BD4C is ef_stub1) the end (stub 2): fade out to black, the Gouraud entries and textures given back, the
 * two flicker jobs and the two tasks removed */
ORIG(0x0604BD50) s32 e16_end(void)
{
    s16 fade[3];
    s16 k;
    s32 i;
    fade[0] = 0;
    fade[1] = 0;
    fade[2] = 0;
    s1st_fade(31, 1, fade);
    for (k = 0; k <= 80; k++)
        s1st_gou_free(E16_GOU[k]);
    s1st_tex_free(E16_TEX);
    for (i = 0; i <= 5; i++) {
        s1st_tex_free(E16_TB[i]);
        s1st_tex_free(E16_TC[i]);
    }
    s1st_dsp_job_kill(E16_JOB[0]);
    s1st_dsp_job_kill(E16_JOB[2]);
    s1st_task_remove((u32)e16_main);
    s1st_task_remove((u32)e16_cam);
    F8(E16_REC, 34) = 0;
    return 0;
}
