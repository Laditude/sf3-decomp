/* S3's EFFECT.BIN in C (tools/decomp/effects.py, docs/ENGINE_NOTES.md "EFFECT.BIN"): what the effect blocks share.
 *
 * Each 32 KB block is loaded to 0x06048D00 for X014's combat scene (1ST 0x060124DC, slot x 0x8000) and starts with
 * three jump stubs: 0x06048D00 the effect's start (X014 0x0608B108 calls it with the effect code: spell | level << 8,
 * or 0x8000 | variant << 8 | effect type), 0x06048D0C and 0x06048D18 (its clean-up). The blocks call 1ST and X014 by
 * address (linked against them) and reach X014's variables through the words of X014's export table (exports 92-132:
 * X014_VAR below). The library (lib_effect*.c) is the code every block (or a few) carries, each copy naming its own
 * block's variables; a block's own C is e<nn>.c. */
#ifndef EFFECT_H
#define EFFECT_H
#include "sf3.h"
#include "widescreen.h"    /* the PC's widescreen: the full-screen polygons (WIDE_FX_X0, WIDE_FX_X1) and the glows' reach */

#define F32(p, o)           (*(s32 *)((u8 *)(p) + (o)))
#define F16(p, o)           (*(s16 *)((u8 *)(p) + (o)))
#define FU16(p, o)          (*(u16 *)((u8 *)(p) + (o)))
#define F8(p, o)            (*(u8 *)((u8 *)(p) + (o)))
#define FS8(p, o)           (*(s8 *)((u8 *)(p) + (o)))

/* ---- 1ST ------------------------------------------------------------------------------------------------------ */
#define DEBUG_MODE          DEBUG_ONLY(MEM8(0x06023A1E))        /* the debug mode flag (1ST) */
#define CAM_ROLL            MEMS16(0x06023A1C)      /* the camera's roll (sgl_look_at's angle) */
#define CAM_TARGET          0x06023AD0              /* the camera's target (16.16 x, y, z) */
#define CAM_POS             0x06023AE0              /* the camera (16.16 x, y, z) */
#define VIEW_ZOOM           MEMS32(0x060FFC68)      /* SGL's zoom (the view angle's) */
#define TEX_TABLE           MEM32(0x06021924)       /* SGL's texture table: per handle {width, height, CG / 8, ...} */
#define TEX_KIND            MEM32(0x0602191C)       /* s8 per handle: its kind (-1: free) */
#define TEX_CG              MEM32(0x06021920)       /* u16 per handle: its CG address / 8 */

#define sgl_sin             CALLF(FN1ST(0x060057E0), s32, (s32))
#define sgl_cos             CALLF(FN1ST(0x06005804), s32, (s32))
#define sgl_div16           CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* (b << 16) / a */
#define sgl_translate       CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))
#define sgl_rot_x           CALLF(FN1ST(0x06009A64), void, (s32))
#define sgl_rot_x_sc        CALLF(FN1ST(0x06009A6E), void, (s32, s32))    /* by a sine and cosine */
#define sgl_rot_y           CALLF(FN1ST(0x06009ADC), void, (s32))
#define sgl_rot_y_sc        CALLF(FN1ST(0x06009AE6), void, (s32, s32))
#define sgl_rot_z           CALLF(FN1ST(0x06009B54), void, (s32))
#define sgl_look_at         CALLF(FN1ST(0x06009BF8), void, (u32, u32, s32))
#define sgl_set_record      CALLF(FN1ST(0x06009D18), void, (s32))
#define sgl_matrix_flip_z   CALLF(FN1ST(0x06009D28), void, (void))
#define sgl_plane_setup     CALLF(FN1ST(0x06009D50), void, (void))
#define sgl_matrix_get      CALLF(FN1ST(0x0600A274), void, (s32 *))
#define sgl_mulfx           CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define sgl_isqrt           CALLF(FN1ST(0x0600A6B8), s32, (s32))
#define sgl_sqrt8           CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* square root << 8 */
#define sgl_atan2           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan) */
#define sgl_matrix_mul      CALLF(FN1ST(0x0600C7F0), void, (s32 *))
#define sgl_queue_cmd12     CALLF(FN1ST(0x0600CC7C), void, (s32))         /* the zoom */
#define sgl_queue_cmd12_div CALLF(FN1ST(0x0600CCF0), void, (s32))         /* the view angle (sets VIEW_ZOOM) */
#define sgl_set_224         CALLF(FN1ST(0x0600CD5C), void, (s32))
#define sgl_text_to_cells   CALLF(FN1ST(0x0600D298), void, (const u8 *, u32))
#define sgl_hex_to_cells    CALLF(FN1ST(0x0600D2B4), void, (s32, u32))
#define sgl_set_224w        CALLF(FN1ST(0x0600DEC0), void, (u32))
#define sgl_set_250_mid     CALLF(FN1ST(0x0600E06C), void, (s32))
#define sgl_byte_FDAD_set   CALLF(FN1ST(0x0600E590), void, (s32))
#define sgl_word416_f1      CALLF(FN1ST(0x0600E5A8), void, (s32))
#define sgl_word416_f2      CALLF(FN1ST(0x0600E5BC), void, (s32))
#define s1st_hook_reset     CALLF(FN1ST(0x06010708), void, (void))
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))
#define s1st_task_remove    CALLF(FN1ST(0x06010D14), s32, (u32))
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), void, (s32))
#define s1st_file_busy      CALLF(FN1ST(0x060121F8), s32, (s32))
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), s32, (s32, u32))
#define s1st_sound          CALLF(FN1ST(0x060128E8), void, (s32))
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))
#define s1st_tex_unmark     CALLF(FN1ST(0x060139A8), s32, (s32))
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))
#define s1st_fade           CALLF(FN1ST(0x0601417C), void, (s32, s32, s16 *))   /* a colour offset (mode, frames, rgb) */
#define s1st_dsp_job_new    CALLF(FN1ST(0x06015174), s32, (s32, u32, u32, s32))
#define s1st_dsp_job_kill   CALLF(FN1ST(0x060152E8), s32, (s32))
#define sgl_matrix_scale    CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))
#define sgl_scu_copy        CALLF(FN1ST(0x06016E04), u32, (u32, u32, u32))   /* (destination, source, bytes) */
#define sgl_cpu_copy        CALLF(FN1ST(0x06016ED4), void, (u32, u32, u32))  /* (source, destination, bytes) */
#define s1st_vdp_queue      CALLF(FN1ST(0x0601700C), s32, (u32, u32, u32))   /* (source, VDP destination, bytes) */
/* 1ST's library routines with no C of their own (the libraries stay binary): plain addresses */
#define s1st_155F0          CALLF(0x060155F0, void, (void))
#define s1st_15650          CALLF(0x06015650, s32, (void))
#define s1st_15676          CALLF(0x06015676, s32, (void))
#define s1st_1568A          CALLF(0x0601568A, void, (s32))   /* 1ST 0x06015676 with an argument: a matrix pushed (0: the identity; else copied) */
#define s1st_170DC          CALLF(FN1ST(0x060170DC), s32, (u32))   /* an XPDATA record drawn */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))
#define s1st_memcpy         CALLF(0x06020F08, void, (void *, const void *, u32))

/* X039 (the PCM player, resident) export 2: until the PCM stream has ended */
#define x039_pcm_wait       CALLF(0x060C0118, void, (void))

/* ---- X014 (0x06088000): exports, by its C's names (decomp/s3/x014.c) ------------------------------------------ */
#define x014_preload        CALLF(0x06088000, s32, (s32))          /* export 0: a model file queued */
#define x014_model_items    CALLF(0x06088060, void, (u8 *, u32))   /* export 8: a callback on each of a model's items */
#define x014_model_move     CALLF(0x06088108, void, (u32, u32))    /* export 22: a model's data moved (source, to) */
#define x014_model_mid      CALLF(0x06088138, void, (u8 *, s32 *)) /* export 26: a model's centre */
#define x014_model_pt       CALLF(0x06088144, void, (u8 *, s32, s32 *))   /* export 27: a part's point */
#define x014_ramp_of        CALLF(0x06088168, u16 *, (s32))        /* export 30 */
#define x014_ramp_set       CALLF(0x06088174, void, (s32, u16 *))  /* export 31 */
#define x014_place          CALLF(0x06088198, void, (s32, s32))    /* export 34 */
#define x014_side_new       CALLF(0x060881B0, void, (s32, s32, s32, s32, s32))   /* export 36 */
#define x014_side_free      CALLF(0x060881BC, void, (s32))         /* export 37 */
#define x014_stage_queue    CALLF(0x060881C8, void, (u32, u32))    /* export 38 */
#define x014_stages_load    CALLF(0x060881D4, void, (u32, u32))    /* export 39 */
#define x014_set_D2B8       CALLF(0x060881E0, void, (s32))         /* export 40 */
#define x014_part_count     CALLF(0x06088210, s32, (u8 *, s32))    /* export 44: has the model that part */
#define x014_event_count    CALLF(0x06088234, s32, (u8 *, s32, s32))   /* export 47 */
#define x014_zoom_to        CALLF(0x06088270, void, (s32, s32))    /* export 52 */
#define x014_cam_point      CALLF(0x06088288, s32, (u8 *, s32 *, s32))    /* export 54: a model's camera point; its size */
#define x014_fade           CALLF(0x06088324, void, (s32))         /* export 67 */
#define x014_fade_back      CALLF(0x06088330, void, (s32))         /* export 68 */
#define x014_stages_flag    CALLF(0x060883F0, void, (void))        /* export 84 */
#define x014_fit_add        CALLF(0x06088420, void, (s32 *, s32))  /* export 88 */
#define x014_fit_angles     CALLF(0x0608842C, void, (s32, s32))    /* export 89 */

/* X014's variables through its export table's data words (exports 92-132; x046.c's X014_VAR) */
#define X014_VAR(slot)      MEM32(0x06088000 + (slot) * 12)
#define EF_SCENE            ((u8 *)X014_VAR(94))    /* the combat scene's record (X014 0x0609D0E0) */
#define EF_SIDE0            (*(u8 **)X014_VAR(95))  /* the near side's model record (X014 0x06099E3C) */
#define EF_SIDE1            (*(u8 **)X014_VAR(96))  /* the far side's (0x06099E40) */
#define EF_FAR              (EF_SIDE1 ? EF_SIDE1 : EF_SIDE0)
#define EF_PAL97            (*(u16 **)X014_VAR(97)) /* X014 0x0609A24C: a palette (CRAM 0x25F00A00's) */
#define EF_PAL98            (*(u16 **)X014_VAR(98)) /* X014 0x0609A250: a palette (CRAM 0x25F00800's) */
#define EF_ANIM0            MEMS16(X014_VAR(100))   /* X014 0x0609D148: the near side's animation */
#define EF_STAGE_A          MEM32(X014_VAR(103))    /* X014 0x0609D138, 0x0609D12C: the two floors' files */
#define EF_STAGE_B          MEM32(X014_VAR(104))
#define EF_VAR120           ((u8 *)X014_VAR(120))   /* X014 0x0609D1B0 */
#define EF_STAGE            (*(u8 **)X014_VAR(131)) /* X014 0x0609D144: the stage's record (+12: a floor) */

/* ---- added for the blocks' own code (lib_fx.c, e06.c) ---------------------------------------------------------- */
#define SGL_DEPTH0          MEMS16(0x060FFC70)      /* SGL's GBR+112: the depth's whole part (1ST 0x06023A14 = it << 16
                                                     * + the zoom's bias) */
#define sgl_cmd_dma         CALLF(FN1ST(0x06005544), s32, (const void *, s32))  /* a VDP1 command at a depth */
#define sgl_project_hi      CALLF(FN1ST(0x0600C9F4), s32, (const s32 *, s32 *)) /* a point's screen position */
#define sgl_rand16          CALLF(FN1ST(0x0600E820), s32, (void))
#define s1st_hook_set       CALLF(FN1ST(0x060106EC), void, (u32))
#define s1st_tex_set        CALLF(FN1ST(0x06013A80), u32, (s32, s32, s32, s32, u32, s32))  /* a texture laid out */
#define s1st_tex_addr       CALLF(FN1ST(0x06013BEC), u32, (s32))          /* its VDP1 address */
#define s1st_gou_set        CALLF(FN1ST(0x06013CE4), s32, (s32, u32, u32, u32, u32))   /* a Gouraud entry's 4 colours */
#define s1st_gou_new        CALLF(FN1ST(0x06013D64), s32, (u32, u32, u32, u32))
#define s1st_gou_free       CALLF(FN1ST(0x06013E50), void, (s32))
#define s1st_cram_queue     CALLF(FN1ST(0x060145B4), s32, (u32, s32, s32))   /* (source, CRAM index, colours) */
#define s1st_dsp_tick       CALLF(FN1ST(0x06014E20), s32, (s32))
#define s1st_dsp_job_chain  CALLF(FN1ST(0x060152A0), s32, (u32, u32, u32))   /* a once-only job after the last */
#define sgl_cmd_queue_obj   CALLF(FN1ST(0x06015740), u32, (u32))          /* an object (EfObj) drawn */
#define s1st_15620          CALLF(0x06015620, s32, (void))   /* (1ST's library, no C; paired with s1st_15650) */

#define x014_fit_clear      CALLF(0x06088414, void, (void))        /* export 87: the fit's points cleared */
#define x014_cam_fit        CALLF(0x06088438, void, (s32))         /* export 90: the camera fitted round them */
#define EF_FIT_TGT          ((s32 *)X014_VAR(92))   /* X014 0x0609D4D0: the fitted camera's target */
#define EF_FIT_POS          ((s32 *)X014_VAR(93))   /* X014 0x0609D4E0: and position */
#define EF_NEAR_ENEMY       MEM8(X014_VAR(99))      /* X014 0x0609D13C: the near side is the enemy's (unit +0x97) */
#define EF_CODE             MEMS16(X014_VAR(118))   /* X014 0x0609D36C: the effect code being run */

/* SGL's object (PDATA): points (16.16 x, y, z), polygons, their attributes; sgl_cmd_queue_obj draws it */
typedef struct { u32 pts; s32 npts; u32 polys; s32 npolys; u32 attrs; } EfObj;
typedef struct { s32 norm[3]; u16 v[4]; } EfPoly;
typedef struct { u8 flag, sort; u16 tex, atr, col, gou, dir; } EfAttr;

/* ---- added for blocks 28 and 32 (e28.c, e32.c, lib_fx.c) --------------------------------------------------------- */
#define s1st_13224          CALLF(0x06013224, void, (u32, s32 *))    /* (1ST's library, no C) a point through the
                                                                      * matrix */
#define s1st_142CC          CALLF(FN1ST(0x060142CC), void, (s32, s32, s32))   /* sgl_translate unless all three 0 */
#define s1st_text_cell      CALLF(FN1ST(0x06013C7C), u32, (s32, s32))        /* the debug text layer's cell (x, y) */
#define s1st_udiv           CALLF(0x06021024, u32, (u32, u32))       /* unsigned divide (the compiler's helper) */
#define x014_model_turn     CALLF(0x0608803C, void, (u8 *, s32, s32, s32))   /* export 5: a model's angles */
#define x014_model_scale    CALLF(0x06088048, void, (u8 *, s32, s32, s32))   /* export 6: its scale */
#define x014_quat_matrix    CALLF(0x060881EC, void, (u8 *, s32 *))   /* export 41: a part's turn as a matrix */

/* ---- added for block 48 (e48.c) ----------------------------------------------------------------------------------- */
#define s1st_random         CALLF(FN1ST(0x060137BC), s32, (s32))          /* 0 .. n-1 */
#define s1st_scale_diag     CALLF(0x060156D8, void, (s32, s32, s32))  /* (1ST's library, no C) the matrix's diagonal
                                                                       * scaled */

/* ---- added for block 33 (e33.c) ----------------------------------------------------------------------------------- */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))   /* X002 export 11: a unit's record (+0x9A its statuses) */

/* ---- added for block 38 (e38.c) ---------------------------------------------------------------------------------- */
#define s1st_fade_r         CALLF(FN1ST(0x0601417C), s32, (s32, s32, s16 *))   /* s1st_fade with its r0 (block 38's
                                                                             * start returns it) */

/* ---- added for block 50 (e50.c) ---------------------------------------------------------------------------------- */
#define sgl_transform_point CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))  /* a point through the matrix */
#define sgl_matrix_get_pos  CALLF(FN1ST(0x0600D198), void, (s32 *))   /* the matrix's translation */
#define s1st_debug_vector   CALLF(FN1ST(0x060144B0), void, (s32 *, u32))   /* (debug mode) 3 numbers at a text cell */
#define x014_model_pos      CALLF(0x06088030, void, (u8 *, s32, s32, s32))  /* export 4: a model's position */
#define x014_model_point    CALLF(0x06088150, void, (u8 *, s32, s32 *))     /* export 28: a model's point k */
#define x014_model_centre   CALLF(0x0608815C, void, (u8 *, s32 *))          /* export 29: its centre as placed */
#define x014_hit_count      CALLF(0x06088240, s32, (u8 *, s32))   /* export 48: the hits (events of kind 6) in a model's
                                                                   * animation */

/* ---- added for block 7 (e07.c) ----------------------------------------------------------------------------------- */
#define EF_VAR126           MEM16(X014_VAR(126))    /* X014 0x0609D36A: block 7 sets 0x25E, 0x218 (sound ids by their
                                                     * values) */

/* ---- added for block 44 (lib_fx.c) ------------------------------------------------------------------------------- */
#define SGL_DEPTH           MEMS32(0x06023A14)      /* 1ST: SGL_DEPTH0 << 16 + the zoom's bias (block 44's fan is drawn
                                                     * at it less 1.0) */
#define SGL_FFD34           MEMS32(0x060FFD34)      /* SGL's GBR+0x134 (the line table's y is 4.0 less it) */
#define s1st_05708          CALLF(0x06005708, void, (s32 *, s32, u32))   /* (1ST's library, no C) a sprite quad drawn
                                                                          * (4 screen points, depth, sprite record) */
#define sgl_byte_ffdb8_set  CALLF(FN1ST(0x06009D0C), void, (s32, s32))  /* byte n of SGL's table at 0x060FFDB8 = v */

/* ---- added for block 47 (e47.c) ---------------------------------------------------------------------------------- */
#define x014_anim_speed     CALLF(0x060880F0, void, (u8 *, s32))   /* export 20: a model's animation speed (16.16) */

/* ---- added for block 39 (e39.c) ---------------------------------------------------------------------------------- */
#define x014_effect_done    CALLF(0x060881F8, void, (void))        /* export 42: the effect's moment (X014 0x0609CF28 = 1,
                                                                    * which x014_hit waits for) */
#define x014_billboard      CALLF(0x06088354, void, (s32 *, u32, s32, s32, s32))   /* export 71: a w x h quad at a point
                                                                    * facing the camera (point, sprite record, angle, w, h) */

/* ---- added for block 2 (e02.c) ----------------------------------------------------------------------------------- */
#define x014_model_items_placed CALLF(0x0608806C, void, (u8 *, u32))   /* export 9: a callback on each of a model's
                                                                    * items as placed (the model's placement first) */

/* ---- added for block 31 (e31.c) ---------------------------------------------------------------------------------- */
#define sgl_matrix_identity CALLF(FN1ST(0x0600D160), void, (s32 *))   /* the unit matrix in m (0: the current one) */

/* ---- added for block 63 (e63.c) ---------------------------------------------------------------------------------- */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define x014_model_light    CALLF(0x06088090, void, (u8 *, s32))   /* export 12: a model's parts' light table k (-1: its
                                                                    * own, +0x118) */

/* ---- added for block 12 (e12.c) ---------------------------------------------------------------------------------- */
#define x014_flash_on       CALLF(0x06088264, s32, (void))         /* export 51: a flash running (X014 0x06099E5C != -1) */
#define x014_streak_new     CALLF(0x06088294, u8 *, (s32 *, s32 *, s32, s32))  /* export 55: a streak from a to b
                                                                    * (colour, delay); its record (+0x44 the head's frames,
                                                                    * +0x48 the tail's lag) or 0 */

/* ---- added for block 17 (e17.c) ---------------------------------------------------------------------------------- */
#define sgl_matrix_apply    CALLF(FN1ST(0x0600E914), void, (const s32 *, s32 *))   /* a vector through the matrix's
                                                                    * rotation (16.16) */
#define s1st_13424          CALLF(0x06013424, void, (u16 *))      /* (1ST's library, no C) the light's colour table for
                                                                   * what follows */
#define s1st_13374          CALLF(0x06013374, void, (u32, u32))   /* (1ST's library, no C) a polygon list drawn lit (list,
                                                                   * light) */

/* ---- added for block 11 (e11.c) ---------------------------------------------------------------------------------- */
#define EF_DROP_TEX         MEMS16(X014_VAR(112))   /* X014 0x0609D3A0: the drops' texture (the first of 4 handles) */

/* ---- added for blocks 35, 8, 66 (lib_fx.c, e35.c) ---------------------------------------------------------------- */
#define x014_obj_new        CALLF(0x060882AC, u8 *, (u8 *, u32))   /* export 57: a per-frame object on a model (model, fn(o, model)) */
#define x014_obj_free       CALLF(0x060882B8, void, (u8 *))        /* export 58 */
#define x014_anim_a         CALLF(0x060880CC, void, (u8 *, s32))   /* export 17: (model, animation) */
#define x014_anim_b         CALLF(0x060880D8, void, (u8 *, s32))   /* export 18: (model, animation) */
#define x014_exp19          CALLF(0x060880E4, void, (u8 *, s32))   /* export 19: (model, animation) */
#define x014_exp49          CALLF(0x0608824C, void, (s32, s32, s32, s32))   /* export 49, x014_hit_flash(side, a, b, c)
                                                                    * (block 66: 0, 48, 0xC3FF, 11; 26 Nov 2026, O106: it
                                                                    * was declared with three, so c, the original's r7 = 11,
                                                                    * was whatever the register held) */
#define x014_exp50          CALLF(0x06088258, void, (s32, s32))    /* export 50 (block 66: 30, 1) */
#define s1st_debug_number   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* (value, x, y) in the debug text layer */

/* ---- added for block 68 (e68.c) ---------------------------------------------------------------------------------- */
#define sgl_num_to_cells    CALLF(FN1ST(0x0600CB34), void, (s32, u32))   /* a number in the debug text layer (value, cell) */

/* ---- added for block 16 (e16.c) ---------------------------------------------------------------------------------- */
#define sgl_word428_lo      CALLF(FN1ST(0x0600E580), void, (s32))        /* a word of SGL's state (0x140 in block 16) */
#define s1st_tex_free       CALLF(FN1ST(0x060139F8), void, (s32))        /* a texture handle given back */

#endif
