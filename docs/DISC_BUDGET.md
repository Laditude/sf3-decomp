# Disc budget

Measured 11 Oct 2026 on the translated V25.1 images with `tools/disc/survey.py`. MiB, files
rounded up to whole 2048-byte sectors.

| | MiB |
|---|---|
| All files, four discs (S1 203, S2 252, S3 420, PD 461) | 1,339 |
| After removing files that are identical across discs | 1,106 |
| …of which video (.CPK, S2's EDCPK.DAT) | 566 |
| **Game data, no video, duplicates removed** | **540** |
| 80-minute CD (360,000 sectors) | ~703 |

- **New bytes each disc adds, non-video, in priority order:** PD 190, S3 +100, S2 +141, S1 +110.
- **Upper bound:** the 540 MiB will shrink. S3/PD already have models for all 60 base characters
  (X8PC00X–59X), which supersedes S1's X8AN/X8PC and S2's X8PCnnA–G character sets. S1/S2 engine
  modules are not used. All S1/S2 music (SEQ/TON) is already on the PD.
- **What new content costs:** battles, towns, art, music and the roster.

## Video (decided 11 Oct 2026)

- **No overburning:** the image stays within 80 minutes.
- **PD extras dropped:** Takahashi interviews (137 MB), SF3F_A/B (30), VALK (11), commercials
  CFA–C (12), TITLE.
- **Minimal placeholders** for the three openings (F31OP 26 MB, F32OP 23, F33OP 27), the S1
  ending clips END01–33 (~61 total), the S2 ending (EDCPK.DAT, 74) and the S3 ending (F33ED, 163).
- **The community is making a new intro and ending;** we re-encode them at a lower bitrate to fit
  what's left.

### Built (13 Oct 2026)

- `tools/video/film.py` writes Sega FILM files with Cinepak video from generated black frames (no disc
  data): the layout the Saturn encoder wrote (24-bit frame length = size − 8, 2 zero bytes after the
  frame header, 112-line strips, a one-entry V4 codebook). One frame per clip is enough: X009 (the
  opening player) honours a sample's duration, and X049 (the ending player) returns when the clip ends.
  An **empty** movie hangs X009 (it waits for the end with no timeout), so SEGALOGO.CPK stays.
- `tools/video/placeholders.py` → a mod folder (`build_unified.py` step `video`): F33OP.CPK (one
  320×224 frame, 5 s; 18,628 bytes for 27.9 MB) and F33ED.CPK (8 one-frame 240×112 clips 4 sectors
  apart; 64 KB for 171 MB), plus X1ENDING.BIN.DFR moving S3's 7 clip offsets (3 mov.w and 4 mov.l
  pool words, old bytes checked) to the new clips.
- S1's ending (`port_scenes.py` `video`): X1ENDING's 32 (file id, parameter) entries pointed at S1's
  END01–END33 ids, which are S3 sprite files on the merged disc; they all play one generated 160×112
  clip (`_SV0000.CPK`, 4.7 KB).
- **Repack** (`tools/disc/build_disc.py`, default): the space replaced files give up is filled with
  files from the end of Track 1, then the track is cut. unified29: 1,301 files moved, Track 1 324,620 →
  227,614 sectors (444.6 MiB; 445.2 MiB with Track 2), about 258 MiB below the 80-minute limit.
- Not yet: the S2 ending (its X1ENDING is not ported; EDCPK.DAT has no caller) and the PD's and
  S1/S2's openings (no caller: S3's X002 plays only F33OP).

## Zones' copies (30 Nov 2026)

The all-in-one's S1 and S2 zones (docs/SCENARIO_BANKS.md 16.8) hold copies of the base's small files each scenario reads, so a scene change
stays inside the zone (DECISIONS round 58 LD1: load time over disc space). Cost: about 1,400 sectors for S1 and 1,200 for S2 (2.7 and 2.4 MiB, 2,600
sectors in all) on top of the Track 1 length the space passes leave; the limit is 333,000 sectors on a 74-minute CD. Each build prints the sectors
per zone in the space step's log ("zone S1: n files copied, m sectors").

## Structural duplication

Each battle's sprite sheet (`XBTLnnn.CHR`) contains the field sprites of every unit in that battle,
so the same monster's sprites appear in every battle it fights in. CHR files total 91 MB across the
four discs. Sharing sprites between battles needs an engine change. It's worth doing only if the
budget gets tight.

## File-count limit (found 11 Oct 2026)

The game addresses files by their position in the root directory. At boot, 1ST.BIN calls the file
system's init at 0x06019828 with 9 open files, the work area at 0x0602258C, and a directory table
at 0x06024610:

| Field | Value |
|---|---|
| type (+0) | 0: ids only, no names; 12 bytes per entry |
| entries (+4) | **1300**, set at S3 1ST.BIN 0x06011BA4 (`mov.w` literal 0x514 at 0x06011BE6) |
| array (+8) | 0x06024620 – 0x06028310 |

The S1 and S2 directories have 1,192 and 1,278 files, and S3's has 1,184, plus "." and ".." each,
all under 1,300. A merged disc needs far more, likely 2,000–3,000. The RAM right after the array
is in use (1ST.BIN variables from 0x06028310), so the array has to move. The RAM cartridge
(required anyway) is the obvious place, and then only the array pointer and the 1,300 change. The
alternative is packing many small files into container files, which means changing every loader.

### Raised in SF3X build 17

`src/sf3x.c` `big_directory()`: SF3X's boot (X001 entry, after the cartridge is set up) checks the
count the boot's init read (1ST stores it at 0x060243F0). If it is the full 1300 and a 4 MB cart is
present, it points the directory header at a 4096-entry table at 0x227F0000 (top 48 KB of the
cart) and calls 1ST 0x0601A8C8 (reset, load the root directory, set it current) again, holding the
CD queue's lock (0x06021548) so the queue's VBlank processor sends no CD command meanwhile (build
56: without it a collision could stop the boot on "Now Loading" for good). Files the
boot loads before that (1ST, X001, the data file) have low ids, which the 1300-entry table covers.
Discs with fewer files are untouched. State words: 0x060367E8 = entries read, 0x060367E4 = first
word of the last file (a check). **The merged disc therefore needs the 4 MB cartridge.**

Checked in Beetle: a test disc with 1406 entries (220 `_Tnnn.BIN` added) boots to the title, reads
1406 entries, and loads file 1405 ("SF3X..."); the normal 1186-entry disc keeps the game's table.

### Original design notes

- **The init function:** 1ST 0x06011B54 starts the CD file system. It fills the directory-table
  header at 0x06024610 (+4 = 1300 from the `mov.w` literal at 0x06011BE6, +8 = array 0x06024620
  from the literal at 0x06011C0C), then calls the file-system init 0x06019828(9, 0x0602258C,
  0x06024610) until it succeeds; on error -23 it calls the BIOS routine at [0x0600026C]. The boot
  code calls it through the literal at 0x060102B8.
- **Patch:** change the two literals (entry count, array address) to a larger table elsewhere.
- **Where the table can go:** the init runs before SF3X starts (SF3X's own code and data are loaded
  through the file system), so the RAM cartridge is not yet set up (ASR0/AREF):
  1. **Low work RAM (0x00200000–0x002FFFFF):** usable at once, if a free 24–36 KB region exists
     (2,000–3,000 entries × 12 bytes). Needs a RAM map from save states (X5 text loads at
     0x00200000, X024 at 0x0028C000).
  2. **The cartridge:** point the 0x060102B8 call at a stub that does SF3X's cartridge set-up
     (ASR0 = 0x23301FF0, AREF = 0x13) before jumping to 0x06011B54. The stub has to live in
     1ST.BIN itself (a code cave), since nothing else is loaded yet.
- **Test:** the disc builder's test disc (1,387 entries) should open `_T199.BIN` once the patch
  is in.
