/* X039 (S3 V1.001): the PCM voice library, part 1 (0x060C0140-0x060C233C): the voice player's own entry points
 * (open / per-frame update / close / wait / state), the library's object layer (create, destroy, step, the
 * per-object wrappers that check the handle first) and the stream feeders that move a voice file's sectors into
 * the PCM buffer in sound RAM.
 *
 * The library is built from objects: a handle h is the address of a word that holds the address of the object's
 * state block P (pcm1_P). The state block carries, at +0x1C8..+0x210, the object's methods (a method table kept in
 * the state block itself: +0x200 start, +0x204 update, +0x208, +0x20C, +0x210), and at +0x34 a sub-block q with the
 * play parameters. Every public wrapper first checks the handle (0: error 0x504 through 0x060C25B4); a bad
 * parameter is error 0x503, a wrong state 0x202, a file-system failure 0x901.
 * The original is compiled without optimisation (every value through the stack, a frame pointer); the C keeps its
 * calls, its order and its memory accesses. */
#include "sf3.h"
#include "x039_lib.h"

/* function starts the list misses (reached through the method tables or by address only) */
ENTRY(0x060C02C8)
ENTRY(0x060C0440)
ENTRY(0x060C05D4)
ENTRY(0x060C07F0)
ENTRY(0x060C0838)
ENTRY(0x060C0888)
ENTRY(0x060C08F8)
ENTRY(0x060C0940)
ENTRY(0x060C0A18)
ENTRY(0x060C0A84)
ENTRY(0x060C0AF0)
ENTRY(0x060C0B38)
ENTRY(0x060C0B80)
ENTRY(0x060C0BC0)
ENTRY(0x060C0C08)
ENTRY(0x060C0C60)
ENTRY(0x060C0C88)
ENTRY(0x060C0D54)
ENTRY(0x060C0D7C)
ENTRY(0x060C0E2C)
ENTRY(0x060C0E54)
ENTRY(0x060C0E80)
ENTRY(0x060C0EDC)
ENTRY(0x060C0F38)
ENTRY(0x060C1044)
ENTRY(0x060C1A64)

/* the voice player's globals */
#define PCM1_ACTIVE   (*(volatile u8 *)0x06024600)    /* 1 while a voice file is open (also 1ST's "CD is streaming" flag) */
#define PCM1_FILE     (*(volatile u32 *)0x060C7394)   /* the open file (file system handle) */
#define PCM1_OBJ      (*(volatile u32 *)0x060C7390)   /* the player's object handle */
#define PCM1_STOPREQ  (*(volatile u32 *)0x060C7398)   /* set to stop: the frame callback closes the player */
#define PCM1_CFG      ((u32 *)0x060C7DF4)             /* the creation parameter block (5 words) */
#define PCM1_INLOAD   (*(volatile u32 *)0x060C7EE4)   /* 1: the library runs in loader mode (started by 0x060C19DC) */
#define PCM1_INITED   (*(volatile u32 *)0x060C7ED8)   /* the library's tables are set up */
#define PCM1_CUR      (*(volatile u32 *)0x060C7ED0)   /* the object being skipped through */
#define PCM1_CLR1     (*(volatile u32 *)0x060C7ED4)
#define PCM1_METHODS  0x060C7E08                      /* a table of 5 library callbacks (copied from 0x060C73B0) */

/* the object's state block, a field of it, a sub-block field */
#define pcm1_P(h)     (*(u8 **)(h))
#define pcm1_F(h, o)  (*(s32 *)(pcm1_P(h) + (o)))
#define pcm1_Q(h, o)  (*(s32 *)(pcm1_P(h) + 0x34 + (o)))
#define pcm1_VCALL(h, o, ret, args)  ((ret (*) args)(*(u32 *)(pcm1_P(h) + (o))))

/* calls out */
#define pcm1_div       CALLF(0x06020E14, s32, (s32, s32))          /* 1ST's signed divide */
#define pcm1_err       CALLF(0x060C25B4, s32, (s32))               /* report an error code */
#define pcm1_state     CALLF(0x060C0DE0, s32, (u32))
#define pcm1_sys120D8  CALLF(FN1ST(0x060120D8), void, (void))
#define pcm1_wait      CALLF(FN1ST(0x060111C0), void, (s32))              /* wait a frame (n) */
#define pcm1_f_open    CALLF(FN1ST(0x06011AA8), u32, (u32))               /* file system: open file id */
#define pcm1_f_seek    CALLF(FN1ST(0x06019CD0), void, (u32, u32, u32))
#define pcm1_f_close   CALLF(FN1ST(0x06019C98), void, (u32))
#define pcm1_f_reset   CALLF(FN1ST(0x0601A344), void, (u32))
#define pcm1_cb_set    CALLF(FN1ST(0x06010C64), void, (u32, u32))         /* register a frame callback */
#define pcm1_cb_clr    CALLF(FN1ST(0x06010D14), void, (u32))
#define pcm1_print     CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))    /* text at (x, y) */
#define pcm1_tab_reset CALLF(0x060C03DC, s32, (void))
#define pcm1_lib_init  CALLF(0x060C19DC, s32, (void))
#define pcm1_create    CALLF(0x060C1A9C, u32, (u32 *, u32))
#define pcm1_c0FDC     CALLF(0x060C0FDC, s32, (u32, s32))
#define pcm1_c09D0     CALLF(0x060C09D0, s32, (u32, s32))
#define pcm1_c0C34     CALLF(0x060C0C34, s32, (u32, s32))
#define pcm1_c0768     CALLF(0x060C0768, s32, (u32))
#define pcm1_c0420     CALLF(0x060C0420, s32, (void))
#define pcm1_c0748     CALLF(0x060C0748, s32, (void))
#define pcm1_c06C8     CALLF(0x060C06C8, void, (u32))
#define pcm1_c02D8     CALLF(0x060C02D8, void, (void))
#define pcm1_c07B0     CALLF(0x060C07B0, s32, (u32))
#define pcm1_c1D34     CALLF(0x060C1D34, s32, (u32))
#define pcm1_c27AC     CALLF(0x060C27AC, void, (void))
#define pcm1_c28A4     CALLF(0x060C28A4, s32, (void))
#define pcm1_c2930     CALLF(0x060C2930, s32, (void))
#define pcm1_c4338     CALLF(0x060C4338, void, (u32))
#define pcm1_c3238     CALLF(0x060C3238, s32, (u32))
#define pcm1_c29A4     CALLF(0x060C29A4, void, (u32))
#define pcm1_c333C     CALLF(0x060C333C, s32, (u32, s32))
#define pcm1_c3554     CALLF(0x060C3554, s32, (u32))
#define pcm1_c3084     CALLF(0x060C3084, s32, (u32))
#define pcm1_c2B9C     CALLF(0x060C2B9C, u32, (u32, u32 *))
#define pcm1_c41AC     CALLF(0x060C41AC, u32, (s32))               /* object number n (0..31), 0 if none */
#define pcm1_c3580     CALLF(0x060C3580, s32, (u32))
#define pcm1_c3A90     CALLF(0x060C3A90, s32, (u32, s32))
#define pcm1_c48C4     CALLF(0x060C48C4, s32, (u32, s32 *))
#define pcm1_c3530     CALLF(0x060C3530, u8 *, (u32))
#define pcm1_c350C     CALLF(0x060C350C, u8 *, (u32))
#define pcm1_c2644     CALLF(0x060C2644, s32, (u32, s32))
#define pcm1_c26DC     CALLF(0x060C26DC, s32, (u32, s32))
#define pcm1_c26F8     CALLF(0x060C26F8, s32, (u32, s32))
#define pcm1_c2714     CALLF(0x060C2714, s32, (u32, s32))
#define pcm1_c2730     CALLF(0x060C2730, s32, (u32, s32))
#define pcm1_c3E54     CALLF(0x060C3E54, s32, (u32, s32))
#define pcm1_c3E7C     CALLF(0x060C3E7C, s32, (u32, s32))
#define pcm1_c3EB4     CALLF(0x060C3EB4, s32, (u32))
#define pcm1_c3174     CALLF(0x060C3174, s32, (u32, s32))
#define pcm1_c4094     CALLF(0x060C4094, s32, (u32, s32))
#define pcm1_c40BC     CALLF(0x060C40BC, s32, (u32))
#define pcm1_c40D8     CALLF(0x060C40D8, u32, (void))
#define pcm1_c40F0     CALLF(0x060C40F0, s32, (void))
#define pcm1_c4158     CALLF(0x060C4158, void, (u32))
#define pcm1_c25F4     CALLF(0x060C25F4, s32, (void))
#define pcm1_c260C     CALLF(0x060C260C, s32, (u32, s32))
#define pcm1_c3260     CALLF(0x060C3260, void, (u32, s32 *, s32 *, s32 *))
#define pcm1_c3028     CALLF(0x060C3028, s32, (u32))
#define pcm1_c4AC0     CALLF(0x060C4AC0, void, (u32))
#define pcm1_c5224     CALLF(0x060C5224, s32, (u32, u32, u8 *, s32))
#define pcm1_c5104     CALLF(0x060C5104, s32, (u32, u8 *, s32))
#define pcm1_c5294     CALLF(0x060C5294, void, (u8 *))
#define pcm1_c1D94     CALLF(0x060C1D94, s32, (u32))
#define pcm1_c1FB4     CALLF(0x060C1FB4, s32, (u32))
#define pcm1_c10B8     CALLF(0x060C10B8, s32, (u32))
#define pcm1_c113C     CALLF(0x060C113C, s32, (u32))
#define pcm1_c1F30     CALLF(0x060C1F30, s32, (u32))
#define pcm1_c20C0     CALLF(0x060C20C0, s32, (u32))
#define pcm1_c1A24     CALLF(0x060C1A24, void, (void))
#define pcm1_c1E18     CALLF(0x060C1E18, u32, (u32, u32, s32, s32, s32, s32))
#define pcm1_c50D8     CALLF(0x060C50D8, void, (void))
#define pcm1_c2520     CALLF(0x060C2520, void, (u32))
#define pcm1_c44B8     CALLF(0x060C44B8, s32, (void))
#define pcm1_c19E84    CALLF(FN1ST(0x06019E84), void, (u32, s32 *, s32 *, s32 *))
#define pcm1_sgl_D090  CALLF(FN1ST(0x0600D090), s32, (void))
#define pcm1_memcpy    CALLF(0x06020F08, void, (u32, u32, u32))
#define pcm1_f_read    CALLF(FN1ST(0x0601A188), s32, (u32, s32, s32, s32))   /* file system: read n sectors (file, count, ?, bytes) */
#define pcm1_f_poll    CALLF(FN1ST(0x0601A45C), s32, (u32))
#define pcm1_f_stat    CALLF(FN1ST(0x0601A3B0), void, (u32, s32 *, s32 *))
#define pcm1_f_flush   CALLF(FN1ST(0x0601A294), s32, (u32, s32))
#define pcm1_f_mode    CALLF(FN1ST(0x0601A6C4), void, (u32, s32))
#define pcm1_f_mode2   CALLF(FN1ST(0x0601A5F4), void, (u32, s32))

ORIG(0x060C0140) s32 pcm_open(u32 file, u32 sector);
ORIG(0x060C0274) void pcm_frame(void);
ORIG(0x060C02C8) void pcm_hook_set(void);
ORIG(0x060C02D8) void pcm_close(void);
ORIG(0x060C0350) void pcm_wait_end(void);
ORIG(0x060C03AC) s32 pcm_status(void);
ORIG(0x060C03DC) s32 pcm_tab_clear(void);
ORIG(0x060C0420) void pcm_lib_down(void);
ORIG(0x060C0440) u32 pcm_obj_create(u32 *cfg);
ORIG(0x060C05D4) void pcm_obj_destroy(u32 h);
ORIG(0x060C0634) s32 pcm_obj_step(u32 h);
ORIG(0x060C06C8) void pcm_obj_update(u32 h);
ORIG(0x060C0748) s32 pcm_c0748(void);
ORIG(0x060C0768) void pcm_obj_start(u32 h);
ORIG(0x060C07B0) void pcm_w_07B0(u32 h);
ORIG(0x060C07F0) void pcm_w_07F0(u32 h, s32 a);
ORIG(0x060C0838) s32 pcm_w_0838(u32 h);
ORIG(0x060C0888) s32 pcm_w_0888(u32 h);
ORIG(0x060C08F8) void pcm_w_08F8(u32 h, s32 a);
ORIG(0x060C0940) void pcm_w_0940(u32 h, s32 a);
ORIG(0x060C0988) void pcm_w_0988(u32 h, s32 a);
ORIG(0x060C09D0) void pcm_w_09D0(u32 h, s32 a);
ORIG(0x060C0A18) void pcm_w_0A18(u32 h, s32 a);
ORIG(0x060C0A84) void pcm_w_0A84(u32 h, s32 a);
ORIG(0x060C0AF0) void pcm_w_0AF0(u32 h, s32 a);
ORIG(0x060C0B38) void pcm_w_0B38(u32 h, s32 a);
ORIG(0x060C0B80) void pcm_w_0B80(u32 h);
ORIG(0x060C0BC0) void pcm_w_0BC0(u32 h, s32 a);
ORIG(0x060C0C08) void pcm_w_0C08(u32 h, s32 a);
ORIG(0x060C0C34) void pcm_w_0C34(u32 h, s32 a);
ORIG(0x060C0C60) void pcm_w_0C60(u32 h);
ORIG(0x060C0C88) void pcm_active_kill(void);
ORIG(0x060C0D54) s32 pcm_w_0D54(void);
ORIG(0x060C0D7C) void pcm_w_0D7C(u32 h, s32 a);
ORIG(0x060C0DE0) s32 pcm_state(u32 h);
ORIG(0x060C0E2C) s32 pcm_w_0E2C(void);
ORIG(0x060C0E54) void pcm_w_0E54(u32 h, s32 a);
ORIG(0x060C0E80) s32 pcm_w_0E80(u32 h, s32 *a, s32 *b);
ORIG(0x060C0EDC) void pcm_w_0EDC(u32 h, s32 a);
ORIG(0x060C0F38) s32 pcm_w_0F38(u32 h, s32 a);
ORIG(0x060C0FA8) s32 pcm_m_zero(u32 h, s32 a);
ORIG(0x060C0FC4) void pcm_m_nop(u32 h, s32 a);
ORIG(0x060C0FDC) void pcm_w_0FDC(u32 h, s32 a);
ORIG(0x060C102C) void pcm_m_nop2(u32 h, s32 a);
ORIG(0x060C1044) s32 pcm_w_1044(u32 h);
ORIG(0x060C10B8) s32 pcm_flush_a(u32 h);
ORIG(0x060C113C) s32 pcm_feed_a(u32 h);
ORIG(0x060C16E0) s32 pcm_run_a(u32 h);
ORIG(0x060C179C) s32 pcm_skip_a(u32 h, s32 n);
ORIG(0x060C19DC) void pcm_lib_load(void);
ORIG(0x060C1A24) void pcm_methods_init(void);
ORIG(0x060C1A64) void pcm_lib_unload(void);
ORIG(0x060C1A9C) u32 pcm_make(u32 *cfg, u32 file);
ORIG(0x060C1D34) void pcm_w_1D34(u32 h);
ORIG(0x060C1D94) void pcm_rewind(u32 h);
ORIG(0x060C1E18) u32 pcm_obj_new(u32 unused, u32 a, s32 b, s32 c, s32 d, s32 e);
ORIG(0x060C1ED8) void pcm_set_mode(u32 h, s32 v);
ORIG(0x060C1F30) s32 pcm_flush_b(u32 h);
ORIG(0x060C1FB4) void pcm_m_1FB4(u32 h);
ORIG(0x060C1FDC) s32 pcm_m_1FDC(u32 h);
ORIG(0x060C2004) s32 pcm_run_b(u32 h);
ORIG(0x060C20C0) s32 pcm_feed_b(u32 h);
ORIG(0x060C233C) s32 pcm_m_233C(u32 h, s32 a);

/* opens voice file `file` at sector `sector` (the file system, the stream set up from the creation block): the
 * player object is created and started. -1 when a file is already open or the file does not open; on a failed
 * create the file is closed again, the error text "PCM Create Error" shown at (10, 10), and 0 returned (as success) */
ORIG(0x060C0140) s32 pcm_open(u32 file, u32 sector)
{
    u32 f, h;
    u32 *cfg;
    if (PCM1_ACTIVE != 0)
        return -1;
    pcm1_sys120D8();
    pcm1_wait(1);
    f = pcm1_f_open(file);
    PCM1_FILE = f;
    if (f == 0)
        return -1;
    pcm1_f_seek(f, sector, 0);
    PCM1_ACTIVE = 1;
    pcm1_tab_reset();
    pcm1_lib_init();
    cfg = PCM1_CFG;
    cfg[0] = 0x060C73DC;
    cfg[1] = 0x060C75F4;
    cfg[2] = 0x800;
    cfg[3] = 0x25A7C000;
    cfg[4] = 0x2000;
    h = pcm1_create(cfg, f);
    PCM1_OBJ = h;
    if (h != 0) {
        pcm1_c0FDC(h, 0);
        pcm1_F(h, 0x1E8) = 100;
        pcm1_c09D0(h, 0x2000);
        pcm1_cb_set(0x060C02C8, 0);
        pcm1_c0C34(h, 0);
        pcm1_c0768(h);
        return 0;
    }
    pcm1_f_close(f);
    pcm1_c0420();
    PCM1_ACTIVE = 0;
    pcm1_print(0x060C0130, 10, 10);
    return 0;
}

/* the per-frame callback: the library's service call, the object updated; when its state is 5 (done) or -1, or a
 * stop was requested, the player is closed and the request cleared */
ORIG(0x060C0274) void pcm_frame(void)
{
    s32 s;
    u32 h;
    pcm1_c0748();
    h = PCM1_OBJ;
    pcm1_c06C8(h);
    s = pcm1_state(h);
    if (s == 5 || s == -1 || PCM1_STOPREQ != 0) {
        pcm1_c02D8();
        PCM1_STOPREQ = 0;
    }
}

/* the frame callback hook: 0x0600433C holds pcm_frame's address (the system calls it each frame) */
ORIG(0x060C02C8) void pcm_hook_set(void)
{
    *(u32 *)0x0600433C = 0x060C0274;
}

/* closes the player if a file is open: the file reset, the object stopped and destroyed, the file closed, the
 * frame callback removed, the library shut down; nothing open afterwards */
ORIG(0x060C02D8) void pcm_close(void)
{
    if (PCM1_ACTIVE != 0) {
        u32 f = PCM1_FILE;
        u32 h = PCM1_OBJ;
        pcm1_f_reset(f);
        pcm1_c07B0(h);
        pcm1_c1D34(h);
        pcm1_f_close(f);
        pcm1_cb_clr(0x060C02C8);
        pcm1_c0420();
        PCM1_OBJ = 0;
        PCM1_ACTIVE = 0;
    }
}

/* waits (frame by frame, at most 210 frames) for the clip to end; then asks the callback to close the player and
 * waits for it to do so */
ORIG(0x060C0350) void pcm_wait_end(void)
{
    s32 n = 0;
    for (;;) {
        if (PCM1_ACTIVE == 0)
            return;
        pcm1_wait(1);
        if (n > 0xD1 && pcm1_state(PCM1_OBJ) != 2)
            break;
        n++;
    }
    PCM1_STOPREQ = 1;
    while (PCM1_STOPREQ != 0)
        ;
}

/* the player's state (0 when nothing is open) */
ORIG(0x060C03AC) s32 pcm_status(void)
{
    if (PCM1_ACTIVE == 0)
        return 0;
    return pcm1_state(PCM1_OBJ);
}

/* clears three library words (the skip bookkeeping) and calls the table reset; returns 1 */
ORIG(0x060C03DC) s32 pcm_tab_clear(void)
{
    MEM32(0x060C7ED8) = 0;
    MEM32(0x060C7ED4) = 0;
    MEM32(0x060C7ED0) = 0;
    pcm1_c27AC();
    return 1;
}

/* shuts the library down (its result) */
ORIG(0x060C0420) void pcm_lib_down(void)
{
    pcm1_c28A4();
}

/* creates an object from a creation block cfg {pool?, a, b>0, c, d>0}: an incomplete block is error 0x503 (0).
 * The block for the allocator (cfg[1], cfg[2], cfg[3], cfg[4], flags 1, 1, 0, 7, 0, 0x1000, 0x800) is built on the
 * stack; on success the object's methods are set (+0x1C8 0, +0x200..+0x210), and the object returned */
ORIG(0x060C0440) u32 pcm_obj_create(u32 *cfg)
{
    u32 blk[12];
    u32 h;
    if (cfg == 0) {
        pcm1_err(0x503);
        return 0;
    }
    if (cfg[0] == 0 || cfg[1] == 0 || (s32)cfg[2] <= 0 || cfg[3] == 0 || (s32)cfg[4] <= 0) {
        pcm1_err(0x503);
        return 0;
    }
    blk[0] = cfg[1];
    blk[1] = cfg[2];
    blk[9] = 0;
    blk[10] = 0x1000;
    blk[11] = 0x800;
    blk[4] = 1;
    blk[5] = 1;
    blk[2] = cfg[3];
    blk[3] = cfg[4];
    blk[6] = 0;
    blk[7] = 7;
    blk[8] = 0;
    h = pcm1_c2B9C(cfg[0], blk);
    if (h == 0)
        return h;
    pcm1_F(h, 0x1C8) = 0;
    pcm1_F(h, 0x200) = 0x060C3554;
    pcm1_F(h, 0x204) = 0x060C0634;
    pcm1_F(h, 0x208) = 0x060C0FA8;
    pcm1_F(h, 0x20C) = 0x060C0FC4;
    pcm1_F(h, 0x210) = 0x060C102C;
    return h;
}

/* destroys an object (0: error 0x504; one with a live +0x1C8 flag: error 0x202 first) */
ORIG(0x060C05D4) void pcm_obj_destroy(u32 h)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    if (pcm1_F(h, 0x1C8) != 0)
        pcm1_err(0x202);
    pcm1_c3084(h);
}

/* one step of an object: the clock call, the state; at state 5 the counter at +0x44 is decremented and, while it
 * stays above 0, the next block is started (3238 gives its number); returns the state */
ORIG(0x060C0634) s32 pcm_obj_step(u32 h)
{
    s32 s, v;
    pcm1_c4338(h);
    s = pcm1_state(h);
    if (s == 5) {
        pcm1_F(h, 0x44) = pcm1_F(h, 0x44) - 1;
        if (pcm1_F(h, 0x44) > 0) {
            v = pcm1_c3238(h);
            pcm1_c29A4(h);
            pcm1_c333C(h, v);
            s = pcm1_c3554(h);
        }
    }
    return s;
}

/* updates one object (its +0x204 method), or all of the 32 object slots when h is 0 */
ORIG(0x060C06C8) void pcm_obj_update(u32 h)
{
    s32 i;
    u32 o;
    if (h == 0) {
        for (i = 0; i <= 31; i++) {
            o = pcm1_c41AC(i);
            if (o != 0)
                pcm1_VCALL(o, 0x204, void, (u32))(o);
        }
    } else {
        pcm1_VCALL(h, 0x204, void, (u32))(h);
    }
}

/* the library's service call (its result) */
ORIG(0x060C0748) s32 pcm_c0748(void)
{
    return pcm1_c2930();
}

/* starts an object (its +0x200 method); h 0: error 0x504 */
ORIG(0x060C0768) void pcm_obj_start(u32 h)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_VCALL(h, 0x200, s32, (u32))(h);
}

/* wrappers: h 0 is error 0x504, otherwise the library call with the same arguments */
ORIG(0x060C07B0) void pcm_w_07B0(u32 h)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c3580(h);
}

ORIG(0x060C07F0) void pcm_w_07F0(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c3A90(h, a);
}

/* a value the library reports for h (0 for a bad handle) */
ORIG(0x060C0838) s32 pcm_w_0838(u32 h)
{
    s32 v;
    if (h == 0) {
        pcm1_err(0x504);
        return 0;
    }
    pcm1_c48C4(h, &v);
    return v;
}

/* the field at +44 of the object's record, 0 while that record's state (+4) is -1, 0, 2 */
ORIG(0x060C0888) s32 pcm_w_0888(u32 h)
{
    u8 *r;
    s32 s;
    if (h == 0) {
        pcm1_err(0x504);
        return 0;
    }
    r = pcm1_c3530(h);
    s = *(s32 *)(r + 4);
    if (s >= -1 && (s <= 0 || s == 2))
        return 0;
    return *(s32 *)(r + 44);
}

ORIG(0x060C08F8) void pcm_w_08F8(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c2644(h, a);
}

ORIG(0x060C0940) void pcm_w_0940(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c26DC(h, a);
}

ORIG(0x060C0988) void pcm_w_0988(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c26F8(h, a);
}

ORIG(0x060C09D0) void pcm_w_09D0(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c2714(h, a);
}

/* sets the record field at +16 / +20 (a value 0..7; else error 0x503) */
ORIG(0x060C0A18) void pcm_w_0A18(u32 h, s32 a)
{
    u8 *r;
    if (h == 0) {
        pcm1_err(0x504);
        return;
    }
    if (a < 0 || a > 7) {
        pcm1_err(0x503);
        return;
    }
    r = pcm1_c350C(h);
    *(s32 *)(r + 16) = a;
}

ORIG(0x060C0A84) void pcm_w_0A84(u32 h, s32 a)
{
    u8 *r;
    if (h == 0) {
        pcm1_err(0x504);
        return;
    }
    if (a < 0 || a > 7) {
        pcm1_err(0x503);
        return;
    }
    r = pcm1_c350C(h);
    *(s32 *)(r + 20) = a;
}

ORIG(0x060C0AF0) void pcm_w_0AF0(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c3E54(h, a);
}

ORIG(0x060C0B38) void pcm_w_0B38(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c3E7C(h, a);
}

ORIG(0x060C0B80) void pcm_w_0B80(u32 h)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c3EB4(h);
}

ORIG(0x060C0BC0) void pcm_w_0BC0(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    pcm1_c3174(h, a);
}

ORIG(0x060C0C08) void pcm_w_0C08(u32 h, s32 a)
{
    pcm1_c2730(h, a);
}

ORIG(0x060C0C34) void pcm_w_0C34(u32 h, s32 a)
{
    pcm1_c4094(h, a);
}

ORIG(0x060C0C60) void pcm_w_0C60(u32 h)
{
    pcm1_c40BC(h);
}

/* the first of the 32 object slots that holds an object other than the current one (c40D8) is handled
 * by its kind (c40F0): kinds 0 and 1 run the object's c4158 routine, 3 is error 0x302, others error 0x605 */
ORIG(0x060C0C88) void pcm_active_kill(void)
{
    u32 o = 0;
    u32 cur = pcm1_c40D8();
    s32 i;
    s32 k;
    for (i = 0; i <= 31; i++) {
        o = pcm1_c41AC(i);
        if (o == cur || o == 0)
            continue;
        break;
    }
    k = pcm1_c40F0();
    switch (k) {
    case 0:
    case 1:
        pcm1_c4158(o);
        break;
    case 3:
        pcm1_err(0x302);
        break;
    default:
        pcm1_err(0x605);
        break;
    }
}

ORIG(0x060C0D54) s32 pcm_w_0D54(void)
{
    return pcm1_c40F0();
}

/* a method call (+0x20C) with a > 0 (else error 0x503) */
ORIG(0x060C0D7C) void pcm_w_0D7C(u32 h, s32 a)
{
    if (h == 0)
        { pcm1_err(0x504); return; }
    if (a <= 0)
        { pcm1_err(0x503); return; }
    pcm1_VCALL(h, 0x20C, s32, (u32, s32))(h, a);
}

/* the object's state (word +4 of its record, 0x060C3530); h 0: error 0x504 and -1 */
ORIG(0x060C0DE0) s32 pcm_state(u32 h)
{
    u8 *r;
    if (h == 0) {
        pcm1_err(0x504);
        return -1;
    }
    r = pcm1_c3530(h);
    return *(s32 *)(r + 4);
}

ORIG(0x060C0E2C) s32 pcm_w_0E2C(void)
{
    return pcm1_c25F4();
}

ORIG(0x060C0E54) void pcm_w_0E54(u32 h, s32 a)
{
    pcm1_c260C(h, a);
}

/* three-argument wrapper returning the value the library stores for it (0 for a bad handle) */
ORIG(0x060C0E80) s32 pcm_w_0E80(u32 h, s32 *a, s32 *b)
{
    s32 v;
    if (h == 0) {
        pcm1_err(0x504);
        return 0;
    }
    pcm1_c3260(h, &v, a, b);
    return v;
}

ORIG(0x060C0EDC) void pcm_w_0EDC(u32 h, s32 a)
{
    if (h == 0) {
        pcm1_err(0x504);
        return;
    }
    if (a < 0) {
        pcm1_err(0x503);
        return;
    }
    pcm1_c333C(h, a);
}

/* a method call (+0x208) with a > 0 (else error 0x503), 0 for errors */
ORIG(0x060C0F38) s32 pcm_w_0F38(u32 h, s32 a)
{
    if (h == 0) {
        pcm1_err(0x504);
        return 0;
    }
    if (a <= 0) {
        pcm1_err(0x503);
        return 0;
    }
    return pcm1_VCALL(h, 0x208, s32, (u32, s32))(h, a);
}

/* object methods that do nothing: +0x208 returns 0, +0x20C and +0x210 return */
ORIG(0x060C0FA8) s32 pcm_m_zero(u32 h, s32 a)
{
    return 0;
}

ORIG(0x060C0FC4) void pcm_m_nop(u32 h, s32 a)
{
}

ORIG(0x060C0FDC) void pcm_w_0FDC(u32 h, s32 a)
{
    if (h == 0) {
        pcm1_err(0x504);
        return;
    }
    pcm1_VCALL(h, 0x210, s32, (u32, s32))(h, a);
}

ORIG(0x060C102C) void pcm_m_nop2(u32 h, s32 a)
{
}

/* 1 when h is bad, has no c3028, or its state is -1 or 5 (finished); else 0 */
ORIG(0x060C1044) s32 pcm_w_1044(u32 h)
{
    s32 s;
    if (h == 0) {
        pcm1_err(0x504);
        return 1;
    }
    if (pcm1_c3028(h) == 0)
        return 1;
    s = pcm1_state(h);
    if (s == -1 || s == 5)
        return 1;
    return 0;
}

/* the stream's first fill, variant a: the sectors from +0x1E4 up to +0x1E8 (the file's size in sectors) are
 * flushed from the file system's buffer (0x0601A294); a negative result is error 0x901 (returned); else 0 */
ORIG(0x060C10B8) s32 pcm_flush_a(u32 h)
{
    s32 n, r;
    n = pcm1_F(h, 0x1E8) - pcm1_F(h, 0x1E4);
    if (n > 0) {
        r = pcm1_f_flush(pcm1_F(h, 0x1CC), n);
        if (r < 0) {
            pcm1_err(0x901);
            return r;
        }
    }
    return 0;
}

/* the stream feeder (variant a): when the object is playing (state 4, stage 5) 1; while loading (stage 0..1,
 * +0x70 zero) it reads the first 0x800-byte block from the file (stage 1), polls the read (error 0x901: -1) and
 * when finished or at the block's end bumps the block counter (+0x1E4), sets stage 2 and notifies (0x060C4AC0);
 * otherwise it reads the next stretch (sectors counted by the free room before the play position) from the file
 * into the PCM buffer, tracks the sectors read (+0x1DC bytes expected, +0x1E0 seen), passes them on (0x060C333C)
 * and the block (0x060C5224), and at the end advances +0x1E4 by the sectors read, returns 1 after 0x060C5104 /
 * 0x060C5294; else 0 */
ORIG(0x060C113C) s32 pcm_feed_a(u32 h)
{
    u8 *P = pcm1_P(h);
    u8 *q = P + 0x34;
    s32 r, x, y, a40, a44;
    s32 o16, o20, o24;
    s32 n28, n32, n48, c52, c56, r9;

    if (*(s32 *)(q + 4) == 4 && *(s32 *)(q + 0x168) == 5)
        return 1;
    if (*(s32 *)(q + 0x168) <= 1 && *(s32 *)(q + 0x3C) == 0) {
        if (pcm1_F(h, 0x1D8) == 0) {
            r = pcm1_f_read(pcm1_F(h, 0x1CC), 1, *(s32 *)(q + 0x160), 0x800);
            if (r < 0) {
                pcm1_err(0x901);
                return -1;
            }
            pcm1_F(h, 0x1DC) = 0x800;
            pcm1_F(h, 0x1D8) = 1;
            *(s32 *)(q + 0x168) = 1;
        }
        if (pcm1_F(h, 0x1D8) == 1) {
            r = pcm1_f_poll(pcm1_F(h, 0x1CC));
            if (r < 0) {
                pcm1_err(0x901);
                return -1;
            }
            pcm1_f_stat(pcm1_F(h, 0x1CC), &a40, &a44);
            if (a44 >= pcm1_F(h, 0x1DC) || r == 0) {
                pcm1_F(h, 0x1D8) = 0;
                pcm1_F(h, 0x1E4) = pcm1_F(h, 0x1E4) + 1;
                *(s32 *)(q + 0x168) = 2;
                pcm1_c4AC0(h);
            }
            return 0;
        }
        return 0;
    }

    if (pcm1_F(h, 0x1D8) == 0) {
        pcm1_c3260(h, &o16, &o20, &o24);
        if (o20 > 0x7FF) {
            n28 = o20 / 2048;
            c52 = *(s32 *)(q + 0x17C) / 2048;
            x = *(s32 *)(q + 0x17C);
            if (*(s32 *)(q + 0x24) == 2 && *(s32 *)(q + 0x16C) == 0) {
                y = *(s32 *)(q + 0x188);
                y = y - pcm1_div(y, x) * x;
                c56 = y / 2048;
            } else {
                y = *(s32 *)(q + 0x3C);
                y = y - pcm1_div(y, x) * x;
                c56 = y / 2048;
            }
            n28 = (n28 > c52 - c56) ? c52 - c56 : n28;
            if (n28 <= 0)
                return 0;
            n32 = n28 * 0x800;
            r = pcm1_f_read(pcm1_F(h, 0x1CC), n28, o16, n32);
            if (r < 0) {
                pcm1_err(0x901);
                return -1;
            }
            pcm1_F(h, 0x1DC) = n32;
            pcm1_F(h, 0x1D8) = 1;
            pcm1_F(h, 0x1E0) = 0;
        }
    }
    if (pcm1_F(h, 0x1D8) == 1) {
        r = pcm1_f_poll(pcm1_F(h, 0x1CC));
        if (r < 0) {
            pcm1_err(0x901);
            return -1;
        }
        pcm1_f_stat(pcm1_F(h, 0x1CC), &a40, &a44);
        if (a44 > 0) {
            n48 = a44 - pcm1_F(h, 0x1E0);
            pcm1_F(h, 0x1E0) = a44;
            if (n48 > 0) {
                pcm1_c333C(h, n48);
                r9 = *(s32 *)(q + 0x5C);
                if (*(s32 *)(q + 0x24) == 2 && *(s32 *)(q + 0x16C) == 0) {
                    if (*(s32 *)(q + 0x188) <= r9)
                        o20 = pcm1_c5224(h, (u32)(P + 4), q, n48);
                } else {
                    if (*(s32 *)(q + 0x3C) <= r9)
                        o20 = pcm1_c5224(h, (u32)(P + 4), q, n48);
                }
            }
        }
        if (a44 >= pcm1_F(h, 0x1DC) || r == 0) {
            pcm1_F(h, 0x1D8) = 0;
            pcm1_F(h, 0x1E4) = pcm1_F(h, 0x1E4) + pcm1_F(h, 0x1DC) / 2048;
            if (*(s32 *)(q + 0x170) == 0 && pcm1_c5104(h, q, o20) == 1)
                return 1;
            pcm1_c5294(q);
            return 1;
        }
    }
    return 0;
}

/* one frame of the player (variant a): the first call flushes the file buffer (a failure returns that), then
 * the feeder runs, the clock step, and at state 5 the counter at +0x44 counts down: while above 0 the rewind
 * 0x060C1D94 and the next start 0x060C1FB4 follow. Returns the state (or the start's result) */
ORIG(0x060C16E0) s32 pcm_run_a(u32 h)
{
    s32 r;
    if (pcm1_F(h, 0x1D4) == 0) {
        r = pcm1_c10B8(h);
        if (r != 0)
            return r;
        pcm1_F(h, 0x1D4) = 1;
    }
    pcm1_c113C(h);
    pcm1_c4338(h);
    r = pcm1_state(h);
    if (r == 5) {
        pcm1_F(h, 0x44) = pcm1_F(h, 0x44) - 1;
        if (pcm1_F(h, 0x44) > 0) {
            pcm1_c1D94(h);
            r = pcm1_c1FB4(h);
        }
    }
    return r;
}

/* skips forward n bytes (n / 2048 sectors): the stage is forced to 2, the feeder (0x060C113C) run until that many
 * block counts passed, the previous stage restored; returns the bytes skipped (0 for none or a flush failure) */
ORIG(0x060C179C) s32 pcm_skip_a(u32 h, s32 n)
{
    u8 *P = pcm1_P(h);
    u8 *q = P + 0x34;
    s32 sectors, saved, start, add;
    s32 o16, o20, o24, left, per, tgt;
    s32 want;

    sectors = n / 2048;
    if (sectors == 0)
        return 0;
    saved = *(s32 *)(q + 4);
    *(s32 *)(q + 4) = 2;
    start = pcm1_F(h, 0x1E4);
    PCM1_CUR = h;
    if (pcm1_F(h, 0x1D4) == 0) {
        if (pcm1_c10B8(h) != 0) {
            *(s32 *)(q + 4) = saved;
            PCM1_CUR = 0;
            return 0;
        }
        pcm1_F(h, 0x1D4) = 1;
    }
    if (start == 0) {
        add = 1;
        for (;;) {
            if (pcm1_F(h, 0x1E4) == add)
                break;
            if (pcm1_c113C(h) < 0) {
                *(s32 *)(q + 4) = saved;
                PCM1_CUR = 0;
                return 0;
            }
        }
    } else {
        add = 0;
    }
    pcm1_c3260(h, &o16, &o20, &o24);
    per = o20 / 2048;
    if (*(s32 *)(q + 0x24) == 2)
        per = per * 2;
    want = sectors;
    if (want > add + per) {
        want = add + per;
    } else {
        want = want - add;
        left = *(s32 *)(q + 0x180) / 2048;
        want = pcm1_div(want, left) * left;
        want = want + add;
    }
    tgt = start + want;
    for (;;) {
        if (pcm1_F(h, 0x1E4) == tgt)
            break;
        if (pcm1_c113C(h) < 0)
            break;
    }
    *(s32 *)(q + 4) = saved;
    PCM1_CUR = 0;
    return (pcm1_F(h, 0x1E4) - start) * 0x800;
}

/* switches the library to loader mode: the flag at 0x060C7EE4, the table setup, the object tables cleared, then
 * the system call at 0x0600D090 (its result) */
ORIG(0x060C19DC) void pcm_lib_load(void)
{
    MEM32(0x060C7EE4) = 1;
    pcm1_c50D8();
    pcm1_c2520(0x060C739C);
    pcm1_sgl_D090();
}

/* once (not in loader mode): copies the 5 library callbacks (20 bytes at 0x060C73B0) to 0x060C7E08 */
ORIG(0x060C1A24) void pcm_methods_init(void)
{
    if (PCM1_INLOAD == 0)
        pcm1_memcpy(0x060C7E08, 0x060C73B0, 20);
}

/* leaves loader mode: the flag cleared, the callbacks recopied, the library call 0x060C44B8 (its result) */
ORIG(0x060C1A64) void pcm_lib_unload(void)
{
    PCM1_INLOAD = 0;
    pcm1_c1A24();
    pcm1_c44B8();
}

/* creates a stream object on file handle `file` from the creation block cfg {pool, a, b>0, c, d>0} (the first
 * call sets the library up); errors are 0x503 (0 returned). The object is created through 0x060C1E18 (the same
 * call in both modes), its methods set (+0x1C8 1, +0x200 run_a-ish 0x060C1FB4, +0x204 0x060C1FDC, +0x208 0x060C233C,
 * +0x20C 0x060C1ED8, +0x210 0x060C2498), its size taken from 0x06019E84 (+0x1E8 sectors), the stage fields cleared
 * (+0x1D4, +0x1D8, +0x1E4), the file stored (+0x1CC) with a buffer count 0x14 (+0x1D0) and the file mode set
 * (+0x1EC = 0 in loader mode, else 2). Returns the object */
ORIG(0x060C1A9C) u32 pcm_make(u32 *cfg, u32 file)
{
    u32 p;
    s32 o12, o16, o20;
    if (PCM1_INITED == 0) {
        pcm1_c1A24();
        PCM1_INITED = 1;
    }
    if (file == 0) {
        pcm1_err(0x503);
        return 0;
    }
    if (cfg == 0) {
        pcm1_err(0x503);
        return 0;
    }
    if (cfg[0] == 0 || cfg[1] == 0 || (s32)cfg[2] <= 0 || cfg[3] == 0 || (s32)cfg[4] <= 0) {
        pcm1_err(0x503);
        return 0;
    }
    p = pcm1_c1E18(file, cfg[0], cfg[1], cfg[2], cfg[3], cfg[4]);
    if (p == 0)
        return p;
    pcm1_F(p, 0x1C8) = 1;
    pcm1_F(p, 0x200) = 0x060C1FB4;
    pcm1_F(p, 0x204) = 0x060C1FDC;
    pcm1_F(p, 0x208) = 0x060C233C;
    pcm1_F(p, 0x20C) = 0x060C1ED8;
    pcm1_F(p, 0x210) = 0x060C2498;
    pcm1_c19E84(file, &o12, &o16, &o20);
    pcm1_F(p, 0x1E8) = o16;
    pcm1_F(p, 0x1D4) = 0;
    pcm1_F(p, 0x1D8) = 0;
    pcm1_F(p, 0x1E4) = 0;
    pcm1_F(p, 0x1CC) = file;
    pcm1_F(p, 0x1D0) = 0x14;
    pcm1_f_mode(pcm1_F(p, 0x1CC), pcm1_F(p, 0x1D0));
    if (PCM1_INLOAD == 0)
        pcm1_F(p, 0x1EC) = 2;
    else
        pcm1_F(p, 0x1EC) = 0;
    pcm1_f_mode2(pcm1_F(p, 0x1CC), pcm1_F(p, 0x1EC));
    return p;
}

/* releases a stream object (its +0x1C8 flag must be 1: else error 0x202), through 0x060C3084; h 0: error 0x504 */
ORIG(0x060C1D34) void pcm_w_1D34(u32 h)
{
    if (h == 0) {
        pcm1_err(0x504);
        return;
    }
    if (pcm1_F(h, 0x1C8) != 1)
        pcm1_err(0x202);
    pcm1_c3084(h);
}

/* rewinds a stream: the file's buffer reset (0x0601A344), the file seeked to its start, the stage and block
 * counters cleared, the object's reset call 0x060C29A4 */
ORIG(0x060C1D94) void pcm_rewind(u32 h)
{
    pcm1_f_reset(pcm1_F(h, 0x1CC));
    pcm1_f_seek(pcm1_F(h, 0x1CC), 0, 0);
    pcm1_F(h, 0x1D4) = 0;
    pcm1_F(h, 0x1E4) = 0;
    pcm1_c29A4(h);
}

/* the allocator call for a stream object: the parameter block {c, d, e, f, 1, 1, 0, 7, 0, 0, 0x1000, 0x800}
 * is built on the stack (the first argument is unused); returns 0x060C2B9C(a, block) */
ORIG(0x060C1E18) u32 pcm_obj_new(u32 unused, u32 a, s32 b, s32 c, s32 d, s32 e)
{
    s32 blk[12];
    blk[0] = b;
    blk[1] = c;
    blk[9] = 0;
    blk[10] = 0x1000;
    blk[11] = 0x800;
    blk[4] = 1;
    blk[5] = 1;
    blk[2] = d;
    blk[3] = e;
    blk[6] = 0;
    blk[7] = 7;
    blk[8] = 0;
    return pcm1_c2B9C(a, (u32 *)blk);
}

/* sets the file mode: +0x1D0 = v, and the file system told (0x0601A6C4) */
ORIG(0x060C1ED8) void pcm_set_mode(u32 h, s32 v)
{
    pcm1_F(h, 0x1D0) = v;
    pcm1_f_mode(pcm1_F(h, 0x1CC), pcm1_F(h, 0x1D0));
}

/* the stream's first fill, variant b (same as 0x060C10B8) */
ORIG(0x060C1F30) s32 pcm_flush_b(u32 h)
{
    s32 n, r;
    n = pcm1_F(h, 0x1E8) - pcm1_F(h, 0x1E4);
    if (n > 0) {
        r = pcm1_f_flush(pcm1_F(h, 0x1CC), n);
        if (r < 0) {
            pcm1_err(0x901);
            return r;
        }
    }
    return 0;
}

/* method +0x200: 0x060C3554 (its result) */
ORIG(0x060C1FB4) void pcm_m_1FB4(u32 h)
{
    pcm1_c3554(h);
}

/* method +0x204: the library callback 4 (0x060C7E0C) called with h */
ORIG(0x060C1FDC) s32 pcm_m_1FDC(u32 h)
{
    return ((s32 (*)(u32))MEM32(PCM1_METHODS + 4))(h);
}

/* one frame of the player (variant b): as 0x060C16E0 with the b feeder (0x060C20C0) and flush (0x060C1F30) */
ORIG(0x060C2004) s32 pcm_run_b(u32 h)
{
    s32 r;
    if (pcm1_F(h, 0x1D4) == 0) {
        r = pcm1_c1F30(h);
        if (r != 0)
            return r;
        pcm1_F(h, 0x1D4) = 1;
    }
    pcm1_c20C0(h);
    pcm1_c4338(h);
    r = pcm1_state(h);
    if (r == 5) {
        pcm1_F(h, 0x44) = pcm1_F(h, 0x44) - 1;
        if (pcm1_F(h, 0x44) > 0) {
            pcm1_c1D94(h);
            r = pcm1_c1FB4(h);
        }
    }
    return r;
}

/* the stream feeder (variant b): nothing while all of the file's sectors (+0x1E8) are in (+0x1E4); else it starts
 * a read of up to +0x1D0 sectors of room (whole sectors only, error 0x901 returns -1), and while a read runs it
 * passes the newly arrived bytes on (0x060C333C); returns 1 once the read is complete (the sectors counted into
 * +0x1E4), else 0 */
ORIG(0x060C20C0) s32 pcm_feed_b(u32 h)
{
    s32 o4, o8, o12, n16, n20, r24, o28, o32, n36;
    if (pcm1_F(h, 0x1E4) >= pcm1_F(h, 0x1E8))
        return 0;
    if (pcm1_F(h, 0x1D8) == 0) {
        pcm1_c3260(h, &o4, &o8, &o12);
        if (o8 > 0x7FF) {
            if (o8 >= pcm1_F(h, 0x1D0) * 0x800)
                n20 = pcm1_F(h, 0x1D0) * 0x800;
            else
                n20 = o8;
            n16 = n20 / 2048;
            n20 = n16 * 0x800;
            r24 = pcm1_f_read(pcm1_F(h, 0x1CC), n16, o4, n20);
            if (r24 < 0) {
                pcm1_err(0x901);
                return -1;
            }
            pcm1_F(h, 0x1DC) = n20;
            pcm1_F(h, 0x1D8) = 1;
            pcm1_F(h, 0x1E0) = 0;
        }
    }
    if (pcm1_F(h, 0x1D8) == 1) {
        r24 = pcm1_f_poll(pcm1_F(h, 0x1CC));
        if (r24 < 0) {
            pcm1_err(0x901);
            return -1;
        }
        pcm1_f_stat(pcm1_F(h, 0x1CC), &o28, &o32);
        if (o32 > 0) {
            n36 = o32 - pcm1_F(h, 0x1E0);
            pcm1_F(h, 0x1E0) = o32;
            if (n36 > 0)
                pcm1_c333C(h, n36);
        }
        if (o32 >= pcm1_F(h, 0x1DC) || r24 == 0) {
            pcm1_F(h, 0x1D8) = 0;
            pcm1_F(h, 0x1E4) = pcm1_F(h, 0x1E4) + pcm1_F(h, 0x1DC) / 2048;
            return 1;
        }
    }
    return 0;
}

/* method +0x208: the library callback 5 (0x060C7E10) called with (h, a) */
ORIG(0x060C233C) s32 pcm_m_233C(u32 h, s32 a)
{
    return ((s32 (*)(u32, s32))MEM32(PCM1_METHODS + 8))(h, a);
}
