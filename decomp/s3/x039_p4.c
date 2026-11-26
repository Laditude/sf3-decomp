/* X039 (S3 V1.001): the PCM voice library, part 4 (0x060C50D8-0x060C7278, the end of the module): the AIFF/AIFC
 * header reader, the memory moves, the sound-slot poll, the CD-block position commands, the status-register
 * moves, and the ring buffer bookkeeping and pump (the stream's data moved from the ring to the two output areas). */
#include "sf3.h"
#include "x039_lib.h"

/* starts our list misses: three small fill/copy functions in the slot of 0x060C5538 (after its tables), called
 * from nowhere in the module (the library linked whole) */
ENTRY(0x060C59DC)
ENTRY(0x060C5A34)
ENTRY(0x060C5A7C)
/* data the original keeps inside slots: the chunk tags after 0x060C54CC (8-byte entries, four letters each), the
 * 32 bit-mask words and the 8 bit-mask bytes (0x060C59D4) at the end of 0x060C5538's slot, the 256-byte table
 * after 0x060C5C78 (the log table for the clock divisions), and the module's function-pointer words and state
 * after 0x060C7278 */
KEEP(0x060C54F8)
KEEP(0x060C5954)
KEEP(0x060C5CEC)
KEEP(0x060C7390)

/* ---- memory the PCM library works in (ours) ---- */
#define pcm4_f(rec, off)  (*(s32 *)((u32)(rec) + (off)))   /* a 32-bit field of a record */
#define pcm4_u(rec, off)  (*(u32 *)((u32)(rec) + (off)))
#define PCM4_BUSY         (*(s32 *)0x060C7ED0)     /* nonzero: no new parts start (a stream is being torn down) */
#define PCM4_TICK         (*(s32 *)0x060C7EEC)     /* the frame count the objects' counters are compared with */
#define PCM4_CALLBACK     (*(u32 *)0x060C7EF0)     /* the function an APCM chunk calls (ctx, chunk) */
#define PCM4_SND_LAST     0x060C7EC8               /* the 8 sound-slot bytes seen last */
#define PCM4_SNDREG       0x25A00404               /* sound RAM: pointer to the slot table */
#define PCM4_SNDTAB       0x25A000A0               /* sound RAM: slot bytes */
#define PCM4_BITBYTE      0x060C59D4               /* kept table: 1 << n, 8 bytes */
#define PCM4_LOG2TAB      0x060C5CEC               /* kept table: bit count of n, 256 bytes */
#define PCM4_TAG_FORM     (*(u32 *)0x060C54F8)     /* kept tags */
#define PCM4_TAG_AIFF     (*(u32 *)0x060C5500)
#define PCM4_TAG_COMM     (*(u32 *)0x060C5508)
#define PCM4_TAG_SSND     (*(u32 *)0x060C5510)
#define PCM4_TAG_APCM     (*(u32 *)0x060C5518)
#define PCM4_TAG_AIFC     (*(u32 *)0x060C5520)
#define PCM4_TAG_NONE     (*(u32 *)0x060C5528)
#define PCM4_TAG_IMA4     (*(u32 *)0x060C5530)
/* the big-endian 32 bits at two halfwords */
#define pcm4_be32(p, i)   ((((s32)(p)[i] << 16) & 0xFFFF0000) | ((s32)(p)[(i) + 1] & 0xFFFF))

/* calls into other parts */
#define pcm4_div        CALLF(0x06020E14, s32, (s32, s32))      /* signed a / b (the compiler's helper) */
#define pcm4_shr        CALLF(0x06020D3C, u32, (u32, s32))      /* a >> b, unsigned (the compiler's helper) */
#define pcm4_cd_cmd1    CALLF(FN1ST(0x06018424), u8, (u32))
#define pcm4_cd_cmd2    CALLF(FN1ST(0x06018270), u8, (u8 *, u8 *))
#define pcm4_cd_cmd3    CALLF(FN1ST(0x060184E8), u8, (u8 *))
#define pcm4_hdr_setup  CALLF(0x060C4480, s32, (u32))
#define pcm4_slot       CALLF(0x060C41AC, u32 *, (u32))         /* object n of the 32, or 0 */
#define pcm4_notify     CALLF(0x060C4694, void, (u32 *))
#define pcm4_pos        CALLF(0x060C4974, s32, (u32 *, s32 *))
#define pcm4_error      CALLF(0x060C25B4, s32, (u32))           /* reports an error code */
#define pcm4_advance    CALLF(0x060C33F0, s32, (u32 *, s32))
#define pcm4_advance2   CALLF(0x060C3470, s32, (u32 *, s32))
#define pcm4_get3       CALLF(0x060C3260, void, (u32 *, s32 *, s32 *, s32 *))
#define pcm4_comm       CALLF(0x060C5344, s32, (u32 *, s16 *))
#define pcm4_aifc_comm  CALLF(0x060C53FC, s32, (u32 *, s16 *))
#define pcm4_ssnd       CALLF(0x060C5488, void, (u32 *, s16 *))
#define pcm4_toggle     CALLF(0x060C5294, s32, (u32))
#define pcm4_move8      CALLF(0x060C5ADC, void, (u32, u32, s32))
#define pcm4_move32     CALLF(0x060C5B70, void, (u32, u32, s32))
#define pcm4_rot8       CALLF(0x060C5C10, void, (u32, u32, s32, s32))
#define pcm4_rot32      CALLF(0x060C5C78, void, (u32, u32, s32, s32))
#define pcm4_notify_mask CALLF(0x060C5E14, void, (u32))
#define pcm4_latch      CALLF(0x060C5EFC, u32, (u32))
#define pcm4_spin       CALLF(0x060C5DEC, void, (s32))
#define pcm4_sr_level   CALLF(0x060C64E8, u32, (void))
#define pcm4_sr_set_lvl CALLF(0x060C6520, void, (u32))
#define pcm4_sr_set     CALLF(0x060C656C, void, (u32))
#define pcm4_sr_get     CALLF(0x060C657C, u32, (void))
#define pcm4_free       CALLF(0x060C6650, s32, (u32 *, s32 *, s32 *, s32 *, s32 *))
#define pcm4_adv        CALLF(0x060C6764, void, (u32 *, s32))
#define pcm4_commit     CALLF(0x060C6814, s32, (u32 *, s32))
#define pcm4_flush      CALLF(0x060C6D24, s32, (u32 *))
#define pcm4_wrap8      CALLF(0x060C6C90, s32, (u32 *, u32 *))
#define pcm4_wrap16     CALLF(0x060C6BDC, s32, (u32 *, u32 *))
#define pcm4_deint8     CALLF(0x060C6B38, s32, (u32 *, u32 *))
#define pcm4_deint16    CALLF(0x060C6A90, s32, (u32 *, u32 *))
#define pcm4_adv_wrap   CALLF(0x060C70C4, s32, (u32 *, s32))
#define pcm4_limit      CALLF(0x060C7148, s32, (u32 *, u32, s32 *))

/* hands the table at 0x060C73D0 (three function words) to the registration function; returns its result */
ORIG(0x060C50D8) void pcm_register_table(void)
{
    pcm4_hdr_setup(0x060C73D0);
}

/* starts the next part of a stream when the counts line up (a = the stream's work area): not while the library is
 * busy unless forced by flag; the part needs a whole number of blocks (the byte count v / the block size at +0x17C)
 * and the ring counts at least the minimums; then it marks the part (+0x168 = 4, +0x170 = 1) and toggles the
 * double buffer. 1: started, 0: not */
ORIG(0x060C5104) s32 pcm_part_start(u32 *ctx, u32 a, s32 flag)
{
    s32 v, d;
    if (pcm4_f(a, 0x24) == 2 && pcm4_f(a, 0x16C) == 0)
        v = pcm4_f(a, 0x188);
    else
        v = pcm4_f(a, 0x3C);
    if (PCM4_BUSY == 0 || flag != 0) {
        if (PCM4_BUSY != 0)
            return 0;
        if (pcm4_f(a, 0x6C) < pcm4_f(*ctx, 0x2C))
            return 0;
        if (v < pcm4_f(*ctx, 0x28))
            return 0;
        d = pcm4_f(a, 0x17C);
        if (v != pcm4_div(v, d) * d)
            return 0;
    }
    if (pcm4_f(a, 0x24) == 2 && pcm4_f(a, 0x16C) == 0)
        return 0;
    pcm4_f(a, 0x168) = 4;
    pcm4_f(a, 0x170) = 1;
    pcm4_toggle(a);
    return 1;
}

/* the next block's addresses: unless the work area a is in its second plane, the ring is moved on by b (0x060C6764);
 * the three outputs of 0x060C3260 are read and the second returned */
ORIG(0x060C5224) s32 pcm_next_block(u32 *ctx, u32 unused, u32 a, s32 b)
{
    s32 o[3];
    if (pcm4_f(a, 0x24) != 2 || pcm4_f(a, 0x16C) != 0)
        pcm4_adv(ctx, b);
    pcm4_get3(ctx, &o[0], &o[1], &o[2]);
    return o[1];
}

/* sets the double-buffer state: +0x178 = 1; when the block size at +0x17C divides the byte count (at +0x188 in the
 * second plane, else +0x3C) the half flag at +0x16C flips (1 - it). Returns the quotient */
ORIG(0x060C5294) s32 pcm_part_toggle(u32 a)
{
    s32 d, v, q;
    pcm4_f(a, 0x178) = 1;
    d = pcm4_f(a, 0x17C);
    if (pcm4_f(a, 0x24) == 2 && pcm4_f(a, 0x16C) == 0) {
        v = pcm4_f(a, 0x188);
        q = pcm4_div(v, d);
        if (v != q * d)
            return q;
    } else {
        v = pcm4_f(a, 0x3C);
        q = pcm4_div(v, d);
        if (v != q * d)
            return q;
    }
    pcm4_f(a, 0x16C) = 1 - pcm4_f(a, 0x16C);
    return q;
}

/* the AIFF COMM chunk (hdr = the chunk): channel count (+0x58), bits (+0x5C), the frame count (+0x60), the sample
 * rate scaled (+0x60 shifted by 0x400E minus the exponent word), the format word (+0x64); +0x50 = 1. 1 when the
 * stream is already in state 1 (+0x3C) and nothing is read */
ORIG(0x060C5344) s32 pcm_aiff_comm(u32 *ctx, s16 *h)
{
    u32 s = *ctx;
    s32 r;
    if (pcm4_f(s, 0x3C) == 1)
        return 1;
    pcm4_f(s, 0x58) = h[4];
    pcm4_f(s, 0x5C) = h[7];
    pcm4_f(s, 0x60) = h[9] & 0xFFFF;
    r = pcm4_shr(pcm4_f(s, 0x60), 0x400E - h[8]);
    pcm4_f(s, 0x60) = r;
    pcm4_f(s, 0x64) = (((s32)h[5] << 16) & 0xFFFF0000) | ((s32)h[6] & 0xFFFF);
    pcm4_f(s, 0x50) = 1;
    return r;
}

/* the AIFC COMM chunk: the AIFF one, then the compression tag (+0x68) and +0x50 = 6, the format word times 64 */
ORIG(0x060C53FC) s32 pcm_aifc_comm(u32 *ctx, s16 *h)
{
    u32 s = *ctx;
    s32 r;
    if (pcm4_f(s, 0x3C) == 1)
        return 1;
    r = pcm4_comm(ctx, h);
    pcm4_f(s, 0x68) = (((s32)h[13] << 16) & 0xFFFF0000) | ((s32)h[14] & 0xFFFF);
    pcm4_f(s, 0x50) = 6;
    pcm4_f(s, 0x64) = pcm4_f(s, 0x64) * 0x40;
    return r;
}

/* the SSND chunk: where the sound data starts relative to the buffer: +0x84 = chunk - (buffer - 0x10) */
ORIG(0x060C5488) void pcm_aiff_ssnd(u32 *ctx, s16 *h)
{
    u32 s = *ctx;
    pcm4_f(s, 0x84) = (s32)h - (pcm4_f(s, 4) - 0x10);
}

/* reports error 0x308 */
ORIG(0x060C54CC) void pcm_chunk_err_308(u32 *ctx, u32 x)
{
    pcm4_error(0x308);
}

/* reads the file header held at +4 (+0x70 bytes of it loaded): FORM, size (+0x54 = size + 8), then AIFF (+0x4C = 2)
 * or AIFC (+0x4C = 3); walks the chunks from byte 12: COMM (read; remembered), SSND (read; ends the walk: 0 when a
 * COMM was seen before, else error 0x306 and -1), and in AIFF an APCM chunk (the callback at 0x060C7EF0, same
 * ending); in AIFC the COMM's compression tag must be NONE or ima4 (else error 0x307). Errors: 0x303 a bad tag,
 * 0x302 the chunks run past the buffer's size (+8). Returns 0 or -1 */
ORIG(0x060C5538) s32 pcm_chunks_parse(u32 *ctx)
{
    u32 s, a, chunk, next;
    s16 *h;
    s32 off, seen, tag;
    u32 hp;
    s = *ctx;
    hp = (u32)&pcm4_f(s, 4);
    a = s + 0x34;
    h = (s16 *)pcm4_u(hp, 0);
    next = pcm4_u(hp, 0);
    seen = 0;
    next = next + 12;
    off = 0 + 12;
    if (off + 0x20 > pcm4_f(a, 0x3C))
        return -1;
    if (pcm4_be32(h, 0) != PCM4_TAG_FORM) {
        pcm4_error(0x303);
        return -1;
    }
    pcm4_f(a, 0x20) = pcm4_be32(h, 2) + 8;
    if (pcm4_be32(h, 4) == PCM4_TAG_AIFF) {
        pcm4_f(a, 0x18) = 2;
        for (;;) {
            chunk = next;
            next = pcm4_be32((s16 *)chunk, 2) + 8 + next;
            off = off + 8 + pcm4_be32((s16 *)chunk, 2);
            tag = pcm4_be32((s16 *)chunk, 0);
            if (tag == PCM4_TAG_COMM) {
                pcm4_comm(ctx, (s16 *)chunk);
                seen = 1;
            } else if (tag == PCM4_TAG_SSND) {
                pcm4_ssnd(ctx, (s16 *)chunk);
                if (seen == 0) {
                    pcm4_error(0x306);
                    return -1;
                }
                return 0;
            } else if (tag == PCM4_TAG_APCM) {
                ((void (*)(u32 *, u32))PCM4_CALLBACK)(ctx, chunk);
                if (seen == 0) {
                    pcm4_error(0x306);
                    return -1;
                }
                return 0;
            }
            if (off + 0x20 > pcm4_f(a, 0x3C)) {
                if (off > pcm4_f(hp, 4)) {
                    pcm4_error(0x302);
                    return -1;
                }
                return -1;
            }
        }
    } else if (pcm4_be32(h, 4) == PCM4_TAG_AIFC) {
        pcm4_f(a, 0x18) = 3;
        for (;;) {
            chunk = next;
            next = pcm4_be32((s16 *)chunk, 2) + 8 + next;
            tag = pcm4_be32((s16 *)chunk, 0);
            if (tag == PCM4_TAG_COMM) {
                pcm4_aifc_comm(ctx, (s16 *)chunk);
                seen = 1;
                if (pcm4_f(a, 0x34) != PCM4_TAG_NONE && pcm4_f(a, 0x34) != PCM4_TAG_IMA4) {
                    pcm4_error(0x307);
                    return -1;
                }
            } else if (tag == PCM4_TAG_SSND) {
                pcm4_ssnd(ctx, (s16 *)chunk);
                if (seen == 0) {
                    pcm4_error(0x306);
                    return -1;
                }
                return 0;
            }
            if (off + 0x20 > pcm4_f(a, 0x3C)) {
                if (off > pcm4_f(hp, 4)) {
                    pcm4_error(0x302);
                    return -1;
                }
                return -1;
            }
        }
    }
    pcm4_error(0x303);
    return -1;
}

/* fills n halfwords at dst with v, from the end backward */
ORIG(0x060C59DC) void pcm_fill16(u16 *dst, u32 v, s32 n)
{
    u16 *p = dst + n;
    while (--n >= 0)
        *--p = (u16)v;
}

/* fills n words at dst with v, from the end backward */
ORIG(0x060C5A34) void pcm_fill32(u32 *dst, u32 v, s32 n)
{
    u32 *p = dst + n;
    while (--n >= 0)
        *--p = v;
}

/* copies n words from src to dst, from the end backward */
ORIG(0x060C5A7C) void pcm_copy32_back(u32 *dst, u32 *src, s32 n)
{
    dst += n;
    src += n;
    while (--n >= 0)
        *--dst = *--src;
}

/* moves n bytes (an overlapping move: forward when dst is below src, backward when above) */
ORIG(0x060C5ADC) void pcm_move8(u8 *dst, u8 *src, s32 n)
{
    if (dst < src) {
        while (--n >= 0)
            *dst++ = *src++;
    } else if (dst > src) {
        dst += n;
        src += n;
        while (--n >= 0)
            *--dst = *--src;
    }
}

/* the same for n words */
ORIG(0x060C5B70) void pcm_move32(u32 *dst, u32 *src, s32 n)
{
    if (dst < src) {
        while (--n >= 0)
            *dst++ = *src++;
    } else if (dst > src) {
        dst += n;
        src += n;
        while (--n >= 0)
            *--dst = *--src;
    }
}

/* rotates the ring of n bytes at b by m bytes with a scratch area a (m bytes): a = b[0..m), b slides down by m,
 * and a goes to the end */
ORIG(0x060C5C10) void pcm_rotate8(u32 a, u32 b, s32 n, s32 m)
{
    n -= m;
    pcm4_move8(a, b, m);
    pcm4_move8(b, b + m, n);
    b += n;
    pcm4_move8(b, a, m);
}

/* the same on words */
ORIG(0x060C5C78) void pcm_rotate32(u32 a, u32 b, s32 n, s32 m)
{
    n -= m;
    pcm4_move32(a, b, m);
    pcm4_move32(b, b + m * 4, n);
    b += n * 4;
    pcm4_move32(b, a, m);
}

/* a timing loop: n passes */
ORIG(0x060C5DEC) void pcm_spin(s32 n)
{
    volatile s32 k = n;
    do {
        k--;
    } while (k > 0);
}

/* for each of the 32 objects whose state (+0x38) is 4, whose sound-slot byte (table at 0x060C59D4) has a bit in
 * mask and whose counter (+0x174 - the global tick) is more than 2 behind: marks it (+0x174 = 1), counts it at
 * +0x98 and notifies it */
ORIG(0x060C5E14) void pcm_snd_notify(u32 mask)
{
    u32 i, rec;
    u32 *pp;
    mask = (u8)mask;
    for (i = 0; i < 32; i++) {
        pp = pcm4_slot(i);
        if (pp) {
            rec = *pp;
            if (pcm4_f(rec, 0x38) == 4
                && (*(u8 *)(PCM4_BITBYTE + pcm4_f(rec, 0x18)) & mask) != 0
                && PCM4_TICK - pcm4_f(rec, 0x34 + 0x134) > 2) {
                pcm4_f(rec, 0x34 + 0x174) = 1;
                pcm4_f(rec, 0x98) = pcm4_f(rec, 0x98) + 1;
                pcm4_notify(pp);
            }
        }
    }
}

/* takes slot i's byte from sound RAM into the table of last-seen bytes */
ORIG(0x060C5EFC) void pcm_snd_latch(u32 i)
{
    *(u8 *)(PCM4_SND_LAST + i) = MEM8(PCM4_SNDTAB + i * 2 + MEM32(PCM4_SNDREG));
}

/* reads the 8 slot bytes; those that changed are kept and their bits collected; if any, the notify runs */
ORIG(0x060C5F38) void pcm_snd_poll(void)
{
    s32 i;
    u8 mask;
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (*(u8 *)(PCM4_SND_LAST + i) != MEM8(PCM4_SNDTAB + i * 2 + MEM32(PCM4_SNDREG))) {
            *(u8 *)(PCM4_SND_LAST + i) = MEM8(PCM4_SNDTAB + i * 2 + MEM32(PCM4_SNDREG));
            mask = mask | *(u8 *)(PCM4_BITBYTE + i);
        }
    }
    if (mask != 0)
        pcm4_notify_mask(mask);
}

/* sends a position command to the CD block (the stream's count scaled by a division and a shift table, the
 * stream's bytes 0x1B/0x23/0x1F/0x27, p and q where not -1), with interrupts masked and retried while the block is
 * busy (a timing loop in between). Returns what the last status move returns */
ORIG(0x060C600C) void pcm_cd_send_pos(u32 *ctx, s32 p, s32 q)
{
    u32 s, a, lvl;
    u8 c[12];
    s32 t, sh, d, v;
    s = *ctx;
    a = s + 0x34;
    t = pcm4_div(0xAC44, pcm4_f(a, 0x2C) + 1);
    d = *(s8 *)(PCM4_LOG2TAB + t);
    sh = pcm4_shr(0xAC44, d);
    v = pcm4_div((pcm4_f(a, 0x2C) - sh) * 0x400, sh);
    c[0] = *(u8 *)(s + 4 + 23);
    if (p == -1) c[1] = *(u8 *)(s + 4 + 31);
    else c[1] = (u8)p;
    if (q == -1) c[2] = *(u8 *)(s + 4 + 27);
    else c[2] = (u8)q;
    *(u16 *)(c + 4) = ((-(s16)d & 15) << 11) | ((u16)v & 0x3FF);
    c[6] = 0;
    c[7] = 0;
    c[8] = 0;
    c[9] = 0;
    c[10] = *(u8 *)(s + 4 + 35);
    lvl = pcm4_sr_level();
    pcm4_sr_set_lvl(0xF);
    while (pcm4_cd_cmd3(c) == 1) {
        pcm4_sr_set_lvl(lvl);
        pcm4_spin(100);
        pcm4_sr_set_lvl(0xF);
    }
    pcm4_sr_set_lvl(lvl);
}

/* the long form: the same first command, and a second one (flags 0x80 unless the byte at +0x58 is 1, 0x10 when
 * the width at +0x5C is outside 9..16; the stream's position words), sent the same way; then the sound slot byte
 * of the stream's id is latched */
ORIG(0x060C6200) void pcm_cd_send_full(u32 *ctx)
{
    u32 s, a, lvl;
    u8 c[12];
    u8 b[8];
    s32 t, sh, d, v, fl;
    s = *ctx;
    a = s + 0x34;
    t = pcm4_div(0xAC44, pcm4_f(a, 0x2C) + 1);
    d = *(s8 *)(PCM4_LOG2TAB + t);
    sh = pcm4_shr(0xAC44, d);
    v = pcm4_div((pcm4_f(a, 0x2C) - sh) * 0x400, sh);
    c[0] = *(u8 *)(s + 4 + 23);
    c[1] = *(u8 *)(s + 4 + 31);
    c[2] = *(u8 *)(s + 4 + 27);
    *(u16 *)(c + 4) = ((-(s16)d & 15) << 11) | ((u16)v & 0x3FF);
    c[6] = 0;
    c[7] = 0;
    c[8] = 0;
    c[9] = 0;
    c[10] = *(u8 *)(s + 4 + 35);
    fl = (pcm4_f(a, 0x24) == 1) ? 0 : 0x80;
    if (pcm4_f(a, 0x28) > 16 || pcm4_f(a, 0x28) <= 8)
        b[0] = 0x10 | fl;
    else
        b[0] = fl;
    *(u16 *)(b + 2) = pcm4_u(s + 4, 8) >> 4;
    *(u16 *)(b + 4) = *(s16 *)(s + 4 + 14);
    lvl = pcm4_sr_level();
    pcm4_sr_set_lvl(0xF);
    while (pcm4_cd_cmd2(b, c) == 1) {
        pcm4_sr_set_lvl(lvl);
        pcm4_spin(100);
        pcm4_sr_set_lvl(0xF);
    }
    pcm4_latch(pcm4_f(s + 4, 20));
    pcm4_sr_set_lvl(lvl);
}

/* the short command: the stream's id byte (+0x1B) sent until the block takes it */
#ifdef PLATFORM_PC
/* the original returns what its last call left in r0: the status register it just set (pcm_stop and pcm_finish
 * use the value; the Saturn side keeps the void definition, whose bytes are the original's) */
ORIG(0x060C644C) s32 pcm_cd_wait_ready(u32 *ctx)
#else
ORIG(0x060C644C) void pcm_cd_wait_ready(u32 *ctx)
#endif
{
    u32 s, lvl;
    s = *ctx;
    lvl = pcm4_sr_level();
    pcm4_sr_set_lvl(0xF);
    while (pcm4_cd_cmd1(*(u8 *)(s + 0x1B)) == 1) {
        pcm4_sr_set_lvl(lvl);
        pcm4_spin(100);
        pcm4_sr_set_lvl(0xF);
    }
    pcm4_sr_set_lvl(lvl);
#ifdef PLATFORM_PC
    return (s32)pcm4_sr_get();
#endif
}

/* the interrupt mask level (bits 4-7 of the status register) */
ORIG(0x060C64E8) u32 pcm_sr_level(void)
{
    return (0xF0 & pcm4_sr_get()) >> 4;
}

/* sets the interrupt mask level */
ORIG(0x060C6520) void pcm_sr_level_set(u32 lvl)
{
    u32 sr = pcm4_sr_get();
    sr = sr & (u32)(s32)(s16)0xFF0F;
    sr = (lvl << 4) | sr;
    pcm4_sr_set(sr);
}

/* the status register set from v */
ORIG(0x060C656C) void pcm_ring_sr_set(u32 v)
{
    SF3_SR_SET(v);
}

/* the status register */
ORIG(0x060C657C) u32 pcm_ring_sr_get(void)
{
    u32 sr;
    SF3_SR_GET(sr);
    return sr;
}

/* moves n bytes of the ring held at c (size d) at address a (aligned up to 4, b reduced to match and rounded down
 * to 4) in pieces of at most b bytes: a word rotate when the piece is a multiple of 4, else a byte rotate */
ORIG(0x060C6598) void pcm_ring_move(u32 a, u32 b, u32 c, u32 d, s32 n)
{
    s32 piece;
    if (a & 3) {
        a = (a + 3) & ~3;
        b -= 4;
    }
    b &= ~3;
    while (n > 0) {
        piece = b;
        if (piece > n) piece = n;
        if ((piece & 3) == 0)
            pcm4_rot32(a, c, d >> 2, piece >> 2);
        else
            pcm4_rot8(a, c, d, piece);
        n -= piece;
    }
}

/* how much of the stream's ring is free: o5 = the free bytes (the ring size minus what the reader has taken, the
 * count doubled when the width at +0x5C is over 8), o4 = the free bytes up to the ring end, o2/o3 = where it starts
 * in the two areas; all 0 when the ring is full */
ORIG(0x060C6650) void pcm_ring_free(u32 *ctx, s32 *o2, s32 *o3, s32 *o4, s32 *o5)
{
    u32 s = *ctx;
    s32 taken;
    taken = pcm4_f(s, 0x98) * 0x1000 + pcm4_f(s, 0xA8);
    if (pcm4_f(s, 0x5C) < 9)
        taken = -(pcm4_f(s, 0xA0) - taken);
    else
        taken = (pcm4_f(s, 0xA0) - taken) * -2;
    *o5 = pcm4_f(s, 0x90) + taken;
    if (*o5 == 0) {
        *o4 = 0;
        *o2 = 0;
        *o3 = 0;
    } else {
        if (pcm4_f(s, 0x90) < pcm4_f(s, 0x94) + *o5)
            *o4 = pcm4_f(s, 0x90) - pcm4_f(s, 0x94);
        else
            *o4 = *o5;
        *o2 = pcm4_f(s, 0xC) + pcm4_f(s, 0x94);
        *o3 = pcm4_f(s, 0x8C) + pcm4_f(s, 0x94);
    }
}

/* moves the ring's write position on by n: the counts at +0x9C and +0xA0 by n (n / 2 when the width at +0x5C is
 * over 8), the position at +0x94 by n, back by the ring size (+0x90) when it reached it */
ORIG(0x060C6764) void pcm_ring_advance(u32 *ctx, s32 n)
{
    u32 s = *ctx;
    s32 v = n;
    if (pcm4_f(s, 0x5C) > 8)
        v = n >> 1;
    pcm4_f(s, 0x9C) = pcm4_f(s, 0x9C) + v;
    pcm4_f(s, 0xA0) = pcm4_f(s, 0xA0) + v;
    pcm4_f(s, 0x94) = pcm4_f(s, 0x94) + n;
    if (pcm4_f(s, 0x90) <= pcm4_f(s, 0x94))
        pcm4_f(s, 0x94) = pcm4_f(s, 0x94) - pcm4_f(s, 0x90);
}

/* queues n bytes of the ring for the output (the free part: all of it in one block, or what fits up to the ring end
 * and the rest from its start in a second block). A block record (16 bytes, from +0x118 downward as the queue
 * counter +0x118 counts: +0 flag-less pair of source words, +8 the source position +0x80, +0xC the count) is
 * written for each and the ring moved on */
ORIG(0x060C6814) void pcm_ring_commit(u32 *ctx, s32 n)
{
    u32 s, a;
    s32 p1, p2, cnt, free_, rem, pos, v;
    s = *ctx;
    a = s + 0x34;
    pcm4_free(ctx, &p1, &p2, &cnt, &free_);
    if (cnt < n) {
        pcm4_f(a, 0xE4) = 1;
        pos = pcm4_f(a, 0x4C);
        pcm4_f(a, 0xF8) = (pcm4_f(a, 0x24) == 1) ? p1 : (pcm4_f(a, 0x1C) == 1 ? p2 : p1);
        pcm4_f(a, 0xFC) = (pcm4_f(a, 0x24) == 1) ? 0 : (pcm4_f(a, 0x1C) == 1 ? p1 : p2);
        pcm4_f(a, 0x100) = pos;
        pcm4_f(a, 0x104) = cnt;
        pcm4_adv(ctx, cnt);
        rem = n - cnt;
        pos = pcm4_f(a, 0x4C);
        v = (pcm4_f(a, 0x24) == 1) ? cnt : cnt * 2;
        pos = pos + v;
        pcm4_free(ctx, &p1, &p2, &cnt, &free_);
        pcm4_f(a, 0xE8) = (pcm4_f(a, 0x24) == 1) ? p1 : (pcm4_f(a, 0x1C) == 1 ? p2 : p1);
        pcm4_f(a, 0xEC) = (pcm4_f(a, 0x24) == 1) ? 0 : (pcm4_f(a, 0x1C) == 1 ? p1 : p2);
        pcm4_f(a, 0xF0) = pos;
        pcm4_f(a, 0xF4) = rem;
        pcm4_adv(ctx, rem);
    } else {
        pcm4_f(a, 0xE4) = 0;
        pos = pcm4_f(a, 0x4C);
        pcm4_f(a, 0xE8) = (pcm4_f(a, 0x24) == 1) ? p1 : (pcm4_f(a, 0x1C) == 1 ? p2 : p1);
        pcm4_f(a, 0xEC) = (pcm4_f(a, 0x24) == 1) ? 0 : (pcm4_f(a, 0x1C) == 1 ? p1 : p2);
        pcm4_f(a, 0xF0) = pos;
        pcm4_f(a, 0xF4) = n;
        pcm4_adv(ctx, n);
    }
}

/* splits n bytes of the ring (the block source at word 2, count word 3) into the two output areas (words 0 and 1)
 * a halfword at a time, wrapping at the ring end (+0x78) to its start (+4) when the block runs past it. Returns
 * the ring start */
ORIG(0x060C6A90) u16 *pcm_deint16(u32 *ctx, u32 *blk)
{
    u32 s = *ctx;
    u16 **pp = (u16 **)&pcm4_u(s, 4);
    u16 *end2 = (u16 *)pcm4_u(s, 0x78);
    s32 n = (s32)blk[3] >> 1;
    u16 *d1 = (u16 *)blk[0];
    u16 *d2 = (u16 *)blk[1];
    u16 *src = (u16 *)blk[2];
    u16 *end = src + n * 2;
    u16 *base = *pp;
    if (base < end) {
        for (; 0 < n; n--) {
            *d1 = *src;
            src++;
            d1++;
            if (end2 <= src)
                src = *pp;
            *d2 = *src;
            src++;
            d2++;
            if (end2 <= src)
                src = *pp;
        }
    } else {
        for (; src < end; src += 2) {
            *d1 = *src;
            d1++;
            *d2 = src[1];
            d2++;
        }
    }
    return base;
}

/* the same on bytes */
ORIG(0x060C6B38) u8 *pcm_deint8(u32 *ctx, u32 *blk)
{
    u32 s = *ctx;
    u8 **pp = (u8 **)&pcm4_u(s, 4);
    u8 *end2 = (u8 *)pcm4_u(s, 0x78);
    s32 n = blk[3];
    u8 *d1 = (u8 *)blk[0];
    u8 *d2 = (u8 *)blk[1];
    u8 *src = (u8 *)blk[2];
    u8 *end = src + n * 2;
    u8 *base = *pp;
    if (base < end) {
        for (; 0 < n; n--) {
            *d1 = *src;
            src++;
            d1++;
            if (end2 <= src)
                src = *pp;
            *d2 = *src;
            src++;
            d2++;
            if (end2 <= src)
                src = *pp;
        }
    } else {
        for (; src < end; src += 2) {
            *d1 = *src;
            d1++;
            *d2 = src[1];
            d2++;
        }
    }
    return base;
}

/* copies the block (source at word 2, destination word 0, count word 3) from the ring to one output a halfword at
 * a time, in two pieces when it runs past the ring end (+0x78): up to the end, then from the start (+4) */
ORIG(0x060C6BDC) void pcm_wrap_copy16(u32 *ctx, u32 *blk)
{
    u32 s = *ctx;
    u16 *dst, *src, *end, *lim;
    lim = (u16 *)pcm4_u(s, 0x78);
    dst = (u16 *)blk[0];
    src = (u16 *)blk[2];
    end = src + ((s32)blk[3] >> 1);
    if (lim < end) {
        end = src + (((s32)blk[3] >> 1) - (pcm4_f(s, 8) >> 1));
        while (src < lim)
            *dst++ = *src++;
        src = (u16 *)pcm4_u(s, 4);
    }
    while (src < end)
        *dst++ = *src++;
}

/* the same on bytes */
ORIG(0x060C6C90) void pcm_wrap_copy8(u32 *ctx, u32 *blk)
{
    u32 s = *ctx;
    u8 *dst, *src, *end, *lim;
    lim = (u8 *)pcm4_u(s, 0x78);
    dst = (u8 *)blk[0];
    src = (u8 *)blk[2];
    end = src + blk[3];
    if (lim < end) {
        end = src + (blk[3] - pcm4_f(s, 8));
        while (src < lim)
            *dst++ = *src++;
        src = (u8 *)pcm4_u(s, 4);
    }
    while (src < end)
        *dst++ = *src++;
}

/* runs the queued output blocks (16 bytes each from +0xE8 of the work area, the last index at +0xE4, down to 0):
 * with one channel (+0x58 = 1) a wrap copy (bytes up to 8 bits, else halfwords), with two the interleaved split.
 * Returns the last call result */
ORIG(0x060C6D24) void pcm_flush_blocks(u32 *ctx)
{
    u32 s = *ctx;
    u32 a = s + 0x34;
    s32 r = pcm4_f(s, 0x58);
    if (r == 1) {
        if (pcm4_f(s, 0x5C) < 9) {
            while (-1 < pcm4_f(a, 0xE4)) {
                r = pcm4_wrap8(ctx, (u32 *)(pcm4_f(a, 0xE4) * 0x10 + 0xE8 + a));
                pcm4_f(a, 0xE4) = pcm4_f(a, 0xE4) - 1;
            }
        } else {
            while (-1 < pcm4_f(a, 0xE4)) {
                r = pcm4_wrap16(ctx, (u32 *)(pcm4_f(a, 0xE4) * 0x10 + 0xE8 + a));
                pcm4_f(a, 0xE4) = pcm4_f(a, 0xE4) - 1;
            }
        }
    } else if (pcm4_f(s, 0x5C) < 9) {
        while (-1 < pcm4_f(a, 0xE4)) {
            r = pcm4_deint8(ctx, (u32 *)(pcm4_f(a, 0xE4) * 0x10 + 0xE8 + a));
            pcm4_f(a, 0xE4) = pcm4_f(a, 0xE4) - 1;
        }
    } else {
        while (-1 < pcm4_f(a, 0xE4)) {
            r = pcm4_deint16(ctx, (u32 *)(pcm4_f(a, 0xE4) * 0x10 + 0xE8 + a));
            pcm4_f(a, 0xE4) = pcm4_f(a, 0xE4) - 1;
        }
    }
}

/* one pump step: how many bytes can go on (the smaller of what is left of the file (+0x54 or +0x70 minus the read
 * position +0x74), the counts, the ring free room and the bytes up to the ring end), then the queueing, the
 * flush of the blocks and the advance of the read side. Returns the advance result */
ORIG(0x060C6F1C) void pcm_pump(u32 *ctx)
{
    u32 s = *ctx;
    u32 a = s + 0x34;
    s32 iv, want, room, n, free_;
    s32 b1[1], b2[2], b3[1];
    if (pcm4_f(s, 0x54) < pcm4_f(s, 0x70))
        want = pcm4_f(s, 0x54) - pcm4_f(s, 0x74);
    else
        want = pcm4_f(s, 0x70) - pcm4_f(s, 0x74);
    if (pcm4_f(s, 0x58) == 1)
        n = want;
    else
        n = want >> 1;
    if (8 < pcm4_f(s, 0x5C))
        n = n & ~1;
    if (pcm4_f(s, 0x5C) < 9)
        iv = pcm4_f(s, 0x64) - pcm4_f(s, 0x9C);
    else
        iv = (pcm4_f(s, 0x64) - pcm4_f(s, 0x9C)) * 2;
    if (iv <= n) {
        n = pcm4_f(s, 0x64) - pcm4_f(s, 0x9C);
        if (8 < pcm4_f(s, 0x5C))
            n = n * 2;
    }
    pcm4_free(ctx, b1, b2, b3, &free_);
    if (pcm4_f(s, 0x90) < free_)
        pcm4_f(a, 0x140) = pcm4_f(a, 0x140) + 1;
    room = n;
    if (free_ < n)
        room = free_;
    if (room != 0) {
        if (pcm4_f(a, 0x94) < room)
            room = pcm4_f(a, 0x94);
        pcm4_commit(ctx, room);
        pcm4_flush(ctx);
        n = room;
        if (pcm4_f(s, 0x58) != 1)
            n = room * 2;
        pcm4_advance(ctx, n);
    }
}

/* moves the ring on by n over the free part: the part up to the ring end first, then the rest from its start */
ORIG(0x060C70C4) void pcm_ring_advance_wrap(u32 *ctx, s32 n)
{
    s32 cnt, x[1], y[2], z[1];
    pcm4_free(ctx, x, y, &cnt, z);
    if (cnt < n) {
        pcm4_adv(ctx, cnt);
        z[0] = n - cnt;
        pcm4_adv(ctx, z[0]);
    } else {
        pcm4_adv(ctx, n);
    }
}

/* how many bytes the next pump may take: the smaller of the remaining bytes (by the length in units, halved for
 * two channels, minus the position), the room left in the working buffers (+0x30 minus +0x68, doubled over 8
 * bits), the ring free room and the bytes up to the ring end (+0x94); written to *out */
ORIG(0x060C7148) void pcm_pump_limit(u32 *ctx, u32 a, s32 *out)
{
    s32 p[2], x[1], y[1], z[1], cnt, lim, len, want, room, r;
    pcm4_pos(ctx, p);
    if (pcm4_f(a, 0x24) == 2 && pcm4_f(a, 0x16C) == 0)
        lim = pcm4_f(a, 0x188);
    else
        lim = pcm4_f(a, 0x3C);
    len = pcm4_f(a, 0x20);
    if (pcm4_f(a, 0x24) == 2)
        len = len >> 1;
    if (len < lim)
        want = len - p[0];
    else
        want = lim - p[0];
    if (pcm4_f(a, 0x28) < 9) {
        room = pcm4_f(a, 0x30) - pcm4_f(a, 0x68);
        if (room < want)
            want = room;
    } else {
        room = (pcm4_f(a, 0x30) - pcm4_f(a, 0x68)) * 2;
        if (room < want)
            want = room;
    }
    pcm4_free(ctx, x, y, z, &cnt);
    if (cnt < want)
        want = cnt;
    if (pcm4_f(a, 0x94) < want)
        want = pcm4_f(a, 0x94);
    *out = want;
}

/* the pump driver: when the read position fits the length in use (+0x90 <= it) and a part is waiting (+0x178),
 * asks how much may go (0x060C7148) and, if any, queues and flushes it (in the second plane only when its half
 * flag +0x16C is 0), then clears the waiting flag. Returns the last result */
ORIG(0x060C7278) void pcm_pump_run(u32 *ctx)
{
    u32 s = *ctx;
    u32 a = s + 0x34;
    s32 r, v, n;
    r = pcm4_f(s, 0x58);
    if (r == 2 && pcm4_f(a, 0x16C) == 0)
        v = pcm4_f(a, 0x188);
    else
        v = pcm4_f(s, 0x70);
    if (pcm4_f(s, 0x90) <= v && pcm4_f(a, 0x178) != 0 && (pcm4_limit(ctx, a, &n), 0 < n)) {
        if (pcm4_f(s, 0x58) == 2) {
            r = 2;
            if (pcm4_f(a, 0x16C) == 0) {
                pcm4_adv_wrap(ctx, n);
                pcm4_advance2(ctx, n);
                r = pcm4_advance(ctx, n);
            }
        } else {
            pcm4_adv_wrap(ctx, n);
            r = pcm4_advance(ctx, n);
        }
        pcm4_f(a, 0x178) = 0;
    }
}
