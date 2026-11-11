/* 1ST (S3 V1.001): the file-system library, part 5 (0x0601F4DC-0x06020D3B): the end of the library. Three sets of
 * functions:
 *   - the job steppers on the library's second work area (the pointer at 0x06029DA4, not FS_WORK): a sector move
 *     (state at +0x348), a directory read (+0x360), a queue of filter connections (+0x1DC.., 12 bytes an entry),
 *     and their helpers (flag tests, the status copy, the interrupt-level save/restore);
 *   - the CD block's command senders (0x0601FDF8-0x06020A2C): each builds the 8-byte command (byte 0 the command
 *     number, then its parameters), has 0x0601FB6C / 0x0601FB30 send it and wait for the flag its group ends with
 *     (0x200 file system, 0x40 selector, 0x80 host I/O, 0x100 copy), and the getters unpack the 8-byte response;
 *   - the end of the library: a word fill (0x06020A90), the sound CPU's reset (0x06020AAC), the system re-init
 *     (0x06020B18) and the once-only start (0x06020D14).
 * 0x0601FDCC / 0x0601FDDC move the status register: one instruction of inline asm each, as 1st.c's and 1st_cd.c's.
 * 0x06020C6C is the compiler's variable-left-shift helper (a jump table by r5; used by the X files): it lies inside
 * 0x06020B18's slot, so it gets an ENTRY mark here and stays the original's code.
 * Names are ours (fs_). Included at the end of 1st.c. */
#include "sf3.h"
#include "1st_cdfs.h"

ENTRY(0x06020C6C)

/* the second work area (a pointer at 0x06029DA4) and its fields, as used here */
#define FS5_W          ((u8 *)(*(u32 *)0x06029DA4))
#define FS5_S32(o)     (*(s32 *)(FS5_W + (o)))
#define FS5_U32(o)     (*(u32 *)(FS5_W + (o)))
#define FS5_U16(o)     (*(u16 *)(FS5_W + (o)))
#define FS5_S16(o)     (*(s16 *)(FS5_W + (o)))
#define FS5_U8(o)      (*(u8 *)(FS5_W + (o)))
/* +0x00..0x16 and +0x18..0x2E bytes (cleared), +0x30/+0x34/+0x38/+0x3C words, +0x40 byte: the CD status's first
 * byte, +0x4C/+0x50 a pair set by fs_pair_set, +0x54/+0x58 words (cleared), +0x1DC count of queued filter
 * connections, +0x1E0 flag, +0x1E4/+0x1E8/+0x1EC the first entry (selector, true output, false output; -2: none),
 * +0x304 +0x30C +0x328 +0x338 words (cleared), +0x348 sector-move state (+0x34C selector, +0x350 source selector,
 * +0x354 position, +0x358 count, +0x35C saved filter mode), +0x360 directory-read state (+0x364 s16 file id, +0x366
 * s16 directory selector, +0x368 pointer to a word that gets the result: -1 on a failure, the sector count when done) */
#define FS5_ERR_FLAG   (*(u32 *)0x06029DA0)            /* non-zero: the library has an error pending */
#define FS5_STATUS     0x060239F4                      /* the last status words (3), kept by fs_cmd_exec_keep */
#define FS5_ONCE       (*(u32 *)0x06023A00)            /* 0x06020D14 has run */

/* calls into the CD access library and the rest of the file system, by address */
#define fs_hirq_read       CALLF(FN(0x06019304), u32, (void))                       /* the interrupt flags */
#define fs_hirq_ack        CALLF(FN(0x06019320), void, (u32))                       /* clears the flags written as 0 */
#define fs_hirq_arm        CALLF(FN(0x060193C4), void, (u32))                       /* arms a command-end flag */
#define fs_cd_file_info    CALLF(FN(0x0601944C), s32, (u32, u32))
#define fs_cd_exec         CALLF(FN(0x060194E4), s32, (u32, void *, void *))        /* a command in, the response out */
#define fs_cd_status       CALLF(FN(0x0601B940), void, (u32 *))                     /* status, 12 bytes */
#define fs_cd_status_cur   CALLF(FN(0x0601E8C8), void, (u32 *))                     /* status, 12 bytes */
#define fs5c_cmd_dir_change CALLF(FN(0x0601FDF8), s32, (u32, u32))
#define fs5c_cmd_dir_read CALLF(FN(0x0601FE60), s32, (u32, u32))
#define fs5c_cmd_dir_scope CALLF(FN(0x0601FEC8), s32, (u32 *, u32 *, u32 *))
#define fs5c_cmd_filter_conn CALLF(FN(0x060207EC), s32, (u32, u32, u32, u32))
#define fs5c_cmd_filter_mode_set CALLF(FN(0x0602070C), s32, (u32, u32))
#define fs5c_cmd_filter_mode_get CALLF(FN(0x06020778), s32, (u32, u32 *))
#define fs5c_cmd_sector_move CALLF(FN(0x060203A8), s32, (u32, u32, u32, u32))
#define fs5c_status_save CALLF(FN(0x0601FA18), void, (void))
#define fs5c_hirq_test CALLF(FN(0x0601F974), s32, (u32))
#define fs5c_subq_pending CALLF(FN(0x0601FA60), s32, (void))
#define fs5c_subq_ack CALLF(FN(0x0601FA84), void, (void))
#define fs5c_cmd_run CALLF(FN(0x0601FB6C), s32, (u32, void *))
#define fs5c_cmd_run_resp CALLF(FN(0x0601FB30), s32, (u32, void *, void *))
#define fs5c_cmd_exec_keep CALLF(FN(0x0601FBA8), s32, (u32, void *, void *, s32))
#define fs5c_resp_unpack CALLF(FN(0x0601FCA4), void, (u8 *, u8 *))
#define fs5c_irq_level_get CALLF(FN(0x0601FD48), u32, (void))
#define fs5c_irq_level_set CALLF(FN(0x0601FD80), void, (u32))
#define fs5c_sr_set CALLF(FN(0x0601FDCC), void, (u32))
#define fs5c_sr_get CALLF(FN(0x0601FDDC), u32, (void))
#define fs5c_fill_words CALLF(FN(0x06020A90), void, (u32, u32, u32))
#define fs5c_sound_reset CALLF(FN(0x06020AAC), void, (void))
#define fs5c_noop2 CALLF(FN(0x06020D08), void, (void))
#define fs5_sgl_cmd        CALLF(FN(0x06004EA0), s32, (s32, s32))                   /* SGL: a system command */
#define fs5_sgl_synch      CALLF(FN(0x0600E722), void, (void))                      /* SGL: the frame's synch */

/* one CD command: an 8-byte buffer (two words, zero), its byte 0 the command number; getters read the 8-byte
 * response from rs */
#define FS5_CMD(op)    u32 cw[2]; u8 *c = (u8 *)cw; cw[0] = 0; cw[1] = 0; c[0] = (op)
#define FS5_RESP       u32 rs[2]; u8 *r = (u8 *)rs

/* one step of the sector-move job (state at +0x348, 0 idle): saves the selector's filter mode, sets it to 0, moves
 * the sectors (waits for the copy-done flag 0x100), sets the saved mode back, waits for the selector flag 0x40.
 * *n counts the commands sent. Returns 1 when a command could not be sent, else the state */
ORIG(0x0601F4DC) s32 fs_sector_move_step(s32 *n)
{
    if (FS5_S32(0x348) == 1) {
        fs5c_cmd_filter_mode_get(FS5_U32(0x34C), (u32 *)(FS5_W + 0x35C));
        *n = *n + 1;
        fs5c_status_save();
        if (fs5c_cmd_filter_mode_set(FS5_U32(0x34C), 0))
            return 1;
        fs5c_status_save();
        *n = *n + 1;
        FS5_S32(0x348) = 2;
    }
    if (FS5_S32(0x348) == 2) {
        if (fs5c_cmd_sector_move(FS5_U32(0x350), FS5_U32(0x354), FS5_U32(0x358), FS5_U32(0x34C)))
            return 1;
        fs5c_status_save();
        *n = *n + 1;
        FS5_S32(0x348) = 3;
    }
    if (FS5_S32(0x348) == 3 && fs5c_hirq_test(0x100))
        FS5_S32(0x348) = 4;
    if (FS5_S32(0x348) == 4) {
        if (fs5c_cmd_filter_mode_set(FS5_U32(0x34C), FS5_U32(0x35C)))
            return 1;
        *n = *n + 1;
        FS5_S32(0x348) = 5;
    }
    if (FS5_S32(0x348) == 5 && fs5c_hirq_test(0x40) == 1)
        FS5_S32(0x348) = 0;
    return FS5_S32(0x348);
}

/* one step of the directory-read job (state at +0x360, 0 idle): reads the directory scope; when the wanted file id
 * (+0x364) is outside it, reads the directory (command 0x17 with the id) and waits for the file-system flag 0x200;
 * changes the directory (+0x366, +0x364) once the CD status shows no error, waits again, reads the scope and
 * stores the sector count through +0x368. A failure stores -1 through +0x368, ends the job and returns -11. *n counts
 * commands sent; returns 1 when the change could not be sent, else the state (or the pending error word) */
ORIG(0x0601F640) s32 fs_dir_read_step(s32 *n)
{
    s32 a, b, c, s;
    u32 sb[3];

    if (FS5_S32(0x360) == 1) {
        if (fs5c_cmd_dir_scope((u32 *)&a, (u32 *)&b, (u32 *)&c))
            goto fail;
        *n = *n + 1;
        s = FS5_S16(0x364);
        if (FS5_U16(0x364) > 1 && !(a <= s && s < a + b)) {
            if (fs5c_cmd_dir_read(0x17, FS5_S16(0x364)))
                goto fail;
            *n = *n + 1;
            FS5_S32(0x360) = 2;
        } else
            FS5_S32(0x360) = 3;
    }
    if (FS5_S32(0x360) == 2 && fs5c_hirq_test(0x200)) {
        if (fs5c_cmd_dir_scope((u32 *)&a, (u32 *)&b, (u32 *)&c))
            goto fail;
        s = FS5_S16(0x364);
        if (s >= a || a + b > s)
            FS5_S32(0x360) = 3;
        else
            goto fail;
    }
    if (FS5_S32(0x360) == 3) {
        fs_cd_status_cur(sb);
        if (FS5_ERR_FLAG != 0)
            return FS5_ERR_FLAG;
        if (fs5c_cmd_dir_change(FS5_S16(0x366), FS5_S16(0x364)))
            return 1;
        fs5c_status_save();
        *n = *n + 1;
        FS5_S32(0x360) = 4;
    }
    if (FS5_S32(0x360) == 4 && fs5c_hirq_test(0x200)) {
        FS5_S32(0x360) = 0;
        if (fs5c_cmd_dir_scope((u32 *)&a, (u32 *)&b, (u32 *)&c))
            goto fail;
        **(s32 **)(FS5_W + 0x368) = b;
    }
    return FS5_S32(0x360);
fail:
    FS5_S32(0x360) = 0;
    **(s32 **)(FS5_W + 0x368) = -1;
    return -11;
}

/* one step of the filter-connection queue (+0x1DC entries of 12 bytes from +0x1E4: selector, true output, false
 * output, -2 meaning none): sends each (command 0x46; flag bit 0 true output used, bit 1 false output used; a
 * missing output is sent as 0xFF), stopping at the first that is refused; the sent ones leave the queue (the rest
 * move to the front); once the selector flag 0x40 is up and the queue is empty the +0x1E0 flag clears. *n counts
 * commands sent; returns the entries left */
ORIG(0x0601F83C) s32 fs_filter_queue_step(s32 *n)
{
    s32 i = 0, j, k, cnt, off;
    u32 flags, t, f;
    u8 *w;

    if (FS5_S32(0x1DC) > 0) {
        off = 0;
        do {
            t = FS5_U32(0x1E8 + off);
            if (t == (u32)-2) {
                flags = 0;
                t = 0xFF;
            } else
                flags = 1;
            f = FS5_U32(0x1EC + off);
            if (f == (u32)-2)
                f = 0xFF;
            else
                flags |= 2;
            if (fs5c_cmd_filter_conn(FS5_U32(0x1E4 + off), flags, t, f))
                break;
            fs5c_status_save();
            off += 12;
            i++;
            *n = *n + 1;
        } while (i < FS5_S32(0x1DC));
    }
    w = FS5_W;
    if (i < *(s32 *)(w + 0x1DC)) {
        j = 0;
        k = i * 12;
        do {
            i++;
            j++;
            *(u32 *)(w + 0x1E4 + j * 12 - 12) = *(u32 *)(w + 0x1E4 + k);
            *(u32 *)(w + 0x1E8 + j * 12 - 12) = *(u32 *)(w + 0x1E8 + k);
            *(u32 *)(w + 0x1EC + j * 12 - 12) = *(u32 *)(w + 0x1EC + k);
            k += 12;
            cnt = *(s32 *)(w + 0x1DC);
        } while (i < cnt);
        FS5_S32(0x1DC) = j;
    } else
        *(s32 *)(w + 0x1DC) = 0;
    if (fs5c_hirq_test(0x40) && FS5_S32(0x1DC) == 0)
        FS5_S32(0x1E0) = 0;
    return FS5_S32(0x1DC);
}

/* whether any of the interrupt flags in mask is up (1) or none (0) */
ORIG(0x0601F974) s32 fs_hirq_test(u32 mask)
{
    return (mask & fs_hirq_read()) != 0;
}

/* clears the second work area's job state: 23 + 23 bytes, the words at +0x30 (0), +0x34 and +0x38 (-1), +0x3C (0),
 * +0x4C..+0x58, and the job states / counters (+0x304, +0x30C, +0x328, +0x338, +0x348, +0x360, +0x1DC, +0x1E0) */
ORIG(0x0601F998) void fs_job_state_clear(void)
{
    s32 i;
    u8 *w;

    for (i = 0; i < 23; i++) {
        FS5_U8(i) = 0;
        FS5_U8(i + 0x18) = 0;
    }
    w = FS5_W;
    *(s32 *)(w + 0x30) = 0;
    *(s32 *)(w + 0x34) = -1;
    *(s32 *)(w + 0x38) = -1;
    *(s32 *)(w + 0x3C) = 0;
    *(s32 *)(w + 0x4C) = 0;
    *(s32 *)(w + 0x50) = 0;
    *(s32 *)(w + 0x54) = 0;
    *(s32 *)(w + 0x58) = 0;
    *(s32 *)(w + 0x304) = 0;
    *(s32 *)(w + 0x30C) = 0;
    *(s32 *)(w + 0x328) = 0;
    *(s32 *)(w + 0x338) = 0;
    *(s32 *)(w + 0x348) = 0;
    *(s32 *)(w + 0x360) = 0;
    *(s32 *)(w + 0x1DC) = 0;
    *(s32 *)(w + 0x1E0) = 0;
}

/* the CD status read into the work area's +0x40 byte (its first byte) */
ORIG(0x0601FA18) void fs_status_save(void)
{
    u32 st[3];

    fs_cd_status(st);
    FS5_U8(0x40) = *(u8 *)st;
}

/* stores two words at +0x4C and +0x50 */
ORIG(0x0601FA44) void fs_pair_set(u32 a, u32 b)
{
    FS5_U32(0x4C) = a;
    FS5_U32(0x50) = b;
}

/* 1 when the subcode-Q flag (0x400) is up */
ORIG(0x0601FA60) s32 fs_subq_pending(void)
{
    return (fs_hirq_read() & 0x400) != 0;
}

/* clears the subcode-Q flag */
ORIG(0x0601FA84) void fs_subq_ack(void)
{
    fs_hirq_ack(0xFFFFFBFF);
}

/* waits (at most 0x5F34 polls) for the subcode-Q flag and clears it: 0 when it came, 1 on a time-out */
ORIG(0x0601FAA0) s32 fs_subq_wait(void)
{
    s32 i = 0;

    do {
        s32 r = fs5c_subq_pending();
        i++;
        if (r == 1) {
            fs5c_subq_ack();
            return 0;
        }
    } while (i <= 0x5F33);
    return 1;
}

/* polls the CD status until its low nibble is 1 or 2, an error is pending, or 0x69CB5 polls have gone */
ORIG(0x0601FAE4) void fs_idle_wait(void)
{
    s32 i = 0;
    u32 st[3];

    for (;;) {
        fs_cd_status_cur(st);
        if ((u8)((*(u8 *)st & 15) - 1) < 2)
            return;
        i++;
        if (FS5_ERR_FLAG != 0)
            return;
        if (i > 0x69CB4)
            return;
    }
}

/* sends a command, waits for flag mask, answer in resp (only its first byte is kept as the last status) */
ORIG(0x0601FB30) s32 fs_cmd_run_resp(u32 mask, void *cmd, void *resp)
{
    return fs5c_cmd_exec_keep(mask, cmd, resp, 0);
}

/* sends a command, waits for flag mask; the whole response kept as the last status */
ORIG(0x0601FB6C) s32 fs_cmd_run(u32 mask, void *cmd)
{
    u32 rs[2];

    return fs5c_cmd_exec_keep(mask, cmd, rs, 1);
}

/* the command executor: runs the command; on success, with the interrupt level raised to 15, the response's first
 * byte (full == 0) or all of it (unpacked by fs_resp_unpack) becomes the last status at 0x060239F4 */
ORIG(0x0601FBA8) s32 fs_cmd_exec_keep(u32 mask, void *cmd, void *resp, s32 full)
{
    s32 ret;
    u32 lvl;
    u8 *dst;

    ret = fs_cd_exec(mask, cmd, resp);
    if (ret)
        return ret;
    lvl = fs5c_irq_level_get();
    fs5c_irq_level_set(15);
    dst = (u8 *)FS5_STATUS;
    if (full)
        fs5c_resp_unpack((u8 *)resp, dst);
    else
        *dst = *(u8 *)resp;
    fs5c_irq_level_set(lvl);
    return ret;
}

/* the last status (3 words at 0x060239F4) copied out with the interrupt level raised; returns 0 */
ORIG(0x0601FC40) s32 fs_status_get(u32 *out)
{
    u32 lvl;
    u32 *src;

    lvl = fs5c_irq_level_get();
    fs5c_irq_level_set(15);
    src = (u32 *)FS5_STATUS;
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    fs5c_irq_level_set(lvl);
    return 0;
}

/* an 8-byte response unpacked into 12 bytes: byte 0 to +0, bytes 1-4 to +4..+7, bytes 4-7's low 24 bits to the word +8 */
ORIG(0x0601FCA4) void fs_resp_unpack(u8 *src, u8 *dst)
{
    dst[0] = src[0];
    dst[4] = src[1];
    dst[5] = src[2];
    dst[6] = src[3];
    dst[7] = src[4];
    *(u32 *)(dst + 8) = *(u32 *)(src + 4) & 0xFFFFFF;
}

/* a busy loop of n counts down (the counter in memory) */
ORIG(0x0601FD14) void fs_delay(s32 n)
{
    volatile s32 i = n;

    while (i > 0)
        i--;
}

/* the status register's interrupt mask (bits 4-7) as 0-15 */
ORIG(0x0601FD48) u32 fs_irq_level_get(void)
{
    return (fs5c_sr_get() & 0xF0) >> 4;
}

/* sets the status register's interrupt mask to level (bits 4-7) */
ORIG(0x0601FD80) void fs_irq_level_set(u32 level)
{
    u32 sr = fs5c_sr_get();

    sr &= 0xFFFFFF0F;
    fs5c_sr_set((level << 4) | sr);
}

/* the status register (one instruction each: no C form; as 1st.c's frame wait and 1st_cd.c) */
ORIG(0x0601FDCC) void fs_sr_set(u32 sr)
{
    __asm__ volatile("ldc %0,sr" : : "r"(sr) : "memory");
}

ORIG(0x0601FDDC) u32 fs_sr_get(void)
{
    u32 sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

/* ---- the CD block's command senders. Each: the 8-byte command, then 0x0601FB6C (the wait flag 0x200 file system,
 * 0x40 selector, 0x80 host I/O, 0x100 copy) or 0x0601FB30 for the getters. ---- */

/* change directory (0x70): selector p1, file id p2 (the id's top byte is overwritten by the selector) */
ORIG(0x0601FDF8) s32 fs_cmd_dir_change(u32 p1, u32 p2)
{
    FS5_CMD(0x70);

    cw[1] = p2;
    c[4] = p1;
    return fs5c_cmd_run(0x200, c);
}

/* read directory (0x71): selector p1, file id p2 */
ORIG(0x0601FE60) s32 fs_cmd_dir_read(u32 p1, u32 p2)
{
    FS5_CMD(0x71);

    cw[1] = p2;
    c[4] = p1;
    return fs5c_cmd_run(0x200, c);
}

/* the directory scope (0x72): the first file id to *p1 (24 bits), the entry count to *p2 (16 bits), the entries
 * to *p3 (8 bits); returns the command's result */
ORIG(0x0601FEC8) s32 fs_cmd_dir_scope(u32 *p1, u32 *p2, u32 *p3)
{
    FS5_CMD(0x72);
    FS5_RESP;
    s32 ret;

    ret = fs5c_cmd_run_resp(0, c, rs);
    *p2 = *(u16 *)(r + 2);
    *p3 = r[4];
    *p1 = *(u32 *)(r + 4) & 0xFFFFFF;
    return ret;
}

/* file info (0x73) for file id p1: on success hands the first word of the response (24 bits) and p2 on to
 * 0x0601944C */
ORIG(0x0601FF4C) s32 fs_cmd_file_info(u32 p1, u32 p2)
{
    FS5_CMD(0x73);
    FS5_RESP;
    s32 ret;

    cw[1] = p1;
    c[4] = 0;
    ret = fs5c_cmd_run_resp(0, c, rs);
    if (ret)
        return ret;
    return fs_cd_file_info(rs[0] & 0xFFFFFF, p2);
}

/* read file (0x74): selector p1, file id p2; p3's low 3 bytes are the command's bytes 1-3 */
ORIG(0x0601FFE0) s32 fs_cmd_file_read(u32 p1, u32 p2, u32 p3)
{
    u32 cw[2];
    u8 *c = (u8 *)cw;

    cw[0] = 0;
    cw[1] = 0;
    cw[0] = p3;
    c[0] = 0x74;
    cw[1] = p2;
    c[4] = p1;
    return fs5c_cmd_run(0x200, c);
}

/* abort file (0x75): arms the file-system flag, then sends */
ORIG(0x06020050) s32 fs_cmd_file_abort(void)
{
    FS5_CMD(0x75);

    fs_hirq_arm(0x200);
    return fs5c_cmd_run(0x200, c);
}

/* set sector length (0x60): p1, p2 are bytes 1 and 2 */
ORIG(0x060200AC) s32 fs_cmd_sector_len_set(u32 p1, u32 p2)
{
    FS5_CMD(0x60);

    c[1] = p1;
    c[2] = p2;
    return fs5c_cmd_run(0x40, c);
}

/* get sector data (0x61): p2 the half-word at +2, p1 the byte at +4, p3 the half-word at +6 */
ORIG(0x06020118) s32 fs_cmd_sector_get(u32 p1, u32 p2, u32 p3)
{
    FS5_CMD(0x61);

    *(u16 *)(c + 2) = p2;
    c[4] = p1;
    *(u16 *)(c + 6) = p3;
    return fs5c_cmd_run(0x80, c);
}

/* delete sector data (0x62): same layout */
ORIG(0x0602019C) s32 fs_cmd_sector_delete(u32 p1, u32 p2, u32 p3)
{
    FS5_CMD(0x62);

    *(u16 *)(c + 2) = p2;
    c[4] = p1;
    *(u16 *)(c + 6) = p3;
    return fs5c_cmd_run(0x80, c);
}

/* get then delete sector data (0x63): same layout */
ORIG(0x06020220) s32 fs_cmd_sector_take(u32 p1, u32 p2, u32 p3)
{
    FS5_CMD(0x63);

    *(u16 *)(c + 2) = p2;
    c[4] = p1;
    *(u16 *)(c + 6) = p3;
    return fs5c_cmd_run(0x80, c);
}

/* put sector data (0x64): p1 the byte at +4, p2 the half-word at +6 */
ORIG(0x060202A4) s32 fs_cmd_sector_put(u32 p1, u32 p2)
{
    FS5_CMD(0x64);

    c[4] = p1;
    *(u16 *)(c + 6) = p2;
    return fs5c_cmd_run(0x80, c);
}

/* copy sector data (0x65): p4 the byte at +1, p2 the half-word at +2, p1 the byte at +4, p3 the half-word at +6;
 * waits for the copy flag 0x100 */
ORIG(0x06020314) s32 fs_cmd_sector_copy(u32 p1, u32 p2, u32 p3, u32 p4)
{
    FS5_CMD(0x65);

    c[1] = p4;
    *(u16 *)(c + 2) = p2;
    c[4] = p1;
    *(u16 *)(c + 6) = p3;
    return fs5c_cmd_run(0x100, c);
}

/* move sector data (0x66): same layout as the copy */
ORIG(0x060203A8) s32 fs_cmd_sector_move(u32 p1, u32 p2, u32 p3, u32 p4)
{
    FS5_CMD(0x66);

    c[1] = p4;
    *(u16 *)(c + 2) = p2;
    c[4] = p1;
    *(u16 *)(c + 6) = p3;
    return fs5c_cmd_run(0x100, c);
}

/* get copy error (0x67): the response's byte 1 to *p1 */
ORIG(0x0602043C) s32 fs_cmd_copy_error(u32 *p1)
{
    FS5_CMD(0x67);
    FS5_RESP;
    s32 ret;

    ret = fs5c_cmd_run_resp(0, c, rs);
    *p1 = r[1];
    return ret;
}

/* set filter range (0x40): p1 selector (byte 4), p2's low 3 bytes the first sector (bytes 1-3), p3 the count (bytes 4-7 with p1 on top) */
ORIG(0x060204A0) s32 fs_cmd_filter_range_set(u32 p1, u32 p2, u32 p3)
{
    u32 cw[2];
    u8 *c = (u8 *)cw;

    cw[0] = 0;
    cw[1] = 0;
    cw[0] = p2;
    c[0] = 0x40;
    cw[1] = p3;
    c[4] = p1;
    return fs5c_cmd_run(0x40, c);
}

/* get filter range (0x41) for selector p1: the first sector (24 bits) to *p2, the count (24 bits) to *p3 */
ORIG(0x0602050C) s32 fs_cmd_filter_range_get(u32 p1, u32 *p2, u32 *p3)
{
    FS5_CMD(0x41);
    FS5_RESP;
    s32 ret;

    c[4] = p1;
    ret = fs5c_cmd_run_resp(0, c, rs);
    *p2 = rs[0] & 0xFFFFFF;
    *p3 = rs[1] & 0xFFFFFF;
    return ret;
}

/* set subheader conditions (0x42) for selector p1 from six bytes at p2 */
ORIG(0x06020590) s32 fs_cmd_filter_sub_set(u32 p1, const u8 *p2)
{
    FS5_CMD(0x42);

    c[1] = p2[1];
    c[2] = p2[2];
    c[3] = p2[4];
    c[4] = p1;
    c[5] = p2[0];
    c[6] = p2[3];
    c[7] = p2[5];
    return fs5c_cmd_run(0x40, c);
}

/* get subheader conditions (0x43) for selector p1 into six bytes at p2 */
ORIG(0x06020648) s32 fs_cmd_filter_sub_get(u32 p1, u8 *p2)
{
    FS5_CMD(0x43);
    FS5_RESP;
    s32 ret;

    c[4] = p1;
    ret = fs5c_cmd_run_resp(0, c, rs);
    p2[1] = r[1];
    p2[2] = r[2];
    p2[4] = r[3];
    p2[0] = r[5];
    p2[3] = r[6];
    p2[5] = r[7];
    return ret;
}

/* set filter mode (0x44): selector p1 (byte 4), mode p2 (byte 1) */
ORIG(0x0602070C) s32 fs_cmd_filter_mode_set(u32 p1, u32 p2)
{
    FS5_CMD(0x44);

    c[1] = p2;
    c[4] = p1;
    return fs5c_cmd_run(0x40, c);
}

/* get filter mode (0x45) for selector p1: the response's byte 1 to *p2 */
ORIG(0x06020778) s32 fs_cmd_filter_mode_get(u32 p1, u32 *p2)
{
    FS5_CMD(0x45);
    FS5_RESP;
    s32 ret;

    c[4] = p1;
    ret = fs5c_cmd_run_resp(0, c, rs);
    *p2 = r[1];
    return ret;
}

/* set filter connection (0x46): selector p1 (byte 4), flags p2 (byte 1), true output p3 (byte 2), false output p4 (byte 3) */
ORIG(0x060207EC) s32 fs_cmd_filter_conn(u32 p1, u32 p2, u32 p3, u32 p4)
{
    FS5_CMD(0x46);

    c[1] = p2;
    c[2] = p3;
    c[3] = p4;
    c[4] = p1;
    return fs5c_cmd_run(0x40, c);
}

/* get filter connection (0x47) for selector p1: the response's bytes 2 and 3 to *p2 and *p3 */
ORIG(0x0602087C) s32 fs_cmd_filter_conn_get(u32 p1, u32 *p2, u32 *p3)
{
    FS5_CMD(0x47);
    FS5_RESP;
    s32 ret;

    c[4] = p1;
    ret = fs5c_cmd_run_resp(0, c, rs);
    *p2 = r[2];
    *p3 = r[3];
    return ret;
}

/* reset selector (0x48): p1 byte 1, p2 byte 4 */
ORIG(0x06020900) s32 fs_cmd_selector_reset(u32 p1, u32 p2)
{
    FS5_CMD(0x48);

    c[1] = p1;
    c[4] = p2;
    return fs5c_cmd_run(0x40, c);
}

/* set the CD device's connection (0x30): selector p1 (byte 4) */
ORIG(0x0602096C) s32 fs_cmd_cd_conn_set(u32 p1)
{
    FS5_CMD(0x30);

    c[4] = p1;
    return fs5c_cmd_run(0x40, c);
}

/* get the CD device's connection (0x31): the response's byte 4 to *p1 */
ORIG(0x060209C8) s32 fs_cmd_cd_conn_get(u32 *p1)
{
    FS5_CMD(0x31);
    FS5_RESP;
    s32 ret;

    ret = fs5c_cmd_run_resp(0, c, rs);
    *p1 = r[4];
    return ret;
}

/* get the last buffer destination (0x32): the response's byte 4 to *p1 */
ORIG(0x06020A2C) s32 fs_cmd_last_dest_get(u32 *p1)
{
    FS5_CMD(0x32);
    FS5_RESP;
    s32 ret;

    ret = fs5c_cmd_run_resp(0, c, rs);
    *p1 = r[4];
    return ret;
}

/* fills words from p1 & p3 on: while the offset (p1 & p3) is up to p3 (signed), a word of value at p1, 4 at a time */
ORIG(0x06020A90) void fs_fill_words(u32 *p1, u32 value, u32 p3)
{
    s32 i = (s32)((u32)p1 & p3);

    while (i <= (s32)p3) {
        *p1 = value;
        i += 4;
        p1++;
    }
}

/* the sound CPU reset: stopped (SGL command 4, its synch), sound RAM set to 4 Mbit (byte 2 at 0x25B00400), the first
 * 0x400 bytes of sound RAM filled with the word 0x400, the 68000's initial stack pointer (0x7FFFC) at +0, a short
 * program (4E71 60FC: a nop and a branch to itself) at +0x400, the sound CPU started (command 3) */
ORIG(0x06020AAC) void fs_sound_reset(void)
{
    u32 *ram;

    fs5_sgl_cmd(4, 0);
    fs5_sgl_synch();
    MEM8(0x25B00400) = 2;
    ram = (u32 *)0x25A00000;
    fs5c_fill_words((u32)ram, 0x400, 0x3FC);
    *ram = 0x7FFFC;
    *(u32 *)((u32)ram + 0x400) = 0x4E7160FC;
    fs5_sgl_cmd(3, 0);
}

/* the system re-init: interrupt level 15; video mode bits from p1 (low 5 bits; bit 2 picks the region, a change of it
 * calls the system's switch routine and later the sound reset); the SGL set-up calls; p2 and p3 into the video
 * set-up; the frame hooks; p3's sign bit kept in the flag byte at 0x060FFCB0; interrupts back */
ORIG(0x06020B18) void fs_system_reinit(u32 p1, u32 p2, s32 p3)
{
    u32 mode, bit, sw, fl;
    s32 flag = 0;

    p1 = (u16)p1;
    p3 = (s8)p3;
    CALLF(FN(0x0600FF80), void, (u32))(15);
    *(u8 *)0x060FFCB0 = 0;
    mode = p1 & 0x1F;
    bit = (mode >> 2) & 1;
    if (*(u32 *)0x06000324 != bit) {
        (*(void (**)(u32))0x06000320)(bit);
        flag = 1;
    }
    CALLF(FN(0x060047B4), void, (void))();
    fs5_sgl_cmd(11, 0);
    CALLF(FN(0x0600FFA0), void, (void))();
    CALLF(FN(0x0601566A), void, (void))();
    CALLF(FN(0x0600D2F0), void, (u32))(mode);
    *(u32 *)0x06010010 = 0x060157E4;
    CALLF(FN(0x0600438C), void, (u32, s32))(mode, p3);
    CALLF(FN(0x0601001C), void, (u32, u32))(mode, p2);
    MEM16(0x21000000) = 0xFFFF;
    (*(void (**)(u32))0x06000280)(0x060224E8);
    (*(void (**)(s32, s32))0x06000344)((s16)0xF17C, 0);
    *(u8 *)0x060FFC13 = 5;
    fl = *(s8 *)0x060FFCB0;
    *(u8 *)0x060FFCB0 = 0x7F & fl;
    CALLF(FN(0x0600FF80), void, (u32))(0);
    sw = flag;
    if (sw == 1)
        fs5c_sound_reset();
    CALLF(FN(0x0600E708), void, (void))();
    fs5_sgl_cmd(13, 0);
    fs5_sgl_synch();
    fs5_sgl_cmd(14, 0);
    fs5_sgl_synch();
    fs5_sgl_synch();
    *(u8 *)0x060FFCB0 = (fl & 0xFFFFFF80) | *(s8 *)0x060FFCB0;
    *(u8 *)0x0600402C = 1;
}

/* does nothing */
ORIG(0x06020CFC) void fs_noop1(void)
{
}

/* does nothing */
ORIG(0x06020D08) void fs_noop2(void)
{
}

/* the once-only start: the first call sets the flag at 0x06023A00 and calls the empty 0x06020D08 */
ORIG(0x06020D14) void fs_once(void)
{
    if (FS5_ONCE == 0) {
        FS5_ONCE = 1;
        fs5c_noop2();
    }
}
