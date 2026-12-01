/* PROTOTYPE, NOT BUILT (1 Dec 2026, branch battle-skip; docs/ENGINE_NOTES.md "Battle Skip"): the engine side of the planned item
 * menu-battle-skip as written for decomp/s3/x007.c, before its code was found not to fit any module's free parts (2,472 bytes in
 * eight functions, the largest 1,064; X007's largest free part with the Definitive preset 372, with the builder's default
 * template 1,288 minus the Colour-blind helper). It compiles (tools/decomp/hybrid.py's flags, OPT_CONFIG_PAGE=1 OPT_MENU_BATTLE_SKIP=1:
 * measured sizes per function below) but was never run. To use it: the code goes into an overlay or a module with room, the
 * block below becomes that file's body, and x007_battle gets the branch at the end of this file. Untested pieces are the whole of it:
 * the window geometry (x003_window_new centre (160, 204 - (h - 16) / 2), width the widest line + 8), the map rebuilt with
 * x007_map_return after X031 and that X006's tables at 0x0604C800 are all it needs (the probe shows the region holds map data of
 * the same density before and after a scene: Work/tmp/bskip/out/probe1). Sizes (bytes, -Os): sk_arg 64, sk_msg 128, sk_x031 140,
 * sk_levelup 288, sk_skill 216, sk_run 1064, sk_show 352, x007_skip 220; x007_battle +44. Needs, from x007.c: GS, ACTION, OVL88,
 * SCENE_HOOK, MAP_RETURN, x007_partners_unmark, x011_export20, x012_range_clear, x006_export6, x013_combat, x003_*, x002_*_stub,
 * s1st_* macros as defined there. The HELPER addresses are placeholders. */
#if CFG_HAS_SKIP
/* ---- Battle Skip (menu-battle-skip; the Options row Battle Skip, CFG_F_BATTLE_SKIP, On) ------------------------------------ */
/* The combat scene is not loaded: X013 works the action out as always (x013_combat: the command script at 0x060C8000), and
 * sk_run walks that script where X014's runner (0x0609142C) would, doing only what changes the game: the handlers of X014's
 * commands 3, 9 (EXP, gold, the level-up, the weapon skill), 23, 27, 28 (damage, drains), 40-43 (HP, MP, maxima), 51-60 and 62-64
 * (statuses), the two sides' stats recomputed at the end (ENGINE_NOTES "Battle Skip"). The messages the scene would show
 * (commands 30, 31, 39; a routine one only with Battle Message On) are collected as lines (message id, arguments) and shown in ONE
 * window on the map (each line X003's text at (0, 16 k), the scene's own message ids); a level-up's lines in a second. No sound,
 * no fade: the map stays. Only a level-up or a weapon skill rise needs X031 (file 0x1DD, loaded at 0x0604C800 over the map's
 * data, X006's tables): then the map is faded out for a moment, built again as the scene's exit builds it (x007_map_return) and
 * faded in. A line list is s16 words, per line {message, argument count, (value, kind) per argument}. */
#define SK_BUF 150
#define SK_LV 44
#define x003_window_close   CALLF(0x0603683C, void, (u32))         /* export 5: a window closed (no sound) */
#define x002_hp_add         CALLF(0x0602A294, void, (s32, s32))    /* export 55: HP + n, kept within 0..max */
#define x002_mp_add         CALLF(0x0602A2A0, void, (s32, s32))    /* export 56 */
#define x002_maxhp_add      CALLF(0x0602A2AC, void, (s32, s32))    /* export 57 */
#define x002_maxmp_add      CALLF(0x0602A2B8, void, (s32, s32))    /* export 58 */
#define x031_exp_check      CALLF(0x0604C800, s16 *, (s32))        /* X031 export 0: a level from 100 EXP; its result block */
#define x031_skill          CALLF(0x0604C80C, u8 *, (s32))         /* export 1: the weapon skill check; +4 a special learnt */
#define SK_PAD_EDGE         (*(volatile u16 *)0x060214B0)          /* pressed this frame */

typedef struct {
    s16 a[SK_BUF], b[SK_LV];                            /* the action's lines; the level-ups' */
    s16 pa, pb, an, x031;                               /* their ends; the arguments pending (after the end, a line's header first); X031 loaded */
} Sk;

/* an argument pending for the next line of list lv (0 the action's, 1 the level-ups') */
HELPER(0x06058030)
__attribute__((noinline))
ORIG(0x06058030) void sk_arg(Sk *S, s32 lv, s32 v, s32 kind)
{
    s16 *l = lv ? S->b + S->pb : S->a + S->pa;
    if (S->an < 5) {
        l[2 + 2 * S->an] = v;
        l[3 + 2 * S->an++] = kind;
    }
}

/* a message of the script into list lv with the arguments pending; a routine one (the scene's x014_message(msg, 1)) is dropped with
 * Battle Message Off, as the scene's is */
HELPER(0x06058060)
__attribute__((noinline))
ORIG(0x06058060) void sk_msg(Sk *S, s32 lv, s32 msg, s32 routine)
{
    s16 *l = lv ? S->b + S->pb : S->a + S->pa;
    s32 n = 2 + 2 * S->an;
    if (!(routine && !GS[0xFB]) && (lv ? S->pb : S->pa) + n < (lv ? SK_LV : SK_BUF) - 12) {
        l[0] = msg;
        l[1] = S->an;
        if (lv) S->pb += n; else S->pa += n;
    }
    S->an = 0;
}

/* X031 needed: the map faded out for a moment (a short fade: B2's interim), its task off, the file read over the map's data */
HELPER(0x060580C0)
__attribute__((noinline))
ORIG(0x060580C0) void sk_x031(Sk *S)
{
    if (S->x031) return;
    S->x031 = 1;
    if (x002_flag_stub(0x100))
        s1st_fade_white(115, 10);
    else
        s1st_fade_black(115, 10);
    s1st_fade_wait();
    s1st_task_off();
    s1st_callbacks_reset();
    s1st_queue_load(0x1DD, 0x0604C800);
    s1st_load_wait();
    s1st_frame_wait(4);
}

/* unit c's EXP check (X031 export 0) and the level-up window's lines as X014's x014_levelup (0x0608D4F4) shows them: only a force
 * member's (0x91F the level, 0x920 / 0x921 a spell, 0x924-0x928 the gains) */
HELPER(0x06058120)
__attribute__((noinline))
ORIG(0x06058120) void sk_levelup(Sk *S, s32 c)
{
    s16 g[7], *p = x031_exp_check(c);
    u8 *r, *s;
    s32 i;
    if (!p) return;
    for (i = 0; i < 7; i++) g[i] = p[i];
    if (!x002_nibble_stub(c << 2)) return;
    r = x002_record_stub(c);
    S->an = 0;
    sk_arg(S, 1, c, 1);
    sk_arg(S, 1, g[0], 5);
    sk_msg(S, 1, 0x91F, 0);
    if (g[1] != -1) {
        s = r + g[1] * 2;
        if (s[0x25] > 1) {
            sk_arg(S, 1, SPELL_UGETI(r, g[1] * 2 + 0x24), 4);
            sk_arg(S, 1, s[0x25], 5);
            sk_msg(S, 1, 0x921, 0);
        } else if (SPELL_UGETI(s, 0x24)) {
            sk_arg(S, 1, SPELL_UGETI(r, g[1] * 2 + 0x24), 4);
            sk_msg(S, 1, 0x920, 0);
        }
    }
    for (i = 2; i <= 6; i++)
        if (g[i]) {
            sk_arg(S, 1, g[i], 5);
            sk_msg(S, 1, 0x922 + i, 0);
        }
}

/* the weapon skill check (X031 export 1) of acting unit c: only when the skill of the weapon's type (the first of the four {type,
 * level, points} at record +98, as x031_weapon_skill finds it) has the points for its next level (X031's steps 70, 150, 250, 9999) */
HELPER(0x06058240)
__attribute__((noinline))
ORIG(0x06058240) void sk_skill(Sk *S, s32 c)
{
    u8 *r = x002_record_stub(c), *p, *k;
    s32 type = x002_item_row_stub(*(s16 *)(r + 44))[2], i;
    for (i = 0, p = r + 98; i <= 3; i++, p += 4)
        if (p[0] == type) break;
    if (i == 4) return;
    if (p[1] <= 3 && *(u16 *)(p + 2) < (p[1] == 0 ? 70 : p[1] == 1 ? 150 : p[1] == 2 ? 250 : 9999)) return;
    sk_x031(S);
    k = x031_skill(c);
    if (k && *(s16 *)(k + 4)) {
        S->an = 0;
        sk_arg(S, 1, *(s16 *)(k + 4), 7);
        sk_msg(S, 1, 0x922, 0);
    }
}

/* the script, as X014's x014_runner (0x0609142C) without the scene: sub the acting unit, tgt the right side's unit (-1 none), as
 * X014's two sides (cmds 10 and 11 move it on for an area spell); ctr: a counter hit the acting unit (0x0609D166) */
HELPER(0x060582C0)
__attribute__((noinline))
ORIG(0x060582C0) void sk_run(Sk *S, s32 sub, s32 t0)
{
    const s16 *p = (const s16 *)0x060C8000;
    s32 tgt = t0 == sub ? -1 : t0, nxt = -1, ctr = 0, c, d0, d1, v;
    u8 *r;
    while (*p != -1) {
        c = *p++;
        if (c >= 34 && c <= 38) sk_arg(S, 0, *p++, (0x24135 >> ((c - 34) * 4)) & 15);
        else if (c == 48 || c == 49) sk_arg(S, 0, *p++, c - 41);
        else if (c == 0 || c == 2 || c == 4 || c == 25 || c == 26) p++;     /* a wait, a sound, a skipped word, the sides' waits */
        else if (c == 1) ctr = 0;
        else if (c == 33) S->an = 0;
        else if (c == 10) nxt = *p++;
        else if (c == 11) {
            if (nxt != -1) tgt = nxt == sub ? -1 : nxt;
            nxt = -1;
        } else if (c == 30 || c == 31 || c == 39)
            sk_msg(S, 0, *p++, c == 30);
        else if (c == 3) {                              /* a level-up: EXP 100 */
            c = *p++;
            sk_x031(S);
            x002_record_stub(c)[0x95] = 100;
            sk_levelup(S, c);
        } else if (c == 9) {                            /* EXP, gold */
            d0 = *p++;
            d1 = *p++;
            if (sub <= 59 && ctr && *(s16 *)(x002_record_stub(sub) + 0x82) <= 0) continue;
            if (d1 > 0) {
                sk_arg(S, 0, d1, 5);
                sk_msg(S, 0, 0x91D, 1);
                v = *(s32 *)(GS + 12) + d1;
                *(s32 *)(GS + 12) = v > 999999 ? 999999 : v;
            }
            v = tgt != -1 && sub > 60 && ctr ? tgt : sub;
            r = x002_record_stub(v);
            if (d0 > 0) {
                sk_arg(S, 0, d0, 5);
                sk_msg(S, 0, 0x91C, 1);
                r[0x95] = r[0x95] + d0;
            }
            if (r[0x95] > 99) {
                sk_x031(S);
                sk_levelup(S, v);
            }
            sk_skill(S, sub);
        } else if (c == 23) {                           /* a spell's hit: message, damage */
            d0 = *p++;
            d1 = *p++;
            if (tgt == -1) continue;
            x002_hp_add(tgt, -d1);
            if (CALLF(OVL88(73), s32, (s32))(tgt) != 0x20BB) {
                sk_arg(S, 0, tgt, 1);
                sk_arg(S, 0, d1, 5);
                sk_msg(S, 0, d0, 1);
            }
        } else if (c == 27) {                           /* an attack: damage to the right side, to the left (a counter's) */
            d0 = *p++;
            d1 = *p++;
            p++;
            v = *(s16 *)0x0609D142;                     /* the acting unit's special (X013 handed it over) */
            if (v == 0xD7 || v == 0xE0) {               /* only the banner and the first damage */
                sk_arg(S, 0, v, 7);
                sk_msg(S, 0, 0x89D, 0);
                if (tgt != -1) x002_hp_add(tgt, -d0);
                continue;
            }
            if (tgt == -1) continue;
            if (v) {
                sk_arg(S, 0, v, 7);
                sk_msg(S, 0, 0x89D, 0);
            }
            x002_hp_add(tgt, -d0);
            x002_hp_add(sub, -d1);
            if (d1) ctr = 1;
        } else if (c == 28) {                           /* MP drained from the right side: message, amount */
            d0 = *p++;
            d1 = *p++;
            if (tgt == -1) continue;
            x002_mp_add(tgt, -d1);
            sk_arg(S, 0, tgt, 1);
            sk_arg(S, 0, d1, 5);
            sk_msg(S, 0, d0, 1);
        } else if (c >= 40 && c <= 43) {                /* unit, amount: HP, MP, max HP, max MP */
            d0 = *p++;
            d1 = *p++;
            if (c == 40) x002_hp_add(d0, d1);
            else if (c == 41) x002_mp_add(d0, d1);
            else if (c == 42) x002_maxhp_add(d0, d1);
            else x002_maxmp_add(d0, d1);
        } else if ((c >= 51 && c <= 60) || (c >= 62 && c <= 64)) {   /* unit, value: a status byte (+0x9B-0xA4, +0xA7-0xA9) */
            d0 = *p++;
            x002_record_stub(d0)[c <= 60 ? c + 0x68 : c + 0x69] = *p++;
        }
    }
    x002_recompute(sub);
    if (tgt != -1) x002_recompute(tgt);
}

/* the lines of list l (n words) in windows of at most 9: the width from X003's own measure, each line where the scene's message
 * window puts one, each window until a button */
HELPER(0x06058660)
__attribute__((noinline))
ORIG(0x06058660) void sk_show(const s16 *l, s32 n)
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
        for (j = 0, e = l; j < m; j++, e += 2 + 2 * e[1]) {
            for (k = 0; k < e[1]; k++) x003_msg_arg_set(e[2 + 2 * k], e[3 + 2 * k]);
            x003_text_at(e[0], win, 0, 16 * j);
            x003_text_params_reset();
        }
        for (k = 0; k < 10; k++) s1st_frame_wait(1);
        while (!(SK_PAD_EDGE & 0x0F00)) s1st_frame_wait(1);
        x003_window_close(win);
        s1st_frame_wait(2);
        n -= e - l;
        l = e;
    }
}

/* the skipped action: what the scene's set-up did to the map (its panels and range marks closed, as the other actions do), the
 * script, the map built again if X031 was loaded, the windows, then the scene's after-action slot (7) as always; its result is
 * the scene's (non-zero: the battle ends) */
HELPER(0x06058780)
__attribute__((noinline))
ORIG(0x06058780) s32 x007_skip(s32 u, s32 sub, s32 t0)
{
    Sk S;
    S.an = S.pa = S.pb = S.x031 = 0;
    x007_partners_unmark(u);
    x011_export20(0);
    x012_range_clear(0x060B9000);
    x006_export6(0);
    s1st_load_wait();
    x013_combat(sub, ACTION);
    sk_run(&S, sub, t0);
    if (S.x031) MAP_RETURN(u, 10);
    sk_show(S.a, S.pa);
    sk_show(S.b, S.pb);
    S.pa = CALLF(SCENE_HOOK(7), s32, (s32))(sub);
    x002_flag_clear_stub(0x10A);
    return S.pa;
}
#endif


/* the branch in x007_battle (0x0605A1D0), after "*(s16 *)(q + 0x80) = *(s16 *)(o + 8);" and before "x007_scene_preload(sub, t0);":
#if CFG_HAS_SKIP
    if (CFG_F_GET(CFG_F_BATTLE_SKIP, CFG_DEF_BATTLE_SKIP, CFG_LAST_ONOFF)) {
        res = x007_skip(u, sub, t0);                    // (Battle Skip On) no scene: the action applied, its lines shown
        if (res) goto done;
        goto after;
    }
#endif
 * (the scene's other steps are all left out: the fades, UM_BEGIN, s1st_128C8 and the sound commands 0xF2 0xFB 0xFC 0xFD 0xF9 0xFE,
 * the heap, x007_unit_sound, MAP_RETURN (only after an X031 load), x002_scene_files(2 and 99), the flag 0x137 and GS +0x116) */
