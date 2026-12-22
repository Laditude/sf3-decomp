/* The Synchronology's switch emblem (switch OPT_SYNC_EMBLEM; decomp/include/sync_emblem.h): an overlay of its own, linked at
 * 0x06078000 (the field's overlay slot) by tools/decomp/emblem_build.py, on the disc as _EMBLEM.BIN with its pictures and its
 * tune. X002's main loop reads and calls it right after a switch into another bank in the Synchronology's mode, with the screen
 * black and the leaving scene's tasks off; both module sets are read again after it.
 *
 * What it changes is put back as it leaves, as the battle preparation screen does (bprep.c): SGL's copy of the VDP2 registers
 * (0x060FFCC0, 0x120 bytes, which the V-blank writes to VDP2) and palette 5's CRAM. VDP2 bank B1 (NBG0's bitmap here) is the
 * battle backdrop's, which X014 writes whole at every battle's start (and a field map's rotation-screen ground, RBG0, which
 * its map's start writes): nothing in it outlives a scene. The sound: the leaving scene's music is faded and stopped and 1ST's
 * state left saying that no music group is in (sync_emblem.h), so the next scene's song reads its own banks again; the tune
 * rings on from tone bank 2 until then. */
#include "sf3.h"
#include "sync_emblem.h"
#include "widescreen.h"    /* the PC's widescreen (W2): the emblem at 4:3 with black side bars (WIDE_BARS) */
#include "sync_chapters.h"     /* (16 Dec 2026) the Synchronology's chapter screens: the modes below emb_main's emblem */
#include "sync_cuts.h"         /*  and the switches that end the chapters (SYNC_CHAPTER_END_n) */

/* ---- the engine ------------------------------------------------------------------------------------------------ */
/* 1ST (each pinned at its address in the relinked builds, or reached through a jump there: emblem_build.py checks the
 * image's 1ST map) */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file, read now (id, to,
                                                                      byte offset (a sector's), bytes) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound request queued */
#define s1st_fade_wait      CALLF(FN1ST(0x06014090), void, (void))        /* until the fade is over */
#define s1st_fade_black     CALLF(FN1ST(0x0601423C), void, (s32, s32))    /* (layers, frames) */
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (s32, s32))
#define s1st_sequence       CALLF(FN1ST(0x060141A4), void, (u32, u32))    /* a fade script started (layers, its rows) */
#define FADE_LEN            MEM16(0x06021940)       /* 1ST's fade: frames in the running step (0: none) */
#define FADE_SEQ            MEM32(0x06021944)       /*  and its script (0: none) */

/* (the owner's P17, 14 Dec 2026: "We need a fade into the transition emblem, it's a bit sudden at the moment."; then "Can we time
 * the emblem to fade in at the same rate as the gong buildup? ... We're not straining to save time on the transitions"; on the
 * review page's round 2, "A2 for emblems, that's perfect.") The fade-in as a script of 1ST's fade job, {V-blanks, r, g, b} rows,
 * each a straight step of NBG0's colour offset from the last row's value (black, -255, at the start): one script per picture,
 * EMBLEM_IN (114) V-blanks in all, so the emblem is fully lit on the dong's hit (1.9 s into the tune, which starts with the
 * fade-in). Julian's orbs: from black evenly to the hit (the page's A, after a 6 V-blank soft start). The Republic coin and the
 * Imperial shield are plain discs whose bright parts show at once on an even fade (the owner: "Republic and Imperial appear in
 * full too early ... They need to have a slower bloom"): their scripts make the share of the picture that is visible (a dot's
 * level above 12) grow as the orbs' does along theirs, then rise evenly to 0 over the last fifth (the page's A2; made by
 * Work/runs/emblem_fade/scripts/schedules2.py from the approved 320 x 224 pictures, fitted to within 3 offset steps) */
#define FADE_ROWS_END       -1, 1, 0, 0
static const s16 fade_in_republic[] = {
    6, -171, -171, -171,   16, -123, -123, -123,   14, -92, -92, -92,   23, -63, -63, -63,   38, -27, -27, -27,   17, 0, 0, 0,
    FADE_ROWS_END
};
static const s16 fade_in_imperial[] = {
    7, -186, -186, -186,   8, -163, -163, -163,   21, -121, -121, -121,   19, -92, -92, -92,   20, -61, -61, -61,
    20, -35, -35, -35,   19, 0, 0, 0,   FADE_ROWS_END
};
static const s16 fade_in_orbs[] = {
    6, -142, -142, -142,   9, -106, -106, -106,   17, -73, -73, -73,   34, -36, -36, -36,   48, 0, 0, 0,   FADE_ROWS_END
};
_Static_assert(6 + 16 + 14 + 23 + 38 + 17 == EMBLEM_IN, "the Republic coin's fade-in ends on the hit");
_Static_assert(7 + 8 + 21 + 19 + 20 + 20 + 19 == EMBLEM_IN, "the Imperial shield's fade-in ends on the hit");
_Static_assert(6 + 9 + 17 + 34 + 48 == EMBLEM_IN, "the orbs' fade-in ends on the hit");
/* by the picture's number in the file (emblem_build.py PICTURES: republic, imperial, orbs) */
static const s16 *const fade_in_rows[EMBLEM_BANKS] = { fade_in_republic, fade_in_imperial, fade_in_orbs };
#define FRAMES              MEM32(0x060214CC)       /* 1ST's V-blank count */
#define PAD_HOLD            MEM16(0x060214AC)       /* the buttons held (the chapter banner's skip test) */
#define LOAD_SLOTS          ((const u32 *)0x060237E4)                     /* 1ST's 8 load slots: {file id, sectors left,
                                                                      GFS handle (+4 its access state, 0 idle)} */
/* 1ST's sound requests (1st.c s1st_sound_pump) */
#define SND_LOCK            MEM32(0x060238C4)       /* the request queues locked: the pump skips them */
#define SND_MR              MEM32(0x06023870)       /* the music queue: read */
#define SND_MW              MEM32(0x06023874)       /*  and write */
#define SND_CUR0            MEM32(0x06023850)       /* slot 0's current music id (-1: none) */
#define SND_GROUP           MEM32(0x0602831C)       /* the group whose SEQ is in SEQ bank 3 */
#define SND_TONE            MEM32(0x06028314)       /* the TON in tone bank 2 */
#define SND_FADE_OUT        0xF0                    /* the music faded out (slot 0), current id -1 */
#define SND_STOP            0x00                    /* slots 0 and 1 stopped, their ids -1 */
/* the sound library's command queue (1st_sound.c): busy flag, the queue (7 slots of 16 bytes), the slot in use */
#define SL_BUSY             MEM32(0x060239BC)
#define SL_QUEUE            MEM32(0x060239C4)
#define SL_CUR              MEM32(0x060239E0)
#define SL_SLOTS_END        0x70
#define CMD_SONG            0x0100                  /* (slot, SEQ bank, song, priority) */
#define CMD_VOLUME          0x0500                  /* (slot, volume, fade) */
#define CMD_TONE_BANK       0x8700                  /* (bank, 0) */
#define CMD_TRIES           30

/* SGL's copy of the VDP2 registers (the V-blank copies it to 0x25F80000), by register offset; what the overlay puts back:
 * all but the colour offsets (CLOFEN 0x110 on), which stay as its fade-out left them (black), as 1ST's fade state is: a
 * scene left by a fade to white would otherwise come back white under the next scene's loads and fade in from black */
#define VREGS               0x060FFCC0
#define VREGS_BYTES         0x110
#define VREG(o)             MEM16(VREGS + (o))
#define R_RAMCTL            0x0E
#define R_CYCB1L            0x1C
#define R_CYCB1U            0x1E
#define R_BGON              0x20
#define R_MZCTL             0x22
#define R_CHCTLA            0x28
#define R_BMPNA             0x2C
#define R_MPOFN             0x3C
#define R_SCXIN0            0x70
#define R_SCXDN0            0x72
#define R_SCYIN0            0x74
#define R_SCYDN0            0x76
#define R_ZMXIN0            0x78
#define R_ZMXDN0            0x7A
#define R_ZMYIN0            0x7C
#define R_ZMYDN0            0x7E
#define R_SCRCTL            0x9A
#define R_WCTLA             0xD0
#define R_CRAOFA            0xE4
#define R_LNCLEN            0xE8
#define R_SFPRMD            0xEA
#define R_CCCTL             0xEC
#define R_PRISA             0xF0                    /* the sprite priorities (PRISA-PRISD: 0xF0-0xF6) */
#define R_PRINA             0xF8

#ifdef PLATFORM_PC
/* the PC: a song let go rings on until the next song's read, which waits this many frames from then (1st.c SONG_RING,
 * sf3_pc_song_out: the program's own variable) */
#define PC_SONG_RING        23
extern u32 sf3_pc_song_out;
/* the picture up (its number + 1, 0 none): the window draws the install's 1280 x 896 one over it (sync_emblem.h) */
extern u32 sf3_pc_emblem_show;
/* (14 Dec 2026, the owner's EM13 B: the dong follows the Effects volume) set right before the tune's song start is queued, 0
 * again when it could not be: the program's sound counts song player 0 as effects from the next song start on it the driver
 * takes to the one after (SF3PC runtime/audio/sound.cpp emblem_watch) */
extern u32 sf3_pc_emblem_tune;
#endif

static u16 saved_regs[VREGS_BYTES / 2];
static u16 saved_cram[EMBLEM_PIC_COLOURS];

/* the picture shown: its colours to palette 5, its rows to bank B1 (512 bytes apart), NBG0 that bitmap as bprep.c's show()
 * makes it (CHCTLA's NBG0 bits 0x12, the bitmap at 0x60000, palette 5; no scroll, zoom 1, no line scroll, window, line colour,
 * special priority or colour calculation; B1 read by NBG0 in timings 0 and 1 and not by RBG0), NBG0 the only layer on, and
 * the sprites' priorities 0: whatever VDP1 last drew for the leaving scene stays hidden */
static void show(void)
{
    const u16 *pal = (const u16 *)EMBLEM_BUF;
    const u32 *src = (const u32 *)(EMBLEM_BUF + 2 * EMBLEM_PIC_COLOURS);
    u32 *row;
    s32 i, y;
    for (i = 0; i < EMBLEM_PIC_COLOURS; i++) MEM16(EMBLEM_CRAM + 2 * i) = pal[i];
    for (y = 0; y < EMBLEM_PIC_H; y++) {
        row = (u32 *)(EMBLEM_VRAM + y * EMBLEM_VRAM_ROW);
        for (i = 0; i < EMBLEM_PIC_W / 4; i++) row[i] = *src++;
    }
    VREG(R_RAMCTL) &= ~0x00C0;
    VREG(R_CYCB1L) = 0x44FF;
    VREG(R_CYCB1U) = 0xFFFF;
    VREG(R_CHCTLA) = (VREG(R_CHCTLA) & 0xFF80) | 0x12;
    VREG(R_BMPNA) = (VREG(R_BMPNA) & 0xFF00) | EMBLEM_PALETTE;
    VREG(R_MPOFN) = (VREG(R_MPOFN) & 0xFFF8) | (u16)((EMBLEM_VRAM - 0x25E00000) >> 17);
    VREG(R_CRAOFA) &= ~0x0007;
    VREG(R_MZCTL) &= ~0x0001;
    VREG(R_SCXIN0) = 0;
    VREG(R_SCXDN0) = 0;
    VREG(R_SCYIN0) = 0;
    VREG(R_SCYDN0) = 0;
    VREG(R_ZMXIN0) = 1;
    VREG(R_ZMXDN0) = 0;
    VREG(R_ZMYIN0) = 1;
    VREG(R_ZMYDN0) = 0;
    VREG(R_SCRCTL) &= ~0x003F;
    VREG(R_WCTLA) &= ~0x00FF;
    VREG(R_LNCLEN) &= ~0x0001;
    VREG(R_SFPRMD) &= ~0x0003;
    VREG(R_CCCTL) &= ~0x0001;
    for (i = 0; i < 4; i++) VREG(R_PRISA + 2 * i) = 0;
    VREG(R_PRINA) = (VREG(R_PRINA) & 0xFF00) | 2;
    VREG(R_BGON) = 0x0101;
}

/* until GFS is done with the file's last read (bprep.c file_idle: 1ST counts a read done once the bytes are in, before GFS's
 * handle is idle, and a read of the same file queued then stays at its first state for good) */
static void file_idle(s32 id)
{
    const u32 *s = LOAD_SLOTS;
    s32 i;
    for (i = 0; i < 8; i++, s += 3)
        if (s[0] == (u32)id) {
            while (s[2] && MEMS32(s[2] + 4))
                if (MEM8(0x06021971) != 0xFF) s1st_frame_wait(1);
            break;
        }
}

/* a driver command written as 1ST's sound library writes one (1st_sound.c: the busy flag taken, a free queue slot made the slot
 * in use, the parameters from +2, then the command word at +0); 1 when the library is busy or the queue is full */
static s32 command(u32 word, u32 a, u32 b, u32 c, u32 d)
{
    volatile u8 *p;
    if (SL_BUSY) return 1;
    SL_BUSY = 1;
    if (MEM8(SL_CUR) != 0) {
        if (SL_CUR >= SL_QUEUE + SL_SLOTS_END) {
            SL_BUSY = 0;
            return 1;
        }
        SL_CUR += 16;
    } else
        SL_CUR = SL_QUEUE;
    for (; SL_CUR < SL_QUEUE + SL_SLOTS_END; SL_CUR += 16)
        if (MEM8(SL_CUR) == 0) break;
    if (SL_CUR >= SL_QUEUE + SL_SLOTS_END) {
        SL_BUSY = 0;
        return 1;
    }
    p = (volatile u8 *)SL_CUR;
    p[2] = a;
    p[3] = b;
    p[4] = c;
    p[5] = d;
    MEM16(p) = word;
    SL_BUSY = 0;
    return 0;
}

/* -> 1: not queued (the library busy or its queue full for CMD_TRIES frames) */
static s32 send(u32 word, u32 a, u32 b, u32 c, u32 d)
{
    s32 k;
    for (k = 0; k < CMD_TRIES; k++) {
        if (!command(word, a, b, c, d)) return 0;
        s1st_frame_wait(1);
    }
    return 1;
}

/* the tune read into sound RAM and started: the leaving music stopped first (the fade queued by emb_main has had the picture's
 * read), tone bank 2 registered, song 0 of SEQ bank 3 on slot 0, its volume; then 1ST's state: nothing of a music group in, no
 * current id. The waits are bounded (a request the pump does not take only shortens the music's release) */
static void tune(const EmblemTable *t)
{
    s32 k;
    s1st_sound(SND_STOP);
    for (k = 0; k < 30 && SND_MR != SND_MW; k++) s1st_frame_wait(1);  /* (the pump has taken the fade and the stop) */
    s1st_frame_wait(4);                                         /* (the driver has taken them) */
    file_idle(EMBLEM_FILE);
    s1st_load_at(EMBLEM_FILE, EMBLEM_TON_AT, t->ton_offset, t->ton_bytes);
    file_idle(EMBLEM_FILE);
    s1st_load_at(EMBLEM_FILE, EMBLEM_SEQ_AT, t->seq_offset, t->seq_bytes);
    SND_LOCK = 1;
    send(CMD_TONE_BANK, 2, 0, 0, 0);
#ifdef PLATFORM_PC
    sf3_pc_emblem_tune = 1;
    if (send(CMD_SONG, 0, 3, 0, 3)) sf3_pc_emblem_tune = 0;
#else
    if (!send(CMD_SONG, 0, 3, 0, 3)) {                          /* (EM14 A: 1ST's pump fades it if the next music comes first) */
        EMBLEM_RING = FRAMES + t->tune_frames;
        EMBLEM_FADE_AT = 0;
    }
#endif
    send(CMD_VOLUME, 0, EMBLEM_VOLUME, 0, 0);
    SND_TONE = (u32)-1;
    SND_GROUP = (u32)-1;
    SND_CUR0 = (u32)-1;
    SND_LOCK = 0;
}

/* (BANK_SYNC, 22 Dec 2026, wfp5: the W1 fix, sync_fast.h) X002's export 1 mode 0: the scene's files read ahead (scene file, text
 * bank, sheet; the loader emptied first); PREFETCHED its mark of the scene read ahead (x002.c), which the layer set at W1 so that
 * X002's own read-ahead returned at once (wfp6: banks.c bank_transition, no X002 byte). The read-ahead below: in the overlay as the
 * Synchronology's builds compile it (banks_build.py emblem_build: the build's flags, BANK_SYNC among them, without
 * OPT_SCENARIO_BANKS; the overlay is on the disc only with the Synchronology); no code (main's object) in any other compile
 * and on the PC (X002 reads ahead as before there). Plain #ifndef PLATFORM_PC and #if BANK_SYNC around the code: the PC's
 * switch rewrite (pc_check) turns an #if on a macro defined in two arms into a runtime test, and the code is then compiled
 * there (wfp6_Apcc: PREFETCHED undeclared) */
#define x002_files_ahead()  CALLF(0x0602A00C, s32, (s32))(0)
#define PREFETCHED          MEMS32(0x0603665C)

/* AHEAD (the W1 fix): X002 left the next scene's read-ahead to the overlay; it is made once the overlay's own reads are done and
 * GFS is idle on its file, so it streams into the CD block's buffer while the picture fades in and shows. The layer's mark is
 * taken off first (-1: no scene), so X002's export reads ahead now */
static void emblem(const EmblemTable *t, u32 bank, u32 ahead)
{
    u32 k, t0, i, snd, skip = 0;
    if (bank >= EMBLEM_BANKS || (k = t->bank_pic[bank]) >= t->n || k >= EMBLEM_BANKS) return;
    snd = t->ton_bytes && t->seq_bytes && t->ton_bytes <= EMBLEM_TON_MAX && t->seq_bytes <= EMBLEM_SEQ_MAX;
    s1st_load_wait();
    if (snd) s1st_sound(SND_FADE_OUT);                          /* (as the picture is read) */
    for (i = 0; i < VREGS_BYTES / 2; i++) saved_regs[i] = VREG(2 * i);
    for (i = 0; i < EMBLEM_PIC_COLOURS; i++) saved_cram[i] = MEM16(EMBLEM_CRAM + 2 * i);
    file_idle(EMBLEM_FILE);                                     /* (X002 has just read the overlay from it) */
    s1st_load_at(EMBLEM_FILE, EMBLEM_BUF, t->pic[k].offset, t->pic[k].bytes);
    show();
#ifdef PLATFORM_PC
    sf3_pc_emblem_show = k + 1;
    WIDE_BARS(1);                                               /* (W2: NBG0's picture is 320 wide) */
#endif
    if (snd) tune(t);
#ifndef PLATFORM_PC
#if BANK_SYNC
    if (ahead) {
        file_idle(EMBLEM_FILE);
        PREFETCHED = -1;
        x002_files_ahead();
    }
#endif
#endif
    t0 = FRAMES;
    s1st_sequence(EMBLEM_FADE_MODE, (u32)fade_in_rows[k]);      /* (the PC's big emblem follows NBG0's colour offset) */
    while ((FADE_SEQ || FADE_LEN) && FRAMES - t0 < EMBLEM_LIT)  /* (EM4 A: no button until the fade-in is over) */
        s1st_frame_wait(1);
    while (FRAMES - t0 < EMBLEM_LIT && !(skip = PAD_HOLD)) s1st_frame_wait(1);
    s1st_fade_black(EMBLEM_FADE_MODE, EMBLEM_OUT);
    s1st_fade_wait();
    s1st_frame_wait(1);
#ifdef PLATFORM_PC
    sf3_pc_emblem_show = 0;
    WIDE_BARS(0);
#endif
    for (i = 0; i < EMBLEM_PIC_COLOURS; i++) MEM16(EMBLEM_CRAM + 2 * i) = saved_cram[i];
    for (i = 0; i < VREGS_BYTES / 2; i++) VREG(2 * i) = saved_regs[i];
#ifdef PLATFORM_PC
    if (snd) {
        while (!skip && FRAMES - t0 + PC_SONG_RING < t->tune_frames) s1st_frame_wait(1);
        sf3_pc_song_out = FRAMES + 1;
    }
#else
    (void)skip;
#endif
}

/* ---- (16 Dec 2026, sycl) the Synchronology's chapter screens (sync_chapters.h) ------------------------------------------ */
#define GSP                 ((u8 *)MEM32(0x0602A054))                       /* the game state (+0x102: the controlled force) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))                  /* X002 export 11: a unit's record */
#define x002_flag_set       CALLF(0x0602A09C, void, (u32))                  /* export 13 */
#define x002_flag_clear     CALLF(0x0602A0A8, void, (u32))                  /* export 14 */
#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))            /* export 20: the controlled force's members */
#define x002_restore        CALLF(0x0602A30C, s32, (s32))                   /* export 65: members restored (-1 all) */
#define x003_init           CALLF(0x06036800, void, (s32))                  /* X003 slot 0 (resident) */
#define x003_window         CALLF(0x06036800 + 12 * 14, void, (s32, s32, s32, s32))   /* slot 14: a message in windows */
#define x003_close          CALLF(0x06036800 + 12 * 39, void, (void))       /* slot 39: the windows closed */
#define x011_answer         CALLF(0x06068090, s32, (void))                  /* X011's / X021's export 12: the answer (0 yes) */
#define x032_save           CALLF(0x06088000 + 12 * 9, void, (void))        /* X032 (file 0x1DE) slot 9: the save menu */
#define s1st_sound_pump     CALLF(FN1ST(0x0601293C), void, (void))
#define s1st_jingle_wait    CALLF(FN1ST(0x0601276C), void, (void))          /* until the jingle is over */
#define s1st_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))         /* the frame callbacks cleared */
#define s1st_text_reset     CALLF(FN1ST(0x06009D0C), void, (s32, s32))      /* (5, 0): flag 0x060FFDB8 + 5 cleared */
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), void, (s32, u32))      /* a file queued (id, address) */
#define SGL_BGON            MEM16(VREGS + R_BGON)

static void sound(s32 id)
{
    s1st_sound(id);
    s1st_sound_pump();
}

/* the chapter block read (sync_chapters.h): 1, or 0 when the file has none */
static s32 chap_block(const EmblemTable *t)
{
    if (t->version < 2 || !t->chap_bytes || t->chap_bytes > EMB_CHAP_MAX) return 0;
    file_idle(EMBLEM_FILE);
    s1st_load_at(EMBLEM_FILE, EMB_CHAP_AT, t->chap_offset, t->chap_bytes);
    return 1;
}

/* chapter n's summaries (the block read): X003 set up as flag 0x119's save offer sets it up, faded in, each message in its
 * windows as the games' chapter ends show them (centred at (0xA0, 100), kind 0x101: typed, waited for), 10 V-blanks, faded
 * out; nothing when the chapter has none */
static void summaries(u32 n)
{
    const u8 *b = (const u8 *)EMB_CHAP_AT;
    u32 i = EMB_CHAP_FIRST(b, n - 1), z = EMB_CHAP_FIRST(b, n);
    if (i >= z) return;
    s1st_text_reset(5, 0);
    x003_init(0);
    s1st_frame_wait(1);
    s1st_fade_in(EMBLEM_FADE_MODE, EMB_CARD_FADE);
    s1st_fade_wait();
    for (; i < z; i++) x003_window(EMB_CHAP_AT + EMB_CHAP_OFFS(b)[i], 0xA0, 100, 0x101);
    s1st_frame_wait(10);
    s1st_fade_black(EMBLEM_FADE_MODE, EMB_CARD_FADE);
    s1st_fade_wait();
}

/* the "End" mark (the block's, after the messages' offsets) into the picture read: its non-zero indices */
static void end_mark(void)
{
    const u8 *b = (const u8 *)EMB_CHAP_AT, *m = (const u8 *)(EMB_CHAP_OFFS(b) + EMB_CHAP_FIRST(b, EMB_CHAPTERS));
    u8 *row = (u8 *)(EMBLEM_BUF + 2 * EMBLEM_PIC_COLOURS);
    u32 x0 = EMB_CHAP_END_X(b), y0 = EMB_CHAP_END_Y(b), w = EMB_CHAP_END_W(b), h = EMB_CHAP_END_H(b), x, y;
    if (x0 + w > EMBLEM_PIC_W || y0 + h > EMBLEM_PIC_H) return;
    for (y = 0, row += y0 * EMBLEM_PIC_W + x0; y < h; y++, row += EMBLEM_PIC_W)
        for (x = 0; x < w; x++, m++)
            if (*m) row[x] = *m;
}

/* chapter n's card (with the "End" mark when end is set: the block read) read, shown as the emblems are, faded in over
 * EMB_CARD_FADE V-blanks (sc_title_card's), left up: 1, or 0 when the file has no such card */
static s32 card_up(const EmblemTable *t, u32 n, u32 end)
{
    u32 i;
    if (t->version < 2 || !t->card[n - 1].bytes || t->card[n - 1].bytes > EMBLEM_PIC_BYTES) return 0;
    s1st_load_wait();
    for (i = 0; i < VREGS_BYTES / 2; i++) saved_regs[i] = VREG(2 * i);
    for (i = 0; i < EMBLEM_PIC_COLOURS; i++) saved_cram[i] = MEM16(EMBLEM_CRAM + 2 * i);
    file_idle(EMBLEM_FILE);
    s1st_load_at(EMBLEM_FILE, EMBLEM_BUF, t->card[n - 1].offset, t->card[n - 1].bytes);
    if (end) end_mark();
    show();
#ifdef PLATFORM_PC
    WIDE_BARS(1);                                               /* (17 Dec 2026, PC Native: the card is NBG0's 320-wide picture, as the emblem) */
#endif
    s1st_fade_in(EMBLEM_FADE_MODE, EMB_CARD_FADE);
    s1st_fade_wait();
    return 1;
}

/* the card faded out over EMB_CARD_FADE V-blanks and the screen put back as the emblem puts it back */
static void card_off(void)
{
    u32 i;
    s1st_fade_black(EMBLEM_FADE_MODE, EMB_CARD_FADE);
    s1st_fade_wait();
    s1st_frame_wait(1);
#ifdef PLATFORM_PC
    WIDE_BARS(0);
#endif
    for (i = 0; i < EMBLEM_PIC_COLOURS; i++) MEM16(EMBLEM_CRAM + 2 * i) = saved_cram[i];
    for (i = 0; i < VREGS_BYTES / 2; i++) VREG(2 * i) = saved_regs[i];
}

/* chapter n's end (sync_chapters.h), the screen black, the scroll layers off throughout (the windows on black): the
 * summaries; the card with "End", the music stopped and jingle 0x102 to its end (sc_title_card with end set); both forces
 * healed as flag 0x119 heals the controlled one; flag 0x119's save offer, from the bank entered; chapter n + 1's card
 * waiting from before the offer (pend: its bit), so a game saved here shows it as it loads */
static void chapter_end(const EmblemTable *t, u32 n, u32 next, volatile u8 *pend)
{
    s16 ids[62];
    u8 *r, f = GSP[0x102];
    s32 k, i, c;
    u16 bgon = SGL_BGON;
    *pend |= (u8)next;                          /* (next: chapter n + 1's bit, 0 after the last) */
    x002_flag_set(0x113);
    x002_flag_set(0x10F);
    SGL_BGON = 0;
    k = chap_block(t);
    if (k) summaries(n);
    if (card_up(t, n, k)) {
        sound(0);
        s1st_frame_wait(3);
        sound(0x102);
        s1st_jingle_wait();
        card_off();
    }
    for (c = 1; c <= 2; c++) {                  /* Synbios's force, then Medion's */
        GSP[0x102] = c;
        k = x002_members(0, ids);
        for (i = 0; i < k; i++) {
            r = x002_record(ids[i]);
            *(s16 *)(r + 0x82) = 1;
            r[0xA3] = 0;
        }
        x002_restore(-1);
    }
    GSP[0x102] = f;
    /* flags 0x10F and 0x113 cleared before the offer, as the games' own chapter ends have them by then (the card's end clears
     * them): a save holds the flags, and a game loaded from one made with them set drew no map and no objects (the Beetle
     * load of 16 Dec). The screen stays black: the scroll layers are off (SGL_BGON 0) and no scene task runs yet here */
    x002_flag_clear(0x10F);
    x002_flag_clear(0x113);
    sound(12);                                  /* the save offer, as flag 0x119's (x002_main) */
    s1st_fade_wait();
    s1st_callbacks_reset();
    s1st_text_reset(5, 0);
    x003_init(0);
    s1st_frame_wait(1);
    s1st_fade_in(EMBLEM_FADE_MODE, 1);
    s1st_queue_load(0x1DE, 0x06088000);
    x003_window(0x19D, 0xA0, 0x90, 1);
    s1st_load_wait();
    k = x011_answer();
    x003_close();
    if (!k) x032_save();
    x002_flag_set(0x107);
    sound(0xF0);
    s1st_fade_black(EMBLEM_FADE_MODE, 30);
    x002_flag_clear(0x10F);
    x002_flag_clear(0x113);
    s1st_fade_wait();
    SGL_BGON = bgon;
}

/* chapter n's card without "End" (sc_title_card without end): held until a button or EMB_CARD_HOLD V-blanks, faded out */
static void card_start(const EmblemTable *t, u32 n)
{
    u32 t0;
    if (!card_up(t, n, 0)) return;
    for (t0 = FRAMES; FRAMES - t0 < EMB_CARD_HOLD && !PAD_HOLD; ) s1st_frame_wait(1);
    card_off();
}

/* (17 Dec 2026, sycl2) switch k's done bit, read through pend: X002 passes &SYNC_CH_PEND, the campaign block's done byte
 * SYNC_CHAPTER_PEND >> 3, so the done bytes start SYNC_CHAPTER_PEND >> 3 bytes before it (the overlay is built without the
 * layer's symbols: emblem_build.py). EMB_FALL_VISIT: the waterfall's S1 visit (the owner's SYC10 "B)"), the switch just
 * before chapter 4's end, S2 102 (part D's cut) -> S1 97, whose switch emblem is not shown */
#define EMB_DONE(p, k)      ((p)[((k) >> 3) - (SYNC_CHAPTER_PEND >> 3)] & (1 << ((k) & 7)))
#define EMB_FALL_VISIT      SYNC_CUT_S2_PARTD
/* (22 Dec 2026, wfp1: the owner's new order, WO2 "A)") the waterfall's switches after its first (W1, S1 into battle B15, its
 * emblem shown): from W2 (S2 part A's cut, SYNC_CUT_S2_PARTA) through the ends and the switch into S2 after S1's scene 97
 * (switch 28), no emblem; from part D on as before (EMB_FALL_VISIT, then the emblem into S2 after the chapter 4 end) */
#define EMB_FALL_QUIET      SYNC_CUT_S2_PARTA
_Static_assert(EMB_FALL_VISIT + 1 == SYNC_CHAPTER_END_4, "the waterfall's S1 visit is the switch just before chapter 4's end");
/* (22 Dec 2026, wfp5: the W1 fix, sync_fast.h; wfp6: the layer marks it) the waterfall's first switch W1 (its done bit on, W2's
 * not): X002 did not read ahead (the layer's mark, banks.c bank_transition), the overlay does (emblem's `ahead`) */
#ifndef PLATFORM_PC
#if BANK_SYNC
#define EMB_W1(p)           (EMB_DONE(p, SYNC_FALL_FIRST) && !EMB_DONE(p, SYNC_CUT_S2_PARTA))
#endif
#endif
#ifndef EMB_W1
#define EMB_W1(p)           0               /* (the PC: X002 reads ahead as before, sync_fast.h SYNC_W1_ON) */
#endif

/* the entry (X002, sync_emblem.h EMBLEM_ENTRY): pend 0: a = the bank switched to, its emblem; else the Synchronology's screens
 * at a scene load (sync_chapters.h): a = flags | the bank, news = the chapter ends' done bits the move turned on (the done
 * bytes 0-3 as a word read: its bytes in memory order are those bytes), pend = the chapters' waiting cards (bit n - 2:
 * chapter n) */
void emb_main(u32 a, u32 news, volatile u8 *pend)
{
    /* (the SH-2 shifts only by constants) each chapter end's done byte and bit */
    static const u8 at[EMB_CHAPTERS] = {SYNC_CHAPTER_END_1 >> 3, SYNC_CHAPTER_END_2 >> 3, SYNC_CHAPTER_END_3 >> 3,
                                        SYNC_CHAPTER_END_4 >> 3};
    static const u8 bit[EMB_CHAPTERS] = {1 << (SYNC_CHAPTER_END_1 & 7), 1 << (SYNC_CHAPTER_END_2 & 7),
                                         1 << (SYNC_CHAPTER_END_3 & 7), 1 << (SYNC_CHAPTER_END_4 & 7)};
    const EmblemTable *t = (const EmblemTable *)EMBLEM_TABLE;
    const u8 *nb = (const u8 *)&news;
    u32 n, m;
    if (t->magic != EMBLEM_MAGIC) return;
    if (!pend) {
        emblem(t, a, 0);
        return;
    }
    for (n = 1, m = 1; n <= EMB_CHAPTERS; n++, m <<= 1)
        if (nb[at[n - 1]] & bit[n - 1]) {
            chapter_end(t, n, n < EMB_CHAPTERS ? m : 0, pend);
            break;
        }
    /* (17 Dec 2026, sycl2; the owner's SYC10 "B)": the emblem into S1 dropped for the waterfall's S1 visit, S1 scene 97 in
     * and out, so the screens go straight from S2 to the Chapter 4 End card) no emblem for the move the switch just before
     * chapter 4's end made (EMB_FALL_VISIT, switch 29, S2 102 -> S1 97: its done bit set, chapter 4's end's not yet). The
     * visit itself and the flags it sets are as before, and so is the emblem into S2 after the chapter 4 end */
    if ((a & EMB_SYNC_EMBLEM) && !((EMB_DONE(pend, EMB_FALL_QUIET) || EMB_DONE(pend, EMB_FALL_VISIT))
                                   && !EMB_DONE(pend, SYNC_CHAPTER_END_4)))
        emblem(t, a & EMB_SYNC_BANK, EMB_W1(pend));
    if (a & EMB_SYNC_FIRST) card_start(t, 1);
    for (n = 2, m = 1; n <= EMB_CHAPTERS; n++, m <<= 1)
        if (*pend & m) {
            card_start(t, n);
            *pend &= (u8)~m;
        }
}
