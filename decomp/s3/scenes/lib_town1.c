/* The scene library: churches and headquarters (S3 scene files; written from X1ASPI_C, Aspia's church, and X1ASPI_H,
 * its headquarters; tools/decomp/scenes.py).
 *
 * The church (the *_C scenes, X1HOWIN, X1LECHA, X1FNKA01/6...): the priest's actor and six message bases (raise,
 * cure, promote, save...) set by 0x0605F028, X024 (the church's menus, 0x0028C000) and X033 (classes, 0x06078000)
 * loaded, then X024's icon menu: raising the dead (20 gold a level), curing (a curse for a quarter of the cursed
 * items' prices, poison for 10), promotion (X024's member list, X033's set_class; a second promotion with the goddess,
 * actor 31) and the save (X032 loaded over X017 at 0x06088000, put back afterwards). A gold window sits beside the
 * prices. The headquarters (the *_J scenes, X1ASPI_H...): the force's members placed in the HQ's places table from
 * actor 71 on (their sprite sheets loaded below 0x00290000), a member talked to stepping to the front of the queue,
 * and the HQ's figures kept in the 8 scenario variables (X002 79/80). Also the scene start of 27 scenes (0x0605F370).
 *
 * Held back (LIB_HELD, inside #if 0): eight functions whose start scenes.py's finder misses by 2 bytes. The word
 * before each is a literal whose low half reads as a branch (0x0602A084 -> "bra"), so _in_delay_slot() takes the
 * function's first push for that branch's delay slot and drops the start; the finder then finds the function again
 * at its second push (the clusters 0x0605E89E, 0x0605F02A, 0x0605F2AE, 0x0605E736, 0x060601D2, 0x060602EA, 0x06060342,
 * 0x06060732), and a C function linked there would run after the original's first push: the stack would come back
 * one word short. Also held: the twins 0x060603A4 / 0x060603D4, one cluster (their calls differ only in an in-file
 * address) whose callees are two of the eight. With _in_delay_slot() ignoring words inside a literal pool, LIB_HELD
 * becomes LIB and the #if 0 lines go (checked with that change: the report). */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */


#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +12 gold, +16 scene, +0x100 the leader,
                                                           +0x102 the force */
#define FIELD               ((u8 *)MEM32(0x0602A06C))   /* X002's field words: +4 the exit request (0x309 the title) */
#define X005_SLOT32         ((u8 *)MEM32(0x0603CA80))   /* X005's export word 32 (data) */

#define x002_svar_get       CALLF(0x0602A3B4, s32, (s32))           /* X002 79: scenario byte variable n */
#define x002_svar_set       CALLF(0x0602A3C0, s32, (s32, s32))      /* X002 80: (n, value) */
#define x002_scene_cache_invalidate CALLF(0x0602A3D8, s32, (void))  /* X002 82: the scene file reloaded next time */
#define x008_unit_obj       CALLF(0x0605450C, u8 *, (s32))          /* X008 1: an actor's object (0 none) */
#define x008_statics_place  CALLF(0x06054518, s32, (u8 *, s32))     /* X008 2: a places table from an actor id on */
#define x008_unit_obj_slot  CALLF(0x0605453C, u8 **, (s32))         /* X008 5: &the actor table's entry */
#define x008_icons_load     CALLF(0x06054584, s32, (void))          /* X008 11 */
#define x008_texts_free     CALLF(0x06054590, s32, (void))          /* X008 12 */
#define x008_char_sprite    CALLF(0x060545F0, s32, (s32, s32))      /* X008 20: (character, async) */
#define x032_save_game      CALLF(0x0608806C, s32, (void))          /* X032 9 (at 0x06088000): an s8, 0 saved */
#define s1st_isqrt          CALLF(FN1ST(0x0600A6B8), s32, (s32))           /* integer square root */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* (file, to, offset, bytes), waited */

/* ---- X1ASPI_C: the church ---- */
LIBSYM(X1ASPI_C, 0x0605E098) extern void sc_gold_win_open(s32 x, s32 y);   /* the scene's: the gold window */
LIBSYM(X1ASPI_C, 0x0605E56C) extern void sc_curse_lift(s32 id);           /* the scene's: a curse lifted, paid */
LIBSYM(X1ASPI_C, 0x0605FD3C) extern void sc_mobjs_init(void);             /* lib_objects.c */
LIBSYM(X1ASPI_C, 0x0605FDBC) extern void sc_lists_start(SceneList *lists); /* lib_objects.c */
LIBSYM(X1ASPI_C, 0x06060168) extern s32 sc_npc_script_go(s32 id, const void *script);  /* X005 5 on a scene NPC */
LIBSYM(X1ASPI_C, 0x060601E0) extern s32 sc_npc_script_wait(s32 id);      /* X005 28 on a scene NPC */
LIBSYM(X1ASPI_C, 0x060609A0) extern void sc_light_fetch(void);            /* X006 29's light kept */
LIBSYM(X1ASPI_C, 0x06061F94) extern u8 *sc_gold_win;                      /* the gold window (0: closed) */
LIBSYM(X1ASPI_C, 0x06061F98) extern const u8 sc_exit_script_b[];          /* NPC scripts of 0x0605F2AC */
LIBSYM(X1ASPI_C, 0x06061FBC) extern const u8 sc_exit_script_a[];
LIBSYM(X1ASPI_C, 0x06062188) extern SceneList sc_scene_lists[];           /* the scene's object lists */
LIBSYM(X1ASPI_C, 0x06063104) extern s32 sc_priest;                        /* the priest's actor */
LIBSYM(X1ASPI_C, 0x06063108) extern s32 sc_msg_church;                    /* message bases (0x0605F028) */
LIBSYM(X1ASPI_C, 0x0606310C) extern s32 sc_msg_save;
LIBSYM(X1ASPI_C, 0x06063110) extern s32 sc_msg_poison;
LIBSYM(X1ASPI_C, 0x06063114) extern s32 sc_msg_raise;
LIBSYM(X1ASPI_C, 0x06063118) extern s32 sc_priest_prev;
LIBSYM(X1ASPI_C, 0x0606311C) extern s32 sc_msg_promote;
LIBSYM(X1ASPI_C, 0x06063120) extern s32 sc_msg_curse;
LIBSYM(X1ASPI_C, 0x06063130) extern s16 sc_scenery_alt_count;
LIBSYM(X1ASPI_C, 0x06063134) extern u8 *sc_scenery_alt;
LIBSYM(X1ASPI_C, 0x06063138) extern u8 *sc_map_header;                    /* lib_objects.c */

/* ---- X1ASPI_H: the headquarters ---- */
LIBSYM(X1ASPI_H, 0x0605E398) extern s32 sc_hq_order_get(s32 k, s32 force);  /* the scene's: flag byte k of the HQ
                                                                               order (force 2: 0x180 + 8k, 3: 0xE80) */
LIBSYM(X1ASPI_H, 0x0605E3C8) extern s32 sc_hq_order_set(s32 k, s32 force, s32 v);
LIBSYM(X1ASPI_H, 0x0605E3FC) extern void sc_hq_sheet_add(u32 at);         /* the scene's: X005 9 on a sheet */
LIBSYM(X1ASPI_H, 0x0606044C) extern s32 sc_hq_say(s32 a, s32 x);          /* the scene's: an HQ member's talk */
LIBSYM(X1ASPI_H, 0x06060730) extern s32 sc_hq_talk_start(s32 a);          /* held below */
LIBSYM(X1ASPI_H, 0x0606255C) extern const u8 sc_hq_sprites[];             /* 60 x 28: s16 character, s16 file,
                                                                             per tier u16 x2, sector, size / 16 */
LIBSYM(X1ASPI_H, 0x06062BEC) extern const u16 sc_hq_figure_files[];       /* per figure: sector, size / 16 */
LIBSYM(X1ASPI_H, 0x06062EEC) extern const u8 sc_hq_step[];                /* the object script of a queue step */
LIBSYM(X1ASPI_H, 0x06063CEC) extern const u8 sc_hq_pairs[];               /* (key, value) bytes, key 0xFF ends */
LIBSYM(X1ASPI_H, 0x06063D0C) extern const s16 sc_hq_class_tbl[];          /* {owner, class, figure, x}, -1 ends */

/* this file's functions called before they are defined (the two without sibling calls fit their slots so; the
 * attribute sits here because scenes.py takes a LIB line's first "word(" for the function's name) */
#define NO_SIBCALL          __attribute__((optimize("no-optimize-sibling-calls")))
NO_SIBCALL void sc_leader_resprite(void);
NO_SIBCALL void sc_promo_weapon(s32 id);
/* its last call (sc_light_fetch) a call and a return, as the original's: made a jump (GCC's sibling call), S3
 * X1RYUTA's scene stops where it starts (frame 476 of sc168_load: 145 logic states to the original's 1,403), and
 * the original patched to jump there stops the same way (9 Nov 2026) */
NO_SIBCALL void sc_scene_start(void);
s32 sc_hq_to_front(s32 a, s32 force);
s32 sc_hq_pair_map(s32 k);

/* the places table's entries (24 bytes: s16 code, -1 ends; u16 condition), 68 at most, all given condition 0x1103 */
#define HQ_PLACES_RESET(places) do { u8 *p_ = (places); s32 k_; \
        for (k_ = 0; k_ <= 67 && MEMS16(p_) != -1; k_++, p_ += 24) MEM16(p_ + 2) = 0x1103; } while (0)
/* k = character id's entry among the first 60 (its condition -1: always), 60 when the table ends first */
#define HQ_PLACE_TAKE(places, id, k) do { u8 *p_ = (places); \
        for (k = 0; k <= 59; k++, p_ += 24) { \
            if (MEMS16(p_) == -1) { k = 60; break; } \
            if (MEMS16(p_) == (id)) { MEM16(p_ + 2) = 0xFFFF; break; } \
        } } while (0)
/* character id's sprite sheet (its row of sc_hq_sprites, past the 60th when absent: the tier's sector and size)
 * loaded below dst, which moves down by its size */
#define HQ_SHEET_LOAD(id, dst) do { const u8 *e_ = sc_hq_sprites, *t_; s32 m_ = 0, o_, s_; \
        while (MEMS16(e_) != (id)) { e_ += 28; if (++m_ > 59) break; } \
        t_ = e_ + x002_promotion_tier(id) * 8; \
        o_ = MEM16(t_ + 4) << 11; \
        s_ = MEM16(t_ + 6) << 4; \
        dst -= s_; \
        s1st_debug_print_hex(dst, 32, 2); \
        s1st_load_at(MEMS16(e_ + 2), dst, o_, s_); \
        sc_hq_sheet_add(dst); } while (0)
#define CHURCH_MSG(id)      x003_msg_window(id, 87, 20, 0x81)

/* the gold changed by n, kept within 0..999999 */
LIB(X1ASPI_C, 0x0605E06C) void sc_gold_add(s32 n)
{
    u8 *gs = GS;
    s32 g = MEMS32(gs + 12) + n;

    MEM32(gs + 12) = g;
    if (g < 0)
        MEM32(gs + 12) = 0;
    gs = GS;
    if (MEMS32(gs + 12) > 999999)
        MEM32(gs + 12) = 999999;
}

LIB(X1ASPI_C, 0x0605E120) void sc_gold_win_close(void)
{
    if (sc_gold_win) {
        x003_window_close_se(sc_gold_win);
        sc_gold_win = 0;
    }
}

/* the gold window moved up (1) or down (0) by 38 dots */
LIB(X1ASPI_C, 0x0605E144) void sc_gold_win_move(s32 up)
{
    u8 *w = sc_gold_win;

    if (!w)
        return;
    if (up == 1)
        MEM16(w + 14) -= 38;
    else if (up == 0)
        MEM16(w + 14) += 38;
}

/* X024 (the church's menus) and X033 (classes) loaded */
LIB(X1ASPI_C, 0x0605E178) void sc_church_load(void)
{
    s1st_file_load(0x1D9, 0x0028C000);
    s1st_file_load(0x1DF, 0x06078000);
}

/* X032 (the saves) loaded at 0x06088000 */
LIB(X1ASPI_C, 0x0605E1A8) void sc_save_load(void)
{
    s1st_file_load(0x1DE, 0x06088000);
}

/* what the save's load replaced put back: X017 at 0x06088000, file 0xE5 at 0x002D0000 */
LIB(X1ASPI_C, 0x0605E1C8) void sc_save_unload(void)
{
    s1st_file_load(0x1D3, 0x06088000);
    s1st_file_load(0xE5, 0x002D0000);
}

/* the church's save: "save?", X032's save (flag 0x109 set meanwhile), then "go on?" (no: off to the title, 0x309);
 * -1 when no save was wanted, else X032's answer (0 saved) */
LIB(X1ASPI_C, 0x0605E1F8) s32 sc_church_save(void)
{
    u8 *gs;
    s32 r;

    sc_save_load();
    if (x024_ask_yes_no(sc_msg_save, 115)) {
        x003_windows_close_all();
        r = -1;
        CHURCH_MSG(sc_msg_church);
    } else {
        x003_windows_close_all();
        gs = GS;
        MEM16(gs + 20) = MEM16(gs + 16);
        s1st_load_wait();
        x022_portrait_close(sc_priest);
        x002_flag_set(0x109);
        r = (s8)x032_save_game();
        x002_flag_clear(0x109);
        x022_portrait_open(sc_priest, 42, 52, 0x880);
        if (r)
            CHURCH_MSG(sc_msg_church);
        else if (x024_ask_yes_no(sc_msg_save + 1, 115)) {
            x003_windows_close_all();
            MEM32(FIELD + 4) = 0x309;
            s1st_sound_cmd(0xF0);
            x022_wait(30);
            return 0;
        }
    }
    x003_windows_close_all();
    sc_save_unload();
    return r;
}

/* raising the dead: each fallen member of the force for 20 gold a level (10 levels more once promoted, 9999 at
 * most), then HP and MP full, poison and curse gone; a message when nobody is down */
LIB(X1ASPI_C, 0x0605E32C) s32 sc_church_raise(void)
{
    s16 ids[62];
    s16 *p = ids;
    s32 n, i, cost, found = 0;
    u8 *rec;

    CHURCH_MSG(sc_msg_church + 1);
    n = x002_force_list(0, ids);
    for (i = 0; i < n; i++, p++) {
        rec = s3_unit_record(*p);
        if (MEM16(rec + 0x82))
            continue;
        found = 1;
        cost = (rec[0x13] + (CLS_GT31(CLS_REC(rec)) ? 10 : 0)) * 20;
        if (cost > 9999)
            cost = 9999;
        x003_msg_arg_set(*p, 1);
        CHURCH_MSG(sc_msg_raise);
        x003_msg_arg_set(*p, 1);
        x003_msg_arg_set(cost, 5);
        sc_gold_win_open(0xF0, 0x98);
        if (x024_ask_yes_no(sc_msg_raise + 1, 100)) {
            x003_windows_close_all();
            CHURCH_MSG(sc_msg_church + 3);
        } else {
            x003_windows_close_all();
            if (MEMS32(GS + 12) < cost)
                CHURCH_MSG(sc_msg_raise + 2);
            else {
                sc_gold_add(-cost);
                MEM16(rec + 0x82) = MEM16(rec + 0x10);
                rec[0x84] = rec[0x12];
                rec[0xA3] = 0;
                rec[0xA6] = 0;
                x002_unit_recalc(*p);
                s1st_sound_cmd(0x100);
                s1st_wait_frames(2);
                s1st_jingle_wait();
                sc_gold_win_open(0xF0, 0x98);
                x003_msg_arg_set(*p, 1);
                CHURCH_MSG(sc_msg_raise + 3);
            }
        }
        sc_gold_win_close();
    }
    if (!found) {
        x003_msg_arg_set(ids[0], 1);
        CHURCH_MSG(sc_msg_church + 2);
    }
    return 0;
}

/* the price of lifting a member's curse: a quarter of the price of each cursed item in the first two item words,
 * 9999 at most */
LIB(X1ASPI_C, 0x0605E824) s32 sc_curse_cost(s32 id)
{
    s32 k, item, sum = 0;

    for (k = 0; k <= 1; k++) {
        item = MEMS16(s3_unit_record(id) + 44 + 2 * k) & 0x1FF;
        if (((u8 *)x002_item_data(item))[3] & 1)
            sum += MEM16(x002_item_data(item)) >> 2;
    }
    if (sum > 9999)
        sum = 9999;
    return sum;
}

/* curing: each living member's curse (sc_curse_cost, lifted by the scene's own 0x0605E56C), then each one's poison
 * (10 gold); a message when there was nothing to cure */
LIB(X1ASPI_C, 0x0605E89C) s32 sc_church_cure(void)
{
    s16 ids[62];
    s16 *p;
    s32 n, i, cost, found = 0;
    u8 *rec;

    CHURCH_MSG(sc_msg_church + 1);
    n = x002_force_list(0, ids);
    for (i = 0, p = ids; i < n; i++, p++) {
        rec = s3_unit_record(*p);
        if (MEMS8(rec + 0xA6) <= 0 || !MEM16(rec + 0x82))
            continue;
        found = 1;
        cost = sc_curse_cost(*p);
        x003_msg_arg_set(*p, 1);
        x003_msg_arg_set(*p, 1);
        CHURCH_MSG(sc_msg_curse);
        x003_msg_arg_set(*p, 1);
        x003_msg_arg_set(cost, 5);
        sc_gold_win_open(0xF0, 0x98);
        if (x024_ask_yes_no(sc_msg_curse + 1, 100)) {
            x003_windows_close_all();
            CHURCH_MSG(sc_msg_church + 3);
        } else {
            x003_windows_close_all();
            if (MEMS32(GS + 12) < cost)
                CHURCH_MSG(sc_msg_curse + 2);
            else
                sc_curse_lift(*p);
        }
        sc_gold_win_close();
    }
    for (i = 0, p = ids; i < n; i++, p++) {
        rec = s3_unit_record(*p);
        if (!rec[0xA3] || !MEM16(rec + 0x82))
            continue;
        found = 1;
        x003_msg_arg_set(*p, 1);
        x003_msg_arg_set(*p, 1);
        CHURCH_MSG(sc_msg_poison);
        sc_gold_win_open(0xF0, 0x98);
        x003_msg_arg_set(*p, 1);
        x003_msg_arg_set(10, 5);
        if (x024_ask_yes_no(sc_msg_poison + 1, 100)) {
            x003_windows_close_all();
            CHURCH_MSG(sc_msg_church + 3);
        } else {
            x003_windows_close_all();
            if (MEMS32(GS + 12) < 10)
                CHURCH_MSG(sc_msg_poison + 2);
            else {
                s1st_sound_cmd(0x101);
                rec[0xA3] = 0;
                sc_gold_add(-10);
                sc_gold_win_open(0xF0, 0x98);
                x003_msg_arg_set(*p, 1);
                s1st_jingle_wait();
                CHURCH_MSG(sc_msg_poison + 3);
            }
        }
        sc_gold_win_close();
    }
    if (!found) {
        x003_msg_arg_set(ids[0], 1);
        CHURCH_MSG(sc_msg_church + 2);
    }
    return 0;
}

/* how many members of the force X024 would promote now */
LIB(X1ASPI_C, 0x0605EB44) s32 sc_promotable_count(void)
{
    s16 ids[62];
    s32 cls, n, i, k = 0;

    n = x002_force_list(0, ids);
    for (i = 0; i < n; i++)
        if (!x024_church_can_promote(ids[i], &cls))
            k++;
    return k;
}

#define PROMO_FAILED() do { x003_windows_close_all(); CHURCH_MSG(sc_msg_promote + 3); s1st_wait_frames(30); \
        x003_windows_close_all(); } while (0)

/* promotion: while anybody may be promoted, a member picked from X024's list (refused: why), the new class asked and
 * set (X033); past class 72 (a second promotion) the goddess (actor 31) speaks, with a flash, and 0x0605F22C's
 * weapon follows. Flag 0x22E is set meanwhile, then cleared unless it was set before */
LIB(X1ASPI_C, 0x0605EB9C) s32 sc_church_promote(void)
{
    s16 ids[62];
    s32 cls, cursor = 0, was, id, r;
    u8 *rec;

    was = x002_flag_test(0x22E);
    if (!sc_promotable_count()) {
        CHURCH_MSG(sc_msg_promote);
        return 0;
    }
    x002_force_list(0, ids);
    x002_flag_set(0x22E);
    x024_church_list_init(1);
    while (sc_promotable_count()) {
        CHURCH_MSG(sc_msg_promote + 1);
        for (;;) {
            cursor = x024_church_select_member(6, cursor, 0);
            x003_windows_close_all();
            if (cursor == -1)
                goto out;
            x024_church_close(0);
            id = ids[cursor];
            rec = s3_unit_record(id);
            r = x024_church_can_promote(id, &cls);
            if (r == -1) {
                x003_msg_arg_set(id, 1);
                CHURCH_MSG(sc_msg_promote + 2);
            } else if (r) {
                x003_msg_arg_set(id, 1);
                CHURCH_MSG(sc_msg_promote + 3);
            } else if (!MEM16(rec + 0x82)) {
                x003_msg_arg_set(id, 1);
                CHURCH_MSG(sc_msg_promote + 4);
            } else
                break;
            x008_texts_free();
        }
        x008_icons_load();
        x024_church_promote_ui(cursor, cls);
        x003_msg_arg_set(id, 1);
        x003_msg_arg_set(cls, 3);
        if (!x024_ask_yes_no(sc_msg_promote + 5, 105)) {
            x024_church_close(1);
            if (WIDE_SEL(CLASSES, cls > 72, CLS_GT71(cls) && cls != 72)) {
                CHURCH_MSG(sc_msg_promote + 11);
                x022_actor_turn_toward(31, 7);
                x022_portrait_close(sc_priest);
                x022_portrait_forget(sc_priest);
                x003_msg_arg_set(id, 1);
                x003_msg_arg_set(CLS_REC(rec), 3);
                x003_msg_arg_set(cls, 3);
                x022_portrait_open(31, 42, 52, 0x880);
                CHURCH_MSG(sc_msg_promote + 12);
                x003_msg_arg_set(id, 1);
                x003_msg_arg_set(cls, 3);
                if (x033_set_class(id, cls) == -1)
                    PROMO_FAILED();
                else {
                    s1st_sound_cmd(0x21D);
                    x022_fade_color(0, 0, 31);
                    s1st_fade_wait();
                    x022_wait(10);
                    x022_fade_color(31, 31, 0);
                    s1st_fade_wait();
                    x022_wait(10);
                    x022_fade_color(0, 31, 0);
                    s1st_fade_wait();
                    x022_wait(10);
                    x022_fade_color(31, 0, 0);
                    s1st_fade_wait();
                    s1st_sound_cmd(0x106);
                    if (id == GS[0x100])
                        sc_leader_resprite();
                    s1st_jingle_wait();
                    x003_windows_close_all();
                    x022_portrait_close(31);
                    x022_portrait_forget(31);
                    x022_fade_color(0, 0, 0);
                    s1st_fade_wait();
                    x022_portrait_open(sc_priest, 42, 52, 0x880);
                    CHURCH_MSG(sc_msg_promote + 13);
                    sc_promo_weapon(id);
                }
            } else {
                x003_msg_arg_set(id, 1);
                x003_msg_arg_set(CLS_REC(rec), 3);
                x003_msg_arg_set(cls, 3);
                CHURCH_MSG(sc_msg_promote + 6);
                x003_msg_arg_set(id, 1);
                x003_msg_arg_set(cls, 3);
                if (x033_set_class(id, cls) == -1)
                    PROMO_FAILED();
                else {
                    s1st_sound_cmd(0x106);
                    if (id == GS[0x100])
                        sc_leader_resprite();
                    s1st_jingle_wait();
                    x003_windows_close_all();
                    CHURCH_MSG(sc_msg_promote + 7);
                }
            }
        }
        x024_church_close(0);
        x008_texts_free();
    }
out:
    x024_church_close(1);
    if (!was)
        x002_flag_clear(0x22E);
    return 0;
}

/* the church (a talk entry's call): priest a, messages from base on (base itself the greeting), X024/X033 loaded
 * (characters 12 and 14 fallen when flag 0x128 is set), then X024's menu until it is closed: raise, cure, promote,
 * save (left after it unless no save was wanted) */
LIB(X1ASPI_C, 0x0605F028) s32 sc_church(s32 a, s32 base)
{
    s32 c, r;

    sc_msg_church = base + 1;
    sc_msg_save = base + 7;
    sc_msg_raise = base + 9;
    sc_msg_poison = base + 13;
    sc_msg_curse = base + 17;
    sc_msg_promote = base + 25;
    sc_priest_prev = sc_priest;
    sc_priest = a;
    x022_portrait_open(a, 42, 52, 0x880);
    sc_church_load();
    if (x002_flag_test(0x128)) {
        MEM16(s3_unit_record(12) + 0x82) = 0;
        MEM16(s3_unit_record(14) + 0x82) = 0;
    }
    CHURCH_MSG(base);
    s1st_load_wait();
    for (;;) {
        c = x024_church_menu();
        x003_windows_close_all();
        if (c == -1)
            break;
        if (c == 0)
            sc_church_raise();
        else if (c == 1)
            sc_church_cure();
        else if (c == 2)
            sc_church_promote();
        else if (c == 3) {
            r = sc_church_save();
            x003_windows_close_all();
            if (r != -1)
                break;
        }
        CHURCH_MSG(sc_msg_church + 4);
        if (c == 3)
            s1st_load_wait();
    }
    x003_windows_close_all();
    CHURCH_MSG(sc_msg_church + 5);
    s1st_load_wait();
    x022_portrait_close(sc_priest);
    return 0;
}

/* the leader's sprite sheet reloaded (X008 20) after a class change, when the leader is a sprite object */
LIB(X1ASPI_C, 0x0605F1B8) void sc_leader_resprite(void)
{
    u8 *o = x008_unit_obj(GS[0x100]), *s;

    if (o && (o[92] & 15) == 1 && (s = (u8 *)MEM32(o + 88)) != 0) {
        MEM32(s + 36) = 0;
        x008_char_sprite(GS[0x100], 1);
        s1st_load_wait();
        x005_obj_set_sprite(o, -1);
    }
}

/* characters 46 and 47 promoted: the weapon worn becomes the next item (in the fourth item word, then worn), and the
 * item that word held is given back */
LIB(X1ASPI_C, 0x0605F22C) void sc_promo_weapon(s32 id)
{
    u16 *rec;
    s32 old;

    if ((u32)(id - 46) > 1)
        return;
    rec = (u16 *)s3_unit_record(id);
    old = (s16)rec[27];                         /* +54, the fourth item word */
    rec[27] = rec[22] + 1;                      /* +44, the weapon */
    rec[22] = 0;
    x002_equip(id, 3);
    if (old)
        x002_give_item(id, old);
}

/* (7 churches' talk entry) leaving: exit 1 prefetched, the door (X005 word 32's +2, sound 0x234), NPCs 44 and 45
 * moving aside, the leader (7) walking out, then exit request 1 */
LIB(X1ASPI_C, 0x0605F2AC) void sc_church_walk_out(void)
{
    x002_cutscene_begin();
    x002_prefetch_exit(1);
    MEM16(X005_SLOT32 + 2) = 0x4000;
    s1st_sound_cmd(0x234);
    sc_npc_script_go(44, sc_exit_script_a);
    sc_npc_script_go(45, sc_exit_script_b);
    sc_npc_script_wait(44);
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x06A00000, 0x05200000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    MEM32(FIELD + 4) = 1;
    x002_cutscene_end();
}

/* the scene's start: the map's header and a second scenery pointer (0x060A000C when the header has bit 1 without
 * bit 7, else in place at 0x0029210C) with its count, the model objects freed, the scene's lists set up, the light
 * kept */
LIB(X1ASPI_C, 0x0605F370) void sc_scene_start(void)
{
    u8 *h = (u8 *)MEM32(MEM32(0x00290000));
    u16 *count;

    sc_map_header = h;
    if ((*h & 2) && !(*h & 0x80)) {
        sc_scenery_alt = (u8 *)0x060A000C;
        count = (u16 *)0x060A0008;
    } else {
        sc_scenery_alt = (u8 *)0x0029210C;
        count = (u16 *)0x00292108;
    }
    sc_scenery_alt_count = *count;
    sc_mobjs_init();
    sc_lists_start(sc_scene_lists);
    sc_light_fetch();
}

/* (HQ talk entries) the member talked to steps to the front of force 3's queue */
LIB(X1ASPI_H, 0x0605E06C) s32 sc_hq_talk_front(s32 a)
{
    return sc_hq_to_front(a, 3);
}

/* the HQ's members: the characters of force group `force` (58 too in scene 0x76), every place's condition 0x1103,
 * each member's own place (unless the leader's) shown always and its sprite sheet loaded when it isn't yet, then the
 * places put from actor 71 on (flag 0x22E set) */
LIB(X1ASPI_H, 0x0605E428) s32 sc_hq_members(u8 *places, s32 force)
{
    s16 ids[60];
    s32 n = 0, i, k, id, seen58 = 0;
    u32 dst = 0x00290000;

    x002_flag_set(0x22E);
    for (i = 0; i <= 59; i++)
        if ((x002_force_nibble_get(i * 4) & 7) == force) {
            ids[n++] = i;
            if (i == 58)
                seen58 = 1;
        }
    if (!seen58 && MEMS16(GS + 16) == 0x76)
        ids[n++] = 58;
    HQ_PLACES_RESET(places);
    for (i = 0; i < n; i++) {
        id = ids[i];
        if (id == GS[0x100])
            continue;
        HQ_PLACE_TAKE(places, id, k);
        if (k > 59)
            continue;
        if (x005_sprite_get_entry(id))
            continue;
        HQ_SHEET_LOAD(id, dst);
    }
    s1st_load_wait();
    return x008_statics_place(places, 71);
}

/* room in the HQ for force group g: 12 less the characters whose force nibble is g, at least 1 */
LIB(X1ASPI_H, 0x0605E6F0) s32 sc_hq_room(s32 g)
{
    s32 i, n = 12;

    for (i = 0; i <= 59; i++)
        if (x002_force_nibble_get(i * 4) == g)
            n--;
    if (n <= 0)
        n = 1;
    return n;
}

/* the HQ of forces 2 and 3 (scene 10's): characters 14, 39, 45 and 47 when in a force, placed as in sc_hq_members;
 * then the 8 HQ order bytes' figures (through sc_hq_pairs) take the places of code 9999 (shown as figure + 200, the
 * last one's next place 9998), their sheets loaded from files 0xC4 / 0xC5 in turn; then the places put from actor
 * 71 on, actors 71-79 given +24 = 0x1E0000, and the scene file reloaded next time */
LIB(X1ASPI_H, 0x0605E734) s32 sc_hq_members_heads(u8 *places, s32 force)
{
    s16 ids[5];
    s32 n = 0, i, k, id, v, room, flip = 0, off, size;
    u32 dst = 0x00290000;
    u8 *p, *o;
    const u16 *t;

    x002_flag_set(0x22E);
    if ((u32)(force - 2) <= 1) {
        if (x002_force_nibble_get(14 * 4) & 7) {
            ids[0] = 14;
            n = 1;
        }
        if (x002_force_nibble_get(39 * 4) & 7)
            ids[n++] = 39;
        if (x002_force_nibble_get(45 * 4) & 7)
            ids[n++] = 45;
        if (x002_force_nibble_get(47 * 4) & 7)
            ids[n++] = 47;
        ids[n] = -1;
        room = sc_hq_room(force);
        HQ_PLACES_RESET(places);
        for (i = 0; i < n; i++) {
            id = ids[i];
            if (id == GS[0x100])
                continue;
            HQ_PLACE_TAKE(places, id, k);
            if (k > 59)
                continue;
            if (x005_sprite_get_entry(id))
                continue;
            HQ_SHEET_LOAD(id, dst);
        }
        for (i = 0; i <= 7; i++) {
            v = sc_hq_pair_map(sc_hq_order_get(i, force));
            if (!v)
                continue;
            for (k = 0, p = places; k <= 67; k++, p += 24) {
                if (MEMS16(p) == -1) {
                    k = 68;
                    break;
                }
                if (MEM32(p) == 0x270F1103) {
                    MEM16(p) = v + 200;
                    MEM16(p + 2) = 0xFFFF;
                    if (i + 1 == room && MEMS16(p + 24) == 9999)
                        MEM16(p + 24) = 9998;
                    break;
                }
            }
            if (k > 67)
                continue;
            if (x005_sprite_get_entry(v + 200))
                continue;
            t = sc_hq_figure_files + v * 2;
            off = t[0] << 11;
            size = t[1] << 4;
            dst -= size;
            s1st_debug_print_hex(dst, 32, 2);
            flip ^= 1;
            s1st_load_at(flip ? 0xC4 : 0xC5, dst, off, size);
            sc_hq_sheet_add(dst);
        }
        s1st_load_wait();
    }
    x008_statics_place(places, 71);
    for (i = 71; i <= 79; i++)
        if ((o = x008_unit_obj(i)) != 0)
            MEM32(o + 24) = 0x1E0000;
    return x002_scene_cache_invalidate();
}

/* HQ member a (actor 72-79) to the front of the queue: actors 71..a-1 each step to the next one's home, a walks to
 * 71's (faster the farther), then the force's HQ order and the actor table move up one and a's goes first; -1 when
 * a isn't 72-79 */
LIB(X1ASPI_H, 0x0605EB0C) s32 sc_hq_to_front(s32 a, s32 force)
{
    u8 *front, *o, *nx;
    u8 **slots;
    u8 *keep;
    s32 i, k, fx, fz, d, dx, dz, first;

    sc_hq_talk_start(a);
    k = a - 71;
    if ((u32)(a - 72) > 7)
        return -1;
    front = x008_unit_obj(71);
    fx = MEMS16(front + 104);
    i = 71;
    fz = MEMS16(front + 106);
    while (i < a) {
        o = x008_unit_obj(i);
        i++;
        nx = x008_unit_obj(i);
        o[98] |= 1;
        MEM32(o + 52) = 0x80000;
        x005_obj_move_to(o, MEMS16(nx + 104) << 16, MEM32(nx + 16), MEMS16(nx + 106) << 16);
        MEM16(o + 104) = MEM16(nx + 104);
        MEM16(o + 106) = MEM16(nx + 106);
        x005_obj_set_script(o, sc_hq_step);
    }
    o = x008_unit_obj(i);
    o[98] |= 1;
    o[99] = 0;
    MEM32(o + 52) = 0x80000;
    d = MEMS32(o + 12) - (fx << 16);
    if (d < 0)
        d += 0xFFFF;
    dx = (s16)((u32)d >> 16);
    d = MEMS32(o + 20) - (fz << 16);
    if (d < 0)
        d += 0xFFFF;
    dz = (s16)((u32)d >> 16);
    d = s1st_slDivFX(MEM32(o + 52) * 2, (s1st_isqrt(dx * dx + dz * dz) + 4) * MEM32(o + 76));
    if (d <= 0x7FFFF)
        d = 0x80000;
    MEM32(o + 44) = -d;
    x005_obj_move_to(o, fx << 16, MEM32(front + 16), fz << 16);
    MEM16(o + 104) = fx;
    MEM16(o + 106) = fz;
    x005_obj_set_script(o, sc_hq_step);
    x005_obj_wait_script(o);
    slots = x008_unit_obj_slot(71);
    first = sc_hq_order_get(k, force);
    keep = slots[k];
    for (i = k; i > 0; i--) {
        sc_hq_order_set(i, force, sc_hq_order_get(i - 1, force));
        slots[i] = slots[i - 1];
    }
    d = sc_hq_order_set(0, force, first);
    slots[0] = keep;
    return d;
}

/* k through sc_hq_pairs: its value, or k itself when no pair has it */
LIB(X1ASPI_H, 0x06060180) s32 sc_hq_pair_map(s32 k)
{
    const u8 *p = sc_hq_pairs;
    u32 a, b;

    for (;;) {
        a = p[0];
        b = p[1];
        p += 2;
        if (a == 0xFF)
            return k;
        if (a == (u32)k)
            return b;
    }
}

/* the owner of the force's HQ figures (game state +0x102): character 39 for force 2, 45 for force 3, else -1 */
LIB(X1ASPI_H, 0x060601A4) s32 sc_hq_owner(void)
{
    s32 f = GS[0x102] & 3;

    if (f == 2)
        return 39;
    if (f == 3)
        return 45;
    return -1;
}

/* the figure of class cls in the owner's rows of sc_hq_class_tbl, 0 for none */
LIB(X1ASPI_H, 0x060601D0) s32 sc_hq_figure(s32 cls)
{
    s32 h = sc_hq_owner();
    const s16 *p;

    for (p = sc_hq_class_tbl; p[0] != -1; p += 4)
        if (p[0] == h && p[1] == cls)
            return p[2];
    return 0;
}

/* the fourth word of the first sc_hq_class_tbl row of class cls (any owner), 0 for none */
LIB(X1ASPI_H, 0x0606020C) s32 sc_hq_class_x(s32 cls)
{
    const s16 *p;

    for (p = sc_hq_class_tbl; p[0] != -1; p += 4)
        if (p[1] == cls)
            return p[3];
    return 0;
}

/* sc_hq_class_x of an actor's figure (its sprite's code +34 less 200, 0-255), 0 when it has none */
LIB(X1ASPI_H, 0x06060230) s32 sc_actor_class_x(s32 a)
{
    u8 *o = x008_unit_obj(a), *s;
    s32 v;

    if (!o || (MEMS8(o + 92) & 15) != 1)
        return 0;
    s = (u8 *)MEM32(o + 88);
    if (!s)
        return 0;
    v = MEMS16(s + 34) - 200;
    if ((u32)v > 255)
        return 0;
    return sc_hq_class_x(v);
}

/* the number of HQ figure variables */
LIB(X1ASPI_H, 0x0606028C) s32 sc_svar_count(void)
{
    return 8;
}

/* scenario variables 0-7 packed: the non-zero ones moved down in order, the rest cleared */
LIB(X1ASPI_H, 0x06060290) void sc_svars_pack(void)
{
    s32 i, n = 0, v;

    for (i = 0; i <= 7; i++) {
        v = (s16)x002_svar_get(i);
        if (v) {
            x002_svar_set(n, v);
            n++;
        }
    }
    for (; n <= 7; n++)
        x002_svar_set(n, 0);
}

/* class cls's figure (sc_hq_figure, 1-255) put in the first free scenario variable: its number, else -1 */
LIB(X1ASPI_H, 0x060602E8) s32 sc_hq_figure_add(s32 cls)
{
    s32 f = sc_hq_figure(cls), i;

    if ((u32)(f - 1) > 0xFE)
        return -1;
    for (i = 0; i <= 7; i++)
        if (!x002_svar_get(i)) {
            x002_svar_set(i, f);
            return i;
        }
    return -1;
}

/* class cls's figure taken out of the scenario variables (then packed): the variable it was in, else -1 */
LIB(X1ASPI_H, 0x06060340) s32 sc_hq_figure_remove(s32 cls)
{
    s32 f = sc_hq_figure(cls), i;

    if ((u32)(f - 1) > 0xFE)
        return -1;
    for (i = 0; i <= 7; i++)
        if (x002_svar_get(i) == f) {
            x002_svar_set(i, 0);
            sc_svars_pack();
            return i;
        }
    return -1;
}

/* a monster's (u > 127) class figure added (sc_hq_figure_add), else -1 */
LIB(X1ASPI_H, 0x060603A4) s32 sc_unit_figure_add(s32 u)
{
    if (u <= 127)
        return -1;
    return sc_hq_figure_add(s3_unit_record(u)[0x78]);
}

/* a monster's class figure removed (sc_hq_figure_remove), else -1 */
LIB(X1ASPI_H, 0x060603D4) s32 sc_unit_figure_remove(s32 u)
{
    if (u <= 127)
        return -1;
    return sc_hq_figure_remove(s3_unit_record(u)[0x78]);
}

/* the non-zero scenario variables 0-7 (as s16) written to out, -1 after them (out may be 0): how many */
LIB(X1ASPI_H, 0x06060404) s32 sc_svars_list(s16 *out)
{
    s32 i, n = 0, v;

    for (i = 0; i <= 7; i++) {
        v = (s16)x002_svar_get(i);
        if (v) {
            n++;
            if (out)
                *out++ = v;
        }
    }
    if (out)
        *out = -1;
    return n;
}

/* talking to HQ member a: flags 0x138 and 0x137 set, then in a cutscene a and the leader face each other and the
 * scene's talk (0x0606044C) runs with a's sc_actor_class_x */
LIB(X1ASPI_H, 0x06060730) s32 sc_hq_talk_start(s32 a)
{
    s32 x = sc_actor_class_x(a);

    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actors_face_each_other(a, GS[0x100]);
    sc_hq_say(a, x);
    return x002_cutscene_end();
}
