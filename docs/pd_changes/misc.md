# 1ST, X001, X005, X006, X011, X018, X032, X033, X046: S3 → PD changes

Reviewed 11 Oct 2026, static analysis only: Ghidra C diffs, disassembly, root directories and
message banks. A masked linear sweep of whole modules (relocations, file-id and message-id
renumbering masked) found changes `engine_diff.py` misses: functions only other modules call,
switch jump tables, data tables, and literal changes inside functions it paired as identical.
Re-checked against the binaries:
- the VDP2 clear size (S3 0x0E00 at 1ST 0x060146E4, PD 0x1000 at 0x060146B8);
- the shadow attribute 9 (PD X005 0x0603EA96);
- X046's copy of the scene table.

**No camera or lighting change in these modules.** X006's camera transform is unchanged. **No
change to the save format.** Keep S3's X032: it also imports S1/S2 saves, which the PD dropped.

## Ask (possible general improvements; need an on-screen A/B check)

| Where (S3 / PD) | What | Notes |
|---|---|---|
| X011 0606B6A4, X017 06088060, X023 060787E4, X024 0028C060, X027 060787CC, X032 0608D874 | **Shared 208-byte routine:** creates a bitmap sprite in an X003 menu window (save-list faces, small menu bitmaps). S3 clears the object flags (+0x2E). The PD sets 0x4000, which X003's renderer (0x06038334–0x0603835A) treats as "redraw every pass" instead of "drawn once, skip while the window is static". | One instruction × 6 modules. Probably a display fix; compare the save-list faces |
| 1ST 060146C4 / 06014698 | **VDP2 plane clear** at 0x25E58000: 28 rows (0xE00 bytes) → 32 rows (0x1000), so lines 224–255 are cleared too. Called from X013, X014, X027, X044, X046 and X048. | One literal. First check that nothing else lives at 0x25E58E00–0x25E58FFF |
| X005 0603E2C8 | **Field actor shadow** hidden on map tile attribute 9 as well as 1 and 0xE. | Check which S3 tiles use attribute 9 |
| X006 06045B28 | **Map "BG" effect script** (map+0x20, 17-byte steps, writes 8 halfwords to SGL's VDP2 shadow at 0x060FFD10) now advances every frame, not only when state flags & 0x14. | Probably only visible when flag 0x14 is clear |
| 1ST 0601293C | **Music interrupts:** S3 ducks the music to volume 1 (command 0xF6) and can play an overlay track on sequence slot 1, then fades back (0xF7, 30-tick timer). The PD pauses and resumes the music instead. | Listen to both. S3 events may rely on duck plus overlay; don't port blindly |

## PD content (don't port)

| Where | What |
|---|---|
| 1ST data 0x06021680 | Music → sound-bank group table follows each disc's banks |
| X001 060F605C | Debug boot: S3's developer test party removed |
| X005 0603D964, data 0x06041824 | Field object type list and unit sprite-substitution table follow each disc's content (the PD drops S3's 0x7B–0x7F → 0x47 and adds its boss sprites) |
| X011 literal 06069032, X032 0608D3AA | Face-sheet offset follows the PD's FACE32D layout |
| X018 06088FE0 | Debug scene select: 169 scenes (S3) vs 30 (PD) |
| X032 (all changes) | `SF3_PREM_nn` save names via a mode byte (new exports 27/28); type 0xF332 entries labelled "PREMIUM"; the importer takes only cleared S3 saves; one face sheet (FACE32D) instead of one per scenario (FACE32A/B/C). S3 can also list and import S1/S2 saves (0xF310, 0xF321). |
| X033 0607807C, start table 0x0607D4E6 | New game: type 0xF331 → 0xF332, the PD's starting party and leader. **Starting levels lowered** (characters 4 and 6: 15 → 10; 0x18, 0x19, 0x1A, 0x1C, 0x1E: 17 → 10). Adds a start record for character 59 (Jane: class 0x6B, level 14, items 0x12B and 0x69, spell 0x3D); worth reading if she becomes recruitable. PD-only export 7 resets one character from the start table (could serve SF3X recruits). |
| X046 06040060, 06042D48 | Combat-scene test driver; a (b0,b1) → id table extended for the PD's spells |

## Notable

- **X046 holds a copy of the scene table** (0x060479B0, 168 rows of 16 bytes, all identical to
  X002's table at offset 0x57D0). Adding scenes means updating both copies, or redirecting both.
- **Still unknown:**
  - the SGL meaning of the 8 halfwords at 0x060FFD10;
  - what tile attribute 9 marks;
  - who calls X032 mode 8 and X033 export 7;
  - header bytes +0x101/+0x102 (the PD sets 1, S3 sets 3);
  - whether X046 export 0 can be reached outside debug mode.
