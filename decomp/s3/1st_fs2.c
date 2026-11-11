/* 1ST (S3 V1.001): the file-system library, part 2 (0x0601B2D0-0x0601CAD3): the CD block's command wrappers (buffer
 * size, sector counts and info, frame-address search, play / seek / scan, status, hardware info, table of contents,
 * session info, init, tray, end of a data transfer), the stable status read and the interrupt-level helpers, then the
 * file handle's set-up, its info getter, the read step with its state machine, the pickup move, and the directory
 * table helpers (name search, 12- and 24-byte entry addresses and flags, the table read into either kind).
 *
 * A CD command is 8 bytes (the command byte, then its parameters, big-endian, zeroed first) and is sent by one of two
 * functions (with / without a reply); a reply is the CD block's four 16-bit response words (byte 0 status, 1 the
 * first word's low byte, 2-3 the second word, 4-5 the third, 6-7 the fourth).
 * The handle's fields used here (offsets in bytes; the handle starts with the file number):
 *   +0 file number, +4 first sector (frame address), +8 size in bytes, +12 unit size in sectors, +13 gap in sectors,
 *   +14 entry byte 10, +15 entry attributes, +16 bytes per sector (0 when the sectors carry no data), +20 size in
 *   sectors, +24 bytes left over in the last sector, +28 the CD-side request block (its +28 an id, +40 first sector
 *   asked, +44 last sector asked + 1 of the request), +76 access method (1: read ahead only), +80 state (0 idle ...
 *   4 done), +84 bytes asked, +88 bytes done, +92 most to move at once.
 * The work area (FS_WORK): +0xAC the first sector still in the buffer window, +0xB0 its end, +0xC4 a flags word (bit 0
 * set while the operation at +0xCC is good), +0x460 the directory read position. */
#include "sf3.h"
#include "1st_cdfs.h"

/* bytes, halfwords and words at a pointer plus an offset; volatile, so that the order of the command bytes and the
 * reads of the reply stay as the original's */
#define FS2_B(p, o)  (*(volatile u8  *)((u32)(p) + (o)))
#define FS2_W(p, o)  (*(volatile u16 *)((u32)(p) + (o)))
#define FS2_L(p, o)  (*(volatile s32 *)((u32)(p) + (o)))
#define FS2_VAR(a)   (*(s32 *)(a))                       /* a library word at a fixed address */
/* a fresh command: 8 bytes zeroed, then the command byte */
#define FS2_CMD(c, id)  do { ((u32 *)(c))[0] = 0; ((u32 *)(c))[1] = 0; FS2_B(c, 0) = (id); } while (0)

/* functions of the CD access library and of the other parts, by address (the argument counts are the original's) */
#define fs2_cd_send_reply   CALLF(FN(0x0601FB30), s32, (s32, void *, void *))       /* send a command, read the reply */
#define fs2_cd_send         CALLF(FN(0x0601FB6C), s32, (s32, void *))               /* send a command, no reply */
#define fs2_cd_send_status  CALLF(FN(0x0601FBA8), s32, (s32, void *, void *, s32))  /* send a command, status reply */
#define fs2_cd_status_fill  CALLF(FN(0x0601FCA4), void, (void *, void *))           /* reply words to the status record */
#define fs2_cd_status_call  CALLF(FN(0x0601FC40), s32, (s32))
#define fs2_cd_irq_flags    CALLF(FN(0x06019304), u32, (void))                      /* the CD block's interrupt flags */
#define fs2_cd_toc_read     CALLF(FN(0x0601944C), s32, (u32, u32))                  /* the table of contents through the port */
#define fs2_cd_words_read   CALLF(FN(0x06019704), void, (void *))                   /* 8 status bytes from the registers */
#define fs2_cd_irq_clear    CALLF(FN(0x06019368), void, (s32))
#define fs2_cd_reset_a      CALLF(FN(0x06019390), void, (void))
#define fs2_cd_reset_b      CALLF(FN(0x060193C4), void, (u32))
#define fs2_cd_reset_c      CALLF(FN(0x0601FD14), void, (u32))
#define fs2_cd_flag_wait    CALLF(FN(0x0601964C), s32, (u32, u32 *))
#define fs2_sr_get          CALLF(FN(0x0601BEC4), u32, (void))                      /* hand-written: the status register */
#define fs2_sr_set          CALLF(FN(0x0601BEB4), void, (u32))
#define fs2_op_run          CALLF(FN(0x0601E194), s32, (u32, u32))
#define fs2_file_info       CALLF(FN(0x0601EC14), s32, (s32, void *))
#define fs2_buffer_check    CALLF(FN(0x0601DB98), s32, (void *))
#define fs2_req_size        CALLF(FN(0x0601DCCC), s32, (void *, s32, s32))
#define fs2_pickup_state    CALLF(FN(0x0601E8C8), s32, (void *))
#define fs2_req_ready       CALLF(FN(0x0601E138), s32, (void *))
#define fs2_req_busy        CALLF(FN(0x0601E110), s32, (void *))
#define fs2_req_alive       CALLF(FN(0x0601E0DC), s32, (void *))
#define fs2_req_send        CALLF(FN(0x0601E6E0), s32, (void *, s32))
#define fs2_req_done        CALLF(FN(0x0601E150), s32, (void *))
#define fs2_req_cmd         CALLF(FN(0x0601E0C0), s32, (void *, void *))
#define fs2_req_flush       CALLF(FN(0x0601FAE4), void, (void))
#define fs2_req_clear       CALLF(FN(0x0601DDE0), void, (void *))
#define fs2_req_sectors     CALLF(FN(0x0601DE08), s32, (void *))
#define fs2_req_call3       CALLF(FN(0x0601DE64), s32, (s32, s32, s32))
#define fs2_drive_arm       CALLF(FN(0x0601EF38), void, (u32))
#define fs2_drive_ask       CALLF(FN(0x0601EAA0), s32, (s32, s32, void *))
#define fs2_drive_state     CALLF(FN(0x0601EF4C), s32, (void))
#define fs2_ready_chk       CALLF(FN(0x0601ECEC), s32, (void))
#define fs2_handle_flags    CALLF(FN(0x06019EE4), s32, (void *, s32, s32, s32, void *))
#define fs2_handle_check    CALLF(FN(0x0601A294), s32, (void *, s32))
#define fs2_dir_entry_next  CALLF(FN(0x0601CD40), s32, (void *, void *))
#define fs2_dir_entry_pack  CALLF(FN(0x0601D0B0), void, (void *, void *))
#define fs2_name_cmp        CALLF(0x060210CC, s32, (void *, void *, s32))       /* compare up to n characters, 0 equal */
#define fs2_name_copy       CALLF(0x060210F0, void, (void *, void *, s32))
#define fs2_div             CALLF(0x06020E14, s32, (s32, s32))                  /* the compiler's signed divide */

/* functions of this part, by address */
#define fs2_cd_cmd_checked  CALLF(FN(0x0601B4AC), s32, (void *, void *))
#define fs2_cd_pos_pack     CALLF(FN(0x0601B744), void, (void *, void *))
#define fs2_cd_transfer_end CALLF(FN(0x0601BDC0), s32, (u32 *))
#define fs2_status_stable   CALLF(FN(0x0601B9E8), s32, (void *))
#define fs2_ilevel_get      CALLF(FN(0x0601BE30), u32, (void))
#define fs2_ilevel_set      CALLF(FN(0x0601BE68), void, (u32))
#define fs2_sector_bytes    CALLF(FN(0x0601C574), s32, (u32))
#define fs2_cd_state        CALLF(FN(0x0601C4DC), s32, (s32 *, s32 *))
#define fs2_state_handle    CALLF(FN(0x0601C5AC), s32, (void *, s32, s32 *))
#define fs2_read_plan       CALLF(FN(0x0601C668), s32, (void *, s32 *, s32 *))
#define fs2_interleave_map  CALLF(FN(0x0601C48C), s32, (void *, s32))
#define fs2_dir_read_short  CALLF(FN(0x0601C97C), s32, (void *, void *, s32))
#define fs2_dir_read_named  CALLF(FN(0x0601CA00), s32, (void *, void *, s32))
#define fs2_dir_iter_init   CALLF(FN(0x0601CAAC), void, (void *, void *))
#define fs2_wait_ready_n    CALLF(FN(0x0601C8EC), s32, (s32))

/* ---- CD block commands ---- */

/* command 0x50 (buffer size): the free blocks, the partitions in use and the total blocks; the CD result */
ORIG(0x0601B2D0) s32 cd_buffer_size_get(u32 *free_blocks, u32 *parts, u32 *total)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 0x50);
    r = fs2_cd_send_reply(0, cmd, rep);
    *total = FS2_W(rep, 2);
    *parts = FS2_B(rep, 4);
    *free_blocks = FS2_W(rep, 6);
    return r;
}

/* command 0x51 (sectors in a buffer partition): the count */
ORIG(0x0601B354) s32 cd_sector_count_get(u32 part, u32 *count)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 0x51);
    FS2_B(cmd, 4) = part;
    r = fs2_cd_send_reply(0, cmd, rep);
    *count = FS2_W(rep, 6);
    return r;
}

/* command 0x52 (calculate a partition's data size from a sector range) */
ORIG(0x0601B3C8) s32 cd_actual_size_calc(u32 part, u32 start, u32 count)
{
    u32 cmd[2];
    FS2_CMD(cmd, 0x52);
    FS2_W(cmd, 2) = start;
    FS2_B(cmd, 4) = part;
    FS2_W(cmd, 6) = count;
    return fs2_cd_send(0x40, cmd);
}

/* command 0x53 (the size calculated, 24 bits of words) */
ORIG(0x0601B448) s32 cd_actual_size_get(u32 *size)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 0x53);
    r = fs2_cd_cmd_checked(cmd, rep);
    *size = rep[0] & 0xFFFFFF;
    return r;
}

/* sends a command with a reply only when bit 6 of the CD block's interrupt flags is set; -1 when it isn't */
ORIG(0x0601B4AC) s32 cd_cmd_checked(void *cmd, void *rep)
{
    if (!(fs2_cd_irq_flags() & 0x40))
        return -1;
    return fs2_cd_send_reply(0, cmd, rep);
}

/* command 0x54 (sector info): the frame address (24 bits) and bytes 4-7 of the reply (file number, channel,
 * sub-mode, coding) into info[0..7] */
ORIG(0x0601B500) s32 cd_sector_info_get(u32 part, u32 pos, u8 *info)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 0x54);
    FS2_W(cmd, 2) = pos;
    FS2_B(cmd, 4) = part;
    r = fs2_cd_send_reply(0, cmd, rep);
    *(u32 *)info = rep[0] & 0xFFFFFF;
    FS2_B(info, 4) = FS2_B(rep, 4);
    FS2_B(info, 5) = FS2_B(rep, 5);
    FS2_B(info, 6) = FS2_B(rep, 6);
    FS2_B(info, 7) = FS2_B(rep, 7);
    return r;
}

/* command 0x55 (start a frame-address search in a partition from a sector position) */
ORIG(0x0601B5C8) s32 cd_fad_search(u32 part, u32 pos, u32 fad)
{
    u32 cmd[2];
    FS2_CMD(cmd, 0x55);
    FS2_W(cmd, 2) = pos;
    FS2_L(cmd, 4) = fad;
    FS2_B(cmd, 4) = part;
    return fs2_cd_send(0x40, cmd);
}

/* command 0x56 (the search result): the partition, the sector position, the frame address (24 bits) */
ORIG(0x0601B63C) s32 cd_fad_search_result(u32 *part, u32 *pos, u32 *fad)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 0x56);
    r = fs2_cd_cmd_checked(cmd, rep);
    *pos = FS2_W(rep, 2);
    *part = FS2_B(rep, 4);
    *fad = rep[1] & 0xFFFFFF;
    return r;
}

/* command 0x10 (play): the start position at +0, the end position at +8 (both packed), the mode byte at +0x10 */
ORIG(0x0601B6C0) s32 cd_play(u8 *p)
{
    u32 cmd[2];
    FS2_CMD(cmd, 0x10);
    fs2_cd_pos_pack(p, (u8 *)cmd + 1);
    FS2_B(cmd, 4) = FS2_B(p, 0x10);
    fs2_cd_pos_pack(p + 8, (u8 *)cmd + 5);
    return fs2_cd_send(0, cmd);
}

/* packs a position {kind, value} into 3 bytes: kind 1 a frame address (high bit set, low 3 bytes), kind 2 a track
 * and index, kind 3 all ones (keep), anything else zeros */
ORIG(0x0601B744) void cd_pos_pack(u32 *pos, u8 *out)
{
    u32 kind = pos[0];
    if (kind == 1) {
        FS2_B(out, 0) = FS2_B(pos, 5) | 0x80;
        FS2_B(out, 1) = FS2_B(pos, 6);
        FS2_B(out, 2) = FS2_B(pos, 7);
    } else if (kind == 2) {
        FS2_B(out, 0) = 0;
        FS2_B(out, 1) = FS2_B(pos, 4);
        FS2_B(out, 2) = FS2_B(pos, 5);
    } else if (kind == 3) {
        FS2_B(out, 0) = 0xFF;
        FS2_B(out, 1) = 0xFF;
        FS2_B(out, 2) = 0xFF;
    } else {
        FS2_B(out, 0) = 0;
        FS2_B(out, 1) = 0;
        FS2_B(out, 2) = 0;
    }
}

/* command 0x11 (seek to a packed position) */
ORIG(0x0601B81C) s32 cd_seek(u32 *pos)
{
    u32 cmd[2];
    FS2_CMD(cmd, 0x11);
    fs2_cd_pos_pack(pos, (u8 *)cmd + 1);
    return fs2_cd_send(0, cmd);
}

/* command 0x12 (scan, direction in byte 1) */
ORIG(0x0601B87C) s32 cd_scan(u32 dir)
{
    u32 cmd[2];
    FS2_CMD(cmd, 0x12);
    FS2_B(cmd, 1) = dir;
    return fs2_cd_send(0, cmd);
}

/* command 0 (status): the reply into the status record at out */
ORIG(0x0601B8D8) s32 cd_status_get(void *out)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 0);
    r = fs2_cd_send_status(0, cmd, rep, 1);
    fs2_cd_status_fill(rep, out);
    return r;
}

/* the CD access function at 0x0601FC40 on one argument */
ORIG(0x0601B940) s32 cd_status_call(s32 a)
{
    return fs2_cd_status_call(a);
}

/* reads the status stably, fills the record at p; -8 when its first byte is 0xFF or has bit 5 clear */
ORIG(0x0601B970) s32 cd_status_check(u8 *p)
{
    u32 buf[2];
    s32 r = fs2_status_stable(buf);
    if (r != 0)
        return r;
    fs2_cd_status_fill(buf, p);
    if (*p == 0xFF || (*p & 0x20) == 0)
        r = -8;
    return r;
}

/* reads the 8 status bytes (via the register reader) with all interrupts masked, up to 100 times, until two reads in
 * a row agree; 0, or -3 when they never did. The interrupt level is restored after each read */
ORIG(0x0601B9E8) s32 cd_status_read_stable(u32 *out)
{
    u32 buf[2];
    s32 r = -3, i;
    for (i = 0; i <= 99; i++) {
        u32 lv = fs2_ilevel_get();
        fs2_ilevel_set(15);
        fs2_cd_words_read(out);
        fs2_cd_words_read(buf);
        fs2_ilevel_set(lv);
        if (out[0] == buf[0] && out[1] == buf[1]) {
            r = 0;
            break;
        }
    }
    return r;
}

/* command 1 (hardware info): reply bytes 2, 3, 5, 6, 7 into out[0..4] */
ORIG(0x0601BA88) s32 cd_hw_info_get(u8 *out)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 1);
    r = fs2_cd_send_reply(0, cmd, rep);
    FS2_B(out, 0) = FS2_B(rep, 2);
    FS2_B(out, 1) = FS2_B(rep, 3);
    FS2_B(out, 2) = FS2_B(rep, 5);
    FS2_B(out, 3) = FS2_B(rep, 6);
    FS2_B(out, 4) = FS2_B(rep, 7);
    return r;
}

/* command 2 (table of contents): when the command went, the table is read through the data port into dest (the
 * size is the reply's first 24 bits) */
ORIG(0x0601BB28) s32 cd_toc_get(u32 dest)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 2);
    r = fs2_cd_send_reply(0, cmd, rep);
    if (r == 0) {
        u32 size = rep[0] & 0xFFFFFF;
        r = fs2_cd_toc_read(size, dest);
    }
    return r;
}

/* command 3 (session info for one session): the reply's third and fourth words */
ORIG(0x0601BBA8) s32 cd_session_info_get(u32 session, u32 *out)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 3);
    FS2_B(cmd, 1) = session;
    r = fs2_cd_send_reply(0, cmd, rep);
    *out = rep[1];
    return r;
}

/* command 4 (initialise the CD system): flags, standby time, ECC count, retries. With bit 0 set and bit 7 clear the
 * reset sequence runs around it: the command is sent with flag 0x40 and, when it went, a second reset step follows */
ORIG(0x0601BC18) s32 cd_init(u32 flags, u32 standby, u32 ecc, u32 retries)
{
    u32 cmd[2];
    s32 r;
    FS2_CMD(cmd, 4);
    FS2_B(cmd, 1) = flags;
    FS2_W(cmd, 2) = standby;
    FS2_B(cmd, 6) = ecc;
    FS2_B(cmd, 7) = retries;
    if ((flags & 0x81) == 1) {
        fs2_cd_reset_c(0x2904);
        fs2_cd_reset_b(0x41);
        r = fs2_cd_send(0x40, cmd);
        if (r == 0)
            fs2_cd_reset_a();
    } else {
        r = fs2_cd_send(0, cmd);
    }
    return r;
}

/* command 5 (open the tray) */
ORIG(0x0601BCF0) s32 cd_tray_open(void)
{
    u32 cmd[2];
    FS2_CMD(cmd, 5);
    return fs2_cd_send(0, cmd);
}

/* waits for the data-transfer flag (mode 1: with the host-done bit as well; when that comes up the answer is -4);
 * on any failure the transfer is ended. The interrupt flags -3 are cleared. Returns the wait's answer */
ORIG(0x0601BD38) s32 cd_transfer_wait(s32 mode)
{
    u32 want = 2, got;
    u32 words;
    s32 r;
    if (mode == 1)
        want = 2 | 0x80;
    r = fs2_cd_flag_wait(want, &got);
    if (mode == 1 && r == 0 && (got & 0x80) != 0)
        r = -4;
    if (r != 0)
        fs2_cd_transfer_end(&words);
    fs2_cd_irq_clear(-3);
    return r;
}

/* command 6 (end the data transfer): the words transferred (24 bits); then the interrupt flags -3 are cleared */
ORIG(0x0601BDC0) s32 cd_transfer_end(u32 *words)
{
    u32 cmd[2], rep[2];
    s32 r;
    FS2_CMD(cmd, 6);
    r = fs2_cd_send_reply(0, cmd, rep);
    *words = rep[0] & 0xFFFFFF;
    fs2_cd_irq_clear(-3);
    return r;
}

/* ---- interrupt level (the status register's bits 4-7) ---- */

/* the interrupt level */
ORIG(0x0601BE30) u32 sys_ilevel_get(void)
{
    return (fs2_sr_get() & 0xF0) >> 4;
}

/* sets the interrupt level (the other status bits stay) */
ORIG(0x0601BE68) void sys_ilevel_set(u32 level)
{
    u32 sr = fs2_sr_get();
    sr &= 0xFFFFFF0F;
    sr = (level << 4) | sr;
    fs2_sr_set(sr);
}

/* the status register (one instruction each: no C form; as 1st.c's frame wait and 1st_cd.c) */
ORIG(0x0601BEB4) void fs2_sr_store(u32 sr)
{
    __asm__ volatile("ldc %0,sr" : : "r"(sr) : "memory");
}

ORIG(0x0601BEC4) u32 fs2_sr_load(void)
{
    u32 sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

/* ---- file system ---- */

/* clears bit 0 of the work area's flags word, runs the operation at +0xCC with arg; when it went, the bit is set
 * again. The answer is mapped to a library error: 0 stays 0, -16 -> -25, -15 -> -3, -14 -> -2, -13 -> -23, any
 * other -> -1 */
ORIG(0x0601BEE0) s32 fs_cd_op_run(u32 arg)
{
    u8 *w = (u8 *)FS_WORK;
    s32 r;
    FS2_L(w, 0xC4) &= ~1;
    r = fs2_op_run((u32)w + 0xCC, arg);
    if (r == 0)
        FS2_L(FS_WORK, 0xC4) |= 1;
    if (r == 0)
        return 0;
    if (r == -16)
        return -25;
    if (r == -15)
        return -3;
    if (r == -14)
        return -2;
    if (r == -13)
        return -23;
    return -1;
}

/* sets up a handle for file number num: from the directory entry ent (its sector, its size rounded up to whole 2,048
 * byte sectors when its attributes have bit 7, unit, gap, the other attribute bytes), or with no entry from the
 * CD-side file info. The bytes per sector, the size in sectors and the bytes left over follow from the attributes;
 * the access counters are zeroed. 1 when the handle is good, 0 when not. (With no entry the attribute byte is read
 * from address 11, as the original does.) */
ORIG(0x0601BF80) s32 fs_handle_setup(u8 *h, u8 *ent, s32 num)
{
    s32 size, t;
    u8 *f;
    if (ent == 0) {
        FS2_L(h, 0) = num;
        if (fs2_file_info(num, h + 4) != 0)
            return 0;
        size = FS2_L(h, 8);
        f = (u8 *)((u32)ent + 11);
    } else {
        size = FS2_L(ent, 4);
        if (FS2_B(ent, 11) & 0x80) {
            t = size + 0x7FF;
            size = (t / 0x800) * 0x800;
        }
        FS2_L(h, 0) = num;
        FS2_L(h, 4) = FS2_L(ent, 0);
        FS2_L(h, 8) = size;
        FS2_B(h, 12) = FS2_B(ent, 8);
        FS2_B(h, 13) = FS2_B(ent, 9);
        FS2_B(h, 14) = FS2_B(ent, 10);
        FS2_B(h, 15) = FS2_B(ent, 11);
        f = ent + 11;
    }
    FS2_L(h, 16) = fs2_sector_bytes(*f);
    FS2_L(h, 20) = (u32)(size + 0x7FF) >> 11;
    if (FS2_L(h, 16) == 0) {
        FS2_L(h, 24) = 0;
    } else {
        s32 rem = size % 0x800;
        FS2_L(h, 24) = (0x800 - rem) % 0x800;
    }
    if (fs2_buffer_check(h) == 0)
        return 0;
    FS2_L(h, 76) = 0;
    FS2_L(h, 80) = 0;
    FS2_L(h, 88) = 0;
    FS2_L(h, 84) = 0;
    FS2_L(h, 92) = 0x7FFFFFFF;
    return 1;
}

/* sets the bytes asked (+84); the bytes done (+88) become the most the request module allows, or when that is at
 * least n, n itself and the state (+80) becomes 4 (done) */
ORIG(0x0601C0C0) void fs_handle_count_set(u8 *h, s32 n)
{
    s32 v;
    FS2_L(h, 84) = n;
    v = fs2_req_size(h, 0x7FFFFFFF, 0);
    if (v < 0)
        v = 0;
    if (v >= n) {
        FS2_L(h, 88) = n;
        FS2_L(h, 80) = 4;
    } else {
        FS2_L(h, 88) = v;
    }
}

/* a handle's fields, each into its pointer when the pointer isn't null: file number, first sector, the entry byte at
 * +14, the bytes per sector, the size in sectors, the attributes, and the bytes still to read (0 when the
 * attributes' bits 3 and 4 are both set, else the bytes per sector less the left over) */
ORIG(0x0601C10C) void fs_handle_info_get(u8 *h, u32 *num, u32 *first, u32 *bytes, u32 *sectors, s32 *left,
                                         u32 *byte14, u32 *attr)
{
    if (num)
        *num = FS2_L(h, 0);
    if (first)
        *first = FS2_L(h, 4);
    if (byte14)
        *byte14 = FS2_B(h, 14);
    if (bytes)
        *bytes = FS2_L(h, 16);
    if (sectors)
        *sectors = FS2_L(h, 20);
    if (attr)
        *attr = FS2_B(h, 15);
    if (left) {
        if ((FS2_B(h, 15) & 0x18) == 0x18)
            *left = 0;
        else
            *left = FS2_L(h, 16) - FS2_L(h, 24);
    }
}

/* one step of the read server for a handle: reads the drive's state (kept at 0x06029D9C / 0x06029D98), acts on it,
 * and returns 1 (a transfer was started), 2 (waiting), 4 (done) or 8 (error) */
ORIG(0x0601C180) s32 fs_read_step(u8 *h)
{
    s32 a, b, st, res, cnt;
    u32 x[5];
    u8 *w = h + 28;
    u8 *ww;
    st = fs2_cd_state(&a, &b);
    FS2_VAR(0x06029D9C) = st;
    FS2_VAR(0x06029D98) = a;
    if (fs2_state_handle(h, st, &res) == 0)
        return res;
    if (fs2_req_ready(w) == 0) {
        if (fs2_read_plan(h, &cnt, &res) == 0)
            return res;
        if (fs2_req_busy(w) == 0)
            return 8;
        if (fs2_req_alive(w) == 0)
            return 8;
        x[0] = 1;
        x[1] = FS2_L(w, 40);
        x[2] = 1;
        x[3] = FS2_L(w, 44) - x[1];
        FS2_B(x, 16) = 0;
        res = fs2_req_send(x, FS2_L(w, 28));
        if (res != 0)
            return 8;
        FS2_L(h, 88) += cnt;
        ww = (u8 *)FS_WORK;
        FS2_L(ww, 0xAC) = x[1];
        FS2_L(ww, 0xB0) = FS2_L(w, 44);
        return 1;
    }
    if (a < FS2_L(w, 44))
        return 2;
    if ((b & 4) == 0 && st != 0)
        return 2;
    fs2_req_done(w);
    if (FS2_L(h, 84) != FS2_L(h, 88))
        return 2;
    ww = (u8 *)FS_WORK;
    {
        s32 v = FS2_L(ww, 0xB0);
        if (v > a)
            return 2;
        if (st != 2) {
            FS2_L(ww, 0xAC) = v;
            return 4;
        }
    }
    return 2;
}

/* stops a handle's request: the buffer window in the work area is emptied, the request command 3 is sent, the flush
 * runs when flag is set, the request is cleared; when it is ready, it is finished and the window's start follows the
 * drive's position if that is not past the window's end */
ORIG(0x0601C2D0) void fs_read_stop(u8 *h, s32 flag)
{
    u32 x;
    s32 pos;
    u8 *w = (u8 *)FS_WORK;
    u8 *req = h + 28;
    FS2_L(w, 0xB0) = 0;
    FS2_L(w, 0xAC) = 0;
    x = 3;
    fs2_req_cmd(req, &x);
    if (flag)
        fs2_req_flush();
    fs2_req_clear(req);
    if (fs2_req_ready(req) != 0) {
        fs2_req_done(req);
        fs2_cd_state(&pos, 0);
        w = (u8 *)FS_WORK;
        if (FS2_L(w, 0xB0) <= pos)
            FS2_L(w, 0xAC) = FS2_L(w, 0xB0);
    }
}

/* deletes the sectors the handle's request holds in the CD buffer (command {3, 3, 0xFF}); 2 when it went, 8 when
 * not or when the request isn't ready */
ORIG(0x0601C370) s32 fs_buffer_clear(u8 *h)
{
    u32 x[5];
    u8 *req = h + 28;
    if (fs2_req_ready(req) == 0)
        return 8;
    x[0] = 3;
    x[2] = 3;
    FS2_B(x, 16) = 0xFF;
    if (fs2_req_send(x, FS2_L(req, 28)) != 0)
        return 8;
    return 2;
}

/* the request module's sector count for the handle's request block */
ORIG(0x0601C3BC) s32 fs_handle_buffered(u8 *h)
{
    return fs2_req_sectors(h + 28);
}

/* the request module's function at 0x0601DE64 on (a, b, 0) */
ORIG(0x0601C3D4) s32 fs_call_zero3(s32 a, s32 b)
{
    return fs2_req_call3(a, b, 0);
}

/* moves the pickup to sector n of the file (through the interleave map): -20 when the drive state has an error or the
 * request isn't busy, else the request command {1, sector}'s answer mapped: 0 -> 0, -9 -> -20, -13 -> -23, any other
 * -> -1; the request is finished afterwards */
ORIG(0x0601C3EC) s32 fs_pickup_move(u8 *h, s32 n)
{
    u32 x[2];
    s32 r, ans;
    u8 *req = h + 28;
    if (fs2_cd_state(0, 0) != 0)
        return -20;
    if (fs2_req_busy(req) == 0)
        return -20;
    x[0] = 1;
    x[1] = FS2_L(h, 4) + fs2_interleave_map(h, n);
    r = fs2_req_cmd(req, x);
    if (r == -9)
        ans = -20;
    else if (r > -9) {
        if (r == 0)
            ans = 0;
        else
            ans = -1;
    } else if (r == -13)
        ans = -23;
    else
        ans = -1;
    fs2_req_done(req);
    return ans;
}

/* maps sector n of a file to the disc sector offset when the file is interleaved (unit size +12, gap +13):
 * whole units skip the gap */
ORIG(0x0601C48C) s32 fs_interleave_map(u8 *h, s32 n)
{
    s32 unit = FS2_B(h, 12);
    s32 q;
    if (unit != 0) {
        q = fs2_div(n, unit);
        n = q * (FS2_B(h, 13) + unit) + (n - q * unit);
    }
    return n;
}

/* the drive's state as a code: pos receives the position (the reply's third word), status the first status word;
 * with no library error the state nibble gives 2 (0, 4), 0 (1, 2), 1 (3, 5, 8) or 5; library error -13 gives 3, -14
 * gives 4, -16 gives 6, any other 5 */
ORIG(0x0601C4DC) s32 fs_cd_state(s32 *pos, s32 *status)
{
    u32 loc[3];
    s32 r, e;
    r = fs2_pickup_state(loc);
    if (status)
        *status = r;
    if (pos)
        *pos = loc[2];
    e = FS2_VAR(0x06029DA0);
    if (e == 0) {
        u32 k = FS2_B(loc, 0) & 15;
        if ((k & 11) == 0)
            return 2;
        if (k - 1 <= 1)
            return 0;
        if (k == 3 || k == 5 || k == 8)
            return 1;
        return 5;
    }
    if (e == -13)
        return 3;
    if (e == -14)
        return 4;
    if (e == -16)
        return 6;
    return 5;
}

/* the bytes in a sector from the attribute bits: 0x930 raw (bit 6), 0x800 data (bit 4 clear), 0x914 (bit 4 set,
 * bit 3 clear), else 0 */
ORIG(0x0601C574) s32 fs_sector_bytes(u32 attr)
{
    if (attr & 0x40)
        return 0x930;
    if (!(attr & 0x10))
        return 0x800;
    if (!(attr & 8))
        return 0x914;
    return 0;
}

/* acts on the drive state code for a handle and gives the next server state in *out: 0 (ready check; good: *out 3,
 * return 0) falls to 1 (resets the buffer window when the handle is neither read-ahead nor in a state: *out 1,
 * return 1), 2 (the handle's state), 3 -> 5, 4 -> 6, 6 -> 9, other -> 8; return 0 */
ORIG(0x0601C5AC) s32 fs_state_handle(u8 *h, s32 state, s32 *out)
{
    u8 *w;
    if (state == 0) {
        if (fs2_ready_chk() == 0) {
            *out = 3;
            return 0;
        }
        state = 1;
    }
    if (state == 1) {
        if (FS2_L(h, 76) != 1 && FS2_L(h, 80) == 0) {
            fs2_req_clear(h + 28);
            FS2_L(h, 88) = 0;
            w = (u8 *)FS_WORK;
            FS2_L(w, 0xB0) = 0;
            FS2_L(w, 0xAC) = 0;
        }
        *out = 1;
        return 1;
    }
    if (state == 2)
        *out = FS2_L(h, 80);
    else if (state == 3)
        *out = 5;
    else if (state == 4)
        *out = 6;
    else if (state == 6)
        *out = 9;
    else
        *out = 8;
    return 0;
}

/* plans the next piece of a read: *cnt the bytes still to do (at most +92), the request's first and last sector
 * set from the file position, and *st 1 to start, 2 (more to do), 4 (all done); returns 1 when the plan can't go
 * on (the window overlaps), else 0 */
ORIG(0x0601C668) s32 fs_read_plan(u8 *h, s32 *cnt, s32 *st)
{
    s32 n, a, pos, v, t, end, lo, hi;
    u8 *req = h + 28;
    u8 *w;
    n = FS2_L(h, 84) - FS2_L(h, 88);
    *cnt = n;
    if (n > FS2_L(h, 92))
        *cnt = FS2_L(h, 92);
    a = fs2_req_sectors(req);
    pos = FS2_L(h, 4) + fs2_interleave_map(h, a);
    if (FS2_L(h, 76) == 1) {
        v = fs2_req_size(h, 0x7FFFFFFF, 0);
        if (v < 0)
            v = 0;
        if (v > 0) {
            t = FS2_L(FS_WORK, 0xAC);
            if (pos < t)
                v = v - (t - pos);
        }
    } else {
        v = 0;
    }
    n = *cnt;
    if (v >= n) {
        FS2_L(h, 88) += n;
        if (FS2_L(h, 84) == FS2_L(h, 88)) {
            *st = 4;
            w = (u8 *)FS_WORK;
            FS2_L(w, 0xAC) = FS2_L(w, 0xB0);
        } else {
            *st = 2;
            FS2_L(FS_WORK, 0xAC) = pos;
        }
        return 0;
    }
    *cnt = n - v;
    FS2_L(req, 40) = pos;
    a = fs2_req_sectors(req);
    a = fs2_interleave_map(h, *cnt + a - 1);
    end = FS2_L(h, 4) + a + 1;
    FS2_L(req, 44) = end;
    w = (u8 *)FS_WORK;
    lo = FS2_L(req, 40);
    t = FS2_L(w, 0xAC);
    if (t > lo)
        return 1;
    hi = FS2_L(w, 0xB0);
    if (lo >= hi || t >= end || end > hi)
        return 1;
    FS2_L(w, 0xAC) = lo;
    *st = 1;
    return 0;
}

/* loads a directory table: for a handle (not null) its flags must have bit 7 and the handle check must pass (its
 * error is returned; -6 when bit 7 is clear); then the descriptor's entries are read in, into 12-byte entries when its
 * kind (+0) is 0, 24-byte entries (with names) otherwise: desc +4 the count, +8 the table */
ORIG(0x0601C7A8) s32 fs_dir_table_read(u8 *h, s32 *desc, s32 x)
{
    u32 flags;
    s32 r;
    if (h != 0) {
        fs2_handle_flags(h, 0, 0, 0, &flags);
        if ((flags & 0x80) == 0)
            return -6;
        r = fs2_handle_check(h, x);
        if (r != 0)
            return r;
    }
    if (desc[0] == 0)
        return fs2_dir_read_short(h, (void *)desc[2], desc[1]);
    return fs2_dir_read_named(h, (void *)desc[2], desc[1]);
}

/* the index of the entry named name in a table of up to n 24-byte entries (name at +12, 12 characters), or -1; the
 * search stops at an entry whose attributes (+11) have bit 0 (end of the table) */
ORIG(0x0601C81C) s32 fs_dir_find_name(u8 *tab, void *name, s32 n)
{
    s32 i;
    for (i = 0; i < n; i++) {
        if (fs2_name_cmp(name, tab + 12, 12) == 0)
            return i;
        if (FS2_B(tab, 11) & 1)
            return -1;
        tab += 24;
    }
    return -1;
}

/* the address of 12-byte entry i of a table */
ORIG(0x0601C87C) u32 fs_ent12_addr(s32 i, u32 base)
{
    return base + i * 12;
}

/* the address of 24-byte entry i of a table */
ORIG(0x0601C890) u32 fs_ent24_addr(s32 i, u32 base)
{
    return base + i * 24;
}

/* the attributes byte of 12-byte entry i */
ORIG(0x0601C8A4) u32 fs_ent12_flags(s32 i, u32 base)
{
    return FS2_B(base + i * 12, 11);
}

/* the attributes byte of 24-byte entry i. The function starts at 0x0601C8BC (its first two instructions, r1 = 24 and
 * the multiply, stay as they were, 4 bytes in front of this slot; they are harmless here) */
ORIG(0x0601C8C0) u32 fs_ent24_flags(s32 i, u32 base)
{
    return FS2_B(base + i * 24, 11);
}

/* waits until the drive answers, with the argument -1 */
ORIG(0x0601C8D4) s32 fs_wait_ready(void)
{
    return fs2_wait_ready_n(-1);
}

/* arms the drive (0x30000), asks it (query 0x17) until it answers other than "busy" (-5 gives -7), then maps the
 * drive state: 3 -> -22; 2 -> the library error -14 -> -2, -13 -> -23, other -> -25; 0 -> the answer; other -> -1 */
ORIG(0x0601C8EC) s32 fs_cd_wait_ready(s32 id)
{
    u32 ans;
    s32 r, s, e;
    fs2_drive_arm(0x30000);
    for (;;) {
        r = fs2_drive_ask(id, 0x17, &ans);
        if (r == -5)
            return -7;
        if (r == 0)
            break;
    }
    s = fs2_drive_state();
    if (s == 3)
        return -22;
    if (s == 2) {
        e = FS2_VAR(0x06029DA0);
        if (e == -14)
            return -2;
        if (e == -13)
            return -23;
        return -25;
    }
    if (s != 0)
        return -1;
    return ans;
}

/* reads up to n directory entries from a handle's table into 12-byte entries at out (each packed from the
 * iterator's 24-byte entry); stops at an entry with no attributes (end); sets bit 0 of the last entry's attributes
 * (the byte before out); returns how many, or the iterator's error */
ORIG(0x0601C97C) s32 fs_dir_read_short(u8 *h, u8 *out, s32 n)
{
    u32 it[5], ent[7];   /* the entry reader may write a byte past the 24 */
    s32 i = 0, r;
    fs2_dir_iter_init(it, h);
    while (n > 0) {
        r = fs2_dir_entry_next(it, ent);
        if (r != 0)
            return r;
        if (FS2_B(ent, 8) == 0)
            break;
        fs2_dir_entry_pack(out, ent);
        out += 12;
        n--;
        i++;
    }
    FS2_B(out, -1) |= 1;
    return i;
}

/* the same into 24-byte entries (packed entry, then the 12-character name at +12); an entry whose name equals the
 * previous entry's (from the fourth on) is skipped; sets bit 0 of the last entry's attributes (out - 13) */
ORIG(0x0601CA00) s32 fs_dir_read_named(u8 *h, u8 *out, s32 n)
{
    u32 it[5], ent[7];   /* the entry reader may write a byte past the 24 */
    s32 i = 0, r;
    fs2_dir_iter_init(it, h);
    while (n > 0) {
        r = fs2_dir_entry_next(it, ent);
        if (r != 0)
            return r;
        if (FS2_B(ent, 8) == 0)
            break;
        if (i <= 2 || fs2_name_cmp(out - 12, (u8 *)ent + 12, 12) != 0) {
            fs2_dir_entry_pack(out, ent);
            fs2_name_copy(out + 12, (u8 *)ent + 12, 12);
        }
        out += 24;
        n--;
        i++;
    }
    FS2_B(out, -13) |= 1;
    return i;
}

/* starts a directory iterator for a handle: the handle, the work area's read position (+0x460), -1, 0, and the
 * handle's word at +32 */
ORIG(0x0601CAAC) void fs_dir_iter_init(s32 *it, u8 *h)
{
    it[0] = (s32)h;
    it[1] = FS_WORK + 0x460;
    it[2] = -1;
    it[4] = FS2_L(h, 32);
    it[3] = 0;
}
