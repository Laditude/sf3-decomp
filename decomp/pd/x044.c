/* X044 of the Premium Disc (PDJP 6106979 V1.000, base 0x06078000, 48,432 bytes to 0x06083D30): the polygon character
 * viewer, Mode Select's first panel (scene X1KANSHO, which calls export 0 and reads no result). A picker (a kana row
 * header, L/R or the shoulder keys turn the rows; five names, up/down; confirm) of 181 entries: the characters (a
 * class list, then a weapon list follow) and the monster models (shown at once); then the 3D combat model, turned
 * (pad), zoomed (L/R), its animations chosen (A/C: the list in a small window, B plays it, with a voice), the options
 * (X: two switches, the voice and the background) until cancel goes back to the picker. A new module (S3's X044 is the
 * combat-scene test's viewer, decomp/s3/x044.c; two small functions are the same code): the model work is X014's,
 * through its export slots, the PD's 134-144 among them (below).
 *
 * Export (0x06078000 + 12 k): 0 (0x060780A4) the viewer, until cancel on the picker. Code 0x0607800C-0x0607A90C (43
 * functions; 0x0607A380 an empty one nothing calls), data after it in the file: the model pointer 0x0607A90C, the
 * picker's pages 0x0607AA80 (11 lists, entries 0x0607A914) and sizes 0x0607AAAC, the weapons 0x0607AAC8 and classes
 * 0x0607EFF8 of each character, the picker's state 0x0607F1D0-0x0607F1E6, the animation names 0x0607F260 (messages
 * 0x86A-0x871 in the data), the voice tables 0x0607F2A0 / 0x0607F91E / 0x0607FD34, the switch's two pictures
 * 0x0607FD38 / 0x0607FDF6, the monster models' flags 0x0607FE40; variables after the file from 0x06083D30 (below).
 *
 * The PD's own module on S3's engine (decomp/pd/pd.h): 1ST's functions and data by S3's addresses (PFN1ST, PD_1ST).
 * PDV: VOICE.DAT (PD 0x182, S3 0x1BF); the messages of X5KANSHO's own bank (0x857-0x873 here, the dialogue the
 * standalone's port moves by +271, tools/port/port_scenes.py "dialogue 0x857.. shift +271"); the shared ones that
 * differ (weapon names 0x70C + kind: S3 0x81B; monster names 0x539 + n: S3 0x648); the same in both: 0x13A + id
 * (names), 0x19F + class (classes below 0x6B), 0x111 (off / on); the animation names' messages 0x86A-0x871 are in
 * the data (the base file's). X014's slots 134-144 are the PD's own (S3's export table ends at 133): the standalone
 * calls S3's X014 function of the same code directly, and S3's two variables (X014_*), so those must stay at their
 * addresses in a relinked X014 (or S3's X014 gets the PD's slots).
 * Built for the original PD's places with HYBRID_EXTRA_CFLAGS=-DPD_DISC_LAYOUT (tools/decomp/hybrid.py on
 * Work/PD/X044.BIN, --ovl 02700000) and tested against it on states of the original PD (emu/funcdiff.py; --nargs for
 * the PD's 1ST addresses and X014's PD slots): captured calls from the model view (Work/tmp/pdphase2/x044/nav/m1.state,
 * made from nav10/viewer1.state: the keys, the options, back to the picker, another model), pad paths through export
 * 0 (X014's model and animation loads and the voice player stubbed), the picker, the class and weapon lists and the
 * options, the helpers on chosen arguments; without the flag the same C builds for the PD Standalone (S3's places). */
#include "sf3.h"
#include "pd.h"
#include "widescreen.h"    /* the PC's widescreen: the window widened by its pad (WIDE_WIN_X0, WIDE_PAD) */

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by an if chain stay code (as x022.c) */

/* 1ST (S3's addresses, pd.h) */
#define s1st_divfx          CALLF(PFN1ST(0x06005530), s32, (s32, s32))    /* SGL's slDivFX: (b << 16) / a */
#define s1st_055BC          CALLF(PFN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_cos            CALLF(PFN1ST(0x060057E0), s32, (s32))         /* SGL's cosine (16.16) */
#define s1st_sin            CALLF(PFN1ST(0x06005804), s32, (s32))         /* SGL's sine */
#define s1st_rot_x          CALLF(PFN1ST(0x06009A64), void, (s32))        /* the matrix turned about x */
#define s1st_rot_y          CALLF(PFN1ST(0x06009ADC), void, (s32))        /* the matrix turned about y */
#define s1st_09BCC          CALLF(PFN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point through the matrix */
#define s1st_9BF8           CALLF(PFN1ST(0x06009BF8), void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_09D0C          CALLF(PFN1ST(0x06009D0C), void, (s32, s32))
#define s1st_0A274          CALLF(PFN1ST(0x0600A274), void, (u32))        /* the matrix stored */
#define s1st_mulfx          CALLF(PFN1ST(0x0600A6AC), s32, (s32, s32))    /* 16.16 multiply */
#define s1st_sqrtfx         CALLF(PFN1ST(0x0600A6E4), s32, (s32))         /* a 16.16 root */
#define s1st_atan           CALLF(PFN1ST(0x0600A6F0), s32, (s32, s32))    /* SGL's slAtan */
#define s1st_C7D4           CALLF(PFN1ST(0x0600C7D4), void, (s32))
#define s1st_print_number   CALLF(PFN1ST(0x0600CB34), void, (s32, u32))   /* a fixed-point number at a text cell */
#define s1st_CC60           CALLF(PFN1ST(0x0600CC60), void, (u32))        /* the matrix loaded */
#define s1st_CCF0           CALLF(PFN1ST(0x0600CCF0), void, (s32))        /* the view angle */
#define s1st_E2AC           CALLF(PFN1ST(0x0600E2AC), void, (s32))
#define s1st_E590           CALLF(PFN1ST(0x0600E590), void, (s32))
#define s1st_E5A8           CALLF(PFN1ST(0x0600E5A8), void, (s32))
#define s1st_E5BC           CALLF(PFN1ST(0x0600E5BC), void, (s32))
#define s1st_E5EC           CALLF(PFN1ST(0x0600E5EC), void, (s32, s32, s32, s32, s32, u32, u32))   /* the projection
                                                                      window */
#define s1st_E6BC           CALLF(PFN1ST(0x0600E6BC), void, (s32))
#define s1st_FAE8           CALLF(PFN1ST(0x0600FAE8), void, (void))
#define s1st_task_add       CALLF(PFN1ST(0x06010C64), void, (u32, s32))   /* a frame task (function, priority) */
#define s1st_task_remove    CALLF(PFN1ST(0x06010D14), void, (u32))
#define s1st_frame_wait     CALLF(PFN1ST(0x060111C0), s32, (s32))         /* n frames */
#define s1st_11560          CALLF(PFN1ST(0x06011560), void, (void))       /* an empty function */
#define s1st_sound          CALLF(PFN1ST(0x060128E8), s32, (s32))         /* a sound command queued */
#define s1st_decompress     CALLF(PFN1ST(0x06012FF8), s32, (u32, u32))    /* (source, destination) */
#define s1st_13224          CALLF(PFN1ST(0x06013224), void, (u32, s32 *)) /* a point through the matrix */
#define s1st_random         CALLF(PFN1ST(0x060137BC), s32, (s32))         /* 0 .. n-1 */
#define s1st_tex_reset      CALLF(PFN1ST(0x06013814), s32, (s32))
#define s1st_text_free      CALLF(PFN1ST(0x060139F8), s32, (s32))         /* a handle freed */
#define s1st_handle_layout  CALLF(PFN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out
                                                                      (handle, w, h, depth, source, 64) */
#define s1st_handle_alloc   CALLF(PFN1ST(0x06013C38), s32, (void))        /* a sprite handle */
#define s1st_text_cell      CALLF(PFN1ST(0x06013C7C), u32, (s32, s32))    /* the debug text layer's cell (x, y) */
#define s1st_13C94          CALLF(PFN1ST(0x06013C94), void, (void))
#define s1st_fade_in        CALLF(PFN1ST(0x06014260), void, (s32, s32))
#define s1st_debug_print    CALLF(PFN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_debug_value    CALLF(PFN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_mark     CALLF(PFN1ST(0x060146C4), void, (void))       /* a debug text window (debug mode only) */
#define s1st_pop            CALLF(PFN1ST(0x06015650), void, (void))       /* the matrix popped */
#define s1st_push           CALLF(PFN1ST(0x06015676), void, (void))       /* the matrix pushed */
#define s1st_1568A          CALLF(PFN1ST(0x0601568A), void, (s32))
#define s1st_clear_words    CALLF(PFN1ST(0x0601706C), void, (u32, s32))   /* n longs cleared */
#define s1st_tan            CALLF(PFN1ST(0x060170A4), s32, (s32))
#define s1st_shl            CALLF(PFN1ST(0x06020C6C), u32, (u32, s32))    /* r4 << r5 */
#define s1st_div            CALLF(PFN1ST(0x06020E14), s32, (s32, s32))    /* signed a / b (the compiler's helper) */
#define PAD_HOLD            MEM16(PD_1ST(0x060214AC))   /* the pad: held */
#define PAD_PRESS           MEM16(PD_1ST(0x060214AE))   /* the pad: pressed (with repeat) */
#define PAD_EDGE            MEM16(PD_1ST(0x060214B0))   /* the pad: newly pressed */
#define TEX_TABLE_A         MEM32(PD_1ST(0x06021920))
#define TEX_TABLE_B         MEM32(PD_1ST(0x06021924))
#define VAR_1621C           MEM32(PD_1ST(0x0601621C))
#define ROLL                MEMS16(PD_1ST(0x06023A1C))
#define MTX_A30             PD_1ST(0x06023A30)
#define MTX_A60             PD_1ST(0x06023A60)
#define CAMERA_AT           PD_1ST(0x06023AD0)  /* the point the camera looks at (16.16 x, y, z) */
#define CAMERA_POS          PD_1ST(0x06023AE0)  /* the camera's position */
/* SGL's work area */
#define SGL_DIST            MEMS32(0x060FFC68)  /* the screen's distance (the view angle's) */
#define SGL_W               MEM16(0x060FFC80)
#define SGL_H               MEM16(0x060FFC82)
#define SGL_SHIFT           MEM8(0x060FFCAC)
#define SGL_DAC             MEM8(0x060FFDAC)

/* X002 (0x0602A000) */
#define x002_flag           CALLF(0x0602A090, s32, (s32))          /* export 12: event flag n set */
#define x002_flag_set       CALLF(0x0602A09C, s32, (s32))          /* export 13 */
#define x002_flag_clear     CALLF(0x0602A0A8, s32, (s32))          /* export 14 */

/* X003 (text and windows, 0x06036800) */
#define x003_export0        CALLF(0x06036800, s32, (s32))          /* the text system reset */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_export3        CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, 0) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_export5        CALLF(0x0603683C, void, (u32))         /* a window closed */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* a window's area cleared */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (window, command, priority) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour */
#define x003_export28       CALLF(0x06036950, void, (s32))
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's cursor */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (cursor, x, y, z) */
#define x003_export37       CALLF(0x060369BC, void, (void))
#define x003_export38       CALLF(0x060369C8, void, (void))

/* X014 (the combat scenes' model code, 0x06088000): its export slots, the same functions in S3's X014 for 0-133
 * (but 11 and 136 below); 134-144 the PD's own (S3's table ends at 133, the standalone calls S3's function of the
 * same code). Two of them are not the same code as S3's: 11 (the PD's lights a model from (0, -0.6, 0.8) instead of
 * the light given while flag 0x14D is set, which export 0 sets) and 136 (other model ids' special cases). */
#define x014_anim_load      CALLF(0x06088018, void, (u8 *, s32))          /* export 2: an animation loaded */
#define x014_model_free     CALLF(0x06088024, void, (u8 *))               /* export 3 */
#define x014_model_render   CALLF(0x06088084, void, (u8 *, s32 *))        /* export 11: (model, light) */
#define x014_model_anim     CALLF(0x060880B4, void, (u8 *))               /* export 15 */
#define x014_anim_play      CALLF(0x060880D8, void, (u8 *, s32))          /* export 18 */
#define x014_anim_find      CALLF(0x06088120, u8 *, (u8 *, s32))          /* export 24: the model's animation id */
#define x014_model_point    CALLF(0x06088150, void, (u8 *, s32, s32 *))   /* export 28: a model's point k */
#define x014_event_frame    CALLF(0x06088228, s32, (u8 *, s32, s32, s32)) /* export 46 */
#define X014_LOAD_BUSY      MEM32(0x06088564)   /* export 115: the address of the model load's busy word */
#define X014_ANIM_BUSY      MEM32(0x06088570)   /* export 116: the animation load's */
#define x014_models_init    CALLF(PDV(0x06094184, 0x06088648), void, (void))   /* PD export 134 */
#define x014_model_load     CALLF(PDV(0x060948CC, 0x06088654), s32, (u8 *, s32, s32, s32, s32, s32, s32))   /* 135 */
#define x014_model_step     CALLF(PDV(0x06094A10, 0x06088660), void, (void))   /* 136 */
#define x014_anim_step      CALLF(PDV(0x06095528, 0x0608866C), void, (void))   /* 137 */
#define x014_spreff_init    CALLF(PDV(0x06091890, 0x06088678), void, (void))   /* 138 */
#define x014_spreff_clear   CALLF(PDV(0x06091870, 0x06088684), void, (void))   /* 139 */
#define x014_spreff_step    CALLF(PDV(0x060917F8, 0x06088690), void, (void))   /* 140 */
#define x014_fx_clear       CALLF(PDV(0x0609860C, 0x0608869C), void, (void))   /* 141 */
#define x014_fx_step        CALLF(PDV(0x060985A0, 0x060886A8), void, (void))   /* 142 */
#define X014_PITCH          (*(volatile s16 *)PDV(0x0609D1CC, MEM32(0x060886B4)))   /* 143: the camera's pitch */
#define X014_HEADING        (*(volatile s16 *)PDV(0x0609D210, MEM32(0x060886C0)))   /* 144: its heading */

/* X039 (the voice player, 0x060C0100) */
#define x039_voice          CALLF(0x060C0100, void, (s32, s32))    /* export 0: a clip started (file, clip) */
#define x039_export2        CALLF(0x060C0118, void, (void))
#define x039_state          CALLF(0x060C0124, s32, (void))         /* export 3: 4 playing */

/* values that differ by layout (pd.h) */
#define VOICE_FILE          PDV(0x1BF, 0x182)       /* VOICE.DAT */
#define DLG(id)             PDV((id) + 0x10F, (id)) /* X5KANSHO's own messages (from 0x857) */
#define MSG_WEAPON          PDV(0x81B, 0x70C)       /* + a weapon kind */
#define MSG_MONSTER         PDV(0x648 - 0x2000, 0x539 - 0x2000)   /* + a monster model (0x2000 + n) */
#define MSG_NAME            0x13A                   /* + a character */
#define MSG_CLASS           0x19F                   /* + a class */
#define MSG_OFF_ON          0x111

/* the module's strings */
#define S_START             0x06078084              /* "kanshou start" */
#define S_END               0x06078094              /* "kanshou end" */
#define S_SEL_ERR           0x06078C1C              /* "Error sel no" */
KEEP(0x06078084)
KEEP(0x06078C1C)

/* its data (in the file) */
#define MODEL               MEM32(0x0607A90C)       /* the model shown (MODEL_REC; 0 in the picker) */
#define FRAME               MEM32(0x0607A910)       /* the frame task's frames */
#define PAGE_LIST(p)        ((s16 *)MEM32(0x0607AA80 + 4 * (p)))   /* the picker's 11 pages (entries: a character, or
                                                       a monster model 0x2000 + n) */
#define PAGE_SIZE(p)        MEMS16(0x0607AAAC + 2 * (p))
#define INFO_WIN            MEM32(0x0607AAC4)       /* the help line's window */
#define WEAPONS             ((u8 *)0x0607AAC8)      /* 123-byte rows: +0 a character (-1 ends), +0x73 its 4 weapon kinds
                                                       (0 none) */
#define CLASSES(c, k)       MEMS16(0x0607EFF8 + 8 * (c) + 2 * (k))   /* a character's: k 1-3 its classes (-1 none) */
#define PAGE                MEMS32(0x0607F1D0)      /* the picker's page (kana row) */
#define POS                 MEMS32(0x0607F1D4)      /* its entry (over all pages) */
#define SEL_INIT            MEM8(0x0607F1D8)        /* the class and weapon choices cleared once */
#define ANIM_WIN            MEM32(0x0607F1DC)       /* the animation's window (0 none) */
#define ANIM_SEL            MEMS16(0x0607F1E0)      /* the animation chosen (in ANIMS) */
#define ANIM_N              MEMS16(0x0607F1E2)
#define SUB_SEL             MEMS16(0x0607F1E4)      /* the spell animation played next (in SUBS) */
#define SUB_N               MEMS16(0x0607F1E6)
#define NO_ATTACK(c)        MEMS16(0x0607F1E8 + 2 * (c))   /* a character attacks with animation 80 (not 64) */
#define ANIM_NAMES          ((s32 *)0x0607F260)     /* 8 x {animation, message} */
#define SPELL_VOICES        ((s16 *)0x0607F2A0)     /* 277 x {model, clip, frame} */
#define ATTACK_VOICES       ((s16 *)0x0607F91E)     /* 174 x {model, clip, frame} */
#define VOICE_58_A0         ((s16 *)0x0607FD34)     /* character 58's animation 0xA0: {clip, frame} */
#define KNOB_IMG            0x0607FD38              /* the switch's knob (16 x 16, compressed) */
#define BAR_IMG             0x0607FDF6              /* its bar (80 x 8) */
#define MONSTERS            ((u8 *)0x0607FE40)      /* 76 bytes a monster model (n): +2, +20 its attack's flags */

/* variables (after the file) */
#define STARTS(p)           MEMS16(0x06083D30 + 2 * (p))   /* each page's first entry */
#define CLASS_SEL(c)        MEMS16(0x06083D48 + 2 * (c))   /* the class chosen last, a character */
#define WEAPON_SEL(c)       MEMS16(0x06083DC0 + 2 * (c))   /* the weapon */
#define ANIMS(k)            MEMS16(0x06083E38 + 2 * (k))   /* the animations listed */
#define SUBS(k)             MEMS16(0x06083E58 + 2 * (k))   /* the spell animations (0x80's) */
#define BAR_H               MEM32(0x06083E68)
#define KNOB_H              MEM32(0x06083E6C)
#define BAR_L               MEMS32(0x06083E70)
#define KNOB_L              MEMS32(0x06083E74)
#define PTS                 0x06083E78              /* the camera's points: 8 x {x, y, z} */
#define RADII(k)            MEMS32(0x06083ED8 + 4 * (k))
#define PTS_N               MEMS32(0x06083EF8)
#define ANG_X               MEMS16(0x06083EFC)      /* the view's turns */
#define ANG_Y               MEMS16(0x06083EFE)
#define TEX_SLOT            MEM32(0x06083F00)       /* the model's texture area (1ST handle 100) */
#define MODEL_REC           0x06083F10              /* the model's record (X014's) */
#define OPT_VOICE           MEMS8(0x060840D0)       /* the voice switch (flag 0x15A) */
#define OPT_BACK            MEMS8(0x060840D1)       /* the background switch (flag 0x15B): SGL screen 5 shown */
#define TOTAL               MEMS16(0x060840D4)      /* the picker's entries */
#define VIEW_X              MEMS16(0x060840E0)      /* the view: turns (x, y), */
#define VIEW_Y              MEMS16(0x060840E2)
#define VIEW_ZOOM           MEMS32(0x060840E8)      /* the distance (16.16 of the model's size), */
#define VIEW_SNAP           MEM8(0x060840EC)        /* the camera jumps there (else eases) */
#define ATV_N               MEMS16(0x060840F0)      /* the model's attack voices */
#define SPV_K               MEMS16(0x060840F2)      /* the spell voice played next */
#define ATV_LIST            0x06084100              /* 6 bytes each: +2 clip, +4 frame */
#define SPV_N               MEMS16(0x060841C0)      /* the model's spell voices */
#define SPV_LIST            0x060841D0
#define ATV_K               MEMS16(0x06084290)
#define SLIDERS             0x060842A0              /* 16 switches, 20 bytes (SL_*) */
#define GOAL_AT             0x060843E0              /* where the camera eases to: the target, */
#define GOAL_POS            0x060843F0              /* the position */

/* a switch: its knob slides */
#define SL_X(s)             (*(s16 *)((s) + 0))
#define SL_Y(s)             (*(s16 *)((s) + 2))
#define SL_TO(s)            (*(s16 *)((s) + 4))
#define SL_FROM(s)          (*(s16 *)((s) + 6))
#define SL_STEP(s)          (*(s16 *)((s) + 8))
#define SL_STEPS(s)         (*(s16 *)((s) + 10))    /* 0: still */
#define SL_BAR(s)           (*(u8 **)((s) + 12))
#define SL_KNOB(s)          (*(u8 **)((s) + 16))

ORIG(0x0607800C) void x044_sgl_dac(u32 v);
ORIG(0x06078020) void x044_menu_mode(s32 menu);
ORIG(0x06078420) s32 x044_pitch(s32 *a, s32 *b);
ORIG(0x060784EC) s32 x044_heading(s32 *a, s32 *b);
ORIG(0x060786B4) void x044_info(s32 k);
ORIG(0x060786F8) s32 x044_weapon_count(s32 id);
ORIG(0x0607875C) s32 x044_weapon_of(s32 id, s32 k);
ORIG(0x0607878C) s32 x044_class_count(s32 id);
ORIG(0x060787C8) s32 x044_class_of(s32 id, s32 k);
ORIG(0x060787E0) s32 x044_class_first(s32 id);
ORIG(0x060787FC) s32 x044_weapon_pick(s32 id);
ORIG(0x060789C8) s32 x044_class_pick(s32 id);
ORIG(0x06078BD8) s32 x044_page_of(s32 pos);
ORIG(0x06078C2C) s32 x044_index_of(s32 pos);
ORIG(0x06078CA0) void x044_rows(u32 win, s32 pos);
ORIG(0x06078D74) void x044_sel_reset(void);
ORIG(0x06078D9C) s32 x044_pick(void);
ORIG(0x060790F4) void x044_anim_name(u32 win, s32 anim);
ORIG(0x060791BC) void x044_hold(void);
ORIG(0x060791EC) void x044_anim_keys(void);
ORIG(0x060793D0) void x044_anims_make(void);
ORIG(0x06079654) void x044_anims_close(void);
ORIG(0x06079678) void x044_view_reset(void);
ORIG(0x0607969C) void x044_view_keys(void);
ORIG(0x060797CC) void x044_camera(void);
ORIG(0x06079948) __attribute__((noipa)) void x044_nothing(void);
ORIG(0x0607994C) void x044_options(void);
ORIG(0x06079D54) void x044_voice(s32 clip, s32 frame, s32 at);
ORIG(0x06079E00) void x044_spell_voice(s32 who, s32 anim, s32 *clip, s32 *frame);
ORIG(0x06079E8C) void x044_attack_voice(s32 who, s32 *clip, s32 *frame);
ORIG(0x06079F00) void x044_voices_make(void);
ORIG(0x0607A000) u8 *x044_slider_new(u32 win, s32 x, s32 y, s32 v);
ORIG(0x0607A168) void x044_slider_set(u8 *s, s32 v, s32 steps);
ORIG(0x0607A194) void x044_sliders_task(void);
ORIG(0x0607A230) void x044_sliders_make(void);
ORIG(0x0607A2E8) void x044_sliders_free(void);
ORIG(0x0607A31C) void x044_pts_clear(void);
ORIG(0x0607A328) void x044_pt_add(s32 *p, s32 r);
ORIG(0x0607A36C) void x044_angles(s32 x, s32 y);
ORIG(0x0607A384) void x044_fit(s32 back);


/* SGL's byte 0x060FFDAC: its low four bits v >> 8 (S3's X044 0x06078018) */
ORIG(0x0607800C) void x044_sgl_dac(u32 v)
{
    SGL_DAC = (SGL_DAC & 0xF0) | (u8)(v >> 8);
}

/* the screen for a menu (1: the picker, the options) or for the model (0) */
ORIG(0x06078020) void x044_menu_mode(s32 menu)
{
    if (!menu) {
        s1st_E5A8(1);
        s1st_E5BC(3);
        x044_sgl_dac(0x100);
        s1st_E590(64);
        x003_export37();
    } else {
        s1st_E5A8(2);
        s1st_E5BC(0);
        x044_sgl_dac(0);
        s1st_E590(83);
        x003_export38();
    }
}

/* export 0: the viewer. Flag 0x14D set while it runs (the PD's X014 lights the model its own way then); 1ST's texture
 * tables 100-299 cleared, the model's texture area (handle 100); the projection; the switches from flags 0x15A, 0x15B;
 * X014's models and effects set up; the frame task (0x0607850C). Then until cancel on the picker: the entry picked
 * (a character's class and weapon in its low bits) loaded as X014's model, its animations and voices listed, the model
 * shown (pad: the view, A/C/B its animations, X the options) until cancel, freed. The switches back to their flags */
ORIG(0x060780A4) void x044_viewer(void)
{
    s32 k, code;
    u8 *t;

    s1st_debug_print(S_START, 10, 2);
    x002_flag_set(0x14D);
    s1st_tex_reset(-1);
    for (k = 0; k <= 0xC7; k++) {
        t = (u8 *)TEX_TABLE_B + (100 + k) * 8;
        *(s16 *)t = 0;
        *(s16 *)(t + 2) = 0;
        *(s16 *)((u8 *)TEX_TABLE_A + (100 + k) * 2) = 0x1000;
    }
    TEX_SLOT = s1st_handle_layout(100, 0xE00, 64, 3, 0, 32);
    x003_export0(0);
    s1st_E5EC(WIDE_WIN_X0, 0, (s16)(SGL_W - 1 + WIDE_PAD), (s16)(SGL_H - 1), 0x7FFF, SGL_W >> 1, SGL_H >> 1);   /* the PC: + its pad */
    s1st_C7D4(10);
    s1st_E6BC(5);
    s1st_CCF0(0xE38);
    s1st_09D0C(-7, 2);
    s1st_09D0C(-5, 3);
    s1st_E2AC(4);
    VAR_1621C = 1;
    OPT_VOICE = x002_flag(0x15A) != 0;
    OPT_BACK = x002_flag(0x15B) != 0;
    s1st_13C94();
    x014_models_init();
    MEM16(X014_LOAD_BUSY) = 0;
    MEM16(X014_ANIM_BUSY) = 0;
    x014_fx_clear();
    x014_spreff_clear();
    x014_spreff_init();
    x044_nothing();
    s1st_task_add(0x0607850C, 0x102);
    s1st_fade_in(115, 20);
    while ((code = x044_pick()) != -1) {
        MODEL = MODEL_REC;
        if (code & 0x2000)
            x014_model_load((u8 *)MODEL_REC, 0, 0x80, code, 1, 1, TEX_SLOT);
        else
            x014_model_load((u8 *)MODEL_REC, 0, code / 16, code, 1, 1, TEX_SLOT);
        while (MEM16(X014_LOAD_BUSY))
            s1st_frame_wait(1);
        MEM8(MODEL + 0x103) = 0;
        x044_view_reset();
        x044_anims_make();
        x044_voices_make();
        for (;;) {
            s1st_11560();
            if (PAD_EDGE & 0x100) break;
            x044_anim_keys();
            x044_view_keys();
            if (PAD_EDGE & 0x800) x044_options();
            s1st_frame_wait(1);
        }
        x044_anims_close();
        x014_model_free((u8 *)MODEL);
        MODEL = 0;
        s1st_sound(0xFB);
    }
    if (OPT_VOICE)
        x002_flag_set(0x15A);
    else
        x002_flag_clear(0x15A);
    if (OPT_BACK)
        x002_flag_set(0x15B);
    else
        x002_flag_clear(0x15B);
    s1st_task_remove(0x0607850C);
    VAR_1621C = 1;
    x002_flag_clear(0x14D);
    s1st_debug_print(S_END, 10, 2);
}

/* the pitch from a to b (16.16 vectors, in units of 32; X014 0x0608D940) */
ORIG(0x06078420) s32 x044_pitch(s32 *a, s32 *b)
{
    s32 v[6], x, z;

    v[0] = a[0] / 32;
    v[1] = a[1] / 32;
    v[2] = a[2] / 32;
    v[3] = b[0] / 32;
    v[4] = b[1] / 32;
    v[5] = b[2] / 32;
    x = s1st_mulfx(v[0] - v[3], v[0] - v[3]);
    z = s1st_mulfx(v[2] - v[5], v[2] - v[5]);
    return (s16)s1st_atan(s1st_sqrtfx(x + z), v[1] - v[4]);
}

/* the heading from a to b (X014 0x0608DA0C) */
ORIG(0x060784EC) s32 x044_heading(s32 *a, s32 *b)
{
    return (s16)s1st_atan(a[2] - b[2], a[0] - b[0]);
}

/* the frame task: SGL screen 5 by the background switch; with a model: its hold flag, the camera eased to its fit,
 * X014's pitch and heading, the camera and matrices, X014's effects drawn; the model (when loaded and shown) lit from a
 * light turning with the frames, drawn and animated; X014's special effects, model and animation steps */
ORIG(0x0607850C) void x044_frame(void)
{
    u8 *m = (u8 *)MODEL;
    s32 light[3];

    s1st_09D0C(5, OPT_BACK ? 1 : 0);
    if (!m) return;
    x044_hold();
    x044_camera();
    X014_PITCH = x044_pitch((s32 *)CAMERA_POS, (s32 *)CAMERA_AT);
    X014_HEADING = x044_heading((s32 *)CAMERA_POS, (s32 *)CAMERA_AT);
    s1st_1568A(0);
    s1st_9BF8(CAMERA_POS, CAMERA_AT, ROLL);
    s1st_0A274(MTX_A60);
    s1st_FAE8();
    s1st_0A274(MTX_A30);
    s1st_CC60(MTX_A60);
    x014_fx_step();
    s1st_CC60(MTX_A60);
    if (MEM32(m + 16) && m[0x105]) {
        s1st_push();
        s1st_rot_y((s16)(FRAME * 0x120));
        s1st_rot_x((s16)s1st_mulfx(s1st_cos((s16)(FRAME << 5)), 0x3000));
        s1st_09BCC(0, 0, 0x10000, light);
        s1st_pop();
        x014_model_render(m, light);
        x014_model_anim(m);
    }
    x014_spreff_step();
    x014_model_step();
    x014_anim_step();
    FRAME++;
}

/* the help line: message 0x873 + k (0 the picker, 1 the classes, 2 the weapons) */
ORIG(0x060786B4) void x044_info(s32 k)
{
    x003_export8(INFO_WIN, 0, 0, 999, 999);
    x003_text_at(k + DLG(0x873), INFO_WIN, 0, 0);
}

/* a character's weapons (1 when it has none listed) */
ORIG(0x060786F8) s32 x044_weapon_count(s32 id)
{
    u8 *r;
    s32 n;

    for (r = WEAPONS; *(s8 *)r != -1; r += 0x7B)
        if (*(s8 *)r == id) {
            n = r[0x73] != 0;
            if (r[0x74]) n++;
            if (r[0x75]) n++;
            if (r[0x76]) n++;
            return n ? n : 1;
        }
    return 1;
}

/* its weapon k's kind */
ORIG(0x0607875C) s32 x044_weapon_of(s32 id, s32 k)
{
    u8 *r;

    for (r = WEAPONS; *(s8 *)r != -1; r += 0x7B)
        if (*(s8 *)r == id) return r[k + 0x73];
    return 0;
}

/* a character's classes (1 when it has none) */
ORIG(0x0607878C) s32 x044_class_count(s32 id)
{
    s32 n = CLASSES(id, 1) != -1;

    if (CLASSES(id, 2) != -1) n++;
    if (CLASSES(id, 3) != -1) n++;
    return n ? n : 1;
}

/* its class k (from its first, below) */
ORIG(0x060787C8) s32 x044_class_of(s32 id, s32 k)
{
    return CLASSES(id, k + 1);
}

/* its first class's place: 1 when it has no first-tier class */
ORIG(0x060787E0) s32 x044_class_first(s32 id)
{
    return CLASSES(id, 1) == -1;
}

/* the weapon list (help line 2): up/down (the choice kept per character), confirm returns it, cancel -1 */
ORIG(0x060787FC) s32 x044_weapon_pick(s32 id)
{
    s32 list = 1, cur = 1, sel, n, k, y;
    u32 win, arrow;
    u16 p;

    s1st_frame_wait(1);
    sel = WEAPON_SEL(id);
    n = x044_weapon_count(id);
    x044_info(2);
    win = x003_export2(0xA0, n * 8 + 0x90, 80, n * 16, 0);
    arrow = x003_export32(win, 0, 80, 16, 0);
    for (;;) {
        s1st_11560();
        if (PAD_EDGE & 0x600) {
            s1st_sound(0x201);
            break;
        }
        if (PAD_EDGE & 0x100) {
            sel = -1;
            break;
        }
        p = PAD_PRESS;
        if (p & 0x1000) sel--;
        if (p & 0x2000) sel++;
        if (p & 0x3000) {
            sel += n;
            sel -= s1st_div(sel, n) * n;
            cur = 1;
            list = 1;
            WEAPON_SEL(id) = sel;
            s1st_sound(0x200);
        }
        if (list) {
            list = 0;
            x003_export8(win, 0, 0, 999, 999);
            for (k = 0, y = 0; k < n; k++, y += 16) {
                if (k == sel) x003_colour(4);
                x003_text_at(x044_weapon_of(id, k) + MSG_WEAPON, win, 0, y);
                x003_style_reset();
            }
        }
        if (cur) {
            cur = 0;
            x003_export33(arrow, 0, sel << 4, 6);
        }
        s1st_frame_wait(1);
    }
    x003_window_close_se(win);
    s1st_frame_wait(1);
    return sel;
}

/* the class list (help line 1): up/down (kept per character), confirm opens the weapon list over it (the class
 * list's cursor hidden): a weapon returns (first + class) << 2 | weapon, its cancel comes back; cancel -1 */
ORIG(0x060789C8) s32 x044_class_pick(s32 id)
{
    s32 list = 1, cur = 1, sel, first, n, k, y, r;
    u32 win, arrow;
    u16 p;

    s1st_frame_wait(1);
    sel = CLASS_SEL(id);
    first = x044_class_first(id);
    n = x044_class_count(id);
    x044_info(1);
    win = x003_export2(58, n * 8 + 0x90, 96, n * 16, 0);
    arrow = x003_export32(win, 0, 96, 16, 0);
    for (;;) {
        s1st_11560();
        if (PAD_EDGE & 0x600) {
            s1st_sound(0x201);
            MEM16(arrow + 26) = -1;
            r = x044_weapon_pick(id);
            MEM16(arrow + 26) = 0;
            if (r != -1) {
                r = ((first + sel) << 2) | r;
                break;
            }
            x044_info(1);
        }
        r = -1;
        if (PAD_EDGE & 0x100) break;
        p = PAD_PRESS;
        if (p & 0x1000) sel--;
        if (p & 0x2000) sel++;
        if (p & 0x3000) {
            sel += n;
            sel -= s1st_div(sel, n) * n;
            cur = 1;
            list = 1;
            CLASS_SEL(id) = sel;
            s1st_sound(0x200);
        }
        if (list) {
            list = 0;
            x003_export8(win, 0, 0, 999, 999);
            for (k = 0, y = 0; k < n; k++, y += 16) {
                if (k == sel) x003_colour(4);
                x003_text_at(x044_class_of(id, first + k) + MSG_CLASS, win, 0, y);
                x003_style_reset();
            }
        }
        if (cur) {
            cur = 0;
            x003_export33(arrow, 0, sel << 4, 6);
        }
        s1st_frame_wait(1);
    }
    x003_window_close_se(win);
    s1st_frame_wait(1);
    return r;
}

/* the picker's page of entry pos (wrapped) */
ORIG(0x06078BD8) s32 x044_page_of(s32 pos)
{
    s32 n = TOTAL, k;

    pos += n;
    pos -= s1st_div(pos, n) * n;
    for (k = 0; k < 10 && STARTS(k + 1) <= pos; k++);
    return k;
}

/* its place in that page (0, with a debug line, when past the page's end) */
ORIG(0x06078C2C) s32 x044_index_of(s32 pos)
{
    s32 n = TOTAL, k;

    pos += n;
    pos -= s1st_div(pos, n) * n;
    for (k = 0; k < 10 && STARTS(k + 1) <= pos; k++);
    pos -= STARTS(k);
    if (pos >= PAGE_SIZE(k)) {
        s1st_debug_print(S_SEL_ERR, 5, 25);
        pos = 0;
    }
    return pos;
}

/* the picker's five names round entry pos (the middle one highlighted): a character's name or a monster's */
ORIG(0x06078CA0) void x044_rows(u32 win, s32 pos)
{
    s32 k, y, p, pg, i, e;

    x003_export8(win, 0, 0, *(s16 *)(win + 8) + 64, *(s16 *)(win + 10));
    for (k = 0, y = 0; k <= 4; k++, y += 16) {
        p = pos + k - 2;
        pg = x044_page_of(p);
        i = x044_index_of(p);
        e = PAGE_LIST(pg)[i];
        if (k == 2)
            x003_colour(4);
        else
            x003_style_reset();
        x003_text_at(e + ((e & 0x2000) ? MSG_MONSTER : MSG_NAME), win, 0, y);
    }
    x003_style_reset();
}

/* every character's class and weapon choice back to the first */
ORIG(0x06078D74) void x044_sel_reset(void)
{
    s32 c;

    for (c = 0; c <= 59; c++) {
        CLASS_SEL(c) = 0;
        WEAPON_SEL(c) = 0;
    }
}

/* the picker (help line 0): the kana rows' header (message 0x857) with its cursor, five names; up/down the entry
 * (wrapping over the pages), left/right and the shoulder keys the row (to its first). Confirm: a monster model
 * returns its id, a character the class list (both cursors hidden): (id << 4) | its result; cancel -1 */
ORIG(0x06078D9C) s32 x044_pick(void)
{
    s32 rows = 1, tabs = 1, n, k, e, r, old, pos;
    u32 head, list, tab_cur, row_cur;
    u16 p;

    if (!SEL_INIT) {
        SEL_INIT = 1;
        x044_sel_reset();
    }
    x044_menu_mode(1);
    s1st_debug_mark();
    s1st_frame_wait(1);
    INFO_WIN = x003_export2(0xCF, 123, 0xAE, 16, 0);
    head = x003_export3(0xA0, 30, 0x12C, 16, 0);
    list = x003_export3(58, 91, 96, 80, 0);
    x003_export28(28);
    x003_text_at(DLG(0x857), head, 0, 0);
    x003_style_reset();
    x044_info(0);
    tab_cur = x003_export32(head, 0, 16, 16, 0);
    row_cur = x003_export32(list, 0, 96, 16, 0);
    x003_export33(tab_cur, PAGE * 28, 0, 6);
    x003_export33(row_cur, 0, 32, 6);
    for (k = 0, n = 0; k <= 10; k++) {
        STARTS(k) = n;
        n += PAGE_SIZE(k);
    }
    TOTAL = n;
    for (;;) {
        s1st_11560();
        if (PAD_EDGE & 0x600) {
            e = PAGE_LIST(PAGE)[x044_index_of(POS)];
            s1st_sound(0x201);
            r = e;
            if (e & 0x2000) break;
            MEM16(tab_cur + 26) = -1;
            MEM16(row_cur + 26) = -1;
            k = x044_class_pick(e);
            MEM16(tab_cur + 26) = 0;
            MEM16(row_cur + 26) = 0;
            if (k != -1) {
                r = (e << 4) | k;
                break;
            }
            x044_info(0);
        }
        r = -1;
        if (PAD_EDGE & 0x100) break;
        if (PAD_PRESS & 0x1000) POS--;
        if (PAD_PRESS & 0x2000) POS++;
        p = PAD_PRESS;
        if (p & 0x3000) {
            old = PAGE;
            n = TOTAL;
            pos = POS + n;
            pos -= s1st_div(pos, n) * n;
            POS = pos;
            k = x044_page_of(pos);
            PAGE = k;
            rows = 1;
            if (k != old) tabs = 1;
            s1st_sound(0x200);
            p = PAD_PRESS;
        }
        if (p & 0x4008) PAGE--;
        p = PAD_PRESS;
        if (p & 0x8080) {
            PAGE++;
            p = PAD_PRESS;
        }
        if (p & 0xC088) {
            PAGE = (u32)(PAGE + 11) % 11;
            tabs = 1;
            POS = STARTS(PAGE);
            rows = 1;
            s1st_sound(0x200);
        }
        if (rows) {
            rows = 0;
            x044_rows(list, POS);
        }
        if (tabs) {
            tabs = 0;
            x003_export33(tab_cur, PAGE * 28, 0, 6);
        }
        s1st_frame_wait(1);
    }
    x003_window_close_se(INFO_WIN);
    x003_export5(list);
    x003_export5(head);
    s1st_frame_wait(2);
    x044_menu_mode(0);
    return r;
}

/* an animation's name in its window (a monster model's 64 whose row has +2 clear and +20 set: message 0x872) */
ORIG(0x060790F4) void x044_anim_name(u32 win, s32 anim)
{
    s32 k, id;

    if (anim == 64) {
        id = *(s16 *)(MODEL + 70);
        if ((id & 0x2000) && !MONSTERS[(id - 0x2000) * 76 + 2] && MONSTERS[(id - 0x2000) * 76 + 20]) {
            x003_export8(win, 0, 0, 999, 999);
            x003_text_at(DLG(0x872), win, 0, 0);
            return;
        }
    }
    for (k = 0; k <= 7; k++)
        if (ANIM_NAMES[2 * k] == anim) {
            x003_export8(win, 0, 0, 999, 999);
            x003_text_at(ANIM_NAMES[2 * k + 1], win, 0, 0);
            return;
        }
}

/* the model's +0x100 while the pad's 0x200 (B) is held */
ORIG(0x060791BC) void x044_hold(void)
{
    if (PAD_HOLD & 0x200)
        MEM8(MODEL + 0x100) = 1;
    else
        MEM8(MODEL + 0x100) = 0;
}

/* the animation keys: A/C the animation listed (its name shown), B plays it (the 0x80 spells in turn, 64 as 80 when the
 * model has no 64): loaded, its voice with it (spells, attacks) when the voice switch is on */
ORIG(0x060791EC) void x044_anim_keys(void)
{
    s32 n, v, a, k, at;
    s32 voice[2];

    if (!ANIM_WIN) return;
    if (!ANIM_N) return;
    if (PAD_PRESS & 0x20) ANIM_SEL--;
    if (PAD_PRESS & 0x10) ANIM_SEL++;
    if (PAD_PRESS & 0x30) {
        n = ANIM_N;
        v = ANIM_SEL + n;
        v -= s1st_div(v, n) * n;
        ANIM_SEL = v;
        x044_anim_name(ANIM_WIN, ANIMS((s16)v));
        s1st_sound(0x200);
    }
    if (!(PAD_EDGE & 0x200)) return;
    x014_anim_play((u8 *)MODEL, 0);
    a = ANIMS(ANIM_SEL);
    if (a == 0x80) {
        k = SUB_SEL;
        a = SUBS(k);
        n = SUB_N;
        k++;
        SUB_SEL = k - s1st_div(k, n) * n;
    }
    if (a == 64 && !x014_anim_find((u8 *)MODEL, 64)) a = 80;
    x014_anim_load((u8 *)MODEL, a);
    while (MEM16(X014_ANIM_BUSY))
        s1st_frame_wait(1);
    at = x014_event_frame((u8 *)MODEL, a, 6, 0);
    k = ANIMS(ANIM_SEL);
    if (k == 0x80) {
        x044_spell_voice(*(s16 *)(MODEL + 68), a, &voice[0], &voice[1]);
        x044_voice(voice[0], voice[1], at);
    } else if (k == 64) {
        x044_attack_voice(*(s16 *)(MODEL + 68), &voice[0], &voice[1]);
        x044_voice(voice[0], voice[1], at);
    }
    x014_anim_play((u8 *)MODEL, a);
    x039_export2();
}

/* the model's animations: 48, 96, 0x80 (spells), 64 (a character's attack; 80 for those with NO_ATTACK; character
 * 52 twice; a monster model's 64, or its 80 when its row's +2 is set), 16, 32 (0 when none); the spells (0x80, 0x90,
 * 0xA0, 0xF0) it has; their window. (17 Nov 2026: the model and the counts held in locals, written at the end, for the
 * standalone's packed build, where the function had to fit its own slot: the original reads MODEL again for each
 * look-up and counts in memory; X014's look-up changes neither, so the result is the same) */
ORIG(0x060793D0) void x044_anims_make(void)
{
    u8 *m;
    s16 *a, *b;
    s32 n, k;

    if (ANIM_WIN) return;
    ANIM_SEL = 0;
    m = (u8 *)MODEL;
    a = &ANIMS(0);
    n = 0;
    if (x014_anim_find(m, 48)) a[n++] = 48;
    if (x014_anim_find(m, 96)) a[n++] = 96;
    if (x014_anim_find(m, 0x80)) a[n++] = 0x80;
    if (!(*(s16 *)(m + 70) & 0x2000)) {
        if (!NO_ATTACK(*(s16 *)(m + 68))) {
            if (x014_anim_find(m, 64)) a[n++] = 64;
            if (*(s16 *)(m + 68) == 52) a[n++] = 64;
        } else if (x014_anim_find(m, 80))
            a[n++] = 80;
    } else if (x014_anim_find(m, 64)
               || (x014_anim_find(m, 80) && MONSTERS[(*(s16 *)(m + 70) - 0x2000) * 76 + 2]))
        a[n++] = 64;
    if (x014_anim_find(m, 16)) a[n++] = 16;
    if (x014_anim_find(m, 32)) a[n++] = 32;
    if (!n) a[n++] = 0;
    ANIM_N = n;
    SUB_SEL = 0;
    b = &SUBS(0);
    k = 0;
    if (x014_anim_find(m, 0x80)) b[k++] = 0x80;
    if (x014_anim_find(m, 0x90)) b[k++] = 0x90;
    if (x014_anim_find(m, 0xA0)) b[k++] = 0xA0;
    if (x014_anim_find(m, 0xF0)) b[k++] = 0xF0;
    SUB_N = k;
    ANIM_WIN = x003_export2(60, 0xD4, 80, 16, 0);
    x044_anim_name(ANIM_WIN, ANIMS(ANIM_SEL));
}

/* their window closed */
ORIG(0x06079654) void x044_anims_close(void)
{
    if (ANIM_WIN) {
        x003_window_close_se(ANIM_WIN);
        ANIM_WIN = 0;
    }
}

/* the view back to the front, distance 1, the camera there at once */
ORIG(0x06079678) void x044_view_reset(void)
{
    VIEW_X = 0;
    VIEW_Y = 0;
    MEM32(0x060840E4) = 0x10000;
    VIEW_ZOOM = 0x10000;
    VIEW_SNAP = 1;
}

/* the view keys (held): Z the reset, up/down and left/right turn it, L/R the distance, the other buttons put the
 * camera there at once; its x turn and distance on the debug screen; Y held: no limits (else x within +-0x2200, the
 * distance 0.3-2.3) */
ORIG(0x0607969C) void x044_view_keys(void)
{
    u16 p;
    s32 v;

    if (PAD_HOLD & 0x400) x044_view_reset();
    p = PAD_HOLD;
    if (p & 0x1000) VIEW_X += -0x200;
    if (p & 0x2000) VIEW_X += 0x200;
    if (p & 0x4000) VIEW_Y += 0x200;
    if (PAD_HOLD & 0x8000) VIEW_Y += -0x200;
    p = PAD_HOLD;
    if (p & 8) VIEW_ZOOM += 0x147A;
    if (p & 0x80) VIEW_ZOOM += -0x147A;
    if (p & 0xF088) VIEW_SNAP = 1;
    s1st_debug_value(VIEW_X, 30, 2);
    s1st_print_number(VIEW_ZOOM, s1st_text_cell(30, 3));
    if (!(PAD_HOLD & 0x40)) {
        v = VIEW_X;
        if (v < -0x2200)
            v = -0x2200;
        else if (v > 0x2200)
            v = 0x2200;
        VIEW_X = v;
        v = VIEW_ZOOM;
        if (v <= 0x4CCB)
            v = 0x4CCC;
        else if (v > 0x24CCC)
            v = 0x24CCC;
        VIEW_ZOOM = v;
    }
}

/* the camera: the model's point 9 with its size times the distance, fitted from the view's turns (GOAL_*), then the
 * camera eased there (x, z by 0.3, y by 0.1 a frame) or put there */
ORIG(0x060797CC) void x044_camera(void)
{
    u8 *m = (u8 *)MODEL;
    s32 pt[3], r, a, b, na, nb, t;
    s32 *pos = (s32 *)CAMERA_POS, *at = (s32 *)CAMERA_AT, *gp = (s32 *)GOAL_POS, *ga = (s32 *)GOAL_AT;

    x044_pts_clear();
    x014_model_point(m, 9, pt);
    r = *(s32 *)(m + 0x84);
    if (*(s32 *)(m + 0x80) > r) r = *(s32 *)(m + 0x80);
    x044_pt_add(pt, s1st_mulfx(r, VIEW_ZOOM));
    x044_angles(VIEW_X, VIEW_Y);
    x044_fit(0);
    if (VIEW_SNAP) {
        VIEW_SNAP = 0;
        a = 0x10000;
        b = 0x10000;
    } else {
        a = 0x4CCC;
        b = 0x1999;
    }
    t = s1st_mulfx(a, gp[0]);
    na = 0x10000 - a;
    pos[0] = s1st_mulfx(pos[0], na) + t;
    t = s1st_mulfx(b, gp[1]);
    nb = 0x10000 - b;
    pos[1] = s1st_mulfx(pos[1], nb) + t;
    t = s1st_mulfx(a, gp[2]);
    pos[2] = s1st_mulfx(pos[2], na) + t;
    t = s1st_mulfx(a, ga[0]);
    at[0] = s1st_mulfx(at[0], na) + t;
    t = s1st_mulfx(b, ga[1]);
    at[1] = s1st_mulfx(at[1], nb) + t;
    t = s1st_mulfx(a, ga[2]);
    at[2] = s1st_mulfx(at[2], na) + t;
}

/* an empty function (export 0 calls it) */
ORIG(0x06079948) __attribute__((noipa)) void x044_nothing(void)
{
}

/* the options (X): the key help (messages 0x858-0x867), the two switches (0x868 voice, 0x869 background; 0x111 off /
 * on): up/down the switch, left/right off and on (its knob slides); X or cancel closes */
ORIG(0x0607994C) void x044_options(void)
{
    s32 row = 0, text = 1, cur = 1, v, q, k;
    u32 help, opts, arrow;
    u8 *sl[2];
    volatile s8 *opt;
    u16 p;

    x044_menu_mode(1);
    s1st_debug_mark();
    s1st_frame_wait(1);
    help = x003_export2(0xA0, 72, 0x118, 96, 1);
    opts = x003_export2(0xA0, 0xAF, 0x118, 32, 0);
    for (k = 0; k <= 5; k++) x003_text_at(DLG(0x858) + k, help, 0, k * 16);
    x003_text_at(DLG(0x85E), help, 0, 112);
    for (k = 0; k <= 5; k++) x003_text_at(DLG(0x85F) + k, help, 80, k * 16);
    x003_text_at(DLG(0x865), help, 80, 112);
    for (k = 0; k <= 5; k++) x003_text_at(DLG(0x866), help, 30, k * 16);
    x003_text_at(DLG(0x866), help, 30, 112);
    x003_colour(4);
    x003_text_at(DLG(0x867), help, 0, 96);
    x003_style_reset();
    x003_text_at(DLG(0x868), opts, 0, 0);
    x003_text_at(DLG(0x869), opts, 0, 16);
    x003_style_reset();
    arrow = x003_export32(opts, 0, 0x8C, 16, 0);
    x044_sliders_make();
    sl[0] = x044_slider_new(opts, 0xA0, 0, OPT_VOICE * 63);
    sl[1] = x044_slider_new(opts, 0xA0, 16, OPT_BACK * 63);
    for (;;) {
        s1st_11560();
        if (PAD_EDGE & 0x900) break;
        p = PAD_PRESS;
        if (p & 0x1000) row = (s16)(row - 1);
        if (p & 0x2000) row = (s16)(row + 1);
        if (p & 0x3000) {
            row = (s16)((row + 2) % 2);
            cur = 1;
            s1st_sound(0x200);
        }
        opt = row == 0 ? &OPT_VOICE : row == 1 ? &OPT_BACK : 0;
        if (opt) {
            v = *opt;
            p = PAD_PRESS;
            if (p & 0x4000) v--;
            if (p & 0x8000) v++;
            if (v < 0)
                v = 0;
            else if (v > 1)
                v = 1;
            if (v != *opt) {
                *opt = v;
                q = s1st_div(63, 1);
                x044_slider_set(sl[row], s1st_div(v * 63, 1), q >> 3);
                text = 1;
                s1st_sound(0x201);
            }
        }
        if (text) {
            text = 0;
            x003_export8(opts, 0xF0, 0, 999, 32);
            x003_text_at(OPT_VOICE + MSG_OFF_ON, opts, 0xF0, 0);
            x003_text_at(OPT_BACK + MSG_OFF_ON, opts, 0xF0, 16);
        }
        if (cur) {
            cur = 0;
            x003_export33(arrow, 0, row << 4, 6);
        }
        s1st_frame_wait(1);
    }
    x044_sliders_free();
    x003_window_close_se(help);
    x003_window_close_se(opts);
    s1st_frame_wait(2);
    x044_menu_mode(0);
}

#ifdef PD_DISC_LAYOUT
/* the shift GCC's division by 733 calls (r4 >> 9, SHC's runtime in 1ST): at the PD's place (tools/decomp/hybrid.py's
 * LIBGCC names S3's, 44 bytes higher, where the PD's 1ST has its division) */
#ifdef PLATFORM_PC
/* PLATFORM_PC: the compiler divides by 733 itself, so nothing links to the 1ST helper; the shift as C for anything that
 * names it */
s32 sf3_ashiftrt_r4_9(s32 v) { return v >> 9; }
#else
__asm__(".global ___ashiftrt_r4_9\n\t.set ___ashiftrt_r4_9, 0x06020DCE");
#endif
#endif

/* a voice clip (VOICE.DAT) when the switch is on: started, its start waited for (60 frames at most), then frames
 * (frame * 16 - 4000) / 733 - at (0-150) waited */
ORIG(0x06079D54) void x044_voice(s32 clip, s32 frame, s32 at)
{
    s32 k, w;

    if (clip == -1 || !OPT_VOICE) return;
    x039_voice(VOICE_FILE, clip);
    for (k = 0; k <= 59; k++) {
        if (x039_state() == 4) break;
        s1st_frame_wait(1);
    }
    w = (frame * 16 - 4000) / 733 - at;
    if (w < 0)
        w = 0;
    else if (w > 150)
        w = 150;
    s1st_frame_wait(w);
}

/* a spell animation's voice: character 58's 0xA0 its own, else the model's spell voices in turn (none: -1, 0) */
ORIG(0x06079E00) void x044_spell_voice(s32 who, s32 anim, s32 *clip, s32 *frame)
{
    s16 *e;
    s32 n, k, v;

    *clip = -1;
    *frame = 0;
    if (who == 58 && anim == 0xA0)
        e = VOICE_58_A0;
    else {
        n = SPV_N;
        if (!n) return;
        k = SPV_K;
        v = k + 1 + n;
        SPV_K = v - s1st_div(v, n) * n;
        e = (s16 *)(SPV_LIST + k * 6 + 2);
    }
    *clip = e[0];
    *frame = e[1];
}

/* an attack's: the model's attack voices in turn */
ORIG(0x06079E8C) void x044_attack_voice(s32 who, s32 *clip, s32 *frame)
{
    s16 *e;
    s32 n, k, v;

    *clip = -1;
    *frame = 0;
    n = ATV_N;
    if (!n) return;
    k = ATV_K;
    v = k + 1 + n;
    ATV_K = v - s1st_div(v, n) * n;
    e = (s16 *)(ATV_LIST + k * 6 + 2);
    *clip = e[0];
    *frame = e[1];
}

/* the model's voices (a monster model's id, else the character's) from the two tables, each list started at random */
ORIG(0x06079F00) void x044_voices_make(void)
{
    s16 *t;
    s32 id, k, n;

    id = *(s16 *)(MODEL + 70);
    if (id <= 0x1FFF) id = *(s16 *)(MODEL + 68);
    SPV_N = 0;
    for (k = 0, t = SPELL_VOICES; k <= 0x114; k++, t += 3)
        if (t[0] == id) {
            n = SPV_N;
            *(s16 *)(SPV_LIST + n * 6 + 2) = t[1];
            *(s16 *)(SPV_LIST + n * 6 + 4) = t[2];
            SPV_N = n + 1;
        }
    SPV_K = s1st_random(SPV_N);
    ATV_N = 0;
    for (k = 0, t = ATTACK_VOICES; k <= 0xAD; k++, t += 3)
        if (t[0] == id) {
            n = ATV_N;
            *(s16 *)(ATV_LIST + n * 6 + 2) = t[1];
            *(s16 *)(ATV_LIST + n * 6 + 4) = t[2];
            ATV_N = n + 1;
        }
    ATV_K = s1st_random(ATV_N);
}

/* a sprite command of a switch (x, y, the picture, its size) */
#define SL_CMD(c, x, y, layout, size)                                                                                  \
    do {                                                                                                               \
        *(s16 *)((c) + 8) = (x);                                                                                       \
        *(s16 *)((c) + 10) = (y) + 8;                                                                                  \
        *(u32 *)((c) + 12) = 0x10000;                                                                                  \
        *(s16 *)((c) + 16) = 2;                                                                                        \
        *(s16 *)((c) + 18) = 0;                                                                                        \
        *(s16 *)((c) + 20) = 32;                                                                                       \
        *(s16 *)((c) + 22) = 0x2000;                                                                                   \
        *(s16 *)((c) + 24) = (layout) >> 3;                                                                            \
        *(s16 *)((c) + 26) = (size);                                                                                   \
        *(s16 *)((c) + 44) = 0;                                                                                        \
    } while (0)

/* a switch in a window at (x, y), its knob at v: a free one of 16 (none: 0), its bar and knob commands */
ORIG(0x0607A000) u8 *x044_slider_new(u32 win, s32 x, s32 y, s32 v)
{
    u8 *s, *c;
    s32 k;

    for (k = 0, s = (u8 *)SLIDERS; k <= 15; k++, s += 20)
        if (!SL_BAR(s)) break;
    if (k == 16) return 0;
    c = x003_cmd_new();
    if (c) {
        SL_CMD(c, x + 32, y, BAR_L, 0xA08);
        x003_cmd_link(win, c, 2);
        SL_BAR(s) = c;
    }
    c = x003_cmd_new();
    if (c) {
        SL_CMD(c, x + v, y, KNOB_L, 0x210);
        x003_cmd_link(win, c, 2);
        SL_KNOB(s) = c;
    }
    SL_X(s) = x;
    SL_Y(s) = y;
    SL_TO(s) = v;
    SL_FROM(s) = v;
    SL_STEP(s) = 0;
    SL_STEPS(s) = 0;
    return s;
}

/* its knob slid to v in steps frames (at least 1) */
ORIG(0x0607A168) void x044_slider_set(u8 *s, s32 v, s32 steps)
{
    if (!s) return;
    if (steps <= 0) steps = 1;
    SL_FROM(s) = SL_TO(s);
    SL_TO(s) = v;
    SL_STEPS(s) = steps;
    SL_STEP(s) = 0;
}

/* the switches' frame task: each sliding knob a step on */
ORIG(0x0607A194) void x044_sliders_task(void)
{
    u8 *s;
    s32 k, n, from;

    for (k = 0, s = (u8 *)SLIDERS; k <= 15; k++, s += 20)
        if (SL_BAR(s) && SL_STEPS(s)) {
            n = ++SL_STEP(s);
            from = SL_FROM(s);
            n = s1st_div((SL_TO(s) - from) * n, SL_STEPS(s));
            *(s16 *)(SL_KNOB(s) + 8) = SL_X(s) + from + n;
            *(s16 *)(SL_KNOB(s) + 46) = 0;
            if (SL_STEP(s) == SL_STEPS(s)) SL_STEPS(s) = 0;
        }
}

/* the switches' pictures laid out (through 0x060A8000), none in use, their task */
ORIG(0x0607A230) void x044_sliders_make(void)
{
    BAR_H = s1st_handle_alloc();
    s1st_decompress(BAR_IMG, 0x060A8000);
    BAR_L = s1st_handle_layout(BAR_H, 80, 8, 2, 0x060A8000, 64);
    KNOB_H = s1st_handle_alloc();
    s1st_decompress(KNOB_IMG, 0x060A8000);
    KNOB_L = s1st_handle_layout(KNOB_H, 16, 16, 2, 0x060A8000, 64);
    s1st_clear_words(SLIDERS, 80);
    s1st_task_add(0x0607A194, 0x105);
}

/* their task stopped, the pictures freed */
ORIG(0x0607A2E8) void x044_sliders_free(void)
{
    s1st_task_remove(0x0607A194);
    s1st_text_free(BAR_H);
    s1st_text_free(KNOB_H);
}

/* the camera's points: none */
ORIG(0x0607A31C) void x044_pts_clear(void)
{
    PTS_N = 0;
}

/* a point (and its radius) to keep in view (8 at most) */
ORIG(0x0607A328) void x044_pt_add(s32 *p, s32 r)
{
    s32 n = PTS_N;
    s32 *d;

    if (n > 7) return;
    d = (s32 *)(PTS + n * 12);
    d[0] = p[0];
    d[1] = p[1];
    d[2] = p[2];
    RADII(n) = r;
    PTS_N = n + 1;
}

/* the view's turns */
ORIG(0x0607A36C) void x044_angles(s32 x, s32 y)
{
    ANG_X = x;
    ANG_Y = y;
}

/* an empty function nothing calls */
ORIG(0x0607A380) __attribute__((noipa)) void x044_dead(void)
{
}

/* the camera fitted to the points: the screen's four edge angles from SGL's distance; each point's extent beyond each
 * edge (four passes), the place that shows them all, then their depth in that view; the camera (GOAL_POS) back from
 * it by the nearest depth, back further by back, the target (GOAL_AT) a quarter screen distance behind */
ORIG(0x0607A384) void x044_fit(s32 back)
{
    s32 o[3];
    s32 p, q, a0, a1, a2, a3, min1, max1, min2, max2, k, r, v, t, x, y, z1, z2, z, depth, t0, t1, t2, t3, cx, cy;
    s16 an;

    p = SGL_DIST;
    min2 = 0x75300000;
    min1 = 0x75300000;
    max2 = (s32)0x8AD00000;
    max1 = (s32)0x8AD00000;
    q = s1st_div(p, s1st_shl(1, SGL_SHIFT));
    a0 = (s16)s1st_atan(p, 0x8C0000);
    a1 = (s16)s1st_atan(p, (s32)0xFF740000);
    a2 = (s16)s1st_atan(p, 0x400000);
    a3 = (s16)s1st_atan(p, (s32)0xFFC00000);
    s1st_push();
    s1st_rot_y(a0);
    s1st_rot_x((s16)-ANG_X);
    s1st_rot_y((s16)-ANG_Y);
    for (k = 0; k < PTS_N; k++) {
        s1st_13224(PTS + k * 12, o);
        v = o[0] - RADII(k);
        if (v < min1) min1 = v;
    }
    s1st_pop();
    s1st_push();
    s1st_rot_y(a1);
    s1st_rot_x((s16)-ANG_X);
    s1st_rot_y((s16)-ANG_Y);
    for (k = 0; k < PTS_N; k++) {
        s1st_13224(PTS + k * 12, o);
        v = o[0] + RADII(k);
        if (v > max1) max1 = v;
    }
    s1st_pop();
    s1st_push();
    s1st_rot_x((s16)(-a2 - ANG_X));
    s1st_rot_y((s16)-ANG_Y);
    for (k = 0; k < PTS_N; k++) {
        s1st_13224(PTS + k * 12, o);
        v = o[1] - RADII(k);
        if (v < min2) min2 = v;
    }
    s1st_pop();
    s1st_push();
    s1st_rot_x((s16)(-a3 - ANG_X));
    s1st_rot_y((s16)-ANG_Y);
    for (k = 0; k < PTS_N; k++) {
        s1st_13224(PTS + k * 12, o);
        v = o[1] + RADII(k);
        if (v > max2) max2 = v;
    }
    s1st_pop();
    an = (s16)(a0 - a1 - 0x4000);
    t = -s1st_divfx(s1st_sin(an), min1);
    x = s1st_mulfx(s1st_cos(a1), t);
    z1 = s1st_mulfx(s1st_sin(a1), t);
    t = s1st_divfx(s1st_sin(an), max1);
    x += s1st_mulfx(s1st_cos(a0), t);
    z1 += s1st_mulfx(s1st_sin(a0), t);
    an = (s16)(a2 - a3 - 0x4000);
    t = -s1st_divfx(s1st_sin(an), min2);
    y = s1st_mulfx(s1st_cos(a3), t);
    z2 = s1st_mulfx(s1st_sin(a3), t);
    an = (s16)-an;
    t = s1st_divfx(s1st_sin(an), max2);
    y += s1st_mulfx(s1st_cos(a2), t);
    z2 += s1st_mulfx(s1st_sin(a2), t);
    s1st_push();
    z = z1 >= z2 ? z1 : z2;
    s1st_055BC(-x, -y, z);
    s1st_rot_x((s16)-ANG_X);
    s1st_rot_y((s16)-ANG_Y);
    min2 = 0x75300000;
    min1 = 0x75300000;
    max2 = (s32)0x8AD00000;
    max1 = (s32)0x8AD00000;
    for (k = 0; k < PTS_N; k++) {
        s1st_13224(PTS + k * 12, o);
        r = RADII(k);
        if (o[2] - r < q) q = o[2] - r;
        if (o[0] - r < min1) min1 = o[0] - r;
        if (o[0] + r > max1) max1 = o[0] + r;
        if (o[1] - r < min2) min2 = o[1] - r;
        if (o[1] + r > max2) max2 = o[1] + r;
    }
    s1st_pop();
    depth = s1st_div(p, s1st_shl(1, SGL_SHIFT)) - q + z;
    t = depth - z1;
    t0 = s1st_mulfx(t, s1st_tan(a0));
    t1 = s1st_mulfx(t, s1st_tan(a1));
    t = depth - z2;
    t2 = s1st_mulfx(t, s1st_tan(a2));
    t3 = s1st_mulfx(t, s1st_tan(a3));
    cx = (s32)((u32)max1 + (u32)min1) / 2;
    cy = (s32)((u32)max2 + (u32)min2) / 2;
    if (cx < t1) cx = t1;
    if (cx > t0) cx = t0;
    if (cy < t3) cy = t3;
    if (cy > t2) cy = t2;
    y += cy;
    x += cx;
    s1st_push();
    s1st_rot_y(ANG_Y);
    s1st_rot_x(ANG_X);
    s1st_09BCC(x, y, back - depth, (s32 *)GOAL_POS);
    s1st_09BCC(x, y, back - depth + p / 4, (s32 *)GOAL_AT);
    s1st_pop();
}
