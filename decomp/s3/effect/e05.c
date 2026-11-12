/* The specials' effect type 17 (EFFECT.BIN block 5, 6 specials: ef_variant 3 Bloody Spin, Death Drive; 4 Soul Spark;
 * 5 Geo Spark; 6 Beast Bash; 7 Stardust; tools/decomp/effects.py, the library in lib_effect.c): sparks. No magic
 * circle: the start waits for the near side's hit (ef_hit_wait), zooms to 80 degrees and makes a 16 x 32 texture (DSP
 * job 34 from a 4 x 4 table of weights and the colours' brightness), 128 colours (CRAM 0x100, from the middle out:
 * violet-white, the second half by the variant: 3 red, 4 cyan, 5 white, 6 green, 7 yellow) and 64 quads of that
 * texture, each a spark: point 0 its head, moving by a speed kept in the quad's normal, 1-3 its tail (1 0.8 of the
 * way to the head, 2 half the way to 1, 3 0.8 of the way to 2, every frame; 1 born up to 4.0 off in x and y). New
 * sparks take the quads in turn, at a random heading and 10-20 a frame. By the variant:
 * - 3 (Bloody Spin, Death Drive): a red flash at the near side's hit (+0xF7); at every frame of its cast (+0xEE, its
 *   +0xF1 set then) 32 sparks burst from the target's centre every way (x cos a, y sin a, z cos 2a), slowing to 0.8
 *   and falling 0.5 more a frame.
 * - 7 (Stardust): 16 a frame from the near side's part 17 from its +0xEA on, flying every way as 3's (no fall: 0.6 a
 *   frame), until every second frame of its cast (+0xF1 = 2 then).
 * - 4, 5, 6 (Soul Spark, Geo Spark, Beast Bash; and the unused 1, 2): in the view from the near side to the target
 *   (ef_view(0, 1)), from the near side's hit (+0xF7: a cyan flash) a count runs (sound 0x263 once); 8 sparks a frame
 *   (1, 2: 32) at count / 32 of the way to the target, heading up in x-y (1, 2 any way) and back 9 a frame in z,
 *   slowing to 0.6 and stopped at the floor (4-6), until the effect ends. At the 32nd frame the target is hit (its
 *   +0xF1 = the near side's animation's hit count). Geo Spark's sparks are born at the near side and drawn at up to 8
 *   places, one started at every frame of the cast and flying to the target in 20 frames (+0xF1 = 1 on arrival).
 *   Beast Bash's are drawn 1.5 times wider and taller; its hit (+0xF1 = 1) throws the target up (10 a frame, falling
 *   0.8 more a frame; +0xF1 = 1 again when it lands) and turns it a quarter (easing back 1/32 a frame, put straight
 *   after 25 frames), and the start sets X014's camera speed to 0.5.
 * The end (stub 2) waits 20 frames (3) or 30 (6), then ef_end_fade2. */
#include "effect.h"

#define NO_BIT_TESTS    __attribute__((optimize("no-bit-tests")))   /* a chain of == lowered to a bit mask needs
                                                                 * libgcc's variable shift */

typedef struct {
    s32 geo_next;                   /* 0x0604C014: Geo Spark's next place (0-7) */
    s8 started;                     /* 0x0604C018: the start ran (once only) */
    s32 next;                       /* 0x0604C01C: the next spark (quad, 0-63) */
    u8 bash;                        /* 0x0604C020: Beast Bash's hit came (the throw and turn start) */
    s16 red[3];                     /* 0x0604C022: the flashes' colour offsets: 255, 0, 0 */
    s16 red_off[3];                 /* 0x0604C028: (0, 0, 0 over 60 frames) */
    s32 star_t;                     /* 0x0604C030: Stardust's cast frames, mod 2 */
    u8 star_on;                     /* 0x0604C034: Stardust's sparks coming */
    s32 t;                          /* 0x0604C038: the count from the hit (-1: none yet) */
    s16 cyan[3];                    /* 0x0604C03C: 128, 192, 192 */
    s16 cyan_off[3];                /* 0x0604C042 */
    u8 throw_on;                    /* 0x0604C048: the target in the air */
    s32 throw_v;                    /* 0x0604C04C: its speed in y (-10.0 at first, + 0.8 a frame) */
    s32 throw_y;                    /* 0x0604C050: its y (1.0 at first) */
    s16 turn;                       /* 0x0604C054: its turn added to its own y angle */
    s32 turn_n;                     /* 0x0604C058: frames left to put it straight (0, -1: none) */
} E05Vars;
#define E05V            ((E05Vars *)0x0604C014)

#define E05_JOB         0x0604BFC8                  /* the texture's DSP job record (34; +48 its VDP1 address) */
#define E05_K           ((s32 *)0x0604C004)         /* 4 weights (16.16): 0.2, 0.8, 1.0, 0.3 */
#define E05_PAL         ((u16 *)0x0604C54C)         /* the sparks' colours (CRAM 0x100) */
#define E05_GRID        ((s16 (*)[2])0x0604C64C)    /* 4 x 4: (1/8 less 0x7D0 a row) x the weights, in the first words */
#define E05_GEO         ((s32 *)0x0604C68C)         /* Geo Spark's 8 places: frames flown (-1: none) */
#define E05_NEAR_PT     ((s32 *)0x0604C6C0)         /* variant 1: the near side's point (not read) */
#define E05_FAR_PT      ((s32 *)0x0604C6E0)         /* and the far side's */
#define E05_OBJ         ((EfObj *)0x0604C6F0)       /* the sparks: 256 points, 64 quads */
#define E05_ATTR        ((EfAttr *)0x0604C710)      /* 64 */
#define E05_POLY        ((EfPoly *)0x0604CA10)      /* 64 (their normals: the sparks' speeds) */
#define E05_BRIGHT      ((u16 *)0x0604CF10)         /* per colour: i << 8 | i but for black, else 0 */
#define E05_TEX         (*(s16 *)0x0604D110)        /* the texture's handle */
#define E05_PTS         ((s32 (*)[3])0x0604D120)    /* 64 sparks x 4 points */

/* the sparks' colours: 128 to CRAM 0x100, from the middle out (k), k/2 (h) and green g (k/8, from k 48 6 + 3/2 of the
 * rest): the first half violet-white (h in red and blue), the second by the variant (1 the same; 2 and 6 h in green;
 * 3 h in red; 4 g in red; 5 h in all; others g in blue); which are bright: all but black */
ORIG(0x0604B0AC) NO_BIT_TESTS void e05_pal_init(void)
{
    s32 i, k, g, h, c;
    for (i = 0; i <= 127; i++) {
        k = i - 64 >= 0 ? i - 64 : 64 - i;
        if (k > 63)
            k = 63;
        g = (k > 47 ? (k - 48) * 3 / 2 + 6 : k / 8) & 31;
        h = k / 2 & 31;
        if (i <= 63)
            c = h << 10 | g << 5 | h;
        else
            switch (ef_variant) {
            case 1:
                c = h << 10 | g << 5 | h;
                break;
            case 2:
            case 6:
                c = g << 10 | h << 5 | g;
                break;
            case 3:
                c = g << 10 | g << 5 | h;
                break;
            case 4:
                c = h << 10 | h << 5 | g;
                break;
            case 5:
                c = h << 10 | h << 5 | h;
                break;
            default:
                c = g << 10 | h << 5 | h;
                break;
            }
        E05_PAL[i] = c | 0x8000;
        E05_BRIGHT[i] = E05_PAL[i] == 0x8000 ? 0 : i << 8 | i;
    }
    s1st_cram_queue((u32)E05_PAL, 0x100, 0x80);
}

/* the texture: the 4 x 4 weights, the colours, a 16 x 32 texture and its DSP job (ticked once) */
ORIG(0x0604B2FC) void e05_tex_init(void)
{
    s32 i, j, a;
    s16 h;
    for (i = 0, a = 0; i <= 3; i++, a += 0x7D0)
        for (j = 0; j <= 3; j++)
            E05_GRID[i * 4 + j][0] = sgl_mulfx(0x2000 - a, E05_K[j]);
    e05_pal_init();
    E05_TEX = h = ef_handle_new();
    F32(E05_JOB, 48) = s1st_tex_set(h, 16, 32, 2, 0, 16);
    s1st_dsp_tick(ef_dsp_new(34, E05_JOB, 0, 0));
}

/* the effect's start (stub 0; once): ef_hit_wait with X014's effect code, the texture; the 64 quads (4 points each,
 * their normals 0) and their attributes, the points out of sight (62.5 down, where they stay unmoved); the zoom to
 * 80 degrees; Beast Bash: X014's camera speed (0x0609D1B0) 0.5; Geo Spark's places off. -1 if it ran already */
ORIG(0x0604B3BC) s32 e05_start(void)
{
    s32 i, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    s32 (*p)[3];
    if (E05V->started)
        return -1;
    E05V->started = 1;
    ef_hit_wait(EF_CODE);
    e05_tex_init();
    for (i = 0, q = E05_POLY; i <= 63; i++, q++) {
        v = (s16)(4 * i);
        q->norm[0] = 0;
        q->norm[1] = 0;
        q->norm[2] = 0;
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 3;
        q->v[3] = v + 2;
    }
    o = E05_OBJ;
    o->pts = (u32)E05_PTS;
    o->npts = 256;
    o->polys = (u32)E05_POLY;
    o->npolys = 64;
    o->attrs = (u32)E05_ATTR;
    for (i = 0, t = E05_ATTR; i <= 63; i++, t++) {
        t->flag = 1;
        t->sort = 71;
        t->tex = E05_TEX;
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, p = E05_PTS; i <= 255; i++, p++) {
        (*p)[0] = 0;
        (*p)[1] = 0x3E80000;
        (*p)[2] = 0;
    }
    ef_zoom_to(80);                 /* (the original passes a second argument, 3, that ef_zoom_to doesn't read) */
    if (ef_variant == 6)
        F32(EF_VAR120, 0) = 0x8000;
    for (i = 0; i <= 7; i++)
        E05_GEO[i] = -1;
    return 0;
}

/* the frame task (the variants in the header): the camera's matrix; the view (ef_view(0, 1); 1: ef_view(2, 1) after
 * the near and far points into arrays nothing reads; 3 and 7 none); where and how many sparks start; the new ones
 * (their points, a random heading and speed), every spark moved and slowed; drawn (Geo Spark at each place flying,
 * Beast Bash scaled); Beast Bash's target thrown and turned */
ORIG(0x0604B504) NO_BIT_TESTS void e05_main_task(void)
{
    E05Vars *e = E05V;
    s32 pt[3];
    s32 d, n, v, x, y, z, i, j, k, a, s;
    s32 (*p)[3];
    EfPoly *q;
    u8 *m;
    d = 0x10000;
    n = 32;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    v = ef_variant;
    if (v == 1) {
        ef_near_point(E05_NEAR_PT);
        ef_far_point(E05_FAR_PT);
        d = ef_view(2, 1);
    } else if (v != 3 && v != 7)
        d = ef_view(0, 1);
    if (v == 3) {
        if (F8(EF_SIDE0, 0xF7)) {
            s1st_fade(95, 1, e->red);
            s1st_fade(95, 60, e->red_off);
        }
        x014_model_mid(EF_FAR, pt);
        x = pt[0];
        y = pt[1];
        z = pt[2];
        if (!F8(EF_SIDE0, 0xEE))
            n = 0;
        else
            F8(EF_SIDE0, 0xF1) = 1;
    } else if (v == 7) {
        x014_model_pt(EF_SIDE0, 17, pt);
        x = pt[0];
        y = pt[1];
        z = pt[2];
        m = EF_SIDE0;
        if (F8(m, 0xEA))
            e->star_on = 1;
        if (F8(m, 0xEE) && !(e->star_t = (e->star_t + 1) % 2)) {
            F8(m, 0xF1) = 2;
            e->star_on = 0;
        }
        n = e->star_on ? 16 : 0;
    } else {
        if (F8(EF_SIDE0, 0xF7)) {
            s1st_fade(95, 1, e->cyan);
            s1st_fade(95, 60, e->cyan_off);
            e->t = 0;
        }
        x = 0;
        y = 0;
        if (v == 5) {
            z = 0;
            if (F8(EF_SIDE0, 0xEE)) {
                k = e->geo_next;
                E05_GEO[k] = 0;
                e->geo_next = (k + 1) % 8;
            }
        } else
            z = e->t * d / 32;
        if (e->t < 0)
            n = 0;
        else {
            if (v == 4 || v == 5 || v == 6)
                n = 8;
            if (++e->t == 32) {
                if (v == 6) {
                    F8(EF_SIDE0, 0xF1) = 1;
                    e->bash = 1;
                } else
                    F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
            }
            ef_sound_once(0x263, 2);
        }
    }
    for (i = 0; i < n; i++) {
        k = e->next;
        e->next = (k + 1) % 64;
        p = &E05_PTS[4 * k];
        p[0][0] = x;
        p[0][1] = y;
        p[0][2] = z;
        p[1][0] = (sgl_rand16() - 0x8000) * 8 + x;
        p[1][1] = (sgl_rand16() - 0x8000) * 8 + y;
        p[1][2] = z;
        for (j = 2; j <= 3; j++) {
            p[j][0] = x;
            p[j][1] = y;
            p[j][2] = z;
        }
        q = &E05_POLY[k];
        a = (s16)sgl_rand16();
        s = (sgl_rand16() + 0x10000) * 10;
        if (v == 3 || v == 7) {
            q->norm[0] = sgl_mulfx(s, sgl_cos(a));
            q->norm[1] = sgl_mulfx(s, sgl_sin(a));
            q->norm[2] = sgl_mulfx(s, sgl_cos((s16)(a * 2)));
        } else {
            if ((v == 4 || v == 5 || v == 6) && a > 0)
                a = (s16)-a;
            q->norm[0] = sgl_mulfx(s, sgl_cos(a));
            q->norm[1] = sgl_mulfx(s, sgl_sin(a));
            q->norm[2] = -0x90000;
        }
    }
    for (i = 0, p = E05_PTS, q = E05_POLY; i <= 63; i++, p += 4, q++) {
        for (k = 3; k >= 1; k--)
            for (j = 0; j <= 2; j++) {
                x = sgl_mulfx(p[k - 1][j], k == 2 ? 0x8000 : 0xCCCC);
                p[k][j] = x + sgl_mulfx(p[k][j], k == 2 ? 0x8000 : 0x3333);
            }
        if (p[0][1] < 0x3E80000) {
            p[0][0] += q->norm[0];
            y = p[0][1] + q->norm[1];
            p[0][1] = y;
            if ((v == 4 || v == 5 || v == 6) && y >= 0)
                p[0][1] = 0;
            p[0][2] += q->norm[2];
        }
        if (v == 3) {
            q->norm[0] = sgl_mulfx(q->norm[0], 0xCCCC);
            q->norm[1] = sgl_mulfx(q->norm[1], 0xCCCC) + 0x8000;
            q->norm[2] = sgl_mulfx(q->norm[2], 0xCCCC);
        } else
            for (j = 0; j <= 2; j++)
                q->norm[j] = sgl_mulfx(q->norm[j], 0x9999);
    }
    if (v == 5) {
        for (i = 0; i <= 7; i++) {
            if (E05_GEO[i] == -1)
                continue;
            E05_GEO[i]++;
            s1st_15620();
            sgl_translate(0, 0, E05_GEO[i] * d / 20);
            sgl_cmd_queue_obj((u32)E05_OBJ);
            s1st_15650();
            if (E05_GEO[i] == 20) {
                E05_GEO[i] = -1;
                F8(EF_SIDE0, 0xF1) = 1;
            }
        }
    } else {
        if (v == 6)
            sgl_matrix_scale(0x18000, 0x18000, 0x10000);
        sgl_cmd_queue_obj((u32)E05_OBJ);
    }
    s1st_15650();
    if (v != 3 && v != 7)
        s1st_15650();
    if (v != 6)
        return;
    if (e->bash)
        e->throw_on = 1;
    if (e->throw_on) {
        e->throw_y += e->throw_v;
        if (e->throw_y >= 0) {
            e->throw_y = 0;
            F8(EF_SIDE0, 0xF1) = 1;
            e->throw_on = 0;
        } else
            e->throw_v += 0xCCCC;
        m = EF_FAR;
        x014_model_pos(m, F32(m, 32), e->throw_y, F32(m, 40));
    }
    if (e->bash) {
        e->bash = 0;
        e->turn -= 0x4000;
        e->turn_n = 25;
    }
    m = EF_FAR;
    x014_model_turn(m, 0, (s16)(F16(m, 58) + e->turn), 0);
    e->turn = e->turn * 31 / 32;
    if (e->turn_n > 0 && !--e->turn_n) {
        e->turn_n = -1;
        e->turn = 0;
        x014_model_turn(EF_FAR, 0, 0, 0);
    }
}

/* the end (stub 2): Bloody Spin 20 frames, Beast Bash 30, then ef_end_fade2; 0 */
ORIG(0x0604BE1C) s32 e05_end(void)
{
    if (ef_variant == 3)
        s1st_frame_wait(20);
    if (ef_variant == 6)
        s1st_frame_wait(30);
    ef_end_fade2();
    return 0;
}
