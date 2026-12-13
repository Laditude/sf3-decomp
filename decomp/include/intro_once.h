/* intro_once.h: OPT_INTRO_ONCE (13 Dec 2026; the owner, playing R4: "A character's name is written on their dialogue box when
 * they first speak in a scenario, so it shows several times (once per scenario). Keep only the chronologically first.").
 * Included by x003.c (x003_expand, x003_msg_window).
 *
 * The heading is the scripts' own: at the start of a message (x003_expand's first code; the scan found none after a wait
 * code, the start of a page, on the translation's S1-S3, the US S1 or the Japanese S2 and S3) an optional style prefix
 * ({0008} colour, {0009}, {000A} with their value; R4: {0009}{0004}{0008}{c}), the name, ':' (0x3A on every disc), an optional
 * {0007} (the style reset: colour 7, +24 2, size 16, the text stream's own start) and {0003} (the line feed). The name is
 * coded ({0011}{id + 1}; {0010} the leader) or written out (NPCs and enemies). R4's banks: 231 headings, 132 coded (57
 * units, 21 of them in two or more banks), 99 written out (55 names, 26 with two or more headings: intro_once_names.h).
 *
 * The rule (x003_expand, x003_msg_window): each heading has a mark, a story flag IO_FLAG_BASE + mark: a coded name's
 * mark is the unit id (0-63), a written-out name's IO_FIRST_NAME + its entry in intro_once_names.h (by a 16-bit hash of
 * its codes; a written-out name with no entry has no mark and is always shown, as on the disc). x003_expand recognises
 * the heading as it expands it; when the mark is set it leaves the heading out (the buffer index back to the expansion's
 * start: what follows starts in the stream's own style, the same as after the heading's {0007}), else it keeps it and
 * leaves the mark in IO_PENDING. Only x003_msg_window (export 14, the message windows: X022's say, X007's talk) sets the
 * pending mark, right after its own expansion: X022 measures a message first (x003_msg_size, export 30, expands it too),
 * and that must not count as the showing. So the first showing keeps the heading in the measure and in the window alike,
 * and every later one leaves it out of both. A skipped cutscene shows nothing and marks nothing. A heading on a later
 * page of the same message (none on the discs) is left out once the first page has marked it.
 *
 * The marks (census 13 Dec 2026, Work/runs/agents/2026-12-13_intro_once.md): flags 0xD80-0xDFF (flag bytes 0x1B0-0x1BF),
 * none set or tested by the decomp's C (S1, S2, S3, PD scenes, engine, scenes/: S3's X1BTL327 uses bytes 0xD00-0xD67 at
 * most), by any scene's talk table on R4 (S1 0x7xx, S2 0xBxx, S3 0xF0x-0xF7x chests) or by the project's own scenes
 * (0xF88-0xFBF); tools/scenes/flagindex.py lists 0xD00-0xDFF as free in Scenario 3. The whole 512-byte flag array is in
 * every save; a new game (X002 export 10) clears it, so does the Campaign select's real new game; the first entry of a
 * campaign's bank (bank_new_game "keep") keeps it. A save made before the switch has the marks clear: each name shows once
 * more. Not carried between sequential discs (X002 export 32 copies flags 0x000-0x04F and 0x380-0x7FF from S1, 0x000-0x09F
 * and 0x100-0xBFF from S2): the S1 and S2 standalones name each character once per disc. The Premium Disc's import copies
 * all of them.
 *
 * The scenario banks (the Synchronology, the S1 / S2 standalones) keep flags 0x400-0xFFF per bank: the scenario layer
 * (banks.c) swaps them at a bank switch, with BANK_BB_OLD (OPT_BANK_BATTLES off; the PC's story_switch_old) the live
 * ones into the leaving bank's copy (BankCampaign story[bank]) and the entering bank's out of its own, with BANK_BB_SLOTS
 * (OPT_BANK_BATTLES on; slot_switch, flags 0x380-0xFFF) through a slot per inactive bank (slot[s], the game-state bytes
 * first). The marks are the playthrough's, so io_marked reads a mark as set when the live flag or any bank's copy has
 * it: a mark set while one bank was active stays in that bank's copy once another is, a bank never entered has a zero
 * copy (campaign_clear), and a load or a new game replaces or clears the copies with the live flags (bank_after_load,
 * bank_new_game). X003 reads the campaign block as BANK_ACTIVE does (banks.h: the layer exports it, banks_map.h);
 * x003_msg_window sets only the live flag. Why X003 and not the layer (13 Dec 2026, the lead): the layer had 20 bytes
 * left in R6 (15,580 of 15,600, Work/jobq/r6_sat.log), so a copy of the marks in banks.c' swap (16-24 bytes measured) would
 * hardly fit and needed banks_build.py to pass the switch to the layer; the bank files' shared list (data/sync/
 * phase1_switches.json shared_flags) is read into the layer's 6,144-byte buffer, where S2's resident part already takes
 * 6,104 bytes with its new game behind it; and no 86 flags (ids 0-59, 26 names) below 0x380 (never swapped) are free:
 * 0x000-0x0EF are the force nibbles, 0x100-0x1FF the system flags, counters and options (about 60 free bits in scattered
 * runs), 0x200-0x37F are cleared per scene or area. The cost here: about 40 bytes in x003_expand.
 *
 * The pending mark: IO_PENDING, a word of X003's variables nothing reads or writes (0x0603C864-0x0603C86F: between
 * 0x0603C860, the windows' redraw state, and 0x0603C870's table; no literal for them in X003 or any other file of R4's
 * image, no displacement from 0x0603C860; docs/RAM_SLACK.md has no claim on them). */
#ifndef INTRO_ONCE_H
#define INTRO_ONCE_H

#include "intro_once_names.h"
#include "banks.h"                              /* BankCampaign, BANKSYM_bank_campaign (io_marked) */

/* the switch's code is compiled on the Saturn only with the switch on (the Base build byte for byte the original's), on the
 * PC always (OPT() a runtime flag there) */
#if OPT_INTRO_ONCE || defined(PLATFORM_PC)
#define IO_ON 1
#else
#define IO_ON 0
#endif

#define IO_FLAG_BASE    0xD80                   /* the marks: flags 0xD80-0xDFF */
#define IO_FLAGS        128
#define IO_FIRST_NAME   64                      /* marks 0-63 the unit ids, 64-127 intro_once_names.h's entries */
#define IO_PENDING      MEM32(0x0603C864)       /* the heading x003_expand kept: its mark, or IO_NONE */
#define IO_NONE         (-1)

#if IO_NAMES > IO_FLAGS - IO_FIRST_NAME
#error "intro_once_names.h: more names than marks"
#endif

/* the mark of a written-out name by its hash (x003_expand: h = h * IO_HASH_MUL + code over the name's codes), IO_NONE
 * when intro_once_names.h has no entry for it. The table is this function's own bytes on the Saturn (the hybrid linker
 * has no data sections), a const array on the PC */
static inline __attribute__((always_inline)) s32 io_name_mark(u32 h)
{
#if IO_NAMES
    const u16 *t;
    s32 i;
#ifdef PLATFORM_PC
    static const u16 tab[IO_NAMES] = { IO_NAME_KEYS };
    t = tab;
#else
    __asm__("mova 1f,%0\n\tbra 2f\n\tnop\n\t.align 2\n1:\n" IO_NAME_TABLE "\t.align 1\n2:" : "=z"(t));
#endif
    h = (h ^ (h >> 16)) & 0xFFFF;
    for (i = 0; i < IO_NAMES; i++)
        if (t[i] == h)
            return IO_FIRST_NAME + i;
#endif
    (void)h;
    return IO_NONE;
}

/* mark m shown: its flag set in the live flags or, with the scenario banks, in any bank's kept copy (above). The flag's
 * bit by 1ST's shift (the hybrid build links no libgcc's variable shift) */
static inline __attribute__((always_inline)) s32 io_marked(u32 m)
{
    u32 i = (IO_FLAG_BASE + m) >> 3, v = MEM8(0x06030FA0 + i);
#if OPT_SCENARIO_BANKS && !defined(BANKS_SELF)
    const u8 *p;
    u32 b;
#if BANK_BB_OLD
    if (!OPT(BANK_BATTLES))                     /* story[b]: flags 0x400-0xFFF of each bank (the PC's story_switch_old) */
        for (p = (const u8 *)BANKSYM_bank_campaign + __builtin_offsetof(BankCampaign, story) + i - (BANK_STORY_FIRST >> 3),
             b = BANK_COUNT; b; b--, p += BANK_STORY_BYTES)
            v |= *p;
#endif
#if BANK_BB_SLOTS
    if (OPT(BANK_BATTLES))                      /* slot[s]: the game-state bytes, then flags 0x380-0xFFF (slot_switch) */
        for (p = (const u8 *)BANKSYM_bank_campaign + __builtin_offsetof(BankCampaign, slot) + BANK_SLOT_GAME + i
                 - (BANK_WON_FIRST >> 3), b = BANK_SLOTS; b; b--, p += BANK_SLOT_BYTES_MAX)
            v |= *p;
#endif
#endif
#ifdef PLATFORM_PC
    return v >> (m & 7) & 1;
#else
    return CALLF(0x06020D3C, u32, (u32, s32))(v, m & 7) & 1;     /* 1ST's r4 >> r5, unsigned */
#endif
}

#endif
