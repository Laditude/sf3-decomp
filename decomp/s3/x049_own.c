/* X049 (S3 V1.001): the ending movie player's own code (0x06048D0C-0x060493A0, mvp_): the per-frame callback that
 * drives the stream and shows its pictures as VDP1 sprites, the vertical-blank callback, the play routine X1ENDING
 * calls per clip, the stream open and the sprite placement. The movie library it calls is generated (x049_lib.c). */
#include "sf3.h"
#include "x049_lib.h"

/* strings the original keeps inside the slots (debug texts: "Entry", "Init", "Error File Open", "Open", "Create",
 * "Start" after the frame callback; "Error Cpk Func" after the vblank callback; "CPK CRT ERR", the header texts and
 * "CPK LOD ERR" after the library-error callback's setter) */
KEEP(0x06048EC4)
KEEP(0x06049108)
KEEP(0x06049158)

/* ---- the player's work areas (all RAM, ours) ---- */
#define MVP_MODE     (*(s32 *)0x0604F390)           /* 1 playing, 3 ended (the frame callback stops acting) */
#define MVP_STATE    (*(s16 *)0x0604F39C)           /* 0 waiting for the first picture, 1 playing, 2 finished */
#define MVP_STATE2   (*(s16 *)0x0604F39E)           /* set to 1 with the first picture */
#define MVP_STREAM   (*(u32 **)0x0604F3A0)          /* the movie stream's handle */
#define MVP_FILE     (*(u32 *)0x0604F3A4)           /* the opened file's handle */
#define MVP_SMALL    (*(s32 *)0x0604F378)           /* 1: the picture is small (two textures taking turns) */
#define MVP_FLIP     (*(s32 *)0x0604F37C)           /* which of the two textures the next picture goes to */
#define MVP_SKIP     (*(s32 *)0x0604F380)           /* frames the end test subtracts (the clip's last argument) */
#define MVP_BUF      (*(u32 *)0x0604F384)           /* the picture buffer of the small mode */
#define MVP_BUFA     (*(u32 *)0x0604F388)           /* two buffers the stream is given */
#define MVP_BUFB     (*(u32 *)0x0604F38C)
#define MVP_VBL      (*(s32 *)0x0604F398)           /* toggled by the vblank callback */
#define MVP_TEXA     (*(s32 *)0x0604F3D8)           /* the texture's address (big picture) / the last one used */
#define MVP_TEX      ((u16 *)0x0604F3E0)            /* the two textures' ids */
#define MVP_W        (*(s32 *)0x0604F3E8)           /* picture width */
#define MVP_H        (*(s32 *)0x0604F3F4)           /* picture height */
#define MVP_WB       (*(s32 *)0x0604F3EC)           /* width * 4 */
#define MVP_ID       (*(s16 *)0x0604F3F0)           /* the texture owner id */
#define MVP_H2       (*(u32 *)0x0604F420)           /* height / 2 */
#define MVP_PIX2     (*(u32 *)0x0604F3D0)           /* width * height * 2 */
#define MVP_CMD      ((s16 *)0x0604F400)            /* the VDP1 command the picture is drawn with (distorted sprite) */
#define MVP_CMDLIST  (*(u32 *)0x06023A18)           /* the system's VDP1 command list pointer */
#define MVP_SR_RAISE() do { u32 s_; __asm__ volatile("stc sr,%0" : "=r"(s_)); s_ |= 0xF0; \
                            __asm__ volatile("ldc %0,sr" : : "r"(s_) : "memory"); } while (0)
#define MVP_SR_LOWER() do { u32 s_; __asm__ volatile("stc sr,%0" : "=r"(s_)); s_ &= 0xFFFFFF0F; \
                            __asm__ volatile("ldc %0,sr" : : "r"(s_) : "memory"); } while (0)

/* the system's and the library's functions, by address */
#define mvp_print     CALLF(FN1ST(0x060142E8), s32, (u32, s32, s32))      /* text at a screen position */
#define mvp_f0E722    CALLF(FN1ST(0x0600E722), void, (void))
#define mvp_f120D8    CALLF(FN1ST(0x060120D8), void, (void))
#define mvp_reg_cb    CALLF(FN1ST(0x06010C64), void, (u32, s32))          /* registers a callback (function, priority) */
#define mvp_unreg_cb  CALLF(FN1ST(0x06010D14), void, (u32))
#define mvp_file_open CALLF(FN1ST(0x06011AA8), u32, (u32))                /* the file's handle, or 0 */
#define mvp_file_pos  CALLF(FN1ST(0x06019CD0), void, (u32, u32, u32))     /* where in the file reading starts */
#define mvp_file_go   CALLF(FN1ST(0x0601A7E0), void, (u32))
#define mvp_file_end  CALLF(FN1ST(0x06019C98), void, (u32))               /* closes it */
#define mvp_wait      CALLF(FN1ST(0x060111C0), void, (s32))               /* waits n frames */
#define mvp_tex_new   CALLF(FN1ST(0x06013A80), u32, (s32, s32, s32, s32, s32, s32)) /* makes a texture: its address */
#define mvp_tex_id    CALLF(FN1ST(0x06013C38), u32, (void))               /* a new texture id */
#define mvp_tex_free  CALLF(FN1ST(0x060139F8), void, (u32))
#define mvp_f2A090    CALLF(0x0602A090, s32, (s32))
#define mvp_cmd_put   CALLF(FN1ST(0x06005544), void, (u32, u32))          /* copies the command into the VDP1 list */
#define mvp_fn_frame  0x06048D0C
#define mvp_fn_vbl    0x060490D0
#define mvp_fn_err    0x06049118
/* the library (generated twin of X009's, same functions) */
#define mv_run_all    CALLF(0x0604964C, void, (void))
#define mv_update     CALLF(0x060495F8, void, (u32 *))
#define mv_ready      CALLF(0x06049A68, s32, (u32 *))
#define mv_done       CALLF(0x06049AF8, void, (u32 *))
#define mv_data       CALLF(0x06049A38, s32 *, (u32 *))            /* the stream's data block */
#define mv_state      CALLF(0x06049A08, s32, (u32 *))              /* 5 = ended */
#define mv_unread     CALLF(0x060496EC, s32, (u32 *))
#define mv_gfs_close  CALLF(0x0604A0A4, s32, (u32 *))
#define mv_gfs_open   CALLF(0x06049F24, u32 *, (u32 *, u32))
#define mv_call_6c    CALLF(0x06049CF4, void, (u32 *, s32))
#define mv_read_n     CALLF(0x06049C5C, s32, (u32 *))
#define mv_set_buffer CALLF(0x06049920, s32, (u32 *, u32, s32))
#define mv_lib_start  CALLF(0x06049468, s32, (void))
#define mv_lib_end    CALLF(0x0604948C, s32, (void))
#define mv_start      CALLF(0x06049664, void, (u32 *))
#define mv_errcb      CALLF(0x06049B60, void, (u32, u32))
#define mv_set_3c     CALLF(0x0604ADEC, void, (u32 *))

ORIG(0x060493A0) void mvp_place(s32 w, s32 h, s32 cx, s32 cy);
ORIG(0x06049134) s32 mvp_init(void);
ORIG(0x06049190) u32 *mvp_open(u32 fh, s32 cx, s32 cy);

/* the frame callback (every frame while a clip plays): the stream is updated and, when a picture is ready, the
 * first-picture flags are set; once the first picture is there the texture is made (small pictures alternate
 * two) and the sprite command is placed at (0, -44) and put into the VDP1 list; at the end of the stream
 * (state 5, or the unread bytes reaching the clip's end mark) the stream and the file are closed and the
 * state becomes 2. Interrupts are masked around the library's work */
ORIG(0x06048D0C) void mvp_frame(void)
{
    u8 *b = (u8 *)0x0604F378;
    s32 limit;
    u32 *h;
#define B32(o) (*(s32 *)(b + (o)))
#define B16(o) (*(s16 *)(b + (o)))
#define BP(o)  (*(u32 **)(b + (o)))
    if (B32(0x18) == 1) {
        MVP_SR_RAISE();
        h = BP(0x28);
        mv_update(h);
        if (mv_ready(h) == 1) {
            B16(0x24) = 1;
            B16(0x26) = 1;
            mv_done(h);
        }
    }
    if (B32(0x18) != 0 && B16(0x24) != 0) {
        if (B32(0) != 0) {
            MVP_TEXA = mvp_tex_new(MVP_TEX[B32(4)], MVP_W, MVP_H, 1, B32(12), 16);
            B32(4) = B32(4) ^ 1;
        }
        mvp_place(MVP_W, MVP_H, 0, -44);
        mvp_cmd_put(0x0604F400, MVP_CMDLIST + 0xA0000);
    }
    if (B32(0x18) == 1) {
        h = BP(0x28);
        limit = (mv_data(h)[15] - B32(8)) * 100;
        if (mv_state(h) == 5 || mv_unread(h) >= limit) {
            MVP_SR_LOWER();
            mv_gfs_close(h);
            MVP_SR_RAISE();
            mvp_unreg_cb(mvp_fn_vbl);
            MVP_SR_LOWER();
            mvp_file_end(*(u32 *)(b + 0x2C));
            if (B32(0) == 0 && mvp_f2A090(0x14F) == 0) {
                mvp_tex_free(MVP_ID);
            }
            B16(0x24) = 2;
        }
    }
    MVP_SR_LOWER();
#undef B32
#undef B16
#undef BP
}

/* plays one clip: file (a handle to open), sector (where reading starts in it), id (the texture owner, -1 takes a
 * new one), cx, cy (the picture's centre on the screen), last (the end mark's offset in frames). Opens the file
 * (at most 99 tries), opens the stream over it, registers the frame callback and waits for the callback to
 * finish the clip (state 2) for at most 0x1518 frames, then unregisters it and frees the textures; texts are
 * printed along the way. Returns what the library's shut-down returns */
ORIG(0x06048EFC) s32 mvp_play(u32 file, u32 sector, s32 id, s32 cx, s32 cy, s32 last)
{
    u8 *b = (u8 *)0x0604F378;
    s32 i;
    s32 r;
    u32 *h;
#define B32(o) (*(s32 *)(b + (o)))
#define B16(o) (*(s16 *)(b + (o)))
    B32(8) = last;
    MVP_ID = (s16)id;
    B16(0x24) = 0;
    B16(0x26) = 0;
    if ((s16)id == -1) MVP_ID = (s16)mvp_tex_id();
    *(u8 *)0x06024600 = 2;
    mvp_print(0x06048EC4, 10, 10);
    mvp_f0E722();
    mvp_f120D8();
    mvp_print(0x06048ECC, 10, 10);
    mvp_init();
    mvp_reg_cb(mvp_fn_vbl, 10);
    for (i = 0; i < 99; i++) {
        *(u32 *)(b + 0x2C) = mvp_file_open(file);
        if (*(u32 *)(b + 0x2C) != 0) break;
    }
    if (i < 99) {
        mvp_file_pos(*(u32 *)(b + 0x2C), sector, 0);
        mvp_file_go(*(u32 *)(b + 0x2C));
        mvp_wait(10);
        mvp_print(0x06048EE4, 10, 10);
        h = mvp_open(*(u32 *)(b + 0x2C), cx, cy);
        *(u32 **)(b + 0x28) = h;
        if (h != 0) {
            mvp_print(0x06048EEC, 10, 10);
            mv_start(h);
            i = 0;
            mvp_reg_cb(mvp_fn_frame, 0x100);
            mvp_print(0x06048EF4, 10, 10);
            B32(0x18) = 1;
            do {
                if (B16(0x24) == 2) break;
                mvp_wait(1);
                i++;
            } while (i <= 0x1517);
            B32(0x18) = 3;
            mvp_unreg_cb(mvp_fn_frame);
            if (B32(0) != 0) {
                mvp_tex_free(MVP_TEX[0]);
                mvp_tex_free(MVP_TEX[1]);
            }
            mvp_wait(5);
        }
    } else {
        mvp_print(0x06048ED4, 9, 3);
    }
    r = mv_lib_end();
    *(u8 *)0x06024600 = 0;
    return r;
#undef B32
#undef B16
}

/* the vertical-blank callback: toggles the flag and sets a VDP2 register to 0x1C02 (flag 0) or 0x1C00, then runs
 * the library's per-frame work */
ORIG(0x060490D0) void mvp_vbl(void)
{
    MVP_VBL = MVP_VBL ^ 1;
    if (MVP_VBL == 0) MEM16(0x25F80100) = 0x1C02;
    else MEM16(0x25F80100) = 0x1C00;
    mv_run_all();
}

/* the library's error callback: prints "Error Cpk Func" at (1, 11) */
ORIG(0x06049118) s32 mvp_cpk_error(void)
{
    return mvp_print(0x06049108, 1, 11);
}

/* starts the library (it returns 1) and gives it the error callback; returns the library start's 1: the
 * callback setter leaves r0 alone */
ORIG(0x06049134) s32 mvp_init(void)
{
    s32 r = mv_lib_start();
    mv_errcb(mvp_fn_err, 0);
    return r;
}

/* opens the stream over the file handle fh with the player's buffers (a table of six words), reads the picture's
 * size from its data block and sets up the textures (one for a big picture; two, with the buffer, for a small
 * one of at most 0x5000 pixels), gives the stream its buffer and places the sprite at (cx, cy); the handle, or 0
 * (after printing the reason) */
ORIG(0x06049190) u32 *mvp_open(u32 fh, s32 cx, s32 cy)
{
    u32 blk[6];
    u32 *h;
    s32 *d;
    s32 i;
    s32 w, ht;
    u32 t;
    blk[0] = MVP_BUFA;
    blk[1] = 0x21CC;
    blk[2] = MVP_BUFB;
    blk[3] = 0x32000;
    blk[4] = 0x25A70000;
    blk[5] = 0x8000;
    h = mv_gfs_open(blk, fh);
    MVP_STREAM = h;
    if (h == 0) {
        mvp_print(0x06049158, 20, 10);
        return 0;
    }
    mv_call_6c(h, 15);
    mvp_print(0x06049164, 10, 14);
    i = 0;
    do {
        if (mv_read_n(MVP_STREAM) >= 0) break;
        mvp_wait(1);
        i++;
    } while (i < 100);
    if (i == 100) {
        mvp_print(0x06049174, 20, 10);
        MVP_STREAM = 0;
        return 0;
    }
    mvp_print(0x06049180, 10, 14);
    d = mv_data(MVP_STREAM);
    w = d[8];
    MVP_W = w;
    ht = d[7];
    MVP_H = ht;
    MVP_WB = w << 2;
    MVP_H2 = (u32)ht >> 1;
    MVP_PIX2 = w * ht * 2;
    if ((u32)(w * ht) <= 0x5000) MVP_SMALL = 1;
    if (MVP_SMALL == 0) MVP_TEXA = mvp_tex_new(MVP_ID, MVP_W, MVP_H, 1, 0, 16);
    if (MVP_SMALL == 0) {
        mv_set_buffer(MVP_STREAM, MVP_TEXA, MVP_W * 2);
    } else {
        mv_set_buffer(MVP_STREAM, MVP_BUF, MVP_W * 2);
        t = mvp_tex_id();
        MVP_TEX[0] = (u16)t;
        mvp_tex_new((u16)t, MVP_W, MVP_H, 1, 0, 16);
        t = mvp_tex_id();
        MVP_TEX[1] = (u16)t;
        mvp_tex_new((u16)t, MVP_W, MVP_H, 1, 0, 16);
    }
    mvp_place(MVP_W, MVP_H, cx, cy);
    return MVP_STREAM;
}

/* fills the sprite command (a distorted sprite, 28 bytes) for a picture of w x h pixels centred on (cx, cy):
 * control 2, link 0, mode 0x04E8, colour 0, the texture address / 8, the size word (w / 8 << 8 | h) and the four
 * corners (cx - w/2, cy - h/2) to (cx + w/2 - 1, cy + h/2 - 1) */
ORIG(0x060493A0) void mvp_place(s32 w, s32 h, s32 cx, s32 cy)
{
    s16 *c = MVP_CMD;
    s32 x0 = cx - w / 2;
    s32 y0 = cy - h / 2;
    s32 x1 = cx + w / 2 - 1;
    s32 y1 = cy + h / 2 - 1;
    c[6] = x0;
    c[7] = y0;
    c[8] = x1;
    c[9] = y0;
    c[10] = x1;
    c[11] = y1;
    c[12] = x0;
    c[13] = y1;
    c[0] = 2;
    c[1] = 0;
    c[2] = 0x4E8;
    c[3] = 0;
    c[4] = MVP_TEXA / 8;
    c[5] = ((w / 8) << 8) | h;
    c[14] = 0;
}

/* 0x0604A1B8 (a wrapper passing its argument on to 0x0604ADEC) is the library's: X009's 0x06038204, in x049_lib.c */
