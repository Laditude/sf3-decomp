/* The retail debug menu's body for the cartridge code block (x03r, 10 Dec 2026; OPT_DEBUG_ROOM, catalog retail-debug-mode, a Tweak).
 * Until then it was X003's own x003_debug_menu (352 bytes of the work-RAM module, which has none to spare with every cartridge
 * switch on); with OPT_CART_CODE X003 keeps only a hook (x003_debug_menu: CART_CODE_READY() and a call of cart_debug_menu), and
 * this is the body, the same code: nine tests picked on X018's window (X018's export 3), each run as the original's menu ran it.
 * Not per-frame code: it runs only while the debug menu is open (B + X + Z in Gabriel's room, or the field's debug mode). It calls
 * 1ST by FN1ST, X002 and X018 by their fixed export addresses and X018's functions only while X018 is loaded (the menu loads it
 * first, as before). Included by cart_code.c; on the PC the same body is x003_debug_menu's callee (CART_FN is static inline there).
 *
 * (dbg8, 15 Dec 2026) Without the cartridge (OPT_DEBUG_ROOM, OPT_CART_CODE off: every builder build of the Tweak) X003 had no room
 * for the menu's 352 bytes either (fitcheck S1, S2 and the all-in-one --sync with the owner's Definitive set: X003 200 bytes over).
 * There the menu is split by where its code may run: X018 (export 3 with pick 2) shows the window and runs X018's own tools (Scn,
 * Flg, Prm, Itm, Snd, 12P, Cfg), and dbg_menu_resident below, the part that must outlive X018 (Sav and Lod load X032 over it at
 * 0x06088000), is 1ST's s1st_debug_menu (1st.c, a HELPER at DBG_AT_MENU in the dead tail of the sound library's sl_cmd85; 1ST is
 * loaded once at boot and resident, and none of X032, X033, 0xE5 is loaded over it). X003's x003_debug_menu calls it by address;
 * the PC calls the body. The calls are the original menu's, in its order. Not X039: its room in the all-in-one (526 bytes with the
 * owner's set) is what the HQ selling's x039_hq_leave needs. 1st.c names its own functions (DBG_1ST_NAMES): no FN1ST numbers in 1ST */
#ifndef DEBUG_ROOM_H
#define DEBUG_ROOM_H
#include "cart_map.h"

#ifndef DBG_1ST_NAMES
#define DBG_LOAD_WAIT       CALLF(FN1ST(0x060120D8), void, (void))
#define DBG_FRAME_WAIT      CALLF(FN1ST(0x060111C0), s32, (s32))
#define DBG_LOAD_FILE       CALLF(FN1ST(0x060124F4), s32, (s32, u32))
#define DBG_QUEUE_LOAD      CALLF(FN1ST(0x060124BC), void, (s32, u32))
#endif
#define DBG_FLAG_SET        CALLF(0x0602A09C, s32, (u32))
#define DBG_FLAG_CLEAR      CALLF(0x0602A0A8, s32, (u32))
#define DBG_PARTY_RESIZE    CALLF(0x0602A138, void, (s32))

#define DBG_AT_MENU         0x06018330      /* 1ST's s1st_debug_menu (1st.c; Saturn, OPT_DEBUG_ROOM without OPT_CART_CODE) */

/* (dbg8) the debug menu's resident part: X018's export 3 with pick 2 shows the window from row SEL, runs the tools that are X018's
 * own and comes back with the row picked when it is Sav (4) or Lod (5), whose X032 is loaded over X018, or -1 when B left the
 * menu; these two run here, X018 is loaded again (queued; the wait at the loop's top) and the menu opens on the same row */
static inline __attribute__((always_inline)) void dbg_menu_resident(void)
{
    s32 sel = 0;
    for (;;) {
        DBG_LOAD_WAIT();                                    /* X018's file is only queued by the caller (x008_field) */
        CALLF(0x06088024, void, (s32, s32 *))(2, &sel);
        if (sel == -1)
            return;
        if (sel == 4) {
            DBG_LOAD_FILE(0x1DE, 0x06088000);
            DBG_FLAG_SET(0x109);
            CALLF(0x0608806C, void, (void))();
            DBG_FLAG_CLEAR(0x109);
            DBG_QUEUE_LOAD(0x1D4, 0x06088000);
            DBG_LOAD_FILE(0xE5, 0x002D0000);
        } else {
            DBG_QUEUE_LOAD(0x1DE, 0x06088000);
            DBG_LOAD_FILE(0x1DF, 0x06078000);
            CALLF(0x06088060, void, (void))();
            DBG_QUEUE_LOAD(0x1D4, 0x06088000);
            DBG_LOAD_FILE(0xE5, 0x002D0000);
            MEM32(MEM32(0x0602A06C) + 4) = 999;
        }
    }
}

CART_FN void cart_debug_menu(void)
{
    s32 sel = 0;
    for (;;) {
        DBG_LOAD_WAIT();                                    /* X018's file is only queued by the caller (x008_field) */
        CALLF(0x06088024, void, (s32, s32 *))(1, &sel);     /* the window and cursor are X018's: export 3's pick (the names at
                                                               0x0603B608, the row to start on; -1 cancels) */
        DBG_LOAD_WAIT();
        DBG_FRAME_WAIT(1);
        if (sel == -1)
            return;
        DBG_LOAD_WAIT();
        if (sel == 0)
            CALLF(0x0608803C, void, (void))();
        else if (sel == 1)
            CALLF(0x0608800C, void, (void))();
        else if (sel == 2) {
            DBG_LOAD_FILE(0x1DF, 0x06078000);
            CALLF(0x06088024, void, (s32, s32 *))(0, 0);
        } else if (sel == 3)
            CALLF(0x06088030, void, (void))();
        else if (sel == 4) {
            DBG_LOAD_FILE(0x1DE, 0x06088000);
            DBG_FLAG_SET(0x109);
            CALLF(0x0608806C, void, (void))();
            DBG_FLAG_CLEAR(0x109);
            DBG_QUEUE_LOAD(0x1D4, 0x06088000);
            DBG_LOAD_FILE(0xE5, 0x002D0000);
        } else if (sel == 5) {
            DBG_QUEUE_LOAD(0x1DE, 0x06088000);
            DBG_LOAD_FILE(0x1DF, 0x06078000);
            CALLF(0x06088060, void, (void))();
            DBG_QUEUE_LOAD(0x1D4, 0x06088000);
            DBG_LOAD_FILE(0xE5, 0x002D0000);
            MEM32(MEM32(0x0602A06C) + 4) = 999;
        } else if (sel == 6)
            CALLF(0x06088018, void, (void))();
        else if (sel == 7)
            DBG_PARTY_RESIZE(12);
        else if (sel == 8)
            CALLF(0x06088000, void, (void))();
    }
}
#endif
