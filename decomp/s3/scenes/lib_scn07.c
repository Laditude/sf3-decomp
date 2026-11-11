/* Functions two scene files share (or three, sc_cos_bob), from batch scn_07 (X1BTL326-334): each written from its
 * first file's copy, linked into the partner's at its own addresses (tools/decomp/scenes.py).
 *
 * X1BTL326 and X1REMOTE: the scene's set-up (the map's header and scenery records kept, the objects, X006's hooks,
 * the wave, the palette), the light bobbing, the line scroll's sweep and the falling sparks' start. X1BTL328 and
 * X1KUNIEI: the set-up, the camera's drift and a cannon shot; X1BTL328 and X1LEMON: every unit's battle state
 * reset. X1BTL331/332 and X1BTL337: AI and placement hooks. */
#include "scene.h"

#define S7_GS               ((u8 *)MEM32(0x0602A054))   /* the game state: +0x18 the battle, +0x101 the front */
#define S7_MPD_HEADER       MEM32(0x00290000)           /* the streamed map's header */
#define S7_MPD_TILES        0x0029210C                  /* its scenery records, in place */
#define S7_MPD_TILE_COUNT   MEMS16(0x00292108)
#define S7_MPD_TILES_COPY   0x060A000C                  /* the copy a streaming map uses */
#define S7_MPD_TILE_COUNT_COPY MEMS16(0x060A0008)

#define s7_cos              CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's slCos */
#define s7_sin              CALLF(FN1ST(0x06005804), s32, (s32))          /* SGL's slSin */
#define s7_divfx            CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX */
#define s7_mulfx            CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s7_09D0C            CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define s7_A234             CALLF(0x0600A234, void, (s32, s32))
#define s7_D108             CALLF(FN1ST(0x0600D108), void, (s32, s32))
#define s7_DEC0             CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s7_E590             CALLF(FN1ST(0x0600E590), void, (s32))
#define s7_set_sys_byte     CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define s7_task_add         CALLF(FN1ST(0x06010C64), s32, (void (*)(void), s32))
#define s7_set_hooks        CALLF(0x06043D24, void, (const void *))    /* X006 export 3 */
#define s7_light_set_vec    CALLF(0x06043E44, void, (s32, s32, s32))   /* X006 export 27 */
#define s7_unit_record      CALLF(0x0602A084, u8 *, (s32))
#define s7_unit_recalc      CALLF(0x0602A1B0, s32, (s32))

/* the map's header kept, its scenery records' address and count (the copy at 0x060A0000 when the header has bit 1
 * without bit 7, else in place) */
#define S7_MAP_HEADER_KEEP(hdr, tiles, count) do { \
        u8 *h_ = *(u8 **)S7_MPD_HEADER; \
        (hdr) = h_; \
        if ((*h_ & 2) && !(*h_ & 0x80)) { \
            (tiles) = (u8 *)S7_MPD_TILES_COPY; \
            (count) = S7_MPD_TILE_COUNT_COPY; \
        } else { \
            (tiles) = (u8 *)S7_MPD_TILES; \
            (count) = S7_MPD_TILE_COUNT; \
        } \
    } while (0)

/* ---- X1BTL326 and X1BTL329 ---------------------------------------------------------------------------------- */
LIBSYM(X1BTL326, 0x0605ECA0) extern void sc_talk_cut(void);      /* the scene's: its cutscene */

/* header slot 17: on 1 the scene's cutscene (and 1), else 0 */
LIB(X1BTL326, 0x0605E754) s32 sc_slot17_cut(s32 k)
{
    if (k != 1)
        return 0;
    sc_talk_cut();
    return 1;
}

/* ---- X1BTL326 and X1REMOTE ---------------------------------------------------------------------------------- */
LIBSYM(X1BTL326, 0x0605F238) extern void sc_sparks_task(void);   /* the scene's: the sparks moved and drawn */
LIBSYM(X1BTL326, 0x06064C20) extern u8 sc_sparks28[];              /* 80 sparks of 28 bytes (+24 s8 life, -1 free) */
LIBSYM(X1BTL326, 0x060654E0) extern s8 sc_spark_chance;          /* % chance of a new spark */
LIBSYM(X1BTL326, 0x060654E8) extern s8 sc_spark_state;           /* 1 spawning, -1 stopped */
LIBSYM(X1BTL326, 0x06065500) extern s32 sc_spark_corners[8];     /* a spark's 4 corners (x, z) */
LIBSYM(X1BTL326, 0x060629B0) extern s16 sc_bob_t;                /* sc_light_bob's frame */
LIBSYM(X1BTL326, 0x060629B4) extern s32 sc_bob_z;                /* the light's drifting x and z */
LIBSYM(X1BTL326, 0x060629B8) extern s32 sc_bob_x;
LIBSYM(X1BTL326, 0x06064B9C) extern s32 sc_bob_v;                /* the bob (16.16, 0-2) */
LIBSYM(X1BTL326, 0x06066334) extern u8 *sc_map_header;           /* the map's header (MPD) */
LIBSYM(X1BTL326, 0x06065720) extern s16 sc_tile_count;           /* the map's scenery records (the scene's copy) */
LIBSYM(X1BTL326, 0x06065724) extern u8 *sc_tiles;
LIBSYM(X1BTL326, 0x0606299C) extern SceneList sc_lists_326[];    /* the scene's object lists */
LIBSYM(X1BTL326, 0x060629BC) extern const u8 sc_hooks_326[];     /* X006's hooks */
LIBSYM(X1BTL326, 0x06066330) extern u8 sc_sweep_mode;            /* sc_pulse_step's speed (0-3) */
LIBSYM(X1BTL326, 0x060629D4) extern s32 sc_sweep_x;              /* the line scroll's offsets (16.16) */
LIBSYM(X1BTL326, 0x060629D8) extern s32 sc_sweep_y;
LIBSYM(X1BTL326, 0x060629DC) extern s16 sc_sweep_ang;
LIBSYM(X1BTL326, 0x06065730) extern s32 sc_sweep_lines[];        /* 240 lines of {x, y, scale} */
LIBSYM(X1BTL326, 0x0605FA88) extern void sc_palette_shift(s32 dr, s32 dg, s32 db);
LIBSYM(X1BTL326, 0x0605FCD0) extern s32 sc_palette_tint(s32 dr, s32 dg, s32 db);
LIBSYM(X1BTL326, 0x0606065C) extern void sc_mobjs_init(void);
LIBSYM(X1BTL326, 0x060606DC) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BTL326, 0x06060C24) extern void sc_wave_make(s32 amp, s32 n);
LIBSYM(X1BTL326, 0x06060C90) extern void sc_wave_scroll(s32 step);
LIBSYM(X1BTL326, 0x06060D20) extern void sc_scenery_tags(s32 v);

/* the sparks start falling: spawning (1) at a 99 % chance, their corners, all 80 free, their task (priority 0x100) */
LIB(X1BTL326, 0x0605F1B4) s32 sc_sparks_start(void)
{
    s32 k;
    u8 *s;

    sc_spark_state = 1;
    sc_spark_chance = 99;
    sc_spark_corners[0] = -0x20000;
    sc_spark_corners[1] = 0x60000;
    sc_spark_corners[2] = -0xC0000;
    sc_spark_corners[3] = -0x60000;
    sc_spark_corners[4] = 0x60000;
    sc_spark_corners[5] = -0x40000;
    sc_spark_corners[6] = 0x20000;
    sc_spark_corners[7] = 0x60000;
    for (k = 0, s = sc_sparks28; k <= 79; k++, s += 28)
        s[24] = 0xFF;
    return s7_task_add(sc_sparks_task, 0x100);
}

/* each frame: the light bobs (cos over 46 frames) above the map's height (header +78) while drifting in x and z (to
 * 0x200 and back to 0); the wave scrolls */
LIB(X1BTL326, 0x0605F774) void sc_light_bob(void)
{
    s16 t = sc_bob_t;
    s32 v;

    sc_bob_t = t + 1;
    v = s7_mulfx(0x10000, s7_cos((s16)((s16)(t % 46) * 0x590)) + 0x10000);
    sc_bob_v = v;
    s7_light_set_vec(sc_bob_x, ((*(s16 *)(sc_map_header + 78) + 6) << 16) - v / 2, sc_bob_z);
    sc_bob_z += 0x1000;
    sc_bob_x += 0x800;
    if (sc_bob_z > 0x2000000)
        sc_bob_z = 0;
    if (sc_bob_x > 0x2000000)
        sc_bob_x = 0;
    sc_wave_scroll(0x10000);
}

/* the scene set up: the map's header and scenery, the objects, the scenery's tags and the palette shifted by the
 * header's +12 record (+6, +8, +10); X006's hooks, the wave; in battle 0 the map's bit 3 cleared, the display set
 * and the palette tinted; the palette shifted by 2; the sweep at speed 3 */
LIB(X1BTL326, 0x0605F854) void sc_setup_326(void)
{
    u8 *p;

    S7_MAP_HEADER_KEEP(sc_map_header, sc_tiles, sc_tile_count);
    sc_mobjs_init();
    sc_lists_start(sc_lists_326);
    sc_scenery_tags((s8)MEM16(MEM32(sc_map_header + 12) + 12));
    p = (u8 *)MEM32(sc_map_header + 12);
    sc_palette_shift((s8)MEM16(p + 6), (s8)MEM16(p + 8), (s8)MEM16(p + 10));
    s7_set_hooks(sc_hooks_326);
    sc_wave_make(0x418, 0x100000);
    if (*(s16 *)(S7_GS + 0x18) == 0) {
        *sc_map_header &= 0xF7;
        s7_09D0C(1, 3);
        s7_DEC0(0x10000);
        s7_E590(67);
        s7_set_sys_byte(1, 21);
        s7_A234(0, 0);
        s7_D108(1, 14);
        sc_palette_tint(5, -1, 7);
    }
    sc_palette_shift(2, 2, 2);
    sc_sweep_mode = 3;
}

/* each frame (sc_pulse): the line scroll swept by the mode's speed (wrapping), then 240 lines of {x, y, scale}:
 * a curve 1 - sin, with the angle stepping 81 per line */
LIB(X1BTL326, 0x0605FB48) void sc_pulse_step(void)
{
    s32 k, s;
    s32 *l;

    switch (sc_sweep_mode) {
    case 0:
        sc_sweep_x += -0x20000;
        sc_sweep_y += 0xC0000;
        break;
    case 1:
        sc_sweep_x += -0x40000;
        sc_sweep_y += 0x10000;
        break;
    case 2:
        sc_sweep_x += -0x80000;
        sc_sweep_y += 0x10000;
        break;
    case 3:
        sc_sweep_x += -0xC0000;
        sc_sweep_y += 0x10000;
        break;
    }
    if (sc_sweep_y > 0x1FFFFFF)
        sc_sweep_y += -0x2000000;
    if (sc_sweep_x < -0x1000000)
        sc_sweep_x += 0x1000000;
    sc_sweep_ang = 0;
    for (k = 0, l = sc_sweep_lines; k <= 239; k++, l += 3) {
        s = s7_sin(sc_sweep_ang);
        l[0] = (0x10000 - s) * 200 + sc_sweep_y;
        l[1] = (k << 16) + sc_sweep_x;
        s = s7_sin(sc_sweep_ang);
        l[2] = 0x18000 - s7_divfx(0x10000, 0x10000 - s);
        sc_sweep_ang += 81;
    }
}

/* ---- X1BTL331 and X1BTL337 ---------------------------------------------------------------------------------- */
LIBSYM(X1BTL331, 0x06060E60) extern s32 sc_ring_units(s32 unit, s32 x, s32 y, s32 far, s32 near, s16 *out, u8 *range);

/* header slot 29, a targeting override: for reach 9 (else -1, the default) the units 1-3 cells around unit */
LIB(X1BTL331, 0x06060CBC) s32 sc_targets_ring(s32 unit, s32 x, s32 y, s32 h, s32 far, s32 near, s16 *out, u8 *range)
{
    s32 cy;

    unit = (s16)unit;
    if ((s16)far != 9)
        return -1;
    cy = s7_unit_record(unit)[0x7E];
    return (s16)sc_ring_units(unit, s7_unit_record(unit)[0x7C], cy, 3, 1, out, range);
}

/* header slot 30, a spell's area: for area 9 (else -1, the default) the units 1-3 cells around unit 0x80 */
LIB(X1BTL331, 0x06060D20) s32 sc_area_ring(s32 unit, s32 area, s16 *out)
{
    s32 cy;

    if ((s16)area != 9)
        return -1;
    cy = s7_unit_record(0x80)[0x7E];
    return (s16)sc_ring_units(0x80, s7_unit_record(0x80)[0x7C], cy, 3, 1, out, 0);
}

/* ---- X1BTL332 and X1BTL337 ---------------------------------------------------------------------------------- */

/* every monster (0x80-0xBB): +5 set to 0xFF; one on the field loses its held item (+0x4A, +0x4C) and gains 15
 * levels, its record recalculated. Returns 1 (the loop's last test) */
LIB(X1BTL332, 0x06060B10) s32 sc_monsters_boost15(void)
{
    s32 k;
    u8 *rec;

    for (k = 0; k <= 59; k = (s16)(k + 1)) {
        rec = s7_unit_record(k + 0x80);
        rec[5] = 0xFF;
        if (rec[0x99] == 1) {
            *(u16 *)(rec + 0x4A) = 0;
            *(u16 *)(rec + 0x4C) = 0;
            rec[0x13] += 15;
            s7_unit_recalc(k + 0x80);
        }
    }
    return 1;
}

/* ---- X1BTL328 and X1KUNIEI ---------------------------------------------------------------------------------- */
#define s7_camera_shake     CALLF(0x0603CAB0, s32, (s32, s32))     /* X005 export 36 */
#define s7_light            CALLF(0x06043E5C, u8 *, (void))        /* X006 export 29: the light record */
#define s7_mtx_push         CALLF(0x06015620, void, (void))
#define s7_mtx_pop          CALLF(0x06015650, void, (void))
#define s7_mtx_unit_push    CALLF(0x06015676, void, (void))
#define s7_mtx_load         CALLF(FN1ST(0x0600CC60), void, (u8 *))
#define s7_calc_point       CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))
#define s7_translate        CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))
#define s7_rot_x            CALLF(0x06009A64, void, (s32))
#define s7_09D28            CALLF(FN1ST(0x06009D28), void, (void))
#define s7_153F0            CALLF(0x060153F0, void, (void))
#define s7_153D8            CALLF(0x060153D8, void, (void))
#define s7_CD5C             CALLF(FN1ST(0x0600CD5C), void, (s32))
#define S7_SGL_BUSY         MEM8(0x060FFC13)
#define S7_CAM_ANGLES       ((s16 *)MEM32(0x0603CA20))  /* X005 export 24 (data): pitch, yaw, roll */
#define S7_CAMERA_POS       ((s32 *)0x06023AE0)

LIBSYM(X1BTL328, 0x06067968) extern u8 *sc_map_header_328;      /* the map's header (MPD) */
LIBSYM(X1BTL328, 0x06067960) extern s16 sc_tile_count_328;      /* the map's scenery records */
LIBSYM(X1BTL328, 0x06067964) extern u8 *sc_tiles_328;
LIBSYM(X1BTL328, 0x060641D0) extern SceneList sc_lists_fronts[]; /* the object lists on fronts 1 and 2 */
LIBSYM(X1BTL328, 0x060641E4) extern SceneList sc_lists_fort[];  /* on front 3 (or after flag 0xC54) */
LIBSYM(X1BTL328, 0x0606420C) extern const u8 sc_hooks_328[];    /* X006's hooks */
LIBSYM(X1BTL328, 0x060678AC) extern s32 sc_cam_prev[3];         /* the camera's position last frame */
LIBSYM(X1BTL328, 0x0606421C) extern s32 sc_sky_z;               /* the sky's offset (16.16), drifting */
LIBSYM(X1BTL328, 0x06064220) extern s32 sc_sky_y;
LIBSYM(X1BTL328, 0x06064224) extern s32 sc_sky_x;
LIBSYM(X1BTL328, 0x06064228) extern s16 sc_sky_ang;
LIBSYM(X1BTL328, 0x0606422C) extern s32 sc_sky_dx;
LIBSYM(X1BTL328, 0x06061044) extern void sc_nop(void);
LIBSYM(X1BTL328, 0x06061B60) extern void sc_mobjs_init(void);
LIBSYM(X1BTL328, 0x06061BE0) extern void sc_lists_start(SceneList *lists);

/* the cannon's tremor: sound 0x220, 30 frames, the camera shaken, 60 frames */
LIB(X1BTL328, 0x06060408) void sc_cannon_shake(void)
{
    s1st_sound_cmd(0x220);
    x022_wait(30);
    s7_camera_shake(0, 1);
    x022_wait(60);
}

/* the scene set up: the map's header and scenery, the objects (the fortress's lists on front 3 or after flag 0xC54),
 * X006's hooks, the display; the camera's position kept */
LIB(X1BTL328, 0x06060F30) void sc_setup_328(void)
{
    S7_MAP_HEADER_KEEP(sc_map_header_328, sc_tiles_328, sc_tile_count_328);
    sc_mobjs_init();
    if (CALLF(0x0602A090, s32, (s32))(0xC54) || S7_GS[0x101] == 3)
        sc_lists_start(sc_lists_fort);
    else
        sc_lists_start(sc_lists_fronts);
    s7_set_hooks(sc_hooks_328);
    s7_CD5C(0);
    s7_09D0C(5, 3);
    s7_DEC0(16);
    sc_cam_prev[0] = S7_CAMERA_POS[0];
    sc_cam_prev[1] = S7_CAMERA_POS[1];
    sc_cam_prev[2] = S7_CAMERA_POS[2];
}

/* each frame: the sky drawn behind the map (in the light's matrix, moved against the camera's travel), then its
 * offsets drift with the camera's yaw (wrapping at 0x3E000000) and bob (cos), the camera's position kept */
LIB(X1BTL328, 0x06061048) void sc_sky_draw(void)
{
    s32 p[3], s;
    u8 *l;

    l = s7_light();
    s7_mtx_push();
    s7_mtx_load(l + 104);
    s7_calc_point(sc_cam_prev[0], sc_cam_prev[1], sc_cam_prev[2], p);
    s7_mtx_pop();
    sc_sky_dx -= p[0] / 2;
    s7_mtx_unit_push();
    s7_translate(sc_sky_x - (sc_sky_dx + 0xA40000), sc_sky_y + 0xFF900000, sc_sky_z + 0x2000000);
    s7_rot_x(-40);
    s7_09D28();
    s7_153F0();
    while (S7_SGL_BUSY)
        sc_nop();
    s7_153D8();
    s7_mtx_pop();
    sc_sky_x -= s7_mulfx(s7_cos((s16)(S7_CAM_ANGLES[1] - 0x2000)), 0x80000);
    if (sc_sky_x > 0x3E000000)
        sc_sky_x = 0;
    s = s7_mulfx(s7_sin((s16)(S7_CAM_ANGLES[1] - 0x2000)), 0x40000);
    if (s < 0)
        sc_sky_y = sc_sky_y + 0x30000 - s7_mulfx(s7_sin((s16)(S7_CAM_ANGLES[1] - 0x2000)), 0x40000);
    else
        sc_sky_y = s7_mulfx(s7_sin((s16)(S7_CAM_ANGLES[1] - 0x2000)), 0x40000) + sc_sky_y + 0x30000;
    if (sc_sky_y > 0x3E000000)
        sc_sky_y = 0;
    sc_sky_z = s7_cos(sc_sky_ang) << 4;
    sc_sky_ang += 0x100;
    sc_cam_prev[0] = S7_CAMERA_POS[0];
    sc_cam_prev[1] = S7_CAMERA_POS[1];
    sc_cam_prev[2] = S7_CAMERA_POS[2];
}

/* ---- X1BTL328 and X1LEMON ----------------------------------------------------------------------------------- */

/* every member (0-59): one alive back to full HP and MP, the dead at 0; the battle bytes +0x9B-0xA2, +0xA4, +0xA5,
 * +0xA7-0xAB, +0xAD cleared, +0xAF = 0xFF; recalculated */
LIB(X1BTL328, 0x06062808) void sc_units_reset(void)
{
    s32 u;
    u8 *rec;

    for (u = 0; u <= 59; u++) {
        rec = s7_unit_record(u);
        if (*(s16 *)(rec + 0x82) > 0) {
            *(s16 *)(rec + 0x82) = *(s16 *)(rec + 0x10);
            rec[0x84] = rec[0x12];
        } else {
            *(s16 *)(rec + 0x82) = 0;
        }
        rec[0x9B] = 0;
        rec[0x9C] = 0;
        rec[0x9D] = 0;
        rec[0x9E] = 0;
        rec[0x9F] = 0;
        rec[0xA0] = 0;
        rec[0xA1] = 0;
        rec[0xA2] = 0;
        rec[0xA4] = 0;
        rec[0xA7] = 0;
        rec[0xA8] = 0;
        rec[0xA9] = 0;
        rec[0xAA] = 0;
        rec[0xAB] = 0;
        rec[0xAD] = 0;
        rec[0xAF] = 0xFF;
        rec[0xA5] = 0;
        s7_unit_recalc(u);
    }
}

/* ---- X1BTL329 and two other files ------------------------------------------------------------------------- */

/* an object callback: it bobs (+16 = 8 cos(+104) - 0x170 units, +104 moving 0x16C a frame) */
LIB(X1BTL329, 0x0605FFB8) void sc_cos_bob(u8 *o)
{
    *(s32 *)(o + 16) = s7_cos(*(s16 *)(o + 104)) * 8 + (s32)0xFE900000;
    *(s16 *)(o + 104) += 0x16C;
}
