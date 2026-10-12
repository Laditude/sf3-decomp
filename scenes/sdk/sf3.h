/* SF3Sync scene SDK: the engine calls a scene makes (Shining Force III Scenario 3, GS-9203 V1.001).
 * Names and behaviour: docs/SCENE_API.md. Every call goes through the module's export stub
 * (module base + 12 * slot), as the game's own scenes do. Field scenes run with X022 at 0x06070000;
 * in battle, X022 calls are valid only between cutscene_begin() and cutscene_end().
 * Compiled with sh-gcc (-m2 -mb); tools/scenes/build_scenes.py builds and links scenes. */
#ifndef SF3_SCENE_H
#define SF3_SCENE_H

typedef unsigned char u8;   typedef signed char s8;
typedef unsigned short u16; typedef short s16;
typedef unsigned int u32;   typedef int s32;
typedef int fixed;                                  /* 16.16 */

#define STUB(base, slot)   ((base) + 12 * (slot))
#define X002(slot)         STUB(0x0602A000, slot)
#define X003(slot)         STUB(0x06036800, slot)
#define X005(slot)         STUB(0x0603C900, slot)
#define X022(slot)         STUB(0x06070000, slot)
#define CALL0(a)           ((void (*)(void))(a))()
#define CALL1(a, x)        ((void (*)(s32))(a))(x)
#define CALL2(a, x, y)     ((void (*)(s32, s32))(a))(x, y)
#define CALLR1(a, x)       ((s32 (*)(s32))(a))(x)
#define CALLR2(a, x, y)    ((s32 (*)(s32, s32))(a))(x, y)

/* ---- game state --------------------------------------------------------------------------- */
#define GAME_STATE         (*(u8 *volatile *)0x0602A054)
#define LEADER             (GAME_STATE[0x100])      /* leader's character id (actor id too) */
#define GOLD               (*(volatile s32 *)(GAME_STATE + 0x0C))
#define MSG                (*(volatile u32 *)0x06023B04)   /* current message id; say() advances it */

/* ---- flags ------------------------------------------------------------------------------- */
static inline int  flag_test(int id)  { return CALLR1(X002(12), id); }
static inline void flag_set(int id)   { CALL1(X002(13), id); }
static inline void flag_clear(int id) { CALL1(X002(14), id); }

/* ---- cutscene bracket: every event that talks or moves actors runs inside one --------------- */
static inline void cutscene_begin(void) { CALL0(X002(68)); }
static inline void cutscene_end(void)   { CALL0(X002(69)); }

/* ---- dialogue: set MSG to the first message, then one say per message ----------------------- */
#define PORTRAIT 0x80                               /* the flags the game's scenes pass */
#define NOBODY   (-1)                               /* no speaker: window centred, no portrait */
static inline void say_keep(int who) { CALL2(X022(18), who, PORTRAIT); }   /* portrait stays up */
static inline void say(int who)      { CALL2(X022(19), who, PORTRAIT); }   /* closes the portrait */
/* say messages first .. first + n - 1 as `who`, keeping the portrait up until the last */
static inline void say_lines(int who, u32 first, int n)
{
    MSG = first;
    while (n-- > 1) say_keep(who);
    say(who);
}
/* yes/no window by the leader; `who` nods or shakes its head. 1 = yes */
static inline int ask_yes_no(int who) { return CALLR2(X022(93), who, 0) == 0; }

/* ---- actors (0-59 characters, 61+ the scene's own) ----------------------------------------- */
#define ANIM_IDLE 1
#define ANIM_WALK 2
#define ANIM_NOD  3
#define ANIM_SHAKE 4
static inline void actor_turn_toward(int a, int other) { CALL2(X022(42), a, other); }   /* blocks */
static inline void actor_set_anim(int a, int anim)     { CALL2(X022(36), a, anim); }
static inline void actor_wait_anim(int a)              { CALL1(X022(37), a); }
static inline void actor_emote(int a, int icon)        { CALL2(X022(95), a, icon); }
static inline void actor_walk_to(int a, fixed x, fixed z)
{
    ((void (*)(s32, s32, s32))X022(33))(a, x, z);
    CALL1(X022(34), a);                             /* wait until it arrives */
}

/* ---- screen ---------------------------------------------------------------------------------- */
/* fade the scene in / out with the game's current settings and wait; a scene-start event (on_enter)
 * runs before the engine fades the scene in, so it fades in itself before anything is shown */
#define FADE_LAYERS (*(volatile s32 *)0x06023AF0)
#define FADE_FRAMES (*(volatile s32 *)0x06023AF4)
static inline void fade_in(void)  { CALL2(0x06014260, FADE_LAYERS, FADE_FRAMES); CALL0(0x06014090); }
static inline void fade_out(void) { CALL2(0x0601423C, FADE_LAYERS, FADE_FRAMES); CALL0(0x06014090); }

/* ---- waits, sound --------------------------------------------------------------------------- */
static inline void wait_frames(int n)  { CALL1(X022(0), n); }
static inline void sound(int id)       { CALL1(0x060128E8, id); }   /* <= 0xFF music, 0x100+ jingles, 0x200+ effects */

/* ---- force and items ------------------------------------------------------------------------ */
/* "{name} the {class} joins the force!" with the jingle; the character joins the active force */
static inline void join_force(int chr) { CALL2(X022(11), chr, 0); }
/* give an item to the force with "{leader} receives the {item}"; returns the receiver or -1 */
static inline int give_item(int item)  { return CALLR2(X022(13), item, 0); }

#endif
