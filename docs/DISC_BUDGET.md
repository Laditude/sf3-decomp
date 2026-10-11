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
