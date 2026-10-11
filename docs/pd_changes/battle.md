# Battle and game-state modules: S3 → PD changes (X002, X007, X008, X012, X013, X022)

Reviewed 11 Oct 2026 from the Ghidra decompiles, the instruction diffs, disassembly of both
discs' modules, literal searches over every module and scene file, and SF3Tools' resource
names. Re-checked against the binaries: the PD's CD-queue wait (X007 → 1ST 0x060120D8, which
counts busy slots in the 16-entry read queue at 0x06024400) and the poison clamp (X013).

**Record offsets** (character/unit record, 0xB0 bytes; `get_char_record` X002 0x0602A3F8):

| Offset | Field |
|---|---|
| +0x10 | max HP |
| +0x78 | class (party) or monster id (enemies) |
| +0x82 | current HP. X002 `hp_add` 0x0602C450 clamps it to 0..+0x10 |
| +0x97 | side byte (0 = player side) |
| +0x9A | status nibbles |
| +0xA3 | poison level |
| +0x51 | movement type (5/6 = flying) |

GS = `*0x0602A054`.

## Worth porting (fixes)

| Where (S3 / PD) | What | Notes |
|---|---|---|
| X013 060810B8 / 060810D8 | **Poison can push HP below 0 on S3.** The PD subtracts through `hp_add`, which clamps. | Verified |
| X007 0605A1D0 / 0605A164 | **Waits for the CD read queue at battle start** (1ST 0x060120D8) after the sprite preload, before more loads are queued. | Verified. Very likely the race behind SF3X's battle-start freeze |
| X007 0605A1D0 / 0605A164 | **Turn list stack buffer:** 78 → 128 halfwords (frame 0xA4 → 0x108). It holds the force list (≤ 60) + units in enemy slots (≤ 60) + end mark. | Port it bigger still: with SF3X's widened 0x06059B58 loop (party ids to 126) the worst case is 188, so use ≥ 189 entries |
| X007 0605A1D0 / 0605A164 | After the action menu is cancelled into map-cursor mode, the PD restores the unit's sprite (0x06054E14, X005 0x0603C948) and calls `battle_hud_face` again. On S3 the HUD can keep the last hovered unit's face. | The new `battle_hud_face` call also needs SF3X hook 5 (`x007_hud_face`) |
| X002 0602A958 | Lists player-side units in enemy slots (allied guests) for X007 command 0x61. The PD also requires current HP > 0, so dead guests are skipped. | Low risk |
| X013 0608443C / 0608445C, 06085D00 / 06085BBC | **Blizzard's secondary status 0x40** now goes through a shared check. Immunity widens from movement type 6 to 5 and 6 (flying). | Gameplay change: flyers stop getting the status. S3 already treats {5, 6} as flying elsewhere |

## Ask (needs a check in the game)

| Where | What |
|---|---|
| X013 0608030C (target check) | The combat snapshot sets X014's flag 0x0609D14A only for enemy targets (id > 127). This fixes a collision: party classes Grace P2 (0x56) and Uryudo P2 (0x6A) share ids with the Guardian Pillar and Titan. But for party targets the flag now stays 0. Check what X014 does with it. |
| X013 0608030C (party reset) | The PD clears record +0x9A for party units on every snapshot; S3 never does, so a modifier could persist. Likely a fix. |
| X013 06085458 / 060852DC | Spell 0x0D (Confuse; also Panic, Confusion 0x30 and Ink 0x39). S3 treats level 3–4 casts like level 1; the PD treats every level ≥ 1 alike. A fix if anything casts it above level 2. |
| X008 06059F24 (and the same 208-byte routine in X011, X017, X023, X024, X027) | Sprite object field +0x2E: S3 sets 0, the PD ORs in 0x4000. Meaning unknown; harmless in itself. |

## Don't port (PD content, or would break S3)

- **The PD reuses S3 monster ids for its bosses.** S3's villagers 0x49–0x4D, thieves 0x7B–0x7F,
  0x55 and 0xB9 are the PD's Kraken Leg/Arm, Dark Dragon, Iom, Zeon, Darksol, Abdark and Yasha.
  Every PD rule keyed on these ids is wrong on S3 data:
  - X012 0607337C: weapon range 1–2 for 0x49;
  - X013 0608030C: the boss list that sets +0x9A to 15.
  The PD's bosses need new ids in the merged game.
- **Ruins of the Wise rules** (battle number ≥ 110: X012 06075F88 deploy entries, 06076968 AI
  activation). The PD removed them because its battles use those numbers. Merged-campaign battles
  must be numbered so they don't hit them, or the test must be widened.
- **X002 0602BACC / 0602BAF0:** a zero test in the per-force variable get/set. It would silently
  disable force 1's variables on S3.
- **X002 0602CDC0:** S3's per-map overrides (9 maps, chosen by GS+0x101; table 0x06030264). The PD
  stubbed them out. Keep S3's.
- **Other S3 content to keep:**
  - **X002 0602B3D4 save import:** keep S3's story set-up after import. Julian, Gracia and Donhort
    go to force 3, and Edmund leaves if flag 0x81B is set. Both versions copy a fixed 60 (S3) or 59
    (PD) records, so ids 61–126 need SF3X's own handling.
  - **X007 06056698 per-force and per-tier battle music:** the PD replaced it with one track. The
    PD did **not** fix the "unpromoted characters play promoted music" bug. Fix it in S3's tier
    lookup.
  - **X013 06085010:** S3's Chant effect. The PD's version only plays a sound.
- **PD-only systems:**
  - X002 0602C6F8 (next-scene picker) and 0602C7E4 (start-up loop): the PD's menu flow and X032
    mode byte.
  - X002 0602D1D0: parameterised movie player. Only worth taking for a movie gallery.
  - X007 060594CC: X032 mode call.
  - X013 06085A18 / 06086838: the PD's spells 0x4C and others.
  - X022: the scene model-slot table cut from 3 slots to 2. Keep S3's 3.

## Notable

- **The PD's X002 has a different RAM layout.** The module is 0x92C bytes smaller (scene table
  170 → 31 entries; the map-override table removed), so game state sits 0x920 lower (flags
  0x06030FA0 → 0x06030680, records 0x06033BE0 → 0x060332C0). Any PD code ported to S3 must be
  re-pointed, never copied as bytes.
- **The "60 Character Limit" is not in these modules.** `force_member_list` (S3 0x0602A9AC, PD
  0x0602A9B8) is unchanged apart from moving.
- **Kraken Support/Slow bug:** the PD's +0x9A boss flag on Kraken Leg/Arm is a candidate cause
  (unconfirmed).
- **Not determined:**
  - what X014's flag 0x0609D14A means;
  - flag 0x4000 at object +0x2E;
  - GS+0x101 (values 1–4);
  - the ids in list 0x060871C8;
  - whether any S3 unit casts spell 0x0D above level 2 or uses Chant.
