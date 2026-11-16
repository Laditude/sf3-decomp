/* X1ASPI_H.BIN: Aspia's headquarters (the HQ's places, queue and figures are lib_town1.c's): the officers (actor 61,
 * 62 once flag 0xC4B is set; actor 45) and their menus (X026, file 0x1DB at 0x06078000), new members joining the
 * HQ's figures, and the "start a new game" question. X1BEERJI's HQ has twins of most of these with other messages. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x060622B2) const u8 hqb_who_060622B0[2] = HQB_WHO_BYTES;
#endif

#define asph_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))        /* 1ST: the loads given up */
#define asph_yes_no         CALLF(0x0606809C, s32, (s32))          /* X021 export 0: the yes/no window, 0 yes */
#define asph_ask_yes_no     CALLF(0x0607045C, s32, (s32, s32))     /* X022 93: 0 yes */
#define asph_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 95: a balloon over an actor */
#define asph_unit_obj_free  CALLF(0x060545D8, void, (s32))         /* X007 export 18 */
#define asph_party_screen   CALLF(0x06078000, void, (void))        /* X026 export 0 */
#define asph_hq_menu        CALLF(0x0607800C, s32, (s32))          /* X026 1: -1/0 out, 1-3 the choice */
#define asph_withdraw       CALLF(0x06078018, s32, (s32, s32))     /* X026 2: (msg, label) */
#define asph_deposit        CALLF(0x06078024, s32, (s32, s32))     /* X026 3: (msg, label) */
#define ASPH_SAY_ID         MEM32(0x06023B04)       /* the message X022 19 says next */
#define ASPH_PAD_HELD       MEM16(0x060214AC)
#define ASPH_GS             ((u8 *)MEM32(0x0602A054))   /* the game state: +18 the entry, +0x102 the force */
#define ASPH_X007_STATE     (*(u8 **)0x060545E4)    /* X007 export 19: +0 busy, +6 a count, +8 the unit */
#define ASPH_BYE_MSG        MEM32(0x06062264)       /* the officer's last words */
#define ASPH_PLACES         0x06061F7C              /* the HQ's places (sc_hq_members) */
#define ASPH_PLACES_10      0x06062144              /* the same with heads, on entry 10 */
#define ASPH_TALK           0x060622B0              /* the scene's talk table */
#define ASPH_PF             0x80                    /* portrait flags */
#define ASPH_MENU_WIN(msg)  x003_msg_window(msg, 90, 20, 0x81)
#define ASPH_OFF            0x10000000              /* far away: an actor put out of sight */

/* "start a new game?" (0x992): with yes, the files loaded (0x300 at 0x00200000, X033 at 0x06078000), X033's new
 * game and scene 93's files; with no, the loads given up */
ORIG(0x0605E080) void asph_new_game(void)
{
    s32 r;

#if OPT_HQ_BESTIARY
    if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
    x002_cutscene_begin();
    s1st_file_load(0x300, 0);
    s1st_file_load(0x1DA, 0);
    ASPH_SAY_ID = 0x992;
    x022_say(-1, ASPH_PF);
    while (ASPH_PAD_HELD)
        s1st_wait_frames(1);
    r = asph_yes_no(0);
    x003_windows_close_all();
    if (r == 0) {
        s1st_file_load(0x300, 0x00200000);
        s1st_file_load(0x1DA, 0x06078000);
        s1st_load_wait();
        x033_new_game();
        x002_scene_load_files(93);
        s1st_load_wait();
    } else
        asph_load_flush();
    x002_cutscene_end();
}

/* actor 45 turns to the leader and talks about room 3's figure (0x9A9 on), asks; yes: 0x96E, no: four more lines */
ORIG(0x0605E15C) s32 asph_talk45(void)
{
    x002_cutscene_begin();
    x022_actor_turn_toward(45, 7);
    ASPH_SAY_ID = 0x9A9;
    x003_msg_arg_set(sc_hq_room(3), 5);
    x022_say_keep(45, ASPH_PF);
    x022_say_keep(45, ASPH_PF);
    if (asph_ask_yes_no(7, 0)) {
        x022_say_keep(45, ASPH_PF);
        x022_say_keep(45, ASPH_PF);
        x022_say_keep(45, ASPH_PF);
        x022_say(45, ASPH_PF);
    } else {
        ASPH_SAY_ID = 0x96E;
        x022_say_keep(45, ASPH_PF);
    }
    return x002_cutscene_end();
}

s32 asph_officer_menu(s32 who, s32 msg);

/* the officer (61, or 62 with flag 0xC4B) talked to: the first time 0x993 (flag 0x82F), then the menu (messages
 * 0x97F, with flag 0xC4B 0x994) and, when it was left, the last words (0x967, with the flag 0x966) */
ORIG(0x0605E208) s32 asph_officer(void)
{
    s32 who = x002_flag_test(0xC4B) ? 62 : 61, msg;

    ASPH_BYE_MSG = x002_flag_test(0xC4B) ? 0x966 : 0x967;
    msg = x002_flag_test(0xC4B) ? 0x994 : 0x97F;
    x002_cutscene_begin();
    x022_actor_turn_toward(who, 7);
    if (!x002_flag_test(0x82F)) {
        ASPH_SAY_ID = 0x993;
        x022_say(who, ASPH_PF);
        x002_flag_set(0x82F);
    }
    if (asph_officer_menu(who, msg) == 0) {
        ASPH_SAY_ID = ASPH_BYE_MSG;
        x022_say(who, ASPH_PF);
    }
    return x002_cutscene_end();
}

/* entering (flag 0x201): the force's members placed (with heads on entry 10), the talk table, the last words 0x97F;
 * actor 31 put away until flag 0xC4B */
ORIG(0x0605E2F0) s32 asph_enter(void)
{
    u8 *gs;

    x002_cutscene_begin();
    x002_flag_set(0x201);
    gs = ASPH_GS;
    if (MEMS16(gs + 18) == 10)
        sc_hq_members_heads((u8 *)ASPH_PLACES_10, MEM8(gs + 0x102));
    else
        sc_hq_members((u8 *)ASPH_PLACES, MEM8(gs + 0x102));
    x022_set_talk(ASPH_TALK);
    ASPH_BYE_MSG = 0x97F;
    if (!x002_flag_test(0xC4B))
        x022_actor_set_pos(31, ASPH_OFF, ASPH_OFF);
    x002_cutscene_end();
    return 0;
}

/* the officer's menu (X026; its portrait open, window msg): 1 deposit (msg + 1), 2 withdraw (msg + 7), 3 the
 * party screen (with members to show; else msg + 18); -1 or 0 back */
ORIG(0x0605E5D0) s32 asph_officer_menu(s32 who, s32 msg)
{
    s32 r;

    x022_portrait_open(who, 44, 52, ASPH_PF);
    s1st_file_load_wait(0x1DB, 0x06078000);
    ASPH_MENU_WIN(msg);
    s1st_load_wait();
    for (;;) {
        r = asph_hq_menu(0);
        x003_windows_close_all();
        if (r == -1 || r == 0) {
            x022_portrait_close(who);
            return r;
        }
        if (r == 1)
            asph_deposit(msg + 1, 0x976);
        else if (r == 2)
            asph_withdraw(msg + 7, 0x976);
        else if (r == 3) {
            x002_force_party_resize(12);
            if (x002_force_list(2, 0) == 0)
                ASPH_MENU_WIN(msg + 18);
            else {
                x022_portrait_close(who);
                asph_party_screen();
                x022_portrait_open(who, 44, 52, ASPH_PF);
            }
        }
        ASPH_MENU_WIN(msg);
    }
}

/* member a's words in the HQ: 0x9B6 + x; once flag 0x103 is set, 0x9B7 for x > 4, else 0x9B6 */
ORIG(0x0606044C) s32 asph_hq_say(s32 a, s32 x)
{
    if (x002_flag_test(0x103))
        x = x > 4 ? 1 : 0;
    ASPH_SAY_ID = 0x9B6 + x;
    return x022_say(a, ASPH_PF);
}

/* after talking with who (the HQ's owner): figures of units 0x80-0xBB that left removed; then the unit X007 holds
 * (a new member, id > 127, without +0x82) with a figure of its class, while the scenario variables have room, is
 * asked to stay (0x9B5): yes, it walks to who and joins the figures (sound 0x107); no (0x9B6), its figure goes (sound
 * 0x103). The unit's id, or 0 */
ORIG(0x06060498) s32 asph_new_member(s32 who)
{
    s32 u, fig, snd, r;
    u8 *rec, *st, *a;

    for (u = 0x80; u <= 0xBB; u++) {
        rec = (u8 *)x002_get_unit_record(u);
        if (MEMS16(rec + 0x82) == 0 && MEM8(rec + 0x99) && (MEM8(rec + 15) & 0x80))
            sc_unit_figure_remove(u);
    }
    if (who != sc_hq_owner())
        return 0;
    st = ASPH_X007_STATE;
    if (MEMS16(st) != 0 || MEMS16(st + 6) <= 0)
        return 0;
    u = MEMS16(st + 8);
    if (u <= 127)
        return 0;
    rec = (u8 *)x002_get_unit_record(u);
    if (MEMS16(rec + 0x82) > 0)
        return 0;
    fig = sc_hq_figure(MEM8(rec + 120));
    if (!fig)
        return 0;
    if (sc_svar_count() <= sc_svars_list(0))
        return 0;
    if (sc_unit_figure_add(u) == -1)
        return 0;
    x002_cutscene_begin();
    asph_actor_emote(u, 0);
    x022_wait(15);
    x022_camera_follow(u, 1);
    x022_actor_turn_toward(u, who);
    x022_wait(15);
    asph_hq_say(u, sc_hq_class_x(fig));
    x003_msg_arg_set(u, 1);
    ASPH_SAY_ID = 0x9B5;
    x022_say(-1, ASPH_PF);
    while (ASPH_PAD_HELD)
        s1st_wait_frames(1);
    r = asph_yes_no(0);
    x003_windows_close_all();
    if (r == 0) {
        a = (u8 *)x022_actor_get(who, 0x1);
        x022_actor_walk_to(u, MEM32(a + 12), MEM32(a + 20));
        x022_actor_wait_move(u);
        x022_camera_follow(who, 1);
        x022_actor_set_pos(u, ASPH_OFF, ASPH_OFF);
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(u, 1);
        ASPH_SAY_ID = 0x9B5;
        x022_say(-1, ASPH_PF);
        snd = 0x107;
    } else {
        x022_camera_follow(who, 1);
        x022_actor_set_pos(u, ASPH_OFF, ASPH_OFF);
        x003_msg_arg_set(u, 1);
        ASPH_SAY_ID = 0x9B6;
        x022_say(-1, ASPH_PF);
        sc_unit_figure_remove(u);
        snd = 0x103;
    }
    s1st_sound_cmd(snd);
    s1st_jingle_wait();
    s1st_wait_frames(2);
    x003_windows_close_all();
    asph_unit_obj_free(u);
    MEM8(x002_get_unit_record(u) + 0x99) = 0;
    MEM8(x002_get_unit_record(u) + 0x98) = 0;
    x002_cutscene_end();
    return u;
}
