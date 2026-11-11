/* The scenario layer (include/banks.h, docs/SCENARIO_BANKS.md): the active bank, the switch between banks, the
 * chronological cut's transitions, each force's gold and storage, and the ported S1/S2/PD scene C's file loads and
 * force lists, which SF3X served from cartridge RAM.
 *
 * A prototype behind OPT_SCENARIO_BANKS (off in every profile): no module calls it yet (the hooks are listed in the
 * doc's section 10), so it is compiled only to check it and to measure it. It lives in work RAM with its state (the
 * no-cartridge target: the doc's section 8). Original code it calls is named by its address, as in the modules' C. */
#include "sf3.h"
#include "banks.h"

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
#define FORCE_NIBBLE_BYTES  30                                  /* flags 0x000-0x0EF: characters 0-59 */
#define GOLD_MAX            999999                              /* X023's limit */
#define ITEM_KINDS          300                                 /* X002's counts cover items 0-299 */

#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20 */
#define x002_force_join     CALLF(0x0602A114, s32, (s32))          /* export 23 */
#define x002_count          CALLF(0x0602C140, s32, (u8 *, s32))    /* an item's count in a counts table */
#define x002_count_set      CALLF(0x0602C1A0, s32, (u8 *, s32, s32))  /* set, clamped to 9 or 99 (-1 then) */
#define x039_voice          CALLF(0x060C0100, s32, (s32, s32))     /* X039 export 0: a voice clip (id, sector) */
#define fs_dir_change       CALLF(FN1ST(0x06019914), s32, (s32, const u32 *))  /* GFS: a directory read in */
#define fs_dirtab_set       CALLF(FN1ST(0x060199BC), s32, (const u32 *))       /* GFS: the table registered */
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
/* the resident buffer: the largest bank's resident part, whole sectors (S2's: section 8) */
#ifndef BANK_BUFFER_BYTES
#define BANK_BUFFER_BYTES   (4 * 2048)
#endif
/* the directory table GFS reads a bank's directory into (1ST's own: 0x514 entries at 0x06024620; section 4) */
#ifndef BANK_DIR_TABLE
#define BANK_DIR_TABLE      0x06024620
#endif
#ifndef BANK_DIR_ENTRIES
#define BANK_DIR_ENTRIES    0x514
#endif

static const u16 bank_file_ids[BANK_COUNT] = { BANK_FILE_S3, BANK_FILE_S1, BANK_FILE_S2, BANK_FILE_PD };

/* ---- the state ---------------------------------------------------------------------------------------------- */

BankCampaign bank_campaign;                                    /* saved with the game */
static u32 bank_buffer[BANK_BUFFER_BYTES / 4];                 /* the active bank's resident part */
static const BankFile *bank_block;                             /* 0: the engine's own tables (bank 0) */
static u32 bank_last = 0xFFFFFFFF;                             /* bank << 16 | the scene that ran last */
static u32 bank_dir_now;                                       /* the directory GFS has: 0 the root */
static u32 bank_file_miss;                                     /* the last id the map didn't have (SF3X PORT_MISS) */

static const u8 *at(u32 offset) { return offset && bank_block ? (const u8 *)bank_block + offset : 0; }

/* ---- the active bank's data --------------------------------------------------------------------------------- */

/* GFS's directory for bank file f: the root, or the bank's own directory (the root's S3 files first, so the engine's
 * file ids stay the same, then the bank's: section 4). Back to the root through the directory's parent entry (1) */
static void bank_directory(u32 dir)
{
    static const u32 desc[3] = { 0, BANK_DIR_ENTRIES, BANK_DIR_TABLE };
    if (dir == bank_dir_now) return;
    if (bank_dir_now) fs_dir_change(1, desc);
    if (dir) fs_dir_change(dir, desc);
    fs_dirtab_set(desc);
    bank_dir_now = dir;
}

/* the bank's resident part into the buffer, X002's scene table pointer, the directory; -1 for a bank whose file is
 * missing or doesn't fit */
static s32 bank_load_block(u32 b)
{
    const BankFile *f = (const BankFile *)bank_buffer;
    u32 id = bank_file_ids[b];
    bank_block = 0;
    if (id) {
        bank_directory(0);                                   /* bank files are in the root */
        s1st_load_at(id, (u32)bank_buffer, 0, BANK_BUFFER_BYTES);
        if (f->magic != BANK_MAGIC || f->version != BANK_FILE_VERSION || f->bank != b
            || f->resident > BANK_BUFFER_BYTES)
            return -1;
        bank_block = f;
        bank_directory(f->dir);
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

/* a face S3's tables name (the leader's portrait by force, X002 export 67) as the active bank numbers it */
u32 bank_leader_face(u32 s3_face)
{
    const u16 *p = bank_block ? (const u16 *)at(bank_block->leader_faces_at) : 0;
    for (; p && p[0] != 0xFFFF; p += 2)
        if (p[0] == s3_face) return p[1];
    return s3_face;
}

/* ---- file ids ----------------------------------------------------------------------------------------------- */

u32 bank_file(u32 source, u32 id)
{
    const u16 *m = bank_block && bank_block->source == source ? (const u16 *)at(bank_block->map_at) : 0;
    if (m && id < m[0] && m[2 + id] != 0xFFFF) return m[2 + id];
    bank_file_miss = id;
    return id;
}

u32 bank_swap_file(u32 id)
{
    const u16 *p = bank_block ? (const u16 *)at(bank_block->swaps_at) : 0;
    u32 k;
    for (k = 0; p && k < bank_block->swaps; k++, p += 2)
        if (p[0] == id) return p[1];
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

BANK_PORT_CALLS(s1, BANK_S1)
BANK_PORT_CALLS(s2, BANK_S2)
BANK_PORT_CALLS(pd, BANK_PD)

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

/* ---- gold and storage per force ----------------------------------------------------------------------------- */

static void store_out(u32 s)                                   /* the live values into store s */
{
    BankStore *st = &bank_campaign.store[s];
    u32 k;
    st->gold = MEM32((u32)GS + BANK_GS_GOLD);
    for (k = 0; k < 256; k++) st->depot[k] = DEPOT[k];
}

static void store_in(u32 s)                                    /* store s made the live values */
{
    BankStore *st = &bank_campaign.store[s];
    u32 k;
    MEM32((u32)GS + BANK_GS_GOLD) = st->gold;
    for (k = 0; k < 256; k++) DEPOT[k] = st->depot[k];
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
    store_out(bank_campaign.live);
    store_in(s);
}

/* force b's store joins force a's: gold added (to X023's limit, the rest stays behind), each item's count added (to
 * X002's 9 or 99, the rest stays in b's store for a later split); every force bound to b's store then uses a's */
void bank_store_merge(u32 a, u32 b)
{
    u32 sa = store_of(a), sb = store_of(b), f, k, g;
    s32 n, was;
    BankStore *A = &bank_campaign.store[sa], *B = &bank_campaign.store[sb];
    if (sa == sb) return;
    store_out(bank_campaign.live);
    g = A->gold + B->gold;
    A->gold = g > GOLD_MAX ? GOLD_MAX : g;
    B->gold = g - A->gold;
    for (k = 1; k < ITEM_KINDS; k++) {
        n = x002_count(B->depot, k);
        if (n <= 0) continue;
        was = x002_count(A->depot, k);
        x002_count_set(A->depot, k, was + n);
        x002_count_set(B->depot, k, n - (x002_count(A->depot, k) - was));
    }
    for (f = 1; f <= BANK_FORCES; f++)
        if ((bank_campaign.bind[f] & (BANK_STORES - 1)) == sb) bank_campaign.bind[f] = sa;
    store_in(store_of(GS[BANK_GS_FORCE]));
}

/* force a gets its own store again (force f's own is store f - 1, holding what a merge left behind), with gold
 * taken from the store it shared (as much as it has) */
void bank_store_split(u32 a, u32 gold)
{
    u32 from = store_of(a), own = (a - 1) & (BANK_STORES - 1);
    BankStore *F, *O;
    if (from == own) return;
    store_out(bank_campaign.live);
    F = &bank_campaign.store[from]; O = &bank_campaign.store[own];
    if (gold > F->gold) gold = F->gold;
    F->gold -= gold;
    O->gold += gold;
    bank_campaign.bind[a] = own;
    store_in(store_of(GS[BANK_GS_FORCE]));
}

/* ---- the switch --------------------------------------------------------------------------------------------- */

/* the live story flags (0x400-0xFFF) into bank `from`'s slot and bank `to`'s out of its own (zero on its first
 * entry); the shared ones keep their live value */
static void story_switch(u32 from, u32 to, const u16 *shared, u32 nshared)
{
    u8 *live = FLAGS + (BANK_STORY_FIRST >> 3), *old = bank_campaign.story[from], *now = bank_campaign.story[to];
    u32 k, f, bit;
    for (k = 0; k < BANK_STORY_BYTES; k++) {
        old[k] = live[k];
        live[k] = bank_campaign.entered & (1 << to) ? now[k] : 0;
    }
    for (k = 0; k < nshared; k++) {
        f = shared[k] - BANK_STORY_FIRST;
        if (f >= BANK_STORY_BYTES * 8) continue;
        bit = 1 << (f & 7);
        live[f >> 3] = (live[f >> 3] & ~bit) | (old[f >> 3] & bit);
    }
}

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
        store_out(c->live);                                  /* the controlled force's gold and storage */
        c->game[cur].leader = gs[BANK_GS_LEADER];
        c->game[cur].scenario = gs[BANK_GS_SCENARIO];
        c->game[cur].force = gs[BANK_GS_FORCE];
        c->game[cur].front = gs[BANK_GS_FRONT];
        story_switch(cur, b, shared, n);
        c->entered |= 1 << cur;
        if (c->entered & (1 << b)) {
            gs[BANK_GS_LEADER] = c->game[b].leader;
            gs[BANK_GS_SCENARIO] = c->game[b].scenario;
            gs[BANK_GS_FORCE] = c->game[b].force;
            gs[BANK_GS_FRONT] = c->game[b].front;
        } else if (bank_block) {
            gs[BANK_GS_LEADER] = bank_block->first.leader;
            gs[BANK_GS_SCENARIO] = bank_block->first.scenario;
            gs[BANK_GS_FORCE] = bank_block->first.force;
            gs[BANK_GS_FRONT] = bank_block->first.front;
        }
        c->entered |= 1 << b;
        c->bank = b;
        LAST_AREA = -1;                                      /* areas are numbered per bank: a new area */
        store_in(store_of(gs[BANK_GS_FORCE]));
    }
    GS_SCENE = scene;
    GS_ENTRY = entry;
    return 0;
}

/* the cut's transitions out of the active bank for the move last -> to (BankTransition) */
static s32 bank_transition(u32 from, u32 to)
{
    BankCampaign *c = &bank_campaign;
    const BankTransition *t = bank_block ? (const BankTransition *)at(bank_block->transitions_at) : 0;
    BankTransition tr;
    u32 k, b, cur = c->bank, sc, en, f;
    for (k = 0; t && k < bank_block->transitions; k++, t++) {
        if (t->from != from || t->to != to) continue;
        if (c->done[t->done >> 3] & (1 << (t->done & 7))) continue;
        if ((f = t->flag1) && !(FLAGS[((f - 1) & 0xFFF) >> 3] & (1 << ((f - 1) & 7)))) continue;
        b = t->bank & ~BANK_TR_RESUME;
        if (b == cur && !(t->bank & BANK_TR_RESUME)) {      /* a detour in the bank */
            c->done[t->done >> 3] |= 1 << (t->done & 7);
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
        c->resume[cur].scene1 = to + 1;
        c->resume[cur].entry = GS_ENTRY;
        if (bank_enter(b, sc, en) < 0) continue;             /* (the old block is back: t still valid) */
        c->done[tr.done >> 3] |= 1 << (tr.done & 7);
        if (tr.store_action == BANK_STORE_MERGE) bank_store_merge(tr.store_a, tr.store_b);
        else if (tr.store_action == BANK_STORE_SPLIT) bank_store_split(tr.store_a, 0);
        return 1;
    }
    return 0;
}

s32 bank_scene_request(void)
{
    const BankPortal *p;
    BankPortal pt;
    u32 to = (u16)GS_SCENE, k, moved = 0;
    if (bank_last >> 16 == bank_campaign.bank && (bank_last & 0xFFFF) != to)
        moved = bank_transition(bank_last & 0xFFFF, to);
    to = (u16)GS_SCENE;
    p = bank_block ? (const BankPortal *)at(bank_block->portals_at) : 0;
    for (k = 0; p && k < bank_block->portals; k++, p++) {
        if (p->number != to) continue;
        pt = *p;                                             /* the switch replaces the buffer p points into */
        if (bank_enter(pt.bank, pt.scene, pt.entry) == 0) {
            if (pt.flags & BANK_PORTAL_NEW_GAME) bank_new_game(pt.bank, bank_campaign.mode);
            moved = 1;
        }
        break;
    }
    bank_last = bank_campaign.bank << 16 | (u16)GS_SCENE;
    bank_store_sync();                                       /* scenes change the controlled force (S3's X1LECHA) */
    return moved;
}

/* ---- new game, saves --------------------------------------------------------------------------------------- */

static void campaign_clear(u32 mode)
{
    u8 *p = (u8 *)&bank_campaign;
    u32 k;
    for (k = 0; k < sizeof bank_campaign; k++) p[k] = 0;
    bank_campaign.version = BANK_CAMPAIGN_VERSION;
    bank_campaign.mode = mode;
    for (k = 1; k <= BANK_FORCES; k++) bank_campaign.bind[k] = k - 1;   /* force f: store f - 1 */
    bank_campaign.live = 0;
}

void bank_reset(void)
{
    campaign_clear(BANK_MODE_SINGLE);
    bank_last = 0xFFFFFFFF;
    bank_load_block(BANK_S3);
}

/* after X002's new game (its clear and X033's set-up from the bank's start rows): the bank's leader, scenario and
 * force bytes, its members alone in the force, its gold, its first scene (read from the bank file's new-game part,
 * which isn't resident: the scene file's area is free at this point of a new game) */
#define NEW_GAME_SCRATCH    0x0605E000                           /* the scene file's area (X1, loaded after this) */
void bank_new_game(u32 b, u32 mode)
{
    const BankNewGame *ng;
    u8 *gs = GS;
    u32 k, ofs;
    campaign_clear(mode);
    bank_campaign.bank = b;
    bank_campaign.entered = 1 << b;
    if (bank_load_block(b) < 0 || !bank_block || !(ofs = bank_block->new_game_at)) return;
    gs[BANK_GS_LEADER] = bank_block->first.leader;
    gs[BANK_GS_SCENARIO] = bank_block->first.scenario;
    gs[BANK_GS_FORCE] = bank_block->first.force;
    bank_campaign.live = store_of(gs[BANK_GS_FORCE]);       /* the gold and storage below are that force's */
    /* the new-game part: one sector read into the scene area (the builder keeps it inside one sector) */
    s1st_load_at(bank_file_ids[b], NEW_GAME_SCRATCH, ofs & ~2047, 2048);
    ng = (const BankNewGame *)(NEW_GAME_SCRATCH + (ofs & 2047));
    LAST_AREA = -1;
    for (k = 0; k < FORCE_NIBBLE_BYTES; k++) FLAGS[k] = 0;   /* every character out of the forces */
    for (k = 0; k < ng->joins; k++) x002_force_join(ng->ids[k]);
    MEM32((u32)gs + BANK_GS_GOLD) = ng->gold;
    GS_SCENE = ng->scene;
    GS_ENTRY = ng->entry;
    bank_last = 0xFFFFFFFF;
}

void bank_before_save(void)
{
    store_out(bank_campaign.live);
}

/* after a save is read: its campaign block (or, for a save without one, the bank its version word names: 0xF31x
 * S1, 0xF32x S2, else S3), the bank's block and directory, the live store */
s32 bank_after_load(const BankCampaign *saved, u32 version)
{
    const u8 *s = (const u8 *)saved;
    u8 *d = (u8 *)&bank_campaign;
    u32 k, v = version & 0xFFF0;
    if (saved && saved->version == BANK_CAMPAIGN_VERSION) {
        for (k = 0; k < sizeof bank_campaign; k++) d[k] = s[k];
    } else {
        campaign_clear(BANK_MODE_SINGLE);
        bank_campaign.bank = v == 0xF310 ? BANK_S1 : v == 0xF320 ? BANK_S2 : BANK_S3;
        bank_campaign.entered = 1 << bank_campaign.bank;
        bank_campaign.live = store_of(GS[BANK_GS_FORCE]);
    }
    bank_last = 0xFFFFFFFF;
    LAST_AREA = -1;
    return bank_load_block(bank_campaign.bank);
}

#endif
