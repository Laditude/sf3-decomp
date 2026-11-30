/* OPT_SPRITE_PORTRAITS (options.h): a unit with no portrait shown with its sprite portrait, wherever the game draws a
 * unit's portrait: X017's pages (the battle summary from the free-look cursor, the member list, the status pages) and
 * X022's message window (a monster, boss or guest who speaks; X002 export 67 gives the face). The picture is made at
 * run time from the sprite the game draws for the unit on the map (X005's sprite directory, the sheet in work RAM-L):
 * its first animation's first frame as X005 0x0603CCCC shows it for an object turned 0xD000 from the camera (east-
 * south-east, the user's "facing East/South East East"), its drawn pixels only (bit 15: the end codes 0x7FFF and 0
 * left out, so no outline), enlarged 1.5 times (less when that passes 64), centred both ways in the 64 x 64 portrait,
 * on the window's own background (the Bestiary's sprite portraits, 15 Nov 2026). X017 writes it as 15-bit pixels into
 * its portrait buffer, X022 as an 8-bit face block (header, 256 colours, pixels) where a KAO face is unpacked.
 *
 * The face number of a sprite portrait is 0x4000 + the sprite id (ids are below 1024): no table holds it, X022's file
 * reads skip it (above 299), and each place that draws a face tests SP_IS first. Only static inline code: a module
 * that includes this for the macros alone gets no code. */
#ifndef SPRITE_PORTRAIT_H
#define SPRITE_PORTRAIT_H

#ifndef OPT
#define OPT(X) (OPT_##X)
#endif

#define SP_FACE(id)         (0x4000 + (id))
#define SP_IS(f)            ((u32)((f) - 0x4000) < 0x400)
#define SP_ID(f)            ((f) - 0x4000)
/* a portrait window's inside size: 64, a sprite portrait's 48 (X022's conversation window only) */
#define SP_BOX(f)           (OPT(SPRITE_PORTRAITS) && SP_IS(f) ? 48 : 64)
/* the battle units' sprite ids, 200 + X007's sheet row (S3's 192 rows); 0x189 up are a sheet's own (cutscene poses) */
#define SP_MON(id)          ((u32)((id) - 0xC8) < 0xC0)
#define SP_TMP              0x060B0000              /* X005's frame upload buffer (8 KB, refilled as it is used): the
                                                       frame decoded there and read at once, no frame waited between */
#define sp_dir_entry        CALLF(0x0603C90C, u8 *, (s32))                 /* X005 export 1: an id's directory entry */
#define sp_decompress2      CALLF(FN1ST(0x060130F0), s32, (u32, u32))      /* 1ST: a sprite frame (source, destination) */

/* sprite id's portrait frame decoded at SP_TMP: the entry's facing mode (+6, or the script's 0xF1), the first frame
 * code of animation 0 (+20's first script, its commands 0xF1, 0xF3, 0xF6 and 0xFD passed), plus the offset the facing
 * tables give at the angle 0xD000 (2-way 1, 4-way 0x0604145C[6], 5-way 0x0604146C[7], 6-way 0x06041474[52], 8-way
 * 0x06041464[6]; bit 7 the mirrored view). *w, *h the frame's size, *flip bit 7. 0 when the id has no entry, the frame
 * is larger than the buffer or isn't a packed frame in work RAM-L (X005's own test) */
static inline s32 sp_frame(s32 id, s32 *w, s32 *h, s32 *flip)
{
    u8 *e = sp_dir_entry(id), *fr;
    const s16 *sc;
    u32 *an;
    s32 mode, f = 0, d, i, c;
    if (!e) return 0;
    *w = MEMS16(e + 2);
    *h = MEMS16(e + 4);
    if (*w <= 0 || *h <= 0 || *w * *h > 0x1000) return 0;
    mode = (s8)e[6];
    an = (u32 *)MEM32(e + 20);
    if (an && (sc = (const s16 *)an[0]) != 0)
        for (i = 0; i < 16; i += 2) {
            c = sc[i];
            if ((u32)(c - 0xF1) > 14 || c == 0xFC) {
                f = c;
                break;
            }
            if (c == 0xF1)
                mode = (s8)sc[i + 1];
            else if (c != 0xF3 && c != 0xF6 && c != 0xFD)
                break;
        }
    d = mode == 2 ? 1 : mode == 4 ? MEM8(0x0604145C + 6) : mode == 5 ? MEM8(0x0604146C + 7)
        : mode == 6 ? MEM8(0x06041474 + 52) : mode == 8 ? MEM8(0x06041464 + 6) : 0;
    *flip = d & 0x80;
    fr = (u8 *)((u32 *)MEM32(e + 16))[f + (d & 7)];
    if ((u32)fr - 0x210000 > 0xEFFFF || MEM16(fr)) return 0;
    sp_decompress2((u32)fr, SP_TMP);
    return 1;
}

/* the frame at SP_TMP (w x h; flip: mirrored) as a picture in the top-left box x box (box 64 or 48; the buffer is box
 * wide, box x box cleared: the VDP1 command's width is the box) at out: its drawn pixels' box at the step st0 source pixels a pixel (X017: 0xAAAB, 1.5
 * times; X022's conversation window: 0x10000, its own size), or less so the box fits, centred; nothing else drawn (0, transparent). bytes
 * 2: the 15-bit colours; 1: palette indices, the colours put in pal (256 entries; 0 transparent), each new colour the
 * next index, past 255 the nearest one (the sum of the channels' differences). The source's drawn pixels are turned
 * into their indices first (bit 15 kept) */
static inline __attribute__((always_inline)) void sp_compose(s32 w, s32 h, s32 flip, u8 *out, s32 bytes, u16 *pal, s32 box, s32 st0)
{
    u16 *s = (u16 *)SP_TMP;
    s32 x0 = w, y0 = h, x1 = -1, y1 = -1, x, y, st, dw, dh, ox, oy, sx, n = 1, k, b, dk, e;
    u32 c;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++)
            if (s[y * w + x] & 0x8000) {
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
            }
    for (k = 0; k < box * box * bytes; k += 2) MEM16(out + k) = 0;
    if (bytes == 1) {
        for (k = 0; k < 256; k++) pal[k] = 0;
        for (y = y0; y <= y1; y++)
            for (x = x0; x <= x1; x++) {
                c = s[y * w + x];
                if (!(c & 0x8000)) continue;
                for (k = 1; k < n && pal[k] != c; k++);
                if (k == n) {
                    if (n < 256)
                        pal[n++] = c;
                    else {
                        for (b = 1, dk = 0x7FFF, k = 1; k < 256; k++) {
                            e = (s32)(c & 31) - (pal[k] & 31);
                            sx = e < 0 ? -e : e;
                            e = (s32)(c >> 5 & 31) - (pal[k] >> 5 & 31);
                            sx += e < 0 ? -e : e;
                            e = (s32)(c >> 10 & 31) - (pal[k] >> 10 & 31);
                            sx += e < 0 ? -e : e;
                            if (sx < dk) {
                                dk = sx;
                                b = k;
                            }
                        }
                        k = b;
                    }
                }
                s[y * w + x] = 0x8000 | k;
            }
    }
    if (x1 < 0) return;
    st = st0;
    k = box == 64 ? 1024 : 1366;                    /* 0x10000 / box rounded up: the step that fits a source pixel count in the box */
    if ((x1 + 1 - x0) * k > st) st = (x1 + 1 - x0) * k;
    if ((y1 + 1 - y0) * k > st) st = (y1 + 1 - y0) * k;
    for (dw = 0; dw < box && (dw * st) >> 16 <= x1 - x0; dw++);
    for (dh = 0; dh < box && (dh * st) >> 16 <= y1 - y0; dh++);
    ox = (box - dw) >> 1;
    oy = (box - dh) >> 1;
    for (y = 0; y < dh; y++)
        for (x = 0; x < dw; x++) {
            sx = (x * st) >> 16;
            c = s[(y0 + ((y * st) >> 16)) * w + (flip ? x1 - sx : x0 + sx)];
            if (!(c & 0x8000)) continue;
            if (bytes == 2)
                MEM16(out + 2 * ((oy + y) * box + ox + x)) = c;
            else
                out[(oy + y) * box + ox + x] = c;
        }
}

#endif
