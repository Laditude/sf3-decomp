/* X001 (S3 V1.001, base 0x060F6000, file 0x1C4, 1,768 bytes): the boot module. 1ST runs its one export (slot 0,
 * 0x060F605C) at boot; it calls X002's main loop, which never returns in play, so the rest is debug only: with the
 * debug byte set, the button held when X002 export 0 comes back picks a test start. After the slot: the strings
 * " BLOCKS", "X : Face", "Y : Switch" and a line of spaces; the code is 0x060F605C-0x060F66B0, then the sprite
 * viewer's two scripts. Boot-only: SF3X reuses the block (ENGINE_NOTES "Memory"). 2 functions, all in C. */
#include "sf3.h"

/* 1ST */
#define s1st_09D0C          CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define s1st_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))       /* the frame callbacks (0x06024340, 20) cleared */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), void, (s32, u32))    /* a file queued (id, address) */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), void, (s32, u32))    /* a file loaded and waited for (id, address) */
#define s1st_random         CALLF(FN1ST(0x060137BC), s32, (s32))          /* 0 .. n-1 */
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (s32, s32))
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_debug_number   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_146F4          CALLF(FN1ST(0x060146F4), void, (void))

/* X002 (0x0602A000) */
#define x002_main           CALLF(0x0602A000, void, (s32))         /* export 0: the main loop (1 at boot, 0 a new game) */
#define x002_flag_byte_set  CALLF(0x0602A0CC, s32, (u32, u32))     /* export 17: (byte, value) */
#define x002_force_join     CALLF(0x0602A114, s32, (u32))          /* export 23 */
#define x002_friend_add     CALLF(0x0602A15C, void, (s32, s32, s32))   /* export 29: points of a pair changed by n */
#define x002_export80       CALLF(0x0602A3C0, void, (s32, s32))    /* stored ally slot k = monster */

/* X003 (text and windows, 0x06036800) */
#define x003_export0        CALLF(0x06036800, s32, (s32))
#define x003_graphics_load  CALLF(0x0603680C, void, (void))        /* export 1: the text graphics from 0x002E0000 */

/* X005 (objects, 0x0603C900) */
#define x005_export0        CALLF(0x0603C900, s32, (void))
#define x005_sheet_loaded   CALLF(0x0603C90C, s32, (s32))          /* export 1: a sheet of this code already there */
#define x005_obj_create     CALLF(0x0603C918, u8 *, (s32, s32, s32, s32))   /* export 2: (code, x, y, z) */
#define x005_obj_set_script CALLF(0x0603C93C, s32, (u8 *, u32))    /* export 5 */
#define x005_obj_set_anim   CALLF(0x0603C948, s32, (u8 *, s32))    /* export 6 */
#define x005_sheet_register CALLF(0x0603C96C, s32, (u32))          /* export 9: a sprite sheet's directory */
#define x005_export13       CALLF(0x0603C99C, s32, (u8 *))
#define x005_export31       CALLF(0x0603CA74, s32, (void))
#define x005_export33       CALLF(0x0603CA8C, s32, (void))

/* X006 (the map, 0x06043D00) */
#define x006_export0        CALLF(0x06043D00, s32, (void))
#define x006_export2        CALLF(0x06043D18, s32, (void))

/* modules the tests start */
#define x022_entry          CALLF(0x060704F8, void, (void))        /* X022 (file 0x1D7) at 0x06070000 */
#define x026_party_screen   CALLF(0x06078000, void, (void))        /* X026 (0x1DB) export 0 */
#define x033_earlier_force  CALLF(0x06078048, void, (void))        /* X033 export 6: scenarios 1 and 2's members */
#define x046_combat_test    CALLF(0x06040000, void, (void))        /* X046 (0x1E4) export 0 */

#define GS                  ((u8 *)MEM32(0x0602A054))
#define PAD_HOLD            MEM16(0x060214AC)       /* the pad: held */
#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame */
#define PAD_EDGE            MEM16(0x060214B0)       /* the pad: newly pressed */
#define S_BLOCKS            0x060F600C              /* " BLOCKS" */
#define S_X_FACE            0x060F6014              /* "X : Face" */
#define S_Y_SWITCH          0x060F6020              /* "Y : Switch" */
#define S_BLANK             0x060F602C              /* a line of spaces */
#define SCRIPT_A            0x060F66B0              /* the sprite viewer's two scripts */
#define SCRIPT_B            0x060F66CC

ORIG(0x060F64B4) __attribute__((optimize("no-isolate-erroneous-paths-dereference", "no-delete-null-pointer-checks")))
void x001_sprite_view(void);

/* export 0: boot. Each pass: 1ST 0x06009D0C(3, 0) and X002's main loop (1), then the debug byte and 0x06023AC2 set
 * and the button held picks: R (0x80) X039 to 0x060C0100 (0x060FFCC1 = 0x90); Z (0x10) the battle's base modules
 * (X002, X003, X007, X011) loaded; C (0x200) X007 and the sprite viewer; X (0x40) a menu, X for X022's entry, Y for
 * X026's party screen; Start (0x800) three debug numbers and " BLOCKS", then as A; A (0x400) a debug new game (X033
 * export 6, characters 32, 40, 31 join with friendships, stored monsters 54, 109, 45, 59, dragons 0x87-0x8B, scene
 * 0xA6 entry 1, 0x060214D0 set) and X002's main loop (0). Then B (0x100) held, or the Saturn's setting +16 low
 * nibble 1: X046's combat-scene test with its modules. Never returns.
 * The call 0x06009D0C(3, 0) hides the debug text layer: SGL's 0x060FFDB8 is the priority registers' image, byte 3 NBG2's
 * (PRINB bits 0-2), and NBG2 shows the page at VDP2 VRAM 0x58000 where the load display and the timings print
 * (s1st_text_cell). The start-up sets it to 2, 1ST's s1st_display_init to 5, this call 0. With the Tweak Retail debug mode
 * (OPT DEBUG_PAD1) 1ST's s1st_main turns the load display on, so the numbers show on "Now Loading" until this call, at
 * power-on and after every soft reset (s1st_main runs X001 again). R7 had the pad code's (3, 6) with the switch (sheet
 * DBG1 "A)": on screen from the start); the owner then, chat 16 Dec: "only show the debug numbers during the 'Now
 * Loading' screen at the start, as confirmation debug mode is enabled", so the original call again.
 * Measured (hf1, ENGINE_NOTES "The load and timing numbers on screen from the start"): they go about a second before the
 * picture. The pause's L / R (5 / 0) show / hide them */
ORIG(0x060F605C) void x001_boot(void)
{
    s32 p;

    s1st_146F4();
    for (;;) {
        s1st_09D0C(3, 0);
        x002_main(1);
        MEM8(0x06023AC2) = 1;
        MEM8(0x06023A1E) = 1;
        p = PAD_HOLD;
        if (p == 0x80) {
            MEM8(0x060FFCC1) = 0x90;
            s1st_load_file(0x1E1, 0x060C0100);
        } else if (p == 0x10) {
            s1st_callbacks_reset();
            s1st_load_file(0x2CB, 0x002E0000);
            x003_graphics_load();
            x003_export0(0);
            s1st_queue_load(0x1C5, 0x0602A000);
            s1st_queue_load(0x1C6, 0x06036800);
            s1st_queue_load(0x1CA, 0x06054500);
            s1st_queue_load(0x1CD, 0x06068000);
            s1st_load_wait();
            s1st_fade_in(115, 1);
        } else if (p == 0x200) {
            s1st_callbacks_reset();
            s1st_load_file(0x2CA, 0x002E0000);
            x003_graphics_load();
            s1st_load_file(0x1CA, 0x06054500);
            s1st_fade_in(115, 1);
            x001_sprite_view();
        } else if (p == 0x40) {
            s1st_callbacks_reset();
            s1st_load_file(0x2CB, 0x002E0000);
            x003_graphics_load();
            for (;;) {
                s1st_frame_wait(1);
                s1st_debug_print(S_X_FACE, 9, 10);
                s1st_debug_print(S_Y_SWITCH, 9, 11);
                p = PAD_EDGE;
                if (p == 0x40) {
                    s1st_debug_print(S_BLANK, 0, 10);
                    s1st_debug_print(S_BLANK, 0, 11);
                    s1st_queue_load(0x1D7, 0x06070000);
                    s1st_load_wait();
                    s1st_fade_in(115, 1);
                    x022_entry();
                    break;
                }
                if (p == 0x20) {
                    s1st_debug_print(S_BLANK, 0, 10);
                    s1st_debug_print(S_BLANK, 0, 11);
                    s1st_queue_load(0x1DB, 0x06078000);
                    s1st_queue_load(0xE5, 0x002D0000);
                    s1st_load_wait();
                    s1st_fade_in(115, 1);
                    x026_party_screen();
                    break;
                }
            }
        } else if (p == 0x400 || p == 0x800) {
            if (p == 0x800) {
                s1st_debug_number(0xCB, 24, 1);
                s1st_debug_number(0xFF, 24, 2);
                s1st_debug_number(0x17D, 24, 3);
                s1st_debug_print(S_BLOCKS, 20, 1);
            }
            x033_earlier_force();
            x002_force_join(32);
            x002_force_join(40);
            x002_force_join(31);
            x002_friend_add(31, 32, 20);
            x002_friend_add(31, 40, 20);
            x002_friend_add(31, 31, 20);
            x002_friend_add(32, 40, 20);
            x002_friend_add(32, 31, 20);
            x002_friend_add(40, 31, 30);
            x002_flag_byte_set(0x180, 54);
            x002_flag_byte_set(0x188, 109);
            x002_flag_byte_set(0x190, 45);
            x002_flag_byte_set(0x198, 59);
            x002_export80(0, 0x87);
            x002_export80(1, 0x88);
            x002_export80(2, 0x89);
            x002_export80(3, 0x8A);
            x002_export80(4, 0x8B);
            x002_export80(5, 0x87);
            x002_export80(6, 0x88);
            x002_export80(7, 0x89);
            *(s16 *)(GS + 16) = 0xA6;
            *(s16 *)(GS + 18) = 1;
            MEM8(0x060214D0) = 1;
            x002_main(0);
        }
        if (PAD_HOLD == 0x100 || (MEM32(MEM32(0x06004F10) + 16) & 15) == 1) {
            s1st_callbacks_reset();
            s1st_load_file(0x2E3, 0x00200000);
            s1st_queue_load(0x2CB, 0x002E0000);
            s1st_load_wait();
            x003_graphics_load();
            s1st_queue_load(0x1E1, 0x060C0100);
            s1st_queue_load(0x1CD, 0x06068000);
            s1st_queue_load(0x1D0, 0x06088000);
            s1st_queue_load(0x1E4, 0x06040000);
            s1st_queue_load(0x1D1, 0x0609D800);
            s1st_load_wait();
            x046_combat_test();
        }
        s1st_frame_wait(1);
    }
}

/* the sprite viewer (C at boot): the map and object systems reset, the sheets of file 0x499 (at 0x00210000) registered,
 * the first 32 codes below 0x400 that exist made objects in a grid of 8 x 4 (code | 0x1000; a missing one printed),
 * each with animation 1, a random start (0-29) and +93 = 3; a camera object on the first. Y (0x20) sets every one's
 * animation 1, Z (0x10) animation 2. Never returns. With no object made, the camera's place is read from address 0 and
 * the first object's script skipped: GCC must keep that test after the read */
ORIG(0x060F64B4) __attribute__((optimize("no-isolate-erroneous-paths-dereference", "no-delete-null-pointer-checks")))
void x001_sprite_view(void)
{
    u8 *objs[32], *o, *cam;
    s32 k, n;

    x006_export2();
    x006_export0();
    x005_export33();
    x005_export0();
    x003_export0(0);
    s1st_load_file(0x499, 0x00210000);
    x005_sheet_register(0x00210000);
    for (k = 0; k <= 31; k++) objs[k] = 0;
    for (n = 0, k = 0; n <= 0x3FF; n++) {
        if (!x005_sheet_loaded(n)) continue;
        o = x005_obj_create(n | 0x1000, (k % 8 + 4) * 0x400000, 0, (k / 8 * 64 + 0x400) << 16);
        if (o) {
            x005_obj_set_anim(o, 1);
            o[93] = 3;
            *(s16 *)(*(u8 **)(o + 88) + 42) = s1st_random(30);
        } else
            s1st_debug_number(n, 1, 10);
        objs[k] = o;
        if (++k > 31) break;
    }
    o = objs[0];
    cam = x005_obj_create(0, *(s32 *)(o + 12), *(s32 *)(o + 16), *(s32 *)(o + 20));
    *(s32 *)(cam + 52) = 0x80000;
    *(s32 *)(cam + 56) = 0x40000;
    *(u8 **)(cam + 108) = o;
    x005_obj_set_script(cam, SCRIPT_B);
    x005_export13(cam);
    x005_export31();
    if (objs[0]) x005_obj_set_script(objs[0], SCRIPT_A);
    for (;;) {
        s1st_11560();
        if (PAD_PRESS & 0x20)
            for (k = 0; k <= 31; k++)
                if (objs[k]) x005_obj_set_anim(objs[k], 1);
        if (PAD_PRESS & 0x10)
            for (k = 0; k <= 31; k++)
                if (objs[k]) x005_obj_set_anim(objs[k], 2);
        s1st_frame_wait(1);
    }
}
