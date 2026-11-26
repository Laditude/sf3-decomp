# Music and sound audit (12 Oct 2026)

Scope: how the S3 engine turns a music id into sound, what music each disc holds, what ported
S1/S2 content needs, and how new music (Shining the Holy Ark) could be added. Discs: S1
MK-81383 V1.001, S2 GS-9188 V2.000, S3 GS-9203 V1.001, PD 6106979 V1.000 (translated images).
Addresses are S3 1ST.BIN (loads at 0x06004000) unless marked otherwise. The PD's sound functions
are at the same addresses; its tables are at the addresses in §1.2.

Method: disassembly of 1ST/X002/X007/X018, the tables dumped from each disc's 1ST, the sound files
extracted with `tools/disc/iso.py`, and every song in every SEQ bank parsed and hashed. Songs are
compared up to their end-of-track event (0x83). This ignores the padding after the last song of a
bank (S1 JOCHU.SEQ #6 differs from S2's copy only in one trailing byte). The scratch scripts are
not in the repo. Points marked *(guess)* are not verified.

## Findings in brief

- **One fixed set of tables in 1ST** maps a music id to a SEQ "group" file, a song number in it,
  and an optional TON file. There is nothing per scene: a scene row or script only passes the id.
- **The sound driver and formats are Sega's standard ones.** The 68K driver in SOUND.ENV is
  `Ver-2.2.0 … Tue Jul 8 1997` on S2, S3 and the PD (byte-identical) and `Ver- 2.08 … Wed Sep 25 1996`
  on S1. The files are Sega SEQ banks and TON tone banks.
- **All S1 and S2 music is on S3 and on the PD, song for song.** S3 and the PD each hold 81
  distinct music and jingle songs. All 51 of S1's and all 59 of S2's are among them. The PD's sound
  files are byte-identical to S3's.
- **S2 music ids need no remap.** Each of the 50 S2 ids (0x01–0x33) plays the same song bytes, with
  the same TON and the same volume, under the same id on S3. S1 is the same except for id 0x09,
  which maps to S3 0x07.
- **Sound effects do differ.** 25 of S2's 132 effects changed in S3, 16 of them replaced by stubs.
  S2 scene scripts call 13 of them (21 calls in 16 files). The X007 battle-music tables also differ
  per scenario.
- **Room for new music:** ids 0x48–0xEC (165) are free (0xED–0xEF: Unbroken Music's requests since 26 Nov 2026). The four tables are packed together and
  have to be moved to grow. Each group SEQ file can be at most 24,576 bytes and each TON at most
  47,104 bytes. A song can use only SOUND.TON (16 shared voices) plus one swappable TON.

## 1. From music id to sound data

### 1.1 Call path

- **1ST 0x060128E8 (r4 = id) only queues the request** (S2 0x060128D8, S1 0x06012E4C).
  - Ids up to 0xFF go to the music queue at 0x06023880 (8 entries; write index 0x06023874, read
    index 0x06023870). A request equal to the current music id [0x06023850] is dropped.
  - Larger ids go to the effect queue at 0x060238A0 (write 0x0602387C, read 0x06023878).
- **1ST 0x0601293C, the sound pump, handles one entry per call, effects first** (S2 0x0601292C, S1
  0x06012EA0). Callers run it right after queueing, for example X002 slot 3. It probably also runs
  every frame *(guess)*.

| Id | Meaning (S3 pump) |
|---|---|
| 0x00 | Stop music: stop sequence slots 0 and 1 (0x06017CA8), current id = -1 |
| 0x01–0x47 | Music: id map → group → slot 0 (§1.2). 0x0A and 0x34–0x47 are new in S3/PD |
| 0x48–0xEC | Unused. The lookup finds nothing and falls back to resident song 0 (code path, not tested) |
| 0xED–0xEF | (26 Nov 2026, options.h UNBROKEN_MUSIC) X007's UM_OVER, UM_BEGIN, UM_END around a combat scene: 1ST's pump takes them before the table; with neither switch nobody sends them |
| 0xF0 | Fade music out (0x06017E4C(0,0,1)), current id = -1 |
| 0xF1 | The next song fades in (start mode [0x060238C0] = 2) |
| 0xF2 / 0xF3 | Music volume to 3/4 / back to the song's volume |
| 0xF4 / 0xF5 | The options menu's stereo/mono switch (SMPC SETSMEM, a saved setting). 0xF5 sets flag byte [0x06029D84]+3 to 0x80, 0xF4 clears it. Which one is stereo was not checked |
| 0xF6 / 0xF7 | Enter / leave an overlay mode ([0x06021910]); while it is on, songs play on slot 1 *(guess)* |
| 0xF8 | No operation ("keep the current music"; S2 scene rows use it 3 times) |
| 0xF9 / 0xFA | Resume the saved id / save the current id ([0x0602190C]; 0x060128DC also sets it) |
| 0xFB, 0xFC, 0xFD, 0xFE | Stop slot 2, slot 3, slots 4–7, slot 1 |
| 0xFF | Sound reset (stop all, clear queues) |
| 0x100–0x1FF | Jingle (song = id & 0xFF, SEQ bank 1, slot 1). Calls 0x06017D34(0) on the music, probably a pause *(guess)*. S3 then sets a 0x1C2-frame timer at [0x06028318], after which the music resumes |
| 0x200–0x295 | Sound effect (song = id - 0x200, SEQ bank 0). The slot comes from the byte table 0x06021674[id]; values of 8 or more rotate over slots 5–7 |

The driver calls take (slot, bank, song, priority) at 0x06017BA8 (start), (slot) at 0x06017CA8
(stop) and (slot, volume, fade) at 0x06017E4C. They are the SH-2 side of Sega's sound library,
which writes the driver's command area at 0x25A00400–0x25A00418.

### 1.2 Lookup tables (fixed, in 1ST data)

| Table | S3 / PD address | Entry | S3 contents |
|---|---|---|---|
| Group table | 0x06021558 / 0x0602152C | 8 bytes: GFS file id of the SEQ, tone index (99 = none) | 31 groups (group 0 = resident bank, file id 0) |
| Tone table | 0x06021650 / 0x06021624 | 4 bytes: GFS file id of the TON | 12 (entries 3 and 9 are both F_HONE.TON) |
| Id map | 0x06021680 / 0x06021654 | s16 group, then {s16 id, s16 song}… -1, …; ends with -1 | 71 ids, 0x01–0x47 |
| Volume | 0x0602182C / 0x060217FC | 1 byte per id (90–115) | 0x48 bytes |
| Effect slot table | 0x06021674 + id | 1 byte per effect id | 0x06021874–0x0602190B |

The tables sit back to back, from 0x06021558 to 0x0602190B, followed by variables from
0x0602190C. The pump reaches them through five literal-pool words in 1ST:

| Pool word | Points at |
|---|---|
| 0x06012EE0 | id map (both search loops) |
| 0x06012EEC, 0x06012FC0 | volume table |
| 0x06012FC8 | group table |
| 0x06012FDC | tone table |

The same tables on the other discs:

| | S1 | S2 | PD |
|---|---|---|---|
| Group table | 0x0601FCF0 (18 groups; group 0 = JOCHU.SEQ) | 0x060214C8 (21) | 0x0602152C (31) |
| Tone table | 0x0601FD80 (9) | 0x06021570 (12) | 0x06021624 (12) |
| Id map | 0x0601FDA4 (43 ids, 0x01–0x2C) | 0x060215A0 (50 ids, 0x01–0x33) | 0x06021654 (71 ids) |
| Volume | 0x0601FE9C | 0x060216C0 | 0x060217FC |

The PD's id map is S3's minus one entry (§5).

**Lookup (pump, 0x06012E00–0x06012F8E):**
1. Search the id map in group 0 (resident) and in the currently loaded group ([0x0602831C]).
2. If the id is not there, take the first group in table order that lists it. If no group lists
   it, fall back to group 0, song 0.
3. Volume = volume table[id].
4. If the group's tone index differs from the loaded one ([0x06028314]) and is not 99: stop slot 0
   and queue a load of the TON to sound RAM 0x25A70800 (loader 0x0601249C, file id + destination +
   callback). The callback 0x060128B4 calls 0x060177E0(2,0), which probably re-registers tone
   bank 2 *(guess)*.
5. Group 0 or the loaded group: start at once.
6. Any other group: stop slot 0 and queue a load of its SEQ to 0x25A6A800. The callback
   0x06012814 starts the song: 0x06017BA8(slot 0, SEQ bank 3, song, priority 3), then sets the
   volume, with a fade-in after 0xF1.

### 1.3 Boot loading and sound RAM

Sound init is at 1ST 0x0601252C (S2 0x06012528, S1 0x06012A4C):

1. **SOUND.ENV** (GFS 0x1B4) is loaded to 0x060A0000 and passed to 0x06017380 as
   {0x060A0000, 0x7E00, 0x060A7E00, 0x200}. The first 0x7E00 bytes are the 68K driver (code up to
   0x6255). The last 0x200 bytes are the sound-area map, which decodes as standard Sega area-map
   entries.
2. **SOUND.TON** (0x1B5) goes to 0x25A0B000: tone bank 0.
3. **SOUND.DAT** (0x1B3, 116,672 bytes) goes to 0x25A4E040. It holds the DSP program, tone bank 1
   and SEQ banks 0–2, and ends exactly at 0x25A6A800.

S3/PD sound RAM (512 KB at 0x25A00000), from the area map at SOUND.ENV +0x7E00:

| Range | Size | Contents |
|---|---|---|
| 0x00000–0x0AFFF | 44 KB | 68K driver and its work area |
| 0x0B000–0x3DFFF | 208,896 | Tone bank 0: SOUND.TON (208,516; 16 voices = programs 0–15, used by all music) |
| 0x3E000–0x4E03F | 65,600 | DSP work RAM (delay buffer) |
| 0x4E040–0x4E57F | 1,344 | DSP program (DELAY.EXB; SOUND.DAT starts here) |
| 0x4E580–0x61E3F | 80,064 | Tone bank 1: effect voices (128), full |
| 0x61E40–0x6567F | 14,400 | SEQ bank 0: 150 effects |
| 0x65680–0x66BBF | 5,440 | SEQ bank 1: 10 jingles |
| 0x66BC0–0x6A7FF | 15,424 | SEQ bank 2: 7 resident songs (group 0; SOUND.DAT ends here) |
| 0x6A800–0x707FF | **24,576** | SEQ bank 3: the loaded group SEQ |
| 0x70800–0x7BFFF | **47,104** | Tone bank 2: the loaded TON |
| 0x7C000–0x7FFFF | 16 KB | Area type 4, not used by the music path (PCM/stream buffer? *(guess)*) |

S2's SOUND.DAT uses the same overall area but orders it differently: SEQ bank 0 holds the
jingles, bank 1 the 132 effects, bank 2 eight resident songs. S1 has no SOUND.DAT and loads
separate files: MUSIC.TON (= SOUND.TON) to 0xB000, SE.TON to 0x3F000, JINGLE.SEQ to 0x52000,
SE.SEQ to 0x64040 and JOCHU.SEQ (resident) to 0x66C00. The merged disc uses S3's layout only.

### 1.4 Song data facts (all discs)

- **SEQ bank:** u16 song count, then u32 offsets.
- **Song:** u16 resolution (48 in every music and jingle song, 480 in effects), u16 tempo-event
  count, u16 data offset, u16 tempo-loop offset.
- **Events:**
  - notes: status below 0x80 (channel in the low nibble), 5 bytes;
  - 0x81 reference, 0x82 loop, 0x83 end, 0x88–0x8F step extensions;
  - Bx/Cx/Dx/Ex/Ax are MIDI-like, with a trailing step byte.
  - Measured on the driver (2 Nov 2026, docs/AUDIO_EDITOR.md "The sound data"): a note's status bit 6 adds
    0x100 to its gate; 0x88 / 0x89 before a note add 0x200 / 0x800 to its gate, not time; the music between
    the two 0x82 markers repeats; a tempo event holds for its ticks (the loop's tempo event starts with the loop).
  - All 812 music, jingle and effect songs on the four discs parse cleanly to 0x83 with this event
    set.
- **Tone bank select = control change 0x20.**
  - Music uses only bank 0 (SOUND.TON programs 0–15) and bank 2 (program 0; each swappable TON
    holds one multi-sample voice).
  - Effects use only bank 1.
  - Songs in groups with tone index 99 never use bank 2.
  - So a song sounds the same wherever its bytes and its TON are the same: bank 0 is identical on
    every disc.

### 1.5 Other places music ids come from

- **Scene table.**
  - X002 slot 3 (0x0602D120) reads the u16 at row +8 of the current scene's row (pointer
    0x06030260, scene number at game state +0x10), queues it and runs the pump.
  - Row value 0x00 stops the music; 0xF8 keeps the current music.
- **Scene scripts** call 0x060128E8 with literal ids.
  - In a static scan of literal r4 values (computed ids not counted), S2's 195 X1 files use music
    ids up to 0x33 plus commands.
  - S3's 169 X1 files use ids up to 0x47.
- **X007 0x06056698 (battle unit-turn music, S3):**
  - Party units: table 0x0605D714, `02 02 0A | 02 02 0A | 04 04 0A | 07 07 0A`, indexed by
    tier × 3 + slot. Character 58 plays 0x38.
  - Other units (id above 59) with byte +0x97 = 0 use the party table entry for the tier of the
    character at game state +0x100.
  - The rest use the monster → music pair list at 0x0605D6D4 (31 pairs, monster id at unit +0x78),
    default 0x05.
- **The same in S2 (X007 0x06056920):**
  - party table 0x0605D5D0, `01 01 01 01 02 02 03 04 04 07 07 07`;
  - Julian (0x1F) plays 0x07;
  - enemies: a 192-byte table indexed by monster id at 0x0605D510.
- **The same in S1 (X007 0x06057F50):** party units play 0x02 or 0x01 depending on 0x060289BC
  (probably the promotion check *(guess)*); character 7 plays 0x07; enemies: table 0x0605E49C.
- **X018 debug sound test (0x06088A88):** rows MUSIC, JINGLE (+0x100), S.E. (+0x200) and VOICE.
  Their maximum values (0x47, 9, 0x95, 0x222) are at 0x06089FFC.

## 2. Inventory

### 2.1 Sound files

Letters mark identical content within a row (SHA-1). The last column is the song count of the
newest version.

| File | S1 | S2 | S3 | PD | Songs |
|---|---|---|---|---|---|
| SOUND.ENV (driver + area map) | 32,768 A | 32,768 B | 32,768 C | 32,768 C | |
| SOUND.DAT | — | 116,672 A | 116,672 B | 116,672 B | |
| SOUND.TON / S1 MUSIC.TON | 208,516 A | 208,516 A | 208,516 A | 208,516 A | |
| ACGUITAR, CELLO2, C_MELLO, F_HONE, MELLOSTR, OBOE, PIPE, SUS4MOOG, VOICELAR .TON | A | A | A | A | |
| MELO.TON (= C_MELLO.TON), PIANOL.TON | — | A | A | A | |
| SE.TON | 76,770 | — | — | — | |
| CASTKYO, CASTTEI, COMMON1–4, ENDING, JAKYO, MELLOSTR, TEIMACH, TITLE, VOICELAR, ZENMETU .SEQ | A | A | A | A | 1–5 |
| COMMON5.SEQ | 23,538 A | 23,538 A | 17,706 B | 17,706 B | 4 → 3 |
| COMMON6.SEQ | 17,778 A | 17,778 A | 20,514 B | 20,514 B | 2 → 3 |
| KINPAKU.SEQ | 5,384 A | 5,384 A | 13,816 B | 13,816 B | 1 → 2 |
| ACOGUI, MELO, PIANOL, S2COMN1 .SEQ | — | A | A | A | 2, 3, 1, 2 |
| C31, C32, C33, C34, C36, FINAL2, JANE, KAKUSEI, MERIZA, STAFF .SEQ | — | — | A | A | 1–4 |
| JINGLE.SEQ, JOCHU.SEQ, MURBFLD.SEQ, SE.SEQ | A | — | — | — | 10, 7, 1, 104 |

Counts: S1 has 20 SEQ and 11 TON files, S2 20 and 12, S3 and the PD 30 and 12 each. No disc uses
CD audio: track 2 is the 2-second pregap only (the CDDA2 entry is 0 bytes).

### 2.2 Songs

- **Distinct music and jingle songs:** S1 51, S2 59, S3 81, PD 81. The union of all four discs is
  81, so **every S1 and S2 song is on S3 and on the PD.** 22 songs exist only on S3/PD.
- **Moved between files from S2 to S3** (same bytes, same id):
  - S2 resident songs #0 and #1 (ids 0x01, 0x03) → STAFF.SEQ #0 and #1, a loaded group with
    F_HONE.TON. S3's resident bank gains a new song #0 (id 0x0A).
  - COMMON5 #2 (0x25) → COMMON6 #1.
  - COMMON6 #1 (0x2A) → C31.SEQ #1.
  - KINPAKU.SEQ gains #1 (0x45).
- **S1-only file names hold content that exists elsewhere:**
  - JOCHU.SEQ = the S2 resident bank's songs #0–#6;
  - JINGLE.SEQ = the jingle bank;
  - MURBFLD.SEQ = ACOGUI.SEQ #0;
  - MUSIC.TON = SOUND.TON.
- **Jingles** (0x100–0x109): the S2/S3/PD banks are identical. S1's matches them up to
  end-of-track.
- **Effects:**
  - **Counts:** S1 104, S2 132 (0x200–0x283), S3/PD 150 (0x200–0x295). Tone bank 1 differs too
    (S2 121 voices, S3 128).
  - **S2 against S3:** 107 identical at the same id.
  - **Stubbed in S3:** 16 S2 effects became 33-byte stubs (program 0; probably silent, not
    listened to): 0x229, 0x22B, 0x232, 0x237–0x239, 0x23B–0x23D, 0x23F, 0x240, 0x25F, 0x262,
    0x267, 0x26B, 0x26C.
  - **Changed in S3:** 9 have different data (0x21B, 0x21C, 0x26E, 0x275, 0x277, 0x27A, 0x27D,
    0x27F, 0x283).
  - **S1 against S3:** 88 of S1's 104 are identical at the same id.

### 2.3 Music ids: S2 ↔ S3/PD

"Rows" counts the scene-table rows using the id (S2 206 rows: also 0x00 ×2 and 0xF8 ×3; S3 169
rows: also 0x00 ×17). "res" is the resident bank in SOUND.DAT. "Same" means same song bytes, same
TON and same volume.

| Id | S2 rows | S3 rows | S2 file #song | S3 = PD file #song | TON (bank 2) | Same |
|---|---|---|---|---|---|---|
| 0x01 | | | res #0 | STAFF.SEQ #0 | — | yes (not resident on S3) |
| 0x02 | | | res #3 | res #2 | — | yes |
| 0x03 | | | res #1 | STAFF.SEQ #1 | — | yes (not resident on S3) |
| 0x04 | | | res #4 | res #3 | — | yes |
| 0x05 | | | res #2 | res #1 | — | yes |
| 0x06 | | | res #5 | res #4 | — | yes |
| 0x07, 0x08 | | | res #6 | res #5 | — | yes |
| 0x09 | | | res #7 | res #6 | — | yes (S1's 0x09 = this table's 0x07) |
| 0x0A | | | — | res #0 | — | S3/PD only |
| 0x0B | 1 | | VOICELAR #0 | VOICELAR #0 | VOICELAR | yes |
| 0x0C | 2 | 4 | VOICELAR #1 | VOICELAR #1 | — | yes |
| 0x0D–0x0F | 20, 4, – | –, 5, 1 | MELLOSTR #0–2 | MELLOSTR #0–2 | MELLOSTR | yes |
| 0x10 | 17 | | ACOGUI #0 | ACOGUI #0 | ACGUITAR | yes |
| 0x11 | 4 | 2 | JAKYO #0 | JAKYO #0 | F_HONE | yes |
| 0x12 | 7 | 1 | CASTKYO #0 | CASTKYO #0 | CELLO2 | yes |
| 0x13 | 12 | 10 | CASTTEI #0 | CASTTEI #0 | PIPE | yes |
| 0x14 | | 5 | TEIMACH #0 | TEIMACH #0 | OBOE | yes |
| 0x15 | 1 | | ZENMETU #0 | ZENMETU #0 | C_MELLO | yes |
| 0x16 | | | KINPAKU #0 | KINPAKU #0 | SUS4MOOG | yes |
| 0x17–0x19 | 13, 5, 14 | –, 5, 2 | COMMON1 #0–2 | COMMON1 #0–2 | — | yes |
| 0x1A–0x1E | 3, 6, 13, 1, 2 | 2, 2, 17, 4, 1 | COMMON2 #0–4 | COMMON2 #0–4 | — | yes |
| 0x1F, 0x20 | 3, 13 | 1, 6 | COMMON3 #0, #1 | COMMON3 #0, #1 | — | yes |
| 0x21, 0x22 | 1, 4 | –, 1 | COMMON4 #0, #1 | COMMON4 #0, #1 | — | yes |
| 0x23, 0x24 | 1, 6 | –, 9 | COMMON5 #0, #1 | COMMON5 #0, #1 | — | yes |
| 0x25 | 10 | 11 | COMMON5 #2 | COMMON6 #1 | — | yes |
| 0x26 | 1 | | COMMON5 #3 | COMMON5 #2 | — | yes |
| 0x27, 0x2C | | | TITLE #0, #1 | TITLE #0, #1 | — | yes |
| 0x28 | | | COMMON6 #0 | COMMON6 #0 | — | yes |
| 0x29 | | 1 | COMMON3 #2 | COMMON3 #2 | — | yes |
| 0x2A | 4 | 4 | COMMON6 #1 | C31 #1 | — | yes |
| 0x2B | 1 | 1 | ENDING #0 | ENDING #0 | F_HONE | yes |
| 0x2D | 3 | | ACOGUI #1 | ACOGUI #1 | ACGUITAR | yes |
| 0x2E–0x30 | 3, 4, – | 5, 2, 6 | MELO #0–2 | MELO #0–2 | MELO | yes |
| 0x31 | 6 | 4 | PIANOL #0 | PIANOL #0 | PIANOL | yes |
| 0x32, 0x33 | 12, 4 | 5, 5 | S2COMN1 #0, #1 | S2COMN1 #0, #1 | — | yes |
| 0x34, 0x3B | | 11, 1 | — | C32 #0, #1 | — | S3/PD only |
| 0x35 | | | — | JANE #0 | VOICELAR | S3/PD only |
| 0x36, 0x37 | | | — | MERIZA #0, #1 | CELLO2 | S3/PD only |
| 0x38 | | | — | COMMON6 #2 = KAKUSEI #3 (also C31 #3, §5) | — | S3/PD only |
| 0x39 | | | — | C31 #0 | — | S3/PD only |
| 0x3A | | 7 | — | C33 #0 | — | S3/PD only |
| 0x3C | | 1 | — | KAKUSEI #0 | F_HONE | S3/PD only |
| 0x3D, 0x3E | | 1, 2 | — | C34 #0, #1 | — | S3/PD only |
| 0x3F–0x41 | | 2, 1, 2 | — | C36 #0–2 | — | S3/PD only |
| 0x42, 0x43 | | | — | FINAL2 #0, #1 | F_HONE | S3/PD only |
| 0x44 | | | — | KAKUSEI #2 (also C31 #2, §5) | F_HONE | S3/PD only |
| 0x45 | | 1 | — | KINPAKU #1 | SUS4MOOG | S3/PD only |
| 0x46 | | | — | STAFF #2 or KAKUSEI #1 (two songs, §5) | F_HONE | S3/PD only |
| 0x47 | | 1 | — | STAFF #3 | F_HONE | S3/PD only |

S1's 43 ids (0x01–0x2C) match this table the same way. The one exception is S1's 0x09, which plays
the song S3 plays as 0x07/0x08. S1's 0x10 is MURBFLD.SEQ, which has the same content as ACOGUI #0.

## 3. Ported S2 (and S1) scenes on the S3 engine

1. **Music: keep the ids.**
   - **What changes:** the scene-table music column and script literals can keep their S2 values
     (`port_scenes.py` already does). No per-scenario remap, no added files and no sound-RAM
     changes are needed.
   - **Size limits are already met:** the largest group SEQ is C32.SEQ (24,210 of 24,576 bytes)
     and the largest TON is CELLO2.TON (46,192 of 47,104).
   - **The one behavioural difference:** 0x01 and 0x03 are not resident on S3. The first request
     loads STAFF.SEQ (21,526 bytes) and F_HONE.TON (44,384) from the CD, which delays that start
     and evicts the loaded group. Once STAFF.SEQ is loaded, later requests are instant until
     another group is loaded. (25 Nov 2026, P12: with Unpromoted Audio, FIX_UNPROMOTED_MUSIC, 1ST keeps the two
     songs resident as SEQ bank 4 at sound RAM 0xA500; ENGINE_NOTES "Unpromoted themes resident".)
   - **S1:** remap 0x09 → 0x07 at port time. S1's enemy table does not use 0x09; S1's scene files
     were not scanned.
2. **Battle music is chosen by the engine (X007), not by the scene.**
   - Ported S2 battles get S3's choices: S3's party table and S3's monster → music pair list,
     keyed by S3 monster ids.
   - For S2's own choices, bank these alongside the monster banks:
     - the pair list (literal at 0x06056750, already in MONSTER_BANKS.md);
     - the party table 0x0605D714 (literal at 0x06056744);
     - S2's 192-byte enemy table (S2 X007 0x0605D510), as pairs.
   - Every value is an id that plays the same song on S3.
3. **Effects.**
   - **Affected calls:** 21 calls in 16 S2 scene files use the 13 effect ids that changed:
     - 0x21B ×3, 0x21C, 0x22B, 0x232 ×2, 0x237, 0x238, 0x239, 0x26B ×4, 0x26E, 0x277, 0x27A,
       0x27D ×2, 0x27F ×2;
     - files X1BTL204/206/217/218/224/226, X1BTL52, X1ELINB, X1FED45, X1HNSN00, X1MGMA02,
       X1SARA21, X1SENNAI, X1TANK00, X1UMI, X1ZOKU04.
   - **Options:**
     - **a.** Listen, then rewrite those literals at port time to the closest S3 effect.
     - **b.** Append S2's versions to S3's effect bank as new ids. Their voices need room in tone
       bank 1, which is full, so the area map changes.
     - **c.** Swap in S2's SOUND.DAT per bank. Not suitable: the S3 engine uses effect ids up to
       0x295, and S2's bank stops at 0x283.
4. **Where a runtime remap would go, if one is ever needed:** 1ST 0x060128E8.
   - Every module calls it through literals, and it is 0x54 bytes long, so a jump to a cart
     wrapper fits.
   - The wrapper would map (current SF3X bank, id) → id. That covers the scene table (X002 slot 3),
     scripts and X007 in one place.
   - Static rewriting at port time is simpler for scene data.
5. **File ids.**
   - The 1ST group and tone tables hold GFS file ids (31 SEQ, 12 TON). The sound init uses three
     more (0x1B3–0x1B5).
   - `build_disc.py` keeps every S3 file id, so these stay valid.
   - Files added later get ids from 1186 up, which go in relocated tables. Above 1300 they need the
     4 MB cart's big directory (DISC_BUDGET.md).

## 4. Adding new music (Shining the Holy Ark)

### 4.1 What the S3 engine accepts

- **Format:** a Sega SEQ bank (the group file) plus at most one TON.
- **Size:** group file ≤ 24,576 bytes; TON ≤ 47,104 bytes; songs per group ≤ 256.
- **Voices:**
  - Songs may use tone bank 0 (SF3's SOUND.TON programs 0–15, shared by all music) and tone bank 2
    (the group's TON). Bank 1 holds the effects.
  - A TON may hold several voices; SF3's each hold one.
- **Effects processing:** one global DSP effect (SF3's DELAY.EXB) applies to all music.
- **Ids:** music ids are bytes; 0xF0–0xFF are commands and 0xED–0xEF Unbroken Music's requests (26 Nov 2026). That leaves 0x48–0xEC free: 165 ids.

### 4.2 Registering an id

1. **Files:** add the SEQ and TON with `build_disc.py --add` (names starting with `_`, appended to
   the directory).
2. **Tables:** at SF3X boot, copy the four tables to the cart and append to them (the same pattern
   as `scene_table()` in `src/cart/boot.c`), then rewrite the five 1ST pool words (§1.2).
   - group table: +8 bytes per group (SEQ file id, tone index);
   - tone table: +4 bytes per TON (file id);
   - id map: "group, (id, song)…, -1", placed before the final -1;
   - volume table: extend it to cover the highest id.
   - **Why at boot:** 1ST is resident in RAM, so the pool words are writable. They must not point
     into the cart before SF3X has set it up.
   - **Why the volume table must grow:** without it, an id from 0x48 reads the effect slot table
     as its volume (values 3–8), which is near silent.
   - **Why the id map needs entries:** without one, an id falls back to resident song 0.
3. **Debug sound test:** raise the MUSIC maximum at X018 0x06089FFC (0x47).
4. **Use:** put the id in scene rows, script literals or X007 tables.

### 4.3 Checks for the StHA data

1. **Survey the disc** for *.SEQ/*.TON files, a SOUND.ENV-like driver (0x7E00 bytes plus an area
   map) and packed archives.
   - If StHA music is CD audio rather than sequenced, this system cannot play it. It would need a
     CD-DA player hook and about 10 MB per minute of disc space.
2. **Driver version string** (search for `Ver-`). S1's 2.08 songs play unchanged on S3's 2.2.0
   driver, so a 1996 2.0x driver is probably compatible *(inference)*.
3. **Parse every song** with the §1.4 event set. Each must reach 0x83 with no unknown status
   bytes. Check that the resolution is 48 and look at the tempo events.
4. **List the voices each song uses**, as (CC 0x20 bank, program) pairs.
   - Compare StHA's bank-0 tone data voice by voice with SF3's SOUND.TON. If they differ (likely),
     songs that use bank 0 will sound wrong.
   - The fix: pack the StHA voices a group needs into one TON of at most 47,104 bytes, and rewrite
     the CC 0x20 and program-change events to point at bank 2.
   - Groups whose voices do not fit need an area-map change, which is riskier.
5. **DSP effect and effect sends** (CC 0x5B, the TON mixer tables). StHA songs will play through
   SF3's delay effect.
6. **Sizes per group:** SEQ ≤ 24,576 bytes and TON ≤ 47,104, and a per-id volume byte.

### 4.4 Built (build 51, 13 Oct 2026)

- **Converter:** `tools/music/stha.py` (the `music` step of `tools/build_unified.py`, only when the
  player's StHA disc is there). StHA's music: MUSIC00-06.MDT (a DSP program, 0xA80 bytes, then a SEQ
  bank), JINGLE.SEQ, tone banks MUSIC00.TON (23 voices, every song but one) and MUSIC01.TON. 48
  distinct songs (36 music, 12 jingles); MUSIC06.MDT's one song (MUSIC01.TON, 127 KB at 8-bit) is
  left out. StHA's driver is Ver-2.10 (Jul 1996), SF3's 2.2.0; the songs parse with §1.4's event set.
- **Each song is a group of its own:** a one-song SEQ bank and a TON with only the voices it plays
  (the layers its keys reach), for tone bank 2. Every StHA channel that changes program also sends
  CC 0x20 (always 0), so the conversion is in place: bank 0 -> 2, programs renumbered. The TON's
  mixer/velocity/PEG/PLFO tables are StHA's (124 bytes).
- **Samples:** 8-bit, half rate ([1 2 1]/4 low-pass, every second sample from the loop start's parity;
  base note +12). Loops under 400 samples keep their rate (a halved odd loop detunes). Five songs were
  still over 47,104 bytes; their largest samples (StHA voices 4, 11, 15, 16: 13,900-22,100 samples) go
  to a quarter rate there (0x48, 0x4A, 0x4F, 0x60, 0x6A). 1.55 MB for all 96 files.
- **SF3's copies of StHA samples can't be shared:** six StHA samples are also in SF3's resident
  SOUND.TON (three byte-identical: StHA voices 2, 6 and the drum layer at 0x3B7F6; three at another
  amplitude; the track CSV's sizes assumed reusing them). SF3's voices around them differ (envelopes;
  base notes up to an octave apart), so its programs can't stand in. A bank-2 layer can't address
  bank-0 data either (tested on 0x4B, StHA voice 6 = SOUND.TON voice 15): an offset reaching the
  sound-RAM mirror (bank 2 + 0x1A800 + x = 0x8B000 + x) plays nothing, one wrapping past 1 MB
  (0x9A800 + x) plays noise. So each TON carries its own samples.
- **Ids:** 0x48-0x77 in disc order (MUSIC00#0 first, the jingles last; `Work/build/music/report.txt`
  lists them). Volume 100 each.
- **Tables:** `cart/boot.c music_tables` (data file +0xEC from `build_sf3x.py --music`): the four tables
  move to the cart (0x02574000, 1.8 KB) with the game's entries first, then group 31+k {SEQ, tone 12+k},
  tone 12+k {TON}, the id map run "31+k, id, 0, -1", volume per id; the five pool words point there.
- **Sound test:** X018's music limit (0x06089FFC, a table of row maxima {music 0x47, jingles 9,
  effects 0x95, 0x222}) becomes 0x77.
- **Checked:** `test_states.py` 39 (tables and lookups); unified43 cold-booted in Beetle, ids queued
  at the title: 0x48, 0x4D, 0x6A load groups 31/36/65 and tones 12/17/46 and play (rms 600-1300 against
  SF3's 0x1D at 1,864). A/B of 0x4B with StHA's original 16-bit voices: average spectra correlate
  0.993 (0.86 / 0.62 an octave off), same level. Previews: `Work/music/preview/`.
- **The list and the renders (14 Oct 2026):** `docs/MUSIC_IDS.csv` (`tools/music/music_list.py`):
  all 129 ids (S3's 71 music ids, its 10 jingles, the 48 StHA ones) with source, tone file, volume,
  length, loop, the scene rows that use each (S3 with location names, the S1/S2/PD banks' files)
  and the battle-turn tables (which units' turns play it). `emu/render_music.py` cold-boots an
  image with audio on and records each id to WAV (`Work/music/render/`: all 129 played, none
  silent, each the id asked for).

## 5. Oddities found

- **The S3 id map lists two C31.SEQ songs that do not exist.** It maps 0x44 → #2 and 0x38 → #3,
  but C31.SEQ has two songs (group 24). The PD removed 0x38 → #3 but kept 0x44 → #2. This is only
  reached when C31 is the loaded group and 0x44 (or, on S3, 0x38) is requested. The effect was not
  tested.
- **0x46 names two different songs:** STAFF.SEQ #2 and KAKUSEI.SEQ #1. Which one plays depends on
  which group is loaded. With neither loaded, STAFF wins (first in the map).
- **MELO.TON and C_MELLO.TON are byte-identical** (21,948 bytes).

## Recommended approach

1. **S1/S2 music:** keep the ids as they are in ported scene rows and scripts. Remap only S1's 0x09
   → 0x07 at port time. This replaces the "per-scenario sequence bank" idea in PORT_S2.md §3 and
   the music item in BANKS.md "Still to do".
2. **Battle music:** decide whether ported battles keep their scenario's music choices. If they
   do, bank X007's party table and monster → music list together with the monster banks.
3. **Effects:** listen to the 13 changed effect ids that S2 scenes use, and rewrite them at port
   time to S3 effects. Extend the effect bank only if a sound is truly missing.
4. **New music:**
   - Relocate the four music tables to the cart at SF3X boot and append rows from the data file.
   - Add SEQ/TON files with `_` names.
   - Before the StHA data arrives, write a SEQ/TON checker: parse each song, list its
     banks/programs, check sizes. Run §4.3 on the StHA disc first.
5. **Disc space:** don't ship the S1-only sound files (JOCHU, JINGLE, MURBFLD, SE .SEQ, SE.TON,
   MUSIC.TON). Their content is already on the PD, apart from S1's own effects bank.
