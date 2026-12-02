/* Functions two scene files share (or three, sc_light_pillar), from batch scn_06 (X1BTL319-325): each written from
 * its first file's copy, linked into the partner's at its own addresses (tools/decomp/scenes.py).
 *
 * Most are a battle scene's set-up: the map's header kept, the scenery records (the copy at 0x060A0000 when the map
 * streams, else in place), the model objects and the object lists started, X006's hooks, the scenery's tags; then
 * the scenery's own draws (X006 hooks: the view window's 64 block places (P3, not P4's one-quad models) through X006's pointers (0x06048960; 0x0604AD00 on the Saturn) and the polygon map's 150 blocks at
 * 0x002BFA98, each with its model, drawn when on screen), a wave or the light drifting, and X1BTL324's monster
 * swap (one unit takes another's place, stats and orders). */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x18, +0x101 the front */
#define FADE_BLOCK          0x06023AF0                  /* the scene system's fade block (+4 its length) */
#define SGL_IDLE            (!MEM8(0x060FFC13))         /* SGL's busy byte clear */
#define MPD_HEADER          MEM32(0x00290000)           /* the streamed map's header */
#define MPD_TILES           0x0029210C                  /* its scenery records, in place */
#define MPD_TILE_COUNT      MEMS16(0x00292108)
#define MPD_TILES_COPY      0x060A000C                  /* the copy a streaming map uses */
#define MPD_TILE_COUNT_COPY MEMS16(0x060A0008)
#define QUADS               X006_WIN_PLACES                  /* the view window's block places (X006's P3 window, not P4's one-quad models): 64 x 10 bytes {s16 on, x, y, z, ?} */
#define QUAD_MODELS         X006_WIN_MODELS                  /* their models, 20 bytes each */
#define BLOCKS              0x002BFA98                  /* the polygon map's blocks: 150 x 8 bytes {s16 on, x, y, z} */
#define BLOCK_ATTRS         0x002BE7D8                  /* their attributes, 12 bytes each */
#define BLOCK_MODELS        0x002BEEE0                  /* their models, 20 bytes each */

#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))          /* SGL's slSin */
#define s1st_cos            CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's slCos */
#define s1st_rot_x          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_rot_z          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_09D28          CALLF(FN1ST(0x06009D28), void, (void))
#define s1st_on_screen      CALLF(FN1ST(0x0600C91C), s32, (s32 *, s32))   /* a point and radius on screen: < 0 off it */
#define s1st_CD5C           CALLF(FN1ST(0x0600CD5C), void, (s32))
#define s1st_DEC0           CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s1st_E06C           CALLF(FN1ST(0x0600E06C), void, (s32))
#define s1st_tex_addr       CALLF(FN1ST(0x06013BEC), u32, (s32))          /* texture handle i's VRAM address */
#define s1st_dsp_job_new    CALLF(FN1ST(0x06015174), s32, (u32, u32, u32, u32))    /* (program, params, callback, period) */
#define s1st_dsp_job_chain  CALLF(FN1ST(0x060152A0), s32, (u32, u32, u32))         /* a job chained after the last one */
#define s1st_153D8          CALLF(0x060153D8, void, (void))
#define s1st_153F0          CALLF(0x060153F0, void, (void))
#define s1st_mtx_push       CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_mtx_pop        CALLF(0x06015650, void, (void))        /* the matrix popped */
#define s1st_model_draw     CALLF(FN1ST(0x06015740), void, (u32))         /* a polygon model drawn (slPutPolygon) */
#define x006_set_hooks      CALLF(0x06043D24, void, (const void *))    /* X006 export 3: {index, function} until -1 */
#define x006_gouraud_build  CALLF(0x06043D84, void, (void))        /* export 11 */
#define x006_map_get_block  CALLF(0x06043D90, u8 *, (s32, s32))    /* export 12: the block at cell (x, y) / 32 */
#define x006_stream_busy    CALLF(0x06043DA8, s32, (void))         /* export 14 */
#define x006_light_set_vec  CALLF(0x06043E44, void, (s32, s32, s32))   /* export 27 */
#define x006_light_get      CALLF(0x06043E5C, u8 *, (void))        /* export 29: the light (+0 x, y, z, +12 s16) */
#define x006_e33            CALLF(0x06043E8C, void, (void))        /* export 33 */

/* the map's header kept, its scenery records' address and count (the copy at 0x060A0000 when the header has bit 1
 * without bit 7, else in place) */
#define MAP_HEADER_KEEP(hdr, tiles, count) do { \
        u8 *h_ = *(u8 **)MPD_HEADER; \
        (hdr) = h_; \
        if ((*h_ & 0x82) == 2) { \
            (tiles) = (u8 *)MPD_TILES_COPY; \
            (count) = MPD_TILE_COUNT_COPY; \
        } else { \
            (tiles) = (u8 *)MPD_TILES; \
            (count) = MPD_TILE_COUNT; \
        } \
    } while (0)
/* the scenery's tags from the header's +12 record (its +12 byte) */
#define HEADER_TAGS(hdr)    sc_scenery_tags((s8)MEM16(MEM32((hdr) + 12) + 12))

LIBSYM(X1BTL319, 0x060669E0) extern s16 sc_tile_count;
LIBSYM(X1BTL319, 0x060669E4) extern u8 *sc_tiles;
LIBSYM(X1BTL319, 0x060669E8) extern u8 *sc_map_header;
LIBSYM(X1BTL319, 0x06063524) extern SceneList sc_lists_main[];     /* the scene's object lists */
LIBSYM(X1BTL319, 0x0606363C) extern SceneList sc_lists_front4[];   /* the same on the fourth front */
LIBSYM(X1BTL319, 0x06063718) extern const u8 sc_hooks_front4[];    /* X006 hooks there */
LIBSYM(X1BTL319, 0x06063730) extern s8 sc_blocks_dirty;            /* frames the blocks' attributes are refetched */
LIBSYM(X1BTL319, 0x06060760) extern void sc_mobjs_init(void);
LIBSYM(X1BTL319, 0x060607E0) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL319, 0x0606086C) extern void sc_lists_frame(void);
LIBSYM(X1BTL319, 0x06060AF4) extern u32 sc_obj_get(s32 id);
LIBSYM(X1BTL319, 0x0605FAAC) extern void sc_model_draw(u32 model, const s32 *pos, const s32 *scale, const s16 *ang);

LIBSYM(X1BTL320, 0x06062C3C) extern SceneList sc_lists_a[];
LIBSYM(X1BTL320, 0x06062C78) extern s32 sc_light_vz;               /* the light's direction, drifting */
LIBSYM(X1BTL320, 0x06062C7C) extern s32 sc_light_vy;
LIBSYM(X1BTL320, 0x06062C80) extern s32 sc_light_vx;
LIBSYM(X1BTL320, 0x06062C84) extern const u8 sc_hooks_a[];
LIBSYM(X1BTL320, 0x060643E0) extern u8 sc_pillar_model[];          /* sc_light_pillar's model (PDATA) */
LIBSYM(X1BTL320, 0x06064488) extern u8 *sc_map_header;
LIBSYM(X1BTL320, 0x06064490) extern s16 sc_tile_count;
LIBSYM(X1BTL320, 0x06064494) extern u8 *sc_tiles;
LIBSYM(X1BTL320, 0x06064700) extern s32 sc_wave_out2[512];         /* the line scroll with the wave */
LIBSYM(X1BTL320, 0x06064F00) extern s32 sc_wave_tbl2[512];         /* the wave */
LIBSYM(X1BTL320, 0x06065950) extern u8 sc_pillar_attrs[];          /* its 10 polygons' attributes (12 bytes) */
LIBSYM(X1BTL320, 0x060659D0) extern s32 sc_pillar_pts[];           /* its 40 points (x, y, z) */
LIBSYM(X1BTL320, 0x06065BB0) extern u8 sc_pillar_polys[];          /* its 10 polygons (20 bytes) */
LIBSYM(X1BTL320, 0x0605F234) extern void sc_mobjs_init(void);
LIBSYM(X1BTL320, 0x0605F2B4) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL320, 0x0605F8F8) extern void sc_scenery_tags(s32 v);

LIBSYM(X1BTL322, 0x06061C28) extern SceneList sc_lists_c[];
LIBSYM(X1BTL322, 0x060642E0) extern s16 sc_tile_count;
LIBSYM(X1BTL322, 0x060642E4) extern u8 *sc_tiles;
LIBSYM(X1BTL322, 0x060642E8) extern u8 *sc_map_header;
LIBSYM(X1BTL322, 0x0605E594) extern void sc_palette_shift(s32 dr, s32 dg, s32 db);
LIBSYM(X1BTL322, 0x0605EF1C) extern void sc_mobjs_init(void);
LIBSYM(X1BTL322, 0x0605EF9C) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL322, 0x0605F5E0) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL322, 0x0605FA2C) extern void sc_light_fetch(void);

LIBSYM(X1BTL323, 0x06062CD0) extern SceneList sc_lists_d[];
LIBSYM(X1BTL323, 0x06062D20) extern SceneList sc_lists_d4[];       /* on the fourth front */
LIBSYM(X1BTL323, 0x06062D40) extern const u8 sc_hooks_d[];
LIBSYM(X1BTL323, 0x06066030) extern s16 sc_tile_count;
LIBSYM(X1BTL323, 0x06066034) extern u8 *sc_tiles;
LIBSYM(X1BTL323, 0x06066038) extern u8 *sc_map_header;
LIBSYM(X1BTL323, 0x0606041C) extern void sc_mobjs_init(void);
LIBSYM(X1BTL323, 0x0606049C) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL323, 0x06061180) extern void sc_wave_make(s32 amp, s32 n);
LIBSYM(X1BTL323, 0x0606127C) extern void sc_scenery_tags(s32 v);

LIBSYM(X1BTL324, 0x06061504) extern SceneList sc_lists_e[];
LIBSYM(X1BTL324, 0x0606152C) extern const u8 sc_hooks_e[];
LIBSYM(X1BTL324, 0x0606153C) extern s32 sc_light_pos[3];           /* where sc_light_place puts the matrix */
LIBSYM(X1BTL324, 0x060636D0) extern u8 sc_drops_job[];             /* the DSP jobs' parameter blocks */
LIBSYM(X1BTL324, 0x060636F8) extern u8 sc_drops_job_b[];           /* +48 its VDP1 slot, +60 the next block */
LIBSYM(X1BTL324, 0x06063764) extern u32 sc_drops_slot;
LIBSYM(X1BTL324, 0x06063770) extern u8 sc_drops_job2[];
LIBSYM(X1BTL324, 0x06063798) extern u8 sc_drops_job2_b[];          /* +48 its VDP1 slot */
LIBSYM(X1BTL324, 0x06063848) extern u16 sc_drops_ramp[256];        /* two colour ramps of 128 */
LIBSYM(X1BTL324, 0x06064E88) extern u32 sc_drops_tex[42];          /* 7 textures {addr, slot, src, size, 3, 1} */
LIBSYM(X1BTL324, 0x06064FB0) extern s16 sc_tile_count;
LIBSYM(X1BTL324, 0x06064FB4) extern u8 *sc_tiles;
LIBSYM(X1BTL324, 0x06064FB8) extern u8 *sc_map_header;
LIBSYM(X1BTL324, 0x0605E84C) extern void sc_nop(void);
LIBSYM(X1BTL324, 0x0605F248) extern void sc_mobjs_init(void);
LIBSYM(X1BTL324, 0x0605F2C8) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL324, 0x0605F5DC) extern u32 sc_obj_get(s32 id);
LIBSYM(X1BTL324, 0x0605F90C) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL324, 0x06060FF4) extern void sc_mesh_drops(u8 *m, s32 mode);

LIBSYM(X1BTL325, 0x06063710) extern SceneList sc_lists_f[];
LIBSYM(X1BTL325, 0x06063744) extern const u8 sc_hooks_f[];
LIBSYM(X1BTL325, 0x0606376C) extern s8 sc_blocks_dirty;
LIBSYM(X1BTL325, 0x06065C00) extern s16 sc_tile_count;
LIBSYM(X1BTL325, 0x06065C04) extern u8 *sc_tiles;
LIBSYM(X1BTL325, 0x06065C08) extern u8 *sc_map_header;
LIBSYM(X1BTL325, 0x0605F6E4) extern void sc_model_draw(u32 model, const s32 *pos, const s32 *scale, const s16 *ang);
LIBSYM(X1BTL325, 0x060603B4) extern void sc_mobjs_init(void);
LIBSYM(X1BTL325, 0x06060434) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL325, 0x0606097C) extern void sc_wave_make(s32 amp, s32 n);
LIBSYM(X1BTL325, 0x06060A78) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL325, 0x06060EC4) extern void sc_light_fetch(void);

void sc_btl_setup_319(void);
void sc_wave_build2(s32 amp, s32 freq);
void sc_wave_add2(void);
void sc_gate_place(void);
s16 sc_monster_of(s16 unit);
u8 *sc_rec_restore(u8 *rec);
void sc_drops_ramps(void);

/* the one-quad models on screen drawn (X006 hook), those whose place passes keep(rec) */
#define QUADS_DRAW(keep) do { \
        s32 pos[3], scale[3], c[3], k; \
        s16 ang[3]; \
        s16 *rec = (s16 *)QUADS; \
        u32 model = QUAD_MODELS; \
        if (x002_flag_test(0x111) == 1) \
            x006_gouraud_build(); \
        scale[0] = scale[1] = scale[2] = 0x10000; \
        ang[0] = ang[1] = ang[2] = 0; \
        for (k = 0; k <= X006_NLAST; k++, model += 20, rec += 5) { \
            if (rec[0] < 0 || !(keep)) \
                continue; \
            c[0] = pos[0] = rec[1] << 16; \
            c[1] = rec[2] << 16; \
            c[2] = pos[2] = rec[3] << 16; \
            pos[1] = 0; \
            if (s1st_on_screen(c, 0xB40000) >= 0) \
                sc_model_draw(model, pos, scale, ang); \
        } \
    } while (0)

/* the polygon map's blocks on screen drawn (X006 hook), those whose place passes keep(rec); while sc_blocks_dirty
 * counts down (set when the map streams) each block's attributes are fetched again from X006's block first: its
 * texture (0xFF: none, 0x7F the 0x7FFF one; flat colour 0xBDEF with header bit 3) */
#define BLOCKS_DRAW(keep) do { \
        s32 pos[3], scale[3], k; \
        s16 ang[3]; \
        u8 lit = sc_map_header[1] & 8; \
        s16 *rec = (s16 *)BLOCKS; \
        u8 *attr = (u8 *)BLOCK_ATTRS, *b; \
        u32 model = BLOCK_MODELS; \
        if (x006_stream_busy()) \
            sc_blocks_dirty = 1; \
        x006_e33(); \
        scale[0] = scale[1] = scale[2] = 0x10000; \
        ang[0] = ang[1] = ang[2] = 0; \
        for (k = 0; k <= 0x95; k++, model += 20, attr += 12, rec += 4) { \
            if (rec[0] < 0 || !(keep)) \
                continue; \
            pos[0] = rec[1] << 16; \
            pos[1] = rec[2] << 16; \
            pos[2] = rec[3] << 16; \
            if (sc_blocks_dirty) { \
                b = x006_map_get_block((s16)(rec[1] / 32), (s16)(rec[3] / 32)); \
                if (!b) \
                    continue; \
                MEM16(attr + 8) = MEM16(b + 8); \
                MEM16(attr + 4) = MEM16(b + 4); \
                MEM16(attr + 10) = MEM16(b + 10); \
                if (MEM16(b + 2) == 0xFF) { \
                    if (MEM16(b + 6) == 0x7FFF) \
                        attr[1] = 0x7F; \
                    else if (lit) { \
                        attr[1] = 0x42; \
                        MEM16(attr + 6) = 0xBDEF; \
                    } \
                } else { \
                    attr[1] = 0x46; \
                    MEM16(attr + 2) = MEM16(b + 2); \
                } \
            } \
            if (s1st_on_screen(pos, 0x500000) >= 0 && MEM16(attr + 2) != 0xFF) \
                sc_model_draw(model, pos, scale, ang); \
        } \
        if (sc_blocks_dirty > 0) \
            sc_blocks_dirty--; \
    } while (0)

/* the scene set up: the map's header, the model objects, the object lists (on the fourth front its own, with X006
 * hooks) */
LIB(X1BTL319, 0x0605F904) void sc_btl_setup_319(void)
{
    MAP_HEADER_KEEP(sc_map_header, sc_tiles, sc_tile_count);
    sc_mobjs_init();
    if (GS[0x101] == 4) {
        sc_lists_start(sc_lists_front4);
        x006_set_hooks(sc_hooks_front4);
    } else
        sc_lists_start(sc_lists_main);
}

/* header slot 0: the scene set up, its objects each frame (priority 0x100); away from the fourth front objects
 * 0xF6-0x102 shown (+92 cleared; 0xF7-0xFE only before flag 999) */
LIB(X1BTL319, 0x0605F9A8) s32 sc_btl_start_319(void)
{
    sc_btl_setup_319();
    s1st_task_add(sc_lists_frame, 0x100);
    if (GS[0x101] != 4) {
        if (!x002_flag_test(999)) {
            MEM8(sc_obj_get(0xF8) + 92) = 0;
            MEM8(sc_obj_get(0xFA) + 92) = 0;
            MEM8(sc_obj_get(0xF7) + 92) = 0;
            MEM8(sc_obj_get(0xF9) + 92) = 0;
            MEM8(sc_obj_get(0xFD) + 92) = 0;
            MEM8(sc_obj_get(0xFE) + 92) = 0;
            MEM8(sc_obj_get(0xFB) + 92) = 0;
            MEM8(sc_obj_get(0xFC) + 92) = 0;
        }
        MEM8(sc_obj_get(0x100) + 92) = 0;
        MEM8(sc_obj_get(0x101) + 92) = 0;
        MEM8(sc_obj_get(0xFF) + 92) = 0;
        MEM8(sc_obj_get(0x102) + 92) = 0;
        MEM8(sc_obj_get(0xF6) + 92) = 0;
    }
    return 0;
}

/* X006 hook: the one-quad models placed left of x 0x5A0 drawn */
LIB(X1BTL319, 0x0605FBAC) void sc_quads_draw_319(void)
{
    QUADS_DRAW(rec[1] <= 0x5A0);
}

/* X006 hook: the polygon map's blocks left of x 0x5A0 drawn */
LIB(X1BTL319, 0x0605FC88) void sc_blocks_draw_319(void)
{
    BLOCKS_DRAW(rec[1] <= 0x5A0);
}

/* each frame (until flag 0x200): the light's direction drifts (x up by 0x3333 to 0x2000000, y down by 0x9999 to
 * -0x1000000, each wrapping), then the wave added to the line scroll */
LIB(X1BTL320, 0x0605E6B0) void sc_light_drift_320(void)
{
    s32 v;

    if (x002_flag_test(0x200))
        return;
    v = sc_light_vx + 0x3333;
    sc_light_vx = v;
    if (v > 0x2000000)
        sc_light_vx = v - 0x2000000;
    v = sc_light_vy - 0x9999;
    sc_light_vy = v;
    if (v < -0x1000000)
        sc_light_vy = v + 0x1000000;
    x006_light_set_vec(sc_light_vx, sc_light_vy, sc_light_vz);
    sc_wave_add2();
}

/* the scene set up: the map's header, the model objects and lists, the scenery's tags, X006 hooks, the wave
 * (0x51EB, 3.0), 1ST's 0x0600CD5C and 0x0600DEC0 (16), the light's direction and +12 */
LIB(X1BTL320, 0x0605E734) void sc_btl_setup_a(void)
{
    s32 *l;   /* the light: its direction (x, y, z), +12 */

    MAP_HEADER_KEEP(sc_map_header, sc_tiles, sc_tile_count);
    sc_mobjs_init();
    sc_lists_start(sc_lists_a);
    HEADER_TAGS(sc_map_header);
    x006_set_hooks(sc_hooks_a);
    sc_wave_build2(0x51EB, 0x30000);
    s1st_CD5C(16);
    s1st_DEC0(16);
    l = (s32 *)x006_light_get();
    MEM16((u8 *)l + 12) = -40;
    l[2] = 0x2000000;
    l[1] = 0xFF900000;
    l[0] = 0xFF5C0000;
}

/* the line-scroll wave: 512 lines, line k at k x 0x80 plus (k x amp / 512) x sin((k + 1) x freq / 512) */
LIB(X1BTL320, 0x0605E850) void sc_wave_build2(s32 amp, s32 freq)
{
    s32 a = amp / 512, k;
    s16 step = freq / 512, ang = 0;

    for (k = 0; k <= 0x1FF; k++) {
        ang += step;
        sc_wave_tbl2[k] = s1st_slMulFX(k * a, s1st_sin(ang)) + (k << 7);
    }
}

/* the wave added to 1ST's line scroll (0x06023B30) into sc_wave_out2 */
LIB(X1BTL320, 0x0605E8D8) void sc_wave_add2(void)
{
    s32 k;

    for (k = 0; k <= 0x1FF; k++)
        sc_wave_out2[k] = MEMS32(0x06023B30 + 4 * k) + sc_wave_tbl2[k];
}

/* the pillar model drawn at (x, y, z) for a frame */
#define PILLAR_FRAME(x, y, z) do { \
        s1st_mtx_push(); \
        s1st_slTranslate(x, y, z); \
        s1st_model_draw((u32)sc_pillar_model); \
        s1st_wait_frames(1); \
        s1st_mtx_pop(); \
    } while (0)

/* a pillar of light at (x, y, z): a ring of 10 quads of radius r (4 points each, polygon k on points 4k-4k+3) rises
 * from y by dy a frame for 0xA0 units, the screen fades to white (60 frames), the ring's top and bottom turn against
 * each other by dang a frame until 0xCCC apart, then 30 more frames */
LIB(X1BTL320, 0x060625F0) void sc_light_pillar(s32 x, s32 y, s32 z, s32 r, s32 dy, s16 dang)
{
    s32 *p, k, cur;
    s16 ang = 0, twist;
    u8 *poly, *at;

    for (k = 0, p = sc_pillar_pts; k <= 9; k++, p += 12) {
        p[0] = s1st_slMulFX(s1st_cos(ang), r);
        p[1] = 0;
        p[2] = s1st_slMulFX(s1st_sin(ang), r);
        p[3] = p[0]; p[4] = p[1]; p[5] = p[2];
        p[6] = p[0]; p[7] = p[1]; p[8] = p[2];
        p[9] = p[0]; p[10] = p[1]; p[11] = p[2];
        poly = sc_pillar_polys + 20 * k;
        MEM32(poly) = 0;
        MEM32(poly + 4) = 1;
        MEM32(poly + 8) = 0;
        MEM16(poly + 12) = 4 * k;
        MEM16(poly + 14) = 4 * k + 1;
        MEM16(poly + 16) = 4 * k + 2;
        MEM16(poly + 18) = 4 * k + 3;
        at = sc_pillar_attrs + 12 * k;
        at[0] = 1;
        at[1] = 67;
        MEM16(at + 2) = 0;
        MEM16(at + 4) = 0xE8;
        MEM16(at + 6) = 0xEBFF;
        MEM16(at + 8) = 0;
        MEM16(at + 10) = 4;
        ang += 0x1999;
    }
    cur = y;
    do {
        cur -= dy;
        for (k = 0, p = sc_pillar_pts; k <= 9; k++, p += 12) {
            p[1] = cur;
            p[10] = cur;
        }
        PILLAR_FRAME(x, y, z);
    } while (cur >= y - 0xA00000);
    MEM32(FADE_BLOCK + 4) = 60;
    x022_fade_color(0xFF, 0xFF, 0xFF);
    twist = 0;
    do {
        twist += dang;
        ang = -twist;
        for (k = 0, p = sc_pillar_pts; k <= 9; k++, p += 12) {
            p[0] = s1st_slMulFX(s1st_cos(ang), r);
            p[2] = s1st_slMulFX(s1st_sin(ang), r);
            p[3] = p[0];
            p[5] = p[2];
            ang += 0x1999;
        }
        ang = twist;
        for (k = 0, p = sc_pillar_pts; k <= 9; k++, p += 12) {
            p[6] = s1st_slMulFX(s1st_cos(ang), r);
            p[8] = s1st_slMulFX(s1st_sin(ang), r);
            p[9] = p[6];
            p[11] = p[8];
            ang += 0x1999;
        }
        PILLAR_FRAME(x, y, z);
    } while (twist <= 0xCCC);
    for (k = 0; k <= 29; k++)
        PILLAR_FRAME(x, y, z);
}

/* an object's callback: its +8 angle turned by 0x2000 */
LIB(X1BTL321, 0x0605EAE4) void sc_spin_step(u8 *o)
{
    MEM16(o + 8) += 0x2000;
}

/* the scene set up: the map's header, the model objects and lists, the scenery's tags, X006 29's light kept, the
 * palette shifted by the header record's +6, +8, +10 */
LIB(X1BTL322, 0x0605E410) void sc_btl_setup_322(void)
{
    u8 *t;

    MAP_HEADER_KEEP(sc_map_header, sc_tiles, sc_tile_count);
    sc_mobjs_init();
    sc_lists_start(sc_lists_c);
    HEADER_TAGS(sc_map_header);
    sc_light_fetch();
    t = (u8 *)MEM32(sc_map_header + 12);
    sc_palette_shift((s8)MEM16(t + 6), (s8)MEM16(t + 8), (s8)MEM16(t + 10));
}

/* the scene set up: the map's header, the model objects, the lists (on the fourth front its own; elsewhere the
 * wave (0x66, 2.0) and X006 hooks too), the scenery's tags */
LIB(X1BTL323, 0x06060AC8) void sc_btl_setup_323(void)
{
    MAP_HEADER_KEEP(sc_map_header, sc_tiles, sc_tile_count);
    sc_mobjs_init();
    if (GS[0x101] == 4)
        sc_lists_start(sc_lists_d4);
    else {
        sc_lists_start(sc_lists_d);
        sc_wave_make(0x66, 0x200000);
        x006_set_hooks(sc_hooks_d);
    }
    HEADER_TAGS(sc_map_header);
}

/* the scene set up: the map's header, the model objects and lists, X006 hooks, the scenery's tags, 1ST's
 * 0x0600DEC0 (16) and 0x0600E06C (2), the gate's object placed each frame (priority 0x100) */
LIB(X1BTL324, 0x0605E75C) void sc_btl_setup_324(void)
{
    MAP_HEADER_KEEP(sc_map_header, sc_tiles, sc_tile_count);
    sc_mobjs_init();
    sc_lists_start(sc_lists_e);
    x006_set_hooks(sc_hooks_e);
    HEADER_TAGS(sc_map_header);
    s1st_DEC0(16);
    s1st_E06C(2);
    s1st_task_add(sc_gate_place, 0x100);
}

/* the light put at sc_light_pos, turned a quarter about x and z (as lib_field1.c's sc_light_put), once SGL is idle */
LIB(X1BTL324, 0x0605E850) void sc_light_place(void)
{
    x006_light_get();
    s1st_mtx_push();
    s1st_slTranslate(sc_light_pos[0], sc_light_pos[1], sc_light_pos[2]);
    s1st_rot_x(0x4000);
    s1st_rot_z(0x4000);
    s1st_09D28();
    s1st_153F0();
    while (!SGL_IDLE)
        sc_nop();
    s1st_153D8();
    s1st_mtx_pop();
}

/* each frame: object 28 (the gate) at height -16.0, or -16000.0 (out of sight) once flag 0x280 is set */
LIB(X1BTL324, 0x0605E8F4) void sc_gate_place(void)
{
    if (!x002_flag_test(0x280))
        MEM32(sc_obj_get(28) + 16) = 0xFFF00000;
    else
        MEM32(sc_obj_get(28) + 16) = 0xC1800000;
}

/* X012 hook 44 (unit-id remap): a monster's id stays; a character's becomes the monster that took its place
 * (sc_monster_of), if one did */
LIB(X1BTL324, 0x060601AC) s32 sc_unit_remap(s16 unit)
{
    s16 m;

    if (unit <= 127) {
        m = sc_monster_of(unit);
        if (m != -1)
            return m;
    }
    return unit;
}

/* unit a takes b's place on the field: its position, AI word, orders (+0x45-0x47, +0x52), group and placement
 * (+0x97-0x99), +0x80, stats from its base values (sc_rec_restore), statuses cleared; b remembers a (+8) and leaves */
LIB(X1BTL324, 0x060603D0) s32 sc_unit_take_place(s16 a, s16 b)
{
    u8 *ra = (u8 *)x002_get_unit_record(a);
    u8 *rb = (u8 *)x002_get_unit_record(b);

    ra[0x7C] = rb[0x7C];
    ra[0x7E] = rb[0x7E];
    ra[0x7D] = 0;
    MEM32(ra + 0x74) = MEM32(rb + 0x74);
    ra[0x45] = rb[0x45];
    ra[0x46] = rb[0x46];
    ra[0x47] = rb[0x47];
    ra[0x52] = rb[0x52];
    ra[0x98] = rb[0x98];
    ra[0x99] = rb[0x99];
    ra[0x97] = rb[0x97];
    ra[0xA5] = 0;
    MEM16(ra + 0x80) = MEM16(rb + 0x80);
    ra[0x96] = 1;
    sc_rec_restore(ra);
    ra[0x9B] = 0;
    ra[0x9C] = 0;
    ra[0x9D] = 0;
    ra[0x9E] = 0;
    ra[0x9F] = 0;
    ra[0xA0] = 0;
    ra[0xA1] = 0;
    ra[0xA2] = 0;
    ra[0xA3] = 0;
    ra[0xA4] = 0;
    ra[0xA6] = 0;
    ra[0xA7] = 0;
    ra[0xA8] = 0;
    ra[0xA9] = 0;
    rb[8] = a;
    rb[0x98] = 0;
    rb[0x99] = 0;
    x002_unit_recalc(a);
    return 0;
}

/* a unit record's current stats from its base ones: HP (+0x82 from +0x10, at least 1), MP and the others
 * (+0x84-0x8C from +0x12, +0x14-0x1B), +0x8D-0x94 from +0x1C-0x23 */
LIB(X1BTL324, 0x0606052C) u8 *sc_rec_restore(u8 *rec)
{
    s16 k;

    if (MEMS16(rec + 16) <= 0)
        MEM16(rec + 16) = 1;
    MEM16(rec + 0x82) = MEM16(rec + 16);
    rec[0x84] = rec[0x12];
    rec[0x85] = rec[0x14];
    rec[0x86] = rec[0x15];
    rec[0x87] = rec[0x16];
    rec[0x88] = rec[0x17];
    rec[0x89] = rec[0x18];
    rec[0x8A] = rec[0x19];
    rec[0x8B] = rec[0x1A];
    rec[0x8C] = rec[0x1B];
    for (k = 0; k <= 7; k++)
        rec[0x8D + k] = rec[0x1C + k];
    return rec;
}

/* the monster (0x80-0xBB) whose +8 names unit (0xFF: none), or -1 */
LIB(X1BTL324, 0x060605D4) s16 sc_monster_of(s16 unit)
{
    s16 k;
    u8 id;

    for (k = 0; k <= 59; k++) {
        id = ((u8 *)x002_get_unit_record(k + 0x80))[8];
        if (id != 0xFF && id == (u8)unit)
            return k + 0x80;
    }
    return -1;
}

/* two colour ramps of 128 (RGB555): the first blue-green brightening with k / 4, the second from black after 64
 * (red / 6, green / 3, blue / 4) */
LIB(X1BTL324, 0x06060D78) void sc_drops_ramps(void)
{
    s32 row, k, r, g, b, v;
    u16 *o = sc_drops_ramp;

    for (row = 0; row <= 1; row++, o += 128)
        for (k = 0; k <= 127; k++) {
            if (row == 0) {
                b = k / 4 + 14;
                if (b > 31)
                    b = 31;
                r = k / 4 + 10;
                if (r > 31)
                    r = 31;
                g = k / 4 + (k & 1) + 13;
                if (g > 31)
                    g = 31;
            } else {
                v = k - 64;
                if (v < 0)
                    v = 0;
                r = v / 6;
                g = (v + 4) / 3;
                if (g > 31)
                    g = 31;
                b = v / 4;
                if (b > 31)
                    b = 31;
            }
            o[k] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
        }
}

/* one of sc_drops_tex's textures: its VRAM address, slot, source, size, 3, 1 */
#define DROPS_TEX(i, slot, tex, src, size) do { \
        sc_drops_tex[6 * (i) + 1] = (slot); \
        sc_drops_tex[6 * (i)] = s1st_tex_addr(tex); \
        sc_drops_tex[6 * (i) + 2] = (src); \
        sc_drops_tex[6 * (i) + 3] = (size); \
        sc_drops_tex[6 * (i) + 4] = 3; \
        sc_drops_tex[6 * (i) + 5] = 1; \
    } while (0)

/* the drops' graphics: three VDP1 slots (64 x 64, 32 x 32, 32 x 24), two DSP job chains running sc_mesh_drops, the
 * colour ramps, seven textures, their jobs chained */
LIB(X1BTL324, 0x06061124) void sc_drops_init(void)
{
    u32 k;

    MEM32(sc_drops_job_b + 48) = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 64, 64, 1, 0, 16);
    sc_drops_slot = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 32, 32, 1, 0, 16);
    s1st_dsp_job_new(17, (u32)sc_drops_job, (u32)sc_mesh_drops, 1);
    s1st_dsp_job_chain(34, (u32)sc_drops_job_b, 0);
    s1st_dsp_job_chain(34, (u32)sc_drops_job_b + 60, 0);
    MEM32(sc_drops_job2_b + 48) = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 32, 24, 1, 0, 16);
    s1st_dsp_job_new(17, (u32)sc_drops_job2, (u32)sc_mesh_drops, 1);
    s1st_dsp_job_chain(34, (u32)sc_drops_job2_b, 0);
    sc_drops_ramps();
    DROPS_TEX(0, MEM32(sc_drops_job_b + 48), 19, s1st_tex_addr(18), 0x1000);
    DROPS_TEX(1, sc_drops_slot, 20, s1st_tex_addr(4), 0x400);
    DROPS_TEX(2, sc_drops_slot, 21, s1st_tex_addr(5), 0x400);
    DROPS_TEX(3, sc_drops_slot, 22, s1st_tex_addr(6), 0x400);
    DROPS_TEX(4, sc_drops_slot, 23, s1st_tex_addr(7), 0x400);
    DROPS_TEX(5, MEM32(sc_drops_job2_b + 48), 24, s1st_tex_addr(13) + 0x200, 0x300);
    DROPS_TEX(6, MEM32(sc_drops_job2_b + 48), 25, s1st_tex_addr(14) + 0x200, 0x300);
    for (k = 0; k <= 6; k++)
        s1st_dsp_job_chain(51, (u32)&sc_drops_tex[6 * k], 0);
}

/* an object's callback: its height (+28, +32) bobs about +84 with cos(+104) / 16, +104 stepping 0x2D8 */
LIB(X1BTL325, 0x0605E21C) void sc_bob_step(u8 *o)
{
    s32 v = MEM32(o + 84) + s1st_cos(MEMS16(o + 104)) / 16;

    MEM32(o + 28) = v;
    MEM32(o + 32) = v;
    MEM16(o + 104) += 0x2D8;
}

/* the scene set up: the map's header, the model objects and lists, X006 hooks, the scenery's tags, X006 29's light
 * kept, 1ST's 0x0600DEC0 (1) when game state +0x18 is 0, the wave (0x66, 2.0) */
LIB(X1BTL325, 0x0605F5E0) void sc_btl_setup_325(void)
{
    MAP_HEADER_KEEP(sc_map_header, sc_tiles, sc_tile_count);
    sc_mobjs_init();
    sc_lists_start(sc_lists_f);
    x006_set_hooks(sc_hooks_f);
    HEADER_TAGS(sc_map_header);
    sc_light_fetch();
    if (MEMS16(GS + 0x18) == 0)
        s1st_DEC0(1);
    sc_wave_make(0x66, 0x200000);
}

/* X006 hook: the one-quad models placed within 0x4A0 in x and z drawn */
LIB(X1BTL325, 0x0605F7E4) void sc_quads_draw_325(void)
{
    QUADS_DRAW(rec[1] <= 0x4A0 && rec[3] <= 0x4A0);
}

/* X006 hook: the polygon map's blocks within 0x4A0 in x and z drawn */
LIB(X1BTL325, 0x0605F8C4) void sc_blocks_draw_325(void)
{
    BLOCKS_DRAW(rec[1] <= 0x4A0 && rec[3] <= 0x4A0);
}
