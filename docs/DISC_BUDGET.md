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
