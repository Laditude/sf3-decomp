/* X006 (S3 V1.001, base 0x06043D00, file 0x1C9, 18,856 bytes, resident in the field and in battle): the map: its
 * header (MPD, *0x06048700), the block grid and streaming, the walls (export 7), the light and its table, the Gouraud
 * tables, the backdrop, texture animations, the map objects' models (exports 5, 31, 32). 34 export slots
 * (0x06043D00 + 12 k): docs/SCENE_API.md "3. X006". All 86 functions are here: the 74 the disassembler finds and 12
 * it doesn't (tools/decomp/hybrid.py, overflow 0x0270C000). */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: a bank's battle block (BANK_BATTLE) */
#include "widescreen.h"    /* OPT_WIDESCREEN_3D: the view window further ahead (x006_view_window); the PC's pad (the window, x006_map_init) */
#include "weather.h"        /* OPT_CHANGING_WEATHER: the weather in force (WX_NOW), the battle map light ramp's offsets (x006_wx) */
#include "first_person_view.h"  /* OPT_FIRST_PERSON_VIEW: the view window nearer in the field's first person (FPV_ACTIVE) */
#if OPT_FIRST_PERSON
#define x003_fp_kind CALLF(0x0603882C, s32, (s32))   /* the battle's kind: 0 day, 1 indoor, 2 night (X003 HELPER) */
#endif
#if OPT_FIRST_PERSON
#define x003_fp_sky  CALLF(0x06038740, void, (void))  /* first person's sky and ceiling (X003 HELPER) */
#elif OPT_FIRST_PERSON_VIEW
#define x003_fpv_sky CALLF(0x06038788, void, (void))  /* FP2: the field first person's sky (X003 HELPER, FIRST_PERSON_VIEW alone) */
#endif
#if OPT_MAGIC_RANGE_DISPLAY
/* OPT_MAGIC_RANGE_DISPLAY: the C display's spell ring (decomp/include/magic_range.h): while it is shown its masks are set, and a tile
 * the range map leaves 0xFF with its bit set is tile kind 3 (MR_KIND); the range map is never written. A 3 in the map itself (none
 * of the game's range writers makes one, but X022 loads faces at 0x060B9000 in the field) is taken as 0, out of range as the
 * original takes it. X012's shading helper is called only through x006_ring_step, which checks first that X012's code is
 * still the code that marked the ring (a key of it, MR_KEY) */
#include "magic_range.h"
#define MR_MERGE(v, i)      ((v) == 0xFF ? ((MEM8(MR_BITS + ((i) >> 3)) & MEM8(MR_MASKS + ((i) & 7))) ? MR_KIND : 0xFF) \
                             : (v) == MR_KIND ? 0 : (v))
#define MR_RANGE_KINDS      3              /* tile kinds 1-3 are in range */
#define MR_SHADE_LAST       29             /* shades 20-29: the spell ring's glow */
#else
#define MR_RANGE_KINDS      2
#define MR_SHADE_LAST       19
#endif
#if OPT_COLOUR_BLIND_PALETTE && !OPT_MAGIC_RANGE_DISPLAY
#include "magic_range.h"   /* OPT_COLOUR_BLIND_PALETTE: the palette for the C display's range only (CB_STATE, CB_RGB) */
#endif

#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))     /* a task (function, priority) */
#define s1st_file_load      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded (id, destination) */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* a VDP1 texture slot laid out */
#define s1st_16ED4          CALLF(FN1ST(0x06016ED4), void, (void *, u32, s32))   /* a DMA copy (source, destination, bytes) */
#define HDR                 ((u8 *)MEM32(0x06048700))   /* the map's header (MPD, 24 words) */
#define HOOKS               ((u32 *)0x060486D0)    /* export 3's hooks */
#define LIGHT_TAB           ((u16 *)0x060488D6)    /* the 32 light-table colours (RGB555) */
#define TEXANIM_COUNT       0x0604873C             /* s16: the texture animations (48 at most) */
#define TEXANIM_STATE       ((s16 *)0x06048750)    /* each one's frame (bit 15 paused) */
#define TEXANIM_START       ((u16 *)0x06048830)    /* each one's first word in the header's list +24 */
#define TEXANIM_WAIT        ((u16 *)0x060487C0)    /* each one's wait to its next frame */
#define TEXANIM_LIST        ((u32 *)MEM32(HDR + 24))   /* the header's animations: word runs ended by -2, -1 ends */
#define s1st_14354          CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* a number on the debug screen (value, x, y) */
#define x002_flag           CALLF(0x0602A090, s32, (s32))          /* export 12: event flag n set */
#define BLOCKS              (*(u8 **)0x060486F8)   /* the scenery, 60 bytes each (+0 bit 31: hidden) */
#define FLAG_GROUPS         ((u32 *)MEM32(HDR + 20))   /* {flag, list a, list b, state}, -1 ends */
#define s1st_15620          CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_15650          CALLF(0x06015650, s32, (void))         /* the matrix popped */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_15740          CALLF(FN1ST(0x06015740), void, (u32))         /* a model drawn */
#define RECT_ON             0x06048896             /* byte: export 22's rectangle in use */
#define CAMERA_POS          0x06023AE0             /* the camera's position (16.16 x, y, z) */
#define CAMERA_AT           0x06023AD0             /* the point it looks at */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_sqrtfx         CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* square root << 8 (of a 16.16 square) */
#define s1st_divfx          CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))          /* SGL's slSin */
#define WHOLE(v)            ((s16)((s32)(v) / 0x10000))
#define WAVE                (*(u8 **)0x060489D0)   /* the wave table, 12 bytes a row */
#define LIGHT               0x060488B0             /* the light (export 29): +0 vector, +38 the light table */
#define X005_POOL           (*(u8 **)0x0603CA44)   /* the object pool: 80 objects of 0x74 bytes */
#define x005_obj_alloc      CALLF(0x0603C984, u8 *, (void))        /* X005 export 11 */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), s32, (u32, u32, s32))    /* (destination, source, bytes) */
#define s1st_isqrt          CALLF(FN1ST(0x0600A6B8), s32, (s32))          /* a length from its square */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan: dz, dx) */
#define s1st_dot            CALLF(FN1ST(0x0600C8FC), s32, (s32 *, s32 *))   /* SGL's slInnerProduct */
#define REFRESH             0x0604897C             /* byte: export 6's request (0x80 | mode) */
#define VIEW_BX             0x06048994             /* s16: the 8 x 8 window's first block x */
#define VIEW_BZ             0x060489BC             /* s16: and z */
#define BLOCK_MODELS        (*(u8 **)0x060489B8)   /* its 64 blocks' models (SGL PDATA, 20 bytes: points, count,
                                                      polygons (20 bytes: normal, 4 point numbers), count,
                                                      attributes (12 bytes each)) */
#define MAP_CHUNK(n)        MEM32(MEM32(0x060486F0) + (n))   /* the map file's chunk table */
#define s1st_text_cell      CALLF(FN1ST(0x06013C7C), u32, (s32, s32))     /* the debug text layer's cell (x, y) */
#define s1st_print_str      CALLF(FN1ST(0x0600D298), void, (u32, u32))    /* an ASCII string into text cells */
#define s1st_0CE84          CALLF(FN1ST(0x0600CE84), void, (u8 *))        /* a backdrop step (17-byte record) */
#define BACKSEQ_POS         0x0604865E             /* u16: the backdrop sequence's record (bytes) */
#define BACKSEQ_WAIT        0x0604865C             /* u16: frames to its next */
#define s1st_09D28          CALLF(FN1ST(0x06009D28), void, (void))
#define s1st_153F0          CALLF(0x060153F0, void, (void))
#define s1st_153D8          CALLF(0x060153D8, void, (void))
#define s1st_1568A          CALLF(0x0601568A, void, (s32))         /* the matrix reset (identity) */
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point (x, y, z) through the matrix */
#define s1st_CC60           CALLF(FN1ST(0x0600CC60), void, (u32))         /* the matrix loaded */
#define s1st_C9F4           CALLF(FN1ST(0x0600C9F4), void, (s32 *, s32 *))   /* a point's screen position */
#define s1st_A234           CALLF(0x0600A234, void, (s32, s32))
#define HOOK(k)             ((void (*)(void))HOOKS[k])
#define s1st_E590           CALLF(FN1ST(0x0600E590), void, (s32))
#define s1st_E59C           CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b */
#define x003_cursor_colour  CALLF(0x060369F8, void, (s32))         /* X003 export 42 */
#define STREAM_BX           0x0604896C             /* s16: the streamed 8 x 8 blocks' first x (999: again) */
#define STREAM_BZ           0x060489F0             /* s16: and z */
#define CELL_COLOURS        0x06048964             /* word: the streamed cells' Gouraud colours, 4 a cell */
#define s1st_C91C           CALLF(FN1ST(0x0600C91C), s32, (s32 *, s32))   /* a point and radius on screen: < 0 off it */
#define BLOCK_PLACES        (*(u8 **)0x06048960)   /* the 64 blocks' places (10 bytes: s16 block (< 0 none), x, y,
                                                      z, radius) */
#define BLOCK_POLYS         (*(u8 **)0x060489E0)   /* the 64 blocks' polygons, 16 each (20 bytes) */
#define GRID                (*(u16 **)0x060489AC)  /* the block grid: 16 x 16 blocks of 4 x 4 tile words */
#define BLOCK_POINTS        (*(u8 **)0x060489A4)   /* the 64 blocks' points (SGL POINT, 12 bytes, 25 a block) */
#define HEIGHTS             (*(u8 **)0x060489EC)   /* the height map: 25 bytes a block (16 x 16 blocks) */
#define QUAD_FREE           (*(u8 **)0x06048980)   /* the 150 one-quad models' marks (8 bytes each; -1 free) */
#define QUAD_POINTS         (*(u8 **)0x06048978)   /* their points (48 bytes each) */
#define QUAD_POLYS          (*(u8 **)0x06048990)   /* their polygons (20 bytes each) */
#define QUAD_ATTRS          (*(u8 **)0x06048968)   /* their attributes (12 bytes each) */
#define QUAD_MODELS         (*(u8 **)0x06048988)   /* the models (SGL PDATA, 20 bytes each) */
#define SHADE_STEP          0x0604898C             /* byte: the tile shading's step (2 count, 1 apply) */
#define TILE_KINDS          (*(u8 **)0x060489E4)   /* 64 x 64 tile kinds (0xFF none; 0x060B9000) */
#define CORNER_COUNTS       (*(s8 **)0x060489D8)   /* 65 x 65 grid points' counts */
#define CORNER_SHADES       (*(s8 **)0x06048970)   /* each tile's four corner shades */
#define s1st_15676          CALLF(0x06015676, void, (void))        /* the unit matrix pushed */
#define SHADE_CACHE         (*(s8 **)0x060489A0)   /* the 65 x 65 grid points' shades (-1 not yet) */
#define GOURAUD             (*(u8 **)0x06048998)   /* each cell's four Gouraud colours (8 bytes) */
#define LIGHT_DIR           0x060489C0             /* the light's direction (16.16 x, y, z) */
#define CELL_ATTRS          (*(u8 **)0x060489B4)   /* the 64 blocks' polygon attributes (SGL ATTR, 12 bytes, 16 a
                                                      block) */
#define s1st_170F0          CALLF(0x060170F0, void, (void))
#define s1st_17104          CALLF(0x06017104, s32, (s32 *, s32))   /* a point, radius on screen: depth, < 0 off */
#define s1st_DEC0           CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s1st_E06C           CALLF(FN1ST(0x0600E06C), void, (s32))
#define s1st_9D0C           CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define s1st_E580           CALLF(FN1ST(0x0600E580), void, (s32))
#define s1st_DF7C           CALLF(FN1ST(0x0600DF7C), void, (u32))
#define s1st_E160           CALLF(FN1ST(0x0600E160), void, (s32, s32))
#define s1st_E1B2           CALLF(FN1ST(0x0600E1B2), void, (u32, s32, s32))
#define s1st_A294           CALLF(FN1ST(0x0600A294), void, (s32))
#define s1st_E158           CALLF(FN1ST(0x0600E158), void, (s32))
#define s1st_FEAC           CALLF(0x0600FEAC, void, (u32))
#define s1st_CFA8           CALLF(FN1ST(0x0600CFA8), void, (s32, s32, u32))
#define s1st_9CF8           CALLF(FN1ST(0x06009CF8), void, (s32, s32))
#define s1st_E16C           CALLF(FN1ST(0x0600E16C), void, (s32, s32))
#define s1st_E1E4           CALLF(FN1ST(0x0600E1E4), void, (u32, s32, s32))
#define s1st_E274           CALLF(FN1ST(0x0600E274), void, (s32))
#define s1st_E2B8           CALLF(FN1ST(0x0600E2B8), void, (u32, u32, u32, u32))
#define s1st_D108           CALLF(FN1ST(0x0600D108), void, (s32, s32))
#define s1st_CF84           CALLF(FN1ST(0x0600CF84), void, (s32, s32, u32))
#define s1st_D114           CALLF(0x0600D114, void, (u32))
#define s1st_CD5C           CALLF(FN1ST(0x0600CD5C), void, (s32))
#define x002_flag_clear     CALLF(0x0602A0A8, void, (u32))         /* export 14 */
#define x003_undim          CALLF(0x060369C8, void, (void))        /* X003 export 38 */
#if OPT_MAGIC_RANGE_DISPLAY
#define SHADE_RGB           shade_rgb              /* OPT_MAGIC_RANGE_DISPLAY: the 30 shade colours, x006_map_colours' own (it alone
                                                      reads them; 0x060486A8's 20 end at export 3's hooks) */
#else
#define SHADE_RGB           ((u16 *)0x060486A8)    /* the 20 shade colours (0xFFFF none), past the module's end */
#endif
#define PULSE               0x06048698             /* s16: the light pulse's step (wave table row 0) */
#define PULSE_DOWN          0x06048696             /* s16: 1 while it falls */
#define PULSE_LEVEL         0x0604869A             /* s16: the wave's value at the step (a frame late) */
#define s1st_E5EC           CALLF(FN1ST(0x0600E5EC), void, (s32, s32, s32, s32, s32, u32, u32))   /* the projection window */
#define s1st_CCD4           CALLF(FN1ST(0x0600CCD4), void, (s32, s32, u32, u32))   /* the 3D window (x0, y0, x1, y1) */
#define s1st_CB28           CALLF(FN1ST(0x0600CB28), void, (s32, s32))
#define s1st_E6BC           CALLF(FN1ST(0x0600E6BC), void, (s32))
#define s1st_15018          CALLF(FN1ST(0x06015018), void, (void))
#define s1st_16D00          CALLF(0x06016D00, void, (void))
#define s1st_C7D4           CALLF(FN1ST(0x0600C7D4), void, (s32))
#define x005_camera_bounds  CALLF(0x0603C9A8, void, (s16 *))       /* X005 export 14 */
#define x005_player_bounds  CALLF(0x0603C9B4, void, (s16 *))       /* X005 export 15 */
#define s1st_0A274          CALLF(FN1ST(0x0600A274), void, (s32 *))       /* the matrix stored (out) */
#define s1st_09CC8          CALLF(FN1ST(0x06009CC8), void, (s32 *))
#define s1st_9BF8           CALLF(FN1ST(0x06009BF8), void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_slave_func     CALLF(FN1ST(0x0600E86C), void, (u32, s32))    /* SGL's slSlaveFunc: run on the slave SH-2 */
#define s1st_1417C          CALLF(FN1ST(0x0601417C), void, (s32, s32, s16 *))   /* a colour offset (frames, ..., RGB) */
#define LOOK_DIR            0x06048740             /* the camera's unit direction (16.16 x, y, z) */
#define LAST_POS            0x060488A0             /* last frame's camera position */
#define LAST_AT             0x06048730             /* and target */
#define LAST_ROLL           0x06048890             /* s16: and roll */
#define SLAVE_BUSY          0x06048892             /* byte: set while the slave draws (0x06044E38 clears it) */

ORIG(0x06043E98) void x006_line_colour_on(u32 v);
ORIG(0x06043EA4) void x006_line_colour_table(u32 a);
ORIG(0x06043EB0) u32 x006_walls(void);
ORIG(0x06043EC4) void x006_init(void);
ORIG(0x06043EEC) void x006_frame_task(void);
ORIG(0x06043F00) void x006_load_default(void);
ORIG(0x06043F20) void x006_textures(s32 mode);
ORIG(0x06043FF0) s32 x006_model_kind(s32 id);
ORIG(0x06044040) void x006_map_init(void);
ORIG(0x060444AC) void x006_set_hooks(u32 *l);
ORIG(0x060444D0) s32 x006_export4(void);
ORIG(0x060444DC) void x006_light_init(void);
ORIG(0x0604452C) void x006_gouraud_set(s32 k, s32 rgb);
ORIG(0x0604456C) void x006_light_upload(void);
ORIG(0x060445A8) void x006_light_set_level(s32 level);
ORIG(0x06044604) s32 x006_texanim_pause(s32 k, s32 pause);
ORIG(0x06044640) void x006_texanim_set_frame(s32 k, s32 f);
ORIG(0x06044688) void x006_texanim_init(void);
ORIG(0x0604473C) void x006_texanim_frame(void);
ORIG(0x06044850) void x006_flag_groups_init(void);
ORIG(0x060448A8) void x006_flag_groups_update(void);
ORIG(0x06044984) void x006_model_draw(u32 model, s32 *pos, s32 *scale, s16 *rot);
ORIG(0x06044A1C) void x006_obj_model(u8 *o, s32 mode);
ORIG(0x06044B90) void x006_obj_model2(u8 *o);
ORIG(0x06044BE0) void x006_scenery_draw(void);
ORIG(0x06044E34) void x006_nothing(void);
ORIG(0x06044E38) void x006_44E38(void);
ORIG(0x06044E44) void x006_frame(void);
ORIG(0x0604537C) s32 x006_hdr_84(void);
ORIG(0x0604538C) void x006_set_rect(s32 on, s32 x0, s32 z0, s32 x1, s32 z1);
ORIG(0x060453C8) void x006_rect_ahead(s32 m);
ORIG(0x060454B4) void x006_light_tint(s32 dr, s32 dg, s32 db);
ORIG(0x06045504) void x006_screens_init(void);
ORIG(0x06045828) void x006_backdrop_a(void);
ORIG(0x060458C8) void x006_backdrop_b(void);
ORIG(0x06045970) void x006_backdrop_ab(void);
ORIG(0x06045A64) void x006_backdrop_load(void);
ORIG(0x06045AEC) void x006_names_fix(u16 *p, s32 pal, u32 bytes, u32 vram);
ORIG(0x06045B24) void x006_idle(void);
ORIG(0x06045B28) void x006_sky(void);
ORIG(0x06045D28) void x006_light_set_vector(s32 x, s32 y, s32 z);
ORIG(0x06045D40) void x006_backdrop_seq(void);
ORIG(0x06045E20) void x006_45E20(void);
ORIG(0x06045E2C) u32 x006_light_get(void);
ORIG(0x06045E38) void x006_backdrop_gradient(void);
ORIG(0x06046090) s32 x006_stream_cell(s32 x, s32 z);
ORIG(0x06046150) u8 *x006_map_model_new(s32 id);
ORIG(0x060461A4) s32 x006_model_light(u8 *o);
ORIG(0x06046370) void x006_map_models(void);
ORIG(0x060463B8) void x006_request_refresh(s32 mode);
ORIG(0x06046418) u8 *x006_view_cell(s32 x, s32 z);
ORIG(0x0604648C) u8 *x006_map_get_block(s32 x, s32 z);
ORIG(0x060464F4) void x006_cell_corners(s32 x, s32 z, s32 *out);
ORIG(0x0604661C) s32 x006_asin_dot(s32 *a, s32 *b);
ORIG(0x06046660) s32 x006_shade(s32 *a, s32 *b);
ORIG(0x0604670C) s32 x006_cell_dist(s32 x, s32 z, s32 cx, s32 cz, s32 k);
ORIG(0x06046760) void x006_tint(s32 dr, s32 dg, s32 db, u16 *c);
ORIG(0x060467F0) s32 x006_colour_scale(s32 level, s32 rgb);
ORIG(0x06046880) void x006_wave_row(s32 k, s32 a, s32 b);
ORIG(0x06046908) s32 x006_copy(u8 *s, u8 *d, s32 n);
ORIG(0x06046920) void x006_map_colours(void);
ORIG(0x06046E14) void x006_quad(s32 x, s32 z, s16 *q);
ORIG(0x06046E40) void x006_46E40(void);
ORIG(0x06046E84) void x006_stream_init(void);
ORIG(0x06046F44) void x006_shade_tiles(void);
ORIG(0x0604716C) void x006_gouraud_build(void);
ORIG(0x06047448) void x006_blocks_init(void);
ORIG(0x060476DC) void x006_cell_textures(u32 a);
ORIG(0x0604775C) void x006_view_window(s32 x, s32 z);
ORIG(0x060477D0) void x006_block_places(void);
ORIG(0x0604796C) void x006_view_attrs(void);
ORIG(0x06047C5C) void x006_blocks_draw(void);
#if OPT_FIRST_PERSON
ORIG(0x06047330) s32 x006_fp_ceiling(u8 *gs);
#endif
#if OPT_MAGIC_RANGE_DISPLAY
ORIG(0x06044DB4) void x006_ring_step(void);
#endif
ORIG(0x06047D38) void x006_quads_init(void);
ORIG(0x06047EF8) void x006_quads_build(void);
ORIG(0x06048190) s32 x006_stream_busy(void);
ORIG(0x060481C4) void x006_rebuild_blocks(void);
ORIG(0x060481E0) void x006_invalidate_stream(void);
ORIG(0x060481F0) void x006_quads_draw(void);
ORIG(0x06048448) u32 x006_attr_map(void);
ORIG(0x06048464) void x006_48464(s32 i, s16 *out);
ORIG(0x0604847C) void x006_rebuild_attrs(void);
ORIG(0x0604850C) u32 x006_hdr_92(void);
ORIG(0x0604851C) u32 x006_4851C(void);
ORIG(0x06048528) void x006_block_polys(s32 placed);
ORIG(0x06048644) u32 x006_48644(void);
ORIG(0x06048650) s32 x006_refresh_state(void);

/* the VDP2 line-colour enable (system area 0x060FFDA8): v, bit 6 also setting bit 5 */
ORIG(0x06043E98) void x006_line_colour_on(u32 v)
{
    MEM16(0x060FFDA8) = v | ((v & 0x40) >> 1);
}

/* the VDP2 line-colour table at a (system area 0x060FFD68: a / 2, a colour a line) */
ORIG(0x06043EA4) void x006_line_colour_table(u32 a)
{
    MEM32(0x060FFD68) = (a >> 1) | 0x80000000;
}

/* export 7: the map's walls: the address 0x06048710 (three words: points, walls, the cells' lists) when it has some,
 * else 0 */
ORIG(0x06043EB0) u32 x006_walls(void)
{
    return MEM32(0x06048710) ? 0x06048710 : 0;
}

/* export 0: the map started (0x06044040) and its frame task (priority 0x105) */
ORIG(0x06043EC4) void x006_init(void)
{
    x006_map_init();
    s1st_task_add(0x06043EEC, 0x105);
}

/* export 1 (and the task): the map's frame (0x06044E44) */
ORIG(0x06043EEC) void x006_frame_task(void)
{
    x006_frame();
}

/* export 2: file 0xD8 loaded to 0x00290000 */
ORIG(0x06043F00) void x006_load_default(void)
{
    s1st_file_load(0xD8, 0x00290000);
}

/* a set of the map's textures (mode 1: header +40, handles 0x107 on, 5; 2: +44, 0x10C, 2; else +36, 0x102, 5): its
 * data (*0x060486F0 + 96, 104 or 88) decompressed to 0x060B0000, then each texture (4 bytes from 0x060B0004: width,
 * height, offset) laid out from there. Nothing when the header has none */
ORIG(0x06043F20) void x006_textures(s32 mode)
{
    s32 n, h, i;
    u32 src;
    u8 *p;
    if (mode == 1) {
        if (!MEM32(HDR + 40))
            return;
        n = 5;
        h = 0x107;
        src = MEM32(MEM32(0x060486F0) + 96);
    } else if (mode == 2) {
        if (!MEM32(HDR + 44))
            return;
        n = 2;
        h = 0x10C;
        src = MEM32(MEM32(0x060486F0) + 104);
    } else {
        if (!MEM32(HDR + 36))
            return;
        n = 5;
        h = 0x102;
        src = MEM32(MEM32(0x060486F0) + 88);
    }
    s1st_decompress(src, 0x060B0000);
    p = (u8 *)0x060B0004;
    for (i = 0; i < n; i++, p += 4, h++)
        s1st_handle_layout(h, p[0], p[1], 1, 0x060B0000 + MEM16(p + 2), 0);
}

/* a model id's kind: 1 when it is in the header's list +56, 2 when in +72 (s16 lists ended by -1, 256 at most; the
 * second wins); else 0 */
ORIG(0x06043FF0) s32 x006_model_kind(s32 id)
{
    s32 k = 0, i;
    s16 *p = (s16 *)MEM32(HDR + 56);
    for (i = 0; *p != -1; p++) {
        if (*p == id) {
            k = 1;
            break;
        }
        if (++i > 255)
            break;
    }
    p = (s16 *)MEM32(HDR + 72);
    for (i = 0; *p != -1; p++) {
        if (*p == id) {
            k = 2;
            break;
        }
        if (++i > 255)
            break;
    }
    return k;
}

/* export 0's map set-up: the 3D window (0-319 x 8-231) and 1ST's screen state; the header from the map file
 * (*(*0x00290000)), its table at 0x00292000 (header byte 1's bit 1 cleared when chunk 0xA4 is past 0xAFFF); the
 * hooks cleared; the light's angles (the header's +8 pair) and the header's 32 colours tinted by its +12 (R, G, B);
 * the light table, the screens (0x06045504); the texture handles from 0: chunks +48 to +80 (a pass each, then
 * chunk +0xA8 when +0xAC is set; each list: s16 count, then {width, height, data offset} 4 bytes), kinds 0 and 2 of
 * 0x06043FF0 laid out (mode 1 or 2) up to handle 0xFE, the count to 0x060486F4; the textures (0x06043F20 0, 1, 2);
 * with header byte 0's bit 1 handles 0x100 and 0x101 (the cell atlas and colour data); chunk +0xA0 to 0x060A0000;
 * the scenery (from there, or from the map file; its count), the texture animation list (+24), the animations and
 * the flag groups; the height map (+40) to 0x060B2000, the tile kinds to 0xFF; with byte 0's bit 1 the polygon map
 * (grid, points, heights; 0x0604847C, 0x06047448, 0x06047D38, 0x06046E84, 0x06047EF8); the walls (the three words
 * before the scenery, none for 0xDEADADD0); the light table sent; X005's camera and player bounds (the header's +92);
 * 1ST 0x0600C7D4 (20); the border of the 64 x 64 word map at 0x060B6000 cleared to its high bytes; flag 0x13C off */
#if OPT_CHANGING_WEATHER
s32 x006_wx(s32 ch);                    /* a helper under OPT_CHANGING_WEATHER (below) */
#endif

ORIG(0x06044040) void x006_map_init(void)
{
    s32 k, pass, cnt, j, h = 0, kind, mode, x, z;
    u32 t;
    u8 *p;
    s16 *o;
    s1st_E5EC(WIDE_WIN_X0, 8, WIDE_WIN_X1, 0xE7, 0x800, WIDE_CX, 120);   /* 0, 0x13F, 0xA0; 352 0x15F, 0xB0; PC -pad, 319 + pad */
    s1st_CCD4(0, 8, WIDE_X1, 0xE7);
    s1st_CB28(5, 12);
    s1st_CB28(1, 12);
    s1st_E6BC(2);
    s1st_15018();
    s1st_16D00();
    MEM32(0x06048700) = MEM32(MEM32(0x00290000));
    MEM32(0x060486F0) = 0x00292000;
    if ((HDR[1] & 2) && MEMS32(0x00292000 + 0xA4) > 0xAFFF)
        HDR[1] &= 0xFD;
    for (k = 0; k <= 7; k++)
        HOOKS[k] = 0;
    MEM16(LIGHT + 32) = MEM16(MEM32(HDR + 8));
    MEM16(LIGHT + 34) = MEM16(MEM32(HDR + 8) + 2);
    for (k = 0; k <= 31; k++) {
        o = (s16 *)MEM32(HDR + 12);
#if OPT_CHANGING_WEATHER        /* option CHANGING_WEATHER: the weather's offsets (a battle map only) added to the header's tint */
        x006_tint(o[0] + x006_wx(0), o[1] + x006_wx(1), o[2] + x006_wx(2), (u16 *)MEM32(HDR + 4) + k);
#else
        x006_tint(o[0], o[1], o[2], (u16 *)MEM32(HDR + 4) + k);
#endif
    }
    x006_light_init();
    /* OPT_SCENARIO_BANKS: S1's battle maps lack the header's bit 0x08 (the combat backdrop's bitmap screen, which X007
     * loads to VDP2 0x60000 once at battle start: S1 drew it in its own combat code). In a battle of S1's scene set the
     * bit is set for the map in RAM (27 of S1's 33 battle maps are field maps too, which must not have it; SF3X build
     * 59 did the same) */
    if (OPT_SCENARIO_BANKS && BANK_LAYER_READY && MEM16(MEM32(0x0602A054) + 0x18) && bank_s1_numbering())
        HDR[0] |= 8;
    x006_screens_init();
    for (pass = 0; pass <= 5; pass++) {
        if (pass == 5) {
            MEM16(0x060486F4) = h;
            if ((s32)MAP_CHUNK(0xAC) > 0)
                s1st_decompress(MAP_CHUNK(0xA8), 0x060B0000);
        } else
            s1st_decompress(MAP_CHUNK(pass * 8 + 48), 0x060B0000);
        cnt = MEMS16(0x060B0000);
        p = (u8 *)0x060B0004;
        for (j = 0; j < cnt; j++, h++, p += 4) {
            if (h > 0xFE)
                break;
            kind = x006_model_kind(h);
            if (kind == 0)
                mode = 1;
            else if (kind == 2)
                mode = 2;
            else
                continue;
            s1st_handle_layout(h, p[0], p[1], mode, 0x060B0000 + MEM16(p + 2), 0);
        }
    }
    x006_textures(0);
    x006_textures(1);
    x006_textures(2);
    if (HDR[0] & 2) {
        MEM32(0x060489CC) = s1st_handle_layout(0x100, X006_ATLAS_W, X006_ATLAS_H, 2, 0x060B0000, 0);
        MEM32(0x060489F4) = s1st_handle_layout(0x101, 24, 64, 2, 0x060B0000, 0);
    }
    if ((s32)MAP_CHUNK(0xA4) > 0)
        s1st_dma_copy(0x060A0000, MAP_CHUNK(0xA0), MAP_CHUNK(0xA4));
    MEM8(RECT_ON) = 0;
    if ((HDR[0] & 2) && !(HDR[0] & 0x80)) {
        MEM32(0x060486F8) = 0x060A000C;
        MEM16(0x06048720) = MEM16(0x060A0008);
    } else {
        MEM32(0x060486F8) = 0x0029210C;
        MEM16(0x06048720) = MEM16(0x00292108);
    }
    MEM32(0x060486FC) = MAP_CHUNK(24);
    x006_texanim_init();
    x006_flag_groups_init();
    s1st_decompress(MAP_CHUNK(40), 0x060B2000);
    for (k = 0; k <= 0xFFF; k++)
        MEM8(0x060B9000 + k) = 0xFF;
    if (HDR[0] & 2) {
        t = MAP_CHUNK(20) ? MAP_CHUNK(16) : 0x060A0000;
        MEM32(0x0604899C) = t + 0x2000;
        MEM32(0x060489EC) = t + 0xB600;
        MEM32(0x060489AC) = t;
        x006_rebuild_attrs();
        x006_blocks_init();
        x006_quads_init();
    }
    if (HDR[0] & 2) {
        x006_stream_init();
        x006_quads_build();
    }
    t = MEM32(BLOCKS - 12);
    if (t == 0xDEADADD0)
        MEM32(0x06048710) = 0;
    else {
        MEM32(0x06048710) = MEM32(t);
        MEM32(0x06048714) = MEM32(t + 4);
        MEM32(0x06048718) = MEM32(BLOCKS - 8);
    }
    x006_light_upload();
    x005_camera_bounds((s16 *)MEM32(HDR + 92));
    x005_player_bounds((s16 *)(MEM32(HDR + 92) + 8));
    s1st_C7D4(20);
    for (z = 0; z <= 63; z++)
        for (x = 0; x <= 63; x++)
            if (z == 0 || z == 63 || x == 0 || x == 63)
                MEM16(0x060B6000 + (z * 64 + x) * 2) &= 0xFF00;
    x002_flag_clear(0x13C);
}

/* export 3: the map's hooks set from a list of {index, function} (index -1 ends it) */
ORIG(0x060444AC) void x006_set_hooks(u32 *l)
{
    for (; l[0] != 0xFFFFFFFF; l += 2)
        HOOKS[l[0]] = l[1];
}

/* export 4: the s16 at 0x060486F4 */
ORIG(0x060444D0) s32 x006_export4(void)
{
    return MEMS16(0x060486F4);
}

/* the light table from the header's 32 colours (+4) at full level (0x060467F0 (0x10000, colour)) */
ORIG(0x060444DC) void x006_light_init(void)
{
    s16 i;
    for (i = 0; i <= 31; i++)
        LIGHT_TAB[i] = x006_colour_scale(0x10000, ((u16 *)MEM32(HDR + 4))[i]);
}

/* export 24: Gouraud table k (VDP1 0x25C7FF00 + 8 k) set to four copies of colour rgb */
ORIG(0x0604452C) void x006_gouraud_set(s32 k, s32 rgb)
{
    u16 b[4];
    b[0] = rgb;
    b[1] = rgb;
    b[2] = rgb;
    b[3] = rgb;
    s1st_16ED4(b, 0x25C7FF00 + (s16)k * 8, 8);
}

/* the light table's 32 colours to Gouraud tables 0-31 (export 24) */
ORIG(0x0604456C) void x006_light_upload(void)
{
    s16 i;
    for (i = 0; i <= 31; i++)
        x006_gouraud_set(i, LIGHT_TAB[i]);
}

/* export 13: the light table from the header's colours at level (0x060467F0), then uploaded */
ORIG(0x060445A8) void x006_light_set_level(s32 level)
{
    s16 i;
    for (i = 0; i <= 31; i++)
        LIGHT_TAB[i] = x006_colour_scale(level, ((u16 *)MEM32(HDR + 4))[i]);
    x006_light_upload();
}

/* export 19: texture animation k paused (pause set) or resumed: its old state; -1 for k past the count */
ORIG(0x06044604) s32 x006_texanim_pause(s32 k, s32 pause)
{
    s16 *p, old;
    if (k >= MEMS16(TEXANIM_COUNT))
        return -1;
    p = &TEXANIM_STATE[k];
    old = *p;
    if ((s8)pause)
        *p = old | 0x8000;
    else
        *p = old & 0x7FFF;
    return old;
}

/* export 20: texture animation k at frame f: its state f and its wait the frame's (its run's word f + 1) */
ORIG(0x06044640) void x006_texanim_set_frame(s32 k, s32 f)
{
    if (k >= MEMS16(TEXANIM_COUNT))
        return;
    TEXANIM_STATE[k] = (s16)f;
    TEXANIM_WAIT[k] = (TEXANIM_LIST + TEXANIM_START[k])[(s16)f + 1];
}

/* the texture animations found in the header's list (+24): 48 states 4, then each run (ended by -2; -1 ends the
 * list) one animation from its first word, 48 at most, each at word 4 with its wait the run's word 3 */
ORIG(0x06044688) void x006_texanim_init(void)
{
    s32 i;
    s32 w;
    for (i = 0; i <= 47; i++)
        TEXANIM_STATE[i] = 4;
    MEM16(TEXANIM_COUNT) = 1;
    TEXANIM_START[0] = 0;
    for (i = 0;; i++) {
        w = TEXANIM_LIST[i];
        if (w == -1) {
            MEM16(TEXANIM_COUNT) = MEM16(TEXANIM_COUNT) - 1;
            break;
        }
        if (w == -2) {
            TEXANIM_START[MEMS16(TEXANIM_COUNT)] = i + 1;
            MEM16(TEXANIM_COUNT) = MEM16(TEXANIM_COUNT) + 1;
        }
    }
    if (MEMS16(TEXANIM_COUNT) > 48)
        MEM16(TEXANIM_COUNT) = 48;
    for (i = 0; i < MEMS16(TEXANIM_COUNT); i++) {
        TEXANIM_STATE[i] = 4;
        TEXANIM_WAIT[i] = (TEXANIM_LIST + TEXANIM_START[i])[3];
    }
}

/* the texture animations' frame: each one not paused (state bit 15) counts its wait down; at 0 the frame at its
 * state (a run of the header's list +24: handle, width, height, then {data offset (from *0x060486FC), wait} pairs
 * from word 4, -2 back to word 4) is decompressed to 0x060B0000 and laid out in the handle (above 0xFF: 0x100 lower,
 * mode 2, the handle on the debug screen), the next wait taken and the state moved on two words */
ORIG(0x0604473C) void x006_texanim_frame(void)
{
    u32 base = MEM32(0x060486FC), *run;
    s32 i, s, h;
    for (i = 0; i < MEMS16(TEXANIM_COUNT); i++) {
        s = TEXANIM_STATE[i];
        if (s < 0)
            continue;
        run = TEXANIM_LIST + TEXANIM_START[i];
        if (run[s] == 0xFFFFFFFE)
            TEXANIM_STATE[i] = 4;
        if (!TEXANIM_WAIT[i]) {
            s1st_decompress(base + run[TEXANIM_STATE[i]], 0x060B0000);
            h = run[0];
            if (h <= 0xFF)
                s1st_handle_layout(h, run[1], run[2], 1, 0x060B0000, 0);
            else {
                s1st_14354(h - 0x100, 24, 22);
                s1st_handle_layout(run[0] - 0x100, run[1], run[2], 2, 0x060B0000, 0);
            }
            TEXANIM_WAIT[i] = run[TEXANIM_STATE[i] + 1];
            TEXANIM_STATE[i] = TEXANIM_STATE[i] + 2;
        }
        TEXANIM_WAIT[i] = TEXANIM_WAIT[i] - 1;
    }
}

/* the flag-switched scenery groups primed: each one's state the opposite of its flag, so the next update (0x060448A8)
 * applies it */
ORIG(0x06044850) void x006_flag_groups_init(void)
{
    u32 *g = FLAG_GROUPS;
    s16 i;
    for (i = 0; g[i] != 0xFFFFFFFF; i += 4)
        g[i + 3] = x002_flag(g[i]) ? 0 : 1;
}

/* the flag-switched scenery groups: each one whose flag changed takes it as its state and shows one list's scenery
 * (b when set, a when clear), hiding the other's (+0 bit 31) */
ORIG(0x060448A8) void x006_flag_groups_update(void)
{
    u32 *g = FLAG_GROUPS, *r;
    s16 i, k;
    s16 *show, *hide;
    s32 f;
    for (i = 0; g[i] != 0xFFFFFFFF; i += 4) {
        r = &g[i];
        f = x002_flag(r[0]);
        if ((u32)f == r[3])
            continue;
        r[3] = f;
        if (f) {
            show = (s16 *)r[2];
            hide = (s16 *)r[1];
        } else {
            show = (s16 *)r[1];
            hide = (s16 *)r[2];
        }
        for (k = 0; show[k] != -1; k++)
            MEM32(BLOCKS + show[k] * 60) = MEM32(BLOCKS + show[k] * 60) & 0x7FFFFFFF;
        for (k = 0; hide[k] != -1; k++)
            MEM32(BLOCKS + hide[k] * 60) = MEM32(BLOCKS + hide[k] * 60) | 0x80000000;
    }
}

/* a model drawn at pos (16.16 x, y, z), turned by rot (s16 x, y, z; z, then y, then x, each only when not 0) and
 * scaled; nothing for no model */
ORIG(0x06044984) void x006_model_draw(u32 model, s32 *pos, s32 *scale, s16 *rot)
{
    if (!model)
        return;
    s1st_15620();
    s1st_055BC(pos[0], pos[1], pos[2]);
    if (rot[2])
        s1st_09B54(rot[2]);
    if (rot[1])
        s1st_09ADC(rot[1]);
    if (rot[0])
        s1st_09A64(rot[0]);
    s1st_156F0(scale[0], scale[1], scale[2]);
    s1st_15740(model);
    s1st_15650();
}

/* export 31: a map object (X005 kinds 4 and 7) drawn: the header's model pair +36 (+40 for mode 1; none: nothing),
 * radius 32.0; while export 22's rectangle is on, only inside it (x and z negated, whole units); the header's angle
 * (+48), the object's place (x and z negated) and facing (+8); two parts of 28 bytes ({model, s16 x, y, z, ...,
 * scale at +16}), the second also turned by the object's +6 */
ORIG(0x06044A1C) void x006_obj_model(u8 *o, s32 mode)
{
    u8 *m = (u8 *)MEM32(HDR + 36);
    s32 x, z, k, pos[3];
    s16 rot[3];
    if (!m)
        return;
    if ((s8)mode)
        m = (u8 *)MEM32(HDR + 40);
    if (MEM8(RECT_ON) == 1) {
        x = (s16)((-MEMS32(o + 12)) / 0x10000);
        if (x > MEMS16(0x06048820) || x < MEMS16(0x060487B0))
            return;
        z = (s16)((-MEMS32(o + 20)) / 0x10000);
        if (z > MEMS16(0x06048822) || z < MEMS16(0x06048894))
            return;
    }
    MEM32(o + 24) = 0x200000;
    s1st_15620();
    s1st_09ADC(MEMS16(HDR + 48));
    s1st_055BC(-MEMS32(o + 12), MEM32(o + 16), -MEMS32(o + 20));
    s1st_09ADC(MEMS16(o + 8));
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    for (k = 0; k <= 1; k++, m += 28) {
        pos[0] = MEMS16(m + 4) << 16;
        pos[1] = MEMS16(m + 6) << 16;
        pos[2] = MEMS16(m + 8) << 16;
        if (k == 1)
            rot[0] = MEMS16(o + 6);
        x006_model_draw(MEM32(m), pos, (s32 *)(m + 16), rot);
    }
    s1st_15650();
}

/* export 32: the header's model +44 (none: nothing) drawn at the object's place, turned by its +6, +8, +10, radius
 * 32.0 */
ORIG(0x06044B90) void x006_obj_model2(u8 *o)
{
    u8 *m = (u8 *)MEM32(HDR + 44);
    if (!m)
        return;
    MEM32(o + 24) = 0x200000;
    s1st_15620();
    x006_model_draw(MEM32(m), (s32 *)(o + 12), (s32 *)(m + 16), (s16 *)(o + 6));
    s1st_15650();
}

/* hook 0's default, each frame: the map's scenery (*0x060486F8, *0x06048720 records of 60 bytes: 8 level-of-detail
 * models, s16 x, y, z, s16 turn x, y, z, scale (3 words), s16 radius mark (10000: 5000 units), u16 flags) drawn under
 * the header's turn (+48): each one inside export 22's rectangle while it's on, on the screen (radius the header's
 * +16 x 2, or 5000), shown (model 0's top bit clear), with flag bit 4 only when its octant (bits 0-2) faces the
 * camera within the header's range (+50 to +52 from the camera's angle), turned (flag bit 3: about y with the
 * camera too), its model by the depth (>> 23, at most 7). Uncached addresses for a table below 0x06000000 */
ORIG(0x06044BE0) void x006_scenery_draw(void)
{
    s32 rect = MEM8(RECT_ON) == 1, rad, ang, lo, hi, k, d, n, x, z, pos[3], r, s, fl, lod;
    s8 vis[8];
    s16 rot[3];
    u8 *b;
    rad = MEMS16(HDR + 16) << 17;
    s1st_170F0();
    ang = (s16)s1st_atan(MEMS32(CAMERA_POS + 8) - MEMS32(CAMERA_AT + 8), MEMS32(CAMERA_POS) - MEMS32(CAMERA_AT));
    lo = MEMS16(HDR + 50);
    hi = MEMS16(HDR + 52);
    for (k = 0; k <= 7; k++) {
        d = (s16)((s16)(k * 0x2000) - ang);
        vis[k] = d >= lo && d <= hi;
    }
    s1st_15620();
    s1st_09ADC(MEMS16(HDR + 48));
    b = BLOCKS;
    if ((u32)b <= 0x05FFFFFF)
        b = (u8 *)((u32)b | 0x20000000);
    n = MEMS16(0x06048720);
    if (n) {
        do {
            x = MEMS16(b + 32);
            if (rect && (x > MEMS16(0x06048820) || x < MEMS16(0x060487B0)))
                continue;
            z = MEMS16(b + 36);
            if (rect && (z > MEMS16(0x06048822) || z < MEMS16(0x06048894)))
                continue;
            pos[0] = x << 16;
            pos[1] = MEMS16(b + 34) << 16;
            pos[2] = z << 16;
            r = MEMS16(b + 56) == 10000 ? 0x13880000 : rad;
            s = s1st_17104(pos, r);
            if (s < 0 || MEMS16(b) <= 0)
                continue;
            fl = MEM16(b + 58);
            if ((fl & 16) && !vis[fl & 7])
                continue;
            rot[0] = MEM16(b + 38);
            rot[1] = MEM16(b + 40);
            rot[2] = MEM16(b + 42);
            lod = (u32)s >> 16 << 1 >> 8;
            if (lod > 7)
                lod = 7;
            if (fl & 8)
                rot[1] = ang + rot[1];
            x006_model_draw(MEM32(b + lod * 4), pos, (s32 *)(b + 44), rot);
        } while (b += 60, --n != 0);
    }
    s1st_15650();
}

#if OPT_MAGIC_RANGE_DISPLAY
/* OPT_MAGIC_RANGE_DISPLAY: the tile shading's step for x006_map_colours: X012's x012_ring_shade while the spell ring is shown (masks
 * set) and X012's code is the code that marked it; else x006_shade_tiles, as with no ring. The check (magic_range.h, "X012 in
 * memory"): the key, the first MR_SIG_WORDS words of x012_ring_shade and of x012_ring_counts (which it calls) rotated into one
 * word, is taken by the first step after the C display's refresh (x006_request_refresh leaves MR_TAKE in the state word; X012 has
 * just marked the ring and x007_map_look waits frames there) and compared at every step after. Another module over either helper
 * (a battle cutscene's X022, X023-X044 at 0x06078000 inside one, a combat scene's data) gives another key, and so would a block
 * someone else wrote (no take mark, another key word): the ring is dropped (the masks cleared, so x006_view_attrs stops drawing it
 * too). In the dead tail of x006_scenery_draw's slot (its C 468 bytes of 596) */
HELPER(0x06044DB4)
ORIG(0x06044DB4) void x006_ring_step(void)
{
    u32 k = 0, i;
    if (MEM32(MR_MASKS)) {
        for (i = 0; i < MR_SIG_WORDS * 4; i += 4) {
            k = ((k << 1) | (k >> 31)) ^ MEM32(MR_SHADE_AT + i);
            k = ((k << 1) | (k >> 31)) ^ MEM32(MR_COUNTS_AT + i);
        }
        if (MEM32(MR_STATE) == MR_TAKE) {
            MEM32(MR_STATE) = 0;
            MEM32(MR_KEY) = k;
        }
        if (MEM32(MR_KEY) == k) {
            x012_ring_shade();
            return;
        }
        MEM32(MR_MASKS) = 0;
        MEM32(MR_MASKS + 4) = 0;
    }
    x006_shade_tiles();
}
#endif

/* nothing (0x06044E44's stand-in callback) */
ORIG(0x06044E34) void x006_nothing(void)
{
}

/* the byte 0x06048892 cleared */
ORIG(0x06044E38) void x006_44E38(void)
{
    MEM8(0x06048892) = 0;
}

/* export 1 (and the map's task): the map's frame. Unless flag 0x13F: flag 0x113 hides the screens and ends it, else
 * with header byte 0's bit 2 or 4 the backdrop shown. The texture animations; the camera matrix (stored at
 * 0x06048918); the light's direction through the camera (1ST 0x06009CC8); with header byte 0's bit 1 the polygon map
 * drawn (hooks 1 and 2, or 0x06047C5C and 0x060481F0; the slave's mark set), the mark's clearing queued on the
 * slave; with bit 0 the scenery (hook 0, or 0x06044BE0); hook 7. The camera's unit direction (0x06048740). With bit
 * 1: the view window put ahead of the camera; when it moved or a refresh is asked (0x80 | mode) and no copy is
 * pending, the places cleared (mode 0 and 1 start the flashes at 0x06048952 and 0x06048950), the slave waited for,
 * the blocks placed and their attributes set (0x0604796C), the copy marked (2); the shading's step 2 or flag 0x111
 * mark it too; the colours (0x06046920); the streamed window noted (999 while counting down). With bit 0 the flag
 * groups. The sky (0x06045B28) under last frame's camera; the sky's redraw mark (0x0604874C: always from -1 or with
 * flag 0x133, else when the camera's or its target's height moved, or flag 0x10D); the camera kept; the two
 * flashes (colour offsets 0 and -64, counting down) */
ORIG(0x06044E44) void x006_frame(void)
{
    s32 v1[3], v2[3], d[3], l, r;
    s16 c0[3], c1[3];
    c0[0] = 0;
    c0[1] = 0;
    c0[2] = 0;
    c1[0] = -64;
    c1[1] = -64;
    c1[2] = -64;
    if (!x002_flag(0x13F)) {
        if (x002_flag(0x113) == 1) {
            s1st_DEC0(0x100000);
            return;
        }
        if (HDR[0] & 20)
            s1st_DEC0(16);
    }
    x006_texanim_frame();
    s1st_1568A(0);
    s1st_9BF8(CAMERA_POS, CAMERA_AT, MEMS16(0x06023A1C));
    s1st_0A274((s32 *)0x06048918);
    s1st_15620();
    s1st_09ADC(MEMS16(LIGHT + 0x22));
    s1st_09A64(MEMS16(LIGHT + 0x20));
    s1st_09BCC(0, 0, 0, v1);
    s1st_09BCC(0, 0, 0x10000, v2);
    v2[0] = v2[0] - v1[0];
    v2[1] = v2[1] - v1[1];
    v2[2] = v2[2] - v1[2];
    s1st_15650();
    s1st_09CC8(v2);
    if (HDR[0] & 2) {
        MEM8(SLAVE_BUSY) = 0xFF;
        if (HOOKS[1])
            HOOK(1)();
        else
            x006_blocks_draw();
        if (HOOKS[2])
            HOOK(2)();
        else
            x006_quads_draw();
    } else
        MEM8(SLAVE_BUSY) = 0;
#if OPT_FIRST_PERSON
    x003_fp_sky();
#elif OPT_FIRST_PERSON_VIEW
    x003_fpv_sky();
#endif
    s1st_slave_func(0x06044E38, 0);
    if (HDR[0] & 1) {
        if (HOOKS[0])
            HOOK(0)();
        else
            x006_scenery_draw();
    }
    if (HOOKS[7])
        HOOK(7)();
    d[0] = MEMS32(CAMERA_AT) - MEMS32(CAMERA_POS);
    d[1] = MEMS32(CAMERA_AT + 4) - MEMS32(CAMERA_POS + 4);
    d[2] = MEMS32(CAMERA_AT + 8) - MEMS32(CAMERA_POS + 8);
    d[0] = s1st_divfx(0x100000, d[0]);
    d[1] = s1st_divfx(0x100000, d[1]);
    d[2] = s1st_divfx(0x100000, d[2]);
    l = s1st_sqrtfx(s1st_mulfx(d[0], d[0]) + s1st_mulfx(d[1], d[1]) + s1st_mulfx(d[2], d[2]));
    MEM32(LOOK_DIR) = s1st_divfx(l, d[0]);
    MEM32(LOOK_DIR + 4) = s1st_divfx(l, d[1]);
    MEM32(LOOK_DIR + 8) = s1st_divfx(l, d[2]);
    if (HDR[0] & 2) {
        x006_view_window((s16)(WHOLE(MEM32(CAMERA_POS)) + 64), (s16)(WHOLE(MEM32(CAMERA_POS + 8)) + 64));
        if ((MEMS16(VIEW_BX) != MEMS16(STREAM_BX) || MEMS16(VIEW_BZ) != MEMS16(STREAM_BZ) || (MEM8(REFRESH) & 0x80))
            && !MEM8(0x060489DC)) {
            for (r = 0; r <= X006_NLAST; r++)
                MEM16(BLOCK_PLACES + r * 10) = 0xFFFF;
            r = MEM8(REFRESH);
            if (r == 0x80)
                MEM8(0x06048952) = 2;
            else if (r == 0x81)
                MEM8(0x06048950) = 2;
            MEM8(REFRESH) &= 0x7D;
            while (MEM8(SLAVE_BUSY | 0x20000000))
                x006_nothing();
            x006_view_attrs();
            MEM8(0x060489DC) = 2;
        }
        if ((s8)MEM8(SHADE_STEP) == 2)
            MEM8(0x060489DC) = 1;
        if (x002_flag(0x111)) {
            MEM8(0x060489DC) = 1;
            MEM8(0x060489B0) = 1;
        }
        x006_map_colours();
        if (MEM8(0x060489A8)) {
            MEM16(STREAM_BX) = 999;
            MEM16(STREAM_BZ) = 999;
        } else {
            MEM16(STREAM_BX) = MEM16(VIEW_BX);
            MEM16(STREAM_BZ) = MEM16(VIEW_BZ);
        }
    }
    if (HDR[0] & 1)
        x006_flag_groups_update();
    s1st_1568A(0);
    s1st_9BF8(LAST_POS, LAST_AT, MEMS16(LAST_ROLL));
    x006_sky();
    if ((s8)MEM8(0x0604874C) == -1 || x002_flag(0x133) == 1)
        MEM8(0x0604874C) = 1;
    else {
        MEM8(0x0604874C) = 0;
        if (MEM32(CAMERA_POS + 4) != MEM32(LAST_POS + 4) || MEM32(CAMERA_AT + 4) != MEM32(LAST_AT + 4)
            || x002_flag(0x10D))
            MEM8(0x0604874C) = 1;
    }
    MEM32(LAST_POS) = MEM32(CAMERA_POS);
    MEM32(LAST_POS + 4) = MEM32(CAMERA_POS + 4);
    MEM32(LAST_POS + 8) = MEM32(CAMERA_POS + 8);
    MEM32(LAST_AT) = MEM32(CAMERA_AT);
    MEM32(LAST_AT + 4) = MEM32(CAMERA_AT + 4);
    MEM32(LAST_AT + 8) = MEM32(CAMERA_AT + 8);
    MEM16(LAST_ROLL) = MEM16(0x06023A1C);
    if ((s8)MEM8(0x06048952) == 1)
        s1st_1417C(16, 1, c0);
    if ((s8)MEM8(0x06048952) > 0)
        MEM8(0x06048952) = MEM8(0x06048952) - 1;
    if ((s8)MEM8(0x06048950) == 1)
        s1st_1417C(16, 1, c1);
    if ((s8)MEM8(0x06048950) > 0)
        MEM8(0x06048950) = MEM8(0x06048950) - 1;
}

/* export 21: the header's half-word +84 */
ORIG(0x0604537C) s32 x006_hdr_84(void)
{
    return MEMS16(HDR + 84);
}

/* export 22: the rectangle export 31 draws map objects in, on (1) or off: x from x0 to x1, z from z0 to z1 (whole
 * units), kept negated */
ORIG(0x0604538C) void x006_set_rect(s32 on, s32 x0, s32 z0, s32 x1, s32 z1)
{
    MEM8(RECT_ON) = on;
    MEM16(0x060487B0) = -(s16)x1;
    MEM16(0x06048894) = -(s16)z1;
    MEM16(0x06048820) = -(s16)x0;
    MEM16(0x06048822) = -(s16)z0;
}

/* export 23: export 22's rectangle on, m whole units either side of the point 620 units from the camera toward the
 * point it looks at (on the ground plane) */
ORIG(0x060453C8) void x006_rect_ahead(s32 m)
{
    s32 nx, nz, len, ux, uz, x, z;
    m = (s16)m;
    nx = s1st_divfx(0x80000, MEMS32(CAMERA_AT) - MEMS32(CAMERA_POS));
    nz = s1st_divfx(0x80000, MEMS32(CAMERA_AT + 8) - MEMS32(CAMERA_POS + 8));
    len = s1st_sqrtfx(s1st_mulfx(nx, nx) + s1st_mulfx(nz, nz));
    ux = s1st_divfx(len, nx);
    uz = s1st_divfx(len, nz);
    x = WHOLE(MEMS32(CAMERA_POS) + ux * 0x26C);
    z = WHOLE(MEMS32(CAMERA_POS + 8) + uz * 0x26C);
    x006_set_rect(1, (s16)(x - m), (s16)(z - m), (s16)(x + m), (s16)(z + m));
}

/* export 25: the 32 light-table colours tinted (0x06046760) and uploaded */
ORIG(0x060454B4) void x006_light_tint(s32 dr, s32 dg, s32 db)
{
    s32 i;
    for (i = 0; i <= 31; i++)
        x006_tint((s16)dr, (s16)dg, (s16)db, &LIGHT_TAB[i]);
    x006_light_upload();
}

/* the map's screens set up (VDP2 through 1ST): flags cleared (0x0604874C set), priorities and colour calculation,
 * line colour off, the window palette restored (X003 export 38), the gradient (export 30), flag 0x159 cleared; with
 * header byte 0's bit 4 the first and second backdrops together (a rotation screen at 0x25E00000, the backdrop step
 * at 0x06048660), else the back colour at 0x25E3FE00; with bit 2 or byte 1's bit 6 the first backdrop (NBG at
 * 0x25E00000); the light from the header (+76, +78, +80; angle +82); with byte 1's bit 4 the second (NBG at
 * 0x25E60000, names at 0x25E5C000) and its scroll (+86, +88); with byte 0's bit 3 the scrolling one (0x25E60000,
 * line table 0x25E59000; its graphics from the map file when GS +24 is 0 and chunk 0x8C there) and its scroll */
ORIG(0x06045504) void x006_screens_init(void)
{
    MEM8(0x0604874C) = 1;
    MEM8(0x06048952) = 0;
    MEM8(0x06048950) = 0;
    MEM8(0x06048951) = 0;
    s1st_DEC0(0x10000);
    s1st_DEC0(0x100000);
    s1st_E06C(0);
    s1st_9D0C(5, 1);
    s1st_9D0C(1, 0);
    s1st_9D0C(-7, 2);
    s1st_9D0C(-5, 2);
    MEM16(0x060FFDA0) = 0x2024;
    s1st_E580(0x400);
    s1st_E590(66);
    x006_line_colour_on(0);
    s1st_E59C(-7, 0);
    s1st_E59C(5, 0);
    x003_undim();
    x006_backdrop_gradient();
    x002_flag_clear(0x159);
    if (HDR[0] & 16) {
        s1st_DF7C(0x25E3FE00);
        s1st_E160(16, 0);
        s1st_E1B2(0x25E00000, 0, 0xC000);
        s1st_A294(0);
        s1st_0CE84((u8 *)0x06048660);
        s1st_E158(0);
        x006_backdrop_ab();
        s1st_DEC0(16);
    } else
        s1st_FEAC(0x25E3FE00);
    if (MEMS16(HDR) & 0x440) {
        s1st_E158(0);
        s1st_DF7C(0x25E3FE00);
        s1st_CFA8(16, 2, 0x25E00000);
        s1st_9CF8(3, 4);
        x006_backdrop_a();
        if (HDR[0] & 4)
            s1st_DEC0(16);
    }
    MEM32(LIGHT) = MEMS16(HDR + 76) << 16;
    MEM32(LIGHT + 4) = MEMS16(HDR + 78) << 16;
    MEM32(LIGHT + 8) = MEMS16(HDR + 80) << 16;
    MEM16(LIGHT + 12) = MEM16(HDR + 82);
    if (HDR[1] & 16) {
        s1st_E16C(16, 0);
        s1st_E1E4(0x25E60000, 0, 0xC000);
        s1st_E274(1);
        s1st_E2B8(0x25E5C000, 0x25E5C000, 0x25E5C000, 0x25E5C000);
        s1st_D108(1, 0);
        x006_backdrop_b();
        MEM16(LIGHT + 28) = MEM16(HDR + 86);
        MEM16(LIGHT + 30) = MEM16(HDR + 88);
        s1st_A234(MEMS16(HDR + 86) << 16, MEMS16(HDR + 88) << 16);
    }
    if (HDR[0] & 8) {
        s1st_E16C(16, 0);
        s1st_CF84(16, 2, 0x25E60000);
        s1st_9CF8(1, 5);
        s1st_D114(0x25E59000);
        s1st_D108(1, 0);
        if (!MEM16(MEM32(0x0602A054) + 24) && MAP_CHUNK(0x8C))
            x006_backdrop_load();
        s1st_9D0C(5, 2);
        s1st_9D0C(1, 1);
        MEM16(LIGHT + 28) = MEM16(HDR + 86);
        MEM16(LIGHT + 30) = MEM16(HDR + 88);
        s1st_A234(MEMS16(HDR + 86) << 16, MEMS16(HDR + 88) << 16);
    }
    s1st_CD5C(17);
}

/* the first backdrop: the header's palette +60 (all of it bit 15 with header byte 1's bit 7) to CRAM 0x25F00800, the
 * map file's chunks +112 and +120 to VDP2 0x25E00000 and 0x25E10000 */
ORIG(0x06045828) void x006_backdrop_a(void)
{
    s32 i;
    u16 *p;
    if (HDR[1] & 0x80) {
        p = (u16 *)MEM32(HDR + 60);
        for (i = 0; i < 256; i++)
            p[i] |= 0x8000;
    }
    s1st_dma_copy(0x25F00800, MEM32(HDR + 60), 0x200);
    s1st_decompress(MAP_CHUNK(112), 0x060B0000);
    s1st_dma_copy(0x25E00000, 0x060B0000, 0x10000);
    s1st_decompress(MAP_CHUNK(120), 0x060B0000);
    s1st_dma_copy(0x25E10000, 0x060B0000, 0x10000);
}

/* the second backdrop: the header's palette +64 to CRAM 0x25F00A00, chunks +0x88 and +0x90 to VDP2 0x25E60000 and
 * 0x25E70000, chunk +0x98 (a pattern-name table, palette 5) to 0x25E5C000 */
ORIG(0x060458C8) void x006_backdrop_b(void)
{
    s1st_dma_copy(0x25F00A00, MEM32(HDR + 64), 0x200);
    s1st_decompress(MAP_CHUNK(0x88), 0x060B0000);
    s1st_dma_copy(0x25E60000, 0x060B0000, 0x10000);
    s1st_decompress(MAP_CHUNK(0x90), 0x060B0000);
    s1st_dma_copy(0x25E70000, 0x060B0000, 0x10000);
    s1st_decompress(MAP_CHUNK(0x98), 0x060B0000);
    x006_names_fix((u16 *)0x060B0000, 5, 0x4000, 0);
    s1st_dma_copy(0x25E5C000, 0x060B0000, 0x4000);
}

/* both: the first backdrop (as 0x06045828), then chunks +0x80 and +0x98 (pattern-name tables, palette 4) to VDP2
 * 0x25E60000 and 0x25E70000 */
ORIG(0x06045970) void x006_backdrop_ab(void)
{
    s32 i;
    u16 *p;
    if (HDR[1] & 0x80) {
        p = (u16 *)MEM32(HDR + 60);
        for (i = 0; i < 256; i++)
            p[i] |= 0x8000;
    }
    s1st_dma_copy(0x25F00800, MEM32(HDR + 60), 0x200);
    s1st_decompress(MAP_CHUNK(112), 0x060B0000);
    s1st_dma_copy(0x25E00000, 0x060B0000, 0x10000);
    s1st_decompress(MAP_CHUNK(120), 0x060B0000);
    s1st_dma_copy(0x25E10000, 0x060B0000, 0x10000);
    s1st_decompress(MAP_CHUNK(0x80), 0x060B0000);
    x006_names_fix((u16 *)0x060B0000, 4, 0x10000, 0);
    s1st_dma_copy(0x25E60000, 0x060B0000, 0x10000);
    s1st_decompress(MAP_CHUNK(0x98), 0x060B0000);
    x006_names_fix((u16 *)0x060B0000, 4, 0x10000, 0);
    s1st_dma_copy(0x25E70000, 0x060B0000, 0x10000);
}

/* the light table's backdrop half (CRAM 0x25F00A00, 512 bytes, from the header's +64), its last colour 0x8000 (written while the
 * DMA still runs: on the Saturn the copy's own last word lands after it, so the 0x8000 is overwritten; ENGINE_NOTES, 0x06016ED4); the
 * map file's chunks +0x88 and +0x90 to VDP2 0x25E60000 and 0x25E70000 */
ORIG(0x06045A64) void x006_backdrop_load(void)
{
    s1st_dma_copy(0x25F00A00, MEM32(HDR + 64), 0x200);
    MEM16(0x25F00BFE) = 0x8000;
    s1st_decompress(MAP_CHUNK(0x88), 0x060B0000);
    s1st_dma_copy(0x25E60000, 0x060B0000, 0x10000);
    s1st_decompress(MAP_CHUNK(0x90), 0x060B0000);
    s1st_dma_copy(0x25E70000, 0x060B0000, 0x10000);
}

/* a VDP2 pattern-name table (bytes / 2 words) fixed up: palette pal (bits 12-15) and the characters moved to vram
 * (32 bytes each) */
ORIG(0x06045AEC) void x006_names_fix(u16 *p, s32 pal, u32 bytes, u32 vram)
{
    u16 i, hi = (u16)(pal << 12);
    u32 n = bytes >> 1, add = (vram >> 6) * 2;
    for (i = 0; i < n; i++)
        p[i] = (p[i] | hi) + add;
}

/* nothing (waited on while 0x060FFC13 is set) */
ORIG(0x06045B24) void x006_idle(void)
{
}

/* the light and the sky, each frame: with header byte 0's bit 2 or 4 the backdrop sequence (0x06045D40), then hook 6
 * instead of the rest, else the light put (pushed matrix, hook 5, moved to its vector, turned by its angle; 1ST
 * 0x06009D28, 0x060153F0, and unless hook 5 or 0x06048951, with 0x0604874C, 0x060153D8 once 0x060FFC13 clears) and hook
 * 3; with its bit 3 the scrolling backdrop: a point far along 0x06048740's direction from the camera put on the screen
 * (matrix 0x06048918), its x the angle x 1024, its y less the camera's height / 142 (none with flag 0x159), plus +28
 * and +30 (to 0x06048948, 0x0604894C; 1ST 0x0600A234) */
ORIG(0x06045B28) void x006_sky(void)
{
    s32 v[3], w[3], s[2], ang;
    void (*h)(void);
    if (HDR[0] & 20) {
        x006_backdrop_seq();
        v[0] = MEM32(LIGHT);
        v[1] = MEM32(LIGHT + 4);
        v[2] = MEM32(LIGHT + 8);
        ang = MEMS16(LIGHT + 12);
        if (HOOKS[6])
            HOOK(6)();
        else {
            s1st_15620();
            h = HOOK(5);
            if (h)
                h();
            s1st_055BC(v[0], v[1], v[2]);
            s1st_09A64(ang);
            s1st_09D28();
            s1st_153F0();
            if (MEM8(0x0604874C) && !MEM8(0x06048951) && !h) {
                while (MEM8(0x060FFC13))
                    x006_idle();
                s1st_153D8();
            }
            if (HOOKS[3])
                HOOK(3)();
            s1st_15650();
        }
    }
    if (HDR[0] & 8) {
        ang = (s16)s1st_atan(MEM32(0x06048748), MEM32(0x06048740));
        s1st_15620();
        s1st_1568A(0);
        s1st_055BC(MEM32(CAMERA_POS), MEM32(CAMERA_POS + 4), MEM32(CAMERA_POS + 8));
        s1st_09ADC(ang);
        s1st_09BCC(0, 0, 0x78000000, w);
        s1st_CC60(0x06048918);
        s1st_C9F4(w, s);
        s1st_15650();
        s[0] = ang << 10;
        if (!x002_flag(0x159))
            s[1] = s[1] - MEMS32(CAMERA_POS + 4) / 0x8E0000;
        else
            s[1] = 0;
        MEM32(LIGHT + 0x98) = (MEMS16(LIGHT + 28) << 16) + s[0];
        MEM32(LIGHT + 0x9C) = (MEMS16(LIGHT + 30) - s[1]) << 16;
        s1st_A234(MEM32(LIGHT + 0x98), MEM32(LIGHT + 0x9C));
    }
}

/* export 27: the light's vector */
ORIG(0x06045D28) void x006_light_set_vector(s32 x, s32 y, s32 z)
{
    MEM32(LIGHT) = x;
    MEM32(LIGHT + 4) = y;
    MEM32(LIGHT + 8) = z;
}

/* the backdrop sequence's frame (the header's +32: 17-byte records, 0xFF ends, from the start again): when its wait
 * runs out the record is applied (1ST 0x0600CE84; with flag 0x155 16 times, "GBG" on the debug screen meanwhile) and
 * its byte 16 is the next wait */
ORIG(0x06045D40) void x006_backdrop_seq(void)
{
    u8 *s = (u8 *)MEM32(HDR + 32);
    s32 i;
    if (s[0] == 0xFF)
        return;
    if (s[MEM16(BACKSEQ_POS)] == 0xFF)
        MEM16(BACKSEQ_POS) = 0;
    if (!MEM16(BACKSEQ_WAIT)) {
        if (x002_flag(0x155)) {
            s1st_print_str(0x06045D38, s1st_text_cell(2, 16));
            for (i = 0; i <= 15; i++)
                s1st_0CE84(s + MEM16(BACKSEQ_POS));
            s1st_print_str(0x06045D3C, s1st_text_cell(2, 16));
        } else
            s1st_0CE84(s + MEM16(BACKSEQ_POS));
        MEM16(BACKSEQ_WAIT) = s[MEM16(BACKSEQ_POS) + 16];
        MEM16(BACKSEQ_POS) = MEM16(BACKSEQ_POS) + 17;
    }
    MEM16(BACKSEQ_WAIT) = MEM16(BACKSEQ_WAIT) - 1;
}

/* export 28: the byte 0x0604874C set to -1 */
ORIG(0x06045E20) void x006_45E20(void)
{
    MEM8(0x0604874C) = 0xFF;
}

/* export 29: the light */
ORIG(0x06045E2C) u32 x006_light_get(void)
{
    return LIGHT;
}

/* export 30: the backdrop again. With the header's gradient (+28: lines a0 to a1 from colour 0 to colour 1 (s8 R, G,
 * B), screens (1 the rotation screen, 2 NBG0, 4 sprites) and their rates) header byte 1's bit 7 set, colour
 * calculation and line colour on for those screens, the line-colour table (0x25E59C00: 256 entries from 0x300) and
 * its 240 colours in CRAM 0x25F00600 (bit 15 set; colour 0 above a0, 1 from a1), then X003 export 42 (1); without
 * one (-1) the header's palette +68 to CRAM 0x25F00600 */
ORIG(0x06045E38) void x006_backdrop_gradient(void)
{
    s16 *g = (s16 *)MEM32(HDR + 28);
    s32 a0, a1, c0[3], c1[3], d[3], m = 0, f, rr, rn, rs, i, k, t, span, c[3];
    if (g[0] == -1) {
        s1st_dma_copy(0x25F00600, MEM32(HDR + 68), 0x200);
        return;
    }
    HDR[1] |= 0x80;
    g = (s16 *)MEM32(HDR + 28);
    a0 = g[0];
    a1 = g[1];
    for (k = 0; k < 3; k++) {
        c0[k] = (s8)g[2 + k];
        c1[k] = (s8)g[5 + k];
    }
    f = g[8];
    rr = (s8)g[9];
    rn = (s8)g[10];
    rs = (s8)g[11];
    if (f & 1)
        m = 16;
    if (f & 2)
        m |= 1;
    if (f & 4)
        m |= 64;
    s1st_E590((u16)(m | 66));
    x006_line_colour_table(0x25E59C00);
    x006_line_colour_on((u16)m);
    if (m & 16)
        s1st_E59C(5, (u16)rr);
    if (m & 1)
        s1st_E59C(1, (u16)rn);
    if (m & 64) {
        MEM16(0x060FFDA0) = 0x1224;
        s1st_E59C(-7, (u16)rs);
    }
    for (i = 0; i <= 255; i++)
        ((u16 *)0x25E59C00)[i] = 0x300 + i;
    for (k = 0; k < 3; k++) {
        d[k] = (s8)(c1[k] - c0[k]);
        d[k] = (s8)(d[k] < 0 ? d[k] - 1 : d[k] + 1);
    }
    span = (s16)(a1 - a0);
    for (i = 0; i <= 239; i++) {
        for (k = 0; k < 3; k++) {
            if (i < a0)
                c[k] = c0[k];
            else if (i >= a1)
                c[k] = c1[k];
            else {
                t = i - a0;
                c[k] = (s8)(c0[k] + s1st_div(t * d[k], span));
            }
        }
        ((u16 *)0x25F00600)[i] = ((c[2] & 31) << 10) | ((c[1] & 31) << 5) | (c[0] & 31) | 0x8000;
    }
    x003_cursor_colour(1);
}

/* the streamed cells' index of cell (x, z) (blocks of 4 x 4 cells, 8 x 8 blocks from 0x0604896C / 0x060489F0, 32
 * cells a row), -1 outside */
ORIG(0x06046090) s32 x006_stream_cell(s32 x, s32 z)
{
    s32 bx, bz, x0 = MEMS16(STREAM_BX), z0 = MEMS16(STREAM_BZ), c;
    x = (s16)x;
    z = (s16)z;
    bx = x / 4;
    bz = z / 4;
    if (bx < x0 || bx >= x0 + X006_W)
        return -1;
    if (bz < z0 || bz >= z0 + X006_W)
        return -1;
    c = (s16)((bz - z0) * X006_W + (bx - x0));
    return (c / X006_W) * X006_CROW + (s16)(c % X006_W) * 4 + (s16)(z % 4) * X006_CCELLROW + (s16)(x % 4);
}

/* export 5: an object (X005 export 11) for map model id: kind 6, radius 48.0, scale 1.0, speeds 4.0 and 2.0, no
 * script; 0 for none free */
ORIG(0x06046150) u8 *x006_map_model_new(s32 id)
{
    u8 *o = x005_obj_alloc();
    if (o) {
        o[92] = 6;
        MEM32(o + 24) = 0x300000;
        MEM16(o + 6) = id;
        MEM32(o + 28) = 0x10000;
        MEM32(o) = 0;
        MEM16(o + 4) = 0;
        MEM32(o + 52) = 0x40000;
        MEM32(o + 56) = 0x20000;
    }
    return o;
}

/* a map model's point light (objects of kind 6): its colour (+6, RGB555) times 1 - distance / reach (reach its +24 x
 * its scale +28) added to the corners (0x06046760) of the streamed cells within reach; 0x060489A9 set after; -1 for
 * a model off the map (past 2047 units) */
ORIG(0x060461A4) s32 x006_model_light(u8 *o)
{
    s32 x = WHOLE(MEMS32(o + 12)), z = WHOLE(MEMS32(o + 20)), rad, r, n, cx, cz, i, j, k, cell, d;
    u32 c;
    if ((u16)x > 0x7FF || (u16)z > 0x7FF)
        return -1;
    rad = s1st_mulfx(MEM32(o + 24), MEM32(o + 28));
    r = WHOLE(rad);
    n = (s16)((r - 16) / 32 + 1);
    cx = (s16)((s16)(x / 32) - n);
    cz = (s16)(z / 32 - n);
    for (j = cz; j <= cz + 2 * n + 1; j++)
        for (i = cx; i <= cx + 2 * n + 1; i++) {
            cell = x006_stream_cell((s16)i, (s16)j);
            if (cell == -1)
                continue;
            for (k = 0; k <= 3; k++) {
                d = (s16)x006_cell_dist(x, z, i * 32, j * 32, (s16)k);
                if (d >= r)
                    continue;
                c = (u16)x006_colour_scale(0x10000 - s1st_divfx(rad, d << 16), MEM16(o + 6));
                x006_tint(c & 31, (c >> 5) & 31, (c >> 10) & 31, (u16 *)(MEM32(CELL_COLOURS) + cell * 8 + k * 2));
            }
        }
    MEM8(0x060489A9) = 1;
    return 0;
}

/* the objects of kind 6 (map models), each through 0x060461A4 */
ORIG(0x06046370) void x006_map_models(void)
{
    u8 *o = X005_POOL;
    s32 i;
    for (i = 0; i <= X005_OBJ_LAST; i++, o += 116)
        if (o && o[92] == 6)
            x006_model_light(o);
}

/* export 6: a refresh of the map asked for (0x0604897C = 0x80 | mode, 0x0604898C = 2), a frame waited before and
 * after unless mode 2, 0x06048951 set meanwhile, then 0x060489B0 set */
ORIG(0x060463B8) void x006_request_refresh(s32 mode)
{
    s32 m = (s8)mode;
#if OPT_MAGIC_RANGE_DISPLAY
    /* OPT_MAGIC_RANGE_DISPLAY: the spell ring shown by the refresh asked for just after it was marked (the C display's), dropped by
     * any other (a range drawn anew); X012's key taken by the next shading step (x006_ring_step: MR_TAKE), in this display's frames */
    if (MEM32(MR_STATE) != MR_FRESH) {
        MEM32(MR_MASKS) = 0;
        MEM32(MR_MASKS + 4) = 0;
        MEM32(MR_STATE) = 0;
    } else
        MEM32(MR_STATE) = MR_TAKE;
#endif
#if OPT_COLOUR_BLIND_PALETTE
    /* OPT_COLOUR_BLIND_PALETTE: the palette for the range of the refresh asked for just after x007_map_look marked it (the C
     * display's picked unit), the original colours for any other (magic_range.h CB_STATE) */
    MEM32(CB_STATE) = MEM32(CB_STATE) == CB_FRESH ? CB_SHOW : 0;
#endif
    MEM8(0x06048951) = 1;
    if (m != 2)
        s1st_frame_wait(1);
    MEM8(0x0604898C) = 2;
    MEM8(REFRESH) = 0x80 | m;
    if (m != 2)
        s1st_frame_wait(1);
    MEM8(0x06048951) = 0;
    MEM8(0x060489B0) = 1;
}

/* the model of the block of cell (x, z) (blocks of 4 x 4 cells) in the view window: 0 outside its 8 x 8 blocks */
ORIG(0x06046418) u8 *x006_view_cell(s32 x, s32 z)
{
    s32 bx = (s16)x / 4, bz = (s16)((s16)z / 4), x0 = MEMS16(VIEW_BX), z0;
    if (bx < x0 || bx >= x0 + X006_W)
        return 0;
    z0 = MEMS16(VIEW_BZ);
    if (bz < z0 || bz >= z0 + X006_W)
        return 0;
    return BLOCK_MODELS + (s16)((bz - z0) * X006_W + (bx - x0)) * 20;
}

/* export 12: cell (x, z)'s polygon attributes (12 bytes) in its block's model, or 0 outside the view window */
ORIG(0x0604648C) u8 *x006_map_get_block(s32 x, s32 z)
{
    u8 *e;
    x = (s16)x;
    z = (s16)z;
    e = x006_view_cell(x, z);
    if (!e)
        return 0;
    return (u8 *)MEM32(e + 16) + (s16)(x % 4 + (s16)(z % 4) * 4) * 12;
}

/* cell (x, z)'s four corners (its polygon's point numbers in the first block model, all blocks' polygons being
 * alike; the points those of its block in *0x0604899C: 25 a block, 150 bytes, 16 blocks a row; s16 x, y, z, an odd
 * one's upper half set) into out (4 x 3 words) */
ORIG(0x060464F4) void x006_cell_corners(s32 x, s32 z, s32 *out)
{
    u8 *pts;
    u16 *idx;
    s32 k, j, w;
    x = (s16)x;
    z = (s16)z;
    pts = (u8 *)MEM32(0x0604899C) + (s16)((z >> 2) * 16 + (x >> 2)) * 150;
    idx = (u16 *)((u8 *)MEM32(BLOCK_MODELS + 8) + (s16)(x % 4 + (z % 4) * 4) * 20 + 12);
    for (k = 0; k <= 3; k++)
        for (j = 0; j < 3; j++) {
            w = ((s16 *)(pts + idx[k] * 6))[j];
            out[k * 3 + j] = (w & 1) ? (w | 0xFFFF0000) : w;
        }
}

/* the angle whose sine is a . b */
ORIG(0x0604661C) s32 x006_asin_dot(s32 *a, s32 *b)
{
    s32 v = s1st_dot(a, b);
#if OPT_COMBAT_FAST_LOAD
    /* OPT_COMBAT_FAST_LOAD: 1ST's sqrtfx (0x0600A6E4: sgl_isqrt, 16 loop turns, about 270 cycles a call) of an argument in 0-0x10000
     * as the root's bits tried from 256 down (9 squares): sgl_isqrt is the exact integer root (0-0x10000 and 200,000 random 32-bit
     * values compared with math.isqrt); a larger or negative argument takes the library call as before */
    u32 w = 0x10000 - s1st_mulfx(v, v), r = 0, t, k;
    if (w > 0x10000)
        return (s16)s1st_atan(v, s1st_sqrtfx(w));
    for (k = 256; k; k >>= 1) {
        t = r + k;
        if (t * t <= w)
            r = t;
    }
    return (s16)s1st_atan(v, r << 8);
#else
    return (s16)s1st_atan(v, s1st_sqrtfx(0x10000 - s1st_mulfx(v, v)));
#endif
}

/* a shade from the angle between unit vectors a and b (0x0604661C): (sin(0x8000 - a) + 1.0) / 4 >> 10 (with header byte
 * 1's bit 2 its bit 5 mixed into bit 0); with header byte 0's bit 5 instead the angle's size past 0x4000, >> 8, 0-31 */
ORIG(0x06046660) s32 x006_shade(s32 *a, s32 *b)
{
    s32 v = (s16)x006_asin_dot(a, b), s, r, d;
    s = (s1st_sin((s16)(0x8000 - v)) + 0x10000) >> 2;
    if (HDR[1] & 4)
        r = (s >> 10) ^ ((s >> 5) & 1);
    else
        r = s >> 10;
    if (!(HDR[0] & 32))
        return (s8)r;
    d = v < 0 ? -v : v;
    d = d > 0x3FFF ? d - 0x4000 : 0;
    return (d >> 8) & 31;
}

/* the distance from (x, z) to a point of the 32-unit cell at (cx, cz): corner k (0 its own, 1 x + 32, 2 both, 3 z
 * + 32; -1 the middle) */
ORIG(0x0604670C) s32 x006_cell_dist(s32 x, s32 z, s32 cx, s32 cz, s32 k)
{
    switch ((s16)k) {
    case -1:
        cx += 16;
        cz += 16;
        break;
    case 1:
        cx += 32;
        break;
    case 2:
        cx += 32;
        cz += 32;
        break;
    case 3:
        cz += 32;
        break;
    }
    return s1st_isqrt((cx - x) * (cx - x) + (cz - z) * (cz - z));
}

/* a colour (RGB555) tinted: dr, dg, db added to its components, each held to 0-31 (bit 15 dropped) */
ORIG(0x06046760) void x006_tint(s32 dr, s32 dg, s32 db, u16 *c)
{
    s32 v = *(s16 *)c, r, g, b;
    r = (s16)((v & 31) + (s16)dr);
    g = (s16)(((v >> 5) & 31) + (s16)dg);
    b = (s16)(((v >> 10) & 31) + (s16)db);
    if (r > 31)
        r = 31;
    else if (r < 0)
        r = 0;
    if (g > 31)
        g = 31;
    else if (g < 0)
        g = 0;
    if (b > 31)
        b = 31;
    else if (b < 0)
        b = 0;
    *c = ((b & 31) << 10) | ((g & 31) << 5) | (r & 31);
}

/* a colour (RGB555) scaled: each component times level (16.16), bit 15 kept */
ORIG(0x060467F0) s32 x006_colour_scale(s32 level, s32 rgb)
{
    u32 c = (u16)rgb, r, g, b;
    r = (u32)s1st_mulfx((c & 31) << 16, level) >> 16;
    g = (u32)s1st_mulfx(((c >> 5) & 31) << 16, level) >> 16;
    b = (u32)s1st_mulfx(((c >> 10) & 31) << 16, level) >> 16;
    return (u16)(((b & 31) << 10) | ((g & 31) << 5) | (r & 31) | (c & 0x8000));
}

/* row k of the wave table: byte i (0-11) a sin(i x 15 degrees) (16.16, + 0.5, whole), + b - 1 */
ORIG(0x06046880) void x006_wave_row(s32 k, s32 a, s32 b)
{
    s16 i, ang = 0;
    for (i = 0; i <= 11; i++) {
        WAVE[(s16)k * 12 + i] = WHOLE(s1st_mulfx((s16)a << 16, s1st_sin(ang)) + 0x8000) + (s16)b - 1;
        ang += 0xAAA;
    }
}

/* n bytes copied (source, destination): the count copied */
ORIG(0x06046908) s32 x006_copy(u8 *s, u8 *d, s32 n)
{
    s32 i;
    for (i = 0; i < n; i++)
        *d++ = *s++;
    return i;
}

/* the polygon map's colours, each frame: when streaming (0x060489DC 1) or a map model's light changed (0x060489A9)
 * the placed blocks' cell colours copied from the Gouraud table (else, while streaming, the stream mark set and
 * nothing more); the map models' lights; the pulse stepped (up past 10, down to 0) and the tile shading
 * (0x06046F44); unless its step is 2, the 20 shade colours from the last pulse level, held to each entry's range
 * (0x06048674/0x0604868C over 0x06048680; a negative one none): 0-9 grey (red-tinted with flag 0x158; 4 also to
 * 0x060489E8), 10-19 blue-green from both, and each placed block's cells' corners coloured from their shades
 * (turned with the tile's bits 8-9 under header byte 1's bit 1) */

ORIG(0x06046920) void x006_map_colours(void)
{
    s32 f2 = HDR[1] & 2, st, i, k, m, c, blk, q, src, dst, w, r, g, b, rot;
    s8 lv[10], lv2[10], *sh;
    s16 tmp[4];
    u16 *d;
#if OPT_MAGIC_RANGE_DISPLAY
    u16 shade_rgb[30];                             /* SHADE_RGB: 0-9 move, 10-19 attack, 20-29 the spell ring */
#endif
#if OPT_COLOUR_BLIND_PALETTE
    const u16 *cb;
#endif
    st = (s8)MEM8(0x060489DC);
    if (st != 0 || MEM8(0x060489A9) == 1) {
        if (st != 1 && MEM8(0x060489A9) != 1) {
            MEM8(0x060489DC) = 1;
            return;
        }
        for (i = 0; i <= X006_NLAST; i++) {
            blk = MEMS16(BLOCK_PLACES + i * 10);
            if (blk < 0)
                continue;
            q = s1st_div(blk, 16);
            src = q * 256 + (blk - q * 16) * 4;
            dst = (s16)(i / X006_W) * X006_CROW + (s16)(i % X006_W) * 4;
            for (k = 0; k <= 3; k++)
                s1st_dma_copy(MEM32(CELL_COLOURS) + (dst + k * X006_CCELLROW) * 8, (u32)(GOURAUD + (src + k * 64) * 8), 32);
        }
        MEM8(0x060489DC) = 0;
        MEM8(0x060489A9) = 0;
    }
    x006_map_models();
    if (MEMS16(PULSE) > 10 && !MEMS16(PULSE_DOWN))
        MEM16(PULSE_DOWN) = 1;
    else if (MEMS16(PULSE) <= 0 && MEMS16(PULSE_DOWN) == 1)
        MEM16(PULSE_DOWN) = 0;
    if (!MEMS16(PULSE_DOWN))
        MEM16(PULSE) = MEMS16(PULSE) + 1;
    else
        MEM16(PULSE) = MEMS16(PULSE) - 1;
#if OPT_MAGIC_RANGE_DISPLAY
    /* OPT_MAGIC_RANGE_DISPLAY: while the spell ring is shown and X012 is in memory, X012's x012_ring_shade takes the tile shading's
     * step, x006_shade_tiles' with tile kind 3 (x006_ring_step, magic_range.h) */
    x006_ring_step();
#else
    x006_shade_tiles();
#endif
    if ((s8)MEM8(SHADE_STEP) > 0) {
        MEM16(PULSE_LEVEL) = 0;
        MEM8(SHADE_STEP) = MEM8(SHADE_STEP) - 1;
    }
    if ((s8)MEM8(SHADE_STEP) == 2)
        return;
    for (k = 0; k <= 9; k++) {
        w = MEMS16(PULSE_LEVEL);
        if (w > (s8)MEM8(0x06048674 + k))
            lv[k] = MEM8(0x06048674 + k);
        else if (w >= (s8)MEM8(0x06048680 + k))
            lv[k] = w;
        else
            lv[k] = MEM8(0x06048680 + k);
    }
    for (k = 0; k <= 9; k++) {
        w = MEMS16(PULSE_LEVEL);
        if (w > (s8)MEM8(0x0604868C + k))
            lv2[k] = MEM8(0x0604868C + k);
        else if (w >= (s8)MEM8(0x06048680 + k))
            lv2[k] = w;
        else
            lv2[k] = MEM8(0x06048680 + k);
    }
    MEM16(PULSE_LEVEL) = ((s8 *)WAVE)[MEMS16(PULSE)];
#if OPT_COLOUR_BLIND_PALETTE
    cb = MEM32(CB_STATE) == CB_SHOW ? (const u16 *)CB_RGB : 0;   /* a picked unit's range: CB_RGB's colours (magic_range.h) */
#endif
    for (k = 0; k <= MR_SHADE_LAST; k++) {
        if (k <= 9) {
            if (lv[k] < 0) {
                SHADE_RGB[k] = 0xFFFF;
                continue;
            }
#if OPT_COLOUR_BLIND_PALETTE
            /* OPT_COLOUR_BLIND_PALETTE (23 Nov 2026, the user, playtest P5): a picked unit's range (CB_SHOW) has the move glow in the
             * palette's colour for the level (CB_RGB 0-15, which X007 made: the level is 12 at most here), flag 0x158's red one
             * replaced too; any other range (the turn unit's) the original glow */
            if (cb)
                SHADE_RGB[k] = cb[lv[k]];
            else
#endif
            {
                c = (s16)(lv[k] + 16);
                if (c > 31)
                    c = 31;
                else if (c < 0)
                    c = 0;
                if (x002_flag(0x158))
                    SHADE_RGB[k] = (((c >> 1) & 31) << 10) | (((c >> 1) & 31) << 5) | (c & 31);
                else
                    SHADE_RGB[k] = ((c & 31) << 10) | ((c & 31) << 5) | (c & 31);
            }
            if (k == 4)
                MEM16(0x060489E8) = SHADE_RGB[4];
#if OPT_MAGIC_RANGE_DISPLAY
        } else if (k >= 20) {
            /* OPT_MAGIC_RANGE_DISPLAY: the spell ring's glow, pulsing and fading as the attack glow does (its second level, held to 15):
             * MR_RGB's colour for that level (x012_ring_colours) */
            w = lv2[k - 20];
            SHADE_RGB[k] = w < 0 ? 0xFFFF : MEM16(MR_RGB + (w > 15 ? 15 : w) * 2);
#endif
        } else {
            if (lv2[k - 10] < 0) {
                SHADE_RGB[k] = 0xFFFF;
                continue;
            }
#if OPT_COLOUR_BLIND_PALETTE
            /* OPT_COLOUR_BLIND_PALETTE: a picked unit's range (CB_SHOW) has the attack glow in the palette's colour for the second level
             * (CB_RGB 16-32: 0-16, the level 16 at most here, its colour level 15's); any other range the original glow */
            if (cb) {
                SHADE_RGB[k] = cb[16 + lv2[k - 10]];
                continue;
            }
#endif
            r = (s16)(lv[k - 10] + 16);
            if (r > 31)
                r = 31;
            else if (r < 0)
                r = 0;
            r = (s16)(r - 8);
            b = (s16)(lv2[k - 10] + 16);
            if (b > 31)
                b = 31;
            else if (b < 0)
                b = 0;
            g = b - 2;
            SHADE_RGB[k] = ((b & 31) << 10) | ((g & 31) << 5) | (r & 31);
        }
    }
    for (i = 0; i <= X006_NLAST; i++) {
        blk = MEMS16(BLOCK_PLACES + i * 10);
        if (blk < 0)
            continue;
        q = s1st_div(blk, 16);
        sh = CORNER_SHADES + (q * 256 + (blk - q * 16) * 4) * 4;
        d = (u16 *)(MEM32(CELL_COLOURS) + ((s16)(i / X006_W) * X006_CROW + (s16)(i % X006_W) * 4) * 8);
        for (k = 0; k <= 3; k++) {
            for (m = 0; m <= 3; m++) {
                rot = (GRID[(s16)(blk * 16) + (s16)(k * 4) + m] >> 8) & 3;
                for (c = 0; c <= 3; c++)
                    tmp[c] = SHADE_RGB[*sh++];
                if (!rot || !f2) {
                    for (c = 0; c <= 3; c++, d++)
                        if ((u16)tmp[c] != 0xFFFF)
                            *d = tmp[c];
                } else {
                    for (c = 0; c <= 3; c++)
                        if ((u16)tmp[c] != 0xFFFF)
                            d[(c - (rot - 4)) & 3] = tmp[c];
                    d += 4;
                }
            }
            sh += 240;
            d += X006_CROW - 16;
        }
    }
}

/* the four corners of grid square (x, z) (65 points a row): its point, the next, the one below the next, the one
 * below */
ORIG(0x06046E14) void x006_quad(s32 x, s32 z, s16 *q)
{
    s32 v = (s16)x + (s16)z * 65;
    q[0] = v;
    q[1] = v + 1;
    q[2] = q[0] + 66;
    q[3] = q[0] + 65;
}

/* with header byte 0's bit 1 and unless 0x060FFC13: 8K copied from *0x060489CC to *0x06048964 */
ORIG(0x06046E40) void x006_46E40(void)
{
    if (!MEM8(0x060FFC13) && (HDR[0] & 2))
        s1st_dma_copy(MEM32(0x060489CC), MEM32(0x06048964), X006_COLOUR_BYTES);
}

/* the streaming set up: its status bytes cleared, the windows at 800 (none), 10 frames' count, its buffers
 * (0x060B9000, 0x002C0000, 0x002C8000, 0x002C9100, 0x002CA200), the colour copy task (0x06046E40, priority 10), the
 * visible blocks built (0x0604716C) and the wave table's row 0 (8, 8) */
ORIG(0x06046E84) void x006_stream_init(void)
{
    MEM8(0x0604898C) = 2;
    MEM8(0x060489DC) = 0;
    MEM8(0x060489B0) = 0;
    MEM8(REFRESH) = 0;
    MEM8(0x060489A9) = 0;
    MEM16(STREAM_BX) = 800;
    MEM16(STREAM_BZ) = 800;
    MEM8(0x060489A8) = 10;
    MEM32(0x060489E4) = 0x060B9000;
#if OPT_MAGIC_RANGE_DISPLAY
    MEM32(MR_STATE) = 0;                           /* OPT_MAGIC_RANGE_DISPLAY: no spell ring on a new map */
    MEM32(MR_MASKS) = 0;
    MEM32(MR_MASKS + 4) = 0;
#endif
#if OPT_COLOUR_BLIND_PALETTE
    MEM32(CB_STATE) = 0;                           /* OPT_COLOUR_BLIND_PALETTE: no picked unit's range on a new map */
#endif
    MEM32(0x06048998) = 0x002C0000;
    MEM32(0x060489A0) = 0x002C8000;
    MEM32(0x060489D8) = 0x002C9100;
    MEM32(0x06048970) = 0x002CA200;
    s1st_task_add(0x06046E40, 10);
    x006_gouraud_build();
    x006_wave_row(0, 8, 8);
}

#if OPT_FIX_SLOWDOWN
/* OPT_FIX_SLOWDOWN: the tile shading with the same bytes written (the shades' and the counts' tables are at the word aligned addresses
 * x006_init sets, 0x002CA200 and 0x002C9100). Step 1: each tile's four corner shades are read and written as one word and its four
 * counts held as another, the compare of each lane a carry, in registers only (measured: a store, a stack spill included, costs 7 to 16
 * cycles in the profile core and the next read waits for it). Step 2: the corner shades cleared by words; each grid point's count (the
 * tiles about it of kind 1 or 2, 10 more with a 2 among them, as the original reads the kinds, 64 x 64 with the byte after each row and the
 * row below the last) made from each row's pair sums, a tile's class worked out once a row; no byte of the counts is written twice
 * (the original clears the table and then counts into it). Same bytes at the end of each call; funcdiff, 972 random runs a step */
static inline u32 x006_kind_class(u32 v)          /* 1 for kind 1, 0x11 for kind 2 (the high nibble: a 2 is among them), else 0 */
{
    u32 t = (u8)(v - 1);
    return t <= 1 ? 1 + (t << 4) : 0;
}

/* the pair sums of a row of tile kinds k (flat, so x = 63's right neighbour is the next row's first, as the original reads it):
 * hs[x] = class(x) + class(x + 1), without class(0) for x = 0; hs[64] = 0 */
static inline __attribute__((always_inline)) void x006_kind_pairs(const u8 *k, u8 *hs)
{
    u32 prev = x006_kind_class(k[1]), cur;
    s32 x;
    hs[0] = prev;
    for (x = 1; x < 64; x++) {
        cur = x006_kind_class(k[x + 1]);
        hs[x] = prev + cur;
        prev = cur;
    }
    hs[64] = 0;
}

#define SHADE_COUNT(x) ({ u32 s_ = hsB[x] + (hsA[x] & zm); (s_ & 15) + ((s_ & 0xF0) ? 10 : 0); })

static inline __attribute__((always_inline)) s32 x006_shade_tiles_fast(s32 st)
{
    s32 z, x, i, n;
    u32 *p = (u32 *)CORNER_SHADES, *w;
    u8 *cc = (u8 *)CORNER_COUNTS + 66, bufs[2][68], *hsA = bufs[0], *hsB = bufs[1], *t, *dp;
    const u8 *k = TILE_KINDS;
    if (st == 1) {
        const u8 *c = (const u8 *)CORNER_COUNTS, *a = k;
        /* each tile's four corner shades are the lanes of one word and its four counts those of another (c[0], c[1], c[66], c[65],
         * the high byte first; the next tile's from this one's and two new bytes). A lane is set to 5 (kind 0xFF, count above 0) or -10
         * (any kind but 2, count above 10) and then the count added, as the original does it lane by lane: the compare is a carry out of
         * the low seven bits plus 127 or 117 with the sign bit clear, the add leaves no carry between lanes */
        for (z = 0; z <= 63; z++, c++) {
            u32 C = ((u32)c[0] << 16) | ((u32)c[65] << 8);
            for (x = 64; x > 0; x--, a++, c++, p++) {
                u32 kind = *a, K = 0, V = 0, m, M, S;
                C = ((C & 0x00FF0000) << 8) | ((u32)c[1] << 16) | ((u32)c[66] << 8) | ((C >> 8) & 0xFF);
                if (kind == 0xFF) {
                    K = 0x7F7F7F7F;
                    V = 0x05050505;
                } else if (kind != 2) {
                    K = 0x75757575;
                    V = 0xF6F6F6F6;
                }
                m = ((((C & 0x7F7F7F7F) + K) & ~C) & 0x80808080) >> 7;
                M = (m << 8) - m;
                S = *p;
                S ^= (S ^ V) & M;
                *p = ((S & 0x7F7F7F7F) + (C & 0x7F7F7F7F)) ^ ((S ^ C) & 0x80808080);
            }
        }
        return 1;
    }
    if (st != 2)
        return 1;
    for (i = 0; i <= 0xFFF; i += 8, p += 8) {
        p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0;
        p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0;
    }
    w = (u32 *)CORNER_COUNTS;
    for (i = 0; i < 16; i++)
        w[i] = 0;
    cc[-2] = 0;
    cc[-1] = 0;
    for (z = -1; z <= 63; z++) {
        u32 zm = z ? 0xFF : 0;
        x006_kind_pairs(k + (z + 1) * 64, hsB);
        if (z >= 0) {
            n = z < 63 ? 65 : 64;
            dp = cc;
            for (x = 0; x < n; x++)
                *dp++ = SHADE_COUNT(x);
            cc += 65;
        }
        t = hsA;
        hsA = hsB;
        hsB = t;
    }
    return 1;
}
#endif

/* the tile shading, a step a call (0x0604898C): step 2 clears the corner shades and counts at each grid point the
 * tiles about it of kind 1 or 2, 10 more with a 2 among them; step 1 gives each tile's corners those counts, first
 * set to 5 (a tile of kind 0xFF, a count above 0) or -10 (kinds but 2, a count above 10) */
ORIG(0x06046F44) void x006_shade_tiles(void)
{
    s32 st = (s8)MEM8(SHADE_STEP), i, x, z;
    u8 *a, v, two;
    s8 *c, *d;
    u32 *p;
#if OPT_FIX_SLOWDOWN
    if (x006_shade_tiles_fast(st)) return;
#endif
    if (st == 1) {
        d = CORNER_SHADES;
        c = CORNER_COUNTS;
        a = TILE_KINDS;
        for (z = 0; z <= 63; z++, c++)
            for (x = 0; x <= 63; x++, a++, c++, d += 4) {
                if (*a == 0xFF) {
                    if (c[0] > 0)
                        d[0] = 5;
                    if (c[1] > 0)
                        d[1] = 5;
                    if (c[66] > 0)
                        d[2] = 5;
                    if (c[65] > 0)
                        d[3] = 5;
                } else if (*a != 2) {
                    if (c[0] > 10)
                        d[0] = -10;
                    if (c[1] > 10)
                        d[1] = -10;
                    if (c[66] > 10)
                        d[2] = -10;
                    if (c[65] > 10)
                        d[3] = -10;
                }
                d[0] += c[0];
                d[1] += c[1];
                d[2] += c[66];
                d[3] += c[65];
            }
    } else if (st == 2) {
        p = (u32 *)CORNER_SHADES;
        for (i = 0; i <= 0xFFF; i++)
            p[i] = 0;
        c = CORNER_COUNTS;
        for (i = 0; i <= 0x1080; i++)
            c[i] = 0;
        c = CORNER_COUNTS + 66;
        a = TILE_KINDS;
        for (z = 0; z <= 64; z++) {
            if (z > 63) {
                c++;
                continue;
            }
            for (x = 0; x <= 64; x++, c++) {
                if (x > 63)
                    continue;
                two = 0;
                v = *a++;
                if ((u8)(v - 1) <= 1 && x != 0 && z != 0) {
                    (*c)++;
                    if (v == 2)
                        two = 1;
                }
                v = *a;
                a += 63;
                if ((u8)(v - 1) <= 1 && x != 64 && z != 0) {
                    (*c)++;
                    if (v == 2)
                        two++;
                }
                v = *a++;
                if ((u8)(v - 1) <= 1 && x != 0 && z != 64) {
                    (*c)++;
                    if (v == 2)
                        two++;
                }
                v = *a;
                a -= 64;
                if ((u8)(v - 1) <= 1 && x != 64 && z != 64) {
                    (*c)++;
                    if (v == 2)
                        two++;
                }
                if (two)
                    *c += 10;
            }
        }
    }
}

/* export 11: the map's Gouraud colours: the light's direction from its angles (+0x22 about y, +0x20 about x) into
 * 0x060489C0, then each of the 64 x 64 cells' corners shaded (0x06046660: the light against the corner's point; each
 * grid point once) through the light table, turned with the tile's bits 8-9 (header byte 1's bit 1) */
#if OPT_COMBAT_FAST_LOAD
/* OPT_COMBAT_FAST_LOAD (the map's init after a combat, Work/runs/agents/2026-12-02_cexit_brief.md): the same table, cache and light
 * bytes written, the same shade calls in the same order. The original takes all four corners of every cell (x006_cell_corners: 4,096
 * calls, 12 words each, 2.7 V-blanks of the exit's 28), tests four cache bytes against -1 and uses a corner's point only when its byte
 * is still -1: a grid point's shade comes from the first cell in row order that reaches it. That cell is known from the position:
 * cell (0, 0) reaches all four of its corners first, a cell of row 0 its corners 1 and 2, a cell of column 0 its corners 2 and 3, any
 * other its corner 2 alone (corner 0 = the cell's point, 1 the next, 2 the one below the next, 3 the one below). So pass 1 walks the
 * cells in order and shades just those points, from those corners; pass 2 writes each cell's four colours (the rotation by the tile's
 * bits 8-9 puts each at its place at once, no temporary copy). Every cache byte is written by pass 1 (the 65 x 65 points are all reached),
 * so the -1 fill of the original is not needed for the same final bytes (a shade is never -1: 0-33) */
ORIG(0x0604716C) void x006_gouraud_build(void)
{
    s32 pts[3], i, x, z, k, j, rot, w, m, bit, hb = HDR[1] & 2;
    s8 *cache = SHADE_CACHE;
    u16 *c, *idx, *g = GRID;
    u8 *bp, *mdl;
    s16 *p;
    s1st_15676();
    s1st_09ADC(MEMS16(LIGHT + 0x22));
    s1st_09A64(MEMS16(LIGHT + 0x20));
    s1st_09BCC(0, 0, 0x10000, (s32 *)LIGHT_DIR);
    s1st_15650();
    bp = (u8 *)MEM32(0x0604899C);
    mdl = (u8 *)MEM32(BLOCK_MODELS + 8);
    for (z = 0; z <= 63; z++)
        for (x = 0; x <= 63; x++) {
            m = z ? (x ? 4 : 12) : (x ? 6 : 15);
            idx = (u16 *)(mdl + ((x & 3) + (z & 3) * 4) * 20 + 12);
            for (k = 0, bit = 1; k < 4; k++, bit <<= 1) {
                if (!(m & bit))
                    continue;
                p = (s16 *)(bp + ((z >> 2) * 16 + (x >> 2)) * 150 + idx[k] * 6);
                for (j = 0; j < 3; j++) {
                    w = p[j];
                    pts[j] = (w & 1) ? (w | 0xFFFF0000) : w;
                }
                cache[z * 65 + x + (k >> 1) * 65 + ((k ^ (k >> 1)) & 1)] = x006_shade((s32 *)LIGHT_DIR, pts);
            }
        }
    for (z = 0; z <= 63; z++)
        for (x = 0; x <= 63; x++) {
            i = z * 65 + x;
            c = (u16 *)(GOURAUD + (z * 64 + x) * 8);
            rot = hb ? (g[(z & 3) * 4 + ((z >> 2) * 16 + (x >> 2)) * 16 + (x & 3)] >> 8) & 3 : 0;
            c[(0 - rot) & 3] = LIGHT_TAB[cache[i]];
            c[(1 - rot) & 3] = LIGHT_TAB[cache[i + 1]];
            c[(2 - rot) & 3] = LIGHT_TAB[cache[i + 66]];
            c[(3 - rot) & 3] = LIGHT_TAB[cache[i + 65]];
        }
}
#else
ORIG(0x0604716C) void x006_gouraud_build(void)
{
    s32 pts[12], i, x, z, k, cell, blk, rot;
    s8 sh[4];
    s16 q[4];
    u16 tmp[4], *c;
    s1st_15676();
    s1st_09ADC(MEMS16(LIGHT + 0x22));
    s1st_09A64(MEMS16(LIGHT + 0x20));
    s1st_09BCC(0, 0, 0x10000, (s32 *)LIGHT_DIR);
    s1st_15650();
    for (i = 0; i <= 0x1080; i++)
        SHADE_CACHE[i] = -1;
    for (z = 0; z <= 63; z++)
        for (x = 0; x <= 63; x++) {
            x006_cell_corners(x, z, pts);
            cell = (s16)(z * 64 + x);
            x006_quad(x, z, q);
            for (k = 0; k < 4; k++) {
                sh[k] = SHADE_CACHE[q[k]];
                if (sh[k] == -1) {
                    sh[k] = x006_shade((s32 *)LIGHT_DIR, pts + 3 * k);
                    SHADE_CACHE[q[k]] = sh[k];
                }
            }
            c = (u16 *)(GOURAUD + cell * 8);
            for (k = 0; k < 4; k++)
                c[k] = LIGHT_TAB[sh[k]];
            blk = (s16)((s16)(z / 4) * 16 + x / 4);
            rot = (GRID[(s16)(z % 4) * 4 + blk * 16 + (s16)(x % 4)] >> 8) & 3;
            if ((HDR[1] & 2) && rot) {
                for (k = 0; k < 4; k++)
                    tmp[k] = c[k];
                for (k = 0; k < 4; k++)
                    c[(k - rot) & 3] = tmp[k];
            }
        }
}
#endif

/* the places of the block window's tables: the Saturn's bss (the six pointers below are set to them), the PC's PC_SZ_X006_* (sized for the
 * whole 16 x 16 map; the window is pc_view_blocks blocks across, 8 = the Saturn's look; docs/PC_SIZES.md P3) */
#ifdef PLATFORM_PC
#define X006_T_COLOURS      PC_SZ_X006_COLOURS
#define X006_T_PLACES       PC_SZ_X006_PLACES
#define X006_T_MODELS       PC_SZ_X006_MODELS
#define X006_T_POINTS       PC_SZ_X006_POINTS
#define X006_T_POLYS        PC_SZ_X006_POLYS
#define X006_T_POLYS_SHARED PC_SZ_X006_POLYS        /* the one shared set of 16: the head of the same table */
#define X006_T_ATTRS        PC_SZ_X006_ATTRS
#else
#define X006_T_COLOURS      0x06048D00
#define X006_T_PLACES       0x0604AD00
#define X006_T_MODELS       0x0604AF80
#define X006_T_POINTS       0x0604B480
#define X006_T_POLYS        0x060AB000
#define X006_T_POLYS_SHARED 0x0604FF80
#define X006_T_ATTRS        0x060500C0
#endif

/* the polygon map's tables placed (cell colours 0x06048D00, block places, models, points; the polygons at 0x060AB000,
 * a set a block, with header byte 1's bit 1, else one set at 0x0604FF80; attributes, the wave table, 0x06048974) and
 * the blocks' models laid out: block 0's 5 x 5 points (32 units apart from -64; the loop runs 6 x 6, the extra ones
 * overwritten) copied to all 64, its 16 polygons (normal up; or 0x06048528 (0)), the 16 attributes from the
 * template at 0x0604869C (texture 0xFF) copied to all; each model 25 points and 16 polygons; then the textures
 * from *0x060489CC (0x060476DC) */
ORIG(0x06047448) void x006_blocks_init(void)
{
    s32 a, b, i, k;
    u8 *p, *e;
    MEM32(CELL_COLOURS) = X006_T_COLOURS;
    MEM32(0x06048960) = X006_T_PLACES;
    MEM32(0x060489B8) = X006_T_MODELS;
    MEM32(0x060489A4) = X006_T_POINTS;
    if (HDR[1] & 2)
        MEM32(0x060489E0) = X006_T_POLYS;
    else
        MEM32(0x060489E0) = X006_T_POLYS_SHARED;
    MEM32(0x060489B4) = X006_T_ATTRS;
    MEM32(0x060489D0) = 0x060530C0;
    MEM32(0x06048974) = 0x06053120;
    for (a = 0; a <= 5; a++)
        for (b = 0; b <= 5; b++) {
            p = BLOCK_POINTS + (a * 5 + b) * 12;
            MEM32(p) = 0xFFC00000 + b * 0x200000;
            MEM32(p + 4) = 0;
            MEM32(p + 8) = 0xFFC00000 + a * 0x200000;
        }
    for (i = 1; i <= X006_NLAST; i++)
        s1st_16ED4(BLOCK_POINTS, (u32)(BLOCK_POINTS + i * 300), 300);
    if (HDR[1] & 2)
        x006_block_polys(0);
    else
        for (a = 0; a <= 3; a++)
            for (b = 0; b <= 3; b++) {
                e = BLOCK_POLYS + (a * 4 + b) * 20;
                MEM16(e + 12) = a * 5 + b;
                MEM16(e + 14) = a * 5 + b + 1;
                MEM16(e + 16) = a * 5 + 5 + b + 1;
                MEM16(e + 18) = a * 5 + 5 + b;
                MEM32(e) = 0;
                MEM32(e + 4) = 0xFFFF0000;
                MEM32(e + 8) = 0;
            }
    for (k = 0; k <= 15; k++) {
        e = CELL_ATTRS + k * 12;
        e[0] = MEM8(0x0604869C);
        e[1] = MEM8(0x0604869D);
        MEM16(e + 2) = 0xFF;
        MEM16(e + 4) = MEM16(0x060486A0);
        MEM16(e + 6) = MEM16(0x060486A2);
        MEM16(e + 10) = MEM16(0x060486A6);
    }
    for (i = 1; i <= X006_NLAST; i++)
        s1st_16ED4(CELL_ATTRS, (u32)(CELL_ATTRS + i * 192), 192);
    for (i = 0; i <= X006_NLAST; i++) {
        p = BLOCK_MODELS + i * 20;
        MEM32(p) = (u32)(BLOCK_POINTS + i * 300);
        MEM32(p + 4) = 25;
        MEM32(p + 8) = (HDR[1] & 2) ? (u32)(BLOCK_POLYS + i * 320) : (u32)BLOCK_POLYS;
        MEM32(p + 12) = 16;
        MEM32(p + 16) = (u32)(CELL_ATTRS + i * 192);
    }
    x006_cell_textures(MEM32(0x060489CC));
}

/* the 1,024 polygon attributes at *0x060489B4 (12 bytes each; 8 x 8 blocks of 4 x 4 cells) given their textures
 * (+8, VDP1 addresses in 8-byte units) from a 32 x 32 atlas at VDP1 address a */
ORIG(0x060476DC) void x006_cell_textures(u32 a)
{
    u8 *e = (u8 *)MEM32(0x060489B4);
    u16 base = (s32)(a + 0xDA400000) / 8, t;
    s32 i, j, r, c;
    for (i = 0; i <= X006_W - 1; i++) {
        for (j = 0; j <= X006_W - 1; j++) {
            t = 0;
            for (r = 0; r <= 3; r++) {
                for (c = 0; c <= 3; c++) {
                    MEM16(e + 8) = base + t;
                    e += 12;
                    t++;
                }
                t += X006_ATLAS_PAD;
            }
            base += 4;
        }
        base += X006_ATLAS_BLOCKROW;
    }
}

/* the view window (8 x 8 blocks, export 12's) put about the point 704 units from (x, z) along 0x06048740's
 * direction */
/* OPT_WIDESCREEN_3D: 768 units ahead, not 704: the wider view's far corners pass the window's edges more often
 * (ENGINE_NOTES "Widescreen B": on the S3 story's battle maps half as much undrawn ground, the near edge still covered) */
#define VIEW_AHEAD          (WIDE_3D_ON ? 0x300 : 0x2C0)
ORIG(0x0604775C) void x006_view_window(s32 x, s32 z)
{
#if OPT_FIRST_PERSON || OPT_FIRST_PERSON_VIEW
    /* OPT_FIRST_PERSON: in first person (camera mode 3) the window 448 units ahead, so the ground at the eye's feet is in it;
     * OPT_FIRST_PERSON_VIEW: the same while the field's first person is in force (FPV_ACTIVE) */
#if OPT_FIRST_PERSON_VIEW
    s32 k = ((u8 *)MEM32(0x0602A054))[0x11E] == 3 || MEM8(FPV_ACTIVE) ? 0x1C0 : VIEW_AHEAD;
#else
    s32 k = ((u8 *)MEM32(0x0602A054))[0x11E] == 3 ? 0x1C0 : VIEW_AHEAD;
#endif
    MEM16(VIEW_BX) = ((s16)x + WHOLE(MEM32(0x06048740) * k)) / 128 - X006_HALF;
    MEM16(VIEW_BZ) = ((s16)z + WHOLE(MEM32(0x06048748) * k)) / 128 - X006_HALF;
#else
    MEM16(VIEW_BX) = ((s16)x + WHOLE(MEM32(0x06048740) * VIEW_AHEAD)) / 128 - X006_HALF;
    MEM16(VIEW_BZ) = ((s16)z + WHOLE(MEM32(0x06048748) * VIEW_AHEAD)) / 128 - X006_HALF;
#endif
#ifdef PLATFORM_PC
    /* (W0 A, the PC's widescreen) a window of 16 blocks or more on a wide picture is put on the map (its first block 0, 0): the
     * map is at most 16 x 16 blocks (x006_block_places), so the whole map counts and the wider view's sides, behind the point
     * the window is put about, are never left out (SF3PC's P29 option C, widescreen_places.md item 4). At 4:3 (pad 0) the
     * window is put as above, today's picture */
    if (WIDE_PAD > 0 && X006_W >= 16) {
        MEM16(VIEW_BX) = 0;
        MEM16(VIEW_BZ) = 0;
    }
#endif
}


/* the view window's 64 blocks placed (-1 for those off the 16 x 16 map): their 25 points' heights (y = -2 x the
 * height map's byte), each one's block, middle (x 128 + 64, z the same), mean height (through the SH-2 divider) and
 * twice its height range (lowest from 0; a point making a new lowest isn't tried as the highest) */
ORIG(0x060477D0) void x006_block_places(void)
{
    s32 x0 = MEMS16(VIEW_BX), z0 = MEMS16(VIEW_BZ), i, r, c, j, k, bx, bz, blk, lo, hi, y, sum;
    u8 *h, *pl;
    for (i = 0; i <= X006_NLAST; i++)
        MEM16(BLOCK_PLACES + i * 10) = 0xFFFF;
    for (r = 0; r <= X006_W - 1; r++) {
        bz = z0 + r;
        for (c = 0; c <= X006_W - 1; c++) {
            k = (s16)(r * X006_W + c);
            bx = x0 + c;
            if (bx < 0 || bz < 0 || bx >= 16 || bz >= 16)
                continue;
            blk = (s16)(bz * 16 + bx);
            h = HEIGHTS + blk * 25;
#if OPT_FIX_SLOWDOWN
            {
                /* OPT_FIX_SLOWDOWN: the points' heights written and their range and sum taken in one pass (the height read back is that
                 * word's whole part, -2 x the byte, as the second pass of the original read it) */
                u8 *bp = BLOCK_POINTS + k * 300 + 4;
                lo = 0;
                hi = -30000;
                sum = 0;
                for (j = 0; j <= 24; j++, bp += 12) {
                    MEM32(bp) = -(h[j] << 17);
                    y = -(h[j] << 1);
                    if (y < lo)
                        lo = y;
                    else if (y > hi)
                        hi = y;
                    sum = (s16)(y + sum);
                }
            }
#else
            for (j = 0; j <= 24; j++)
                MEM32(BLOCK_POINTS + (k * 25 + j) * 12 + 4) = -(h[j] << 17);
            lo = 0;
            hi = -30000;
            sum = 0;
            for (j = 0; j <= 24; j++) {
                y = WHOLE(MEM32(BLOCK_POINTS + (k * 25 + j) * 12 + 4));
                if (y < lo)
                    lo = y;
                else if (y > hi)
                    hi = y;
                sum = (s16)(y + sum);
            }
#endif
            MEM32(0xFFFFFF00) = 25;
            MEM32(0xFFFFFF04) = sum;
            pl = BLOCK_PLACES + k * 10;
            MEM16(pl) = blk;
            MEM16(pl + 2) = bx * 128 + 64;
            MEM16(pl + 6) = bz * 128 + 64;
            MEM16(pl + 4) = MEM32(0xFFFFFF14);
            MEM16(pl + 8) = (s16)(hi - lo < 0 ? lo - hi : hi - lo) * 2;
        }
    }
}

/* the view's blocks after the window moved: placed (0x060477D0), then each placed block's 16 cells' attributes from
 * their tile words (texture the low byte) and tile kinds: atrb 0x142C (0x142E in refresh mode 1 for kinds but 1 and
 * 2); no texture (0xFF): kinds 1 and 2 shaded unless flag 0x116 (kind 1 dir 5, atrb | 0x1C0; 2 dir 4, | 0xC0; sort
 * 66, colour 0xBDEF), the rest hidden (sort 127, colour 0x7FFF); a texture: dir 34, sort 70, the flips (bits 12, 13);
 * bit 15 hides (sort 127). A block whose cells all hide loses its place. With header byte 1's bit 1 the polygons
 * turned after (0x06048528 (1)) */
ORIG(0x0604796C) void x006_view_attrs(void)
{
    s32 mode, i, k, blk, first, c, n, lo, hi, kind, off;
    u16 *t;
    u8 *a;
    x006_block_places();
    mode = (s8)MEM8(REFRESH);
    for (i = 0, off = 0; i <= X006_NLAST; i++, off += 10) {
        blk = MEMS16(BLOCK_PLACES + off);
        if (blk < 0)
            continue;
        first = (blk >> 4 << 8) + (s16)(blk - (blk >> 4) * 16) * 4;
        t = (u16 *)((u8 *)GRID + blk * 32);
        n = 16;
        for (k = 0; k <= 15; k++, t++) {
            lo = (u8)*t;
            hi = (u8)(*t >> 8);
            c = i * 16 + k;
            kind = TILE_KINDS[first + (k >> 2) * 64 + (k & 3)];
#if OPT_MAGIC_RANGE_DISPLAY
            /* OPT_MAGIC_RANGE_DISPLAY: a spell ring tile (kind 3) is in range, drawn as an attack reach tile (kind 2) */
            kind = MR_MERGE(kind, first + (k >> 2) * 64 + (k & 3));
#endif
            a = CELL_ATTRS + c * 12;
            if (mode == 1 && (u8)(kind - 1) > MR_RANGE_KINDS - 1)
                MEM16(a + 4) = 0x142E;
            else
                MEM16(a + 4) = 0x142C;
            if (lo == 0xFF) {
                if ((u8)(kind - 1) > MR_RANGE_KINDS - 1 || x002_flag(0x116) == 1) {
                    n = (s16)(n - 1);
                    a[1] = 127;
                    MEM16(a + 6) = 0x7FFF;
                } else {
                    if (kind == 1) {
                        MEM16(a + 10) = 5;
                        MEM16(a + 4) |= 0x1C0;
                    } else {
                        MEM16(a + 10) = 4;
                        MEM16(a + 4) |= 0xC0;
                    }
                    a[1] = 66;
                    MEM16(a + 6) = 0xBDEF;
                }
            } else {
                MEM16(a + 10) = 34;
                a[1] = 70;
                if (hi & 16) {
                    if (hi & 1)
                        MEM16(a + 10) &= 0xFFDF;
                    else
                        MEM16(a + 10) |= 16;
                }
                if (hi & 32) {
                    if (hi & 1)
                        MEM16(a + 10) |= 16;
                    else
                        MEM16(a + 10) &= 0xFFDF;
                }
            }
            MEM16(a + 2) = lo;
            if (hi & 0x80)
                a[1] = 127;
        }
        if (!n)
            MEM16(BLOCK_PLACES + off) = 0xFFFF;
    }
    if (HDR[1] & 2)
        x006_block_polys(1);
}

/* hook 1's default, each frame: the polygon map's blocks drawn (with flag 0x111 the visible blocks built again
 * first, 0x0604716C): each of the 64 with a place, if on the screen (its radius, at least 180), its model at (x, 0,
 * z), unscaled and unturned */
ORIG(0x06047C5C) void x006_blocks_draw(void)
{
    s32 pos[3], scale[3], i, r, w;
    s16 rot[3];
    u8 *b;
    if (x002_flag(0x111) == 1)
        x006_gouraud_build();
    scale[0] = 0x10000;
    scale[1] = 0x10000;
    scale[2] = 0x10000;
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    for (i = 0; i <= X006_NLAST; i++) {
        b = BLOCK_PLACES + i * 10;
        if (MEMS16(b) < 0)
            continue;
        r = 0xB40000;
        w = MEMS16(b + 8);
        if (w > 180)
            r = w << 16;
        pos[0] = MEMS16(b + 2) << 16;
        pos[1] = MEMS16(b + 4) << 16;
        pos[2] = MEMS16(b + 6) << 16;
        if (s1st_C91C(pos, r) < 0)
            continue;
        pos[1] = 0;
        x006_model_draw((u32)(BLOCK_MODELS + i * 20), pos, scale, rot);
    }
}

#if OPT_CHANGING_WEATHER
/* option CHANGING_WEATHER (weather.h), a helper (not an original function: HELPER, 0x06047B60 in the dead tail of the slot of
 * 0x0604796C, whose C ends at 0x06047B54), called by x006_map_init for each of the three channels (0 red, 1 green, 2 blue): what the
 * weather adds to the 32 light-ramp colours of a BATTLE map (game state +0x18, the battle id, is 0 in a room), on top of the
 * header's own tint (the Gouraud ramp the map's polygons are shaded by: 16 neutral, less darker): rain -3 -2 -1, storm -6 -5 -3, snow +2 +2 +3;
 * 0 in clear weather and on an indoor battle (WX_NOW 4-7) */
HELPER(0x06047B60)
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))
ORIG(0x06047B60) s32 x006_wx(s32 ch)
{
    s32 w = WX_NOW;
    if (!MEM16(MEM32(0x0602A054) + 0x18))
        return 0;
    if (w == WX_RAIN)
        return ch == 0 ? -3 : ch == 1 ? -2 : -1;
    if (w == WX_STORM)
        return ch == 0 ? -6 : ch == 1 ? -5 : -3;
    if (w == WX_SNOW)
        return ch == 2 ? 3 : 2;
    return 0;
}
#endif

#if OPT_FIRST_PERSON
/* OPT_FIRST_PERSON, each frame from x003_fp_sky: out of first person (camera mode GS +0x11E not 3) -1; else the battle's kind (x003_fp_kind, by battle id GS +0x18), and for an indoor battle (1) the floor's blocks drawn
 * again flattened (scale y 0: their polygons are two-sided, flag 1 in their attributes, so seen from below too, and coloured by
 * their own Gouraud tables) 80 units above the eye; only those within 768 units ahead of it (along the look direction
 * 0x06048740, none more than 128 behind): all 64 would take SGL's 1,500-polygon budget (GBR+136) from the models drawn after them */
HELPER(0x06047330)
ORIG(0x06047330) s32 x006_fp_ceiling(u8 *gs)
{
    s32 pos[3], scale[3], i, dx, dz, d;
    s16 rot[3];
    u8 *b;
    if (gs[0x11E] != 3)
        return -1;
    i = x003_fp_kind(MEMS16(gs + 24));
    if (i != 1)
        return i;
    scale[0] = 0x10000;
    scale[1] = 0;
    scale[2] = 0x10000;
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    pos[1] = MEMS32(CAMERA_POS + 4) - 0x500000;
    for (i = 0; i <= X006_NLAST; i++) {
        b = BLOCK_PLACES + i * 10;
        dx = MEMS16(b + 2) - (MEMS32(CAMERA_POS) >> 16);
        dz = MEMS16(b + 6) - (MEMS32(CAMERA_POS + 8) >> 16);
        d = (dx * MEMS32(0x06048740) + dz * MEMS32(0x06048748)) >> 16;
        if (MEMS16(b) < 0 || d < -128 || d > 768)
            continue;
        pos[0] = MEMS16(b + 2) << 16;
        pos[2] = MEMS16(b + 6) << 16;
        x006_model_draw((u32)(BLOCK_MODELS + i * 20), pos, scale, rot);
    }
    return 1;
}

#endif

/* the 150 one-quad models set up (0x002BC000 on): all free, each a 32-unit square's four points, its polygon (normal
 * up, points 0 1 3 2) and the attribute (flag 1, sort 70, mode 0x142C, dir 2), copied from the first */
ORIG(0x06047D38) void x006_quads_init(void)
{
    u16 attr[6];
    s32 i, a, b;
    u8 *p;
    ((u8 *)attr)[0] = 1;
    ((u8 *)attr)[1] = 70;
    attr[1] = 0;
    attr[2] = 0x142C;
    attr[3] = 0;
    attr[4] = 0;
    attr[5] = 2;
    MEM32(0x06048980) = 0x002BFA98;
    MEM32(0x06048978) = 0x002BC000;
    MEM32(0x06048990) = 0x002BDC20;
    MEM32(0x06048968) = 0x002BE7D8;
    MEM32(0x06048988) = 0x002BEEE0;
    for (i = 0; i <= 149; i++)
        MEM16(QUAD_FREE + i * 8) = 0xFFFF;
    for (a = 0; a <= 1; a++)
        for (b = 0; b <= 1; b++) {
            p = QUAD_POINTS + (a * 2 + b) * 12;
            MEM32(p) = b * 0x200000;
            MEM32(p + 4) = 0;
            MEM32(p + 8) = a * 0x200000;
        }
    for (i = 1; i <= 149; i++)
        s1st_dma_copy((u32)(QUAD_POINTS + i * 48), (u32)QUAD_POINTS, 48);
    p = QUAD_POLYS;
    MEM16(p + 12) = 0;
    MEM16(p + 14) = 1;
    MEM16(p + 16) = 3;
    MEM16(p + 18) = 2;
    MEM32(p) = 0;
    MEM32(p + 4) = 0xFFFF0000;
    MEM32(p + 8) = 0;
    for (i = 1; i <= 149; i++)
        s1st_dma_copy((u32)(QUAD_POLYS + i * 20), (u32)QUAD_POLYS, 20);
    for (i = 0; i <= 149; i++)
        s1st_dma_copy((u32)(QUAD_ATTRS + i * 12), (u32)attr, 12);
    for (i = 0; i <= 149; i++) {
        p = QUAD_MODELS + i * 20;
        MEM32(p) = (u32)(QUAD_POINTS + i * 48);
        MEM32(p + 4) = 4;
        MEM32(p + 8) = (u32)(QUAD_POLYS + i * 20);
        MEM32(p + 12) = 1;
        MEM32(p + 16) = (u32)(QUAD_ATTRS + i * 12);
    }
}

/* export 15's second half: the one-quad models from the grid: each tile with bit 15 (and with header byte 1's bit 3,
 * or a texture but 0xFF) takes the next of the 150: its tile number, place (x 32, -2 x the height map's height, z
 * 32), with header byte 1's bit 1 its points turned by bits 8-9, texture the tile's low byte, dir 34, and the cell's
 * four Gouraud colours (*0x06048998) gathered at 0x060B0000, sent to *0x060489F4 after. The flips (tile bits 12, 13)
 * are written to attribute cell x 4, not the quad's (BUGS_AND_FIXES candidate) */
ORIG(0x06047EF8) void x006_quads_build(void)
{
    s16 n = 0, *g = (s16 *)GRID;
    s32 t = 0, b, k, bx4, bz4, w, hi, lo, ok, cx, cz, cell, rot;
    u8 *dst = (u8 *)0x060B0000, *q, *a;
    u16 *v;
    for (b = 0; b <= 255; b++) {
        bx4 = (s16)((b % 16) * 4);
        bz4 = (s16)((b / 16) * 4);
        for (k = 0; k <= 15; k++, t++, g++) {
            w = *g;
            hi = (u8)(w >> 8);
            lo = (u8)w;
            ok = (HDR[1] & 8) || lo != 0xFF;
            if (!(hi & 0x80) || !ok || n > 149)
                continue;
            q = QUAD_FREE + n * 8;
            MEM16(q) = t;
            cx = (s16)(k % 4 + bx4);
            cz = (s16)(bz4 + k / 4);
            MEM16(q + 2) = cx * 32;
            MEM16(q + 6) = cz * 32;
            cell = cz * 64 + cx;
            MEM16(q + 4) = -MEM8(0x060B2000 + cell * 4) * 2;
            rot = hi & 3;
            if ((HDR[1] & 2) && rot) {
                v = (u16 *)(QUAD_POLYS + n * 20 + 12);
                v[(4 - rot) & 3] = 0;
                v[(5 - rot) & 3] = 1;
                v[(6 - rot) & 3] = 3;
                v[(7 - rot) & 3] = 2;
            }
            a = QUAD_ATTRS + n * 12;
            MEM16(a + 2) = lo;
            MEM16(a + 10) = 34;
#if OPT_FIX_RAISED_TILE_FLIPS
            a = QUAD_ATTRS + n * 12 + 10;
#else
            a = QUAD_ATTRS + cell * 4 * 12 + 10;
#endif
            if (hi & 16) {
                if (rot & 1)
                    MEM16(a) &= 0xFFDF;
                else
                    MEM16(a) |= 16;
            }
            if (hi & 32) {
                if (hi & 1)
                    MEM16(a) |= 16;
                else
                    MEM16(a) &= 0xFFDF;
            }
            n++;
            x006_copy((u8 *)MEM32(0x06048998) + cell * 8, dst, 8);
            dst += 8;
        }
    }
    s1st_16ED4((void *)0x060B0000, MEM32(0x060489F4), n * 8);
}

/* export 14: the streaming's three status bytes summed; 0x060489A8 counted down, 0x060489B0 cleared */
ORIG(0x06048190) s32 x006_stream_busy(void)
{
    s8 a = MEM8(0x060489DC), b = MEM8(0x060489B0), c = MEM8(0x060489A8);
    s32 r = (s8)(a + b + c);
    if (c > 0)
        MEM8(0x060489A8) = c - 1;
    MEM8(0x060489B0) = 0;
    return r;
}

/* export 15: the block caches reset (0x06047D38) and the blocks rebuilt from the grid (0x06047EF8) */
ORIG(0x060481C4) void x006_rebuild_blocks(void)
{
    x006_quads_init();
    x006_quads_build();
}

/* export 16: the visible blocks streamed again next frame (0x0604896C = 999) */
ORIG(0x060481E0) void x006_invalidate_stream(void)
{
    MEM16(0x0604896C) = 999;
}

/* hook 2's default, each frame: the one-quad models drawn: each one in use (and inside export 22's rectangle while
 * it's on); while the streaming is busy (0x060489DC + 0x060489B0) or counting down (0x060489A8) its attribute is
 * taken from its cell's (export 12: gstb, atrb, dir; no texture: hidden for colour 0x7FFF, else with header byte 1's
 * bit 3 sort 66 and colour 0xBDEF; a texture: sort 70 and the texture); without that bit one with no texture isn't
 * drawn; drawn at its place when on the screen (radius 80); the countdown moved on, 0x060489B0 cleared */
ORIG(0x060481F0) void x006_quads_draw(void)
{
    s32 rect = MEM8(RECT_ON) == 1, f8 = HDR[1] & 8, busy, pos[3], scale[3], i, x, z, r;
    s16 rot[3];
    u8 *q, *a, *qa;
    busy = (s8)(MEM8(0x060489DC) + MEM8(0x060489B0));
    scale[0] = 0x10000;
    scale[1] = 0x10000;
    scale[2] = 0x10000;
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    for (i = 0; i <= 149; i++) {
        q = QUAD_FREE + i * 8;
        if (MEMS16(q) < 0)
            continue;
        pos[0] = MEMS16(q + 2) << 16;
        pos[1] = MEMS16(q + 4) << 16;
        pos[2] = MEMS16(q + 6) << 16;
        x = MEMS16(q + 2);
        if (rect && ((s16)-x > MEMS16(0x06048820) || (s16)-x < MEMS16(0x060487B0)))
            continue;
        z = MEMS16(q + 6);
        if (rect && ((s16)-z > MEMS16(0x06048822) || (s16)-z < MEMS16(0x06048894)))
            continue;
        qa = QUAD_ATTRS + i * 12;
        if (busy || MEM8(0x060489A8)) {
            a = x006_map_get_block((s16)(x / 32), (s16)(z / 32));
            if (!a)
                continue;
            MEM16(qa + 8) = MEM16(a + 8);
            MEM16(qa + 4) = MEM16(a + 4);
            MEM16(qa + 10) = MEM16(a + 10);
            if (MEM16(a + 2) == 0xFF) {
                if (MEM16(a + 6) == 0x7FFF)
                    qa[1] = 127;
                else if (f8) {
                    qa[1] = 66;
                    MEM16(qa + 6) = 0xBDEF;
                }
            } else {
                qa[1] = 70;
                MEM16(qa + 2) = MEM16(a + 2);
            }
        }
        if (!f8 && MEM16(qa + 2) == 0xFF)
            continue;
        r = s1st_C91C(pos, 0x500000);
        if (r == -2 || r == -1)
            continue;
        x006_model_draw((u32)(QUAD_MODELS + i * 20), pos, scale, rot);
    }
    if ((s8)MEM8(0x060489A8) > 0)
        MEM8(0x060489A8) = MEM8(0x060489A8) - 1;
    MEM8(0x060489B0) = 0;
}

/* export 8: the tile-attribute map (0x002CE200) with header byte 0's bit 1, else 0 */
ORIG(0x06048448) u32 x006_attr_map(void)
{
    return (HDR[0] & 2) ? 0x002CE200 : 0;
}

/* export 9: two half-words from 0x06002000 + 8 i */
ORIG(0x06048464) void x006_48464(s32 i, s16 *out)
{
    s16 *p = (s16 *)(0x06002000 + i * 8);
    out[0] = p[0];
    out[1] = p[1];
}

/* export 26: the tile-attribute map (0x002CE200, 64 x 64 bytes) from the block grid: each tile word's low byte */
ORIG(0x0604847C) void x006_rebuild_attrs(void)
{
    u16 *g = GRID;
    s32 i, k, b;
    for (i = 0; i <= 255; i++) {
        b = (i / 16) * 256 + (i % 16) * 4;
        for (k = 0; k <= 15; k++)
            MEM8(0x002CE200 + b + (k >> 2) * 64 + (k & 3)) = g[i * 16 + k];
    }
}

/* export 10: the header's word +92 */
ORIG(0x0604850C) u32 x006_hdr_92(void)
{
    return MEM32(HDR + 92);
}

/* export 33: the word at 0x060489F4 */
ORIG(0x0604851C) u32 x006_4851C(void)
{
    return MEM32(0x060489F4);
}

/* the 64 blocks' polygons laid out from the grid: each cell's four point numbers (of the block's 5 x 5) from the
 * corner its tile's bits 8-9 give; with placed 0 block i from grid block i, normals (0, -1.0, 0); else only the
 * blocks with a place, from the grid block it names */
ORIG(0x06048528) void x006_block_polys(s32 placed)
{
    s32 i, a, b, rot;
    s16 blk, p, *t;
    u8 *e;
    u16 *v;
    for (i = 0; i <= X006_NLAST; i++) {
        if (placed) {
            blk = MEMS16(BLOCK_PLACES + i * 10);
            if (blk < 0)
                continue;
        } else
            blk = i;
        t = (s16 *)((u8 *)GRID + blk * 32);
        for (a = 0; a <= 3; a++)
            for (b = 0; b <= 3; b++) {
                e = BLOCK_POLYS + (i * 16 + a * 4 + b) * 20;
                v = (u16 *)(e + 12);
                rot = (*t++ >> 8) & 3;
                p = a * 5 + b;
                v[(4 - rot) & 3] = p;
                p = p + 1;
                v[(5 - rot) & 3] = p;
                p = p + 5;
                v[(6 - rot) & 3] = p;
                v[(7 - rot) & 3] = p - 1;
                if (!placed) {
                    MEM32(e) = 0;
                    MEM32(e + 4) = 0xFFFF0000;
                    MEM32(e + 8) = 0;
                }
            }
    }
}

/* export 17: the half-word at 0x060489E8 */
ORIG(0x06048644) u32 x006_48644(void)
{
    return MEM16(0x060489E8);
}

/* export 18: the refresh request (export 6) */
ORIG(0x06048650) s32 x006_refresh_state(void)
{
    return (s8)MEM8(REFRESH);
}
