/* 1ST (S3 V1.001): the graphics library, part 7: SGL's SLAVE CPU, its command dispatcher and the command handlers
 * (0x060157E4-0x06016DFB and 0x0600E984-0x0600EF3B; 27 Nov 2026, SF3PC request 30 / item 6). Hand-written assembly in
 * the original; the C follows it step for step.
 *
 * Everything here runs on the slave SH-2, with its own cache, division unit and GBR:
 * - The master queues commands at GBR+72 through the cache-through mirror (0x2xxxxxxx): a word whose bits 2-6 are the
 *   command's type (0-68; its handler is entry type / 4 of the table at 0x06015854), an argument word, then the
 *   command's own words. The slave's
 *   dispatcher sgl_slave_main, started once through the mailbox 0x06010010 (fs_system_reinit, 1st_fs5.c), sets GBR to
 *   the work area 0x060FFC00, runs the commands from GBR+68 up to the master's write pointer and then waits on its
 *   FRT's input-capture flag, which the master's write to 0x21000000 sets. It never returns on the Saturn.
 * - Each handler gets the argument and the stream pointer past it, and returns the pointer to the next command (the
 *   original's r0 in, r4 in and out). The C keeps the original's table and calls each entry as u32 *f(u32, u32 *):
 *   every entry is a function of this file at its original address (sgl_slv_*), and the packed build keeps all of
 *   them original together (PACK_KEEP below), so the dispatcher and its handlers are C together (the relinked
 *   engine) or original together (the packed 1ST).
 * - What the master writes is read through the cache-through mirror, as the original reads it: the write pointer
 *   (0x260FFC48), the stream (GBR+68 holds a 0x2xxxxxxx pointer), GBR+176 and GBR+772. The object command purges the
 *   cache line of its own words (a write to the purge area, address + 0x20000000) and reads them cached after that.
 * - The objects (type 20) and sprites (types 24, 28) become 36-byte records: a VDP1 command (32 bytes; its +30 the
 *   depth) and a link word, put into 256 lists by the depth's high byte (GBR+56). The frame end (type 4) sorts each
 *   list by the low byte and writes the records' addresses into the SCU's indirect DMA table, which the master starts.
 *
 * The polygons of an object go through three pieces each, from the 128-mode table at 0x06016270 (the attribute's low
 * 7 bits pick a row of four words): a depth piece (sgl_slv_z_*: the depth and the depth-range test), an order piece
 * (sgl_slv_o_*: the four points into the command, the first one on the screen leading) and a command piece
 * (sgl_slv_w_*: the colour, then the record into its list). They share the polygon's state through SglSlvPoly, the
 * original's registers.
 *
 * The slave's state the master reads (all written as the original writes it): GBR+68 the read pointer (1ST's loader
 * waits on it), GBR+168 the frame's list done (the V-blank-out handler starts the DMA), GBR+164 the slots used less 3,
 * GBR+166, GBR+169 the windows' bits, GBR+136 the count of polygons dropped as facing away, GBR+52 the record pointer,
 * the idle count 0x0601583C (1ST's load screen shows it).
 *
 * PLATFORM_PC (SF3PC requests 30 and 32): the dispatcher returns where the Saturn's would wait (SF3PC runs the slave's
 * work at once when the master signals), GBR is put back for the master, and sgl_slave_resume goes on from GBR+68 at the
 * next signal (the idle count then doesn't move); the cache purges are no-ops; each record is passed to sgl_pc_record
 * as it goes into its depth list, with the command word it came from, and the frame end's DMA table to
 * sgl_pc_frame_end; the depth lists a window has (128) is the variable sgl_slv_nlists, the lists' layout following it
 * (window 1's at the lists' address, window 0's 4 x n bytes on, the 256 sort lists 8 x n bytes on). Every buffer is
 * already read from 1ST's words (0x06021488 the DMA table and 0x06010154 its size, 0x0602148C the lists, 0x06021490
 * the records, 0x06021494 the vertex records, 0x06021498 the shading tables, 0x0602149C the queue). The Saturn's bytes
 * don't depend on any of it. */
#include "sf3.h"
#include "1st_sgl.h"
typedef long long s64;
typedef unsigned long long u64;

/* ---- the original's words that stay where they are (their readers: other code, the SCU's DMA, this file) ---- */
KEEP(0x0601583C)        /* the slave's idle count (the dispatcher's own word; 1ST's debug screen reads it) */
KEEP(0x06015854)        /* the 18 handlers, by command word & 0x7C (emu/lockstep.py --spread patches entry 1) */
KEEP(0x06015BAC)        /* the frame's first VDP1 command (the screen's clear sprite, 20 bytes): the frame end DMAs 30
                         * bytes from here, so the 10 after it (the start of the original's first copy of the fit code,
                         * which nothing runs now) stay too; the screen and window commands and 1ST rewrite words of it */
KEEP(0x06015A70)        /* the screen command's pointer to the frame's first command (1ST's s1st_hook_set puts the
                         * effects' own full-screen commands there) */
KEEP(0x0601621C)        /* the depth flag: depths x8 when set (X007, X014, X044 and 1ST write it) */
KEEP(0x06016D08)        /* the Gouraud ramp's base (CMDGRDA of level 0; sgl_slv_ramp writes it) and its default 0xFFE0 */
KEEP(0x06016270)        /* the 128 polygon modes: depth, order and command piece, and a 0 */
KEEP(0x0600EA90)        /* the end command 0x8000 at 0x0600EA92: the frame's last DMA reads 30 bytes from there */

/* ---- the packed 1ST keeps all of them original, together (PACK_KEEP, sf3.h): the original dispatcher passes the
 * argument in r0 and the stream pointer in and out in r4, the C passes them in r4 and r5 and returns in r0, and a
 * packed build would place the small setters as C (a moved slot's jump fits); the relinked engine links them as C ---- */
PACK_KEEP(0x0600E984)
PACK_KEEP(0x0600EAC4)
PACK_KEEP(0x0600EB22)
PACK_KEEP(0x0600EB88)
PACK_KEEP(0x0600EC1C)
PACK_KEEP(0x0600EE24)
PACK_KEEP(0x060157E4)
PACK_KEEP(0x0601589C)
PACK_KEEP(0x060158A0)
PACK_KEEP(0x060158CC)
PACK_KEEP(0x060158DE)
PACK_KEEP(0x06015934)
PACK_KEEP(0x06015948)
PACK_KEEP(0x0601595A)
PACK_KEEP(0x06015966)
PACK_KEEP(0x0601596A)
PACK_KEEP(0x0601596E)
PACK_KEEP(0x06015972)
PACK_KEEP(0x06015A7E)
PACK_KEEP(0x06015AF2)
PACK_KEEP(0x06015B10)
PACK_KEEP(0x06015B80)
PACK_KEEP(0x06015C8C)
PACK_KEEP(0x06015D58)
PACK_KEEP(0x06015FCC)
PACK_KEEP(0x06015FD0)
PACK_KEEP(0x06015FDC)
PACK_KEEP(0x06015FE4)
PACK_KEEP(0x06016018)
PACK_KEEP(0x0601605E)
PACK_KEEP(0x060160AC)
PACK_KEEP(0x060160FA)
PACK_KEEP(0x06016120)
PACK_KEEP(0x0601616E)
PACK_KEEP(0x060161C4)
PACK_KEEP(0x06016220)
PACK_KEEP(0x0601624A)
PACK_KEEP(0x06016A70)
PACK_KEEP(0x06016A7C)
PACK_KEEP(0x06016A84)
PACK_KEEP(0x06016A92)
PACK_KEEP(0x06016B88)
PACK_KEEP(0x06016C4C)
PACK_KEEP(0x06016C84)
PACK_KEEP(0x06016CE6)
PACK_KEEP(0x06016CF4)
PACK_KEEP(0x06016D00)
PACK_KEEP(0x06016D84)
PACK_KEEP(0x06016DD0)

#define SLV_SWPW(x)    ((((u32)(x)) << 16) | (((u32)(x)) >> 16))                                    /* swap.w */
#define SLV_SWPB(x)    ((((u32)(x)) & 0xFFFF0000) | ((((u32)(x)) & 0xFF) << 8) | ((((u32)(x)) >> 8) & 0xFF))   /* swap.b */
#define SLV_XTR(m, n)  ((((u32)(m)) << 16) | (((u32)(n)) >> 16))                                    /* xtrct m,n */
#define SLV_MUL64(a, b) ((u64)((s64)(s32)(a) * (s32)(b)))
#define SLV_HI(a, b)   ((u32)(SLV_MUL64(a, b) >> 32))                                                /* dmuls: mach */
#define SLV_MID(a, b)  ((u32)(SLV_MUL64(a, b) >> 16))                                                /* dmuls; xtrct */
/* mac.l x3 from a cleared MAC (the slave's SR has S clear: no saturation): the 64-bit sum */
#define SLV_MAC3(p, q) (SLV_MUL64((p)[0], (q)[0]) + SLV_MUL64((p)[1], (q)[1]) + SLV_MUL64((p)[2], (q)[2]))

#define SLV_WR         MEM32(0x260FFC48)                    /* the master's write pointer GBR+72, past the cache */
#define SLV_START      (MEM32(0x0602149C) | 0x20000000)     /* the queue's start, cache-through */
#define SLV_TABLE(c)   MEM32(0x06015854 + ((c) & 0x7C))
#define SLV_IDLE       MEM32(0x0601583C)
#define SLV_FTCSR      MEM8(0xFFFFFE11)                     /* the FRT's status: bit 7 the input capture (the signal) */
#define SLV_CCR        MEM8(0xFFFFFE92)
#define SLV_TPL        0x06015BAC                           /* the frame's first command (KEEP above) */
#define SLV_WIN        0x060FFEFC                           /* the two windows' clip and origin commands, by 4 */
#define SLV_X8         MEM32(0x0601621C)
#define SLV_MODES      0x06016270
#define SLV_RAMP       ((u32)(s32)*(volatile s16 *)0x06016D08)  /* the lit pieces' CMDGRDA for level 0 */
#define SLV_DVSR       MEM32(0xFFFFFF00)
#define SLV_DVDNTH     MEM32(0xFFFFFF10)
#define SLV_DVDNTL     MEM32(0xFFFFFF14)                    /* writing it starts the 64 / 32 division */
#define SLV_DVQ        MEM32(0xFFFFFF1C)                    /* the quotient (DVDNTL's mirror) */
#define SLV_FAR        ((u32)(s32)(s16)SGL_G16(160))        /* the depth range past the bias (unsigned compares) */
/* the window's "drawn into" bit: bit 4 for window 0, bit 5 for window 1 (bit 0 of GBR+169 the window) */
#define SLV_WIN_USED() do { u32 g_ = SGL_G8(169); SGL_G8(169) = g_ | ((g_ & 1) ? 32 : 16); } while (0)
/* the cache line of address a purged (the associative purge area), and the CCR's purge with the original's wait */
#ifdef PLATFORM_PC
#define SLV_PURGE(a)   ((void)0)
#else
#define SLV_PURGE(a)   do { MEM32((u32)(a) + 0x20000000) = 0x20000000; __atomic_signal_fence(__ATOMIC_SEQ_CST); } while (0)
#endif
#define SLV_CCR_PURGE() do { volatile u32 w_; SLV_CCR = 0x11; for (w_ = 2; w_; w_--) ; } while (0)
#ifdef PLATFORM_PC
u32 sgl_slv_nlists = 128;                                    /* the depth lists a window has (at most 256) */
void (*sgl_pc_record)(u32 *rec, const u32 *cmd, u32 k);      /* a record into its list: the command word it came
                                                              * from, k the polygon (object) or record (list) index */
void (*sgl_pc_frame_end)(const u32 *dma, const u32 *end);    /* the frame's DMA table: its first entry, the end entry */
#define SLV_NLISTS     sgl_slv_nlists
#define SLV_EMIT(r, c, k) do { if (sgl_pc_record) sgl_pc_record((r), (c), (k)); } while (0)
#else
#define SLV_NLISTS     128
#define SLV_EMIT(r, c, k) ((void)0)
#endif

typedef u32 *(*sgl_slv_fn)(u32 arg, u32 *p);

/* a polygon of an object in its three pieces (the original's registers) */
typedef struct {
    u32 *rec[4];        /* r1..r4: its points' records (16 bytes: the screen offsets x << 16 | y, x' with bit 0 the
                         * off-screen flag, y', z) */
    const u16 *attr;    /* r8: its attributes (mode and flags, texture, CMDPMOD, CMDCOLR, CMDGRDA, CMDCTRL) */
    u32 *cmd;           /* r11: the record being written */
    const s32 *n;       /* the rotated normal (three words of the slave's stack) */
    u32 depth;          /* r14: kept from polygon to polygon (the "before" mode uses the last one; -1 at the start) */
    u32 r5;             /* r5 as the depth piece leaves it: sgl_slv_o_test tests its bit 18 */
    u32 bias;           /* the depth bias: GBR+108 (x8 with the flag) >> 16 >> GBR+173 */
    u32 tex;            /* GBR+60 + 4: the textures' second words, 8 bytes apart */
#ifdef PLATFORM_PC
    const u32 *src;     /* the object command's word */
    u32 index;          /* the polygon's number in it */
#endif
} SglSlvPoly;

ORIG(0x0600E86C) u32 sgl_slave_call(u32 f, u32 p);    /* 1st_sgl4.c: queues type 48 */
ORIG(0x060158CC) u32 *sgl_slv_clear(u32 *q);
ORIG(0x060158DE) void sgl_slv_shade_tables(u8 *t);
ORIG(0x06015B10) u32 *sgl_slv_window_sel(u32 a, u32 *p);
ORIG(0x06015B80) void sgl_slv_cache_on(void);
ORIG(0x06015C8C) void sgl_slv_fit(s32 *px, s32 *py);
ORIG(0x06015FDC) void sgl_slv_w_attr(SglSlvPoly *c);
ORIG(0x06015FE4) void sgl_slv_link(SglSlvPoly *c);
ORIG(0x0601624A) u32 sgl_slv_z_onscreen(SglSlvPoly *c);
ORIG(0x06016A7C) void sgl_slv_o_attr(SglSlvPoly *c);
ORIG(0x06016A84) void sgl_slv_o_test(SglSlvPoly *c);
ORIG(0x06016A92) void sgl_slv_o_lead(SglSlvPoly *c);
ORIG(0x0600EAC4) u32 *sgl_slv_sprite_head(u32 a, u32 *p, u32 *wh);
ORIG(0x0600EC1C) u32 sgl_slv_sprite4_corners(u32 zp, u32 *c, const s32 *e, s32 x, s32 y, u32 *pt);
ORIG(0x0600EE24) void sgl_slv_sprite4_points(u32 *c, u32 *pt);

/* ---- the dispatcher ---- */

/* the commands from p until the queue is empty (p reaches the master's write pointer); returns where it stopped */
static inline __attribute__((always_inline)) u32 *slv_run(u32 *p)
{
    u32 *w = (u32 *)SLV_WR;
    while (p != w) {
        u32 cmd = p[0], arg = p[1];
        p = ((sgl_slv_fn)SLV_TABLE(cmd))(arg, p + 2);
        w = (u32 *)SLV_WR;
        SGL_G32(68) = (u32)p;
        if ((s32)w < (s32)p) {                  /* the master started its queue over (the frame's end) */
            p = (u32 *)SLV_START;
            SGL_G32(68) = (u32)p;
            w = (u32 *)SLV_WR;
        }
    }
    return p;
}

/* the slave's command loop: GBR, the queue from its start, then each signal's commands; the idle count at 0x0601583C
 * counts the polls of the flag */
ORIG(0x060157E4) void sgl_slave_main(void)
{
    u32 *p, n;
#ifdef PLATFORM_PC
    void *gbr = __builtin_thread_pointer();
#endif
    p = (u32 *)SLV_START;
    __builtin_set_thread_pointer((void *)SGL_GBR);
    SGL_G32(68) = (u32)p;
    for (;;) {
        p = slv_run(p);
#ifdef PLATFORM_PC
        __builtin_set_thread_pointer(gbr);
        return;
#endif
        n = SLV_IDLE;
        do n++; while (!(SLV_FTCSR & 0x80));
        SLV_IDLE = n;
        SLV_FTCSR = 0;
        p = (u32 *)SGL_G32(68);
    }
}

#ifdef PLATFORM_PC
/* PC only: the slave's work for a later signal, from where the last one stopped (GBR+68) */
void sgl_slave_resume(void)
{
    void *gbr = __builtin_thread_pointer();
    __builtin_set_thread_pointer((void *)SGL_GBR);
    slv_run((u32 *)SGL_G32(68));
    __builtin_set_thread_pointer(gbr);
}
#endif

/* ---- the small commands ---- */

/* type 0: none (no argument: the dispatcher's read of one is taken back) */
ORIG(0x0601589C) u32 *sgl_slv_back(u32 a, u32 *p)
{
    return p - 1;
}

/* type 48: the function at a called on the slave with the next word (sgl_frame_synch's cache purge 0x06016F42) */
ORIG(0x060158A0) u32 *sgl_slv_call(u32 a, u32 *p)
{
    CALLF(a, void, (u32))(p[0]);
    return p + 1;
}

/* 512 bytes of zeros from q; returns the end */
ORIG(0x060158CC) u32 *sgl_slv_clear(u32 *q)
{
    u32 k;
    for (k = 64; k; k--) {
        q[0] = 0;
        q[1] = 0;
        q += 2;
    }
    return q;
}

/* the shading tables at t: three planes (0x400 apart) of 32 x 32 bytes, row r column c holding c + r - 16 clamped to
 * 0..31 (the lit polygons' colour components); then VDP1's 32 grey Gouraud tables at 0x7FF00 (level k on all four
 * corners) */
ORIG(0x060158DE) void sgl_slv_shade_tables(u8 *t)
{
    volatile u16 *g = (volatile u16 *)0x25C7FF00;
    s32 r, c, v;
    u32 k, grey = 0;
    for (r = 32; r; r--)
        for (c = 0; c < 32; c++) {
            v = 16 - r + c;
            v = v > 0 ? (v > 31 ? 31 : v) : 0;
            t[0] = v;
            t[0x400] = v;
            t[0x800] = v;
            t++;
        }
    for (k = 32; k; k--) {
        g[0] = grey;
        g[1] = grey;
        g[2] = grey;
        g[3] = grey;
        grey += 0x421;
        g += 4;
    }
}

/* type 52: the depth shift (GBR+173; the near limit and the bias are shifted by it) for the window in use */
ORIG(0x06015934) u32 *sgl_slv_zshift(u32 a, u32 *p)
{
    SGL_G8(173) = a;
    MEM8(SLV_WIN + 31 + (SGL_G8(169) & 3) * 4) = a;
    return p;
}

/* type 12: the projection's numerator (GBR+108: points are scaled by it over their depth) for the window in use */
ORIG(0x06015948) u32 *sgl_slv_persp(u32 a, u32 *p)
{
    SGL_G32(108) = a;
    MEM32(SLV_WIN + 36 + (SGL_G8(169) & 3) * 4) = a;
    return p;
}

/* type 36: the light vector (GBR+88, 92, 96) */
ORIG(0x0601595A) u32 *sgl_slv_light(u32 a, u32 *p)
{
    SGL_G32(88) = a;
    SGL_G32(92) = p[0];
    SGL_G32(96) = p[1];
    return p + 2;
}

/* type 60: GBR+892, whose bit 0 has off-screen points fitted into +-0x200 */
ORIG(0x06015966) u32 *sgl_slv_fitmask(u32 a, u32 *p)
{
    SGL_G32(892) = a;
    return p;
}

/* type 64: GBR+900, the facing test's threshold (a polygon faces away when the dot product's high word reaches it) */
ORIG(0x0601596A) u32 *sgl_slv_facing(u32 a, u32 *p)
{
    SGL_G32(900) = a;
    return p;
}

/* type 68: GBR+908, the screen test's margin */
ORIG(0x0601596E) u32 *sgl_slv_margin(u32 a, u32 *p)
{
    SGL_G32(908) = a;
    return p;
}

/* type 8: the screen set-up for mode a (the half sizes from the table at 0x0600D550): the centre, the windows'
 * records (0x060FFEFC: window 0's system clip and origin commands), the frame's first command, the depth range and
 * shift, the light, the facing and margin words, the command and vertex buffers, the depth lists and their sort lists
 * cleared (2 KB at 0x0602148C's address), the shading tables, the DMA table's counts and VDP1 slots; then the cache */
ORIG(0x06015972) u32 *sgl_slv_screen(u32 a, u32 *p)
{
    const s16 *m = (const s16 *)(0x0600D550 + (a & 124));
    s32 w = m[0], h = m[1];
    u32 v, d, *q, *e, tpl = MEM32(0x06015A70);
    u8 *t;
    v = ((u32)w << 16) | (u16)h;
    MEM32(0x060FFF34) = v;
    MEM32(0x060FFF38) = v;
    SGL_G32(148) = v;
    SGL_G32(816) = v + v;
    MEM32(tpl + 12) = ((u32)-w << 16) | (u16)-h;
    SGL_G32(108) = SLV_SWPW(w);
    MEM16(0x060FFF2C) = 10;
    MEM32(0x060FFF28) = 0x100A000C;
    SGL_G32(156) = ((u32)(w + 0x140) << 16) | (u16)(h + 0x200);
    d = ((u32)(2 * w - 1) << 16) | (u16)(2 * h - 1);
    MEM32(SLV_WIN + 20) = d;
    MEM32(SLV_WIN + 24) = d;
    MEM32(tpl + 16) = d;
    SGL_G8(173) = 1;
    MEM8(SLV_WIN + 31) = 1;
    MEM8(SLV_WIN + 35) = 1;
    MEM16(SLV_WIN + 4) = 8;
    MEM32(SLV_WIN) = 0x10080008;
    SGL_G16(160) = 0x3FFF;
    MEM16(SLV_WIN + 28) = 0x3FFF;
    MEM16(SLV_WIN + 32) = 0x3FFF;
    v = SGL_G32(108);
    MEM32(SLV_WIN + 36) = v;
    MEM32(SLV_WIN + 40) = v;
    MEM32(SLV_WIN + 12) = 0;
    MEM32(SLV_WIN + 16) = 0;
    SGL_G8(169) = 0;
    SGL_G32(900) = 0;
    SGL_G32(908) = 0;
    SGL_G32(892) = 1;
    SGL_G32(52) = MEM32(0x06021490);
    SGL_G32(40) = MEM32(0x06021494);
    SGL_G32(88) = 0;
    SGL_G32(92) = 0;
    SGL_G32(64) = 0;
    SGL_G32(96) = 0xFFFF0000;
    q = (u32 *)MEM32(0x0602148C);
    e = (u32 *)((u32)q + 8 * SLV_NLISTS + 0x400);
    SGL_G32(56) = (u32)q + 4 * SLV_NLISTS;
    do q = sgl_slv_clear(q); while (q < e);
    t = (u8 *)MEM32(0x06021498);
    SGL_G32(100) = (u32)t;
    sgl_slv_shade_tables(t);
    q = (u32 *)MEM32(0x06021488);
    e = (u32 *)((u32)q + MEM32(0x06010154));
    d = 0x25C00060;
    do {
        q[1] = d;
        q[0] = 30;
        q += 3;
        d += 32;
    } while ((s32)q < (s32)e);
    sgl_slv_cache_on();
    return p;
}

/* type 16: a window: a's low half the depth range, bits 16-23 GBR+169 (bit 16 the window); the words: the clip
 * window's corners and the origin (into the window's records), the centre (GBR+148, 156) and size (GBR+816); window 1
 * takes the depth lists' first half (GBR+56), window 0 moves the frame's first command's origin */
ORIG(0x06015A7E) u32 *sgl_slv_window(u32 a, u32 *p)
{
    u32 r3 = SLV_WIN, k, a0, b0, c0, v, m;
    SGL_G16(160) = a;
    k = SLV_SWPW(a);
    SGL_G8(169) = k;
    k &= 1;
    if (k) {
        r3 += 4;
        SGL_G32(56) = MEM32(0x0602148C);
    }
    a0 = p[0];
    b0 = p[1];
    MEM32(r3 + 12) = a0;
    MEM32(r3 + 20) = b0;
    SGL_G32(816) = b0 + 0x10001 - a0;
    MEM16(r3 + 28) = a;
    c0 = p[2];
    r3 += 44;
    MEM32(r3 + 12) = c0;
    v = SLV_XTR(SLV_SWPW(c0) - SLV_SWPW(a0), (c0 - a0) << 16);
    SGL_G32(148) = v;
    m = MEM32(0x260FFF04);
    SGL_G32(156) = SLV_XTR(SLV_SWPW(v) + m, m + (v << 16));
    if (!k)
        MEM32(SLV_TPL + 12) = SLV_XTR(-SLV_SWPW(c0), -c0 << 16);
    return p + 3;
}

/* type 44 (no argument): the frame's start: the vertex and command buffers (the command buffer by the frame's
 * half, GBR+64), the cache, the windows' bits cleared, then window 0 */
ORIG(0x06015AF2) u32 *sgl_slv_frame_start(u32 a, u32 *p)
{
    SGL_G32(40) = MEM32(0x06021494) + 16;
    SGL_G32(52) = SGL_G32(64) + MEM32(0x06021490);
    sgl_slv_cache_on();
    SGL_G8(169) = 0;
    return sgl_slv_window_sel(0, p - 1);
}

/* type 56: window a in use: its depth lists (window 0 the second half), depth shift, numerator, range, centre and
 * size from its records */
ORIG(0x06015B10) u32 *sgl_slv_window_sel(u32 a, u32 *p)
{
    u32 r2, b, v, m, r3;
    SGL_G8(169) = (SGL_G8(169) & 0xF0) | a;
    r2 = SLV_WIN + (a << 2);
    b = MEM32(0x0602148C);
    if (!(a << 2))
        b += 4 * SLV_NLISTS;
    SGL_G32(56) = b;
    SGL_G8(173) = MEM16(r2 + 30);
    SGL_G32(108) = MEM32(r2 + 36);
    SGL_G16(160) = MEM16(r2 + 28);
    v = MEM32(r2 + 20);
    r3 = MEM32(r2 + 12);
    m = MEM32(r2 + 56);                 /* read before GBR+816 is written (the same word for a past 13) */
    SGL_G32(816) = v + 0x10001 - r3;
    v = m - r3;
    SGL_G32(148) = v;
    m = MEM32(0x260FFF04);
    SGL_G32(156) = SLV_XTR(SLV_SWPW(v) + m, m + (v << 16));
    return p;
}

/* the cache purged and on (CCR 0x11) */
ORIG(0x06015B80) void sgl_slv_cache_on(void)
{
    SLV_CCR_PURGE();
}

/* a projected point (its offsets from the centre) past +-0x200 on either axis: both halved until it is inside, then
 * four steps back out along the longer axis, each halved step added while the point stays inside (the original has
 * this twice, 0x06015BC0 and here, for its two registers). The loop for x below -0x200 branches back over the
 * limit's negation (0x06015BE6, 0x06015CB2), so the limit changes sign on every pass: a negative x is halved twice
 * between its tests; kept */
ORIG(0x06015C8C) void sgl_slv_fit(s32 *px, s32 *py)
{
    s32 x = *px, y = *py, dx, dy, k, out = 0, lim = 0x200;
    while (x > lim) { out = 1; x >>= 1; y >>= 1; }
    while (y > lim) { out = 1; x >>= 1; y >>= 1; }
    for (;;) {
        lim = -lim;
        if (x >= lim)
            break;
        out = 1; x >>= 1; y >>= 1;
    }
    while (!(y >= lim)) { out = 1; x >>= 1; y >>= 1; }
    if (out) {
        dx = x;
        dy = y;
        if ((y < 0 ? -y : y) < (x < 0 ? -x : x)) {
            if (x >= 0) {
                for (k = 4; k; k--) {
                    if (x + dx <= 0x200) { x += dx; y += dy; }
                    dy >>= 1;
                    dx >>= 1;
                }
            } else {
                for (k = 4; k; k--) {
                    if (x + dx >= -0x200) { x += dx; y += dy; }
                    dy >>= 1;
                    dx >>= 1;
                }
            }
        } else if (y >= 0) {
            for (k = 4; k; k--) {
                if (y + dy <= 0x200) { y += dy; x += dx; }
                dx >>= 1;
                dy >>= 1;
            }
        } else {
            for (k = 4; k; k--) {
                if (y + dy >= -0x200) { y += dy; x += dx; }
                dx >>= 1;
                dy >>= 1;
            }
        }
    }
    *px = x;
    *py = y;
}

/* ---- type 20: an object ---- */

/* the point before (x', y' and its quotient q = numerator / z) projected into its record r: the screen offsets
 * (r[0], fitted when GBR+892 says so), the off-screen flags in x's bit 0 (r[1]), y' (r[2]) */
static inline __attribute__((always_inline)) void slv_project(u32 *r, u32 x, u32 y, u32 q, u32 wx, u32 wy)
{
    s32 sx = SLV_HI(x, q), sy;
    u32 f;
    x >>= 1;
    sy = SLV_HI(y, q);
    r[2] = y;
    f = (u32)((s32)(s16)SGL_G16(148) + sx) + SGL_G32(908) >= wx;
    x = (x << 1) | f;
    x |= (u32)((s32)(s16)SGL_G16(150) + sy) >= wy;
    r[1] = x;
    if (SGL_G32(892) & x & 1)
        sgl_slv_fit(&sx, &sy);
    r[0] = ((u32)sx << 16) | (sy & 0xFFFF);
}

/* an object: n points (12 bytes each at p[0]) through the matrix p[4..15] (3 rows of 4) into the vertex records
 * (GBR+40, 16 bytes each): z clamped to the near limit (the numerator >> (GBR+173 + 2)), x' and y', the screen offsets
 * by the division unit's numerator / z (the division for each point runs while the point before is projected, so
 * the first step projects the record past the last with the quotient of its own z). Then p[1] polygons (20 bytes at
 * p[2]: the normal, four point indices) with their attributes (12 bytes at p[3]): the normal rotated, the facing test
 * (double-sided ones turned round, the others counted at GBR+136 and dropped), then the mode's three pieces. The
 * stream's words are read cached after their cache line is purged. n == 0, which no object has, made the original pop
 * its caller's stack; the C goes on with no points. */
ORIG(0x06015D58) u32 *sgl_slv_object(u32 n, u32 *p)
{
    u32 *rec, *recs, g108, hi, lo, near, wx, wy, x, y, q, z, cnt, k, d;
    const s32 *v, *m, *poly;
    s32 nrm[3];
    SglSlvPoly c;
#ifdef PLATFORM_PC
    c.src = p - 2;
    c.index = 0;
#endif
    rec = (u32 *)(SGL_G32(40) + n * 16);
    SLV_DVSR = rec[3];
    g108 = SGL_G32(108);
    hi = (u32)(s32)(s16)(g108 >> 16);
    SLV_DVDNTH = hi;
    lo = g108 << 16;
    SLV_DVDNTL = lo;
    SLV_PURGE(p);
    p = (u32 *)((u32)p & 0x1FFFFFFF);
    v = (const s32 *)(p[0] + n * 12 - 12);
    m = (const s32 *)(p + 4);
    if (n) {
        near = g108 >> 1;
        k = (u32)((s32)(s8)SGL_G8(173) + 1);
        do near >>= 1; while (--k);
        d = SGL_G32(816);
        wy = (d & 0xFFFF) + SGL_G32(908);
        wx = (d >> 16) + SGL_G32(908) * 2;
        x = rec[1];
        y = rec[2];
        q = SLV_DVQ;
        for (;;) {
            z = (u32)(SLV_MAC3(v, m + 8) >> 16) + m[11];
            SLV_DVDNTH = hi;
            if ((s32)z < (s32)near)
                z = near;
            SLV_DVSR = z;
            rec -= 4;
            SLV_DVDNTL = lo;
            rec[3] = z;
            slv_project(rec + 4, x, y, q, wx, wy);
            x = (u32)(SLV_MAC3(v, m) >> 16) + m[3];
            y = (u32)(SLV_MAC3(v, m + 4) >> 16) + m[7];
            q = SLV_DVQ;
            if (!--n)
                break;
            v -= 3;
        }
        slv_project(rec, x, y, q, wx, wy);
    }

    /* the polygons */
    recs = rec;
    SLV_WIN_USED();
    c.cmd = (u32 *)SGL_G32(52);
    cnt = p[1];
    poly = (const s32 *)p[2];
    c.attr = (const u16 *)p[3];
    c.tex = SGL_G32(60) + 4;
    d = SLV_X8 ? SGL_G32(108) << 3 : SGL_G32(108);
    d >>= 16;
    k = (u32)(s32)(s8)SGL_G8(173);
    do d >>= 1; while (--k);
    c.bias = d;
    c.depth = 0xFFFFFFFF;
    c.n = nrm;
    do {
        const s16 *ix = (const s16 *)(poly + 3);
        const u32 *mode;
        u32 dot, a0;
        nrm[0] = (u32)(SLV_MAC3(poly, m) >> 16);
        nrm[1] = (u32)(SLV_MAC3(poly, m + 4) >> 16);
        nrm[2] = (u32)(SLV_MAC3(poly, m + 8) >> 16);
        for (k = 0; k < 4; k++)
            c.rec[k] = (u32 *)((u32)recs + ((u32)(s32)ix[k] << 4));
        a0 = c.attr[0];
        mode = (const u32 *)(SLV_MODES + (a0 & 127) * 16);
        dot = (u32)(SLV_MAC3((const s32 *)c.rec[0] + 1, nrm) >> 32);
        *(u16 *)c.cmd = c.attr[5];
        /* r5 then holds the slave's stack address (0x06001E00 down), whose bit 18 is clear */
        c.r5 = 0;
        if ((s32)dot >= (s32)SGL_G32(900)) {
            if (!(a0 & 0x100)) {
                SGL_G16(136) = SGL_G16(136) + 1;
                goto next;
            }
            nrm[2] = -nrm[2];
            nrm[1] = -nrm[1];
            nrm[0] = -nrm[0];
        }
        if (CALLF(mode[0], u32, (SglSlvPoly *))(&c)) {
            CALLF(mode[1], void, (SglSlvPoly *))(&c);
            CALLF(mode[2], void, (SglSlvPoly *))(&c);
        }
    next:
        poly += 5;
        c.attr += 6;
#ifdef PLATFORM_PC
        c.index++;
#endif
    } while (--cnt);
    SGL_G32(52) = (u32)c.cmd;
    return (u32 *)(((u32)p | 0x20000000) + 64);
}

/* ---- the depth pieces (a mode's first word): the depth into c->depth; 0 drops the polygon ---- */

#define SLV_ZHI(r)     ((s32)(s16)((r)[3] >> 16))           /* a point's depth, its whole part */

/* the depth within the range (z less the bias, unsigned, not past GBR+160) */
static inline __attribute__((always_inline)) u32 slv_z_range(SglSlvPoly *c, s32 z)
{
    c->depth = z;
    c->r5 = c->bias;
    return (u32)(z - c->bias) <= SLV_FAR;
}

/* the near-clipped family: z (16.16) within the range (the bias and GBR+160 as 16.16), beyond half the bias, and not
 * every point off the screen; the depth is then z's whole part */
static inline __attribute__((always_inline)) u32 slv_z_near(SglSlvPoly *c, u32 z)
{
    u32 b = c->bias << 16;
    c->depth = z;
    c->r5 = b >> 1;
    if (z > (SLV_FAR << 16) + b || !((s32)z > (s32)(b >> 1)))
        return 0;
    c->depth = z >> 16;
    return sgl_slv_z_onscreen(c);
}

/* mode 127: never drawn */
ORIG(0x06015FCC) u32 sgl_slv_z_none(SglSlvPoly *c)
{
    return 0;
}

/* the average of the four depths (x8 with the flag) */
ORIG(0x06016018) u32 sgl_slv_z_mid(SglSlvPoly *c)
{
    u32 s = c->rec[0][3] + c->rec[1][3] + c->rec[2][3] + c->rec[3][3];
    if (SLV_X8)
        s <<= 3;
    return slv_z_range(c, (s32)(s16)(s >> 16) >> 2);
}

/* the nearest of the four */
ORIG(0x0601605E) u32 sgl_slv_z_min(SglSlvPoly *c)
{
    s32 z = SLV_ZHI(c->rec[0]), t, k;
    for (k = 1; k < 4; k++) {
        t = SLV_ZHI(c->rec[k]);
        if (z > t)
            z = t;
    }
    if (SLV_X8)
        z <<= 3;
    return slv_z_range(c, z);
}

/* the farthest of the four */
ORIG(0x060160AC) u32 sgl_slv_z_max(SglSlvPoly *c)
{
    s32 z = SLV_ZHI(c->rec[0]), t, k;
    for (k = 1; k < 4; k++) {
        t = SLV_ZHI(c->rec[k]);
        if (!(z >= t))
            z = t;
    }
    if (SLV_X8)
        z <<= 3;
    return slv_z_range(c, z);
}

/* the depth of the polygon before (unsigned against GBR+160, no bias) */
ORIG(0x060160FA) u32 sgl_slv_z_prev(SglSlvPoly *c)
{
    return c->depth <= SLV_FAR;
}

/* near-clipped: the average */
ORIG(0x06016120) u32 sgl_slv_z_mid_n(SglSlvPoly *c)
{
    u32 s = c->rec[0][3] + c->rec[1][3] + c->rec[2][3] + c->rec[3][3];
    s = (u32)((s32)s >> 1);
    if (SLV_X8)
        s <<= 3;
    return slv_z_near(c, (u32)((s32)s >> 1));
}

/* near-clipped: the nearest */
ORIG(0x0601616E) u32 sgl_slv_z_min_n(SglSlvPoly *c)
{
    s32 z = c->rec[0][3], t, k;
    for (k = 1; k < 4; k++) {
        t = c->rec[k][3];
        if (z > t)
            z = t;
    }
    if (SLV_X8)
        z <<= 3;
    return slv_z_near(c, z);
}

/* near-clipped: the farthest */
ORIG(0x060161C4) u32 sgl_slv_z_max_n(SglSlvPoly *c)
{
    s32 z = c->rec[0][3], t, k;
    for (k = 1; k < 4; k++) {
        t = c->rec[k][3];
        if (!(z >= t))
            z = t;
    }
    if (SLV_X8)
        z <<= 3;
    return slv_z_near(c, z);
}

/* the near-clipped family's "before" (as sgl_slv_z_prev) */
ORIG(0x06016220) u32 sgl_slv_z_prev_n(SglSlvPoly *c)
{
    return sgl_slv_z_prev(c);
}

/* 0 when all four points are off the screen (bit 0 of each x') */
ORIG(0x0601624A) u32 sgl_slv_z_onscreen(SglSlvPoly *c)
{
    return !(c->rec[0][1] & c->rec[1][1] & c->rec[2][1] & c->rec[3][1] & 1);
}

/* modes 19 and 51: the average, without the flag; drawn at depth 0 (dropped: the depth >> 2 stays for the next) */
ORIG(0x06016D84) u32 sgl_slv_z_mid0(SglSlvPoly *c)
{
    u32 s = c->rec[0][3] + c->rec[1][3] + c->rec[2][3] + c->rec[3][3];
    s32 z = (s32)(s16)(s >> 16) >> 2;
    c->r5 = c->bias;
    if ((u32)(z - c->bias) > SLV_FAR) {
        c->depth = (u32)z >> 2;
        return 0;
    }
    c->depth = 0;
    return 1;
}

/* ---- the order pieces (a mode's second word): the four points into the record's +12..+24 ---- */

/* point k ^ lead in place k (1032, 2301, 3210), the command word's flip bits xored to match (0x10, 0x30, 0x20) */
static inline __attribute__((always_inline)) void slv_points(u32 *cmd, const u32 *pt, u32 lead)
{
    u32 k;
    if (lead)
        *(u16 *)cmd ^= (lead & 1 ? 0x10 : 0) ^ (lead & 2 ? 0x30 : 0);
    for (k = 0; k < 4; k++)
        cmd[3 + k] = pt[k ^ lead];
}

/* a packed point's |x| + |y| in ones' complement, 16 bits */
#define SLV_QABS(q)    (((SLV_SWPW(q) ^ ((q) & 0x80000000 ? ~0u : 0)) + ((q) ^ ((q) & 0x8000 ? ~0u : 0))) & 0xFFFF)

/* the texture's second word into +8, then sgl_slv_o_attr */
ORIG(0x06016A70) void sgl_slv_o_tex(SglSlvPoly *c)
{
    c->cmd[2] = MEM32(c->tex + (s32)(s16)c->attr[1] * 8);
    sgl_slv_o_attr(c);
}

/* CMDGRDA (+28) and CMDPMOD:CMDCOLR (+4) from the attributes; the latter is then what sgl_slv_o_test tests */
ORIG(0x06016A7C) void sgl_slv_o_attr(SglSlvPoly *c)
{
    u32 a = *(const u32 *)(c->attr + 2);
    *(u16 *)(c->cmd + 7) = c->attr[4];
    c->cmd[1] = a;
    c->r5 = a;
    sgl_slv_o_test(c);
}

/* in order when bit 18 of r5 is set (from sgl_slv_o_attr: CMDPMOD's bit 2), else sgl_slv_o_lead */
ORIG(0x06016A84) void sgl_slv_o_test(SglSlvPoly *c)
{
    if (c->r5 & 0x40000) {
        u32 pt[4] = { c->rec[0][0], c->rec[1][0], c->rec[2][0], c->rec[3][0] };
        slv_points(c->cmd, pt, 0);
    } else
        sgl_slv_o_lead(c);
}

/* the first point not flagged off the screen leads; with all four flagged, the one nearest the centre (ties to the
 * earlier) */
ORIG(0x06016A92) void sgl_slv_o_lead(SglSlvPoly *c)
{
    u32 pt[4], lead, best, d;
    s32 k;
    for (k = 0; k < 4; k++)
        pt[k] = c->rec[k][0];
    for (lead = 0; lead < 4 && (c->rec[lead][1] & 1); lead++)
        ;
    if (lead == 4) {
        lead = 3;
        best = SLV_QABS(pt[3]);
        for (k = 2; k > 0; k--) {
            d = SLV_QABS(pt[k]);
            if ((s32)d <= (s32)best) { best = d; lead = k; }
        }
        if ((s32)best >= (s32)SLV_QABS(pt[0]))
            lead = 0;
    }
    slv_points(c->cmd, pt, lead);
}

/* ---- the command pieces (a mode's third word): the colour, then the record into its depth list ---- */

/* the light's dot product with the rotated normal (64 bits) */
#define SLV_LIGHT(c)   SLV_MAC3((c)->n, (const s32 *)(SGL_GB + 88))

/* a shading level 0..31 from the dot product (its high word 0: 16 + its top 4 bits, -1: its top 4 bits, more: 31,
 * less: 0) added to base */
static inline __attribute__((always_inline)) u32 slv_level(u64 acc, u32 base)
{
    u32 hi = (u32)(acc >> 32), lo = (u32)acc;
    if (!hi)
        return base + ((lo >> 28) | 16);
    if (!(hi + 1))
        return base + (lo >> 28);
    if ((s32)(hi + 1) >= 0)
        return base + 31;
    return base;
}

/* the texture's second word into +8, then sgl_slv_w_attr */
ORIG(0x06015FD0) void sgl_slv_w_tex(SglSlvPoly *c)
{
    c->cmd[2] = MEM32(c->tex + (s32)(s16)c->attr[1] * 8);
    sgl_slv_w_attr(c);
}

/* CMDGRDA (+28) and CMDPMOD:CMDCOLR (+4) from the attributes, then sgl_slv_link */
ORIG(0x06015FDC) void sgl_slv_w_attr(SglSlvPoly *c)
{
    *(u16 *)(c->cmd + 7) = c->attr[4];
    c->cmd[1] = *(const u32 *)(c->attr + 2);
    sgl_slv_link(c);
}

/* the record into the depth list of the depth's high byte (+30 the depth, +32 the link), the next record */
ORIG(0x06015FE4) void sgl_slv_link(SglSlvPoly *c)
{
    u32 *b, o;
    ((u16 *)c->cmd)[15] = c->depth;
    b = (u32 *)(SGL_G32(56) + ((c->depth >> 8) & 0xFF) * 4);
    o = *b;
    *b = (u32)c->cmd;
    c->cmd[8] = o;
#ifdef PLATFORM_PC
    SLV_EMIT(c->cmd, c->src, c->index);
#endif
    c->cmd += 9;
}

/* a lit polygon. CMDPMOD's bit 2 set: its colour (CMDCOLR, RGB) shaded through the shading tables (GBR+100: the row
 * by the light's dot product, the column by each component), with CMDGRDA from the attributes; clear: Gouraud on with
 * the ramp table of the dot product's level (CMDGRDA = the ramp's base at 0x06016D08 + level; by default 0xFFE0:
 * the grey tables at VDP1 0x7FF00) */
ORIG(0x06016B88) void sgl_slv_w_light(SglSlvPoly *c)
{
    const u16 *a = c->attr;
    u64 acc = SLV_LIGHT(c);
    u32 hi = (u32)(acc >> 32), lo = (u32)acc, base, a3, r0, r1, r2, r3, w;
    if (!((s16)a[2] & 4)) {
        w = *(const u32 *)(a + 2);
        *(u16 *)(c->cmd + 7) = slv_level(acc, SLV_RAMP);
        c->cmd[1] = SLV_SWPW((SLV_SWPW(w) & ~7u) | 4);
        sgl_slv_link(c);
        return;
    }
    a3 = (u32)(s32)(s16)a[3];
    r3 = (SLV_SWPB(a3) >> 2) & 31;
    r1 = a3 & 31;
    r2 = (a3 >> 5) & 31;
    base = SGL_G32(100);
    if (!hi)
        base += ((((lo >> 25) | 0x80) & ~7u) << 2);
    else if (!(hi + 1))
        base += (((lo >> 25) & ~7u) << 2);
    else if ((s32)(hi + 1) > 0)
        base += 0xF8 << 2;
    r1 = (u32)(s32)*(const s8 *)(base + r1);
    r2 = (u32)(s32)*(const s8 *)(base + 0x400 + r2);
    r0 = (u32)(s32)*(const s8 *)(base + 0x800 + r3);
    r0 = SLV_SWPB(r0 | 32);
    r0 = (r0 + (r2 << 3)) << 2;
    r1 |= r0;
    c->cmd[1] = ((u32)(s32)(s16)a[2] << 16) | (r1 & 0xFFFF);
    *(u16 *)(c->cmd + 7) = a[4];
    sgl_slv_link(c);
}

/* a polygon whose palette index (CMDCOLR) moves by the light: + level 0..15 (the dot product's top 3 bits, + 8 when
 * its high word is 0) */
ORIG(0x06016C4C) void sgl_slv_w_shade(SglSlvPoly *c)
{
    u64 acc = SLV_LIGHT(c);
    u32 hi = (u32)(acc >> 32), lo = (u32)acc, w = *(const u32 *)(c->attr + 2);
    if (!hi)
        w += (lo >> 29) | 8;
    else if (!(hi + 1))
        w += lo >> 29;
    else if ((s32)(hi + 1) >= 0)
        w += 15;
    c->cmd[1] = w;
    sgl_slv_link(c);
}

/* a textured lit polygon: the texture's second word into +8; in colour modes 1 and 5 (CMDPMOD bits 3-5) Gouraud on
 * with the ramp table of the light's level, else CMDPMOD:CMDCOLR and CMDGRDA as they are */
ORIG(0x06016C84) void sgl_slv_w_tex_light(SglSlvPoly *c)
{
    u32 w, m;
    c->cmd[2] = MEM32(c->tex + (s32)(s16)c->attr[1] * 8);
    w = *(const u32 *)(c->attr + 2);
    m = (w >> 16) & 0x38;
    if (m == 40 || m == 8) {
        *(u16 *)(c->cmd + 7) = slv_level(SLV_LIGHT(c), SLV_RAMP);
        c->cmd[1] = SLV_SWPW(SLV_SWPW(w) | 4);
    } else {
        c->cmd[1] = w;
        *(u16 *)(c->cmd + 7) = c->attr[4];
    }
    sgl_slv_link(c);
}

/* ---- the Gouraud ramp's base: master functions in the slave's block (X006, X014, X044, X046, the effects and the
 * scenes call them) ---- */

/* the lit pieces' ramp moved to base (CMDGRDA of level 0: VDP1 address base x 8), through the slave (type 48) */
ORIG(0x06016CE6) u32 sgl_ramp_set(u32 base)
{
    return sgl_slave_call(FN(0x06016CF4), base);
}

/* on the slave: the ramp's base */
ORIG(0x06016CF4) void sgl_slv_ramp(u32 base)
{
    MEM16(0x06016D08) = base;
}

/* the ramp back to its default (0xFFE0: the grey tables at 0x7FF00) */
ORIG(0x06016D00) u32 sgl_ramp_reset(void)
{
    return sgl_ramp_set((u32)(s32)*(volatile s16 *)0x06016D0A);
}

/* type 40: n = p[0] records built by the master (36 bytes each, from a down) into the depth lists (by +30's high
 * byte, as a signed halfword shifted unsigned); p[1] is not used */
ORIG(0x06016DD0) u32 *sgl_slv_link_list(u32 a, u32 *p)
{
    u32 *c = (u32 *)a, b = SGL_G32(56), n = p[0], *h, o;
    do {
        h = (u32 *)(b + (((u32)(s32)(s16)((const u16 *)c)[15] >> 8) << 2));
        n--;
        o = *h;
        *h = (u32)c;
        c[8] = o;
        SLV_EMIT(c, p - 2, p[0] - 1 - n);
        c -= 9;
    } while (n);
    SLV_WIN_USED();
    return p + 2;
}

/* ---- type 4 (no argument): the frame's end ---- */

/* the depth lists, nearest list first, from the top of window 0's (0x0602148C's address + 0x3FC down, 128 lists):
 * each list sorted by the low byte of the depth into the 256 sort lists (+0x400), which are then emptied, the highest
 * first, into the SCU's indirect DMA table (0x06021488's address: 12-byte entries, count and VDP1 slot set by the
 * screen command; the record's address written as the source). The frame's first command leads when GBR+176's bit 7
 * is set; when window 1 was drawn into, its clip and origin commands follow and its lists are emptied too. Then the
 * table's end (0x0600EA92 with bit 31), GBR+164 (the slots used less 3), 166 and 168 (the master starts the DMA),
 * window 0's commands into VDP1's slots 1 and 2, the next frame's command buffer and the cache */
ORIG(0x0600E984) u32 *sgl_slv_frame_end(u32 a, u32 *p)
{
    u32 base = MEM32(0x0602148C), *dma = (u32 *)MEM32(0x06021488);
    u32 *sub = (u32 *)(base + 8 * SLV_NLISTS), *bk = sub - 1, *c, k, w0, w1, w2;
#ifdef PLATFORM_PC
    const u32 *dma0 = dma;
#endif
    volatile u32 *vdp = (volatile u32 *)0x25C00020;
    if (MEM8(0x260FFCB0) & 0x80) {
        dma[2] = SLV_TPL;
        dma += 3;
    }
    for (;;) {
        k = SLV_NLISTS;
        c = (u32 *)*bk;
        for (;;) {
            bk--;
            k--;
            if (c) {
                u32 top = 0, cnt = 0, *s, *x;
                do {
                    u32 lb = (((const u16 *)c)[15] & 0xFF) << 2, *nx = (u32 *)c[8];
                    if (!(top >= lb))
                        top = lb;
                    c[8] = *(u32 *)((u32)sub + lb);
                    cnt++;
                    *(u32 *)((u32)sub + lb) = (u32)c;
                    c = nx;
                } while (c);
                bk[1] = 0;
                s = (u32 *)((u32)sub + top);
                for (;;) {
                    do {
                        x = (u32 *)*s;
                        s--;
                    } while (!x);
                    do {
                        u32 *nx = (u32 *)x[8];
                        dma[2] = (u32)x;
                        dma += 3;
                        x = nx;
                        cnt--;
                    } while (x);
                    s[1] = 0;
                    if (!cnt)
                        break;
                }
            }
            if (!k)
                break;
            c = (u32 *)*bk;
        }
        if (!(SGL_G8(169) & 32))
            break;
        SGL_G8(169) = 0;
        SGL_G32(56) = (u32)(bk + 1);
        dma[2] = 0x060FFF00;
        dma[5] = 0x060FFF2C;
        dma += 6;
    }
    dma[2] = 0x8600EA92;
#ifdef PLATFORM_PC
    if (sgl_pc_frame_end)
        sgl_pc_frame_end(dma0, dma);
#endif
    SGL_G8(168) = 1;
    SGL_G16(164) = ((dma[1] & 0xFFFF) >> 5) - 3;
    SGL_G8(166) = 0xFF;
    w0 = MEM32(SLV_WIN);
    w1 = MEM32(SLV_WIN + 12);
    w2 = MEM32(SLV_WIN + 20);
    vdp[0] = w0;
    vdp[3] = w1;
    vdp[5] = w2;
    w0 = MEM32(SLV_WIN + 44);
    w1 = MEM32(SLV_WIN + 56);
    vdp[8] = w0;
    vdp[11] = w1;
    SGL_G32(52) = SGL_G32(64) + MEM32(0x06021490);
    SLV_CCR_PURGE();
    return p - 1;
}

/* ---- types 24 and 28: sprites ---- */

/* their common start: a's low half the depth, its high half CMDCTRL; p[0] the texture (high half) and CMDGRDA, p[1]
 * CMDPMOD:CMDCOLR, p[4] the scale. Returns 0 when the depth is past GBR+160; else the record (put into its depth list
 * at once, taken out again by the caller when the sprite is off the screen) with the texture's width and height times
 * the scale in wh */
ORIG(0x0600EAC4) u32 *sgl_slv_sprite_head(u32 a, u32 *p, u32 *wh)
{
    u32 d = a & 0xFFFF, *c, *h, o;
    const s16 *t;
    if (d > SLV_FAR)
        return 0;
    c = (u32 *)SGL_G32(52);
    *(u16 *)c = a >> 16;
    SLV_WIN_USED();
    ((u16 *)c)[15] = d;
    h = (u32 *)(SGL_G32(56) + ((d >> 8) << 2));
    o = *h;
    *h = (u32)c;
    c[8] = o;
    ((u16 *)c)[14] = ((const u16 *)p)[1];
    c[1] = p[1];
    t = (const s16 *)(SGL_G32(60) + ((u32)((const u16 *)p)[0] << 3));
    c[2] = *(const u32 *)(t + 2);
    wh[0] = (u32)(s32)t[0] * p[4];
    wh[1] = (u32)(s32)t[1] * p[4];
    return c;
}

/* a record taken out of its depth list again (its list's head back to its link) */
#define SLV_UNLINK(c)  (*(u32 *)(SGL_G32(56) + ((((const u16 *)(c))[15] >> 8) & 0xFF) * 4) = (c)[8])

/* type 28: a scaled sprite at the screen point p[2], p[3] (whole parts, tested against GBR+156/158 + GBR+140/142);
 * the command type 1 with a centre zoom point where the zoom point's horizontal half is 0 */
ORIG(0x0600EB22) u32 *sgl_slv_sprite(u32 a, u32 *p)
{
    u32 wh[2], *c, x, y, z;
    c = sgl_slv_sprite_head(a, p, wh);
    if (!c)
        return p + 5;
    x = (u32)(s32)((const s16 *)p)[4];
    y = p[3];
    if (x + (s32)(s16)SGL_G16(156) > (u32)(s32)(s16)SGL_G16(140)
        || (u32)((s32)(s16)(y >> 16) + (s16)SGL_G16(158)) > (u32)(s32)(s16)SGL_G16(142)) {
        SLV_UNLINK(c);
        return p + 5;
    }
    c[3] = SLV_XTR(x, y);
    c[4] = SLV_XTR(wh[0] >> 16, wh[1]);
    z = SLV_SWPB((SLV_SWPW(a) & ~15u) + 1);
    if (!(z & 3)) {
        z |= 2;
        if (!(z & 12))
            z |= 8;
    }
    *(u16 *)c = SLV_SWPB(z);
    SGL_G32(52) = (u32)(c + 9);
    SLV_EMIT(c, p - 2, 0);
    return p + 5;
}

/* type 24: a sprite as four points: the texture's width and height times the scale, each times p[5] and p[6] (the
 * rotation's cosine and sine), corners about the screen point p[2], p[3] (16.16) by the zoom point; dropped when any
 * corner is off the screen range; else the points in the window's order */
ORIG(0x0600EB88) u32 *sgl_slv_sprite4(u32 a, u32 *p)
{
    u32 wh[2], *c, pt[4];
    s32 e[4];
    c = sgl_slv_sprite_head(a, p, wh);
    if (!c)
        return p + 7;
    e[0] = SLV_MID(wh[0], p[5]);        /* r6 */
    e[1] = SLV_MID(wh[1], p[5]);        /* r7 */
    e[2] = SLV_MID(wh[0], p[6]);        /* r2 */
    e[3] = SLV_MID(wh[1], p[6]);        /* r3 */
    if (!sgl_slv_sprite4_corners((SLV_SWPB(SLV_SWPW(a)) & 15), c, e, p[2], p[3], pt)) {
        SLV_UNLINK(c);
        return p + 7;
    }
    SGL_G32(52) = (u32)(c + 9);
    sgl_slv_sprite4_points(c, pt);
    SLV_EMIT(c, p - 2, 0);
    return p + 7;
}

/* the four corners for zoom point zp into pt (whole parts packed x << 16 | y), the flip bits of the zoom points that
 * stand on the far edges written into CMDCTRL (and zoom points with no edge made the centre, 10); 0 when a corner
 * is outside the screen range (x + GBR+156's high half against GBR+140's, y with the low halves, as 16.16).
 * e: the extents (r6 = w cos, r7 = h cos, r2 = w sin, r3 = h sin). The original reaches its 16 cases through the
 * table at 0x0600EBDC */
ORIG(0x0600EC1C) u32 sgl_slv_sprite4_corners(u32 zp, u32 *c, const s32 *e, s32 x, s32 y, u32 *pt)
{
    s32 r6 = e[0], r7 = e[1], r2 = e[2], r3 = e[3], ax, ay, k;
    u32 lim = SGL_G32(140), ofs = SGL_G32(156), lx, ly, ox, oy, ctl = ((const u16 *)c)[0];
    s32 px[4], py[4];
    lx = lim & 0xFFFF0000;
    ly = lim << 16;
    ox = ofs & 0xFFFF0000;
    oy = ofs << 16;
    switch (zp) {
    case 7: *(u16 *)c = ctl ^ 16; r2 = -r2; r6 = -r6; break;
    case 13: *(u16 *)c = ctl ^ 32; r3 = -r3; r7 = -r7; break;
    case 15: *(u16 *)c = ctl ^ 48; r3 = -r3; r7 = -r7; r2 = -r2; r6 = -r6; break;
    case 14: *(u16 *)c = ctl ^ 32; r3 = -r3; r7 = -r7; break;
    case 11: *(u16 *)c = ctl ^ 16; r2 = -r2; r6 = -r6; break;
    case 5: case 6: case 9: case 10: break;
    default: *(u16 *)c = SLV_SWPB((SLV_SWPB(ctl) & ~15u) | 10); zp = 10; break;
    }
    switch (zp) {
    case 5: case 7: case 13: case 15: ax = x; ay = y; break;                                     /* a corner */
    case 6: case 14: ax = x - (r2 >> 1); ay = y - (r6 >> 1); break;                              /* the top edge */
    case 9: case 11: ax = x + (r7 >> 1); ay = y - (r3 >> 1); break;                              /* the left edge */
    default: ax = x - (r2 >> 1) + (r7 >> 1); ay = y - (r3 >> 1) - (r6 >> 1); break;              /* the centre */
    }
    px[0] = ax;              py[0] = ay;
    px[1] = px[0] + r2;      py[1] = py[0] + r6;
    px[2] = px[1] - r7;      py[2] = py[1] + r3;
    px[3] = px[2] - r2;      py[3] = py[2] - r6;
    for (k = 0; k < 4; k++) {
        if ((u32)px[k] + ox > lx || (u32)py[k] + oy > ly)
            return 0;
        pt[k] = ((u32)px[k] & 0xFFFF0000) | ((u32)py[k] >> 16);
    }
    return 1;
}

/* type 24's points into +12..+24: in order when CMDPMOD's bit 2 is set; else the first point inside the window
 * (GBR+148 the offsets, GBR+816 the size) leads, or with none inside the one nearest the centre (ties to the earlier
 * point). The original's slip is kept: when the second point is the nearest it takes the third point's order */
ORIG(0x0600EE24) void sgl_slv_sprite4_points(u32 *c, u32 *pt)
{
    u32 g = SGL_G32(148), best, d, wx, wy, lead = 0;
    s32 cx = (s16)(g >> 16), cy = (s16)g;
    g = SGL_G32(816);
    wy = g & 0xFFFF;
    wx = g >> 16;
    if (!(((const u16 *)c)[2] & 4)) {
        for (lead = 0; lead < 4; lead++)
            if ((u32)((s16)pt[lead] + cy) < wy && wx > (u32)((s16)(pt[lead] >> 16) + cx))
                break;
        if (lead == 4) {
            lead = 3;
            best = SLV_QABS(pt[3]);
            d = SLV_QABS(pt[2]);
            if ((s32)d <= (s32)best) { best = d; lead = 2; }
            d = SLV_QABS(pt[1]);
            if ((s32)d <= (s32)best) { best = d; lead = 2; }
            if ((s32)best >= (s32)SLV_QABS(pt[0]))
                lead = 0;
        }
    }
    slv_points(c, pt, lead);
}
