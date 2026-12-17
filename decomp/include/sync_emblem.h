/* The Synchronology's switch emblem (OPT_SYNC_EMBLEM; the owner's design and answers EM1-EM10 of 13 Dec 2026; the research
 * Work/runs/agents/2026-12-13_emblem.md and 2026-12-13_emblem2.md, the build log 2026-12-13_emblem_build.md). At every switch
 * of the Synchronology into another scenario's bank (but two: the owner, 14 Dec 2026, P16, below), X002's main loop shows the
 * emblem of the force switched TO, with a 'dong':
 * bank 1 (Scenario 1, Synbios) the Republic's clover coin, bank 2 (Scenario 2, Medion) the Imperial triangle shield, bank 0
 * (Scenario 3, Julian) the three orbs. Also at the cut's start (EM5 A: the portal from S3's Gabriel's room into S2's new game,
 * before S2's "Chapter 1" banner), which is a move into another bank in the Synchronology's mode as well. A switch next to a
 * chapter banner or a chapter-end card shows both (EM3 A): the end card is the leaving scene's, the banner the next scene's.
 *
 * The file (_EMBLEM.BIN, made by the builder: tools/decomp/emblem_build.py, from the player's discs; nothing of theirs is in the
 * repository) holds the overlay and its data:
 *   +0                     the overlay, linked at EMBLEM_BASE, its entry first; zeros to EMBLEM_TABLE_OFS
 *   +EMBLEM_TABLE_OFS      the table (EmblemTable, big-endian), to EMBLEM_CODE_BYTES
 *   +EMBLEM_CODE_BYTES ... the pictures, each at a sector's start: 256 colours (u16, VDP2's 15-bit BGR), then 320 x 240 bytes
 *                          (the film frame's 320 x 224 with 8 black rows above and below; colour 0 black), as _BPREP.BIN's;
 *                          then the tune: its tone bank (TON) and its sequence bank (SEQ), each at a sector's start
 * The pictures (EM7 B / EM8 A): Scenario 1's opening film F3.CPK (the PD's F31OP.CPK, byte-identical), frames 617 (Republic),
 * 648 (Imperial) and 480 (the orbs, scaled to 81 % by Lanczos and centred where the coins sit), 256 colours. The tune (EM1, EM9
 * C): the first 4.0 s of Scenario 3's opening film F33OP.CPK, mono, its low roar faded out from 1.95 s to 3.7 s, low-passed at
 * 5 kHz, 11,025 Hz 8-bit, a 0.4 s fade at the end: one voice in a tone bank of its own, played as a one-note song.
 *
 * X002 reads the first EMBLEM_CODE_BYTES (the overlay and its table) to EMBLEM_BASE right after the switch, with the screen black
 * and the leaving scene's tasks off (x002_main, after s1st_callbacks_reset), and calls the entry with the bank switched to. As
 * every switch reloads both module sets after it (x002_main's set = -1), the overlay's places are free: the code over the field's
 * overlay slot 0x06078000 (the scenes' own overlays X023-X033; the battle set's X012 tail), its state after the code, the
 * picture read into X013's place (EMBLEM_BUF, into X017's / X014's: to 0x06092E00), all of which a battle's load already writes
 * over between two field scenes and the next scene's module set and its own loads read again. The tune is read straight into
 * sound RAM.
 *
 * The sound (EM2 A, the route B of the research: a short one-off tune that rings on over the black while the next scene loads):
 * the leaving scene's music faded (0xF0) as the picture is read, then stopped (0x00, slots 0 and 1); the tune's TON read into
 * tone bank 2 (sound RAM 0x25A70800, the loaded music group's: 47,104 bytes) and its SEQ into SEQ bank 3 (0x25A6A800, 24,576),
 * tone bank 2 registered (driver command 0x87) and song 0 of SEQ bank 3 started on slot 0 at volume 127 (commands 0x01 and
 * 0x05), written straight into the driver's command queue as 1ST's sound library writes them (1st_sound.c: the library's
 * functions are not kept at their addresses in the relinked 1ST, so the overlay cannot call them). 1ST's state then says that
 * no music group is in (its current id -1, the loaded group and TON none): the next scene's song reads its own TON and SEQ
 * again, stopping slot 0 first (where the dong ends if it still rings: on the Saturn faded first, EM14 A, EMBLEM_RING
 * below), and is never taken for "the same id". No 1ST table
 * or music id is added. Only the Mute setting silences it (EM6 A: it is not a voice; Mute sets the driver's master volume 0).
 * The PC reads files at once, so the next scene's song would cut the tune as the emblem goes: there the overlay keeps the
 * black until the tune is SONG_RING frames from its end (unless a button ended the emblem), then lets it go as 1ST lets a
 * song go (sf3_pc_song_out: the next song's read waits SONG_RING frames, 1st.c), about the time a disc's loads take (the
 * owner, 14 Dec 2026, EM12 A: keep that wait, about 1.1 s). On the PC the dong follows the Effects volume, not Music (EM13 B):
 * the overlay sets sf3_pc_emblem_tune right before it queues the song start (0 again when that could not be queued), and the
 * program's sound counts song player 0 as effects from the song start the driver takes with it set to the next one (SF3PC
 * runtime/audio/sound.cpp emblem_watch). The waterfall's retry switch shows the emblem too (EM11 A).
 *
 * The PC (EM10 B, 13 Dec 2026: "frames averaged lanczos 4x"): over the same screen the program draws a 1280 x 896 emblem the
 * PC's install made from the player's film (emblem_build.py --pc-out: the full-colour average of each emblem's still frames,
 * enlarged 4x with Lanczos; not in _EMBLEM.BIN, so the Saturn's image never carries it). The overlay says which picture is up in
 * the program's variable sf3_pc_emblem_show (the picture + 1, 0 none); SF3PC's window draws the large picture over the frame
 * with NBG0's colour offset of that frame, so it fades with the 320 x 224 one beneath it.
 *
 * Not shown (the owner, 14 Dec 2026, P16: "we don't need one for showing Medion on the pier, and having a transition fadeout
 * during the Synbios/Medion conversation ruins the flow"): at the cut's start (EM5 A reversed) and at the meeting's switch
 * (SYNC_CUT_S1_MEETING); those two are ordinary scene changes again (x002_main's test).
 * Timing (the owner, 13 Dec 2026; P17 of 14 Dec, "a bit sudden"; since 15 Dec the owner's A2, "We're not straining to save time on
 * the transitions"): the fade in over the dong's build-up, 1.9 s, fully lit on its impact (1.88 s), a script per picture so each
 * blooms at the same pace (emblem.c fade_in_rows); lit while it rings, until 3.3 s from the start; 0.5 s out, ending with its tail
 * at 3.8 s. Any button, pressed or held, ends it from the fade-in's end, 1.9 s (EM4 A, as the chapter banner: the PAD's held
 * word, checked once the fade-in is over, so no fade is restarted mid-way). Counted in V-blanks (1ST's frame counter). */
#ifndef SYNC_EMBLEM_H
#define SYNC_EMBLEM_H

#ifndef EMBLEM_FILE
#define EMBLEM_FILE         0               /* the file's id on the image: the builder names it (-DEMBLEM_FILE=N, banks_build.py
                                               EMBLEM_ID); 0 none. The PC's program takes it from the install (SF3PC
                                               m3/tools/pc_layer.py ID_MACROS): only expressions test it, never an #if */
#endif
#define EMBLEM_BASE         0x06078000      /* the overlay (the field's overlay slot, as _BPREP.BIN's) */
#define EMBLEM_CODE_BYTES   0x1000          /* what X002 reads: the overlay and its table */
#define EMBLEM_TABLE_OFS    (EMBLEM_CODE_BYTES - 0x80)
#define EMBLEM_TABLE        (EMBLEM_BASE + EMBLEM_TABLE_OFS)
#define EMBLEM_MAGIC        0x454D424Cu     /* 'EMBL' */
#define EMBLEM_VERSION      2               /* (16 Dec 2026, sycl) 2: the chapters' cards and block (sync_chapters.h) */
#define EMBLEM_BANKS        3               /* banks 0-2 (S3, S1, S2): the Synchronology's */
#define EMBLEM_NONE         0xFF

#define EMBLEM_BUF          0x06080000      /* the picture as read (X013's place) */
#define EMBLEM_PIC_W        320
#define EMBLEM_PIC_H        240
#define EMBLEM_PIC_COLOURS  256
#define EMBLEM_PIC_BYTES    (2 * EMBLEM_PIC_COLOURS + EMBLEM_PIC_W * EMBLEM_PIC_H)      /* 77,312 */
#define EMBLEM_PIC_STRIDE   77824           /* a picture's room in the file: to the next sector (38 sectors) */
#define EMBLEM_VRAM         0x25E60000      /* VDP2 bank B1: NBG0's bitmap, 512 bytes a row (battle_prep.h's place and mode) */
#define EMBLEM_VRAM_ROW     512
#define EMBLEM_PALETTE      5               /* BMPNA's palette: colours 0x500-0x5FF */
#define EMBLEM_CRAM         (0x25F00000 + 2 * 0x100 * EMBLEM_PALETTE)
#define EMBLEM_FADE_MODE    115             /* the layers the fades act on (X002's own fades: 0x73) */

#define EMBLEM_IN           114             /* V-blanks: the fade in, with the dong, fully lit on its hit (1.9 s; P17, the owner's A2 of 15 Dec 2026: a script per picture, emblem.c fade_in_rows) */
#define EMBLEM_LIT          198             /* lit until this many V-blanks from the fade-in's start (3.3 s: while the dong rings) */
#define EMBLEM_OUT          30              /* the fade out (0.5 s), ending with the dong's tail (3.8 s) */

#define EMBLEM_TON_AT       0x25A70800      /* tone bank 2 (SOUND.ENV's area map; 1ST's TON loads) */
#define EMBLEM_TON_MAX      0xB800
#define EMBLEM_SEQ_AT       0x25A6A800      /* SEQ bank 3 (a group's SEQ) */
#define EMBLEM_SEQ_MAX      0x6000
#define EMBLEM_VOLUME       127             /* slot 0's volume for the tune (the effects' level: the clip keeps the film's level) */

/* The Saturn (the owner, 14 Dec 2026, EM14 A: "Fade the dong out over about 0.3 s first"): when the next scene's music would
 * stop slot 0 while the dong still rings there (at switch 3, into S1's scene 6, the scene's song 0x1F came 3 V-blanks after
 * the emblem, 85 V-blanks before the dong's end, and its SEQ read stopped slot 0), 1ST's pump takes the request at once but
 * leaves slot 0 to the fade (1st.c emb_rings, emb_fade): slot 0's level lowered from EMBLEM_VOLUME to 1 over EMBLEM_FADE
 * V-blanks (driver command 0x05 with no rate, the level set at once at each of the pump's frames: 0.375 dB a level step, 47 dB
 * in all), then slot 0 stopped. The song's read is queued at the request, in its place before the scene's later reads, and
 * the load job starts no read during the fade (1st.c emb_holds, at most EMBLEM_HOLD V-blanks), so the dong's banks are not
 * read over while it rings: the music starts about EMBLEM_FADE V-blanks later than it would have, the scene's reads as much.
 * A song with no read (it would start at once) waits in the music queue for the fade's end. A switch whose dong has ended
 * before the next music is unchanged. The state, in sound RAM's area-list room after Unbroken
 * Music's (1st.c UM_STATE 0xA4F0, UM_GROUP 0xA4F2; zero in every state, read by nothing else, cleared at the start-up):
 * EMBLEM_RING the V-blank count (1ST's 0x060214CC) at which the dong ends, set by the overlay as it queues the tune's start
 * (0 none), and EMBLEM_FADE_AT the fade's first V-blank (0 none). Not the PC: it keeps its black wait (EM12 A). */
#define EMBLEM_RING         MEM32(0x25A0A4F4)
#define EMBLEM_FADE_AT      MEM32(0x25A0A4F8)
#define EMBLEM_FADE         18              /* V-blanks: the fade (0.3 s) */
#define EMBLEM_HOLD         (EMBLEM_FADE + 4)   /* V-blanks: the load job's longest wait from the fade's start (the pump
                                                 * stops slot 0 at EMBLEM_FADE; two of its frames to spare) */

typedef struct {
    u32 magic;                              /* EMBLEM_MAGIC */
    u16 version;                            /* EMBLEM_VERSION */
    u8 n;                                   /* pictures */
    u8 pad;
    u8 bank_pic[4];                         /* the picture of bank 0-3, EMBLEM_NONE none */
    struct { u32 offset, bytes; } pic[EMBLEM_BANKS];        /* in the file; offset a sector's */
    u32 ton_offset, seq_offset;             /* the tune, each at a sector's start: its tone bank and its sequence bank */
    u16 ton_bytes, seq_bytes;               /* (0: no tune; the picture still shows) */
    u16 tune_frames, pad2;                  /* the tune's length in V-blanks (the PC's wait below) */
    /* (version 2, 16 Dec 2026: the Synchronology's chapters, sync_chapters.h) */
    struct { u32 offset, bytes; } card[4];  /* chapter 1-4's card picture (as the emblems': 256 colours, 320 x 240), 0 none */
    u32 chap_offset, chap_bytes;            /* the chapter block (sync_chapters.h): the summaries' codes, the "End" mark */
} EmblemTable;
_Static_assert(sizeof(EmblemTable) <= EMBLEM_CODE_BYTES - EMBLEM_TABLE_OFS, "the table is past its room");

/* the entry (the overlay's first word): (the bank switched to, 0, 0); (16 Dec 2026) with pend set, the Synchronology's
 * screens at a scene load (sync_chapters.h: a, news, pend) */
#define EMBLEM_ENTRY        CALLF(EMBLEM_BASE, void, (u32, u32, volatile u8 *))

#endif
