/* 1ST (S3 V1.001): the file-system library, part 1 (0x06019828-0x0601B2CF): start-up, the directory table, file
 * handles (open, close, seek, tell, size), the read start / wait / stop calls, the read server's step and its list of
 * handles being served, the error setter and the PVD / root directory reader. */
#include "sf3.h"
#include "1st_cdfs.h"

/* ---- the work area (FS_WORK points at it) and the file handles ----
 * work area:  +0x00 most handles; +0x04 access methods, 16 bytes each (+0 start, +4 abort, +8 move, +0xC tell);
 *             +0x34 list of the handles being served (24 words), +0x94 its count; +0x98 the directory table
 *             {kind (0 plain, 1 with names), entries, entry pointer, count}; +0xA8 the handle owning the server;
 *             +0xAC/+0xB0 its state; +0xB4 the handle using the transfer; +0xB8 error function, +0xBC its argument,
 *             +0xC0 the last error; +0xC4 flags (bit 0: set up); +0x438/+0x44C two 20-byte records;
 *             +0x460 a 2,048-byte sector buffer; +0xC60 the handles, 0xA8 bytes each.
 * handle:     +0x00 in use; +0x04 access state (0 idle, 1 reading, 2 reading ahead); +0x08 pending flag / error;
 *             +0x0C the directory entry copy (+0 sector, +4 size, +8 unit, +9 gap, +0xA number, +0xB attributes,
 *             +0x1C bytes per sector, +0x20 sectors, +0x28 access method); +0x58 mode; +0x5C server state;
 *             +0x68 transfer size; +0x6C the transfer part (+0x74, +0x78, +0xA0 state). */
#define fs1_w()          ((u8 *)*(u32 *)0x06029D90)
#define fs1_f(p, off)    (*(s32 *)((u8 *)(p) + (off)))          /* a word of the work area or a handle */
#define fs1_g(a)         (*(s32 *)(a))                           /* a global word */
#define FS1_LIST         ((s32 *)(fs1_w() + 0x34))
#define FS1_COUNT        fs1_f(fs1_w(), 0x94)

/* other parts of the library, by address */
#define fs1_cd_start     CALLF(FN(0x0601BEE0), s32, (s32))
#define fs1_cwd_read     CALLF(FN(0x0601C8EC), s32, (s32))
#define fs1_dir_fill     CALLF(FN(0x0601C7A8), s32, (u8 *, s32, s32))
#define fs1_name_find    CALLF(FN(0x0601C81C), s32, (s32, s32, s32))
#define fs1_ent_plain    CALLF(FN(0x0601C87C), u8 *, (s32, s32))     /* (number, entries) */
#define fs1_ent_named    CALLF(FN(0x0601C890), u8 *, (s32, s32))
#define fs1_attr_plain   CALLF(FN(0x0601C8A4), s32, (s32, s32))
#define fs1_attr_named   CALLF(0x0601C8BC, s32, (s32, s32))
#define fs1_cd_fs_ready  CALLF(FN(0x0601C8D4), s32, (void))
#define fs1_c370         CALLF(FN(0x0601C370), s32, (u8 *))
#define fs1_c3ec         CALLF(FN(0x0601C3EC), s32, (u8 *, s32))
#define fs1_c10c         CALLF(FN(0x0601C10C), void, (u8 *, s32, s32, u32 *, u32 *, s32, s32, u32 *))
#define fs1_c0c0         CALLF(FN(0x0601C0C0), void, (u8 *, s32))
#define fs1_bf80         CALLF(FN(0x0601BF80), s32, (u8 *, u32, s32))
#define fs1_d11c         CALLF(FN(0x0601D11C), void, (u8 *))
#define fs1_d164         CALLF(FN(0x0601D164), s32, (u8 *, s32))
#define fs1_d184         CALLF(FN(0x0601D184), void, (u8 *, s32))
#define fs1_d1d0         CALLF(FN(0x0601D1D0), s32, (u8 *, s32))
#define fs1_d1dc         CALLF(FN(0x0601D1DC), void, (u8 *))
#define fs1_d1f4         CALLF(FN(0x0601D1F4), void, (u8 *, s32))
#define fs1_d2a8         CALLF(FN(0x0601D2A8), s32, (u8 *, u32 *))
#define fs1_d32c         CALLF(FN(0x0601D32C), s32, (u8 *, u32 *))
#define fs1_d3ac         CALLF(FN(0x0601D3AC), void, (u8 *, u32 *))
#define fs1_d9f0         CALLF(FN(0x0601D9F0), s32, (u8 *))
#define fs1_da6c         CALLF(FN(0x0601DA6C), void, (u8 *, s32, s32, s32))
#define fs1_da80         CALLF(FN(0x0601DA80), void, (u8 *, u32, u8 *))
#define fs1_dae8         CALLF(FN(0x0601DAE8), s32, (u8 *))
#define fs1_dca4         CALLF(FN(0x0601DCA4), void, (u8 *))
#define fs1_e034         CALLF(FN(0x0601E034), void, (u8 *, u8 *))
#define fs1_e168         CALLF(FN(0x0601E168), void, (s32))
#define fs1_cd_fad       CALLF(FN(0x0601E4C8), s32, (void))
#define fs1_udiv         CALLF(0x06021024, s32, (s32, s32))     /* unsigned divide (the compiler's helper) */
#define fs1_sdiv         CALLF(0x06020E14, s32, (s32, s32))     /* signed divide */
#define fs1_memcmp       CALLF(0x060210B0, s32, (u32, u32, s32))

ORIG(0x0601AB30) void fs_release(u8 *, s32);
ORIG(0x0601ABAC) s32 fs_error_store(s32);
ORIG(0x0601B1C4) void fs_handle_free(u8 *);
ORIG(0x06019914) s32 fs_dir_change(s32, s32);
ORIG(0x060199BC) s32 fs_dirtab_set(const u32 *);
ORIG(0x06019BE8) u8 *fs_open_id(s32);
ORIG(0x06019C98) s32 fs_close(u8 *);
ORIG(0x06019CD0) s32 fs_seek(u8 *, s32, s32);
ORIG(0x06019D84) s32 fs_tell(u8 *);
ORIG(0x06019E84) s32 fs_file_sector_size(u8 *, u32 *, u32 *, u32 *);
ORIG(0x06019EE4) s32 fs_file_size(u8 *, s32, s32, u32 *, u32 *);
ORIG(0x0601A048) s32 fs_read_wait(u8 *, s32, s32, s32);
ORIG(0x0601A0E0) s32 fs_wait_done(u8 *);
ORIG(0x0601A188) s32 fs_read_start(u8 *, s32, s32, s32);
ORIG(0x0601A3B0) s32 fs_status(u8 *, u32 *, u32 *);
ORIG(0x0601A42C) s32 fs_poll_cd(u8 *);
ORIG(0x0601A45C) s32 fs_serve_one(u8 *);
ORIG(0x0601A660) s32 fs_set_xfer_size(u8 *, s32);
ORIG(0x0601A8C8) s32 fs_dir_load(const u32 *);
ORIG(0x0601A994) s32 fs_nop0(void);
ORIG(0x0601A9A0) void fs_methods_init(void);
ORIG(0x0601A9D4) void fs_work_init(s32);
ORIG(0x0601AA78) s32 fs_dirtab_count(const u32 *);
ORIG(0x0601AADC) u8 *fs_handle_alloc(void);
ORIG(0x0601AB24) void fs_zero_word(u32 *);
ORIG(0x0601AC30) s32 fs_list_find(u8 *);
ORIG(0x0601AC70) void fs_list_add(u8 *);
ORIG(0x0601ACAC) void fs_list_remove(u8 *);
ORIG(0x0601AD08) u8 *fs_handle_init(u8 *, u8 *, s32);
ORIG(0x0601AD64) s32 fs_pvd_read(u8 *);
ORIG(0x0601AE2C) s32 fs_root_info(u8 *);
ORIG(0x0601AFAC) s32 fs_server_step(u8 *);
ORIG(0x0601B04C) s32 fs_server_try(u8 *);
ORIG(0x0601B150) void fs_xfer_begin(u8 *, s32);
ORIG(0x0601B184) void fs_ent_info(u8 *, s32, s32, u32 *, u32 *, u32 *, s32, u32 *);
ORIG(0x0601B200) s32 fs_get_mode(u8 *);
ORIG(0x0601B20C) s32 fs_busy_test(u8 *);
ORIG(0x0601B260) s32 fs_event(u8 *, s32);
ORIG(0x0601A87C) void fs_error_fn_get(u32 *);
ORIG(0x0601AF20) s32 fs_dir_read(u32);

/* set up the file system: maximum handles 1-24 (else -5), the work area on a 4-byte boundary (else -21), the optional
 * directory table descriptor {kind 0/1, entries > 1, pointer} (else -4); an interrupt mask call, then the work area,
 * the start of the CD side and the directory table; returns the load's result or a recorded error */
ORIG(0x06019828) s32 fs_init(s32 max_open, u32 work, const u32 *dir)
{
    s32 r;
    fs1_g(0x06029D94) = 0;
    if ((u32)(max_open - 1) > 23)
        return -5;
    if (work & 3)
        return -21;
    if (dir) {
        if (dir[0] > 1)
            return -4;
        if ((s32)dir[1] <= 1)
            return -4;
        if (dir[2] == 0)
            return -4;
    }
    CALLF(MEM32(0x06000344), void, (s32, s32))(-0x801, 0);
    *(u32 *)0x06029D90 = work;
    fs_work_init(max_open);
    r = fs1_cd_start(dir == 0);
    if (r)
        return fs_error_set(r);
    if (!(fs1_f(fs1_w(), 0xC4) & 1))
        return fs_error_set(-2);
    r = fs_dir_load(dir);
    if (r < 0)
        return fs_error_set(r);
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? r : e;
    }
}

/* select the directory of file number id (sub 0: the CD side's current directory is read, -7 if a table is already
 * registered; else the file is opened, its directory table filled in and the file closed again); returns the count,
 * a recorded error or the last error */
ORIG(0x06019914) s32 fs_dir_change(s32 id, s32 sub)
{
    u8 *h;
    s32 r;
    u32 size;
    if (sub == 0) {
        if (fs1_f(fs1_w(), 0x98 + 8))
            return fs_error_set(-7);
        r = fs1_cwd_read(id);
        if (r >= 0)
            return r;
        return fs_error_set(r);
    }
    h = fs_open_id(id);
    if (!h)
        return fs1_f(fs1_w(), 0xC0);
    fs_file_sector_size(h, 0, &size, 0);
    r = fs1_dir_fill(h, sub, size);
    fs_close(h);
    return r;
}

/* register the directory table descriptor {kind, entries, pointer} (0: unregister, -7 if one is registered already);
 * the table's count is worked out from its end entry; returns the error setter's value */
ORIG(0x060199BC) s32 fs_dirtab_set(const u32 *desc)
{
    u32 *t = (u32 *)(fs1_w() + 0x98);
    if (desc == 0) {
        if (t[2])
            return fs_error_set(-7);
        t[2] = 0;
        t[3] = 0;
        t[1] = 0;
    } else {
        t[0] = desc[0];
        t[1] = desc[1];
        t[2] = desc[2];
        t[3] = fs_dirtab_count(desc);
    }
    return fs_error_set(0);
}

ENTRY(0x06019A20)
/* a name to its file number in the registered table of names (-8 without one, -9 not found) */
ORIG(0x06019A20) s32 fs_name_to_id(s32 name)
{
    u8 *w = fs1_w();
    s32 r;
    if (!fs1_f(w, 0x98 + 8) || fs1_f(w, 0x98) != 1)
        return fs_error_set(-8);
    r = fs1_name_find(fs1_f(w, 0x98 + 8), name, fs1_f(w, 0x98 + 4));
    if (r < 0)
        return fs_error_set(-9);
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? r : e;
    }
}

ENTRY(0x06019A8C)
/* a file number to its name in the table of names: the 12-byte name inside the entry, or 0 (-8 without a table of
 * names, -9 for a number out of range) */
ORIG(0x06019A8C) u8 *fs_id_to_name(s32 id)
{
    u8 *w = fs1_w();
    u8 *e;
    if (!fs1_f(w, 0x98 + 8) || fs1_f(w, 0x98) != 1) {
        fs_error_set(-8);
        return 0;
    }
    if (id < 0 || fs1_f(w, 0x98 + 12) <= id) {
        fs_error_set(-9);
        return 0;
    }
    e = fs1_ent_named(id, fs1_f(w, 0x98 + 8));
    if (fs_error_set(0) < 0)
        return 0;
    return e + 12;
}

/* copy the table's entry for file number id (sector, size, the 4 attribute bytes) to out; -10 for a bad number */
ORIG(0x06019B00) s32 fs_dir_info(s32 id, u32 *out)
{
    u8 *w = fs1_w();
    u32 *e;
    if (!fs1_f(w, 0x98 + 8) || id < 0 || id >= fs1_f(w, 0x98 + 12))
        return fs_error_set(-10);
    e = (u32 *)(fs1_f(w, 0x98) == 1 ? fs1_ent_named(id, fs1_f(w, 0x98 + 8)) : fs1_ent_plain(id, fs1_f(w, 0x98 + 8)));
    out[0] = e[0];
    out[1] = e[1];
    out[2] = e[2];
    return fs_error_set(0);
}

ENTRY(0x06019B74)
/* close every handle in use (a handle in transfer state 4 first gets the do-nothing function as its callback) */
ORIG(0x06019B74) void fs_close_all(void)
{
    u8 *h = fs1_w() + 0xC60;
    s32 i;
    for (i = 0; i < fs1_f(fs1_w(), 0); i++) {
        if (fs1_f(h, 0) == 1) {
            if (fs1_f(h, 0x6C + 0x38) == 4)
                fs1_da80(h, FN(0x0601A994), h);
            fs_close(h);
        }
        h += 0xA8;
    }
}

/* open file number id of the registered table: a free handle taken, filled from the entry; the handle or 0
 * (-10 for a bad number when a table is registered, -19 no free handle) */
ORIG(0x06019BE8) u8 *fs_open_id(s32 id)
{
    u8 *w = fs1_w();
    u8 *h;
    u8 *ent = 0;
    if (fs1_f(w, 0x98 + 8) && (id < 0 || id >= fs1_f(w, 0x98 + 12))) {
        fs_error_set(-10);
        return 0;
    }
    h = fs_handle_alloc();
    if (!h) {
        fs_error_set(-19);
        return 0;
    }
    if (fs1_f(w, 0x98 + 8))
        ent = fs1_f(w, 0x98) ? fs1_ent_named(id, fs1_f(w, 0x98 + 8)) : fs1_ent_plain(id, fs1_f(w, 0x98 + 8));
    h = fs_handle_init(h, ent, id);
    if (h) {
        if (fs_error_set(0) >= 0)
            return h;
        return 0;
    }
    fs_error_set(-10);
    return h;
}

/* close a handle: released (aborting a transfer in progress), then freed; returns the error setter's value */
ORIG(0x06019C98) s32 fs_close(u8 *h)
{
    if (h) {
        fs_release(h, 1);
        fs_handle_free(h);
    }
    return fs_error_set(0);
}

/* move a handle's position: origin 0 start, 1 current, 2 end (else -13); -12 outside the file; -11 no handle;
 * the access method moves it and its result comes back */
ORIG(0x06019CD0) s32 fs_seek(u8 *h, s32 off, s32 origin)
{
    u8 *m;
    u32 size;
    s32 r;
    if (!h)
        return fs_error_set(-11);
    m = fs1_w() + fs1_f(h, 0x28) * 16 + 4;
    fs_file_sector_size(h, 0, &size, 0);
    if (origin == 1)
        off += CALLF(fs1_f(m, 12), s32, (u8 *))(h + 12);
    else if (origin == 2)
        off += size;
    else if (origin != 0)
        return fs_error_set(-13);
    if (off < 0 || off > (s32)size)
        return fs_error_set(-12);
    r = CALLF(fs1_f(m, 8), s32, (u8 *, s32))(h + 12, off);
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? r : e;
    }
}

/* a handle's position, from its access method (-11 no handle) */
ORIG(0x06019D84) s32 fs_tell(u8 *h)
{
    s32 r;
    if (!h)
        return fs_error_set(-11);
    r = CALLF(fs1_f(fs1_w(), fs1_f(h, 0x28) * 16 + 4 + 12), s32, (u8 *))(h + 12);
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? r : e;
    }
}

ENTRY(0x06019DD4)
/* end of file: 1 when the position has reached the sector count the geometry call gives (-11 no handle) */
ORIG(0x06019DD4) s32 fs_eof(u8 *h)
{
    s32 pos, n;
    if (!h)
        return fs_error_set(-11);
    pos = fs_tell(h);
    fs_file_sector_size(h, 0, (u32 *)&n, 0);
    fs_error_set(0);
    return pos >= n;
}

/* bytes to sectors for a handle: (bytes + sector size - 1) / sector size, 0 without a sector size */
ORIG(0x06019E28) s32 fs_bytes_to_sectors(u8 *h, s32 bytes)
{
    s32 n;
    s32 r;
    if (!h)
        return fs_error_set(-11);
    fs_file_sector_size(h, (u32 *)&n, 0, 0);
    if (n == 0)
        return 0;
    r = fs_error_set(0);
    if (r < 0)
        return r;
    return fs1_udiv(bytes + n - 1, n);
}

/* a handle's sector size and more, through the entry call: p gets the sector size (0 when the entry has both form-1
 * and form-2 sectors), a and b are passed on; returns the error setter's value */
ORIG(0x06019E84) s32 fs_file_sector_size(u8 *h, u32 *p, u32 *a, u32 *b)
{
    u32 flags;
    if (h) {
        fs_ent_info(h + 12, 0, 0, p, a, b, 0, &flags);
        if (p && (flags & 0x18) == 0x18)
            *p = 0;
    } else {
        fs_error_set(-11);
    }
    return fs_error_set(0);
}

/* a handle's size in bytes into *size ((sectors - 1) * 2048 + the last sector's bytes) and its flags into *flags
 * (bits 1 and 2 cleared); a1 and a2 are passed on */
ORIG(0x06019EE4) s32 fs_file_size(u8 *h, s32 a1, s32 a2, u32 *size, u32 *flags)
{
    u32 l[2];
    if (h) {
        fs_ent_info(h + 12, a1, 0, 0, &l[0], &l[1], a2, flags);
        if (flags)
            *flags &= ~6;
        if (size)
            *size = ((s32)(l[0] - 1) << 11) + l[1];
    } else {
        fs_error_set(-11);
    }
    return fs_error_set(0);
}

ENTRY(0x06019F58)
/* a count from the transfer part (-11 no handle) */
ORIG(0x06019F58) s32 fs_xfer_query(u8 *h)
{
    if (h)
        return fs1_dae8(h);
    return fs_error_set(-11);
}

/* load a range of a file by number: open it, seek to sector start, work out the sectors (len -1: to the end), read
 * and wait, close; returns the bytes read or an error (-15 the seek failed) */
ORIG(0x06019F80) s32 fs_load_range(s32 id, s32 start, u8 *dest, s32 len)
{
    u8 *h;
    s32 sec, div, rem, n, r;
    h = fs_open_id(id);
    if (!h)
        return fs1_f(fs1_w(), 0xC0);
    if (fs_seek(h, start, 0) < 0)
        return fs_error_set(-15);
    sec = fs1_f(h, 0x1C);
    div = sec;
    if (!sec) {
        sec = 0x914;
        div = 0x800;
    }
    rem = fs1_f(h, 0x20) - start;
    if (len == -1)
        len = rem * sec;
    n = fs1_sdiv(sec + len - 1, div);
    if (rem > n)
        rem = n;
    r = fs_read_wait(h, rem, (s32)dest, len);
    fs_close(h);
    if (r < 0)
        return r;
    fs_error_set(0);
    return r;
}

/* start a read and wait for it: the transfer size is lifted to the maximum meanwhile and put back; returns the
 * start's result if it refused, an error, or the byte count */
ORIG(0x0601A048) s32 fs_read_wait(u8 *h, s32 a, s32 b, s32 c)
{
    s32 loc[2];
    s32 r, old, e;
    if (!h)
        return fs_error_set(-11);
    r = fs_read_start(h, a, b, c);
    if (r == 0) {
        old = fs_set_xfer_size(h, 0x7FFFFFFF);
        r = fs_wait_done(h);
        e = 0;
        if (r < 0) {
            loc[1] = fs_error_set(r);
        } else {
            fs_status(h, (u32 *)&loc[0], (u32 *)&loc[1]);
            e = fs_error_set(0);
        }
        r = e;
        if (e >= 0) {
            if (old >= 0)
                fs_set_xfer_size(h, old);
            r = loc[1];
        }
    }
    return r;
}

/* serve a handle until its read is done: 0 done, an error, or -22 after 300,000 turns when the transfer part is
 * idle (the turns count only without the flag 0x40) */
ORIG(0x0601A0E0) s32 fs_wait_done(u8 *h)
{
    u32 flags;
    s32 t, n;
    fs_file_size(h, 0, 0, 0, &flags);
    n = (flags & 0x40) ? -1 : 0;
    for (;;) {
        t = fs_serve_one(h);
        if (t <= 0)
            return t;
        if (fs1_f(h, 0xA0) == 6) {
            if (fs1_f(h, 0x28))
                return t;
            if (fs1_g(0x06029D98) < fs1_f(h, 0x54))
                return t;
            if (fs1_g(0x06029D9C) != 2)
                return t;
        }
        if (fs1_f(h, 0x74) == 0 && n >= 0) {
            n++;
            if (n > 0x493E0)
                return -22;
        }
    }
}

/* start a read of up to count sectors from the position (cut at the file's end, -17 if negative): the access state
 * 1, the pending flag, and the handle onto the server's list; -16 when nothing could be started */
ORIG(0x0601A188) s32 fs_read_start(u8 *h, s32 count, s32 a, s32 b)
{
    u8 *ent, *t;
    s32 n, started;
    u32 flags;
    if (!h)
        return fs_error_set(-11);
    ent = h + 12;
    t = h + 108;
    started = 0;
    n = fs1_f(ent, 20) - fs_tell(h);
    if (n > count)
        n = count;
    if (n < 0)
        return fs_error_set(-17);
    if (fs1_f(h, 4) == 0) {
        fs_xfer_begin(ent, n);
        started = 1;
    }
    fs1_f(h, 4) = 1;
    fs_file_size(h, 0, 0, 0, &flags);
    if (flags & 0x40) {
        fs1_d184(t, 0);
        fs1_da6c(t, 0, 0, 1);
    } else if (fs1_f(t, 52) == 0 || fs1_f(t, 52) == 6) {
        fs1_d184(t, n);
        fs1_da6c(t, a, b, 1);
        fs1_d1dc(t);
        started = 1;
    }
    if (!started)
        return fs_error_set(-16);
    fs_list_add(h);
    fs1_f(h, 8) = 1;
    return fs_error_set(0);
}

/* start a read-ahead into the CD buffer only (cut at the file's end): access state 2, pending flag set, onto the
 * server's list; -16 when the handle is not idle */
ORIG(0x0601A294) s32 fs_prefetch_start(u8 *h, s32 count)
{
    u8 *ent;
    s32 n;
    if (!h)
        return fs_error_set(-11);
    ent = h + 12;
    if (fs1_f(h, 4))
        return fs_error_set(-16);
    n = fs1_f(ent, 20) - fs_tell(h);
    if (n > count)
        n = count;
    fs_xfer_begin(ent, n);
    fs1_f(h, 4) = 2;
    fs1_f(h, 8) = 1;
    fs_list_add(h);
    return fs_error_set(0);
}

ENTRY(0x0601A308)
/* 1 when the handle has nothing pending (no handle: 1 too, -11 recorded) */
ORIG(0x0601A308) s32 fs_is_idle(u8 *h)
{
    if (!h) {
        fs_error_set(-11);
        return 1;
    }
    if (fs_error_set(0) < 0)
        return 1;
    return fs1_f(h, 8) == 0;
}

/* stop a handle: state and pending flag cleared, off the list, released (with 1 when its mode is non-zero); returns
 * the position */
ORIG(0x0601A344) s32 fs_stop(u8 *h)
{
    s32 r;
    if (!h)
        return fs_error_set(-11);
    fs1_f(h, 4) = 0;
    fs1_f(h, 8) = 0;
    fs_list_remove(h);
    fs_release(h, fs_get_mode(h) != 0);
    r = fs_tell(h);
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? r : e;
    }
}

/* the access state into *state and the amount done into *done (an access in state 2: the transfer part's count;
 * else the one it keeps; 0 when the flag 0x40 is set) */
ORIG(0x0601A3B0) s32 fs_status(u8 *h, u32 *state, u32 *done)
{
    u32 flags;
    if (!h) {
        fs_error_set(-11);
        return fs_error_set(0);
    }
    *state = fs1_f(h, 4);
    fs_file_size(h, 0, 0, 0, &flags);
    if (flags & 0x40)
        *done = 0;
    else if (fs1_f(h, 4) == 2)
        *done = fs1_dae8(h);
    else
        *done = fs1_f(h, 0x6C + 8);
    return fs_error_set(0);
}

/* the pending flag of a handle on the first access method: set when that method's check says 2; returns the flag */
ORIG(0x0601A42C) s32 fs_poll_cd(u8 *h)
{
    if (fs1_f(h, 0x28) == 0 && fs1_c370(h + 12) == 2)
        fs1_f(h, 8) = 1;
    return fs1_f(h, 8);
}

/* one step of a handle's service: the server and the transfer part advanced; 0 when finished (the handle taken off
 * the list), a positive state while working, an error; returns the pending flag at the end */
ORIG(0x0601A45C) s32 fs_serve_one(u8 *h)
{
    u32 loc;
    s32 r;
    if (!h)
        return fs_error_set(-11);
    if (fs1_f(h, 8) != 0) {
        if (fs1_g(0x06029D94) == 1) {
            fs1_d3ac(h, &loc);
            if (fs1_g(0x06029D94) == 1)
                return fs1_f(h, 8);
        }
        if (fs1_f(h, 8) == -1)
            return fs_poll_cd(h);
        r = fs_server_step(h);
        if (r < 0)
            return r;
        if (fs1_f(h, 0x5C) != 0 && fs_server_try(h) == 6) {
            r = fs_server_step(h);
            if (r < 0)
                return r;
            if (fs_busy_test(h)) {
                fs1_f(h, 4) = 0;
                fs1_f(h, 8) = 0;
                fs_list_remove(h);
            }
        }
    }
    r = fs_error_set(0);
    if (r < 0)
        return r;
    return fs1_f(h, 8);
}

/* serve every handle on the list once (a finished one leaves the list, so its place is visited again): *first gets
 * the list's first handle; returns the last step's result (-20 turns into 1 when a handle was passed) */
ORIG(0x0601A51C) s32 fs_serve_all(u32 *first)
{
    u8 *w = fs1_w();
    s32 *list = (s32 *)(w + 0x34);
    volatile s32 *cnt = (volatile s32 *)(w + 0x94);
    s32 i = 0, r = 0;
    if (*cnt == 0) {
        *first = 0;
        return 0;
    }
    if (i < *cnt) {
        do {
            r = fs_serve_one((u8 *)list[i]);
            if (r < 0)
                break;
            if (r == 0)
                i--;
            i++;
        } while (i < *cnt);
    }
    *first = list[0];
    if (r == -20 && i > 0)
        r = 1;
    return r;
}

/* set the handle's mode word (+0x58); returns the old one; -17 with the flag 0x40 */
ORIG(0x0601A590) s32 fs_set_mode(u8 *h, s32 v)
{
    u32 flags;
    s32 old;
    if (!h)
        return fs_error_set(-11);
    fs_file_size(h, 0, 0, 0, &flags);
    if (flags & 0x40)
        return -17;
    old = fs1_f(h, 0x58);
    fs1_f(h, 0x58) = v;
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? old : e;
    }
}

/* pass a value to the transfer part (a call at 0x0601D164); returns its result; -17 with the flag 0x40 */
ORIG(0x0601A5F4) s32 fs_set_xfer_mode(u8 *h, s32 v)
{
    u32 flags;
    s32 r;
    if (!h)
        return fs_error_set(-11);
    fs_file_size(h, 0, 0, 0, &flags);
    if (flags & 0x40)
        return -17;
    r = fs1_d164(h + 108, v);
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? r : e;
    }
}

/* set the handle's transfer size (+0x68); returns the old one; -17 with the flag 0x40 */
ORIG(0x0601A660) s32 fs_set_xfer_size(u8 *h, s32 v)
{
    u32 flags;
    s32 old;
    if (!h)
        return fs_error_set(-11);
    fs_file_size(h, 0, 0, 0, &flags);
    if (flags & 0x40)
        return -17;
    old = fs1_f(h, 0x68);
    fs1_f(h, 0x68) = v;
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? old : e;
    }
}

/* pass a value to the transfer part (a call at 0x0601D1D0); returns its result; -17 with the flag 0x40 */
ORIG(0x0601A6C4) s32 fs_set_xfer_param(u8 *h, s32 v)
{
    u32 flags;
    s32 r;
    if (!h)
        return fs_error_set(-11);
    fs_file_size(h, 0, 0, 0, &flags);
    if (flags & 0x40)
        return -17;
    r = fs1_d1d0(h + 108, v);
    {
        s32 e = fs_error_set(0);
        return e >= 0 ? r : e;
    }
}

/* set the transfer part of a handle up: 0x800 bytes at a time out to 0xFFFFF, mode 4, and the function fn
 * attached; returns the mode call's old value (the attach call leaves r0 alone), -11 with no handle */
ORIG(0x0601A730) s32 fs_xfer_setup(u8 *h, u32 fn)
{
    u8 *t;
    if (!h)
        return fs_error_set(-11);
    t = h + 108;
    s32 r;
    fs1_da6c(t, 0, 0xFFFFF, 0x800);
    r = fs1_d164(t, 4);
    fs1_da80(h, fn, h);
    return r;
}

/* the transfer part's first two words: *out the second; returns the first (the access method 0 asked first) */
ORIG(0x0601A794) u32 fs_xfer_info(u8 *h, u32 *out)
{
    u32 *p;
    if (!h) {
        fs_error_set(-11);
        return 0;
    }
    p = (u32 *)fs1_f(h, 0x78);
    if (fs1_f(h, 0x28) == 0)
        fs1_e034((u8 *)p, h + 40);
    *out = p[1];
    return p[0];
}

ENTRY(0x0601A7E0)
/* make this handle the server's owner (access method 0: the CD side is asked for the position first; an error from
 * it is recorded and returned) */
ORIG(0x0601A7E0) s32 fs_claim_server(u8 *h)
{
    s32 r;
    if (!h)
        return fs_error_set(-11);
    if (fs1_f(h, 0x28) == 0) {
        r = fs1_c3ec(h + 12, fs_tell(h));
        if (r)
            return fs_error_set(r);
        fs1_f(fs1_w(), 0xA8) = (s32)h;
    }
    return fs_error_set(0);
}

ENTRY(0x0601A84C)
/* set the error function and its argument */
ORIG(0x0601A84C) s32 fs_error_fn_set(u32 fn, u32 arg)
{
    u8 *w = fs1_w();
    fs1_f(w, 0xB8) = fn;
    fs1_f(w, 0xBC) = arg;
    return fs_error_set(0);
}

/* the error function, its argument and the last error into out[0..2] */
ORIG(0x0601A87C) void fs_error_fn_get(u32 *out)
{
    u8 *w = fs1_w();
    out[0] = fs1_f(w, 0xB8);
    out[1] = fs1_f(w, 0xBC);
    out[2] = fs1_f(w, 0xC0);
}

/* v, plus the byte at 0x06000CCD when the byte at 0x06000CCC is 1 */
ORIG(0x0601A8A0) u32 fs_adjust(u32 v)
{
    if (*(u8 *)0x06000CCC == 1)
        v += *(u8 *)0x06000CCD;
    return v;
}

/* load the directory table: with the byte at 0x06000CCC at 1, the CD side's directory is read (-7 when it fails),
 * the registered table reset and filled again by number; else a descriptor given is counted (its count must be
 * positive) or the CD side's directory read; then the table registered; returns the entries read or an error */
ORIG(0x0601A8C8) s32 fs_dir_load(const u32 *dir)
{
    s32 r;
    u32 *t;
    if (*(u8 *)0x06000CCC == 1) {
        if (dir)
            fs1_e168(1);
        r = fs1_cd_fs_ready();
        if (r < 0)
            return fs_error_set(-7);
        t = (u32 *)(fs1_w() + 0x98);
        t[2] = 0;
        t[3] = 0;
        t[1] = 0;
        fs_dirtab_set(0);
        if (dir)
            fs1_e168(0);
        r = fs_dir_change(*(u16 *)0x06000CCE, (s32)dir);
    } else if (dir) {
        r = fs_dir_read((u32)dir);
        if (r <= 0)
            return fs_error_set(r);
    } else {
        r = fs1_cd_fs_ready();
        if (r < 0)
            return fs_error_set(-7);
    }
    fs_dirtab_set(dir);
    fs_error_set(0);
    return r;
}

/* does nothing, returns 0 */
ORIG(0x0601A994) s32 fs_nop0(void)
{
    return 0;
}

/* the first access method's four functions entered in the work area */
ORIG(0x0601A9A0) void fs_methods_init(void)
{
    u32 *w = (u32 *)fs1_w();
    w[1] = FN(0x0601C180);
    w[2] = FN(0x0601C2D0);
    w[3] = FN(0x0601C3D4);
    w[4] = FN(0x0601C3BC);
}

/* the work area set up for max_open handles: the access method, the list, the server and error fields and the
 * handles cleared, and the two 20-byte records cleared */
ORIG(0x0601A9D4) void fs_work_init(s32 max_open)
{
    u8 *w;
    s32 i;
    u32 *p;
    *(u32 *)fs1_w() = max_open;
    fs_methods_init();
    w = fs1_w();
    FS1_COUNT = 0;
    fs1_f(w, 0xB4) = 0;
    fs1_f(w, 0xA8) = 0;
    fs1_f(w, 0xB0) = 0;
    fs1_f(w, 0xAC) = 0;
    fs1_f(w, 0xB8) = 0;
    fs1_f(w, 0xC4) = 0;
    p = (u32 *)(w + 0xC60);
    for (i = 0; i < max_open; i++) {
        *p = 0;
        p = (u32 *)((u8 *)p + 0xA8);
    }
    w = fs1_w();
    p = (u32 *)(w + 0x438);
    p[0] = 0;
    p[3] = 0;
    p[2] = 0;
    p[1] = 0;
    p[4] = 0;
    p = (u32 *)(w + 0x44C);
    p[0] = 0;
    p[3] = 0;
    p[2] = 0;
    p[1] = 0;
    p[4] = 0;
}

/* the number of entries of a directory table descriptor up to and including its end entry (attribute bit 0), or
 * the entry count + 1 when none is found */
ORIG(0x0601AA78) s32 fs_dirtab_count(const u32 *d)
{
    s32 i = 0;
    if (i < (s32)d[1]) {
        do {
            if ((d[0] == 0 ? fs1_attr_plain(i, d[2]) : fs1_attr_named(i, d[2])) & 1)
                break;
            i++;
        } while (i < (s32)d[1]);
    }
    return i > (s32)d[1] ? 0 : i + 1;
}

/* the first free handle (marked in use), or 0 */
ORIG(0x0601AADC) u8 *fs_handle_alloc(void)
{
    u8 *h = fs1_w() + 0xC60;
    s32 i, max = fs1_f(fs1_w(), 0);
    for (i = 0; i < max; i++) {
        if (fs1_f(h, 0) == 0)
            break;
        h += 0xA8;
    }
    if (i == fs1_f(fs1_w(), 0))
        return 0;
    fs1_f(h, 0) = 1;
    return h;
}

/* clear a word */
ORIG(0x0601AB24) void fs_zero_word(u32 *p)
{
    *p = 0;
}

/* release a handle from the transfer and the server: if it owns the transfer (+0xB4) that is dropped; if it owns
 * the server (or an access method other than 0 meets a free server) the server is freed, the method's abort
 * function called with flag, and the server state and the transfer size cleared */
ORIG(0x0601AB30) void fs_release(u8 *h, s32 flag)
{
    u8 *w = fs1_w();
    s32 own;
    if (fs1_f(w, 0xB4) == (s32)h) {
        fs1_f(w, 0xB4) = 0;
        fs1_d1f4(h, -1);
    }
    w = fs1_w();
    own = fs1_f(w, 0xA8);
    if (own == (s32)h || (fs1_f(h, 0x28) != 0 && own == 0)) {
        fs1_f(w, 0xA8) = 0;
        CALLF(fs1_f(w, fs1_f(h, 0x28) * 16 + 4 + 4), void, (u8 *, s32))(h + 12, flag);
        fs1_f(h, 0x5C) = 0;
        fs1_f(h, 0x64) = 0;
    }
}

/* record an error: the code is replaced by -25, -2 or -23 when the word at 0x06029DA0 is -16, -14 or -13; stored
 * as the last error (+0xC0), and the error function (+0xB8) called with its argument (+0xBC) and the code when it
 * is not 0 */
ORIG(0x0601ABAC) s32 fs_error_store(s32 code)
{
    u8 *w;
    s32 c = code;
    s32 mode = fs1_g(0x06029DA0);
    if (mode == -16)
        c = -25;
    else if (mode == -14)
        c = -2;
    else if (mode == -13)
        c = -23;
    w = fs1_w();
    fs1_f(w, 0xC0) = c;
    if (c && fs1_f(w, 0xB8))
        CALLF(fs1_f(w, 0xB8), void, (s32, s32))(fs1_f(w, 0xBC), c);
    return c;
}

/* the place of a handle on the server's list, or -1 */
ORIG(0x0601AC30) s32 fs_list_find(u8 *h)
{
    s32 *list = FS1_LIST;
    s32 i = 0, n = FS1_COUNT;
    if (i < n) {
        do {
            if (list[i] == (s32)h)
                break;
            i++;
        } while (i < n);
    }
    return i == FS1_COUNT ? -1 : i;
}

/* put a handle on the server's list unless it is there */
ORIG(0x0601AC70) void fs_list_add(u8 *h)
{
    if (fs_list_find(h) == -1) {
        FS1_LIST[FS1_COUNT] = (s32)h;
        FS1_COUNT = FS1_COUNT + 1;
    }
}

/* take a handle off the server's list, the later ones moving up */
ORIG(0x0601ACAC) void fs_list_remove(u8 *h)
{
    s32 i, n;
    s32 *p;
    u8 *w;
    if (!h)
        return;
    i = fs_list_find(h);
    if (i == -1)
        return;
    w = fs1_w();
    n = fs1_f(w, 0x94) - 1;
    fs1_f(w, 0x94) = n;
    p = (s32 *)(w + 0x34) + i;
    if (i < n) {
        do {
            p[0] = p[1];
            p++;
            i++;
        } while (i < n);
    }
    *p = 0;
}

/* give a handle the directory entry ent for file number n: the transfer part reset, the entry copied in; the
 * access state and the pending flag cleared; returns the handle or 0 */
ORIG(0x0601AD08) u8 *fs_handle_init(u8 *h, u8 *ent, s32 n)
{
    if (!h)
        return 0;
    fs1_d11c(h + 108);
    if (!fs1_bf80(h + 12, (u32)ent, n))
        return 0;
    fs1_f(h, 4) = 0;
    fs1_f(h, 8) = 0;
    return h;
}

/* read the volume descriptor (the sector at address 16) into buf and check it begins with the 6 bytes
 * 01 'CD001' (0x0601AD5C); returns 0, -3 when it differs, an error recorded meanwhile, or -1 */
ORIG(0x0601AD64) s32 fs_pvd_read(u8 *buf)
{
    u32 e[6];
    u8 *b = (u8 *)e;
    u8 *h;
    s32 r;
    e[0] = fs1_cd_fad() + 0xA6;
    e[1] = 0x800;
    b[10] = 0;
    b[11] = 0;
    b[8] = 0;
    b[9] = 0;
    h = fs_handle_alloc();
    h = fs_handle_init(h, (u8 *)e, 0);
    if (!h)
        return -1;
    if (fs_read_wait(h, 1, (s32)buf, 0x800) != 0x800)
        return -1;
    fs_error_fn_get(&e[3]);
    r = e[5];
    if (r == 0 && fs1_memcmp((u32)buf, 0x0601AD5C, 6))
        r = -3;
    fs_close(h);
    return r;
}

/* the root directory record of the volume descriptor as a directory entry in out (12 bytes): its sector (+150),
 * its size rounded up to whole sectors, attributes 0x80 (a directory); -2 before start-up, -3 for a bad record */
ORIG(0x0601AE2C) s32 fs_root_info(u8 *out)
{
    u8 *w = fs1_w();
    u8 *r;
    s32 e, size;
    u8 sz[4];
    if (!(fs1_f(w, 0xC4) & 1))
        return -2;
    e = fs_pvd_read(w + 0x460);
    if (e)
        return e;
    r = fs1_w() + 0x4FC;
    out[0] = r[6];
    out[1] = r[7];
    out[2] = r[8];
    out[3] = r[9];
    *(s32 *)out += 0x96;
    if (*(s32 *)out <= 0xA5)
        return -3;
    sz[0] = r[14];
    sz[1] = r[15];
    sz[2] = r[16];
    sz[3] = r[17];
    size = *(s32 *)sz;
    if (size <= 0)
        return -3;
    size += 0x7FF;
    if (size < 0)
        size += 0x7FF;
    size >>= 11;
    *(s32 *)(out + 4) = size * 0x800;
    out[10] = 0;
    out[11] = 0x80;
    out[8] = 0;
    out[9] = 0;
    return 0;
}

/* read the directory at the root: the root record found, a handle opened on it, and the table read through it
 * into dir; returns the call's result or the error before */
ORIG(0x0601AF20) s32 fs_dir_read(u32 dir)
{
    u32 e[3];
    u8 *h = 0;
    s32 r;
    r = fs_root_info((u8 *)e);
    if (r == 0) {
        h = fs_handle_alloc();
        h = fs_handle_init(h, (u8 *)e, 0);
    }
    if ((fs1_f(fs1_w(), 0xC4) & 1) && h == 0)
        return r;
    r = fs1_dir_fill(h, dir, e[1]);
    if (h)
        fs_close(h);
    return r;
}

/* one step of a handle's turn at the server: 4 if its state is 4 already, 7 when another handle owns the server;
 * else the access method's first function is asked (1: the handle becomes the owner, 4: the owner is dropped), its
 * answer stored as the state and passed to the event handler */
ORIG(0x0601AFAC) s32 fs_server_step(u8 *h)
{
    u8 *ent = h + 12;
    u8 *w;
    s32 r;
    if (fs1_f(h, 0x5C) == 4)
        return 4;
    w = fs1_w();
    if (fs1_f(w, 0xA8) != 0 && fs1_f(w, 0xA8) != (s32)h)
        return 7;
    w = fs1_w();
    r = CALLF(fs1_f(w, fs1_f(ent, 28) * 16 + 4), s32, (u8 *))(ent);
    if (r == 1) {
        fs1_f(fs1_w(), 0xA8) = (s32)h;
    } else if (r == 4) {
        w = fs1_w();
        if (fs1_f(w, 0xA8) == (s32)h) {
            fs1_f(w, 0xA8) = 0;
            fs1_f(w, 0xB0) = 0;
            fs1_f(w, 0xAC) = 0;
        }
    }
    fs1_f(h, 0x5C) = r;
    return fs_event(h, r);
}

/* a handle's turn at the transfer: 1 if another handle holds it, 6 if the flag 0x40 is set; else the transfer part
 * is asked to move (two kinds of call) and the transfer owner (+0xB4) kept or dropped by its answer (6: done);
 * returns the answer */
ORIG(0x0601B04C) s32 fs_server_try(u8 *h)
{
    u32 loc[2];
    s32 r;
    s32 own = fs1_f(fs1_w(), 0xB4);
    if (own != (s32)h && own != 0)
        return 1;
    fs_file_size(h, 0, 0, 0, &loc[0]);
    if (loc[0] & 0x40)
        return 6;
    if (fs1_d9f0(h + 108) == 0)
        r = fs1_d32c(h, &loc[0]);
    else
        r = fs1_d2a8(h, &loc[1]);
    if (r == 6) {
        if (fs1_f(fs1_w(), 0xB4) == (s32)h)
            fs1_f(fs1_w(), 0xB4) = 0;
    } else {
        if (fs1_f(fs1_w(), 0xB4) == 0)
            fs1_f(fs1_w(), 0xB4) = (s32)h;
    }
    return r;
}

/* the sector of file position pos of file number id: its start sector plus, for an interleaved file (unit size
 * non-zero), pos / unit * (unit + gap); the entry call's error when it fails */
ORIG(0x0601B0F8) s32 fs_file_fad(s32 id, s32 pos)
{
    u32 e[3];
    u8 *b = (u8 *)e;
    s32 r, unit;
    r = fs_dir_info(id, e);
    if (r < 0)
        return r;
    unit = b[8];
    if (unit == 0)
        return e[0] + pos;
    r = fs1_sdiv(pos, unit);
    return e[0] + (unit + b[9]) * r;
}

/* start of an access on the entry: the server state (+0x50) cleared; method 0 starts the CD side (0x0601C0C0, with
 * n); other methods keep n and clear +0x58 */
ORIG(0x0601B150) void fs_xfer_begin(u8 *ent, s32 n)
{
    fs1_f(ent, 0x50) = 0;
    if (fs1_f(ent, 28) == 0) {
        fs1_c0c0(ent, n);
    } else {
        fs1_f(ent, 84) = n;
        fs1_f(ent, 88) = 0;
    }
}

/* the entry call on the CD side with eight arguments (the 5th, 7th and 8th go on the stack): the 6th is always 0
 * in the call made; if a5 is given it gets the entry's +0x10 minus +0x18. The callee fills pointers only (r0 is
 * what it last used), so nothing is returned; both callers ignore it */
ORIG(0x0601B184) void fs_ent_info(u8 *ent, s32 a1, s32 a2, u32 *a3, u32 *a4, u32 *a5, s32 a6, u32 *a7)
{
    fs1_c10c(ent, a1, a2, a3, a4, 0, a6, a7);
    if (a5)
        *a5 = fs1_f(ent, 16) - fs1_f(ent, 24);
}

/* free a handle: off the server's list, marked unused, the transfer part's resources released */
ORIG(0x0601B1C4) void fs_handle_free(u8 *h)
{
    if (h) {
        fs_list_remove(h);
        fs_zero_word((u32 *)h);
        fs1_dca4(h + 40);
    }
}

/* the handle's mode word (+0x58) */
ORIG(0x0601B200) s32 fs_get_mode(u8 *h)
{
    return fs1_f(h, 0x58);
}

/* 0 unless the server state is 4; then 1 when the transfer part has nothing to do, else whether the flag 0x40 is
 * set */
ORIG(0x0601B20C) s32 fs_busy_test(u8 *h)
{
    u32 flags;
    fs_file_size(h, 0, 0, 0, &flags);
    if (fs1_f(h, 0x5C) != 4)
        return 0;
    if (fs1_dae8(h) == 0)
        return 1;
    return (flags & 0x40) ? 1 : 0;
}

/* the server's answer code for a handle: 4 and codes outside 3-9 set the pending flag to 1 (return 0); 3 (when the
 * mode word is 1), 5, 6, 7, 8, 9 store -24, -23, -2, -20, -1, -25 in the pending flag and record them; code 3 with
 * another mode returns 0 */
ORIG(0x0601B260) s32 fs_event(u8 *h, s32 code)
{
    s32 e;
    if (code == 3) {
        if (fs_get_mode(h) != 1)
            return 0;
        e = -24;
    } else if (code == 5) {
        e = -23;
    } else if (code == 6) {
        e = -2;
    } else if (code == 7) {
        e = -20;
    } else if (code == 8) {
        e = -1;
    } else if (code == 9) {
        e = -25;
    } else {
        fs1_f(h, 8) = 1;
        return 0;
    }
    fs1_f(h, 8) = e;
    return fs_error_set(e);
}
