/* The specials' effect type 18 (EFFECT.BIN block 36, 4 specials, all variant 0, so ef_variant 1: Ice Breaker, Ice
 * Arrow, Breath Geyser, Frost Blade; no spell uses the block; tools/decomp/effects.py, the library in lib_effect.c and
 * lib_fx.c): block 28's Freeze (e28.c) cut down to falling ice shards. No magic circle: the start waits for the near
 * side's hit (ef_hit_wait) and makes block 28's textures A and B (64 x 60, their DSP jobs, the sparks' and the
 * ripple's jobs, four strips of each), the ice colours (CRAM 0x180), the zoom to 60 degrees, the stage's light halved
 * (ef_light_set 0.5 each), twelve shards (an 8 x 8 texture, kites on texture B's strips, frost colours at CRAM 0x100)
 * and the floor (16 x 16 points at random heights, 225 squares of texture B, order 127); no glow, no sound at the
 * start. The frame task:
 * - Block 28's stages are kept but stay at 0: they wait for the circle to be complete (ef_circle_t > 15), which this
 *   block never starts. So every frame the sparks' DSP job is ticked and the ice colours cycle; the floor's freeze
 *   (stage 2: its squares to texture A and order 70, its heights from the ripple job's table), texture A's job (stage 1)
 *   and the frost line over the far side's model (stages 2, 3) are not reached by any special.
 * - The floor drawn every frame on the view from the target to the near side, half way along, 150 + the distance wide.
 * - Every 50 frames a camera choice 0-4, a random one other than the last: only e36_cam_view reads it, and nothing
 *   calls that (nor e36_fit_dist, e36_cam_toward): the camera is X014's own.
 * - (ef_variant 1, every special) the near side's hits: with at most 2 in its animation, the first hit event (+0xEE)
 *   moves the view's centre (ef_centre) to the near side's point (ef_near_point), starts the shards' fall and their
 *   shrink (15 frames, 1.0 to 0.1); when the shrink is over the hits land (+0xF1 = the animation's hit count, every
 *   frame from then). With more than 2: every hit event the same, the shrink set to 4 (0.34; it does not count down
 *   on this path), and +0xF1 = 1 whenever the near side's +0xF7 is set.
 * - From the near side's cast moment (+0xEA): sound 0x21B (once) and ten shards drawn on the view from the near side
 *   to the target (ef_view(2, 1)) moved back by the distance: 2.0 apart in x from -10.0, 60.0 apart along the view and
 *   35.0 a frame on once falling (wrapping at 4 x the distance), turned (x -90 degrees, y and z turning by 7.7 and 4.2
 *   degrees a frame, i x 0.1 apart), 5 x 20 x 5 (x and y times the shrink).
 * ef_variant other than 1 (no special) skips the hits: the shards never fall nor shrink.
 * (OPT_EXTENDED_SPELLS, FX4 A, round 100) A spell that plays this block (anim_spell 0x80 | 18, x013_fx_code: the word
 * 0x8012 with the variant 1 + the animation level, so ef_variant 2-5) has no attack animation: its cast animation has no
 * cast moment (+0xEA, event 4) and no hit counting (the hit task sets +0xEA before the frame task could read it), so the
 * hit and the cast come from the block (e36_spell_step: the shards drawn from the first frame, 30 frames on the fall and
 * shrink start, 14 frames later the hits land: x014_effect_done, which x014_hit waits for). The spell's own hit follows.
 * Stub 1 is the library's ef_stub1, stub 2 (the end) lib_fx.c's fx_end_wait15. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604CA00: the start ran (once only) */
    s32 state;                      /* 0x0604CA04: block 28's stages (stays 0: no circle) */
    u8 shown;                       /* 0x0604CA08: stage 1 has run 12 frames */
    u8 frozen;                      /* 0x0604CA09: the floor is frozen through */
    s32 shown_t;                    /* 0x0604CA0C: frames in stage 1 */
    s32 cycle_t;                    /* 0x0604CA10: the ice colours' cycle */
    s32 floor_t;                    /* 0x0604CA14: the floor's freeze */
    s32 cam_t;                      /* 0x0604CA18: frames (a camera choice every 50) */
    u8 cast;                        /* 0x0604CA1C: the near side's cast moment seen (the shards drawn) */
    s32 shard_t;                    /* 0x0604CA20: the shards' turn */
    s32 fall;                       /* 0x0604CA24: their fall (35.0 a frame) */
    s32 falling;                    /* 0x0604CA28: the fall has started */
    s32 grow;                       /* 0x0604CA2C: x 1.1 + 1.0 a frame (nothing reads it) */
    s32 hits;                       /* 0x0604CA30: the hit events seen */
    s32 shrink;                     /* 0x0604CA34: the shards' shrink (-1 at first: none) */
    s32 frost_t;                    /* 0x0604CA38: the frost line's rise */
    s32 unused;                     /* 0x0604CA3C */
    s32 cam;                        /* 0x0604CA40: the camera choice (0-4) */
} E36Vars;
#define E36V            ((E36Vars *)0x0604CA00)

#define E36_ICE_POS     (*(s32 *)0x0604C934)        /* fx_pal_ice's cycle position */
#define E36_JOB_SPARK   0x0604C938                  /* DSP job records: the sparks' (17; fx_dsp_spark) */
#define E36_JOB_B       0x0604C960                  /* texture B's (34; +48 its VDP1 address) */
#define E36_JOB_A       0x0604C99C                  /* texture A's (34) */
#define E36_JOB_DROPS   0x0604C9D8                  /* the floor's ripple (17; fx_dsp_drops, 16 x 16) */
#define E36_FROST_Y     (*(s32 *)0x0604F134)        /* fx_obj_frost's frost line */
#define E36_DROPS       ((s16 (*)[2])0x0604F17C)    /* the ripple job's table: the floor's heights */
#define E36_GOU         ((u16 *)0x0604F97C)         /* the floor's Gouraud entries (never set: 0) */
#define E36_FLOOR_OBJ   ((EfObj *)0x0604FB80)
#define E36_SHARD_PTS   ((s32 (*)[3])0x0604FBA0)    /* 12 shards x 4 points */
#define E36_TEX_A       ((u16 *)0x0604FDE0)         /* texture A (64 x 60) and its four strips */
#define E36_SHARD_TEX   (*(s32 *)0x0604FDEC)        /* the shards' 8 x 8 texture */
#define E36_SHARD_OBJ   ((EfObj *)0x0604FDF0)
#define E36_SHARD_POLY  ((EfPoly *)0x0604FE10)
#define E36_FLOOR_POLY  ((EfPoly *)0x0604FF00)
#define E36_TEX_B       ((u16 *)0x060512A0)         /* texture B (64 x 60) and its four strips (the shards') */
#define E36_DSP         ((s16 *)0x060512B0)         /* texture A's job and the sparks' */
#define E36_SHARD_ATTR  ((EfAttr *)0x060512C0)
#define E36_FLOOR_PTS   ((s32 (*)[3])0x06051350)    /* 16 x 16 */
#define E36_FLOOR_ATTR  ((EfAttr *)0x06051F50)      /* 225 */
/* e36_cam_view's (unused) */
#define E36_PITCH       (*(s16 *)0x060529E0)        /* the fit's angles */
#define E36_YAW         (*(s16 *)0x060529E2)
#define E36_RAD         ((s32 *)0x060529E4)         /* the two sides' +0x84 (their fit radii) */
#define E36_NEAR        ((s32 *)0x060529F0)         /* the near side's position (its +120 added in y) */
#define E36_FAR         ((s32 *)0x06052A00)         /* the far side's */
#define E36_MID         ((s32 *)0x06052A10)         /* half way between them */

/* x / 10 as SHC divides by a constant (a multiply-high: GCC would call libgcc) */
#define E36_DIV10(x)    (((s32)(((long long)(x) * (s32)0x66666667) >> 32) >> 2) - ((x) >> 31))

/* the shards' set-up (block 28's): the frost colours, an 8 x 8 texture ((16 - row - column) x 3/2), twelve shards of
 * four points (a kite round a random point within 20 x 10 x 20) with texture B's strips. The original raises the
 * kite's last point by 1.0 only if a stack word it never sets is not 0: in the game that word is always 16 (the
 * start's r14, which the library's ef_ramp_mix saved there under ef_light_set just before), so here always (test
 * with funcdiff --stack-fill) */
ORIG(0x0604B398) void e36_shards_init(void)
{
    s8 tex[64];
    s32 i, j, h, x, y, z;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    s32 (*p)[3];
    fx_pal_frost();
    for (i = 0; i <= 7; i++)
        for (j = 0; j <= 7; j++)
            tex[i * 8 + j] = (16 - (i + j)) * 3 / 2;
    h = ef_handle_new();
    E36_SHARD_TEX = h;
    s1st_tex_set(h, 8, 8, 2, (u32)tex, 16);
    for (i = 0, q = E36_SHARD_POLY; i <= 11; i++, q++) {
        q->v[0] = 4 * i;
        q->v[1] = 4 * i + 1;
        q->v[2] = 4 * i + 3;
        q->v[3] = 4 * i + 2;
    }
    o = E36_SHARD_OBJ;
    o->pts = (u32)E36_SHARD_PTS;
    o->npts = 48;
    o->polys = (u32)E36_SHARD_POLY;
    o->npolys = 12;
    o->attrs = (u32)E36_SHARD_ATTR;
    for (i = 0, t = E36_SHARD_ATTR; i <= 11; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = E36_TEX_B[1 + i % 4];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, p = E36_SHARD_PTS; i <= 11; i++, p += 4) {
        x = (sgl_rand16() - 0x8000) * 20;
        y = (sgl_rand16() - 0x8000) * 10;
        z = (sgl_rand16() - 0x8000) * 20;
        p[0][0] = x;
        p[0][1] = y;
        p[0][2] = z;
        p[1][0] = x - 0x10000;
        p[1][1] = y + 0x8000;
        p[1][2] = z;
        p[2][0] = x + 0x10000;
        p[2][1] = y + 0x8000;
        p[2][2] = z;
        p[3][0] = x;
        p[3][1] = y + 0x10000;          /* (the original: y, then this if its unset stack word is not 0) */
        p[3][2] = z + 0x10000;
    }
}

/* the floor's set-up (block 28's): 16 x 16 points 1/15 apart (heights random, -10..15) and 225 squares between them,
 * texture B at order 127 */
ORIG(0x0604B848) void e36_floor_init(void)
{
    s32 i, j, k, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    for (i = 0, q = E36_FLOOR_POLY; i <= 0xE0; i++, q++) {
        v = (s16)(i / 15 * 16 + i % 15);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 17;
        q->v[3] = v + 16;
    }
    o = E36_FLOOR_OBJ;
    o->pts = (u32)E36_FLOOR_PTS;
    o->npts = 0x100;
    o->polys = (u32)E36_FLOOR_POLY;
    o->npolys = 0xE1;
    o->attrs = (u32)E36_FLOOR_ATTR;
    for (i = 0, t = E36_FLOOR_ATTR; i <= 0xE0; i++, t++) {
        t->flag = 1;
        t->sort = 127;
        t->tex = E36_TEX_B[0];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = E36_GOU[i];
        t->dir = 2;
    }
    for (j = 0; j <= 15; j++)
        for (k = 0; k <= 15; k++) {
            E36_FLOOR_PTS[j * 16 + k][0] = (k - 7) * 0x1111;
            E36_FLOOR_PTS[j * 16 + k][2] = (j - 7) * 0x1111;
            E36_FLOOR_PTS[j * 16 + k][1] = sgl_rand16() * 25 - 0xA0000;
        }
}

ORIG(0x0604B9A8) void e36_floor_setup(void)
{
    e36_floor_init();
}

/* the floor drawn: on the view from the target to the near side, half its distance on, 150 + that wide (block 28's
 * without its variant test) */
ORIG(0x0604B9BC) void e36_floor_draw(void)
{
    s32 h = ef_view(1, 1);
    sgl_translate(0, 0, h / 2);
    sgl_matrix_scale(h + 0x960000, 0x10000, h + 0x960000);
    sgl_cmd_queue_obj((u32)E36_FLOOR_OBJ);
    s1st_15650();
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code, textures A and B (64 x
 * 60) and their DSP jobs, the sparks' and the ripple's jobs, four strips of each texture (16 rows; the last 12), the
 * ice colours, the zoom to 60 degrees, the light halved, the shards, the floor. -1 if it ran already */
ORIG(0x0604BA20) s32 e36_start(void)
{
    s32 i;
    if (E36V->started)
        return -1;
    E36V->started = 1;
    ef_hit_wait(EF_CODE);
    E36_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E36_TEX_A[0], 64, 60, 2, 0, 16);
    F32(E36_JOB_A, 48) = s1st_tex_addr(E36_TEX_A[0]);
    E36_DSP[0] = ef_dsp_new(34, E36_JOB_A, 0, 0);
    E36_DSP[1] = ef_dsp_new(17, E36_JOB_SPARK, (u32)fx_dsp_spark, 0);
    E36_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E36_TEX_B[0], 64, 60, 2, 0, 16);
    F32(E36_JOB_B, 48) = s1st_tex_addr(E36_TEX_B[0]);
    s1st_dsp_job_chain(34, E36_JOB_B, 0);
    ef_dsp_new(17, E36_JOB_DROPS, (u32)fx_dsp_drops, 1);
    for (i = 0; i <= 3; i++) {
        E36_TEX_B[1 + i] = ef_handle_new();
        ef_tex_part(E36_TEX_B[1 + i], E36_TEX_B[0], i * 16, i == 3 ? 12 : 16, 2);
    }
    for (i = 0; i <= 3; i++) {
        E36_TEX_A[1 + i] = ef_handle_new();
        ef_tex_part(E36_TEX_A[1 + i], E36_TEX_A[0], i * 16, i == 3 ? 12 : 16, 2);
    }
    fx_pal_ice(0);
    ef_zoom_to(60);
    ef_light_set(0x8000, 0x8000, 0x8000);
    e36_shards_init();
    e36_floor_setup();
    return 0;
}

/* the frame task (ef_begin adds it): block 28's stages (circle complete -> 1: the sparks' job, after 12 frames texture
 * A's job once -> 2: the floor freezes from the far corner -> 3; till 3 the ice colours cycle), the camera choice, the
 * floor, the near side's hits, the shards, in stages 2 and 3 the frost line over the far side's model (the file's
 * header) */
#if OPT_EXTENDED_SPELLS
void e36_spell_step(E36Vars *e);
#endif

ORIG(0x0604BBF8) void e36_main_task(void)
{
    E36Vars *e = E36V;
    s32 i, j, k, h, b, x, r;
    u32 z, m4;
    u8 *m;
    switch (e->state) {
    case 0:
        if (ef_circle_t > 15)
            e->state = 1;
        break;
    case 1:
        if (e->shown) {
            s1st_dsp_tick(E36_DSP[0]);
            e->state = 2;
        }
        break;
    case 2:
        if (e->frozen)
            e->state = 3;
        break;
    }
    if (e->state != 3) {
        if (e->state == 1)
            e->shown_t++;
        if (e->shown_t > 12)
            e->shown = 1;
        s1st_dsp_tick(E36_DSP[1]);
    }
    if (e->state != 3) {
        E36_ICE_POS = e->cycle_t << 2;
        fx_pal_ice(1);
        e->cycle_t++;
    }
    if (e->state == 2) {
        for (j = 0; j <= 14; j++)
            for (k = 0; k <= 14; k++) {
                if (j + k > 90 - e->floor_t)
                    E36_FLOOR_ATTR[j * 15 + k].tex = E36_TEX_A[0];
                else if (j + k > 30 - e->floor_t / 2)
                    E36_FLOOR_ATTR[j * 15 + k].sort = 70;
            }
        for (j = 0; j <= 15; j++)
            for (k = 0; k <= 15; k++)
                if (j + k < 90 - e->floor_t)
                    E36_FLOOR_PTS[j * 16 + k][1] = E36_DROPS[j * 16 + k][0] * -0x800 - 0x50000;
        if ((e->floor_t - 30) / 2 > 30)
            e->frozen = 1;
        e->floor_t++;
    }
    if (e->cam_t % 50 == 0) {
        do
            r = sgl_rand16() % 5;
        while (r == e->cam);
        e->cam = r;
    }
    e->cam_t++;
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    e36_floor_draw();
    h = ef_view(2, 1);
    if (ef_variant == 1) {
        if (x014_hit_count(EF_SIDE0, EF_ANIM0) > 2) {
            if (F8(EF_SIDE0, 0xEE)) {
                e->hits++;
                e->shrink = 4;
                e->falling = 1;
                ef_near_point(ef_centre);
            }
            m = EF_SIDE0;
            if (F8(m, 0xF7))
                F8(m, 0xF1) = 1;
        } else {
            if (F8(EF_SIDE0, 0xEE) && ++e->hits == 1) {
                e->shrink = 15;
                e->falling = 1;
                ef_near_point(ef_centre);
            }
            if (!e->shrink)
                F8(EF_SIDE0, 0xF1) = x014_hit_count(EF_SIDE0, EF_ANIM0);
            if (e->shrink)
                e->shrink--;
        }
    }
#if OPT_EXTENDED_SPELLS
    if (ef_variant > 1)
        e36_spell_step(e);
#endif
    if (!e->shard_t)
        e->grow = 0;
    if (F8(EF_SIDE0, 0xEA)) {
        e->cast = 1;
        ef_sound_once(0x21B, 2);
    }
    e->grow = sgl_mulfx(e->grow, 0x11999) + 0x10000;
    sgl_translate(0, 0, -h);
    s1st_15620();
    for (i = 0, b = 0, x = 0; i <= 9; i++, b += 0x3C0000, x += 0x20000) {
        s1st_155F0();
        z = b + e->fall * 0x230000;
        m4 = h * 4;
        z -= s1st_udiv(z, m4) * m4;
        sgl_translate(x - 0xA0000, 0, z);
        if (e->shrink >= 0) {
            r = e->shrink * 0xF5C + 0x1999;
            sgl_matrix_scale(r, r, 0x10000);
        }
        sgl_rot_x(-0x4000);
        sgl_rot_y((s16)(e->shard_t * 0x578 + E36_DIV10(x)));
        sgl_rot_z((s16)(e->shard_t * 0x300 + E36_DIV10(i << 16)));
        sgl_matrix_scale(0x50000, 0x140000, 0x50000);
        if (e->cast)
            sgl_cmd_queue_obj((u32)E36_SHARD_OBJ);
    }
    s1st_15650();
    e->shard_t++;
    if (e->falling)
        e->fall++;
    s1st_15650();
    s1st_15650();
    if (e->state == 2 || e->state == 3) {
        s1st_15676();
        E36_FROST_Y = e->frost_t * -0x8000;
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
            fx_tree_frost((u8 *)F32(EF_FAR, 16));
        s1st_15650();
        e->frost_t++;
    }
}

/* (not called in block 36) the camera distance that keeps a sphere in view: the point pt (radius r) through the
 * matrix turned by -pitch, -yaw about the point at; the most of d, its depth + r + zoom / 8, and for each side it
 * reaches over (x: +-0x9600, y: +-0x4000 over (zoom / 16 x its offset / 16)) less its depth */
ORIG(0x0604C200) s32 e36_fit_dist(s32 *pt, s32 r, s32 *at, s32 d, s32 pitch, s32 yaw)
{
    s32 v[3], t, z = VIEW_ZOOM;
    s1st_15676();
    sgl_translate(0, 0, 0);
    sgl_rot_x((s16)-(s16)pitch);
    sgl_rot_y((s16)-(s16)yaw);
    sgl_translate(-at[0], -at[1], -at[2]);
    sgl_transform_point(pt[0], pt[1], pt[2], v);
    s1st_15650();
    t = r + (z / 8 - v[2]);
    if (d < t)
        d = t;
    t = v[0] + r;
    if (t > 0) {
        t = sgl_div16(0x9600, sgl_mulfx(z / 16, t / 16)) - v[2];
        if (d < t)
            d = t;
    }
    t = v[0] - r;
    if (t < 0) {
        t = sgl_div16(-0x9600, sgl_mulfx(z / 16, t / 16)) - v[2];
        if (d < t)
            d = t;
    }
    t = v[1] + r;
    if (t > 0) {
        t = sgl_div16(0x4000, sgl_mulfx(z / 16, t / 16)) - v[2];
        if (d < t)
            d = t;
    }
    t = v[1] - r;
    if (t < 0) {
        t = sgl_div16(-0x4000, sgl_mulfx(z / 16, t / 16)) - v[2];
        if (d < t)
            d = t;
    }
    return d;
}

/* (not called in block 36) the camera and its target moved t (16.16) of the way to the fitted ones */
ORIG(0x0604C3CC) void e36_cam_toward(s32 t)
{
    s32 *c, *f, a, i;
    for (i = 0, c = (s32 *)CAM_POS, f = EF_FIT_POS; i <= 2; i++) {
        a = sgl_mulfx(t, f[i]);
        c[i] = a + sgl_mulfx(c[i], 0x10000 - t);
    }
    for (i = 0, c = (s32 *)CAM_TARGET, f = EF_FIT_TGT; i <= 2; i++) {
        a = sgl_mulfx(t, f[i]);
        c[i] = a + sgl_mulfx(c[i], 0x10000 - t);
    }
}

/* (e36_cam_view's) the point half way between the two sides, the heading and pitch from the far side to the near */
ORIG(0x0604C4A4) void e36_cam_mid(void)
{
    E36_MID[0] = (E36_NEAR[0] + E36_FAR[0]) / 2;
    E36_MID[1] = (E36_NEAR[1] + E36_FAR[1]) / 2;
    E36_MID[2] = (E36_NEAR[2] + E36_FAR[2]) / 2;
    E36_YAW = ef_angle_xz(E36_FAR, E36_NEAR);
    E36_PITCH = ef_angle_y(E36_FAR, E36_NEAR);
}

#if OPT_EXTENDED_SPELLS
/* (OPT_EXTENDED_SPELLS, FX4 A) a spell's cast of this block, once a frame from the main task: the first frame the shards are
 * drawn and the sound plays (a special's cast moment, +0xEA), 30 frames on the near side's point becomes the centre and the
 * shards start to fall and shrink (a special's first hit event, +0xEE), and when the shrink is down 14 frames later the hits
 * land (x014_effect_done: x014_hit waits for it up to 449 frames, then takes the HP). The frame count is E36Vars.unused. In the
 * slot of e36_cam_view (never called: the camera is X014's own), which the build without the switch keeps */
ORIG(0x0604C528) void e36_spell_step(E36Vars *e)
{
    s32 t = e->unused++;
    if (t == 0) {
        e->cast = 1;
        ef_sound_once(0x21B, 2);
    }
    if (t == 30) {
        e->hits = 1;
        e->shrink = 15;
        e->falling = 1;
        ef_near_point(ef_centre);
    }
    if (e->shrink > 0) {
        e->shrink--;
        if (e->shrink == 0)
            x014_effect_done();
    }
}
#else
/* (not called in block 36) the camera by the frame task's choice: both sides fitted (the far side only with 2 and
 * 3), at their heading and pitch from the far side to the near with 0 the heading 30 degrees on and the pitch made
 * steeper (atan2(1 / cos 30, sin pitch)), 1 the heading 30 degrees back, 3 the pitch 15 degrees, 4 the heading 70
 * degrees on and the pitch -75; eased by 0.15 down to a quarter of the zoom, 28.0 a frame */
ORIG(0x0604C528) void e36_cam_view(void)
{
    s32 zoom = VIEW_ZOOM, s, c;
    u8 *m;
    F8(EF_SCENE, 28) = 1;
    x014_fit_clear();
    m = EF_SIDE0;
    if (m) {
        E36_NEAR[0] = F32(m, 32);
        E36_NEAR[1] = F32(m, 36) + F32(m, 120);
        E36_NEAR[2] = F32(m, 40);
        E36_RAD[0] = F32(m, 0x84);
    } else {
        E36_NEAR[0] = E36_NEAR[1] = E36_NEAR[2] = 0;
        E36_RAD[0] = 0;
    }
    m = EF_SIDE1;
    if (m) {
        E36_FAR[0] = F32(m, 32);
        E36_FAR[1] = F32(m, 36) + F32(m, 120);
        E36_FAR[2] = F32(m, 40);
        E36_RAD[1] = F32(m, 0x84);
    } else {
        E36_FAR[0] = E36_FAR[1] = E36_FAR[2] = 0;
        E36_RAD[1] = 0;
    }
    switch (E36V->cam) {
    case 0:
        e36_cam_mid();
        E36_YAW += 0x1555;
        s = sgl_sin(E36_PITCH);
        c = sgl_cos(0x1555);
        E36_PITCH = sgl_atan2(sgl_div16(c, 0x10000), s);
        x014_fit_add(E36_NEAR, E36_RAD[0]);
        x014_fit_add(E36_FAR, E36_RAD[1]);
        break;
    case 1:
        e36_cam_mid();
        E36_YAW -= 0x1555;
        x014_fit_add(E36_NEAR, E36_RAD[0]);
        x014_fit_add(E36_FAR, E36_RAD[1]);
        break;
    case 2:
    case 3:
        e36_cam_mid();
        x014_fit_add(E36_FAR, E36_RAD[1]);
        if (E36V->cam == 3)
            E36_PITCH = 0xAAA;
        break;
    case 4:
        e36_cam_mid();
        E36_YAW += 0x31C7;
        E36_PITCH = -0x3555;
        x014_fit_add(E36_NEAR, E36_RAD[0]);
        x014_fit_add(E36_FAR, E36_RAD[1]);
        break;
    default:
        return;
    }
    x014_fit_angles(E36_PITCH, E36_YAW);
    x014_cam_fit(0);
    ef_cam_ease(0x2666, zoom / 4, 0x1C0000);
}
#endif
