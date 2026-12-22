/* RAMCART_CACHE's read cache (options.h; "4MB only"), its code in the cartridge code block (rcc2, 16 Dec 2026): the CD reads of 1ST's
 * load queue served from the 4 MB RAM cartridge after the first time. Until this date the code was 1ST's own (1st.c, 30 Nov 2026), about
 * 2,090 bytes, and with the owner's plan the all-in-one's 1ST had 1,950 spare (Work/jobq/r7m_fitrc.log: "ALL: DOES NOT FIT"). By the
 * owner's RAM tiers (10 Dec: a Tweak's code goes into the cartridge code block when its module is full) the bodies are here, built into
 * _CART.BIN (decomp/s3/cart_code.c, table entries 16-26); 1ST keeps only the hooks (1st.c, the RC_ macros), which call these through the
 * block's jump table once the cache is started. The same code as 1ST had, the same files cached and the same reads served: 1ST's boot
 * (s1st_main) loads the block (RC_START, cart_map.h) before its first read, and rc_start starts the cache. docs/ENGINE_NOTES.md "The RAM
 * cartridge read cache".
 *
 * The cartridge is at A-bus CS0, cache-through 0x22400000-0x227FFFFF; 0x22400000-0x2243FFFF stay the other cartridge users' (cart_map.h);
 * the cache is 0x22440000 to CART_RC_END:
 *   header 0x22440000: +0 magic (rc_start writes it last; 1ST's boot clears it: 1ST's hooks run only while it is there), +4 next data
 *     address (the write point), +8 next entry slot, +12 the cached read being copied (its record's address, 0 none), +16 its source,
 *     +20 its destination, +24 bytes left, +28 its total, +32 hits, +36 fills, +40 bytes served, +44 bytes filled (counters, for the
 *     measurements), +48 to +75 s1st_load_cb's figures between its hooks (RC_S_ below), +0x60 the pending read-ahead of each load slot
 *     {byte offset, bytes asked, stream position} x 8 (12 bytes each, to 0xC0)
 *   entries 0x22440100: 128 x 32 bytes {dir word 0, dir word 1, offset, bytes asked, length, cartridge address, valid, -}
 *   data 0x22442000 to CART_RC_END, written round the ring: a new file goes at the write point (to the start when it does not
 *     fit) and the entries it overwrites are dropped (first in, first out; none over 512 KB; none that a queued read holds)
 * The key is the file's directory entry (its first two words, the disc address and the size: a scenario bank's directory
 * gives other files other extents, so a switch needs no flush) with the read's byte offset and bytes asked. Only reads into
 * work RAM, 4-byte aligned. Not on the cartridge (the ID byte is not 0x5C) or not started: nothing here runs */
#ifndef RAMCART_CACHE_H
#define RAMCART_CACHE_H

#include "cart_map.h"

#define RC_ID           MEM8(0x24FFFFFF)           /* the cartridge's ID byte: 0x5A 1 MB, 0x5C 4 MB, else none (Sega ST-TECH 47) */
#define RC_HDR          0x22440000
#define RC_MAGIC        CART_RC_MAGIC              /* 'RCC1' (cart_map.h) */
#define RC_W(o)         MEM32(RC_HDR + (o))
#define RC_ENT          (RC_HDR + 0x100)
#define RC_NENT         128
#define RC_DATA         0x22442000
#define RC_END          CART_RC_END                /* 0x227F0000; 0x227DC000 with OPT_EXTENDED_CHARS (cart_map.h: its 80 KB are the characters') */
#define RC_MAXLEN       0x80000
#define RC_CHUNK        0x10000                    /* bytes copied from the cartridge a frame */
#define RC_PF(slot)     (RC_HDR + 0x60 + (slot) - RC_SLOT0)   /* a load slot's pending read-ahead, at the slot's own offset (12 bytes each: no division) */
#define RC_VS           (RC_HDR + 0x1200)          /* 16 virtual read-aheads of 16 bytes: file id + 1, position (bytes), sectors left (-1: to the file's end), the file's disc address */
#define RC_REC(i)       (0x06024400 + (i) * 32)    /* 1ST's read records (1st.c LOAD_REC: +0 file id, +4 to, +8 offset, +12 bytes, +16 callback, +20 its argument, +24 state, +28 the cache's mark) */
#define RC_INDEX        MEM32(0x06028310)          /* the read record being served (1st.c LOAD_INDEX) */
#define RC_SLOT0        0x060237E4                 /* 1ST's load slots (1st.c LOAD_SLOTS: +0 file id, +4 sectors left, +8 GFS handle) */
#define RC_DIR          MEM32(0x06024618)          /* GFS's directory table (12 bytes an entry) */
#define RC_DIRN         MEM32(0x06024614)          /* its entries */
/* the cache started in this boot: the 4 MB cartridge (its ID byte read first: without it nothing else is read) and the header's magic */
#define RC_READY()      (RC_ID == 0x5C && RC_W(0) == RC_MAGIC)
_Static_assert(RC_HDR == CART_RC_ADDR && RC_END == CART_RC_END, "the read cache left its range in cart_map.h");

/* s1st_load_cb's figures from one hook to the next (rc_cb_lookup, rc_cb_nsct, rc_cb_end), in the header: until this date they were the
 * function's locals (rcf, rcm, rcp, rcl, rcr, rcok). Only the main thread writes them, with the loader busy (0x06021548): the frame job
 * that the interrupt runs does not enter the queue meanwhile */
#define RC_S_KEEP       0x30                       /* the read to be kept when it ends (rcf) */
#define RC_S_AHEAD      0x34                       /* the cache's read-ahead starts at this read (rcm) */
#define RC_S_POS        0x38                       /* its stream position (rcp) */
#define RC_S_LEFT       0x3C                       /* its sectors left (rcl; -1: to the file's end) */
#define RC_S_REQ        0x40                       /* the bytes asked as keyed (rcr: 0x01000000 the whole file) */
#define RC_S_KEYED      0x44                       /* the file's directory entry in range (the id check of 1ST's old rcok) */
#define RC_S_SEEK       0x48                       /* this read positions the file (s1st_load_cb's seek branch runs) */

/* (22 Dec 2026, wfw1: the owner's WX1 "A)": "Keep both battles' files in the cache while the alternation lasts"; wfx1's T1,
 * docs/SYNC_BATTLES.md "The read cache during the alternation") the waterfall's keep. X007 (x007.c x007_split_alt, at every
 * round's end or first pass of a battle) writes RC_KEEP: 1 at an alternation switch's cut (the switch's reads to come are the
 * other battle's set: marked, whether read from the disc or served from here), 2 at the first pass of a battle of the
 * alternation (its set is in: nothing more marked; the marked kept), 0 anywhere else (not the alternation, or one battle won:
 * the keep released). A marked entry has +28 = 1; while RC_KEEP is not 0 the ring never writes over it (the write point
 * steps past it, its slot is not reused), so a switch reads both battles' files from here from their second visit on.
 * RC_KEEP_SEEN is the cache's own: 1 while the marks belong to the keep under way (its first read after RC_KEEP left 0
 * clears every mark, so a released keep's marks never come back). Nothing is read in the background */
#define RC_KEEP         0x4C
#define RC_KEEP_SEEN    0x50
#define RC_KEPT(e)      (RC_W(RC_KEEP) && MEM32((e) + 28) == 1)
/* (19:22, wfw1: the lead's note on wfw1_obj2) the keep's code only in a build with the Synchronology (BANK_SYNC: banks_build's
 * flags, which cart_build passes on), as X007's writer of RC_KEEP is: a build without it carries the cache's fixes only */
#if defined(BANK_SYNC) && BANK_SYNC
#define RC_KEEP_ON      1
#else
#define RC_KEEP_ON      0
#endif

#ifdef CART_CODE_BUILD
/* ---- the block's code (cart_code.c includes this; 1ST only the layout above) ---- */
#define rc_gfs_19E84    CALLF(FN1ST(0x06019E84), void, (s32, s32 *, s32 *, s32 *))   /* GFS: a file's sector size, sectors, last bytes */

/* a read's bytes asked as the cache keys it (more than 0xFFFFF: the whole file) */
#define RC_REQ(b)           ((s32)(b) > 0xFFFFF ? 0x01000000u : (u32)(b))
/* a destination the cache serves: work RAM-L or -H, 4-byte aligned */
#define RC_DEST_OK(to)      (!((to) & 3) && ((((u32)(to)) >> 20) == 0x002 || (((u32)(to)) >> 20) == 0x060))

/* n bytes (a multiple of 4 on the cartridge side; the destination's last 1-3 bytes are written singly) between the
 * cartridge and work RAM by long words (the cartridge is read and written whole words only). The callers pass the
 * cartridge and a finished read's RAM as cache-through addresses; a cache hit's work-RAM destination is passed at its
 * CACHED address (rc_job_hit, rcx1) */
static inline __attribute__((always_inline)) void rc_copy_in(u32 d, u32 s, u32 n)
{
    for (; n >= 4; n -= 4, d += 4, s += 4)
        MEM32(d) = MEM32(s);
    if (n) {
        u32 v = MEM32(s);
        for (; n; n--, d++, v <<= 8)
            MEM8(d) = v >> 24;
    }
}

/* the entry (address) of the file's read in the cache, else 0 (1ST's HELPER at 0x06018120 until this date) */
static __attribute__((noinline)) u32 rc_find(u32 id, u32 off, u32 req)
{
    u32 d = RC_DIR + id * 12, k0 = MEM32(d), k1 = MEM32(d + 4), e, i;
    for (i = 0; i < RC_NENT; i++) {
        e = RC_ENT + i * 32;
        if (MEM32(e + 24) && MEM32(e) == k0 && MEM32(e + 4) == k1 && MEM32(e + 8) == off && (req == 0xFFFFFFFF || MEM32(e + 12) == req))
            return e;
    }
    return 0;
}

/* a file's virtual read-ahead (its address in the table), else 0 (see rc_lookup; 1ST's HELPER at 0x06018130 until this date) */
static __attribute__((noinline)) u32 rc_vs(u32 id)
{
    u32 i, v, dw = id + 1 ? MEM32(RC_DIR + id * 12) : 0;
    for (i = 0; i < 16; i++) {
        v = RC_VS + i * 16;
        if (MEM32(v) == id + 1 && (!(id + 1) || MEM32(v + 12) == dw))
            return v;
    }
    return 0;
}

/* the file's virtual read-ahead dropped (id + 1 given, 0: every one) */
static inline __attribute__((always_inline)) void rc_vs_drop(u32 id1)
{
    u32 i, v;
    for (i = 0; i < 16; i++) {
        v = RC_VS + i * 16;
        if (!id1 || MEM32(v) == id1)
            MEM32(v) = 0;
    }
}

/* s1st_load_cb's decisions for a read of file id (its directory entry in range) into `to` (0: a read-ahead), the file's
 * load slot (0: none; its sectors left +4), the byte offset, bytes asked (rcr: as keyed: 0x01000000 the whole file).
 * A read-ahead is followed by the reads that take the file's stream in order, their offsets ignored by the file system
 * while sectors are left; so a stream is keyed by its position (the read-ahead's offset, then the sectors the reads
 * took), not by the offsets given. First time (a real stream): each read is kept under its stream position (rec +8 set
 * to it) while the position is known. Later: a read-ahead of a file whose first read is in the cache gets no file system
 * call; it leaves a "virtual read-ahead" {id, position, sectors left}, and each following read is served from the cache
 * at the position. A read that is not in the cache starts the real read-ahead there (rcm; rcp the position, rcl the
 * sectors left, -1 to the file's end) and goes on as the stream's read. *rce: the entry served; *rcf: kept when it ends */
static inline __attribute__((always_inline)) void rc_lookup(u32 id, u32 to, u32 offset, u32 bytes, u32 rcr, u32 rec, u32 slot,
                                                            u32 *rce, u32 *rcf, u32 *rcm, u32 *rcp, u32 *rcl)
{
    u32 v = rc_vs(id), e, n, pf, ok = !to || RC_DEST_OK(to);
    if (!to) {                                  /* a read-ahead: a real one, or the cache's */
        if (v)
            MEM32(v) = 0;
        if (!(offset & 0x7FF) && (e = rc_find(id, offset, 0xFFFFFFFF)) && (v = rc_vs(0xFFFFFFFF))) {          /* (a free one: id + 1 wraps to 0) */
            *rce = e;
            MEM32(v) = id + 1;
            MEM32(v + 12) = MEM32(RC_DIR + id * 12);
            MEM32(v + 4) = offset;
            MEM32(v + 8) = rcr == 0x01000000 ? 0xFFFFFFFF : (rcr + 0x7FF) >> 11;
            if (slot)
                MEM32(slot + 4) = 0;
        }
        return;
    }
    if (v) {                                    /* the stream is the cache's */
        n = MEM32(v + 4);
        e = ok ? rc_find(id, n, rcr) : 0;
        if (e) {
            *rce = e;
            n = (MEM32(e + 16) + 0x7FF) >> 11;
            MEM32(v + 4) += n << 11;
            if (MEM32(v + 8) != 0xFFFFFFFF) {
                if (MEM32(v + 8) <= n)
                    MEM32(v) = 0;
                else
                    MEM32(v + 8) -= n;
            } else if (MEM32(v + 4) >= MEM32(RC_DIR + id * 12 + 4))
                /* (22 Dec 2026, wfw1: wfw1_drv_wc's fault) a stream to the file's end ends at the file's end (the directory's
                 * second word: its bytes; the position is whole sectors), as the file system's own does (its slot's sectors
                 * left reach 0): until this date it stayed, and the file's next read was taken as the stream's at a position
                 * past the end (X007's read of X012 back after the battle preparation overlay, s1st_load_file(0x1CE): at
                 * 0xC000, X012's tail left as the overlay, its deployment then ran the overlay's code: the address error in
                 * x003_elem_remove at S2's battle 47). Now that read opens the file again (rc_find at its own offset) */
                MEM32(v) = 0;
            return;
        }
        *rcm = 1;
        *rcp = n;
        *rcl = MEM32(v + 8);
        MEM32(rec + 8) = n;
        MEM32(v) = 0;
        if (slot)
            MEM32(slot + 4) = 0;
        *rcf = ok;
        return;
    }
    if (slot && MEM32(slot + 4)) {              /* a real stream under way */
        pf = RC_PF(slot);
        if (rcr == 0x01000000) {
            if (ok && MEM32(pf) == offset && MEM32(pf + 4) == rcr)
                *rcf = 1;
        } else if (MEM32(pf + 8) != 0xFFFFFFFF) {
            MEM32(rec + 8) = MEM32(pf + 8);
            MEM32(pf + 8) = bytes & 0x7FF ? 0xFFFFFFFF : MEM32(pf + 8) + bytes;
            *rcf = ok;
        }
        return;
    }
    if (ok) {
        *rce = rc_find(id, offset, rcr);
        *rcf = !*rce;
    }
}

/* a read's file kept: the record's bytes (just read into its address) copied to the cache's write point. Skipped when it
 * would overwrite an entry that a queued read holds */
static inline __attribute__((always_inline)) void rc_store(u32 rec)
{
    u32 id = MEM32(rec), to = MEM32(rec + 4), len = MEM32(rec + 12), n = (len + 3) & ~3u, wp = RC_W(4), d, i, j, e, slot;
#if RC_KEEP_ON
    u32 req = MEM32(rec + 28) == 2 ? 0x01000000u : len, moved, wraps = 0;
#else
    u32 req = MEM32(rec + 28) == 2 ? 0x01000000u : len;
#endif
    if (!len || len > RC_MAXLEN)
        return;
#if RC_KEEP_ON
    d = RC_DIR + id * 12;                                /* (without the keep: below, after the slot, as before) */
#endif
    /* (22 Dec 2026, 19:08, wfw1: wfw1_p15_wc2's cache, entry 50) a read INTO GFS's directory table is not kept. The key is taken
     * from that table here, when the read has ended, and a bank switch's read of the next bank's table (banks.c bank_load_block:
     * the bank file, by the root's entry put at its id for the read, into BANK_DIR_NOW) has just replaced it: _BANK2.BIN's table
     * (0x1800, 18,324 bytes) was kept under bank 2's entry for that id, S2's X033 (FAD 0x1C81D), and would be served for a read of
     * X033 at that offset and size. The table read's own lookup (the root's entry) never found it */
    if ((to & 0x0FFFFFFF) < (RC_DIR & 0x0FFFFFFF) + (RC_DIRN + 1) * 12 && (to & 0x0FFFFFFF) + len > (RC_DIR & 0x0FFFFFFF))
        return;
#if RC_KEEP_ON
    if (RC_W(RC_KEEP)) {
        /* (wfw1, WX1 A) the waterfall's keep (RC_KEEP above): a kept copy of this read is not made again; the write point steps
         * past every kept entry it would write over (to the start when the rest does not fit: none when it has gone round
         * twice); the entry slot is the next one not kept */
        for (i = 0; i < RC_NENT; i++) {
            e = RC_ENT + i * 32;
            if (RC_KEPT(e) && MEM32(e + 24) && MEM32(e) == MEM32(d) && MEM32(e + 4) == MEM32(d + 4)
                && MEM32(e + 8) == MEM32(rec + 8) && MEM32(e + 12) == req)
                return;
        }
        do {
            if (wp + n > RC_END) {
                wp = RC_DATA;
                if (++wraps > 1)
                    return;
            }
            moved = 0;
            for (i = 0; i < RC_NENT; i++) {
                e = RC_ENT + i * 32;
                if (RC_KEPT(e) && MEM32(e + 24) && MEM32(e + 20) < wp + n && MEM32(e + 20) + ((MEM32(e + 16) + 3) & ~3u) > wp) {
                    wp = MEM32(e + 20) + ((MEM32(e + 16) + 3) & ~3u);
                    moved = 1;
                }
            }
        } while (moved);
        for (i = 0; i < RC_NENT && RC_KEPT(RC_ENT + (RC_W(8) % RC_NENT) * 32); i++)
            RC_W(8) = RC_W(8) + 1;
        if (i == RC_NENT)
            return;
    }
#endif
    if (wp + n > RC_END)
        wp = RC_DATA;
    slot = RC_ENT + (RC_W(8) % RC_NENT) * 32;
#if !RC_KEEP_ON
    d = RC_DIR + id * 12;                                /* (with the keep: above, before it) */
#endif
#define RC_VICTIM(e)    (MEM32((e) + 24) && ((e) == slot || !(MEM32((e) + 20) >= wp + n || MEM32((e) + 20) + ((MEM32((e) + 16) + 3) & ~3u) <= wp)                          || (MEM32(e) == MEM32(d) && MEM32((e) + 4) == MEM32(d + 4) && MEM32((e) + 8) == MEM32(rec + 8) && MEM32((e) + 12) == req)))
    for (i = 0; i < RC_NENT; i++) {
        e = RC_ENT + i * 32;
        if (RC_VICTIM(e))
            for (j = 0; j < 16; j++)
                if (MEM32(RC_REC(j) + 24) && MEM32(RC_REC(j) + 28) == e)
                    return;
    }
    for (i = 0; i < RC_NENT; i++) {
        e = RC_ENT + i * 32;
        if (RC_VICTIM(e))
            MEM32(e + 24) = 0;
    }
#undef RC_VICTIM
    RC_W(8) = RC_W(8) + 1;
    rc_copy_in(wp, (to & 0x0FFFFFFF) | 0x20000000, n);
    MEM32(slot) = MEM32(d);
    MEM32(slot + 4) = MEM32(d + 4);
    MEM32(slot + 8) = MEM32(rec + 8);
    MEM32(slot + 12) = req;
    MEM32(slot + 16) = len;
    MEM32(slot + 20) = wp;
    MEM32(slot + 24) = 1;
#if RC_KEEP_ON
    MEM32(slot + 28) = RC_W(RC_KEEP) == 1;              /* (wfw1, WX1 A) read in an alternation switch: kept */
#endif
    RC_W(4) = wp + n;
    RC_W(36) = RC_W(36) + 1;
    RC_W(44) = RC_W(44) + len;
}

/* ---- the table's entries (cart_map.h CART_FUNCS 16-26), in the order 1ST's hooks call them ---- */

/* entry 16: the cache started (1ST's s1st_main, RC_START, after the block's load, before the boot's first read): once a boot, as 1ST's
 * s1st_cd_init did it until this date (the header, the entries and the virtual read-aheads emptied), and the load slots' pending
 * read-aheads marked "position unknown": a stream that the file system started before this (uncached: the block's own read) has no key
 * here, so its reads are not kept. The magic last: 1ST's hooks run from then on. A second call keeps the cache */
CART_FN void rc_start(void)
{
    u32 i;
    if (RC_W(0) == RC_MAGIC)
        return;
    for (i = 0; i < 0x1300; i += 4)
        RC_W(i) = 0;
    for (i = 0; i < 8 * 12; i += 12)
        RC_W(0x60 + i + 8) = 0xFFFFFFFF;
    RC_W(4) = RC_DATA;
    RC_W(0) = RC_MAGIC;
}

/* entry 17 (s1st_load_job, RC_JOB_ACTIVE): the cached read under way, if it is the record being served and still reading (its address),
 * else 0 (and none is) */
CART_FN u32 rc_job_active(void)
{
    if (RC_W(12)) {
        if (RC_W(12) == RC_REC(RC_INDEX) && MEM32(RC_W(12) + 24) == 1)
            return RC_W(12);
        RC_W(12) = 0;
    }
    return 0;
}

/* entry 18 (s1st_load_job, RC_GFS_STATE: in place of GFS's read state while a cached read is under way): the cartridge's copy, RC_CHUNK
 * bytes a frame; *stat 1 and *bytes 0 while bytes are left. At the end *stat 0, *bytes the read's length, the read ended (none under way,
 * the hit counted: what RC_JOB_DONE did next in 1ST until this date; nothing between them read it) and 1 */
CART_FN u32 rc_job_copy(s32 *stat, s32 *bytes)
{
    u32 n = RC_W(24) > RC_CHUNK ? RC_CHUNK : RC_W(24);
    rc_copy_in(RC_W(20), RC_W(16), n);
    RC_W(16) += n;
    RC_W(20) += n;
    RC_W(24) -= n;
    if (RC_W(24)) {
        *stat = 1;
        *bytes = 0;
        return 0;
    }
    *stat = 0;
    *bytes = RC_W(28);
    RC_W(12) = 0;
    RC_W(32) += 1;
    RC_W(40) += RC_W(28);
    return 1;
}

/* entry 19 (s1st_load_job, RC_JOB_DONE: a read the file system served has ended): a first read kept (rc_store) before its callback may
 * change it, when s1st_load_cb marked it (+28: 1, or 2 for a whole file) and all its bytes came */
CART_FN void rc_job_store(u32 rec, s32 bytes)
{
    if ((MEM32(rec + 28) == 1 || MEM32(rec + 28) == 2) && bytes >= (s32)MEM32(rec + 12))
        rc_store(rec);
}

/* THE COPY'S DESTINATION IS WRITTEN AT ITS CACHED ADDRESS (rcx1, 7 Dec 2026), not through the cache-through mirror (0x20000000 +) that the
 * cartridge side and rc_store's reads use. The SH-2's 4 KB cache is write-through and does not allocate on a write miss: a store at the
 * cached address updates a line the CPU holds and goes on to memory, so the CPU sees what was copied, as it does after GFS's own CPU
 * copy. A store through the mirror leaves any line the CPU still holds for the destination stale: X014's model header (file 880
 * at 0x060A0000, whose first 16-byte line the CPU held from an earlier read of that buffer) was parsed as 0x14, 3, 0x2400 instead of
 * 0x800, 0x30C, 0x800, the first part was asked 0x2400 bytes and the stream fell out of step ("CD READ ERROR" 300 frames later).
 * (rc_copy_in runs from the block, in the cartridge's cached mirror; the stores are the same) */
/* entry 20 (s1st_load_job, RC_JOB_HIT: the next record about to start): a file in the cache (s1st_load_cb put its entry at +28) is copied
 * from the cartridge, no disc read; 1, else 0 */
CART_FN u32 rc_job_hit(u32 rec)
{
    u32 e = MEM32(rec + 28);
    if (e < RC_ENT)
        return 0;
    RC_W(12) = rec;
    RC_W(16) = MEM32(e + 20);
    RC_W(20) = MEM32(rec + 4) & 0x0FFFFFFF;
    RC_W(24) = MEM32(e + 16);
    RC_W(28) = MEM32(e + 16);
    return 1;
}

/* entry 21 (s1st_load_cb, RC_CB_LOOKUP: the record just set, slot the file's load slot or 0): the cache's decisions (rc_lookup) for the
 * read, when the file's directory entry is in range; the entry served (its length into the record and, for a read with an address, the
 * entry at +28 for the job), else 0. A virtual read-ahead's miss moves the read to the stream position (+8: the file system's seek takes
 * it from there; 1ST's `offset` was set to it until this date, and rc_cb_end reads +8). The other figures go to the header for the next
 * hooks (RC_S_) */
CART_FN u32 rc_cb_lookup(u32 rec, u32 slot)
{
    u32 id = MEM32(rec), to = MEM32(rec + 4), bytes = MEM32(rec + 12), rce = 0, rcf = 0, rcm = 0, rcp = 0, rcl = 0, rcr = RC_REQ(bytes);
#if RC_KEEP_ON
    u32 keyed = id < RC_DIRN, i;
    if (!RC_W(RC_KEEP))                           /* (wfw1, WX1 A) the waterfall's keep (RC_KEEP): released, or a new one's marks */
        RC_W(RC_KEEP_SEEN) = 0;
    else if (!RC_W(RC_KEEP_SEEN)) {
        for (i = 0; i < RC_NENT; i++)
            MEM32(RC_ENT + i * 32 + 28) = 0;
        RC_W(RC_KEEP_SEEN) = 1;
    }
#else
    u32 keyed = id < RC_DIRN;
#endif
    if (keyed)
        rc_lookup(id, to, MEM32(rec + 8), bytes, rcr, rec, slot, &rce, &rcf, &rcm, &rcp, &rcl);
#if RC_KEEP_ON
    if (rce && RC_W(RC_KEEP) == 1)               /* (wfw1) served in an alternation switch: kept from now on */
        MEM32(rce + 28) = 1;
#endif
    if (rce) {                                    /* in the cache: no slot, no file system */
        MEM32(rec + 12) = MEM32(rce + 16);
        if (to)
            MEM32(rec + 28) = rce;
    }
    RC_W(RC_S_KEEP) = rcf;
    RC_W(RC_S_AHEAD) = rcm;
    RC_W(RC_S_POS) = rcp;
    RC_W(RC_S_LEFT) = rcl;
    RC_W(RC_S_REQ) = rcr;
    RC_W(RC_S_KEYED) = keyed;
    return rce;
}

/* entry 22 (s1st_load_cb, RC_CB_NSCT: a read the file system serves, its slot and GFS handle h; nsct the sectors 1ST set): the sectors
 * the file is set reading for: when the cache's read-ahead starts at this read, the sectors it had left (-1: to the file's end, from
 * GFS), else nsct. Notes whether the read positions the file (the seek branch that follows: no address, or the slot not reading) */
CART_FN s32 rc_cb_nsct(u32 rec, u32 slot, s32 h, s32 nsct)
{
    s32 ssize, n, last;
    RC_W(RC_S_SEEK) = !MEM32(rec + 4) || !MEM32(slot + 4);
    if (!RC_W(RC_S_AHEAD))
        return nsct;
    if (RC_W(RC_S_LEFT) == 0xFFFFFFFF) {
        rc_gfs_19E84(h, &ssize, &n, &last);
        return n - (RC_W(RC_S_POS) >> 11);
    }
    return RC_W(RC_S_LEFT);
}

/* entry 23 (s1st_load_cb, RC_CB_KEEP, after the file system's part; RC_CB_SEEKED's work too, which ran inside the seek branch until this
 * date: nothing between reads what it writes): when the read positioned the file and its directory entry is in range, the slot's read-ahead
 * key and stream position; the read marked to be kept when it ends (+28: 2 a whole file, else 1) */
CART_FN void rc_cb_end(u32 rec, u32 slot)
{
    u32 pf = RC_PF(slot), offset = MEM32(rec + 8), rcr = RC_W(RC_S_REQ);
    if (RC_W(RC_S_SEEK) && RC_W(RC_S_KEYED)) {    /* this read positions the file: the read-ahead's key and stream position */
        MEM32(pf) = offset;
        MEM32(pf + 4) = rcr;
        MEM32(pf + 8) = RC_W(RC_S_AHEAD) ? ((MEM32(rec + 12) & 0x7FF) || rcr == 0x01000000 ? 0xFFFFFFFF : offset + MEM32(rec + 12))
                                         : (!MEM32(rec + 4) && !(offset & 0x7FF) ? offset : 0xFFFFFFFF);
    }
    if (RC_W(RC_S_KEEP))                          /* a read into RAM that the file system serves: kept when it ends */
        MEM32(rec + 28) = rcr == 0x01000000 ? 2 : 1;
}

/* entry 24 (s1st_load_flush, RC_FLUSH): the loader emptied: no cached read under way, every virtual read-ahead dropped */
CART_FN void rc_flush(void)
{
    RC_W(12) = 0;
    rc_vs_drop(0);
}

/* entry 25 (s1st_load_drop, RC_DROP): one file's reads dropped: its cached read, if under way, and its virtual read-ahead */
CART_FN void rc_drop(s32 id)
{
    if (RC_W(12) && MEM32(RC_W(12)) == (u32)id)
        RC_W(12) = 0;
    rc_vs_drop((u32)id + 1);
}

/* entry 26 (s1st_load_cb, RC_VDROP: SCENE_REREAD_SKIP did not start a read-ahead): the file's virtual read-ahead dropped */
CART_FN void rc_vdrop(s32 id)
{
    rc_vs_drop((u32)id + 1);
}
#endif /* CART_CODE_BUILD */

#endif
