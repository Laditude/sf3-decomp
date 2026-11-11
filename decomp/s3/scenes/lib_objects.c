/* The scene library: scene objects (S3 scene files, X1*.BIN at 0x0605E000; tools/decomp/scenes.py).
 *
 * Every scene file carries a copy of this code at its own address (LIB(file, address) names the copy each function
 * was written from) with its variables past the file's end (LIBSYM). A scene lists its objects as entries of 20 bytes
 * {u16 *places (8 bytes each: s16 id, -1 ends; s8 parent, u8 kind), u8 *objs (56 bytes each, +52 the object),
 * x, y, z}; kind 1 is a model object from a pool of 96 (36 bytes, +28 0x7FFFFFFF when free), the others X005
 * objects. Header slots 6 and 7 answer X022's scene-object lookups from these lists. */
#include "scene.h"

#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_debug_stop     CALLF(FN1ST(0x060143EC), void, (s32))         /* stops with an error number (debug) */

LIBSYM(X1AHIRU, 0x06062058) extern u8 *sc_map_header;         /* the map's header (MPD), *(*0x00290000) */
LIBSYM(X1AHIRU, 0x06062220) extern s16 sc_view_a;
LIBSYM(X1AHIRU, 0x06062224) extern u8 *sc_mobjs;              /* the model objects (MOBJ_POOL) */
LIBSYM(X1AHIRU, 0x06062228) extern s16 sc_view_c;
LIBSYM(X1AHIRU, 0x0606222A) extern s16 sc_view_d;
LIBSYM(X1AHIRU, 0x06062260) extern SceneList *sc_lists;       /* the scene's object lists, ended by places 0 */
LIBSYM(X1AHIRU, 0x06062264) extern s16 sc_view_b;
LIBSYM(X1AHIRU, 0x06062266) extern s16 sc_scenery_count;
LIBSYM(X1AHIRU, 0x06062268) extern u8 sc_view_on;
LIBSYM(X1AHIRU, 0x0606226C) extern u8 *sc_scenery;            /* the map's scenery records (60 bytes each) */
LIBSYM(X1AHIRU, 0x0605E3C0) extern s32 sc_objs_spawn(u16 *places, u8 *objs, s32 x, s32 y, s32 z);
LIBSYM(X1AHIRU, 0x0605E950) extern void sc_objs_move(u16 *places, u8 *objs);
LIBSYM(X1AHIRU, 0x0605EAD4) extern void sc_objs_draw(u16 *places, u8 *objs);

/* the matrix moved to pos, turned by ang (z, then y, then x; 0 skipped) and scaled */
LIB(X1AHIRU, 0x0605EC5C) void sc_matrix_place(const s32 *pos, const s16 *ang, const s32 *scale)
{
    s1st_055BC(pos[0], pos[1], pos[2]);
    if (ang[2])
        s1st_09B54(ang[2]);
    if (ang[1])
        s1st_09ADC(ang[1]);
    if (ang[0])
        s1st_09A64(ang[0]);
    s1st_156F0(scale[0], scale[1], scale[2]);
}

/* every model object free */
LIB(X1AHIRU, 0x0605ECC4) void sc_mobjs_init(void)
{
    s32 k;

    sc_mobjs = (u8 *)MOBJ_POOL;
    for (k = 0; k <= 95; k++)
        MEM32(sc_mobjs + k * 36 + 28) = MOBJ_FREE;
}

/* the first free model object (error 11 when there is none) */
LIB(X1AHIRU, 0x0605ECF0) u8 *sc_mobj_alloc(void)
{
    u8 *p = (u8 *)MOBJ_POOL, *found = 0;
    s32 k;

    for (k = 0; k <= 95; k++, p += 36)
        if (MEM32(p + 28) == MOBJ_FREE) {
            found = p;
            break;
        }
    if (!found)
        s1st_debug_stop(11);
    return found;
}

LIB(X1AHIRU, 0x0605ED30) void sc_mobjs_reset(void)
{
    sc_mobjs_init();
}

/* the scene's object lists set up: the map's scenery table (in place when the header streams without bit 7, else
 * the copy at 0x060A0000), then each list's objects spawned */
LIB(X1AHIRU, 0x0605ED44) void sc_lists_start(SceneList *lists)
{
    SceneList *e;
    u16 *count;

    sc_view_on = 0;
    if ((*sc_map_header & 2) && !(*sc_map_header & 0x80)) {
        sc_scenery = (u8 *)0x0029210C;
        count = (u16 *)0x00292108;
    } else {
        sc_scenery = (u8 *)0x060A000C;
        count = (u16 *)0x060A0008;
    }
    sc_scenery_count = *count;
    sc_lists = lists;
    for (e = lists; e->places; e++)
        sc_objs_spawn(e->places, e->objs, e->x, e->y, e->z);
}

/* each frame: every list's objects moved, then drawn */
LIB(X1AHIRU, 0x0605EDD0) void sc_lists_frame(void)
{
    SceneList *e;

    for (e = sc_lists; e->places; e++) {
        sc_objs_move(e->places, e->objs);
        sc_objs_draw(e->places, e->objs);
    }
}

/* header slot 6: the object of scene object `id` (0 for a model object or none) */
LIB(X1AHIRU, 0x0605EE14) u32 sc_obj_by_id(s32 id)
{
    SceneList *e = sc_lists;
    s16 *p;
    u8 *o;
    s32 i, k;

    id = (s16)id;
    for (i = 0; i <= 95; i++, e++) {
        p = (s16 *)e->places;
        if (!p)
            break;
        o = e->objs;
        for (k = 0; k <= 95 && p[0] != -1; k++, p += 4, o += 56)
            if (p[0] == id) {
                if (((u8 *)p)[3] == 1)
                    return 0;
                return MEM32(o + 52);
            }
    }
    return 0;
}

/* header slot 7: the first object of list n (0 past list 96; the original counts up to n, so n < 0 is list 0) */
LIB(X1AHIRU, 0x0605EE6C) u32 sc_list_obj(s32 n)
{
    SceneList *e;

    if (n > 96)
        return 0;
    e = sc_lists;
    if (n > 0)
        e += n;
    return MEM32(e->objs + 52);
}

LIB(X1AHIRU, 0x0605EE90) void sc_view_set(s32 on, s32 a, s32 b, s32 c, s32 d)
{
    sc_view_on = on;
    sc_view_a = a;
    sc_view_b = b;
    sc_view_c = c;
    sc_view_d = d;
}
