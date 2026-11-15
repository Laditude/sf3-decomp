/* X039 (S3 V1.001): the PCM voice library, part 2 (0x060C2370-0x060C3A90)
 * Objects here: a handle h points at the object o (*(u32 *)h); the object's fields are by offset; the part
 * of it from +0x34 (q) holds the stream's state. The library's own work words are at 0x060C7E9C-0x060C7EF0. */
#include "sf3.h"
#include "x039_lib.h"

#define pcm2_F(b, off)    (*(s32 *)((u32)(b) + (off)))          /* a word of a block at an offset */
#define pcm2_FU(b, off)   (*(u32 *)((u32)(b) + (off)))
#define pcm2_O(h)         (*(u32 *)(h))                         /* the object of a handle */

#define pcm2_PEND   (*(u32 *)0x060C7E9C)    /* bit mask of the 32 channels with something pending */
#define pcm2_MAGIC  (*(u32 *)0x060C7EDC)    /* 0x12345678 once the library is started, -1 after the pending run */
#define pcm2_ERRCB  (*(u32 *)0x060C7EAC)    /* error callback: address, 0 = none */
#define pcm2_ERRARG (*(u32 *)0x060C7EB0)    /* its first argument */
#define pcm2_ERR    (*(s32 *)0x060C7EE0)    /* the last error code */
#define pcm2_AREAA  (*(u32 *)0x060C7EA4)    /* the work area's start (4-aligned up) */
#define pcm2_AREAB  (*(u32 *)0x060C7EA8)    /* its size (4-aligned down) */
#define pcm2_CNT    (*(s32 *)0x060C7EEC)    /* count of 0x12345678 service runs */
#define pcm2_W7EA0  (*(u32 *)0x060C7EA0)
#define pcm2_HOOKA  (*(u32 *)0x060C7EF0)    /* set at start to 0x060C54CC */
#define pcm2_HOOKB  (*(u32 *)0x060C7EE8)    /* set at start to 0x060C3148 */
#define pcm2_W7EE4  (*(u32 *)0x060C7EE4)
#define pcm2_IDS    ((u32 *)0x060C7E1C)     /* 32 words: word i = i * 0x01010101 */
#define pcm2_BITS   ((u32 *)0x060C5954)     /* table of 32 channel bits */
#define pcm2_COPY   ((u32 *)0x060C7E08)     /* five words copied by 0x060C2520 */
#define pcm2_TABLE  ((u32 *)0x060C7EB4)   /* two method pointers: word 0 ring info (0x060C3298), word 1 the read advance */

/* the other functions of the library, by address */
#define pcm_memset       CALLF(0x06020EB4, void *, (u32, s32, u32))
#define pcm_sdiv         CALLF(0x06020E14, s32, (s32, s32))
#define pcm_open_a       CALLF(0x060C0988, void, (u32, s32))
#define pcm_open_b       CALLF(0x060C09D0, void, (u32, s32))
#define pcm_sync         CALLF(0x060C644C, s32, (u32 *))
#define pcm_poll         CALLF(0x060C4758, s32, (u32 *))
#define pcm_place        CALLF(0x060C6598, s32, (u32, u32, u32, u32, s32))
#define pcm_vol_a        CALLF(0x060C6200, void, (u32 *))
#define pcm_vol_b        CALLF(0x060C4694, void, (u32 *))
#define pcm_init_a       CALLF(0x060C4594, void, (void))
#define pcm_init_b       CALLF(0x060C44B8, void, (void))
#define pcm_lock         CALLF(0x060C44E4, s32, (void))
#define pcm_unlock       CALLF(0x060C451C, s32, (s32))
#define pcm_service_a    CALLF(0x060C45E0, void, (void))
#define pcm_service_b    CALLF(0x060C5F38, void, (void))
#define pcm_hw_a         CALLF(FN1ST(0x0601A6C4), void, (s32, s32))
#define pcm_hw_read      CALLF(FN1ST(0x0601A048), s32, (s32, s32, s32, s32))
#define pcm_hw_mode      CALLF(FN1ST(0x0601A5F4), s32, (s32, s32))

ORIG(0x060C2370) s32 pcm_read_blocks(u32 *h, s32 want);
ORIG(0x060C2498) s32 pcm_hw_mode_set(u32 *h, s32 mode);
ORIG(0x060C2520) void pcm_copy_five(const u32 *src);
ORIG(0x060C2588) void pcm_clear_cb(void);
ORIG(0x060C25B4) void pcm_error(u32 code);
ORIG(0x060C25F4) s32 pcm_last_error(void);
ORIG(0x060C260C) void pcm_set_errcb(u32 cb, u32 arg);
ORIG(0x060C2634) void pcm_noop(void);
ORIG(0x060C2644) void pcm_set_size(u32 *h, s32 n);
ORIG(0x060C26DC) void pcm_set_28(u32 *h, s32 v);
ORIG(0x060C26F8) void pcm_set_2c(u32 *h, s32 v);
ORIG(0x060C2714) void pcm_set_30(u32 *h, s32 v);
ORIG(0x060C2730) void pcm_set_area(u32 start, u32 size);
ORIG(0x060C27AC) void pcm_start(void);
ORIG(0x060C28A4) void pcm_run_pending(void);
ORIG(0x060C2930) s32 pcm_tick(void);
ORIG(0x060C29A4) void pcm_reset_stream(u32 *h);
ORIG(0x060C2AFC) void pcm_set_tags(u32 *h);
ORIG(0x060C2B9C) u32 *pcm_channel_open(u32 a, s32 *p);
ORIG(0x060C3028) s32 pcm_is_open(s32 hdl);
ORIG(0x060C3084) void pcm_channel_close(s32 hdl);
ORIG(0x060C3148) void pcm_err_308(void);
ORIG(0x060C3174) s32 pcm_configure(u32 *h, const s32 *p);
ORIG(0x060C3238) s32 pcm_ring_size(u32 *h);
ORIG(0x060C3260) s32 pcm_table0(u32 *h, u32 *a, s32 *b, s32 *c);
ORIG(0x060C3298) void pcm_ring_info(u32 *h, u32 *pos, s32 *run, s32 *avail);
ORIG(0x060C333C) void pcm_table1(u32 *h, s32 n);
ORIG(0x060C336C) void pcm_ring_used(u32 *h, s32 n);
ORIG(0x060C33F0) void pcm_ring_fed(u32 *h, s32 n);
ORIG(0x060C3470) void pcm_ring_played(u32 *h, s32 n);
ORIG(0x060C350C) u32 pcm_block_a(u32 *h);
ORIG(0x060C3530) u32 pcm_block_q(u32 *h);
ORIG(0x060C3554) void pcm_set_state2(u32 *h);
ORIG(0x060C3580) s32 pcm_stop(u32 *h);
ORIG(0x060C35CC) s32 pcm_service(u32 *h);
ORIG(0x060C398C) s32 pcm_begin(u32 *h);
ORIG(0x060C3A90) s32 pcm_control(u32 *h, s32 mode);

/* reads up to `want` bytes (cut to the object's own limit) in whole 2,048-byte blocks through the hardware
 * read; a negative result is reported as error 0x901. Sets the blocks done (+0x1E4 of the object) and returns
 * the bytes read (0 when under one block or none) */
ORIG(0x060C2370) s32 pcm_read_blocks(u32 *h, s32 want)
{
    s32 limit, extra, bytes, blocks, r;
    u32 buf, file;
    pcm_table0(h, &buf, &limit, &extra);
    bytes = want;
    if (want > limit)
        bytes = limit;
    blocks = bytes / 2048;
    bytes = blocks * 2048;
    file = pcm2_F(pcm2_O(h), 0x1CC);
    pcm_hw_a(file, blocks);
    pcm2_F(pcm2_O(h), 0x1E4) = 0;
    if (bytes > 0x7FF && blocks > 0) {
        r = pcm_hw_read(file, blocks, buf, bytes);
        if (r < 0) {
            pcm_error(0x901);
            return r;
        }
        pcm_table1(h, r);
        pcm2_F(pcm2_O(h), 0x1E4) = pcm2_F(pcm2_O(h), 0x1E4) + blocks;
        return r;
    }
    return 0;
}

/* stores the mode code (1 -> 2, 2 -> 0, else 3) at +0x1EC and passes it to the hardware with the +0x1CC word */
ORIG(0x060C2498) s32 pcm_hw_mode_set(u32 *h, s32 mode)
{
    s32 v;
    if (mode == 1)
        v = 2;
    else if (mode == 2)
        v = 0;
    else
        v = 3;
    pcm2_F(pcm2_O(h), 0x1EC) = v;
    return pcm_hw_mode(pcm2_F(pcm2_O(h), 0x1CC), pcm2_F(pcm2_O(h), 0x1EC));
}

/* copies a five-word block to the library's own copy */
ORIG(0x060C2520) void pcm_copy_five(const u32 *src)
{
    u32 *d = pcm2_COPY;
    d[0] = src[0];
    d[1] = src[1];
    d[2] = src[2];
    d[3] = src[3];
    d[4] = src[4];
}

/* the version string "PCM Version 1.27 1997-10-18" follows the code in the slot */
KEEP(0x060C2568)

/* clears the last error, the error callback and its argument */
ORIG(0x060C2588) void pcm_clear_cb(void)
{
    pcm2_ERR = 0;
    pcm2_ERRCB = 0;
    pcm2_ERRARG = 0;
}

/* records the error code and calls the error callback (its argument, the code) when one is set */
ORIG(0x060C25B4) void pcm_error(u32 code)
{
    pcm2_ERR = code;
    if (pcm2_ERRCB != 0)
        ((void (*)(u32, u32))pcm2_ERRCB)(pcm2_ERRARG, code);
}

/* returns the last error code */
ORIG(0x060C25F4) s32 pcm_last_error(void)
{
    return pcm2_ERR;
}

/* sets the error callback and its argument */
ORIG(0x060C260C) void pcm_set_errcb(u32 cb, u32 arg)
{
    pcm2_ERRCB = cb;
    pcm2_ERRARG = arg;
}

/* does nothing */
ORIG(0x060C2634) void pcm_noop(void)
{
}

/* sets the stream's size at q+0x90 (q = object + 0x34); q+0x94 gets it doubled when the setting at q+0x28 is
 * above 8; q+0x98 gets (size + 0xDF) / 224 */
ORIG(0x060C2644) void pcm_set_size(u32 *h, s32 n)
{
    u32 q = pcm2_O(h) + 0x34;
    s32 v;
    pcm2_F(q, 0x90) = n;
    v = pcm2_F(q, 0x90);
    if (pcm2_F(q, 0x28) > 8)
        v = v * 2;
    pcm2_F(q, 0x94) = v;
    pcm2_F(q, 0x98) = (pcm2_F(q, 0x90) + 0xDF) / 224;
}

/* three setters of the object's words +0x28, +0x2C, +0x30 */
ORIG(0x060C26DC) void pcm_set_28(u32 *h, s32 v)
{
    pcm2_F(pcm2_O(h), 0x28) = v;
}

ORIG(0x060C26F8) void pcm_set_2c(u32 *h, s32 v)
{
    pcm2_F(pcm2_O(h), 0x2C) = v;
}

ORIG(0x060C2714) void pcm_set_30(u32 *h, s32 v)
{
    pcm2_F(pcm2_O(h), 0x30) = v;
}

/* takes the work area: its start rounded up and its size rounded down to 4 (a size 4 less when the start was
 * moved); error 0x704 when either is 0 */
ORIG(0x060C2730) void pcm_set_area(u32 start, u32 size)
{
    pcm2_AREAA = (start + 3) & 0xFFFFFFFC;
    if (pcm2_AREAA == start)
        pcm2_AREAB = size & 0xFFFFFFFC;
    else
        pcm2_AREAB = (size - 4) & 0xFFFFFFFC;
    if (pcm2_AREAA == 0 || pcm2_AREAB == 0)
        pcm_error(0x704);
}

/* the library's start: the work words cleared, the three set-up calls, the 32 id words (word i = i * 0x01010101),
 * the magic 0x12345678, the two hooks (0x060C54CC, 0x060C3148); returns what the last set-up call gives */
ORIG(0x060C27AC) void pcm_start(void)
{
    s32 i;
    pcm2_PEND = 0;
    pcm2_CNT = 0;
    pcm2_W7EA0 = 0;
    pcm2_AREAA = 0;
    pcm2_AREAB = 0;
    pcm_init_a();
    pcm_noop();
    pcm_clear_cb();
    for (i = 0; i < 32; i++)
        pcm2_IDS[i] = i << 24 | i << 16 | i << 8 | i;
    pcm2_MAGIC = 0x12345678;
    pcm2_HOOKA = 0x060C54CC;
    pcm2_HOOKB = 0x060C3148;
    pcm2_W7EE4 = 0;
    pcm_init_b();
}

/* calls the function at 0x060C3084 for every channel whose bit is set in the pending mask, then clears the mask
 * and sets the magic to -1 */
ORIG(0x060C28A4) void pcm_run_pending(void)
{
    u32 i;
    for (i = 0; i < 32; i++) {
        if ((pcm2_PEND & pcm2_BITS[i]) != 0)
            pcm_channel_close((s32)&pcm2_IDS[i]);
    }
    pcm2_PEND = 0;
    pcm2_MAGIC = 0xFFFFFFFF;
}

/* one service step: takes the lock, raises the level to 15; when the library is started (magic 0x12345678)
 * counts the run and runs the two service calls; then restores the level and returns that call's result */
ORIG(0x060C2930) s32 pcm_tick(void)
{
    s32 saved = pcm_lock();
    pcm_unlock(15);
    if (pcm2_MAGIC == 0x12345678) {
        pcm2_CNT = pcm2_CNT + 1;
        pcm_service_a();
        pcm_service_b();
    }
    return pcm_unlock(saved);
}

/* resets the stream's state words (object + 0x34 block, q) to 0; +0x7C/+0x80 (q+72/76) from the object's +4, q+0x18C and q+0x190 from
 * q+68 */
ORIG(0x060C29A4) void pcm_reset_stream(u32 *h)
{
    u32 o = pcm2_O(h);
    u32 pp = o + 4;
    u32 q = o + 0x34;
    pcm2_F(q, 4) = 0;
    pcm2_F(q, 60) = 0;
    pcm2_F(q, 64) = 0;
    pcm2_F(q, 72) = pcm2_F(pp, 0);
    pcm2_F(q, 76) = pcm2_F(pp, 0);
    pcm2_F(q, 96) = 0;
    pcm2_F(q, 100) = 0;
    pcm2_F(q, 0x80) = 0;
    pcm2_F(q, 0x158) = 0;
    pcm2_F(q, 104) = 0;
    pcm2_F(q, 108) = 0;
    pcm2_F(q, 112) = 0;
    pcm2_F(q, 116) = 0;
    pcm2_F(q, 0x8C) = 0;
    pcm2_F(q, 0x168) = 0;
    pcm2_F(q, 0x16C) = 0;
    pcm2_F(q, 0x170) = 0;
    pcm2_F(q, 0x15C) = 0;
    pcm2_F(q, 0x184) = 0;
    pcm2_F(q, 0x18C) = pcm2_F(q, 68);
    pcm2_F(q, 0x190) = pcm2_F(q, 68);
    pcm2_F(q, 0x188) = 0;
    pcm2_F(q, 0x174) = 0;
    pcm2_F(q, 0x178) = 0;
}

/* writes the four-letter tags of the object's blocks: "WORK" at +0, then in the q block "STAT" +0, "INFO" +20,
 * "RING" +56, "PCM " +84, "SDRV" +0x9C, "COPY" +0xD0, "VBL " +0x128, "ERR " +0x13C */
ORIG(0x060C2AFC) void pcm_set_tags(u32 *h)
{
    u32 o = pcm2_O(h);
    u32 q = o + 0x34;
    pcm2_FU(o, 0) = 0x574F524B;
    pcm2_FU(q, 0) = 0x53544154;
    pcm2_FU(q, 20) = 0x494E464F;
    pcm2_FU(q, 56) = 0x52494E47;
    pcm2_FU(q, 84) = 0x50434D20;
    pcm2_FU(q, 0x9C) = 0x53445256;
    pcm2_FU(q, 0xD0) = 0x434F5059;
    pcm2_FU(q, 0x128) = 0x56424C20;
    pcm2_FU(q, 0x13C) = 0x45525220;
}

#define pcm2_BUSY   (*(u32 *)0x06000324)    /* a system word (0: one setting, else the other) for the timing code at +0xB0 */

/* opens a stream in the block a with the parameters p (12 words): tests the library is started (error 0x103),
 * takes the first free channel (none: 0x101); with the hook word 0x060C7EE4 set the first two parameters are
 * swapped with the third and fourth and kept; a size with low 12 bits (0x305), a unit under 2 (0x304) or over 16
 * (0x305) are refused. Clears the block (0x214 bytes), copies the 12 words to +4, tags it, sets the stream's
 * state words (q = block + 0x34) and the size (0x400 when no hook, else 0x1000 after the two set-up calls).
 * Returns the handle (the channel's id word, which now holds the block), or 0 */
ORIG(0x060C2B9C) u32 *pcm_channel_open(u32 a, s32 *p)
{
    u32 q = a + 0x34;
    u32 i, mode;
    u32 *hdl;
    s32 keep0, keep1;
    if (pcm2_MAGIC != 0x12345678) {
        pcm_error(0x103);
        return 0;
    }
    i = 0;
    while (i < 32 && (pcm2_PEND & pcm2_BITS[i]) != 0)
        i++;
    if (i == 32) {
        pcm_error(0x101);
        return 0;
    }
    if (pcm2_W7EE4 != 0) {
        keep0 = p[0];
        keep1 = p[1];
        p[0] = p[2];
        p[1] = p[3];
    }
    if ((p[3] & 0xFFF) != 0) {
        pcm_error(0x305);
        return 0;
    }
    mode = (u32)p[3] >> 12;
    if (mode < 2) {
        pcm_error(0x304);
        return 0;
    }
    if (mode > 16) {
        pcm_error(0x305);
        return 0;
    }
    pcm2_PEND = pcm2_PEND | pcm2_BITS[i];
    hdl = &pcm2_IDS[i];
    *hdl = a;
    pcm_memset(a, 0, 0x214);
    pcm2_F(a, 4) = p[0];
    pcm2_F(a, 8) = p[1];
    pcm2_F(a, 12) = p[2];
    pcm2_F(a, 16) = p[3];
    pcm2_F(a, 20) = p[4];
    pcm2_F(a, 24) = p[5];
    pcm2_F(a, 28) = p[6];
    pcm2_F(a, 32) = p[7];
    pcm2_F(a, 36) = p[8];
    pcm2_F(a, 40) = p[9];
    pcm2_F(a, 44) = p[10];
    pcm2_F(a, 48) = p[11];
    pcm_set_tags(hdl);
    pcm2_F(q, 4) = 0;
    pcm2_F(q, 8) = 0;
    pcm2_F(q, 12) = 0;
    pcm2_F(q, 16) = 1;
    if (pcm2_W7EE4 == 0) {
        pcm2_F(q, 24) = 2;
        pcm2_F(q, 28) = 1;
        pcm2_F(q, 0x160) = 0;
        pcm2_F(q, 0x164) = 0;
        pcm2_F(q, 0x15C) = 0;
        pcm_set_size(hdl, 0x400);
    } else {
        pcm2_F(q, 24) = 4;
        pcm2_F(q, 28) = 3;
        if (keep1 <= 0x7FF)
            return 0;
        pcm2_F(q, 0x160) = keep0;
        pcm2_F(q, 0x164) = keep1;
        pcm2_F(q, 0x15C) = 1;
        pcm_open_a((u32)hdl, 0x1000);
        pcm_open_b((u32)hdl, 0x1000);
        pcm_set_size(hdl, 0x1000);
    }
    pcm2_F(q, 60) = 0;
    pcm2_F(q, 64) = 0;
    pcm2_F(q, 72) = p[0];
    pcm2_F(q, 76) = p[0];
    pcm2_F(q, 68) = p[0] + p[1];
    pcm2_F(q, 96) = 0;
    pcm2_F(q, 100) = 0;
    pcm2_F(q, 0x80) = 0;
    pcm2_F(q, 0x158) = 0;
    pcm2_F(q, 104) = 0;
    pcm2_F(q, 108) = 0;
    pcm2_F(q, 112) = 0;
    pcm2_F(q, 116) = 0;
    pcm2_F(q, 0x8C) = 0;
    pcm2_F(q, 0x140) = 0;
    pcm2_F(q, 0x144) = 0;
    pcm2_F(q, 0x148) = 0;
    pcm2_F(q, 0x14C) = 0;
    pcm2_F(q, 0x150) = 0;
    pcm2_F(q, 0x138) = 0x060C6F1C;
    pcm2_F(q, 0xD4) = 0;
    pcm2_F(q, 0x168) = 0;
    pcm2_F(q, 0x16C) = 0;
    pcm2_F(q, 0x170) = 0;
    pcm2_F(q, 0x184) = 0;
    pcm2_F(q, 0x188) = 0;
    pcm2_F(q, 0x18C) = pcm2_F(q, 68);
    pcm2_F(q, 0x190) = pcm2_F(q, 68);
    pcm2_F(q, 0x174) = 0;
    pcm2_F(q, 0x178) = 0;
    return hdl;
}

/* 1 when the handle is one of the 32 channel words and its channel is in use, else 0 */
ORIG(0x060C3028) s32 pcm_is_open(s32 hdl)
{
    u32 i = (s32)(hdl - 0x060C7E1C) >> 2;
    if (i < 32 && (pcm2_PEND & pcm2_BITS[i]) != 0)
        return 1;
    return 0;
}

/* closes a channel: error 0x103 when the library is not started, 0x201 when the channel is not in use;
 * else stops it (0x060C3580), frees the channel bit, and clears the run count when none is left */
ORIG(0x060C3084) void pcm_channel_close(s32 hdl)
{
    s32 i = (s32)(hdl - 0x060C7E1C) >> 2;
    if (pcm2_MAGIC != 0x12345678) {
        pcm_error(0x103);
    } else if ((pcm2_PEND & pcm2_BITS[i]) == 0) {
        pcm_error(0x201);
    } else {
        pcm_stop((u32 *)hdl);
        pcm2_PEND = ~pcm2_BITS[i] & pcm2_PEND;
        if (pcm2_PEND == 0)
            pcm2_CNT = 0;
    }
}

/* reports error 0x308 (the hook the library installs at start) */
ORIG(0x060C3148) void pcm_err_308(void)
{
    pcm_error(0x308);
}

/* sets up the stream from a block of 8 words p: state 1 at +0x3C, the words to +0x4C..; kind 6 calls the hook word
 * 0x060C7EE8 (set at start to 0x060C3148); +0x90 the object's +0x10 (doubled above 8 at +0x5C), +0x8C the object's
 * +0xC plus that. Returns the kind (or the hook's result) */
ORIG(0x060C3174) s32 pcm_configure(u32 *h, const s32 *p)
{
    u32 o = pcm2_O(h);
    u32 pp = o + 4;
    u32 r = o + 0x34;
    s32 ret, v;
    pcm2_F(r, 8) = 1;
    pcm2_F(r, 24) = p[0];
    pcm2_F(r, 28) = p[1];
    pcm2_F(r, 32) = p[2];
    pcm2_F(r, 36) = p[3];
    pcm2_F(r, 40) = p[4];
    pcm2_F(r, 44) = p[5];
    pcm2_F(r, 48) = p[6];
    pcm2_F(r, 52) = p[7];
    ret = pcm2_F(r, 28);
    if (ret == 6)
        ret = ((s32 (*)(u32 *))pcm2_HOOKB)(h);
    v = pcm2_F(pp, 12);
    if (pcm2_F(r, 40) > 8)
        v = v * 2;
    pcm2_F(r, 92) = v;
    pcm2_F(r, 88) = pcm2_F(pp, 8) + pcm2_F(r, 92);
    return ret;
}

/* the ring's size: the object's +8 */
ORIG(0x060C3238) s32 pcm_ring_size(u32 *h)
{
    return pcm2_F(pcm2_O(h), 8);
}

/* a call through the method table at the pointer 0x060C7EB4, method 0 (the library's own ring info) */
ORIG(0x060C3260) s32 pcm_table0(u32 *h, u32 *a, s32 *b, s32 *c)
{
    return ((s32 (*)(u32 *, u32 *, s32 *, s32 *))pcm2_TABLE[0])(h, a, b, c);
}

/* the ring state: *avail = the bytes in the ring (size + written - read); empty: *run = *pos = 0; else *pos the
 * play position (+0x7C) and *run the bytes to the ring's end, or to the data's end when the play position is
 * below the write position */
ORIG(0x060C3298) void pcm_ring_info(u32 *h, u32 *pos, s32 *run, s32 *avail)
{
    u32 o = pcm2_O(h);
    u32 pp = o + 4;
    u32 r = o + 0x34;
    *avail = pcm2_F(pp, 4) + pcm2_F(r, 64) - pcm2_F(r, 60);
    if (*avail <= 0) {
        *run = 0;
        *pos = 0;
        return;
    }
    if ((u32)pcm2_F(r, 72) >= (u32)pcm2_F(r, 76))
        *run = pcm2_F(r, 68) - pcm2_F(r, 72);
    else
        *run = *avail;
    *pos = pcm2_F(r, 72);
}

/* a call through the method table, method 1 */
ORIG(0x060C333C) void pcm_table1(u32 *h, s32 n)
{
    ((void (*)(u32 *, s32))pcm2_TABLE[1])(h, n);
}

/* n bytes taken from the ring: the read total (+0x3C) and the play position (+0x48) advance; the play position
 * wraps by the ring size */
ORIG(0x060C336C) void pcm_ring_used(u32 *h, s32 n)
{
    u32 o = pcm2_O(h);
    u32 pp = o + 4;
    u32 r = o + 0x34;
    if (n <= 0)
        return;
    pcm2_F(r, 60) = pcm2_F(r, 60) + n;
    pcm2_F(r, 72) = pcm2_F(r, 72) + n;
    if ((u32)pcm2_F(r, 72) >= (u32)pcm2_F(r, 68))
        pcm2_F(r, 72) = pcm2_F(r, 72) - pcm2_F(pp, 4);
}

/* n bytes written into the ring: the written total (+0x40) and the write position (+0x4C) advance; wraps */
ORIG(0x060C33F0) void pcm_ring_fed(u32 *h, s32 n)
{
    u32 o = pcm2_O(h);
    u32 pp = o + 4;
    u32 r = o + 0x34;
    pcm2_F(r, 64) = pcm2_F(r, 64) + n;
    pcm2_F(r, 76) = pcm2_F(r, 76) + n;
    if ((u32)pcm2_F(r, 76) >= (u32)pcm2_F(r, 68))
        pcm2_F(r, 76) = pcm2_F(r, 76) - pcm2_F(pp, 4);
}

/* n bytes more at the second position pair (+0x184, +0x190); the second wraps at the end + the ring size */
ORIG(0x060C3470) void pcm_ring_played(u32 *h, s32 n)
{
    u32 o = pcm2_O(h);
    u32 pp = o + 4;
    u32 r = o + 0x34;
    pcm2_F(r, 0x184) = pcm2_F(r, 0x184) + n;
    pcm2_F(r, 0x190) = pcm2_F(r, 0x190) + n;
    if ((u32)pcm2_F(r, 0x190) >= (u32)(pcm2_F(r, 68) + pcm2_F(pp, 4)))
        pcm2_F(r, 0x190) = pcm2_F(r, 0x190) - pcm2_F(pp, 4);
}

/* the object + 4 */
ORIG(0x060C350C) u32 pcm_block_a(u32 *h)
{
    return pcm2_O(h) + 4;
}

/* the object + 0x34 */
ORIG(0x060C3530) u32 pcm_block_q(u32 *h)
{
    return pcm2_O(h) + 0x34;
}

/* the stream state (+0x38) = 2 */
ORIG(0x060C3554) void pcm_set_state2(u32 *h)
{
    pcm2_F(pcm2_O(h) + 0x34, 4) = 2;
}

/* stops the stream: when its state is 4, the call at 0x060C644C first; state 5, +0x44 cleared. Returns the
 * state read, or that call's result */
ORIG(0x060C3580) s32 pcm_stop(u32 *h)
{
    u32 r = pcm2_O(h) + 0x34;
    s32 st = pcm2_F(r, 4);
    if (st == 4)
        st = pcm_sync(h);
    pcm2_F(r, 4) = 5;
    pcm2_F(r, 16) = 0;
    return st;
}

/* one service step of a started stream: needs the work area (errors 0x702, 0x703); with the hook word set,
 * waits until a whole unit is there (returns 2 or the quotient while not), polls the position until the low 11
 * bits are clear; takes the poll count, the amount `n` consumed since, hands the ring over twice (kinds 1 and 2)
 * and moves the ring positions back by n. Sets the state to 1 */
ORIG(0x060C35CC) s32 pcm_service(u32 *h)
{
    u32 o = pcm2_O(h);
    u32 pp = o + 4;
    u32 r = o + 0x34;
    s32 ret, got, n, d, a, q, len;
    if (pcm2_AREAA == 0) {
        pcm_error(0x702);
#if OPT_FIX_PCM_RETURN
        return 0x702;
#else
        return ret;
#endif
    }
    if (pcm2_AREAB == 0) {
        pcm_error(0x703);
#if OPT_FIX_PCM_RETURN
        return 0x703;
#else
        return ret;
#endif
    }
    if (pcm2_W7EE4 == 0) {
        got = pcm_poll(h);
    } else {
        if (pcm2_F(r, 36) == 2 && pcm2_F(r, 0x16C) != 0)
            return 2;
        d = pcm2_F(r, 0x17C);
        if (pcm2_F(r, 36) == 2 && pcm2_F(r, 0x16C) == 0) {
            a = pcm2_F(r, 0x188);
            q = pcm_sdiv(a, d);
            if (a - q * d != 0)
                return q;
        } else {
            a = pcm2_F(r, 60);
            q = pcm_sdiv(a, d);
            if (a - q * d != 0)
                return q;
        }
        if (pcm2_F(r, 0x178) == 1)
            ((void (*)(u32 *))pcm2_F(r, 0x138))(h);
        do {
            got = pcm_poll(h);
        } while ((got & 0x7FF) != 0);
    }
    pcm2_F(r, 0x130) = pcm2_CNT;
    pcm_sync(h);
    pcm2_F(r, 116) = pcm2_F(r, 116) + got;
    len = pcm2_F(r, 108) - pcm2_F(r, 116);
    a = pcm2_F(r, 96);
    if (pcm2_F(r, 40) > 8)
        n = a - len * 2;
    else
        n = a - len;
    n = n + (pcm2_F(r, 92) << 8);
    n = n - pcm_sdiv(n, pcm2_F(r, 92)) * pcm2_F(r, 92);
    if (pcm2_F(r, 36) == 1) {
        ret = pcm_place(pcm2_AREAA, pcm2_AREAB, pcm2_F(pp, 8), pcm2_F(r, 92), n);
    } else {
        pcm_place(pcm2_AREAA, pcm2_AREAB, pcm2_F(pp, 8), pcm2_F(r, 92), n);
        ret = pcm_place(pcm2_AREAA, pcm2_AREAB, pcm2_F(r, 88), pcm2_F(r, 92), n);
    }
    pcm2_F(r, 96) = pcm2_F(r, 96) - n;
    if (pcm2_F(r, 96) < 0)
        pcm2_F(r, 96) = pcm2_F(r, 96) + pcm2_F(r, 92);
    if (pcm2_W7EE4 != 0) {
        pcm2_F(r, 72) = pcm2_F(r, 72) - n;
        if ((u32)pcm2_F(r, 72) < (u32)pcm2_F(pp, 0))
            pcm2_F(r, 72) = pcm2_F(r, 72) + pcm2_F(pp, 4);
        pcm2_F(r, 76) = pcm2_F(r, 72);
        ret = pcm2_F(r, 36);
        if (ret == 2) {
            pcm2_F(r, 0x18C) = pcm2_F(r, 0x18C) - n;
            if ((u32)pcm2_F(r, 0x18C) < (u32)pcm2_F(r, 68))
                pcm2_F(r, 0x18C) = pcm2_F(r, 0x18C) + pcm2_F(pp, 4);
            pcm2_F(r, 0x190) = pcm2_F(r, 0x18C);
        }
    }
    pcm2_F(r, 4) = 1;
    return ret;
}

/* starts the stream: lock at level 15; the word at +0xB0 = one of four timing values (0x32E, 0x364, 0x334,
 * 0x36A) by VDP2 status bit 0 (the display standard) and the system word 0x06000324; two set-up calls; state 4,
 * +0x98 cleared, +0x134 = the run count, +0x12C += +0x134 - +0x130; the level restored. Returns that call's
 * result */
ORIG(0x060C398C) s32 pcm_begin(u32 *h)
{
    u32 o = pcm2_O(h);
    u32 r = o + 0x34;
    s32 saved = pcm_lock();
    pcm_unlock(15);
    if ((MEM16(0x25F80004) & 1) != 0)
        pcm2_F(r, 124) = (pcm2_BUSY == 0) ? 0x32E : 0x364;
    else
        pcm2_F(r, 124) = (pcm2_BUSY == 0) ? 0x334 : 0x36A;
    pcm_vol_a(h);
    pcm_vol_b(h);
    pcm2_F(r, 4) = 4;
    pcm2_F(r, 100) = 0;
    pcm2_F(r, 0x134) = pcm2_CNT;
    pcm2_F(r, 0x12C) = pcm2_F(r, 0x12C) + (pcm2_F(r, 0x134) - pcm2_F(r, 0x130));
    return pcm_unlock(saved);
}

/* control: state 1 and mode 1 begins the stream (0x060C398C); state 4 and mode 0 services it (0x060C35CC).
 * Returns the state, the mode (state 1), or the call's result */
ORIG(0x060C3A90) s32 pcm_control(u32 *h, s32 mode)
{
    u32 r = pcm2_O(h) + 0x34;
    s32 st = pcm2_F(r, 4);
    if (st == 1) {
        st = mode;
        if (mode == 1)
            st = pcm_begin(h);
    } else if (st == 4 && mode == 0) {
        st = pcm_service(h);
    }
    return st;
}
