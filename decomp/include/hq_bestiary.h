/* hq_bestiary.h: the HQ Bestiary's way in (switch OPT_HQ_BESTIARY; docs/BESTIARY.md), for the 13 HQ scenes on
 * S3HONJ.MPD. The bookcase is two cells of the event grid, type 3 id 15, and every HQ talk table's first entry is its
 * front: {0x0003, 0x080F, 0xFFFF, the scene's records handler}, facing 0 (X008's event test: the leader's angle within
 * 0x17FF of the key's bits 12-15). The tables are back to back with no room for a second entry, so with the switch on
 * the scene writes that entry's facing check off (DATA_AT: who 0x000F) and its handler starts with HQ_BOOK_SIDE(): the
 * front goes on to the records question as before; the back (facing 0x8000, from behind the bookcase) opens the
 * Bestiary, the overlay on the disc in X004.BIN's place loaded at 0x06078000 (X025's and X026's slot); a side opens the
 * field menu, as X008 does when nothing is found (its region word 2), a frame later. With the switch off nothing here is
 * compiled.
 * Scenario 2 (16 Nov 2026, the user: "the Bestiary for all games"): its 13 HQ scenes on S2HONJ.MPD have the same
 * bookcase at the same cells and the same records handler (S2's file numbers), on S3's engine in Definitive S2 only
 * (OPT_SCENARIO_BANKS: the S2 bank swaps file 0x1C7 for its own Bestiary, tools/decomp/banks_build.py). S2's talk tables
 * put the bookcase's entry anywhere (DATA_AT on each one's who); X1DUSJI's and X1ELBEJI's take any facing on the disc,
 * so their front and sides keep the records question (HQ_BOOK_BACK).
 * Scenario 1 (16 Nov 2026, the user: "place a bookcase with bestiary on the back in the same place as it is in S3"):
 * S1's HQ map gets S3's bookcase at the same cells at build time (tools/data/bestiary.py s1_hq_map), but S1's 8 HQ
 * scenes have no bookcase entry in their 21 talk tables and no room for one (back to back; the packed files' free parts
 * are 52 bytes at most), and S1 has no records to ask about. So the cells take an event type no map of the four discs
 * uses, HQB_CELL_TYPE, and X008 itself (x008_search, x008_examine; OPT_SCENARIO_BANKS builds) opens the Bestiary when
 * the leader examines such a cell facing 0x8000 (from behind) or 0 (the front; the user, 16 Nov 2026: "S1 should open
 * the records, but I understand that's a bit more involved. [...] Until that's done, open the bestiary."); the sides
 * find nothing (the field menu, as S3's sides). */
#ifndef HQ_BESTIARY_H
#define HQ_BESTIARY_H

#include "sf3.h"

#if OPT_HQ_BESTIARY
#define HQB_FILE            0x1C7                   /* X004.BIN (dead: nothing loads it) carries the overlay */
#define HQB_BASE            0x06078000              /* the HQ's overlay slot: its entry */
#define HQB_WHO             0x000F                  /* the bookcase's talk entry, any facing (DATA_AT on +2) */
#define HQB_LEADER_ANGLE    MEMS16((*(u8 **)(0x0605C5B0 + 4 * ((u8 *)MEM32(0x0602A054))[0x100])) + 8)
                                                    /* X008's unit objects by id, the leader's (GS +0x100), +8 */
#define HQB_MENU_REQUEST    (((u32 *)MEM32(0x0602A06C))[2])   /* X008's region word 2: the field menu next frame */
#define HQB_NEAR(c, a)      ((u32)((s16)((c) - (a)) + 0x17FF) <= 0x2FFE)   /* within 0x17FF, as X008's test */
#define hqb_cutscene_begin  CALLF(0x0602A330, s32, (void))  /* X002 export 68 */
#define hqb_cutscene_end    CALLF(0x0602A33C, s32, (void))  /* X002 export 69 */
#define hqb_load_file       CALLF(FN1ST(0x060124F4), s32, (s32, u32))   /* 1ST: a file loaded now (id, address) */

/* the Bestiary loaded and run */
#define HQB_OPEN()                                                                                                   \
    do {                                                                                                            \
        hqb_cutscene_begin();                                                                                       \
        hqb_load_file(HQB_FILE, HQB_BASE);                                                                          \
        CALLF(HQB_BASE, void, (void))();                                                                            \
        hqb_cutscene_end();                                                                                         \
    } while (0)

/* at the top of an HQ scene's records handler (the bookcase's talk entry): 1 when the facing was the back (the
 * Bestiary shown and closed) or a side (the menu asked for), and the handler returns; 0 for the front */
#define HQ_BOOK_SIDE()                                                                                               \
    ({                                                                                                              \
        s32 hqb_a = HQB_LEADER_ANGLE, hqb_r = 0;                                                                    \
        if (!HQB_NEAR(0, hqb_a)) {                                                                                  \
            hqb_r = 1;                                                                                              \
            if (HQB_NEAR(0x8000, hqb_a))                                                                            \
                HQB_OPEN();                                                                                         \
            else                                                                                                    \
                HQB_MENU_REQUEST = 1;                                                                               \
        }                                                                                                           \
        hqb_r;                                                                                                      \
    })

/* the same for a talk entry that takes any facing on the disc (S2's X1DUSJI, X1ELBEJI): 1 when the facing was the
 * back (the Bestiary shown and closed); 0 for the front and the sides, which go on to the records question as before */
#define HQ_BOOK_BACK()                                                                                               \
    ({                                                                                                              \
        s32 hqb_r = HQB_NEAR(0x8000, HQB_LEADER_ANGLE);                                                             \
        if (hqb_r) HQB_OPEN();                                                                                      \
        hqb_r;                                                                                                      \
    })

/* a talk table's first entry (the bookcase) without its facing check: DATA_AT(table + 2) */
#define HQB_WHO_BYTES       { 0x00, 0x0F }

/* an event cell of this type (high nibble; unused on the four discs' maps) is a bookcase whose back and front open the
 * Bestiary with no talk entry (S1's HQ map, 0xCF: tools/data/bestiary.py HQB_CELL): X008 in the scenario builds */
#define HQB_CELL_TYPE       12
#endif

#endif
