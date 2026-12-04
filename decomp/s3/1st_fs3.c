/* 1ST (S3 V1.001): the file-system library, part 3 (0x0601CAD4-0x0601DB8B): the directory-record reader (a byte
 * stream over the sectors of a directory file), the transfer state machine that moves a file's sectors out of the
 * CD buffer (one state per handle, 0x6C bytes into the handle), the four transfer methods (SCU DMA, the SH-2's two
 * DMA channels, the CPU) and the small dispatchers into the access methods' function tables. */
#include "sf3.h"
#include "1st_cdfs.h"

/* the original keeps two function tables inside the slots of the functions before them; the C leaves them as they
 * are: the transfer methods' (12 bytes a method: ready, start, poll) after 0x0601D0B0, the access methods' (16
 * bytes a method: four functions) after 0x0601DA80 */
KEEP(0x0601D0EC)
KEEP(0x0601DA94)
/* a function start the library's list misses (inside 0x0601DA3C's slot; nothing calls it) */
ENTRY(0x0601DA58)

/* ---- layouts (ours, from the code) ---- */

/* a byte stream over a directory file read a sector (0x800 bytes) at a time */
struct fs3_stream {
    s32 h;               /* +0 the file handle the sectors come from (0: none, reads give zeros) */
    u8 *buf;             /* +4 the sector buffer */
    s32 pos;             /* +8 the next byte in it (-1 or > 0x7FF: read the next sector) */
    s32 sector;          /* +0xC sectors read so far */
    s32 count;           /* +0x10 sectors the directory has */
};

/* a directory record as fs_dir_record_read leaves it (0x1A bytes) */
struct fs3_dirrec {
    u32 fad;             /* +0 start frame address (the record's sector + 150) */
    u32 size;            /* +4 size in bytes */
    u8 reclen;           /* +8 the record's length in the file (0: no record) */
    u8 attr;             /* +9 0x80: a directory (else the extended-attribute byte & 0xF8) */
    u8 unit;             /* +10 unit size in sectors */
    u8 gap;              /* +11 gap in sectors */
    u8 name[12];         /* +12 "NAME.EXT" without the ";1", 0-ended when under 12; "." and ".." for the two links */
    u8 pad;              /* +24 */
    u8 fileno;           /* +25 the file number from the extended attributes (else 0) */
};

/* a directory-table entry (8 bytes + 4) as fs_dir_record_pack writes it */
struct fs3_tabent {
    u32 fad;
    u32 size;
    u8 unit;             /* +8 */
    u8 gap;              /* +9 */
    u8 fileno;           /* +10 */
    u8 attr;             /* +11 */
};

/* the transfer state, at +0x6C in a file handle */
struct fs3_xfer {
    u32 buf;             /* +0x00 the destination area */
    s32 size;            /* +0x04 its size in units */
    s32 pos;             /* +0x08 the fill position (bytes) */
    u32 chunk;           /* +0x0C the CD-buffer part being moved (a struct fs3_chunk), 0: none */
    u32 pend;            /* +0x10 the transfer record in the work area (struct fs3_pend), 0: none */
    s32 step;            /* +0x14 the most sectors for one step */
    s32 total;           /* +0x18 sectors to move (0 or less: nothing) */
    s32 done;            /* +0x1C sectors moved */
    s32 got;             /* +0x20 bytes of the chunk already moved */
    u32 uarg;            /* +0x24 the user transfer function's first argument */
    u32 ufn;             /* +0x28 the user transfer function (mode 4) */
    s32 unit;            /* +0x2C bytes per unit */
    s32 active;          /* +0x30 the state machine may run */
    s32 state;           /* +0x34 0 get a chunk, 1 get a record, 2 ready?, 3 start, 4 wait, 5 finish, 6 done, 7 */
    s32 mode;            /* +0x38 0 SCU DMA, 1 and 2 the SH-2's DMA channels, 3 CPU, 4 the user function */
};

/* a file handle as far as this part goes */
struct fs3_hnd {
    u8 b0[0x28];
    u32 method;          /* +0x28 the access method (picks a row of the table at 0x0601DA94) */
    u8 b1[0x6C - 0x2C];
    struct fs3_xfer x;   /* +0x6C */
};

struct fs3_chunk { u32 p0; s32 p4; s32 f8; s32 f12; };          /* a CD-buffer part: +8 bytes, +12 sectors */
struct fs3_pend { u32 addr; s32 p4; s32 f8; s32 f12; s32 busy; };   /* +8 bytes, +0x10 in use */

/* ---- the work area (FS_WORK), the DMA leftovers and the tables ---- */

#define FS3_WORKI(off)    (*(volatile s32 *)(FS_WORK + (off)))   /* a word of the work area */
#define FS3_PENDREC       (FS_WORK + 0x44C)                      /* the work area's one transfer record */
#define FS3_SCU_BUSY      MEM32(0x06029D94)                      /* the SCU DMA path is in use */
#define FS3_TAIL(i)       MEM32(0x060239E8 + 4 * (i))            /* a DMA's tail: [0] bytes left (size & 3), [1] source, [2] destination */
#define FS3_XTAB(m, k)    MEM32(0x0601D0EC + (m) * 12 + (k) * 4) /* transfer method m: 0 ready, 1 start, 2 poll */
#define FS3_ATAB(m, k)    MEM32(0x0601DA94 + (m) * 16 + (k) * 4) /* access method m: its four functions */
#define FS3_I32(base, off) (*(s32 *)((u32)(base) + (off)))

/* the SCU DMA falls back to the CPU for a destination in low work RAM or in the A-bus / B-bus areas */
#define FS3_CPU_AREA(a) ((((a) & 0x0FFFFFFF) - 0x00200000) <= 0x000FFFFF || (((a) & 0x0FFFFFFF) - 0x02000000) <= 0x038FFFFF)

/* ---- calls out of this part ---- */

#define fs3_sector_read     CALLF(FN(0x0601A048), s32, (s32, s32, u8 *, s32))    /* (handle, 1, buffer, bytes): bytes read, or an error */
#define fs3_div             CALLF(0x06020E14, s32, (s32, s32))               /* signed divide (0 for a zero divisor) */
#define fs3_scu_dma_set     CALLF(FN(0x0600EFA8), void, (u32 *, s32))            /* SCU DMA: the parameter block */
#define fs3_scu_dma_go      CALLF(FN(0x0600F02C), void, (s32))
#define fs3_scu_dma_run     CALLF(FN(0x0600F0B4), void, (u32, u32))              /* (destination, size) */
#define fs3_scu_dma_state   CALLF(FN(0x0600F0D4), void, (s32 *, s32))
#define fs3_cpudma_do       CALLF(FN(0x0600DEDC), void, (u32, u32, s32, s32))    /* (source, destination, bytes, kind) */
#define fs3_cpudma_busy     CALLF(FN(0x0600F108), s32, (s32))

/* calls into this part (by address) */
#define fs3_stream_read     CALLF(FN(0x0601CAD4), s32, (struct fs3_stream *, u8 *, s32))
#define fs3_stream_u8       CALLF(FN(0x0601CB94), u8, (struct fs3_stream *, s32 *))
#define fs3_stream_u16      CALLF(FN(0x0601CBC0), u16, (struct fs3_stream *, s32 *))
#define fs3_stream_u16_both CALLF(FN(0x0601CBEC), u16, (struct fs3_stream *, s32 *))
#define fs3_stream_u32_both CALLF(FN(0x0601CC40), u32, (struct fs3_stream *, s32 *))
#define fs3_stream_u32      CALLF(FN(0x0601CC8C), u32, (struct fs3_stream *, s32 *))
#define fs3_stream_len_byte CALLF(FN(0x0601CCB4), u8, (struct fs3_stream *, s32 *))
#define fs3_xfer_set_unit   CALLF(FN(0x0601D178), void, (struct fs3_xfer *, s32))
#define fs3_xfer_set_mode   CALLF(FN(0x0601D164), s32, (struct fs3_xfer *, s32))
#define fs3_xfer_step       CALLF(FN(0x0601D3AC), s32, (struct fs3_hnd *, s32 *))
#define fs3_xfer_chunk_get  CALLF(FN(0x0601D4B0), void, (struct fs3_hnd *))
#define fs3_xfer_pend_make  CALLF(FN(0x0601D538), u32, (struct fs3_xfer *))
#define fs3_xfer_ready      CALLF(FN(0x0601D81C), s32, (struct fs3_xfer *))
#define fs3_xfer_start      CALLF(FN(0x0601D884), s32, (struct fs3_hnd *))
#define fs3_xfer_poll       CALLF(FN(0x0601D954), s32, (struct fs3_xfer *))
#define fs3_xfer_space      CALLF(FN(0x0601D9F0), s32, (struct fs3_xfer *))
#define fs3_copy_tail       CALLF(FN(0x0601D9BC), void, (s32, u8 *, u32 *))
#define fs3_pend_new        CALLF(FN(0x0601DA04), u32, (struct fs3_xfer *, s32))
#define fs3_pend_done       CALLF(FN(0x0601DA3C), void, (struct fs3_xfer *, struct fs3_pend *))
#define fs3_cpudma_start    CALLF(FN(0x0601D678), void, (s32, u32, s32, u32, s32, s32))
#define fs3_cpudma_poll     CALLF(FN(0x0601D6E8), s32, (s32))
#define fs3_cpudma_ready    CALLF(FN(0x0601D66C), s32, (s32))
#define fs3_chunk_new       CALLF(FN(0x0601DB14), u32, (struct fs3_hnd *, s32))
#define fs3_chunk_prep      CALLF(FN(0x0601DB3C), s32, (struct fs3_chunk *, u32))
#define fs3_chunk_put       CALLF(FN(0x0601DB64), void, (struct fs3_hnd *, u32, s32))

/* ---- the directory file's byte stream ---- */

/* n bytes of the stream into dst. No handle: n zero bytes, 0. Otherwise from the sector buffer, a sector read in
 * (0x800 bytes) when the buffer is spent or never filled (a short read: its error, or -1 for a short count that
 * isn't one); 0 once all n are in */
ORIG(0x0601CAD4) s32 fs_stream_read(struct fs3_stream *s, u8 *dst, s32 n)
{
    s32 r, len;
    if (s->h == 0) {
        cdfs_memset((u32)dst, 0, n);
        return 0;
    }
    if (s->pos == -1 || s->pos > 0x7FF) {
        r = fs3_sector_read(s->h, 1, s->buf, 0x800);
        if (r != 0x800)
            return r >= 0 ? -1 : r;
        s->pos = 0;
    }
    len = 0x800 - s->pos;
    if (len >= n)
        len = n;
    cdfs_memcpy((u32)dst, (u32)s->buf + s->pos, len);
    s->pos += len;
    if (len >= n)
        return 0;
    n -= len;
    r = fs3_sector_read(s->h, 1, s->buf, 0x800);
    if (r != 0x800)
        return r >= 0 ? -1 : r;
    cdfs_memcpy((u32)dst + len, (u32)s->buf, n);
    s->pos = n;
    return 0;
}

/* one byte; *err the read's result (the byte is not set when it failed) */
ORIG(0x0601CB94) u8 fs_stream_u8(struct fs3_stream *s, s32 *err)
{
    u8 v;
    *err = fs3_stream_read(s, &v, 1);
    return v;
}

/* two bytes as a big-endian halfword */
ORIG(0x0601CBC0) u16 fs_stream_u16(struct fs3_stream *s, s32 *err)
{
    u16 v;
    *err = fs3_stream_read(s, (u8 *)&v, 2);
    return v;
}

/* a halfword stored twice (little- then big-endian): the second, 0 on an error */
ORIG(0x0601CBEC) u16 fs_stream_u16_both(struct fs3_stream *s, s32 *err)
{
    u16 a, b;
    *err = fs3_stream_read(s, (u8 *)&a, 2);
    if (*err == 0) {
        *err = fs3_stream_read(s, (u8 *)&b, 2);
        if (*err == 0)
            return b;
    }
    return 0;
}

/* a word stored twice (little- then big-endian): the second, 0 on an error */
ORIG(0x0601CC40) u32 fs_stream_u32_both(struct fs3_stream *s, s32 *err)
{
    u32 a, b;
    *err = fs3_stream_read(s, (u8 *)&a, 4);
    if (*err == 0) {
        *err = fs3_stream_read(s, (u8 *)&b, 4);
        if (*err == 0)
            return b;
    }
    return 0;
}

/* four bytes as a big-endian word */
ORIG(0x0601CC8C) u32 fs_stream_u32(struct fs3_stream *s, s32 *err)
{
    u32 v;
    *err = fs3_stream_read(s, (u8 *)&v, 4);
    return v;
}

/* a record's length byte: a 0 means the rest of the sector is padding, so the next sector is read (none left: 0)
 * and its first byte is the length */
ORIG(0x0601CCB4) u8 fs_stream_len_byte(struct fs3_stream *s, s32 *err)
{
    u8 c;
    s32 r;
    c = fs3_stream_u8(s, err);
    if (*err != 0)
        return 0;
    if (c != 0)
        return c;
    s->sector++;
    if (s->sector >= s->count)
        return 0;
    r = fs3_sector_read(s->h, 1, s->buf, 0x800);
    if (r == 0x800) {
        s->pos = c;
        c = fs3_stream_u8(s, err);
        if (*err == 0)
            return c;
    } else if (r > 0)
        *err = -1;
    else
        *err = r;
    return 0;
}

/* the next directory record into o: its length byte (0 when there is none, or no handle), the extended-attribute
 * length (skipped), start (+150) and size (both-endian), a date (skipped), flags, unit and gap sizes, the
 * volume number (skipped), the name length and the name. The name keeps its first 8 characters and, after a '.',
 * up to 4 more (12 in all, the ";1" dropped), 0-ended when it is under 12; byte 0 is ".", byte 1 is "..". A
 * record longer than its fixed part and name carries the extended attributes: 4 bytes skipped, the attribute
 * byte & 0xF8, 1 skipped, the signature halfword skipped, the file number, the rest skipped; else the attribute
 * is 0x80 for a directory flag. Returns 0, or the error of the read that failed */
ORIG(0x0601CD40) s32 fs_dir_record_read(struct fs3_stream *s, struct fs3_dirrec *o)
{
    s32 err, i, n, used, lim, flags;
    s8 c;
    u8 len, *p, *ext;
    if (s->h == 0) {
        o->reclen = 0;
        return 0;
    }
    len = fs3_stream_len_byte(s, &err);
    o->reclen = len;
    if (err != 0)
        return err;
    if (len == 0)
        return 0;
    fs3_stream_u8(s, &err);
    if (err != 0)
        return err;
    o->fad = fs3_stream_u32_both(s, &err) + 150;
    if (err != 0)
        return err;
    o->size = fs3_stream_u32_both(s, &err);
    if (err != 0)
        return err;
    for (i = 0; i <= 6; i++) {
        fs3_stream_u8(s, &err);
        if (err != 0)
            return err;
    }
    flags = fs3_stream_u8(s, &err);
    if (err != 0)
        return err;
    o->unit = fs3_stream_u8(s, &err);
    if (err != 0)
        return err;
    o->gap = fs3_stream_u8(s, &err);
    if (err != 0)
        return err;
    fs3_stream_u16_both(s, &err);
    if (err != 0)
        return err;
    n = fs3_stream_u8(s, &err);
    if (err != 0)
        return err;
    used = n + 33;
    p = o->name;
    ext = p;
    c = 0;
    i = 0;
    lim = n > 8 ? 8 : n;
    while (i < lim) {                           /* up to 8 characters, to a '.' or the ';' */
        c = (s8)fs3_stream_u8(s, &err);
        i++;
        if (err != 0)
            return err;
        if (c == ';')
            break;
        *p++ = c;
        if (c == '.') {
            ext = p;
            break;
        }
    }
    if (c == ';') {
        while (i < n) {
            fs3_stream_u8(s, &err);
            i++;
            if (err != 0)
                return err;
        }
    } else {
        if (c != '.') {                         /* eight characters and no '.': skip to one */
            while (i < n) {
                c = (s8)fs3_stream_u8(s, &err);
                i++;
                if (err != 0)
                    return err;
                if (c == '.') {
                    *p++ = c;
                    ext = p;
                    break;
                }
            }
        }
        while (i < n) {                         /* the extension: at most 4 characters, 12 in all */
            c = (s8)fs3_stream_u8(s, &err);
            i++;
            if (err != 0)
                return err;
            if (c == ';') {
                while (i < n) {
                    fs3_stream_u8(s, &err);
                    i++;
                    if (err != 0)
                        return err;
                }
                break;
            }
            if (p - ext <= 3 && p - o->name <= 11)
                *p++ = c;
        }
    }
    if (p - o->name <= 11)
        *p = 0;
    if (((n + 1) & 1) != 0) {                   /* an even name length: one padding byte */
        fs3_stream_u8(s, &err);
        if (err != 0)
            return err;
        used++;
    }
    c = (s8)o->name[0];
    if (c == 0) {
        o->name[0] = '.';
        o->name[1] = 0;
    } else if (c == 1) {
        o->name[0] = '.';
        o->name[1] = '.';
        o->name[2] = 0;
    }
    if (used < o->reclen) {
        fs3_stream_u32(s, &err);
        if (err != 0)
            return err;
        o->attr = fs3_stream_u8(s, &err) & 0xF8;
        if (err != 0)
            return err;
        fs3_stream_u8(s, &err);
        if (err != 0)
            return err;
        fs3_stream_u16(s, &err);
        if (err != 0)
            return err;
        o->fileno = fs3_stream_u8(s, &err);
        if (err != 0)
            return err;
        used += 9;
        if (used >= o->reclen)
            return 0;
        do {
            fs3_stream_u8(s, &err);
            if (err != 0)
                return err;
            used++;
        } while (used < o->reclen);
        return 0;
    }
    o->attr = (flags & 2) ? 0x80 : 0;
    o->fileno = 0;
    return 0;
}

/* a record into the directory-table entry layout */
ORIG(0x0601D0B0) void fs_dir_record_pack(struct fs3_tabent *d, const struct fs3_dirrec *s)
{
    d->fad = s->fad;
    d->size = s->size;
    d->fileno = s->fileno;
    d->attr = s->attr;
    d->unit = s->unit;
    d->gap = s->gap;
}

/* ---- the transfer state ---- */

/* a fresh state: nothing set, one sector a step, one byte a unit, the CPU method; returns it */
ORIG(0x0601D11C) struct fs3_xfer *fs_xfer_init(struct fs3_xfer *t)
{
    t->buf = 0;
    t->size = 0;
    t->pos = 0;
    t->chunk = 0;
    t->pend = 0;
    t->step = 1;
    t->total = 0;
    t->done = 0;
    t->got = 0;
    fs3_xfer_set_unit(t, 1);
    t->state = 0;
    fs3_xfer_set_mode(t, 3);
    return t;
}

/* the method (0-4); the user function's words cleared; returns the old method */
ORIG(0x0601D164) s32 fs_xfer_set_mode(struct fs3_xfer *t, s32 mode)
{
    s32 old;
    t->uarg = 0;
    t->ufn = 0;
    old = t->mode;
    t->mode = mode;
    return old;
}

/* bytes per unit */
ORIG(0x0601D178) void fs_xfer_set_unit(struct fs3_xfer *t, s32 unit)
{
    t->unit = unit;
}

/* sectors to move; none done. When the machine was finished (6) it is idle again, and for the SH-2 DMA methods
 * and the CPU the fill position is rounded up to 4 */
ORIG(0x0601D184) void fs_xfer_set_total(struct fs3_xfer *t, s32 total)
{
    t->total = total;
    t->done = 0;
    if (t->state == 6) {
        t->state = 0;
        if ((u32)(t->mode - 1) < 2 || t->mode == 3)
            t->pos = (t->pos + 3) & ~3;
    }
}

/* sectors to move */
ORIG(0x0601D1B8) s32 fs_xfer_total(struct fs3_xfer *t)
{
    return t->total;
}

/* sectors moved */
ORIG(0x0601D1C4) s32 fs_xfer_done(struct fs3_xfer *t)
{
    return t->done;
}

/* the most sectors for a step; returns the old */
ORIG(0x0601D1D0) s32 fs_xfer_set_step(struct fs3_xfer *t, s32 step)
{
    s32 old = t->step;
    t->step = step;
    return old;
}

/* the machine may run */
ORIG(0x0601D1DC) void fs_xfer_activate(struct fs3_xfer *t)
{
    t->active = 1;
}

/* the machine is stopped */
ORIG(0x0601D1E8) void fs_xfer_deactivate(struct fs3_xfer *t)
{
    t->active = 0;
}

/* finish the handle's transfer: steps until it is done (or 0x600000 steps; the count kept in the work area), the
 * chunk in hand given back (p goes on to the give-back) and counted, the pending record released; state 6 */
ORIG(0x0601D1F4) void fs_xfer_finish(struct fs3_hnd *h, s32 p)
{
    struct fs3_xfer *t = &h->x;
    s32 tmp;
    FS3_WORKI(0xC8) = 0;
    if (t->state != 0) {
        while ((u32)(t->state - 6) > 1) {
            fs3_xfer_step(h, &tmp);
            if (++FS3_WORKI(0xC8) > 0x600000)
                break;
            if (t->state == 0)
                break;
        }
    }
    if (t->chunk != 0) {
        fs3_chunk_put(h, t->chunk, p);
        t->done += FS3_I32(t->chunk, 12);
        t->chunk = 0;
    }
    if (t->pend != 0) {
        fs3_pend_done(t, (struct fs3_pend *)t->pend);
        t->pend = 0;
    }
    t->state = 6;
}

/* one or two steps (two for the first three methods when a step is under way); stops at 7, or any state but 0 and
 * 6; returns the last step's state (6 if none ran) */
ORIG(0x0601D2A8) s32 fs_xfer_run(struct fs3_hnd *h, s32 *out)
{
    struct fs3_xfer *t = &h->x;
    s32 r = 6, n, i;
    switch (t->mode) {
    case 0:
    case 1:
    case 2:
        n = t->state != 0 ? 2 : 1;
        break;
    default:
        n = 1;
    }
    for (i = 0; i < n; i++) {
        r = fs3_xfer_step(h, out);
        if (r == 7)
            return 7;
        if (r != 0 && r != 6)
            return r;
    }
    return r;
}

/* the machine taken as far as a chunk: state 6 when nothing is left to move; else idle (0) gets a chunk (state 5),
 * and state 5 gives it back, counts it and goes on to 0 (more to move) or 6; returns the state */
ORIG(0x0601D32C) s32 fs_xfer_drain(struct fs3_hnd *h)
{
    struct fs3_xfer *t = &h->x;
    if (t->total <= 0)
        return 6;
    if (t->active == 0)
        return t->state;
    if (t->state == 0) {
        fs3_xfer_chunk_get(h);
        if (t->chunk == 0)
            return t->state;
        t->state = 5;
    } else if (t->state != 5)
        return t->state;
    fs3_chunk_put(h, t->chunk, -1);
    t->done += FS3_I32(t->chunk, 12);
    t->chunk = 0;
    if (t->done < t->total)
        t->state = 0;
    else
        t->state = 6;
    return t->state;
}

/* one step of the machine, as far as it gets: 0 get a chunk of the CD buffer, 1 make the transfer record,
 * 2 the method ready?, 3 start the transfer, 4 wait for it (a pending transfer leaves the step; *out = 1 when it
 * ended), 5 give a fully moved chunk back and count it, release the record, then 0 or 6. *out is 1 when the step
 * got past the wait; returns the state */
ORIG(0x0601D3AC) s32 fs_xfer_step(struct fs3_hnd *h, s32 *out)
{
    struct fs3_xfer *t = &h->x;
    s32 r = 0;
    if (t->total <= 0) {
        *out = 0;
        return 6;
    }
    if (t->active != 0) {
        switch (t->state) {
        case 0:
            fs3_xfer_chunk_get(h);
            if (t->chunk == 0)
                break;
            t->state = 1;
        case 1:
            fs3_xfer_pend_make(t);
            if (t->pend == 0)
                break;
            t->state = 2;
        case 2:
            if (fs3_xfer_ready(t) == 0)
                break;
            t->state = 3;
        case 3:
            if (fs3_xfer_start(h) == 0)
                break;
            t->state = 4;
        case 4:
            if (fs3_xfer_poll(t) > 0)
                break;
            r = 1;
            t->state = 5;
        case 5:
            if (t->got == FS3_I32(t->chunk, 8)) {
                fs3_chunk_put(h, t->chunk, -1);
                t->done += FS3_I32(t->chunk, 12);
                t->chunk = 0;
            }
            fs3_pend_done(t, (struct fs3_pend *)t->pend);
            t->pend = 0;
            if (t->done < t->total)
                t->state = 0;
            else
                t->state = 6;
        }
    }
    *out = r;
    return t->state;
}

/* get the next chunk (state 0): the sectors to ask for are what is left, at most a step; with a unit over 1 byte
 * at most what the rest of the chunk in hand or the area has room for, in units. No chunk in hand: one is asked
 * for (a new one starts at byte 0) */
ORIG(0x0601D4B0) void fs_xfer_chunk_get(struct fs3_hnd *h)
{
    struct fs3_xfer *t = &h->x;
    s32 n = t->total - t->done, m;
    u32 c;
    if (n > t->step)
        n = t->step;
    if (t->unit > 1) {
        if (t->chunk != 0)
            n = fs3_div(FS3_I32(t->chunk, 8) - t->got, t->unit);
        m = fs3_div(fs3_xfer_space(&h->x), t->unit);
        if (n > m)
            n = m;
    }
    c = t->chunk;
    if (c == 0) {
        t->chunk = fs3_chunk_new(h, n);
        if (t->chunk != 0)
            t->got = c;
    }
}

/* make the transfer record (state 1) for what is left of the chunk, or the area's room if that is less (with a
 * unit over 1 byte the whole chunk); kept in t->pend and returned */
ORIG(0x0601D538) u32 fs_xfer_pend_make(struct fs3_xfer *t)
{
    s32 n, room;
    if (t->unit > 1)
        n = FS3_I32(t->chunk, 8);
    else {
        n = FS3_I32(t->chunk, 8) - t->got;
        room = fs3_xfer_space(t);
        if (n >= room)
            n = room;
    }
    t->pend = fs3_pend_new(t, n);
    return t->pend;
}

/* ---- the four transfer methods: ready, start, poll ---- */

/* SCU DMA (method 0) is always ready */
ORIG(0x0601D594) s32 fs_scu_dma_ready(void)
{
    return 1;
}

/* SCU DMA: size bytes from src to dst (strides of 4 bytes where a stride is given; the write stride is 1 for a
 * destination in sound RAM, 2 elsewhere), the parameter block built here, the path marked busy; nothing for no
 * destination */
ORIG(0x0601D5A0) void fs_scu_dma_start(u32 dst, s32 dstride, u32 src, s32 sstride, u32 size)
{
    u32 blk[10];
    if (dst == 0)
        return;
    blk[0] = src;
    blk[1] = dst;
    blk[2] = size;
    blk[3] = sstride != 0 ? 0x100 : 0;
    if (dstride == 0)
        blk[4] = 0;
    else
        blk[4] = ((dst & 0x0FFFFFFF) + 0xFA600000) > 0x5DFFFF ? 2 : 1;
    blk[5] = 0;
    blk[6] = 0;
    blk[7] = 0;
    blk[8] = 7;
    blk[9] = 3;
    FS3_SCU_BUSY = 1;
    fs3_scu_dma_set(blk, 0);
    fs3_scu_dma_go(0);
    fs3_scu_dma_run(dst, size);
}

/* SCU DMA: still running (1), or ended (0, the path no longer busy) */
ORIG(0x0601D63C) s32 fs_scu_dma_poll(void)
{
    s32 v;
    fs3_scu_dma_state(&v, 0);
    if (v != 1) {
        FS3_SCU_BUSY = 0;
        return 0;
    }
    return v;
}

/* the SH-2 DMA channels are always ready */
ORIG(0x0601D66C) s32 fs_cpudma_ready(s32 ch)
{
    return 1;
}

/* an SH-2 DMA transfer of size bytes (the whole words by the channel, kind 14, or 17 for a zero e), the bytes
 * past the last whole word and where the two pointers end (stride in words, a stride per word moved) left in the
 * tail record for the poll */
ORIG(0x0601D678) void fs_cpudma_start(s32 ch, u32 dst, s32 dstride, u32 src, s32 sstride, s32 size)
{
    u32 words = (u32)size >> 2;
    if ((s32)words > 0)
        fs3_cpudma_do(src, dst, size, sstride != 0 ? 14 : 17);
    FS3_TAIL(0) = size & 3;
    FS3_TAIL(2) = dst + dstride * words * 4;
    FS3_TAIL(1) = src + sstride * words * 4;
}

/* the SH-2 DMA channel still busy (1); else the tail bytes copied by the CPU, 0 */
ORIG(0x0601D6E8) s32 fs_cpudma_poll(s32 ch)
{
    if (fs3_cpudma_busy(ch) != 0)
        return 1;
    fs3_copy_tail(FS3_TAIL(0), (u8 *)FS3_TAIL(2), (u32 *)FS3_TAIL(1));
    return 0;
}

/* method 1 (channel 0) */
ORIG(0x0601D71C) s32 fs_cpudma0_ready(void)
{
    return fs3_cpudma_ready(0);
}

ORIG(0x0601D734) void fs_cpudma0_start(u32 dst, s32 dstride, u32 src, s32 sstride, s32 size)
{
    fs3_cpudma_start(0, dst, dstride, src, sstride, size);
}

ORIG(0x0601D758) s32 fs_cpudma0_poll(void)
{
    return fs3_cpudma_poll(0);
}

/* method 2 (channel 1) */
ORIG(0x0601D770) s32 fs_cpudma1_ready(void)
{
    return fs3_cpudma_ready(1);
}

ORIG(0x0601D788) void fs_cpudma1_start(u32 dst, s32 dstride, u32 src, s32 sstride, s32 size)
{
    fs3_cpudma_start(1, dst, dstride, src, sstride, size);
}

ORIG(0x0601D7AC) s32 fs_cpudma1_poll(void)
{
    return fs3_cpudma_poll(1);
}

/* the CPU method is always ready */
ORIG(0x0601D7C4) s32 fs_cpu_ready(void)
{
    return 1;
}

/* the CPU copy: size / 4 words (a stride in words after each, on each side), then the last size & 3 bytes */
ORIG(0x0601D7D0) __attribute__((optimize("no-tree-scev-cprop"))) void fs_cpu_copy(u32 *dst, s32 dstride, u32 *src, s32 sstride, u32 size)
{
    s32 i, words;
    if (dst == 0)
        return;
    words = size >> 2;
#if OPT_COMBAT_FAST_LOAD
    /* the destination's stride 1 (every loader read) with the source's 1 (a buffer in memory) or 0 (the CD block's data port: one address): four words
     * a pass, the same loads and stores in the same order, the loop's own cost a quarter */
    if (dstride == 1 && sstride == 1) {
        i = words >> 2;
        while (i-- > 0) {
            ((volatile u32 *)dst)[0] = ((volatile u32 *)src)[0];
            ((volatile u32 *)dst)[1] = ((volatile u32 *)src)[1];
            ((volatile u32 *)dst)[2] = ((volatile u32 *)src)[2];
            ((volatile u32 *)dst)[3] = ((volatile u32 *)src)[3];
            dst += 4;
            src += 4;
        }
        words &= 3;
    } else if (dstride == 1 && sstride == 0) {
        i = words >> 2;
        while (i-- > 0) {
            ((volatile u32 *)dst)[0] = *(volatile u32 *)src;
            ((volatile u32 *)dst)[1] = *(volatile u32 *)src;
            ((volatile u32 *)dst)[2] = *(volatile u32 *)src;
            ((volatile u32 *)dst)[3] = *(volatile u32 *)src;
            dst += 4;
        }
        words &= 3;
    }
#endif
    for (i = 0; i < words; i++) {
        *(volatile u32 *)dst = *(volatile u32 *)src;
        dst += dstride;
        src += sstride;
    }
    fs3_copy_tail(size & 3, (u8 *)dst, src);
}

/* the CPU transfer is never pending */
ORIG(0x0601D810) s32 fs_cpu_poll(void)
{
    return 0;
}

/* the method is ready (state 2): the user function (4) always; SCU DMA for a destination it can't reach is the
 * CPU's */
ORIG(0x0601D81C) s32 fs_xfer_ready(struct fs3_xfer *t)
{
    s32 m = t->mode;
    u32 a;
    if (m == 0) {
        a = *(u32 *)t->pend;
        if (FS3_CPU_AREA(a))
            m = 3;
    } else if (m == 4)
        return 1;
    return ((s32 (*)(void))FS3_XTAB(m, 0))();
}

/* start the transfer (state 3) of the pending record from the chunk: the user function (4) is asked for the
 * sectors (a negative answer is the error, 0 returned); else, on the first start of a chunk its access method
 * prepares it, and the method starts moving the record's bytes from the chunk (past what is moved already) to the
 * record's destination; returns 1 started */
ORIG(0x0601D884) s32 fs_xfer_start(struct fs3_hnd *h)
{
    struct fs3_xfer *t = &h->x;
    struct fs3_chunk *c = (struct fs3_chunk *)t->chunk;
    struct fs3_pend *p = (struct fs3_pend *)t->pend;
    s32 m, r;
    if (t->mode == 4) {
        r = ((s32 (*)(u32, s32))t->ufn)(t->uarg, c->f12);
        if (r >= 0) {
            c->f12 = r;
            p->f12 = r;
            r = r * t->unit;
            c->f8 = r;
            p->f8 = r;
            t->got = r;
            return 1;
        }
        c->f8 = r;
        return 0;
    }
    if (t->got == 0) {
        if (fs3_chunk_prep(c, (u32)h + 12) == 0)
            return 0;
    }
    m = t->mode;
    if (m == 0 && FS3_CPU_AREA(p->addr))
        m = 3;
    ((s32 (*)(u32, s32, u32, s32, s32))FS3_XTAB(m, 1))(p->addr, p->p4, c->p0 + t->got * c->p4, c->p4, p->f8);
    t->got += p->f8;
    return 1;
}

/* the transfer still pending (state 4): >0; for the user function the sign bit of the record's word 12 */
ORIG(0x0601D954) s32 fs_xfer_poll(struct fs3_xfer *t)
{
    s32 m = t->mode;
    struct fs3_pend *p = (struct fs3_pend *)t->pend;
    u32 a = p->addr;
    if (m == 0) {
        if (FS3_CPU_AREA(a))
            m = 3;
    } else if (m == 4)
        return (u32)p->f12 >> 31;
    return ((s32 (*)(void))FS3_XTAB(m, 2))();
}

/* the n (0 to 3) leading bytes of the word at src, byte by byte to dst */
ORIG(0x0601D9BC) void fs_copy_tail(s32 n, u8 *dst, u32 *src)
{
    u32 w;
    s32 i;
    if (n > 0) {
        w = *src;
        for (i = 0; i < n; i++)
            *dst++ = ((u8 *)&w)[i];
    }
}

/* the fill position */
ORIG(0x0601D9E4) s32 fs_xfer_pos(struct fs3_xfer *t)
{
    return t->pos;
}

/* the room left in the area, bytes */
ORIG(0x0601D9F0) s32 fs_xfer_space(struct fs3_xfer *t)
{
    return t->size * t->unit - t->pos;
}

/* the work area's transfer record for n bytes at the fill position, unless it is in use (0); returns it */
ORIG(0x0601DA04) u32 fs_pend_new(struct fs3_xfer *t, s32 n)
{
    struct fs3_pend *p = (struct fs3_pend *)FS3_PENDREC;
    if (p->busy != 0)
        return 0;
    p->addr = t->buf + t->pos;
    p->p4 = 1;
    p->f8 = n;
    p->busy = 1;
    return (u32)p;
}

/* the record's bytes counted into the fill position (not for the user function), the record free */
ORIG(0x0601DA3C) void fs_pend_done(struct fs3_xfer *t, struct fs3_pend *p)
{
    if (t->mode != 4)
        t->pos += p->f8;
    p->busy = 0;
}

/* the area, its size in units and the unit */
ORIG(0x0601DA58) void fs_xfer_area_get(struct fs3_xfer *t, u32 *buf, s32 *size, s32 *unit)
{
    *buf = t->buf;
    *size = t->size;
    *unit = t->unit;
}

/* the area (address, size in units, bytes per unit), the fill position back to 0 */
ORIG(0x0601DA6C) void fs_xfer_area_set(struct fs3_xfer *t, u32 buf, s32 size, s32 unit)
{
    t->buf = buf;
    t->size = size;
    t->unit = unit;
    t->pos = 0;
}

/* the user transfer function (fn(arg, sectors) -> sectors moved) and its method (4) */
ORIG(0x0601DA80) void fs_xfer_user_set(struct fs3_hnd *h, u32 fn, u32 arg)
{
    h->x.uarg = arg;
    h->x.ufn = fn;
    h->x.mode = 4;
}

/* ---- the access methods' dispatchers (the handle's +0x28 picks the row, +12 is the object they take) ---- */

ORIG(0x0601DAC4) s32 fs_hnd_method_call(struct fs3_hnd *h, s32 a, s32 b)
{
    return ((s32 (*)(u32, s32, s32))FS3_ATAB(h->method, 0))((u32)h + 12, a, b);
}

ORIG(0x0601DAE8) s32 fs_hnd_method_call_ffff(struct fs3_hnd *h)
{
    return ((s32 (*)(u32, s32, s32))FS3_ATAB(h->method, 0))((u32)h + 12, 0xFFFF, 0);
}

/* a new chunk of n sectors from the access method */
ORIG(0x0601DB14) u32 fs_chunk_new(struct fs3_hnd *h, s32 n)
{
    return ((u32 (*)(u32, s32))FS3_ATAB(h->method, 1))((u32)h + 12, n);
}

/* the method's preparation of a chunk, given the object at +12's method word's address */
ORIG(0x0601DB3C) s32 fs_chunk_prep(struct fs3_chunk *c, u32 obj)
{
    return ((s32 (*)(struct fs3_chunk *, u32))FS3_ATAB(FS3_I32(obj, 28), 2))(c, obj + 28);
}

/* give a chunk back to the CD buffer (b: -1 for all of it, else what the method takes) */
ORIG(0x0601DB64) void fs_chunk_put(struct fs3_hnd *h, u32 a, s32 b)
{
    ((void (*)(u32, u32, s32))FS3_ATAB(h->method, 3))((u32)h + 12, a, b);
}
