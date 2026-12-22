/* X022 (S3 V1.001, base 0x06070000, file 0x1D7, 29,632 bytes; X012 takes its place in battle, and X002 export 68
 * loads X022 there for a cutscene): the scene script library: dialogue and portraits, the force and items, the
 * actors, raw and scene objects, the camera and its rig, screen colour and waits, set-up and loading. 107 export
 * slots (0x06070000 + 12 k): docs/SCENE_API.md "X022". All 125 functions are here (tools/decomp/hybrid.py, --ovl
 * 0270F000). SHC's block-copy routine after the last function (0x06075C1C-0x06075CC6), which only 0x060741DC's
 * 164-byte copy called (a loop here), stays as it is. */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC and the tier tests (the PC's 16-bit classes; wfix 2 Dec 2026) */
#include "sprite_portrait.h"   /* OPT_SPRITE_PORTRAITS: a face made from a speaker's sprite */
#include "config_page.h"       /* (options2a) Auto Orientate at a cutscene's start and end (CFG_F_ORIENTATE) */
#include "widescreen.h"        /* the PC's widescreen (W3 (3)): a dialogue's portrait from the nearer edge (WIDE_DLG_DX) */

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by a switch or if chain stay code, not a table
                                                       in .rodata (0x06074450); set here so other modules build as
                                                       they were */

#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))     /* a task (function, priority) */
#define s1st_task_remove    CALLF(FN1ST(0x06010D14), s32, (u32))          /* a task removed by its function */
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), void, (s32, u32))    /* a file queued (id, address; 0 its own) */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded (id, address) */
#define x002_scene_files    CALLF(0x0602A00C, s32, (s32))          /* export 1 */
#define x002_flag           CALLF(0x0602A090, s32, (s32))          /* export 12: event flag n set */
#define x002_flag_set       CALLF(0x0602A09C, void, (u32))         /* export 13 */
#define x002_flag_clear     CALLF(0x0602A0A8, void, (u32))         /* export 14 */
#define x002_overlay_in     CALLF(0x0602A330, s32, (void))         /* export 68: X022 loaded, the cutscene begun */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24 */
#define x005_obj_set_pos    CALLF(0x0603C924, s32, (u8 *, s32, s32, s32))   /* export 3 */
#define x005_obj_set_script CALLF(0x0603C93C, s32, (u8 *, u32))    /* export 5 */
#define x005_sheet_register CALLF(0x0603C96C, s32, (u32))          /* export 9 */
#define x005_obj_free       CALLF(0x0603C990, s32, (u8 *))         /* export 12 */
#define x005_camera_target  CALLF(0x0603CA5C, u8 *, (void))        /* export 29: the object the camera follows */
#define x005_debug_cam_on   CALLF(0x0603CA68, void, (void))        /* export 30 */
#define x005_debug_cam_off  CALLF(0x0603CA74, void, (void))        /* export 31 */
#define x008_actor          CALLF(0x0605450C, u8 *, (s32))         /* X008 export 1: an actor's object */
#define x008_actors_place   CALLF(0x06054518, void, (u32, s32))    /* export 2: a table placed from an id */
#define x008_actors_init    CALLF(0x06054524, void, (u32))         /* export 3 */
#define x008_actor_next_id  CALLF(0x06054530, s32, (void))         /* export 4 */
#define GS                  ((u8 *)MEM32(0x0602A054))
#define FADE                ((s32 *)0x06023AF0)    /* the fade's mask, length, the skip flag (+8), the message (+20),
                                                      the portrait cache (+24, +28, +32) */
#define DEBUG_ON            0x06023A1E
#define PAD_HELD            0x060214AC
#define X005_POOL           (*(u8 **)0x0603CA44)   /* the object pool: 80 objects of 0x74 bytes */
#define CAMERA              0x0607752C             /* word: the camera object (X005 export 29's at the start) */
#define CAMERA_SCRIPT       0x06077530             /* word: its script then */
#define CAMERA_ACCEL        0x06077524             /* word: its +56 */
#define CAMERA_SPEED        0x06077528             /* word: its +52 */
#define CAMERA_FOLLOWS      0x06077520             /* word: its +108 */
#define SPEAKER             0x06077534             /* word: the speaker (the leader, GS +0x100, at the start) */
#define X005_CAMERA_BLOCK   (*(u8 **)0x0603CA80)   /* X005 data slot 32: the camera block */
#define X005_CAMERA_ANGLES  (*(s16 **)0x0603CA20)  /* slot 24 */
#define X005_CAMERA_DIST    (*(s32 **)0x0603CA2C)  /* slot 25 */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a character's record */
#define x002_nibble_set     CALLF(0x0602A108, s32, (u32, u32))     /* export 22: a force nibble (4 x id) set */
#define x002_force_join     CALLF(0x0602A114, s32, (u32))          /* export 23 */
#define x002_give_member    CALLF(0x0602A204, s32, (s32, s32))     /* export 43: an item to a character (id, item) */
#define x002_give_force     CALLF(0x0602A210, s32, (s32))          /* export 44: an item to a member with room */
#define x003_say            CALLF(0x060368A8, void, (s32, s32, s32, s32))   /* export 14: a message (id, x, y, flags) */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_close_all      CALLF(0x060369D4, void, (void))        /* export 39: the message windows closed */
#define s1st_sound          CALLF(FN1ST(0x060128E8), void, (s32))
#define s1st_sound_wait     CALLF(FN1ST(0x0601276C), void, (void))        /* frames waited for the jingle */
#define s1st_15676          CALLF(0x06015676, void, (void))        /* the unit matrix pushed */
#define s1st_15650          CALLF(0x06015650, s32, (void))         /* the matrix popped */
#define s1st_9BF8           CALLF(FN1ST(0x06009BF8), void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_C9F4           CALLF(FN1ST(0x0600C9F4), void, (s32 *, s32 *))   /* a point's screen position */
#define x002_face           CALLF(0x0602A324, s32, (s32))          /* export 67: an actor's portrait (face), -1 none */
#define x021_yes_no         CALLF(0x0606809C, s32, (s32))          /* X021 export 13: the Yes/No window (0 Yes) */
#define CAMERA_POS          0x06023AE0             /* the camera's position (16.16 x, y, z) */
#define CAMERA_AT           0x06023AD0             /* the point it looks at */
#define CAMERA_ROLL         0x06023A1C             /* s16 */
#define FACE_CACHE          (FADE + 6)             /* the two faces kept loaded (-1 none), newest first */
#define x003_msg_size       CALLF(0x06036968, void, (s32, s32 *, s32 *))   /* export 30: a message's width, height */

/* (26 Nov 2026) the Synchronology's phase 2 (banks.h bank_ff_start; docs/SYNC_BATTLES.md "Phase 2"): a cutscene entered
 * in the middle runs from its start with the skip flag holding the message it resumes at (above 0: the debug skip's -1
 * is left as it was) and the display off. While it runs so, moves end and turns are made at once (X005's move-to and
 * turn-toward, export 44 here) and animations are not waited for, so the skipped part's places come about in a few
 * frames; at that message the skip ends: the
 * display on, the colours back from a fade-out (s1st_fade_in does nothing when they are not faded out). Only with
 * BANK_SYNC (the all-in-one with the Synchronology): every other build compiles as before */
#ifndef BANK_SYNC
#define BANK_SYNC           0
#endif
#define FF_ON               (BANK_SYNC && FADE[2] > 0)
#define sgl_display_on      CALLF(FN1ST(0x0600E6E8), void, (void))         /* SGL: the TV mode image's display bit */
#define s1st_fade_back      CALLF(FN1ST(0x06014260), void, (u32, s32))    /* a fade back to normal (mode, frames) */
static inline __attribute__((always_inline)) void x022_ff_check(void)
{
    if (FF_ON && FADE[2] == FADE[5]) {
        FADE[2] = 0;
        sgl_display_on();
        s1st_fade_back(FADE[0], FADE[1]);
    }
}


/* a speaker's place on the screen: the object's point less its radius, through the camera, from the middle (160, 120)
 * on; (160, 144) without one */
static inline __attribute__((always_inline)) void x022_say_point(u8 *o, s32 *sx, s32 *sy)
{
    s32 v[3], out[2];
    if (o) {
        s1st_15676();
        s1st_9BF8(CAMERA_POS, CAMERA_AT, MEMS16(CAMERA_ROLL));
        v[0] = MEM32(o + 12);
        v[1] = MEM32(o + 16) - MEM32(o + 24);
        v[2] = MEM32(o + 20);
        s1st_C9F4(v, out);
        s1st_15650();
        *sx = out[0] + 160;
        *sy = out[1] + 120;
    } else {
        *sx = 160;
        *sy = 144;
    }
}

/* where the current message and its portrait go from the point (sx, sy): the message 32 above or below it (by its
 * half height; with off, at it), kept 8 from the sides and 20 from the top and bottom; the portrait 64 to the side
 * (right for side 0x1000, left for 0x2000, else away from the middle), within 40-280, 48 up or down from the message.
 * The PC's widescreen (W3 (3)): the portrait then moved as X003 moves the message (from the edge nearer *x); a message in
 * the middle zone (within 8 dots of 160): by the portrait's own x, and the say functions move the message with it (v3,
 * X022_SAY_GO; v2 kept that message in the middle) */
static inline __attribute__((always_inline)) void x022_say_place(s32 sx, s32 sy, s32 off, s32 side, s32 *x, s32 *y,
                                                                 s32 *px, s32 *py)
{
    s32 w, h;
    x003_msg_size(FADE[5], &w, &h);
    w /= 2;
    h /= 2;
    *x = sx;
    *y = sy;
    if (off) {
        if (*y > 119)
            *y = *y + 32 + h;
        else
            *y = *y - 32 - h;
    }
    if (*x < w + 8)
        *x = w + 8;
    if (*x > 312 - w)
        *x = 312 - w;
    if (*y < h + 20)
        *y = h + 20;
    if (*y > 220 - h)
        *y = 220 - h;
    *px = sx;
    if (side == 0x1000 || (side != 0x2000 && *px > 160))
        *px += 64;
    else
        *px -= 64;
    if (*px <= 39)
        *px = 40;
    if (*px > 280)
        *px = 280;
    *py = *y > 119 ? *y - 48 - h : *y + 48 + h;
#ifdef PLATFORM_PC
    *px += wide_dlg_pair_dx(*x, *px);     /* (W3 (3), the PC) the pair's move: by the message's side, in the zone by the
                                             portrait's (v3: the say functions give X003 the same move, X022_SAY_GO) */
#endif
}
/* (W3 (3) v3, the PC) x003_say's flags for a speaker's message placed by x022_say_place: with a portrait (SHOWN), the pair's
 * move (the message goes with its portrait); without one, none (X003's own rule: the zone stays) */
#ifdef PLATFORM_PC
#define X022_SAY_GO(shown, x, px)   ((shown) ? WIDE_DLG_GO(wide_dlg_pair_dx(x, px)) : 0)
#define X022_FACE_SHOWN(face)       ((u32)(face) <= 299 || (OPT(SPRITE_PORTRAITS) && SP_IS(face)))   /* as the face open's test */
#else
#define X022_SAY_GO(shown, x, px)   0
#endif
#define s1st_fade           CALLF(FN1ST(0x0601417C), void, (u32, s32, s16 *))   /* a colour offset (mask, frames, RGB) */
#define s1st_sequence       CALLF(FN1ST(0x060141A4), void, (u32, u32))    /* a colour sequence started (mask, table) */
#define COLOUR_BASE         ((s16 *)0x0602194C)    /* 1ST's fade-in target (R, G, B) */
#define SEQUENCE            0x06021944             /* word: 1ST's colour sequence running (0 none) */
#define FLASH_TABLE         0x06075CC8             /* the flash's sequence (its +18 the step) */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_14354          CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* a number on the debug screen (value, x, y) */
#define x005_obj_move_to    CALLF(0x0603C930, s32, (u8 *, s32, s32, s32))   /* export 4 */
#define x005_obj_set_anim   CALLF(0x0603C948, s32, (u8 *, s32))    /* export 6 */
#define x005_obj_wait_move  CALLF(0x0603C9F0, void, (u8 *))        /* export 20 */
#define x005_obj_stop       CALLF(0x0603CA08, s32, (u8 *))         /* export 22 */
#define x005_obj_wait_script CALLF(0x0603CA50, void, (u8 *))       /* export 28 */
#define DUMMY_OBJ           0x060773C0             /* the object a missing actor gets */
#define x005_face_each_other CALLF(0x0603C9CC, void, (u8 *, u8 *)) /* export 17 */
#define x005_turn_toward    CALLF(0x0603C9D8, void, (u8 *, u8 *))  /* export 18 */
#define BOING_SCRIPTS       0x06075CDC             /* three squash-and-stretch scripts of 128 bytes */
#define x005_obj_create     CALLF(0x0603C918, u8 *, (s32, s32, s32, s32))   /* export 2: (code, x, y, z) */
#define VANISH_SCRIPT       0x06075E74             /* parks an actor off the map */
#define PUFF_SCRIPT         0x06075E60             /* the vanishing's effect */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle (0x280: none) */
#define s1st_handle_free    CALLF(FN1ST(0x060139F8), void, (s32))
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* a VDP1 texture slot laid out */
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), s32, (u32, u32, s32))    /* (destination, source, bytes) */
#define TINT_VRAM           0x06077580             /* word: the Gouraud table's VDP1 address */
#define TINT_HANDLE         0x06077584             /* s16: its handle */
#define TINT_ACTORS         ((s16 *)0x06077540)    /* the 32 tinted actors (-1 free, -2 taken) */
#define TINT_COLOURS        ((u16 *)0x06077590)    /* their four colours each */
#define s1st_load_cb        CALLF(FN1ST(0x06012238), s32, (s32, u32, s32, s32, u32, u32))   /* part of a file queued (id,
                                                      address, offset, bytes, callback, its argument) */
#define x002_class_tier     CALLF(0x0602A1BC, s32, (s32))          /* export 37: 2 above class 71, 1 above 31 */
#define CHAR_SPRITES        0x06075EE0             /* 60 rows of 28 bytes: s16 id, s16 file, then {sector, size / 16}
                                                      by class tier x 2 + variant */
#define scene_obj           CALLF(0x0605E048, u8 *, (s32))         /* the scene's slot 6: its object id (< 0x4000) */
#define scene_obj2          CALLF(0x0605E054, u8 *, (s32))         /* the scene's slot 7: object id - 0x4000 */
#define s1st_divfx          CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define x006_sky_redraw     CALLF(0x06043E50, void, (void))        /* X006 export 28 */
#define ROT_LEFT            0x06076570             /* word: the rotation's frames left (0 none) */
#define ROT_HALF            0x06077698             /* word: half its frames */
#define ROT_AP              0x06077690             /* word: the pitch's acceleration (degrees x 0x10000 x 360 / ...) */
#define ROT_AY              0x060776AC             /* word: the yaw's */
#define ROT_VP              0x060776B4             /* word: the pitch's speed */
#define ROT_VY              0x0607769C             /* word: the yaw's */
#define ROT_P               0x060776A8             /* word: the pitch x 360 */
#define ROT_Y               0x060776A0             /* word: the yaw x 360 */
#define ROT_MODE            0x060776B8             /* byte: 1 also rolls with the yaw's speed */
#define s1st_isqrt          CALLF(FN1ST(0x0600A6B8), s32, (s32))          /* integer square root */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* SGL's slMulFX: a 16.16 product */
#define s1st_sqrtfx         CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* 0x0600A6B8's << 8: a 16.16 root */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle from (dz, dx) */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point (x, y, z) through the matrix */
#define CAMINFO_EYE         0x060776B0             /* word: the object the camera looks from */
#define CAMINFO_AT          0x06077694             /* word: the object it looks at */
#define CAMINFO_TRACK       0x060776A4             /* byte: 1 the two objects follow the camera instead */
#define x006_map_model_new  CALLF(0x06043D3C, u8 *, (s32))         /* X006 export 5: a map model's object */
#define SOBJ(id)            ((id) > 0x3FFF ? scene_obj2((id) - 0x4000) : scene_obj((s16)(id)))   /* a scene object */
#define SOBJ_DUMMY          0x06077434             /* the object a missing scene object gets */
#define SPOT_DUMMY          0x060774AC             /* the object a missing spotlight gets */
#define SPOT_SCRIPT         0x06076574             /* a spotlight's script */
#define BALLOON_SCRIPT      0x06076578             /* a balloon's script (its frame 0x06072BD8) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))       /* X003 export 4: a window closed, with its sound */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file loaded now (id, address,
                                                                               byte offset, bytes) */
#define s1st_load_part      CALLF(FN1ST(0x060124DC), s32, (s32, u32, u32, u32))   /* part of a file (id, address, byte
                                                                               offset, bytes), address 0: read ahead */
#define FACES               0x060765B0             /* faces 0-299: file, byte offset, bytes (file -1: none) */
#define FACE_BUF            0x060B9000             /* where a face's file part is loaded */
#define PCUR                0x060776C0             /* byte: the portrait the calls work on */
#define PC1                 0x060776C1             /* byte: the mouth image's repeats */
#define PC2                 0x060776C2             /* byte: the last mouth image (-1 at the start) */
#define PCOUNT              0x060776C3             /* byte: the portraits loaded (3 at most) */
#define PORTRAITS           0x060776D0             /* 3 portraits of 164 bytes (+0 the face, -1 none) */
#define PBYTES              0x060778BC             /* word: their bytes (each +160) */
#define PC0                 0x060778C0             /* byte: the mouth moves when set (every other frame) */
#define PORTRAIT(i)         ((u8 *)PORTRAITS + (i) * 164)
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* X003 export 11: (list, command, priority) */
#define s1st_rand16         CALLF(FN1ST(0x0600E820), s32, (void))         /* a random 16-bit value */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* SHC's signed division (0 for b = 0) */
#define x022_mod(a, b)      ((a) - s1st_div((a), (b)) * (b))       /* a remainder the way SHC makes it (a for b = 0) */
#define MOUTH               0x06023ADC             /* word: the speaker's mouth (X003's lip flap; its low byte) */

/* the portrait task's random step: the halves of two sums of remainders of six random values, by n = the face % 10 +
 * base, then by those (SHC's order of calls kept) */
static inline __attribute__((always_inline)) s32 x022_blink_step(u8 *p, s32 base)
{
    s32 r1 = s1st_rand16(), r2 = s1st_rand16(), r3 = s1st_rand16(), r4 = s1st_rand16(), r5 = s1st_rand16();
    s32 r6 = s1st_rand16(), n = MEMS32(p) % 10 + base, m2, m3, a, m1, m5, m6, b;
    m2 = x022_mod(r2, n);
    m3 = x022_mod(r3, n);
    a = (m2 + m3) / 2;
    m1 = x022_mod(r1, a);
    m5 = x022_mod(r5, n);
    m6 = x022_mod(r6, n);
    b = (m5 + m6) / 2;
    return (m1 + x022_mod(r4, b)) / 2;
}
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), void, (u32, u32))    /* (source, destination) */
#define s1st_vdp_queue      CALLF(FN1ST(0x0601700C), s32, (u32, u32, s32))    /* a copy to VDP memory queued (source,
                                                                           destination, bytes; 0 refused) */
#define x003_window         CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* X003 export 2: a window (x, y, w, h,
                                                                                    kind) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* X003 export 10: a sprite command (0: none free) */
#define FACE_HDR            0x060BC800             /* a face unpacked: sizes, frame offsets, positions, colours,
                                                      images (+0x222) */
#define CUR                 PORTRAIT((s8)MEM8(PCUR))   /* the current portrait */
#define ALIAS5(t, a, b, c, d, e) (!(t)[a] ? ~(a) : !(t)[b] ? ~(b) : !(t)[c] ? ~(c) : !(t)[d] ? ~(d) : !(t)[e] ? ~(e) : -999)
#define x003_init           CALLF(0x06036800, void, (s32))         /* X003 export 0: the text system reset (small) */
#define s1st_debug_value    CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define PAD_PRESSED         0x060214B0             /* u16: the pad's buttons newly pressed */

ORIG(0x06070504) void x022_task(void);
ORIG(0x0607053C) void x022_wait(s32 n);
ORIG(0x0607055C) void x022_begin(void);
ORIG(0x060706A8) void x022_end(void);
ORIG(0x06070740) void x022_load_file(s32 id);
ORIG(0x06070754) void x022_load_sprite_sheet(s32 id);
ORIG(0x06070788) void x022_scene_files_11(void);
ORIG(0x0607079C) void x022_scene_files_12(void);
ORIG(0x060707CC) void x022_sprites_free_all(void);
ORIG(0x06070814) void x022_cutscene_start(u32 table);
ORIG(0x06070898) void x022_actors_add(u32 table);
ORIG(0x060708B8) void x022_set_talk(u32 t);
ORIG(0x060708C4) void x022_join_force(s32 chr, s32 flags);
ORIG(0x06070990) void x022_join_force2(s32 a, s32 b);
ORIG(0x06070A4C) s32 x022_give_item_force(s32 item, s32 msg);
ORIG(0x06070B14) s32 x022_give_item_to(s32 item, s32 msg, s32 chr);
ORIG(0x06070BB8) void x022_nothing15(void);
ORIG(0x06070BBC) void x022_nothing(void);
ORIG(0x06070BC0) s32 x022_ask_yes_no(s32 actor, s32 pos);
ORIG(0x06070CC8) void x022_portrait_preload(s32 actor);
ORIG(0x06070D08) void x022_portrait_open(s32 actor, s32 x, s32 y, s32 pflags);
ORIG(0x06070D88) void x022_portrait_close(s32 actor);
ORIG(0x06070DA8) void x022_portrait_forget(s32 actor);
ORIG(0x06070E24) void x022_portrait_set(s32 actor, s32 n);
ORIG(0x06070E48) void x022_msg_set(s32 id);
ORIG(0x06070E54) void x022_say_keep(s32 who, s32 pflags);
ORIG(0x0607101C) void x022_say(s32 who, s32 pflags);
ORIG(0x06071040) void x022_say_face(s32 who, s32 pflags, s32 face);
ORIG(0x06071060) void x022_say_face_keep(s32 who, s32 pflags, s32 face);
ORIG(0x06071270) void x022_say_at(s32 face, s32 pflags, s32 dx, s32 dy);
ORIG(0x06071290) void x022_say_at_keep(s32 face, s32 pflags, s32 dx, s32 dy);
ORIG(0x060713F4) void x022_fade_color_ex(u32 mask, s32 frames, s32 r, s32 g, s32 b);
ORIG(0x0607141C) void x022_fade_color(s32 r, s32 g, s32 b);
ORIG(0x0607144C) void x022_set_color_base(s32 r, s32 g, s32 b);
ORIG(0x06071460) void x022_flash(s32 speed);
ORIG(0x06071494) void x022_flash_wait(void);
ORIG(0x060714D8) u8 *x022_actor_get(s32 a);
ORIG(0x06071518) void x022_actor_set_speed(s32 a, s32 speed, s32 accel);
ORIG(0x0607153C) void x022_actor_run_script(s32 a, u32 script);
ORIG(0x0607156C) void x022_actor_stop(s32 a);
ORIG(0x06071598) void x022_actor_wait_script(s32 a);
ORIG(0x060715B8) void x022_actor_walk_to(s32 a, s32 x, s32 z);
ORIG(0x060715F0) void x022_actor_wait_move(s32 a);
ORIG(0x06071610) void x022_actor_set_pos(s32 a, s32 x, s32 z);
ORIG(0x0607165C) void x022_actor_set_anim(s32 a, s32 anim);
ORIG(0x06071680) void x022_actor_wait_anim(s32 a);
ORIG(0x060716E0) void x022_actor_wait_anim_id(s32 a, s32 anim);
ORIG(0x06071748) void x022_actor_hop(s32 a, s32 h);
ORIG(0x06071778) void x022_actor_boing(s32 a, s32 n);
ORIG(0x060717B8) void x022_actor_turn_toward(s32 a, s32 b);
ORIG(0x060717F0) void x022_actors_face_each_other(s32 a, s32 b);
ORIG(0x06071828) void x022_actor_turn_to(s32 a, s32 angle);
ORIG(0x0607188C) void x022_actor_vanish_fx(s32 a);
ORIG(0x060718FC) void x022_actor_sprite_mode(s32 a, s32 m);
ORIG(0x06071978) void x022_actor_run_script_tgt(s32 a, s32 target, u32 script);
ORIG(0x060719E0) void x022_actor_run_script_arg(s32 a, s32 arg, u32 script);
ORIG(0x06071A10) void x022_unit_sync_grid(s32 unit);
ORIG(0x06071A8C) void x022_tint_task(void);
ORIG(0x06071ABC) void x022_tint_begin(void);
ORIG(0x06071B4C) s32 x022_tint_take(void);
ORIG(0x06071B80) void x022_actor_tint(s32 a, s32 on, s32 c0, s32 c1, s32 c2, s32 c3);
ORIG(0x06071C4C) void x022_tint_end(void);
ORIG(0x06071CA8) void x022_actor_gouraud(s32 a, s32 on, s32 table);
ORIG(0x06071D14) void x022_sheet_register(u32 sheet);
ORIG(0x06071D78) void x022_load_char_sprites(s16 *list, u32 dest);
ORIG(0x06071E68) void x022_camera_follow(s32 a, s32 smooth);
ORIG(0x06071EBC) void x022_camera_follow_sobj(s32 id, s32 smooth);
ORIG(0x06071F2C) void x022_camera_set_speed(s32 speed, s32 accel);
ORIG(0x06071F3C) void x022_camera_reset_speed(void);
ORIG(0x06071F5C) void x022_camera_move(s32 x, s32 y, s32 z, s32 glide);
ORIG(0x06071FEC) void x022_camera_wait(void);
ORIG(0x06072008) u8 *x022_camera_obj(void);
ORIG(0x06072014) void x022_camera_rotate(s32 dp, s32 dy, s32 frames, s32 mode);
ORIG(0x06072110) void x022_rotate_task(void);
ORIG(0x06072274) void x022_camera_rotate_wait(void);
ORIG(0x060722B0) void x022_camera_turn_to(s32 angle, s32 frames);
ORIG(0x0607233C) void x022_camera_follow_obj(u8 *o, s32 smooth);
ORIG(0x06072388) void x022_nop60(void);
ORIG(0x0607238C) void x022_caminfo_apply(u8 *eye, u8 *at);
ORIG(0x060724F4) s32 x022_dir(s32 *from, s32 *to, s32 *out);
ORIG(0x0607259C) void x022_caminfo_task(void);
ORIG(0x060725C0) void x022_caminfo_begin(void);
ORIG(0x0607260C) void x022_caminfo_set(u8 *eye, u8 *at, s32 place);
ORIG(0x0607268C) void x022_caminfo_end(void);
ORIG(0x060726A4) void x022_caminfo_track_on(void);
ORIG(0x060726B0) void x022_caminfo_track_off(void);
ORIG(0x060726BC) void x022_obj_move(u8 *o, s32 x, s32 y, s32 z);
ORIG(0x060726E0) void x022_obj_wait(u8 *o);
ORIG(0x060726F8) void x022_obj_wait_arrive(u8 *o);
ORIG(0x06072734) s32 x022_obj_arrived(u8 *o);
ORIG(0x06072764) void x022_obj_place(u8 *o, s32 x, s32 y, s32 z);
ORIG(0x060727B0) void x022_obj_move_timed(u8 *o, s32 x, s32 y, s32 z, s32 frames);
ORIG(0x0607287C) u8 *x022_sobj(s32 id);
ORIG(0x060728D8) void x022_sobj_set_speed(s32 id, s32 speed, s32 accel);
ORIG(0x06072914) void x022_sobj_set_script(s32 id, u32 script);
ORIG(0x06072954) void x022_sobj_stop(s32 id);
ORIG(0x0607298C) void x022_sobj_wait_script(s32 id);
ORIG(0x060729C4) void x022_sobj_move(s32 id, s32 x, s32 z);
ORIG(0x06072A0C) void x022_sobj_wait_move(s32 id);
ORIG(0x06072A44) void x022_sobj_place(s32 id, s32 x, s32 z);
ORIG(0x06072AAC) void x022_nop85(void);
ORIG(0x06072AD4) u8 *x022_spotlight(s32 id);
ORIG(0x06072B1C) void x022_obj_set_script(u8 *o, u32 script);
ORIG(0x06072B34) void x022_obj_stop(u8 *o);
ORIG(0x06072B4C) void x022_obj_wait_script(u8 *o);
ORIG(0x06072B64) void x022_obj_move_xz(u8 *o, s32 x, s32 z);
ORIG(0x06072B7C) void x022_obj_wait_move(u8 *o);
ORIG(0x06072B94) void x022_obj_place_xz(u8 *o, s32 x, s32 z);
ORIG(0x06072BD8) s32 x022_balloon_frame(u8 *o);
ORIG(0x06072C3C) void x022_actor_balloon(s32 a, s32 n);
ORIG(0x06072CA8) void x022_portraits_reset(void);
ORIG(0x06072D74) void x022_portrait_show(void);
ORIG(0x0607313C) void x022_portrait_task(void);
ORIG(0x0607387C) s32 x022_portrait_open_face(s32 face, s32 x, s32 y, s32 a3, s32 pflags);
ORIG(0x06074170) void x022_portrait_close_face(s32 face);
ORIG(0x060741DC) void x022_face_free(s32 face);
ORIG(0x06074358) void x022_portraits_close_all(void);
ORIG(0x06074450) s32 x022_make_room(s32 face, s32 mode);
ORIG(0x06074B74) s32 x022_portrait_select(s32 face);
ORIG(0x06074BB4) void x022_face_load(s32 face);
ORIG(0x06074C44) s32 x022_face_status(s32 face);
ORIG(0x06074CC0) void x022_face_prefetch(s32 face);
ORIG(0x06074D4C) void x022_face_modes(s32 face, s32 pflags);
ORIG(0x06074F70) void x022_portraits_debug(void);
ORIG(0x06075130) void x022_face_test(void);

/* the cutscene's task: in debug mode the pad's buttons 0x08 (skipping off) and 0x80 (on: waits and messages
 * skipped) */
ORIG(0x06070504) void x022_task(void)
{
    if (!DEBUG_ONLY(MEM8(DEBUG_ON)))
        return;
    if (!DK_ON(CFG_F_DK_SKIP))
        return;                                 /* (r99 DH1 B) the row Off, or the master row: neither button acts */
    if (MEM16(PAD_HELD) & 8)
        FADE[2] = 0;
    if (MEM16(PAD_HELD) & 128)
        FADE[2] = -1;
}

/* export 0: n frames waited, unless skipping */
ORIG(0x0607053C) void x022_wait(s32 n)
{
    if (!FADE[2])
        s1st_frame_wait(n);
}

/* export 1 (X002 export 68 runs it): a cutscene begun: flag 0x138 cleared (when it wasn't set, the loads finished
 * and flag 0x107 cleared instead), flag 0x116 set; the fade (mask 115, 30 frames), no skipping, the portrait cache
 * empty, the portraits reset (0x06072CA8); the camera object (X005 export 29) and its script, speeds and followed
 * object kept; the debug camera on (X005 export 30); the task (priority 0x100); flag 0x132 cleared; the speaker the
 * leader (GS +0x100); the colour base black; with 0x06021971 0xFF the camera's angles and distance from X005's camera
 * block. (options2a, OPT_MENU_AUTO_ORIENTATE) With Auto Orientate Off the view's yaw kept first, less 0x800, in GS +0x116
 * (the angle x008_map_enter and x007_map_return come back to) for x022_end */
ORIG(0x0607055C) void x022_begin(void)
{
    u8 *c;
    if (CFG_ON(AUTO_ORIENTATE))   /* (AO1 "A)", 13 Dec 2026: the yaw kept On or Off; a cutscene never turns the view) */
        *(s16 *)(GS + 0x116) = X005_CAMERA_ANGLES[1] - 0x800;
    if (!x002_flag(0x138)) {
        s1st_load_wait();
        s1st_load_flush();
        x002_flag_clear(0x107);
    } else
        x002_flag_clear(0x138);
    x002_flag_set(0x116);
    FADE[0] = 115;
    FADE[1] = 30;
    FADE[2] = 0;
    FADE[6] = -1;
    FADE[7] = -1;
    FADE[8] = -1;
    x022_portraits_reset();
    c = x005_camera_target();
    MEM32(CAMERA) = (u32)c;
    MEM32(CAMERA_SCRIPT) = MEM32(c);
    MEM32(CAMERA_ACCEL) = MEM32(c + 56);
    MEM32(CAMERA_SPEED) = MEM32(c + 52);
    MEM32(CAMERA_FOLLOWS) = MEM32(c + 108);
    x005_debug_cam_on();
    s1st_task_add(0x06070504, 0x100);
    x002_flag_clear(0x132);
    MEM32(SPEAKER) = GS[0x100];
    x022_set_color_base(0, 0, 0);
    FADE[1] = 30;
    if (MEM8(0x06021971) == 0xFF) {
        X005_CAMERA_ANGLES[0] = MEMS16(X005_CAMERA_BLOCK);
        X005_CAMERA_ANGLES[1] = MEMS16(X005_CAMERA_BLOCK + 2);
        *X005_CAMERA_DIST = MEM32(X005_CAMERA_BLOCK + 4);
    }
}

/* export 2 (X002 export 69 runs it): the cutscene ended: the task stopped, flag 0x10D cleared, the portraits closed
 * (0x06074358), the camera's script and followed object back, its speeds back (export 52), the debug camera off
 * (X005 export 31), flag 0x116 cleared, 0x060B9000's 4,096 bytes 0xFF, X003 export 24. (options2a,
 * OPT_MENU_AUTO_ORIENTATE; round 37 Q13 "A)") the camera block's yaw, which the view then eases to as after the Y button:
 * Auto Orientate On the Y button's angle (GS +0x114), Off the yaw from before the cutscene (x022_begin's GS +0x116 + 0x800) */
ORIG(0x060706A8) void x022_end(void)
{
    s32 i;
#if OPT_CAMERA_MEMORY
    u8 zoom = GS[0x11E];                    /* Camera memory (options.h): in a battle the zoom kept (export 31 sets 0) */
#endif
    s1st_task_remove(0x06070504);
    x002_flag_clear(0x10D);
    x022_portraits_close_all();
    x005_obj_set_script((u8 *)MEM32(CAMERA), MEM32(CAMERA_SCRIPT));
    MEM32(MEM32(CAMERA) + 108) = MEM32(CAMERA_FOLLOWS);
    x022_camera_reset_speed();
    x005_debug_cam_off();
#if OPT_CAMERA_MEMORY
    if (zoom != 3 && x002_flag(0x103))        /* (3 the first person view; from 16 Free Zoom's own distances: x005.c FZ_MODE) */
        GS[0x11E] = zoom;
#endif
    if (CFG_ON(AUTO_ORIENTATE))   /* the yaw from before the cutscene, On or Off (AO1 "A)", 13 Dec 2026: "not at conversations";
                                   * until then On turned it to the Y button's angle, GS +0x114) */
        *(s16 *)(X005_CAMERA_BLOCK + 2) = *(s16 *)(GS + 0x116) + 0x800;
    x002_flag_clear(0x116);
    for (i = 0; i <= 0xFFF; i++)
        MEM8(0x060B9000 + i) = 0xFF;
    x003_style_reset();
    if (FF_ON) {                                /* (a cut's skip that never met its message: the display back on) */
        FADE[2] = 0;
        sgl_display_on();
    }
}

/* export 3: a file loaded where its own entry says */
ORIG(0x06070740) void x022_load_file(s32 id)
{
    s1st_queue_load(id, 0);
}

/* export 5: a sprite file loaded to 0x00210000 and the sheets at 0x002E8000 and 0x00210000 registered (X005 export
 * 9) */
ORIG(0x06070754) void x022_load_sprite_sheet(s32 id)
{
    s1st_load_file(id, 0x00210000);
    x005_sheet_register(0x002E8000);
    x005_sheet_register(0x00210000);
}

/* export 6: X002 export 1 (11) */
ORIG(0x06070788) void x022_scene_files_11(void)
{
    x002_scene_files(11);
}

/* export 7: X002 export 1 (12) and the sheets at 0x00210000 and 0x002E8000 registered again */
ORIG(0x0607079C) void x022_scene_files_12(void)
{
    x002_scene_files(12);
    x005_sheet_register(0x00210000);
    x005_sheet_register(0x002E8000);
}

/* export 94: every sprite object (kind 1) in use freed (X005 export 12) */
ORIG(0x060707CC) void x022_sprites_free_all(void)
{
    u8 *o = X005_POOL;
    s32 i;
    for (i = 0; i <= X005_OBJ_LAST; i++, o += 116)
        if (MEM32(o) && (o[92] & 15) == 1)
            x005_obj_free(o);
}

/* export 8: the scene's actors from a table: every sprite object freed, the loads finished, X008 export 3 (table), a
 * frame waited; the camera object put at the leader's actor and following it; X002 export 68 */
ORIG(0x06070814) void x022_cutscene_start(u32 table)
{
    u8 *o, *c;
    x022_sprites_free_all();
    s1st_load_wait();
    x008_actors_init(table);
    s1st_frame_wait(1);
    o = x008_actor(GS[0x100]);
    c = x005_camera_target();
    if (c && o) {
        x005_obj_set_pos(c, MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
        MEM32(c + 108) = (u32)o;
    }
    x002_overlay_in();
}

/* export 9: a table's actors added from the next free id (X008 exports 4, 2) */
ORIG(0x06070898) void x022_actors_add(u32 table)
{
    x008_actors_place(table, x008_actor_next_id());
}

/* export 10: the talk table (0x06023AB0) */
ORIG(0x060708B8) void x022_set_talk(u32 t)
{
    MEM32(0x06023AB0) = t;
}

/* export 11: a character joins the force (X002 export 23; with flags 0x100 instead its force nibble the current
 * group, GS +0x102): message 0x38 + (flags & 15) with its class and name, jingle 0x107 (0x103 with flags 0x80),
 * waited for, 2 frames, the windows closed */
ORIG(0x060708C4) void x022_join_force(s32 chr, s32 flags)
{
    u8 *r = x002_record(chr);
    if (flags & 0x100)
        x002_nibble_set(chr << 2, GS[0x102]);
    else
        x002_force_join(chr);
    x003_msg_arg_set(CLS_REC(r), 3);
    x003_msg_arg_set(chr, 1);
    x003_say((flags & 15) + 0x38, 0xA0, 120, 1);
    s1st_sound((flags & 0x80) ? 0x103 : 0x107);
    s1st_sound_wait();
    s1st_frame_wait(2);
    x003_close_all();
}

/* export 12: one or two characters join (X002 export 23): message 0x38 (one) or 0x3A (two; the class and name
 * arguments the second's), jingle 0x107, waited for, 2 frames, the windows closed */
ORIG(0x06070990) void x022_join_force2(s32 a, s32 b)
{
    u8 *r = x002_record(a);
    x002_force_join(a);
    x003_msg_arg_set(CLS_REC(r), 3);
    x003_msg_arg_set(a, 1);
    if (b) {
        r = x002_record(b);
        x002_force_join(b);
        x003_msg_arg_set(CLS_REC(r), 3);
        x003_msg_arg_set(b, 1);
        x003_say(0x3A, 0xA0, 120, 1);
    } else
        x003_say(0x38, 0xA0, 120, 1);
    s1st_sound(0x107);
    s1st_sound_wait();
    s1st_frame_wait(2);
    x003_close_all();
}

/* export 13: an item to a member with room (X002 export 44): none, -1; message msg (0: 0x3B, -1: none) with the
 * item, jingle 0x108, waited for, 2 frames, the windows closed; when the one who took it isn't the leader (GS
 * +0x100) message 0x3C with the item and that member. Returns the member */
ORIG(0x06070A4C) s32 x022_give_item_force(s32 item, s32 msg)
{
    s32 who = x002_give_force(item);
    if (who == -1)
        return -1;
    if (!msg) {
        x003_msg_arg_set(item, 2);
        x003_say(0x3B, 0xA0, 120, 1);
    } else if (msg != -1) {
        x003_msg_arg_set(item, 2);
        x003_say(msg, 0xA0, 120, 1);
    }
    s1st_sound(0x108);
    s1st_sound_wait();
    s1st_frame_wait(2);
    x003_close_all();
    if (who != GS[0x100]) {
        x003_msg_arg_set(item, 2);
        x003_msg_arg_set(who, 1);
        x003_say(0x3C, 0xA0, 120, 1);
    }
    return who;
}

/* export 14: an item to a character (X002 export 43): -1 when it has no room; message msg (0: 0x3D, -1: none) with
 * the character and the item, jingle 0x108, waited for, the windows closed. Returns the character */
ORIG(0x06070B14) s32 x022_give_item_to(s32 item, s32 msg, s32 chr)
{
#if OPT_FIX_COUNTER_ITEMS
    /* the Ruins of the Wise gift (this export's only caller) was given to the unit whose turn it was: a boss that fell on its own
     * turn (or an allied beast) is no receiver. A non-character becomes the character whose counter felled it (the tag
     * entry 0x7F00 + id of X013's drop list, kept in X002's buffer), else the force leader; a full bag falls to the leader,
     * then the caller's own HQ branch (-1) */
    s32 lead = GS[0x100];
    if (chr > 59) {
        s16 *l = *(s16 **)0x0602A360;
        chr = lead;
        for (; *l != 0 && *l != -1; l++)
            if (*l >= 0x7F00) chr = *l - 0x7F00;
    }
    if (x002_give_member(chr, item) < 0) {
        if (chr == lead || x002_give_member(lead, item) < 0)
            return -1;
        chr = lead;
    }
#else
    if (x002_give_member(chr, item) < 0)
        return -1;
#endif
    if (!msg) {
        x003_msg_arg_set(chr, 1);
        x003_msg_arg_set(item, 2);
        x003_say(0x3D, 0xA0, 120, 1);
    } else if (msg != -1) {
        x003_msg_arg_set(chr, 1);
        x003_msg_arg_set(item, 2);
        x003_say(msg, 0xA0, 120, 1);
    }
    s1st_sound(0x108);
    s1st_sound_wait();
    x003_close_all();
    return chr;
}

/* export 15: nothing */
ORIG(0x06070BB8) void x022_nothing15(void)
{
}

/* nothing (not called) */
ORIG(0x06070BBC) void x022_nothing(void)
{
}

/* export 93: a yes/no question asked of the actor: the pad's release waited for; pos 0 places the window by the
 * last speaker's place on the screen (below the middle: 1), -1 is 0; X021 export 13's answer (0 Yes), the message windows
 * and the speaker's portrait closed, the actor's animation 3 (yes) or 4 (no) played to its end. Returns the answer */
ORIG(0x06070BC0) s32 x022_ask_yes_no(s32 actor, s32 pos)
{
    u8 *lead = x008_actor(MEM32(SPEAKER));
    s32 v[3], out[2], r;
    while (MEM16(PAD_HELD))
        s1st_frame_wait(1);
    if (!pos) {
        if (lead) {
            s1st_15676();
            s1st_9BF8(CAMERA_POS, CAMERA_AT, MEMS16(CAMERA_ROLL));
            v[0] = MEM32(lead + 12);
            v[1] = MEM32(lead + 16) - MEM32(lead + 24);
            v[2] = MEM32(lead + 20);
            s1st_C9F4(v, out);
            s1st_15650();
            if ((s32)((u32)out[1] + 120) > 120)
                pos = 1;
        }
    } else if (pos == -1)
        pos = 0;
    r = x021_yes_no(pos);
    x003_close_all();
    x022_portrait_close(MEM32(SPEAKER));
    x022_actor_set_anim(actor, r ? 4 : 3);
    x022_actor_wait_anim(actor);
    return r;
}

/* export 16: the actor's portrait read ahead (export 99) unless it has none, is loaded already or skipping */
ORIG(0x06070CC8) void x022_portrait_preload(s32 actor)
{
    s32 f = x002_face(actor);
    if (f == -1)
        return;
    if (x022_face_status(f) == 1)
        return;
    if (FADE[2])
        return;
    x022_face_prefetch(f);
}

/* export 20: the actor's portrait opened at (x, y) (export 101), its face loaded first when it isn't (the older of
 * the two kept faces freed) */
ORIG(0x06070D08) void x022_portrait_open(s32 actor, s32 x, s32 y, s32 pflags)
{
    s32 f = x002_face(actor);
    if (f == -1)
        return;
    if (x022_face_status(f) != 1) {
        if (FACE_CACHE[1] != -1)
            x022_face_free(FACE_CACHE[1]);
        x022_face_load(f);
        FACE_CACHE[1] = FACE_CACHE[0];
        FACE_CACHE[0] = f;
    }
    x022_portrait_open_face(f, x, y, 1, pflags);
}

/* export 21: the actor's portrait closed (export 102) */
ORIG(0x06070D88) void x022_portrait_close(s32 actor)
{
    s32 f = x002_face(actor);
    if (f != -1)
        x022_portrait_close_face(f);
}

/* export 23: the actor's face dropped from the two kept (export 103) */
ORIG(0x06070DA8) void x022_portrait_forget(s32 actor)
{
    s32 f = x002_face(actor), i, k;
    if (f == -1)
        return;
    for (i = 0; i <= 1; i++)
        if (FACE_CACHE[i] == f) {
            x022_face_free(FACE_CACHE[i]);
            for (k = i; k < 1; k++)
                FACE_CACHE[k] = FACE_CACHE[k + 1];
            FACE_CACHE[k] = -1;
        }
}

/* export 22: the eye and mouth modes of the actor's face's portraits set (0x06074D4C, pflags n) */
ORIG(0x06070E24) void x022_portrait_set(s32 actor, s32 n)
{
    s32 f = x002_face(actor);
    if (f != -1)
        x022_face_modes(f, n);
}

/* export 17: the message to show next */
ORIG(0x06070E48) void x022_msg_set(s32 id)
{
    FADE[5] = id;
}

/* export 18: the current message (then the next) said by who (an actor; 0x1000 / 0x2000 the portrait right / left;
 * the speaker noted at 0x06077534): its portrait opened (export 20) beside the message, which goes by the speaker's
 * place on the screen; nothing but the count while skipping. The portrait stays open */
ORIG(0x06070E54) void x022_say_keep(s32 who, s32 pflags)
{
    s32 a = who & 0xFFF, side = who & 0xF000, sx, sy, x, y, px, py;
    u8 *o = x008_actor(a);
    MEM32(SPEAKER) = a;
    x022_ff_check();
    if (!FADE[2]) {
        x022_say_point(o, &sx, &sy);
        x022_say_place(sx, sy, o != 0, side, &x, &y, &px, &py);
#ifdef PLATFORM_PC
        pflags |= WIDE_DLG_PLACED;      /* (W3 (3)) px moved with the message already */
#endif
        x022_portrait_open(a, px, py, pflags);
        x003_say(FADE[5], x, y, 1 | X022_SAY_GO(x002_face(a) != -1, x, px));   /* (v3) with its portrait */
    }
    FADE[5] = FADE[5] + 1;
}

/* export 19: export 18, then the speaker's portrait closed */
ORIG(0x0607101C) void x022_say(s32 who, s32 pflags)
{
    x022_say_keep(who, pflags);
    x022_portrait_close(who & 0xFFF);
}

/* export 24: export 25, then the face's portrait closed */
ORIG(0x06071040) void x022_say_face(s32 who, s32 pflags, s32 face)
{
    x022_say_face_keep(who, pflags, face);
    x022_portrait_close_face(face);
}

/* export 25: export 18 with the portrait of face (loaded first when it isn't, the older kept face freed) */
ORIG(0x06071060) void x022_say_face_keep(s32 who, s32 pflags, s32 face)
{
    s32 a = who & 0xFFF, side = who & 0xF000, sx, sy, x, y, px, py;
    u8 *o = x008_actor(a);
    MEM32(SPEAKER) = a;
    x022_ff_check();
    if (!FADE[2]) {
        x022_say_point(o, &sx, &sy);
        x022_say_place(sx, sy, o != 0, side, &x, &y, &px, &py);
        if (x022_face_status(face) != 1) {
            if (FACE_CACHE[1] != -1)
                x022_face_free(FACE_CACHE[1]);
            x022_face_load(face);
            FACE_CACHE[1] = FACE_CACHE[0];
            FACE_CACHE[0] = face;
        }
#ifdef PLATFORM_PC
        pflags |= WIDE_DLG_PLACED;      /* (W3 (3)) px moved with the message already */
#endif
        x022_portrait_open_face(face, px, py, 1, pflags);
        x003_say(FADE[5], x, y, 1 | X022_SAY_GO(X022_FACE_SHOWN(face), x, px));   /* (v3) with its portrait */
    }
    FADE[5] = FADE[5] + 1;
}

/* export 26: export 27, then the face's portrait closed */
ORIG(0x06071270) void x022_say_at(s32 face, s32 pflags, s32 dx, s32 dy)
{
    x022_say_at_keep(face, pflags, dx, dy);
    x022_portrait_close_face(face);
}

/* export 27: the current message (then the next) with the portrait of face, about (dx, dy) from the middle of the
 * screen (as export 18 places them, the portrait away from the middle; while skipping the offset from the corner,
 * the message still said) */
ORIG(0x06071290) void x022_say_at_keep(s32 face, s32 pflags, s32 dx, s32 dy)
{
    s32 x, y, px, py;
    x022_ff_check();
    if (!FADE[2]) {
        dx += 160;
        dy += 120;
    }
    x022_say_place(dx, dy, 1, 0, &x, &y, &px, &py);
    if (x022_face_status(face) != 1) {
        if (FACE_CACHE[1] != -1)
            x022_face_free(FACE_CACHE[1]);
        x022_face_load(face);
        FACE_CACHE[1] = FACE_CACHE[0];
        FACE_CACHE[0] = face;
    }
#ifdef PLATFORM_PC
    pflags |= WIDE_DLG_PLACED;          /* (W3 (3)) px moved with the message already */
#endif
    x022_portrait_open_face(face, px, py, 1, pflags);
    x003_say(FADE[5], x, y, 1 | X022_SAY_GO(X022_FACE_SHOWN(face), x, px));   /* (v3) with its portrait */
    FADE[5] = FADE[5] + 1;
}

/* export 70: a colour offset fade to (r, g, b) on the screens of mask over frames (1ST 0x0601417C) */
ORIG(0x060713F4) void x022_fade_color_ex(u32 mask, s32 frames, s32 r, s32 g, s32 b)
{
    s16 c[3];
    c[0] = r;
    c[1] = g;
    c[2] = b;
    s1st_fade(mask, (s16)frames, c);
}

/* export 71: export 70 with the cutscene's mask and length (0x06023AF0, 0x06023AF4) */
ORIG(0x0607141C) void x022_fade_color(s32 r, s32 g, s32 b)
{
    x022_fade_color_ex(FADE[0], (s16)FADE[1], (s16)r, (s16)g, (s16)b);
}

/* export 72: the fade-in target colour */
ORIG(0x0607144C) void x022_set_color_base(s32 r, s32 g, s32 b)
{
    COLOUR_BASE[0] = r;
    COLOUR_BASE[1] = g;
    COLOUR_BASE[2] = b;
}

/* export 73: a flash: the flash sequence's step (speed / 4 + 1) and the sequence started on the cutscene's mask */
ORIG(0x06071460) void x022_flash(s32 speed)
{
    MEM16(FLASH_TABLE + 18) = (s16)speed / 4 + 1;
    s1st_sequence(FADE[0], FLASH_TABLE);
}

/* export 74: frames waited until the colour sequence ends */
ORIG(0x06071494) void x022_flash_wait(void)
{
    PC_WAIT_DECL(pcw)
    while (PC_WAIT_WHILE(pcw, "x022_flash_wait", MEM32(SEQUENCE)))
        s1st_frame_wait(1);
}

/* export 28: an actor's object; a missing one: its id on the debug screen and a dummy object (0x060773C0) */
ORIG(0x060714D8) u8 *x022_actor_get(s32 a)
{
    u8 *o = x008_actor(a);
    if (o)
        return o;
    s1st_debug_print(0x060714C0, 10, 10);
    s1st_14354(a, 10, 11);
    return (u8 *)DUMMY_OBJ;
}

/* export 29: an actor's speed (+52) and acceleration (+56) */
ORIG(0x06071518) void x022_actor_set_speed(s32 a, s32 speed, s32 accel)
{
    u8 *o = x008_actor(a);
    if (o) {
        MEM32(o + 56) = accel;
        MEM32(o + 52) = speed;
    }
}

/* export 30: an actor's script started (X005 export 5), its +98 bit 0 set (facing its way) */
ORIG(0x0607153C) void x022_actor_run_script(s32 a, u32 script)
{
    u8 *o = x008_actor(a);
    if (o) {
        o[98] |= 1;
        x005_obj_set_script(o, script);
    }
}

/* export 31: an actor's script stopped (X005 export 22), its +98 bit 0 set */
ORIG(0x0607156C) void x022_actor_stop(s32 a)
{
    u8 *o = x008_actor(a);
    if (o) {
        o[98] |= 1;
        x005_obj_stop(o);
    }
}

/* export 32: frames waited until an actor's script ends (X005 export 28) */
ORIG(0x06071598) void x022_actor_wait_script(s32 a)
{
    u8 *o = x008_actor(a);
    if (o)
        x005_obj_wait_script(o);
}

/* export 33: an actor's move to (x, its height, z) (X005 export 4), its script running (+99 0) */
ORIG(0x060715B8) void x022_actor_walk_to(s32 a, s32 x, s32 z)
{
    u8 *o = x008_actor(a);
    if (o) {
        o[99] = 0;
        x005_obj_move_to(o, x, MEM32(o + 16), z);
    }
}

/* export 34: frames waited until an actor arrives (X005 export 20) */
ORIG(0x060715F0) void x022_actor_wait_move(s32 a)
{
    u8 *o = x008_actor(a);
    if (o)
        x005_obj_wait_move(o);
}

/* export 35: an actor stopped (X005 export 22) and put at (x, z), its velocity zeroed and its move target dropped
 * (+60 and +64 0x80000000, +60 twice; +68 is left) */
ORIG(0x06071610) void x022_actor_set_pos(s32 a, s32 x, s32 z)
{
    u8 *o = x008_actor(a);
    if (o) {
        x005_obj_stop(o);
        MEM32(o + 40) = 0;
        MEM32(o + 44) = 0;
        MEM32(o + 48) = 0;
        MEM32(o + 12) = x;
        MEM32(o + 20) = z;
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
#if OPT_FIX_TELEPORT_MOVE_TARGET
        MEM32(o + 68) = 0x80000000;
#else
        MEM32(o + 60) = 0x80000000;
#endif
    }
}

/* export 36: an actor's animation (X005 export 6) */
ORIG(0x0607165C) void x022_actor_set_anim(s32 a, s32 anim)
{
    u8 *o = x008_actor(a);
    if (o)
        x005_obj_set_anim(o, anim);
}

/* export 37: frames waited (90 at most) while a sprite actor's animation frame byte (instance +60) stays as it was */
ORIG(0x06071680) void x022_actor_wait_anim(s32 a)
{
    u8 *o = x008_actor(a), *s;
    s32 b, i;
    if (!o || o[92] != 1 || FF_ON)
        return;
    s = (u8 *)MEM32(o + 88);
    if (!MEM32(s + 36))
        return;
    b = (s8)s[60];
    for (i = 0; i <= 89; i++) {
        s1st_frame_wait(1);
        if ((s8)s[60] != b)
            break;
    }
}

/* export 38: the same while that byte is anim */
ORIG(0x060716E0) void x022_actor_wait_anim_id(s32 a, s32 anim)
{
    u8 *o = x008_actor(a), *s;
    s32 b, i;
    if (!o || o[92] != 1 || FF_ON)
        return;
    s = (u8 *)MEM32(o + 88);
    if (!MEM32(s + 36))
        return;
    b = (s8)s[60];
    if (b != anim)
        return;
    for (i = 0; i <= 89; i++) {
        s1st_frame_wait(1);
        if ((s8)s[60] != b)
            break;
    }
}

/* export 39: an actor hops: +93 bit 1 and an upward speed of 5.0 x h */
ORIG(0x06071748) void x022_actor_hop(s32 a, s32 h)
{
    u8 *o = x008_actor(a);
    if (o) {
        o[93] |= 2;
        MEM32(o + 44) = h * 0xFFFB0000;
    }
}

/* export 40: an actor's squash and stretch, n (1-3, at most 3) bounces: script 0x06075CDC + (3 - n) x 128 */
ORIG(0x06071778) void x022_actor_boing(s32 a, s32 n)
{
    u8 *o = x008_actor(a);
    if (!o || n <= 0)
        return;
    if (n > 3)
        n = 3;
    x005_obj_set_script(o, BOING_SCRIPTS + (3 - n) * 128);
}

/* export 42: frames waited while one actor turns toward another (X005 export 18) */
ORIG(0x060717B8) void x022_actor_turn_toward(s32 a, s32 b)
{
    u8 *oa = x008_actor(a), *ob = x008_actor(b);
    if (oa && ob)
        x005_turn_toward(oa, ob);
}

/* export 43: two actors turned to face each other (X005 export 17) */
ORIG(0x060717F0) void x022_actors_face_each_other(s32 a, s32 b)
{
    u8 *oa = x008_actor(a), *ob = x008_actor(b);
    if (oa && ob)
        x005_face_each_other(oa, ob);
}

/* export 44: an actor turned to the angle, 0x1000 a frame at most, a frame waited after each step */
ORIG(0x06071828) void x022_actor_turn_to(s32 a, s32 angle)
{
    s32 ang = (s16)angle, cur, d;
    u8 *o = x008_actor(a);
    if (!o)
        return;
    if (FF_ON) {                                /* (a cutscene run unseen to its middle: turned at once) */
        MEM16(o + 8) = ang;
        return;
    }
    for (;;) {
        cur = MEMS16(o + 8);
        d = (s16)(ang - cur);
        if (!d)
            break;
        if (d > 0x1000)
            d = 0x1000;
        if (d < -0x1000)
            d = -0x1000;
        MEM16(o + 8) = d + cur;
        s1st_frame_wait(1);
    }
}

/* export 45: an actor vanishes: its script 0x06075E74 (parked off the map) and an effect object (sprite 0x1186, kind
 * 1) at its place, on the ground, without a shadow, script 0x06075E60 */
ORIG(0x0607188C) void x022_actor_vanish_fx(s32 a)
{
    u8 *o = x008_actor(a), *e;
    if (!o)
        return;
    x005_obj_set_script(o, VANISH_SCRIPT);
    e = x005_obj_create(0x1186, MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
    if (e) {
        e[93] = 0;
        e[98] |= 2;
        e[92] |= 64;
        x005_obj_set_script(e, PUFF_SCRIPT);
    }
}

/* export 41: a sprite actor's instance words +4 and +28 set by m: 0 0x428 and -1, 1 0x42C and 0x1798, 2 0x42A and
 * -1; other m nothing */
ORIG(0x060718FC) void x022_actor_sprite_mode(s32 a, s32 m)
{
    u8 *o = x008_actor(a), *s;
    if (!o || o[92] != 1)
        return;
    s = (u8 *)MEM32(o + 88);
    if (m == 1) {
        MEM16(s + 4) = 0x042C;
        MEM16(s + 28) = 0x1798;
    } else if (m == 0) {
        MEM16(s + 4) = 0x0428;
        MEM16(s + 28) = 0xFFFF;
    } else if (m == 2) {
        MEM16(s + 4) = 0x042A;
        MEM16(s + 28) = 0xFFFF;
    }
}

/* export 83: an actor's script run with another actor (target's low byte) as its +108; unless target 0x10000 also
 * +104 40, twice the other's acceleration, its speed, +97 0 */
ORIG(0x06071978) void x022_actor_run_script_tgt(s32 a, s32 target, u32 script)
{
    u8 *o = x008_actor(a), *t = x008_actor((u8)target);
    if (!o || !t)
        return;
    MEM32(o + 108) = (u32)t;
    if (!(target & 0x10000)) {
        MEM16(o + 104) = 40;
        MEM32(o + 56) = MEM32(t + 56) * 2;
        MEM32(o + 52) = MEM32(t + 52);
        o[97] = 0;
    }
    x005_obj_set_script(o, script);
}

/* export 84: an actor's script run with arg in its +104 */
ORIG(0x060719E0) void x022_actor_run_script_arg(s32 a, s32 arg, u32 script)
{
    u8 *o = x008_actor(a);
    if (o) {
        MEM16(o + 104) = (s16)arg;
        x005_obj_set_script(o, script);
    }
}

/* export 96: a unit's map cell from its actor's place (record +124 x, +126 z, 32 units a cell) and its height there
 * (+125, the high byte of the cell's word in the 64 x 64 map at 0x060B6000) */
ORIG(0x06071A10) void x022_unit_sync_grid(s32 unit)
{
    u8 *o = x008_actor(unit), *r;
    if (!o)
        return;
    r = x002_record(unit);
    r[124] = MEMS32(o + 12) / 0x200000;
    r[126] = MEMS32(o + 20) / 0x200000;
    r[125] = MEM8(0x060B6000 + r[126] * 128 + r[124] * 2);
}

/* the tint task: the 32 actors' colours sent to their Gouraud table (unless 0x060FFC13) */
ORIG(0x06071A8C) void x022_tint_task(void)
{
    if (!MEM8(0x060FFC13))
        s1st_dma_copy(MEM32(TINT_VRAM), (u32)TINT_COLOURS, 0x100);
}

/* export 46: actor tints begun: a sprite handle (none: nothing) laid out as a 16 x 16 Gouraud table, its colours
 * grey (0x4210), the task (priority 0), no actors */
ORIG(0x06071ABC) void x022_tint_begin(void)
{
    s32 h = s1st_handle_alloc(), i;
    if (h == 0x280)
        return;
    MEM32(TINT_VRAM) = s1st_handle_layout(h, 16, 16, 2, 0x060B0000, 0);
    for (i = 0; i <= 127; i++)
        TINT_COLOURS[i] = 0x4210;
    MEM16(TINT_HANDLE) = h;
    s1st_task_add(0x06071A8C, 0);
    for (i = 0; i <= 31; i++)
        TINT_ACTORS[i] = -1;
}

/* the first free tint entry taken (-2): its index, 32 for none */
ORIG(0x06071B4C) s32 x022_tint_take(void)
{
    s32 i;
    for (i = 0; i <= 31; i++)
        if (TINT_ACTORS[i] == -1) {
            TINT_ACTORS[i] = -2;
            break;
        }
    return i;
}

/* export 47: on 0 an actor added to the tints (an entry, grey, its sprite on that Gouraud table; none free: "full" on
 * the debug screen, the actor noted one past the table); else its four colours set */
ORIG(0x06071B80) void x022_actor_tint(s32 a, s32 on, s32 c0, s32 c1, s32 c2, s32 c3)
{
    s32 k;
    u16 d0 = c0, d1 = c1, d2 = c2, d3 = c3;
    if (!on) {
        k = x022_tint_take();
        d0 = d1 = d2 = d3 = 0x4210;
#if OPT_FIX_ACTOR_TINT
        if (k > 31) {
            s1st_debug_print(0x06071B70, 18, 12);
            return;
        }
#endif
        x022_actor_gouraud(a, 1, MEM32(TINT_VRAM) + k * 8);
        TINT_ACTORS[k] = a;
#if !OPT_FIX_ACTOR_TINT
        if (k > 31)
            s1st_debug_print(0x06071B70, 18, 12);
#endif
    } else {
        for (k = 0; k <= 31; k++)
            if (TINT_ACTORS[k] == a)
                break;
    }
    if ((u32)k > 31)
        return;
    TINT_COLOURS[k * 4] = d0;
    TINT_COLOURS[k * 4 + 1] = d1;
    TINT_COLOURS[k * 4 + 2] = d2;
    TINT_COLOURS[k * 4 + 3] = d3;
}

/* export 48: the tints ended: the task, the handle, and every tinted actor's Gouraud off */
ORIG(0x06071C4C) void x022_tint_end(void)
{
    s32 i, a;
    s1st_task_remove(0x06071A8C);
    s1st_handle_free(MEMS16(TINT_HANDLE));
    for (i = 0; i <= 31; i++) {
        a = TINT_ACTORS[i];
        if (a >= 0)
            x022_actor_gouraud(a, 0, MEM32(TINT_VRAM));
    }
}

/* a sprite actor's Gouraud on (instance +4 0x42C, +28 the table's VDP1 address / 8) or off (0x428, -1) */
ORIG(0x06071CA8) void x022_actor_gouraud(s32 a, s32 on, s32 table)
{
    u8 *o = x008_actor(a), *s;
    if (!o || o[92] != 1)
        return;
    s = (u8 *)MEM32(o + 88);
    if (on) {
        MEM16(s + 4) = 0x042C;
        MEM16(s + 28) = table / 8;
    } else {
        MEM16(s + 4) = 0x0428;
        MEM16(s + 28) = 0xFFFF;
    }
}

/* a sheet registered (X005 export 9) and in debug mode sound 0x201 */
ORIG(0x06071D14) void x022_sheet_register(u32 sheet)
{
    x005_sheet_register(sheet);
    if (DEBUG_ONLY(MEM8(DEBUG_ON)))
        s1st_sound(0x201);
}

/* export 4: characters' sprite sets loaded one after another from dest (a list of {id, variant} ended by -1; ids
 * past 59 skipped): each from its row of 0x06075EE0 by its class tier (X002 export 37) and variant bit 0, queued
 * (1ST 0x06012238) with 0x06071D14 registering it when loaded; one past 0x2FFFFF (dest 0x002D0000) or 0x28FFFF
 * (else) stops it with a line on the debug screen */
ORIG(0x06071D78) void x022_load_char_sprites(s16 *list, u32 dest)
{
    u32 d = dest;
    s32 id, v, i, tier, off, size;
    u8 *row, *e;
    for (;;) {
        id = *list++;
        v = *list++;
        if (id == -1)
            return;
        if ((u32)id > 59)
            continue;
        for (row = (u8 *)CHAR_SPRITES, i = 0; i <= 59; i++, row += 28)
            if (MEMS16(row) == id)
                break;
        tier = x002_class_tier(id);
        e = row + (tier * 2 + (v & 1)) * 4;
        off = MEM16(e + 4) * 2048;
        size = MEM16(e + 6) * 16;
        if (dest == 0x002D0000) {
            if ((s32)(d + size) > 0x2FFFFF) {
                s1st_debug_print(0x06071D40, 10, 10);
                return;
            }
        } else if ((s32)(d + size) > 0x28FFFF) {
            s1st_debug_print(0x06071D5C, 10, 10);
            return;
        }
        s1st_load_cb(MEMS16(row + 2), d, off, size, 0x06071D14, d);
        d += size;
    }
}

/* export 49: the camera follows an actor (its saved script back, +108 the actor; smooth 0 puts it there at once) */
ORIG(0x06071E68) void x022_camera_follow(s32 a, s32 smooth)
{
    u8 *o = x008_actor(a), *c;
    if (!o)
        return;
    x005_obj_set_script((u8 *)MEM32(CAMERA), MEM32(CAMERA_SCRIPT));
    c = (u8 *)MEM32(CAMERA);
    MEM32(c + 108) = (u32)o;
    if (!smooth) {
        MEM32(c + 12) = MEM32(o + 12);
        MEM32(c + 16) = MEM32(o + 16);
        MEM32(c + 20) = MEM32(o + 20);
    }
}

/* export 50: the same for a scene object (the scene's slot 6 below 0x4000, slot 7 from it) */
ORIG(0x06071EBC) void x022_camera_follow_sobj(s32 id, s32 smooth)
{
    u8 *o, *c;
    if (id > 0x3FFF)
        o = scene_obj2(id - 0x4000);
    else
        o = scene_obj((s16)id);
    if (!o)
        return;
    x005_obj_set_script((u8 *)MEM32(CAMERA), MEM32(CAMERA_SCRIPT));
    c = (u8 *)MEM32(CAMERA);
    MEM32(c + 108) = (u32)o;
    if (!smooth) {
        MEM32(c + 12) = MEM32(o + 12);
        MEM32(c + 16) = MEM32(o + 16);
        MEM32(c + 20) = MEM32(o + 20);
    }
}

/* export 51: the camera's speed and acceleration */
ORIG(0x06071F2C) void x022_camera_set_speed(s32 speed, s32 accel)
{
    u8 *c = (u8 *)MEM32(CAMERA);
    MEM32(c + 52) = speed;
    MEM32(c + 56) = accel;
}

/* export 52: the camera's speeds as at the cutscene's start */
ORIG(0x06071F3C) void x022_camera_reset_speed(void)
{
    u8 *c = (u8 *)MEM32(CAMERA);
    MEM32(c + 56) = MEM32(CAMERA_ACCEL);
    MEM32(c + 52) = MEM32(CAMERA_SPEED);
}

/* export 53: the camera stopped (X005 export 22) and moved to (x, y, z) (-1 keeps one): at once with glide 0
 * (its move target dropped, velocity zeroed), else as a move (X005 export 4) */
ORIG(0x06071F5C) void x022_camera_move(s32 x, s32 y, s32 z, s32 glide)
{
    u8 *c;
    x005_obj_stop((u8 *)MEM32(CAMERA));
    if (x == -1)
        x = MEM32(MEM32(CAMERA) + 12);
    if (y == -1)
        y = MEM32(MEM32(CAMERA) + 16);
    if (z == -1)
        z = MEM32(MEM32(CAMERA) + 20);
    if (!glide) {
        c = (u8 *)MEM32(CAMERA);
        MEM32(c + 12) = x;
        MEM32(c + 16) = y;
        MEM32(c + 20) = z;
        MEM32(c + 60) = 0x80000000;
        MEM32(c + 64) = 0x80000000;
        MEM32(c + 68) = 0x80000000;
        MEM32(c + 40) = 0;
        MEM32(c + 44) = 0;
        MEM32(c + 48) = 0;
    } else
        x005_obj_move_to((u8 *)MEM32(CAMERA), x, y, z);
}

/* export 54: frames waited until the camera arrives (X005 export 20) */
ORIG(0x06071FEC) void x022_camera_wait(void)
{
    x005_obj_wait_move((u8 *)MEM32(CAMERA));
}

/* export 55: the camera object */
ORIG(0x06072008) u8 *x022_camera_obj(void)
{
    return (u8 *)MEM32(CAMERA);
}

/* export 56: the camera's pitch and yaw turned by dp and dy degrees (16.16) over frames, speeding up for the first
 * half and slowing down for the second (a task, priority 0x100; an earlier one stopped); mode 1 also rolls */
ORIG(0x06072014) void x022_camera_rotate(s32 dp, s32 dy, s32 frames, s32 mode)
{
    s32 n, p, y;
    if (MEM32(ROT_LEFT))
        s1st_task_remove(0x06072110);
    MEM8(ROT_MODE) = (s8)mode;
    MEM32(ROT_HALF) = frames / 2;
    if (!MEM32(ROT_HALF))
        MEM32(ROT_HALF) = 1;
    n = MEMS32(ROT_HALF) * MEMS32(ROT_HALF) << 8;
    p = s1st_divfx(0x1000000, dp);
    y = s1st_divfx(0x1000000, dy);
    MEM32(ROT_AP) = s1st_divfx(n, p);
    MEM32(ROT_AY) = s1st_divfx(n, y);
    MEM32(ROT_P) = MEMS16(X005_CAMERA_BLOCK) * 360;
    MEM32(ROT_Y) = MEMS16(X005_CAMERA_BLOCK + 2) * 360;
    MEM32(ROT_VP) = 0;
    MEM32(ROT_VY) = 0;
    MEM32(ROT_LEFT) = MEM32(ROT_HALF) * 2;
    s1st_task_add(0x06072110, 0x100);
}

/* the rotation's frame: speeds up (first half) or down, the angles moved and written to X005's camera block and
 * angles; mode 1: the roll the yaw's speed / 360 x 4 (also 1ST's 0x06023A1C) and the sky redrawn (X006 export 28);
 * the task ends with its last frame */
ORIG(0x06072110) void x022_rotate_task(void)
{
    s16 *b, r;
    if (MEMS32(ROT_LEFT) > MEMS32(ROT_HALF)) {
        MEM32(ROT_VP) = MEM32(ROT_VP) + MEM32(ROT_AP);
        MEM32(ROT_VY) = MEM32(ROT_VY) + MEM32(ROT_AY);
        MEM32(ROT_P) = MEM32(ROT_P) + MEM32(ROT_VP);
        MEM32(ROT_Y) = MEM32(ROT_Y) + MEM32(ROT_VY);
    } else {
        MEM32(ROT_P) = MEM32(ROT_P) + MEM32(ROT_VP);
        MEM32(ROT_Y) = MEM32(ROT_Y) + MEM32(ROT_VY);
        MEM32(ROT_VP) = MEM32(ROT_VP) - MEM32(ROT_AP);
        MEM32(ROT_VY) = MEM32(ROT_VY) - MEM32(ROT_AY);
    }
    b = (s16 *)X005_CAMERA_BLOCK;
    b[0] = MEMS32(ROT_P) / 360;
    b[1] = MEMS32(ROT_Y) / 360;
    X005_CAMERA_ANGLES[0] = b[0];
    X005_CAMERA_ANGLES[1] = b[1];
    if ((s8)MEM8(ROT_MODE) == 1) {
        r = (s16)(MEMS32(ROT_VY) / 360) << 2;
        X005_CAMERA_ANGLES[2] = r;
        MEM16(CAMERA_ROLL) = r;
        x006_sky_redraw();
    }
    MEM32(ROT_LEFT) = MEM32(ROT_LEFT) - 1;
    if (!MEM32(ROT_LEFT))
        s1st_task_remove(0x06072110);
}

/* export 57: frames waited (151 at most) until the camera's rotation ends */
ORIG(0x06072274) void x022_camera_rotate_wait(void)
{
    s32 i;
    for (i = 0; MEM32(ROT_LEFT) && i <= 150; i++)
        s1st_frame_wait(1);
}

/* export 58: the camera's yaw turned to angle (16.16 degrees, whole degrees kept) the short way over frames */
ORIG(0x060722B0) void x022_camera_turn_to(s32 angle, s32 frames)
{
    s32 deg = (s16)(angle / 0x10000) % 360, d;
    d = (deg << 16) - MEMS16(X005_CAMERA_BLOCK + 2) * 360;
    if (d > 180 << 16)
        d -= 360 << 16;
    else if (d < -180 << 16)
        d += 360 << 16;
    x022_camera_rotate(0, d, frames, 0);
}

/* export 59: export 49 for an object */
ORIG(0x0607233C) void x022_camera_follow_obj(u8 *o, s32 smooth)
{
    u8 *c;
    if (!o)
        return;
    x005_obj_set_script((u8 *)MEM32(CAMERA), MEM32(CAMERA_SCRIPT));
    c = (u8 *)MEM32(CAMERA);
    MEM32(c + 108) = (u32)o;
    if (!smooth) {
        MEM32(c + 12) = MEM32(o + 12);
        MEM32(c + 16) = MEM32(o + 16);
        MEM32(c + 20) = MEM32(o + 20);
    }
}

/* export 60: nothing */
ORIG(0x06072388) void x022_nop60(void)
{
}

/* the camera info's frame (none without both objects): tracking, the two objects put at the camera's position and
 * the point it looks at (20 up); else the camera looks from eye at at: the distance and angles from one to the other
 * (the pitch from the direction turned back by the yaw) and the point it looks at moved to at at once (export 53) */
ORIG(0x0607238C) void x022_caminfo_apply(u8 *eye, u8 *at)
{
    u8 *e = (u8 *)MEM32(CAMINFO_EYE), *t = (u8 *)MEM32(CAMINFO_AT);
    s32 v[3], u[3], h;
    if (!e || !t)
        return;
    if (MEM8(CAMINFO_TRACK)) {
        MEM32(e + 12) = MEM32(CAMERA_POS);
        MEM32(e + 16) = MEM32(CAMERA_POS + 4) + 0x140000;
        MEM32(e + 20) = MEM32(CAMERA_POS + 8);
        MEM32(t + 12) = MEM32(CAMERA_AT);
        MEM32(t + 16) = MEM32(CAMERA_AT + 4) + 0x140000;
        MEM32(t + 20) = MEM32(CAMERA_AT + 8);
        return;
    }
    MEM32(X005_CAMERA_BLOCK + 4) = -x022_dir((s32 *)(eye + 12), (s32 *)(at + 12), v);
    h = s1st_sqrtfx(s1st_mulfx(v[0], v[0]) + s1st_mulfx(v[2], v[2]));
    u[0] = s1st_divfx(h, v[0]);
    u[1] = 0;
    u[2] = s1st_divfx(h, v[2]);
    MEM16(X005_CAMERA_BLOCK + 2) = s1st_atan(v[2], v[0]);
    s1st_15676();
    s1st_09ADC((s16)-MEMS16(X005_CAMERA_BLOCK + 2));
    s1st_09BCC(v[0], v[1], v[2], u);
    MEM16(X005_CAMERA_BLOCK) = -s1st_atan(u[2], u[1]);
    s1st_15650();
    X005_CAMERA_ANGLES[0] = MEMS16(X005_CAMERA_BLOCK);
    X005_CAMERA_ANGLES[1] = MEMS16(X005_CAMERA_BLOCK + 2);
    *X005_CAMERA_DIST = MEM32(X005_CAMERA_BLOCK + 4);
    x022_camera_move(MEM32(at + 12), MEM32(at + 16), MEM32(at + 20), 0);
}

/* the unit vector from one point to another in out (the steps / 16 first, against overflow); the distance returned */
ORIG(0x060724F4) s32 x022_dir(s32 *from, s32 *to, s32 *out)
{
    s32 d[3], len;
    d[0] = to[0] - from[0];
    d[1] = to[1] - from[1];
    d[2] = to[2] - from[2];
    d[0] = s1st_divfx(0x100000, d[0]);
    d[1] = s1st_divfx(0x100000, d[1]);
    d[2] = s1st_divfx(0x100000, d[2]);
    len = s1st_sqrtfx(s1st_mulfx(d[0], d[0]) + s1st_mulfx(d[1], d[1]) + s1st_mulfx(d[2], d[2]));
    out[0] = s1st_divfx(len, d[0]);
    out[1] = s1st_divfx(len, d[1]);
    out[2] = s1st_divfx(len, d[2]);
    return len << 4;
}

/* the camera info task */
ORIG(0x0607259C) void x022_caminfo_task(void)
{
    x022_caminfo_apply((u8 *)MEM32(CAMINFO_EYE), (u8 *)MEM32(CAMINFO_AT));
}

/* export 61: the camera info begun: no objects, not tracking, the task (priority 0x100) */
ORIG(0x060725C0) void x022_caminfo_begin(void)
{
    MEM32(CAMINFO_EYE) = 0;
    MEM32(CAMINFO_AT) = 0;
    MEM8(CAMINFO_TRACK) = 0;
    s1st_task_add(0x0607259C, 0x100);
}

/* export 62: the camera info's two objects; place 1 also puts them at the camera's position and the point it looks
 * at (20 up, +93 0; either missing: "CAMINFO SET ERROR" on the debug screen) */
ORIG(0x0607260C) void x022_caminfo_set(u8 *eye, u8 *at, s32 place)
{
    MEM32(CAMINFO_EYE) = (u32)eye;
    MEM32(CAMINFO_AT) = (u32)at;
    if ((s8)place != 1)
        return;
    if (!eye || !at) {
        s1st_debug_print(0x060725F8, 20, 8);
        return;
    }
    MEM32(eye + 12) = MEM32(CAMERA_POS);
    MEM32(eye + 16) = MEM32(CAMERA_POS + 4) + 0x140000;
    MEM32(eye + 20) = MEM32(CAMERA_POS + 8);
    eye[93] = 0;
    MEM32(at + 12) = MEM32(CAMERA_AT);
    MEM32(at + 16) = MEM32(CAMERA_AT + 4) + 0x140000;
    MEM32(at + 20) = MEM32(CAMERA_AT + 8);
    at[93] = 0;
}

/* export 63: the camera info ended */
ORIG(0x0607268C) void x022_caminfo_end(void)
{
    s1st_task_remove(0x0607259C);
}

/* export 64: the camera info's objects follow the camera */
ORIG(0x060726A4) void x022_caminfo_track_on(void)
{
    MEM8(CAMINFO_TRACK) = 1;
}

/* export 65: the camera follows them again */
ORIG(0x060726B0) void x022_caminfo_track_off(void)
{
    MEM8(CAMINFO_TRACK) = 0;
}

/* export 66: an object (+93 and +99 0) moves to (x, y, z) (X005 export 4) */
ORIG(0x060726BC) void x022_obj_move(u8 *o, s32 x, s32 y, s32 z)
{
    if (o) {
        o[93] = 0;
        o[99] = 0;
        x005_obj_move_to(o, x, y, z);
    }
}

/* export 67: frames waited until an object arrives */
ORIG(0x060726E0) void x022_obj_wait(u8 *o)
{
    if (o)
        x022_obj_wait_arrive(o);
}

/* frames waited (900 at most) until an object arrives */
ORIG(0x060726F8) void x022_obj_wait_arrive(u8 *o)
{
    s32 i;
    for (i = 0; i <= 899; i++) {
        if (x022_obj_arrived(o))
            break;
        s1st_frame_wait(1);
    }
}

/* an object's move over (no target x, y, z): its velocity zeroed, 1; else 0 */
ORIG(0x06072734) s32 x022_obj_arrived(u8 *o)
{
    if (MEM32(o + 60) != 0x80000000 || MEM32(o + 64) != 0x80000000 || MEM32(o + 68) != 0x80000000)
        return 0;
    MEM32(o + 40) = 0;
    MEM32(o + 44) = 0;
    MEM32(o + 48) = 0;
    return 1;
}

/* export 68: an object stopped (X005 export 22) and put at (x, y, z) at once, velocity zeroed, its move target
 * dropped (+60 twice, sic: +68 is kept) */
ORIG(0x06072764) void x022_obj_place(u8 *o, s32 x, s32 y, s32 z)
{
    if (!o)
        return;
    x005_obj_stop(o);
    MEM32(o + 40) = 0;
    MEM32(o + 44) = 0;
    MEM32(o + 48) = 0;
    MEM32(o + 12) = x;
    MEM32(o + 16) = y;
    MEM32(o + 20) = z;
    MEM32(o + 60) = 0x80000000;
    MEM32(o + 64) = 0x80000000;
#if OPT_FIX_TELEPORT_MOVE_TARGET
    MEM32(o + 68) = 0x80000000;
#else
    MEM32(o + 60) = 0x80000000;
#endif
}

/* export 69: an object (+93 and +99 0) moves to (x, y, z) in frames: its speed and acceleration the distance (whole
 * units) / frames */
ORIG(0x060727B0) void x022_obj_move_timed(u8 *o, s32 x, s32 y, s32 z, s32 frames)
{
    s32 dx, dy, dz, v;
    if (!o || frames <= 0)
        return;
    dx = (s16)((x - MEMS32(o + 12)) / 0x10000);
    dy = (s16)((y - MEMS32(o + 16)) / 0x10000);
    dz = (s16)((z - MEMS32(o + 20)) / 0x10000);
    v = s1st_divfx(frames << 16, s1st_isqrt(dx * dx + dy * dy + dz * dz) << 16);
    MEM32(o + 56) = v;
    MEM32(o + 52) = v;
    o[93] = 0;
    o[99] = 0;
    x005_obj_move_to(o, x, y, z);
}

/* export 75: a scene object by id (missing: "ERROR OBJ NOT EXIST.(MODEL)" and the id on the debug screen, and a
 * dummy object) */
ORIG(0x0607287C) u8 *x022_sobj(s32 id)
{
    u8 *o = SOBJ(id);
    if (o)
        return o;
    s1st_debug_print(0x06072860, 10, 10);
    s1st_14354(id, 10, 11);
    return (u8 *)SOBJ_DUMMY;
}

/* export 76: a scene object's speed and acceleration */
ORIG(0x060728D8) void x022_sobj_set_speed(s32 id, s32 speed, s32 accel)
{
    u8 *o = SOBJ(id);
    if (o) {
        MEM32(o + 56) = accel;
        MEM32(o + 52) = speed;
    }
}

/* export 77: a scene object's script (X005 export 5) */
ORIG(0x06072914) void x022_sobj_set_script(s32 id, u32 script)
{
    u8 *o = SOBJ(id);
    if (o)
        x005_obj_set_script(o, script);
}

/* export 78: a scene object stopped (X005 export 22) */
ORIG(0x06072954) void x022_sobj_stop(s32 id)
{
    u8 *o = SOBJ(id);
    if (o)
        x005_obj_stop(o);
}

/* export 79: frames waited until a scene object's script ends (X005 export 28) */
ORIG(0x0607298C) void x022_sobj_wait_script(s32 id)
{
    u8 *o = SOBJ(id);
    if (o)
        x005_obj_wait_script(o);
}

/* export 80: a scene object moves to (x, its height, z) (X005 export 4) */
ORIG(0x060729C4) void x022_sobj_move(s32 id, s32 x, s32 z)
{
    u8 *o = SOBJ(id);
    if (o)
        x005_obj_move_to(o, x, MEM32(o + 16), z);
}

/* export 81: frames waited until a scene object arrives (X005 export 20) */
ORIG(0x06072A0C) void x022_sobj_wait_move(s32 id)
{
    u8 *o = SOBJ(id);
    if (o)
        x005_obj_wait_move(o);
}

/* export 82: export 68 for a scene object, its height kept */
ORIG(0x06072A44) void x022_sobj_place(s32 id, s32 x, s32 z)
{
    u8 *o = SOBJ(id);
    if (!o)
        return;
    x005_obj_stop(o);
    MEM32(o + 40) = 0;
    MEM32(o + 44) = 0;
    MEM32(o + 48) = 0;
    MEM32(o + 12) = x;
    MEM32(o + 20) = z;
    MEM32(o + 60) = 0x80000000;
    MEM32(o + 64) = 0x80000000;
#if OPT_FIX_TELEPORT_MOVE_TARGET
    MEM32(o + 68) = 0x80000000;
#else
    MEM32(o + 60) = 0x80000000;
#endif
}

/* export 85: nothing */
ORIG(0x06072AAC) void x022_nop85(void)
{
}

/* export 86: a spotlight: a map model's object (X006 export 5) with the spotlight script (none: "ERROR OBJ NOT
 * EXIST.(SPOT LIGHT)" on the debug screen, and a dummy object) */
ORIG(0x06072AD4) u8 *x022_spotlight(s32 id)
{
    u8 *o = x006_map_model_new((u16)id);
    if (!o) {
        s1st_debug_print(0x06072AB0, 10, 10);
        return (u8 *)SPOT_DUMMY;
    }
    x005_obj_set_script(o, SPOT_SCRIPT);
    return o;
}

/* export 87: an object's script (X005 export 5) */
ORIG(0x06072B1C) void x022_obj_set_script(u8 *o, u32 script)
{
    if (o)
        x005_obj_set_script(o, script);
}

/* export 88: an object stopped (X005 export 22) */
ORIG(0x06072B34) void x022_obj_stop(u8 *o)
{
    if (o)
        x005_obj_stop(o);
}

/* export 89: frames waited until an object's script ends (X005 export 28) */
ORIG(0x06072B4C) void x022_obj_wait_script(u8 *o)
{
    if (o)
        x005_obj_wait_script(o);
}

/* export 90: an object moves to (x, its height, z) (X005 export 4) */
ORIG(0x06072B64) void x022_obj_move_xz(u8 *o, s32 x, s32 z)
{
    if (o)
        x005_obj_move_to(o, x, MEM32(o + 16), z);
}

/* export 91: frames waited until an object arrives (X005 export 20) */
ORIG(0x06072B7C) void x022_obj_wait_move(u8 *o)
{
    if (o)
        x005_obj_wait_move(o);
}

/* export 92: export 68, the height kept */
ORIG(0x06072B94) void x022_obj_place_xz(u8 *o, s32 x, s32 z)
{
    if (!o)
        return;
    x005_obj_stop(o);
    MEM32(o + 40) = 0;
    MEM32(o + 44) = 0;
    MEM32(o + 48) = 0;
    MEM32(o + 12) = x;
    MEM32(o + 20) = z;
    MEM32(o + 60) = 0x80000000;
    MEM32(o + 64) = 0x80000000;
#if OPT_FIX_TELEPORT_MOVE_TARGET
    MEM32(o + 68) = 0x80000000;
#else
    MEM32(o + 60) = 0x80000000;
#endif
}

/* a balloon's frame (its script's callback): over its actor (+108; its +24 twice and the balloon's own above the
 * actor's feet, +93 0) and pulsing: +28 and +32 back to 0xC800 and 0x17000 every eighth frame (+104 counts), else
 * +0x800 and -0x1000 */
ORIG(0x06072BD8) s32 x022_balloon_frame(u8 *o)
{
    u8 *t = (u8 *)MEM32(o + 108);
    s16 n;
    if (t) {
        o[93] = 0;
        MEM32(o + 12) = MEM32(t + 12);
        MEM32(o + 16) = MEM32(t + 16) - (MEM32(t + 24) * 2 + MEM32(o + 24));
        MEM32(o + 20) = MEM32(t + 20);
    }
    n = MEMS16(o + 104);
    MEM16(o + 104) = n + 1;
    if (!(n & 7)) {
        MEM32(o + 28) = 0xC800;
        MEM32(o + 32) = 0x17000;
    } else {
        MEM32(o + 28) = MEM32(o + 28) + 0x800;
        MEM32(o + 32) = MEM32(o + 32) - 0x1000;
    }
    return 0;
}

/* export 95: a balloon (sprite 0x1187, its animation n & 15) over an actor: +104 0, +106 n, +108 the actor */
ORIG(0x06072C3C) void x022_actor_balloon(s32 a, s32 n)
{
    u8 *o = x008_actor(a), *e;
    if (!o)
        return;
    e = x005_obj_create(0x1187, MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
    if (!e)
        return;
    x005_obj_set_script(e, BALLOON_SCRIPT);
    x005_obj_set_anim(e, n & 15);
    MEM16(e + 104) = 0;
    MEM16(e + 106) = n;
    MEM32(e + 108) = (u32)o;
}

/* export 97: no portraits: each's face -1, its flags and counters 0 and its nine frame handles -1 */
ORIG(0x06072CA8) void x022_portraits_reset(void)
{
    s8 i, j;
    u8 *p;
    MEM8(PCOUNT) = 0;
    MEM32(PBYTES) = 0;
    MEM8(PC0) = 0;
    MEM8(PC1) = 0;
    MEM8(PC2) = -1;
    for (i = 0; i <= 2; i++) {
        p = PORTRAIT(i);
        MEM32(p) = -1;
        MEM16(p + 4) = 0;
        MEM16(p + 6) = 0;
        MEM16(p + 8) = 0;
        MEM16(p + 10) = 0;
        MEM16(p + 12) = 0;
        MEM16(p + 14) = 0;
        MEM16(p + 16) = 0;
        p[18] = 0;
        p[19] = 0;
        p[20] = 0;
        p[21] = 0;
        p[40] = 0;
        MEM16(p + 42) = 0;
        for (j = 0; j <= 8; j++)
            MEM16(PORTRAIT(i) + 22 + j * 2) = -1;
    }
}

/* the current portrait's sprite commands set up: flag 1 the face (+48: at 32, 32; image 0, +6 x +8 its size), flag 2
 * the eyes (+52: at +18, +19 from there; +10 x +12; flags 0x80 / 0x100 / 0x200 image 1 / 2 / 3, 0x400 image 1 in mode
 * 0xE0; an image whose handle +20 + 2k is not above 0 shows image -that instead, in mode 0xA0), flag 4 the mouth (+56:
 * at +20, +21; +14 x +16; flag 0x1000 or a handle +38 image 9 and +40 6, else image -+38 and +40 that); scale 1.0,
 * colour bank +64 | 0x2000, each image's VRAM address +112 + 4k / 8; then the portrait loaded (0x40), each part linked
 * into its list (+44; X003 export 11), a frame waited and the portrait task added (priority 0x100) */
ORIG(0x06072D74) void x022_portrait_show(void)
{
    u8 *p = PORTRAIT((s8)MEM8(PCUR)), *s, *src;
    s32 f, k, c, v;
    if (MEM16(p + 4) & 1) {
        s = (u8 *)MEM32(p + 48);
        MEM16(s + 8) = SP_BOX(MEM32(p)) / 2;
        MEM16(s + 10) = SP_BOX(MEM32(p)) / 2;
        MEM32(s + 12) = 0x10000;
        MEM16(s + 16) = 2;
        MEM16(s + 20) = 0xA0;
        MEM16(s + 22) = MEM32(p + 64) | 0x2000;
        MEM16(s + 26) = ((s16)(MEMS16(p + 6) / 8) << 8) | MEMS16(p + 8);
        MEM16(s + 24) = MEMS32(p + 112) >> 3;
        MEM16(s + 44) = 0;
        MEM16(s + 46) = 0;
    }
    p = PORTRAIT((s8)MEM8(PCUR));
    if (MEM16(p + 4) & 2) {
        s = (u8 *)MEM32(p + 52);
        MEM16(s + 8) = (s8)p[18] + 32;
        MEM16(s + 10) = (s8)p[19] + 32;
        MEM32(s + 12) = 0x10000;
        MEM16(s + 16) = 2;
        MEM16(s + 22) = MEM32(p + 64) | 0x2000;
        MEM16(s + 26) = ((s16)(MEMS16(p + 10) / 8) << 8) | MEMS16(p + 12);
        f = MEMS16(p + 4);
        k = 0;
        c = 0xA0;
        if (f & 0x80)
            k = 1;
        else if (f & 0x100)
            k = 2;
        else if (f & 0x200)
            k = 3;
        else if (f & 0x400) {
            k = 1;
            c = 0xE0;
        }
        if (k) {
            v = MEMS16(p + 20 + k * 2);
            if (v > 0) {
                MEM16(s + 20) = c;
                src = p + 112 + k * 4;
            } else {
                MEM16(s + 20) = 0xA0;
                src = p + 112 - v * 4;
            }
            MEM16(s + 24) = MEMS32(src) >> 3;
        }
        p = PORTRAIT((s8)MEM8(PCUR));
        s = (u8 *)MEM32(p + 52);
        MEM16(s + 44) = 0;
        MEM16(s + 46) = 0;
        MEM16(p + 42) = 0;
    }
    p = PORTRAIT((s8)MEM8(PCUR));
    if (MEM16(p + 4) & 4) {
        s = (u8 *)MEM32(p + 56);
        MEM16(s + 8) = (s8)p[20] + 32;
        MEM16(s + 10) = (s8)p[21] + 32;
        MEM32(s + 12) = 0x10000;
        MEM16(s + 16) = 2;
        MEM16(s + 20) = 0xA0;
        MEM16(s + 22) = MEM32(p + 64) | 0x2000;
        MEM16(s + 26) = ((s16)(MEMS16(p + 14) / 8) << 8) | MEMS16(p + 16);
        v = MEMS16(p + 38);
        if ((MEM16(p + 4) & 0x1000) || v > 0) {
            MEM16(s + 24) = MEMS32(p + 148) >> 3;
            p[40] = 6;
        } else {
            MEM16(s + 24) = MEMS32(p + 112 - v * 4) >> 3;
            p[40] = -v;
        }
        p = PORTRAIT((s8)MEM8(PCUR));
        s = (u8 *)MEM32(p + 56);
        MEM16(s + 44) = 0;
        MEM16(s + 46) = 0;
    }
    p = PORTRAIT((s8)MEM8(PCUR));
    MEM16(p + 4) = MEM16(p + 4) | 0x40;
    if (MEM16(p + 4) & 1)
        x003_cmd_link(MEM32(p + 44), (u8 *)MEM32(p + 48), 2);
    p = PORTRAIT((s8)MEM8(PCUR));
    if (MEM16(p + 4) & 2)
        x003_cmd_link(MEM32(p + 44), (u8 *)MEM32(p + 52), 2);
    p = PORTRAIT((s8)MEM8(PCUR));
    if (MEM16(p + 4) & 4)
        x003_cmd_link(MEM32(p + 44), (u8 *)MEM32(p + 56), 2);
    s1st_frame_wait(1);
    s1st_task_add(0x0607313C, 0x100);
}

/* the portrait task: each open portrait's eyes (window open, flag 8; eyes, flag 2): modes 0x400 and 0x200 hold image 1
 * (in mode 0xE0) and 3; else a counter (+42) grows by a random step and the eyes go through image 2 (counter past
 * 20, flag 0x20 set), image 1 with 0x80 or 2 with 0x100 (past 3; 0x10 set, 0x20 cleared), image 2 (past 350; 0x20)
 * and image 3 (past 3; both cleared); then the current portrait's mouth (flag 4), every other frame: image 9 with flag
 * 0x1000, else image 3 + the speaker's mouth (6 when that is 0, and it is zeroed when the last image repeated), the
 * repeats counted (0x060776C1, the last image 0x060776C2) */
ORIG(0x0607313C) void x022_portrait_task(void)
{
    s8 i;
    u8 *p, *r;
    s32 f, k, c, m;
    for (i = 0; i < (s8)MEM8(PCOUNT); i++) {
        p = PORTRAIT(i);
        f = MEMS16(p + 4);
        if (!(f & 8) || !(f & 2))
            continue;
        c = 0xA0;
        if (f & 0x400) {
            k = 1;
            c = 0xE0;
        } else if (f & 0x200)
            k = 3;
        else if (f & 0x10) {
            if (f & 0x20) {
                MEM16(p + 42) = MEM16(p + 42) + x022_blink_step(p, 50);
                if (MEM16(p + 42) <= 3)
                    continue;
                MEM16(p + 42) = 0;
                MEM16(p + 4) = MEM16(p + 4) & ~0x10 & ~0x20;
                k = 3;
            } else {
                MEM16(p + 42) = MEM16(p + 42) + x022_blink_step(p, 20);
                if (MEM16(p + 42) <= 350)
                    continue;
                MEM16(p + 42) = 0;
                MEM16(p + 4) = MEM16(p + 4) | 0x20;
                k = 2;
            }
        } else if (f & 0x20) {
            MEM16(p + 42) = MEM16(p + 42) + x022_blink_step(p, 50);
            if (MEM16(p + 42) <= 3)
                continue;
            MEM16(p + 42) = 0;
            f = MEM16(p + 4) | 0x10;
            MEM16(p + 4) = f & ~0x20;
            if (f & 0x80)
                k = 1;
            else if (f & 0x100)
                k = 2;
            else
                continue;
        } else {
            MEM16(p + 42) = MEM16(p + 42) + x022_blink_step(p, 20);
            if (MEM16(p + 42) <= 20)
                continue;
            MEM16(p + 42) = 0;
            MEM16(p + 4) = MEM16(p + 4) | 0x20;
            k = 2;
        }
        r = p + 20 + k * 2;
        if (MEMS16(r) > 0) {
            MEM16(MEM32(p + 52) + 20) = c;
            MEM16(MEM32(p + 52) + 24) = MEMS32(p + 112 + k * 4) >> 3;
        } else {
            MEM16(MEM32(p + 52) + 20) = 0xA0;
            MEM16(MEM32(p + 52) + 24) = MEMS32(p + 112 - MEMS16(r) * 4) >> 3;
        }
    }
    p = PORTRAIT((s8)MEM8(PCUR));
    if (!(MEM16(p + 4) & 8))
        return;
    m = (s8)MEM32(MOUTH);
    if (!MEM8(PC0)) {
        MEM8(PC0) = MEM8(PC0) + 1;
        return;
    }
    if (MEM8(PC1)) {
        MEM32(MOUTH) = 0;
        MEM8(PC1) = 0;
    }
    if (!MEM32(MOUTH))
        m = 6;
    f = MEMS16(p + 4);
    if (!(f & 4))
        return;
    if (f & 0x1000) {
        MEM16(MEM32(p + 56) + 24) = MEMS32(p + 148) >> 3;
        p[40] = 6;
        return;
    }
    if ((s8)p[40] == m + 3)
        return;
    p[40] = m + 3;
    p = PORTRAIT((s8)MEM8(PCUR));
    k = (s8)p[40];
    if (MEMS16(p + 20 + k * 2) > 0) {
        MEM16(MEM32(p + 56) + 24) = MEMS32(p + 112 + k * 4) >> 3;
        m = (s8)p[40];
    } else {
        MEM16(MEM32(p + 56) + 24) = MEMS32(p + 112 - MEMS16(p + 20 + k * 2) * 4) >> 3;
        m = -MEMS16(p + 20 + (s8)p[40] * 2);
    }
    if ((s8)MEM8(PC2) == m)
        MEM8(PC1) = MEM8(PC1) + 1;
    else {
        MEM8(PC2) = m;
        MEM8(PC1) = 0;
    }
    MEM8(PC0) = 0;
}

/* export 101: a face's portrait opened at (x, y) (pflags 0x800 a kind 2 window), made the current one (a new one if
 * not loaded: none of three free, -1): its eye mode (pflags 0x80 / 0x100 / 0x200 / 0x400, the others cleared, 0x2000
 * set; 0x80 also clears 0x1000 and skips the next) and mouth (0x1000 shut, clears 0x2000; or 0x2000, clears 0x1000);
 * if not loaded (no face: -1): the face file (at 0x060B9000) unpacked to 0x060BC800, its sizes, frame handles and
 * positions taken, its bytes counted (past 0x6000 in all: room made by 0x06074450 with a3, failing: -2), a free
 * colour bank (+60, of 0-2), +64 its colour bank number and +68 its CRAM address, the colours queued there (refused:
 * -1), counted, a handle and image for the face (flag 1), the eyes' (2) and the mouth's (4), the file buffer's first
 * 0x1000 bytes set to 0xFF; then the colour banks shown on the debug screen; an open window (flag 8): -1; else a window (64 x 64; none:
 * -1) at scale 1.0 and its sprite commands (none: -1) and the portrait shown (0x06072D74): 0 */
/* OPT_SPRITE_PORTRAITS: a sprite portrait's face block made where a KAO face is unpacked (sprite_portrait.h): 48 x 48
 * in the conversation (the sprite at its own size, shrunk to fit; the window 48 x 48 inside, 63 x 63 with its frame, its
 * top-left where the 64 x 64 one's is; the picture 48 wide in memory: the VDP1 command's width),
 * no eye or mouth frames (a still face: the nine frame words, their sizes and places 0), the sprite's colours as its
 * 256 (index 0 transparent: the window shows through), the 8-bit picture at +0x222. 0 when the sprite has no frame to
 * show (no portrait, as a face without a file) */
static inline __attribute__((always_inline)) s32 x022_sp_make(s32 id, u8 *h)
{
    s32 w, hh, fl, k;
    if (!sp_frame(id, &w, &hh, &fl)) return 0;
    MEM16(h) = 48;
    MEM16(h + 2) = 48;
    for (k = 4; k < 34; k += 2) MEM16(h + k) = 0;
    sp_compose(w, hh, fl, h + 0x222, 1, (u16 *)(h + 34), 48, 0x10000);
    return 1;
}

ORIG(0x0607387C) s32 x022_portrait_open_face(s32 face, s32 x, s32 y, s32 a3, s32 pflags)
{
    s8 i, j, old;
    u8 *h = (u8 *)FACE_HDR, *p, *w, *c;
    s32 kind = 0, used, hd, v;
#ifdef PLATFORM_PC
    /* (W3 (3), the PC's widescreen) a conversation's portrait (room mode a3 1: a scene's, a shop's, a church's, an inn's, the
     * HQ's; the name entry X032 and the face test open theirs with 0 and stay) from the edge nearer its x; X022's say
     * functions have moved theirs with its message (WIDE_DLG_PLACED) */
    if (pflags & WIDE_DLG_PLACED)
        pflags &= ~WIDE_DLG_PLACED;
    else if (a3)
        x += WIDE_DLG_DX(x);
#endif
    if (pflags & 0x800)
        kind = 2;
    pflags &= ~0x800;
    if ((u32)face > 299 && !(OPT(SPRITE_PORTRAITS) && SP_IS(face)))
        return -1;
    old = MEM8(PCUR);
    MEM8(PCUR) = -1;
    for (i = 0; i < (s8)MEM8(PCOUNT); i++)
        if (MEM32(PORTRAIT(i)) == face && (MEM16(PORTRAIT(i) + 4) & 0x40)) {
            MEM8(PCUR) = i;
            break;
        }
    if ((s8)MEM8(PCUR) == -1) {
        if ((s8)MEM8(PCOUNT) > 2) {
            MEM8(PCUR) = old;
            return -1;
        }
        MEM8(PCUR) = i;
        MEM32(PORTRAIT(i)) = face;
        MEM16(PORTRAIT(i) + 4) = 0;
    }
    if (pflags & 0x80) {
        p = CUR;
        v = MEM16(p + 4) | 0x80 | 0x2000;
        MEM16(p + 4) = v;
        if (v & 0x100)
            MEM16(p + 4) = v & ~0x100;
        if (MEM16(CUR + 4) & 0x200)
            MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x200;
        if (MEM16(CUR + 4) & 0x400)
            MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x400;
        if (MEM16(CUR + 4) & 0x1000)
            MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x1000;
    } else {
        if (pflags & 0x100) {
            p = CUR;
            v = MEM16(p + 4) | 0x100 | 0x2000;
            MEM16(p + 4) = v;
            if (v & 0x80)
                MEM16(p + 4) = v & ~0x80;
            if (MEM16(CUR + 4) & 0x200)
                MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x200;
            if (MEM16(CUR + 4) & 0x400)
                MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x400;
        } else if (pflags & 0x200) {
            p = CUR;
            v = MEM16(p + 4) | 0x200 | 0x2000;
            MEM16(p + 4) = v;
            if (v & 0x80)
                MEM16(p + 4) = v & ~0x80;
            if (MEM16(CUR + 4) & 0x100)
                MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x100;
            if (MEM16(CUR + 4) & 0x400)
                MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x400;
        } else if (pflags & 0x400) {
            p = CUR;
            v = MEM16(p + 4) | 0x400 | 0x2000;
            MEM16(p + 4) = v;
            if (v & 0x80)
                MEM16(p + 4) = v & ~0x80;
            if (MEM16(CUR + 4) & 0x100)
                MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x100;
            if (MEM16(CUR + 4) & 0x200)
                MEM16(CUR + 4) = MEM16(CUR + 4) & ~0x200;
        }
        if (pflags & 0x1000) {
            p = CUR;
            v = MEM16(p + 4) | 0x1000;
            MEM16(p + 4) = v;
            if (v & 0x2000)
                MEM16(p + 4) = v & ~0x2000;
        } else if (pflags & 0x2000) {
            p = CUR;
            v = MEM16(p + 4) | 0x2000;
            MEM16(p + 4) = v;
            if (v & 0x1000)
                MEM16(p + 4) = v & ~0x1000;
        }
    }
    if (!(MEM16(CUR + 4) & 0x40)) {
#if OPT_SPRITE_PORTRAITS
        if (OPT(SPRITE_PORTRAITS) && SP_IS(face)) {     /* a sprite portrait: its face block made, not unpacked */
            if (!x022_sp_make(SP_ID(face), h))
                return -1;
        } else
#endif
        {
            if (MEM32(FACES + face * 12) == 0xFFFFFFFF)
                return -1;
            s1st_decompress(FACE_BUF, (u32)h);
        }
        p = CUR;
        MEM16(p + 6) = MEM16(h);
        MEM16(p + 8) = MEM16(h + 2);
        for (j = 0; j <= 8; j++)
            MEM16(CUR + 22 + j * 2) = MEM16(h + 4 + j * 2);
        p = CUR;
        MEM16(p + 10) = MEM16(h + 22);
        MEM16(p + 12) = MEM16(h + 24);
        MEM16(p + 14) = MEM16(h + 26);
        MEM16(p + 16) = MEM16(h + 28);
        p[18] = h[30];
        CUR[19] = h[31];
        CUR[20] = h[32];
        CUR[21] = h[33];
        p = CUR;
        MEM32(p + 160) = MEMS16(p + 6) * MEMS16(p + 8);
        MEM32(p + 152) = MEMS16(p + 10) * MEMS16(p + 12);
        MEM32(p + 156) = MEMS16(p + 14) * MEMS16(p + 16);
        for (j = 0; j <= 2; j++) {
            p = CUR;
            if (MEMS16(p + 22 + j * 2) > 0)
                MEM32(p + 160) = MEM32(p + 160) + MEM32(p + 152);
        }
        for (j = 3; j <= 8; j++) {
            p = CUR;
            if (MEMS16(p + 22 + j * 2) > 0)
                MEM32(p + 160) = MEM32(p + 160) + MEM32(p + 156);
        }
        MEM32(PBYTES) = MEM32(PBYTES) + MEM32(CUR + 160);
        if (MEMS32(PBYTES) > 0x6000 && x022_make_room(face, a3) < 0) {
            MEM32(PBYTES) = MEM32(PBYTES) - MEM32(CUR + 160);
            return -2;
        }
        for (j = 0; j <= 2; j++) {
            used = 0;
            for (i = 0; i < (s8)MEM8(PCOUNT); i++)
                if ((s8)PORTRAIT(i)[60] == j) {
                    used = 1;
                    break;
                }
            if (!used) {
                CUR[60] = j;
                break;
            }
        }
        p = CUR;
        MEM32(p + 64) = ((s8)p[60] << 8) + 0x100;
        MEM32(p + 68) = ((s8)p[60] << 8) * 2 + 0x25F00200;
        if (!s1st_vdp_queue((u32)h + 34, MEM32(p + 68), 0x200))
            return -1;
        MEM8(PCOUNT) = MEM8(PCOUNT) + 1;
        hd = s1st_handle_alloc();
        p = CUR;
        MEM32(p + 72) = hd;
        v = s1st_handle_layout(hd, MEMS16(p + 6), MEMS16(p + 8), 2, (u32)h + 0x222, 64);
        p = CUR;
        MEM32(p + 112) = v;
        MEM16(p + 4) = MEM16(p + 4) | 1;
        for (j = 0; j <= 2; j++) {
            if (MEMS16(CUR + 22 + j * 2) <= 0)
                continue;
            hd = s1st_handle_alloc();
            p = CUR;
            MEM32(p + 76 + j * 4) = hd;
            v = s1st_handle_layout(hd, MEMS16(p + 10), MEMS16(p + 12), 2, (u32)h + 0x222 + MEMS16(p + 22 + j * 2), 64);
            p = CUR;
            MEM32(p + 116 + j * 4) = v;
            MEM16(p + 4) = MEM16(p + 4) | 2;
        }
        for (j = 3; j <= 8; j++) {
            if (MEMS16(CUR + 22 + j * 2) <= 0)
                continue;
            hd = s1st_handle_alloc();
            p = CUR;
            MEM32(p + 76 + j * 4) = hd;
            v = s1st_handle_layout(hd, MEMS16(p + 14), MEMS16(p + 16), 2, (u32)h + 0x222 + MEMS16(p + 22 + j * 2), 64);
            p = CUR;
            MEM32(p + 116 + j * 4) = v;
            MEM16(p + 4) = MEM16(p + 4) | 4;
        }
        for (v = 0; v <= 0xFFF; v++)
            MEM8(FACE_BUF + v) = 0xFF;
    }
    x022_portraits_debug();
    if (MEM16(CUR + 4) & 8)
        return -1;
    w = (u8 *)x003_window(x, y, SP_BOX(face), SP_BOX(face), kind);
    p = CUR;
    MEM32(p + 44) = (u32)w;
    if (!w)
        return -1;
    MEM16(w + 20) = 0;
    MEM32(MEM32(p + 44) + 16) = 0x10000;
    MEM16(MEM32(p + 44) + 22) = 1;
    MEM16(p + 4) = MEM16(p + 4) | 8;
    if (MEM16(p + 4) & 1) {
        c = x003_cmd_new();
        MEM32(CUR + 48) = (u32)c;
        if (!c)
            return -1;
    }
    if (MEM16(CUR + 4) & 2) {
        c = x003_cmd_new();
        MEM32(CUR + 52) = (u32)c;
        if (!c)
            return -1;
    }
    if (MEM16(CUR + 4) & 4) {
        c = x003_cmd_new();
        MEM32(CUR + 56) = (u32)c;
        if (!c)
            return -1;
    }
    x022_portrait_show();
    return 0;
}

/* export 102: a face's portrait window closed (X003 export 4, flag 8 dropped) and a frame waited */
ORIG(0x06074170) void x022_portrait_close_face(s32 face)
{
    s8 i;
    u8 *p;
    for (i = 0; i < (s8)MEM8(PCOUNT); i++) {
        p = PORTRAIT(i);
        if (MEM32(p) == face) {
            if (MEM16(p + 4) & 8) {
                x003_window_close_se(MEM32(p + 44));
                MEM16(p + 4) = MEM16(p + 4) & ~8;
            }
            s1st_frame_wait(1);
            return;
        }
    }
}

/* export 103: a face's portrait unloaded, its bytes taken off and the ones after it moved down (the next one is then
 * skipped, sic); none left: the portrait task (0x0607313C) ended; the colour banks shown on the debug screen (0x06074F70) */
ORIG(0x060741DC) void x022_face_free(s32 face)
{
    s8 i, j, k;
    u8 *p;
    s32 w;
    for (i = 0; i < (s8)MEM8(PCOUNT); i++) {
        p = PORTRAIT(i);
        if (MEM32(p) != face)
            continue;
        if (MEM16(p + 4) & 0x40) {
            if (MEM16(p + 4) & 8)
                x003_window_close_se(MEM32(p + 44));
            s1st_handle_free(MEM32(p + 72));
            for (j = 0; j <= 8; j++)
                if (MEMS16(p + 22 + j * 2) > 0) {
                    s1st_handle_free(MEM32(p + 76 + j * 4));
                    MEM16(p + 22 + j * 2) = -1;
                }
            MEM32(p) = -1;
        }
        MEM32(PBYTES) = MEM32(PBYTES) - MEM32(p + 160);
        for (k = i; k < (s8)MEM8(PCOUNT) - 1; k++) {
            for (w = 0; w < 41; w++)
                ((u32 *)PORTRAIT(k))[w] = ((u32 *)PORTRAIT(k + 1))[w];
            MEM32(PORTRAIT(k + 1)) = -1;
            for (j = 0; j <= 8; j++)
                MEM16(PORTRAIT(k + 1) + 22 + j * 2) = -1;
        }
        MEM8(PCOUNT) = MEM8(PCOUNT) - 1;
        if ((s8)MEM8(PCOUNT) <= 0)
            s1st_task_remove(0x0607313C);
    }
    x022_portraits_debug();
}

/* export 104: every portrait unloaded (the task ended first), none counted, the colour banks shown on the debug screen (0x06074F70), the
 * debug screen's line 26 at 36 blanked and a frame waited */
ORIG(0x06074358) void x022_portraits_close_all(void)
{
    s8 i, j;
    u8 *p;
    s1st_task_remove(0x0607313C);
    for (i = 0; i <= 2; i++) {
        p = PORTRAIT(i);
        if (MEM16(p + 4) & 0x40) {
            if (MEM16(p + 4) & 8)
                x003_window_close_se(MEM32(p + 44));
            s1st_handle_free(MEM32(p + 72));
            for (j = 0; j <= 8; j++)
                if (MEMS16(p + 22 + j * 2) > 0) {
                    s1st_handle_free(MEM32(p + 76 + j * 4));
                    MEM16(p + 22 + j * 2) = -1;
                }
            MEM32(p) = -1;
        }
    }
    MEM8(PCOUNT) = 0;
    MEM32(PBYTES) = 0;
    x022_portraits_debug();
    s1st_debug_print(0x06074354, 36, 26);
    s1st_frame_wait(1);
}

/* room made (the portraits' bytes to 0x5FFF at most) by dropping frames (mode 0: -1 at once): step by step the eye
 * frame 1, mouth 7, 6, eye 2, mouth 5, 4 (in +22.. order) from each portrait (index 0 to the count, the new one
 * included) that has eyes (flag 2) or a mouth (4), mode 1 taking every portrait for a step before the next, modes 2
 * and 3 first all the steps on one portrait (2: the last with this face; 3: the last found by comparing the found
 * one's face, sic) and then as mode 1; past the last step -1; other modes keep at portrait 0's first step (sic).
 * Then each dropped frame shown as another kept one (eye 1 as 0 or 2, eye 2 as 1 or 0, mouths as the first kept in
 * an order; -999 none; the eyes' command image moved to it) and its handle freed, the bytes stored: 0 */
ORIG(0x06074450) s32 x022_make_room(s32 face, s32 mode)
{
    s8 t[4][9], i, j, k, step, need;
    s32 w[4], total, wrapped, v;
    u8 *p;
    if (!mode)
        return -1;
    for (i = 0; i < (s8)MEM8(PCOUNT) + 1; i++) {
        for (j = 0; j <= 8; j++)
            t[i][j] = MEMS16(PORTRAIT(i) + 22 + j * 2) > 0 ? 0 : -1;
        w[i] = MEM32(PORTRAIT(i) + 160);
    }
    k = 0;
    if (mode == 2) {
        for (i = 0; i < (s8)MEM8(PCOUNT) + 1; i++)
            if (MEM32(PORTRAIT(i)) == face)
                k = i;
    } else if (mode == 3) {
        for (i = 0; i < (s8)MEM8(PCOUNT) + 1; i++)
            if (MEM32(PORTRAIT(k)) != face)
                k = i;
    }
    step = 0;
    wrapped = 0;
    total = MEM32(PBYTES);
    while (total > 0x5FFF) {
        if (mode == 1 && k > (s8)MEM8(PCOUNT)) {
            k = 0;
            step++;
        }
        if (mode == 2 || mode == 3) {
            if (!wrapped && step > 5) {
                wrapped = 1;
                k = 0;
                step = 0;
            }
            if (wrapped == 1 && k > (s8)MEM8(PCOUNT)) {
                k = 0;
                step++;
            }
        }
        need = 4;
        if (step == 0) {
            j = 1;
            need = 2;
        } else if (step == 1)
            j = 7;
        else if (step == 2)
            j = 6;
        else if (step == 3) {
            j = 2;
            need = 2;
        } else if (step == 4)
            j = 5;
        else if (step == 5)
            j = 4;
        else
            return -1;
        p = PORTRAIT(k);
        if ((MEM16(p + 4) & need) && !t[k][j]) {
            t[k][j] = 1;
            v = need == 2 ? 152 : 156;
            w[k] = w[k] - MEM32(p + v);
            total = total - MEM32(p + v);
        }
        if (mode == 1)
            k++;
        if (mode == 2 || mode == 3) {
            if (!wrapped)
                step++;
            else
                k++;
        }
    }
    for (i = 0; i < (s8)MEM8(PCOUNT) + 1; i++) {
        p = PORTRAIT(i);
        for (j = 0; j <= 8; j++) {
            if (t[i][j] != 1)
                continue;
            switch (j) {
            case 1:
                MEM16(p + 24) = !t[i][0] ? -1 : !t[i][2] ? -3 : -999;
                MEM16(MEM32(p + 52) + 24) = MEMS32(p + 112 - MEMS16(p + 24) * 4) >> 3;
                break;
            case 2:
                MEM16(p + 26) = !t[i][1] ? -2 : !t[i][0] ? -1 : -999;
                MEM16(MEM32(p + 52) + 24) = MEMS32(p + 112 - MEMS16(p + 26) * 4) >> 3;
                break;
            case 4:
                MEM16(p + 30) = ALIAS5(t[i], 6, 3, 5, 7, 8);
                break;
            case 5:
                MEM16(p + 32) = ALIAS5(t[i], 7, 4, 6, 3, 8);
                break;
            case 6:
                MEM16(p + 34) = ALIAS5(t[i], 4, 3, 5, 7, 8);
                break;
            case 7:
                MEM16(p + 36) = ALIAS5(t[i], 5, 3, 6, 4, 8);
                break;
            }
            s1st_handle_free(MEM32(p + 76 + j * 4));
        }
        MEM32(p + 160) = w[i];
    }
    MEM32(PBYTES) = total;
    return 0;
}

/* export 105: the portrait of a face made the current one: 0, or -1 for none */
ORIG(0x06074B74) s32 x022_portrait_select(s32 face)
{
    s8 i;
    for (i = 0; i < (s8)MEM8(PCOUNT); i++)
        if (MEM32(PORTRAIT(i)) == face) {
            MEM8(PCUR) = i;
            return 0;
        }
    return -1;
}

/* export 100: a face's file part loaded now to 0x060B9000 (not a face, already loaded or three portraits: nothing) */
ORIG(0x06074BB4) void x022_face_load(s32 face)
{
    s8 i;
    u32 *f;
    if ((u32)face > 299 || MEM32(FACES + face * 12) == 0xFFFFFFFF)
        return;
    for (i = 0; i < (s8)MEM8(PCOUNT); i++)
        if (MEM32(PORTRAIT(i)) == face && (MEM16(PORTRAIT(i) + 4) & 0x40))
            return;
    if (i > 2)
        return;
    f = (u32 *)(FACES + face * 12);
    s1st_load_at(f[0], FACE_BUF, f[1], f[2]);
}

/* export 98: a face's state: 1 loaded, 0 not, -2 not and three portraits, -1 no face, -3 out of range */
ORIG(0x06074C44) s32 x022_face_status(s32 face)
{
    s8 i;
#if OPT_SPRITE_PORTRAITS
    if (!(OPT(SPRITE_PORTRAITS) && SP_IS(face)))       /* a sprite portrait has no file: loaded or not, as a face */
#endif
    {
        if ((u32)face > 299)
            return -3;
        if (MEM32(FACES + face * 12) == 0xFFFFFFFF)
            return -1;
    }
    for (i = 0; i < (s8)MEM8(PCOUNT); i++)
        if (MEM32(PORTRAIT(i)) == face && (MEM16(PORTRAIT(i) + 4) & 0x40))
            return 1;
    if (i > 2)
        return -2;
    return 0;
}

/* export 99: export 100 but only read ahead (1ST 0x060124DC to address 0) */
ORIG(0x06074CC0) void x022_face_prefetch(s32 face)
{
    s8 i;
    u32 *f;
    if ((u32)face > 299 || MEM32(FACES + face * 12) == 0xFFFFFFFF)
        return;
    for (i = 0; i < (s8)MEM8(PCOUNT); i++)
        if (MEM32(PORTRAIT(i)) == face && (MEM16(PORTRAIT(i) + 4) & 0x40))
            return;
    if (i > 2)
        return;
    f = (u32 *)(FACES + face * 12);
    s1st_load_part(f[0], 0, f[1], f[2]);
}

/* a face's portraits' eye and mouth modes set from pflags as export 101 sets them */
ORIG(0x06074D4C) void x022_face_modes(s32 face, s32 pflags)
{
    s8 i;
    u8 *fp;
    s32 f;
    for (i = 0; i < (s8)MEM8(PCOUNT); i++) {
        if (MEM32(PORTRAIT(i)) != face)
            continue;
        fp = PORTRAIT(i) + 4;
        if (pflags & 0x80) {
            f = MEM16(fp) | 0x80 | 0x2000;
            MEM16(fp) = f;
            if (f & 0x100)
                MEM16(fp) = f & ~0x100;
            if (MEM16(fp) & 0x200)
                MEM16(fp) = MEM16(fp) & ~0x200;
            if (MEM16(fp) & 0x400)
                MEM16(fp) = MEM16(fp) & ~0x400;
            if (MEM16(fp) & 0x1000)
                MEM16(fp) = MEM16(fp) & ~0x1000;
            continue;
        }
        if (pflags & 0x100) {
            f = MEM16(fp) | 0x100 | 0x2000;
            MEM16(fp) = f;
            if (f & 0x80)
                MEM16(fp) = f & ~0x80;
            if (MEM16(fp) & 0x200)
                MEM16(fp) = MEM16(fp) & ~0x200;
            if (MEM16(fp) & 0x400)
                MEM16(fp) = MEM16(fp) & ~0x400;
        } else if (pflags & 0x200) {
            f = MEM16(fp) | 0x200 | 0x2000;
            MEM16(fp) = f;
            if (f & 0x80)
                MEM16(fp) = f & ~0x80;
            if (MEM16(fp) & 0x100)
                MEM16(fp) = MEM16(fp) & ~0x100;
            if (MEM16(fp) & 0x400)
                MEM16(fp) = MEM16(fp) & ~0x400;
        } else if (pflags & 0x400) {
            f = MEM16(fp) | 0x400 | 0x2000;
            MEM16(fp) = f;
            if (f & 0x80)
                MEM16(fp) = f & ~0x80;
            if (MEM16(fp) & 0x100)
                MEM16(fp) = MEM16(fp) & ~0x100;
            if (MEM16(fp) & 0x200)
                MEM16(fp) = MEM16(fp) & ~0x200;
        }
        if (pflags & 0x1000) {
            f = MEM16(fp) | 0x1000;
            MEM16(fp) = f;
            if (f & 0x2000)
                MEM16(fp) = f & ~0x2000;
        } else if (pflags & 0x2000) {
            f = MEM16(fp) | 0x2000;
            MEM16(fp) = f;
            if (f & 0x1000)
                MEM16(fp) = f & ~0x1000;
        }
    }
}

/* the portraits' colour banks on the debug screen at line 26: blanked, then each portrait's "1" (bank 0, column 36),
 * "2" (1, column 37) or "EEE" (column 36) */
ORIG(0x06074F70) void x022_portraits_debug(void)
{
    u8 i;
    s8 c;
    s1st_debug_print(0x06074354, 36, 26);
    for (i = 0; i < (s8)MEM8(PCOUNT); i++) {
        c = PORTRAIT(i)[60];
        if (!c)
            s1st_debug_print(0x06074F64, 36, 26);
        else if (c == 1)
            s1st_debug_print(0x06074F68, 37, 26);
        else
            s1st_debug_print(0x06074F6C, 36, 26);
    }
}

/* export 106: the face tester, a debug loop that never returns (texts on the debug screen, sounds 0x200 for a move,
 * 0x201 leave, 0x219 act): faces made, their number, those hidden and the current one shown; button 0x40 makes faces
 * (0x1000 / 0x2000 +-10, 0x8000 / 0x4000 +-1 over 0-300, skipping those made; 0x800 opens one not loaded at the next
 * of three places, its eyes mode 0x80, at most three); 0x100 hides them (0x800 closes the current one's window;
 * 0x8000 / 0x4000 move over the shown ones); 0x200 shows hidden ones again at a random place (60 + 0-239, 60 + 0-103;
 * eyes 0x100); 0x20 deletes them (0x800 frees the current one, the list closed up, sic: the last moved from beyond
 * it); 0x10 resets everything (and blanks the debug screen); 0x80 / 0x08 make the next or previous the current
 * portrait (export 105); 0x400 opens one of the messages 0x18A-0x197 at random */
ORIG(0x06075130) void x022_face_test(void)
{
    s32 st[7], *f = st, *v = st + 3, *inv = st + 6, num = 0, made = 0, sel = 0, done = 0, left, r1, r2, x, y, c;
    s8 i;
    u32 b;
    for (i = 0; i <= 2; i++) {
        f[i] = -1;
        v[i] = -1;
    }
    *inv = 0;
    s1st_debug_print(0x06074FEC, 4, 19);
    s1st_14354(made, 4, 20);
    s1st_debug_print(0x06074FF8, 4, 22);
    s1st_14354(0, 4, 23);
    s1st_debug_print(0x06075004, 4, 25);
    s1st_debug_print(0x06075010, 4, 26);
    s1st_debug_print(0x0607501C, 19, 4);
    x003_init(0);
    x022_portraits_reset();
    s1st_frame_wait(1);
    for (;;) {
        s1st_debug_value(MEM32(PBYTES), 19, 5);
        s1st_debug_print(0x06075030, 19, 27);
        switch (MEM16(PAD_PRESSED)) {
        case 0x400:
            r1 = s1st_rand16();
            x003_say((r1 >> 4) % 14 + 0x18A, 0xA0, 0xC8, 1);
            break;
        case 0x100:
            s1st_sound(0x200);
            done = 0;
            s1st_debug_print(0x06075048, 4, 25);
            s1st_debug_print(0x06074FF8, 4, 25);
            s1st_frame_wait(1);
            if (made - *inv > 0 && !v[sel])
                do {
                    if (++sel >= made)
                        sel = 0;
                } while (v[sel] != 1);
            left = made - *inv;
            for (;;) {
                s1st_debug_print(0x06075054, 19, 27);
                s1st_14354(f[sel], 4, 26);
                if (left <= 0)
                    break;
                b = MEM16(PAD_PRESSED);
                if (b == 0x800) {
                    s1st_sound(0x219);
                    done = 1;
                    x022_portrait_close_face(f[sel]);
                    v[sel] = 0;
                    left--;
                    *inv = *inv + 1;
                    if (left > 0)
                        do {
                            if (++sel >= made)
                                sel = 0;
                        } while (v[sel] != 1);
                } else if (b == 0x4000) {
                    s1st_sound(0x200);
                    if (--sel < 0)
                        sel = made - 1;
                    if (!v[sel])
                        do {
                            if (--sel < 0)
                                sel = made - 1;
                        } while (v[sel] != 1);
                } else if (b == 0x8000) {
                    s1st_sound(0x200);
                    if (++sel >= made)
                        sel = 0;
                    if (!v[sel])
                        do {
                            if (++sel >= made)
                                sel = 0;
                        } while (v[sel] != 1);
                } else if (b == 0x100) {
                    s1st_sound(0x201);
                    done = 1;
                }
                if (done > 0)
                    break;
                s1st_frame_wait(1);
            }
            s1st_debug_print(0x06075004, 4, 25);
            s1st_14354(*inv, 4, 23);
            break;
        case 0x200:
            s1st_sound(0x200);
            done = 0;
            s1st_debug_print(0x06075048, 4, 25);
            s1st_debug_print(0x0607506C, 4, 25);
            s1st_frame_wait(1);
            if (*inv > 0 && v[sel] == 1)
                do {
                    if (++sel >= made)
                        sel = 0;
                } while (v[sel]);
            for (;;) {
                s1st_debug_print(0x06075078, 19, 27);
                s1st_14354(f[sel], 4, 26);
                if (*inv <= 0)
                    break;
                b = MEM16(PAD_PRESSED);
                if (b == 0x800) {
                    s1st_sound(0x219);
                    r1 = s1st_rand16();
                    r2 = s1st_rand16();
                    y = (r1 % 104 + r2 % 104) / 2 + 60;
                    r1 = s1st_rand16();
                    r2 = s1st_rand16();
                    x = (r1 % 240 + r2 % 240) / 2 + 60;
                    if (!x022_portrait_open_face(f[sel], x, y, 0, 0x100)) {
                        v[sel] = 1;
                        *inv = *inv - 1;
                    }
                    if (*inv > 0)
                        do {
                            if (++sel >= made)
                                sel = 0;
                        } while (v[sel]);
                    done = 1;
                } else if (b == 0x4000) {
                    s1st_sound(0x200);
                    if (--sel < 0)
                        sel = made - 1;
                    if (v[sel] == 1)
                        do {
                            if (--sel < 0)
                                sel = made - 1;
                        } while (v[sel]);
                } else if (b == 0x8000) {
                    s1st_sound(0x200);
                    if (++sel >= made)
                        sel = 0;
                    if (v[sel] == 1)
                        do {
                            if (++sel >= made)
                                sel = 0;
                        } while (v[sel]);
                } else if (b == 0x100) {
                    s1st_sound(0x201);
                    done = 1;
                }
                if (done > 0)
                    break;
                s1st_frame_wait(1);
            }
            s1st_debug_print(0x06075004, 4, 25);
            s1st_14354(*inv, 4, 23);
            break;
        case 0x40:
            s1st_sound(0x200);
            s1st_debug_print(0x06075048, 4, 25);
            s1st_debug_print(0x06075090, 4, 25);
            s1st_frame_wait(1);
            do {
                done = 0;
                for (i = 0; i < made; i++)
                    if (f[i] == num) {
                        if (++num > 300)
                            num = 0;
                        done = 1;
                        break;
                    }
            } while (done);
            for (;;) {
                s1st_debug_print(0x0607509C, 19, 27);
                s1st_14354(num, 4, 26);
                b = MEM16(PAD_PRESSED);
                if (b == 0x1000 || b == 0x8000) {
                    s1st_sound(0x200);
                    if (b == 0x1000) {
                        num += 10;
                        s1st_sound(0x200);
                    } else
                        num++;
                    if (num > 300)
                        num = 0;
                    do {
                        done = 0;
                        for (i = 0; i < made; i++)
                            if (f[i] == num) {
                                if (++num > 300)
                                    num = 0;
                                done = 1;
                                break;
                            }
                    } while (done);
                } else if (b == 0x2000 || b == 0x4000) {
                    s1st_sound(0x200);
                    if (b == 0x2000) {
                        num -= 10;
                        s1st_sound(0x200);
                    } else
                        num--;
                    if (num < 0)
                        num = 300;
                    do {
                        done = 0;
                        for (i = 0; i < made; i++)
                            if (f[i] == num) {
                                if (--num < 0)
                                    num = 300;
                                done = 1;
                                break;
                            }
                    } while (done);
                } else if (b == 0x100) {
                    s1st_sound(0x201);
                    done = 1;
                } else if (b == 0x800) {
                    s1st_sound(0x219);
                    done = 1;
                    if (!x022_face_status(num)) {
                        x022_face_prefetch(num);
                        x022_face_load(num);
                        c = (s8)MEM8(PCOUNT);
                        if (c == 0)
                            r1 = x022_portrait_open_face(num, 60, 98, 0, 0x80);
                        else if (c == 1)
                            r1 = x022_portrait_open_face(num, 0xA0, 98, 0, 0x80);
                        else if (c == 2)
                            r1 = x022_portrait_open_face(num, 0x104, 98, 0, 0x80);
                        else {
                            s1st_debug_print(0x060750B4, 4, 19);
                            r1 = -1;
                        }
                        if (!r1) {
                            f[made] = num;
                            v[made] = 1;
                            sel = made;
                            made++;
                        }
                    }
                }
                s1st_frame_wait(1);
                if (done > 0)
                    break;
            }
            s1st_14354(made, 4, 20);
            s1st_debug_print(0x06075004, 4, 25);
            break;
        case 0x20:
            s1st_sound(0x200);
            done = 0;
            s1st_debug_print(0x06075048, 4, 25);
            s1st_debug_print(0x060750DC, 4, 25);
            s1st_frame_wait(1);
            for (;;) {
                s1st_debug_print(0x060750E8, 19, 27);
                s1st_14354(f[sel], 4, 26);
                if (made <= 0)
                    break;
                b = MEM16(PAD_PRESSED);
                if (b == 0x800) {
                    s1st_sound(0x222);
                    x022_face_free(f[sel]);
                    if (!v[sel])
                        *inv = *inv - 1;
                    v[sel] = -1;
                    f[sel] = -1;
                    for (i = sel; i < made; i++) {
                        f[i] = f[i + 1];
                        v[i] = v[i + 1];
                    }
                    made--;
                    sel = 0;
                    done = 1;
                } else if (b == 0x4000) {
                    s1st_sound(0x200);
                    if (--sel < 0)
                        sel = made - 1;
                } else if (b == 0x8000) {
                    s1st_sound(0x200);
                    if (++sel >= made)
                        sel = 0;
                } else if (b == 0x100) {
                    s1st_sound(0x201);
                    done = 1;
                }
                s1st_frame_wait(1);
                if (done > 0)
                    break;
            }
            s1st_14354(made, 4, 20);
            s1st_debug_print(0x06075004, 4, 25);
            s1st_debug_print(0x06075010, 4, 26);
            break;
        case 0x10:
            s1st_sound(0x202);
            x022_portraits_close_all();
            for (i = 0; i <= 27; i++)
                s1st_debug_print(0x06075100, 0, i);
            x022_portraits_reset();
            num = 0;
            made = 0;
            *inv = 0;
            sel = 0;
            break;
        case 0x80:
            s1st_sound(0x200);
            if (++sel >= made)
                sel = 0;
            x022_portrait_select(f[sel]);
            break;
        case 0x08:
            s1st_sound(0x200);
            if (--sel < 0)
                sel = made - 1;
            x022_portrait_select(f[sel]);
            break;
        }
        s1st_frame_wait(1);
        s1st_debug_print(0x06074FEC, 4, 19);
        s1st_14354(made, 4, 20);
        s1st_debug_print(0x06074FF8, 4, 22);
        s1st_14354(*inv, 4, 23);
        s1st_debug_print(0x06075004, 4, 25);
        if (made > 0)
            s1st_14354(f[sel], 4, 26);
        else
            s1st_debug_print(0x06075010, 4, 26);
        s1st_14354((s8)MEM8(PCUR), 4, 27);
        s1st_debug_print(0x0607501C, 19, 4);
    }
}
