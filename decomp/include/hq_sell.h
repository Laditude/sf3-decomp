/* Sell from HQ storage (options.h OPT_HQ_SELL; the owner's Skills sheet 6 Dec 2026, round 94 HQS1: a Quality of Life item whose
 * gold "shouldn't be added until leaving HQ", the change "shown when leaving the HQ alongside the training stat updates").
 *
 * The sale's price is not added to the party's gold at once: x026's hq_sell adds it to a pending total, and the next scene change
 * pays it (X002's x002_main, at the top of its scene loop, calls the leave routine below while the screen fades to black).
 *   Where the total lives: the event flag bytes 0x3D (low) and 0x3F (high) = flags 0x1E8-0x1EF and 0x1F8-0x1FF, 16 bits, 0-65,535.
 *     They are inside the range every bank shares (0x1C0-0x1FF; weather.h: "nothing names 0x3D-0x3F", byte 0x3E is the weather's),
 *     are saved whole by every save layout (SAVE_FORMAT.md), cleared by a new game and replaced by a load, so a save made with a total
 *     pending (the debug menu's Save inside the HQ is the only way: the church is the only other save and it is never reached
 *     with a total pending) keeps it, and a soft reset drops it with everything else that was not saved. A sale that would pass
 *     65,535 pays the total waiting into the gold first (the price then waits alone): only a very large clear-out of the depot.
 *   Paid at: the first scene change after the sale that leaves the HQ for another place, whichever scene it leads to (the HQ's
 *     exit, a story scene, a battle, the load of a save); the HQ's inner door (the same scene) shows nothing and the total keeps
 *     waiting (HQI1 A, 15 Dec 2026: HQS_SAME_PLACE below).
 * The leave window: black screen (VDP2's back screen, only the windows' plane NBG1 on), a window of up to 3 lines, scrolling when
 * the list has more (Up / Down, or A takes one line on); the first line "Items sold: (n) gold." (shared line hq_sold, 0x881).
 * The list is built by hqs_leave: a line is {message id, up to two arguments with their kinds (X003's x003_msg_arg_set kinds: 1 a
 * character's name, 2 an item's, 5 a number)}, so the Skill Tree's training results add theirs where the marked line stands. */
#ifndef HQ_SELL_H
#define HQ_SELL_H

#define HQS_FLAGS           ((volatile u8 *)0x06030FA0)     /* the event flags (X002's array) */
#define HQS_LO              HQS_FLAGS[0x3D]
#define HQS_HI              HQS_FLAGS[0x3F]
#define HQS_MAX             65535
#define HQS_SOLD_MSG        0x881                           /* shared line hq_sold (weapon-type name 0x81B + 102): "Items sold: {0016} gold." */
#define HQS_INL             static inline __attribute__((always_inline))
#define HQS_AT_LEAVE        0x060C3D30                      /* X039's x039_hq_leave (a pin in tools/decomp/x039_map.json; 0x060C3BCC
                                                             * until 15 Dec 2026, hqs9: main's bookcase pool fix holds it) */

/* the gold (GS +12) capped at 999,999 as x023_gold_add keeps it */
#define HQS_GOLD_ADD(g, n)  do { s32 _g = *(s32 *)((g) + 12) + (s32)(n); *(s32 *)((g) + 12) = _g > 999999 ? 999999 : _g; } while (0)

HQS_INL u32 hqs_get(void)
{
    return HQS_LO | HQS_HI << 8;
}

HQS_INL void hqs_set(u32 v)
{
    HQS_LO = (u8)v;
    HQS_HI = (u8)(v >> 8);
}

/* x026's hq_sell: PRICE (the shop's rule) put on the pending total; when it would pass 65,535 the total waiting is paid first.
 * X039's pin x039_hq_add (X026 has no room for it inline); the PC calls it directly */
HQS_INL void hqs_add_body(u8 *gs, u32 price)
{
    u32 t = hqs_get();
    if (t + price > HQS_MAX) {
        HQS_GOLD_ADD(gs, t);
        t = 0;
    }
    hqs_set(t + price);
}

#define HQS_AT_ADD          0x060C0D04                      /* X039's x039_hq_add (a pin in tools/decomp/x039_map.json; 0x060C282C
                                                             * until 15 Dec 2026, hqs9: main's bookcase pool fix holds it) */
#ifdef PLATFORM_PC
#define hqs_add(gs, price)  hqs_add_body(gs, price)
#else
#define hqs_add(gs, price)  CALLF(HQS_AT_ADD, void, (u8 *, u32))(gs, price)
#endif

/* ---- the leave routine (X039's pin; the PC calls it directly) ---------------------------------------------------------- */
struct hqs_line {
    s16 msg;                    /* the message id */
    s8 k0, k1;                  /* the arguments' kinds (0 none) */
    s32 a0, a1;
};

/* the leave window's parts, inline in x039_hq_leave on the Saturn as on the PC (15 Dec 2026, hqs7: until then four X039 pins of
 * their own, x039_hq_draw, x039_hq_open, x039_hq_loop and x039_hq_close; one function is 320 bytes smaller (648 -> 328 with
 * HQ_SELL's one line, 504 with a line count the compiler can't see) and leaves the relinked layout four pins fewer: the
 * all-in-one's X039 was 6 bytes over, hqs7_fit2) */
#define hqs_draw(w, l, n, f) hqs_draw_body(w, l, n, f)
#define hqs_open(n)         hqs_open_body(n)
#define hqs_loop(w, l, n)   hqs_loop_body(w, l, n)
#define hqs_close(w, b, g)  hqs_close_body(w, b, g)

#define HQS_MAX_LINES       8
#define HQS_WIN_LINES       3                               /* the window's height in lines */
#define hqs_msg_arg_set     CALLF(0x06036914, s32, (s32, s32))                  /* X003 export 23 */
#define hqs_text_at         CALLF(0x060368D8, s32, (s32, u32, s32, s32))        /* X003 export 18: a message at (x, y) of a window */
#define hqs_window_new      CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* X003 export 3 */
#define hqs_window_close    CALLF(0x0603683C, void, (u32))                      /* X003 export 5 */
#define hqs_window_clear    CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* X003 export 8: an area of a window cleared */
#define hqs_text_init       CALLF(0x06036800, s32, (s32))                       /* X003 export 0: the text system reset */
#define hqs_frame_wait      CALLF(FN1ST(0x060111C0), s32, (s32))
#define hqs_fade_wait       CALLF(FN1ST(0x06014090), void, (void))
#define hqs_fade_black      CALLF(FN1ST(0x0601423C), void, (s32, s32))
#define hqs_fade_in         CALLF(FN1ST(0x06014260), void, (s32, s32))
#define hqs_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))
#define HQS_VREG_BGON       (*(volatile u16 *)0x060FFCE0)   /* SGL's copy of VDP2's BGON (0x060FFCC0 + 0x20) */
#define HQS_PAD_EDGE        (*(volatile u16 *)0x060214B0)   /* newly pressed */
#define HQS_GS              ((u8 *)*(u32 *)0x0602A054)

/* the lines from first (the top of the window) */
HQS_INL void hqs_draw_body(u32 win, const struct hqs_line *l, s32 n, s32 first)
{
    s32 i;
    hqs_window_clear(win, 0, 0, *(s16 *)(win + 8), *(s16 *)(win + 10));
    for (i = 0; i < HQS_WIN_LINES && first + i < n; i++) {
        const struct hqs_line *q = &l[first + i];
        if (q->k0) hqs_msg_arg_set(q->a0, q->k0);
        if (q->k1) hqs_msg_arg_set(q->a1, q->k1);
        hqs_text_at(q->msg, win, 8, 16 * i);
    }
}

/* the black screen and the window (3 lines at most: its height follows the list); returns its handle */
HQS_INL u32 hqs_open_body(s32 n)
{
    hqs_fade_wait();
    hqs_callbacks_reset();
    hqs_text_init(0);
    HQS_VREG_BGON &= 0x0202;                                /* NBG1 (the windows' bodies) alone */
    hqs_frame_wait(1);
    return hqs_window_new(160, 112, 224, 16 * (n < HQS_WIN_LINES ? n : HQS_WIN_LINES), 0);
}

/* the lines scrolled until a button closes the window at the last (one drawing site: the loop redraws when the first line shown
 * changed; the first drawing is followed by the screen fading in) */
HQS_INL void hqs_loop_body(u32 win, const struct hqs_line *l, s32 n)
{
    s32 first = 0, old = -1;
    u16 confirm = *(u16 *)(HQS_GS + 0x104);
    for (;;) {
        u16 e;
        if (first != old) {
            hqs_draw(win, l, n, first);
            if (old < 0) {
                hqs_fade_in(115, 8);
                hqs_fade_wait();
            }
            old = first;
        }
        hqs_frame_wait(1);
        e = HQS_PAD_EDGE;
        if (e & (confirm | 0x2000)) {                                                   /* A or Down: one line on */
            if (first + HQS_WIN_LINES < n) first++;
            else if (e & confirm) break;                                                /* the last line shown: A closes */
        } else if ((e & 0x1000) && first > 0) first--;                                  /* Up */
    }
}

/* the screen black again, the window closed, the planes back */
HQS_INL void hqs_close_body(u32 win, u16 bgon, u32 sold)
{
    HQS_GOLD_ADD(HQS_GS, sold);                              /* (the gold paid as the window goes: nothing shows it earlier) */
    hqs_fade_black(115, 8);
    hqs_window_close(win);
    hqs_fade_wait();
    hqs_frame_wait(1);
    HQS_VREG_BGON = bgon;
}

/* (HQI1, the owner's answer A, sheet round 107, 15 Dec 2026: "Only when you leave the HQ for another place: the inner door shows
 * nothing and the total keeps waiting until you walk out") the scene to go to is the scene that ran: RAN is the scene table row
 * x002_main ran last (its `row`; 0 before its first scene: a start, a soft reset, so never the same there), and the row of the
 * scene in game state +0x10 (x002_warp has written it; X002's table at *0x06030260, 16 bytes a row) is the same row. Every HQ
 * is one scene (S3: 15 on S3HONJ.MPD, the 13 town HQs' inner door exits 2 <-> 10 lead to the same scene; S2: 13 on S2HONJ.MPD
 * and 135; S1: 10 on HONJIN.MPD; no inner door there; every other warp of an HQ leads to another scene: Work/data/<S>/scenes.csv
 * and warps.csv), so only a way out changes the scene: the HQ's door, a story scene elsewhere, a battle, the load of a save
 * (from the title's scene or a church, or x002_main started again). Not the scene file X002 has loaded (0x0603664C, hqs8's
 * first form, d351bdaa): the HQ's back room sets that word to -1 (lib_town1's sc_hq_members_heads calls X002 export 82, the
 * scene file's places table having been written over, so the file is read again), and the way back through the inner door
 * looked like a way out (hqs8_play2: scenes (88, 10) -> (88, 2) and (53, 10) -> (53, 2), the file loaded -1) */
#define HQS_SAME_PLACE(ran) ((const u8 *)(*(u32 *)0x06030260 + *(s16 *)(HQS_GS + 16) * 16) == (ran))

/* X002's x002_main, at the top of the scene loop (the screen fading to black): the pending sales paid into the gold and the
 * lines of what changed shown. Nothing pending (and nothing else to say), or the same place (HQS_SAME_PLACE: the HQ's inner
 * door; the total keeps waiting): returns at once. RAN: the scene table row of the scene that ran (0 for none) */
HQS_INL void hqs_leave_body(const u8 *ran)
{
    struct hqs_line l[HQS_MAX_LINES];
    s32 n = 0;
    u32 sold;
    if (HQS_SAME_PLACE(ran)) return;
    sold = hqs_get();
    if (sold) {
        hqs_set(0);
        l[n].msg = HQS_SOLD_MSG;
        l[n].k0 = 5;
        l[n].a0 = (s32)sold;
        l[n].k1 = 0;
        l[n].a1 = 0;
        n++;
    }
    /* (the Skill Tree's training results: lines appended here, n <= HQS_MAX_LINES) */
    if (n) {
        u16 bgon = HQS_VREG_BGON;
        u32 win = hqs_open(n);
        hqs_loop(win, l, n);
        hqs_close(win, bgon, sold);
    }
}

#ifdef PLATFORM_PC
#define HQS_LEAVE(ran)      hqs_leave_body(ran)
#else
#define HQS_LEAVE(ran)      CALLF(HQS_AT_LEAVE, void, (const u8 *))(ran)
#endif

#endif
