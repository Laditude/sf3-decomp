/* X1BEERJI.BIN: a headquarters at the beer town (the HQ's places, queue and figures are lib_town1.c's): the officer
 * (actor 61) and his menu (X026, file 0x1DB at 0x06078000), actor 45, new members joining the HQ's figures, and the
 * "start a new game" question. Most functions are twins of X1ASPI_H's with other messages. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06061ECA) const u8 hqb_who_06061EC8[2] = HQB_WHO_BYTES;
#endif

#define bji_load_flush      CALLF(FN1ST(0x06011F7C), void, (void))        /* 1ST: the loads given up */
#define bji_yes_no          CALLF(0x0606809C, s32, (s32))          /* X021 export 0: the yes/no window, 0 yes */
#define bji_ask_yes_no      CALLF(0x0607045C, s32, (s32, s32))     /* X022 93: 0 yes */
#define bji_actor_emote     CALLF(0x06070474, s32, (s32, s32))     /* X022 95: a balloon over an actor */
#define bji_unit_obj_free   CALLF(0x060545D8, void, (s32))         /* X007 export 18 */
#define bji_party_screen    CALLF(0x06078000, void, (void))        /* X026 export 0 */
#define bji_hq_menu         CALLF(0x0607800C, s32, (s32))          /* X026 1: -1/0 out, 1-3 the choice */
#define bji_withdraw        CALLF(0x06078018, s32, (s32, s32))     /* X026 2: (msg, label) */
#define bji_deposit         CALLF(0x06078024, s32, (s32, s32))     /* X026 3: (msg, label) */
#define BJI_SAY_ID          MEM32(0x06023B04)       /* the message X022 19 says next */
#define BJI_PAD_HELD        MEM16(0x060214AC)
#define BJI_GS              ((u8 *)MEM32(0x0602A054))   /* the game state: +18 the entry, +0x102 the force */
#define BJI_X007_STATE      (*(u8 **)0x060545E4)    /* X007 export 19: +0 busy, +6 a count, +8 the unit */
#define BJI_BYE_MSG         MEM32(0x06061E88)       /* set to 0x97E on entry */
#define BJI_PLACES          0x06061BA0              /* the HQ's places (sc_hq_members) */
#define BJI_PLACES_10       0x06061D68              /* the same with heads, on entry 10 */
#define BJI_TALK            0x06061EC8              /* the scene's talk table */
#define BJI_PF              0x80                    /* portrait flags */
#define BJI_MENU_WIN(msg)   x003_msg_window(msg, 90, 20, 0x81)
#define BJI_OFF             0x10000000              /* far away: an actor put out of sight */

/* "start a new game?" (0x991): with yes, the files loaded (0x300 at 0x00200000, X033 at 0x06078000), X033's new
 * game and scene 93's files; with no, the loads given up */
ORIG(0x0605E080) void bji_new_game(void)
{
    s32 r;

#if OPT_HQ_BESTIARY
    if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
    x002_cutscene_begin();
    s1st_file_load(0x300, 0);
    s1st_file_load(0x1DA, 0);
    BJI_SAY_ID = 0x991;
    x022_say(-1, BJI_PF);
    while (BJI_PAD_HELD)
        s1st_wait_frames(1);
    r = bji_yes_no(0);
    x003_windows_close_all();
    if (r == 0) {
        s1st_file_load(0x300, 0x00200000);
        s1st_file_load(0x1DA, 0x06078000);
        s1st_load_wait();
        x033_new_game();
        x002_scene_load_files(93);
        s1st_load_wait();
    } else
        bji_load_flush();
    x002_cutscene_end();
}
/* actor 45 turns to the leader and talks about room 3's figure (0x993 on), asks; yes: 0x96D, no: four more lines */
ORIG(0x0605E15C) s32 bji_talk45(void)
{
    x002_cutscene_begin();
    x022_actor_turn_toward(45, 7);
    BJI_SAY_ID = 0x993;
    x003_msg_arg_set(sc_hq_room(3), 5);
    x022_say_keep(45, BJI_PF);
    x022_say_keep(45, BJI_PF);
    if (bji_ask_yes_no(7, 0)) {
        x022_say_keep(45, BJI_PF);
        x022_say_keep(45, BJI_PF);
        x022_say_keep(45, BJI_PF);
        x022_say(45, BJI_PF);
    } else {
        BJI_SAY_ID = 0x96D;
        x022_say_keep(45, BJI_PF);
    }
    return x002_cutscene_end();
}
s32 bji_officer_menu(s32 who, s32 msg);

/* the officer (actor 61) talked to: the first time 0x992 (flag 0x82F), then the menu (messages 0x97E) and, when it
 * was left, 0x966 */
ORIG(0x0605E208) s32 bji_officer(void)
{
    x002_cutscene_begin();
    x022_actors_face_each_other(61, 7);
    if (!x002_flag_test(0x82F)) {
        BJI_SAY_ID = 0x992;
        x022_say(61, BJI_PF);
        x002_flag_set(0x82F);
    }
    if (bji_officer_menu(61, 0x97E) == 0) {
        BJI_SAY_ID = 0x966;
        x022_say(61, BJI_PF);
    }
    return x002_cutscene_end();
}

/* entering (flag 0x201): the force's members placed (with heads on entry 10; else actor 63 put away unless force
 * nibble 0xCC has its low bits), the talk table, 0x97E kept */
ORIG(0x0605E2AC) s32 bji_enter(void)
{
    u8 *gs;

    x002_cutscene_begin();
    x002_flag_set(0x201);
    gs = BJI_GS;
    if (MEMS16(gs + 18) == 10)
        sc_hq_members_heads((u8 *)BJI_PLACES_10, MEM8(gs + 0x102));
    else {
        sc_hq_members((u8 *)BJI_PLACES, MEM8(gs + 0x102));
        if (!(x002_force_nibble_get(0xCC) & 7))
            x022_actor_set_pos(63, BJI_OFF, BJI_OFF);
    }
    x022_set_talk(BJI_TALK);
    BJI_BYE_MSG = 0x97E;
    x002_cutscene_end();
    return 0;
}

/* the officer's menu (X026; its portrait open, window msg): 1 deposit (msg + 1), 2 withdraw (msg + 7), 3 the
 * party screen (with members to show; else msg + 18); -1 or 0 back */
ORIG(0x0605E594) s32 bji_officer_menu(s32 who, s32 msg)
{
    s32 r;

    x022_portrait_open(who, 44, 52, BJI_PF);
    s1st_file_load_wait(0x1DB, 0x06078000);
    BJI_MENU_WIN(msg);
    s1st_load_wait();
    for (;;) {
        r = bji_hq_menu(0);
        x003_windows_close_all();
        if (r == -1 || r == 0) {
            x022_portrait_close(who);
            return r;
        }
        if (r == 1)
            bji_deposit(msg + 1, 0x975);
        else if (r == 2)
            bji_withdraw(msg + 7, 0x975);
        else if (r == 3) {
            x002_force_party_resize(12);
            if (x002_force_list(2, 0) == 0)
                BJI_MENU_WIN(msg + 18);
            else {
                x022_portrait_close(who);
                bji_party_screen();
                x022_portrait_open(who, 44, 52, BJI_PF);
            }
        }
        BJI_MENU_WIN(msg);
    }
}
/* member a's words in the HQ: 0x99A + x; once flag 0x103 is set, 0x99B for x > 4, else 0x99A */
ORIG(0x06060070) s32 bji_hq_say(s32 a, s32 x)
{
    if (x002_flag_test(0x103))
        x = x > 4 ? 1 : 0;
    BJI_SAY_ID = 0x99A + x;
    return x022_say(a, BJI_PF);
}
/* after talking with who (the HQ's owner): figures of units 0x80-0xBB that left removed; then the unit X007 holds
 * (a new member, id > 127, without +0x82) with a figure of its class, while the scenario variables have room, is
 * asked to stay (0x999): yes, it walks to who and joins the figures (sound 0x107); no (0x99A), its figure goes (sound
 * 0x103). The unit's id, or 0 */
ORIG(0x060600BC) s32 bji_new_member(s32 who)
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
    st = BJI_X007_STATE;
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
    bji_actor_emote(u, 0);
    x022_wait(15);
    x022_camera_follow(u, 1);
    x022_actor_turn_toward(u, who);
    x022_wait(15);
    bji_hq_say(u, sc_hq_class_x(fig));
    x003_msg_arg_set(u, 1);
    BJI_SAY_ID = 0x999;
    x022_say(-1, BJI_PF);
    while (BJI_PAD_HELD)
        s1st_wait_frames(1);
    r = bji_yes_no(0);
    x003_windows_close_all();
    if (r == 0) {
        a = (u8 *)x022_actor_get(who, 0x1);
        x022_actor_walk_to(u, MEM32(a + 12), MEM32(a + 20));
        x022_actor_wait_move(u);
        x022_camera_follow(who, 1);
        x022_actor_set_pos(u, BJI_OFF, BJI_OFF);
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(u, 1);
        BJI_SAY_ID = 0x999;
        x022_say(-1, BJI_PF);
        snd = 0x107;
    } else {
        x022_camera_follow(who, 1);
        x022_actor_set_pos(u, BJI_OFF, BJI_OFF);
        x003_msg_arg_set(u, 1);
        BJI_SAY_ID = 0x99A;
        x022_say(-1, BJI_PF);
        sc_unit_figure_remove(u);
        snd = 0x103;
    }
    s1st_sound_cmd(snd);
    s1st_jingle_wait();
    s1st_wait_frames(2);
    x003_windows_close_all();
    bji_unit_obj_free(u);
    MEM8(x002_get_unit_record(u) + 0x99) = 0;
    MEM8(x002_get_unit_record(u) + 0x98) = 0;
    x002_cutscene_end();
    return u;
}
