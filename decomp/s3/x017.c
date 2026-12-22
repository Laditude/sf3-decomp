/* X017 (S3 V1.001, base 0x06088000, file 0x1D3, 27,032 bytes): the member list and the status pages, with the 64x64
 * portraits. Loaded at 0x06088000 (the battle overlay X014, X018, X032 and X035 share) for the field's rooms and in
 * battle for the map menu's Member (exports 0 and 1) and a unit's page from the free-look cursor (export 3).
 * Slots 0-7 are exports (0x06088000 + 12 k). The code is 0x06088060-0x0608D7E4, data after it. Functions not in this
 * file are still the original machine code (tools/decomp/hybrid.py). */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC, the tier tests (the PC's 16-bit classes) */
#include "transl_values.h"  /* TRV(): the translation's engine values (docs/TRANSLATION_CHANGES.md) */
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */
#include "blacksmith.h"    /* OPT_BLACKSMITH: the Temper mark (the sparkle on the icons) */
#include "text_icons.h"    /* the level colours, the icon codes (OPT_FRIENDSHIP_COUNTER, OPT_RESISTANCE_ICONS) */
#include "qol_runtime.h"   /* the Friendship Counter's mode at run time */
#include "sprite_portrait.h"   /* OPT_SPRITE_PORTRAITS: a unit without a portrait shown with its sprite */
#if OPT_RESTORED_FRIENDSHIPS
#if defined(__has_include) && __has_include("restored_friends_gen.h")
#include "restored_friends_gen.h"      /* OPT_RESTORED_FRIENDSHIPS: rf_name, the names of the friendship types 15-24 (the build's types.csv) */
#else
#include "restored_friends.h"
#endif
#endif
#include "hp_display.h"    /* OPT_SHOW_HIGH_HP, OPT_HIDDEN_HP: the HP numbers of the summary and the page */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (spell_t, SPELL_UGETI, SPELL_ICON_OFS) */
#include "spell_slots.h"   /* OPT_SPELL_SLOTS: the unit's eight slots (SS_ID, SS_LV): the magic page lists the first four filled */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB, SPELL_NAME_MSG, SPELL_DESC_MSG */
#if OPT_SKILL_TREE
#include "skill_tab.h"     /* OPT_SKILL_TREE: the SKILL tab (its code is in the cartridge block; this file only calls it) */
#endif

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_class_tier     CALLF(0x0602A1BC, s32, (s32))          /* export 37: 2 above class 71, 1 above 31 */
#define x002_item_row       CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row */

/* X002 */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20: the force listed (mode, out): count */
/* the force listed out of battle (no flag 0x22E or 0x103): mode 1, the active party; with OPT_RESERVES_IN_TOWN mode 0,
 * the party and its reserve, as at HQ (options.h) */
#define TOWN_MODE           (OPT_RESERVES_IN_TOWN ? 0 : 1)
#define x002_spell_row      CALLF(0x0602A1D4, u8 *, (s32))         /* export 39: a spell's row */
#define x002_friend_points  CALLF(0x0602A150, s32, (s32, s32))     /* export 28: a pair's friendship points (a byte) */

/* X003 (text and windows, 0x06036800) */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_export6        CALLF(0x06036848, void, (u32))         /* a window's text cleared */
#define x003_export8        CALLF(0x06036860, void, (u32, s32, s32, s32, s32))   /* a window's area cleared (x, y,
                                                                      x2, y2) */
#define x003_export9        CALLF(0x0603686C, void, (u32, s32, s32, s32, s32, s32, s32))   /* a window's area moved
                                                                      (x, y, x2, y2, dx, dy) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, u32, s32, s32))   /* export 19: (value, digits, window,
                                                                      x, y) */
#define x003_text_params_reset CALLF(0x06036908, void, (void))     /* export 22: the message parameters cleared */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour (default 7) */
#define x003_number_style   CALLF(0x06036950, void, (s32))         /* export 28: 0x0603C608 (default 0) */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's cursor or arrow (window,
                                                                      kind, flags, 0, 0) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */
#define x003_export34       CALLF(0x06036998, void, (u32))         /* it removed */

/* 1ST */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))        /* the load queue flushed */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_load_cb        CALLF(FN1ST(0x06012238), s32, (s32, u32, s32, s32, u32, u32))   /* part of a file queued
                                                                      (id, destination, offset, size, callback, arg) */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, depth, source, 64) */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_debug_number   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), s32, (u32, u32, s32))    /* (destination, source, bytes) */

/* X003 */
#define x003_msg_width      CALLF(0x0603695C, s32, (u32))          /* export 29: a message's width as laid out */
#define x003_print_codes    CALLF(0x060368B4, void, (s16 *, u32, s32, s32))   /* export 15: codes at (x, y) */
/* X012 (battle library, 0x06070000; X022 in the field) */
#define x012_is_boss        CALLF(0x060702AC, s32, (s32))          /* export 57: a boss (s16) */

/* X013 (battle results, 0x06080000; in battle) */
#define x013_pair_support   CALLF(0x06080048, s32, (s32, s32, s32 *))   /* export 6: friendship level of a and b,
                                                                      {type, value} pairs into out */
#define x013_support_types  CALLF(0x06080054, s32, (s32, s32 *))   /* export 7: a character's support types */
#define x013_element_mod    CALLF(0x06080060, s32, (s32, s32))     /* export 8: a unit's element modifier k */
#define x013_weapon_table   CALLF(0x0608006C, s32, (s32))          /* export 9 */
#define x013_specials       CALLF(0x06080078, s32, (s32, s32, s32 *))   /* export 10: specials ready of the kinds in
                                                                      mask into out: count */
#define x002_weapon_skill   CALLF(0x0602A27C, u8 *, (s32))         /* X002 export 53: the unit's weapon-skill entry */

#define S_BOSS              0x060894D0              /* "BOSS" */
#define S_L                 0x060894D8              /* "L" */
#define S_HP                0x060894DC              /* "HP" */
#define S_MP                0x060894E0              /* "MP" */
#define S_QQQ               0x060894E4              /* "???" */

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +0x104.. the button masks */
#define PAD_PRESSED         (*(s16 *)0x060214AE)
#define PAD_REPEAT          (*(s16 *)0x060214B4)                   /* pressed, repeating while held */
/* the data words of the battle menus (X011) or the field menus (X021) at 0x06068000 + 12 k: images */
#define ICON_FRAME          MEM32(0x06068000)       /* slot 0: the icon frame */
#define MARKS_IMG           MEM32(0x0606800C)       /* slot 1: the level marks */
#define ST_ICONS_IMG        MEM32(0x06068018)       /* slot 2: the status icons */
#define DOTS_IMG            MEM32(0x06068024)       /* slot 3: 8 x 8 marks (the broken mark) */
#define SPELL_ICONS         ((u32 *)SPELL_ICON_TAB(MEM32(0x06068030)))   /* slot 4: the spells' icons in 0x002D0000 + 0x12A48 */
#define ITEM_ICONS          ((u32 *)MEM32(0x0606803C))   /* slot 5: the items' icons in 0x002D0000 */

/* X017's own data (module variables through plain pointers: decomp/README.md) */
#define ST_ICON_OFF         ((u32 *)0x0608D868)     /* the status icons' offsets in ST_ICONS_IMG */
#define SHOWN_ST            (*(u8 *)0x0608D894)     /* sprites shown (their handles to free): the list's statuses */
#define SHOWN_MG            (*(u8 *)0x0608D895)     /* spells */
#define SHOWN_ML            (*(u8 *)0x0608D896)     /* the spells' level marks */
#define SHOWN_IT            (*(u8 *)0x0608D897)     /* items */
#define SHOWN_EQ            (*(u8 *)0x0608D898)     /* worn items */
#define COUNT               (*(s32 *)0x0608D89C)    /* the member list's length */
#define IDX                 (*(s32 *)0x0608D8A0)    /* the member shown */
#define VIEW_OTHER          (*(s32 *)0x0608D8A4)    /* export 2's unit: 1 for a monster or record +0x97 set */
#define VIEW_FACE           (*(s32 *)0x0608D8A8)    /* export 2's portrait (-1 none) */
#define ARROW_UP            (*(u32 *)0x0608D8AC)    /* the list's arrows (X003 export 32) */
#define ARROW_DN            (*(u32 *)0x0608D8B0)
#define ARROW_UP_ON         (*(u8 *)0x0608D8B4)
#define ARROW_DN_ON         (*(u8 *)0x0608D8B5)
#define PCUR                (*(u32 *)0x0608D8B8)    /* the status page's cursor (X003 export 32) */
#define ARROW3_UP           (*(u32 *)0x0608D8BC)    /* the friendship list's arrows */
#define ARROW3_DN           (*(u32 *)0x0608D8C0)
#define FACE_BUF            (*(u32 *)0x0608D8C4)    /* a portrait's buffer (0x060BA000) */
#define FACE_OFF            ((u32 *)0x0608D8C8)     /* portrait offsets [file][character][tier] (4 x 64 x 4) */
#define NPC_FACES           ((s16 *)0x0608E8C8)     /* classes by FACE64M portrait, each group ended by 999, -1 last */
#define DOTS                ((u8 *)0x0608E998)      /* DOTS_IMG decompressed: 8 x 8 marks */
#define BLANK               0x0608EA18              /* 0x240 bytes cleared: an empty icon */
#define SPR_ITEM            ((u8 *)0x0608EC60)      /* sprite records of 7 words: the items (4) */
#define SPR_ML              ((u8 *)0x0608ECD0)      /* the spells' level marks (4 x 4) */
#define SPR_MG              ((u8 *)0x0608EE90)      /* the spells (4) */
#define SPR_EQ              ((u8 *)0x0608EF00)      /* the worn items (2) */
#define REC                 (*(u8 **)0x0608EF38)    /* the list row's record */
#define SPR_ST3             ((u8 *)0x0608EF40)      /* three status icons (0x0608A918) */
#define SPR_ST              ((u8 *)0x0608EFC0)      /* the list's status icons (4 rows x 3) */
#define FACE_REC            ((s32 *)0x0608EFA0)     /* the page's portrait (a sprite record) */
#define LIST                ((s16 *)0x0608F120)     /* the member list */
#define CUR_REC             (*(u32 *)0x0608F1A0)    /* the list's cursor (X003 export 32) */
#define CUR_ROW             (*(s16 *)0x0608F1A4)    /* its row in the window (0-3) */
#define CUR_SCROLL          (*(s16 *)0x0608F1A6)    /* the list's first member shown */
#define CUR_SEL             (*(s16 *)0x0608F1A8)    /* the member chosen */
#define CUR_PAGE            (*(s8 *)0x0608F1AA)     /* the list's page: 0 class and level, 1 HP and MP, 2 stats */
#define FR_TOP0             (*(s8 *)0x0608F1B0)     /* the friendship page's list: its first row at the start */
#define FR_TOP              (*(s8 *)0x0608F1B1)     /* its first row (a place in LIST) */
#define PART_TWO            ((u8 *)0x0608F1B8)      /* by part: 1 when the part had two entries (counts) */
#define SPR_P               ((u8 *)0x0608F1D0)      /* the status page's three icons (sprite records) */
#define FACE2_REC           ((s32 *)0x0608F230)     /* the friendship page's portrait (a sprite record) */
#define PAGE_N              ((s8 *)0x0608F1C0)      /* the page's counts by part: statuses, spells, worn, items,
                                                       members */
#define PAGE_ST             ((s8 *)0x0608F24C)      /* the shown unit's status icons */
#define FRIEND              (*(s8 *)0x0608F24F)     /* the member the friendship page pairs with (a place in LIST) */
#define PAGE_MODE           (*(s8 *)0x0608F250)     /* the status page: 0 statuses, 1 spells, 2 class and items, 3
                                                       friends */
#define PART_SEL            ((s8 *)0x0608F254)      /* the cursor in each part */

/* OPT_ENEMY_STATUS (options.h): an enemy's in-depth pages. ES_FLAG (an unused zero byte of the module's data, 0x0608D899) is set by
 * x017_unit_pages around x017_status_page: 1 for a monster or a unit of another side, 2 when it has no portrait, else 0. Set: three tabs
 * (ES_LAST is the last), no member before / after, no portrait window for 2. The other items' hooks are one #if each on their future
 * switch (HIDDEN_STATS is not built yet; HIDDEN_HP is hp_display.h's: STAT_HPMP and x017_unit_stats) */
#if OPT_ENEMY_STATUS
#define ES_FLAG             (*(u8 *)0x0608D899)
#define ES_LAST_BASE        (ES_FLAG ? 2 : 3)
#define ES_MON(u)           ((u) > 59)
#define ES_ENEMY(u)         ((u) > 59 || x002_record(u)[0x97])
#if defined(OPT_HIDDEN_STATS) && OPT_HIDDEN_STATS
#define ES_PAGES_OFF        1       /* Hidden Stats removes the pages: the original's refusal */
#else
#define ES_PAGES_OFF        0
#endif
#else
#define ES_LAST_BASE        3
#endif
#if OPT_SKILL_TREE
/* OPT_SKILL_TREE (Skill Tree phase 3): the status window's fifth tab, SKILL (tab 4), the pages' last when the build has the cartridge
 * block loaded and no battle runs (flag 0x103: SK4 A, no spending in battle), and not for an enemy's three pages (ES_LAST 2). Its
 * code and data are in the cartridge block (skill_tab.h: skill_tab(win, unit, mode, arg)); X017 holds this hook, the tab bar's
 * name, the page case and the freeing of the sprites it draws (SK_TAB_SHOWN: the tab's own flag in the cartridge, 1 while shown,
 * reset when the status page opens). */
#define SK_TAB_ON()         (ES_LAST_BASE == 3 && CART_CODE_READY() && x002_flag(0x103) != 1)
#define ES_LAST             (SK_TAB_ON() ? 4 : ES_LAST_BASE)
#define SK_TAB(win, unit, mode, arg)    CART_CALL(skill_tab, s32, (u32, s32, s32, s32))(win, unit, mode, arg)
#define SK_TAB_SHOWN()      (CART_PRESENT() && SKT_MEM(0) == 1)
/* the SKILL tab's head is ONE line (mockup M5-3: name, class, LV across the top): X017 draws the name at y 18 (a glyph's top is the window y
 * + 17), the cartridge block draws the class (message id passed) and the LV after it. The tab bar's five words are drawn by the block too
 * (mode 4: the translation's gap and offsets packed in the argument; FRIEND for FRIENDSHIP and SKILL, gaps of 9: mockup M1-5) */
#define HD_ON               (PAGE_MODE == 4)
#define HD_Y1               (SKT_HEAD_Y - SKT_TXT_OY)
#define SK_TAB_BAR_ARG      ((TRV(X017_TAB_ADV) & 0xFF) | (TRV(X017_TAB_XOFS) & 0xFF) << 8 | (TRV(X017_TAB_Y) & 0xFF) << 16)
#define SK_TAB_RESET()      do { if (CART_PRESENT()) SKT_MEM(0) = 0; } while (0)
#else
#define ES_LAST             ES_LAST_BASE
#define HD_ON               0
#define HD_Y1               0
#endif

/* text inside the code range (strings the text calls take): data, so KEEP() ends the slot before each and its
 * bytes stay (ENTRY() until 11 Nov 2026, which made each a function start: code to relink) */
KEEP(0x060881C0)
KEEP(0x06088C9C)
KEEP(0x060894D0)
KEEP(0x0608B560)
KEEP(0x0608B9C0)
KEEP(0x0608BED4)
KEEP(0x0608D064)
#if OPT_FIX_LEVEL_LABEL
#define S_LV                S_L                     /* "LV" on the disc: this module's own "L" (FIX_LEVEL_LABEL) */
#else
#define S_LV                0x0608B560              /* "LV" */
#endif
#define S_HP2               0x0608B564              /* "HP" */
#define S_MP2               0x0608B568              /* "MP" */
#define S_SLASH2            0x0608B56C              /* "/" */
#define S_DASHES            0x0608B9C0              /* "-----" */
#define S_MAX               0x0608B9C8              /* "MAX" */
#define S_PLUS              0x0608BED4              /* "+" */
#define S_TRUST             0x0608D064              /* "TrustArw_Num_Check" */
#if OPT_FIX_LEVEL_LABEL
#define S_LV2               S_L                     /* "LV" on the disc (FIX_LEVEL_LABEL) */
#else
#define S_LV2               0x06088C9C              /* "LV" */
#endif
#define S_HPMAX             0x06088CA0              /* "HP/MAX" */
#define S_MPMAX             0x06088CA8              /* "MP/MAX" */
#define S_SLASH             0x06088CB0              /* "/" */

s32 x017_image_out(u32 win, s32 *rec, u32 src, s32 flags, s32 scale);
s32 x017_image_redo(s32 *rec, u32 src, s32 scale);
s32 x017_status_list(s32 unit, s8 *out, s32 mode);
s32 x017_name_arg(s32 unit, s32 mode);
s32 x017_counts(s32 unit);
void x017_page_range(u32 win, s32 unit);
s32 x017_image_out1(u32 win, s32 *rec, u32 src, s32 unused, s32 scale);
s32 x017_face_cb(u32 dst);
s32 x017_face_file(u32 face);
s32 x017_npc_face(u32 id);
s32 x017_face_draw(u32 win, s32 *rec, u32 face, s32 x, s32 y, s32 mode);
s32 x017_face_clear(void);
s32 x017_marks(u32 win, s32 *rec, s32 n, s32 x, s32 y, s32 mode);
void x017_item_marks(u8 *buf, s32 item, s32 extra);
s32 x017_icon(u32 win, s32 *rec, s32 id, s32 x, s32 y, s32 kind, s32 extra);
s32 x017_list_draw(u32 win, u32 mode);
s32 x017_list_scroll(u32 win, s32 dir);
s32 x017_spells_view(u32 win, s32 unit, s32 mode, s32 flag);
s32 x017_worn_view(u32 win, s32 unit, s32 mode, s32 flag);
s32 x017_status_view(u32 win, s32 unit, s32 row, s32 mode, s32 kind);
s32 x017_items_view(u32 win, s32 unit, s32 mode, s32 flag);
s32 x017_list_input(void);
s32 x017_list_arrows(u32 win);
s32 x017_confirm_input(void);
s32 x017_unit_view(s32 unit);
s32 x017_unit_stats(u32 win, s32 unit, s32 mode);
s32 x017_status_page(s32 unit);
s32 x017_page_turn(u32 win, s32 dir);
void x017_page_head(u32 win, s32 unit);
s32 x017_page_part(u32 win, s32 unit, u32 part);
s32 x017_page_magic(u32 win, s32 unit, u32 part);
s32 x017_page_cursor(u32 win, s32 a, s32 b, s32 c, s32 d, s32 part);
s32 x017_page_class(u32 win, s32 unit, u32 part);
s32 x017_page_friends(u32 win, s32 unit, u32 part);
s32 x017_page_icons(u32 win, u32 layout, s32 mode);
s32 x017_page_desc(u32 win, s32 unit, u32 part);
s32 x017_page_clear(u32 win, s32 keep);
s32 x017_page_free(void);
s32 x017_page_input(void);
s32 x017_rec_clear(s32 *rec);

/* ---- sprites ---------------------------------------------------------------------------------------------------- */

/* an image shown in a window: a handle laid out (rec w, h; 2, src, 64) and a sprite command (x, y, scale (0: 0x10000),
 * 2, 0xA0, 0x2000 | flags, size, colour) linked in. -1 when X003 has no command free, else 0 */
ORIG(0x06088060) s32 x017_image_out(u32 win, s32 *rec, u32 src, s32 flags, s32 scale)
{
    u8 *c;
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    rec[0] = (s32)x003_cmd_new();
    if (!rec[0]) return -1;
    c = (u8 *)rec[0];
    *(s16 *)(c + 8) = rec[3];
    *(s16 *)(c + 10) = rec[4];
    *(s32 *)(c + 12) = scale ? scale : 0x10000;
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

/* an image laid out again for a shown sprite record (the old handle freed) with a new scale. Returns 0 */
ORIG(0x06088148) s32 x017_image_redo(s32 *rec, u32 src, s32 scale)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    *(s16 *)((u8 *)rec[0] + 24) = rec[2] >> 3;
    *(s32 *)((u8 *)rec[0] + 12) = scale;
    return 0;
}

/* export 4: export 2 again and again (a test) */
ORIG(0x060881A8) void x017_test(void)
{
    for (;;) x017_unit_view(0);
}

/* ---- the status icons, the marks ---------------------------------------------------------------------------- */

/* a unit's statuses as icon numbers into out (3 at most, cleared first): asleep (+0x9E) 1, or the first of +0xA2 5,
 * +0xA4 7, +0x9F 2, +0xA8 9, +0xA9 10; then cursed (+0xA6 bit 0) 8, poisoned (+0xA3) 6, +0xA1 4, +0xA0 3. Mode 1
 * stops at the first and returns 1; else returns 0 (X011 export 22 without the clearing) */
#define ADD_ICON(v)                                                                                                   \
    do {                                                                                                              \
        out[n] = (v);                                                                                                 \
        n++;                                                                                                          \
        if (mode == 1) return 1;                                                                                      \
    } while (0)
ORIG(0x06089C00) s32 x017_status_list(s32 unit, s8 *out, s32 mode)
{
    u8 *r = x002_record(unit);
    s32 n;
    for (n = 0; n <= 2; n++) out[n] = 0;
    n = 0;
    if ((s8)r[0x9E] > 0) ADD_ICON(1);
    if ((s8)r[0xA2] > 0 && !*out) ADD_ICON(5);
    if ((s8)r[0xA4] > 0 && !*out) ADD_ICON(7);
    if ((s8)r[0x9F] > 0 && !*out) ADD_ICON(2);
    if ((s8)r[0xA8] > 0 && !*out) ADD_ICON(9);
    if ((s8)r[0xA9] > 0 && !*out) ADD_ICON(10);
    if ((r[0xA6] & 1) && n <= 2) ADD_ICON(8);
    if ((s8)r[0xA3] > 0 && n <= 2) ADD_ICON(6);
    if ((s8)r[0xA1] > 0 && n <= 2) ADD_ICON(4);
    if ((s8)r[0xA0] > 0 && n <= 2) ADD_ICON(3);
    return 0;
}

/* export 5: four 16 x 8 marks at x + 17 k, y (sprite records of 7 words from rec): the first n the image 0x060BE000,
 * the rest 0x060BE480 (cleared when n is below 4). Mode 0 shows them, 1 lays them out again. Returns 0 */
__attribute__((optimize("no-tree-loop-distribute-patterns")))
ORIG(0x0608A16C) s32 x017_marks(u32 win, s32 *rec, s32 n, s32 x, s32 y, s32 mode)
{
    s32 k;
    if (n <= 3)
        for (k = 0; k <= 127; k++) ((u8 *)0x060BE480)[k] = 0;
    for (k = 0; k <= 3; k++, rec += 7, x += 17) {
        rec[3] = x;
        rec[4] = y;
        rec[5] = 16;
        rec[6] = 8;
        if (mode == 0) x017_image_out(win, rec, k >= n ? 0x060BE480 : 0x060BE000, 0, 0x10000);
        if (mode == 1) x017_image_redo(rec, k >= n ? 0x060BE480 : 0x060BE000, 0x10000);
    }
    return 0;
}

/* the message parameters cleared and a unit set as argument (mode 0: kind 1, 1: kind 3, others none). Returns 0 */
ORIG(0x0608A224) s32 x017_name_arg(s32 unit, s32 mode)
{
    x003_text_params_reset();
    if (mode == 0)
        x003_msg_arg_set(unit, 1);
    else if (mode == 1)
        x003_msg_arg_set(unit, 3);
    return 0;
}

/* a number with no fixed digits at (x, y), one digit moved right by 8. Nothing refers to it. Returns 0 */
ORIG(0x0608A260) s32 x017_number_at(u32 win, s32 v, s32 x, s32 y)
{
    x003_number(v, 0, win, x + (v > 9 ? 0 : 8), y);
    return 0;
}

/* a unit's counts for its pages (PAGE_N): statuses, known spells (+0x24, 2 bytes each), worn items (+0x2C, two),
 * items (+0x30, four), the members left (at most 9); a count of 2 statuses or spells sets PART_TWO[0] / [1], and those
 * two counts drop by one above 1. Returns 0 */
ORIG(0x0608CB40) s32 x017_counts(s32 unit)
{
    s8 st[4];
    s32 k, nst = 0, nsp = 0, nworn = 0, nit = 0, m;
    x017_status_list(unit, st, 0);
    for (k = 0; k <= 3; k++) {
        if (k <= 1 && *(s16 *)(x002_record(unit) + 44 + 2 * k)) nworn++;
        if (k <= 2 && st[k]) nst++;
        if (*(s16 *)(x002_record(unit) + 48 + 2 * k)) nit++;
#if !OPT_SPELL_SLOTS
        if (SPELL_UGETI(x002_record(unit), 36 + 2 * k)) nsp++;
#endif
    }
#if OPT_SPELL_SLOTS
    for (k = 0; k < SS_SLOTS && nsp < SS_SHOWN; k++)      /* the filled slots of the eight, as many as the page shows */
        if (SS_ID(unit, x002_record(unit), k)) nsp++;
#endif
    if (nst == 2) PART_TWO[0] = 1;
    if (nsp == 2) PART_TWO[1] = 1;
    if (nst > 1) nst--;
    if (nsp > 1) nsp--;
    PAGE_N[0] = nst;
    PAGE_N[1] = nsp;
    PAGE_N[2] = nworn;
    PAGE_N[3] = nit;
    m = COUNT - 2;
    if (m > 9) m = 9;
    PAGE_N[4] = m;
    return 0;
}

/* ---- icons ------------------------------------------------------------------------------------------------------ */

/* an icon in a sprite record (24 x 24; status icons 16 x 16) at (x, y): kind 0 an item (id & 0x1FF, with its marks),
 * 1 a spell, 2 a status (ST_ICON_OFF), 6 none; 3, 4, 5 and 7 the same laid out again. An empty one (a status 0, an
 * offset 0, kinds 6 and 7) shows the blank. Returns 0, -1 for another kind */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x0608A28C) s32 x017_icon(u32 win, s32 *rec, s32 id, s32 x, s32 y, s32 kind, s32 extra)
{
    s32 k = (s8)kind, e = (s8)extra, idx, blank = 0, sz;
    u32 src = 0;
    idx = k == 0 || k == 3 ? id & ITEM_ID_MASK : id;
    if (k < 0 || k > 7) return -1;
    rec[3] = x;
    rec[4] = y;
    sz = k == 2 || k == 5 ? 16 : 24;
    rec[5] = sz;
    rec[6] = sz;
    switch (k) {
    case 0:
    case 3:
        src = ITEM_ICONS[idx];
        break;
    case 1:
    case 4:
        src = SPELL_ICON_OFS(SPELL_ICONS, idx) + 0x12A48;
        break;
    case 2:
    case 5:
        src = ST_ICON_OFF[idx];
        if (!id) blank = 1;
        break;
    default:
        blank = 1;
        break;
    }
    if (!src) blank = 1;
    if (k == 2 || k == 5)
        s1st_decompress(ST_ICONS_IMG + src, 0x060BE480);
    else {
        s1st_decompress(src + 0x002D0000, 0x060BE480);
        if (k == 0 || k == 3) x017_item_marks((u8 *)0x060BE480, id, e);
    }
    if (k <= 1 || k == 6) {
        if (blank == 1) x017_image_out(win, rec, BLANK, 0, 0x10000);
        if (blank == 0) x017_image_out(win, rec, 0x060BE480, 0, 0x10000);
    }
    if (k == 2) {
        if (blank == 1) x017_image_out(win, rec, BLANK, 0, 0x10000);
        if (blank == 0) x017_image_out(win, rec, 0x060BE480, 0, 0x10000);
    }
    if (k == 3 || k == 4 || k == 5 || k == 7) {
        if (blank == 1) x017_image_redo(rec, BLANK, 0x10000);
        if (blank == 0) x017_image_redo(rec, 0x060BE480, 0x10000);
    }
    return 0;
}

/* two 8 x 8 marks (DOTS_IMG read into 0x060BE480 for a nonzero id) in the sprite records a and b: a at (x - 8, y - 8),
 * or with bit 14 of id at (x + 8, y + 8) and the second mark; b at (x - 8, y - 8), the first mark only with bit 14 and
 * flag not 1. Id 0 (or bit 14 clear with flag 1) shows blanks. Mode 0 shows, 1 lays out again. Nothing refers to it.
 * Returns 0 */
ORIG(0x0608A4C4) s32 x017_dual_mark(u32 win, s32 *a, s32 *b, s32 id, s32 x, s32 y, s32 mode, s32 flag)
{
    s32 v = (s16)id, off = 0, bit;
    if (v) s1st_decompress(DOTS_IMG, 0x060BE480);
    a[5] = 8;
    a[6] = 8;
    b[5] = 8;
    b[6] = 8;
    bit = (u32)v >> 14 & 1;
    if (!bit) {
        a[3] = x - 8;
        a[4] = y - 8;
        if (flag == 1) v = 0;
    } else {
        a[3] = x + 8;
        off = 64;
        a[4] = y + 8;
    }
    b[3] = x - 8;
    b[4] = y - 8;
    if (mode == 0) {
        if (v) {
            x017_image_out(win, a, 0x060BE480 + off, 0, 0x10000);
            x017_image_out(win, b, bit == 1 && flag != 1 ? 0x060BE480 : BLANK, 0, 0x10000);
        }
        if (!v) {
            x017_image_out(win, a, BLANK, 0, 0x10000);
            x017_image_out(win, b, BLANK, 0, 0x10000);
        }
    } else if (mode == 1) {
        if (v) {
            x017_image_redo(a, 0x060BE480 + off, 0x10000);
            x017_image_redo(b, bit == 1 && flag != 1 ? 0x060BE480 : BLANK, 0x10000);
        }
        if (!v) {
            x017_image_redo(a, BLANK, 0x10000);
            x017_image_redo(b, BLANK, 0x10000);
        }
    }
    return 0;
}

/* three status icons of a unit (16 x 16, SPR_ST3) leftwards from x - 6, 10 apart, at y 10. Nothing refers to it.
 * Returns 0 */
__attribute__((optimize("no-tree-loop-distribute-patterns")))
ORIG(0x0608A918) s32 x017_status_row3(u32 win, s32 x, s32 unit)
{
    s8 st[4];
    s32 k, d = 6, *rec = (s32 *)SPR_ST3;
    for (k = 0; k <= 2; k++) st[k] = 0;
    x017_status_list(unit, st, 0);
    for (k = 0; k <= 2; k++, rec += 7, d += 10) {
        rec[5] = 16;
        rec[6] = 16;
        rec[4] = 10;
        rec[3] = x - d;
        if (st[k]) {
            s1st_decompress(ST_ICONS_IMG + ST_ICON_OFF[st[k]], 0x060BE480);
            x017_image_out(win, rec, 0x060BE480, 0, 0x10000);
        } else
            x017_image_out(win, rec, BLANK, 0, 0x10000);
    }
    return 0;
}

/* an item icon's marks (24 x 24 at buf; DOTS_IMG read into DOTS): extra 1 the first 8 x 8 mark top left, a broken item
 * (bit 14) the second bottom right */
__attribute__((optimize("no-tree-loop-distribute-patterns")))
ORIG(0x0608A9E0) void x017_item_marks(u8 *buf, s32 item, s32 extra)
{
    u8 *p = buf;
    s32 r, c;
    s1st_decompress(DOTS_IMG, (u32)DOTS);
    if ((s8)extra == 1 && !OPT_BLACKSMITH)   /* the Blacksmith mod drops the worn items' "E" (round 92 BS14) */
        for (r = 0; r <= 7; r++, p += 16)
            for (c = 0; c <= 7; c++) *p++ = DOTS[r * 8 + c];
    if (item & 0x4000) {
        p = buf + 0x190;
        for (r = 0; r <= 7; r++, p += 16)
            for (c = 0; c <= 7; c++) *p++ = DOTS[64 + r * 8 + c];
    }
#if OPT_BLACKSMITH
    /* a tempered item (blacksmith.h): the sparkle over the icon's top left (1ST's s1st_bs_sparkle, as every screen draws it; the
     * "E" mark is not drawn with the mod) */
    BS_SPARKLE(buf, item, BS_ITEM_CG);
#endif
}

/* ---- the member list ------------------------------------------------------------------------------------------ */

/* export 0: the member list (the force by X002 export 20: mode 0 with flag 0x22E, 3 with 0x103, else 1) starting on
 * unit: windows for the gold (message 0x35, 0x36 and GS +12), the worn items, the spells, the items, the portrait and
 * the list (its cursor and arrows; pages by left / right: list_draw). Each change redraws the list and the chosen
 * member's views. Returns the member confirmed, -1 cancelled or unit not listed, 0 when a window can't be made (those
 * made are left open) */
__attribute__((optimize("no-tree-loop-distribute-patterns")))
ORIG(0x06088248) s32 x017_member_list(s32 unit)
{
    u32 w0, w1, w2, w3, w4, wl;
    s32 i, k, r;
    ARROW_UP_ON = 0;
    ARROW_DN_ON = 0;
    if (!(w4 = x003_export2(40, 54, 64, 64, 2))) return 0;
    if (!(w0 = x003_export2(40, 114, 64, 31, 0))) return 0;
    if (!(w1 = x003_export2(0x81, 76, 88, 108, 0))) return 0;
    if (!(w2 = x003_export2(0xF7, 52, 123, 60, 0))) return 0;
    if (!(w3 = x003_export2(0xF7, 112, 123, 35, 0))) return 0;
    if (!(wl = x003_export2(0x9E, 0xB4, 0x12C, 74, 0))) return 0;
    s1st_decompress(ICON_FRAME, 0x060BE180);
    s1st_decompress(MARKS_IMG, 0x060BE000);
    SHOWN_ST = 0;
    COUNT = x002_members(x002_flag(0x22E) ? 0 : x002_flag(0x103) ? 3 : TOWN_MODE, LIST);
    for (i = 0; i < COUNT; i++)
        if (LIST[i] == unit) {
            unit = i;
            break;
        }
    if (i >= COUNT) {
        x003_export34(CUR_REC);
        x003_window_close_se(wl);
        x003_window_close_se(w2);
        x003_window_close_se(w1);
        x003_window_close_se(w0);
        x003_window_close_se(w4);
        x003_window_close_se(w3);
        return -1;
    }
    x017_face_clear();
    if (!unit) {
        CUR_ROW = 0;
        CUR_SCROLL = 0;
    }
    CUR_SEL = unit;
    CUR_PAGE = 0;
    for (i = 0; i <= 0x23F; i++) ((u8 *)BLANK)[i] = 0;
    CUR_REC = x003_export32(wl, 0, 0x12C, 14, 0);
    x003_export33(CUR_REC, 0, CUR_ROW * 14 + 15, 6);
    x017_list_draw(wl, 0);
    x003_export6(w0);
    x003_style_reset();
    x003_text_at(0x35, w0, 0, 0);
    x003_text_at(0x36, w0, 51, 15);
    x003_number_style(8);
    x003_number(*(s32 *)(GS + 12), 6, w0, -7, 15);
    x017_worn_view(w2, LIST[CUR_SEL], 0, 0);
    x017_spells_view(w1, LIST[CUR_SEL], 1, 0);
    x017_items_view(w3, LIST[CUR_SEL], 0, 0);
    x017_face_draw(w4, FACE_REC, x017_npc_face(LIST[CUR_SEL]), 32, 32, 0);
    SHOWN_MG = 1;
    SHOWN_ML = 1;
    SHOWN_IT = 1;
    SHOWN_EQ = 1;
    x017_list_arrows(wl);
    r = 0;
    do {
        if (r > 0) {
            x017_list_arrows(wl);
            if (r == 1) x017_list_draw(wl, 1);
            if ((u32)(r - 2) <= 1) {
                x017_list_scroll(wl, r - 2);
                x017_list_draw(wl, r);
            }
            if ((u32)(r - 2) <= 1 || r == 4) {
                x017_face_draw(w4, FACE_REC, x017_npc_face(LIST[CUR_SEL]), 32, 32, 1);
                x017_worn_view(w2, LIST[CUR_SEL], 3, 0);
                x017_spells_view(w1, LIST[CUR_SEL], 4, 0);
                x017_items_view(w3, LIST[CUR_SEL], 3, 0);
            }
        }
        s1st_frame_wait(1);
        r = x017_list_input();
    } while (r >= 0);
    if (ARROW_UP_ON == 1) x003_export34(ARROW_UP);
    if (ARROW_DN_ON == 1) x003_export34(ARROW_DN);
    x003_export34(CUR_REC);
    x003_window_close_se(wl);
    x003_window_close_se(w2);
    x003_window_close_se(w1);
    x003_window_close_se(w0);
    x003_window_close_se(w4);
    x003_window_close_se(w3);
    s1st_frame_wait(1);
    s1st_load_wait();
    s1st_text_free(FACE_REC[1]);
    for (i = 0; i <= 3; i++) {
        if (SHOWN_IT == 1 && s1st_text_free(*(s32 *)(SPR_ITEM + 28 * i + 4)) == -1) s1st_debug_print(0x060881C0, 0, 15);
        if (SHOWN_MG == 1 && s1st_text_free(*(s32 *)(SPR_MG + 28 * i + 4)) == -1) s1st_debug_print(0x060881D8, 0, 15);
        if (i <= 1 && SHOWN_EQ == 1 && s1st_text_free(*(s32 *)(SPR_EQ + 28 * i + 4)) == -1)
            s1st_debug_print(0x060881F0, 0, 15);
        for (k = 0; k <= 3; k++) {
            if (SHOWN_ML == 1 && s1st_text_free(*(s32 *)(SPR_ML + 112 * i + 28 * k + 4)) == -1)
                s1st_debug_print(0x06088208, 0, 15);
            if (k <= 2 && SHOWN_ST == 1 && i < COUNT && s1st_text_free(*(s32 *)(SPR_ST + 84 * i + 28 * k + 4)) == -1)
                s1st_debug_print(0x06088228, 0, 15);
        }
    }
    if (SHOWN_IT == 1) SHOWN_IT = 0;
    if (SHOWN_MG == 1) SHOWN_MG = 0;
    if (SHOWN_EQ == 1) SHOWN_EQ = 0;
    if (SHOWN_ML == 1) SHOWN_ML = 0;
    if (SHOWN_ST == 1) SHOWN_ST = 0;
    IDX = CUR_SEL;
    s1st_frame_wait(3);
    if (r == -1) return -1;
    if (r == -2) return LIST[CUR_SEL];
    return 0;
}

/* the member list's rows (from CUR_SCROLL, four at most) on its page: mode 0 all with the heading, 1 the page turned
 * (redrawn from x 80), 2 / 3 scrolled down / up (only the row that came in). Page 0: the name (0x137; colour 3 at HP 0,
 * 5 with a status), the class (0x19F + class), the level, the statuses (kind 0); 1: the level, HP / max HP and MP / max
 * MP, the statuses (kind 2); 2: +0x85, +0x86, +0x87, +0x89, +0x88 and +0x95. A turn or a scroll frees the status
 * icons first. Returns 0 */
ORIG(0x06088CB4) s32 x017_list_draw(u32 win, u32 mode)
{
    s8 st[4];
    s32 scroll = CUR_SCROLL, last, i, j, n, row = 0, c = 0, y;
    last = COUNT;
    if (COUNT > 3) last = scroll + 3;
    if (last >= COUNT) last = COUNT - 1;
    if (mode <= 1) {
        x003_export8(win, 80, 0, 0x12C, 74);
        if (SHOWN_ST != 1) goto drawn;
    } else {
        if ((u8)CUR_PAGE > 1) goto drawn;
        if (CUR_PAGE == 1) x003_export8(win, 106, 10, 0xAC, 74);
        if (CUR_PAGE == 0) x003_export8(win, 0xDC, 10, 0x12C, 74);
        if (SHOWN_ST != 1) goto drawn;
    }
    n = COUNT > 3 ? 4 : (s16)COUNT;
    for (i = 0; i < n; i++)
        for (j = 0; j <= 2; j++)
            if (SHOWN_ST == 1) s1st_text_free(*(s32 *)(SPR_ST + 84 * i + 28 * j + 4));
    SHOWN_ST = 0;
drawn:
    x003_style_reset();
    if (CUR_PAGE == 1) goto page1;
    if (CUR_PAGE == 2) goto page2;
    if (CUR_PAGE != 0) return 0;

    x003_style_reset();
    for (i = (s16)scroll; i <= last; i++, row++)
        if (!SHOWN_ST) x017_status_view(win, LIST[i], row, 2, 0);
    if (!SHOWN_ST) SHOWN_ST = 1;
    if (mode <= 1) {
        x003_style_reset();
        if (mode == 0) x003_text_at(0x8B, win, 6, 0);
        x003_text_at(0x8C, win, 80, 0);
        x003_string(S_LV2, win, 0xBE, 0);
        x003_text_at(0xA3, win, 0xE0, 0);
        row = 0;
    }
    if (mode == 2) {
        scroll = last;
        row = 3;
    }
    if (mode == 3) {
        last = scroll;
        row = 0;
    }
    for (i = (s16)scroll; i <= last; i++, row++) {
        REC = x002_record(LIST[i]);
        x003_style_reset();
        if (mode == 0 || mode - 2 <= 1) {
            if (*(s16 *)(x002_record(LIST[i]) + 0x82) <= 0) {
                c = 2;
                x003_colour(3);
            } else {
                c = (s8)x017_status_list(LIST[i], st, 1);
                if (c == 1) x003_colour(5);
            }
            if (mode != 1) {
                x017_name_arg(LIST[i], 0);
                x003_text_at(0x137, win, 6, row * 14 + 14);
                x003_style_reset();
            }
        }
        if (c) {
            x003_style_reset();
            c = 0;
        }
        y = row * 14 + 14;
        x003_text_at(CLS_NAME(REC) + 0x19F, win, 80, y);
        x003_number_style(8);
        x003_number(REC[0x13], 2, win, 0xB4, y);
    }
    return 0;

page1:
    x003_style_reset();
    for (i = (s16)scroll; i <= last; i++, row++)
        if (!SHOWN_ST) x017_status_view(win, LIST[i], row, 2, 2);
    if (!SHOWN_ST) SHOWN_ST = 1;
    if (mode <= 1) {
        x003_style_reset();
        row = 0;
        x003_string(S_LV2, win, 80, 0);
        x003_string(S_HPMAX, win, 0xB3, 0);
        x003_string(S_MPMAX, win, 0xF4, 0);
        x003_text_at(0xA3, win, 108, 0);
    }
    if (mode == 2) {
        scroll = last;
        row = 3;
    }
    if (mode == 3) {
        last = scroll;
        row = 0;
    }
    for (i = (s16)scroll; i <= last; i++, row++) {
        x003_style_reset();
        REC = x002_record(LIST[i]);
        x003_style_reset();
        if (mode - 2 <= 1) {
            if (*(s16 *)(x002_record(LIST[i]) + 0x82) <= 0)
                x003_colour(3);
            else if ((s8)x017_status_list(LIST[i], st, 1) == 1)
                x003_colour(5);
            x017_name_arg(LIST[i], 0);
            x003_text_at(0x137, win, 6, row * 14 + 14);
            x003_style_reset();
        }
        y = row * 14 + 14;
        x003_string(S_SLASH, win, 0xC3, y);
        x003_string(S_SLASH, win, 0x104, y);
        x003_number_style(8);
        x003_number(REC[0x13], 2, win, 70, y);
        x003_number(*(s16 *)(REC + 0x82), 2, win, 0xA9, y);
        x003_number(*(s16 *)(REC + 16), 2, win, 0xD0, y);
        x003_number(REC[0x84], 2, win, 0xEA, y);
        x003_number(REC[18], 3, win, 0x109, y);
    }
    return 0;

page2:
    x003_style_reset();
    if (mode <= 1) {
        x003_style_reset();
        row = 0;
        x003_text_at(0x81, win, TRV(X017_LIST_H1_X), 0);     /* the translation moves these columns: docs/TRANSLATION_CHANGES.md */
        x003_text_at(0x82, win, TRV(X017_LIST_H2_X), 0);
        x003_text_at(0x9F, win, TRV(X017_LIST_H3_X), 0);
        x003_text_at(0xA2, win, 0xC3, 0);
        x003_text_at(0xA0, win, TRV(X017_LIST_H4_X), 0);
        x003_text_at(0xA1, win, TRV(X017_LIST_H5_X), 0);
    }
    if (mode == 2) {
        scroll = last;
        row = 3;
    }
    if (mode == 3) {
        last = scroll;
        row = 0;
    }
    for (i = (s16)scroll; i <= last; i++, row++) {
        x003_style_reset();
        REC = x002_record(LIST[i]);
        if (mode - 2 <= 1) {
            if (*(s16 *)(x002_record(LIST[i]) + 0x82) <= 0)
                x003_colour(3);
            else if ((s8)x017_status_list(LIST[i], st, 1) == 1)
                x003_colour(5);
            if (mode != 1) {
                x017_name_arg(LIST[i], 0);
                x003_text_at(0x137, win, 6, row * 14 + 14);
            }
            x003_style_reset();
        }
        x003_number_style(8);
        y = row * 14 + 14;
        x003_number(REC[0x85], 2, win, 82, y);
        x003_number(REC[0x86], 2, win, TRV(X017_LIST_N2_X), y);
        x003_number(REC[0x87], 2, win, TRV(X017_LIST_N3_X), y);
        x003_number(REC[0x89], 2, win, TRV(X017_LIST_N4_X), y);
        x003_number(REC[0x88], 2, win, TRV(X017_LIST_N5_X), y);
        x003_number(REC[0x95], 6, win, 0xEC, y);
    }
    return 0;
}

/* ---- one unit -------------------------------------------------------------------------------------------------- */

/* export 2: one unit's summary (any unit, a monster too): its worn items, spells, items, the portrait when it has one
 * (VIEW_FACE) and its stats (unit_stats), until confirm or cancel. IDX is its place in the member list (0 if not
 * listed). Returns 1 confirmed, -1 cancelled or a window not made (those made are left open) */
__attribute__((optimize("no-tree-loop-distribute-patterns")))
ORIG(0x06088850) s32 x017_unit_view(s32 unit)
{
    u32 wf = 0, ws, we, wi, wt;
    s32 i, k, r, at = 0;
    u8 *p;
    VIEW_OTHER = 0;
    p = x002_record(unit);
    if (unit > 59 || p[0x97]) VIEW_OTHER = 1;
    VIEW_FACE = x017_npc_face(unit);
    if (VIEW_FACE != -1)
        if (!(wf = x003_export2(40, 54, 64, 64, 2))) return -1;
    if (!(ws = x003_export2(0x81, 0xA3, 88, 108, 0))) return -1;
    if (!(we = x003_export2(0xF7, 0x8B, 123, 60, 0))) return -1;
    if (!(wi = x003_export2(0xF7, 0xC7, 123, 35, 0))) return -1;
    if (!(wt = x003_export2(0xC5, 59, 0xE0, 74, 0))) return -1;
    *(s16 *)(ws + 22) = 3;
    *(s16 *)(we + 22) = 4;
    *(s16 *)(wi + 22) = 5;
    *(s16 *)(wt + 22) = 2;
    COUNT = x002_members(x002_flag(0x22E) ? 0 : x002_flag(0x103) ? 3 : TOWN_MODE, LIST);
    for (i = 0; i < COUNT; i++)
        if (LIST[i] == unit) {
            at = i;
            break;
        }
    IDX = at;
    s1st_decompress(MARKS_IMG, 0x060BE000);
    SHOWN_ST = 0;
    if (VIEW_FACE != -1) x017_face_clear();
    for (i = 0; i <= 0x23F; i++) ((u8 *)BLANK)[i] = 0;
    x017_worn_view(we, unit, 0, 0);
    x017_spells_view(ws, unit, 1, 0);
    x017_items_view(wi, unit, 0, 0);
    if (VIEW_FACE != -1) x017_face_draw(wf, FACE_REC, VIEW_FACE, 32, 32, 0);
    SHOWN_MG = 1;
    SHOWN_ML = 1;
    SHOWN_IT = 1;
    SHOWN_EQ = 1;
    x017_unit_stats(wt, unit, 0);
    x003_style_reset();
    s1st_frame_wait(1);
    while ((r = x017_confirm_input()) >= 0) s1st_frame_wait(1);
    x003_window_close_se(wt);
    x003_window_close_se(we);
    x003_window_close_se(ws);
    if (VIEW_FACE != -1) x003_window_close_se(wf);
    x003_window_close_se(wi);
    s1st_frame_wait(2);
    if (VIEW_FACE != -1) {
        s1st_load_wait();
        s1st_text_free(FACE_REC[1]);
    }
    for (i = 0; i <= 3; i++) {
        if (SHOWN_IT == 1) s1st_text_free(*(s32 *)(SPR_ITEM + 28 * i + 4));
        if (SHOWN_MG == 1) s1st_text_free(*(s32 *)(SPR_MG + 28 * i + 4));
        if (i <= 1 && SHOWN_EQ == 1) s1st_text_free(*(s32 *)(SPR_EQ + 28 * i + 4));
        for (k = 0; k <= 3; k++)
            if (SHOWN_ML == 1) s1st_text_free(*(s32 *)(SPR_ML + 112 * i + 28 * k + 4));
    }
    if (SHOWN_IT == 1) SHOWN_IT = 0;
    if (SHOWN_MG == 1) SHOWN_MG = 0;
    if (SHOWN_EQ == 1) SHOWN_EQ = 0;
    if (SHOWN_ML == 1) SHOWN_ML = 0;
    if (SHOWN_ST == 1) SHOWN_ST = 0;
    s1st_frame_wait(2);
    if (r == -1) return -1;
    return r == -2;
}

/* export 3: a unit's summary (export 2), then for a character of the force its status pages (export 1) until those
 * return -2; a cancel in the summary, or another unit, ends it. Returns 0. OPT_ENEMY_STATUS (options.h): a monster or a unit of
 * another side gets the pages too (ES_FLAG 1, 2 with no portrait, set around the call), unless Hidden Stats removes them */
ORIG(0x06088C4C) s32 x017_unit_pages(s32 unit)
{
    u8 *r;
#if OPT_ENEMY_STATUS
    s32 i;
#endif
    for (;;) {
        if (x017_unit_view(unit) == -1) return 0;
        r = x002_record(unit);
#if OPT_ENEMY_STATUS
        if ((unit > 59 || r[0x97]) && ES_PAGES_OFF) return 0;
        ES_FLAG = ES_ENEMY(unit) ? x017_npc_face(unit) == -1 ? 2 : 1 : 0;
        i = x017_status_page(unit);
        ES_FLAG = 0;
        if (i == -2) return 0;
#else
        if (unit > 59 || r[0x97]) return 0;
        if (x017_status_page(unit) == -2) return 0;
#endif
    }
}

/* export 2's stats window (mode 0 only): the name (colour 5 with a status), then for a monster "BOSS" after it (X012
 * export 57), for a character the class (0x19F + class) and "L" with the level; "HP", "MP" (current / max, "???" above
 * 599), messages 0xA0 / 0xA1 (+0x88, +0x95) and 0x81, 0x82, 0x9F, 0xA2 (+0x85, +0x86, +0x87, +0x89). Returns 0 */
ORIG(0x060894E8) s32 x017_unit_stats(u32 win, s32 unit, s32 mode)
{
    s8 st[4];
    u8 *r;
    s32 w, c;
    x003_style_reset();
    r = x002_record(unit);
    if (mode) return 0;
    x003_export6(win);
    x003_style_reset();
    if (VIEW_OTHER == 1) {
        if (x017_status_list(unit, st, 1) == 1) x003_colour(5);
        x017_name_arg(unit, 0);
        w = x003_msg_width(0x137);
        x017_name_arg(unit, 0);
        x003_text_at(0x137, win, 10, 0);
        x003_style_reset();
        if ((s16)x012_is_boss((s16)unit)) x003_string(S_BOSS, win, w + 20, 0);
    } else {
        if (x017_status_list(unit, st, 1) == 1) x003_colour(5);
        x017_name_arg(unit, 0);
        x003_text_at(0x137, win, 10, 0);
        x003_style_reset();
        x017_name_arg(unit, 0);
        w = x003_msg_width(0x137);
        c = CLS_NAME(r) + 0x19F;
        x003_text_at(c, win, w + 20, 0);
        w += x003_msg_width(c);
        x003_string(S_L, win, w + 30, 0);
        x003_number(r[0x13], 2, win, r[0x13] > 9 ? w + 37 : w + 27, 0);
    }
    x003_string(S_HP, win, 15, 17);
    x003_string(S_MP, win, 15, 30);
    x003_text_at(0xA0, win, 15, 43);
    x003_text_at(0xA1, win, 15, 56);
    x003_string(S_SLASH, win, 81, 17);
    x003_string(S_SLASH, win, 81, 30);
    x003_text_at(0x81, win, 0x8C, 18);
    x003_text_at(0x82, win, 0x8C, 30);
    x003_text_at(0x9F, win, 0x8C, 43);
    x003_text_at(0xA2, win, 0x8C, 56);
    x003_number_style(8);
#if OPT_HIDDEN_HP
    if (HPD_ENEMY(r)) {                     /* Hidden HP: an enemy's four numbers as ??? */
        x003_string(S_QQQ, win, 56, 18);
        x003_string(S_QQQ, win, 56, 30);
        x003_string(S_QQQ, win, 89, 18);
        x003_string(S_QQQ, win, 89, 30);
    } else {
#endif
    if (*(s16 *)(r + 0x82) > HPD_MAX)
        x003_string(S_QQQ, win, 56, 18);
    else
        x003_number(*(s16 *)(r + 0x82), 3, win, 48, 18);
    x003_number(r[0x84], 3, win, 48, 30);
    if (*(s16 *)(r + 16) > HPD_MAX)
        x003_string(S_QQQ, win, 89 + HPD_SUM_DX, 18);
    else
        x003_number(*(s16 *)(r + 16), 3, win, 81 + HPD_SUM_DX, 18);
    x003_number(r[18], 3, win, 81 + HPD_SUM_DX, 30);
#if OPT_HIDDEN_HP
    }
#endif
    x003_number(r[0x88], 3, win, 81, 43);
    x003_number(r[0x95], 6, win, 57, 56);
    x003_number(r[0x85], 2, win, 0xB4, 18);
    x003_number(r[0x86], 2, win, 0xB4, 30);
    x003_number(r[0x87], 2, win, 0xB4, 43);
    x003_number(r[0x89], 2, win, 0xB4, 56);
    return 0;
}

/* the list's rows moved by one row (dir 0: up, after its first row is cleared; 1: down, after its last). Returns 0 */
ORIG(0x06089804) s32 x017_list_scroll(u32 win, s32 dir)
{
    if (dir == 0) {
        x003_export8(win, 0, 12, 0x12C, 24);
        x003_export9(win, 0, 24, 0x12C, 74, 0, -14);
    } else if (dir == 1) {
        x003_export8(win, 0, 58, 0x12C, 74);
        x003_export9(win, 0, 12, 0x12C, 56, 0, 14);
    }
    return 0;
}

/* a unit's spells (the ones whose spell row +3 is 0, packed to the front) with their level marks (export 5): flag 0
 * in its own window (heading 0x9A; icons at (11, 25 + 24 k), marks at (27, 32 + 24 k)), 1 on the page ((110, 32 +
 * 24 k), marks (0x80, 39 + 24 k)), each with its name (0x4D2 + spell). Mode 1 shows, 4 lays out again. Returns 0 */
__attribute__((optimize("no-tree-loop-distribute-patterns")))
ORIG(0x06089884) s32 x017_spells_view(u32 win, s32 unit, s32 mode, s32 flag)
{
    spell_t ids[4];
    u8 lvs[4];
    s32 k, n, id, x = 0, y = 0, mx = 0, my = 0;
    if (!flag) x003_export6(win);
    x003_style_reset();
    if (!flag) {
        x003_text_at(0x9A, win, 0, -3);
        mx = 27;
        my = 32;
        x = 11;
        y = 25;
    }
    if (flag == 1) {
        x = 110;
        y = 32;
        mx = 0x80;
        my = 39;
    }
    for (k = 0; k <= 3; k++) {
        ids[k] = 0;
        lvs[k] = 0;
    }
#if OPT_SPELL_SLOTS
    for (k = n = 0; k < SS_SLOTS && n < SS_SHOWN; k++) {  /* the first four filled of the eight (phase 2: all eight) */
        id = SS_ID(unit, x002_record(unit), k);
        if (id && !x002_spell_row((s16)id)[3]) {
            ids[n] = id;
            lvs[n] = SS_LV(unit, x002_record(unit), k);
            n++;
        }
    }
#else
    for (k = n = 0; k <= 3; k++) {
        id = SPELL_UGETI(x002_record(unit), 36 + 2 * k);
        if (id && !x002_spell_row((s16)id)[3]) {
            ids[n] = id;
            lvs[n] = x002_record(unit)[37 + 2 * k];
            n++;
        }
    }
#endif
    for (k = 0; k <= 3; k++) {
        if (ids[k]) {
            x017_icon(win, (s32 *)(SPR_MG + 28 * k), ids[k], x, y + 24 * k, (s8)mode, 0);
            x017_marks(win, (s32 *)(SPR_ML + 112 * k), lvs[k], mx, my + 24 * k, mode != 1);
            x003_text_at(SPELL_MENU_NAME_MSG(ids[k]), win, x + 8, y + 24 * k - 12);
        } else {
            x017_icon(win, (s32 *)(SPR_MG + 28 * k), 0, x, y + 24 * k, mode == 1 ? 6 : 7, 0);
            x017_marks(win, (s32 *)(SPR_ML + 112 * k), 0, mx, my + 24 * k, mode != 1);
        }
    }
    return 0;
}

/* a unit's worn items (record +0x2C, two, packed to the front): flag 0 in its own window (heading 0x58; icons at (10,
 * 24 + 24 k)), 1 on the page ((110, 32 + 24 k)), each with its name (0x51C + item & 0x1FF); the icons' marks with a
 * nonzero flag. Mode 0 shows, 3 lays out again (an empty place at 23 k). Returns 0 */
ORIG(0x06089A94) s32 x017_worn_view(u32 win, s32 unit, s32 mode, s32 flag)
{
    s16 it[2];
    s32 k, n, x = 0, y = 0, on = flag != 0;
    if (!flag) x003_export6(win);
    x003_style_reset();
    if (!flag) {
        x003_text_at(0x58, win, 0, -3);
        x = 10;
        y = 24;
    }
    if (flag == 1) {
        x = 110;
        y = 32;
    }
    it[0] = 0;
    it[1] = 0;
    for (k = n = 0; k <= 1; k++)
        if (*(s16 *)(x002_record(unit) + 44 + 2 * k)) {
            it[n] = *(s16 *)(x002_record(unit) + 44 + 2 * k);
            n++;
        }
    for (k = 0; k <= 1; k++) {
        if (it[k]) {
            x017_icon(win, (s32 *)(SPR_EQ + 28 * k), it[k], x, y + 24 * k, (s8)mode, on);
            x003_text_at(BANK_ITEM_NAME_MSG + (it[k] & ITEM_ID_MASK), win, x + 6, y + 23 * k - 9);
        } else
            x017_icon(win, (s32 *)(SPR_EQ + 28 * k), 0, x, y + 23 * k, mode == 0 ? 6 : 7, on);
    }
    return 0;
}

/* a unit's statuses (three icons at most, none at HP 0; SPR_ST's row): kind 0 in a list row (at (0xEC + 24 k, 25 + 14
 * row)), 2 the same on page 1 ((120 + 20 k, ..)), with message 0xD1 at HP 0 or 0xD5 without statuses at (0xE0 / 108,
 * 13 + 14 row); kind 1 a column at (0x82, 44 + 14 k) with the names (0xC2 + icon, +1 from 8 on, +2 above). Mode
 * passes to the icons. Returns 0 */
ORIG(0x06089D64) s32 x017_status_view(u32 win, s32 unit, s32 row, s32 mode, s32 kind)
{
    s8 st[4];
    s32 k, v;
    st[0] = 0;
    st[1] = 0;
    st[2] = 0;
    x017_status_list(unit, st, 0);
    x003_style_reset();
    if (*(s16 *)(x002_record(unit) + 0x82) <= 0 && !kind)
        x003_text_at(0xD1, win, 0xE0, 14 * row + 13);
    else if (!st[0] && !kind)
        x003_text_at(0xD5, win, 0xE0, 14 * row + 13);
    if (*(s16 *)(x002_record(unit) + 0x82) <= 0 && kind == 2)
        x003_text_at(0xD1, win, 108, 14 * row + 13);
    else if (!st[0] && kind == 2)
        x003_text_at(0xD5, win, 108, 14 * row + 13);
    for (k = 0; k <= 2; k++) {
        if (kind == 1) {
            if (*(s16 *)(x002_record(unit) + 0x82) <= 0) st[0] = st[1] = st[2] = 0;
            x017_icon(win, (s32 *)(SPR_ST + 84 * row + 28 * k), st[k], 0x82, 14 * k + 44, (s8)mode, 0);
            v = st[k];
            if (v == 8)
                v++;
            else if (v > 8)
                v += 2;
            if (st[k]) x003_text_at(0xC2 + v, win, 0x8C, 13 * k + 34);
        } else if (kind == 0) {
            if (*(s16 *)(x002_record(unit) + 0x82) <= 0) st[0] = st[1] = st[2] = 0;
            x017_icon(win, (s32 *)(SPR_ST + 84 * row + 28 * k), st[k], 24 * k + 0xEC, 14 * row + 25, (s8)mode, 0);
        } else if (kind == 2) {
            if (*(s16 *)(x002_record(unit) + 0x82) <= 0) st[0] = st[1] = st[2] = 0;
            x017_icon(win, (s32 *)(SPR_ST + 84 * row + 28 * k), st[k], 20 * k + 120, 14 * row + 25, (s8)mode, 0);
        }
    }
    return 0;
}

/* a unit's items (record +0x30, four): flag 0 in its own window (heading 0x40; a row of icons at (20 + 28 k, 24)), 1
 * on the page (a column at (108, 80 + 23 k), each with its name, 0x51C + item & 0x1FF). Mode 0 shows, 3 lays out
 * again. Returns 0 */
ORIG(0x06089FDC) s32 x017_items_view(u32 win, s32 unit, s32 mode, s32 flag)
{
    s32 k, it, x = 0, y = 0;
    if (!flag) {
        x = 20;
        x003_export6(win);
        y = 12;
        x003_style_reset();
        x003_text_at(0x40, win, 0, -3);
    }
    if (flag == 1) {
        x = 108;
        y = 80;
    }
    for (k = 0; k <= 3; k++) {
        it = *(s16 *)(x002_record(unit) + 48 + 2 * k);
        if (it) {
            if (!flag) x017_icon(win, (s32 *)(SPR_ITEM + 28 * k), it, x + 28 * k, y + 12, (s8)mode, 0);
            if (flag == 1) {
                x017_icon(win, (s32 *)(SPR_ITEM + 28 * k), it, x, y + 23 * k, (s8)mode, 0);
                x003_text_at(BANK_ITEM_NAME_MSG + (it & ITEM_ID_MASK), win, x + 8, y + 23 * k - 9);
            }
        } else {
            if (!flag) x017_icon(win, (s32 *)(SPR_ITEM + 28 * k), 0, x + 28 * k, y + 12, mode == 0 ? 6 : 7, 0);
            if (flag == 1) x017_icon(win, (s32 *)(SPR_ITEM + 28 * k), 0, x, y + 23 * k, (s8)mode, 0);
        }
    }
    return 0;
}

/* the member list's pad: cancel -1, confirm -2 (sound 0x201); up / down (sound 0x200) move the cursor (4) or scroll at
 * the window's edge (3 up, 2 down); right / left turn the list's page (1); else 0 */
ORIG(0x0608A62C) s32 x017_list_input(void)
{
    s1st_11560();
    if ((u16)(PAD_PRESSED & *(s16 *)(GS + 0x106))) {
        s1st_sound(0x201);
        return -1;
    }
    if ((u16)(PAD_PRESSED & *(s16 *)(GS + 0x104))) {
        s1st_sound(0x201);
        return -2;
    }
    if (PAD_REPEAT & 0x1000) {
        s1st_sound(0x200);
        if (CUR_ROW) {
            CUR_ROW--;
            CUR_SEL--;
            x003_export33(CUR_REC, 0, CUR_ROW * 14 + 15, 6);
            return 4;
        }
        if (CUR_SCROLL > 0) {
            CUR_SCROLL--;
            CUR_SEL--;
            return 3;
        }
    }
    if (PAD_REPEAT & 0x2000) {
        s1st_sound(0x200);
        if (CUR_ROW == 3 || CUR_ROW == COUNT - 1) {
            if (CUR_SEL < COUNT - 1) {
                CUR_SCROLL++;
                CUR_SEL++;
                return 2;
            }
        } else {
            CUR_ROW++;
            CUR_SEL++;
            x003_export33(CUR_REC, 0, CUR_ROW * 14 + 15, 6);
            return 4;
        }
    }
    if (PAD_REPEAT & 0x8000) {
        s1st_sound(0x200);
        CUR_PAGE++;
        if (CUR_PAGE > 2) CUR_PAGE = 0;
        return 1;
    }
    if (PAD_REPEAT & 0x4000) {
        s1st_sound(0x200);
        CUR_PAGE--;
        if (CUR_PAGE < 0) CUR_PAGE = 2;
        return 1;
    }
    return 0;
}

/* a page's pad: cancel -1, confirm -2 (sound 0x201), else 0 */
ORIG(0x0608A7C8) s32 x017_confirm_input(void)
{
    s1st_11560();
    if ((u16)(PAD_PRESSED & *(s16 *)(GS + 0x106))) {
        s1st_sound(0x201);
        return -1;
    }
    if ((u16)(PAD_PRESSED & *(s16 *)(GS + 0x104))) {
        s1st_sound(0x201);
        return -2;
    }
    return 0;
}

/* the list's arrows: up while members are scrolled off the top, down while more follow below. Returns 0 */
ORIG(0x0608A824) s32 x017_list_arrows(u32 win)
{
    if (CUR_SCROLL > 0 && !ARROW_UP_ON) {
        ARROW_UP_ON = 1;
        ARROW_UP = x003_export32(win, 1, 0xC000, 0, 0);
        x003_export33(ARROW_UP, -150, -12, 1);
    } else if (CUR_SCROLL <= 0 && ARROW_UP_ON == 1) {
        ARROW_UP_ON = 0;
        x003_export34(ARROW_UP);
    }
    if (CUR_SCROLL + 3 < COUNT - 1 && !ARROW_DN_ON) {
        ARROW_DN_ON = 1;
        ARROW_DN = x003_export32(win, 1, 0x4000, 0, 0);
        x003_export33(ARROW_DN, -150, 28, 6);
    } else if (CUR_SCROLL + 3 >= COUNT - 1 && ARROW_DN_ON == 1) {
        ARROW_DN_ON = 0;
        x003_export34(ARROW_DN);
    }
    return 0;
}

/* ---- the status pages ------------------------------------------------------------------------------------------ */

/* export 1: a member's status pages (PAGE_MODE: 0 statuses and stats, 1 spells, 2 class and items, 3 friendship;
 * left / right turn the page, buttons 8 / 0x80 show the member before / after (page_turn), up / down move the page's
 * cursor, with its description in the bottom window). Returns 1 confirmed, -1 cancelled or a window not made (those
 * made are left open), 0 otherwise */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-tree-loop-distribute-patterns")))
ORIG(0x0608AA88) s32 x017_status_page(s32 unit)
{
    u32 wf, wa, wb, wp, wt, wd, wff = 0, wfn = 0;
    s32 i, k, r, m, n = 0, open_a, open_b, open_f = 0;
#if OPT_ENEMY_STATUS
    u8 fl = ES_FLAG;                            /* 1 an enemy, 2 an enemy with no portrait (x017_unit_pages) */
#endif
#if OPT_SKILL_TREE
    SK_TAB_RESET();
#endif
    SHOWN_ST = 0;
    SHOWN_MG = 0;
    SHOWN_IT = 0;
    SHOWN_EQ = 0;
    COUNT = 0;
    ARROW3_UP = 0;
    ARROW3_DN = 0;
    x017_face_clear();
    if (x002_flag(0x22E) == 1)
        m = 0;
    else if (x002_flag(0x103) == 1)
        m = 3;
    else
        m = TOWN_MODE;
    COUNT = x002_members(m, LIST);
    for (i = 0; i <= 4; i++) {
        PART_SEL[i] = 0;
        PART_TWO[i] = 0;
    }
    PAGE_MODE = 0;
    FR_TOP = 0;
    FRIEND = 0;
    if (COUNT > 1 && !IDX && COUNT > 0) {
        FRIEND = 1;
        FR_TOP = 1;
    }
    FR_TOP0 = FR_TOP;
    for (i = 0; i <= 2; i++) PAGE_ST[i] = 0;
    x017_status_list(unit, PAGE_ST, 0);
#if OPT_ENEMY_STATUS
    if (fl != 2 && !(wf = x003_export2(40, 54, 64, 64, 2))) return -1;
#else
    if (!(wf = x003_export2(40, 54, 64, 64, 2))) return -1;
#endif
    if (!(wa = x003_export2(40, 122, 64, 46, 0))) return -1;
    if (!(wb = x003_export2(40, 0xAE, 64, 32, 0))) return -1;
    if (!(wp = x003_export2(0xC5, 106, 0xE0, 0xA8, 0))) return -1;
    if (!(wt = x003_export2(0xC5, 27, 0xE0, 10, 0))) return -1;
    if (!(wd = x003_export2(0x9E, 0xD2, 0x12C, 14, 0))) return -1;
    open_b = 1;
#if OPT_ENEMY_STATUS
    if (fl != 2)
#endif
    *(s16 *)(wf + 22) = 1;
    *(s16 *)(wa + 22) = 2;
    *(s16 *)(wb + 22) = 3;
    *(s16 *)(wp + 22) = 4;
    *(s16 *)(wt + 22) = 5;
    *(s16 *)(wd + 22) = 6;
    x017_counts(unit);
    PCUR = 0;
    open_a = 1;
    if (*(s16 *)(x002_record(unit) + 0x82) > 0) x017_page_cursor(wp, 24, 24, 120, 20, 0);
    x017_page_desc(wd, unit, 0);
    x017_page_part(wp, unit, 0);
    x017_page_part(wp, unit, 1);
    x017_page_part(wa, unit, 2);
    x017_page_part(wb, unit, 3);
#if OPT_ENEMY_STATUS
    if (fl == 2) {
    } else if (fl || COUNT > 1)
#else
    if (COUNT > 1)
#endif
        x017_face_draw(wf, FACE_REC, x017_npc_face(unit), 32, 32, 0);
    else if (COUNT == 1)
        x017_face_draw(wf, FACE_REC, x017_npc_face(LIST[0]), 32, 32, 0);
    r = 1;
    for (;;) {
        if (r == 1 || r == 3) {
#if OPT_SKILL_TREE
            if (PAGE_MODE != 4 && SK_TAB_SHOWN()) SK_TAB(wp, unit, 1, 0);      /* leaving the SKILL tab: its sprites freed */
#endif
            x017_page_part(wt, unit, 4);
            switch (PAGE_MODE) {
            case 0:
                if (open_f == 1) {
                    x003_window_close_se(wff);
                    x003_window_close_se(wfn);
                    s1st_frame_wait(1);
                    s1st_text_free(FACE2_REC[1]);
                    open_f = 0;
                }
                if (!open_a) {
                    if (!(wa = x003_export2(40, 122, 64, 46, 0))) return -1;
                    *(s16 *)(wa + 22) = 2;
                    open_a = 1;
                }
                if (!open_b) {
                    if (!(wb = x003_export2(40, 0xAE, 64, 32, 0))) return -1;
                    *(s16 *)(wb + 22) = 3;
                    open_b = 1;
                }
                x017_page_part(wp, unit, 1);
                x017_page_part(wa, unit, 2);
                x017_page_part(wb, unit, 3);
                if (!SHOWN_ST) {
                    x017_status_view(wp, unit, 0, 2, 1);
                    if (*(s16 *)(x002_record(unit) + 0x82) > 0)
                        x017_page_icons(wp, PAGE_ST[PART_SEL[PAGE_MODE]], 0);
                    else
                        x017_page_icons(wp, 11, 0);
                    SHOWN_ST = 1;
                }
                if (*(s16 *)(x002_record(unit) + 0x82) > 0) {
                    x017_page_cursor(wp, 14, 14, 120, 32, 0);
                    x017_page_desc(wd, unit, 0);
                } else {
                    if (PCUR) x003_export34(PCUR);
                    PCUR = 0;
                    x003_export6(wd);
                }
                break;
            case 1:
                x017_page_desc(wd, unit, 1);
                if (open_a == 1) x003_window_close_se(wa);
                if (open_b == 1) x003_window_close_se(wb);
                if (open_a == 1 || open_b == 1) s1st_frame_wait(2);
                open_b = 0;
                x017_page_magic(wp, unit, 0);
                x017_page_magic(wp, unit, 1);
                x017_page_magic(wp, unit, 2);
                open_a = 0;
                if (!SHOWN_MG) {
                    x017_spells_view(wp, unit, 1, 1);
                    SHOWN_MG = 1;
                    SHOWN_ML = 1;
                }
                x017_page_cursor(wp, 24, 24, 100, 18, 1);
                break;
            case 2:
                x017_page_desc(wd, unit, 2);
                if (open_f == 1) {
                    x003_window_close_se(wff);
                    x003_window_close_se(wfn);
                    s1st_frame_wait(1);
                    s1st_text_free(FACE2_REC[1]);
                    open_f = 0;
                }
                x017_page_class(wp, unit, 0);
                if (!SHOWN_EQ) {
                    x017_worn_view(wp, unit, 0, 1);
                    SHOWN_EQ = 1;
                }
                if (!SHOWN_IT) {
                    x017_items_view(wp, unit, 0, 1);
                    SHOWN_IT = 1;
                }
                x017_page_cursor(wp, 24, 24, 100, 18, 2);
                break;
            case 3:
                x017_page_desc(wd, unit, 3);
                if (!open_f) {
                    wff = x003_export2(40, 0x9E, 64, 64, COUNT == 1 ? 0 : 2);
                    wfn = x003_export2(40, 106, 64, 14, 0);
                    s1st_frame_wait(1);
                    if (COUNT > 1) x017_face_draw(wff, FACE2_REC, x017_npc_face(LIST[FRIEND]), 32, 32, 0);
                    *(s16 *)(wff + 22) = 3;
                    *(s16 *)(wfn + 22) = 2;
                    open_f = 1;
                }
                if (r == 3) x017_face_draw(wff, FACE2_REC, x017_npc_face(LIST[FRIEND]), 32, 32, 1);
                if (open_a == 1) x003_window_close_se(wa);
                if (open_b == 1) x003_window_close_se(wb);
                if (open_a == 1 || open_b == 1) s1st_frame_wait(2);
                open_a = 0;
                open_b = 0;
                x017_page_friends(wp, unit, 0);
                x017_page_friends(wp, unit, 2);
                x017_page_friends(wfn, unit, 3);
                x017_page_friends(wd, unit, 4);
                x017_page_cursor(wp, 72, 12, 0x87, 33, 4);
                break;
#if OPT_SKILL_TREE
            case 4:
                x017_page_desc(wd, unit, 4);            /* (clears the description) */
                if (open_f == 1) {
                    x003_window_close_se(wff);
                    x003_window_close_se(wfn);
                    s1st_frame_wait(1);
                    s1st_text_free(FACE2_REC[1]);
                    open_f = 0;
                }
                if (open_a == 1) x003_window_close_se(wa);
                if (open_b == 1) x003_window_close_se(wb);
                if (open_a == 1 || open_b == 1) s1st_frame_wait(2);
                open_a = 0;
                open_b = 0;
                if (PCUR) x003_export34(PCUR);
                PCUR = 0;
                x017_page_clear(wp, 0);
                x017_page_head(wp, unit);
                SK_TAB(wp, unit, 0, CLS_NAME(x002_record(unit)) + 0x19F);
                break;
#endif
            }
            r = 0;
        }
        if ((u8)PAGE_MODE <= 1) n = PAGE_N[PAGE_MODE];
        if (PAGE_MODE == 2) n = PAGE_N[2] + PAGE_N[3];
        if (PAGE_MODE == 3) n = PAGE_N[4];
        if (r == 2 && n > 0) switch (PAGE_MODE) {
            case 0:
                if (*(s16 *)(x002_record(unit) + 0x82) > 0) {
                    x017_page_cursor(wp, 14, 14, 120, 34, 0);
                    x017_page_desc(wd, unit, 0);
                } else {
                    if (PCUR) x003_export34(PCUR);
                    PCUR = 0;
                }
                if (SHOWN_ST == 1) {
                    x003_export8(wp, 120, 90, 0xE6, 0xB4);
                    for (k = 0; k <= 3; k++) {
                        if (k <= 2) s1st_text_free(*(s32 *)(SPR_P + 28 * k + 4));
                        s1st_text_free(*(s32 *)(SPR_ML + 28 * k + 4));
                    }
                    if (*(s16 *)(x002_record(unit) + 0x82) > 0)
                        x017_page_icons(wp, PAGE_ST[PART_SEL[PAGE_MODE]], 0);
                    else
                        x017_page_icons(wp, 11, 0);
                }
                break;
            case 1:
                x017_page_magic(wp, unit, 2);
                x017_page_cursor(wp, 24, 24, 100, 18, 1);
                x017_page_desc(wd, unit, 1);
                break;
            case 2:
                x017_page_cursor(wp, 24, 24, 100, 18, 2);
                x017_page_desc(wd, unit, 2);
                break;
            case 3:
                x017_page_cursor(wp, 72, 12, 0x87, 33, 4);
                x017_page_desc(wd, unit, 3);
                if (COUNT > 1) {
                    x017_page_friends(wp, unit, 1);
                    x017_page_friends(wp, unit, 2);
                    x017_page_friends(wfn, unit, 3);
                    x017_page_friends(wd, unit, 4);
                    x017_face_draw(wff, FACE2_REC, x017_npc_face(LIST[FRIEND]), 32, 32, 1);
                }
                break;
            }
        s1st_frame_wait(1);
        r = x017_page_input();
        if (r <= -1) break;
        if ((u32)(r - 3) <= 1) {
            s1st_load_wait();
            unit = x017_page_turn(wf, (s8)(r - 2));
            s1st_load_wait();
            r = 3;
        }
    }
    if (PCUR) x003_export34(PCUR);
#if OPT_SKILL_TREE
    if (SK_TAB_SHOWN()) SK_TAB(wp, unit, 1, 0);
#endif
    x003_window_close_se(wp);
    if (open_a == 1) x003_window_close_se(wa);
    if (open_b == 1) x003_window_close_se(wb);
    x003_window_close_se(wd);
    x003_window_close_se(wt);
#if OPT_ENEMY_STATUS
    if (fl != 2) {
#endif
    x003_window_close_se(wf);
    s1st_load_wait();
    s1st_text_free(FACE_REC[1]);
#if OPT_ENEMY_STATUS
    }
#endif
    if (open_f == 1) {
        x003_window_close_se(wff);
        x003_window_close_se(wfn);
        s1st_text_free(FACE2_REC[1]);
    }
    x017_page_free();
    s1st_frame_wait(2);
    if (r == -1) return -1;
    return r == -2;
}

/* the stats' labels and values (page part 1, the friendship page) */
#define STAT_LABELS(win)                                                                                              \
    do {                                                                                                              \
        x003_string(S_HP2, win, 4, 59);                                                                               \
        x003_string(S_MP2, win, 4, 72);                                                                               \
        x003_text_at(0x9D, win, 4, 85);                                                                               \
        x003_text_at(0x9E, win, 4, 98);                                                                               \
        x003_text_at(0x9F, win, 4, 111);                                                                              \
        x003_text_at(0xA2, win, 4, 124);                                                                              \
        x003_text_at(0xA0, win, 4, 0x89);                                                                             \
        x003_text_at(0xA1, win, 4, 0x96);                                                                             \
        x003_string(S_SLASH2, win, 60, 59);                                                                           \
        x003_string(S_SLASH2, win, 60, 72);                                                                           \
    } while (0)
#if OPT_ENEMY_STATUS
#define STAT_HPMP(win, r)                                                                                             \
    do {                                                                                                              \
        if (HPD_ENEMY(r)) {                                                                                           \
            x003_string(S_QQQ, win, 36, 59);                                                                          \
            x003_string(S_QQQ, win, 68, 59);                                                                          \
            x003_string(S_QQQ, win, 36, 72);                                                                          \
            x003_string(S_QQQ, win, 68, 72);                                                                          \
        } else {                                                                                                      \
            x003_number(*(s16 *)((r) + 0x82), HPD_PAGE_DIG, win, HPD_PAGE_CX, 59);                                                        \
            x003_number(*(s16 *)((r) + 16), HPD_PAGE_DIG, win, 68, 59);                                                          \
            x003_number((r)[0x84], 2, win, 36, 72);                                                                   \
            x003_number((r)[18], 2, win, 68, 72);                                                                     \
        }                                                                                                             \
    } while (0)
#else
#define STAT_HPMP(win, r)                                                                                             \
    do {                                                                                                              \
        x003_number(*(s16 *)((r) + 0x82), HPD_PAGE_DIG, win, HPD_PAGE_CX, 59);                                                            \
        x003_number(*(s16 *)((r) + 16), HPD_PAGE_DIG, win, 68, 59);                                                              \
        x003_number((r)[0x84], 2, win, 36, 72);                                                                       \
        x003_number((r)[18], 2, win, 68, 72);                                                                         \
    } while (0)
#endif
#define STAT_VALUES(win, r)                                                                                           \
    do {                                                                                                              \
        STAT_HPMP(win, r);                                                                                            \
        x003_number((r)[0x85], 2, win, 68, 85);                                                                       \
        x003_number((r)[0x86], 2, win, 68, 98);                                                                       \
        x003_number((r)[0x87], 2, win, 68, 111);                                                                      \
        x003_number((r)[0x89], 2, win, 68, 124);                                                                      \
        x003_number((r)[0x88], 2, win, 68, 0x89);                                                                     \
        x003_number((r)[0x95], 2, win, 68, 0x96);                                                                     \
    } while (0)

/* a part of the status page: 0 the head (name in colour 3 at HP 0, 5 with a status; class; level), 1 the stats (with
 * message 0xA7 for a living unit with a status), 2 the support types (0xA4, 0x176 + type), 3 +0x7A and +0x79 (0xA5,
 * 0xA6), 4 the tabs (0x99..0x9C, the page shown in the default colour, the others in 5). Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x0608B570) s32 x017_page_part(u32 win, s32 unit, u32 part)
{
    s32 sp[4], k, y, x = 0, w = 0;
    s8 st[4];
    u8 *r = x002_record(unit);
    switch (part) {
    case 0:
        x003_export6(win);
        x003_style_reset();
        if (*(s16 *)(x002_record(unit) + 0x82) <= 0)
            x003_colour(3);
        else if (x017_status_list(unit, st, 1) == 1)
            x003_colour(5);
        x017_name_arg(unit, 0);
        x003_text_at(0x137, win, 4, 20);
        x003_style_reset();
#if OPT_ENEMY_STATUS
        if (!ES_MON(unit))
#endif
        x003_text_at(CLS_NAME(x002_record(unit)) + 0x19F, win, 4, 33);
        x003_string(S_LV, win, 4, 46);
        x003_number_style(8);
        x003_number(r[0x13], 2, win, 46, 46);
        break;
    case 1:
        x017_page_clear(win, 0);
        x017_page_head(win, unit);
        x003_style_reset();
        STAT_LABELS(win);
        x003_text_at(0xA3, win, 118, 20);
        if (x017_status_list(unit, st, 1) && *(s16 *)(x002_record(unit) + 0x82) > 0) x003_text_at(0xA7, win, 118, 74);
        x003_number_style(8);
        STAT_VALUES(win, r);
        break;
    case 2:
        x003_export6(win);
        x003_style_reset();
        x003_text_at(0xA4, win, 2, -2);
#if OPT_ENEMY_STATUS
        sp[0] = sp[1] = 0;                      /* (X013 export 7 leaves it alone for a monster: no support types) */
#endif
        x013_support_types(unit, sp);
        for (k = 0, y = 14; k <= 1; k++)
            if (sp[k]) {
                x003_text_at(sp[k] + 0x176, win, 2, y);
                y += 13;
            }
        break;
    case 3:
        x003_export6(win);
        x003_style_reset();
        x003_text_at(0xA5, win, 2, 0);
        x003_text_at(0xA6, win, 2, 14);
        x003_number_style(8);
        x003_number((u16) * (s16 *)(x002_record(unit) + 0x7A), 3, win, 28, 0);
        x003_number(x002_record(unit)[0x79], 3, win, 28, 14);
        break;
    case 4:
        x003_export8(win, 0, 0, 0x12C, 12);
        x003_style_reset();
        y = ES_LAST;
#if OPT_SKILL_TREE
        if (y == 4) {                           /* five tabs: the cartridge block draws the bar's words (FRIEND, SKILL; gaps of 9) */
            SK_TAB(win, PAGE_MODE, 4, SK_TAB_BAR_ARG);
            break;
        }
#endif
        for (k = 0; k <= y; k++) {
            x003_colour(5);
            x += TRV(X017_TAB_ADV) + w;    /* the translation's: x += 13 + w, at (x - 11, -3) */
            if (PAGE_MODE == k) x003_style_reset();
            x003_text_at(0x99 + k, win, x + TRV(X017_TAB_XOFS), TRV(X017_TAB_Y));
            w = x003_msg_width(0x99 + k);
        }
        break;
    }
    return 0;
}

#if OPT_RESISTANCE_ICONS
/* OPT_RESISTANCE_ICONS (options.h): the resistances as a row of icons (text_icons.h codes, the bank's icon block) and
 * their values below, eight columns of 27 from x 4: Fire, Ice, Spark, Wind (+0x8E-+0x91), Earth (+0x8D: its icon when the bank has
 * one, else "Erth"), Light, Dark (+0x92, +0x93), the eighth free; the icon and its value centred in the column. A
 * HELPER in x017_status_page's dead tail (its C ends at 0x0608B40C; page_magic's slot has no room for it) */
#if OPT_ENEMY_STATUS || OPT_POISON_ELEMENT
HELPER(0x06089340)                              /* x017_list_draw's dead tail: x017_status_page's own now holds its growth;
                                                   (POISON_ELEMENT) 352 bytes with the eighth column, past the 304 at 0x0608B440 */
#else
HELPER(0x0608B440)
#endif
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
#if OPT_ENEMY_STATUS || OPT_POISON_ELEMENT
ORIG(0x06089340) void x017_ri_rows(u32 win, u8 *r)
#else
ORIG(0x0608B440) void x017_ri_rows(u32 win, u8 *r)
#endif
{
    s16 c[2];
    u32 s[2];
    s32 k, x, v, n;
#if OPT_POISON_ELEMENT
    /* OPT_POISON_ELEMENT (options.h): the eighth column is Poison, ICON_POISON over record +0x94 (0x92 + 7 - 5). An icon the
     * bank's block does not hold (ICON_HAS: past its count, or its row 0xFF, as the Earth icon without the owner's tile when the
     * Poison icon follows it) prints its word: "Erth", "Psn". Each arm the whole loop (balanced statements: the PC's switch rewrite
     * makes the #if a runtime choice; an arm ending inside the loop did not rewrite, 6 Dec 2026 pc_compile) */
    for (k = 0, x = 4; k < 8; k++, x += 27) {
        c[0] = k < 4 ? ICON_FIRE + k : k == 4 ? ICON_EARTH : k == 7 ? ICON_POISON : ICON_LIGHT + k - 5;
        c[1] = 0;
        if (!ICON_HAS(c[0])) {
            s[0] = k == 4 ? 0x45727468 : 0x50736E00;    /* "Erth" (the Bestiary's word), "Psn" */
            s[1] = 0;
            x003_string((u32)s, win, x + 1, 0x80);
        } else
            x003_print_codes(c, win, x + 5, 0x80);
        v = (s8)r[k < 4 ? 0x8E + k : k == 4 ? 0x8D : 0x92 + k - 5];
        n = (v < 0) + (v > 99 || v < -99 ? 3 : v > 9 || v < -9 ? 2 : 1);
        x003_number(v, 0, win, x + 13 - 4 * n, 0x90);
    }
#else
    for (k = 0, x = 4; k < 7; k++, x += 27) {
        c[0] = k < 4 ? ICON_FIRE + k : k == 4 ? ICON_EARTH : ICON_LIGHT + k - 5;
        c[1] = 0;
        if (c[0] - ICON_CODE0 >= ICON_BLOCK[4]) {
            s[0] = 0x45727468;              /* "Erth" (the Bestiary's word) */
            s[1] = 0;
            x003_string((u32)s, win, x + 1, 0x80);
        } else
            x003_print_codes(c, win, x + 5, 0x80);
        v = (s8)r[k < 4 ? 0x8E + k : k == 4 ? 0x8D : 0x92 + k - 5];
        n = (v < 0) + (v > 99 || v < -99 ? 3 : v > 9 || v < -9 ? 2 : 1);
        x003_number(v, 0, win, x + 13 - 4 * n, 0x90);       /* centred under the icon (the page's style: the font's
                                                               own widths, 8 a digit) */
    }
#endif
}
#define RI_ROWS(win, r)     x017_ri_rows(win, r)
#endif

/* the spells page: part 0 the resistances (0xA8, 0x9E; 0xA9 + k over +0x8E..+0x93, signed), 1 its headings (LV, MP,
 * 0xBA), 2 the chosen spell's levels: MP (row +6 + 4 k) and power (+7 + 4 k, plus the element modifier and weapon
 * table for rows with +7 set and +1 0 or 2): "-----" at 0 or less, "MAX" above 254. Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x0608B9CC) s32 x017_page_magic(u32 win, s32 unit, u32 part)
{
    spell_t ids[4];
    u8 lvs[4], *row;
    s32 k, n, lv, x, y, v, bonus = 0;
    u8 *r = x002_record(unit);
    switch (part) {
    case 0:
        x017_page_clear(win, 0);
        x017_page_head(win, unit);
        x003_style_reset();
#if OPT_RESISTANCE_ICONS
        if (ICON_BANK_HAS()) {
            RI_ROWS(win, r);
            break;
        }
#endif
        x003_text_at(0xA8, win, 4, 0x80);
        x003_text_at(0x9E, win, 4, 0x90);
        for (k = 0, x = 64; k <= 5; k++, x += 28) x003_text_at(0xA9 + k, win, x, 0x80);
        for (k = 1, x = 52; k <= 6; k++, x += 28) {
            x003_number_style(8);
            x003_number((s8)r[0x8D + k], 2, win, x, 0x90);
        }
        break;
    case 1:
        x003_style_reset();
        x003_string(S_LV, win, 4, 61);
        x003_string(S_MP2, win, 28, 61);
        x003_text_at(0xBA, win, 52, 61);
        break;
    case 2:
        x003_export8(win, 0, 75, 100, 0x82);
#if OPT_SPELL_SLOTS
        for (k = 0; k <= 3; k++) {
            ids[k] = 0;
            lvs[k] = 0;
        }
        for (k = n = 0; k < SS_SLOTS && n < SS_SHOWN; k++) {      /* as the magic page lists them */
            v = SS_ID(unit, r, k);
            if (v && !x002_spell_row((s16)v)[3]) {
                ids[n] = v;
                lvs[n] = SS_LV(unit, r, k);
                n++;
            }
        }
#else
        for (k = n = 0; k <= 3; k++) {
            ids[k] = 0;
            lvs[k] = 0;
            v = SPELL_UGETI(r, 36 + 2 * k);
            if (v && !x002_spell_row((s16)v)[3]) {
                ids[n] = v;
                lvs[n] = r[37 + 2 * k];
                n++;
            }
        }
#endif
        lv = lvs[PART_SEL[PAGE_MODE]];
        row = x002_spell_row(ids[PART_SEL[PAGE_MODE]]);
        if (row[7] && (!row[1] || row[1] == 2)) {
            bonus = x013_element_mod(unit, row[2]);
            bonus += x013_weapon_table(unit);
        }
        x003_style_reset();
        x003_number_style(8);
        for (k = 0, y = 74; k < lv; k++, y += 13, row += 4) {
            x003_number(k + 1, 2, win, -6, y);
            x003_number(row[6], 2, win, 18, y);
            v = row[7] + bonus;
            if (v <= 0)
                x003_string(S_DASHES, win, 52, y);
            else if (v > 0xFE)
                x003_string(S_MAX, win, 60, y);
            else
                x003_number(v, 3, win, 50, y);
        }
        break;
    }
    return 0;
}

/* the page's cursor (PCUR, made when there is none) on a part with entries (members for part 4, items for part 2):
 * at x c, y d + entry x b + 2 (13 a row for the members, part 4 as 3; part 2's items after its worn ones at 68 +
 * (b - 1) a row). Returns 1, or 0 with the cursor removed */
ORIG(0x0608BC80) s32 x017_page_cursor(u32 win, s32 a, s32 b, s32 c, s32 d, s32 part)
{
    s32 v, m;
    if (PAGE_N[part] > 0 || (part == 4 && COUNT > 1) || (part == 2 && PAGE_N[3] > 0)) {
        if (!PCUR) {
            PCUR = x003_export32(win, 0, a, b, 0);
            s1st_frame_wait(1);
        } else {
            *(s16 *)(PCUR + 16) = a;
            *(s16 *)(PCUR + 18) = b;
        }
        part -= part == 4;
        if (part == 2) {
            v = PART_SEL[2];
            m = PAGE_N[2];
            if (v >= m)
                x003_export33(PCUR, c, (v - m) * (b - 1) + 68, 6);
            else
                x003_export33(PCUR, c, d + v * b + 2, 6);
        } else if ((u32)(part - 2) <= 1)
            x003_export33(PCUR, c, d + PART_SEL[part] * 13 + 2, 6);
        else
            x003_export33(PCUR, c, d + PART_SEL[part] * b + 2, 6);
        return 1;
    }
    if (PCUR) x003_export34(PCUR);
    PCUR = 0;
    return 0;
}

/* the class page (part 0): headings 0xAF, 0xB0, 0xB1, and for a unit with a weapon its specials (X013 export 10, kinds
 * 3: 0x71B + special) and weapon skill (X002 export 53: 0x81B + type, the level). Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x0608BDA0) s32 x017_page_class(u32 win, s32 unit, u32 part)
{
    s32 sp[4], n, i;
    u8 *q;
    x002_record(unit);
    switch (part) {
    case 0:
        x017_page_clear(win, 0);
        x017_page_head(win, unit);
        x003_style_reset();
#if OPT_ENEMY_STATUS
        if (!ES_MON(unit)) {                    /* (no weapon skill for a monster: its headings stay out) */
#endif
        x003_text_at(0xAF, win, 4, 37);
#if OPT_FIX_LEVEL_LABEL
        x003_string(S_L, win, 58, 68);          /* the weapon skill's "LV" (message 0xB0, advance 7: unchanged in the text bank) read "L" (D16, 10 Dec 2026) */
#else
        x003_text_at(0xB0, win, 58, 68);
#endif
#if OPT_ENEMY_STATUS
        }
#endif
        x003_text_at(0xB1, win, 4, 99);
#if OPT_ENEMY_STATUS
        if ((*(s16 *)(x002_record(unit) + 44) & ITEM_ID_MASK) > 0 || ES_MON(unit)) {
#else
        if ((*(s16 *)(x002_record(unit) + 44) & ITEM_ID_MASK) > 0) {
#endif
            n = x013_specials(unit, 3, sp);
            for (i = 0; i < n; i++) x003_text_at(SPEC_NAME_MSG(sp[i]), win, 4, 113 + 13 * i);   /* 0x71B + id */
#if OPT_ENEMY_STATUS
            if (ES_MON(unit)) break;            /* a monster: its specials ready (its four at +0x38 and +0xAE), no weapon skill */
#endif
            q = x002_weapon_skill(unit);
            x003_text_at(q[0] + 0x81B, win, 4, 52);
            if (OPT(WEAPON_XP)) {
                /* OPT_WEAPON_XP (options.h): the skill's points (+2, u16) and level as "points/level" under LV, the
                 * 12 Nov mock-up: right-aligned, the level 3 px right of where it stood, each character 8 px left of
                 * the next. The page's style draws a digit 8 wide (a space 5: the original's "  1" from x 58 puts the
                 * level at 68), so the numbers go unpadded (X003 export 19 with 0 digits) at their own places: the
                 * level at 71, the "/" at 63, the points' last digit at 55 (1-4 digits: the skill's EXP passes 999
                 * only by its last gain, nothing is added from 999 on) */
                n = *(u16 *)(q + 2);
                x003_number(n, 0, win, 55 - 8 * (n > 999 ? 3 : n > 99 ? 2 : n > 9 ? 1 : 0), 83);
                x003_string(S_SLASH2, win, 63, 83);
                x003_number(q[1], 0, win, 71, 83);
            } else
                x003_number(q[1], 2, win, 58, 83);
        }
        break;
    }
    return 0;
}

/* OPT_FRIENDSHIP_COUNTER (options.h): beside each member's name in the list, the pair's friendship points (X002 export
 * 28, a signed byte) as three characters at the fixed advance 8, right-aligned to the window's edge (x 200-224; the
 * widest name, Murasame, ends at 197), the advance back to the names' 0 after it */
#if OPT_FRIENDSHIP_COUNTER
#define FC_POINTS(win, unit, other, y)                                                                                \
    do {                                                                                                              \
        if (fc_mode == QR_FC_NAMES) {                                                                                 \
            x003_number_style(8);                                                                                     \
            x003_number((s8)x002_friend_points(unit, other), 2, win, 200, y);                                         \
            x003_number_style(0);                                                                                     \
        }                                                                                                             \
    } while (0)
/* the level's colour (options.h; the user, round 29): 0 white, 1 teal, 2 the default blue, 3 hot pink, 4 Soulmate's
 * cycling colour (the battle message's) */
#define FC_COLOUR(v)        ((v) <= 0 ? 7 : (v) == 1 ? TI_TEAL : (v) == 2 ? 5 : (v) == 3 ? 3 : TI_SOULMATE)
/* part 3: the level name (0x185 + v) in its level's colour, kept over the name's own colour codes (text_icons.h
 * TI_LOCK); mode 2 the name at x 0 and the pair's points right-aligned in the window at the fixed advance 7 (x 43-64:
 * Soulmate, 52 px, beside two digits from x 50, the outlines meeting). A HELPER in x017_page_icons' dead tail (its C
 * ends at 0x0608C710; page_friends' slot has no room) */
HELPER(0x0608C720)
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x0608C720) void x017_fc_level(u32 win, s32 unit, s32 v, u32 mode)
{
    x003_colour(FC_COLOUR(v) | TI_LOCK);
    x003_text_at(v + 0x185, win, mode == QR_FC_LEVEL ? 0 : 4, TRV(X017_FRIEND_LEVEL_Y));    /* (13 Dec 2026, review) the translation's y, as the
                                                                                          * original path below */
    x003_style_reset();
    if (mode == QR_FC_LEVEL) {
        x003_number_style(7);
        x003_number((s8)x002_friend_points(unit, LIST[FRIEND]), 2, win, 43, TRV(X017_FRIEND_LEVEL_Y));
        x003_number_style(0);
    }
}
#define FC_LEVEL(win, unit, v)  x017_fc_level(win, unit, v, fc_mode)
#else
#define FC_POINTS(win, unit, other, y) do { } while (0)
#endif

#if OPT_RESTORED_FRIENDSHIPS
/* OPT_RESTORED_FRIENDSHIPS: the friendship tab's words for the restored support types (15-24; message 0x18A + type reads other texts there). Each
 * type of the pair (sp: X013 export 6's {type, value} words) of 15 or more is a line: "+" and its value at the pair's level, then its name
 * (types.csv, drawn as text from rf_name's four words), 13 down for the second; the originals' words are not drawn for such a pair */
static inline __attribute__((always_inline)) void x017_rf_words(u32 win, const s32 *sp)
{
    u32 nm[5];
    s32 k, y = TRV(X017_FRIEND_TEXT_Y);
    for (k = 0; k <= 2; k += 2) {
        if (sp[k] < 13) continue;           /* 13 (Guard) too: 14 does not occur */
        nm[0] = nm[1] = nm[2] = nm[3] = nm[4] = 0;
        rf_name(sp[k], nm);
        x003_string(S_PLUS, win, 0, y);
        x003_number(sp[k + 1], 2, win, 4, y);
        x003_string((u32)nm, win, 24, y);
        y += 13;
    }
}
#endif

/* the friendship page: part 0 its head, the members (the unit left out, ten from FR_TOP) and the stats; 1 the members
 * redrawn; 2 the supports FRIEND gives (X013 export 6: "+" and the value at the type's row); 3 the friendship level
 * (0x185 + level), 4 its words (0x18A, or 0x18A + the first type, with pairs of types 14-18). Parts 1-4 need two
 * members. Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-tree-loop-distribute-patterns")))
ORIG(0x0608BED8) s32 x017_page_friends(u32 win, s32 unit, u32 part)
{
    s32 sp[4], last, i, n, y, k, t, v, m;
    u8 *rec = x002_record(unit);
#if OPT_FRIENDSHIP_COUNTER
    u32 fc_mode = QR_FC_MODE();     /* qol_runtime.h: 1 the list's points, 2 the level's, 3 none */
#endif
    if (COUNT - FR_TOP > 9)
        last = FR_TOP + 10;
    else
        last = FR_TOP + COUNT - 1;
    switch (part) {
    case 0:
        x017_page_clear(win, 0);
        x017_page_head(win, unit);
        x003_style_reset();
        x003_text_at(0xB3, win, 0x87, 20);
        if (COUNT > 1)
            for (i = FR_TOP, n = 0, y = 33; i < last + n; i++)
                if (LIST[i] == unit)
                    n++;
                else {
                    x017_name_arg(LIST[i], 0);
                    x003_text_at(0x137, win, 0x87, y);
                    FC_POINTS(win, unit, LIST[i], y);
                    y += 13;
                }
        STAT_LABELS(win);
        x003_number_style(8);
        STAT_VALUES(win, rec);
        break;
    case 1:
        if (COUNT == 1) break;
        for (k = 0; k <= 3; k++) sp[k] = 0;
        x003_export8(win, 0x82, 33, 0xE0, 0xCE);
        x003_style_reset();
        for (i = FR_TOP, n = 0, y = 33; i < last + n; i++)
            if (LIST[i] == unit)
                n++;
            else {
                x017_name_arg(LIST[i], 0);
                x003_text_at(0x137, win, 0x87, y);
                FC_POINTS(win, unit, LIST[i], y);
                y += 13;
            }
        break;
    case 2:
        x003_export8(win, 96, 83, 0x84, 0xB9);
        if (COUNT <= 1) break;
        for (k = 0; k <= 3; k++) sp[k] = 0;
        x013_pair_support(unit, LIST[FRIEND], sp);
        for (k = 0; k <= 3; k += 2) {
            t = sp[k];
            y = t == 7 ? 98 : t == 12 ? 124 : t == 1 ? 85 : 0;
            if (y && sp[k + 1] > 0) {
                x003_string(S_PLUS, win, 96, y);
                x003_number(sp[k + 1], 2, win, 100, y);
            }
        }
        break;
    case 3:
        if (COUNT == 1) break;
        for (k = 0; k <= 3; k++) sp[k] = 0;
        x003_export6(win);
        x003_style_reset();
        v = x013_pair_support(unit, LIST[FRIEND], sp);
#if OPT_FRIENDSHIP_COUNTER
        if (COUNT > 0) FC_LEVEL(win, unit, v);
#else
        if (COUNT > 0) x003_text_at(v + 0x185, win, 4, TRV(X017_FRIEND_LEVEL_Y));       /* y -1 in the translation, as below */
#endif
        break;
    case 4:
        if (COUNT == 1) break;
        for (k = 0; k <= 3; k++) sp[k] = 0;
        x003_export6(win);
        x003_style_reset();
        if (x013_pair_support(unit, LIST[FRIEND], sp) <= 0)
            x003_text_at(0x18A, win, 0, TRV(X017_FRIEND_TEXT_Y));
#if OPT_RESTORED_FRIENDSHIPS
        else if (sp[0] >= 15 || sp[2] >= 15)
            x017_rf_words(win, sp);
#endif
        else {
            m = sp[0];
            if (m == 11 && sp[2] == 12)
                m = 14;
            else if (m == 10 && sp[2] == 11)
                m = 15;
            else if (m == 9 && sp[2] == 12)
                m = 16;
            else if (m == 2 && sp[2] == 10)
                m = 17;
            else if (m == 3 && sp[2] == 10)
                m = 18;
            x003_text_at(m + 0x18A, win, 0, TRV(X017_FRIEND_TEXT_Y));
        }
        break;
    }
    return 0;
}

/* the status page's three icons (SPR_P) and level marks by layout: 0 / 11 none (messages 0xD5 / 0xD1), 1-3, 7, 9 item
 * 91 and spell 20 (0xD3, 0x577, 0x4E6), 4 the same placed higher, 5 / 6 items 90, 91 and spell 20, 8 none (0xD6,
 * 0xD7), 10 none (0xD3). Mode 0 shows, nonzero lays out again. Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x0608C428) s32 x017_page_icons(u32 win, u32 layout, s32 mode)
{
    s32 ki = mode ? 3 : 0, ks = mode ? 4 : 1, *p = (s32 *)SPR_P;
    x003_style_reset();
    switch (layout) {
    case 0:
    case 11:
        x003_text_at(layout ? 0xD1 : 0xD5, win, 0x84, 40);
        x017_icon(win, p, 0, 0x82, 100, ki, 0);
        x017_icon(win, p + 7, 0, 0x82, 124, ki, 0);
        x017_icon(win, p + 14, 0, 0x82, 0x94, ki, 0);
        x017_marks(win, (s32 *)SPR_ML, 0, 0x8C, 0x94, 0);
        break;
    case 1:
    case 2:
    case 3:
    case 7:
    case 9:
        x003_text_at(0xD3, win, 122, 92);
        x017_icon(win, p, 91, 0x82, 124, ki, 0);
        x017_icon(win, p + 7, 20, 0x82, 0x94, ks, 0);
        x017_icon(win, p + 14, 0, 0x82, 0xAC, ks, 0);
        x003_text_at(0x577, win, 0x8C, 116);
        x003_text_at(0x4E6, win, 0x8C, 0x88);
        x017_marks(win, (s32 *)SPR_ML, 2, 0x96, 0x9B, 0);
        break;
    case 4:
        x017_icon(win, p, 91, 0x82, 100, ki, 0);
        x017_icon(win, p + 7, 20, 0x82, 124, ks, 0);
        x017_icon(win, p + 14, 0, 0x82, 0x94, ks, 0);
        x003_text_at(0x577, win, 0x8C, 92);
        x003_text_at(0x4E6, win, 0x8C, 112);
        x017_marks(win, (s32 *)SPR_ML, 2, 0x96, 0x83, 0);
        break;
    case 5:
    case 6:
        x017_icon(win, p, 90, 0x82, 100, ki, 0);
        x017_icon(win, p + 7, 91, 0x82, 124, ki, 0);
        x017_icon(win, p + 14, 20, 0x82, 0x94, ks, 0);
        x003_text_at(0x576, win, 0x8C, 92);
        x003_text_at(0x577, win, 0x8C, 116);
        x003_text_at(0x4E6, win, 0x8C, 0x88);
        x017_marks(win, (s32 *)SPR_ML, 1, 0x96, 0x9B, 0);
        break;
    case 8:
        x003_text_at(0xD6, win, 122, 92);
        x003_text_at(0xD7, win, 122, 108);
        x017_icon(win, p, 0, 0x82, 124, ki, 0);
        x017_icon(win, p + 7, 0, 0x82, 0x94, ki, 0);
        x017_icon(win, p + 14, 0, 0x82, 0xAC, ki, 0);
        x017_marks(win, (s32 *)SPR_ML, 0, 0x8C, 0xAC, 0);
        break;
    case 10:
        x003_text_at(0xD3, win, 122, 92);
        x017_icon(win, p, 0, 0x82, 124, ks, 0);
        x017_icon(win, p + 7, 0, 0x82, 0x94, ki, 0);
        x017_icon(win, p + 14, 0, 0x82, 0xAC, ki, 0);
        x017_marks(win, (s32 *)SPR_ML, 0, 0x8C, 0xAC, 0);
        break;
    }
    return 0;
}

/* the description line for the part's cursor: 0 the status (0xD8 + icon), 1 the spell (0x35C + spell), 2 the worn item
 * or item (0x3A6 + item & 0x1FF). Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-tree-loop-distribute-patterns")))
ORIG(0x0608C810) s32 x017_page_desc(u32 win, s32 unit, u32 part)
{
    s8 st[4];
    spell_t ids[4];
    s16 worn[2];
    s32 k, n, v;
    for (k = 0; k <= 3; k++) ids[k] = 0;
    x003_export6(win);
    x003_style_reset();
    switch (part) {
    case 0:
        if (PAGE_N[0] <= 0) break;
        x017_status_list(unit, st, 0);
        v = st[PART_SEL[0]];
        if (v > 0) x003_text_at(v + 0xD8, win, 0, TRV(X017_DESC_Y));            /* y -1 in the translation, as below */
        break;
    case 1:
#if OPT_SPELL_SLOTS
        for (k = n = 0; k < SS_SLOTS && n < SS_SHOWN; k++) {
            v = SS_ID(unit, x002_record(unit), k);
            if (v) ids[n++] = v;
        }
#else
        for (k = n = 0; k <= 3; k++) {
            v = SPELL_UGETI(x002_record(unit), 36 + 2 * k);
            if (v) ids[n++] = v;
        }
#endif
        v = ids[PART_SEL[1]];
        if (v > 0) x003_text_at(SPELL_DESC_MSG(v), win, 0, TRV(X017_DESC_Y));
        break;
    case 2:
        if (PART_SEL[2] >= PAGE_N[2])
            v = *(s16 *)(x002_record(unit) + 48 + 2 * (PART_SEL[2] - PAGE_N[2])) & ITEM_ID_MASK;
        else {
            worn[0] = 0;
            worn[1] = 0;
            for (k = n = 0; k <= 1; k++)
                if (*(s16 *)(x002_record(unit) + 44 + 2 * k) & ITEM_ID_MASK) {
                    worn[n] = *(s16 *)(x002_record(unit) + 44 + 2 * k) & ITEM_ID_MASK;
                    n++;
                }
            v = worn[PART_SEL[2]];
        }
        if (v > 0) x003_text_at(v + BANK_ITEM_DESC_MSG, win, 0, TRV(X017_DESC_Y));
        break;
    }
    return 0;
}

/* the status page's window cleared (unless keep) and its sprites freed. Returns 0 */
ORIG(0x0608C9AC) s32 x017_page_clear(u32 win, s32 keep)
{
    if (!keep) {
        x003_export8(win, 0, 0, 124, 84);
        x003_export8(win, 4, 59, 0xF0, 0xB4);
        x003_export8(win, 100, 12, 0xF0, 83);
    }
    x017_page_free();
    return 0;
}

/* the page's sprites freed (those shown: items, spells, worn items, level marks, statuses with SPR_P and SPR_ML's
 * first row) and their flags cleared. Returns 0 */
ORIG(0x0608CA08) s32 x017_page_free(void)
{
    s32 i, k;
    s1st_frame_wait(1);
    for (i = 0; i <= 3; i++) {
        if (SHOWN_IT == 1) s1st_text_free(*(s32 *)(SPR_ITEM + 28 * i + 4));
        if (SHOWN_MG == 1) s1st_text_free(*(s32 *)(SPR_MG + 28 * i + 4));
        if (i <= 1 && SHOWN_EQ == 1) s1st_text_free(*(s32 *)(SPR_EQ + 28 * i + 4));
        for (k = 0; k <= 3; k++)
            if (SHOWN_ML == 1) s1st_text_free(*(s32 *)(SPR_ML + 112 * i + 28 * k + 4));
        if (i <= 2 && SHOWN_ST == 1) {
            s1st_text_free(*(s32 *)(SPR_ST + 28 * i + 4));
            s1st_text_free(*(s32 *)(SPR_P + 28 * i + 4));
        }
        if (SHOWN_ST == 1) s1st_text_free(*(s32 *)(SPR_ML + 28 * i + 4));
    }
    s1st_frame_wait(2);
    if (SHOWN_IT == 1) SHOWN_IT = 0;
    if (SHOWN_MG == 1) SHOWN_MG = 0;
    if (SHOWN_EQ == 1) SHOWN_EQ = 0;
    if (SHOWN_ML == 1) SHOWN_ML = 0;
    if (SHOWN_ST == 1) SHOWN_ST = 0;
    return 0;
}

/* the status page's pad: cancel -1, confirm -2, button 8 3 (the member before), 0x80 4 (after), left / right the page
 * (1), up / down the cursor in the page's part (2; on the friendship page the member paired, scrolling the list, and
 * the unit itself skipped); else 0. Sound 0x201 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion")))
ORIG(0x0608CC4C) s32 x017_page_input(void)
{
    s32 n = 0, v, f, last;
    s8 *p;
    s1st_11560();
    if ((u16)(PAD_PRESSED & *(s16 *)(GS + 0x106))) {
        s1st_sound(0x201);
        return -1;
    }
    if ((u16)(PAD_PRESSED & *(s16 *)(GS + 0x104))) {
        s1st_sound(0x201);
        return -2;
    }
#if OPT_ENEMY_STATUS
    if ((PAD_PRESSED & 0x88) && !ES_FLAG) {         /* (an enemy has no member before or after) */
        s1st_sound(0x201);
        return PAD_PRESSED & 8 ? 3 : 4;
    }
#else
    if (PAD_PRESSED & 8) {
        s1st_sound(0x201);
        return 3;
    }
    if (PAD_PRESSED & 0x80) {
        s1st_sound(0x201);
        return 4;
    }
#endif
    if (PAD_REPEAT & 0x4000) {
        s1st_sound(0x201);
        PAGE_MODE--;
        if (PAGE_MODE < 0) PAGE_MODE = ES_LAST;
        return 1;
    }
    if (PAD_REPEAT & 0x8000) {
        s1st_sound(0x201);
        PAGE_MODE++;
        if (PAGE_MODE > ES_LAST) PAGE_MODE = 0;
        return 1;
    }
    switch (PAGE_MODE) {
    case 0:
        n = PAGE_N[0];
        break;
    case 1:
        n = PAGE_N[1];
        break;
    case 2:
        n = PAGE_N[2] + PAGE_N[3];
        break;
    case 3:
        n = PAGE_N[4];
        break;
    }
    if (PAD_REPEAT & 0x1000) {
        s1st_sound(0x201);
        if (PAGE_MODE == 3) {
            if (FRIEND - 1 == IDX && !IDX) return 0;
            p = &PART_SEL[PAGE_MODE];
            v = *p;
            if (v > 0) {
                *p = v - 1;
                if (FRIEND > 0) FRIEND--;
            } else if (!v && FR_TOP > 0) {
                FR_TOP--;
                if (FRIEND > 0) FRIEND--;
            }
            if (FRIEND == IDX && FRIEND > 0) FRIEND--;
            return 2;
        }
        p = &PART_SEL[PAGE_MODE];
        if (*p > 0) (*p)--;
        return 2;
    }
    if (!(PAD_REPEAT & 0x2000)) return 0;
    s1st_sound(0x201);
    if (PAGE_MODE == 2) {
        p = &PART_SEL[2];
        if (PAGE_N[2] + PAGE_N[3] - 1 > *p) (*p)++;
        return 2;
    }
    if (PAGE_MODE == 3) {
        if (FRIEND + 1 == IDX && IDX == COUNT - 1) return 0;
        p = &PART_SEL[PAGE_MODE];
        v = *p;
        if (v < n && n > 0) {
            *p = v + 1;
            if (FRIEND < COUNT) FRIEND++;
        } else if (PART_SEL[PAGE_MODE] == n) {
            f = FRIEND;
            last = COUNT - 1;
            if (f < last) {
                FR_TOP++;
                if (FR_TOP == IDX && f < last) FR_TOP++;
                if (FRIEND < COUNT) FRIEND++;
            }
        }
        if (FRIEND == IDX && FRIEND < COUNT) FRIEND++;
        return 2;
    }
    p = &PART_SEL[PAGE_MODE];
    v = *p;
    if (v < n && n > 1) {
        *p = v + 1;
        return 2;
    }
    if (PART_SEL[PAGE_MODE] < n && PART_TWO[PAGE_MODE] == 1) PART_SEL[PAGE_MODE]++;
    return 2;
}

/* every sprite record cleared (the portrait, the worn items, items, spells, statuses and level marks). Nothing refers
 * to it. Returns 0 */
ORIG(0x0608CFAC) s32 x017_recs_clear(void)
{
    s32 i, k;
    x017_rec_clear(FACE_REC);
    for (i = 0; i <= 3; i++) {
        if (i <= 1) x017_rec_clear((s32 *)(SPR_EQ + 28 * i));
        x017_rec_clear((s32 *)(SPR_ITEM + 28 * i));
        x017_rec_clear((s32 *)(SPR_MG + 28 * i));
        for (k = 0; k <= 3; k++) {
            if (k <= 2) x017_rec_clear((s32 *)(SPR_ST + 84 * i + 28 * k));
            x017_rec_clear((s32 *)(SPR_ML + 112 * i + 28 * k));
        }
    }
    return 0;
}

/* a sprite record cleared (7 words). Returns 0 */
ORIG(0x0608D050) s32 x017_rec_clear(s32 *rec)
{
    rec[0] = 0;
    rec[1] = 0;
    rec[2] = 0;
    rec[3] = 0;
    rec[4] = 0;
    rec[5] = 0;
    rec[6] = 0;
    return 0;
}

/* "TrustArw_Num_Check": the friendship list's arrows (ARROW3_UP while scrolled, ARROW3_DN while n, plus one when the
 * unit is in the first n, is below COUNT + 1), with debug prints; more than ten members only, page 3 only (else both
 * removed). Nothing refers to it. Returns 0 */
ORIG(0x0608D078) s32 x017_trust_arrows(u32 win, s32 unit, s32 n)
{
    s32 i;
    if (COUNT <= 10) return 0;
    for (i = 0; i < n;)
        if (LIST[i++] == unit) {
            n++;
            break;
        }
    s1st_debug_print(S_TRUST, 0, 10);
    s1st_debug_number(FR_TOP, 0, 11);
    s1st_debug_number(n, 0, 12);
    s1st_debug_number(COUNT, 0, 13);
    if (PAGE_MODE == 3) {
        if (FR_TOP > FR_TOP0 && !ARROW3_UP) {
            ARROW3_UP = x003_export32(win, 1, 0xC000, 0, 0);
            x003_export33(ARROW3_UP, 16, -36, 1);
        } else if (FR_TOP <= FR_TOP0 && ARROW3_UP) {
            x003_export34(ARROW3_UP);
            ARROW3_UP = 0;
        }
        if (n < COUNT + 1) {
            if (!ARROW3_DN) {
                ARROW3_DN = x003_export32(win, 1, 0x4000, 0, 0);
                x003_export33(ARROW3_DN, 16, 70, 6);
            }
            return 0;
        }
    } else if (ARROW3_UP) {
        x003_export34(ARROW3_UP);
        ARROW3_UP = 0;
    }
    if (ARROW3_DN) {
        x003_export34(ARROW3_DN);
        ARROW3_DN = 0;
    }
    return 0;
}

/* ---- the page's head and the portraits ---------------------------------------------------------------------- */

/* the member before (dir 1) or after (dir 2) the one shown, if any, made the shown one: PART_SEL and PART_TWO cleared,
 * FRIEND and FR_TOP (= FR_TOP0) 1 on the first member, its status icons (PAGE_ST), counts and portrait (laid out
 * again). Other dirs change nothing. Returns the member shown */
__attribute__((optimize("no-tree-loop-distribute-patterns")))
ORIG(0x0608D1E4) s32 x017_page_turn(u32 win, s32 dir)
{
    s32 id = LIST[IDX], k = (s8)dir, i, n;
    if ((u8)(k - 1) > 1) return id;
    for (i = 0; i <= 4; i++) {
        PART_SEL[i] = 0;
        PART_TWO[i] = 0;
    }
    n = (s16)IDX;
    if (k == 1) {
        if (n > 0) {
            id = LIST[n - 1];
            IDX = n - 1;
        }
    } else if (k == 2) {
        if (n < COUNT - 1) {
            id = LIST[n + 1];
            IDX = n + 1;
        }
    }
    FR_TOP = 0;
    FRIEND = 0;
    if (!IDX && COUNT > 0) {
        FRIEND = 1;
        FR_TOP = 1;
    }
    FR_TOP0 = FR_TOP;
    for (i = 0; i <= 2; i++) PAGE_ST[i] = 0;
    x017_status_list(id, PAGE_ST, 0);
    x017_counts(id);
    x017_face_draw(win, FACE_REC, x017_npc_face(id), 32, 32, 1);
    return id;
}

/* a page's head: the name (message 0x137, colour 3 when HP is 0, 5 with a status), then in page mode 2 the weapon's
 * range, else the class (0x19F + class) and "LV" with the level */
ORIG(0x0608D324) void x017_page_head(u32 win, s32 unit)
{
    s8 st[4];
    u8 *r = x002_record(unit);
    s32 c, h = HD_ON;                           /* (OPT_SKILL_TREE: the SKILL tab's head is one line: the name only here) */
    x003_style_reset();
#if OPT_ENEMY_STATUS
    if (*(s16 *)(r + 0x82) > 0) {               /* (the record kept: this function has no room for a second call) */
#else
    if (*(s16 *)(x002_record(unit) + 0x82) > 0) {
#endif
        if (x017_status_list(unit, st, 1) == 1) x003_colour(5);
    } else
        x003_colour(3);
    x017_name_arg(unit, 0);
    x003_text_at(0x137, win, 4, h ? HD_Y1 : 20);
    x003_style_reset();
#if OPT_ENEMY_STATUS
    c = CLS_NAME(r);
#else
    c = CLS_NAME(x002_record(unit));
#endif
    if (PAGE_MODE == 2)
        x017_page_range(win, unit);
    else {
        if (!h) {
#if OPT_ENEMY_STATUS
            if (!ES_MON(unit))                  /* (a monster has no class: the line stays blank) */
#endif
            x003_text_at(c + 0x19F, win, 4, 33);
            x003_string(S_LV, win, 4, 46);
            x003_number_style(8);
            x003_number(r[0x13], 2, win, 46, 46);
        }
    }
}

/* the weapon's range (its item row +5: the low nibble the least, the high the most) under message 0xBC: one number,
 * none for 0, or "least 0xBD most" */
ORIG(0x0608D420) void x017_page_range(u32 win, s32 unit)
{
    u8 *p = x002_item_row(*(s16 *)(x002_record(unit) + 44)) + 5;
    s32 lo, hi;
    s1st_debug_number(*p, 0, 15);
    x003_text_at(0xBC, win, 4, 68);
    lo = *p & 15;
    hi = *p >> 4;
    x003_number_style(8);
    if (hi == lo) {
        if (lo) x003_number(lo, 1, win, 16, 83);
    } else {
        x003_number(lo, 1, win, 16, 83);
        x003_text_at(0xBD, win, 32, 83);
        x003_number(hi, 1, win, 32, 83);
    }
}

/* an image shown in a window, 1 deep: a handle laid out (rec w, h; 1, src, 64) and a sprite command (x, y, scale (0:
 * 0x10000), 2, 0xA8, 0, size, colour) linked in. -1 when X003 has no command free, else 0 */
ORIG(0x0608D4EC) s32 x017_image_out1(u32 win, s32 *rec, u32 src, s32 unused, s32 scale)
{
    u8 *c;
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 1, src, 64);
    rec[0] = (s32)x003_cmd_new();
    if (!rec[0]) return -1;
    c = (u8 *)rec[0];
    *(s16 *)(c + 8) = rec[3];
    *(s16 *)(c + 10) = rec[4];
    *(s32 *)(c + 12) = scale ? scale : 0x10000;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA8;
    *(s16 *)(c + 22) = 0;
    *(s16 *)(c + 26) = rec[5] / 8 << 8 | rec[6];
    *(s16 *)(c + 24) = rec[2] >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) = 0;
    x003_cmd_link(win, c, 2);
    return 0;
}

/* export 6: the portrait buffer filled with 0x9000 (8 KB). Returns 0 */
ORIG(0x0608D5C8) s32 x017_face_clear(void)
{
    u32 *p = (u32 *)FACE_BUF;
    s32 i;
    for (i = 0; i <= 0x7FF; i++) *p++ = 0x90009000;
    return 0;
}

/* a portrait loaded: the buffer copied to its image (the load's callback) */
ORIG(0x0608D5EC) s32 x017_face_cb(u32 dst)
{
    return s1st_dma_copy(dst, FACE_BUF, 0x2000);
}

/* a portrait's file: FACE64A-C by character / 20 (at most 3, FACE64D), FACE64M (4) for 0x80 | n */
ORIG(0x0608D60C) s32 x017_face_file(u32 face)
{
    u32 f;
    if (face & 0x80) return 4;
    f = (s32)face / 20;
    return f > 3 ? 3 : f;
}

/* OPT_SPRITE_PORTRAITS (sprite_portrait.h): the sprite portrait of a unit without a portrait: SP_FACE of its map
 * object's sprite (X007 / X008 export 1; a sprite object, +92 low nibble 1, its instance +88, the id at +34), when that
 * id is in X005's directory; else -1 (no portrait window, as before). Inlined where the switch uses it, else no code */
static inline __attribute__((always_inline)) s32 x017_sp_face(u32 id)
{
    u8 *o = CALLF(0x0605450C, u8 *, (s32))(id);
    s32 k;
    if (!o || (o[92] & 15) != 1 || !MEM32(o + 88)) return -1;
    k = MEMS16(MEM32(o + 88) + 34);
    return (u32)k < 0x400 && sp_dir_entry(k) ? SP_FACE(k) : -1;
}

/* a sprite portrait (face SP_FACE(id)) made in the portrait buffer (sprite_portrait.h; 15-bit pixels, the rest 0, so
 * the window's background shows) and copied to the record's image: mode 0 the image made first, 1 reused; any load
 * still queued into the buffer is waited for first. Nothing is read from the disc. A frame that can't be made leaves
 * the picture empty */
static inline __attribute__((always_inline)) void x017_sp_draw(u32 win, s32 *rec, s32 face, s32 mode)
{
    s32 w, h, fl;
    s1st_load_flush();
    if (mode) s1st_frame_wait(1);
    if (sp_frame(SP_ID(face), &w, &h, &fl))
        sp_compose(w, h, fl, (u8 *)FACE_BUF, 2, 0, 64, 0xAAAB);
    else
        for (w = 0; w < 0x2000; w += 4) MEM32(FACE_BUF + w) = 0;
    if (!mode) x017_image_out1(win, rec, FACE_BUF, 0x300, 0x10000);
    s1st_dma_copy(rec[2], FACE_BUF, 0x2000);
}
#define SP_NONE(id)         (OPT(SPRITE_PORTRAITS) ? x017_sp_face(id) : -1)

/* a unit's portrait: a character (0-59) its own, another 0x80 | its class's group in NPC_FACES, -1 none (with
 * OPT_SPRITE_PORTRAITS its sprite portrait, SP_NONE) */
ORIG(0x0608D640) s32 x017_npc_face(u32 id)
{
    const s16 *p = NPC_FACES;
    s32 c, k = 0, v;
    if (id <= 59) return id;
    c = MON_ID(x002_record(id));
#if OPT_WIDE_MONSTER_IDS
    /* the look row's portrait (phase 5; no 999 groups, no -1 end); a type without a row reads the list */
    if (mon_look_portrait((u16)c) != -2) {
        if (OPT(SPRITE_PORTRAITS) && mon_look_portrait((u16)c) == -1) return x017_sp_face(id);
        return mon_look_portrait((u16)c);
    }
#endif
    for (;;) {
        v = *p++;
        if (v == -1) return SP_NONE(id);
        if (v == c) return k | 0x80;
        if (v == 999) k++;
    }
}

/* export 7: a 64 x 64 portrait at (x, y) in the sprite record rec: a character's (face 0-59: its file and slot by its
 * tier, FACE_OFF) or 0x80 | n (FACE64M slot n), read into the buffer and copied to the image when loaded. Mode 0
 * shows the record first (cleared to the buffer's colour), 1 reuses it after the queue is flushed. Returns 0, -1 for
 * another mode */
ORIG(0x0608D690) s32 x017_face_draw(u32 win, s32 *rec, u32 face, s32 x, s32 y, s32 mode)
{
    s32 files[5];
    u32 off, buf;
    s32 f, t;
    files[0] = 0xCD;            /* FACE64A, B, C, D, M (on the stack, as the original's) */
    files[1] = 0xCE;
    files[2] = 0xCF;
    files[3] = 0xD0;
    files[4] = 0xD2;
    if (mode < 0 || mode > 1) return -1;
    rec[3] = x;
    rec[4] = y;
    rec[5] = 64;
    rec[6] = 64;
    if (OPT(SPRITE_PORTRAITS) && SP_IS(face)) {     /* a sprite portrait (sprite_portrait.h) */
        x017_sp_draw(win, rec, face, mode);
        return 0;
    }
    if (face & 0x80)
        off = (face & 0x7F) << 13;
    else {
        f = x017_face_file(face);
        t = x002_class_tier(face);
        off = FACE_OFF[(face << 2) + (f << 8) + t];
    }
    if (!mode) {
        x017_image_out1(win, rec, FACE_BUF, 0x300, 0x10000);
        s1st_dma_copy(rec[2], FACE_BUF, 0x1000);
    } else {
        s1st_load_flush();
        s1st_frame_wait(1);
    }
    buf = FACE_BUF;
    s1st_load_cb(files[x017_face_file(face)], buf, off, 0x2000, (u32)x017_face_cb, rec[2]);
    return 0;
}
