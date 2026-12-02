/* The scene library, batch scn_02: functions two or three scene files share (S3 scene files, X1*.BIN at 0x0605E000;
 * tools/decomp/scenes.py), written from X1BORO (with X1BTL313), X1BTL301 (with X1HNSNOP), X1BTL302 (with X1HARBOR,
 * X1BTL399), X1BTL303 (with X1IWAOKA) and X1BTL304 (with X1BTL328, X1DESUTO).
 *
 * X1BTL301 / X1HNSNOP: a scene on a floating platform. Its set-up allocates the platform (an X005 object running a
 * script) and hooks X006's map drawing: the light drifts along z (hook 3), the scenery is drawn with eight levels of
 * detail by distance and some records only from some view angles (hook 0), the view window's block places and models (X006's P3 window, docs/PC_SIZES.md; not P4's one-quad models) and polygon
 * blocks (hooks 1 and 2) drawn through the platform's swaying matrix (sc_far_matrix) when they lie on it; a task
 * scrolls the backdrop's 240 line offsets with the camera target's movement. The map edits copy tiles whole (X1BORO's
 * keep the destination's high byte, as lib_battle1.c's sc_map_tiles_copy does). */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front, +0x102 the group */
#define CAMERA_POS          0x06023AE0
#define CAMERA_AT           0x06023AD0
#define CAMERA_ROLL         0x06023A1C          /* s16 */
#define RANGE_MAP           0x060B9000              /* u8 per cell */
#define MPD_GRID            MEM32(0x00292010)       /* the streamed map's tile grid (its file's word 4) */
#define FAR_SCALE           0x00B40000          /* the on-screen radius of the window's block models (P3) */
#define QUADS               X006_WIN_PLACES          /* the view window's block places (X006's P3 window, not P4's one-quad models): 64 of {s16 id (< 0 none), x, y, z, ?} */
#define QUAD_MODELS         X006_WIN_MODELS          /* and their polygon models, 20 bytes each */
#define BLOCKS              0x002BFA98          /* the polygon map's 150 blocks: {s16 id (< 0 none), x, y, z} */
#define BLOCK_TEX           0x002BE7D8          /* their texture records, 12 bytes each */
#define BLOCK_MODELS        0x002BEEE0          /* their polygon models, 20 bytes each */

#define s1st_mtx_push       CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_mtx_pop        CALLF(0x06015650, void, (void))        /* the matrix popped */
#define s1st_mtx_unit       CALLF(0x0601568A, void, (s32))         /* the matrix reset (identity) */
#define s1st_mtx_get        CALLF(FN1ST(0x0600A274), void, (s32 *))       /* the matrix stored */
#define s1st_mtx_load       CALLF(FN1ST(0x0600CC60), void, (s32 *))       /* the matrix loaded */
#define s1st_on_screen      CALLF(FN1ST(0x0600C91C), s32, (s32 *, s32))   /* a point and radius on screen: < 0 off it */
#define s1st_model_draw     CALLF(FN1ST(0x06015740), void, (u32))         /* a polygon model drawn (slPutPolygon) */
#define s1st_cos            CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's cosine (16.16) */
#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))          /* SGL's slSin */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan: dz, dx) */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_9BF8           CALLF(FN1ST(0x06009BF8), void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_09D0C          CALLF(FN1ST(0x06009D0C), void, (s32, s32))    /* SGL set-up (the platform scene's video modes) */
#define s1st_DEC0           CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s1st_E590           CALLF(FN1ST(0x0600E590), void, (s32))
#define s1st_0A234          CALLF(0x0600A234, void, (s32, s32))
#define s1st_0D108          CALLF(FN1ST(0x0600D108), void, (s32, s32))
#define x006_map_request_refresh CALLF(0x06043D48, void, (s32))    /* X006 export 6 (4 after tiles were edited) */
#define x006_map_rebuild_blocks  CALLF(0x06043DB4, void, (void))   /* export 15 */
#define x006_map_invalidate_stream CALLF(0x06043DC0, void, (void)) /* export 16 */
#define x006_map_rebuild_attrs   CALLF(0x06043E38, void, (void))   /* export 26 */
#define x006_light_set_vec  CALLF(0x06043E44, void, (s32, s32, s32))   /* X006 export 27 */
#define x006_set_hooks      CALLF(0x06043D24, void, (const void *))    /* X006 export 3: {index, function} until -1 */
#define x006_gouraud_build  CALLF(0x06043D84, void, (void))        /* export 11 */
#define x006_map_get_block  CALLF(0x06043D90, u8 *, (s32, s32))    /* export 12: the block at cell (x, y) / 32 */
#define x006_stream_busy    CALLF(0x06043DA8, s32, (void))         /* export 14 */
#define x006_e29            CALLF(0x06043E5C, u8 *, (void))        /* export 29: the light record */
#define x006_e33            CALLF(0x06043E8C, void, (void))        /* export 33 */

/* the cell of tile x, y in the map's grid of 4 x 4-tile blocks (y counted from the far edge) */
#define GRID_CELL(x, y)     ((((63 - (y)) / 4) * 16 + (x) / 4) * 16 + ((63 - (y)) % 4) * 4 + (s16)((x) % 4))

/* ---- X1BTL301 / X1HNSNOP ---------------------------------------------------------------------------------------- */
LIBSYM(X1BTL301, 0x0605E510) extern const char sc_str_no_float[];   /* "CANT GET OBJ (EVEN)" */
LIBSYM(X1BTL301, 0x0605E934) extern void sc_backdrop_upload(void);
LIBSYM(X1BTL301, 0x0605E9FC) extern void sc_matrix_place2(const s32 *pos, const s32 *scale, const s16 *ang);
LIBSYM(X1BTL301, 0x0605FA88) extern void sc_mobjs_init(void);
LIBSYM(X1BTL301, 0x0605FB08) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL301, 0x0605FB94) extern void sc_lists_frame(void);
LIBSYM(X1BTL301, 0x060601F4) extern void sc_light_fetch(void);
LIBSYM(X1BTL301, 0x06060240) extern void sc_light_edit(void);
LIBSYM(X1BTL301, 0x06062720) extern s32 sc_drift_step;            /* the light's z step a frame */
LIBSYM(X1BTL301, 0x06062724) extern u8 *sc_bg_target;             /* the camera target followed by the backdrop */
LIBSYM(X1BTL301, 0x06062798) extern SceneList sc_lists_301[];     /* the scene's object lists */
LIBSYM(X1BTL301, 0x060627E8) extern s32 sc_drift_z;               /* the light's z (16.16) */
LIBSYM(X1BTL301, 0x060627EC) extern const s32 sc_hooks_301[];     /* X006's hooks: {3, light}, {0, scenery}, ... */
LIBSYM(X1BTL301, 0x06062814) extern u32 sc_bg_flip;               /* toggled each frame */
LIBSYM(X1BTL301, 0x06062818) extern s32 sc_bg_y;                  /* the backdrop's scroll (16.16) */
LIBSYM(X1BTL301, 0x0606281C) extern s32 sc_bg_x;
LIBSYM(X1BTL301, 0x06062820) extern s16 sc_bg_wave;               /* its lines' wave phase */
LIBSYM(X1BTL301, 0x06062822) extern s16 sc_bg_wave2;
LIBSYM(X1BTL301, 0x06062824) extern s16 sc_sway_a;                /* the platform's sway phases */
LIBSYM(X1BTL301, 0x06062826) extern s16 sc_sway_b;
LIBSYM(X1BTL301, 0x06062828) extern s8 sc_blocks_dirty;           /* frames to copy the blocks' textures again */
LIBSYM(X1BTL301, 0x0606282A) extern s16 sc_sway_c;
LIBSYM(X1BTL301, 0x06063E70) extern const u8 sc_float_script[];   /* the platform object's script */
LIBSYM(X1BTL301, 0x06064AE4) extern s32 sc_bg_prev[3];            /* the target's place last frame */
LIBSYM(X1BTL301, 0x06064AF4) extern s32 sc_bg_cur[3];             /* and now */
LIBSYM(X1BTL301, 0x06064B04) extern s32 sc_bg_move[3];            /* the scroll step: x, the target's y step, z */
LIBSYM(X1BTL301, 0x06064B10) extern s16 sc_bg_dir;                /* the target's heading */
LIBSYM(X1BTL301, 0x06064B12) extern u8 sc_bg_moving;
LIBSYM(X1BTL301, 0x06064BA0) extern s16 sc_scenery_main_count;
LIBSYM(X1BTL301, 0x06064BA4) extern u8 *sc_scenery_main;          /* the scenery records where X006 reads them */
LIBSYM(X1BTL301, 0x06064BB0) extern u8 sc_backdrop_cells[];      /* the backdrop's 240 line offsets {x, y, scale} */
#define sc_bg_lines         ((s32 (*)[3])sc_backdrop_cells)
LIBSYM(X1BTL301, 0x060657B0) extern u8 *sc_map_header;            /* the map's header (MPD) */
LIBSYM(X1BTL301, 0x06065990) extern s32 sc_far_matrix[12];        /* the platform's matrix */
LIBSYM(X1BTL301, 0x060659C0) extern u8 *sc_float_obj;             /* the platform (an X005 object) */
LIBSYM(X1BTL301, 0x060659C4) extern s16 sc_far_x;                 /* map x where the platform starts */
LIBSYM(X1BTL301, 0x060659D0) extern s16 sc_view_a;
LIBSYM(X1BTL301, 0x060659D8) extern s16 sc_view_c;
LIBSYM(X1BTL301, 0x060659DA) extern s16 sc_view_d;
LIBSYM(X1BTL301, 0x06065A14) extern s16 sc_view_b;
LIBSYM(X1BTL301, 0x06065A18) extern u8 sc_view_on;
void sc_backdrop_scroll(void);
void sc_float_matrix(void);

/* X006 hook 3: the light at the map header's (+80, +78) and sc_drift_z, which moves on by sc_drift_step, back by
 * 0x4000000 past 0x1FFFFFF (and to 0 past 0x75300000) */
LIB(X1BTL301, 0x0605E4AC) void sc_light_drift(void)
{
    s32 z;

    x006_light_set_vec(MEMS16(sc_map_header + 80) << 16, MEMS16(sc_map_header + 78) << 16, sc_drift_z);
    z = sc_drift_z = sc_drift_z + sc_drift_step;
    if (z > 0x1FFFFFF)
        sc_drift_z = z - 0x4000000;
    if (sc_drift_z > 0x75300000)
        sc_drift_z = 0;
}

/* the platform scene set up: the scenery table (in place unless the header streams without bit 7, as
 * sc_lists_start's opposite), the model objects, the object lists, the light, X006's hooks, the platform object at
 * (0x38E, 0x40, 0x38E) running sc_float_script, far x 2000; outside the battle (game state +0x18 0) the header's
 * bit 3 cleared and SGL's modes set */
LIB(X1BTL301, 0x0605E528) void sc_float_setup(void)
{
    u8 *o;

    sc_map_header = *(u8 **)MEM32(0x00290000);
    if ((sc_map_header[0] & 2) && !(sc_map_header[0] & 0x80)) {
        sc_scenery_main = (u8 *)0x060A000C;
        sc_scenery_main_count = MEMS16(0x060A0008);
    } else {
        sc_scenery_main = (u8 *)0x0029210C;
        sc_scenery_main_count = MEMS16(0x00292108);
    }
    sc_mobjs_init();
    sc_lists_start(sc_lists_301);
    sc_light_fetch();
    x006_set_hooks(sc_hooks_301);
    o = sc_float_obj = (u8 *)x005_obj_alloc();
    if (!o) {
        s1st_debug_print(sc_str_no_float, 24, 24);
    } else {
        MEM32(o + 88) = 0;
        MEM8(o + 92) = 0;
        o = sc_float_obj;
        MEM32(o + 12) = 0x38E0000;
        MEM32(o + 16) = 0x400000;
        MEM32(o + 20) = 0x38E0000;
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 40) = 0;
        MEM32(o + 44) = 0;
        MEM32(o + 48) = 0;
        MEM32(o + 28) = 0x10000;
        MEM32(o + 32) = 0x10000;
        MEM32(o + 36) = 0x10000;
        x005_obj_set_script(o, sc_float_script);
    }
    sc_far_x = 2000;
    if (MEMS16(GS + 0x18) == 0) {
        sc_map_header[0] &= 0xF7;
        s1st_09D0C(1, 3);
        s1st_DEC0(1);
        s1st_E590(0x53);
        s1st_set_sys_byte(1, 0x15);
        s1st_0A234(0, 0);
        s1st_0D108(1, 14);
    }
}

/* header slot 0: the set-up, the lists' and the light editor's tasks, outside the battle the backdrop's too; 0 */
LIB(X1BTL301, 0x0605E6A0) s32 sc_float_start(void)
{
    sc_float_setup();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_light_edit, 0x100);
    if (MEMS16(GS + 0x18) == 0) {
        s1st_task_add(sc_backdrop_scroll, 0x100);
        s1st_task_add(sc_backdrop_upload, 0);
    }
    return 0;
}

/* a task: the backdrop's 240 lines scrolled by the camera's yaw (x 6 cos, z 3 sin) and, while the camera target
 * moves, by its heading and climb; each line waved by the cosine of its phase */
LIB(X1BTL301, 0x0605E6FC) void sc_backdrop_scroll(void)
{
    u8 *t = sc_bg_target;
    s32 k, x, y;
    s16 a;

    if (!t) {
        t = sc_bg_target = (u8 *)x005_camera_get_target();
        sc_bg_cur[0] = MEM32(t + 12);
        sc_bg_cur[1] = MEM32(t + 16);
        sc_bg_cur[2] = MEM32(t + 20);
        sc_bg_prev[0] = sc_bg_cur[0];
        sc_bg_prev[1] = sc_bg_cur[1];
        sc_bg_prev[2] = sc_bg_cur[2];
    } else {
        sc_bg_cur[0] = MEM32(t + 12);
        sc_bg_cur[1] = MEM32(t + 16);
        sc_bg_cur[2] = MEM32(t + 20);
        if (sc_bg_prev[2] == sc_bg_cur[2] && sc_bg_prev[0] == sc_bg_cur[0]) {
            sc_bg_move[1] = 0;
            sc_bg_dir = 0;
            sc_bg_moving = 0;
        } else {
            sc_bg_move[1] = sc_bg_cur[1] - sc_bg_prev[1];
            sc_bg_dir = s1st_atan(sc_bg_prev[2] - sc_bg_cur[2], sc_bg_cur[0] - sc_bg_prev[0]);
            sc_bg_moving = 1;
        }
        sc_bg_prev[0] = sc_bg_cur[0];
        sc_bg_prev[1] = sc_bg_cur[1];
        sc_bg_prev[2] = sc_bg_cur[2];
    }
    sc_bg_move[0] = s1st_cos(x005_camera_angles[1]) * 6;
    sc_bg_move[2] = s1st_sin(x005_camera_angles[1]) * 3;
    if (sc_bg_moving) {
        sc_bg_move[0] += s1st_cos((s16)(sc_bg_dir + x005_camera_angles[1])) * 12;
        sc_bg_move[2] += s1st_sin((s16)(sc_bg_dir + x005_camera_angles[1])) * 6 + sc_bg_move[1];
    }
    x = sc_bg_x = sc_bg_x + sc_bg_move[0];
    y = sc_bg_y = sc_bg_y + sc_bg_move[2];
    if (x > 0x2000000)
        sc_bg_x = x - 0x2000000;
    if (y < (s32)0xFE000000)
        sc_bg_y = y - 0x2000000;
    for (k = 0, a = 0; k <= 239; k++, a += 0x80) {
        sc_bg_lines[k][0] = sc_bg_x + s1st_cos((s16)(sc_bg_wave + a)) * 24;
        sc_bg_lines[k][1] = (k << 16) + sc_bg_y + s1st_cos((s16)(sc_bg_wave + a)) * 24;
        sc_bg_lines[k][2] = 0x10000;
    }
    sc_bg_wave += 0xB6;
    sc_bg_wave2 += 0x2D8;
    sc_bg_flip ^= 1;
}

/* X006 hook 0 (the scenery): each record on screen (radius twice the header's +16, and within the view's rectangle
 * with sc_view_on) drawn at one of its eight models by distance; records past -far x through the platform's matrix
 * (none under flag 0x234); flag 8 turns a record with the camera, flag 0x10 shows it only from the eighth of the
 * compass its low 3 bits name */
LIB(X1BTL301, 0x0605EA64) void sc_scenery_draw_lod(void)
{
    s32 pos[3], yaw, radius, bound[4], n, d, lod, k;
    s16 ang[3], a;
    u8 vis[8], *s;

    sc_float_matrix();
    radius = (MEMS16(sc_map_header + 16) << 16) * 2;
    yaw = (s16)s1st_atan(MEM32(CAMERA_POS + 8) - MEM32(CAMERA_AT + 8), MEM32(CAMERA_POS) - MEM32(CAMERA_AT));
    for (k = 0, a = 0; k <= 7; k++, a += 0x2000)
        vis[k] = (u16)((s16)(a - yaw) + 0x4CCC) > 0x9998 ? 0 : 1;
    s1st_mtx_push();
    s1st_09ADC(MEMS16(sc_map_header + 48));
    s = sc_scenery_main;
    if ((u32)s <= 0x05FFFFFF)
        s = (u8 *)((u32)s | 0x20000000);
    bound[0] = -(sc_view_a << 16);
    bound[1] = -(sc_view_b << 16);
    bound[2] = -(sc_view_c << 16);
    bound[3] = -(sc_view_d << 16);
    n = sc_scenery_main_count;
    if (!n)
        goto done;
    do {
        pos[0] = MEMS16(s + 32) << 16;
        pos[1] = MEMS16(s + 34) << 16;
        pos[2] = MEMS16(s + 36) << 16;
        if (MEMS32(s) <= 0)
            goto next;
        if (sc_view_on == 1
            && (pos[0] > bound[0] || pos[2] > bound[1] || pos[0] < bound[2] || pos[2] < bound[3]))
            goto next;
        ang[0] = MEM16(s + 38);
        ang[1] = MEM16(s + 40);
        ang[2] = MEM16(s + 42);
        if (pos[0] > -sc_far_x << 16) {
            if (x002_flag_test(0x234))
                goto next;
            s1st_mtx_load(sc_far_matrix);
        }
        s1st_09ADC(MEMS16(sc_map_header + 48));
        d = s1st_on_screen(pos, radius);
        if (d < 0)
            goto next;
        if (MEM16(s + 58) & 8)
            ang[1] += yaw;
        sc_matrix_place2(pos, (s32 *)(s + 44), ang);
        lod = d >> 23;
        if (lod > 7)
            lod = 7;
        if ((MEM16(s + 58) & 0x10) && !vis[MEM16(s + 58) & 7])
            goto next;
        s1st_model_draw(MEM32(s + lod * 4));
    next:
        s += 60;
    } while (--n);
done:
    s1st_mtx_pop();
}

/* X006 hook 1: the view window's block places (P3, 64 of them: not P4's one-quad models) drawn where on screen and x <= 0x569, through the platform's matrix
 * left of far x (none under flag 0x234); the gouraud table rebuilt first under flag 0x111 */
LIB(X1BTL301, 0x0605ED24) void sc_quads_draw(void)
{
    s32 pos[3], scale[3], at[3], k;
    s16 ang[3], *q;
    u32 model;

    sc_float_matrix();
    if (x002_flag_test(0x111) == 1)
        x006_gouraud_build();
    scale[0] = scale[1] = scale[2] = 0x10000;
    ang[0] = ang[1] = ang[2] = 0;
    model = QUAD_MODELS;
    q = (s16 *)QUADS;
    for (k = 0; k <= X006_NLAST; k++, model += 20, q += 5) {
        if (q[0] < 0)
            continue;
        at[0] = pos[0] = q[1] << 16;
        at[1] = q[2] << 16;
        at[2] = pos[2] = q[3] << 16;
        pos[1] = 0;
        if (pos[0] < sc_far_x << 16) {
            if (x002_flag_test(0x234))
                continue;
            s1st_mtx_load(sc_far_matrix);
        }
        if (q[1] > 0x569 || s1st_on_screen(at, FAR_SCALE) < 0)
            continue;
        sc_matrix_place2(pos, scale, ang);
        s1st_model_draw(model);
    }
}

/* X006 hook 2: the polygon map's blocks (150) drawn as sc_quads_draw does (radius 0x50); while X006 streams (and
 * the frame after) each block's texture words copied from the map block under it first */
LIB(X1BTL301, 0x0605EE40) void sc_blocks_draw(void)
{
    s32 pos[3], scale[3], k, d;
    s16 ang[3], *b;
    u8 *t, *m;
    u32 model;

    if (x006_stream_busy())
        sc_blocks_dirty = 1;
    x006_e33();
    scale[0] = scale[1] = scale[2] = 0x10000;
    ang[0] = ang[1] = ang[2] = 0;
    model = BLOCK_MODELS;
    t = (u8 *)BLOCK_TEX;
    b = (s16 *)BLOCKS;
    for (k = 0; k <= 0x95; k++, model += 20, t += 12, b += 4) {
        if (b[0] < 0)
            continue;
        pos[0] = b[1] << 16;
        pos[1] = b[2] << 16;
        pos[2] = b[3] << 16;
        if (pos[0] < sc_far_x << 16) {
            if (x002_flag_test(0x234))
                continue;
            s1st_mtx_load(sc_far_matrix);
        }
        d = s1st_on_screen(pos, 0x500000);
        if (sc_blocks_dirty) {
            m = x006_map_get_block((s16)(b[1] / 32), (s16)(b[3] / 32));
            if (!m)
                continue;
            MEM16(t + 8) = MEM16(m + 8);
            MEM16(t + 4) = MEM16(m + 4);
            MEM16(t + 2) = MEM16(m + 2);
        }
        if (b[1] > 0x569 || d < 0 || MEM16(t + 2) == 0xFF)
            continue;
        sc_matrix_place2(pos, scale, ang);
        s1st_model_draw(model);
    }
    if (sc_blocks_dirty > 0)
        sc_blocks_dirty--;
}

/* the platform's matrix (sc_far_matrix): the camera's, then about the platform's place turned by its angles (z
 * swaying by cos(sc_sway_c) / 256), scaled, and bobbing by sin(sc_sway_a) and sin(sc_sway_b); the phases move on */
LIB(X1BTL301, 0x0605EFDC) void sc_float_matrix(void)
{
    u8 *o;
    s32 c, dz, dy;

    x006_e29();
    s1st_mtx_push();
    o = sc_float_obj;
    s1st_mtx_unit(0);
    s1st_9BF8(CAMERA_POS, CAMERA_AT, MEMS16(CAMERA_ROLL));
    s1st_055BC(MEM32(o + 12), -MEM32(o + 16), MEM32(o + 20));
    c = s1st_cos(sc_sway_c);
    if (c < 0)
        c += 0xFF;
    s1st_09B54((s16)(MEM16(o + 10) + (c >> 8)));
    s1st_09ADC(MEMS16(o + 8));
    s1st_09A64(MEMS16(o + 6));
    s1st_156F0(MEM32(o + 28), MEM32(o + 32), MEM32(o + 36));
    s1st_055BC(-MEM32(o + 12), MEM32(o + 16), -MEM32(o + 20));
    dz = s1st_mulfx(s1st_sin(sc_sway_b), 0x18000);
    dy = s1st_mulfx(s1st_sin(sc_sway_a), 0x19999);
    s1st_055BC(0, dy, dz);
    s1st_mtx_get(sc_far_matrix);
    s1st_mtx_pop();
    sc_sway_a += 0x2D8;
    sc_sway_b += 0x2D8;
    sc_sway_c += 0x1B4;
}

/* the map edited: a w x h rectangle of tile words copied whole from (sx, sy) to (dx, dy), then the attributes, the
 * range map and the view rebuilt (lib_battle1.c's sc_map_tiles_copy keeps the destination's high byte) */
LIB(X1BTL301, 0x060617FC) void sc_map_tiles_copy_b(s32 sx, s32 sy, s32 dx, s32 dy, s32 w, s32 h)
{
    u32 b = sc_map_header[0];
    u16 *grid;
    s32 i, j;

    sx = (s16)sx;
    sy = (s16)sy;
    dx = (s16)dx;
    dy = (s16)dy;
    w = (s16)w;
    h = (s16)h;
    if (!(b & 2))
        return;
    grid = (b & 0xC0) == 0x80 ? (u16 *)0x060A0000 : (u16 *)MPD_GRID;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++)
            grid[GRID_CELL((s16)(dx + i), (s16)(dy + j))] = grid[GRID_CELL((s16)(sx + i), (s16)(sy + j))];
    for (i = 0; i <= 0xFFF; i++)
        MEM8(RANGE_MAP + i) = 0xFF;
    x006_map_rebuild_attrs();
    x006_map_request_refresh(4);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
}

/* ---- X1BTL302 / X1HARBOR, X1BTL399 ------------------------------------------------------------------------------- */
#define x006_gouraud_set    CALLF(0x06043E20, void, (s32, u32))    /* export 24: a gouraud table entry */

LIBSYM(X1BTL302, 0x0605E648) extern void sc_palette_shift(s32 dr, s32 dg, s32 db);
LIBSYM(X1BTL302, 0x0605EFD0) extern void sc_mobjs_init(void);
LIBSYM(X1BTL302, 0x0605F050) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL302, 0x0605F598) extern void sc_wave_make(s32 amp, s32 n);
LIBSYM(X1BTL302, 0x0605F694) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL302, 0x0605FAE0) extern void sc_light_fetch(void);
LIBSYM(X1BTL302, 0x060619E0) extern const u16 sc_gouraud_302[32];   /* the scene's gouraud table */
LIBSYM(X1BTL302, 0x06061A20) extern const s16 sc_light_302[2];       /* its light's +32, +34 */
LIBSYM(X1BTL302, 0x06061BC4) extern SceneList sc_lists_302[];
LIBSYM(X1BTL302, 0x06061BEC) extern const s32 sc_hooks_302[];
LIBSYM(X1BTL302, 0x06064190) extern s16 sc_scenery_main_count;
LIBSYM(X1BTL302, 0x06064194) extern u8 *sc_scenery_main;
LIBSYM(X1BTL302, 0x06064198) extern u8 *sc_map_header;
void sc_range_fill(u8 *map);

/* an object callback: its scale y (+32) pulsing by cos(+104) / 8 and its height (+16) bobbing by 4 sin(+106) about
 * 0x20; the phases move on (X005 calls it each frame, as void) */
LIB(X1BTL302, 0x0605E38C) void sc_cb_bob(u8 *o)
{
    volatile s16 *ph = (s16 *)(o + 104);

    MEM32(o + 32) = s1st_cos(ph[0]) / 8 + 0x10000;
    MEM32(o + 16) = s1st_sin(ph[1]) * 4 + 0x200000;
    ph[0] += 0x2D8;
    ph[1] += 0x222;
}

/* the scene's set-up: the scenery table, the model objects, the object lists, the scenery tags (the map's), the
 * wavy lines (0x189, 12), X006's hooks, the light; entered by entry 4 or in the battle (game state +0x18), the
 * scene's gouraud table and light colours put, the palette shifted (-4, -6, -16) and the gouraud rebuilt (flag 0x111
 * for a frame) */
LIB(X1BTL302, 0x0605E410) void sc_scene_init(void)
{
    u8 *l;
    s32 k;
    u16 v;

    sc_map_header = *(u8 **)MEM32(0x00290000);
    if ((sc_map_header[0] & 2) && !(sc_map_header[0] & 0x80)) {
        sc_scenery_main = (u8 *)0x060A000C;
        sc_scenery_main_count = MEMS16(0x060A0008);
    } else {
        sc_scenery_main = (u8 *)0x0029210C;
        sc_scenery_main_count = MEMS16(0x00292108);
    }
    sc_mobjs_init();
    sc_lists_start(sc_lists_302);
    sc_scenery_tags((s8)MEMS16(MEM32(sc_map_header + 12) + 12));
    sc_wave_make(0x189, 0xC0000);
    x006_set_hooks(sc_hooks_302);
    sc_light_fetch();
    if (MEMS16(GS + 0x12) != 4 && MEMS16(GS + 0x18) == 0)
        return;
    l = x006_e29();
    for (k = 0; k <= 31; k++) {
        v = sc_gouraud_302[k];
        MEM16(l + 38 + k * 2) = v;
        x006_gouraud_set((s16)k, v);
    }
    MEM16(l + 32) = sc_light_302[0];
    MEM16(l + 34) = sc_light_302[1];
    sc_palette_shift(-4, -6, -16);
    x002_flag_set(0x111);
    s1st_wait_frames(1);
    x002_flag_clear(0x111);
}

/* the whole 64 x 64 range map `map` marked (X012 export 3) */
LIB(X1BTL302, 0x06061118) void sc_range_fill(u8 *map)
{
    s16 x, y;

    for (y = 0; y <= 63; y++)
        for (x = 0; x <= 63; x++)
            x012_range_cell_set(map, x, y);
}

/* the units on the cells around `unit` at distances rmin + 1 .. r (a diamond) listed in out (-1 ends; out may be 0)
 * and those cells marked in map (if any); their count. r 15 instead clears the ring from 2 to rmin in a map marked
 * whole first, and lists nothing: then the original returns (and ends out at) a stack word it never set, here 0 */
LIB(X1BTL302, 0x06061160) s32 sc_diamond_units(s32 unit, s32 r, s32 rmin, s16 *out, u8 *map)
{
    s16 found[74];
    u8 *rec;
    s32 ring = 0, res = 0, x, y, w, i, n = 0, v;
    s16 cx, cy;

    rmin = (s16)rmin;
    rec = (u8 *)x002_get_unit_record((s16)unit);
    r = (s16)r;
    if (r == 15) {
        ring = 1;
        r = rmin;
        rmin = 1;
        sc_range_fill(map);
    }
    for (y = (s16)-r; y <= r; y = (s16)(y + 1)) {
        w = (s16)(r - (y < 0 ? -y : y));
        for (x = (s16)-w; x <= w; x = (s16)(x + 1)) {
            if ((x < 0 ? -x : x) + (y < 0 ? -y : y) <= rmin)
                continue;
            cx = rec[0x7C] + x;
            cy = rec[0x7E] + y;
            v = (s16)x012_occ_get(cx, cy);
            if (v != 0xFF)
                found[n] = v, n = (s16)(n + 1);
            if (map) {
                if (ring == 1)
                    x012_range_cell_clear(map, cx, cy);
                else
                    x012_range_cell_set(map, cx, cy);
            }
        }
    }
    if (!ring) {
        for (i = 0; i < n; i = (s16)(i + 1))
            if (out)
                out[i] = found[i];
        res = n;
    }
    out[res] = -1;
    return res;
}
