/* The scene library: object callbacks (follow, face), the light and colour debug editors, and the debug camera (S3
 * scene files, X1*.BIN at 0x0605E000; tools/decomp/scenes.py; written from X1AHIRU from 0x0605F62C on).
 *
 * The debug tools run on the second pad (0x060214BA; SF3's pad bits: 0x1000 up, 0x2000 down, 0x4000 left, 0x8000
 * right, 0x0800 Start, 0x0400 A, 0x0100 B, 0x0200 C, 0x0040 X, 0x0020 Y, 0x0010 Z, 0x0008 L, 0x0080 R). With flag
 * 0x110 a scene's light editor task (sc_light_edit) works on X006's light (export 29, sc_light): its direction and
 * point (flag 0x112 clear) or its 32-colour table (flag 0x112 set), shown as an arrow model and numbers; with flag
 * 0x13E it edits the RBG0 palette's colour offset (sc_rbg0_edit) or the colour-calculation ratios (sc_ratio_edit)
 * instead. The debug camera (sc_camdbg, sc_camdbg_objs) puts two objects on X022's camera rig (eye and target) and
 * moves them with both pads until Start (sc_camdbg_task).
 *
 * Held back (LIB_HELD, inside #if 0): 0x0605F744 and 0x06060670, whose starts scenes.py's finder misses: the word
 * before each is the low half of a literal that reads as a branch (0x0600A6F0 -> "bra", 0x0602A33C -> "bra"), so
 * _in_delay_slot() takes the function's first instruction for its delay slot and drops the start. 0x0605F744 is then
 * not found at all; 0x06060670 is found 2 bytes late, at its second push (the batch's cluster 0x06060672), where a C
 * function would run after the original's first push and return one stack word short. With _in_delay_slot() ignoring
 * words inside a literal pool, LIB_HELD becomes LIB and the #if 0 lines go (both were tested with that change). */
#include "scene.h"


/* calls, declared with the registers they read (funcdiff compares only those) */
#define s1st_15620          CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_15650          CALLF(0x06015650, s32, (void))         /* the matrix popped */
#define s1st_15676          CALLF(0x06015676, void, (void))        /* the unit matrix pushed */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point (x, y, z) through the matrix */
#define s1st_FAE8           CALLF(FN1ST(0x0600FAE8), void, (void))
#define s1st_CC60           CALLF(FN1ST(0x0600CC60), void, (u32))         /* the matrix loaded */
#define s1st_15740          CALLF(FN1ST(0x06015740), void, (u32))         /* a model drawn */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan: dz, dx) */
#define s1st_divfx          CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_E59C           CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define s1st_isqrt          CALLF(FN1ST(0x0600A6B8), s32, (s32))          /* integer square root */
#define s1st_sqrtfx         CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* square root << 8 (of a 16.16 square) */
#define s1st_copy           CALLF(FN1ST(0x06016ED4), void, (const void *, u32, s32))   /* (source, destination, bytes) */
#define s1st_print_fixed    CALLF(FN1ST(0x0600CB34), void, (s32, u32))    /* a 16.16 number at a text cell (debug) */
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (u32, s32))    /* the colour offset back to 0 (layers, frames) */
#define x002_cut_begin      CALLF(0x0602A330, s32, (void))         /* X002 export 68 (cutscene_begin) */
#define x002_cut_end        CALLF(0x0602A33C, s32, (void))         /* X002 export 69 (cutscene_end) */
#define x006_light          CALLF(0x06043E5C, u8 *, (void))        /* X006 export 29: the light record */
#define x006_light_set_vec  CALLF(0x06043E44, void, (s32, s32, s32))   /* X006 export 27 */
#define x022_actor_anim     CALLF(0x060701B0, s32, (s32, s32))     /* X022 export 36 (actor_set_anim) */
#define x022_actor_obj      CALLF(0x06070150, u8 *, (s32))         /* X022 export 28 (actor_get): an actor's object */
#define x022_rig_start      CALLF(0x060702DC, s32, (void))         /* X022 export 61: the camera rig's task */
#define x022_rig_bind       CALLF(0x060702E8, s32, (u8 *, u8 *, s32))   /* X022 export 62: its eye and target */
#define x022_rig_stop       CALLF(0x060702F4, s32, (void))         /* X022 export 63 */
#define x005_move_to        CALLF(0x0603C930, void, (u8 *, s32, s32, s32))   /* export 4 */

#define PAD1                MEMS16(0x060214AC)     /* the pad held */
#define PAD2                MEMS16(0x060214BA)     /* the second pad held: the debug tools' */
#define CAMERA_POS          0x06023AE0             /* the camera's position (16.16 x, y, z) */
#define CAMERA_AT           0x06023AD0             /* the point it looks at */
#define FADE_LAYERS         MEM32(0x06023AF0)      /* the scene system's fade layers and length */
#define FADE_FRAMES         MEM32(0x06023AF4)
#define SGL_BUSY            0x060FFC13             /* byte: SGL's work byte, waited on */
#define X005_VIEW           ((u8 *)MEM32(0x0603CA20))   /* X005's data slot 24: the view angles (s16 x, y) */
#define X005_DIST           ((u8 *)MEM32(0x0603CA2C))   /* X005's data slot 25: the view distance (16.16) */
#define CLAMP31(v)          ((v) > 31 ? 31 : (v) < 0 ? 0 : (v))
/* loops left as written: GCC's trip-count and final-pointer arithmetic doubles sc_movmem (138 bytes for a 76 slot) */
#define NO_LOOP_MATH        __attribute__((optimize("no-tree-scev-cprop", "no-ivopts")))

/* a value stepped by the second pad's buttons b1 (+d) and b2 (-d), at most every 4 frames unless R is held */
#define PAD2_STEP(v, wait, b1, b2, d) do {                                                                              \
        if (!(wait) || (PAD2 & 0x80)) {                                                                                \
            s32 p_ = PAD2;                                                                                             \
            if (p_ & (b1))                                                                                             \
                (v) += (d);                                                                                            \
            else if (p_ & (b2))                                                                                        \
                (v) -= (d);                                                                                            \
            (wait) = 4;                                                                                                \
        }                                                                                                              \
    } while (0)
#define COUNT_DOWN(v)       do { if ((v) > 0) (v)--; } while (0)
/* on flips each time the button goes down (held: it was down last frame) */
#define TOGGLE(down, on, held) do {                                                                                     \
        if (down) {                                                                                                    \
            if (!(held)) {                                                                                             \
                (on) = !(on);                                                                                          \
                (held) = 1;                                                                                            \
            }                                                                                                          \
        } else                                                                                                         \
            (held) = 0;                                                                                                \
    } while (0)
/* Start awaited, then the help's rows (7-26) blanked */
#define WAIT_START_CLEAR() do {                                                                                         \
        s32 i_;                                                                                                        \
        while (!(PAD1 & 0x800))                                                                                        \
            s1st_wait_frames(1);                                                                                       \
        for (i_ = 7; i_ <= 26; i_++)                                                                                   \
            s1st_debug_print(sc_blank_line, 16, i_);                                                                   \
    } while (0)

LIBSYM(X1AHIRU, 0x0605F944) extern char sc_s_rgb_head[];       /* "No   R  G  B" */
LIBSYM(X1AHIRU, 0x0605F954) extern char sc_s_space[];          /* " " */
LIBSYM(X1AHIRU, 0x0605F958) extern char sc_s_arrow[];          /* "->" */
LIBSYM(X1AHIRU, 0x0605F95C) extern char sc_s_pnts[];           /* "Pnts:" */
LIBSYM(X1AHIRU, 0x0605F964) extern char sc_s_tpol[];           /* "TPol:" */
LIBSYM(X1AHIRU, 0x0605F96C) extern char sc_s_dpol[];           /* "DPol:" */
LIBSYM(X1AHIRU, 0x0605FF58) extern void sc_colour_shift(s32 dr, s32 dg, s32 db, u16 *c);   /* lib_field1.c (a copy) */
LIBSYM(X1AHIRU, 0x0605FFF0) extern char sc_s_rbg0_r[];         /* "RBG0 R" */
LIBSYM(X1AHIRU, 0x0605FFF8) extern char sc_s_rbg0_g[];         /* "RBG0 G" */
LIBSYM(X1AHIRU, 0x06060000) extern char sc_s_rbg0_b[];         /* "RBG0 B" */
LIBSYM(X1AHIRU, 0x06060214) extern char sc_s_rbg_rate[];       /* "RBG_RATE" */
LIBSYM(X1AHIRU, 0x06060220) extern char sc_s_nbg_rate[];       /* "NBG_RATE" */
LIBSYM(X1AHIRU, 0x0606022C) extern char sc_s_spr_rate[];       /* "SPR_RATE" */
LIBSYM(X1AHIRU, 0x060604DC) extern u8 sc_camdbg_cast[];        /* the debug camera's cutscene actors (61, 62) */
LIBSYM(X1AHIRU, 0x06060670) extern void sc_camdbg_pad(u32 pad, u8 *o);   /* held below */
LIBSYM(X1AHIRU, 0x060608D8) extern char sc_s_disp_on[];        /* "PAD_C: Disp On " */
LIBSYM(X1AHIRU, 0x060608E8) extern char sc_s_pad2[];           /* "PAD_2:" */
LIBSYM(X1AHIRU, 0x060608F0) extern char sc_s_pad1[];           /* "PAD_1:" */
LIBSYM(X1AHIRU, 0x060608F8) extern char sc_s_cam_pos[];        /* "CAM POS" */
LIBSYM(X1AHIRU, 0x06060900) extern char sc_s_cp_x[];           /* "CP X:" */
LIBSYM(X1AHIRU, 0x06060908) extern char sc_s_cp_y[];
LIBSYM(X1AHIRU, 0x06060910) extern char sc_s_cp_z[];
LIBSYM(X1AHIRU, 0x06060918) extern char sc_s_cam_trg[];        /* "CAM TRG" */
LIBSYM(X1AHIRU, 0x06060920) extern char sc_s_ct_x[];           /* "CT X:" */
LIBSYM(X1AHIRU, 0x06060928) extern char sc_s_ct_y[];
LIBSYM(X1AHIRU, 0x06060930) extern char sc_s_ct_z[];
LIBSYM(X1AHIRU, 0x06060938) extern char sc_s_angle_x[];        /* "ANGLE X:" */
LIBSYM(X1AHIRU, 0x06060944) extern char sc_s_angle_y[];
LIBSYM(X1AHIRU, 0x06060950) extern char sc_s_distance[];       /* "DISTANCE:" */
LIBSYM(X1AHIRU, 0x0606095C) extern char sc_s_help_z[];         /* "PAD_Z : Change Control" */
LIBSYM(X1AHIRU, 0x06060974) extern char sc_s_help_c[];         /* "PAD_C: Disp Off" */
LIBSYM(X1AHIRU, 0x06060984) extern char sc_s_help_tr[];        /* "PAD_TR : Speed Up" */
LIBSYM(X1AHIRU, 0x06060998) extern char sc_s_help_tl[];        /* "PAD_TL : Translation Mode" */
LIBSYM(X1AHIRU, 0x060609B4) extern char sc_s_help_xa[];        /* "PAD_X,A : Zoom In,Out" */
LIBSYM(X1AHIRU, 0x060609CC) extern char sc_s_help_s[];         /* "PAD_S : Exit" */
LIBSYM(X1AHIRU, 0x06061D74) extern u8 sc_light_arrow[];        /* the light editor's arrow (SGL PDATA) */
LIBSYM(X1AHIRU, 0x06061D88) extern s16 sc_ledit_delay;         /* frames to the next repeat */
LIBSYM(X1AHIRU, 0x06061D8A) extern s16 sc_ledit_ramp;          /* the point's repeat ramp (12: every frame) */
LIBSYM(X1AHIRU, 0x06061D8C) extern s16 sc_ledit_sel;           /* the colour table's entry (0-31) */
LIBSYM(X1AHIRU, 0x06061D8E) extern s16 sc_ledit_saved;         /* that entry while it shows red (-1 none) */
LIBSYM(X1AHIRU, 0x06061D90) extern s8 sc_rbg0_r;               /* the RBG0 palette's colour offset */
LIBSYM(X1AHIRU, 0x06061D91) extern s8 sc_rbg0_g;
LIBSYM(X1AHIRU, 0x06061D92) extern s8 sc_rbg0_b;
LIBSYM(X1AHIRU, 0x06061D94) extern s32 sc_rbg0_wait_r;         /* their repeat delays */
LIBSYM(X1AHIRU, 0x06061D98) extern s32 sc_rbg0_wait_g;
LIBSYM(X1AHIRU, 0x06061D9C) extern s32 sc_rbg0_wait_b;
LIBSYM(X1AHIRU, 0x06061DA0) extern s8 sc_ratio_rbg;            /* the colour-calculation ratios' offsets */
LIBSYM(X1AHIRU, 0x06061DA1) extern s8 sc_ratio_nbg;
LIBSYM(X1AHIRU, 0x06061DA2) extern s8 sc_ratio_spr;
LIBSYM(X1AHIRU, 0x06061DA4) extern s32 sc_ratio_wait_rbg;      /* their repeat delays */
LIBSYM(X1AHIRU, 0x06061DA8) extern s32 sc_ratio_wait_nbg;
LIBSYM(X1AHIRU, 0x06061DAC) extern s32 sc_ratio_wait_spr;
LIBSYM(X1AHIRU, 0x06061DB4) extern char *sc_blank_line;        /* 29 spaces */
LIBSYM(X1AHIRU, 0x06061DB8) extern u8 sc_cam_swap;             /* the debug camera's pads swapped (Z) */
LIBSYM(X1AHIRU, 0x06061DB9) extern u8 sc_cam_swap_held;
LIBSYM(X1AHIRU, 0x06061DBA) extern u8 sc_cam_hide;             /* its display hidden (C) */
LIBSYM(X1AHIRU, 0x06061DBB) extern u8 sc_cam_hide_held;
LIBSYM(X1AHIRU, 0x06061E30) extern u16 sc_gouraud_cols[4];     /* a Gouraud table entry on its way to VDP1 */
LIBSYM(X1AHIRU, 0x06061E38) extern s32 sc_ledit_pos[3];        /* the arrow's place (in the light's matrix) */
LIBSYM(X1AHIRU, 0x06062058) extern u8 *sc_map_header;          /* the map's header (MPD), *(*0x00290000) */
LIBSYM(X1AHIRU, 0x060632F0) extern u8 *sc_light;               /* X006's light record (export 29) */
LIBSYM(X1AHIRU, 0x06063300) extern u16 sc_rbg0_pal[256];       /* the RBG0 palette with the offset */
LIBSYM(X1AHIRU, 0x06063500) extern u8 *sc_cam_eye;             /* the debug camera's eye and target objects */
LIBSYM(X1AHIRU, 0x06063504) extern u8 *sc_cam_tgt;

void sc_rbg0_edit(void);                            /* below, called before they are defined */
void sc_rbg0_upload(void);
void sc_ratio_edit(void);
void sc_camdbg_task(void);
void sc_movmem(u32 *dst, const u32 *src, s32 n);

/* object callback: while its target (+108) is +104 units away or more, a move 16 units toward it scaled by +104
 * (dx 16 / +104, not by the distance) and animation 2, else animation 1; 1 */
LIB(X1AHIRU, 0x0605F62C) s32 sc_cb_follow(u8 *o)
{
    u8 *t = *(u8 **)(o + 108);
    s32 dx, dz, near, q, nx;

    if (!t)
        return 1;
    dx = (s32)(MEM32(t + 12) - MEM32(o + 12)) / 0x10000;
    dz = (s32)(MEM32(t + 20) - MEM32(o + 20)) / 0x10000;
    if (s1st_isqrt((s32)((u32)dx * dx + (u32)dz * dz)) >= (near = MEMS16(o + 104))) {
        q = s1st___sdivsi3((s32)(0x100000u * dx), near);
        nx = MEM32(o + 12) + q;
        q = s1st___sdivsi3((s32)(0x100000u * dz), near);
        x005_move_to(o, nx, MEM32(o + 16), MEM32(o + 20) + q);
        x005_obj_set_anim(o, 2);
    } else
        x005_obj_set_anim(o, 1);
    return 1;
}

/* object callback: turned (+8) toward its target (+108), at most 0x1000 a frame, bit 0 of +98 cleared; 1 */
LIB(X1AHIRU, 0x0605F6E4) s32 sc_cb_face(u8 *o)
{
    u8 *t = *(u8 **)(o + 108);
    s32 a, d, cur;

    if (t) {
        MEM8(o + 98) &= 0xFE;
        a = s1st_atan(MEM32(t + 20) - MEM32(o + 20), MEM32(t + 12) - MEM32(o + 12));
        cur = MEMS16(o + 8);
        d = (s16)((s16)a - cur);
        if (d) {
            if (d > 0x1000)
                d = 0x1000;
            if (d < -0x1000)
                d = -0x1000;
            MEM16(o + 8) = d + cur;
        }
    }
    return 1;
}

/* X1AHIRU 0x0605F744, the object callback that turns toward the angle +104: sc_call_face_home (lib_town2.c) */

/* a model (SGL PDATA) drawn at pos, turned by ang (z, then y, then x; 0 skipped) and scaled, in a matrix of its own
 * (nothing for model 0) */
LIB(X1AHIRU, 0x0605F780) void sc_model_draw(u32 model, const s32 *pos, const s32 *scale, const s16 *ang)
{
    if (!model)
        return;
    s1st_15620();
    s1st_055BC(pos[0], pos[1], pos[2]);
    if (ang[2])
        s1st_09B54(ang[2]);
    if (ang[1])
        s1st_09ADC(ang[1]);
    if (ang[0])
        s1st_09A64(ang[0]);
    s1st_156F0(scale[0], scale[1], scale[2]);
    s1st_15740(model);
    s1st_15650();
}

/* Gouraud table entry idx (VDP1 0x25C7FF00 + 8 idx): the colour four times */
LIB(X1AHIRU, 0x0605F818) void sc_gouraud_set(s32 idx, u32 rgb)
{
    u32 at = 0x25C7FF00 + (s16)idx * 8;

    sc_gouraud_cols[0] = rgb;
    sc_gouraud_cols[1] = rgb;
    sc_gouraud_cols[2] = rgb;
    sc_gouraud_cols[3] = rgb;
    s1st_copy(sc_gouraud_cols, at, 8);
}

/* the light's 32 colours (+38) into the Gouraud table's first 32 entries */
LIB(X1AHIRU, 0x0605F858) void sc_light_gouraud(void)
{
    s32 i;

    for (i = 0; i <= 31; i++)
        sc_gouraud_set(i, MEM16(sc_light + 38 + 2 * i));
}

/* a light colour (RGB555, bit 15 cleared) moved by (dr, dg, db), each part kept within 0-31 */
LIB(X1AHIRU, 0x0605F898) void sc_light_colour_shift(s32 dr, s32 dg, s32 db, u16 *c)
{
    u32 v = *c;
    s16 r = (v & 31) + dr, g = ((v >> 5) & 31) + dg, b = ((v >> 10) & 31) + db;

    r = CLAMP31(r);
    g = CLAMP31(g);
    b = CLAMP31(b);
    *c = b << 10 | g << 5 | r;
}

/* X006's light record kept (sc_light) */
LIB(X1AHIRU, 0x0605F928) void sc_light_fetch(void)
{
    sc_light = x006_light();
}

/* the light editor (a task, second pad): with flag 0x13E the RBG0 offset or (flag 0x110) the ratio editor instead;
 * else only with flag 0x110. Start puts the light's turn back to the map's. Flag 0x112 clear: up/down and left/right
 * turn the light (+32, +34), X/A and Z/C move its point (+0, +8: 8.0 at once, then every 4 frames, then every
 * frame). Flag 0x112 set: the colour table (+38): down/up pick an entry, X/A, Y/B, Z/C its red, green, blue (L: all
 * 32; Start: the map's colours back), left shows it red; the entry and its neighbours shown. Then the arrow drawn at
 * the light's point, the angles, SGL's point and polygon counts and the point shown, and the light's vector set. */
LIB(X1AHIRU, 0x0605F974) void sc_light_edit(void)
{
    s32 pt[3], scale[3];
    s32 p, i, j, sel, c, moved, dr, dg, db;
    s16 v;
    u8 *l, *h;

    if (x002_flag_test(0x13E) == 1) {
        if (!x002_flag_test(0x110)) {
            sc_rbg0_edit();
            s1st_task_add(sc_rbg0_upload, 0);
        } else
            sc_ratio_edit();
        return;
    }
    if (!x002_flag_test(0x110))
        return;
    if (PAD2 & 0x0800) {
        l = sc_light;
        h = sc_map_header;
        MEM16(l + 32) = MEM16(MEM32(h + 8));
        MEM16(l + 34) = MEM16(MEM32(h + 8) + 2);
    }
    if (!x002_flag_test(0x112)) {
        p = PAD2;
        if (p & 0x1000)
            MEM16(sc_light + 32) += 0x2D8;
        else if (p & 0x2000)
            MEM16(sc_light + 32) -= 0x2D8;
        p = PAD2;
        if (p & 0x4000)
            MEM16(sc_light + 34) += 0x2D8;
        else if (p & 0x8000)
            MEM16(sc_light + 34) -= 0x2D8;
        if (!sc_ledit_delay || sc_ledit_ramp == 12) {
            moved = 0;
            p = PAD2;
            if (p & 0x40) {
                MEM32(sc_light) += 0x80000;
                moved = 1;
            } else if (p & 0x400) {
                MEM32(sc_light) -= 0x80000;
                moved = 1;
            }
            p = PAD2;
            if (p & 0x10) {
                MEM32(sc_light + 8) += 0x80000;
                moved = 1;
            } else if (p & 0x200) {
                MEM32(sc_light + 8) -= 0x80000;
                moved = 1;
            }
            if (moved) {
                v = sc_ledit_ramp + 4;
                sc_ledit_ramp = v > 12 ? 12 : v;
                sc_ledit_delay = 4;
            } else {
                sc_ledit_ramp = 0;
                sc_ledit_delay = 0;
            }
        }
    } else {
        if (sc_ledit_saved != -1)
            MEM16(sc_light + 38 + 2 * sc_ledit_sel) = sc_ledit_saved;
        p = PAD2;
        if (p & 0x0800) {
            if (p & 8) {
                for (i = 0; i <= 31; i++)
                    MEM16(sc_light + 38 + 2 * i) = MEM16(MEM32(sc_map_header + 4) + 2 * i);
            } else {
                sel = sc_ledit_sel;
                MEM16(sc_light + 38 + 2 * sel) = MEM16(MEM32(sc_map_header + 4) + 2 * sel);
            }
        }
        if (!sc_ledit_delay || (PAD2 & 0x80)) {
            dr = dg = db = 0;
            p = PAD2;
            if (p & 0x40)
                dr = 1;
            else if (p & 0x400)
                dr = -1;
            p = PAD2;
            if (p & 0x20)
                dg = 1;
            else if (p & 0x100)
                dg = -1;
            p = PAD2;
            if (p & 0x10)
                db = 1;
            else if (p & 0x200)
                db = -1;
            if (PAD2)
                sc_ledit_delay = 3;
            p = PAD2;
            if (p & 0x2000) {
                v = sc_ledit_sel + 1;
                sc_ledit_sel = v > 31 ? 31 : v;
            } else if (p & 0x1000) {
                v = sc_ledit_sel - 1;
                sc_ledit_sel = v < 0 ? 0 : v;
            }
            if (PAD2 & 8) {
                for (i = 0; i <= 31; i++)
                    sc_light_colour_shift(dr, dg, db, (u16 *)(sc_light + 38 + 2 * i));
            } else
                sc_light_colour_shift(dr, dg, db, (u16 *)(sc_light + 38 + 2 * sc_ledit_sel));
        }
        sc_ledit_saved = -1;
        if (PAD2 & 0x4000) {
            l = sc_light + 38 + 2 * sc_ledit_sel;
            sc_ledit_saved = MEM16(l);
            MEM16(l) = 31;
        }
        sc_light_gouraud();
        s1st_debug_print(sc_s_rgb_head, 28, 13);
        for (i = 0; i <= 2; i++) {
            sel = sc_ledit_sel;
            if ((sel == 0 && i == 0) || (sel == 31 && i == 2)) {
                for (j = 0; j <= 12; j++)
                    s1st_debug_print(sc_s_space, j + 28, i + 14);
            } else {
                c = MEM16(sc_light + 36 + 2 * (sel + i));
                s1st_debug_print_dec((c >> 10) & 31, 32, i + 14);
                s1st_debug_print_dec((c >> 5) & 31, 29, i + 14);
                s1st_debug_print_dec(c & 31, 26, i + 14);
                s1st_debug_print_dec(sc_ledit_sel + (i - 1), 22, i + 14);
                if (i == 1)
                    s1st_debug_print(sc_s_arrow, 26, i + 14);
            }
        }
    }
    COUNT_DOWN(sc_ledit_delay);
    sc_ledit_pos[0] = 0x3C0000;
    sc_ledit_pos[1] = 0x100000;
    sc_ledit_pos[2] = 0xF00000;
    s1st_CC60((u32)sc_light + 104);
    s1st_FAE8();
    s1st_09BCC(sc_ledit_pos[0], sc_ledit_pos[1], sc_ledit_pos[2], pt);
    s1st_CC60((u32)sc_light + 104);
    scale[0] = 0x10000;
    scale[1] = 0x10000;
    scale[2] = 0x10000;
    sc_model_draw((u32)sc_light_arrow, pt, scale, (s16 *)(sc_light + 32));
    s1st_debug_print_hex(MEMS16(sc_light + 32), 32, 22);
    s1st_debug_print_hex(MEMS16(sc_light + 34), 32, 23);
    l = sc_light;
    x006_light_set_vec(MEM32(l), MEM32(l + 4), MEM32(l + 8));
    s1st_debug_print_hex(MEM16(0x060FFC76), 32, 2);
    s1st_debug_print(sc_s_pnts, 30, 2);
    s1st_debug_print_hex(MEM16(0x060FFC74), 32, 3);
    s1st_debug_print(sc_s_tpol, 30, 3);
    s1st_debug_print_hex(MEM16(0x060FFCA4), 32, 4);
    s1st_debug_print(sc_s_dpol, 30, 4);
    c = s1st_text_cell_addr(29, 25);
    s1st_print_fixed(MEM32(sc_light), c);
    c = s1st_text_cell_addr(29, 26);
    s1st_print_fixed(MEM32(sc_light + 8), c);
}

/* the RBG0 offset editor (second pad; Start zeroes it): X/A, Y/B, Z/C step red, green, blue; shown, and the map's
 * palette (header +60) copied with the offset (bit 15 set) for sc_rbg0_upload */
LIB(X1AHIRU, 0x06060008) void sc_rbg0_edit(void)
{
    s32 i;

    if (PAD2 & 0x0800) {
        sc_rbg0_r = 0;
        sc_rbg0_g = 0;
        sc_rbg0_b = 0;
    }
    PAD2_STEP(sc_rbg0_r, sc_rbg0_wait_r, 0x40, 0x400, 1);
    PAD2_STEP(sc_rbg0_g, sc_rbg0_wait_g, 0x20, 0x100, 1);
    PAD2_STEP(sc_rbg0_b, sc_rbg0_wait_b, 0x10, 0x200, 1);
    COUNT_DOWN(sc_rbg0_wait_r);
    COUNT_DOWN(sc_rbg0_wait_g);
    COUNT_DOWN(sc_rbg0_wait_b);
    s1st_debug_print(sc_s_rbg0_r, 24, 20);
    s1st_debug_print_dec(sc_rbg0_r, 24, 21);
    s1st_debug_print(sc_s_rbg0_g, 24, 22);
    s1st_debug_print_dec(sc_rbg0_g, 24, 23);
    s1st_debug_print(sc_s_rbg0_b, 24, 24);
    s1st_debug_print_dec(sc_rbg0_b, 24, 25);
    s1st_dma_copy(sc_rbg0_pal, MEM32(sc_map_header + 60), 0x200);
    for (i = 0; i <= 255; i++)
        sc_colour_shift(sc_rbg0_r, sc_rbg0_g, sc_rbg0_b, sc_rbg0_pal + i);
}

/* a task: sc_rbg0_pal to colour RAM +0x800 once SGL's byte isn't 1, then the task removed */
LIB(X1AHIRU, 0x060601D4) void sc_rbg0_upload(void)
{
    if (MEMS8(SGL_BUSY) == 1)
        return;
    s1st_dma_copy(0x25F00800, sc_rbg0_pal, 0x200);
    s1st_task_remove(sc_rbg0_upload);
}

/* the colour-calculation ratio editor (second pad; Start zeroes it): X/A, Y/B, Z/C step the offsets added to the
 * map's RBG0, NBG and sprite ratios (header +28: +18, +20, +22; the sprites' from header +12's +12 when +28's first
 * word is -1), set as system bytes 5, 1 and -7 (or -5) and shown with 31 less each */
LIB(X1AHIRU, 0x06060238) void sc_ratio_edit(void)
{
    s32 has, a, b, c;
    u8 *h, *t;

    has = MEMS16(MEM32(sc_map_header + 28)) != -1;
    if (PAD2 & 0x0800) {
        sc_ratio_rbg = 0;
        sc_ratio_nbg = 0;
        sc_ratio_spr = 0;
    }
    PAD2_STEP(sc_ratio_rbg, sc_ratio_wait_rbg, 0x40, 0x400, -1);
    PAD2_STEP(sc_ratio_nbg, sc_ratio_wait_nbg, 0x20, 0x100, -1);
    PAD2_STEP(sc_ratio_spr, sc_ratio_wait_spr, 0x10, 0x200, -1);
    COUNT_DOWN(sc_ratio_wait_rbg);
    COUNT_DOWN(sc_ratio_wait_nbg);
    COUNT_DOWN(sc_ratio_wait_spr);
    h = sc_map_header;
    t = (u8 *)MEM32(h + 28);
    a = (MEMS16(t + 18) + sc_ratio_rbg) & 31;
    b = (MEMS16(t + 20) + sc_ratio_nbg) & 31;
    c = ((has ? MEMS16(t + 22) : MEMS16(MEM32(h + 12) + 12)) + sc_ratio_spr) & 31;
    s1st_E59C(5, a);
    s1st_E59C(1, b);
    if (has)
        s1st_E59C(-7, c);
    s1st_debug_print(sc_s_rbg_rate, 24, 20);
    s1st_debug_print_dec(a + 1, 24, 21);
    s1st_debug_print_dec(31 - a, 20, 21);
    s1st_debug_print(sc_s_nbg_rate, 24, 22);
    s1st_debug_print_dec(b + 1, 24, 23);
    s1st_debug_print_dec(31 - b, 20, 23);
    if (!has)
        s1st_E59C(-5, c);
    s1st_debug_print(sc_s_spr_rate, 24, 24);
    s1st_debug_print_dec(c + 1, 24, 25);
    s1st_debug_print_dec(31 - c, 20, 25);
}

/* the debug camera as a cutscene: actors 61 (eye) and 62 (target) put at the camera's position and target on X022's
 * camera rig, moved with the pads (sc_camdbg_task) until Start; X002's cutscene_end's result */
LIB(X1AHIRU, 0x06060524) s32 sc_camdbg(void)
{
    u32 cast[18];

    sc_movmem(cast, (const u32 *)sc_camdbg_cast, 14);
    x002_cut_begin();
    x022_cutscene_start(cast);
    x022_actor_anim(62, 0);
    sc_cam_eye = x022_actor_obj(61);
    sc_cam_tgt = x022_actor_obj(62);
    MEM8(sc_cam_eye + 93) = 0;
    MEM8(sc_cam_tgt + 93) = 0;
    MEM32(sc_cam_eye + 12) = MEM32(CAMERA_POS);
    MEM32(sc_cam_eye + 16) = MEM32(CAMERA_POS + 4);
    MEM32(sc_cam_eye + 20) = MEM32(CAMERA_POS + 8);
    MEM32(sc_cam_tgt + 12) = MEM32(CAMERA_AT);
    MEM32(sc_cam_tgt + 16) = MEM32(CAMERA_AT + 4);
    MEM32(sc_cam_tgt + 20) = MEM32(CAMERA_AT + 8);
    x022_rig_start();
    x022_rig_bind(sc_cam_eye, sc_cam_tgt, 0);
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    s1st_task_add(sc_camdbg_task, 0x100);
    WAIT_START_CLEAR();
    s1st_task_remove(sc_camdbg_task);
    x022_rig_stop();
    return x002_cut_end();
}

/* one pad's move of a debug camera object: the pad's direction moves it (turned by the view's yaw) 4.0 (R held:
 * 12.0), Y/B up and down; X/A move the eye 4 (12) steps along the line from the eye to the target */
LIB(X1AHIRU, 0x06060670) void sc_camdbg_pad(u32 pad, u8 *o)
{
    s32 v[3], d[3], u[3];
    s32 step, dir, len, k, m0, m1, m2;
    u8 *e;

    pad = (u16)pad;
    v[0] = 0;
    v[1] = 0;
    step = (pad & 0x80) ? 0xC0000 : 0x40000;
    v[2] = 0;
    if (pad & 0xF000) {
        if (pad & 0x1000)
            dir = (pad & 0x8000) ? 0xA000 : (pad & 0x4000) ? 0x6000 : 0x8000;
        else if (pad & 0x2000)
            dir = (pad & 0x8000) ? 0xE000 : (pad & 0x4000) ? 0x2000 : 0;
        else
            dir = (pad & 0x8000) ? 0xC000 : (pad & 0x4000) ? 0x4000 : 0;
        dir = (s16)(dir - 0x8000 + MEMS16(X005_VIEW + 2));
        v[0] = 0;
        v[2] = step;
        s1st_15676();
        s1st_09ADC(dir);
        s1st_09BCC(v[0], v[1], v[2], v);
        s1st_15650();
    }
    if (pad & 0x20)
        v[1] = -step;
    else if (pad & 0x100)
        v[1] = step;
    MEM32(o + 12) += v[0];
    MEM32(o + 16) += v[1];
    MEM32(o + 20) += v[2];
    d[0] = MEM32(CAMERA_AT) - MEM32(CAMERA_POS);
    d[1] = MEM32(CAMERA_AT + 4) - MEM32(CAMERA_POS + 4);
    d[2] = MEM32(CAMERA_AT + 8) - MEM32(CAMERA_POS + 8);
    d[0] = s1st_divfx(0x400000, d[0]);
    d[1] = s1st_divfx(0x400000, d[1]);
    d[2] = s1st_divfx(0x400000, d[2]);
    m0 = s1st_mulfx(d[0], d[0]);
    m1 = s1st_mulfx(d[1], d[1]);
    m2 = s1st_mulfx(d[2], d[2]);
    len = s1st_sqrtfx(m0 + m1 + m2);
    u[0] = s1st_divfx(len, d[0]);
    u[1] = s1st_divfx(len, d[1]);
    u[2] = s1st_divfx(len, d[2]);
    k = step >> 16;
    if (pad & 0x40) {
        e = sc_cam_eye;
        MEM32(e + 12) += (u32)u[0] * k;
        MEM32(e + 16) += (u32)u[1] * k;
        MEM32(e + 20) += (u32)u[2] * k;
    } else if (pad & 0x400) {
        e = sc_cam_eye;
        MEM32(e + 12) -= (u32)u[0] * k;
        MEM32(e + 16) -= (u32)u[1] * k;
        MEM32(e + 20) -= (u32)u[2] * k;
    }
}

/* a task: the debug camera's target and eye moved with pad 1 and pad 2 (Z swaps them; L moves both with pad 1);
 * C hides the display, else the pads, places, view angles and distance and the help shown */
LIB(X1AHIRU, 0x060609DC) void sc_camdbg_task(void)
{
    s32 i, p;

    TOGGLE(PAD1 & 0x10, sc_cam_swap, sc_cam_swap_held);
    TOGGLE(PAD1 & 0x200, sc_cam_hide, sc_cam_hide_held);
    p = PAD1;
    if (p & 8) {
        sc_camdbg_pad((u16)p, sc_cam_tgt);
        sc_camdbg_pad((u16)PAD1, sc_cam_eye);
    } else if (!sc_cam_swap) {
        sc_camdbg_pad((u16)p, sc_cam_tgt);
        sc_camdbg_pad((u16)PAD2, sc_cam_eye);
    } else {
        sc_camdbg_pad((u16)PAD2, sc_cam_tgt);
        sc_camdbg_pad((u16)PAD1, sc_cam_eye);
    }
    if (sc_cam_hide) {
        for (i = 7; i <= 26; i++)
            if (i != 22)
                s1st_debug_print(sc_blank_line, 16, i);
        s1st_debug_print(sc_s_disp_on, 16, 22);
        return;
    }
    if (!sc_cam_swap) {
        s1st_debug_print(sc_s_pad2, 21, 7);
        s1st_debug_print(sc_s_pad1, 21, 12);
    } else {
        s1st_debug_print(sc_s_pad1, 21, 7);
        s1st_debug_print(sc_s_pad2, 21, 12);
    }
    s1st_debug_print(sc_s_cam_pos, 28, 7);
    s1st_debug_print_dec(MEMS32(sc_cam_eye + 12) / 0x10000, 28, 8);
    s1st_debug_print(sc_s_cp_x, 21, 8);
    s1st_debug_print_dec(MEMS32(sc_cam_eye + 16) / 0x10000, 28, 9);
    s1st_debug_print(sc_s_cp_y, 21, 9);
    s1st_debug_print_dec(MEMS32(sc_cam_eye + 20) / 0x10000, 28, 10);
    s1st_debug_print(sc_s_cp_z, 21, 10);
    s1st_debug_print(sc_s_cam_trg, 28, 12);
    s1st_debug_print_dec(MEMS32(sc_cam_tgt + 12) / 0x10000, 28, 13);
    s1st_debug_print(sc_s_ct_x, 21, 13);
    s1st_debug_print_dec(MEMS32(sc_cam_tgt + 16) / 0x10000, 28, 14);
    s1st_debug_print(sc_s_ct_y, 21, 14);
    s1st_debug_print_dec(MEMS32(sc_cam_tgt + 20) / 0x10000, 28, 15);
    s1st_debug_print(sc_s_ct_z, 21, 15);
    s1st_debug_print_hex(MEMS16(X005_VIEW), 28, 17);
    s1st_debug_print(sc_s_angle_x, 16, 17);
    s1st_debug_print_hex(MEMS16(X005_VIEW + 2), 28, 18);
    s1st_debug_print(sc_s_angle_y, 16, 18);
    s1st_debug_print_dec(MEMS32(X005_DIST) / 0x10000, 28, 19);
    s1st_debug_print(sc_s_distance, 16, 19);
    s1st_debug_print(sc_s_help_z, 16, 21);
    s1st_debug_print(sc_s_help_c, 16, 22);
    s1st_debug_print(sc_s_help_tr, 16, 23);
    s1st_debug_print(sc_s_help_tl, 16, 24);
    s1st_debug_print(sc_s_help_xa, 16, 25);
    s1st_debug_print(sc_s_help_s, 16, 26);
}

/* the debug camera on the caller's eye and target objects (no cutscene): bound to X022's camera rig, moved with the
 * pads (sc_camdbg_task) until Start; 1ST's task_remove's result */
LIB(X1AHIRU, 0x06060CF0) s32 sc_camdbg_objs(u8 *eye, u8 *tgt)
{
    sc_cam_eye = eye;
    sc_cam_tgt = tgt;
    x022_rig_bind(eye, tgt, 0);
    s1st_task_add(sc_camdbg_task, 0x100);
    WAIT_START_CLEAR();
    return s1st_task_remove(sc_camdbg_task);
}

/* SHC's block move: 16 words at a time (each block from its last word down), then n's remainder: n counts 16 for
 * each block, less the words of the last one (14: 16 + 2 words; 0: 32). The 16 words' copy (0x06060D8C) stays
 * original: the original's remainder jumps into its middle. */
LIB(X1AHIRU, 0x06060DDC) NO_LOOP_MATH void sc_movmem(u32 *dst, const u32 *src, s32 n)
{
    s32 k;

    for (;;) {
        for (k = 15; k >= 0; k--)
            dst[k] = src[k];
        n -= 16;
        src += 16;
        dst += 16;
        if (n <= 0)
            break;
    }
    for (k = -n - 1; k >= 0; k--)
        dst[k] = src[k];
}
LIBTAIL(X1AHIRU, 0x06060D8C, sc_movmem, sc_movmem_tail)   /* that copy: dropped when relinked (sf3.h TAIL) */
