/* X005 (S3 V1.001, base 0x0603C900, file 0x1C8, 20,292 bytes, resident in the field and in battle): objects, their
 * sprites and the camera: the object pool (80 x 0x74 bytes at 0x060FA000), the sprite directory (1,024 ids into
 * 64 slots) and the sprite instances (64 x 68 bytes at 0x060418D0, each a VDP1 command and its state), the object
 * script VM (47 opcodes, handlers 0x060415F4; 39 field accessors 0x06041780), the camera. 40 export slots
 * (0x0603C900 + 12 k): docs/SCENE_API.md "1. X005" and "2.". All 130 functions are here: the 79 the disassembler
 * finds, the 39 accessors and 12 others it doesn't (tools/decomp/hybrid.py, overflow 0x02709000). */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: a bank's battle block (BANK_BATTLE) */
#include "first_person_view.h"  /* OPT_FIRST_PERSON_VIEW: FPV_STATE, FPV_ACTIVE, FPV_EYE */
#include "first_person_view_scenes.h"  /* OPT_FIRST_PERSON_VIEW: fpv_outdoor, the towns and outdoor maps (FP1) */
#include "first_person_view_night.h"   /* OPT_FIRST_PERSON_VIEW: fpv_night, the scenes whose first-person sky is the night (FP8) */

#define NO_BIT_TESTS        __attribute__((optimize("no-bit-tests")))   /* a set of values tested as such (GCC's bit
                                                                      test needs libgcc's variable shift) */

#define s1st_clear_words    CALLF(FN1ST(0x0601706C), void, (u32, s32))    /* n words cleared */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle (texts, gouraud tables) */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* a VDP1 texture slot laid out */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (u32))          /* a text handle freed */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define x002_class_tier_stub CALLF(0x0602A1BC, s32, (s32))         /* export 37: 2 above class 71, 1 above 31 */

#define INSTANCES           0x060418D0             /* the sprite instances: 64 x 68 bytes, +52 nonzero in use */
#define SHADOW_CMD          0x06041850             /* the shadow sprite's VDP1 command (32 bytes) */
#define DIR_SLOTS           ((u32 *)0x060429E0)    /* the sprite directory's 64 slots: an entry each, 0 free */
#define DIR_IDS             ((s16 *)0x06042AF0)    /* sprite id (0-1023) -> slot, 63 none */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_decompress2    CALLF(FN1ST(0x060130F0), s32, (u32, u32))     /* (source, destination): another format */
#define s1st_13BEC          CALLF(FN1ST(0x06013BEC), u32, (s32))          /* a sprite slot's VDP1 address */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_C9F4           CALLF(FN1ST(0x0600C9F4), s32, (s32 *, s32 *))   /* a point's screen position; its depth */
#define s1st_05544          CALLF(FN1ST(0x06005544), void, (u16 *, s32))  /* a sprite command drawn at a depth */
#define FRAMES_UPLOADED     0x06041870             /* compressed frames uploaded this frame */
#define s1st_13C0C          CALLF(FN1ST(0x06013C0C), u32, (void))         /* the next free VDP1 address */
#define s1st_CC7C           CALLF(FN1ST(0x0600CC7C), void, (u32))         /* the projection's distance */
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))     /* a task (function, priority) */
#define VRAM_COLOURS        0x060414B4             /* the colour-table handle of the VRAM sheet (0x280 none) */
#define GROUND_COUNT        0x060414B8             /* the ground quads drawn, 1-10 */
#define CAMERA_TARGET       0x06041880             /* the object the camera follows */
#define CAMERA_ANGLES       0x060418C0             /* s16 pitch, yaw, roll */
#define CAMERA_DIST         0x060418A0             /* two 16.16 distances */
#define CAMERA_BOUNDS       ((s32 *)0x060418B0)    /* export 14: 4 bounds, 16.16 */
#define PLAYER_BOUNDS       ((s32 *)0x06041890)    /* export 15: 4 bounds, 16.16 */
#define OBJECTS             X005_POOL_BASE         /* the object pool: 80 x 0x74 bytes, +0 the script (0 free); PC: PC_SZ_OBJECTS, pc_objects of them (pc_sizes.h) */
#define s1st_14354          CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* a number on the debug screen (value, x, y) */
#define s1st_D298           CALLF(FN1ST(0x0600D298), void, (u32, u32))    /* a debug text (text, where) */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define DEBUG_MODE          0x06023A1E             /* byte: debug mode */
#define PAD_HELD            0x060214AC             /* the pad's buttons held */
#define s1st_15620          CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_15650          CALLF(0x06015650, s32, (void))         /* the matrix popped */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_0A274          CALLF(FN1ST(0x0600A274), void, (s32 *))       /* the matrix stored (out) */
#define s1st_1568A          CALLF(0x0601568A, void, (s32))         /* the matrix reset (identity) */
#define s1st_9BF8           CALLF(FN1ST(0x06009BF8), void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_CC60           CALLF(FN1ST(0x0600CC60), void, (u32))         /* the matrix loaded */
#define s1st_C91C           CALLF(FN1ST(0x0600C91C), s32, (u32, u32))     /* a point and radius on screen (> 0) */
#define s1st_170DC          CALLF(FN1ST(0x060170DC), s32, (u32))          /* a model drawn */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan) */
#define x002_flag           CALLF(0x0602A090, s32, (s32))          /* export 12: event flag n set */
#define x006_obj_model      CALLF(0x06043E74, s32, (u8 *, s32))    /* X006 export 31: a model object drawn */
#define x006_obj_model2     CALLF(0x06043E80, s32, (u8 *))         /* X006 export 32 */
#define CAMERA_POS          0x06023AE0             /* the camera's position (16.16 x, y, z) */
#define CAMERA_AT           0x06023AD0             /* the point it looks at */
#define CUR_OBJ             0x06042AE4             /* the object the script VM is running */
#define CUR_ARGS            0x060429D0             /* its instruction's arguments */
#define s1st_isqrt          CALLF(FN1ST(0x0600A6B8), s32, (s32))          /* integer square root */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_sqrtfx         CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* square root << 8 (of a 16.16 square) */
#define s1st_divfx          CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define s1st_1431C          CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* a number on the debug screen */
#define s1st_1B2D0          CALLF(FN1ST(0x0601B2D0), void, (s32 *, s32 *, s32 *))   /* memory figures (three outs) */
#define VM_RUN              0x06042AE0             /* s16: the running object's script goes on while set */
#define HANDLERS            ((u32 *)0x060415F4)    /* the script ops (47) */
#define BOB_TABLE           ((s32 *)0x060416B0)    /* 32 values of a bob */
#define MAP_ATTR            0x060B6000             /* 64 x 64 cells of 32 units, s16 each: low nibble the kind */
#define SLOW3(o, s, d)                                                                                              \
    do {                                                                                                            \
        s32 t_ = (s) - (d), q_;                                                                                     \
        if (t_ < 0)                                                                                                 \
            t_ = 0;                                                                                                 \
        q_ = s1st_divfx((s), t_);                                                                                   \
        MEM32((o) + 40) = s1st_mulfx(vx, q_);                                                                       \
        MEM32((o) + 44) = s1st_mulfx(vy, q_);                                                                       \
        MEM32((o) + 48) = s1st_mulfx(vz, q_);                                                                       \
    } while (0)
#define s1st_15676          CALLF(0x06015676, void, (void))        /* the matrix pushed as the identity */
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point (x, y, z) through the matrix */
#define s1st_0D04C          CALLF(FN1ST(0x0600D04C), s32, (u32, s32, u32, s32))   /* two spheres (centre, radius) meet: >= 0 */
#define s1st_E6BC           CALLF(FN1ST(0x0600E6BC), void, (s32))         /* SGL's depth shift (1-7; the near limit) */
#define NEXT_ARG(v)                                                                                                 \
    do {                                                                                                            \
        u32 *a_ = (u32 *)MEM32(CUR_ARGS);                                                                           \
        MEM32(CUR_ARGS) = (u32)(a_ + 1);                                                                            \
        v = *a_;                                                                                                    \
    } while (0)
#define CUR_PC_ADD(n)       (MEM16(MEM32(CUR_OBJ) + 4) = MEM16(MEM32(CUR_OBJ) + 4) + (n))
#define x002_flag_set       CALLF(0x0602A09C, s32, (s32))          /* export 13: event flag n set */
#define x002_flag_clear     CALLF(0x0602A0A8, s32, (s32))          /* export 14: event flag n cleared */
#define CUR_ARG0            (*(u32 *)MEM32(CUR_ARGS))   /* the running op's first argument */
#define s1st_rand16         CALLF(FN1ST(0x0600E820), s32, (void))         /* a random 16-bit value */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* SHC's signed division r4 / r5 */
#define x008_wall_hit       CALLF(0x060545A8, s32, (u8 *, s32 *))  /* X008/X007 export 14: o to p hits a wall */
#define WHOLE(v)            ((s16)((s32)(v) / 0x10000))
#define x00x_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 / X008 export 1: a unit's object (0-191) */
#define REGIONS_PTR         0x0602A06C             /* X002's region words (the field's) */
#define PAD_PRESSED         0x060214B0             /* the pad's buttons pressed this frame */
#define ANALOG_ON           0x06023AC3             /* byte: an analog pad */
#define ANALOG_X            0x06023AC1             /* byte: its x (128 centre) */
#define ANALOG_Z            0x06023A90             /* byte: its y (128 centre) */
#define DIRS                ((u32 *)0x06041744)    /* the D-pad's 16 directions (angle, -1 none) */
/* (26 Nov 2026, BANK_SYNC only) a cutscene run unseen to its middle (the Synchronology's line cuts, banks.h
 * bank_ff_start: X022's skip flag 0x06023AF8 holding a message, above 0): moves end at once and turns are made at once,
 * so the skipped part's places come about in a few frames (docs/SYNC_BATTLES.md "Phase 2") */
#define FF_ON               (BANK_SYNC && MEMS32(0x06023AF8) > 0)
#define ACCESSORS           ((u32 *)0x06041780)    /* the 39 field accessors of ops 21-23 */
#define TURN_STEP(f, t, moved)                                                                                      \
    do {                                                                                                            \
        s16 f_ = *(f), d_ = (s16)((t) - f_);                                                                        \
        if (d_) {                                                                                                   \
            if (d_ > 0x1000)                                                                                        \
                d_ = 0x1000;                                                                                        \
            if (d_ < -0x1000)                                                                                       \
                d_ = -0x1000;                                                                                       \
            *(f) = d_ + f_;                                                                                         \
            moved = 1;                                                                                              \
        } else                                                                                                      \
            moved = 0;                                                                                              \
    } while (0)
#define CAMERA_BLOCK        (*(u8 **)0x0603CA80)   /* export 32's word: the active camera block (0x06043300) */
#define CAMERA_YAW          0x060418C2             /* s16: the camera's yaw (CAMERA_ANGLES + 2) */

ORIG(0x0603CAE0) s32 x005_sprites_init(void);
ORIG(0x0603CB08) u8 *x005_instance_new(s32 id);
ORIG(0x0603CC10) void x005_instance_free(u8 *s);
ORIG(0x0603CC40) s32 x005_shadow_init(void);
ORIG(0x0603CCCC) void x005_instance_draw(u8 *s, s32 angle);
ORIG(0x0603D124) void x005_dir_reset(void);
ORIG(0x0603D158) u8 *x005_dir_entry(s32 id);
ORIG(0x0603D174) s32 x005_dir_slot_free(void);
ORIG(0x0603D194) void x005_dir_register(u8 *e, u32 sheet);
ORIG(0x0603D238) void x005_dir_slot_clear(u8 *e);
ORIG(0x0603D258) void x005_dir_register_sheet(u8 *sheet);
ORIG(0x0603D28C) void x005_dir_unregister_sheet(u8 *sheet);
ORIG(0x0603D2F0) void x005_sheet_load_vram(u8 *sheet);
ORIG(0x0603D4A4) void x005_sheet_unload_vram(u8 *sheet);
ORIG(0x0603D534) s32 x005_instance_reset(u8 *s);
ORIG(0x0603D5BC) s32 x005_anim_set(u8 *s, s32 n);
ORIG(0x0603D664) void x005_ground_quad(s32 x, s32 z, u8 *c);
ORIG(0x0603D7CC) void x005_init(void);
ORIG(0x0603D8A8) void x005_camera_bounds(s16 *b);
ORIG(0x0603D8C4) void x005_player_bounds(s16 *b);
ORIG(0x0603D8E0) u8 *x005_obj_alloc(void);
ORIG(0x0603D904) void x005_obj_free(u8 *o);
ORIG(0x0603D964) u8 *x005_obj_create(s32 code, s32 x, s32 y, s32 z);
ORIG(0x0603DBD4) void x005_obj_set_script(u8 *o, u32 script);
ORIG(0x0603DC4C) void x005_obj_set_anim(u8 *o, s32 n);
ORIG(0x0603DC74) void x005_obj_set_sprite(u8 *o, s32 id);
ORIG(0x0603DCA8) void x005_obj_script_player(u8 *o);
ORIG(0x0603DCC0) void x005_obj_stop(u8 *o);
ORIG(0x0603DCD8) void x005_obj_script_follow(u8 *o);
ORIG(0x0603DCF0) void x005_obj_wait_script(u8 *o);
ORIG(0x0603DD30) void x005_obj_draw(u8 *o, s32 a);
ORIG(0x0603DEFC) void x005_draw_task(void);
ORIG(0x0603E13C) void x005_colour_cycle(void);
ORIG(0x0603E228) void x005_op_goscript(void);
ORIG(0x0603E244) void x005_obj_wait_move(u8 *o);
ORIG(0x0603E280) s32 x005_obj_arrived(u8 *o);
ORIG(0x0603E2C8) void x005_vm_task(void);
ORIG(0x06041278) u32 x005_free_zoom(void);      /* a helper under OPT_FREE_ZOOM (below); a call with the option off is never compiled */
#if OPT_FIRST_PERSON || OPT_FIRST_PERSON_VIEW
ORIG(0x0603D0A0) u32 x005_fp_input(void);
ORIG(0x0603EA70) void x005_fp_view(u32 mask);
#endif
#if OPT_FIRST_PERSON
ORIG(0x0603EB48) void x005_fp_windows(u8 *gs);
#endif
ORIG(0x0603EBAC) void x005_obj_set_pos(u8 *o, s32 x, s32 y, s32 z);
ORIG(0x0603EBD0) void x005_obj_move_to(u8 *o, s32 x, s32 y, s32 z);
ORIG(0x0603EDAC) s32 x005_obj_hit(u8 *o, u32 p);
ORIG(0x0603EE2C) void x005_op_setpos(void);
ORIG(0x0603EE70) void x005_op_moveto(void);
ORIG(0x0603EEB4) void x005_op_moveby(void);
ORIG(0x0603EF04) void x005_op_movelocal(void);
ORIG(0x0603EFA8) void x005_op_movefwd(void);
ORIG(0x0603F038) void x005_op_movedir(void);
ORIG(0x0603F0B8) void x005_skip3(void);
ORIG(0x0603F0CC) void x005_op_follow(void);
ORIG(0x0603F284) void x005_op_keep_dist(void);
ORIG(0x0603F358) void x005_op_wander(void);
ORIG(0x0603F590) void x005_op_wander2(void);
ORIG(0x0603F720) void x005_op_wait(void);
ORIG(0x0603F750) void x005_op_wait_move(void);
ORIG(0x0603F784) void x005_op_call(void);
ORIG(0x0603F7D4) void x005_op_testflag(void);
ORIG(0x0603F804) void x005_op_testset(void);
ORIG(0x0603F848) void x005_op_testclear(void);
ORIG(0x0603F88C) void x005_op_testtoggle(void);
ORIG(0x0603F8E8) void x005_op_anim(void);
ORIG(0x0603F918) void x005_op_free(void);
ORIG(0x0603F93C) void x005_op_skip2(void);
ORIG(0x0603F950) void x005_op_sound(void);
ORIG(0x0603F97C) s32 x005_jump_target(void);
ORIG(0x0603F9E4) void x005_op_loop(void);
ORIG(0x0603FA54) void x005_op_goto(void);
ORIG(0x0603FA74) void x005_op_if(void);
ORIG(0x0603FAAC) void x005_op_ifnot(void);
ORIG(0x0603FAE4) void x005_op_end(void);
ORIG(0x0603FB04) s32 x005_input_poll_action(void);
ORIG(0x0603FB6C) void x005_op_walk(void);
ORIG(0x0603FD40) void x005_op_cursor(void);
ORIG(0x0603FFA8) void x005_op_buttons(void);
ORIG(0x0603FFCC) void x005_field_0(s32 mode, s32 v);
ORIG(0x06040008) void x005_field_4(s32 mode, s32 v);
ORIG(0x06040048) void x005_field_6(s32 mode, s32 v);
ORIG(0x06040088) void x005_field_8(s32 mode, s32 v);
ORIG(0x060400C8) void x005_field_10(s32 mode, s32 v);
ORIG(0x06040108) void x005_field_12(s32 mode, s32 v);
ORIG(0x06040140) void x005_field_16(s32 mode, s32 v);
ORIG(0x06040178) void x005_field_20(s32 mode, s32 v);
ORIG(0x060401B0) void x005_field_24(s32 mode, s32 v);
ORIG(0x060401E8) void x005_field_28(s32 mode, s32 v);
ORIG(0x06040220) void x005_field_32(s32 mode, s32 v);
ORIG(0x06040258) void x005_field_36(s32 mode, s32 v);
ORIG(0x06040290) void x005_field_40(s32 mode, s32 v);
ORIG(0x060402C8) void x005_field_44(s32 mode, s32 v);
ORIG(0x06040300) void x005_field_48(s32 mode, s32 v);
ORIG(0x06040338) void x005_field_52(s32 mode, s32 v);
ORIG(0x06040370) void x005_field_56(s32 mode, s32 v);
ORIG(0x060403A8) void x005_field_60(s32 mode, s32 v);
ORIG(0x060403E0) void x005_field_64(s32 mode, s32 v);
ORIG(0x0604041C) void x005_field_68(s32 mode, s32 v);
ORIG(0x06040458) void x005_field_72(s32 mode, s32 v);
ORIG(0x06040494) void x005_field_76(s32 mode, s32 v);
ORIG(0x060404D0) void x005_field_80(s32 mode, s32 v);
ORIG(0x0604050C) void x005_field_84(s32 mode, s32 v);
ORIG(0x06040548) void x005_field_88(s32 mode, s32 v);
ORIG(0x06040588) void x005_field_92(s32 mode, s32 v);
ORIG(0x060405C8) void x005_field_93(s32 mode, s32 v);
ORIG(0x06040608) void x005_field_94(s32 mode, s32 v);
ORIG(0x06040648) void x005_field_95(s32 mode, s32 v);
ORIG(0x06040684) void x005_field_96(s32 mode, s32 v);
ORIG(0x060406C4) void x005_field_97(s32 mode, s32 v);
ORIG(0x06040704) void x005_field_98(s32 mode, s32 v);
ORIG(0x06040744) void x005_field_99(s32 mode, s32 v);
ORIG(0x06040784) void x005_field_100(s32 mode, s32 v);
ORIG(0x060407C4) void x005_field_102(s32 mode, s32 v);
ORIG(0x06040804) void x005_field_104(s32 mode, s32 v);
ORIG(0x06040844) void x005_field_106(s32 mode, s32 v);
ORIG(0x06040884) void x005_field_108(s32 mode, s32 v);
ORIG(0x060408C0) void x005_field_112(s32 mode, s32 v);
ORIG(0x060408FC) void x005_op_fieldset(void);
ORIG(0x06040934) void x005_op_fieldadd(void);
ORIG(0x0604096C) void x005_op_fieldtest(void);
ORIG(0x060409A4) void x005_obj_set_callback(u8 *o, u32 fn);
ORIG(0x060409B4) void x005_obj_face_each_other(u8 *a, u8 *b);
ORIG(0x06040A68) void x005_obj_turn_toward(u8 *a, u8 *b);
ORIG(0x06040AE8) void x005_obj_turn_screen(u8 *o, s32 rel);
ORIG(0x06040B60) void x005_camera_shake(s32 amp, s32 n);
ORIG(0x06040B90) void x005_camera_mode(void);
ORIG(0x06040BFC) void x005_camera_update(void);
ORIG(0x06041280) void x005_debug_camera_begin(void);
ORIG(0x0604131C) void x005_debug_camera_end(void);
ORIG(0x060413D4) void x005_camera_set_target(u8 *o);
ORIG(0x060413E0) u8 *x005_camera_get_target(void);
ORIG(0x060413EC) void x005_nothing37(void);
ORIG(0x060413F0) void x005_nothing34(void);
ORIG(0x060413F4) void x005_nothing35(void);
ORIG(0x060413F8) void x005_nothing38(void);
ORIG(0x060413FC) s32 x005_monster_alias(s32 id);

/* the sprite instances cleared and the shadow sprite made; 0x0603CC40's result */
ORIG(0x0603CAE0) s32 x005_sprites_init(void)
{
    s1st_clear_words(INSTANCES, 0x440);
    return x005_shadow_init();
}

/* a sprite instance of directory id: the first free of the 64 (+52 zero), a sprite handle and a texture slot of the
 * entry's size (+2 width, +4 height; 1ST 0x06013A80); its VDP1 command (+0 control 2, +4 mode 0x428, +8 the texture
 * address / 8, +10 width / 8 and height, +28 0xFFFF), the id (+34), the handle (+32), +63 1, then its first frame
 * (0x0603D534). No entry, no free instance, no handle (0x280) or no texture room: 0 */
ORIG(0x0603CB08) u8 *x005_instance_new(s32 id)
{
    u8 *s = 0, *free = 0, *p, *e = x005_dir_entry(id);
    s32 h = s1st_handle_alloc(), i, t;
    p = (u8 *)INSTANCES;
    for (i = 0; i <= 63; i++, p += 68)
        if (!MEM16(p + 52)) {
            free = p;
            break;
        }
    if (!e || !free || h == 0x280)
        return 0;
    t = s1st_handle_layout(h, MEMS16(e + 2), MEMS16(e + 4), 1, 0, 16);
    if (!t)
        return 0;
    s = free;
    MEM16(s + 34) = id;
    x005_instance_reset(s);
    s[63] = 1;
    MEM16(s + 32) = h;
    MEM16(s) = 2;
    MEM16(s + 2) = 0;
    MEM16(s + 4) = 0x428;
    MEM16(s + 6) = 0;
    MEM16(s + 8) = t >> 3;
    MEM16(s + 10) = ((MEMS16(e + 2) >> 3) << 8) | MEMS16(e + 4);
    MEM16(s + 28) = 0xFFFF;
    return s;
}

/* a sprite instance freed: its handle (+32) and its 68 bytes */
ORIG(0x0603CC10) void x005_instance_free(u8 *s)
{
    u32 i;
    if (!s)
        return;
    s1st_text_free(MEMS16(s + 32));
    for (i = 0; i <= 16; i++)
        ((u32 *)s)[i] = 0;
}

/* the shadow sprite: 0x06041420 decompressed to 0x060B0000, handle 0x27F laid out 32 x 16 from there, its VDP1
 * command at 0x06041850 (control 2, mode 0x1428, size 0x410); the layout's result */
ORIG(0x0603CC40) s32 x005_shadow_init(void)
{
    s32 t;
    s1st_decompress(0x06041420, 0x060B0000);
    PC_SPRITE_TEX(0x27F, 0x060B0000, 32, 16);      /* (the PC smooths its outline with the characters') */
    t = s1st_handle_layout(0x27F, 32, 16, 1, 0x060B0000, 16);
    MEM16(SHADOW_CMD) = 2;
    MEM16(SHADOW_CMD + 2) = 0;
    MEM16(SHADOW_CMD + 4) = 0x1428;
    MEM16(SHADOW_CMD + 6) = 0;
    MEM16(SHADOW_CMD + 8) = t >> 3;
    MEM16(SHADOW_CMD + 10) = 0x410;
    MEM16(SHADOW_CMD + 28) = 0xFFFF;
    return t;
}

/* a sprite instance's frame (each object's, with its angle to the camera a): the animation script (+36, s16 words
 * from +40) runs down its wait (+42; 2 a frame with +67 set) and then reads on: 0xF1 n the facing mode (+64), 0xF2
 * stop here, 0xF3 n the y offset (+66; -0x8000: the entry's +7), 0xF6 n a wait, 0xFD n sound n, 0xFE n go to n,
 * 0xFF n 0x0603D5BC(s, n), 0xF4/0xF5/0xF7-0xFB nothing, any other code a frame (+62) shown n frames. The facing mode
 * adds a frame offset from the angle (2: two ways, 4/8: eight by tables 0x0604145C / 0x06041464, 5: eight from 0x1000
 * on (0x0604146C), 6: 64 (0x06041474), 17: mirrored on the left) whose bit 7 flips the sprite (control 0x12); a
 * changed frame of the frame list (+48) is uploaded: a compressed one (+63 set; one at 0x210000-0x2FFFFF whose first
 * halfword is 0, else "Caution!!!" on the debug screen) to 0x060B0000 and laid out, at most 10 a frame (0x06041870)
 * unless none is shown yet, or a record's size, offsets, colour and texture used. Then its four corners and centre
 * are put on screen through the scale (+56) and the command drawn at the centre's depth + 0x800000 */
ORIG(0x0603CCCC) void x005_instance_draw(u8 *s, s32 angle)
{
    s16 a = angle, *sc;
    s32 code, arg, i, f, d;
    u8 *fr;
    s32 v[3], out[2];
    u32 w;
    s32 h;
#ifdef PLATFORM_PC
    /* the original reads some of these before it writes them (what its frame held, mostly the previous call's
     * leftovers); a defined neutral zero here, the Saturn's frame is unchanged */
    v[0] = v[1] = v[2] = out[0] = out[1] = 0;
    w = 0;
    h = 0;
    d = 0;
#endif
    if (!MEM32(s + 36))
        goto draw;
    for (;;) {
        if (MEMS16(s + 42) > 0) {
            i = MEMS16(s + 42) - 1;
            MEM16(s + 42) = i;
            if (s[67])
                MEM16(s + 42) = i - 1;
            f = (s8)s[62];
            break;
        }
        i = MEMS16(s + 40);
        MEM16(s + 40) = i + 1;
        sc = (s16 *)MEM32(s + 36);
        code = sc[i];
        MEM16(s + 40) = i + 2;
        arg = ((s16 *)MEM32(s + 36))[(s16)(i + 1)];
        if ((u32)(code - 0xF1) > 14 || code == 0xFC) {
            s[62] = code;
            MEM16(s + 42) = MEM16(s + 42) + arg;
            f = code;
            break;
        }
        if (code == 0xF1)
            s[64] = arg;
        else if (code == 0xF2) {
            MEM16(s + 40) = MEM16(s + 40) - 2;
            f = (s8)s[62];
            break;
        } else if (code == 0xF3) {
            if (arg == -0x8000)
                s[66] = x005_dir_entry(MEMS16(s + 34))[7];
            else
                s[66] = arg;
        } else if (code == 0xF6)
            MEM16(s + 42) = MEM16(s + 42) + arg;
        else if (code == 0xFD)
            s1st_sound(arg);
        else if (code == 0xFE)
            MEM16(s + 40) = arg;
        else if (code == 0xFF)
            x005_anim_set(s, arg);
    }
    if (!MEM32(s + 48))
        goto draw;
    switch ((s8)s[64]) {
    case 2:
        d = (u16)a >> 15;
        break;
    case 4:
        d = ((u8 *)0x0604145C)[(u16)a >> 13];
        break;
    case 5:
        d = ((u8 *)0x0604146C)[((s32)((u16)a + 0x1000) >> 13) & 7];
        break;
    case 6:
        d = ((u8 *)0x06041474)[(u16)a >> 10];
        break;
    case 8:
        d = ((u8 *)0x06041464)[(u16)a >> 13];
        break;
    case 17:
        d = (u16)((((u32)(s32)a >> 8) & 0x80) ^ 0x80);
        break;
    default:
        d = 0;
    }
    f = (s16)((d & 7) + f);
    MEM16(s) = (d & 0x80) ? 18 : 2;
    if ((s8)s[61] == f)
        goto draw;
    if (MEMS32(FRAMES_UPLOADED) > 9 && (s8)s[61] != -1)
        goto draw;
    if (s[63]) {
        fr = (u8 *)((u32 *)MEM32(s + 48))[f];
        if (fr) {
            if ((u32)fr - 0x210000 > 0xEFFFF || MEM16(fr))
                s1st_debug_print(0x0603CCC0, 10, 10);
            else
                s1st_decompress2((u32)fr, 0x060B0000);
            PC_SPRITE_TEX(MEMS16(s + 34), 0x060B0000, MEM16(s + 52), MEM16(s + 54));
            if (OPT(FIX_SPRITE_RESIZE)) {
                /* the slot moves when the size changed (export 7 to a sprite of another size): the command follows it
                 * (its address / 8 and size, as x005_instance_new sets them); no room (0): the command as it was */
                u32 t = s1st_handle_layout(MEMS16(s + 32), MEM16(s + 52), MEM16(s + 54), 1, 0x060B0000, 16);
                if (t) {
                    MEM16(s + 8) = t >> 3;
                    MEM16(s + 10) = ((MEM16(s + 52) >> 3) << 8) | MEM16(s + 54);
                }
            } else
                s1st_handle_layout(MEMS16(s + 32), MEM16(s + 52), MEM16(s + 54), 1, 0x060B0000, 16);
            MEM32(FRAMES_UPLOADED) = MEM32(FRAMES_UPLOADED) + 1;
        }
    } else {
        fr = (u8 *)((u32 *)MEM32(s + 48))[f];
        MEM16(s + 52) = MEM16(fr + 6);
        MEM16(s + 54) = MEM16(fr + 8);
        s[65] = MEM16(fr + 10);
        s[66] = MEM16(fr + 12);
        MEM16(s) = 2;
        MEM16(s + 4) = 0;
        MEM16(s + 6) = MEM16(fr + 2);
        MEM16(s + 8) = (s32)s1st_13BEC(MEMS16(fr)) >> 3;
        MEM16(s + 10) = ((MEM16(s + 52) >> 3) << 8) | MEMS16(s + 54);
        MEM16(s + 28) = 0xFFFF;
        if (MEMS16(fr + 4) == 1)
            MEM16(s + 4) = MEM16(s + 4) | 0x28;
        else if (MEMS16(fr + 4) == 3)
            MEM16(s + 4) = MEM16(s + 4) | 8;
    }
    s[61] = f;
draw:
    s1st_156F0(MEM32(s + 56), MEM32(s + 56), MEM32(s + 56));
    w = MEM16(s + 52);
    h = MEMS16(s + 54);
    v[0] = (s8)s[65] * 0x10000 - (s32)(((w << 8) >> 1) << 8);
    v[1] = (s8)s[66] * 0x10000 + 0x10000 - (h << 16);
    v[2] = 0;
    s1st_C9F4(v, out);
    MEM16(s + 12) = out[0];
    MEM16(s + 14) = out[1];
    v[0] = v[0] - 0x10000 + (s32)(w << 16);
    s1st_C9F4(v, out);
    MEM16(s + 16) = out[0];
    MEM16(s + 18) = out[1];
    v[1] = v[1] - 0x10000 + (h << 16);
    s1st_C9F4(v, out);
    MEM16(s + 20) = out[0];
    MEM16(s + 22) = out[1];
    v[0] = v[0] + 0x10000 - (s32)(w << 16);
    s1st_C9F4(v, out);
    MEM16(s + 24) = out[0];
    MEM16(s + 26) = out[1];
    v[0] = 0;
    v[1] = 0;
    s1st_05544((u16 *)s, s1st_C9F4(v, out) + 0x800000);
}

/* export 33: the directory's 64 slots emptied and all 1,024 ids set to 63 (none) */
ORIG(0x0603D124) void x005_dir_reset(void)
{
    s32 i;
    for (i = 0; i <= 63; i++)
        DIR_SLOTS[i] = 0;
    for (i = 0; i <= 1023; i++)
        DIR_IDS[i] = 63;
}

/* export 1: sprite id's directory entry (slot 63, never filled, gives 0 for an id not registered) */
ORIG(0x0603D158) u8 *x005_dir_entry(s32 id)
{
    return (u8 *)DIR_SLOTS[DIR_IDS[id]];
}

/* the first empty directory slot, 63 when none */
ORIG(0x0603D174) s32 x005_dir_slot_free(void)
{
    s32 i;
    for (i = 0; i <= 63; i++)
        if (!DIR_SLOTS[i])
            return i;
    return 63;
}

/* export 8: a directory entry (24 bytes: +0 s16 id, +10 s8 class tier or 0) of a sheet registered: a character's
 * (id up to 59) only for its tier now (X002 export 37); the id's slot (a free one when it has none) takes it; the
 * entry's two lists (+16, +20: words ended by 0) moved by the sheet's address, once (+16 still below 0x200000) */
ORIG(0x0603D194) void x005_dir_register(u8 *e, u32 sheet)
{
    s32 tier = (s8)e[10], k;
    u32 *p;
    if (tier && MEMS16(e) <= 59 && x002_class_tier_stub(MEMS16(e)) != tier)
        return;
    k = DIR_IDS[MEMS16(e)];
    if (k == 63) {
        k = x005_dir_slot_free();
        DIR_IDS[MEMS16(e)] = k;
    }
    DIR_SLOTS[k] = (u32)e;
    if (MEMS32(e + 16) > 0x1FFFFF)
        return;
    p = (u32 *)(MEM32(e + 16) += sheet);
    for (; *p; p++)
        *p += sheet;
    p = (u32 *)(MEM32(e + 20) += sheet);
    for (; *p; p++)
        *p += sheet;
}

/* a directory entry's slot emptied (the id keeps it); nothing calls it */
ORIG(0x0603D238) void x005_dir_slot_clear(u8 *e)
{
    DIR_SLOTS[DIR_IDS[MEMS16(e)]] = 0;
}

/* export 9: every entry of a sheet (24 bytes each, to id -1) registered (export 8) */
ORIG(0x0603D258) void x005_dir_register_sheet(u8 *sheet)
{
    u8 *e;
    for (e = sheet; MEMS16(e) != -1; e += 24)
        x005_dir_register(e, (u32)sheet);
}

/* export 10: every entry of a sheet unregistered: its id's slot emptied and the id set to 63 (id 0 is skipped) */
ORIG(0x0603D28C) void x005_dir_unregister_sheet(u8 *sheet)
{
    s16 *s;
    s32 k;
    for (; MEMS16(sheet) != -1; sheet += 24)
        if (MEMS16(sheet)) {
            s = &DIR_IDS[MEMS16(sheet)];
            k = *s;
            *s = 63;
            DIR_SLOTS[k] = 0;
        }
}

/* a sheet's frames loaded into VDP1 memory to stay there: a colour table each for the frames not of kind 1 (16
 * colours, 32 bytes, one texture slot 16 x n of kind 1 at 0x060414B4, 0x280 when there is no handle or no such
 * frame) with the frame's colour (+2) set to its address / 8; every entry registered (as export 8 but for any tier)
 * and every frame given a texture slot of its size and kind (+0 its handle); no handle left: "TEXTURE SLOT OVER", no
 * room: "TEXTURE AREA OVER" on the debug screen, and from then on each frame's handle 0x27E */
ORIG(0x0603D2F0) void x005_sheet_load_vram(u8 *sheet)
{
    u8 *e, *fr;
    u32 *p, vram = s1st_13C0C();
    s16 n = 0;
    s32 h, k, i, kind, err = 0;
    for (e = sheet; MEMS16(e) != -1; e += 24)
        for (p = (u32 *)MEM32(e + 16); *p; p++)
            if (MEMS16(*p + 4) != 1)
                n++;
    h = (s16)s1st_handle_alloc();
    if (h != 0x280 && n) {
        s1st_handle_layout(h, 16, n, 1, 0, 17);
        MEM16(VRAM_COLOURS) = h;
    } else
        MEM16(VRAM_COLOURS) = 0x280;
    for (e = sheet; MEMS16(e) != -1; e += 24) {
        k = DIR_IDS[MEMS16(e)];
        if (k == 63) {
            k = x005_dir_slot_free();
            DIR_IDS[MEMS16(e)] = k;
        }
        DIR_SLOTS[k] = (u32)e;
        for (i = 0; (fr = (u8 *)((u32 *)MEM32(e + 16))[i]) != 0; i++) {
            kind = MEMS16(fr + 4);
            if (kind != 1) {
                MEM16(fr + 2) = (s32)(vram + 0xDA400000) / 8;
                vram += 32;
            }
            if (!err) {
                h = (s16)s1st_handle_alloc();
                if (h == 0x280) {
                    s1st_debug_print(0x0603D2C8, 10, 10);
                    err = 1;
                }
                if (!s1st_handle_layout(h, MEMS16(fr + 6), MEMS16(fr + 8), kind, 0, 17)) {
                    s1st_debug_print(0x0603D2DC, 10, 10);
                    err = 1;
                }
            }
            MEM16(fr) = err ? 0x27E : h;
        }
    }
}

/* a VRAM sheet unloaded: each entry's frames' handles freed (but 0x27E's) and the colour tables' handle; the
 * directory slot freed and set to 63 is the FIRST entry's each time (the id's address is taken once, before the
 * loop), so the other entries' ids keep their slots (as the original) */
ORIG(0x0603D4A4) void x005_sheet_unload_vram(u8 *sheet)
{
    u8 *e, *fr;
    s16 *s;
    s32 k, i;
    if (MEMS16(sheet) != -1) {
        s = &DIR_IDS[MEMS16(sheet)];
        for (e = sheet; MEMS16(e) != -1; e += 24) {
#if OPT_FIX_SPRITE_UNLOAD_SLOT
            s = &DIR_IDS[MEMS16(e)];
#endif
            k = *s;
            *s = 63;
            DIR_SLOTS[k] = 0;
            for (i = 0; (fr = (u8 *)((u32 *)MEM32(e + 16))[i]) != 0; i++)
                if (MEMS16(fr) != 0x27E)
                    s1st_text_free(MEMS16(fr));
        }
    }
    s1st_text_free(MEMS16(VRAM_COLOURS));
}

/* a sprite instance set from its id's directory entry (+34): its animations (+44, from the entry's +20) and frames
 * (+48, +16), size (+52, +54), scale (+56, +12), facing mode (+64, +6) and y offset (+66, +7); x offset 0, no frame
 * shown (+61 -1), no animation; 0, or -1 without an entry */
ORIG(0x0603D534) s32 x005_instance_reset(u8 *s)
{
    u8 *e = x005_dir_entry(MEMS16(s + 34));
    if (!e)
        return -1;
    MEM32(s + 44) = MEM32(e + 20);
    MEM32(s + 48) = MEM32(e + 16);
    MEM16(s + 52) = MEM16(e + 2);
    MEM16(s + 54) = MEM16(e + 4);
    MEM32(s + 56) = MEM32(e + 12);
    s[64] = e[6];
    s[66] = e[7];
    s[65] = 0;
    s[61] = -1;
    MEM32(s + 36) = 0;
    MEM16(s + 40) = 0;
    return 0;
}

/* a sprite instance's animation n (bit 7: carry on from where the old one was): nothing when it is already running;
 * one the entry doesn't have: animation 0 and "No Motion!" on the debug screen; the facing mode and y offset reset
 * from the entry. 0, or -1 without an animation list */
ORIG(0x0603D5BC) s32 x005_anim_set(u8 *s, s32 n)
{
    s32 keep = n & 0x80;
    u32 *list, a;
    u8 *e;
    n &= 127;
    if (MEM32(s + 36) && (s8)s[60] == n)
        return 0;
    list = (u32 *)MEM32(s + 44);
    if (!list)
        return -1;
    a = list[n];
    if (!a) {
        n = 0;
        a = list[0];
        s1st_debug_print(0x0603D5B0, 10, 26);
    }
    MEM32(s + 36) = a;
    if (!keep) {
        MEM16(s + 40) = 0;
        MEM16(s + 42) = 0;
    }
    e = x005_dir_entry(MEMS16(s + 34));
    s[64] = e[6];
    s[66] = e[7];
    s[60] = n;
    return 0;
}

/* a ground quad: the 32-unit cell of the height map (0x060B2000, 64 x 64 cells of 4 corner bytes, height -2 each)
 * under (x, z) put on screen into VDP1 command c's corners, drawn at the deepest corner + 0x800000 on 8 of every 10
 * calls (0x060414B8); nothing without a command */
ORIG(0x0603D664) void x005_ground_quad(s32 x, s32 z, u8 *c)
{
    s32 v[3], out[2], d, x0, z0, t;
    u8 *p;
#ifdef PLATFORM_PC
    out[0] = out[1] = 0;   /* a point behind the near plane leaves out unwritten; the original reads its frame's leftovers */
    d = t = 0;
#endif
    if (!c)
        return;
    p = (u8 *)(0x060B2000 + (((z / 0x200000) << 6) + x / 0x200000) * 4);
    x0 = x & 0xFFE00000;
    z0 = z & 0xFFE00000;
    v[0] = x0 + 0x1F0000;
    v[1] = -(s32)*p++ << 17;
    v[2] = z0;
    d = s1st_C9F4(v, out);
    MEM16(c + 16) = out[0];
    MEM16(c + 18) = out[1];
    v[0] = x0;
    v[1] = -(s32)*p++ << 17;
    t = s1st_C9F4(v, out);
    if (t > d)
        d = t;
    MEM16(c + 12) = out[0];
    MEM16(c + 14) = out[1];
    v[1] = -(s32)*p++ << 17;
    v[2] = z0 + 0x1F0000;
    t = s1st_C9F4(v, out);
    if (t > d)
        d = t;
    MEM16(c + 24) = out[0];
    MEM16(c + 26) = out[1];
    v[0] = x0 + 0x1F0000;
    v[1] = -(s32)*p << 17;
    t = s1st_C9F4(v, out);
    if (t > d)
        d = t;
    MEM16(c + 20) = out[0];
    MEM16(c + 22) = out[1];
    MEM32(GROUND_COUNT) = MEM32(GROUND_COUNT) + 1;
    if (MEMS32(GROUND_COUNT) <= 8)
        s1st_05544((u16 *)c, d + 0x800000);
    if (MEMS32(GROUND_COUNT) == 10)
        MEM32(GROUND_COUNT) = 0;
}

/* export 0: X005 started: the sprite instances and the shadow (0x0603CAE0), the object pool cleared, no camera
 * target, the camera's angles (pitch 0xEC00) and distances (-512.0), 1ST's projection distance 0x2000000, no camera
 * shake, the script VM (0x0603E2C8, priority 0x10A) and 0x0603DEFC (0x100) as tasks, 0x060414DC decompressed to
 * 0x060B0000 and laid out 32 x 32 in handle 0x27E (its address / 8 at 0x060414C4) */
ORIG(0x0603D7CC) void x005_init(void)
{
    x005_sprites_init();
#ifdef PLATFORM_PC
    MEM32(0x0603CA44) = OBJECTS;                   /* export 27's word: X006, X007, X008, X022 and the scenes read the pool through it */
#endif
    s1st_clear_words(OBJECTS, X005_POOL_WORDS);
    MEM32(CAMERA_TARGET) = 0;
    MEM16(CAMERA_ANGLES + 4) = 0;
    MEM16(CAMERA_ANGLES + 2) = 0;
    MEM16(CAMERA_ANGLES) = 0xEC00;
    MEM32(CAMERA_DIST) = 0xFE000000;
    MEM32(CAMERA_DIST + 4) = 0xFE000000;
    s1st_CC7C(0x02000000);
    x005_camera_shake(0, 0);
    s1st_task_add(0x0603E2C8, 0x10A);
    s1st_task_add(0x0603DEFC, 0x100);
    s1st_decompress(0x060414DC, 0x060B0000);
    MEM16(0x060414C4) = s1st_handle_layout(0x27E, 32, 32, 1, 0x060B0000, 16) >> 3;
}

/* export 14: the camera's bounds (4 s16, to 16.16) */
ORIG(0x0603D8A8) void x005_camera_bounds(s16 *b)
{
    s32 i;
    for (i = 0; i <= 3; i++)
        CAMERA_BOUNDS[i] = *b++ << 16;
}

/* export 15: the player's bounds (4 s16, to 16.16; script op 25 keeps to them) */
ORIG(0x0603D8C4) void x005_player_bounds(s16 *b)
{
    s32 i;
    for (i = 0; i <= 3; i++)
        PLAYER_BOUNDS[i] = *b++ << 16;
}

/* export 11: the first free object (script 0) of the 80, else 0; not initialised (a freed one is all zero) */
ORIG(0x0603D8E0) u8 *x005_obj_alloc(void)
{
    u8 *o = (u8 *)OBJECTS;
    s32 i;
    for (i = 0; i <= X005_OBJ_LAST; i++, o += 116)
        if (!MEM32(o))
            return o;
    return 0;
}

/* export 12: an object freed: a sprite object's (kind 1) instance (+88) freed, then its 0x74 bytes zeroed (also for
 * a null object, as the original: 116 bytes at address 0) */
ORIG(0x0603D904) void x005_obj_free(u8 *o)
{
    u32 i;
    if (o && (o[92] & 15) == 1)
        x005_instance_free((u8 *)MEM32(o + 88));
    for (i = 0; i <= 28; i++)
        MEM32((u32)o + i * 4) = 0;
}

/* export 2: an object (code: kind << 12 | sprite id; ids 0xC7, 0x11F, 0x166, 0x17D and 0x181 are kind 4, 0x127
 * kind 8) at (x, y, z): the first free one (the free search is made twice, the first answer unused), radius 16.0;
 * kind 1 gets a sprite instance of the id, animation 0, kind byte 1 and the entry's height / 2 as its radius (none
 * free: kind byte 0, "NO SPRITE" and the id on the debug screen, sound 0x202 and, in debug mode, a wait for a
 * button), kind 4 the kind byte 0, kind 8 the kind byte 8; then its place (export 3), script 0x0604156C, scale 1.0,
 * speeds 4.0 and 2.0, +93 3, +76 2.0, +72 0x4000, +97 0, +98 1, facing 0x8000, +84 0. 0 when none is free.
 * OPT_SCENARIO_BANKS (dfx1, 22 Dec 2026): in the S1 and S2 banks +93 is 1, as those discs' own X005 create it (the US S1
 * disc's create 0x0603EB9C, X005 at 0x0603DC00, stores 1 at 0x0603ECF6; S2's (GS-9188) 0x0603D188 at 0x0603D342; S3's
 * 0x0603DB3A and the PD's store 3): bit 0, the ground's height
 * followed, without bit 1, gravity. Their scenes were made for it: S1's X1ASPI_H lifts the birdman Zero (actor 0x39) and
 * actor 9 by 20.0 with +80 = 0x140000 (the next move adds the ground's height minus +80 to y), and S1's engine keeps them
 * there (y -20.0 on the original disc); with S3's 3 gravity pulled them back to the ground, 19 pixels lower on screen.
 * S3's own scenes that lift an actor clear bit 1 themselves (+93 = 0x15 before +80) */
ORIG(0x0603D964) NO_BIT_TESTS u8 *x005_obj_create(s32 code, s32 x, s32 y, s32 z)
{
    s32 kind, id, h;
    u8 *o, *s;
    x005_obj_alloc();
    kind = code / 0x1000;
    id = code & 0xFFF;
    if (id == 0x127)
        kind = 8;
    else if (id == 0xC7 || id == 0x11F || id == 0x166 || id == 0x17D || id == 0x181)
        kind = 4;
    o = x005_obj_alloc();
    if (!o)
        return 0;
    MEM32(o + 24) = 0x100000;
    if (kind == 4)
        o[92] = 0;
    else if (kind == 8)
        o[92] = 8;
    else if (kind == 1) {
        s = x005_instance_new(id);
        if (s) {
            MEM16(s + 34) = id;
            x005_instance_reset(s);
            x005_anim_set(s, 0);
            o[92] = 1;
            MEM32(o + 88) = (u32)s;
            h = (s8)x005_dir_entry(id)[9];
            MEM32(o + 24) = (h / 2) << 16;
        } else {
            o[92] = 0;
            s1st_debug_print(0x0603D944, 10, 10);
            s1st_14354(id, 10, 11);
            s1st_sound(0x202);
            if (DEBUG_ONLY(MEM8(DEBUG_MODE)) && !MEM8(0x06021521)) {
                while (MEM16(PAD_HELD))
                    s1st_frame_wait(1);
                while (!MEM16(PAD_HELD))
                    s1st_frame_wait(1);
            }
            s1st_debug_print(0x0603D954, 10, 10);
            s1st_debug_print(0x0603D954, 10, 11);
        }
    }
    x005_obj_set_pos(o, x, y, z);
    MEM32(o) = 0x0604156C;
    MEM16(o + 4) = 0;
    MEM32(o + 28) = 0x10000;
    MEM32(o + 32) = 0x10000;
    MEM32(o + 36) = 0x10000;
    MEM32(o + 52) = 0x40000;
    MEM32(o + 56) = 0x20000;
#if OPT_SCENARIO_BANKS
    o[93] = (u32)(BANK_ACTIVE - BANK_S1) <= BANK_S2 - BANK_S1 ? 1 : 3;   /* (dfx1) S1's and S2's X005: 1 */
#else
    o[93] = 3;
#endif
    MEM32(o + 76) = 0x20000;
    MEM32(o + 72) = 0x4000;
    o[97] = 0;
    o[98] = 1;
    MEM16(o + 8) = 0x8000;
    MEM32(o + 84) = 0;
    return o;
}

/* export 5: an object's script (32-bit words) from its start: pc 0, +99, +100 and +95 cleared, a sprite object's
 * instance not fast (+67 0); in debug mode a script above *0x060214A8 is reported (0x0600D298). Nothing for no
 * object */
ORIG(0x0603DBD4) void x005_obj_set_script(u8 *o, u32 script)
{
    if (!o)
        return;
    if (DEBUG_ONLY(MEM8(DEBUG_MODE)) && script > MEM32(0x060214A8))
        s1st_D298(0x0603DBBC, 0x25E58282);
    MEM32(o) = script;
    MEM16(o + 4) = 0;
    o[99] = 0;
    MEM16(o + 100) = 0;
    o[95] = 0;
    if ((o[92] & 15) == 1)
        ((u8 *)MEM32(o + 88))[67] = 0;
}

/* export 6: a sprite object's animation n (0x0603D5BC) */
ORIG(0x0603DC4C) void x005_obj_set_anim(u8 *o, s32 n)
{
    if (o && (o[92] & 15) == 1)
        x005_anim_set((u8 *)MEM32(o + 88), n);
}

/* export 7: a sprite object's sprite id (when id is 0 or more) and its instance reset from the entry */
ORIG(0x0603DC74) void x005_obj_set_sprite(u8 *o, s32 id)
{
    u8 *s;
    if (o && (o[92] & 15) == 1) {
        s = (u8 *)MEM32(o + 88);
        if (id >= 0)
            MEM16(s + 34) = id;
        x005_instance_reset(s);
    }
}

/* export 21: the object walks by the pad (script 0x06041570) */
ORIG(0x0603DCA8) void x005_obj_script_player(u8 *o)
{
    x005_obj_set_script(o, 0x06041570);
}

/* export 22: the object's script stopped (0x060415A8: END); a move under way goes on */
ORIG(0x0603DCC0) void x005_obj_stop(u8 *o)
{
    x005_obj_set_script(o, 0x060415A8);
}

/* export 23: the object follows its +108 (script 0x0604158C) */
ORIG(0x0603DCD8) void x005_obj_script_follow(u8 *o)
{
    x005_obj_set_script(o, 0x0604158C);
}

/* export 28: frames waited (300 at most) until the object's script is at an END (16) */
ORIG(0x0603DCF0) void x005_obj_wait_script(u8 *o)
{
    s32 i = 0;
    while (((u32 *)MEM32(o))[MEMS16(o + 4)] != 16) {
        s1st_frame_wait(1);
        if (++i > 0x12B)
            break;
    }
}

/* an object drawn as a sprite (kind 1) with the camera angle a: its shadow first (unless +92 bit 6): the shadow
 * command at 0x06041850 as a square of the object's radius at its ground height (+80) turned with the camera's yaw,
 * scaled (+36, +32, +36); then the object's place with the rotation dropped (it faces the screen), turned by its
 * roll (+10) and the camera's, scaled (+28-+36), and its instance drawn at its facing (+8) less a */
ORIG(0x0603DD30) void x005_obj_draw(u8 *o, s32 a)
{
    s32 ang = (s16)a, m[12], v[3], out[2], r;
    if (!(o[92] & 0x40)) {
        s1st_15620();
        s1st_055BC(MEM32(o + 12), MEM32(o + 80), MEM32(o + 20));
        s1st_09ADC(MEMS16(CAMERA_ANGLES + 2));
        s1st_156F0(MEM32(o + 36), MEM32(o + 32), MEM32(o + 36));
        r = MEM32(o + 24);
        v[0] = -r / 2;
        v[1] = 0;
        v[2] = v[0];
        s1st_C9F4(v, out);
        MEM16(SHADOW_CMD + 12) = out[0];
        MEM16(SHADOW_CMD + 14) = out[1];
        v[0] = v[0] - 0x10000 + r;
        s1st_C9F4(v, out);
        MEM16(SHADOW_CMD + 16) = out[0];
        MEM16(SHADOW_CMD + 18) = out[1];
        v[2] = v[2] - 0x10000 + r;
        s1st_C9F4(v, out);
        MEM16(SHADOW_CMD + 20) = out[0];
        MEM16(SHADOW_CMD + 22) = out[1];
        v[0] = v[0] + 0x10000 - r;
        s1st_C9F4(v, out);
        MEM16(SHADOW_CMD + 24) = out[0];
        MEM16(SHADOW_CMD + 26) = out[1];
        v[0] = 0;
        v[2] = 0;
        s1st_05544((u16 *)SHADOW_CMD, s1st_C9F4(v, out) + 0x800000);
        s1st_15650();
    }
    s1st_15620();
    s1st_055BC(MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
    s1st_0A274(m);
    s1st_1568A(0);
    s1st_055BC(m[9], m[10], m[11]);
    s1st_09B54((s16)(MEMS16(o + 10) + MEMS16(CAMERA_ANGLES + 4)));
    s1st_156F0(MEM32(o + 28), MEM32(o + 32), MEM32(o + 36));
    x005_instance_draw((u8 *)MEM32(o + 88), (s16)(MEMS16(o + 8) - ang));
    s1st_15650();
}

/* the frame's drawing (a task, priority 0x100): the camera's angle (from the point it looks at to it), the frame
 * count 0x060415B0, the uploads 0x06041870 zeroed, the camera matrix (1ST 0x06009BF8 from 0x06023AE0 to 0x06023AD0,
 * roll 0x06023A1C); unless flag 0x10F, each object in use and on screen (with flag 0x13C under its own matrix +84 or
 * the camera's) drawn by its kind (+92 low nibble: 1 a sprite (0x0603DD30), 2 a model (+88; turned z, y, x by +10,
 * +8, +6 and scaled), 4 and 7 X006 export 31 (mode 0, 1), 5 its own function (+88), 8 X006 export 32), with a ground
 * quad first for +92 bit 7; then the colours cycled (0x0603E13C). OPT_FIRST_PERSON_VIEW: while FPV_ACTIVE the leader (the
 * camera rig's +108, else the followed object) is not drawn, its shadow neither: the eye stands in its head */
ORIG(0x0603DEFC) void x005_draw_task(void)
{
    s32 m[12], a, f, i;
    u8 *o;
#if OPT_FIRST_PERSON_VIEW
    u8 *me = 0;                              /* the field's first person: the leader (as x005_fp_view finds it) not drawn */
    if (MEM8(FPV_ACTIVE) && (me = (u8 *)MEM32(CAMERA_TARGET)) && MEM32(me + 108))
        me = (u8 *)MEM32(me + 108);
#endif
    a = (s16)s1st_atan(MEM32(CAMERA_POS + 8) - MEM32(CAMERA_AT + 8), MEM32(CAMERA_POS) - MEM32(CAMERA_AT));
    MEM32(0x060415B0) = MEM32(0x060415B0) + 1;
    MEM32(FRAMES_UPLOADED) = 0;
    s1st_1568A(0);
    s1st_9BF8(CAMERA_POS, CAMERA_AT, MEMS16(0x06023A1C));
    s1st_0A274(m);
    f = x002_flag(0x13C);
    if (!x002_flag(0x10F))
        for (i = 0, o = (u8 *)OBJECTS; i <= X005_OBJ_LAST; i++, o += 116) {
            if (!MEM32(o))
                continue;
#if OPT_FIRST_PERSON_VIEW
            if (o == me)
                continue;
#endif
            if (f) {
                if (MEM32(o + 84))
                    s1st_CC60(MEM32(o + 84));
                else
                    s1st_CC60((u32)m);
            }
            if (s1st_C91C((u32)(o + 12), MEM32(o + 24) << 2) <= 0)
                continue;
            if (o[92] & 0x80)
                x005_ground_quad(MEM32(o + 12), MEM32(o + 20), (u8 *)0x060414BC);
            switch (o[92] & 15) {
            case 1:
                x005_obj_draw(o, a);
                break;
            case 2:
                s1st_15620();
                s1st_055BC(MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
                s1st_09B54(MEMS16(o + 10));
                s1st_09ADC(MEMS16(o + 8));
                s1st_09A64(MEMS16(o + 6));
                s1st_156F0(MEM32(o + 28), MEM32(o + 32), MEM32(o + 36));
                s1st_170DC(MEM32(o + 88));
                s1st_15650();
                break;
            case 4:
                x006_obj_model(o, 0);
                break;
            case 5:
                ((void (*)(u8 *))MEM32(o + 88))(o);
                break;
            case 7:
                x006_obj_model(o, 1);
                break;
            case 8:
                x006_obj_model2(o);
                break;
            }
        }
    x005_colour_cycle();
}

/* the four grey colours at VDP2 colour RAM 0x25C0BCC0 cycled: entries (n + 3), (n + 1), (n - 1) and (n + 1) mod 16
 * of 0x060415B4 as RGB greys, n (0x060415AC) counting down from 16 */
ORIG(0x0603E13C) void x005_colour_cycle(void)
{
    s32 c = MEM32(0x060415AC), n = c - 1;
    u32 v0, v1, v2;
    u16 *p = (u16 *)0x25C0BCC0, g1;
    MEM32(0x060415AC) = n;
    v0 = ((u32 *)0x060415B4)[(c + 3) % 16];
    v1 = ((u32 *)0x060415B4)[(c + 1) % 16];
    v2 = ((u32 *)0x060415B4)[n % 16];
    *p++ = (v0 << 10) | (v0 << 5) | 0x8000 | v0;
    g1 = (v1 << 10) | (v1 << 5) | 0x8000 | v1;
    *p++ = g1;
    *p++ = (v2 << 10) | (v2 << 5) | 0x8000 | v2;
    *p = g1;
    if (n <= 0)
        MEM32(0x060415AC) = 16;
}

/* script op 31: the running object goes to the script its argument names, from its start */
ORIG(0x0603E228) void x005_op_goscript(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    MEM32(o) = *(u32 *)MEM32(CUR_ARGS);
    MEM16(o + 4) = 0;
}

/* export 20: frames waited (300 at most) until the object has arrived (0x0603E280) */
ORIG(0x0603E244) void x005_obj_wait_move(u8 *o)
{
    s32 i = 0;
    while (!x005_obj_arrived(o)) {
        s1st_frame_wait(1);
        if (++i > 0x12B)
            break;
    }
}

/* the object has no move target: x, y and z of +60 all 0x80000000 (x and z only when +93 is set) */
ORIG(0x0603E280) s32 x005_obj_arrived(u8 *o)
{
    if (!o[93])
        return MEM32(o + 60) == 0x80000000 && MEM32(o + 64) == 0x80000000 && MEM32(o + 68) == 0x80000000;
    return MEM32(o + 60) == 0x80000000 && MEM32(o + 68) == 0x80000000;
}

/* the objects' frame (a task, priority 0x10A): for each of the 80 in use (0x06042AE4 the one running): its
 * function (+112) called; unless paused (+99), its wait (+102) counted down or its script run (ops by 0x060415F4 with
 * 0x060429D0 the arguments, a word above 63 skipped) until an op stops it (0x06042AE0 cleared); then its move: with
 * +93 0 in three dimensions (toward the target +60..+68 by the acceleration +56 up to the speed +52, or slowed by
 * +56 without one), else on x and z (the clamp there tested against +56), then for +93 bit 0 on the ground (the
 * height map 0x060B2000 interpolated; bit 1 keeps within 16 units; the speed cut by 3 x the height change up to
 * +56 / 2 unless bit 4; the ground +80), bit 1 falling (+76; a bounce by +72 on landing) and bit 2 bobbing (+44 from
 * 0x060416B0 by the phase +72, x +76 / 8 with bit 3, / 32 without); the place moved by the velocity, the target
 * given up when it is passed on the axis +94 names (16 x, 17 y, 18 z; with +96 the object put on it and stopped);
 * unless +98 bit 1, map kinds 1 and 14 (0x060B6000) hide its shadow; +98 bit 0 turns it toward its way, 0x1000 a
 * frame at most. Then 0x06040BFC and, in debug mode (0x06023AC2), the free VDP1 memory on screen */
ORIG(0x0603E2C8) void x005_vm_task(void)
{
    s32 i, px, py, pz, dx, dy, dz, d, k, s, vx, vy, vz, g, h0, h1, fx, fz, gx, gz, t;
    u32 z;
    s32 out[3];
    u32 *ins;
    u8 *o, *p;
    MEM32(CUR_OBJ) = OBJECTS;
    for (i = 0; i <= X005_OBJ_LAST; i++, MEM32(CUR_OBJ) = MEM32(CUR_OBJ) + 116) {
        o = (u8 *)MEM32(CUR_OBJ);
        if (!MEM32(o))
            continue;
        if (MEM32(o + 112))
            ((void (*)(u8 *))MEM32(o + 112))(o);
        o = (u8 *)MEM32(CUR_OBJ);
        if (o[99])
            continue;
        if (MEMS16(o + 102)) {
            MEM16(o + 102) = MEM16(o + 102) - 1;
        } else {
            MEM16(VM_RUN) = 1;
            do {
                o = (u8 *)MEM32(CUR_OBJ);
                ins = (u32 *)MEM32(o) + MEMS16(o + 4);
                MEM32(CUR_ARGS) = (u32)ins;
                if (*ins > 63)
                    MEM16(o + 4) = MEM16(o + 4) + 1;
                else {
                    MEM32(CUR_ARGS) = (u32)(ins + 1);
                    ((void (*)(void))HANDLERS[*ins])();
                }
            } while (MEM16(VM_RUN));
            if (!MEM32(MEM32(CUR_OBJ)))
                continue;
        }
        o = (u8 *)MEM32(CUR_OBJ);
        px = MEM32(o + 12);
        py = MEM32(o + 16);
        pz = MEM32(o + 20);
        if (!o[93]) {
            if (MEM32(o + 60) != 0x80000000) {
                dx = (s16)((MEMS32(o + 60) - px) / 0x10000);
                dy = (s16)((MEMS32(o + 64) - py) / 0x10000);
                dz = (s16)((MEMS32(o + 68) - pz) / 0x10000);
                d = s1st_isqrt(dx * dx + dy * dy + dz * dz);
                if (!d) {
                    px = MEM32(o + 60);
                    py = MEM32(o + 64);
                    pz = MEM32(o + 68);
                } else {
                    k = s1st_divfx(d << 16, MEM32(o + 56));
                    MEM32(o + 40) = MEM32(o + 40) + dx * k;
                    MEM32(o + 44) = MEM32(o + 44) + dy * k;
                    MEM32(o + 48) = MEM32(o + 48) + dz * k;
                    vx = MEM32(o + 40);
                    vy = MEM32(o + 44);
                    vz = MEM32(o + 48);
                    s = s1st_sqrtfx(s1st_mulfx(vx, vx) + s1st_mulfx(vy, vy) + s1st_mulfx(vz, vz));
                    if (s > MEMS32(o + 52)) {
                        k = s1st_divfx(s, MEM32(o + 52));
                        MEM32(o + 40) = s1st_mulfx(vx, k);
                        MEM32(o + 44) = s1st_mulfx(vy, k);
                        MEM32(o + 48) = s1st_mulfx(vz, k);
                    }
                }
            } else {
                vx = MEM32(o + 40);
                vy = MEM32(o + 44);
                vz = MEM32(o + 48);
                s = s1st_sqrtfx(s1st_mulfx(vx, vx) + s1st_mulfx(vy, vy) + s1st_mulfx(vz, vz));
                if (s)
                    SLOW3(o, s, MEMS32(o + 56));
            }
        } else {
            if (MEM32(o + 60) != 0x80000000) {
                dx = (s16)((MEMS32(o + 60) - px) / 0x10000);
                dz = (s16)((MEMS32(o + 68) - pz) / 0x10000);
                d = s1st_isqrt(dx * dx + dz * dz);
                if (!d) {
                    px = MEM32(o + 60);
                    pz = MEM32(o + 68);
                } else {
                    k = s1st_divfx(d << 16, MEM32(o + 56));
                    MEM32(o + 40) = MEM32(o + 40) + dx * k;
                    MEM32(o + 48) = MEM32(o + 48) + dz * k;
                    vx = MEM32(o + 40);
                    vz = MEM32(o + 48);
                    s = s1st_sqrtfx(s1st_mulfx(vx, vx) + s1st_mulfx(vz, vz));
                    if (s > MEMS32(o + 56)) {
                        k = s1st_divfx(s, MEM32(o + 52));
                        MEM32(o + 40) = s1st_mulfx(vx, k);
                        MEM32(o + 48) = s1st_mulfx(vz, k);
                    }
                }
            } else {
                vx = MEM32(o + 40);
                vz = MEM32(o + 48);
                s = s1st_sqrtfx(s1st_mulfx(vx, vx) + s1st_mulfx(vz, vz));
                if (!s) {
                    MEM32(o + 40) = 0;
                    MEM32(o + 48) = 0;
                } else {
                    t = s - MEMS32(o + 56);
                    if (t < 0)
                        t = 0;
                    k = s1st_divfx(s, t);
                    MEM32(o + 40) = s1st_mulfx(vx, k);
                    MEM32(o + 48) = s1st_mulfx(vz, k);
                }
            }
            if ((s8)o[93] & 1) {
                gx = (s16)((MEMS32(o + 40) + px + 0x8000) / 0x10000);
                gz = (s16)((MEMS32(o + 48) + pz + 0x8000) / 0x10000);
                fx = gx & 31;
                fz = gz & 31;
                p = (u8 *)(0x060B2001 + ((((gz >> 5) & 63) << 6) + ((gx >> 5) & 63)) * 4);
                h0 = (p[0] << 16) + ((p[-1] - p[0]) * (fx << 16)) / 32;
                h1 = (p[1] << 16) + ((p[2] - p[1]) * (fx << 16)) / 32;
                g = -(h0 * 2 + ((h1 - h0) * fz) / 16);
                d = g - MEMS32(o + 80);
                if (!(((s8)o[93] & 2) && g - py > 0x100000))
                    py += d;
                if (d < 0)
                    d = -d;
                if (d > MEMS32(o + 56) / 2)
                    d = MEMS32(o + 56) / 2;
                d *= 3;
                if (d && !(o[93] & 16)) {
                    vx = MEM32(o + 40);
                    vy = MEM32(o + 44);
                    vz = MEM32(o + 48);
                    s = s1st_sqrtfx(s1st_mulfx(vx, vx) + s1st_mulfx(vy, vy) + s1st_mulfx(vz, vz));
                    if (s)
                        SLOW3(o, s, d);
                }
                MEM32(o + 80) = g;
            }
            if (o[93] & 2) {
                g = MEM32(o + 80);
                if (py < g)
                    MEM32(o + 44) = MEM32(o + 44) + MEM32(o + 76);
                else if (MEMS32(o + 44) > 0) {
                    py = g;
                    t = s1st_mulfx(MEM32(o + 44), MEM32(o + 72));
                    MEM32(o + 44) = -t;
                    if (t < 0)
                        t = -t;
                    if (t <= MEMS32(o + 76))
                        MEM32(o + 44) = 0;
                }
            }
            if (o[93] & 4) {
                k = MEM32(o + 72) & 31;
                if (o[93] & 8)
                    MEM32(o + 44) = (s32)(MEM32(o + 76) * BOB_TABLE[k]) / 8;
                else
                    MEM32(o + 44) = (s32)(MEM32(o + 76) * BOB_TABLE[k]) / 32;
                MEM32(o + 72) = (MEM32(o + 72) + 1) & 31;
            }
        }
        px += MEM32(o + 40);
        py += MEM32(o + 44);
        pz += MEM32(o + 48);
        k = 0;
        switch (o[94]) {
        case 16:
            if (px == MEMS32(o + 60) || ((MEMS32(o + 12) - MEMS32(o + 60)) ^ (px - MEMS32(o + 60))) < 0)
                k = 1;
            break;
        case 17:
            if (py == MEMS32(o + 64) || ((MEMS32(o + 16) - MEMS32(o + 64)) ^ (py - MEMS32(o + 64))) < 0)
                k = 1;
            break;
        case 18:
            if (pz == MEMS32(o + 68) || ((MEMS32(o + 20) - MEMS32(o + 68)) ^ (pz - MEMS32(o + 68))) < 0)
                k = 1;
            break;
        }
        if (k) {
            if (o[96]) {
                px = MEM32(o + 60);
                MEM32(o + 40) = 0;
                pz = MEM32(o + 68);
                MEM32(o + 48) = 0;
                if (!o[93]) {
                    py = MEM32(o + 64);
                    MEM32(o + 44) = 0;
                }
            }
            MEM32(o + 60) = 0x80000000;
            MEM32(o + 64) = 0x80000000;
            MEM32(o + 68) = 0x80000000;
            o[94] = 0;
        }
        MEM32(o + 12) = px;
        MEM32(o + 16) = py;
        MEM32(o + 20) = pz;
        if (!(o[98] & 2)) {
            k = MEMS16(MAP_ATTR + (((pz / 0x200000) & 63) * 64 + ((px / 0x200000) & 63)) * 2) & 15;
#if OPT_PD_WATER_SHADOW
            /* the Premium Disc's own map (its bank): terrain 9 (water) hides the shadow too (difference 11) */
            if (k == 1 || k == 14 || (k == 9 && OPT_SCENARIO_BANKS && BANK_ACTIVE == BANK_PD))
#else
            if (k == 1 || k == 14)
#endif
                o[92] = o[92] | 0x40;
            else
                o[92] = o[92] & 0xBF;
        }
        if (o[98] & 1) {
            vx = MEM32(o + 40);
            vz = MEM32(o + 48);
            if (vx || vz) {
                k = s1st_atan(vz, vx);
                d = (s16)(k - MEMS16(o + 8));
                if (d > 0x1000)
                    d = 0x1000;
                if (d < -0x1000)
                    d = -0x1000;
                MEM16(o + 8) = d + MEMS16(o + 8);
            }
        }
    }
    z = OPT(FREE_ZOOM) ? x005_free_zoom() : 0;      /* (the pad's word and the analog triggers, put back after the camera's frame) */
#if OPT_FIRST_PERSON || OPT_FIRST_PERSON_VIEW
    t = x005_fp_input();                 /* (the zoom button's mask, put back after the camera's frame) */
    x005_camera_update();
    x005_fp_view(t);
#else
    x005_camera_update();
#endif
    if (z) {
        MEM16(PAD_HELD) = z;
        MEM8(ANALOG_ON) = z >> 16;
    }
    if (MEM8(0x06023AC2)) {
        s1st_1431C(0x25C7D000 - s1st_13C0C(), 16, 1);
        s1st_1B2D0(&out[0], &out[1], &out[2]);
        s1st_14354(out[2], 24, 1);
    }
}

#if OPT_FIRST_PERSON || OPT_FIRST_PERSON_VIEW
/* OPT_FIRST_PERSON, before the camera's frame (x005_vm_task; in the dead tail of x005_instance_draw's slot): in a battle (flag 0x103), while the cancel button is held (GS +0x106, B)
 * a press of the view-reset button (GS +0x10C, Y) turns the first-person camera (camera mode GS +0x11E = 3) on or off, as outside a battle (the
 * owner, 12 Dec 2026, CS4: X, Y and Z together until then); B itself acts on its press as always, the view reset's mask is 0 meanwhile.
 * In first person the zoom button's mask (GS +0x10A, X 0x40 unless reconfigured) is 0 for the camera's frame, so it doesn't step the mode; returned for
 * x005_fp_view to put back. Outside a battle mode 3 becomes 0 (the zoom's mode 0). The flags are read from the game state's flag
 * bytes (+0x350 + n / 8, bit n & 7), as X002 export 12 does.
 * OPT_FIRST_PERSON_VIEW (the field's first person, first_person_view.h): outside a battle, while the cancel button is held (GS
 * +0x106, B) a press of the view-reset button (GS +0x10C, Y; the edge word 0x060214B0) turns the wish FPV_STATE on or off, and
 * the view-reset mask is 0 for the camera's frame (so Y doesn't also turn the yaw back), returned in the high half for
 * x005_fp_view to put back. FPV_ACTIVE: the wish, the camera following an object, no scripted camera (0x10C, 0x10D) and no story
 * cutscene (0x116) while the field loop is busy (0x104, X008 x008_field: clear while the leader walks under the player's
 * control): S1's scene 44 keeps 0x116 set while the player walks (until a first talk; 4 Dec 2026, real play), so 0x116
 * alone doesn't mean the player has no control. Then the zoom button's mask is 0 too. In a battle FPV_ACTIVE is 0.
 * FP1 (round 89): all of it only in a town or outdoors (first_person_view_scenes.h fpv_outdoor of the active bank's scene, GS
 * +0x10): indoors B + Y is the game's own and FPV_ACTIVE 0, the wish kept. FP3: a message talk begun while the view was in force
 * (the region word +20, X008 x008_field, and flag 0x137, X008 x008_talk) keeps it, as FPV_TALK, over the talk's cutscene flag
 * and scripted camera; the yaw held through it is put back when it ends. FP6 (round 92): an examining (the region word +24 set, X008
 * x008_field, from a facing press or the menu's Search) keeps it the same way unless a scripted camera is on (a story function). FP8: bit 2
 * of FPV_ACTIVE (FPV_NIGHT) while fpv_night (first_person_view_night.h) holds, for X003's x003_sky_set */
HELPER(0x0603D0A0)
ORIG(0x0603D0A0) u32 x005_fp_input(void)
{
    u8 *gs = (u8 *)MEM32(0x0602A054);
    u32 mask = MEM16(gs + 0x10A);
#if OPT_FIRST_PERSON_VIEW
    u32 was = MEM8(FPV_ACTIVE) & 3, talk;
    u32 *rg = (u32 *)MEM32(FPV_REGIONS);
    MEM8(FPV_ACTIVE) = 0;
#endif
    if (!(gs[0x350 + (0x103 >> 3)] & 1 << (0x103 & 7))) {
        if (gs[0x11E] == 3)
            gs[0x11E] = 0;
#if OPT_FIRST_PERSON_VIEW
        if (fpv_outdoor(BANK_ACTIVE, MEM16(gs + 0x10))) {
            if (MEM16(PAD_HELD) & MEM16(gs + 0x106)) {
                mask |= MEM16(gs + 0x10C) << 16;
                if (MEM16(PAD_PRESSED) & MEM16(gs + 0x10C))
                    MEM8(FPV_STATE) = MEM8(FPV_STATE) == FPV_ON ? 0 : FPV_ON;
                MEM16(gs + 0x10C) = 0;
            }
            talk = was && rg && ((rg[5] && gs[0x350 + (0x137 >> 3)] & 1 << (0x137 & 7))
                                 || (rg[6] && !(gs[0x350 + (0x10C >> 3)] & 0x30)));   /* FP6: examining as a talk */
            if (MEM8(FPV_STATE) == FPV_ON && MEM32(CAMERA_TARGET) && (talk || (!(gs[0x350 + (0x10C >> 3)] & 0x30)
                && !(gs[0x350 + (0x116 >> 3)] & 1 << (0x116 & 7) && gs[0x350 + (0x104 >> 3)] & 1 << (0x104 & 7))))) {
                MEM8(FPV_ACTIVE) = (talk ? FPV_TALK : 1) | (fpv_night(BANK_ACTIVE, MEM16(gs + 0x10), gs + 0x350) ? FPV_NIGHT : 0);
                MEM16(gs + 0x10A) = 0;
                if (!talk && was == FPV_TALK)
                    MEM16(CAMERA_YAW) = MEM16(FPV_YAW);
            }
        }
#endif
        return mask;
    }
#if OPT_FIRST_PERSON
    if (MEM16(PAD_HELD) & MEM16(gs + 0x106)) {
        mask |= MEM16(gs + 0x10C) << 16;
        if (MEM16(PAD_PRESSED) & MEM16(gs + 0x10C))
            gs[0x11E] = gs[0x11E] == 3 ? 0 : 3;
        MEM16(gs + 0x10C) = 0;
    }
#endif
    if (gs[0x11E] == 3)
        MEM16(gs + 0x10A) = 0;
    return mask;
}

/* OPT_FIRST_PERSON, after the camera's frame (in the dead tail of x005_vm_task's slot): the zoom button's mask put back; in first person (unless a story cutscene, flag 0x116,
 * or a scripted camera, flags 0x10C and 0x10D, has the camera) the eye put at the object the camera follows, 32 units up (its own
 * sprite there is at the eye, so not drawn), and the point it looks at 256 ahead and 16 down (about 3.6 degrees), the way the
 * camera faces (its yaw, which L and R turn). The camera's angles stay its own (X006 draws from the two points; its ground
 * plane's set-up stalled the game with the pitch level, 15 Nov 2026). X011's info windows first (x005_fp_windows).
 * OPT_FIRST_PERSON_VIEW: the view-reset mask put back too (when x005_fp_input took it); while FPV_ACTIVE the eye FPV_EYE units
 * above the object the camera's rig follows (its +108: the leader; else the followed object itself) and 4 units behind its
 * centre (FPV_BACK_SHIFT: the leader's head), looking the same way, and the object's facing (+8) set to the camera's yaw, so a
 * step sideways (the walk turns the leader to its heading) leaves it facing what the view faces, for talking and examining.
 * SGL's depth shift (GBR+172, FPV_ZSHIFT_AT) is FPV_ZSHIFT while the view is in force, the field's own FPV_ZSHIFT_FIELD (2, as
 * X006 x006_map_init sets it) again when it ends: the near limit is the focal length (512) >> the shift, 128 units in the
 * field, nearer than anyone the leader can talk to (48 at most, x008_talk_target), so such a person wasn't drawn (x005_draw_task's
 * clip test) and seemed to be walked through (the owner, R4, 13 Dec 2026); 8 units with FPV_ZSHIFT. Put back only while it is
 * still ours, so a combat's own shift (X014: 5) is never touched */
HELPER(0x0603EA70)
ORIG(0x0603EA70) void x005_fp_view(u32 mask)
{
    u8 *gs = (u8 *)MEM32(0x0602A054), *o = (u8 *)MEM32(CAMERA_TARGET);
    s32 w[3], k, p, up = 0x200000;
#if OPT_FIRST_PERSON_VIEW
    s32 back = 0;
#endif
    MEM16(gs + 0x10A) = mask;
    if (mask >> 16)
        MEM16(gs + 0x10C) = mask >> 16;
#if OPT_FIRST_PERSON_VIEW
    k = MEM8(FPV_ZSHIFT_AT);                /* the near limit: 8 units in the view, the field's 128 again after it */
    if (MEM8(FPV_ACTIVE) ? k != FPV_ZSHIFT : k == FPV_ZSHIFT)
        s1st_E6BC(MEM8(FPV_ACTIVE) ? FPV_ZSHIFT : FPV_ZSHIFT_FIELD);
    if (MEM8(FPV_ACTIVE)) {
        if (MEM32(o + 108))                 /* the camera's rig follows the leader (+108, X008 x008_map_enter), held */
            o = (u8 *)MEM32(o + 108);       /* in the camera's bounds: the eye is the leader's own place */
        if ((MEM8(FPV_ACTIVE) & 3) == FPV_TALK)   /* a talk: the view held where it was, the actors turned by the talk */
            MEM16(CAMERA_YAW) = MEM16(FPV_YAW);
        else {
            MEM16(FPV_YAW) = MEM16(CAMERA_YAW);
            MEM16(o + 8) = MEM16(CAMERA_YAW);
        }
        up = FPV_EYE << 16;
        back = 1;
        goto view;
    }
#endif
#if OPT_FIRST_PERSON
    x005_fp_windows(gs);
    if (gs[0x11E] != 3 || !o || gs[0x350 + (0x10C >> 3)] & 0x30 || gs[0x350 + (0x116 >> 3)] & 1 << (0x116 & 7))
        return;
#else
    return;
#endif
#if OPT_FIRST_PERSON_VIEW
view:
#endif
    s1st_15676();
    s1st_09ADC(MEMS16(CAMERA_YAW));
    s1st_09BCC(0, 0x100000, 0x1000000, w);
    s1st_15650();
    for (k = 0; k < 3; k++) {
        p = MEM32(o + 12 + 4 * k) - (k == 1 ? up : 0);
#if OPT_FIRST_PERSON_VIEW
        if (back && k != 1)                 /* the eye 4 units behind the leader's centre (FPV_BACK_SHIFT; by whole units */
            p -= (w[k] >> 16) << (16 - FPV_BACK_SHIFT);  /* first: an arithmetic >> 6 is a libgcc call on the SH-2) */
#endif
        MEM32(CAMERA_POS + 4 * k) = p;
        MEM32(CAMERA_AT + 4 * k) = p + w[k];
    }
}
#endif

#if OPT_FIRST_PERSON
/* OPT_FIRST_PERSON, each frame from x005_fp_view (in the dead tail of x005_vm_task's slot, after it): the battle's info windows,
 * X011's unit status windows (side 0 at y 39, side 1 at y 201) and its land effect window (y 39), 34 high all, moved 1,024 to
 * the left in first person (camera mode GS +0x11E = 3, which is 0 outside a battle) and back after it: off screen, X003 drawing
 * them and their shading there (its spans clamped to the left edge, empty). Found among X003's 12 windows (0x0603BEC0, 56
 * bytes: +4 in use, +10 height, +12 / +14 centre) by height and row, so not through X011's pointers, which outlive a window.
 * A new one opens from zero size and is moved before it shows. The action menu and messages are other windows and stay */
HELPER(0x0603EB48)
ORIG(0x0603EB48) void x005_fp_windows(u8 *gs)
{
    u8 *w;
    s32 x, d = gs[0x11E] == 3 ? -1024 : 1024;
    for (w = (u8 *)0x0603BEC0; w < (u8 *)0x0603BEC0 + 12 * 56; w += 56) {
        x = MEMS16(w + 12);
        if (MEM32(w + 4) && MEMS16(w + 10) == 34 && (MEMS16(w + 14) == 39 || MEMS16(w + 14) == 201) && (x < -512) == (d > 0))
            MEM16(w + 12) = x + d;
    }
}
#endif

/* export 3: an object put at (x, y, z), its move target dropped (0x80000000) and its velocity zeroed */
ORIG(0x0603EBAC) void x005_obj_set_pos(u8 *o, s32 x, s32 y, s32 z)
{
    MEM32(o + 12) = x;
    MEM32(o + 16) = y;
    MEM32(o + 20) = z;
    MEM32(o + 60) = 0x80000000;
    MEM32(o + 64) = 0x80000000;
    MEM32(o + 68) = 0x80000000;
    MEM32(o + 40) = 0;
    MEM32(o + 44) = 0;
    MEM32(o + 48) = 0;
}

/* export 4: an object's move to (x, y, z), without waiting: within 1.0 (16 units measured coarsely first, then
 * exactly) it is put there and the target dropped; else the target is set (for an eased move, +96 0, short of the
 * point by half the braking distance (+52)^2 / +56, or halved when nearer than that) and the axis it is passed on
 * (+94: 16 x, 18 z, 17 y in three dimensions) the one of the longest way */
ORIG(0x0603EBD0) void x005_obj_move_to(u8 *o, s32 x, s32 y, s32 z)
{
    s32 dx, dy, dz, d, b, k, ax, ay, az;
    if (FF_ON) {                                /* (there at once, still, as within 1.0 below) */
        MEM32(o + 12) = x;
        MEM32(o + 16) = y;
        MEM32(o + 20) = z;
        MEM32(o + 40) = 0;
        MEM32(o + 44) = 0;
        MEM32(o + 48) = 0;
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
        MEM32(o + 68) = 0x80000000;
        return;
    }
    dx = (s16)((x - MEMS32(o + 12)) / 0x10000);
    dy = (s16)((y - MEMS32(o + 16)) / 0x10000);
    dz = (s16)((z - MEMS32(o + 20)) / 0x10000);
    d = s1st_isqrt(dx * dx + dy * dy + dz * dz) << 16;
    if (d <= 0xFFFFF) {
        dx = x - MEMS32(o + 12);
        dy = y - MEMS32(o + 16);
        dz = z - MEMS32(o + 20);
        d = s1st_sqrtfx(s1st_mulfx(dx, dx) + s1st_mulfx(dy, dy) + s1st_mulfx(dz, dz));
    }
    if (d <= 0xFFFF) {
        MEM32(o + 12) = x;
        MEM32(o + 16) = y;
        MEM32(o + 20) = z;
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
        MEM32(o + 68) = 0x80000000;
        return;
    }
    if (!o[96]) {
        b = s1st_divfx(MEM32(o + 56), s1st_mulfx(MEM32(o + 52), MEM32(o + 52)));
        if (d > b)
            b = d - b / 2;
        else
            b = d / 2;
        k = s1st_divfx(d, b);
        x = MEMS32(o + 12) + s1st_mulfx(x - MEMS32(o + 12), k);
        y = MEMS32(o + 16) + s1st_mulfx(y - MEMS32(o + 16), k);
        z = MEMS32(o + 20) + s1st_mulfx(z - MEMS32(o + 20), k);
    }
    MEM32(o + 60) = x;
    MEM32(o + 64) = y;
    MEM32(o + 68) = z;
    ax = x - MEMS32(o + 12);
    ay = y - MEMS32(o + 16);
    az = z - MEMS32(o + 20);
    o[94] = 16;
    if ((ax < 0 ? -ax : ax) < (az < 0 ? -az : az)) {
        o[94] = 18;
        ax = az;
    }
    if (!o[93] && (ax < 0 ? -ax : ax) < (ay < 0 ? -ay : ay))
        o[94] = 17;
}

/* another object in use and solid (+97) that o's radius / 2 at point p meets (its own radius / 2): -1, else 0 */
ORIG(0x0603EDAC) s32 x005_obj_hit(u8 *o, u32 p)
{
    u8 *q = (u8 *)OBJECTS;
    s32 i;
    for (i = 0; i <= X005_OBJ_LAST; i++, q += 116)
        if (MEM32(q) && q[97] && q != o && s1st_0D04C((u32)(q + 12), MEMS32(q + 24) / 2, p, MEMS32(o + 24) / 2) >= 0)
            return -1;
    return 0;
}

/* script op 2: SETPOS x, y, z (export 3) */
ORIG(0x0603EE2C) void x005_op_setpos(void)
{
    s32 x, y, z;
    NEXT_ARG(x);
    NEXT_ARG(y);
    NEXT_ARG(z);
    x005_obj_set_pos((u8 *)MEM32(CUR_OBJ), x, y, z);
    CUR_PC_ADD(4);
}

/* script op 3: MOVETO x, y, z (export 4) */
ORIG(0x0603EE70) void x005_op_moveto(void)
{
    s32 x, y, z;
    NEXT_ARG(x);
    NEXT_ARG(y);
    NEXT_ARG(z);
    x005_obj_move_to((u8 *)MEM32(CUR_OBJ), x, y, z);
    CUR_PC_ADD(4);
}

/* script op 4: MOVEBY dx, dy, dz */
ORIG(0x0603EEB4) void x005_op_moveby(void)
{
    s32 x, y, z;
    u8 *o;
    NEXT_ARG(x);
    NEXT_ARG(y);
    NEXT_ARG(z);
    o = (u8 *)MEM32(CUR_OBJ);
    x005_obj_move_to(o, MEMS32(o + 12) + x, MEMS32(o + 16) + y, MEMS32(o + 20) + z);
    CUR_PC_ADD(4);
}

/* script op 5: MOVELOCAL dx, dy, dz: the move turned with the object's facing (0x4000 - +8) */
ORIG(0x0603EF04) void x005_op_movelocal(void)
{
    s32 x, y, z, v[3];
    u8 *o;
    NEXT_ARG(x);
    NEXT_ARG(y);
    NEXT_ARG(z);
    s1st_15676();
    o = (u8 *)MEM32(CUR_OBJ);
    s1st_055BC(MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
    s1st_09ADC((s16)(0x4000 - MEMS16(MEM32(CUR_OBJ) + 8)));
    s1st_09BCC(x, y, z, v);
    s1st_15650();
    x005_obj_move_to((u8 *)MEM32(CUR_OBJ), v[0], v[1], v[2]);
    CUR_PC_ADD(4);
}

/* script op 6: MOVEFWD dangle, dist: dist ahead at the facing + dangle */
ORIG(0x0603EFA8) void x005_op_movefwd(void)
{
    s32 a, d, v[3];
    u8 *o;
    NEXT_ARG(a);
    NEXT_ARG(d);
    s1st_15676();
    s1st_09ADC((s16)(MEMS16(MEM32(CUR_OBJ) + 8) + a));
    s1st_09BCC(0, 0, d, v);
    s1st_15650();
    o = (u8 *)MEM32(CUR_OBJ);
    x005_obj_move_to(o, MEMS32(o + 12) + v[0], MEMS32(o + 16) + v[1], MEMS32(o + 20) + v[2]);
    CUR_PC_ADD(3);
}

/* script op 7: MOVEDIR angle, dist: dist the way of angle (the current matrix reset to the identity, not pushed) */
ORIG(0x0603F038) void x005_op_movedir(void)
{
    s32 a, d, v[3];
    u8 *o;
    NEXT_ARG(a);
    NEXT_ARG(d);
    s1st_1568A(0);
    s1st_09ADC((s16)-a);
    s1st_09BCC(d, 0, 0, v);
    o = (u8 *)MEM32(CUR_OBJ);
    x005_obj_move_to(o, MEMS32(o + 12) + v[0], MEMS32(o + 16) + v[1], MEMS32(o + 20) + v[2]);
    CUR_PC_ADD(3);
}

/* the running object's pc moved on 3 words; no op table entry names it */
ORIG(0x0603F0B8) void x005_skip3(void)
{
    CUR_PC_ADD(3);
}

/* script op 11: FOLLOW: the object (the camera's rig) after its +108's place (x, z kept within the camera bounds,
 * y its ground +80): no target, +93 0; x and z the whole way within 0x4000, else at most its speed (+52) a frame;
 * y the whole way within 0.5, else a quarter of it */
ORIG(0x0603F0CC) void x005_op_follow(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ), *p = (u8 *)MEM32(o + 108);
    s32 xmin = CAMERA_BOUNDS[0], zmin = CAMERA_BOUNDS[1], xmax = CAMERA_BOUNDS[2], zmax = CAMERA_BOUNDS[3];
    s32 tx, ty, tz, dx, dy, dz, d, s;
    if (p && MEM32(p)) {
        tx = MEM32(p + 12);
        ty = MEM32(p + 80);
        tz = MEM32(p + 20);
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
        MEM32(o + 68) = 0x80000000;
        o[93] = 0;
        if (tx < xmin)
            tx = xmin;
        if (tz < zmin)
            tz = zmin;
        if (tx > xmax)
            tx = xmax;
        if (tz > zmax)
            tz = zmax;
        o = (u8 *)MEM32(CUR_OBJ);
        dx = WHOLE(tx - MEMS32(o + 12));
        dz = WHOLE(tz - MEMS32(o + 20));
        d = s1st_isqrt(dx * dx + dz * dz) << 16;
        o = (u8 *)MEM32(CUR_OBJ);
        dx = tx - MEMS32(o + 12);
        dy = ty - MEMS32(o + 16);
        dz = tz - MEMS32(o + 20);
        if (d <= 0x3FFFFF)
            d = s1st_sqrtfx(s1st_mulfx(dx, dx) + s1st_mulfx(dz, dz));
        if (d <= 0x3FFF) {
            o = (u8 *)MEM32(CUR_OBJ);
            MEM32(o + 12) = tx;
            MEM32(o + 20) = tz;
        } else {
            o = (u8 *)MEM32(CUR_OBJ);
            s = MEM32(o + 52);
            if (d > s) {
                dx = s1st_mulfx(s1st_divfx(d, dx), s);
                s = MEM32(MEM32(CUR_OBJ) + 52);
                dz = s1st_mulfx(s1st_divfx(d, dz), s);
                o = (u8 *)MEM32(CUR_OBJ);
            }
            MEM32(o + 12) = MEM32(o + 12) + dx;
            MEM32(o + 20) = MEM32(o + 20) + dz;
        }
        if ((dy < 0 ? -dy : dy) > 0x8000)
            dy /= 4;
        o = (u8 *)MEM32(CUR_OBJ);
        MEM32(o + 16) = MEM32(o + 16) + dy;
    }
    CUR_PC_ADD(1);
}

/* script op 10: KEEP_DIST: toward +108 by the two objects' size (radius x scale each, +24 x +28) when farther than
 * that, else the script stops for this frame */
ORIG(0x0603F284) void x005_op_keep_dist(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ), *p = (u8 *)MEM32(o + 108);
    s32 dx, dy, dz, d, r;
    dx = MEMS32(p + 12) - MEMS32(o + 12);
    dy = MEMS32(p + 16) - MEMS32(o + 16);
    dz = MEMS32(p + 20) - MEMS32(o + 20);
    d = s1st_isqrt((s16)((u32)dx >> 16) * (s16)((u32)dx >> 16) + (s16)((u32)dz >> 16) * (s16)((u32)dz >> 16)
                   + (s16)((u32)dy >> 16) * (s16)((u32)dy >> 16));
    o = (u8 *)MEM32(CUR_OBJ);
    r = (s16)((MEM32(o + 28) * MEM32(o + 24) + MEM32(p + 28) * MEM32(p + 24)) >> 16);
    if (r >= d) {
        MEM16(VM_RUN) = 0;
        return;
    }
    dx = s1st_div(r * dx, d);
    dy = s1st_div(r * dy, d);
    dz = s1st_div(r * dz, d);
    x005_obj_move_to(o, MEMS32(o + 12) + dx, MEMS32(o + 16) + dy, MEMS32(o + 20) + dz);
    CUR_PC_ADD(1);
}

/* script op 8: WANDER base, range, radius: a step (base + a random part of range) at the facing turned by a random
 * quarter at most, up to 7 tries: one that meets no solid object (0x0603EDAC) nor wall (X008 export 14) and stays
 * within radius of home (+104, +106) is walked (export 4); outside the radius the object first faces home and takes
 * the first free step; none (or flag 0x103 set): it turns about (when inside) and waits a frame. pc + 4 */
ORIG(0x0603F358) void x005_op_wander(void)
{
    s32 base, range, rad, tries = 0, out = 0, dx, dz, h, a, b, p[3];
    u8 *o;
    NEXT_ARG(base);
    NEXT_ARG(range);
    NEXT_ARG(rad);
    rad = WHOLE(rad);
    if (x002_flag(0x103))
        goto fail;
    o = (u8 *)MEM32(CUR_OBJ);
    dx = WHOLE(MEMS32(o + 12)) - MEMS16(o + 104);
    dz = WHOLE(MEMS32(o + 20)) - MEMS16(o + 106);
    if ((u32)s1st_isqrt(dx * dx + dz * dz) > (u32)rad) {
        out = 1;
        MEM16(o + 8) = s1st_atan(dz, dx) + 0x8000;
    }
    for (;;) {
        if (++tries > 7)
            goto fail;
        s1st_15676();
        o = (u8 *)MEM32(CUR_OBJ);
        s1st_055BC(MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
        a = s1st_rand16();
        b = s1st_rand16();
        h = MEMS16(MEM32(CUR_OBJ) + 8) + a / 4 - b / 4;
        s1st_09ADC((s16)h);
        s1st_09BCC(0, 0, base + s1st_mulfx(s1st_rand16(), range), p);
        s1st_15650();
        if (x005_obj_hit((u8 *)MEM32(CUR_OBJ), (u32)p))
            continue;
        if (x008_wall_hit((u8 *)MEM32(CUR_OBJ), p))
            continue;
        if (!out) {
            o = (u8 *)MEM32(CUR_OBJ);
            dx = WHOLE(p[0]) - MEMS16(o + 104);
            dz = WHOLE(p[2]) - MEMS16(o + 106);
            if ((u32)s1st_isqrt(dx * dx + dz * dz) > (u32)rad)
                continue;
        }
        x005_obj_move_to((u8 *)MEM32(CUR_OBJ), p[0], p[1], p[2]);
        CUR_PC_ADD(4);
        return;
    }
fail:
    o = (u8 *)MEM32(CUR_OBJ);
    if (!out)
        MEM16(o + 8) = MEM16(o + 8) + 0x8000;
    o = (u8 *)MEM32(CUR_OBJ);
    MEM16(o + 102) = 1;
    MEM16(VM_RUN) = 0;
    CUR_PC_ADD(4);
}

/* script op 9: WANDER2 base, range, radius: as op 8 without the flag, the walls and the way home */
ORIG(0x0603F590) void x005_op_wander2(void)
{
    s32 base, range, rad, tries = 0, dx, dz, h, a, b, p[3];
    u8 *o;
    NEXT_ARG(base);
    NEXT_ARG(range);
    NEXT_ARG(rad);
    rad = WHOLE(rad);
    for (;;) {
        if (++tries > 7)
            break;
        s1st_15676();
        o = (u8 *)MEM32(CUR_OBJ);
        s1st_055BC(MEM32(o + 12), MEM32(o + 16), MEM32(o + 20));
        a = s1st_rand16();
        b = s1st_rand16();
        h = MEMS16(MEM32(CUR_OBJ) + 8) + a / 4 - b / 4;
        s1st_09ADC((s16)h);
        s1st_09BCC(0, 0, base + s1st_mulfx(s1st_rand16(), range), p);
        s1st_15650();
        if (x005_obj_hit((u8 *)MEM32(CUR_OBJ), (u32)p))
            continue;
        o = (u8 *)MEM32(CUR_OBJ);
        dx = WHOLE(p[0]) - MEMS16(o + 104);
        dz = WHOLE(p[2]) - MEMS16(o + 106);
        if ((u32)s1st_isqrt(dx * dx + dz * dz) > (u32)rad)
            continue;
        x005_obj_move_to((u8 *)MEM32(CUR_OBJ), p[0], p[1], p[2]);
        CUR_PC_ADD(4);
        return;
    }
    o = (u8 *)MEM32(CUR_OBJ);
    MEM16(o + 8) = MEM16(o + 8) + 0x8000;
    MEM16(o + 102) = 1;
    MEM16(VM_RUN) = 0;
    CUR_PC_ADD(4);
}

/* script op 0: WAIT n: the object's wait (+102) n - 1 frames, pc + 2, the script stops for this frame */
ORIG(0x0603F720) void x005_op_wait(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    MEM16(o + 102) = CUR_ARG0 - 1;
    MEM16(o + 4) = MEM16(o + 4) + 2;
    MEM16(VM_RUN) = 0;
}

/* script op 1: WAIT_MOVE: on once the object has arrived, else the script stops here for this frame */
ORIG(0x0603F750) void x005_op_wait_move(void)
{
    if (x005_obj_arrived((u8 *)MEM32(CUR_OBJ)))
        CUR_PC_ADD(1);
    else
        MEM16(VM_RUN) = 0;
}

/* script op 34: CALL f: f(object); nonzero: the script stops here (f runs again next frame); 0: on (pc + 2) unless
 * f moved the pc */
ORIG(0x0603F784) void x005_op_call(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    s32 pc = MEMS16(o + 4);
    if (((s32 (*)(u8 *))CUR_ARG0)(o)) {
        MEM16(VM_RUN) = 0;
        return;
    }
    o = (u8 *)MEM32(CUR_OBJ);
    if (MEMS16(o + 4) == pc)
        MEM16(o + 4) = pc + 2;
}

/* script op 17: TESTFLAG f: the condition (+95) is event flag f */
ORIG(0x0603F7D4) void x005_op_testflag(void)
{
    ((u8 *)MEM32(CUR_OBJ))[95] = x002_flag(CUR_ARG0);
    CUR_PC_ADD(2);
}

/* script op 18: TESTSET f: the condition is flag f, then f set */
ORIG(0x0603F804) void x005_op_testset(void)
{
    ((u8 *)MEM32(CUR_OBJ))[95] = x002_flag(CUR_ARG0);
    x002_flag_set(CUR_ARG0);
    CUR_PC_ADD(2);
}

/* script op 19: TESTCLEAR f: the condition is flag f, then f cleared */
ORIG(0x0603F848) void x005_op_testclear(void)
{
    ((u8 *)MEM32(CUR_OBJ))[95] = x002_flag(CUR_ARG0);
    x002_flag_clear(CUR_ARG0);
    CUR_PC_ADD(2);
}

/* script op 20: TESTTOGGLE f: the condition is flag f, then f toggled */
ORIG(0x0603F88C) void x005_op_testtoggle(void)
{
    ((u8 *)MEM32(CUR_OBJ))[95] = x002_flag(CUR_ARG0);
    if (x002_flag(CUR_ARG0) == 1)
        x002_flag_clear(CUR_ARG0);
    else
        x002_flag_set(CUR_ARG0);
    CUR_PC_ADD(2);
}

/* script op 28: ANIM n (its low byte; export 6) */
ORIG(0x0603F8E8) void x005_op_anim(void)
{
    x005_obj_set_anim((u8 *)MEM32(CUR_OBJ), (u8)CUR_ARG0);
    CUR_PC_ADD(2);
}

/* script op 27: FREE: the object freed (export 12) and the script stopped */
ORIG(0x0603F918) void x005_op_free(void)
{
    x005_obj_free((u8 *)MEM32(CUR_OBJ));
    MEM16(VM_RUN) = 0;
}

/* script op 29: one argument skipped */
ORIG(0x0603F93C) void x005_op_skip2(void)
{
    CUR_PC_ADD(2);
}

/* script op 30: SOUND n */
ORIG(0x0603F950) void x005_op_sound(void)
{
    s1st_sound(CUR_ARG0);
    CUR_PC_ADD(2);
}

/* a jump's target (the running op's argument word): its wait (+102) cleared; a word with bit 31 set is a label,
 * found among the script's first 1,024 words as the word with bit 30 clear: the argument is then patched to the
 * index after it (0 when none is found); the target's low 16 bits */
ORIG(0x0603F97C) s32 x005_jump_target(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    u32 *s;
    s32 i;
    MEM16(o + 102) = 0;
    if (CUR_ARG0 & 0x80000000) {
        s = (u32 *)MEM32(o);
        for (i = 0; i <= 0x3FF; i++)
            if (*s++ == (CUR_ARG0 & 0xBFFFFFFF)) {
                CUR_ARG0 = i + 1;
                return (u16)CUR_ARG0;
            }
        CUR_ARG0 = 0;
    }
    return (u16)CUR_ARG0;
}

/* script op 12: LOOP n, target: n 0xFFFF for ever; else the loop count (+100) up: below n to target, else 0 and on */
ORIG(0x0603F9E4) void x005_op_loop(void)
{
    s32 n, c;
    u8 *o;
    NEXT_ARG(n);
    n = (u16)n;
    if (n == 0xFFFF) {
        c = x005_jump_target();
        MEM16(MEM32(CUR_OBJ) + 4) = c;
        return;
    }
    n = (s16)n;
    o = (u8 *)MEM32(CUR_OBJ);
    c = MEM16(o + 100) + 1;
    MEM16(o + 100) = c;
    if ((s16)c >= n) {
        MEM16(o + 100) = 0;
        MEM16(o + 4) = MEM16(o + 4) + 3;
    } else {
        c = x005_jump_target();
        MEM16(MEM32(CUR_OBJ) + 4) = c;
    }
}

/* script op 13: GOTO target */
ORIG(0x0603FA54) void x005_op_goto(void)
{
    s32 t = x005_jump_target();
    MEM16(MEM32(CUR_OBJ) + 4) = t;
}

/* script op 14: IF target: there when the condition (+95) is set, else on */
ORIG(0x0603FA74) void x005_op_if(void)
{
    s32 t;
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if (o[95]) {
        t = x005_jump_target();
        MEM16(MEM32(CUR_OBJ) + 4) = t;
    } else
        MEM16(o + 4) = MEM16(o + 4) + 2;
}

/* script op 15: IFNOT target */
ORIG(0x0603FAAC) void x005_op_ifnot(void)
{
    s32 t;
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if (!o[95]) {
        t = x005_jump_target();
        MEM16(MEM32(CUR_OBJ) + 4) = t;
    } else
        MEM16(o + 4) = MEM16(o + 4) + 2;
}

/* script op 16 (and 32-46): END: the script 0x06041730 (END itself) from its start, the script stopped */
ORIG(0x0603FAE4) void x005_op_end(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    MEM32(o) = 0x06041730;
    MEM16(o + 4) = 0;
    MEM16(VM_RUN) = 0;
}

/* export 26: the action buttons (GS +0x108 the menu, +0x104 A, +0x110 the options) pressed this frame: region word
 * 2, 3 or 4 set (X002's 0x0602A06C) and 1; none: 0 */
ORIG(0x0603FB04) s32 x005_input_poll_action(void)
{
    u8 *gs = (u8 *)MEM32(0x0602A054);
    u16 pad = MEM16(PAD_PRESSED);
    if ((u16)(MEM16(gs + 0x108) & pad)) {
        ((u32 *)MEM32(REGIONS_PTR))[2] = 1;
        return 1;
    }
    if ((u16)(MEM16(gs + 0x104) & pad)) {
        ((u32 *)MEM32(REGIONS_PTR))[3] = 1;
        return 1;
    }
    if ((u16)(MEM16(gs + 0x110) & pad)) {
        ((u32 *)MEM32(REGIONS_PTR))[4] = 1;
        return 1;
    }
    return 0;
}

/* script op 24: walking by the pad (speeds 8.0 and 3.0): the analog pad beyond 16 of centre (the speed scaled by its
 * reach / 128) or the D-pad's direction, turned with the camera's heading, a step of 16.0 ahead walked (animation
 * 2); no direction: animation 1 and no target (a turn toward it for flag bits 0-1, which nothing sets). Then the
 * action buttons (export 26); pc + 1 */
ORIG(0x0603FB6C) void x005_op_walk(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    s32 px, py, pz, ax, az, h, d, flags = 0, p[3];
    MEM32(o + 52) = 0x80000;
    px = MEM32(o + 12);
    MEM32(o + 56) = 0x30000;
    py = MEM32(o + 16);
    pz = MEM32(o + 20);
    if (MEM8(ANALOG_ON)) {
        ax = MEM8(ANALOG_X) - 128;
        az = MEM8(ANALOG_Z) - 128;
        if ((ax < 0 ? -ax : ax) > 16 || (az < 0 ? -az : az) > 16) {
            h = (s16)s1st_atan(az, -ax);
            d = s1st_isqrt(ax * ax + az * az);
            o = (u8 *)MEM32(CUR_OBJ);
            MEM32(o + 52) = (MEM32(o + 52) * d) >> 7;
            goto turned;
        }
    }
    h = (s16)DIRS[((u32)MEMS16(PAD_HELD) >> 10 & 0x3C) / 4];
    if (h == -1) {
        flags |= 4;
        goto check;
    }
turned:
    h = (s16)(h + s1st_atan(MEM32(CAMERA_AT + 8) - MEM32(CAMERA_POS + 8), MEM32(CAMERA_AT) - MEM32(CAMERA_POS)));
    s1st_15676();
    s1st_055BC(px, py, pz);
    s1st_09ADC(h);
    s1st_09BCC(0, 0, -0x100000, p);
    s1st_15650();
check:
    if (flags) {
        x005_obj_set_anim((u8 *)MEM32(CUR_OBJ), 1);
        o = (u8 *)MEM32(CUR_OBJ);
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
        MEM32(o + 68) = 0x80000000;
        if (flags & 3) {
            d = (u16)((u16)(h + 0x8000) - MEM16(o + 8));
            if (d > 0x1000)
                d = 0x1000;
            if (d < -0x1000)
                d = -0x1000;
            MEM16(o + 8) = d + MEMS16(o + 8);
        }
    } else {
        x005_obj_set_anim((u8 *)MEM32(CUR_OBJ), 2);
        x005_obj_move_to((u8 *)MEM32(CUR_OBJ), p[0], p[1], p[2]);
    }
    x005_input_poll_action();
    CUR_PC_ADD(1);
}

/* script op 25: a cursor among the units (speeds 16.0 and 6.0, +96 1): the unit (X007 / X008 export 1, 0-191)
 * nearest its next place within 48; by the pad (analog: speed its reach x 0x2000) a step of 20.0 the camera's way,
 * kept within the player bounds (export 15); no direction: onto that unit (velocity zeroed), or no target. Then the
 * action buttons (export 26); the condition +95 set when no unit is near; pc + 1 */
ORIG(0x0603FD40) void x005_op_cursor(void)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ), *u, *best = 0;
    s32 px, py, pz, i, dx, dz, d, bd = 48, ax, az, h, x, z, p[3];
    px = MEM32(o + 12);
    py = MEM32(o + 16);
    MEM32(o + 52) = 0x100000;
    MEM32(o + 56) = 0x60000;
    pz = MEM32(o + 20);
    for (i = 0; i <= 0xBF; i++) {
        u = x00x_unit_obj(i);
        if (!u)
            continue;
        o = (u8 *)MEM32(CUR_OBJ);
        dx = WHOLE(px + MEMS32(o + 40) - MEMS32(u + 12));
        dz = WHOLE(pz + MEMS32(o + 48) - MEMS32(u + 20));
        d = s1st_isqrt(dx * dx + dz * dz);
        if (d < bd) {
            bd = d;
            best = u;
        }
    }
    h = -1;
    if (MEM8(ANALOG_ON)) {
        ax = MEM8(ANALOG_X) - 128;
        az = MEM8(ANALOG_Z) - 128;
        if ((ax < 0 ? -ax : ax) > 16 || (az < 0 ? -az : az) > 16) {
            h = (s16)s1st_atan(az, -ax);
            d = s1st_isqrt(ax * ax + az * az);
            MEM32(MEM32(CUR_OBJ) + 52) = d * 0x2000;
        }
    }
    if (h == -1)
        h = (s16)DIRS[((u32)MEMS16(PAD_HELD) >> 10 & 0x3C) / 4];
    o = (u8 *)MEM32(CUR_OBJ);
    o[96] = 1;
    if (h == -1) {
        if (bd && best) {
            o = (u8 *)MEM32(CUR_OBJ);
            MEM32(o + 40) = 0;
            MEM32(o + 44) = 0;
            MEM32(o + 48) = 0;
            x005_obj_move_to(o, MEM32(best + 12), MEM32(best + 16), MEM32(best + 20));
        } else {
            o = (u8 *)MEM32(CUR_OBJ);
            MEM32(o + 60) = 0x80000000;
            MEM32(o + 64) = 0x80000000;
            MEM32(o + 68) = 0x80000000;
        }
    } else {
        h = (s16)(h + s1st_atan(MEM32(CAMERA_AT + 8) - MEM32(CAMERA_POS + 8), MEM32(CAMERA_AT) - MEM32(CAMERA_POS)));
        s1st_15676();
        s1st_055BC(px, py, pz);
        s1st_09ADC(h);
        s1st_09BCC(0, 0, -0x140000, p);
        s1st_15650();
        x = p[0];
        z = p[2];
        if (x < PLAYER_BOUNDS[0])
            x = PLAYER_BOUNDS[0];
        if (x > PLAYER_BOUNDS[2])
            x = PLAYER_BOUNDS[2];
        if (z < PLAYER_BOUNDS[1])
            z = PLAYER_BOUNDS[1];
        if (z > PLAYER_BOUNDS[3])
            z = PLAYER_BOUNDS[3];
        x005_obj_move_to((u8 *)MEM32(CUR_OBJ), x, p[1], z);
    }
    x005_input_poll_action();
    ((u8 *)MEM32(CUR_OBJ))[95] = best ? 0 : 1;
    CUR_PC_ADD(1);
}

/* script op 26: the action buttons (export 26), pc + 1 */
ORIG(0x0603FFA8) void x005_op_buttons(void)
{
    x005_input_poll_action();
    CUR_PC_ADD(1);
}

/* field accessor 0 (ops 21-23 through 0x06041780): the running object's +0 (32-bit; adding n adds n words):
 * mode 0 set, 1 add, else the condition (+95) is the equality */
ORIG(0x0603FFCC) void x005_field_0(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o) = v;
    else if ((s16)mode == 1)
        MEM32(o) = MEM32(o) + v * 4;
    else
        o[95] = MEM32(o) == (u32)v;
}

/* field accessor 1 (ops 21-23 through 0x06041780): the running object's +4 (16-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040008) void x005_field_4(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM16(o + 4) = v;
    else if ((s16)mode == 1)
        MEM16(o + 4) = MEM16(o + 4) + v;
    else
        o[95] = MEMS16(o + 4) == (s16)v;
}

/* field accessor 2 (ops 21-23 through 0x06041780): the running object's +6 (16-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040048) void x005_field_6(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM16(o + 6) = v;
    else if ((s16)mode == 1)
        MEM16(o + 6) = MEM16(o + 6) + v;
    else
        o[95] = MEMS16(o + 6) == (s16)v;
}

/* field accessor 3 (ops 21-23 through 0x06041780): the running object's +8 (16-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040088) void x005_field_8(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM16(o + 8) = v;
    else if ((s16)mode == 1)
        MEM16(o + 8) = MEM16(o + 8) + v;
    else
        o[95] = MEMS16(o + 8) == (s16)v;
}

/* field accessor 4 (ops 21-23 through 0x06041780): the running object's +10 (16-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060400C8) void x005_field_10(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM16(o + 10) = v;
    else if ((s16)mode == 1)
        MEM16(o + 10) = MEM16(o + 10) + v;
    else
        o[95] = MEMS16(o + 10) == (s16)v;
}

/* field accessor 5 (ops 21-23 through 0x06041780): the running object's +12 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040108) void x005_field_12(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 12) = v;
    else if ((s16)mode == 1)
        MEM32(o + 12) = MEM32(o + 12) + v;
    else
        o[95] = MEM32(o + 12) == (u32)v;
}

/* field accessor 6 (ops 21-23 through 0x06041780): the running object's +16 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040140) void x005_field_16(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 16) = v;
    else if ((s16)mode == 1)
        MEM32(o + 16) = MEM32(o + 16) + v;
    else
        o[95] = MEM32(o + 16) == (u32)v;
}

/* field accessor 7 (ops 21-23 through 0x06041780): the running object's +20 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040178) void x005_field_20(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 20) = v;
    else if ((s16)mode == 1)
        MEM32(o + 20) = MEM32(o + 20) + v;
    else
        o[95] = MEM32(o + 20) == (u32)v;
}

/* field accessor 8 (ops 21-23 through 0x06041780): the running object's +24 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060401B0) void x005_field_24(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 24) = v;
    else if ((s16)mode == 1)
        MEM32(o + 24) = MEM32(o + 24) + v;
    else
        o[95] = MEM32(o + 24) == (u32)v;
}

/* field accessor 9 (ops 21-23 through 0x06041780): the running object's +28 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060401E8) void x005_field_28(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 28) = v;
    else if ((s16)mode == 1)
        MEM32(o + 28) = MEM32(o + 28) + v;
    else
        o[95] = MEM32(o + 28) == (u32)v;
}

/* field accessor 10 (ops 21-23 through 0x06041780): the running object's +32 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040220) void x005_field_32(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 32) = v;
    else if ((s16)mode == 1)
        MEM32(o + 32) = MEM32(o + 32) + v;
    else
        o[95] = MEM32(o + 32) == (u32)v;
}

/* field accessor 11 (ops 21-23 through 0x06041780): the running object's +36 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040258) void x005_field_36(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 36) = v;
    else if ((s16)mode == 1)
        MEM32(o + 36) = MEM32(o + 36) + v;
    else
        o[95] = MEM32(o + 36) == (u32)v;
}

/* field accessor 12 (ops 21-23 through 0x06041780): the running object's +40 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040290) void x005_field_40(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 40) = v;
    else if ((s16)mode == 1)
        MEM32(o + 40) = MEM32(o + 40) + v;
    else
        o[95] = MEM32(o + 40) == (u32)v;
}

/* field accessor 13 (ops 21-23 through 0x06041780): the running object's +44 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060402C8) void x005_field_44(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 44) = v;
    else if ((s16)mode == 1)
        MEM32(o + 44) = MEM32(o + 44) + v;
    else
        o[95] = MEM32(o + 44) == (u32)v;
}

/* field accessor 14 (ops 21-23 through 0x06041780): the running object's +48 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040300) void x005_field_48(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 48) = v;
    else if ((s16)mode == 1)
        MEM32(o + 48) = MEM32(o + 48) + v;
    else
        o[95] = MEM32(o + 48) == (u32)v;
}

/* field accessor 15 (ops 21-23 through 0x06041780): the running object's +52 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040338) void x005_field_52(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 52) = v;
    else if ((s16)mode == 1)
        MEM32(o + 52) = MEM32(o + 52) + v;
    else
        o[95] = MEM32(o + 52) == (u32)v;
}

/* field accessor 16 (ops 21-23 through 0x06041780): the running object's +56 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040370) void x005_field_56(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 56) = v;
    else if ((s16)mode == 1)
        MEM32(o + 56) = MEM32(o + 56) + v;
    else
        o[95] = MEM32(o + 56) == (u32)v;
}

/* field accessor 17 (ops 21-23 through 0x06041780): the running object's +60 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060403A8) void x005_field_60(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 60) = v;
    else if ((s16)mode == 1)
        MEM32(o + 60) = MEM32(o + 60) + v;
    else
        o[95] = MEM32(o + 60) == (u32)v;
}

/* field accessor 18 (ops 21-23 through 0x06041780): the running object's +64 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060403E0) void x005_field_64(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 64) = v;
    else if ((s16)mode == 1)
        MEM32(o + 64) = MEM32(o + 64) + v;
    else
        o[95] = MEM32(o + 64) == (u32)v;
}

/* field accessor 19 (ops 21-23 through 0x06041780): the running object's +68 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x0604041C) void x005_field_68(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 68) = v;
    else if ((s16)mode == 1)
        MEM32(o + 68) = MEM32(o + 68) + v;
    else
        o[95] = MEM32(o + 68) == (u32)v;
}

/* field accessor 20 (ops 21-23 through 0x06041780): the running object's +72 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040458) void x005_field_72(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 72) = v;
    else if ((s16)mode == 1)
        MEM32(o + 72) = MEM32(o + 72) + v;
    else
        o[95] = MEM32(o + 72) == (u32)v;
}

/* field accessor 21 (ops 21-23 through 0x06041780): the running object's +76 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040494) void x005_field_76(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 76) = v;
    else if ((s16)mode == 1)
        MEM32(o + 76) = MEM32(o + 76) + v;
    else
        o[95] = MEM32(o + 76) == (u32)v;
}

/* field accessor 22 (ops 21-23 through 0x06041780): the running object's +80 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060404D0) void x005_field_80(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 80) = v;
    else if ((s16)mode == 1)
        MEM32(o + 80) = MEM32(o + 80) + v;
    else
        o[95] = MEM32(o + 80) == (u32)v;
}

/* field accessor 23 (ops 21-23 through 0x06041780): the running object's +84 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x0604050C) void x005_field_84(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 84) = v;
    else if ((s16)mode == 1)
        MEM32(o + 84) = MEM32(o + 84) + v;
    else
        o[95] = MEM32(o + 84) == (u32)v;
}

/* field accessor 24 (ops 21-23 through 0x06041780): the running object's +88 (32-bit; adding n adds n words):
 * mode 0 set, 1 add, else the condition (+95) is the equality */
ORIG(0x06040548) void x005_field_88(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 88) = v;
    else if ((s16)mode == 1)
        MEM32(o + 88) = MEM32(o + 88) + v * 4;
    else
        o[95] = MEM32(o + 88) == (u32)v;
}

/* field accessor 25 (ops 21-23 through 0x06041780): the running object's +92 (byte): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040588) void x005_field_92(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM8(o + 92) = v;
    else if ((s16)mode == 1)
        MEM8(o + 92) = MEM8(o + 92) + v;
    else
        o[95] = MEM8(o + 92) == (u8)v;
}

/* field accessor 26 (ops 21-23 through 0x06041780): the running object's +93 (byte): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060405C8) void x005_field_93(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM8(o + 93) = v;
    else if ((s16)mode == 1)
        MEM8(o + 93) = MEM8(o + 93) + v;
    else
        o[95] = MEM8(o + 93) == (u8)v;
}

/* field accessor 27 (ops 21-23 through 0x06041780): the running object's +94 (byte): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040608) void x005_field_94(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM8(o + 94) = v;
    else if ((s16)mode == 1)
        MEM8(o + 94) = MEM8(o + 94) + v;
    else
        o[95] = MEM8(o + 94) == (u8)v;
}

/* field accessor 28 (ops 21-23 through 0x06041780): the running object's +95 (byte): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040648) void x005_field_95(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM8(o + 95) = v;
    else if ((s16)mode == 1)
        MEM8(o + 95) = MEM8(o + 95) + v;
    else
        o[95] = MEM8(o + 95) == (u8)v;
}

/* field accessor 29 (ops 21-23 through 0x06041780): the running object's +96 (byte): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040684) void x005_field_96(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM8(o + 96) = v;
    else if ((s16)mode == 1)
        MEM8(o + 96) = MEM8(o + 96) + v;
    else
        o[95] = MEM8(o + 96) == (u8)v;
}

/* field accessor 30 (ops 21-23 through 0x06041780): the running object's +97 (byte): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060406C4) void x005_field_97(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM8(o + 97) = v;
    else if ((s16)mode == 1)
        MEM8(o + 97) = MEM8(o + 97) + v;
    else
        o[95] = MEM8(o + 97) == (u8)v;
}

/* field accessor 31 (ops 21-23 through 0x06041780): the running object's +98 (byte): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040704) void x005_field_98(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM8(o + 98) = v;
    else if ((s16)mode == 1)
        MEM8(o + 98) = MEM8(o + 98) + v;
    else
        o[95] = MEM8(o + 98) == (u8)v;
}

/* field accessor 32 (ops 21-23 through 0x06041780): the running object's +99 (byte): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040744) void x005_field_99(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM8(o + 99) = v;
    else if ((s16)mode == 1)
        MEM8(o + 99) = MEM8(o + 99) + v;
    else
        o[95] = MEM8(o + 99) == (u8)v;
}

/* field accessor 33 (ops 21-23 through 0x06041780): the running object's +100 (16-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040784) void x005_field_100(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM16(o + 100) = v;
    else if ((s16)mode == 1)
        MEM16(o + 100) = MEM16(o + 100) + v;
    else
        o[95] = MEMS16(o + 100) == (s16)v;
}

/* field accessor 34 (ops 21-23 through 0x06041780): the running object's +102 (16-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060407C4) void x005_field_102(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM16(o + 102) = v;
    else if ((s16)mode == 1)
        MEM16(o + 102) = MEM16(o + 102) + v;
    else
        o[95] = MEMS16(o + 102) == (s16)v;
}

/* field accessor 35 (ops 21-23 through 0x06041780): the running object's +104 (16-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040804) void x005_field_104(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM16(o + 104) = v;
    else if ((s16)mode == 1)
        MEM16(o + 104) = MEM16(o + 104) + v;
    else
        o[95] = MEMS16(o + 104) == (s16)v;
}

/* field accessor 36 (ops 21-23 through 0x06041780): the running object's +106 (16-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040844) void x005_field_106(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM16(o + 106) = v;
    else if ((s16)mode == 1)
        MEM16(o + 106) = MEM16(o + 106) + v;
    else
        o[95] = MEMS16(o + 106) == (s16)v;
}

/* field accessor 37 (ops 21-23 through 0x06041780): the running object's +108 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x06040884) void x005_field_108(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 108) = v;
    else if ((s16)mode == 1)
        MEM32(o + 108) = MEM32(o + 108) + v;
    else
        o[95] = MEM32(o + 108) == (u32)v;
}

/* field accessor 38 (ops 21-23 through 0x06041780): the running object's +112 (32-bit): mode 0 set, 1 add, else the
 * condition (+95) is the equality */
ORIG(0x060408C0) void x005_field_112(s32 mode, s32 v)
{
    u8 *o = (u8 *)MEM32(CUR_OBJ);
    if ((s16)mode == 0)
        MEM32(o + 112) = v;
    else if ((s16)mode == 1)
        MEM32(o + 112) = MEM32(o + 112) + v;
    else
        o[95] = MEM32(o + 112) == (u32)v;
}

/* script op 21: FIELDSET k, v: accessor k (0x06041780) with mode 0 and v, when there is one; pc + 3 */
ORIG(0x060408FC) void x005_op_fieldset(void)
{
    u32 *a = (u32 *)MEM32(CUR_ARGS), f = ACCESSORS[a[0]];
    if (f)
        ((void (*)(s32, s32))f)(0, a[1]);
    CUR_PC_ADD(3);
}

/* script op 22: FIELDADD k, v: accessor k (0x06041780) with mode 1 and v, when there is one; pc + 3 */
ORIG(0x06040934) void x005_op_fieldadd(void)
{
    u32 *a = (u32 *)MEM32(CUR_ARGS), f = ACCESSORS[a[0]];
    if (f)
        ((void (*)(s32, s32))f)(1, a[1]);
    CUR_PC_ADD(3);
}

/* script op 23: FIELDTEST k, v: accessor k (0x06041780) with mode 2 and v, when there is one; pc + 3 */
ORIG(0x0604096C) void x005_op_fieldtest(void)
{
    u32 *a = (u32 *)MEM32(CUR_ARGS), f = ACCESSORS[a[0]];
    if (f)
        ((void (*)(s32, s32))f)(2, a[1]);
    CUR_PC_ADD(3);
}

/* export 16: an object's function for each frame (+112), called by the script VM before its script */
ORIG(0x060409A4) void x005_obj_set_callback(u8 *o, u32 fn)
{
    if (o)
        MEM32(o + 112) = fn;
}

/* export 17: two objects turned to face each other, 0x1000 a frame each, until both do (60 frames at most) */
ORIG(0x060409B4) void x005_obj_face_each_other(u8 *a, u8 *b)
{
    s32 t, u, i = 0, n, m;
    if (!a || !b)
        return;
    t = (s16)s1st_atan(MEMS32(b + 20) - MEMS32(a + 20), MEMS32(b + 12) - MEMS32(a + 12));
    u = (s16)(t + 0x8000);
    if (FF_ON) {
        MEM16(a + 8) = t;
        MEM16(b + 8) = u;
        return;
    }
    for (;;) {
        TURN_STEP((s16 *)(a + 8), t, m);
        n = m ? 2 : 1;
        TURN_STEP((s16 *)(b + 8), u, m);
        if (!m)
            n--;
        if (!n)
            return;
        s1st_frame_wait(1);
        if (++i > 59)
            return;
    }
}

/* export 18: an object turned toward another, 0x1000 a frame (60 frames at most) */
ORIG(0x06040A68) void x005_obj_turn_toward(u8 *a, u8 *b)
{
    s32 t, i = 0, m;
    if (!a || !b)
        return;
    t = (s16)s1st_atan(MEMS32(b + 20) - MEMS32(a + 20), MEMS32(b + 12) - MEMS32(a + 12));
    if (FF_ON) {
        MEM16(a + 8) = t;
        return;
    }
    for (;;) {
        TURN_STEP((s16 *)(a + 8), t, m);
        if (!m)
            return;
        s1st_frame_wait(1);
        if (++i > 59)
            return;
    }
}

/* export 19: an object turned to the camera's yaw + rel + 0x8000 (relative to the screen), 0x1000 a frame (60 frames
 * at most) */
ORIG(0x06040AE8) void x005_obj_turn_screen(u8 *o, s32 rel)
{
    s32 t, i = 0, m;
    if (!o)
        return;
    t = (s16)(MEMS16(CAMERA_ANGLES + 2) + (s16)rel + 0x8000);
    for (;;) {
        TURN_STEP((s16 *)(o + 8), t, m);
        if (!m)
            return;
        s1st_frame_wait(1);
        if (++i > 59)
            return;
    }
}

/* export 36: the camera shaken: n frames (0x0604331C, 0x06043320) of amplitude amp (0x060432F0; 0x06043324 too while
 * n is not 0) */
ORIG(0x06040B60) void x005_camera_shake(s32 amp, s32 n)
{
    MEM32(0x06043324) = n ? amp : 0;
    MEM32(0x060432F0) = amp;
    MEM32(0x0604331C) = n;
    MEM32(0x06043320) = n;
}

#if OPT_FREE_ZOOM
/* OPT_FREE_ZOOM (options.h), before the camera's frame (and before x005_fp_input): while the zoom button (GS +0x10A, X) is held the pad's
 * held word loses it, L and R for the camera's frame (x005_vm_task puts the returned word back, the analog switch in its high half),
 * so the camera neither steps its mode nor turns. L / R then move the distance a step of 8 units a frame, out / in, from the one in
 * force, kept as the mode byte FZ_MODE + 0-48 (384-768 units). Let go without L or R used: the mode steps 0, 1, 2 as the original
 * (a free distance goes to 0). The free distance's target and angle are set here (x005_camera_mode leaves a mode above 2 alone): the
 * angle on the line between the three levels' own (-0xC00 at 384, 0 at 512, -0x800 at 768). Nothing in first person or with a scripted
 * camera (flag 0x10C), as the original's button. What the button did so far is in the camera's own count 0x06041820 (which spaces the
 * original's steps, and only counts up without them): below 0 held, below -0x20000 with L or R used. In the dead tail of
 * x005_camera_update's slot: the part of X005 that X046 is loaded over, as the camera itself (the part before it is full) */
#define FZ_MODE             0x10
#define FZ_STEPS            48
HELPER(0x06041278)
ORIG(0x06041278) u32 x005_free_zoom(void)
{
    u8 *gs = (u8 *)MEM32(0x0602A054);
    u32 pad = MEM16(PAD_HELD), an = MEM8(ANALOG_ON), m = gs[0x11E], held = pad & MEM16(gs + 0x10A), d;
    s32 *n = (s32 *)0x06041820;

    if (m == 3 || (OPT(FIRST_PERSON_VIEW) && MEM8(FPV_ACTIVE)) || gs[0x350 + (0x10C >> 3)] & 1 << (0x10C & 7)) {
        if (*n < 0)
            *n = 0;
        return 0;
    }
    if (held) {
        if (*n >= 0)
            *n = -0x10000;
        if (pad & 0x88) {
            if (m < FZ_MODE)
                m = FZ_MODE + (m == 1 ? 0 : m == 2 ? FZ_STEPS : 16);
            if (pad & 0x80 && m > FZ_MODE)
                m--;
            if (pad & 8 && m < FZ_MODE + FZ_STEPS)
                m++;
            *n = -0x40000;
        }
    } else if (*n < 0) {
        if (*n > -0x20000)
            m = m >= 2 ? 0 : m + 1;
        *n = 0;
    }
    gs[0x11E] = m;
    if (m >= FZ_MODE) {
        d = m - FZ_MODE;
        MEM32(CAMERA_DIST + 4) = -((384 + 8 * d) << 16);
        MEM32(0x0604181C) = d < 16 ? -(s32)((16 - d) * 0xC0) : -(s32)((d - 16) * 0x40);
    }
    if (!held)
        return 0;
    MEM16(PAD_HELD) = pad & ~(held | 0x88);
    MEM8(ANALOG_ON) = 0;
    return pad | an << 16;
}
#endif

/* the camera's second distance and an angle offset (0x0604181C) by the camera mode GS +0x11E: 0 -512.0 and 0, 1
 * -384.0 and -0xC00, 2 -768.0 and -0x800 */
ORIG(0x06040B90) void x005_camera_mode(void)
{
    u32 m = ((u8 *)MEM32(0x0602A054))[0x11E];
    if (m == 1) {
        MEM32(CAMERA_DIST + 4) = 0xFE800000;
        MEM32(0x0604181C) = -0xC00;
    } else if (m > 1) {
        if (m == 2) {
            MEM32(CAMERA_DIST + 4) = 0xFD000000;
            MEM32(0x0604181C) = -0x800;
        }
    } else if (m == 0) {
        MEM32(CAMERA_DIST + 4) = 0xFE000000;
        MEM32(0x0604181C) = 0;
    }
}

/* the camera's frame (after the objects', from 0x0603E2C8): debug keys (flag 0x10E) move the camera block's pitch;
 * unless flag 0x10C (then the angle offset 0x0604181C 0 and the distance the block's), a button (GS +0x10A, every
 * 10 frames at most) steps the camera mode GS +0x11E through 0-2 (0x06040B90), another (GS +0x10C) sets the block's
 * yaw to GS +0x114, the shoulder buttons (analog triggers) turn it; the yaw eases toward the block's (by +12, at most
 * +20 / +12 a frame), the distance toward its target (by +16). With an object to follow (0x06041880): for flag 0x134
 * the yaw is turned at it; flag 0x133 banks the roll (4 x the yaw's step); the point looked at is the object's, 20
 * up; the pitch is the block's (flag 0x108) or the mode's angle raised over the ground (unless flag 0x125: 26 points
 * of the height map along the way, 8 above it), eased (by +8); unless flag 0x10D the camera put behind the point at
 * the distance; the roll to 1ST (0x06023A1C); a shake (export 36) jitters both points at random, fading.
 * no-ivopts (23 Nov 2026): the height-map walk's step (-512.0 * k / 32) computed each pass, as the original does,
 * instead of GCC's stepped copy: 1,656 bytes for the 1,668-byte slot (1,672 with it, so every packed build kept the
 * original's code here) */
__attribute__((optimize("no-ivopts")))
ORIG(0x06040BFC) void x005_camera_update(void)
{
    s32 v[3], n, d, q, lim, spd, cur, dd, a, t, bank, pitch, k, gx, gz, fx, fz, h0, h1, dx, dy, dz, amp;
    u8 *c, *gs, *o, *p, l, r;
    if (x002_flag(0x10E)) {
        if (MEM16(0x060214BA) & 64)
            MEM16(CAMERA_BLOCK) = MEM16(CAMERA_BLOCK) + 0x100;
        if (MEM16(0x060214BA) & 16)
            MEM16(CAMERA_BLOCK) = MEM16(CAMERA_BLOCK) - 0x100;
        if (MEM16(0x060214BA) & 32)
            MEM16(CAMERA_BLOCK) = 0xEC00;
    }
    if (x002_flag(0x10C)) {
        MEM32(0x0604181C) = 0;
        MEM32(CAMERA_DIST + 4) = MEM32(CAMERA_BLOCK + 4);
    } else {
        n = MEM32(0x06041820) + 1;
        MEM32(0x06041820) = n;
        if (n > 10) {
            gs = (u8 *)MEM32(0x0602A054);
            if ((u16)(MEM16(PAD_HELD) & MEM16(gs + 0x10A))) {
                gs[0x11E] = (gs[0x11E] + 1) % 3;
                MEM32(0x06041820) = 0;
            }
        }
        x005_camera_mode();
        gs = (u8 *)MEM32(0x0602A054);
        if ((u16)(MEM16(PAD_HELD) & MEM16(gs + 0x10C)))
            MEM16(CAMERA_BLOCK + 2) = MEM16(gs + 0x114);
        if (MEM8(ANALOG_ON) && ((l = MEM8(0x06023AC0)), (r = MEM8(0x06023B14)), (u8)(l | r))) {
            c = CAMERA_BLOCK;
            MEM16(c + 2) = MEM16(c + 2) + ((u32)(l * 0x400) >> 8) - ((u32)(r * 0x400) >> 8);
        } else {
            if (MEM16(PAD_HELD) & 128)
                MEM16(CAMERA_BLOCK + 2) = MEM16(CAMERA_BLOCK + 2) + 0x400;
            if (MEM16(PAD_HELD) & 8)
                MEM16(CAMERA_BLOCK + 2) = MEM16(CAMERA_BLOCK + 2) - 0x400;
        }
    }
    c = CAMERA_BLOCK;
    d = (s16)(MEMS16(c + 2) - MEMS16(CAMERA_YAW));
    spd = MEM32(c + 12);
    lim = MEMS16(c + 20);
    if (d > s1st_div(lim, spd))
        d = s1st_div(lim, spd);
    if (d < s1st_div(-lim, spd))
        d = s1st_div(-lim, spd);
    if ((d < 0 ? -d : d) > 0x80)
        d = s1st_div(d, spd);
    MEM16(CAMERA_YAW) = MEMS16(CAMERA_YAW) + d;
    bank = d;
    cur = MEM32(CAMERA_DIST);
    dd = MEM32(CAMERA_DIST + 4) - cur;
    if ((dd < 0 ? -dd : dd) >= s1st_div(0x10000, MEM32(c + 16)))
        dd = s1st_div(dd, MEM32(c + 16));
    MEM32(CAMERA_DIST) = cur + dd;
    o = (u8 *)MEM32(CAMERA_TARGET);
    if (!o)
        return;
    if (x002_flag(0x134)) {
        s1st_15676();
        s1st_09ADC(MEMS16(CAMERA_YAW));
        s1st_09A64(MEMS16(CAMERA_ANGLES));
        s1st_09BCC(0, 0, MEM32(CAMERA_BLOCK + 24), v);
        s1st_15650();
        a = (s16)s1st_atan(MEMS32(o + 20) - (MEMS32(CAMERA_AT + 8) + v[2]),
                           MEMS32(o + 12) - (MEMS32(CAMERA_AT) + v[0]));
        bank = a - MEMS16(CAMERA_YAW);
        a = MEMS16(CAMERA_YAW) + bank;
        MEM16(CAMERA_YAW) = a;
        MEM16(CAMERA_BLOCK + 2) = a;
    }
    if (x002_flag(0x133))
        MEM16(CAMERA_ANGLES + 4) = bank << 2;
    MEM32(CAMERA_AT) = MEM32(o + 12);
    MEM32(CAMERA_AT + 4) = MEM32(o + 16);
    MEM32(CAMERA_AT + 8) = MEM32(o + 20);
    MEM32(CAMERA_AT + 4) = MEM32(CAMERA_AT + 4) - 0x140000;
    if (x002_flag(0x108))
        pitch = MEMS16(CAMERA_BLOCK);
    else {
        pitch = (s16)(MEM32(0x0604181C) - 0x1400);
        if (!x002_flag(0x125)) {
            s1st_15676();
            s1st_055BC(MEM32(CAMERA_AT), MEM32(CAMERA_AT + 4), MEM32(CAMERA_AT + 8));
            s1st_09ADC(MEMS16(CAMERA_YAW));
            s1st_09A64(pitch);
            for (k = 28; k > 2; k--) {
                s1st_09BCC(0, 0, (s32)(0xFE000000 * k) / 32, v);
                gx = WHOLE(v[0]);
                gz = WHOLE(v[2]);
                fx = gx & 31;
                fz = gz & 31;
                p = (u8 *)(0x060B2001 + ((((gz >> 5) & 63) << 6) + ((gx >> 5) & 63)) * 4);
                h0 = (p[0] << 16) + ((p[-1] - p[0]) * (fx << 16)) / 32;
                h1 = (p[1] << 16) + ((p[2] - p[1]) * (fx << 16)) / 32;
                dy = WHOLE(-(h0 * 2 + ((h1 - h0) * fz) / 16) - MEMS32(CAMERA_AT + 4) - 0x80000);
                dx = WHOLE(v[0] - MEMS32(CAMERA_AT));
                dz = WHOLE(v[2] - MEMS32(CAMERA_AT + 8));
                a = (s16)s1st_atan(s1st_isqrt(dx * dx + dz * dz), dy);
                if (a < pitch)
                    pitch = a;
            }
            s1st_15650();
        }
    }
    t = MEMS16(CAMERA_ANGLES);
    d = (s16)(pitch - t);
    if ((d < 0 ? -d : d) > 0x100)
        d = (s16)s1st_div(d, MEM32(CAMERA_BLOCK + 8));
    MEM16(CAMERA_ANGLES) = d + t;
    if (!x002_flag(0x10D)) {
        MEM32(CAMERA_POS) = MEM32(CAMERA_AT);
        MEM32(CAMERA_POS + 4) = MEM32(CAMERA_AT + 4);
        MEM32(CAMERA_POS + 8) = MEM32(CAMERA_AT + 8);
        s1st_15676();
        s1st_09ADC(MEMS16(CAMERA_YAW));
        s1st_09A64(MEMS16(CAMERA_ANGLES));
        s1st_09BCC(0, 0, MEM32(CAMERA_DIST), v);
        s1st_15650();
        MEM32(CAMERA_POS) = MEM32(CAMERA_POS) + v[0];
        MEM32(CAMERA_POS + 4) = MEM32(CAMERA_POS + 4) + v[1];
        MEM32(CAMERA_POS + 8) = MEM32(CAMERA_POS + 8) + v[2];
    }
    MEM16(0x06023A1C) = MEM16(CAMERA_ANGLES + 4);
    n = MEM32(0x06043320);
    if (!n)
        return;
    amp = MEM32(0x060432F0);
    if (MEM32(0x0604331C)) {
        k = MEM32(0x0604331C) - 1;
        q = k * (MEMS32(0x06043324) - amp);
        MEM32(0x0604331C) = k;
        amp -= s1st_div(q, n);
    }
    s1st_15676();
    s1st_055BC(MEM32(CAMERA_POS), MEM32(CAMERA_POS + 4), MEM32(CAMERA_POS + 8));
    s1st_09ADC((s16)s1st_rand16());
    s1st_09A64((s16)s1st_rand16());
    s1st_09BCC(0, 0, amp, (s32 *)CAMERA_POS);
    s1st_15650();
    s1st_15676();
    s1st_055BC(MEM32(CAMERA_AT), MEM32(CAMERA_AT + 4), MEM32(CAMERA_AT + 8));
    s1st_09ADC((s16)s1st_rand16());
    s1st_09A64((s16)s1st_rand16());
    s1st_09BCC(0, 0, amp, (s32 *)CAMERA_AT);
    s1st_15650();
}

/* export 30: the debug camera on: flags 0x108 and 0x10C set, 0x10D cleared; the camera block's pitch and distance
 * the defaults (0xEC00, -512.0), or with flag 0x137 the camera's own; its yaw the camera's, speeds 4, +20 0x2000,
 * +24 -384.0 */
ORIG(0x06041280) void x005_debug_camera_begin(void)
{
    u8 *c;
    x002_flag_set(0x108);
    x002_flag_set(0x10C);
    x002_flag_clear(0x10D);
    if (!x002_flag(0x137)) {
        c = CAMERA_BLOCK;
        MEM16(c) = 0xEC00;
        MEM32(c + 4) = 0xFE000000;
    } else {
        c = CAMERA_BLOCK;
        MEM16(c) = MEM16(CAMERA_ANGLES);
        MEM32(c + 4) = MEM32(CAMERA_DIST + 4);
    }
    c = CAMERA_BLOCK;
    MEM16(c + 2) = MEM16(CAMERA_ANGLES + 2);
    MEM32(c + 8) = 4;
    MEM32(c + 12) = 4;
    MEM32(c + 16) = 4;
    MEM16(c + 20) = 0x2000;
    MEM32(c + 24) = 0xFE800000;
}

/* export 31: the debug camera off: flag 0x125 back from GS +0x11B, flags 0x108, 0x10C, 0x10D, 0x133, 0x134 cleared;
 * without flag 0x137 the camera mode GS +0x11E 0; the camera block's yaw the camera's, speeds 2, +20 0x2000, +24
 * -384.0; flag 0x137 cleared */
ORIG(0x0604131C) void x005_debug_camera_end(void)
{
    u8 *c;
    if (((u8 *)MEM32(0x0602A054))[0x11B])
        x002_flag_clear(0x125);
    else
        x002_flag_set(0x125);
    x002_flag_clear(0x108);
    x002_flag_clear(0x10C);
    x002_flag_clear(0x10D);
    x002_flag_clear(0x133);
    x002_flag_clear(0x134);
    if (!x002_flag(0x137))
        ((u8 *)MEM32(0x0602A054))[0x11E] = 0;
    c = CAMERA_BLOCK;
    MEM16(c + 2) = MEM16(CAMERA_ANGLES + 2);
    MEM32(c + 8) = 2;
    MEM32(c + 12) = 2;
    MEM32(c + 16) = 2;
    MEM16(c + 20) = 0x2000;
    MEM32(c + 24) = 0xFE800000;
    x002_flag_clear(0x137);
}

/* export 13: the object the camera follows */
ORIG(0x060413D4) void x005_camera_set_target(u8 *o)
{
    MEM32(CAMERA_TARGET) = (u32)o;
}

/* export 29: the object the camera follows */
ORIG(0x060413E0) u8 *x005_camera_get_target(void)
{
    return (u8 *)MEM32(CAMERA_TARGET);
}

/* export 37: nothing */
ORIG(0x060413EC) void x005_nothing37(void)
{
}

/* export 34: nothing */
ORIG(0x060413F0) void x005_nothing34(void)
{
}

/* export 35: nothing */
ORIG(0x060413F4) void x005_nothing35(void)
{
}

/* export 38: nothing */
ORIG(0x060413F8) void x005_nothing38(void)
{
}

/* export 39: a monster's sprite id through the alias pairs at 0x06041824 (0xFF ends them); id itself when none.
 * OPT_SCENARIO_BANKS: the bank's pairs in a battle of a bank that has its own (banks.h BANK_BATTLE).
 * OPT_WIDE_MONSTER_IDS: the battle's look row (bank column sprite_sheet, WIDE_MONSTER_IDS.md phase 5) is read before this, by
 * X007's x007_mon_sheet (a HELPER in X007), which calls this export for a type without one: X007 is its only caller, and this
 * function with the look inside (132 bytes against a 36-byte slot) finds no free part in the packed X005 */
ORIG(0x060413FC) s32 x005_monster_alias(s32 id)
{
    u8 *p = (u8 *)0x06041824;
    u32 a, b;
    if (BANK_BATTLE_READY && BANK_BATTLE->alias_at) p = (u8 *)BANK_BATTLE->alias_at;
    for (;;) {
        a = *p++;
        b = *p++;
        if (a == 0xFF)
            return id;
        if (a == (u32)id)
            return b;
    }
}
