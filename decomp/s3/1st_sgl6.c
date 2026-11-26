/* 1ST (S3 V1.001): the real-time Gouraud library, part 6 (0x06013224-0x060137BB; 22 Nov 2026): the last piece of 1ST's
 * graphics library that was binary. Hand-written SH-2 with its own variables inside the code area: a point through the
 * current matrix, a direction through it (the light), an init, the shading pass (each normal's brightness against the
 * light, then each lit polygon's four colours into a colour table), the table's copy to VDP1, the ramp setters and
 * two builders of the 32 x 32 colour table. Written from the disassembly; the names are ours (sgl_gour_).
 *
 * An older version of the library than the one in EFFECT.BIN block 2 (decomp/s3/effect/e02.c, 0x06048D24): this one
 * adds with MAC.W (16 bits, a 32-entry ramp through `and #62`), has no `trapa` check and no table builder of its own;
 * the two don't share a source.
 *
 * The variables (struct SglGour below, 0x06013630-0x060137AB, a flag word, then the init's values, the 32-entry ramp
 * the init makes and the 32 x 4-colour table) are KEEP data: the original's bytes, zero in the file, set by the init.
 * What the callers use: X014 and X044 call 0x06013224 (a point), 0x06013274 (init), 0x06013374 (draw), 0x060133CC
 * (the flush to VDP1), 0x06013424 and 0x0601342A (the ramp); EFFECT.BIN calls 0x06013224, 0x06013374 and 0x06013424.
 * The routines at 0x0601324C, 0x060132A8, 0x060134A2, 0x060134C6 and 0x060135A2 are reached from here only (or by
 * nothing: the two table builders have no caller in any disc file). 0x060135AC, the row builder's second entry, is
 * called by the battle scenes' libraries (sgl_gour_fill below).
 *
 * SR's S bit. Every sum below is what the instructions make with S = 0: MAC.W adds 16 x 16 products into the low
 * 32 bits of MACL (a wrapped sum; MACH is not read) and MAC.L adds 32 x 32 products into 64 bits, the result bits
 * 16-47 (xtrct). With S = 1 the original would saturate (MAC.W to 32 bits, MAC.L to 48), the C would not. The game
 * never sets S: no `sets` instruction in any module's code (1ST and X001-X049 of S3 and the Premium Disc, found by
 * the disassembler's walk) and SR is only ever written from a value read back from SR or a constant with S clear;
 * every saved state has S = 0. emu/gouraud1st_test.py runs the grid with S = 1 and shows what that would change. */
#include "sf3.h"
#include "1st_sgl.h"

typedef struct {
    u32 dirty;                      /* 0x06013630: bit 0 set when the table below was rebuilt (the flush copies it to VDP1) */
    u32 base;                       /* +4: the first colour record's number (the init's r6) */
    u8 *verts;                      /* +8: the colour records (8 bytes a record; the init's r4) */
    u32 end;                        /* +12: base + the count (not read again) */
    u16 *ramp;                      /* +16: the brightness -> colour ramp in use (32 halfwords) */
    u16 *shade;                     /* +20: the colour per normal (the init's r7) */
    u32 hi;                         /* +24: the highest record's index seen since the last flush */
    u32 lo;                         /* +28: the lowest (-1: none) */
    s32 off[3];                     /* +32: the floors of a ramp's r, g, b (sgl_gour_floor) */
    s16 light[3];                   /* +44: the light in the object's frame (sgl_gour_dir's output) */
    u8 pad[10];
    u16 ramp0[32];                  /* +60 (0x0601366C): the ramp the init makes, 0x0421 a step */
    u16 table[128];                 /* +124 (0x060136AC): 32 entries of 4 colours, to VDP1 0x25C7FF00 */
} SglGour;
#define SGLG            ((SglGour *)0x06013630)
#define SGLG_VDP1_TABLE 0x25C7FF00

ENTRY(0x06013224)
ENTRY(0x0601324C)
ENTRY(0x06013274)
ENTRY(0x060132A8)
ENTRY(0x06013374)
ENTRY(0x060133CC)
ENTRY(0x06013424)
ENTRY(0x0601342A)
ENTRY(0x060134A2)
ENTRY(0x060134C6)
ENTRY(0x060135A2)
ENTRY(0x060135AC)
KEEP(0x06013628)

#define SGL_PUSH_MATRIX     CALLF(0x06015620, void, (void))
#define SGL_POP_MATRIX      CALLF(0x06015650, void, (void))

/* the point v (3 longs, 16.16) through the current matrix (GBR+28: rows of 4 longs, the fourth the translation):
 * out[i] = (the row's first three times v, 64-bit sum, bits 16-47) + the translation. Row by row, v read afresh
 * for each, so that out may be v */
ORIG(0x06013224) void sgl_gour_point(const s32 *v, s32 *out)
{
    const s32 *m = (const s32 *)SGL_G32(28);
    u32 i;
    for (i = 0; i < 3; i++) {
        long long acc = (long long)v[0] * m[0] + (long long)v[1] * m[1] + (long long)v[2] * m[2];
        out[i] = (s32)((u32)((unsigned long long)acc >> 16) + (u32)m[3]);
        m += 4;
    }
}

/* the direction v through the matrix's rotation (no translation) into 3 halfwords: each the row's sum bits 16-47
 * shifted right 8 (logical), doubled and negated */
ORIG(0x0601324C) void sgl_gour_dir(const s32 *v, s16 *out)
{
    const s32 *m = (const s32 *)SGL_G32(28);
    u32 i, r;
    for (i = 0; i < 3; i++) {
        long long acc = (long long)v[0] * m[0] + (long long)v[1] * m[1] + (long long)v[2] * m[2];
        r = (u32)((unsigned long long)acc >> 16) >> 8;
        out[i] = (s16)-(s32)(r + r);
        m += 4;
    }
}

/* the set-up: the colour records at verts (8 bytes each; the first has number base), count of them, shade the table of
 * one colour per normal (16 bits); the ramp the 32 steps of 0x0421, the floors 0, nothing to flush */
ORIG(0x06013274) void sgl_gour_init(u8 *verts, u32 count, u32 base, u16 *shade)
{
    SglGour *g = SGLG;
    u32 i;
    u16 v;
    g->verts = verts;
    g->base = base;
    g->end = count + base;
    g->shade = shade;
    g->off[0] = g->off[1] = g->off[2] = 0;
    g->hi = 0;
    g->lo = (u32)-1;
    g->ramp = g->ramp0;
    for (i = 0, v = 0; i < 32; i++, v += 0x421)
        g->ramp0[i] = v;
}

/* the shading of an object (a header: [1] the point count, [2] the polygons, [3] their count, [4] the attributes (12
 * bytes each), [5] the normals as 3 halfwords each) against light (3 halfwords): each normal's dot product, MAC.W,
 * low 32 bits: from +0x200000 up the ramp's last colour, from -0x200000 down its first, else the entry
 * ((sum >> 16) + 32) & 62 (a byte offset: steps of 2) of the ramp, to the shade table; then each polygon whose
 * attribute byte +1 has bit 7 set (a lit one) puts its four vertices' colours, looked up in the shade table by their
 * indices (halfwords at +12..+18 of its 20-byte record, doubled as two at a time), into the colour record
 * (attribute halfword +8 minus the base) as two longs, and widens the flush range */
ORIG(0x060132A8) void sgl_gour_shade(const u32 *obj, const s16 *light)
{
    SglGour *g = SGLG;
    u32 n = obj[1];
    const s16 *nr = (const s16 *)obj[5];
    const u8 *ramp = (const u8 *)g->ramp;
    u16 *out = g->shade;
    u32 i, w, hi, lo, base = g->base;
    u8 *verts = g->verts;
    const u8 *face, *at, *tb;
    s32 d;
    do {
        d = nr[0] * light[0] + nr[1] * light[1] + nr[2] * light[2];
        nr += 3;
        if (d >= 0x200000)
            i = 62;
        else if (d <= -0x200000)
            i = 0;
        else
            i = (((u32)d >> 16) + 32) & 62;
        *out++ = *(const u16 *)(ramp + i);
    } while (--n);
    n = obj[3];
    face = (const u8 *)obj[2];
    at = (const u8 *)obj[4];
    tb = (const u8 *)g->shade;
    hi = g->hi;
    lo = g->lo;
    do {
        if (at[1] & 0x80) {
            u32 *dst;
            i = *(const u16 *)(at + 8) - base;
            if (i < lo) lo = i;
            if (i > hi) hi = i;
            dst = (u32 *)(verts + (i << 3));
            w = *(const u32 *)(face + 12) << 1;
            dst[0] = (u32)*(const u16 *)(tb + (w >> 16)) << 16 | *(const u16 *)(tb + (w & 0xFFFF));
            w = *(const u32 *)(face + 16) << 1;
            dst[1] = (u32)*(const u16 *)(tb + (w >> 16)) << 16 | *(const u16 *)(tb + (w & 0xFFFF));
        }
        face += 20;
        at += 12;
    } while (--n);
    g->hi = hi;
    g->lo = lo;
}

/* an object drawn and, when it has normals, lit: the light vector (3 longs) through the matrix's transpose (rotation
 * only, in a pushed copy), its direction made, the colours shaded */
ORIG(0x06013374) void sgl_gour_draw(u32 *obj, const s32 *light)
{
    sgl_cmd_queue_obj(obj);
    if (obj[5]) {
        s32 l[3];
        if (WIDE_3D_ON) {                   /* OPT_WIDESCREEN_3D: the light made through the 3/4 camera, scaled back */
            l[0] = (s32)(((long long)light[0] * WIDE_LIGHT_X) >> 16);
            l[1] = light[1];
            l[2] = light[2];
            light = l;
        }
        SGL_PUSH_MATRIX();
        sgl_matrix_transpose();
        sgl_gour_dir(light, SGLG->light);
        sgl_gour_shade(obj, SGLG->light);
        SGL_POP_MATRIX();
    }
}

/* the colour records changed since the last flush (lo..hi) to VDP1's colour tables (SCU DMA, 8 bytes a record from
 * 0x25C00000 + 8 * (base + lo)), then, if the 32 x 4 table was rebuilt, that to VDP1 0x25C7FF00 */
ORIG(0x060133CC) void sgl_gour_flush(void)
{
    SglGour *g = SGLG;
    u32 lo = g->lo, n = (g->hi - lo + 1) << 3;
    if (lo != (u32)-1) {
        g->hi = 0;
        g->lo = (u32)-1;
        sgl_scu_copy(((g->base + lo) << 3) + 0x25C00000, (u32)g->verts + (lo << 3), n);
    }
    if (g->dirty & 1) {
        sgl_scu_copy(SGLG_VDP1_TABLE, (u32)g->table, 0x100);
        g->dirty = 0;
    }
}

/* the ramp in use set to the one at r (32 halfwords) */
ORIG(0x06013424) void sgl_gour_ramp_set(u16 *r)
{
    SGLG->ramp = r;
}

/* the ramp for a colour c (15 bits): 32 steps, each channel the step less the colour's complement (31 - channel),
 * kept above its floor (sgl_gour_floor), into the init's ramp0, which becomes the ramp in use */
ORIG(0x0601342A) void sgl_gour_ramp_make(u32 c)
{
    SglGour *g = SGLG;
    s32 r = 31 - (c & 31), gg = 31 - ((c >> 5) & 31), b = 31 - ((c >> 10) & 31);
    s32 o0 = g->off[0], o1 = g->off[1], o2 = g->off[2];
    s32 i, x, y, z;
    g->ramp = g->ramp0;
    for (i = 0; i < 32; i++) {
        x = i - r;
        if (x < o0) x = o0;
        y = i - gg;
        if (y < o1) y = o1;
        z = i - b;
        if (z < o2) z = o2;
        g->ramp0[i] = (u16)((u32)x | (u32)y << 5 | (u32)z << 10);
    }
}

/* the floors of the ramps: a colour's r, g, b */
ORIG(0x060134A2) void sgl_gour_floor(u32 c)
{
    SglGour *g = SGLG;
    g->off[0] = c & 31;
    g->off[1] = (c >> 5) & 31;
    g->off[2] = (c >> 10) & 31;
}

/* the colour tables of a colour c: SGL's three planes (the byte table at GBR+100, 0x400 bytes each) of 32 rows
 * a = -16..15 of 32 steps b: each channel b - (31 - the colour's channel) + a, above its floor and at most 31; and
 * the row a = 0's 32 colours, four times each, as halfwords into the table the flush sends to VDP1; then the flush
 * flag set */
ORIG(0x060134C6) void sgl_gour_table(u32 c)
{
    SglGour *g = SGLG;
    s32 r = 31 - (c & 31), gg = 31 - ((c >> 5) & 31), b = 31 - ((c >> 10) & 31);
    s32 o0 = g->off[0], o1 = g->off[1], o2 = g->off[2];
    u8 *t = (u8 *)SGL_G32(100);
    u16 *w = g->table;
    s32 a, k, x, y, z;
    for (a = -16; a < 16; a++) {
        for (k = 0; k < 32; k++) {
            x = k - r + a;
            if (x < o0) x = o0;
            if (x > 31) x = 31;
            y = k - gg + a;
            if (y < o1) y = o1;
            if (y > 31) y = 31;
            z = k - b + a;
            if (z < o2) z = o2;
            if (z > 31) z = 31;
            t[0] = x;
            t[0x400] = y;
            t[0x800] = z;
            t++;
            if (a == 0) {
                u16 v = (u16)((u32)x | (u32)y << 5 | (u32)z << 10);
                w[0] = v;
                w[1] = v;
                w[2] = v;
                w[3] = v;
                w += 4;
            }
        }
    }
    g->dirty = 1;
}

/* the same row (a = 0) alone, made as longs into P: 32 entries of two longs, each the colour in both halves (no upper
 * limit on a channel here). A second entry of the original's (24 Nov 2026): 0x060135A2 sets the flag and P = the table
 * and falls into it at 0x060135AC; the battle scenes' libraries call 0x060135AC directly with a table of their own
 * (s1st_gouraud_fill: S3 lib_battle2.c, lib_scn03.c, lib_scn04.c, S2 lib_scnpipe_s2.c). Before it had C, a build
 * whose 1ST put other code there (packed: 0x0600DEDC moved into it; relinked: anything) stalled those battles with
 * the PC at 0x060135AE-0x060135BA (the all-switches sweep's rows 9, 13, 21 among others, 24 Nov 2026) */
ORIG(0x060135AC) void sgl_gour_fill(u32 c, u32 *p)
{
    SglGour *g = SGLG;
    s32 r = 31 - (c & 31), gg = 31 - ((c >> 5) & 31), b = 31 - ((c >> 10) & 31);
    s32 o0, o1, o2;
    s32 k, x, y, z;
    u32 v;
    o0 = g->off[0];
    o1 = g->off[1];
    o2 = g->off[2];
    for (k = 0; k < 32; k++) {
        x = k - r;
        if (x < o0) x = o0;
        y = k - gg;
        if (y < o1) y = o1;
        z = k - b;
        if (z < o2) z = o2;
        v = (u32)x | (u32)y << 5 | (u32)z << 10;
        v = (v << 16 | v >> 16) | v;
        p[0] = v;
        p[1] = v;
        p += 2;
    }
}

/* the flag set first, then the row into the table (falls into 0x060135AC in the original) */
ORIG(0x060135A2) void sgl_gour_table_row(u32 c)
{
    SGLG->dirty = 1;
    sgl_gour_fill(c, (u32 *)SGLG->table);
}
