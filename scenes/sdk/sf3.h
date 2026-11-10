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

/* the disc: S3 by default; -DSF3_PD for the Premium Disc (tools/editor/original.py), whose modules are S3's with the
 * same export slots (their code alike; 10 Nov 2026) and whose 1ST puts the functions and variables the SDK names
 * directly 0x2C / 0x30 lower (found by their code and by the modules' literals); -DSF3_S2 for Scenario 2: its modules
 * load elsewhere (X003, X005, X007) and its X022 has 92 export slots, S3's renumbered (the port's address table,
 * tools/port/xlate.py, read the other way: each slot the SDK calls is S2's with the same code); S3's actor tints (X022
 * 46-48), camera rig and object moves (61-69) and X002 73 have no S2 counterpart: a script that needs one fails to
 * link on the symbols below, and the editor says so */
#if defined(SF3_S2)
#define A_MSG              0x06023984
#define A_FADE_LAYERS      0x06023970
#define A_FADE_FRAMES      0x06023974
#define A_CAM_AT           0x06023950
#define A_CAM_EYE          0x06023960
#define A_CAM_VIEW         0x0603C280
#define A_FADE_WAIT        0x060140E8
#define A_FADE_OUT         0x06014294
#define A_FADE_IN          0x060142B8
#define A_SOUND            0x060128D8
#define A_FILE_LOAD        0x060124F0
#define X003_BASE          0x06036000
#define X005_BASE          0x0603C100
#define X007_BASE          0x06054800
extern char sf3_not_on_S2_actor_tints[], sf3_not_on_S2_camera_rig[], sf3_not_on_S2_depot[];
#define X022_SLOT(s)       ((s) <= 25 ? (s) : (s) >= 28 && (s) <= 37 ? (s) - 2 : (s) >= 39 && (s) <= 45 ? (s) - 3 : \
                            (s) >= 49 && (s) <= 60 ? (s) - 6 : (s) >= 70 && (s) <= 106 ? (s) - 15 : -1)
#define X022(slot)         (X022_SLOT(slot) >= 0 ? STUB(0x06070000, X022_SLOT(slot)) : (slot) >= 46 && (slot) <= 48 \
                            ? (u32)sf3_not_on_S2_actor_tints : (u32)sf3_not_on_S2_camera_rig)
#define X002(slot)         ((slot) == 73 ? (u32)sf3_not_on_S2_depot : STUB(0x0602A000, slot))
#elif defined(SF3_PD)
#define A_MSG              0x06023AD4
#define A_FADE_LAYERS      0x06023AC0
#define A_FADE_FRAMES      0x06023AC4
#define A_CAM_AT           0x06023AA0
#define A_CAM_EYE          0x06023AB0
#define A_FADE_WAIT        0x06014064
#define A_FADE_OUT         0x06014210
#define A_FADE_IN          0x06014234
#endif
#if !defined(SF3_S2)
#define A_CAM_VIEW         0x0603CA80
#define A_SOUND            0x060128E8
#define A_FILE_LOAD        0x060124F4
#define X003_BASE          0x06036800
#define X005_BASE          0x0603C900
#define X007_BASE          0x06054500
#endif
#if !defined(SF3_S2) && !defined(SF3_PD)
#define A_MSG              0x06023B04
#define A_FADE_LAYERS      0x06023AF0
#define A_FADE_FRAMES      0x06023AF4
#define A_CAM_AT           0x06023AD0
#define A_CAM_EYE          0x06023AE0
#define A_FADE_WAIT        0x06014090
#define A_FADE_OUT         0x0601423C
#define A_FADE_IN          0x06014260
#endif

#define STUB(base, slot)   ((base) + 12 * (slot))
#ifndef X002
#define X002(slot)         STUB(0x0602A000, slot)
#endif
#define X003(slot)         STUB(X003_BASE, slot)
#define X005(slot)         STUB(X005_BASE, slot)
#ifndef X022
#define X022(slot)         STUB(0x06070000, slot)
#endif
#define CALL0(a)           ((void (*)(void))(a))()
#define CALL1(a, x)        ((void (*)(s32))(a))(x)
#define CALL2(a, x, y)     ((void (*)(s32, s32))(a))(x, y)
#define CALLR1(a, x)       ((s32 (*)(s32))(a))(x)
#define CALLR2(a, x, y)    ((s32 (*)(s32, s32))(a))(x, y)

/* ---- game state --------------------------------------------------------------------------- */
#define GAME_STATE         (*(u8 *volatile *)0x0602A054)
#define LEADER             (GAME_STATE[0x100])      /* leader's character id (actor id too) */
#define GOLD               (*(volatile s32 *)(GAME_STATE + 0x0C))
#define MSG                (*(volatile u32 *)A_MSG)   /* current message id; say() advances it */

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
/* a face that isn't the speaker's own, e.g. a character who isn't on the map: the window by actor
 * `who`, the portrait `face` (S3: character c is face c + 60 x promotion tier; SF3Sync's characters
 * 61-126 EXT_FACE(c, tier)) */
#define EXT_FACE(chr, tier) (300 + 66 * (tier) + (chr) - 61)
static inline void say_face_keep(int who, int face) { ((void (*)(s32, u32, s32))X022(25))(who, PORTRAIT, face); }
static inline void say_face(int who, int face)      { ((void (*)(s32, u32, s32))X022(24))(who, PORTRAIT, face); }
static inline void say_face_lines(int who, int face, u32 first, int n)
{
    MSG = first;
    while (n-- > 1) say_face_keep(who, face);
    say_face(who, face);
}
/* a character's dialogue face as the game picks it (X002 slot 67: c + 60 x its promotion tier now); an
 * extension character's first-tier face. For characters who talk without standing on the map */
static inline int char_face(int c) { return c <= 59 ? CALLR1(X002(67), c) : EXT_FACE(c, 0); }
/* yes/no window by the leader; `who` nods or shakes its head. 1 = yes */
static inline int ask_yes_no(int who) { return CALLR2(X022(93), who, 0) == 0; }
/* a message's values (X003 22/23): the next message's {unit} (type 1), {item} 2, {class} 3, {spell} 4, {number} 5,
 * {place} 6, special 7, friendship 8 codes take them by type (codes 0x12-0x19) */
static inline void msg_args_clear(void)          { CALL0(X003(22)); }
static inline void msg_arg_set(int value, int type) { CALL2(X003(23), value, type); }
/* a message in a window of its own, no portrait (X003 14): flags bit 0 = wait until it is typed out; bit 7 =
 * (x, y) is its top-left, else its centre. It stays open until windows_close_all (X003 39) */
static inline void msg_window(u32 msg, int x, int y, int flags) { ((void (*)(s32, s32, s32, s32))X003(14))(msg, x, y, flags); }
static inline void windows_close_all(void)       { CALL0(X003(39)); }
/* portraits without a message: by face (X022 101 / 102), by actor (X022 20 / 21), all of them (X022 104) */
static inline void portrait_open_face(int face, int x, int y, int r7, u32 pflags)
{ ((void (*)(s32, s32, s32, s32, u32))X022(101))(face, x, y, r7, pflags); }
static inline void portrait_close_face(int face)  { CALL1(X022(102), face); }
static inline void face_load(int face)            { CALL1(X022(100), face); }   /* synchronous, into 0x060B9000 */
static inline void portrait_open(int a, int x, int y, u32 pflags) { ((void (*)(s32, s32, s32, u32))X022(20))(a, x, y, pflags); }
static inline void portrait_close(int a)          { CALL1(X022(21), a); }
static inline void portraits_close_all(void)      { CALL0(X022(104)); }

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
/* the same in two halves, so several actors can walk at once */
static inline void actor_walk_start(int a, fixed x, fixed z) { ((void (*)(s32, s32, s32))X022(33))(a, x, z); }
static inline void actor_wait_move(int a)                    { CALL1(X022(34), a); }   /* <= 300 frames */
/* the actor's object: +8 angle (u16), +12 x, +16 y (height), +20 z (16.16) */
static inline u8  *actor_get(int a)                    { return ((u8 *(*)(s32))X022(28))(a); }
/* teleport (0x10000000, 0x10000000 parks the actor off the map) */
static inline void actor_set_pos(int a, fixed x, fixed z) { ((void (*)(s32, s32, s32))X022(35))(a, x, z); }
/* walking speed and acceleration: (0x20000, 0x10000) usual, (0x40000, 0x20000) fast */
static inline void actor_set_speed(int a, fixed sp, fixed acc) { ((void (*)(s32, s32, s32))X022(29))(a, sp, acc); }
static inline void actor_turn_to(int a, int angle)     { CALL2(X022(44), a, angle & 0xFFFF); }   /* blocks */
static inline void actors_face_each_other(int a, int b) { CALL2(X022(43), a, b); }           /* blocks */
static inline void actor_hop(int a, int h)             { CALL2(X022(39), a, h); }            /* h 1-3 */
static inline void actor_boing(int a, int n)           { CALL2(X022(40), a, n); }            /* async: squash and stretch */
static inline void actor_wait_script(int a)            { CALL1(X022(32), a); }               /* <= 300 frames */
/* run an object script on the actor (async; X005's VM: u32 words, docs/SCENE_API.md "X005 object script VM").
 * The script must stay in memory while it runs (static data); it replaces the actor's own idle script */
static inline void actor_run_script(int a, const u32 *script) { ((void (*)(s32, const u32 *))X022(30))(a, script); }
static inline void actor_vanish(int a)                 { CALL1(X022(45), a); }               /* a poof, then off the map */

/* ---- screen ---------------------------------------------------------------------------------- */
/* fade the scene in / out with the game's current settings and wait; a scene-start event (on_enter)
 * runs before the engine fades the scene in, so it fades in itself before anything is shown */
#define FADE_LAYERS (*(volatile s32 *)A_FADE_LAYERS)
#define FADE_FRAMES (*(volatile s32 *)A_FADE_FRAMES)
static inline void fade_in(void)  { CALL2(A_FADE_IN, FADE_LAYERS, FADE_FRAMES); CALL0(A_FADE_WAIT); }
static inline void fade_out(void) { CALL2(A_FADE_OUT, FADE_LAYERS, FADE_FRAMES); CALL0(A_FADE_WAIT); }
static inline void screen_flash(int speed) { CALL1(X022(73), speed); }
static inline void flash_wait(void)        { CALL0(X022(74)); }
/* the screen's colour: an offset added to every colour, -255..255 a channel ((0, 0, 0) as it is, (255, 255, 255)
 * white, (-64, -64, -64) darker). The fade-ins (fade_in, the engine's own) go to the base colour (X022 72), which
 * every cutscene_begin sets back to (0, 0, 0); screen_tint sets the base too, so a fade out and in comes back to the
 * tint. It fades over `frames` (0: the game's fade length, FADE_FRAMES) with X022 70 and waits */
static inline void screen_tint_base(int r, int g, int b) { ((void (*)(s32, s32, s32))X022(72))(r, g, b); }
static inline void screen_tint(int r, int g, int b, int frames)
{
    screen_tint_base(r, g, b);
    ((void (*)(u32, s32, s32, s32, s32))X022(70))(FADE_LAYERS, frames ? frames : FADE_FRAMES, r, g, b);
    CALL0(A_FADE_WAIT);
}
/* sprite tints (X022 46-48): an actor's sprite drawn with four corner colours (RGB555, bits 0-4 red, 5-9 green,
 * 10-14 blue; 16 a channel = as it is: 0x4210 normal, 0x2108 darker, 0 black). tint_begin sets up the table (32
 * actors at most), actor_tint(a, 0, ...) adds an actor (as it is), actor_tint(a, 1, c0, c1, c2, c3) sets its
 * colours, tint_end takes every tint off and frees the table */
static inline void tint_begin(void) { CALL0(X022(46)); }
static inline void tint_end(void)   { CALL0(X022(48)); }
static inline void actor_tint(int a, int on, u32 c0, u32 c1, u32 c2, u32 c3)
{ ((void (*)(s32, s32, u32, u32, u32, u32))X022(47))(a, on, c0, c1, c2, c3); }
#define TINTED ((volatile s16 *)0x06077540)        /* the tinted actors (32, -1 = free) once tint_begin ran */

/* ---- camera ---------------------------------------------------------------------------------- */
static inline void camera_follow(int a, int smooth) { CALL2(X022(49), a, smooth); }   /* smooth 0 snaps */
/* move the camera to (x, y, z); -1 keeps a coordinate; glide 0 snaps, 1 moves (then camera_wait) */
static inline void camera_move(fixed x, fixed y, fixed z, int glide) { ((void (*)(s32, s32, s32, s32))X022(53))(x, y, z, glide); }
static inline void camera_wait(void) { CALL0(X022(54)); }
/* turn the view by (pitch, yaw) degrees (16.16) over `frames` (then camera_wait_rotate) */
static inline void camera_rotate(fixed dp, fixed dy, int frames, int mode) { ((void (*)(s32, s32, s32, s32))X022(56))(dp, dy, frames, mode); }
static inline void camera_wait_rotate(void) { CALL0(X022(57)); }
/* turn the view to an absolute yaw (degrees 16.16: 0 looks north, up the map; 90 east) the shortest way */
static inline void camera_yaw_to(fixed deg, int frames) { CALL2(X022(58), deg, frames); }
static inline u8  *camera_obj(void) { return ((u8 *(*)(void))X022(55))(); }          /* the camera object */
/* move an object to (x, y, z) in `frames` frames (async): with camera_obj() a timed camera pan */
static inline void obj_move_frames(u8 *o, fixed x, fixed y, fixed z, int frames)
{ ((void (*)(u8 *, s32, s32, s32, s32))X022(69))(o, x, y, z, frames); }
static inline void camera_set_speed(fixed sp, fixed acc) { CALL2(X022(51), sp, acc); }
static inline void camera_reset_speed(void) { CALL0(X022(52)); }
/* random jitter of `amp` world units every frame until camera_shake(0, n) */
static inline void camera_shake(fixed amp, int n) { CALL2(X005(36), amp, n); }
/* the camera's view block (X005 data slot 32): +0 s16 pitch (0xEC00 = -28 deg, looking down), +2 s16 yaw,
 * +4 fixed distance (negative: -512.0 by default, 16 cells behind the target) */
#define CAM_VIEW (*(u8 *volatile *)A_CAM_VIEW)
/* the camera rig (X022 61-63): each frame the view is aimed from an eye object at a target object (pitch, yaw and
 * distance from the two), both moved freely; init = 1 places them at the camera's eye and target now */
static inline void camrig_start(void) { CALL0(X022(61)); }
static inline void camrig_bind(u8 *eye, u8 *target, int init) { ((void (*)(u8 *, u8 *, s32))X022(62))(eye, target, init); }
static inline void camrig_stop(void)  { CALL0(X022(63)); }
/* objects (X005 slots 2 / 12): code = kind << 12 | sprite; sprite 0xC7 makes an invisible marker (kind 4) */
static inline u8 *obj_create(int code, fixed x, fixed y, fixed z) { return ((u8 *(*)(s32, s32, s32, s32))X005(2))(code, x, y, z); }
static inline void obj_free(u8 *o) { ((void (*)(u8 *))X005(12))(o); }
static inline void obj_set_pos3(u8 *o, fixed x, fixed y, fixed z) { ((void (*)(u8 *, s32, s32, s32))X022(68))(o, x, y, z); }
static inline void obj_wait_move(u8 *o) { ((void (*)(u8 *))X022(67))(o); }       /* <= 900 frames */

/* ---- scene change ---------------------------------------------------------------------------- */
/* go to scene `scene` (this bank's scene table) at entry `entry` when the event returns: the field
 * loop takes the request (exit 999 = the scene and entry set in the game state, X002 slot 2) */
static inline void goto_scene(int scene, int entry)
{
    *(volatile u16 *)(GAME_STATE + 0x10) = scene;
    *(volatile u16 *)(GAME_STATE + 0x12) = entry;
    *(volatile u32 *)(*(u8 *volatile *)0x0602A06C + 4) = 999;
}

/* ---- waits, sound --------------------------------------------------------------------------- */
static inline void wait_frames(int n)  { CALL1(X022(0), n); }
static inline void sound(int id)       { CALL1(A_SOUND, id); }   /* <= 0xFF music, 0x100+ jingles, 0x200+ effects */

/* ---- force and items ------------------------------------------------------------------------ */
/* "{name} the {class} joins the force!" with the jingle; the character joins the active force */
static inline void join_force(int chr) { CALL2(X022(11), chr, 0); }
/* give an item to the force with "{leader} receives the {item}"; returns the receiver or -1 */
static inline int give_item(int item)  { return CALLR2(X022(13), item, 0); }
/* an item into a character's bag (X022 14) with message `msg` (0: "{chr} finds the {item}"; -1 none; else a message
 * of the scene's, shown with {unit} = chr and {item} set, codes 0x12 and 0x14) and the jingle; -1 if the bag is full */
static inline int give_item_to(int item, s32 msg, int chr) { return ((s32 (*)(s32, s32, s32))X022(14))(item, msg, chr); }
static inline void depot_add(int item)  { CALL1(X002(73), item); }        /* one more in the force's storage */
/* take bag slot `slot` (0-3) away: the bag closes up, the stats are recomputed (X002 46) */
static inline void remove_item(int chr, int slot) { CALL2(X002(46), chr, slot); }
/* HP and MP back to full and statuses cleared for the force (-1) or one entry of its list; the fallen stay down (X002 65) */
static inline int  force_heal(int index) { return CALLR1(X002(65), index); }
/* the room's own music again (X002 3: the scene table's song) */
static inline void play_scene_music(void) { CALL0(X002(3)); }
/* a character's force value (X002 21 with 4 x id; the cart keeps 60-126): bits 0-2 the force (1 Synbios's,
 * 2 Medion's, 3 Julian's, 4 a fourth group; 0 none), bit 3 the reserve */
static inline int force_of(int chr) { return CALLR1(X002(21), 4 * chr); }
/* in the force being played (GAME_STATE +0x102), the reserve included */
static inline int in_force(int chr) { int f = force_of(chr) & 7; return f && f == (GAME_STATE[0x102] & 7); }
/* byte variables: the eight flags from `id` (a multiple of 8) as a number 0-255 (X002 16 / 17) */
static inline int  flagbyte_get(int id)        { return CALLR1(X002(16), id) & 0xFF; }
static inline void flagbyte_set(int id, int v) { CALL2(X002(17), id, v & 0xFF); }

/* ---- unit records ---------------------------------------------------------------------------- */
/* record of a character (0-59, SF3X 60-126) or a battle monster (0x80-0xBB, kept until the next
 * battle): +0x13 level, +0x78 class / monster id, +0x82 HP, +0x95 EXP (docs/ENGINE_NOTES.md) */
static inline u8 *unit(int id) { return ((u8 *(*)(s32))X002(11))(id); }
static inline int unit_hp(int id) { u8 *r = unit(id); return r ? (s16)(r[0x82] << 8 | r[0x83]) : 0; }
/* battles: a unit's AI mode, the low nibble of record +0x74 (X012 slot 37 writes the same, but X012 isn't loaded during
 * a battle cutscene): 0-3 follow that order of its placement slot (docs/BATTLE_TABLES.md "AI orders"), 15 attack freely */
static inline void unit_ai_mode(int id, int mode) { u8 *r = unit(id); if (r) r[0x77] = (r[0x77] & 0xF0) | (mode & 15); }
static inline int  unit_ai_mode_get(int id)       { u8 *r = unit(id); return r ? r[0x77] & 15 : 15; }
/* battles: the appear effect S3's reinforcements get once placed (X007 export 16: the unit's map object grows in) */
static inline void unit_appear(int id) { CALL2(STUB(X007_BASE, 16), id, 0); }
/* monsters of a kind still standing after the last battle (e.g. "one Mega Loader left alive") */
static inline int monsters_alive(int monster)
{
    int n = 0, id;
    for (id = 0x80; id <= 0xBB; id++) { u8 *r = unit(id); if (r && r[0x78] == monster && unit_hp(id) > 0) n++; }
    return n;
}

/* ---- levels and classes, silently (X033, loaded over 0x06078000: field scenes only) ------------ */
static inline void x033_load(void) { ((s32 (*)(s32, void *))A_FILE_LOAD)(0x1DF, (void *)0x06078000); }
static inline void level_to(int chr, int level) { x033_load(); CALL2(0x06078000 + 12 * 2, chr, level); }
/* set class: level and EXP back to 0, promotion bonuses, spells, HP/MP refilled (as S3's own
 * promotions in X1BTLAHL); SF3X keeps the displayed class in step. The class needs a stats row for
 * the character (else an S3 character gets none, an extension character its base's row of the same
 * tier), and the name shown is the character's name for that tier (docs/CLASSES.md) */
static inline void set_class(int chr, int cls) { x033_load(); CALL2(0x06078000 + 12 * 1, chr, cls); }

/* ---- shops (X023, file 0x1D8, loaded over 0x06078000: field scenes only) ---------------------------------
 * keeper: the shopkeeper's actor (its portrait opens at the top left); id: the shop's list (weapons 1-20, items
 * 101-120: list id % 100, + 20 above 99); greet: the first of the shop's 45 lines (weapons and items each have
 * their own), common: the 9 labels before them (S3's banks: X5BEERIN 0x9B8 labels, 0x9C1 weapons, 0x9EE items) */
static inline void x023_load(void) { ((s32 (*)(s32, void *))A_FILE_LOAD)(0x1D8, (void *)0x06078000); }
static inline void weapon_shop(int keeper, int id, int greet, int common)
{ ((void (*)(s32, s32, s32, s32))(0x06078000 + 12 * 1))(keeper, id, greet, common); }
static inline void item_shop(int keeper, int id, int greet, int common)
{ ((void (*)(s32, s32, s32, s32))(0x06078000 + 12 * 2))(keeper, id, greet, common); }
#define X023_SHOP_LISTS (*(volatile u32 *)0x0607AF70)    /* X023's pointer to its 41 shop lists (u32 items, 0-ended) */
/* the blacksmith (X027, file 0x1DC, over 0x06078000): mithril and other rare materials made into equipment, or
 * tempering; base = the first of its 48 messages (12 labels, then its lines; S3's X5BEERIN: 0x983) */
static inline void x027_load(void) { ((s32 (*)(s32, void *))A_FILE_LOAD)(0x1DC, (void *)0x06078000); }
static inline void blacksmith(int base) { CALL1(0x06078000 + 12 * 0, base); }
/* EXP with the level-ups it earns, without screens (the record's +0x95, X033 export 3) */
static inline void give_exp(int chr, int n)
{
    u8 *r = unit(chr);
    if (!r) return;
    x033_load();
    while (n > 0) {
        int add = n > 100 ? 100 : n;
        r[0x95] += add; n -= add;
        CALL1(0x06078000 + 12 * 3, chr);
    }
}

/* ---- force context (SF3X scene API, cart build 27+; docs/FORCE_CONTEXT.md) -------------------- */
#define SF3X_API(k) (0x024312C0 + 12 * (k))
/* save who is played, every character's force and the store bindings (4 deep); -1 if full */
static inline int  ctx_push(void)                  { return ((s32 (*)(void))SF3X_API(0))(); }
static inline void ctx_pop(void)                   { CALL0(SF3X_API(1)); }
/* play as force value `force` (1 Synbios's, 2 Medion's, 3 Julian's, 4-15 others) led by `leader` */
static inline void ctx_set(int force, int leader)  { CALL2(SF3X_API(2), force, leader); }
/* put a character in a force (0 = none); keeps the bench bit */
static inline void ctx_join(int chr, int force)    { CALL2(SF3X_API(3), chr, force); }
/* a force's gold and item storage come from store n (0-19); -1 = its own (store = force value) */
static inline void store_bind(int force, int n)    { CALL2(SF3X_API(4), force, n); }
/* from now on all forces share one store holding everything (S3's united army) */
static inline void store_merge(void)               { CALL0(SF3X_API(5)); }
static inline int  sf3x_version(void)              { return ((s32 (*)(void))SF3X_API(7))(); }
/* an extension character (61-126) gets its record from the roster (characters_ext.json) at `level`
 * (below 1: 1): 0 = created, -1 = not defined (cart build 42) */
static inline int  create_char(int chr, int level)  { return ((s32 (*)(s32, s32))SF3X_API(8))(chr, level); }
/* a Gaiden's end: the save menu writes a COMPLETE record of this bank (cart build 78); Continue on it starts
 * the bank's next story (scenes/banks "complete") with this force carried. 0 = saved */
static inline int  complete_save(void)             { return ((s32 (*)(void))SF3X_API(10))(); }
/* a character joins with "{name} the {class} joins the force!" and the jingle; an extension
 * character whose record is still empty is created first, at `level` */
static inline void recruit(int chr, int level)
{
    u8 *r = unit(chr);
    if (chr > 60 && r && !r[0]) create_char(chr, level);
    join_force(chr);
}

#endif
