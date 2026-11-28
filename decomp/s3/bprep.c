/* The battle preparation screen (switch OPT_BATTLE_PREP; decomp/include/battle_prep.h): an overlay of its own, linked at
 * 0x06078000 (the field's overlay slot) by tools/decomp/bprep_build.py, on the disc as _BPREP.BIN with its pictures.
 * X002's main loop loads and calls it in a battle's load (x002_main: a fresh battle after a field scene, the battle's
 * music already playing, before the battle's module set is read), with the screen black.
 *
 * Step 1 (27 Nov 2026): the skeleton. The bank's picture (the user's BP12: S1 the walled valley, S2 the coastal mountains,
 * S3 the snowy peaks; BP14: widened with the edges stretched, at build time) read into X013's place, its colours into
 * palette 5 and its rows into VDP2 bank B1, NBG0 made a bitmap there; a fade in and a fade out (16 frames each: round 46,
 * BPS1). What it changes is put back as it leaves: SGL's copy of the VDP2 registers (0x060FFCC0, 0x120 bytes, which the
 * V-blank writes to VDP2) and the palettes' CRAM. B1 itself is the battle's backdrop, which X014 writes in full at the
 * battle's start. The random seed is not put back (round 45, BPS2 b: the time spent here moves the battle's rolls, as
 * time in the game's own menus does).
 *
 * Step 2 (27 Nov 2026): the portrait grid (the user's design of 26 Nov and BP1-BP5, BP16, BP22; the study's mockup's top
 * window). The controlled force (game state +0x102; X002 export 20 mode 0) in id order, 8 across and 3 rows a page, a
 * page's first row continued right of the previous page's (BP16: Right past the edge turns the page), each member's
 * FACE32 face (A / B / C by the force, as X026's party screen: its palette in palette 1, CRAM 0x25F00200) coloured when
 * chosen and faded when not (BP2: "faded, not greyed, they still need their colour": the same faces drawn with palette
 * 2, the colours at half brightness, as X003's own dimming of its window palette). The limit is the battle's own: the
 * force member slots of the force's table that X012's deployment fills (x012_table / x012_deploy_members). The screen
 * opens with the members the game would deploy (BP3 A: the force's active members with HP, in id order, up to the limit;
 * with RESERVES_ALWAYS after its level fit, as x012_battle_deploy does it). The buttons (round 47: the user's, not the
 * game's button settings): C chooses a member or takes one out, B takes one out; Start, or a choice past the limit (no error sound: BP4), opens "Are you ready for battle?" with "You still have
 * room in your force." under the limit; Yes writes the force (X002 export 22: the chosen members active, the rest of the
 * force in the reserve) and leaves, No (or cancel) returns. The leader (game state +0x100) and Gracia (0x1F) are locked
 * in when the game would deploy them (BP1 a), with RESERVES_ALWAYS every hero (0, 0x14, 7) too, as X026's x026_locked;
 * the refusal is X026's sound 0x202. The pick order (BP22) goes to X012 through BPREP_PICKS. Left as it opened, the
 * screen writes nothing: the battle deploys exactly as without it.
 *
 * Step 3 (27 Nov 2026): the member window and the item cursor (the user's design of 26 Nov: max HP and MP dropped, the
 * stats moved left, the four bag items' icons under ITEM right of the equipment; BP15: the window's bottom frame raised
 * to the accessory icon's bottom edge; BP17). The window shows the member under the grid's cursor as X026's
 * x026_info_draw does (the name, class, level, HP, MP, MOV, EXP, ATK, DEF, AGL, LCK; the four spells', the worn items'
 * and the bag's icons from ITEM_CG through the menus module's data words, the broken mark on bit 14), in the mockup's
 * places. The menu button (game state +0x108, A by default) opens the item cursor over the worn items and the bag;
 * confirm (+0x104) on a bag item puts it on in place of the one worn in its hand (X002 export 45), by the game's own
 * rules (x008_equip_ask, X035): X002 export 42's can-equip, and the piece worn there neither cursed (item row +3 bit
 * 0) nor stuck (bit 3); a broken item may be put on, as in the field; a cursed one with the field's curse sound 0x104.
 * Anything else refuses (0x202). Cancel puts the item cursor away (X026's 0x202), Start opens the prompt. While the
 * cursor is on a bag item that could be put on, the five stats equipment changes (ATK, DEF, AGL, MOV, LCK) that would
 * change alternate between the value now (white) and the value with it on (light green higher, light yellow lower:
 * two colours added in X003's free rows 19 and 20) on the item cursor's own pulse (X003's box cursor, 22 frames a
 * cycle). The values with it on: the record with the item worn recomputed (X002 export 36, as X035's panel does it)
 * and then copied back whole, so nothing of the preview stays (X035's own preview leaves a weapon skill entry for a
 * type it shows). A swap writes the records at once: "left as it opened" stays about the force only.
 *
 * Round 47 (27 Nov 2026, BPS4-BPS8): the user's buttons (above; the item cursor A, A or C swaps, B away); the prompt
 * over X021's own Yes / No question (its icons from the file, copied from the player's S3 disc by the builder) at the
 * question's place; every window 16 lines lower; members without HP greyed (palette 3's greys) and refused, the
 * choosable ones not chosen faded; the story's locks of the battle (the file's table: no screen, kept out, made to
 * fight, the battle's limit), the opening choice written when they change the game's own.
 *
 * Rounds 48-49 (28 Nov 2026, BPS14-BPS16): the grid 2 rows of 8 scrolled a row at a time (Up / Down past the rows
 * shown; Left / Right stop at a row's ends; arrows on the frame while rows are above or below), no pages; the screen
 * laid out as the 2 x 8 mockup (the grid at the top inside the shown lines, the member window under it, room under that
 * for step 4's storage bar); the ITEM heading the bank's message 0x9B, as MAGIC and EQUIP.
 *
 * The text is X003's (resident): the text system set up here (X003 export 0: its windows, elements and its two tasks;
 * X007 sets it up again for the battle) and its two tasks taken out again as the screen leaves; the windows are NBG1
 * inside line window 0, so NBG1 stays on beside the picture. Memory: the overlay and its state 0x06078000-0x0607FFFF,
 * the picture and then the FACE32 file at 0x06080000, a face decompressed at BUF (all in the field set's places, which
 * the battle set is read over next) */
#include "sf3.h"
#include "battle_prep.h"

/* ---- the engine ------------------------------------------------------------------------------------------------ */
/* 1ST (each pinned at its address in the relinked builds, or reached through a jump there: bprep_build.py checks the
 * image's 1ST map) */
#define s1st_task_remove    CALLF(FN1ST(0x06010D14), s32, (u32))          /* a job removed */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a whole file, read now (id, to) */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file, read now (id, to,
                                                                      byte offset (a sector's), bytes) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* word-LZSS (source, destination) */
#define s1st_tex_free       CALLF(FN1ST(0x060139F8), s32, (s32))          /* a texture handle freed */
#define s1st_tex_set        CALLF(FN1ST(0x06013A80), u32, (s32, s32, s32, s32, u32, s32))   /* (handle, w, h, shift,
                                                                      source (-1 zeros), kind): its VRAM, 0 none */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* the first free texture handle (640: none) */
#define s1st_fade_wait      CALLF(FN1ST(0x06014090), void, (void))        /* until the fade is over */
#define s1st_fade_black     CALLF(FN1ST(0x0601423C), void, (s32, s32))    /* (layers, frames) */
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (s32, s32))
#define JOB_FN(i)           MEM32(0x06024340 + (i) * 8)                   /* 1ST's 20 jobs (0: none) */
#define LOAD_SLOTS          ((const u32 *)0x060237E4)                     /* 1ST's 8 load slots: {file id, sectors left,
                                                                      GFS handle (+4 its access state, 0 idle)} */
#define JOBS_N              20
/* X002 (resident; its exports at 0x0602A000 + 12 k) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20: the force listed (mode, out): count */
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))          /* export 21: a character's force nibble (4 x id) */
#define x002_nibble_set     CALLF(0x0602A108, s32, (u32, u32))     /* export 22: that nibble set */
#define x002_recompute      CALLF(0x0602A1B0, s32, (s32))          /* export 36: the current stats recomputed */
#define x002_class_tier     CALLF(0x0602A1BC, s32, (s32))          /* export 37: 2 above class 71, 1 above 31 */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's row (24 bytes) */
#define x002_can_equip      CALLF(0x0602A1F8, s32, (s32, s32))     /* export 42: 0 when the unit may wear the kind */
#define x002_equip          CALLF(0x0602A21C, s32, (s32, s32))     /* export 45: a bag slot put on, the worn one to it */
#define x002_equip_slot     CALLF(0x0602A318, s32, (s32))          /* export 66: 0 weapon, 1 accessory, -1 not worn */
#define x002_eff_level      CALLF(0x0602A3A8, s32, (s32))          /* export 78: the effective level (the fit's) */
/* X003 (text and windows, resident; its exports at 0x06036800 + 12 k) */
#define x003_init           CALLF(0x06036800, void, (s32))         /* export 0: the text system set up, its two tasks */
#define x003_window_open    CALLF(0x06036824, u8 *, (s32, s32, s32, s32, s32))   /* export 3: (centre x, y, w, h, kind) */
#define x003_window_open_se CALLF(0x06036818, u8 *, (s32, s32, s32, s32, s32))   /* export 2: the same with its sound */
#define x003_window_close_se CALLF(0x06036830, void, (u8 *))       /* export 4: closed, with its sound */
#define x003_window_close   CALLF(0x0603683C, void, (u8 *))        /* export 5: closed (its elements and cursors freed) */
#define x003_window_clear   CALLF(0x06036848, void, (u8 *))        /* export 6: its text removed (types 0, 1) */
#define x003_remove_rect    CALLF(0x06036860, void, (u8 *, s32, s32, s32, s32))   /* export 8: the elements inside
                                                                      (x0 + 2, y0 + 2)-(x1 - 2, y1 - 2) removed */
#define x003_elem_new       CALLF(0x06036878, u8 *, (void))        /* export 10: an element (0: none free) */
#define x003_elem_attach    CALLF(0x06036884, void, (u8 *, u8 *, s32))   /* export 11: added to a window as type */
#define x003_string         CALLF(0x060368C0, void, (const char *, u8 *, s32, s32))   /* export 16: ASCII at (x, y) */
#define x003_text_at        CALLF(0x060368D8, void, (s32, u8 *, s32, s32))   /* export 18: a message at (x, y) */
#define x003_msg_arg_set    CALLF(0x06036914, void, (s32, s32))    /* export 23: a message argument (value, kind) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24 */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour */
#define x003_cursor_new     CALLF(0x06036980, u8 *, (u8 *, s32, s32, s32, s32))   /* export 32: (window, 0 a box w x h,
                                                                      1 the hand turned by w) */
#define x003_cursor_move    CALLF(0x0603698C, void, (u8 *, s32, s32, s32))   /* export 33: (cursor, x, y, colour) */
#define x003_cursor_free    CALLF(0x06036998, void, (u8 *))        /* export 34 */
#define FONT                (MEM32(0x00200000))     /* the bank's font: 26 bytes a code from 32, its width first */
#define LUT_ROW(c)          (0x0603C300 + (c) * 32) /* X003's text colours: LUT rows (RAM), laid out at *0x0603C640 * 8 */
#define LUT_VRAM(c)         (0x25C00000 + (MEM16(0x0603C640) + (c) * 4) * 8)
/* the menus module at 0x06068000 (X021 after a field scene, X011 in battle: the same data words) */
#define MENU_LO             0x06068000
#define MENU_SPELL_ICONS    MEM32(0x06068030)       /* data word 4: the spells' icons, offsets from SPELL_CG */
#define MENU_ITEM_ICONS     MEM32(0x0606803C)       /* data word 5: the items' icons, offsets from ITEM_CG */
#define MENU_DOTS           MEM32(0x06068024)       /* data word 3: the 8 x 8 marks (word-LZSS), the broken one second */
/* ITEM_CG.DAT (file 0xE5, 96,380 bytes: the items' icons, the spells' from +0x12A48) is not in its place 0x002D0000 at a
 * battle's load: work RAM-L from 0x00210000 holds other data up to 0x002DE053 / 0x002DFD65 (the user's S1 / S3 saves;
 * ENGINE_NOTES) until X007 reads it again (X002 export 1, 99) as the map opens. The screen reads it to X014's backdrop
 * scratch 0x002E0000, which x014_backdrop_load writes whole (0x20000 bytes, decompressed) at every battle's start before
 * reading it (0x00270000 with the debug flag 0x120: then no icons) */
#define ICG_FILE            0xE5
#define ITEM_CG             0x002E0000
#define SPELL_CG            (ITEM_CG + 0x12A48)

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x18 the battle, +0x100 the leader, +0x102
                                                         * the force; +0x104 confirm, +0x106 cancel, +0x108 menu */
#define PAD_PRESS           MEM16(0x060214AE)       /* pressed this frame (and repeating) */
#define PAD_EDGE            MEM16(0x060214B0)       /* newly pressed */
#define PAD_REPEAT          MEM16(0x060214B4)       /* pressed, repeating when held (X021's question) */
/* round 47, BPS4: the buttons the user named, not the game's button settings (GS +0x104-+0x108): Saturn C chooses or
 * takes out, B takes out, A the item cursor, Start the prompt; in the prompt A, C or Start take the choice, B is No */
#define PAD_A               0x0400
#define PAD_B               0x0100
#define PAD_C               0x0200
#define PAD_START           0x0800
#define PAD_LEFT            0x4000
#define PAD_RIGHT           0x8000
#define PAD_UP              0x1000
#define PAD_DOWN            0x2000
#define SE_MOVE             0x200                   /* X026's sounds: the cursor (a scroll too), a choice, a refusal */
#define SE_PICK             0x201
#define SE_REFUSE           0x202

/* SGL's copy of the VDP2 registers (the V-blank copies it to 0x25F80000), by register offset */
#define VREGS               0x060FFCC0
#define VREGS_BYTES         0x120
#define VREG(o)             MEM16(VREGS + (o))
#define R_RAMCTL            0x0E
#define R_CYCB1L            0x1C
#define R_CYCB1U            0x1E
#define R_BGON              0x20
#define R_MZCTL             0x22
#define R_CHCTLA            0x28
#define R_BMPNA             0x2C
#define R_MPOFN             0x3C
#define R_SCXIN0            0x70
#define R_SCXDN0            0x72
#define R_SCYIN0            0x74
#define R_SCYDN0            0x76
#define R_ZMXIN0            0x78
#define R_ZMXDN0            0x7A
#define R_ZMYIN0            0x7C
#define R_ZMYDN0            0x7E
#define R_SCRCTL            0x9A
#define R_WCTLA             0xD0
#define R_LNCLEN            0xE8
#define R_SFPRMD            0xEA
#define R_CCCTL             0xEC
#define R_CRAOFA            0xE4
#define R_PRINA             0xF8
#define BGON_NBG1           0x0202                  /* NBG1 on and its transparent colour drawn: X003's window bodies */

/* ---- the screen's layout and memory -------------------------------------------------------------------------- */
#define FACE_FILE           0x06080000              /* FACE32A/B/C (after the picture is in VRAM) */
#define BUF                 0x0609F000              /* a face decompressed (32 x 32, 8 bits) */
#define FACE_ID0            0xC9                    /* FACE32A; B, C the next (X026's x026_setup) */
#define PAL_FACES           1                       /* the faces' palette (X026's: CRAM 0x25F00200) */
#define PAL_FADED           2                       /* the same at half brightness */
#define CRAM_PAL(k)         (0x25F00000 + 0x200 * (k))
#define COLR_FACE(k)        (0x2000 | 0x100 * (k))  /* the sprite colour word: priority 1, palette k (X026's 0x2100) */
#define COLS                8                       /* the grid: 8 across, 2 rows shown (round 48, BPS15: scrolled up and */
#define ROWS                2                       /* down a row at a time, not paged) */
#define CELLS               (COLS * ROWS)
#define CELL_W              36                      /* X026's spacing */
#define CELL_H              34
/* the screen's lines (round 48, BPS15, the 2 x 8 mockup the user chose in round 49): X003's y counts the 240 lines and a
 * TV (and the emulator's picture) shows 8-231, so the grid's frame from line 14 (6 lines under the shown top, as the
 * mockup), the member window's frame right under it (93-173), lines 174-231 left for step 4's storage bar (about 36).
 * A window's frame is 6 lines outside its inside (h / 2 each way from its centre) */
#define GRID_X              160                     /* the window: the mockup's top one */
#define GRID_Y              53                      /* (frame 14-92) */
#define GRID_W              293                     /* X026's party window 149 wide for 4 columns, 4 columns more */
#define GRID_H              (ROWS * CELL_H - 1)     /* 67 (step 2's 101 for 3 rows) */
#define CURSOR_COLOUR       23                      /* X026's */
#define MEMBERS_MAX         60
#define Q_X                 160                     /* the prompt's text window (centre); its width from the text */
#define Q_Y                 172                     /* above X021's question: its icons and label at their own place */
#define QI_Y                0xD4                    /* (x021_question mode 0: y 212; yes at x 107, no at 0xD6, label 0xA0) */
#define QI_YES_X            107
#define QI_NO_X             0xD6
#define QI_LABEL_X          0xA0
#define SE_Q                0x201                   /* x021_question_input's sound for every key */
#define PAL_GREY            3                       /* BPS7's greyed faces: 32 greys at palette 3's 0x20-0x3F (CRAM */
#define GREY0               0x20                    /* 0x25F00640, black and unused in the game's states; kept, put back) */
#define TEXT_WHITE          7
/* the member window (the mockup's middle one: its inside at the grid's x, its frame right under the grid's; BP15:
 * 69 lines, the bottom frame's dark blue from the accessory icon's bottom edge; places in its inside) */
#define M_X                 160
#define M_Y                 133                     /* (frame 93-173) */
#define M_W                 293
#define M_H                 69
#define ROW(k)              (15 + 14 * (k))         /* the stats' rows */
#define L_LABEL             8                       /* HP, MP, MOV, EXP: labels at 8, values ending at 62 */
#define L_VALUE             62
#define R_LABEL             70                      /* ATK, DEF, AGL, LCK: at 70, ending at 130 */
#define R_VALUE             130
#define HEAD_Y              12                      /* MAGIC, EQUIP, ITEM */
#define MSG_MAGIC           0x4F                    /* the headings: the bank's messages (X026 x026_info_draw's MAGIC and */
#define MSG_EQUIP           0x58                    /* EQUIP; round 48, BPS14 B: ITEM from the bank's text too, its */
#define MSG_ITEM            0x9B                    /* "ITEM" (every scenario's bank has it at 0x9B, as 0x4F and 0x58) */
#define ICON_Y(r)           (37 + 24 * (r))         /* icon centres: two rows */
#define SPELL_X(c)          (150 + 24 * (c))
#define WORN_X              208
#define BAG_X(c)            (248 + 26 * (c))
#define ICONS               10                      /* 4 spells, 2 worn, 4 bag */
#define ICON_WORN           4
#define ICON_BAG            6
#define COL_NAME            6                       /* X026's colours: yellow, green, light grey */
#define COL_CLASS           4
#define COL_GREY            14
#define COL_UP              19                      /* BP17's light green and light yellow (X003's LUT rows 19, 20 and */
#define COL_DOWN            20                      /* CRAM 19, 20: unused and black in the game) */
#define RGB_UP              0x43F0                  /* (128, 248, 128) */
#define RGB_DOWN            0x47FF                  /* (248, 248, 136) */
#define SE_CURSE            0x104                   /* x008_equip_ask's sound for a cursed piece put on */
/* the record (X002 export 11) */
#define R_LEVEL             0x13
#define R_SPELLS            0x24                    /* 4 x {spell, level} */
#define R_WORN              0x2C                    /* the weapon, the accessory (item words: kind | 0x4000 broken) */
#define R_BAG               0x30                    /* 4 item words */
#define R_CLASS             0x78
#define R_HP                0x82
#define R_MP                0x84
#define R_STATS             0x85                    /* ATK, DEF, AGL, MOV, LCK (+0x85-+0x89: X002 export 36's first 5) */
#define R_EXP               0x95
#define REC_BYTES           0xB0
#define STATS               5

static u16 saved_regs[VREGS_BYTES / 2];
static u16 saved_cram[3][256];                      /* palettes 1, 2 and 5 */
static u16 saved_lut[2][16];                        /* X003's LUT rows 19, 20 (RAM) and CRAM 19, 20 */
static u16 saved_c19[2];
static u16 saved_grey[32];                          /* CRAM palette 3's 0x20-0x3F (the greys) */
static u8 rec_copy[REC_BYTES];                      /* a record kept over the preview's recompute */
/* the stats' places: ATK, DEF, AGL, MOV, LCK (their values' right ends and rows) */
static const s16 stat_x[STATS] = {R_VALUE, R_VALUE, R_VALUE, L_VALUE, R_VALUE};
static const s16 stat_y[STATS] = {ROW(0), ROW(1), ROW(2), ROW(2), ROW(3)};

static struct {
    s16 n;                                          /* the force's members (ids in id order) */
    s8 id[MEMBERS_MAX];
    u8 chosen[MEMBERS_MAX];                         /* by member: 0 or its place in the pick order + 1 */
    u8 locked[MEMBERS_MAX];
    u8 out[MEMBERS_MAX];                            /* BPS8: kept out by the story (faded, refused) */
    u8 forced[MEMBERS_MAX];                         /* BPS8: made to fight by the story (chosen, locked): BPREP_LOCK_IN,
                                                       or BPREP_LOCK_GUEST (placed by the battle's own code) */
    s16 adjusted;                                   /* the locks changed the game's own opening choice: write it */
    u8 grey[256];                                   /* the faces' colours as grey levels 0-31 (BPS7) */
    s16 limit, picks;                               /* the battle's force slots; how many are chosen */
    s8 order0[MEMBERS_MAX];                         /* the opening choice's pick order (members), to tell a change */
    s16 picks0;
    s16 top, rows, col, row;                        /* the first row shown, the rows; the cursor (its row in the list) */
    u8 *win, *cursor, *arrow_u, *arrow_d;
    u8 *cell[CELLS];                                /* the cells' elements */
    s16 hface[CELLS];                               /* their face textures (-1 none) */
    u32 vface[CELLS];
    s16 hblank;                                     /* an 8 x 8 texture of colour 0 (nothing drawn): an empty cell */
    u32 vblank;
    u32 tasks[2];                                   /* X003's two tasks as its set-up added them */
    s32 faces_ok;
    /* step 3: the member window and the item cursor (below the prompt) */
    u8 *mwin, *mcur;
    u8 *icon[ICONS];                                /* the icons' elements */
    s16 hicon[ICONS];                               /* their textures (-1 none) */
    u32 vicon[ICONS];
    s32 icons_ok;                                   /* the menus module's icon tables are there */
    s16 who;                                        /* the member shown (index) */
    s16 items, icol, irow;                          /* the item cursor out; its column (0 worn, 1-2 bag) and row */
    s16 pv, phase, pulse;                           /* BP17: a preview; the new values shown; the cursor's pulse */
    u8 pv_val[STATS];                               /* the stats with the item on */
    s32 colours;                                    /* BP17's two colours set */
} S;

static void member_draw(s32 m);

/* ---- the picture (step 1) -------------------------------------------------------------------------------------- */
/* the picture shown: its colours to palette 5, its rows to bank B1 (512 bytes apart), NBG0 that bitmap (as the battle's
 * backdrop: CHCTLA's NBG0 bits 0x12, the bitmap at 0x60000, palette 5; no scroll, zoom 1, no line scroll, window, line
 * colour, special priority or colour calculation; B1 read by NBG0 in timings 0 and 1 and not by RBG0), NBG0 the layer
 * on, with the grid NBG1 too (X003's window bodies, as the field left it) */
static void show(s32 grid)
{
    const u16 *pal = (const u16 *)BPREP_BUF;
    const u32 *src = (const u32 *)(BPREP_BUF + 2 * BPREP_PIC_COLOURS);
    u32 *row;
    s32 i, y;
    for (i = 0; i < BPREP_PIC_COLOURS; i++) MEM16(BPREP_CRAM + 2 * i) = pal[i];
    for (y = 0; y < BPREP_PIC_H; y++) {
        row = (u32 *)(BPREP_VRAM + y * BPREP_VRAM_ROW);
        for (i = 0; i < BPREP_PIC_W / 4; i++) row[i] = *src++;
    }
    VREG(R_RAMCTL) &= ~0x00C0;
    VREG(R_CYCB1L) = 0x44FF;
    VREG(R_CYCB1U) = 0xFFFF;
    VREG(R_CHCTLA) = (VREG(R_CHCTLA) & 0xFF80) | 0x12;
    VREG(R_BMPNA) = (VREG(R_BMPNA) & 0xFF00) | BPREP_PALETTE;
    VREG(R_MPOFN) = (VREG(R_MPOFN) & 0xFFF8) | (u16)((BPREP_VRAM - 0x25E00000) >> 17);
    VREG(R_CRAOFA) &= ~0x0007;
    VREG(R_MZCTL) &= ~0x0001;
    VREG(R_SCXIN0) = 0;
    VREG(R_SCXDN0) = 0;
    VREG(R_SCYIN0) = 0;
    VREG(R_SCYDN0) = 0;
    VREG(R_ZMXIN0) = 1;
    VREG(R_ZMXDN0) = 0;
    VREG(R_ZMYIN0) = 1;
    VREG(R_ZMYDN0) = 0;
    VREG(R_SCRCTL) &= ~0x003F;
    VREG(R_WCTLA) &= ~0x00FF;
    VREG(R_LNCLEN) &= ~0x0001;
    VREG(R_SFPRMD) &= ~0x0003;
    VREG(R_CCCTL) &= ~0x0001;
    VREG(R_PRINA) = (VREG(R_PRINA) & 0xFF00) | 2;
    VREG(R_BGON) = 0x0101 | (grid ? saved_regs[R_BGON / 2] & BGON_NBG1 : 0);
}

/* until GFS is done with the file's last read (registry_monsters.h mon_file_idle): 1ST counts a read done once the bytes
 * are in, before GFS's handle is idle, and a read of the same file queued then stays at its first state for good (the CD
 * error screen after 300 frames: ENGINE_NOTES "1ST's load job counts a read done"); X002 has just read this file's first
 * part */
static void file_idle(s32 id)
{
    const u32 *s = LOAD_SLOTS;
    s32 i;
    for (i = 0; i < 8; i++, s += 3)
        if (s[0] == (u32)id) {
            while (s[2] && MEMS32(s[2] + 4))
                if (MEM8(0x06021971) != 0xFF) s1st_frame_wait(1);
            break;
        }
}

/* ---- the force ------------------------------------------------------------------------------------------------- */
/* the force's table as X012 deploys it (x012_table 0x06075F88 for the force's own index: battle ids above 109 use only
 * this force's table; table 5 in place of the active one while flag 0x244 is set, x012_table_index) and its limit: the
 * force member slots (code -1) with a cell (x not -1), those x012_deploy_members fills. 0 when there is none */
static s32 battle_limit(s32 g)
{
    u8 *gs = GS;
    u32 *p = *(u32 **)MEM32(0x0605E024);
    s32 k = g, act = 0, i, n = 0;
    u8 *t, *sl;
    if (MEMS16(gs + 0x18) > 109) act = gs[0x102];
    else
        for (i = 0; i <= 3; i++)
            if (p[i]) {
                act = i + 1;
                break;
            }
    if (k == act && x002_flag(0x244)) k = 5;
    t = (u8 *)p[k - 1];
    if (!t) return 0;
    for (i = 0; i < MEMS16(t); i++) {
        sl = t + i * 52 + 10;
        if (MEMS16(sl) == -1 && MEMS16(sl + 2) != -1) n++;
    }
    return n;
}

static s32 hp(s32 id)
{
    return MEMS16(x002_record(id) + 0x82);
}

static s32 active(s32 id)
{
    return !(x002_nibble(id * 4) & 8);
}

static void pick(s32 m)
{
    S.chosen[m] = ++S.picks;
}

/* a member taken out: the picks after it move up one */
static void unpick(s32 m)
{
    s32 i, k = S.chosen[m];
    for (i = 0; i < S.n; i++)
        if (S.chosen[i] > k) S.chosen[i]--;
    S.chosen[m] = 0;
    S.picks--;
}

/* BPS8 (round 47, "A)"): an entry of the file's lock table holds for this battle (its battle id, and its story flag
 * clear, or set with BPREP_FLAG_SET; BPREP_FLAG_ANY always) */
static s32 lock_holds(const BprepTable *t, s32 k, s32 battle)
{
    u32 f = t->lock[k].flag;
    if (t->lock[k].battle != battle) return 0;
    if (f == BPREP_FLAG_ANY) return 1;
    return !x002_flag(f & 0x7FFF) == !(f & BPREP_FLAG_SET);
}

/* the force, the limit and the opening choice (BP3 A: what the game would deploy now). With RESERVES_ALWAYS a force over
 * the limit is first brought down to it as x012_battle_deploy does (X002's fit 0x0602A840: the active member of lowest
 * effective level, the last of equals, to the reserve, never the force's hero or 31; at most 21 passes), here on the
 * list only; then the active members with HP, in id order, up to the limit (x012_deploy_members skips those without).
 * The locks (BP1 a): the leader and Gracia, with RESERVES_ALWAYS every hero, when chosen here. The story's locks (BPS8
 * A, the file's table): a battle without a screen (S2 61); a member kept out (faded, refused: S1 28 Fynnding, S2 68
 * David); a member who fights (S1 25, S2 47, 51, 54-58, 63): chosen and locked whatever their HP or place, added to the
 * list when the force doesn't hold them, the rest of the choice filling the limit as before; a limit of the battle's own
 * (S1 25: 11, the 12th its guest); a guest the battle's own code places off the table (S2 47's Zero) one more than the
 * table's limit, written last. When the locks make the opening choice differ from the game's own (the rule above),
 * the screen writes it even if left as it opened. 0: no screen (no table for the force, nobody in it, or a lock) */
__attribute__((optimize("no-bit-tests")))   /* the locks' == chain as compares: a bit mask needs libgcc's variable shift */
static s32 force_read(void)
{
    const BprepTable *t = (const BprepTable *)BPREP_TABLE;
    u8 *gs = GS;
    s16 ids[MEMBERS_MAX + 2];
    u8 on[MEMBERS_MAX], plain[MEMBERS_MAX];
    s32 g = gs[0x102], b = MEMS16(gs + 0x18), nl, n, i, j, k, m, tl, best, bl, lv, ld, act, nf, fill;
    if (g < 1 || g > 4) return 0;
    nl = t->magic == BPREP_MAGIC && t->version >= 2 ? t->nlocks : 0;
    S.limit = tl = battle_limit(g);                 /* (tl: the table's, for the game's own choice below) */
    n = x002_members(0, ids);
    if (S.limit <= 0 || n <= 0) return 0;
    if (n > MEMBERS_MAX) n = MEMBERS_MAX;
    for (act = 0, i = 0; i < n; i++) {
        S.id[i] = ids[i];
        on[i] = active(ids[i]);
        act += on[i];
        S.out[i] = S.forced[i] = 0;
    }
    for (j = 0; j < nl; j++) {
        if (!lock_holds(t, j, b)) continue;
        k = t->lock[j].kind;
        if (k == BPREP_LOCK_SKIP) return 0;
        if (t->lock[j].limit) S.limit = t->lock[j].limit;
        if (k == BPREP_LOCK_GUEST) S.limit++;       /* (off the table's slots: the battle's own code places them) */
        for (i = 0; i < n && S.id[i] != t->lock[j].id; i++);
        if (i == n && k >= BPREP_LOCK_IN && n < MEMBERS_MAX) {   /* the story adds them: in id order */
            for (i = 0; i < n && S.id[i] < t->lock[j].id; i++);
            for (m = n; m > i; m--) {
                S.id[m] = S.id[m - 1];
                on[m] = on[m - 1];
                S.out[m] = S.out[m - 1];
                S.forced[m] = S.forced[m - 1];
            }
            S.id[i] = t->lock[j].id;
            on[i] = S.out[i] = S.forced[i] = 0;
            n++;
        }
        if (i < n) {
            if (k == BPREP_LOCK_OUT) S.out[i] = 1;
            if (k >= BPREP_LOCK_IN) S.forced[i] = k;
        }
    }
    S.n = n;
    if (OPT(RESERVES_ALWAYS) && act > S.limit) {
        ld = gs[0x100];
        if ((s32)(x002_nibble(ld * 4) & 7) != g) {
            if ((s32)(x002_nibble(0) & 7) == g) ld = 0;
            else if ((s32)(x002_nibble(0x14 * 4) & 7) == g) ld = 0x14;
            else if ((s32)(x002_nibble(7 * 4) & 7) == g) ld = 7;
        }
        for (j = 0; j <= 20 && act > S.limit; j++) {
            best = -1;
            bl = 100;
            for (i = 0; i < n; i++) {
                if (!on[i] || S.id[i] == ld || S.id[i] == 31) continue;
                lv = x002_eff_level(S.id[i]);
                if (lv > bl) continue;
                best = i;
                bl = lv;
            }
            if (best < 0) break;
            on[best] = 0;
            act--;
        }
    }
    for (nf = 0, i = 0; i < n; i++) nf += S.forced[i] != 0;
    for (act = fill = 0, i = 0; i < n; i++) {
        plain[i] = on[i] && hp(S.id[i]) > 0 && act < tl;         /* the game's own choice (no locks) */
        act += plain[i];
        S.chosen[i] = 0;
        S.locked[i] = 0;
        if (S.forced[i] || (on[i] && hp(S.id[i]) > 0 && !S.out[i] && fill + nf < S.limit)) {
            fill += !S.forced[i];
            pick(i);
            j = S.id[i];
            S.locked[i] = S.forced[i] || j == gs[0x100] || j == 0x1F
                || (OPT(RESERVES_ALWAYS) && (j == 0 || j == 0x14 || j == 7));
        }
        if (!plain[i] != !S.chosen[i]) S.adjusted = 1;
    }
    for (i = 0; i < n; i++)
        if (S.chosen[i]) S.order0[S.chosen[i] - 1] = i;
    S.picks0 = S.picks;
    return 1;
}

/* a member that can't be chosen: kept out by the story, or without HP (BPS7: greyed) and not made to fight */
static s32 refused(s32 m)
{
    return S.out[m] || (hp(S.id[m]) <= 0 && !S.forced[m]);
}

/* BPS7's look: greyed (no HP: refused, palette 3's greys), chosen (palette 1), else faded (palette 2) */
static s32 greyed(s32 m)
{
    return !S.chosen[m] && hp(S.id[m]) <= 0 && !S.forced[m];
}

/* the choice changed from the opening one (the members or their order) */
static s32 changed(void)
{
    s32 i;
    if (S.picks != S.picks0) return 1;
    for (i = 0; i < S.picks0; i++)
        if (S.chosen[(s32)S.order0[i]] != i + 1) return 1;
    return 0;
}

/* the force written (X002 export 22: the chosen members active, the rest of the force in the reserve) and the pick
 * order for X012 (BPREP_PICKS); nothing when the choice is the opening one and the story's locks didn't change the game's
 * own (then the battle's start hooks act as without the screen) */
static void force_write(void)
{
    u8 *gs = GS, *pk = (u8 *)BPREP_PICKS;
    s32 i, k, g = gs[0x102], n = 0;
    if (!changed() && !S.adjusted) return;
    for (i = 0; i < S.n; i++)                       /* (a member the story adds joins force g) */
        x002_nibble_set(S.id[i] * 4, S.chosen[i] ? g : g | 8);
    for (k = 1; k <= S.picks; k++)                  /* the picks in their order, the story's guests after them */
        for (i = 0; i < S.n; i++)
            if (S.chosen[i] == k && S.forced[i] != BPREP_LOCK_GUEST && n < BPREP_PICKS_MAX) pk[6 + n++] = S.id[i];
    for (i = 0; i < S.n; i++)
        if (S.chosen[i] && S.forced[i] == BPREP_LOCK_GUEST && n < BPREP_PICKS_MAX) pk[6 + n++] = S.id[i];
    MEM16(pk + 2) = MEM16(gs + 0x18);
    pk[4] = g;
    pk[5] = n;
    MEM16(pk) = BPREP_PICKS_MAGIC;
}

/* ---- the faces and the grid ------------------------------------------------------------------------------------ */
/* the force's FACE32 file (A, B, C by the force, as X026) at FACE_FILE, its palette into palette 1 and at half
 * brightness into palette 2 (both saved first); BPS7's greys: each colour's grey level (its luminance, 0.62 of it as the
 * study's mockup greyed the portraits) and 32 greys in palette 3 from GREY0 (saved first) */
static void faces_load(void)
{
    s32 g = GS[0x102], i, l;
    const u16 *pal = (const u16 *)(FACE_FILE + 0x400);
    u16 c;
    S.faces_ok = 0;
    if (g < 1 || g > 3) return;
    file_idle(FACE_ID0 + g - 1);
    s1st_load_file(FACE_ID0 + g - 1, FACE_FILE);
    for (i = 0; i < 256; i++) {
        saved_cram[0][i] = MEM16(CRAM_PAL(PAL_FACES) + 2 * i);
        saved_cram[1][i] = MEM16(CRAM_PAL(PAL_FADED) + 2 * i);
        c = pal[i];
        MEM16(CRAM_PAL(PAL_FACES) + 2 * i) = c;
        MEM16(CRAM_PAL(PAL_FADED) + 2 * i) = (c & 0x8000) | ((c & 0x7BDE) >> 1);
        l = (77 * (c & 31) + 150 * (c >> 5 & 31) + 29 * (c >> 10 & 31)) >> 8;
        S.grey[i] = (l * 159) >> 8;
    }
    for (i = 0; i < 32; i++) {
        saved_grey[i] = MEM16(CRAM_PAL(PAL_GREY) + 2 * (GREY0 + i));
        MEM16(CRAM_PAL(PAL_GREY) + 2 * (GREY0 + i)) = i | i << 5 | i << 10;
    }
    S.faces_ok = 1;
}

/* a member's FACE32 picture's offset in the file (entry 4 id + tier), 0 when it has none */
static s32 face_of(s32 id)
{
    s32 off;
    if (!S.faces_ok || id < 0 || id > 63) return 0;
    off = MEMS32(FACE_FILE + 4 * (id * 4 + x002_class_tier(id)));
    return off > 0 ? off : 0;
}

/* a cell's element: its picture (the texture's VRAM, the size word w / 8 << 8 | h, the draw mode, the colour word) */
static void cell_pic(u8 *e, u32 vram, s32 size, s32 mode, s32 colr)
{
    MEM16(e + 20) = mode;
    MEM16(e + 22) = colr;
    MEM16(e + 24) = vram >> 3;
    MEM16(e + 26) = size;
    MEM16(e + 46) = 0;                              /* drawn anew */
}

/* the rows shown: each member's face, coloured, faded or greyed (its pixels made the grey levels, palette 3), an empty
 * cell nothing (the textures of the rows shown before freed and made for these) */
static void cells_draw(void)
{
    s32 c, m, off, i;
    for (c = 0; c < CELLS; c++) {
        if (S.hface[c] >= 0) s1st_tex_free(S.hface[c]);
        S.hface[c] = -1;
    }
    for (c = 0; c < CELLS; c++) {
        m = S.top * COLS + c;
        off = m < S.n ? face_of(S.id[m]) : 0;
        if (off) {
            s1st_decompress(FACE_FILE + off, BUF);
            if (greyed(m))
                for (i = 0; i < 32 * 32; i++) MEM8(BUF + i) = GREY0 + S.grey[MEM8(BUF + i)];
            S.hface[c] = s1st_handle_alloc();
            S.vface[c] = s1st_tex_set(S.hface[c], 32, 32, 2, BUF, 64);
            if (!S.vface[c]) {
                s1st_tex_free(S.hface[c]);
                S.hface[c] = -1;
            }
        }
        if (S.hface[c] >= 0)
            cell_pic(S.cell[c], S.vface[c], 0x420, 0xE0,
                     COLR_FACE(greyed(m) ? PAL_GREY : S.chosen[m] ? PAL_FACES : PAL_FADED));
        else
            cell_pic(S.cell[c], S.vblank, 0x108, 0xA0, 0x2000);
    }
}

/* one cell's colouring after a choice */
static void cell_colour(s32 m)
{
    s32 c = m - S.top * COLS;
    if (c < 0 || c >= CELLS || S.hface[c] < 0) return;
    MEM16(S.cell[c] + 22) = COLR_FACE(S.chosen[m] ? PAL_FACES : PAL_FADED);
    MEM16(S.cell[c] + 46) = 0;
}

/* the scroll arrows (the hand, as X026's reserve arrows: 0xC000 up, 0x4000 down): up while a row is above the ones
 * shown, down while one is below, on the window's top and bottom frames at its right end (the 2 x 8 mockup's marks) */
static void arrow(u8 **a, s32 on, s32 angle, s32 y)
{
    if (on && !*a) {
        *a = x003_cursor_new(S.win, 1, angle, 0, 0);
        x003_cursor_move(*a, GRID_W / 2 - 12, y, 0);
    } else if (!on && *a) {
        x003_cursor_free(*a);
        *a = 0;
    }
}

static void arrows(void)
{
    arrow(&S.arrow_u, S.top > 0, 0xC000, -GRID_H / 2 - 1);
    arrow(&S.arrow_d, S.top + ROWS < S.rows, 0x4000, GRID_H / 2 + 1);
}

static void cursor_place(void)
{
    x003_cursor_move(S.cursor, 2 + S.col * CELL_W, -1 + (S.row - S.top) * CELL_H, CURSOR_COLOUR);
}

/* the grid's window, its cells' elements, the cursor on the first member */
static s32 grid_open(void)
{
    s32 c;
    u8 *e;
    S.win = x003_window_open(GRID_X, GRID_Y, GRID_W, GRID_H, 0);
    if (!S.win) return 0;
    S.hblank = s1st_handle_alloc();
    S.vblank = s1st_tex_set(S.hblank, 8, 8, 2, (u32)-1, 64);
    for (c = 0; c < CELLS; c++) {
        S.hface[c] = -1;
        e = S.cell[c] = x003_elem_new();
        if (!e) return 0;
        MEM16(e + 8) = (c % COLS) * CELL_W + 20;
        MEM16(e + 10) = (c / COLS) * CELL_H + 18;
        MEM32(e + 12) = 0xFFFF;
        MEM16(e + 16) = 2;
        MEM16(e + 44) = 0;
        cell_pic(e, S.vblank, 0x108, 0xA0, 0x2000);
        x003_elem_attach(S.win, e, 2);
    }
    for (S.rows = 0, c = 0; c < S.n; c += COLS) S.rows++;     /* (no division: libgcc's isn't linked) */
    S.top = S.col = S.row = 0;
    cells_draw();
    S.cursor = x003_cursor_new(S.win, 0, CELL_W, CELL_W, 0);
    cursor_place();
    arrows();
    return 1;
}

/* the cursor moved (0 left, 1 right, 2 up, 3 down) over the members' cells: Left and Right within the row (its ends
 * stop), Up and Down a row, the rows shown scrolled by one when it leaves them (round 48, BPS15: vertical scrolling, no
 * pages); onto a short last row: its last member */
static void cursor_move(s32 dir)
{
    s32 col = S.col, row = S.row, top = S.top;
    if (dir == 0) {
        if (--col < 0) return;
    } else if (dir == 1) {
        if (++col >= COLS || row * COLS + col >= S.n) return;
    } else if (dir == 2) {
        if (--row < 0) return;
    } else if (++row >= S.rows)
        return;
    if (row < top) top = row;
    else if (row >= top + ROWS) top = row - ROWS + 1;
    if (row * COLS + col >= S.n) col = S.n - 1 - row * COLS;
    s1st_sound(SE_MOVE);
    S.col = col;
    S.row = row;
    if (top != S.top) {
        S.top = top;
        cells_draw();
        arrows();
    }
    cursor_place();
    if (S.mwin) member_draw(row * COLS + col);
}

/* ---- the prompt ------------------------------------------------------------------------------------------------ */
static s32 width(const char *s)
{
    s32 w = 0;
    while (*s) w += MEM16(FONT + (*s++ - 32) * 26);
    return w;
}

/* a sprite element of the question (as x021_cmd_set: scale, 2, mode 0xA0, colour 0x2000, the size, the layout, +46 bit
 * 14) in window w at (16, 12) */
static u8 *q_icon(u8 *w, u32 layout)
{
    u8 *c = x003_elem_new();
    if (!c) return 0;
    MEM16(c + 8) = 16;
    MEM16(c + 10) = 12;
    MEM32(c + 12) = 0x10000;
    MEM16(c + 16) = 2;
    MEM16(c + 20) = 0xA0;
    MEM16(c + 22) = 0x2000;
    MEM16(c + 26) = 32 / 8 << 8 | 24;
    MEM16(c + 24) = layout >> 3;
    MEM16(c + 44) = 0;
    MEM16(c + 46) |= 0x4000;
    x003_elem_attach(w, c, 2);
    return c;
}

/* the question's label (X021's: message 0x77 at 8 or 0x78 at 6, the bank's YES / NO) */
static void q_label(u8 *w, s32 sel)
{
    x003_window_clear(w);
    x003_style_reset();
    x003_text_at(sel ? 0x78 : 0x77, w, sel ? 6 : 8, 0);
}

/* "Are you ready for battle?" (with "You still have room in your force." as a second line when more could be chosen:
 * BP4, BPS6) in a window over X021's own yes / no question (BPS5 B): the yes and no icons (the builder's copy of X021's
 * four pictures from the player's disc) in two frameless windows at x 107 and 0xD6 and the label's window between
 * (0xA0; 48 x 16), at the question's own place (y 0xD4); as x021_question / x021_question_input: the chosen icon blinks
 * (every 7 frames) and pulses (its scale 1.0-1.3 by 0x1000 a frame), left / right choose (the repeating pad), every key
 * sound 0x201; A, C or Start take the choice, B is No (BPS4). Without the icons (no S3 disc at the build) the label
 * alone. 1 yes */
static s32 ready(void)
{
    static const char q1[] = "Are you ready for battle?", q2[] = "You still have room in your force.";
    const BprepTable *t = (const BprepTable *)BPREP_TABLE;
    s32 room = 0, lines, w, sel = 0, k, j, tick = 0, grow = 1, icons;
    u8 blink[2] = {0, 0};
    s16 hd[4];
    u32 lay[4];
    u8 *win, *qw[3] = {0, 0, 0}, *qc[2] = {0, 0};
    u16 pad;
    if (S.picks < S.limit)                          /* under the limit, with someone left who could be added */
        for (k = 0; k < S.n; k++)
            if (!S.chosen[k] && !refused(k)) room = 1;
    lines = room ? 2 : 1;
    w = width(q1);
    if (room && width(q2) > w) w = width(q2);
    w += 24;
    win = x003_window_open_se(Q_X, Q_Y, w, 16 * lines + 4, 0);
    if (!win) return 1;
    x003_style_reset();
    x003_colour(TEXT_WHITE);
    x003_string(q1, win, (w - width(q1)) / 2, 0);
    if (room) x003_string(q2, win, (w - width(q2)) / 2, 16);
    icons = t->magic == BPREP_MAGIC && t->version >= 2 && t->yn_offset;
    if (icons) {
        s1st_decompress(BPREP_BASE + t->yn_offset, BUF);
        for (k = 0; k < 4; k++) {
            hd[k] = s1st_handle_alloc();
            lay[k] = s1st_tex_set(hd[k], 32, 24, 2, BUF + (k >> 1) * 0x600 + (k & 1) * 0x300, 64);
        }
        qw[0] = x003_window_open_se(QI_YES_X, QI_Y, 32, 24, 1);
        qw[1] = x003_window_open_se(QI_NO_X, QI_Y, 32, 24, 1);
    }
    qw[2] = x003_window_open_se(QI_LABEL_X, QI_Y, 48, 16, 0);
    for (k = 0; k < 3; k++)
        if (qw[k]) MEM16(qw[k] + 22) = 3 + k;
    if (icons && qw[0] && qw[1]) {
        qc[0] = q_icon(qw[0], lay[0]);
        qc[1] = q_icon(qw[1], lay[2]);
    }
    if (qw[2]) q_label(qw[2], 0);
    for (;;) {
        if (++tick > 6) {                           /* the chosen icon's blink */
            tick = 0;
            blink[sel] = !blink[sel];
            if (qc[sel]) MEM16(qc[sel] + 24) = lay[2 * sel + blink[sel]] >> 3;
        }
        if (qc[sel]) {                              /* its pulse; the other at 1.0 */
            MEM32(qc[sel] + 12) += grow ? 0x1000 : -0x1000;
            if (MEMS32(qc[sel] + 12) > 0x14FFF) grow = 0;
            if (MEMS32(qc[sel] + 12) <= 0xFFFE) grow = 1;
            if (qc[!sel]) MEM32(qc[!sel] + 12) = 0x10000;
        }
        s1st_frame_wait(1);
        pad = PAD_REPEAT;
        j = pad & PAD_LEFT ? 0 : pad & PAD_RIGHT ? 1 : -1;
        if (j >= 0) {
            s1st_sound(SE_Q);
            if (j != sel && qw[2]) q_label(qw[2], j);
            sel = j;
            continue;
        }
        pad = PAD_EDGE;
        if (pad & (PAD_A | PAD_C | PAD_START)) break;
        if (pad & PAD_B) {
            sel = 1;
            break;
        }
    }
    s1st_sound(SE_Q);
    for (k = 0; k < 3; k++)
        if (qw[k]) x003_window_close_se(qw[k]);
    x003_window_close_se(win);
    s1st_frame_wait(1);
    if (icons)
        for (k = 0; k < 4; k++) s1st_tex_free(hd[k]);
    return sel == 0;
}

/* ---- the member window (step 3) -------------------------------------------------------------------------------- */
/* a number right-aligned to x (the font's own widths), in a colour */
static void value(s32 v, s32 x, s32 y, s32 colour)
{
    char b[8], *p = b + 7;
    *p = 0;
    do {
        *--p = '0' + v % 10;
        v /= 10;
    } while (v && p > b);
    x003_colour(colour);
    x003_string(p, S.mwin, x - width(p), y);
}

/* BP17's colours in X003's unused rows 19 and 20 (as x003_cells_init lays its rows out: pixel 1 the fill, 2 the
 * outline at ratio 1, 3 and 4 the shadow), the LUT in RAM and VDP1 and CRAM 19, 20; all kept to be put back */
static void colours_set(void)
{
    s32 k, i, c;
    u16 *r;
    for (k = 0; k < 2; k++) {
        c = COL_UP + k;
        r = (u16 *)LUT_ROW(c);
        for (i = 0; i < 16; i++) saved_lut[k][i] = r[i];
        saved_c19[k] = MEM16(0x25F00000 + 2 * c);
        r[0] = 0;
        r[1] = 0x2000 | c;
        r[2] = 0x2400 | c;
        r[3] = 0x2008;
        r[4] = 0x2408;
        for (i = 0; i < 16; i++) MEM16(LUT_VRAM(c) + 2 * i) = r[i];
        MEM16(0x25F00000 + 2 * c) = k ? RGB_DOWN : RGB_UP;
    }
    S.colours = 1;
}

static void colours_put_back(void)
{
    s32 k, i;
    if (!S.colours) return;
    for (k = 0; k < 2; k++) {
        for (i = 0; i < 16; i++) MEM16(LUT_ROW(COL_UP + k) + 2 * i) = saved_lut[k][i];
        MEM16(0x25F00000 + 2 * (COL_UP + k)) = saved_c19[k];
    }
}

/* the icons' tables of the menus module (X021 / X011's data words 3-5) are in it */
static s32 menu_word(u32 w)
{
    return w - MENU_LO < 0x8000;
}

/* ITEM_CG.DAT read (above), when the menus module's tables are there */
static void icons_load(void)
{
    if (!menu_word(MENU_SPELL_ICONS) || !menu_word(MENU_ITEM_ICONS) || !menu_word(MENU_DOTS) || x002_flag(0x120)) return;
    file_idle(ICG_FILE);
    s1st_load_file(ICG_FILE, ITEM_CG);
    S.icons_ok = 1;
}

/* the member window: X003's window, its 10 icon elements (as X026's STATE_CMDS: 24 x 24, mode 0xA0, colour 0x2000) */
static s32 members_open(void)
{
    s32 k;
    u8 *e;
    S.mwin = x003_window_open(M_X, M_Y, M_W, M_H, 0);
    if (!S.mwin) return 0;
    for (k = 0; k < ICONS; k++) {
        S.hicon[k] = -1;
        e = S.icon[k] = x003_elem_new();
        if (!e) {
            x003_window_close(S.mwin);
            S.mwin = 0;
            return 0;
        }
        MEM16(e + 8) = k < ICON_WORN ? SPELL_X(k & 1) : k < ICON_BAG ? WORN_X : BAG_X((k - ICON_BAG) & 1);
        MEM16(e + 10) = ICON_Y(k < ICON_WORN ? k >> 1 : k < ICON_BAG ? k - ICON_WORN : (k - ICON_BAG) >> 1);
        MEM32(e + 12) = 0xFFFF;
        MEM16(e + 16) = 2;
        MEM16(e + 44) = 0;
        cell_pic(e, S.vblank, 0x108, 0xA0, 0x2000);
        x003_elem_attach(S.mwin, e, 2);
    }
    return 1;
}

/* the member's icons: its four spells (record +0x24, the spells' icons), the worn items and the bag (the items' icons,
 * the broken mark (data word 3's second 8 x 8) at row 16, column 16 on bit 14, as x026_broken_mark); none: nothing */
static void icons_draw(u8 *r)
{
    s32 k, j, v, src;
    u8 *d;
    for (k = 0; k < ICONS; k++) {
        if (S.hicon[k] >= 0) s1st_tex_free(S.hicon[k]);
        S.hicon[k] = -1;
        src = 0;
        if (k < ICON_WORN) {
            v = r[R_SPELLS + 2 * k];
            if (v && S.icons_ok) src = SPELL_CG + ((const u32 *)MENU_SPELL_ICONS)[v];
        } else {
            v = MEMS16(r + (k < ICON_BAG ? R_WORN + 2 * (k - ICON_WORN) : R_BAG + 2 * (k - ICON_BAG)));
            if ((v & 0x1FF) && S.icons_ok) src = ITEM_CG + ((const u32 *)MENU_ITEM_ICONS)[v & 0x1FF];
        }
        if (src) {
            s1st_decompress(src, BUF);
            if (k >= ICON_WORN && (v & 0x4000)) {
                s1st_decompress(MENU_DOTS, BUF + 0x800);
                for (d = (u8 *)(BUF + 0x190), j = 0; j < 64; j++)
                    d[(j >> 3) * 24 + (j & 7)] = MEM8(BUF + 0x800 + 64 + j);
            }
            S.hicon[k] = s1st_handle_alloc();
            S.vicon[k] = s1st_tex_set(S.hicon[k], 24, 24, 2, BUF, 64);
            if (!S.vicon[k]) {
                s1st_tex_free(S.hicon[k]);
                S.hicon[k] = -1;
            }
        }
        if (S.hicon[k] >= 0)
            cell_pic(S.icon[k], S.vicon[k], 0x318, 0xA0, 0x2000);
        else
            cell_pic(S.icon[k], S.vblank, 0x108, 0xA0, 0x2000);
    }
}

/* member m in the window (x026_info_draw's texts and colours in the mockup's places; max HP and MP dropped) */
static void member_draw(s32 m)
{
    s32 id = S.id[m];
    u8 *r = x002_record(id);
    S.who = m;
    S.pv = 0;
    x003_window_clear(S.mwin);
    x003_style_reset();
    x003_colour(COL_NAME);
    x003_msg_arg_set(id, 1);
    x003_text_at(0x137, S.mwin, 4, 0);
    x003_colour(COL_CLASS);
    x003_text_at(0x19F + r[R_CLASS], S.mwin, 92, 0);
    x003_colour(COL_NAME);
    x003_string("Lv", S.mwin, 196, 0);
    value(r[R_LEVEL], 232, 0, COL_NAME);
    x003_colour(COL_GREY);
    x003_string("HP", S.mwin, L_LABEL, ROW(0));
    x003_string("MP", S.mwin, L_LABEL, ROW(1));
    x003_text_at(0xA0, S.mwin, L_LABEL, ROW(2));
    x003_text_at(0xA1, S.mwin, L_LABEL, ROW(3));
    x003_text_at(0x81, S.mwin, R_LABEL, ROW(0));
    x003_text_at(0x82, S.mwin, R_LABEL, ROW(1));
    x003_text_at(0x9F, S.mwin, R_LABEL, ROW(2));
    x003_text_at(0xA2, S.mwin, R_LABEL, ROW(3));
    value(MEMS16(r + R_HP), L_VALUE, ROW(0), TEXT_WHITE);
    value(r[R_MP], L_VALUE, ROW(1), TEXT_WHITE);
    value(r[R_EXP], L_VALUE, ROW(3), TEXT_WHITE);
    for (m = 0; m < STATS; m++) value(r[R_STATS + m], stat_x[m], stat_y[m], TEXT_WHITE);
    x003_colour(TEXT_WHITE);
    x003_text_at(MSG_MAGIC, S.mwin, 136, HEAD_Y);
    x003_text_at(MSG_EQUIP, S.mwin, 186, HEAD_Y);
    x003_text_at(MSG_ITEM, S.mwin, 238, HEAD_Y);
    icons_draw(r);
}

/* the prompt (above) in the member window's place: the window closed under it (X003's bodies are see-through), opened
 * again for the member after No. 1 yes */
static s32 prompt(void)
{
    s32 had = S.mwin != 0;
    if (had) {
        x003_window_close(S.mwin);
        S.mwin = 0;
    }
    if (ready()) return 1;
    if (had && members_open()) member_draw(S.who);
    return 0;
}

/* ---- the item cursor (step 3) ---------------------------------------------------------------------------------- */
/* the slot under the item cursor: 0 the weapon, 1 the accessory, 2-5 the bag */
static s32 islot(void)
{
    return S.icol ? 2 + 2 * S.irow + S.icol - 1 : S.irow;
}

static s32 icon_of(s32 s)
{
    return s < 2 ? ICON_WORN + s : ICON_BAG + s - 2;
}

/* may bag slot s's item be put on (the game's rules: x008_equip_ask, X035's picker): equipment (X002 export 66), the
 * member may wear it (export 42: type, the character list, sex, promotion), and the piece worn in its hand is neither
 * cursed (row +3 bit 0) nor stuck (bit 3). Its hand, or -1 */
static s32 wearable(s32 id, s32 s)
{
    u8 *r = x002_record(id);
    s32 v = MEMS16(r + R_BAG + 2 * s) & 0x1FF, hand, w;
    if (!v) return -1;
    hand = x002_equip_slot(v);
    if (hand < 0 || x002_can_equip(id, v)) return -1;
    w = MEMS16(r + R_WORN + 2 * hand);
    if (w && (x002_item(w)[3] & 9)) return -1;
    return hand;
}

/* one stat's value printed anew (the old one's elements removed) */
static void stat_print(s32 k, s32 v, s32 colour)
{
    x003_remove_rect(S.mwin, stat_x[k] - 30, stat_y[k], stat_x[k] + 4, stat_y[k] + 14);
    value(v, stat_x[k], stat_y[k], colour);
}

/* BP17: the stats that differ shown as they would be (phase 1: light green higher, light yellow lower) or as they are
 * (white) */
static void stats_show(void)
{
    u8 *r = x002_record(S.id[S.who]);
    s32 k, o;
    for (k = 0; k < STATS; k++) {
        o = r[R_STATS + k];
        if (S.pv_val[k] == o) continue;
        if (S.phase) stat_print(k, S.pv_val[k], S.pv_val[k] > o ? COL_UP : COL_DOWN);
        else stat_print(k, o, TEXT_WHITE);
    }
}

/* the preview ended: the stats as they are */
static void preview_end(void)
{
    if (S.pv && S.phase) {
        S.phase = 0;
        stats_show();
    }
    S.pv = 0;
}

/* the preview for the slot under the cursor: a bag item that may be put on, the record recomputed with it worn (X002
 * export 36, as X035's panel) and then copied back whole */
static void preview(void)
{
    s32 id = S.id[S.who], s = islot() - 2, hand, k;
    u8 *r = x002_record(id);
    preview_end();
    if (s < 0 || (hand = wearable(id, s)) < 0) return;
    for (k = 0; k < REC_BYTES; k++) rec_copy[k] = r[k];
    MEM16(r + R_WORN + 2 * hand) = MEM16(r + R_BAG + 2 * s);
    x002_recompute(id);
    for (k = 0; k < STATS; k++) S.pv_val[k] = r[R_STATS + k];
    for (k = 0; k < REC_BYTES; k++) r[k] = rec_copy[k];
    S.pv = 1;
    S.phase = 1;
    stats_show();
}

static void icur_place(void)
{
    s32 k = icon_of(islot());
    x003_cursor_move(S.mcur, MEMS16(S.icon[k] + 8) - 14, MEMS16(S.icon[k] + 10) - 15, CURSOR_COLOUR);
    S.pulse = MEMS16(S.mcur + 22);
    preview();
}

/* the item cursor out (the menu button on the grid), on the bag's first slot */
static void items_open(void)
{
    S.mcur = x003_cursor_new(S.mwin, 0, 28, 28, 0);
    if (!S.mcur) {
        s1st_sound(SE_REFUSE);
        return;
    }
    s1st_sound(SE_PICK);
    S.items = 1;
    S.icol = 1;
    S.irow = 0;
    icur_place();
}

static void items_close(void)
{
    preview_end();
    x003_cursor_free(S.mcur);
    S.mcur = 0;
    S.items = 0;
}

/* a frame of the item cursor: the directions over the worn items (column 0) and the bag (columns 1, 2), BP17's beat
 * (the cursor's pulse counter, X003's +22, restarting at 10 after 0: a 22-frame cycle), confirm a swap, cancel back to
 * the grid, Start the prompt. 1: the prompt's Yes */
static s32 items_frame(void)
{
    u16 pad = PAD_PRESS;
    s32 col = S.icol, row = S.irow, id = S.id[S.who], s, p;
    if (pad & PAD_LEFT) col--;
    else if (pad & PAD_RIGHT) col++;
    else if (pad & PAD_UP) row--;
    else if (pad & PAD_DOWN) row++;
    if ((col != S.icol || row != S.irow) && (u32)col <= 2 && (u32)row <= 1) {
        s1st_sound(SE_MOVE);
        S.icol = col;
        S.irow = row;
        icur_place();
    }
    p = MEMS16(S.mcur + 22);
    if (S.pv && p > S.pulse) {
        S.phase ^= 1;
        stats_show();
    }
    S.pulse = p;
    pad = PAD_EDGE;
    if (pad & PAD_START) {
        items_close();
        return prompt();
    }
    if (pad & (PAD_A | PAD_C)) {
        s = islot() - 2;
        if (s < 0 || wearable(id, s) < 0) {
            s1st_sound(SE_REFUSE);
            return 0;
        }
        p = MEMS16(x002_record(id) + R_BAG + 2 * s);
        x002_equip(id, s);
        s1st_sound(x002_item(p)[3] & 1 ? SE_CURSE : SE_PICK);
        member_draw(S.who);
        icur_place();
    } else if (pad & PAD_B) {
        s1st_sound(SE_REFUSE);
        items_close();
    }
    return 0;
}

/* ---- the screen ------------------------------------------------------------------------------------------------ */
/* the pad until the prompt's Yes: the cursor, a member chosen or taken out (the toggle: the confirm buttons that are
 * not the menu button, C by default; cancel takes out), a refusal for a locked member or one without HP, the prompt
 * for Start or a choice past the limit; the menu button (A by default) the item cursor (step 3) */
static void screen(void)
{
    u16 pad, toggle, cancel;
    s32 m;
    for (;;) {
        s1st_frame_wait(1);
        if (S.items) {
            if (items_frame()) return;
            continue;
        }
        pad = PAD_PRESS;
        if (pad & PAD_LEFT) cursor_move(0);
        else if (pad & PAD_RIGHT) cursor_move(1);
        else if (pad & PAD_UP) cursor_move(2);
        else if (pad & PAD_DOWN) cursor_move(3);
        pad = PAD_EDGE;
        toggle = PAD_C;
        cancel = PAD_B;
        m = S.row * COLS + S.col;
        if (pad & PAD_START) {
            if (prompt()) return;
        } else if ((pad & PAD_A) && S.mwin)
            items_open();
        else if ((pad & toggle) && !S.chosen[m]) {
            if (S.picks >= S.limit) {
                if (prompt()) return;       /* past the limit: the prompt, no error sound (BP4) */
            } else if (refused(m))
                s1st_sound(SE_REFUSE);      /* kept out by the story, or no HP (X012 would not deploy them) */
            else {
                s1st_sound(SE_PICK);
                pick(m);
                cell_colour(m);
            }
        } else if ((pad & (toggle | cancel)) && S.chosen[m]) {
            if (S.locked[m])
                s1st_sound(SE_REFUSE);
            else {
                s1st_sound(SE_PICK);
                unpick(m);
                cell_colour(m);
            }
        }
    }
}

void bprep_main(u32 bank, s32 file)
{
    const BprepTable *t = (const BprepTable *)BPREP_TABLE;
    u32 k = BPREP_NONE, before[JOBS_N];
    s32 i, j, n = 0, pic, grid = (bank & 3) != 3, up = 0;
    u8 *p = (u8 *)&S;
    for (i = 0; i < (s32)sizeof S; i++) p[i] = 0;              /* (the state is not loaded: it is whatever was there) */
    for (i = 0; i < CELLS; i++) S.hface[i] = -1;
    for (i = 0; i < ICONS; i++) S.hicon[i] = -1;
    s1st_load_wait();
    /* the PD (bank 3; BP11 is step 5's): the picture alone until a button, as step 1. Else no table for the force or
     * nobody in it: no screen */
    if (grid && !force_read()) return;
    for (i = 0; i < VREGS_BYTES / 2; i++) saved_regs[i] = VREG(2 * i);
    if (t->magic == BPREP_MAGIC && file) k = t->bank_pic[bank & 3];
    pic = k < t->n && k < BPREP_PICS_MAX;
    if (pic) {
        for (i = 0; i < BPREP_PIC_COLOURS; i++) saved_cram[2][i] = MEM16(BPREP_CRAM + 2 * i);
        file_idle(file);                /* (X002 has just read the overlay from it) */
        s1st_load_at(file, BPREP_BUF, t->pic[k].offset, t->pic[k].bytes);
        show(grid);
    } else {                            /* no picture (BP13): the back screen (and the windows) */
        VREG(R_BGON) = grid ? saved_regs[R_BGON / 2] & BGON_NBG1 : 0;
    }
    if (grid) {
        faces_load();
        icons_load();
        for (i = 0; i < JOBS_N; i++) before[i] = JOB_FN(i);
        x003_init(0);
        for (n = 0, i = 0; i < JOBS_N && n < 2; i++) {          /* its tasks: the jobs it added */
            for (j = 0; j < JOBS_N && before[j] != JOB_FN(i); j++);
            if (j == JOBS_N && JOB_FN(i)) S.tasks[n++] = JOB_FN(i);
        }
        up = grid_open();               /* (0: X003 out of windows or elements; never at a battle's load) */
        if (up && members_open()) {     /* (step 3; without its window: the grid alone) */
            colours_set();
            member_draw(0);
        }
    }
    s1st_fade_in(BPREP_FADE_MODE, BPREP_FADE_FRAMES);
    s1st_fade_wait();                   /* (a fade started before the last one ends starts from its target) */
    if (up) {
        screen();
        force_write();
    } else
        do s1st_frame_wait(1); while (!(PAD_EDGE & 0x0F00));   /* Start, A, C or B */
    s1st_fade_black(BPREP_FADE_MODE, BPREP_FADE_FRAMES);
    if (S.win) x003_window_close(S.win);                        /* its elements and cursors freed as the screen fades */
    if (S.mwin) x003_window_close(S.mwin);
    s1st_fade_wait();
    s1st_frame_wait(1);
    for (i = 0; i < CELLS; i++)
        if (S.hface[i] >= 0) s1st_tex_free(S.hface[i]);
    for (i = 0; i < ICONS; i++)
        if (S.hicon[i] >= 0) s1st_tex_free(S.hicon[i]);
    if (S.vblank) s1st_tex_free(S.hblank);
    colours_put_back();
    for (i = 0; i < n; i++) s1st_task_remove(S.tasks[i]);
    if (S.faces_ok) {
        for (i = 0; i < 256; i++) {
            MEM16(CRAM_PAL(PAL_FACES) + 2 * i) = saved_cram[0][i];
            MEM16(CRAM_PAL(PAL_FADED) + 2 * i) = saved_cram[1][i];
        }
        for (i = 0; i < 32; i++) MEM16(CRAM_PAL(PAL_GREY) + 2 * (GREY0 + i)) = saved_grey[i];
    }
    if (pic)
        for (i = 0; i < BPREP_PIC_COLOURS; i++) MEM16(BPREP_CRAM + 2 * i) = saved_cram[2][i];
    for (i = 0; i < VREGS_BYTES / 2; i++) VREG(2 * i) = saved_regs[i];
}
