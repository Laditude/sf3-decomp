/* X1BTL324.BIN: battle scene (scene row 27) in the rain (sc_drops_init's mesh drops) where the force fights its own
 * comrades possessed: monsters 0x80-0x8A take the places, stats and orders of the force's members (the possessed;
 * kept across retries in flag bytes 0xD00/0xD08), monster 0x80 speaks when the possessed fall (0x985 or 0x989), the
 * fallen possessed wake (messages from 0x98D), and the gate (object 28) opens with flag 0x280. */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say (the fade block's +20) */
#define CAM_YAW             MEM16(x005_camera_params + 2)
#define WAKE_LIST           ((s8 *)0x0606142C)      /* 16 x {unit, message offset from 0x98D} */
#define TAKERS              ((s16 *)0x060625F0)     /* the monsters that take the possessed's places */
#define POSSESSED_COUNT     0xD00                   /* flag byte: their count */
#define POSSESSED_ID(k)     (0xD08 + 8 * (k))       /* flag bytes: who they are */

#define s1st_print_hex      CALLF(FN1ST(0x0600D2B4), void, (u32, s32))    /* eight hex digits into text cells */
#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 slot 1 */

void possessed_fall(void);
void wake_fallen(void);
s32 possessed_pick(s16 *out);
void possessed_sort(s16 *list, s16 n);

/* debug (flag 0x11E): a hex value at text cell (10, row), then 10 frames */
#define DEBUG_HEX(v, row) do { \
        if (x002_flag_test(0x11E)) { \
            s1st_print_hex(v, s1st_text_cell_addr(10, row)); \
            s1st_wait_frames(10); \
        } \
    } while (0)

/* header slot 6, after a unit's action: after flag 0x250, once (0x300), monster 0x80 speaks of the possessed */
ORIG(0x0605E224) s32 hdr_after_action(void)
{
    if (x002_flag_test(0x250) && !x002_flag_test(0x300)) {
        x002_flag_set(0x300);
        possessed_fall();
    }
    return 0;
}

/* header slot 8, a unit down: the fallen possessed wake; the boss down leaves the field; a defeated monster may ask
 * to join */
ORIG(0x0605E26C) s32 hdr_unit_down(s32 unit)
{
    wake_fallen();
    if (MEMS16(x002_get_unit_record(0x80) + 0x82) <= 0 && ((u8 *)x002_get_unit_record(0x80))[0x99])
        ((u8 *)x002_get_unit_record(0x80))[0x99] = 0;
    sc_join_ask(unit);
    return 0;
}

/* header slot 9: characters 0-19 but 7 lose +0x96, +0x97 */
ORIG(0x0605E2C8) s32 hdr_9(void)
{
    s16 k;
    u8 *rec;

    for (k = 0; k <= 19; k++) {
        if (k == 7)
            continue;
        rec = (u8 *)x002_get_unit_record(k);
        rec[0x96] = 0;
        rec[0x97] = 0;
    }
    return 0;
}

/* header slot 14: message 0x9B6 */
ORIG(0x0605E320) s32 hdr_14(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x9B6;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 16: flags 0x281-0x284 */
ORIG(0x0605E360) s32 hdr_16(void)
{
    x002_flag_set(0x281);
    x002_flag_set(0x282);
    x002_flag_set(0x283);
    x002_flag_set(0x284);
    return 0;
}

/* monster 0x80 turns to unit 7 and speaks: of the possessed still standing (0x985, none of characters 0-19 placed
 * (+0x97 = 1) is down and off the field) or of those fallen (0x989) */
ORIG(0x0605E39C) void possessed_fall(void)
{
    s32 k, n = 0, z;
    u8 *rec;

    for (k = 0; k <= 19; k++) {
        rec = (u8 *)x002_get_unit_record(k);
        if (rec[0x97] == 1 && rec[0x98] == 0 && MEM16(rec + 0x82) == 0)
            n++;
    }
    x002_cutscene_begin();
    x022_actor_turn_toward(0x80, 7);
    if (n < 1) {
        SAY_MSG = 0x985;
        x022_say_face(0x80, 0x80, 0xD0);
        CAM_YAW = 0x6000;
        z = MEM32(x022_actor_get(0x80) + 20) & 0xFFFF0000;
        x022_camera_move(MEM32(x022_actor_get(0x80) + 12) & 0xFFFF0000, -1, z, 1);
        x022_camera_wait();
        x022_actor_boing(0x80, 1);
        x022_actor_wait_script(0x80);
        x022_say_face(0x80, 0x80, 0xD0);
        x022_wait(20);
        x022_actor_boing(0x80, 2);
        x022_actor_wait_script(0x80);
        x022_say_face(0x80, 0x80, 0xD0);
        x022_wait(10);
        x022_actor_boing(0x80, 1);
        x022_actor_wait_script(0x80);
        x022_say_face(0x80, 0x80, 0xD0);
    } else {
        SAY_MSG = 0x989;
        x022_say_face(0x80, 0x80, 0xD0);
        CAM_YAW = 0x8000;
        z = MEM32(x022_actor_get(0x80) + 20) & 0xFFFF0000;
        x022_camera_move(MEM32(x022_actor_get(0x80) + 12) & 0xFFFF0000, -1, z, 1);
        x022_camera_wait();
        x022_actor_boing(0x80, 1);
        x022_actor_wait_script(0x80);
        x022_say_face(0x80, 0x80, 0xD0);
        x022_actor_boing(0x80, 2);
        x022_actor_wait_script(0x80);
        x022_say_face(0x80, 0x80, 0xD0);
        x022_actor_boing(0x80, 1);
        x022_actor_wait_script(0x80);
        x022_say_face(0x80, 0x80, 0xD0);
    }
    x002_cutscene_end();
}

/* each of the 16 possessed down on the field wakes: the camera on it, it jumps and speaks (0x98D + its offset), it
 * leaves the field with its effect */
ORIG(0x0605E560) void wake_fallen(void)
{
    s32 i, u, msg;
    u8 *o, *rec;

    for (i = 0; i <= 31; i += 2) {
        u = WAKE_LIST[i];
        o = x007_unit_obj(u);
        rec = (u8 *)x002_get_unit_record(u);
        msg = WAKE_LIST[i + 1] + 0x98D;
        if (!rec[0x98] || MEM16(rec + 0x82))
            continue;
        x002_cutscene_begin();
        SAY_MSG = msg;
        x022_camera_move(MEM32(o + 12) & 0xFFFF0000, -1, MEM32(o + 20) & 0xFFFF0000, 1);
        x022_camera_wait();
        x022_actor_boing(u, 3);
        x022_say(u, 0x80);
        x022_actor_wait_script(u);
        rec[0x98] = 0;
        sc_unit_effect(u);
        x002_cutscene_end();
    }
}

/* header slot 27 (after deployment): every monster's +8 cleared (-1); the possessed (kept in the flag bytes, after
 * monsters 1-3) give their places to TAKERS (sc_unit_take_place). 1 */
ORIG(0x0605FBF4) s32 hook_deployed(void)
{
    s16 list[60], k, n;

    for (k = 0; k <= 59; k++)
        ((u8 *)x002_get_unit_record(k + 0x80))[8] = 0xFF;
    list[0] = 1;
    list[1] = 2;
    list[2] = 3;
    n = x002_flagbyte_get(POSSESSED_COUNT);
    DEBUG_HEX(n, 11);
    for (k = 0; k < n; k++)
        list[3 + k] = x002_flagbyte_get(POSSESSED_ID(k));
    n += 3;
    for (k = 0; k < n && k <= 10; k++)
        sc_unit_take_place(list[k], TAKERS[k]);
    return 1;
}

/* header slot 42 (the scene's own units for X007's list): units 1-3, then up to eight possessed (the first time
 * picked from the force by possessed_pick, leaving out units 1-3, 10, 19 and 0, sorted; flag 0x245 then and the
 * flag bytes keep them), then 0x10BD when there is room; their count */
ORIG(0x0605FECC) __attribute__((optimize("no-bit-tests"))) s32 hook_units(s16 *out)
{
    s16 list[60], cand[60], n, m, k, c;

    out[0] = 1;
    out[1] = 2;
    out[2] = 3;
    if (x002_flag_test(0x245)) {
        n = x002_flagbyte_get(POSSESSED_COUNT);
        for (k = 0; k < n; k++)
            out[3 + k] = x002_flagbyte_get(POSSESSED_ID(k));
        if (k <= 7)
            out[3 + k++] = 0x10BD;
        return k + 3;
    }
    n = possessed_pick(cand);
    for (k = 0, m = 0; k < n; k++) {
        c = cand[k];
        if ((u16)(c - 1) <= 1 || c == 3 || c == 10 || c == 19 || c == 0)
            continue;
        list[m++] = c;
    }
    DEBUG_HEX(m, 11);
    possessed_sort(list, m);
    for (k = 0; k < m && k <= 7; k++) {
        out[3 + k] = list[k];
        x002_flagbyte_set(POSSESSED_ID(k), (u8)list[k]);
    }
    x002_flagbyte_set(POSSESSED_COUNT, (u8)k);
    if (k <= 7)
        out[3 + k++] = 0x10BD;
    DEBUG_HEX(k, 10);
    x002_flag_set(0x245);
    return k + 3;
}

/* the force's members 0-19 whose nibble (k x 4) is 1 into out; their count */
ORIG(0x060600A4) s32 possessed_pick(s16 *out)
{
    s16 k, n = 0;

    for (k = 0; k <= 19; k++)
        if ((x002_force_nibble_get(k << 2) & 7) == 1)
            out[n++] = k;
    DEBUG_HEX(n, 10);
    return n;
}

/* the list sorted by (record +20 + +21) / 2 plus a random 0-99 */
ORIG(0x06060124) void possessed_sort(s16 *list, s16 n)
{
    s16 key[60], k;
    u8 *rec;
    s32 r;

    for (k = 0; k < n; k++) {
        rec = (u8 *)x002_get_unit_record(list[k]);
        r = s1st_rand_n(100);
        key[k] = ((rec[20] + rec[21]) >> 1) + r;
    }
    sc_sort3(n, list, 0, key, 0);
}
