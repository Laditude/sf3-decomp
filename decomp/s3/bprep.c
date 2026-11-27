/* The battle preparation screen (switch OPT_BATTLE_PREP; decomp/include/battle_prep.h): an overlay of its own, linked at
 * 0x06078000 (the field's overlay slot) by tools/decomp/bprep_build.py, on the disc as _BPREP.BIN with its pictures.
 * X002's main loop loads and calls it in a battle's load (x002_main: a fresh battle after a field scene, the battle's
 * music already playing, before the battle's module set is read), with the screen black.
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
 * with RESERVES_ALWAYS after its level fit, as x012_battle_deploy does it). The buttons are the player's own masks: the
 * confirm buttons that are not the menu button (C by default) choose a member or take one out, cancel (B) takes one
 * out; Start, or a choice past the limit (no error sound: BP4), opens "Are you ready for battle?" with "You still have
 * room in your force." under the limit; Yes writes the force (X002 export 22: the chosen members active, the rest of the
 * force in the reserve) and leaves, No (or cancel) returns. The leader (game state +0x100) and Gracia (0x1F) are locked
 * in when the game would deploy them (BP1 a), with RESERVES_ALWAYS every hero (0, 0x14, 7) too, as X026's x026_locked;
 * the refusal is X026's sound 0x202. The pick order (BP22) goes to X012 through BPREP_PICKS. Left as it opened, the
 * screen writes nothing: the battle deploys exactly as without it.
 *
 * The text is X003's (resident): the text system set up here (X003 export 0: its windows, elements and its two tasks;
 * X007 sets it up again for the battle) and its two tasks taken out again as the screen leaves; the windows are NBG1
 * inside line window 0, so NBG1 stays on beside the picture. Memory: the overlay and its state 0x06078000-0x0607FFFF,
 * the picture and then the FACE32 file at 0x06080000, a face decompressed at BUF (all in the field set's places, which
 * the battle set is read over next) */
#include "sf3.h"
#include "battle_prep.h"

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
#define x002_class_tier     CALLF(0x0602A1BC, s32, (s32))          /* export 37: 2 above class 71, 1 above 31 */
#define x002_eff_level      CALLF(0x0602A3A8, s32, (s32))          /* export 78: the effective level (the fit's) */
/* X003 (text and windows, resident; its exports at 0x06036800 + 12 k) */
#define x003_init           CALLF(0x06036800, void, (s32))         /* export 0: the text system set up, its two tasks */
#define x003_window_open    CALLF(0x06036824, u8 *, (s32, s32, s32, s32, s32))   /* export 3: (centre x, y, w, h, kind) */
#define x003_window_open_se CALLF(0x06036818, u8 *, (s32, s32, s32, s32, s32))   /* export 2: the same with its sound */
#define x003_window_close_se CALLF(0x06036830, void, (u8 *))       /* export 4: closed, with its sound */
#define x003_window_close   CALLF(0x0603683C, void, (u8 *))        /* export 5: closed (its elements and cursors freed) */
#define x003_elem_new       CALLF(0x06036878, u8 *, (void))        /* export 10: an element (0: none free) */
#define x003_elem_attach    CALLF(0x06036884, void, (u8 *, u8 *, s32))   /* export 11: added to a window as type */
#define x003_string         CALLF(0x060368C0, void, (const char *, u8 *, s32, s32))   /* export 16: ASCII at (x, y) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24 */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour */
#define x003_cursor_new     CALLF(0x06036980, u8 *, (u8 *, s32, s32, s32, s32))   /* export 32: (window, 0 a box w x h,
                                                                      1 the hand turned by w) */
#define x003_cursor_move    CALLF(0x0603698C, void, (u8 *, s32, s32, s32))   /* export 33: (cursor, x, y, colour) */
#define x003_cursor_free    CALLF(0x06036998, void, (u8 *))        /* export 34 */
#define FONT                (MEM32(0x00200000))     /* the bank's font: 26 bytes a code from 32, its width first */

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x18 the battle, +0x100 the leader, +0x102
                                                         * the force; +0x104 confirm, +0x106 cancel, +0x108 menu */
#define PAD_PRESS           MEM16(0x060214AE)       /* pressed this frame (and repeating) */
#define PAD_EDGE            MEM16(0x060214B0)       /* newly pressed */
#define PAD_START           0x0800
#define PAD_LEFT            0x4000
#define PAD_RIGHT           0x8000
#define PAD_UP              0x1000
#define PAD_DOWN            0x2000
#define SE_MOVE             0x200                   /* X026's sounds: the cursor, a choice, a refusal; a page (the PD's) */
#define SE_PICK             0x201
#define SE_REFUSE           0x202
#define SE_PAGE             0x203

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
#define COLS                8                       /* the grid: 8 across, 3 rows a page (BP16) */
#define ROWS                3
#define CELLS               (COLS * ROWS)
#define CELL_W              36                      /* X026's spacing */
#define CELL_H              34
#define GRID_X              160                     /* the window: the mockup's top one (its content 294 x 100 at 13, 10) */
#define GRID_Y              60
#define GRID_W              293                     /* X026's party window 149 wide for 4 columns, 4 columns more */
#define GRID_H              101
#define CURSOR_COLOUR       23                      /* X026's */
#define MEMBERS_MAX         60
#define Q_X                 160                     /* the prompt's window (centre); its width from the text */
#define Q_Y                 168
#define TEXT_WHITE          7

static u16 saved_regs[VREGS_BYTES / 2];
static u16 saved_cram[3][256];                      /* palettes 1, 2 and 5 */

static struct {
    s16 n;                                          /* the force's members (ids in id order) */
    s8 id[MEMBERS_MAX];
    u8 chosen[MEMBERS_MAX];                         /* by member: 0 or its place in the pick order + 1 */
    u8 locked[MEMBERS_MAX];
    s16 limit, picks;                               /* the battle's force slots; how many are chosen */
    s8 order0[MEMBERS_MAX];                         /* the opening choice's pick order (members), to tell a change */
    s16 picks0;
    s16 page, pages, col, row;                      /* the cursor */
    u8 *win, *cursor, *arrow_l, *arrow_r;
    u8 *cell[CELLS];                                /* the cells' elements */
    s16 hface[CELLS];                               /* their face textures (-1 none) */
    u32 vface[CELLS];
    s16 hblank;                                     /* an 8 x 8 texture of colour 0 (nothing drawn): an empty cell */
    u32 vblank;
    u32 tasks[2];                                   /* X003's two tasks as its set-up added them */
    s32 faces_ok;
} S;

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
 * error screen after 300 frames: ENGINE_NOTES "1ST's load job counts a read done"); X002 has just read this file's first
 * part */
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
/* the force's table as X012 deploys it (x012_table 0x06075F88 for the force's own index: battle ids above 109 use only
 * this force's table; table 5 in place of the active one while flag 0x244 is set, x012_table_index) and its limit: the
 * force member slots (code -1) with a cell (x not -1), those x012_deploy_members fills. 0 when there is none */
static s32 battle_limit(s32 g)
{
    u8 *gs = GS;
    u32 *p = *(u32 **)MEM32(0x0605E024);
    s32 k = g, act = 0, i, n = 0;
    u8 *t, *sl;
    if (MEMS16(gs + 0x18) > 109) act = gs[0x102];
    else
        for (i = 0; i <= 3; i++)
            if (p[i]) {
                act = i + 1;
                break;
            }
    if (k == act && x002_flag(0x244)) k = 5;
    t = (u8 *)p[k - 1];
    if (!t) return 0;
    for (i = 0; i < MEMS16(t); i++) {
        sl = t + i * 52 + 10;
        if (MEMS16(sl) == -1 && MEMS16(sl + 2) != -1) n++;
    }
    return n;
}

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

/* the force, the limit and the opening choice (BP3 A: what the game would deploy now). With RESERVES_ALWAYS a force over
 * the limit is first brought down to it as x012_battle_deploy does (X002's fit 0x0602A840: the active member of lowest
 * effective level, the last of equals, to the reserve, never the force's hero or 31; at most 21 passes), here on the
 * list only; then the active members with HP, in id order, up to the limit (x012_deploy_members skips those without).
 * The locks (BP1 a): the leader and Gracia, with RESERVES_ALWAYS every hero, when chosen here. 0: no screen (no table
 * for the force, or nobody in it) */
__attribute__((optimize("no-bit-tests")))   /* the locks' == chain as compares: a bit mask needs libgcc's variable shift */
static s32 force_read(void)
{
    u8 *gs = GS;
    s16 ids[MEMBERS_MAX + 2];
    u8 on[MEMBERS_MAX];
    s32 g = gs[0x102], n, i, k, best, bl, lv, ld, act;
    if (g < 1 || g > 4) return 0;
    S.limit = battle_limit(g);
    n = x002_members(0, ids);
    if (S.limit <= 0 || n <= 0) return 0;
    if (n > MEMBERS_MAX) n = MEMBERS_MAX;
    S.n = n;
    for (act = 0, i = 0; i < n; i++) {
        S.id[i] = ids[i];
        on[i] = active(ids[i]);
        act += on[i];
    }
    if (OPT(RESERVES_ALWAYS) && act > S.limit) {
        ld = gs[0x100];
        if ((s32)(x002_nibble(ld * 4) & 7) != g) {
            if ((s32)(x002_nibble(0) & 7) == g) ld = 0;
            else if ((s32)(x002_nibble(0x14 * 4) & 7) == g) ld = 0x14;
            else if ((s32)(x002_nibble(7 * 4) & 7) == g) ld = 7;
        }
        for (k = 0; k <= 20 && act > S.limit; k++) {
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
    for (i = 0; i < n; i++) {
        S.chosen[i] = 0;
        S.locked[i] = 0;
        if (on[i] && hp(S.id[i]) > 0 && S.picks < S.limit) {
            pick(i);
            k = S.id[i];
            S.locked[i] = k == gs[0x100] || k == 0x1F || (OPT(RESERVES_ALWAYS) && (k == 0 || k == 0x14 || k == 7));
        }
    }
    for (i = 0; i < n; i++)
        if (S.chosen[i]) S.order0[S.chosen[i] - 1] = i;
    S.picks0 = S.picks;
    return 1;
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
 * order for X012 (BPREP_PICKS); nothing when the choice is the opening one */
static void force_write(void)
{
    u8 *gs = GS, *pk = (u8 *)BPREP_PICKS;
    s32 i, g = gs[0x102], n = 0;
    u32 v;
    if (!changed()) return;
    for (i = 0; i < S.n; i++) {
        v = x002_nibble(S.id[i] * 4);
        x002_nibble_set(S.id[i] * 4, S.chosen[i] ? v & 7 : (v & 7) | 8);
    }
    for (i = 0; i < S.n; i++)
        if (S.chosen[i] && S.chosen[i] <= BPREP_PICKS_MAX) {
            pk[5 + S.chosen[i]] = S.id[i];
            n++;
        }
    MEM16(pk + 2) = MEM16(gs + 0x18);
    pk[4] = g;
    pk[5] = n;
    MEM16(pk) = BPREP_PICKS_MAGIC;
}

/* ---- the faces and the grid ------------------------------------------------------------------------------------ */
/* the force's FACE32 file (A, B, C by the force, as X026) at FACE_FILE, its palette into palette 1 and at half
 * brightness into palette 2 (both saved first) */
static void faces_load(void)
{
    s32 g = GS[0x102], i;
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

/* the page's cells: each member's face, coloured or faded, an empty cell nothing (the textures of the page before freed
 * and made for this one) */
static void cells_draw(void)
{
    s32 c, m, off;
    for (c = 0; c < CELLS; c++) {
        if (S.hface[c] >= 0) s1st_tex_free(S.hface[c]);
        S.hface[c] = -1;
    }
    for (c = 0; c < CELLS; c++) {
        m = S.page * CELLS + c;
        off = m < S.n ? face_of(S.id[m]) : 0;
        if (off) {
            s1st_decompress(FACE_FILE + off, BUF);
            S.hface[c] = s1st_handle_alloc();
            S.vface[c] = s1st_tex_set(S.hface[c], 32, 32, 2, BUF, 64);
            if (!S.vface[c]) {
                s1st_tex_free(S.hface[c]);
                S.hface[c] = -1;
            }
        }
        if (S.hface[c] >= 0)
            cell_pic(S.cell[c], S.vface[c], 0x420, 0xE0, COLR_FACE(S.chosen[m] ? PAL_FACES : PAL_FADED));
        else
            cell_pic(S.cell[c], S.vblank, 0x108, 0xA0, 0x2000);
    }
}

/* one cell's colouring after a choice */
static void cell_colour(s32 m)
{
    s32 c = m - S.page * CELLS;
    if (c < 0 || c >= CELLS || S.hface[c] < 0) return;
    MEM16(S.cell[c] + 22) = COLR_FACE(S.chosen[m] ? PAL_FACES : PAL_FADED);
    MEM16(S.cell[c] + 46) = 0;
}

/* the page arrows (the hand, as X026's reserve arrows: turned by 0x8000 - a, 0xC000 up and 0x4000 down there): left
 * while a page is before, right while one is after, on the window's side frames */
static void arrows(void)
{
    if (S.page > 0) {
        if (!S.arrow_l) {
            S.arrow_l = x003_cursor_new(S.win, 1, 0, 0, 0);
            x003_cursor_move(S.arrow_l, -GRID_W / 2 - 1, 0, 0);
        }
    } else if (S.arrow_l) {
        x003_cursor_free(S.arrow_l);
        S.arrow_l = 0;
    }
    if (S.page + 1 < S.pages) {
        if (!S.arrow_r) {
            S.arrow_r = x003_cursor_new(S.win, 1, 0x8000, 0, 0);
            x003_cursor_move(S.arrow_r, GRID_W / 2 + 1, 0, 0);
        }
    } else if (S.arrow_r) {
        x003_cursor_free(S.arrow_r);
        S.arrow_r = 0;
    }
}

static void cursor_place(void)
{
    x003_cursor_move(S.cursor, 2 + S.col * CELL_W, -1 + S.row * CELL_H, CURSOR_COLOUR);
}

/* the grid's window, its cells' elements, the cursor on the first member */
static s32 grid_open(void)
{
    s32 c;
    u8 *e;
    S.win = x003_window_open(GRID_X, GRID_Y, GRID_W, GRID_H, 0);
    if (!S.win) return 0;
    S.hblank = s1st_handle_alloc();
    S.vblank = s1st_tex_set(S.hblank, 8, 8, 2, (u32)-1, 64);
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
    for (S.pages = 0, c = 0; c < S.n; c += CELLS) S.pages++;   /* (no division: libgcc's isn't linked) */
    S.page = S.col = S.row = 0;
    cells_draw();
    S.cursor = x003_cursor_new(S.win, 0, CELL_W, CELL_W, 0);
    cursor_place();
    arrows();
    return 1;
}

/* the cursor moved (0 left, 1 right, 2 up, 3 down) over the members' cells; Right past a page's last column to the next
 * page's first, Left past its first to the page before's last (BP16); onto a short last row or page: its last member */
static void cursor_move(s32 dir)
{
    s32 col = S.col, row = S.row, page = S.page, m, k;
    if (dir == 0) {
        if (--col < 0) {
            if (page == 0) return;
            page--;
            col = COLS - 1;
        }
    } else if (dir == 1) {
        if (++col >= COLS) {
            if (page + 1 >= S.pages) return;
            page++;
            col = 0;
        } else if (page * CELLS + row * COLS + col >= S.n)
            return;
    } else if (dir == 2) {
        if (--row < 0) return;
    } else if (++row >= ROWS || page * CELLS + row * COLS >= S.n)
        return;
    m = page * CELLS + row * COLS + col;
    if (m >= S.n) {
        k = S.n - 1 - page * CELLS;
        row = k >> 3;
        col = k & (COLS - 1);
    }
    s1st_sound(page != S.page ? SE_PAGE : SE_MOVE);
    S.col = col;
    S.row = row;
    if (page != S.page) {
        S.page = page;
        cells_draw();
        arrows();
    }
    cursor_place();
}

/* ---- the prompt ------------------------------------------------------------------------------------------------ */
static s32 width(const char *s)
{
    s32 w = 0;
    while (*s) w += MEM16(FONT + (*s++ - 32) * 26);
    return w;
}

/* "Are you ready for battle?" Yes / No (with "You still have room in your force." under the limit: BP4); left / right
 * choose, confirm or Start takes the choice, cancel is No. 1 yes */
static s32 ready(void)
{
    static const char q1[] = "Are you ready for battle?", q2[] = "You still have room in your force.", yes[] = "Yes",
                      no[] = "No";
    s32 room = 0, lines, w, h, y, bw, sel = 0, x[2], k;
    u16 pad;
    u8 *win, *cur;
    if (S.picks < S.limit)                          /* under the limit, with someone left who could be added */
        for (k = 0; k < S.n; k++)
            if (!S.chosen[k] && hp(S.id[k]) > 0) room = 1;
    lines = room ? 2 : 1;
    w = width(q1);
    if (room && width(q2) > w) w = width(q2);
    w += 24;
    h = 16 * (lines + 1) + 12;
    win = x003_window_open_se(Q_X, Q_Y, w, h, 0);
    if (!win) return 1;
    x003_style_reset();
    x003_colour(TEXT_WHITE);
    x003_string(q1, win, (w - width(q1)) / 2, 2);
    if (room) x003_string(q2, win, (w - width(q2)) / 2, 18);
    y = 16 * lines + 10;
    bw = (width(yes) > width(no) ? width(yes) : width(no)) + 12;
    x[0] = w / 2 - 34;
    x[1] = w / 2 + 34;
    x003_string(yes, win, x[0] - width(yes) / 2, y);
    x003_string(no, win, x[1] - width(no) / 2, y);
    cur = x003_cursor_new(win, 0, bw, 18, 0);
    x003_cursor_move(cur, x[0] - bw / 2, y - 2, CURSOR_COLOUR);
    for (;;) {
        s1st_frame_wait(1);
        pad = PAD_PRESS;
        k = -1;
        if (pad & PAD_LEFT) k = 0;
        if (pad & PAD_RIGHT) k = 1;
        if (k >= 0 && k != sel) {
            sel = k;
            s1st_sound(SE_MOVE);
            x003_cursor_move(cur, x[sel] - bw / 2, y - 2, CURSOR_COLOUR);
        }
        pad = PAD_EDGE;
        if (pad & (MEM16(GS + 0x104) | PAD_START)) break;
        if (pad & MEM16(GS + 0x106)) {
            sel = 1;
            break;
        }
    }
    s1st_sound(SE_PICK);
    x003_window_close_se(win);
    return sel == 0;
}

/* ---- the screen ------------------------------------------------------------------------------------------------ */
/* the pad until the prompt's Yes: the cursor, a member chosen or taken out (the toggle: the confirm buttons that are
 * not the menu button, C by default; cancel takes out), a refusal for a locked member or one without HP, the prompt
 * for Start or a choice past the limit */
static void screen(void)
{
    u16 pad, toggle, cancel;
    s32 m;
    for (;;) {
        s1st_frame_wait(1);
        pad = PAD_PRESS;
        if (pad & PAD_LEFT) cursor_move(0);
        else if (pad & PAD_RIGHT) cursor_move(1);
        else if (pad & PAD_UP) cursor_move(2);
        else if (pad & PAD_DOWN) cursor_move(3);
        pad = PAD_EDGE;
        toggle = MEM16(GS + 0x104) & ~MEM16(GS + 0x108);
        cancel = MEM16(GS + 0x106);
        m = S.page * CELLS + S.row * COLS + S.col;
        if (pad & PAD_START) {
            if (ready()) return;
        } else if ((pad & toggle) && !S.chosen[m]) {
            if (S.picks >= S.limit) {
                if (ready()) return;        /* past the limit: the prompt, no error sound (BP4) */
            } else if (hp(S.id[m]) <= 0)
                s1st_sound(SE_REFUSE);      /* not deployed by X012 */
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

void bprep_main(u32 bank, s32 file)
{
    const BprepTable *t = (const BprepTable *)BPREP_TABLE;
    u32 k = BPREP_NONE, before[JOBS_N];
    s32 i, j, n = 0, pic, grid = (bank & 3) != 3, up = 0;
    u8 *p = (u8 *)&S;
    for (i = 0; i < (s32)sizeof S; i++) p[i] = 0;              /* (the state is not loaded: it is whatever was there) */
    for (i = 0; i < CELLS; i++) S.hface[i] = -1;
    s1st_load_wait();
    /* the PD (bank 3; BP11 is step 5's): the picture alone until a button, as step 1. Else no table for the force or
     * nobody in it: no screen */
    if (grid && !force_read()) return;
    for (i = 0; i < VREGS_BYTES / 2; i++) saved_regs[i] = VREG(2 * i);
    if (t->magic == BPREP_MAGIC && file) k = t->bank_pic[bank & 3];
    pic = k < t->n && k < BPREP_PICS_MAX;
    if (pic) {
        for (i = 0; i < BPREP_PIC_COLOURS; i++) saved_cram[2][i] = MEM16(BPREP_CRAM + 2 * i);
        file_idle(file);                /* (X002 has just read the overlay from it) */
        s1st_load_at(file, BPREP_BUF, t->pic[k].offset, t->pic[k].bytes);
        show(grid);
    } else {                            /* no picture (BP13): the back screen (and the windows) */
        VREG(R_BGON) = grid ? saved_regs[R_BGON / 2] & BGON_NBG1 : 0;
    }
    if (grid) {
        faces_load();
        for (i = 0; i < JOBS_N; i++) before[i] = JOB_FN(i);
        x003_init(0);
        for (n = 0, i = 0; i < JOBS_N && n < 2; i++) {          /* its tasks: the jobs it added */
            for (j = 0; j < JOBS_N && before[j] != JOB_FN(i); j++);
            if (j == JOBS_N && JOB_FN(i)) S.tasks[n++] = JOB_FN(i);
        }
        up = grid_open();               /* (0: X003 out of windows or elements; never at a battle's load) */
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
    s1st_fade_wait();
    s1st_frame_wait(1);
    for (i = 0; i < CELLS; i++)
        if (S.hface[i] >= 0) s1st_tex_free(S.hface[i]);
    if (S.vblank) s1st_tex_free(S.hblank);
    for (i = 0; i < n; i++) s1st_task_remove(S.tasks[i]);
    if (S.faces_ok)
        for (i = 0; i < 256; i++) {
            MEM16(CRAM_PAL(PAL_FACES) + 2 * i) = saved_cram[0][i];
            MEM16(CRAM_PAL(PAL_FADED) + 2 * i) = saved_cram[1][i];
        }
    if (pic)
        for (i = 0; i < BPREP_PIC_COLOURS; i++) MEM16(BPREP_CRAM + 2 * i) = saved_cram[2][i];
    for (i = 0; i < VREGS_BYTES / 2; i++) VREG(2 * i) = saved_regs[i];
}
