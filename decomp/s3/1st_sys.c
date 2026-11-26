/* 1ST (S3 V1.001): the system library, 0x06021190-0x06021363 (its version string, then 6 functions; 9 Nov 2026):
 * the interrupt handlers. A handler is registered per vector in a table (0x06029CB0); the CPU's vector itself is
 * set through the BIOS (its routine pointers at 0x06000300 set, 0x06000304 get) to that vector's stub (a table at
 * 0x0602101C; the stubs are hand-written code at 0x060213AC, left as they are), which calls the registered handler
 * with MACL, PR and MACH saved. Both run with interrupts masked (level 15), the level as it was afterwards.
 * The original is compiled without optimisation. */
#include "sf3.h"
#include "1st_cdfs.h"

#define SYS_HANDLERS   ((u32 *)0x06029CB0)                  /* the registered handler per vector */
#define SYS_STUBS      ((const u32 *)0x0602101C)            /* the vector stub per vector */
#define sys_bios_set   (*(void (**)(s32, u32))0x06000300)    /* BIOS: set a CPU vector */
#define sys_bios_get   (*(u32 (**)(s32))0x06000304)          /* BIOS: a CPU vector */

ORIG(0x060212B4) s32 sys_irq_level(void);
ORIG(0x060212EC) void sys_irq_level_set(s32 level);
ORIG(0x06021338) void sys_sr_set(u32 sr);
ORIG(0x06021348) u32 sys_sr_get(void);

/* registers handler for vector n (0: none) and points the CPU's vector at its stub (or 0) */
ORIG(0x060211BC) void sys_irq_handler_set(s32 n, u32 handler)
{
    s32 level = sys_irq_level();
    u32 stub;
    sys_irq_level_set(15);
    SYS_HANDLERS[n] = handler;
    if (!handler) stub = 0;
    else stub = SYS_STUBS[n];
    sys_bios_set(n, stub);
    sys_irq_level_set(level);
}

/* the handler registered for vector n; none: the CPU's vector as the BIOS has it */
ORIG(0x06021248) u32 sys_irq_handler(s32 n)
{
    s32 level = sys_irq_level();
    u32 h;
    sys_irq_level_set(15);
    h = SYS_HANDLERS[n];
    if (!h) h = sys_bios_get(n);
    sys_irq_level_set(level);
    return h;
}

/* the CPU's interrupt level (SR bits 4-7) */
ORIG(0x060212B4) s32 sys_irq_level(void)
{
    return (sys_sr_get() & 0xF0) >> 4;
}

/* sets the CPU's interrupt level */
ORIG(0x060212EC) void sys_irq_level_set(s32 level)
{
    sys_sr_set((sys_sr_get() & 0xFFFFFF0F) | level << 4);
}

/* the status register (one instruction each, as 1st.c's frame wait) */
ORIG(0x06021338) void sys_sr_set(u32 sr)
{
    SF3_SR_SET(sr);
}

ORIG(0x06021348) u32 sys_sr_get(void)
{
    u32 sr;
    SF3_SR_GET(sr);
    return sr;
}

/* the SCU's interrupt mask changed (1ST's own copy of the BIOS routine, among the hand-written interrupt code after the
 * library; 26 Nov 2026: in C, the PC's dispatch needing it by address): with every interrupt masked (SR 0xF0), the
 * mask kept at 0x06000348 and-ed with keep and or-ed with set, written there and to the SCU's mask register
 * (0x25FE00A0); when bit 15 of keep | set is clear, 1 to the A-bus interrupt acknowledge (0x25FE00A8); the status
 * register back. Returns the mask register's address (r0 as the original leaves it) */
ORIG(0x0602137C) u32 sys_scu_mask(u32 keep, u32 set)
{
    u32 sr, m;
    SF3_SR_GET(sr);
    SF3_SR_SET(0xFFFFFFF0);
    m = (MEM32(0x06000348) & keep) | set;
    MEM32(0x06000348) = m;
    MEM32(0x25FE00A0) = m;
    if (!((keep | set) & 0x8000)) MEM32(0x25FE00A8) = 1;
    SF3_SR_SET(sr);
    return 0x25FE00A0;
}
