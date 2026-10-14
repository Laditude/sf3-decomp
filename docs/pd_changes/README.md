# Premium Disc changes: what to bring into the S3-based campaign

Status 11 Oct 2026. Every function the PD changed was reviewed in three groups:
- [X014.md](X014.md): combat scenes;
- [battle.md](battle.md): X002, X007, X008, X012, X013, X022;
- [misc.md](misc.md): 1ST, X001, X005, X006, X011, X018, X032, X033, X046.

The key claims in each were re-checked against the binaries. Most PD changes exist for PD
content: Battle Mode, Special Battles, its bosses reusing S3's villager and thief monster ids,
the gallery and `SF3_PREM` saves. Those are not ported.

## Recommended: port (bug fixes)

Status 12 Oct: 1, 2, 3 and 5 are in SF3X build 13 (3 as caps on both lists written into the buffer, 5 as part of build 11's guest-list hook); 4 is still to do.

| # | Fix | Module |
|---|---|---|
| 1 | Battle start waits for the CD read queue after the sprite preload (likely the root of SF3X's battle-start freeze) | X007 |
| 2 | Poison damage can no longer push HP below 0 | X013 |
| 3 | Battle turn-list buffer enlarged (S3 78, PD 128; we need ≥ 189 for SF3X ids) | X007 |
| 4 | HUD face and unit sprite restored after cancelling into map-cursor mode | X007 |
| 5 | Dead allied guests left out of the guest unit list | X002 |

## The owner to decide

| # | Change | Module | Recommendation |
|---|---|---|---|
| 6 | Blizzard's secondary status no longer hits movement-type-5 flyers (type 6 already immune) | X013 | **Ported, SF3X build 52** |
| 7 | Thanatos's combat animation: PD version (EFFECT.BIN slot 69) or S3's (slot 22) | X014 | **Done, build 52** (`tools/fixes/build_fixes.py` thanatos_pd, from the player's PD disc) |
| 8 | Per-battle colour tint for combat scenes (dead code on the PD itself; we key it on our battles) | X014 | Port as a new feature, with our own table |
| 9 | Big-boss camera and placement (affects S3's Bulzome and Dark Kraken) | X014 | Compare on screen first |
| 10 | Menu bitmaps redrawn every pass (flag 0x4000) | X011 + 5 others | A/B on screen |
| 11 | VDP2 plane clear 28 → 32 rows | 1ST | **Ported, SF3X build 62** (one literal, `build_sf3x.py`): rows 28–31 of the plane held zeros in all 13 field, battle and combat states checked, so nothing else lives there |
| 12 | Field shadows also hidden on tile attribute 9 | X005 | A/B on screen |
| 13 | Map "BG" effect script advances every frame | X006 | A/B on screen |
| 14 | Party status modifier reset at each combat snapshot | X013 | **Ported, SF3X build 52** (cart/battle.c x013_snapshot) |
| 15 | Spell 0x0D (Confuse/Panic/Ink) at levels 3–4 treated as level ≥ 1 | X013 | **Ported, SF3X build 52** (no unit casts it above level 2 yet) |
| 16 | Combat flag set only for enemy targets (fixes a class/monster id collision) | X013 | **Done, SF3X build 42** (the boss-rule fix: id test first) |
| 17 | Music interrupts: S3 ducks music and plays an overlay; the PD pauses and resumes | 1ST | Keep S3 unless listening shows otherwise |
| 18 | PD starting levels lowered (15/17 → 10) | X033 | Not for the campaign (S3 data) |

## Not found

- **No camera change** in any module's code. If the PD's camera looks different, it's in the PD's
  maps or battle data.
- **No lighting change that applies to S3 content.** The S1 lighting patch only brings S1 up to
  S2/S3.
- **No change to the save format.**

## Coverage

`engine_diff.py` misses data tables, switch jump tables, functions only other modules call, and
literal changes inside paired functions. The misc review used a masked linear sweep to catch
those. Still to sweep the same way: the modules engine_diff called renumbering-only (X003, X004,
X009, X015–X017, X019, X021, X023–X025, X027, X031, X035, X039, X045, X048, X049) and the
battle modules' data tables.
