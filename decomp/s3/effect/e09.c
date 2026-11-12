/* Bubble Breath (0x38) and Black Breath (0x39), the Dark Kraken's breaths (EFFECT.BIN block 9; tools/decomp/effects.py,
 * the library in lib_effect.c and lib_fx.c; no special uses the block, and it never reads ef_variant): block 28's Freeze
 * (e28.c) and block 36's ice shards (e36.c) cut down to a stream of bubbles. No magic circle: the start waits for the
 * near side's hit (ef_hit_wait) and sets up what block 36 does (textures A and B of 64 x 60 with their DSP jobs and
 * strips, the sparks' and the ripple's jobs, the ice colours at CRAM 0x180, the zoom to 60 degrees, the stage's light
 * halved, twelve ice shards with the frost colours at CRAM 0x100) but only the bubbles are ever drawn: the shards,
 * the textures and the colour cycle are never shown. The bubbles are 128 squares (2 x 2 points, order 70, the
 * sprite texture X014 keeps in its variable 111) scaled by 2.0. The frame task:
 * - the camera: fitted round both sides and the near side's camera point 2, pitch -20 degrees, the heading taken from
 *   the camera once and turning 1.4 degrees a frame (-0x100) once the zoom is done, eased 0.15 (0.3 during the zoom);
 *   sound 0x278 every 10 frames (0x265 once at the start).
 * - every time the scene's +48 counter steps up the far side's model data is moved out (ef_far_away; the end gives
 *   it back) and the counter and the number of moves are shown on the debug text layer.
 * - block 28's stages without the circle: 0 -> 1 at once; after 12 frames in 1 the sparks' DSP job is ticked once
 *   and the stage is 2; the floor's freeze that would end it (stage 3) is not in this block, so it stays 2, with the
 *   sparks' job ticked and the ice colours cycling every frame.
 * - the bubbles (the view from the near side to the target, ef_view(2, 1), h its length): four new ones a frame in free
 *   places (z = 0 is free; a new one starts at 1.0 on the view); each live one drifts by a random step in x and y
 *   (+-1.5, 3 x (rand - 0.5)) and moves on 2.0 + a random 0-2.0 along the view, and when it passes 1.5 h it is reset
 *   to the origin (and drawn there that frame); each drawn at its place.
 * - the light: red and green 0.6, blue 1.2 + 0.4 sin in a 16-frame turn.
 * The end (stub 2): the far side's model data back if it is shown, a blue fade (mode 29, 1 frame), ef_end_fade2; 0.
 * Stub 1 is the library's ef_stub1. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604C24C: the start ran (once only) */
    s32 state;                      /* 0x0604C250: block 28's stages (0-2) */
    u8 shown;                       /* 0x0604C254: the stage has been 1 for 12 frames */
    u8 frozen;                      /* 0x0604C255: (block 28's floor is frozen; never set here) */
    s32 fit_t;                      /* 0x0604C258: the main task's frames (counted, not read) */
    s16 yaw;                        /* 0x0604C25C: the fit's heading (the camera's at first, then turning) */
    s8 yaw_set;                     /* 0x0604C25E */
    s32 stores;                     /* 0x0604C260: times the far side's model data was moved out */
    s32 shown_t;                    /* 0x0604C264: frames in stage 1 */
    s32 cycle_t;                    /* 0x0604C268: the ice colours' cycle */
    s32 frames;                     /* 0x0604C26C: the bubbles' frames (the table is cleared on the first) */
    s32 light_t;                    /* 0x0604C270: the light's sway */
} E09Vars;
#define E09V            ((E09Vars *)0x0604C24C)

typedef struct { s32 x, y, z; } E09Bubble;      /* z = 0: free */

#define E09_ICE_POS     (*(s32 *)0x0604C180)        /* fx_pal_ice's cycle position */
#define E09_JOB_SPARK   0x0604C184                  /* DSP job records: the sparks' (17; fx_dsp_spark) */
#define E09_JOB_B       0x0604C1AC                  /* texture B's (34; +48 its VDP1 address) */
#define E09_JOB_A       0x0604C1E8                  /* texture A's (34) */
#define E09_JOB_DROPS   0x0604C224                  /* the ripple's (17; fx_dsp_drops, 16 x 16) */
#define E09_BUBBLES     ((E09Bubble *)0x0604C768)   /* 128 */
#define E09_NEAR        ((s32 *)0x0604F7C0)         /* the near side's point (ef_near_point; nothing reads it) */
#define E09_SHARD_PTS   ((s32 (*)[3])0x0604F7F0)    /* 12 shards x 4 points */
#define E09_TEX_A       ((u16 *)0x0604FA30)         /* texture A (64 x 60) and its four strips */
#define E09_SHARD_TEX   (*(s32 *)0x0604FA3C)        /* the shards' 8 x 8 texture */
#define E09_SHARD_OBJ   ((EfObj *)0x0604FA40)
#define E09_QUAD_PTS    ((s32 (*)[3])0x0604FA60)    /* the bubble's 4 points */
#define E09_SHARD_POLY  ((EfPoly *)0x0604FA90)
#define E09_QUAD_OBJ    ((EfObj *)0x0604FB80)
#define E09_QUAD_POLY   ((EfPoly *)0x0604FBA0)
#define E09_QUAD_ATTR   ((EfAttr *)0x0604FBC0)
#define E09_TEX_B       ((u16 *)0x0604FDD0)         /* texture B (64 x 60) and its four strips */
#define E09_DSP         ((s16 *)0x0604FDE0)         /* texture A's job and the sparks' */
#define E09_SHARD_ATTR  ((EfAttr *)0x0604FDF0)
#define EF_SPRITE       MEMS16(X014_VAR(111))       /* X014's variable 111: a sprite texture handle */

/* the shards' set-up (block 36's e36_shards_init with the sprite texture and colour 0x300 on the attributes): the frost
 * colours, an 8 x 8 texture ((16 - row - column) x 3/2), twelve shards of four points (a kite round a random point
 * within 20 x 10 x 20) */
ORIG(0x0604B398) void e09_shards_init(void)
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
    E09_SHARD_TEX = h;
    s1st_tex_set(h, 8, 8, 2, (u32)tex, 16);
    for (i = 0, q = E09_SHARD_POLY; i <= 11; i++, q++) {
        q->v[0] = 4 * i;
        q->v[1] = 4 * i + 1;
        q->v[2] = 4 * i + 3;
        q->v[3] = 4 * i + 2;
    }
    o = E09_SHARD_OBJ;
    o->pts = (u32)E09_SHARD_PTS;
    o->npts = 48;
    o->polys = (u32)E09_SHARD_POLY;
    o->npolys = 12;
    o->attrs = (u32)E09_SHARD_ATTR;
    for (i = 0, t = E09_SHARD_ATTR; i <= 11; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = EF_SPRITE;
        t->atr = 0x14A0;
        t->col = 0x300;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, p = E09_SHARD_PTS; i <= 11; i++, p += 4) {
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
        p[3][1] = y + 0x10000;
        p[3][2] = z + 0x10000;
    }
}

/* the bubble's set-up: one square of 4 points (-1.0 and 1.0 in x and y), the sprite texture at order 70 */
ORIG(0x0604B608) void e09_quad_init(void)
{
    EfPoly *q = E09_QUAD_POLY;
    EfAttr *t = E09_QUAD_ATTR;
    EfObj *o = E09_QUAD_OBJ;
    s32 (*p)[3] = E09_QUAD_PTS;
    q->v[0] = 0;
    q->v[1] = 1;
    q->v[2] = 3;
    q->v[3] = 2;
    o->pts = (u32)p;
    o->npts = 4;
    o->polys = (u32)q;
    o->npolys = 1;
    o->attrs = (u32)t;
    t->flag = 1;
    t->sort = 70;
    t->tex = EF_SPRITE;
    t->atr = 0x14A0;
    t->col = 0x300;
    t->gou = 0;
    t->dir = 2;
    p[0][0] = -0x10000;
    p[0][1] = -0x10000;
    p[0][2] = 0;
    p[1][0] = 0x10000;
    p[1][1] = -0x10000;
    p[1][2] = 0;
    p[2][0] = -0x10000;
    p[2][1] = 0x10000;
    p[2][2] = 0;
    p[3][0] = 0x10000;
    p[3][1] = 0x10000;
    p[3][2] = 0;
}

/* the effect's start (stub 0; once): the wait for the near side's hit with X014's effect code, textures A and B (64 x
 * 60) and their DSP jobs, the sparks' and the ripple's jobs, four strips of each texture (16 rows; the last 12), the
 * ice colours, the zoom to 60 degrees, the light halved, the shards, the bubble, the sound 0x265. -1 if it ran already */
ORIG(0x0604B988) s32 e09_start(void)
{
    s32 i;
    if (E09V->started)
        return -1;
    E09V->started = 1;
    ef_hit_wait(EF_CODE);
    E09_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E09_TEX_A[0], 64, 60, 2, 0, 16);
    F32(E09_JOB_A, 48) = s1st_tex_addr(E09_TEX_A[0]);
    E09_DSP[0] = ef_dsp_new(34, E09_JOB_A, 0, 0);
    E09_DSP[1] = ef_dsp_new(17, E09_JOB_SPARK, (u32)fx_dsp_spark, 0);
    E09_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E09_TEX_B[0], 64, 60, 2, 0, 16);
    F32(E09_JOB_B, 48) = s1st_tex_addr(E09_TEX_B[0]);
    s1st_dsp_job_chain(34, E09_JOB_B, 0);
    ef_dsp_new(17, E09_JOB_DROPS, (u32)fx_dsp_drops, 1);
    for (i = 0; i <= 3; i++) {
        E09_TEX_B[1 + i] = ef_handle_new();
        ef_tex_part(E09_TEX_B[1 + i], E09_TEX_B[0], i * 16, i == 3 ? 12 : 16, 2);
    }
    for (i = 0; i <= 3; i++) {
        E09_TEX_A[1 + i] = ef_handle_new();
        ef_tex_part(E09_TEX_A[1 + i], E09_TEX_A[0], i * 16, i == 3 ? 12 : 16, 2);
    }
    fx_pal_ice(0);
    ef_zoom_to(60);
    ef_light_set(0x8000, 0x8000, 0x8000);
    e09_shards_init();
    e09_quad_init();
    ef_sound_once(0x265, 2);
    return 0;
}

/* the frame task (ef_begin adds it): the camera, the far side's model data moved out when the scene's counter steps,
 * block 28's stages without the floor, the ice colours, the bubbles, the blue light (the file's header) */
ORIG(0x0604BB6C) void e09_main_task(void)
{
    E09Vars *e = E09V;
    s32 pt[3];
    s32 i, n, h, b, lim;
    u8 *m;
    E09Bubble *p;
    x014_fit_clear();
    ef_fit_both();
    m = EF_SIDE0;
    if (m && F8(m, 0x105)) {
        x014_cam_point(m, pt, 2);
        x014_fit_add(pt, F32(EF_SIDE0, 0x88));
    }
    if (!e->yaw_set) {
        e->yaw_set = 1;
        e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    e->fit_t++;
    x014_fit_angles(-0xE38, e->yaw);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x4CCC, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        e->yaw -= 0x100;
    }
    F8(EF_SCENE, 28) = 1;
    ef_sound_every(0x278, 10);
    if ((s8)ef_scene_step()) {
        ef_model_away_reset();
        sgl_hex_to_cells(F16(EF_SCENE, 48), s1st_text_cell(9, 12));
        sgl_hex_to_cells(e->stores, s1st_text_cell(9, 13));
        ef_far_away();
        e->stores++;
    }
    switch (e->state) {
    case 0:
        e->state = 1;
        break;
    case 1:
        if (e->shown) {
            s1st_dsp_tick(E09_DSP[0]);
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
        s1st_dsp_tick(E09_DSP[1]);
    }
    if (e->state != 3) {
        E09_ICE_POS = e->cycle_t << 2;
        fx_pal_ice(1);
        e->cycle_t++;
    }
    ef_stage_requeue();
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    ef_near_point(E09_NEAR);
    h = ef_view(2, 1);
    if (!e->frames)
        for (i = 0, p = E09_BUBBLES; i <= 127; i++, p++) {
            p->z = 0;
            p->y = 0;
            p->x = 0;
        }
    for (n = 0; n <= 3; n++) {
        for (i = 0; i <= 127; i++)
            if (!E09_BUBBLES[i].z)
                break;
        if (i != 128)
            E09_BUBBLES[i].z = 0x10000;
    }
    lim = h * 3 / 2;
    for (i = 0, p = E09_BUBBLES; i <= 127; i++, p++) {
        if (!p->z)
            continue;
        p->x += (sgl_rand16() - 0x8000) * 3;
        p->y += (sgl_rand16() - 0x8000) * 3;
        p->z += 0x20000 + sgl_rand16() * 2;
        if (p->z >= lim) {
            p->z = 0;
            p->y = 0;
            p->x = 0;
        }
        s1st_15620();
        sgl_translate(p->x, p->y, p->z);
        s1st_scale_diag(0x20000, 0x20000, 0x20000);
        sgl_cmd_queue_obj((u32)E09_QUAD_OBJ);
        s1st_15650();
    }
    e->frames++;
    s1st_15650();
    s1st_15650();
    sgl_mulfx(sgl_sin((s16)(e->light_t * 0x900)), 0x6666);
    b = sgl_mulfx(sgl_sin((s16)(e->light_t << 12)), 0x6666) + 0x13333;
    sgl_mulfx(sgl_sin((s16)(e->light_t * 0x500)), 0x6666);
    ef_light_set(0x9999, 0x9999, b);
    e->light_t++;
}

/* the effect's end (stub 2): the far side's model data back if it is shown, a blue fade, ef_end_fade2; 0 */
ORIG(0x0604BFA0) s32 e09_end(void)
{
    s16 rgb[3];
    u8 *m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
        ef_far_back();
    rgb[0] = 0;
    rgb[1] = 0;
    rgb[2] = 0x80;
    s1st_fade(29, 1, rgb);
    ef_end_fade2();
    return 0;
}
