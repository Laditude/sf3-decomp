/* X048 (S3 V1.001, base 0x06048D00, file 0x1E5, 1,772 bytes): the battle's debug action editor. With story flag 0x128
 * X013's action start (0x06080B5C) loads it and calls export 0 with the action (0x0605DC00) and the acting unit: on
 * 1ST's debug text layer the action's kind, spell or item, level, a forced roll result, the critical's and the
 * counter's specials and four targets, changed with the pad, A, C or Start writing them back, B leaving them. One
 * export slot, then the code (0x06048D0C-0x060493EC) with its strings, then a 14-byte number buffer. 5 functions, all
 * in C: the 4 the disassembler finds and 0x06048DD4 (after a literal pool). */
#include "sf3.h"

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by an if chain stay code, not a .rodata
                                                       table (as x022.c) */
#define NO_TABLES           __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))   /* a switch
                                                       kept as compares, no jump table in .rodata (as x008.c) */

/* 1ST */
#define s1st_print_str      CALLF(FN1ST(0x0600D298), void, (u32, u32))    /* an ASCII string into text cells */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_text_cell      CALLF(FN1ST(0x06013C7C), u32, (s32, s32))     /* the debug text layer's cell (x, y) */
#define s1st_debug_mark     CALLF(FN1ST(0x060146C4), void, (void))        /* a debug text window (debug mode only) */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b */

#define PAD_HOLD            MEM16(0x060214AC)       /* the pad: held */
#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame */
#define PAD_EDGE            MEM16(0x060214B0)       /* the pad: newly pressed */
#define DEBUG_ROLLS         ((u8 *)MEM32(0x06080090))   /* X013's word 0x06087EA0 taken as a record: +0xA0 the
                                                       overrides on (0x06087F40), +0xA1 the roll's result, +0xA4 the
                                                       critical's special, +0xA6 the counter's, +0xA8 an attack from
                                                       beyond 1 (X013 0x06083AAC, 0x06082DDC) */

/* the module's data */
#define S_NRML              0x06048E40              /* the roll results: "NRML", "CRTC" (critical), "SUKA" (a miss), */
#define S_CRTC              0x06048E48              /* "N--H" (a counter), "S--H" (a miss and a counter) */
#define S_SUKA              0x06048E50
#define S_NH                0x06048E58
#define S_SH                0x06048E60
#define S_FIT               0x06048EC8              /* the kinds: "FIT", "MAG", "ITM", "EQI", "FAR" */
#define S_MAG               0x06048ECC
#define S_ITM               0x06048ED0
#define S_EQI               0x06048ED4
#define S_FAR               0x06048ED8
#define S_OFFENSE           0x06048F34              /* "OFFENSE = " */
#define S_HEADER            0x06048F40              /* " ACT  NO LV HIT KAI HAN  D1  D2  D3  D4" */
#define S_BLANK             0x06048F68              /* 39 spaces */
#define S_CARET             0x06048F90              /* "^" */
#define NUM                 ((u8 *)0x060493EC)      /* the number's text: a space, 12 digits, 0 */

ORIG(0x06048D0C) u8 *x048_num(s32 v, s32 digits);
ORIG(0x06048DD4) s32 x048_step(s16 v, s16 lo, s16 hi);
ORIG(0x06048E68) void x048_roll_name(s16 k, u32 at);
ORIG(0x06048EDC) void x048_kind_name(s16 k, u32 at);

/* v as text, right-aligned in its last `digits` places (0-12; a minus before the first digit), leading zeros as spaces
 * (12 places, the last kept). digits 0 was meant to trim the spaces but returns from one place past the first that
 * isn't one (no caller uses it) */
ORIG(0x06048D0C) u8 *x048_num(s32 v, s32 digits)
{
    s32 neg = 0, i;
    u8 *p;
    if (v < 0) {
        neg = 1;
        v = -v;
    }
    if (digits <= 0) digits = 0;
    if (digits > 11) digits = 12;
    NUM[0] = ' ';
    for (p = NUM + 12; p > NUM; p--) {
        *p = v % 10 + '0';
        v /= 10;
    }
    NUM[13] = 0;
    for (i = 1; i <= 12; i++) {
        if (NUM[i] != '0') {
            if (neg) NUM[i - 1] = '-';
            break;
        }
        if (i != 12) NUM[i] = ' ';
    }
    if (digits) return NUM + 13 - digits;
    for (i = 0; i <= 11; i++)
        if (NUM[i] != ' ') break;
    return NUM + 1 + i;
}

/* a field's value stepped by the pad: Up + 1, Down - 1 (newly pressed), by 10 with X held; below lo it wraps to hi,
 * above hi to lo */
ORIG(0x06048DD4) s32 x048_step(s16 v, s16 lo, s16 hi)
{
    u16 e;
    if (PAD_HOLD & 0x40) {
        e = PAD_EDGE;
        if (e & 0x1000) v += 10;
        if (e & 0x2000) v -= 10;
    } else {
        e = PAD_EDGE;
        if (e & 0x1000) v += 1;
        if (e & 0x2000) v -= 1;
    }
    if (v < lo) v = hi;
    if (v > hi) v = lo;
    return v;
}

/* the roll result's name at a text cell (0-4; others nothing) */
ORIG(0x06048E68) void x048_roll_name(s16 k, u32 at)
{
    u32 s;
    if (k == 0) s = S_NRML;
    else if (k == 1) s = S_CRTC;
    else if (k == 2) s = S_SUKA;
    else if (k == 3) s = S_NH;
    else if (k == 4) s = S_SH;
    else return;
    s1st_print_str(s, at);
}

/* the action kind's name at a text cell (0-3; any other "FAR") */
ORIG(0x06048EDC) void x048_kind_name(s16 k, u32 at)
{
    u32 s;
    if (k == 0) s = S_FIT;
    else if (k == 1) s = S_MAG;
    else if (k == 2) s = S_ITM;
    else if (k == 3) s = S_EQI;
    else s = S_FAR;
    s1st_print_str(s, at);
}

/* export 0: the editor for an action (act: +0 kind, +2 spell or item, +4 level, +6 the targets' count, +8 the targets)
 * of `unit`. Row 9 shows the kind, number (0-101), level (1-4), the roll's result (0-4, from DEBUG_ROLLS +0xA1), the
 * critical's and the counter's specials (-1-0xBB, -1-0x82; both start at 0) and the first four targets (-1-0x96;
 * -1 past the count), the cursor (^) under the field; Left and Right pick the field (wrapping), Up and Down change it.
 * A, C or Start: written back (kind 3 becomes an attack from beyond 1), the overrides switched on; B: nothing kept.
 * The text window cleared at the end (1ST 0x060146C4) */
NO_TABLES ORIG(0x06048F94) void x048_edit(s16 *act, s32 unit)
{
    s16 col[10], d[6];
    s32 kind, no, lv, roll, crit, counter, row, apply = 0, k;
    u16 p;
    u32 at;
    u8 *t;

    col[0] = 2;
    col[1] = 6;
    col[2] = 9;
    col[3] = 13;
    col[4] = 18;
    col[5] = 22;
    col[6] = 26;
    col[7] = 30;
    col[8] = 34;
    col[9] = 38;
    s1st_11560();
    kind = act[0];
    no = act[1];
    lv = act[2];
    t = DEBUG_ROLLS;
    roll = (s8)t[0xA1];
    *(s16 *)(t + 0xA4) = 0;
    crit = 0;
    *(s16 *)(t + 0xA6) = 0;
    counter = 0;
    for (k = 0; k <= 5; k++) {
        if (act[4 + k] == -1) d[k] = -1;
        if (k > act[3]) d[k] = -1;
        else d[k] = act[4 + k];
    }
    row = 0;
    s1st_print_str(S_OFFENSE, s1st_text_cell(0, 5));
    at = s1st_text_cell(10, 5);
    s1st_print_str((u32)x048_num(unit, 3), at);
    s1st_print_str(S_HEADER, s1st_text_cell(0, 7));
#if OPT_FIX_LEVEL_LABEL
    {                                                   /* (10 Dec 2026, aud2; D16) the header's "LV" (column 9) reads "L": a blank over the V */
        u8 blank[4];
        blank[0] = ' ';
        blank[1] = 0;
        s1st_print_str((u32)blank, s1st_text_cell(10, 7));
    }
#endif
    for (;;) {
        switch (row) {
        case 0: kind = (s16)x048_step(kind, 0, 4); break;
        case 1: no = (s16)x048_step(no, 0, 101); break;
        case 2: lv = (s16)x048_step(lv, 1, 4); break;
        case 3: roll = (s16)x048_step(roll, 0, 4); break;
        case 4: crit = (s16)x048_step(crit, -1, 0xBB); break;
        case 5: counter = (s16)x048_step(counter, -1, 0x82); break;
        case 6: case 7: case 8: case 9: d[row - 6] = x048_step(d[row - 6], -1, 0x96); break;
        }
        p = PAD_PRESS;
        if (p & 0x0E00) {
            apply = 1;
            break;
        }
        if (p & 0x0100) break;
        p = PAD_EDGE;
        if (p & 0x4000) row = (s16)(row - 1);
        if (p & 0x8000) row = (s16)(row + 1);
        row = (s16)(row + 10 - s1st_div(row + 10, 10) * 10);
        x048_kind_name(kind, s1st_text_cell(0, 9));
        at = s1st_text_cell(4, 9);
        s1st_print_str((u32)x048_num(no, 3), at);
        at = s1st_text_cell(8, 9);
        s1st_print_str((u32)x048_num(lv, 2), at);
        x048_roll_name(roll, s1st_text_cell(12, 9));
        at = s1st_text_cell(17, 9);
        s1st_print_str((u32)x048_num(crit, 3), at);
        at = s1st_text_cell(20, 9);
        s1st_print_str((u32)x048_num(counter, 2), at);
        for (k = 0; k <= 3; k++) {
            at = s1st_text_cell(25 + 4 * k, 9);
            s1st_print_str((u32)x048_num(d[k], 3), at);
        }
        s1st_print_str(S_BLANK, s1st_text_cell(0, 10));
        s1st_print_str(S_CARET, s1st_text_cell(col[row], 10));
        s1st_frame_wait(1);
    }
    if (apply) {
        DEBUG_ROLLS[0xA0] = 1;
        if (kind == 3) {
            *(s16 *)(DEBUG_ROLLS + 0xA8) = 1;
            act[0] = 0;
        } else
            act[0] = kind;
        act[1] = no;
        act[2] = lv;
        for (k = 0; k <= 5; k++) {
            act[4 + k] = d[k];
            if (d[k] == -1) break;
        }
        act[3] = k;
        t = DEBUG_ROLLS;
        t[0xA1] = roll;
        *(s16 *)(t + 0xA4) = crit;
        *(s16 *)(t + 0xA6) = counter;
    }
    s1st_debug_mark();
    s1st_frame_wait(1);
}
