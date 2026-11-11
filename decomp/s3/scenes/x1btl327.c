/* X1BTL327.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py).
 *
 * The force's members 21-39 fight on group 3 here; each who falls says a parting line (messages 0x9BE-0x9CE, flags
 * 0x300-0x310); if 20 (the leader) falls the battle is lost (flags 0x311, 0x11A). The deployment list is built from the
 * members whose force nibble is 2 (flag 0x245 once done): 20 first, then picks from three lists of preferred ids into
 * fixed slots, the rest by level, kept in flag bytes 0xD08 + 8k (count 0xD00).
 * 0x060645C8, which the function finder lists, is one of those lists (data), so it stays as it is. */
#include "scene.h"

#define B7_SAY_MSG          MEM32(0x06023B04)           /* X022's message base for say */
#define B7_CAM_PITCH        (*(s16 *)(MEM32(0x0603CA80) + 2))   /* X005's camera block (export 32): +2 */
#define B7_FADE_A           MEM32(0x06023AF0)           /* the scene system's fade block */
#define B7_FADE_B           MEM32(0x06023AF4)

#define b7_flag_test        CALLF(0x0602A090, s32, (s32))
#define b7_flag_set         CALLF(0x0602A09C, s32, (s32))
#define b7_flagbyte_get     CALLF(0x0602A0C0, s32, (s32))
#define b7_flagbyte_set     CALLF(0x0602A0CC, s32, (s32, s32))
#define b7_force_nibble_get CALLF(0x0602A0FC, s32, (s32))
#define b7_unit_record      CALLF(0x0602A084, u8 *, (s32))
#define b7_cut_begin        CALLF(0x0602A330, s32, (void))
#define b7_cut_end          CALLF(0x0602A33C, s32, (void))
#define b7_set_ai_mode      CALLF(0x060701BC, s32, (s32, s32))     /* X012 37 (battle) */
#define b7_fade_to_black    CALLF(FN1ST(0x0601423C), s32, (u32, u32))
#define b7_fade_wait        CALLF(FN1ST(0x06014090), s32, (void))
#define b7_text_cell        CALLF(FN1ST(0x06013C7C), s32, (s32, s32))     /* a text cell's address (x, y) */
#define b7_hex_cells        CALLF(FN1ST(0x0600D2B4), void, (s32, s32))    /* eight hex digits into text cells (value, cell) */

/* the scene's library code (lib_*.c) and others' */
#define b7_obj_get          CALLF(FN(0x0605F3E4), u8 *, (s32))         /* sc_obj_get */
#define b7_join_ask         CALLF(FN(0x06062724), s32, (s32))          /* sc_join_ask */
#define b7_attr_rect_unblock CALLF(FN(0x06062010), void, (u16 *, s32, s32, s32, s32))
#define b7_attr_rect_block  CALLF(FN(0x06062088), void, (u16 *, s32, s32, s32, s32))
#define b7_sort3            CALLF(FN(0x06062100), void, (s32, s16 *, s16 *, s16 *, s32))   /* sc_sort3 */
#define b7_unit_to_slot     CALLF(FN(0x060621D4), s32, (s32, s32))     /* (unit, slot unit) */
#define b7_unit_remap       CALLF(FN(0x060623D8), s32, (s32))          /* the unit a placement stands for (-1 itself) */

/* data */
#define B7_FALL_SCRIPT      0x06064834                    /* a falling member's object script */
#define B7_PICK_A           ((const s16 *)0x060645C0)    /* preferred ids: 2 for slot 2 (then for slot 5) */
#define B7_PICK_C           ((const s16 *)0x060645C4)    /* 2 for slot 5 */
#define B7_PICK_B           ((const s16 *)0x060645C8)    /* 5 for slot 3 */
#define B7_SLOT_ORDER       ((const s16 *)0x060645D2)    /* 12 slots (1-based, -1 none) the others fill in turn */

#define LIST_END            0x1041                       /* ends a unit list */
#define FLAG_DEBUG          0x11E                        /* the debug prints */

/* a debug print: value v in hex at text cell (10, y), then 10 frames */
#define DEBUG_HEX(v, y)                                                                                             \
    do {                                                                                                            \
        if (b7_flag_test(FLAG_DEBUG)) {                                                                             \
            s32 c_ = b7_text_cell(10, y);                                                                           \
            b7_hex_cells(v, c_);                                                                                    \
            s1st_wait_frames(10);                                                                                   \
        }                                                                                                           \
    } while (0)

void parting(s32 unit, s32 msg, s32 flag);
u8 *linked_record(s32 unit);
s32 members_list(s16 *out);
void sort_by_level(s16 *ids, s32 n);
s32 pick(const s16 *ids, s32 n, const s16 *cands, s32 m);

/* header slot 8, after an action by `who`: a defeated monster may ask to join; each fallen member's parting line;
 * 20 at 0 HP: the battle is lost (flags 0x311, 0x11A; fade, sound 0x23) and 1, else 0 */
ORIG(0x0605E22C) s32 after_action(s32 who)
{
    b7_join_ask(who);
    parting(21, 0x9BE, 0x300);
    parting(22, 0x9BF, 0x301);
    parting(23, 0x9C0, 0x302);
    parting(24, 0x9C1, 0x303);
    parting(25, 0x9C2, 0x304);
    parting(26, 0x9C3, 0x305);
    parting(28, 0x9C4, 0x306);
    parting(27, 0x9C5, 0x307);
    parting(29, 0x9C6, 0x308);
    parting(30, 0x9C7, 0x309);
    parting(33, 0x9C8, 0x30A);
    parting(34, 0x9C9, 0x30B);
    parting(35, 0x9CA, 0x30C);
    parting(36, 0x9CB, 0x30D);
    parting(38, 0x9CC, 0x30E);
    parting(37, 0x9CD, 0x30F);
    parting(39, 0x9CE, 0x310);
    if (*(s16 *)(b7_unit_record(20) + 0x82) > 0)
        return 0;
    b7_cut_begin();
    b7_flag_set(0x311);
    b7_fade_to_black(B7_FADE_A, B7_FADE_B);
    b7_fade_wait();
    s1st_sound_cmd(0x23);
    b7_flag_set(0x11A);
    b7_cut_end();
    return 1;
}

/* header slot 26, before deployment: members 20-39 but 31 and 32 lose their AI and side bytes (+0x96, +0x97) */
ORIG(0x0605E3A0) s32 members_unflag(void)
{
    s32 u;
    u8 *rec;

    for (u = 20; u <= 39; u = (s16)(u + 1))
        if ((u16)(u - 31) > 1) {
            rec = b7_unit_record(u);
            rec[0x96] = 0;
            rec[0x97] = 0;
        }
    return 0;
}

/* header slot 14: the closing words (message 0xA33) */
ORIG(0x0605E400) s32 battle_end_words(void)
{
    b7_cut_begin();
    B7_SAY_MSG = 0xA33;
    x022_say(60, 0x80);
    b7_cut_end();
    return 0;
}

/* scene objects 0x19D-0x1A5, 0x1AD, 0x1A7-0x1AC (in that order): +92 cleared */
ORIG(0x0605E440) s32 objects_clear(void)
{
    s32 id;

    for (id = 0x19D; id <= 0x1AC; id++)
        b7_obj_get(id == 0x1A6 ? 0x1AD : id)[92] = 0;
    return 0;
}

/* a member of group 3 down to 0 HP, its flag not yet set: it bobs, the camera follows it, its falling script and its
 * parting line msg; the flag set */
ORIG(0x0605E520) void parting(s32 unit, s32 msg, s32 flag)
{
    u8 *rec = b7_unit_record(unit);

    if (rec[0x98] != 3 || *(s16 *)(rec + 0x82) > 0)
        return;
    if (b7_flag_test(flag))
        return;
    b7_cut_begin();
    x022_actor_boing(unit, 2);
    B7_CAM_PITCH = 0;
    x022_camera_follow(unit, 1);
    x022_camera_wait();
    x022_wait(30);
    x022_actor_run_script(unit, B7_FALL_SCRIPT);
    B7_SAY_MSG = msg;
    x022_say(unit, 0x80);
    x022_wait(10);
    b7_flag_set(flag);
    b7_cut_end();
}

/* header slot 19, the AI's override for unit (by the placement it stands for): 0x80 and 0x81 hurt go to the default
 * orders (15); 0x82 takes order set 1 for each of 0x80, 0x81, 0x82 hurt. Never takes over (0) */
ORIG(0x0606157C) s32 ai_modes(s32 unit)
{
    s32 who;

    unit = (s16)unit;
    who = (s16)b7_unit_remap(unit);
    if (who == -1)
        who = unit;
    if (who < 0x80)
        return 0;
    if (who <= 0x81) {
        u8 *rec = b7_unit_record(unit);

        if (*(s16 *)(rec + 0x82) != *(s16 *)(rec + 0x10))
            b7_set_ai_mode(unit, 15);
    } else if (who == 0x82) {
        u8 *rec = linked_record(0x80);

        if (*(s16 *)(rec + 0x82) != *(s16 *)(rec + 0x10))
            b7_set_ai_mode(unit, 1);
        rec = linked_record(0x81);
        if (*(s16 *)(rec + 0x82) != *(s16 *)(rec + 0x10))
            b7_set_ai_mode(unit, 1);
        rec = linked_record(0x82);
        if (*(s16 *)(rec + 0x82) != *(s16 *)(rec + 0x10))
            b7_set_ai_mode(unit, 1);
    }
    return 0;
}

/* header slot 27, after deployment: every monster's link (+8) cleared; the members kept in flag bytes 0xD08 + 8k
 * (count 0xD00, at most 12) placed on slots 0x81 on. Returns 1 */
ORIG(0x06061678) s32 members_place(void)
{
    s16 ids[60];
    s32 k, n;

    for (k = 0; k <= 59; k = (s16)(k + 1))
        b7_unit_record(k + 0x80)[8] = 0xFF;
    n = (s16)b7_flagbyte_get(0xD00);
    for (k = 0; k < n; k = (s16)(k + 1))
        ids[k] = b7_flagbyte_get(0xD08 + 8 * k);
    for (k = 0; k < n && k <= 11; k = (s16)(k + 1))
        if (ids[k] != 0xFF)
            b7_unit_to_slot(ids[k], k + 0x81);
    return 1;
}

/* header slot 35, around a move range (phase 1 before, 0 after), with flag 0x248: 20 or 0x80 hurt may only move in
 * (25, 29) 15 x 6 (the rest blocked); after, all unblocked. The result is not used (X012 ignores it) */
ORIG(0x06061734) void move_area(s32 unit, u16 *attr, s32 phase)
{
    u8 *rec;

    unit = (s16)unit;
    phase = (s16)phase;
    if (!b7_flag_test(0x248) || (unit != 20 && unit != 0x80))
        return;
    if (phase == 1) {
        rec = b7_unit_record(unit);
        if (*(s16 *)(rec + 0x82) == *(s16 *)(rec + 0x10))
            return;
        b7_attr_rect_block(attr, 0, 0, 64, 64);
        b7_attr_rect_unblock(attr, 25, 29, 15, 6);
    } else {
        b7_attr_rect_unblock(attr, 0, 0, 64, 64);
    }
}

/* a unit's record, or that of the unit it is linked to (+8, 0xFF none) */
ORIG(0x060617D8) u8 *linked_record(s32 unit)
{
    u8 *rec = b7_unit_record((s16)unit);
    u8 link = rec[8];

    if (link != 0xFF)
        return b7_unit_record(link);
    return rec;
}

/* header slot 41, the deployment list (into out, ended by LIST_END when there is room; returns the count): once
 * built (flag 0x245) the members kept in the flag bytes; else 20 first, slot 2 one of PICK_A, 3 one of PICK_B, 5 one
 * of PICK_C (else PICK_A), the highest levels where several match; the others by level into the slots in
 * SLOT_ORDER; all kept in the flag bytes (0xD08 = 20, count 12) */
ORIG(0x060619C4) s32 deploy_list(s16 *out)
{
    s16 mem[60], slot[60];
    s32 i, k, n, m, cnt, s;
    s16 id;

    if (b7_flag_test(0x245)) {
        b7_flagbyte_get(0xD00);
        n = 0;
        for (i = 0; i <= 11; i = (s16)(i + 1)) {
            if (b7_flagbyte_get(0xD08 + 8 * i) == 0xFF)
                continue;
            out[n] = b7_flagbyte_get(0xD08 + 8 * i);
            DEBUG_HEX(out[n], 13);
            n = (s16)(n + 1);
        }
        if (n > 11)
            return n;
        out[n] = LIST_END;
        return (s16)(n + 1);
    }
    cnt = (s16)members_list(slot);
    for (i = 0, m = 0; i < cnt; i = (s16)(i + 1))
        if (slot[i] != 20)
            mem[m] = slot[i], m = (s16)(m + 1);
    for (i = 0; i <= 59; i = (s16)(i + 1))
        slot[i] = -1;
    slot[0] = 20;
    id = pick(mem, m, B7_PICK_A, 2);
    if (id != -1) {
        slot[1] = id;
        for (i = 0; i < m; i = (s16)(i + 1))
            if (mem[i] == id) {
                mem[i] = -1;
                break;
            }
    }
    id = pick(mem, m, B7_PICK_B, 5);
    if (id != -1) {
        slot[2] = id;
        for (i = 0; i < m; i = (s16)(i + 1))
            if (mem[i] == id) {
                mem[i] = -1;
                break;
            }
    }
    id = pick(mem, m, B7_PICK_C, 2);
    if (id == -1)
        id = pick(mem, m, B7_PICK_A, 2);
    if (id != -1) {
        slot[4] = id;
        for (i = 0; i < m; i = (s16)(i + 1))
            if (mem[i] == id) {
                mem[i] = -1;
                break;
            }
    }
    sort_by_level(mem, m);
    for (i = 0; i <= 11; i = (s16)(i + 1))
        b7_flagbyte_set(0xD08 + 8 * i, 0xFF);
    for (i = 0, k = 0; i <= 11; i = (s16)(i + 1)) {
        s = B7_SLOT_ORDER[i];
        if (s == -1 || slot[s - 1] != -1)
            continue;
        while (k < m && mem[k] == -1)
            k = (s16)(k + 1);
        if (k >= m)
            break;
        slot[B7_SLOT_ORDER[i] - 1] = mem[k];
        k = (s16)(k + 1);
    }
    for (i = 0; i <= 11; i = (s16)(i + 1))
        if (slot[i] != -1)
            b7_flagbyte_set(0xD08 + 8 * i, (u8)slot[i]);
    b7_flagbyte_set(0xD08, 20);
    b7_flagbyte_set(0xD00, 12);
    for (i = 0, n = 0; i <= 11; i = (s16)(i + 1)) {
        if (slot[i] == -1)
            continue;
        out[n] = slot[i];
        DEBUG_HEX(out[n], 13);
        n = (s16)(n + 1);
    }
    if (n <= 11) {
        out[n] = LIST_END;
        n = (s16)(n + 1);
    }
    DEBUG_HEX(n, 11);
    b7_flag_set(0x245);
    return n;
}

/* the members 20-39 whose force nibble is 2, into out; how many */
ORIG(0x06061DB8) s32 members_list(s16 *out)
{
    s32 u, n = 0;

    for (u = 20; u <= 39; u = (s16)(u + 1)) {
        if ((b7_force_nibble_get(u << 2) & 7) != 2)
            continue;
        out[n] = u;
        DEBUG_HEX(u, 12);
        n = (s16)(n + 1);
    }
    DEBUG_HEX(n, 10);
    return n;
}

/* n ids (-1 empty, level 0) sorted by their levels (sc_sort3) */
ORIG(0x06061E60) void sort_by_level(s16 *ids, s32 n)
{
    s16 lv[60];
    s32 k;

    n = (s16)n;
    for (k = 0; k < n; k = (s16)(k + 1))
        lv[k] = ids[k] == -1 ? 0 : b7_unit_record(ids[k])[0x13];
    b7_sort3(n, ids, 0, lv, 0);
}

/* the ids among n that are among the m candidates: none -1, one that one, several the first after sorting by level */
ORIG(0x06061EFC) s32 pick(const s16 *ids, s32 n, const s16 *cands, s32 m)
{
    s16 found[60], lv[60];
    s32 i, j, k = 0;

    n = (s16)n;
    m = (s16)m;
    for (i = 0; i < n; i = (s16)(i + 1))
        for (j = 0; j < m; j = (s16)(j + 1))
            if (ids[i] == cands[j])
                found[k] = ids[i], k = (s16)(k + 1);
    if (k == 1)
        return found[0];
    if (k == 0)
        return -1;
    for (i = 0; i < k; i = (s16)(i + 1))
        lv[i] = b7_unit_record(found[i])[0x13];
    b7_sort3(k, found, 0, lv, 0);
    return found[0];
}
