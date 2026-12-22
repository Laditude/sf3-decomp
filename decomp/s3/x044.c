/* X044 (S3 V1.001, base 0x06078000, file 0x1E2, 27,928 bytes): the combat-scene model viewer ("kanshou"). In S3 only
 * X046, the combat-scene test driver (debug), loads it: with B held it calls export 0 (a unit's model preloaded) and
 * export 1 (the viewer). Two export slots. Most of the code is X014's model code at other addresses with X044's own
 * variables: the 126 copies (one, 0x0607A0F0, with a limit one lower) and 8 near-copies below ("as X014 0x...",
 * "(X014 0x...)") were generated from x014.c on 1 Nov 2026, X014's addresses mapped to X044's as the two originals
 * map them and the near-copies' differences patched in; compiled, each copy is X014's code but for those constants.
 * The other 14 are X044's own: the two exports, the viewer and its frame task, its model picker and render, and small
 * helpers. */
#include "sf3.h"
#include "widescreen.h"    /* OPT_WIDESCREEN_3D: the light of light table 2 (as X014's x014_model_render) */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (x044_effect_slot, as X014's) */

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by an if chain stay code, not a .rodata
                                                       table (as x022.c) */
#define NO_BIT_TESTS        __attribute__((optimize("no-bit-tests")))   /* a set of values tested as such (GCC's bit
                                                       test needs libgcc's __lshrsi3_r0, not linked; as x005.c) */

#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_debug_mark     CALLF(FN1ST(0x060146C4), void, (void))        /* a debug text window (debug mode only) */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* a window's area cleared */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_style_set      CALLF(0x0603692C, void, (s32))         /* export 25: a text style */
#define x003_number_style   CALLF(0x06036950, void, (s32))         /* export 28 */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's arrow */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */

#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan) */
#define s1st_09CC8          CALLF(FN1ST(0x06009CC8), void, (s32 *))
#define s1st_E914           CALLF(FN1ST(0x0600E914), void, (u32, s32 *))
#define s1st_FAE8           CALLF(FN1ST(0x0600FAE8), void, (void))
#define s1st_9BF8           CALLF(FN1ST(0x06009BF8), void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_1568A          CALLF(0x0601568A, void, (s32))
#define s1st_16CE6          CALLF(0x06016CE6, void, (u32))

#define s1st_09D0C          CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define s1st_C7D4           CALLF(FN1ST(0x0600C7D4), void, (s32))
#define s1st_CCF0           CALLF(FN1ST(0x0600CCF0), void, (s32))         /* the view angle */
#define s1st_DEC0           CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s1st_E2AC           CALLF(FN1ST(0x0600E2AC), void, (s32))
#define s1st_E590           CALLF(FN1ST(0x0600E590), void, (s32))
#define s1st_E59C           CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define s1st_E5EC           CALLF(FN1ST(0x0600E5EC), void, (s32, s32, s32, s32, s32, u32, u32))   /* the projection window */
#define s1st_E6BC           CALLF(FN1ST(0x0600E6BC), void, (s32))
#define s1st_task_add       CALLF(FN1ST(0x06010C64), void, (u32, s32))    /* (function, mode) */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* a VDP1 texture slot laid out */
#define s1st_13814          CALLF(FN1ST(0x06013814), s32, (s32))
#define s1st_13C94          CALLF(FN1ST(0x06013C94), void, (void))
#define s1st_fade_wait      CALLF(FN1ST(0x06014090), void, (void))
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (s32, s32))
#define s1st_memcpy         CALLF(0x06020F08, void, (void *, const void *, u32))
#define x002_flag           CALLF(0x0602A090, s32, (s32))          /* export 12: event flag n set */
#define x003_export0        CALLF(0x06036800, s32, (s32))

#define CAMERA_AT           0x06023AD0              /* the point the camera looks at (16.16 x, y, z) */
#define CAMERA_POS          0x06023AE0              /* the camera's position */
#define PAD_HOLD            MEM16(0x060214AC)       /* the pad: held */
#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame */
#define PAD_EDGE            MEM16(0x060214B0)       /* the pad: newly pressed */

/* the viewer's variables */
#define MODEL               MEM32(0x0607DDD4)       /* the model record shown */
#define FRAME               MEM32(0x0607DE1C)       /* the viewer's frames */
#define ANIM_IDX            MEMS16(0x0607EDF2)      /* the viewer's animation (an index into the model's list) */
#define LOAD_BUSY           MEMS16(0x0607DE20)      /* a model load running */
#define METAL               MEM8(0x0607ED18)        /* the weapon's metal: 0, 1 gold, 2 silver */
#define PAGES               ((s16 **)0x0607ECAC)    /* the picker's 11 pages: unit ids (bit 13: a monster model) */
#define SIZES               ((s16 *)0x0607ECD8)     /* each page's length */
#define PAGE                MEM32(0x0607ECF0)       /* the page shown */
#define SEL                 MEM32(0x0607ECF4)       /* the entry chosen (over all pages) */
#define STARTS              ((s16 *)0x0607EDCC)     /* each page's first entry (made from SIZES) */
#define TOTAL               MEMS16(0x0607EED0)      /* the entries in all */
#define S_ERROR_SEL         0x0607D900              /* "Error sel no" */

#define PAD_HELD            MEM16(0x060214AC)
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))
#define s1st_057E0          CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's cosine (16.16 of an angle) */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))
#define s1st_0A274          CALLF(FN1ST(0x0600A274), void, (s32 *))       /* the matrix stored (out) */
#define s1st_0CD64          CALLF(FN1ST(0x0600CD64), void, (u32, u32, u32, u32))  /* a polygon's normal from three points */
#define s1st_0D198          CALLF(FN1ST(0x0600D198), void, (u32))
#define s1st_11AA8          CALLF(FN1ST(0x06011AA8), s32, (s32))          /* a file opened: its handle */
#define s1st_12144          CALLF(FN1ST(0x06012144), s32, (s32))          /* a queued load waited for */
#define s1st_121B8          CALLF(FN1ST(0x060121B8), s32, (s32))          /* a queued read still pending (its entry) */
#define s1st_13274          CALLF(0x06013274, void, (u32, s32, s32, u32))
#define s1st_13374          CALLF(0x06013374, void, (u32, u32))    /* a polygon list drawn lit (list, light) */
#define s1st_133CC          CALLF(0x060133CC, void, (void))
#define s1st_13424          CALLF(0x06013424, void, (u16 *))       /* the light's colour table for what follows */
#define s1st_142CC          CALLF(FN1ST(0x060142CC), void, (s32, s32, s32))
#define s1st_145B4          CALLF(FN1ST(0x060145B4), void, (u32, s32, s32))
#define s1st_15620          CALLF(0x06015620, s32, (void))
#define s1st_15650          CALLF(0x06015650, s32, (void))
#define s1st_15676          CALLF(0x06015676, s32, (void))
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))
#define s1st_19C98          CALLF(FN1ST(0x06019C98), void, (s32))         /* a file closed */
#define s1st_19E84          CALLF(FN1ST(0x06019E84), void, (s32, s32 *, s32 *, s32 *))   /* its sector size, sectors, last
                                                                                     sector's bytes */
#define s1st_C7F0           CALLF(FN1ST(0x0600C7F0), void, (s32 *))       /* the matrix multiplied by a 3 x 4 */
#define s1st_C90C           CALLF(FN1ST(0x0600C90C), void, (void))
#define s1st_CC60           CALLF(FN1ST(0x0600CC60), void, (u32))
#define s1st_D0C8           CALLF(FN1ST(0x0600D0C8), void, (u32, u32, s32))   /* a copy (destination, source, bytes) */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_divfx          CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), s32, (u32, u32, s32))   /* (destination, source, bytes) */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file loaded now (id, address,
                                                                      offset, bytes) */
#define s1st_load_drop      CALLF(FN1ST(0x06012020), void, (s32))         /* one file's reads dropped */
#define s1st_load_part      CALLF(FN1ST(0x060124DC), s32, (s32, u32, u32, u32))   /* part of a file queued (id, address,
                                                                      offset, bytes) */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_queue_load_r   CALLF(FN1ST(0x060124BC), s32, (s32, u32))     /* s1st_queue_load, its result kept */
#define s1st_shl            CALLF(0x06020C6C, u32, (u32, s32))     /* r4 << r5 */
#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))          /* SGL's slSin */
#define s1st_sqrtfx         CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* square root << 8 */
#define x002_export64       CALLF(0x0602A300, s32, (s32))
#define x002_tier           CALLF(0x0602A1BC, s32, (s32))          /* export 37: a unit's class tier (0-2) */

static inline __attribute__((always_inline)) s32 absdiff(s32 a, s32 b)
{
    return a - b >= 0 ? a - b : b - a;
}

static inline __attribute__((always_inline)) u32 bit_get(u32 *buf, u32 **p)
{
    u32 b = *buf >> 31, w;
    *buf <<= 1;
    if (b && !*buf) {
        w = *(*p)++;
        b = w >> 31;
        *buf = (w << 1) | 1;
    }
    return b;
}

/* SGL's 16.16 product written in line (dmuls.l, xtrct), as the original's matrix code has it */
static inline __attribute__((always_inline)) s32 fxm(s32 a, s32 b)
{
    return (s32)(((long long)a * b) >> 16);
}
ORIG(0x06078018) void x044_88674(u32 v);
ORIG(0x0607802C) void x044_88688(u32 v);
ORIG(0x06078038) u8 *x044_beam_new(s32 k, s32 *a, s32 *b, s32 *c, s32 *d);
ORIG(0x0607803C) s32 x044_unit_preload(s32 unit);
NO_BIT_TESTS ORIG(0x06078058) s32 x044_anim_pick(u8 *m, s32 id);
ORIG(0x0607812C) void x044_grey_ramp(u16 *out, s32 a, u16 b, u16 c, s32 n);
ORIG(0x060781D0) void x044_viewer(s32 unit);
ORIG(0x06078768) void x044_view_frame(void);
ORIG(0x06078924) void x044_metal_cb(u8 *it);
ORIG(0x06078980) void x044_metal(u8 *m);
ORIG(0x06078A24) void x044_list_fix(u32 t);
ORIG(0x06078A3C) s32 x044_file_size(s32 file);
ORIG(0x06078A90) s32 x044_load_wait(s32 id, u32 addr, u32 off, u32 size);
ORIG(0x06078AB0) void x044_parts_parse(u8 *parent);
ORIG(0x06078C30) s32 x044_preload(s32 id);
ORIG(0x06078CA8) s32 x044_model_load(u8 *m, s32 side, s32 a, s32 b, s32 c, s32 d, s32 e);
ORIG(0x06078DD8) void x044_model_step(void);
ORIG(0x06079554) void x044_anim_preload(u8 *m, s32 id);
ORIG(0x060795CC) void x044_anim_load(u8 *m, s32 id);
ORIG(0x060796C8) void x044_anim_step(void);
ORIG(0x0607980C) void x044_model_move(u32 src, u32 *dst);
ORIG(0x060798AC) void x044_part_move_cb(u8 *part);
ORIG(0x060798CC) void x044_model_rebase(u8 *m, u32 base);
ORIG(0x06079900) void x044_quat_matrix(u8 *qp, s32 *mtx);
ORIG(0x06079A00) void x044_part_draw(u8 *node);
ORIG(0x06079CF0) void x044_model_render(u8 *m, s32 *light);
ORIG(0x06079FAC) void x044_light_cb(u8 *part);
ORIG(0x06079FE8) void x044_model_light(u8 *m, s32 k);
ORIG(0x0607A028) void x044_attr_cb(u8 *part);
ORIG(0x0607A0B4) void x044_model_attr(u8 *m, u32 src);
ORIG(0x0607A0F0) s32 x044_gouraud_number(u32 *list, s32 base, s32 n);
ORIG(0x0607A16C) void x044_model_gouraud(u8 *m);
ORIG(0x0607A1C4) void x044_model_textures(u8 *m);
ORIG(0x0607A254) s32 x044_anim_first(s32 p);
ORIG(0x0607A26C) u8 *x044_anim_find(u8 *m, s32 id);
ORIG(0x0607A2A8) void x044_part_tween(u8 *p);
ORIG(0x0607A500) void x044_part_keys(u8 *p);
ORIG(0x0607A7A0) void x044_model_anim(u8 *m);
ORIG(0x0607AA84) s32 x044_anim_busy(u8 *m);
ORIG(0x0607AACC) void x044_anim_wait(u8 *m);
ORIG(0x0607AB0C) s32 x044_find16(s16 *a, s32 n, s32 v);
ORIG(0x0607AB2C) void x044_part_pose(u8 *p);
ORIG(0x0607ACFC) void x044_anim_start(u8 *m, s32 id);
ORIG(0x0607AE24) void x044_anim_play(u8 *m, s32 id);
ORIG(0x0607AE9C) void x044_part_seek(u8 *p);
ORIG(0x0607B2B4) void x044_anim_seek(u8 *m, s32 id, s32 frame);
ORIG(0x0607B3CC) void x044_anim_speed(u8 *m, s32 v);
ORIG(0x0607B3E0) void x044_anim_dir(u8 *m, s32 d);
ORIG(0x0607B420) void x044_model_matrix(u8 *m);
ORIG(0x0607B48C) void x044_point_cb(u8 *part);
ORIG(0x0607B4DC) void x044_model_point(u8 *m, s32 k, s32 *out);
ORIG(0x0607B590) void x044_model_pt(u8 *m, s32 k, u8 *outp);
ORIG(0x0607B6E4) void x044_model_mid(u8 *m, u8 *out);
ORIG(0x0607B718) void x044_bounds_add(u32 list);
ORIG(0x0607B7B8) s32 x044_bound_sphere(s32 *list, u32 out);
ORIG(0x0607B8B0) void x044_bound_size(s32 *list, s32 *out);
ORIG(0x0607B938) void x044_bounds_cb(u8 *part);
ORIG(0x0607B9BC) void x044_model_size(u8 *m, s32 *out);
ORIG(0x0607BA48) void x044_bounds9_cb(u8 *part);
ORIG(0x0607BAE8) void x044_model_bounds(u8 *m, s32 *lo, s32 *hi, s32 *p9);
ORIG(0x0607BB68) void x044_centre_cb(u8 *part);
ORIG(0x0607BBB0) void x044_model_centre(u8 *m, s32 *out);
ORIG(0x0607BBF8) void x044_model_pos(u8 *m, s32 x, s32 y, s32 z);
ORIG(0x0607BC08) void x044_model_scale(u8 *m, s32 x, s32 y, s32 z);
ORIG(0x0607BC18) void x044_model_turn(u8 *m, s32 x, s32 y, s32 z);
ORIG(0x0607BC38) void x044_count_cb(u8 *part);
ORIG(0x0607BC5C) s32 x044_part_count(u8 *m, s32 k);
ORIG(0x0607BC94) void x044_94164(void);
ORIG(0x0607BCB4) void x044_models_init(void);
ORIG(0x0607BE28) s32 x044_events_before(u8 *m, s32 id, s32 k);
ORIG(0x0607BE98) s32 x044_event_frame(u8 *m, s32 id, s32 kind, s32 n);
ORIG(0x0607BF64) s32 x044_event_first(u8 *m, s32 id, s32 kind);
ORIG(0x0607BF78) s32 x044_event_count(u8 *m, s32 id, s32 kind);
ORIG(0x0607BFF4) s32 x044_hit_count(u8 *m, s32 id);
ORIG(0x0607C008) void x044_events_clear(u8 *m);
ORIG(0x0607C0B4) void x044_anim_events(u8 *m);
ORIG(0x0607C264) void x044_cmd_none50(void);
ORIG(0x0607C268) void x044_model_reset(u8 *m);
ORIG(0x0607C2C4) void x044_part_free_cb(u8 *p);
ORIG(0x0607C2D8) void x044_model_free(u8 *m);
ORIG(0x0607C308) void x044_parts_walk(u8 *p, u32 fn);
ORIG(0x0607C338) void x044_model_parts(u8 *m, u32 fn);
ORIG(0x0607C358) void x044_items_walk(u8 *p, u32 fn);
ORIG(0x0607C39C) void x044_model_items(u8 *m, u32 fn);
ORIG(0x0607C3BC) void x044_items_walk_placed(u8 *p, u32 fn);
ORIG(0x0607C460) void x044_model_items_placed(u8 *m, u32 fn);
ORIG(0x0607C498) void x044_model_items_local(u8 *m, u32 fn);
ORIG(0x0607C4B8) u8 *x044_fx_find(u8 *m, u32 fn);
ORIG(0x0607C500) u8 *x044_fx_free(void);
ORIG(0x0607C544) void x044_fx_init(u8 *r, u8 *m, u32 fn);
ORIG(0x0607C56C) u8 *x044_fx_attach(u8 *m, u32 fn);
ORIG(0x0607C5AC) void x044_fx_end(u32 r);
ORIG(0x0607C5B8) void x044_fx_end_all(u8 *m, u32 fn);
ORIG(0x0607C5F0) void x044_fx_step(void);
ORIG(0x0607C65C) void x044_fx_clear(void);
ORIG(0x0607C67C) s32 x044_parts_used(void);
ORIG(0x0607C6B8) u8 *x044_part_alloc(void);
ORIG(0x0607C700) void x044_part_init(u8 *p);
ORIG(0x0607C738) u8 *x044_part_new(void);
ORIG(0x0607C75C) u8 *x044_part_child(u8 *p);
ORIG(0x0607C77C) u8 *x044_part_sibling(u8 *p);
ORIG(0x0607C79C) void x044_part_free(u8 *p);
ORIG(0x0607C7B8) void x044_parts_init(void);
ORIG(0x0607C7DC) void x044_point_world(s32 x, s32 y, s32 z, s32 *out);
ORIG(0x0607C834) void x044_hand_near(u8 *it, s32 on, s32 n);
ORIG(0x0607C8E0) void x044_hand_far(u8 *it, s32 on, s32 n);
ORIG(0x0607C98C) s32 x044_items_used(void);
ORIG(0x0607C9C8) u8 *x044_item_alloc(void);
ORIG(0x0607CA14) void x044_item_init(u8 *it, u32 list, s32 k);
ORIG(0x0607CA44) u8 *x044_item_new(u32 list, s32 k);
ORIG(0x0607CA74) u8 *x044_item_add(u8 *p, u32 list, u32 k);
ORIG(0x0607CA9C) void x044_item_free(u8 *it);
ORIG(0x0607CAA8) void x044_items_free(u8 *p);
ORIG(0x0607CAD8) void x044_items_init(void);
ORIG(0x0607CAF8) u16 *x044_ramp_of(s32 k);
ORIG(0x0607CB08) void x044_ramp_set(s32 k, u32 v);
ORIG(0x0607CB18) s32 x044_model_of_unit(s32 unit);
ORIG(0x0607CBE0) s32 x044_pack_of(s32 id);
ORIG(0x0607CC04) s32 x044_weapon_pose(s32 id, s32 k);
ORIG(0x0607CC74) u32 *x044_pack(s32 n);
ORIG(0x0607CCA8) s32 x044_pack_entry(s32 id);
ORIG(0x0607CD14) s32 x044_model_file(s32 id);
ORIG(0x0607CD84) s32 x044_const_3B0(void);
ORIG(0x0607CD8C) s32 x044_monster_models(void);
ORIG(0x0607CDA0) s32 x044_attack_anim(u8 *m, s32 k);
ORIG(0x0607CE0C) s32 x044_model_param(u8 *m, s32 a, s32 b);
ORIG(0x0607CE8C) s32 x044_miss_kind(s32 unit);
ORIG(0x0607CF30) s32 x044_model_scale_of(u8 *m);
ORIG(0x0607CF78) s32 x044_effect_slot(s32 k);
ORIG(0x0607CFE4) s32 x044_const_74(void);
ORIG(0x0607CFE8) s32 x044_effect_slot_is38(s32 k);
ORIG(0x0607D004) void x044_aura_polys(u32 unused, u32 list);
ORIG(0x0607D0EC) void x044_aura_points(u8 *m, u32 *list);
ORIG(0x0607D268) void x044_aura2_polys(u32 unused, u32 list);
ORIG(0x0607D334) void x044_aura2_points(u8 *m, u32 *list);
ORIG(0x0607D4B4) void x044_list_normals(u32 *list);
ORIG(0x0607D534) void x044_list_point_normals(u32 *list);
ORIG(0x0607D644) void x044_aura_item_cb(u8 *it);
ORIG(0x0607D678) void x044_aura_init(u8 *m);
ORIG(0x0607D6E8) void x044_aura_step(u8 *m);
ORIG(0x0607D758) s32 x044_quat_len2(s32 *q, s32 *mtx);
ORIG(0x0607D784) void x044_anim_unpack(u32 src, u32 dst);
ORIG(0x0607D840) u8 *x044_model_new(s32 unit, s32 model, s32 pose);
ORIG(0x0607D8BC) s32 x044_sel_page(s32 i);
ORIG(0x0607D910) s32 x044_sel_entry(s32 i);
ORIG(0x0607D984) void x044_list_draw(u32 win, s32 sel);
ORIG(0x0607DA5C) void x044_select(void);
ORIG(0x0607DDB0) s32 x044_monster_model(s32 kind);

/* as X014 0x06088674 */
ORIG(0x06078018) void x044_88674(u32 v)
{
    MEM8(0x060FFDAC) = (MEM8(0x060FFDAC) & 0xF0) | (u8)(v >> 8);
}

/* as X014 0x06088688 */
ORIG(0x0607802C) void x044_88688(u32 v)
{
    MEM16(0x060FFDA8) = v | ((v & 0x40) >> 1);
}

/* X014's beam effect: X044 has none */
ORIG(0x06078038) u8 *x044_beam_new(s32 k, s32 *a, s32 *b, s32 *c, s32 *d)
{
    return 0;
}

/* export 0: a unit's model preloaded */
ORIG(0x0607803C) s32 x044_unit_preload(s32 unit)
{
    return x044_preload(x044_model_of_unit(unit));
}

/* (X014 0x06089908 cut down) the animation a model has for id, falling back: 64 -> 80, 0x90 -> 0x80, 0xA0 -> 0x90,
 * 0xF1-0xF9 -> 0xF0; then 0x90 -> 0x80, 80 -> 64; then 96, 64, 0x80, 0xF0, 112 -> 48; then 48 -> 96; none: 0 */
NO_BIT_TESTS ORIG(0x06078058) s32 x044_anim_pick(u8 *m, s32 id)
{
    if (!m || id == -1) return id;
    if (x044_anim_find(m, id)) return id;
    if (id == 64) id = 80;
    if (id == 0x90) id = 0x80;
    if (id == 0xA0) id = 0x90;
    if ((u32)(id - 0xF1) <= 8) id = 0xF0;
    if (x044_anim_find(m, id)) return id;
    if (id == 0x90) id = 0x80;
    if (id == 80) id = 64;
    if (x044_anim_find(m, id)) return id;
    if (id == 96) id = 48;
    if (id == 64) id = 48;
    if (id == 0x80) id = 48;
    if (id == 0xF0) id = 48;
    if (id == 112) id = 48;
    if (x044_anim_find(m, id)) return id;
    if (id == 48) id = 96;
    if (x044_anim_find(m, id)) return id;
    return 0;
}

/* a 32-step grey ramp (RGB555, bit 15 set): a to b over the first n steps, b to c over the rest */
ORIG(0x0607812C) void x044_grey_ramp(u16 *out, s32 a, u16 b, u16 c, s32 n)
{
    s32 k, v;
    for (k = 0; k <= 31; k++, out++) {
        if (k < n)
            v = a + s1st_div((b - a) * k, n);
        else
            v = b + s1st_div((k - n) * (c - b), 31 - n);
        *out = (v << 10) | ((v << 5) | 0x8000) | v;
    }
}

/* export 1, the viewer ("kanshou start" / "kanshou end" on the debug screen) for a unit: the texture slots 100-299
 * cleared, the screen, lights and colour ramps set (ramp 2 from 0x0607DDD8, 1 and 15 grey), the unit's model loaded
 * with its weapon pose into the record at *0x0607DE50 and waited for, the frame task (0x06078768) added, a fade in,
 * the first animation with an id chosen. Each frame: B leaves; C resets the view (VIEW: turns and speeds 0, distance
 * 400); Up and Down move the camera in and out by 10, Left and Right spin faster either way (at most 0x1000), A stops
 * the spin; X and Z step to the previous and next animation that has an id and play it; holding X, Y or Z on
 * animation 64 or 80 sets +0x100. With the debug byte, Start opens the picker and the second pad's Start toggles
 * 1ST 0x06009D0C(3, 5 / 0) */
ORIG(0x060781D0) void x044_viewer(s32 unit)
{
    u8 *m;
    s16 *v = (s16 *)0x0607EE00;
    s32 k, mdl, pose, n, i, id;
    u16 p, e;
    s1st_debug_print(0x060781B0, 10, 2);
    s1st_DEC0(0x00110000);
    s1st_13814(-1);
    for (k = 0; k <= 0xC7; k++) {
        MEM16(MEM32(0x06021924) + (100 + k) * 8) = 0;
        MEM16(MEM32(0x06021924) + (100 + k) * 8 + 2) = 0;
        MEM16(MEM32(0x06021920) + (100 + k) * 2) = 0x1000;
    }
    MEM32(0x0607EDF4) = s1st_handle_layout(100, 0xE00, 64, 3, 0, 32);
    MEM8(0x0607EE1C) = x002_flag(0x120) != 0;
    /* the window from the TV mode's size; the PC's widened by its pad on both sides (widescreen.h) */
    s1st_E5EC(WIDE_WIN_X0, 0, (s16)(MEM16(0x060FFC80) - 1 + WIDE_PAD), (s16)(MEM16(0x060FFC82) - 1), 0x7FFF,
              MEM16(0x060FFC80) >> 1, MEM16(0x060FFC82) >> 1);
    s1st_C7D4(10);
    s1st_E6BC(5);
    s1st_CCF0(0x0E38);
    MEM32(0x0601621C) = 1;
    s1st_E59C(1, 0);
    s1st_E59C(5, 0);
    s1st_E59C(-7, 0);
    s1st_E59C(-5, 8);
    s1st_09D0C(5, 2);
    s1st_09D0C(1, 1);
    s1st_09D0C(0, 0);
    s1st_09D0C(-7, 2);
    s1st_09D0C(-5, 3);
    s1st_E2AC(4);
    x044_88674(0);
    s1st_E590(0x42);
    x044_88688(0);
    x003_export0(1);
    s1st_13C94();
    s1st_memcpy(x044_ramp_of(2), (void *)0x0607DDD8, 64);
    x044_grey_ramp(x044_ramp_of(1), 17, 9, 31, 12);
    x044_grey_ramp(x044_ramp_of(15), 8, 8, 23, 0);
    x044_models_init();
    LOAD_BUSY = 0;
    MEM16(0x0607EEB0) = 0;
    mdl = x044_model_of_unit(unit);
    pose = mdl == -1 ? 0 : x044_weapon_pose(mdl, *(s16 *)(x002_record(unit) + 44));
    MODEL = MEM32(0x0607DE50);
    if (x044_model_load((u8 *)MODEL, 0, unit, mdl, pose, 1, MEM32(0x0607EDF4)) == -1)
        MODEL = 0;
    while (LOAD_BUSY)
        x044_model_step();
    s1st_task_add(0x06078768, 0x102);
    s1st_frame_wait(1);
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;
    MEM32(0x0607EE08) = 0x01900000;
    s1st_fade_in(115, 20);
    ANIM_IDX = 0;
    m = (u8 *)MODEL;
    for (;;) {
        i = ANIM_IDX;
        if (*(s16 *)(MEM32(m + 4) + i * 12 + 4)) break;
        if (MEMS16(m + 100) <= 1) break;
        ANIM_IDX = i + 1;
        n = MEMS16(m + 100);
        ANIM_IDX = (s16)(i + 1) + n - s1st_div((s16)(i + 1) + n, n) * n;
    }
    s1st_fade_wait();
    for (;;) {
        m = (u8 *)MODEL;
        s1st_11560();
        p = PAD_HOLD;
        if (p & 0x0100) break;
        if (p & 0x0200) {
            v[0] = 0;
            v[1] = 0;
            v[2] = 0;
            v[3] = 0;
            MEM32(0x0607EE08) = 0x01900000;
        }
        if (PAD_HOLD & 0x1000) MEM32(0x0607EE08) += 0xFFF60000;
        if (PAD_HOLD & 0x2000) MEM32(0x0607EE08) += 0x000A0000;
        if (PAD_HOLD & 0x4000) v[3] += 0x80;
        if (PAD_HOLD & 0x8000) v[3] -= 0x80;
        if (PAD_HOLD & 0x0400) {
            v[2] = 0;
            v[3] = 0;
        }
        if (v[3] > 0x1000) v[3] = 0x1000;
        if (v[3] < -0x1000) v[3] = -0x1000;
        if (m) {
            e = PAD_EDGE;
            if (e & 0x70) {
                do {
                    if (e & 0x40) ANIM_IDX--;
                    if (e & 0x10) ANIM_IDX++;
                    n = MEMS16(m + 100);
                    i = ANIM_IDX + n;
                    ANIM_IDX = i - s1st_div(i, n) * n;
                    id = *(s16 *)(MEM32(m + 4) + ANIM_IDX * 12 + 4);
                } while (!id && MEMS16(m + 100) > 1);
                x044_anim_play(m, id);
            }
            m[0x100] = 0;
            if (PAD_HOLD & 0x70) {
                id = MEMS16(m + 102);
                if (id == 64 || id == 80) m[0x100] = 1;
            }
        }
        if (DEBUG_ONLY(MEM8(0x06023A1E))) {
            if (PAD_EDGE & 0x0800) {
                x044_select();
                if (m) {
                    n = MEMS16(m + 100);
                    ANIM_IDX = ANIM_IDX - s1st_div(ANIM_IDX, n) * n;
                }
            }
            if (MEM16(0x060214BE) & 0x0800) {
                if (MEM8(0x0607DE18))
                    s1st_09D0C(3, 5);
                else
                    s1st_09D0C(3, 0);
                MEM8(0x0607DE18) ^= 1;
            }
        }
        s1st_frame_wait(1);
    }
    MEM32(0x0601621C) = 0;
    s1st_debug_print(0x060781C0, 10, 2);
}

/* the viewer's frame task: the view's turns (VIEW +0, +2) stepped by their speeds (+4, +6); the camera aimed at the
 * model's point 9 from VIEW's distance (+8) behind it, its heading kept at 0x0607EE0C; the model (with its +0x105
 * set) lit from a light turning with the frame count, drawn and animated, its turns set from VIEW; then the model
 * step and the animation load step; the frame count up */
ORIG(0x06078768) void x044_view_frame(void)
{
    s16 *v = (s16 *)0x0607EE00;
    u8 *m = (u8 *)MODEL;
    v[0] += v[2];
    v[1] += v[3];
    x044_model_point(m, 9, (s32 *)CAMERA_AT);
    s1st_15676();
    s1st_055BC(MEM32(CAMERA_AT), MEM32(CAMERA_AT + 4), MEM32(CAMERA_AT + 8));
    s1st_09BCC(0, 0, -MEM32(0x0607EE08), (s32 *)CAMERA_POS);
    s1st_15650();
    MEM16(0x0607EE0C) = s1st_atan(MEM32(CAMERA_AT + 8) - MEM32(CAMERA_POS + 8), MEM32(CAMERA_AT) - MEM32(CAMERA_POS));
    s1st_1568A(0);
    s1st_9BF8(CAMERA_POS, CAMERA_AT, MEMS16(0x06023A1C));
    s1st_0A274((s32 *)0x06023A60);
    s1st_FAE8();
    s1st_0A274((s32 *)0x06023A30);
    s1st_CC60(0x06023A60);
    if (m && MEM32(m + 16) && m[0x105]) {
        s1st_15676();
        s1st_09ADC((s16)(FRAME << 8));
        s1st_09A64((s16)s1st_mulfx(s1st_057E0((s16)(FRAME << 5)), 0x3000));
        s1st_09BCC(0, 0, 0x10000, (s32 *)0x0607EE10);
        s1st_15650();
        x044_model_render(m, (s32 *)0x0607EE10);
        x044_model_anim(m);
        MEM16(m + 56) = v[0];
        MEM16(m + 58) = v[1];
    }
    x044_model_step();
    x044_anim_step();
    FRAME++;
}

/* (X014 0x060944EC without its debug numbers) a metal item (+0 0x80): its faces' colours (+6 of each 12-byte face)
 * gold 0xC318 (METAL 1) or silver 0xE2B5; with no metal, +0 cleared */
ORIG(0x06078924) void x044_metal_cb(u8 *it)
{
    u8 *d = (u8 *)MEM32(it + 4);
    u16 *c;
    u32 i;
    if (!d) return;
    if (it[0] != 0x80) return;
    if (!METAL) {
        it[0] = 0;
        return;
    }
    for (i = 0, c = (u16 *)(MEM32(d + 16) + 6); i < MEM32(MEM32(it + 4) + 12); i++, c += 6)
        *c = METAL == 1 ? 0xC318 : 0xE2B5;
}

/* (X014 0x06094574) a model's weapon metal: gold (1) for item 0xFC, silver (2) for 0xFD (X014 the other way round)
 * (the debug viewer's pad: 0x400 gold, 0x200 silver) */
ORIG(0x06078980) void x044_metal(u8 *m)
{
    if (!m)
        return;
#if OPT_BLACKSMITH
    if ((MEMS16(s3_unit_record(MEMS16(m + 68)) + 44) & ITEM_ID_MASK) == 0xFC)   /* the kind: a tempered Silver Beak (blacksmith.h) too */
#else
    if (MEMS16(s3_unit_record(MEMS16(m + 68)) + 44) == 0xFC)
#endif
        MEM8(0x0607ED18) = 1;
#if OPT_BLACKSMITH
    else if ((MEMS16(s3_unit_record(MEMS16(m + 68)) + 44) & ITEM_ID_MASK) == 0xFD)
#else
    else if (MEMS16(s3_unit_record(MEMS16(m + 68)) + 44) == 0xFD)
#endif
        MEM8(0x0607ED18) = 2;
    else
        MEM8(0x0607ED18) = 0;
    if (MEM8(0x0607EE1C)) {
        if (PAD_HELD & 0x400)
            MEM8(0x0607ED18) = 1;
        if (PAD_HELD & 0x200)
            MEM8(0x0607ED18) = 2;
    }
    x044_model_items(m, 0x06078924);
}

/* (X014 0x06094628) X044's copy counts a list's entries and does nothing with them */
ORIG(0x06078A24) void x044_list_fix(u32 t)
{
    u32 i, n;
    if (!t) return;
    n = MEM32(t + 12);
    for (i = 0; i < n; i++)
        ;
}

/* (X014 0x06094660) a file's size in bytes (0 for -1). OPT_FIX_CD_STALL: 1ST's loader held busy (0x06021548) over
 * the file-system calls, so its load job (the frame interrupt) stays out of them meanwhile (x014.c's twin) */
ORIG(0x06078A3C) s32 x044_file_size(s32 file)
{
    s32 sz[3];
    s32 h;
#if OPT_FIX_CD_STALL
    u32 busy;
#endif
    if (file == -1)
        return 0;
#if OPT_FIX_CD_STALL
    busy = MEM32(0x06021548);
    MEM32(0x06021548) = 1;
#endif
    h = s1st_11AA8(file);
    s1st_19E84(h, sz, sz + 1, sz + 2);
    s1st_19C98(h);
#if OPT_FIX_CD_STALL
    MEM32(0x06021548) = busy;
#endif
    return sz[0] * (sz[1] - 1) + sz[2];
}

/* (X014 0x060946B4) part of a file loaded and waited for; nothing calls it */
ORIG(0x06078A90) s32 x044_load_wait(s32 id, u32 addr, u32 off, u32 size)
{
    return s1st_12144(s1st_load_part(id, addr, off, size));
}

/* (X014 0x060946D4) a model file's part stream (read pointer *0x0607ED20) parsed into parent's parts, a level at a
 * time: 0xFE ends the level, 0xFD starts a child (numbered from *0x0607ED1C) whose level follows; any other byte is
 * a part of that number: 0 and 0x80 take the next polygon list (*0x0607ED24, 24 bytes each, numbered from
 * *0x0607ED1A), 48 and 0x81 the list at *0x0607ED28 and a placement (10 words; *0x0607EE20 the part), the others a
 * position (3 words); parts 16 and 17 are given +0x34 3 */
ORIG(0x06078AB0) void x044_parts_parse(u8 *parent)
{
    u8 *p, *ch, *r;
    u32 c, list, *w;
    s16 n;
    for (;;) {
        p = (u8 *)MEM32(0x0607ED20);
        MEM32(0x0607ED20) = (u32)(p + 1);
        c = *p;
        if (c == 0xFE)
            return;
        if (c == 0xFD) {
#if OPT_FIX_PARTS_POOL
            if (!parent)
                ch = 0;        /* the parent failed (pool full): nothing read through it */
            else
#endif
            ch = MEM32(parent + 4) ? x044_part_sibling((u8 *)MEM32(parent + 4)) : x044_part_child(parent);
            if (ch) {
                n = MEM16(0x0607ED1C);
                MEM16(0x0607ED1C) = n + 1;
                MEM16(ch + 2) = n;
            }
            x044_parts_parse(ch);
            continue;
        }
        if (!parent)
            continue;
        if (c == 0 || c == 0x80)
            list = MEM32(0x0607ED24) + MEMS16(0x0607ED1A) * 24;
        else if (c == 48 || c == 0x81)
            list = MEM32(0x0607ED28);
        else
            list = 0;
        r = x044_item_add(parent, list, c);
        if (c == 48 || c == 0x81)
            MEM32(0x0607EE20) = (u32)r;
        if (!r)
            continue;
        if (list)
            x044_list_fix(list);
        if (c == 0 || c == 0x80) {
            n = MEM16(0x0607ED1A);
            MEM16(0x0607ED1A) = n + 1;
            MEM16(r + 2) = n;
        } else {
            w = (u32 *)((MEM32(0x0607ED20) + 3) & ~3);
            MEM32(0x0607ED20) = (u32)w;
            MEM32(r + 12) = *w++;
            MEM32(r + 16) = *w++;
            MEM32(r + 20) = *w++;
            if (c == 48 || c == 0x81) {
                MEM32(r + 24) = *w++;
                MEM32(r + 28) = *w++;
                MEM32(r + 32) = *w++;
                MEM32(r + 36) = *w++;
                MEM32(r + 40) = *w++;
                MEM32(r + 44) = *w++;
                MEM32(r + 48) = *w++;
            }
            MEM32(0x0607ED20) = (u32)w;
        }
        if ((u8)(c - 16) <= 1)
            MEM32(r + 52) = 3;
    }
}

/* (X014 0x06094854, its export 0) a model file queued: an id up to 0x1FFF as an entry of its pack (x044_pack(id /
 * 16): {file, entry size}, entry x044_pack_entry(id)), a bigger one as its own file (x044_98CC4); -1 for none */
ORIG(0x06078C30) s32 x044_preload(s32 id)
{
    u32 *e;
    s32 f;
    if (id == -1)
        return -1;
    if (id <= 0x1FFF) {
        e = x044_pack(id / 16);
        return s1st_load_part(e[0], 0, x044_pack_entry(id) * e[1], e[1]);
    }
    f = x044_model_file(id);
    if (f == -1)
        return -1;
    return s1st_queue_load_r(f, 0);
}

/* (X014 0x060948CC) a model loaded for a side (0 near, else far): unit a, model b (-1 when either is none, its file
 * 10 bytes or less, or a load already running), +0x4A c, *0x0607ED38 d, +0x1C e; the side's file buffer, size and
 * depth set */
ORIG(0x06078CA8) s32 x044_model_load(u8 *m, s32 side, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    s32 f;
    if (!m || b == -1)
        return -1;
    if (a == -1)
        return -1;
    f = x044_model_file(b);
    if (f == -1 || x044_file_size(f) <= 10 || MEM16(0x0607DE20))
        return -1;
    x044_preload(b);
    x044_model_reset(m);
    MEM16(m + 68) = a;
    MEM16(m + 70) = b;
    MEM16(m + 74) = c;
    MEM32(m + 28) = e;
    if (side == 0) {
        MEM32(0x0607ED2C) = 0x06070000;
        MEM32(0x0607ED30) = 0x2E8000;
        MEM32(m + 20) = 0x2D0000;
        MEM16(m + 80) = 100;
        MEM16(m + 78) = 0xFA00;
        MEM16(m + 76) = 0xFE00;
    } else {
        MEM32(0x0607ED2C) = 0x06078000;
        MEM32(0x0607ED30) = 0x2B8000;
        MEM32(m + 20) = 0x2A0000;
        MEM16(m + 80) = 0x12C;
#ifdef PLATFORM_PC
        MEM16(m + 78) = 0xFA00 + pc_model_polys_now();   /* the far side's records follow the near side's (512: 0xFC00) */
#else
        MEM16(m + 78) = 0xFC00;
#endif
        MEM16(m + 76) = 0xFE20;
    }
    MEM32(0x0607ED34) = (u32)m;
    MEM8(0x0607ED38) = d;
    MEM16(0x0607DE20) = 1;
    return 0;
}

/* (X014 0x06094A10) the model load's step (state *0x0607DE20, the model *0x0607ED34): 1 the file's 0x800-byte header
 * read to 0x060A0000; 2 its four parts' {offset, -, size} kept (0x0607EE30, 16 bytes each) and its animation entries
 * ({id, -, n}, to -1) in the model from +0x120, the parts read: the texture table (0x060AE000), the packed textures
 * (0x060A0000), the model data (*0x0607ED2C) and the animations (*0x0607ED30); 3 the textures' table entries (from
 * slot +0x50 + 1, past 199 from 0x12B) offset to the model's VRAM (+0x1C); 4 the textures unpacked and copied there
 * (past 0x1C000 bytes into *0x0609D0C8: the original copies the first 0x1C000 again, not the rest); 5 the model
 * data's offsets made addresses, its variants counted (+0x48) and +0x4A kept within them; 6 the animation header
 * (+0x74 on, +0xC, +4) relocated, the entries flagged 0x1000 listed from +0x11C; 7 the animations' records
 * relocated, the file dropped from the read cache for *0x0607ED38; 8 the parts built from the variant's stream, the
 * size and centre measured, and the per-model and per-unit details: the ghostly 0x10A, 0x10B, 0x10F and 0x1A7 kinds,
 * no shadow (0x103), the raised ones (0x10D), smoke, embers and the gold or silver weapons; state 0 again. A step
 * waits while its read is pending */
ORIG(0x06078DD8) void x044_model_step(void)
{
    u8 root[0xA4];
    s32 size[3];
    u8 *m = (u8 *)MEM32(0x0607ED34);
    u32 *h, *q, *e, *p, *t;
    u8 *d, *rec;
    u32 base;
    s32 i, n, k, idx, sc, f;
    switch (MEMS16(0x0607DE20)) {
    case 0:
        return;
    case 1:
        MEM32(0x0607DE24) = 0x060A0000;
        MEM32(0x0607DE28) = 0x060AE000;
        MEM32(0x0607DE2C) = 0x060A0000;
        MEM32(0x0607DE30) = MEM32(0x0607ED2C);
        MEM32(0x0607DE34) = MEM32(0x0607ED30);
        f = x044_model_file(MEMS16(m + 70));
        MEM32(0x0607DE44) = f;
        MEM16(0x0607DE38) = s1st_load_part(f, MEM32(0x0607DE24), 0, 0x800);
        break;
    case 2:
        if (s1st_121B8(MEMS16(0x0607DE38)))
            return;
        h = (u32 *)MEM32(0x0607DE24);
        for (i = 0, t = (u32 *)0x0607EE30; i <= 3; i++, t += 4, h += 4) {
            t[0] = h[0];
            t[1] = h[1];
            t[2] = h[2];
        }
        for (d = m; h[0] != 0xFFFFFFFF; h += 4, d += 12) {
            MEM32(d + 0x120) = h[0];
            MEM32(d + 0x124) = h[2];
        }
        t = (u32 *)0x0607EE30;
        MEM16(0x0607DE3A) = s1st_load_part(MEM32(0x0607DE44), MEM32(0x0607DE28), t[0], t[2]);
        MEM16(0x0607DE3C) = s1st_load_part(MEM32(0x0607DE44), MEM32(0x0607DE2C), t[4], t[6]);
        MEM16(0x0607DE3E) = s1st_load_part(MEM32(0x0607DE44), MEM32(0x0607DE30), t[8], t[10]);
        MEM16(0x0607DE40) = s1st_load_part(MEM32(0x0607DE44), MEM32(0x0607DE34), t[12], t[14]);
        break;
    case 3:
        if (s1st_121B8(MEMS16(0x0607DE3A)))
            return;
        h = (u32 *)MEM32(0x0607DE28);
        if (h[1]) {
            u16 *s = (u16 *)((u8 *)h + h[0]);
            s32 sh = MEMS32(m + 28) >> 3;
            for (i = 0; i < (s32)((u32 *)MEM32(0x0607DE28))[1]; i++, s += 4) {
                if (i <= 0xC6)
                    idx = MEMS16(m + 80) + (i + 1);
                else
                    idx = i + 0x12B;
                d = (u8 *)MEM32(0x06021924) + idx * 8;
                MEM16(d) = s[0];
                MEM16(d + 2) = s[1];
                MEM16(d + 4) = s[2] + sh;
                MEM16(d + 6) = s[3];
                MEM16(MEM32(0x06021920) + idx * 2) = MEM16(d + 4);
            }
        }
        break;
    case 4:
        if (s1st_121B8(MEMS16(0x0607DE3C)))
            return;
        h = (u32 *)MEM32(0x0607DE28);
        s1st_decompress(MEM32(0x0607DE2C), 0x290000);
        s1st_dma_copy(MEM32(m + 28), 0x290000, h[2]);
        s1st_C90C();
        break;
    case 5:
        if (s1st_121B8(MEMS16(0x0607DE3E)))
            return;
        p = (u32 *)MEM32(0x0607ED2C);
        base = (u32)p;
        MEM32(m) = base;
        if (p[0])
            p[0] += base;
        if (p[1])
            p[1] += base;
        n = 0;
        q = (u32 *)p[0];
        if (q[0] != 0xFFFFFFFF)
            do {
                *q += base;
                if (*(u32 *)*q != 0xFFFFFFFF) {
                    k = 0;
                    do {
                        e = (u32 *)(*q + k);
                        e[0] += base;
                        e[2] += base;
                        e[4] += base;
                        e[5] += base;
                        k += 24;
                    } while (*(u32 *)(*q + k) != 0xFFFFFFFF);
                }
                q++;
                n++;
            } while (*q != 0xFFFFFFFF);
        MEM16(m + 72) = n;
        if (MEMS16(m + 74) >= (s16)n)
            MEM16(m + 74) = n - 1;
        if (MEMS16(m + 74) < 0)
            MEM16(m + 74) = 0;
        break;
    case 6:
        if (s1st_121B8(MEMS16(0x0607DE40)))
            return;
        p = (u32 *)MEM32(0x0607ED30);
        base = (u32)p;
        MEM32(m + 116) = p[0];
        MEM32(m + 120) = p[1];
        MEM32(m + 124) = p[2];
        MEM32(m + 0x80) = p[3];
        MEM32(m + 0x84) = p[4];
        MEM32(m + 0x88) = p[5];
        MEM32(m + 12) = p[6] + base;
        rec = (u8 *)(p + 7);
        MEM32(m + 4) = (u32)rec;
        n = 0;
        k = 0;
        for (d = m; MEMS16(rec) != -1; rec += 12, n++) {
            MEM32(rec + 8) += base;
            if ((s16)(MEM16(rec) & 0x1000)) {
                MEM32(d + 0x11C) = MEMS16(rec + 4);
                d += 12;
                k++;
            }
        }
        MEM32(m + k * 12 + 0x11C) = 0xFFFFFFFF;
        MEM16(m + 100) = n;
        break;
    case 7:
        e = (u32 *)MEM32(m + 12);
        base = MEM32(0x0607ED30);
        for (; e[0] != 0xFFFFFFFF; e += 16)
            for (k = 3; k <= 15; k++)
                e[k] += base;
        if (MEM8(0x0607ED38))
            s1st_load_drop(MEM32(0x0607DE44));
        break;
    case 8:
        MEM32(0x0607EE20) = 0;
        MEM16(0x0607ED1A) = 0;
        MEM16(0x0607ED1C) = 0;
        MEM32(0x0607ED24) = *(u32 *)*(u32 *)MEM32(m);
        k = MEMS16(m + 74);
        MEM32(0x0607ED28) = k ? ((u32 *)*(u32 *)MEM32(m))[k] : 0;
        MEM32(0x0607ED20) = ((u32 *)MEM32(m))[1];
        x044_part_init(root);
        x044_parts_parse(root);
        MEM32(m + 16) = MEM32(root + 4);
        x044_model_gouraud(m);
        x044_model_textures(m);
        x044_model_scale(m, 0x40000, 0x39999, 0x40000);
        m[0x103] = 1;
        MEM16(m + 0x114) = 1;
        MEM16(m + 82) = 1;
        x044_anim_play(m, 0);
        sc = x044_model_scale_of(m);
        x044_model_size(m, size);
        MEM32(m + 0x80) = s1st_mulfx(size[0] / 2, sc);
        MEM32(m + 0x84) = s1st_mulfx(size[1] / 2, sc);
        MEM32(m + 0x88) = s1st_mulfx(size[2] / 2, sc);
        MEM32(m + 0x8C) = MEM32(m + 0x80);
        if (MEMS32(m + 0x8C) < MEMS32(m + 0x84))
            MEM32(m + 0x8C) = MEM32(m + 0x84);
        if (MEMS32(m + 0x8C) < MEMS32(m + 0x88))
            MEM32(m + 0x8C) = MEM32(m + 0x88);
        x044_model_centre(m, (s32 *)(m + 116));
        if (MEMS16(m + 68) == 38)
            x044_metal(m);
        m[0x103] = 0;
        x044_model_light(m, -1);
        m[0x105] = 1;
        MEM16(0x0607DE20) = 0;
        return;
    default:
        return;
    }
    MEM16(0x0607DE20) = MEM16(0x0607DE20) + 1;
}

/* (X014 0x060953AC, its export 1) the animation entries before id read into the model's buffer (+0x14) one after
 * another, now (none when the model hasn't id) */
ORIG(0x06079554) void x044_anim_preload(u8 *m, s32 id)
{
    s32 f;
    u8 *e;
    if (!m)
        return;
    f = x044_model_file(MEMS16(m + 70));
    for (e = m + 0x11C; MEM32(e) != 0xFFFFFFFF && MEM32(e) != (u32)id; e += 12)
        ;
    if (MEM32(e) == 0xFFFFFFFF)
        return;
    for (e = m + 0x11C; MEM32(e) != 0xFFFFFFFF && MEM32(e) != (u32)id; e += 12)
        s1st_load_at(f, MEM32(m + 20), MEM32(e + 4), MEM32(e + 8));
}

/* (X014 0x06095424, its export 2) a model's animation id queued for loading (to 0x060A0000, *0x0607EEB0 1) unless it
 * is the one loaded (+0x68) or a load is running; the one playing (+0x66) stopped first when it is the loaded one */
ORIG(0x060795CC) void x044_anim_load(u8 *m, s32 id)
{
    s32 f, off;
    u8 *e;
    u32 *pk;
    f = x044_model_file(MEMS16(m + 70));
    if (!m || f == -1 || !MEM32(m + 20) || MEMS16(m + 104) == id || MEM16(0x0607EEB0))
        return;
    if (MEMS16(m + 102) == MEMS16(m + 104))
        x044_anim_start(m, -1);
    for (e = m + 0x11C; MEM32(e) != 0xFFFFFFFF; e += 12)
        if (MEM32(e) == (u32)id) {
            MEM16(m + 104) = id;
            if (MEMS16(m + 70) <= 0x1FFF) {
                pk = x044_pack(MEMS16(m + 68));
                off = x044_pack_entry(MEMS16(m + 70)) * pk[1] + MEM32(e + 4);
            } else
                off = MEM32(e + 4);
            MEM32(0x0607ED40) = s1st_load_part(f, 0x060A0000, off, MEM32(e + 8));
            MEM32(0x0607ED3C) = (u32)m;
            MEM16(0x0607EEB0) = 1;
            return;
        }
}

/* (X014 0x06095528) the animation load's step: 1 when read, unpacked into the model's buffer (x044_99D24); 2 its
 * records (from the buffer's first word, 64 bytes each) relocated, +0x18 their start; done */
ORIG(0x060796C8) void x044_anim_step(void)
{
    u8 *m = (u8 *)MEM32(0x0607ED3C);
    u32 base, *e;
    s32 k;
    if (!MEM16(0x0607EEB0))
        return;
    if (MEM16(0x0607EEB0) == 1 && !s1st_121B8(MEM32(0x0607ED40))) {
        x044_anim_unpack(0x060A0000, MEM32(m + 20));
        MEM16(0x0607EEB0) = MEM16(0x0607EEB0) + 1;
        return;
    }
    if (MEM16(0x0607EEB0) != 2)
        return;
    base = MEM32(m + 20);
    e = (u32 *)(MEM32(base) + base);
    MEM32(m + 24) = (u32)e;
    for (; e[0] != 0xFFFFFFFF; e += 16)
        for (k = 3; k <= 15; k++)
            e[k] += base;
    MEM16(0x0607EEB0) = 0;
}

/* (X014 0x0609566C, its export 22) model data moved from src to dst (0x800 bytes) and its addresses moved with it */
ORIG(0x0607980C) void x044_model_move(u32 src, u32 *dst)
{
    s32 delta;
    u32 *q;
    s32 k;
    s1st_D0C8((u32)dst, src, 0x800);
    s1st_C90C();
    delta = (u32)dst - src;
    if (dst[0])
        dst[0] += delta;
    if (dst[1])
        dst[1] += delta;
    q = (u32 *)dst[0];
    if (q[0] == 0xFFFFFFFF)
        return;
    do {
        *q += delta;
        if (*(u32 *)*q != 0xFFFFFFFF) {
            k = 0;
            do {                        /* *q read again for each word, as the original does (the same unless an
                                           entry overlaps the list: junk grid pointers, 29 Oct 2026) */
                ((u32 *)(*q + k))[0] += delta;
                ((u32 *)(*q + k))[2] += delta;
                ((u32 *)(*q + k))[4] += delta;
                ((u32 *)(*q + k))[5] += delta;
                k += 24;
            } while (*(u32 *)(*q + k) != 0xFFFFFFFF);
        }
        q++;
    } while (*q != 0xFFFFFFFF);
}

/* (X014 0x0609570C) a part's callback: its polygon list moved by *0x0607ED44 lists (24 bytes each) */
ORIG(0x060798AC) void x044_part_move_cb(u8 *part)
{
    if (MEM32(part + 4))
        MEM32(part + 4) = MEM32(part + 4) + MEM32(0x0607ED44) * 24;
}

/* (X014 0x0609572C, its export 23) a model's data said to be at base now, its parts' lists moved by the difference
 * counted as lists */
ORIG(0x060798CC) void x044_model_rebase(u8 *m, u32 base)
{
    if (!m || !base)
        return;
    MEM32(0x0607ED44) = base - MEM32(m);
    MEM32(m) = base;
    x044_model_items(m, 0x060798AC);
}

/* (X014 0x06095760, its export 41) a part's turn (a quaternion {x, y, z, w}) as a 3 x 3 matrix, scaled by 2 / its
 * length squared (the divider's quotient after x044_99708) */
ORIG(0x06079900) void x044_quat_matrix(u8 *qp, s32 *mtx)
{
    s32 *q = (s32 *)qp;
    s32 n, s, xs, ys, zs, xx, xy, xz, yy, yz, zz, wx, wy, wz;
    n = x044_quat_len2(q, mtx);
    if (n == 0)
        s = 0;
    else if (n == 0x10000)
        s = 0x20000;
    else
        s = MEM32(0xFFFFFF14);
    xs = fxm(q[0], s);
    ys = fxm(q[1], s);
    zs = fxm(q[2], s);
    xx = fxm(q[0], xs);
    xy = fxm(q[0], ys);
    xz = fxm(q[0], zs);
    yy = fxm(q[1], ys);
    yz = fxm(q[1], zs);
    zz = fxm(q[2], zs);
    wx = fxm(q[3], xs);
    wy = fxm(q[3], ys);
    wz = fxm(q[3], zs);
    mtx[0] = 0x10000 - (zz + yy);
    mtx[1] = xy + wz;
    mtx[2] = xz - wy;
    mtx[3] = xy - wz;
    mtx[4] = 0x10000 - (zz + xx);
    mtx[5] = yz + wx;
    mtx[6] = xz + wy;
    mtx[7] = yz - wx;
    mtx[8] = 0x10000 - (xx + yy);
}

/* (X014 0x06095950) a part, its children and its later siblings drawn (the model *0x0607ED64): its placement (+0x10
 * position, +0x60 turn as a quaternion, +0x38 scale; nothing of it or its children when a scale is 0), then its
 * items (+0xC, a list on +8): polygon lists (0 and 0x80; light table by +1, 2 the model's own light) counted in the
 * model's +0x70 / +0x72 while it shows (+0x106), placed items (48 and 0x81, not with +0x108) and points (9, 1, 32,
 * 16, 17, 48: their place kept in the model; 16 and 17 the hands' swing by +0x107 and the frame +0x3E) */
ORIG(0x06079A00) void x044_part_draw(u8 *node)
{
    u8 *m = (u8 *)MEM32(0x0607ED64);
    s32 mtx[12];
    u8 *it;
    u32 c, list;
    if (!MEM32(node + 56) || !MEM32(node + 60) || !MEM32(node + 64))
        goto siblings;
    s1st_15620();
    s1st_142CC(MEM32(node + 16), MEM32(node + 20), MEM32(node + 24));
    if (MEM32(node + 96) || MEM32(node + 100) || MEM32(node + 104) || MEM32(node + 108) != 0x10000) {
        x044_quat_matrix(node + 96, mtx);
        s1st_C7F0(mtx);
    }
    s1st_156F0(MEM32(node + 56), MEM32(node + 60), MEM32(node + 64));
    for (it = (u8 *)MEM32(node + 12); it; it = (u8 *)MEM32(it + 8)) {
        c = it[0];
        if (c == 0 || c == 0x80) {
            list = MEM32(it + 4);
            if (!list || !m[0x106])
                continue;
            MEM16(m + 112) = MEM16(m + 112) + MEM32(list + 12);
            MEM16(m + 114) = MEM16(m + 114) + MEM32(MEM32(it + 4) + 4);
            s1st_13424(x044_ramp_of((s8)it[1]));
            s1st_13374(MEM32(it + 4), (s8)it[1] == 2 ? 0x0607ED58 : 0x0607ED48);
            continue;
        }
        s1st_15620();
        s1st_142CC(MEM32(it + 12), MEM32(it + 16), MEM32(it + 20));
        if (c == 48 || c == 0x81) {
            s1st_0D198((u32)(m + 0xCC));
            x044_quat_matrix(it + 24, mtx);
            s1st_C7F0(mtx);
            s1st_156F0(MEM32(it + 40), MEM32(it + 44), MEM32(it + 48));
            if (!MEM32(it + 4) || !m[0x106] || m[0x108])
                goto pop;
        } else {
            if (c == 9)
                s1st_0D198((u32)(m + 0x90));
            else if (c == 1)
                s1st_0D198((u32)(m + 0x9C));
            else if (c == 32)
                s1st_0D198((u32)(m + 0xA8));
            else if (c == 16 || c == 17) {
                if (c == 16) {
                    s1st_0D198((u32)(m + 0xB4));
                    x044_hand_near(it, (s8)m[0x107], MEMS16(m + 62));
                } else {
                    s1st_0D198((u32)(m + 0xC0));
                    x044_hand_far(it, (s8)m[0x107], MEMS16(m + 62));
                }
                if (!MEM8(0x0607EECC) && m[0x107])
                    MEM16(m + 62) = MEM16(m + 62) + 1;
            }
            if (!MEM32(it + 4) || !m[0x106])
                goto pop;
        }
        MEM16(m + 112) = MEM16(m + 112) + MEM32(MEM32(it + 4) + 12);
        MEM16(m + 114) = MEM16(m + 114) + MEM32(MEM32(it + 4) + 4);
        s1st_13424(x044_ramp_of((s8)it[1]));
        s1st_13374(MEM32(it + 4), 0x0607ED48);
    pop:
        s1st_15650();
    }
    if (MEM32(node + 4))
        x044_part_draw((u8 *)MEM32(node + 4));
    s1st_15650();
siblings:
    if (MEM32(node + 8))
        x044_part_draw((u8 *)MEM32(node + 8));
}

/* (X014 0x06095C40 cut down) a model drawn under the light: its colour table (+0x4C, from ramp +0x52) copied to
 * VDP1, the light scaled by the model's scale (0x0607ED48; 0x0607ED58 the light itself; unit 38 lit from straight
 * above), the six point slots reset, its matrix (place +0x20, turns +0x3C, +0x3A, +0x38, scale +0x2C) and its parts
 * drawn, the kept points moved to world space. No aura, shadow, dust or ribbons */
ORIG(0x06079CF0) void x044_model_render(u8 *m, s32 *light)
{
    s32 lv[3];
    u16 pal[128];
    u16 *src;
    s32 i;
    if (!m || !MEM32(m + 16))
        return;
    MEM8(0x0607EECC) = 0;
    if (MEM16(m + 76)) {
        src = x044_ramp_of(MEMS16(m + 82));
        for (i = 0; i <= 31; i++) {
            pal[i * 4] = *src;
            pal[i * 4 + 1] = *src;
            pal[i * 4 + 2] = *src;
            pal[i * 4 + 3] = *src++;
        }
        s1st_dma_copy(0x25C00000 + MEM16(m + 76) * 8, (u32)pal, 0x100);
        s1st_16CE6(MEM16(m + 76));
    }
    s1st_E914((u32)light, lv);
    MEM32(0x0607ED48) = s1st_divfx(MEM32(m + 44), lv[0]);
    MEM32(0x0607ED48 + 4) = s1st_divfx(MEM32(m + 48), lv[1]);
    MEM32(0x0607ED48 + 8) = s1st_divfx(MEM32(m + 52), lv[2]);
    MEM32(0x0607ED58) = light[0];
    MEM32(0x0607ED58 + 4) = light[1];
    MEM32(0x0607ED58 + 8) = light[2];
    /* OPT_WIDESCREEN_3D (widescreen.h): the parts lit by the light itself (light table 2) take it as given; its x made 3/4, as
     * the lights made through the camera are, so 1ST's 16/9 in sgl_gour_draw leaves it at the 4/3 the 3/4 matrix needs */
    if (WIDE_3D_ON)
        MEM32(0x0607ED58) = (s32)(((long long)light[0] * WIDE_X) >> 16);
    if (MEMS16(m + 68) == 38) {
        light[0] = 0;
        light[1] = 0;
        light[2] = 0xFFFF0000;
        s1st_E914((u32)light, (s32 *)0x0607ED58);
    }
    s1st_09CC8((s32 *)0x0607ED48);
    MEM32(m + 0x90) = 0xF0F0F0F0;
    MEM32(m + 0x9C) = 0xF0F0F0F0;
    MEM32(m + 0xA8) = 0xF0F0F0F0;
    MEM32(m + 0xB4) = 0xF0F0F0F0;
    MEM32(m + 0xC0) = 0xF0F0F0F0;
    MEM32(m + 0xCC) = 0xF0F0F0F0;
    MEM16(m + 112) = 0;
    MEM16(m + 114) = 0;
    s1st_15620();
    s1st_055BC(MEM32(m + 32), MEM32(m + 36), MEM32(m + 40));
    if (MEMS16(m + 60)) s1st_09B54(MEMS16(m + 60));
    if (MEMS16(m + 58)) s1st_09ADC(MEMS16(m + 58));
    if (MEMS16(m + 56)) s1st_09A64(MEMS16(m + 56));
    s1st_156F0(MEM32(m + 44), MEM32(m + 48), MEM32(m + 52));
    MEM32(0x0607ED64) = (u32)m;
    x044_part_draw((u8 *)MEM32(m + 16));
    s1st_CC60(0x06023A30);
    for (i = 0x90; i <= 0xCC; i += 12)
        if (MEM32(m + i) != 0xF0F0F0F0)
            s1st_09BCC(MEM32(m + i), MEM32(m + i + 4), MEM32(m + i + 8), (s32 *)(m + i));
    s1st_15650();
}

/* (X014 0x060960F8) a part's callback: its light (+1's low nibble) *0x0607ED68, or when that is -1, 2 for parts 0x80
 * and 0x81 (the model's own light) and 1 for the others */
ORIG(0x06079FAC) void x044_light_cb(u8 *part)
{
    u32 b = part[1] & 0xF0;
    part[1] = b;
    if (MEMS16(0x0607ED68) != -1)
        part[1] = b | MEM16(0x0607ED68);
    else if ((u8)(part[0] - 0x80) > 1)
        part[1] = b | 1;
    else
        part[1] = b | 2;
}

/* (X014 0x06096134) a model's parts' light: k, or -1 its own (+0x118) when it has one, else by part */
ORIG(0x06079FE8) void x044_model_light(u8 *m, s32 k)
{
    if (!m)
        return;
    if (k == -1 && MEMS16(m + 0x118) != -1)
        MEM16(0x0607ED68) = MEM16(m + 0x118);
    else
        MEM16(0x0607ED68) = k;
    x044_model_items(m, 0x06079FAC);
}

/* (X014 0x06096174) a part's callback: every polygon's attributes from *0x0607ED6C (its colour kept when that's
 * 0x7FFF) */
ORIG(0x0607A028) void x044_attr_cb(u8 *part)
{
    u8 *a, *src;
    u32 i;
    u16 w;
    if (!MEM32(part + 4))
        return;
    a = (u8 *)MEM32(MEM32(part + 4) + 16);
    for (i = 0; i < MEM32(MEM32(part + 4) + 12); i++, a += 12) {
        a[0] = ((u8 *)MEM32(0x0607ED6C))[0];
        a[1] = ((u8 *)MEM32(0x0607ED6C))[1];
        src = (u8 *)MEM32(0x0607ED6C);
        MEM16(a + 2) = MEM16(src + 2);
        MEM16(a + 4) = MEM16(src + 4);
        MEM16(a + 10) = MEM16(src + 10);
        w = MEM16(src + 6);
        if (w != 0x7FFF)
            MEM16(a + 6) = w;
    }
}

/* (X014 0x06096200, its export 13) a model's polygons all given the attributes at src */
ORIG(0x0607A0B4) void x044_model_attr(u8 *m, u32 src)
{
    if (m) {
        MEM32(0x0607ED6C) = src;
        x044_model_items(m, 0x0607A028);
    }
}

/* (X014 0x0609623C) a variant's polygon lists (24 bytes each, to -1) given gouraud tables base + n, n + 1, ... (at
 * most 0x1FF, X014 0x200; past that the debug screen says "PolyChar_Gstb_Over!!"); the next n */
ORIG(0x0607A0F0) s32 x044_gouraud_number(u32 *list, s32 base, s32 n)
{
    u32 i;
    u8 *a;
    for (; list[0] != 0xFFFFFFFF; list += 6)
        for (i = 0, a = (u8 *)list[4] + 8; i < list[3]; i++, a += 12) {
#ifdef PLATFORM_PC
            /* wide ids 47b: up to pc_model_polys records a side, a polygon past it shares the last (as X014 0x0609623C) */
            MEM16(a) = base + (n >= (s32)pc_model_polys_now() ? (s32)pc_model_polys_now() - 1 : n);
            if (n >= (s32)pc_model_polys_now())
                s1st_debug_print(0x0607A0D8, 10, 2);
            else
                n++;
#else
            MEM16(a) = base + n;
            if (n > 0x1FE)
                s1st_debug_print(0x0607A0D8, 10, 2);
            else
                n++;
#endif
        }
    return n;
}

/* (X014 0x060962B8) a model's gouraud tables numbered from +0x4E: the first variant's from 0, the others' each after
 * it */
ORIG(0x0607A16C) void x044_model_gouraud(u8 *m)
{
    u32 *q;
    s32 n;
    if (!m || !MEM32(m) || !MEM32(MEM32(m)))
        return;
    q = (u32 *)MEM32(MEM32(m));
    n = x044_gouraud_number((u32 *)q[0], MEM16(m + 78), 0);
    for (q++; *q != 0xFFFFFFFF; q++)
        x044_gouraud_number((u32 *)*q, MEM16(m + 78), n);
}

/* (X014 0x06096310, its export 14) the textured polygons (sort bit 2) of all a model's variants moved to its texture
 * slots (+0x50 + 1 on, past 0xC6 from 0x12B) */
ORIG(0x0607A1C4) void x044_model_textures(u8 *m)
{
    u32 *q, *l;
    u8 *a;
    u32 i;
    if (!m || !MEM32(m) || !MEM32(MEM32(m)))
        return;
    for (q = (u32 *)MEM32(MEM32(m)); *q != 0xFFFFFFFF; q++)
        for (l = (u32 *)*q; l[0] != 0xFFFFFFFF; l += 6)
            for (i = 0, a = (u8 *)l[4]; i < l[3]; i++, a += 12)
                if (a[1] & 4)
                    MEM16(a + 2) = MEM16(a + 2) + (MEM16(a + 2) > 0xC6 ? 0x12B : MEM16(m + 80) + 1);
}

/* (X014 0x060963A0) an animation's first frame in its parts' tracks (its entry's first word's low 12 bits; 0 for
 * none) */
ORIG(0x0607A254) s32 x044_anim_first(s32 p)
{
    if (!p)
        return 0;
    return MEM16(p) & 0xFFF;
}

/* (X014 0x060963B8) a model's animation id: its entry (12 bytes, from +4's list), 0 for none */
ORIG(0x0607A26C) u8 *x044_anim_find(u8 *m, s32 id)
{
    u8 *e;
    if (!m || !MEM32(m + 4) || id == -1)
        return 0;
    for (e = (u8 *)MEM32(m + 4); MEMS16(e) != -1; e += 12)
        if (MEMS16(e + 4) == id)
            return e;
    return 0;
}

/* (X014 0x060963F4) a part's tweens: its position (+0x10) from +0x1C to +0x28 over +0x34 frames (+0x36 the frame;
 * the end exactly at the last), its scale (+0x38) from +0x44 to +0x50 over +0x5C (+0x5E), its turn (+0x60) from the
 * quaternion +0x80 to +0x70 over +0x90 (+0x92): spherical by its angle +0x9C (0xF0F0F0F0: straight) and 1 / its sine
 * +0xA0, the second end's weight negated for +1 bit 0 */
ORIG(0x0607A2A8) void x044_part_tween(u8 *p)
{
    s32 t, s, a, b;
    if (MEM16(p + 52)) {
        t = (s16)(MEM16(p + 54) + 1);
        MEM16(p + 54) = t;
        if (t == MEMS16(p + 52)) {
            MEM16(p + 52) = 0;
            MEM32(p + 16) = MEM32(p + 40);
            MEM32(p + 20) = MEM32(p + 44);
            MEM32(p + 24) = MEM32(p + 48);
        } else {
            s = s1st_div(t << 16, MEMS16(p + 52));
            if (MEM32(p + 16) != MEM32(p + 40))
                MEM32(p + 16) = MEM32(p + 28) + s1st_mulfx(MEM32(p + 40) - MEM32(p + 28), s);
            if (MEM32(p + 20) != MEM32(p + 44))
                MEM32(p + 20) = MEM32(p + 32) + s1st_mulfx(MEM32(p + 44) - MEM32(p + 32), s);
            if (MEM32(p + 24) != MEM32(p + 48))
                MEM32(p + 24) = MEM32(p + 36) + s1st_mulfx(MEM32(p + 48) - MEM32(p + 36), s);
        }
    }
    if (MEM16(p + 92)) {
        t = MEMS16(p + 94) + 1;
        MEM16(p + 94) = t;
        s = s1st_div(t << 16, MEMS16(p + 92));
        if (MEM32(p + 56) != MEM32(p + 80))
            MEM32(p + 56) = MEM32(p + 68) + s1st_mulfx(MEM32(p + 80) - MEM32(p + 68), s);
        if (MEM32(p + 60) != MEM32(p + 84))
            MEM32(p + 60) = MEM32(p + 72) + s1st_mulfx(MEM32(p + 84) - MEM32(p + 72), s);
        if (MEM32(p + 64) != MEM32(p + 88))
            MEM32(p + 64) = MEM32(p + 76) + s1st_mulfx(MEM32(p + 88) - MEM32(p + 76), s);
        if (MEMS16(p + 94) == MEMS16(p + 92))
            MEM16(p + 92) = 0;
    }
    if (MEM16(p + 0x90)) {
        t = MEMS16(p + 0x92) + 1;
        MEM16(p + 0x92) = t;
        s = s1st_div(t << 16, MEMS16(p + 0x90));
        if (MEM32(p + 0x9C) == 0xF0F0F0F0) {
            b = s;
            a = 0x10000 - s;
        } else {
            b = s1st_mulfx(MEM32(p + 0xA0), s1st_057E0((s16)s1st_mulfx(s, MEM32(p + 0x9C))));
            a = s1st_mulfx(MEM32(p + 0xA0), s1st_057E0((s16)(MEM32(p + 0x9C) - s1st_mulfx(s, MEM32(p + 0x9C)))));
            if (p[1] & 1)
                b = -b;
        }
        MEM32(p + 96) = s1st_mulfx(a, MEM32(p + 0x80)) + s1st_mulfx(b, MEM32(p + 112));
        MEM32(p + 100) = s1st_mulfx(a, MEM32(p + 0x84)) + s1st_mulfx(b, MEM32(p + 116));
        MEM32(p + 104) = s1st_mulfx(a, MEM32(p + 0x88)) + s1st_mulfx(b, MEM32(p + 120));
        MEM32(p + 108) = s1st_mulfx(a, MEM32(p + 0x8C)) + s1st_mulfx(b, MEM32(p + 124));
        if (MEMS16(p + 0x92) == MEMS16(p + 0x90))
            MEM16(p + 0x90) = 0;
    }
}

/* (X014 0x0609664C) a part's keys (its track, 64 bytes at *0x0607ED74 + its number (+2) x 64: {the last position,
 * turn and scale keys; their frame tables (16-bit); position x, y, z tables; turn x, y, z, w tables (16-bit, x 4);
 * scale x, y, z tables}): each finished tween started towards the next key (*0x0607ED70 keys on; its frames the
 * gap), a turn's straight (+0x9C 0xF0F0F0F0; +1 ends 0xFE whatever the ends' dot product), then the tweens stepped */
ORIG(0x0607A500) void x044_part_keys(u8 *p)
{
    u32 *tr = (u32 *)(MEM32(0x0607ED74) + (MEMS16(p + 2) << 6));
    s32 st = MEMS8(0x0607ED70);
    s32 k, d, x, y, z, w;
    s16 o;
    if (!MEM16(p + 52)) {
        o = MEM16(p + 0x94);
        k = o;
        if (k != (s32)tr[0] && k != -1) {
            MEM16(p + 0x94) = o + st;
            d = ((s16 *)tr[3])[k] - ((s16 *)tr[3])[k - st];
            MEM32(p + 28) = MEM32(p + 16);
            MEM32(p + 40) = ((u32 *)tr[6])[k];
            MEM32(p + 32) = MEM32(p + 20);
            MEM32(p + 44) = ((u32 *)tr[7])[k];
            MEM32(p + 36) = MEM32(p + 24);
            MEM32(p + 48) = ((u32 *)tr[8])[k];
            MEM16(p + 52) = d;
            if (d < 0)
                MEM16(p + 52) = -d;
            MEM16(p + 54) = 0;
        }
    }
    if (!MEM16(p + 92)) {
        o = MEM16(p + 0x96);
        k = o;
        if (k != (s32)tr[2] && k != -1) {
            MEM16(p + 0x96) = o + st;
            d = ((s16 *)tr[5])[k] - ((s16 *)tr[5])[k - st];
            MEM32(p + 68) = MEM32(p + 56);
            MEM32(p + 80) = ((u32 *)tr[13])[k];
            MEM32(p + 72) = MEM32(p + 60);
            MEM32(p + 84) = ((u32 *)tr[14])[k];
            MEM32(p + 76) = MEM32(p + 64);
            MEM32(p + 88) = ((u32 *)tr[15])[k];
            MEM16(p + 92) = d;
            if (d < 0)
                MEM16(p + 92) = -d;
            MEM16(p + 94) = 0;
        }
    }
    if (!MEM16(p + 0x90)) {
        o = MEM16(p + 0x98);
        k = o;
        if (k != (s32)tr[1] && k != -1) {
            MEM16(p + 0x98) = o + st;
            d = ((s16 *)tr[4])[k] - ((s16 *)tr[4])[k - st];
            MEM32(p + 0x80) = MEM32(p + 96);
            MEM32(p + 112) = ((s16 *)tr[9])[k] << 2;
            MEM32(p + 0x84) = MEM32(p + 100);
            MEM32(p + 116) = ((s16 *)tr[10])[k] << 2;
            MEM32(p + 0x88) = MEM32(p + 104);
            MEM32(p + 120) = ((s16 *)tr[11])[k] << 2;
            MEM32(p + 0x8C) = MEM32(p + 108);
            MEM32(p + 124) = ((s16 *)tr[12])[k] << 2;
            MEM16(p + 0x90) = d;
            if (d < 0)
                MEM16(p + 0x90) = -d;
            MEM16(p + 0x92) = 0;
            x = s1st_mulfx(MEM32(p + 0x80), MEM32(p + 112));
            y = s1st_mulfx(MEM32(p + 0x84), MEM32(p + 116));
            z = s1st_mulfx(MEM32(p + 0x88), MEM32(p + 120));
            w = s1st_mulfx(MEM32(p + 0x8C), MEM32(p + 124));
            if (x + y + z + w < 0)
                p[1] = p[1] | 1;
            else
                p[1] = 0xFE;
            p[1] = 0xFE;
            MEM32(p + 0x9C) = 0xF0F0F0F0;
        }
    }
    x044_part_tween(p);
}

/* (X014 0x060968EC) a model's animation frame (the animation +0x66, its entry; none: nothing): the clock +0x5C on by
 * the speed +0x54 x the direction +0x10C, +0xF7 from +0xEE; a hold (+0x6E) counting down to the next animation
 * (+0x6C); the ends and turns its flags ask for (+0xF0 with +0x101: stopped; +0xE9 / +0xF2 with +0x102 or +0x100:
 * the next of the kind, x044_97490; +0xF2 forwards or +0xE8 backwards: reversed); past its length (or before 0)
 * stopped at its rest, else its parts' keys stepped once a frame (X044: the hold by the clock's step, no sound)
 * (*0x0607ED74 the parts' tracks, *0x0607ED70 the direction); then the flags' switches (+0x107, +0x110-0x113) and a
 * sound (+0x11A; 0xFF the sound 0xFB) for +0xF3 */
ORIG(0x0607A7A0) void x044_model_anim(u8 *m)
{
    u8 *e = x044_anim_find(m, MEMS16(m + 102));
    s16 h;
    if (!m || !e || MEMS16(m + 102) == -1)
        return;
    MEM32(m + 92) = MEM32(m + 92) + MEM32(m + 84) * (s8)m[0x10C];
    m[0xF7] = m[0xEE];
    h = MEM16(m + 110);
    if (h) {
        MEM16(m + 110) = h - (s16)((MEM32(m + 84) * (s8)m[0x10C]) >> 16);
        if (!MEM16(m + 110)) {
            x044_anim_start(m, MEMS16(m + 108));
            MEM16(m + 108) = -1;
            return;
        }
    }
    if (m[0xF0] && m[0x101]) {
        x044_anim_start(m, -1);
        return;
    }
    if (m[0xE9] && m[0x102]) {
        x044_anim_seek(m, MEMS16(m + 102), x044_event_first(m, MEMS16(m + 102), 1));
        return;
    }
    if (m[0xF2] && m[0x102]) {
        x044_anim_seek(m, MEMS16(m + 102), x044_event_first(m, MEMS16(m + 102), 10));
        return;
    }
    if (m[0xE9] && m[0x100]) {
        x044_anim_seek(m, MEMS16(m + 102), x044_event_first(m, MEMS16(m + 102), 0));
        return;
    }
    if (m[0xF2] && (s8)m[0x10C] == 1 && m[0x100]) {
        x044_anim_dir(m, -1);
        return;
    }
    if (m[0xE8] && (s8)m[0x10C] == -1) {
        x044_anim_dir(m, 1);
        return;
    }
    if ((s16)(MEM32(m + 92) >> 16) >= MEMS16(e + 2) || MEMS32(m + 92) < 0) {
        x044_anim_start(m, 0);
        MEM32(m + 84) = MEM32(m + 96);
    } else {
        MEM32(0x0607ED74) = (MEM16(e) & 0x1000) ? MEM32(m + 24) : MEM32(m + 12);
        MEM8(0x0607ED70) = m[0x10C];
        MEM32(m + 88) = MEM32(m + 88) + MEM32(m + 84);
        x044_events_clear(m);
        while (MEMS32(m + 88) > 0xFFFF) {
            MEM32(m + 88) = MEM32(m + 88) + 0xFFFF0000;
            if (MEM32(0x0607ED74))
                x044_model_parts(m, 0x0607A500);
            x044_anim_events(m);
        }
    }
    if (m[0xEC])
        m[0x107] = 1;
    if (m[0xED])
        m[0x107] = 0;
    if (m[0xF8])
        m[0x110] = 1;
    if (m[0xF9])
        m[0x110] = 0;
    if (m[0xFA])
        m[0x111] = 1;
    if (m[0xFB])
        m[0x111] = 0;
    if (m[0xFC])
        m[0x112] = 1;
    if (m[0xFD])
        m[0x112] = 0;
    if (m[0xFE])
        m[0x113] = 1;
    if (m[0xFF])
        m[0x113] = 0;
}

/* (X014 0x06096BF4) a model playing an animation: its speed (+0x54) set, not at its end (+0x100, +0x102), an
 * animation chosen */
ORIG(0x0607AA84) s32 x044_anim_busy(u8 *m)
{
    s32 r;
    if (!m)
        return 0;
    r = MEM32(m + 84) ? 1 : 0;
    if (m[0x100])
        r = 0;
    if (m[0x102])
        r = 0;
    if (!MEM16(m + 102))
        r = 0;
    if (MEMS16(m + 102) == -1)
        r = 0;
    return r;
}

/* (X014 0x06096C3C, its export 16) frames waited while a model's animation plays, 120 at most */
ORIG(0x0607AACC) void x044_anim_wait(u8 *m)
{
    s32 i;
    if (!m)
        return;
    for (i = 0; x044_anim_busy(m);) {
        s1st_frame_wait(1);
        if (++i > 119)
            break;
    }
}

/* (X014 0x06096C7C) the index of v among n 16-bit values (0 when absent) */
ORIG(0x0607AB0C) s32 x044_find16(s16 *a, s32 n, s32 v)
{
    s32 i;
    for (i = 0; i < n; i++, a++)
        if (*a == v)
            return i;
    return 0;
}

/* (X014 0x06096C9C) a part's callback: posed at the key at frame *0x0607ED78 (each kind's key there, or 0), its
 * tweens stopped, its key counters past it */
ORIG(0x0607AB2C) void x044_part_pose(u8 *p)
{
    u32 *tr = (u32 *)(MEM32(0x0607ED74) + (MEMS16(p + 2) << 6));
    u32 v;
    s32 k;
    MEM16(p + 0x94) = x044_find16((s16 *)tr[3], tr[0], MEM32(0x0607ED78));
    MEM16(p + 0x96) = x044_find16((s16 *)tr[5], tr[2], MEM32(0x0607ED78));
    MEM16(p + 0x98) = x044_find16((s16 *)tr[4], tr[1], MEM32(0x0607ED78));
    k = MEMS16(p + 0x94);
    v = ((u32 *)tr[6])[k];
    MEM32(p + 16) = v;
    MEM32(p + 40) = v;
    MEM32(p + 28) = v;
    v = ((u32 *)tr[7])[MEMS16(p + 0x94)];
    MEM32(p + 20) = v;
    MEM32(p + 44) = v;
    MEM32(p + 32) = v;
    v = ((u32 *)tr[8])[MEMS16(p + 0x94)];
    MEM32(p + 24) = v;
    MEM32(p + 48) = v;
    MEM32(p + 36) = v;
    v = ((u32 *)tr[13])[MEMS16(p + 0x96)];
    MEM32(p + 56) = v;
    MEM32(p + 80) = v;
    MEM32(p + 68) = v;
    v = ((u32 *)tr[14])[MEMS16(p + 0x96)];
    MEM32(p + 60) = v;
    MEM32(p + 84) = v;
    MEM32(p + 72) = v;
    v = ((u32 *)tr[15])[MEMS16(p + 0x96)];
    MEM32(p + 64) = v;
    MEM32(p + 88) = v;
    MEM32(p + 76) = v;
    v = ((s16 *)tr[9])[MEMS16(p + 0x98)] << 2;
    MEM32(p + 96) = v;
    MEM32(p + 112) = v;
    MEM32(p + 0x80) = v;
    v = ((s16 *)tr[10])[MEMS16(p + 0x98)] << 2;
    MEM32(p + 100) = v;
    MEM32(p + 116) = v;
    MEM32(p + 0x84) = v;
    v = ((s16 *)tr[11])[MEMS16(p + 0x98)] << 2;
    MEM32(p + 104) = v;
    MEM32(p + 120) = v;
    MEM32(p + 0x88) = v;
    v = ((s16 *)tr[12])[MEMS16(p + 0x98)] << 2;
    MEM32(p + 108) = v;
    MEM32(p + 124) = v;
    MEM32(p + 0x8C) = v;
    MEM16(p + 54) = 0;
    MEM16(p + 52) = 0;
    MEM16(p + 94) = 0;
    MEM16(p + 92) = 0;
    MEM16(p + 0x92) = 0;
    MEM16(p + 0x90) = 0;
    MEM16(p + 0x94) = MEM16(p + 0x94) + 1;
    MEM16(p + 0x96) = MEM16(p + 0x96) + 1;
    MEM16(p + 0x98) = MEM16(p + 0x98) + 1;
}

/* (X014 0x06096E6C, its export 17) a model's animation id started (+0x66) at its first frame (*0x0607ED78; +0x6A
 * that less 1), the clock and the end flags cleared, the speed 1 (the rest speed +0x60 for animation 0), the parts
 * posed (the animation loaded for one flagged 0x1000: its data (+0x18) used, "!! Nothing Extern Anime" on the debug
 * screen when another is loaded) */
ORIG(0x0607ACFC) void x044_anim_start(u8 *m, s32 id)
{
    u8 *e = x044_anim_find(m, id);
    if (!m)
        return;
    if (e && (MEM16(e) & 0x1000) && MEMS16(m + 104) != id) {
        s1st_debug_print(0x0607ACE4, 10, 6);
        return;
    }
    MEM16(m + 102) = id;
    if (!e)
        return;
    MEM32(0x0607ED78) = x044_anim_first((s32)e);
    MEM32(m + 92) = 0;
    MEM32(m + 88) = 0;
    m[0x100] = 0;
    m[0x101] = 0;
    m[0x102] = 0;
    m[0x107] = 0;
    m[0x110] = 0;
    m[0x111] = 0;
    m[0x112] = 0;
    m[0x113] = 0;
    MEM16(m + 62) = 0;
    MEM16(m + 106) = MEM32(0x0607ED78);
    MEM32(0x0607ED74) = (MEM16(e) & 0x1000) ? MEM32(m + 24) : MEM32(m + 12);
    if (MEM32(0x0607ED74))
        x044_model_parts(m, 0x0607AB2C);
    MEM16(m + 106) = MEM32(0x0607ED78) - 1;
    x044_events_clear(m);
    x044_anim_events(m);
}

/* (X014 0x06096FB8) a model's animation started, loaded first when it is one of the loaded kind (waiting for the
 * load) */
ORIG(0x0607AE24) void x044_anim_play(u8 *m, s32 id)
{
    u8 *e;
    if (!m)
        return;
    e = x044_anim_find(m, id);
    if (!e)
        return;
    if (MEM16(e) & 0x1000) {
        x044_anim_load(m, id);
        if (MEMS16(m + 104) == -1)
            return;
        while (MEM16(0x0607EEB0))
            s1st_frame_wait(1);
    }
    x044_anim_start(m, id);
}

/* (X014 0x06097030) a part posed at frame *0x0607ED78 playing forwards (*0x0607ED70 1: between the first key later
 * than it and the one before) or backwards (between the first key at it or later and the one before): its tweens set
 * from the earlier key to the later, that far on; its key counters past them */
ORIG(0x0607AE9C) void x044_part_seek(u8 *p)
{
    u32 *tr = (u32 *)(MEM32(0x0607ED74) + (MEMS16(p + 2) << 6));
    s32 dir = MEMS8(0x0607ED70);
    s32 pn = 0, pp = 0, sn = 0, sp = 0, tn = 0, tp = 0;
    s32 i, x, y, z, w;
    s16 *f;
    if (dir == 1) {
        for (i = 0, f = (s16 *)tr[3]; i < (s32)tr[0]; i++, f++)
            if (*f > MEMS32(0x0607ED78)) {
                pn = i;
                pp = i - 1;
                if (pp < 0)
                    pp = 0;
                break;
            }
        for (i = 0, f = (s16 *)tr[5]; i < (s32)tr[2]; i++, f++)
            if (*f > MEMS32(0x0607ED78)) {
                sn = i;
                sp = i - 1;
                if (sp < 0)
                    sp = 0;
                break;
            }
        for (i = 0, f = (s16 *)tr[4]; i < (s32)tr[1]; i++, f++)
            if (*f > MEMS32(0x0607ED78)) {
                tn = i;
                tp = i - 1;
                if (tp < 0)
                    tp = 0;
                break;
            }
    } else {
        for (i = 0, f = (s16 *)tr[3]; i < (s32)tr[0]; i++, f++)
            if (*f >= MEMS32(0x0607ED78)) {
                pp = i;
                pn = i - 1;
                if (pn < 0)
                    pn = 0;
                break;
            }
        for (i = 0, f = (s16 *)tr[5]; i < (s32)tr[2]; i++, f++)
            if (*f >= MEMS32(0x0607ED78)) {
                sp = i;
                sn = i - 1;
                if (sn < 0)
                    sn = 0;
                break;
            }
        for (i = 0, f = (s16 *)tr[4]; i < (s32)tr[1]; i++, f++)
            if (*f >= MEMS32(0x0607ED78)) {
                tp = i;
                tn = i - 1;
                if (tn < 0)
                    tn = 0;
                break;
            }
    }
    MEM32(p + 28) = ((u32 *)tr[6])[pp];
    MEM32(p + 40) = ((u32 *)tr[6])[pn];
    MEM32(p + 32) = ((u32 *)tr[7])[pp];
    MEM32(p + 44) = ((u32 *)tr[7])[pn];
    MEM32(p + 36) = ((u32 *)tr[8])[pp];
    MEM32(p + 48) = ((u32 *)tr[8])[pn];
    MEM32(p + 68) = ((u32 *)tr[13])[sp];
    MEM32(p + 80) = ((u32 *)tr[13])[sn];
    MEM32(p + 72) = ((u32 *)tr[14])[sp];
    MEM32(p + 84) = ((u32 *)tr[14])[sn];
    MEM32(p + 76) = ((u32 *)tr[15])[sp];
    MEM32(p + 88) = ((u32 *)tr[15])[sn];
    MEM32(p + 0x80) = ((s16 *)tr[9])[tp] << 2;
    MEM32(p + 0x84) = ((s16 *)tr[10])[tp] << 2;
    MEM32(p + 0x88) = ((s16 *)tr[11])[tp] << 2;
    MEM32(p + 0x8C) = ((s16 *)tr[12])[tp] << 2;
    MEM32(p + 112) = ((s16 *)tr[9])[tn] << 2;
    MEM32(p + 116) = ((s16 *)tr[10])[tn] << 2;
    MEM32(p + 120) = ((s16 *)tr[11])[tn] << 2;
    MEM32(p + 124) = ((s16 *)tr[12])[tn] << 2;
    MEM16(p + 52) = absdiff(((s16 *)tr[3])[pn], ((s16 *)tr[3])[pp]);
    MEM16(p + 92) = absdiff(((s16 *)tr[5])[sn], ((s16 *)tr[5])[sp]);
    MEM16(p + 0x90) = absdiff(((s16 *)tr[4])[tn], ((s16 *)tr[4])[tp]);
    MEM16(p + 54) = absdiff(MEMS32(0x0607ED78), ((s16 *)tr[3])[pp]);
    MEM16(p + 94) = absdiff(MEMS32(0x0607ED78), ((s16 *)tr[5])[sp]);
    MEM16(p + 0x92) = absdiff(MEMS32(0x0607ED78), ((s16 *)tr[4])[tp]);
    x = s1st_mulfx(MEM32(p + 0x80), MEM32(p + 112));
    y = s1st_mulfx(MEM32(p + 0x84), MEM32(p + 116));
    z = s1st_mulfx(MEM32(p + 0x88), MEM32(p + 120));
    w = s1st_mulfx(MEM32(p + 0x8C), MEM32(p + 124));
    if (x + y + z + w < 0)
        p[1] = p[1] | 1;
    else
        p[1] = 0xFE;
    p[1] = 0xFE;
    MEM32(p + 0x9C) = 0xF0F0F0F0;
    x044_part_tween(p);
    MEM16(p + 0x94) = dir + pn;
    MEM16(p + 0x96) = dir + sn;
    MEM16(p + 0x98) = dir + tn;
}

/* (X014 0x06097490, its export 19) a model's animation id from frame frame (0: x044_anim_start): the clock there,
 * the switches cleared for another animation, the parts sought to it in the model's direction (+0x10C) */
ORIG(0x0607B2B4) void x044_anim_seek(u8 *m, s32 id, s32 frame)
{
    u8 *e = x044_anim_find(m, id);
    if (!m || !e)
        return;
    if (!frame) {
        x044_anim_start(m, id);
        return;
    }
    MEM32(0x0607ED78) = x044_anim_first((s32)e) + frame;
    if (MEMS16(m + 102) != id) {
        m[0x107] = 0;
        MEM16(m + 62) = 0;
        m[0x110] = 0;
        m[0x111] = 0;
        m[0x112] = 0;
        m[0x113] = 0;
    }
    MEM16(m + 102) = id;
    MEM32(m + 92) = frame << 16;
    MEM32(m + 88) = 0;
    MEM32(0x0607ED78) = MEM32(0x0607ED78) - (s8)m[0x10C];
    MEM32(0x0607ED74) = (MEM16(e) & 0x1000) ? MEM32(m + 24) : MEM32(m + 12);
    MEM8(0x0607ED70) = m[0x10C];
    if (MEM32(0x0607ED74))
        x044_model_parts(m, 0x0607AE9C);
    MEM16(m + 106) = MEM32(0x0607ED78);
    x044_events_clear(m);
    x044_anim_events(m);
}

/* (X014 0x060975C8, its export 20) a model's animation speed (not below 0) */
ORIG(0x0607B3CC) void x044_anim_speed(u8 *m, s32 v)
{
    if (m) {
        if (v < 0)
            v = 0;
        MEM32(m + 84) = v;
    }
}

/* (X014 0x060975DC, its export 21) a model's animation direction (1 or -1; anything else 1), the animation sought to
 * its frame now when it changes */
ORIG(0x0607B3E0) void x044_anim_dir(u8 *m, s32 d)
{
    if (!m)
        return;
    if (d != 1 && d != -1)
        d = 1;
    if ((s8)m[0x10C] == d)
        return;
    m[0x10C] = d;
    x044_anim_seek(m, MEMS16(m + 102), MEMS16(m + 92));
}

/* (X014 0x060938F0) the model's placement (position, rotation z, y, x, scale) applied to the matrix */
ORIG(0x0607B420) void x044_model_matrix(u8 *m)
{
    s32 t;
    if (!m)
        return;
    s1st_055BC(MEM32(m + 32), MEM32(m + 36), MEM32(m + 40));
    t = MEMS16(m + 60);
    if (t)
        s1st_09B54(t);
    t = MEMS16(m + 58);
    if (t)
        s1st_09ADC(t);
    t = MEMS16(m + 56);
    if (t)
        s1st_09A64(t);
    s1st_156F0(MEM32(m + 44), MEM32(m + 48), MEM32(m + 52));
}

/* (X014 0x0609395C) a part's callback (x044_98410): the part numbered *0x0607ED80's point (+0xC; 0 and 0x80 its
 * matrix's origin) into *0x0607ED7C */
ORIG(0x0607B48C) void x044_point_cb(u8 *part)
{
    u32 c = part[0];
    if (c != MEM32(0x0607ED80))
        return;
    if (c == 0 || c == 0x80)
        s1st_0D198(MEM32(0x0607ED7C));
    else
        s1st_09BCC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20), (s32 *)MEM32(0x0607ED7C));
}

/* (X014 0x060939AC, its export 28) a model's point k (searched in its parts; else point 9 kept, else its parts'
 * origin) */
ORIG(0x0607B4DC) void x044_model_point(u8 *m, s32 k, s32 *out)
{
    u32 v;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    if (!m || !MEM32(m + 16))
        return;
    out[0] = 0xF0F0F0F0;
    MEM32(0x0607ED7C) = (u32)out;
    MEM32(0x0607ED80) = k;
    s1st_15676();
    x044_model_items_placed(m, 0x0607B48C);
    s1st_15650();
    if (out[0] != (s32)0xF0F0F0F0)
        return;
    v = MEM32(m + 0x90);
    if (v != 0xF0F0F0F0) {
        out[0] = v;
        out[1] = MEM32(m + 0x94);
        out[2] = MEM32(m + 0x98);
        return;
    }
    s1st_15676();
    x044_model_matrix(m);
    v = MEM32(m + 16);
    s1st_09BCC(MEM32(v + 16), MEM32(v + 20), MEM32(v + 24), out);
    s1st_15650();
}

/* (X014 0x06093A60) a model's point k: points 9, 1, 32, 16, 17 and 48 (or 0x81) as kept, others as x044_model_point */
ORIG(0x0607B590) void x044_model_pt(u8 *m, s32 k, u8 *outp)
{
    s32 *out = (s32 *)outp;
    u32 o, v;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    if (!m || !MEM32(m + 16))
        return;
    if (k == 9)
        o = 0x90;
    else if (k == 1)
        o = 0x9C;
    else if (k == 32)
        o = 0xA8;
    else if (k == 16)
        o = 0xB4;
    else if (k == 17)
        o = 0xC0;
    else if (k == 48 || k == 0x81)
        o = 0xCC;
    else
        o = 0;
    if (o) {
        out[0] = MEM32(m + o);
        out[1] = MEM32(m + o + 4);
        out[2] = MEM32(m + o + 8);
    } else {
        out[0] = 0xF0F0F0F0;
        MEM32(0x0607ED7C) = (u32)out;
        MEM32(0x0607ED80) = k;
        s1st_15676();
        x044_model_items_placed(m, 0x0607B48C);
        s1st_15650();
    }
    if (out[0] != (s32)0xF0F0F0F0)
        return;
    v = MEM32(m + 0x90);
    if (v != 0xF0F0F0F0) {
        out[0] = v;
        out[1] = MEM32(m + 0x94);
        out[2] = MEM32(m + 0x98);
        return;
    }
    s1st_15676();
    x044_model_matrix(m);
    v = MEM32(m + 16);
    s1st_09BCC(MEM32(v + 16), MEM32(v + 20), MEM32(v + 24), out);
    s1st_15650();
}

/* (X014 0x06093BB4) a model's centre: point 1 when it has one, else point 9 */
ORIG(0x0607B6E4) void x044_model_mid(u8 *m, u8 *out)
{
    x044_model_pt(m, x044_part_count(m, 1) ? 1 : 9, out);
}

/* (X014 0x06093BE8) a point list's ({+0 points, +4 count}) points through the matrix, the bounds stretched to them */
ORIG(0x0607B718) void x044_bounds_add(u32 list)
{
    s32 v[3];
    s32 *p = (s32 *)MEM32(list), *lo, *hi;
    u32 i;
    for (i = 0; i < MEM32(list + 4); i++, p += 3) {
        s1st_09BCC(p[0], p[1], p[2], v);
        lo = (s32 *)MEM32(0x0607ED84);
        if (lo[0] > v[0])
            lo[0] = v[0];
        lo = (s32 *)MEM32(0x0607ED84);
        if (lo[1] > v[1])
            lo[1] = v[1];
        lo = (s32 *)MEM32(0x0607ED84);
        if (lo[2] > v[2])
            lo[2] = v[2];
        hi = (s32 *)MEM32(0x0607ED88);
        if (hi[0] < v[0])
            hi[0] = v[0];
        hi = (s32 *)MEM32(0x0607ED88);
        if (hi[1] < v[1])
            hi[1] = v[1];
        hi = (s32 *)MEM32(0x0607ED88);
        if (hi[2] < v[2])
            hi[2] = v[2];
    }
}

/* (X014 0x06093C88) a point list's bounding sphere: its centre into out, its radius returned (from a sixteenth of
 * the half-size) */
ORIG(0x0607B7B8) s32 x044_bound_sphere(s32 *list, u32 out)
{
    s32 lo[3], hi[3];
    s32 *c = (s32 *)out, *a, *b, dx, dy, dz;
    MEM32(0x0607ED84) = (u32)lo;
    MEM32(0x0607ED88) = (u32)hi;
    lo[2] = 0x27100000;
    lo[1] = 0x27100000;
    lo[0] = 0x27100000;
    hi[2] = 0xD8F00000;
    hi[1] = 0xD8F00000;
    hi[0] = 0xD8F00000;
    s1st_15676();
    x044_bounds_add((u32)list);
    s1st_15650();
    a = (s32 *)MEM32(0x0607ED88);
    b = (s32 *)MEM32(0x0607ED84);
    c[0] = (a[0] + b[0]) / 2;
    c[1] = (a[1] + b[1]) / 2;
    c[2] = (a[2] + b[2]) / 2;
    dx = (a[0] - c[0]) >> 4;
    dy = (a[1] - c[1]) >> 4;
    dz = (a[2] - c[2]) >> 4;
    dx = s1st_mulfx(dx, dx);
    dy = s1st_mulfx(dy, dy);
    return s1st_sqrtfx((s1st_mulfx(dz, dz) + (dy + dx)) << 8);
}

/* (X014 0x06093D80) a point list's bounding box size; nothing calls it */
ORIG(0x0607B8B0) void x044_bound_size(s32 *list, s32 *out)
{
    s32 lo[3], hi[3];
    s32 *a, *b;
    MEM32(0x0607ED84) = (u32)lo;
    MEM32(0x0607ED88) = (u32)hi;
    lo[2] = 0x27100000;
    lo[1] = 0x27100000;
    lo[0] = 0x27100000;
    hi[2] = 0xD8F00000;
    hi[1] = 0xD8F00000;
    hi[0] = 0xD8F00000;
    s1st_15676();
    x044_bounds_add((u32)list);
    s1st_15650();
    a = (s32 *)MEM32(0x0607ED88);
    b = (s32 *)MEM32(0x0607ED84);
    out[0] = a[0] - b[0];
    a = (s32 *)MEM32(0x0607ED88);
    b = (s32 *)MEM32(0x0607ED84);
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

/* (X014 0x06093E08) a part's callback (x044_98448): its points into the bounds, through its own placement for parts
 * 48 and 0x81 */
ORIG(0x0607B938) void x044_bounds_cb(u8 *part)
{
    s32 mtx[12];
    u32 c;
    if (!MEM32(part + 4))
        return;
    c = part[0];
    if (c == 48 || c == 0x81) {
        s1st_15620();
        s1st_142CC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20));
        x044_quat_matrix(part + 24, mtx);
        s1st_C7F0(mtx);
        s1st_156F0(MEM32(part + 40), MEM32(part + 44), MEM32(part + 48));
        x044_bounds_add(MEM32(part + 4));
        s1st_15650();
    } else
        x044_bounds_add(MEM32(part + 4));
}

/* (X014 0x06093E8C) a model's bounding box size (its parts as placed) */
ORIG(0x0607B9BC) void x044_model_size(u8 *m, s32 *out)
{
    s32 lo[3], hi[3];
    s32 *a, *b;
    MEM32(0x0607ED84) = (u32)lo;
    MEM32(0x0607ED88) = (u32)hi;
    lo[2] = 0x27100000;
    lo[1] = 0x27100000;
    lo[0] = 0x27100000;
    hi[2] = 0xD8F00000;
    hi[1] = 0xD8F00000;
    hi[0] = 0xD8F00000;
    s1st_15676();
    x044_model_items_local(m, 0x0607B938);
    s1st_15650();
    a = (s32 *)MEM32(0x0607ED88);
    b = (s32 *)MEM32(0x0607ED84);
    out[0] = a[0] - b[0];
    a = (s32 *)MEM32(0x0607ED88);
    b = (s32 *)MEM32(0x0607ED84);
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

/* (X014 0x06093F18) a part's callback: point 9 into *0x0607ED8C, the others' points into the bounds (as
 * x044_bounds_cb) */
ORIG(0x0607BA48) void x044_bounds9_cb(u8 *part)
{
    s32 mtx[12];
    u32 c = part[0];
    if (c == 9) {
        s1st_09BCC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20), (s32 *)MEM32(0x0607ED8C));
        return;
    }
    if (!MEM32(part + 4))
        return;
    if (c == 48 || c == 0x81) {
        s1st_15620();
        s1st_142CC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20));
        x044_quat_matrix(part + 24, mtx);
        s1st_C7F0(mtx);
        s1st_156F0(MEM32(part + 40), MEM32(part + 44), MEM32(part + 48));
        x044_bounds_add(MEM32(part + 4));
        s1st_15650();
    } else
        x044_bounds_add(MEM32(part + 4));
}

/* (X014 0x06093FB8) a model's bounds (lo, hi) and point 9; zeros without a model */
ORIG(0x0607BAE8) void x044_model_bounds(u8 *m, s32 *lo, s32 *hi, s32 *p9)
{
    s32 *h;
    lo[2] = 0;
    lo[1] = 0;
    lo[0] = 0;
    hi[2] = 0;
    hi[1] = 0;
    hi[0] = 0;
    p9[2] = 0;
    p9[1] = 0;
    p9[0] = 0;
    if (!m || !MEM32(m + 16))
        return;
    MEM32(0x0607ED84) = (u32)lo;
    MEM32(0x0607ED88) = (u32)hi;
    MEM32(0x0607ED8C) = (u32)p9;
    lo[2] = 0x27100000;
    lo[1] = 0x27100000;
    lo[0] = 0x27100000;
    h = (s32 *)MEM32(0x0607ED88);
    h[2] = 0xD8F00000;
    h[1] = 0xD8F00000;
    h[0] = 0xD8F00000;
    s1st_15676();
    x044_model_items_local(m, 0x0607BA48);
    s1st_15650();
}

/* (X014 0x06094038) a part's callback: point 1 into *0x0607ED90, or point 9 while that is still zero */
ORIG(0x0607BB68) void x044_centre_cb(u8 *part)
{
    s32 *o;
    u32 c = part[0];
    if (c == 1)
        s1st_09BCC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20), (s32 *)MEM32(0x0607ED90));
    else if (c == 9) {
        o = (s32 *)MEM32(0x0607ED90);
        if (!o[0] && !o[1] && !o[2])
            s1st_09BCC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20), o);
    }
}

/* (X014 0x06094080, its export 29) a model's centre (point 1, else 9) as placed */
ORIG(0x0607BBB0) void x044_model_centre(u8 *m, s32 *out)
{
    out[2] = 0;
    out[1] = 0;
    out[0] = 0;
    if (!m || !MEM32(m + 16))
        return;
    MEM32(0x0607ED90) = (u32)out;
    s1st_15676();
    x044_model_items_local(m, 0x0607BB68);
    s1st_15650();
}

/* as X014 0x060940C8 */
ORIG(0x0607BBF8) void x044_model_pos(u8 *m, s32 x, s32 y, s32 z)
{
    if (m) {
        MEM32(m + 32) = x;
        MEM32(m + 36) = y;
        MEM32(m + 40) = z;
    }
}

/* as X014 0x060940D8 */
ORIG(0x0607BC08) void x044_model_scale(u8 *m, s32 x, s32 y, s32 z)
{
    if (m) {
        MEM32(m + 44) = x;
        MEM32(m + 48) = y;
        MEM32(m + 52) = z;
    }
}

/* as X014 0x060940E8 */
ORIG(0x0607BC18) void x044_model_turn(u8 *m, s32 x, s32 y, s32 z)
{
    if (m) {
        MEM16(m + 56) = (s16)x;
        MEM16(m + 58) = (s16)y;
        MEM16(m + 60) = (s16)z;
    }
}

/* (X014 0x06094108) a part's callback: the parts numbered *0x0607ED80 counted in *0x0607ED94 */
ORIG(0x0607BC38) void x044_count_cb(u8 *part)
{
    if (part[0] == MEM32(0x0607ED80))
        MEM16(0x0607ED94) = MEM16(0x0607ED94) + 1;
}

/* (X014 0x0609412C) a model's parts numbered k */
ORIG(0x0607BC5C) s32 x044_part_count(u8 *m, s32 k)
{
    MEM16(0x0607ED94) = 0;
    if (m && MEM32(m + 16)) {
        MEM32(0x0607ED80) = k;
        x044_model_items(m, 0x0607BC38);
    }
    return MEMS16(0x0607ED94);
}

/* (X014 0x06094164) outside VBlank's copy (*0x060FFC13 clear), 1ST's 0x060133CC */
ORIG(0x0607BC94) void x044_94164(void)
{
    if (!MEM8(0x060FFC13))
        s1st_133CC();
}

#ifdef PLATFORM_PC
/* wide ids phase 4 (46b, docs/PC_SIZES.md P9): the PC's effect slot tables, PC_SZ_FX_SPELL (65,536 s16) and PC_SZ_FX_SPECIAL (1,024 s16), filled
 * at each combat's start with what the Saturn's code answers for every id (the original table through the same wrap: (u8) id % 74, and
 * (u8) id % 37), so no id changes its block. pc_fx_slots_own = 1: the platform filled them (its data) and the game leaves them. */
static void x044_fx_fill(void)
{
    s16 *sp = (s16 *)PC_SZ_FX_SPELL, *sc = (s16 *)PC_SZ_FX_SPECIAL;
    u32 i, b;
    if (pc_fx_slots_own)
        return;
    for (i = 0; i < PC_SZ_FX_SPELL_N; i++) {
        b = (u8)i;
        sp[i] = ((s16 *)0x0607E9D4)[b % 74];
    }
    for (i = 0; i < PC_SZ_FX_SPECIAL_N; i++)
        sc[i] = ((s16 *)0x0607EA68)[(u8)i % 37];
}
#endif

/* (X014 0x06094184) the models' set-up: 1ST's 0x06013274 on the model work area (*0x0607DE4C, *0x0607DE48), the task
 * x044_94164, the part tables (x044_98768, x044_98A88), and eight 32-step colour ramps (grey, red, green, blue,
 * yellow, magenta, cyan, red) into colour RAM from 0x200 */
ORIG(0x0607BCB4) void x044_models_init(void)
{
    u16 *b = (u16 *)0x060AFC00;
    s32 i;
#ifdef PLATFORM_PC
    /* wide ids 47b (as X014 0x06094184): the colour records and the shade table in PC_SZ_* */
    x044_fx_fill();
    MEM32(0x0607DE4C) = PC_SZ_GOU_RECS;
    MEM32(0x0607DE48) = PC_SZ_GOU_SHADE;
    s1st_13274(MEM32(0x0607DE4C), 2 * pc_model_polys_now(), 0xFA00, MEM32(0x0607DE48));
#else
    s1st_13274(MEM32(0x0607DE4C), 0x400, 0xFA00, MEM32(0x0607DE48));
#endif
    s1st_task_add(0x0607BC94, 0);
    x044_parts_init();
    x044_items_init();
    for (i = 0; i <= 31; i++)
        b[i] = (i << 5) | 0x8000 | (i << 10) | i;
    for (i = 0; i <= 31; i++)
        b[32 + i] = i | 0x8000;
    for (i = 0; i <= 31; i++)
        b[64 + i] = (i << 5) | 0x8000;
    for (i = 0; i <= 31; i++)
        b[96 + i] = (i << 10) | 0x8000;
    for (i = 0; i <= 31; i++)
        b[128 + i] = (i << 5) | 0x8000 | i;
    for (i = 0; i <= 31; i++)
        b[160 + i] = (i << 10) | 0x8000 | i;
    for (i = 0; i <= 31; i++)
        b[192 + i] = (i << 10) | 0x8000 | (i << 5);
    for (i = 0; i <= 31; i++)
        b[224 + i] = i | 0x8000;
    s1st_145B4(0x060AFC00, 0x200, 0x100);
    s1st_C90C();
}

/* (X014 0x0609761C) the events of kind 6 (4 bytes each from the entry's +8: {frame, kind}, to -1) at or before an
 * animation's frame k; nothing calls it */
ORIG(0x0607BE28) s32 x044_events_before(u8 *m, s32 id, s32 k)
{
    u8 *e = x044_anim_find(m, id);
    s16 *v = e ? (s16 *)MEM32(e + 8) : 0;
    s32 n = 0;
    if (!m || !e || !v)
        return 0;
    for (k += x044_anim_first((s32)e); *v != -1; v += 2)
        if (v[1] == 6 && v[0] <= k)
            n++;
    return n;
}

/* (X014 0x0609768C) event number n (from 0) of kind in a model's animation id: its frame from the animation's first;
 * for kinds 4 and 5 when it has none, the model's own (+0x40, +0x42); 0 without */
ORIG(0x0607BE98) s32 x044_event_frame(u8 *m, s32 id, s32 kind, s32 n)
{
    u8 *e = x044_anim_find(m, id);
    s16 *v = e ? (s16 *)MEM32(e + 8) : 0;
    s32 f = 0;
    if (!m || !e || !v)
        return 0;
    f = -1;
    for (; *v != -1; v += 2)
        if (v[1] == kind) {
            f = v[0] - x044_anim_first((s32)e);
            if (!n)
                break;
            n--;
        }
    if (f == -1) {
        if (kind == 4 && MEM16(m + 64))
            f = MEMS16(m + 64) - x044_anim_first((s32)e);
        if (kind == 5 && MEM16(m + 66))
            f = MEMS16(m + 66) - x044_anim_first((s32)e);
    }
    if (f == -1)
        f = 0;
    return f;
}

/* (X014 0x06097758) the first event of kind in a model's animation: its frame */
ORIG(0x0607BF64) s32 x044_event_first(u8 *m, s32 id, s32 kind)
{
    return x044_event_frame(m, id, kind, 0);
}

/* (X014 0x0609776C) the events of kind in a model's animation (with the model's own for 4 and 5) */
ORIG(0x0607BF78) s32 x044_event_count(u8 *m, s32 id, s32 kind)
{
    u8 *e = x044_anim_find(m, id);
    s16 *v = e ? (s16 *)MEM32(e + 8) : 0;
    s32 n = 0;
    if (!m || !e || !v)
        return 0;
    for (; *v != -1; v += 2)
        if (v[1] == kind)
            n++;
    if (kind == 4 && MEM16(m + 64))
        n++;
    if (kind == 5 && MEM16(m + 66))
        n++;
    return n;
}

/* (X014 0x060977E8) the hits (events of kind 6) in a model's animation */
ORIG(0x0607BFF4) s32 x044_hit_count(u8 *m, s32 id)
{
    return x044_event_count(m, id, 6);
}

/* (X014 0x060977FC) a model's event flags (+0xE8-0xF3, +0xF8-0xFF) cleared */
ORIG(0x0607C008) void x044_events_clear(u8 *m)
{
    if (!m)
        return;
    m[0xE8] = 0;
    m[0xE9] = 0;
    m[0xEA] = 0;
    m[0xEB] = 0;
    m[0xEC] = 0;
    m[0xED] = 0;
    m[0xEE] = 0;
    m[0xEF] = 0;
    m[0xF0] = 0;
    m[0xF1] = 0;
    m[0xF2] = 0;
    m[0xF3] = 0;
    m[0xF8] = 0;
    m[0xF9] = 0;
    m[0xFA] = 0;
    m[0xFB] = 0;
    m[0xFC] = 0;
    m[0xFD] = 0;
    m[0xFE] = 0;
    m[0xFF] = 0;
}

/* (X014 0x060978A8) a model's frame counter (+0x6A) on by its direction (below 0: 0, nothing more) and the flags of
 * the events there: kinds 0-8 and 10 (+0xE8, +0xE9, +0xEC, +0xED, +0xEA, +0xEB, +0xEE, +0xEF, +0xF0, +0xF2), 22-29
 * (+0xF8-0xFF), a sound for the others with a high byte (+0xF3, +0x11A its low byte); kinds 4 and 5 also at the
 * model's own frames (+0x40, +0x42) */
ORIG(0x0607C0B4) void x044_anim_events(u8 *m)
{
    u8 *e = x044_anim_find(m, MEMS16(m + 102));
    s16 *v = e ? (s16 *)MEM32(e + 8) : 0;
    s32 f, k;
    if (!m || !e || !v)
        return;
    f = (s16)(MEM16(m + 106) + (s8)m[0x10C]);
    MEM16(m + 106) = f;
    if (f < 0) {
        MEM16(m + 106) = 0;
        return;
    }
    for (; *v != -1; v += 2) {
        if (v[0] != f)
            continue;
        k = v[1];
        if (k == 0)
            m[0xE8] = 1;
        else if (k == 1)
            m[0xE9] = 1;
        else if (k == 4)
            m[0xEA] = 1;
        else if (k == 5)
            m[0xEB] = 1;
        else if (k == 2)
            m[0xEC] = 1;
        else if (k == 3)
            m[0xED] = 1;
        else if (k == 6)
            m[0xEE] = 1;
        else if (k == 7)
            m[0xEF] = 1;
        else if (k == 8)
            m[0xF0] = 1;
        else if (k == 10)
            m[0xF2] = 1;
        else if (k == 22)
            m[0xF8] = 1;
        else if (k == 23)
            m[0xF9] = 1;
        else if (k == 24)
            m[0xFA] = 1;
        else if (k == 25)
            m[0xFB] = 1;
        else if (k == 26)
            m[0xFC] = 1;
        else if (k == 27)
            m[0xFD] = 1;
        else if (k == 28)
            m[0xFE] = 1;
        else if (k == 29)
            m[0xFF] = 1;
        else if (k & 0xFF00) {
            m[0xF3] = 1;
            MEM16(m + 0x11A) = (u8)v[1];
        }
    }
    if (MEM16(m + 64) && MEMS16(m + 64) == f)
        m[0xEA] = 1;
    if (MEM16(m + 66) && MEMS16(m + 66) == f)
        m[0xEB] = 1;
}

/* as X014 0x0608C73C */
ORIG(0x0607C264) void x044_cmd_none50(void)
{
}

/* (X014 0x06098218) a model record (448 bytes) cleared and its defaults set: shown, no animations, speeds and scale
 * 1, its own light none, playing forwards */
ORIG(0x0607C268) void x044_model_reset(u8 *m)
{
    u32 *w = (u32 *)m;
    u32 i;
    if (!m)
        return;
    for (i = 0; i <= 111; i++)
        *w++ = 0;
    m[0x106] = 1;
    MEM16(m + 102) = -1;
    MEM16(m + 104) = -1;
    MEM16(m + 108) = -1;
    MEM32(m + 84) = 0x10000;
    MEM32(m + 96) = 0x10000;
    MEM16(m + 0x118) = -1;
    m[0x10C] = 1;
    MEM32(m + 44) = 0x10000;
    MEM32(m + 48) = 0x10000;
    MEM32(m + 52) = 0x10000;
}

/* (X014 0x06098274) a part's callback: the part freed */
ORIG(0x0607C2C4) void x044_part_free_cb(u8 *p)
{
    x044_part_free(p);
}

/* (X014 0x06098288, its export 3) a model's effects ended and its parts freed */
ORIG(0x0607C2D8) void x044_model_free(u8 *m)
{
    if (!m)
        return;
    x044_fx_end_all(m, 0);
    x044_model_parts(m, 0x0607C2C4);
    MEM32(m + 16) = 0;
}

/* (X014 0x060982B8) fn on a part, its children and its later siblings */
ORIG(0x0607C308) void x044_parts_walk(u8 *p, u32 fn)
{
    ((void (*)(u8 *))fn)(p);
    if (MEM32(p + 4))
        x044_parts_walk((u8 *)MEM32(p + 4), fn);
    if (MEM32(p + 8))
        x044_parts_walk((u8 *)MEM32(p + 8), fn);
}

/* (X014 0x060982E8, its export 7) fn on every part of a model */
ORIG(0x0607C338) void x044_model_parts(u8 *m, u32 fn)
{
    if (m && MEM32(m + 16) && fn)
        x044_parts_walk((u8 *)MEM32(m + 16), fn);
}

/* (X014 0x06098308) fn on each item of a part, its children's and its later siblings' */
ORIG(0x0607C358) void x044_items_walk(u8 *p, u32 fn)
{
    u8 *it;
    for (it = (u8 *)MEM32(p + 12); it; it = (u8 *)MEM32(it + 8))
        ((void (*)(u8 *))fn)(it);
    if (MEM32(p + 4))
        x044_items_walk((u8 *)MEM32(p + 4), fn);
    if (MEM32(p + 8))
        x044_items_walk((u8 *)MEM32(p + 8), fn);
}

/* (X014 0x0609834C, its export 8) fn on every item of a model */
ORIG(0x0607C39C) void x044_model_items(u8 *m, u32 fn)
{
    if (m && MEM32(m + 16) && fn)
        x044_items_walk((u8 *)MEM32(m + 16), fn);
}

/* (X014 0x0609836C) fn on each item of a part as placed (its position, turn and scale applied; nothing of it or its
 * children with a scale of 0), its children's and its later siblings' */
ORIG(0x0607C3BC) void x044_items_walk_placed(u8 *p, u32 fn)
{
    s32 mtx[12];
    u8 *it;
    if (MEM32(p + 56) && MEM32(p + 60) && MEM32(p + 64)) {
        s1st_15620();
        s1st_142CC(MEM32(p + 16), MEM32(p + 20), MEM32(p + 24));
        x044_quat_matrix(p + 96, mtx);
        s1st_C7F0(mtx);
        s1st_156F0(MEM32(p + 56), MEM32(p + 60), MEM32(p + 64));
        for (it = (u8 *)MEM32(p + 12); it; it = (u8 *)MEM32(it + 8))
            ((void (*)(u8 *))fn)(it);
        if (MEM32(p + 4))
            x044_items_walk_placed((u8 *)MEM32(p + 4), fn);
        s1st_15650();
    }
    if (MEM32(p + 8))
        x044_items_walk_placed((u8 *)MEM32(p + 8), fn);
}

/* (X014 0x06098410, its export 9) fn on every item of a model as placed, the model's own placement first */
ORIG(0x0607C460) void x044_model_items_placed(u8 *m, u32 fn)
{
    if (m && MEM32(m + 16) && fn) {
        x044_model_matrix(m);
        x044_items_walk_placed((u8 *)MEM32(m + 16), fn);
    }
}

/* (X014 0x06098448, its export 10) the same without the model's own placement */
ORIG(0x0607C498) void x044_model_items_local(u8 *m, u32 fn)
{
    if (m && MEM32(m + 16) && fn)
        x044_items_walk_placed((u8 *)MEM32(m + 16), fn);
}

/* (X014 0x06098468) a model's effect running fn (0: any), 0 for none */
ORIG(0x0607C4B8) u8 *x044_fx_find(u8 *m, u32 fn)
{
    u8 *r = (u8 *)MEM32(0x0607DE54);
    s32 i;
    for (i = 0; i <= 31; i++, r += 40)
        if (MEM32(r + 4) && MEM32(r) == (u32)m && (!fn || MEM32(r + 4) == fn))
            return r;
    return 0;
}

/* (X014 0x060984B0) a free record, or 0 with "Empty PC_FUNC Work" on the debug screen */
ORIG(0x0607C500) u8 *x044_fx_free(void)
{
    u8 *r = (u8 *)MEM32(0x0607DE54), *f = 0;
    s32 i;
    for (i = 0; i <= 31; i++, r += 40)
        if (!MEM32(r + 4)) {
            f = r;
            break;
        }
    if (!f)
        s1st_debug_print(0x0607C4EC, 10, 27);
    return f;
}

/* (X014 0x060984F4) a record cleared and given its model and step, state 1 */
ORIG(0x0607C544) void x044_fx_init(u8 *r, u8 *m, u32 fn)
{
    u32 *w = (u32 *)r;
    u32 i;
    if (!r)
        return;
    for (i = 0; i <= 9; i++)
        *w++ = 0;
    MEM32(r) = (u32)m;
    MEM32(r + 4) = fn;
    MEM16(r + 8) = 1;
}

/* (X014 0x0609851C, its export 57) a model's effect fn started (the one running when there is one); its record */
ORIG(0x0607C56C) u8 *x044_fx_attach(u8 *m, u32 fn)
{
    u8 *r = x044_fx_find(m, fn);
    if (r)
        return r;
    r = x044_fx_free();
    x044_fx_init(r, m, fn);
    return r;
}

/* (X014 0x0609855C, its export 58) an effect ended */
ORIG(0x0607C5AC) void x044_fx_end(u32 r)
{
    if (r)
        MEM32(r + 4) = 0;
}

/* (X014 0x06098568, its export 59) a model's effects running fn (0: all) ended */
ORIG(0x0607C5B8) void x044_fx_end_all(u8 *m, u32 fn)
{
    u8 *r;
    while ((r = x044_fx_find(m, fn)))
        x044_fx_end((u32)r);
}

/* (X014 0x060985A0) the effects' frame: each waiting one counts down, each running one's step called (record,
 * model), its frames counted */
ORIG(0x0607C5F0) void x044_fx_step(void)
{
    u8 *r = (u8 *)MEM32(0x0607DE54);
    s32 i;
    for (i = 0; i <= 31; i++, r += 40) {
        u32 fn = MEM32(r + 4);
        if (!fn || !MEM32(r))
            continue;
        if (MEMS16(r + 12))
            MEM16(r + 12) = MEM16(r + 12) - 1;
        else if (MEM16(r + 8)) {
            ((void (*)(u8 *, u8 *))fn)(r, (u8 *)MEM32(r));
            MEM16(r + 14) = MEM16(r + 14) + 1;
        }
    }
}

/* (X014 0x0609860C) all effects ended */
ORIG(0x0607C65C) void x044_fx_clear(void)
{
    s32 i;
    for (i = 0; i <= 31; i++)
        MEM32(MEM32(0x0607DE54) + i * 40 + 4) = 0;
}

/* (X014 0x0609862C) the part records in use (the debug display's count) */
ORIG(0x0607C67C) s32 x044_parts_used(void)
{
    u8 *p = (u8 *)MEM32(0x0607DE58);
    s32 n = 0, i;
    for (i = 0; i <= 109; i++, p += 0xA4)
        if ((s8)p[0] != -1)
            n++;
    return n;
}

/* (X014 0x06098668) a free part record, or 0 with "Empty USR_OBJ Work" on the debug screen */
ORIG(0x0607C6B8) u8 *x044_part_alloc(void)
{
    u8 *p = (u8 *)MEM32(0x0607DE58), *f = 0;
    s32 i;
    for (i = 0; i <= 109; i++, p += 0xA4)
        if ((s8)p[0] == -1) {
            f = p;
            break;
        }
    if (!f)
        s1st_debug_print(0x0607C6A4, 10, 27);
    return f;
}

/* (X014 0x060986B0) a part record set up: cleared, number 0, scale 1, no child or sibling */
ORIG(0x0607C700) void x044_part_init(u8 *p)
{
    u32 *w = (u32 *)p;
    u32 i;
    if (!p)
        return;
    for (i = 0; i <= 40; i++)
        *w++ = 0;
    p[0] = 0;
    MEM32(p + 56) = 0x10000;
    MEM32(p + 60) = 0x10000;
    MEM32(p + 64) = 0x10000;
    MEM32(p + 4) = 0;
    MEM32(p + 8) = 0;
}

/* (X014 0x060986E8) a new part */
ORIG(0x0607C738) u8 *x044_part_new(void)
{
    u8 *p = x044_part_alloc();
    x044_part_init(p);
    return p;
}

/* (X014 0x0609870C) a part made p's first child (the old first one made the new part's) */
ORIG(0x0607C75C) u8 *x044_part_child(u8 *p)
{
    u8 *c = x044_part_new();
    if (c) {
        MEM32(c + 4) = MEM32(p + 4);
        MEM32(p + 4) = (u32)c;
    }
    return c;
}

/* (X014 0x0609872C) a part made p's next sibling */
ORIG(0x0607C77C) u8 *x044_part_sibling(u8 *p)
{
    u8 *c = x044_part_new();
    if (c) {
        MEM32(c + 8) = MEM32(p + 8);
        MEM32(p + 8) = (u32)c;
    }
    return c;
}

/* (X014 0x0609874C) a part record freed, its items too */
ORIG(0x0607C79C) void x044_part_free(u8 *p)
{
    if (p) {
        p[0] = 0xFF;
        x044_items_free(p);
    }
}

/* (X014 0x06098768) all part records free */
ORIG(0x0607C7B8) void x044_parts_init(void)
{
    s32 i;
    for (i = 0; i <= 109; i++)
        MEM8(MEM32(0x0607DE58) + i * 0xA4) = 0xFF;
}

/* (X014 0x0609878C) a point of the current matrix's space in world space (through the camera's inverse, 0x06023A30) */
ORIG(0x0607C7DC) void x044_point_world(s32 x, s32 y, s32 z, s32 *out)
{
    s32 mtx[12];
    s1st_0A274(mtx);
    s1st_CC60(0x06023A30);
    s1st_C7F0(mtx);
    s1st_09BCC(x, y, z, out);
}

/* (X014 0x060987E4) the near hand's swing (its item; *0x0607ED98: the four corners of the trail): where the hand was
 * (its +0x28, now too at frame 0) and is, a beam (colour ramp +0x34) between this hand's and the far hand's every
 * other frame while on (*0x0607EECC the alternation) */
ORIG(0x0607C834) void x044_hand_near(u8 *it, s32 on, s32 n)
{
    s32 v[3];
    s1st_15620();
    x044_point_world(0, 0, 0, v);
    s1st_15650();
    if (!n) {
        MEM32(it + 40) = v[0];
        MEM32(it + 44) = v[1];
        MEM32(it + 48) = v[2];
    }
    MEM32(0x0607ED98) = MEM32(it + 40);
    MEM32(0x0607ED98 + 4) = MEM32(it + 44);
    MEM32(0x0607ED98 + 8) = MEM32(it + 48);
    MEM32(0x0607ED98 + 12) = v[0];
    MEM32(0x0607ED98 + 16) = v[1];
    MEM32(0x0607ED98 + 20) = v[2];
    MEM32(it + 40) = v[0];
    MEM32(it + 44) = v[1];
    MEM32(it + 48) = v[2];
    if (on) {
        if (MEM8(0x0607EECC)) {
            MEM8(0x0607EECC) = 0;
            x044_beam_new(MEM32(it + 52), (s32 *)0x0607ED98, (s32 *)(0x0607ED98 + 12), (s32 *)(0x0607ED98 + 24),
                          (s32 *)(0x0607ED98 + 36));
        } else
            MEM8(0x0607EECC) = 1;
    }
}

/* (X014 0x06098890) the far hand's (the trail's other two corners) */
ORIG(0x0607C8E0) void x044_hand_far(u8 *it, s32 on, s32 n)
{
    s32 v[3];
    s1st_15620();
    x044_point_world(0, 0, 0, v);
    s1st_15650();
    if (!n) {
        MEM32(it + 40) = v[0];
        MEM32(it + 44) = v[1];
        MEM32(it + 48) = v[2];
    }
    MEM32(0x0607ED98 + 36) = MEM32(it + 40);
    MEM32(0x0607ED98 + 40) = MEM32(it + 44);
    MEM32(0x0607ED98 + 44) = MEM32(it + 48);
    MEM32(0x0607ED98 + 24) = v[0];
    MEM32(0x0607ED98 + 28) = v[1];
    MEM32(0x0607ED98 + 32) = v[2];
    MEM32(it + 40) = v[0];
    MEM32(it + 44) = v[1];
    MEM32(it + 48) = v[2];
    if (on) {
        if (MEM8(0x0607EECC)) {
            MEM8(0x0607EECC) = 0;
            x044_beam_new(MEM32(it + 52), (s32 *)0x0607ED98, (s32 *)(0x0607ED98 + 12), (s32 *)(0x0607ED98 + 24),
                          (s32 *)(0x0607ED98 + 36));
        } else
            MEM8(0x0607EECC) = 1;
    }
}

/* (X014 0x0609893C) the items in use (the debug display's count) */
ORIG(0x0607C98C) s32 x044_items_used(void)
{
    u8 *p = (u8 *)MEM32(0x0607DE5C);
    s32 n = 0, i;
    for (i = 0; i <= 0x91; i++, p += 56)
        if (p[0] != 0xFF)
            n++;
    return n;
}

/* (X014 0x06098978) a free item record, or 0 with "Empty PART Work" on the debug screen */
ORIG(0x0607C9C8) u8 *x044_item_alloc(void)
{
    u8 *p = (u8 *)MEM32(0x0607DE5C), *f = 0;
    s32 i;
    for (i = 0; i <= 0x91; i++, p += 56)
        if (p[0] == 0xFF) {
            f = p;
            break;
        }
    if (!f)
        s1st_debug_print(0x0607C9B8, 10, 27);
    return f;
}

/* (X014 0x060989C4) an item set up: cleared, its polygon list and number, scale x 1 */
ORIG(0x0607CA14) void x044_item_init(u8 *it, u32 list, s32 k)
{
    u32 *w = (u32 *)it;
    u32 i;
    if (!it)
        return;
    for (i = 0; i <= 13; i++)
        *w++ = 0;
    MEM32(it + 36) = 0x10000;
    MEM32(it + 4) = list;
    it[0] = k;
    MEM16(it + 2) = -1;
}

/* (X014 0x060989F4) a new item */
ORIG(0x0607CA44) u8 *x044_item_new(u32 list, s32 k)
{
    u8 *it = x044_item_alloc();
    x044_item_init(it, list, k);
    return it;
}

/* (X014 0x06098A24) an item added to a part (first on its list) */
ORIG(0x0607CA74) u8 *x044_item_add(u8 *p, u32 list, u32 k)
{
    u8 *it;
    if (!p)
        return 0;
    it = x044_item_new(list, k);
#if OPT_FIX_PARTS_POOL
    if (!it)
        return 0;       /* pool full: no store through a null record, the list head kept */
#endif
    MEM32(it + 8) = MEM32(p + 12);
    MEM32(p + 12) = (u32)it;
    return it;
}

/* (X014 0x06098A4C) an item record freed */
ORIG(0x0607CA9C) void x044_item_free(u8 *it)
{
    if (it)
        it[0] = 0xFF;
}

/* (X014 0x06098A58) a part's items freed */
ORIG(0x0607CAA8) void x044_items_free(u8 *p)
{
    u32 it;
    if (!p || !MEM32(p + 12))
        return;
    it = MEM32(p + 12);
    do {
        x044_item_free((u8 *)it);
        it = MEM32(MEM32(p + 12) + 8);
        MEM32(p + 12) = it;
    } while (it);
}

/* (X014 0x06098A88) all item records free */
ORIG(0x0607CAD8) void x044_items_init(void)
{
    s32 i;
    for (i = 0; i <= 0x91; i++)
        MEM8(MEM32(0x0607DE5C) + i * 56) = 0xFF;
}

/* (X014 0x06098AA8) colour ramp k (the table at 0x0607E220) */
ORIG(0x0607CAF8) u16 *x044_ramp_of(s32 k)
{
    return (u16 *)MEM32(0x0607E220 + k * 4);
}

/* (X014 0x06098AB8, its export 31) colour ramp k set */
ORIG(0x0607CB08) void x044_ramp_set(s32 k, u32 v)
{
    MEM32(0x0607E220 + k * 4) = v;
}

/* (X014 0x06098AC8, its export 73) a unit's model: a character's by its id, class tier (X002 export 37) and X002
 * export 64 (0-3); a monster's 0x2000 + its kind's (x044_monster_model; 0 past the table), four of them on other
 * models; -1 for none */
ORIG(0x0607CB18) s32 x044_model_of_unit(s32 unit)
{
    s32 t, v, id;
    if (unit == -1)
        return -1;
    if (!(unit & 0x80)) {
        t = x002_tier(unit);
        v = x002_export64(unit);
        if (v > 3)
            v = 0;
        if (unit > 59)
            unit = 0;
        return unit * 16 + t * 4 + v;
    }
    id = x044_monster_model(MON_ID(s3_unit_record(unit)));
    if (id >= x044_monster_models())
        id = 0;
    id |= 0x2000;
    if (id == 0x2070)
        id = 0x2F4;
    if (id == 0x2080)
        id = 0x2A4;
    if (id == 0x209C)
        id = 0x384;
    if (id == 0x20A7)
        id = 0x324;
    return id;
}

/* (X014 0x06098B90) a model's pack (id / 16; -1 for a file of its own) */
ORIG(0x0607CBE0) s32 x044_pack_of(s32 id)
{
    if (id > 0x1FFF)
        return -1;
    return id / 16;
}

/* (X014 0x06098BB4, its export 81) a model's pose for the weapon item k (the table at 0x0607E2E4: {pack, item,
 * pose}, 6 bytes each): 1 for a file of its own, else the table's or (not there) 1 with a weapon, 0 without */
ORIG(0x0607CC04) s32 x044_weapon_pose(s32 id, s32 k)
{
    s16 *e;
    s32 pk, r = 0;
    if (id == -1)
        return 0;
    if (id > 0x1FFF)
        return 1;
    pk = x044_pack_of(id);
    if (k)
        r = 1;
    for (e = (s16 *)0x0607E2E4; e[0] != -1; e += 3)
        if (e[0] == pk && e[1] == k)
            return e[2];
    return r;
}

/* (X014 0x06098C24, its export 86) a pack's record (12 bytes at 0x0607E304: {file, entry size, entries' mask}; the
 * first for -1, 0x80 on, or empty) */
ORIG(0x0607CC74) u32 *x044_pack(s32 n)
{
    u8 *e;
    if (n == -1)
        n = 0;
    if (n & 0x80)
        n = 0;
    e = (u8 *)0x0607E304 + n * 12;
    if (!MEM32(e + 8))
        e = (u8 *)0x0607E304;
    return (u32 *)e;
}

/* (X014 0x06098C58) a model's entry in its pack: the entries present before it (0 when it isn't) */
ORIG(0x0607CCA8) s32 x044_pack_entry(s32 id)
{
    u32 *pk = x044_pack(id / 16);
    s32 k = id & 15, n = 0, i;
    u32 b, mask;
    if (!(pk[2] & s1st_shl(1, k)))
        return 0;
    mask = pk[2];
    for (i = 0, b = 1; i < k; i++, b += b)
        if (mask & b)
            n++;
    return n;
}

/* (X014 0x06098CC4, its export 74) a model's file: its pack's, or its own (id - 0x1CAD); one of 10 bytes or less is
 * 0x396 (-1 with debug flag 0x120) */
ORIG(0x0607CD14) s32 x044_model_file(s32 id)
{
    s32 f;
    if (id == -1)
        return -1;
    if (id <= 0x1FFF)
        f = x044_pack(id / 16)[0];
    else
        f = id + (s32)0xFFFFE353;
    if (x044_file_size(f) > 10)
        return f;
    if (x002_flag(0x120))
        return -1;
    return 0x396;
}

/* (X014 0x06098D34, its export 75) */
ORIG(0x0607CD84) s32 x044_const_3B0(void)
{
    return 0x3B0;
}

/* (X014 0x06098D3C, its export 76) the monster models (files 0x353-0x424) */
ORIG(0x0607CD8C) s32 x044_monster_models(void)
{
    return 0x425 - 0x353;
}

/* (X014 0x06098D50) a unit's attack animation of kind k (the table at 0x0607E5C8, 122 entries {unit (-1 any), k,
 * animation}); else 0x60 when the model has it, else 0x30 */
ORIG(0x0607CDA0) s32 x044_attack_anim(u8 *m, s32 k)
{
    u8 *e;
    s32 r, i;
    if (!m)
        return -1;
    r = x044_anim_find(m, 0x60) ? 0x60 : 0x30;
    for (i = 0, e = (u8 *)0x0607E5C8; i <= 121; i++, e += 4)
        if ((MEMS16(e) == -1 || MEMS16(e) == MEMS16(m + 68)) && e[2] == (u32)k)
            return e[3];
    return r;
}

/* (X014 0x06098DBC) a value for a model (its own id from 0x2000, else its unit) and a, b (99 any) from the table at
 * 0x0607E7B0 (5 entries {key (-1 any), a, b, value}); 64 when none matches, -1 without a model */
ORIG(0x0607CE0C) s32 x044_model_param(u8 *m, s32 a, s32 b)
{
    u8 *e;
    s32 key, i;
    if (!m)
        return -1;
    key = MEMS16(m + 70) > 0x1FFF ? MEMS16(m + 70) : MEMS16(m + 68);
    for (i = 0, e = (u8 *)0x0607E7B0; i <= 4; i++, e += 6)
        if ((MEMS16(e) == -1 || MEMS16(e) == key) && e[2] == (u32)a && (e[3] == 99 || e[3] == (u32)b))
            return MEMS16(e + 4);
    return 64;
}

/* (X014 0x06098E3C, its export 80) a target's miss kind: 1 for the characters listed at 0x0607E7CE and the monsters
 * at 0x0607E800, 2 for the models 0x203F, 0x2041 and 0x203B, else 0 */
ORIG(0x0607CE8C) s32 x044_miss_kind(s32 unit)
{
    s16 *e;
    s32 id, r = 0;
    if (unit == -1)
        return 0;
    if (!(unit & 0x80)) {
        for (e = (s16 *)0x0607E7CE; *e != -1; e++)
            if (*e == unit)
                return 1;
        return 0;
    }
#if OPT_WIDE_MONSTER_IDS
    /* X014's branch: the look row's miss kind (the writer worked out the list and the three special models) */
    {
        const MonLook *l = mon_look_row(MON_ID(s3_unit_record(unit)));
        if (l && l->miss != 0xFF) return l->miss;
    }
#endif
    id = x044_model_of_unit(unit);
    for (e = (s16 *)0x0607E800; *e != -1; e++)
        if ((s16)(*e | 0x2000) == id) {
            r = 1;
            break;
        }
    if (id == 0x203F)
        r = 2;
    if (id == 0x2041)
        r = 2;
    if (id == 0x203B)
        r = 2;
    return r;
}

/* (X014 0x06098EE0) a model's scale (by its own id from 0x2000, else its unit; the table at 0x0607E868 {key, scale}
 * to -1); 1 */
ORIG(0x0607CF30) s32 x044_model_scale_of(u8 *m)
{
    s32 *e;
    s32 key;
    if (!m)
        return 0x10000;
    key = MEMS16(m + 70) > 0x1FFF ? MEMS16(m + 70) : MEMS16(m + 68);
#if OPT_WIDE_MONSTER_IDS
    /* X014's branch: a monster model (0x2000 | model): the look row of a type that uses it (the scale column; 0: not derived) */
    if (key > 0x1FFF && key < 0x4000) {
        const MonLook *l = mon_look_of_model((u16)(key & 0x1FFF));
        if (l && l->scale) return l->scale;
    }
#endif
    for (e = (s32 *)0x0607E868; e[0] != -1; e += 2)
        if (e[0] == key)
            return e[1];
    return 0x10000;
}

/* (X014 0x06098F28, its export 78) a spell's or special's EFFECT.BIN slot: entry k of the 74 at 0x0607E9D4, or with
 * 0x8000 of the 37 at 0x0607EA68 (k's low byte, wrapped) */
ORIG(0x0607CF78) s32 x044_effect_slot(s32 k)
{
    u32 b = (u8)k;
#ifdef PLATFORM_PC
    /* OPT_WIDE_SPELLS: as x014_effect_slot (this module has no PD's 78: from 74 up the PC's table) */
    if (OPT(WIDE_SPELLS) && !(k & 0x8000)) {
        b = pc_spell_fx_id(k);
        if (b >= 74u) return ((s16 *)PC_SZ_FX_SPELL)[b];
    }
#endif
    if (!(k & 0x8000))
        return ((s16 *)0x0607E9D4)[b % 74];
#ifdef PLATFORM_PC
    /* as x014_effect_slot: from 37 up the PC's table, PC_SZ_FX_SPECIAL[k & 0x3FF] */
    if ((k & 0x3FF) >= 37)
        return ((s16 *)PC_SZ_FX_SPECIAL)[k & 0x3FF];
#endif
    return ((s16 *)0x0607EA68)[b % 37];
}

/* (X014 0x06098F94, its export 79) */
ORIG(0x0607CFE4) s32 x044_const_74(void)
{
    return 74;
}

/* (X014 0x06098F98, its export 85) a spell's or special's EFFECT.BIN slot is 38 */
ORIG(0x0607CFE8) s32 x044_effect_slot_is38(s32 k)
{
    return x044_effect_slot(k) == 38;
}

/* (X014 0x06098FB4) the aura's polygons: a 7 x 12 band of quads on a 8 x 12 grid of points (list +8, attributes
 * +0x10), lit from ring 2 on, ring 4's hidden */
ORIG(0x0607D004) void x044_aura_polys(u32 unused, u32 list)
{
    s32 j, i, n, base;
    u8 *pl, *a;
    for (j = 0, base = 0; j <= 6; j++, base += 12)
        for (i = 0; i <= 11; i++) {
            n = base + i;
            pl = (u8 *)MEM32(list + 8) + n * 20;
            MEM16(pl + 12) = base + i % 12;
            MEM16(pl + 14) = base + (i + 1) % 12;
            MEM16(pl + 16) = base + (i + 1) % 12 + 12;
            MEM16(pl + 18) = base + i % 12 + 12;
            a = (u8 *)MEM32(list + 16) + n * 12;
            a[0] = 1;
            if (j > 1)
                a[1] = (a[1] & 0xFC) | 1;
            if (i == 4)
                a[1] = 127;
        }
}

/* (X014 0x0609909C) the aura's points for a model (8 rings of 12 into list's points, through its scale +0x1B4): each
 * ring higher and wider, wavering with the frame counter */
ORIG(0x0607D0EC) void x044_aura_points(u8 *m, u32 *list)
{
    s32 j, i, r, up, tri, fr, ang = 0, ph = 0, w = 0;
    s32 y, x;
    fr = MEM32(0x060214CC) >> 1;
    s1st_15676();
    s1st_156F0(0x10000, 0x10000, 0x8000);
    s1st_156F0(MEM32(m + 0x1B4), MEM32(m + 0x1B8), MEM32(m + 0x1BC));
    s1st_09ADC((s16)0xB000);
    for (j = 0; j <= 7; j++, w += 0x3333) {
        r = j * j * 0x1C28 + 0x3CCCC;
        for (i = 0, ang = 0; i <= 11; i++, ang += 0x2AAA) {
            tri = i > 5 ? 11 - i : i;
            y = j * 0x1E666 + s1st_mulfx(w + 0x8000, s1st_sin((s16)ang));
            if (j)
                y += s1st_mulfx(0xB333, s1st_057E0((s16)(fr * 0x444 + tri * 0x5555)));
            x = s1st_mulfx(w, s1st_057E0((s16)(fr * 0xAAA + tri * 0xAAAA + ph)));
            s1st_09BCC(r + x, y, 0, (s32 *)(list[0] + (j * 12 + i) * 12));
            s1st_09ADC(0x1555);
        }
        ph += 0x2000;
    }
    s1st_15650();
}

/* (X014 0x06099218) the second aura's polygons: a 7 x 32 band of quads on a 8 x 32 grid of points, all lit by the
 * model's light */
ORIG(0x0607D268) void x044_aura2_polys(u32 unused, u32 list)
{
    s32 j, i, n, base;
    u8 *pl, *a;
    for (j = 0, base = 0; j <= 6; j++, base += 32)
        for (i = 0; i <= 31; i++) {
            n = base + i;
            pl = (u8 *)MEM32(list + 8) + n * 20;
            MEM16(pl + 12) = base + i % 32;
            MEM16(pl + 14) = base + (i + 1) % 32;
            MEM16(pl + 16) = base + (i + 1) % 32 + 32;
            MEM16(pl + 18) = base + i % 32 + 32;
            a = (u8 *)MEM32(list + 16) + n * 12;
            a[0] = 1;
            a[1] = (a[1] & 0xFC) | 2;
        }
}

/* (X014 0x060992E4) the second aura's points (8 rings of 32), as x044_aura_points with its own spacing */
ORIG(0x0607D334) void x044_aura2_points(u8 *m, u32 *list)
{
    s32 j, i, r, tri, fr, ang, ph = 0, w = 0, base = 0;
    s32 y, x;
    fr = MEM32(0x060214CC) >> 1;
    s1st_15676();
    s1st_156F0(0x10000, 0x10000, 0x8000);
    s1st_156F0(MEM32(m + 0x1B4), MEM32(m + 0x1B8), MEM32(m + 0x1BC));
    s1st_09ADC((s16)0xB000);
    for (j = 0; j <= 7; j++, w += 0x3333) {
        r = j * j * 0x147A + 0x70000;
        for (i = 0, ang = 0; i <= 31; i++, ang += 0x1000) {
            tri = i > 15 ? 31 - i : i;
            y = j * 0x2B333 + s1st_mulfx(w + 0x8000, s1st_sin((s16)ang));
            if (j)
                y += s1st_mulfx(0xB333, s1st_057E0((s16)(fr * 0x444 + (tri << 13))));
            x = s1st_mulfx(w, s1st_057E0((s16)(fr * 0xAAA + (tri << 14) + ph)));
            s1st_09BCC(r + x, y, 0, (s32 *)(list[0] + (base + i) * 12));
            s1st_09ADC(0x800);
        }
        base += 32;
        ph += 0x2000;
    }
    s1st_15650();
}

/* (X014 0x06099464) a polygon list's normals from each polygon's first three points */
ORIG(0x0607D4B4) void x044_list_normals(u32 *list)
{
    u32 pts = list[0], i;
    u8 *pl = (u8 *)list[2];
    for (i = 0; i < list[3]; i++, pl += 20)
        s1st_0CD64(pts + MEM16(pl + 12) * 12, pts + MEM16(pl + 14) * 12, pts + MEM16(pl + 16) * 12, (u32)pl);
}

/* (X014 0x060994E4) a polygon list's point normals (16-bit, 6 bytes each into +0x14): each the sum of its polygons'
 * normals made unit length, / 16 */
ORIG(0x0607D534) void x044_list_point_normals(u32 *list)
{
    s32 sx, sy, sz, len, xx, yy;
    u32 k, i;
    u8 *pl;
    s16 *o = (s16 *)list[5];
    for (k = 0; k < list[1]; o += 3) {
        sx = 0;
        sy = 0;
        sz = 0;
        for (i = 0, pl = (u8 *)list[2]; i < list[3]; i++, pl += 20)
            if (MEM16(pl + 12) == k || MEM16(pl + 14) == k || MEM16(pl + 16) == k || MEM16(pl + 18) == k) {
                sx += MEM32(pl);
                sy += MEM32(pl + 4);
                sz += MEM32(pl + 8);
            }
        xx = s1st_mulfx(sx, sx);
        yy = s1st_mulfx(sy, sy);
        len = s1st_sqrtfx(xx + yy + s1st_mulfx(sz, sz));
        k++;
        o[0] = s1st_divfx(len, sx) >> 4;
        o[1] = s1st_divfx(len, sy) >> 4;
        o[2] = s1st_divfx(len, sz) >> 4;
    }
}

/* (X014 0x060995F4) an item's callback: a placed item (48) made 0x81, its scale moved into *0x0607EDC8 and made 1 */
ORIG(0x0607D644) void x044_aura_item_cb(u8 *it)
{
    if (it[0] != 48)
        return;
    it[0] = 0x81;
    MEM32(MEM32(0x0607EDC8)) = MEM32(it + 40);
    MEM32(MEM32(0x0607EDC8) + 4) = MEM32(it + 44);
    MEM32(MEM32(0x0607EDC8) + 8) = MEM32(it + 48);
    MEM32(it + 40) = 0x10000;
    MEM32(it + 44) = 0x10000;
    MEM32(it + 48) = 0x10000;
}

/* (X014 0x06099628) a ghostly model's aura set up (+0x10A 1 or 2; its variant 1's polygon list): its placed item's
 * scale kept in +0x1B4, the band's polygons built, the normals due (+0x10E) */
ORIG(0x0607D678) void x044_aura_init(u8 *m)
{
    u32 l;
    if (!m)
        return;
    l = ((u32 *)*(u32 *)MEM32(m))[1];
    if (l == 0xFFFFFFFF)
        return;
    MEM32(0x0607EDC8) = (u32)(m + 0x1B4);
    x044_model_items(m, 0x0607D644);
    if ((s8)m[0x10A] == 1)
        x044_aura_polys((u32)m, l);
    else if ((s8)m[0x10A] == 2)
        x044_aura2_polys((u32)m, l);
    m[0x10E] = 1;
}

/* (X014 0x06099698) a ghostly model's aura's frame: its points moved, the normals made the first time */
ORIG(0x0607D6E8) void x044_aura_step(u8 *m)
{
    u32 l;
    if (!m)
        return;
    l = ((u32 *)*(u32 *)MEM32(m))[1];
    if (l == 0xFFFFFFFF)
        return;
    if ((s8)m[0x10A] == 1)
        x044_aura_points(m, (u32 *)l);
    else if ((s8)m[0x10A] == 2)
        x044_aura2_points(m, (u32 *)l);
    if (m[0x10E]) {
        m[0x10E] = 0;
        x044_list_normals((u32 *)l);
        x044_list_point_normals((u32 *)l);
    }
}

/* (X014 0x06099708) a quaternion's length squared (16.16), the divider started on 2 / it (its quotient read at
 * 0xFFFFFF14 after), the matrix's translation cleared */
ORIG(0x0607D758) s32 x044_quat_len2(s32 *q, s32 *mtx)
{
    s32 n = (s32)(((long long)q[0] * q[0] + (long long)q[1] * q[1] + (long long)q[2] * q[2] +
                   (long long)q[3] * q[3]) >> 16);
    MEM32(0xFFFFFF10) = 2;
    MEM32(0xFFFFFF00) = n;
    MEM32(0xFFFFFF14) = 0;
    mtx[9] = 0;
    mtx[10] = 0;
    mtx[11] = 0;
    return n;
}

/* (X014 0x06099D24) an animation unpacked (src: {samples, the bit stream's offset}, then 16-bit raw values): two
 * channels taking turns, each sample a raw value, or after a value below 0x249 a code from the bit stream (ones,
 * each adding 3 bits and 8 x the base + 1, a zero, the bits); zigzag-decoded and added to the channel's prediction
 * (2 x its last less the one before), 16 bits each into dst */
ORIG(0x0607D784) void x044_anim_unpack(u32 src, u32 dst)
{
    u32 *s = (u32 *)src, *bits;
    u16 *raw, *d = (u16 *)dst;
    u32 n, buf = 0x80000000, a = 0, h = 0, m = 0, m2 = 0, mn, v, t, base;
    s32 k;
    n = *s++;
    raw = (u16 *)(s + 1);
    bits = (u32 *)((u8 *)s + *s);
    if (!n)
        return;
    do {
        if (!m)
            v = *raw++;
        else {
            base = 0;
            k = 0;
            while (bit_get(&buf, &bits)) {
                base = base * 8 + 1;
                k += 3;
            }
            v = 0;
            for (; k; k--)
                v = v * 2 + bit_get(&buf, &bits);
            v += base;
        }
        mn = (s32)v < 0x249;
        v = ((s32)v >> 1) ^ -(v & 1);
        v += a;
        *d++ = v;
        t = v * 2 - h;
        h = (v << 16) | (h >> 16);
        a = (t << 16) | (a >> 16);
        m = m2;
        m2 = mn;
    } while (--n);
}

/* the model shown replaced: the old one freed, unit and model loaded on side 0 (pose, 1, *0x0607EDF4; a failed load
 * leaves no model), waited for; the old record returned */
ORIG(0x0607D840) u8 *x044_model_new(s32 unit, s32 model, s32 pose)
{
    u8 *m = (u8 *)MODEL;
    x044_model_free(m);
    if (x044_model_load((u8 *)MODEL, 0, unit, model, pose, 1, MEM32(0x0607EDF4)) == -1)
        MODEL = 0;
    while (LOAD_BUSY)
        s1st_frame_wait(1);
    return m;
}

/* the page of entry i (wrapped into 0 .. TOTAL - 1) */
ORIG(0x0607D8BC) s32 x044_sel_page(s32 i)
{
    s32 n = TOTAL, v = i + n, k;
    v -= s1st_div(v, n) * n;
    for (k = 0; k <= 9; k++)
        if (STARTS[k + 1] > v) break;
    return k;
}

/* entry i's place in its page; past the page: "Error sel no" and 0 */
ORIG(0x0607D910) s32 x044_sel_entry(s32 i)
{
    s32 n = TOTAL, v = i + n, k, e;
    v -= s1st_div(v, n) * n;
    for (k = 0; k <= 9; k++)
        if (STARTS[k + 1] > v) break;
    e = v - STARTS[k];
    if (e >= SIZES[k]) {
        s1st_debug_print(S_ERROR_SEL, 5, 25);
        e = 0;
    }
    return e;
}

/* the picker's list: the names of entries sel - 2 .. sel + 2 (message 0x13A + id for a character, id - 0x19B8 for a
 * monster model), the middle one in style 4 */
ORIG(0x0607D984) void x044_list_draw(u32 win, s32 sel)
{
    s32 k, y, i, id;
    x003_export8(win, 0, 0, *(s16 *)(win + 8) + 64, *(s16 *)(win + 10));
    for (k = 0, y = 0; k <= 4; k++, y += 16) {
        i = sel + k - 2;
        id = PAGES[x044_sel_page(i)][x044_sel_entry(i)];
        if (k == 2)
            x003_style_set(4);
        else
            x003_style_reset();
        x003_text_at(id + ((id & 0x2000) ? -0x19B8 : 0x13A), win, 0, y);
    }
    x003_style_reset();
}

/* the picker (B or Start closes it): a page bar (message 0x966, its arrow at page x 28) and the list window; Up and
 * Down step the entry over all pages, Left / L and Right / R the page (to its first entry); with A or C held the
 * entry's model replaces the one shown: a monster model (bit 13) as unit 0x80, the shown record's unit getting the
 * entry's number (over all pages) as its monster id (+0x78); a character with its model and weapon pose. Waits for
 * the pad's release */
ORIG(0x0607DA5C) void x044_select(void)
{
    u8 *m0 = (u8 *)MODEL;
    u32 bar, list, arrow1, arrow2;
    s32 redraw = 1, moved = 1, old, n, id, mdl, pose;
    u16 p;
    s1st_debug_mark();
    bar = x003_export2(0xA0, 30, 0x12C, 16, 0);
    list = x003_export2(58, 91, 96, 80, 0);
    arrow1 = x003_export32(bar, 0, 16, 16, 0);
    arrow2 = x003_export32(list, 0, 96, 16, 0);
    x003_export33(arrow1, PAGE * 28, 0, 6);
    x003_export33(arrow2, 0, 32, 6);
    x003_style_reset();
    x003_number_style(28);
    x003_text_at(0x966, bar, 0, 0);
    x003_style_reset();
    for (n = 0, id = 0; id <= 10; id++) {
        STARTS[id] = n;
        n += SIZES[id];
    }
    TOTAL = n;
    s1st_frame_wait(1);
    for (;;) {
        s1st_11560();
        p = PAD_EDGE;
        if (p & 0x0100) break;
        if (p & 0x0800) break;
        if (PAD_PRESS & 0x1000) {
            old = PAGE;
            SEL = SEL - 1;
            n = TOTAL;
            SEL = SEL + n - s1st_div(SEL + n, n) * n;
            PAGE = x044_sel_page(SEL);
            redraw = 1;
            if (PAGE != old) moved = 1;
        }
        if (PAD_PRESS & 0x2000) {
            old = PAGE;
            SEL = SEL + 1;
            n = TOTAL;
            SEL = SEL + n - s1st_div(SEL + n, n) * n;
            PAGE = x044_sel_page(SEL);
            redraw = 1;
            if (PAGE != old) moved = 1;
        }
        p = PAD_PRESS;
        if (p & 0x4008) {
            old = PAGE;
            PAGE = old - 1;
            PAGE = (u32)(old + 10) % 11;
            moved = 1;
            SEL = STARTS[PAGE];
            redraw = 1;
            p = PAD_PRESS;
        }
        if (p & 0x8080) {
            old = PAGE;
            PAGE = old + 1;
            PAGE = (u32)(old + 12) % 11;
            moved = 1;
            SEL = STARTS[PAGE];
            redraw = 1;
        }
        if (redraw) {
            redraw = 0;
            x044_list_draw(list, SEL);
        }
        if (moved) {
            moved = 0;
            x003_export33(arrow1, PAGE * 28, 0, 6);
        }
        if (PAD_HOLD & 0x0600) {
            id = PAGES[PAGE][x044_sel_entry(SEL)];
            if (id & 0x2000) {
                x044_model_new(0x80, id, 1);
                if (m0)
                    MON_SET_ID(x002_record(*(s16 *)(m0 + 68)), SEL);
            } else {
                mdl = x044_model_of_unit(id);
                pose = mdl == -1 ? 0 : x044_weapon_pose(mdl, *(s16 *)(x002_record(id) + 44));
                x044_model_new(id, mdl, pose);
            }
        }
        s1st_frame_wait(1);
    }
    x003_window_close_se(list);
    x003_window_close_se(bar);
    while (PAD_HOLD)
        s1st_frame_wait(1);
}

/* (X014 0x06099DE0) a monster kind's model (pairs at 0x0607ECF8 to 0xFF; the kind itself when not there) */
ORIG(0x0607DDB0) s32 x044_monster_model(s32 kind)
{
    u8 *p = (u8 *)0x0607ECF8;
    u32 k, mdl;
#if OPT_WIDE_MONSTER_IDS
    /* X014's branch: the look row's model column (phase 5); the pairs stay for a type without one */
    s32 v = mon_look_model((u16)kind);
    if (v >= 0) return v;
#endif
    for (;;) {
        k = *p++;
        mdl = *p++;
        if (k == 0xFF)
            return kind;
        if (k == (u32)kind)
            return mdl;
    }
}
