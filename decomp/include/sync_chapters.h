/* The Synchronology's chapters (16 Dec 2026, sycl; the owner's order of 15 Dec, Work/runs/sync_flow_2026-12-15_rev4.tsv, and
 * the answers SYC1-SYC5 of 16 Dec 2026). Four chapters of the Synchronology's own replace the two scenarios' Chapter 1 banners
 * of the 13 Dec order (tools/sync/switch_table.py: each chapter ends at a switch, sync_cuts.h SYNC_CHAPTER_END_n, and the next
 * one starts after it; chapter 1 at the cut's start; chapter 4 ends at the waterfall's last switch, SYC4 "A)").
 *
 * At chapter n's end (the switch SYNC_CHAPTER_END_n just made: its done bit set by this scene load's bank_scene_request),
 * x002_main, with the screen black and the leaving scene's tasks off, before the switch emblem:
 *   - the summaries (SYC3: "can we have the text from all chapter ends prior to our inserted chapter end, and just run them
 *     back to back?"): every summary of the games' own chapter ends inside the chapter, in story order, in X003's message
 *     windows as the games show them (export 14, (0xA0, 100), kind 1, typed and waited for); the codes are the player's discs'
 *     own lines (tools/decomp/emblem_build.py SUMMARIES), read from _EMBLEM.BIN, given to X003 as their address (x003_open);
 *   - the chapter's card with "End" (SYC1 "A)": Scenario 1's card style), faded in over 30 V-blanks, the music stopped and
 *     jingle 0x102 played to its end, faded out, as the games' title card (lib_town3.c sc_title_card) does with end set;
 *   - both forces healed as flag 0x119 heals the controlled one (every member at 1 HP without poison, then X002 export 65:
 *     all restored, the fallen too), Synbios's (force 1) and Medion's (force 2);
 *   - one save offer as flag 0x119's (sound 12, message 0x19D, the answer, X032 slot 9), from the bank just entered: the force
 *     that plays next (SYC3 "A)"); chapter n + 1's card waits in done bit SYNC_CHAPTER_PEND + n - 1, which the save keeps;
 * then the switch emblem (sync_emblem.h), then chapter n + 1's card (no "End": held until a button or 150 V-blanks), its bit
 * cleared. A game loaded from that save shows the card at its first scene load. Chapter 1's card shows at the cut's start
 * (the portal into S2's new game), where no emblem is shown. The games' own chapter ends inside a chapter show nothing in the
 * Synchronology (SYC2 "B)": their summary windows and card left out, so no flag 0x119 either; their other flags set as
 * before: S1 X1BTL105, X1END2, X1END3, S2 X1FED45, X1EV210), nor the two scenarios' Chapter 1 banners (S1 X1OP101, S2
 * X1OP201). (17 Dec 2026, sycl2; the owner's SYC7 "A)" and SYC8 "A)") Nor any of the games' own chapter START cards: inside
 * the four chapters (S1 X1RAIL1 "Chapter 2", X1OBAJIN "Chapter 3"; S2's "Chapter 2", lib_scnpipe_s2.c s2_btl47_0605E25C in
 * X1OP202 and X1BTL47) and after chapter 4, until the order has chapters after 4 (S1 X1ASPI_H 4, X1RINJIN 5, X1MARO_H 6; S2
 * X1STAMPN 3, X1ELT 4, X1FED63 5, X1SUWAN 6; S3 X1HNEND2 1, X1DST_J 2, X1FED89 3, X1S3C4OP 4, X1MAYA 5, X1BTLA3 6, X1LECHA 7:
 * banks_build.sync_s3_scenes rebuilds those S3 files with the Synchronology's flags), each call in `if (!bank_sync_on())`.
 * The waterfall's S1 visit (switch 29 into S1 97, switch 30 out) shows no switch emblem (SYC10 "B)": emblem.c EMB_FALL_VISIT),
 * so the screens go from S2 to chapter 4's end.
 *
 * The screens are the switch emblem's overlay's (_EMBLEM.BIN, decomp/s3/emblem.c): its modes below, the card pictures and the
 * summaries' codes in the file (made at build time from the player's discs: Scenario 1's STTL1.SPR stiles and "End" mark,
 * emblem_build.py CARD_STILES; nothing of the discs in the repository). The file is on every Synchronology image (with the
 * emblem's switch or without it: the emblem shows only with OPT_SYNC_EMBLEM). 0 (no code) in every build without BANK_SYNC */
#ifndef SYNC_CHAPTERS_H
#define SYNC_CHAPTERS_H
#include "banks.h"
#include "sync_emblem.h"

/* the overlay's entry (sync_emblem.h EMBLEM_ENTRY: a, news, pend): pend 0, the switch emblem of bank a; else the
 * Synchronology's screens at a scene load: the chapter end the move made (news: the chapter ends' done bits that turned on,
 * SYNC_CH_DONE), then the emblem of bank a & EMB_SYNC_BANK (EMB_SYNC_EMBLEM: x002_main's own test of it), then chapter 1's
 * card (EMB_SYNC_FIRST: the cut's start) and the waiting cards (*pend: bit n - 2 for chapter n) */
#define EMB_SYNC_BANK       0x0F
#define EMB_SYNC_EMBLEM     0x10
#define EMB_SYNC_FIRST      0x20
#define EMB_CHAPTERS        4               /* the cards in the table (chapters 1-4) */
#define EMB_CARD_FADE       30              /* V-blanks: the card's fades (sc_title_card's FADE_FRAMES) */
#define EMB_CARD_HOLD       150             /* V-blanks: a start card held at most (sc_title_card's) */
#define EMB_CHAP_AT         0x0607A000      /* the chapter block as read (past the overlay's state; codes in work RAM-H: X003's
                                               x003_open takes such a message as the address of its codes) */
#define EMB_CHAP_MAX        0x6000          /* to EMBLEM_BUF */
/* the chapter block (big-endian, in the file at the table's chap_offset): u16 first[EMB_CHAPTERS + 1] (chapter n's messages
 * are first[n - 1] .. first[n] - 1), u16 end_x, end_y (the "End" mark's top left in a card picture), u16 end_w, end_h, u16 the
 * messages' offsets from the block's start, the mark's colour indices (end_w x end_h bytes, 0 the picture's own: every card's
 * palette has the mark's colours at the same indices), then each message's codes (u16, 0-ended) */
#define EMB_CHAP_FIRST(b, n)    (((const u16 *)(b))[n])
#define EMB_CHAP_END_X(b)       (((const u16 *)(b))[EMB_CHAPTERS + 1])
#define EMB_CHAP_END_Y(b)       (((const u16 *)(b))[EMB_CHAPTERS + 2])
#define EMB_CHAP_END_W(b)       (((const u16 *)(b))[EMB_CHAPTERS + 3])
#define EMB_CHAP_END_H(b)       (((const u16 *)(b))[EMB_CHAPTERS + 4])
#define EMB_CHAP_OFFS(b)        ((const u16 *)(b) + EMB_CHAPTERS + 5)

#if BANK_SYNC && OPT_SCENARIO_BANKS && !defined(BANKS_SELF) && defined(SYNC_CHAPTERS)
#define SYNC_CH_ON          1
_Static_assert(SYNC_CHAPTERS == EMB_CHAPTERS, "the table's chapters are the overlay's");
_Static_assert(SYNC_CHAPTER_PEND % 8 == 0 && SYNC_CHAPTER_PEND + SYNC_CHAPTERS - 2 < BANK_TRANSITIONS,
               "the waiting cards' bits are one done byte of their own");
/* the chapter ends' switches' done bits, as the done bytes 0-3 read as one word (in memory order: the overlay reads the word
 * as those bytes, either byte order): read before and after the scene load's bank_scene_request, a bit that turns on there
 * is the chapter end the switch just made */
_Static_assert(SYNC_CHAPTER_END_1 < 32 && SYNC_CHAPTER_END_2 < 32 && SYNC_CHAPTER_END_3 < 32 && SYNC_CHAPTER_END_4 < 32,
               "the chapter ends are in the done bytes 0-3");
_Static_assert(__builtin_offsetof(BankCampaign, done) % 4 == 0 && _Alignof(BankCampaign) >= 4, "the done bytes 0-3 are a word");
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define SYNC_CH_BIT32(k)    (1u << (24 - ((k) & ~7) + ((k) & 7)))
#else
#define SYNC_CH_BIT32(k)    (1u << (k))
#endif
#define SYNC_CH_DONE()      (*(volatile u32 *)&BANK_DONE_BYTE(0) & (SYNC_CH_BIT32(SYNC_CHAPTER_END_1) | SYNC_CH_BIT32(SYNC_CHAPTER_END_2) \
                                                                | SYNC_CH_BIT32(SYNC_CHAPTER_END_3) | SYNC_CH_BIT32(SYNC_CHAPTER_END_4)))
/* the waiting cards: bit n - 2 for chapter n (2-4), saved with the game (the campaign block's done bits) */
#define SYNC_CH_PEND        BANK_DONE_BYTE(SYNC_CHAPTER_PEND)
#else
#define SYNC_CH_ON          0
#define SYNC_CH_DONE()      0u
#endif

#endif
