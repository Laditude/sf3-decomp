/* The battle preparation screen (OPT_BATTLE_PREP; the user's design of 26 Nov 2026 and answers BP1-BP22, docs/DECISIONS.md;
 * the study Work/runs/agents/2026-11-26_battleprep_study.md). Step 1 (27 Nov 2026): X002's hook in the battle load and the
 * overlay's skeleton: the overlay loaded, a widened Lookover tower view shown as a VDP2 bitmap between two fades, every
 * register and colour it changes put back as it leaves. Step 2 (27 Nov 2026): the portrait grid over it (X003's windows,
 * FACE32 faces), the choice with the battle's own limit and the locks, the "Are you ready for battle?" prompt, the force
 * written, and the pick order (BP22) handed to X012's deployment through BPREP_PICKS. The random seed is no longer put
 * back (round 45, BPS2 b: time on the screen moves the battle's rolls, as time in the game's own menus does).
 *
 * The file (_BPREP.BIN, made by the builder: tools/decomp/bprep_build.py) holds the overlay and the pictures:
 *   +0                     the overlay, linked at BPREP_BASE, its entry first; zeros to BPREP_TABLE_OFS
 *   +BPREP_TABLE_OFS       the table (BprepTable, big-endian), to BPREP_CODE_BYTES
 *   +BPREP_CODE_BYTES ...  the pictures, each at a sector's start: 256 colours (u16, VDP2's 15-bit BGR) and 320 x 240
 *                          bytes, a row after another (the tower's 224 x 224 view widened to 320 x 224, 8 black rows
 *                          above and below)
 * X002 loads the first BPREP_CODE_BYTES (the overlay and its table) at BPREP_BASE and calls the entry with the active
 * bank and the file's id; the overlay loads the bank's picture into BPREP_BUF. The table names a picture for each bank
 * (S3 0, S1 1, S2 2, the PD 3): the builder makes one file per scenario directory (the Standalones' roots, the all-in-
 * one's three directories), so a picture per battle can follow later (the user, BP12: "it should be a consideration in
 * the structure (selecting images to build into the game for backdrops)"). 0xFF: no picture (BP13: without the S1 disc,
 * until the user's film clips): the screen shows the back screen's black.
 *
 * When (13 Dec 2026, the owner: the screens "should come right before the battle transition itself, after every scene
 * before it is done"): no longer in X002's battle load but in X007's x007_battle, after the battle's own opening (header
 * slot 4: the pre-fight conversation of S1 101-106, 112, 124-126, S2 202-204, 209, 214, 215, 222, S3 305, 307, 309, 314,
 * 317, 318, 323) and right before the deployment (X019 read, X012 export 8) and the map's fade-in. X002 arms it at the
 * battle's load (BPREP_ARMED below), as it chose the battle before: a fresh battle, after a field scene or with
 * BATTLE_PREP_PARTS 0 / 2. X007 runs it when the battle is fresh (flag 0x109 clear) and no held battle's continuation
 * (x039_split_begin), Start is not held (BP6) and the force outnumbers the battle's slots (bprep_wanted, counted after the
 * opening, which may change the force).
 *
 * Memory there (the battle set in, the screen black, the opening's X022 gone): the overlay and its state over X012's tail
 * 0x06078000-0x0607FFFF (X007 reads X012, file 0x1CE, back after the call: the engine's own cutscenes read it back the same
 * way), its picture and the FACE32 file in X013's place 0x06080000 into X014's (to 0x06092E00), a face or an icon
 * decompressed at 0x0609F000 in X015's, ITEM_CG at 0x002E0000 (X014's backdrop scratch, dead once the backdrop is in
 * VRAM). VDP2: NBG0 as a 512 x 256 bitmap of 256 colours in bank B1 with palette 5 (CRAM 0x25F00A00), the battle's own
 * backdrop (X014 export 64, x014_backdrop_load, writes the whole of B1 and that palette at every battle's start, before
 * slot 4; x014_backdrop_layer sets the same mode). So the overlay, as it leaves after a screen, reads X013, X014 and X015
 * back (files 0x1CF-0x1D1, as X007 itself does after its menus' overlays and the combat scenes' heap) and redoes X014's
 * exports 62, 63 and 64 as x007_battle did (bprep.c battle_back): B1, palette 5 and the scratch as they were; the map
 * file (0x00290000, read before slot 4) is read again when it reaches into 0x002E0000 (S3's DAIDAI.MPD, battle 90, to
 * 0x002F3858), whose tail ITEM_CG and the backdrop's scratch cover. The map's models, its
 * textures, the units' objects and X003's windows are made after this by X007's map set-up (x007_map_return), so the
 * screen's VDP1 textures (freed) and X003 set-up leave nothing behind */
#ifndef BATTLE_PREP_H
#define BATTLE_PREP_H

#ifndef BPREP_FILE
#define BPREP_FILE          0               /* the file's id on the image: the builder names it (-DBPREP_FILE=N); 0 none */
#endif
#define BPREP_BASE          0x06078000      /* the overlay (the field's overlay slot) */
#define BPREP_CODE_BYTES    0x4000          /* what X002 loads: the overlay and its table (step 2: 0x1000 -> 0x3000; step
                                               4: -> 0x4000, the state then from 0x0607C000) */
#define BPREP_TABLE_OFS     (BPREP_CODE_BYTES - 0x100)
#define BPREP_TABLE         (BPREP_BASE + BPREP_TABLE_OFS)
#define BPREP_MAGIC         0x42505250u     /* 'BPRP' */
#define BPREP_VERSION       3               /* 2 (round 47): the Yes / No icons and the story's locks; 3 (2 Dec 2026): film_n */
#define BPREP_PICS_MAX      8
#define BPREP_NONE          0xFF
#define BPREP_LOCKS_MAX     20              /* the table's room for lock entries (6 bytes each; the most used is S2's 15) */
#define BPREP_FILM_MAP_MAX  40              /* the table's room for the film frame map (BP21: one byte a battle id) */

#define BPREP_BUF           0x06080000      /* the picture as read (X013's place) */
#define BPREP_PIC_W         320
#define BPREP_PIC_H         240
#define BPREP_PIC_COLOURS   256
#define BPREP_PIC_BYTES     (2 * BPREP_PIC_COLOURS + BPREP_PIC_W * BPREP_PIC_H)    /* 77,312 */
#define BPREP_PIC_STRIDE    77824           /* a picture's room on the disc: BPREP_PIC_BYTES to the next sector (38 sectors) */

/* The film backgrounds (2 Dec 2026, sheet BP20 / BP21; PROVISIONAL, the recommended answers, one line each to change).
 * Without the Scenario 1 disc the builder puts stills of the scenario's own intro film in its file in place of the Lookover
 * view (tools/decomp/bprep_build.py FILM_FRAMES): the table's film_n of them, each BPREP_PIC_STRIDE after the one before.
 * BP20 when: 0 A only when the builder has no Scenario 1 disc, 1 B always (a builder option, C, is the user's to decide).
 * BP21 which: 0 A the frame is the battle's number modulo the count (the same order every play, nothing stored),
 * 1 B the first frame only (the builder keeps one picture) */
#define BPREP_FILM_WHEN     0
#define BPREP_FILM_PICK     0
#define BPREP_VRAM          0x25E60000      /* VDP2 bank B1: NBG0's bitmap, 512 bytes a row */
#define BPREP_VRAM_ROW      512
#define BPREP_PALETTE       5               /* BMPNA's palette: colours 0x500-0x5FF */
#define BPREP_CRAM          (0x25F00000 + 2 * 0x100 * BPREP_PALETTE)
#define BPREP_FADE_MODE     115             /* the layers the fades act on (X002's own fades: 0x73) */
#define BPREP_FADE_FRAMES   16              /* each fade, in and out */

typedef struct {
    u32 magic;                              /* BPREP_MAGIC */
    u16 version;                            /* BPREP_VERSION */
    u8 n;                                   /* pictures */
    u8 pad;
    u8 bank_pic[4];                         /* the picture of bank 0-3, BPREP_NONE none */
    u8 film_n;                              /* version 3: film frames: 0 none, else pic[0] is the first of film_n, each BPREP_PIC_STRIDE on */
    u8 film_first, film_len;                /* version 3: the battle ids film_map covers: film_first .. film_first + film_len - 1 (0: none) */
    u8 reserved;
    struct { u32 offset, bytes; } pic[BPREP_PICS_MAX];      /* in the file; offset a sector's */
    /* version 2 (round 47, BPS5 B): X021's Yes / No question icons as the builder copied them from the player's S3 disc
     * (X021.BIN's word-LZSS stream at 0x0606CFA0: four 32 x 24 8-bit pictures, yes, yes lit, no, no lit), in the
     * overlay's part of the file (offset from its start, 0: none) */
    u16 yn_offset, yn_bytes;
    /* BPS8 A: the story's locks of this file's scenario (Work/tmp/bprep2/out/bp2_list.md, the user's "A)") */
    u8 nlocks, pad2;
    struct { u8 battle, kind, id, limit; u16 flag; } lock[BPREP_LOCKS_MAX];   /* kind BPREP_LOCK_*; id the character;
                                                       limit: the battle's limit instead of its table's (0 keep); flag:
                                                       the entry holds only while this story flag is clear (bit 15: set),
                                                       0xFFFF always */
    u8 film_map[BPREP_FILM_MAP_MAX];        /* version 3 (BP21): the film frame of battle film_first + i (the builder's bprep_film_picks.csv;
                                               the sheet's choice, else the default: the id modulo film_n); >= film_n: the default */
} BprepTable;

#define BPREP_LOCK_SKIP     1               /* no screen for this battle (with "Always" its fixed roster: bprep.c prison_roster) */
#define BPREP_LOCK_OUT      2               /* the member is kept out: faded, refused */
#define BPREP_LOCK_IN       3               /* the member fights: chosen and locked (added when not in the force) */
#define BPREP_LOCK_GUEST    4               /* as IN, but the battle's own code places the member off the table's slots
                                               after X012's deployment (S2 47's Zero at (31, 22), measured with the screen
                                               skipped): one more than the table's limit, and last in the pick order so
                                               the table's slots go to the others, as the game's id order has it */
#define BPREP_FLAG_ANY      0xFFFF
#define BPREP_FLAG_SET      0x8000

/* the entry (the overlay's first word): (the active bank, the file's id) */
#define BPREP_ENTRY         CALLF(BPREP_BASE, void, (u32, s32))

/* (13 Dec 2026) X002 arms the screen at a battle's load by writing this in BPREP_PICKS's first word (else 0: the pick list
 * cleared, as before); X007's x007_battle takes it (clears the word) after the battle's opening and runs the screen then.
 * Never BPREP_PICKS_MAGIC, so X012's deployment never takes it for a pick list */
#define BPREP_ARMED         0x4241          /* 'BA' */
/* the battle set's modules the screen's memory covers (x002_main's battle set, X007's own reads): X012 under the overlay,
 * X013-X015 under its picture, its faces and BUF */
#define BPREP_X012_FILE     0x1CE
#define BPREP_X012_BASE     0x06070000

/* BP22 (the user, round 42: the order members are picked in decides their starting cells): the screen's pick list, resident
 * from the screen to X012's deployment of the same battle (docs/RAM_SLACK.md; 44 bytes of the free run above X005's object
 * pool since 9 Dec 2026, round 99 BPR5: room for every deployment slot of every battle, 36 in the three-force ones). +0 u16
 * BPREP_PICKS_MAGIC, then from +2 one record for each placement table whose screen wrote one: u8 the table, u8 n, n ids (the
 * records end at a table byte 0 or at the area's end; the battle id the list once held at +2 is gone, nothing read it). X002 clears the magic at every battle's load (13 Dec 2026: BPREP_ARMED or 0
 * there; X007 clears it before the screen), the overlay writes it only
 * when the choice or its order differs from the force the game would deploy, and x012_deploy_members (0x06074CD0) puts
 * those members first, in that order, in the list it fills the table's slots from */
#define BPREP_PICKS         0x060FC460
#define BPREP_PICKS_MAGIC   0x4250          /* 'BP' */
#define BPREP_PICKS_AREA    42              /* the records from +2 (to 0x060FC48B; the Scene Re-read Skip's table starts at 0x060FC48C) */
#define BPREP_PICKS_MAX     36              /* the ids of all the records together: every deployment slot of the biggest battles (the three-force
                                               ones, 3 x 12; measured over the four scenarios' placement tables, 9 Dec 2026). With the three records'
                                               two bytes each that is exactly the area: no end byte, the bound ends the list */

/* (13 Dec 2026, the owner: the screen "should include them up to the 12 limit") a member who joins while the active force is
 * full (X002 export 23: 12 active, members at 0 HP counted, or OPT_RESERVES_ALWAYS's limit) goes to the reserve; with the
 * screen built X002 marks them with this value in record +0x98 (the battle group: x012_battle_deploy clears it for
 * characters 0-59 at every battle's start and sets it for those it deploys; read elsewhere only against game state +0x101,
 * the fronts 3 and 4, 0 (bank_key_record) and the monsters' bit 7). So the mark means "joined since the last battle's
 * deployment", when the remembered force (the nibbles' reserve bits: force_write, X012's leftovers) was last saved; bprep.c
 * force_read fills the room its opening choice leaves with them. A character already in a battle group (+0x98 not 0, a guest
 * on the field) is left unmarked while the battle's fight runs (BPREP_LIVE below), as the mark would take them out of their
 * group's turns. Not 1-4 (the tables), below 0x80.
 * (14 Dec 2026, R5 check 7, S1 battle 3: Hayward) +0x98 keeps the last deployment's group until the next one, so before then it
 * was no sign of a guest on the field: Hayward, battle 2's guest, joins in its victory scene (header slot 9, after the result)
 * with +0x98 1 and went unmarked; so did anyone joining in a field scene or a battle's opening whose +0x98 a past battle left */
#define BPREP_JOINED        0x7F
/* (14 Dec 2026) X007 writes this in BPREP_PICKS's first word while a battle's fight runs: from the map's fade-in after the
 * deployment (X012 has read the pick list then; a resumed battle the same) to the battle's result (x007_battle's done:,
 * before the victory, defeat and egress scenes); X002 clears it at a field scene's load. x002_force_join leaves a guest on the
 * field unmarked only then */
#define BPREP_LIVE          0x424C          /* 'BL' */
/* (14 Dec 2026) bprep_wanted's bank argument with this bit: no question asked, the joiners filled in instead (X007 when no screen
 * opens: bprep_wanted below) */
#define BPREP_FILL          0x100

/* The battles that have an entry in a scenario's lock table (tools/decomp/bprep_build.py _locks; the builder stops when one is
 * missing here): X002 reads the overlay for these whatever the counts, as the locks can add a member who fights or lower the
 * limit. Bank 1 is S1, 2 is S2, 0 is S3 (none). The two ranges cover the locked battles (S1 25, 28; S2 47, 51, 54-58, 61, 63, 68) and a few without
 * locks, which the overlay then sorts out by the count: plain range compares, and S3's two several-force battles (108, 109: BP9, the
 * overlay's screens for each force in turn; never now: BPREP_FINAL), as a list of single ids makes GCC test a bit mask,
 * which needs a variable shift (libgcc, not linked) */
#define BPREP_LOCKED(bank, b) (((bank) == 1 && (b) >= 25 && (b) <= 28) || ((bank) == 2 && (b) >= 47 && (b) <= 68) \
                               || ((bank) == 0 && (b) >= 108 && (b) <= 109))

/* BP6 (the user, round 42: "Before every battle except the final battle of S1 and S2, and before the tri-force battle of S3
 * (So Julian's force wouldn't get the prompt entering their penultimate battle, or their final battle)") and BP7 ("Have one
 * version that skips the two part battles you've listed, another that skips none, and the default that skips just the final
 * battle ones"; the user's own words for round 42's BP8: "I think some of those are already mentioned to be skipped (128
 * and 228)"): the final battles, in the scenario's own numbering (the scene table's battle id, game state +0x18): S1 28 and 29
 * (X1BTL128 and 129, The Titan of Aspia, two parts), S2 68 and 69 (X1BTL228 Anafect West Plains with its second front, and
 * 229 Edmund's camp, S2's final battle in docs/S2_BATTLE_RULES.md), S3 108 and 109 (X1BTL328, the three-force battle, and
 * 329, Julian's penultimate and final). They never have a screen (round 99, BPR2 B, whatever OPT_BATTLE_PREP_PARTS says). Range compares only (see BPREP_LOCKED) */
#define BPREP_FINAL(bank, b) (((bank) == 1 && (b) >= 28 && (b) <= 29) || ((bank) == 2 && (b) >= 68 && (b) <= 69) \
                              || ((bank) == 0 && (b) >= 108 && (b) <= 109))

/* BP7: "Skip the ruins/trials dungeons, they only have it at the start": the floors after a dungeon's first never have the
 * screen (whatever the setting): S2's Ruins (X1BTL230 and 237: battle ids 70-79, the first floor 70) and S3's Ruins of the
 * Wise (X1BTL330-339: 110-119, the first 110). Each floor is entered from the one before with no scene between, which a
 * battle's end leading straight into a battle shows (x002_main's `set`) */
#define BPREP_DUNGEON(bank, b) (((bank) == 2 && (b) >= 71 && (b) <= 79) || ((bank) == 0 && (b) >= 111 && (b) <= 119))

/* OPT_BATTLE_PREP_PARTS 2, "Always" (the user, 12 Dec 2026: "add one additional setting for the Prep Screen - 'Always', wherein it
 * appears before every single battle with no exceptions"): none of the rules that keep the screen away hold: not the final
 * battles', the dungeons' floors', the second parts', the story's BPREP_LOCK_SKIP nor the count below. A battle resumed part-way
 * (flag 0x109, a split battle's continuation) is no new battle, and Start held still skips the screen */
#define BPREP_ALWAYS        (OPT(BATTLE_PREP_PARTS) == 2)

/* The rule for when the screen opens (round 54, the user: "the battle screen should only load when there are more members in
 * the force than there are deployment slots"): the members who could be deployed (the force's, active or in the reserve, with
 * HP, the story's locks counted: bprep.c force_read) must outnumber the battle's slots. X007 does not read the overlay when
 * the force has no more members than slots (x007_bprep_wanted, 13 Dec 2026: X002's until then); the slots are the same count in both. The slots as X012 counts them: the force's table
 * (x012_table 0x06075F88's own index: battle ids above 109 use only this force's table; table 5 in place of the active one
 * while flag 0x244 is set, x012_table_index): the force member slots (code -1) with a cell (x not -1), those
 * x012_deploy_members fills. 0 when there is none */
static inline s32 bprep_slots_for(s32 g, s32 b, s32 gact)   /* (b: the battle id (state +0x18), gact: the state's active force (+0x102), both as the caller already has them) */
{
    u32 *p = *(u32 **)MEM32(0x0605E024);
    s32 k = g, act = 0, i, n = 0;
    u8 *t, *sl;
    if (b > 109) act = gact;
    else
        for (i = 0; i <= 3; i++)
            if (p[i]) {
                act = i + 1;
                break;
            }
    if (k == act && CALLF(0x0602A090, s32, (u32))(0x244)) k = 5;
    t = (u8 *)p[k - 1];
    if (!t) return 0;
    for (i = 0; i < MEMS16(t); i++) {
        sl = t + i * 52 + 10;
        if (MEMS16(sl) == -1 && MEMS16(sl + 2) != -1) n++;
    }
    return n;
}

static inline s32 bprep_slots(s32 g)
{
    u8 *gs = (u8 *)MEM32(0x0602A054);
    return bprep_slots_for(g, MEMS16(gs + 0x18), gs[0x102]);
}

#define BPREP_AT_WANTED     0x060C3EF8      /* X039's x039_bprep_wanted (tools/decomp/x039_map.json holds it) */
#ifdef BPREP_DEFINE_WANTED
/* OPT_BATTLE_PREP, round 54 (the user: the screen "should only load when there are more members in the force than there
 * are deployment slots"): whether this battle's screen is read at all (X007's x007_bprep_wanted on the PC, X039's x039_bprep_wanted on
 * the Saturn; asked by X007 after the battle's opening since 13 Dec 2026, by X002 at the battle's load before). The bank's own PD picture, as before; the battles
 * with story locks (BPREP_LOCKED: a lock can add a member who fights or lower the limit) read the overlay, which counts
 * them exactly; otherwise the force's members (active and reserve, all of them: their HP is not looked at here, which
 * the overlay counts) must outnumber the battle's slots (bprep_slots, as X012 counts them), else nothing is read and the
 * battle starts as with the switch off. No force: the overlay would return as well.
 * BPREP_FILL in bank (14 Dec 2026, R5 check 7; the owner's BP1 A, 13 Dec 2026: members who join while the force is full are
 * included up to the 12 limit, and wait in the list only when the remembered force already fills the battle): X007 asks this
 * when no screen opens for the battle (the force fits its places, or Start held, a final battle, a dungeon's later floor; not
 * a held battle's continuation). When the whole force fits the battle's places, the members who joined a full force since the
 * last deployment (X002 export 23 put them in the reserve and marked them, BPREP_JOINED) and have HP are made active, as the
 * screen's opening choice takes them (bprep.c force_read), so X012's deployment places them. Not with front mode 2 (S1's and
 * S2 68's second front fights with the bench, x012_deploy_members). Returns 0 */
static inline __attribute__((always_inline)) s32 bprep_wanted(u32 bank)
{
    u8 *gs = (u8 *)MEM32(0x0602A054);
    s32 g = gs[0x102], b = MEMS16(gs + 0x18), n, id;
    u8 *r;
    if (!(bank & BPREP_FILL)) {
        if (BPREP_ALWAYS) return g >= 1 && g <= 4;
        /* BP6 / BP7: the dungeons' floors after the first and the final battles never have the screen (round 99, BPR2 B: the
         * setting "none" no longer opens it before finals) */
        if (BPREP_DUNGEON(bank & 3, b) || BPREP_FINAL(bank & 3, b)) return 0;
        if ((bank & 3) == 3 || BPREP_LOCKED(bank & 3, b)) return 1;
    }
    if (g < 1 || g > 4) return 0;
    s32 slots = bprep_slots_for(g, b, g);
    n = CALLF(0x0602A0F0, s32, (s32, s16 *))(0, 0);                    /* (X002 export 20, x002_members) */
    if (!(bank & BPREP_FILL)) return n > slots;
    if (gs[0x103] != 2 && n <= slots)
        for (id = 0; id <= 59; id++) {
            r = CALLF(0x0602A084, u8 *, (s32))(id);                         /* (export 11, x002_record) */
            if (r[0x98] == BPREP_JOINED && MEMS16(r + 0x82) > 0
                && CALLF(0x0602A0FC, u32, (u32))(id * 4) == (u32)(g | 8))   /* (export 21, x002_nibble: in the reserve) */
                CALLF(0x0602A108, s32, (u32, u32))(id * 4, g);              /* (export 22, x002_nibble_set: active) */
        }
    return 0;
}
#endif

#endif
