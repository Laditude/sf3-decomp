/* Scene library, batch scn_03: functions X1BTL305-X1BTL307 share with one or a few other scene files (X1BTLAHL,
 * X1DIDO00, X1DORA, X1FED83, X1BTL87, X1BTL317, X1BTL312/313/319): a spark effect, the lava pool's colour ramps and
 * masks, the light's drift with the camera, the map's set-up for the ruins, a path follower for flying actors, the
 * line colours' Gouraud table, a region test and two flag resets. */
#include "scene.h"

#define k03_new_obj         CALLF(0x0603C918, u8 *, (s32, s32, s32, s32))   /* X005 2: an object (sprite, x, y, z) */
#define k03_obj_script      CALLF(0x0603C93C, void, (u8 *, u32))    /* X005 5 */
#define k03_obj_goto        CALLF(0x0603C930, void, (u8 *, s32, s32, s32))   /* X005 4 */
#define k03_divfx           CALLF(FN1ST(0x06005530), s32, (s32, s32))      /* slDivFX: (b << 16) / a */
#define k03_mulfx           CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))
#define k03_mtx_push        CALLF(0x06015620, void, (void))
#define k03_mtx_pop         CALLF(0x06015650, void, (void))
#define k03_mtx_unit        CALLF(0x0601568A, void, (s32))
#define k03_rot_y           CALLF(0x06009ADC, void, (s32))
#define k03_calc_point      CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))
#define k03_light_rec       CALLF(0x06043E5C, u8 *, (void))         /* X006 29 */
#define k03_light_vector    CALLF(0x06043E44, void, (s32, s32, s32))   /* X006 27 */
#define k03_map_hooks       CALLF(0x06043D24, void, (u32))          /* X006 3: the map's draw hooks */
#define k03_map_state       CALLF(0x06043DD8, s32, (void))          /* X006 19 */
#define k03_sys_09D0C       CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define k03_sys_0CD5C       CALLF(FN1ST(0x0600CD5C), void, (s32))
#define k03_sys_0DEC0       CALLF(FN1ST(0x0600DEC0), void, (u32))
#define k03_sys_0E590       CALLF(FN1ST(0x0600E590), void, (s32))
#define k03_sys_byte        CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define k03_slot_free       CALLF(FN1ST(0x06013C38), s32, (void))          /* the first free VDP1 texture slot */
#define k03_slot_set        CALLF(FN1ST(0x06013A80), u32, (s32, s32, s32, s32, u32, s32))  /* (i, w, h, shift, src, kind) */
#define k03_gouraud_fill    CALLF(0x060135AC, void, (s32, u16 *))
#define k03_task_add        CALLF(FN1ST(0x06010C64), s32, (u32, s32))
#define k03_region_check    CALLF(0x0607018C, s32, (s32, s16 *, s16 *, s16 *, s16 *))   /* X012 33 */

LIBSYM(X1BTL305, 0x06063BD4) extern u32 sc_spark_script[];          /* the spark's X005 script */
LIBSYM(X1BTL305, 0x0606540C) extern u16 sc_lava_ramp[3][128];       /* three colour ramps */
LIBSYM(X1BTL305, 0x06066CD8) extern u16 *sc_lava_mask_a;            /* two 32 x 32 masks (texture slots) */
LIBSYM(X1BTL305, 0x06066CDC) extern u16 *sc_lava_mask_b;
LIBSYM(X1BTL306, 0x06062F18) extern s32 sc_light_base_x;            /* the light's place without the drift */
LIBSYM(X1BTL306, 0x06062F1C) extern s32 sc_light_base_y;
LIBSYM(X1BTL306, 0x06062F20) extern s32 sc_light_base_z;
LIBSYM(X1BTL306, 0x06062F24) extern s32 sc_drift_x;                 /* the drift, back to 0 past 0x200 units */
LIBSYM(X1BTL306, 0x06062F28) extern s32 sc_drift_y;
LIBSYM(X1BTL306, 0x06062F2C) extern s32 sc_drift_z;
LIBSYM(X1BTL306, 0x06066E58) extern u8 *sc_map_header;
LIBSYM(X1BTL306, 0x06066E54) extern u8 *sc_k03_props;
LIBSYM(X1BTL306, 0x06066E50) extern s16 sc_k03_props_n;
LIBSYM(X1BTL306, 0x06062C70) extern SceneList sc_ruins_lists_a[];   /* front 3's object lists */
LIBSYM(X1BTL306, 0x06062C84) extern SceneList sc_ruins_lists_b[];   /* front 4's */
LIBSYM(X1BTL306, 0x06062F30) extern u32 sc_ruins_hooks[];
LIBSYM(X1BTL306, 0x060602E8) extern void sc_mobjs_init(void);
LIBSYM(X1BTL306, 0x06060368) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL306, 0x06060AB8) extern void sc_palette_shift(s32 dr, s32 dg, s32 db);
LIBSYM(X1BTL306, 0x0606129C) extern void sc_line_colours_init(void);
LIBSYM(X1BTL306, 0x06062F5C) extern s32 sc_path_seg;                /* the path step's segment (from 1) */
LIBSYM(X1BTL306, 0x06062F60) extern s32 sc_path_step_k;             /* its step within the segment */
LIBSYM(X1BTL306, 0x06065750) extern s32 sc_path_pos[3];             /* the point it is at */
LIBSYM(X1BTL306, 0x06065760) extern s32 sc_path_from[3];            /* the segment's ends */
LIBSYM(X1BTL306, 0x0606576C) extern s32 sc_path_to[3];
LIBSYM(X1BTL306, 0x06065778) extern s32 sc_path_t;                  /* 16.16 along the segment */
LIBSYM(X1BTL306, 0x0606577C) extern s32 sc_path_dt;
LIBSYM(X1BTL306, 0x06065780) extern s32 sc_path_n;                  /* steps a segment */
LIBSYM(X1BTL306, 0x06065784) extern s32 sc_path_gain;
LIBSYM(X1BTL306, 0x06060B54) extern s32 sc_path_step(s32 *pts, s32 n, s32 kind, s32 *out);
LIBSYM(X1BTL306, 0x06067560) extern u8 LC[];
LIBSYM(X1BTL306, 0x06067690) extern u32 sc_line_colours_to;
LIBSYM(X1BTL306, 0x060675E8) extern u16 sc_line_colours_68[];      /* sc_line_colours + 68 ... + 124 */
LIBSYM(X1BTL306, 0x060675F0) extern u16 sc_line_colours_72[];
LIBSYM(X1BTL306, 0x060675F8) extern u16 sc_line_colours_76[];
LIBSYM(X1BTL306, 0x06067600) extern u16 sc_line_colours_80[];
LIBSYM(X1BTL306, 0x06067608) extern u16 sc_line_colours_84[];
LIBSYM(X1BTL306, 0x06067610) extern u16 sc_line_colours_88[];
LIBSYM(X1BTL306, 0x06067618) extern u16 sc_line_colours_92[];
LIBSYM(X1BTL306, 0x06067620) extern u16 sc_line_colours_96[];
LIBSYM(X1BTL306, 0x06067628) extern u16 sc_line_colours_100[];
LIBSYM(X1BTL306, 0x06067630) extern u16 sc_line_colours_104[];
LIBSYM(X1BTL306, 0x06067638) extern u16 sc_line_colours_108[];
LIBSYM(X1BTL306, 0x06067640) extern u16 sc_line_colours_112[];
LIBSYM(X1BTL306, 0x06067648) extern u16 sc_line_colours_116[];
LIBSYM(X1BTL306, 0x06067650) extern u16 sc_line_colours_120[];
LIBSYM(X1BTL306, 0x06067658) extern u16 sc_line_colours_124[];
LIBSYM(X1BTL306, 0x0606126C) extern void sc_line_colours_upload(void);
LIBSYM(X1BTL306, 0x06065788) extern u16 sc_ruins_ramp[128];        /* a grey-blue ramp */
LIBSYM(X1BTL307, 0x06064BD8) extern u8 *sc_map_header;
LIBSYM(X1BTL307, 0x06064BD4) extern u8 *sc_k03_props;
LIBSYM(X1BTL307, 0x06064BD0) extern s16 sc_k03_props_n;
LIBSYM(X1BTL307, 0x06063314) extern SceneList sc_btl307_lists[];
LIBSYM(X1BTL307, 0x06063334) extern u32 sc_btl307_hooks[];
LIBSYM(X1BTL307, 0x060603E4) extern void sc_mobjs_init(void);
LIBSYM(X1BTL307, 0x06060464) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL307, 0x06060C80) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BTL307, 0x060610CC) extern void sc_light_fetch(void);
LIBSYM(X1BTL307, 0x06060B84) extern void sc_wave_make(s32 amp, s32 n);

#define K03_MAX31(v)          ((v) > 31 ? 31 : (v))
#define K03_CLAMP31(v)        ((v) > 31 ? 31 : (v) < 0 ? 0 : (v))
#define NO_DEST             0x80000000
#define LC                  ((u16 *)sc_line_colours)

/* a spark effect object (sprite 0x118C) at (x, y, z) */
LIB(X1BTL305, 0x06060114) void sc_spark_fx(s32 x, s32 y, s32 z)
{
    u8 *o = k03_new_obj(0x118C, x, y, z);

    if (o) {
        o[0x5D] = 0;
        o[0x62] |= 2;
        o[0x5C] |= 0x40;
        *(s32 *)(o + 28) = 0xCCCC;
        *(s32 *)(o + 32) = 0xCCCC;
        k03_obj_script(o, (u32)sc_spark_script);
    }
}

/* the lava's three colour ramps of 128 (RGB555 with bit 15): a warm ramp, a pulsing one from 72 on, a dark one from
 * 64 on */
LIB(X1BTL305, 0x06062BA8) void sc_lava_ramps(void)
{
    s32 k, i, d, r, g, b;
    u16 c;

    for (k = 0; k <= 2; k++)
        for (i = 0; i <= 127; i++) {
            if (k == 0) {
                r = K03_MAX31(i / 4 + 15);
                b = K03_MAX31((i / 4 + 3) / 2);
                g = K03_MAX31(i / 3 + 8);
            } else if (k == 1) {
                d = i - 72;
                if (d < 0) {
                    c = 0;
                    goto store;
                }
                if (d <= 49 && !(d & 4))
                    d = i - 80;
                r = K03_CLAMP31(d / 4 - 8);
                b = K03_CLAMP31(d / 4 - 8);
                g = K03_CLAMP31(d / 2 + (d & 1) - 8);
            } else {
                d = i - 64;
                if (d < 0)
                    d = 0;
                b = d / 6;
                g = K03_MAX31((d + 4) / 3);
                r = K03_MAX31(d / 4);
            }
            c = (r & 31) << 10 | (g & 31) << 5 | (b & 31) | 0x8000;
        store:
            sc_lava_ramp[k][i] = c;
        }
}

/* the two 32 x 32 masks: a's cells right of the falling diagonal set, b's left of the rising one */
LIB(X1BTL305, 0x06062DCC) void sc_lava_masks(void)
{
    s32 y, x;

    for (y = 0; y <= 31; y++)
        for (x = 0; x <= 31; x++)
            sc_lava_mask_a[y * 32 + x] = x >= 31 - y ? 0xFFFF : 0;
    for (y = 0; y <= 31; y++)
        for (x = 0; x <= 31; x++)
            sc_lava_mask_b[y * 32 + x] = x >= y + 1 ? 0 : 0xFFFF;
}

/* the light drifts with the camera's yaw (a unit step turned by it each frame), back to its place past 0x200 */
LIB(X1BTL306, 0x06060730) void sc_light_drift(void)
{
    s32 v[3];
    s32 z, y, x;

    k03_light_rec();
    k03_mtx_push();
    k03_mtx_unit(0);
    k03_rot_y((s16)(*(s16 *)(MEM32(0x0603CA20) + 2) + 0x2000));
    k03_calc_point(0, 0, 0x10000, v);
    k03_mtx_pop();
    sc_drift_z = z = sc_drift_z + v[0];
    sc_drift_y = y = sc_drift_y + v[2];
    sc_drift_x = x = sc_drift_x + v[1];
    if ((z < 0 ? -z : z) > 0x2000000)
        sc_drift_z = 0;
    if ((y < 0 ? -y : y) > 0x2000000)
        sc_drift_y = 0;
    if ((x < 0 ? -x : x) > 0x2000000)
        sc_drift_x = 0;
    k03_light_vector(sc_light_base_z + sc_drift_z, sc_light_base_y + sc_drift_y, sc_light_base_x + sc_drift_x);
}

/* the ruins' map set up: the scenery table, the model objects, front 4's lists; on front 3 its lists, the sky's
 * settings, the light, the palette darkened, the draw hooks and the line colours */
LIB(X1BTL306, 0x06060824) void sc_ruins_map(void)
{
    u8 *h = **(u8 ***)0x00290000;
    u8 *l;

    sc_map_header = h;
    if ((*h & 2) && !(*h & 0x80)) {
        sc_k03_props = (u8 *)0x060A000C;
        sc_k03_props_n = MEMS16(0x060A0008);
    } else {
        sc_k03_props = (u8 *)0x0029210C;
        sc_k03_props_n = MEMS16(0x00292108);
    }
    sc_mobjs_init();
    if (*(u8 *)(MEM32(0x0602A054) + 0x101) == 4) {
        sc_lists_start(sc_ruins_lists_b);
        return;
    }
    sc_lists_start(sc_ruins_lists_a);
    k03_sys_0CD5C(16);
    k03_sys_09D0C(5, 3);
    k03_sys_0DEC0(16);
    k03_sys_0E590(82);
    k03_sys_byte(5, 19);
    l = k03_light_rec();
    *(s16 *)(l + 12) = -40;
    *(s32 *)(l + 8) = 0x2000000;
    *(s32 *)(l + 4) = 0xFF900000;
    *(s32 *)l = 0xFF5C0000;
    sc_palette_shift(-5, -6, 7);
    k03_map_hooks((u32)sc_ruins_hooks);
    sc_line_colours_init();
}

/* the frame task: a system setting by the map's state */
LIB(X1BTL306, 0x06060B28) void sc_ruins_frame(void)
{
    if ((s8)k03_map_state() == 1)
        k03_sys_09D0C(5, 1);
    else
        k03_sys_09D0C(5, 3);
}

/* the next point of a path of n points (x, y, z) into out, eased towards each segment's end; the first call sets the
 * pace by kind (steps a segment and gain); 1 (out the last point, the path reset) at its end */
LIB(X1BTL306, 0x06060B54) s32 sc_path_step(s32 *pts, s32 n, s32 kind, s32 *out)
{
    s32 *p;

    if (sc_path_seg >= n - 1) {
        p = pts + n * 3;
        out[0] = p[-3];
        out[1] = p[-2];
        out[2] = p[-1];
        sc_path_seg = 0;
        sc_path_step_k = 0;
        return 1;
    }
    if (sc_path_seg == 0 && sc_path_step_k == 0) {
        switch (kind) {
        case 12: sc_path_gain = 1; sc_path_n = 2; break;
        case 14: sc_path_gain = 1; sc_path_n = 4; break;
        case 18: sc_path_gain = 1; sc_path_n = 8; break;
        case 24: sc_path_gain = 2; sc_path_n = 4; break;
        case 28: sc_path_gain = 2; sc_path_n = 8; break;
        case 216: sc_path_gain = 2; sc_path_n = 16; break;
        case 34: sc_path_gain = 3; sc_path_n = 4; break;
        case 48: sc_path_gain = 4; sc_path_n = 8; break;
        case 416: sc_path_gain = 4; sc_path_n = 16; break;
        }
        sc_path_dt = k03_divfx(sc_path_n << 16, 0x10000);
        sc_path_pos[0] = pts[0];
        sc_path_pos[1] = pts[1];
        sc_path_pos[2] = pts[2];
        sc_path_seg = 1;
    }
    if (sc_path_step_k == 0) {
        p = pts + sc_path_seg * 3;
        sc_path_from[0] = p[0];
        sc_path_from[1] = p[1];
        sc_path_from[2] = p[2];
        sc_path_to[0] = p[3];
        sc_path_to[1] = p[4];
        sc_path_to[2] = p[5];
        sc_path_t = 0;
    }
#define EASE(k) sc_path_pos[k] += k03_mulfx(k03_divfx(sc_path_n << 16, sc_path_from[k]                      \
                    + k03_mulfx(sc_path_to[k] - sc_path_from[k], sc_path_t) - sc_path_pos[k]), sc_path_gain << 16)
    EASE(0);
    EASE(1);
    EASE(2);
#undef EASE
    sc_path_t += sc_path_dt;
    out[0] = sc_path_pos[0];
    out[1] = sc_path_pos[1];
    out[2] = sc_path_pos[2];
    if (++sc_path_step_k >= sc_path_n) {
        sc_path_step_k = 0;
        sc_path_seg++;
    }
    return 0;
}

/* an object flown along a path (sc_path_step), each point waited for; one that keeps its height (+0x5D set) moves
 * in x and z only */
#define FOLLOW_TO(o, out) do {                                                                          \
        k03_obj_goto(o, out[0], (o)[0x5D] ? *(s32 *)((o) + 16) : out[1], out[2]);                      \
        while ((o)[0x5D] ? (*(s32 *)((o) + 60) != NO_DEST || *(s32 *)((o) + 68) != NO_DEST)             \
                         : (*(s32 *)((o) + 60) != NO_DEST || *(s32 *)((o) + 64) != NO_DEST              \
                            || *(s32 *)((o) + 68) != NO_DEST))                                          \
            s1st_wait_frames(1);                                                                        \
    } while (0)
LIB(X1BTL306, 0x06060DF8) void sc_obj_fly_path(u8 *o, s32 *pts, s32 n, s32 kind)
{
    s32 out[3];

    if (!o)
        return;
    while (!sc_path_step(pts, n, kind, out))
        FOLLOW_TO(o, out);
    FOLLOW_TO(o, out);
}

/* the line colours: a 16 x 16 texture slot from 0x060B0000, then 32 rows of four Gouraud colours, and the frame
 * task that uploads them */
LIB(X1BTL306, 0x0606129C) void sc_line_colours_init(void)
{
    s32 k;

    sc_line_colours_to = k03_slot_set(k03_slot_free(), 16, 16, 2, 0x060B0000, 0);
    k03_gouraud_fill(0x4210, LC);
    for (k = 0; k <= 3; k++) {
        LC[k] = 0x2108;
        LC[4 + k] = 0x2108;
        LC[8 + k] = 0x2529;
        LC[12 + k] = 0x2529;
        LC[16 + k] = 0x294A;
        LC[20 + k] = 0x294A;
        LC[24 + k] = 0x2D6B;
        LC[28 + k] = 0x2D6B;
        LC[32 + k] = 0x318C;
        LC[36 + k] = 0x318C;
        LC[40 + k] = 0x35AD;
        LC[44 + k] = 0x35AD;
        LC[48 + k] = 0x39CE;
        LC[52 + k] = 0x39CE;
        LC[56 + k] = 0x3DEF;
        LC[60 + k] = 0x3DEF;
        LC[64 + k] = 0x4210;
        sc_line_colours_68[k] = 0x4210;
        sc_line_colours_72[k] = 0x4631;
        sc_line_colours_76[k] = 0x4631;
        sc_line_colours_80[k] = 0x4A52;
        sc_line_colours_84[k] = 0x4A52;
        sc_line_colours_88[k] = 0x31AB;
        sc_line_colours_92[k] = 0x318C;
        sc_line_colours_96[k] = 0x5294;
        sc_line_colours_100[k] = 0x31CC;
        sc_line_colours_104[k] = 0x4631;
        sc_line_colours_108[k] = 0x4652;
        sc_line_colours_112[k] = 0x5AD6;
        sc_line_colours_116[k] = 0x4E53;
        sc_line_colours_120[k] = 0x5EF7;
        sc_line_colours_124[k] = 0x5695;
    }
    k03_task_add((u32)sc_line_colours_upload, 10);
}

/* 1 when region k (X012 33) holds an ally of the force other than unit */
LIB(X1BTL306, 0x06061B70) s32 sc_region_has_other(s16 region, s16 unit)
{
    s16 ally[74], other[74];
    s16 na, no;
    s32 i;

    na = 0;
    no = 0;
    if ((s16)k03_region_check(region, ally, &na, other, &no) != 1)
        return 0;
    for (i = 0; i < na; i = (s16)(i + 1))
        if (ally[i] != unit)
            return 1;
    return 0;
}

/* a colour ramp of 128 (RGB555 with bit 15), every even entry two steps darker */
LIB(X1BTL306, 0x06062318) void sc_ruins_ramp_make(void)
{
    s32 i, r, g, b;

    for (i = 0; i <= 127; i++) {
        r = K03_MAX31(i / 4 + 11);
        b = K03_MAX31(i / 4 + 3);
        g = K03_MAX31(i / 4 + 6);
        if (!(i & 1)) {
            r -= 2;
            b -= 2;
            g -= 2;
        }
        sc_ruins_ramp[i] = (r & 31) << 10 | (g & 31) << 5 | (b & 31) | 0x8000;
    }
}

/* battle 7's map set up: the scenery table, the model objects and lists, the scenery tags, the light, the draw hooks
 * and the wave (amplitude 0x83) */
LIB(X1BTL307, 0x06060A8C) void sc_btl307_map(void)
{
    u8 *h = **(u8 ***)0x00290000;

    sc_map_header = h;
    if ((*h & 2) && !(*h & 0x80)) {
        sc_k03_props = (u8 *)0x060A000C;
        sc_k03_props_n = MEMS16(0x060A0008);
    } else {
        sc_k03_props = (u8 *)0x0029210C;
        sc_k03_props_n = MEMS16(0x00292108);
    }
    sc_mobjs_init();
    sc_lists_start(sc_btl307_lists);
    sc_scenery_tags((s8)*(s16 *)(*(u8 **)(sc_map_header + 12) + 12));
    sc_light_fetch();
    k03_map_hooks((u32)sc_btl307_hooks);
    sc_wave_make(0x83, 0x100000);
}

/* stub: flag 0x139 set, 0x13A and 0x135 cleared; 1 */
LIB(X1BTL307, 0x060625EC) s32 sc_flags_139(void)
{
    x002_flag_set(0x139);
    x002_flag_clear(0x13A);
    x002_flag_clear(0x135);
    return 1;
}
