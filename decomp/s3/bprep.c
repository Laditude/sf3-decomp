/* The battle preparation screen (switch OPT_BATTLE_PREP; decomp/include/battle_prep.h): an overlay of its own, linked at
 * 0x06078000 (the field's overlay slot) by tools/decomp/bprep_build.py, on the disc as _BPREP.BIN with its pictures.
 * X007 loads and calls it in x007_battle, after the battle's own opening (header slot 4: the pre-fight conversation) and
 * right before the deployment and the map's fade-in, with the screen black (13 Dec 2026, the owner: the screens "should come
 * right before the battle transition itself, after every scene before it is done"; X002 armed it at the battle's load:
 * battle_prep.h BPREP_ARMED). Until then X002's main loop called it in the battle's load, before the battle's module set
 * was read.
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
 * Step 4 (28 Nov 2026; the user's design of 26 Nov, BP16, BP18 A, BP19 B, round 48's BPS9 and BPS10, round 49): the
 * storage bar under the member window (the 2 x 8 mockup): the depot's kinds as X026's withdraw lists them, 10 a page, each
 * its icon and, above 1, its count at the icon's bottom-right corner (round 51, BPS24) in the game's small digits (BP14: about 66 % of the text). The items take two
 * presses (BPS9): A or C picks an item (the member's worn or carried one, or a depot kind: then the cursor goes to the
 * bag's first slot, the user's 26 Nov text), marked by a box when X003 has a cursor free, else blinking on the beat;
 * A or C on a second place swaps the two by the game's rules (a worn slot takes only what the member may wear there; the
 * depot refuses the key items, broken items and a full kind, x026_deposit; a cursed or stuck piece stays on). A worn
 * piece may go to an empty bag slot or the bar's empty cell after its kinds (BPS10). Down from the bag goes to the bar,
 * Up back; L / R and Left / Right past its ends turn its pages while the item cursor is out (BP16). Passing (BP19,
 * BPS9): Up from the top row with an item picked goes to the portraits, the member window following the cursor and the
 * giver's portrait marked; A or C drops the item into that member's bag, or with a full bag opens their items to pick
 * one in exchange (the field's give); then back in the giver's items. B steps back (the portraits to the giver, a pick
 * dropped, the cursor away).
 *
 * The text is X003's (resident): the text system set up here (X003 export 0: its windows, elements and its two tasks;
 * X007 sets it up again for the battle) and its two tasks taken out again as the screen leaves; the windows are NBG1
 * inside line window 0, so NBG1 stays on beside the picture. Memory (battle_prep.h): the overlay and its state
 * 0x06078000-0x0607FFFF over X012's tail (X007 reads X012 back after the call), the picture and then the FACE32 file at
 * 0x06080000 over X013 and into X014, a face decompressed at BUF in X015's place, ITEM_CG in X014's backdrop scratch;
 * battle_back below puts the battle set's X013-X015, VDP2 bank B1, palette 5 and the map's tail back as the screen leaves */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items (ids to BANK_ITEM_LAST) in the depot */
#include "battle_prep.h"
#include "snow_ground.h"     /* SNOW_ON_GROUND: the map read back as X002 read it (battle_back) */
#include "wide_classes.h"   /* CLS_REC: the member panel's class name (the PC's 16-bit classes; wfix 2 Dec 2026) */
#include "blacksmith.h"    /* OPT_BLACKSMITH: a tempered weapon's sparkle on its item icon (BS_SPARKLE, 1ST's HELPER) */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB, SPELL_NAME_MSG, SPELL_DESC_MSG */
#include "widescreen.h"    /* the PC's widescreen (W2): the screen at 4:3 with black side bars (WIDE_BARS) */

/* OPT_FIX_LEVEL_LABEL (options.h): the level label reads "L" as the engine's other windows do */
#if OPT_FIX_LEVEL_LABEL
#define LV_LOW "L"
#define LV_UP "L"
#else
#define LV_LOW "Lv"
#define LV_UP "LV"
#endif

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
#define x002_equip_slot     CALLF(0x0602A318, s32, (s32))          /* export 66: 0 weapon, 1 accessory, -1 not worn */
#define x002_depot_add      CALLF(0x0602A36C, s32, (s32))          /* export 73: a kind's depot count raised */
#define x002_depot_count    CALLF(0x0602A378, s32, (s32, s32))     /* export 74: (kind, 0) its depot count */
#define x002_depot_take     CALLF(0x0602A384, s32, (s32))          /* export 75: lowered */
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
#define x003_number_digits  CALLF(0x060368F0, void, (s32, s32, u8 *, s32, s32))   /* export 20: a number in the small
                                                                      digits (value, digits, window, x, y: 8 apart, 8 x 7) */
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
#define PAD_L               0x0008                  /* Saturn L and R (X018's config page: R the next page) */
#define PAD_R               0x0080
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
/* rounds 50-51 (BPS17's note "the text/items in the stat window are still shifted down some pixels"; BPS25 "it looks too
 * tight, we might as well just remove the Magic/Equip/Item headers and realign the magic/item icons to fit the space"):
 * the window's inside is 69 lines and a text row's ink spans y + 3 .. y + 14. Round 50 had every row 3 lines up (name at
 * -3, rows 14 apart from 12: the last row's ink ending on the inside's last line); now the name at -1 and the four stat
 * rows 13 apart from 14, so 2 lines free above the name and 1-2 under the last row */
#define TOP_Y               (-1)                    /* the name, class, level */
#define ROW(k)              (14 + 13 * (k))         /* the stats' rows */
#define L_LABEL             8                       /* HP, MP, MOV, EXP: labels at 8, values ending at 62 */
#define L_VALUE             62
#define R_LABEL             70                      /* ATK, DEF, AGL, LCK: at 70, ending at 130 */
#define R_VALUE             130
#define ICON_Y(r)           (28 + 26 * (r))         /* icon centres: two rows (24 high), the first under the name row's ink (to 13),
                                                       the second ending at line 66 (BPS25: no headings above them any more) */
#define SPELL_X(c)          (150 + 24 * (c))
#define WORN_X              208
#define BAG_X(c)            (248 + 26 * (c))
#define ICON_WORN           4                       /* the icon elements: 4 spells, 2 worn, 4 bag, the bar's 10 */
#define ICON_BAG            6
#define ICON_BAR            10
#define ICONS               20
/* the storage bar (step 4; round 49 A: under the member window, as the 2 x 8 mockup): 10 cells a page, the icons'
 * centres 28 apart, a count at its icon's bottom-right corner (the small digits' 8 x 7 from (x + 3, y + 3) each: n digits end at x + 8 n
 * + 3, the icon's right edge being its centre + 12) */
#define B_X                 160
#define B_Y                 192                     /* (frame 174-209) */
#define B_W                 293
#define B_H                 24
#define PAGE                10
#define BAR_X(c)            (20 + 28 * (c))
#define BAR_Y               12
#define COUNT_Y             14                      /* (the digits' ink y + 3 .. y + 9: ending on the icon's bottom edge, 24) */
/* the depot's last item id: the modules' BANK_ITEM_LAST. The overlay is built without OPT_SCENARIO_BANKS (banks.h's layer
 * symbols are not linked into it), so tools/decomp/banks_build.py, whose builds carry the scenarios' own items (ids
 * 300-317, X002's rows at BANK_ITEM_ROWS, the icon tables of 318), names them with -DBPREP_BANK_ITEMS=1 */
#ifndef BPREP_BANK_ITEMS
#define BPREP_BANK_ITEMS    0
#endif
#define DEPOT_LAST          (BPREP_BANK_ITEMS ? BANK_ITEM_FIRST + BANK_ITEM_ROWS_N - 1 : BANK_ITEM_LAST)
#ifdef PLATFORM_PC
#define KINDS_N             (ITEM_ID_LIMIT + 1)     /* (the PC's last item is known when the program runs: room for the most, every
                                                       id the item word holds and the end; a constant, where BANK_ITEM_ROWS_N follows
                                                       OPT_EXTENDED_ITEMS, a run-time flag on the PC: xit1, 21 Dec 2026) */
#else
#define KINDS_N             (DEPOT_LAST + 2)
#endif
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
    s16 fixed;                                      /* the battle's own start sets its members (prison_roster): nothing written */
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
    u32 zero[16];                                   /* the blank texture's 64 bytes of colour 0 (its source: see grid_open) */
    u32 tasks[2];                                   /* X003's two tasks as its set-up added them */
    s32 faces_ok;
    /* step 3: the member window and the item cursor (below the prompt) */
    u8 *mwin, *mcur;
    u8 *icon[ICONS];                                /* the icons' elements (the member window's 10, the bar's 10) */
    s16 hicon[ICONS];                               /* their textures (-1 none) */
    u32 vicon[ICONS];
    s32 icons_ok;                                   /* the menus module's icon tables are there */
    s16 who;                                        /* the member shown (index) */
    s16 items, icol, irow;                          /* the item cursor out; its column (0 worn, 1-2 bag) and row */
    s16 pv, phase, pulse;                           /* BP17: a preview; the new values shown; the cursor's pulse */
    u8 pv_val[STATS];                               /* the stats with the item on */
    s32 colours;                                    /* BP17's two colours set */
    /* step 4: the bar, the pick, passing */
    u8 *bwin, *pmark, *gmark;                       /* the bar's window; the picked item's box, the giver's portrait's */
    s16 bar, bcol, page;                            /* the item cursor on the bar; its cell; the bar's page */
    s16 pick, pwho, pslot;                          /* an item picked: its member (index; -1 the depot) and slot (0-5;
                                                       the depot: its place in kinds) */
    s16 giver, pass;                                /* the member whose items were open at the pick; choosing whom to */
    s16 blink, blink_on;                            /* the icon blinking for the pick (-1 none), shown */
    s16 nk;                                         /* the depot's kinds listed; the empty cell after them */
    s16 kinds[KINDS_N];
} S;

static void member_draw(s32 m);
static void marks_off(void);
static void marks(void);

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
 * error screen after 300 frames: ENGINE_NOTES "1ST's load job counts a read done"); X007 has just read this file's first
 * part. Only after a read with an address: a read-ahead's handle (1ST's part read with none, GFS access state 2) stays busy
 * until a read takes its sectors (battle_back) */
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
/* the battle's limit: the force's table's usable force slots as X012 deploys them (bprep_slots, battle_prep.h, which X007
 * counts with too), 0 when there is none */
static s32 battle_limit(s32 g)
{
    return bprep_slots(g);
}

/* BP8 / BP9 (the user, round 42: "Do each force in sequence"; second fronts "in main/secondary order, or order of 1/2/3"): a
 * battle's screens, one for each placement table X012 deploys (1-4, in that order: the forces 1 / 2 / 3, then the second
 * front), each as a screen of its own. The front in hand: g the group whose members it shows (game state +0x102 is set to
 * it while the screen is up), tbl its table (the limit), face the force whose FACE32 file shows them, main the battle's
 * first table (the story's locks are of that one), bench the second front of the battles where X012 takes table 4 from
 * the controlled force's benched members (front mode 2: S1's, S2 68's: the group's members are shown, those the first front took
 * faded and refused, the rest to choose from; the choice goes to the pick list only) */
static struct { s32 g, tbl, face, main, bench; } FR;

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

/* a member the story adds to the list, in id order: their place */
static s32 member_add(s32 *n, s32 id, u8 *on)
{
    s32 i, m;
    for (i = 0; i < *n && S.id[i] < id; i++);
    for (m = *n; m > i; m--) {
        S.id[m] = S.id[m - 1];
        on[m] = on[m - 1];
        S.out[m] = S.out[m - 1];
        S.forced[m] = S.forced[m - 1];
    }
    S.id[i] = id;
    on[i] = S.out[i] = S.forced[i] = 0;
    ++*n;
    return i;
}

/* S2 61, Saraband Prison (the one BPREP_LOCK_SKIP battle), with "Always": the scene before it moved the force's members but
 * Medion, Syntesis and Arthur to force 3, and the battle's own start (X1BTL221 slot 18) takes those of its list found active
 * there back, and slot 27 places every one, Arthur off the table. So the screen shows that roster, all of them fixed (their
 * equipment can be changed), and writes nothing of the force. (13 Dec 2026: slot 18 now runs before this screen, which X007
 * opens after the battle's opening: its members are back in the force already, so the first loop finds none in force 3 and
 * the second fixes them; the roster is the same) */
static void prison_roster(s32 *n, u8 *on)
{
    static const u8 back[] = {21, 23, 24, 25, 26, 28, 29, 30, 33, 34};
    s32 i, k;
    for (k = 0; k < (s32)sizeof back; k++)
        if (*n < MEMBERS_MAX && x002_nibble(back[k] * 4) == 3) on[member_add(n, back[k], on)] = 1;
    for (i = 0; i < *n; i++) {
        k = S.id[i];
        if ((k >= 20 && k <= 23) || k == 29) on[i] = 1;      /* (the start's second list: made active, reserve or not) */
        if (on[i] && hp(k) > 0) S.forced[i] = k == 35 ? BPREP_LOCK_GUEST : BPREP_LOCK_IN;
        else S.out[i] = 1;
    }
    S.limit++;                                      /* (Arthur, the 13th) */
    S.fixed = 1;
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
 * the screen writes it even if left as it opened. 0: no screen (no table for the force, nobody in it, a lock, or no more
 * members who could be deployed than the battle has slots: round 54, below) */
__attribute__((optimize("no-bit-tests")))   /* the locks' == chain as compares: a bit mask needs libgcc's variable shift */
static s32 force_read(void)
{
    const BprepTable *t = (const BprepTable *)BPREP_TABLE;
    u8 *gs = GS;
    s16 ids[MEMBERS_MAX + 2];
    u8 on[MEMBERS_MAX], plain[MEMBERS_MAX];
    s32 g = gs[0x102], b = MEMS16(gs + 0x18), nl, n, i, j, k, tl, best, bl, lv, ld, act, nf, fill;
    if (g < 1 || g > 4) return 0;
    nl = FR.main && t->magic == BPREP_MAGIC && t->version >= 2 ? t->nlocks : 0;
    S.limit = tl = battle_limit(FR.tbl);            /* (tl: the table's, for the game's own choice below) */
    /* (round 99, BPR4: the second front lists the whole group; those the first front took are shown faded and refused, S.out, so only the
     * members left over can be chosen, and there is no screen when they fit the second front's limit: nf below, they are deployed on their own) */
    n = x002_members(0, ids);
    if (S.limit <= 0 || n <= 0) return 0;
    if (n > MEMBERS_MAX) n = MEMBERS_MAX;
    for (act = 0, i = 0; i < n; i++) {
        S.id[i] = ids[i];
        on[i] = FR.bench ? !active(ids[i]) : active(ids[i]);
        act += on[i];
        S.out[i] = FR.bench && !on[i];
        S.forced[i] = 0;
    }
    for (j = 0; j < nl; j++) {
        if (!lock_holds(t, j, b)) continue;
        k = t->lock[j].kind;
        if (k == BPREP_LOCK_SKIP) {
            if (!BPREP_ALWAYS) return 0;
            prison_roster(&n, on);
            continue;
        }
        if (t->lock[j].limit) S.limit = t->lock[j].limit;
        if (k == BPREP_LOCK_GUEST) S.limit++;       /* (off the table's slots: the battle's own code places them) */
        for (i = 0; i < n && S.id[i] != t->lock[j].id; i++);
        if (i == n && k >= BPREP_LOCK_IN && n < MEMBERS_MAX) i = member_add(&n, t->lock[j].id, on);   /* the story adds them */
        if (i < n) {
            if (k == BPREP_LOCK_OUT) S.out[i] = 1;
            if (k >= BPREP_LOCK_IN) S.forced[i] = k;
        }
    }
    S.n = n;
    /* round 54 (the user): the screen opens only when more members could be deployed than the battle has slots (BP6's
     * exclusions above stay): those with HP, or made to fight by the story, less those it keeps out (BPS17); the limit is
     * the locks' (S1 25's 11, a guest's extra place) */
    for (nf = 0, i = 0; i < n; i++) nf += S.forced[i] || (hp(S.id[i]) > 0 && !S.out[i]);
    if (nf <= S.limit && !(BPREP_ALWAYS && nf)) return 0;
    if (OPT(RESERVES_ALWAYS) && !FR.bench && act > S.limit) {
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
    /* (13 Dec 2026, the owner: the screen "should include them up to the 12 limit") the room the game's own choice leaves (an
     * active member without HP: a fallen one stays active at 0 HP until raised, X002 export 65; one the story keeps out; a
     * limit above the last battle's) goes to the members who joined since the last battle's deployment and found the active
     * force full: X002 export 23 put them in the reserve and marked them (battle_prep.h BPREP_JOINED). With HP and not kept
     * out, in id order, up to the limit as counted above (the story's members and a guest's place kept). Those the player or
     * the game benched stay out; the opening then differs from the game's own, so it is written */
    if (!FR.bench && !S.fixed)
        for (i = 0; i < n && fill + nf < S.limit; i++)
            if (!S.chosen[i] && !S.out[i] && hp(S.id[i]) > 0 && x002_record(S.id[i])[0x98] == BPREP_JOINED) {
                fill++;
                pick(i);
                S.adjusted = 1;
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
    u8 *gs = GS, *pk = (u8 *)BPREP_PICKS, *q;
    s32 i, k, g = gs[0x102], n = 0, room;
    if (S.fixed || (!changed() && !S.adjusted)) return;
    if (!FR.bench)
        for (i = 0; i < S.n; i++)                   /* (a member the story adds joins force g) */
            x002_nibble_set(S.id[i] * 4, S.chosen[i] ? g : g | 8);
    /* the pick list: a record {table, n, n ids} for each screen that wrote one (BPREP_PICKS_AREA bytes from +2, the next
     * record's table byte 0 or the area's end ends them; the picks that don't fit are left out: the id order then) */
    if (MEM16(pk) != BPREP_PICKS_MAGIC) {
        pk[2] = 0;
        MEM16(pk) = BPREP_PICKS_MAGIC;
    }
    for (q = pk + 2; q < pk + 2 + BPREP_PICKS_AREA - 1 && *q; q += 2 + q[1]);
    room = pk + 2 + BPREP_PICKS_AREA - (q + 2);              /* (the ids' room: what is left after the record's two bytes) */
    if (q >= pk + 2 + BPREP_PICKS_AREA - 1 || room < 1) return;
    for (k = 1; k <= S.picks; k++)                  /* the picks in their order, the story's guests after them */
        for (i = 0; i < S.n; i++)
            if (S.chosen[i] == k && S.forced[i] != BPREP_LOCK_GUEST && n < room) q[2 + n++] = S.id[i];
    for (i = 0; i < S.n; i++)
        if (S.chosen[i] && S.forced[i] == BPREP_LOCK_GUEST && n < room) q[2 + n++] = S.id[i];
    q[0] = FR.tbl;
    q[1] = n;
    if (q + 2 + n < pk + 2 + BPREP_PICKS_AREA) q[2 + n] = 0;
}

/* ---- the faces and the grid ------------------------------------------------------------------------------------ */
/* the force's FACE32 file (A, B, C by the force, as X026) at FACE_FILE, its palette into palette 1 and at half
 * brightness into palette 2 (both saved first); BPS7's greys: each colour's grey level (its luminance, 0.62 of it as the
 * study's mockup greyed the portraits) and 32 greys in palette 3 from GREY0 (saved first) */
static void faces_load(void)
{
    s32 g = FR.face, i, l;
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
    /* the blank texture's colour 0 copied from S.zero, which stays where it is. Not s1st_tex_set's source -1 (zeroes): that
     * fill is an SCU DMA that holds its source, a word on tex_set's own stack, and the DMA is not over when tex_set returns
     * (sgl_scu_dma starts it and goes on; the frame interrupt's own copies can also turn the fill into a copy, the race
     * 1st_sgl5.c keeps): the stack under it is written again, and the 8 x 8 texture every empty place draws came out as
     * whatever was there (round 54: a small icon in each empty portrait, spell, equipment, item and storage place) */
    S.vblank = s1st_tex_set(S.hblank, 8, 8, 2, (u32)S.zero, 64);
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

/* the cursor on (row, col), the rows shown scrolled by one when it leaves them (the pick's marks taken away first: the
 * arrows have X003's cursors before them) */
static void grid_at(s32 row, s32 col)
{
    s32 top = S.top;
    if (row < top) top = row;
    else if (row >= top + ROWS) top = row - ROWS + 1;
    S.col = col;
    S.row = row;
    if (top != S.top) {
        S.top = top;
        marks_off();
        cells_draw();
        arrows();
    }
    cursor_place();
}

/* the cursor moved (0 left, 1 right, 2 up, 3 down) over the members' cells: Up and Down a row, the rows shown scrolled by
 * one when it leaves them (round 48, BPS15: vertical scrolling, no pages); onto a short last row: its last member. Left
 * and Right along the row, and past its ends (round 50, BPS19 B) to the previous row's last member or the next row's
 * first (only the last row can be short), scrolling as needed; the list's two ends stop. The member window follows it
 * (while passing too: step 4) */
static void cursor_move(s32 dir)
{
    s32 col = S.col, row = S.row;
    if (dir == 0) {
        if (--col < 0) {
            if (!row--) return;
            col = COLS - 1;
        }
    } else if (dir == 1) {
        if (++col >= COLS || row * COLS + col >= S.n) {
            if (++row >= S.rows) return;
            col = 0;
        }
    } else if (dir == 2) {
        if (--row < 0) return;
    } else if (++row >= S.rows)
        return;
    if (row * COLS + col >= S.n) col = S.n - 1 - row * COLS;
    s1st_sound(SE_MOVE);
    grid_at(row, col);
    if (S.mwin) member_draw(row * COLS + col);
    if (S.pass) marks();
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
            PC_ICON_TEX(BUF + (k >> 1) * 0x600 + (k & 1) * 0x300, 32, 24);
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

/* icon elements first..first + n - 1 in window w (as X026's STATE_CMDS: 24 x 24, mode 0xA0, colour 0x2000) at their
 * places: the member window's 4 spells, 2 worn items, 4 bag items; the bar's 10 cells. A texture left from before is
 * freed first (step 3 dropped them when the window opened again after the prompt: their VRAM stayed taken) */
static s32 icons_new(u8 *w, s32 first, s32 n)
{
    s32 k, j;
    u8 *e;
    for (k = first; k < first + n; k++) {
        if (S.hicon[k] >= 0) s1st_tex_free(S.hicon[k]);
        S.hicon[k] = -1;
        e = S.icon[k] = x003_elem_new();
        if (!e) return 0;
        j = k - ICON_BAG;
        MEM16(e + 8) = k < ICON_WORN ? SPELL_X(k & 1) : k < ICON_BAG ? WORN_X : k < ICON_BAR ? BAG_X(j & 1)
                                                                                                 : BAR_X(k - ICON_BAR);
        MEM16(e + 10) = k < ICON_WORN ? ICON_Y(k >> 1) : k < ICON_BAG ? ICON_Y(k - ICON_WORN) : k < ICON_BAR ? ICON_Y(j >> 1)
                                                                                                             : BAR_Y;
        MEM32(e + 12) = 0xFFFF;
        MEM16(e + 16) = 2;
        MEM16(e + 44) = 0;
        cell_pic(e, S.vblank, 0x108, 0xA0, 0x2000);
        x003_elem_attach(w, e, 2);
    }
    return 1;
}

/* the member window and the bar under it closed (their elements and cursors freed) */
static void windows_close(void)
{
    if (S.mwin) x003_window_close(S.mwin);
    if (S.bwin) x003_window_close(S.bwin);
    S.mwin = S.bwin = 0;
}

/* the member window (step 3) and the storage bar under it (step 4): X003's windows and their icon elements; both or
 * neither */
static s32 members_open(void)
{
    S.mwin = x003_window_open(M_X, M_Y, M_W, M_H, 0);
    S.bwin = x003_window_open(B_X, B_Y, B_W, B_H, 0);
    if (S.mwin && S.bwin && icons_new(S.mwin, 0, ICON_BAR) && icons_new(S.bwin, ICON_BAR, PAGE)) return 1;
    windows_close();
    return 0;
}

/* icon k shown (its picture) or not (nothing: the pick's blink, an empty place) */
static void icon_show(s32 k, s32 on)
{
    if (on && S.hicon[k] >= 0) cell_pic(S.icon[k], S.vicon[k], 0x318, 0xA0, 0x2000);
    else cell_pic(S.icon[k], S.vblank, 0x108, 0xA0, 0x2000);
}

/* icon k's picture from src (word-LZSS in ITEM_CG; 0 none), with the broken mark for an item word with bit 14 (data word 3's
 * second 8 x 8 at row 16, column 16, as x026_broken_mark) and (OPT_BLACKSMITH) a tempered one's sparkle top left; word 0 for
 * a spell or a depot kind */
static void icon_set(s32 k, u32 src, s32 word)
{
    s32 j;
    u8 *d;
    if (S.hicon[k] >= 0) s1st_tex_free(S.hicon[k]);
    S.hicon[k] = -1;
    if (src) {
        s1st_decompress(src, BUF);
        if (word & 0x4000) {
            s1st_decompress(MENU_DOTS, BUF + 0x800);
            for (d = (u8 *)(BUF + 0x190), j = 0; j < 64; j++) d[(j >> 3) * 24 + (j & 7)] = MEM8(BUF + 0x800 + 64 + j);
        }
#if OPT_BLACKSMITH
        BS_SPARKLE(BUF, word, ITEM_CG);         /* a tempered weapon's sparkle top left (blacksmith.h; round 93 BS16) */
#endif
        S.hicon[k] = s1st_handle_alloc();
        PC_ICON_TEX(BUF, 24, 24);
        S.vicon[k] = s1st_tex_set(S.hicon[k], 24, 24, 2, BUF, 64);
        if (!S.vicon[k]) {
            s1st_tex_free(S.hicon[k]);
            S.hicon[k] = -1;
        }
    }
    icon_show(k, 1);
}

/* an item word's icon in ITEM_CG (the items' table, data word 5), 0 none */
static u32 item_src(s32 v)
{
    return (v & ITEM_ID_MASK) && S.icons_ok ? ITEM_CG + ((const u32 *)MENU_ITEM_ICONS)[v & ITEM_ID_MASK] : 0;
}

/* the member's icons: its four spells (record +0x24, the spells' icons), the worn items and the bag (+0x2C-+0x37, one
 * after another; the broken mark on bit 14); none: nothing */
static void icons_draw(u8 *r)
{
    s32 k, v;
    for (k = 0; k < ICON_BAR; k++)
        if (k < ICON_WORN) {
            v = r[R_SPELLS + 2 * k];
            icon_set(k, v && S.icons_ok ? SPELL_CG + SPELL_ICON_TAB(MENU_SPELL_ICONS)[v] : 0, 0);
        } else {
            v = MEMS16(r + R_WORN + 2 * (k - ICON_WORN));
            icon_set(k, item_src(v), v);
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
    x003_text_at(0x137, S.mwin, 4, TOP_Y);
    x003_colour(COL_CLASS);
    x003_text_at(0x19F + CLS_REC(r), S.mwin, 92, TOP_Y);
    x003_colour(COL_NAME);
    x003_string(LV_LOW, S.mwin, 196, TOP_Y);
    value(r[R_LEVEL], 232, TOP_Y, COL_NAME);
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
    icons_draw(r);
}

/* ---- the storage bar (step 4) ---------------------------------------------------------------------------------- */
/* the depot's kinds as X026's withdraw lists them (x026_depot_count): the equipment held, by its row's kind byte (+2;
 * equal ones in id order, as x026_sort's merge), then the other items in id order; S.nk of them */
static void kinds_list(void)
{
    s32 k, n = 0, e, i;
    for (e = 1; e >= 0; e--)
        for (k = 0; k <= DEPOT_LAST; k++) {
            if ((x002_equip_slot(k) >= 0) != e || !x002_depot_count(k, 0)) continue;
            for (i = n++; e && i > 0 && x002_item(S.kinds[i - 1])[2] > x002_item(k)[2]; i--) S.kinds[i] = S.kinds[i - 1];
            S.kinds[i] = k;
        }
    S.nk = n;
}

/* the bar's page: its kinds' icons (the cells after the last kind empty, the first of them the place an item is stored
 * without one taken: BPS10), a count above 1 at its icon's bottom-right in the small digits (round 49: none for 1) */
static void bar_draw(void)
{
    s32 c, v, n;
    x003_window_clear(S.bwin);
    for (c = 0; c < PAGE; c++) {
        v = S.page * PAGE + c < S.nk ? S.kinds[S.page * PAGE + c] : 0;
        icon_set(ICON_BAR + c, item_src(v), 0);
        n = v ? x002_depot_count(v, 0) : 0;
        if (n > 1) x003_number_digits(n, 0, S.bwin, BAR_X(c) + 9 - (n > 9 ? 16 : 8), COUNT_Y);   /* (0: its digits alone;
                                                                      n gives n + 1 characters, a space first) */
    }
}

/* the prompt (above) in the member window's and the bar's place: both closed under it (X003's bodies are see-through),
 * opened again for the member after No. 1 yes */
static s32 prompt(void)
{
    s32 had = S.mwin != 0, i;
    if (!S.picks)
        for (i = 0; i < S.n; i++)
            if (!refused(i)) {              /* (12 Dec 2026, the review) nobody chosen though someone could be: a battle with no one on the
                                             * player's side has no leader to lose and no way to end (the Premium Disc's, nobody locked) */
                s1st_sound(SE_REFUSE);
                return 0;
            }
    windows_close();
    if (ready()) return 1;
    if (had && members_open()) {
        member_draw(S.who);
        bar_draw();
    }
    return 0;
}

/* ---- the items: the item cursor (step 3), two presses, the bar, passing (step 4) ------------------------------------ */
/* a place: a member's slot (m its index; s 0 the weapon, 1 the accessory, 2-5 the bag) or the depot's (m -1; s its
 * place on the bar: a kind, or S.nk the empty cell) */
static s16 *word_of(s32 m, s32 s)
{
    return (s16 *)(x002_record(S.id[m]) + R_WORN + 2 * s);
}

static s32 item_at(s32 m, s32 s)
{
    if (m < 0) return s < S.nk ? S.kinds[s] : 0;
    return *word_of(m, s);
}

/* may item word v leave (m, s): not a cursed (row +3 bit 0) or stuck (bit 3) piece worn (x008_equip_ask, x026_deposit) */
static s32 leaves(s32 m, s32 s, s32 v)
{
    return m < 0 || s > 1 || !v || !(x002_item(v)[3] & 9);
}

/* may item word v come into (m, s) from member f (-1 the depot), out going from there: the depot not the key items
 * 0x100 and 0x12A, a broken item, a kind it holds its most of (9, 99 for row +3 bit 7) unless out is the same kind
 * (x026_deposit, x026_depot_full); a worn slot only what is worn there (X002 export 66) and the member may wear (export
 * 42: x008_equip_ask's rules); another member not the key item 0x100 (x008_item_give) */
static s32 fits(s32 m, s32 s, s32 v, s32 out, s32 f)
{
    s32 k = v & ITEM_ID_MASK;
    if (!v) return 1;
    if (m < 0)
        return k != 0x100 && k != 0x12A && !(v & 0x4000)
#ifdef PLATFORM_PC
            && (k == (out & ITEM_ID_MASK) || x002_depot_count(k, 0) < (x002_item(k)[3] & 0x80 ? 99 : PC_DEPOT_MOST));   /* (P1b A: X026's rule,
                                                                      x026_depot_full) */
#else
            && (k == (out & ITEM_ID_MASK) || x002_depot_count(k, 0) < (x002_item(k)[3] & 0x80 ? 99 : 9));
#endif
    if (f >= 0 && f != m && k == 0x100) return 0;
    return s > 1 || (x002_equip_slot(k) == s && !x002_can_equip(S.id[m], k));
}

/* v into (m, s) in place of out: the depot's counts (X002 exports 75 and 73), or the record's word */
static void put(s32 m, s32 s, s32 out, s32 v)
{
    if (m >= 0) {
        *word_of(m, s) = v;
        return;
    }
    if (out) x002_depot_take(out & ITEM_ID_MASK);
    if (v) x002_depot_add(v & ITEM_ID_MASK);
}

/* a member's bag closed up (as X002 export 46) and its stats recomputed (export 36) */
static void tidy(s32 m)
{
    s16 *b;
    s32 i, n = 0;
    if (m < 0) return;
    b = word_of(m, 2);
    for (i = 0; i < 4; i++)
        if (b[i]) b[n++] = b[i];
    while (n < 4) b[n++] = 0;
    x002_recompute(S.id[m]);
}

/* BPS9's second press: the items at (am, as) and (bm, bs) exchanged, either one may be empty; 0 refused (nothing to
 * move, two depot places, a rule above), else its sound: the curse sound 0x104 for a cursed piece put on
 * (x008_equip_ask), else 0x201 */
static s32 swap(s32 am, s32 as, s32 bm, s32 bs)
{
    s32 x = item_at(am, as), y = item_at(bm, bs);
    if ((!x && !y) || (am < 0 && bm < 0) || !leaves(am, as, x) || !leaves(bm, bs, y) || !fits(bm, bs, x, y, am)
        || !fits(am, as, y, x, bm))
        return 0;
    put(am, as, x, y);
    put(bm, bs, y, x);
    tidy(am);
    tidy(bm);
    return (am >= 0 && as < 2 && y && (x002_item(y)[3] & 1)) || (bm >= 0 && bs < 2 && x && (x002_item(x)[3] & 1))
               ? SE_CURSE : SE_PICK;
}

/* the slot under the item cursor: 0 the weapon, 1 the accessory, 2-5 the bag */
static s32 islot(void)
{
    return S.icol ? 2 + 2 * S.irow + S.icol - 1 : S.irow;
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

/* what A or C here would put on the member shown (BP17), *pv the item: its hand, -1 nothing. Without a pick (step 3) an
 * item of the bag that may be put on; with one, the picked item onto the worn slot here, or the item here onto the
 * picked worn slot */
static s32 incoming(s32 *pv)
{
    s32 m = S.bar ? -1 : S.who, s = S.bar ? S.page * PAGE + S.bcol : islot(), v, h;
    if (!S.pick) {
        if (m < 0 || s < 2) return -1;
        v = item_at(m, s);
        h = v ? x002_equip_slot(v & ITEM_ID_MASK) : -1;
    } else if (m >= 0 && s < 2 && (S.pwho != m || S.pslot != s)) {
        v = item_at(S.pwho, S.pslot);
        h = s;
    } else if (S.pwho == S.who && S.pslot < 2) {
        v = item_at(m, s);
        h = S.pslot;
    } else
        return -1;
    if (h < 0 || !v || !fits(S.who, h, v, 0, S.who) || !leaves(S.who, h, item_at(S.who, h))) return -1;
    *pv = v;
    return h;
}

/* the preview for the place under the cursor: the record recomputed with the item worn (X002 export 36, as X035's panel)
 * and then copied back whole */
static void preview(void)
{
    s32 id = S.id[S.who], hand, k, v;
    u8 *r = x002_record(id);
    preview_end();
    if (!S.items || (hand = incoming(&v)) < 0) return;
    for (k = 0; k < REC_BYTES; k++) rec_copy[k] = r[k];
    MEM16(r + R_WORN + 2 * hand) = v;
    x002_recompute(id);
    for (k = 0; k < STATS; k++) S.pv_val[k] = r[R_STATS + k];
    for (k = 0; k < REC_BYTES; k++) r[k] = rec_copy[k];
    S.pv = 1;
    S.phase = 1;
    stats_show();
}

/* the pick's marks taken away (the blinking icon shown) */
static void marks_off(void)
{
    x003_cursor_free(S.pmark);
    x003_cursor_free(S.gmark);
    S.pmark = S.gmark = 0;
    if (S.blink >= 0) icon_show(S.blink, 1);
    S.blink = -1;
}

/* BPS9's marks, after the cursors that move have theirs: the giver's portrait while another member is shown (a box 2
 * smaller, as X026's transfer marks its first pick); the picked item's icon where it is shown (the member window while
 * its member is shown, the bar while its cell is on the page): a box round it when X003 has a cursor free, else the icon
 * blinking on the beat */
static void marks(void)
{
    s32 k = -1, r;
    marks_off();
    if (!S.pick) return;
    r = (S.giver >> 3) - S.top;
    if (S.who != S.giver && (u32)r < ROWS && (S.gmark = x003_cursor_new(S.win, 0, CELL_W - 2, CELL_W - 2, 0)))
        x003_cursor_move(S.gmark, 3 + (S.giver & 7) * CELL_W, r * CELL_H, CURSOR_COLOUR);
    if (S.pwho < 0) {
        r = S.pslot - S.page * PAGE;
        if ((u32)r < PAGE) k = ICON_BAR + r;
    } else if (S.pwho == S.who)
        k = ICON_WORN + S.pslot;
    if (k < 0) return;
    if ((S.pmark = x003_cursor_new(k < ICON_BAR ? S.mwin : S.bwin, 0, 26, 26, 0)))
        x003_cursor_move(S.pmark, MEMS16(S.icon[k] + 8) - 13, MEMS16(S.icon[k] + 10) - 14, CURSOR_COLOUR);
    else {
        S.blink = k;
        S.blink_on = 1;
    }
}

/* the beat (BP17, BPS9): the moving cursor's pulse (X003's +22: 15 after a move, then 10..0 every other frame) wrapped */
static s32 beat(void)
{
    u8 *c = S.items ? S.mcur : S.cursor;
    s32 p = c ? MEMS16(c + 22) : 0, b = p > S.pulse;
    S.pulse = p;
    return b;
}

/* the item cursor on the place under it (the member window's slots, the bar's cell: X003's cursors are a window's, so
 * it is made again in the other one), BP17's preview there, the marks */
static void icur_place(void)
{
    s32 k = S.bar ? ICON_BAR + S.bcol : ICON_WORN + islot();
    u8 *w = S.bar ? S.bwin : S.mwin;
    marks_off();
    if (S.mcur && MEM32(S.mcur) != (u32)w) {
        x003_cursor_free(S.mcur);
        S.mcur = 0;
    }
    if (!S.mcur) S.mcur = x003_cursor_new(w, 0, 28, 28, 0);
    if (S.mcur) {
        x003_cursor_move(S.mcur, MEMS16(S.icon[k] + 8) - 14, MEMS16(S.icon[k] + 10) - 15, CURSOR_COLOUR);
        S.pulse = MEMS16(S.mcur + 22);
    }
    preview();
    marks();
}

/* the item cursor out on the shown member's slot s (0-5) */
static void items_at(s32 s)
{
    S.items = 1;
    S.bar = 0;
    S.icol = s < 2 ? 0 : 1 + ((s - 2) & 1);
    S.irow = s < 2 ? s : (s - 2) >> 1;
    icur_place();
}

/* the item cursor out (A on the portraits), on the bag's first slot */
static void items_open(void)
{
    S.pick = 0;
    items_at(2);
    s1st_sound(S.mcur ? SE_PICK : SE_REFUSE);
    if (!S.mcur) S.items = 0;
}

/* the item cursor away: the pick dropped, the marks, the preview */
static void items_close(void)
{
    preview_end();
    S.pick = S.pass = S.items = 0;
    marks_off();
    x003_cursor_free(S.mcur);
    S.mcur = 0;
}

/* choosing whom to pass the picked item to (BP19, BPS9): the item cursor away, the portraits' cursor moving with the
 * member window following it, the giver's portrait marked */
static void pass_open(void)
{
    preview_end();
    marks_off();
    x003_cursor_free(S.mcur);
    S.mcur = 0;
    S.items = 0;
    S.pass = 1;
    marks();
}

/* back in the giver's items (the giver stays selected until B, BPS9): the portraits' cursor and the member window on
 * the giver, the item cursor on slot s */
static void giver_back(s32 s)
{
    S.pass = 0;
    marks_off();
    grid_at(S.giver >> 3, S.giver & 7);
    member_draw(S.giver);
    items_at(s);
}

/* after BPS9's second press: refused (0x202), or its sound, the depot listed again (the bar's page and cell kept where
 * they still are), the bar and the member window drawn again, the pick dropped; after a pass back in the giver's items
 * on the slot it came from */
static void done(s32 snd)
{
    s32 s = S.pwho < 0 ? 2 : S.pslot;
    if (!snd) {
        s1st_sound(SE_REFUSE);
        return;
    }
    s1st_sound(snd);
    S.pick = 0;
    kinds_list();
    while (S.page && S.page * PAGE > S.nk) S.page--;
    if (S.page * PAGE + S.bcol > S.nk) S.bcol = S.nk - S.page * PAGE;
    bar_draw();
    if (S.pass || S.who != S.giver) giver_back(s);
    else {
        member_draw(S.who);
        icur_place();
    }
}

/* a frame of the item cursor: Left / Right / Up / Down over the worn items (column 0) and the bag (1, 2), Down from the
 * bag's second row to the bar and Up back; on the bar Left / Right, past its ends the page before or after, and L / R
 * its pages (BP16: while the item cursor is out); Up from the top row with an item picked: the portraits (passing,
 * BP19). A or C picks the item there (a depot kind: the cursor to the bag's first slot), or the picked one again drops
 * the pick, or another place swaps the two; B: back to the portraits (another member's items, opened for an exchange),
 * the pick dropped, or the cursor away; Start the prompt. 1: the prompt's Yes */
static s32 items_frame(void)
{
    u16 pad = PAD_PRESS;
    s32 col = S.icol, row = S.irow, bar = S.bar, bc = S.bcol, pg = S.page, m, s;
    if (pad & PAD_L) pg--;
    else if (pad & PAD_R) pg++;
    else if (pad & PAD_LEFT) {
        if (bar) bc--;
        else col--;
    } else if (pad & PAD_RIGHT) {
        if (bar) bc++;
        else col++;
    } else if (pad & PAD_UP) {
        if (bar) bar = 0;
        else row--;
    } else if (pad & PAD_DOWN) {
        if (row) bar = 1;
        else row++;
    }
    if (row < 0) {
        if (S.pick && S.who == S.giver) {
            s1st_sound(SE_MOVE);
            pass_open();
        }
        return 0;
    }
    if ((u32)col > 2) col = S.icol;
    if (bc < 0) {
        bc = PAGE - 1;
        pg--;
    } else if (bc >= PAGE) {
        bc = 0;
        pg++;
    }
    if (pg < 0 || pg * PAGE > S.nk) {               /* no page that way */
        pg = S.page;
        bc = S.bcol;
    }
    if (pg * PAGE + bc > S.nk) bc = pg == S.page && bar == S.bar ? S.bcol : S.nk - pg * PAGE;
    if (col != S.icol || row != S.irow || bar != S.bar || bc != S.bcol || pg != S.page) {
        s1st_sound(SE_MOVE);
        S.icol = col;
        S.irow = row;
        S.bar = bar;
        S.bcol = bc;
        if (pg != S.page) {
            S.page = pg;
            bar_draw();
        }
        icur_place();
    }
    pad = PAD_EDGE;
    if (pad & PAD_START) {
        items_close();
        return prompt();
    }
    m = S.bar ? -1 : S.who;
    s = S.bar ? S.page * PAGE + S.bcol : islot();
    if (pad & (PAD_A | PAD_C)) {
        if (S.pick && (S.pwho != m || S.pslot != s))
            done(swap(S.pwho, S.pslot, m, s));
        else if (S.pick || !item_at(m, s)) {        /* the picked one again: dropped; nothing to pick */
            s1st_sound(SE_REFUSE);
            S.pick = 0;
            icur_place();
        } else {
            s1st_sound(SE_PICK);
            S.pick = 1;
            S.pwho = m;
            S.pslot = s;
            S.giver = S.who;
            if (S.bar) items_at(2);                 /* the user: a depot item picked puts the cursor on the bag's first */
            else icur_place();
        }
    } else if (pad & PAD_B) {
        s1st_sound(SE_REFUSE);
        if (S.pick && S.who != S.giver) pass_open();
        else if (S.pick) {
            S.pick = 0;
            icur_place();
        } else
            items_close();
    }
    return 0;
}

/* a frame of choosing whom to pass to: the portraits' cursor as on the grid; A or C gives the picked item to the member
 * under it: into the bag's first free slot (BPS9: it "would drop into the selected characters inventory"), or with a
 * full bag their item cursor opens to pick one of theirs in exchange (the field's give, x008_item_give); B back to the
 * giver's items (the pick kept); Start the prompt. 1: the prompt's Yes */
static s32 pass_frame(void)
{
    u16 pad = PAD_PRESS;
    s32 m, s;
    if (pad & PAD_LEFT) cursor_move(0);
    else if (pad & PAD_RIGHT) cursor_move(1);
    else if (pad & PAD_UP) cursor_move(2);
    else if (pad & PAD_DOWN) cursor_move(3);
    pad = PAD_EDGE;
    if (pad & PAD_START) {
        items_close();
        return prompt();
    }
    if (pad & PAD_B) {
        s1st_sound(SE_REFUSE);
        giver_back(S.pwho < 0 ? 2 : S.pslot);
    } else if (pad & (PAD_A | PAD_C)) {
        m = S.row * COLS + S.col;
        for (s = 2; s < 6 && *word_of(m, s); s++);
        if (s < 6) done(swap(S.pwho, S.pslot, m, s));
        else {
            s1st_sound(SE_PICK);
            S.pass = 0;
            items_at(2);
        }
    }
    return 0;
}

/* ---- the screen ------------------------------------------------------------------------------------------------ */
/* the pad until the prompt's Yes: the cursor, a member chosen or taken out (the toggle: the confirm buttons that are
 * not the menu button, C by default; cancel takes out), a refusal for a locked member or one without HP, the prompt
 * for Start or a choice past the limit; the menu button (A by default) the item cursor (step 3), passing (step 4). On
 * the beat BP17's values and the pick's blink alternate */
static void screen(void)
{
    u16 pad, toggle, cancel;
    s32 m;
    for (;;) {
        s1st_frame_wait(1);
        if (beat()) {
            if (S.pv) {
                S.phase ^= 1;
                stats_show();
            }
            if (S.blink >= 0) icon_show(S.blink, S.blink_on ^= 1);
        }
        if (S.items || S.pass) {
            if (S.items ? items_frame() : pass_frame()) return;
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

static s32 front_run(u32 bank, s32 file)       /* 0: no screen (nothing outside the overlay's own place touched) */
{
    const BprepTable *t = (const BprepTable *)BPREP_TABLE;
    u32 k = BPREP_NONE, before[JOBS_N];
    s32 i, j, n = 0, pic, grid = 1, up = 0;
    u8 *p = (u8 *)&S;
    for (i = 0; i < (s32)sizeof S; i++) p[i] = 0;              /* (the state is not loaded: it is whatever was there) */
    for (i = 0; i < CELLS; i++) S.hface[i] = -1;
    for (i = 0; i < ICONS; i++) S.hicon[i] = -1;
    S.blink = -1;
    s1st_load_wait();
    /* BP11 (the user, round 42: "Use the new design for PD, and ask before each battle unless holding start to skip"): the
     * PD (bank 3) has the screen as the scenarios (it was the picture alone until a button, steps 1-4). No table for the
     * force or nobody in it: no screen */
    if (grid && !force_read()) return 0;
    for (i = 0; i < VREGS_BYTES / 2; i++) saved_regs[i] = VREG(2 * i);
    WIDE_BARS(1);                       /* (W2, the PC: NBG0's picture, or the back screen, is 320 wide: side bars) */
    if (t->magic == BPREP_MAGIC && file) k = t->bank_pic[bank & 3];
    pic = k < t->n && k < BPREP_PICS_MAX;
    if (pic) {
        u32 at = t->pic[k].offset;
        if (t->version >= 3 && t->film_n > 1) {      /* the film's frames (BP21 A): the battle's number modulo their count */
            s32 b = MEMS16(GS + 0x18);
            s32 m = b - t->film_first;
            while (b >= t->film_n) b -= t->film_n;
            if (b < 0) b = 0;
            if (m >= 0 && m < t->film_len && m < BPREP_FILM_MAP_MAX && t->film_map[m] < t->film_n) b = t->film_map[m];   /* the sheet's choice (BP21) */
            at += (BPREP_FILM_PICK ? 0 : b) * BPREP_PIC_STRIDE;
        }
        for (i = 0; i < BPREP_PIC_COLOURS; i++) saved_cram[2][i] = MEM16(BPREP_CRAM + 2 * i);
        file_idle(file);                /* (X007 has just read the overlay from it) */
        s1st_load_at(file, BPREP_BUF, at, t->pic[k].bytes);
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
        if (up && members_open()) {     /* (steps 3, 4; without the windows: the grid alone) */
            colours_set();
            member_draw(0);
            kinds_list();
            bar_draw();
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
    windows_close();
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
    WIDE_BARS(0);
    return 1;
}

/* (13 Dec 2026) the battle set as x007_battle left it before the screen (it runs after the battle's opening, the set in):
 * X013, X014 and X015 read again (the picture, the FACE32 file and BUF lay over them; X007 reads them again itself after
 * its menus' overlays and a combat's heap), X014's backdrop redone as x007_battle does it at the battle's start (exports 62
 * and 63: the map's BTLENKEI.DAT entry noted and queued; 64: read to 0x060B0000, its colours to palette 5, decompressed to
 * 0x002E0000 and copied to VDP2 bank B1, all of which the screen used), and the map file read again when it reaches into
 * 0x002E0000 (ITEM_CG and the backdrop's scratch: S3's DAIDAI.MPD, battle 90, ends at 0x002F3858), as x007_battle read
 * it after the backdrop; X012 is X007's to read again (the overlay lies in it). The map's chunk directory (file 0x2000:
 * 32 x {address, size}, the file ends with the last chunk; tools/data/mpd.py) gives its end. The debug flag 0x120 moves the
 * backdrop's buffers (0x060A0000, 0x00270000), as in X014.
 * (14 Dec 2026, R5 check 6: the battle never started after the screen) BTLENKEI.DAT's handle is waited for BEFORE 63, not
 * between 63 and 64: 63 starts a read-ahead of the entry into the CD buffer (1ST's part read with no address: GFS
 * fs_prefetch_start, access state 2), and such a handle is idle only once 64's read has taken its sectors out of the buffer
 * (fs_serve_one: server state 4 and the transfer count 0), so a wait there never ended (the read-ahead's handle at +4 2, +8 1,
 * +0x5C 4 for 10,000 frames). The original's x007_battle runs 64 after 63 with no wait; the wait before 63 keeps what it was
 * for: 63's read-ahead start refuses a handle that is not idle (ENGINE_NOTES "Two reads of one file in a row") */
#define X014_SLOT(k)        (0x06088000 + 12 * (k))
#define MAP_DIR             ((const u32 *)0x00292000)
static void battle_back(void)
{
    const u8 *row = (const u8 *)(MEM32(0x06030260) + MEMS16(GS + 16) * 16);    /* the scene's row (x002_scene_files) */
    u32 end = 0, e;
    s32 i;
    for (i = 0; i < 32; i++)
        if (MAP_DIR[2 * i + 1] && (e = MAP_DIR[2 * i] + MAP_DIR[2 * i + 1]) > end) end = e;
    s1st_load_file(0x1D0, 0x06088000);
    file_idle(0x22);                    /* (x007_battle's 64 read BTLENKEI.DAT last; 63 below starts a read-ahead of it) */
    CALLF(X014_SLOT(63), s32, (s32))(CALLF(X014_SLOT(62), s32, (s32))(MEMS16(GS + 26)));
    s1st_load_file(0x1CF, 0x06080000);
    s1st_load_file(0x1D1, 0x0609D800);
    s1st_load_wait();
    CALLF(X014_SLOT(64), void, (void))();
#if SNOW_ON_GROUND
    if (end > ITEM_CG) {                /* (snow_ground.h) the map as X002 read it: its snow twin on a snow day (1ST s1st_snow_load) */
        CALLF(FN1ST(0x060181C0), s32, (s32, u32))(MEMS16(row + 10), 0x00290000);
        s1st_load_wait();
    }
#else
    if (end > ITEM_CG) s1st_load_file(MEMS16(row + 10), 0x00290000);
#endif
}

/* BP8 / BP9: a screen for each of the battle's tables in turn (FR above). A battle with an id above 109 deploys only the
 * controlled force's table (X012's x012_table_index); the others every table that exists. The game state's force (+0x102)
 * is the front's group while its screen is up, and put back after. After any screen the battle set is put back
 * (battle_back) */
void bprep_main(u32 bank, s32 file)
{
    u8 *gs = GS;
    const u32 *tab = *(u32 **)MEM32(0x0605E024);
    s32 g0 = gs[0x102], b = MEMS16(gs + 0x18), first = 0, t, ran = 0;
    if (b > 109) {
        FR.g = FR.tbl = FR.face = g0;
        FR.main = 1;
        FR.bench = 0;
        if (front_run(bank, file)) battle_back();
        return;
    }
    for (t = 1; t <= 4 && !first; t++)
        if (tab[t - 1]) first = t;
    for (t = 1; t <= 4; t++) {
        if (!tab[t - 1]) continue;
        FR.tbl = t;
        FR.main = t == first;
        FR.bench = 0;
        FR.g = FR.face = t;
        if (t == 4) {
            /* the second front: S1's and S2 68's (front mode 2) take table 4's members from the benched members of the
             * controlled force (S1) or of the first table's (S2: x012_deploy_members); any other battle from the members
             * of group 4 */
            if (gs[0x103] == 2 && (bank == 1 || (bank == 2 && b == 68))) {
                FR.g = FR.face = bank == 1 ? g0 : first;
                FR.bench = 1;
            } else
                FR.face = g0;
        }
        if (FR.face < 1 || FR.face > 3) FR.face = g0;
        gs[0x102] = FR.g;
        ran |= front_run(bank, file);
        gs[0x102] = g0;
    }
    if (ran) battle_back();
}
