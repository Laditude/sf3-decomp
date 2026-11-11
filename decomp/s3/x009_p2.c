/* X009 (S3 V1.001): the opening movie player's library, part 2 (0x0603860C-0x06039743): the library's start-up and
 * shut-down, the movie handles (open, close), the ring buffer's bookkeeping, the playback pump and the header check
 * (10 Nov 2026).
 * A movie handle is a slot of a table of 32 words (0x060B9620); the word points to the movie's work block B (named
 * "WORK" at +0, its state "STAT" at +0x38). Below, s = B + 0x38 and its fields are named by their offset from s.
 * s+4 is the state: 1 ready, 2, 3 header read, 4 playing, 5 stopped. The ring buffer of film data: s+0x54 bytes
 * delivered, s+0x58 bytes consumed, s+0x5C the read position, s+0x60 the consume position, s+0x64 its start,
 * s+0x68 its end, s+0x70 its size. */
#include "sf3.h"
#include "x009_lib.h"

/* a word of a block */
#define mv2_w(p, off)     (*(u32 *)((u8 *)(p) + (off)))
#define mv2_sr_get()      ({ u32 _sr; __asm__ volatile("stc sr,%0" : "=r"(_sr)); _sr; })
#define mv2_sr_set(v)     __asm__ volatile("ldc %0,sr" : : "r"(v) : "memory")

/* the library's globals */
#define mv2_tick          (*(u32 *)0x060B9600)    /* frame counter, 0 while no movie is open */
#define mv2_hook_a        (*(u32 *)0x060B9604)    /* two words set by the player (mv_set_hooks) */
#define mv2_hook_b        (*(u32 *)0x060B96C4)
#define mv2_magic         (*(u32 *)0x060B9608)    /* 0x12345678 while the library is started, -1 after its shut-down */
#define mv2_mode          (*(u32 *)0x060B960C)
#define mv2_used          (*(u32 *)0x060B9610)    /* bit mask of the handle slots in use */
#define mv2_g14           (*(u32 *)0x060B9614)
#define mv2_slots         ((u32 *)0x060B9620)     /* 32 handle slots */
#define mv2_bits          ((u32 *)0x0603C158)     /* the bit of each slot */
#define mv2_version       0x060B96A0              /* a copy of the version string */
#define mv2_trace         mv2_w(0x060B96D0, 0x10) /* nonzero: the ring's moves are logged */
#define mv2_lock_a        (*(u32 *)0x0603D3D0)
#define mv2_lock_b        (*(u32 *)0x0603D3D4)
#define mv2_lock_c        (*(u32 *)0x0603D3D8)
#define mv2_lock_d        (*(u32 *)0x0603D3DC)

/* calls by address */
#define mv2_err           CALLF(0x06038594, void, (u32))            /* reports an error code */
#define mv2_c_ffa0        CALLF(FN1ST(0x0600FFA0), void, (s32))
#define mv2_c_b2c4        CALLF(0x0603B2C4, void, (void))
#define mv2_c_a740        CALLF(0x0603A740, void, (void))
#define mv2_c_b3dc        CALLF(0x0603B3DC, void, (void))
#define mv2_c_8570        CALLF(0x06038570, void, (void))
#define mv2_copy          CALLF(0x060210F0, void, (u32, u32, u32))  /* copy (dst, src, n) */
#define mv2_nop           CALLF(0x0603864C, void, (void))
#define mv2_close_h       CALLF(0x06038B20, void, (u32))
#define mv2_get_h         CALLF(0x06039A20, u8 **, (u32))           /* the handle slot of movie n, 0 if none */
#define mv2_vstep         CALLF(0x060387C4, void, (void))
#define mv2_c_a768        CALLF(0x0603A768, void, (void))
#define mv2_c_c520        CALLF(0x0603C520, void, (void))
#define mv2_stop_h        CALLF(0x060390A8, void, (u8 **))
#define mv2_log           CALLF(0x0603B3A8, void, (u32))            /* trace log */
#define mv2_ring_copy     CALLF(0x0603C218, void, (u32, u32, u32))
#define mv2_ring_use      CALLF(0x06038CFC, void, (u8 **, u32))
#define mv2_c_b1b4        CALLF(0x0603B1B4, s32, (u8 **, u32))
#define mv2_c_7738        CALLF(0x06037738, s32, (u8 **))
#define mv2_poll_a        CALLF(FN1ST(0x0600D0DC), s32, (void))
#define mv2_poll_b        CALLF(0x0603CBB0, s32, (void))
#define mv2_slice         CALLF(0x06038E48, void, (u8 *, u8 *, u8 *))
#define mv2_c_cb10        CALLF(0x0603CB10, void, (u8 **, u32))
#define mv2_cmd_a         CALLF(FN1ST(0x0600D0F4), void, (u32, u32, u32))
#define mv2_c_cb70        CALLF(0x0603CB70, void, (void))
#define mv2_cmd_b         CALLF(0x0603CB8C, void, (u32, u32, u32))
#define mv2_drain_h       CALLF(0x06039064, void, (u8 **))
#define mv2_pump_h        CALLF(0x06038EF4, void, (u8 **))
#define mv2_c_c910        CALLF(0x0603C910, void, (u8 **))
#define mv2_c_a884        CALLF(0x0603A884, s32, (u8 **))
#define mv2_udiv          CALLF(0x06021024, s32, (s32, s32))        /* the compiler's divide helper */
#define mv2_c_c9dc        CALLF(0x0603C9DC, void, (u32, u32, u32, u32, u32))
#define mv2_c_c724        CALLF(0x0603C724, void, (u8 **))
#define mv2_c_a7d8        CALLF(0x0603A7D8, void, (u8 **))
#define mv2_c_c5d4        CALLF(0x0603C5D4, void, (u8 **, s32, s32))
#define mv2_play_h        CALLF(0x060390E4, void, (u8 **))
#define mv2_arm_h         CALLF(0x06039228, void, (u8 **))

KEEP(0x0603866C)

/* sets the two words the player hands the library */
ORIG(0x0603860C) void mv_set_hooks(u32 a, u32 b)
{
    mv2_hook_a = a;
    mv2_hook_b = b;
}

/* sets the mode word; mode 3 also calls the routine at 0x0600FFA0 */
ORIG(0x06038624) void mv_set_mode(s32 v)
{
    mv2_mode = v;
    if (mv2_mode == 3)
        mv2_c_ffa0(v);
}

/* does nothing */
ORIG(0x0603864C) void mv_nop(void)
{
}

/* sets the word at +0xF8 of a movie's work block */
ORIG(0x06038658) void mv_set_f8(u8 **h, u32 v)
{
    mv2_w(*h + 0x38, 0xC0) = v;
}

/* starts the library: four set-up calls, the globals cleared, the version string copied, the 32 slots given their
 * first values (index in each byte, serial in the top), the started mark set */
ORIG(0x06038688) void mv_init(void)
{
    u32 i, k;
    mv2_c_b2c4();
    mv2_c_a740();
    mv2_c_b3dc();
    mv2_nop();
    mv2_c_8570();
    mv2_mode = 1;
    mv2_used = 0;
    mv2_tick = 0;
    mv2_g14 = 0;
    mv2_lock_a = 0;
    mv2_lock_b = 0;
    mv2_lock_d = 0;
    mv2_lock_c = 0;
    mv2_copy(mv2_version, 0x0603866C, 32);
    k = 0;
    for (i = 0; i < 32; i++) {
        mv2_slots[i] = (i << 16) | k | (i << 8) | i;
        k += 0x01000000;
    }
    mv2_magic = 0x12345678;
}

/* shuts the library down: every handle in use is closed, the used mask cleared, the started mark set to -1 */
ORIG(0x0603875C) void mv_shutdown(void)
{
    u32 i;
    for (i = 0; i < 32; i++) {
        if (mv2_used & mv2_bits[i])
            mv2_close_h(0x060B9620 + i * 4);
    }
    mv2_used = 0;
    mv2_magic = -1;
}

/* every frame: each open movie's frame counter (+0x108) goes up by one frame, or by its rate (+0x120, in 1/1024
 * units, carried over) when it has one */
ORIG(0x060387C4) void mv_frame_advance(void)
{
    u32 i;
    u8 **p;
    u8 *s;
    s32 v;
    for (i = 0; i < 32; i++) {
        p = mv2_get_h(i);
        if (p) {
            s = *p + 0x38;
            if (mv2_w(s, 0x120) == 0) {
                mv2_w(s, 0x108) = mv2_w(s, 0x108) + 1;
            } else {
                v = mv2_w(s, 0x10C) + mv2_w(s, 0x120);
                mv2_w(s, 0x10C) = v;
                while (v > 0x400) {
                    mv2_w(s, 0x108) = mv2_w(s, 0x108) + 1;
                    v = mv2_w(s, 0x10C) - 0x400;
                    mv2_w(s, 0x10C) = v;
                }
            }
        }
    }
}

/* the library's vertical-blank step (interrupts masked while it runs): when started, counts a frame and runs the
 * frame advance and two more calls */
ORIG(0x0603883C) void mv_vblank(void)
{
    u32 lv = (mv2_sr_get() & 0xF0) >> 4;
    mv2_sr_set(mv2_sr_get() | 0xF0);
    if (mv2_magic == 0x12345678) {
        mv2_tick = mv2_tick + 1;
        mv2_vstep();
        mv2_c_a768();
        mv2_c_c520();
    }
    mv2_sr_set((mv2_sr_get() & 0xFFFFFF0F) | (lv << 4));
}

/* opens a movie: b is the work block, cfg 13 words (copied to b+4..b+0x37; cfg[0] the buffer, cfg[1] its size, cfg[8]
 * a sample size). Takes the first free slot, fills the block (names, ring pointers, zeros) and returns the slot's
 * address (the handle); on an error code reports it and returns 0 (0x103 not started, 0x101 no free slot, 0x102
 * buffer too small) */
ORIG(0x060388B4) u32 *mv_open(u8 *b, u32 unused, u32 *cfg)
{
    u8 *s = b + 0x38;
    u32 i, x, err;
    if (mv2_magic != 0x12345678) {
        err = 0x103;
        goto fail;
    }
    for (i = 0; i < 32; i++) {
        if (!(mv2_used & mv2_bits[i]))
            break;
    }
    if (i == 32) {
        err = 0x101;
        goto fail;
    }
    mv2_w(b, 4) = cfg[0];
    mv2_w(b, 8) = cfg[1];
    mv2_w(b, 0xC) = cfg[2];
    mv2_w(b, 0x10) = cfg[3];
    mv2_w(b, 0x14) = cfg[4];
    mv2_w(b, 0x18) = cfg[5];
    mv2_w(b, 0x1C) = cfg[6];
    mv2_w(b, 0x20) = cfg[7];
    mv2_w(b, 0x24) = cfg[8];
    mv2_w(b, 0x28) = cfg[9];
    mv2_w(b, 0x2C) = cfg[10];
    mv2_w(b, 0x30) = cfg[11];
    mv2_w(b, 0x34) = cfg[12];
    mv2_w(b, 0x180) = cfg[0];
    mv2_w(b, 0) = 0x574F524B;
    mv2_w(s, 0) = 0x53544154;
    mv2_w(s, 0x50) = 0x52494E47;
    mv2_w(s, 0x78) = 0x41554449;
    mv2_w(s, 0xB0) = 0x4E455854;
    mv2_w(s, 0xBC) = 0x43505043;
    mv2_w(s, 0x104) = 0x54494D45;
    mv2_w(s, 0x128) = 0x45525220;
    mv2_w(s, 4) = 0;
    mv2_w(s, 0x54) = 0;
    mv2_w(s, 0x58) = 0;
    mv2_w(s, 0x5C) = cfg[0];
    mv2_w(s, 0x60) = cfg[0];
    x = (cfg[1] & 0x7FF) + 0xB000;
    mv2_w(s, 0x74) = x;
    if (!(cfg[1] > x + 0x800)) {
        err = 0x102;
        goto fail;
    }
    mv2_w(s, 0x70) = cfg[1] - x;
    mv2_w(s, 0x64) = cfg[0];
    mv2_w(s, 0x68) = cfg[0] + mv2_w(s, 0x70);
    mv2_w(s, 8) = 0;
    mv2_w(s, 0xC) = 0;
    mv2_w(s, 0x10) = 0;
    mv2_w(s, 0x12C) = 0;
    mv2_w(s, 0x130) = 0;
    mv2_w(s, 0x134) = 0;
    mv2_w(s, 0x138) = 0;
    mv2_w(s, 0x13C) = 0;
    mv2_w(s, 0x140) = 0;
    mv2_w(s, 0x144) = 0;
    mv2_w(s, 0x18) = 0;
    mv2_w(s, 0x1C) = 0;
    mv2_w(s, 0x20) = 0;
    mv2_w(s, 0x34) = 0;
    mv2_w(s, 0x38) = 0;
    mv2_w(s, 0x3C) = 0;
    mv2_w(s, 0x11C) = 0;
    mv2_w(s, 0xC0) = 1;
    mv2_w(s, 0xC4) = 0;
    mv2_w(s, 0x44) = 0x15;
    mv2_w(s, 0x48) = 0;
    mv2_w(s, 0x4C) = 8;
    mv2_w(s, 0x88) = cfg[8];
    mv2_w(s, 0x90) = 0;
    mv2_w(s, 0x94) = 0;
    mv2_w(s, 0x98) = 0;
    mv2_w(s, 0x9C) = 0;
    mv2_w(s, 0xA0) = 0;
    mv2_w(s, 0xAC) = 0;
    mv2_w(s, 0xB8) = 0;
    mv2_w(s, 0x40) = 0;
    mv2_w(s, 0xB4) = 0;
    mv2_w(s, 0x108) = 0;
    mv2_w(s, 0x10C) = 0;
    mv2_w(s, 0x120) = 0;
    mv2_w(s, 0x124) = 1;
    mv2_used = mv2_used | mv2_bits[i];
    mv2_slots[i] = (u32)b;
    return &mv2_slots[i];
fail:
    mv2_err(err);
    return 0;
}

/* closes a movie: stops it, frees its slot (0x201 reported when the slot isn't in use, 0x103 when not started);
 * the tick counter returns to 0 with the last one */
ORIG(0x06038B20) void mv_close(u8 **h)
{
    s32 i = ((s32)h - 0x060B9620) >> 2;
    u32 err;
    if (mv2_magic != 0x12345678) {
        err = 0x103;
    } else if (!(mv2_used & mv2_bits[i])) {
        err = 0x201;
    } else {
        mv2_stop_h(h);
        mv2_used = ~mv2_bits[i] & mv2_used;
        if (mv2_used == 0)
            mv2_tick = 0;
        return;
    }
    mv2_err(err);
}

/* the ring's next piece to read: *start the read position (0 when the ring holds nothing), *len how many bytes can
 * be read from it in one go, *avail the bytes held in all (the read position first wraps back by the ring's size
 * when it has reached the end and the state is above 2) */
ORIG(0x06038BB4) void mv_ring_span(u8 **h, u32 *start, u32 *len, s32 *avail)
{
    u8 *s = *h + 0x38;
    u32 p = mv2_w(s, 0x5C);
    s32 n;
    u32 v;
    if (p >= mv2_w(s, 0x68) && (s32)mv2_w(s, 4) > 2)
        mv2_w(s, 0x5C) = p - mv2_w(s, 0x70);
    n = mv2_w(s, 0x70) + mv2_w(s, 0x58) - mv2_w(s, 0x54);
    *avail = n;
    if (n > 0) {
        if (mv2_w(s, 0x5C) < mv2_w(s, 0x60))
            *len = n;
        else
            *len = mv2_w(s, 0x68) - mv2_w(s, 0x5C);
        v = mv2_w(s, 0x5C);
    } else {
        *len = 0;
        v = 0;
    }
    *start = v;
}

/* n bytes more delivered into the ring: the totals and the read position move on (wrapping at the end when the
 * state is above 2); logged when tracing */
ORIG(0x06038C2C) void mv_ring_filled(u8 **h, u32 n)
{
    u8 *s = *h + 0x38;
    u32 v;
    mv2_w(s, 0x54) = mv2_w(s, 0x54) + n;
    v = mv2_w(s, 0x5C) + n;
    mv2_w(s, 0x5C) = v;
    if (v >= mv2_w(s, 0x68) && (s32)mv2_w(s, 4) > 2)
        mv2_w(s, 0x5C) = v - mv2_w(s, 0x70);
    if (mv2_trace) {
        mv2_log(0x52577269);
        mv2_log(((n >> 11) << 16) | (mv2_tick & 0xFFFF));
        mv2_log((u32)h);
        mv2_log(mv2_w(s, 0x54) - mv2_w(s, 0x58));
    }
}

/* the data a read of a to a+b ran over the ring's end is copied from the start of the ring (words) */
ORIG(0x06038CC8) void mv_ring_wrap(u8 **h, u32 a, u32 b)
{
    u8 *s = *h + 0x38;
    u32 end = mv2_w(s, 0x68);
    if (a + b > end)
        mv2_ring_copy(end, mv2_w(s, 0x64), (a + b - end + 3) >> 2);
}

/* n bytes consumed from the ring: the consumed total and position move on (wrapping at the end); logged when
 * tracing */
ORIG(0x06038CFC) void mv_ring_used(u8 **h, u32 n)
{
    u8 *s = *h + 0x38;
    u32 v;
    mv2_w(s, 0x58) = mv2_w(s, 0x58) + n;
    v = mv2_w(s, 0x60) + n;
    mv2_w(s, 0x60) = v;
    if (v >= mv2_w(s, 0x68))
        mv2_w(s, 0x60) = v - mv2_w(s, 0x70);
    if (mv2_trace) {
        mv2_log(0x52526561);
        mv2_log((n << 16) | (mv2_tick & 0xFFFF));
        mv2_log((u32)h);
        mv2_log(mv2_w(s, 0x54) - mv2_w(s, 0x58));
    }
}

/* n bytes consumed: at once when no piece is pending (+0xC4 zero), else added to the pending count (+0xCC) */
ORIG(0x06038D8C) void mv_use_or_defer(u8 **h, u32 n)
{
    u8 *s = *h + 0x38;
    if (mv2_w(s, 0xC4) == 0)
        mv2_ring_use(h, n);
    else
        mv2_w(s, 0xCC) = mv2_w(s, 0xCC) + n;
}

/* the bytes delivered and not yet consumed */
ORIG(0x06038DC0) s32 mv_ring_held(u8 **h)
{
    u8 *s = *h + 0x38;
    return mv2_w(s, 0x54) - mv2_w(s, 0x58);
}

/* a lookup of the delivered total (0x0603B1B4) less the call at 0x06037738 */
ORIG(0x06038DD8) s32 mv_delivered_diff(u8 **h)
{
    s32 a = mv2_c_b1b4(h, mv2_w(*h + 0x38, 0x54));
    return a - mv2_c_7738(h);
}

/* the address of the block's first parameter word (B + 4) */
ORIG(0x06038E10) u8 *mv_params(u8 **h)
{
    return *h + 4;
}

/* the address of the block's state part (B + 0x38) */
ORIG(0x06038E1C) u8 *mv_state(u8 **h)
{
    return *h + 0x38;
}

/* the word at B + 0x180 (the film header's address) */
ORIG(0x06038E28) u32 mv_header(u8 **h)
{
    return mv2_w(*h, 0x180);
}

/* sets the block's word at +0x3C to 2 */
ORIG(0x06038E38) void mv_set_3c(u8 **h)
{
    mv2_w(*h, 0x3C) = 2;
}

/* when the entry of the slice table (a + 0xD4 + 12 * +0xD0) is the buffer b+0x20 or a+0x84, the first byte (or
 * halfword, for a 16-bit sample, c+0x26 = 0x10) is copied to the end of the area it names */
ORIG(0x06038E48) void mv_slice_fix(u8 *a, u8 *b, u8 *c)
{
    u8 *p = *(u8 **)(a + 0xD4 + mv2_w(a, 0xD0) * 12);
    if (p == *(u8 **)(b + 0x20) || p == *(u8 **)(a + 0x84)) {
        if (*(u8 *)(c + 0x26) == 0x10)
            *(u16 *)(p + mv2_w(a, 0x80) - 2) = *(u16 *)p;
        else
            *(u8 *)(p + mv2_w(a, 0x80) - 1) = *p;
    }
}

/* takes the lock (0x0603D3D4) if free: 0 and the others set; else -1 */
ORIG(0x06038EA0) s32 mv_lock(void)
{
    u32 old = mv2_lock_b;
    if (old == 0) {
        mv2_lock_b = 1;
        mv2_lock_d = old;
        mv2_lock_c = 1;
        return 0;
    }
    return -1;
}

/* releases the lock when it is the one taken by mv_lock */
ORIG(0x06038ED0) void mv_unlock(void)
{
    if (mv2_lock_c == 1) {
        mv2_lock_c = 0;
        mv2_lock_b = 0;
    }
}

/* one step of the playback pump of a movie (+0xC0 the kind 1 or other, +0xC4 busy): polls the device, fixes the
 * slice, then either finishes the pending piece (clearing +0xC4) or starts the next of the pending list (+0xD0
 * entries of 3 words from +0xD4) */
ORIG(0x06038EF4) void mv_pump(u8 **h)
{
    u8 *b = *h;
    u8 *s = b + 0x38;
    u32 c = mv2_w(b, 0x180);
    s32 v;
    u32 n;
    u8 *q;
    if (mv2_w(s, 0xC0) == 0 || mv2_w(s, 0xC4) == 0)
        return;
    if (mv2_w(s, 0xC0) == 1) {
        v = mv2_poll_a();
        if (v == 1)
            mv2_err(0x802);
        else if (v == 2)
            return;
    } else {
        if (!mv2_poll_b())
            return;
    }
    mv2_slice(s, b + 4, (u8 *)c);
    n = mv2_w(s, 0xD0);
    if (n == 0) {
        mv2_c_cb10(h, mv2_w(s, 0xC8));
        mv2_ring_use(h, mv2_w(s, 0xCC));
        mv2_w(s, 0xC8) = 0;
        mv2_w(s, 0xCC) = 0;
        mv2_w(s, 0xC4) = 0;
        if (mv2_w(s, 0xC0) == 1)
            mv2_lock_a = 0;
        else
            mv2_lock_b = 0;
    } else {
        n = n - 1;
        mv2_w(s, 0xD0) = n;
        if (mv2_w(s, 0xC0) == 1) {
            q = s + n * 12;
            mv2_cmd_a(mv2_w(q, 0xD4), mv2_w(q, 0xD8), mv2_w(q, 0xDC));
        } else {
            if (mv2_lock_d == 0) {
                mv2_lock_d = 1;
                mv2_c_cb70();
            }
            q = s + mv2_w(s, 0xD0) * 12;
            mv2_cmd_b(mv2_w(q, 0xD4), mv2_w(q, 0xD8), mv2_w(q, 0xDC));
        }
    }
}

/* runs the pump until the movie is no longer busy */
ORIG(0x06039064) void mv_drain(u8 **h)
{
    u8 *s = *h + 0x38;
    while (mv2_w(s, 0xC4) != 0)
        mv2_pump_h(h);
}

/* stops a movie: drains the pump, ends playback when playing (state 4), state 5 */
ORIG(0x060390A8) void mv_handle_stop(u8 **h)
{
    u8 *s = *h + 0x38;
    mv2_drain_h(h);
    if (mv2_w(s, 4) == 4)
        mv2_c_c910(h);
    mv2_w(s, 4) = 5;
}

/* leaves the playing state back to ready (1): drains the pump, and when there is a sound part (+0x7C) stops the
 * playback, takes the audio position back and refills the audio ring's slack (a remainder against the sample size)
 * with two copies of the tail */
ORIG(0x060390E4) void mv_play_end(u8 **h)
{
    u8 *b = *h;
    u8 *s = b + 0x38;
    u8 *c = *(u8 **)(b + 0x180);
    s32 x, r11, d;
    u32 r12, v;
    mv2_drain_h(h);
    mv2_w(s, 0x114) = mv2_w(s, 0x108);
    if (mv2_w(s, 0x7C) != 0) {
        mv2_c_c910(h);
        mv2_w(s, 0xA0) = mv2_w(s, 0xA0) + mv2_c_a884(h);
        x = mv2_w(s, 0x98) - mv2_w(s, 0xA0);
        if (c[0x26] != 8)
            x = x * 2;
        d = mv2_w(s, 0x80);
        r11 = (s32)mv2_w(s, 0x88) - x - (s32)mv2_w(b, 0x24);
        r11 = r11 + d * 256;
        r11 = r11 - mv2_udiv(r11, d) * d;
        r12 = mv2_w(s, 0x74) & 0xFFFFFFFC;
        if (c[0x25] == 1) {
            mv2_c_c9dc(mv2_w(s, 0x68), r12, mv2_w(b, 0x24), d, r11);
        } else {
            mv2_c_c9dc(mv2_w(s, 0x68), r12, mv2_w(b, 0x24), d, r11);
            mv2_c_c9dc(mv2_w(s, 0x68), r12, mv2_w(s, 0x84), mv2_w(s, 0x80), r11);
        }
        r11 = (r11 >> 1) * 2;
        v = mv2_w(s, 0x88) - r11;
        mv2_w(s, 0x88) = v;
        if (v < mv2_w(b, 0x24))
            mv2_w(s, 0x88) = v + (mv2_w(s, 0x80) >> 1) * 2;
    }
    mv2_w(s, 4) = 1;
}

/* starts playback (interrupts masked meanwhile): the frame length (0x32E/0x334/0x364/0x36A by the VDP2 TV status
 * bit 0 and the word 0x06000324) at +0xA8, two set-up calls, state 4, the audio position cleared, the frame
 * counter's start taken from +0x108 */
ORIG(0x06039228) void mv_play_start(u8 **h)
{
    u8 *s = *h + 0x38;
    u32 lv, v, r2;
    lv = (mv2_sr_get() & 0xF0) >> 4;
    mv2_sr_set(mv2_sr_get() | 0xF0);
    if (MEM16(0x25F80004) & 1) {
        v = 0x364;
        if (mv2_w(0x06000000, 0x324) == 0)
            v = 0x32E;
    } else {
        v = 0x36A;
        if (mv2_w(0x06000000, 0x324) == 0)
            v = 0x334;
    }
    mv2_w(s, 0xA8) = v;
    mv2_c_c724(h);
    mv2_c_a7d8(h);
    mv2_w(s, 4) = 4;
    mv2_w(s, 0x90) = 0;
    r2 = mv2_w(s, 0x108);
    mv2_w(s, 0x118) = r2;
    mv2_w(s, 0x110) = mv2_w(s, 0x110) + (r2 - mv2_w(s, 0x114));
    mv2_sr_set((mv2_sr_get() & 0xFFFFFF0F) | (lv << 4));
}

/* a playback command: cmd 2 in state 1 starts playing (returns 1); in state 4 cmd 0 ends it (1), cmd 1 sets +0x70
 * to 2 (1); else 0 (also when the block is busy: +0xAC or B+0xF0 nonzero) */
ORIG(0x060392EC) s32 mv_command(u8 **h, s32 cmd)
{
    u8 *b = *h;
    u8 *s = b + 0x38;
    u32 st;
    if (mv2_w(s, 0xAC) != 0 || mv2_w(b, 0xF0) != 0)
        return 0;
    st = mv2_w(s, 4);
    if (st == 1) {
        if (cmd != 2)
            return 0;
        mv2_arm_h(h);
        return 1;
    }
    if (st == 4) {
        if (cmd == 0) {
            mv2_play_h(h);
            return 1;
        }
        if (cmd == 1) {
            mv2_w(s, 0x38) = 2;
            return 1;
        }
    }
    return 0;
}

/* checks the film header once 8 bytes are in: the "FILM" tag, its length, and the sample table; sets up the ring
 * (0x6C the header rounded to 2048, the sound and video areas), the frame length limits and the sample size
 * (+0x80/+0x84). State 3 and 0 on success; -1 when more data is needed or on an error (reported: 0x301 area too
 * small, 0x302 data too large, 0x303 no tag, 0x304 rate too high, 0x305 sample size) */
ORIG(0x06039358) s32 mv_read_header(u8 **h)
{
    u8 *b = *h;
    u8 *s = b + 0x38;
    u8 *c = *(u8 **)(b + 0x180);
    u32 len, i, mx, r1, r2, r3, t, d;
    u32 err;
    u8 *e;
    if (mv2_w(s, 0x54) <= 7)
        return -1;
    if (**(u32 **)(b + 4) != 0x46494C4D) {
        err = 0x303;
        goto fail;
    }
    len = mv2_w(c, 4);
    mv2_w(s, 0x14) = len;
    if (len > mv2_w(s, 0x70)) {
        err = 0x302;
        goto fail;
    }
    if (mv2_w(s, 0x54) < len)
        return -1;
    mv2_w(s, 0x6C) = (len + 0x7FF) & 0xFFFFF800;
    if (mv2_w(c, 0x28) == 0)
        mv2_w(s, 0x7C) = 0;
    else
        mv2_w(s, 0x7C) = mv2_w(b, 0x18);
    mv2_w(s, 0x2C) = mv2_w(c, 0x18) == 0;
    mv2_w(s, 0x30) = mv2_w(s, 0x7C) == 0;
    mv2_w(s, 0x48) = 0;
    mx = 0;
    if (mv2_w(c, 0x18) == 0x72617720) {
        for (i = 1; i < mv2_w(c, 0x3C); i++) {
            e = c + i * 16;
            if (mv2_w(e, 0x48) == 0xFFFFFFFF) {
                mv2_w(s, 0x48) = i;
                if ((s32)mx < (s32)mv2_w(e, 0x44))
                    mx = mv2_w(e, 0x44);
            }
        }
    } else {
        for (i = 1; i < mv2_w(c, 0x3C); i++) {
            e = c + i * 16;
            if (mv2_w(e, 0x48) == 0xFFFFFFFF)
                mv2_w(s, 0x48) = i;
            if ((s32)mx < (s32)mv2_w(e, 0x44))
                mx = mv2_w(e, 0x44);
        }
    }
    if (mv2_w(s, 0x30) != 0)
        mv2_w(s, 0x48) = 0x7FFFFFFF;
    r3 = mv2_w(s, 0x74);
    if (r3 < mx) {
        err = 0x301;
        goto fail;
    }
    r3 = r3 - ((r3 - mx) & 0xFFFFF800);
    mv2_w(s, 0x74) = r3;
    r3 = mv2_w(s, 0x6C) + r3;
    r1 = mv2_w(c, 0x44);
    if ((s32)r1 < (s32)mx)
        r1 = mx;
    r2 = mv2_w(b, 8);
    if (r2 < r1 + r3) {
        err = 0x302;
        goto fail;
    }
    mv2_w(s, 0x70) = r2 - r3;
    r3 = mv2_w(b, 4) + mv2_w(s, 0x6C);
    mv2_w(s, 0x64) = r3;
    mv2_w(s, 0x68) = r3 + mv2_w(s, 0x70);
    if (mv2_w(s, 0x34) == 0)
        mv2_w(s, 0x34) = c[0x24];
    r2 = mv2_w(c, 0x28) >> 16;
    mv2_w(s, 0x8C) = r2;
    if (mv2_w(s, 0x7C) != 0) {
        r2 = r2 * 0x2EE;
        t = (u32)(((unsigned long long)r2 * 0x10624DD3u) >> 38);
        r2 = mv2_w(b, 0x28);
        if (r2 < t) {
            err = 0x304;
            goto fail;
        }
        if ((r2 & 0xFFF) != 0 || (r2 >> 12) - 2 > 14) {
            err = 0x305;
            goto fail;
        }
    }
    d = mv2_w(b, 0x28);
    if (c[0x26] != 8)
        d = d * 2;
    mv2_w(s, 0x80) = d;
    mv2_w(s, 0x84) = mv2_w(b, 0x24) + (d >> 1) * 2;
    mv2_w(s, 0x58) = mv2_w(s, 0x58) + mv2_w(s, 0x14);
    mv2_w(s, 0x60) = mv2_w(s, 0x60) + mv2_w(s, 0x14);
    mv2_w(s, 4) = 3;
    return 0;
fail:
    mv2_err(err);
    return -1;
}

/* when the ring holds the film's whole data (up to the last sample entry, or what the buffer allows): the same
 * start-of-playback steps as mv_play_start, with the frame counter taken from +0x108 for both counters */
ORIG(0x060395A4) void mv_play_start_full(u8 **h)
{
    u8 *b = *h;
    u8 *s = b + 0x38;
    u8 *c = *(u8 **)(b + 0x180);
    u8 *e;
    u32 lv, v, need;
    e = c + (mv2_w(c, 0x3C) - 1) * 16;
    need = mv2_w(c, 4) + mv2_w(e, 0x40) + mv2_w(e, 0x44);
    v = mv2_w(b, 0xC);
    if (need < v)
        v = need;
    if (mv2_w(s, 0x54) < v)
        return;
    lv = (mv2_sr_get() & 0xF0) >> 4;
    mv2_sr_set(mv2_sr_get() | 0xF0);
    if (MEM16(0x25F80004) & 1) {
        v = 0x364;
        if (mv2_w(0x06000000, 0x324) == 0)
            v = 0x32E;
    } else {
        v = 0x36A;
        if (mv2_w(0x06000000, 0x324) == 0)
            v = 0x334;
    }
    mv2_w(s, 0xA8) = v;
    mv2_c_c724(h);
    mv2_c_a7d8(h);
    mv2_w(s, 4) = 4;
    mv2_w(s, 0x90) = 0;
    v = mv2_w(s, 0x108);
    mv2_w(s, 0x118) = v;
    mv2_w(s, 0x110) = v;
    mv2_sr_set((mv2_sr_get() & 0xFFFFFF0F) | (lv << 4));
}

ENTRY(0x06039690)
/* sets the block's flag at +0x74 to 1 when v is 1, else 0 */
ORIG(0x06039690) void mv_set_flag74(u8 **h, s32 v)
{
    mv2_w(*h + 0x38, 0x3C) = (v == 1) ? 1 : 0;
}

/* sets the block's word at +0x6C */
ORIG(0x060396AC) void mv_set_6c(u8 **h, u32 v)
{
    mv2_w(*h + 0x38, 0x34) = v;
}

/* sets the block's word at +0x2C; while playing (state 4) a call at 0x0603C5D4 with -1, -1 */
ORIG(0x060396BC) void mv_set_2c(u8 **h, u32 v)
{
    u8 *b = *h;
    mv2_w(b, 0x2C) = v;
    if (mv2_w(b, 0x3C) == 4)
        mv2_c_c5d4(h, -1, -1);
}

/* sets the block's word at +0x30, likewise */
ORIG(0x060396E0) void mv_set_30(u8 **h, u32 v)
{
    u8 *b = *h;
    mv2_w(b, 0x30) = v;
    if (mv2_w(b, 0x3C) == 4)
        mv2_c_c5d4(h, -1, -1);
}

/* sets the words at s+0x120 and s+0x124; while playing (state 4) the same call */
ORIG(0x06039704) void mv_set_rate(u8 **h, u32 a, u32 bb)
{
    u8 *s = *h + 0x38;
    mv2_w(s, 0x120) = a;
    mv2_w(s, 0x124) = bb;
    if (mv2_w(s, 4) == 4)
        mv2_c_c5d4(h, -1, -1);
}

/* sets the block's word at +0x7C (the sound part) */
ORIG(0x06039734) void mv_set_7c(u8 **h, u32 v)
{
    mv2_w(*h, 0x7C) = v;
}
