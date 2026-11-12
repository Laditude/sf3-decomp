/* Freeze, Keppyoudo, Blizzard (EFFECT.BIN block 28; tools/decomp/effects.py, the library in lib_effect.c and
 * lib_fx.c): the magic circle and the usual start (ef_start), the ice-blue glow round the near side, a floor of 15 x
 * 15 squares (variant 3 up) whose heights ripple with a DSP job's table and that freezes from the far corner (its
 * squares turn to ice), ten ice shards falling and turning in front of the camera, the ice colours cycling, a frost
 * line rising over the target's model (its polygons take the frost's strips), the light flickering. The target's
 * model data is moved out while the scene's counter moves ("Store Target!" on the debug layer) and back at the end
 * ("Restore Target!"). Variant: ef_variant (the level + 1); variant 5 shows the shards from below. */
#include "effect.h"

typedef struct {
    s8 started;                     /* 0x0604CA58: the start ran (once only) */
    s32 state;                      /* 0 waiting for the circle, 1 the frost, 2 the floor freezing, 3 frozen */
    u8 shown;                       /* the frost has been up 12 frames */
    u8 frozen;                      /* the floor is frozen through */
    s32 fit_t;                      /* the main task's frames */
    s16 yaw;                        /* the fit's y angle (the camera's at first, then turning) */
    s8 yaw_set;
    s32 stores;                     /* times the target's model data was moved out */
    s32 shown_t;                    /* frames in state 1 */
    s32 cycle_t;                    /* the ice colours' cycle */
    s32 floor_t;                    /* the floor's freeze */
    s32 shard_t;                    /* the shards' turn and fall */
    s32 grow;                       /* x 1.1 + 1.0 a frame (nothing reads it) */
    s32 frost_t;                    /* the frost line's rise */
    s32 light_t;                    /* the light's flicker */
} E28Vars;
#define E28V            ((E28Vars *)0x0604CA58)

#define E28_STORE_TEXT  ((const u8 *)0x0604C0DC)    /* "Store Target!" (between the functions) */
#define E28_BACK_TEXT   ((const u8 *)0x0604C718)    /* "Restore Target!" */
#define E28_ICE_POS     (*(s32 *)0x0604C98C)        /* fx_pal_ice's cycle position */
#define E28_JOB_SPARK   0x0604C990                  /* DSP job records: the sparks' (17; fx_dsp_spark's tables) */
#define E28_JOB_B       0x0604C9B8                  /* texture B's (34; +48 its VDP1 address) */
#define E28_JOB_A       0x0604C9F4                  /* texture A's (34) */
#define E28_JOB_DROPS   0x0604CA30                  /* the floor's ripple (17; fx_dsp_drops, 16 x 16) */
#define E28_FROST_Y     (*(s32 *)0x0604FBC0)        /* fx_obj_frost's frost line */
#define E28_DROPS       ((s16 (*)[2])0x0604FC08)    /* the ripple job's table: the floor's heights */
#define E28_GOU         ((u16 *)0x06050408)         /* the floor's Gouraud entries (never set: 0) */
#define E28_FLOOR_OBJ   ((EfObj *)0x06050620)
#define E28_SHARD_PTS   ((s32 (*)[3])0x06050640)    /* 12 shards x 4 points */
#define E28_TEX_A       ((u16 *)0x06050880)         /* texture A (64 x 60) and its four strips (the frost's) */
#define E28_SHARD_TEX   (*(s32 *)0x0605088C)        /* the shards' 8 x 8 texture */
#define E28_SHARD_OBJ   ((EfObj *)0x06050890)
#define E28_SHARD_POLY  ((EfPoly *)0x060508B0)
#define E28_FLOOR_POLY  ((EfPoly *)0x060509A0)
#define E28_TEX_B       ((u16 *)0x06051D40)         /* texture B (64 x 60) and its four strips (the shards') */
#define E28_DSP         ((s16 *)0x06051D50)         /* texture A's job and the sparks' */
#define E28_SHARD_ATTR  ((EfAttr *)0x06051D60)
#define E28_FLOOR_PTS   ((s32 (*)[3])0x06051DF0)    /* 16 x 16 */
#define E28_FLOOR_ATTR  ((EfAttr *)0x060529F0)      /* 225 */

/* x / 10 as SHC divides by a constant (a multiply-high: GCC would call libgcc) */
#define E28_DIV10(x)    (((s32)(((long long)(x) * (s32)0x66666667) >> 32) >> 2) - ((x) >> 31))

/* the shards' set-up: the frost colours, an 8 x 8 texture from a table ((16 - row - column) x 3/2), twelve shards of
 * four points (a kite round a random point within 20 x 10 x 20) with texture B's strips */
ORIG(0x0604B864) void e28_shards_init(void)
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
    E28_SHARD_TEX = h;
    s1st_tex_set(h, 8, 8, 2, (u32)tex, 16);
    for (i = 0, q = E28_SHARD_POLY; i <= 11; i++, q++) {
        q->v[0] = 4 * i;
        q->v[1] = 4 * i + 1;
        q->v[2] = 4 * i + 3;
        q->v[3] = 4 * i + 2;
    }
    o = E28_SHARD_OBJ;
    o->pts = (u32)E28_SHARD_PTS;
    o->npts = 48;
    o->polys = (u32)E28_SHARD_POLY;
    o->npolys = 12;
    o->attrs = (u32)E28_SHARD_ATTR;
    for (i = 0, t = E28_SHARD_ATTR; i <= 11; i++, t++) {
        t->flag = 1;
        t->sort = 70;
        t->tex = E28_TEX_B[1 + i % 4];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = 0;
        t->dir = 2;
    }
    for (i = 0, p = E28_SHARD_PTS; i <= 11; i++, p += 4) {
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

/* the floor's set-up: 16 x 16 points 1/15 apart (heights random, -10..15) and 225 squares between them, texture B
 * at order 127 */
ORIG(0x0604BD04) void e28_floor_init(void)
{
    s32 i, j, k, v;
    EfPoly *q;
    EfAttr *t;
    EfObj *o;
    for (i = 0, q = E28_FLOOR_POLY; i <= 0xE0; i++, q++) {
        v = (s16)(i / 15 * 16 + i % 15);
        q->v[0] = v;
        q->v[1] = v + 1;
        q->v[2] = v + 17;
        q->v[3] = v + 16;
    }
    o = E28_FLOOR_OBJ;
    o->pts = (u32)E28_FLOOR_PTS;
    o->npts = 0x100;
    o->polys = (u32)E28_FLOOR_POLY;
    o->npolys = 0xE1;
    o->attrs = (u32)E28_FLOOR_ATTR;
    for (i = 0, t = E28_FLOOR_ATTR; i <= 0xE0; i++, t++) {
        t->flag = 1;
        t->sort = 127;
        t->tex = E28_TEX_B[0];
        t->atr = 0x14A0;
        t->col = 0x4100;
        t->gou = E28_GOU[i];
        t->dir = 2;
    }
    for (j = 0; j <= 15; j++)
        for (k = 0; k <= 15; k++) {
            E28_FLOOR_PTS[j * 16 + k][0] = (k - 7) * 0x1111;
            E28_FLOOR_PTS[j * 16 + k][2] = (j - 7) * 0x1111;
            E28_FLOOR_PTS[j * 16 + k][1] = sgl_rand16() * 25 - 0xA0000;
        }
}

ORIG(0x0604BE64) void e28_floor_setup(void)
{
    e28_floor_init();
}

/* the floor drawn (variant 3 up): on the view towards the target, half its distance on, 150 + that wide */
ORIG(0x0604BE78) void e28_floor_draw(void)
{
    s32 h;
    if (ef_variant > 2) {
        h = ef_view(1, 1);
        sgl_translate(0, 0, h / 2);
        sgl_matrix_scale(h + 0x960000, 0x10000, h + 0x960000);
        sgl_cmd_queue_obj((u32)E28_FLOOR_OBJ);
        s1st_15650();
    }
}

/* the effect's start (stub 0; once): ef_start with X014's effect code, the glow, textures A and B (64 x 60) and their
 * DSP jobs, the sparks' and the ripple's jobs, four strips of each texture (16 rows; the last 12), the ice colours,
 * the zoom to 60 degrees, the lights halved, the shards, the floor, the sound. -1 if it ran already */
ORIG(0x0604BEEC) s32 e28_start(void)
{
    s32 i;
    if (E28V->started)
        return -1;
    E28V->started = 1;
    ef_start(EF_CODE);
    fx_glow_init_ice();
    E28_TEX_A[0] = ef_handle_new();
    s1st_tex_set(E28_TEX_A[0], 64, 60, 2, 0, 16);
    F32(E28_JOB_A, 48) = s1st_tex_addr(E28_TEX_A[0]);
    E28_DSP[0] = ef_dsp_new(34, E28_JOB_A, 0, 0);
    E28_DSP[1] = ef_dsp_new(17, E28_JOB_SPARK, (u32)fx_dsp_spark, 0);
    E28_TEX_B[0] = ef_handle_new();
    s1st_tex_set(E28_TEX_B[0], 64, 60, 2, 0, 16);
    F32(E28_JOB_B, 48) = s1st_tex_addr(E28_TEX_B[0]);
    s1st_dsp_job_chain(34, E28_JOB_B, 0);
    ef_dsp_new(17, E28_JOB_DROPS, (u32)fx_dsp_drops, 1);
    for (i = 0; i <= 3; i++) {
        E28_TEX_B[1 + i] = ef_handle_new();
        ef_tex_part(E28_TEX_B[1 + i], E28_TEX_B[0], i * 16, i == 3 ? 12 : 16, 2);
    }
    for (i = 0; i <= 3; i++) {
        E28_TEX_A[1 + i] = ef_handle_new();
        ef_tex_part(E28_TEX_A[1 + i], E28_TEX_A[0], i * 16, i == 3 ? 12 : 16, 2);
    }
    fx_pal_ice(0);
    ef_zoom_to(60);
    ef_light_set(0x8000, 0x8000, 0x8000);
    e28_shards_init();
    e28_floor_setup();
    ef_sound_once(0x21B, 2);
    return 0;
}

/* the frame task: the glow; the camera fitted round both sides at a y angle turning by 0x100 a frame once the zoom
 * is done, eased to it; once the circle is complete the target's model data moved out whenever the scene's counter
 * moves. The stages: the circle complete -> 1 (the sparks' job ticked; after 12 frames texture A's job once) -> 2
 * (the floor freezes from the far corner: its squares turn to texture A, then to order 70; its heights from the
 * ripple job's table, until the freeze is through) -> 3; till 3 the ice colours cycle. With the circle faded in: the
 * floor, ten shards falling through the view (from below with variant 5), in stages 2 and 3 the frost line rising
 * over the far side's model, the light flickering in blue */
ORIG(0x0604C0EC) void e28_main_task(void)
{
    E28Vars *e = E28V;
    s32 i, j, k, d, h, b, x;
    u32 z, m4;
    u8 *m;
    fx_glow_draw2();
    x014_fit_clear();
    d = 0;
    ef_fit_both();
    if (!e->yaw_set) {
        e->yaw_set = 1;
        e->yaw = ef_angle_xz((s32 *)CAM_TARGET, (s32 *)CAM_POS);
    }
    e->fit_t++;
    x014_fit_angles(0, e->yaw);
    x014_cam_fit(0);
    if (ef_zoom_busy())
        ef_cam_ease(0x4CCC, 0, 0x640000);
    else {
        ef_cam_ease(0x2666, 0, 0x640000);
        e->yaw += 0x100;
    }
    F8(EF_SCENE, 28) = 1;
    if (ef_circle_t > 15)
        d = (s8)ef_scene_step();
    if (d) {
        ef_model_away_reset();
        sgl_text_to_cells(E28_STORE_TEXT, s1st_text_cell(10, 12));
        sgl_hex_to_cells(F16(EF_SCENE, 48), s1st_text_cell(9, 12));
        sgl_hex_to_cells(e->stores, s1st_text_cell(9, 13));
        ef_far_away();
        e->stores++;
    }
    switch (e->state) {
    case 0:
        if (ef_circle_t > 15)
            e->state = 1;
        break;
    case 1:
        if (e->shown) {
            s1st_dsp_tick(E28_DSP[0]);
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
        s1st_dsp_tick(E28_DSP[1]);
    }
    if (e->state != 3) {
        E28_ICE_POS = e->cycle_t << 2;
        fx_pal_ice(1);
        e->cycle_t++;
    }
    if (e->state == 2) {
        for (j = 0; j <= 14; j++)
            for (k = 0; k <= 14; k++) {
                if (j + k > 90 - e->floor_t)
                    E28_FLOOR_ATTR[j * 15 + k].tex = E28_TEX_A[0];
                else if (j + k > 30 - e->floor_t / 2)
                    E28_FLOOR_ATTR[j * 15 + k].sort = 70;
            }
        for (j = 0; j <= 15; j++)
            for (k = 0; k <= 15; k++)
                if (j + k < 90 - e->floor_t)
                    E28_FLOOR_PTS[j * 16 + k][1] = E28_DROPS[j * 16 + k][0] * -0x800 - 0x50000;
        if ((e->floor_t - 30) / 2 > 30)
            e->frozen = 1;
        e->floor_t++;
    }
    if (!ef_fade_done || ef_circle_t <= 15)
        return;
    ef_stage_requeue();
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    e28_floor_draw();
    h = ef_view(ef_variant == 5, 1);
    if (!e->shard_t)
        e->grow = 0;
    e->grow = sgl_mulfx(e->grow, 0x11999) + 0x10000;
    if (ef_variant == 5) {
        sgl_translate(0, -0xC80000, 0);
        sgl_rot_x(-0x4000);
    } else
        sgl_translate(0, 0, -h);
    s1st_15620();
    for (i = 0, b = 0, x = 0; i <= 9; i++, b += 0x3C0000, x += 0x20000) {
        s1st_155F0();
        z = b + e->shard_t * 0x230000;
        m4 = h * 4;
        z -= s1st_udiv(z, m4) * m4;
        sgl_translate(x - 0xA0000, -0xF0000, z);
        sgl_rot_x(-0x4000);
        sgl_rot_y((s16)(e->shard_t * 0x578 + E28_DIV10(x)));
        sgl_rot_z((s16)(e->shard_t * 0x300 + E28_DIV10(i << 16)));
        sgl_matrix_scale(0x50000, 0x140000, 0x50000);
        sgl_cmd_queue_obj((u32)E28_SHARD_OBJ);
    }
    s1st_15650();
    e->shard_t++;
    s1st_15650();
    s1st_15650();
    if (e->state == 2 || e->state == 3) {
        s1st_15676();
        E28_FROST_Y = e->frost_t * -0x8000;
        m = EF_SIDE1;
        if (m && F8(m, 0x105) && !F8(EF_SCENE, 47))
            fx_tree_frost((u8 *)F32(EF_FAR, 16));
        s1st_15650();
        e->frost_t++;
    }
    sgl_mulfx(sgl_sin((s16)(e->light_t * 0x900)), 0x6666);
    b = sgl_mulfx(sgl_sin((s16)(e->light_t << 12)), 0x6666) + 0x13333;
    sgl_mulfx(sgl_sin((s16)(e->light_t * 0x500)), 0x6666);
    ef_light_set(0x9999, 0x9999, b);
    e->light_t++;
}

/* the end (stub 2): the target's model data back ("Restore Target!"), a blue fade, ef_end_fade; 0 */
ORIG(0x0604C728) s32 e28_end(void)
{
    s16 rgb[3];
    u8 *m = EF_SIDE1;
    if (m && F8(m, 0x105) && !F8(EF_SCENE, 47)) {
        ef_far_back();
        sgl_text_to_cells(E28_BACK_TEXT, s1st_text_cell(10, 12));
    }
    rgb[0] = 0;
    rgb[1] = 0;
    rgb[2] = 0x80;
    s1st_fade(29, 1, rgb);
    ef_end_fade();
    return 0;
}
