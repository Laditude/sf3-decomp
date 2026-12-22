/* X032 (S3 V1.001, base 0x06088000, file 0x1DE, 34,652 bytes; the 0x06088000 overlay it shares with X014, X017, X018
 * and X035, loaded for the save and load menus, the churches' saves, the boot's file menu): the saves in backup RAM
 * (Sega's BUP library through its own wrappers): the files SFORCE3<n> on the Saturn's memory and a cartridge, their
 * list and slots, saving, loading, deleting, copying, the earlier scenarios' imports, the secret file. 28 export
 * slots (0x06088000 + 12 k; slot 7 a data word, 0x0608E4FC), the file-name template "SFORCE3X" after them. 110
 * functions; SHC's block copy (0x0608DC3C) stays as it is. BSS from 0x0609075C (the save buffer, *0x06097C54). */
#include "sf3.h"
#include "transl_values.h"  /* TRV(): the translation's engine values (docs/TRANSLATION_CHANGES.md) */
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: the icon table past 75 */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB, SPELL_NAME_MSG, SPELL_DESC_MSG */
#include "save_unified.h" /* OPT_SAVE_UNIFIED: the unified Definitive save */
#include "save_global.h"  /* OPT_SAVE_UNIFIED: SF3GLOBAL (stage i) */
#include "save_text.h"    /* OPT_SAVE_UNIFIED: the offer to replace an original save (US3 B) */
#include "double_press.h" /* OPT_DOUBLE_PRESS_SELECT: dp_hit, the four-icon menus' double press */

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by an if chain stay code, not a .rodata
                                                       table (as x022.c) */

/* 1ST 0x06020DFC: v >> 8 (arithmetic), the libgcc shift the original calls for it (r4 in, r4 out; as x007.c) */
static inline __attribute__((always_inline)) s32 s1st_asr8(s32 v)
{
#ifdef PLATFORM_PC
    return v >> 8;                          /* PLATFORM_PC: the shift itself */
#else
    register s32 r4 __asm__("r4") = v;
    __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DFC) : "pr", "t");
    return r4;
#endif
}

#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_task_pause     CALLF(FN1ST(0x06010D68), s32, (u32))          /* a task (0: all) held */
#define s1st_task_resume    CALLF(FN1ST(0x06010DA4), s32, (u32))          /* and let run again */
#define s1st_04EA0          CALLF(FN1ST(0x06004EA0), s32, (s32, s32))     /* a system call (12 before the BUP set-up, 11 after) */
#define x002_save           CALLF(0x0602A168, s32, (u8 *))         /* X002 export 30: a save made into a buffer */
#define x003_say            CALLF(0x060368A8, void, (s32, s32, s32, s32))   /* X003 export 14: a message (id, x, y, flags) */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* X003 export 23: a message argument (value, kind) */
#define SYS_BYTES           (*(u8 **)0x0602A060)   /* X002 data slot 8: system bytes (+12 the save slot, 99 none) */
#define SAVE_BUF            0x06097C54             /* word: the save buffer (0x0609075C) */
#define BUP_LIB             0x0609B4F0             /* where the BUP library is set up */
#define BUP_WORK            0x06097C60             /* its work area */
#define s1st_strncpy        CALLF(0x060210F0, u8 *, (u8 *, u32, s32))   /* strncpy (the rest zeroed) */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define GS                  ((u8 *)MEM32(0x0602A054))
#define RECS                ((u8 *)0x06099CE0)     /* the list: 80 records of 76 bytes (+0 the file name, 0 the end) */
/* (22 Dec 2026, wfw1: WX3 A) ORDER, DIR and NEW_NAME in the chapter sector when the build's file is larger than the buffer
 * (save_unified.h SU_BIG, SU_LARGE_*: the file is read and written over their places) */
#define ORDER               ((u8 **)(SU_BIG ? SU_LARGE_ORDER : 0x06096A74))   /* the records newest first, ended by the empty one */
#define DIR                 (SU_BIG ? SU_LARGE_DIR : 0x06096BBC)    /* the BUP directory read: entries of 36 bytes */
#define DIR_ROOM            20                     /* entries DIR has room for: 720 bytes to NEW_NAME (FIX_SAVE_DIR_ROOM) */
#define BROKEN              ((u16 *)0x06097C50)    /* broken files, per device */
#define s1st_debug_value    CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_bcd            CALLF(FN1ST(0x0600D12C), s32, (u32))          /* a BCD number's value */
#define x002_load           CALLF(0x0602A174, s32, (u8 *))         /* X002 export 31: a save loaded from a buffer */
#define NEW_NAME            ((u8 *)(SU_BIG ? SU_LARGE_NAME : 0x06096E8C))   /* a free file name made by export 23 */
#define ICON_BUF            ((u8 *)0x0609FA50)      /* 24 x 24 bytes: an icon composed */
#define M_ICON(m, k)        (((u8 **)(m))[k])
#define M_W(m, off)         (*(s32 *)((u8 *)(m) + (off)))
#define PAD_REPEAT          (*(s16 *)0x060214B4)                   /* pressed, repeating while held */
#define PAD_EDGE            (*(u16 *)0x060214B0)   /* newly down this frame (double_press.h) */
#define VBLANKS             (*(u32 *)0x060214CC)   /* 1ST's V-blank count */
#define Q_SEL               (*(s8 *)0x060900B0)     /* 0 yes, 1 no */
#define Q_WIN               ((u32 *)0x0609FA08)     /* the yes and no windows and the label's */
#define SAVED_ICONS         ((u32 *)0x0609FCB8)     /* the four icons' first words, kept */
#define SAVED_WIN           ((u32 *)0x0609FCB0)     /* the icon window's first two words, kept */
#define SPIN_DIR            (*(u8 *)0x0609074C)
#define SPIN_T              (*(s32 *)0x06090748)
#define V_ICON(m, k)        (((u8 *volatile *)(m))[k])
#define V_S16(p)            (*(volatile s16 *)(p))
#define V_W(m, off)         (*(volatile s32 *)((u8 *)(m) + (off)))
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, 2, source, 64) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_export6        CALLF(0x06036848, void, (u32))         /* a window's text cleared */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), void, (u32, u32))    /* (source, destination) */
#define s1st_handle_free    CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* X002 export 11: a character's record */
#define x002_face           CALLF(0x0602A324, s32, (s32))          /* X002 export 67: an actor's face */
#define x003_window_se      CALLF(0x06036818, u8 *, (s32, s32, s32, s32, s32))   /* X003 export 2: a window (x, y, w,
                                                                                    h, kind) with its sound */
#define x003_window_close_se CALLF(0x06036830, void, (u32))       /* X003 export 4: a window closed, with its sound */
#define x003_export32       CALLF(0x06036980, u8 *, (u32, s32, s32, s32, s32))   /* a window's cursor (window, ..) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* a cursor placed */
#define x003_export34       CALLF(0x06036998, void, (u32))         /* a cursor freed */
#define x022_face_status    CALLF(0x06070498, s32, (s32))          /* X022 export 98: 1 a face loaded */
#define x022_face_load      CALLF(0x060704B0, void, (s32))         /* X022 export 100 */
#define x022_portrait_open  CALLF(0x060704BC, s32, (s32, s32, s32, s32, s32))   /* X022 export 101 (face, x, y, mode,
                                                                                   pflags) */
#define x022_portrait_close CALLF(0x060704C8, void, (s32))         /* X022 export 102 */
#define x022_face_free      CALLF(0x060704D4, void, (s32))         /* X022 export 103 */
#define ENTRY               ((u16 *)0x0609F980)    /* the name entry: +0 / +2 the cursor, +4 the page, +6 the page drawn,
                                                      +8 the cursor's row kind, +10 / +12 the cursor's size */
#define ENTRY_NAME          ((u8 *)0x0609F98E)     /* the name typed (12), +12 its length, +13 its characters, +14 set */
#define ENTRY_OLD           ((u8 *)0x0609F9B0)     /* the record's name as it was */
#define ENTRY_WIN           0x0609F9DC             /* word: the name's window */
#define ENTRY_GRID          0x0609F9A0             /* word: the characters' window */
#define ENTRY_CUR           0x0609F9E0             /* word: the grid's cursor */
#define ENTRY_CUR2          0x0609F970             /* word: the name's cursor */
#define x022_portraits_reset CALLF(0x0607048C, void, (void))      /* X022 export 97 */
#define x022_face_prefetch  CALLF(0x060704A4, void, (s32))         /* X022 export 99 */
#define x022_portraits_close_all CALLF(0x060704E0, void, (void))  /* X022 export 104 */
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))
#define x003_text_clear     CALLF(0x06036848, void, (u32))         /* X003 export 6: a window's text cleared */
#define x003_char           CALLF(0x060369A4, void, (u32, s32, s32, s32))   /* X003 export 35: a character (window,
                                                                               code, x, y) */
#define PAD_PRESSED         (*(u16 *)0x060214AE)   /* newly pressed */
#define x002_new_game       CALLF(0x0602A078, s32, (void))         /* X002 export 10 */
#define x002_chapter_file   CALLF(0x0602A048, u32, (void))         /* X002 export 6: the chapter's file id */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file loaded now (id, address,
                                                                               byte offset, bytes) */
#define x003_palette        CALLF(0x060369EC, void, (u32))         /* X003 export 41: the windows' palette from a file */
#define SCENARIO            0x0609F9F8             /* word: the version's scenario digit */
#define x002_flag           CALLF(0x0602A090, s32, (s32))          /* X002 export 12: event flag n set */
#define s1st_sound_wait     CALLF(FN1ST(0x0601276C), void, (void))        /* frames waited for the jingle */
#define x003_close_all      CALLF(0x060369D4, void, (void))        /* X003 export 39: the open message windows closed */
#define FILES               ((s8 *)0x0609F9F0)     /* files counted: the Saturn's memory, the cartridge, the total */
#define FM_ACT              (*(s8 *)0x06090088)    /* the file menu: a file picked, to act on (0x0608B360, 0x0608B124) */
#define FM_STATE            (*(s8 *)0x06090089)    /* its list: 1 browsing, 2 a file picked */
#define FM_KIND             (*(s8 *)0x0609008A)    /* the list's files: 1 the scenario's, 2 the scenario before's */
#define FM_OPEN             (*(s8 *)0x0609008B)    /* the list's windows open */
#define FM_SCEN             (*(s8 *)0x0609008C)    /* the scenario whose files are listed (0 all) */
#define FM_UP               (*(s8 *)0x0609009C)    /* the up and down arrows shown */
#define FM_DOWN             (*(s8 *)0x0609009D)
#define FM_INPUT            (*(s8 *)0x0609009E)    /* the list's last input (1 at first: drawn in full) */
#define FM_INFO_OPEN        (*(s8 *)0x060900A4)    /* the help window open */
#define FM_INFO_WIN         MEM32(0x060900A0)
#define FM_LIST             (*(u8 ***)0x060900AC)  /* the list (export 17's order table) */
#define FM_UP_CUR           MEM32(0x06090090)      /* the arrows' and the list's cursors */
#define FM_DOWN_CUR         MEM32(0x06090094)
#define FM_CUR              MEM32(0x06090098)
#define FM_FORCE            MEM32(0x06097840)      /* the force whose faces are loaded (-1 none) */
#define FM_RECS             ((u8 *)0x06096E98)     /* 15 image records of 28 bytes (+4 the handle): the members */
#define GS_KEPT             MEM32(0x0609F9E8)      /* the game state's first word, kept by a new game */
#define x002_carry          CALLF(0x0602A180, s32, (u8 *))         /* X002 export 32: an earlier scenario's save carried
                                                                      over */
#define PAD_HELD            (*(u16 *)0x060214AC)
#define x003_msg_width      CALLF(0x0603695C, s32, (u32))          /* X003 export 29: a message's width as laid out */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* X003 export 16: an ASCII string at (x, y)
                                                                              in a window */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, u32, s32, s32))   /* X003 export 19: (value, digits,
                                                                                   window, x, y) */
#define LABEL_WIN           MEM32(0x060900A8)      /* the label window over the menus */
#define x032_copy           CALLF(0x0608DC3C, void, (u8 *, u8 *, s32))   /* the block copy (dst, src, longs - 6), kept */
#define s1st_debug_number   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define Q_DIR               (*(s8 *)0x060900B1)     /* the chosen icon's pulse: 0 growing, 1 shrinking */
#define Q_CMD               ((u8 **)0x0609FA00)     /* the two icons' sprite commands */
#define Q_LAY               ((s32 *)0x0609FA20)     /* the icons' layouts (yes 0, 1; no 2, 3: the blink's two) */
#define Q_HND               ((s32 *)0x0609FA30)
#define M_LVL(m, k)         (((u8 **)(m))[4 + (k)])
#define SPELL_ID(k)         (*(s32 *)(0x0609F730 + 8 * (k)))   /* (X021's spell menu's entries: spell, level) */
#define SPELL_LVL(k)        (*(s32 *)(0x0609F734 + 8 * (k)))
#define PAD3                ((u16 *)0x0609FA48)
#define x002_spell_row      CALLF(0x0602A1D4, u8 *, (s32))         /* X002 export 39: a spell's row */
#define MSG_STATE           (*(s32 *)0x0609FCC8)    /* the description window: 0 none, 1 to open, 2 open, 4 to close */
#define DESC_WIN            (*(u32 *)0x0609FA40)
#define SAVED_LVL           ((u32 *)0x0609FC90)     /* the label window's first two words and the level marks' */
#define ENTRIES             ((u32 *)0x0609F710)     /* the item menus' entries (X021's; unused here) */
#define BLINK_T             (*(s32 *)0x06090750)
#define BLINK_LIM           (*(s32 *)0x06090754)
#define SPELL_ICONS         ((u32 *)SPELL_ICON_TAB(0x06090488))
#define ITEM_ICONS          ((u32 *)0x060905B4)
#define s1st_memset         CALLF(0x06020EB4, void *, (void *, s32, u32))
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded (id, address) */
#define s1st_vdp_queue      CALLF(FN1ST(0x0601700C), s32, (u32, u32, s32))    /* a copy to VDP memory queued (source,
                                                                          destination, bytes); 0 when it can't be */
#define FACES               ((u32 *)0x06097844)    /* the faces' offsets in the file at 0x002D0000: 64 characters by
                                                      4 class tiers */
#define BLANK_FACE          (*(u32 **)0x06090758)  /* a blank 32 x 32 face */
#define BUP_VEC             (*(u32 **)0x06000354)  /* the BIOS's backup library table (BUP_Init's at 0x06000358) */
#define BUP_NEST            (*(s32 *)0x06097C44)   /* the library calls under way */
#define SAVED_340           (*(u32 *)0x0609FCD0)   /* the BIOS vectors 0x06000340 and 0x06000344, kept */
#define SAVED_344           (*(u32 *)0x0609FCCC)

ORIG(0x0608815C) void x032_bup_init(void);
ORIG(0x060881E4) void x032_secret_file(void);
ORIG(0x06088254) s32 x032_save_now(void);
ORIG(0x060882AC) void x032_devices_check(s32 kind);
ORIG(0x06088374) void x032_room_check(s32 kind);
ORIG(0x06088488) s32 x032_stat(s32 dev, s32 size, u8 *st);
ORIG(0x0608849C) s32 x032_count_files(s32 dev, s32 n);
ORIG(0x060884F8) s32 x032_date_cmp(u8 *a, u8 *b);
ORIG(0x06088544) u8 **x032_list(s32 n);
ORIG(0x06088AC4) u32 x032_checksum(u8 *b);
ORIG(0x06088B30) s32 x032_save_write(s32 dev, u32 name, u8 *date);
ORIG(0x06088E6C) s32 x032_read(s32 dev, u8 *name);
ORIG(0x06088EC4) s32 x032_load(s32 dev, u8 *name);
ORIG(0x06088EFC) s32 x032_load_game(s32 dev, u8 *name);
ORIG(0x06088F28) s32 x032_delete(s32 dev, u32 name);
ORIG(0x06088F88) s32 x032_verify(s32 dev, u32 name);
ORIG(0x06088FC0) u8 *x032_free_name(s32 dev, s32 n);
ORIG(0x06089084) s32 x032_menu_file(s32 pos);
ORIG(0x0608916C) s32 x032_menu_save(void);
ORIG(0x06089250) s32 x032_menu_device(void);
ORIG(0x06089334) s32 x032_menu_unused(void);
ORIG(0x06089414) s32 x032_name_entry(s32 c);
ORIG(0x0608974C) s32 x032_names_new_game(void);
ORIG(0x060897BC) void x032_page_draw(u32 win, s32 page);
ORIG(0x060898D0) s32 x032_image_out(u32 win, s32 *rec, u32 src, s32 flags, s32 scale);
ORIG(0x060899B8) void x032_cursor_find(s16 *px, s16 *py, s32 dir);
ORIG(0x06089B5C) s32 x032_entry_act(void);
ORIG(0x06089C50) s32 x032_entry_type(s32 mode);
ORIG(0x06089D58) s32 x032_name_draw(void);
ORIG(0x06089DFC) void x032_entry_delete(void);
ORIG(0x06089E98) void x032_entry_blanks(void);
ORIG(0x06089EE0) s32 x032_entry_input(void);
#if OPT_SAVE_UNIFIED
ORIG(0x0608A144) s32 x032_global(s32 op);
#else
ORIG(0x0608A144) void x032_debug_loop(void);
#endif
ORIG(0x0608A1C0) u32 x032_scenario(void);
ORIG(0x0608A1F0) s32 x032_load_menu(void);
ORIG(0x0608A2F8) void x032_msg_19E(void);
ORIG(0x0608A340) s32 x032_save_menu(void);
ORIG(0x0608A460) void x032_bup_init2(void);
ORIG(0x0608A474) s32 x032_complete_any(void);
ORIG(0x0608A55C) s32 x032_files_count(s32 which, s32 scen);
ORIG(0x0608A67C) s32 x032_files_tally(s32 size, s32 n);
ORIG(0x0608A708) s32 x032_complete_tally(s32 size, s32 n);
ORIG(0x0608A7CC) s32 x032_file_menu(s32 mode, s32 k);
ORIG(0x0608AB70) void x032_fm_close(u32 w1, u32 w2);
ORIG(0x0608ABEC) s32 x032_fm_arrows(u32 w);
ORIG(0x0608ACDC) s32 x032_fm_members(u8 **list, u32 w, s32 mode);
ORIG(0x0608AF00) s32 x032_class_tier(s32 c);
ORIG(0x0608AF1C) s32 x032_fm_setup(s32 mode, s32 k, s32 a, s32 b);
ORIG(0x0608B124) s32 x032_fm_do(s32 mode, s32 k, u8 **list, s32 r);
ORIG(0x0608B360) s32 x032_fm_confirm(s32 mode, s32 k);
ORIG(0x0608B3A0) s32 x032_fm_dev_pick(s32 mode, s32 k);
ORIG(0x0608B418) s32 x032_fm_write(u8 **list, s32 dev, s32 scen, s32 mode);
ORIG(0x0608B498) s32 x032_dev_problem(s32 dev, s32 kind);
ORIG(0x0608B5C0) s32 x032_fm_message(s32 n, u32 a, u32 b, s32 flag);
ORIG(0x0608B6F4) s32 x032_fm_info(s32 k, s32 mode);
ORIG(0x0608B7AC) s32 x032_label(s32 kind, s32 close);
ORIG(0x0608B85C) s32 x032_fm_rows(u8 **list, u32 w);
ORIG(0x0608B948) void x032_fm_detail(u8 **list, u32 w);
ORIG(0x0608BBB0) void x032_time_out(u32 w, u32 t, s32 y);
ORIG(0x0608BC70) s32 x032_fm_input(u32 cur);
ORIG(0x0608BDD8) s32 x032_fm_import(u8 **list);
ORIG(0x0608BE4C) s32 x032_fm_device(u32 w, s32 dev, s32 flag);
ORIG(0x0608BEEC) s32 x032_answer0(void);
ORIG(0x0608BF00) s32 x032_answer(void);
ORIG(0x0608BF14) s32 x032_answer_at(s32 pos);
ORIG(0x0608BF28) s32 x032_question(s32 mode, s32 pos);
ORIG(0x0608C2D4) s32 x032_question_input(void);
ORIG(0x0608C3E8) s32 x032_cmd_set(u32 win, u8 *c, s32 handle, s32 layout, s32 w, s32 h, u32 src, s32 flags, s32 scale);
ORIG(0x0608C470) s32 x032_menu_run(u8 *m, s32 sel, u32 cb);
ORIG(0x0608C68C) void x032_icon_label(u8 *m, u32 w1, u32 w2, s32 sel);
ORIG(0x0608C760) s32 x032_input(u8 *m, s32 *sel, s32 *changed, s32 max, s32 mode);
ORIG(0x0608C91C) s32 x032_level_pick(u32 w1, u8 *m, s32 sel);
ORIG(0x0608CA78) void x032_icon_spin(u8 *m, s32 sel, s32 mode);
ORIG(0x0608CB8C) void x032_icon_focus(u8 *m, s32 sel, s32 keep);
ORIG(0x0608CBEC) void x032_icons_relink(u32 *w, u8 **icons, s32 sel);
ORIG(0x0608CC64) void x032_levels(u32 w, u8 *m, s32 n, s32 idx);
ORIG(0x0608CCFC) void x032_blink(u8 *m, s32 n, s32 mode);
ORIG(0x0608CDAC) s32 x032_menu_open(u8 *m);
ORIG(0x0608CE7C) void x032_layout(u8 *m);
ORIG(0x0608D030) s32 x032_icon_cmds(u8 *m);
ORIG(0x0608D0F0) s32 x032_level_marks(u8 *m);
ORIG(0x0608D1F0) void x032_pad_edges(s32 v);
ORIG(0x0608D214) void x032_spell_mp(u32 w, s32 unused, s32 idx, s32 lvl);
ORIG(0x0608D2B0) u8 *x032_compose(const u8 *a, const u8 *b, s32 mode);
ORIG(0x0608D314) void x032_icons_build(u8 *m);
ORIG(0x0608D47C) s32 x032_slide(u8 *m, u32 w2, u32 w1, s32 st);
ORIG(0x0608D4E0) s32 x032_slide_step(u8 *m, u32 w2, u32 w1, s32 mode);
ORIG(0x0608D64C) void x032_place(u8 *m, u32 w2, u32 w1, s32 mode);
ORIG(0x0608D6AC) s32 x032_desc(u8 *m, s32 sel);
ORIG(0x0608D808) s32 x032_enabled(u8 *m, s32 k);
ORIG(0x0608D874) s32 x032_image_out2(u32 win, s32 *rec, u32 src, s32 flags, s32 scale);
ORIG(0x0608D95C) s32 x032_image_redo(s32 *rec, u32 src, s32 scale);
ORIG(0x0608D9F4) s32 x032_force_load(s32 f);
ORIG(0x0608DAC4) s32 x032_face_out(u32 w, u8 *rec, s32 ch, s32 x, s32 y, s32 scale, s32 mode, s32 empty, s32 tier);
ORIG(0x0608DBA0) u8 *x032_strcpy(u8 *d, u32 s);
ORIG(0x0608DBB4) s32 x032_strcmp(u8 *a, u32 b);
ORIG(0x0608DBC8) s32 x032_strlen(u8 *s);
ORIG(0x0608DCA8) s32 x032_bup_lib_init(u32 lib, u32 work, u8 *cfg);
ORIG(0x0608DD1C) s32 x032_bup_begin(void);
ORIG(0x0608DD70) void x032_bup_end(s32 m);
ORIG(0x0608DDBC) void x032_vectors_hook(void);
ORIG(0x0608DDF8) void x032_vectors_unhook(void);
ORIG(0x0608DE24) void x032_nothing(void);
ORIG(0x0608DE30) s32 x032_dev2_found(void);
ORIG(0x0608DE70) s32 x032_bup_selpart(s32 dev, s32 part);
ORIG(0x0608DEE4) s32 x032_bup_format(s32 dev);
ORIG(0x0608DF34) s32 x032_bup_stat(s32 dev, s32 size, u8 *st);
ORIG(0x0608DF90) s32 x032_bup_write(s32 dev, u8 *dir, u32 data, s32 flag);
ORIG(0x0608E00C) s32 x032_bup_read(s32 dev, u32 name, u32 data);
ORIG(0x0608E068) s32 x032_bup_delete(s32 dev, u32 name);
ORIG(0x0608E0C0) s32 x032_bup_dir(s32 dev, u8 *name, s32 n, u8 *buf);
ORIG(0x0608E13C) s32 x032_bup_verify(s32 dev, u32 name, u32 data);
ORIG(0x0608E198) void x032_date_unpack(u32 date, u8 *out);
ORIG(0x0608E20C) u32 x032_date_pack(u8 *date);
ORIG(0x0608E240) s32 x032_imask_get(void);
ORIG(0x0608E278) void x032_imask_set(s32 m);
ORIG(0x0608E2C4) void x032_sr_set(u32 v);
ORIG(0x0608E2D4) u32 x032_sr_get(void);
#if OPT_SAVE_UNIFIED
/* every save made through su_save (packed after X002's), every load through su_load (save_unified.h: helpers in X039,
 * resident wherever X032 runs); a new save's size and blocks are the unified file's for every scenario */
#undef x002_save
#undef x002_load
#undef x002_carry
#define x002_save(b)        su_save(b)
#define x002_load(b)        su_load(b)
#define x002_carry(b)       su_carry(b)          /* (stage d: the file into S3's layout, unity, then export 32) */
#define SZ(n)               SU_BYTES
#define BLK(n)              SU_BLOCKS
#ifdef SU_SYNC
#define SU_N(n)             ((n) == 4 ? 0 : (n)) /* (n SU_SYNC: the Synchronology's SF3SYNC) */
/* (the Synchronology's save, 25 Nov 2026) the name prefix for SU_SYNC, "SF3SYNC", written here: su_prefix's pinned slot in
 * X039 (0x060C1650, 80 bytes to su_sum_add's pin) has no room for it in the relinked layout. Seven characters, as
 * SF3DEF<n>, so x032_free_name's '_' at 7 stays; the originals' pass (orig 1) asks su_prefix's "SFORCE35", which no file
 * is named */
static inline __attribute__((always_inline)) void x032_prefix(u8 *name, s32 n, s32 orig)
{
    if (n == SU_SYNC && !orig) {
        name[0] = 'S'; name[1] = 'F'; name[2] = '3'; name[3] = 'S';
        name[4] = 'Y'; name[5] = 'N'; name[6] = 'C'; name[7] = 0;
    } else
        su_prefix(name, n, orig);
}
#undef su_prefix
#define su_prefix(nm, n, o) x032_prefix(nm, n, o)
#elif BANK_ALL
#define SU_N(n)             ((n) & 3)            /* (the all-in-one: n 4, every scenario's games, has no digit) */
#else
#define SU_N(n)             (n)
#endif

#else
#define SZ(n)               (n)
#define BLK(n)              (n)
#endif

/* export 11: the BUP library set up (1ST's tasks held, the system call 12 / 11 around it, 0x06021525 0 meanwhile) and
 * the save buffer pointed at 0x0609075C */
ORIG(0x0608815C) void x032_bup_init(void)
{
    u8 dev[16];
    s1st_task_pause(0);
    MEM8(0x06021525) = 0;
    s1st_04EA0(12, 0);
    x032_bup_lib_init(BUP_LIB, BUP_WORK, dev);
    s1st_04EA0(11, 0);
    MEM8(0x06021525) = 1;
    s1st_task_resume(0);
    MEM32(SAVE_BUF) = 0x0609075C;
}

/* export 12: the secret file: version 0xF390, +0x10B 1, "OVER MILLION" at +0x1AC, written as SFORCE39_01 (export 19,
 * slot 1); the save slot byte then 99 */
ORIG(0x060881E4) void x032_secret_file(void)
{
    u8 *b;
    x032_bup_init();
    b = (u8 *)MEM32(SAVE_BUF);
    MEM32(b + 8) = 0xF390;
    b[0x10B] = 1;
    b = (u8 *)MEM32(SAVE_BUF) + 0x1AC;
    MEM32(b) = MEM32(0x060881C8);
    MEM32(b + 4) = MEM32(0x060881CC);
    MEM32(b + 8) = MEM32(0x060881D0);
    b[12] = MEM8(0x060881D4);
    x032_save_write(1, 0x060881D8, 0);
    SYS_BYTES[12] = 99;
}

/* export 13: the game saved into its slot (system byte +12; 99, none: -0x270F) through X002 export 30 and export 19 */
ORIG(0x06088254) s32 x032_save_now(void)
{
    if ((s8)SYS_BYTES[12] == 99)
        return -0x270F;
    x032_bup_init();
    x002_save((u8 *)MEM32(SAVE_BUF));
    s1st_frame_wait(1);
    return x032_save_write((s8)SYS_BYTES[12], (u32)SYS_BYTES, 0);
}

/* export 27: both devices (0 the Saturn's memory, 1 the cartridge) checked for a save of kind's size (1 0x3268, 2
 * 0x3F78, 3 0x5F18, else 0x1BC): a device the library calls 2 (message 0xF / 0x10, then frames waited for ever);
 * their files counted (export 16) */
ORIG(0x060882AC) void x032_devices_check(s32 kind)
{
    u8 st[48];
    s32 size;
    MEM32(st + 20) = 0;
    MEM32(st + 44) = 0;
    if (kind == 1)
        size = SZ(0x3268);
    else if (kind == 2)
        size = SZ(0x3F78);
    else if (kind == 3)
        size = SZ(0x5F18);
    else
        size = 0x1BC;
    if (x032_stat(0, size, st) == 2) {
        x003_say(0xF, 0xA0, 0xC8, 1);
        for (;;)
            s1st_frame_wait(1);
    }
    x032_count_files(0, kind);
    if (x032_stat(1, size, st + 24) == 2) {
        x003_say(0x10, 0xA0, 0xC8, 1);
        for (;;)
            s1st_frame_wait(1);
    }
    x032_count_files(1, kind);
}

/* export 14: export 27, and when neither device has room nor a file of the kind, message 0xC with the blocks needed
 * (kind 1 203, 2 255, 3 381, else 0) */
ORIG(0x06088374) void x032_room_check(s32 kind)
{
    u8 st[48];
    s32 size, blocks, n0, n1;
    MEM32(st + 20) = 0;
    MEM32(st + 44) = 0;
    if (kind == 1) {
        size = SZ(0x3268);
        blocks = BLK(0xCB);
    } else if (kind == 2) {
        size = SZ(0x3F78);
        blocks = BLK(0xFF);
    } else if (kind == 3) {
        size = SZ(0x5F18);
        blocks = BLK(0x17D);
    } else {
        size = 0x1BC;
        blocks = 0;
    }
    if (x032_stat(0, size, st) == 2) {
        x003_say(0xF, 0xA0, 0xC8, 1);
        for (;;)
            s1st_frame_wait(1);
    }
    n0 = x032_count_files(0, kind);
    if (x032_stat(1, size, st + 24) == 2) {
        x003_say(0x10, 0xA0, 0xC8, 1);
        for (;;)
            s1st_frame_wait(1);
    }
    n1 = x032_count_files(1, kind);
    if (!MEM32(st + 20) && !MEM32(st + 44) && !(n0 + n1)) {
        x003_msg_arg_set(blocks, 5);
        x003_say(0xC, 0xA0, 0xC8, 1);
    }
}

/* export 15: a device's status for a size (the library's wrapper 0x0608DF34) */
ORIG(0x06088488) s32 x032_stat(s32 dev, s32 size, u8 *st)
{
    return x032_bup_stat(dev, size, st);
}

/* export 16: the files SFORCE3<n> (SFORCE3 for n 0) on a device (the directory's count, made positive) */
ORIG(0x0608849C) s32 x032_count_files(s32 dev, s32 n)
{
    u8 dir[36], name[12];
    s32 r;
#if OPT_SAVE_UNIFIED
    s32 c;
    su_prefix(name, SU_N(n), 0);                /* the Definitive's SF3DEF<n> and the originals' SFORCE3<n> (stage c; n 4:
                                                 * every scenario's, the all-in-one's Continue) */
    r = x032_bup_dir(dev, name, 1, dir);
    if (r < 0)
        r = -r;
    su_prefix(name, SU_N(n), 1);
    c = x032_bup_dir(dev, name, 1, dir);
    if (c < 0)
        c = -c;
#ifdef SU_SYNC
    if (n == 4) {                               /* (the all-in-one's Continue) the Synchronology's SF3SYNC too */
        r += c;
        su_prefix(name, SU_SYNC, 0);
        c = x032_bup_dir(dev, name, 1, dir);
        if (c < 0)
            c = -c;
    }
#endif
    return r + c;
#else
    x032_strcpy(name, 0x06088150);
    if (n) {
        name[7] = n + '0';
        name[8] = 0;
    } else
        name[7] = 0;
    r = x032_bup_dir(dev, name, 1, dir);
    if (r < 0)
        r = -r;
    return r;
#endif
}

/* two dates (5 bytes) compared: 1 a later, -1 earlier, 0 the same */
ORIG(0x060884F8) s32 x032_date_cmp(u8 *a, u8 *b)
{
    s16 i;
    for (i = 0; i <= 4; i++) {
        if (a[i] > b[i])
            return 1;
        if (a[i] < b[i])
            return -1;
    }
    return 0;
}

/* export 17: the list of the files SFORCE3<n> (SFORCE3 for n 0) on the Saturn's memory and the cartridge, each read
 * (0x06088E6C): 80 records at most, each with the file name, the date (+28..+32), the leader's name (+12), the play
 * time (+36), the device (+27, 10 + device while unsorted), COMPLETE (+34), broken (+35), the members of the active
 * force as class << 8 | character (+40.., count +68, the force +69), the leader's class and level (+70, +71), the
 * scene (+72) and the save's +12 (+74); a version this disc doesn't know: "UNKNOWN"; unreadable or (n not 0) not
 * version 0xF300 + 16 n: broken, counted per device. The secret file named "OVER MILLION" turns debug on
 * (0x06023A10); a complete save not older than this game's version sets 0x060214D1. Returns the order table (newest
 * first by the 5-byte dates) */
ORIG(0x06088544) u8 **x032_list(s32 n)
{
    u8 date[8], name[12], *r, *s, *d, *lead, *base, *p, *w;
    s32 dev = 0, code = 10, cnt, j, k = 0, c, m, v, i, best, o;
#if OPT_SAVE_UNIFIED
    s32 st, at, pass;
#endif
    for (i = 0; i <= 79; i++)
        RECS[i * 76] = 0;
    x032_strcpy(name, 0x06088150);
    if (n) {
        name[7] = n + '0';
        name[8] = 0;
    } else
        name[7] = 0;
    for (;;) {
        BROKEN[dev] = 0;
#if OPT_SAVE_UNIFIED
#ifdef SU_SYNC
      for (pass = 0; pass <= (n == 4 ? 2 : 1); pass++) {   /* (and in the all-in-one's Continue the Synchronology's
                                                             * SF3SYNC, a third pass) */
        if (pass == 2)
            su_prefix(name, SU_SYNC, 0);
        else
            su_prefix(name, SU_N(n), pass);
#else
      for (pass = 0; pass <= 1; pass++) {         /* the Definitive's SF3DEF<n>, then the originals' SFORCE3<n> */
        su_prefix(name, SU_N(n), pass);
#endif
#endif
#if OPT_FIX_SAVE_DIR_ROOM
        cnt = x032_bup_dir(dev, name, DIR_ROOM, (u8 *)DIR);   /* the room DIR has (options.h) */
        if (cnt < 0)
            cnt = -cnt;
        if (cnt > DIR_ROOM)
            cnt = DIR_ROOM;
#else
        /* (wfw1, WX3 A) the larger-save layout (save_unified.h SU_BIG) has DIR's 20 entries' room only, the fix's */
        cnt = x032_bup_dir(dev, name, SU_BIG ? DIR_ROOM : 99, (u8 *)DIR);
        if (cnt < 0)
            cnt = -cnt;
        if (SU_BIG && cnt > DIR_ROOM)
            cnt = DIR_ROOM;
#endif
        for (j = 0; j < cnt; j++) {
            v = x032_read(dev, (u8 *)DIR + j * 36);
            r = RECS + k * 76;
#if OPT_SAVE_UNIFIED
            r[26] = 0;                          /* (the place names) no stored place's name */
#endif
            s = (u8 *)MEM32(SAVE_BUF);
            if (!v && MEM32(s + 8) == 0xF390 && !x032_strcmp(s + 0x1AC, 0x060881C8)) {
                s1st_debug_print(0x06088528, 0, 5);
                MEM8(0x06023A10) = 1;
            }
            d = (u8 *)DIR + j * 36;
#if OPT_SAVE_UNIFIED
            /* (n 4, the all-in-one's Continue: every scenario's games, S1's, S2's and S3's words; the secret file and
             * any other word broken, as each scenario's own list has them) */
#if BANK_ALL
            if (v || (n && (n < 4 ? (MEM32((u8 *)MEM32(SAVE_BUF) + 8) & ~15) != 0xF300 + (n << 4)
                                  : (MEM32((u8 *)MEM32(SAVE_BUF) + 8) >> 4) - 0xF31 > 2)) || SU_REFUSED((u8 *)MEM32(SAVE_BUF))) {
#else
            if (v || (n && (MEM32((u8 *)MEM32(SAVE_BUF) + 8) & ~15) != 0xF300 + (n << 4)) || SU_REFUSED((u8 *)MEM32(SAVE_BUF))) {
#endif
#else
            if (v || (n && (MEM32((u8 *)MEM32(SAVE_BUF) + 8) & ~15) != 0xF300 + (n << 4))) {
#endif
                BROKEN[dev] = BROKEN[dev] + 1;
                r[35] = 1;
                MEM32(r) = MEM32(d);
                MEM32(r + 4) = MEM32(d + 4);
                MEM16(r + 8) = MEM16(d + 8);
                r[10] = d[10];
                r[11] = 0;
                r[35] = 1;
                r[28] = 0;
                r[29] = 0;
                r[30] = 0;
                r[31] = 0;
                r[32] = 0;
                s1st_strncpy(r + 12, 0x0608853C, 14);
                MEM32(r + 36) = 0;
                r[27] = code;
                r[34] = 0;
                r[68] = 0;
                MEM16(r + 40) = -1;
                r[69] = 0;
                r[70] = 0;
                r[71] = 0;
                MEM16(r + 72) = 0;
                MEM16(r + 74) = 0;
            } else {
                MEM32(r) = MEM32(d);
                MEM32(r + 4) = MEM32(d + 4);
                MEM16(r + 8) = MEM16(d + 8);
                r[10] = d[10];
                x032_date_unpack(MEM32(d + 24), date);
                r[28] = date[0];
                r[29] = date[1];
                r[30] = date[2];
                r[31] = date[3];
                r[32] = date[4];
                s = (u8 *)MEM32(SAVE_BUF);
                if (s[0x10B] && MEMS32(s + 8) >= MEMS32(GS)) {
                    MEM8(0x060214D1) = 1;
                    s1st_debug_print(0x06088534, 0, 6);
                }
                r[35] = 0;
                s = (u8 *)MEM32(SAVE_BUF);
                v = MEMS32(s + 8) / 16;
#if OPT_SAVE_UNIFIED
                /* a unified file: its 93-byte records, the leader's name from its own field (176-byte ones: an
                 * original S3 file) */
                st = su_is_unified(s) ? SU_CREC : 0xB0;
                at = st == 0xB0 ? 120 : SU_C_CLASS;
                if (st != 0xB0 && k < SU_PLACES_N) {   /* its place's name kept for the details (x032_fm_detail) */
                    r[26] = k + 1;
                    s1st_strncpy((u8 *)SU_PLACES + SU_PLACE * k, (u32)s + SU_PLACE_AT, SU_PLACE);
                }
                if (v == 0xF33 || (st != 0xB0 && (u32)(v - 0xF31) <= 1))
                    base = s + 0x35D8;
                else if ((u32)(v - 0xF31) <= 1)
                    base = s + SU_ORIG_CHARS;       /* an original S1 or S2 file, as the original lists it (stage c) */
                else
                    base = 0;
                lead = base ? base + s[0x10C] * st : 0;
#else
                if (v == 0xF32 || v == 0xF31) {
                    base = s + 0x23F8;
                    lead = base + s[0x10C] * 0xB0;
                } else if (v == 0xF33) {
                    base = s + 0x35D8;
                    lead = base + s[0x10C] * 0xB0;
                } else
                    lead = base = 0;
#endif
                if (!lead) {
                    s1st_strncpy(r + 12, 0x0608853C, 14);
                    MEM32(r + 36) = 0;
                    r[27] = code;
                    r[34] = 0;
                    r[68] = 0;
                    MEM16(r + 40) = -1;
                    r[69] = 0;
                } else {
#if OPT_SAVE_UNIFIED
                    s1st_strncpy(r + 12, st == 0xB0 ? (u32)lead : (u32)s + SU_LEADER_AT, 14);
#else
                    s1st_strncpy(r + 12, (u32)lead, 14);
#endif
                    s = (u8 *)MEM32(SAVE_BUF);
                    MEM32(r + 36) = MEM32(s + 16);
                    r[27] = code;
                    r[34] = s[0x10B];
#if OPT_SAVE_UNIFIED
                    r[70] = lead[at];
                    r[71] = lead[st == 0xB0 ? 19 : SU_C_LEVEL];
#else
                    r[70] = lead[120];
                    r[71] = lead[19];
#endif
                    MEM16(r + 72) = MEM16(s + 28);
                    MEM16(r + 74) = MEM32(s + 12);
                    w = r + 40;
                    m = 0;
#if OPT_SAVE_UNIFIED
                    for (c = 0, p = base; c <= 59; c++, p += st) {
#else
                    for (c = 0, p = base; c <= 59; c++, p += 0xB0) {
#endif
                        if (c & 1)
                            v = s[0x1AC + c / 2] >> 4;
                        else
                            v = s[0x1AC + c / 2] & 15;
                        if (v == s[0x10E]) {
                            m++;
#if OPT_SAVE_UNIFIED
                            MEM16(w) = p[at] << 8 | c;
#else
                            MEM16(w) = p[120] << 8 | c;
#endif
                            w += 2;
                        }
                    }
                    r[68] = m;
                    r[69] = s[0x10E];
                }
            }
            k++;
            s1st_frame_wait(1);
            if (k > 79)
                goto sort;
        }
#if OPT_SAVE_UNIFIED
      }
#endif
        code++;
        if (++dev > 1)
            break;
    }
sort:
    RECS[k * 76] = 0;
    RECS[0x17DC] = 0;
    RECS[0x17DD] = 0;
    RECS[0x17DE] = 0;
    RECS[0x17DF] = 0;
    RECS[0x17E0] = 0;
    o = 0;
    for (;;) {
        best = 80;
        i = 0;
        for (p = RECS; p[0]; p += 76, i++)
            if ((s8)p[27] > 9 && (s8)x032_date_cmp(p + 28, RECS + 28 + best * 76) >= 0)
                best = i;
        if (best == 80)
            break;
        ORDER[o++] = RECS + best * 76;
        RECS[best * 76 + 27] = RECS[best * 76 + 27] - 10;
    }
    ORDER[o] = RECS + i * 76;
    return ORDER;
}

/* export 18: a save's sum: the bytes after its 8-byte head, as many as its first word says (past 0x10000: "OVER
 * SIZE" and the size on the debug screen, 0x10000) */
ORIG(0x06088AC4) u32 x032_checksum(u8 *b)
{
    u32 n = MEM32(b), i, sum = 0;
    u8 *p = b + 8;
    if (n > 0x10000) {
        s1st_debug_print(0x06088AB8, 10, 10);
        s1st_debug_value(n, 10, 11);
        n = 0x10000;
    }
    for (i = 0; i < n; i++)
        sum += *p++;
    return sum;
}

/* export 19: the save buffer written to a device under a name (both kept in the system bytes: +0 the name, +12 the
 * device): its size by version (0xF31x 0x3268, 0xF32x 0x3F78, 0xF33x 0x5F18, the secret file 0xF39x 0x1BC; any
 * other: 7) in its first word, the directory entry's comment the leader's name (the codes 0x86-0x9F up by 32,
 * 0xE0-0xFD down), its date the one given or the Saturn's clock (system calls 13 and 14 around reading it, 60
 * frames at most each), the sum in the second word; then written (the tasks held) and verified: the library's
 * result */
ORIG(0x06088B30) s32 x032_save_write(s32 dev, u32 name, u8 *date)
{
    u8 dir[52], *s, *lead = 0, *clock;
    s32 size = 0, i, c, r;
    SYS_BYTES[12] = dev;
    s1st_strncpy(SYS_BYTES, name, 11);
    s = (u8 *)MEM32(SAVE_BUF);
#if OPT_SAVE_UNIFIED
    if (s[11] < 0x40 && su_is_unified(s)) {   /* a unified file (a save, or one copied; the secret file's word is 0xF390) */
        size = SU_BYTES;
        lead = s + SU_LEADER_AT;
    } else
#endif
    switch (MEMS32(s + 8) / 16 - 0xF31) {
    case 0:
        size = 0x3268;
        lead = s + 0x23F8 + s[0x10C] * 0xB0;
        break;
    case 1:
        size = 0x3F78;
        lead = s + 0x23F8 + s[0x10C] * 0xB0;
        break;
    case 2:
        size = 0x5F18;
        lead = s + 0x35D8 + s[0x10C] * 0xB0;
        break;
    case 8:
        size = 0x1BC;
        lead = (u8 *)0x0608E2F0;
        break;
#if OPT_SAVE_UNIFIED
    case 9:                                     /* SF3GLOBAL (SG_WORD, stage i): its comment its mark, "SF3GLOBAL" */
        size = SG_BYTES;
        lead = s + SG_NAME_AT;
        break;
#endif
    }
    if (!size)
        return 7;
    MEM32(MEM32(SAVE_BUF)) = size - 8;
    if (size == 0x1BC)
        s1st_debug_print(name, 10, 10);
    s1st_strncpy(dir, name, 11);
    for (i = 0; i <= 10; i++)
        dir[12 + i] = MEM8(0x06088B24 + i);
    for (i = 0; i <= 9; i++) {
        c = lead[i];
        if (!c)
            break;
        if ((u8)(c + 122) <= 25)
            c = (u8)(c + 32);
        else if ((u8)(c + 32) <= 29)
            c = (u8)(c - 32);
        dir[12 + i] = c;
    }
    dir[23] = 0;
    MEM32(dir + 28) = size;
    if (!date) {
        for (i = 0; i <= 59 && s1st_04EA0(13, 0); i++)
            s1st_frame_wait(1);
        s1st_frame_wait(3);
        clock = (u8 *)MEM32(0x06004F10);
        MEM32(dir + 44) = MEM32(clock + 4);
        MEM32(dir + 48) = MEM32(clock + 8);
        dir[36] = s1st_bcd(MEM16(dir + 44)) + 68;
        dir[37] = dir[46] & 15;
        dir[38] = s1st_bcd(dir[47]);
        dir[39] = s1st_bcd(dir[48]);
        dir[40] = s1st_bcd(dir[49]);
        for (i = 0; i <= 59 && s1st_04EA0(14, 0); i++)
            s1st_frame_wait(1);
    } else {
        dir[36] = date[0];
        dir[37] = date[1];
        dir[38] = date[2];
        dir[39] = date[3];
        dir[40] = date[4];
    }
    MEM32(dir + 24) = x032_date_pack(dir + 36);
#if OPT_SAVE_UNIFIED
    MEM32(MEM32(SAVE_BUF) + 4) = x032_checksum((u8 *)MEM32(SAVE_BUF)) + SU_SUM_ADD((u8 *)MEM32(SAVE_BUF));
#else
    MEM32(MEM32(SAVE_BUF) + 4) = x032_checksum((u8 *)MEM32(SAVE_BUF));
#endif
    s1st_task_pause(0);
    MEM8(0x06021525) = 0;
    s1st_04EA0(12, 0);
    r = x032_bup_write(dev, dir, MEM32(SAVE_BUF), 0);
    s1st_04EA0(11, 0);
    MEM8(0x06021525) = 1;
    s1st_task_resume(0);
    if (!r) {
        s1st_frame_wait(1);
        r = x032_bup_verify(dev, name, MEM32(SAVE_BUF));
    }
    return r;
}

/* a file read into the save buffer (the library's result), 8 when its sum is wrong ("BROKEN FILE" and the name on
 * the debug screen) */
ORIG(0x06088E6C) s32 x032_read(s32 dev, u8 *name)
{
    s32 r = x032_bup_read(dev, (u32)name, MEM32(SAVE_BUF));
    u8 *s = (u8 *)MEM32(SAVE_BUF);
#if OPT_SAVE_UNIFIED
    if (MEM32(s + 4) != x032_checksum(s) + SU_SUM_ADD(s)) {
#else
    if (MEM32(s + 4) != x032_checksum(s)) {
#endif
        s1st_debug_print(0x06088E60, 10, 12);
        s1st_debug_print((u32)name, 10, 13);
        r = 8;
    }
    return r;
}

/* export 20: a file read, its device and name kept in the system bytes */
ORIG(0x06088EC4) s32 x032_load(s32 dev, u8 *name)
{
    SYS_BYTES[12] = dev;
    s1st_strncpy(SYS_BYTES, (u32)name, 11);
#if OPT_SAVE_UNIFIED
    {
        s32 r = x032_read(dev, name);
        if (!su_is_unified((u8 *)MEM32(SAVE_BUF)))
            SYS_BYTES[12] = 99;                 /* an original file: no slot, so it is never written over (stage c) */
        return r;
    }
#else
    return x032_read(dev, name);
#endif
}

/* export 25: a file read and, when it reads, loaded into the game (X002 export 31) */
ORIG(0x06088EFC) s32 x032_load_game(s32 dev, u8 *name)
{
    s32 r = x032_load(dev, name);
    if (!r)
        x002_load((u8 *)MEM32(SAVE_BUF));
    return r;
}

/* export 21: a file deleted (the tasks held, system calls 12 and 11 around it) */
ORIG(0x06088F28) s32 x032_delete(s32 dev, u32 name)
{
    s32 r;
    s1st_task_pause(0);
    MEM8(0x06021525) = 0;
    s1st_04EA0(12, 0);
    r = x032_bup_delete(dev, name);
    s1st_04EA0(11, 0);
    MEM8(0x06021525) = 1;
    s1st_task_resume(0);
    return r;
}

/* export 22: a file verified against the save buffer, 8 when the buffer's sum is wrong */
ORIG(0x06088F88) s32 x032_verify(s32 dev, u32 name)
{
    s32 r = x032_bup_verify(dev, name, MEM32(SAVE_BUF));
    u8 *s = (u8 *)MEM32(SAVE_BUF);
#if OPT_SAVE_UNIFIED
    if (MEM32(s + 4) != x032_checksum(s) + SU_SUM_ADD(s))
#else
    if (MEM32(s + 4) != x032_checksum(s))
#endif
        r = 8;
    return r;
}

/* export 23: the first free file name SFORCE3<n>_01 .. _99 on a device (none: _99) */
ORIG(0x06088FC0) u8 *x032_free_name(s32 dev, s32 n)
{
    u8 dir[36];
    s32 len, a, b;
#if OPT_SAVE_UNIFIED
    su_prefix(NEW_NAME, n, 0);                  /* SF3DEF<n>_nn (stage c, names by game) */
    NEW_NAME[7] = '_';
    NEW_NAME[8] = 0;
#else
    x032_strcpy(NEW_NAME, 0x06088150);
    NEW_NAME[7] = n + '0';
    NEW_NAME[8] = '_';
    NEW_NAME[9] = 0;
#endif
    len = x032_strlen(NEW_NAME);
    NEW_NAME[len + 2] = 0;
    for (a = 0; a <= 9; a++)
        for (b = 0; b <= 9; b++) {
            if (!(a + b))
                continue;
            NEW_NAME[len] = a + '0';
            NEW_NAME[len + 1] = b + '0';
            if (!x032_bup_dir(dev, NEW_NAME, 1, dir))
                return NEW_NAME;
        }
    NEW_NAME[len] = '9';
    NEW_NAME[len + 1] = '9';
    return NEW_NAME;
}

/* export 3: the file menu (icons from 0x0608F2FE unpacked to 0x060B9000, the record 0x0609F860, kind 0, messages
 * 0x1D-0x20, icon images 40-47) opened (X021's export 17's copy), run from command pos and closed (its 8 handles
 * freed): the choice */
ORIG(0x06089084) s32 x032_menu_file(s32 pos)
{
    u8 *m = (u8 *)0x0609F860;
    s32 r, row, k, id = 40;
    s1st_decompress(0x0608F2FE, 0x060B9000);
    MEM32(m + 0xDC) = 0;
    MEM32(m + 0xF4) = 0x1D;
    MEM32(m + 0xF8) = 0x1E;
    MEM32(m + 0xFC) = 0x1F;
    MEM32(m + 0x100) = 0x20;
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++)
            MEM32(m + 0x74 + row * 16 + k * 4) = id++;
    x032_menu_open(m);
    r = x032_menu_run(m, pos, 0);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++)
            s1st_handle_free(MEM32(m + 32 + row * 16 + k * 4));
    return r;
}

/* export 4: the same for the menu 0x0609F4F0 (icons 0x0608EC54; messages 0x16, 0x17, 0x1F, 0x20), from command 0 */
ORIG(0x0608916C) s32 x032_menu_save(void)
{
    u8 *m = (u8 *)0x0609F4F0;
    s32 r, row, k, id = 40;
    s1st_decompress(0x0608EC54, 0x060B9000);
    MEM32(m + 0xDC) = 0;
    MEM32(m + 0xF4) = 0x16;
    MEM32(m + 0xF8) = 0x17;
    MEM32(m + 0xFC) = 0x1F;
    MEM32(m + 0x100) = 0x20;
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++)
            MEM32(m + 0x74 + row * 16 + k * 4) = id++;
    x032_menu_open(m);
    r = x032_menu_run(m, 0, 0);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++)
            s1st_handle_free(MEM32(m + 32 + row * 16 + k * 4));
    return r;
}

/* the same for the menu 0x0609F600 (icons 0x0608F9A0; messages 0x22, 0x1A, 0x1B, 0x22), from command 1 */
ORIG(0x06089250) s32 x032_menu_device(void)
{
    u8 *m = (u8 *)0x0609F600;
    s32 r, row, k, id = 40;
    s1st_decompress(0x0608F9A0, 0x060B9000);
    MEM32(m + 0xDC) = 0;
    MEM32(m + 0xF4) = 0x22;
    MEM32(m + 0xF8) = 0x1A;
    MEM32(m + 0xFC) = 0x1B;
    MEM32(m + 0x100) = 0x22;
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++)
            MEM32(m + 0x74 + row * 16 + k * 4) = id++;
    x032_menu_open(m);
    r = x032_menu_run(m, 1, 0);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++)
            s1st_handle_free(MEM32(m + 32 + row * 16 + k * 4));
    return r;
}

/* the same for the menu 0x0609F750 (icons 0x0608E4FC, slot 7's word, unpacked to 0x060BE000, sic: the icons are
 * built from 0x060B9000; messages 0x18, 0x22, 0x23, 0x22), from command 0; nothing calls it */
ORIG(0x06089334) s32 x032_menu_unused(void)
{
    u8 *m = (u8 *)0x0609F750;
    s32 r, row, k, id = 40;
    s1st_decompress(0x0608E4FC, 0x060BE000);
    MEM32(m + 0xDC) = 0;
    MEM32(m + 0xF4) = 0x18;
    MEM32(m + 0xF8) = 0x22;
    MEM32(m + 0xFC) = 0x23;
    MEM32(m + 0x100) = 0x22;
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++)
            MEM32(m + 0x74 + row * 16 + k * 4) = id++;
    x032_menu_open(m);
    r = x032_menu_run(m, 0, 0);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++)
            s1st_handle_free(MEM32(m + 32 + row * 16 + k * 4));
    return r;
}

/* export 0: a character's name entered: the record's name (12 characters) kept, a blank one to type in, its length
 * and its characters (the marks 0xDE and 0xDF not counted); the name's window (55, 125, 86 x 32) and the characters'
 * (210, 121, 196 x 178) with their cursors, the character's face (loaded if not, X022 exports 98, 100) as a portrait
 * at (66, 64); the input (0x06089EE0) run until it answers past 1, the page and the cursor redrawn while it answers
 * 1; then the typed name's trailing spaces dropped (a final mark kept), written to the record when set, and all
 * closed: the input's answer (-1 when a window wasn't free) */
ORIG(0x06089414) s32 x032_name_entry(s32 c)
{
    u8 *r = x002_record(c), *w;
    s32 face = x002_face(c), st = 1, x;
    s16 i, n, m;
    ENTRY[0] = 0;
    ENTRY[1] = 0;
    ENTRY[2] = 1;
    ENTRY[3] = 2;
    ENTRY[4] = 1;
    ENTRY[5] = 13;
    ENTRY[6] = 13;
    ENTRY_NAME[12] = 6;
    ENTRY_NAME[13] = 5;
    ENTRY_NAME[14] = 0;
    for (i = 0; i <= 11; i++) {
        ENTRY_NAME[i] = ' ';
        ENTRY_OLD[i] = ' ';
    }
    for (i = 0; i <= 11; i++) {
        if (!r[i])
            break;
        ENTRY_OLD[i] = r[i];
    }
    n = i;
    m = n;
    for (i = 0; i < n; i++)
        if ((u8)(ENTRY_OLD[i] + 34) <= 1)
            m--;
    ENTRY_NAME[12] = n;
    ENTRY_NAME[13] = m;
    MEM32(ENTRY_WIN) = (u32)x003_window_se(55, 125, 86, 32, 0);
    if (!MEM32(ENTRY_WIN))
        return -1;
    MEM32(ENTRY_GRID) = (u32)(w = x003_window_se(0xD2, 121, 0xC4, 0xB2, 0));
    if (!w)
        return -1;
    MEM16(MEM32(ENTRY_WIN) + 22) = 4;
    MEM16(w + 22) = 5;
    MEM32(ENTRY_CUR) = (u32)x003_export32((u32)w, 0, 13, 13, 0);
    MEM32(ENTRY_CUR2) = (u32)x003_export32(MEM32(ENTRY_WIN), 0, 13, 2, 0);
    x003_export33(MEM32(ENTRY_CUR2), 5, 22, 6);
    if (x022_face_status(face) != 1)
        x022_face_load(face);
    x022_portrait_open(face, 66, 64, 0, 0x80);
    x032_page_draw(MEM32(ENTRY_GRID), 2);
    x032_entry_type(0);
    do {
        if (st == 1) {
            if (ENTRY[2] != ENTRY[3]) {
                x032_page_draw(MEM32(ENTRY_GRID), (u8)ENTRY[2]);
                ENTRY[3] = ENTRY[2];
            }
            MEM16(MEM32(ENTRY_CUR) + 16) = ENTRY[5];
            MEM16(MEM32(ENTRY_CUR) + 18) = ENTRY[6];
            x = 107;
            if (ENTRY[4] == 1)
                x = (s16)(ENTRY[0] * 16 + 11);
            x003_export33(MEM32(ENTRY_CUR), x, (s16)ENTRY[1] * 14 + 4, 6);
        }
        s1st_frame_wait(1);
        st = (s8)x032_entry_input();
    } while (st <= 1);
    while ((s8)ENTRY_NAME[12] && ENTRY_NAME[(s8)ENTRY_NAME[12] - 1] == ' ')
        ENTRY_NAME[12] = ENTRY_NAME[12] - 1;
    if ((u8)(ENTRY_NAME[(s8)ENTRY_NAME[12]] + 34) <= 1)
        ENTRY_NAME[12] = ENTRY_NAME[12] + 1;
    if (ENTRY_NAME[12] && ENTRY_NAME[14]) {
        for (i = 0; i <= 11; i++)
            r[i] = ENTRY_NAME[i];
        r[(s8)ENTRY_NAME[12]] = 0;
    }
    x003_export34(MEM32(ENTRY_CUR));
    x003_window_close_se(MEM32(ENTRY_WIN));
    x003_window_close_se(MEM32(ENTRY_GRID));
    x022_portrait_close(face);
    x022_face_free(face);
    s1st_frame_wait(1);
    return st;
}

/* export 1: the new game's names: characters 0, 20 and 7 in turn (faces read ahead, X022 export 99), an entry's
 * answer 3 going back to the one before (from the first: -1); then the portraits closed and the loads flushed */
ORIG(0x0608974C) s32 x032_names_new_game(void)
{
    s32 r = 0;
    x022_portraits_reset();
    x022_face_prefetch(0);
    x022_face_prefetch(7);
    x022_face_prefetch(20);
    s1st_frame_wait(10);
    for (;;) {
        if (x032_name_entry(0) == 3) {
            r = -1;
            break;
        }
        for (;;) {
            if (x032_name_entry(20) == 3)
                break;
            if (x032_name_entry(7) != 3)
                goto done;
        }
    }
done:
    x022_portraits_close_all();
    s1st_load_flush();
    return r;
}

/* a page of the name entry's characters (0 0x0608FDF4, 1 0x0608FE78, 2 0x0608FEFC: 12 rows of 11, blanks skipped, the
 * marks 0xDE and 0xDF 8 right and 6 down) drawn in the window, then its five options (messages 0x2E-0x32) */
ORIG(0x060897BC) void x032_page_draw(u32 win, s32 page)
{
    u8 *t = 0, *row;
    s32 y = 2, i, j, x, c, dx, dy;
    page = (u8)page;
    x003_text_clear(win);
    x003_style_reset();
    if (page == 1)
        t = (u8 *)0x0608FE78;
    else if (page > 1) {
        if (page == 2)
            t = (u8 *)0x0608FEFC;
    } else if (!page)
        t = (u8 *)0x0608FDF4;
    for (i = 0, row = t; i <= 11; i++, row += 11, y += 14)
        for (j = 0, x = 12; j <= 10; j++, x += 16) {
            c = row[j];
            if (c == ' ')
                continue;
            dx = dy = 0;
            if ((u32)(c - 222) <= 1) {
                dx = 8;
                dy = 6;
            }
            x003_char(win, c, x + dx, y + dy);
        }
    x003_text_at(0x2E, win, 108, 100);
    x003_text_at(0x2F, win, 108, 114);
    x003_text_at(0x30, win, 108, 0x80);
    x003_text_at(0x31, win, 108, 0x8E);
    x003_text_at(0x32, win, 108, 0x9C);
}

/* an image shown in a window: a handle laid out (rec w, h; 2, src, 64) and a sprite command (x, y, scale (0: 0xFFFF),
 * 2, 0xA0, 0x2000 | flags, size, colour) linked in. -1 when X003 has no command free, else 0 */
ORIG(0x060898D0) s32 x032_image_out(u32 win, s32 *rec, u32 src, s32 flags, s32 scale)
{
    u8 *c;
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    rec[0] = (s32)x003_cmd_new();
    if (!rec[0]) return -1;
    c = (u8 *)rec[0];
    *(s16 *)(c + 8) = rec[3];
    *(s16 *)(c + 10) = rec[4];
    *(s32 *)(c + 12) = scale ? scale : 0xFFFF;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = 0x2000 | flags;
    *(s16 *)(c + 26) = rec[5] / 8 << 8 | rec[6];
    *(s16 *)(c + 24) = rec[2] >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) = 0;
    x003_cmd_link(win, c, 2);
    return 0;
}

/* the cursor (x 0-10, y 0-11) moved to the first cell of the page's kinds (0x0608FF80 for pages 0 and 1, 0x06090004
 * for 2; kinds 1-6) from where it is in a direction (1 down, 2 up, 3 right, 4 left), wrapping, the cell it is on
 * looked at first (the caller steps before): its kind to +8 and the cursor's width (13 a character, 78 an option)
 * to +10; nothing when it comes back round */
ORIG(0x060899B8) void x032_cursor_find(s16 *px, s16 *py, s32 dir)
{
    u8 *t = 0;
    s32 dx = 0, dy = 0, c;
    s16 i, stop;
    u16 page;
    dir = (u8)dir;
    if (dir == 1)
        dy = 1;
    if (dir == 2)
        dy = -1;
    if (dir == 3)
        dx = 1;
    if (dir == 4)
        dx = -1;
    page = ENTRY[2];
    if (page <= 1)
        t = (u8 *)0x0608FF80;
    else if (page == 2)
        t = (u8 *)0x06090004;
    if ((u32)(dir - 1) > 3)
        return;
    if (dir <= 2) {
        stop = *py - dy;
        if (stop < 0)
            stop = 11;
        if (stop > 11)
            stop = 0;
        i = *py;
        if (i == stop)
            return;
        do {
            if (i < 0)
                i = 11;
            if (i > 11)
                i = 0;
            c = t[i * 11 + *px];
            if (c && c <= 6) {
                *py = i;
                ENTRY[4] = t[i * 11 + *px];
                ENTRY[5] = (u16)(c - 2) > 4 ? 13 : 78;
                return;
            }
            i = i + dy;
        } while (i != stop);
    } else {
        stop = *px - dx;
        if (stop < 0)
            stop = 10;
        if (stop > 10)
            stop = 0;
        i = *px;
        if (i == stop)
            return;
        do {
            if (i < 0)
                i = 10;
            if (i > 10)
                i = 0;
            c = t[*py * 11 + i];
            if (c && c <= 6) {
                *px = i;
                ENTRY[4] = t[*py * 11 + i];
                ENTRY[5] = (u16)(c - 2) > 4 ? 13 : 78;
                return;
            }
            i = i + dx;
        } while (i != stop);
    }
}

/* the cursor's cell acted on by its kind: 1 a character typed (0x06089C50(1): 1 a character, 2 a mark; up to six
 * characters), the name redrawn, at six the cursor to the options (row 11, column 6, then down to the first), else
 * the name's cursor after the last; 2-4 the page 0-2; 5 a character deleted (0x06089DFC) and redrawn: 0; 6 done: 1 */
ORIG(0x06089B5C) s32 x032_entry_act(void)
{
    s16 r;
    switch (ENTRY[4]) {
    case 1:
        r = x032_entry_type(1);
        if ((s8)ENTRY_NAME[13] <= 5) {
            if (r == 1) {
                ENTRY_NAME[13] = ENTRY_NAME[13] + 1;
                ENTRY_NAME[12] = ENTRY_NAME[12] + 1;
            } else if (r == 2)
                ENTRY_NAME[12] = ENTRY_NAME[12] + 1;
        }
        x032_entry_blanks();
        if ((s8)ENTRY_NAME[13] > 5) {
            ENTRY[0] = 6;
            ENTRY[1] = 11;
            x032_cursor_find((s16 *)&ENTRY[0], (s16 *)&ENTRY[1], 1);
        } else
            x003_export33(MEM32(ENTRY_CUR2), (s8)ENTRY_NAME[13] * 14 + 5, 22, 6);
        return 0;
    case 2:
        ENTRY[2] = 0;
        return 0;
    case 3:
        ENTRY[2] = 1;
        return 0;
    case 4:
        ENTRY[2] = 2;
        return 0;
    case 5:
        x032_entry_delete();
        x032_entry_blanks();
        return 0;
    case 6:
        return 1;
    }
    return 0;
}

/* mode 0: the name and its blanks drawn: 1; else the character under the cursor typed (the first one typed clears the
 * record's name): a mark (0xDE, 0xDF) after a character that isn't a mark or a blank: 2; another character while
 * fewer than six: 1; else 0 (the caller counts); the name redrawn */
ORIG(0x06089C50) s32 x032_entry_type(s32 mode)
{
    u8 *t = 0;
    s32 r = 0, c, n, p;
    if (!(u8)mode) {
        x032_name_draw();
        r = 1;
        x032_entry_blanks();
        return r;
    }
    if (!ENTRY_NAME[14]) {
        ENTRY_NAME[14] = 1;
        ENTRY_NAME[12] = 0;
        ENTRY_NAME[13] = 0;
    }
    if (ENTRY[2] == 1)
        t = (u8 *)0x0608FE78;
    else if (ENTRY[2] > 1) {
        if (ENTRY[2] == 2)
            t = (u8 *)0x0608FEFC;
    } else if (!ENTRY[2])
        t = (u8 *)0x0608FDF4;
    c = t[(s16)ENTRY[1] * 11 + (s16)ENTRY[0]];
    if ((u8)(c + 34) <= 1) {
        n = (s8)ENTRY_NAME[12];
        if (n) {
            p = ENTRY_NAME[n - 1];
            if ((u8)(p + 34) > 1 && p != ' ') {
                ENTRY_NAME[n] = c;
                r = 2;
            }
        }
    } else if ((s8)ENTRY_NAME[13] <= 5) {
        r = 1;
        ENTRY_NAME[(s8)ENTRY_NAME[12]] = c;
    }
    x032_name_draw();
    return r;
}

/* the name in its window: the one typed once a key was (+14), else the record's; 14 apart from x 2, a mark over the
 * character before it; until 12 characters are read and six places used (sic: either keeps it going) */
ORIG(0x06089D58) s32 x032_name_draw(void)
{
    s16 col = 0, i = 0;
    s32 c;
    x003_text_clear(MEM32(ENTRY_WIN));
    x003_style_reset();
    do {
        if (ENTRY_NAME[14] == 1)
            c = ENTRY_NAME[i];
        else
            c = ENTRY_OLD[i];
        x003_char(MEM32(ENTRY_WIN), c, col * 14 + 2, 8);
        if ((u8)(c + 34) <= 1)
            col--;
        i++;
        col++;
    } while (i <= 11 || col <= 5);
    return 0;
}

/* the last character deleted (the first key clears the record's name): blanked, and with a mark the character under
 * it too; the name redrawn and its cursor after the last */
ORIG(0x06089DFC) void x032_entry_delete(void)
{
    s32 n;
    u8 c;
    if (!ENTRY_NAME[14]) {
        ENTRY_NAME[14] = 1;
        ENTRY_NAME[12] = 0;
        ENTRY_NAME[13] = 0;
    }
    n = (s8)ENTRY_NAME[12];
    if (n > 0) {
        c = ENTRY_NAME[n - 1];
        ENTRY_NAME[n - 1] = ' ';
        ENTRY_NAME[(s8)ENTRY_NAME[12]] = ' ';
        if ((u8)(c + 34) <= 1) {
            ENTRY_NAME[12] = ENTRY_NAME[12] - 1;
            ENTRY_NAME[(s8)ENTRY_NAME[12] - 1] = ' ';
        }
        ENTRY_NAME[12] = ENTRY_NAME[12] - 1;
        ENTRY_NAME[13] = ENTRY_NAME[13] - 1;
    }
    x032_name_draw();
    x003_export33(MEM32(ENTRY_CUR2), (s8)ENTRY_NAME[13] * 14 + 5, 22, 6);
}

/* blanks ('_') after the name's characters, up to six */
ORIG(0x06089E98) void x032_entry_blanks(void)
{
    s16 i;
    for (i = (s8)ENTRY_NAME[13]; i <= 5; i++)
        x003_char(MEM32(ENTRY_WIN), '_', i * 14 + 4, 8);
}

/* the name entry's frame: cancel (the game state's +0x106 mask) deletes a character (none typed: 3, back); confirm
 * (+0x104) acts on the cursor's cell (done: 2); Start puts the cursor on the options; up, down, right and left
 * (repeating) move it to the next cell that way, wrapping (right and left from an option go to column 0 and 5);
 * buttons 0x40, 0x20, 0x10 put it on the page options (row 7, 8, 9 of page 0, 1, 2): 1; nothing pressed: 0 */
ORIG(0x06089EE0) s32 x032_entry_input(void)
{
    u16 p, rep;
    s1st_11560();
    p = PAD_PRESSED;
    if (p & MEM16(GS + 0x106)) {
        s1st_sound(0x201);
        if (!ENTRY_NAME[12] || !ENTRY_NAME[14])
            return 3;
        x032_entry_delete();
        x032_entry_blanks();
        return 1;
    }
    if (p & MEM16(GS + 0x104)) {
        s1st_sound(0x201);
        return (s8)x032_entry_act() == 1 ? 2 : 1;
    }
    if (p & 0x800) {
        ENTRY[0] = 6;
        ENTRY[1] = 11;
        x032_cursor_find((s16 *)&ENTRY[0], (s16 *)&ENTRY[1], 1);
        return 1;
    }
    rep = PAD_REPEAT;
    if (rep & 0x1000) {
        s1st_sound(0x200);
        ENTRY[1] = ENTRY[1] - 1;
        if ((s16)ENTRY[1] < 0)
            ENTRY[1] = 11;
        x032_cursor_find((s16 *)&ENTRY[0], (s16 *)&ENTRY[1], 2);
        return 1;
    }
    if (rep & 0x2000) {
        s1st_sound(0x200);
        ENTRY[1] = ENTRY[1] + 1;
        if ((s16)ENTRY[1] > 11)
            ENTRY[1] = 0;
        x032_cursor_find((s16 *)&ENTRY[0], (s16 *)&ENTRY[1], 1);
        return 1;
    }
    if (rep & 0x8000) {
        s1st_sound(0x200);
        if ((u16)(ENTRY[4] - 2) > 4)
            ENTRY[0] = ENTRY[0] + 1;
        else
            ENTRY[0] = 0;
        if ((s16)ENTRY[0] > 10)
            ENTRY[0] = 0;
        x032_cursor_find((s16 *)&ENTRY[0], (s16 *)&ENTRY[1], 3);
        return 1;
    }
    if (rep & 0x4000) {
        s1st_sound(0x200);
        if ((u16)(ENTRY[4] - 2) > 4)
            ENTRY[0] = ENTRY[0] - 1;
        else
            ENTRY[0] = 5;
        if ((s16)ENTRY[0] < 0)
            ENTRY[0] = 10;
        x032_cursor_find((s16 *)&ENTRY[0], (s16 *)&ENTRY[1], 4);
        return 1;
    }
    if (p & 0x40) {
        s1st_sound(0x201);
        ENTRY[2] = 0;
        ENTRY[0] = 6;
        ENTRY[1] = 7;
        ENTRY[5] = 78;
        return 1;
    }
    if (p & 0x20) {
        s1st_sound(0x201);
        ENTRY[2] = 1;
        ENTRY[0] = 6;
        ENTRY[1] = 8;
        ENTRY[5] = 78;
        return 1;
    }
    if (p & 0x10) {
        s1st_sound(0x201);
        ENTRY[2] = 2;
        ENTRY[0] = 6;
        ENTRY[1] = 9;
        ENTRY[5] = 78;
        return 1;
    }
    return 0;
}

#if OPT_SAVE_UNIFIED
/* export 2 with the unified save (stage i, SAVE_FORMAT.md 11.1.3): SF3GLOBAL, the global file (save_global.h), in place
 * of the debug loop below (called only from the retail debug menu, X003's): op SG_READ (x002_main at boot) the file read
 * from the Saturn's memory or else the cartridge into the resident copy (none: marked so), SG_SHOW (before the main
 * menu's Options) its options into the game state, SG_WRITE (after it) the game state's options into the resident copy
 * and the file, written on the device it was found on, else the other; the save slot cleared (x032_save_write keeps the
 * name it wrote). READ and SHOW put the resident copy into the game state (sg_apply; nothing when there is none) and send
 * the sound output (+0xFD: 0xF4 stereo, 0xF5 mono). The library's result */
ORIG(0x0608A144) s32 x032_global(s32 op)
{
    u8 name[12], *s;
    s32 r = 0, dev, k;
    x032_bup_init();
    s = (u8 *)MEM32(SAVE_BUF);
    dev = sg_prep(op, s, name);                 /* (X039) the name, the device to try first; SG_WRITE: the file */
    for (k = 0; op != SG_SHOW && k <= 1; k++, dev = !dev)
        if (!(r = op ? x032_save_write(dev, (u32)name, 0) : x032_read(dev, name)))
            break;
    SYS_BYTES[12] = 99;                         /* (no game runs: no slot, and none named SF3GLOBAL) */
    return sg_done(op, s, r, dev);              /* (X039) READ taken; READ and SHOW into the game state */
}
#else
/* export 2: a debug loop that never returns: a new game (X002 export 10) as scenario 2's version, then each frame
 * pair A (0x400) saves (export 9) and B (0x200) loads (export 8), three frames apart */
ORIG(0x0608A144) void x032_debug_loop(void)
{
    s32 k;
    u16 p;
    for (;;) {
        k = 0;
        x002_new_game();
        MEM32(GS) = 0xF320;
        s1st_11560();
        p = PAD_PRESSED;
        if (p & 0x400)
            k = 1;
        if (p & 0x200)
            k = 2;
        if (k == 1)
            x032_save_menu();
        if (k == 2)
            x032_load_menu();
        s1st_frame_wait(3);
    }
}
#endif

/* export 24: the version's scenario digit (game state +0's bits 4-7) kept at 0x0609F9F8; its bits returned (the clamp
 * to 1 past 3 only runs for 0: never) */
ORIG(0x0608A1C0) u32 x032_scenario(void)
{
    u32 g = MEM32(GS) & 0xF0;
    MEM32(SCENARIO) = g >> 4;
    return g;
}

/* export 8: the load menu: the scenario digit kept, the devices sized (0x0608A460), the file menu from the slot 0x0608A55C
 * answers (1 or more: command 1) run with export 6 until a file loads or the menu is left (-1); then the chapter's
 * file's first 0x800 bytes to 0x06097040 and the windows' palette from them, the sound mode (+0xFD: 0xF4, else 0xF5)
 * and the play time (+4) back: 0, or -1 */
ORIG(0x0608A1F0) s32 x032_load_menu(void)
{
    s32 r = 0, pos, k;
    u32 g = MEM32(GS) & 0xF0;
    MEM32(SCENARIO) = g >> 4;
    x032_bup_init2();
    pos = (s8)x032_files_count(1, 0) > 0;
    for (;;) {
        k = x032_menu_file(pos);
        s1st_frame_wait(3);
        if (k == -1)
            r = -1;
        if (r == -1)
            break;
        if ((s8)x032_file_menu(0, (s8)k) == -1 || k > 1)
            continue;
        r = 0;
        break;
    }
    s1st_load_at(x002_chapter_file(), 0x06097040, 0, 0x800);
    x003_palette(0x06097040);
    s1st_sound(MEM8(GS + 0xFD) ? 0xF4 : 0xF5);
    MEM32(0x060214CC) = MEM32(GS + 4);
    return r;
}

/* message 0x19E at (0xA0, 0x90) shown at text speed 3 (game state +0xFC put back after) */
ORIG(0x0608A2F8) void x032_msg_19E(void)
{
    u8 sp = GS[0xFC];
    GS[0xFC] = 3;
    x003_say(0x19E, 0xA0, 0x90, 1);
    GS[0xFC] = sp;
}

/* export 9: the save menu: the scenario digit kept; with a save slot (system byte +12 not 99) the question "save
 * here?" (export 5, its label 0x0608B7AC kind 2 around it): yes (0) saves into the slot (export 13) with message 0x19E,
 * the jingle 0x105 and its wait unless event flag 0x103, then the windows closed: 0; no (1), or no slot, the file menu
 * (export 4, then export 6 command 1) until a file is saved or the menu left (-1) */
ORIG(0x0608A340) s32 x032_save_menu(void)
{
    s32 a = 1, r = 0, k;
    s8 dev;
    u32 g = MEM32(GS) & 0xF0;
    MEM32(SCENARIO) = g >> 4;
    dev = SYS_BYTES[12];
#ifdef SU_SYNC
    /* (the Synchronology's save, 25 Nov 2026; the user, round 31: "call it SF3SYNC") a game of the cut saves as
     * SF3SYNC_nn and lists those (SU_SYNC as the scenario: x032_free_name, x032_files_count, x032_list); its slot only
     * an SF3SYNC file (one Continue loaded): a slot left from another game of this power-on (the title's return keeps
     * it) is none, so "save here?" never replaces another game's file */
    if (SU_CUT) {
        MEM32(SCENARIO) = SU_SYNC;
        if (SYS_BYTES[3] != 'S')
            dev = 99;
    }
#endif
    if (dev != 99) {
        x032_label(2, 0);
        a = x032_answer0();
        x032_label(2, 1);
        s1st_frame_wait(3);
        if (!a) {
            if (!x002_flag(0x103))
                s1st_sound(0x105);
            x032_msg_19E();
#if OPT_SAVE_UNIFIED
            /* (stage e, SAVE_FORMAT.md 11.7: the COMPLETE file as a save slot; the user, round 21: "capable of being
             * overwritten by the save function of the next scenario") the slot is a Definitive file of another
             * scenario (SF3DEF<m>_nn, m 1-3 not this game's digit): the COMPLETE file this game's new game imported
             * (fm_do load k 0 and k 9 keep a unified file's slot). Picked ("save here?" yes), it is replaced: deleted,
             * and the game saved under this scenario's next free name (SF3DEF<n>_nn), which becomes the slot
             * (su_slot). An original file never gives a slot (x032_load), so it is never written over */
            su_slot(SYS_BYTES, g >> 4);         /* (X039: X032's packed room is short) */
#endif
            x032_save_now();
            if (!x002_flag(0x103))
                s1st_sound_wait();
            x003_close_all();
        }
    }
    if (a != 1 && dev != 99)
        return r;
    for (;;) {
        k = x032_menu_save();
        s1st_frame_wait(3);
        if (k == -1)
            r = -1;
        if (r == -1)
            break;
        if ((s8)x032_file_menu(1, (s8)k) == -1 || k > 1)
            continue;
        r = 0;
        break;
    }
    return r;
}

/* the BUP library set up again (export 11) */
ORIG(0x0608A460) void x032_bup_init2(void)
{
    x032_bup_init();
}

/* export 26: the complete saves (+34 1, not broken) of scenarios 1-3 (versions 0xF31x-0xF33x at +74) among the files
 * SFORCE3 on both devices (each counted when its status for 0x5F18 bytes is 0) */
ORIG(0x0608A474) s32 x032_complete_any(void)
{
    u8 st[48];
    s32 a, b, n = 0, i, cnt;
    u32 v;
    u8 **l;
    FILES[0] = 0;
    FILES[1] = 0;
    FILES[2] = 0;
    a = x032_stat(0, SZ(0x5F18), st);
    b = x032_stat(1, SZ(0x5F18), st + 24);
    if (!a)
        FILES[0] = x032_count_files(0, 0);
    if (!b)
        FILES[1] = x032_count_files(1, 0);
    FILES[2] = FILES[0] + FILES[1] + FILES[2];
    if (FILES[2] > 0) {
        l = x032_list(0);
        cnt = FILES[2];
        for (i = 0; i < cnt; i++) {
            v = *(u16 *)(l[i] + 74) >> 4;
            if ((v - 0xF31 <= 1 || v == 0xF33) && *(u16 *)(l[i] + 34) == 0x100)
                n++;
        }
    }
    return n;
}

/* export 10: files counted on both devices (FILES) for a scenario (scen, 0 the one kept at 0x0609F9F8): which 0 every
 * scenario's (1 0x3268 bytes, 2 0x3F78, 3 0x5F18, the secret file 9 0x1BC; the total added up, the last call's
 * returned); 1 this scenario's; 2 the scenario before's complete saves (for scenarios 2 and 3; for 1: 0); else, or
 * another scenario, 0x0608A67C(0, 0) */
ORIG(0x0608A55C) s32 x032_files_count(s32 which, s32 scen)
{
    s32 size = 0, n = 0, s;
    which = (s8)which;
    FILES[0] = 0;
    FILES[1] = 0;
    FILES[2] = 0;
    if (scen)
        MEM32(SCENARIO) = scen;
#if OPT_SAVE_UNIFIED && BANK_ALL
    if (which == 4)                             /* every scenario's games (x032_fm_setup: the all-in-one's Continue) */
        return (s8)x032_files_tally(SU_BYTES, 4);
#endif
    if (!which) {
        x032_files_tally(SZ(0x3268), 1);
        x032_files_tally(SZ(0x3F78), 2);
        x032_files_tally(SZ(0x5F18), 3);
        return (s8)x032_files_tally(0x1BC, 9);
    }
    s = MEM32(SCENARIO);
#ifdef SU_SYNC
    if (s == SU_SYNC)                           /* (the Synchronology's games: SF3SYNC, x032_save_menu) */
        return which == 1 ? (s8)x032_files_tally(SU_BYTES, SU_SYNC) : 0;
#endif
    if (s == 1) {
        if (which == 1) {
            size = SZ(0x3268);
            n = 1;
        } else if (which == 2)
            return 0;
    } else if (s == 2) {
        if (which == 1) {
            size = SZ(0x3F78);
            n = 2;
        } else if (which == 2) {
            size = SZ(0x3268);
            n = 1;
        }
    } else if (s == 3) {
        if (which == 1) {
            size = SZ(0x5F18);
            n = 3;
        } else if (which == 2) {
            size = SZ(0x3F78);
            n = 2;
        }
    }
    if ((u32)(MEM32(SCENARIO) - 2) <= 1 && which == 2)
        return (s8)x032_complete_tally(size, n);
    return (s8)x032_files_tally(size, n);
}

/* the files SFORCE3<n> on each device whose status for size bytes is 0 (FILES[0], [1]; else 0), added to the total
 * (FILES[2]): the total */
ORIG(0x0608A67C) s32 x032_files_tally(s32 size, s32 n)
{
    u8 st[48];
    s32 a, b;
    n = (s8)n;
    FILES[0] = 0;
    FILES[1] = 0;
    a = x032_stat(0, size, st);
    b = x032_stat(1, size, st + 24);
    if (!a)
        FILES[0] = x032_count_files(0, n);
    if (!b)
        FILES[1] = x032_count_files(1, n);
    FILES[2] = FILES[0] + FILES[1] + FILES[2];
    return FILES[2];
}

/* as 0x0608A67C, then of the total's first records in the list (export 17) the complete ones (+34 1, not broken) */
ORIG(0x0608A708) s32 x032_complete_tally(s32 size, s32 n)
{
    u8 st[48];
    s32 a, b, c = 0, i, cnt;
    u8 **l;
    n = (s8)n;
    FILES[0] = 0;
    FILES[1] = 0;
    a = x032_stat(0, size, st);
    b = x032_stat(1, size, st + 24);
    if (!a)
        FILES[0] = x032_count_files(0, n);
    if (!b)
        FILES[1] = x032_count_files(1, n);
    FILES[2] = FILES[0] + FILES[1] + FILES[2];
    if (FILES[2] > 0) {
        l = x032_list(n);
        cnt = FILES[2];
        for (i = 0; i < cnt; i++)
            if (*(s16 *)(l[i] + 34) == 0x100)
                c++;
    }
    return (s8)c;
}

/* export 6: the file menu (mode 0 load, 1 save; k the command: 0 a new game or a new file, 1 the scenario's files, 2,
 * 3 and 9 every file, 9 the scenario before's): set up by 0x0608AF1C (-1 back; 1 a new game started: 0); the list
 * (export 17) and its windows: each frame the help (0x0608B6F4), the rows, arrows, the file's details and members
 * redrawn after an input, the input (0x0608BC70: -1 back, 2 a file picked: read, unless it is broken and being
 * loaded); a picked file confirmed (0x0608B360; no: back to the list) and acted on (0x0608B124) */
ORIG(0x0608A7CC) s32 x032_file_menu(s32 mode, s32 k)
{
    s32 ret = 0, r, sel;
    u32 w1 = 0, w2 = 0, c;
    s8 in;
    u8 **l, *rec;
    mode = (s8)mode;
    k = (s8)k;
    FM_INFO_OPEN = 0;
    FM_INPUT = 1;
    FILES[3] = 0;
    FILES[4] = 0;
    FILES[5] = 0;
    FM_STATE = 0;
    FM_ACT = 0;
    FM_KIND = 0;
    FM_OPEN = 0;
    FM_SCEN = 0;
    FM_UP = 0;
    FM_DOWN = 0;
    FM_FORCE = -1;
    x032_bup_init2();
    r = (s8)x032_fm_setup(mode, k, 0, 0);
    if (r == -1)
        return -1;
    if (r == 1)
        return 0;
    if (k == 9)
        FM_KIND = 2;
    if (FM_KIND > 0 && FILES[2]) {
        l = x032_list(FM_SCEN);
        FM_LIST = l;
        if (FM_KIND == 2)
            x032_fm_import(l);
    }
    if (FM_OPEN == 1) {
        w1 = (u32)x003_window_se(51, 92, 82, 0x88, 0);
        if (!w1)
            return -1;
        w2 = (u32)x003_window_se(0xCF, 92, 0xCA, 0x88, 0);
        if (!w2)
            return -1;
        c = (u32)x003_export32(w1, 0, 72, 26, 0);
        FM_CUR = c;
        x003_export33(c, 9, 7, 6);
        x032_fm_members(FM_LIST, w2, 0);
        x032_fm_device(w2, FM_LIST[0][27], 0);
again:
        ret = 0;
        for (;;) {
            if (!FM_INFO_OPEN)
                x032_fm_info(k, mode);
            if (FM_STATE == 1) {
                in = FM_INPUT;
                if (in > 0) {
                    if (in == 1) {
                        x032_fm_arrows(w1);
                        if (FILES[2] > 0)
                            x032_fm_rows(FM_LIST, w1);
                    }
                    if (FILES[2] > 0) {
                        x032_fm_detail(FM_LIST, w2);
                        x032_fm_members(FM_LIST, w2, 1);
                    }
                    FM_INPUT = 0;
                }
                sel = x032_fm_input(FM_CUR);
                FM_INPUT = sel;
                if ((s8)sel == -1) {
                    FM_STATE = 0;
                    FM_ACT = 0;
                    ret = -1;
                    break;
                }
                if ((s8)sel == 2) {
                    if (FM_LIST[FILES[4]][35] && !mode && k == 1)
                        s1st_sound(0x202);
                    else {
                        FM_STATE = 2;
                        FM_ACT = 1;
                        rec = FM_LIST[FILES[4]];
                        x032_read((s8)rec[27], rec);
                        s1st_frame_wait(1);
                        break;
                    }
                }
            }
            s1st_frame_wait(1);
        }
    }
    r = 0;
    if (FM_ACT == 1) {
        if (FM_INFO_OPEN == 1) {
            x003_window_close_se(FM_INFO_WIN);
            FM_INFO_OPEN = 0;
        }
        r = (s8)x032_fm_confirm(mode, k);
        if (r == -1) {
            ret = -1;
            if (FM_STATE == 2) {
                FM_STATE = 1;
                goto again;
            }
            if (!FM_STATE)
                FM_ACT = 0;
        }
    }
    if (FM_OPEN == 1) {
        x003_export34(FM_CUR);
        if (FM_UP == 1)
            x003_export34(FM_UP_CUR);
        if (FM_DOWN == 1)
            x003_export34(FM_DOWN_CUR);
        x032_fm_close(w1, w2);
    }
    if (FM_ACT == 1)
        ret = (s8)x032_fm_do(mode, k, FM_LIST, r);
    return ret;
}

/* the file menu's two windows closed, the members' handles freed (records 14, then 0-13), the help window closed */
ORIG(0x0608AB70) void x032_fm_close(u32 w1, u32 w2)
{
    s16 i;
    x003_window_close_se(w1);
    x003_window_close_se(w2);
    s1st_frame_wait(1);
    s1st_handle_free(MEM32(FM_RECS + 14 * 28 + 4));
    for (i = 0; i <= 13; i++)
        s1st_handle_free(MEM32(FM_RECS + i * 28 + 4));
    if (FM_INFO_OPEN == 1) {
        x003_window_close_se(FM_INFO_WIN);
        FM_INFO_OPEN = 0;
    }
}

/* the list's arrows: up while rows are hidden above (FILES[3] the top row), down while more than four rows are left
 * from it (FILES[2] the files) */
ORIG(0x0608ABEC) s32 x032_fm_arrows(u32 w)
{
    u32 c;
    if (FILES[3] > 0 && !FM_UP) {
        FM_UP = 1;
        c = (u32)x003_export32(w, 1, 0xC000, 0, 0);
        FM_UP_CUR = c;
        x003_export33(c, -40, -52, 1);
    } else if (FILES[3] <= 0 && FM_UP == 1) {
        FM_UP = 0;
        x003_export34(FM_UP_CUR);
    }
    if (FILES[3] + 3 < FILES[2] - 1 && !FM_DOWN) {
        FM_DOWN = 1;
        c = (u32)x003_export32(w, 1, 0x4000, 0, 0);
        FM_DOWN_CUR = c;
        x003_export33(c, -40, 52, 6);
    } else if (FILES[3] + 3 >= FILES[2] - 1 && FM_DOWN == 1) {
        FM_DOWN = 0;
        x003_export34(FM_DOWN_CUR);
    }
    return 0;
}

/* the selected file's (FILES[4]) force: its members' faces (+40, class << 8 | character; +68 the count, 14 at most)
 * in three rows of four (x 31 + 35 column, y 49 + 34 row) and a fifth column of two (members 12 and 13, x 0xAB),
 * empty cells blank, each by its class's tier (the fifth column's from members 4 and 8, sic: the grid's index taken
 * for column 4); a new active force (+69, the save's +0x10E) has its face set loaded (0x0608D9F4), mode 1 laying the
 * 14 records out first */
ORIG(0x0608ACDC) s32 x032_fm_members(u8 **list, u32 w, s32 mode)
{
    u8 *r = list[FILES[4]];
    s16 *m = (s16 *)(r + 40);
    s32 n = r[68], f, c, v;
    s16 i, j;
    if (n > 14)
        n = 14;
    f = r[69];
    if (FM_FORCE != (u32)f) {
        FM_FORCE = f;
        if (mode == 1)
            for (i = 0; i <= 13; i++)
                x032_face_out(w, FM_RECS + i * 28, 0, (s16)(i % 5), (s16)(i / 5), 0x10000, 1, 1, 0);
        x032_force_load(FM_FORCE);
    }
    for (i = 0; i <= 3; i++)
        for (j = 0; j <= 2; j++) {
            c = i + j * 4;
            if (c >= n)
                x032_face_out(w, FM_RECS + c * 28, 0, 35 * i + 31, 34 * j + 49, 0x10000, mode, 1, 0);
            else {
                v = m[c];
                if (v < 0)
                    v += 0xFF;
                x032_face_out(w, FM_RECS + c * 28, (u8)m[c], 35 * i + 31, 34 * j + 49, 0x10000, mode, 0,
                              x032_class_tier((s16)s1st_asr8(v)));
            }
        }
    for (j = 0; j <= 1; j++) {
        if (j + 12 >= n)
            x032_face_out(w, FM_RECS + (12 + j) * 28, 0, 0xAB, 34 * j + 49, 0x10000, mode, 1, 0);
        else {
#if OPT_FIX_SAVE_LIST_FACES
            v = m[12 + j];
#else
            v = m[j * 4 + 4];
#endif
            if (v < 0)
                v += 0xFF;
            x032_face_out(w, FM_RECS + (12 + j) * 28, (u8)m[12 + j], 0xAB, 34 * j + 49, 0x10000, mode, 0,
                          x032_class_tier((s16)s1st_asr8(v)));
        }
    }
    return 0;
}

/* a class's tier: 0 up to 31, 1 up to 71, else 2 */
ORIG(0x0608AF00) s32 x032_class_tier(s32 c)
{
    if (c > 71)
        return 2;
    return c > 31;
}

#if OPT_SAVE_UNIFIED
/* (US3 B, 2 Dec 2026; US5 B / US6 B, 3 Dec 2026, the owner: a list to choose from, and his three lines) the original saves
 * the unified save may be written over when the Saturn's memory has no room for it: the memory (device 0) ready, and a
 * listed file SFORCE3<1-3>_nn (x032_list's records newest first, +27 its device); US7 B: every such file (the directory
 * entry's +32, the BUP's BupDir.blocksize, summed) when the memory's free blocks (the status's +16, BupStat.freeblock) with
 * all of them together reach the unified file's (SU_BLOCKS), else none. Their records into out[] (RP_MAX at most, 0-ended): their number, 0 none (the original's refusal stands).
 * x032_list reads files into the save buffer: call it before the game is saved into it (x032_fm_do) */
#define RP_MAX 8
static inline __attribute__((always_inline)) s32 x032_replace_find(u8 **out)
{
    u8 st[24], dir[36], **l, *r;
    s32 i, n = 0, sum = 0;
    if (x032_stat(0, SU_BYTES, st))
        return 0;
    l = x032_list(0);
    for (i = 0; l[i][0] && n < RP_MAX; i++) {
        r = l[i];
        if (r[27] || r[2] != 'O' || (u8)(r[7] - '1') > 2 || !x032_bup_dir(0, r, 1, dir))
            continue;
        sum += MEM16(dir + 32);
        out[n++] = r;
    }
    out[n] = 0;
    if (MEM32(st + 16) + sum < SU_BLOCKS)       /* (US7 B) all of them together would not make room: no offer */
        return 0;
    return n;
}

/* an ASCII line's width in the engine's font (each glyph's own width, the first halfword of its 26 bytes in the font at
 * *0x00200000, as x003_char takes it): the windows are sized to the lines, as the game's own help line is */
static inline __attribute__((always_inline)) s32 x032_str_px(const u8 *s)
{
    u8 *f = (u8 *)MEM32(0x00200000);
    s32 w = 0;
    for (; *s; s++)
        if (*s >= 32)
            w += MEM16(f + (*s - 32) * 26);
    return w;
}

/* the offer: the game's own file list (its two windows: the rows, the picked file's details and faces) holding the original
 * saves in out[0..n-1] (the order of the list: newest first), under a help window with the owner's first two lines ("Not
 * enough room in storage." / "Which save do you want to overwrite?"); the cancel button leaves (0), the confirm button
 * picks: the help window gives way to a label window with the third line ("This save will be permanently lost", at the
 * place of the delete question's label, 0xA0, 0xB6) and the game's own yes / no (x032_answer0, as the delete question's), the
 * confirm button first let go. Yes: *pick the record, 1; else 0. The list's variables (FILES[2..5], FM_*) as they were */
static inline __attribute__((always_inline)) s32 x032_replace_ask(u8 **out, s32 n, u8 **pick)
{
    u32 t1[SRT_FULL_WORDS], t2[SRT_ASK_WORDS], t3[SRT_LOST_WORDS], w1, w2, c, h;
    u8 **keep_list = FM_LIST;
    s8 keep_state = FM_STATE, keep_input = FM_INPUT, keep_up = FM_UP, keep_down = FM_DOWN, keep_info = FM_INFO_OPEN;
    s8 keep3 = FILES[3], keep4 = FILES[4], keep5 = FILES[5], keep2 = FILES[2], sel;
    u32 keep_force = FM_FORCE;
    s32 a = 1, wid, v;
    SRT_SET_FULL((u8 *)t1);
    SRT_SET_ASK((u8 *)t2);
    SRT_SET_LOST((u8 *)t3);
    w1 = (u32)x003_window_se(51, 92, 82, 0x88, 0);
    if (!w1)
        return 0;
    w2 = (u32)x003_window_se(0xCF, 92, 0xCA, 0x88, 0);
    if (!w2) {
        x003_window_close_se(w1);
        return 0;
    }
    FM_LIST = out;
    FM_STATE = 1;
    FM_INPUT = 1;
    FM_UP = 0;
    FM_DOWN = 0;
    FM_INFO_OPEN = 0;
    FM_FORCE = (u32)-1;
    FILES[2] = n;
    FILES[3] = 0;
    FILES[4] = 0;
    FILES[5] = 0;
    c = (u32)x003_export32(w1, 0, 72, 26, 0);
    FM_CUR = c;
    x003_export33(c, 9, 7, 6);
    x032_fm_members(out, w2, 0);
    x032_fm_device(w2, 0, 0);
    wid = x032_str_px((u8 *)t1);
    v = x032_str_px((u8 *)t2);
    if (v > wid)
        wid = v;
    h = (u32)x003_window_se(0xA0, 0xCA, wid, 32, 0);
    x003_text_clear(h);
    x003_style_reset();
    x003_string((u32)t1, h, 0, 0);
    x003_string((u32)t2, h, 0, 16);
    for (;;) {
        if (FM_INPUT > 0) {
            if (FM_INPUT == 1) {
                x032_fm_arrows(w1);
                x032_fm_rows(out, w1);
            }
            x032_fm_detail(out, w2);
            x032_fm_members(out, w2, 1);
            FM_INPUT = 0;
        }
        sel = (s8)x032_fm_input(FM_CUR);
        FM_INPUT = sel;
        if (sel == -1 || sel == 2)
            break;
        s1st_frame_wait(1);
    }
    x003_window_close_se(h);
    if (sel == 2) {
        *pick = out[FILES[4]];
        wid = x032_str_px((u8 *)t3);
        h = (u32)x003_window_se(0xA0, 0xB6, wid, 16, 0);
        x003_text_clear(h);
        x003_style_reset();
        x003_string((u32)t3, h, 0, 0);
        while (PAD_HELD)
            s1st_frame_wait(1);
        a = x032_answer0();
        x003_window_close_se(h);
    }
    x003_export34(FM_CUR);
    if (FM_UP == 1)
        x003_export34(FM_UP_CUR);
    if (FM_DOWN == 1)
        x003_export34(FM_DOWN_CUR);
    x032_fm_close(w1, w2);
    FM_LIST = keep_list;
    FM_STATE = keep_state;
    FM_INPUT = keep_input;
    FM_UP = keep_up;
    FM_DOWN = keep_down;
    FM_INFO_OPEN = keep_info;
    FM_FORCE = keep_force;
    FILES[2] = keep2;
    FILES[3] = keep3;
    FILES[4] = keep4;
    FILES[5] = keep5;
    return sel == 2 && !a;
}
#endif

/* the file menu's set-up (mode 0 load, 1 save; k its command): load k 0 a new game (a device problem's message first,
 * 0x0608B498 kind 0; scenarios past 1 with complete saves of the one before ask (label 1) whether to carry one over:
 * no, the names (export 1: -1 back, else 1); yes, the scenario before's files listed (none: message 5, -1)); save k 0
 * a new file (message 4 when neither device has room: -1). k 1 the scenario's files, else every file, listed when
 * there are any (else messages 10 (load) or 6 (save) for k 1, 7 for 2, 8 for 3: -1): 0 */
ORIG(0x0608AF1C) s32 x032_fm_setup(s32 mode, s32 k, s32 a, s32 b)
{
    s32 all = 0, n, ans;
#if OPT_SAVE_UNIFIED
    u8 *cand[RP_MAX + 1];
#endif
    mode = (s8)mode;
    k = (s8)k;
    if (k == 0) {
        if (mode == 0) {
            n = (s8)x032_dev_problem(0, 0);
            if (n)
                x032_fm_message(n, a, b, 1);
            x002_new_game();
            GS_KEPT = MEM32(GS);
            ans = 1;
            if ((s32)MEM32(SCENARIO) > 1 && (s8)x032_files_count(2, 0) > 0) {
                x032_label(1, 0);
                ans = (s8)x032_answer0();
                x032_label(0, 1);
            }
            if (ans == 1)
                return x032_names_new_game() == -1 ? -1 : 1;
            if (ans)
                return -1;
            FM_SCEN = MEM32(SCENARIO) - 1;
            if (FM_SCEN <= 0) {
                x032_fm_message(5, a, b, 1);
                return -1;
            }
            FM_STATE = 1;
            FM_OPEN = 1;
            FM_KIND = 2;
        } else if (mode == 1) {
            if ((s8)x032_dev_problem(0, 0) == 9
#if OPT_SAVE_UNIFIED
                && !x032_replace_find(cand)    /* (US3 B) an original save to offer: the device menu follows, the offer there */
#endif
                ) {
                x032_fm_message(4, a, b, 0);
                return -1;
            }
            FM_ACT = 1;
        }
        return 0;
    }
    if (k == 1) {
        all = 1;
        FM_SCEN = MEM32(SCENARIO);
#if OPT_SAVE_UNIFIED && BANK_ALL
        /* (the all-in-one Definitive, SAVE_FORMAT.md 11.2) Continue lists every scenario's games, whichever scenario's
         * Gabriel scene opened the file menu: S1's, S2's and S3's, unified and original (n 4 in x032_list); the save's
         * word then takes the game into its own bank (banks.c bank_after_load). Saving over a file (save k 1) keeps
         * the scenario's own */
        if (!mode)
            FM_SCEN = all = 4;
#endif
    } else if (k == 2 || k == 3 || k == 9)
        FM_SCEN = 0;
    if ((s8)x032_files_count(all, 0) > 0) {
        FM_KIND = 1;
        FM_STATE = 1;
        FM_OPEN = 1;
        return 0;
    }
    if (!mode && k == 1)
        x032_fm_message(10, a, b, 1);
    if (mode == 1 && k == 1)
        x032_fm_message(6, a, b, 1);
    if (k == 2)
        x032_fm_message(7, a, b, 1);
    if (k == 3)
        x032_fm_message(8, a, b, 1);
    return -1;
}

/* a picked file acted on (r: 0x0608B360's answer, a device; -1 nothing): load k 0 the scenario before's save loaded
 * (export 20, X002 export 31), the game state's first word put back (the new game's) and the names asked (export 1);
 * load k 1 the file loaded; save k 0 a new file on device r, save k 1 the file deleted (export 21) and saved again on
 * its device, both with message 0x19E, X002 export 30 and 0x0608B418 (the jingle 0x105 and its wait unless event flag
 * 0x103); k 2 the file (read when picked) copied to device r; k 3 deleted after the question (label 0; no: the list
 * closed, -1); k 9 loaded and carried over (X002 export 32); after 2, 3 and 9 the save slot byte 99: 0 */
ORIG(0x0608B124) s32 x032_fm_do(s32 mode, s32 k, u8 **list, s32 r)
{
    s32 dev;
    u8 *rec;
    mode = (s8)mode;
    k = (s8)k;
    dev = (s8)r;
    if (dev == -1)
        return -1;
    if (k == 0 || k == 1) {
        if (mode == 0) {
            rec = list[FILES[4]];
            x032_load((s8)rec[27], rec);
#if OPT_SAVE_UNIFIED
            if (k == 0)                         /* the scenario before's file into the new game (stage d) */
                su_import((u8 *)MEM32(SAVE_BUF));
            else
#endif
            x002_load((u8 *)MEM32(SAVE_BUF));
            if (k == 0) {
                MEM32(GS) = GS_KEPT;
                x032_names_new_game();
            }
            return 0;
        }
        if (mode != 1)
            return 0;
        if (k == 1) {
            rec = list[FILES[4]];
            dev = (s8)rec[27];
            x032_delete(dev, (u32)rec);
        }
        if (!x002_flag(0x103))
            s1st_sound(0x105);
        x032_msg_19E();
        x002_save((u8 *)MEM32(SAVE_BUF));
        if ((s8)x032_fm_write(list, dev, (s8)MEM32(SCENARIO), 1))
            return -1;
        if (!x002_flag(0x103))
            s1st_sound_wait();
        x003_close_all();
        return 0;
    }
    if (k == 2) {
#ifdef SU_SYNC
        /* (the Synchronology) a copy of an SF3SYNC file is one too (its word is the scenario it was saved in) */
        if ((s8)x032_fm_write(list, dev, list[FILES[4]][3] == 'S' ? SU_SYNC
                                         : (MEM32((u8 *)MEM32(SAVE_BUF) + 8) & 0xF0) >> 4, 0))
            return -1;
#else
        if ((s8)x032_fm_write(list, dev, (MEM32((u8 *)MEM32(SAVE_BUF) + 8) & 0xF0) >> 4, 0))
            return -1;
#endif
    } else if (k == 3) {
        x032_label(0, 0);
        while (PAD_HELD)
            s1st_frame_wait(1);
        if (x032_answer0() == 1) {
            x032_label(0, 1);
            FM_STATE = 0;
            return -1;
        }
        x032_label(0, 1);
        s1st_frame_wait(4);
        rec = list[FILES[4]];
        x032_delete((s8)rec[27], (u32)rec);
    } else if (k == 9) {
        rec = list[FILES[4]];
        x032_load((s8)rec[27], rec);
        x002_carry((u8 *)MEM32(SAVE_BUF));
#if OPT_SAVE_UNIFIED
        return 0;                               /* (stage e) the carried file's slot kept: a unified COMPLETE file's
                                                 * (x032_load; an original file's is none), for x032_save_menu to offer */
#endif
    } else
        return 0;
    SYS_BYTES[12] = 99;
    return 0;
}

/* a picked file confirmed: a new file saved (k 0) or a copy (k 2) asks for the device (0x0608B3A0: it, or -1); else 0 */
ORIG(0x0608B360) s32 x032_fm_confirm(s32 mode, s32 k)
{
    mode = (s8)mode;
    k = (s8)k;
    if ((!k && mode == 1) || k == 2)
        return (s8)x032_fm_dev_pick(mode, k);
    return 0;
}

/* the device menu (0x06089250: 1 the Saturn's memory, 2 the cartridge; back, 0 or 3: -1): the device (0, 1), unless
 * 0x0608B498 (kind 1) finds a problem: its message (no room, 3, as 4 for a new file), -1 */
ORIG(0x0608B3A0) s32 x032_fm_dev_pick(s32 mode, s32 k)
{
    s32 d, p;
#if OPT_SAVE_UNIFIED
    s32 n;
#endif
    mode = (s8)mode;
    k = (s8)k;
    d = (s8)x032_menu_device();
    if (d == -1 || !d || d == 3)
        return -1;
    if (d == 1)
        d = 0;
    if (d == 2)
        d = 1;
    p = (s8)x032_dev_problem(d, 1);
    if (p <= 0)
        return d;
#if OPT_SAVE_UNIFIED
    if (p == 3 && mode == 1 && !k && !d) {      /* (US3 B) the Saturn's memory full for a new file: offer an original save's room */
        u8 *cand[RP_MAX + 1], *o;
        n = x032_replace_find(cand);
        while (n) {                             /* (US7 B) the list comes again after each deletion until there is room */
            if (!x032_replace_ask(cand, n, &o))
                return -1;                      /* no (or the cancel button): nothing more deleted, nothing written */
            x032_delete(0, (u32)o);
            p = (s8)x032_dev_problem(d, 1);
            if (p <= 0)
                return d;
            n = x032_replace_find(cand);
        }
    }
#endif
    if (mode == 1 && !k && p == 3)
        p = 4;
    x032_fm_message(p, 0, 0, 1);
    return -1;
}

/* the save buffer written to a device under its next free name for a scenario (exports 23 and 19): mode 1 dated now,
 * else with the picked file's date (+28): 0 */
ORIG(0x0608B418) s32 x032_fm_write(u8 **list, s32 dev, s32 scen, s32 mode)
{
    u8 *date;
    dev = (s8)dev;
    scen = (s8)scen;
    mode = (s8)mode;
    s1st_frame_wait(3);
    if (mode == 1)
        x032_save_write(dev, (u32)x032_free_name(dev, scen), 0);
    else {
        date = list[FILES[4]] + 28;
        x032_save_write(dev, (u32)x032_free_name(dev, scen), date);
    }
    return 0;
}

/* a device's problem with this scenario's save size (1 0x3268, 2 0x3F78, 3 0x5F18; kind 0 tests 0 for 1, sic: there
 * scenario 1 sizes 0), as a message number (0x0608B5C0): kind 0 either device: both status 2 (unformatted): 11; one
 * of status other than 1 and 2 with room (the library's count of saves that fit, +20): 0; else 9. Kind 1 device dev:
 * status 1 (none): 1; 2: 2 (the cartridge: 12); no room: 3; else 0. Another kind: 0 */
ORIG(0x0608B498) s32 x032_dev_problem(s32 dev, s32 kind)
{
    u8 st[48];
    s32 size = 0, s, a, b;
    kind = (s8)kind;
    if (!kind) {
        s = MEM32(SCENARIO);
#ifdef SU_SYNC
        if (s == SU_SYNC)                       /* (the Synchronology's: every unified save is one size) */
            s = 3;
#endif
        if (s == 2)
            size = SZ(0x3F78);
        else if (s > 2) {
            if (s == 3)
                size = SZ(0x5F18);
        } else if (!s)
            size = SZ(0x3268);
        a = x032_stat(0, size, st);
        b = x032_stat(1, size, st + 24);
        if (a == 2 && b == 2)
            return 11;
        if ((u32)(a - 1) > 1 && MEM32(st + 20))
            return 0;
        if ((u32)(b - 1) > 1 && MEM32(st + 44))
            return 0;
        return 9;
    }
    if (kind != 1)
        return 0;
    s = MEM32(SCENARIO);
#ifdef SU_SYNC
    if (s == SU_SYNC)
        s = 3;
#endif
    if (s == 2)
        size = SZ(0x3F78);
    else if (s > 2) {
        if (s == 3)
            size = SZ(0x5F18);
    } else if (s == 1)
        size = SZ(0x3268);
    a = x032_stat(dev, size, st);
    if (a == 1)
        return 1;
    if (a == 2) {
        if (!dev)
            return 2;
        if (dev == 1)
            return 12;
    }
    return MEM32(st + 20) ? 0 : 3;
}

/* file-menu message n (1-14: 9, 15, 7, 8, 36, 37, 38, 39, 12 with the blocks this scenario's save needs (203, 255,
 * 381), 40, 41, 16, 43, 42; else 0) at (0xA0, 0x8A for 2 and 9, else 0xCA), the message windows closed after it;
 * flag 1 closes the list's windows (a, b) first: -1 */
ORIG(0x0608B5C0) s32 x032_fm_message(s32 n, u32 a, u32 b, s32 flag)
{
    s32 m = 0, s;
    n = (s8)n;
    if ((s8)flag == 1 && FM_OPEN == 1 && a && b) {
        x032_fm_close(a, b);
        FM_OPEN = 0;
    }
    switch (n) {
    case 1:
        m = 9;
        break;
    case 2:
        m = 15;
        break;
    case 3:
        m = 7;
        break;
    case 4:
        m = 8;
        break;
    case 5:
        m = 36;
        break;
    case 6:
        m = 37;
        break;
    case 7:
        m = 38;
        break;
    case 8:
        m = 39;
        break;
    case 9:
        m = 12;
        s = MEM32(SCENARIO);
#ifdef SU_SYNC
        if (s == SU_SYNC)
            s = 3;
#endif
        if (s == 1)
            x003_msg_arg_set(BLK(0xCB), 5);
        else if (s == 2)
            x003_msg_arg_set(BLK(0xFF), 5);
        else if (s == 3)
            x003_msg_arg_set(BLK(0x17D), 5);
        break;
    case 10:
        m = 40;
        break;
    case 11:
        m = 41;
        break;
    case 12:
        m = 16;
        break;
    case 13:
        m = 43;
        break;
    case 14:
        m = 42;
        break;
    }
    x003_say(m, 0xA0, n == 9 || n == 2 ? 0x8A : 0xCA, 1);
    x003_close_all();
    return -1;
}

/* the file menu's help line for command k (0 message 21; 1 load 20, save 19; 2 17; 3 18; 4 42; else 0) in a window at
 * (0xA0, 0xCA) its width: the help window open */
ORIG(0x0608B6F4) s32 x032_fm_info(s32 k, s32 mode)
{
    s32 m = 0;
    u32 w;
    k = (s8)k;
    mode = (s8)mode;
    switch (k) {
    case 0:
        m = 21;
        break;
    case 1:
        if (!mode)
            m = 20;
        if (mode == 1)
            m = 19;
        break;
    case 2:
        m = 17;
        break;
    case 3:
        m = 18;
        break;
    case 4:
        m = 42;
        break;
    }
    w = (u32)x003_window_se(0xA0, 0xCA, x003_msg_width(m), 16, 0);
    FM_INFO_WIN = w;
    FM_INFO_OPEN = 1;
    x003_text_clear(w);
    x003_style_reset();
    x003_text_at(m, FM_INFO_WIN, 0, 0);
    return 0;
}

/* a label over the menus (kind 1 message 42, 0 43, 2 44; else 0) in a window at (0xA0, 0xB6) its width; or (close)
 * that window closed: 0 */
ORIG(0x0608B7AC) s32 x032_label(s32 kind, s32 close)
{
    s32 m = 0;
    u32 w;
    kind = (s8)kind;
    if ((s8)close) {
        x003_window_close_se(LABEL_WIN);
        return 0;
    }
    if (kind == 1)
        m = 42;
    else if (kind == 2)
        m = 44;
    else if (kind == 0)
        m = 43;
    w = (u32)x003_window_se(0xA0, 0xB6, x003_msg_width(m), 16, 0);
    LABEL_WIN = w;
    x003_text_clear(w);
    x003_style_reset();
    x003_text_at(m, LABEL_WIN, 0, 0);
    return 0;
}

/* the list's rows from the top one (FILES[3]), four at most: each file's leader's name (+12) and play time (+36) */
ORIG(0x0608B85C) s32 x032_fm_rows(u8 **list, u32 w)
{
    s16 i, row = 0, last;
    x003_text_clear(w);
    x003_style_reset();
    i = FILES[3];
    last = FILES[2] > 3 ? (s16)(FILES[3] + 3) : FILES[2];
    if (last >= FILES[2])
        last = FILES[2] - 1;
    for (; i <= last; i++, row++) {
        x003_string((u32)(list[i] + 12), w, 9, row * 28 + 4);
        x032_time_out(w, MEM32(list[i] + 36), (s16)(row * 28 + 18));
    }
    return 0;
}

/* (OPT_SAVE_UNIFIED; playtest P14, 25 Nov 2026) the details' first row laid out for the translated text: the class name
 * from x 12, "Lv" (14 pixels) and the level 16 pixels after it (two digits, 16 pixels), "Scen." (message 0x2D, 31 pixels),
 * the scenario's digit at 0xBA. The original's "Lv" at 72 left 60 pixels for the class, and the translated names run to
 * 93 (Sacred Dragon; Pegasus Knight 92, Dragon Master 91; Synbios's Swordsman 70: the user's "'Lv' is clipping with the
 * class name"), measured with each bank's own font over every text bank of the all-in-one (S3's root, S1's and S2's
 * folders: the same 107 names, message 0x19F + class, in all three; the X033 builds' 142 class rows use 83 of them).
 * "Lv" from 109 (12 + 93 + 4), the level 125-141, "Scen." 147-178, the digit 186-194 as before */
#if OPT_SAVE_UNIFIED
#define FM_LV_X             109
#define FM_SCN_X            147
#else
#define FM_LV_X             TRV(X032_FM_LV_X)
#define FM_SCN_X            0x8A
#endif
#if OPT_FIX_LEVEL_LABEL
#define FILE_LV_STR         LVL_L_STR
#else
#define FILE_LV_STR         0x0608B920
#endif

/* (4 Dec 2026, SY3; the owner, round 87: "A) 'Sync. <n>' in place of 'Scen. <n>' in the save list") the details' label before the
 * scenario's digit: message 0x2D ("Scen.") for every file but a Synchronology game's (SF3SYNC_nn: the list record's name at +0,
 * 'S' at 3 and 'Y' at 4; SF3DEF<n> has 'D', the originals' SFORCE3<n> 'R', SF3_PREM '_'), which shows "Sync." drawn as an ASCII
 * string at the same x (a local buffer: x003_string draws at once, as "Lv" is). No message of the text banks is used or added */
#ifdef SU_SYNC
static inline __attribute__((always_inline)) void x032_scen_label(u8 *r, u32 w)
{
    u8 t[8];
    if (r[3] == 'S' && r[4] == 'Y') {
        t[0] = 'S'; t[1] = 'y'; t[2] = 'n'; t[3] = 'c'; t[4] = '.'; t[5] = 0;
        x003_string((u32)t, w, FM_SCN_X, -2);
    } else
        x003_text_at(0x2D, w, FM_SCN_X, -2);
}
#else
#define x032_scen_label(r, w) x003_text_at(0x2D, w, FM_SCN_X, -2)
#endif

/* (17 Dec 2026, pn1; the lead's PN-B) an original S3 file's place in the details is message 0x20A + its scene of the text
 * loaded. S3's text banks hold S3's names there, but each S1 or S2 text bank its own scenario's (tools/text/place_names.py,
 * the owner's PN 1 "A"), so while S1's or S2's bank is loaded no place for such a file: their churches' save menu (export
 * 9) and the debug menu's Sav and Lod reach Copy and Delete (commands 2 and 3: every file, S3's originals too) and, in the
 * all-in-one, Continue (every scenario's games). With S3's bank (or without the layer) as before */
#if OPT_SCENARIO_BANKS
#define FM_S3_PLACE         (!BANK_LAYER_READY || (u32)(BANK_ACTIVE - 1) > 1)
#else
#define FM_S3_PLACE         1
#endif
#if OPT_SAVE_UNIFIED
#define FM_ORIGINAL(r)      (!(r)[26])                  /* an original file: S3's text names its scene */
#else
#define FM_ORIGINAL(r)      1
#endif

/* the picked file's details: broken, message 11 and the file's name; else by its version (+74): S1's (0xF310) and
 * S2's (0xF321) the leader's class (message 0x19F + class, +70), "Lv" and level (+71),
 * COMPLETE (+34), message 0x2D and the scenario digit; S3's (0xF331) the class, level and the scene's name (message
 * 0x20A + scene, +72, right-aligned at 0xC4) in COMPLETE's place; the secret file (0xF390) "Secret File"; then its
 * device's icon (+27) */
ORIG(0x0608B948) void x032_fm_detail(u8 **list, u32 w)
{
    u8 *r = list[FILES[4]];
    u32 v;
    LVL_L_DECL;                                 /* outside the #if: the PC turns option blocks into if blocks */
#if OPT_FIX_LEVEL_LABEL
    LVL_L_SET();                                /* the details' "Lv" (0x0608B920 on the disc) read "L" (FIX_LEVEL_LABEL) */
#endif
    x003_text_clear(w);
    x003_style_reset();
    if (r[35]) {
        x003_text_at(11, w, 12, 13);
        x003_string((u32)r, w, 12, 110);
    } else {
        v = *(u16 *)(r + 74);
        if (v == 0xF310) {                        /* the translation: "Lv" at 88, the level at 104 (TRV) */
            x003_string(FILE_LV_STR, w, FM_LV_X, -2);
            x003_text_at(r[70] + 0x19F, w, 12, -2);
            x003_number(r[71], 2, w, FM_LV_X + 16, -2);
            if (r[34])
                x003_string(0x0608B924, w, 0x80, 13);
            x032_scen_label(r, w);
            x003_string(0x0608B930, w, 0xBA, -2);
        } else if (v == 0xF321) {
            x003_string(FILE_LV_STR, w, FM_LV_X, -2);
            x003_text_at(r[70] + 0x19F, w, 12, -2);
            x003_number(r[71], 2, w, FM_LV_X + 16, -2);
            if (r[34])
                x003_string(0x0608B924, w, 0x80, 13);
            x032_scen_label(r, w);
            x003_string(0x0608B934, w, 0xBA, -2);
        } else if (v == 0xF331) {
            x003_string(FILE_LV_STR, w, FM_LV_X, -2);
            x003_text_at(r[70] + 0x19F, w, 12, -2);
            x003_number(r[71], 2, w, FM_LV_X + 16, -2);
            if (FM_ORIGINAL(r) && FM_S3_PLACE)
                x003_text_at(*(s16 *)(r + 72) + 0x20A, w,
                             0xC4 - (s16)x003_msg_width(*(s16 *)(r + 72) + 0x20A), 13);
            x032_scen_label(r, w);
            x003_string(0x0608B938, w, 0xBA, -2);
        } else if (v == 0xF390)
            x003_string(0x0608B93C, w, 12, 13);
#if OPT_SAVE_UNIFIED
        /* (24 Nov 2026, the place names) a unified file: its own place's name (su_place), right-aligned at 0xC4 as S3's;
         * an S1 or S2 COMPLETE save shows COMPLETE there, as their originals */
        if (r[26] && (v == 0xF331 || !r[34]))
            su_place_out(w, (u8 *)SU_PLACES + SU_PLACE * (r[26] - 1));
#endif
    }
    if (!r[27])
        x032_fm_device(w, 0, 1);
    if (r[27] == 1)
        x032_fm_device(w, 1, 1);
}

/* a play time (frames) as hours:minutes, at most 999:59, at y: the hours ending at x 34 (from 22 with two digits, 10
 * with three), ':' at 46, the minutes at 58 (under 10 a "0" there and the digit at 68) */
ORIG(0x0608BBB0) void x032_time_out(u32 w, u32 t, s32 y)
{
    u32 m = t / 3600, h;
    s32 x;
    y = (s16)y;
    if (m > 59999)
        m = 59999;
    h = m / 60;
    m -= h * 60;
    if ((s32)h > 99)
        x = 10;
    else if ((s32)h > 9)
        x = 22;
    else
        x = 34;
    x003_number(h, 0, w, x, y);
    if ((s32)m > 9)
        x = 58;
    else {
        x = 68;
        x003_string(0x0608BBA0, w, 58, y);
    }
    x003_number(m, 0, w, x, y);
    x003_string(0x0608BBA4, w, 46, y);
}

/* the list's input: cancel (the game state's +0x106 buttons) -1; confirm (+0x104) 2; up and down (repeating) move the
 * cursor (FILES[5], the row, and FILES[4], the file) and scroll at the window's edge (FILES[3]): 1 scrolled, 3 moved
 * (the cursor placed), 0 at the end; buttons 0x80 and 8 only sound: 0 */
ORIG(0x0608BC70) s32 x032_fm_input(u32 cur)
{
    u16 p;
    s16 rep;
    s8 row;
    s1st_11560();
    p = PAD_PRESSED;
    if (MEM16(GS + 0x106) & p) {
        s1st_sound(0x201);
        return -1;
    }
    if (MEM16(GS + 0x104) & p) {
        s1st_sound(0x201);
        return 2;
    }
    rep = PAD_REPEAT;
    if (rep & 0x1000) {
        s1st_sound(0x200);
        row = FILES[5];
        if (!row) {
            if (FILES[4] <= 0)
                return 0;
            FILES[3]--;
            FILES[4]--;
            return 1;
        }
        FILES[4]--;
        FILES[5] = row - 1;
    } else if (rep & 0x2000) {
        s1st_sound(0x200);
        row = FILES[5];
        if (row == 3 || row == FILES[2] - 1) {
            if (FILES[4] >= FILES[2] - 1)
                return 0;
            FILES[3]++;
            FILES[4]++;
            return 1;
        }
        FILES[4]++;
        FILES[5] = row + 1;
    } else {
        if (p & 0x80)
            s1st_sound(0x200);
        if (PAD_PRESSED & 8)
            s1st_sound(0x200);
        return 0;
    }
    x003_export33(cur, 9, FILES[5] * 28 + 7, 6);
    return 3;
}

/* the list kept to its complete, unbroken files (their records copied down, 76 bytes each), FILES[2] their count (on
 * the debug screen at (10, 10)): 0 */
ORIG(0x0608BDD8) s32 x032_fm_import(u8 **list)
{
    s32 n = 0, i, j = 0;
    u8 *r;
    for (i = 0; i < FILES[2]; i++) {
        r = list[i];
        if (r[34] && !r[35]) {
            n++;
            if (i != j)
                x032_copy(list[j], r, 13);
            j++;
        }
    }
    FILES[2] = n;
    s1st_debug_number(n, 10, 10);
    return 0;
}

/* a device's icon (dev 0 the Saturn's memory, 1 the cartridge; 32 x 24, the pair unpacked from 0x0608F9A0 to
 * 0x060BE480) in record 14 at (0xB2, 120): flag 0 put out in the window, 1 the record's image changed: 0 */
ORIG(0x0608BE4C) s32 x032_fm_device(u32 w, s32 dev, s32 flag)
{
    s32 *rec = (s32 *)(FM_RECS + 14 * 28);
    dev = (u8)dev;
    flag = (u8)flag;
    rec[3] = 0xB2;
    rec[4] = 120;
    rec[5] = 32;
    rec[6] = 24;
    s1st_decompress(0x0608F9A0, 0x060BE480);
    if (!flag)
        x032_image_out2(w, rec, dev ? 0x060BEA80 : 0x060BE780, 0, 0x10000);
    else if (flag == 1)
        x032_image_redo(rec, dev ? 0x060BEA80 : 0x060BE780, 0x10000);
    return 0;
}

/* the question at its usual place (a copy of export 12 after export 9; nothing refers to it) */
ORIG(0x0608BEEC) s32 x032_answer0(void)
{
    return x032_question(0, 0);
}

/* export 12: the yes/no question at its usual place (0x0608BF28 (0, 0)) */
ORIG(0x0608BF00) s32 x032_answer(void)
{
    return x032_question(0, 0);
}

/* export 13: the yes/no question at place pos (0x0608BF28 (0, pos)) */
ORIG(0x0608BF14) s32 x032_answer_at(s32 pos)
{
    return x032_question(0, pos);
}

/* X021's question (0x060699A8, the same code; its icons packed at 0x060900B4): two icon windows (yes at x 107, no at
 * 0xD6; 32 x 24) and the label's (0xA0; 48 x 16, message 0x77 or 0x78) at y 212 - 168 pos (mode 0) or pos; the chosen
 * icon blinks (every 7 frames) and pulses, left and right choose (0x0608C2D4). Returns the choice (0 yes, 1 no) on
 * confirm, 1 on cancel, -1 when X003 has no command free */
ORIG(0x0608BF28) s32 x032_question(s32 mode, s32 pos)
{
    u8 blink[2];
    s8 t = 0, i, j;
    s32 y, r;
    u8 *c;
    Q_SEL = 0;
    Q_DIR = 0;
    blink[0] = 0;
    blink[1] = 0;
    Q_CMD[0] = x003_cmd_new();
    if (!Q_CMD[0]) return -1;
    Q_CMD[1] = x003_cmd_new();
    if (!Q_CMD[1]) return -1;
    *(s16 *)(Q_CMD[0] + 8) = 16;
    *(s16 *)(Q_CMD[0] + 10) = 12;
    *(s16 *)(Q_CMD[1] + 8) = 16;
    *(s16 *)(Q_CMD[1] + 10) = 12;
    s1st_decompress(0x060900B4, 0x060BE000);
    for (i = 0; i <= 1; i++)
        for (j = 0; j <= 1; j++) {
            Q_HND[2 * i + j] = s1st_handle_alloc();
            PC_ICON_TEX(0x060BE000 + i * 0x600 + j * 0x300, 32, 24);
            Q_LAY[2 * i + j] = s1st_handle_layout(Q_HND[2 * i + j], 32, 24, 2, 0x060BE000 + i * 0x600 + j * 0x300, 64);
        }
    if (!mode) {
        y = pos * -168 + 0xD4;
        Q_WIN[0] = (u32)x003_window_se(107, y, 32, 24, 1);
        Q_WIN[1] = (u32)x003_window_se(0xD6, y, 32, 24, 1);
        Q_WIN[2] = (u32)x003_window_se(0xA0, y, 48, 16, 0);
    } else {
        Q_WIN[0] = (u32)x003_window_se(107, pos, 32, 24, 1);
        Q_WIN[1] = (u32)x003_window_se(0xD6, pos, 32, 24, 1);
        Q_WIN[2] = (u32)x003_window_se(0xA0, pos, 48, 16, 0);
    }
    *(s16 *)(Q_WIN[0] + 22) = 3;
    *(s16 *)(Q_WIN[1] + 22) = 4;
    *(s16 *)(Q_WIN[2] + 22) = 5;
    x032_cmd_set(Q_WIN[0], Q_CMD[0], Q_HND[0], Q_LAY[0], 32, 24, 0x060BE000, 0, 0x10000);
    x032_cmd_set(Q_WIN[1], Q_CMD[1], Q_HND[2], Q_LAY[2], 32, 24, 0x060BE600, 0, 0x10000);
    x003_export6(Q_WIN[2]);
    x003_style_reset();
    x003_text_at(0x77, Q_WIN[2], 8, 0);
    do {
        t = (s8)(t + 1);
        if (t > 6) {
            if (Q_SEL == 0) {
                blink[0] = !blink[0];
                *(s16 *)(Q_CMD[0] + 24) = Q_LAY[blink[0]] >> 3;
            } else if (Q_SEL == 1) {
                blink[1] = !blink[1];
                *(s16 *)(Q_CMD[1] + 24) = Q_LAY[2 + blink[1]] >> 3;
            }
            t = 0;
        }
        if (Q_DIR == 0) *(s32 *)(Q_CMD[Q_SEL] + 12) += 0x1000;
        if (Q_DIR == 1) *(s32 *)(Q_CMD[Q_SEL] + 12) -= 0x1000;
        c = Q_CMD[Q_SEL];
        if (*(s32 *)(c + 12) > 0x14FFF) Q_DIR = 1;
        if (*(s32 *)(c + 12) <= 0xFFFE) Q_DIR = 0;
        if (Q_SEL == 0)
            *(s32 *)(Q_CMD[1] + 12) = 0x10000;
        else if (Q_SEL == 1)
            *(s32 *)(Q_CMD[0] + 12) = 0x10000;
        s1st_frame_wait(1);
        r = (s8)x032_question_input();
    } while (r > -1);
    x003_window_close_se(Q_WIN[0]);
    x003_window_close_se(Q_WIN[1]);
    x003_window_close_se(Q_WIN[2]);
    s1st_frame_wait(1);
    s1st_text_free(Q_HND[0]);
    s1st_text_free(Q_HND[1]);
    s1st_text_free(Q_HND[2]);
    s1st_text_free(Q_HND[3]);
    if (r == -1) return Q_SEL;
    return r == -2;
}

/* the question's pad: left to yes (label 0x77), right to no (0x78), sound 0x201; confirm (GS +0x104) -1, cancel
 * (+0x106) -2, else 0 */
ORIG(0x0608C2D4) s32 x032_question_input(void)
{
    s16 pad;
    s1st_11560();
    pad = PAD_REPEAT;
    if (pad & 0x4000) {
        s1st_sound(0x201);
        if (Q_SEL == 1) {
            x003_export6(Q_WIN[2]);
            x003_style_reset();
            x003_text_at(0x77, Q_WIN[2], 8, 0);
        }
        if (Q_SEL > 0) Q_SEL = Q_SEL - 1;
        return 0;
    }
    if (pad & 0x8000) {
        s1st_sound(0x201);
        if (!Q_SEL) {
            x003_export6(Q_WIN[2]);
            x003_style_reset();
            x003_text_at(0x78, Q_WIN[2], 6, 0);
        }
        if (Q_SEL <= 0) Q_SEL = Q_SEL + 1;
        return 0;
    }
    if ((u16)(*(s16 *)(GS + 0x104) & *(s16 *)0x060214B0)) {
        s1st_sound(0x201);
        return -1;
    }
    if ((u16)(*(s16 *)(GS + 0x106) & *(s16 *)0x060214B0)) {
        s1st_sound(0x201);
        return -2;
    }
    return 0;
}

/* a sprite command set for a laid-out image and linked into a window: scale (0: 0xFFFF, -1: kept), 2, 0xA0,
 * 0x2000 | flags, the size w / 8 << 8 | h, the layout >> 3, +46 bit 14. The handle and source are unused. Returns 0 */
ORIG(0x0608C3E8) s32 x032_cmd_set(u32 win, u8 *c, s32 handle, s32 layout, s32 w, s32 h, u32 src, s32 flags, s32 scale)
{
    if (scale == 0)
        *(s32 *)(c + 12) = 0xFFFF;
    else if (scale != -1)
        *(s32 *)(c + 12) = scale;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = 0x2000 | flags;
    *(s16 *)(c + 26) = w / 8 << 8 | (u16)h;
    *(s16 *)(c + 24) = layout >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) |= 0x4000;
    x003_cmd_link(win, c, 2);
    return 0;
}

/* the icon menu (X021's 0x060680E4 without its description at the start, the window's +22, the pad's last
 * direction, the callback on a spell's level and the level marks' clean-up): two windows (+0xBC.. the label's,
 * +0xB4.. the icons'; kind 1 keeps the label window's and the level marks' first words), the icons slid in, then each
 * frame the chosen icon pulses; a change shows the description (kinds other than 0), the label and calls cb; confirm
 * or cancel (-1) slides them back; kind 1 then picks the level (+0xE0; a cancel slides back in). Returns the icon,
 * -1 cancelled or no window */
ORIG(0x0608C470) s32 x032_menu_run(u8 *m, s32 sel, u32 cb)
{
    u32 *w1, *w2;
    s32 st = 2, changed, k;
#if OPT_DOUBLE_PRESS_SELECT
    u32 dp_stamp = 0;
    u32 dp_last = 0;
#endif
    MSG_STATE = 0;
    s1st_11560();
    w1 = (u32 *)x003_window_se(M_W(m, 0xBC), M_W(m, 0xC0), M_W(m, 0xD4), M_W(m, 0xD8), 0);
    if (!w1) return -1;
    w2 = (u32 *)x003_window_se(M_W(m, 0xB4), M_W(m, 0xB8), M_W(m, 0xCC), M_W(m, 0xD0), 1);
    if (!w2) return -1;
    SAVED_WIN[0] = w2[0];
    SAVED_WIN[1] = w2[1];
    for (k = 0; k <= 3; k++) {
        SAVED_ICONS[k] = *(u32 *)M_ICON(m, k);
        x003_cmd_link((u32)w2, M_ICON(m, k), 2);
    }
    if (M_W(m, 0xDC) == 1) {
        SAVED_LVL[0] = w1[0];
        SAVED_LVL[1] = w1[1];
        for (k = 0; k <= 3; k++) SAVED_LVL[2 + k] = *(u32 *)M_LVL(m, k);
    }
    changed = 1;
    for (;;) {
        if (st) st = x032_slide(m, (u32)w2, (u32)w1, st);
        if (M_W(m, 0xDC) == 1 && sel != -1 && st == -1) {
            k = x032_level_pick((u32)w1, m, sel);
            M_W(m, 0xE0) = k;
            st = -1;
            if (k == -1) {
                st = 2;
                changed = 1;
            }
        }
        if (st == -1) break;
        if (!st) {
            x032_icon_spin(m, sel, 0);
            if (changed) {
                x032_icon_focus(m, sel, 0);
                if (M_W(m, 0xDC)) x032_desc(m, sel);
                x032_icon_label(m, (u32)w1, (u32)w2, sel);
                if (cb) CALLF(cb, void, (s32))(sel);
                changed = 0;
            }
#if OPT_DOUBLE_PRESS_SELECT
            if (dp_hit(PAD_EDGE, VBLANKS, &dp_stamp, &dp_last, sel)) {
                s1st_sound(0x201);
                st = 1;
            } else
#endif
            if (x032_input(m, &sel, &changed, 0, 0) == 1) st = 1;
        }
        s1st_frame_wait(1);
    }
    x003_window_close_se((u32)w1);
    x003_window_close_se((u32)w2);
    if (MSG_STATE) {
        x003_window_close_se(DESC_WIN);
        MSG_STATE = 0;
    }
    return sel;
}

ORIG(0x0608C68C) void x032_icon_label(u8 *m, u32 w1, u32 w2, s32 sel)
{
    x003_export6(w1);
    x003_style_reset();
    switch (M_W(m, 0xDC)) {
    case 0:
        x003_text_at(M_W(m, 0xF4 + 4 * sel), w1, 2, 0);
        break;
    case 1:
        x032_levels(w1, m, SPELL_LVL(sel), sel);
        x032_spell_mp(w1, M_W(m, 0x104), sel, 0);
        break;
    case 2:
    case 3:
        x003_text_at(ENTRIES[sel] + BANK_ITEM_NAME_MSG, w1, 0, 0);
        break;
    }
    x032_icons_relink((u32 *)w2, (u8 **)m, sel);
}

/* the pad in a menu (X021's 0x06068498 without the pad's last direction and GS +0xFE): cancel (GS +0x106) sets -1
 * and confirm (+0x104) ends it (1, sound 0x201); +0x10E toggles the description window (kinds other than 0); mode 0
 * moves to the icon of the direction pressed (up 0, down 3, right 2, left 1; not to an empty one, 0x0608D808), mode 1
 * steps a count (right up to max, left down to 1); other modes only the buttons. Returns 1 when the menu ends, else 0 */
ORIG(0x0608C760) s32 x032_input(u8 *m, s32 *sel, s32 *changed, s32 max, s32 mode)
{
    s16 pad;
    s1st_11560();
    pad = PAD_PRESSED;
    if ((u16)(*(s16 *)(GS + 0x106) & pad)) {
        s1st_sound(0x201);
        *sel = -1;
        return 1;
    }
    if ((u16)(*(s16 *)(GS + 0x104) & pad)) {
        s1st_sound(0x201);
        return 1;
    }
    if ((u16)(*(s16 *)(GS + 0x10E) & pad)) {
        s1st_sound(0x201);
        if (M_W(m, 0xDC)) {
            MSG_STATE = MSG_STATE ? 4 : 1;
            *changed = 1;
        }
    }
    if (mode) {
        if (mode != 1) return 0;
    } else {
        if (PAD_REPEAT & 0x1000) {
            s1st_sound(0x200);
            if (x032_enabled(m, 0) != -1) {
                *sel = 0;
                *changed = 1;
            }
        }
        if (PAD_REPEAT & 0x2000) {
            s1st_sound(0x200);
            if (x032_enabled(m, 3) != -1) {
                *sel = 3;
                *changed = 1;
            }
        }
    }
    if (PAD_REPEAT & 0x8000) {
        s1st_sound(0x200);
        if (x032_enabled(m, 2) != -1 && !mode) *sel = 2;
        if (mode == 1 && *sel < max) *sel += 1;
        *changed = 1;
    }
    if (PAD_REPEAT & 0x4000) {
        s1st_sound(0x200);
        if (x032_enabled(m, 1) != -1 && !mode) *sel = 1;
        if (mode == 1 && *sel > 1) *sel -= 1;
        *changed = 1;
    }
    return 0;
}

/* a spell's level picked (X021's 0x06068680 without its callback): the icon held large, the window's arrows (X003
 * 0x06036980, 0x0603698C), the level marks blinking; left and right step from the highest level down to 1, each
 * change shows the marks and the level's MP. Returns the level, -1 cancelled */
ORIG(0x0608C91C) s32 x032_level_pick(u32 w1, u8 *m, s32 sel)
{
    s32 lvl, changed = 1, mode = 1;
    u32 h;
    lvl = SPELL_LVL(sel);
    x032_icon_focus(m, sel, 1);
    h = (u32)x003_export32(w1, 1, 0x8000, 0, 0);
    x003_export33(h, -96, 0, 6);
    x003_export33(h, -60, 8, 6);
    for (;;) {
        if (*(s32 *)(M_ICON(m, sel) + 12) <= 0x14FFE) x032_icon_spin(m, sel, 1);
        x032_blink(m, lvl, mode);
        mode = 0;
        if (changed) {
            x032_blink(m, lvl, 1);
            x032_desc(m, sel);
            x003_export6(w1);
            x003_style_reset();
            x032_levels(w1, m, lvl, sel);
            x032_spell_mp(w1, M_W(m, 0x104), sel, lvl);
            changed = 0;
        }
        s1st_frame_wait(1);
        if (x032_input(m, &lvl, &changed, SPELL_LVL(sel), 1)) break;
    }
    x032_blink(m, lvl, 1);
    s1st_frame_wait(1);
    x003_export34(h);
    return lvl;
}

/* the chosen icon pulses: mode 0 between 0x10000 and 0x15000 (+12, 0x1000 a frame), mode 1 held at 0x15000;
 * every 9th call its blink phase (+0xE4) turns and its colour (+24) follows (+64 or +80 by the phase) */
ORIG(0x0608CA78) void x032_icon_spin(u8 *m, s32 sel, s32 mode)
{
    s32 *z, *f;
    if (mode == 0 || mode == 1) {
        z = (s32 *)(M_ICON(m, sel) + 12);
        if (SPIN_DIR == 0) *z += 0x1000;
        if (SPIN_DIR == 1) *z -= 0x1000;
        if (*z > 0x14FFF) SPIN_DIR = 1;
        if (*z <= (mode == 0 ? 0xFFFE : 0x14FFE)) SPIN_DIR = 0;
    }
    if (++SPIN_T > 8) {
        f = (s32 *)(m + 0xE4 + 4 * sel);
        *f = !*f;
        SPIN_T = 0;
        *(s16 *)(M_ICON(m, sel) + 24) = *(s32 *)(m + 64 + 16 * *f + 4 * sel) >> 3;
    }
}

/* icon sel's size (+12: 0x15000 when keep, else 0x10000); the others back to their colour (phase 0) and size */
ORIG(0x0608CB8C) void x032_icon_focus(u8 *m, s32 sel, s32 keep)
{
    s32 k;
    *(s32 *)(M_ICON(m, sel) + 12) = keep ? 0xFFFF : 0x14FFF;
    for (k = 0; k <= 3; k++) {
        if (k == sel) continue;
        if (M_W(m, 0xE4 + 4 * k)) {
            M_W(m, 0xE4 + 4 * k) = 0;
            *(s16 *)(M_ICON(m, k) + 24) = M_W(m, 64 + 4 * k) >> 3;
        }
        if (*(s32 *)(M_ICON(m, k) + 12) != 0xFFFF) *(s32 *)(M_ICON(m, k) + 12) = 0xFFFF;
    }
}

/* the icons' window and commands back to their kept first words, then linked again with icon sel last (on top) */
ORIG(0x0608CBEC) void x032_icons_relink(u32 *w, u8 **icons, s32 sel)
{
    s32 k;
    w[0] = SAVED_WIN[0];
    w[1] = SAVED_WIN[1];
    for (k = 0; k <= 3; k++) *(u32 *)icons[k] = SAVED_ICONS[k];
    for (k = 0; k <= 3; k++)
        if (k != sel) x003_cmd_link((u32)w, icons[k], 2);
    x003_cmd_link((u32)w, icons[sel], 2);
}

/* the level marks of spell entry idx linked into window w (X021's 0x060689D8, the window's and the marks' first words
 * put back from 0x0609FC90 first): levels below n lit (+108's colour), the others +112's */
ORIG(0x0608CC64) void x032_levels(u32 w, u8 *m, s32 n, s32 idx)
{
    s32 cnt = SPELL_LVL(idx), k;
    ((u32 *)w)[0] = SAVED_LVL[0];
    ((u32 *)w)[1] = SAVED_LVL[1];
    for (k = 0; k <= 3; k++)
        *(u32 *)M_LVL(m, k) = SAVED_LVL[2 + k];
    for (k = 0; k < cnt; k++) {
        *(s16 *)(M_LVL(m, k) + 24) = (k < n ? M_W(m, 108) : M_W(m, 112)) >> 3;
        x003_cmd_link(w, M_LVL(m, k), 2);
    }
}

/* the first n level marks blink (X021's 0x06068A48: +24 from +108; mode 1 restarts the timer at 12). As the original,
 * both of the timer's next limits test the same colour, so it ends at 2; with n 0 the test here reads address 8 (the
 * original reads through registers left from its caller; n is 1 to 4) */
ORIG(0x0608CCFC) void x032_blink(u8 *m, s32 n, s32 mode)
{
    u8 *p = 0;
    u16 a = 0, b = 0;
    s32 k;
    if ((s8)mode == 1) {
        for (k = 0; k < n; k++) {
            p = M_LVL(m, k) + 16;
            a = (u16)(M_W(m, 108) >> 3);
            *(u16 *)(p + 8) = a;
        }
        BLINK_T = 0;
        BLINK_LIM = 12;
    }
    if (++BLINK_T > BLINK_LIM) {
        for (k = 0; k < n; k++) {
            p = M_LVL(m, k) + 16;
            b = (u16)(M_W(m, 108) >> 3);
            a = b;
            *(u16 *)(p + 8) = b;
        }
        BLINK_T = 0;
        if (*(u16 *)(p + 8) == a) BLINK_LIM = 10;
        if (*(u16 *)(p + 8) == b) BLINK_LIM = 2;
    }
}

/* export 17: an icon menu made (its layout, icon images and commands); -1 when no command was free, else 0 */
ORIG(0x0608CDAC) s32 x032_menu_open(u8 *m)
{
    x032_layout(m);
    x032_icons_build(m);
    return x032_icon_cmds(m) == -1 ? -1 : 0;
}

/* a menu's layout by its kind (X021's 0x06068B30 with its tables built on the stack: the icons' x (0 48 18 78 48,
 * 1 and 2 48 24 72 48) and y (13 24 24 35), the windows' ten words copied from 0x0608CDDC; kind 3's x and y 0, its
 * words left unset): blink phases cleared, the icons' x and y, the windows' words */
ORIG(0x0608CE7C) void x032_layout(u8 *m)
{
    s32 x[16], y[16], lay[40], k;
    s1st_memset(x, 0, 64);
    x[0] = 48;
    x[1] = 18;
    x[2] = 78;
    x[3] = 48;
    x[4] = 48;
    x[5] = 24;
    x[6] = 72;
    x[7] = 48;
    x[8] = 48;
    x[9] = 24;
    x[10] = 72;
    x[11] = 48;
    s1st_memset(y, 0, 64);
    y[0] = 13;
    y[1] = 24;
    y[2] = 24;
    y[3] = 35;
    y[4] = 13;
    y[5] = 24;
    y[6] = 24;
    y[7] = 35;
    y[8] = 13;
    y[9] = 24;
    y[10] = 24;
    y[11] = 35;
    x032_copy((u8 *)lay, (u8 *)0x0608CDDC, 24);
    for (k = 0; k <= 3; k++) M_W(m, 0xE4 + 4 * k) = 0;
    for (k = 0; k <= 3; k++) {
        M_W(m, 0x94 + 4 * k) = x[M_W(m, 0xDC) * 4 + k];
        M_W(m, 0xA4 + 4 * k) = y[M_W(m, 0xDC) * 4 + k];
    }
    for (k = 0; k <= 9; k++) M_W(m, 0xB4 + 4 * k) = lay[M_W(m, 0xDC) * 10 + k];
}

/* the four icons' sprite commands: at their x, y, scale 0xFFFF, the size from +0xC4, +0xC8, colour +64; -1 when X003
 * has none free */
ORIG(0x0608D030) s32 x032_icon_cmds(u8 *m)
{
    s32 k;
    u8 *c;
    for (k = 0; k <= 3; k++) {
        c = x003_cmd_new();
        M_ICON(m, k) = c;
        if (!c) return -1;
        *(s16 *)(c + 8) = M_W(m, 0x94 + 4 * k);
        *(s16 *)(c + 10) = M_W(m, 0xA4 + 4 * k);
        *(s32 *)(c + 12) = 0xFFFF;
        *(s16 *)(c + 16) = 2;
        *(s16 *)(c + 20) = 0xA0;
        *(s16 *)(c + 22) = 0x2000;
        *(s16 *)(c + 26) = M_W(m, 0xC4) / 8 << 8 | M_W(m, 0xC8);
        *(s16 *)(c + 24) = M_W(m, 64 + 4 * k) >> 3;
        *(s16 *)(c + 44) = 0;
        *(s16 *)(c + 46) |= 0x4000;
    }
    return 0;
}

/* X021's spell menu's level marks (0x06068D18, the same code with the commands from x 13): three 16 x 8 images
 * (0x060BE000 + 0x80 k: handles +96, layouts +108) and four commands at x 13 + 16 k, y 24 (+16..+28); -1 when X003 has
 * none free. Nothing calls it */
ORIG(0x0608D0F0) s32 x032_level_marks(u8 *m)
{
    s32 k, h, off = 0, x = 13;
    u8 *c;
    for (k = 0; k <= 2; k++, off += 0x80) {
        h = s1st_handle_alloc();
        M_W(m, 96 + 4 * k) = h;
        M_W(m, 108 + 4 * k) = s1st_handle_layout(h, 16, 8, 2, 0x060BE000 + off, 64);
    }
    for (k = 0; k <= 3; k++, x += 16) {
        c = x003_cmd_new();
        M_LVL(m, k) = c;
        if (!c) return -1;
        *(s16 *)(c + 8) = x;
        *(s16 *)(c + 10) = 24;
        *(s32 *)(c + 12) = 0xFFFF;
        *(s16 *)(c + 16) = 2;
        *(s16 *)(c + 20) = 0xA0;
        *(s16 *)(c + 22) = 0x2000;
        *(s16 *)(c + 26) = 0x208;
        *(s16 *)(c + 24) = M_W(m, 108) >> 3;
        *(s16 *)(c + 44) = 0;
        *(s16 *)(c + 46) |= 0x4000;
    }
    return 0;
}

/* X021's pad edges (0x06068E18, the same code; 0x0609FA48: +0 the last, +2 this one, +4 newly pressed). Nothing refers
 * to it */
ORIG(0x0608D1F0) void x032_pad_edges(s32 v)
{
    u16 *p = PAD3;
    p[1] = (u16)v;
    p[2] = (p[0] ^ (u16)v) & (u16)v;
    p[0] = (u16)v;
}

/* X021's spell entry MP (0x06068E3C, the same code with the name at x 4): the spell entry idx's name (0x4D2 + spell)
 * and its MP at level lvl (0: the entry's) in window w, "MP" at x 74 and the cost right-aligned at 72 or 76. The
 * second argument is unused */
ORIG(0x0608D214) void x032_spell_mp(u32 w, s32 unused, s32 idx, s32 lvl)
{
    s32 spell = SPELL_ID(idx), mp, x;
    if (!lvl) lvl = SPELL_LVL(idx);
    mp = x002_spell_row((s16)spell)[(lvl - 1) * 4 + 6];
    x = mp > 9 ? 72 : 76;
    x003_text_at(SPELL_MENU_NAME_MSG(spell), w, 4, 0);
    x003_string(0x0608D210, w, 74, 0);
    x003_number(mp, 0, w, x, 14);
}

/* export 15: a 24 x 24 icon composed into 0x0609FA50 (data word 7): mode 0 b over a (b's 0 bytes transparent), 1 a
 * alone, others nothing */
ORIG(0x0608D2B0) u8 *x032_compose(const u8 *a, const u8 *b, s32 mode)
{
    u8 *o = ICON_BUF;
    s32 y, x;
    for (y = 0; y <= 23; y++)
        for (x = 0; x <= 23; x++, o++) {
            if (mode == 0) {
                *o = *b ? *b : *a;
                b++;
                a++;
            } else if (mode == 1) {
                *o = *a;
                a++;
            } else
                a++;
        }
    return ICON_BUF;
}

ORIG(0x0608D314) void x032_icons_build(u8 *m)
{
    s32 row, k, id;
    s32 *h, *t;
    u8 *buf;
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++) {
            h = (s32 *)(m + 32 + 16 * row + 4 * k);
            t = (s32 *)(m + 64 + 16 * row + 4 * k);
            *h = s1st_handle_alloc();
            switch (M_W(m, 0xDC)) {
            case 0:
                PC_ICON_TEX(0x060B9000 + (row * 4 + k) * 0x300, M_W(m, 0xC4), M_W(m, 0xC8));
                *t = s1st_handle_layout(*h, M_W(m, 0xC4), M_W(m, 0xC8), 2, 0x060B9000 + (row * 4 + k) * 0x300, 64);
                break;
            case 1:
                id = SPELL_ID(k);
                if (id) {
                    if (id < 0) id = 0;
                    s1st_decompress(SPELL_ICON_OFS(SPELL_ICONS, id) + 0x12A48 + 0x2D0000, 0x060BE480);
                    buf = x032_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 0);
                } else
                    buf = x032_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 1);
                PC_ICON_TEX(buf, M_W(m, 0xC4), M_W(m, 0xC8));
                *t = s1st_handle_layout(*h, M_W(m, 0xC4), M_W(m, 0xC8), 2, (u32)buf, 64);
                break;
            case 2:
            case 3:
                id = ENTRIES[k];
                if (id) {
                    if (id < 0) id = 0;
                    s1st_decompress(ITEM_ICONS[id] + 0x2D0000, 0x060BE480);
                    buf = x032_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 0);
                } else
                    buf = x032_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 1);
                PC_ICON_TEX(buf, M_W(m, 0xC4), M_W(m, 0xC8));
                *t = s1st_handle_layout(*h, M_W(m, 0xC4), M_W(m, 0xC8), 2, (u32)buf, 64);
                break;
            }
        }
}

ORIG(0x0608D47C) s32 x032_slide(u8 *m, u32 w2, u32 w1, s32 st)
{
    s32 r;
    switch (st) {
    case 1:
        x032_place(m, w2, w1, 0);
        return 4;
    case 2:
        x032_place(m, w2, w1, 1);
        return 3;
    case 3:
        return x032_slide_step(m, w2, w1, 0) ? 0 : 3;
    case 4:
        r = x032_slide_step(m, w2, w1, 1);
        return r ? r : 4;
    }
    return 0;
}

/* one step of the slide: mode 0 the icons out from the middle to their places (up 6, left and right 16 a frame), mode
 * 1 back to the middle (y 24, x 48); -1 when all four are there, else 0 */
ORIG(0x0608D4E0) s32 x032_slide_step(u8 *m, u32 w2, u32 w1, s32 mode)
{
    s32 d0 = 0, d1 = 0, d2 = 0, d3 = 0;
    if (mode == 0) {
        V_S16(V_ICON(m, 0) + 10) -= 6;
        V_S16(V_ICON(m, 1) + 8) -= 16;
        V_S16(V_ICON(m, 2) + 8) += 16;
        V_S16(V_ICON(m, 3) + 10) += 6;
        if (V_S16(V_ICON(m, 0) + 10) < V_W(m, 0xA4)) {
            d0 = 1;
            V_S16(V_ICON(m, 0) + 10) = V_W(m, 0xA4);
        }
        if (V_S16(V_ICON(m, 1) + 8) < V_W(m, 0x98)) {
            d1 = 1;
            V_S16(V_ICON(m, 1) + 8) = V_W(m, 0x98);
        }
        if (V_S16(V_ICON(m, 2) + 8) > V_W(m, 0x9C)) {
            d2 = 1;
            V_S16(V_ICON(m, 2) + 8) = V_W(m, 0x9C);
        }
        if (V_S16(V_ICON(m, 3) + 10) > V_W(m, 0xB0)) {
            d3 = 1;
            V_S16(V_ICON(m, 3) + 10) = V_W(m, 0xB0);
        }
    } else if (mode == 1) {
        V_S16(V_ICON(m, 0) + 10) += 6;
        V_S16(V_ICON(m, 1) + 8) += 16;
        V_S16(V_ICON(m, 2) + 8) -= 16;
        V_S16(V_ICON(m, 3) + 10) -= 6;
        if (V_S16(V_ICON(m, 0) + 10) > 24) {
            d0 = 1;
            V_S16(V_ICON(m, 0) + 10) = 24;
        }
        if (V_S16(V_ICON(m, 1) + 8) > 48) {
            d1 = 1;
            V_S16(V_ICON(m, 1) + 8) = 48;
        }
        if (V_S16(V_ICON(m, 2) + 8) <= 47) {
            d2 = 1;
            V_S16(V_ICON(m, 2) + 8) = 48;
        }
        if (V_S16(V_ICON(m, 3) + 10) <= 23) {
            d3 = 1;
            V_S16(V_ICON(m, 3) + 10) = 24;
        }
    }
    if (d0 != 1 || d1 != 1 || d2 != 1 || d3 != 1) return 0;
    return -1;
}

/* the icons placed: mode 0 at their places, mode 1 in the middle (y 24, x 48) */
ORIG(0x0608D64C) void x032_place(u8 *m, u32 w2, u32 w1, s32 mode)
{
    if (mode == 0) {
        V_S16(V_ICON(m, 0) + 10) = V_W(m, 0xA4);
        V_S16(V_ICON(m, 1) + 8) = V_W(m, 0x98);
        V_S16(V_ICON(m, 2) + 8) = V_W(m, 0x9C);
        V_S16(V_ICON(m, 3) + 10) = V_W(m, 0xB0);
    } else if (mode == 1) {
        V_S16(V_ICON(m, 0) + 10) = 24;
        V_S16(V_ICON(m, 1) + 8) = 48;
        V_S16(V_ICON(m, 2) + 8) = 48;
        V_S16(V_ICON(m, 3) + 10) = 24;
    }
}

ORIG(0x0608D6AC) s32 x032_desc(u8 *m, s32 sel)
{
    s32 w = 0, max = 0;
    s8 k;
    switch (MSG_STATE) {
    case 1:
        for (k = 0; k <= 3; k++) {
            if (M_W(m, 0xDC) == 1) w = (s16)x003_msg_width(SPELL_DESC_MSG(SPELL_ID(k)));
            if (M_W(m, 0xDC) == 2) w = (s16)x003_msg_width(ENTRIES[k] + BANK_ITEM_DESC_MSG);
            max = (s16)((s16)w >= max ? w : max);
        }
        DESC_WIN = (u32)x003_window_se(0xA0, 0xA0, max + 6, 16, 0);
        if (!DESC_WIN) return -1;
        MSG_STATE = 2;
        /* fall through */
    case 2:
        x003_export6(DESC_WIN);
        x003_style_reset();
        if (M_W(m, 0xDC) == 1) x003_text_at(SPELL_DESC_MSG(SPELL_ID(sel)), DESC_WIN, 2, 0);
        if (M_W(m, 0xDC) == 2) x003_text_at(ENTRIES[sel] + BANK_ITEM_DESC_MSG, DESC_WIN, 2, 0);
        return 0;
    case 4:
        x003_window_close_se(DESC_WIN);
        MSG_STATE = 0;
        return 0;
    }
    return 0;
}

/* icon k can be chosen (X021's 0x06069474, the item's word unmasked): kind 0 unless its message (+0xF4) is 0x22,
 * kind 1 a spell there, kind 2 an item there; -1 when not, else 0 */
ORIG(0x0608D808) s32 x032_enabled(u8 *m, s32 k)
{
    s32 kind = M_W(m, 0xDC);
    if (kind == 1) return SPELL_ID(k) ? 0 : -1;
    if (kind > 1) {
        if (kind == 2) return ENTRIES[k] ? 0 : -1;
        return 0;
    }
    if (kind == 0) return M_W(m, 0xF4 + 4 * k) == 0x22 ? -1 : 0;
    return 0;
}

/* an image shown in a window: a handle laid out (rec w, h; 2, src, 64) and a sprite command (x, y, scale (0: 0xFFFF),
 * 2, 0xA0, 0x2000 | flags, size, colour) linked in. -1 when X003 has no command free, else 0 */
ORIG(0x0608D874) s32 x032_image_out2(u32 win, s32 *rec, u32 src, s32 flags, s32 scale)
{
    u8 *c;
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    rec[0] = (s32)x003_cmd_new();
    if (!rec[0]) return -1;
    c = (u8 *)rec[0];
    *(s16 *)(c + 8) = rec[3];
    *(s16 *)(c + 10) = rec[4];
    *(s32 *)(c + 12) = scale ? scale : 0xFFFF;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = 0x2000 | flags;
    *(s16 *)(c + 26) = rec[5] / 8 << 8 | rec[6];
    *(s16 *)(c + 24) = rec[2] >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) = 0;
    x003_cmd_link(win, c, 2);
    return 0;
}

/* an image laid out again for a shown sprite record (the old handle freed) with a new scale. Nothing in X011 refers
 * to it. Returns 0 */
ORIG(0x0608D95C) s32 x032_image_redo(s32 *rec, u32 src, s32 scale)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    *(s16 *)((u8 *)rec[0] + 24) = rec[2] >> 3;
    *(s32 *)((u8 *)rec[0] + 12) = scale;
    return 0;
}

/* a face set (f 1-3: file 0xC9-0xCB, FACE32C, FACE32D, FACE64A, to 0x002D0000; else the one there): its table of
 * offsets (64 characters by 4 class tiers) to 0x06097844, the blank face cleared, its palette (0x200 bytes after the
 * table) queued to colour RAM +0x400 ("ERROR : Can't send Palette" on the debug screen when it can't be): 0 */
ORIG(0x0608D9F4) s32 x032_force_load(s32 f)
{
    u32 *s = (u32 *)0x002D0000;
    s32 i, k;
    if (f == 2)
        s1st_load_file(0xCA, 0x002D0000);
    else if (f > 2) {
        if (f == 3)
            s1st_load_file(0xCB, 0x002D0000);
    } else if (f == 1)
        s1st_load_file(0xC9, 0x002D0000);
    for (i = 0; i <= 63; i++)
        for (k = 0; k <= 3; k++)
            FACES[i * 4 + k] = *s++;
    for (i = 0; i <= 255; i++)
        BLANK_FACE[i] = 0;
    if (!s1st_vdp_queue((u32)s, 0x25F00400, 0x200)) {
        s1st_debug_print(0x0608D9BC, 0, 27);
        s1st_debug_print(0x0608D9D8, 0, 27);
    }
    return 0;
}

/* a member's face (character ch, 0-59, else 0; its class tier's image, unpacked to 0x060B9000; empty: the blank face)
 * in a 32 x 32 record at (x, y): mode 0 put out in window w, 1 the record's image changed (flags 0x200, scale);
 * another mode -1, else 0 */
ORIG(0x0608DAC4) s32 x032_face_out(u32 w, u8 *rec, s32 ch, s32 x, s32 y, s32 scale, s32 mode, s32 empty, s32 tier)
{
    s32 off;
    if (mode < 0 || mode > 1)
        return -1;
    if ((u32)ch > 59)
        ch = 0;
    MEM32(rec + 12) = x;
    MEM32(rec + 16) = y;
    MEM32(rec + 20) = 32;
    MEM32(rec + 24) = 32;
    off = FACES[ch * 4 + tier];
    if (empty == 1)
        off = -1;
    if (off >= 0)
        s1st_decompress(off + 0x002D0000, 0x060B9000);
    if (!mode)
        x032_image_out2(w, (s32 *)rec, off >= 0 ? 0x060B9000 : (u32)BLANK_FACE, 0x200, scale);
    if (mode == 1)
        x032_image_redo((s32 *)rec, off >= 0 ? 0x060B9000 : (u32)BLANK_FACE, scale);
    return 0;
}

/* strcpy: the string at s copied to d with its end: d */
ORIG(0x0608DBA0) u8 *x032_strcpy(u8 *d, u32 s)
{
    u8 *p = d, *q = (u8 *)s, c;
    do {
        c = *q++;
        *p++ = c;
    } while (c);
    return d;
}

/* strcmp: the first differing characters' difference (as unsigned bytes), 0 the same */
ORIG(0x0608DBB4) s32 x032_strcmp(u8 *a, u32 b)
{
    u8 *q = (u8 *)b, c, e;
    do {
        c = *a++;
        e = *q++;
    } while (c == e && c);
    return c - e;
}

/* strlen */
ORIG(0x0608DBC8) s32 x032_strlen(u8 *s)
{
    u8 *p = s;
    while (*p++)
        ;
    return p - s - 1;
}

/* the library set up (BUP_Init through 0x06000358 with the library's area, its work area and the devices' table)
 * inside 0x0608DD1C / 0x0608DD70; a third device (0x0608DE30) marks the table's third entry 3: that answer */
ORIG(0x0608DCA8) s32 x032_bup_lib_init(u32 lib, u32 work, u8 *cfg)
{
    s32 m, r;
    BUP_NEST = 0;
    m = x032_bup_begin();
    CALLF(MEM32(0x06000358), void, (u32, u32, u8 *))(lib, work, cfg);
    x032_bup_end(m);
    r = x032_dev2_found();
    if (r)
        *(u16 *)(cfg + 8) = 3;
    return r;
}

/* a library call begun: the interrupt mask raised to 15 (the old one returned) and, at the first, the BIOS vectors
 * 0x06000340 and 0x06000344 pointed at an empty function */
ORIG(0x0608DD1C) s32 x032_bup_begin(void)
{
    s32 m = x032_imask_get();
    x032_imask_set(15);
    if (!BUP_NEST++)
        x032_vectors_hook();
    return m;
}

/* a library call ended: at the last the vectors put back; the interrupt mask m back */
ORIG(0x0608DD70) void x032_bup_end(s32 m)
{
    if (!--BUP_NEST)
        x032_vectors_unhook();
    x032_imask_set(m);
}

/* the BIOS vectors 0x06000340 and 0x06000344 kept and pointed at 0x0608DE24 (an empty function) */
ORIG(0x0608DDBC) void x032_vectors_hook(void)
{
    SAVED_340 = MEM32(0x06000340);
    MEM32(0x06000340) = 0x0608DE24;
    SAVED_344 = MEM32(0x06000344);
    MEM32(0x06000344) = 0x0608DE24;
}

/* and put back */
ORIG(0x0608DDF8) void x032_vectors_unhook(void)
{
    MEM32(0x06000340) = SAVED_340;
    MEM32(0x06000344) = SAVED_344;
}

/* nothing (the vectors' stand-in) */
ORIG(0x0608DE24) void x032_nothing(void)
{
}

/* a third device (2) there: its status not 1 (none): 1, else 0 */
ORIG(0x0608DE30) s32 x032_dev2_found(void)
{
    u8 st[24];
    return x032_bup_stat(2, 0, st) == 1 ? 0 : 1;
}

/* BUP_SelPart (the table's +4): a device's partition. Nothing calls it */
ORIG(0x0608DE70) s32 x032_bup_selpart(s32 dev, s32 part)
{
    s32 m = x032_bup_begin(), r;
    r = CALLF(BUP_VEC[1], s32, (s32, s32))(dev, (u16)part);
    x032_bup_end(m);
    return r;
}

/* BUP_Format (+8). Nothing calls it */
ORIG(0x0608DEE4) s32 x032_bup_format(s32 dev)
{
    s32 m = x032_bup_begin(), r;
    r = CALLF(BUP_VEC[2], s32, (s32))(dev);
    x032_bup_end(m);
    return r;
}

/* BUP_Stat (+12): a device's status (0 ready, 1 none, 2 unformatted) and sizes for a save of size bytes */
ORIG(0x0608DF34) s32 x032_bup_stat(s32 dev, s32 size, u8 *st)
{
    s32 m = x032_bup_begin(), r;
    r = CALLF(BUP_VEC[3], s32, (s32, s32, u8 *))(dev, size, st);
    x032_bup_end(m);
    return r;
}

/* BUP_Write (+16): a file (its directory entry dir, the data) written, flag 1 over one of the same name */
ORIG(0x0608DF90) s32 x032_bup_write(s32 dev, u8 *dir, u32 data, s32 flag)
{
    s32 m = x032_bup_begin(), r;
    r = CALLF(BUP_VEC[4], s32, (s32, u8 *, u32, s32))(dev, dir, data, (u8)flag);
    x032_bup_end(m);
    return r;
}

/* BUP_Read (+20): a file read */
ORIG(0x0608E00C) s32 x032_bup_read(s32 dev, u32 name, u32 data)
{
    s32 m = x032_bup_begin(), r;
    r = CALLF(BUP_VEC[5], s32, (s32, u32, u32))(dev, name, data);
    x032_bup_end(m);
    return r;
}

/* BUP_Delete (+24) */
ORIG(0x0608E068) s32 x032_bup_delete(s32 dev, u32 name)
{
    s32 m = x032_bup_begin(), r;
    r = CALLF(BUP_VEC[6], s32, (s32, u32))(dev, name);
    x032_bup_end(m);
    return r;
}

/* BUP_Dir (+28): the files matching a name, up to n entries of 36 bytes (more: their count negated) */
ORIG(0x0608E0C0) s32 x032_bup_dir(s32 dev, u8 *name, s32 n, u8 *buf)
{
    s32 m = x032_bup_begin(), r;
    r = CALLF(BUP_VEC[7], s32, (s32, u8 *, s32, u8 *))(dev, name, (u16)n, buf);
    x032_bup_end(m);
    return r;
}

/* BUP_Verify (+32): a file compared with the data */
ORIG(0x0608E13C) s32 x032_bup_verify(s32 dev, u32 name, u32 data)
{
    s32 m = x032_bup_begin(), r;
    r = CALLF(BUP_VEC[8], s32, (s32, u32, u32))(dev, name, data);
    x032_bup_end(m);
    return r;
}

/* BUP_GetDate (+36): a packed date unpacked (year from 1980, month, day, hour, minute, weekday), its 32 December
 * (the BIOS's) made 1 January of the next year */
ORIG(0x0608E198) void x032_date_unpack(u32 date, u8 *out)
{
    CALLF(BUP_VEC[9], void, (u32, u8 *))(date, out);
    if (out[1] == 12 && out[2] == 32) {
        out[0]++;
        out[1] = 1;
        out[2] = 1;
    }
}

/* BUP_SetDate (+40): a date packed */
ORIG(0x0608E20C) u32 x032_date_pack(u8 *date)
{
    return CALLF(BUP_VEC[10], u32, (u8 *))(date);
}

/* the interrupt mask (SR bits 4-7) */
ORIG(0x0608E240) s32 x032_imask_get(void)
{
    return (x032_sr_get() & 0xF0) >> 4;
}

/* the interrupt mask set */
ORIG(0x0608E278) void x032_imask_set(s32 m)
{
    x032_sr_set((x032_sr_get() & 0xFFFFFF0F) | m << 4);
}

/* SR set */
ORIG(0x0608E2C4) void x032_sr_set(u32 v)
{
    SF3_SR_SET_T(v);
}

/* SR read */
ORIG(0x0608E2D4) u32 x032_sr_get(void)
{
    u32 v;
    SF3_SR_GET(v);
    return v;
}
