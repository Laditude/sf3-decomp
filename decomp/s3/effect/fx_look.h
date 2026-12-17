/* Spell looks (OPT_SPELL_LOOKS, decomp/include/options.h; docs/ENGINE_NOTES.md "Spell looks"; 6 Dec 2026): an effect block draws
 * another look of its own effect, recoloured, rescaled, mirrored or moved, chosen by the effect code.
 *
 * The selection. X014 runs a block with the effect code X013 made (x013_fx_code: spell | level << 8, or a row of its table;
 * EF_CODE, X014 0x0609D36C). The blocks read only bits 0-11 of a spell's code: the low byte picks the block
 * (x014_effect_slot, (u8)code % 74) and bits 8-11 the block's own variant (ef_begin: ((code >> 8) & 15) + 1); a special's code
 * has bit 15. Bits 12-14 are free in every spell code, so they carry the LOOK: 0 the block's own look, 1-7 a row of that
 * block's look table (FXL_NUM). A block built without the switch ignores them and plays the base look, so a code with a look
 * is safe in any build. Who sets the bits: today only a test (a SYNTHETIC poke of X014's word, emu/spell_looks_play.py); with
 * Extended Spells phase 4 (docs/EXTENDED_SPELLS.md 6) x013_fx_code ORs the look of the spell's level from its extra row
 * (SPELL_EXTRA's spare byte: look << 12) into the code it already builds from {animation spell, animation level}.
 *
 * The rows. fx_looks.h holds every look of every block as one row each (FXL_ROW): which of the block's colour sites take
 * the colour transform (FXL_PAL_A / FXL_PAL_B / FXL_RAMPS / FXL_LIGHT: each block names its own sites, below), the transform
 * (FXL_GRAD: by brightness onto four stops, dark end first; FXL_SWAP: the channels taken from others; FXL_RAINBOW: the colour's
 * place in its palette round the colour wheel, at its own brightness; FXL_KEEP: none), FXL_INVERT, a brightness and a scale
 * (x / 16, 0 = 16), a mirror (FXL_MIRROR_X / _Y / _Z) and an offset (dx, dy, dz in units of 4.0). A block compiles only its
 * own rows (EFFECT_BLOCK), packed into four words each, into its own code: the table travels with the block on the disc
 * (EFFECT.BIN), so a look costs no RAM. A new look of a block that already has the hooks is a row, not code.
 *
 * The hooks, in each block that has looks (its own C): FXL_PAL(colours, n, site) on each palette the block makes, before it
 * is queued to CRAM (s1st_cram_queue) or after a colour ramp is filled (ef_ramps_fn); fxl_light() where the block sets the
 * stage's light; FXL_GEOM() after ef_view() where the block draws its own objects (scale, mirror, offset about the view's
 * origin). The hooks are plain C on the switch's value (`if (OPT_SPELL_LOOKS)`: nothing when it is 0 on the Saturn, a runtime
 * flag on the PC, whose switch rewrite needs every declaration outside an `#if OPT_` block). The engine (fxl_get, fxl_col,
 * fxl_pal, fxl_light, fxl_geom; declared below) is each block's own copy, defined under `#if OPT_SPELL_LOOKS` from the
 * inline bodies here and placed by the block at the addresses of library copies it never calls (their slots free:
 * tools/decomp/effects.py takes a block's own ORIG under a switch in place of the library copy only when the switch is on;
 * on the PC a gated ORIG). With the look number 0 every hook returns at once: the block draws as without the switch.
 *
 * Colours are the Saturn's 15-bit RGB (red bits 0-4, green 5-9, blue 10-14; bit 15 the MSB the palettes set). 0 stays 0
 * (transparent in the effects' palettes) and every other colour keeps bit 15, so a palette's zero test (block 1's cycle map,
 * block 27's map) is unchanged. */
#ifndef FX_LOOK_H
#define FX_LOOK_H

#define FXL_NUM()       ((EF_CODE & 0x8000) ? 0 : (EF_CODE >> 12) & 7)  /* the code's look (0: the block's own) */

/* the engine, each block's own (defined by the block under #if OPT_SPELL_LOOKS) */
s32 fxl_get(u32 *w);
u32 fxl_col(const u32 *w, u32 c, s32 k);
void fxl_pal(u16 *p, s32 n, s32 site);
s32 fxl_light(s32 *v);
void fxl_geom(void);
/* the hooks */
#define FXL_PAL(p, n, site)     do { if (OPT_SPELL_LOOKS) fxl_pal(p, n, site); } while (0)
#define FXL_GEOM()              do { if (OPT_SPELL_LOOKS) fxl_geom(); } while (0)

/* a block's colour sites (what each means is the block's: its file's header) */
#define FXL_PAL_A       1
#define FXL_PAL_B       2
#define FXL_RAMPS       4
#define FXL_LIGHT       8
/* the transforms */
#define FXL_KEEP        0
#define FXL_GRAD        1
#define FXL_SWAP        2       /* stop 0: the source of red, green and blue in 2 bits each (bits 0-1, 2-3, 4-5: 0 red,
                                 * 1 green, 2 blue, 3 the largest of the three) */
#define FXL_RAINBOW     3
/* flags */
#define FXL_INVERT      1
#define FXL_MIRROR_X    2
#define FXL_MIRROR_Y    4
#define FXL_MIRROR_Z    8

#define FXL_RGB(r, g, b)    ((b) << 10 | (g) << 5 | (r))                /* 0-31 each */
#define FXL_SRC(r, g, b)    ((r) | (g) << 2 | (b) << 4)                 /* FXL_SWAP's sources */
#define FXL_R 0
#define FXL_G 1
#define FXL_B 2
#define FXL_MAX 3

/* a row in four words: w[0] sites | mode << 8 | flags << 16 | scale << 24; w[1] stops 0, 1; w[2] stops 2, 3; w[3] brightness |
 * dx << 8 | dy << 16 | dz << 24 (bytes, signed but the first) */
#define FXL_W0(st, md, fl, sc)          ((u32)(st) | (u32)(md) << 8 | (u32)(fl) << 16 | (u32)(sc) << 24)
#define FXL_W2(a, b)                    ((u32)(a) | (u32)(b) << 16)
#define FXL_W3(br, dx, dy, dz)          ((u32)(u8)(br) | (u32)(u8)(dx) << 8 | (u32)(u8)(dy) << 16 | (u32)(u8)(dz) << 24)

/* the block's row for the code's look: w filled, 1; 0 when the code names none of this block's (fx_looks.h) */
static inline __attribute__((always_inline)) s32 fxl_get_body(u32 *w)
{
    s32 n = FXL_NUM();
    if (!n)
        return 0;
#define FXL_ROW(blk, k, st, md, fl, sc, br, c0, c1, c2, c3, dx, dy, dz)                                          \
    if ((blk) == EFFECT_BLOCK && (k) == n) {                                                                       \
        w[0] = FXL_W0(st, md, fl, sc);                                                                             \
        w[1] = FXL_W2(c0, c1);                                                                                     \
        w[2] = FXL_W2(c2, c3);                                                                                     \
        w[3] = FXL_W3(br, dx, dy, dz);                                                                             \
        return 1;                                                                                                  \
    }
#include "fx_looks.h"
#undef FXL_ROW
    return 0;
}

#ifdef FXL_SHARED
/* the shared hook (fx_hook.h, in the cartridge code block) serves every block's rows: all the parts are compiled */
enum { FXL_MODES_ = 15, FXL_SITES_ = 15, FXL_FLAGS_ = 15, FXL_BRIGHT_ = 1, FXL_GEOMS_ = 1 };
#else
/* what this block's rows use, ORed over its rows: the engine compiles only those parts (a block whose rows only recolour
 * carries no geometry code, one without a FXL_RAINBOW row no rainbow), so a new row using a part the block's rows did not
 * use yet costs that part's code once */
#define FXL_ROW(blk, k, st, md, fl, sc, br, c0, c1, c2, c3, dx, dy, dz)                                              \
    | ((blk) == EFFECT_BLOCK ? 1 << (md) : 0)
enum { FXL_MODES_ = 0
#include "fx_looks.h"
};
#undef FXL_ROW
#define FXL_ROW(blk, k, st, md, fl, sc, br, c0, c1, c2, c3, dx, dy, dz)                                              \
    | ((blk) == EFFECT_BLOCK ? (st) : 0)
enum { FXL_SITES_ = 0
#include "fx_looks.h"
};
#undef FXL_ROW
#define FXL_ROW(blk, k, st, md, fl, sc, br, c0, c1, c2, c3, dx, dy, dz)                                              \
    | ((blk) == EFFECT_BLOCK ? (fl) : 0)
enum { FXL_FLAGS_ = 0
#include "fx_looks.h"
};
#undef FXL_ROW
#define FXL_ROW(blk, k, st, md, fl, sc, br, c0, c1, c2, c3, dx, dy, dz)                                              \
    | ((blk) == EFFECT_BLOCK ? (br) : 0)
enum { FXL_BRIGHT_ = 0
#include "fx_looks.h"
};
#undef FXL_ROW
#define FXL_ROW(blk, k, st, md, fl, sc, br, c0, c1, c2, c3, dx, dy, dz)                                              \
    | ((blk) == EFFECT_BLOCK ? ((sc) | (dx) | (dy) | (dz) | ((fl) & (FXL_MIRROR_X | FXL_MIRROR_Y | FXL_MIRROR_Z))) : 0)
enum { FXL_GEOMS_ = 0
#include "fx_looks.h"
};
#undef FXL_ROW
#endif
#define FXL_USES(md)    (FXL_MODES_ & 1 << (md))

/* (the SH-2 shifts only by a constant, and a signed shift right by more than one is a library call at -Os: the code below
 * shifts unsigned values by fixed steps, in loops) */

/* one colour through the row's transform; k its place in its palette (0-127) for FXL_RAINBOW */
static inline __attribute__((always_inline)) u32 fxl_col_body(const u32 *w, u32 c, u32 k)
{
    u32 ch[4], o[3], a, b, i, l, f, s;
    if (!(c & 0x7FFF))
        return c;                                       /* transparent (0) or black stays */
    for (s = 0, a = c; s < 3; s++, a >>= 5)
        ch[s] = a & 31;                                 /* red, green, blue */
    ch[3] = ch[0] > ch[1] ? ch[0] : ch[1];              /* the largest (FXL_MAX) */
    if (ch[2] > ch[3])
        ch[3] = ch[2];
    l = (ch[0] * 77 + ch[1] * 150 + ch[2] * 29) >> 5;  /* the brightness, 0-248 */
    f = (w[0] >> 8) & 255;                              /* the transform */
    if (FXL_USES(FXL_GRAD) && f == FXL_GRAD) {          /* four stops at 0, 1/3, 2/3 and all of the brightness */
        l = l * 3;
        l += l >> 5;                                    /* 0-767 */
        f = l & 255;
        l >>= 8;
        a = l == 0 ? w[1] : l == 1 ? w[1] >> 16 : w[2];          /* the stop below (bits 0-14) */
        b = l == 0 ? w[1] >> 16 : l == 1 ? w[2] : w[2] >> 16;    /* and the one above */
        for (s = 0; s < 3; s++, a >>= 5, b >>= 5)
            o[s] = ((a & 31) * (256 - f) + (b & 31) * f) >> 8;
    } else if (FXL_USES(FXL_SWAP) && f == FXL_SWAP) {  /* each channel from the one stop 0 names */
        for (s = 0, a = w[1]; s < 3; s++, a >>= 2)
            o[s] = ch[a & 3];
    } else if (FXL_USES(FXL_RAINBOW) && f == FXL_RAINBOW) {    /* hue by the place (six sectors of 32), value the brightness */
        l >>= 3;                                        /* 0-31 */
        for (s = 0, i = 160 + ((k * 3) >> 1); s < 3; s++, i -= 64) {
            f = i < 192 ? i : i - 192;                  /* the channel's place on the wheel (i is 32-350) */
            f = f >= 128 ? 0 : f < 128 - f ? f : 128 - f;
            if (f > 32)
                f = 32;
            o[s] = l - ((l * f) >> 5);                  /* full in its own third, fading over the next sector */
        }
    } else {
        for (s = 0; s < 3; s++)
            o[s] = ch[s];
    }
    for (s = 3, a = 0, f = w[3] & 255; s--;) {
        i = o[s];
        if ((FXL_FLAGS_ & FXL_INVERT) && ((w[0] >> 16) & FXL_INVERT))
            i = 31 - i;
        if (FXL_BRIGHT_ && f)
            i = (i * f) >> 4;
        a = a << 5 | (i > 31 ? 31 : i);
    }
    return 0x8000 | a;
}

/* n colours (a palette before it is queued, a colour ramp after it is filled) through the look, if it takes this site */
#define FXL_PAL_BODY(get, col, p, n, site)                                                                         \
    do {                                                                                                           \
        u32 w_[4];                                                                                                 \
        s32 i_, st_;                                                                                               \
        if (!get(w_) || !(w_[0] & (site)))                                                                         \
            break;                                                                                                 \
        for (st_ = 1; (n) * st_ < 128; st_ <<= 1)                                                                  \
            ;                                                                                                      \
        for (i_ = 0; i_ < (n); i_++)                                                                               \
            (p)[i_] = col(w_, (p)[i_], (i_ * st_) & 127);                                                          \
    } while (0)

/* the stage's light (16.16 factors, as ef_light_set) through the look: 0 when the look leaves the light alone, else 1 with
 * v[] changed */
#define FXL_LIGHT_BODY(get, col, v)                                                                                \
    do {                                                                                                           \
        u32 w_[4], c_, x_;                                                                                         \
        s32 i_;                                                                                                    \
        if (!(FXL_SITES_ & FXL_LIGHT) || !get(w_) || !(w_[0] & FXL_LIGHT))                                         \
            return 0;                                                                                              \
        for (i_ = 2, c_ = 0; i_ >= 0; i_--) {                                                                      \
            x_ = (u32)(v)[i_] >> 11;                    /* a factor (0-1.0) as 1-31 */                             \
            c_ = c_ << 5 | (x_ > 31 ? 31 : x_ < 1 ? 1 : x_);                                                       \
        }                                                                                                          \
        c_ = col(w_, c_, 0);                                                                                       \
        for (i_ = 0; i_ < 3; i_++, c_ >>= 5)                                                                       \
            (v)[i_] = (c_ & 31) << 11;                                                                             \
        return 1;                                                                                                  \
    } while (0)

/* after ef_view(): the look's scale, mirror and offset on the matrix the block draws its own objects with */
#define FXL_GEOM_BODY(get)                                                                                         \
    do {                                                                                                           \
        u32 w_[4];                                                                                                 \
        s32 s_, x_, y_, z_;                                                                                        \
        if (!FXL_GEOMS_ || !get(w_))                                                                               \
            break;                                                                                                 \
        x_ = (s8)(w_[3] >> 8) << 18;                                                                               \
        y_ = (s8)(w_[3] >> 16) << 18;                                                                              \
        z_ = (s8)(w_[3] >> 24) << 18;                                                                              \
        if (x_ || y_ || z_)                                                                                        \
            sgl_translate(x_, y_, z_);                                                                             \
        s_ = (w_[0] >> 24) << 12;                                                                                  \
        if (!s_)                                                                                                   \
            s_ = 0x10000;                                                                                          \
        x_ = (w_[0] >> 16) & FXL_MIRROR_X ? -s_ : s_;                                                              \
        y_ = (w_[0] >> 16) & FXL_MIRROR_Y ? -s_ : s_;                                                              \
        z_ = (w_[0] >> 16) & FXL_MIRROR_Z ? -s_ : s_;                                                              \
        if (x_ != 0x10000 || y_ != 0x10000 || z_ != 0x10000)                                                       \
            sgl_matrix_scale(x_, y_, z_);                                                                          \
    } while (0)

#endif
