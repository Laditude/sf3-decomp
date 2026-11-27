/* 1ST (S3 V1.001): the sound library on the SH-2 side, 0x06017338-0x060192CB, all 46 functions (9 Nov 2026).
 * It talks to the 68000 sound driver (SOUND.ENV, MUSIC_AUDIT.md) through sound RAM (0x25A00000): the driver's
 * header gives the addresses of its areas (+0x400 the area table, +0x404 the command queue, +0x408 the area map,
 * +0x412/+0x414 a flag area), and a command is 16 bytes in the queue: its parameters from +2, then the command
 * word at +0 (high byte the command; the driver clears it when it takes the command). Every command takes the
 * library's busy flag (busy: 1 at once), finds a free queue slot (none: 1) and returns 0 once sent; nothing waits
 * for the driver except 0x060175F8 (its command twice, each waited for) and 0x06017984 (a result word).
 * 26 functions are called on S3: by 1ST's game code (the start-up, the request pump), the movie players X009/X049
 * and the PCM voice library X039; the other 20 are in no S3 file (the library linked whole).
 * The original is compiled without optimisation (a frame pointer, every value through the stack): the C keeps its
 * order of sound-RAM writes (the parameters, then the command word) and its reads of sound RAM (volatile).
 * Included at the end of 1st.c; the names are sl_ (1st.c calls these addresses through its snd_ macros). */

#define SL_BUSY      MEM32(0x060239BC)      /* the library busy: commands refused (1) */
#define SL_AREAS     MEM32(0x060239C0)      /* the driver's area table (+0x400) */
#define SL_QUEUE     MEM32(0x060239C4)      /* the command queue (+0x404): 7 slots of 16 bytes */
#define SL_MAP       MEM32(0x060239C8)      /* the area map (+0x408): 8-byte entries {kind << 28 | id << 24 | offset, size}, 0xFF.. ends */
#define SL_STATE     MEM32(0x060239CC)      /* the queue + 0x80: a word per slot (its state) */
#define SL_INFO90    MEM32(0x060239D0)      /* the queue + 0x90: two words */
#define SL_INFO94    MEM32(0x060239D4)      /* the queue + 0x94: six words */
#define SL_TAB_A0    MEM32(0x060239D8)      /* the queue + 0xA0: a word per entry */
#define SL_TAB_B0    MEM32(0x060239DC)      /* the queue + 0xB0: a word per entry */
#define SL_CUR       MEM32(0x060239E0)      /* the queue slot in use */
#define SL_SLOT      ((volatile u8 *)SL_CUR)
#define SL_RAM       0x25A00000

#define sl_sgl_cmd   CALLF(FN(0x06004EA0), s32, (s32, s32))     /* SGL: a system command (4 before the driver copy, 3 after) */
#define sl_sgl_synch CALLF(FN(0x0600E722), void, (void))        /* SGL: the frame's synch (the command done) */
#define sl_memset    CALLF(0x06020EB4, void *, (u32, s32, u32))
#define sl_memcpy    CALLF(0x06020F08, void, (u32, u32, u32))

struct sl_env { u32 drv; u16 drv_size; u32 map; u16 map_size; };   /* 1ST's sound start-up (0x0601252C) */

ORIG(0x060191F8) u8 sl_slot_find(void);
ORIG(0x06017338) void sl_wait_taken(void);
ORIG(0x06019190) u16 sl_pan_code(s8);
ORIG(0x06019098) void sl_area_find(u32 *, volatile u32 **, u16, u16);
ORIG(0x06019068) void sl_clear(u32, u32);
ORIG(0x060191C4) void sl_copy(u32, u32, u32);
ORIG(0x06018270) s32 sl_cmd85(const u8 *, const u8 *);
ORIG(0x060184E8) s32 sl_cmd8A(const u8 *);

/* until the driver has taken the command in the slot in use; when the driver's byte +0x4E1 has bit 7, 0x80 is
 * written to +0x4E0 instead */
ORIG(0x06017338) void sl_wait_taken(void)
{
    if (MEM8(0x25A004E1) & 0x80)
        MEM8(0x25A004E0) = 0x80;
    else
        while (MEM16(SL_CUR) != 0)
            ;
}

/* the driver started: the sound CPU stopped (SGL command 4), the chip set to 4-Mbit sound RAM, 0xB000 bytes of
 * sound RAM cleared, the driver program copied to its start; the area addresses taken from its header, the area
 * map copied into the area the area table's third word names (the size n * 2 + 4 - (n * 2) % 4, n halfwords);
 * the sound CPU started (command 3), 1,000 reads of work RAM-L as a delay; not busy */
ORIG(0x06017380) void sl_driver_start(const struct sl_env *env)
{
    s32 n, i;
    sl_sgl_cmd(4, 0);
    sl_sgl_synch();
    MEM16(0x25B00400) = 0x200;
    sl_clear(SL_RAM, 0xB000);
    sl_copy(SL_RAM, env->drv, env->drv_size);
    SL_AREAS = MEM32(0x25A00400) + SL_RAM;
    SL_QUEUE = MEM32(0x25A00404) + SL_RAM;
    MEM32(0x06029D84) = ((u32)MEM16(0x25A00412) << 16 | MEM16(0x25A00414)) + SL_RAM;
    SL_CUR = SL_QUEUE;
    SL_MAP = MEM32(0x25A00408) + SL_RAM;
    SL_STATE = SL_QUEUE + 0x80;
    SL_TAB_A0 = SL_QUEUE + 0xA0;
    SL_TAB_B0 = SL_QUEUE + 0xB0;
    SL_INFO90 = SL_QUEUE + 0x90;
    SL_INFO94 = SL_QUEUE + 0x94;
    n = env->map_size * 2;
    sl_copy(MEM32(SL_AREAS + 8) + SL_RAM, env->map, n + 4 - n % 4);
    sl_sgl_cmd(3, 0);
    sl_sgl_synch();
    for (i = 1000; --i != -1; )
        (void)MEM32(0x20200000);
    SL_BUSY = 0;
}

/* n bytes from src into the map's area (kind, id), the area's size word then marked (bit 31). An area not in the
 * map leaves the address and the entry unset (the copy goes wherever they point) */
ORIG(0x0601755C) void sl_area_load(u32 src, u32 n, u16 kind, u16 id)
{
    u32 to;
    volatile u32 *size;
    sl_area_find(&to, &size, kind, id);
    sl_copy(to, src, n);
    *size |= 0x80000000;
}

/* command 0x08 (a) sent twice, each waited for (the start-up: 0) */
ORIG(0x060175F8) s32 sl_cmd08(u8 a)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    MEM16(c) = 0x0800;
    sl_wait_taken();
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    MEM16(c) = 0x0800;
    sl_wait_taken();
    SL_BUSY = 0;
    return 0;
}

/* command 0x82 (a) (the start-up: 15) */
ORIG(0x060176C8) s32 sl_cmd82(u8 a)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    MEM16(c) = 0x8200;
    SL_BUSY = 0;
    return 0;
}

/* command 0x83 (a) (the start-up: 0) */
ORIG(0x06017754) s32 sl_cmd83(u8 a)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    MEM16(c) = 0x8300;
    SL_BUSY = 0;
    return 0;
}

/* command 0x87: a tone bank registered (bank, b) (1ST: banks 0 and 1 at the start-up, 2 when a group's TON is in) */
ORIG(0x060177E0) s32 sl_tone_bank(u8 bank, u8 b)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = bank;
    c[3] = b;
    MEM16(c) = 0x8700;
    SL_BUSY = 0;
    return 0;
}

/* command 0x88 (a, b << 5 | the pan code of p); not called on S3 */
ORIG(0x06017894) s32 sl_cmd88(u8 a, u8 b, s8 p)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    c[3] = sl_pan_code(p) | b << 5;
    MEM16(c) = 0x8800;
    SL_BUSY = 0;
    return 0;
}

/* command 0x89 (a): the result word +0x418 cleared, then read into *out until the driver sets it; not called on S3 */
ORIG(0x06017984) s32 sl_cmd89(u16 *out, u8 a)
{
    volatile u8 *c;
    u16 v;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    MEM16(0x25A00418) = 0;
    c = SL_SLOT;
    c[2] = a;
    MEM16(c) = 0x8900;
    do
        *out = v = MEM16(0x25A00418);
    while (v == 0);
    SL_BUSY = 0;
    return 0;
}

/* command 0x10 (0, 0, 0, 1, 0) (the sound reset, request 0xFF, with 0x06017AF8) */
ORIG(0x06017A48) s32 sl_cmd10_a(void)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = 0;
    c[3] = 0;
    c[4] = 0;
    c[5] = 1;
    c[6] = 0;
    MEM16(c) = 0x1000;
    SL_BUSY = 0;
    return 0;
}

/* command 0x10 (1, 0, 0, 0, 0) */
ORIG(0x06017AF8) s32 sl_cmd10_b(void)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = 1;
    c[3] = 0;
    c[4] = 0;
    c[5] = 0;
    c[6] = 0;
    MEM16(c) = 0x1000;
    SL_BUSY = 0;
    return 0;
}

/* command 0x01: a song started (slot, SEQ bank, song, priority) */
ORIG(0x06017BA8) s32 sl_seq_start(u8 slot, u8 bank, u8 song, u8 pri)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = slot;
    c[3] = bank;
    c[4] = song;
    c[5] = pri;
    MEM16(c) = 0x0100;
    SL_BUSY = 0;
    return 0;
}

/* command 0x02: a slot stopped */
ORIG(0x06017CA8) s32 sl_seq_stop(u8 slot)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = slot;
    MEM16(c) = 0x0200;
    SL_BUSY = 0;
    return 0;
}

/* command 0x03: a slot held (the music while a jingle plays) */
ORIG(0x06017D34) s32 sl_seq_hold(u8 slot)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = slot;
    MEM16(c) = 0x0300;
    SL_BUSY = 0;
    return 0;
}

/* command 0x04: a held slot let go */
ORIG(0x06017DC0) s32 sl_seq_release(u8 slot)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = slot;
    MEM16(c) = 0x0400;
    SL_BUSY = 0;
    return 0;
}

/* command 0x05: a slot's volume (slot, volume, fade) */
ORIG(0x06017E4C) s32 sl_seq_volume(u8 slot, u8 vol, u8 fade)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = slot;
    c[3] = vol;
    c[4] = fade;
    MEM16(c) = 0x0500;
    SL_BUSY = 0;
    return 0;
}

/* command 0x07 (slot, a 16-bit value high byte first at +4); not called on S3 */
ORIG(0x06017F28) s32 sl_cmd07(u8 slot, u16 v)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = slot;
    c[4] = (s16)v >> 8;
    c[5] = v;
    MEM16(c) = 0x0700;
    SL_BUSY = 0;
    return 0;
}

/* command 0x09 (b << 3 | c, a << 5 | d, e, f); not called on S3 */
ORIG(0x06018000) s32 sl_cmd09(u8 a, u8 b, u8 c3, u8 d, u8 e, u8 f)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = b << 3 | c3;
    c[3] = a << 5 | d;
    c[4] = e;
    c[5] = f;
    MEM16(c) = 0x0900;
    SL_BUSY = 0;
    return 0;
}

/* command 0x0E (a, b | c); not called on S3 */
ORIG(0x06018158) s32 sl_cmd0E(u8 a, u8 b, u8 c3)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    c[3] = b | c3;
    MEM16(c) = 0x0E00;
    SL_BUSY = 0;
    return 0;
}

/* command 0x85 with b's byte 10 cleared first (the movie players). (options2a, OPT_MENU_SOUND_MUTE; round 40 Mu1: Mute
 * "Doesn't include film sound") with Sound Channel on Mute (+0xFD 2) the master volume 15 first (refused: 1, which the
 * players' loop sends again) */
ORIG(0x06018230) u8 sl_cmd85_new(const u8 *a, u8 *b)
{
    b[10] = 0;
    if (CFG_ON(SOUND_MUTE) && CFG_STATE[0xFD] == 2 && sl_cmd82(15))
        return 1;
    return sl_cmd85(a, b);
}

/* command 0x85: twelve bytes (the last 0) from two parameter blocks (X039's voice clips, the movie players' sound) */
ORIG(0x06018270) s32 sl_cmd85(const u8 *a, const u8 *b)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a[0] | b[0];
    c[3] = b[1] << 5 | sl_pan_code(b[2]);
    c[4] = *(const u16 *)(a + 2) >> 8;
    c[5] = a[3];
    c[6] = *(const u16 *)(a + 4) >> 8;
    c[7] = a[5];
    c[8] = *(const u16 *)(b + 4) >> 8;
    c[9] = b[5];
    c[10] = b[6] << 3 | b[7];
    c[11] = b[8] << 3 | b[9];
    c[12] = b[10];
    c[13] = 0;
    MEM16(c) = 0x8500;
    SL_BUSY = 0;
    return 0;
}

/* command 0x86 (a) (X039, the movie players): a PCM stream stopped. (options2a, OPT_MENU_SOUND_MUTE) with Sound Channel on
 * Mute the master volume 0 again after it (a film's end; X039's voices are silent then anyway) */
ORIG(0x06018424) s32 sl_cmd86(u8 a)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    MEM16(c) = 0x8600;
    SL_BUSY = 0;
    if (CFG_ON(SOUND_MUTE) && CFG_STATE[0xFD] == 2)
        sl_cmd82(0);
    return 0;
}

/* command 0x8A with the block's byte 10 cleared first (the movie players) */
ORIG(0x060184B0) u8 sl_cmd8A_new(u8 *b)
{
    b[10] = 0;
    return sl_cmd8A(b);
}

/* command 0x8A: seven bytes from a parameter block (X039) */
ORIG(0x060184E8) s32 sl_cmd8A(const u8 *b)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = b[0];
    c[3] = b[1] << 5 | sl_pan_code(b[2]);
    c[4] = *(const u16 *)(b + 4) >> 8;
    c[5] = b[5];
    c[6] = b[6] << 3 | b[7];
    c[7] = b[8] << 3 | b[9];
    c[8] = b[10];
    MEM16(c) = 0x8A00;
    SL_BUSY = 0;
    return 0;
}

/* command 0x8B (*p); not called on S3 */
ORIG(0x0601862C) s32 sl_cmd8B(const u8 *p)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = *p;
    MEM16(c) = 0x8B00;
    SL_BUSY = 0;
    return 0;
}

/* command 0x8C (*p); not called on S3 */
ORIG(0x060186B4) s32 sl_cmd8C(const u8 *p)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = *p;
    MEM16(c) = 0x8C00;
    SL_BUSY = 0;
    return 0;
}

/* command 0x0A; not called on S3 */
ORIG(0x0601873C) s32 sl_cmd0A(void)
{
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    MEM16(SL_CUR) = 0x0A00;
    SL_BUSY = 0;
    return 0;
}

/* command 0x0B; not called on S3 */
ORIG(0x060187B0) s32 sl_cmd0B(void)
{
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    MEM16(SL_CUR) = 0x0B00;
    SL_BUSY = 0;
    return 0;
}

/* command 0x80 (a << 5, b << 5) (the start-up: 7, 7) */
ORIG(0x06018824) s32 sl_cmd80(u8 a, u8 b)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a << 5;
    c[3] = b << 5;
    MEM16(c) = 0x8000;
    SL_BUSY = 0;
    return 0;
}

/* command 0x81 (the pan codes of a and b) (the start-up: 0, 0) */
ORIG(0x060188F8) s32 sl_cmd81(s8 a, s8 b)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = sl_pan_code(a);
    c[3] = sl_pan_code(b);
    MEM16(c) = 0x8100;
    SL_BUSY = 0;
    return 0;
}

/* a slot's state word (queue + 0x80): its high byte kept as a word (out +0), its low byte (out +2) (1ST's jingle
 * watch: slot 1) */
ORIG(0x060189C0) void sl_slot_state(u8 *out, u8 slot)
{
    *(u16 *)out = MEM16(SL_STATE + slot * 2) & 0xFF00;
    out[2] = MEM16(SL_STATE + slot * 2);
}

/* the word i of the table at queue + 0xB0; not called on S3 */
ORIG(0x06018A28) void sl_read_b0(u16 *out, u8 i)
{
    *out = MEM16(SL_TAB_B0 + i * 2);
}

/* the word i of the table at queue + 0xA0 as two bytes, high first; not called on S3 */
ORIG(0x06018A64) void sl_read_a0(u8 *out, u8 i)
{
    out[0] = MEM16(SL_TAB_A0 + i * 2) >> 8;
    out[1] = MEM16(SL_TAB_A0 + i * 2);
}

/* the two words at queue + 0x90; not called on S3 */
ORIG(0x06018AC8) void sl_read_90(u16 *a, u16 *b)
{
    *a = MEM16(SL_INFO90);
    *b = MEM16(SL_INFO90 + 2);
}

/* the six words at queue + 0x94; not called on S3 */
ORIG(0x06018AF8) void sl_read_94(u16 *out)
{
    out[0] = MEM16(SL_INFO94);
    out[1] = MEM16(SL_INFO94 + 2);
    out[2] = MEM16(SL_INFO94 + 4);
    out[3] = MEM16(SL_INFO94 + 6);
    out[4] = MEM16(SL_INFO94 + 8);
    out[5] = MEM16(SL_INFO94 + 10);
}

/* command 0x12 (a, b); not called on S3 */
ORIG(0x06018B74) s32 sl_cmd12(u8 a, u8 b)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    c[3] = b;
    MEM16(c) = 0x1200;
    SL_BUSY = 0;
    return 0;
}

/* command 0x11 (a, b, c); not called on S3 */
ORIG(0x06018C28) s32 sl_cmd11(u8 a, u8 b, u8 c3)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    c[3] = b;
    c[4] = c3;
    MEM16(c) = 0x1100;
    SL_BUSY = 0;
    return 0;
}

/* command 0x13; not called on S3 */
ORIG(0x06018D04) s32 sl_cmd13(void)
{
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    MEM16(SL_CUR) = 0x1300;
    SL_BUSY = 0;
    return 0;
}

/* command 0x10 (a, b, c, d, e) into the slot in use as it is: no busy check, no free slot looked for, the busy flag
 * cleared after; not called on S3 */
ORIG(0x06018D78) s32 sl_cmd10(u8 a, u8 b, u8 c3, u8 d, u8 e)
{
    volatile u8 *c = SL_SLOT;
    c[2] = a;
    c[3] = b;
    c[4] = c3;
    c[5] = d;
    c[6] = e;
    MEM16(c) = 0x1000;
    SL_BUSY = 0;
    return 0;
}

/* command 0x14 (a, b); not called on S3 */
ORIG(0x06018EE0) s32 sl_cmd14(u8 a, u8 b)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = a;
    c[3] = b;
    MEM16(c) = 0x1400;
    SL_BUSY = 0;
    return 0;
}

/* command 0x15 (slot, v >> 8 at +4, v at +5): as 0x07's layout, but v is a byte here, so +4 is always 0; not called
 * on S3 */
ORIG(0x06018F94) s32 sl_cmd15(u8 slot, u8 v)
{
    volatile u8 *c;
    if (SL_BUSY)
        return 1;
    SL_BUSY = 1;
    if (!sl_slot_find()) {
        SL_BUSY = 0;
        return 1;
    }
    c = SL_SLOT;
    c[2] = slot;
    c[4] = v >> 8;
    c[5] = v;
    MEM16(c) = 0x1500;
    SL_BUSY = 0;
    return 0;
}

/* n bytes of sound RAM (or anything) cleared */
ORIG(0x06019068) void sl_clear(u32 to, u32 n)
{
    sl_memset(to, 0, n);
}

/* the area map's entry for (kind, id): the area's address (*to) and its size word (*size); an id not in the map
 * (the 0xFF end entry reached) leaves both */
ORIG(0x06019098) void sl_area_find(u32 *to, volatile u32 **size, u16 kind, u16 id)
{
    volatile u32 *map = (volatile u32 *)SL_MAP;
    u32 e = map[0];
    s32 i = 1;
    while ((e & 0xFF000000) != 0xFF000000) {
        if ((e & 0x70000000) >> 28 == kind && (e & 0x0F000000) >> 24 == id) {
            *to = (e & 0xFFFFF) + SL_RAM;
            *size = &map[(i - 1) * 2 + 1];
            return;
        }
        e = map[i * 2];
        i++;
    }
}

/* a pan -15..15 as the driver's code: 0..15 as they are, -1..-15 as 0x11..0x1F */
ORIG(0x06019190) u16 sl_pan_code(s8 p)
{
    if (p < 0)
        return ~p + 0x11;
    return p;
}

/* n bytes copied */
ORIG(0x060191C4) void sl_copy(u32 to, u32 from, u32 n)
{
    sl_memcpy(to, from, n);
}

/* a free queue slot (its command byte 0) made the slot in use: 1, or 0 when none is left. From the slot in use
 * when it is busy (the ones after it only), from the first slot when it is free */
ORIG(0x060191F8) u8 sl_slot_find(void)
{
    if (MEM8(SL_CUR) != 0) {
        if (SL_CUR >= SL_QUEUE + 0x70)
            return 0;
        SL_CUR += 16;
    } else
        SL_CUR = SL_QUEUE;
    for (; SL_CUR < SL_QUEUE + 0x70; SL_CUR += 16)
        if (MEM8(SL_CUR) == 0)
            return 1;
    return 0;
}
