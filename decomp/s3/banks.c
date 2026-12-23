/* The scenario layer (include/banks.h, docs/SCENARIO_BANKS.md): the active bank, the switch between banks, the
 * chronological cut's transitions, each force's gold and storage, and the ported S1/S2/PD scene C's file loads and
 * force lists, which SF3X served from cartridge RAM.
 *
 * Behind OPT_SCENARIO_BANKS (off in every profile). Its own file, linked at BANK_LAYER_ADDR (1ST's old directory
 * table, the no-cartridge target: the doc's section 8) by tools/decomp/banks_build.py `layer`, which also writes
 * banks_map.h, the addresses the engine's and the scenes' builds name it by. X002's main loop loads it at its start
 * (BANK_LAYER_FILE) and calls bank_reset(). Original code it calls is named by its address, as in the modules' C. */
#define BANKS_SELF
#include "sf3.h"
#include "banks.h"
#include "campsel.h"        /* CAMPSEL_IMPORT (bank_new_game) */
#include "wide_units.h"     /* WIDE_UNITS_CLEAR: the wide ids' unit planes with the records cleared (bank_new_game) */
#include "char_ext.h"       /* CHX_CLEAR_CALL: the Extended characters' records cleared with the 60 (bank_new_game) */
#include "split.h"          /* (BANK_SYNC) SPLIT_RST: the waterfall's restart copy, cleared at a new game and a load */
#include "sync_fast.h"      /* (BANK_SYNC) the waterfall's faster switches: the W1 fix (bank_transition) */

#if OPT_SCENARIO_BANKS

/* ---- the engine it works with ------------------------------------------------------------------------------- */

#define GS                  ((u8 *)MEM32(0x0602A054))           /* the game state */
#define GS_SCENE            MEMS16((u32)GS + 0x10)
#define GS_ENTRY            MEMS16((u32)GS + 0x12)
#define FLAGS               ((u8 *)BANK_FLAGS_ADDR)
#define DEPOT               ((u8 *)BANK_DEPOT_ADDR)
#define SCENE_TABLE_PTR     MEM32(0x06030260)                   /* X002 reads its scene rows through this */
#define S3_SCENE_TABLE      0x0602F7D0                          /* X002's own 169 rows */
#define LAST_AREA           MEMS32(0x060303DC)                  /* X002: the area of the scene before (-1: none) */
#define PREFETCHED          MEMS32(0x0603665C)                  /* X002: the scene whose files export 1 prefetched */
#define FORCE_NIBBLE_BYTES  30                                  /* flags 0x000-0x0EF: characters 0-59 */
#define NAME_BYTES          15                                  /* a record's name: +0..+14 (X033 export 0) */
#define REC_BYTES           0xB0                                /* a character's record (X002 export 11) */
#define GOLD_MAX            999999                              /* X023's limit */
#define ITEM_KINDS          (BANK_ITEM_LAST + 1)                /* X002's counts: items 0-299 and the scenarios' own 300-317 */
#define X033_BASE           0x06078000                          /* X033's export 0 is its first slot */
#define LOAD_SLOT(k)        (0x060237E4 + (k) * 12)             /* 1ST's load slots: +0 file id, +4 sectors left,
                                                                 * +8 the GFS handle */
#define LOAD_BUSY           MEM32(0x06021548)                   /* 1ST's loader busy: its load job (the frame
                                                                 * interrupt) keeps out of GFS while it is set */

#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20 */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11 */
#define x002_force_join     CALLF(0x0602A114, s32, (s32))          /* export 23 */
#define x002_portrait       CALLF(0x0602A324, s32, (s32))          /* export 67: an actor's portrait id */
#define x002_count          CALLF(0x0602C140, s32, (u8 *, s32))    /* an item's count in a counts table */
#define x002_count_set      CALLF(0x0602C1A0, s32, (u8 *, s32, s32))  /* set, clamped to 9 or 99 (-1 then) */
#define x003_msg_window     CALLF(0x060368A8, s32, (s32, s32, s32, s32))   /* export 14 */
#define x003_print_number   CALLF(0x060368E4, s32, (s32, s32, s32, s32, s32))  /* export 19 */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23 */
#define x003_windows_close  CALLF(0x060369D4, s32, (void))         /* export 39 */
#define map_object          CALLF(0x0605450C, u8 *, (s32))         /* X007 / X008 export 1 */
#define x008_icon_show      CALLF(0x0605A510, s32, (s32, s32, s32, s32, s32))
#define x039_voice          CALLF(0x060C0100, s32, (s32, s32))     /* X039 export 0: a voice clip (id, sector) */
#define fs_dir_change       CALLF(FN1ST(0x06019914), s32, (s32, const u32 *))  /* GFS: a directory read in */
#define fs_dirtab_set       CALLF(FN1ST(0x060199BC), s32, (const u32 *))       /* GFS: the table registered */
#define gfs_close           CALLF(FN1ST(0x06019C98), void, (s32))
#define gfs_stop            CALLF(FN1ST(0x0601A344), void, (s32))   /* a file's reading stopped */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), void, (s32))
#define s1st_sound_wait     CALLF(FN1ST(0x0601276C), void, (void))
#define s1st_sound          CALLF(FN1ST(0x060128E8), void, (s32))
#define s1st_tex_free       CALLF(FN1ST(0x060139F8), s32, (u32))
#define s1st_load_cb        CALLF(FN1ST(0x06012238), s32, (s32, u32, s32, s32, u32, u32))
#define s1st_load_cb_file   CALLF(FN1ST(0x0601249C), s32, (s32, u32, u32, u32))
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), s32, (s32, u32))
#define s1st_load_part      CALLF(FN1ST(0x060124DC), s32, (s32, u32, s32, s32))
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))

/* each bank file's id on this disc, 0 = none (the builder sets them: bank 0 without a file runs on the engine's own
 * tables) */
#ifndef BANK_FILE_S3
#define BANK_FILE_S3        0
#endif
#ifndef BANK_FILE_S1
#define BANK_FILE_S1        0
#endif
#ifndef BANK_FILE_S2
#define BANK_FILE_S2        0
#endif
#ifndef BANK_FILE_PD
#define BANK_FILE_PD        0
#endif
/* the bank the game boots into (bank_reset), and the one a save without a campaign block and with no scenario's version
 * word reads into (bank_after_load): S3's for every image on the S3 disc. The Premium Disc Standalone
 * (docs/PD_STANDALONE.md; banks_build.py --scenario PD) has no bank 0 rows to boot from (S3's boot rows are S3 files)
 * and boots into the PD's bank, as the PD boots into its own Mode Select (provisional, the doc's question 8.2; its
 * saves are question 8.4) */
#ifndef BANK_BOOT
#define BANK_BOOT           BANK_S3
#endif
/* the bank a save with S3's version word (0xF33x) and no campaign block reads into: BANK_BOOT, but on the Definitive
 * Standalones S1 and S2 their own bank (banks_build.py layer), whose games write S3's word since 18 Nov 2026 (the
 * templates' x-decided: a single-scenario edition uses S3's save layout and version word) */
#ifndef BANK_SAVES
#define BANK_SAVES          BANK_BOOT
#endif
/* (23 Nov 2026) the all-in-one Definitive (banks_build.py with BANKS_ALL; docs/SCENARIO_BANKS.md section 17): S1's
 * and S2's banks in directories of their own beside S3's root (each bank file's `dir`: the idle load slots closed at a
 * directory change), and, without OPT_SAVE_UNIFIED (whose saves keep each scenario's word), a save with S3's version
 * word read into the bank its scenario byte names. 0 in every other build (their layer's code as before). The Campaign
 * select's choice reaches the layer through X002's new game (x002.c BANK_CHOICE_SCENE: S3's bank file's portals) */
#ifndef BANK_ALL
#define BANK_ALL            0
#endif
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))  /* until 1ST's load queue is empty */

/* the resident buffer: the largest bank's resident part, whole sectors (S2's 4: section 8; the builder sets it to the
 * largest bank on the disc, Complete S1's 3) */
#ifndef BANK_BUFFER_BYTES
#define BANK_BUFFER_BYTES   (4 * 2048)
#endif

/* (PWC1) the windows' palette made again from the active bank's chapter file: X032 export 11's own way after a file is read
 * (x032.c: the file's first 0x800 bytes to the load menu's buffer, X003 export 41 from them), turned by the live +0xF5 / +0xF6 / +0xF9 */
#define BANK_PALETTE_BUF    (BANK_PD_IMPORT ? 0x060970F0 : 0x06097040)
#define BANK_CHAPTER_IDS    ((const u32 *)0x060303CC)           /* X002 export 6's table: the chapter's file by +0xF4 & 3 */
#define bank_x003_palette   CALLF(0x060369EC, void, (u32))      /* X003 export 41: the windows' palette from a file */

static const u16 bank_file_ids[BANK_COUNT] = { BANK_FILE_S3, BANK_FILE_S1, BANK_FILE_S2, BANK_FILE_PD };

/* ---- the state ---------------------------------------------------------------------------------------------- */

/* the layer's first words: the magic X002 and 1ST test before calling it (BANK_LAYER_READY), the buffer's size */
__attribute__((section(".head"), used)) const u32 bank_layer_head[2] = { BANK_LAYER_MAGIC, BANK_BUFFER_BYTES };

BankCampaign bank_campaign;                                    /* saved with the game */
static u32 bank_buffer[BANK_BUFFER_BYTES / 4];                 /* the active bank's resident part */
static const BankFile *bank_block;                             /* 0: the engine's own tables (bank 0) */
#if BANK_COLOURS
static u8 bank_colour_due;                                     /* (PWC1) the windows' palette is to be made again (a bank switch changed +0xF5) */
#endif
static u32 bank_last;                                          /* bank << 16 | the scene that ran last; ~0 none */
static u32 bank_dir_now;                                       /* the directory GFS has: 0 the root */
static u32 bank_file_miss;                                     /* the last id the map didn't have (SF3X PORT_MISS) */
/* (30 Nov 2026) b + 1 when bank_enter's switch has just read bank b's block, directory and swaps (bank_scene_request clears it
 * before the portal's bank_enter): bank_new_game then skips its own bank_load_block (a second read of the root directory,
 * _BANKn and the bank's directory, 144-148 V-blanks at a new game). Any load clears it, a failed one leaves it 0 */
static u32 bank_fresh;
#if BANK_ALL && OPT_BANK_READ_SKIP
static u32 bank_boot_pass;                                     /* 1 inside bank_reset's block load (BANK_READ_SKIP) */
#endif
static u32 bank_armed;                                         /* a new game since the last save read */
static u32 bank_stale;                                         /* the swaps changed: X002 loads its module set again at
                                                                * the next scene (12 Nov 2026: a save read into a bank
                                                                * from S3's file menu kept S3's X022 and X008 resident:
                                                                * S2's priest showed an S3 face after Continue) */
static u16 bank_swapped[BANK_SWAPS_MAX];                       /* the engine files whose entries are swapped */
static u8 bank_swap_saved[BANK_SWAPS_MAX][12];                 /* their own entries */
static u32 bank_nswapped;

/* bit n (0-7) of a byte: SH-2 has no variable shift (GCC would call libgcc's, which 1ST doesn't carry) */
static const u8 bits8[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
#define BIT8(n)             bits8[(n) & 7]

static const u8 *at(u32 offset) { return offset && bank_block ? (const u8 *)bank_block + offset : 0; }

/* ---- the active bank's data --------------------------------------------------------------------------------- */

/* 1ST's load slots keep a file open by its id: one of the ids given, not being read, is closed (its id then means
 * another file). With the loader busy, as 1ST's own load calls (13 Nov 2026: the frame interrupt's load job entering
 * GFS in the middle of a close can wreck GFS's CD buffer partitions; options.h OPT_FIX_CD_STALL) */
static void slots_forget(const u16 *ids, u32 n)
{
    u32 k, i, s, h, busy = LOAD_BUSY;
    LOAD_BUSY = 1;
    for (k = 0; k < 8; k++) {
        s = LOAD_SLOT(k);
#if BANK_ALL
        if (ids) {                                          /* (no list: every slot, a directory change, its file half
                                                             * read too: below) */
#endif
        if (MEM32(s + 4)) continue;
        for (i = 0; i < n && ids[i] != MEM32(s); i++) ;
        if (i == n) continue;
#if BANK_ALL
        }
#endif
        h = MEM32(s + 8);
        if (h) { gfs_stop(h); gfs_close(h); }
        MEM32(s + 8) = 0;
        MEM32(s) = 0;
#if BANK_ALL
        /* (24 Nov 2026) a half-read file's slot (a directory change) is free again only with no sectors left: one closed
         * with them left counted as busy for good, and three such slots left S1's battle B4 five for its combat loads,
         * which stalled (sync_run, switch 7) */
        MEM32(s + 4) = 0;
#endif
    }
    LOAD_BUSY = busy;
}

/* the active bank's engine files (its swap list: X033, X022, ... builds with the bank's tables): each engine file's
 * directory entry in GFS's table becomes the bank's file's, so every loader (1ST's, GFS's own) reads the bank's
 * build by the engine's id; off: the saved entries back */
static void bank_swaps(u32 on)
{
    u8 *dir = (u8 *)BANK_DIR_NOW;                           /* work RAM-L or the cartridge (banks.h) */
    const u16 *p = on && bank_block ? (const u16 *)at(bank_block->swaps_at) : 0;
    u32 k, j, n;
    for (k = 0; k < bank_nswapped; k++)
        for (j = 0; j < 12; j++) dir[bank_swapped[k] * 12 + j] = bank_swap_saved[k][j];
    slots_forget(bank_swapped, bank_nswapped);
    bank_nswapped = 0;
    n = p ? bank_block->swaps : 0;
    for (k = 0; k < n && k < BANK_SWAPS_MAX; k++, p += 2) {
        if (p[0] >= BANK_DIR_COUNT || p[1] >= BANK_DIR_COUNT) continue;   /* (the table's size: 1ST's, banks.h) */
        for (j = 0; j < 12; j++) {
            bank_swap_saved[bank_nswapped][j] = dir[p[0] * 12 + j];
            dir[p[0] * 12 + j] = dir[p[1] * 12 + j];
        }
        bank_swapped[bank_nswapped++] = p[0];
    }
    slots_forget(bank_swapped, bank_nswapped);
    bank_stale = 1;
}

/* GFS's table as the bank's directory has it: '..' first (up), then into dir (0: none); fs_dirtab_set then takes the table
 * in place (BANK_DIR_NOW), which also counts its entries from the end entry. With the loader busy (slots_forget) */
static void dirtab_go(u32 up, u32 dir)
{
    static u32 desc[3];                                    /* GFS keeps the descriptor's address */
    u32 busy = LOAD_BUSY;
    LOAD_BUSY = 1;
    desc[0] = 0;
    desc[1] = BANK_DIR_COUNT;
    desc[2] = BANK_DIR_NOW;
    if (up) fs_dir_change(1, desc);
    if (dir) fs_dir_change(dir, desc);
    fs_dirtab_set(desc);
    LOAD_BUSY = busy;
}

/* GFS's directory for bank file f: the root, or the bank's own directory (the root's S3 files first, so the engine's
 * file ids stay the same, then the bank's: section 4). Back to the root through the directory's parent entry (1) */
#if !BANK_ALL
static void bank_directory(u32 dir)
{
    if (dir == bank_dir_now) return;
#if BANK_ALL
    /* (the all-in-one) the reads queued before (a field's prefetch) done, then every idle load slot closed: a slot keeps
     * its file open by its id, which in the other directory is another file, and its GFS handle (GFS has 9, 1ST's 8
     * slots can hold 8): with the slots full after a field's loads the directory's own open failed and the table stayed
     * the root's (the debug warp from S1's field into S2's battle: the swaps written into the root's table) */
    s1st_load_wait();
    /* (24 Nov 2026, the Synchronology's switch at a field's exit) a slot whose file is half read is closed too (sectors
     * left, +4: the scene's part reads keep the file open for its next part; the queue is empty, so no load is under
     * way): at S2's exit 48 -> 49 three such slots stayed open (files 1472, 563, 1373, unchanged for 1,500 frames), the
     * open of '..' failed, the table stayed S2's, and the bank files read by their root ids were S2's own (_BANK2,
     * _S2X033). The old scene's files are of no use after the switch (X002 loads the new bank's) */
    slots_forget(0, 0);
#endif
    dirtab_go(bank_dir_now != 0, dir);
    bank_dir_now = dir;
}
#endif

#if BANK_ALL
/* (1 Dec 2026, bank-dir-in-bank) A switch out of a subdirectory used to read the root directory (GFS's '..': 28 sectors),
 * the bank file by its root id, and the bank's directory (33-35 sectors): 1.7 s on a Synchronology switch, 53 of them. The
 * bank file now carries its directory's table, 12-byte GFS entries as the iterator packs them (the builder's bake_dirs;
 * head dirtab_at, dirtab_n): one file read, the table straight into GFS's. The bank file's id is the root's, which the
 * subdirectory's table names otherwise: its entry is overwritten with the root's own (saved while the root's table was in
 * place, bank_root_save) for the one read. A file without the table (dirtab_n 0) is no bank file. */
#define TAB_ENT(i)          ((u32 *)BANK_DIR_NOW + (i) * 3)
static u32 bank_root_ent[BANK_COUNT][3];                       /* the root's entries of the bank files */

static void ent_copy(u32 *d, const u32 *s)
{
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
}

/* the root's table is in place: the bank files' entries kept */
static void bank_root_save(void)
{
    u32 b;
    u32 *dir = TAB_ENT(0);
    for (b = 0; b < BANK_COUNT; b++)
        if (bank_file_ids[b]) ent_copy(bank_root_ent[b], dir + bank_file_ids[b] * 3);
}
#endif

/* the bank's resident part into the buffer, its swaps, X002's scene table pointer, the directory; -1 for a bank whose
 * file is missing or doesn't fit */
static s32 bank_load_block(u32 b)
{
    const BankFile *f = (const BankFile *)bank_buffer;
    u32 id = bank_file_ids[b];
    bank_fresh = 0;
    bank_swaps(0);
    bank_block = 0;
    if (id) {
#if BANK_ALL
        if (bank_dir_now == 0) bank_root_save();
        s1st_load_wait();
        slots_forget(0, 0);                                  /* no slot keeps a file open by an id that is about to mean another */
        ent_copy(TAB_ENT(id), bank_root_ent[b]);            /* (in the root: its own) the bank file by its root id */
#else
        bank_directory(0);                                   /* bank files are in the root */
#endif
#if BANK_ALL && OPT_BANK_READ_SKIP
        /* (2 Dec 2026, BANK_READ_SKIP) the boot's call (bank_reset): the layer's file carries this bank's resident part in the buffer's
         * place (the builder's bank_prefill, after the table is baked): not read again when it is the bank's block, as it would be read */
        if (!(bank_boot_pass && f->magic == BANK_MAGIC && f->version == BANK_FILE_VERSION && f->bank == b
              && f->resident <= BANK_BUFFER_BYTES))
#endif
        s1st_load_at(id, (u32)bank_buffer, 0, BANK_BUFFER_BYTES);
        if (f->magic != BANK_MAGIC || f->version != BANK_FILE_VERSION || f->bank != b
            || f->resident > BANK_BUFFER_BYTES
#if BANK_ALL
            || f->dirtab_n == 0 || f->dirtab_n > BANK_DIR_COUNT
#endif
            )
            return -1;
        bank_block = f;
#if BANK_ALL
        /* (1 Dec 2026) the head's file closed before the table is read: a second read of the one open file, started within
         * the frame the first one ended, found GFS's access state still 1 (fs_read_start 0x0601A188 sets the new read's
         * range, fs_xfer_begin, only from state 0): the range stayed the head's 3 sectors, no sector came, and the first
         * switch out of a subdirectory (S2's exit 47 -> 48, into S1) hung on a black screen with the CD error shown. From
         * the root the read ended a frame later and the state was 0. A closed and opened file starts from 0 either way */
        slots_forget(0, 0);
#if OPT_BANK_READ_SKIP
        /* (2 Dec 2026, BANK_READ_SKIP) GFS holds the root's table (bank_dir_now 0: the root's table was read at the boot and every
         * swap is back, bank_swaps(0) above; the bank file's own entry is the root's again, ent_copy above) and this bank's is the
         * root's (dir 0): the baked table is that table, byte for byte (bake_dirs makes it from the image's root records, as GFS reads
         * them), so it is not read. Every other change (a switch out of a subdirectory, into one) reads it */
        if (!(bank_boot_pass && f->dir == 0 && bank_dir_now == 0))
#endif
        s1st_load_at(id, (u32)BANK_DIR_NOW, f->dirtab_at, f->dirtab_n * 12);   /* the directory's table, baked in */
        slots_forget(0, 0);
        dirtab_go(0, 0);
        bank_dir_now = f->dir;
#else
        bank_directory(f->dir);
#endif
        bank_swaps(1);
        bank_fresh = b + 1;
    } else if (b != BANK_S3) {
        return -1;
    }
    SCENE_TABLE_PTR = bank_block && bank_block->rows_at ? (u32)at(bank_block->rows_at) : S3_SCENE_TABLE;
    return 0;
}

u32 bank_current(void)
{
    return bank_campaign.bank;
}

const u8 *bank_rows(void)
{
    return bank_block ? at(bank_block->rows_at) : 0;
}

/* X002's per-front maps (0x06030264's 40-byte entries): the bank's, or 0 (and *count untouched) for the engine's */
const u8 *bank_fronts(u32 *count)
{
    const u8 *p = bank_block ? at(bank_block->fronts_at) : 0;
    if (!p) return 0;
    *count = *(const u16 *)p;
    return p + 4;
}

const u8 *bank_npc_faces(void)
{
    return bank_block ? at(bank_block->npc_faces_at) : 0;
}

/* the active bank's {u16 key, u16 value} pairs at the bank file offset in its block's word at FIELD (0xFFFF ends them): KEY's
 * value, else NONE. (22 Dec 2026, ptf1) bank_leader_face's and bank_actor_face's search, once: the room for the adviser's rule
 * below in the all-in-one's layer (48 bytes spare with the owner's plan); the two answer as before */
static __attribute__((noinline)) s32 bank_pair(u32 field, u32 key, s32 none)
{
    const u16 *p = bank_block ? (const u16 *)at(*(const u32 *)((const u8 *)bank_block + field)) : 0;
    for (; p && p[0] != 0xFFFF; p += 2)
        if (p[0] == key) return p[1];
    return none;
}

/* a face S3's tables name (the leader's portrait by force, X002 export 67) as the active bank numbers it.
 * (22 Dec 2026, ptf1: the owner saw Palsis's portrait for Benetram's lines in S1's battle 15) S3's X002 gives group 1's adviser
 * (actor 60) face 0xF6 whatever the battle; S1's own X002 (its export at 0x06029BA0) goes by the battle id (game state +0x18):
 * 23-90 Palsis (S1's face 0xBA, the file of S3's 0xF6), 1 and 16-22 Dantares (it goes on as actor 1: character 1's portrait),
 * every other id Benetram (S1's face 120, the file of S3's 0xB4: 2-15, above 90 for S1's 0x79-0x7B, 0 in the field). So in S1's
 * bank 0xF6 is mapped by that rule; the S1 bank's pairs then number 0xB4 and 0xF6 as S1 does (120 and 186). Here and not in X002,
 * whose region has no room for it in the all-in-one (ptf1's fit check: x002_portrait 48 bytes longer was not relinked). The S2
 * and PD banks keep S3's face: their own X002 give their group the same file (S2 0x0602B614: face 0xB4 = S3's 0xF0; the PD's
 * is S3's) */
u32 bank_leader_face(u32 s3_face)
{
    s32 b;
    if (s3_face == 0xF6 && bank_block && bank_block->source == BANK_S1) {
        b = MEMS16((u32)GS + 0x18);
        if ((u32)(b - 16) > 74 && b != 1) s3_face = 0xB4;      /* not 1 or 16-90: Benetram */
        else if (b < 23) return x002_portrait(1);           /* 1, 16-22: character 1's own (S1's code goes on with id 1) */
    }
    return bank_pair(__builtin_offsetof(BankFile, leader_faces_at), s3_face, s3_face);
}

s32 bank_actor_face(u32 actor)
{
    return bank_pair(__builtin_offsetof(BankFile, actor_faces_at), actor, -1);
}

/* ---- file ids ----------------------------------------------------------------------------------------------- */

/* (12 Dec 2026, the layer's room: OPT_SCENARIO_COLOURS made the all-in-one's layer 264 bytes too big) In the all-in-one S1's and S2's seven
 * wrappers are one set: a scene set's code runs only while its own bank is active, so the file id is mapped by the active bank's own map
 * (its `source`), which is what the set's own number asked for. S2's names are S1's entries (bank_port below; 15 Dec 2026: they were
 * aliases of S1's C wrappers) */
#ifdef PLATFORM_PC
/* (the PC has no such limit: its sets stay apart) */
#elif BANK_ALL && BANK_FILE_S1 && BANK_FILE_S2 && !defined(PLATFORM_PC)
#define BANK_SETS_SHARED    1
#else
#define BANK_SETS_SHARED    0
#endif

/* the map as runs (banks.h BankFile.map_at): the last run whose first id is <= id, by halves */
#ifdef PLATFORM_PC
u32 bank_file(u32 source, u32 id)
#elif BANK_SETS_SHARED
static __attribute__((used)) u32 bank_file_active(u32 id)  /* (used: called from bank_port's assembly alone, below) */
#else
u32 bank_file(u32 source, u32 id)
#endif
{
#ifdef PLATFORM_PC
    const u16 *m = bank_block && bank_block->source == source ? (const u16 *)at(bank_block->map_at) : 0;
#elif BANK_SETS_SHARED
    const u16 *m = bank_block ? (const u16 *)at(bank_block->map_at) : 0;
#else
    const u16 *m = bank_block && bank_block->source == source ? (const u16 *)at(bank_block->map_at) : 0;
#endif
    u32 lo = 0, hi, k;
    if (m && (hi = m[0]) != 0) {
        while (hi - lo > 1) {
            k = (lo + hi) >> 1;
            if (m[2 + 2 * k] <= id) lo = k; else hi = k;
        }
        if (m[2 + 2 * lo] <= id && m[3 + 2 * lo] != 0xFFFF) return m[3 + 2 * lo] + id - m[2 + 2 * lo];
    }
    bank_file_miss = id;
    return id;
}

u32 bank_swap_file(u32 id)
{
    u32 k;
    for (k = 0; k < bank_nswapped; k++)
        if (bank_swapped[k] == id) return ((const u16 *)at(bank_block->swaps_at))[2 * k + 1];
    return id;
}

/* the scene C's calls (banks.h): the loader's own arguments, the file id mapped from the scene set's numbering */
#define BANK_PORT_CALLS(set, SRC) \
s32 bank_##set##_file_load_cb(s32 id, u32 to, s32 off, s32 n, u32 cb, u32 arg) \
    { return s1st_load_cb(bank_file(SRC, id), to, off, n, cb, arg); } \
s32 bank_##set##_file_load_whole_cb(s32 id, u32 to, u32 cb, u32 arg) \
    { return s1st_load_cb_file(bank_file(SRC, id), to, cb, arg); } \
s32 bank_##set##_file_load(s32 id, u32 to) { return s1st_queue_load(bank_file(SRC, id), to); } \
s32 bank_##set##_file_load_part(s32 id, u32 to, s32 off, s32 n) \
    { return s1st_load_part(bank_file(SRC, id), to, off, n); } \
s32 bank_##set##_file_load_wait(s32 id, u32 to) { return s1st_load_file(bank_file(SRC, id), to); } \
s32 bank_##set##_file_load_part_wait(s32 id, u32 to, s32 off, s32 n) \
    { return s1st_load_at(bank_file(SRC, id), to, off, n); } \
s32 bank_##set##_voice_play(s32 id, s32 sector) { return x039_voice(bank_file(SRC, id), sector); }

/* (30 Nov 2026) A scene set whose bank has no file on this disc (BANK_FILE_<set> 0: S2's and the PD's in a Definitive S1,
 * S1's and the PD's in a Definitive S2 and in the all-in-one, whose bank files are S3's, S1's and S2's) has no scene code
 * to call these: its seven entry points (the stubs are at fixed places, banks_build.py STUBS) are one shared trap that
 * returns -1, not 7 wrappers of 260 bytes (the layer's room: 15,584 of 15,600 in the all-in-one with the Synchronology).
 * On PC BANK_FILE_<set> is the install's run-time id (pc_layer ID_MACROS), which an #if reads as 0: the PC always keeps the
 * calls (a set the install has no file for is never called). Never test an ID_MACROS name (BANK_FILE_*, CAMPSEL_FILE,
 * SPEC_BLOCK_FILE, MON_BANK_FILE, FILM_*) in an #if without PLATFORM_PC. */
s32 bank_absent(void) { return -1; }
#define BANK_PORT_ABSENT(set) s32 bank_##set##_file_load_cb() __attribute__((alias("bank_absent"))); s32 bank_##set##_file_load_whole_cb() __attribute__((alias("bank_absent"))); s32 bank_##set##_file_load() __attribute__((alias("bank_absent"))); s32 bank_##set##_file_load_part() __attribute__((alias("bank_absent"))); s32 bank_##set##_file_load_wait() __attribute__((alias("bank_absent"))); s32 bank_##set##_file_load_part_wait() __attribute__((alias("bank_absent"))); s32 bank_##set##_voice_play() __attribute__((alias("bank_absent")));

#ifdef PLATFORM_PC
BANK_PORT_CALLS(s1, BANK_S1)
#elif BANK_SETS_SHARED
/* (15 Dec 2026, the layer's room for the Campaign select's Scenario 2) the seven calls as one shared tail. Each entry (S1's and S2's
 * names of a call are one place) puts its loader's place in bank_port_fn in r1 and branches to bank_port,
 * which keeps r5-r7 and PR, maps the id (r4) by bank_file_active and jumps to the loader with the mapped id and the caller's other
 * arguments: r5-r7 as they came, the stack's (s1st_load_cb's cb and arg) where they were (r15 as at the entry), and PR the caller's,
 * so the loader returns to the scene's call. That is what each C wrapper of BANK_PORT_CALLS compiled to (r5-r7 kept in r8-r10 over
 * the same call, the same jump), in 90 bytes in place of 232 */
static const u32 bank_port_fn[7] __attribute__((used)) = { (u32)s1st_load_cb, (u32)s1st_load_cb_file, (u32)s1st_queue_load,
    (u32)s1st_load_part, (u32)s1st_load_file, (u32)s1st_load_at, (u32)x039_voice };
#define BANK_PORT_ENTRY(name, k) "\t.global\t_bank_s1_" name "\n\t.global\t_bank_s2_" name "\n_bank_s1_" name ":\n_bank_s2_" name ":\n" \
                                 "\tbra\t_bank_port\n\tmov\t#" #k ",r1\n"
__asm__("\t.text\n\t.align\t2\n"
        BANK_PORT_ENTRY("file_load_cb", 0)
        BANK_PORT_ENTRY("file_load_whole_cb", 4)
        BANK_PORT_ENTRY("file_load", 8)
        BANK_PORT_ENTRY("file_load_part", 12)
        BANK_PORT_ENTRY("file_load_wait", 16)
        BANK_PORT_ENTRY("file_load_part_wait", 20)
        "\t.global\t_bank_s1_voice_play\n\t.global\t_bank_s2_voice_play\n_bank_s1_voice_play:\n_bank_s2_voice_play:\n"
        "\tmov\t#24,r1\n"                                    /* (the last entry runs into the body) */
        "_bank_port:\n"
        "\tmov.l\tr5,@-r15\n\tmov.l\tr6,@-r15\n\tmov.l\tr7,@-r15\n\tsts.l\tpr,@-r15\n"
        "\tmov.l\t1f,r0\n\tmov.l\t@(r0,r1),r1\n"            /* the loader */
        "\tbsr\t_bank_file_active\n\tmov.l\tr1,@-r15\n"      /* (r4 the id) */
        "\tmov\tr0,r4\n"
        "\tmov.l\t@r15+,r1\n\tlds.l\t@r15+,pr\n\tmov.l\t@r15+,r7\n\tmov.l\t@r15+,r6\n"
        "\tjmp\t@r1\n\tmov.l\t@r15+,r5\n"
        "\t.align\t2\n1:\t.long\t_bank_port_fn\n");
#undef BANK_PORT_ENTRY
#elif BANK_FILE_S1 || defined(PLATFORM_PC)
BANK_PORT_CALLS(s1, BANK_S1)
#else
BANK_PORT_ABSENT(s1)
#endif
#ifdef PLATFORM_PC
BANK_PORT_CALLS(s2, BANK_S2)
#elif BANK_SETS_SHARED
/* (S2's names: bank_port's entries above) */
#elif BANK_FILE_S2 || defined(PLATFORM_PC)
BANK_PORT_CALLS(s2, BANK_S2)
#else
BANK_PORT_ABSENT(s2)
#endif
#if BANK_FILE_PD || defined(PLATFORM_PC)
BANK_PORT_CALLS(pd, BANK_PD)
#else
BANK_PORT_ABSENT(pd)
#endif

/* X002 export 20 into a 60-entry buffer: a full list has no end mark (with 60 or more members the original's end
 * mark lands past the buffer: SF3X enum_short, BUGS_AND_FIXES) */
s32 bank_force_list(s32 mode, s16 *out)
{
    s16 all[128];
    s32 n, k;
    if (!out) return x002_members(mode, 0);
    n = x002_members(mode, all);
    if (n > BANK_LIST_ROOM) n = BANK_LIST_ROOM;
    for (k = 0; k < n; k++) out[k] = all[k];
    if (n < BANK_LIST_ROOM) out[n] = -1;
    return n;
}

/* ---- S1's engine extras (banks.h; S1's code read from its disc, the engine addresses S3's as the port's xlate
 * numbers them) ----------------------------------------------------------------------------------------------- */

/* S1 X008 0x0605B5CC: a stat's new value beside its old one in a list window (the level-up and promotion panels): with
 * first 0 the list's header icon (3 at 40, 58, slot 5) and the column at 0xBE, else at 90; when now differs from was,
 * the number (3 digits) at the column - 8 and row x 15 + y, and an up (1) or down (2) arrow at the column, + 8 */
s32 bank_s1_x008_stat_pair(s32 list, s32 now, s32 was, s32 row, s32 first, s32 y)
{
    s32 col, arrow;
    if (!first) {
        x008_icon_show(list, 3, 40, 58, 5);
        col = 0xBE;
    } else {
        col = 90;
    }
    if (now == was) return 0;
    arrow = now > was ? 1 : 2;
    x003_print_number(now, 3, list, col - 8, row * 15 + y);
    return x008_icon_show(list, arrow, col, row * 15 + y + 8, row);
}

/* S1 X008 0x0605B700: the four textures of X008's table (S3 0x0605CC90) freed; 0 */
s32 bank_s1_x008_tex_free(void)
{
    const u32 *t = (const u32 *)0x0605CC90;
    s1st_tex_free(t[0]);
    s1st_tex_free(t[1]);
    s1st_tex_free(t[2]);
    s1st_tex_free(t[3]);
    return 0;
}

/* S1 X022 0x0607082C: a character joins: into the force, its class and name into the message (args 3 and 1), message
 * 0x38 + (how & 15) at 0xA0 x 120, the join jingle (how & 0x80: 0x103, else 0x107) waited for, two frames, the
 * windows closed */
void bank_s1_x022_join(s32 id, s32 how)
{
    u8 *r = x002_record(id);
    s32 big = how & 0x80;
    x002_force_join(id);
    x003_msg_arg_set(CLS_REC(r), 3);
    x003_msg_arg_set(id, 1);
    x003_msg_window((how & 15) + 0x38, 0xA0, 120, 1);
    s1st_sound(big ? 0x103 : 0x107);
    s1st_sound_wait();
    s1st_frame_wait(2);
    x003_windows_close();
}

/* S1 X022 0x0607140C: a unit's map sprite lit or not (its sprite object's +4 and +28: 0x42C and 0x1798, or 0x428 and
 * -1), for a sprite unit (map object +92 = 1) */
void bank_s1_x022_obj_lit(s32 id, s32 on)
{
    u8 *o = map_object(id), *s;
    if (!o || o[92] != 1) return;
    s = *(u8 **)(o + 88);
    if (on) {
        *(s16 *)(s + 4) = 0x42C;
        *(s16 *)(s + 28) = 0x1798;
    } else {
        *(s16 *)(s + 4) = 0x428;
        *(s16 *)(s + 28) = -1;
    }
}

/* S1's numbering of a scene's actors (banks.h): a bit per record of each of X008's four statics lists, set when the
 * placement left the record out (its condition failed); records past BANK_S1_RECORDS count as placed */
#define BANK_S1_RECORDS     176
static u8 bank_s1_out[4][BANK_S1_RECORDS / 8];

s32 bank_s1_numbering(void)
{
    return bank_block && bank_block->source == BANK_S1;
}

void bank_s1_leave_out(u32 list, u32 record, u32 left)
{
    u8 *b;
    if (list > 3 || record >= BANK_S1_RECORDS) return;
    b = &bank_s1_out[list][record >> 3];
    *b = left ? *b | BIT8(record) : *b & ~BIT8(record);
}

s32 bank_s1_left_out(u32 list, u32 record)
{
    return list <= 3 && record < BANK_S1_RECORDS && (bank_s1_out[list][record >> 3] & BIT8(record)) != 0;
}

/* the S1 port's stub: S1 calls with no S3 counterpart (tools/port's report) return 0 */
s32 bank_s1_zero(void)
{
    return 0;
}

/* ---- X007's battle reads (banks.h; the bank's battle block in its X007 build, BANK_BATTLE) --------------------- */

#define x002_group_counter  CALLF(0x0602A3B4, s32, (s32))          /* export 79 */
#define BATTLE_HAS(f)       (BANK_BATTLE->magic == BANK_BATTLE_MAGIC && (BANK_BATTLE->flags & (f)))

const u8 *bank_sound_pairs(void)
{
    if (BANK_BATTLE->magic == BANK_BATTLE_MAGIC && BANK_BATTLE->sounds_at) return (const u8 *)BANK_BATTLE->sounds_at;
    return (const u8 *)0x0605D6D4;
}

s32 bank_extra_monster(s32 k)
{
    return BATTLE_HAS(BANK_BT_NO_SETS) ? 0 : x002_group_counter(k);
}

/* front mode 2: S1's and S2's own X007 load the whole force's (S1's battle 28, S2's 68: S2 X007 0x06054D6E, list mode 0;
 * S2_BATTLE_RULES.md case E) */
s32 bank_sheet_members(s32 mode, s16 *list)
{
    if (mode <= 1) return x002_members(1, list);
    return BATTLE_HAS(BANK_BT_S1_RULES | BANK_BT_S2_RULES) ? x002_members(0, list) : 0;
}

/* S1's battles: a key character not deployed on the player's side (+0x98 0 or +0x97 not 0) reads as standing: a
 * record whose +0x82 (HP) is 1 (the checks read nothing else of it). S2's battles: every one but the leader (+0x100)
 * reads as standing, as S2's own X007 loses a battle by the leader alone (S2 X007 0x0605AE52, 0x0605A650): of S3's
 * keys 0, 20, 31 and 7, battle 69 can field 0 and 7 (S1's) as enemies (S2_BATTLE_RULES.md) */
static const s16 bank_standing[2] = { 1, 1 };

u8 *bank_key_record(s32 id)
{
    u8 *r = x002_record(id);
    if (BATTLE_HAS(BANK_BT_S1_RULES) && (!r[0x98] || r[0x97])) return (u8 *)bank_standing - 0x82;
    if (BATTLE_HAS(BANK_BT_S2_RULES) && id != GS[BANK_GS_LEADER]) return (u8 *)bank_standing - 0x82;
    return r;
}

/* (S1's ending, X1DREAM 4.3: bank_s1_complete_save stood in for SF3X's scene API 9, which the port had put in place of
 * X032 slot 9's call; retired 12 Nov 2026 with the port's patch: S1's own code calls X032 slot 9 again. Its stub slot
 * stays, a bare return: banks_build.py STUBS) */

/* (1ST's CD load queue stall, BUGS_AND_FIXES "S1 battle 1: Dantares's attack never loads": the layer's own watch,
 * bank_cd_stall, was retired 12 Nov 2026; the engine fix FIX_CD_STALL (options.h) in 1ST's load job does it for every build,
 * SCENARIO_BANKS.md 13.8.8. Its stub slot stays, a bare return: banks_build.py STUBS) */

/* ---- gold and storage per force ----------------------------------------------------------------------------- */

#ifdef PLATFORM_PC
/* (P1b A, 15 Dec 2026; x002.c PC_COUNTS) each store's depot has a count plane beside its 256 bytes (pc_sizes.h PC_STORE_COUNTS(s)), as
 * the live depot has (PC_SZ_DEPOT_COUNTS): 10 or more of an item without a rare byte, with 9 in the table; 0 for every other count */
_Static_assert(BANK_STORES <= PC_SZ_STORES_N, "a store without a count plane");
static void counts_copy(u8 *to, const u8 *from)
{
    u32 k;
    for (k = 0; k < PC_SZ_COUNTS_USED; k++) to[k] = from[k];
}
#endif

static void store_out(void)                                    /* the live values into the live store */
{
    BankStore *st = &bank_campaign.store[bank_campaign.live];
    u32 k;
    st->gold = MEM32((u32)GS + BANK_GS_GOLD);
    for (k = 0; k < 256; k++) st->depot[k] = DEPOT[k];
#ifdef PLATFORM_PC
    counts_copy(PC_STORE_COUNTS(bank_campaign.live & (BANK_STORES - 1)), (const u8 *)PC_SZ_DEPOT_COUNTS);
#endif
}

static u32 store_of(u32 force);

static void store_in(void)                                     /* the controlled force's store made the live values */
{
    u32 s = store_of(GS[BANK_GS_FORCE]), k;
    BankStore *st = &bank_campaign.store[s];
    MEM32((u32)GS + BANK_GS_GOLD) = st->gold;
    for (k = 0; k < 256; k++) DEPOT[k] = st->depot[k];
#ifdef PLATFORM_PC
    counts_copy((u8 *)PC_SZ_DEPOT_COUNTS, PC_STORE_COUNTS(s));
#endif
    bank_campaign.live = s;
}

static u32 store_of(u32 force)                                 /* force 1-4's store; any other value force 1's */
{
    return bank_campaign.bind[force - 1 < BANK_FORCES ? force : 1] & (BANK_STORES - 1);
}

void bank_store_sync(void)
{
    u32 s = store_of(GS[BANK_GS_FORCE]);
    if (s == bank_campaign.live) return;
    store_out();
    store_in();
}

#ifdef PLATFORM_PC
/* (P1b A) an item's count in store s: the plane's when it has one, else the table's (X002's reading of a table that is not the live one) */
static s32 store_count(u32 s, s32 k)
{
    u8 c = PC_STORE_COUNTS(s)[k & ITEM_ID_MASK];
    return c ? c : x002_count(bank_campaign.store[s].depot, k);
}

/* (P1b A) an item's count in store s set to v (0 or more): the table's own when it holds v (X002 clamps nothing: a rare byte, or 9 or
 * fewer), else 9 in the table and the count, to PC_DEPOT_MOST, in the plane. A count already above the most (a game saved with 99,
 * played on with 9) is not cut, as X002's count set */
static void store_count_set(u32 s, s32 k, s32 v)
{
    s32 most = PC_DEPOT_MOST;
    u8 *c = &PC_STORE_COUNTS(s)[k & ITEM_ID_MASK];
    if (most < *c) most = *c;
    if (v > 99) v = 99;
    *c = 0;
    if (x002_count_set(bank_campaign.store[s].depot, k, v) < 0 && v > 9 && most > 9) *c = v > most ? most : v;
}
#endif

/* force b's store joins force a's: gold added (to X023's limit, the rest stays behind), each item's count added (to
 * X002's 9 or 99, the rest stays in b's store for a later split); every force bound to b's store then uses a's.
 * (The PC, P1b A: to PC_DEPOT_MOST, 99, of an item without a rare byte) */
void bank_store_merge(u32 a, u32 b)
{
    u32 sa = store_of(a), sb = store_of(b), f, k, g;
    s32 n, was;
    BankStore *A = &bank_campaign.store[sa], *B = &bank_campaign.store[sb];
    if (sa == sb) return;
    store_out();
    g = A->gold + B->gold;
    A->gold = g > GOLD_MAX ? GOLD_MAX : g;
    B->gold = g - A->gold;
#ifdef PLATFORM_PC
    for (k = 1; k < ITEM_KINDS; k++) {
        n = store_count(sb, k);
        if (n <= 0) continue;
        was = store_count(sa, k);
        store_count_set(sa, k, was + n);
        store_count_set(sb, k, n - (store_count(sa, k) - was));
    }
#else
    for (k = 1; k < ITEM_KINDS; k++) {
        n = x002_count(B->depot, k);
        if (n <= 0) continue;
        was = x002_count(A->depot, k);
        x002_count_set(A->depot, k, was + n);
        x002_count_set(B->depot, k, n - (x002_count(A->depot, k) - was));
    }
#endif
    for (f = 1; f <= BANK_FORCES; f++)
        if ((bank_campaign.bind[f] & (BANK_STORES - 1)) == sb) bank_campaign.bind[f] = sa;
    store_in();
}

/* force a gets its own store again (force f's own is store f - 1, holding what a merge left behind), with gold
 * taken from the store it shared (as much as it has) */
void bank_store_split(u32 a, u32 gold)
{
    u32 from = store_of(a), own = (a - 1) & (BANK_STORES - 1);
    BankStore *F, *O;
    if (from == own) return;
    store_out();
    F = &bank_campaign.store[from]; O = &bank_campaign.store[own];
    if (gold > F->gold) gold = F->gold;
    F->gold -= gold;
    O->gold += gold;
    bank_campaign.bind[a] = own;
    store_in();
}

/* ---- the switch --------------------------------------------------------------------------------------------- */

/* (difficulty-config; dfc1 16 Dec 2026, the owner's DFC1 "A)") the last five flag bytes, 0x1FB-0x1FF (flags 0xFD8-0xFFF), hold the
 * options' Difficulty page (config_page.h CFG_FB_DC1-5), story bytes no scenario uses: with the item every bank shares them, so
 * both switches below stop BANK_KEEP_TAIL bytes short of the flags' end (the slots and story copies keep their size, the save's
 * campaign block its layout; their last five bytes stay as they were, zero). At level 2 the rounds table follows the flags in a
 * slot, so the loop steps over the five instead. No other code: the layer has 8 bytes left in the all-in-one */
#if OPT_DIFFICULTY_CONFIG
#define BANK_KEEP_TAIL      5
#else
#define BANK_KEEP_TAIL      0
#endif

#if BANK_BB_SLOTS
/* per-bank battle numbering (banks.h BANK_SLOT_*): the live game-state bytes +0x100..+0x103, flags 0x380-0xFFF (the
 * battle-won flags and the story flags) and, at 2, the rounds table are exchanged with the slot that holds bank `to`'s,
 * which keeps bank `from`'s from then on; on `to`'s first entry a free slot, all zero (a slot is only ever written while
 * it has an owner, and keeps one until the campaign is cleared), so the live ones are cleared. The shared flags keep
 * their live value. Only the inactive banks have a slot: an entered bank that is not active always holds one */
static void slot_switch(u32 from, u32 to, const u16 *shared, u32 nshared)
{
    BankCampaign *c = &bank_campaign;
    u8 *live = GS + BANK_GS_LEADER, *old, t;
    u32 s, k, f, bit, want = c->entered & BIT8(to) ? to + 1 : 0;
    for (s = 0; s < BANK_SLOTS - 1 && c->owner[s] != want; s++) ;
    c->owner[s] = from + 1;
    old = c->slot[s];
    for (k = 0; k < BANK_SLOT_BYTES - (BANK_SLOT_ROUNDS ? 0 : BANK_KEEP_TAIL); k++) {   /* (the shared last five: BANK_KEEP_TAIL) */
        if (k == BANK_SLOT_GAME) live = FLAGS + (BANK_WON_FIRST >> 3) - k;         /* the flags after the game bytes */
#if BANK_KEEP_TAIL
        if (BANK_SLOT_ROUNDS && k == BANK_SLOT_GAME + BANK_SLOT_FLAGS - BANK_KEEP_TAIL) k += BANK_KEEP_TAIL;
#endif
        if (k == BANK_SLOT_GAME + BANK_SLOT_FLAGS) live = GS + BANK_GS_ROUNDS - k; /* (2) then the rounds table */
        t = old[k];
        old[k] = live[k];
        live[k] = t;
    }
    live = FLAGS + (BANK_WON_FIRST >> 3) - BANK_SLOT_GAME;
    for (k = 0; k < nshared; k++) {
        f = shared[k] - BANK_WON_FIRST;
        if (f >= BANK_SLOT_FLAGS * 8) continue;
        bit = BIT8(f & 7);
        f = (f >> 3) + BANK_SLOT_GAME;
        live[f] = (live[f] & ~bit) | (old[f] & bit);
    }
}
#ifndef PLATFORM_PC
#define story_switch slot_switch
#endif
#endif
#if BANK_BB_OLD
/* the live story flags (0x400-0xFFF) into bank `from`'s slot and bank `to`'s out of its own (zero on its first
 * entry); the shared ones keep their live value */
#ifdef PLATFORM_PC
static void story_switch_old(u32 from, u32 to, const u16 *shared, u32 nshared)
#else
static void story_switch(u32 from, u32 to, const u16 *shared, u32 nshared)
#endif
{
    u8 *live = FLAGS + (BANK_STORY_FIRST >> 3), *old = bank_campaign.story[from], *now = bank_campaign.story[to];
    u32 k, f, bit;
    for (k = 0; k < BANK_STORY_BYTES - BANK_KEEP_TAIL; k++) {      /* (the shared last five: BANK_KEEP_TAIL) */
        old[k] = live[k];
        live[k] = bank_campaign.entered & BIT8(to) ? now[k] : 0;
    }
    for (k = 0; k < nshared; k++) {
        f = shared[k] - BANK_STORY_FIRST;
        if (f >= BANK_STORY_BYTES * 8) continue;
        bit = BIT8(f & 7);
        live[f >> 3] = (live[f >> 3] & ~bit) | (old[f >> 3] & bit);
    }
}
#endif

s32 bank_enter(u32 b, u32 scene, u32 entry)
{
    BankCampaign *c = &bank_campaign;
    u8 *gs = GS;
    u32 cur = c->bank, n = 0;
    const u16 *shared = 0;
    if (b >= BANK_COUNT) return -1;
    if (b != cur) {
        if (bank_load_block(b) < 0) {                        /* no file for b: stay, with the old bank's block */
            bank_load_block(cur);
            return -1;
        }
        /* the shared flags: every bank file carries the campaign's list */
        if (bank_block) { shared = (const u16 *)at(bank_block->shared_at); n = shared ? bank_block->shared : 0; }
        store_out();                                         /* the controlled force's gold and storage */
#ifdef PLATFORM_PC
        /* (SF3PC request 36) both layouts are in the block: OPT(BANK_BATTLES) chooses at run time, 0 as the Saturn build
         * without the switch, 1 and 2 as with it */
        if (OPT(BANK_BATTLES)) {
            slot_switch(cur, b, shared, n);                  /* the game-state bytes with the flags (slot_switch) */
        } else {
            c->game[cur].leader = gs[BANK_GS_LEADER];
            c->game[cur].scenario = gs[BANK_GS_SCENARIO];
            c->game[cur].force = gs[BANK_GS_FORCE];
            c->game[cur].front = gs[BANK_GS_FRONT];
            story_switch_old(cur, b, shared, n);
        }
        c->entered |= BIT8(cur);
        if (!OPT(BANK_BATTLES) && (c->entered & BIT8(b))) {
            gs[BANK_GS_LEADER] = c->game[b].leader;
            gs[BANK_GS_SCENARIO] = c->game[b].scenario;
            gs[BANK_GS_FORCE] = c->game[b].force;
            gs[BANK_GS_FRONT] = c->game[b].front;
        } else if (!(c->entered & BIT8(b)) && bank_block) {
#elif OPT_BANK_BATTLES
        story_switch(cur, b, shared, n);                     /* the game-state bytes with the flags (slot_switch) */
        c->entered |= BIT8(cur);
        if (!(c->entered & BIT8(b)) && bank_block) {
#else
        c->game[cur].leader = gs[BANK_GS_LEADER];
        c->game[cur].scenario = gs[BANK_GS_SCENARIO];
        c->game[cur].force = gs[BANK_GS_FORCE];
        c->game[cur].front = gs[BANK_GS_FRONT];
        story_switch(cur, b, shared, n);
        c->entered |= BIT8(cur);
        if (c->entered & BIT8(b)) {
            gs[BANK_GS_LEADER] = c->game[b].leader;
            gs[BANK_GS_SCENARIO] = c->game[b].scenario;
            gs[BANK_GS_FORCE] = c->game[b].force;
            gs[BANK_GS_FRONT] = c->game[b].front;
        } else if (bank_block) {
#endif
            gs[BANK_GS_LEADER] = bank_block->first.leader;
            gs[BANK_GS_SCENARIO] = bank_block->first.scenario;
            gs[BANK_GS_FORCE] = bank_block->first.force;
            gs[BANK_GS_FRONT] = bank_block->first.front;
        }
#if BANK_COLOURS
        if (OPT(SCENARIO_COLOURS)) {                         /* (PWC1) each scenario keeps its own Window Colour for good */
            /* (PWC2, WC4 B: colour, brightness and transparency; the active bank's are the live bytes, only the inactive banks' are stored) */
            c->win[cur].colour = gs[0xF5]; c->win[cur].bright = gs[0xF6]; c->win[cur].trans = gs[0xF9];
            if (c->entered & BIT8(b)) {
                gs[0xF5] = c->win[b].colour; gs[0xF6] = c->win[b].bright; gs[0xF9] = c->win[b].trans;
            } else {                                         /* its first entry: its start settings (the Scenario Colours rows) */
#ifdef PLATFORM_PC
                gs[0xF5] = BANK_START_WIN(b, COLOUR); gs[0xF6] = BANK_START_WIN(b, BRIGHT); gs[0xF9] = BANK_START_WIN(b, TRANS);
#else                                                        /* (the Saturn: one table, fewer bytes of the layer) */
#define START_WIN(b) [b] = { BANK_START_WIN(b, COLOUR), BANK_START_WIN(b, BRIGHT), BANK_START_WIN(b, TRANS) }
                static const BankWindow start[BANK_COUNT] = { START_WIN(BANK_S1), START_WIN(BANK_S2), START_WIN(BANK_S3), START_WIN(BANK_PD) };
                gs[0xF5] = start[b].colour; gs[0xF6] = start[b].bright; gs[0xF9] = start[b].trans;
#endif
            }
            bank_colour_due = 1;
        }
#endif
        c->entered |= BIT8(b);
        c->bank = b;
        LAST_AREA = -1;                                      /* areas are numbered per bank: a new area */
        PREFETCHED = -1;                                     /* X002's prefetch named the old bank's scene */
        store_in();
    }
    GS_SCENE = scene;
    GS_ENTRY = entry;
    return 0;
}

/* the cut's transitions out of the active bank for the move last -> to (BankTransition; the Synchronology's in 12 bytes,
 * BankSyncTransition, 22 Dec 2026: no flag condition, its one store action MERGE_ALL) */
static s32 bank_transition(u32 from, u32 to)
{
    BankCampaign *c = &bank_campaign;
#if BANK_SYNC
    const BankSyncTransition *t = bank_block ? (const BankSyncTransition *)at(bank_block->transitions_at) : 0;
    BankSyncTransition tr;
#else
    const BankTransition *t = bank_block ? (const BankTransition *)at(bank_block->transitions_at) : 0;
    BankTransition tr;
#endif
    u32 k, b, cur = c->bank, sc, en, f;
    for (k = 0; t && k < bank_block->transitions; k++, t++) {
#if BANK_SYNC
        /* (the Synchronology) any move out of `from` for BANK_TR_ANY; only once the switch before it has fired */
        if (t->from != from || (t->to != to && t->to != BANK_TR_ANY)) continue;
        if ((f = t->after) && !(c->done[((f - 1) & (BANK_TRANSITIONS - 1)) >> 3] & BIT8(f - 1))) continue;
        if (c->done[t->done >> 3] & BIT8(t->done & 7)) continue;
#else
        /* (one #if BANK_SYNC / #else group, not an #if !BANK_SYNC of its own: SF3PC's runtime switches write this function
         * per combination of its declarations' condition, BANK_SYNC, and resolve only that condition's groups in it; a
         * group on !BANK_SYNC stayed a runtime `if` and compiled flag1 against BankSyncTransition, wfi1_pcc 22 Dec 2026) */
        if (t->from != from || t->to != to) continue;
        if (c->done[t->done >> 3] & BIT8(t->done & 7)) continue;
        if ((f = t->flag1) && !(FLAGS[((f - 1) & 0xFFF) >> 3] & BIT8((f - 1) & 7))) continue;
#endif
#if BANK_SYNC
        b = t->bank & ~(BANK_TR_RESUME | BANK_TR_NEW_GAME | BANK_TR_HOLD);
#else
        b = t->bank & ~BANK_TR_RESUME;
#endif
        if (b == cur && !(t->bank & BANK_TR_RESUME)) {      /* a detour in the bank */
            c->done[t->done >> 3] |= BIT8(t->done & 7);
#if BANK_SYNC
            if (t->entry == BANK_TR_KEEP) {                  /* (SY4) a store action on a move that keeps its scene and entry */
                if (t->merge)                                /* (BANK_STORE_MERGE_ALL into force t->merge) */
                    for (f = 1; f <= BANK_FORCES; f++)
                        if (f != t->merge) bank_store_merge(t->merge, f);
                return 1;
            }
#endif
            GS_SCENE = t->scene;
            GS_ENTRY = t->entry;
            return 1;
        }
        if (c->mode == BANK_MODE_SINGLE || b >= BANK_COUNT || b == cur) continue;
        if (t->bank & BANK_TR_RESUME) {
            if (!c->resume[b].scene1) continue;              /* that bank was never left: stays armed */
            sc = c->resume[b].scene1 - 1;
            en = c->resume[b].entry;
        } else {
            sc = t->scene;
            en = t->entry;
        }
        tr = *t;                                             /* the switch replaces the buffer t points into */
#if BANK_SYNC
        if (tr.bank & BANK_TR_HOLD) {                        /* (phase 3) the leaving bank comes back where the switch says */
            to = tr.scene;                                   /* (bank_enter sets the game state's scene and entry after) */
            GS_ENTRY = tr.entry;
        }
#endif
        c->resume[cur].scene1 = to + 1;
        c->resume[cur].entry = GS_ENTRY;
        if (bank_enter(b, sc, en) < 0) continue;             /* (the old block is back: t still valid) */
        c->done[tr.done >> 3] |= BIT8(tr.done & 7);
#if SYNC_W1_ON
        /* (22 Dec 2026, wfp6: the W1 fix, sync_fast.h) the waterfall's first switch: X002's read-ahead of the new scene's files
         * is the emblem overlay's, after its own reads; X002 finds them read ahead already (its own words) and goes on */
        if (tr.done == SYNC_FALL_FIRST) {
            PREFETCHED = sc;
            FLAGS[SYNC_PREFETCH_FLAG >> 3] |= 1 << (SYNC_PREFETCH_FLAG & 7);
        }
#endif
#if BANK_SYNC
        if (tr.bank & BANK_TR_NEW_GAME) bank_new_game(0, 0, 2);  /* the bank's first entry: its new game's start */
#else
        if (tr.store_action == BANK_STORE_MERGE) bank_store_merge(tr.store_a, tr.store_b);
        else if (tr.store_action == BANK_STORE_SPLIT) bank_store_split(tr.store_a, 0);
#endif
        return 1;
    }
    return 0;
}

s32 bank_scene_request(void)
{
    const BankPortal *p;
    BankPortal pt;
    u32 to = (u16)GS_SCENE, k, moved = 0, was = bank_campaign.bank;
#if BANK_ALL
    /* (the all-in-one) a save read into another bank (bank_after_load) has its block, directory and swaps read here,
     * between scenes, as a new game's portal has: read in the file menu, the directory changed under the scene still
     * running (Gabriel's room loads S3's files by S3's ids) and under reads in flight (1ST's "CD READ ERROR!") */
    if ((bank_block ? bank_block->bank : BANK_S3) != bank_campaign.bank) {
        bank_load_block(bank_campaign.bank);
        PREFETCHED = -1;                                     /* X002's prefetch named the old bank's files */
    }
#endif
    if (bank_last >> 16 == bank_campaign.bank && (bank_last & 0xFFFF) != to)
        moved = bank_transition(bank_last & 0xFFFF, to);
    to = (u16)GS_SCENE;
    p = bank_block ? (const BankPortal *)at(bank_block->portals_at) : 0;
    for (k = 0; p && k < bank_block->portals; k++, p++) {
        if (p->number != to) continue;
        if ((p->flags & BANK_PORTAL_NEW_GAME) && !bank_armed) continue;
        pt = *p;                                             /* the switch replaces the buffer p points into */
        bank_fresh = 0;
        if (bank_enter(pt.bank, pt.scene, pt.entry) == 0) {
#if BANK_SYNC
            /* (the Synchronology) the portal says which game: the cut's (BANK_PORTAL_CUT) or one scenario's (a campaign
             * of the cut left by a title return must not carry its mode into the next new game) */
            if (pt.flags & BANK_PORTAL_NEW_GAME) bank_new_game(pt.bank, pt.flags & BANK_PORTAL_CUT ? BANK_MODE_CUT
                                                               : BANK_MODE_SINGLE, pt.bank != was);
#else
            if (pt.flags & BANK_PORTAL_NEW_GAME) bank_new_game(pt.bank, bank_campaign.mode, pt.bank != was);
#endif
            moved = 1;
        }
        break;
    }
#if BANK_COLOURS
    if (bank_colour_due) {                                   /* (PWC1) the scenario's own colour came in: the text graphics' palette again */
        bank_colour_due = 0;
        s1st_load_part(BANK_CHAPTER_IDS[GS[0xF4] & 3], BANK_PALETTE_BUF, 0, 0x800);
        s1st_load_wait();
        bank_x003_palette(BANK_PALETTE_BUF);
    }
#endif
    bank_last = bank_campaign.bank << 16 | (u16)GS_SCENE;
    bank_store_sync();                                       /* scenes change the controlled force (S3's X1LECHA) */
    if (bank_stale) moved = 2;                               /* swapped files are in again (a switch, a save read) */
    bank_stale = 0;
    return bank_campaign.bank != was ? 2 : moved;
}

/* ---- new game, saves --------------------------------------------------------------------------------------- */

/* everything cleared; the stores bound: in the cut each force its own (the user, 11 Nov 2026), in a single scenario
 * every force the one store (each original game has one gold value for all its forces) */
static void campaign_clear(u32 mode)
{
    u8 *p = (u8 *)&bank_campaign;
    u32 k;
    for (k = 0; k < sizeof bank_campaign; k++) p[k] = 0;
#ifdef PLATFORM_PC
    for (k = 0; k < BANK_STORES; k++) {                      /* (P1b A) the stores' count planes with their tables */
        u8 *c = PC_STORE_COUNTS(k);
        u32 i;
        for (i = 0; i < PC_SZ_COUNTS_USED; i++) c[i] = 0;
    }
#endif
#if BANK_COLOURS && defined(PLATFORM_PC)
    /* (12 Dec 2026, the review) the PC's block always has the scenarios' window settings, and a game played with SCENARIO_COLOURS off never
     * writes them: none (0xFF, which bank_after_load fills with the file's own) rather than colour, brightness and transparency 0 */
    for (k = 0; k < BANK_COUNT; k++) bank_campaign.win[k].colour = 0xFF;
#endif
    bank_campaign.version = BANK_CAMPAIGN_VERSION;
    bank_campaign.mode = mode;
    for (k = 1; k <= BANK_FORCES; k++) bank_campaign.bind[k] = mode == BANK_MODE_CUT ? k - 1 : 0;
    bank_campaign.live = 0;
}

void bank_reset(void)
{
    campaign_clear(BANK_MODE_SINGLE);
#if BANK_BOOT != BANK_S3
    bank_campaign.bank = BANK_BOOT;
    bank_campaign.entered = BIT8(BANK_BOOT);
#endif
#ifdef BANK_BOOT_WORD
    /* (23 Nov 2026, OPT_SAVE_UNIFIED: the Standalones S1 and S2, banks_build.py layer) the game state's version word
     * the boot bank's own, as on the scenario's disc: X001's new game at power-on is S3's X033 (0xF331: the layer and
     * its X033 swap come after it), and X032's file menus take the scenario digit from the word, so after a power
     * cycle the S1 Standalone's Continue listed S3's files (none) and began a new game */
    MEM32((u32)GS) = BANK_BOOT_WORD;
#endif
    bank_last = 0xFFFFFFFF;
    bank_dir_now = 0;
    bank_armed = 0;
    bank_nswapped = 0;
#if BANK_ALL && OPT_BANK_READ_SKIP
    bank_boot_pass = 1;
    bank_load_block(BANK_BOOT);
    bank_boot_pass = 0;
#else
    bank_load_block(BANK_BOOT);
#endif
}

void bank_new_game_arm(void)
{
    bank_armed = 1;
#if BANK_SYNC
    /* (22 Dec 2026, wfp3's clear in X002's new game; wfi1: here, X002 had no room left) no waterfall restart copy in a new
     * game (split.h SPLIT_RST; x002_new_game calls this at its end in every image with the layer). No OPT(SPLIT_BATTLE)
     * test: the layer's flags don't carry OPT_SPLIT_BATTLE (banks_build.py layer(), so OPT() would read options.h's 0:
     * wfp6's finding), and every BANK_SYNC build has the split battles (banks_build.py adds -DOPT_SPLIT_BATTLE=1 with SYNC) */
    SPLIT_RST[0] = 0;
#endif
}

#if BANK_SYNC || OPT_CAMPAIGN_SELECT
#define mem_copy            CALLF(0x06020F08, void, (void *, const void *, u32))   /* 1ST's library: memcpy */
#define X033_START          0x0607D4E6                          /* X033's start rows (x033.c START_FORCE), 32 bytes */
#endif
#if BANK_SYNC
#define FRAMES              MEM32(0x060214CC)                   /* 1ST's frame count, the play time */
#define KEPT_GS             0x120                               /* the game state before the rounds table */
#endif

/* after the switch into bank b (its block and swaps in): the bank's new game. X033's export 0 again from the bank's
 * X033 build (the bank's start rows; the names the player gave kept), then the game state's version word, gold,
 * leader, scenario and force bytes, the bank's members alone in the force, its first scene. The new-game part comes
 * with the buffer's read (the builder places it within BANK_BUFFER_BYTES, after the resident part). Nothing goes into
 * the scene file's area: the scene before is still in it, its tasks and callbacks running until X002 turns them off
 * after the row is read (12 Nov 2026: the names copied there ran as the old scene's code, 1ST's exception screen).
 * `other` (23 Nov 2026, playtest P4): X002's new game ran another bank's X033 (b was not the active bank when the portal
 * was taken: the all-in-one's Scenario 1 or 2 after S3's Gabriel's room, Complete S1 / S2 on S3's title). Then the 60
 * records are cleared first, as X002's export 10 clears them before its X033 (x002_new_game 0x0602BBB4, 0x06033BE0,
 * 0xA50 words): X033's set-class (x033_set_class 0x060785CC) treats a record that already has HP as a promotion (level
 * 1 adds the class's bonus, curve[0], to the stats it has), so on S3's start records Medion's force kept S3's level-15
 * promoted stats at level 1 of an unpromoted class, and every row above level 1 gained its levels twice. Not `other`
 * (a Standalone booting into its own bank): X002's new game already ran this bank's X033 build (the swap), and the
 * scenario's own X1DREAM may have imported a finished game's characters since (S2's Begin on a completed S1 record),
 * so X033 is not run again: before, the Standalones' start rows above level 1 had their gains twice too.
 * (BANK_SYNC) `other` 2, keep: a switch with BANK_TR_NEW_GAME, the cut's first entry of a bank (bank_enter has read its
 * block, set its first game-state bytes and made its force's store live; b and mode unused): the campaign, the game
 * state (version word, options, play time) and every force kept; X033's start rows only for the characters in no force
 * (a character another scenario has in its force keeps its record: S1's rows hold Medion, 20), and only those rows'
 * records cleared (a character in no force whose row this X033 has not keeps the record its own scenario's X033 gave
 * it, for its join there); then the bank's members join its force, its gold, its first scene. X033's export 0 writes
 * the game state, the names and joins five characters to force 3 (S3's start): put back */
void bank_new_game(u32 b, u32 mode, u32 other)
{
    const BankNewGame *ng;
    u8 *gs = GS, names[60 * NAME_BYTES], *r;
    u32 k, j, ofs;
#if OPT_CAMPAIGN_SELECT
    /* (15 Dec 2026, P21) cs: the Campaign select's Scenario 2, chosen in S3's room (bank 0, CAMPSEL_CHOICE); this is its portal's new
     * game (`other` 1). Characters 0-19's force nibbles (flag bytes 0-9) are kept as the room left them: S2's own X033 export 6 there
     * (x033_earlier_force) and the questionnaire's answers, as the S2 disc's room leaves them before S2's first scene. Character 7 then
     * out (Julian: X033's export 0 joins him to force 3, in the room and below; not in the original's force) and flag 0x46F set as
     * 0x463 (the room leaves the two equal; 0x463 is a shared flag, 0x46F is not, so bank_enter left 0x46F in bank 0).
     * (28 Nov 2026, round 52) carry: Scenario 2 begun with a complete Scenario 1 record carried in (X1DREAM's dream_s2_import): its
     * records 0-19 and force nibbles 0-9 are kept through this new game, as S2's own room has them (its X033 ran first, the carry
     * after): the records not cleared and X033's start rows for characters 0-19 not run (15 Dec 2026: they were, over the carried
     * records), the nibbles with cs's. (Until 15 Dec 2026 the layer was built without the switch: none of this was in the Saturn's
     * all-in-one, banks_build.py) */
    u32 cs = 0, carry = 0;
    if (other == 1 && MEM8(CAMPSEL_CHOICE) == CAMPSEL_ACT_BANK + BANK_S2) {
        cs = 1;
        carry = MEM8(CAMPSEL_IMPORT);
    }
#endif
#if BANK_SYNC || OPT_CAMPAIGN_SELECT
    u8 *e, *o;                                               /* (X033's rows below: declared under the loop's own condition, which the
                                                              * PC's runtime-switch transform needs to write the function per switch) */
#endif
#if BANK_SYNC
    u8 kept[KEPT_GS + FORCE_NIBBLE_BYTES];
    u32 time = FRAMES, keep = other > 1;
#if !OPT_CAMPAIGN_SELECT
    const u32 carry = 0;
#endif
    if (!keep) {
        campaign_clear(mode);
        bank_campaign.bank = b;
        bank_campaign.entered = BIT8(b);
        bank_armed = 0;
        if (bank_fresh == b + 1) bank_fresh = 0;             /* (read by the switch just before: same block, tables, swaps) */
        else if (bank_load_block(b) < 0) return;
    }
    if (!bank_block || !(ofs = bank_block->new_game_at)) return;
#else
#if OPT_CAMPAIGN_SELECT
    const u32 keep = 0;                                      /* (no cut: no new game keeps the game) */
#endif
    campaign_clear(mode);
    bank_campaign.bank = b;
    bank_campaign.entered = BIT8(b);
    bank_armed = 0;
    if (bank_fresh == b + 1) bank_fresh = 0;
    else if (bank_load_block(b) < 0) return;
    if (!bank_block || !(ofs = bank_block->new_game_at)) return;
#endif
    if (ofs + sizeof(BankNewGame) > BANK_BUFFER_BYTES) return;        /* (the builder keeps it inside the buffer) */
    ng = (const BankNewGame *)((const u8 *)bank_block + ofs);
    if (ofs + sizeof(BankNewGame) + ng->joins > BANK_BUFFER_BYTES + 1) return;
    if (ng->x033 && other) {
        for (k = 0; k < 60; k++) {                           /* the names kept, the records cleared (export 10's clear) */
#ifdef PLATFORM_PC
            if (1                                           /* (the PC) the record's planes with it; not a record kept below */
#if BANK_SYNC
                && !keep
#endif
#if OPT_CAMPAIGN_SELECT
                && !(carry && k < 20)
#endif
                ) WIDE_UNITS_CLEAR(PC_WU_CHAR0 + k, 1);
#endif
            for (r = x002_record(k), j = 0; j < REC_BYTES; j++) {
                if (j < NAME_BYTES) names[k * NAME_BYTES + j] = r[j];
#if BANK_SYNC
                else if (keep) break;                        /* (keep: the rows' own records, below) */
#endif
#if OPT_CAMPAIGN_SELECT
                if (carry && k < 20) continue;               /* the carried heroes */
#endif
                r[j] = 0;
            }
        }
#if CHX_ON
#if BANK_SYNC
        if (!keep)
#endif
            CHX_CLEAR_CALL();                                /* (Extended characters: the records of ids 61 up, cleared with the 60; none to keep names of) */
#endif
        s1st_load_file(ng->x033, X033_BASE);
#if BANK_SYNC
        if (keep) {
            mem_copy(kept, gs, KEPT_GS);
            mem_copy(kept + KEPT_GS, FLAGS, FORCE_NIBBLE_BYTES);
        }
#endif
#if BANK_SYNC || OPT_CAMPAIGN_SELECT
        if (keep || carry) {                                 /* the rows X033 runs, in order: keep, characters in no force; carry, 20 on */
            for (e = o = (u8 *)X033_START; *e != 0xFF; e += 32)
                if (carry ? *e >= 20 : !((*e & 1 ? FLAGS[*e >> 1] >> 4 : FLAGS[*e >> 1]) & 7)) {
                    for (r = x002_record(*e), j = 0; j < REC_BYTES; j++) r[j] = 0;
                    WIDE_UNITS_CLEAR(PC_WU_CHAR0 + *e, 1);          /* (the PC) */
                    mem_copy(o, e, 32);
                    o += 32;
                }
            *o = 0xFF;
        }
#endif
        CALLF(X033_BASE, void, (void))();
#if BANK_SYNC
        if (keep) {
            mem_copy(gs, kept, KEPT_GS);
            mem_copy(FLAGS, kept + KEPT_GS, FORCE_NIBBLE_BYTES);
            FRAMES = time;
        }
#endif
        for (k = 0; k < 60; k++)
            for (r = x002_record(k), j = 0; j < NAME_BYTES; j++) r[j] = names[k * NAME_BYTES + j];
    }
#if BANK_SYNC
    if (!keep)
#endif
    {
        MEM32((u32)gs) = ng->version;
        gs[BANK_GS_LEADER] = bank_block->first.leader;
        gs[BANK_GS_SCENARIO] = bank_block->first.scenario;
        gs[BANK_GS_FORCE] = bank_block->first.force;
        bank_campaign.live = store_of(gs[BANK_GS_FORCE]);   /* the gold and storage below are that force's */
        LAST_AREA = -1;
#if OPT_CAMPAIGN_SELECT
        for (k = cs ? 10 : 0; k < FORCE_NIBBLE_BYTES; k++) FLAGS[k] = 0;   /* every character out of the forces (cs: 0-19 kept) */
        if (cs && !carry) {
            FLAGS[7 >> 1] &= 0x0F;                           /* character 7 out (the high half) */
            if (FLAGS[0x463 >> 3] & BIT8(0x463)) FLAGS[0x46F >> 3] |= BIT8(0x46F);
        }
#else
        for (k = 0; k < FORCE_NIBBLE_BYTES; k++) FLAGS[k] = 0;   /* every character out of the forces */
#endif
    }
    for (k = 0; k < ng->joins; k++) x002_force_join(ng->ids[k]);
    MEM32((u32)gs + BANK_GS_GOLD) = ng->gold;
    GS_SCENE = ng->scene;
    GS_ENTRY = ng->entry;
    bank_last = 0xFFFFFFFF;
#if BANK_COLOURS
    if (OPT(SCENARIO_COLOURS)) bank_colour_due = 1;          /* (PWC1) X033 set the scenario's start colour: its palette is made at the scene request */
#endif
}

void bank_before_save(void)
{
    store_out();
}

/* after a save is read: its campaign block (or, for a save without one, the bank its version word names: 0xF31x
 * S1, 0xF32x S2, else BANK_SAVES), the bank's block, swaps and directory, the live store. The same bank as before: nothing
 * changes (an S3 save on an S3 game reads as the original's) */
s32 bank_after_load(const BankCampaign *saved, u32 version)
{
    const u8 *s = (const u8 *)saved;
    u8 *d = (u8 *)&bank_campaign;
    u32 k, v = version & 0xFFF0, was = bank_campaign.bank;
    bank_armed = 0;
    bank_fresh = 0;
    bank_last = 0xFFFFFFFF;
#if BANK_SYNC
    /* (22 Dec 2026, wfp3's clear in X002's load; wfi1: here, X002 had no room left) the waterfall's restart copy (split.h
     * SPLIT_RST): an earlier game's is never applied to the one loaded (x002_load calls this in every image with the layer;
     * the debug menu's bank read, x018, too). Not OPT(SPLIT_BATTLE): see bank_new_game_arm.
     * (22 Dec 2026, wfw1: the owner's WX3 A, the copy kept in the save) with the unified save the file's own copy is in place
     * already (save_unified.h su_cont, in su_load before X002's load: the file's, or cleared), so only a load without the
     * file's campaign (SAVED 0: x018's bank read, a build without the unified save) clears it here */
#if OPT_SAVE_UNIFIED
    if (!saved)
#endif
        SPLIT_RST[0] = 0;
#endif
    if (saved && saved->version == BANK_CAMPAIGN_VERSION) {
        for (k = 0; k < sizeof bank_campaign; k++) d[k] = s[k];
    } else {
        campaign_clear(BANK_MODE_SINGLE);
        bank_campaign.bank = v == 0xF310 ? BANK_S1 : v == 0xF320 ? BANK_S2 : BANK_SAVES;
#if BANK_ALL && !OPT_SAVE_UNIFIED
        /* (the all-in-one) a save with S3's word (every scenario's game writes it without OPT_SAVE_UNIFIED) goes to the
         * bank its scenario byte names, +0x101: each bank's new game sets its own (S1 1, S2 2; S3's and the PD's 3) */
        if (bank_campaign.bank == BANK_SAVES && (u32)(GS[BANK_GS_SCENARIO] - 1) < 2 && bank_file_ids[GS[BANK_GS_SCENARIO]])
            bank_campaign.bank = GS[BANK_GS_SCENARIO];
#endif
        bank_campaign.entered = BIT8(bank_campaign.bank);
        bank_campaign.live = store_of(GS[BANK_GS_FORCE]);
#if BANK_COLOURS
        for (k = 0; k < BANK_COUNT; k++) bank_campaign.win[k].colour = 0xFF;   /* (PWC1: filled below with the file's settings) */
#endif
    }
#if BANK_COLOURS
    if (OPT(SCENARIO_COLOURS)) {
        /* (PWC1/PWC2) a block without the window settings (an older save: su_camp read it with these bytes 0xFF), or none: the file's own
         * settings (the live +0xF5 / +0xF6 / +0xF9) for every scenario. The active bank's are the live bytes whichever the block says */
        for (k = 0; k < BANK_COUNT; k++)
            if (bank_campaign.win[k].colour == 0xFF || k == bank_campaign.bank) {
                bank_campaign.win[k].colour = GS[0xF5]; bank_campaign.win[k].bright = GS[0xF6]; bank_campaign.win[k].trans = GS[0xF9];
            }
    }
#endif
    if (bank_campaign.bank == was && (bank_block || was == BANK_S3)) return 0;
    LAST_AREA = -1;
#if BANK_ALL
    return 0;                                                /* (the block at the next scene request) */
#else
    return bank_load_block(bank_campaign.bank);
#endif
}

#endif
