/* X009 (S3 V1.001): the opening movie player: the player's own start-up and callbacks (0x0603700C-0x060373AC, mvp_),
 * the library's object wrappers and the file-backed ("GFS ") stream object, part 1 (0x0603700C-0x060385FC) */
#include "sf3.h"
#include "x009_lib.h"
#include "widescreen.h"    /* the PC's widescreen (W2): a film at 4:3 with black side bars (mvp_play) */

/* starts our list misses: callbacks reached only through a registered address, and the library's entry points
 * nothing inside X009 calls (an object's methods, and the API wrappers) */
ENTRY(0x06037368)
ENTRY(0x060374A4)
ENTRY(0x060374D8)
ENTRY(0x060374F0)
ENTRY(0x060375F4)
ENTRY(0x060376DC)
ENTRY(0x06037708)
ENTRY(0x060377AC)
ENTRY(0x060377F0)
ENTRY(0x06037820)
ENTRY(0x06037850)
ENTRY(0x06037880)
ENTRY(0x06037898)
ENTRY(0x06037954)
ENTRY(0x060379B8)
ENTRY(0x060379F4)
ENTRY(0x06037B0C)
ENTRY(0x06037B94)
ENTRY(0x06037BC4)
ENTRY(0x06037BDC)
ENTRY(0x06037C14)
ENTRY(0x06037C50)
ENTRY(0x06037D70)
ENTRY(0x06037DA0)
ENTRY(0x06037DD0)
ENTRY(0x06037E1C)
ENTRY(0x06037E68)
ENTRY(0x06037E80)
ENTRY(0x06037E98)
ENTRY(0x06037EC8)
ENTRY(0x06037F1C)

/* A stream is a handle (a pointer to a pointer): *h is its object. Fields of the object, by offset:
 * +0x04.. a block (+0x0C/+0x10 the picture buffer and its size, +0x1C a setting 0-7), +0x38.. a block (+0x3C the
 * state, 2 = started, 5 = stopped; +0x8C/+0x90 the data written and read), +0x180 a pointer to a block (+0x04 size
 * word, +0x18 "has data"), +0x184 the kind tag ('MEM ' memory, 'GFS ' disc file), +0x188.. the file side
 * (+0x188 the file, +0x18C sectors a read, +0x190 started, +0x194 a read pending, +0x198/+0x19C/+0x1A0/+0x1A4
 * counters), +0x1B0..+0x1C8 the methods (start, ?, ..). */
#define MV1_F(h, off)     (*(s32 *)(*(u32 *)(h) + (off)))        /* a field of the object of handle h */
#define MV1_VCALL(h, off, ret, args) ((ret (*) args)(*(u32 *)(*(u32 *)(h) + (off)))) /* its method at off */

/* the player's work areas (all RAM) */
#define MVP_WAIT   (*(volatile s32 *)0x0603D3C8)  /* 1 while the player waits for the interrupt handler's go */
#define MVP_SYNC   (*(volatile s32 *)0x0603D3C4)  /* 1 while the picture copy runs, the handler clears it */
#define MVP_STOP   (*(volatile s32 *)0x0603D3CC)  /* set by the error callback: ends the playback */
#define MVP_PICA   (*(s32 *)0x0603D408)           /* the picture's source address while copying */
#define MVP_PICB   (*(s32 *)0x0603D400)           /* its destination */
#define MVP_PICB0  (*(s32 *)0x0603D404)           /* the destination when a frame starts (VDP2 RAM) */
#define MVP_LINEB  (*(s32 *)0x060B5410)           /* bytes of one picture line */
#define MVP_ROWS1  (*(u32 *)0x060B95F0)           /* line copies done before the sync point */
#define MVP_ROWS2  (*(u32 *)0x060B95EC)           /* line copies done after it */
#define MVP_PAD    (*(volatile u16 *)0x060214AC)  /* the pad's pressed buttons */

/* foreign functions (the system, SGL, the CD library, the movie library) */
#define mvp_f111C0   CALLF(FN1ST(0x060111C0), void, (s32))
#define mvp_f0E6F2   CALLF(FN1ST(0x0600E6F2), void, (void))
#define mvp_f0CF84   CALLF(FN1ST(0x0600CF84), void, (s32, s32, u32))
#define mvp_f0DED0   CALLF(FN1ST(0x0600DED0), void, (u32, u32))
#define mvp_f0E6E8   CALLF(FN1ST(0x0600E6E8), void, (void))
#define mvp_f0D1A8   CALLF(FN1ST(0x0600D1A8), void, (s32))
#define mvp_f0A2A0   CALLF(FN1ST(0x0600A2A0), void, (s32))
#define mvp_f0A234   CALLF(0x0600A234, void, (s32, u32))
#define mvp_f0D1C8   CALLF(FN1ST(0x0600D1C8), void, (u32, u32, u32, u32))
#define mvp_f0D1E8   CALLF(FN1ST(0x0600D1E8), void, (s32))
#define mvp_f09D0C   CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define mvp_f0D108   CALLF(FN1ST(0x0600D108), void, (s32, s32))
#define mvp_f0E722   CALLF(FN1ST(0x0600E722), void, (void))
#define mvp_f120D8   CALLF(FN1ST(0x060120D8), void, (void))
#define mvp_f10C64   CALLF(FN1ST(0x06010C64), void, (u32, s32))   /* registers a callback */
#define mvp_f10D14   CALLF(FN1ST(0x06010D14), void, (u32))        /* unregisters it */
#define mvp_f172DC   CALLF(FN1ST(0x060172DC), void, (s32, u32))   /* sets an interrupt vector */
#define mvp_f11AA8   CALLF(FN1ST(0x06011AA8), u32 *, (u32))       /* opens the file: its handle */
#define mvp_f19C98   CALLF(FN1ST(0x06019C98), void, (u32 *))      /* closes it */
#define mvp_f1A84C   CALLF(FN1ST(0x0601A84C), void, (u32, u32))
#define mvp_f16E04   CALLF(FN1ST(0x06016E04), void, (s32, s32, s32)) /* copies one line of the picture */
#define mvp_start    CALLF(0x06037378, void, (void))
#define mvp_c_libstart CALLF(0x060374B4, s32, (void))
#define mvp_c_run    CALLF(0x06037698, void, (void))
#define mvp_errcb    CALLF(0x06037BAC, void, (u32, u32))
#define mvp_open     CALLF(0x060373AC, u32 *, (u32 *))
#define mvp_cb_frame 0x0603734C
#define mvp_cb_err   0x06037368
#define mvp_cb_irq   0x060374A4
#define mvp_irq_old  FN1ST(0x0601032C)
#define mvp_scu_fn   (*(void (**)(s32, s32))0x06000344)   /* the system's interrupt-mask routine */

/* the library */
#define mv_err        CALLF(0x06038594, s32, (u32))        /* reports an error code */
#define mv_last_err   CALLF(0x060385FC, s32, (void))
#define mv_set_errcb  CALLF(0x0603860C, void, (u32, u32))
#define mv_set_mode   CALLF(0x06038624, s32, (s32))
#define mv_lib_init   CALLF(0x06038688, void, (void))
#define mv_lib_exit   CALLF(0x0603875C, s32, (void))
#define mv_new        CALLF(0x060388B4, u32 *, (u32, u32, u32 *)) /* creates a stream: handle */
#define mv_free       CALLF(0x06038B20, s32, (u32 *))
#define mv_info       CALLF(0x06038BB4, s32, (u32 *, s32 *, s32 *, s32 *))
#define mv_consume    CALLF(0x06038C2C, void, (u32 *, s32))
#define mv_obj_a      CALLF(0x06038E10, u32 *, (u32 *))     /* the block at +0x04 */
#define mv_obj_b      CALLF(0x06038E1C, u32 *, (u32 *))     /* the block at +0x38 */
#define mv_obj_c      CALLF(0x06038E28, u32 *, (u32 *))     /* the block at *(+0x180) */
#define mv_obj_state2 CALLF(0x06038E38, void, (u32 *))
#define mv_avail      CALLF(0x06038DC0, s32, (u32 *))
#define mv_buffered_w CALLF(0x06038DD8, s32, (u32 *))
#define mv_unread     CALLF(0x06037738, s32, (u32 *))
#define mv_tick_all   CALLF(0x0603883C, void, (void))
#define mv_slot       CALLF(0x06039A20, u32 *, (s32))       /* the handle in slot i, or 0 */
#define mv_slot_free  CALLF(0x06039B1C, void, (u32 *))
#define mv_set_f38    CALLF(0x06038658, void, (u32 *, s32))
#define mv_wait_one   CALLF(0x060399EC, s32, (u32 *))
#define mv_active_f   CALLF(0x06039928, s32, (void))
#define mv_status     CALLF(0x06039938, s32, (void))
#define mv_pause      CALLF(0x060390A8, s32, (u32 *))
#define mv_control    CALLF(0x060392EC, s32, (u32 *, s32))
#define mv_set_6c     CALLF(0x060396AC, void, (u32 *, u32))
#define mv_set_2c     CALLF(0x060396BC, s32, (u32 *, u32))
#define mv_set_30     CALLF(0x060396E0, s32, (u32 *, u32))
#define mv_set_range  CALLF(0x06039704, s32, (u32 *, u32, u32))
#define mv_set_7c     CALLF(0x06039734, void, (u32 *, u32))
#define mv_set_84     CALLF(0x06039744, void, (u32 *, u32))
#define mv_set_0c     CALLF(0x06039764, void, (u32 *, u32))
#define mv_set_g918   CALLF(0x06039918, s32, (u32))
#define mv_f8EA0      CALLF(0x06038EA0, s32, (void))
#define mv_f8ED0      CALLF(0x06038ED0, s32, (void))
#define mv_pos_conv   CALLF(0x0603B1B4, s32, (u32 *, s32))
#define mv_stat       CALLF(0x0603A958, s32, (u32 *, s32 *, s32 *))
#define mv_msg_out    CALLF(0x0603B3A8, void, (u32))
#define mv_buf_set    CALLF(0x0603796C, s32, (u32 *, u32, s32))
#define mv_state      CALLF(0x06037A54, s32, (u32 *))
#define mv_start_obj  CALLF(0x060376B0, s32, (u32 *))
#define mv_update     CALLF(0x06037644, void, (u32 *))
#define mv_ready      CALLF(0x06037AB4, s32, (u32 *))
#define mv_done       CALLF(0x06037B44, void, (u32 *))
#define mv_gfs_open   CALLF(0x06037F70, u32 *, (u32 *, u32))
#define mv_gfs_close  CALLF(0x060380F0, s32, (u32 *))
#define mv_data_c     CALLF(0x06037A84, u32 *, (u32 *))
#define mv_read_n     CALLF(0x06037CA8, s32, (u32 *))
#define mv_call_6c    CALLF(0x06037D40, s32, (u32 *, s32))
#define mv_gfs_new    CALLF(0x06038140, u32 *, (u32, u32, u32, u32, u32, u32, u32))
#define mv_gfs_ahead  CALLF(0x060381BC, void, (u32 *))
#define mv_gfs_pump   CALLF(0x06038268, void, (u32 *))
#define mv_next_frame CALLF(0x0603A438, s32, (u32 *))
#define cd_f19E84     CALLF(FN1ST(0x06019E84), s32, (u32, s32 *, s32 *, s32 *))  /* file info */
#define cd_f1A6C4     CALLF(FN1ST(0x0601A6C4), s32, (u32, s32))
#define cd_f1A5F4     CALLF(FN1ST(0x0601A5F4), s32, (u32, s32))
#define cd_f1A294     CALLF(FN1ST(0x0601A294), s32, (u32, s32))
#define cd_f1A188     CALLF(FN1ST(0x0601A188), s32, (u32, s32, s32, s32))
#define cd_f1A45C     CALLF(FN1ST(0x0601A45C), s32, (u32))
#define cd_f1A3B0     CALLF(FN1ST(0x0601A3B0), s32, (u32, s32 *, s32 *))
#define cd_f1A048     CALLF(FN1ST(0x0601A048), s32, (u32, s32, s32, s32))
#define cd_f19F58     CALLF(FN1ST(0x06019F58), s32, (u32))

/* the interrupt vector 0x43 handler: lets the waiting player go */
ORIG(0x060374A4) void mvp_irq_cb(void)
{
    MVP_WAIT = 0;
}

/* the error callback: ends the playback */
ORIG(0x06037368) void mvp_error_cb(void)
{
    MVP_STOP = 1;
}

/* the registered frame callback: runs the library's tick, then lets the picture copy go on */
ORIG(0x0603734C) void mvp_frame_cb(void)
{
    mvp_c_run();
    MVP_SYNC = 0;
}

/* the player's set-up: starts the library and gives it and the CD library the error callback */
ORIG(0x06037378) void mvp_lib_start(void)
{
    mvp_c_libstart();
    mvp_errcb(mvp_cb_err, 0);
    mvp_f1A84C(mvp_cb_err, 0);
}

/* opens a movie: a stream over file `file` with the player's buffers (a table of six words), waits for its first
 * data (at most 100 tries), reads the picture size from its header, sets where the picture goes in VDP2 RAM and
 * the copy sizes; the handle, or 0 */
ORIG(0x060373AC) u32 *mvp_open_stream(u32 *file)
{
    u32 blk[6];
    u32 *h;
    s32 i;
    u32 *c;
    u32 w, ht, pitch;
    blk[0] = 0x060B5420;
    blk[1] = 0x41CC;
    blk[2] = 0x06083410;
    blk[3] = 0x32000;
    blk[4] = 0x25A70000;
    blk[5] = 0x8000;
    h = mv_gfs_open(blk, (u32)file);
    if (h == 0) return 0;
    mv_call_6c(h, 0x18);
    i = 0;
    do {
        if (mv_read_n(h) >= 0) break;
        i++;
    } while (i <= 99);
    if (i == 100) return 0;
    c = mv_data_c(h);
    w = c[8];
    *(u32 *)0x0603D40C = w;
    pitch = w << 2;
    ht = c[7];
    *(u32 *)0x060B95EC = ht;
    MVP_LINEB = (s32)pitch;
    *(u32 *)0x060B95F0 = ht >> 1;
    *(u32 *)0x0603D404 = ((((u32)(0xF0 - ht) >> 1) << 8) * 2 + ((u32)(0x140 - w) >> 1)) * 4 + 0x25E04000;
    mv_buf_set(h, 0x0603D410, (s32)pitch);
    return h;
}

/* plays the movie file `file` (a handle to open): sets up the screen, runs the start-up, then per frame updates
 * the stream and, when a picture is ready, copies it line by line to VDP2 RAM in two halves around the
 * interrupt sync; ends at the stop flag, the stream's end (state 5) or, if `skippable`, the Start button.
 * Returns 1 when skipped, else 0; the system state is restored afterwards */
ORIG(0x0603700C) s32 mvp_play(u32 file, s32 skippable)
{
    s32 result = 0;
    u32 *fh, *m;
    u32 i;
    WIDE_BARS(1);           /* (W2, the PC) NBG0's 512-wide bitmap holds the film's 4:3 frame: black side bars while it plays */
    mvp_f111C0(1);
    MVP_STOP = 0;
    mvp_f0E6F2();
    mvp_f0CF84(0x40, 2, 0x25E00000);
    mvp_f0DED0(0x25E5BE00, 0x8000);
    mvp_f0E6E8();
    mvp_f0D1A8(0);
    mvp_f0A2A0(1);
    mvp_f0A234(0, 0x80000);
    mvp_f0D1C8(0x44444444, 0x44444444, 0x44444444, 0x44444444);
    mvp_f0D1E8(0);
    mvp_f09D0C(1, 5);
    mvp_f0D108(1, 0);
    mvp_f0E722();
    mvp_f120D8();
    *(u8 *)0x06024600 = 2;
    *(u8 *)0x060FFC1B = 1;
    mvp_f10C64(mvp_cb_frame, 0);
    mvp_start();
    mvp_f172DC(0x43, mvp_cb_irq);
    MEM32(0x25FE0090) = 0x7A;
    MEM32(0x25FE0098) = 0x101;
    mvp_scu_fn(-9, 0);
    fh = mvp_f11AA8(file);
    if (fh == 0) {
        WIDE_BARS(0);
        return 0;
    }
    m = mvp_open(fh);
    if (m) {
        mv_start_obj(m);
        do {
            mv_update(m);
            if (mv_ready(m) == 1) {
                MVP_WAIT = 1;
                while (MVP_WAIT != 0) {}
                MVP_SYNC = 1;
                MVP_PICA = 0x0603D410;
                MVP_PICB = MVP_PICB0;
                MEM32(0x25F80010) = 0xEEEEEEEE;
                i = 0;
                if (i < MVP_ROWS1) {
                    do {
                        mvp_f16E04(MVP_PICB, MVP_PICA, MVP_LINEB);
                        MVP_PICA = MVP_PICA + MVP_LINEB;
                        MVP_PICB = MVP_PICB + 0x800;
                        i++;
                    } while (i < MVP_ROWS1);
                }
                MEM32(0x25F80010) = 0x44444444;
                while (MVP_SYNC != 0) {}
                MEM32(0x25F80018) = 0xEEEEEEEE;
                if (i < MVP_ROWS2) {
                    do {
                        mvp_f16E04(MVP_PICB, MVP_PICA, MVP_LINEB);
                        MVP_PICA = MVP_PICA + MVP_LINEB;
                        MVP_PICB = MVP_PICB + 0x800;
                        i++;
                    } while (i < MVP_ROWS2);
                }
                MEM32(0x25F80018) = 0x44444444;
                mv_done(m);
            }
            if (MVP_STOP != 0 || mv_state(m) == 5) break;
            if ((MVP_PAD & 0x800) != 0 && skippable != 0) { result = 1; break; }
        } while (1);
        mvp_f10D14(mvp_cb_frame);
        mv_gfs_close(m);
    }
    mvp_f19C98(fh);
    mvp_errcb(0, 0);
    mvp_f1A84C(0, 0);
    mvp_f172DC(0x43, mvp_irq_old);
    MEM32(0x25FE0090) = 0;
    MEM32(0x25FE0098) = 0x101;
    mvp_scu_fn(-9, 0);
    *(u8 *)0x060FFC1B = 0;
    *(u8 *)0x06024600 = 0;
    *(s32 *)0x0602831C = -1;
    *(s32 *)0x06028314 = -1;
    WIDE_BARS(0);
    return result;
}

/* starts the library's work area: clears the error code's flag, runs its set-up; returns 1 */
ORIG(0x060374B4) s32 mv_lib_start(void)
{
    *(s32 *)0x060B95F4 = 0;
    mv_lib_init();
    return 1;
}

/* ends the library: returns what its shut-down returns */
ORIG(0x060374D8) s32 mv_lib_end(void)
{
    return mv_lib_exit();
}

/* creates a memory-backed stream from a table of six non-zero words (a, b = the stream's own parameters,
 * c, d, e, f: sizes and buffers) and gives it its 'MEM ' methods; the handle. A bad table reports 0x503 */
ORIG(0x060374F0) u32 *mv_mem_open(u32 *p)
{
    u32 blk[13];   /* the callee reads 13 words; the last one is never set (the original's frame has it too) */
    u32 *h;
    if (p == 0 || p[0] == 0 || p[1] == 0 || p[2] == 0 || p[3] == 0 || p[4] == 0 || p[5] == 0) {
        mv_err(0x503);
        return 0;
    }
    blk[0] = p[2];
    blk[1] = p[3];
    blk[2] = 0;
    blk[3] = 0;
    blk[4] = 0;
    blk[5] = 1;
    blk[6] = 0;
    blk[7] = 0;
    blk[8] = p[4];
    blk[9] = p[5];
    blk[10] = 0;
    blk[11] = 7;
    h = mv_new(p[0], p[1], blk);
    MV1_F(h, 0x184) = 0x4D454D20;
    MV1_F(h, 0x1B0) = 0x06038E38;
    MV1_F(h, 0x1B4) = 0x0603A438;
    MV1_F(h, 0x1B8) = 0x06037C90;
    MV1_F(h, 0x1BC) = 0x06037C9C;
    MV1_F(h, 0x1C0) = 0x06037E5C;
    MV1_F(h, 0x1C4) = 0x06037EF8;
    MV1_F(h, 0x1C8) = 0x06037F4C;
    return h;
}

/* frees a memory-backed stream (0x504 for no handle, 0x202 for another kind) */
ORIG(0x060375F4) s32 mv_mem_close(u32 *h)
{
    if (h == 0) return mv_err(0x504);
    if (MV1_F(h, 0x184) != 0x4D454D20) mv_err(0x202);
    return mv_free(h);
}

/* runs the update method of stream h, of every stream when h is 0 */
ORIG(0x06037644) void mv_update_obj(u32 *h)
{
    s32 i;
    u32 *p;
    if (h == 0) {
        for (i = 0; i <= 31; i++) {
            p = mv_slot(i);
            if (p) MV1_VCALL(p, 0x1B4, void, (u32 *))(p);
        }
    } else {
        MV1_VCALL(h, 0x1B4, void, (u32 *))(h);
    }
}

/* the library's per-frame work (all streams) */
ORIG(0x06037698) void mv_run_all(void)
{
    mv_tick_all();
}

/* starts stream h (its method +0x1B0); 0x504 for no handle */
ORIG(0x060376B0) void mv_start(u32 *h)
{
    if (h == 0) {
        mv_err(0x504);
        return;
    }
    MV1_VCALL(h, 0x1B0, void, (u32 *))(h);
}

/* stops stream h (0x504 for no handle) */
ORIG(0x060376DC) s32 mv_stop(u32 *h)
{
    if (h == 0) return mv_err(0x504);
    return mv_pause(h);
}

/* a control request (a, b) on stream h; 0 and 0x504 for no handle */
ORIG(0x06037708) s32 mv_ctl(u32 *h, s32 a)
{
    if (h == 0) {
        mv_err(0x504);
        return 0;
    }
    return mv_control(h, a);
}

/* bytes of the stream still unread in its buffer; 0 for no handle (0x504), never below 0 */
ORIG(0x06037738) s32 mv_buffered(u32 *h)
{
    s32 a, b;
    u32 *c;
    if (h == 0) {
        mv_err(0x504);
        return 0;
    }
    mv_stat(h, &a, &b);
    c = mv_obj_c(h);
    if (c[6] != 0) {
        s32 lim = *(s32 *)((u8 *)mv_obj_b(h) + 0x11C);
        if (a > lim) a = lim;
        b = a;
    }
    if (b < 0) b = 0;
    return b;
}

/* sets the setting at +0x1C of the first block to n (0-7); 0x504 / 0x503 for no handle / out of range */
ORIG(0x060377AC) s32 mv_set_setting(u32 *h, u32 n)
{
    u32 *p;
    if (h == 0) return mv_err(0x504);
    if (n > 7) return mv_err(0x503);
    p = mv_obj_a(h);
    p[7] = n;
    return (s32)p;
}

/* setter (stream h, value) -> the library's +0x2C setter (0x504 for no handle) */
ORIG(0x060377F0) s32 mv_api_2c(u32 *h, u32 a)
{
    if (h == 0) return mv_err(0x504);
    return mv_set_2c(h, a);
}

/* setter (+0x30) */
ORIG(0x06037820) s32 mv_api_30(u32 *h, u32 a)
{
    if (h == 0) return mv_err(0x504);
    return mv_set_30(h, a);
}

/* setter of a range (+0x38+..): two values */
ORIG(0x06037850) s32 mv_api_range(u32 *h, u32 a, u32 b)
{
    if (h == 0) return mv_err(0x504);
    return mv_set_range(h, a, b);
}

/* sets the library-wide value at 0x060B... via 0x06039918 (no arguments checked) */
ORIG(0x06037880) void mv_api_g918(u32 a)
{
    mv_set_g918(a);
}

/* finds the first stream that is in a usable state and acts on the library status: 0 / 1 -> waits on that stream,
 * 2 -> error 0x605, 3 -> error 0x302, more -> 0x605 */
ORIG(0x06037898) void mv_dispatch(void)
{
    s32 i;
    u32 st;
    u32 *h = 0;
    mv_active_f();
    for (i = 0; i <= 31; i++) {
        h = mv_slot(i);
        if (h != 0) {
            st = mv_state(h) + 1;
            if (st <= 6) {
                if (st < 2 || st == 6) h = 0;
            }
            if (h != 0) break;
        }
    }
    st = mv_status();
    if (st > 3) mv_err(0x605);
    else if (st == 0 || st == 1) mv_wait_one(h);
    else if (st == 2) mv_err(0x605);
    else mv_err(0x302);
}

/* the library's status word */
ORIG(0x06037954) s32 mv_api_status(void)
{
    return mv_status();
}

/* gives stream h the picture buffer a of n bytes (0x504 for no handle, 0x503 for n <= 0): into the first block's
 * +0x0C and +0x10 */
ORIG(0x0603796C) s32 mv_set_buffer(u32 *h, u32 a, s32 n)
{
    u32 *p;
    if (h == 0) return mv_err(0x504);
    if (n <= 0) return mv_err(0x503);
    p = mv_obj_a(h);
    p[3] = a;
    p[4] = n;
    return (s32)p;
}

/* stream h's method +0x1BC (n must be > 0: else 0x503, no handle 0x504) */
ORIG(0x060379B8) s32 mv_api_1bc(u32 *h, s32 n)
{
    if (h == 0) return mv_err(0x504);
    if (n <= 0) return mv_err(0x503);
    return MV1_VCALL(h, 0x1BC, s32, (u32 *, s32))(h, n);
}

/* the pixel/word count a stream reports in its block's +0x08 (2 or less -> 0 when not above 2), or the
 * file side's value: the stream's data count at +0x8C of the first block when the data block has data, else the
 * second block's +0x38 (0x504 for no handle) */
ORIG(0x060379F4) s32 mv_data_count(u32 *h)
{
    u32 *b;
    u32 *c;
    if (h == 0) {
        mv_err(0x504);
        return 0;
    }
    b = mv_obj_b(h);
    if (b[1] <= 2) return 0;
    c = mv_obj_c(h);
    if (c[6] != 0) return c[14];
    return *(s32 *)((u8 *)b + 0x8C);
}

/* the stream's state (the second word of its +0x38 block); -1 and 0x504 for no handle */
ORIG(0x06037A54) s32 mv_get_state(u32 *h)
{
    if (h == 0) {
        mv_err(0x504);
        return -1;
    }
    return mv_obj_b(h)[1];
}

/* the stream's data block (the pointer at +0x180); 0 and 0x504 for no handle */
ORIG(0x06037A84) u32 *mv_get_data(u32 *h)
{
    if (h == 0) {
        mv_err(0x504);
        return 0;
    }
    return mv_obj_c(h);
}

/* "a picture is ready" (the +0x40 word of the +0x38 block, 1): for stream h; for h = 0 the first of the 32
 * stream slots that has it; 0 when none */
ORIG(0x06037AB4) s32 mv_get_ready(u32 *h)
{
    s32 i;
    u32 *p;
    if (h == 0) {
        for (i = 0; i <= 31; i++) {
            p = mv_slot(i);
            if (p && mv_obj_b(p)[2] == 1) return 1;
        }
        return 0;
    }
    return mv_obj_b(h)[2];
}

/* whether the +0x38 block's word at +0x18 (offset 0x50 in the object) is set; 0 and 0x504 for no handle */
ORIG(0x06037B0C) s32 mv_has_data(u32 *h)
{
    if (h == 0) {
        mv_err(0x504);
        return 0;
    }
    return mv_obj_b(h)[6] != 0;
}

/* frees stream h's slot, every slot when h is 0 */
ORIG(0x06037B44) void mv_release(u32 *h)
{
    s32 i;
    u32 *p;
    if (h == 0) {
        for (i = 0; i <= 31; i++) {
            p = mv_slot(i);
            if (p) mv_slot_free(p);
        }
    } else {
        mv_slot_free(h);
    }
}

/* the last error code */
ORIG(0x06037B94) s32 mv_api_last_err(void)
{
    return mv_last_err();
}

/* sets the error callback (function, argument) */
ORIG(0x06037BAC) void mv_api_errcb(u32 f, u32 a)
{
    mv_set_errcb(f, a);
}

/* sets the library's mode (3 starts the 0x0600FFA0 routine) */
ORIG(0x06037BC4) s32 mv_api_mode(s32 m)
{
    return mv_set_mode(m);
}

/* three values of stream h (info with two out pointers); the first; 0 and 0x504 for no handle */
ORIG(0x06037BDC) s32 mv_api_info(u32 *h, s32 *a, s32 *b)
{
    s32 first;
    if (h == 0) {
        mv_err(0x504);
        return 0;
    }
    mv_info(h, &first, a, b);
    return first;
}

/* consumes n bytes of stream h's data (n >= 0; 0x504 / 0x503 otherwise) */
ORIG(0x06037C14) void mv_api_consume(u32 *h, s32 n)
{
    if (h == 0) mv_err(0x504);
    else if (n < 0) mv_err(0x503);
    else mv_consume(h, n);
}

/* method +0x1B8 of stream h with n (> 0); else 0 after 0x504 / 0x503 */
ORIG(0x06037C50) s32 mv_api_1b8(u32 *h, s32 n)
{
    if (h == 0) {
        mv_err(0x504);
        return 0;
    }
    if (n > 0) return MV1_VCALL(h, 0x1B8, s32, (u32 *, s32))(h, n);
    mv_err(0x503);
    return 0;
}

/* the memory stream's method +0x1B8: reads nothing; 0 */
ORIG(0x06037C90) s32 mv_mem_m1b8(void)
{
    return 0;
}

/* the memory stream's method +0x1BC: nothing */
ORIG(0x06037C9C) void mv_mem_m1bc(void)
{
}

/* reads up to one 0x800-byte sector's worth through method +0x1B8 and, when that gave data, reads the rest the
 * data block says fits (size word >> 4, minus the sector, in whole sectors); returns the bytes read in all */
ORIG(0x06037CA8) s32 mv_read_ahead(u32 *h)
{
    s32 m, x, n;
    u32 *c;
    if (h == 0) {
        mv_err(0x504);
        return 0;
    }
    m = MV1_VCALL(h, 0x1B8, s32, (u32 *, s32))(h, 0x800);
    if (m > 0) {
        c = mv_obj_c(h);
        x = (s32)((u32)c[1] >> 4) - 0x800 + 0x7FF;
        n = x / 0x800;
        return MV1_VCALL(h, 0x1B8, s32, (u32 *, s32))(h, n * 0x800) + m;
    }
    return m;
}

/* the library's +0x6C setter for stream h (0x504 for no handle) */
ORIG(0x06037D40) void mv_api_6c(u32 *h, u32 a)
{
    if (h == 0) {
        mv_err(0x504);
        return;
    }
    mv_set_6c(h, a);
}

/* +0x7C setter */
ORIG(0x06037D70) void mv_api_7c(u32 *h, u32 a)
{
    if (h == 0) {
        mv_err(0x504);
        return;
    }
    mv_set_7c(h, a);
}

/* +0x84 setter */
ORIG(0x06037DA0) void mv_api_84(u32 *h, u32 a)
{
    if (h == 0) {
        mv_err(0x504);
        return;
    }
    mv_set_84(h, a);
}

/* sets the +0x38+0xC0 word of stream h to mode (0x504 for no handle; mode 2 reports 0x801 and goes on) */
ORIG(0x06037DD0) void mv_api_mode_set(u32 *h, s32 mode)
{
    if (h == 0) {
        mv_err(0x504);
        return;
    }
    if (mode == 2) mv_err(0x801);
    mv_set_f38(h, mode);
}

/* method +0x1C0 of stream h with mode (0x504 for no handle, 0x801 for mode 3) */
ORIG(0x06037E1C) s32 mv_api_1c0(u32 *h, s32 mode)
{
    if (h == 0) return mv_err(0x504);
    if (mode == 3) return mv_err(0x801);
    return MV1_VCALL(h, 0x1C0, s32, (u32 *, s32))(h, mode);
}

/* the memory stream's method +0x1C0: nothing */
ORIG(0x06037E5C) void mv_mem_m1c0(void)
{
}

/* library function 0x06038EA0 (claims the library's busy flag: 0, or -1 when taken) */
ORIG(0x06037E68) s32 mv_api_claim(void)
{
    return mv_f8EA0();
}

/* library function 0x06038ED0 (releases it) */
ORIG(0x06037E80) s32 mv_api_release(void)
{
    return mv_f8ED0();
}

/* the +0x0C setter (0x504 for no handle) */
ORIG(0x06037E98) void mv_api_0c(u32 *h, u32 a)
{
    if (h == 0) {
        mv_err(0x504);
        return;
    }
    mv_set_0c(h, a);
}

/* method +0x1C4 of stream h (0x504 for no handle) */
ORIG(0x06037EC8) s32 mv_api_1c4(u32 *h, s32 *p1, s32 *p2)
{
    if (h == 0) return mv_err(0x504);
    return MV1_VCALL(h, 0x1C4, s32, (u32 *, s32 *, s32 *))(h, p1, p2);
}

/* the memory stream's method +0x1C4: the bytes available into *p (when p is not 0) */
ORIG(0x06037EF8) void mv_mem_m1c4(u32 *h, s32 *p)
{
    if (p) *p = mv_avail(h);
}

/* method +0x1C8 of stream h (0x504 for no handle) */
ORIG(0x06037F1C) s32 mv_api_1c8(u32 *h, s32 *p1, s32 *p2)
{
    if (h == 0) return mv_err(0x504);
    return MV1_VCALL(h, 0x1C8, s32, (u32 *, s32 *, s32 *))(h, p1, p2);
}

/* the memory stream's method +0x1C8: the bytes buffered into *p (when p is not 0) */
ORIG(0x06037F4C) void mv_mem_m1c8(u32 *h, s32 *p)
{
    if (p) *p = mv_buffered_w(h);
}

/* creates a disc-file stream: p is a table of six non-zero words (as the memory stream's), file the file; makes
 * the stream over the file ('GFS ' methods), reads the file's information, starts its reading with the first
 * setting and the mode 2; the handle, or 0 (0x503 for a bad table or file) */
ORIG(0x06037F70) u32 *mv_gfs_open_impl(u32 *p, u32 file)
{
    s32 l0, l4, l8;
    u32 *h;
    if (file == 0 || p == 0 || p[0] == 0 || p[1] == 0 || p[2] == 0 || p[3] == 0 || p[4] == 0 || p[5] == 0) {
        mv_err(0x503);
        return 0;
    }
    h = mv_gfs_new(file, p[0], p[1], p[2], p[3], p[4], p[5]);
    if (h == 0) return 0;
    MV1_F(h, 0x184) = 0x47465320;
    MV1_F(h, 0x1B0) = 0x06038204;
    MV1_F(h, 0x1B4) = 0x0603821C;
    MV1_F(h, 0x1B8) = 0x060383B0;
    MV1_F(h, 0x1BC) = 0x06038194;
    MV1_F(h, 0x1C0) = 0x06038460;
    MV1_F(h, 0x1C4) = 0x060384A4;
    MV1_F(h, 0x1C8) = 0x060384F8;
    cd_f19E84(file, &l0, &l4, &l8);
    MV1_F(h, 0x1A4) = l4;
    MV1_F(h, 0x190) = 0;
    MV1_F(h, 0x194) = 0;
    MV1_F(h, 0x1A0) = 0;
    MV1_F(h, 0x188) = file;
    MV1_F(h, 0x18C) = 20;
    cd_f1A6C4(MV1_F(h, 0x188), MV1_F(h, 0x18C));
    MV1_F(h, 0x1A8) = 2;
    cd_f1A5F4(MV1_F(h, 0x188), MV1_F(h, 0x1A8));
    return h;
}

/* frees a disc-file stream (0x504 for no handle, 0x202 for another kind) */
ORIG(0x060380F0) s32 mv_gfs_close_impl(u32 *h)
{
    if (h == 0) return mv_err(0x504);
    if (MV1_F(h, 0x184) != 0x47465320) mv_err(0x202);
    return mv_free(h);
}

/* creates the stream object for a disc file from (file, a, b, c, d, e, f): the file isn't used itself, the
 * rest become the creation block (c, d, 0, 0, 0, 1, 0, 0, e, f, 0, 7) of mv_new(a, b); the handle */
ORIG(0x06038140) u32 *mv_gfs_new_impl(u32 file, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    u32 blk[13];   /* the callee reads 13 words; the last one is never set (the original's frame has it too) */
    blk[0] = c;
    blk[1] = d;
    blk[2] = 0;
    blk[3] = 0;
    blk[4] = 0;
    blk[5] = 1;
    blk[6] = 0;
    blk[7] = 0;
    blk[8] = e;
    blk[9] = f;
    blk[10] = 0;
    blk[11] = 7;
    return mv_new(a, b, blk);
}

/* sets how many sectors a read takes (n) and passes it to the CD library for the stream's file */
ORIG(0x06038194) s32 mv_gfs_set_sectors(u32 *h, s32 n)
{
    MV1_F(h, 0x18C) = n;
    return cd_f1A6C4(MV1_F(h, 0x188), MV1_F(h, 0x18C));
}

/* asks the CD library to read what remains of the file (size - read); reports 0x901 on an error */
ORIG(0x060381BC) void mv_gfs_read_rest(u32 *h)
{
    s32 left = MV1_F(h, 0x1A4) - MV1_F(h, 0x1A0);
    if (left > 0) {
        if (cd_f1A294(MV1_F(h, 0x188), left) < 0) mv_err(0x901);
    }
}

/* the disc stream's method +0x1B0: the memory stream's start */
ORIG(0x06038204) void mv_gfs_m1b0(u32 *h)
{
    mv_obj_state2(h);
}

/* the disc stream's method +0x1B4: on the first run asks for the rest of the file, then keeps the reading going
 * and runs the stream's next-frame work */
ORIG(0x0603821C) s32 mv_gfs_m1b4(u32 *h)
{
    if (MV1_F(h, 0x190) == 0) {
        mv_gfs_ahead(h);
        MV1_F(h, 0x190) = 1;
    }
    mv_gfs_pump(h);
    return mv_next_frame(h);
}

/* keeps the disc read going: while sectors remain to be asked for, starts a read when none is pending (as many
 * whole sectors as the stream has room for), and when one is pending polls it, passes the bytes that arrived on and
 * ends it once all of it has come or the CD library reports no more */
ORIG(0x06038268) void mv_gfs_pump_impl(u32 *h)
{
    s32 l0, l4, l8, l12, l16, n, x, lim, r10, r8;
    if (MV1_F(h, 0x1A0) >= MV1_F(h, 0x1A4)) return;
    if (MV1_F(h, 0x194) == 0) {
        mv_info(h, &l0, &l4, &l8);
        if (l4 > 0x7FF) {
            lim = MV1_F(h, 0x18C) * 0x800;
            x = l4 < lim ? l4 : lim;
            n = x / 0x800;
            r8 = n * 0x800;
            r10 = cd_f1A188(MV1_F(h, 0x188), n, l0, n * 0x800);
            if (r10 < 0) {
                mv_err(0x901);
                return;
            }
            MV1_F(h, 0x198) = r8;
            MV1_F(h, 0x194) = 1;
            MV1_F(h, 0x19C) = 0;
        }
    }
    if (MV1_F(h, 0x194) == 1) {
        r10 = cd_f1A45C(MV1_F(h, 0x188));
        if (r10 < 0) {
            mv_err(0x901);
            return;
        }
        cd_f1A3B0(MV1_F(h, 0x188), &l12, &l16);
        if (l16 > 0) {
            n = l16 - MV1_F(h, 0x19C);
            MV1_F(h, 0x19C) = l16;
            if (n > 0) mv_consume(h, n);
        }
        if (l16 >= MV1_F(h, 0x198) || r10 == 0) MV1_F(h, 0x194) = 0;
    }
}

/* the disc stream's method +0x1B8: reads up to `want` bytes now (whole sectors, at most what the stream has
 * room for): asks the CD library for them, passes them on and counts the sectors; returns the CD library's
 * result (or the byte count when nothing was asked) */
ORIG(0x060383B0) s32 mv_gfs_read(u32 *h, s32 want)
{
    s32 l0, l4, l8, x, n, r = 0;
    mv_info(h, &l0, &l4, &l8);
    if (l4 > 0x7FF) {
        x = want < l4 ? want : l4;
        n = x / 0x800;
        r = n * 0x800;
        if (n > 0) {
            r = cd_f1A048(MV1_F(h, 0x188), n, l0, n * 0x800);
            if (r < 0) {
                mv_err(0x901);
                return r;
            }
            mv_consume(h, r);
            MV1_F(h, 0x1A0) = MV1_F(h, 0x1A0) + n;
        }
    }
    return r;
}

/* the disc stream's method +0x1C0: sets the mode word at +0x1A8 (1 -> 2, 2 -> 0, anything else 3) and tells the
 * CD library */
ORIG(0x06038460) s32 mv_gfs_set_mode(u32 *h, s32 mode)
{
    s32 v;
    if (mode == 1) v = 2;
    else if (mode == 2) v = 0;
    else v = 3;
    MV1_F(h, 0x1A8) = v;
    return cd_f1A5F4(MV1_F(h, 0x188), MV1_F(h, 0x1A8));
}

/* the disc stream's method +0x1C4: the bytes available into *p1 (when not 0), and into *p2 (when not 0) the
 * same plus the CD library's sector count of the file in bytes */
ORIG(0x060384A4) void mv_gfs_m1c4(u32 *h, s32 *p1, s32 *p2)
{
    s32 v = mv_avail(h);
    if (p1) *p1 = v;
    if (p2) {
        s32 k = cd_f19F58(MV1_F(h, 0x188));
        *p2 = v + k * 0x800;
    }
}

/* the disc stream's method +0x1C8: the bytes buffered into *p1 (when not 0), and into *p2 (when not 0) the
 * position converted of (the +0x8C word + the CD library's sectors in bytes), less the same base */
ORIG(0x060384F8) void mv_gfs_m1c8(u32 *h, s32 *p1, s32 *p2)
{
    u8 *b = (u8 *)(*(u32 *)h) + 0x38;
    s32 base, k;
    base = mv_unread(h);
    if (p1) *p1 = mv_pos_conv(h, *(s32 *)(b + 0x54)) - base;
    if (p2) {
        k = cd_f19F58(MV1_F(h, 0x188));
        *p2 = mv_pos_conv(h, *(s32 *)(b + 0x54) + k * 0x800) - base;
    }
}

/* clears the error code, the error callback and its argument */
ORIG(0x06038570) void mv_err_reset(void)
{
    *(s32 *)0x060B96C0 = 0;
    *(s32 *)0x060B9604 = 0;
    *(s32 *)0x060B96C4 = 0;
}

/* reports an error code: when the library's debug output is on prints "Err ", the stage word, 0 and the code,
 * stores the code as the last error, and calls the error callback (with its argument and the code) if one is set */
ORIG(0x06038594) void mv_report(u32 code)
{
    void (*cb)(u32, u32);
    if (*(s32 *)0x060B96E0 != 0) {
        mv_msg_out(0x45727220);
        mv_msg_out((u16)*(u32 *)0x060B9600);
        mv_msg_out(0);
        mv_msg_out(code);
    }
    *(u32 *)0x060B96C0 = code;
    cb = *(void (**)(u32, u32))0x060B9604;
    if (cb) cb(*(u32 *)0x060B96C4, code);
}

/* the last error code */
ORIG(0x060385FC) s32 mv_get_last_err(void)
{
    return *(s32 *)0x060B96C0;
}
