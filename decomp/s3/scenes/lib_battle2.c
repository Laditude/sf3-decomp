/* The scene library: shared battle-scene code, part 2 (S3 scene files X1BTL309-330, X1BTL91, X1BTLAHL, X1ATBTL2 and
 * the field scenes that link the same objects; tools/decomp/scenes.py).
 *
 * Helpers the battle scenes hand to X007/X012 through their header slots (AI hooks: rings of units around a cell,
 * the AI points on the leader), cutscene brackets inside a battle (X022 loaded over X012, then back), object
 * callbacks (bobbing, following), and the lit scenery some scenes draw themselves (their records like X006's
 * scenery: 8 level-of-detail models, s16 x, y, z at +32, turn +38..+42, scale +44, s16 +56, flags +58, 60 bytes),
 * and the fairy of battles 330-339 (its gifts, hints and sparkles).
 *
 * Held back (LIB_HELD, inside #if 0, as in lib_battle1.c): sc_gift2 and sc_gift3, whose start scenes.py's finder
 * misses by 2 bytes (the word before each is the low half of the literal 0x0602A36C, which reads as a branch, so the
 * first push is taken for a delay slot and the batch's clusters start at the second: X1BTL330 0x0605E5A2 and
 * 0x0605E73E). Checked with _in_delay_slot() ignoring words inside a literal pool: both fit their slots and funcdiff
 * finds them equal. The batch's three other such clusters are copies of functions written elsewhere, which they join
 * once the finder is fixed: X1BTL309 0x0606245A of lib_field2.c's sc_cb_follow (X1BTL309's starts at 0x06062458),
 * X1BTL312 0x0605E91E of lib_battle1.c's sc_force_has_item (at 0x0605E91C), X1BTL325 0x0605F4FE of sc_light_sway
 * below (at 0x0605F4FC). The batch's X1BTL311 0x06064778 is no function: a table of s16 the scene reads (its first
 * word 0x002B reads as rte). */
#include "scene.h"


#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_cos            CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's cosine (16.16) */
#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))          /* SGL's slSin */
#define s1st_memcpy         CALLF(0x06020F08, void, (void *, const void *, u32))
#define s1st_DEC0           CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s1st_170DC          CALLF(FN1ST(0x060170DC), void, (u8 *))        /* a model drawn */
#define s1st_mtx_push      CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_mtx_pop        CALLF(0x06015650, void, (void))        /* the matrix popped */
#define s1st_mtx_unit       CALLF(0x0601568A, void, (s32))         /* the matrix reset (identity) */
#define s1st_mtx_get        CALLF(FN1ST(0x0600A274), void, (s32 *))       /* the matrix stored */
#define s1st_mtx_load       CALLF(FN1ST(0x0600CC60), void, (s32 *))       /* the matrix loaded */
#define s1st_on_screen      CALLF(FN1ST(0x0600C91C), s32, (s32 *, s32))   /* a point and radius on screen: < 0 off it */
#define s1st_light_dir      CALLF(FN1ST(0x06009CC8), void, (s32 *))       /* the light's direction (through the matrix) */
#define s1st_16CE6          CALLF(0x06016CE6, void, (u32))         /* the Gouraud table at a VDP1 slot (/ 8) */
#define s1st_16D00          CALLF(0x06016D00, void, (void))
#define s1st_model_draw     CALLF(FN1ST(0x06015740), void, (u32))         /* a polygon model drawn (slPutPolygon) */
#define s1st_gouraud_fill   CALLF(0x060135AC, void, (s32, u16 *))  /* a Gouraud table built from a colour */
#define x006_light_set_vec  CALLF(0x06043E44, void, (s32, s32, s32))   /* X006 export 27 */
#define x006_light          CALLF(0x06043E5C, u8 *, (void))        /* X006 export 29: the light record */
#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 / X008 export 1: a unit's object */
#define x022_sprites_free   CALLF(0x06070468, void, (void))        /* X022 export 94: every loaded sprite freed */

#define CAMERA_POS          0x06023AE0          /* the scene camera's position and target (s32[3] each) */
#define CAMERA_AT           0x06023AD0
#define CAMERA_ROLL         0x06023A1C          /* s16 */

/* in-file data and the scene functions these call */
LIBSYM(X1ATBTL2, 0x060612C4) extern u32 sc_go_script[];          /* a walk script: words 1-3 the place */
LIBSYM(X1BTL309, 0x06062600) extern u8 sc_fx_script_b[];         /* the effect object's script */
LIBSYM(X1BTL309, 0x06062614) extern u8 sc_fx_script_a[];         /* the unit's script while it shows */
LIBSYM(X1BTL309, 0x060628E0) extern u8 sc_cut_actors[];          /* the cutscene's actor table */
LIBSYM(X1BTL309, 0x060629A0) extern u8 sc_cut_sprites[];         /* its sprite list */
LIBSYM(X1BTL309, 0x0605ECD0) extern void sc_cut_body(void);      /* the cutscene itself */
LIBSYM(X1BTL309, 0x06063E44) extern s16 sc_leaders[4];           /* units the AI points follow, by priority */
LIBSYM(X1BTL310, 0x06067AA8) extern u8 *sc_map_header;           /* the map's header (MPD) */
LIBSYM(X1BTL310, 0x06067670) extern u16 sc_tint_pal[256];        /* the tinted palette on its way to colour RAM */
LIBSYM(X1BTL310, 0x060678A0) extern u16 sc_backdrop_pal[256];    /* the backdrop's palette, kept */
LIBSYM(X1BTL310, 0x06067870) extern s16 sc_prop_count;           /* the lit scenery's records */
LIBSYM(X1BTL310, 0x06067AA0) extern u8 *sc_props;
LIBSYM(X1BTL310, 0x06067D20) extern u16 sc_prop_gouraud[128];    /* their Gouraud table (32 x 4 colours) */
LIBSYM(X1BTL310, 0x06067E20) extern s32 sc_view_mtx[12];         /* the camera's matrix, kept each frame */
LIBSYM(X1BTL310, 0x06067E50) extern s32 sc_prop_slot;            /* the Gouraud table's VDP1 slot */
LIBSYM(X1BTL310, 0x06067E58) extern s16 sc_prop_ang_b[2];
LIBSYM(X1BTL310, 0x06067E60) extern s16 sc_prop_ang[3];          /* the light's turn about x, y for the props */
LIBSYM(X1BTL310, 0x06064F80) extern s16 sc_prop_spin;
LIBSYM(X1BTL310, 0x060620C0) extern void sc_colour_shift(s32 dr, s32 dg, s32 db, u16 *c);
LIBSYM(X1BTL310, 0x0606256C) extern void sc_matrix_place2(const s32 *pos, const s32 *scale, const s16 *ang);
LIBSYM(X1BTL310, 0x06061C70) extern u32 sc_obj_get(s32 id);       /* a scene object by id (a dummy if none) */
LIBSYM(X1BTL310, 0x06062D08) extern void sc_line_colours_upload(void);
LIBSYM(X1BTL310, 0x0606707C) extern u8 **sc_btl_tables;          /* the battle's placement tables 1-4 (0: none) */
LIBSYM(X1BTL311, 0x0606232C) extern s16 sc_sway_t;               /* the light's sway: its frame counter */
LIBSYM(X1BTL311, 0x06062330) extern s32 sc_sway_z;
LIBSYM(X1BTL311, 0x06062334) extern s32 sc_sway_x;
LIBSYM(X1BTL311, 0x06064874) extern s32 sc_sway_amp;
LIBSYM(X1BTL311, 0x06065AA4) extern u8 *sc_map_header;
LIBSYM(X1BTL311, 0x060658A0) extern u16 sc_sky_pal[256];         /* the sky's colour ramp */
LIBSYM(X1BTL311, 0x06061118) extern void sc_wave_scroll(s32 speed);
LIBSYM(X1BTL318, 0x060602FC) extern const u16 sc_prop_colours[32];
LIBSYM(X1BTL318, 0x060602CC) extern void sc_line_colours_upload(void);
LIBSYM(X1BTL318, 0x06063B98) extern u8 *sc_map_header;
LIBSYM(X1BTL318, 0x06063D60) extern u16 sc_prop_gouraud[128];
LIBSYM(X1BTL318, 0x06063E90) extern s32 sc_prop_slot;
LIBSYM(X1BTL318, 0x06063E98) extern s16 sc_prop_ang_b[2];
LIBSYM(X1BTL318, 0x06063FA8) extern s16 sc_prop_ang[3];
LIBSYM(X1BTL320, 0x0605E734) extern void sc_btl_setup_a(void);    /* the scene's own set-up */
LIBSYM(X1BTL320, 0x0605F340) extern void sc_lists_frame(void);
LIBSYM(X1BTL320, 0x0605F8C8) extern void sc_wave_upload(void);
LIBSYM(X1BTL321, 0x0605ED20) extern void sc_btl_setup_b(void);    /* the scene's own set-up */
LIBSYM(X1BTL321, 0x0605FC2C) extern void sc_lists_frame(void);
LIBSYM(X1BTL321, 0x0606067C) extern void sc_light_edit(void);
LIBSYM(X1BTL321, 0x060601B4) extern void sc_wave_upload(void);
LIBSYM(X1BTL321, 0x06065BB0) extern s32 sc_wave_out[512];        /* the line scroll with the wave */
LIBSYM(X1BTL321, 0x060663B0) extern s32 sc_wave_tbl[512];        /* the wave */
LIBSYM(X1BTL326, 0x0605FB48) extern void sc_pulse_step(void);
LIBSYM(X1BTL326, 0x06064BA0) extern s16 sc_pulse_ang;
LIBSYM(X1BTL328, 0x060674C4) extern u8 sc_fx2_script[];          /* the first effect object's script */
LIBSYM(X1BTL328, 0x06067530) extern u8 sc_fx2_end[];             /* both objects' closing script */
LIBSYM(X1BTL329, 0x06060EEC) extern void sc_mobjs_init(void);
LIBSYM(X1BTL329, 0x06060F6C) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL329, 0x06061100) extern u32 sc_obj_get(s32 id);
LIBSYM(X1BTL329, 0x060631FC) extern SceneList sc_lists_b[];      /* the scene's object lists */
LIBSYM(X1BTL329, 0x06063238) extern u8 sc_ring_model[];          /* the ring's polygon model (PDATA) */
LIBSYM(X1BTL329, 0x0606324C) extern s32 sc_ring_spawn;           /* frames to the next part (0 spawns one) */
LIBSYM(X1BTL329, 0x06063250) extern s32 sc_ring_phase;           /* the ring's colour phase (0-20) */
LIBSYM(X1BTL329, 0x06063254) extern s8 sc_ring_tick;
LIBSYM(X1BTL329, 0x06065F30) extern s16 sc_tile_count;           /* the map's scenery records (the scene's copy) */
LIBSYM(X1BTL329, 0x06065F34) extern u8 *sc_tiles;
LIBSYM(X1BTL329, 0x06065F38) extern u8 *sc_map_header;
LIBSYM(X1BTL329, 0x06065FB0) extern u8 *sc_ring_obj;             /* the object the ring follows */
LIBSYM(X1BTL329, 0x06065FC0) extern u8 sc_ring_parts[];          /* 24 parts of 24 bytes: x, y, z, s16 turn, scale, age */
LIBSYM(X1BTL329, 0x06066200) extern s32 sc_ring_d[3];            /* a's step toward b (in 30 steps) */
LIBSYM(X1BTL329, 0x06066210) extern s32 sc_ring_pts[];           /* the ring's 16 points (x, y, z) */
LIBSYM(X1BTL329, 0x060662D0) extern u8 sc_ring_attrs[];          /* its 16 polygons' attributes (12 bytes) */
LIBSYM(X1BTL329, 0x06066390) extern s32 sc_ring_dy;
LIBSYM(X1BTL329, 0x060663A0) extern s32 sc_ring_a[3];            /* the two ends the parts run between */
LIBSYM(X1BTL329, 0x060663AC) extern u8 sc_ring_on;
LIBSYM(X1BTL329, 0x060663B0) extern u8 sc_ring_polys[];          /* its 16 polygons (20 bytes) */
LIBSYM(X1BTL329, 0x060664F0) extern s32 sc_ring_b[3];
LIBSYM(X1BTL329, 0x060664FC) extern s16 sc_ring_step;
LIBSYM(X1BTL330, 0x0605E2C8) extern const char sc_str_gift_a[];   /* debug labels */
LIBSYM(X1BTL330, 0x0605E2D8) extern const char sc_str_gift_b[];
LIBSYM(X1BTL330, 0x0605E5A0) extern void sc_gift2(s32 k, s32 unit);   /* scenario 2's and 3's gifts */
LIBSYM(X1BTL330, 0x0605E73C) extern void sc_gift3(s32 k, s32 unit);
LIBSYM(X1BTL330, 0x0605EF90) extern void sc_glow_task(void);
LIBSYM(X1BTL330, 0x0605F078) extern void sc_glow_copy(void);
LIBSYM(X1BTL330, 0x06061DC4) extern s32 sc_join_ask(s32 who);
LIBSYM(X1BTL330, 0x060625FC) extern u8 sc_fairy_script[];        /* the fairy's leaving script */
LIBSYM(X1BTL330, 0x06062658) extern u8 sc_fairy_cast1[];         /* the fairy cutscene's actors and sprites, */
LIBSYM(X1BTL330, 0x06062688) extern u8 sc_fairy_cast2[];         /* by scenario */
LIBSYM(X1BTL330, 0x060626B8) extern u8 sc_fairy_cast3[];
LIBSYM(X1BTL330, 0x060626E8) extern u8 sc_fairy_spr1[];
LIBSYM(X1BTL330, 0x060626EE) extern u8 sc_fairy_spr2[];
LIBSYM(X1BTL330, 0x060626F4) extern u8 sc_fairy_spr3[];
LIBSYM(X1BTL330, 0x06062748) extern s16 sc_fairy_slot8;          /* the glow texture's slot / 8 */
LIBSYM(X1BTL330, 0x0606274C) extern u8 sc_fairy_model[];         /* one sparkle */
LIBSYM(X1BTL330, 0x06062760) extern u8 sc_fairy_mode;
LIBSYM(X1BTL330, 0x06062764) extern s32 sc_fairy_scale[3];
LIBSYM(X1BTL330, 0x06062770) extern s16 sc_fairy_dir;            /* the ring's radius (t) and its direction */
LIBSYM(X1BTL330, 0x06062772) extern s16 sc_fairy_t;
LIBSYM(X1BTL330, 0x06062774) extern s16 sc_fairy_tick;
LIBSYM(X1BTL330, 0x06065F50) extern s16 sc_fairy_ang[3];
LIBSYM(X1BTL330, 0x06065F58) extern s32 sc_fairy_pos[3];
LIBSYM(X1BTL330, 0x06065FF0) extern s32 sc_fairy_slot;
LIBSYM(X1BTL330, 0x06065FF8) extern s16 sc_fairy_w;
LIBSYM(X1BTL330, 0x06066000) extern s32 sc_fairy_actor;
LIBSYM(X1BTL330, 0x06066008) extern u16 sc_fairy_tex[];          /* the glow texture (8 x 8, 4 words cleared) */
LIBSYM(X1BTL91, 0x0606329C) extern u32 sc_go_script2[];          /* a walk script: words 1-3 the place */
LIBSYM(X1BTLAHL, 0x06065720) extern u8 sc_whirl_model[];         /* the whirl's polygon model (PDATA) */
LIBSYM(X1BTLAHL, 0x060657AC) extern s16 sc_whirl_ang;
LIBSYM(X1BTLAHL, 0x06067800) extern u8 sc_whirl_attrs[];         /* 10 quads' attributes (12 bytes) */
LIBSYM(X1BTLAHL, 0x06067880) extern s32 sc_whirl_pts[];          /* 40 points (x, y, z), 4 a quad */
LIBSYM(X1BTLAHL, 0x06067A60) extern u8 sc_whirl_polys[];         /* 10 quads (20 bytes) */

/* this part's functions called before their definitions */
void sc_gift1(s32 k, s32 unit);
void sc_fairy_start(s32 actor);
void sc_fairy_task(void);
void sc_fairy_glow_start(s32 actor);
void sc_fairy_glow(s32 actor, s32 on, s32 slot);
void sc_ring_task(void);

/* actors[0..n-1] sent to actor 7's place (the walk script's words 1-3), then the last one waited for */
LIB(X1ATBTL2, 0x0605E168) void sc_actors_to_actor7(s32 *actors, s32 n)
{
    u8 *o = (u8 *)x022_actor_get(7);
    s32 k;

    sc_go_script[1] = MEM32(o + 12);
    sc_go_script[2] = MEM32(o + 16);
    sc_go_script[3] = MEM32(o + 20);
    for (k = 0; k < n; k++)
        x022_actor_run_script(actors[k], sc_go_script);
    actors += n;
    x022_actor_wait_script(actors[-1]);
}

/* a unit's effect: its object given script A, then effect object 0x1186 at its place with script B */
LIB(X1BTL309, 0x0605E21C) void sc_unit_effect(s32 unit)
{
    u8 *o = x007_unit_obj(unit), *e;

    if (!o)
        return;
    x005_obj_set_script(o, sc_fx_script_a);
    e = (u8 *)x005_obj_create(0x1186, MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
    if (!e)
        return;
    e[93] = 0;
    e[98] |= 2;
    e[92] |= 0x40;
    x005_obj_set_script(e, sc_fx_script_b);
}

/* a cutscene inside the battle: X022 loaded, faded to black, the scene's actors and sprites, its body, X012 back */
LIB(X1BTL309, 0x0605EC54) s32 sc_battle_cutscene(void)
{
    s1st_file_load(0x1D7, 0);
    s1st_fade_to_black(0x73, 30);
    s1st_fade_wait();
    x002_cutscene_begin();
    x022_sprites_free();
    x022_load_char_sprites(sc_cut_sprites, 0x002D0000);
    x022_cutscene_start(sc_cut_actors);
    sc_cut_body();
    x002_cutscene_end();
    return 0;
}

/* object callback: bobs up and down (y += cos(+104) / 8, the angle +0x300 a frame); 1 */
LIB(X1BTL309, 0x06060218) s32 sc_obj_bob(u8 *o)
{
    s32 c = s1st_cos(MEMS16(o + 104));

    MEMS32(o + 16) += c / 8;
    MEM32(o + 64) = 0x80000000;
    MEMS16(o + 104) += 0x300;
    return 1;
}

/* the units (other than 0x80) on the ring near..far around (x, y), into out; their cells marked in range when given
 * (cleared first); returns the count. The occupancy map is built for unit's front and cleared after */
LIB(X1BTL309, 0x0606198C) s32 sc_ring_units(s32 unit, s32 x, s32 y, s32 far, s32 near, s16 *out, u8 *range)
{
    s16 n = 0, dx, dy, w, cx, cy, id;

    if (range)
        x012_range_clear(range);
    x012_occ_clear();
    x012_occ_build((s16)unit, 3);
    for (dy = -(s16)far; dy <= (s16)far; dy++) {
        w = (s16)far - (dy < 0 ? -dy : dy);
        for (dx = -w; dx <= w; dx++) {
            if ((dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy) < (s16)near)
                continue;
            cx = (s16)x + dx;
            cy = (s16)y + dy;
            id = x012_occ_get(cx, cy);
            if (id != 0xFF && id != 0x80)
                out[n++] = id;
            if (range)
                x012_range_cell_set(range, cx, cy);
        }
    }
    x012_occ_clear();
    return n;
}

/* AI: both AI points on the first living force member of the scene's list of four (mode 15 then 0), else mode 15 */
LIB(X1BTL309, 0x06061D88) void sc_ai_follow_leader(s32 unit)
{
    s16 list[74], n, i, k;
    u8 *rec;

    unit = (s16)unit;
    n = x002_force_list(3, list);
    for (k = 0; k <= 3; k++)
        for (i = 0; i < n; i++)
            if (list[i] == sc_leaders[k]) {
                rec = (u8 *)x002_get_unit_record(list[i]);
                if (*(s16 *)(rec + 0x82) > 0) {
                    x012_ai_set_point(0, rec[0x7C], rec[0x7E]);
                    x012_ai_set_point(1, rec[0x7C], rec[0x7E]);
                    if ((MEM32(rec + 0x74) & 15) == 15)
                        x012_unit_set_ai_mode(unit, 0);
                    return;
                }
            }
    x012_unit_set_ai_mode(unit, 15);
}

/* the light's vector set again from its record */
LIB(X1BTL310, 0x06061F18) void sc_light_reset(void)
{
    s32 *l = (s32 *)x006_light();

    x006_light_set_vec(l[0], l[1], l[2]);
}

/* the map's palette (header +64) tinted by (dr, dg, db) into colour RAM +0xA00 */
LIB(X1BTL310, 0x060621C8) s32 sc_palette_tint(s32 dr, s32 dg, s32 db)
{
    u16 *c = sc_tint_pal;
    s32 k;

    dr = (s8)dr;
    dg = (s8)dg;
    db = (s8)db;
    s1st_dma_copy(sc_tint_pal, MEM32(sc_map_header + 64), 0x200);
    for (k = 0; k <= 0xFF; k++, c++)
        sc_colour_shift(dr, dg, db, c);
    return s1st_dma_copy(0x25F00A00, sc_tint_pal, 0x200);
}

/* the backdrop's palette back into colour RAM +0x600 (unless system byte 0x060FFC13 is set) */
LIB(X1BTL310, 0x0606237C) void sc_backdrop_restore(void)
{
    if (!MEM8(0x060FFC13))
        s1st_dma_copy(0x25F00600, sc_backdrop_pal, 0x200);
}

/* the props' visibility by the camera's octant (vis[k]: octant k faces the camera) */
#define PROPS_VIS(vis, ang)                                                                                         \
    do {                                                                                                            \
        s32 k_;                                                                                                     \
        ang = (s16)s1st_slAtan(MEMS32(CAMERA_POS + 8) - MEMS32(CAMERA_AT + 8), MEMS32(CAMERA_POS) - MEMS32(CAMERA_AT)); \
        for (k_ = 0; k_ <= 7; k_++)                                                                                 \
            vis[k_] = (u16)(k_ * 0x2000 - ang + 0x4CCC) <= 0x9998;                                                  \
    } while (0)

/* the camera's matrix kept */
#define PROPS_VIEW()                                                                                                \
    do {                                                                                                            \
        s1st_mtx_push();                                                                                            \
        s1st_mtx_unit(0);                                                                                           \
        s1st_slLookAt(CAMERA_POS, CAMERA_AT, MEMS16(CAMERA_ROLL));                                                  \
        s1st_mtx_get(sc_view_mtx);                                                                                  \
        s1st_mtx_pop();                                                                                             \
    } while (0)

/* up = the unit z vector through the current matrix (pos the origin's place) */
#define PROPS_UP(pos, up)                                                                                           \
    do {                                                                                                            \
        s1st_slCalcPoint(0, 0, 0, pos);                                                                             \
        s1st_slCalcPoint(0, 0, 0x10000, up);                                                                      \
        up[0] -= pos[0];                                                                                            \
        up[1] -= pos[1];                                                                                            \
        up[2] -= pos[2];                                                                                            \
    } while (0)

/* one prop drawn when on screen: turned (flag 8: about y with the camera too), placed and scaled, its model by depth
 * (>> 23, at most 7), only when flag 16 is clear or its octant (flags & 7) faces the camera */
#define PROP_DRAW(b, pos, rot, rad, ang, vis)                                                                       \
    do {                                                                                                            \
        s32 d_ = s1st_on_screen(pos, rad), lod_, fl_;                                                               \
        if (d_ >= 0) {                                                                                              \
            if (MEMS16(b + 58) & 8)                                                                                 \
                rot[1] += ang;                                                                                      \
            sc_matrix_place2(pos, (s32 *)(b + 44), rot);                                                              \
            lod_ = d_ >> 23;                                                                                        \
            if (lod_ > 7)                                                                                           \
                lod_ = 7;                                                                                           \
            fl_ = MEMS16(b + 58);                                                                                   \
            if (!(fl_ & 16) || vis[fl_ & 7])                                                                        \
                s1st_model_draw(MEM32(b + lod_ * 4));                                                               \
        }                                                                                                           \
    } while (0)

/* each frame: the lit props (sc_props, sc_prop_count records), lit along the map light turned by sc_prop_ang */
LIB(X1BTL310, 0x060625D4) void sc_props_draw(void)
{
    s32 pos[3], up1[3], up2[3], rad, ang, n;
    s16 rot[3];
    s8 vis[8];
    u8 *l, *b;

    rad = MEMS16(sc_map_header + 16) << 17;
    PROPS_VIS(vis, ang);
    PROPS_VIEW();
    l = x006_light();
    s1st_mtx_push();
    s1st_09ADC(MEMS16(l + 34));
    s1st_09A64(MEMS16(l + 32));
    PROPS_UP(pos, up1);
    s1st_mtx_load(sc_view_mtx);
    s1st_09ADC(sc_prop_ang[1]);
    s1st_09A64(sc_prop_ang[0]);
    PROPS_UP(pos, up2);
    s1st_mtx_pop();
    s1st_mtx_push();
    s1st_09ADC(MEMS16(sc_map_header + 48));
    b = sc_props;
    if ((u32)b <= 0x05FFFFFF)
        b = (u8 *)((u32)b | 0x20000000);
    s1st_light_dir(up2);
    s1st_16CE6(sc_prop_slot / 8);
    n = sc_prop_count;
    if (n) {
        do {
            pos[0] = MEMS16(b + 32) << 16;
            pos[1] = MEMS16(b + 34) << 16;
            pos[2] = MEMS16(b + 36) << 16;
            if (MEMS32(b) > 0) {
                rot[0] = MEMS16(b + 38);
                rot[1] = MEMS16(b + 40);
                rot[2] = MEMS16(b + 42);
                s1st_mtx_load(sc_view_mtx);
                s1st_09ADC(MEMS16(sc_map_header + 48));
                PROP_DRAW(b, pos, rot, rad, ang, vis);
            }
            b += 60;
        } while (--n);
    }
    s1st_mtx_pop();
}

/* the same with two lights: props with +56 = 1000 lit along the turned light and the Gouraud table, the others
 * along the map light; the turn about y follows scene object 0xBD's +8 (0 without one), sc_prop_spin += 0x2D8 */
LIB(X1BTL310, 0x06062938) void sc_props_draw2(void)
{
    s32 pos[3], up1[3], up2[3], rad, ang, n;
    s16 rot[3];
    s8 vis[8];
    u8 *l, *b, *o;

    rad = MEMS16(sc_map_header + 16) << 17;
    PROPS_VIS(vis, ang);
    PROPS_VIEW();
    l = x006_light();
    o = (u8 *)sc_obj_get(0xBD);
    sc_prop_spin = o ? MEMS16(o + 8) : 0;
    s1st_mtx_push();
    s1st_09ADC(MEMS16(l + 34));
    s1st_09A64(MEMS16(l + 32));
    PROPS_UP(pos, up1);
    s1st_mtx_load(sc_view_mtx);
    s1st_09ADC((s16)(sc_prop_spin + (s16)0xF000));
    s1st_09A64(sc_prop_ang[0]);
    PROPS_UP(pos, up2);
    s1st_mtx_pop();
    sc_prop_spin += 0x2D8;
    s1st_mtx_push();
    s1st_09ADC(MEMS16(sc_map_header + 48));
    b = sc_props;
    if ((u32)b <= 0x05FFFFFF)
        b = (u8 *)((u32)b | 0x20000000);
    n = sc_prop_count;
    if (n) {
        do {
            pos[0] = MEMS16(b + 32) << 16;
            pos[1] = MEMS16(b + 34) << 16;
            pos[2] = MEMS16(b + 36) << 16;
            if (MEMS32(b) > 0) {
                rot[0] = MEMS16(b + 38);
                rot[1] = MEMS16(b + 40);
                rot[2] = MEMS16(b + 42);
                s1st_mtx_load(sc_view_mtx);
                if (MEMS16(b + 56) == 1000) {
                    s1st_light_dir(up2);
                    s1st_16CE6(sc_prop_slot / 8);
                } else {
                    s1st_light_dir(up1);
                    s1st_16D00();
                }
                s1st_09ADC(MEMS16(sc_map_header + 48));
                PROP_DRAW(b, pos, rot, rad, ang, vis);
            }
            b += 60;
        } while (--n);
    }
    s1st_mtx_pop();
}

/* the props set up: their Gouraud table in a new 16 x 16 VDP1 slot (from colour 0x4210, then 32 entries of a ramp),
 * the light's turn, the colour upload task (sc_line_colours_upload, priority 10) */
LIB(X1BTL310, 0x06062EFC) void sc_props_init(void)
{
    u16 *g;
    s32 k;

    sc_prop_slot = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 16, 16, 2, 0x060B0000, 0);
    s1st_gouraud_fill(0x4210, sc_prop_gouraud);
    for (k = 0; k <= 3; k++) {
        g = sc_prop_gouraud + k;
        g[0] = 0x20A6;
        g[4] = 0x20A6;
        g[8] = 0x20C6;
        g[12] = 0x20C6;
        g[16] = 0x24E7;
        g[20] = 0x24E7;
        g[24] = 0x2507;
        g[28] = 0x2507;
        g[32] = 0x2928;
        g[36] = 0x2928;
        g[40] = 0x2929;
        g[44] = 0x2929;
        g[48] = 0x2D4A;
        g[52] = 0x2D4A;
        g[56] = 0x2D6B;
        g[60] = 0x2D6B;
        g[64] = 0x318C;
        g[68] = 0x318C;
        g[72] = 0x31AD;
        g[76] = 0x31AD;
        g[80] = 0x35CE;
        g[84] = 0x35CE;
        g[88] = 0x35EF;
        g[92] = 0x35EF;
        g[96] = 0x3A10;
        g[100] = 0x3A10;
        g[104] = 0x3A31;
        g[108] = 0x3A31;
        g[112] = 0x3E52;
        g[116] = 0x3E52;
        g[120] = 0x3E73;
        g[124] = 0x3E73;
    }
    sc_prop_ang[0] = (s16)0xFEFD;
    sc_prop_ang[1] = 0x7FD8;
    sc_prop_ang[2] = 0;
    sc_prop_ang_b[0] = (s16)0xFEFD;
    sc_prop_ang_b[1] = 0x7FD8;
    s1st_task_add(sc_line_colours_upload, 10);
}

/* a unit's placement slot (its address + 10): monsters numbered from 0x80 through tables 1-4 (slots with +10 and
 * +12 not negative), guests (+10 = 91) by their character byte +22; 0 if none */
LIB(X1BTL310, 0x06063DB4) u8 *sc_unit_slot(s32 unit)
{
    u8 **tables = sc_btl_tables, *t, *s;
    s16 k, i, n, mon = 0x80;

    unit = (s16)unit;
    for (k = 0; k <= 3; k++) {
        t = tables[k];
        if (!t)
            continue;
        n = *(s16 *)t;
        for (i = 0; i < n; i++) {
            s = t + i * 52;
            if (*(s16 *)(s + 10) > -1 && *(s16 *)(s + 12) > -1) {
                if (*(s16 *)(s + 10) == 91) {
                    if (s[22] == unit)
                        return s + 10;
                } else {
                    if (mon == unit)
                        return s + 10;
                    mon++;
                }
            }
        }
    }
    return 0;
}

/* a unit's home cell from its placement slot (-1, -1 without one) */
LIB(X1BTL310, 0x06063E50) void sc_unit_home(s32 unit, s16 *x, s16 *y)
{
    u8 *s = sc_unit_slot((s16)unit);

    if (!s) {
        *x = -1;
        *y = -1;
    } else {
        *x = *(s16 *)(s + 2);
        *y = *(s16 *)(s + 4);
    }
}

/* each frame: the light swings (1.5 x (1 + cos) on a 90-frame cycle) while drifting along x and z, and the line
 * scroll's wave moves on */
LIB(X1BTL311, 0x0605FDA0) void sc_light_sway(void)
{
    s16 t = sc_sway_t, k;
    s32 a;

    k = t % 90;
    sc_sway_t = t + 1;
    a = s1st_slMulFX(0x18000, s1st_cos((s16)(k * 0x2D8)) + 0x10000);
    sc_sway_amp = a;
    x006_light_set_vec(sc_sway_x, ((MEMS16(sc_map_header + 78) + 6) << 16) - a / 2, sc_sway_z + a);
    sc_sway_z += 0xCCC;
    sc_sway_x += 0x147A;
    if (sc_sway_z > 0x75300000)
        sc_sway_z = 0;
    if (sc_sway_x > 0x75300000)
        sc_sway_x = 0;
    sc_wave_scroll(0x10000);
}

/* the sky's 256-line colour ramp from the light's height (+0x9C) against its +30: light blue above the horizon,
 * darkening over len lines, then dark grey */
LIB(X1BTL311, 0x0605FF88) __attribute__((optimize("no-ivopts"))) void sc_sky_ramp(void)
{
    u8 *l = x006_light();
    u16 *c = sc_sky_pal;
    s32 h, top, len, k, j, r, g, b;

    h = 123 - ((s16)(MEMS32(l + 0x9C) / 65536) - MEMS16(l + 30));
    len = 112;
    if (h >= 0)
        len = h > 0xC4 ? 22 : 88 - h * 66 / 196;
    top = h < 0 ? 0 : h;
    for (k = 0; k <= 0xFF; k++) {
        if (k < h) {
            r = 18;
            g = 26;
            b = 30;
        } else if (k >= top + len || k < top) {
            r = g = b = 8;
        } else {
            j = k - top;
            r = 18 - s1st___sdivsi3(j * 10, len);
            g = 26 - s1st___sdivsi3(j * 18, len);
            b = 30 - s1st___sdivsi3(j * 22, len);
        }
        *c++ = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
}

/* the props set up as sc_props_init, the Gouraud ramp from the scene's 32 colours, the light's turn from the map
 * header's (+8) */
LIB(X1BTL318, 0x0606033C) void sc_props_init2(void)
{
    u16 col[32];
    s16 a0, a1;
    s32 k, j;

    s1st_memcpy(col, sc_prop_colours, 64);
    sc_prop_slot = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 16, 16, 2, 0x060B0000, 0);
    s1st_gouraud_fill(0x4210, sc_prop_gouraud);
    for (k = 0; k <= 31; k++)
        for (j = 0; j <= 3; j++)
            sc_prop_gouraud[4 * k + j] = col[k];
    sc_prop_ang[2] = 0;
    a0 = *(s16 *)MEM32(sc_map_header + 8);
    sc_prop_ang[0] = a0;
    a1 = *(s16 *)(MEM32(sc_map_header + 8) + 2);
    sc_prop_ang[1] = a1;
    sc_prop_ang_b[0] = a0;
    sc_prop_ang_b[1] = a1;
    s1st_task_add(sc_line_colours_upload, 10);
}

/* header slot 0: the scene set up, its objects (priority 0x100) and the wave (0) each frame */
LIB(X1BTL320, 0x0605E81C) s32 sc_btl_start_a(void)
{
    sc_btl_setup_a();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_wave_upload, 0);
    return 0;
}

/* the matrix reset */
LIB(X1BTL320, 0x0605E908) void sc_matrix_unit(void)
{
    s1st_mtx_unit(0);
}

/* header slot 0: the scene set up, its objects and the light editor (priority 0x100) and the wave (0) each frame */
LIB(X1BTL321, 0x0605EE20) s32 sc_btl_start_b(void)
{
    sc_btl_setup_b();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_light_edit, 0x100);
    s1st_task_add(sc_wave_upload, 0);
    return 0;
}

/* the line-scroll wave: 512 lines, line k at k x 0x80 plus (k x amp / 512) x sin((k + 1) x freq / 512) */
LIB(X1BTL321, 0x0605F128) void sc_wave_build(s32 amp, s32 freq)
{
    s32 a = amp / 512, k;
    s16 step = freq / 512, ang = 0;

    for (k = 0; k <= 0x1FF; k++) {
        ang += step;
        sc_wave_tbl[k] = s1st_slMulFX(k * a, s1st_sin(ang)) + (k << 7);
    }
}

/* the wave added to 1ST's line scroll (0x06023B30) into sc_wave_out (r0 0x1FF, which its callers hand on) */
LIB(X1BTL321, 0x0605F1B0) s32 sc_wave_apply(void)
{
    s32 k;

    for (k = 0; k <= 0x1FF; k++)
        sc_wave_out[k] = MEMS32(0x06023B30 + 4 * k) + sc_wave_tbl[k];
    return 0x1FF;
}

/* each frame: the scene's step, then system byte 1 pulses 15-17 with cos(sc_pulse_ang) */
LIB(X1BTL326, 0x0605FAF8) void sc_pulse(void)
{
    sc_pulse_step();
    s1st_set_sys_byte(1, (u16)((s1st_cos(sc_pulse_ang) + 0x8000) / 0x4000 + 15));
}

/* AI action: wait (command 99, target -1), no path */
LIB(X1BTL328, 0x0606333C) void sc_act_wait(s16 *act, s16 *path)
{
    act[0] = 99;
    act[1] = 0;
    act[2] = 0;
    act[3] = 0;
    act[4] = -1;
    path[0] = -1;
    path[1] = -1;
}

/* two effect objects (0x1197 at x, y, z; 0x112C) with sounds 0x24F and 0x250 over 114 frames, then their closing
 * script. The second's y is set to y + 0xFEBC0000 (y unshifted, as the original) */
LIB(X1BTL328, 0x06063A0C) void sc_effect_pair(s32 x, s32 y, s32 z)
{
    u8 *a, *b;

    a = (u8 *)x005_obj_create(0x1197, x << 16, y << 16, z << 16);
    b = (u8 *)x005_obj_create(0x112C, 0, y << 16, 0);
    if (b) {
        b[93] = 0;
        b[97] = 0;
        b[98] |= 2;
        b[92] = 0;
        x005_obj_set_anim(b, 0);
    }
    if (a) {
        a[93] = 0;
        a[97] = 0;
        a[98] |= 2;
        a[92] |= 0x40;
        MEM32(a + 28) = 0x8000;
        MEM32(a + 32) = 0;
        s1st_sound_cmd(0x24F);
        x005_obj_set_script(a, sc_fx2_script);
    }
    s1st_wait_frames(64);
    if (b) {
        MEM32(b + 12) = x << 16;
        MEM32(b + 16) = y + 0xFEBC0000;
        MEM32(b + 20) = z << 16;
        MEM32(b + 60) = 0x80000000;
        MEM32(b + 64) = 0x80000000;
        MEM32(b + 68) = 0x80000000;
        b[92] = 65;
        s1st_sound_cmd(0x250);
        x005_obj_set_anim(b, 1);
    }
    s1st_wait_frames(50);
    if (a)
        x005_obj_set_script(a, sc_fx2_end);
    if (b)
        x005_obj_set_script(b, sc_fx2_end);
}

/* a scene's start: the map header, the scenery records (the copy at 0x060A0000 when streaming, else in place), the
 * model objects, the object lists, objects 112 and 115's +92 cleared */
LIB(X1BTL329, 0x0605FFF0) void sc_btl_start_c(void)
{
    u8 *h = (u8 *)MEM32(MEM32(0x00290000));

    sc_map_header = h;
    if ((*h & 0x82) == 2) {
        sc_tiles = (u8 *)0x060A000C;
        sc_tile_count = MEMS16(0x060A0008);
    } else {
        sc_tiles = (u8 *)0x0029210C;
        sc_tile_count = MEMS16(0x00292108);
    }
    sc_mobjs_init();
    sc_lists_start(sc_lists_b);
    MEM8(sc_obj_get(112) + 92) = 0;
    MEM8(sc_obj_get(115) + 92) = 0;
}

/* the ring effect started on obj (dy above it): its 24 parts cleared, its model's 16 points on a circle of 32.0
 * with 16 edge polygons, the frame task (priority 0x100) */
LIB(X1BTL329, 0x06060194) s32 sc_ring_start(u8 *obj, s32 dy)
{
    s32 k, *pt = sc_ring_pts;
    s16 ang = 0;
    u8 *p = sc_ring_parts, *l = sc_ring_polys, *q = sc_ring_attrs;

    sc_ring_obj = obj;
    sc_ring_dy = dy;
    sc_ring_step = s1st_slDivFX(0x1E0000, 0x8000);
    sc_ring_on = 1;
    for (k = 0; k <= 23; k++, p += 24) {
        MEM32(p) = 0;
        MEM32(p + 4) = 0;
        MEM32(p + 8) = 0;
        MEM32(p + 16) = 0;
        MEM16(p + 12) = 0x2000;
        MEM32(p + 20) = 0;
    }
    for (k = 0; k <= 15; k++, l += 20, pt += 3, q += 12) {
        pt[0] = s1st_slMulFX(s1st_cos(ang), 0x200000);
        pt[1] = s1st_slMulFX(s1st_sin(ang), 0x200000);
        pt[2] = 0;
        ang += 0x1000;
        MEM32(l) = 0;
        MEM32(l + 4) = 1;
        MEM32(l + 8) = 0;
        MEM16(l + 12) = k;
        if (k == 15) {
            MEM16(l + 14) = 0;
            MEM16(l + 16) = 0;
        } else {
            MEM16(l + 14) = k + 1;
            MEM16(l + 16) = k + 1;
        }
        MEM16(l + 18) = k;
        q[0] = 1;
        q[1] = 67;
        MEM16(q + 2) = 0;
        MEM16(q + 4) = 0xE8;
        MEM16(q + 6) = 0x819B;
        MEM16(q + 8) = 0;
        MEM16(q + 10) = 4;
    }
    return s1st_task_add(sc_ring_task, 0x100);
}

/* one end of the ring's diameter: the object's place + radius x 2 along its turn (+8, + half a turn for the other) */
#define RING_END(e, half)                                                                                           \
    do {                                                                                                            \
        s32 r_ = MEMS32(sc_ring_obj + 24) * 2;                                                                      \
        s32 t_ = s1st_slMulFX(s1st_cos((s16)(MEMS16(sc_ring_obj + 8) + (half))), r_);                               \
        e[0] = MEMS32(sc_ring_obj + 12) + t_;                                                                       \
        e[1] = MEMS32(sc_ring_obj + 16) + sc_ring_dy;                                                               \
        r_ = MEMS32(sc_ring_obj + 24) * 2;                                                                          \
        t_ = s1st_slMulFX(s1st_sin((s16)(MEMS16(sc_ring_obj + 8) + (half))), r_);                                   \
        e[2] = MEMS32(sc_ring_obj + 20) + t_;                                                                       \
    } while (0)

/* each frame: the ring's parts (every 4 frames a new one) run in 30 frames from one end of the object's diameter
 * to the other, turned and growing with cos, drawn; the ring's colour cycles */
LIB(X1BTL329, 0x06060300) void sc_ring_task(void)
{
    s32 k, t, ph;
    s8 n;
    u8 *p;

    RING_END(sc_ring_a, 0);
    RING_END(sc_ring_b, 0x8000);
    sc_ring_d[0] = s1st_slDivFX(0x1E0000, sc_ring_b[0] - sc_ring_a[0]);
    sc_ring_d[1] = s1st_slDivFX(0x1E0000, sc_ring_b[1] - sc_ring_a[1]);
    sc_ring_d[2] = s1st_slDivFX(0x1E0000, sc_ring_b[2] - sc_ring_a[2]);
    if (sc_ring_on) {
        if (sc_ring_spawn == 0) {
            for (k = 0, p = sc_ring_parts; k <= 23; k++, p += 24)
                if (MEM32(p + 20) == 0) {
                    MEM32(p + 20) = 1;
                    sc_ring_spawn = 1;
                    break;
                }
        } else if (++sc_ring_spawn > 3) {
            sc_ring_spawn = 0;
        }
    }
    if (sc_ring_phase <= 24) {
        ph = sc_ring_phase;
        for (k = 0, p = sc_ring_attrs + 6; k <= 15; k++, p += 12)
            MEM16(p) = ((12 - ph / 2) & 31) << 5 | ((27 - ph) & 31) | 0x8000;
    }
    if (sc_ring_tick == 0)
        sc_ring_phase++;
    if (sc_ring_phase > 20)
        sc_ring_phase = 0;
    n = sc_ring_tick + 1;
    sc_ring_tick = n;
    if (n > 1)
        sc_ring_tick = 0;
    for (k = 0, p = sc_ring_parts; k <= 23; k++, p += 24) {
        t = MEMS32(p + 20);
        if (t > 0) {
            MEM32(p) = sc_ring_a[0] + sc_ring_d[0] * t;
            MEM32(p + 4) = sc_ring_a[1] + sc_ring_d[1] * MEMS32(p + 20);
            MEM32(p + 8) = sc_ring_a[2] + sc_ring_d[2] * MEMS32(p + 20);
            MEM16(p + 12) = MEMS16(sc_ring_obj + 8) + 0x8000;
            MEM32(p + 16) = s1st_slMulFX(s1st_cos((s16)(sc_ring_step * MEMS32(p + 20))), 0x18000);
            MEM32(p + 20) = MEMS32(p + 20) + 1;
            s1st_mtx_push();
            s1st_slTranslate(MEMS32(p), MEMS32(p + 4), MEMS32(p + 8));
            s1st_09ADC(MEMS16(p + 12));
            s1st_slScale(MEMS32(p + 16), MEMS32(p + 16), MEMS32(p + 16));
            s1st_model_draw((u32)sc_ring_model);
            s1st_mtx_pop();
            if (MEMS32(p + 20) > 29) {
                MEM32(p) = 0;
                MEM32(p + 4) = 0;
                MEM32(p + 8) = 0;
                MEM32(p + 20) = 0;
            }
        }
    }
}

/* header slot 6: the living monsters' +5 set to 0xFF */
LIB(X1BTL330, 0x0605E284) s32 sc_monsters_mark(void)
{
    s16 u;
    u8 *rec;

    for (u = 0x80; u <= 0xBB; u++) {
        rec = (u8 *)x002_get_unit_record(u);
        if (*(s16 *)(rec + 0x82) > 0)
            rec[5] = 0xFF;
    }
    return 0;
}

/* header slot 8 (after a unit's action): once the boss (0x80) has fallen on the field, the scenario's gift for the
 * gift counter (flag byte 0xCE0) inside a cutscene bracket (debug lines 6-9 show both); then sc_join_ask(unit) */
LIB(X1BTL330, 0x0605E2EC) s32 sc_boss_gift(s32 unit)
{
    if (*(s16 *)((u8 *)x002_get_unit_record(0x80) + 0x82) <= 0 && ((u8 *)x002_get_unit_record(0x80))[0x99]) {
        x002_cutscene_begin();
        s1st_debug_print(sc_str_gift_a, 10, 6);
        s1st_debug_print_dec(MEM8(MEM32(0x0602A054) + 0x102), 10, 7);
        s1st_debug_print(sc_str_gift_b, 10, 8);
        s1st_debug_print_dec(x002_flagbyte_get(0xCE0), 10, 9);
        if (MEM8(MEM32(0x0602A054) + 0x102) == 1)
            sc_gift1((s16)x002_flagbyte_get(0xCE0), unit);
        if (MEM8(MEM32(0x0602A054) + 0x102) == 2)
            sc_gift2((s16)x002_flagbyte_get(0xCE0), unit);
        if (MEM8(MEM32(0x0602A054) + 0x102) == 3)
            sc_gift3((s16)x002_flagbyte_get(0xCE0), unit);
        x002_cutscene_end();
    }
    sc_join_ask(unit);
    return 0;
}

/* scenario 1's gift k (1-10) to unit: its item unless its flag is set already (then item 0x11E), the flag set; any
 * other k item 0x11E. A full unit sends it to the depot with messages 0x9A3 and 0x9A0 */
LIB(X1BTL330, 0x0605E404) __attribute__((optimize("no-tree-switch-conversion"))) void sc_gift1(s32 k, s32 unit)
{
    s32 item, flag;

    switch ((s16)k) {
    case 1: flag = 0xCBF; item = 88; break;
    case 2: flag = 0xCC0; item = 98; break;
    case 3: flag = 0xCC1; item = 99; break;
    case 4: flag = 0xCC2; item = 93; break;
    case 5: flag = 0xCC3; item = 94; break;
    case 6: flag = 0xCC4; item = 95; break;
    case 7: flag = 0xCC5; item = 97; break;
    case 8: flag = 0xCC6; item = 0xC8; break;
    case 9: flag = 0xCC7; item = 67; break;
    case 10: flag = 0xCC8; item = 0x11F; break;
    default: item = 0x11E; goto give;
    }
    if (x002_flag_test(flag))
        item = 0x11E;
    x002_flag_set(flag);
give:
    if (x022_give_item_to(item, 0, unit) == -1) {
        x003_msg_args_clear();
        x003_msg_arg_set(item, 2);
        x003_msg_arg_set(unit, 1);
        MEM32(0x06023AF0 + 20) = 0x9A3;
        x022_wait(10);
        s1st_sound_cmd(0x108);
        x022_say(-1, 0x80);
        x003_msg_args_clear();
        x003_msg_arg_set(unit, 1);
        MEM32(0x06023AF0 + 20) = 0x9A0;
        x022_wait(10);
        x022_say(60, 0x80);
        x002_depot_add(item);
    }
}

/* scenario 2's gifts, as sc_gift1 with flags 0xCC9-0xCD2 (the unit named before the item, message 0x9A1) */
LIB(X1BTL330, 0x0605E5A0) __attribute__((optimize("no-tree-switch-conversion"))) void sc_gift2(s32 k, s32 unit)
{
    s32 item, flag;

    switch ((s16)k) {
    case 1: flag = 0xCC9; item = 98; break;
    case 2: flag = 0xCCA; item = 93; break;
    case 3: flag = 0xCCB; item = 99; break;
    case 4: flag = 0xCCC; item = 95; break;
    case 5: flag = 0xCCD; item = 94; break;
    case 6: flag = 0xCCE; item = 97; break;
    case 7: flag = 0xCCF; item = 87; break;
    case 8: flag = 0xCD0; item = 96; break;
    case 9: flag = 0xCD1; item = 0xC8; break;
    case 10: flag = 0xCD2; item = 0x120; break;
    default: item = 0x11E; goto give;
    }
    if (x002_flag_test(flag))
        item = 0x11E;
    x002_flag_set(flag);
give:
    if (x022_give_item_to(item, 0, unit) == -1) {
        x003_msg_args_clear();
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(item, 2);
        MEM32(0x06023AF0 + 20) = 0x9A3;
        x022_wait(10);
        s1st_sound_cmd(0x108);
        x022_say(-1, 0x80);
        x003_msg_args_clear();
        x003_msg_arg_set(unit, 1);
        MEM32(0x06023AF0 + 20) = 0x9A1;
        x022_wait(10);
        x022_say(60, 0x80);
        x002_depot_add(item);
    }
}

/* scenario 3's gifts, as sc_gift1 with flags 0xCD3-0xCDC (the first message's arguments not cleared before, message
 * 0x9A2) */
LIB(X1BTL330, 0x0605E73C) __attribute__((optimize("no-tree-switch-conversion"))) void sc_gift3(s32 k, s32 unit)
{
    s32 item, flag;

    switch ((s16)k) {
    case 1: flag = 0xCD3; item = 86; break;
    case 2: flag = 0xCD4; item = 95; break;
    case 3: flag = 0xCD5; item = 99; break;
    case 4: flag = 0xCD6; item = 93; break;
    case 5: flag = 0xCD7; item = 94; break;
    case 6: flag = 0xCD8; item = 98; break;
    case 7: flag = 0xCD9; item = 96; break;
    case 8: flag = 0xCDA; item = 67; break;
    case 9: flag = 0xCDB; item = 89; break;
    case 10: flag = 0xCDC; item = 0x82; break;
    default: item = 0x11E; goto give;
    }
    if (x002_flag_test(flag))
        item = 0x11E;
    x002_flag_set(flag);
give:
    if (x022_give_item_to(item, 0, unit) == -1) {
        x003_msg_arg_set(item, 2);
        x003_msg_arg_set(unit, 1);
        MEM32(0x06023AF0 + 20) = 0x9A3;
        x022_wait(10);
        s1st_sound_cmd(0x108);
        x022_say(-1, 0x80);
        x003_msg_args_clear();
        x003_msg_arg_set(unit, 1);
        MEM32(0x06023AF0 + 20) = 0x9A2;
        x022_wait(10);
        x022_say(60, 0x80);
        x002_depot_add(item);
    }
}

/* header slot 9: the fairy's visit. The gift counter moves on (1-9: + 1, 10: 0), a cutscene with the scenario's
 * fairy (actor 0, 20 or 7) circled by sparkles; the force healed after. Another scenario value leaves the actor id to
 * the caller's r12 in the original (not reproduced: 0) */
LIB(X1BTL330, 0x0605E8D0) s32 sc_fairy_visit(void)
{
    s32 v, actor = 0;
    u8 *o;

    v = x002_flagbyte_get(0xCE0);
    if ((u32)(v - 1) <= 9)
        x002_flagbyte_set(0xCE0, v == 10 ? 0 : v + 1);
    s1st_file_load(0x1D7, 0);
    s1st_fade_to_black(0x73, 30);
    s1st_fade_wait();
    x002_cutscene_begin();
    x022_sprites_free();
    switch (MEM8(MEM32(0x0602A054) + 0x102)) {
    case 1:
        x022_load_char_sprites(sc_fairy_spr1, 0x002D0000);
        actor = 0;
        x022_cutscene_start(sc_fairy_cast1);
        break;
    case 2:
        x022_load_char_sprites(sc_fairy_spr2, 0x002D0000);
        actor = 20;
        x022_cutscene_start(sc_fairy_cast2);
        break;
    case 3:
        x022_load_char_sprites(sc_fairy_spr3, 0x002D0000);
        actor = 7;
        x022_cutscene_start(sc_fairy_cast3);
        break;
    }
    x022_actor_set_pos(actor, 0x01B00000, 0x01B00000);
    x022_actor_turn_to(actor, -0x8000);
    ((u8 *)x022_camera_obj())[93] = 0;
    o = (u8 *)x022_actor_get(actor);
    x022_camera_move(MEM32(o + 12) & 0xFFFF0000, MEM32(o + 16) & 0xFFFF0000, MEM32(o + 20) & 0xFFFF0000, 1);
    MEM16(MEM32(0x0603CA80) + 2) = 0;
    MEM16(MEM32(0x0603CA20)) = MEM16(MEM32(0x0603CA80));
    MEM16(MEM32(0x0603CA20) + 2) = MEM16(MEM32(0x0603CA80) + 2);
    ((u8 *)x022_actor_get(actor))[92] = 1;
    s1st_fade_in(MEM32(0x06023AF0), MEM32(0x06023AF4));
    s1st_fade_wait();
    x022_wait(30);
    x022_actor_sprite_mode(actor, 1);
    sc_fairy_start(actor);
    sc_fairy_glow_start(actor);
    s1st_sound_cmd(0x258);
    s1st_wait_frames(80);
    x022_actor_run_script(actor, sc_fairy_script);
    x022_wait(120);
    s1st_fade_to_black(MEM32(0x06023AF0), MEM32(0x06023AF4));
    s1st_fade_wait();
    s1st_task_remove(sc_fairy_task);
    x002_cutscene_end();
    x002_force_heal(-1);
    return 0;
}

/* header slots 10 and 11 (a copy at each; X007 ignores r0, the original's 0): the gift counter cleared, the force
 * healed */
LIB(X1BTL330, 0x0605EB7C) void sc_gift_reset(void)
{
    x002_flagbyte_set(0xCE0, 0);
    x002_force_heal(-1);
}

/* header slot 14: one of the scenario's three fairy hints at random (messages 0x9AB + 3 (scenario - 1) + 0-2) */
LIB(X1BTL330, 0x0605EBC4) s32 sc_fairy_hint(void)
{
    s32 v = MEM8(MEM32(0x0602A054) + 0x102) - 1;

    x002_cutscene_begin();
    MEM32(0x06023AF0 + 20) = 0x9AB + v * 3 + (s32)s1st_rand16() % 3;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 16 (X007 ignores r0, the original's 0): 1ST 0x0600DEC0 (0x100000) */
LIB(X1BTL330, 0x0605EC48) void sc_slot16(void)
{
    s1st_DEC0(0x100000);
}

/* the sparkles started around actor (its height), their task (priority 0x100) */
LIB(X1BTL330, 0x0605EC68) void sc_fairy_start(s32 actor)
{
    sc_fairy_actor = actor;
    sc_fairy_mode = 0;
    sc_fairy_dir = 1;
    sc_fairy_t = 0;
    sc_fairy_tick = 0;
    sc_fairy_scale[0] = 0;
    sc_fairy_scale[1] = 0;
    sc_fairy_scale[2] = 0;
    sc_fairy_pos[1] = MEM32((u8 *)x022_actor_get(actor) + 16);
    s1st_task_add(sc_fairy_task, 0x100);
}

/* each frame: 12 sparkles on a ring (radius sc_fairy_t, 18-24 and back) turning about the fairy, growing to 1.0
 * (mode 1: flattening; mode 0: every other one 0.9 high) */
LIB(X1BTL330, 0x0605ECD0) void sc_fairy_task(void)
{
    u8 *o;
    s32 v;
    s16 t, k;

    o = (u8 *)x022_actor_get(sc_fairy_actor);
    sc_fairy_pos[0] = MEM32(o + 12);
    o = (u8 *)x022_actor_get(sc_fairy_actor);
    sc_fairy_pos[2] = MEM32(o + 20);
    sc_fairy_ang[2] = 0;
    sc_fairy_ang[0] = 0;
    v = sc_fairy_scale[0];
    if (v <= 0xFFFF) {
        sc_fairy_scale[0] = v + 0x51E;
        sc_fairy_scale[1] += 0x51E;
        sc_fairy_scale[2] += 0x51E;
    }
    if (sc_fairy_mode == 1 && sc_fairy_scale[1] > 0)
        sc_fairy_scale[1] += (s16)0xFD71;
    t = sc_fairy_t;
    if (t <= 23) {
        k = sc_fairy_tick + 1;
        sc_fairy_tick = k;
        if (k == 2) {
            sc_fairy_t = t + 1;
            sc_fairy_tick = k + 1;
        }
    }
    sc_fairy_ang[1] += 0x666;
    t = sc_fairy_t + sc_fairy_dir;
    sc_fairy_t = t;
    if (t > 24)
        sc_fairy_dir = -1;
    if (t <= 17)
        sc_fairy_dir = 1;
    s1st_mtx_push();
    s1st_mtx_unit(0);
    s1st_slLookAt(CAMERA_POS, CAMERA_AT, MEMS16(CAMERA_ROLL));
    s1st_slTranslate(sc_fairy_pos[0], sc_fairy_pos[1], sc_fairy_pos[2]);
    s1st_09A64(sc_fairy_ang[0]);
    s1st_09ADC(sc_fairy_ang[1]);
    s1st_09B54(sc_fairy_ang[2]);
    for (k = 0; k <= 11; k++) {
        s1st_mtx_push();
        s1st_09ADC((s16)(k * 0x1E0000 / 360));
        s1st_slTranslate(sc_fairy_t << 16, 0, 0);
        if (!sc_fairy_mode && (k & 1))
            s1st_slScale(sc_fairy_scale[0], 0xE666, sc_fairy_scale[2]);
        else
            s1st_slScale(sc_fairy_scale[0], sc_fairy_scale[1], sc_fairy_scale[2]);
        s1st_170DC(sc_fairy_model);
        s1st_mtx_pop();
    }
    s1st_mtx_pop();
}

/* the fairy's glow: an 8 x 8 VDP1 texture (cleared), its two tasks (priority 0x100), the glow on the actor */
LIB(X1BTL330, 0x0605EEE8) void sc_fairy_glow_start(s32 actor)
{
    s16 k;

    for (k = 0; k <= 3; k++)
        sc_fairy_tex[k] = 0;
    sc_fairy_w = 16;
    sc_fairy_slot = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 8, 8, 2, sc_fairy_tex, 0);
    sc_fairy_slot8 = (u32)sc_fairy_slot >> 3;
    s1st_task_add(sc_glow_task, 0x100);
    s1st_task_add(sc_glow_copy, 0x100);
    sc_fairy_glow(actor, 1, sc_fairy_slot);
}

/* an actor's sprite (when +92 is 1) glowing (on = 1: mode 0x42C, the texture slot / 8) or not (0x428, -1) */
LIB(X1BTL330, 0x0605F09C) void sc_fairy_glow(s32 actor, s32 on, s32 slot)
{
    u8 *o = (u8 *)x022_actor_get(actor), *p;

    if (o && o[92] == 1) {
        p = (u8 *)MEM32(o + 88);
        if (on == 1) {
            *(s16 *)(p + 4) = 0x42C;
            *(s16 *)(p + 28) = slot / 8;
        } else {
            *(s16 *)(p + 4) = 0x428;
            *(s16 *)(p + 28) = -1;
        }
    }
}

/* header slot 31 (a round's start): monsters 0x81-0xBB's +71 cleared; with flag 0x114 each fallen monster on the
 * field counts its +5 down (0xFF: 0 or 1 at random) */
LIB(X1BTL330, 0x060621B4) s32 sc_round_start(void)
{
    s16 u, k;
    u8 *rec;
    s8 c;

    for (u = 0x81; u <= 0xBB; u++)
        ((u8 *)x002_get_unit_record(u))[71] = 0;
    if (x002_flag_test(0x114)) {
        for (k = 0; k <= 59; k++) {
            rec = (u8 *)x002_get_unit_record(k + 0x80);
            if (rec[0x99] == 1 && *(s16 *)(rec + 0x82) <= 0) {
                c = rec[5];
                if ((u8)c == 0xFF)
                    rec[5] = s1st_rand_n(2);
                else
                    rec[5] = c - 1;
            }
        }
    }
    return 0;
}

/* header slot 37: a unit's terrain costs (16, 0xFFFF impassable; lib_battle1.c's sc_terrain_costs is X1BTL301's):
 * 0x80 only terrain 7, 0x81-0x82 terrain 5, 0x83-0x8A terrain 9, the others terrains 2-9 (64 each) */
LIB(X1BTL330, 0x06062294) void sc_terrain_costs_by_unit(s32 unit, u16 *cost)
{
    s16 k;

    unit = (s16)unit;
    x002_get_unit_record(unit);
    for (k = 0; k <= 15; k++)
        cost[k] = 0xFFFF;
    if (unit == 0x80)
        cost[7] = 64;
    else if ((u16)(unit - 0x81) <= 1)
        cost[5] = 64;
    else if ((u16)(unit - 0x83) <= 7)
        cost[9] = 64;
    else
        for (k = 2; k <= 9; k++)
            cost[k] = 64;
}

/* header slot 38: 15 */
LIB(X1BTL330, 0x0606231C) s32 sc_ret15(void)
{
    return 15;
}

/* sc_actors_to_actor7's twin: the last actor waited for is actors[k - 1] for the loop's end k (n, or 0 for n <= 0) */
LIB(X1BTL91, 0x0605E280) __attribute__((optimize("no-ivopts"))) void sc_actors_to_actor7b(s32 *actors, s32 n)
{
    u8 *o = (u8 *)x022_actor_get(7);
    s32 k;

    sc_go_script2[1] = MEM32(o + 12);
    sc_go_script2[2] = MEM32(o + 16);
    sc_go_script2[3] = MEM32(o + 20);
    for (k = 0; k < n; k++)
        x022_actor_run_script(*actors++, sc_go_script2);
    x022_actor_wait_script(*--actors);
}

/* the whirl's model (10 quads on a circle of rad) drawn turning at (x, y, z) a frame at a time: it rises by dy a
 * frame (the quads' lower edges) to 0xA0 up, the screen fades to white, its quads twist open (step a frame) to
 * 0xCCC, then 30 frames more */
#define WHIRL_DRAW(x, y, z)                                                                                         \
    do {                                                                                                            \
        s1st_mtx_push();                                                                                            \
        s1st_slTranslate(x, y, z);                                                                                  \
        s1st_09ADC(sc_whirl_ang);                                                                                   \
        s1st_model_draw((u32)sc_whirl_model);                                                                       \
        s1st_wait_frames(1);                                                                                        \
        sc_whirl_ang += 0xAAA;                                                                                      \
        s1st_mtx_pop();                                                                                             \
    } while (0)

LIB(X1BTLAHL, 0x060626B0) void sc_whirl(s32 x, s32 y, s32 z, s32 rad, s32 dy, s32 step)
{
    s32 k, h, *pt, *q;
    s16 ang = 0, a, twist;
    u8 *l = sc_whirl_polys, *at = sc_whirl_attrs;

    step = (s16)step;
    for (k = 0, pt = sc_whirl_pts; k <= 9; k++, pt += 12, l += 20, at += 12) {
        pt[0] = s1st_slMulFX(s1st_cos(ang), rad);
        pt[1] = 0;
        pt[2] = s1st_slMulFX(s1st_sin(ang), rad);
        pt[3] = pt[0];
        pt[4] = pt[1];
        pt[5] = pt[2];
        pt[6] = pt[0];
        pt[7] = pt[1];
        pt[8] = pt[2];
        pt[9] = pt[0];
        pt[10] = pt[1];
        pt[11] = pt[2];
        MEM32(l) = 0;
        MEM32(l + 4) = 1;
        MEM32(l + 8) = 0;
        MEM16(l + 12) = 4 * k;
        MEM16(l + 14) = 4 * k + 1;
        MEM16(l + 16) = 4 * k + 2;
        MEM16(l + 18) = 4 * k + 3;
        at[0] = 1;
        at[1] = 67;
        MEM16(at + 2) = 0;
        MEM16(at + 4) = 0xE8;
        MEM16(at + 6) = 0xEBFF;
        MEM16(at + 8) = 0;
        MEM16(at + 10) = 4;
        ang += 0x1999;
    }
    h = y;
    do {
        h -= dy;
        for (k = 0, pt = sc_whirl_pts; k <= 9; k++, pt += 12) {
            pt[1] = h;
            pt[10] = h;
        }
        WHIRL_DRAW(x, y, z);
    } while (h >= y + (s32)0xFF600000);
    MEM32(0x06023AF0 + 4) = 60;
    x022_fade_color(0xFF, 0xFF, 0xFF);
    twist = 0;
    do {
        twist += step;
        a = -twist;
        for (k = 0, pt = sc_whirl_pts; k <= 9; k++, pt += 12) {
            pt[0] = s1st_slMulFX(s1st_cos(a), rad);
            pt[2] = s1st_slMulFX(s1st_sin(a), rad);
            pt[3] = pt[0];
            pt[5] = pt[2];
            a += 0x1999;
        }
        a = twist;
        for (k = 0, q = sc_whirl_pts; k <= 9; k++, q += 12) {
            q[6] = s1st_slMulFX(s1st_cos(a), rad);
            q[8] = s1st_slMulFX(s1st_sin(a), rad);
            q[9] = q[6];
            q[11] = q[8];
            a += 0x1999;
        }
        WHIRL_DRAW(x, y, z);
    } while (twist <= 0xCCC);
    for (k = 1; k <= 30; k++)
        WHIRL_DRAW(x, y, z);
}
