/* The scene library: functions two scene files share, from batch scn_04 (X1BTL309-312 and their partners X1BTL89,
 * X1BTL320, X1DAIDAI, X1BTL316, X1BTL91, X1BTL92, X1TM_OC; tools/decomp/scenes.py).
 *
 * The battle maps' set-ups (header slot 0: the map header and its scenery, the model objects, the scene's object
 * lists, X006's map hooks, a line-scroll wave or lit props), a light swaying on a 46-frame cycle, the backdrop's
 * colour ramp from the light's height, a glow texture on chosen props, the units inside a battle region (X012's
 * triangle test), the lightning of battle 11 (64 sparks of 44 bytes {s32 x, y, z, bend, width, screen point (+20),
 * second point (+28), depth (+36), index (+40)} joined by 64 links of 16 bytes {spark a, spark b, 6000, bolt id}, drawn
 * as distorted sprites between the two sparks' screen points, their colours flickering), and battle 12's water (two
 * 128-colour ramps, VDP1 texture slots and DSP jobs, scrolled by a per-frame table update). */
#include "scene.h"

#define s1st_cos            CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's cosine (16.16) */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_mtx_push       CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_mtx_pop        CALLF(0x06015650, void, (void))        /* the matrix popped */
#define s1st_mtx_unit       CALLF(0x0601568A, void, (s32))         /* the matrix reset (identity) */
#define s1st_15676          CALLF(0x06015676, void, (void))        /* the unit matrix pushed */
#define s1st_05544          CALLF(FN1ST(0x06005544), void, (u32, u32))    /* SGL */
#define s1st_DEC0           CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s1st_gouraud_fill   CALLF(0x060135AC, void, (s32, u16 *))  /* a Gouraud table built from a colour */
#define s1st_tex_free       CALLF(FN1ST(0x060139F8), s32, (s32))          /* a VDP1 texture slot freed */
#define s1st_tex_addr       CALLF(FN1ST(0x06013BEC), u32, (s32))          /* texture handle i's VRAM address */
#define s1st_dsp_job_new    CALLF(FN1ST(0x06015174), s32, (u32, u32, u32, u32))    /* (program, params, callback, period) */
#define s1st_dsp_job_chain  CALLF(FN1ST(0x060152A0), s32, (u32, u32, u32))         /* a job chained after the last one */
#define s1st_clear_words    CALLF(FN1ST(0x0601706C), void, (void *, s32))  /* n longs cleared */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (const void *, u32))
#define s1st_CD5C           CALLF(FN1ST(0x0600CD5C), void, (s32))
#define s1st_C9F4           CALLF(FN1ST(0x0600C9F4), s32, (s32 *, s32 *))  /* a point onto the screen (its depth) */
#define x006_hooks_set      CALLF(0x06043D24, void, (const void *))  /* X006 export 3: the map's hooks from a list */
#define x006_light_set_vec  CALLF(0x06043E44, void, (s32, s32, s32))   /* X006 export 27 */
#define x006_light          CALLF(0x06043E5C, u8 *, (void))        /* X006 export 29: the light record */
#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 / X008 export 1: a unit's object */
#define x012_in_triangle    CALLF(0x06070204, s32, (s32, s32, s32, s32, s32, s32, s32, s32))   /* X012 export 43 */

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front, +0x102 the group */
#define SGL_BUSY            0x060FFC13
#define CAMERA_POS          0x06023AE0
#define CAMERA_AT           0x06023AD0
#define CAMERA_ROLL         0x06023A1C          /* s16 */

/* the map header kept and its scenery table (the copy at 0x060A0000 when the header has bit 1 and not bit 7, else
 * in place), as every set-up below starts */
#define MAP_SCENERY(hdr, recs, count)                                                                               \
    do {                                                                                                            \
        u8 *h_ = *(u8 **)MEM32(0x00290000);                                                                         \
        hdr = h_;                                                                                                   \
        if ((*h_ & 2) && !(*h_ & 0x80)) {                                                                           \
            recs = (u8 *)0x060A000C;                                                                                \
            count = MEMS16(0x060A0008);                                                                             \
        } else {                                                                                                    \
            recs = (u8 *)0x0029210C;                                                                                \
            count = MEMS16(0x00292108);                                                                             \
        }                                                                                                           \
    } while (0)

/* in-file data and the scene functions these call */
LIBSYM(X1BTL309, 0x06064C80) extern s16 sc_scenery_main_count;
LIBSYM(X1BTL309, 0x06064C84) extern u8 *sc_scenery_main;        /* the scenery records where X006 reads them */
LIBSYM(X1BTL309, 0x06064C88) extern u8 *sc_map_header;          /* the map's header (MPD) */
LIBSYM(X1BTL309, 0x060629BC) extern SceneList sc_scene_lists[]; /* the scene's object lists */
LIBSYM(X1BTL309, 0x060629DC) extern const u8 sc_map_hooks[];    /* X006's hooks {index, function}, -1 ends */
LIBSYM(X1BTL309, 0x0605FA90) extern void sc_mobjs_init(void);
LIBSYM(X1BTL309, 0x0605FB10) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL309, 0x0605FB9C) extern void sc_lists_frame(void);
LIBSYM(X1BTL309, 0x06060264) extern void sc_wave_make(s32 amp, s32 n);
LIBSYM(X1BTL309, 0x06060330) extern void sc_wave_upload(void);
LIBSYM(X1BTL309, 0x06060360) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL310, 0x06064E7C) extern SceneList sc_scene_lists[];
LIBSYM(X1BTL310, 0x06064F08) extern SceneList sc_scene_lists_f4[];  /* the lists on front 4 */
LIBSYM(X1BTL310, 0x06064F30) extern s16 sc_sway_t;               /* the light's sway: its frame counter */
LIBSYM(X1BTL310, 0x06064F34) extern s32 sc_sway_z;
LIBSYM(X1BTL310, 0x06064F38) extern s32 sc_sway_x;
LIBSYM(X1BTL310, 0x06064F48) extern const u8 sc_map_hooks[];
LIBSYM(X1BTL310, 0x06064F60) extern const u8 sc_map_hooks_f4[];
LIBSYM(X1BTL310, 0x060675FC) extern s32 sc_sway_amp;
LIBSYM(X1BTL310, 0x0606707C) extern u8 **sc_btl_tables;          /* the battle's placement tables 1-4 (0: none) */
LIBSYM(X1BTL310, 0x06067870) extern s16 sc_prop_count;           /* the lit scenery's records */
LIBSYM(X1BTL310, 0x06067880) extern u16 sc_glowtex_cols[12];        /* the glow texture's colours */
LIBSYM(X1BTL310, 0x060678A0) extern u16 sc_backdrop_pal[256];    /* the backdrop's palette, kept */
LIBSYM(X1BTL310, 0x06067AA0) extern u8 *sc_props;
LIBSYM(X1BTL310, 0x06067AA8) extern u8 *sc_map_header;
LIBSYM(X1BTL310, 0x06067D18) extern u32 sc_glow_slot;            /* the glow texture's VDP1 slot */
LIBSYM(X1BTL310, 0x06067D20) extern u16 sc_prop_gouraud[128];    /* the props' Gouraud table (32 x 4 colours) */
LIBSYM(X1BTL310, 0x06067E50) extern s32 sc_prop_slot;            /* the Gouraud table's VDP1 slot */
LIBSYM(X1BTL310, 0x06067E58) extern s16 sc_prop_ang_b[2];
LIBSYM(X1BTL310, 0x06067E60) extern s16 sc_prop_ang[3];          /* the light's turn about x, y for the props */
LIBSYM(X1BTL310, 0x060618DC) extern void sc_mobjs_init(void);
LIBSYM(X1BTL310, 0x0606195C) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL310, 0x060619E8) extern void sc_lists_frame(void);
LIBSYM(X1BTL310, 0x06062158) extern void sc_palette_shift(s32 dr, s32 dg, s32 db);
LIBSYM(X1BTL310, 0x060621C8) extern s32 sc_palette_tint(s32 dr, s32 dg, s32 db);
LIBSYM(X1BTL310, 0x0606237C) extern void sc_backdrop_restore(void);
LIBSYM(X1BTL310, 0x06062D08) extern void sc_line_colours_upload(void);
LIBSYM(X1BTL310, 0x06062EFC) extern void sc_props_init(void);
LIBSYM(X1BTL311, 0x0606218C) extern const u8 sc_bolt_gfx[];      /* the bolt's texture (compressed) */
LIBSYM(X1BTL311, 0x060622A6) extern s16 sc_bolt_spin;            /* the bolts' turn about y */
LIBSYM(X1BTL311, 0x060622A8) extern s32 sc_spark_next;           /* where the next free spark is looked for */
LIBSYM(X1BTL311, 0x060622AC) extern s32 sc_link_next;
LIBSYM(X1BTL311, 0x060622B0) extern s32 sc_bolt_id;              /* the last bolt's id (1-200) */
LIBSYM(X1BTL311, 0x060622B4) extern u16 sc_bolt_cmd[16];         /* the distorted sprite's command */
LIBSYM(X1BTL311, 0x06062304) extern SceneList sc_scene_lists[];
LIBSYM(X1BTL311, 0x06062338) extern const u8 sc_map_hooks[];
LIBSYM(X1BTL311, 0x06064910) extern s32 sc_ring_bolts[8];        /* the eight bolts of sc_bolt_ring */
LIBSYM(X1BTL311, 0x06064940) extern s8 sc_bolt_flash;            /* -1, or the spark lit (counting up) */
LIBSYM(X1BTL311, 0x06064950) extern s32 sc_sparks[64 * 11];
LIBSYM(X1BTL311, 0x06065450) extern s32 sc_bolt_org[3];          /* the last bolt's start: the sparks turn about it */
LIBSYM(X1BTL311, 0x0606545C) extern s32 sc_bolt_slot;            /* the texture's VDP1 slot handle */
LIBSYM(X1BTL311, 0x06065460) extern s32 sc_bolt_tex;             /* its slot */
LIBSYM(X1BTL311, 0x06065470) extern u32 sc_links[64 * 4];
LIBSYM(X1BTL311, 0x06065870) extern s32 sc_bolt_col;             /* the colour table's slot */
LIBSYM(X1BTL311, 0x06065878) extern u16 sc_bolt_cols[4];         /* its four colours */
LIBSYM(X1BTL311, 0x06065880) extern s32 sc_bolt_col_slot;        /* its slot handle */
LIBSYM(X1BTL311, 0x06065884) extern u8 sc_bolt_tick;             /* frames since the colours changed */
LIBSYM(X1BTL311, 0x06065888) extern u32 sc_bolt_n;               /* the last bolt's segments */
LIBSYM(X1BTL311, 0x06065890) extern s16 sc_scenery_main_count;
LIBSYM(X1BTL311, 0x06065AA0) extern u8 *sc_scenery_main;
LIBSYM(X1BTL311, 0x06065AA4) extern u8 *sc_map_header;
LIBSYM(X1BTL311, 0x06060AE4) extern void sc_mobjs_init(void);
LIBSYM(X1BTL311, 0x06060B64) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL311, 0x060610AC) extern void sc_wave_make(s32 amp, s32 n);
LIBSYM(X1BTL311, 0x060611A8) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL312, 0x0606451C) extern u32 sc_water_vram[16];       /* [0] and [15]: the two layers' VRAM */
LIBSYM(X1BTL312, 0x060644C4) extern u8 sc_water_job[];           /* the DSP job's parameters */
LIBSYM(X1BTL312, 0x060644EC) extern u32 sc_water_jobs[30];       /* the two chained jobs (60 bytes each) */
LIBSYM(X1BTL312, 0x06064650) extern u16 sc_water_cols[256];      /* two 128-colour ramps */
LIBSYM(X1BTL312, 0x06064750) extern u32 sc_water_tex[2];         /* the two layers' texture slots */
LIBSYM(X1BTL312, 0x06066790) extern u32 sc_water_cmd[36];        /* the six 24-byte jobs the scroll rewrites */
LIBSYM(X1BTL312, 0x06066920) extern s16 sc_scenery_main_count;
LIBSYM(X1BTL312, 0x06066B30) extern u8 *sc_scenery_main;
LIBSYM(X1BTL312, 0x06066B34) extern u8 *sc_map_header;
LIBSYM(X1BTL312, 0x06061ED4) extern SceneList sc_scene_lists[];
LIBSYM(X1BTL312, 0x06061F08) extern const u8 sc_map_hooks[];
LIBSYM(X1BTL312, 0x0605F64C) extern void sc_mobjs_init(void);
LIBSYM(X1BTL312, 0x0605F6CC) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL312, 0x0605FF74) extern void sc_wave_make(s32 amp, s32 n);
LIBSYM(X1BTL312, 0x06060070) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL312, 0x06061818) extern void sc_mesh_drops2(u8 *m, s32 mode);

/* this part's functions called before their definitions */
void sc_btl310_setup(void);
void sc_props_init3(void);
void sc_backdrop_ramp(void);
s32 sc_tri_units(s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s16 *out, s16 *count);
void sc_bolts_draw(void);
s32 *sc_spark_alloc(void);
u32 *sc_link_alloc(void);
s32 sc_bolt_line(s32 *from, s32 *to, s32 n, s32 amp);
void sc_bolt_colours(void);
void sc_water_scroll(s32 unused, s32 t);
void sc_water_colours_init(void);
void sc_water_start(void);

/* the battle set-up of X1BTL309 and X1BTL89: the map's scenery, the model objects, the scene's lists, the scenery's
 * textures with the header's shade, X006's hooks, the line-scroll wave (amplitude 0x83, 0x100000) */
LIB(X1BTL309, 0x06060138) void sc_btl309_setup(void)
{
    MAP_SCENERY(sc_map_header, sc_scenery_main, sc_scenery_main_count);
    sc_mobjs_init();
    sc_lists_start(sc_scene_lists);
    sc_scenery_tags((s8)MEMS16(MEM32(sc_map_header + 12) + 12));
    x006_hooks_set(sc_map_hooks);
    sc_wave_make(0x83, 0x100000);
}

/* header slot 0: the set-up, then the objects (priority 0x100) and the wave (10) each frame */
LIB(X1BTL309, 0x060601E4) s32 sc_btl309_start(void)
{
    sc_btl309_setup();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_wave_upload, 10);
    return 0;
}

/* a 64-wide table's u16 at (x, y) */
LIB(X1BTL309, 0x06061868) u16 sc_cell16(s32 x, s32 y, s16 *t)
{
    return t[(s16)y * 64 + (s16)x];
}

/* a unit's sprite (a battle object, +92 = 1) given draw mode 3 (on) or 0 in its +88 record's +4 */
LIB(X1BTL310, 0x06060728) void sc_unit_sprite_mode(s32 unit, s32 on)
{
    u8 *o = x007_unit_obj(unit);
    u16 *p, v;

    if (o && o[92] == 1) {
        p = (u16 *)(MEM32(o + 88) + 4);
        v = *p & 0xFFF8;
        *p = v;
        if (on)
            *p = v | 3;
    }
}

/* each frame: the light swings (1 + cos on a 46-frame cycle) while drifting along x and z */
LIB(X1BTL310, 0x06061DB0) void sc_light_sway2(void)
{
    s16 t = sc_sway_t, k;
    s32 a;

    k = t % 46;
    sc_sway_t = t + 1;
    a = s1st_slMulFX(0x10000, s1st_cos((s16)(k * 0x590)) + 0x10000);
    sc_sway_amp = a;
    x006_light_set_vec(sc_sway_x, ((MEMS16(sc_map_header + 78) + 6) << 16) - a / 2, sc_sway_z + a);
    sc_sway_z += 0xCCC;
    sc_sway_x += 0x51E;
    if (sc_sway_z > 0x75300000)
        sc_sway_z = 0;
    if (sc_sway_x > 0x75300000)
        sc_sway_x = 0;
}

/* the battle set-up of X1BTL310 and X1DAIDAI: on front 4 the second lists and hooks, the lit props, a fixed light;
 * elsewhere the props with the glow table, the palette tinted at the battle's start (-12, -11, 0) and shifted
 * (-8, -8, -13) */
LIB(X1BTL310, 0x06061F38) void sc_btl310_setup(void)
{
    s32 *l;

    MAP_SCENERY(sc_map_header, sc_props, sc_prop_count);
    sc_mobjs_init();
    if (GS[0x101] == 4) {
        sc_lists_start(sc_scene_lists_f4);
        x006_hooks_set(sc_map_hooks_f4);
        sc_props_init();
        s1st_CD5C(16);
        s1st_DEC0(16);
        l = (s32 *)x006_light();
        *(s16 *)(l + 3) = -40;
        l[2] = 0x02000000;
        l[1] = 0xFF900000;
        l[0] = 0xFF5C0000;
    } else {
        sc_lists_start(sc_scene_lists);
        x006_hooks_set(sc_map_hooks);
        sc_props_init3();
        if (*(s16 *)(GS + 24) == 0) {
            s1st_DEC0(1);
            sc_palette_tint(-12, -11, 0);
        }
        sc_palette_shift(-8, -8, -13);
    }
}

/* header slot 0: the set-up, the objects each frame, and off front 4 the backdrop's ramp and its upload */
LIB(X1BTL310, 0x06062068) s32 sc_btl310_start(void)
{
    sc_btl310_setup();
    s1st_task_add(sc_lists_frame, 0x100);
    if (GS[0x101] != 4) {
        s1st_task_add(sc_backdrop_ramp, 0x100);
        s1st_task_add(sc_backdrop_restore, 10);
    }
    return 0;
}

/* the backdrop's 256-line colour ramp from the light's height (+0x9C) against its +30: dark grey above the horizon,
 * lightening over len lines, then light blue */
LIB(X1BTL310, 0x0606223C) void sc_backdrop_ramp(void)
{
    u8 *l = x006_light();
    u16 *c = sc_backdrop_pal;
    s32 h, top, len, k, j, r, g, b;

    h = 123 - ((s16)(MEMS32(l + 0x9C) / 65536) - MEMS16(l + 30));
    len = 112;
    if (h >= 0)
        len = h > 0xC4 ? 22 : 88 - h * 66 / 196;
    top = h < 0 ? 0 : h;
    for (k = 0; k <= 0xFF; k++) {
        if (k < h) {
            r = g = b = 8;
        } else if (k >= top + len || k < top) {
            r = 18;
            g = 26;
            b = 30;
        } else {
            j = k - top;
            r = 8 + s1st___sdivsi3(j * 10, len);
            g = 8 + s1st___sdivsi3(j * 18, len);
            b = 8 + s1st___sdivsi3(j * 22, len);
        }
        *c++ = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
    }
}

/* the glow texture (8 x 8, its 12 colours grey) in a new VDP1 slot, given to every polygon of the props whose +56 is
 * id (all 8 models: texture on, +1 bit 3 cleared, +4 bit 2 set, +8 the slot / 8) */
LIB(X1BTL310, 0x060623AC) void sc_props_glow(s32 id)
{
    s16 k, i, m, n, j;
    u16 slot8;
    u16 count;
    u8 *b, *mdl, *a;

    id = (s16)id;
    for (k = 0; k <= 11; k++)
        sc_glowtex_cols[k] = 0x4210;
    sc_glow_slot = s1st_vdp1_slot_alloc((s16)s1st_vdp1_slot_find_free(), 8, 8, 2, 0x060B0000, 0);
    slot8 = (s32)sc_glow_slot / 8;
    count = sc_prop_count;
    b = sc_props;
    for (i = 0; i < count; i++, b += 60) {
        if (MEMS16(b + 56) != id)
            continue;
        for (m = 0; m <= 7; m++) {
            mdl = (u8 *)(MEM32(b + m * 4) & 0x7FFFFFFF);
            n = MEM32(mdl + 12);
            a = (u8 *)MEM32(mdl + 16);
            for (j = 0; j < n; j++, a += 12) {
                a[1] &= 0xF7;
                MEM16(a + 4) |= 4;
                MEM16(a + 8) = slot8;
            }
        }
    }
}

/* the glow texture's colours to its slot (unless SGL is busy) */
LIB(X1BTL310, 0x060624A4) void sc_glow_upload(void)
{
    s32 k;

    if (MEM8(SGL_BUSY))
        return;
    for (k = 0; k <= 11; k++)
        ((u16 *)sc_glow_slot)[k] = sc_glowtex_cols[k];
}

/* the props set up as sc_props_init with another Gouraud ramp (32 entries, 4 each), the light's turn from the map
 * header's (+8) */
LIB(X1BTL310, 0x06062D38) void sc_props_init3(void)
{
    u16 *g;
    s32 k;
    s16 a0, a1;

    sc_prop_slot = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 16, 16, 2, 0x060B0000, 0);
    s1st_gouraud_fill(0x4210, sc_prop_gouraud);
    for (k = 0; k <= 3; k++) {
        g = sc_prop_gouraud + k;
        g[0] = 0x1800;
        g[4] = 0x2040;
        g[8] = 0x2440;
        g[12] = 0x3082;
        g[16] = 0x2840;
        g[20] = 0x3082;
        g[24] = 0x3082;
        g[28] = 0x3082;
        g[32] = 0x3082;
        g[36] = 0x40C4;
        g[40] = 0x40C4;
        g[44] = 0x38C4;
        g[48] = 0x38C4;
        g[52] = 0;
        g[56] = 0x40C4;
        g[60] = 0x40C4;
        g[64] = 0x40C4;
        g[68] = 0x5106;
        g[72] = 0x40C4;
        g[76] = 0x4906;
        g[80] = 0x3042;
        g[84] = 0x4906;
        g[88] = 0x4906;
        g[92] = 0x5148;
        g[96] = 0x5148;
        g[100] = 0x4906;
        g[104] = 0x5148;
        g[108] = 0x5148;
        g[112] = 0x5148;
        g[116] = 0x5148;
        g[120] = 0x5948;
        g[124] = 0x598A;
    }
    sc_prop_ang[2] = 0;
    a0 = *(s16 *)MEM32(sc_map_header + 8);
    sc_prop_ang[0] = a0;
    a1 = *(s16 *)(MEM32(sc_map_header + 8) + 2);
    sc_prop_ang[1] = a1;
    sc_prop_ang_b[0] = a0;
    sc_prop_ang_b[1] = a1;
    s1st_task_add(sc_line_colours_upload, 10);
}

/* is a unit inside region k of the front's table (kind 3 a triangle, else a quad as two triangles: corners 1, 2, 4
 * and 3, 2, 4); the units found go to out / *count when given (*count cleared first) */
LIB(X1BTL310, 0x06063AC8) s32 sc_region_units(s32 region, s16 *out, s16 *count)
{
    u8 *t, *r;
    s16 a, b;

    region = (s16)region;
    if (region == -1)
        return 0;
    t = sc_btl_tables[GS[0x101] - 1];
    if (!t || *(s16 *)(t + 2) <= region)
        return 0;
    if (count)
        *count = 0;
    r = t + (s16)region * 18;
    if (r[0xA9A] == 3)
        return (s16)sc_tri_units(MEMS16(r + 0xA9C), MEMS16(r + 0xA9E), MEMS16(r + 0xAA0), MEMS16(r + 0xAA2),
                                 MEMS16(r + 0xAA4), MEMS16(r + 0xAA6), out, count);
    a = sc_tri_units(MEMS16(r + 0xA9C), MEMS16(r + 0xA9E), MEMS16(r + 0xAA0), MEMS16(r + 0xAA2),
                     MEMS16(r + 0xAA8), MEMS16(r + 0xAAA), out, count);
    b = sc_tri_units(MEMS16(r + 0xAA4), MEMS16(r + 0xAA6), MEMS16(r + 0xAA0), MEMS16(r + 0xAA2),
                     MEMS16(r + 0xAA8), MEMS16(r + 0xAAA), out, count);
    return a == 1 || b == 1;
}

/* is any unit (the force's, then the live monsters 0x80-0xBB of this front) inside the triangle; each one found is
 * appended to out (from *count, written back when out is given) */
LIB(X1BTL310, 0x06063C08) s32 sc_tri_units(s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s16 *out, s16 *count)
{
    s16 list[76], n, id, k, i;
    s32 found = 0;
    u8 *rec;

    x1 = (s16)x1;
    y1 = (s16)y1;
    x2 = (s16)x2;
    y2 = (s16)y2;
    x3 = (s16)x3;
    y3 = (s16)y3;
    n = x002_force_list(3, list);
    for (id = 0x80; id <= 0xBB; id++) {
        rec = (u8 *)x002_get_unit_record(id);
        if (rec[0x98] == GS[0x101] && rec[0x97] == 0 && *(s16 *)(rec + 0x82) > 0)
            list[n++] = id;
    }
    k = count ? *count : 0;
    for (i = 0; i < n; i++) {
        rec = (u8 *)x002_get_unit_record(list[i]);
        if (*(s16 *)(rec + 0x82) > 0 && (s16)x012_in_triangle(rec[124], rec[126], x1, y1, x2, y2, x3, y3)) {
            found = 1;
            if (out)
                out[k++] = list[i];
        }
    }
    if (out)
        *count = k;
    return found == 1;
}

/* eight bolts from (0x3D0, -0x108, 0x5B0) to points 0x2C around it (y -0xC8), 4 segments, bend -12 */
LIB(X1BTL311, 0x0605E750) void sc_bolt_ring(void)
{
    s32 from[3], to[3], k;
    s16 ang = 0;

    from[0] = 0x03D00000;
    from[1] = 0xFEF80000;
    from[2] = 0x05B00000;
    s1st_mtx_push();
    for (k = 0; k <= 7; k++) {
        s1st_mtx_unit(0);
        s1st_09ADC(ang);
        s1st_slCalcPoint(0, 0, 0x002C0000, to);
        to[0] += 0x03D00000;
        to[1] = 0xFF380000;
        to[2] += 0x05B00000;
        sc_ring_bolts[k] = sc_bolt_line(from, to, 4, -12);
        ang += 0x2000;
    }
    s1st_mtx_pop();
}

/* the lightning started: sparks and links cleared, the colour table (4 x 0xFC00) and the bolt texture in VDP1 slots,
 * the flicker (priority 0) and drawing (0x100) tasks */
LIB(X1BTL311, 0x0605F42C) void sc_bolts_start(void)
{
    s1st_clear_words(sc_sparks, 0x2C0);
    s1st_clear_words(sc_links, 0x100);
    sc_bolt_cols[0] = 0xFC00;
    sc_bolt_cols[1] = 0xFC00;
    sc_bolt_cols[2] = 0xFC00;
    sc_bolt_cols[3] = 0xFC00;
    sc_spark_next = 0;
    sc_link_next = 0;
    sc_bolt_id = 0;
    sc_bolt_slot = s1st_vdp1_slot_find_free();
    s1st_decompress(sc_bolt_gfx, 0x060B0000);
    sc_bolt_tex = s1st_vdp1_slot_alloc(sc_bolt_slot, 64, 32, 1, 0x060B0000, -1);
    sc_bolt_col_slot = s1st_vdp1_slot_find_free();
    sc_bolt_col = s1st_vdp1_slot_alloc(sc_bolt_col_slot, 8, 8, 2, sc_bolt_cols, -1);
    sc_bolt_tick = 0;
    sc_bolt_n = 0;
    s1st_task_add(sc_bolt_colours, 0);
    s1st_task_add(sc_bolts_draw, 0x100);
}

/* each frame: one spark lit now and then (5 in 100 a frame, then moving along the bolt); every spark turned about
 * the last bolt's start, jittered and put on screen (its two ends +/- half its width apart); every link whose two
 * sparks are in front drawn as a distorted sprite between them; the bolts turn on */
LIB(X1BTL311, 0x0605F538) void sc_bolts_draw(void)
{
    s32 v[3], k, *p, *a, *b;
    u32 *l;
    s8 f;

    sc_bolt_cmd[4] = sc_bolt_tex >> 3;
    sc_bolt_cmd[3] = 40;
    sc_bolt_cmd[14] = sc_bolt_col >> 3;
    if (sc_bolt_flash == -1) {
        if (s1st_rand_n(100) <= 4)
            sc_bolt_flash = 0;
    } else {
        f = sc_bolt_flash + 1;
        sc_bolt_flash = f;
        if ((u32)(s32)f > sc_bolt_n)
            sc_bolt_flash = -1;
    }
    s1st_15676();
    s1st_slLookAt(CAMERA_POS, CAMERA_AT, MEMS16(CAMERA_ROLL));
    for (k = 0, p = sc_sparks; k <= 63; k++, p += 11) {
        if (!p[0])
            continue;
        s1st_15676();
        s1st_slTranslate(sc_bolt_org[0], sc_bolt_org[1], sc_bolt_org[2]);
        s1st_09ADC(sc_bolt_spin);
        s1st_slTranslate(-sc_bolt_org[0], -sc_bolt_org[1], -sc_bolt_org[2]);
        s1st_slTranslate(p[0], p[1], p[2]);
        s1st_09A64((s16)s1st_rand16());
        s1st_09ADC((s16)s1st_rand16());
        s1st_slCalcPoint(0, 0, p[3], v);
        s1st_mtx_pop();
        v[1] -= p[4] / 2;
        p[9] = s1st_C9F4(v, p + 5);
        v[1] += p[4];
        s1st_C9F4(v, p + 7);
    }
    s1st_mtx_pop();
    for (k = 0, l = sc_links; k <= 63; k++, l += 4) {
        a = (s32 *)l[0];
        if (!a || a[9] <= 0)
            continue;
        b = (s32 *)l[1];
        if (!b || b[9] <= 0)
            continue;
        sc_bolt_cmd[6] = a[5];
        sc_bolt_cmd[7] = a[6];
        sc_bolt_cmd[8] = b[5];
        sc_bolt_cmd[9] = b[6];
        sc_bolt_cmd[10] = b[7];
        sc_bolt_cmd[11] = b[8];
        sc_bolt_cmd[12] = a[7];
        sc_bolt_cmd[13] = a[8];
        s1st_05544((u32)sc_bolt_cmd, (a[9] + b[9]) / 2 + 0x800000);
    }
    sc_bolt_spin += 0x4700;
}

/* a free spark (looked for from sc_spark_next on; the last one looked at when none is free) */
LIB(X1BTL311, 0x0605F768) s32 *sc_spark_alloc(void)
{
    s32 k = 0, *p;

    do {
        p = sc_sparks + sc_spark_next * 11;
        sc_spark_next = (sc_spark_next + 1) & 63;
        k++;
    } while (p[0] && k <= 63);
    return p;
}

/* a free link, the same way */
LIB(X1BTL311, 0x0605F79C) u32 *sc_link_alloc(void)
{
    s32 k = 0;
    u32 *l;

    do {
        l = sc_links + sc_link_next * 4;
        sc_link_next = (sc_link_next + 1) & 63;
        k++;
    } while (l[0] && k <= 63);
    return l;
}

/* a bolt of n segments from `from` to `to`: n + 1 sparks along the line, bent up by amp along a parabola (0 at both
 * ends), the ends' index -10, each linked to the one before; returns the bolt's id (0 for n < 2) */
LIB(X1BTL311, 0x0605F7D0) s32 sc_bolt_line(s32 *from, s32 *to, s32 n, s32 amp)
{
    s32 *p, *prev = 0, dx, dy, dz, k, t;
    u32 *l;

    if (n <= 1)
        return 0;
    sc_bolt_n = n;
    if (++sc_bolt_id > 200)
        sc_bolt_id = 0;
    sc_bolt_org[0] = from[0];
    sc_bolt_org[1] = from[1];
    sc_bolt_org[2] = from[2];
    dx = to[0] - from[0];
    dy = to[1] - from[1];
    dz = to[2] - from[2];
    for (k = 0; k < n + 1; k++) {
        p = sc_spark_alloc();
        t = k * 256 - n * 128;
        p[3] = s1st___sdivsi3(amp * (t * t - n * n * 0x4000) * 4, n * n);
        p[0] = from[0] + s1st___sdivsi3(dx * k, n);
        p[1] = from[1] + s1st___sdivsi3(dy * k, n) - p[3];
        p[2] = from[2] + s1st___sdivsi3(dz * k, n);
        p[4] = 0x40000;
        p[10] = k == 0 || k == n ? -10 : k;
        if (prev && p && (l = sc_link_alloc()) != 0) {
            l[0] = (u32)prev;
            l[1] = (u32)p;
            l[3] = sc_bolt_id;
            l[2] = 6000;
        }
        prev = p;
    }
    return sc_bolt_id;
}

/* a bolt through n + 1 given points (x, y, z each), bent up by amp as sc_bolt_line; its id */
LIB(X1BTL311, 0x0605F91C) s32 sc_bolt_path(s32 *pts, s32 n, s32 amp)
{
    s32 *p, *prev = 0, k, t;
    u32 *l;

    if (n <= 1)
        return 0;
    sc_bolt_n = n;
    if (++sc_bolt_id > 200)
        sc_bolt_id = 0;
    for (k = 0; k < n + 1; k++) {
        p = sc_spark_alloc();
        t = k * 256 - n * 128;
        p[3] = s1st___sdivsi3(amp * (t * t - n * n * 0x4000) * 4, n * n);
        p[0] = *pts++;
        p[1] = *pts++ - p[3];
        p[2] = *pts++;
        p[4] = 0x40000;
        p[10] = k == 0 || k == n ? -10 : k;
        if (prev && p && (l = sc_link_alloc()) != 0) {
            l[0] = (u32)prev;
            l[1] = (u32)p;
            l[3] = sc_bolt_id;
            l[2] = 6000;
        }
        prev = p;
    }
    return sc_bolt_id;
}

/* bolt id gone: its links and their sparks freed */
LIB(X1BTL311, 0x0605FA10) void sc_bolt_clear(s32 id)
{
    u32 *l = sc_links;
    s32 k;

    for (k = 0; k <= 63; k++, l += 4)
        if (l[3] == (u32)id) {
            if (l[0])
                *(u32 *)l[0] = 0;
            if (l[1])
                *(u32 *)l[1] = 0;
            l[0] = 0;
        }
}

/* the lightning stopped: its two tasks removed, its two texture slots freed */
LIB(X1BTL311, 0x0605FA40) void sc_bolts_stop(void)
{
    s1st_task_remove(sc_bolt_colours);
    s1st_task_remove(sc_bolts_draw);
    s1st_tex_free(sc_bolt_slot);
    s1st_tex_free(sc_bolt_col_slot);
}

/* a random colour component: rand % m + base */
#define RND(m, base)        (s1st_rand16() % (m) + (base))

/* each frame (unless SGL is busy): the bolts' four colours drawn again every 16 frames once flag 0x302 is set (light
 * yellow and white), else every 4 frames (flag 0x301: grey-white, else blue-white), and sent to their slot */
LIB(X1BTL311, 0x0605FA80) void sc_bolt_colours(void)
{
    s32 r;

    if (MEM8(SGL_BUSY))
        return;
    if (x002_flag_test(0x302)) {
        if (sc_bolt_tick <= 15)
            goto next;
        sc_bolt_tick = 0;
        r = RND(10, 21);
        sc_bolt_cols[0] = r << 10 | 0x83E0 | r;
        r = RND(10, 21);
        sc_bolt_cols[1] = r << 10 | 0x83C0 | r;
        r = RND(10, 21);
        sc_bolt_cols[2] = r << 10 | 0x83E0 | r;
        sc_bolt_cols[3] = RND(10, 21) | 0xFFC0;
    } else {
        if (sc_bolt_tick <= 3)
            goto next;
        sc_bolt_tick = 0;
        if (x002_flag_test(0x301)) {
            r = RND(20, 12);
            sc_bolt_cols[0] = r << 10 | 0x83C0 | r;
            r = RND(20, 12);
            sc_bolt_cols[1] = r << 10 | 0x83C0 | r;
            r = RND(20, 12);
            sc_bolt_cols[2] = r << 10 | 0x83C0 | r;
            r = RND(20, 12);
            sc_bolt_cols[3] = r << 10 | 0x83C0 | r;
        } else {
            r = RND(10, 21);
            sc_bolt_cols[0] = r << 5 | 0xFC00 | r;
            r = RND(20, 21);
            sc_bolt_cols[1] = r << 5 | 0xFC00 | r;
            r = RND(20, 21);
            sc_bolt_cols[2] = r << 5 | 0xFC00 | r;
            r = RND(20, 21);
            sc_bolt_cols[3] = r << 5 | 0xFC00 | r;
        }
    }
    s1st_dma_copy(sc_bolt_col, sc_bolt_cols, 8);
next:
    sc_bolt_tick++;
}

/* the battle set-up of X1BTL311 and X1BTL91: scenery, model objects, lists, scenery textures, the wave (102,
 * 0x200000), X006's hooks; at the battle's start 1ST 0x0600DEC0 (1) */
LIB(X1BTL311, 0x0605FE84) void sc_btl311_setup(void)
{
    MAP_SCENERY(sc_map_header, sc_scenery_main, sc_scenery_main_count);
    sc_mobjs_init();
    sc_lists_start(sc_scene_lists);
    sc_scenery_tags((s8)MEMS16(MEM32(sc_map_header + 12) + 12));
    sc_wave_make(102, 0x200000);
    x006_hooks_set(sc_map_hooks);
    if (*(s16 *)(GS + 24) == 0)
        s1st_DEC0(1);
}

/* the battle set-up of X1BTL312 and X1BTL92: as sc_btl311_setup, and the water on front 4 */
LIB(X1BTL312, 0x0605FCF8) void sc_btl312_setup(void)
{
    MAP_SCENERY(sc_map_header, sc_scenery_main, sc_scenery_main_count);
    sc_mobjs_init();
    sc_lists_start(sc_scene_lists);
    sc_scenery_tags((s8)MEMS16(MEM32(sc_map_header + 12) + 12));
    sc_wave_make(102, 0x200000);
    x006_hooks_set(sc_map_hooks);
    if (*(s16 *)(GS + 24) == 0)
        s1st_DEC0(1);
    if (GS[0x101] == 4)
        sc_water_start();
}

/* the water's ramp of 128 blue-grey shades (b k/4 + 7, g k/4 + 6, r k/4 + 3, at most 31, 2 less on even k); the
 * original's loop stops after the first of its two ramps, so the second (dark to light from k = 64: b 3/4, g and r
 * half of k - 64) is never made */
LIB(X1BTL312, 0x0606171C) void sc_water_colours_init(void)
{
    s32 i, k, b, g, r, d;
    u16 *p;

    for (i = 0; i <= 0; i++) {
        p = sc_water_cols + i * 128;
        for (k = 0; k <= 127; k++, p++)
            if (i == 0) {
                b = k / 4 + 7;
                if (b > 31)
                    b = 31;
                if (!(k & 1))
                    b -= 2;
                r = k / 4 + 3;
                if (r > 31)
                    r = 31;
                if (!(k & 1))
                    r -= 2;
                g = k / 4 + 6;
                if (g > 31)
                    g = 31;
                if (!(k & 1))
                    g -= 2;
                *p = (b & 31) << 10 | (g & 31) << 5 | (r & 31) | 0x8000;
            } else {
                d = k - 64;
                if (d < 0)
                    d = 0;
                g = d / 2;
                b = d * 3 / 4;
                if (b > 31)
                    b = 31;
                *p = (b & 31) << 10 | (g & 31) << 5 | (g & 31) | 0x8000;
            }
    }
}

/* the water's scroll at time t (interrupts masked meanwhile): the near layer's 32 lines rotated by 2t, the far
 * layer's 96 by t / 2, into the six chained DSP jobs' parameters */
LIB(X1BTL312, 0x06061944) void sc_water_scroll(s32 unused, s32 t)
{
    u32 sr, *w = sc_water_cmd;
    s32 m, n;

    __asm__ volatile("stc sr,%0" : "=r"(sr));
    __asm__ volatile("ldc %0,sr" : : "r"(sr | 0xF0) : "memory");
    m = (t * 2) & 31;
    w[0] = sc_water_vram[0];
    w[1] = sc_water_tex[0] + m * 64;
    w[2] = sc_water_tex[0] + m * 64;
    w[4] = 0;
    w[5] = 0;
    w[7] = sc_water_tex[0];
    w[8] = sc_water_tex[0];
    w[10] = 0;
    w[11] = 0;
    w[3] = (32 - m) * 32;
    w[6] = sc_water_vram[0] + (31 - m) * 64;
    w[9] = m * 32;
    w[12] = s1st_tex_addr(64);
    w[13] = sc_water_tex[0];
    w[14] = s1st_tex_addr(65);
    w[15] = 0x400;
    w[16] = 2;
    w[17] = 1;
    n = t / 2 % 96;
    w[18] = sc_water_vram[15];
    w[19] = sc_water_tex[1] + n * 64;
    w[20] = sc_water_tex[1] + n * 64;
    w[21] = (96 - n) * 32;
    w[22] = 0;
    w[23] = 0;
    w[24] = sc_water_vram[15] + (95 - n) * 64;
    w[25] = sc_water_tex[1];
    w[26] = sc_water_tex[1];
    w[27] = n * 32;
    w[28] = 0;
    w[29] = 0;
    w[30] = s1st_tex_addr(66);
    w[31] = sc_water_tex[1];
    w[32] = s1st_tex_addr(67);
    w[33] = 0xC00;
    w[34] = 3;
    w[35] = 1;
    __asm__ volatile("stc sr,%0" : "=r"(sr) : : "memory");
    __asm__ volatile("ldc %0,sr" : : "r"(sr & 0xFFFFFF0F) : "memory");
}

/* the water started: DSP job 17 (sc_mesh_drops2 its callback), two 32 x 32 and two 32 x 96 texture slots, the two
 * chained jobs (34), six more (51; the first with sc_water_scroll), the colours */
LIB(X1BTL312, 0x06061AE8) void sc_water_start(void)
{
    u32 k, *w;

    s1st_dsp_job_new(17, (u32)sc_water_job, (u32)sc_mesh_drops2, 1);
    sc_water_jobs[12] = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 32, 32, 1, 0, 16);
    sc_water_tex[0] = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 32, 32, 1, 0, 16);
    s1st_dsp_job_chain(34, (u32)sc_water_jobs, 0);
    sc_water_jobs[27] = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 32, 96, 1, 0, 16);
    sc_water_tex[1] = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 32, 96, 1, 0, 16);
    s1st_dsp_job_chain(34, (u32)(sc_water_jobs + 15), 0);
    for (k = 0, w = sc_water_cmd; k <= 5; k++, w += 6)
        s1st_dsp_job_chain(51, (u32)w, k == 0 ? (u32)sc_water_scroll : 0);
    sc_water_colours_init();
}
