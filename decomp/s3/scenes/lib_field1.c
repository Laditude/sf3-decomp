/* The scene library: a scene's start and its object lists' spawn, move and draw, the scenery's polygon attributes,
 * the scene-object wrappers around X005, and the light, wave, texture-animation and Gouraud helpers that follow them
 * (S3 scene files, X1*.BIN at 0x0605E000; tools/decomp/scenes.py; written from X1AHIRU below 0x0605F62C).
 *
 * Scenery records are 60 bytes: 8 models (SGL PDATA pointers by level of detail, model 0's bit 31 hides the record),
 * place (s16 +32/+34/+36, negated), turn (s16 +38/+40/+42), scale (16.16 +44/+48/+52), a tag (s16 +56) and flags
 * (+58). Two tables hold them: sc_scenery_main as X006 picks it (the scene's own start sets it) and sc_scenery (the
 * other layout, lib_objects.c); a place id's bit 0x2000 picks sc_scenery. A model's polygon attributes are SGL ATTR
 * records of 12 bytes: flag, sort, texno, atrb, colno, gstb, dir. A scene-object id above 0x3FFF is a list's first
 * object (id - 0x4000), else the object of that id (lib_objects.c's header slots 7 and 6). */
#include "scene.h"

#define s1st_15620          CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_15650          CALLF(0x06015650, s32, (void))         /* the matrix popped */
#define s1st_15676          CALLF(0x06015676, void, (void))        /* the unit matrix pushed */
#define s1st_1568A          CALLF(0x0601568A, void, (s32))         /* the matrix reset (identity) */
#define s1st_055BC          CALLF(0x060055BC, void, (s32, s32, s32))   /* the matrix translated */
#define s1st_09B54          CALLF(0x06009B54, void, (s32))         /* the matrix turned about z */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_156F0          CALLF(0x060156F0, void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_09BCC          CALLF(0x06009BCC, void, (s32, s32, s32, s32 *))   /* a point (x, y, z) through the matrix */
#define s1st_09D28          CALLF(0x06009D28, void, (void))
#define s1st_153F0          CALLF(0x060153F0, void, (void))
#define s1st_153D8          CALLF(0x060153D8, void, (void))
#define s1st_9BF8           CALLF(0x06009BF8, void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_FAE8           CALLF(0x0600FAE8, void, (void))
#define s1st_0A274          CALLF(0x0600A274, void, (s32 *))       /* the matrix stored (out) */
#define s1st_CC60           CALLF(0x0600CC60, void, (u32))         /* the matrix loaded */
#define s1st_C91C           CALLF(0x0600C91C, s32, (s32 *, s32))   /* a point and radius on screen: < 0 off it */
#define s1st_15740          CALLF(0x06015740, void, (u32))         /* a model drawn */
#define s1st_atan           CALLF(0x0600A6F0, s32, (s32, s32))     /* an angle (SGL's slAtan: dz, dx) */
#define s1st_divfx          CALLF(0x06005530, s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define s1st_mulfx          CALLF(0x0600A6AC, s32, (s32, s32))     /* 16.16 multiply */
#define s1st_sin            CALLF(0x06005804, s32, (s32))          /* SGL's slSin */
#define s1st_E59C           CALLF(0x0600E59C, void, (s32, s32))
#define s1st_handle_alloc   CALLF(0x06013C38, s32, (void))         /* a sprite handle (0x280: none) */
#define s1st_handle_layout  CALLF(0x06013A80, s32, (s32, s32, s32, s32, u32, s32))   /* a VDP1 texture slot laid out */
#define x005_alloc          CALLF(0x0603C984, u8 *, (void))        /* X005 export 11: an object */
#define x005_move_to        CALLF(0x0603C930, void, (u8 *, s32, s32, s32))   /* export 4 */
#define x005_set_script     CALLF(0x0603C93C, void, (u8 *, u32))   /* export 5 */
#define x005_wait_move      CALLF(0x0603C9F0, void, (u8 *))        /* export 20 */
#define x005_stop           CALLF(0x0603CA08, void, (u8 *))        /* export 22 */
#define x005_wait_script    CALLF(0x0603CA50, void, (u8 *))        /* export 28 */

#define CAMERA_POS          0x06023AE0             /* the camera's position (16.16 x, y, z) */
#define CAMERA_AT           0x06023AD0             /* the point it looks at */
#define CAMERA_ROLL         0x06023A1C             /* s16: its roll */
#define SGL_BUSY            0x060FFC13             /* byte: SGL's work byte, waited on */
#define BLANK_TEXTURE       0x060B0000             /* 8 x 8 words cleared for the tagged scenery */

/* a constant GCC keeps in a register (an empty asm hides its value): SC_OBJ's test and subtraction then share one
 * 0x4000, which brings the wrappers into their slots */
#define REG(v)              ({ s32 r_; __asm__("" : "=r"(r_) : "0"(v)); r_; })
/* the object of scene object `id` (a list's first from 0x4000 on), 0 if none */
#define SC_OBJ(id)          ({ s32 k_ = REG(0x4000); (id) >= k_ ? sc_list_obj((id) - k_) : sc_obj_by_id((s16)(id)); })
#define CLAMP31(v)          ((v) > 31 ? 31 : (v) < 0 ? 0 : (v))
#define NO_SIBCALL          __attribute__((optimize("no-optimize-sibling-calls")))

void sc_nop(void) __attribute__((noipa));          /* empty: kept so that the wait below calls it */
/* the X005 calls made as calls, not jumps (one epilogue: the slots are 4-8 bytes short otherwise) */
void sc_obj_script(s32 id, u32 script) NO_SIBCALL;
void sc_obj_stop(s32 id) NO_SIBCALL;
void sc_obj_wait_script(s32 id) NO_SIBCALL;
void sc_obj_move_to(s32 id, s32 x, s32 z) NO_SIBCALL;
void sc_obj_wait_move(s32 id) NO_SIBCALL;

LIBSYM(X1AHIRU, 0x0605E0D0) extern void sc_start_setup(void);   /* the scene's own set-up (each file its own) */
LIBSYM(X1AHIRU, 0x0605E3AC) extern const char sc_str_no_obj[];  /* "MODEL CANT GET OBJ" */
LIBSYM(X1AHIRU, 0x0605EC5C) extern void sc_matrix_place(const s32 *pos, const s16 *ang, const s32 *scale);
LIBSYM(X1AHIRU, 0x0605ECF0) extern u8 *sc_mobj_alloc(void);
LIBSYM(X1AHIRU, 0x0605EDD0) extern void sc_lists_frame(void);
LIBSYM(X1AHIRU, 0x0605EE14) extern u32 sc_obj_by_id(s32 id);
LIBSYM(X1AHIRU, 0x0605EE6C) extern u32 sc_list_obj(s32 n);
LIBSYM(X1AHIRU, 0x0605F03C) extern const char sc_str_obj_missing[];   /* "ERROR OBJ NOT EXIST.(MODEL)" */
LIBSYM(X1AHIRU, 0x06060EF8) extern s32 sc_light_z;             /* sc_light_put's place (16.16) */
LIBSYM(X1AHIRU, 0x06060EFC) extern s32 sc_light_y;
LIBSYM(X1AHIRU, 0x06060F00) extern s32 sc_light_x;
LIBSYM(X1AHIRU, 0x06060F08) extern s32 *sc_texanim;            /* the running texture animation (0 none) */
LIBSYM(X1AHIRU, 0x06061DBC) extern u8 sc_obj_dummy[];          /* the object sc_obj_get answers for a missing one */
LIBSYM(X1AHIRU, 0x06061E50) extern u16 sc_palette[256];        /* the shifted palette on its way to colour RAM */
LIBSYM(X1AHIRU, 0x06062050) extern s16 sc_scenery_main_count;
LIBSYM(X1AHIRU, 0x06062054) extern u8 *sc_scenery_main;        /* the scenery records where X006 reads them */
LIBSYM(X1AHIRU, 0x06062058) extern u8 *sc_map_header;          /* the map's header (MPD), *(*0x00290000) */
LIBSYM(X1AHIRU, 0x06062220) extern s16 sc_view_a;
LIBSYM(X1AHIRU, 0x06062228) extern s16 sc_view_c;
LIBSYM(X1AHIRU, 0x0606222A) extern s16 sc_view_d;
LIBSYM(X1AHIRU, 0x06062230) extern s32 sc_cam_matrix[12];      /* the camera's matrix, kept by sc_objs_move */
LIBSYM(X1AHIRU, 0x06062264) extern s16 sc_view_b;
LIBSYM(X1AHIRU, 0x06062266) extern s16 sc_scenery_count;
LIBSYM(X1AHIRU, 0x06062268) extern u8 sc_view_on;
LIBSYM(X1AHIRU, 0x0606226C) extern u8 *sc_scenery;            /* the map's scenery records (60 bytes each) */
LIBSYM(X1AHIRU, 0x060622B0) extern s32 sc_texanim_wait;        /* frames to its next step */
LIBSYM(X1AHIRU, 0x060622C0) extern s32 sc_wavy_table[512];     /* SGL's table at 0x06023B30 plus sc_wave (2 KB) */
LIBSYM(X1AHIRU, 0x06062AC0) extern s32 sc_wave[512];           /* sc_wave_make's sine values */
LIBSYM(X1AHIRU, 0x06060F04) extern u32 sc_wave_phase;           /* sc_wave_scroll's phase (16.16) */
LIBSYM(X1AHIRU, 0x060632C0) extern u8 *sc_texanim_attrs[8];    /* its polygon in each of the record's 8 models */
LIBSYM(X1AHIRU, 0x060632E0) extern s32 sc_texanim_at;          /* its next step (word index) */

/* nothing, 0 (a stub many header slots and hooks point at) */
LIB(X1AHIRU, 0x0605E06C) s32 sc_ret0(void)
{
    return 0;
}

/* a scene's start (header slot 0): its own set-up, then its object lists moved and drawn each frame (a task); 0 */
LIB(X1AHIRU, 0x0605E1E4) s32 sc_start_lists(void)
{
    sc_start_setup();
    s1st_task_add(sc_lists_frame, 0x100);
    return 0;
}

/* nothing (called while SGL is busy) */
LIB(X1AHIRU, 0x0605E20C) void sc_nop(void)
{
}

/* a task (3 scenes): the light put as X006 puts it, at (sc_light_x, y, z) turned -40 about x: SGL's light from the
 * matrix (0x06009D28, 0x060153F0), then, once SGL's busy byte clears, 0x060153D8 */
LIB(X1AHIRU, 0x0605E210) void sc_light_put(void)
{
    s1st_15620();
    s1st_1568A(0);
    s1st_055BC(sc_light_x, sc_light_y, sc_light_z);
    s1st_09A64(-40);
    s1st_09D28();
    s1st_153F0();
    while (MEM8(SGL_BUSY))
        sc_nop();
    s1st_153D8();
    s1st_15650();
}

/* a colour (RGB555 and bit 15) moved by (dr, dg, db), each part kept within 0-31 */
LIB(X1AHIRU, 0x0605E2A4) void sc_colour_shift(s32 dr, s32 dg, s32 db, u16 *c)
{
    u32 v = *c;
    s16 r = (v & 31) + dr, g = ((v >> 5) & 31) + dg, b = ((v >> 10) & 31) + db;

    r = CLAMP31(r);
    g = CLAMP31(g);
    b = CLAMP31(b);
    *c = 0x8000 | b << 10 | g << 5 | r;
}

/* the map's palette (header +60, 256 colours) moved by (dr, dg, db) (signed bytes) into colour RAM 0x25F00800 */
LIB(X1AHIRU, 0x0605E33C) void sc_palette_shift(s32 dr, s32 dg, s32 db)
{
    s32 i;

    dr = (s8)dr;
    dg = (s8)dg;
    db = (s8)db;
    s1st_dma_copy(sc_palette, MEM32(sc_map_header + 60), 0x200);
    for (i = 0; i <= 255; i++)
        sc_colour_shift(dr, dg, db, sc_palette + i);
    s1st_dma_copy(0x25F00800, sc_palette, 0x200);
}

/* a list's objects created from its places (8 bytes: s16 id, s8 parent, u8 kind, u32 script): kind 1 a model
 * object, any other an X005 object (kind 3 there: a scenery model, +88 the model, +0 the script). Each takes scenery
 * record id & 0xDFFF (hidden in the map from then on): its model, place, turn and scale, relative to its parent's
 * record (both turned and scaled into it), to the list's place (parent's id -2: turned half round), or as they are
 * (parent -1, the turn about y plus half). objs (56 bytes) gets id, parent, flag 1 for a record with flag 8 (turned
 * with the camera) and the object (+52). Id -2: an X005 object at the list's place; a place without an object is
 * marked -3. -1 */
LIB(X1AHIRU, 0x0605E3C0) s32 sc_objs_spawn(u16 *places, u8 *objs, s32 x, s32 y, s32 z)
{
    s16 *p = (s16 *)places;
    u8 *o = objs, *obj = 0, *rec, *prec, *got;
    s32 *mobj = 0;
    s32 pos[3], scale[3], s52, s48, s44, t;
    s16 ang[3];
    u32 w0;

    if (p[0] == -1)
        return -1;
    do {
        if (((u8 *)p)[3] == 1)
            got = (u8 *)(mobj = (s32 *)sc_mobj_alloc());
        else
            got = obj = x005_alloc();
        if (!got) {
            p[0] = -3;
            s1st_debug_print(sc_str_no_obj, 24, 24);
            goto next;
        }
        MEM32(o + 52) = (u32)got;
        MEM16(o) = p[0];
        o[2] = ((u8 *)p)[2];
        o[3] = 0;
        if (p[0] == -2) {
            pos[0] = x;
            pos[1] = y;
            pos[2] = z;
            ang[0] = 0;
            ang[1] = 0x8000;
            ang[2] = 0;
            scale[0] = scale[1] = scale[2] = 0x10000;
            w0 = 0;
        } else {
            t = p[0];
            rec = t & 0x2000 ? sc_scenery : sc_scenery_main;
            if ((u32)rec <= 0x05FFFFFF)
                rec = (u8 *)((u32)rec | 0x20000000);
            rec += (t & 0xDFFF) * 60;
            if (MEMS16(rec + 58) & 8)
                o[3] |= 1;
            w0 = MEM32(rec);
            MEM32(rec) = w0 | 0x80000000;
            t = ((s8 *)p)[2];
            if (t == -1) {
                pos[0] = -(MEMS16(rec + 32) << 16);
                pos[1] = MEMS16(rec + 34) << 16;
                pos[2] = -(MEMS16(rec + 36) << 16);
                ang[0] = MEMS16(rec + 38);
                ang[1] = MEMS16(rec + 40) + 0x8000;
                goto own;
            }
            t = ((s16 *)places)[t * 4];
            if (t == -2) {
                pos[0] = -(MEMS16(rec + 32) << 16) - x;
                pos[1] = (MEMS16(rec + 34) << 16) - y;
                pos[2] = -(MEMS16(rec + 36) << 16) - z;
                s1st_15676();
                s1st_09ADC(-0x8000);
                s1st_09BCC(pos[0], pos[1], pos[2], pos);
                s1st_15650();
                ang[0] = MEMS16(rec + 38);
                ang[1] = MEMS16(rec + 40);
            own:
                ang[2] = MEMS16(rec + 42);
                scale[0] = MEM32(rec + 44);
                scale[1] = MEM32(rec + 48);
                scale[2] = MEM32(rec + 52);
            } else {
                prec = (t & 0x2000 ? sc_scenery : sc_scenery_main) + (t & 0xDFFF) * 60;
                pos[0] = (MEMS16(rec + 32) - MEMS16(prec + 32)) << 16;
                pos[1] = (MEMS16(rec + 34) - MEMS16(prec + 34)) << 16;
                pos[2] = (MEMS16(rec + 36) - MEMS16(prec + 36)) << 16;
                s1st_15676();
                s1st_09B54(MEMS16(prec + 42));
                s1st_09ADC(MEMS16(prec + 40));
                s1st_09A64(MEMS16(prec + 38));
                s52 = s1st_divfx(MEM32(prec + 52), 0x10000);
                s48 = s1st_divfx(MEM32(prec + 48), 0x10000);
                s44 = s1st_divfx(MEM32(prec + 44), 0x10000);
                s1st_156F0(s44, s48, s52);
                s1st_09BCC(pos[0], pos[1], pos[2], pos);
                s1st_15650();
                ang[0] = MEMS16(rec + 38) - MEMS16(prec + 38);
                ang[1] = MEMS16(rec + 40) - MEMS16(prec + 40);
                ang[2] = MEMS16(rec + 42) - MEMS16(prec + 42);
                scale[0] = s1st_divfx(MEM32(prec + 44), MEM32(rec + 44));
                scale[1] = s1st_divfx(MEM32(prec + 48), MEM32(rec + 48));
                scale[2] = s1st_divfx(MEM32(prec + 52), MEM32(rec + 52));
            }
            if (((u8 *)p)[3] == 1) {
                mobj[0] = pos[0];
                mobj[1] = pos[1];
                mobj[2] = pos[2];
                MEM16((u8 *)mobj + 12) = ang[0];
                MEM16((u8 *)mobj + 14) = ang[1];
                MEM16((u8 *)mobj + 16) = ang[2];
                mobj[5] = scale[0];
                mobj[6] = scale[1];
                mobj[7] = scale[2];
                mobj[8] = w0 & 0x7FFFFFFF;
                goto next;
            }
        }
        MEM32(obj + 12) = pos[0];
        MEM32(obj + 16) = pos[1];
        MEM32(obj + 20) = pos[2];
        MEM16(obj + 6) = ang[0];
        MEM16(obj + 8) = ang[1];
        MEM16(obj + 10) = ang[2];
        MEM32(obj + 28) = scale[0];
        MEM32(obj + 32) = scale[1];
        MEM32(obj + 36) = scale[2];
        MEM32(obj + 88) = w0 & 0x7FFFFFFF;
        MEM32(obj) = ((u32 *)p)[1];
        MEM16(obj + 4) = 0;
        obj[92] = 3;
        MEM32(obj + 52) = 0x40000;
        MEM32(obj + 56) = 0x20000;
        MEM32(obj + 76) = 0x20000;
        MEM32(obj + 72) = 0x4000;
        MEM32(obj + 60) = 0x80000000;
        MEM32(obj + 64) = 0x80000000;
        MEM32(obj + 68) = 0x80000000;
        MEM32(obj + 40) = 0;
        MEM32(obj + 44) = 0;
        MEM32(obj + 48) = 0;
        MEM32(obj + 80) = pos[1];
    next:
        p += 4;
        o += 56;
    } while (p[0] != -1);
    return -1;
}

/* each frame: the camera set (its matrix kept in sc_cam_matrix), then each placed object's matrix (objs +4) made:
 * its parent's matrix (or the camera's), then its place, turn (flag 1: the camera's direction added about y) and
 * scale */
LIB(X1AHIRU, 0x0605E950) void sc_objs_move(u16 *places, u8 *objs)
{
    s16 *p = (s16 *)places;
    u8 *o = objs, *ob;
    s32 pos[3], scale[3], yaw, a, b, c;
    s16 ang[3];
    s32 parent;

    yaw = (s16)s1st_atan(MEM32(CAMERA_POS + 8) - MEM32(CAMERA_AT + 8), MEM32(CAMERA_POS) - MEM32(CAMERA_AT));
    s1st_1568A(0);
    s1st_9BF8(CAMERA_POS, CAMERA_AT, MEMS16(CAMERA_ROLL));
    s1st_15620();
    s1st_FAE8();
    s1st_0A274(sc_cam_matrix);
    s1st_15650();
    for (; p[0] != -1; p += 4, o += 56) {
        if (p[0] == -3)
            continue;
        ob = (u8 *)MEM32(o + 52);
        if (((u8 *)p)[3] == 1) {
            a = 0;
            b = 12;
            c = 20;
        } else {
            a = 12;
            b = 6;
            c = 28;
        }
        pos[0] = MEM32(ob + a);
        pos[1] = MEM32(ob + a + 4);
        pos[2] = MEM32(ob + a + 8);
        ang[0] = MEMS16(ob + b);
        ang[1] = MEMS16(ob + b + 2);
        ang[2] = MEMS16(ob + b + 4);
        scale[0] = MEM32(ob + c);
        scale[1] = MEM32(ob + c + 4);
        scale[2] = MEM32(ob + c + 8);
        s1st_15620();
        parent = (s8)o[2];
        if (parent != -1)
            s1st_CC60((u32)(objs + parent * 56 + 4));
        if (o[3])
            ang[1] += yaw;
        sc_matrix_place(pos, ang, scale);
        s1st_0A274((s32 *)(o + 4));
        s1st_15650();
    }
}

/* each frame, unless flag 0x113: each placed object (id >= 0) drawn through its matrix when it is on the screen
 * (radius: the map's scenery radius, header +16, x 2) and, while sc_view_on is 1, inside the view rectangle: a model
 * object's model, an X005 object's model (+88) if its kind is 3; only models in work RAM (0x00200001-0x060FFFFF) */
LIB(X1AHIRU, 0x0605EAD4) void sc_objs_draw(u16 *places, u8 *objs)
{
    s16 *p = (s16 *)places;
    u8 *o = objs, *ob;
    s32 pt[3], w[3], radius, va, vb, vc, vd;
    u32 m;

    if (x002_flag_test(0x113) == 1)
        return;
    s1st_15620();
    radius = MEMS16(sc_map_header + 16) << 17;
    va = sc_view_a << 16;
    vb = sc_view_b << 16;
    vc = sc_view_c << 16;
    vd = sc_view_d << 16;
    for (; p[0] != -1; p += 4, o += 56) {
        if (p[0] < 0)
            continue;
        s1st_CC60((u32)(o + 4));
        if (sc_view_on == 1) {
            s1st_15620();
            s1st_09BCC(0, 0, 0, w);
            s1st_CC60((u32)sc_cam_matrix);
            s1st_09BCC(w[0], w[1], w[2], w);
            s1st_15650();
            if (w[0] < va || w[2] < vb || w[0] > vc || w[2] > vd)
                continue;
        }
        pt[0] = pt[1] = pt[2] = 0;
        ob = (u8 *)MEM32(o + 52);
        if (((u8 *)p)[3] == 1) {
            if (s1st_C91C(pt, radius) < 0)
                continue;
            m = MEM32(ob + 32);
        } else {
            if ((ob[92] & 15) != 3 || s1st_C91C(pt, radius) < 0)
                continue;
            m = MEM32(ob + 88);
        }
        if (m && m - 0x00200001 <= 0x05EEFFFE)
            s1st_15740(m);
    }
    s1st_15650();
}

/* polygon attributes of all 8 models of scenery record rec (mode bit 15: sc_scenery, rec's bit 13 cleared, else
 * sc_scenery_main; nothing past the count): field 1 flag, 2 sort, 4 atrb and 7 dir get val or'ed in (mode's low 15
 * bits nonzero) or cleared; 3 texno is set to val (cleared: val added); 5 colno and 6 gstb are set to val */
LIB(X1AHIRU, 0x0605EEBC) void sc_scenery_attr(s32 mode, s32 rec, s32 field, u32 val)
{
    u8 *tbl, *m, *a;
    s32 count, k, j, n;
    u32 nval;

    mode = (s16)mode;
    rec = (s16)rec;
    field = (s16)field;
    val = (u16)val;
    nval = (u16)~val;
    if (mode & 0x8000) {
        tbl = sc_scenery;
        count = sc_scenery_count;
        rec &= ~0x2000;
    } else {
        tbl = sc_scenery_main;
        count = sc_scenery_main_count;
    }
    mode &= 0x7FFF;
    if (rec > count)
        return;
    tbl += rec * 60;
    for (k = 0; k <= 7; k++, tbl += 4) {
        m = (u8 *)(MEM32(tbl) & 0x7FFFFFFF);
        n = (s16)MEM32(m + 12);
        a = (u8 *)MEM32(m + 16);
        for (j = 0; j < n; j++, a += 12) {
            if (field == 1)
                a[0] = mode ? a[0] | val : a[0] & nval;
            else if (field == 2)
                a[1] = mode ? a[1] | val : a[1] & nval;
            else if (field == 3)
                MEM16(a + 2) = mode ? val : MEM16(a + 2) + val;
            else if (field == 4)
                MEM16(a + 4) = mode ? MEM16(a + 4) | val : MEM16(a + 4) & nval;
            else if (field == 5)
                MEM16(a + 6) = val;
            else if (field == 6)
                MEM16(a + 8) = val;
            else if (field == 7)
                MEM16(a + 10) = mode ? MEM16(a + 10) | val : MEM16(a + 10) & nval;
        }
    }
}

/* sc_scenery_attr on sc_scenery's records (mode bit 15 set) */
LIB(X1AHIRU, 0x0605F01C) void sc_scenery_attr2(s32 mode, s32 rec, s32 field, u32 val)
{
    sc_scenery_attr((s16)mode | (s32)0xFFFF8000, (s16)rec, (s16)field, (u16)val);
}

/* scene object `id`'s object; when there is none an error on the debug screen and sc_obj_dummy */
LIB(X1AHIRU, 0x0605F058) u32 sc_obj_get(s32 id)
{
    u32 o = SC_OBJ(id);

    if (!o) {
        s1st_debug_print(sc_str_obj_missing, 10, 10);
        s1st_debug_print_dec(id, 10, 11);
        return (u32)sc_obj_dummy;
    }
    return o;
}

/* scene object `id`'s top speed (+52) and acceleration (+56); the object */
LIB(X1AHIRU, 0x0605F0B4) u32 sc_obj_speed(s32 id, s32 top, s32 accel)
{
    u32 o = SC_OBJ(id);

    if (o) {
        MEM32(o + 56) = accel;
        MEM32(o + 52) = top;
    }
    return o;
}

/* scene object `id`'s script started (X005 export 5) */
LIB(X1AHIRU, 0x0605F0F0) void sc_obj_script(s32 id, u32 script)
{
    u32 o = SC_OBJ(id);

    if (o)
        x005_set_script((u8 *)o, script);
}

/* scene object `id`'s script stopped (X005 export 22) */
LIB(X1AHIRU, 0x0605F130) void sc_obj_stop(s32 id)
{
    u32 o = SC_OBJ(id);

    if (o)
        x005_stop((u8 *)o);
}

/* waits until scene object `id`'s script ends (X005 export 28) */
LIB(X1AHIRU, 0x0605F168) void sc_obj_wait_script(s32 id)
{
    u32 o = SC_OBJ(id);

    if (o)
        x005_wait_script((u8 *)o);
}

/* scene object `id` sent towards (x, z) at its own height (X005 export 4) */
LIB(X1AHIRU, 0x0605F1A0) void sc_obj_move_to(s32 id, s32 x, s32 z)
{
    u32 o = SC_OBJ(id);

    if (o)
        x005_move_to((u8 *)o, x, MEM32(o + 16), z);
}

/* waits until scene object `id` has arrived (X005 export 20) */
LIB(X1AHIRU, 0x0605F1E8) void sc_obj_wait_move(s32 id)
{
    u32 o = SC_OBJ(id);

    if (o)
        x005_wait_move((u8 *)o);
}

/* scene object `id` stopped and put at (x, z): its script stopped, no speed, no target; the object */
LIB(X1AHIRU, 0x0605F220) u32 sc_obj_stop_at(s32 id, s32 x, s32 z)
{
    u32 o = SC_OBJ(id);

    if (o) {
        x005_stop((u8 *)o);
        MEM32(o + 40) = 0;
        MEM32(o + 44) = 0;
        MEM32(o + 48) = 0;
        MEM32(o + 12) = x;
        MEM32(o + 20) = z;
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
        MEM32(o + 68) = 0x80000000;
    }
    return o;
}

/* sc_wave: 512 values amp x sin(k x step), k = 1-512, step = n / 512 (an angle) */
LIB(X1AHIRU, 0x0605F28C) void sc_wave_make(s32 amp, s32 n)
{
    s32 *w;
    s16 ang = 0, step;

    if (n < 0)
        n += 0x1FF;
    step = (u32)n >> 9;                             /* n / 512: its low 16 bits need no arithmetic shift */
    for (w = sc_wave; w <= &sc_wave[511]; w++) {
        ang += step;
        *w = s1st_mulfx(amp, s1st_sin(ang));
    }
}

/* the wave moved on by step (its phase in 16.16; the integer part picks the entry of sc_wave the first line
 * takes): each of the 512 lines gets SGL's base value plus the next wave entry, wrapping at the table's end */
LIB(X1AHIRU, 0x0605F2F8) void sc_wave_scroll(s32 step)
{
    u32 ph = sc_wave_phase;
    s32 k = (s16)((ph & 0x01FF0000) >> 16), i;
    s32 *src = &sc_wave[k], *dst = sc_wavy_table;
    u32 *base = (u32 *)0x06023B30;

    sc_wave_phase = ph + step;
    for (i = 0; i <= 0x1FF; i++) {
        k++;
        *dst++ = base[i] + *src++;
        if (k > 0x1FF) {
            src = sc_wave;
            k = 0;
        }
    }
}

/* sc_wavy_table (2 KB) to VRAM 0x25E20000, unless SGL is busy */
LIB(X1AHIRU, 0x0605F358) void sc_wave_upload(void)
{
    if (!MEM8(SGL_BUSY))
        s1st_dma_copy(0x25E20000, sc_wavy_table, 0x800);
}

/* sys byte -5 set to v, and the scenery tagged 2000-3000 (+56) restyled in all its polygons: tag 3000 unlit with a
 * blank 8 x 8 texture (a new VDP1 slot), atrb bit 6 set and Gouraud off; the others atrb's colour mode 0x20 with
 * bit 7, colour 0x4B00 */
LIB(X1AHIRU, 0x0605F388) void sc_scenery_tags(s32 v)
{
    s16 i, k, slot, tag;
    s32 j, n, count;
    u8 *rec, *m, *a;

    s1st_E59C(-5, (u16)(s8)v);
    for (i = 0; i <= 63; i++)
        MEM16(BLANK_TEXTURE + i * 2) = 0;
    slot = s1st_handle_alloc();
    s1st_handle_layout(slot, 8, 8, 1, BLANK_TEXTURE, 0);
    count = (u16)sc_scenery_main_count;
    rec = sc_scenery_main;
    for (i = 0; i < count; i++, rec += 60) {
        tag = MEMS16(rec + 56);
        if ((u16)(tag - 2000) > 1000)
            continue;
        for (k = 0; k <= 7; k++) {
            m = (u8 *)(MEM32(rec + k * 4) & 0x7FFFFFFF);
            n = (s16)MEM32(m + 12);
            a = (u8 *)MEM32(m + 16);
            for (j = 0; j < n; j++, a += 12) {
                if (tag == 3000) {
                    a[1] &= 0xF7;
                    MEM16(a + 2) = slot;
                    MEM16(a + 4) = (MEM16(a + 4) | 0x40) & 0xFFFB;
                } else {
                    MEM16(a + 4) = (MEM16(a + 4) & 0xFF87) | 0xA0;
                    MEM16(a + 6) = 0x4B00;
                }
            }
        }
    }
}

/* a texture animation started: anim = {record, texture, then (texture, frames) pairs, -1}; in each of the record's
 * 8 models the first polygon with that texture is kept, and its first step is due now */
LIB(X1AHIRU, 0x0605F4C4) void sc_texanim_start(s32 *anim)
{
    u8 *rec, *m, *a;
    s32 k, j, n;
    u32 tex;

    sc_texanim = anim;
    rec = sc_scenery_main + anim[0] * 60;
    tex = anim[1];
    for (k = 0; k <= 7; k++) {
        sc_texanim_attrs[k] = 0;
        m = (u8 *)MEM32(rec + k * 4);
        n = MEM32(m + 12);
        a = (u8 *)MEM32(m + 16);
        for (j = 0; j < n; j++, a += 12)
            if (MEM16(a + 2) == tex) {
                sc_texanim_attrs[k] = a;
                break;
            }
    }
    sc_texanim_wait = 0;
    sc_texanim_at = 2;
}

/* each frame: the running texture animation's next step once its frames are waited: its texture into each kept
 * polygon, then its frames (a step of -1 ends it) */
LIB(X1AHIRU, 0x0605F540) void sc_texanim_step(void)
{
    s32 k;

    if (!sc_texanim || sc_texanim[sc_texanim_at] == -1)
        return;
    if (sc_texanim_wait) {
        sc_texanim_wait--;
        return;
    }
    for (k = 0; k <= 7; k++)
        if (sc_texanim_attrs[k])
            MEM16(sc_texanim_attrs[k] + 2) = sc_texanim[sc_texanim_at];
    sc_texanim_wait = sc_texanim[sc_texanim_at + 1];
    sc_texanim_at += 2;
}

/* Gouraud shading in every polygon of scenery record rec's first model, its table at VDP1 address v (unlit); -1
 * past the count, else 0 */
LIB(X1AHIRU, 0x0605F5BC) s32 sc_scenery_gouraud(s32 rec, s32 v)
{
    u8 *m, *a;
    s32 j, n;
    u16 g;

    if (rec > sc_scenery_main_count)
        return -1;
    m = (u8 *)(MEM32(sc_scenery_main + rec * 60) & 0x7FFFFFFF);
    g = (s32)((u32)v - 0x25C00000) / 8;
    n = MEM32(m + 12);
    a = (u8 *)MEM32(m + 16);
    for (j = 0; j < n; j++, a += 12) {
        MEM16(a + 4) |= 4;
        MEM16(a + 8) = g;
        a[1] &= 0xF7;
    }
    return 0;
}
