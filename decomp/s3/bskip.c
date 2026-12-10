/* Battle Skip's overlay (switch OPT_MENU_BATTLE_SKIP, the Options row Battle Skip On; decomp/include/battle_skip.h): linked at
 * BSKIP_BASE (X013's place) by tools/decomp/bskip_build.py, on the disc as _BSKIP.BIN, read and called by x007_skip (X007) after
 * x013_combat has worked the action out. From docs/prototypes/battle_skip_x007.c (1 Dec 2026), which found no room in any module.
 *
 * The combat scene is not played. X013 has written the command script at 0x060C8000; bsk_run walks it where X014's runner (0x0609142C)
 * would, doing only what changes the game: the handlers of X014's commands 3, 9 (EXP, gold, the level-up, the weapon skill), 23, 27,
 * 28 (damage, drains), 40-43 (HP, MP, maxima), 51-60 and 62-64 (statuses), and the two sides' stats recomputed at the end
 * (docs/ENGINE_NOTES.md "Battle Skip"). The messages the scene would show (commands 30, 31, 39; a routine one only with Battle
 * Message On) are collected as lines (message id, arguments) and shown in ONE window on the map (X003's text at (0, 16 k), the scene's
 * own message ids), the level-up's among them; the scene's own Message Speed wait follows each line (SK2). No fade, the map stays. No sound
 * but the level-up's: Jingle 02 (0x101, BSK_LEVELUP_SOUND) as its first line (0x91F) shows, for a force member and (command 65) a monster alike.
 * A level-up or a weapon skill rise needs X031 (file 0x1DD) at its link address 0x0604C800, over the map's data (X006's tables): it is
 * read into X013's place behind this overlay (X013 is done, read again by the host afterwards), and with the interrupts masked the two
 * blocks are exchanged word by word, X031's exports run, and the blocks exchanged back: no frame passes with X031 at its address, the
 * map is never torn down (SK3: no fade).
 *
 * Calls: 1ST by FN1ST (pinned in the image's 1ST: bskip_build.py checks it), X002 and X003 by their export tables, the battle
 * file's slot 73 by its table (0x06088000 + 12 k), X031's two exports. Nothing of X013 is used: its place is this overlay. */
#include "sf3.h"
#include "wide_spells.h"    /* SPELL_UGETI (the Saturn: the byte) */
#include "spell_slots.h"    /* OPT_SPELL_SLOTS: a unit's spell slot k (the level-up message) */
#include "config_page.h"    /* CFG_ON(INSTANT_TEXT) */
#include "battle_skip.h"

#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), void, (s32, u32))    /* a file queued (id, address) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define BSK_LEVELUP_MSG     0x91F                                         /* the level-up's first line: its sound plays as the line shows */
#define BSK_LEVELUP_SOUND   0x101                                         /* Jingle 02 (the user, 10 Dec 2026: every level-up here, in place of the scene's own) */

#define GS                  ((u8 *)MEM32(0x0602A054))                    /* the game state */
#define OVL88(k)            (0x06088000 + 12 * (k))                       /* the battle file's slots */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))                /* export 11: a unit's record */
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))                 /* export 21: a 4-bit field (a character's force at 4 x id) */
#define x002_item_row       CALLF(0x0602A1EC, u8 *, (s32))                /* export 41: an item's 24-byte row */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))                /* export 36: a unit's current stats recomputed */
#define x002_hp_add         CALLF(0x0602A294, void, (s32, s32))           /* export 55: HP + n, kept within 0..max */
#define x002_mp_add         CALLF(0x0602A2A0, void, (s32, s32))           /* export 56 */
#define x002_maxhp_add      CALLF(0x0602A2AC, void, (s32, s32))           /* export 57 */
#define x002_maxmp_add      CALLF(0x0602A2B8, void, (s32, s32))           /* export 58 */
#define x003_window_new     CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* export 3: (centre x, y, inner w, h, kind) */
#define x003_window_close   CALLF(0x0603683C, void, (u32))                /* export 5: closed (no sound) */
#define x003_rect_remove   CALLF(0x06036860, void, (u32, s32, s32, s32, s32))   /* export 8: the elements inside a rectangle removed */
#define x003_rect_move     CALLF(0x0603686C, void, (u32, s32, s32, s32, s32, s32, s32))   /* export 9: the elements inside moved (dx, dy) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))  /* export 18: a message at (x, y) */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))            /* export 23: a message argument (value, kind) */
#define x003_msg_width      CALLF(0x0603695C, s32, (u32))                 /* export 29: a message's width as laid out */
#define x003_text_params_reset CALLF(0x06036908, void, (void))            /* export 22 */
#define x003_style_reset    CALLF(0x06036920, void, (void))               /* export 24 */
#define x031_exp_check      CALLF(0x0604C800, s16 *, (s32))               /* X031 export 0: a level from 100 EXP; its result block */
#define x031_skill          CALLF(0x0604C80C, u8 *, (s32))                /* export 1: the weapon skill check; +4 a special learnt */
#define PAD_EDGE            (*(volatile u16 *)0x060214B0)                 /* pressed this frame */
#define SCRIPT              ((const s16 *)0x060C8000)                     /* X013's command script (-1 ends) */
#define SPECIAL             (*(s16 *)0x0609D142)                          /* the acting unit's special (X013 handed it over) */

/* an argument pending for the next line */
static void bsk_arg(BskipLines *S, s32 v, s32 kind)
{
    s16 *l = S->a + S->pa;
    if (S->an < 5) {
        l[2 + 2 * S->an] = v;
        l[3 + 2 * S->an++] = kind;
    }
}

/* a message of the script into the list with the arguments pending; a routine one (the scene's x014_message(msg, 1)) is dropped with
 * Battle Message Off, as the scene's is */
static void bsk_msg(BskipLines *S, s32 msg, s32 routine)
{
    s16 *l = S->a + S->pa;
    s32 n = 2 + 2 * S->an;
    if (!(routine && !GS[0xFB]) && S->pa + n < BSKIP_BUF - 12) {
        l[0] = msg;
        l[1] = S->an;
        S->pa += n;
    }
    S->an = 0;
}

/* The words of X013's place that are X013's variables and that the scratch covers: DROP_N (0x06086A10) and its neighbour; the host
 * writes them back after it has read X013 again */
#define X013_VARS           0x06086A0C

/* The slave SH-2 reads the swapped range: X006's block models (the 64 blocks' SGL PDATA, 0x0604AF80) point at BLOCK_POINTS (0x0604B480 +
 * 300 a block, to 0x0604FF80: the range holds its blocks 16-63), the shared polygons (0x0604FF80) and CELL_ATTRS (0x060500C0 + 192 a
 * block: the range holds blocks 0-47), and the slave transforms them for each block's object command (type 20). 1ST
 * waits for it every frame in s1st_frame_wait (0x060111C0) with exactly this loop, before sgl_frame_synch: GBR+68, the slave's read
 * pointer (0x060FFC44, written after each command is done: 1st_sgl7.c slv_run), equal to GBR+72, the master's write pointer
 * (0x060FFC48). Equal = every queued command is finished (the slave idles on the timer's flag: nothing is read); nothing is queued
 * during the exchange (this code and X031's exports only call X002 and 1ST's random number), so the slave stays idle until it is undone */
#define BSK_SLAVE_RD        0x260FFC44      /* GBR+68 through the cache-through mirror, as 1ST reads it */
#define BSK_SLAVE_WR        0x260FFC48      /* GBR+72 */
static void bsk_slave_idle(void)
{
    while (MEM32(BSK_SLAVE_RD) != MEM32(BSK_SLAVE_WR))
        ;
}

/* The exchange: X031's block and the scratch swap their words (the second call undoes the first) */
static void bsk_swap(void)
{
    u32 *a = (u32 *)BSKIP_X031_BASE, *b = (u32 *)BSKIP_X031_SCRATCH, t;
    s32 i;
    for (i = 0; i < BSKIP_X031_SPAN / 4; i++) {
        t = a[i];
        a[i] = b[i];
        b[i] = t;
    }
}

/* X031 needed (the first time): its file read into the scratch (frames pass: the map is untouched), then, with the interrupts masked and
 * the slave SH-2 idle (bsk_slave_idle), exchanged with the map's data at 0x0604C800 so that its exports run at their own address.
 * bsk_x031_end undoes it before any frame passes. The result blocks past the file's end (to 0x06052450) are not X031's bytes: the scratch keeps the map's there */
static void bsk_x031(BskipLines *S)
{
    u32 *a = (u32 *)BSKIP_X031_BASE, *b = (u32 *)BSKIP_X031_SCRATCH, sr;
    s32 i;
    if (S->x031) return;
    S->v[0] = MEM32(X013_VARS);
    S->v[1] = MEM32(X013_VARS + 4);
    s1st_queue_load(0x1DD, BSKIP_X031_SCRATCH);
    s1st_load_wait();
    for (i = BSKIP_X031_FILE / 4; i < BSKIP_X031_SPAN / 4; i++) b[i] = a[i];
    SF3_SR_GET(sr);
    S->sr = sr;
    /* wait with the interrupts on (should the slave's queue need one to drain, a masked wait could never end), then mask and
     * look again: idle and masked, no job can be queued before the swap is undone; a job queued in between: unmask and wait again */
    for (;;) {
        bsk_slave_idle();
        SF3_SR_SET(sr | 0xF0);
        if (MEM32(BSK_SLAVE_RD) == MEM32(BSK_SLAVE_WR)) break;
        SF3_SR_SET(sr);
    }
    bsk_swap();
    S->x031 = 1;
}

static void bsk_x031_end(BskipLines *S)
{
    if (S->x031 != 1) return;
    bsk_swap();
    SF3_SR_SET(S->sr);
    S->x031 = 2;
}

/* unit c's EXP check (X031 export 0) and the level-up window's lines as X014's x014_levelup (0x0608D4F4) shows them: only a force
 * member's (0x91F the level, 0x920 / 0x921 a spell, 0x924-0x928 the gains) */
static void bsk_levelup(BskipLines *S, s32 c)
{
    s16 g[7], *p = x031_exp_check(c);
    u8 *r, *s;
    s32 i;
    if (!p) return;
    for (i = 0; i < 7; i++) g[i] = p[i];
    if (!x002_nibble(c << 2)) return;
    r = x002_record(c);
    S->an = 0;
    bsk_arg(S, c, 1);
    bsk_arg(S, g[0], 5);
    bsk_msg(S, 0x91F, 0);
    if (g[1] != -1) {
#if OPT_SPELL_SLOTS
        /* the gains word's slot (X031 / X033: a personal one), through the accessor (X003 is resident in a battle) */
        if (SS_LV(c, r, g[1]) > 1) {
            bsk_arg(S, SS_ID(c, r, g[1]), 4);
            bsk_arg(S, SS_LV(c, r, g[1]), 5);
            bsk_msg(S, 0x921, 0);
        } else if (SS_ID(c, r, g[1])) {
            bsk_arg(S, SS_ID(c, r, g[1]), 4);
            bsk_msg(S, 0x920, 0);
        }
        (void)s;
#else
        s = r + g[1] * 2;
        if (s[0x25] > 1) {
            bsk_arg(S, SPELL_UGETI(r, g[1] * 2 + 0x24), 4);
            bsk_arg(S, s[0x25], 5);
            bsk_msg(S, 0x921, 0);
        } else if (SPELL_UGETI(s, 0x24)) {
            bsk_arg(S, SPELL_UGETI(r, g[1] * 2 + 0x24), 4);
            bsk_msg(S, 0x920, 0);
        }
#endif
    }
    for (i = 2; i <= 6; i++)
        if (g[i]) {
            bsk_arg(S, g[i], 5);
            bsk_msg(S, 0x922 + i, 0);
        }
}

/* the weapon skill check (X031 export 1) of acting unit c: only when the skill of the weapon's type (the first of the four {type,
 * level, points} at record +98, as x031_weapon_skill finds it) has the points for its next level (X031's steps 70, 150, 250, 9999) */
static void bsk_skill(BskipLines *S, s32 c)
{
    u8 *r = x002_record(c), *p, *k;
    s32 type = x002_item_row(*(s16 *)(r + 44))[2], i;
    for (i = 0, p = r + 98; i <= 3; i++, p += 4)
        if (p[0] == type) break;
    if (i == 4) return;
    if (p[1] <= 3 && *(u16 *)(p + 2) < (p[1] == 0 ? 70 : p[1] == 1 ? 150 : p[1] == 2 ? 250 : 9999)) return;
    bsk_x031(S);
    k = x031_skill(c);
    if (k && *(s16 *)(k + 4)) {
        S->an = 0;
        bsk_arg(S, *(s16 *)(k + 4), 7);
        bsk_msg(S, 0x922, 0);
    }
}

/* the script, as X014's x014_runner (0x0609142C) without the scene: sub the acting unit, tgt the right side's unit (-1 none), as
 * X014's two sides (cmds 10 and 11 move it on for an area spell); ctr: a counter hit the acting unit (0x0609D166) */
static const u8 kinds[5] = {5, 3, 1, 4, 2};       /* the argument kinds of commands 34-38 (X003's message argument kinds) */

static void bsk_run(BskipLines *S, s32 sub, s32 t0)
{
    const s16 *p = SCRIPT;
    s32 tgt = t0 == sub ? -1 : t0, nxt = -1, ctr = 0, c, d0, d1, v;
    u8 *r;
    while (*p != -1) {
        c = *p++;
        if (c >= 34 && c <= 38) bsk_arg(S, *p++, kinds[c - 34]);
        else if (c == 48 || c == 49) bsk_arg(S, *p++, c - 41);
        else if (c == 0 || c == 2 || c == 4 || c == 25 || c == 26) p++;     /* a wait, a sound, a skipped word, the sides' waits */
        else if (c == 1) ctr = 0;
#if OPT_ENEMY_LEVELLING
        else if (c == 65) {                             /* ENEMY_LEVELLING: a monster's level-up {unit, level, slot -1, HP, MP, ATK, DEF, AGI}: X013 has applied it */
            c = *p++;
            S->an = 0;
            bsk_arg(S, c, 1);
            bsk_arg(S, p[0], 5);
            bsk_msg(S, 0x91F, 0);
            for (v = 2; v <= 6; v++)
                if (p[v]) {
                    bsk_arg(S, p[v], 5);
                    bsk_msg(S, 0x922 + v, 0);
                }
            p += 7;
        }
#endif
        else if (c == 33) S->an = 0;
        else if (c == 10) nxt = *p++;
        else if (c == 11) {
            if (nxt != -1) tgt = nxt == sub ? -1 : nxt;
            nxt = -1;
        } else if (c == 30 || c == 31 || c == 39)
            bsk_msg(S, *p++, c == 30);
        else if (c == 3) {                              /* a level-up: EXP 100 */
            c = *p++;
            bsk_x031(S);
            x002_record(c)[0x95] = 100;
            bsk_levelup(S, c);
        } else if (c == 9) {                            /* EXP, gold */
            d0 = *p++;
            d1 = *p++;
            if (sub <= 59 && ctr && *(s16 *)(x002_record(sub) + 0x82) <= 0) continue;
            if (d1 > 0) {
                bsk_arg(S, d1, 5);
                bsk_msg(S, 0x91D, 1);
                v = *(s32 *)(GS + 12) + d1;
                *(s32 *)(GS + 12) = v > 999999 ? 999999 : v;
            }
            v = tgt != -1 && sub > 60 && ctr ? tgt : sub;
            r = x002_record(v);
            if (d0 > 0) {
                bsk_arg(S, d0, 5);
                bsk_msg(S, 0x91C, 1);
                r[0x95] = r[0x95] + d0;
            }
            if (r[0x95] > 99) {
                bsk_x031(S);
                bsk_levelup(S, v);
            }
            bsk_skill(S, sub);
        } else if (c == 23) {                           /* a spell's hit: message, damage */
            d0 = *p++;
            d1 = *p++;
            if (tgt == -1) continue;
            x002_hp_add(tgt, -d1);
            if (CALLF(OVL88(73), s32, (s32))(tgt) != 0x20BB) {
                bsk_arg(S, tgt, 1);
                bsk_arg(S, d1, 5);
                bsk_msg(S, d0, 1);
            }
        } else if (c == 27) {                           /* an attack: damage to the right side, to the left (a counter's) */
            d0 = *p++;
            d1 = *p++;
            p++;
            v = SPECIAL;                                /* the acting unit's special (X013 handed it over) */
            if (v == 0xD7 || v == 0xE0) {               /* only the banner and the first damage */
                bsk_arg(S, v, 7);
                bsk_msg(S, 0x89D, 0);
                if (tgt != -1) x002_hp_add(tgt, -d0);
                continue;
            }
            if (tgt == -1) continue;
            if (v) {
                bsk_arg(S, v, 7);
                bsk_msg(S, 0x89D, 0);
            }
            x002_hp_add(tgt, -d0);
            x002_hp_add(sub, -d1);
            if (d1) ctr = 1;
        } else if (c == 28) {                           /* MP drained from the right side: message, amount */
            d0 = *p++;
            d1 = *p++;
            if (tgt == -1) continue;
            x002_mp_add(tgt, -d1);
            bsk_arg(S, tgt, 1);
            bsk_arg(S, d1, 5);
            bsk_msg(S, d0, 1);
        } else if (c >= 40 && c <= 43) {                /* unit, amount: HP, MP, max HP, max MP */
            d0 = *p++;
            d1 = *p++;
            if (c == 40) x002_hp_add(d0, d1);
            else if (c == 41) x002_mp_add(d0, d1);
            else if (c == 42) x002_maxhp_add(d0, d1);
            else x002_maxmp_add(d0, d1);
        } else if ((c >= 51 && c <= 60) || (c >= 62 && c <= 64)) {   /* unit, value: a status byte (+0x9B-0xA4, +0xA7-0xA9) */
            d0 = *p++;
            x002_record(d0)[c <= 60 ? c + 0x68 : c + 0x69] = *p++;
        }
    }
    bsk_x031_end(S);                                    /* before anything waits for a frame */
    x002_recompute(sub);
    if (tgt != -1) x002_recompute(tgt);
}

/* SK2: the scene's own wait after a line (x014_message's x014_wait_skip: frames by Message Speed, GS +0xFC; the Instant value, 4, takes the
 * fastest, as x014.c does), cut short by a button pressed (the scene cuts it by one held: a button still held from the confirm would
 * close the window at once here) */
static const u8 kWait[4] = {45, 30, 20, 10};            /* X014's table at 0x06099E74 on the S3 disc: Message Speed 0-3 */

static s32 bsk_line_wait(void)
{
    s32 m = GS[0xFC];
    if (CFG_ON(INSTANT_TEXT) && m == 4) m = 3;
    return kWait[m & 3];
}

static void bsk_hold(s32 n)
{
    while (n-- > 0) {
        s1st_frame_wait(1);
        if (PAD_EDGE & 0x0F00) break;
    }
}

#if BSKIP_ONE_WINDOW
/* SK1 follow-up (phase 4): the action's lines in ONE window three lines tall that scrolls, as the scenes' own message window does
 * (x1lecha's f_06062954: the first row removed (export 8), the others moved up a row (export 9), the new line drawn on the last row).
 * SK2: each line, as in the scene, waits the Message Speed wait (a button sooner) before the next; the window closes after the last */
static void bsk_show3(const s16 *l, s32 n)
{
    const s16 *e = l;
    s32 i, k, w = 0, rows = 0, row;
    u32 win;
    for (; e < l + n; e += 2 + 2 * e[1]) {                     /* the lines and the widest */
        for (k = 0; k < e[1]; k++) x003_msg_arg_set(e[2 + 2 * k], e[3 + 2 * k]);
        i = x003_msg_width(e[0]);
        x003_text_params_reset();
        if (i > w) w = i;
        rows++;
    }
    if (!rows) return;
    if (rows > 3) rows = 3;
    win = x003_window_new(160, 204 - (16 * rows - 16) / 2, w + 8, 16 * rows, 0);
    x003_style_reset();
    for (e = l, i = 0; e < l + n; e += 2 + 2 * e[1], i++) {
        if (i >= 3) {                                          /* full: the first row out, the rest up */
            x003_rect_remove(win, 0, 0, 0xFA, 0x10);
            s1st_frame_wait(5);
            x003_rect_move(win, 0, 0x10, 0xFA, 0x30, 0, -0x10);
            s1st_frame_wait(2);
            row = 2;
        } else
            row = i;
        for (k = 0; k < e[1]; k++) x003_msg_arg_set(e[2 + 2 * k], e[3 + 2 * k]);
        if (e[0] == BSK_LEVELUP_MSG) s1st_sound(BSK_LEVELUP_SOUND);   /* as the window advances to the level-up line */
        x003_text_at(e[0], win, 0, 16 * row);
        x003_text_params_reset();
        bsk_hold(bsk_line_wait());
    }
    x003_window_close(win);
    s1st_frame_wait(2);
}
#endif

/* the lines of list l (n words) in windows of at most 9: the width from X003's own measure, each line where the scene's message
 * window puts one; a window stays the Message Speed wait of each of its lines (BSKIP_WAIT_PER_LINE: the scene waits after each line,
 * so the window's total is theirs; 0: one wait) or until a button */
static void bsk_show(const s16 *l, s32 n)
{
    s32 i, j, k, w, h, m;
    const s16 *e;
    u32 win;
    while (n > 0) {
        e = l;
        for (m = 0, w = 0; m < 9 && e < l + n; m++, e += 2 + 2 * e[1]) {
            for (k = 0; k < e[1]; k++) x003_msg_arg_set(e[2 + 2 * k], e[3 + 2 * k]);
            i = x003_msg_width(e[0]);
            x003_text_params_reset();
            if (i > w) w = i;
        }
        h = 16 * m;
        win = x003_window_new(160, 204 - (h - 16) / 2, w + 8, h, 0);
        x003_style_reset();
        for (j = 0, e = l; j < m; j++, e += 2 + 2 * e[1])
            if (e[0] == BSK_LEVELUP_MSG) { s1st_sound(BSK_LEVELUP_SOUND); break; }   /* the window shows the level-up line */
        for (j = 0, e = l; j < m; j++, e += 2 + 2 * e[1]) {
            for (k = 0; k < e[1]; k++) x003_msg_arg_set(e[2 + 2 * k], e[3 + 2 * k]);
            x003_text_at(e[0], win, 0, 16 * j);
            x003_text_params_reset();
        }
        bsk_hold(bsk_line_wait() * (BSKIP_WAIT_PER_LINE ? m : 1));
        x003_window_close(win);
        s1st_frame_wait(2);
        n -= e - l;
        l = e;
    }
}

/* the overlay's entry (battle_skip.h): the script walked and applied, the windows shown */
void bskip_main(BskipLines *S, s32 sub, s32 t0)
{
    S->an = S->pa = S->x031 = 0;
    bsk_run(S, sub, t0);
#if BSKIP_ONE_WINDOW
    bsk_show3(S->a, S->pa);
#else
    bsk_show(S->a, S->pa);
#endif
}
