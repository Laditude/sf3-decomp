/* The scene library: helpers a few town and field scenes share (S3 scene files, X1*.BIN at 0x0605E000;
 * tools/decomp/scenes.py).
 *
 * Object script calls and callbacks (X1DESUTO's kind), an older form of the objects' start that keeps the scenery
 * table again for its textures (X1DLMAN2, X1DREAM), the water's colours and DSP ripple job (X1DLMAN2), one-line
 * talk and search handlers (X1DLROOM), the DMA test of the debug scenes (X1DREAM, X1ENDING, X1SAMPLE), the 4 x 4
 * areas of X1DST_I's kind (which cells and actors show, the warp between areas, the scene objects' facings kept
 * over it), a force's scenario byte (X1DST_J), the older light and RBG0 palette editors on the second pad (X1FED97;
 * lib_field2.c has X1AHIRU's), the HQ menu and a felled monster made an HQ figure (X1FNK1_J), the light drifting
 * with the camera (X1HIGASI) and a scene's event run as a cutscene (X1LEMIN2).
 *
 * Held back (LIB_HELD, inside #if 0, as in lib_town1.c): two functions whose start scenes.py's finder misses by 2
 * bytes. The word before each is a literal whose low half reads as a branch (0x0602A0A8 -> "bra", 0x0602A3B4 ->
 * "bra"), so _in_delay_slot() takes the first push for its delay slot and the cluster starts at the second push
 * (X1DST_I 0x060609FE, X1FNK1_J 0x0606005E), where a C function would return one stack word short. With
 * _in_delay_slot() ignoring words inside a literal pool, LIB_HELD becomes LIB, sc_figure_say's LIBSYM a prototype and
 * the #if 0 lines go (both were tested with that change). */
#include "scene.h"


#define PAD_HELD            MEM16(0x060214AC)   /* the pad's buttons held */
#define PAD2_HELD           0x060214BA          /* the second pad's buttons held */
#define DEBUG_FIGS          0x06023AC2          /* byte: debug figures shown (set with debug mode) */
#define FADE                ((s32 *)0x06023AF0) /* the cutscene fade's mask, length; +20 the message to say */
#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state */
#define CAM_BLOCK           (*(u8 **)0x0603CA80)    /* X005 export 32: the camera block (+0 pitch, +2 yaw) */
#define CAM_ANGLES          (*(u8 **)0x0603CA20)    /* X005 export 24: the camera's angles (+0 pitch, +2 yaw) */
#define DRIFT_SIN()         s1st_mulfx(s1st_sin((s16)(MEM16(CAM_ANGLES + 2) - 0x2000)), 0x40000)

#define s1st_print_str      CALLF(FN1ST(0x0600D298), void, (u32, u32))    /* a string at a text cell */
#define s1st_print_hex      CALLF(FN1ST(0x0600D2B4), void, (u32, u32))    /* eight hex digits at a text cell */
#define s1st_text_cell      CALLF(FN1ST(0x06013C7C), u32, (s32, s32))     /* the debug text layer's cell (x, y) */
#define s1st_slave_func     CALLF(FN1ST(0x0600E86C), void, (u32, s32))    /* a function run on the slave SH-2 */
#define s1st_tex_top        CALLF(FN1ST(0x06013C0C), u32, (void))         /* where the free texture VRAM starts */
#define s1st_tex_addr       CALLF(FN1ST(0x06013BEC), u32, (s32))          /* texture handle i's VRAM address */
#define s1st_tex_set        CALLF(FN1ST(0x06013A80), u32, (s32, s32, s32, s32, u32, s32))  /* (i, w, h, shift, src, kind) */
#define gfs_1B2D0           CALLF(FN1ST(0x0601B2D0), void, (s32 *, s32 *, s32 *))   /* GFS: three figures */
#define s1st_dsp_job_new    CALLF(FN1ST(0x06015174), s32, (u32, u32, u32, u32))    /* (program, params, callback, period) */
#define s1st_dsp_job_chain  CALLF(FN1ST(0x060152A0), s32, (u32, u32, u32))         /* a job chained after the last one */
#define s1st_dsp_job_link   CALLF(FN1ST(0x06015254), s32, (s32, s32))              /* job b chained after job a */
#define s1st_dsp_tick       CALLF(FN1ST(0x06014E20), s32, (s32))                   /* a job's callbacks, then started */
#define s1st_push_matrix    CALLF(0x06015620, void, (void))
#define s1st_pop_matrix     CALLF(0x06015650, void, (void))
#define s1st_load_matrix    CALLF(FN1ST(0x0600CC60), void, (u8 *))
#define s1st_0FAE8          CALLF(FN1ST(0x0600FAE8), void, (void))        /* SGL: a matrix helper */
#define s1st_calc_point     CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point through the matrix */
#define s1st_cos            CALLF(FN1ST(0x060057E0), s32, (s32))          /* cosine of an angle (16.16) */
#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_0CE84          CALLF(FN1ST(0x0600CE84), void, (s8 *))        /* SGL: a screen step (the cells' bytes) */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* SHC's signed division r4 / r5 */
#define x006_light_get      CALLF(0x06043E5C, u8 *, (void))        /* export 29: the light (+104 its matrix) */
#define x006_light_vector   CALLF(0x06043E44, void, (s32, s32, s32))   /* export 27 */
#define x021_yes_no         CALLF(0x0606809C, s32, (s32))          /* X021 export 0: the yes/no window, 0 yes */
#define x007_unit_obj_free  CALLF(0x060545D8, void, (s32))         /* X007 export 18: a unit's object freed */
#define X007_STATE          (*(u8 **)0x060545E4)    /* X007 export 19: the battle's data (0x0605DC00) */
#define x022_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 export 95: a balloon over an actor */
#define x026_party_screen   CALLF(0x06078000, void, (void))        /* X026 (file 0x1DB) export 0 */
#define x026_hq_menu        CALLF(0x0607800C, s32, (s32))          /* export 1: -1/0 out, 1-3 the choice */
#define x026_withdraw       CALLF(0x06078018, s32, (s32, s32))     /* export 2: (msg, label) */
#define x026_deposit        CALLF(0x06078024, s32, (s32, s32))     /* export 3: (msg, label) */

/* calls, declared with the registers they read (funcdiff compares only those) */
#define x002_cut_begin      CALLF(0x0602A330, s32, (void))         /* X002 export 68 (cutscene_begin) */
#define x002_cut_end        CALLF(0x0602A33C, s32, (void))         /* X002 export 69 (cutscene_end) */
#define s1st_fade_out       CALLF(FN1ST(0x0601423C), void, (u32, s32))    /* to black (layers, frames) */
#define s1st_fade_back      CALLF(FN1ST(0x06014260), void, (u32, s32))    /* back in (layers, frames) */
#define s1st_fade_wait0     CALLF(FN1ST(0x06014090), void, (void))        /* until the fade is done */

/* the scene objects' start (lib_objects.c) */
LIBSYM(X1DLMAN2, 0x06064268) extern u8 *sc_map_header;         /* the map's header (MPD) */
LIBSYM(X1DLMAN2, 0x0605FFBC) extern void sc_mobjs_init(void);
LIBSYM(X1DLMAN2, 0x0606003C) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1DREAM, 0x06064050) extern u8 *sc_map_header;
LIBSYM(X1DREAM, 0x0606152C) extern void sc_mobjs_init(void);
LIBSYM(X1DREAM, 0x060615AC) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1DREAM, 0x06061638) extern void sc_lists_frame(void);
LIBSYM(X1FED97, 0x060631AC) extern u8 *sc_map_header;
/* X1DLMAN2's start: its own copy of the scenery table, its lists, the scenery's textures (field1's) */
LIBSYM(X1DLMAN2, 0x06060680) extern void sc_scenery_tags(s32 v);
LIBSYM(X1DLMAN2, 0x06064260) extern s16 sc_scenery2_count;
LIBSYM(X1DLMAN2, 0x06064264) extern u8 *sc_scenery2;           /* the scenery records again, for their textures */
LIBSYM(X1DLMAN2, 0x060615D8) extern SceneList sc_scene_lists[];   /* the scene's object lists */
/* the water (X1DLMAN2) */
LIBSYM(X1DLMAN2, 0x060624F8) extern u16 sc_wave_colours[256];   /* colours, then a mask */
/* talk and search (town3's) */
LIBSYM(X1DLROOM, 0x06060070) extern s32 sc_search_nothing(s32 n, s32 msg);
LIBSYM(X1DLROOM, 0x06060414) extern s32 sc_say_random(s32 msg);
/* the DMA test (X1DREAM) */
LIBSYM(X1DREAM, 0x060608AC) extern void sc_dma_job_done(void);   /* its DSP job's callback */
LIBSYM(X1DREAM, 0x06060A5C) extern char sc_str_action[];         /* "ACTION!" */
LIBSYM(X1DREAM, 0x060620B8) extern SceneList sc_scene_lists[];
LIBSYM(X1DREAM, 0x060620CC) extern u32 sc_dma_last;               /* the last DMA status shown */
LIBSYM(X1DREAM, 0x060620D0) extern s32 sc_dma_line;               /* its next line */
LIBSYM(X1DREAM, 0x06063A90) extern u32 sc_dma_job[12];            /* the DSP job's parameters */
LIBSYM(X1DREAM, 0x06063BB0) extern u16 sc_dma_tex;                /* the test texture's handle */
LIBSYM(X1DREAM, 0x06063BB4) extern u32 sc_dma_fn[3];              /* 1ST's three DMA functions */
LIBSYM(X1DREAM, 0x06063C40) extern s16 sc_scenery2_count;
LIBSYM(X1DREAM, 0x06063C44) extern u8 *sc_scenery2;
/* the areas (X1DST_I) */
LIBSYM(X1DST_I, 0x0605FE74) extern u32 sc_obj_get(s32 id);      /* a scene object by id (a dummy if none) */
LIBSYM(X1DST_I, 0x06060C10) extern void sc_view_rect_task_at(void);  /* the rectangle each frame (start found late) */
LIBSYM(X1DST_I, 0x06060C68) extern s32 sc_enter(s32 entry);     /* the areas set up, the rectangle task started */
LIBSYM(X1DST_I, 0x060626D0) extern u8 sc_area_places[];         /* 16 bytes an area: +4 x, +8 z, +10 facing, +12 turn */
LIBSYM(X1DST_I, 0x06062CD8) extern s8 sc_area_actors[];         /* {actor, cell} pairs, -1 ends */
LIBSYM(X1DST_I, 0x06062D0D) extern s8 sc_sobj_count;
LIBSYM(X1DST_I, 0x06062D0E) extern s8 sc_area_cell_off;         /* a closed cell's byte (x 4 - 64) */
LIBSYM(X1DST_I, 0x06062D10) extern s16 sc_sobj_ids[];           /* the scene objects whose facings are kept */
LIBSYM(X1DST_I, 0x06062D2C) extern s16 sc_sobj_flags[];
LIBSYM(X1DST_I, 0x06062D48) extern s8 sc_area_table[];          /* 3 bytes an area: its first cell, width, height */
LIBSYM(X1DST_I, 0x0606462C) extern s16 sc_view_rect[4];         /* x0, x1, z0, z1 (cells, then 512ths) */
LIBSYM(X1DST_I, 0x06064634) extern s8 sc_area_cells[16];        /* each cell's byte */
LIBSYM(X1DST_I, 0x06064660) extern s16 sc_sobj_angles[];
/* the editors (X1FED97); field1's and field2's helpers ("_at": a cluster with two copies in some of these
 * files, so the name of the copy the caller calls) */
LIBSYM(X1FED97, 0x06060538) extern void sc_model_draw_at(u32 model, const s32 *pos, const s32 *scale, const s16 *ang);
LIBSYM(X1FED97, 0x06060610) extern void sc_light_gouraud(void); /* the light's 32 colours to the Gouraud table */
LIBSYM(X1FED97, 0x06060650) extern void sc_light_colour_shift(s32 dr, s32 dg, s32 db, u16 *c);
LIBSYM(X1FED97, 0x060606FC) extern char sc_str_no_rgb[];        /* "No   R  G  B" */
LIBSYM(X1FED97, 0x0606070C) extern char sc_str_blank[];         /* " " */
LIBSYM(X1FED97, 0x06060710) extern char sc_str_arrow[];         /* "->" */
LIBSYM(X1FED97, 0x06060714) extern char sc_str_pnts[];          /* "Pnts:" */
LIBSYM(X1FED97, 0x0606071C) extern char sc_str_tpol[];          /* "TPol:" */
LIBSYM(X1FED97, 0x06060724) extern char sc_str_dpol[];          /* "DPol:" */
LIBSYM(X1FED97, 0x06060D04) extern void sc_colour_shift_at(s32 dr, s32 dg, s32 db, u16 *c);
LIBSYM(X1FED97, 0x06060D9C) extern char sc_str_rbg0_r[];        /* "RBG0 R" */
LIBSYM(X1FED97, 0x06060DA4) extern char sc_str_rbg0_g[];
LIBSYM(X1FED97, 0x06060DAC) extern char sc_str_rbg0_b[];
LIBSYM(X1FED97, 0x06060FE4) extern void sc_ratio_edit(void);
LIBSYM(X1FED97, 0x06062E90) extern u8 sc_fed_model[];           /* the light's marker */
LIBSYM(X1FED97, 0x06062EA4) extern s16 sc_fed_delay;            /* frames before a held button repeats */
LIBSYM(X1FED97, 0x06062EA6) extern s16 sc_fed_speed;
LIBSYM(X1FED97, 0x06062EA8) extern s16 sc_fed_index;            /* the light colour edited */
LIBSYM(X1FED97, 0x06062EAA) extern s16 sc_fed_saved;            /* its value while it flashes (-1 none) */
LIBSYM(X1FED97, 0x06062EAC) extern s8 sc_rbg0_r;                /* the RBG0 palette's offsets */
LIBSYM(X1FED97, 0x06062EAD) extern s8 sc_rbg0_g;
LIBSYM(X1FED97, 0x06062EAE) extern s8 sc_rbg0_b;
LIBSYM(X1FED97, 0x06062EB0) extern s32 sc_rbg0_rep_r;           /* their repeat counters */
LIBSYM(X1FED97, 0x06062EB4) extern s32 sc_rbg0_rep_g;
LIBSYM(X1FED97, 0x06062EB8) extern s32 sc_rbg0_rep_b;
LIBSYM(X1FED97, 0x06062F94) extern s32 sc_fed_point[3];
LIBSYM(X1FED97, 0x06064440) extern u8 *sc_light;                /* X006's light (export 29) */
LIBSYM(X1FED97, 0x06064450) extern u16 sc_rbg0_pal[256];        /* the palette worked on */
/* the HQ figures (X1FNK1_J; town1's; the two _at ones are twins, one cluster) */
LIBSYM(X1FNK1_J, 0x0605FDB4) extern s32 sc_hq_owner(void);      /* {-1, -1, 39, 45}[the force] */
LIBSYM(X1FNK1_J, 0x0605FDE0) extern s32 sc_hq_figure(s32 cls);  /* a class's HQ figure for this force (0 none) */
LIBSYM(X1FNK1_J, 0x0605FE1C) extern s32 sc_hq_class_x(s32 cls);
LIBSYM(X1FNK1_J, 0x0605FE9C) extern s32 sc_svar_count(void);    /* 8 */
LIBSYM(X1FNK1_J, 0x0605FFB4) extern s32 sc_unit_figure_add_at(s32 u);     /* -1 when it can't */
LIBSYM(X1FNK1_J, 0x0605FFE4) extern s32 sc_unit_figure_remove_at(s32 u);
LIBSYM(X1FNK1_J, 0x06060014) extern s32 sc_svars_list(s16 *out);   /* the count */
LIBSYM(X1FNK1_J, 0x0606005C) extern void sc_figure_say(s32 who, s32 k);   /* held below */
/* the light's drift (X1HIGASI) */
LIBSYM(X1HIGASI, 0x0605FB3C) extern s32 sc_wave_apply(void);    /* (the original passes 0xCCCC, unread) */
LIBSYM(X1HIGASI, 0x06062A0C) extern s32 sc_drift_base[3];       /* the light vector's z, y, x */
LIBSYM(X1HIGASI, 0x06062A18) extern s32 sc_drift_off[3];        /* added to them */
LIBSYM(X1HIGASI, 0x06062A24) extern s16 sc_drift_ang;
LIBSYM(X1HIGASI, 0x06062A28) extern s32 sc_drift_shift[2];      /* x taken off, and a word cleared */
LIBSYM(X1HIGASI, 0x0606390C) extern s32 sc_drift_cam[3];        /* the camera's position a frame ago */
/* X1LEMIN2's event */
LIBSYM(X1LEMIN2, 0x0605E3C8) extern void sc_event_body(void);

/* this file's functions called before they are defined */
void sc_sobj_angles_restore(void);
void sc_rbg0_edit_old(void);
void sc_rbg0_upload_old(void);

/* script CALL: the facing turned toward the angle kept at +104, at most 0x1000 a frame, and bit 0 of +98 (turning
 * to face the way) cleared; never done (1) */
LIB(X1DESUTO, 0x0605E078) s32 sc_call_face_home(u8 *o)
{
    s32 a, d;

    if (o) {
        o[98] &= 0xFE;
        a = *(s16 *)(o + 8);
        d = (s16)(*(s16 *)(o + 104) - a);
        if (d) {
            if (d > 0x1000)
                d = 0x1000;
            if (d < -0x1000)
                d = -0x1000;
            *(s16 *)(o + 8) = d + a;
        }
    }
    return 1;
}

/* script CALL: 1 while the object has a move target (x, y or z), so the script waits until it has arrived */
LIB(X1DESUTO, 0x0605F2AC) s32 sc_call_wait_move(u8 *o)
{
    if (MEM32(o + 60) != 0x80000000 || MEM32(o + 64) != 0x80000000 || MEM32(o + 68) != 0x80000000)
        return 1;
    return 0;
}

/* callback: the object flickers in size, scale 1/8 on its counter's (+104) first frame, 1/16 on the third and the
 * counter back to 0 */
LIB(X1DESUTO, 0x0605F2D8) void sc_cb_scale_flicker(u8 *o)
{
    s16 n = MEMS16(o + 104) + 1;

    MEM16(o + 104) = n;
    if (n == 1) {
        MEM32(o + 28) = 0x2000;
        MEM32(o + 32) = 0x2000;
        MEM32(o + 36) = 0x2000;
    }
    if (MEMS16(o + 104) == 3) {
        MEM32(o + 28) = 0x1000;
        MEM32(o + 32) = 0x1000;
        MEM32(o + 36) = 0x1000;
        MEM16(o + 104) = 0;
    }
}

/* the scene's objects started (an older form): the map's header kept and its scenery table in the start's own
 * copy (the copy at 0x060A0000 when the header has bit 1 and not bit 7, else in place, the reverse of
 * sc_lists_start), the model objects freed, the scene's lists spawned, the scenery's textures set up with the
 * header's shade (*(+12) + 12) */
LIB(X1DLMAN2, 0x0605F5EC) void sc_objects_begin(void)
{
    u8 *h = *(u8 **)MEM32(0x00290000);
    u16 *count;

    sc_map_header = h;
    if ((*h & 2) && !(*h & 0x80)) {
        sc_scenery2 = (u8 *)0x060A000C;
        count = (u16 *)0x060A0008;
    } else {
        sc_scenery2 = (u8 *)0x0029210C;
        count = (u16 *)0x00292108;
    }
    sc_scenery2_count = *count;
    sc_mobjs_init();
    sc_lists_start(sc_scene_lists);
    sc_scenery_tags((s8)MEM16(MEM32(sc_map_header + 12) + 12));
}

/* the water's two tables of 128: colours (blue 12 + k/8, red 16 + k/8, green 15 + k/8 + (k & 1), each at most 31),
 * then a mask (0xFFFF where (k + 10) & 32, else 0) */
LIB(X1DLMAN2, 0x06060A78) void sc_wave_colours_init(void)
{
    s32 i, k, b, r, g;
    u16 *p;

    for (i = 0; i <= 1; i++) {
        p = sc_wave_colours + i * 128;
        for (k = 0; k <= 127; k++)
            if (i == 0) {
                b = (k >> 3) + 12;
                if (b > 31)
                    b = 31;
                r = (k >> 3) + 16;
                if (r > 31)
                    r = 31;
                g = (k >> 3) + (k & 1) + 15;
                if (g > 31)
                    g = 31;
                p[k] = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            } else
                p[k] = (k + 10) & 32 ? 0xFFFF : 0;
    }
}

/* the water's ripples, a DSP job's callback (an older form of lib_town3.c's sc_ripple_job; p its parameters: +0 the
 * points, 4 bytes each; +20 their attributes; +32 x +36 points): the first call (call 0) gives every point a random
 * height (-2000 to -977) and the attributes (0xFF, 0xB4; the first and last rows 0xF0, the two corners 0, 16);
 * later calls set two random points' second word to a random depth */
LIB(X1DLMAN2, 0x06060B30) void sc_ripple_job2(u8 *p, s32 call)
{
    s32 w = MEMS32(p + 32), h = MEMS32(p + 36), k, r, i;

    if (call == 0) {
        for (k = 0; k < w * h; k++) {
            r = s1st_rand16();
            MEM16(MEM32(p) + k * 4) = (r & 0x3FF) - 2000;
            MEM16(MEM32(p) + k * 4 + 2) = 0;
        }
        for (k = 0; k < w * h; k++) {
            MEM16(MEM32(p + 20) + k * 4) = 0xFF;
            MEM16(MEM32(p + 20) + k * 4 + 2) = 0xB4;
            if (k < w || k >= (h - 1) * w) {
                MEM16(MEM32(p + 20) + k * 4 + 2) = 0xB4;
                MEM16(MEM32(p + 20) + k * 4) = 0xF0;
            }
        }
        MEM16(MEM32(p + 20)) = 0;
        MEM16(MEM32(p + 20) + 2) = 16;
        MEM16(MEM32(p + 20) + w * h * 4 - 4) = 0;
        MEM16(MEM32(p + 20) + w * h * 4 - 2) = 16;
    } else {
        for (i = 0; i <= 1; i++) {
            r = s1st_rand16();
            k = r - s1st_div(r, w * h) * (w * h);
            r = s1st_rand16();
            MEM16(MEM32(p) + k * 4 + 2) = ((r & 31) << 7) - 1984;
        }
    }
}

/* talk: message 0x992 */
LIB(X1DLROOM, 0x0605E084) s32 sc_say_992(void)
{
    return sc_say_random(0x992);
}

/* talk: message 0x993 */
LIB(X1DLROOM, 0x0605E09C) s32 sc_say_993(void)
{
    return sc_say_random(0x993);
}

/* search 2: nothing (a random message of three) */
LIB(X1DLROOM, 0x0605E0E0) s32 sc_search_nothing_2(void)
{
    return sc_search_nothing(2, -1);
}

/* on the slave SH-2: 1,024 reads of the SCU's DMA status, each new nonzero value shown in hex on the debug screen
 * (column 10, the next of 32 lines) */
LIB(X1DREAM, 0x060608B8) s32 sc_dma_status_log(void)
{
    s32 i;
    u32 v;

    for (i = 0; i <= 0x3FF; i++) {
        v = MEM32(0x25FE007C);
        if (v && v != sc_dma_last) {
            sc_dma_last = v;
            s1st_print_hex(v, s1st_text_cell(10, sc_dma_line & 31));
            sc_dma_line++;
        }
    }
    return 0;
}

/* the DMA test's frame: the slave SH-2 logging the DMA status; with the debug figures on, ten times the free
 * texture VRAM and GFS's third figure shown (which the call may leave unset: then whatever the stack held); the
 * test texture laid out 256 times; the SCU's version shown */
LIB(X1DREAM, 0x06060924) void sc_dma_test_frame(void)
{
    s32 f[3], i;
    u32 c;

    s1st_slave_func((u32)sc_dma_status_log, 0);
    for (i = 0; i <= 9; i++)
        if (MEM8(DEBUG_FIGS)) {
            s1st_debug_print_hex(0x25C7D000 - s1st_tex_top(), 16, 1);
            gfs_1B2D0(&f[0], &f[1], &f[2]);
            s1st_debug_print_dec(f[2], 24, 1);
        }
    for (i = 0; i <= 255; i++)
        s1st_tex_set(sc_dma_tex, 16, 16, 1, 0x060B0000, 16);
    c = s1st_text_cell(2, 10);
    s1st_print_hex(MEM32(0x25FE00C8), c);
}

/* 1ST's three DMA functions (their addresses kept) moved from the SCU's level 1 to level 2: one instruction copied
 * over another, and the level 1 register literals (0x25FE0020) in the third one's pool made level 2's */
LIB(X1DREAM, 0x060609F4) void sc_dma_level2(void)
{
    u32 p = 0x060041D2 & ~3, k;

    sc_dma_fn[0] = 0x060041D2;
    sc_dma_fn[1] = 0x0600405A;
    sc_dma_fn[2] = FN1ST(0x0600406C);
    MEM16(FN1ST(0x0600406C) + 8) = MEM16(0x0600405A + 8);
#pragma GCC unroll 1        /* else the four tests are unrolled past the slot */
    for (k = 0; k <= 3; k++)
        if (MEM32(p + (86 + k) * 4) == 0x25FE0020)
            MEM32(p + (86 + k) * 4) = 0x25FE0040;
}

/* the DMA test started: a texture handle, the test frame now and as a task, the level 2 patch, DSP job 51 (a
 * 100,000-frame period) with two parameter blocks of texture addresses, 29 more chained on the second and the last
 * linked back to the first, "ACTION!" shown, the job ticked */
LIB(X1DREAM, 0x06060A64) void sc_dma_test_start(void)
{
    s32 id, last, i;

    sc_dma_tex = s1st_vdp1_slot_find_free();
    sc_dma_test_frame();
    s1st_task_add(sc_dma_test_frame, 0x100);
    sc_dma_level2();
    sc_dma_job[0] = s1st_tex_addr(0);
    sc_dma_job[1] = s1st_tex_addr(0);
    sc_dma_job[2] = s1st_tex_addr(0);
    sc_dma_job[3] = 0x2000;
    sc_dma_job[4] = 4;
    sc_dma_job[5] = 0;
    sc_dma_job[6] = s1st_tex_addr(0);
    sc_dma_job[7] = s1st_tex_addr(0);
    sc_dma_job[8] = s1st_tex_addr(0);
    sc_dma_job[9] = 32;
    sc_dma_job[10] = 4;
    sc_dma_job[11] = 0;
    id = s1st_dsp_job_new(51, (u32)sc_dma_job, (u32)sc_dma_job_done, 100000);
    for (i = 0; i <= 27; i++)
        s1st_dsp_job_chain(51, (u32)&sc_dma_job[6], 0);
    last = s1st_dsp_job_chain(51, (u32)&sc_dma_job[6], 0);
    s1st_dsp_job_link(last, id);
    s1st_print_str((u32)sc_str_action, s1st_text_cell(10, 10));
    s1st_dsp_tick(id);
}

/* the scene's objects started (the oldest form: the scenery copy whenever the header has bit 1; no scenery
 * textures) */
LIB(X1DREAM, 0x06060B64) void sc_objects_begin_old(void)
{
    u8 *h = *(u8 **)MEM32(0x00290000);
    u16 *count;

    sc_map_header = h;
    if (*h & 2) {
        sc_scenery2 = (u8 *)0x060A000C;
        count = (u16 *)0x060A0008;
    } else {
        sc_scenery2 = (u8 *)0x0029210C;
        count = (u16 *)0x00292108;
    }
    sc_scenery2_count = *count;
    sc_mobjs_init();
    sc_lists_start(sc_scene_lists);
}

/* the scene's start (header slot 0): its objects started and run each frame; with flag 0x151 the DMA test */
LIB(X1DREAM, 0x06060BD0) s32 sc_start_dma_test(void)
{
    sc_objects_begin_old();
    s1st_task_add(sc_lists_frame, 0x100);
    if (x002_flag_test(0x151))
        sc_dma_test_start();
    return 0;
}

/* the actors listed for cell k shown (kind 1) */
LIB(X1DST_I, 0x06060BA0) void sc_area_actors_show(s32 k)
{
    s16 i;

    x002_cut_begin();
    for (i = 0; sc_area_actors[i * 2] != -1; i++)
        if (sc_area_actors[i * 2 + 1] == k)
            ((u8 *)x022_actor_get(sc_area_actors[i * 2]))[92] = 1;
    x002_cut_end();
}

/* to area n (its place: +4 x, +8 z, +10 the facing, +12 the camera's turn): the game state's place (+18) set, a
 * sound, a fade out, the area task stopped, the area selected (its task started again), actor 7 put there facing
 * its way, the scene objects' facings put back, the camera on actor 7 at the facing plus the turn, a fade in */
LIB(X1DST_I, 0x06060C90) void sc_area_warp(s32 n)
{
    u8 *e = sc_area_places + n * 16;
    s32 ang = MEMS16(e + 10), turn = MEMS16(e + 12);

    MEM16(GS + 18) = n;
    s1st_sound_cmd(0x20C);
    n = (s8)n;
    FADE[1] = 15;
    s1st_fade_out(FADE[0], FADE[1]);
    s1st_fade_wait0();
    s1st_task_remove(sc_view_rect_task_at);
    sc_enter(n);
    x022_actor_set_pos(7, MEMS16(e + 4) << 16, MEMS16(e + 8) << 16);
    x022_actor_turn_to(7, ang);
    x022_wait(10);
    ang += turn;
    sc_sobj_angles_restore();
    x022_camera_follow(7, 0);
    MEM16(CAM_BLOCK + 2) = ang;
    MEM16(CAM_ANGLES) = MEM16(CAM_BLOCK);
    MEM16(CAM_ANGLES + 2) = MEM16(CAM_BLOCK + 2);
    s1st_fade_back(FADE[0], FADE[1]);
    s1st_fade_wait0();
    x022_wait(10);
}

/* the facings (+8) of the listed scene objects kept */
LIB(X1DST_I, 0x06060DA4) void sc_sobj_angles_save(void)
{
    s32 i;

    for (i = 0; i < sc_sobj_count; i++)
        sc_sobj_angles[i] = MEM16(sc_obj_get(sc_sobj_ids[i]) + 8);
}

/* the listed scene objects' facings put back and their kind set to 3, and (for each, while it is still below the
 * count) its flag cleared */
LIB(X1DST_I, 0x06060DF8) void sc_sobj_angles_restore(void)
{
    s32 i;

    for (i = 0; i < sc_sobj_count; i++) {
        MEM16(sc_obj_get(sc_sobj_ids[i]) + 8) = sc_sobj_angles[i];
        MEM8(sc_obj_get(sc_sobj_ids[i]) + 92) = 3;
        if (i < sc_sobj_count)
            x002_flag_clear(sc_sobj_flags[i]);
    }
}

/* scenario byte n of force 2 or 3 (flag bytes 0x180 + 8 n, 0xE80 + 8 n: X002's scenario_var for that force); 0 for
 * any other force */
LIB(X1DST_J, 0x0605EB9C) s32 sc_force_var(s32 n, s32 force)
{
    if (force == 2)
        return x002_flagbyte_get(n * 8 + 0x180);
    if (force == 3)
        return x002_flagbyte_get(n * 8 + 0xE80);
    return 0;
}

/* map hook: the light editor (debug, second pad; lib_field2.c's sc_light_edit is X1AHIRU's newer one). Flag 0x13E:
 * the RBG0 editor and its upload (flag 0x110 clear) or the colour ratio editor (set). Else, with flag 0x110: button
 * 0x800 takes the header's light angles back; flag 0x112 clear: the angles turned (0x1000/0x2000, 0x4000/0x8000) and
 * the two words +28/+30 stepped by 8 with a repeat delay; set: the 32 light colours edited (0x2000/0x1000 pick one,
 * 64/0x400, 32/0x100, 16/0x200 its red, green, blue, button 8 all of them, 0x800 back to the header's, 0x4000 flashes
 * it), shown three lines at a time. Then the light's marker drawn and its figures and SGL's polygon counts shown */
LIB(X1FED97, 0x0606072C) void sc_light_edit_old(void)
{
    s32 pos[3], scale[3];
    s32 moved, dr, dg, db, i, k, v;
    u16 *c;

    if (x002_flag_test(0x13E) == 1) {
        if (!x002_flag_test(0x110)) {
            sc_rbg0_edit_old();
            s1st_task_add(sc_rbg0_upload_old, 0);
        } else
            sc_ratio_edit();
        return;
    }
    if (!x002_flag_test(0x110))
        return;
    if (MEM16(PAD2_HELD) & 0x800) {
        MEM16(sc_light + 32) = MEM16(MEM32(sc_map_header + 8));
        MEM16(sc_light + 34) = MEM16(MEM32(sc_map_header + 8) + 2);
    }
    if (!x002_flag_test(0x112)) {
        v = MEMS16(PAD2_HELD);
        if (v & 0x1000)
            MEM16(sc_light + 32) = MEM16(sc_light + 32) + 0x2D8;
        else if (v & 0x2000)
            MEM16(sc_light + 32) = MEM16(sc_light + 32) - 0x2D8;
        v = MEMS16(PAD2_HELD);
        if (v & 0x4000)
            MEM16(sc_light + 34) = MEM16(sc_light + 34) + 0x2D8;
        else if (v & 0x8000)
            MEM16(sc_light + 34) = MEM16(sc_light + 34) - 0x2D8;
        moved = 0;
        if (!sc_fed_delay || sc_fed_speed == 12) {
            v = MEMS16(PAD2_HELD);
            if (v & 0x200) {
                moved = 1;
                MEM16(sc_light + 28) = MEM16(sc_light + 28) + 8;
            } else if (v & 0x400) {
                moved = 1;
                MEM16(sc_light + 28) = MEM16(sc_light + 28) - 8;
            }
            v = MEMS16(PAD2_HELD);
            if (v & 0x20) {
                moved = 1;
                MEM16(sc_light + 30) = MEM16(sc_light + 30) + 8;
            } else if (v & 0x100) {
                moved = 1;
                MEM16(sc_light + 30) = MEM16(sc_light + 30) - 8;
            }
            if (moved) {
                sc_fed_speed += 4;
                if (sc_fed_speed > 12)
                    sc_fed_speed = 12;
                sc_fed_delay = 4;
            } else {
                sc_fed_speed = 0;
                sc_fed_delay = 0;
            }
        }
    } else {
        if (sc_fed_saved != -1)
            ((u16 *)(sc_light + 38))[sc_fed_index] = sc_fed_saved;
        v = MEMS16(PAD2_HELD);
        if (v & 0x800) {
            if (v & 8) {
                for (i = 0; i <= 31; i++)
                    ((u16 *)(sc_light + 38))[i] = ((u16 *)MEM32(sc_map_header + 4))[i];
            } else
                ((u16 *)(sc_light + 38))[sc_fed_index] = ((u16 *)MEM32(sc_map_header + 4))[sc_fed_index];
        }
        dr = 0;
        if (!sc_fed_delay || (MEM16(PAD2_HELD) & 0x80)) {
            dg = 0;
            db = 0;
            v = MEMS16(PAD2_HELD);
            if (v & 64)
                dr = 1;
            else if (v & 0x400)
                dr = -1;
            v = MEMS16(PAD2_HELD);
            if (v & 32)
                dg = 1;
            else if (v & 0x100)
                dg = -1;
            v = MEMS16(PAD2_HELD);
            if (v & 16)
                db = 1;
            else if (v & 0x200)
                db = -1;
            if (MEM16(PAD2_HELD))
                sc_fed_delay = 3;
            v = MEMS16(PAD2_HELD);
            if (v & 0x2000) {
                if (++sc_fed_index > 31)
                    sc_fed_index = 31;
            } else if (v & 0x1000) {
                if (--sc_fed_index < 0)
                    sc_fed_index = 0;
            }
            if (MEM16(PAD2_HELD) & 8) {
                for (i = 0; i <= 31; i++)
                    sc_light_colour_shift(dr, dg, db, (u16 *)(sc_light + 38) + i);
            } else
                sc_light_colour_shift(dr, dg, db, (u16 *)(sc_light + 38) + sc_fed_index);
        }
        sc_fed_saved = -1;
        if (MEM16(PAD2_HELD) & 0x4000) {
            c = (u16 *)(sc_light + 38) + sc_fed_index;
            sc_fed_saved = *c;
            *c = 31;
        }
        sc_light_gouraud();
        s1st_debug_print(sc_str_no_rgb, 28, 13);
        for (i = 0; i <= 2; i++) {
            if ((sc_fed_index == 0 && i == 0) || (sc_fed_index == 31 && i == 2)) {
                for (k = 0; k <= 12; k++)
                    s1st_debug_print(sc_str_blank, k + 28, i + 14);
            } else {
                v = ((u16 *)(sc_light + 36))[sc_fed_index + i];
                s1st_debug_print_dec(v >> 10 & 31, 32, i + 14);
                s1st_debug_print_dec(v >> 5 & 31, 29, i + 14);
                s1st_debug_print_dec(v & 31, 26, i + 14);
                s1st_debug_print_dec(sc_fed_index + i - 1, 22, i + 14);
                if (i == 1)
                    s1st_debug_print(sc_str_arrow, 26, i + 14);
            }
        }
    }
    if (sc_fed_delay > 0)
        sc_fed_delay--;
    sc_fed_point[0] = 0x3C0000;
    sc_fed_point[1] = 0x100000;
    sc_fed_point[2] = 0xF00000;
    s1st_load_matrix(sc_light + 104);
    s1st_0FAE8();
    s1st_calc_point(sc_fed_point[0], sc_fed_point[1], sc_fed_point[2], pos);
    s1st_load_matrix(sc_light + 104);
    scale[0] = 0x10000;
    scale[1] = 0x10000;
    scale[2] = 0x10000;
    sc_model_draw_at((u32)sc_fed_model, pos, scale, (s16 *)(sc_light + 32));
    s1st_debug_print_hex(MEMS16(sc_light + 32), 32, 22);
    s1st_debug_print_hex(MEMS16(sc_light + 34), 32, 23);
    x006_light_vector(MEM32(sc_light), MEM32(sc_light + 4), MEM32(sc_light + 8));
    s1st_debug_print_hex(MEM16(0x060FFC76), 32, 2);
    s1st_debug_print(sc_str_pnts, 30, 2);
    s1st_debug_print_hex(MEM16(0x060FFC74), 32, 3);
    s1st_debug_print(sc_str_tpol, 30, 3);
    s1st_debug_print_hex(MEM16(0x060FFCA4), 32, 4);
    s1st_debug_print(sc_str_dpol, 30, 4);
    s1st_debug_print_dec(MEMS16(sc_light + 28), 29, 25);
    s1st_debug_print_dec(MEMS16(sc_light + 30), 29, 26);
}

/* the RBG0 palette editor (second pad): its red, green and blue offsets (0x800 zeroes them) stepped by 64/0x400,
 * 32/0x100, 16/0x200 every fourth frame (every frame with 0x80 held), shown, and applied to a copy of the header's
 * palette (+64) */
LIB(X1FED97, 0x06060DB4) void sc_rbg0_edit_old(void)
{
    s32 v, i;

    if (MEM16(PAD2_HELD) & 0x800) {
        sc_rbg0_r = 0;
        sc_rbg0_g = 0;
        sc_rbg0_b = 0;
    }
    if (!sc_rbg0_rep_r || (MEM16(PAD2_HELD) & 0x80)) {
        v = MEMS16(PAD2_HELD);
        if (v & 64)
            sc_rbg0_r++;
        else if (v & 0x400)
            sc_rbg0_r--;
        sc_rbg0_rep_r = 4;
    }
    if (!sc_rbg0_rep_g || (MEM16(PAD2_HELD) & 0x80)) {
        v = MEMS16(PAD2_HELD);
        if (v & 32)
            sc_rbg0_g++;
        else if (v & 0x100)
            sc_rbg0_g--;
        sc_rbg0_rep_g = 4;
    }
    if (!sc_rbg0_rep_b || (MEM16(PAD2_HELD) & 0x80)) {
        v = MEMS16(PAD2_HELD);
        if (v & 16)
            sc_rbg0_b++;
        else if (v & 0x200)
            sc_rbg0_b--;
        sc_rbg0_rep_b = 4;
    }
    if (sc_rbg0_rep_r > 0)
        sc_rbg0_rep_r--;
    if (sc_rbg0_rep_g > 0)
        sc_rbg0_rep_g--;
    if (sc_rbg0_rep_b > 0)
        sc_rbg0_rep_b--;
    s1st_debug_print(sc_str_rbg0_r, 24, 20);
    s1st_debug_print_dec(sc_rbg0_r, 24, 21);
    s1st_debug_print(sc_str_rbg0_g, 24, 22);
    s1st_debug_print_dec(sc_rbg0_g, 24, 23);
    s1st_debug_print(sc_str_rbg0_b, 24, 24);
    s1st_debug_print_dec(sc_rbg0_b, 24, 25);
    s1st_dma_copy(sc_rbg0_pal, MEM32(sc_map_header + 64), 0x200);
    for (i = 0; i <= 255; i++)
        sc_colour_shift_at(sc_rbg0_r, sc_rbg0_g, sc_rbg0_b, sc_rbg0_pal + i);
}

/* task: once SGL's byte 0x060FFC13 isn't 1, the edited palette copied to RBG0's colours (CRAM + 0xA00) and the task
 * removed */
LIB(X1FED97, 0x06060F80) void sc_rbg0_upload_old(void)
{
    if (MEMS8(0x060FFC13) != 1) {
        s1st_dma_copy(0x25F00A00, sc_rbg0_pal, 0x200);
        s1st_task_remove(sc_rbg0_upload_old);
    }
}

/* the HQ's menu (X026 loaded at 0x06078000) beside the portrait of `face`, with line msg: deposit (msg + 1),
 * withdraw (msg + 7, label 0x9EF both), the party screen (the party trimmed to 12 first; msg + 18 when nobody is in
 * reserve); left (-1 or 0, returned) */
LIB(X1FNK1_J, 0x0605E580) s32 sc_hq_menu(s32 face, s32 msg)
{
    s32 r;

    x022_portrait_open(face, 44, 52, 0x80);
    s1st_file_load_wait(0x1DB, 0x06078000);
    x003_msg_window(msg, 90, 20, 0x81);
    s1st_load_wait();
    for (;;) {
        r = x026_hq_menu(0);
        x003_windows_close_all();
        if (r == -1 || r == 0) {
            x022_portrait_close(face);
            return r;
        }
        if (r == 1)
            x026_deposit(msg + 1, 0x9EF);
        else if (r == 2)
            x026_withdraw(msg + 7, 0x9EF);
        else if (r == 3) {
            x002_force_party_resize(12);
            if (!x002_force_list(2, 0))
                x003_msg_window(msg + 18, 90, 20, 0x81);
            else {
                x022_portrait_close(face);
                x026_party_screen();
                x022_portrait_open(face, 44, 52, 0x80);
            }
        }
        x003_msg_window(msg, 90, 20, 0x81);
    }
}

/* after an action in battle: monsters (0x80-0xBB) with bit 7 of +15 that fell (no HP, on the field) taken off the
 * HQ figures. Then, when `leader` is the force's HQ owner and X007's last action (+0 0, +6 above 0) felled a monster
 * (+8) whose class gives this force a figure and the 8 scenario variables have room: it is added, shows a balloon,
 * turns to the leader, says its line and asks; yes: it walks to the leader, both named in line 0xA13, jingle 0x107;
 * no: line 0xA14, it is taken off again, jingle 0x103. Its object freed and it off the field. The monster, or 0 */
LIB(X1FNK1_J, 0x060600A8) s32 sc_figure_recruit(s32 leader)
{
    s32 u, g, k;
    u8 *r;

    for (u = 0x80; u <= 0xBB; u++) {
        r = (u8 *)x002_get_unit_record(u);
        if (!MEMS16(r + 0x82) && r[0x99] && (r[15] & 0x80))
            sc_unit_figure_remove_at(u);
    }
    if (sc_hq_owner() != leader)
        return 0;
    r = X007_STATE;
    if (MEMS16(r) || MEMS16(r + 6) <= 0)
        return 0;
    u = MEMS16(r + 8);
    if (u <= 127)
        return 0;
    r = (u8 *)x002_get_unit_record(u);
    if (MEMS16(r + 0x82) > 0)
        return 0;
    g = sc_hq_figure(r[120]);
    if (!g)
        return 0;
    k = sc_svar_count();
    if (k <= sc_svars_list(0))
        return 0;
    if (sc_unit_figure_add_at(u) == -1)
        return 0;
    x002_cut_begin();
    x022_actor_emote(u, 0);
    x022_wait(15);
    x022_camera_follow(u, 1);
    x022_actor_turn_toward(u, leader);
    x022_wait(15);
    sc_figure_say(u, sc_hq_class_x(g));
    x003_msg_arg_set(u, 1);
    FADE[5] = 0xA13;
    x022_say(-1, 0x80);
    while (PAD_HELD)
        s1st_wait_frames(1);
    k = x021_yes_no(0);
    x003_windows_close_all();
    if (!k) {
        r = (u8 *)x022_actor_get(leader, 1);
        x022_actor_walk_to(u, MEM32(r + 12), MEM32(r + 20));
        x022_actor_wait_move(u);
        x022_camera_follow(leader, 1);
        x022_actor_set_pos(u, 0x10000000, 0x10000000);
        x003_msg_arg_set(leader, 1);
        x003_msg_arg_set(u, 1);
        FADE[5] = 0xA13;
        x022_say(-1, 0x80);
        k = 0x107;
    } else {
        x022_camera_follow(leader, 1);
        x022_actor_set_pos(u, 0x10000000, 0x10000000);
        x003_msg_arg_set(u, 1);
        FADE[5] = 0xA14;
        x022_say(-1, 0x80);
        sc_unit_figure_remove_at(u);
        k = 0x103;
    }
    s1st_sound_cmd(k);
    s1st_jingle_wait();
    s1st_wait_frames(2);
    x003_windows_close_all();
    x007_unit_obj_free(u);
    ((u8 *)x002_get_unit_record(u))[0x99] = 0;
    ((u8 *)x002_get_unit_record(u))[0x98] = 0;
    x002_cut_end();
    return u;
}

/* each frame: the light's vector drifts. The camera's position of a frame ago (through the light's matrix) moves its
 * x; the x offset falls by cos(yaw - 0x2000) x 8 and the y offset rises by 3 + |sin(yaw - 0x2000) x 4| (each back
 * to 0 past 0x3E000000); the z offset is cos(a) x 16 with a stepping by 0x100; the camera's position kept, the
 * line scroll table filled */
LIB(X1HIGASI, 0x0605F8F8) void sc_light_drift(void)
{
    s32 pt[3], x, d;
    u8 *l = x006_light_get();

    s1st_push_matrix();
    s1st_load_matrix(l + 104);
    s1st_calc_point(sc_drift_cam[0], sc_drift_cam[1], sc_drift_cam[2], pt);
    s1st_pop_matrix();
    x = sc_drift_shift[0] - pt[0] / 2;
    sc_drift_shift[0] = x;
    sc_drift_shift[1] = 0;
    x006_light_vector(sc_drift_base[2] + sc_drift_off[2] - x, sc_drift_base[1] + sc_drift_off[1],
                      sc_drift_base[0] + sc_drift_off[0]);
    d = s1st_mulfx(s1st_cos((s16)(MEM16(CAM_ANGLES + 2) - 0x2000)), 0x80000);
    x = sc_drift_off[2] - d;
    sc_drift_off[2] = x;
    if (x > 0x3E000000)
        sc_drift_off[2] = 0;
    if (DRIFT_SIN() >= 0)
        sc_drift_off[1] = sc_drift_off[1] + 0x30000 + DRIFT_SIN();
    else
        sc_drift_off[1] = sc_drift_off[1] + 0x30000 - DRIFT_SIN();
    if (sc_drift_off[1] > 0x3E000000)
        sc_drift_off[1] = 0;
    sc_drift_off[0] = s1st_cos(sc_drift_ang) << 4;
    sc_drift_ang += 0x100;
    sc_drift_cam[0] = MEM32(0x06023AE0);
    sc_drift_cam[1] = MEM32(0x06023AE4);
    sc_drift_cam[2] = MEM32(0x06023AE8);
    sc_wave_apply();
}

/* the scene's event (0x0605E3C8) run as a cutscene; 0 */
LIB(X1LEMIN2, 0x0605E3A0) s32 sc_event_cutscene(void)
{
    x002_cut_begin();
    sc_event_body();
    x002_cut_end();
    return 0;
}


/* area n (its first cell, width and height) shown: every listed actor hidden (kind 0); each of the 4 x 4 cells
 * inside it opened (its byte cell x 4 - 64) and its actors shown, the others closed (sc_area_cell_off); the
 * rectangle kept in 512ths (z flipped: 3 - the last row to 4 - the first) and the screen step applied; none inside:
 * 0 to 0x800 */
LIB(X1DST_I, 0x060609FC) void sc_enter_areas(s32 n)
{
    s8 *a = sc_area_table + n * 3;
    s32 cell = a[0], x0 = cell % 4, y0 = cell / 4, x1 = a[1] - 1 + x0, y1 = a[2] - 1 + y0, x, y, k;
    s8 *p;

    sc_view_rect[2] = 4;
    sc_view_rect[0] = 4;
    sc_view_rect[3] = -1;
    sc_view_rect[1] = -1;
    x002_cut_begin();
    for (p = sc_area_actors; *p != -1; p += 2)
        ((u8 *)x022_actor_get(*p))[92] = 0;
    x002_cut_end();
    for (k = 0; k <= 15; k++) {         /* row y, column x (two loops in the original) */
        y = k >> 2;
        x = k & 3;
        if (y >= y0 && y <= y1 && x >= x0 && x <= x1) {
            if (x < sc_view_rect[0])
                sc_view_rect[0] = x;
            if (x > sc_view_rect[1])
                sc_view_rect[1] = x;
            if (y < sc_view_rect[2])
                sc_view_rect[2] = y;
            if (y > sc_view_rect[3])
                sc_view_rect[3] = y;
            sc_area_cells[k] = k * 4 - 64;
            sc_area_actors_show(k);
        } else
            sc_area_cells[k] = sc_area_cell_off * 4 - 64;
    }
    if (sc_view_rect[0] == 4) {
        sc_view_rect[2] = 0;
        sc_view_rect[0] = 0;
        sc_view_rect[3] = 0x800;
        sc_view_rect[1] = 0x800;
    } else {
        sc_view_rect[0] = sc_view_rect[0] << 9;
        sc_view_rect[1] = (sc_view_rect[1] + 1) << 9;
        y1 = sc_view_rect[3];
        y = sc_view_rect[2];
        sc_view_rect[2] = (3 - y1) << 9;
        sc_view_rect[3] = (4 - y) << 9;
        s1st_0CE84(sc_area_cells);
    }
}

/* `who` says guest line 0xA14 + k (in battle, flag 0x103: 0xA15 for k above 4, else 0xA14) */
LIB(X1FNK1_J, 0x0606005C) void sc_figure_say(s32 who, s32 k)
{
    if (x002_flag_test(0x103))
        k = k > 4;
    FADE[5] = 0xA14 + k;
    x022_say(who, 0x80);
}

