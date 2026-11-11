/* 1ST (S3 V1.001): the CD access library, 0x060192CC-0x06019807 (its version string at the start, then 19
 * functions; 9 Nov 2026). The only code that touches the CD block's registers (1st_cdfs.h): the interrupt flags and
 * mask, the four command words and the data port. A command (cd_command): the end flag it needs and "command may be
 * issued" must both be seen, both are cleared, the four words written, and the response waited for (at most
 * 0x240000 polls of the flags); the response's status byte 0xFF is an error (-5), bit 7 another (-6). The flags read
 * so far are collected in CD_SEEN, so a flag that came up while another was polled isn't lost. The file system
 * (1st_fs*.c) calls it; nothing else does.
 * The original is compiled without optimisation (every value through the stack): the C keeps its hardware accesses
 * and their order. */
#include "sf3.h"
#include "1st_cdfs.h"

#define CD_SEEN          (*(volatile u16 *)0x060239E4)  /* the flags seen and not yet consumed */
#define cd_xfer_ready    CALLF(FN(0x0601BD38), s32, (s32))   /* file system: wait for "data transfer ready" */
#define cd_xfer_end      CALLF(FN(0x0601BDC0), s32, (s32 *)) /* file system: end the transfer, the words it counted */

ORIG(0x06019368) void cd_flags_write(u32 v);
ORIG(0x0601964C) s32 cd_flags_wait(u32 mask, u32 *got);
ORIG(0x060196B0) void cd_cmd_write(const u16 *cmd);
ORIG(0x06019704) void cd_resp_read(u16 *resp);
ORIG(0x06019540) s32 cd_command(u32 flag, const u16 *cmd, u16 *resp);
ORIG(0x06019758) s32 cd_irq_level(void);
ORIG(0x06019790) void cd_irq_level_set(s32 level);
ORIG(0x060197DC) void cd_sr_set(u32 sr);
ORIG(0x060197EC) u32 cd_sr_get(void);

/* the data port's address */
ORIG(0x060192EC) u32 cd_data_port(void)
{
    return CDB_DATA;
}

/* the interrupt flags now */
ORIG(0x06019304) u16 cd_flags(void)
{
    return CDB_HIRQ;
}

/* collects the flags up now, then clears those in mask (keeping "command may be issued") */
ORIG(0x06019320) void cd_flags_clear(u32 mask)
{
    CD_SEEN = CD_SEEN | CDB_HIRQ;
    cd_flags_write(mask | CDF_CMD_OK);
}

/* writes the interrupt-flag register (a 0 bit clears that flag) */
ORIG(0x06019368) void cd_flags_write(u32 v)
{
    CDB_HIRQ = (u16)v;
}

/* clears every flag but "command may be issued" and the command-end flags, and takes that as the flags seen */
ORIG(0x06019390) void cd_flags_reset(void)
{
    cd_flags_write(0xBE1);
    CD_SEEN = 0xBE1;
}

/* adds flags to the ones seen */
ORIG(0x060193C4) void cd_flags_add(u32 v)
{
    CD_SEEN = CD_SEEN | (u16)v;
}

/* the interrupt mask */
ORIG(0x060193F0) u16 cd_mask(void)
{
    return CDB_HMASK;
}

ORIG(0x0601940C) void cd_mask_set(u32 v)
{
    CDB_HMASK = (u16)v;
}

/* the MPEG register's address */
ORIG(0x06019434) u32 cd_mpeg_port(void)
{
    return 0x25810028;
}

/* n halfwords from the data port into buf: waits for the transfer, reads, ends it; -7 when the block counted
 * another number of words; else the wait's or the end's error */
ORIG(0x0601944C) s32 cd_data_read(s32 n, u16 *buf)
{
    s32 r, i, count;
    u16 *p;
    r = cd_xfer_ready(0);
    if (r) return r;
    p = buf;
    for (i = 0; i < n; i++)
        *p++ = *(volatile u16 *)0x25898000;
    r = cd_xfer_end(&count);
    if (!r && n != count) r = -7;
    return r;
}

/* cd_command with interrupts masked (level 15), the level as it was afterwards */
ORIG(0x060194E4) s32 cd_command_locked(u32 flag, const u16 *cmd, u16 *resp)
{
    s32 level = cd_irq_level(), r;
    cd_irq_level_set(15);
    r = cd_command(flag, cmd, resp);
    cd_irq_level_set(level);
    return r;
}

/* issues a command and reads its response: -1 when the end flag `flag` isn't seen (the last such command still
 * running), -2 when "command may be issued" isn't; both cleared, the words written, the response waited for (its
 * error), read; -5 for the status byte 0xFF, -6 for its bit 7; done: the end flag taken out of the flags seen */
ORIG(0x06019540) s32 cd_command(u32 flag, const u16 *cmd, u16 *resp)
{
    s32 r;
    u32 got, st;
    CD_SEEN = CD_SEEN | CDB_HIRQ;
    if ((CD_SEEN & flag) != flag) return -1;
    if (!(CD_SEEN & CDF_CMD_OK)) return -2;
    cd_flags_write(~(flag | CDF_CMD_OK));
    CD_SEEN = CD_SEEN & 0xFFFE;
    cd_cmd_write(cmd);
    r = cd_flags_wait(CDF_CMD_OK, &got);
    if (r) return r;
    cd_resp_read(resp);
    st = *(const u8 *)resp;
    if (st == 0xFF) r = -5;
    else if (st & 0x80) r = -6;
    if (!r) CD_SEEN = CD_SEEN & ~(u16)flag;
    return r;
}

/* waits for any flag of mask, at most 0x240000 polls: 0 and the flags in *got, or -3 */
ORIG(0x0601964C) s32 cd_flags_wait(u32 mask, u32 *got)
{
    s32 r = -3, i;
    u32 v;
    for (i = 0; i <= 0x23FFFF; i++) {
        v = CDB_HIRQ;
        if (v & mask) {
            r = 0;
            *got = v;
            break;
        }
    }
    return r;
}

/* the four command words */
ORIG(0x060196B0) void cd_cmd_write(const u16 *cmd)
{
    CDB_CR1 = cmd[0];
    CDB_CR2 = cmd[1];
    CDB_CR3 = cmd[2];
    CDB_CR4 = cmd[3];
}

/* the four response words */
ORIG(0x06019704) void cd_resp_read(u16 *resp)
{
    resp[0] = CDB_CR1;
    resp[1] = CDB_CR2;
    resp[2] = CDB_CR3;
    resp[3] = CDB_CR4;
}

/* the CPU's interrupt level (SR bits 4-7) */
ORIG(0x06019758) s32 cd_irq_level(void)
{
    return (cd_sr_get() & 0xF0) >> 4;
}

/* sets the CPU's interrupt level */
ORIG(0x06019790) void cd_irq_level_set(s32 level)
{
    cd_sr_set((cd_sr_get() & 0xFFFFFF0F) | level << 4);
}

/* the status register (no C expression for it: one instruction each, as 1st.c's frame wait) */
ORIG(0x060197DC) void cd_sr_set(u32 sr)
{
    __asm__ volatile("ldc %0,sr" : : "r"(sr) : "memory");
}

ORIG(0x060197EC) u32 cd_sr_get(void)
{
    u32 sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}
