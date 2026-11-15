/* The scene library: battle helpers (S3 battle files X1BTL*.BIN at 0x0605E000, a few field files too; written from
 * X1BTL301-308 and X1BTL19; tools/decomp/scenes.py).
 *
 * The battle header's hooks X007 and X012 call (docs/SCENE_API.md "X012: the battle library"): slot 25 the placement
 * filter and 27 after deployment (1), 26 before deployment (flags 0x139, 0x13A, 0x135 cleared), 37 a unit's terrain
 * costs and 38 its land effect from the movement-type table (16 bytes per type, record +0x51: low nibble the cost / 32,
 * high nibble the land-effect class, 0xFF impassable), 39 a tied target's rank and 40 a score bonus from per-type
 * lists, 42 no units of the scene's own for X007's list, 44 the unit id unchanged, and the -1 answers. Then what battle scripts call: dead monsters'
 * event flags (their placement slot's param), a defeated monster asking to join (messages 0x980-0x983), the map
 * edited (the polygon map's tiles and cells, then X006 6/15/16/26 and the range map 0x060B9000 cleared), the ruins
 * front's bookkeeping (flag 0x22D, front 4; the region map 0x060B8000 holds type << 4 | id per 64 x 64 cell, the
 * attribute map 0x060B6000 a u16 per cell), units listed in a rectangle through X012's occupancy map, a sort, the
 * water meshes, lights swept across the map, and the variant of the scene-object lists (lib_field1.c's spawn, move
 * and draw) that six files carry: objects hung from a parent's matrix, a place's parent another scenery record.
 *
 * Places are 8 bytes {s16 id (-1 ends, -2 a free object, -3 failed), s8 parent, u8 kind (1 a model object), u32 an
 * X005 object's +0}; their objects 56 bytes {s16 id, s8 parent, u8 flags (bit 0 turned with the camera), a 3 x 4
 * matrix (+4), +52 the object}.
 *
 * Held back (LIB_HELD, inside #if 0, as in lib_town1.c): three functions whose start scenes.py's finder misses by 2
 * bytes (the word before each is a literal whose low half reads as a branch, 0x0602A054 or 0x0602A3B4, so the first
 * push is taken for a delay slot and the cluster starts at the second: X1BTL303 0x0606128A and 0x0606133E, X1BTL306
 * 0x06061FCA). The batch's fourth such cluster, X1BTL303 0x0605EF66 (after 0x0602A084), is sc_dead_monster_flags itself
 * (X1BTL303's copy starts at 0x0605EF64): it joins that function's copies once the finder is fixed (37 files then).
 * Checked with _in_delay_slot() ignoring words inside a literal pool: the three fit their slots and funcdiff finds
 * them equal. */
#include "scene.h"


#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front, +0x102 the group */
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say (the fade block's +20) */
#define PAD_HELD            MEM16(0x060214AC)       /* the pad's buttons held */
#define SGL_BUSY            0x060FFC13
#define CAMERA_POS          0x06023AE0
#define CAMERA_AT           0x06023AD0
#define ATTR_MAP            0x060B6000              /* u16 per cell: low nibble terrain, 0x80 blocked, high byte height */
#define REGION_MAP          0x060B8000              /* u8 per cell: type << 4 | id */
#define RANGE_MAP           0x060B9000              /* u8 per cell */
#define MPD_GRID            MEM32(0x00292010)       /* the streamed map's tile grid (its file's word 4) */

#define s1st_mtx_push       CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_mtx_pop        CALLF(0x06015650, void, (void))        /* the matrix popped */
#define s1st_mtx_unit       CALLF(0x0601568A, void, (s32))         /* the matrix reset (identity) */
#define s1st_mtx_get        CALLF(FN1ST(0x0600A274), void, (s32 *))       /* the matrix stored */
#define s1st_mtx_load       CALLF(FN1ST(0x0600CC60), void, (s32 *))       /* the matrix loaded */
#define s1st_on_screen      CALLF(FN1ST(0x0600C91C), s32, (s32 *, s32))   /* a point and radius on screen: < 0 off it */
#define s1st_model_draw     CALLF(FN1ST(0x06015740), void, (u32))         /* a polygon model drawn (slPutPolygon) */
#define s1st_cos            CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's cosine (16.16) */
#define s1st_15676          CALLF(0x06015676, void, (void))        /* the unit matrix pushed */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point (x, y, z) through the matrix */
#define s1st_09D28          CALLF(FN1ST(0x06009D28), void, (void))
#define s1st_153F0          CALLF(0x060153F0, void, (void))
#define s1st_153D8          CALLF(0x060153D8, void, (void))
#define s1st_FAE8           CALLF(FN1ST(0x0600FAE8), void, (void))
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan: dz, dx) */
#define s1st_divfx          CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_hex_cells      CALLF(FN1ST(0x0600D2B4), void, (u32, s32))    /* eight hex digits into text cells (value, cell) */
#define x006_map_request_refresh CALLF(0x06043D48, void, (s32))    /* X006 export 6 (4 after tiles were edited) */
#define x006_map_rebuild_blocks  CALLF(0x06043DB4, void, (void))   /* export 15 */
#define x006_map_invalidate_stream CALLF(0x06043DC0, void, (void)) /* export 16 */
#define x006_map_rebuild_attrs   CALLF(0x06043E38, void, (void))   /* export 26 */
#define x006_light_set_vec  CALLF(0x06043E44, void, (s32, s32, s32))   /* X006 export 27 */
#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 / X008 export 1: a unit's object */
#define x007_unit_obj_free  CALLF(0x060545D8, void, (s32))         /* X007 export 18: a unit's object freed */
#define X007_ACTION         (*(s16 **)0x060545E4)                  /* X007 slot 19 (data): the action being done */
#define x011_answer_at      CALLF(0x0606809C, s32, (s32))          /* X011 export 13: yes (0) or no */
#define x022_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 export 95 */

#define MESH_W(m)           MEMS32((m) + 32)        /* a water mesh: +0 its points' heights {s16 lo, hi} */
#define MESH_H(m)           MEMS32((m) + 36)        /* +20 their colours {s16 lo, hi}, +32 width, +36 depth */

LIBSYM(X1BTL19, 0x0605FA94) extern u32 sc_obj_get(s32 id);
LIBSYM(X1BTL19, 0x0605FB2C) extern void sc_obj_script(s32 id, u32 script);
LIBSYM(X1BTL19, 0x0605FBA4) extern void sc_obj_wait_script(s32 id);
LIBSYM(X1BTL19, 0x0606284C) extern u8 sc_hop_script[];         /* the object script run by sc_obj_hop */
LIBSYM(X1BTL301, 0x0605E3DC) extern s32 sc_wait_flag_task(void);    /* the scene's: a task waiting for flag 0x114 */
LIBSYM(X1BTL301, 0x0605F1BC) extern const char sc_str_no_obj[];  /* "MODEL CANT GET OBJ" */
LIBSYM(X1BTL301, 0x0605FA20) extern void sc_matrix_place(const s32 *pos, const s16 *ang, const s32 *scale);
LIBSYM(X1BTL301, 0x0605FAB4) extern u8 *sc_mobj_alloc(void);
LIBSYM(X1BTL301, 0x0605FBD8) extern u32 sc_obj_by_id(s32 id);
LIBSYM(X1BTL301, 0x0605FC30) extern u32 sc_list_obj(s32 n);
LIBSYM(X1BTL301, 0x0606282C) extern s32 sc_sweep_x;              /* sc_light_sweep's light (16.16 x) */
LIBSYM(X1BTL301, 0x06062830) extern u8 sc_sweep_flip;            /* its height's half-unit, flipped each frame */
LIBSYM(X1BTL301, 0x06063B10) extern const u8 sc_move_terrain[];  /* 16 bytes per movement type (record +0x51) */
LIBSYM(X1BTL301, 0x06063CF0) extern const u8 *const sc_rank_lists[];   /* per movement type: 40 target ids */
LIBSYM(X1BTL301, 0x06063E30) extern const u8 *const sc_bonus_rows[];   /* per movement type: a byte per unit */
LIBSYM(X1BTL301, 0x06064BA4) extern u8 *sc_scenery_main;         /* the scenery records where X006 reads them */
LIBSYM(X1BTL301, 0x06064BB0) extern u8 sc_backdrop_cells[];      /* 0xC00 bytes copied to VDP2 0x25E59000 */
LIBSYM(X1BTL301, 0x060657B0) extern u8 *sc_map_header;           /* the map's header (MPD) */
LIBSYM(X1BTL301, 0x06065980) extern s32 sc_sweep_step;           /* sc_light_sweep's step */
LIBSYM(X1BTL301, 0x06065990) extern s32 sc_far_matrix[12];       /* loaded for objects left of sc_far_x */
LIBSYM(X1BTL301, 0x060659C4) extern s16 sc_far_x;
LIBSYM(X1BTL301, 0x060659D0) extern s16 sc_view_a;
LIBSYM(X1BTL301, 0x060659D8) extern s16 sc_view_c;
LIBSYM(X1BTL301, 0x060659DA) extern s16 sc_view_d;
LIBSYM(X1BTL301, 0x060659E0) extern s32 sc_cam_matrix[12];       /* the camera's matrix, kept by the objects' move */
LIBSYM(X1BTL301, 0x06065A14) extern s16 sc_view_b;
LIBSYM(X1BTL301, 0x06065A18) extern u8 sc_view_on;
LIBSYM(X1BTL301, 0x06065A1C) extern u8 *sc_scenery;              /* the map's scenery records (60 bytes each) */
LIBSYM(X1BTL302, 0x0605E410) extern void sc_scene_init(void);    /* the scene's own set-up */
LIBSYM(X1BTL302, 0x0605F0DC) extern void sc_lists_frame(void);
LIBSYM(X1BTL302, 0x0605F604) extern void sc_wave_step(s32 step); /* the wavy line table moved on by step */
LIBSYM(X1BTL302, 0x0605F664) extern void sc_wave_upload(void);
LIBSYM(X1BTL302, 0x0605FB2C) extern void sc_debug_task(void);    /* the scene's debug editors (flag 0x13E) */
LIBSYM(X1BTL303, 0x06065DC0) extern s16 *sc_colours_to;          /* where sc_colours_put writes */
LIBSYM(X1BTL303, 0x06065DE0) extern s16 sc_colours[4];
LIBSYM(X1BTL303, 0x06065E80) extern u16 sc_props_count;          /* the scene's lit scenery: count, records */
LIBSYM(X1BTL303, 0x06065E84) extern u8 *sc_props_recs;
LIBSYM(X1BTL303, 0x06065E88) extern u8 *sc_map_header;
LIBSYM(X1BTL304, 0x060627D8) extern s32 sc_first_slot(void);     /* the scene's: the first used slot, 1-4 (0 none) */
LIBSYM(X1BTL306, 0x06060988) extern void sc_nop(void);
LIBSYM(X1BTL306, 0x06061D20) extern s32 sc_join_who(void);       /* the scene's: the unit a defeated monster asks */
LIBSYM(X1BTL306, 0x06061D4C) extern s32 sc_join_entry(s32 monster);   /* its joiner entry (0 none) */
LIBSYM(X1BTL306, 0x06061D88) extern s32 sc_join_msg(s32 entry);  /* the entry's message choice */
LIBSYM(X1BTL306, 0x06061E08) extern s32 sc_join_room(void);
LIBSYM(X1BTL306, 0x06061F20) extern s32 sc_join_slot(s32 unit);  /* -1 none */
LIBSYM(X1BTL306, 0x06061F50) extern void sc_join_drop(s32 unit);
LIBSYM(X1BTL306, 0x06061F80) extern s32 sc_join_count(s32 k);
LIBSYM(X1BTL306, 0x06061FC8) extern void sc_join_say(s32 unit, s32 k);   /* held below (sc_join_say) */
LIBSYM(X1BTL306, 0x06062F50) extern s32 sc_light_z;              /* sc_light_put2's place (16.16) */
LIBSYM(X1BTL306, 0x06062F54) extern s32 sc_light_y;
LIBSYM(X1BTL306, 0x06062F58) extern s32 sc_light_x;
LIBSYM(X1BTL306, 0x060653D0) extern u8 sc_drop_monsters[6];      /* monster ids sc_monsters_drop takes off */
LIBSYM(X1BTL306, 0x06067560) extern u8 sc_line_colours[];        /* 0x100 bytes copied to *sc_line_colours_to */
LIBSYM(X1BTL306, 0x06067690) extern u32 sc_line_colours_to;
LIBSYM(X1BTL307, 0x06060BF0) extern void sc_wave_step(s32 step);
LIBSYM(X1BTL307, 0x06063328) extern s16 sc_pulse_t;              /* sc_light_pulse's time */
LIBSYM(X1BTL307, 0x0606332C) extern s32 sc_pulse_z;              /* its light's z and x (16.16) */
LIBSYM(X1BTL307, 0x06063330) extern s32 sc_pulse_x;
LIBSYM(X1BTL307, 0x06064B3C) extern s32 sc_pulse_scale;          /* 1 + its cosine */
LIBSYM(X1BTL307, 0x06064BD8) extern u8 *sc_map_header;
LIBSYM(X1BTL308, 0x0605E454) extern const char sc_str_unit_missing[];   /* "ERROR OBJ NOT EXIST." */
LIBSYM(X1BTL308, 0x0606354C) extern u8 sc_unit_dummy[];          /* the object answered for a missing one */

/* scene object `id` runs sc_hop_script and is waited for; its +92 (the object's kind) cleared; the object */
LIB(X1BTL19, 0x0605E06C) u32 sc_obj_hop(s32 id)
{
    u32 o;

    sc_obj_script(id, (u32)sc_hop_script);
    sc_obj_wait_script(id);
    o = sc_obj_get(id);
    MEM8(o + 92) = 0;
    return o;
}

/* in a cutscene: monster 0x86 turns toward `who` and says message 0x994 */
LIB(X1BTL301, 0x0605E21C) s32 sc_say_0x86(s32 who)
{
    x002_cutscene_begin(who);
    x022_actor_turn_toward(0x86, who);
    SAY_MSG = 0x994;
    x022_say(0x86, 0x80);
    return x002_cutscene_end();
}

/* header slot 4 (the battle's start): the force healed; 0 */
LIB(X1BTL301, 0x0605E26C) s32 sc_start_heal(void)
{
    x002_force_heal(-1);
    return 0;
}

/* header slot 5: the scene's flag-0x114 task started; 0 */
LIB(X1BTL301, 0x0605E280) s32 sc_start_wait_task(void)
{
    s1st_task_add(sc_wait_flag_task, 0x100);
    return 0;
}

/* each dead monster of monster row 95 sets its placement slot's event flag (X012 44; shown in hex with debug flag
 * 0x11E, then 15 frames) */
LIB(X1BTL301, 0x0605E410) void sc_dead_monster_flags(void)
{
    s32 u, f;
    u8 *rec;

    for (u = 0x80; u <= 0xBB; u++) {
        rec = s3_unit_record(u);
        if (MEMS16(rec + 0x82) > 0 || rec[120] != 95)
            continue;
        f = (s16)x012_unit_slot_param(u);
        if (x002_flag_test(0x11E)) {
            s1st_hex_cells(f, s1st_text_cell_addr(10, 11));
            s1st_wait_frames(15);
        }
        if (f)
            x002_flag_set(f);
    }
}

/* the backdrop's cells copied to VDP2 (unless SGL is busy) */
LIB(X1BTL301, 0x0605E934) void sc_backdrop_upload(void)
{
    if (!MEM8(SGL_BUSY))
        s1st_dma_copy(0x25E59000, sc_backdrop_cells, 0xC00);
}

/* each frame: the light at (sc_sweep_x, the map's light height +/- half a unit, the map's light z), x moving on by
 * sc_sweep_step and back to 0 past 682 steps */
LIB(X1BTL301, 0x0605F13C) void sc_light_sweep(void)
{
    s32 lo = sc_sweep_flip ? 0x8000 : -0x8000;
    s32 x;

    x006_light_set_vec(sc_sweep_x, (MEMS16(sc_map_header + 78) << 16) + lo, MEMS16(sc_map_header + 80) << 16);
    x = sc_sweep_x += sc_sweep_step;
    sc_sweep_flip ^= 1;
    if (x > sc_sweep_step * 0x2AA)
        sc_sweep_x = 0;
}

/* a scenery record of a place id: bit 0x2000 picks sc_scenery */
#define SCENERY_REC(id)     ((u8 *)((id) & 0x2000 ? sc_scenery : sc_scenery_main) + ((id) & 0xDFFF) * 60)

/* lib_field1.c's sc_objs_spawn as six files have it: a place's scenery may hang from its parent's (the parent's place
 * and turn undone, its scale divided out), a free object (-2) stands at (x, y, z) turned about y; -1 */
LIB(X1BTL301, 0x0605F1D0) s32 sc_objs_spawn_b(u16 *places, u8 *objs, s32 x, s32 y, s32 z)
{
    u8 *p = (u8 *)places, *o = objs, *obj = 0, *mobj = 0, *s, *ps;
    s32 pos[3], scale[3], id, pid, par, sx, sy, sz;
    s16 ang[3];
    u32 word0;

    if (MEMS16(p) == -1)
        return -1;
    do {
        if (MEM8(p + 3) == 1) {
            mobj = sc_mobj_alloc();
            if (!mobj)
                goto failed;
            MEM32(o + 52) = (u32)mobj;
        } else {
            obj = (u8 *)x005_obj_alloc();
            if (!obj)
                goto failed;
            MEM32(o + 52) = (u32)obj;
        }
        MEM16(o) = MEM16(p);
        MEM8(o + 2) = MEM8(p + 2);
        MEM8(o + 3) = 0;
        id = MEMS16(p);
        if (id == -2) {
            MEM32(obj + 88) = 0;
            MEM32(obj + 12) = x;
            MEM32(obj + 16) = y;
            MEM32(obj + 20) = z;
            MEM32(obj + 60) = x;
            MEM32(obj + 64) = y;
            MEM32(obj + 68) = z;
            MEM16(obj + 6) = 0;
            MEM16(obj + 8) = 0x8000;
            MEM16(obj + 10) = 0;
            MEM32(obj + 28) = 0x10000;
            MEM32(obj + 32) = 0x10000;
            MEM32(obj + 36) = 0x10000;
            MEM32(obj) = MEM32(p + 4);
            MEM16(obj + 4) = 0;
            MEM8(obj + 92) = 3;
            MEM32(obj + 52) = 0x40000;
            MEM32(obj + 56) = 0x20000;
            MEM32(obj + 76) = 0x20000;
            MEM32(obj + 72) = 0x4000;
            MEM32(obj + 80) = y;
            goto next;
        }
        s = (u8 *)(id & 0x2000 ? sc_scenery : sc_scenery_main);
        if ((u32)s <= 0x05FFFFFF)
            s = (u8 *)((u32)s | 0x20000000);
        s += (id & 0xDFFF) * 60;
        if (MEMS16(s + 58) & 8)
            MEM8(o + 3) |= 1;
        word0 = MEM32(s);
        MEM32(s) = word0 | 0x80000000;
        par = MEMS8(p + 2);
        if (par == -1) {
            pos[0] = -(MEMS16(s + 32) << 16);
            pos[1] = MEMS16(s + 34) << 16;
            pos[2] = -(MEMS16(s + 36) << 16);
            ang[0] = MEM16(s + 38);
            ang[1] = MEM16(s + 40) + 0x8000;
            ang[2] = MEM16(s + 42);
            scale[0] = MEM32(s + 44);
            scale[1] = MEM32(s + 48);
            scale[2] = MEM32(s + 52);
        } else if ((pid = MEMS16((u8 *)places + par * 8)) == -2) {
            pos[0] = -(MEMS16(s + 32) << 16) - x;
            pos[1] = (MEMS16(s + 34) << 16) - y;
            pos[2] = -(MEMS16(s + 36) << 16) - z;
            s1st_15676();
            s1st_09ADC(-0x8000);
            s1st_09BCC(pos[0], pos[1], pos[2], pos);
            s1st_mtx_pop();
            ang[0] = MEM16(s + 38);
            ang[1] = MEM16(s + 40);
            ang[2] = MEM16(s + 42);
            scale[0] = MEM32(s + 44);
            scale[1] = MEM32(s + 48);
            scale[2] = MEM32(s + 52);
        } else {
            ps = SCENERY_REC(pid);
            pos[0] = (MEMS16(s + 32) - MEMS16(ps + 32)) << 16;
            pos[1] = (MEMS16(s + 34) - MEMS16(ps + 34)) << 16;
            pos[2] = (MEMS16(s + 36) - MEMS16(ps + 36)) << 16;
            s1st_15676();
            s1st_09B54(MEMS16(ps + 42));
            s1st_09ADC(MEMS16(ps + 40));
            s1st_09A64(MEMS16(ps + 38));
            sz = s1st_divfx(MEM32(ps + 52), 0x10000);
            sy = s1st_divfx(MEM32(ps + 48), 0x10000);
            sx = s1st_divfx(MEM32(ps + 44), 0x10000);
            s1st_156F0(sx, sy, sz);
            s1st_09BCC(pos[0], pos[1], pos[2], pos);
            s1st_mtx_pop();
            ang[0] = MEM16(s + 38) - MEM16(ps + 38);
            ang[1] = MEM16(s + 40) - MEM16(ps + 40);
            ang[2] = MEM16(s + 42) - MEM16(ps + 42);
            scale[0] = s1st_divfx(MEM32(ps + 44), MEM32(s + 44));
            scale[1] = s1st_divfx(MEM32(ps + 48), MEM32(s + 48));
            scale[2] = s1st_divfx(MEM32(ps + 52), MEM32(s + 52));
        }
        if (MEM8(p + 3) == 1) {
            MEM32(mobj) = pos[0];
            MEM32(mobj + 4) = pos[1];
            MEM32(mobj + 8) = pos[2];
            MEM16(mobj + 12) = ang[0];
            MEM16(mobj + 14) = ang[1];
            MEM16(mobj + 16) = ang[2];
            MEM32(mobj + 20) = scale[0];
            MEM32(mobj + 24) = scale[1];
            MEM32(mobj + 28) = scale[2];
            MEM32(mobj + 32) = word0 & 0x7FFFFFFF;
        } else {
            MEM32(obj + 12) = pos[0];
            MEM32(obj + 16) = pos[1];
            MEM32(obj + 20) = pos[2];
            MEM16(obj + 6) = ang[0];
            MEM16(obj + 8) = ang[1];
            MEM16(obj + 10) = ang[2];
            MEM32(obj + 28) = scale[0];
            MEM32(obj + 32) = scale[1];
            MEM32(obj + 36) = scale[2];
            MEM32(obj + 88) = word0 & 0x7FFFFFFF;
            MEM32(obj) = MEM32(p + 4);
            MEM16(obj + 4) = 0;
            MEM8(obj + 92) = 3;
            MEM32(obj + 52) = 0x40000;
            MEM32(obj + 56) = 0x20000;
            MEM32(obj + 76) = 0x20000;
            MEM32(obj + 72) = 0x4000;
            MEM32(obj + 60) = MEM32(obj + 12);
            MEM32(obj + 64) = MEM32(obj + 16);
            MEM32(obj + 68) = MEM32(obj + 20);
            MEM32(obj + 80) = MEM32(obj + 16);
        }
        goto next;
    failed:
        MEM16(p) = -3;
        s1st_debug_print(sc_str_no_obj, 10, 12);
    next:
        p += 8;
        o += 56;
    } while (MEMS16(p) != -1);
    return -1;
}

/* lib_field1.c's sc_objs_move as four files have it: each object's matrix (+4) built under its parent's or, for the
 * top ones, the camera's (sc_far_matrix left of sc_far_x), turned with the camera when flagged */
LIB(X1BTL301, 0x0605F730) void sc_objs_move_b(u16 *places, u8 *objs)
{
    u8 *p = (u8 *)places, *o = objs, *ob;
    s32 pos[3], scale[3], yaw, par;
    s16 ang[3];

    yaw = (s16)s1st_atan(MEM32(CAMERA_POS + 8) - MEM32(CAMERA_AT + 8), MEM32(CAMERA_POS) - MEM32(CAMERA_AT));
    if (MEMS16(p) == -1)
        return;
    do {
        if (MEMS16(p) != -3) {
            ob = (u8 *)MEM32(o + 52);
            if (MEM8(p + 3) == 1) {
                pos[0] = MEM32(ob);
                pos[1] = MEM32(ob + 4);
                pos[2] = MEM32(ob + 8);
                ang[0] = MEM16(ob + 12);
                ang[1] = MEM16(ob + 14);
                ang[2] = MEM16(ob + 16);
                scale[0] = MEM32(ob + 20);
                scale[1] = MEM32(ob + 24);
                scale[2] = MEM32(ob + 28);
            } else {
                pos[0] = MEM32(ob + 12);
                pos[1] = MEM32(ob + 16);
                pos[2] = MEM32(ob + 20);
                ang[0] = MEM16(ob + 6);
                ang[1] = MEM16(ob + 8);
                ang[2] = MEM16(ob + 10);
                scale[0] = MEM32(ob + 28);
                scale[1] = MEM32(ob + 32);
                scale[2] = MEM32(ob + 36);
            }
            s1st_mtx_push();
            par = MEMS8(o + 2);
            if (par != -1) {
                s1st_mtx_load((s32 *)(objs + par * 56 + 4));
            } else {
                if (pos[0] < sc_far_x << 16)
                    s1st_mtx_load(sc_far_matrix);
                s1st_mtx_push();
                s1st_FAE8();
                s1st_mtx_get(sc_cam_matrix);
                s1st_mtx_pop();
            }
            if (MEM8(o + 3))
                ang[1] += yaw;
            sc_matrix_place(pos, ang, scale);
            s1st_mtx_get((s32 *)(o + 4));
            s1st_mtx_pop();
        }
        p += 8;
        o += 56;
    } while (MEMS16(p) != -1);
}

/* lib_field1.c's sc_objs_draw as six files have it (nothing under flag 0x113): each object's model through its
 * matrix, when on screen (radius twice the map header's +16) and, with sc_view_on, its place within the view's
 * rectangle */
LIB(X1BTL301, 0x0605F8B8) void sc_objs_draw_b(u16 *places, u8 *objs)
{
    u8 *p = (u8 *)places, *o = objs, *ob;
    s32 pt[3], at[3], radius, x0, z0, x1, z1;
    u32 model;

    if (x002_flag_test(0x113) == 1)
        return;
    s1st_mtx_push();
    radius = (MEMS16(sc_map_header + 16) << 16) * 2;
    x0 = sc_view_a << 16;
    z0 = sc_view_b << 16;
    x1 = sc_view_c << 16;
    z1 = sc_view_d << 16;
    if (MEMS16(p) != -1) {
        do {
            if (MEMS16(p) < 0)
                goto next;
            s1st_mtx_load((s32 *)(o + 4));
            if (sc_view_on == 1) {
                s1st_mtx_push();
                s1st_09BCC(0, 0, 0, at);
                s1st_mtx_load(sc_cam_matrix);
                s1st_09BCC(at[0], at[1], at[2], at);
                s1st_mtx_pop();
                if (at[0] < x0 || at[2] < z0 || at[0] > x1 || at[2] > z1)
                    goto next;
            }
            pt[0] = pt[1] = pt[2] = 0;
            if (MEM8(p + 3) == 1) {
                if (s1st_on_screen(pt, radius) < 0)
                    goto next;
                model = MEM32(MEM32(o + 52) + 32);
            } else {
                ob = (u8 *)MEM32(o + 52);
                if ((MEM8(ob + 92) & 15) != 3 || s1st_on_screen(pt, radius) < 0)
                    goto next;
                model = MEM32(ob + 88);
            }
            if (model)
                s1st_model_draw(model);
        next:
            p += 8;
            o += 56;
        } while (MEMS16(p) != -1);
    }
    s1st_mtx_pop();
}

/* scene object `id` stopped and put at (x, z), its speeds and target cleared; the object (0 none) */
LIB(X1BTL301, 0x0605FFE4) u32 sc_obj_put(s32 id, s32 x, s32 z)
{
    u32 o = id > 0x3FFF ? sc_list_obj(id - 0x4000) : sc_obj_by_id((s16)id);

    if (o) {
        x005_obj_stop(o);
        MEM32(o + 40) = 0;
        MEM32(o + 44) = 0;
        MEM32(o + 48) = 0;
        MEM32(o + 12) = x;
        MEM32(o + 20) = z;
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
        MEM32(o + 60) = 0x80000000;
    }
    return o;
}

/* the cell of tile x, y in the map's grid of 4 x 4-tile blocks (y counted from the far edge) */
#define GRID_CELL(x, y)     ((((63 - (y)) / 4) * 16 + (x) / 4) * 16 + ((63 - (y)) % 4) * 4 + (s16)((x) % 4))

/* the map edited: the tile word's low byte (texture) set from {s16 value, x, y} entries (-1 ends, 4096 at most) in
 * the streamed map's grid, then the attributes, the range map and the view rebuilt */
LIB(X1BTL301, 0x060616E4) void sc_map_tiles_set(const s16 *l)
{
    u32 b = sc_map_header[0], v;
    volatile u16 *grid, *c;
    s32 k;

    if (!(b & 2))
        return;
    grid = (b & 0xC0) == 0x80 ? (u16 *)0x060A0000 : (u16 *)MPD_GRID;
    for (k = 0; l[0] != -1; l += 3) {
        c = grid + GRID_CELL(l[1], l[2]);
        v = *c & 0xFF00;                            /* written twice, as the original does */
        *c = v;
        *c = v | (u8)l[0];
        if (++k > 0xFFF)
            break;
    }
    for (k = 0; k <= 0xFFF; k++)
        MEM8(RANGE_MAP + k) = 0xFF;
    x006_map_rebuild_attrs();
    x006_map_request_refresh(4);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
}

/* the map edited: {s16 x, y, the polygon map cell's four words (0xFFFF kept)} entries (-1 ends, 4096 at most) at
 * 0x002C0000, then the view rebuilt */
LIB(X1BTL301, 0x06061F48) void sc_map_cells_set(const s16 *l)
{
    u16 *d;
    s32 k, j;

    if (!(sc_map_header[0] & 2))
        return;
    for (k = 0; l[0] != -1; l += 6) {
        d = (u16 *)(0x002C0000 + ((l[1] << 6) + l[0]) * 8);
        for (j = 0; j <= 3; j++)
            if ((u16)l[2 + j] != 0xFFFF)
                d[j] = l[2 + j];
        if (++k > 0xFFF)
            break;
    }
    x006_map_request_refresh(4);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
}

/* header slots 25 and 27 (a placement allowed; after deployment): 1 */
LIB(X1BTL301, 0x06062208) s32 sc_hook_yes(void)
{
    return 1;
}

/* header slot 26 (before deployment): flags 0x139, 0x13A and 0x135 cleared; 1 (deploy) */
LIB(X1BTL301, 0x06062214) s32 sc_deploy_before(void)
{
    x002_flag_clear(0x139);
    x002_flag_clear(0x13A);
    x002_flag_clear(0x135);
    return 1;
}

/* the -1 hooks (header slots 28-31, 41, 43...): -1 */
LIB(X1BTL301, 0x06062244) s32 sc_hook_none(void)
{
    return -1;
}

/* header slot 37: a unit's terrain costs (16 terrains, 0xFFFF impassable): its movement type's row, terrain 12 only
 * for units with +0x97 set, 13 only for those without */
LIB(X1BTL301, 0x06062264) void sc_terrain_costs(s32 unit, u16 *cost)
{
    const u8 *row;
    s32 k;

    unit = (s16)unit;
    row = sc_move_terrain + s3_unit_record(unit)[0x51] * 16;
    for (k = 0; k <= 15; k++) {
        if ((!s3_unit_record(unit)[0x97] && k == 12) || row[k] == 0xFF || (s3_unit_record(unit)[0x97] && k == 13))
            cost[k] = 0xFFFF;
        else
            cost[k] = (row[k] & 15) * 32;
    }
}

/* header slot 38: a unit's land effect on a terrain, its movement type's class 1 15 %, 2 30 %, else 0 */
LIB(X1BTL301, 0x06062314) s32 sc_land_effect(s32 unit, s32 terrain)
{
    u32 c;

    terrain = (s16)terrain;
    c = sc_move_terrain[s3_unit_record((s16)unit)[0x51] * 16 + terrain] >> 4;
    if (c == 1)
        return 15;
    if (c == 2)
        return 30;
    return 0;
}

/* header slot 39: a tied target's rank, its place in the unit's movement type's list of 40 (0 not there, or when
 * the target has +0x97 set) */
LIB(X1BTL301, 0x06062368) s32 sc_target_rank(s32 unit, s32 target)
{
    const u8 *l;
    u32 k;

    unit = (s16)unit;
    target = (s16)target;
    if (s3_unit_record(target)[0x97])
        return 0;
    l = sc_rank_lists[s3_unit_record(unit)[0x51]];
    for (k = 0; k <= 39; k++)
        if (l[k] == (u8)target)
            return k;
    return 0;
}

/* header slot 40: a score bonus, the attacker's movement type's byte for a character victim (0 for a monster or one
 * with +0x97 set) */
LIB(X1BTL301, 0x060623C8) s32 sc_score_bonus(s32 attacker, s32 victim)
{
    u8 *rec;

    attacker = (s16)attacker;
    victim = (s16)victim;
    rec = s3_unit_record(victim);
    if (victim > 127 || rec[0x97])
        return 0;
    return sc_bonus_rows[s3_unit_record(attacker)[0x51]][victim];
}

/* header slot 42 (the scene's own units added to X007's list): none (-1 at out); 0 of them */
LIB(X1BTL301, 0x06062428) s32 sc_hook_list_none(s16 *out)
{
    *out = -1;
    return 0;
}

/* header slot 44: the unit id unchanged */
LIB(X1BTL301, 0x06062430) s32 sc_unit_same(s32 unit)
{
    return (s16)unit;
}

/* a frame of the wavy lines (one unit on). X006's map hook 3 (a {3, function} list in every copy's file), which
 * ignores r0: the original's is whatever sc_wave_step left, lib_field1.c's void sc_wave_scroll */
LIB(X1BTL302, 0x0605E3F8) void sc_wave_frame(void)
{
    sc_wave_step(0x10000);
}

/* a scene's start: its set-up, then the object lists, the debug editors and the wave's upload as tasks; 0 */
LIB(X1BTL302, 0x0605E56C) s32 sc_start_waves(void)
{
    sc_scene_init();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_debug_task, 0x100);
    s1st_task_add(sc_wave_upload, 10);
    return 0;
}

/* an attribute map's cell unblocked (bit 0x80) */
LIB(X1BTL302, 0x06061588) void sc_attr_unblock(u16 *attr, s32 x, s32 y)
{
    attr[(s16)((s16)x + ((s16)y << 6))] &= 0xFF7F;
}

/* blocked */
LIB(X1BTL302, 0x060615A8) void sc_attr_block(u16 *attr, s32 x, s32 y)
{
    attr[(s16)((s16)x + ((s16)y << 6))] |= 0x80;
}

/* each cell of a w x h rectangle at (x, y) passed to fn (the two twins below differ only in that call: one cluster,
 * each copy linked by the block whose callee it calls, the other block's build line says "left original") */
#define ATTR_RECT(fn) do {                                                                                       \
        s32 i_, j_;                                                                                                 \
        x = (s16)x; y = (s16)y; w = (s16)w; h = (s16)h;                                                             \
        for (j_ = y; j_ < y + h; j_ = (s16)(j_ + 1))                                                                \
            for (i_ = x; i_ < x + w; i_ = (s16)(i_ + 1))                                                            \
                fn(attr, i_, j_);                                                                                   \
    } while (0)

/* a w x h rectangle of an attribute map unblocked */
LIB(X1BTL302, 0x060615C4) void sc_attr_rect_unblock(u16 *attr, s32 x, s32 y, s32 w, s32 h)
{
    ATTR_RECT(sc_attr_unblock);
}

/* blocked */
LIB(X1BTL302, 0x0606163C) void sc_attr_rect_block(u16 *attr, s32 x, s32 y, s32 w, s32 h)
{
    ATTR_RECT(sc_attr_block);
}

/* sc_colours' four words put where sc_colours_to points (unless SGL is busy) */
LIB(X1BTL303, 0x0605E900) void sc_colours_put(void)
{
    s32 k;

    if (MEM8(SGL_BUSY))
        return;
    for (k = 0; k <= 3; k++)
        sc_colours_to[k] = sc_colours[k];
}

/* 1 if a force member carries `item` (the item word as it is) */
LIB(X1BTL303, 0x0605EEFC) s32 sc_force_has_item(s32 item)
{
    s16 ids[62];
    s32 n, i, k;
    u8 *rec;

    n = x002_force_list(1, ids);
    for (i = 0; i < n; i++) {
        rec = s3_unit_record(ids[i]);
        for (k = 0; k <= 3; k++)
            if (MEMS16(rec + 48 + 2 * k) == item)
                return 1;
    }
    return 0;
}

/* an object bobbing: its turn about x and height from two phases (+104 by 0x2000, +106 by 0x16C a call) */
LIB(X1BTL303, 0x06060020) void sc_obj_sway(u8 *o)
{
    s32 c = s1st_cos(MEMS16(o + 104));

    if (c < 0)
        c += 3;
    MEM16(o + 6) = (u32)c >> 2;                     /* c / 4 (the low half) */
    MEM16(o + 104) += 0x2000;
    MEM32(o + 16) = s1st_cos(MEMS16(o + 106)) * 32;
    MEM16(o + 106) += 0x16C;
}

/* a 1ST system byte (-5) set to `v`, then the scene's lit scenery tagged 2000-3000: their eight models' polygons
 * drawn with Gouraud shading (attribute +4: 0xA0 in, 0x58 out), mode +6 0x4300 for tag 3000, else 0x4B00 */
LIB(X1BTL303, 0x060601D8) void sc_props_shade(s32 v)
{
    u8 *r = sc_props_recs, *m, *a;
    s32 n = sc_props_count, i, j, k, cnt;

    s1st_set_sys_byte(-5, (u16)(s8)v);
    for (i = 0; i < n; i = (s16)(i + 1), r += 60) {
        if ((u16)(MEMS16(r + 56) - 2000) > 1000)
            continue;
        for (j = 0; j <= 7; j = (s16)(j + 1)) {
            m = (u8 *)(MEM32(r + j * 4) & 0x7FFFFFFF);
            cnt = (s16)MEM32(m + 12);
            a = (u8 *)MEM32(m + 16);
            for (k = 0; k < cnt; k = (s16)(k + 1), a += 12) {
                MEM16(a + 4) = (MEM16(a + 4) & 0xFF87) | 0xA0;
                MEM16(a + 6) = MEMS16(r + 56) == 3000 ? 0x4300 : 0x4B00;
            }
        }
    }
}

/* the map edited: a w x h rectangle of tiles' low bytes (textures) copied from (sx, sy) to (dx, dy), then the view
 * rebuilt as sc_map_tiles_set does */
LIB(X1BTL303, 0x06060800) void sc_map_tiles_copy(s32 sx, s32 sy, s32 dx, s32 dy, s32 w, s32 h)
{
    u32 b = sc_map_header[0];
    u16 *grid;
    s32 i, j, from, to;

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
        for (i = 0; i < w; i++) {
            from = GRID_CELL((s16)(sx + i), (s16)(sy + j));
            to = GRID_CELL((s16)(dx + i), (s16)(dy + j));
            grid[to] = (grid[to] & 0xFF00) | (u8)grid[from];
        }
    for (i = 0; i <= 0xFFF; i++)
        MEM8(RANGE_MAP + i) = 0xFF;
    x006_map_rebuild_attrs();
    x006_map_request_refresh(4);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
}

/* the ruins entrance a unit stands on: the id of a type-6 region cell under it, else 0 */
LIB(X1BTL303, 0x06061164) s32 sc_unit_entrance(s32 unit)
{
    u8 *rec = s3_unit_record(unit);
    u32 c = MEM8(REGION_MAP + rec[126] * 64 + rec[124]);

    return c >> 4 == 6 ? c & 15 : 0;
}

/* the same for a type-2 cell; the original shifts the cell bytes right by 21 (1ST's helper 0x06020DDE), so it reads
 * cell (0, 0) whatever the unit */
LIB(X1BTL303, 0x060611AC) s32 sc_unit_region2(s32 unit)
{
    u8 *rec = s3_unit_record(unit);
    s32 x = ((s32)rec[126] >> 21) & 63, y = ((s32)rec[124] >> 21) & 63;
    u32 c = MEM8(REGION_MAP + x * 64 + y);

    return c >> 4 == 2 ? c & 15 : 0;
}

/* the ruins' containers (class 14) still standing: 999 without flag 0x22D, 998 off the ruins front (4) */
LIB(X1BTL303, 0x06061208) s32 sc_ruins_containers(void)
{
    s32 u, n = 0;
    u8 *rec;

    if (!x002_flag_test(0x22D))
        return 999;
    if (GS[0x101] != 4)
        return 998;
    for (u = 0x80; u <= 0xBB; u++) {
        rec = s3_unit_record(u);
        if (MEMS16(rec + 76) == 14 && MEMS16(rec + 0x82) > 0)
            n++;
    }
    return n;
}

/* everyone on the ruins front (table 4) with HP back to the active group (X012 25; a monster with +0x97 set dies
 * instead) */
LIB(X1BTL303, 0x06061288) void sc_ruins_leave(void)
{
    s32 u;
    u8 *rec;

    for (u = 0; u <= 59; u++) {
        rec = s3_unit_record(u);
        if (rec[0x98] == 4 && MEMS16(rec + 0x82) > 0)
            x012_unit_move_to_group((s16)u, GS[0x102], -1);
    }
    for (u = 0x80; u <= 0xBB; u++) {
        rec = s3_unit_record(u);
        if (rec[0x98] != 4 || MEMS16(rec + 0x82) <= 0)
            continue;
        if (rec[0x97]) {
            MEM16(rec + 0x82) = 0;
            rec[0x99] = 0;
        } else
            x012_unit_move_to_group((s16)u, GS[0x102], -1);
    }
}

/* the ruins opened at cell (x, y): flags 0x22D and 0x27E set, the cell's terrain 2 and region 0x6A (an entrance) */
LIB(X1BTL303, 0x0606133C) void sc_ruins_open(s32 x, s32 y)
{
    x002_flag_set(0x22D);
    x002_flag_set(0x27E);
    MEM8(ATTR_MAP + 1 + y * 128 + x * 2) = 2;
    MEM8(REGION_MAP + y * 64 + x) = 0x6A;
}

/* the ruins closed at cell (x, y): flag 0x22D cleared, the cell's terrain 0 and region 0x3B */
LIB(X1BTL303, 0x06061398) void sc_ruins_close(s32 x, s32 y)
{
    x002_flag_clear(0x22D);
    MEM8(ATTR_MAP + 1 + y * 128 + x * 2) = 0;
    MEM8(REGION_MAP + y * 64 + x) = 0x3B;
}

/* (unless flag 0x22D) with no monster that counts left on the active front, the ruins front's monsters (table 4) die */
__attribute__((optimize("no-bit-tests")))
LIB(X1BTL303, 0x060613E8) void sc_ruins_clear(void)
{
    s32 u, n = 0;
    u32 t;
    u8 *rec;

    if (x002_flag_test(0x22D))
        return;
    for (u = 0x80; u <= 0xBB; u++) {
        rec = s3_unit_record(u);
        if (MEMS16(rec + 0x82) <= 0)
            continue;
        t = rec[0x97];
        if (t == 0 || t == 3 || t == 7 || t == 8 || t == 9)
            continue;
        if (x012_unit_slot_flags((s16)u) & 64)
            continue;
        t = rec[0x98];
        if (t == 0 || t > 127 || t != GS[0x101])
            continue;
        n++;
    }
    if (n)
        return;
    for (u = 0x80; u <= 0xBB; u++) {
        rec = s3_unit_record(u);
        if (rec[0x98] == 4 && MEMS16(rec + 0x82) > 0) {
            MEM16(rec + 0x82) = 0;
            rec[0x99] = 0;
        }
    }
}

/* the units in a w x h rectangle at (x, y) other than `unit`, from X012's occupancy map of `occ` (X012 55's mode),
 * into out; with a range map each cell set (mark 1) or cleared there, the map first cleared when mark and clear are
 * both 1. Their count */
LIB(X1BTL303, 0x06061FB0) s32 sc_units_in_rect(s32 unit, s32 x, s32 y, s32 w, s32 h, s16 *out, u8 *range, s32 occ,
                                               s32 mark, s32 clear)
{
    s32 i, j, id, n = 0;

    unit = (s16)unit;
    x = (s16)x;
    y = (s16)y;
    w = (s16)w;
    h = (s16)h;
    occ = (s16)occ;
    mark = (s16)mark;
    if (range && mark == 1 && (s16)clear == 1)
        x012_range_clear(range);
    x012_occ_clear();
    x012_occ_build(unit, occ);
    for (i = x; i < x + w; i = (s16)(i + 1))
        for (j = y; j < y + h; j = (s16)(j + 1)) {
            id = (s16)x012_occ_get(i, j);
            if (id != 0xFF && id != unit)
                out[n] = id, n = (s16)(n + 1);
            if (range) {
                if (mark == 1)
                    x012_range_cell_set(range, i, j);
                else
                    x012_range_cell_clear(range, i, j);
            }
        }
    x012_occ_clear();
    return n;
}

/* n entries sorted by key (order 0: highest first, else lowest first), the lists a and b (when given) moved along */
LIB(X1BTL303, 0x060620BC) void sc_sort3(s32 n, s16 *a, s16 *b, s16 *key, s32 order)
{
    s32 i, j, m;
    s16 t;

    n = (s16)n;
    order = (s16)order;
    for (i = 0; i < n - 1; i = (s16)(i + 1)) {
        m = i;
        for (j = (s16)(i + 1); j < n; j = (s16)(j + 1))
            if (order ? key[j] < key[m] : key[j] > key[m])
                m = j;
        if (a)
            t = a[i], a[i] = a[m], a[m] = t;
        if (b)
            t = b[i], b[i] = b[m], b[m] = t;
        t = key[i], key[i] = key[m], key[m] = t;
    }
}

/* n bytes copied */
LIB(X1BTL303, 0x06062174) void sc_copy_bytes(const u8 *from, u8 *to, s32 n)
{
    s32 i;

    n = (s16)n;
    for (i = 0; i < n; i = (s16)(i + 1))
        to[i] = from[i];
}

/* header slot 44 of three battles: the unit id, but 5 for the scene's first used slot once flag 0x244 is set */
LIB(X1BTL304, 0x06062804) s32 sc_unit_remap5(s32 unit)
{
    s32 u = (s16)unit;

    if ((s16)sc_first_slot() == u && x002_flag_test(0x244))
        return 5;
    return u;
}

/* a water mesh: mode 0 sets it up (heights 0; colours 0xFF / 0x80, the near row 40 / 40, the far row 0xF0 / 40),
 * any other drops ripples on two neighbouring points of a random far-row column (each point's two heights) */
LIB(X1BTL305, 0x06062E50) void sc_mesh_ripple(u8 *m, s32 mode)
{
    s32 w = MESH_W(m), h = MESH_H(m), i, r, k;
    u8 *hs, *cs;

    if (!mode) {
        for (i = 0; i < w * h; i++) {
            MEM16(MEM32(m) + i * 4) = 0;
            MEM16(MEM32(m) + i * 4 + 2) = 0;
        }
        for (i = 0; i < w * h; i++) {
            cs = (u8 *)MEM32(m + 20) + i * 4;
            MEM16(cs) = 0xFF;
            MEM16(cs + 2) = 0x80;
            if (i < w) {
                MEM16(cs + 2) = 40;
                MEM16(cs) = 40;
            }
            if (i >= (h - 1) * w) {
                MEM16(cs + 2) = 40;
                MEM16(cs) = 0xF0;
            }
        }
        return;
    }
    k = 0;
    do {
        k++;
        r = s1st_rand16();
        i = (h - 1) * w + (r - s1st___sdivsi3(r, w) * w);
        r = s1st_rand16();
        hs = (u8 *)MEM32(m);
        MEM16(hs + i * 4 + 2) = (r & 31) * 128 - 1984;
        r = s1st_rand16();
        MEM16(hs + (i ^ 1) * 4 + 2) = (r & 31) * 128 - 1984;
        r = s1st_rand16();
        i = (h - 1) * w + (r - s1st___sdivsi3(r, w) * w);
        r = s1st_rand16();
        MEM16(MEM32(m) + i * 4) = (r & 15) * 64 + 0x1080;
        r = s1st_rand16();
        MEM16(MEM32(m) + (i ^ 1) * 4) = (r & 15) * 64 + 0x1080;
    } while (k <= 0);
}

/* a water mesh as sc_mesh_ripple's twin and sc_mesh_drops have it: mode 0 sets it up (heights random by 0x3FF from
 * -2000, colours 0xFF / `mid`, the near and far rows 0xF0 / 0xB4, the first and last point 0 / 16); an even mode drops
 * two random points' second heights (odd modes: nothing) */
#define MESH_DROPS(m, mode, mid) do {                                                                               \
        s32 w_ = MESH_W(m), h_ = MESH_H(m), i_, r_, k_;                                                             \
        u8 *c_;                                                                                                     \
        if (!(mode)) {                                                                                              \
            for (i_ = 0; i_ < w_ * h_; i_++) {                                                                      \
                r_ = s1st_rand16();                                                                                 \
                MEM16(MEM32(m) + i_ * 4) = (r_ & 0x3FF) - 2000;                                                     \
                MEM16(MEM32(m) + i_ * 4 + 2) = 0;                                                                   \
            }                                                                                                       \
            for (i_ = 0; i_ < w_ * h_; i_++) {                                                                      \
                c_ = (u8 *)MEM32((m) + 20) + i_ * 4;                                                                \
                MEM16(c_) = 0xFF;                                                                                   \
                MEM16(c_ + 2) = (mid);                                                                              \
                if (i_ < w_ || i_ >= (h_ - 1) * w_) {                                                               \
                    MEM16(c_ + 2) = 0xB4;                                                                           \
                    MEM16(c_) = 0xF0;                                                                               \
                }                                                                                                   \
            }                                                                                                       \
            c_ = (u8 *)MEM32((m) + 20);                                                                             \
            MEM16(c_) = 0;                                                                                          \
            MEM16(c_ + 2) = 16;                                                                                     \
            MEM16(c_ + w_ * h_ * 4 - 4) = 0;                                                                        \
            MEM16(c_ + w_ * h_ * 4 - 2) = 16;                                                                       \
        } else if (!((mode) & 1)) {                                                                                 \
            for (k_ = 0; k_ <= 1; k_++) {                                                                           \
                r_ = s1st_rand16();                                                                                 \
                i_ = r_ - s1st___sdivsi3(r_, w_ * h_) * (w_ * h_);                                                  \
                r_ = s1st_rand16();                                                                                 \
                MEM16(MEM32(m) + i_ * 4 + 2) = (r_ & 31) * 128 - 1984;                                              \
            }                                                                                                       \
        }                                                                                                           \
    } while (0)

LIB(X1BTL305, 0x06062FD4) void sc_mesh_drops(u8 *m, s32 mode)
{
    MESH_DROPS(m, mode, 80);
}

/* the light put as X006 puts it, at (sc_light_x, y, z) turned -40 about x, then, once SGL's busy byte clears, 1ST's
 * 0x060153D8 (lib_field1.c's sc_light_put with the matrix reset first) */
LIB(X1BTL306, 0x0606098C) void sc_light_put2(void)
{
    s1st_mtx_unit(0);
    s1st_15676();
    s1st_055BC(sc_light_x, sc_light_y, sc_light_z);
    s1st_09A64(-40);
    s1st_09D28();
    s1st_153F0();
    while (MEM8(SGL_BUSY))
        sc_nop();
    s1st_153D8();
    s1st_mtx_pop();
}

/* 1 if `id` is in a -1-ended list (200 entries at most) */
LIB(X1BTL306, 0x06060ED0) s32 sc_list_has(s32 id, const s16 *l)
{
    s32 k = 0, v;

    id = (s16)id;
    while ((v = *l) != -1) {
        k++;
        if (v == id)
            return 1;
        if (k > 199)
            break;
        l++;
    }
    return 0;
}

/* sc_line_colours (0x100 bytes) copied to where sc_line_colours_to points (unless SGL is busy) */
LIB(X1BTL306, 0x0606126C) void sc_line_colours_upload(void)
{
    if (!MEM8(SGL_BUSY))
        s1st_dma_copy(sc_line_colours_to, sc_line_colours, 0x100);
}

/* unless flag `flag` (-1 none) is set, nothing while a force member carries `item`; else the monsters of the six
 * ids in sc_drop_monsters taken off the battle (HP 0, off the field) */
LIB(X1BTL306, 0x06061BEC) void sc_monsters_drop(s32 item, s32 flag)
{
    s16 ids[74];
    s32 n, i, k, u;
    u8 *rec;

    item = (s16)item;
    n = (s16)x002_force_list(1, ids);
    if (flag == -1 || !x002_flag_test(flag))
        for (i = 0; i < n; i = (s16)(i + 1)) {
            rec = s3_unit_record(ids[i]);
            for (k = 0; k <= 3; k = (s16)(k + 1))
                if (MEMS16(rec + 48 + k * 2) == item)
                    return;
        }
    for (u = 0x80; u <= 0xBB; u = (s16)(u + 1)) {
        rec = s3_unit_record(u);
        for (k = 0; k <= 5; k = (s16)(k + 1))
            if (MON_LEGACY(rec) == sc_drop_monsters[k]) {
                rec[0x98] = 0;
                rec[0x99] = 0;
                MEM16(rec + 0x82) = 0;
            }
    }
}

/* `unit` says message 0x983 + k (with flag 0x103: 0x984 for k above 4, else 0x983) */
LIB(X1BTL306, 0x06061FC8) void sc_join_say(s32 unit, s32 k)
{
    if (x002_flag_test(0x103))
        k = k > 4 ? 1 : 0;
    SAY_MSG = 0x983 + k;
    x022_say(unit, 0x80);
}

/* after an action by `who`: the dead monsters with +0x99 and flag bit 0x80 of +15 dropped (sc_join_drop); then, if
 * the action killed a monster that may join (sc_join_entry) and there is room, it asks (messages 0x980-0x983, the
 * yes/no question): yes, it walks to `who` and leaves the map (sound 0x107), no, it goes (0x103). The monster, or 0 */
LIB(X1BTL306, 0x06062014) s32 sc_join_ask(s32 who)
{
    s32 u, m, e, yes;
    s16 *act;
    u8 *rec;
    u32 o;

    for (u = 0x80; u <= 0xBB; u++) {
        rec = s3_unit_record(u);
        if (!MEMS16(rec + 0x82) && rec[0x99] && (rec[15] & 0x80))
            sc_join_drop(u);
    }
    if (who != sc_join_who())
        return 0;
    act = X007_ACTION;
    if (act[0] || act[3] <= 0)
        return 0;
    m = act[4];
    if (m <= 127)
        return 0;
    rec = s3_unit_record(m);
    if (MEMS16(rec + 0x82) > 0)
        return 0;
    e = sc_join_entry(rec[120]);
    if (!e)
        return 0;
    u = sc_join_room();
    if (u <= sc_join_count(0))
        return 0;
    if (sc_join_slot(m) == -1)
        return 0;
    x002_cutscene_begin();
    x022_actor_emote(m, 0);
    x022_wait(15);
    x022_camera_follow(m, 1);
    x022_actor_turn_toward(m, who);
    x022_wait(15);
    sc_join_say(m, sc_join_msg(e));
    x003_msg_arg_set(m, 1);
    SAY_MSG = 0x980;
    x022_say(-1, 0x80);
    while (PAD_HELD)
        s1st_wait_frames(1);
    yes = x011_answer_at(0);
    x003_windows_close_all();
    if (!yes) {
        o = x022_actor_get(who, 0x1);
        x022_actor_walk_to(m, MEM32(o + 12), MEM32(o + 20));
        x022_actor_wait_move(m);
        x022_camera_follow(who, 1);
        x022_actor_set_pos(m, 0x10000000, 0x10000000);
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(m, 1);
        SAY_MSG = 0x981;
        x022_say(-1, 0x80);
        u = 0x107;
    } else {
        x022_camera_follow(who, 1);
        x022_actor_set_pos(m, 0x10000000, 0x10000000);
        x003_msg_arg_set(m, 1);
        SAY_MSG = 0x982;
        x022_say(-1, 0x80);
        sc_join_drop(m);
        u = 0x103;
    }
    s1st_sound_cmd(u);
    s1st_jingle_wait();
    s1st_wait_frames(2);
    x003_windows_close_all();
    x007_unit_obj_free(m);
    s3_unit_record(m)[0x99] = 0;
    s3_unit_record(m)[0x98] = 0;
    x002_cutscene_end();
    return m;
}

/* a water mesh as sc_mesh_drops with colours 0xFF / 0xB4 */
LIB(X1BTL306, 0x060623C8) void sc_mesh_drops2(u8 *m, s32 mode)
{
    MESH_DROPS(m, mode, 0xB4);
}

/* each frame: the light's height pulsing (a cosine over 46 frames, scale 1 + it in sc_pulse_scale) at (sc_pulse_x,
 * the map's light height + 6 less half the pulse, sc_pulse_z), x and z drifting back to 0 past 0x7530 units; then a
 * wave step */
LIB(X1BTL307, 0x060609AC) void sc_light_pulse(void)
{
    s16 t = sc_pulse_t;
    s32 c, z, x;

    sc_pulse_t = t + 1;
    c = s1st_mulfx(0x10000, s1st_cos((s16)((s16)(t % 46) * 0x590)) + 0x10000);
    sc_pulse_scale = c;
    x006_light_set_vec(sc_pulse_x, ((MEMS16(sc_map_header + 78) + 6) << 16) - c / 2, sc_pulse_z + c);
    z = sc_pulse_z += 0xCCC;
    x = sc_pulse_x += 0x51E;
    if (z > 0x75300000)
        sc_pulse_z = 0;
    if (x > 0x75300000)
        sc_pulse_x = 0;
    sc_wave_step(0x10000);
}

/* a unit's object, or a dummy after a debug message when it has none */
LIB(X1BTL308, 0x0605E46C) u8 *sc_unit_obj_get(s32 id)
{
    u8 *o = x007_unit_obj(id);

    if (!o) {
        s1st_debug_print(sc_str_unit_missing, 10, 10);
        s1st_debug_print_dec(id, 10, 11);
        o = sc_unit_dummy;
    }
    return o;
}
