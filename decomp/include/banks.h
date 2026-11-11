/* The scenario layer: one engine running four scene sets (docs/SCENARIO_BANKS.md).
 *
 * A bank is one scenario's content: its scene table, the map from its own disc's file numbers to this disc's, its
 * story flags, its monsters, portraits, shops and new-game data. Bank 0 is S3's (the engine's own tables); banks 1-3
 * are S1's, S2's and the Premium Disc's, whose scene C (decomp/s1, s2, pd/scenes) keeps its own scene numbers, file
 * numbers, flag ids and monster ids. The layer switches the bank at New Game and at the chronological cut's
 * transitions, keeps the inactive banks' story flags and each force's gold and storage, and serves the ported scene
 * C's file loads, which SF3X sent through thunks in cartridge RAM.
 *
 * Behind OPT_SCENARIO_BANKS (options.h). Off, every name below that the scene C uses is the SF3X thunk's own address
 * (0x02431200 + 8 x (8 x source + routine)), so a file rewritten by tools/decomp/unthunk.py compiles to the same code
 * as before; on, it is the layer's function in work RAM (decomp/s3/banks.c). Nothing calls the layer yet: the module
 * hooks are listed in docs/SCENARIO_BANKS.md section 10.
 *
 * Every name here starts with bank_ / BANK_ / Bank, so the header can be included by any module or scene file. */
#ifndef BANKS_H
#define BANKS_H

#include "sf3.h"

/* ---- banks --------------------------------------------------------------------------------------------------- */

#define BANK_S3             0       /* Scenario 3: the engine's own scene table and data */
#define BANK_S1             1       /* Scenario 1 (MK-81383) */
#define BANK_S2             2       /* Scenario 2 (GS-9188) */
#define BANK_PD             3       /* the Premium Disc (6106979) */
#define BANK_COUNT          4

/* SF3X's thunk source index of a scene set (patches/sf3x/src/cart/hooks.s): 0 S2, 1 S1, 2 PD */
#define BANK_THUNK_S2       0
#define BANK_THUNK_S1       1
#define BANK_THUNK_PD       2
#define BANK_THUNK(src, routine)  ((s32 (*)())(0x02431200 + 8 * (8 * (src) + (routine))))

/* the routines behind the thunks (unthunk.py's table) */
#define BANK_RT_LOAD_CB     0       /* 1ST 0x06012238 (id, to, offset, bytes, callback, argument) */
#define BANK_RT_WHOLE_CB    1       /* 1ST 0x0601249C (id, to, callback, argument) */
#define BANK_RT_LOAD        2       /* 1ST 0x060124BC (id, to): queued */
#define BANK_RT_PART        3       /* 1ST 0x060124DC (id, to, offset, bytes): queued */
#define BANK_RT_LOAD_WAIT   4       /* 1ST 0x060124F4 (id, to): loaded now */
#define BANK_RT_PART_WAIT   5       /* 1ST 0x06012510 (id, to, offset, bytes): loaded now */
#define BANK_RT_FORCE_LIST  6       /* X002 export 20 (mode, out), at most BANK_LIST_ROOM entries */
#define BANK_RT_VOICE       7       /* X039 export 0 (id, sector offset): a voice clip */

/* ---- the scene C's calls (tools/decomp/unthunk.py writes these names) ----------------------------------------
 * bank_<set>_<routine>: a file of that scene set's own disc, by its own number (mapped to this disc's by the layer).
 * bank_<set>_s3_<routine>: the same call where the number came from the engine (X002 export 6, the chapter file), so
 * it is S3's numbering already. SF3X's thunks mapped those too, as if they were the source disc's numbers (S1
 * X1DREAM, X1OPMOV; PD X1DREAM, X1F3BKUP, X1BTLPRE, X1OPMOV, X1OPPREM: the window palette from another file).
 * bank_<set>_x039_base: X039's load address as a value, which port_scenes.py turned into the voice thunk (PD
 * X1ENDING, X1SEWIN load X039 to 0x024312B8, over SF3X's scene API). */
#if OPT_SCENARIO_BANKS
s32 bank_s1_file_load_cb();
s32 bank_s1_file_load_whole_cb();
s32 bank_s1_file_load();
s32 bank_s1_file_load_part();
s32 bank_s1_file_load_wait();
s32 bank_s1_file_load_part_wait();
s32 bank_s1_voice_play();
s32 bank_s2_file_load_cb();
s32 bank_s2_file_load_whole_cb();
s32 bank_s2_file_load();
s32 bank_s2_file_load_part();
s32 bank_s2_file_load_wait();
s32 bank_s2_file_load_part_wait();
s32 bank_s2_voice_play();
s32 bank_pd_file_load_cb();
s32 bank_pd_file_load_whole_cb();
s32 bank_pd_file_load();
s32 bank_pd_file_load_part();
s32 bank_pd_file_load_wait();
s32 bank_pd_file_load_part_wait();
s32 bank_pd_voice_play();
s32 bank_force_list();
#define bank_s1_force_list              bank_force_list
#define bank_s2_force_list              bank_force_list
#define bank_pd_force_list              bank_force_list
/* S3-numbered ids: 1ST's loaders themselves */
#define BANK_1ST_LOAD_CB                ((s32 (*)())FN1ST(0x06012238))
#define BANK_1ST_WHOLE_CB               ((s32 (*)())FN1ST(0x0601249C))
#define BANK_1ST_LOAD                   ((s32 (*)())FN1ST(0x060124BC))
#define BANK_1ST_PART                   ((s32 (*)())FN1ST(0x060124DC))
#define BANK_1ST_LOAD_WAIT              ((s32 (*)())FN1ST(0x060124F4))
#define BANK_1ST_PART_WAIT              ((s32 (*)())FN1ST(0x06012510))
#define bank_s1_s3_file_load            BANK_1ST_LOAD
#define bank_s1_s3_file_load_wait       BANK_1ST_LOAD_WAIT
#define bank_s1_s3_file_load_part_wait  BANK_1ST_PART_WAIT
#define bank_s2_s3_file_load            BANK_1ST_LOAD
#define bank_s2_s3_file_load_wait       BANK_1ST_LOAD_WAIT
#define bank_s2_s3_file_load_part_wait  BANK_1ST_PART_WAIT
#define bank_pd_s3_file_load            BANK_1ST_LOAD
#define bank_pd_s3_file_load_wait       BANK_1ST_LOAD_WAIT
#define bank_pd_s3_file_load_part_wait  BANK_1ST_PART_WAIT
#define bank_s1_x039_base               0x060C0100
#define bank_s2_x039_base               0x060C0100
#define bank_pd_x039_base               0x060C0100
#else
#define bank_s1_file_load_cb            BANK_THUNK(BANK_THUNK_S1, BANK_RT_LOAD_CB)
#define bank_s1_file_load_whole_cb      BANK_THUNK(BANK_THUNK_S1, BANK_RT_WHOLE_CB)
#define bank_s1_file_load               BANK_THUNK(BANK_THUNK_S1, BANK_RT_LOAD)
#define bank_s1_file_load_part          BANK_THUNK(BANK_THUNK_S1, BANK_RT_PART)
#define bank_s1_file_load_wait          BANK_THUNK(BANK_THUNK_S1, BANK_RT_LOAD_WAIT)
#define bank_s1_file_load_part_wait     BANK_THUNK(BANK_THUNK_S1, BANK_RT_PART_WAIT)
#define bank_s1_force_list              BANK_THUNK(BANK_THUNK_S1, BANK_RT_FORCE_LIST)
#define bank_s1_voice_play              BANK_THUNK(BANK_THUNK_S1, BANK_RT_VOICE)
#define bank_s2_file_load_cb            BANK_THUNK(BANK_THUNK_S2, BANK_RT_LOAD_CB)
#define bank_s2_file_load_whole_cb      BANK_THUNK(BANK_THUNK_S2, BANK_RT_WHOLE_CB)
#define bank_s2_file_load               BANK_THUNK(BANK_THUNK_S2, BANK_RT_LOAD)
#define bank_s2_file_load_part          BANK_THUNK(BANK_THUNK_S2, BANK_RT_PART)
#define bank_s2_file_load_wait          BANK_THUNK(BANK_THUNK_S2, BANK_RT_LOAD_WAIT)
#define bank_s2_file_load_part_wait     BANK_THUNK(BANK_THUNK_S2, BANK_RT_PART_WAIT)
#define bank_s2_force_list              BANK_THUNK(BANK_THUNK_S2, BANK_RT_FORCE_LIST)
#define bank_s2_voice_play              BANK_THUNK(BANK_THUNK_S2, BANK_RT_VOICE)
#define bank_pd_file_load_cb            BANK_THUNK(BANK_THUNK_PD, BANK_RT_LOAD_CB)
#define bank_pd_file_load_whole_cb      BANK_THUNK(BANK_THUNK_PD, BANK_RT_WHOLE_CB)
#define bank_pd_file_load               BANK_THUNK(BANK_THUNK_PD, BANK_RT_LOAD)
#define bank_pd_file_load_part          BANK_THUNK(BANK_THUNK_PD, BANK_RT_PART)
#define bank_pd_file_load_wait          BANK_THUNK(BANK_THUNK_PD, BANK_RT_LOAD_WAIT)
#define bank_pd_file_load_part_wait     BANK_THUNK(BANK_THUNK_PD, BANK_RT_PART_WAIT)
#define bank_pd_force_list              BANK_THUNK(BANK_THUNK_PD, BANK_RT_FORCE_LIST)
#define bank_pd_voice_play              BANK_THUNK(BANK_THUNK_PD, BANK_RT_VOICE)
#define bank_s1_s3_file_load            bank_s1_file_load
#define bank_s1_s3_file_load_wait       bank_s1_file_load_wait
#define bank_s1_s3_file_load_part_wait  bank_s1_file_load_part_wait
#define bank_s2_s3_file_load            bank_s2_file_load
#define bank_s2_s3_file_load_wait       bank_s2_file_load_wait
#define bank_s2_s3_file_load_part_wait  bank_s2_file_load_part_wait
#define bank_pd_s3_file_load            bank_pd_file_load
#define bank_pd_s3_file_load_wait       bank_pd_file_load_wait
#define bank_pd_s3_file_load_part_wait  bank_pd_file_load_part_wait
#define bank_s1_x039_base               (0x02431200 + 8 * (8 * BANK_THUNK_S1 + BANK_RT_VOICE))
#define bank_s2_x039_base               (0x02431200 + 8 * (8 * BANK_THUNK_S2 + BANK_RT_VOICE))
#define bank_pd_x039_base               (0x02431200 + 8 * (8 * BANK_THUNK_PD + BANK_RT_VOICE))
#endif

/* the ported scene C lists the force into stack buffers of 60 entries: a full list has no end mark (SF3X enum_short) */
#define BANK_LIST_ROOM      60

/* ---- the game-state bytes and flags a bank keeps ------------------------------------------------------------- */

#define BANK_GS_LEADER      0x100   /* game state +0x100: the leader (X007 loses the battle when it falls) */
#define BANK_GS_SCENARIO    0x101   /* +0x101: the scenario the engine runs as (1 Synbios, 2 Medion, 3 Julian) */
#define BANK_GS_FORCE       0x102   /* +0x102: the controlled force */
#define BANK_GS_FRONT       0x103   /* +0x103: the front mode (from the scene row; kept for a mid-battle switch) */
#define BANK_GS_GOLD        0x0C    /* +0x0C: gold (u32), the controlled force's */
#define BANK_FLAGS_ADDR     0x06030FA0      /* the event flags: 4,096 bits */
#define BANK_DEPOT_ADDR     0x060311A0      /* the storage counts (256 bytes): the controlled force's */
#define BANK_STORY_FIRST    0x400   /* flags kept per bank: 0x400-0xFFF (0x000-0x0EF force nibbles, 0x100-0x1FF system and */
#define BANK_STORY_BYTES    384     /* 0x380-0x3FF battles won are shared; 0x200-0x37F are cleared on entry) */
#define BANK_TRANSITIONS    128     /* the chronological cut's transitions, each fired once */
#define BANK_FORCES         4       /* force values 1-4 (S3's 1-3 and a fourth group) */
#define BANK_STORES         4

/* the game-state bytes +0x100..+0x103 of an inactive bank */
typedef struct {
    u8 leader, scenario, force, front;
} BankGame;

/* where a bank resumes when the cut comes back to it: scene + 1 (0: nowhere yet) and entry */
typedef struct {
    u16 scene1, entry;
} BankPlace;

/* a force's gold and storage while it isn't the controlled one */
typedef struct {
    u32 gold;
    u8 depot[256];          /* X002's counts: a nibble per item, a byte from 150 on for row flag 0x80 */
} BankStore;

/* what the layer keeps between scenes, saved with the game (the save's campaign block, docs/SAVE_FORMAT.md 3.3) */
typedef struct {
    u8 version;                             /* BANK_CAMPAIGN_VERSION */
    u8 bank;                                /* the active bank */
    u8 mode;                                /* BANK_MODE_* */
    u8 entered;                             /* bit b: bank b entered at least once (its slots below hold its own) */
    BankGame game[BANK_COUNT];              /* each bank's game-state bytes while inactive */
    BankPlace resume[BANK_COUNT];           /* each bank's resume point */
    u8 done[BANK_TRANSITIONS / 8];          /* transition k fired: bit k */
    u8 bind[BANK_FORCES + 1];               /* force f's store (0-3); [0] unused */
    u8 live;                                /* the store the live gold and storage belong to */
    u8 pad[2];
    u8 story[BANK_COUNT][BANK_STORY_BYTES]; /* each bank's flags 0x400-0xFFF while inactive */
    BankStore store[BANK_STORES];
} BankCampaign;

#define BANK_CAMPAIGN_VERSION   1
#define BANK_MODE_SINGLE    0       /* one scenario: transitions to other banks are off (detours still run) */
#define BANK_MODE_CUT       1       /* the chronological cut: transitions on */

/* ---- a bank's data (the bank file on the disc, docs/SCENARIO_BANKS.md section 3) ------------------------------ */

/* The file's head; offsets from the file's start, 0 for none. The resident part (the head up to `resident` bytes) is
 * read into the layer's buffer when the bank becomes active; the rest (new game, place names) when it is needed.
 * Big-endian, 4-aligned blocks, as the engine reads them with mov.l */
typedef struct {
    u32 magic;              /* BANK_MAGIC */
    u16 version;            /* BANK_FILE_VERSION */
    u8 bank;                /* BANK_S3 .. BANK_PD */
    u8 source;              /* the scene set whose file numbers the map takes (BANK_S1 ..; BANK_S3: no map) */
    BankGame first;         /* the game-state bytes on the bank's first entry */
    u32 resident;           /* bytes of the file the layer keeps while the bank is active */
    u16 rows;               /* scene table rows */
    u16 transitions;        /* transitions out of this bank */
    u16 portals;            /* scene numbers that lead into another bank or place */
    u16 swaps;              /* engine files the bank replaces */
    u16 shared;             /* story flags every bank shares (the outcomes one scenario passes on, CAMPAIGN.md) */
    u16 dir;                /* the bank's directory: its file id in the root directory, 0 = the root */
    u32 rows_at;            /* the scene table: rows x 16 bytes (X002's row: area, X1, battle id, X5, music, MPD,
                             * front mode, CHR; file ids of this disc) */
    u32 map_at;             /* {u16 count, u16 pad, u16 ids[count]}: the source disc's file k is this disc's ids[k]
                             * (0xFFFF: not on this disc) */
    u32 swaps_at;           /* swaps x {u16 engine file, u16 the bank's file}: X019 (monster stats), X022 (faces),
                             * X023 (shops), X033 (new-game rows), X007/X013/X014 (battle tables), FACE64M.DAT ... */
    u32 fronts_at;          /* {u16 count, u16 pad, count x 40 bytes}: X002's per-front maps (0x06030264's layout) */
    u32 npc_faces_at;       /* X002 export 67's {s16 key, u16 face, u16 face} table, key -1 ends it */
    u32 leader_faces_at;    /* {u16 S3 face, u16 the bank's face}, 0xFFFF ends it */
    u32 transitions_at;     /* transitions x BankTransition */
    u32 portals_at;         /* portals x BankPortal */
    u32 shared_at;          /* shared x u16 flag ids (0x400-0xFFF) */
    u32 new_game_at;        /* BankNewGame (not resident) */
    u32 places_at;          /* place names for the file menu: {u16 count, u16 offset per scene} (not resident) */
} BankFile;

#define BANK_MAGIC          0x42414E4B      /* 'BANK' */
#define BANK_FILE_VERSION   1

/* a transition of the chronological cut: the first time the game moves in this bank from scene `from` to `to` (a
 * warp or a scripted change), it goes to `bank`'s scene and entry instead, or (BANK_TR_RESUME) where `bank` was
 * left; the move it replaced becomes this bank's resume point. Same bank: a detour. With flag + 1 not 0, only while
 * that flag is set. A store action can come with it (the forces joining or parting at that point of the story) */
typedef struct {
    u16 from, to;
    u16 scene, entry;
    u16 flag1;              /* flag + 1, 0 = no condition */
    u8 bank;                /* target bank | BANK_TR_RESUME */
    u8 done;                /* its bit in BankCampaign.done */
    u8 store_action;        /* BANK_STORE_* or 0 */
    u8 store_a, store_b;    /* the forces it acts on */
    u8 pad;
} BankTransition;

#define BANK_TR_RESUME      0x80
#define BANK_STORE_MERGE    1       /* force b's store joins force a's */
#define BANK_STORE_SPLIT    2       /* force a gets a store of its own again */

/* a portal: scene number `number` in this bank leads to another bank's (or this bank's) scene and entry; with
 * BANK_PORTAL_NEW_GAME the target bank's new game runs first */
typedef struct {
    u16 number;
    u8 bank, flags;
    u16 scene, entry;
} BankPortal;

#define BANK_PORTAL_NEW_GAME    1

/* a bank's new game: where it starts, who joins, the starting gold; then X033's start rows (32 bytes each, 0xFF
 * ends them) in the bank's own X033 (a swap) or here */
typedef struct {
    u16 scene, entry;
    u32 gold;
    u8 joins;               /* how many ids follow */
    u8 ids[3];              /* (more follow, padded to 4) */
} BankNewGame;

/* ---- the layer ------------------------------------------------------------------------------------------------- */

#if OPT_SCENARIO_BANKS
/* the state (resident; banks.c) */
extern BankCampaign bank_campaign;

/* power-on and reset: bank 0 active, everything cleared */
void bank_reset(void);
/* the active bank */
u32 bank_current(void);
/* go to bank b at (scene, entry): the switch (section 7 of the doc). 0, or -1 when b has no bank file */
s32 bank_enter(u32 b, u32 scene, u32 entry);
/* X002's scene loop, before it reads the row: the cut's transitions and portals for the move from the scene that
 * ran last to game state +0x10. 1 when the move went elsewhere (the bank may have changed), else 0 */
s32 bank_scene_request(void);
/* a new game in bank b (after X002's own new-game clear and X033's set-up): the bank's start, joins, gold */
void bank_new_game(u32 b, u32 mode);
/* the save's campaign block: before a save is written (the live store written back), after one is read */
void bank_before_save(void);
s32 bank_after_load(const BankCampaign *saved, u32 version);
/* file ids: a source disc's id to this disc's (the map of the active bank, if it maps that source) */
u32 bank_file(u32 source, u32 id);
/* an engine file the active bank replaces (1ST's loader asks for every load), else id itself */
u32 bank_swap_file(u32 id);
/* the live gold and storage follow the controlled force (game state +0x102): after anything that changes it */
void bank_store_sync(void);
/* the scene event (the user, 11 Nov 2026): force b's store joins force a's (gold and items added); a split gives
 * force a a store of its own again, with the gold and items the scene names (none by default) */
void bank_store_merge(u32 a, u32 b);
void bank_store_split(u32 a, u32 gold);
/* the active bank's tables for the engine (0: the engine's own) */
const u8 *bank_rows(void);
const u8 *bank_fronts(u32 *count);
const u8 *bank_npc_faces(void);
u32 bank_leader_face(u32 s3_face);
#endif

#endif
