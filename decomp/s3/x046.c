/* X046 (S3 V1.001, base 0x06040000, file 0x1E4, 36,012 bytes): the combat-scene test (debug). X001 runs export 0 with
 * B held at boot (or *(*0x06004F10 + 16) & 15 == 1); X014's debug viewer runs exports 1-3 (the model, action and
 * effect tests, on B, C and A) and its frame task 4-6 (the camera and view on pad 2, the target's marker). The code
 * ends at 0x060432A8, the rest is data (names, the test's tables, character records, a copy of X002's scene table).
 * Seven export slots. It drives X014 through its exports, data exports included (X014's slots 92-132 hold pointers to
 * its variables: SIDE0 / SIDE1 the two sides' model records, ...). */
#include "sf3.h"


#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b (0 for b = 0) */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_15620          CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_15650          CALLF(0x06015650, void, (void))        /* the matrix popped */
#define s1st_CC60           CALLF(FN1ST(0x0600CC60), void, (u32))         /* the matrix loaded */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_15740          CALLF(FN1ST(0x06015740), s32, (u32))          /* a polygon list drawn */
#define s1st_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))       /* the frame callbacks (0x06024340, 20) cleared */
#define s1st_sound          CALLF(FN1ST(0x060128E8), void, (s32))
#define s1st_sound_pump     CALLF(FN1ST(0x0601293C), void, (void))
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_fade_wait      CALLF(FN1ST(0x06014090), void, (void))
#define s1st_fade_black     CALLF(FN1ST(0x0601423C), void, (s32, s32))    /* (mask, frames) */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), void, (s32, u32))    /* a file loaded and waited for (id, address) */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_debug_mark     CALLF(FN1ST(0x060146C4), void, (void))        /* a debug text window (debug mode only) */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_shl            CALLF(0x06020C6C, s32, (s32, s32))     /* r4 << r5 (the original compiler's shift helper) */
#define s1st_load_drop      CALLF(FN1ST(0x06012020), void, (s32))         /* one file's reads dropped */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan) */
#define s1st_isqrt          CALLF(FN1ST(0x0600A6B8), s32, (s32))          /* integer square root */
#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))          /* SGL's slSin */
#define s1st_057E0          CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's slCos */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point (x, y, z) to the screen */
#define s1st_15676          CALLF(0x06015676, void, (void))
#define s1st_16CE6          CALLF(0x06016CE6, void, (u32))
#define s1st_09CC8          CALLF(FN1ST(0x06009CC8), void, (s32 *))        /* the matrix scaled (x, y, z) */
#define s1st_text_cell      CALLF(FN1ST(0x06013C7C), u32, (s32, s32))     /* the debug text layer's cell (x, y) */
#define s1st_print_hex      CALLF(FN1ST(0x0600D2B4), void, (u32, void *)) /* a number in hex there, right-aligned */
#define s1st_print_number   CALLF(FN1ST(0x0600CB34), void, (u32, u16 *))  /* an SGL fixed-point number into text cells */
#define x003_window_new     CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* export 3: (x, y, w, h, 0) */
#define x003_window_close   CALLF(0x0603683C, s32, (u32))          /* export 5: a window closed */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_text_colour    CALLF(0x0603692C, s32, (s32))          /* export 25: the text colour */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's cursor (window, ...) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */
#define x003_export34       CALLF(0x06036998, void, (u32))         /* a cursor removed */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* export 8: (window, x, y, w, h) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, s32, s32, s32))   /* export 19: (value, digits,
                                                                                  window, x, y) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */

/* X014's exports (0x06088000 + 12 n) */
#define x014_model_light    CALLF(0x06088090, void, (u8 *, s32))   /* export 12 */
#define x014_model_attr     CALLF(0x0608809C, void, (u8 *, u32))   /* export 13 */
#define x014_model_textures CALLF(0x060880A8, void, (u8 *))        /* export 14 */
#define x014_anim_play      CALLF(0x060880D8, void, (u8 *, s32))   /* export 18 */
#define x014_anim_speed     CALLF(0x060880F0, void, (u8 *, s32))   /* export 20 */
#define x014_const_3B0      CALLF(0x06088384, s32, (void))         /* export 75: the model count */
#define x014_monster_models CALLF(0x06088390, s32, (void))         /* export 76 */
#define x014_weapon_pose    CALLF(0x060883CC, s32, (s32, s32))     /* export 81 */
#define x014_pack           CALLF(0x06088408, u32 *, (s32))        /* export 86: a pack's record {file, size, mask} */
#define x014_anim_find      CALLF(0x06088120, u8 *, (u8 *, s32))   /* export 24 */
#define x014_miss_kind      CALLF(0x060883C0, s32, (s32))          /* export 80 */
#define x014_preload        CALLF(0x06088000, s32, (s32))          /* export 0: a model file queued */
#define x014_scene          CALLF(0x0608818C, void, (s32, s32, s32, s32))   /* export 33: the combat scene */
#define x014_stage_queue    CALLF(0x060881C8, void, (s32, s32))    /* export 38 */
#define x014_backdrop_entry CALLF(0x060882E8, s32, (s32))          /* export 62 */
#define x014_backdrop_queue CALLF(0x060882F4, s32, (s32))          /* export 63 */
#define x014_backdrop_load  CALLF(0x06088300, void, (void))        /* export 64 */
#define x014_backdrop_layer CALLF(0x0608830C, void, (void))        /* export 65 */
#define x014_model_of_unit  CALLF(0x0608836C, s32, (s32))          /* export 73: a unit's model */
#define x014_stage_file     CALLF(0x0608839C, s32, (s32, s32, s32))   /* export 77 (map, 0, k) */
#define x014_effect_load    CALLF(0x060881A4, s32, (s32))          /* export 35 */
#define x014_stages_load    CALLF(0x060881D4, void, (s32, s32))    /* export 39 */
#define x014_stage_of       CALLF(0x060882D0, u32, (s32))          /* export 60 */
#define x014_const_2D       CALLF(0x060882DC, s32, (void))         /* export 61: the stage count */
#define x014_scenery_init   CALLF(0x0608833C, void, (s32))         /* export 69 */
#define x014_const_74       CALLF(0x060883B4, s32, (void))         /* export 79: the effect count */
#define x014_effect_end     CALLF(0x060883E4, void, (void))        /* export 83 */
/* X045's (the combat voices, loaded at 0x060A0000) */
#define x045_action         CALLF(0x060A0000, void, (s32, s32, s32, s32 *, s32 *))   /* export 0: an action's clip */
#define x045_special        CALLF(0x060A000C, void, (s32, s32, s32, s32 *, s32 *))   /* export 1: a special's clip */
/* X044's (the model viewer, loaded at 0x06078000) */
#define x044_preload        CALLF(0x06078000, s32, (s32))          /* export 0: a unit's model preloaded */
#define x044_viewer         CALLF(0x0607800C, void, (s32))         /* export 1 */
#define x014_anim_preload   CALLF(0x0608800C, void, (u8 *, s32))   /* export 1 */
#define x014_anim_load      CALLF(0x06088018, void, (u8 *, s32))   /* export 2 */
#define x014_model_mid      CALLF(0x06088138, void, (u8 *, s32 *)) /* export 26: a model's centre */
#define x014_place          CALLF(0x06088198, void, (s32, s32))    /* export 34 */
#define x014_side_new       CALLF(0x060881B0, void, (s32, s32, s32, s32, s32))   /* export 36 */
#define x014_side_free      CALLF(0x060881BC, void, (s32))         /* export 37 */
#define x014_anim_pick      CALLF(0x060882A0, s32, (u8 *, s32, s32))   /* export 56 */
#define x014_debug_level    CALLF(0x06088318, void, (s32))         /* export 66 */
#define x014_model_file     CALLF(0x06088378, s32, (s32))          /* export 74 */
/* X014's data exports: each slot's first word points at the variable */
#define X014_VAR(slot)      MEM32(0x06088000 + (slot) * 12)
#define SIDE0               (*(u8 **)X014_VAR(95))   /* the near side's model record (X014 0x06099E3C) */
#define SIDE1               (*(u8 **)X014_VAR(96))   /* the far side's (0x06099E40) */

#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag_set       CALLF(0x0602A09C, void, (u32))         /* export 13: a story flag set */
#define x002_flag_clear     CALLF(0x0602A0A8, void, (u32))         /* export 14: a story flag cleared */
#define x002_nibble_set     CALLF(0x0602A108, s32, (u32, u32))     /* export 22: a force nibble (4 x id) set */
#define x002_weapon_slot    CALLF(0x0602A300, s32, (s32))          /* a unit's equipped weapon's slot */
#define x002_item_row       CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row */

#define CMDP                MEM32(0x06048CAC)       /* a halfword stream's write pointer */
#define PUT(v)              do { u16 *p_ = (u16 *)CMDP; CMDP = (u32)(p_ + 1); *p_ = (v); } while (0)
#define GS                  MEM32(0x0602A054)       /* the game state */
#define PAD_HOLD            MEM16(0x060214AC)       /* the pad: held */
#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed (with repeat) */
#define PAD_EDGE            MEM16(0x060214B0)       /* the pad: newly pressed */
#define PAD2_HOLD           MEM16(0x060214BA)       /* the second pad: held */
#define CAM_AT              0x06023AD0              /* the camera's target (x, y, z) */
#define CAM_POS             0x06023AE0              /* its position */
#define VIEW                (*(u8 **)X014_VAR(119)) /* X014's view record (*0x0609D250): +12 / +14 turns, +20
                                                       distance, ... */

/* 1ST 0x06020DF0: v >> 14 (arithmetic), the libgcc shift chain the original calls for it (r4 in, r4 out; as x007.c) */
static inline __attribute__((always_inline)) s32 s1st_asr14(s32 v)
{
#ifdef PLATFORM_PC
    return v >> 14;                         /* PLATFORM_PC: the shift itself */
#else
    register s32 r4 __asm__("r4") = v;
    __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DF0) : "pr", "t");
    return r4;
#endif
}

#define WIN_A               MEM32(0x060433BC)       /* the test's windows */
#define WIN_B               MEM32(0x060433C0)
#define WIN_C               MEM32(0x06043468)
#define WIN_D               MEM32(0x0604799C)

/* a side's unit and model (pose) set up afresh and waited for; when the side has a model, the near side's
 * animation for the current id (X014 0x0609D148, picked with its fallbacks) preloaded, loaded and waited for, kept as
 * the current one, 0x0609D0BA cleared and both sides placed; the model file's reads dropped, X014's debug level from
 * 0x0609D140, the near side's shadow count (0x0609D0E0 + 48) down by one; the side's model record */
ORIG(0x06040584) u8 *x046_side_set(s32 side, s32 unit, s32 model, s32 pose)
{
    u8 *m;
    s32 id, f;
    s16 *k;
    x014_side_free(side);
    x014_side_new(side, unit, model, pose, 0);
    while (MEMS16(X014_VAR(115)))
        s1st_frame_wait(1);
    m = side ? SIDE1 : SIDE0;
    if (m) {
        id = x014_anim_pick(SIDE0, MEMS16(X014_VAR(100)), 0);
        x014_anim_preload(m, id);
        x014_anim_load(m, id);
        while (MEMS16(X014_VAR(116)))
            s1st_frame_wait(1);
        MEM16(X014_VAR(100)) = id;
        MEM16(X014_VAR(122)) = 0;
        x014_place(1, 1);
    }
    f = x014_model_file(model);
    if (f != -1)
        s1st_load_drop(f);
    x014_debug_level(MEMS16(X014_VAR(127)));
    k = (s16 *)(X014_VAR(94) + 48);
    if (*k)
        (*k)--;
    return m;
}

/* window A's first row: a model number (3 digits), the character's name (message 0x13A + n / 16) and its variant
 * letter ('A' + n % 16) */
ORIG(0x060406C8) void x046_show_model(s32 n)
{
    u32 w = WIN_A;
    char s[4];
    s[0] = 0;
    s[1] = 0;
    x003_export8(w, 45, 0, 195, 16);
    x003_number(n, 3, w, 45, 0);
    x003_text_at(n / 16 + 0x13A, w, 90, 0);
    s[0] = 'A' + n % 16;
    x003_string((u32)s, w, 160, 0);
}

/* window A's second row: a monster number and its name (message 0x648 + n) */
ORIG(0x06040780) void x046_show_monster(s32 n)
{
    u32 w = WIN_A;
    x003_export8(w, 45, 16, 195, 32);
    x003_number(n, 3, w, 45, 16);
    x003_text_at(MON_NAME_MSG(n), w, 90, 16);
}

/* window A's third row: the name of model m's animation k (its id looked up in the names at 0x060433EC: {id, name},
 * 8 bytes, to -1; no model: -1) */
ORIG(0x060407E8) void x046_show_anim(u8 *m, s32 k)
{
    u32 w = WIN_A;
    s32 id, i;
    x003_export8(w, 90, 32, 170, 48);
    id = m ? *(s16 *)(MEM32(m + 4) + k * 12 + 4) : -1;
    for (i = 0; MEMS16(0x060433EC + i * 8) != -1 && MEMS16(0x060433EC + i * 8) != id; i++)
        ;
    x003_string(MEM32(0x060433EC + i * 8 + 4), w, 90, 32);
}

/* window A's fourth row: speed name k (0x060433D8: QUICK, EARLY, NORMAL, SLOW, STOP) */
ORIG(0x0604087C) void x046_show_speed(s32 k)
{
    u32 w = WIN_A;
    x003_export8(w, 90, 48, 170, 64);
    x003_string(MEM32(0x060433D8 + k * 4), w, 90, 48);
}

/* window B's rows: a number each */
ORIG(0x060408D4) void x046_show_b0(s32 n)
{
    u32 w = WIN_B;
    x003_export8(w, 60, 0, 95, 16);
    x003_number(n, 3, w, 60, 0);
}

ORIG(0x06040920) void x046_show_b1(s32 n)
{
    u32 w = WIN_B;
    x003_export8(w, 60, 16, 95, 32);
    x003_number(n, 3, w, 60, 16);
}

ORIG(0x0604096C) void x046_show_b2(s32 n)
{
    u32 w = WIN_B;
    x003_export8(w, 60, 32, 95, 48);
    x003_number(n, 3, w, 60, 32);
}

/* a marker (the polygons at 0x06048AA8, half size, turned 0xC000 about x) drawn over model m: at its centre less its
 * height (+0x84), bobbing (0x0604345C up by 0x8000 a call, back to 0 past 5) */
ORIG(0x060409B8) void x046_marker(u8 *m)
{
    s32 v[3];
    s32 y = MEM32(0x0604345C) + 0x8000;
    MEM32(0x0604345C) = y;
    if (y > 0x50000)
        MEM32(0x0604345C) = 0;
    x014_model_mid(m, v);
    v[1] -= s1st_mulfx(MEM32(m + 0x84), 0x10000);
    s1st_15620();
    s1st_CC60(0x06023A60);
    s1st_055BC(v[0], v[1] - MEM32(0x0604345C), v[2]);
    s1st_09A64((s16)0xC000);
    s1st_156F0(0x8000, 0x8000, 0x8000);
    s1st_15740(0x06048AA8);
    s1st_15650();
}

/* the character record (123 bytes at 0x060434D0, to -1) for id; none: the first */
ORIG(0x060413EC) u8 *x046_char_rec(s32 id)
{
    u8 *r;
    for (r = (u8 *)0x060434D0; (s8)r[0] != -1; r += 123)
        if ((s8)r[0] == id)
            return r;
    return (u8 *)0x060434D0;
}

/* the item whose row's byte 2 is the weapon kind a unit (a character: not bit 7) has at k (0-3) in its record
 * (+0x73); a monster's kind 0. The first such item number (0 .. 0x12B), else 0x12C */
ORIG(0x06041414) s32 x046_weapon_item(s32 unit, s32 k)
{
    s32 kind = 0, i;
    if (k < 0)
        k = 0;
    else if (k > 3)
        k = 3;
    if (!(unit & 0x80))
        kind = x046_char_rec(unit)[k + 115];
    for (i = 0; i <= 0x12B && x002_item_row(i)[2] != kind; i++)
        ;
    return i;
}

/* one to four halfwords put on the stream at CMDP */
ORIG(0x06041484) void x046_put1(s32 a)
{
    PUT(a);
}

ORIG(0x06041498) void x046_put2(s32 a, s32 b)
{
    PUT(a);
    PUT(b);
}

ORIG(0x060414B4) void x046_put3(s32 a, s32 b, s32 c)
{
    PUT(a);
    PUT(b);
    PUT(c);
}

ORIG(0x060414DC) void x046_put4(s32 a, s32 b, s32 c, s32 d)
{
    PUT(a);
    PUT(b);
    PUT(c);
    PUT(d);
}

/* v stepped by the pad (Right +1, Left -1), wrapped into 0 .. n - 1 */
ORIG(0x0604150C) s32 x046_step(u16 pad, s32 v, s32 n)
{
    if (pad & 0x8000)
        v++;
    if (pad & 0x4000)
        v--;
    v += n;
    return v - s1st_div(v, n) * n;
}

/* the same with R +1 and L -1 too */
ORIG(0x06041550) s32 x046_step_lr(u16 pad, s32 v, s32 n)
{
    if (pad & 0x8000)
        v++;
    if (pad & 0x4000)
        v--;
    if (pad & 0x80)
        v++;
    if (pad & 0x08)
        v--;
    v += n;
    return v - s1st_div(v, n) * n;
}

/* the same with R and L to the next / previous multiple of 16 */
ORIG(0x060415AC) s32 x046_step_16(u16 pad, s32 v, s32 n)
{
    if (pad & 0x8000)
        v++;
    if (pad & 0x4000)
        v--;
    if (pad & 0x80)
        v = (v + 16) & -16;
    if (pad & 0x08)
        v = (v - 16) & -16;
    v += n;
    return v - s1st_div(v, n) * n;
}

/* the same with R +10 and L -10 */
ORIG(0x06041618) s32 x046_step_10(u16 pad, s32 v, s32 n)
{
    if (pad & 0x8000)
        v++;
    if (pad & 0x4000)
        v--;
    if (pad & 0x80)
        v += 10;
    if (pad & 0x08)
        v -= 10;
    v += n;
    return v - s1st_div(v, n) * n;
}

/* window C's rows: an action's name k (0x06043480: {animation, name}, 8 bytes), numbers, a spell's name */
ORIG(0x06041674) void x046_show_c0(s32 k)
{
    u32 w = WIN_C;
    x003_export8(w, 120, 0, 220, 16);
    x003_string(MEM32(0x06043480 + k * 8 + 4), w, 120, 0);
}

ORIG(0x060416C8) void x046_show_c1(s32 k)
{
    u32 w = WIN_C;
    x003_export8(w, 120, 16, 220, 32);
    x003_string(MEM32(0x06043480 + k * 8 + 4), w, 120, 16);
}

ORIG(0x06041720) void x046_show_c2(s32 n)
{
    u32 w = WIN_C;
    x003_export8(w, 90, 32, 125, 48);
    x003_number(n, 3, w, 90, 32);
}

ORIG(0x0604176C) void x046_show_c3(s32 n)
{
    u32 w = WIN_C;
    x003_export8(w, 90, 48, 125, 64);
    x003_number(n, 3, w, 90, 48);
}

/* a number and message 0x71B + n (a special's name; past 255 its mark, SPEC_NAME_MSG) */
ORIG(0x060417B8) void x046_show_c4(s32 n)
{
    u32 w = WIN_C;
    x003_export8(w, 60, 64, 220, 80);
    x003_number(n, 3, w, 60, 64);
    x003_text_at(SPEC_NAME_MSG(n), w, 120, 64);
}

/* for kinds 5-7 the byte of model m's unit's character record at 78 + 3 x its weapon's slot + (kind - 5); kind 2:
 * 2; else (or no model) 0 */
ORIG(0x06041820) s32 x046_hit_kind(u8 *m, s32 kind)
{
    s32 ws;
    if (!m)
        return 0;
    if (kind >= 5 && kind <= 7) {
        ws = x002_weapon_slot(MEMS16(m + 68));
        return x046_char_rec(MEMS16(m + 68))[ws * 3 + (kind - 5) + 78];
    }
    return kind == 2 ? 2 : 0;
}

/* the action (index into 0x06043480's ten) of value v for model m: up to 19 animation 48; above, 0x80 + 16 x (j % 3)
 * for the first of the unit's character record's twelve bytes at 78 (j) equal to v, else 0xF0; ten if none is in the
 * table; no model: 0 */
ORIG(0x06041880) s32 x046_action_of(u8 *m, s32 v)
{
    s32 id = 48, j, i;
    if (!m)
        return 0;
    if (v > 19) {
        id = 0xF0;
        for (j = 0; j <= 11; j++)
            if (x046_char_rec(MEMS16(m + 68))[j + 78] == v) {
                id = (j % 3) * 16 + 0x80;
                break;
            }
    }
    for (i = 0; i <= 9 && MEMS16(0x06043480 + i * 8) != id; i++)
        ;
    return i;
}

/* the row of the scene table copy (0x060479A0, 16 bytes, to -1) whose +10 is id; none: 0 */
ORIG(0x060421C8) s32 x046_scene_of(s32 id)
{
    s32 i;
    for (i = 0; MEMS16(0x060479A0 + i * 16) != -1; i++)
        if (MEMS16(0x060479A0 + i * 16 + 10) == id)
            return i;
    return 0;
}

/* window D's rows: the effect number, its level (shown + 1, "lv"), the place, the terrain, the stage, the floors */
ORIG(0x060421F8) void x046_show_d0(s32 n)
{
    u32 w = WIN_D;
    x003_export8(w, 55, 0, 90, 16);
    x003_number(n, 3, w, 55, 0);
}

ORIG(0x06042248) void x046_show_d1(s32 n)
{
    u32 w = WIN_D;
    x003_export8(w, 55, 16, 95, 32);
    LVL_L_DECL;
    x003_number(n + 1, 3, w, 60, 16);
#if OPT_FIX_LEVEL_LABEL                         /* the "lv" (0x06042244) an "L" built here (D16, 10 Dec 2026: "LV" does not fit everywhere, so every level label reads "L") */
    LVL_L_SET();
    x003_string(LVL_L_STR, w, 65, 16);
#else
    x003_string(0x06042244, w, 65, 16);
#endif
}

ORIG(0x060422A4) void x046_show_d2(s32 n)
{
    u32 w = WIN_D;
    x003_export8(w, 55, 32, 90, 48);
    x003_number(n, 3, w, 55, 32);
}

/* terrain k and its name (0x06048440) */
ORIG(0x060422F0) void x046_show_d3(s32 k)
{
    u32 w = WIN_D;
    x003_export8(w, 55, 48, 175, 64);
    x003_number(k, 3, w, 55, 48);
    x003_string(MEM32(0x06048440 + k * 4), w, 100, 48);
}

/* stage n and the name of the scene whose map is X014's stage n's (X014's stage table, data export 130) */
ORIG(0x06042358) void x046_show_d4(s32 n)
{
    u32 w = WIN_D;
    x003_export8(w, 55, 64, 0xC8 | 55, 80);
    x003_number(n, 3, w, 55, 64);
    x003_text_at(x046_scene_of(MEM32(X014_VAR(130) + n * 16)) + 0x20A, w, 100, 64);
}

/* floors A and B (names at 0x06048458) */
ORIG(0x060423DC) void x046_show_d5(s32 k)
{
    u32 w = WIN_D;
    x003_export8(w, 55, 80, 175, 96);
    x003_number(k, 3, w, 55, 80);
    x003_string(MEM32(0x06048458 + k * 4), w, 100, 80);
}

ORIG(0x06042444) void x046_show_d6(s32 k)
{
    u32 w = WIN_D;
    x003_export8(w, 55, 96, 175, 112);
    x003_number(k, 3, w, 55, 96);
    x003_string(MEM32(0x06048458 + k * 4), w, 100, 96);
}

/* a two-character code's id: the 45 rows at 0x060484A0 {c0, c1, id (16 bits)}; not there: the two characters as a
 * little-endian halfword */
ORIG(0x06042D48) s32 x046_code_id(u8 *s)
{
    s32 i;
    for (i = 0; i <= 44; i++)
        if (s[0] == MEM8(0x060484A0 + i * 4) && s[1] == MEM8(0x060484A0 + i * 4 + 1))
            return MEM16(0x060484A0 + i * 4 + 2);
    return s[0] | s[1] << 8;
}

/* id's value in the 216 rows at 0x06048554 {id, value}, with bit 15 set; not there: -1 */
ORIG(0x06042D9C) s32 x046_id_value(u16 id)
{
    s32 i;
    for (i = 0; i <= 0xD7 && MEM16(0x06048554 + i * 4) != id; i++)
        ;
    if (i == 0xD8)
        return -1;
    return (u16)(MEM16(0x06048554 + i * 4 + 2) | 0x8000);
}

/* a pad's direction as an angle: Up 0, Right 0x4000, Down 0x8000, Left 0xC000 (sign-extended); else -1 */
ORIG(0x06042DDC) s32 x046_dir4(u16 pad)
{
    switch (pad & 0xF000) {
    case 0x1000: return 0;
    case 0x8000: return 0x4000;
    case 0x2000: return (s16)0x8000;
    case 0x4000: return (s16)0xC000;
    }
    return -1;
}

/* the same with the diagonals: Up-Right 0x2000, Down-Right 0x6000, Down-Left 0xA000, Up-Left 0xE000 */
ORIG(0x06042E28) s32 x046_dir8(u16 pad)
{
    switch (pad & 0xF000) {
    case 0x1000: return 0;
    case 0x9000: return 0x2000;
    case 0x8000: return 0x4000;
    case 0xA000: return 0x6000;
    case 0x2000: return (s16)0x8000;
    case 0x6000: return (s16)0xA000;
    case 0x4000: return (s16)0xC000;
    case 0x5000: return (s16)0xE000;
    }
    return -1;
}

/* export 5: the view by the second pad (B held: twice as fast): Up / Down turn +12 by 0x140, L / R turn +14, A / C
 * move +28 by 0x1999; X, Y, Z set +18 to 0, 1, 4; +32 cleared, +36 -1, +24 1.0; +12, +14 and +28 shown on the debug
 * layer (rows 20-22) */
ORIG(0x06042EB4) void x046_view_pad(void)
{
    u8 *v = VIEW;
    s32 a = 0x140, b = 0x1999;
    MEM32(v + 32) = 0;
    MEM16(v + 36) = -1;
    MEM32(v + 24) = 0x10000;
    if (PAD2_HOLD & 0x100) {
        a *= 2;
        b *= 2;
    }
    if (PAD2_HOLD & 0x1000)
        MEM16(v + 12) -= a;
    if (PAD2_HOLD & 0x2000)
        MEM16(v + 12) += a;
    if (PAD2_HOLD & 0x08)
        MEM16(v + 14) += a;
    if (PAD2_HOLD & 0x80)
        MEM16(v + 14) -= a;
    if (PAD2_HOLD & 0x400)
        MEM32(v + 28) -= b;
    if (PAD2_HOLD & 0x200)
        MEM32(v + 28) += b;
    if (PAD2_HOLD & 0x40)
        MEM16(v + 18) = 0;
    if (PAD2_HOLD & 0x20)
        MEM16(v + 18) = 1;
    if (PAD2_HOLD & 0x10)
        MEM16(v + 18) = 4;
    s1st_print_hex(MEMS16(v + 12), (void *)s1st_text_cell(2, 20));
    s1st_print_hex(MEMS16(v + 14), (void *)s1st_text_cell(2, 21));
    s1st_print_number(MEM32(v + 28), (u16 *)s1st_text_cell(2, 22));
}

/* export 4: the camera flown by the second pad, at a speed growing with its distance d from the target: Z / C move
 * the view's distance (+20) by 10.0, L / R turn +14 and X / A +12 (half as fast), Y / B move the target up and down,
 * the directions move it on the ground relative to the camera's heading; then the camera placed from the target, the
 * turns and the distance */
ORIG(0x06042FE8) void x046_camera_pad(void)
{
    s32 ax = MEM32(CAM_AT), ay = MEM32(CAM_AT + 4), az = MEM32(CAM_AT + 8);
    s32 dx = ax - MEM32(CAM_POS), dy = ay - MEM32(CAM_POS + 4), dz = az - MEM32(CAM_POS + 8);
    s32 head, d, far, s, dist, a, dir;
    s16 tx, ty;
    u8 *v;
    head = (s16)s1st_atan(dz, dx);
    dx = (s16)((u32)dx >> 16);
    dy = (s16)((u32)dy >> 16);
    dz = (s16)((u32)dz >> 16);
    d = s1st_isqrt(dx * dx + dy * dy + dz * dz);
    far = d << 11;
    s = (s16)s1st_asr14((s32)((u32)((d << 9) + 0x3333) * 182));
    v = VIEW;
    tx = MEMS16(v + 12);
    ty = MEMS16(v + 14);
    dist = MEM32(v + 20);
    if (PAD2_HOLD & 0x10)
        dist -= 0xA0000;
    if (PAD2_HOLD & 0x200)
        dist += 0xA0000;
    if (PAD2_HOLD & 0x08)
        ty += s;
    if (PAD2_HOLD & 0x80)
        ty -= s;
    if (PAD2_HOLD & 0x40)
        tx -= s / 2;
    if (PAD2_HOLD & 0x400)
        tx += s / 2;
    if (PAD2_HOLD & 0x20)
        ay -= far >> 1;
    if (PAD2_HOLD & 0x100)
        ay += far >> 1;
    dir = x046_dir8(PAD2_HOLD);
    if ((s16)dir != -1) {
        a = (s16)(head + dir);
        az += s1st_mulfx(s1st_sin(a), far);
        ax += s1st_mulfx(s1st_057E0(a), far);
    }
    MEM16(VIEW + 12) = tx;
    MEM16(VIEW + 14) = ty;
    MEM32(VIEW + 20) = dist;
    MEM32(CAM_AT) = ax;
    MEM32(CAM_AT + 4) = ay;
    MEM32(CAM_AT + 8) = az;
    s1st_15676();
    s1st_055BC(MEM32(CAM_AT), MEM32(CAM_AT + 4), MEM32(CAM_AT + 8));
    s1st_09ADC(ty);
    s1st_09A64(tx);
    s1st_09BCC(0, 0, -dist, (s32 *)CAM_POS);
    s1st_15650();
}

/* export 6: a marker at the camera's target (the polygons at 0x06048C84, scaled by 0x93CD, at the target's ground
 * point, four of its points raised to the target's height), with X014's colour 0x0609D2BA (1ST 0x06016CE6) */
ORIG(0x06043208) void x046_target_mark(void)
{
    s32 sc[3];
    s1st_16CE6(MEM16(X014_VAR(129)));
    sc[0] = sc[1] = sc[2] = 0x93CD;
    s1st_15620();
    s1st_CC60(0x06023A60);
    s1st_09CC8(sc);
    s1st_055BC(MEM32(CAM_AT), 0, MEM32(CAM_AT + 8));
    MEM32(MEM32(0x06048C84) + 28) = MEM32(CAM_AT + 4);
    MEM32(MEM32(0x06048C84) + 40) = MEM32(CAM_AT + 4);
    MEM32(MEM32(0x06048C84) + 76) = MEM32(CAM_AT + 4);
    MEM32(MEM32(0x06048C84) + 88) = MEM32(CAM_AT + 4);
    s1st_15740(0x06048C84);
    s1st_15650();
}

/* the test's units made ready: in the force (+0x85), +0x86 0xC7, a side (+0x97: characters 20, 21, 30, 34 near with
 * their first weapon kind's item, monsters 0x80 and 0x81 far as monsters 87 and 28; 0x81 160 HP) */
static inline __attribute__((always_inline)) void x046_unit_ready(s32 u)
{
    u8 *r;
    x002_record(u)[0x85] = 1;
    x002_record(u)[0x86] = 0xC7;
    r = x002_record(u);                 /* the record first, then the item (the original's order) */
    MEM16(r + 44) = x046_weapon_item(u, 0);
    x002_record(u)[0x97] = 0;
}

/* a unit's HP (+16) and +0x82 */
static inline __attribute__((always_inline)) void x046_unit_hp(s32 u, s32 hp, s32 v)
{
    MEM16(x002_record(u) + 16) = hp;
    MEM16(x002_record(u) + 0x82) = v;
}

/* export 0, the combat-scene test (never returns): the units made ready, story flag 0x120 set; then for ever: while
 * B is held, X044 (loaded on the first pass with the text file 0x301) shows unit 20's model; else the scene's set-up
 * (the debug byte on, X014's backdrop for the map GS +0x1A, the units' HP, the two units at 0x060432A8 and their
 * stages queued, Voice off when Up is held) and X014's combat scene between those two units */
ORIG(0x06040060) void x046_combat_test(void)
{
    s32 a, b, fa, fb, sa, sb;
    MEM16(GS + 26) = 15;
    x046_unit_ready(20);
    x046_unit_ready(21);
    x046_unit_ready(30);
    x046_unit_ready(34);
    x002_record(0x80)[0x85] = 1;
    x002_record(0x80)[0x86] = 0xC7;
    MON_SET_ID(x002_record(0x80), 87);
    x002_record(0x80)[0x97] = 1;
    x002_record(0x81)[0x85] = 1;
    x002_record(0x81)[0x86] = 0xC7;
    MON_SET_ID(x002_record(0x81), 28);
    x002_record(0x81)[0x97] = 1;
    MEM16(x002_record(0x81) + 0x82) = 160;
    MEM16(x002_record(0x81) + 16) = 160;
    x002_flag_set(0x120);
    for (;;) {
        while (PAD_HOLD & 0x100) {
            if (MEM8(0x060432AE)) {
                MEM8(0x060432AE) = 0;
                s1st_load_file(0x1E2, 0x06078000);
                s1st_load_file(0x301, 0x00200000);
            }
            x044_preload(20);
            s1st_fade_black(115, 20);
            x044_viewer(20);
        }
        s1st_callbacks_reset();
        s1st_sound(4);
        s1st_sound_pump();
        SIDE0 = 0;
        SIDE1 = 0;
        MEM8(0x06023A1E) = 1;
        x014_backdrop_layer();
        x014_backdrop_queue(x014_backdrop_entry(MEMS16(GS + 26)));
        x014_backdrop_load();
        MEM16(0x060C8000) = -1;
        x046_unit_hp(20, 90, 77);
        x046_unit_hp(21, 90, 77);
        x046_unit_hp(30, 90, 77);
        x046_unit_hp(34, 90, 77);
        x046_unit_hp(0x80, 80, 50);
        x046_unit_hp(0x81, 80, 50);
        a = MEMS16(0x060432A8);
        b = MEMS16(0x060432AA);
        fa = x014_model_file(x014_model_of_unit(a));
        fb = x014_model_file(x014_model_of_unit(b));
        sa = x014_stage_file(MEMS16(GS + 26), 0, 0);
        sb = x014_stage_file(MEMS16(GS + 26), 0, 1);
        x014_preload(x014_model_of_unit(a));
        x014_stage_queue(sa, sb);
        if (fa != fb)
            x014_preload(x014_model_of_unit(b));
        if (PAD_HOLD & 0x1000) {
            s1st_debug_print(0x06040054, 2, 6);
            MEM8(GS + 0xFA) = 0;
        } else
            MEM8(GS + 0xFA) = 1;
        s1st_frame_wait(40);
        s1st_fade_black(115, 30);
        s1st_fade_wait();
        MEM8(X014_VAR(108)) = 0;
        MEM8(X014_VAR(107)) = 0;
        MEM16(X014_VAR(100)) = 48;
        MEM16(X014_VAR(101)) = 112;
        MEM16(X014_VAR(118)) = -1;
        MEM16(X014_VAR(121)) = 0;
        MEM16(X014_VAR(122)) = 0;
        MEM16(X014_VAR(123)) = 0;
        MEM16(X014_VAR(124)) = 0;
        x014_scene(a, b, sa, sb);
    }
}

/* the effect test's record: effect number, level, place, terrain, stage, floors A and B; its cursor row */
#define EFF                 ((s16 *)0x0604798C)
#define EFF_ROW             MEM32(0x06048498)

/* the effect fired (A or C on rows 0 and 1): X014's effect id (number | level << 8), the near side's animation for
 * 64, the near side's voice clip for it from X045 (when Voice is on), the effect loaded, X014's command stream at
 * 0x060C8000 {1, 22, -1}, its count +48 999, the running flag (0x0604849C) and story flag 0x123 set */
static inline __attribute__((always_inline)) void x046_effect_fire(void)
{
    s32 clip[2];
    u16 *c = (u16 *)0x060C8000;
    MEM16(X014_VAR(118)) = EFF[0] | EFF[1] << 8;
    MEM16(X014_VAR(100)) = x014_anim_pick(SIDE0, 64, 0);
    if (SIDE0 && MEM8(GS + 0xFA)) {
        s1st_load_file(0x1E3, 0x060A0000);
        x045_special(MEMS16(SIDE0 + 68), MEMS16(X014_VAR(123)), MEMS16(X014_VAR(124)), &clip[0], &clip[1]);
        MEM32(X014_VAR(94) + 60) = clip[0];
        MEM32(X014_VAR(94) + 64) = clip[1];
    }
    x014_effect_load(MEMS16(X014_VAR(118)));
    s1st_load_wait();
    MEM32(0x06048CB0) = (u32)(c + 1);
    c[0] = 1;
    MEM32(0x06048CB0) = (u32)(c + 2);
    c[1] = 22;
    MEM32(0x06048CB0) = (u32)(c + 3);
    c[2] = -1;
    MEM16(X014_VAR(94) + 48) = 999;
    MEM8(0x0604849C) = 1;
    x002_flag_set(0x123);
}

/* the floors (rows 4-6) loaded for a map (-1: the current one): both stage files and their load waited for */
static inline __attribute__((always_inline)) void x046_floors_load(s32 map)
{
    MEM32(X014_VAR(103)) = x014_stage_file(map, EFF[5], 0);
    MEM32(X014_VAR(104)) = x014_stage_file(map, EFF[6], 1);
    x014_stages_load(MEM32(X014_VAR(103)), MEM32(X014_VAR(104)));
    while (MEMS16(X014_VAR(117)))
        s1st_frame_wait(1);
}

/* export 3, the effect test's window (B closes it): a running effect ended first (flag 0x123 cleared); Up / Down
 * move the cursor over seven rows, Left / Right (L / R by 10) change the row's value, A or C held acts on it: rows 0
 * and 1 (effect number, of X014's 74, and level) fire the effect and close the window; row 2 the place (animation 48,
 * 64 or 96 for 0, 1, 2) and both sides placed; row 3 the terrain (X014's debug level); row 4 the stage (the map,
 * backdrop, scenery and floors); rows 5 and 6 the floors */
ORIG(0x060424E4) void x046_effect_test(void)
{
    u32 w, arrow;
    s32 moved = 1, n, v;
    EFF[3] = MEMS16(X014_VAR(127));
    EFF[4] = MEMS16(0x060432AC);
    s1st_debug_mark();
    MEM8(X014_VAR(94) + 37) = 1;
    if (MEM8(0x0604849C)) {
        x014_effect_end();
        MEM8(0x0604849C) = 0;
        x002_flag_clear(0x123);
        s1st_frame_wait(2);
    }
    w = x003_window_new(0xA0, 120, 0xDC, 112, 0);
    WIN_D = w;
    arrow = x003_export32(w, 0, 0xDC, 16, 0);
    x003_text_colour(4);
    x003_string(0x060424AC, WIN_D, 0, 0);
    x003_string(0x060424B4, WIN_D, 0, 16);
    x003_string(0x060424BC, WIN_D, 0, 32);
    x003_string(0x060424C4, WIN_D, 0, 48);
    x003_string(0x060424CC, WIN_D, 0, 64);
    x003_string(0x060424D4, WIN_D, 0, 80);
    x003_string(0x060424DC, WIN_D, 0, 96);
    x003_style_reset();
    x046_show_d0(EFF[0]);
    x046_show_d1(EFF[1]);
    x046_show_d2(EFF[2]);
    x046_show_d3(EFF[3]);
    x046_show_d4(EFF[4]);
    x046_show_d5(EFF[5]);
    x046_show_d6(EFF[6]);
    while (PAD_HOLD)
        s1st_frame_wait(1);
    for (;;) {
        s1st_11560();
        if (PAD_HOLD & 0x100)
            break;
        if (PAD_PRESS & 0x1000) {
            EFF_ROW--;
            moved = 1;
        }
        if (PAD_PRESS & 0x2000) {
            EFF_ROW++;
            moved = 1;
        }
        if (moved) {
            moved = 0;
            n = EFF_ROW + 7;
            EFF_ROW = n - s1st_div(n, 7) * 7;
            x003_export33(arrow, 0, EFF_ROW * 16, 3);
        }
        switch (EFF_ROW) {
        case 0:
            x002_flag_set(0x157);
            v = x046_step_10(PAD_PRESS, EFF[0], x014_const_74());
            if (v != EFF[0]) {
                x046_show_d0(v);
                EFF[0] = v;
                MEM16(X014_VAR(123)) = v;
                MEM16(X014_VAR(124)) = EFF[1];
            }
            if (PAD_HOLD & 0x600) {
                x046_effect_fire();
                goto done;
            }
            break;
        case 1:
            v = x046_step_10(PAD_PRESS, EFF[1], 16);
            if (v != EFF[1]) {
                x046_show_d1(v);
                EFF[1] = v;
                MEM16(X014_VAR(123)) = EFF[0];
                MEM16(X014_VAR(124)) = EFF[1];
            }
            if (PAD_HOLD & 0x600) {
                x046_effect_fire();
                goto done;
            }
            break;
        case 2:
            v = x046_step_10(PAD_PRESS, EFF[2], 3);
            if (v == EFF[2] && !(PAD_HOLD & 0x600))
                break;
            x046_show_d2(v);
            EFF[2] = v;
            MEM16(X014_VAR(100)) = (s16)v == 0 ? 48 : v == 1 ? 64 : 96;
            x014_place(1, 1);
            break;
        case 3:
            v = x046_step_10(PAD_PRESS, EFF[3], 6);
            if (v == EFF[3])
                break;
            x046_show_d3(v);
            EFF[3] = v;
            MEM16(X014_VAR(127)) = v;
            x014_debug_level(MEMS16(X014_VAR(127)));
            break;
        case 4:
            v = x046_step_10(PAD_PRESS, EFF[4], x014_const_2D());
            if (v != EFF[4]) {
                x046_show_d4(v);
                EFF[4] = v;
            }
            if (!(PAD_HOLD & 0x600))
                break;
            MEM16(0x060432AC) = v;
            MEM16(GS + 26) = MEM32(X014_VAR(130) + v * 16);
            MEM32(X014_VAR(131)) = x014_stage_of((s16)MEM32(X014_VAR(130) + v * 16));
            x014_backdrop_queue(MEMS16(X014_VAR(130) + v * 16 + 8));
            x014_backdrop_load();
            x014_scenery_init(MEMS16(GS + 26));
            x046_floors_load(MEM32(X014_VAR(130) + v * 16));
            break;
        case 5:
        case 6:
            if (EFF_ROW == 5) {
                v = x046_step_10(PAD_PRESS, EFF[5], 16);
                if (v != EFF[5]) {
                    x046_show_d5(v);
                    EFF[5] = v;
                }
            } else {
                v = x046_step_10(PAD_PRESS, EFF[6], 16);
                if (v != EFF[6]) {
                    x046_show_d6(v);
                    EFF[6] = v;
                }
            }
            if (!(PAD_HOLD & 0x600))
                break;
            x014_scenery_init(MEMS16(GS + 26));
            x046_floors_load(-1);
            break;
        }
        s1st_frame_wait(1);
    }
done:
    x003_window_close(WIN_D);
    MEM8(X014_VAR(94) + 37) = 0;
    while (PAD_HOLD)
        s1st_frame_wait(1);
}

/* the model test's values: model number (unit x 16 + variant), monster number, each side's animation index, speed,
 * attribute, light, fade; its cursor row and window (0: A, 1: B) */
#define MT                  ((s16 *)0x060432B0)
#define MT_ROW              MEM32(0x06043460)
#define MT_WIN              MEM32(0x06043464)
#define MT_SIDE             MEM8(X014_VAR(106))     /* the side the test works on (X014 0x0609D0B5) */

/* the side's unit kept for the scene (0x060432A8), its animation index kept below its count and shown, and X014's
 * 0x0609D13C set from the units' sides (+0x97): the near unit's not 0, else the far unit's 0, else 0 */
static inline __attribute__((always_inline)) void x046_side_after(u8 *m, s32 side)
{
    s16 *k = &MT[2 + side];
    if (m)
        MEM16(0x060432A8 + side * 2) = MEMS16(m + 68);
    if (*k >= MEMS16(m + 100))
        *k = MEMS16(m + 100) - 1;
    x046_show_anim(m, *k);
    if (SIDE0)
        MEM8(X014_VAR(99)) = x002_record(MEMS16(SIDE0 + 68))[0x97] != 0;
    else if (SIDE1)
        MEM8(X014_VAR(99)) = x002_record(MEMS16(SIDE1 + 68))[0x97] == 0;
    else
        MEM8(X014_VAR(99)) = 0;
}

/* export 1, the model test's windows (B closes them): A (model, monster, animation, speed) and B (attribute, light,
 * fade); Y switches window, Up / Down move the cursor, X switches side, Z frees the side's model; a marker over the
 * side's model. On the rows: Left / Right (R / L by 16 or 10) change the value; the model row skips models with no
 * entry in their pack, A loads it with its weapon pose (no weapon), C with pose 1 and the unit's weapon kind
 * (number % 4); the monster row skips monsters with no file (Start: 0x91), A or C loads it as unit 0x80 + side;
 * the animation row plays with A or C (+0x101 with A held, +0x100 with C held); speed (0x060433C4), attribute
 * (0x060432C0, 12 bytes each, and the textures), light and fade (+0x116) set on the model */
ORIG(0x06040AC4) void x046_model_test(void)
{
    u32 arrow = 0;
    s32 moved = 1, rewin = 1, side, n, v, pad;
    u8 *m, *r;
    side = MT_SIDE;
    m = side ? SIDE1 : SIDE0;
    s1st_debug_mark();
    MEM8(X014_VAR(94) + 37) = 1;
    WIN_A = x003_window_new(100, 0xC4, 0xB9, 64, 0);
    WIN_B = x003_window_new(0x104, 0xC4, 100, 64, 0);
    x003_text_colour(4);
    x003_string(0x06040A78, WIN_A, 0, 0);
    x003_string(0x06040A80, WIN_A, 0, 16);
    x003_string(0x06040A88, WIN_A, 0, 32);
    x003_string(0x06040A94, WIN_A, 0, 48);
    x003_string(0x06040AA0, WIN_B, 0, 0);
    x003_string(0x06040AAC, WIN_B, 0, 16);
    x003_string(0x06040AB4, WIN_B, 0, 32);
    x003_string(0x06040ABC, WIN_B, 0, 48);
    x003_style_reset();
    x046_show_model(MT[0]);
    x046_show_monster(MT[1]);
    x046_show_anim(m, MT[2 + side]);
    x046_show_speed(MT[4]);
    x046_show_b0(MT[5]);
    x046_show_b1(MT[6]);
    x046_show_b2(MT[7]);
    for (;;) {
        s1st_11560();
        if (PAD_PRESS & 0x100)
            break;
        if (PAD_PRESS & 0x20) {
            MT_WIN = (MT_WIN + 1) & 1;
            moved = 1;
            rewin = 1;
        }
        if (PAD_PRESS & 0x1000) {
            MT_ROW--;
            moved = 1;
        }
        if (PAD_PRESS & 0x2000) {
            MT_ROW++;
            moved = 1;
        }
        if (rewin) {
            rewin = 0;
            x003_export34(arrow);
            if (!MT_WIN)
                arrow = x003_export32(WIN_A, 0, 0xB9, 16, 0);
            else
                arrow = x003_export32(WIN_B, 0, 100, 16, 0);
        }
        if (moved) {
            moved = 0;
            n = MT_ROW + 4;
            MT_ROW = n - s1st_div(n, 4) * 4;
            x003_export33(arrow, 0, MT_ROW * 16, 3);
        }
        if (PAD_EDGE & 0x40) {
            side = (side + 1) & 1;
            m = side ? SIDE1 : SIDE0;
            x046_show_anim(m, MT[2 + side]);
            MT_SIDE = side;
        }
        m = side ? SIDE1 : SIDE0;
        x046_marker(m);
        if (PAD_EDGE & 0x10) {
            x014_side_free(side);
            m = 0;
            x046_show_anim(0, MT[2 + side]);
        }
        switch (MT_WIN * 4 + MT_ROW) {
        case 0:
            pad = (u16)PAD_PRESS;
            v = x046_step_16(pad, MT[0], x014_const_3B0());
            while (!(x014_pack(v / 16)[2] & s1st_shl(1, v & 15)))
                if (pad == 8 || pad == 0x80)
                    v = x046_step_lr(0x8000, v, x014_const_3B0());
                else
                    v = x046_step_lr(pad, v, x014_const_3B0());
            if (v != MT[0]) {
                x046_show_model(v);
                MT[0] = v;
            }
            if (!(PAD_HOLD & 0x600))
                break;
            if (PAD_HOLD & 0x400) {
                m = x046_side_set(side, v / 16, v, x014_weapon_pose(v, 0));
                MEM16(x002_record(MEMS16(m + 68)) + 44) = 0;
            }
            if (PAD_HOLD & 0x200) {
                m = x046_side_set(side, v / 16, v, 1);
                r = x002_record(MEMS16(m + 68));
                MEM16(r + 44) = x046_weapon_item(MEMS16(m + 68), v % 4);
            }
            x046_side_after(m, side);
            break;
        case 1:
            pad = (u16)PAD_PRESS;
            v = MT[1];
            do
                v = x046_step_10(pad, v, x014_monster_models());
            while (x014_model_file(v | 0x2000) == -1);
            if (PAD_EDGE & 0x800)
                v = 0x91;
            if (v != MT[1]) {
                x046_show_monster(v);
                MT[1] = v;
            }
            if (!(PAD_HOLD & 0x600))
                break;
            m = x046_side_set(side, side + 0x80, v | 0x2000, 1);
            if (m) {
                MON_SET_ID(x002_record(MEMS16(m + 68)), v);
                MEM16(x002_record(MEMS16(m + 68)) + 44) = 0;
            }
            x046_side_after(m, side);
            break;
        case 2:
            if (!m)
                break;
            v = x046_step_10(PAD_PRESS, MT[2 + side], MEMS16(m + 100));
            if (v != MT[2 + side]) {
                x046_show_anim(m, v);
                MT[2 + side] = v;
            }
            if (PAD_EDGE & 0x600)
                x014_anim_play(m, *(s16 *)(MEM32(m + 4) + v * 12 + 4));
            m[0x101] = (PAD_HOLD & 0x400) ? 1 : 0;
            m[0x100] = (PAD_HOLD & 0x200) ? 1 : 0;
            break;
        case 3:
            v = x046_step_10(PAD_PRESS, MT[4], 5);
            if (v == MT[4])
                break;
            x046_show_speed(v);
            MT[4] = v;
            x014_anim_speed(m, MEM32(0x060433C4 + v * 4));
            break;
        case 4:
            v = x046_step_10(PAD_PRESS, MT[5], 21);
            if (v == MT[5] && !(PAD_EDGE & 0x600))
                break;
            x046_show_b0(v);
            MT[5] = v;
            x014_model_attr(m, 0x060432C0 + v * 12);
            x014_model_textures(m);
            break;
        case 5:
            v = x046_step_10(PAD_PRESS, MT[6], 16);
            if (v == MT[6] && !(PAD_EDGE & 0x600))
                break;
            x046_show_b1(v);
            MT[6] = v;
            x014_model_light(m, v);
            break;
        case 6:
            v = x046_step_10(PAD_PRESS, MT[7], 4);
            if (v == MT[7] && !(PAD_EDGE & 0x600))
                break;
            x046_show_b2(v);
            MT[7] = v;
            if (m)
                MEM16(m + 0x116) = v;
            break;
        }
        s1st_frame_wait(1);
    }
    x003_window_close(WIN_A);
    x003_window_close(WIN_B);
    MEM8(X014_VAR(94) + 37) = 0;
    while (PAD_HOLD)
        s1st_frame_wait(1);
}

/* the action test's values: each side's action (index into 0x06043480's ten), damage taken, damage dealt, the
 * special (spell); its cursor row */
#define AT_ACT0             MEM32(0x0604346C)
#define AT_ACT1             MEM32(0x06043470)
#define AT_RCV              MEM32(0x06043474)
#define AT_DMG              MEM32(0x06043478)
#define AT_SPELL            MEM32(0x0604347C)
#define AT_ROW              MEM32(0x06047988)
#define ACT_ID(k)           MEMS16(0x06043480 + (k) * 8)

/* the index in 0x06043480 of the animation id (the end of the list if it isn't there) */
static inline __attribute__((always_inline)) s32 x046_act_index(s32 id)
{
    s32 i;
    for (i = 0; ACT_ID(i) != -1 && ACT_ID(i) != id; i++)
        ;
    return i;
}

/* the row's value made from the others (C, or X on any row): rows 0 and 2 the near side's special for its action,
 * rows 1 and 3 the far side's, row 4 the near side's action for the special */
static inline __attribute__((always_inline)) void x046_act_fill(void)
{
    switch (AT_ROW) {
    case 0:
    case 2:
        AT_SPELL = x046_hit_kind(SIDE0, AT_ACT0);
        break;
    case 1:
    case 3:
        AT_SPELL = x046_hit_kind(SIDE1, AT_ACT1);
        break;
    default:
        AT_ACT0 = x046_action_of(SIDE0, AT_SPELL);
        break;
    }
}

/* export 2, the action test's window: the two sides' actions (each kept to one its model has), the damage taken and
 * dealt and the special; Up / Down move the cursor, Left / Right (L / R by 10) change the value, X fills the row from
 * the others and shows the special and the near side's action. B leaves; A runs the scene, C fills the row first and
 * runs it: X014's animations, flags and special set, the near side's voice clip (Voice on), the special's effect
 * loaded, and the scene's commands put on the stream at 0x060C8000: {1}, {27, taken, dealt, special}, then for the
 * far side its damage {36, unit} {34, taken} {30, 0x8BE} or a miss {36, unit} {30, 0x8D0 / 0x8CF}, 3: {38, 69} {30,
 * 0x8A9}, 2: both units marked (X002 nibble 1 unless on the far side) and {9, 100, 10}, Z held {53 / 55, unit, 10};
 * the near side's damage likewise; {32} {-1} */
ORIG(0x06041950) void x046_action_test(void)
{
    u32 arrow;
    s32 moved = 1, n, v, clip[2];
    s1st_debug_mark();
    MEM8(X014_VAR(94) + 37) = 1;
    WIN_C = x003_window_new(0xA0, 120, 0xDC, 80, 0);
    arrow = x003_export32(WIN_C, 0, 0xDC, 16, 0);
    CMDP = 0x060C8000;
    AT_ACT0 = x046_act_index(x014_anim_pick(SIDE0, ACT_ID(AT_ACT0), 0));
    AT_ACT1 = x046_act_index(x014_anim_pick(SIDE1, ACT_ID(AT_ACT1), 0));
    x003_text_colour(4);
    x003_string(0x06041920, WIN_C, 0, 0);
    x003_string(0x06041928, WIN_C, 0, 16);
    x003_string(0x06041930, WIN_C, 0, 32);
    x003_string(0x0604193C, WIN_C, 0, 48);
    x003_string(0x06041948, WIN_C, 0, 64);
    x003_style_reset();
    x046_show_c0(AT_ACT0);
    x046_show_c1(AT_ACT1);
    x046_show_c2(AT_RCV);
    x046_show_c3(AT_DMG);
    x046_show_c4(AT_SPELL);
    while (PAD_HOLD)
        s1st_frame_wait(1);
    for (;;) {
        s1st_11560();
        if (PAD_HOLD & 0x200) {
            x046_act_fill();
            break;
        }
        if (PAD_HOLD & 0x400)
            break;
        if (PAD_HOLD & 0x100)
            break;
        if (PAD_PRESS & 0x1000) {
            AT_ROW--;
            moved = 1;
        }
        if (PAD_PRESS & 0x2000) {
            AT_ROW++;
            moved = 1;
        }
        if (moved) {
            moved = 0;
            n = AT_ROW + 5;
            AT_ROW = n - s1st_div(n, 5) * 5;
            x003_export33(arrow, 0, AT_ROW * 16, 3);
        }
        if (PAD_EDGE & 0x40) {
            x046_act_fill();
            x046_show_c4(AT_SPELL);
            x046_show_c0(AT_ACT0);
        }
        switch (AT_ROW) {
        case 0:
            v = AT_ACT0;
            do
                v = x046_step_lr(PAD_PRESS, v, 9);
            while (!x014_anim_find(SIDE0, ACT_ID(v)));
            if (v != AT_ACT0) {
                x046_show_c0(v);
                AT_ACT0 = v;
            }
            break;
        case 1:
            v = AT_ACT1;
            do
                v = x046_step_lr(PAD_PRESS, v, 9);
            while (!x014_anim_find(SIDE1, ACT_ID(v)));
            if (v != AT_ACT1) {
                x046_show_c1(v);
                AT_ACT1 = v;
            }
            break;
        case 2:
            v = x046_step_10(PAD_PRESS, AT_RCV, 100);
            if (v != AT_RCV) {
                x046_show_c2(v);
                AT_RCV = v;
            }
            break;
        case 3:
            v = x046_step_10(PAD_PRESS, AT_DMG, 100);
            if (v != AT_DMG) {
                x046_show_c3(v);
                AT_DMG = v;
            }
            break;
        case 4:
            v = x046_step_10(PAD_PRESS, AT_SPELL, 0x104);
            if (v != AT_SPELL) {
                x046_show_c4(v);
                AT_SPELL = v;
            }
            break;
        }
        s1st_frame_wait(1);
    }
    x046_put1(1);
    if (PAD_HOLD & 0x600) {
        MEM16(X014_VAR(100)) = ACT_ID(AT_ACT0);
        MEM16(X014_VAR(101)) = AT_DMG ? ACT_ID(AT_ACT1) : 16;
        MEM8(X014_VAR(107)) = AT_RCV ? 0 : 1;
        MEM8(X014_VAR(108)) = MEMS16(X014_VAR(100)) == 96 ? 1 : 0;
        MEM16(X014_VAR(121)) = AT_SPELL;
        MEM16(X014_VAR(122)) = AT_DMG ? 2 : 0;
        if (SIDE0 && MEM8(GS + 0xFA)) {
            s1st_load_file(0x1E3, 0x060A0000);
            x045_action(MEMS16(SIDE0 + 68), MEMS16(X014_VAR(121)), MEMS16(X014_VAR(100)), &clip[0], &clip[1]);
            MEM32(X014_VAR(94) + 60) = clip[0];
            MEM32(X014_VAR(94) + 64) = clip[1];
        }
        if (AT_SPELL) {
            MEM16(X014_VAR(118)) = x046_id_value((u16)AT_SPELL);
            x014_effect_load(MEMS16(X014_VAR(118)));
            s1st_load_wait();
        }
        x046_put4(27, (s16)AT_RCV, (s16)AT_DMG, (s16)AT_SPELL);
        if (SIDE1) {
            if (AT_RCV) {
                x046_put2(36, MEMS16(SIDE1 + 68));
                x046_put2(34, (s16)AT_RCV);
                x046_put2(30, 0x8BE);
            } else if (!AT_DMG) {
                x046_put2(36, MEMS16(SIDE1 + 68));
                x046_put2(30, x014_miss_kind(MEMS16(SIDE1 + 68)) == 1 ? 0x8D0 : 0x8CF);
            }
            if (AT_RCV == 3) {
                x046_put2(38, 69);
                x046_put2(30, 0x8A9);
            }
            if (AT_RCV == 2) {
                if (!x002_record(MEMS16(SIDE0 + 68))[0x97])
                    x002_nibble_set(MEMS16(SIDE0 + 68) * 4, 1);
                if (!x002_record(MEMS16(SIDE1 + 68))[0x97])
                    x002_nibble_set(MEMS16(SIDE1 + 68) * 4, 1);
                x046_put3(9, 100, 10);
            }
            if (PAD_HOLD & 0x10) {
                x046_put3(53, MEMS16(SIDE0 + 68), 10);
                x046_put3(55, MEMS16(SIDE1 + 68), 10);
            }
        }
        if (SIDE0 && AT_DMG) {
            x046_put2(36, MEMS16(SIDE0 + 68));
            x046_put2(34, (s16)AT_DMG);
            x046_put2(30, 0x8BE);
        }
    }
    x046_put1(32);
    x046_put1(-1);
    x003_window_close(WIN_C);
    MEM8(X014_VAR(94) + 37) = 0;
    while (PAD_HOLD)
        s1st_frame_wait(1);
}
