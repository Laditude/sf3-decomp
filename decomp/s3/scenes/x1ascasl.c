/* X1ASCASL.BIN: Aspia's castle (the scene's start, searches and header hooks are lib_town3.c's): its gates and doors
 * (scene objects that open with one of two scripts and go away, a flag 0x201-0x207 each), the notes and signs read
 * (messages 0x9BA-0x9C9), actor 69's yes/no talk and actor 72. */
#include "scene.h"

#define cas_ask_yes_no      CALLF(0x0607045C, s32, (s32, s32))     /* X022 93: 0 yes */
#define CAS_SAY_ID          MEM32(0x06023B04)       /* the message X022 19 says next */
#define CAS_EXIT_STATE      (*(u8 **)0x0602A06C)    /* X002 data: +4 the way out */
#define CAS_PF              0x80                    /* portrait flags */
#define CAS_OPEN_A          0x06062A94              /* object scripts: a door or gate half opening */
#define CAS_OPEN_B          0x06062A34
#define CAS_OFF             0x10000000              /* far away: an object put out of sight */

/* a door: object id opens with its script and goes away, flag set */
#define CAS_DOOR(id, script, flag) do { \
        x002_cutscene_begin(); \
        sc_obj_script(id, script); \
        sc_obj_wait_script(id); \
        sc_obj_stop_at(id, CAS_OFF, CAS_OFF); \
        x002_flag_set(flag); \
        return x002_cutscene_end(); } while (0)

/* a gate of two halves (a, b) the same way */
#define CAS_GATE(a, b, flag) do { \
        x002_cutscene_begin(); \
        sc_obj_script(a, CAS_OPEN_A); \
        sc_obj_script(b, CAS_OPEN_B); \
        sc_obj_wait_script(b); \
        sc_obj_stop_at(a, CAS_OFF, CAS_OFF); \
        sc_obj_stop_at(b, CAS_OFF, CAS_OFF); \
        x002_flag_set(flag); \
        return x002_cutscene_end(); } while (0)

/* a note read in a cutscene */
#define CAS_READ(msg) do { \
        x002_cutscene_begin(); \
        sc_say_random(msg); \
        return x002_cutscene_end(); } while (0)

/* leaving by the main gate (objects 248, 249): it opens, the leader walks out to (0x620, 0x2E0), way out 2 */
ORIG(0x0605E06C) s32 cas_leave(void)
{
    x002_cutscene_begin();
    sc_obj_script(248, CAS_OPEN_A);
    sc_obj_script(249, CAS_OPEN_B);
    sc_obj_wait_script(249);
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x6200000, 0x2E00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    MEM32(CAS_EXIT_STATE + 4) = 2;
    return x002_cutscene_end();
}

/* the gates 155/154 (flag 0x201) and 0x15E/0x15F (0x202) */
ORIG(0x0605E110) s32 cas_gate_9a(void)
{
    CAS_GATE(155, 154, 0x201);
}

ORIG(0x0605E190) s32 cas_gate_15e(void)
{
    CAS_GATE(0x15E, 0x15F, 0x202);
}

/* the doors 152, 153 (flags 0x203, 0x204), 143, 211, 213 (0x205-0x207) */
ORIG(0x0605E210) s32 cas_door_152(void)
{
    CAS_DOOR(152, CAS_OPEN_B, 0x203);
}

ORIG(0x0605E26C) s32 cas_door_153(void)
{
    CAS_DOOR(153, CAS_OPEN_B, 0x204);
}

ORIG(0x0605E2C8) s32 cas_door_143(void)
{
    CAS_DOOR(143, CAS_OPEN_A, 0x205);
}

ORIG(0x0605E324) s32 cas_door_211(void)
{
    CAS_DOOR(211, CAS_OPEN_A, 0x206);
}

ORIG(0x0605E380) s32 cas_door_213(void)
{
    CAS_DOOR(213, CAS_OPEN_A, 0x207);
}

/* notes read: 0x9BA-0x9C9 */
ORIG(0x0605E3DC) s32 cas_read_9ba(void) { CAS_READ(0x9BA); }
ORIG(0x0605E408) s32 cas_read_9bb(void) { CAS_READ(0x9BB); }
ORIG(0x0605E434) s32 cas_read_9bc(void) { CAS_READ(0x9BC); }
ORIG(0x0605E460) s32 cas_read_9bd(void) { CAS_READ(0x9BD); }
ORIG(0x0605E48C) s32 cas_read_9be(void) { CAS_READ(0x9BE); }
ORIG(0x0605E4B8) s32 cas_read_9bf(void) { CAS_READ(0x9BF); }
ORIG(0x0605E4E4) s32 cas_read_9c0(void) { CAS_READ(0x9C0); }
ORIG(0x0605E510) s32 cas_read_9c1(void) { CAS_READ(0x9C1); }
ORIG(0x0605E53C) s32 cas_read_9c2(void) { CAS_READ(0x9C2); }
ORIG(0x0605E568) s32 cas_read_9c3(void) { CAS_READ(0x9C3); }
ORIG(0x0605E594) s32 cas_read_9c4(void) { CAS_READ(0x9C4); }
ORIG(0x0605E5C0) s32 cas_read_9c5(void) { CAS_READ(0x9C5); }
ORIG(0x0605E5EC) s32 cas_read_9c6(void) { CAS_READ(0x9C6); }
ORIG(0x0605E618) s32 cas_read_9c7(void) { CAS_READ(0x9C7); }
ORIG(0x0605E644) s32 cas_read_9c8(void) { CAS_READ(0x9C8); }
ORIG(0x0605E670) s32 cas_read_9c9(void) { CAS_READ(0x9C9); }

/* actor 69: 0x9A3 and a question; no: 0x9A7; yes: another line and question (no: 0x9A6, yes: the next line) */
ORIG(0x0605E69C) s32 cas_talk69(void)
{
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    CAS_SAY_ID = 0x9A3;
    x022_actor_turn_toward(69, 7);
    x022_wait(10);
    x022_say(-1, CAS_PF);
    if (cas_ask_yes_no(7, -1))
        CAS_SAY_ID = 0x9A3 + 4;
    else {
        x022_say(-1, CAS_PF);
        if (cas_ask_yes_no(7, -1))
            CAS_SAY_ID = 0x9A3 + 3;
    }
    x022_say(69, CAS_PF);
    return x002_cutscene_end();
}

/* actor 72: 0x9AA (flag 0xCE9) once force nibble 24 has its low bits, else 0x9AB (flag 0xCEA) */
ORIG(0x0605E748) s32 cas_talk72(void)
{
    s32 flag;

    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_turn_toward(72, 7);
    x022_wait(10);
    if (x002_force_nibble_get(24) & 7) {
        CAS_SAY_ID = 0x9AA;
        flag = 0xCE9;
    } else {
        CAS_SAY_ID = 0x9AB;
        flag = 0xCEA;
    }
    x002_flag_set(flag);
    x022_say(72, CAS_PF);
    return x002_cutscene_end();
}
