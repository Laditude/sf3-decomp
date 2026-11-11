/* 1ST (S3 V1.001): the file-system library, part 4 (0x0601DB8C-0x0601F4DB): the file handle's CD stream (open,
 * close, get, seek, begin a transfer) and the CD block's command server underneath it. The server's state is a
 * block whose pointer is at 0x06029DA4 (fs4_cd): bytes 0-23 mark the CD buffer's partitions in use, bytes 24-47 the
 * filters in use, +0x30/+0x38 a lock and its owner number, +0x34 the pipe in use (-1 none), +0x3C a time-out count,
 * +0x40 the last status, +0x4C/+0x50 a function and its argument called on the "sector stored" flag. Commands are
 * not issued at once: each is queued into a slot (kinds 0-7: a list of filter settings at +0x54..., kind 1 at
 * +0x304, 2 at +0x30C, 3 at +0x328, 4 at +0x338, 5 at +0x348, 7 at +0x360, a list of filter connections at
 * +0x1DC..) and the pump (0x0601ED24) runs one step of each slot, a step issuing the next CD command of its
 * sequence and advancing the slot's state; the caller then waits for the slots to empty (0x0601EF4C). Errors of
 * the server go to 0x06029DA0 (fs4_err). Handle fields used here: +0x0E the file's attribute byte, +0x1C the
 * stream (its +4 the partition, +0xC the filter, +0x18 the filter mode, +0x20/+0x24 the position base and offset),
 * +0x20 the partition, +0x28 the filter, +0x2C..0x31 the filter's subheader bytes, +0x34 the mode, +0x38 the pipe
 * claimed, +0x3C/+0x40 the base and offset of the stream position, +0x4C the access mode (0 sequential, 1 window). */
#include "sf3.h"
#include "1st_cdfs.h"

#define fs4_cd      (*(u8 **)0x06029DA4)        /* the CD command server's state block */
#define fs4_err     (*(s32 *)0x06029DA0)        /* its last error (0: none) */
#define fs4_abort   (*(s32 *)0x06029DA8)        /* 1: the next status read reports "aborted" (-8) */
#define FS4_W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define FS4_B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS4_H(p, o) (*(s16 *)((u8 *)(p) + (o)))

/* the CD access library and other callees, by address (names only say what they are known to do) */
#define fs_cd_hirq_read   CALLF(FN(0x06019304), u32, (void))                   /* the CD block's flag register */
#define fs_cd_hirq_clear  CALLF(FN(0x06019320), void, (s32))                   /* clears flags (the mask has 0s for those to clear) */
#define fs_cd_port        CALLF(FN(0x060192EC), u32, (void))                   /* the data-transfer port's address */
#define fs_cdq_reset      CALLF(FN(0x0601F998), void, (void))                  /* frees every partition and filter, clears the slots */
#define fs_cd_flag_test   CALLF(FN(0x0601F974), s32, (s32))                    /* a flag (mask) is set */
#define fs_cd_status_save CALLF(FN(0x0601FA18), void, (void))                  /* keeps the response's status byte at +0x40 */
#define fs_cd_settle      CALLF(FN(0x0601FAA0), s32, (void))                   /* waits for the block to settle */
#define fs_cd_status_get  CALLF(FN(0x0601B970), s32, (u8 *))
#define fs_cd_status_more CALLF(FN(0x0601B8D8), void, (u8 *))
#define fs_cd_xfer_end    CALLF(FN(0x0601B81C), void, (void *))
#define fs_cd_op_B6C0     CALLF(FN(0x0601B6C0), void, (s32))
#define fs_cd_op_BC18     CALLF(FN(0x0601BC18), s32, (s32, s32, s32, s32))
#define fs_cd_op_BDC0     CALLF(FN(0x0601BDC0), s32, (void *))
#define fs_cd_op_BB28     CALLF(FN(0x0601BB28), s32, (u32))
#define fs_cd_op_BBA8     CALLF(FN(0x0601BBA8), void, (u32, u32 *))
#define fs_cd_op_B500     CALLF(FN(0x0601B500), s32, (s32))
#define fs_cd_op_B354     CALLF(FN(0x0601B354), void, (s32, s32 *))
#define fs_cd_op_B3C8     CALLF(FN(0x0601B3C8), s32, (s32, s32, s32))
#define fs_cd_op_B448     CALLF(FN(0x0601B448), s32, (s32 *))
#define fs_cd_op_BD38     CALLF(FN(0x0601BD38), s32, (s32))
#define fs_cd_op_20050    CALLF(FN(0x06020050), void, (void))
#define fs_cd_op_200AC    CALLF(FN(0x060200AC), s32, (s32, s32))
#define fs_cd_op_20118    CALLF(FN(0x06020118), s32, (s32, s32, s32))
#define fs_cd_op_2019C    CALLF(FN(0x0602019C), s32, (s32, s32, s32))
#define fs_cd_op_204A0    CALLF(FN(0x060204A0), s32, (s32, s32, s32))
#define fs_cd_op_20590    CALLF(FN(0x06020590), s32, (s32, u8 *))
#define fs_cd_op_20648    CALLF(FN(0x06020648), s32, (s32, s32))
#define fs_cd_op_2070C    CALLF(FN(0x0602070C), s32, (s32, s32))
#define fs_cd_op_20778    CALLF(FN(0x06020778), s32, (s32, s32))
#define fs_cd_op_20900    CALLF(FN(0x06020900), s32, (s32, s32))
#define fs_cd_op_2096C    CALLF(FN(0x0602096C), s32, (s32))
#define fs_cd_op_FE60     CALLF(FN(0x0601FE60), s32, (s32, s32))
#define fs_cd_op_FEC8     CALLF(FN(0x0601FEC8), s32, (s32 *, s32 *, s32 *))
#define fs_cd_op_FF4C     CALLF(FN(0x0601FF4C), s32, (s32, u8 *))
#define fs_handle_info    CALLF(FN(0x0601C10C), void, (u8 *, s32, s32, s32 *, s32 *, s32 *, s32, s32))
#define fs_cdq_step_k5    CALLF(FN(0x0601F4DC), s32, (s32 *))
#define fs_cdq_step_k6    CALLF(FN(0x0601F83C), s32, (s32 *))
#define fs_cdq_step_k7    CALLF(FN(0x0601F640), s32, (s32 *))

ORIG(0x0601DB8C) s32 fs_ret_one(void);
ORIG(0x0601DB98) s32 fs_stream_open(u8 *h);
ORIG(0x0601DCA4) s32 fs_stream_free(u8 *s);
ORIG(0x0601DCCC) s32 fs_stream_get(u8 *h, s32 n, s32 *bytes);
ORIG(0x0601DD70) s32 fs_ret_zero_a(void);
ORIG(0x0601DD7C) s32 fs_stream_filter_set(u8 *s, s32 mode, const u8 *sub);
ORIG(0x0601DDE0) s32 fs_stream_reset(u8 *s);
ORIG(0x0601DE08) s32 fs_stream_pos(u8 *s);
ORIG(0x0601DE18) s32 fs_stream_avail(u8 *s);
ORIG(0x0601DE64) s32 fs_stream_seek(u8 *h, s32 pos, s32 whence);
ORIG(0x0601DF5C) u32 *fs_stream_xfer_begin(u8 *h, s32 n);
ORIG(0x0601E034) s32 fs_xfer_connect(u8 *a, u8 *b);
ORIG(0x0601E06C) s32 fs_ret_zero_b(void);
ORIG(0x0601E078) s32 fs_stream_rewind(u8 *h, u8 *a, s32 pos);
ORIG(0x0601E0C0) s32 fs_pipe_end(u8 *h, s32 x);
ORIG(0x0601E0DC) s32 fs_pipe_claim_queue(u8 *s);
ORIG(0x0601E110) s32 fs_pipe_claim(u8 *h);
ORIG(0x0601E138) s32 fs_pipe_held(u8 *h);
ORIG(0x0601E150) s32 fs_pipe_release(u8 *h);
ORIG(0x0601E168) void fs_cd_flag_set(s32 v);
ORIG(0x0601E194) s32 fs_cd_init(u8 *st, s32 flag);
ORIG(0x0601E38C) s32 fs_cd_flt_alloc(s32 *out);
ORIG(0x0601E3C4) s32 fs_cd_flt_free(u32 i);
ORIG(0x0601E3F4) s32 fs_cd_part_alloc(s32 *out);
ORIG(0x0601E428) s32 fs_cd_part_free(u32 i);
ORIG(0x0601E4C8) u32 fs_cd_fad(void);
ORIG(0x0601E4FC) s32 fs_cd_lock_take(void);
ORIG(0x0601E530) s32 fs_cd_lock_release(s32 id);
ORIG(0x0601E55C) s32 fs_cd_lock_held(s32 id);
ORIG(0x0601E580) s32 fs_cdq_filter_set(s32 f, s32 mode, const u8 *sub, s32 a, s32 b);
ORIG(0x0601E640) s32 fs_cdq_op_E640(s32 a, s32 b, s32 c);
ORIG(0x0601E688) s32 fs_cdq_k1_submit(s32 a, s32 id);
ORIG(0x0601E6E0) s32 fs_cdq_op_E6E0(s32 x, s32 id);
ORIG(0x0601E740) s32 fs_cdq_k2_submit(s32 a, s32 b, s32 c, s32 d, s32 e);
ORIG(0x0601E7A4) s32 fs_cdq_k3_submit(s32 a, s32 b, s32 c);
ORIG(0x0601E800) s32 fs_pipe_free(void *p);
ORIG(0x0601E848) s32 fs_cdq_k4_submit(s32 a, s32 b, s32 c);
ORIG(0x0601E89C) s32 fs_cdq_k4_other(s32 a);
ORIG(0x0601E8C8) u32 fs_cd_status_read(u8 *buf);
ORIG(0x0601E97C) s32 fs_cdq_op_E97C(s32 x, s32 id);
ORIG(0x0601E9C8) s32 fs_cdq_k5_submit(s32 a, s32 b, s32 c, s32 d);
ORIG(0x0601EA34) s32 fs_cdq_k5_idle(void);
ORIG(0x0601EA58) s32 fs_cdq_op_EA58(u32 i);
ORIG(0x0601EAA0) s32 fs_cdq_k7_submit(s32 a, s32 b, s32 c);
ORIG(0x0601EB1C) s32 fs_cdq_conn_set(u32 f1, u32 part, u32 f2);
ORIG(0x0601EC14) s32 fs_cd_sector_info(s32 fad, u8 *info);
ORIG(0x0601ECEC) s32 fs_cd_op_ECEC(void);
ORIG(0x0601ED24) u32 fs_cdq_pump(void);
ORIG(0x0601EE00) s32 fs_cdq_idle(s32 kind);
ORIG(0x0601EE8C) s32 fs_cdq_step(u32 kind, s32 *cnt);
ORIG(0x0601EF38) void fs_cdq_timeout_set(s32 n);
ORIG(0x0601EF4C) s32 fs_cdq_wait(void);
ORIG(0x0601EF88) s32 fs_cdq_step_k0(s32 *cnt);
ORIG(0x0601F130) s32 fs_cdq_step_k1(s32 *cnt);
ORIG(0x0601F1BC) s32 fs_cdq_step_k2(s32 *cnt);
ORIG(0x0601F30C) s32 fs_cdq_step_k3(s32 *cnt);
ORIG(0x0601F3AC) s32 fs_cdq_step_k4(s32 *cnt);

/* returns 1 (a stub kept in the library's table) */
ORIG(0x0601DB8C) s32 fs_ret_one(void)
{
    return 1;
}

/* opens the handle's CD stream: a partition and a filter taken (the filter set to the file's attribute byte,
 * connected to the partition, the false output to none), the selector reset, the position cleared. 1 done, 0 no
 * resource or a command failed (what was taken is given back only if the filter could not be had) */
ORIG(0x0601DB98) s32 fs_stream_open(u8 *h)
{
    u8 sub[6];
    s32 part, flt;
    u8 *s = h + 0x1C;

    FS4_W(h, 0x1C) = 0;
    FS4_W(s, 0x18) = 1;
    sub[0] = FS4_B(h, 0x0E);
    sub[1] = 0;
    sub[2] = 0;
    sub[3] = 0;
    sub[4] = 0;
    sub[5] = 0;
    FS4_B(h, 0x2C) = sub[0];
    FS4_B(h, 0x2D) = sub[1];
    FS4_B(h, 0x2E) = sub[2];
    FS4_B(h, 0x2F) = sub[3];
    FS4_B(h, 0x30) = sub[4];
    FS4_B(h, 0x31) = sub[5];
    FS4_W(s, 0x1C) = -1;
    FS4_W(s, 0x24) = 0;
    FS4_W(s, 0x20) = 0;
    FS4_W(s, 0x2C) = 0;
    FS4_W(s, 0x28) = 0;
    if (fs_cd_part_alloc(&part) == 0) {
        FS4_W(h, 0x20) = part;
        if (fs_cd_flt_alloc(&flt) != 0) {
            fs_cd_part_free(part);
            return 0;
        }
        FS4_W(h, 0x28) = flt;
        if (fs_cdq_filter_set(flt, FS4_W(s, 0x18), sub, 0, 0) == 0) {
            if (fs_cdq_conn_set(flt, part, 0xFF) != 0)
                return 0;
            if (fs_cdq_wait() != 0)
                return 0;
            if (fs_stream_reset(s) == 0)
                return 1;
        }
    }
    return 0;
}

/* gives back the stream's partition (+4) and filter (+0xC); returns the filter's result */
ORIG(0x0601DCA4) s32 fs_stream_free(u8 *s)
{
    fs_cd_part_free(FS4_W(s, 4));
    return fs_cd_flt_free(FS4_W(s, 0xC));
}

/* gets n sectors' worth from the stream's partition at its offset (the result in the server's slot 2); returns the
 * count got (0 on an error). With bytes: when the position reaches the file's end, the byte count is cut by the
 * unused part of the last sector */
ORIG(0x0601DCCC) s32 fs_stream_get(u8 *h, s32 n, s32 *bytes)
{
    s32 got, a, end, tail;

    if (fs_cdq_k2_submit(FS4_W(h, 0x20), FS4_W(h, 0x40), n, (s32)&got, (s32)bytes) != 0 || fs_cdq_wait() != 0)
        return 0;
    if (bytes == 0)
        return got;
    fs_handle_info(h, 0, 0, &a, &end, &tail, 0, 0);
    if (fs_stream_pos(h + 0x1C) + got < end)
        return got;
    if (tail == 0)
        return got;
    if (got <= 0)
        return got;
    *bytes = *bytes - (a - tail);
    return got;
}

/* returns 0 (a stub) */
ORIG(0x0601DD70) s32 fs_ret_zero_a(void)
{
    return 0;
}

/* sets the stream's filter mode (+0x18) and its six subheader bytes (+0x10), then the filter on the CD block;
 * waits unless the command was refused */
ORIG(0x0601DD7C) s32 fs_stream_filter_set(u8 *s, s32 mode, const u8 *sub)
{
    s32 r;

    FS4_W(s, 0x18) = mode;
    FS4_B(s, 0x10) = sub[0];
    FS4_B(s, 0x11) = sub[1];
    FS4_B(s, 0x12) = sub[2];
    FS4_B(s, 0x13) = sub[3];
    FS4_B(s, 0x14) = sub[4];
    FS4_B(s, 0x15) = sub[5];
    r = fs_cdq_filter_set(FS4_W(s, 0xC), mode, sub, 0, 0);
    if (r == 0)
        r = fs_cdq_wait();
    return r;
}

/* empties the stream's partition (the whole range) and waits */
ORIG(0x0601DDE0) s32 fs_stream_reset(u8 *s)
{
    fs_cdq_k4_submit(FS4_W(s, 4), 0, -1);
    return fs_cdq_wait();
}

/* the stream's position: base (+0x20) plus offset (+0x24) */
ORIG(0x0601DE08) s32 fs_stream_pos(u8 *s)
{
    return FS4_W(s, 0x20) + FS4_W(s, 0x24);
}

/* the sectors the partition holds past the offset (slot 2 asked for up to 0xFFFF); -1 on an error, 0 if negative */
ORIG(0x0601DE18) s32 fs_stream_avail(u8 *s)
{
    s32 n;

    if (fs_cdq_k2_submit(FS4_W(s, 4), 0, 0xFFFF, (s32)&n, 0) != 0 || fs_cdq_wait() != 0)
        n = -1;
    else if (n < 0)
        n = 0;
    return n;
}

/* moves the stream position: whence 1 relative to the current, else absolute (a negative target is 0). In the
 * sequential mode (+0x4C 0) the sectors before the target are dropped from the partition; in the window mode (1)
 * the partition is reset when the target is outside the sectors held. Returns the position, -1 on an error */
ORIG(0x0601DE64) s32 fs_stream_seek(u8 *h, s32 pos, s32 whence)
{
    u8 *s = h + 0x1C;
    s32 target, held, mode;

    if (pos < 0)
        pos = 0;
    held = pos;
    if (whence == 1) {
        target = pos + fs_stream_pos(s);
    } else {
        if (fs_stream_pos(s) == pos)
            return pos;
        held = fs_stream_avail(s);
        target = pos;
        if (held < 0)
            return -1;
    }
    mode = FS4_W(h, 0x4C);
    if (mode == 0) {
        if (FS4_W(s, 0x20) <= target && target < fs_stream_pos(s))
            held = target - FS4_W(s, 0x20);
        if (held > 0) {
            fs_cdq_k4_submit(FS4_W(s, 4), 0, held);
            if (fs_cdq_wait() != 0)
                return -1;
        }
        FS4_W(s, 0x20) = target;
        FS4_W(s, 0x24) = 0;
    } else if (mode == 1) {
        if (whence == 1 && (held = fs_stream_avail(s)) < 0)
            return -1;
        if (target < FS4_W(s, 0x20) || FS4_W(s, 0x20) + held < target) {
            if (fs_stream_reset(s) != 0)
                return -1;
            FS4_W(s, 0x20) = target;
        }
        FS4_W(s, 0x24) = target - FS4_W(s, 0x20);
    }
    return fs_stream_pos(s);
}

/* starts a transfer out of the stream into the work area's transfer record (FS_WORK + 0x438: [0] the data port,
 * [1] 0, [2] the byte count, [3] the sector count, [4] 1 = active). Refused (0) when a transfer is active, the
 * partition has no sectors or a command fails; the byte count is cut by the last sector's unused part */
ORIG(0x0601DF5C) u32 *fs_stream_xfer_begin(u8 *h, s32 n)
{
    u32 *rec = (u32 *)(FS_WORK + 0x438);
    u8 *s = h + 0x1C;
    s32 got, bytes, a, end, tail;

    if (rec[4] == 0 && fs_cdq_k2_submit(FS4_W(s, 4), FS4_W(s, 0x24), n, (s32)&got, (s32)&bytes) == 0 &&
        fs_cdq_wait() == 0 && bytes > 0) {
        fs_handle_info(h, 0, 0, &a, &end, &tail, 0, 0);
        if (end <= fs_stream_pos(s) + got && tail != 0 && got > 0)
            bytes = bytes - (a - tail);
        rec[0] = fs_cd_port();
        rec[1] = 0;
        rec[2] = bytes;
        rec[3] = got;
        rec[4] = 1;
        return rec;
    }
    return 0;
}

/* queues the connect-slot-3 command (the second's +4, +0x24 and the first's +0xC); 1 if queued and done */
ORIG(0x0601E034) s32 fs_xfer_connect(u8 *a, u8 *b)
{
    if (fs_cdq_k3_submit(FS4_W(b, 4), FS4_W(b, 0x24), FS4_W(a, 0xC)) == 0 && fs_cdq_wait() == 0)
        return 1;
    return 0;
}

/* returns 0 (a stub) */
ORIG(0x0601E06C) s32 fs_ret_zero_b(void)
{
    return 0;
}

/* gives up the pipe (the stack buffer is for the callee), then seeks the handle to pos (-1: the record's +0xC)
 * with whence 1, and clears the record's +0x10; returns the seek's result */
ORIG(0x0601E078) s32 fs_stream_rewind(u8 *h, u8 *a, s32 pos)
{
    s32 buf[1];
    s32 r;

    ((s32 (*)(void *))FN(0x0601E800))(buf);
    if (pos == -1)
        pos = FS4_W(a, 0xC);
    r = fs_stream_seek(h, pos, 1);
    FS4_W(a, 0x10) = 0;
    return r;
}

/* runs the server's command E97C for the handle's pipe number (+0x1C) */
ORIG(0x0601E0C0) s32 fs_pipe_end(u8 *h, s32 x)
{
    return fs_cdq_op_E97C(x, FS4_W(h, 0x1C));
}

/* runs the server's slot-1 command for the stream's filter and the handle's pipe number; 1 if done and waited */
ORIG(0x0601E0DC) s32 fs_pipe_claim_queue(u8 *s)
{
    if (fs_cdq_k1_submit(FS4_W(s, 0xC), FS4_W(s, 0x1C)) == 0 && fs_cdq_wait() == 0)
        return 1;
    return 0;
}

/* takes the server's lock; its number is kept at +0x1C. 1 taken, 0 not */
ORIG(0x0601E110) s32 fs_pipe_claim(u8 *h)
{
    s32 n = fs_cd_lock_take();

    if (n >= 0)
        FS4_W(h, 0x1C) = n;
    return n >= 0;
}

/* is the lock this handle's number */
ORIG(0x0601E138) s32 fs_pipe_held(u8 *h)
{
    return fs_cd_lock_held(FS4_W(h, 0x1C));
}

/* releases the lock (the handle's number); returns the result */
ORIG(0x0601E150) s32 fs_pipe_release(u8 *h)
{
    return fs_cd_lock_release(FS4_W(h, 0x1C));
}

/* sets two bytes of the server's block to v != 0 */
ORIG(0x0601E168) void fs_cd_flag_set(s32 v)
{
    u8 b = (v != 0);

    FS4_B(fs4_cd, 0x17) = b;
    FS4_B(fs4_cd, 0x2F) = b;
}

/* starts the CD server on the block st: clears its error, resets the slots, reads the status; waits for the drive
 * (up to 0x30000 tries per stage, and 0x258 polls while a disc is spinning up), reads a table (its flag bit
 * 30 tested), and waits for a final flag. Returns 0 or an error (-2 time-out, -10 tray open, -15 table not
 * usable, or the server's own error) */
ORIG(0x0601E194) s32 fs_cd_init(u8 *st, s32 flag)
{
    u8 stat[12];
    s32 r, n, t;
    u32 q, w;
    s32 table;

    fs4_cd = st;
    fs4_abort = 0;
    fs4_err = 0;
    fs_cdq_reset();
    fs_cd_flag_set(flag);
    fs_cd_status_read(stat);
    if (fs4_err != 0)
        return fs4_err;
    if ((stat[0] & 15) == 9)
        return -10;
    fs_cd_op_20050();
    r = fs_cd_op_BC18(0, 0, 4, 15);
    if (r != 0)
        return -2;
    n = 0;
    while ((r = fs_cd_op_200AC(0, -1)) != 0) {
        if (r != -1)
            return -2;
        t = n > 0x30000;
        n = n + 1;
        if (t)
            return -2;
    }
    FS4_W(fs4_cd, 0x3C) = 0x30000;
    while (fs_cd_flag_test(0x40) == 0) {
        FS4_W(fs4_cd, 0x3C) = FS4_W(fs4_cd, 0x3C) - 1;
        if (FS4_W(fs4_cd, 0x3C) == 0)
            return -2;
    }
    FS4_W(fs4_cd, 0x3C) = 0;
    fs_cd_hirq_clear(-25);
    n = 0;
    t = 0;
    do {
        if (fs_cd_flag_test(0x400) != 0) {
            n = n + 1;
            fs_cd_hirq_clear(-1025);
            if (n > 0x258)
                return -2;
            fs_cd_status_read(stat);
            if (fs4_err != 0)
                return fs4_err;
            r = stat[0] & 15;
            if (r >= 1) {
                if (r > 2) {
                    if (r == 9)
                        return -10;
                } else {
                    t = 1;
                }
            }
        }
    } while (t == 0);
    fs_cd_op_BDC0(&table);
    w = FS_WORK + 0x460;
    table = fs_cd_op_BB28(w);
    if (table != 0)
        return -2;
    fs_cd_op_BBA8(0, &q);
    fs_cd_op_BBA8(*(u8 *)&q, &q);
    if ((*(u32 *)(w + (*(u8 *)&q) * 4 - 4) & 0x40000000) == 0)
        return -15;
    table = fs_cd_op_20900(0xFC, 0xFF);
    FS4_W(fs4_cd, 0x3C) = 0x30000;
    do {
        if (fs_cd_flag_test(0x40) != 0) {
            FS4_W(fs4_cd, 0x3C) = 0;
            fs_cd_status_read(fs4_cd + 0x40);
            return fs4_err;
        }
        FS4_W(fs4_cd, 0x3C) = FS4_W(fs4_cd, 0x3C) - 1;
    } while (FS4_W(fs4_cd, 0x3C) != 0);
    return -2;
}

/* takes a free filter (the 24 flag bytes at +0x18): its number in *out; -3 and *out = -1 when all are in use */
ORIG(0x0601E38C) s32 fs_cd_flt_alloc(s32 *out)
{
    s32 i;

    for (i = 0; i < 0x18; i++) {
        u8 *p = fs4_cd + i + 0x18;
        if (*p == 0) {
            *p = 1;
            *out = i;
            return 0;
        }
    }
    *out = -1;
    return -3;
}

/* gives a filter back: 0, -6 for a number out of range, -7 if it was not in use */
ORIG(0x0601E3C4) s32 fs_cd_flt_free(u32 i)
{
    u8 *p;

    if (i < 0x18) {
        p = fs4_cd + i + 0x18;
        if (*p == 1) {
            *p = 0;
            return 0;
        }
        return -7;
    }
    return -6;
}

/* takes a free partition (the 24 flag bytes at +0): its number in *out; -4 and *out = -1 when all are in use */
ORIG(0x0601E3F4) s32 fs_cd_part_alloc(s32 *out)
{
    s32 i;

    for (i = 0; i < 0x18; i++) {
        if (FS4_B(fs4_cd, i) == 0) {
            FS4_B(fs4_cd, i) = 1;
            *out = i;
            return 0;
        }
    }
    *out = -1;
    return -4;
}

/* gives a partition back: its sectors dropped (slot 4), the pump run until that is done; 0, -6 out of range, -7 not
 * in use, -16 on the server's error 2, -12 on its error 3 (those two leave the partition marked) */
ORIG(0x0601E428) s32 fs_cd_part_free(u32 i)
{
    s32 r;

    if (fs4_err == -16)
        fs4_err = 0;
    if (i > 23)
        return -6;
    if (FS4_B(fs4_cd, i) != 1)
        return -7;
    fs_cdq_k4_submit(i, 0, -1);
    fs_cdq_timeout_set(0x30000);
    do {
        r = fs_cdq_pump();
        if (r == 3)
            return -12;
        if (r == 2)
            return -16;
    } while (fs_cdq_k4_other(i) != 1);
    fs_cdq_timeout_set(0);
    FS4_B(fs4_cd, i) = 0;
    return 0;
}

/* a 24-bit value from the CD access library's two-step read (the high byte of the first result selects the second) */
ORIG(0x0601E4C8) u32 fs_cd_fad(void)
{
    u32 v;

    fs_cd_op_BBA8(0, &v);
    fs_cd_op_BBA8(*(u8 *)&v, &v);
    return v & 0xFFFFFF;
}

/* takes the lock (+0x30): its owner number (+0x38) counts up from 0; -5 if already locked */
ORIG(0x0601E4FC) s32 fs_cd_lock_take(void)
{
    u8 *st = fs4_cd;

    if (FS4_W(st, 0x30) == 1)
        return -5;
    FS4_W(st, 0x30) = 1;
    FS4_W(st, 0x38) = FS4_W(st, 0x38) + 1;
    if (FS4_W(st, 0x38) < 0)
        FS4_W(st, 0x38) = 0;
    return FS4_W(fs4_cd, 0x38);
}

/* releases the lock for owner id: 0, -7 if not locked, -9 if id is not the owner */
ORIG(0x0601E530) s32 fs_cd_lock_release(s32 id)
{
    u8 *st = fs4_cd;

    if (FS4_W(st, 0x30) == 0)
        return -7;
    if (FS4_W(st, 0x38) == id) {
        FS4_W(st, 0x30) = 0;
        return 0;
    }
    return -9;
}

/* is the lock held by owner id */
ORIG(0x0601E55C) s32 fs_cd_lock_held(s32 id)
{
    if (FS4_W(fs4_cd, 0x30) == 0)
        return 0;
    return FS4_W(fs4_cd, 0x38) == id;
}

/* queues "set filter f": its mode byte, six subheader bytes and the two words a, b into the next 16-byte entry of
 * the list at +0x5C (count at +0x54, state at +0x58 started), then runs the list's step. 0, -7 filter not in use,
 * -8 list full */
ORIG(0x0601E580) s32 fs_cdq_filter_set(s32 f, s32 mode, const u8 *sub, s32 a, s32 b)
{
    s32 n, o;

    if (FS4_B(fs4_cd, f + 0x18) != 1)
        return -7;
    n = FS4_W(fs4_cd, 0x54);
    if (n > 23)
        return -8;
    if (FS4_W(fs4_cd, 0x58) == 0)
        FS4_W(fs4_cd, 0x58) = 1;
    o = n << 4;
    FS4_B(fs4_cd, o + 0x5C) = f;
    FS4_B(fs4_cd, o + 0x5D) = mode;
    FS4_B(fs4_cd, o + 0x5E) = sub[0];
    FS4_B(fs4_cd, o + 0x5F) = sub[1];
    FS4_B(fs4_cd, o + 0x60) = sub[2];
    FS4_B(fs4_cd, o + 0x61) = sub[3];
    FS4_B(fs4_cd, o + 0x62) = sub[4];
    FS4_B(fs4_cd, o + 0x63) = sub[5];
    FS4_W(fs4_cd, o + 0x64) = a;
    FS4_W(fs4_cd, o + 0x68) = b;
    {
        s32 cnt[1];
        FS4_W(fs4_cd, 0x54) = FS4_W(fs4_cd, 0x54) + 1;
        fs_cdq_step_k0(cnt);
    }
    return 0;
}

/* a CD command pair for (a, c): -10 if the first command (a, b) is refused or the second refused, else the status
 * kept and 0 */
ORIG(0x0601E640) s32 fs_cdq_op_E640(s32 a, s32 b, s32 c)
{
    if (fs_cd_op_20778(a, b) == 0 && fs_cd_op_20648(a, c) == 0) {
        fs_cd_status_save();
        return 0;
    }
    return -10;
}

/* slot 1: filter a (0xFF: none) for the lock owner id; 0 queued and stepped, -7 filter not in use, -9 not the owner */
ORIG(0x0601E688) s32 fs_cdq_k1_submit(s32 a, s32 id)
{
    s32 cnt[2];

    if (a == 0xFF || FS4_B(fs4_cd, a + 0x18) == 1) {
        u8 *st = fs4_cd;
        if (FS4_W(st, 0x38) == id) {
            FS4_W(st, 0x304) = 1;
            FS4_W(st, 0x308) = a;
            fs_cdq_step_k1(cnt);
            return 0;
        }
        return -9;
    }
    return -7;
}

/* with the lock's owner id: reads the status (the server's error returned if any), clears a flag, runs CD command
 * B6C0 on x and marks the next status read "aborted" */
ORIG(0x0601E6E0) s32 fs_cdq_op_E6E0(s32 x, s32 id)
{
    u8 buf[12];
    s32 r;

    if (FS4_W(fs4_cd, 0x38) == id) {
        fs_cd_status_read(buf);
        r = fs4_err;
        if (r == 0) {
            fs_cd_hirq_clear(-21);
            fs_cd_op_B6C0(x);
            fs4_abort = 1;
            r = 0;
        }
    } else {
        r = -9;
    }
    return r;
}

/* slot 2: asks for sectors of partition a from offset b (c of them; d, e are the result words kept at +0x320 and
 * +0x324); 0 queued and stepped, -1 slot busy */
ORIG(0x0601E740) s32 fs_cdq_k2_submit(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    s32 cnt[2];

    if (FS4_W(fs4_cd, 0x30C) == 0) {
        FS4_W(fs4_cd, 0x30C) = 1;
        FS4_W(fs4_cd, 0x310) = a;
        FS4_W(fs4_cd, 0x314) = b;
        FS4_W(fs4_cd, 0x318) = c;
        FS4_W(fs4_cd, 0x31C) = 0;
        FS4_W(fs4_cd, 0x320) = d;
        FS4_W(fs4_cd, 0x324) = e;
        fs_cdq_step_k2(cnt);
        return 0;
    }
    return -1;
}

/* slot 3: takes the pipe (+0x34, must be free) for partition a with b, c; 0 queued and stepped, -1 slot busy, -5
 * pipe in use */
ORIG(0x0601E7A4) s32 fs_cdq_k3_submit(s32 a, s32 b, s32 c)
{
    s32 cnt[2];
    u8 *st = fs4_cd;

    if (FS4_W(st, 0x328) == 0) {
        if (FS4_W(st, 0x34) == -1) {
            FS4_W(st, 0x34) = a;
            FS4_W(st, 0x328) = 1;
            FS4_W(st, 0x32C) = a;
            FS4_W(st, 0x330) = b;
            FS4_W(st, 0x334) = c;
            fs_cdq_step_k3(cnt);
            return 0;
        }
        return -5;
    }
    return -1;
}

/* frees the pipe (+0x34 back to -1) after CD command BDC0 (p is passed on to it); 0, -7 pipe not taken, -10 the
 * command failed */
ORIG(0x0601E800) s32 fs_pipe_free(void *p)
{
    s32 r;

    if (FS4_W(fs4_cd, 0x34) == -1)
        return -7;
    r = fs_cd_op_BDC0(p);
    FS4_W(fs4_cd, 0x34) = -1;
    if (r == 0) {
        fs_cd_status_save();
        return 0;
    }
    return -10;
}

/* slot 4: drops b..c sectors of partition a; 0 queued and stepped, -1 slot busy, -5 a is the pipe in use */
ORIG(0x0601E848) s32 fs_cdq_k4_submit(s32 a, s32 b, s32 c)
{
    s32 cnt[2];
    u8 *st = fs4_cd;

    if (FS4_W(st, 0x338) == 0) {
        if (FS4_W(st, 0x34) == a)
            return -5;
        FS4_W(st, 0x338) = 1;
        FS4_W(st, 0x33C) = a;
        FS4_W(st, 0x340) = b;
        FS4_W(st, 0x344) = c;
        fs_cdq_step_k4(cnt);
        return 0;
    }
    return -1;
}

/* 1 unless slot 4 is busy with partition a (then 0) */
ORIG(0x0601E89C) s32 fs_cdq_k4_other(s32 a)
{
    if (FS4_W(fs4_cd, 0x338) == 0 || FS4_W(fs4_cd, 0x33C) != a)
        return 1;
    return 0;
}

/* reads the CD block's status into buf (an error recorded as -8 when the abort mark was set, else the status
 * call); reads more if that failed. Then by the flags and the status code in buf[0] & 15: tray open (flag 0x20) or
 * code 6: error -13; code 7: -14; code 10: -16 and the block's end of transfer, settled twice. Returns the flags */
ORIG(0x0601E8C8) u32 fs_cd_status_read(u8 *buf)
{
    u32 flags;
    s32 r;
    u32 w;
    u32 code;

    if (fs4_abort == 1) {
        r = -8;
        fs4_abort = 0;
    } else {
        r = fs_cd_status_get(buf);
    }
    if (r != 0)
        fs_cd_status_more(buf);
    flags = fs_cd_hirq_read();
    w = flags & 0x20;
    if (w == 0) {
        code = *buf & 15;
        if (code == 7) {
            fs4_err = -14;
            return flags;
        }
        if (code > 7) {
            if (code != 10)
                return flags;
            fs4_err = -16;
            fs_cd_xfer_end(&w);
            fs_cd_settle();
            fs_cd_settle();
            return flags;
        }
        if (code != 6)
            return flags;
    }
    fs4_err = -13;
    return flags;
}

/* with lock owner id: reads the status; if no error, runs the CD transfer end on x; returns the error (0) or -9 */
ORIG(0x0601E97C) s32 fs_cdq_op_E97C(s32 x, s32 id)
{
    u8 buf[12];
    s32 r;

    if (FS4_W(fs4_cd, 0x38) == id) {
        fs_cd_status_read(buf);
        r = fs4_err;
        if (r == 0) {
            fs_cd_xfer_end((void *)x);
            r = 0;
        }
    } else {
        r = -9;
    }
    return r;
}

/* slot 5: with filters a and b (both in use) and c, d; 0 queued and stepped, -1 slot busy, -7 a filter not in use */
ORIG(0x0601E9C8) s32 fs_cdq_k5_submit(s32 a, s32 b, s32 c, s32 d)
{
    s32 cnt[1];
    u8 *st = fs4_cd;

    if (FS4_B(st, a + 0x18) == 0 || FS4_B(st, b + 0x18) == 0)
        return -7;
    if (FS4_W(st, 0x348) == 0) {
        FS4_W(st, 0x348) = 1;
        FS4_W(st, 0x34C) = a;
        FS4_W(st, 0x350) = b;
        FS4_W(st, 0x354) = c;
        FS4_W(st, 0x358) = d;
        fs_cdq_step_k5(cnt);
        return 0;
    }
    return -1;
}

/* is slot 5 empty */
ORIG(0x0601EA34) s32 fs_cdq_k5_idle(void)
{
    return FS4_W(fs4_cd, 0x348) == 0;
}

/* CD command B500 on partition i: -6 out of range, -7 not in use, -10 refused; else the status kept, 0 */
ORIG(0x0601EA58) s32 fs_cdq_op_EA58(u32 i)
{
    if (i > 23)
        return -6;
    if (FS4_B(fs4_cd, i) == 0)
        return -7;
    if (fs_cd_op_B500(i) != 0)
        return -10;
    fs_cd_status_save();
    return 0;
}

/* slot 7: a (-1 or a number, taken as 16 bits) and partition b (in use as a partition and a filter) and c; 0
 * queued and stepped, -1 slot busy, -5 b not in use */
ORIG(0x0601EAA0) s32 fs_cdq_k7_submit(s32 a, s32 b, s32 c)
{
    s32 cnt[1];
    u8 *st = fs4_cd;
    u8 v;

    if (st[b + 0x18] == 1 && (v = st[b]) == 1) {
        if (FS4_W(st, 0x360) != 0)
            return -1;
        if (a == -1)
            FS4_W(st, 0x360) = 3;
        else
            FS4_W(st, 0x360) = v;
        st = fs4_cd;
        FS4_H(st, 0x364) = a;
        FS4_H(st, 0x366) = b;
        FS4_W(st, 0x368) = c;
        fs_cdq_step_k7(cnt);
        return 0;
    }
    return -5;
}

/* queues "connect filter f1's true output to partition part and its false output to f2" (0xFF/-2: none) into the
 * list at +0x1E4 (12-byte entries, count +0x1DC, state +0x1E0), then steps it. 0, -6 number out of range, -7 not
 * in use, -8 list full */
ORIG(0x0601EB1C) s32 fs_cdq_conn_set(u32 f1, u32 part, u32 f2)
{
    s32 cnt[1];
    s32 n = FS4_W(fs4_cd, 0x1DC);
    u8 *st;
    u32 v;

    if (!(f1 == 0xFF || f1 == (u32)-2 || f1 <= 23) || part > 23)
        return -6;
    if (!(f2 == 0xFF || f2 == (u32)-2 || f2 <= 23))
        return -6;
    if (!(f1 == 0xFF || f1 == (u32)-2 || FS4_B(fs4_cd, f1 + 0x18) == 1))
        return -7;
    if (!(f2 == 0xFF || f2 == (u32)-2 || FS4_B(fs4_cd, f2 + 0x18) == 1))
        return -7;
    st = fs4_cd;
    v = FS4_B(st, part);
    if (v != 1)
        return -7;
    if (n > 23)
        return -8;
    if (FS4_W(st, 0x1E0) == 0)
        FS4_W(st, 0x1E0) = v;
    st = fs4_cd + n * 12;
    FS4_W(st, 0x1E4) = f1;
    FS4_W(st, 0x1E8) = part;
    FS4_W(st, 0x1EC) = f2;
    FS4_W(fs4_cd, 0x1DC) = FS4_W(fs4_cd, 0x1DC) + 1;
    fs_cdq_step_k6(cnt);
    return 0;
}

/* finds sector fad in the CD block's range (reloading it with a command when outside, waiting for flag 0x200)
 * and fills info for it; sets bit 7 of info[11] when bit 1 is set and bit 0 when it is the range's last sector
 * (with the range's tail flag). 0, -11 on a failure */
ORIG(0x0601EC14) s32 fs_cd_sector_info(s32 fad, u8 *info)
{
    s32 first, n, last;
    u8 *p;

    if (fs_cd_op_FEC8(&first, &n, &last) != 0)
        return -11;
    if (fad < first || first + n <= fad) {
        if (fs_cd_op_FE60(0x17, fad) != 0)
            return -11;
        while (fs_cd_flag_test(0x200) == 0)
            ;
        if (fs_cd_op_FEC8(&first, &n, &last) != 0)
            return -11;
        if (fad < first && first + n <= fad)
            return -11;
    }
    if (fs_cd_op_FF4C(fad, info) != 0)
        return -11;
    p = info + 11;
    if (*p & 2)
        *p = *p | 0x80;
    if (last != 0 && first + n - 1 == fad)
        *p = *p | 1;
    fs_cd_status_save();
    return 0;
}

/* CD command B2D0 (three result words); the third is returned, -10 if it failed */
ORIG(0x0601ECEC) s32 fs_cd_op_ECEC(void)
{
    s32 a, b, c;

    if (((s32 (*)(s32 *, s32 *, s32 *))FN(0x0601B2D0))(&a, &b, &c) != 0)
        return -10;
    fs_cd_status_save();
    return c;
}

/* one pass of the command server: counts the time-out (+0x3C; at its end the slots are reset and 3 is returned),
 * reads the status (error: returns 2), on flag 0x400 clears it and calls the server's function (+0x4C) with +0x50,
 * then steps every slot that is not idle; stops with 1 when a step has taken more than 30 CD commands, with the
 * step's error if negative. Otherwise 1 if any slot made progress (the steps' results added), else 0 */
ORIG(0x0601ED24) u32 fs_cdq_pump(void)
{
    s32 cnt = 0;
    s32 sum = 0;
    s32 left = FS4_W(fs4_cd, 0x3C);
    s32 i;
    u32 r;
    void (*fn)(s32);

    if (left == 0 || (FS4_W(fs4_cd, 0x3C) = left - 1, left - 1 > 0)) {
        fs_cd_status_read(fs4_cd + 0x40);
        r = 2;
        if (fs4_err == 0) {
            if (fs_cd_flag_test(0x400) == 1) {
                fs_cd_hirq_clear(-1025);
                fn = *(void (**)(s32))(fs4_cd + 0x4C);
                if (fn != 0)
                    fn(FS4_W(fs4_cd, 0x50));
            }
            for (i = 0; i < 8; i++) {
                if (fs_cdq_idle(i) == 0) {
                    r = fs_cdq_step(i, &cnt);
                    if ((s32)r < 0)
                        return r;
                    sum = sum + r;
                    if (cnt > 0x1E)
                        return 1;
                }
            }
            r = sum > 0;
        }
    } else {
        fs_cdq_reset();
        r = 3;
    }
    return r;
}

/* is slot kind (0-7) idle (its state word 0; other kinds count as idle) */
ORIG(0x0601EE00) s32 fs_cdq_idle(s32 kind)
{
    s32 v = 0;

    switch (kind) {
    case 0: v = FS4_W(fs4_cd, 0x58); break;
    case 1: v = FS4_W(fs4_cd, 0x304); break;
    case 2: v = FS4_W(fs4_cd, 0x30C); break;
    case 3: v = FS4_W(fs4_cd, 0x328); break;
    case 4: v = FS4_W(fs4_cd, 0x338); break;
    case 5: v = FS4_W(fs4_cd, 0x348); break;
    case 6: v = FS4_W(fs4_cd, 0x1E0); break;
    case 7: v = FS4_W(fs4_cd, 0x360); break;
    }
    return v == 0;
}

/* runs the step of slot kind (0-7) with the command counter cnt; other kinds 0 */
ORIG(0x0601EE8C) s32 fs_cdq_step(u32 kind, s32 *cnt)
{
    switch (kind) {
    case 0: return fs_cdq_step_k0(cnt);
    case 1: return fs_cdq_step_k1(cnt);
    case 2: return fs_cdq_step_k2(cnt);
    case 3: return fs_cdq_step_k3(cnt);
    case 4: return fs_cdq_step_k4(cnt);
    case 5: return fs_cdq_step_k5(cnt);
    case 6: return fs_cdq_step_k6(cnt);
    case 7: return fs_cdq_step_k7(cnt);
    }
    return 0;
}

/* sets the time-out count (+0x3C) */
ORIG(0x0601EF38) void fs_cdq_timeout_set(s32 n)
{
    FS4_W(fs4_cd, 0x3C) = n;
}

/* runs the pump (time-out 0x30000) while it returns 1; the time-out cleared; returns the pump's last result */
ORIG(0x0601EF4C) s32 fs_cdq_wait(void)
{
    s32 r;

    fs_cdq_timeout_set(0x30000);
    do {
        r = fs_cdq_pump();
    } while (r == 1);
    fs_cdq_timeout_set(0);
    return r;
}

/* step of kind 0, the list of queued filter settings: each entry's state (+0x58: 1 first command, 2 second, 3
 * third) run in turn, a command refused stopping the pass; the finished entries are dropped from the list; when
 * flag 0x40 is up and the list is empty the state returns to 0. Returns the entries left */
ORIG(0x0601EF88) s32 fs_cdq_step_k0(s32 *cnt)
{
    s32 i = 0;
    s32 o;
    s32 r;
    s32 v;

    if (0 < FS4_W(fs4_cd, 0x54)) {
        o = 0;
        do {
            if (FS4_W(fs4_cd, 0x58) == 1) {
                r = fs_cd_op_2070C(FS4_B(fs4_cd, o + 0x5C), FS4_B(fs4_cd, o + 0x5D));
                if (r != 0)
                    break;
                fs_cd_status_save();
                *cnt = *cnt + 1;
                FS4_W(fs4_cd, 0x58) = 2;
            }
            if (FS4_W(fs4_cd, 0x58) == 2) {
                r = fs_cd_op_20590(FS4_B(fs4_cd, o + 0x5C), fs4_cd + o + 0x5E);
                if (r != 0)
                    break;
                fs_cd_status_save();
                *cnt = *cnt + 1;
                v = 1;
                if (FS4_W(fs4_cd, o + 0x68) != 0)
                    v = 3;
                FS4_W(fs4_cd, 0x58) = v;
            }
            if (FS4_W(fs4_cd, 0x58) == 3) {
                r = fs_cd_op_204A0(FS4_B(fs4_cd, o + 0x5C), FS4_W(fs4_cd, o + 0x64), FS4_W(fs4_cd, o + 0x68));
                if (r != 0)
                    break;
                fs_cd_status_save();
                *cnt = *cnt + 1;
                FS4_W(fs4_cd, 0x58) = 1;
            }
            o = o + 0x10;
            i = i + 1;
        } while (i < FS4_W(fs4_cd, 0x54));
    }
    if (i < FS4_W(fs4_cd, 0x54)) {
        u8 *dst = fs4_cd;
        u8 *src = dst + i * 16;
        s32 n = 0;

        do {
            i = i + 1;
            n = n + 1;
            FS4_W(dst, 0x5C) = FS4_W(src, 0x5C);
            FS4_W(dst, 0x60) = FS4_W(src, 0x60);
            FS4_W(dst, 0x64) = FS4_W(src, 0x64);
            FS4_W(dst, 0x68) = FS4_W(src, 0x68);
            src = src + 16;
            dst = dst + 16;
        } while (i < FS4_W(fs4_cd, 0x54));
        FS4_W(fs4_cd, 0x54) = n;
    } else {
        FS4_W(fs4_cd, 0x54) = 0;
    }
    if (fs_cd_flag_test(0x40) != 0 && FS4_W(fs4_cd, 0x54) == 0)
        FS4_W(fs4_cd, 0x58) = 0;
    return FS4_W(fs4_cd, 0x54);
}

/* step of kind 1 (state +0x304): 1 -> command 2096C on +0x308 (state 2 if accepted), 2 -> back to 0 on flag 0x40;
 * returns the state */
ORIG(0x0601F130) s32 fs_cdq_step_k1(s32 *cnt)
{
    s32 r;

    if (FS4_W(fs4_cd, 0x304) == 1) {
        r = fs_cd_op_2096C(FS4_W(fs4_cd, 0x308));
        *cnt = *cnt + 1;
        if (r == 0)
            FS4_W(fs4_cd, 0x304) = 2;
        fs_cd_status_save();
    }
    if (FS4_W(fs4_cd, 0x304) == 2 && fs_cd_flag_test(0x40) != 0)
        FS4_W(fs4_cd, 0x304) = 0;
    return FS4_W(fs4_cd, 0x304);
}

/* step of kind 2 (the sectors request, state +0x30C): 1 -> asks (B354) for the partition's size, cuts it to what
 * was asked and stores it through the pointer at +0x320; no second pointer, or nothing: done; else state 2; 2 ->
 * takes the pipe (+0x34) and starts the read (B3C8), state 3; 3 -> ends it (B448), stores the words read * 2
 * through the pointer at +0x324, frees the pipe, done. Returns 0 done, 1 more to do, 2 waiting for the pipe */
ORIG(0x0601F1BC) s32 fs_cdq_step_k2(s32 *cnt)
{
    s32 have, got;
    u8 *st;
    s32 r;

    if (FS4_W(fs4_cd, 0x30C) == 1) {
        fs_cd_op_B354(FS4_W(fs4_cd, 0x310), &have);
        fs_cd_status_save();
        *cnt = *cnt + 1;
        st = fs4_cd;
        have = have - FS4_W(st, 0x314);
        if (FS4_W(st, 0x318) < have)
            have = FS4_W(st, 0x318);
        **(s32 **)(st + 0x320) = have;
        st = fs4_cd;
        if (FS4_W(st, 0x324) == 0) {
            FS4_W(st, 0x30C) = 0;
            return 0;
        }
        if (have < 1) {
            FS4_W(st, 0x30C) = 0;
            **(s32 **)(st + 0x324) = 0;
            return 0;
        }
        FS4_W(st, 0x30C) = 2;
    }
    st = fs4_cd;
    if (FS4_W(st, 0x30C) == 2) {
        if (FS4_W(st, 0x34) == -1) {
            FS4_W(st, 0x34) = FS4_W(st, 0x310);
            r = fs_cd_op_B3C8(FS4_W(st, 0x310), FS4_W(st, 0x314), **(s32 **)(st + 0x320));
            if (r == 0) {
                fs_cd_status_save();
                *cnt = *cnt + 1;
                FS4_W(st, 0x30C) = 3;
                goto third;
            }
        }
        return 2;
    }
third:
    st = fs4_cd;
    if (FS4_W(st, 0x30C) == 3) {
        r = fs_cd_op_B448(&got);
        if (r == 0) {
            fs_cd_status_save();
            *cnt = *cnt + 1;
            st = fs4_cd;
            FS4_W(st, 0x30C) = 0;
            **(s32 **)(st + 0x324) = got * 2;
            FS4_W(st, 0x34) = -1;
            return 0;
        }
        return 1;
    }
    return 1;
}

/* step of kind 3 (state +0x328): 1 -> command 20118 on +0x32C..0x334 (refused: 1), state 2; 2 -> command BD38 (0
 * done: state 0). Returns 0 when finished, else 1 */
ORIG(0x0601F30C) s32 fs_cdq_step_k3(s32 *cnt)
{
    s32 r;
    u8 *st = fs4_cd;

    if (FS4_W(st, 0x328) == 1) {
        r = fs_cd_op_20118(FS4_W(st, 0x32C), FS4_W(st, 0x330), FS4_W(st, 0x334));
        if (r != 0)
            return 1;
        fs_cd_status_save();
        *cnt = *cnt + 1;
        FS4_W(fs4_cd, 0x328) = 2;
    }
    if (FS4_W(fs4_cd, 0x328) == 2) {
        if (fs_cd_op_BD38(0) == 0) {
            FS4_W(fs4_cd, 0x328) = 0;
            return 0;
        }
        return 1;
    }
    return 1;
}

/* step of kind 4 (drop sectors, state +0x338): 1 -> with the range whole (+0x340 0, +0x344 -1) the partition is
 * emptied (command 20900, state 4); else a bounded drop: state 2 (nothing to do: the step ends); 2 -> command
 * 2019C on the three words, state 3; 3/4 -> done when flag 0x80/0x40 rises (then the state resets with the
 * pump's "done" mark -9 to the flags). Returns whether the slot goes on */
ORIG(0x0601F3AC) s32 fs_cdq_step_k4(s32 *cnt)
{
    s32 ok = 1;
    s32 r;
    u8 *st = fs4_cd;

    if (FS4_W(st, 0x338) == 1) {
        if (FS4_W(st, 0x340) == 0 && FS4_W(st, 0x344) == -1) {
            r = fs_cd_op_20900(0, FS4_W(st, 0x33C));
            if (r != 0)
                return 1;
            fs_cd_status_save();
            *cnt = *cnt + 1;
            FS4_W(fs4_cd, 0x338) = 4;
        } else if (FS4_W(fs4_cd, 0x344) == 0) {
            ok = 0;
        } else {
            FS4_W(fs4_cd, 0x338) = 2;
        }
    }
    st = fs4_cd;
    if (FS4_W(st, 0x338) == 2) {
        r = fs_cd_op_2019C(FS4_W(st, 0x33C), FS4_W(st, 0x340), FS4_W(st, 0x344));
        *cnt = *cnt + 1;
        if (r == 0) {
            FS4_W(st, 0x338) = 3;
            fs_cd_status_save();
        }
    }
    if (FS4_W(fs4_cd, 0x338) == 3 && fs_cd_flag_test(0x80) != 0)
        ok = 0;
    if (FS4_W(fs4_cd, 0x338) == 4 && fs_cd_flag_test(0x40) != 0)
        ok = 0;
    if (!ok) {
        fs_cd_hirq_clear(-9);
        FS4_W(fs4_cd, 0x338) = 0;
    }
    return ok;
}
