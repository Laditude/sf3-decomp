# Engineering log

Development choices made without the user (the user's decisions are in `DECISIONS.md`): what was chosen, why, and the
commit. Newest first. Agents add an entry for any choice another developer would need to know about.

- **15 Dec 2026 (dbg8, branch debug-on-r7): the debug menu's room without the cartridge.** The owner's Definitive set with
  the Tweak Retail debug mode left X003 200 bytes over (dbg7_fit). The menu's dispatch (352 bytes of `x003_debug_menu`) left
  X003: X018's export 3 (pick 2) runs the menu and X018's own tools; 1ST's HELPER `s1st_debug_menu` (0x06018330, 216 bytes
  compiled, in `sl_cmd85`'s dead tail) runs Sav and Lod, which load X032 over X018. Chosen over: a new module (owner rule:
  Tweaks don't get modules); the cartridge code block (the Tweak would then need a cartridge; it is already the arrangement
  with CART_CODE); X018 alone (X032 overwrites it, 0x06088000-0x06090754); X039 (resident, but its all-in-one room is the HQ
  selling's: hqs9 is 78 bytes over). Only with the Tweak: with it off 1ST, X003, X018 and X039 compile to the same objects as
  main (dbg8 objcmp). X003 with the Tweak is 8 bytes bigger than without, so its spare is the Tweak-off build's less 8;
  the 200-byte headroom the lead asked for can't come from the debug code alone.
- **15 Dec 2026 (r6sync): sync_run plays the line cuts by default; one_room_play reads the room menu's cursor.** Every
  Synchronology run since 13 Dec stopped at switch 2 (S1_MEETING: next line 0x9b0, mark 0, flag 0x432 clear) because it was
  started with no `--event` steps: the guide forced the move 43 -> 6 at control in West Saraband, so X1SARA3's cell-2 event
  (`f_0605E17C`), where the cut's code is, never ran (the third time after the 26 Nov nightly and the 30 Nov sy8_proof). The
  game and the table agree; the same image passes with the steps. `emu/sync_run.py` now takes `DEFAULT_EVENTS` (the 53-switch
  table's steps, each with its switch; a `--from` run after switch N takes the later ones) when given no `--event`
  (`--no-default-events`: none), and a cut switch that fails after a forced move says the scene's event never ran;
  `tools/nightly.py` passes no list of its own. `emu/one_room_play.py`: since bf162d4b the room's menu starts on Continue when
  any save is in the memory and the fixed press order opened Load in s2imp / q3imp; `menu_cursor` reads the chosen icon (X032's
  file menu record 0x0609F860: the chosen icon's sprite scale pulses, the others stay 0xFFFF) and `menu_choose` presses until
  the cursor is on the wanted icon.

- **10 Dec 2026 (builder-notes-1): catalog and page moves from the owner's play notes (rows 1, 2, 4-6, 8, 23, 24, 26, 27, 40, 29).** Core is **System**, with a new top section **Features** (Quality of life and Menu) that keeps their old default and lock state: a folder flag `optional_core` (catalog.lock_state) gives Core's "optional" meaning without Core's lock, and an item flag `unlocked` keeps Leaders Speak optional inside the locked Unification. Item ids did not change, only the folder (the category) of the moved items. `OPT_TURN_STRIP_ANIM` is gone: the strip's pulse and flash are part of `OPT_TURN_ORDER_STRIP` (x007.c, x039.c, turn_strip.h: the TS fields are always there). Rename characters is the Characters tab; its item is hidden and the plan turns it on once a name is set. Menu Smart Target lost `default_off` (+16 bytes of X012 in the default builds).
- **4 Dec 2026 (wcr): Weapon Colours' data out of X014; fitchecks that see generated headers.** The 4.2 KB of data took X014's room and a real build stopped at S2's stage lists, which no fitcheck saw (no weapon_colours_gen.h there, and no relink reservation for the lists). `fitcheck.gen_headers` now writes the generated headers with the builder's own steps (x14t 7271dcaa); the relink reserves 640 bytes at X014's end in every build but the Standalones (x14t da9ad6a8); the data is X039's (`x039_wc_head` pin 0x060C0584 + three free-placed sections), X014 keeps the hook. Turk is found by character id 57. Handover Work/runs/agents/2026-12-04_wcr_handover.md.
- **4 Dec 2026 (wcol2): Weapon Colours phase 1b and 2: own data section, S1 items by registry id, textures and Turk's anchor tinted in VRAM.** The owner refused tying Weapon Colours to the battle tint list for a technical reason: the data is now `HELPER(0x06096E0C)` (its own section, no requirement). S1's own items are 0x12C-0x137 in every banks build but the colour file has SF3X's 0x1D0-0x1DB: mapped at table-writing time (`weapon_colours.game_id`). Phase 2 (the owner's 1 Dec "every weapon type"): the weapon's own textures are tinted by role in VDP1's VRAM at x014_model_step state 8 (per texel, `_tint`'s rule in integers; a texture the body draws too stays: the hook cannot copy it), and Turk's anchor by the body list records 15, 17, 36 at his model numbers 916 / 920. Cost and data in ENGINE_NOTES "Weapon colours"; look choices not made by the owner are the handover's questions.
- **4 Dec 2026 (weapon-colours): per-item weapon colours as a hook in X014, data generated at build time.** The owner asked for the coloured weapon models as a QoL mod; phase 1 recolours the weapon part's flat polygon colour words after the model loads (x014_model_step state 8, weapon_colours.h), no disc read. Choices: (1) the role table is keyed by a hash of the weapon record's own data, not by model id: the same bytes on S3, the Premium Disc and the ports, no bank dependence, roles built from the player's discs (never committed); (2) the item table holds only what an item has (blade, guard, grip + a mask for the optional colours, palette indices): 1.2 KB for 213 items; (3) the hash is FNV-1a (libgcc's logical shift by 27 is not in the hybrid's provided helpers); (4) in section `.orig.0x06096DCC` after the tint rows, so the switch needs BATTLE_TINTS. Tests: tools/builder/test_weapon_colours.py (the C's row decode against weaponcolour.colour_of for every item and role), emu/weapon_colours_test.py (the compiled hook on a real battle state). Handover Work/runs/agents/2026-12-04_wcol_handover.md.
- **4 Dec 2026 (sy34): the Synchronology's store merge is a keep-scene detour on S3's move 30 -> 150, merging into Julian's purse first.** The original S3 has no merge (one purse); the owner's story point (after Medion's fall, before control in Remotest) is X1BTL327's exit to X1LEMON. A detour transition with entry 0xFFFF (`BANK_TR_KEEP`) and `BANK_STORE_MERGE_ALL` (a few instructions in `bank_transition`, table key `merges`) does it with no scene C change; the base store (force 3) only decides what stays behind on an overflow (open question in the handover). Also "Sync." in X032's save details (SY3). `Work/runs/agents/2026-12-04_sy34_handover.md`.
- **4 Dec 2026 (x3p): X003 "finds no free part" with Retail debug mode is X003's room, not a packer reach limit.** Measured (a debug dump of `layout_fit_`'s inputs, S1, WIDE_MONSTER_IDS + retail-debug-mode, main 26a7d875): X003's region holds 15,400 bytes for the 83 functions still to place after the pins (788 bytes pinned, the items' text hole 1,544). The 500-byte head function 06036B40 is resident (no file overwrites its slot) and only the 496 bytes 06036E10-06037000 are free for it: every other free part (the 6,080-byte 06038E44-0603A604 and the rest) is overwritten by X009 (0x06037000), so a resident function cannot go there. The error line quoted the first, best-fit pass; the second pass (overlay-only functions into the most specific parts first, O178) places the resident functions and ends at the real limit: the relaxation's sizes grow with every layout pass (functions that moved apart lose bsr: 15,300 -> 15,348 -> 15,368 -> 15,396 bytes to place against 15,400, and 16,152 at the fixed point even in the original's order) and the last functions find only pieces of 2-8 bytes. With xs2 (EXTENDED_SPECIALS + debug) it is 15,324 against 15,324. Past the file's end 0x0603B64C lie X003's windows, pool and tables, so no extension (EXT) is possible. `relink_modules.layout_fit` now tries two more deterministic orders after the old two (most constrained functions first into the lowest part, then 40 seeded shuffles; only after a failure, so every build that worked is unchanged) and the error says how many bytes were to place against the free bytes. Neither case fits yet: X003's code has to shrink (capacity for all its sections 16,188 against 16,152 at the best layout's fixed point, no packing is that tight) or the debug menu has to move out (x003_debug_menu, 632 bytes). Handover `Work/runs/agents/2026-12-04_x3p_handover.md`.
- **2 Dec 2026 (upkeep-1202): nightly checks and the guide for the 1-2 Dec merges.** `tools/nightly.py`: `fast` gains test_upkeep_items (new: catalog entries, OPT_ names, each template's planned switches of the 14 items), test_framework, test_scene_reread_skip, test_rename_names, test_retail_debug_sync, tools/disc/test_layout.py, tools/data/test_pd_art.py; new steps `mods` (fixbatch_test difficulty_always / garosh / friendship / reserves with golden baselines, new_attack_targeting_test, restored_friends_test, compile-only builds of COMBAT_FADE_PCT=50, ENEMY_STATUS, COMBAT_FAST_LOAD, SCENE_REREAD_SKIP) and `fit_opt` (fitcheck with the three switches no template turns on, in the three pre-merge forms). Not covered: FIX_PD_YASHA_RULE (needs a relinked image X013). `emu/restored_friends_test.py` takes RFR_OUT. BUILDER_GUIDE: a section for the 1-2 Dec items. Handover `Work/runs/agents/2026-12-02_upkeep_handover.md`.
- **3 Dec 2026 (hidden-hp): Hidden HP hides sides 1-5 only, and X011's readout does not pack with WIDE_MONSTER_IDS.** An enemy = record side 1-5 (not 'any side but 0' as ENEMY_STATUS's hook had it: that hid allies and guests, against the decision). The status windows hide through values over the existing ??? limit (snapshot sets 32,767) so little code is added; the MP pair still needs two strings and pushes x011_readout from 600 to 640 bytes with the Bestiary's switch on (slot 608): options in the item's x-open. Branch hidden-hp.
- **3 Dec 2026 (show-high-hp): Show High HP only moves the ??? limit (599 -> 9,999), not the windows' widths.** The status windows, the combat HUD and the summary already print 4 characters per number (`x003_number_str` gives digits + 1), so only the page's HP pair and the summary's maximums got new x positions (`hp_display.h`). The HP gauge is left as it is (phase 2: the four new band colours need entries the colour table and the palette do not have measured). Branch show-high-hp.
- **3 Dec 2026 (show-high-hp-gauge, hg2): the gauge colours as the owner listed them (round 84 HP2).** Bands from 1-99 up: yellow, green, blue, pink, brown (today's 0-4, unchanged), orange (500s), purple, teal, white, grey (900s, today's band 5 colours; also over 999). CRAM 19-22 and 24-31 now hold orange / purple / teal / white; x011_gauge_colors and x015_side_sprites map bands 5-8 to indices 0x40-0x4B and band 9 to the original 0x3C. Off identical; emu/hp_gauge_test.py ALL PASS.
- **3 Dec 2026 (show-high-hp-gauge): the gauge bands 6-9 and the over-999 look under SHOW_HIGH_HP.** Four new bands (pink, blue, green, yellow) per 100 HP up to 999, the full gauge above in an old band (`HPD_OVER_999_GREY`, one line), 12 new colours in CRAM 19-22 and 24-31 (measured free in battle states), X011 x011_status / x011_snapshot / x011_gauge_colors, X015 scene_start / gauge_start / HP_* / side_sprites / gauge_draw; off: X011 and X015 byte-identical to main. `emu/hp_gauge_test.py` (SYNTHETIC HP on a real battle state). Measured: today's band 5 (also above 599) is grey-blue, not brown. docs/ENGINE_NOTES.md "Show High HP: the gauge".
- **2 Dec 2026 (wide-ids-fixes): review B's 14 findings fixed in the shared C.** Unit planes follow record movers (`decomp/include/wide_units.h`: carry-over, su_carry / su_import, New Game, load, bank_new_game, monster_init, scratch record = element 127), the scenes' churches, equip-if-promoted tests, raise costs and class names use CLS_*, battle 329 and X046 write the monster type with MON_SET_ID, the PD's spell lists leave out wide slots, X023's list fallback is bounded (docs/WIDE_IDS.md section 9). Also found: F320's `pc_*_unit_copy` calls had src and dst swapped. Saturn objects identical with every switch off (modules, banks.c, bprep.c, scene files); narrow_lint allowlist: the fixed entries removed, the rest with reasons.
- **2 Dec 2026 (bpfu): BP21 film frame map.** `_BPREP.BIN` table: `film_first`, `film_len`, `film_map[40]` (locks max 28 -> 20); `tools/builder/data/bprep_film_picks.csv` (optional; exported from the filled sheet by `tools/decomp/bprep_film_sheet.py`) picks a frame per battle id, default the id modulo the count. Template `Work/incoming/bp21_film_frames_template.xlsx`; BP20 comparison in `Work/reference/battle_prep_fmv/compare/`.
- **2 Dec 2026 (load-layout): S2's battle scenes' files beside the modules (`layout.ORDER_ALL_NEAR`, `layout.S2_NEAR`).** The loadbase study (`Work/runs/agents/2026-12-01_loadbase.md`, row 6): S2's battle start was +0.9 s over the original (seeks 2,638 against 1,757 ms): its scenes' files sat 120k sectors from the modules. The files of the 39 scene rows with a battle id (script, text, map, sprite sheet: 115 extents, 8,675 sectors with the K file) are now moved (not copied: no disc space, no byte changes) between the films and VOICEEG.DAT, 13k sectors in front of the modules (`banks_build.s2_near_names` reads the rows from S2's bank file; `BANKS_NEAR=0` or `--no-zones` = the 30 Nov order). Chosen on a seek simulator over the loadbase read logs (`Work/tmp/loadlay/run/lsim.py`, 12 candidate places and 9 type orders): before 1ST.BIN it was 126 ms better for S2 but cost S3's two VOICE.DAT reads a combat 21 ms each; before VOICEEG.DAT S3 is unchanged except the boot (+0.13 s of seeks, once). Row 5 (boot) has no layout part: the four extra reads are the layer's own (ENGINE_NOTES "Boot reads of the all-in-one"). Handover `Work/runs/agents/2026-12-02_loadlayout_handover.md`.
- **1 Dec 2026 (enemy-status): `OPT_ENEMY_STATUS`, an enemy's in-depth status pages (A / C from its summary).** The user's 13 Nov decision (item sheet): enemies and bosses keep the usual summary and get the pages a member has, current values, three tabs, a portrait only when the summary has one. X017 only (`x017_unit_pages`, `x017_status_page`, `x017_page_input`, `x017_page_part`, `x017_page_head`, `x017_page_class`; ES_FLAG 0x0608D899). A crash a monster's page showed (X013 export 7 does not write its out array above id 59) fixed by zeroing it first. The RESISTANCE_ICONS helper moves to 0x06089340 with the switch on (status_page's tail is used). Hooks for Hidden Stats and Hidden HP (and Enemy Friendship) are single `#if`s on switches that do not exist yet. Catalog `core/quality-of-life/enemy-status.json` (that folder is the optional Core: on by default, not locked), preset definitive.txt. Proof: Work/runs/agents/2026-12-01_enemystatus_handover.md (`est_` jobs).
- **1 Dec 2026 (core-pd): `PD_PORTRAITS`, `FIX_SPRITES`, `JANE_PD_DATA` (Core, locked on; no C).** The user's "Jane's data should be included, yes" and the 14 Nov portrait decision. All three are build steps over the player's own discs (`tools/data/pd_art.py`; the all-in-one through `banks_build.py pd_art_files`, the Scenario 3 recipe through `recipes.py pd_art_step`, which hands `decomp_image.py` the new `--bigger NAME=PATH` for a file of another size); nothing from a disc is in the repository. The portraits are found by comparing the discs' face streams at build time, not from a list: Synbios, Dantares, Irene, Julian, Medion, Campbell, Edmund, Jane (the item's old text named three, the patcher's list seven without Campbell). Menu faces are reduced to 8-24 colours a picture so the FACE32 files stay in their sectors. Jane's data was already in the Premium Disc Standalone by `pd_base.py` (30 Nov); the item marks it with a switch (the recipes refuse a mod without one) and the checks are `pd_base.py make`'s. Eldar's final tier was compared with Zero's and Fynnding's: nothing wrong, nothing changed (ENGINE_NOTES). Test: `tools/data/test_pd_art.py`. Handover: Work/runs/agents/2026-12-01_corepd_handover.md.
- **2 Dec 2026 (combat-exit-cpu): `OPT_COMBAT_FAST_LOAD` also covers X006's map init after a combat.** `x006_gouraud_build` (corner points read only where the shade cache lacks them, one write per colour) and `x006_asin_dot` (the integer root in line): the same bytes and shade calls in the same order, half the instructions (3.59M -> 1.86M on S3's map), about 4 of the exit's 28 map-init V-blanks. Proof: funcdiff on two real maps and random modes (ENGINE_NOTES 'Combat exit: COMBAT_FAST_LOAD, the map init'), `cex_` jobs (Work/runs/agents/2026-12-02_cexit_handover.md).
- **2 Dec 2026 (combat-entry-cpu): `OPT_COMBAT_FAST_LOAD`, second part: the combat scene set-up's CPU time.** `sgl_recip_table` (13,483 of 16,382 divisions replaced by a carried remainder, exact), `fs_cpu_copy` (four words a pass), `s1st_tex_alloc`'s occupied-run walk (four entries a test) and `s1st_decompress`'s back references (offset 1 read once, else long reads) under the same switch, same bytes out. Estimated 3-4 V a combat entry; proof queued (`cen_` jobs): Work/runs/agents/2026-12-02_centry_handover.md.
- **1 Dec 2026 (combat-fast): `OPT_COMBAT_FAST_LOAD`, X013's three frame waits in the dark before the combat scene left out.** From the entryprof candidates (#3). The first version also skipped the reciprocal table rebuild (X014) and queued the exit's map load before the frame-buffer restore; the runs showed no gain from the reorder and the table skip rests on a sampled check, so both were removed (the user's coordinator, 1 Dec). Catalog `core/quality-of-life/combat-fast-load.json` (on by default, the player can switch it off), preset definitive.txt. Proof: Work/runs/agents/2026-12-01_combatfast_handover.md (`cfl_`, `cfl2_` jobs).
- **1 Dec 2026 (new-attack-targeting, phase 1): `OPT_NEW_ATTACK_TARGETING`, Artillery ranges 4 and 5.** The user's 23 Nov Framework item (catalog core/framework/new-attack-targetting, still planned: Cleave and Pierce wait for the plan's questions Q1-Q8). Built only what is pure reach: X012's diamond table gets radii 4 (41) and 5 (61) as plain |dx|+|dy| diamonds ("chequered", without radius 3's four extra diagonal corners); table bytes live in HELPER functions in the dead tails of x012_collect and x012_list_spell_targets (no data sections in the hybrid linker); heights extend 38 + 9 (R - distance). Editor: the range descriptions on the item and spell sheets (tools/data/items.py, spells.py, DATA_TABLES.md) say 4-5 need the item. Off: X012 identical. Proof and jobs (`nat_`): Work/runs/agents/2026-12-01_natgt_handover.md; plan Work/runs/agents/2026-12-01_natgt_plan.md.
- **1 Dec 2026 (combat-fade): `OPT_COMBAT_FADE_PCT`, the four combat fades at 50-100 % of their length.** The user's LT1 choice (Tweak, builder setting `length` p50..p100, catalog tweaks/ease-of-use/combat-fade-length, available). X007 x007_battle (entry fade-out 30, exit fade-out 20 with a floor of 8), X014 x014_scene (entry fade-in 20), X007 x007_map_return (exit fade-in 20, a second parameter only with the switch on). Off or 100: modules identical to main. Proof and numbers: Work/runs/agents/2026-12-01_combatfade_handover.md (`cfd_` jobs).
- **30 Nov 2026 (s2-identity): S2's spells, specials and classes matched by id (O179).** `data/registry/s2_identity.json` (ids only, made by `tools/data/s2_identity.py` from a translated-trio merge) seeds `merge.py`'s id maps for S2 like `s1_identity.json` does for S1, so the original Japanese S2 no longer gets rows of its own and the originals' `--check` passes the specials block; the translated merge is byte-identical.
- **30 Nov 2026 (wide-ids-0): the wide-id foundation.** `decomp/include/wide_ids.h` (`WIDE_SEL(KIND, orig, wide)`: the original expression on the Saturn), `OPT_WIDE_ITEMS|SPELLS|CLASSES|CHARS|BATTLES|FACES|SHOPS` (default 0, `#error` without PLATFORM_PC in options.h), sidecar windows `PC_IDX_*` at 0x23000000+n*0x100000, `docs/WIDE_IDS.md`; ENGINE_NOTES request 47 correction (size word 0x06010158 bounds the polygon records). Choices: one 1 MB window a kind, eight 128 KB u16 planes each; 0x24000000-0x24EFFFFF kept for the PC-size tables. No Saturn byte changes.
- **30 Nov 2026 (stha-levels): StHA's songs play at StHA's own level (120), read from its code.** DECISIONS rounds 58-59 (ST1: per-song levels matched to StHA's). `tools/music/stha.py` no longer sets 100: `stha_levels()` reads StHA's 1ST.BIN, the id map at 0x0601F5A8 (group = MUSICnn.MDT, then id/song pairs) and the volume byte table at 0x0601F66C that the music pump (0x06015E9C-0x06015F1C) copies into the music level, and `song_volume()` gives each converted song its (MDT, song) level; a song with no readable level takes 120 and is listed in report.txt. Result: StHA's table holds 120 for all 53 ids, and a jingle is played at a hard-coded 120 (`mov #120,r5` at 0x06015B94), so every song is 120 and the user's optional flat-120 choice would be the identical file: not offered (nothing to compare by ear). Also fixed a syntax error from a0e9c57f (an apostrophe in 'Unbroken Music's' made stha.py unimportable, so the music step of every build with the StHA disc failed). Dev check: StHA selects its effect bank once, at start-up (bank 0), no song or scene selects bank 1. ENGINE_NOTES "StHA's music levels". Treble and sample rate unchanged (ST2).
- **30 Nov 2026 (pcr40b): the S1 port from the original discs (PCR40 B), `build.py definitive --check` (SF3PC request 43), and the data-only stop on the US S1 (request 44).**
  *Request 44's cause was not the data-only path: it was item ids.* `items.item_map` (tools/port/items.py) decides which of S1's 256 items are "new" (get ids 0x1D0 up, rows of their own) by comparing the source's item NAMES with S3's. The translated S1 names items as the translated S3 does (12 new: Gladius, Dark Rapier, Pulsar Bow, the bound Elbesem Orb, Negate Cane, Spark Blade, the six ruin maps), so `banks_build.ITEM_REMAP` (0x1D0+k -> 0x12C+k, 12 + 6 entries) and `BANK_ITEM_S1` assume exactly that. The original US S1 names 100 items its own way ("Booty Sword" for Small Katana ...): against the translated S3 it made 102 new items (ruin map 0xEA -> 0x22F, not 0x1D7), against the original JP S3 241. In a normal build X1BTL107 is relinked, the C's constant covers its site and `link_scenes` skips the check (`os.sep + 'relink'`), so the image built: but the other ports' item words (treasure rows, X019 drops, shops, the characters' gear) carried ids ITEM_REMAP maps wrongly (0x1D0 "Booty Sword" became 0x12C Gladius) or not at all (0x1DC-0x235). The data-only run has no relink, takes the packed stand-in and the kept-site check finds 0x22F: it was right. Fix: tools/port/item_remap.json (ids only: S1 `0x43 -> 0x1D0 ...`, S2 `0xE9 -> 0x1E0 ...`, made by the name rule on the translated discs, the same 12 and 6) read by `items.pinned_remap` and used by `item_map` first, so the ids don't depend on the discs' language (the same idea as request 42's data/registry/s1_identity.json for the merged tables). Output on the translated discs is unchanged (the table is what the name rule gave there).
  *PCR40 B (O171).* The S1 port from the three originals stopped at "ported bank too big" (X5ASPI_2 65,960 bytes of x5lib.X5_RAM_LIMIT 64 KB). port_scenes.py: (1) the original S3's bank is Japanese and carries its whole kanji table (781 glyphs); `x5port.merge_kanji(strings, [t] * n)` re-indexes the codes to the glyphs the bank's strings still use (a translated S3 has none, nothing changes); X5ASPI_2 fits, X5BAKAIN, X5MAROIN, X5MARO_1, X5SEGAL stay 108-572 bytes over. (2) `shrink_shared` blanks (string `[0]`, ids stay) the shared strings S1 cannot read, group by group, only for a bank still over: today the 169 names X018's debug scene select reads at 0x2B3 + scene-table row (S3 ids 0x2B3-0x35B: OPMOVIE ... TESTRYUTA). The scan: a 16-bit `mov.w @(disp,PC)` pool word or 32-bit `mov.l` literal equal to 0x2B3 in all 205 S3 modules and scene files is in X018 only (the others with that value in the range are sizes and coordinates; X1A_RM01's 0x2B3 is an object id), and the ids a scene file of the scenario uses (`m`, the shared-range map) are kept. The four banks end 0.7-1.2 KB under 64 KB. The item groups (S3 items 256-299) and the monsters 142-210 were measured as not needed and are not taken. X003's own item text (the first stop of the owner's install): 1,600 of 1,696 bytes on the US S1, 1,400 on the originals, 1,544 on the translated.
  *`--check`.* tools/builder/checkrun.py (the `build.py TEMPLATE --check [--with-port]` path, Definitive templates): the plan's problems, the drives' room (`space_check`), X003's item text (tools/decomp/banks_check.py runs banks_build.item_text_table, 1-2 s), then the tables the specials block reads: `tools/data/extract.py --tables items,specials,special_effects,special_chance,effect_types,character_classes,characters,classes,spells,weapon_types` (new option; the merge of those is byte-identical to the full run's for items, specials, special_effects, character_classes, characters, classes: 8 s against 6 minutes) and `specials_block.py`, request 42's stop. Cached work folder (workdisc.existing): its tables are read instead and its port counts as passed (port_scenes stops at the first bank over 64 KB, map_check and sprite_check stop the port). Not made without the port, and said so: the ported text banks' 64 KB, the maps and sprites, the directory table's room (`--with-port` makes the port, about ten minutes, kept for the build). Never made here: the engine's rooms (fitcheck, the relink) and the image's size. Timed: 8-10 s on the translated, original and US-S1 sets after the first disc identification (about 100 s the first time a disc is seen: the builder's SHA-1 of each image, cached in the builder's data folder).
  *Found by it, not fixed:* the three original discs stop the specials block (O179: S2 and S3 specials matched by name, the Japanese discs name them unlike the translations).
- **30 Nov 2026 (s1-sync-start): the Synchronology's S1 opening skips the overworld flyover.** DECISIONS rounds 57 and 59, S1O1. Read on the Synchronology image (screenshots every 20-25 frames of 38.1): the chapter card over black, then X1OP101's `f_0605E074` flies the camera over the overworld to the floating city and ends in a white fade, then X1OP102 opens on the Republic district at street level with the actors walking (and goes on to the masked monk, the flower girl, Masqurin and Grace). The overworld part is therefore the whole of `f_0605E074`'s picture, which the all-in-one's S1 campaign already skipped (round 54); the change removes its `!bank_sync_on()` guard, so both builds skip it and the card stays. Choices made without the user: (1) no partial cut inside `f_0605E074` (nothing of it shows the district); (2) the all-in-one's S1 campaign and the Synchronology now start at the same frame, X1OP102's first (the district flyover), not at the monk's approach, which the user's round 54 asked for and which would need a second cut inside X1OP102: raised with the user in the handover. ENGINE_NOTES "What S1's opening shows, and where the Synchronology's starts".
- **30 Nov 2026 (rd1, O178): Retail debug mode in the whole Definitive: X003's room.** `build.py definitive --enable retail-debug-mode` stopped at X003 ("06036DB0 (216 bytes) finds no free part: 4,852 bytes left in 10 parts, the largest 4,300"). That was not a packer bug: the 4,300-byte part (and the others after 0x06037000) are overwritten by X009 (`hybrid.S3_FILES`), and X003's head functions (0x06036800-0x06037000, resident) may only go where no file overwrites; only 28 bytes of that were left. Measured with a debug print in `layout_fit` (relaxed layout 2): the 87 functions need 96 bytes more than the free parts hold (7 left, 72 free), the kept debug menu (`x003_debug_menu`, 632 bytes) being the whole difference to the 612 bytes spare of the stripped build. Two changes: (1) `banks_build.item_text_hole()`: the hole kept for the items' text (X003 `HOLE`) is the text's own length (1,544 bytes with the translated S1, 1,600 with the original US S1) instead of the fixed 1,696 (`ITEM_TEXT_ROOM`, still the limit and the fallback when the banks can't be read), giving 96-152 bytes of code room after it; `put_in_region` still checks that the bytes are free (nops), so a longer text stops the `banks` step. (2) `relink_modules.layout_fit`: when a function finds no free part it lays the module out again with each function put first into the parts whose set of overwriting files is the most specific (`specific=True`), so an overlay-only function does not take a resident part by best fit; used only after the old placement failed (every layout that worked is unchanged). Result: X003 relinks with 80 bytes free. X007's 6 bytes (image build 30,006 of 30,000, the fit check 94 spare): the fit check's all-in-one runs without `--sync`, the image build is the Synchronology's (layer 15,584 bytes against 15,272, X032 and X039 also unpackable); check with `fitcheck ALL --enable retail-debug-mode --sync`.
- **30 Nov 2026 (rd1, O178): Retail debug mode in the whole Definitive: X003's room.** `build.py definitive --enable retail-debug-mode` stopped at X003 ("06036DB0 (216 bytes) finds no free part: 4,852 bytes left in 10 parts, the largest 4,300"). That was not a packer bug: the 4,300-byte part (and the others after 0x06037000) are overwritten by X009 (`hybrid.S3_FILES`), and X003's head functions (0x06036800-0x06037000, resident) may only go where no file overwrites; only 28 bytes of that were left. Measured with a debug print in `layout_fit` (relaxed layout 2): the 87 functions need 96 bytes more than the free parts hold (7 left, 72 free), the kept debug menu (`x003_debug_menu`, 632 bytes) being the whole difference to the 612 bytes spare of the stripped build. Two changes: (1) `banks_build.item_text_hole()`: the hole kept for the items' text (X003 `HOLE`) is the text's own length (1,544 bytes with the translated S1, 1,600 with the original US S1) instead of the fixed 1,696 (`ITEM_TEXT_ROOM`, still the limit and the fallback when the banks can't be read), giving 96-152 bytes of code room after it; `put_in_region` still checks that the bytes are free (nops), so a longer text stops the `banks` step. (2) `relink_modules.layout_fit`: when a function finds no free part it lays the module out again with each function put first into the parts whose set of overwriting files is the most specific (`specific=True`), so an overlay-only function does not take a resident part by best fit; used only after the old placement failed (every layout that worked is unchanged). Result: X003 relinks with 80 bytes free. X007's 6 bytes (image build 30,006 of 30,000, the fit check 94 spare): the fit check's all-in-one runs without `--sync`, the image build is the Synchronology's (layer 15,584 bytes against 15,272, X032 and X039 also unpackable); check with `fitcheck ALL --enable retail-debug-mode --sync`. Fix (option A): `banks_build.S1_X007_ROOM` 2,176 -> 2,168 (S1's battle blob measured at exactly 2,168 bytes with transplant.build, so 8 bytes were reserved for nothing): X007's code may end at 0x0605BB88; the 6 bytes over become 2 spare. Without Retail debug mode the Synchronology fit check passes (X007 fits).
- **28 Nov 2026 (s1-opening-1): S1's opening in the all-in-one starts in Saraband.** DECISIONS round 54. `f_0605E074` in `decomp/s1/scenes/x1op101.c` (scene 38.1) ends right after its set-up when `OPT_CAMPAIGN_SELECT` is on and `bank_sync_on()` is off, so the campaign chosen in the one Gabriel's room fades into scene 39 (the masked monk and the flower girl). Choices made without the user: (1) the branch keeps everything 38 sets up for 39 and 40 (music, next scene 0x27.1 and its files, camera fields, `CAMH(0)` = 0xDC40 where the approach's loops leave it, fade length 30, sight setting, leader sprite) and skips only pictures, waits and the white fade; (2) no new switch (the Standalone and disc builds do not define `OPT_CAMPAIGN_SELECT`; the Synchronology keeps the approach via `bank_sync_on`), which is the user's question S1O1. Checks: `emu/one_room_play.py` cases `s1open` (power-on to control in scene 40, snapshots) and `compare`. ENGINE_NOTES "S1's opening in the all-in-one Definitive starts in Saraband".
- **30 Nov 2026 (bank-load-once): a new game reads the bank's block once, not twice.** The audit's item 1 (Work/runs/agents/2026-11-30_audit.md): S1's and the Synchronology's new game spent 144-148 V-blanks in `bank_load_block`, the switches-off aio 87. Traced: `bank_enter`'s switch loads the block, then `bank_new_game` (non-keep path) loads the same bank again. A `bank_fresh` marker (b + 1 after a successful load, cleared by any load, by `bank_scene_request` before the portal's switch and by `bank_after_load`) lets `bank_new_game` skip it only right after that switch; a same-bank new game still loads (keeps `bank_stale`). Saves about 1.4 s at each new game. Fix 2 (the directory table baked into the bank file) waits for the disc-zones merge. Details: ENGINE_NOTES "Bank block read once at a new game".

- **30 Nov 2026 (disc-zones): per-scenario disc zones in the all-in-one (DECISIONS round 58 LD1).** `layout.ORDER_ALL_ZONES` (`basemb`, each scenario's
  modules in front of its data), `tools/disc/zones.py` + `space_share.write` (the scenario's directory and copies of the hot small files in front of its
  scene data, the scenario's records naming the copies, S3's root untouched), `zone_hot.py` / `zone_hot.json` (file names only, from read logs).
  Choices: (1) a module whose table entries the passes rewrite is not copied (the proof counts a table's entries once per module extent), and
  files over 300 sectors are not copied; (2) `collect(copies=True)` lets two banks name one file by two extents with equal bytes (a shared
  module's sheet ids resolve through each bank's directory); (3) the hot list keeps names found in the scenario's directory under the base disc's
  names (the root names the same extent), not the scenario's own files. Tested on a copy of the 29 Nov image with `space_share.py --zones`: S1 40
  files / 1,399 sectors, S2 37 / 1,208, the proof reads all 4,177 records equal. Not changed: file bytes, record sizes and ids. Off: `--no-zones`.
  Handover `Work/runs/agents/2026-11-30_zones_handover.md`.
- **29 Nov 2026 (load-time-1 / load2): slow loads on the all-in-one are seek time, the relink is not the cause; the layout's third order.**
  The user's reports (loads take longer, notably after S1 battle 1; the music stops; "only started after everything was relinked").
  Measured with the loadtime CD-log core on the test build 2026-11-28c, the switch-off all-in-one, the S1 Standalone, the original
  disc and the 23 Nov images (before the relink and the layout step): after a battle's victory the same 12 reads and 545 sectors
  load on every image (original 11 / 536); the black screen lasts 7.4 s on the all-in-one, 5.6 s on the S1 Standalone, 5.3 s on the
  original disc, and the difference is the seeks (2.84 / 1.30 / 1.09 s: S1's modules and data at FAD 227k-255k against the base's sound,
  combat models and modules at 77k-127k). The relink moved no module's size, added no read, no wait (frames beside reads and seeks are
  1.2-1.4 s on every image); the 23 Nov all-in-one was slower than the current one in every opening transition. The music's stop at a
  scene change is the engine's own (fade 0xfb, stop 0xfe, the field song loaded at the new scene's start; the same ~1 s of silence on the
  original disc); it lasts as long as the loads before the song's read. Change: `layout.ORDER_ALL` third order (`basem`: the port's
  modules, banks and _CAMPSEL right after the base's module run) and `space_share.dirs_anchor` (the root and bank directories there
  too), `test_layout.py` follows. Not changed: the files' bytes, records, ids. Measured in the emulator on the test build re-laid by
  the builder's plan (relayout2): boot seeks 5.26 -> 3.95 s, S1's first scene 11.1 -> 9.9 s dark (seeks 4.35 -> 3.20 s). Simulated seek time on the read logs: victory window
  3.3 -> 2.7 s, b1 run 12.7 -> 9.9, opening 24.4 -> 20.6, sync run 56.3 -> 50.1, S3 39.1 -> 39.2 (one window +372 ms). Options not taken
  (report questions): per-scenario zones with hot copies of the base's small files named in the scenario's directory (b1 6.1 s, sync
  41 s), keeping the music across loads, the O85 re-reads. Report `Work/runs/agents/2026-11-29_load2.md`.
- **28 Nov 2026 (one-room-intro): the one Gabriel's room.** DECISIONS round 52 IN1-IN8: one room (S3's X1DREAM) for every campaign
  of the all-in-one, Begin opens the Campaign select after the menu, the campaign's own opening plays in the same room. Choices made
  without the user, each from the user's answers: (1) the confirm lock is 60 frames (X003's pause code 4, `x003_expand`), fixed; (2) S2's
  import is a copy of its `f_0605F84C` in S3's file using S3's own kind 1 table (equal rows on both discs), not S3's `f_06060584`
  (which also clears flag bytes 0x180-0x1B8); (3) `bank_new_game` keeps the carried records 0-19 and force nibbles 0-9 when the room
  imported (byte 0x060FC441), since the portal's new game would clear them and run the bank's X033 over them; (4) the Synchronology
  offers no earlier-game import (it starts from nothing) and uses S2's told / name / farewell lines with `{0010}` for Medion's name;
  (5) S1's and S2's room lines are appended to S3's X5DREAM by a build step reading the player's discs (`tools/text/room_lines.py`;
  ids 0x9CE-0x9FF; the csv holds ids only); (6) every name-entry sequence keeps S3's units 0, 0x14, 7. Report
  `Work/runs/agents/2026-11-28_intro1.md`; ENGINE_NOTES "The one Gabriel's room".
- **28 Nov 2026 (emu-speed-1): the emulator harness, measured, and its safe speedups (about 3 %).** cProfile of a story run
  (20,000 frames) and a sweep row (12,000) put 95-97 % of the wall clock inside Beetle's `retro_run` (the emulation thread; the
  VDP2 render thread adds about half a core of CPU on top, so a run costs 1.4-1.5 cores for 1 slot) and 3-5 % in Python. The
  change is therefore small, and it is all in `emu/libretro_host.py` plus one probe in `emu/alldrive.py`: (1) the work RAM block
  is mapped once (`Host._map`; its pointer is the core's static array, the same after a state load, dropped by `load_game`) and
  `read` / `r16` / `r32` index it (an even halfword is the stored little-endian word as it is, a word is two of them; blocks
  go through `array.byteswap`) instead of a `string_at`, two slice assignments and a slice a call; (2) `Host.frame` is a
  property: the picture is copied out of the core's surface only when somebody reads it, and before a state load (the one
  call that can change the surface without a `retro_run`), where the old `_video` copied 0.3-1.3 MB every frame; (3) the core
  is told it may hand over input as a bitmask (`GET_INPUT_BITMASKS`, env 51) so it asks for one value a pad and poll, not
  one a button (52 Python callbacks a frame before); it reads the same bits (`input_update_with_bitmasks`, input.cpp),
  and the final states of a 4,000-frame run were byte-identical; (4) `alldrive.strip_seen` counts the tan / black pixels once
  per row instead of 22 x 4 calls of `near()` per column (half the time; the same answers on 400 synthetic frames with
  tint, noise and missing pixels). Rejected: polling the scene / message words less often (a check that could miss a
  one-frame event), a cheaper `master_pc` (the serialised state is the only PC source the core gives), frame skipping, a
  native no-op for the poll callback (0.05 %). Proof: story run (30,000 frames of Standalone S1), 3 sweep rows (7, 10, 16) and
  `sync_run.py --until 1` before / after: every file (md, logs, screenshots, states) byte-identical except the real-time
  clock the core copies from the host at power-on (4 bytes of an end state, the `.smpc`; two baseline cold boots differ the
  same way). Report: `Work/runs/agents/2026-11-28_emuspeed.md`. Not done, needs the user: a faster core build (PGO,
  `-march`), the one lever that is not 3 %.
- **26 Nov 2026 (round39-volume): Quiet Walcuray's five volumes (round 39, "a)").** QUIET_WALCURAY stays 1 + the setting's index, now quarters (1 0 %, 2 25 %, 3 50 %, 4 75 %, 5 100 %), so the item on at 100 % is 5 and the page's default is the switch less 1 as before; options.h refuses a value past 5, so a stale "QUIET_WALCURAY=4"-style plan from the tenths era (4 was 30 %, now 75 %) can only build within range: the Definitive preset and the catalog default moved together (3, "50"). The levels are rounded as the tenths were (20 log10(100 / v) / 0.375): 95, 111, 120 (1ST WQ_STEPS, config_page.h CFG_LEVELS). A save or SF3GLOBAL written by an older build holds a level byte that may not be one of the five: the page shows the default for it (x018_cfg_open's level search finds none) and 1ST plays that level until the row is changed (no release had the old values). The builder's and the page's 0 is "0 %" (the user's 0/25/50/75/100), not "Mute". Built on branch options1 (its page 3 holds the row), so it merges after options1.
- **26 Nov 2026 (round39-leaders): Leaders Speak after a Yes/No (round 39, "a)").** Three of Synbios's silences (S1 X5BTL115 0x86F, X5TWN108 0x84F / 0x85C) follow a Yes/No whose answer S2 reads back as a flag (0x42A, 0x420, 0x421) to pick one of two Synbios lines. The silent line itself takes the Yes line (an ordinary fill row), and the No line is a new message appended to the port's bank at its next id (a "no" row with port_id), which the scene C shows for a No by setting the message counter 0x06023B04 before Synbios's say and the next original id after it (`if (OPT(LEADERS_SPEAK))`; X1BTL115 sets 0x9A6 itself on that path). Why appended and fixed in the C rather than two new messages or a table: the counter indexes the bank densely, so a new line can only go past the end, and the C must name it. The step therefore always appends the No lines when the switch is on (the silent line's copy when no disc gives the words, so the C's id always holds a line) and stops the build when the bank's next id is not port_id (another step appending to the same bank first, or a port with another count). The answer is taken as the S1 code takes it (X1BTL115: x022_ask_yes_no 0; X1TWN108: the answer 1 / flag 0x421 set), so the line said agrees with the flag S2 reads later. PC (SF3PC): LEADERS_SPEAK is a run-time flag there, so a PC build that can turn it on must carry the appended No lines in those banks whatever the build's default (they are never shown with it off). LEADERS_SPEAK left catalog.py BUILD_STEP_SWITCHES (the C tests it now).
- **26 Nov 2026 (qol-shop): Items retain value, the four guest controls, the haggle item removed (round 37).** (1) The sell
  share is the valued switch `SELL_RETURN`, the % a sale pays (80-100), not the % lost: 0 is the original's 3/4, and the
  builder's default 25 maps to 0 (`setting_switches`), so the item on at its default builds the original bytes. `SELL_PAID`
  rounds down as the original (75 % of a u16 price equals the original's `* 3 >> 2`). Only X023's three sites change; X027's
  copy of the item window keeps its unreachable mode-1 branch (blacksmith callers pass 0 and 4). (2) The guests are found by
  side and legacy monster id (`MON_LEGACY`, record +0x78) plus the bank test (`BANK_BATTLE_S2` for the S2 side-6 trio,
  `!BANK_BATTLE_S1S2` for Melinda, whose 0x76 is the Masked Monk in S1/S2), not by battle id or unit number: the unit
  numbers differ per battle (Domaric 0x93, 0x95, 0x9B, 0x99 in 223-226) and battle ids move with per-bank numbering. The
  test sits in `x007_battle`'s control test as an `if` on a constant (`GUEST_CONTROL_ANY`, an always-inline helper), so
  switches off compile to the original; a status that takes control away still does. Nothing else is needed for "control
  only": X013 gives monsters no EXP, x007_player_turn already refuses Give/Equip above id 59 and Give lists receivers up to
  127. (3) The mod exception is a manifest field, `guest_characters: {guest: engine id}` (catalog.py `GUEST_CHARACTERS`;
  the Royal Guards have none), turned by the builder into `GUEST_CHAR_<GUEST>=id+1` only while that guest's control item is
  on; the engine then gives that character to the player even with the AI flag a side-0 guest slot sets (S2's battle 223
  clears it for Zero by script; a player mod has no code). Its record gives EXP, levels and items, all kept. The engine
  id is a plain number until the stable mod ids (PC request 8) exist; placing the character in the guest's slot and the
  scene's guest-unit checks stay the mod's data (a 0x5B slot takes no monster number, so later units would renumber).
  (4) The example player mod `Work/builder/mods/cheaper-shops` (the player's folder, not the repo) is back to "Cheaper
  shops (example)" (price table scaled, default 100, range 50-150, category Mods): it no longer stands for Items retain
  value. (5) Proofs: `emu/sell_return_test.py` (sh2emu on the user's b10 state3: the three X023 sites, off / 100 / 80) and
  `emu/guest_control_play.py` (Beetle: the user's real S2 battle saves continued as they are, or a row requested from a field
  for S3); `tools/builder/test_guest_characters.py` (SYNTHETIC manifests).

- **26 Nov 2026 (p13d): the all-in-one's disc order keeps S3's files in the base order (P13, O85, O98).**
  - **Why**: the first all-in-one order put S1's and S2's data between S3's scene files and its modules, so S3's scenes on
    the all-in-one got slower (Gabriel's room +1.5 s). The requirement (the coordinator, for the user: any slowdown is bad):
    no transition slower than before the layout step. A Standalone (`ORDER_ONE`) is unchanged (its plan is the same).
  - **How it was chosen**: a seek simulator on the CD-log read logs (`Work/tmp/p13d`: h.py, ev.py; Beetle's formula from
    cdb.cpp, exact to 0.1 ms on every logged seek; build_disc.lay_out's extents reproduced for all 2,357 extents), each
    candidate order against the 25 Nov images' per-transition seek times: the all-in-one's story run, its sync run and the S3
    Standalone's run mapped onto it. Only orders that keep the base block contiguous (nothing between S3's files) pass; the
    port's pieces and type blocks were then searched (layout.py's comment). The cost: S1/S2 scene starts on the all-in-one
    keep about half of the first order's gain.
  - **Measured without a rebuild**: `Work/tmp/p13d/relayout.py` re-lays a built image with the worktree's plan (the build's
    own extents, every file read back, the directory sectors rebuilt) so the same content is compared; boot check and the
    report's story run on it ran at idle priority (the queue starved 1-core jobs). The analyze2 window starts at the
    luminance plateau before the fade, which moved by 19 frames with the faster boot (the scripted press waits longer on the
    title): the fade-to-picture time is the number to compare (`Work/tmp/p13d/cmp_runs2.py`).
  - **O98's cause**: the copies build sees the owner's Earth icon tile in Work/reference/user_art, the from-disc build did
    not: fromdisc_proof passes it as SF3_EARTH_TILE (as the builder's setting does). The BANK_DIR_HIGH 1ST's relink scan reads
    WORK/decomp_build/S3/scenes, another developer-Work input (left open in O98: a relink change).

- **26 Nov 2026 (shared1): story runs, own start states and the battle sweep on the all-in-one.**
  - **Why the sweep couldn't start there.** The all-in-one opens its Campaign select in S3's Gabriel's room with the cursor
    on Scenario 1. `story_run.py`'s confirm taps took Scenario 1 whatever the scenario, so `own_start.py`'s S3 run went
    into S1's opening (scene 497, then 38-40) and never reached battle 301 (space-1). Also `scene_rows` named S3's rows from
    the last directory record of each id: the all-in-one's S1/S2 subdirectories repeat the ids, so the rows were named
    `S2/...`, no story battle was found, and forced moves had nothing to go to.
  - **The fix (tools only).** `story_run --campsel auto|on|off`. auto reads the image's build record
    (`image_has.campaign_select`). In Gabriel's room the run holds its own buttons until `campsel_nav` has moved the
    cursor (S1 0, S2 1, S3 2 DOWN from Scenario 1, on both the Definitive's and the Synchronology's list) and chosen; the
    choice byte 0x060FC440 must be 0x10 + bank. Then S3 runs as `--vanilla` and S1/S2 as `--standalone`; the Standalone
    "first scene" rule skips the portal (0x1C0+). `scene_rows` takes the root's record of an id, as `Texts` already did.
  - **own_start.py --scenario s1|s2.** The field after that scenario's first battle, in its bank. S1's story run walks
    Saraband's rooms past 45,000 frames without a battle, so there it takes the new game's last field.
  - **emu/s1_voice_play.py** (space-2's open "emulator voice check"). From such an S1 field it requests X1S_RM02's egg
    room (row 49, entry 4) and talks to the targets (npc_visit) until X039 opens a file. It checks that the GFS handle
    names the image's S1 voice file, that the room's clip table reads the S1 disc's clips byte for byte, that the clip
    plays for about its length (22,050 Hz, not 44.1 kHz as SCENARIO_BANKS said), and that the field idles again.
  - **nightly.py:** opt-in all-in-one steps:
    - `img_aio` / `img_aio_nosync`: `build.py definitive --force`. The template's plan has the Synchronology
      (`chronological-cut`) on, so the builder's default all-in-one carries it; `_nosync` turns it off.
    - `story_aio[_nosync]_s1..s3`, `sync_aio` (`sync_run.py`, 300,000 frames), `all_build_aio` (own start, no build),
      `all_aio_0..2`.
    - `all_report` compares the aio rows with the off rows. With no off rows of its own date it copies the latest earlier
      date's: the switch-off build is ident's, byte for byte.
    - They are not in the default queue: two more 7-slot builds and six long runs.
  - Proof on space-2's all-in-one (`Work/tmp/space2/proof/img_aio`): list choices 0x10 / 0x11 / 0x12; S3's new game at
    43.4 with 29 story battles; battle 0x51 reached; own start state 7,600 frames after 43.5; alldrive rows 4 and 30 from
    it (`--request`, 3,000 frames each, no crash); the nightly's `all_report`, `story_aio_s3` and `sync_aio` steps on a
    throwaway date.

- **26 Nov 2026 (unbroken): Unbroken Music and Continues through battle (UNBROKEN_MUSIC, UNBROKEN_MUSIC_BATTLE).** The
  user's behaviour (rounds 37-38, DECISIONS.md); the means are ours:
  - **Pause, not "restart at the bar".** The map's song stays on song player 0, paused by the driver's command 03 (its
    record and channel records, sequence position included, untouched while paused); the combat song plays on player 1
    (the jingle / overlay player), priority 3 and its table volume as on player 0. At the end command 04 lets player 0 go
    from level 1 faded up with command 05 rate 1, as 0xF1 fades a song in. So the song resumes exactly where it stopped,
    better than the accepted fallback.
  - **The fallback became a reload.** A combat song outside group 0, bank 4 and the loaded group (S1/S2 monsters' 0x01 /
    0x03 without Unpromoted Audio's bank 4; Unoma's 0x38) still reads its SEQ into bank 3 (and TON) as the original does;
    at UM_END the map's group (and TON) are read back to the same addresses and player 0 goes on from that load's
    callback: its pointers point at the same bytes again. The CD reads are the original's (its 0xF9 reads the map's group
    back the same way). Only when the map's id is listed in the group loaded at UM_BEGIN is the group read back.
  - **Signalling through the music queue.** X007 queues UM_BEGIN / UM_END / UM_OVER (0xEE / 0xEF / 0xED, ids no table
    lists), so they reach the pump in order with the scene's other requests; the custom-song ids (tools/music/custom.py,
    stha.py, editor/audio_api.py) now end at 0xEC. The pump's state (2 words) is in sound RAM 0xA4F0-0xA4F3, the
    driver's area-list room below P12's bank 4 (zero in every state, read by nothing: P12's scan), so the start-up's
    clear resets it and no work-RAM register row is taken.
  - **Callbacks by number.** The two load callbacks go through `s1st_song_start` (FN(0x06012814)) with a marker in the
    argument's top byte (0 in every original load), not a C function pointer cast to u32 (SF3PC is 64-bit).
  - **UM_OVER** (the post-combat hook ended the battle): the map's song is stopped and the combat song plays on until
    the next music request, as the original's combat song does; the next request (or a jingle) ends it.
  - **During the scene:** 0x00 (a monster's silent turn, X014's level-up) holds player 0 and stops player 1; 0xF0 /
    0xF2 / 0xF3 work on player 1 (the original's on the combat song); a jingle's end doesn't let player 0 go; 0xF9 is
    UM_END. The component drops every music id and 0xF2 / 0xF3 and stops player 1 only on 0x00; a jingle still holds the
    map's song while it plays (the engine's rule for jingles everywhere).
  - **The Volume setting** has no effect (the user kept it "even if redundant"); its help text says so, the question
    of what it should adjust is O101, and CFG_MUSIC_VOLUME (+0xF7 high nibble) stays reserved. Continues in towns stays
    planned.
  - **Proof:** fitcheck S1 S2 ALL --off --ident: all FIT, spare bytes as before (X045 8 / 172, X001 188, X035 288, X003 868 /
    1,796), 35 switches-off modules equal the nightly baseline; ALL's 1ST 6,948 bytes free (8,188 before), X007 3,082. Beetle,
    the all-in-one with the Synchronology (Work/tmp/unbroken img_base / img_comp, the sync run to S2B1's end): 5 of 5 combat
    scenes resumed the map's song from its held stream pointer, faded in; Unpromoted Audio's bank-4 theme played on player 1;
    the CD path (SYNTHETIC, bank 4 emptied) read the map's group back and resumed 92 frames later; the component kept the map's
    song running at level 100 with no combat song (ENGINE_NOTES "Unbroken Music"). Level-up, UM_OVER: a host model of the C.

- **26 Nov 2026 (P13, branch p13-layout): the disc layout step.** `tools/disc/layout.py` + `build_disc.py --layout` (banks_build, decomp_image, the builder's S3 recipe pass it): every extent gets
  a role and the track is re-ordered (S1/S2 Standalone: pre, tail, core, scenes, core2, S3; all-in-one: pre, S3, S2, S1,
  core2, core, tail; no S1/S2 files: the base order). Sectors move by XOR with a code from 24 header-bit basis codes
  (EDC/ECC are linear), 9 us a sector. SCENARIO_BANKS 16.8 has the measured numbers.
- Proof: from-disc and `copies` S2 Standalone built through the queue (p13_s2_copies / p13_s2_disc2): Track 2 identical, same
  1,509 names; 1,425 files byte-identical, the 83 `_2T02BB..` scene files and 1ST.BIN (its file table) differ because the
  `copies` run read a Work/port/S2 that other work had changed meanwhile (the 25 Nov c2 `copies` image has those 83 files
  equal to this from-disc image; its only other differences are 10 files with code changes since: 1ST, X003, X039 ...).
  The all-in-one `copies` build was refused by the O80 stale-cache gate (Work/port/S1bank newer than the branch's tools): not
  repeated, the from-disc all-in-one built, booted and ran. Boot checks (scene 43 after 1,050-1,080 frames, no cartridge) pass on
  S2 copies, S2 from-disc and the all-in-one.
- Queue: the first four proof jobs died at once (exit 0xC0000142, right after the desktop crash) and were re-added; the
  reservation fix (f267ae11) did get p13_s2_copies to start, but the next 7-slot builds queued ahead of the re-added jobs took
  another 6 hours. The sync_run script needs an all-in-one with the Synchronology; the template 'definitive' has none, so its
  loadtime was a story run of the plain all-in-one (S1's chapter 1).
- **26 Nov 2026 (options1): the options pages, phase 1.** The user's 24 Nov layout in X018 (CONFIG_PAGE; ENGINE_NOTES "The
  options pages, phase 1"). Choices: (1) one row table and one generic page loop replace the original's menu and the second
  page (with CONFIG_PAGE; without it the original's code byte for byte): 4 bytes a row (place, last, default, field kind),
  the original's effects keyed by the row's place; (2) a row per item and switch (MENU_* in options.h; page 3's rows keep
  their items' switches), so a row whose item isn't built is not compiled in; (3) the new rows' values in event flag bytes
  0x38-0x3A (flags 0x1C0-0x1D7, O68's fall-back; the game state has no byte left), each the value + 1 with 0 the default as
  the second page's; Message Speed's Instant and Sound Channel's Mute stay values of the original's bytes (+0xFC 4, +0xFD 2)
  and are offered only with their own items (their readers come first); (4) SF3GLOBAL carries the three bytes in its spare
  +17-+19 (format 2 kept): `sg_apply` (X039, 44 bytes of room) puts them in the flags, and the Campaign select's
  `options_run` copies them into the resident copy before SG_WRITE because `sg_prep`'s pinned slot is full; (5) no variable
  shifts in the C (the SH-2 has none; GCC's `__ashlsi3` isn't linked): loops and a multiply; (6) the catalog's Core > Menu
  (round 33) holds an item per row: the original's rows available and on by default (Core, unlocked), the new rows planned
  and off by default until their effects are built (phases 2-3), the page-3 items moved there with their defaults
  (pd-battle-tints, a Tweak until now, stays off by default); (7) the in-game words moved from `game.config2.*` to
  `game.options.*` (`config_text.ITEMS` lists every row); the help lines the user gave none for (Tint Strength, Battle Map
  Sounds, Difficulty) and the three titles are placeholders. Commit: options1 (see Work/runs/agents/2026-11-26_options1.md).

- **26 Nov 2026 (space-2): S1's voice file trimmed and the unread S1/S2 sprite sets cut, two more parts of the disc-writer step.** `tools/disc/space_share.py` (SCENARIO_BANKS.md 16.7). (1) S1's `_SF0145.DAT` keeps the 155 sectors of the nine clips its five scenes' tables name (the tables rewritten; 4.27 MiB), on the all-in-one and, as `only=('voice',)`, in the S1 Standalone's `image`. (2) 27 `.CHP` sets that no table, scene loader literal or scene sprite table can reach (S1's CBE00-CBE23 but CBE15, CBP00, CBP07, CBW07; S2's CBW20; 3.9 MiB) become a 2,048-byte file (records and ids stay). Choices: (a) a census inside the step that stops the build, not a one-off analysis: `voice_census` (literal layout, one -1 caller, voice function a literal in five files only, found in all of Track 1) and `unused_sets` (`loader_sites` decodes the layer's loader calls from banks_map.h, `scene_rows` finds the scene tables). (b) S2's own CBF/CBP (58 files) stay: the S2 town scenes' own tables read them (the review had no table for them). (c) S1's CBE15 stays for port-3 (`SPRITE_KEEP`); other new readers of S1/S2 sets must be added to the census (a loader call with a literal, a scene table or an X007/X022/X008 row is found by itself; any other kind of reader is not). (d) a cut set keeps one sector, not a placeholder file, so no record or id changes. (e) In the S1 Standalone the same sliding also drops the 3,549 sectors of holes the older image has between files (no read changes; 11.2 MiB less in all there).
- **26 Nov 2026 (space-1): the all-in-one's sprite sheets kept once, a fixed disc-writer step.** `tools/disc/space_share.py`
  runs last in `banks_build.py image_all` (the all-in-one only), rebuilding every sprite-sheet file the engine reads through
  its tables (X007/X022/X008 rows, X007's HUD-figure table, S1's X008 field parts) with each read range once, S3's
  ENEMY.CHP and S1's build of it as one file, then sliding the later sectors down. 12.6 MiB on the 25 Nov image
  (SCENARIO_BANKS.md 16.6). Choices: (1) a file is rebuilt only when every record naming it has an id a table reads it by;
  ranges no table reads stay; ENEMYS/ENEMYS2 and S2's copies are never touched (read by turns at one offset; S2's scenes
  load them by id). (2) Layout by sliding, not by build_disc's compact() (which fills holes from the track's end and would
  move S1's files into S3's region): no distance between two files grows. (3) The load-time rule ("any increase is
  bad") checked by replaying the all-in-one's CD log on the new layout (954 seeks: none slower); the replay is why S2's
  own figure file stays apart (+25 to +106 ms per S2 monster turn in S3's place) and why the records-only pass B (files
  inside another, 0.99 MiB) is off. (4) Moved sectors' header, EDC and ECC come from the codes' linearity (three 2,352-byte
  XORs from 3 x 256 precomputed deltas, checked against `build_sector` on a sample every run): 38 us a sector, so the step
  adds about a minute to the build, not five. (5) The step proves every table entry and every other file reads the same
  bytes, or stops the build. Not done (the user's to decide, the report's questions): the party packs' animation pool (a
  seek per pooled combat animation, ENGINE_NOTES "1ST's read stream"), S1's voice clips (no file id per clip), S1/S2's
  unread own sprite sets (no reader census yet).
- **25 Nov 2026 (leaders-speak): Leaders Speak, a build-time text step (P9, DECISIONS round 35).** `tools/text/leaders_speak.py`.
  Choices: (1) The table `data/text/leaders_speak.csv` holds message ids only (target scenario, disc bank, disc id; source
  scenario, bank, id; lower-priority versions; status fill / doubtful); the text is read at build time from the player's
  discs (x5lib.DISCS, SF3_DISCS in the builder), so a different translation still works and none is in the repo. The
  build checks the target is silent in the build's text and the source spoken and in the same script (a Japanese source
  never fills an English bank). (2) The alignment is automatic from the screenplay workbooks (`analyse`, plain python for
  openpyxl), certain only between matched lines, or beside one when both versions name the hero and the other version
  leaves none of his lines out there; a source the other version's scene C picks by a flag (an indented assignment of the
  message counter 0x06023B04) or a target right after a workbook Choice row is doubtful: three S1 lines (X5BTL115 0x86F,
  X5TWN108 0x84F, 0x85C) where S2 shows one of two Synbios lines by the flag S1's Yes/No sets. Two pairs are confirmed by
  hand (`MANUAL`: the meeting's last two, speakers from X1SAR_W's code as the syncopen agent read them). (3) The priority
  S3 > S2 > S1 (> PD, unranked) picks S3's X5Z_AS for the ending's lines (S3 shows the Aspia moat meeting with both
  heroes speaking). (4) The port's message id is measured, not assumed: the dialogue's shift (S1 +0x135, S2 +0x9A field /
  +0x9F battle) is the one that makes most lines around the targets equal to the disc bank's, names masked. (5) The filled
  message keeps the target's closing code (0x02 / 0x1E: the scene's say call expects it) and the source's name heading
  ("{fmt}{Name}:{lay}": the source's speaker's first line in the scene, as in the target's version), the target's when it
  has one; names go through charmap.name_codes as the port's (port_scenes.SOURCES' names bank and map). (6) The step runs
  after the item text step, within `item_text.place_limit` (the directory table's place: 0xB400 when every bank fits it,
  as S1's do, else 0xB800), dropping its last fills and reporting each when a bank would pass it; with the switch off it
  reads nothing. Switch LEADERS_SPEAK: options.h (no C tests it) and catalog.py BUILD_STEP_SWITCHES. On by default (round 36:
  "On by default. None where the silence is meant.": only silences another version fills at the same place change).
  Also `item_text.py` NOSPACE (round 35: "No space everywhere."): no space before a value's sign in every description
  ("Atk +5" -> "Atk+5", "{0104} +10" -> "{0104}+10"), and its `check` lists the other items' widths: S3's 231 weapons and
  69 other items all within 300 px in modes 1 and 2.
- **26 Nov 2026 (pc-compat-2): the six remaining stc/ldc sr sites.** sf3.h gained `SF3_SR_GET_MEM` (stc, "memory": lib_scn04 845,
  lib_scnpipe 3615 and 3666), `SF3_SR_SET_T` (ldc, "memory" and "t": x032 and pd/x032's x032_sr_set) and `SF3_SR_SET_PLAIN`
  (ldc, no clobber: 1st.c's s1st_slave_sr). Saturn: the exact old asm (objects of x032, pd/x032, 1st and lib_scn04 byte-equal,
  lib_scnpipe's preprocessed text equal, fitcheck ident); PLATFORM_PC: the same `sf3_pc_sr_get/set` calls. The only SH asm
  with sr left is 1st.c's s1st_dsp_irq (a whole interrupt-entry asm block, KEEPR0). Also checked: S1 X1TANIDA's helper
  0x0601F56E is not a shift in S1's own 1ST (it is mid-function; the scene was built against a different 1ST, S1's
  ___ashiftrt_r4_9 is at 0x0601F876); `>> 9` stays, from the +0x1FF bias (signed /512) and the 512-step loop.
- **25 Nov 2026 (pc-compat): OPT() and the PLATFORM_PC alternatives (the PC session's request, Work/sf3pc/).** `OPT(X)`
  in options.h is `(OPT_##X)` on the Saturn and `(sf3_opt_##X)` under PLATFORM_PC (options.h already gave every switch a
  0 or a value, so nothing needed defining; X013's `if (OPT_FIX_EXP_TIERS)` became `if (OPT(FIX_EXP_TIERS))` as the
  demonstration). The stc/ldc sr sites became `SF3_SR_GET/SET` in sf3.h (18 files; 6 sites with other clobbers stay:
  x032 and pd/x032's `ldc` with "t", 1st.c 613's `ldc` with no memory clobber, lib_scn04 / lib_scnpipe's `stc` with
  "memory": a macro with the same constraints would be needed to keep their bytes). Choices: the S1 X1TANIDA helper at
  0x0601F56E is taken as `>> 9` (its caller adds 0x1FF first; no counterpart to check); e31/e34's r13 and e02's trapa
  go through `SF3_CALLER_R13` / `SF3_TRAPA` (the platform supplies the value / the stop); x012's PC member-turn path
  uses a zeroed local record buffer where the Saturn path reads the original's stale stack. Proof: preprocessed text of
  all 30 changed C files equal to main's (two token-only differences: `(0)` for `0`, `"trapa #" "9"`), the object code
  of every module file that compiles alone equal, EFFECT blocks 2, 31 and 34 rebuilt equal, fitcheck ident (see the
  report Work/runs/agents/2026-11-25_pccompat.md).
- **25 Nov 2026 (sync-opening): the Synchronology's opening from the user's replan.** `tools/sync/switch_table.py` reads
  the replan (`Work/incoming/playtest_2026-11-25/opening_replan.tsv`, `--replan`) in place of the chrono sheet's steps and
  hand-overs up to "Medion enters Dusty" (it checks that the replan's last steps are the sheet's, and its battle steps
  against the workbook's Battle rows); `--chrono-opening` writes the old table byte for byte. The user's TSV is read
  where it was delivered, not copied into the repo. Choices: a hand-over with no Destination number takes the next
  step's scenario (">Synbios exits Saraband Bridge>", noted in the listing); a hand-over inside a scene becomes the
  scene end after it, as phase 1 does elsewhere (the meeting: S1 43 -> 6; the generals' conversation: its three
  hand-overs one switch at 56 -> 49.12, the replan's S2 step between them listed as folded into that stretch); the
  replan's Join Lvl / Force Limit columns are carried into the listing only. `emu/sync_run.py` gained `--cards` (each
  chapter title card identified from VDP1 memory against every disc's STTL1.SPR, with a screenshot) and `--event
  BANK:SCENE:cell|exit:N` (the scene's own step-on event or exit written to the leader's region words when the player has
  control, so the game's own cutscene and exit lead to a switch instead of the guide's forced move; SYNTHETIC steps,
  logged as such).

- **25 Nov 2026 (x018room, O83): X018's room for the options pages.** Two changes, chosen over moving the menu's data to a
  resident place (1ST, X002 and X003 are the tightest modules; text there costs every scene) or the debug tools to an
  overlay of their own (a new disc file in four directory layouts and a loader in X003, the tightest module, for room only
  debug builds need). (1) `x018.c`: with STRIP_DEBUG the debug menu's Flg, Prm, Itm and Scn (exports 1, 3, 4, 5) are empty
  functions, as `x003_debug_menu`, their only caller, already is: every Definitive build without the Tweak Retail debug
  mode gets 3,128 bytes (S1 / S2 601 -> 3,701 free, S3 and the all-in-one 513 -> 3,613) and keeps X018's file size; the
  sound test stays (the options open it with 0x060214D1). (2) `relink_modules.EXT`: an extension of a module's code region
  past its file and BSS, used only when the region alone holds no layout (every build that laid out before is unchanged).
  X018's is 0x0608AEC0-0x0608C000 (4,416 bytes, the file at most 16 KB): every loader of X018 loads it over X017, X014 or
  X032, which reach 0x0608E998 at least and are loaded back after it (x008_field; x007_map_look, whose loop loads X017
  there too; campsel.c), and Beetle's write-watch core showed nothing running, reading, DMA-reading or writing
  0x0608AEC0-0x0608E998 while X018 is loaded in the user's field, battle-map and debug-menu states (`emu/x018_ext_watch.py`).
  The all-in-one with the retail debug mode uses it (a 14,060-byte X018, 4,437 bytes free in all). Consumers of the relink
  manifest count the extension (`ext`, `ext_code`, `orig_size`; fitcheck's spare, codespace's room and used, banks_build's
  relaxation line, shrink_levers); decomp_image.py takes a grown module; `fitcheck --enable ITEM` checks with catalog items on.
  The extension's bytes are not watched in other contexts: a new loader of X018 (another overlay it is loaded over) must
  cover 0x0608C000 and be loaded back after, or the extension rechecked.
- **25 Nov 2026 (jobq-2): the queue reaps, watches and stamps.** tools/jobq.py rewritten around five failures: (1) a runner
  checks every loop that each 'running' job's pid is alive (with its process creation time: a reused pid is not the job); a dead
  one is failed ('process died'), its slots free, its `--if-ok` dependants dropped with the cause, down the chain. (2) The
  watchdog samples the job's whole process tree (Toolhelp snapshot, GetProcessTimes, GetProcessIoCounters; no psutil): no CPU
  (under 2% of a core) and under 64 KB of I/O for `--idle-timeout` minutes (default 20), or past `--max-time`, and
  `taskkill /F /T` ends the tree; only trees this runner started (an adopted job from an earlier runner is reaped, not
  killed). A job with a legitimately silent stretch longer than 20 min needs `--idle-timeout`. (3) Writers: `edit()` locks,
  loads, saves atomically (temp file per pid, fsync, os.replace); `save()` raises outside the lock; the old merge-on-save is
  gone. The lock directory holds the owner's pid; a dead owner's lock is broken. (4) CPU gate: a job starts if measured CPU +
  100 x weight / logical CPUs <= target; weight = `--weight`, else the slots, else slots - 1 from 7 slots (workers = 6); the
  measured average cores of each finished job go into queue.json (`cores`) to set better defaults. (5) The log's first line and
  queue.json carry the commit of the tool copy the job ran in; `--tools DIR` runs a frozen copy (cwd = DIR). The nightly
  summary compares that commit with HEAD. `--boot-check IMAGE.cue` makes the boot test a separate gating job. Not changed: a
  job too big for the budget is skipped, not waited for; the load gate still stops the queue at the first job it refuses.
- **24 Nov 2026, round 32 (qol-4): the description rewording and the options page's Off.** (1) Weapon descriptions
  (tools/text/item_text.py): the user's rules are two tables, `PRE` (before the abbreviations: the Whip's "(Attack,Support,-HP)
  if used" -> "Use: Training L3", "Special / Sp Attack / Atk" -> "S.Atk", "# HP / MP" -> "#HP / MP", "regen #HP" -> "#HP/turn", a
  clause with " if used" -> "Use: " + the clause) and `RESIST` (the lower-case words "res" / "resist", not the spell "Resist L2",
  dropped with the spaces round them, only in a description that has element icons). The order matters: regen before "if used"
  (item 70's "regen 10 MP if used" becomes "Use: 10MP/turn"). The purple name is the setting's default (weapon-rank.json).
  (2) Options page: the colour-blind row got a fourth value, Off (`CFG_LAST_PALETTE` 3): `x007_cb_make` returns before the fill,
  so x006_request_refresh never sees CB_FRESH and the C display keeps the original colours. Nothing else reads the value.
- **24 Nov 2026, the engine laid out from scratch on every image** (relayout, O17): no image packs
  the engine into the original's slots any more.
  - *What changed:* the builder's S3 recipes and `alltest_build.py` relink 1ST and the 34 modules
    (`recipes.relink_engine`), as `banks_build.py relink` already did for the Standalones. 1ST is relinked there too.
  - *Pins:* a function another file names by address stays at its address, or keeps a jump there when its C doesn't
    fit (`relink_modules.decide_jumps`: a bra within 4 KB, else `mov.l/jmp` through r0, as the packed builds' moved
    functions). That was chosen over the whole-game link (`link_game.py`, 11 Nov), which rewrites every file naming
    1ST: EFFECT.BIN alone holds 7,851 such words, and the port's files more. With pins every other file stays as it
    is; a jump costs a bra or a long jump on calls from outside, which the packed builds already pay for 275 1ST
    functions.
  - *Exact where it was:* only pins that would otherwise stop the relink become jumps, so every module that relinked
    before is laid out byte for byte as before.
  - *The S3 path's split:* the function list comes from a fresh switch-off packed build in the build's own folder,
    because the project's `Work/decomp_build/S3/modules_packed` was 9 Nov 2026's and the S3 path merged its switch
    builds over it.
  - *Scene files that outgrew their region* (`relink.py` GROW): the code goes after the file's end and the file's
    variables move up, rather than the data moving. The data after the code stays put, so its tables, the header's data
    pointers and the C's numbers for data stay valid; only words and numbers naming the variables change. 4-46 numbers
    a file would otherwise have needed symbols. A grown file's pre-load test needs the hybrid run's cached GFS
    directory pointed at its disc (the state holds the old size).
  - *Kept for now:* the packed builds (`build_modules.py --pack --pack-keep`) remain the switch-off identity check
    (`ident`) and the code space estimate's measure; `ident` now also hashes the relinked switch-off engine.
- **24 Nov 2026, the options menu's second page** (round 29: run-time settings on a secondary config window, L / R on the
  options; branch config-page-2). (1) The values are game-state bytes, so every save keeps its own and a new game clears
  them: the five spare ones a census of 6,319 states and 595 saves found (+0x112, +0x113, +0x11A, +0x118, +0xF7; ENGINE_NOTES
  "The options menu's second page"), values in nibbles where they fit; +0xF7's low nibble is the Friendship Counter's place, which
  qol-3 put there on its own (`qol_runtime.h`), so the page took it as its sixth row; +0x118 and +0xF7's high nibble are kept for Unbroken Music. A field of 0 is "the build's default", so old saves, a new game without SF3GLOBAL and a value past an
  item's range need no conversion. (2) The default is each item's builder setting (its valued switch); ENEMY_MOVE_SPEED
  became 1 + the setting (1x = 1) so the item on at 1x still builds the code, as QUIET_WALCURAY's 11 is 100 %. (3) The page
  is a Framework item (config-page) the five items require, so it is on whenever one is; an item not built has no row.
  (4) L / R closes the window and opens the other page, as X018's sound-test entry does, rather than redrawing in place
  (each window owns its sliders' sprite commands and the sliders' frame task). (5) The page's words are ASCII through X003
  export 16 from a block generated from wording.xlsx (`gen_config_page.py`; the builder's copy step regenerates it), not
  new messages: the text banks are the translation's. (6) Room: the page's code shares `x018_options` (pinned at
  0x060895C8) with helpers in X018's dead tails; X007's choices in `x007_player_turn`'s tail, Walcuray's in 1ST
  `sl_seq_volume`'s (the pump's slot had 48 bytes); `sg_apply` moved to 0x060C4DB4; SF3GLOBAL's block put the page's bytes at
  11-15 and the difficulty at 16 so one 4-word offset table covers them (sg_prep fits its 252 bytes exactly). X018's
  sound test stays the original's code in packed builds with the page (4 bytes over its slot, no free part).
- **23 Nov 2026, the generic Gabriel's room** (the user's flow, playtest P2, branch campsel-mockup): S3's own X1DREAM
  (scene 1 entry 1) is the generic room the Campaign select opens in, as the coordinator proposed: it is the mockups'
  background, it is bank 0's (nothing switches banks before the choice: S1's and S2's rooms would need their bank and
  directory in first, and their own lines would greet a player who hasn't chosen them), and the user named S3's room as
  the Synchronology's placeholder. The list opens after the room's fade-in, before its introduction; the routes are the
  overlay's (`campsel.c` writes the next scene), the portals the builder's (`banks_build.py`: 0x1E0 + bank into a bank's
  own X1DREAM 4.1; in banks 1 and 2 the new-game portal 0x1F0 + bank, the title return through their own 4.2 to the
  Definitive's title). Provisional, reported: cancel on the list goes to the title; the Synchronology re-enters S3's
  room (no portal of its own yet).
- **23 Nov 2026, the Campaign select's banners** (playtest P3, branch campsel-mockup): composed at build time by
  `tools/decomp/campsel_art.py` from the player's discs, a plain-Python port of the 15 Nov mockup scripts (the builder
  runs its tools with `python -I`: no numpy or Pillow), checked against the mockup's own output (Extras and
  Synchronology pixel for pixel; the title screens' 8-bit averages taken to the nearest 15-bit colour). Kept in
  `_CAMPSEL.BIN` after its code part, padded to 32 KB (`CAMPSEL_CODE`), not in a file of their own, so the all-in-one's
  root ids stay as they are; read when the list opens into the top of 1ST's texture map, whose blocks the overlay marks
  itself (the allocator's first fit would give out the memory of the title's own pictures, which the map does not
  record). The scene side is one macro, `CAMPSEL_OPEN()`, so the list can move to another scene (P2). The Synchronology
  banner is the user's reference art, read from `Work/reference/user_art/campsel_synchronology.png` on the developer's
  machine only (a player's build shows the name). `emu/campsel_shots.py` replaces `emu/campsel_test.py` (O6).
- **24 Nov 2026, quality of life: bookcase order, weapon rank, friendship counter** (`qol-2`): (1) The bookcase is sorted
  at run time by the names as drawn (message 0x137 or the label, expanded by X003 export 30), so renamed characters and the
  labels that name a unit ({0011}) sort by what the list shows; X025's room (336 free bytes in parts of at most 100) can't
  hold a sort, so it is a HELPER in X039, pinned (`bookcase_sort.h`, `x039_map.json`; `x039_map.py` takes `BC_AT_` macros
  from that header), called with (entries, count, keys); the section is kept in each entry's dead condition word during the
  copy, so one insertion sort over the whole list keeps the tabs; the keys use X025's portrait buffer before its first
  use, so no RAM is taken. (2) Weapon rank goes through the description marks the scenario banks already use (0x6200 +
  id): with the switch the sites pass the mark without the banks too, and `x003_open` resolves it (S3's message, or the
  bank's text) and knows the item; the ranks ride in the open flag's upper bits, and `x003_expand` writes the letters into
  the code buffer, so every site, the windows' widths and the banks' own texts get them with no buffer and no change to the
  readers; the letters go before the first space (the type name the S3 descriptions start with), else at the end. (3)
  Friendship Counter follows the user's round-28 words (beside each name in the list) rather than the 12 Nov mock-up (the
  selected pair beside the level name), as the coordinator's brief has it; the mock-up's place and colour are asked. (4)
  Proof: the packed modules installed into the user's states as the lockstep tools do; X003 against the translated image's
  own X003 (its `x003_expand` differs from S3JP's); X017 every slot written where nothing of it was on the stack (the
  translation patched `x017_page_friends`); X025 quick-patched into an image copy (it loads from the disc at the bookcase).
  The drawn text read from X003's window elements in RAM and their VDP1 textures matched against the bank font (scripts in
  `Work/tmp/qol2`: fctest.py, fcdecode.py, bctest.py, wrtest.py).
- **24 Nov 2026, the lighter quality-of-life items** (`qol-light`): (1) Quiet Walcuray's volume is an amplitude share:
  20 log10(100 / volume) dB in the chip's total-level steps (0.375 dB), from the effect players' start-up level 127 (30
  % = 28 steps, -10.5 dB, about half as loud to the ear, so the sheet's "halved" and the item's 30 % agree); the setting
  offers mute and 10 % steps (the sheet named mute and 30 % only); mute stops player 2 instead of starting the hum (a
  level command with target 0 does nothing in the driver); the level is set only for effect 0x284 in S3's bank (S1 / S2
  scenes on the engine could use 0x284 for another sound) and put back for the next effect on that player, read from the
  driver's own word, so no RAM is taken. (2) Reserves in town is the translation patcher item's scope (the member list)
  plus the status pages' paging and friendship list, which must use the same list (with the patcher's one-word change
  the pages of a reserve member turned through another list); the field's item and magic member lists (X008) are
  unchanged. (3) The Scenario 1 HQ bookcase is S3's model as S3 has it (its back without the Bestiary's books) and the
  cells without an event; a build-step switch with no C, which `catalog.BUILD_STEP_SWITCHES` lets the catalog check
  accept (as FILM_*). (4) Camera memory restores the yaw after combat scenes (what changed it there) and keeps the zoom
  after cutscenes in battle; a cutscene's own yaw is left to its script. (5) Proof without new images: a module's switch
  build is installed into states as the lockstep tools do (1ST's pump slot alone, as a packed 1ST can't go in under a
  running game; X007 unpacked with its overflow in cartridge RAM, since its packed `x007_map_return` lands in a slot the
  battle loop holds), and S1's map is written over the port's in RAM the frame its read ends: an image with the switch
  differs by that file alone. Scripts in `Work/tmp/qollight` (wq_test.py, rtest.py, s1hq_test.py, camtest.py).
- **23 Nov 2026, the catalog restructure** (the user's mods sheet; `catalog-restructure`): (1) a *Framework* item is one in a
  folder marked `"framework": true` (Core > Framework: unlocked, `default_off`, no `auto`); `catalog.auto_frameworks` turns on, before
  the Extensions, every Framework item that an item on names in `requires` (or `needs_extensions`), repeating for what those
  need, and blocks the build with the reason when the template excludes it; the planner and `default_on` both use it, and it runs
  before `unmet_optional` so an item that needs one is not dropped as unmet. (2) `default_off` (an item field) makes an item of
  Core's quality of life an ordinary off-by-default choice (Revised Soundtrack; HQ Bestiary, which the sheet left at "no"). (3)
  `component_of` names the item another is a part of (Bestiary Trackers under the HQ Bestiary, Continues through battle under
  Unbroken Music); today the CSV lists it beneath, the builder page still shows it as an item. (4) The step counter of an
  Extension counts what its `auto.adds` names (`STEP_COUNT`: specials, characters, else battles), so Extended characters has steps
  80 / 100 / 120 and the engine's 126 (fits = characters added to the original 60; the 126 step keeps the 14-15 Nov "no refusal
  for 126"). (5) The example shop mod is the player's own folder (`Work/builder/mods/cheaper-shops`, not in the repo): its
  name, summary, category and default 25 (range lowered to 25-150 so the default is in it) were edited there, id kept.
  (6) Retail debug mode's pad 1 code is `OPT_DEBUG_PAD1`: the six scene files that register the task get an own function at the
  library copy's address (a library can't be rebuilt per switch, so the scene C carries the switch, as STRIP_DEBUG does for the
  registration). Options.h changed, so `codespace.py` re-measures every unit (the inputs hash includes decomp/include).
- **23 Nov 2026, free-space evidence must cover reads, not only writes:** X039's "14,292 free bytes" held four
  read-only tables (464 B) that write watches and "untouched in every state" checks cannot see, because nothing writes
  read-only data. Any room claimed as free from now on needs a static read of the owning code (every address it reads,
  literal pools and tables included) and a read watch, besides the write watch and the state census (the user, 23 Nov:
  "be wary as we wrote off the larger section before").
- **23 Nov 2026, a bank's new game (playtest P4):** `bank_new_game` (banks.c) runs the bank's X033 build again only when
  X002's new game ran another bank's X033 (`other`: the bank was not the active one when the new-game portal was taken:
  the all-in-one's Scenario 1 or 2, Complete S1 / S2 on S3's title), and then clears the 60 records first, as X002's
  export 10 does (the player's names kept). A Standalone booting into its own bank no longer runs X033 a second time, so
  its X1DREAM's import of a finished game (S2's Begin on a completed S1 record, after X002's new game) is kept. The layer
  is 24 bytes longer. Proof: `emu/newgame_check.py` (each start row inside what one X033 run can give).
- **23 Nov 2026, colour-blind palette's scope (playtest P5):** the same pattern as the Magic Range Display's ring: a 32-bit
  token word (CB_STATE 0x060FC4B8, registered in `RAM_SLACK.md`), CB_FRESH written by `x007_map_look` before its refresh,
  turned into CB_SHOW by `x006_request_refresh` and cleared by any other refresh and at a map's start. X006 has no packed
  room for the palette's arithmetic beside the original glow (x006_map_colours must stay under 1,132 bytes to swap with
  x006_map_init, as the packed builds place them), so `x007_map_look` makes the palette's 33 colours (CB_RGB 0x060FC4BC)
  with the mark and `x006_map_colours` only indexes them (1,120 bytes with MAGIC_RANGE_DISPLAY). Packed X006 / X007 build
  with the palette alone, the Definitive preset (+ TURN_ORDER_STRIP) and the all-switches set; switch-off byte-identical.
  `emu/alldrive.py`'s slack write watch counts the block's writes as its owner's.
- **23 Nov 2026, test images' contents:** `tools/builder/build_contents.py IMAGE` writes CONTENTS.txt beside a test image
  from its build record and the catalog (every item IN or OFF, with the reason); it shares `mods_csv.item_rows()`. The
  24 Nov test images were built with every available Quality of life item enabled, default-off folders included
  (`--enable` per item), every available bug fix, Retail debug mode and no other Tweak (the user's request after P1/P7).
- **23 Nov 2026, room-dividend pass (branch room-dividend):** (1) a function that doesn't fit its slot is made to fit
  first by a per-function `optimize()` attribute found by measuring each flag (scratch `try_attr.py`: x005_camera_update
  `no-ivopts`, x014_miss_puff `no-tree-forwprop`, x012_ai_choose `no-tree-dominator-opts`), then by reading a global
  once where nothing called can write it (x014_hit_step's two side pointers: only x014_side_new / x014_side_free, script
  commands, write them); (2) calls with stack arguments that must run at the original's depth use x012.c's
  CALL5_PUSHED / CALL6_PUSHED (asm push, jsr, pop) instead of STACK_DOWN_IN: smaller and the original's exact pattern;
  (3) MAGIC_RANGE_DISPLAY's X012 helpers moved out of the room below 0x06078000 (the only room X012's functions there
  can move into) into AI tails above it that TURN_ORDER_STRIP's X039 move freed; (4) PD X1DREAM 0x060603D4 is a TAIL
  (far blocks), as S3's. Each changes the switch-off X005, X012 and X014 builds (functions from original to C, or C
  re-encoded); the ident baseline must be accepted.
- **23-24 Nov 2026, job queue slots:** image builds take 7 of the runner's 13 slots (24 Nov 02:00; 9 on 23 Nov, 13 before; the CPU ran at 40-65% with a build and tests at 9): at 13 they blocked every
  test while using about 22% of the 16 CPUs; one build at a time still (they share folders), tests beside it, the 80% CPU
  target still governs. Rules: `Work/runs/agent_rules_2026-11-23.md`.
- **23 Nov 2026, X039 allocation table:** every placement in X039's free tail goes through `tools/decomp/x039_map.json`
  (`x039_map.py check`, in the nightly's build_tools_test); the continuation record's home 0x060C6D4C-0x060C7390
  (dfb2d3e). X039 is Sega's PCM library (the voice player); four read-only tables (464 B) inside its tail stay put.
- **23 Nov 2026, layer relaxation on by default** (1488cd7): -352 bytes; `BANKS_LAYER_RELAX=0` turns it off.
- **23 Nov 2026, linker relaxation in relinked builds** (06de735): about 11.5 KB; `sh_noalign.py` guards two GNU ld SH
  bugs (load alignment swapping instructions, `braf` switch tables); functions with a `braf` keep their calls unrelaxed.
- **23 Nov 2026, AI stack parity method:** where the original reads unwritten stack, the C reproduces the original's frame
  layout and call depth (`__builtin_dwarf_cfa()` offsets, STACK_DOWN / STACK_DOWN_IN / STACK_AT) instead of writing
  stand-in values (ec409f3, daf23eb). Interrupt-written stale words count as within real-hardware timing.
- **23 Nov 2026, lockstep timing spread** (8d1a747..b85755e): a difference counts as timing when a perturbed original run
  reproduces it (rules a-c in emu/lockstep.py); the nightly runs `--spread 8`.
- **23 Nov 2026, worktrees for agents:** parallel agents work in `Work/tmp/<name>/wt` branches and fast-forward main when
  proven; set `SF3_WORK` to the real Work folder in a worktree (else tools use a stray `Work/tmp/Work`).
- **24 Nov 2026, the save stages e, i, g, the place names and one Continue (branch save-stages-2; SAVE_FORMAT.md 11.7):**
  (1) X032's packed room (the S3 Standalone) is a few hundred bytes in pieces of 100 at most, so new save logic goes into
  X039 HELPERs that X032 / X033 call by address (pins: `su_slot`, `su_place_out`, `sg_prep`, `sg_done`, `sg_apply`;
  `tools/decomp/x039_map.json`), and X039 reaches X032 only through X032's fixed export slots (21, 23), never its moved
  functions. A pin that outgrows its packed slot still works there (the packer leaves a jump), but must not reach the next
  pin in the relinked layout (`x039_map.py check` holds the rooms). (2) `su_fix`, `su_fix_row` and `su_prepare` never fitted
  their marked slots (the packer always moved them); their marks moved to 12-byte leftovers so the pins could take the
  space. (3) X032 export 2 (the retail debug loop) becomes SF3GLOBAL's entry with the switch: no new export, the
  Campaign select calls the same slot. (4) SF3GLOBAL's resident copy is 20 bytes at 0x060FC444 (RAM_SLACK). (5) X033's new
  game calls X039 only when X039's first export word is in memory: X001's power-on new game runs before `x002_main` loads
  X039, and a soft reset can leave the resident copy's magic in RAM. (6) The unified layout's format is 2 (the place
  name at +0x49A4, blocks from +0x49BC, 18,876 bytes, still 326 blocks); format-1 files (test images of 23 Nov only) are
  refused. (7) The S1 / S2 place names come from a block appended to each bank's X033 build at 0x6000 (`banks_build.py
  place_block`; read through X033's swapped file id), not from the bank file: the scenario layer has 100 bytes left and
  a root file needs its directory switch, which only the layer can do. They are carried in the save, because no loaded
  text holds them (the Standalones' text banks have S3's shared part) and other scenarios' builds list the file too.

## 24 Nov 2026: nightly bank_battles builds its layers with the image's switches
The step's comparison layers took an empty switch list, but the Standalone images' layers are built with the template's
(banks_build.layer reads SAVE_UNIFIED for BANK_BOOT_WORD, and the relaxation): 15,212 vs 15,232 bytes, so "layer S1 / S2
off identity" failed. `tools/nightly.py image_switches` takes the list from the night's build log, BANK_BATTLES out, and
the step builds off / 1 / 2 with it. Also: S2's AI-led force starts at level 1 since the P4 fix (X033 runs once), and
loses battle 41 at frame 14,695 (3 of 4 units up, 5 of 13 enemies left, no won flag); the step passes
`standalone_battle.py --force-after 8000` (battle_cont.py: enemies at 0 HP every 600 frames, SYNTHETIC in the line).
- **24 Nov 2026, the Campaign select's Options entry and the retail debug menu (branch options-wiring; OPEN_ISSUES O25, O30):**
  (1) Options runs in the overlay with the list's windows closed (a second window set under X018's would overlap and use
  X003's element pool): `cs_main` jumps back to `again:` after `options_run`, the art stays loaded, the cursor stays on
  Options. Everything is under `OPT_SAVE_UNIFIED`, so a switch-off overlay is byte-identical to main's. The S3 file ids
  (X018 0x1D4, X032 0x1DE) are used because the list opens in S3's room only. (2) O30 was a false alarm: the debug menu
  (x003_debug_menu) runs with X018 resident, so its "Snd" entry (0x06088018) is X018's export 2; X032 export 2 (formerly the
  retail debug loop) was never called from it. A first fix that skipped the entry was reverted (it removed the sound test).
  (3) The 31/32 sprite dimming is compensated in the banners' pixels (`COMP`), not by changing the colour calculation, so
  nothing else on the screen moves. (4) The Synchronology banner is in `assets/user_art/` (the owner's art, README).
- **24 Nov 2026, the save follow-ups (branch save-followups; OPEN_ISSUES O15, O28, O34, O55):** (1) O34's 0xF331 at an all-in-one
  S1 / S2 new game was a sampling window, not a missing write: `bank_new_game` writes the bank's word after reading the bank's X033
  build (about 100 frames after the scene number changes), so nothing was added to the layer (it has no free bytes). (2) Image tests
  that jump to a church by a scene request (`T.request`) cannot start in S1's or S2's opening: in a cutscene or a battle the
  request marker is cleared and the scene does not change, and the new game's own scene 43 takes a request before the import and the
  options are done (a base there gave word 0xF331 and a save named SF3DEF3). The checks that do not need a church (word, slot, options,
  records at the first field) are in `emu/s2_import_play.py`; the church save needs a driver that plays the opening.
  (3) On a carry-over import the S1 file's options win over SF3GLOBAL (X002's import runs after the new game): left as it is, O55.

- **24 Nov 2026, qol-3: the run-time byte, the text colours and icons, the text step (branch qol-3; OPEN_ISSUES O50-O53,
  O61-O64):** (1) **The in-game config page's values**: settings that can change in play are read at run time from game
  state +0xF7 (`decomp/include/qol_runtime.h`: bits 0-1 the Friendship Counter's place, bits 2-7 free), 0 meaning the
  build's default (the switch's value): S3's engine reads that byte nowhere, the save keeps it and the carry-over copies
  it with the settings, so no new RAM or save field was needed. The config page agent lists it and owns the other bits.
  (2) **New text colours** go in X003's unused LUT rows 17-22 and CRAM 17-22 (17 teal, 18 purple), made by `x003_char`
  as it draws them, because `x003_cells_init` and `x003_graphics_load` stay the original's code in packed builds (their
  slots have no room); `TI_LOCK` (colour bit 30) keeps a colour over a message's own codes without a copy of the text.
  (3) **Icons in text**: a 16 x 16 4-bit icon per code (0x100 + k) from an icon block the build puts in every text bank
  as its kanji table (empty in the translated banks), drawn by `x003_char` through its glyph buffer (the SCU DMA does not
  read work RAM-L), LUT rows 19-22 packed at build time (at most 14 colours a row: entry 15 is VDP1's end code). Resident
  elsewhere was not possible: no free RAM-H, X039's tails are the relinked layouts', and the block costs nothing once
  the bank is laid out tight (x5lib.compact frees about 1 KB of context table). The art comes from the player's S1 disc
  at build time (S1's X017 at 0x66E8), nothing in the repository. A port bank that would leave its scenario's place for
  GFS's table (S2's _2T02D2) takes the step without the block. (4) **The text step** (`tools/text/item_text.py`) runs in
  decomp_image.py (S3: every X5 bank, a grown one moved to the image's end by build_disc) and in banks_build.py image and
  the all-in-one (the ports' banks, after added_lines). (5) X017's new code is in two HELPERs in dead tails
  (0x0608C720 in x017_page_icons', 0x0608B440 in x017_status_page's): x017_list_draw's tail, the largest, has kept pool
  words, and page_friends' / page_magic's own slots have no room. (6) S1's bookcase opens S3's records without S3's
  question (its text is S3's HQ bank's, not in S1's).

- **24 Nov 2026, S2's epilogue and the port's sprite check (branch fix-s2-epilogue; OPEN_ISSUES O60):** (1) The fault was
  the port's, not the engine's: `charmap.py` renumbered S2's Julian (0x1F -> 7) in actor lists but not in X022 4's
  character sprite lists, so the fix is in the port (the scene's data), not a bank test in the engine; S3's switch-off
  build does not use the port. (2) `tools/data/sprite_check.py` joins map_check in `port_for_banks.py` and stops the
  port on a problem, as map_check does. It models each field scene twice, the retargeted source on its own engine and
  the port on S3's (the sheets the row and the scene's literal loads register, the character sets X022 4 / X008 20
  load, the leader; each X005's marker ids and variant rule), and fails only on problems the source scene doesn't have
  at the same place: the discs' own gaps (51 in S2's field scenes, 15 in S1's: sets chosen at run time, sprites the
  source leaves unregistered too) are reported with --all as inherited, not failures. Battles are not modelled (X007
  registers the units' sets; the charmap fix also corrected battle 213's intro list, which the check doesn't see). On
  24 Nov: S1 0 port problems, S2 2 before the fix (X1HNEND, X1HNSN01), 0 after.

## 24 Nov 2026: O64, the cursed name's colour end
The end of a purple name had to restore "the colour before" without a free RAM word (the three stream records are full,
the colour word carries bit 30 for TI_LOCK). Chosen: the end is a marker {8, 0xFFFF} resolved by x003_expand where the
message's own colour is known (a tracked local, no state), the two runtime consumers handling what is left. A raw 0
value was tried first and fails: x5lib.encode ends a string at the first 0.

## 24 Nov 2026: parallel compiles in an image build (branch parallel-build; SF3_BUILD_JOBS)
The user allowed the CPU up to 80%; a build ran at 5.4% of the 16 logical CPUs (one core) while it compiled 35 modules twice,
the S3 scene files and each scenario's 159-169 scene files one after another.
- **Profile, sequential (SF3_BUILD_JOBS=1, banks cache off, Standalone S1, 2,137 s wall, 1,834 CPU-s):** discs converted once
  212 s; engine with no changes (35 modules) 192 s; engine with the 70 switches 195 s; S3's scene files 580 s; the 34 modules
  relinked 94 s (76 of them the relinks); S1's scene files and `relink.py --all` 730 s; bank files 3 s; image 108 s. The
  all-in-one (3,515 s, 3,032 CPU-s): the same steps plus S2's scene files (about 1,300 s) and the image (about 220 s).
- **What runs in parallel** (`tools/decomp/parjobs.py`, SF3_BUILD_JOBS, default 6, 1 = the old behaviour with no pool):
  `build_modules.py` runs its `hybrid.py` processes in threads (a module's compile writes only its own `.BIN`, `.txt`, `.ovl`);
  `relink_modules.relink_all` relinks the modules in worker processes (each reads the packed build once: `_worker_init`);
  `scenes.py build` builds scene files in workers (each loads the disc's `Scenes()` and `Library()` once; `STATE` carries the
  parent's disc, folders, SRC/SRCS, PACK); `relink.py --all` relinks files in workers (and keeps one `Scenes`/`Library` per
  process in `analysis()`, where each call loaded them afresh). Results return in item order and are printed by the parent, so
  summaries, manifests and `NOT RELINKED` lines are the sequential run's; only the `[parjobs]` timing lines are new. Costly
  items start first (`cost`: the original file's size). The other callers of `scenes.build` (scene_pipe, scene_promote,
  test_tools: they patch the module's globals) stay one at a time (`parallel=False`). Workers are spawned, not forked, with the
  parent's environment (HYBRID_EXTRA_CFLAGS, BUILD_ORIGINALS, SF3_WORK ...); temp files are `tempfile.mkdtemp` folders per
  compile. `parjobs.py` is in `banks_build.fresh_new`'s refreshed list.
- **Not parallel:** the disc conversion (workdisc), the layer, the scan (`relink_modules.scan_pins`), `1ST` alone, the bank
  files, and the image write (`build_disc`), now 15-25% of a build.
- **Result (same machine, other jobs running):** Standalone S1 2,137 -> 548 s; all-in-one 3,515 -> 911 s (3.9 x each), the
  builds' own CPU 23% of the 16 logical CPUs on average (about 6 cores while compiling). Images are byte-identical for 1 and 6
  workers: the two tracks and the cue of both templates, every BIN/C/map/json of `build_work` except the record's build time
  and the `.pyc` and sound-driver `.o` / `.map` / `.dis` intermediates (they hold build paths); SOUND.ENV is the same.
- **Slots:** workers + 1 = 7, the slots image builds already had; 2 x 7 > the runner's budget of 13 keeps builds one at a time.
- **SF3_BUILD_FRESH=1** (recipes._cached): a build neither reads nor keeps banks_cache, for timing and identity runs.
- **Runner quirk found:** `jobq.run` takes a slot's CPU share as machine CPU / used slots; with only 1-slot emulator jobs running
  (31-57% CPU, 1-3 slots) a 7-slot build is held back (`cpu + per * 7 > target`) until they end, though builds measured about
  22% (7 slots) before and about 40% now. See OPEN_ISSUES O71.
- **24 Nov (qol-5):** item_text.py: `Ctr` of the disc text -> `Cntr`; CRIT_CNTR merges `Crit +N, Cntr +N` into `Crit/Cntr+N` (different values `Crit+N, Cntr+M`); Beak `random Summon if used` -> `Use: ???`. check --mode 2: 0 of 231 weapon descriptions pass 300 px; banks grow at most 640 bytes, 13 pass their sectors. Text step only (no engine change), so switches-off images are unchanged.
- **25 Nov (o73, O73):** X003's items' text (BANK_ITEM_TEXT_AT, 1,544 of 0x620 bytes) no longer ends X003's code: `relink_modules.HOLE` keeps it out of the layout like an island, written as nops, and the code goes on after it into the 692 bytes (0x0603ACC8-0x0603AF7C) the old ROOM threw away (`codespace.py` / `codespace_relinked.json`: X003 reserved 1,568, room 16,216). A relaxed module whose unrelaxed first layout doesn't fit is laid out with the sizes of one scratch link instead. `tools/decomp/fitcheck.py` (`build.py fitcheck`) compiles and lays out the engine for S1 / S2 / all-in-one with the template's switches, no image (7 minutes for S2), `--ident` against the nightly baseline; image builds run the relink right after the engine compile, and check free disk space first.
- **25 Nov (o73):** nightly step `branches` (3 slots): each unmerged branch with a worktree under Work/tmp/*/wt, read-only (`git merge-tree --write-tree`, a commit-tree merge result in a temporary detached worktree for fitcheck S2 + all-in-one): commits behind, conflicts y/n, fit y/n with X003's spare bytes, one row each in SUMMARY.md. `NIGHTLY_BRANCHES=a,b` restricts it, `NIGHTLY_BRANCHES_FIT=0` skips the fit. First run: gour-fill (clean, 936 spare), qol-6 (conflict: ENGINEERING_LOG.md), relayout (conflicts: OPEN_ISSUES.md, relink_modules.py).
- **25 Nov (o73):** `item_text.is_bank` also requires the header's blocks-table word (9) inside the file: the all-in-one's Campaign select file begins with the same word as an S2-layout bank and stopped the image step (`x5lib.X5`: struct.error). The relink's word pass skips X003's hole (it holds nops), and the relink checks the hole is all nops.

## 25 Nov 2026: the from-disc proof as a tool (tools/builder/fromdisc_proof.py), O78

- **Why:** the jobs fd_s1_disc / fd_s2_disc (22-23 Nov) died 45-70 min in at the effect-block step on a read of the
  developer's `Work/S3/EFFECT.BIN`; the cause (effects.py ignoring SF3_WORK) had been fixed in a2f555b6, but nothing ran the
  steps in isolation, so the allow-list proof cost an hour per hidden read.
- **trace_site.py** (was `Work/tmp/fromdisc/tvenv/.../sitecustomize.py`): an audit hook that raises (deny) or lists (log)
  every `open` under the project's folders (Work, SF3Sync beside the repository, Discs, Translator, Emulators) except the
  run's allow-list (its own folder, the repository, the four discs). It must be a venv's sitecustomize, because every step
  is a `python -I` child (isolated mode ignores PYTHONPATH). `fromdisc_proof.py` makes that venv (`--without-pip`, 2 s).
- **`fromdisc_proof.py build MODE TEMPLATE NAME`** = the old `run_build.py`: `fromdisc` (hidden empty SF3_WORK, deny list) or
  `copies` (SF3_WORK_COPIES=1); after a from-disc build it lists the trace and exits 2 if any read was refused.
- **`fromdisc_proof.py quick [--steps effects,port,data] [--mode deny|log]`:** the input-reading steps each on their own, no
  image: effects.py build+image of E34 (58 s), port_for_banks.py S1 and S2 (391 s together), tools/data/extract.py (152 s). With the
  old effects.py (`WORK` ignoring SF3_WORK) it stops in 1 minute on the same path as the build did. Run it after touching a
  tool a build calls; `--mode log` lists every read instead of stopping at the first.
- **Audit (static):** of the repository's `REPO/../../Work` fall-backs only effects.py, coresident.py, scenes.py, bestiary.py,
  data/common.py, mods_csv.py and app_paths.py are on the build path, and each takes SF3_WORK first. The ones that do not
  (monster_id_sites, movie_twin, scene_bisect, slot_refs, special_id_sites, strict_warnings, export_items, registry/items.py,
  x5lib.WORK for the text dump tools, check_templates, roster_import, inventory) are analysis or dev tools no build step imports
  (grep of imports). hybrid.py's `TC` (the SH-2 toolchain under `P:\Projects\...\Toolchain`) is a fixed install path, not a work file.
- **Queue trap found:** jobq.py run from a worktree uses `Work/tmp/Work/jobq` (O79).

## 25 Nov 2026, cache-2: stamps on derived data (O79, O80)

- **What the builds and tests read instead of regenerating, and how each is kept honest.**
  - Content-keyed (they cannot go stale, so no stamp was needed beyond a note): the builder's from-disc folders
    (`workdisc.key`: the discs' SHA-1s + the contents of the tools, data/overrides, registry), `banks_cache/<kind>/<key>`
    (`_banks_keys`: tools, C, port files), `emu/verify_cache.py` entries (code and states). Their entries now also say when and by
    which commit they were made (`.done` of a banks_cache entry holds time and key; verify_cache entries `commit`, `made`).
  - Not keyed, made once and read for ever (the cause of O80): the developer's `Work/port/<S>bank` (+ `Work/port/<S>`,
    `xlate_*`, `Work/S1 S2 S3` extracts, `Work/decomp_build/<S>/originals`) made by `tools/port/port_for_banks.py`, and `Work/data`
    made by `tools/data/extract.py`. `SF3_WORK_COPIES=1` builds and the nightly's banks_build steps read them.
- **tools/cachestamp.py.** `port_for_banks.py` and `extract.py` write `.stamp.json` (kind, SHA-1 over the contents of the generating
  files, commit, disc size/SHA-1 of the first 4 MB) into `Work/port/<S>bank` and the data folder. The generating files are worked out,
  not listed: the scripts of the kind plus every project module they import (static `import` walk through tools/ and emu/; port: 30
  files, data: 43 + data/overrides, registry, pd_standalone). A content hash instead of "last commit touching the tools is an ancestor
  of the stamp's" so that a rebase or a worktree cannot make a fresh folder look stale (the stamp's commit is only named in the
  message: `N newer commit(s) ...`). `banks_build.py` (main(), S1/S2) and `scenes.port_files` call `cachestamp.require(WORK, ...)`:
  one `STALE CACHE: <folder> (stamp ...) differs from the tools ...` line and exit, in the first second, `SF3_ALLOW_STALE=1`
  overrides. A from-disc folder (has `.done`) is skipped: its key already holds the tools. `python -I tools/cachestamp.py check`
  lists the state of Work. The port's own last step (scenes.originals, which goes through `port_files`) runs with SF3_ALLOW_STALE=1:
  the folder is being made and is stamped right after.
- **Regeneration** of the developer's Work: `port_for_banks.py` and `extract.py` into a fresh folder through the queue (they reuse
  existing extracts / xlate when the folder has them, so never into the old one), compare with the old, swap the folders.
- **O79:** `tools/jobq.py resolve_work()`: SF3_WORK, else the main checkout's Work from git's common directory when the repository is
  a worktree. From a worktree `add` needs `--tools <worktree>` (else a job would run the runner's checkout's tools: the other silent
  trap) and `run` is refused. emu/paths.py WORK is unchanged on purpose (worktree tools reading the developer's Work by accident would
  be worse than a missing folder: fromdisc_proof's deny trace relies on it).

## 25 Nov 2026: the relayout merged (O17)

- **Rebase onto O73 (relink_modules.py):** the two features meet in `relink()` and stay independent. X003's items'-text hole is
  appended to `islands` before any layout, so `decide_jumps` (its `stop` for a pin's jump), `layout` / `layout_fit` /
  `layout_backfill` and the jump pins' overlap check all treat it as fixed bytes; the region is nop-filled with the hole
  included, the word pass skips it (`outside` leaves out islands named `hole`), and the all-nops check runs after the jumps are
  written. O73's relaxed first-layout fallback calls the relayout's `arrange()`, so the jumps are decided again for the measured
  sizes. The manifest entry carries both `hole` (islands without it) and `jumps`. `free` subtracts islands (the hole too) and the
  jumps' bytes, as `codespace.measure_relinked` expects (`used = hi - lo - free - hole`). The relayout's own O73 row (open, "32
  over") was dropped for main's fixed one; tools/nightly.py's docstring keeps both the `branches` and the relayout's `ident` rows.
- **X1BTL313 (S3):** the C called its own library function (lib_scnpipe's `sc_boro_060616B4`, at 0x0606094C in this file) through
  `CALLF(0x0606094C, ...)`. relink.py refuses a file whose C names code by number, so banks_build `new S3` kept the packed build
  (0x0605E254 and 0x0605E7A4 kept original) and only the all-in-one carried it (the S3 path takes the project's 22 Nov build,
  which puts them in its cartridge overflow; the Standalones don't carry the file). `FN(0x0606094C)` is the project's form for
  this (sf3.h: a number in a packed build, a symbol under FN_LINKED): the packed build is byte-identical, the relinked one fits
  (14,444 of 15,844 bytes). S2's X1STAMP2 has the same kind of number (0x0605EA98) but its packed build keeps nothing.
- **Counting kept functions on a disc:** `Work/tmp/relayout/scripts/disc_kept.py TRACK1.bin FOLDER...` hashes every file on the
  image against the packed builds (`*.BIN` with a `.BIN.txt` report) in the folders given and sums their "kept original (no
  place)" lines; give it the image's build_work and Work/decomp_build/<D>/scenes.
- **Testing a grown S2 file before load:** `decomp_image.py --disc S2 --test` replaces every file of the S2 originals' index on
  unified131; since cache-2 regenerated the index (25 Nov) it names S2's X1OPMOV `_2S01FC.BIN`, which unified131 lacks, and the
  image step stops ("not on the base disc": that, not X1BTL209, stopped the relayout's first try). `--original` with every other
  name builds unified131 with only the file under test replaced (X1BTL209 is `_2S01A2.BIN` there, byte-identical to the original).
- **ident after the merge:** the switch-off packed modules equal the baseline but 1ST.BIN (main's 308d448e, not accepted since);
  the 35 `engine/` hashes are new. Both wait for `nightly.py accept` (the user's or the nightly's call).

- **24 Nov (qol-6), user-supplied art inputs:** the Earth element icon needs the Negate tile, another game's art the project owner supplies. It is a build input like the translation's: never committed, nothing derived from it committed (tools/text/earth_icon.py holds only the recipe: recolour, scale 24 -> 9, rotate, composite, RotSprite). Found by `earth_icon.tile_path()`: the builder setting `earth_tile` (app_paths.DEFAULTS; recipes sets SF3_EARTH_TILE from it), else the `SF3_EARTH_TILE` variable, else `<Work>/reference/user_art/earth_icon_base_blue.png`. Missing -> `block_for` builds the 7-icon block (1,008 bytes), x017_ri_rows prints "Erth", and the step's report line says so. The icon's four added colours (CRAM 213-216) are not in X003's table, so the block lists them (+6 count, (u16 index, u16 word) pairs after the last icon) and x003_char writes them to colour RAM when it draws an icon; `make()` refuses indices whose table entry is not 0. Block with Earth 1,200 bytes (1,176 + 16 colour bytes, padded to 24); check --mode 2: 0 of 231 weapons over 300 px, banks grow at most 832 bytes, 21 pass their sectors (image_banks moves those to the image's end). Packed X003/X017 with the switches off identical to main; the Definitive preset's X003 is 72 bytes larger.

- **25 Nov (qol-6 merge), the Earth icon proven in an image:** `qol-6` rebased on the relinked main (one docs conflict, both sides kept; no engine conflict:
  `x003_char`'s two added lines sit in the same TI_ICONS block). Fit check (Definitive and switches off, S1, S2, all-in-one): X003 868 bytes spare
  with the Definitive switches (936 before, 68 for the colour loop), 1,796 off. The `fitcheck --ident` line is not usable since the baseline gained
  the `engine/` keys (it hashes only the packed modules and prints "35 of 35 differ"): the switches-off identity was run as the nightly's `ident`
  step on the branch (70 of 70 files, packed and `engine/`, equal to Work/nightly/baseline/ident.json). The builder's own Definitive S3 build still
  refuses (planned items), so the S3 test image is `emu/alltest_build.py definitive`, which now also adds the text step (`--item-text`, from
  `recipes.item_text_spec`) as `recipes.s3_base_run` does: until now the nightly's S3 image had no text banks and no icon block, so Resistance Icons
  could not show in it. A check of an icon in a state is by the window's element -> VDP1 command (colour mode 1, a 4-bit texture and a colour
  table at CMDCOLR * 8 of 16 CRAM indices) -> the 256 indices, not by a screenshot.

## 25 Nov 2026, O81 / O82: S1's chapter save, the PD's port stamp

- **O81 was not the regenerated port.** The leads (file ids +-1 after b8c6c7c7) were checked first and ruled out: at the stall
  (main's Definitive S1, state 061_102_1, frame 500 after the scene change; Work/tmp/o81/scripts/probe1-3.py) GFS's directory table in RAM
  (0x0020B400, 1,621 entries, from BANK_DIR_NOW) matches the disc's directory entry by entry but the 13 bank swaps, and entry 479
  (X033) is the swap's `_S1X033.BIN` (lba 248,647, 30,720 bytes). The failing request was 1ST's load record 4 (`0x06024400 +
  4 * 32`: file 0x1DF, to 0x0609515C, offset 0x6000, 0x1000 bytes, state 1), queued behind record 3 (the same file and offset,
  0x800 bytes, done): the two reads of `su_place` (save_unified.h), which only the 24 Nov build has (1c8cb752, after the 23 Nov
  nightly image whose story run was the last good one). `s1st_load_job` counts 300 frames on a read that does not finish
  (0x06021554) and calls `s1st_cd_error`; here it never finished.
- **Fix:** `su_place` reads the place-name block a sector at a time, each read from a sector start not read since, copying the
  name byte by byte across the sector boundary. Nothing else read X033's tail, so no other code changed. The reason a second read of the
  same offset with another length does not complete on an open load slot (1ST's slot keeps GFS's handle and read-ahead of the
  earlier request) is not established below 1ST's `s1st_load_cb` (the seek and the length are set only when the slot has no sectors left,
  line "`!MEM32(slot + 4)`"); the replacement avoids it and is proven in play (below).
- **Proof:** Definitive S1 rebuilt from the branch (868 s), boot PASS, story_s1 (Work/nightly/2026-11-25o81): 300,000 frames, 92
  scenes, 11 of 29 battles, 0 faults, 1 stall; the 23 Nov run (the last with the old build's 92 / 11 / 1); the failing run was 74 /
  18 / 14. fitcheck S1 S2 ALL on and off: all FIT with the same spare bytes as before (X045 8 / 172, X001 188, X035 288, X003 936 /
  1,796); S2 rebuilt, story_s2 96 scenes / 10 / 0 faults / 3 stalls (the relayout run's figures); nightly `ident`: 70 files equal the
  baseline (`fitcheck --ident` reported 35 differing engine/ hashes once the baseline held them: fixed on main, 2cc1dcf5).
- **O82:** `tools/port/port_pd.py` makes the PD's port with the same steps as port_for_banks.py (which stays as it was: its content is
  part of the stamp hash, so editing it would have made the S1 and S2 stamps stale; cachestamp.py likewise). No sprite_check for the
  PD (it has a leader per scenario for S1 / S2 only; build_unified.py ran none). The fresh PDbank has the old one's 208 files and
  ids 1824-2031; 8 text banks differ (the text tools' newer layout). The old folders: Work/port/_backup_2026-11-25_o81.
  `cachestamp.py check` shows PD with `--scenario PD` only (the default list is S1, S2).

## 25 Nov 2026, builder-5: the Synchronology in the builder, CONTENTS reads the image

- `tools/decomp/banks_build.py` takes `--sync` / `--no-sync`: SYNC (the Synchronology's phase 1, -DBANK_SYNC=1) and the
  environment of its child processes follow the flag, so a stray `BANKS_SYNC` in the caller's environment does nothing in a
  build. The tests (`emu/sync_*.py`) still set `BANKS_SYNC=1` before they import it.
- `recipes.definitive_run`: `sync = 'chronological-cut' in plan['on']`, passed to every step; the S1 / S2 scene cache keys carry
  `@sync` (the scenes are compiled with the flag, the modules and S3 caches are option-off builds and unaffected). The record
  (`.sf3sync.json`) gets `image_has` = {campaign_select, synchronology, scenarios}. The item stays core and on by default in the
  Definitive template (DECISIONS 20 Nov: "a campaign on the Definitive disc", "its own entry, at the top"), so no template change.
- Catalog: `chronological-cut` and `new-opening-menu` available (the Synchronology's description gains the phase 1 note, in
  wording.xlsx). `campaign-s1/s2` stay planned (O86).
- `build_contents.py`: `image_facts` reads the record, the image step's `image.txt` and the `flags.txt` files; those beat the
  catalog's labels, and `warnings` puts a line at the top when plan and image disagree. Reason: CONTENTS said "Campaign select off"
  and could not see the Synchronology on an image that had both.

## 25 Nov 2026, syncsave: the Synchronology's save (playtest P14, P15)

- **Cause.** The cut's game state keeps the version word of its first new game (the portal into S2's 46.1 writes S2's 0xF321;
  later first entries keep the game state, ENGINE_NOTES), and the Synchronology's file (round 31: SF3SYNC_nn with the
  campaign block) was not built. So a save as Synbios in S1's Saraband church was SF3DEF2_01, "Scen. 2", without the
  campaign; Continue took the bank by the word (S2, single scenario) and played S1's row 44 from S2's table: X1BTL237, the
  Trials' end, S1's game state on it (Medion's sprite, "Synbios" from leader byte 0). Reproduced on the playtest image with
  `emu/sync_save_play.py` (Work/tmp/syncsave/repro25b/s1b: SF3DEF2_01 word 0xF321, Continue -> bank 2 scene 44, mode 0).
  "Lv" at x 72 met class names over 60 pixels (Swordsman 70; the widest 93).
- **Where the fix lives, and why there.** The layer has 36 bytes left, so nothing in it: (1) X039's `su_save` writes the active
  bank's word at +8 / +12 while the campaign's mode is the cut's and a new helper `su_camp` appends the campaign block (id 2);
  (2) `su_prepare` (before the records unpack over the blocks: the only point where the block is still in the buffer) copies a
  cut's block into `bank_campaign` and otherwise marks it unread (version 0); (3) X002's `x002_load` passes the layer its own
  campaign instead of 0 (`BANK_SYNC && OPT_SAVE_UNIFIED`), so `bank_after_load` keeps a restored campaign (its self-copy is a
  no-op) and clears an unread one to the word's bank as before. The alternatives were a stash for 2,636 bytes that survives
  the unpack and X002's load (none: the buffer is the unpacked records, the monster RAM is cleared by X002's load, X039's
  tail holds code, the stack would go ~2.6 KB deeper than any measured depth) or a layer change (no room). (4) X032: the cut's
  saves are SF3SYNC_nn (scenario digit `SU_SYNC` 5 in `x032_save_menu`; the one Continue's third prefix; sizes as every
  unified save), the slot only an SF3SYNC file. The name is written by X032 (`x032_prefix`, inlined at the prefix's call
  sites), not X039's `su_prefix`: that pin (0x060C1650) has 80 bytes to the next pin (`su_sum_add` 0x060C16A0), and with
  the SF3SYNC case it took 104, so the relink refused X039 ("pinned functions or islands overlap") in the first rebuild.
- **Every save of the sync build carries the block** (the user's one-size rule): 21,516 bytes, 372 blocks; a single
  scenario's block is ignored on load (mode single), so those games load exactly as before.
- **The details row** (`x032_fm_detail`, under OPT_SAVE_UNIFIED): "Lv" 72 -> 109, the level 88 -> 125, "Scen." 0x8A -> 147,
  from the measured widths (all text banks of the all-in-one, each with its own font: S3's root, S1's and S2's folders share
  the 107 class names; widest 93). Same instruction count (immediates under 128 or pool words as before).
- **Byte identity:** BANK_SYNC off compiles every addition out (`#ifdef SU_SYNC`, `#if BANK_SYNC && OPT_SAVE_UNIFIED`); the
  layout is SAVE_UNIFIED-only. X039's mark for `su_camp` is 0x060C15A8 (sg_apply's old place, 156 bytes; relinked only),
  `x039_map.json` lists it.
- **Proof:** `SAVE_FORMAT.md` 11.1.4 (real play on the rebuilt all-in-one, Work/tmp/syncsave: Synbios's and Medion's
  saves PASS, the cut going on through switches 4 and 5 after the load; sh2emu PASS). fitcheck S1 S2 ALL, on and off: FIT
  (X045 8 / 172, X001 188, X035 288, X003 868 / 1,796 spare), ident: 35 switches-off packed modules equal the baseline. The
  sync image: layer 15,564 of 15,600 (unchanged), X039 9,014 free (9,318 before), X032 2,990 (3,270), X002 884 (888).
- **`emu/sync_run.py`:** a frame can end inside a switch, after `bank_enter` wrote the bank byte and before
  `bank_transition` sets the done bit; the run from a loaded save stopped there ("the bank changed without a switch") although
  the switch was right. The check now waits one frame before it counts.

- **26 Nov 2026, sh2emu: cache purge writes change no memory.** Writes to the SH-2 associative-purge area (0x40000000-0x5FFFFFFF) and the cache address array (0x60000000-0x7FFFFFFF) only invalidate cache lines on the hardware; sh2emu folded them onto RAM (norm), so the purge routine 0x0600F0B4 zeroed the lines it purged. Now a no-op (the write hook still sees them); `SH2.PURGE_WRITES_RAM = True` keeps the old behaviour for older captures. C-vs-original comparisons run both sides in sh2emu, so they were consistent; anything compared with Beetle or hardware at purged addresses could differ before. Found by the SF3PC session (its cd944ad). Tool tests 43/43.

## 26 Nov 2026, the build cache (tools/decomp/buildcache.py)

- **Why:** the queue ran one image build at a time and each took 19 minutes (all-in-one), 11 of them recompiling the three scenarios'
  scene files and 4.5 writing the image, although agents' builds differ from main in one module or one tool. The banks_cache keys whole
  folders by coarse inputs, so any tool or C change redid everything.
- **What:** results are kept by a SHA-1 of exactly their inputs (docs/BUILDING.md, "The build cache"): `hybrid.build` (module and
  scene-file packed builds, EFFECT blocks, PD modules: key = `gcc -E -P` text with the build's flags, the raw source and its
  includes for the ENTRY/KEEP marks, the original's bytes, base/ovl, symbols, pack flags, `option_index` header names, HYBRID_* env,
  hash of hybrid.py + disasm.py + option_index.py + buildcache.py, toolchain exe size/time), `relink.relink` (generated source and
  report with the build folder masked, original, symbols and function map, preprocessed text), and the module relink's compile
  (`relink_modules`, `cc`: preprocessed text + flags + tools). The scene files' symbols are the file's own variables (scenes.resolve),
  the engine addresses reach the C through headers (preprocessed text) and `FN()` numbers, so a relayout of the engine changes a
  scene file's key only if its text changes. A worktree, build copy or output folder is never in a key (`#line` paths reduced to file
  names), so all of them share. Atomic writes (temp + rename), body SHA-1 checked on read, 1.5 GB LRU prune, off with
  `SF3_BUILD_CACHE=off` / `SF3_BUILD_FRESH=1`. The builder points it at `<data folder>/build_cache` (recipes.build_cache_dir).
- **Side effects handled:** `hybrid.py` is in the `port` stamp's closure (scenes.py imports it for the compile only), so editing it
  would have made every Work/port stamp stale: `cachestamp.KINDS['port']` now `skip`s it and the stamps were re-adopted once
  (`cachestamp.py adopt`). Worktrees that predate this change compute the old hash and see STALE until rebased
  (`SF3_ALLOW_STALE=1` meanwhile). `tools/disc`, `tools/port`, `tools/data`, `tools/text`, `tools/sh2` are in the from-disc folder's
  key (workdisc.DATA_TOOLS): not touched, or every build would remake its work folder.
- **Image write:** `iso_patch.build_sector` (EDC/ECC) 0.62 -> 0.22 ms a sector (ECC for all 86 P / 52 Q columns at once with
  `translate` on big-integer XORs, EDC slicing-by-4), identical bytes: 600 random sectors against the reference
  (`build_sector_ref`) and 4,300 sectors of the finished 2026-11-25b Definitive image rebuilt from their payloads.
- **Proof:** `tools/decomp/buildcache_check.py` (off / cold / warm over a sample of S3, S1, S2 scene files, plus relinks): all
  three identical on 103 / 97 / 115 compared files; cold 33-43 s, warm 2-4 s (vs 61-70 s off) per disc sample. Module relinks
  (X018 X013 X017 X014 X003, `--relax`): identical off / cold / warm. A one-module edit (a function appended to x018.c) missed only
  X018 (X017, X013 hit). 8-process stress on shared keys: no bad read, no stray temp file.
## 26 Nov 2026, port-3b: playtest P10 (Gracia in S1's "Prince Medion's army") and P11 (Garosh)

- **P10 cause (8fc9e234, charmap.possessive):** S1's dialogue code 28 (0x1C) is the possessive and takes no parameter: S1's X003 expander
  (0x060376B8, jump-table case 28 at 0x06037972) puts an apostrophe and an "s" unless the last character put (0x06039450, set by
  0x06037A3C for every expanded name or number) is s or S. S3's code 28 takes two parameters (x003_expand: a name of a length), so in
  the unified engine "Prince {Medion}{28} army" read the two text codes after it (" a") as a character and a length: 0x20 -> character
  31 = Gracia, hence "Prince MedionGracia army". The port copied the code through. Five S1 lines; S2 has none. The port now writes it as text
  ("'s", or "'" after s/S) before name_codes; a 28 not right after a name code stops the port. (Reading S1's text with
  `x5lib.codes_to_text` shows the code as {001C}{..}{..} because CTRL_PARAMS holds S3's parameter count.)
- **P11 (bad669a3 + this merge):** the user's rule: Garosh unpromoted = his S1 monster look, first promotion and Innovator = S3's art and models.
  Only S1 battle 2 fields him (battle_units.csv: X1BTL102 table 1 slot 27, monster 0x5A; no S2/PD battle does). In S1 content he is unpromoted:
  own combat model X8PC790 (model 0xd9; the combat test shows 0x20D9 in all 9 combat scenes with 0x5A, no fault), own map set CBE15.CHP
  (sprite 0x122, 40 x 40) and a HUD figure made from CBE15 (port_scenes took only .CHR sheets, i.e. XB101EV.CHR, his first promotion; now .CHP
  monster sets first). S2 keeps S3's party Garosh (character 0x24 tier 1: S2's look is his promoted one). Where the S3 party Garosh appears
  (promotion tiers 1 and 2) it is S3's art and models. Spiriel and the other S1 party members: unchanged (S3 models, the user's answer).
- **Old-image finding:** in the 25 Nov S1 image (b8c6c7c7) battle 2's Garosh instance reads 48 x 40 for his first moving frames (XB101EV's size,
  both sheets with id 0x122 are resident) and then 40 x 40; the VDP1 texture of his sprite is one constant frame (hash 328f1c, CBE15 frame 7 by
  near match) over 60 frames while he moves and stands: no animation. Whether the new image fixes that is in the port-3b report.
- **Proof:** port folders regenerated through the queue (S1/S2 + data) equal a from-disc `fromdisc_proof.py quick --steps port` run
  (S1bank 582 / S2bank 642 files, 0 differing); S1 and S2 Definitive Standalone built from disc (fromdisc_proof build, 30 and 32 min), boot checks pass.

## 26 Nov 2026, qol-ui: Weapon XP and Sprite Portraits (round 37)

- **Two switches, on in the Definitive preset** (Quality of life): WEAPON_XP (X017 `x017_page_class`) and SPRITE_PORTRAITS
  (X002 `x002_portrait`, X017 `x017_npc_face` / `x017_face_draw`, X022 `x022_portrait_open_face` / `x022_face_status`;
  the shared code in `decomp/include/sprite_portrait.h`, static inline: a module including it for the macros gets no code).
- **Sprite portraits are made at run time, not by the builder.** The 11 Nov words said "Made by builder from player discs";
  the engine already has every unit's map sprite in RAM where it is drawn (X005's directory, the sheet in work RAM-L), so the
  picture is decoded from there (1ST 0x060130F0 into X005's upload buffer 0x060B0000, read at once) and composed in C: no
  file, no face-table entry, no FACE64M slot, nothing for the builder to write, and every scenario (S1/S2 banks, the PD)
  gets it from the sprites it already loads. The face number 0x4000 + sprite id is a marker no table holds.
- **Switch-off identity needs `#if` in two X022 functions.** `if (OPT(SPRITE_PORTRAITS) && ...) {...} else {original}` in
  `x022_portrait_open_face` changed three bytes of the switch-off build (GCC turned a loop test the other way round). The
  structure is `#if OPT_SPRITE_PORTRAITS` + `if (OPT(...)) {...} else #endif {original}`: the switch-off source is the
  original's block, and a PC build with the code compiled in still tests the run-time flag. Same in `x022_face_status`.
- **Packing:** the switch-on packed X017 and X022 don't pack (`x017_face_draw` 1,052 bytes for a 340-byte slot, X017's
  largest free part 172; X022's open 3,184 for 2,292): the image pipeline packs with `--pack-keep` and relinks, which lays
  them out freely (relinked S3: X017 2,048 bytes free, X022 1,608, X002 1,472). The switch-off packed builds are identical.
- **Tests** (Work/tmp/qolui: qoltest.py drives Beetle, analyze.py checks a saved state without the emulator, glyphmatch.py
  reads X003's 16 x 16 character textures against the bank font): X003's character elements keep no code, so the drawn
  text is read back from VDP1 by matching the stroke (nibble 1-2) to the 1-bit glyph; the earlier matcher (any non-zero
  nibble) read 3 as 9 and 8 as 6. Modules loaded from the disc in battle (X017, X022) were tested from an image copy with the
  relinked files quick-patched in (Work/tmp/qolui/img); X002 (resident) installed packed into the state.

- **26 Nov 2026, jobq: jobs run through tools/jobq_exec.py**, which leaves each command's exit code in Work/jobq/<name>.rc. A restarted runner adopts the jobs still running by pid and, when one ends, reads its exit code instead of marking it "process died" (on 26 Nov three finished builds were marked failed after a runner restart and their dependents dropped). Tested: adopted jobs ending 0 and 3 are marked done / failed and the dependant runs. Jobs started by an older runner have no .rc file: restart the runner only when the queue has none running, or check their logs.
- **26 Nov 2026, the build cache proven on whole images** (O90): S2 and all-in-one images byte-identical off / cold / warm.

## 25-26 Nov 2026, P12: Unpromoted Audio's themes resident (branch p12-theme, O84)

- **Cause:** Unpromoted Audio (FIX_UNPROMOTED_MUSIC, X007 `x007_unit_sound` 0x06056698) plays 0x01 / 0x03, which S3's sound layout
  keeps in a loaded group (28: STAFF.SEQ #0 / #1 with F_HONE.TON) where S2's SOUND.DAT had them resident. The S1 / S2 Standalones
  don't have the item (it applies to S3), so they play the resident promoted track; in the all-in-one each unpromoted
  character's combat read STAFF.SEQ (+F_HONE.TON) at its start and the map's group back at its end (+92 frames a combat).
- **Choices:** (1) resident, not cached: no work RAM is free for a copy (RAM_SLACK), and sound RAM has one free run, the
  driver's area-list room 0xA000-0xAFFF past its one map (read only to 0xA0FF; zero in 1,321 states; code of both drivers checked),
  enough for STAFF.SEQ's first 2,744 bytes (songs #0-#1 use tone bank 0 only, so F_HONE.TON is not needed). 0x7E000-0x7FFFF
  looked spare in the area map but holds movie sample data. (2) A new SEQ bank 4 in the area map rather than growing bank 2:
  no copy or offset rewrite of SOUND.DAT, nothing changes for other songs. (3) Under the existing switch: the songs come with the
  fix, so switch-off builds stay identical and the S1 / S2 Standalones (no fix) are unchanged. (4) Filled at the start-up by a
  2-sector partial read (+16 frames once at boot), checked (song #2's offset must be 2,744) and guarded at play time by
  bank 4's count word, so an old state or an unexpected file falls back to the CD path.
- **Code:** decomp/s3/1st.c `s1st_sound_init` (map entry before the end entry in SOUND.ENV's buffer; STAFF.SEQ's prefix to
  0x060A0000, count 2, `sl_area_load` kind 1 id 4) and `s1st_sound_pump` (group 28 songs 0-1 -> group 0's path, SEQ bank 4).
  ALL relink: init 560 bytes (was 456), the pump 1,768 (moved, jump at its address); 1ST 8,188 bytes free.
- **Proof:** fitcheck S1 S2 ALL --off --ident: all FIT, spare bytes unchanged (X045 8 / 172, X001 188, X035 288, X003 868 /
  1,796), 35 switches-off modules equal the nightly baseline. Rebuilt all-in-one with the Synchronology (Work/tmp/p12/img),
  boot PASS (~1,080 frames), the sync run to S2B1's end with Work/tmp/p12/p12wrap.py (loadtime's wrap.py plus the sound
  driver's state): player combat entry+exit 196 f (n=4, was 290), no STAFF / F_HONE / S2COMN1 reads, song player 0 on
  bank 4's song #1 at each 0x03, the map's group kept (ENGINE_NOTES "Unpromoted themes resident"). The S3 Standalone has
  the same code under the same switch and was not rebuilt.

## 26 Nov 2026, widescreen B (branch widescreen-b)

- **26 Nov 2026, widescreen B (`OPT_WIDESCREEN_3D`, catalog widescreen; branch widescreen-b).** The 3D is widened at the one
  place every camera is made, 1ST's `sgl_look_at` (ENGINE_NOTES "Widescreen B"): the slave's projection is hand-written
  assembly (not in our C) and the VDP1 command writers carry 2D and projected 3D alike, so neither can tell them apart.
  The camera's x scale makes SGL's lighting (the matrix transposed) take the 3/4 too; the two consumers of a light in
  1ST scale its x by 16/9 (the lights the game makes through the camera carry the 3/4 once), and the one light the game
  hands over as it stands (light table 2: X014, X044, block 17) takes the 3/4 at its producer, so the rule in 1ST stays
  one rule. Switch code as `if (WIDE_3D_ON)` (decomp/include/widescreen.h: `OPT(WIDESCREEN_3D)`, and 0 under PLATFORM_PC
  whatever the switch, since SF3PC renders wide itself); the switch-off objects of 1ST, X006, X014, X044 and block 17 are
  byte-identical to main's. A forward declaration of an ORIG function puts its section earlier in the object (same bytes,
  another order), so `sgl_look_at`'s declaration of `sgl_matrix_col_scale` is a plain one. C (the narrowed 2D) adds OPT_WIDESCREEN_2D beside it,
  with the same WIDE_X. `tools/decomp/fitcheck.py --with NAMES` adds switches to the template's defaults (a Tweak off by
  default checked for room).
- **Testing a 1ST change in real-play states without installing 1ST** (Work/tmp/wide/test/wtest.py; copies in
  Work/reports/widescreen_b_2026-11-26/): the branch's 1st.c compiled with the switch 0 and 1 (the hybrid's flags), the
  changed functions and every C function they call linked at a free address in cartridge RAM (written into the state
  blob: Host.write reaches work RAM only), and the originals' entries jumped there; a module function the same way with
  its calls left to the originals (X014's `x014_model_render`). The switch-0 copy reproduces the original's frames
  (matrices and VDP1 lists identical in state 22), so 0 against 1 isolates the change. VDP1 commands are matched by
  (control, mode, texture, size) and vertices at x * 3/4 (3D) or unchanged (2D); the lighting by each matched command's
  gouraud entry. The undrawn-ground check casts every 8th screen pixel through the camera onto the height map and tells
  the block it meets against X006's 64 places (`geo.py`; X006's own rule for a block keeping its place, a textured cell
  not hidden, agrees with its places on 96-100 % of the window's blocks).
- **Emulator tests outside the queue (26 Nov, widescreen-b):** with two 7-slot builds running the runner's CPU target
  held every 1-slot job back for hours; the 1-core Beetle tests ran directly at Windows' idle priority (they take only
  spare cycles), the jobs dropped from the queue with that note. The fit check, the image and the story run stayed queued.

## 26 Nov 2026, widescreen C phase 1 (branch widescreen-c1)

- **26 Nov 2026, widescreen C phase 1 (`OPT_WIDESCREEN_2D`; catalog widescreen, setting "windows").** X003's windows,
  their text, images and the HUD windows are narrowed by rounding each corner `x003_task` has just made (x = (3x + 2) >> 2,
  types 1, 2, 16-23) and the windows' projected corners in `x003_task2` (40 + round(x * 3/4)), not by the study's one
  `sgl_matrix_scale(3/4)` on X003's matrix: SGL's translate rounds down at every step, which put parts up to 3 pixels off
  and apart (ENGINE_NOTES "Widescreen C phase 1"). Cost with the switch: x003_task +20 bytes (a call), the helper
  `x003_wide_corners` 48 (HELPER 0x0603A450, x003_task2's dead tail; under `#if OPT_WIDESCREEN_2D`, a whole function),
  x003_task2 +48.
- **X003's relinked engine has 28 bytes before the pinned helpers** (Definitive + both widescreen switches): the relink
  lays X003 out in the original's order and FIRST_PERSON's / EXTENDED_SPECIALS' helpers stay at 0x06038600-0x06038788
  (other modules call them by address). With the corner rounding inlined in x003_task (+68 bytes) x003_char (952 bytes)
  no longer fitted before 0x06038600, went past the pins and x003_glyph (pinned 0x06038CA8), leaving 2,400 bytes unused;
  the code then ran into the scenarios' items' text hole and the fallback (`layout_fit`, biggest first) can't place
  x003_window_colours, since only 0x06036A04-0x06037000 is outside X009's overwrite (the boot movies' player) and the
  bigger functions took it: fitcheck S1 S2 ALL failed (job wc1_fit). As a helper call, x003_char ends at 0x060385E4.
  OPEN_ISSUES O104.
- **Switch code as an expression where an `if` moved the switch-off code**: `if (WIDE_2D_ON) ...` after x003_task's
  chain of element types changed GCC's block order in the switch-off build (same size, other bytes), as did an inline
  function in the `if`. `(void)(WIDE_2D_ON && x003_wide_corners(cmd, t));` (the helper returns 0) is
  folded away as the code is read, and the switch-off object is byte-identical to main's. Still `OPT()`, so SF3PC's
  runtime flag works the same; x003_task2's two sites are plain `if`s (identical).
- **The builder ties the two switches**: WIDESCREEN_2D is the widescreen item's setting "windows" (`setting_switches`:
  original 0, narrowed 1), and the item always carries WIDESCREEN_3D, so the 2D switch is never built without the 3D.
  The C doesn't refuse 2D alone (a test build may want it). The setting's default is "original" (B as it was) until the
  user decides whether B stays selectable beside C and which is the default (reported, not chosen).
- **Testing X003's tasks in real-play states** (Work/tmp/widec1/test/wc1test.py, wc1cmp.py; copies in
  Work/reports/widescreen_c_2026-11-26/tools): the two tasks compiled with the switch 0 and 1, linked in cartridge RAM
  with their calls left to the module's originals (widescreen-b's wtest.blob, follow=False), the task starts jumped
  there, B's 1ST/X014/X006 C added for the full C picture. Since the switch is installed into a running game, every run
  (the original's included) marks the open windows' elements to be made again (+46 &= 0x7FFF) and the spans rebuilt
  (*0x0603C860 = 1). Checks: each element's command against its address in the switch-off run (x exact, y equal), the
  same command in VDP1's table, the span table, and VDP1's other commands unchanged.

## 26 Nov 2026, pc-ground-1: 1ST's last hand-written pieces in C for SF3PC (requests item 5)
- **Which pieces get Saturn C and which a PLATFORM_PC path only.** A piece named by address from the decomp's C
  (CALLF, FN1ST: the modules', scenes', effects' and 1ST's own calls) with an ordinary calling convention is C on the
  Saturn too, tested with funcdiff, so both builds run the same C: the setters 0x0600A234 / A23E / A268, the halvers
  0x0600D114 / D11C / D124, the 64-bit root 0x0600FAB4, palette set-up B 0x0600FEAC, GFS's 0x0601C8BC, the distorted
  sprite 0x06005708 (with its tail 0x0600F70C and the reserve 0x06016F6C inline), the matrix push / identity /
  diagonal 0x06015676 / 0x0601568A / 0x060156D8, and the SCU-mask change 0x0602137C.
  The compiler's runtime (0x06020C6C, 0x06020D3C-0x0602111B: the shifts, SHC's fixed shifts of r4, the divides, memset,
  memcpy, memcmp, the string compare, strncpy) stays the original's code on the Saturn. SHC's code depends on its
  register conventions (the divides use only r0-r3; the fixed shifts return in r4 and leave r0), and the project had
  left the runtime binary by design. Its C (`decomp/s3/1st_rt.c`) is compiled only under PLATFORM_PC (and
  PLATFORM_PC_TEST for the test), so the Saturn bytes are unchanged.
- **Testing C that a packed 1ST can't place.** A packed 1ST keeps 0x06005708 original for want of room: its C is 504
  bytes against a 216-byte slot, and the largest free part is 60. It is still C in the relinked engine (relink links
  kept-original functions as C), so the images run it. A non-packed 1ST no longer builds (`.orig.0x06004440`: no room
  for the 12-byte jump). `emu/pcground_test.py --blob ADDR` therefore compiles 1st.c and links those functions at
  0x060E8000 (free RAM in the states), with every other ORIG section at its own address. Each call is made from the
  same memory, once to the original at its address and once to the C there. `--rt` does the same for 1st_rt.c alone.
  `--captures` replays the game's captured calls that way.
- **Dead pieces left as they are**: 0x0600A5D6 / A60E / A642, 0x0600F114, 0x0601571A, 0x06005828, 0x06016F6C. Each
  has a register convention, and every caller is C that does the work itself, so the PC never reaches them. A packed
  1ST still calls 0x0600A5D6-0x0600A642, because it keeps 0x0600A2A0 original; those bytes must stay.
- **Item 6 not started**, as briefed: the slave dispatcher with its handlers (0x060158A0 / 158CC / 158DE / 15AF2 /
  15D58 among them), the polygon-command handlers 0x0600E984 / EAC4 / EB22 / EB88, and the cache-on 0x06015B80. The
  slave's start 0x0600FFC0 is the platform's.

## 26 Nov 2026, port-4: stale port folders regenerated, P10/P11 proved on current data

- **Stamps.** `Work/port/S1bank`, `S2bank` and `PDbank` (stamped by tools of 858f1b31 or none) were regenerated through the queue
  (`port_for_banks.py` S1, S2; `port_pd.py`; 2 slots each, 8 / 4 / 2 min) into `Work/tmp/port4/regen*`, then swapped in (banks
  replaced, `port/S1`, `S2`, `PD`, the xlate files and `decomp_build/S1|S2/originals` merged over). The old banks, xlate files and
  originals are in `Work/port/_old_port4` (deletable once these proofs are accepted). `cachestamp.py check` lists only S1bank and
  S2bank by default; PDbank was stale too (`cachestamp.check(folder, 'port')` shows it: None = fine now).
- **Fit check** without SF3_ALLOW_STALE (`build.py fitcheck S1 S2 ALL --off --ident`): FIT; tightest X045 8 bytes spare (172 with
  the switches off), X001 188, X035 288, X003 868 (1796 off); 35 switches-off modules equal the baseline.
- **From-disc vs copies** (`fromdisc_proof.py`, Definitive Standalone S1 and S2, built from the worktree of main 71303e9f; the first
  run from the main checkout failed: `project_root()` walks up from `SF3Sync/sf3sync` and finds the wrong folder, so the disc paths
  came out as `SF3Sync/SF3Sync/...`: run proofs from a worktree). Boot checks PASS (S1 title scene 43, S2 scene 2). The images are
  NOT bit-equal, and the whole difference is one input that only the copies have: the user's Negate tile
  `Work/reference/user_art/earth_icon_base_blue.png` (tools/text/earth_icon.py `tile_path`), which gives the item-text step
  (tools/text/item_text.py, RESISTANCE_ICONS) an Earth icon in the text banks' glyph table (8 glyphs, 192 bytes a bank). Checked file
  by file (`Work/tmp/port4/tools/cmp_earth.py`): S1 1,509 files identical, 76 text banks equal in every string and the font and
  differing only by those 8 glyphs, 1 bank (`_ST02E1`) too long with the icons in the copies image so it keeps the word "Erth"
  there; S2 1,425 identical, 83 text banks as above, and 1ST.BIN, whose relink (the high-1ST step) lays out differently because the
  text banks' sizes differ (8496 vs 8520 bytes free, 605 vs 603 functions at a new address). A strict equality proof needs the tile
  given to both sides: `SF3_EARTH_TILE=<copy of the tile inside the proof root>` for the from-disc build (the deny trace allows the
  root); not run (two more builds, 30 and 50 min). Everything else the copies read from `Work` equals what the tools make from the discs.
- **P10 on the new S1 image.** The text bank `_ST02F1.BIN` string 2407 (S1's "I wish I could transfer to Prince ... army", X5SARA5
  2098 on the disc) decodes as `Prince {0011}{0015}'s army.` (S3's name code with parameter 0x15, then literal text; before the fix the
  string held S1's code 28 and S3 read two following text codes as a name). The message window could NOT be read from a state: the
  soldier's line is shown only at an earlier story stage than the first state after the opening (the scene 51/52 talk targets there
  show the attack stage's lines), and a test that rewrites the talk rows to message 0x832 (Work/tmp/port4/tools/msg_probe.py, the
  stream buffer 0x0603C660) did not make the game type it. Open: a state from the pre-attack stage (a save from Work/saves).
- **O91 (Garosh test): the test.** `garosh_sprite_test.py map` now near-matches the texture and saves states at the first 12 moving
  frames; on the new S1 image PASS: 10 moving frames, 8 of 10 states show CBE15 frames 13, 14 and 15 at 1.00, XB101EV's set never.

## 26 Nov 2026, pcstory: scene-C slips from SF3PC's story run (branch pcstory; SF3PC requests 14-18)

- **call_args counts every export slot** (`tools/decomp/call_args.py` `module_slots()`, `file_counts()`): the register
  check (`call_args.py` without options, 8 Nov) knew an engine function's argument count by its own address and at the
  0x06070000 slots only. A scene calls most engine code through export thunks, and every call through another module's
  thunk was skipped, which is how X027's blacksmith (export 0 at 0x06078000) and X026's deposit (export 3) kept a
  dropped argument in 22 S3 calls. Now each module's export table is read (the base from Work/S3/<module>.BIN.setup,
  the counts from its C); where several modules load at a base the file's own one counts (its Ghidra .setup:
  0x06054500 is X007 in battles, X008 in the field), at an overlay base (scene_pipe's OVERLAY_BASES: 0x06078000,
  0x06088000, 0x060A0000, 0x0028C000) the largest, and the original's registers decide as before (the run set from r4
  up). The fix text of a call through a cast (`((s32 (*)())0x060545FC)()`) no longer starts at the cast's parenthesis.
- **Not changed, and left for a later pass:** `--stack` still pairs a function's calls by count in the raw text, so a call
  inside a function-like macro or in a function whose C makes a different number of calls to the target than the
  original is skipped (X1BTL309's GO_TO_CELL, X1BTL328's RIG_MOVE). This session's one-off check expanded the macros and
  compared unpaired functions by their fewest pushed words (scratch, described in Work/runs/agents/2026-11-26_pcstory.md);
  folding that into call_args is OPEN_ISSUES O107.
- **Fixes toward the original change the packed S3 scene files, not the modules**: the fit check's ident (modules
  switches off) is unaffected; the S3 scene files X1SINKO, X1BTL309, X1BTL328, the 7 smiths' and the 14 HQ files'
  builds differ from main's, which is the point.

## 26 Nov 2026, widescreen 352 phase 1 (branch widescreen-352-p1)

- **One valued switch, `OPT_WIDESCREEN_352`** (0 / 1 (a) / 2 (b)), not a second switch beside B's: the user chose both
  352 variants as options beside B and C (DECISIONS 26 Nov). (b) is B's camera path with other constants, so
  widescreen.h makes `WIDE_X` / `WIDE_LIGHT_X` depend on the value, and with 352 on the switch decides `WIDE_3D_ON` (only
  2) and `WIDE_2D_ON` (never). That keeps the widescreen item's own `switches: [WIDESCREEN_3D]` and its "windows"
  setting valid in any mix: the build is one of B, C, (a), (b), never a 352 frame with C's narrowed 2D or B's 3/4 in
  (a). The constants are expressions of `OPT()` (`WIDE_W`, `WIDE_X1`, `WIDE_CX`, `WIDE_DX`, `WIDE_SPAN_MAX`,
  `WIDE_FB_ROW`, `WIDE_FB_PAGE`, `WIDE_MODE`) that fold to the original's literals when off, so the call sites need no
  `if`; under PLATFORM_PC `WIDE_352` is 0 (SF3PC renders wide itself). Switches off, B and C: the objects of 1st.c,
  x003.c, x006.c, x014.c, x044.c, block 17 and the four scenes are byte-identical to main's (sh2eb-elf-gcc, the
  hybrid's flags; Work/tmp/wide352p1/test/ident.py).
- **Testing**: the study's harness (Work/reports/widescreen_352_2026-11-26/tools/w352.py: the state patched to 352 the
  way SGL and `s1st_display_init` set it at boot) with the branch's compiled functions in cartridge RAM
  (Work/tmp/wide352p1/test/w352p.py) against the study's mock-up variants: the whole of VDP1's VRAM and frame buffers,
  VDP2's VRAM and colour RAM and SGL's register image compared, not pictures. The boot path itself (mode 5, the window
  calls, W0) only runs in an image (the images' runs, below).

## 26 Nov 2026, effargs: EFFECT.BIN's call arguments (O106, SF3PC request 20)

- **The slip.** `decomp/s3/effect/e66.c` (block 66, spell 0x32 Rockfall) called X014 export 49 through effect.h's
  `x014_exp49`, declared with three parameters, so `x014_hit_flash(side, a, b, c)` got whatever r7 held as c (the light
  table). The original passes 11 (`mov #11,r7` at 0x0604B282, the delay slot of the bf/s at 0x0604B280). effect.h's
  `x014_exp49` now has four parameters and e66.c passes 11. Only `e66_main_task` (0x0604B1F8) changes: 880 -> 884 bytes
  of C in its 912-byte slot, the rest of the rebuilt E66.BIN equal.
- **`call_args.py --effects`** (the scene scan never read decomp/s3/effect; the blocks' calls are prototyped CALLF
  macros, so a short declaration compiles cleanly): every built block (EFFECT_OUT) against the original, call by call,
  in every function the build replaced with C. Both codes are traced with `trace()` (data flow; the original's
  argument registers as set since the previous call). New in the trace for this: GCC's sibling calls (jmp/bra out),
  GCC's braf switches (byte and word tables, the bound from the state or a mov before the cmp/hi), SHC's switches split
  by a literal pool (bra to the jmp @r0) or bounded by a register kept from before a loop, tail-merged calls (one
  jsr for two callees: the joined register's values on the incoming paths), a helper's address GCC spills to its frame,
  1ST's shift helpers (no call: r4, or r0 and r5) and divides (r0-r3 only), and the function's incoming arguments
  passed on untouched. Calls pair by callee, identical ones first, then by the most agreeing constants. The callee's
  count: its C (1ST by address; X014's export slots by the slot's target in x014.c, all 133 entries, not
  disasm.exports' first 0x400 bytes; X002 and the other modules at a base of their own), a block's own function by
  what its original code reads or passes on to a callee that reads it, 1ST's library code by what it reads. Also
  every CALLF declaration shorter than the callee's C or the original's stack words. Two fixes in shared helpers:
  `reads_writes` counted `movt Rn` as a read (ef_handle_new seemed to take r4), `exec_one`'s add on a PARAM mark.
- **Results** (the 22 Nov build of every block, main's C): 5,662 functions, 24,315 calls of the originals. Missing
  arguments: 1, this one. Constants that differ: 0. Calls paired by count that don't pair: 4, all block 27's soft
  float (its dead library is left out on purpose, 13 Nov). Registers a callee reads that neither side sets: 2, blocks
  30 and 66's export 19 (`x014_anim_seek(m, id, frame)`): the original passes what `x014_anim_start` left in r6 (O114,
  ENGINE_NOTES). Quiet (`--all`): 1,115 registers the original sets past the callee's count (SHC's leftovers: e.g.
  r5 = 2/3/4 into ef_zoom_to(deg), which reads r4 only), 983 the C sets that the original doesn't, 176 callees called
  a different number of times with every register covered. effect.h's change reaches only e66.c's call; the full
  rebuild (queued: effargs_build, with `effects.py audit` and the scan on it) checks the other 68 blocks are unchanged.
- **Why the 13 Nov audit and funcdiff didn't see it.** `effects.py audit` compares the sets of block addresses each
  function's literals name (wrong binds), nothing about registers. funcdiff compares r4..r(n-1) and the stack words at
  every call out of the function it runs, n from the callee: here the export slot's target, x014_hit_flash, 4, so r7
  was compared, but only on the calls the captured states and the grid reach. Block 66's captures stop after 40 calls
  of the main task (frames 148-226 of the X046 fire) and the grid runs on the first; the hit_flash call is made once,
  in phase 0 on the frame the cast begins (+0xEA), which the captures miss (measured: effargs_cap fires Rockfall 50:0 on the original
  disc and sees `x014_hit_flash` once, at frame 166 of the fire, pr 0x0604B292, r4-r7 = 0, 0x30, 0xC3FF, **0xB**; effargs_fd66 runs
  effect_test.py 66 on the 22 Nov block and the fixed one: both end `72 functions, 0 differ`, the call isn't in the captured window,
  so funcdiff could not have seen it either way). funcdiff can be made to compare the argument registers at every
  call statically, which is what this check now does for the blocks; doing it dynamically would need a state on the
  frame of every call, which the captures don't give. Where a declaration is short AND the callee has no C (1ST's
  library), funcdiff takes the declaration's count (effect_test's `--nargs`), so a short one there hides the register:
  the static check counts what the callee's code reads instead.

## 26 Nov 2026, widescreen 352 phase 1b: scene files a switch changes, relinked; fitcheck builds them (branch widescreen-352-p1b)

- **The image builds' "X1HNEND2 can't be rebuilt with WIDESCREEN_352=1" was not the 352 change.** S3 X1HNEND2's packed
  build keeps `f_0605E32C` original with every switch off too (1,556 bytes of C for a 1,548-byte slot, the largest free
  part 320 of 1,976 free bytes); the switch-off images relink such files (decomp_image.py, O17), but the two paths that
  rebuild S3 scene files with switches (the builder's `recipes.build_scene_switches`, the all-in-one's
  `banks_build.all_s3_scenes`) stopped on any kept function. X1HNEND2 is the first file with kept code that a switch
  touches. The 352 change itself fits: `f_0605E174` 420 -> 424 bytes of its 440-byte slot; X1DAIDAI `f_0605E06C`,
  S2 X1HNEND `f_0605E06C`, PD X1ILLUST `f_0605E9E0` the same size at 0, 1, 2 and 2 + 3D + 2D (the new literal shares
  the pool's alignment padding). So no C change.
- **Fix: relink what the packing keeps** (`recipes.relink_scene`, `all_s3_scenes`): `relink.py NAME --out` from the same
  packed build (its source, report and HYBRID_EXTRA_CFLAGS); the relinked file and its .map go in the scene cache and
  the overlay folder (decomp_image.py counts an overlay file with a .map as relinked and accepts it grown); only a file
  that doesn't relink stops the build. X1HNEND2 relinked at 352: all 73 functions C, inside its region, no growth; the
  switch-off relink equals Work/decomp_build/S3/scenes/relink/X1HNEND2.BIN (pre-load lockstep passed, row 47).
- **fitcheck's scene step** (`scene_check`): with `--with` / `--enable`, the scene files whose C tests a switch the run
  adds (option_index; S1 / S2 their disc's, ALL also S2's and S3's) are built by `banks_build.py new <disc> --opt
  --files A,B` (new: only those files, into `new_opt/<disc>_files`, emptied first, not stamped; S1 / S2 each file
  relinked, S3 the kept ones, as the images do), one line a file: FIT when the packed build keeps every function in C or
  the relink was made. The plain run builds none (no cost); the scene step costs about 0.7 minutes for ALL (three
  files) on the builder's warm analysis cache. The PD Standalone is no fitcheck target, so PD's X1ILLUST is checked by
  hand (Work/tmp/wide352p1/test/scene_fit.sh).

## 26 Nov 2026, sync-phase2: the Synchronology's line cuts (the opening's meeting and the generals' conversation)

- **No layer code.** The layer had 36 bytes left; a cut needs none of it. The switch stays phase 1's (the move's
  transition): the leaving scene's own C makes the move at its cut line (`bank_cut_move`: the game state's scene and
  entry, mode 999 in region word 1) after writing what its skipped tail would have saved. The other half's mark is a byte
  of the campaign block that was padding (`BankCampaign.cut`, offset 58 without OPT_BANK_BATTLES, after `slot[]` with it:
  layout and size unchanged, so the layer's binary, the save format's size and SF3SYNC's block are the same). A switch to a
  set place (target "scene", no BANK_TR_RESUME) was already in `bank_transition`.
- **Arming by the table.** The scene C names each cut by the switch's done index from `decomp/include/sync_cuts.h`, which
  `tools/sync/switch_table.py` writes with the JSON (CUTS: the cut names the scene C knows; one no switch makes gets 255,
  never armed). `bank_cut_out(k)` checks the mode, k - 1 fired and k not, so a cut fires only where the table's switch will.
- **Entering in the middle by replay, not by reconstruction.** Placing the actors, camera, objects, tint, task and music as
  161 calls leave them (the 25 Nov plan's E2) would be per-scene state copied by hand; instead the scene's own cutscene
  runs from its start with X022's skip flag (the original's debug skip) holding the message to stop at, unseen (the display
  off, or the scene's own fade-in left out), moves and turns made at once (X005's move-to, turn-toward, face-each-other;
  X022's turn-to) and animation waits skipped (BANK_SYNC only), so its own code makes that state, flags and all. The
  skip's message is the C counter (the scene's say order), the stop check is in the three say functions, the scene may
  stop it at its own point (the generals' blackout: the flag cleared, so the ticking plays), and X022's cutscene end turns
  the display back on if a skip never met its message. The first proof run without the instant moves and turns took
  1,102 frames unseen for the meeting and 756 for the generals (mostly turns, script moves and camera glides).
- **The packed scene build is the limit, not the relink.** S2's packed build refuses a function whose option code outgrows
  its slot ("would stay the original's code but carries build option code"), and the image build then stops (the relink
  needs the packed build's report): X1S2SRM1's conversation (`f_0605EAF0`, 104 bytes spare in its 8,392-byte slot) and its
  set-up (`f_0605EA00`, 4 spare) were over. So the skip starts in the set-up, the screen is kept black by leaving the
  conversation's own fade-in out (no display call), the cut's move is the scene's exit 1 from slot 5 (region word 1: the
  field returns it at once) instead of the scene and entry, and in the sync build only the set-up's eleven put-away actors
  are a loop (the same calls, another order): 8,372 and 236 bytes.
- **The meeting's S2 half starts at once:** X1SAR_W's slot 5 sets region word 0 = 10 (cell 10's event), which also keeps
  `x008_field`'s arrival fade off, so the screen stays black from S1's cut into the replay.
- **Byte identity:** every addition is `if (bank_cut_*(...))` / `if (FF_ON)` with constants 0 without BANK_SYNC; the four
  files' objects compiled without BANK_SYNC are identical to main's (with and without OPT_SCENARIO_BANKS; Work/tmp/sync2/cc_check.py).

## 26 Nov 2026, pcreq21: the build record's commit and per-file stages (SF3PC requests 21-24)

- **Where the facts come from.** The image step (`banks_build.image`, `image_pd`, `image_all`) is the only place that knows
  which build each file on the image is, so it writes `image_files.json` beside image.txt (`image_files`): per built file
  the stage folder, layout and map; the builder's record (`recipes.write_record`) and the nightly's PD record
  (`recipes.write_tool_record`) carry it under `build` with the commit (`source_facts`: git HEAD, the changed tracked
  files, the copy's decomp/ SHA-1). The alternative, the recipe working it out from the work folder afterwards, is what
  SF3PC's image_units does today (byte distance to choose relinked or packed, banks_build's rules for two flags).
- **Exact flags without touching the cached stages.** Stages whose compile flags are more than their switches write
  `cflags.txt` (`write_cflags`): the relink, cart1st / high1st, the layer, the Bestiary (bestiary_build.py), EFFECT.BIN,
  SOUND.ENV, the all-in-one's Campaign select and S3 switch scenes. The scene builds the builder caches (`_cached`:
  new/modules, new/S3, new_opt/<S>) keep using their `flags.txt`, which equals their HYBRID_EXTRA_CFLAGS, so cached builds
  made before this change still give a complete record. None of BUILD_TOOLS changed, so no cache key moved; the image
  bytes don't change (new files beside the stages only).
- **The two "middle" manifest entries are data** (ENGINE_NOTES, 26 Nov): `banks_build.DATA_WORDS` moves them to
  `data_words` in the relink manifests banks_build writes. relink_modules.py itself was left alone (a BUILD_TOOL: every
  builder cache would miss once for a label).
- **The HQ Bestiary's map was kept already** (`bankfiles/bestiary/bestiary.map`, beside X004.BIN, bestiary.txt); the record
  now names it with the overlay's exact flags.
- **PD:** a builder recipe needs more than a recipe (the PD's from-disc folder in workdisc: `pdstand/base` and the port
  from the player's PD disc, a template without the S3 disc: PD_STANDALONE.md phase 6), so the template stays `planned`;
  the nightly's `img_pd` writes the builder-format record instead.
- **Original S1/S2 saves (request 24):** not a Saturn bug; options.h's comment had stage b's "refused until the conversions
  are built". Fixed to stage c's state (comment only). `emu/save_original_play.py` continues a real original save on a
  Standalone in Beetle and compares RAM with save_unified.py's widening model.

## 26 Nov 2026, widescreen 352 phase 2: the builder's setting (branch widescreen-352-p2)

- **One setting beside "windows"** (the user: "Sit beside, not replace"). The catalog maps one choice setting to one
  switch (`setting_switches`) and has no conditional settings, so 352 is a new choice setting `width` on the widescreen
  item, between "shape" and "windows": `320` (default) / `352-a` / `352-b` -> WIDESCREEN_352 0 / 1 / 2 (0 stays out of the
  build: `item_switches`). WIDESCREEN_3D stays in the item's `switches` and "windows" keeps WIDESCREEN_2D; with 352 on the
  C decides both (widescreen.h `WIDE_3D_ON` = (b), `WIDE_2D_ON` = never), so the plan may pass WIDESCREEN_2D=1 beside
  WIDESCREEN_352 and the build is the 352 one (phase 1: 352 = 1 equals 352 = 1 + 3D, 352 = 2 equals 352 = 2 + 3D + 2D in
  every object). No conditional UI: the help texts say "windows" applies at 320 only.
- **Wording** through `wording.set_many` (Work/tmp/wide352p2/test/wording_352.py): `item.widescreen.setting.width.label /
  .help / .choice.320 / .choice.352-a / .choice.352-b`, a sentence added to `setting.windows.help` and a paragraph to
  `description`; every one marked in the Notes column as a placeholder for the user's wording.
- **Test:** `tools/builder/test_widescreen_settings.py` (plan() on the Definitive template: off, B, C, (a), (b), (a)/(b)
  with "narrowed", an unknown value falling back to 320, the manifest check refusing a mapping with a choice left out).
- **Not measured:** data/codespace.json has none of the widescreen switches (WIDESCREEN_3D, _2D, _352), so the code space
  bars leave them out until the next re-measure, as the other unmeasured switches (OPEN_ISSUES O117).
  The merge gate's fit checks for the builds this setting gives are phase 1b's (w3pb_fit1 352 = 1, w3pb_fit2 352 = 2 + 3D
  + 2D: all FIT, scenes included); this branch changes no C, game text or icon.

## 26 Nov 2026, widescreen 352 phase 2: the timing-parity harness (Work/tmp/wide352p2/test)

- **Turn-level, not frame-level.** lockstep compares logic memory per frame, which a 6.7% faster clock moves anyway; the
  question was whether AI and random outcomes change, so `p2.py` logs each turn start (order, actor, every unit's cell /
  HP / MP / statuses, the seed, game frames and random draws so far), each X013 action with its result, and 1ST's CD read
  records, and `cmp2.py` compares courses turn by turn with lockstep's spread rule (`spread_verdict`'s (a) / (b) / (c)) on
  turn departures. Input follows the game-frame counter (0x06029A18), not V-blanks, and the AI flag is set the frame a
  unit needs it, so neither depends on the speed under test.
- **The harness stays in Work** (it builds on the 352 study's state patch, Work/reports/widescreen_352_2026-11-26/tools/w352.py,
  and phase 1's w352p.py with its compiled objects); variants: orig, Pa / Pb (352), P0 (320 with the branch's switch-off C:
  the C's own timing), Pa65 / Pb65 (SYNTHETIC: the 352 drawing at the 320 clock: the ideal of a pacing fix), `--delay`
  (lockstep.delay_hook) and `poison` (lockstep.poison_stack). Lanes go through the queue (1 slot each); a finished run's
  JSON is kept and skipped on a rerun. The (b) step of the rule (the 352 run perturbed) was dropped from the lanes after
  battles 4-6 (8 runs a battle; it never moved the 352 course).
## 26 Nov 2026, compact-films: compact films and No FMV (docs/DECISIONS.md round 35)

- **The user's decision:** "b - compact versions used only if no disc space. A 'No FMV' option can be ticked. These should be
  automated but overridable". The films are 239 MiB of the all-in-one; the player's own films are the source (nothing ships).
- **Format:** Sega FILM 1.09, Cinepak ('cvid'), F33OP 320x224 15 fps with raw 8-bit stereo 22,050 Hz audio; F33ED 8 clips of 240x112
  at 29.97 fps, no audio, joined on sector boundaries. No outside encoder (no ffmpeg here), so `tools/video/cinepak.py` is our own
  numpy decoder (checked against the disc: frames decode to a clean picture and to the player's screen, error 0) and re-encoder:
  same container, sample table (times, durations), audio chunks and strip layout; the video frames are re-quantised (V1 and V4
  codebooks by k-means per key frame, skip / V1 / V4 chosen per block by error + lambda x bits, key frames every 15, a key frame on a
  scene change). lambda 90 (about 30-34 dB against the original, a softer picture): F33OP 27.9 -> 13.6 MB (the 4.5 MB of audio is
  copied as it is), F33ED 171 -> 49.0 MB (29 %; 8 clips, about 7 minutes on 4 cores), S1's opening 27.4 -> 15.5, S2's 24.0 -> 15.1.
- **The player's rule found in Beetle:** every chunk must start on a 4-byte boundary (the SH-2 reads the header as a halfword); an odd
  V1 chunk stopped the picture at frame 0 (docs/ENGINE_NOTES.md, the films paragraph). V1 blocks, skips and per-strip books then play
  frame for frame.
- **Builder:** a film's Form (Automatic / Original / Compact; the logos never), the item Film disc space (80 or 74 minutes) and the item
  No FMV (all in Core > Films); `catalog.films_plan` estimates the image (game files without films + the films by form) and, over the
  disc, compacts the Automatic films largest first, saying so in the plan; a film switch's value is its form (`FILM_END_S3=2`),
  `FILM_NONE` drops everything. `films.placement` writes the compact copies (cached in `films_compact`, keyed by the source size and
  the encoder's hash) or, under No FMV, tiny black placeholder clips (`tools/video/film.py`) in S3's three files. S3's ending plays its
  clips at sector offsets that are now `FILM_END_OFS1..7` in options.h (defaults the disc's: the same code); a compact or
  placeholder ending is built with its own (`films.end_flags`, from banks_build and the Scenario 3 recipes).
- **A film of another size on the Scenario 3 route (films5):** `recipes.s3_base_run` (since 20 Nov) and `emu/alltest_build.py` handed
  `films.placement`'s files to `tools/decomp/decomp_image.py` as `--file`, whose check (`check_file_size`, 15 Nov review) refuses any
  size but the disc's ("the image is not repacked"). So every film choice on S3 other than its own films (another disc's opening in
  S3's place, a compact copy, No FMV's placeholders) stopped the image step: films_img_nofmv4 / compact4 failed on F33OP.CPK, 18,628 and
  13,584,384 bytes against 27,917,508 (never seen before because the builder's definitive-s3 template is still "planned"). The
  check's premise doesn't hold for films: `build_disc.build` keeps a smaller file in its place and moves a larger one to Track 1's
  end (with `--layout`, which the S3 recipe passes, every extent is placed again without gaps), and the players open a film by file id
  and read its size from the directory. `--file` keeps its refusal (EFFECT.BIN, SOUND.ENV, the bestiary's files are read by size or
  offset); films now go through `decomp_image.py --film NAME=PATH` (`check_film`: a .CPK the base image has, any size). The one film
  read at fixed offsets, F33ED.CPK, gets its offsets through `films.end_flags` (X1ENDING's `FILM_END_OFS`) as before.
  banks_build (S1/S2/all-in-one) hands `build_disc.build` its replacements directly and never had the check.
- **The ending's offsets never reached X1ENDING (films6):** `films.end_flags` went into the engine modules' flags only. The scene files a
  build rebuilds are the ones whose C tests a switch that is on (`tools/decomp/option_index.py`), and no C tests `FILM_END_S3` or
  `FILM_NONE` (X1ENDING uses `FILM_END_OFS1..7`, defined in options.h, which the index doesn't read), so every compact or No FMV image
  kept the option-off X1ENDING with the disc's offsets. films_end_compact5 showed it: clip calls 1-2 opened inside other clips' data
  and ended at once, calls 3-6 opened past the compact file's end and played its first clip again (docs/ENGINE_NOTES.md, X049's
  paragraph); films_end_nofmv5's pass had the same X1ENDING (every offset past the placeholder's 32 sectors; each call played 16 frames, as its
  first clip does). Fix
  (tools only, the C is unchanged): `films.end_rebuilt(switches)` / `films.END_SCENE`; `recipes.switch_scenes` adds X1ENDING when it
  holds, `build_with_switches(..., scene_cflags=)` hands the scene build `end_flags` (s3_base_run, alltest_build) and the builder's
  scene cache key carries them; `banks_build.all_s3_scenes` (the all-in-one) adds X1ENDING too (its OPT_FLAGS already had the
  offsets). A C test of the switches in x1ending.c was tried and dropped: a scene that spells a switch becomes a code-space unit
  (`tools/decomp/codespace.py` measures it with each switch, without the offsets). options.h's comment over FILM_END_OFS1 says OFS7 /
  OFS8 for the flag 0xCF1 clear / set; the code uses OFS6 / OFS7 (left: a header edit rebuilds every cached compile).
- **The ending test (`emu/s3_ending_films.py`) on its first run** cropped the picture at 2x (0 of 0 shots compared). The player draws the
  240x112 picture 1:1 at x 45, y 12 of Beetle's 330x224 frame, about 0.89 x the decoder's colours - 2 (ENGINE_NOTES). `match_film` now
  places it from the lit rows and columns (refined +-2 pixels against clip 0, +-1 per call), fits the colours once on call 0 (its shots
  against clip 0 through the measured 0.89 x - 2.5, a gain and offset per channel on the closer half) and checks each of the 7 clip
  calls through that fit, the picture's last 4 lines left out (from the second call on its last 2 lines are black on the screen): the
  clip it must show (0-5, then 6, or 7 with flag 0xCF1), 80 % of its shots with a picture matched (error < 30; RGB555 alone is about
  5), in step, to within 10 % of the clip's end. A fit per call from a first pass without one (the first version, 496d286f) matched
  the bright clips 2 and 6 to darker frames. On films_end_compact5's shots: call 0 227 of 227, calls 1-6 WRONG.
- **The ending proof (films6, Beetle; definitive test images from `emu/alltest_build.py`, commit 496d286f):** films_img_compact6
  (FILM_OPEN_S3=2, FILM_LOGO_S3, FILM_END_S3=2) rebuilt 2 S3 scene files (X1DREAM, X1ENDING); its X1ENDING.BIN (20,160 bytes, in place)
  holds the compact offsets 3329, 9094, 12951, 16290, 19188, 21723, 22924 and none of the disc's. **SYNTHETIC:** the jump into the ending
  (scene 3 entry 0 requested from the image's own start state, own_start.py: the new game's field after battle 301; round 5's state,
  the modules unchanged); from there everything is the game's own code. films_end_compact6: 7 clip calls, each the player's mode 1 for
  4,775 / 6,657 / 4,541 / 6,337 / 4,345 / 7,029 / 4,511 emulator frames (about 2 per frame of clips 0-6: 2,403 / 3,354 / 2,284 / 3,190
  / 2,188 / 3,543 / 2,271), then the scene after the ending (scene 1 entry 9) at frame 39,447; every shot with a picture (227, 330,
  217, 313, 211, 347, 223) showed its own clip's frame, median error 4.8-6.3, in step to within 12 frames of the clip's end.
  films_end_cf1_6 (flag 0xCF1 set): the same, the last call clip 7 (2,120 frames, 208 of 208 shots), the scene after at 39,145.
  The jobs ran the first version of the test (FAIL as above); `match_film` of c4d8fd55 on the same shots says PASS
  (Work/tmp/films/end_compact*/report_recheck.txt). films_img_nofmv6 (FILM_NONE) rebuilt X1ENDING without the disc's offsets;
  films_end_nofmv6: 7 calls of 16 frames, the scene after at 38,751 (as round 5). films_fit6 on the branch rebased onto main
  (2f174460): S1, S2, ALL with the Definitive preset and switches off FIT (least spare: X045 8 bytes with the preset, 172 off) and
  --ident: 35 packed modules equal the nightly baseline. Not run: the original disc's ending (own_start.py can't take the disc's
  single-bin cue; Work/runs/x018/dbg_0.state takes no field request), so the 2 black lines are left open (OPEN_ISSUES O119).
- **Left:** the plan's disc size is still the budget estimate (docs/DISC_BUDGET.md), not the image; the encoder needs numpy.
## 26 Nov 2026, art1: the monster/NPC art review applied to the all-in-one (SCENARIO_BANKS.md 16.9)

- **Where.** A fixed step of the all-in-one only (`BANKS_ALL`): the decisions as per-item lists in `tools/decomp/art_pass.py`,
  applied by `banks_build.py` (`plan`: the kept looks' model files after the port's; `banks`: the X022 face table; `battle_builds`:
  the battle block's model pairs and own files, the FACE64M build, the S2 ENEMY*.CHP copies; `all_dirs` / `image_all`: the
  renamed monsters in S1's and S3's text banks). Not in the port (`port_scenes.py` is a stamped cache tool: a change there makes
  every Work/port and from-disc folder stale) and not in `space_share.py` (it proves reads stay the same; this changes them).
- **Found first:** the port's "S3's version" rule already gave the S1/S2 monsters S3's models for the whole S3 list, and also for
  the looks the user kept (Braff, the Rainblood, Rogan), so the pass adds those files back rather than taking files away: about
  0.5 MiB more on the disc, nothing dropped (the four KAO files no face names any more stay: their numbers still map there).
- **The review's pairing errors that mattered here:** the dialogue-face cards of the sheet all showed one picture (the renderer);
  drawn again from `Work/data` (`Work/tmp/art1/scratch/kao_pairs.png`) three of them are other characters and are left out. The
  Kraken Arm/Leg "difference" is the PD's swapped names (the files are byte-identical), so nothing changes there.
- **S1's Braff** uses S2's X8PC816: the same model as S1's (chunks 0-3 equal), with the on-demand clips S1 keeps in its X8AN files.
- **(art2) Never put tools/decomp first on sys.path at banks_build.py's top.** The relink's `parjobs` workers are spawned
  processes: each runs banks_build.py's top again (as `__mp_main__`) and then imports `relink_modules` by name, which must
  be the new copy's (`relink()` puts `NEW/tools/decomp` first; its `decomp/include` has the layer's `banks_map.h`). The
  art pass's `sys.path.insert(0, HERE)` at the top gave the workers the `--tools` folder's relink_modules, so every module
  failed on `banks_map.h` (art1-fit, art1-img). art_pass is now loaded by its path (importlib); a new tools/decomp import
  at the top of banks_build needs the same.
- **(art2) The renamed text banks may grow.** `x5lib.encode` builds a new Huffman tree, so shorter names can still give a
  few bytes more (S1's `_ST02B2.BIN` 37,592 -> 37,608 after the item text step). S1/S2's banks now take Leaders Speak's
  rule (`item_text.place_limit`); S3's root banks stay never longer (`text_room` counted the base disc's sizes).

## 26 Nov 2026, syncreg: the nightly's Synchronology run steps on the line cuts' own events

- **Nightly 2026-11-26pm, sync_aio failed at switch 2.** The C is fine; the nightly ran sync_run without phase 2's
  SYNTHETIC steps. With no `--event`, the guide made the forced move 43 -> 6 at control in scene 43. X1SARA3's meeting
  (`f_0605E17C`, started by cell 2's event) never ran, so the S1_MEETING cut never did and its checks failed by
  construction: 0x06023B04 = 0x9b0, mark 0, flag 0x432 clear. A line cut switch is made by the leaving scene's own C
  at its cut line, and a forced move skips that scene.
- **Choice:** `tools/nightly.py` passes s2p_run3's steps (`SYNC_EVENTS`: the meeting's cell 2 and the exits the guide
  would otherwise force; `SYNC_KILL_FIRST`: B3's units 0x80 / 0x87 first, so switch 8 comes from the game's own
  after-action hook). sync_run is unchanged, so a run without them still fails at a cut switch. That is the right answer
  for a run that never played the cut.
- X1SARA3.BIN is byte-identical in run3's image and main c500a43e's (packed and relinked), so neither afc7e3c1's relink
  nor Leaders Speak touched the cut. Leaders Speak's No lines grow S1's text files at their end; no earlier id moves.
  Proof: sync_run on the nightly's own image with these steps (Work/tmp/syncreg/run1).

## 26 Nov 2026, pcreq25: the record's image bytes, an export's commit, the Standalone's boot in save_original_play (SF3PC requests 25-28)

- **image_files hashes the image (request 26).** S1's space step runs on the finished image (it rewrites the five HQ
  scene files' voice table in place), so the record's SHA-1 of the build's file was stale for those five. Moving
  image_files before or after the step could not fix it: the step changes the image, not the files the record hashed.
  `image_files(image=...)` now reads each listed file from the image (iso.py), records that SHA-1, and keeps any file
  whose bytes differ from its build as `after_image_step/<name>` beside image.txt (`changed_after` names it, `image_step`
  the step), so a reader can still diff the build against what is on the disc. All three image steps pass the image
  (S1/S2 Standalone, PD, all-in-one). Not a BUILD_TOOL, so no builder cache key moves.
- **An export's commit (request 27).** `git archive` fills `tools/builder/COMMIT` (`$Format:%H$`, `.gitattributes`
  export-subst); `source_facts` takes it when the repository is no checkout, else the export's `.commit` (SF3PC's
  nightly_pc.py stamp). It now takes git's HEAD only when git's top level is the builder's repository: an export unpacked
  inside another checkout (a worktree's folder) used to get that checkout's HEAD.
- **save_original_play (request 28).** The script took X002's 43.4 (the attract, which runs before the title on a
  Standalone) for a new game and stopped at frame 865. The pad names were right (libretro's RetroPad B is the Saturn's
  A on Beetle). It now boots as SF3PC's `boot_standalone`: Start only in the title (scene 2), then the Saturn's A 4 frames
  in 40; a 43 counts as a new game only after the title.
- **Request 25 needed no change:** X006's walls word in the PD's OPPREM.MPD / MOVSEL.MPD is 0x00010000, and the original
  reads the BIOS there too (ENGINE_NOTES, 26 Nov).


## 26 Nov 2026: Sort HQ by Level and Turn strip animations (branch qol-sortstrip)

- **Sort in `x026_lists`, not a new function:** the module is laid out from scratch in every image, so the longer
  `x026_lists` simply moves; no HELPER slot is needed (a `--pack` build of X026 with the switch finds no place for
  `x026_cursor_init` (336 of 304 bytes): packed X026 is a switch-off identity build only, the tests use the unpacked
  build with its overflow area).
- **The choice lives in game state +0xF7's high nibble** (the nibble that held Unbroken Music's volume, removed in round
  39), so SF3GLOBAL carries it with the other page-3 bytes; no new save space.
- **Strip animation**: TS grows by 8 bytes only with `TURN_STRIP_ANIM` (`#if`, not `OPT()`: the struct fields can't
  exist in a build without the switch). On PC the same would need the fields always present; for SF3PC the switch is
  compiled as an ordinary `#if` constant like the strip itself.
- **Measure before copying:** the HQ cursor's pulse is 22 frames (11 steps of 2), not the 11 the code suggests; the map
  arrows are 16 on / 4 off (VDP1 command list, `Work/tmp/qolsort/strip_test.py`, `arrows.py`).

## 26 Nov 2026, pcreq29: S1's possessive code on the original US disc

- `charmap.possessive` (P10) knew only 0x11 P (a named character) before code 28. The US original also puts it after
  0x10 (the force leader: x003_expand code 16 reads game state +0x100, which is 0 = Synbios in S1's story, so the
  original's "Synbios'" is written, as for 0x11 {Synbios}) and after 0x12 (a unit passed as an argument, runtime: "'s",
  S3's own convention "{0012}'s hands are full"; the original's "'" for a name ending in s can't be known at port time).
  A 0x11 with P outside 1-60 is also a runtime name. The US scene text has 35 lines after 0x10 and 192 after 0x12 in all
  banks (the translation's, 0 and 124): all 1,829 possessives of the US banks and 1,556 of the translation's convert, none fail.
- Proof: US S1 + translation S2/S3/PD: `port_for_banks.py S1` to the end; no code 28 left in the written banks (0 of 80
  banks at index >= 0x990); forms written: "{0010}'" 40, "{0010}'s" 136, "{0012}'s" 1,495, "{0011}'" 5. The translation's
  S1 port is byte-identical to Work/port/S1bank (583 files; only `.stamp.json` differs).
- All-original discs: S3 = the Japanese original overflows the ported banks (O123).


## 26 Nov 2026, reserves-1: Reserves always accessible (OPT_RESERVES_ALWAYS, round 41)

- **The next battle's limit is a table, not a walk of the warps.** The engine knows no "next battle" in town (game state +0x18
  is the last one loaded). Following X002's warp table from the HQ's exits depends on flags and the exit taken; but only each
  scenario's opening run of battles takes fewer than 12 on the force's own table (S1 0x01-0x0B, S2 0x29-0x35, S3 0x51-0x58),
  and every real-play save of the user's (S1 76, S2 138, S3 83 files) has won flags that are a prefix of each run, so the first
  battle of the run whose won flag (0x380 + id) is clear is the next battle; after the run every story battle takes 12.
  `tools/decomp/gen_reserve_limits.py` writes the run per bank into `decomp/include/reserve_limits.h` (4 bits a battle, as
  literals: the hybrid linker has no data sections); a battle mod that changes a table's force slots in the run reruns it.
  The bank is BANK_ACTIVE (0 without the layer), so per-bank battle numbering (OPT_BANK_BATTLES) and the Synchronology's
  hand-overs read the live bank's own run.
- **One X002 export carries the limit.** Every caller that means "the party at the HQ's size" passes 12 to export 26 (X026
  export 0, the HQ menus of S1/S2/S3's scene libraries, the departure scenes' refills, X003's debug menu); export 26 maps 12 to
  the limit, so no scene file changes and the fitcheck builds none. 0x100 + n asks for exactly n (X012), 0x200 returns the
  limit (exports 23 and 24, which X002's 77 fixed export stubs leave no room to add). The scenes' other sizes (S1 X1BTL125's
  11, S2 X1BTL221's 13) pass through.
- **The battle start only trims.** x012_battle_deploy brings a controlled force over its table's usable slots down by the
  level rule (R3) instead of the deployment's id order. It does not fill: S1's battle 25 scene trims the force to 11 on purpose
  before the battle (X1BTL125 0x0605E540, 0x0605F0A8), which a fill would undo; the HQ fills as now (R4). A question for the
  user (the report).
- **X026's scroll in a dead slot.** The scroll and the switch-on close are one function in x026_cno_err's slot (0x06078038,
  nothing calls it; the packed build keeps 0x0607803C, X033's export 5 named in the C, so its slot is 4 bytes and the C is
  laid out by the relink): `if (OPT(RESERVES_ALWAYS))` keeps PC builds' run-time switch working. A dead `if (0)` block with an
  inline helper between x026_close's statements changed two compares' register order (cmp/ge vs cmp/gt) with the switch off;
  calling the switch-on close from the top of x026_close keeps the switch-off bytes (fitcheck --ident). The same happened in
  the PD's x026_grid_build: its chosen cells are filled in x026_setup instead.
- **The whole reserve lives in the depot's merge buffer** (SORT_TMP 0x0607F370, 312 bytes): the party screen and the depot
  are never open together, and nothing else of X026's variables was free. A scroll frees every face and icon and makes them
  again (x026_grid_build, x026_icons_load, x026_faces_load: the open's own path) with the party's cells kept in their order.
- **X011, X021, X026 leave their spells' icon table's 300 bytes in the relink** (banks_build.relink, relink_modules.ROOM,
  as X002's item rows): `banks` puts that table at each region's end (icon_tables; X026's C reads it at
  BANK_X026_SPELL_ICONS 0x0607D4B8). With RESERVES_ALWAYS and the Definitive set, X026's layout_fit filled its region to
  0x0607D5E4 and the all-in-one stopped at `banks`; the fit check had passed, because it runs the relink but not `banks`.
  With the room X026 ends at 0x0607D4B0 (8 bytes before the table); X011 and X021 keep their layouts (original order,
  1,276 and 764 bytes free at the end).
- **With Sort HQ by Level** (main's qol-sortstrip, merged first): x026_lists sorts ACTIVE and, with RESERVES_ALWAYS, the whole
  reserve in RES_ALL before the window's slice (res_slice), so a scroll and a swap keep the level order (the swap writes the
  benched member in place, as the sort's own swap does). Switch-off X026 equals the baseline; Sort alone differs from main's
  Sort-alone build only in x026_lists' register numbers (300 bytes both).
- **emu/reserves_play.py, what the first runs taught** (26 Nov, res1-hq3..big12): on the all-in-one only Scenario 3's Gabriel's
  room lists every scenario's files (S1's and S2's Campaign select entries open their own title flow); the HQ menu's party
  screen is its bottom icon (sc_hq_menu 0x0605E580 in the scene library: 1 deposit left, 2 withdraw right, 3 party); with
  the reserve empty after the HQ's fit the scene says its line (msg + 18) instead of opening the screen, as the original
  (R1 A "as now"); S1's SFORCE31_30 HQ plays an event after the Continue in which id 7 leaves the force (nibble 1 -> 0) and
  the scene's resize then benches by level, so the model is taken from the force as the menu opens; S3's SFORCE33_14
  (Destonia HQ, start of chapter 2) plays a long cutscene after the Continue (talk taps) and a church save opens the priest's
  menu (cancel taps). S3 scene row 108 is a field, not an HQ (the HQ rooms use S3HONJ.MPD: 53, 106, 107, ...).

## 27 Nov 2026, soundtrack: the Revised Soundtrack's battle music template (data/music)

- `data/music/battle_music.csv` has one row per battle **area**, not per battle: 28 battles have a front-table entry
  (a second front, mostly the hidden thieves' areas) and each front has its own song in the original, so a per-battle
  value could not say which area it changes. Columns and the apply rules are in `data/music/README.md`.
- The user's one value for a battle with several areas went on the area the battle starts in (the row's own map, M1);
  the other areas keep their original song and carry a question (status `kept-ask`) until the user answers.
- Songs the battle's own code plays in cutscenes and endings are not rows (M1: the map's track only); the five calls that
  re-request an area song by its literal id are listed per area (`code_sites`), to follow the area's revised song.
- The template was generated from the user's CSV and the scene rows / front tables by a one-off script (the study's
  scratch, not in the repo); from now on the CSV itself is the source.

## 27 Nov 2026, art3: the art pass on the Standalones; the Royal Guard / White Lord names checked (SCENARIO_BANKS.md 16.9)

- The art pass's steps in `banks_build.py` (plan's model files, battle_builds' sprite entries, own models and FACE64M,
  banks' faces and model files) no longer test `BANKS_ALL`: they run for every S1 / S2 bank build. `image` (the
  Standalone's) adds `plan.json`'s `art_files` after the port's files, as the all-in-one's `all_dirs` does (the Hermit
  Crab's CHP files replace the port's of the same name), and runs `art_names` after the item text and Leaders Speak steps,
  before `text_room` picks the table's place. S3's root renames (`art_names_root`) stay the all-in-one's: a Standalone shows
  no S3 monster.
- The model files go in the scenario's root after the port's own, so a switch-on file placed "last" (the Bestiary's
  `_S1X004.BIN` / `_S2X004.BIN`) moves up by one (S1) or eight (S2). Its bank swap (455 -> id) is written from the plan,
  so nothing else names it. The builder's `disc_room` runs the same plan(), so its entry count includes them.
- Names: checked from the discs (models, map sprites, battle placements, stats) against the user's terms. The renames
  stand. The pictures and the evidence are in `Work/reports/art_names_2026-11-27/`. `S1 0x0B` is a placeholder that no
  battle places, and its X8PC711 on the S1 disc is 6 bytes.

## 27 Nov 2026, pc-item6: SGL's slave dispatcher and its handlers in C (SF3PC requests 30, 32 and 35)
- **PLATFORM_PC-only C; the Saturn keeps the original's bytes** (the brief's exception, as with 1st_rt.c). Three
  reasons:
  - **The register convention.** The handlers take the argument in r0 and the stream pointer in and out in r4, and
    0x0600EAC4 returns through its caller's frame.
  - **Timing.** The slave decides when each frame's drawing ends: emu/lockstep.py --spread perturbs exactly there.
  - **SF3PC's 3D path** (request 35) watches the original dispatcher's loop in the images (0x060157FC / 0x0601580C,
    with the original's registers), plus GBR+52, the type-4 handler, the backdrop record and the work area. A C
    dispatcher would move the loop and change which registers hold the stream.
  `decomp/s3/1st_sgl7.c` is under `#if defined(PLATFORM_PC) || defined(PLATFORM_PC_TEST)`. 1st_sgl4.c and 1st_sgl5.c,
  their KEEP and ENTRY marks, and every tool are main's; the packed and relinked 1ST are byte for byte main's (the packed
  1ST built locally: SHA-1 063d695e..., the baseline's). Nothing moves, so image_files.json needs no entries.
- **The way first tried, and what it needed** (in case Saturn C is wanted later). The C was first linked into the
  relinked engine (the ident step: only engine/1ST.BIN differed, so the relink placed it):
  - The C calls the original's handler table 0x06015854 and mode table 0x06016270 (both kept) as `u32 *f(u32, u32 *)`.
  - All 49 functions must stay original together in the packed build, because the original's and the C's registers
    differ. build_modules.py's KEEP_ORIGINAL can't hold that list: build_modules.py is in Work/port's stamp closure
    (tools/cachestamp.py), so a branch that edits it finds every port stale. A mark that hybrid.py reads would work.
  - Room: the C is 5,470 bytes, and slots at every piece (0x0600EC1C, 0x0600EE24, 0x0601624A among them) take back
    4,444 bytes.
- **The block isn't all slave code.** Three master functions sit in it: 0x06016CE6 / 0x06016D00, which X006, X014,
  X044, X046, the effects and the scenes call, and 0x06016CF4, which they queue. Words of it are variables other code
  writes: 0x06016D08 (the ramp's base), 0x06015A70 (the screen command's template, which 1ST's s1st_hook_set swaps),
  0x0601621C and 0x0601583C. A scan of every disc file's words and of all the decomp C for numbers in the two ranges
  found these. A real queue (sgl_sc4 f1291, the ramp at 0xFE40) caught the ramp's base.
- **Testing slave code with funcdiff** (emu/slave_test.py, emu/slave_grid.py):
  - The C is compiled with -DPLATFORM_PC_TEST (the Saturn's paths) and linked at 0x02700000, in cartridge RAM that
    no build uses. 0x060E8000, which pcground_test --blob uses, is the far end of the record buffer, and a heavy
    frame's master-built records reach it (x003k_s3_12_1 f220). The C run's 1ST has its two tables pointed at the C.
  - Handlers are called through trampolines: the original's registers for the original, C's for the C, with GBR set.
  - **The runs use the slave's stack** (0x06001E00, through funcdiff's MASTER_STACK). The order piece 0x06016A84 tests
    bit 18 of a stack address; on the master's stack (0x060FFxxx) that bit is set and the original takes the other
    path.
  - The real queues are each state's queue, run by the dispatcher until its first poll of the FRT flag (a read hook
    stops it).
  - The rig writes the 1ST image straight into the mapped region before each run. sh2emu's write_bytes goes byte by
    byte through its hooks, about 20 times slower.
- **PLATFORM_PC** (request 32; the Saturn bytes are the same with it unset):
  - The dispatcher returns at the point where the Saturn's would wait, with GBR restored; `sgl_slave_resume` goes on
    from GBR+68 at the next signal.
  - The purges are no-ops.
  - Hooks: `sgl_pc_record(rec, command word, index)` at every place a record goes into a depth list; `sgl_pc_frame_end`.
  - `sgl_slv_nlists` (128) sets the depth lists, and the lists' layout follows it.

## 27 Nov 2026, sync3a: the switching point's line cuts; switch 33 at the user's round-42 trigger

- **Cuts with one half, no mark.** Phase 2's cuts have two halves and carry the in half's due in the campaign's `cut`
  byte. The switching point's are halves alone: S2 scene 83 entry 1 stops after Syntesis's 0x8F8 and makes its own end's
  move (S1 then plays its scene 70 from its resume point: no in half), and entry 2 trims itself after S1's whole scene 71
  (no out half). `banks.h` `bank_cut_next(k)` is `bank_cut_out` without the mark: the Synchronology's mode, switch k - 1
  fired, k not. The in half tests `bank_cut_next(SYNC_CUT_S2_POSTBATTLE + 1)` (switch 18, the one into S2, fired; 19 not),
  so S1's X1TWN08B needs no code to arm it, and a save made between the switch and the scene keeps working (the done bits
  are in SF3SYNC's campaign block). `switch_table.py` CUTS take `next` alone, `first` alone or both; sync_run checks the
  mark only for a cut with both (untouched for an out half alone).
- **The out half is a jump to the scene's own end** (`goto cut` before its music fade and 90-frame fade out, flag 0x809,
  exit 1): the plan's "CUT, fade out" is the original's own fade, and the tail writes nothing else (S2's `f_0605E610`
  only tests 0x420 / 0x421 between the cut and its end). Cost 8 bytes in the sync build (5,692 of the 6,084-byte slot).
- **The in half is phase 2's replay with its own end point.** The skip starts after `x022_cutscene_start` (its X002
  export 68 runs `x022_begin`, which clears the skip flag: the first version, set at `x002_cutscene_begin`, showed 0x9C1)
  with the display off, and ends at the blackout before Campbell's 0x93B (`bank_ff_end` before the next shot's own
  fade-in, so the display comes on while the colours are still black): the user's round 44, "The cut should come in after
  that blackout where the scene holding Campbell's line starts". (The first version ended after 0x93A, showing the nods
  and Medion's force leaving, by the plan's rule that only staging leading into a skipped line goes.) Ending at the
  skip's own stop (the say of 0x9DA) would have left out the shot's fade-in and Campbell's bounce. Cost 24 bytes (4,092
  of 4,224). The layer and the bank files are unchanged (the table's moves are the same).
- **S2's battle B5 never ended** on these images (any end restarted it, the scene left at 11): our scene C, X1BTL205's
  warp table compiled as a fake function (fixed on fix-s2-b5-warp / fix-fake-fns). `sync_run --battle-exit` (SYNTHETIC)
  and the nightly's SYNC_BATTLE_EXIT carried the runs past it until that fix is on main.
- **Switch 33 was already at the user's corrected trigger.** Round 42 (BP10) puts S1's B22 hand-over at Synbios leaving
  Lookover Tower for the Great Wall and S1's return at Masqurin's Great Wall line. Phase 1 had resolved the hand-over's
  line (Palsis's 0x86A, spoken after B23) to the scene end nearest before B23: S1 134's exit 3 -> 28.1, which is that
  trigger, and S1 comes back at 28.1, whose pre-battle cutscene (X1BTL123 `f_0605E680`, under flag 0x547) opens with
  0x850. So the table's moves stay; the anchor records the decision (its question and phase-2 note removed) and the
  nightly's run steps on 134's exit 3, so the switch comes from the scene's own exit, not the guide's forced move.

## 27 Nov 2026, reserves-3: rounds 42-43 on Reserves always accessible (RA2-RA5, O127, O130)

- **RA5 a (round 43): the HQ reserve in pages, 3 wide.** The row scroll became the PD's pages: x026_cno_err's slot (the scroll
  since reserves-1) turns a page of 9 (RES_TOP 3 rows on or back), from L / R in x026_screen (the PD's masks 8 and 0x80; not
  while the second cursor is in the party, whose first pick is then a reserve cell of the page) and from the cursor past the
  reserve's bottom / top row (x026_cursor_move: the cursor to the page's other end), with the PD's page sound 0x203. One
  function for all six callers keeps X026's switch-on code the size of reserves-1's (packed: 2,308 bytes free against 2,312).
- **RA4 (round 42, kept open for the user's pick): the 4-wide variant lives on branch reserves-3-grid4** (33c175ef + its
  driver), built only for the comparison mockups (Work/reports/reserves_grid_2026-11-27). It fits: fitcheck S1 S2 ALL --off
  --ident and ALL with Sort HQ by Level, FIT, 35 switches-off modules = the baseline (res3-fit, res3-fits). It still
  scrolls a row at a time; with RA5's pages it would turn 12. What it changes in X026, for whoever merges it:
  **X026's variables.** Three rows of 4 make 24 cells: 24 face records (76 bytes each)
  run FACES from 0x0607E640 to 0x0607ED60, over WIN_RESERVE, RESERVE_N, ACTIVE_CMDS, DOT_HANDLE0, LEAD_CELLS, WIN_ACTIVE and
  CELL_XY (the original packs 21 records to WIN_RESERVE). Those move, with GRID (now [3][8]: 48 bytes, 42 before ACTIVE_N),
  into the depot's kinds list DEPOT_KINDS (0x0607F750-0x0607F890 of its 1,200 bytes): the depot writes it afresh each time
  it opens and the HQ menu runs one export at a time, as RES_ALL already uses the depot's merge buffer. The reserve's 12
  sprite commands take the 12-byte alignment gap after the original's 9 at 0x0607E610 (no code reads it). Every address is
  `RA4_AT(new, old)` and every count `RW` / `GW` / `PITCH` (`OPT(RESERVES_ALWAYS) ? ... : ...`), so the switch-off build is
  the original's constants (X026 off = the baseline) and the PC build switches at run time. The windows: both 143 inside
  (frames 155), middles 82 and 238 (frames 4.5-159.5 and 160.5-315.5, the original's 1-pixel gap); the member window is
  unchanged (13-298). The arrows at 75 from the reserve's middle (by its right edge, as 60 was).
- **x026_confirm with `optimize("no-bit-tests")`**: the lock test `id == 0 || id == 0x14 || id == 7 || id == 0x1F || ...`
  became a bit mask shifted by the id, which needs libgcc's `__lshrsi3_r0` (not linked; X003 and X005 do the same). The
  switch-off X026 is unchanged with it.
- **RA2's leader lives only in the battle**: x012_battle_deploy (RESERVES_ALWAYS with BANK_PD_COMBAT) sets game state +0x100
  to the highest id deployed, and x007_battle puts 0 back when the battle ends (not for a cut, 61, which resumes with its
  leader). The picker first set it at its close, which the play run showed wrong: the hub, entered again after the battle
  with +0x100 = 19, stopped on "CD READ ERROR" (its field places the leader's map object; the PD's disc has the hero's
  sprite only), and a save at the hub between the picker and the battle would have kept such a leader.
- **RA2 in the PD's battles: X007 export 1** (x007_unit_obj, the actor look-up X022 uses in a battle): the PD's battle scenes
  pick their intro's actor by game state +0x102 (1: unit 0), in machine code in six of the ten scene files, so the
  substitution is made once where every actor call ends, only with RESERVES_ALWAYS and BANK_PD_COMBAT (the PD Standalone;
  the Definitive's PD content will test the active bank), only for a missing unit 0. With either off X007 is unchanged.
  The hero's lines in those intros (messages by +0x102) stay his.
- **RA3, every force at deployment**: x012_battle_deploy sets +0x102 and +0x100 to each force and its hero for X002's fit (which
  works on +0x102 and keeps +0x100) and puts them back after; x002_members mode 8 | g counts force g's active members.
- **O130**: x039_map.json listed x039_ts_marks (0x060C6320) with the helpers, though X007 calls it by address (TS_AT_MARKS):
  a pin, like x039_ts_show. relink_modules already kept its address (helper_pins); the table's free parts (coresident.py)
  counted its 300 bytes free.

## 27 Nov 2026, syncb5: S2 battle B5 restarting at its end (X1BTL205's warp table)

- Cause: decomp/s2/scenes/x1btl205.c had `f_060608CA`, a scene_pipe draft of two words of the file's warp table
  (ENGINE_NOTES "A battle that restarts at its end"). Fixed in the data, not in the tools: the draft is dropped, so the
  generated source's ENTRY(0x060608CA) keeps those bytes the original's in the packed build. X1BTL205 is then no longer
  "fully C" (relink.fully_c: S2 196 files), so the image takes its packed build instead of a relinked one; its 77 C
  functions are the same.
- Not done here: a warp-table rule in the finder (scenes.tables(), beside the talk-table rule), which would make the start
  vanish and the file fully C again. scenes.py is a root of Work/port's cache stamp (tools/cachestamp.py 'port'), so the
  change makes every branch stop on STALE CACHE until Work/port is regenerated: left for a coordinated change (OPEN_ISSUES).
- Audit scripts (Work/tmp/syncb5/scratch): `warp_audit.py BUILT INPUT ...` compares every built scene file's warp table
  with its input (one bad file, X1BTL205); `fake_fn_audit.py` / `fake_fn_check.py` list words outside a replaced slot that
  point inside it (`fake_fn_suspects.txt`: 11 left to check, OPEN_ISSUES).

## 27 Nov 2026, fakefn: syncb5's eleven suspects traced; a warp-table rule for the scene finder (not applied)

- The eleven words (O142) are values, not pointers into data taken for code: S1 object-list x positions
  (X1BTL02, X1BTL103, X1OP101) and entry-point x/y (X1MAROIN, X1MARY), an actor_walk_to z (S3 X1DLMANT), compressed image
  bytes (PD X1ILLUST, three words) and SHC's long-jump literal in X1DREAM's TAIL blocks (S3, PD). Every "function" they
  point into is real code; no C changed (ENGINE_NOTES "Scene data that reads as an address inside the file").
- The finder rule for O141, for the coordinated change (scenes.py is a root of Work/port's cache stamp):
  in `scenes.tables()`, beside `_talk_table`, a `_warp_table(m)`: the word at 0x0605E018 (header slot 2), when it points
  past the header inside the file, starts a table of words ended by the first word with (w & 0x1FF) == 0x1FF and
  !(w & 0x7E00) (at most 4 KB; no end found, no rule). Every finder start in [table, end) is a table (returned with
  `bad`: whatever calls it). Measured on today's analysis caches of the four discs: of 2,080 header tables that parse
  with an end (talk +0x0C, warps +0x18, placement +0x24, entry points +0x30), the only finder start inside one is S2
  X1BTL205 0x060608CA. Placement and entry-point parses hold only for field files (S1 battle headers' +0x24 is another
  table: 16 of its "+4" words are real function starts), so the rule takes the warp table only. Effect: X1BTL205 loses
  ENTRY(0x060608CA); the table's bytes are then outside every slot (hybrid.slots ends the slot before at its code and pool,
  4-aligned, 0x060608C8), so the packed build keeps them and a relink keeps them as an island; X1BTL205 becomes fully C
  again (the image takes its relinked file: check with syncb5's warp_audit.py). Cost: VERSION 6 -> 7 (every disc's
  analysis cache redone) and Work/port regenerated.
- A second, narrower rule, if wanted: an unreferenced start (no word in the file equal to it, no branch or call; found
  only after an rts and padding) whose walk is just `rts` and its delay slot, the slot not a move into r0. On the four
  discs there are 20 unreferenced two-instruction `rts` starts: 19 `rts; mov #k,r0` stubs and X1BTL205's
  `rts; mov.l r15,@(60,r7)`. Not proposed: keeping every unreferenced start out of C (191 own-C functions today, and
  thousands of library copies).

## 27 Nov 2026, options2a: the options pages' phase 2a (Instant, Text Pause, Mute, the sound rows, the tints, Auto Zoom, Auto Orientate)

- Readers test a row with `CFG_ON(X)` (config_page.h: `OPT(CONFIG_PAGE) && OPT(MENU_X)`), an `if`, so SF3PC gets run-time
  flags and the Saturn's switch-off build drops the code. Every switch-off packed module is the nightly baseline's.
- Text Pause's value is game state +0x118's low nibble (value + 1), not a flag byte: SF3GLOBAL's options block carries the five
  game-state bytes and has no spare byte for a fourth flag byte (O68). Unbroken Music's reserved "continues in towns" keeps
  +0x118's high nibble (CFG_MUSIC_TOWNS).
- Mute is the 68000 driver's master volume (command 0x82), set where the pump takes the six readers' 0xF4 / 0xF5, so no
  reader changed; the films stay heard through the one entry only the movie players use (1ST 0x06018230) and the stream stop.
- Two build pitfalls met here (both made the packed builds wrong, not the compile):
  - **CKEEP**: hybrid.py reads every 7-8 digit hex number in a module's C text (strings and `#if`'d-out code included;
    comments and the ORIG/HELPER markers excepted) and ends the slot that holds it there. A helper's section named
    `".orig.0x06096004"` (a HELPER address, inside a dead tail when the switch is off) changed the switch-off X014. Name an
    existing function start's section, or write the number in two string parts (`".orig.0x" "06096DCC"`).
  - **A helper in its host's section** must come after the host: GCC emits `no_reorder` symbols in the order they were first
    declared, and the packer treats the section's start as the function (a moved slot's jump goes there; a reference to the
    section's first symbol is the slot's address). Declare the host first with `no_reorder` (1ST `s1st_sound`, as the pump's
    helpers do), and keep data after the HELPER data it shares a section with (X014 `x014_tint_rows` then `x014_sky_rows`).
- X003's cliff (O104) met: 60 bytes of Instant / Text Pause code in x003_task (before the pins at 0x06038600) stopped the
  all-in-one image's relink (x003_char ends 48 bytes before the pins there). The fix moved the code after the pins: the
  pauses are left out by x003_expand, Instant is one call (x003_instant_on, in x003_cursors' section) where the stream's loop
  breaks; x003_task's size is unchanged. Before adding to a function laid before X003's pins, relink X003 alone with the
  build's flags (Work/tmp/options2a/m/relink_x003.py does it from a build's build_work).
- emu/options2a_test.py runs the rows' functions in sh2emu on the user's states with a small sequential harness (`Seq`: the state
  and the modules written once, each case from a copy; functions called one after another, a frame of x003_task a call).
  emu/options2a_play.py drives the camera rows in Beetle on the image (config_page_play's helpers).

- **27 Nov 2026, the Synchronology's split battles (sync4, phase 3; docs/SYNC_BATTLES.md "Phase 3")**: choices another
  developer needs.
  - *The record's code in X007, not X039 or the layer*: the layer has about 16 bytes left after `BANK_TR_HOLD`; X039's
    free parts lie between pins at build-dependent places; X007 had 2,696 bytes free at its relinked end and is the only
    caller. `splitbtl.c` is included by `x007.c` (static, always inlined); the emulator test still compiles the file
    alone (`SPLIT_SELF` unless `SPLIT_IN_X007`). With the switch off nothing references the functions or their tables
    (`__attribute__((unused))` keeps -Wall quiet) and the object is byte-identical.
  - *No new scene rows*: a held battle comes back as its own row (X007 knows it by the record's battle id and skips its
    start hooks, slots 18 and 4), a held scene as its own row with phase 2's cut-in. What the layer needed instead:
    `BANK_TR_HOLD` (a RESUME switch whose leaving bank resumes at the switch's own scene and entry), because
    `bank_scene_request` sees no move when the scene number stays the same. The cut's move goes to scene 255 (no row of
    any bank) so that only the cut fires its switch; the battle's real exits (a win, a loss) never match it.
  - *Two places for the record*: the plan holds both battles at once twice (a cutscene and the switch long each). The home
    (X039's reservation, saved) cannot take two typical records (about 600-800 bytes each with a full force) beside the
    1,600-byte worst case of one, so the second waits at 0x06001000 (the slave stack's never-used depth) and moves to the
    home when the first is applied. A save can't be made while two wait, so the second place needs no save block. The
    second place counts only while the home holds a record, and a new game clears both (`x002_new_game`), so a record
    left from an earlier game or a soft reset is never applied.
  - *Arming apart from the record*: the arming byte (0x060C738C) is outside the 1,600 bytes the save copies; writing
    `SPLIT_ARMED` into a record's first byte, as the 22 Nov design did, would have erased the other battle's waiting record.
  - *No healing at a cut* (flag 0x10B): the record restores the units' HP, MP and statuses anyway; leaving them as they
    stand keeps a save made while the battle waits consistent with the record.
  - *SYNTHETIC aids in the run* (`sync_run --split-aids`, also in the nightly): the AI-led forces and the forced wins
    would end the waterfall's battles before their cut points; the aids put the force where the game's own trigger fires
    (a unit on a region-3 cell, the bridge flag, the region flags of parts B and C) and hold back the forced wins until the
    cut has happened.

- **27 Nov 2026, the split battles' code moved to X039 (sync4b; docs/SYNC_BATTLES.md "The continuation record")**: the
  first fit check of the all-in-one with the Synchronology and the Definitive preset found X007 1,366 bytes over. The
  2,696 bytes the relink reported "free at the end" were relink_modules.ROOM (S1's battle functions, 2,168 bytes, and
  the battle block's 520): the preset alone leaves X007's code 290 bytes, so no shrinking of the inlined code could fit.
  - *X039, not the layer or an overlay*: the layer has 16 bytes left; an overlay needs a region free through a battle's
    set-up and end (with evidence) and a load at both points. X039 is resident from x002_main's first load to the ending
    (x039_map.json), already hosts X007's TURN_ORDER_STRIP helpers by address, and its relinked layout has about 6,400
    bytes free below the record's home with the Definitive preset (8,016 with the reservation). The code is three pins
    (begin, resume, cut; the two record functions inlined into the last two), placed in the relinked free tail clear of
    every other pin, island and the reservation, each with its whole code in x039_map.json (`"layouts": ["relinked"]`).
    The packed layout can't hold them, so X039's packed build stops with the switch (tolerated as "not packable"; the
    image takes the relinked X039 anyway). X007 keeps 52 bytes of hooks.
  - *x007_fac_pick to X039 as well* (CONFIG_PAGE, 72 bytes, pin 0x060C6B18): with the hooks X007 had 254 bytes spare;
    the coordinator's aim was 300. It is self-contained (the game state's cursor nibble and the marker's two words), runs
    at every target pick (the sync run's battles exercise it) and compiles to the same instructions. X007 then has 326
    bytes spare in the all-in-one with the Synchronology, 414 in S1's and S2's builds. The next candidate if X007 needs
    room again: `x007_cb_make` (248 bytes, the palette's colours, self-contained; tests: emu/colour_blind_scope_test.py,
    emu/config_page_play.py).
  - *fitcheck's spare without the room*: the relink's manifest now records `room` (the region's end the code had to
    leave: ROOM, X039's reservations) and fitcheck subtracts it, so X007 shows its 326 bytes, not 3,022.
  - *A scene file whose packed build refuses is relinked* (the first image with the Synchronology stopped in S1's scene
    files): S1 X1BTL115's `f_0605E7D4` with the cut after "flanked" is 1,596 bytes of C for a 1,444-byte slot and no free
    part of its file holds it, so `--pack-keep` refuses the file (the function would stay the original's code and lose the
    cut), and the refusal, a worker's exit, ended the whole S1 scene build. The images take S1's and S2's scene files from
    `relink.py --all` anyway (`scene_files()`: the relinked file where one was made), which needs only the packed build's
    report (the slots). Now `scenes.py` fails such a file alone and builds it again with HYBRID_REFUSAL_REPORT (the
    report, no placement, no packed file), and `banks_build.py`'s scene step passes when every file not built is such a
    refusal and `relink.py --all` relinked it ("not packable with the switches (relink builds them)", as for modules).
    X1BTL115 relinks in 11,616 of its 12,740 bytes. A relink failure still stops the build (no packed file to fall back
    on, so no switch code is silently lost).

## 27 Nov 2026, bprep1: the battle preparation screen, step 1 (the hook, the overlay's skeleton, the views)

The study (Work/runs/agents/2026-11-26_battleprep_study.md) and the user's answers BP1-BP22 (round 42); report
Work/runs/agents/2026-11-27_bprep1.md.
- **Where and when it runs.** X002 `x002_main` calls it in the battle branch, after the battle id is written and before the
  battle set is queued, only when the set before was not the battle set (`set != 1`), for a fresh battle (flag 0x109 clear),
  unless Start is held (BP6) and only when the build names the file (`BPREP_FILE`, 0 by default, so the switch alone
  compiles to nothing: the PD Standalone's X002 with the switch is the same code as without). After a field scene the
  overlay slot 0x06078000 and X013's 0x06080000-0x06087FFF (and X017's place after it) are dead and the battle set is read
  over them next: the overlay and its picture buffer take them, no memory of the battle's is touched and nothing needs a
  watch. Battle-to-battle chains (BP7) need the set read again afterwards (+0.8 s): step 5. The hook is 60 bytes of
  x002_main (0x580 -> 0x5BC with a file id).
- **The picture's layer is the battle's own backdrop's.** NBG0 as a 512 x 256 bitmap of 256 colours in VDP2 bank B1 with
  palette 5 (CRAM 0x25F00A00) is exactly what X014 `x014_backdrop_layer` sets up and `x014_backdrop_load` fills (the whole of
  B1, 0x20000 bytes, and palette 0x500-0x5FF) at every battle's start (X007 `x007_battle` through the overlay's exports 62-64,
  fresh or resumed). So B1 needs no saving: the battle writes all of it before it is shown. In the field B1 holds RBG0's
  pattern names (the HQ: RAMCTL 0x1383, RDBSB1 2), dead at the blackout. The picture is 320 x 240 (the view's 224 rows with 8
  black above and below) copied row by row 512 bytes apart.
- **Everything else is put back.** SGL keeps every VDP2 register in its copy at 0x060FFCC0 (0x120 bytes), which the V-blank-in
  interrupt DMAs to VDP2: the overlay saves the copy, changes it (RAMCTL's RDBSB1, CYCB1, BGON, CHCTLA, BMPNA, MPOFN, NBG0's
  scroll and zoom, SCRCTL, WCTLA, LNCLEN, SFPRMD, CCCTL, CRAOFA, PRINA) and writes it back as it leaves, with the palette's
  512 bytes of CRAM and SGL's random seed (0x060FFF3C). The seed: every game frame draws a random number (sgl_frame_synch), so
  without it the battle's rolls would follow how long the player stayed on the screen; kept, the battle rolls as it would
  have without the screen (a choice for the user's review: the report's questions).
- **The fades.** 16 frames in and out (the main loop's are 30), on the layers X002's own fades use (115). The pad is read
  only after the fade in ends: `s1st_fade_start` starts a fade from the last target, so a fade out begun during the fade in
  would jump to full brightness first.
- **One file per scenario directory**, `_BPREP.BIN`: the overlay (linked at 0x06078000, its entry first, its state from
  0x06079000, after the part X002 reads), its table at +0xF00 (a picture per bank, BP12's per-battle choice to come in the
  same table) and the pictures from +0x1000, each on a sector. X002 reads the first 4 KB (BPREP_CODE_BYTES; later steps raise
  it), the overlay one picture (77,312 bytes). The S1 and S2 Standalones and the all-in-one put it at file 1206 in every
  directory (banks_build.py BPREP_ID: after the films' at most four, FILM_ID + 4), each directory with its own scenario's
  picture (the all-in-one's root S3's, built in `image`); the S3 Standalone adds it after the disc's files
  (recipes.added_file_ids: `_BPREP.BIN` sorts before `_SPBK.BIN`, so the specials block's id is now counted with it).
- **The views are made at build time from the player's S1 disc** (tools/decomp/bprep_build.py: TOMEGA.SPR's view 1 for S1, 3
  for S2, 0 for S3), widened as the mockup's third panel (each row's x through sin(1.2 t) / sin(1.2), nearest pixel, the
  mockup's own method) and reduced to 256 colours by a median cut in plain Python (the packaged builder has no Pillow; 249-255
  colours used; no dithering, no banding seen). Without the S1 disc the file has no picture and the screen is black (BP13).
- **1ST's calls checked**: the overlay calls 1ST by its original addresses, which the relinked 1ST keeps only for functions
  another file names; bprep_build.py checks the five it calls against the image's 1ST map (all pinned).

## 27 Nov 2026, transl1: the translation's engine values (DECISIONS "Builder", (a))

- 19 sites in X003, X011, X017, X032 (S3's C and PD's X032) are `TRV(SITE_ID)` (`decomp/include/transl_values.h`, generated from
  `data/translation/sites.json` by `tools/builder/transl_values.py header`). Saturn: `TRV(ID)` is `TRV_<ID>`, defaulting to the
  original's value, so `fitcheck --ident` stays identical (35 modules equal the baseline). PLATFORM_PC: `sf3_trv[]` plus `TRV_DEFAULTS`.
- The builder (`recipes.with_translation_values`, wrapped round every recipe's run) reads the sites from the player's translated
  module files, writes `transl_values_gen.h` into `build_work/<name>_trv` and gives the job `CPATH` (new `Job.env`): every compile of
  every tool sees it (`__has_include` in the default header) with no change to the many compile paths, the S3 recipe that builds
  from the repo included. The build cache keys follow because they hash the preprocessed text; the banks keys add the header text.
- x017_page_part's re-ordered tab code is three values (`x += ADV + w; text_at(x + XOFS, Y)`: 12/-2/0, translated 13/-3/-11).
- Under OPT_SAVE_UNIFIED S3's X032 keeps its own `FM_LV_X` 109, so X032_FM_LV_X only reaches S3 with the switch off and PD's X032.


## 27 Nov 2026, bprep2: the battle preparation screen, step 2 (the portrait grid, choosing, the limit, locks, the prompt, BP22)

Step 1's report's "Step 2, exactly" and the user's answers BP1-BP5, BP16, BP22 (round 42), BPS1-BPS2 (rounds 45-46); report
Work/runs/agents/2026-11-27_bprep2.md.
- **Room.** `BPREP_CODE_BYTES` 0x1000 -> 0x3000 (X002 reads 12 KB; the table at +0x2F00, the pictures from +0x3000, the state
  from 0x0607B000): the overlay is about 4.4 KB, the state 2.3 KB. The face file is read to 0x06080000 after the picture is
  in VRAM, a face decompressed at 0x0609F000: all in the field set's places the battle set is read over next.
- **Text through X003, set up by the screen itself.** At the hook the jobs are cleared (x002_main's s1st_callbacks_reset), so
  the overlay calls X003 export 0 and takes the two jobs it added out again as it leaves (found by comparing the job table,
  not by address). NBG1 stays on beside the picture (BGON 0x0101 | the field's NBG1 bits): X003's window bodies are NBG1
  inside line window 0. The grid is one window (the mockup's top one, 293 x 101 at (160, 60)) with 24 elements, the cursor
  X003's box (36 x 36, X026's spacing 36 x 34), the page arrows its hand (only with a force over 24).
- **Faded = palette 2.** Palette sprites take no VDP1 colour calculation, so the faces not chosen use the colour word 0x2200
  with the FACE32 file's colours halved in CRAM palette 2; palettes 1, 2 and 5 are saved and put back.
- **The rules are the game's own, read at the hook.** The limit counts the force member slots with a cell of the force's own
  table (x012_table: battle ids above 109 use only the force's table, table 5 for the active one with flag 0x244); the opening
  choice is what x012_battle_deploy / x012_deploy_members would deploy (the active members with HP, id order, up to the
  limit; with RESERVES_ALWAYS after X002's level fit, simulated on the list); locks only on members of that choice.
- **Writing only what changed.** Left as it opened the screen writes nothing (no nibble, no pick list), so the deployment is the
  game's own; changed, every member of the force gets its nibble (X002 export 22, not exports 24 / 25: export 24 runs X002's
  fit when the party is "full", which with RESERVES_ALWAYS's predicted limit could bench someone the player chose).
- **BP22 through a resident pick list.** X012 is not loaded during the screen, so the order goes to RAM_SLACK's 0x060FC460
  (32 B: magic, battle, force, n, ids); X002 clears it at every battle load before the screen, x012_deploy_members moves the
  picks to the front of its list. The block is under `#if OPT_BATTLE_PREP`: as `if (OPT())` it changed the switches-off code.
- **The seed is no longer put back** (round 45, BPS2 b). The PD (bank 3) keeps step 1's picture alone until step 5 (BP11):
  the pd-standalone branch gives the PD Standalone the file.

## 27 Nov 2026, bprep3: the battle preparation screen, step 3 (the member window, the item cursor, equipment swaps, BP17)

Step 2's report's "Step 3, exactly", the user's design of 26 Nov, BP15, BP17 (round 42); report Work/runs/agents/2026-11-27_bprep3.md.
- **Only the overlay changes** (decomp/s3/bprep.c, 7,662 of 12,032 bytes, state 2,736 bytes): X002, X003 and X012 are not
  touched, so the proof image is step 2's with the overlay spliced in (Work/tmp/bprep3/scripts/splice.py).
- **The member window is X026's, moved.** `x026_info_draw`'s calls (message 0x137 with the unit, 0x19F + class, the code
  strings "Lv", "HP", "MP", the label messages 0x81, 0x82, 0x9F, 0xA0, 0xA1, 0xA2, 0x4F, 0x58, its colours) in the mockup's
  places; values right-aligned by the font's widths (not x003_number's spaces), white. The 10 icons are type-2 elements as
  X026's STATE_CMDS (24 x 24, mode 0xA0, colour 0x2000), textures made per member from ITEM_CG through the menus module's
  data words 3-5 (X021 after a field scene, X011 in battle: the same words), the broken mark as x026_broken_mark.
- **ITEM_CG.DAT read to 0x002E0000** (X014's backdrop scratch): its own place holds other data at the hook (ENGINE_NOTES). 33 V-blanks; a later step may read it while the grid is up instead (O148).
- **One press swaps** (the plan's reading): confirm (+0x104, A or C) on a bag item puts it on in place of the worn one of its
  hand, with x008_equip_ask's refusals. A two-press "pick, then target" model (the HQ's principle the user names for the
  storage bar) needs a marker for the picked item, and X003's four cursors are all in use with both page arrows; asked.
- **The preview copies the record back whole** after X002 export 36 (X035's own way leaves a weapon skill entry).
- **BP17 on the item cursor's own pulse**: the overlay toggles when the cursor's counter (+22) wraps, so the flicker beats with
  the box around the item. Light green / light yellow are new colours in X003's unused rows 19 / 20 (none of X003's 17 is
  light), put back as the screen leaves; asked with screenshots.
- **The prompt closes the member window** while it is up (X003's bodies are see-through and the two overlapped) and opens it
  again after No.
- **The driver reads X003's text back** from the glyph textures (`Text`), so the member window is checked character by
  character against the record; the item rules are modelled separately (`Items`), the stats after a swap are held to what
  BP17 showed, and every other record byte to the screen's opening (REC).

## 27 Nov 2026, bprep3b: the battle preparation screen, round 47 (BPS4-BPS8)

The user's answers (answers_47.md, DECISIONS round 47); report Work/runs/agents/2026-11-27_bprep3.md, section "Round 47".
- **Buttons as constants** (BPS4): PAD_A / PAD_B / PAD_C / Start, no longer GS +0x104-+0x108.
- **The prompt over X021's question** (BPS5 B): the question is rebuilt in the overlay from `x021_question`'s C (its three
  windows, the blink and pulse, the label from the bank), not called: the screen must not depend on X021 being resident
  (battle-to-battle chains, step 5). Its pictures come from the player's S3 disc (bprep_build.py `yes_no_icons`: X021.BIN's
  stream at +0x4FA0, checked to decode) into the overlay's part of `_BPREP.BIN` after the code; the table (version 2) names
  the place. The question needs no X003 cursor (all four were in use).
- **16 lines lower** (BPS5: "16-20 pixels or so"): the low end of the user's range, which leaves the most room under the
  member window (its bottom frame now ends at line 213). The storage bar (step 4) no longer fits under it: asked.
- **Greyed = palette 3's greys** (BPS7): sprites reach palettes 0-3 only; 1 and 2 are the faces, 3's upper half X003's
  window palette, 0x300-0x316 the battle's; the greyed faces' pixels are mapped to 32 greys at 0x320-0x33F (the luminance at
  0.62, as the study's mockup greyed them).
- **The story's locks as data** (BPS8 A): per scenario in the file's table, written by the builder from bp2_list.md's rows;
  the overlay applies them at the opening choice and writes the choice whenever they change the game's own opening (so the
  start hooks find what they want), else nothing as before.

## 27 Nov 2026, bdata1: a data-only build for the PC, one conversion key, the translation's values without images (SF3PC request 37, O158)

- **Data-only mode** (`build.py definitive --data-only --layout FILE`, SF3_DATA_ONLY=1): the compile-free path is a set of stand-ins
  at the places that call the toolchain, not a second pipeline, so every data step stays the normal one (tools/decomp/dataonly.py).
  hybrid.build copies the original (build_modules, scenes.py through hybrid.build, effects.py), scenes.py `build` copies the
  originals, banks_build `layer` writes the head and zeros, `relink` and `high1st` copy the packed stand-ins as the relinked ones,
  campsel_build / bestiary_build (`_finish`, the old tail) write zeros with the data block where the recorded map puts it,
  `run()` skips relink.py, decomp_image.sound_driver copies SOUND.ENV. The bank step's three checks that read the compiled code
  (region free = nops in `put_in_region`, X008's parts, X019's records) are skipped under the flag: the stand-in module holds the
  original's bytes there; the writes themselves are the normal ones, so the data written is the same.
- **Why a layout record:** the bank step's addresses come from the relinked layout (end of code, free regions, S1's transplanted
  battle functions after the code, `relink_back`'s old/new addresses, the campaign block's place). That layout is a product of the
  compile, so a toolchain-free run reads it from a record of a normal build's link maps (50 text files, 100 KB gz, our code's
  addresses only). It holds for one switch list and one decomp/ (checked at the start). The alternative, shipping compiled
  code's deltas, was not taken (it would be a distribution decision).
- **Not covered:** scene files are not relinked (the PC takes the originals), OPT_BATTLE_PREP's overlay has no stand-in (it stops
  and says so), the film re-encoding and the other data work stay in. A PC bundle without decomp/ (it holds only include/options.h
  today) is not tried: the copy step copies decomp/.
- **Cache key:** the keys differed only by the PD (`workdisc.key` includes the PD; the installer's ports step ran before it was linked;
  the ports step is not redone when the PD arrives, so the builder's key was new). The PD adds only to `WORK/data`, so
  `workdisc.prepare` copies a finished PD-less folder and reads the tables again.
- **Translation:** the site list's `english` values and `patch=True` (TRANSLATION_CHANGES.md).
## 27 Nov 2026, sync5: the waterfall's follow-up (scene 103, the chapter ends, part B's trap, the fallback, the retry, O156)

- **Each chapter end in its own bank, with one more switch pair** (switches 28-30): the plan's note was "S1's summary text
  in S2's bank". The chapter end is more than its text: the card (each disc's STTL1.SPR; S1's and S2's stiles differ, and
  the card routine is binary library code in each scene file, clamped to chapters 1-7) and the jingle. Showing S1's from S2's
  bank needs the port to merge S1's three messages into S2's X5B210EV (x5port, kanji tables) and the builder to put S1's
  card in S2's directory, plus a C copy of the card routine taking a file id; a port change also means a Work/port
  regeneration (the coordinator's). So S1 comes back to scene 97 for its own chapter end (its cut out: switch 28, held at
  97.1; its tail: after switch 29, `bank_cut_next(SYNC_CUT_S2_PARTD + 1)`), at the cost of two bank loads (about 430-500
  frames black each). If the user wants them gone, the port route above is the way (a question in the report).
- **Flag 0x119 answered in S1's scene**: the card routine sets it; `x002_main` acts on it before `bank_scene_request`, so
  S1's would heal Synbios's force and offer the save as Synbios before the switch. X1END3's tail does the heal itself
  (x002_main's loop: every member at 1 HP without poison, export 65) and clears it; S2's stays (heal and save as Medion).
- **Scene 103 skipped in its own code** (`bank_sync_on()` in X1TURI21's `f_0605E080`), not by a layer detour: the user's
  "(Zero leaves Medion's force there)", phase 1's order (the fallback) needs it too, and switch 27's target stays 103.1. Its
  files load with the screen black (a second or two).
- **The fallback is switch 30 armed early** (`armed_with` in the table, the `after` of switch 24), not a second transition:
  the layer takes the first transition whose `after` fired and whose own bit is clear, both would have the same move and
  target (S2's resume point is 102.1 in the fallback, 102.1 again after switch 29), and switch 31 chains on switch 30's bit
  either way. The scene cuts test the switches around them (`bank_cut_next`), so none fires in the fallback.
- **The retry in the battles' defeat hooks** (slot 10, X007's first call at a result 2), not in X007/X039: X007 has 326 bytes
  spare and X039's free tail needs a new pin; the data are the waterfall's (the group of switches, S2's place, the flags of
  parts A-C), generated into sync_cuts.h from the table. X1BTL115's slot 10 was an empty original function: its C is the
  same 4 bytes with the switch off (checked), and the relink places the longer one with the switch.
- **S2's flags by the cut mark**: while S1 plays, S2's 0x400-0xFFF flags live in its campaign slot; rather than writing the
  slot's layout from S1's scene, the hook sets the mark to switch 24's (`SYNC_CUT_S1_FLANKED + 1`, a value no other half
  uses) and X1EV210's dispatcher clears 0x854-0x856 and B10's won flag (0x3B2, the shared won range) at S2's next entry.
- **The retry switch for B10's loss**: the move is B10's defeat exit (16 -> 93), which never matches otherwise, but a B10
  lost in its first part (not resumed) must stay S2's own retry. Its `after` is a bit no switch sets (54), set by the hook with
  its own bit (53) cleared, so it fires once per resumed loss.
- **O156**: x002_main's BATTLE_PREP test calls `x039_split_begin` (X039 is resident; the battle id is in the game state
  there; the call clears 0x109, which the test has just found clear). Only with BATTLE_PREP and SPLIT_BATTLE: +12 bytes in
  x002_main; every other build identical.

## 28 Nov 2026, bprep3b: the battle preparation screen, rounds 48-49 (BPS14-BPS16)

The user's answers (answers_48.md, answers_49.md, DECISIONS rounds 48-49); report Work/runs/agents/2026-11-27_bprep3.md,
section "Rounds 48-49".
- **Two rows that scroll** (BPS15): the grid keeps the cursor's row in the whole list (S.row) and the first row shown
  (S.top); Up / Down past the rows shown scroll by one and redraw the 16 cells (as a page turn did); Left / Right stop at a
  row's ends (the page turn is gone). The two X003 cursors that were page arrows are now the up / down arrows: no cursor is
  freed for step 4.
- **The 2 x 8 layout** (BPS16 A): the lines a TV shows (8-231 of 240, the screenshots') decided the places: the grid's frame
  from line 14 as the mockup, the member window right under it, 58 lines under that for the storage bar. The prompt stays at
  X021's own place (its yes / no at 212), so the bar and the prompt share lines: step 4's to settle.
- **ITEM** (BPS14 B): the banks already hold "ITEM" (message 0x9B) in all three scenarios, so no message is added.
- **The battles' own placements**: the driver's deployment check failed in S2 47, 55, 57, 63. Runs with the screen skipped
  showed the game's own code (hook 27) putting those members there, so the driver now models it (BATTLE_CELLS, S2 63's
  list). They also showed S2 47 fielding 8 without the screen (the table's 7 and Zero) and 7 with it (Zero's lock counted
  against the 7): Zero is now a guest lock (BPREP_LOCK_GUEST), one over the limit and written last, as the game's id order
  has him.
- **The prompt's "?"**: the driver's text reader dropped unknown glyphs by replacing them with "?" and then removing every
  "?", the text's own too; unknown glyphs are now U+FFFD and fail the check.

## 28 Nov 2026, sync6: round 48 WF2, WF4, WF6 (the fallback's chapter ends, a retry after B10 won, part B's fade)

- **The fallback now arms switch 28 early, not switch 30** (WF2 "B) for now": S1's chapter end after Medion's scene in the
  fallback too). Moving `armed_with` from switch 30 to switch 28 makes a B15 won before its ambush cut scene 97 at the same
  blackout as the waterfall; switches 29 and 30 then follow by the chain (switch 29's cut needs switch 28 done only, S1's
  tail needs switch 29 done), so the fallback reuses the waterfall's whole ending: no new switch, no bank file room. The
  scene C can't use `bank_cut_next` (switch k - 1 done) for a switch armed early, so the table writes the arming bit
  (`SYNC_ARM_S1_CHAPTER` = 22) and banks.h has `bank_cut_armed(k, a)`: bit a set, k not (X1END3 +8 bytes). S2 enters at its
  resume point, 103.1 in the waterfall and 102.1 in the fallback, so the switch's resume target serves both. A B15 won in its
  second part (WF3 "A)": it takes the fallback) follows the same way.
- **A retry after B10 won clears nothing** (WF4 "B)"): with switches 24-27 left done no cut is armed (each cut tests its own
  switch next), so B15 is fought whole, and scene 97's cut (switch 28, the next) takes S2 back to its kept resume point
  103.1 for part D. Only S1's hook can see B10 won (switch 27 done); `other == 2` is a constant in the always-inline
  `sync_fall_retry`, so X1BTL210's copy folds the test away (X1BTL115 +4 bytes, X1BTL210 4 bytes shorter by the reordered
  stores).
- **Part B's fade** (WF6 "B) for now"): the skip only needs X022's skip flag (`BANK_SKIP_MSG`); the display bit was the
  blackout, so the scene's own `s1st_fade_to_black` / `s1st_fade_in` (each with its wait) replace `bank_ff_start` /
  `bank_ff_end` there (X1EV210 +36 bytes). X022's skip end at a message (never 0x7FFF) is unchanged.
- **sync5_lossA3's forced loss came too late**: X007 checks the leader's HP at each turn's start; the unit under way 600
  frames after the record reached the bridge, whose scene and cut (slot 8, after the action) end the battle with 61 before
  the next check. `--force-loss BANK:ROW:FRAMES` (1 frame) puts it before the first turn.

## 28 Nov 2026, SF3PC requests 40 and 41 (builder from an export; S1 port from the original discs alone)

- **Request 41, SF3_NO_DEV_DISCS=1**: `app_paths.default_discs()` (the developer's disc list, tools/text/x5lib.py DISCS, used
  when the app runs from the repo or an export) returns `{}` when the variable is set to anything but empty, 0, false, no.
  `disc_paths()` then gives only the player's (or the caller's) discs. Unset: unchanged. Test:
  tools/builder/test_no_dev_discs.py; docs/BUILDER_GUIDE.md (disc slots).
- **Request 40, reproduced on main (acf31387), not changed**: US S1 + JP S2 Rev A + JP S3 (no translation) still stops in
  port_scenes.py at "X5ASPI_2.BIN: ported bank too big (65960)". Cause: the bank is S3's own shared text part plus the
  source's dialogue; the original S3 bank carries its whole 781-glyph kanji table (18,744 bytes, a translated S3 has none: 45,596
  bytes against 63,772) and S1's English dialogue (12,457 code units) replaces S3's Japanese family strings (8,918). Keeping
  only the kanji the strings use fits X5ASPI_2 but four more banks stay over (X5BAKAIN 65,644, X5MAROIN 65,816, X5MARO_1
  66,108, X5SEGAL 65,820): a design question, left open (Work/runs/agents/2026-11-28_pcreq4041.md).

## 28 Nov 2026, bprep4: the battle preparation screen, step 4 (the storage bar, two-press swaps, passing items)

The user's answers BPS9, BPS10 (round 48), round 49's follow-up, BP16, BP18 A, BP19 B; report
Work/runs/agents/2026-11-28_bprep4.md.
- **One swap for every case**: a place is a member's slot (0-5) or the depot's (a kind on the bar, or the empty cell after
  them); `swap(a, b)` exchanges the two items by the game's rules (`leaves`: no cursed or stuck piece off; `fits`: a worn
  slot only what X002 export 66 puts there and export 42 allows, the depot as x026_deposit / x026_depot_full, no 0x100 to
  another member as x008_item_give), then closes the bags up and recomputes (as X002 exports 45 / 46). Equipping, taking
  off, storing, taking, passing and the full-bag exchange are all that one call; the driver models the same rules on its
  own copy of the records and the depot and checks both after every press.
- **Room**: the overlay grew from 9,142 to 12,418 bytes (+ the 934 icon bytes): over the 12,032 X002 read, so
  BPREP_CODE_BYTES went to 0x4000 (X002's constant; the table at +0x3F00, the state from 0x0607C000, 3,872 bytes).
- **The overlay without OPT_SCENARIO_BANKS**: banks_build.py builds every overlay beside the modules without it (banks.h's
  layer symbols), so the first S1 / S2 runs listed the depot without the scenarios' own items (300-317) and the driver's
  cells came out off by them (a store landed on 0x67 in S2). banks_build.py now passes -DBPREP_BANK_ITEMS=1.
- **Step 3's icons leaked**: the member window closed under the prompt and opened again made 10 new textures without
  freeing the old (VDP1 memory lost at every prompt); `icons_new` frees them first.
- **X003's small digits**: export 20 with a digit count n gives n + 1 characters (a space first): 0 gives the number alone.
- **Cursors**: X003's four are the grid's, its two arrows and the item cursor; the pick's box and the giver's box take
  what is left after them (`marks` runs last), else the picked icon blinks (proven with every character in the force,
  SYNTHETIC, the grid scrolled so both arrows are out).
- **Round 50** (answers_50.md): BPS19 B in `cursor_move` (only the last row can be short, so Left past a row's first
  always lands on a full row's last); the member window's contents 3 lines higher (MW_DY: measured on the S3 screen, the
  name's top 3 lines under the inside's first line and the last stat row and second icon row 3 into the bottom frame),
  the headings centred with X003 export 29's width; BPS17 A needed no change in the overlay (David and Fynnding were
  already refused): the driver now models the battles' own fill (FILLS, `Model.filled`) and the runs show it.

## 28 Nov 2026, bprep5: the battle preparation screen, round 51's layout answers (BPS24, BPS25)

Report Work/runs/agents/2026-11-28_bprep5.md.
- **BPS24**: `bar_draw` puts each count (X003 export 20, the small digits) so that its last digit ends on the icon's right
  edge and its ink on the icon's bottom edge: x = BAR_X(c) + 9 - 8 * digits, `COUNT_Y` 14 (was centred, y 16). A count
  of 1 still shows nothing.
- **BPS25**: `member_draw` no longer writes MAGIC / EQUIP / ITEM (and `x003_msg_width`, `HEAD_X`, `HEAD_Y`, `MSG_*` are
  gone). The icon rows' centres are `ICON_Y(r)` = 28 + 26 r (were 34 and 58, the second row 3 lines into the frame), the
  columns as before (spells 150 / 174, worn 208, bag 248 / 274). The text got its room back: name row at -1, stat rows
  `ROW(k)` = 14 + 13 k (were -3 and 12 + 14 k, everything squeezed 3 lines up in round 50), so the ink (y + 3 .. y + 14)
  ends inside the 69-line window. The driver (emu/battle_prep_play.py) models both.

## 28 Nov 2026, bprep6: blank empty places, and the battle preparation screen opens only with more members than slots (round 54)

Report Work/runs/agents/2026-11-28_bprep6.md. Branch battle-prep-6.
- **Empty places drew an icon (bug)**: every empty portrait, spell, equipment, item and storage place shows the one 8 x 8
  "blank" texture (colour 0, transparent). `grid_open` made it with `s1st_tex_set(h, 8, 8, 2, -1, 64)`, whose source -1 means
  "zeroes": `s1st_tex_set` does `zero = 0; s1st_dma_fill(vram, &zero, bytes)`, the address of a word on its own stack. The fill
  is the SCU's DMA with the source held (`sgl_scu_fill`, 1st_sgl5.c); `sgl_scu_dma` starts the channel and returns, so the
  DMA reads that stack word after `s1st_tex_set` has returned and the stack is written again, and the frame interrupt's
  own copies can set the add value back and turn the fill into a copy (the race 1st_sgl5.c keeps). In the harness' runs the
  stack word was 0 (blank cells in every screenshot); in real play the texture took whatever was there. Fix: the texture is
  copied from `S.zero` (64 bytes in the overlay's state, which stays put): `s1st_tex_set(.., (u32)S.zero, 64)`. No other use
  of source -1 in the overlay (the faces and icons copy from BUF). The driver checks it (`blank_check`: every 8 x 8 sprite's
  64 texture bytes are 0, and 16 + 10 + 10 elements are in the command list).
- **When the screen opens (round 54, adds to BP6)**: only when the members who could be deployed outnumber the battle's slots.
  `bprep_slots(g)` (the old `battle_limit`, now in battle_prep.h) is shared. X002 (`x002_bprep_wanted`, called in x002_main's
  screen condition after the existing ones): the PD (bank 3) as before; a battle with a story lock (`BPREP_LOCKED(bank, b)`,
  battle_prep.h: S1 25, 28; S2 47, 51, 54-58, 61, 63, 68; bprep_build.py `table()` stops the build when a lock's battle is
  not listed) reads the overlay whatever the counts, as a lock can add a member who fights or lower the limit; a force of 0 or
  over 4: none; otherwise the force's members (X002 export 20's count: active and reserve, HP not looked at) above the slots:
  the overlay is read as before, else nothing is read and the battle starts as with the switch off. The overlay's
  `force_read` then counts exactly: members with HP or made to fight, less those kept out, against the limit with the locks'
  own (S1 25's 11, a guest's one more); not above: no screen (bprep_main returns at once). So a force with more members than
  slots of whom too few have HP, and the lock battles, read the overlay, which leaves at once.
  X002 with the switch is 180 bytes longer (X002 has little room: a first version with an HP loop and a table-sector read
  was 432 and 60 over ALL's room in the fit check, a second 360 and 56 over the all-in-one Definitive's: "X002 needs 11,804
  bytes where 11,748 are free", build.py definitive).
- **Not changed**: BP6's exclusions, holding Start, the PD's picture, RESERVES_ALWAYS' fit.

## 28 Nov 2026, rsound: Revised Soundtrack built (REVISED_SOUNDTRACK)

The user (MU2 follow-up, round 50): "just go with A for now and build, will adjust later". Study and data: `Work/runs/agents/
2026-11-27_soundtrack.md`, `data/music/battle_music.csv` (149 rows). Branch `revised-soundtrack-1`; report
`Work/runs/agents/2026-11-28_rsound.md`.

- **Data into tables, not into C.** `tools/music/revised_soundtrack.py` reads the CSV and writes the `revised` song of every
  row that differs from `original`: the scene table's +8 (source `row`) and the front table's music bytes (source `front`).
  S1/S2/PD: the bank's `rows` / `fronts` (banks_build.py `revised_soundtrack()`, in `banks` and `banks_pd`); S3: X002.BIN's table
  0x0602F7D0 and front table 0x06030264 (banks_build.py `banks` patches the X002 every all-in-one and S1/S2 image carries;
  recipes.py `build_revised_soundtrack` writes a patched copy for the S3 builds, passed as `--file X002.BIN=`). Each target is
  compared with the CSV's `original` first (a table that isn't the CSV's stops the build: all 149 rows matched the Work copies'
  tables and S3's X002); an id outside 0x01-0x47 is refused. A front byte of 0 takes front 1's song, so every front of a battle
  with a changed row is written together.
- **The engine plays them already** (x002 main loop at the battle's start; `x007_front_change` -> export 5 -> export 3 at each
  front change), so no engine function changed. The scene files' own requests by literal id (S1 X1BTL128, S2 X1BTL226 and X1BTL228,
  S3 X1BTL328 and X1BTL329) are `RS_PLAY(id)` (decomp/include/revised_soundtrack.h): the literal with the switch off, export 3 with
  it on. The first form, `s1st_sound_cmd(*(s16 *)(row + 8))`, made X1BTL328's 0x0605EB14 and 0x06060158 outgrow their packed slots
  ("carries build option code"): export 3 costs the same as the literal. S2 X1BTL226 0x0605F79C still gets 8 bytes over (C 1620,
  slot 1612) and is relinked as the image takes such files (fitcheck lists it "NOT BUILT": its packed build refuses, the relink
  is made, and the all-in-one image build took the relinked file).
- **One valued switch**: the CSV's single `code` row (S2 B28, inside the tank after Mad Garvin arrives) is `RS_GARVIN_SONG=N`
  (catalog.soundtrack_switches; no switch while it is 0x09), read by `RS_GARVIN()` at the two requests of 0x09 in X1BTL228.
- **Catalog**: `revised-soundtrack` available, `requires: stha-music` dropped (every revised id is one of S3's own songs;
  tools/builder/test_framework.py no longer uses it as its example of a Framework item brought in by a requirement), wording
  through wording.xlsx.
- **Switch off**: `build.py fitcheck S1 S2 ALL --off --ident` (the 35 packed modules equal the nightly baseline); the five scene files built
  packed with no switch from the branch and from its parent: byte-identical (Work/tmp/rsound/ident_scenes.py).
- **Beetle** (emu/revised_soundtrack_play.py, all-in-one with the item on, the user's real saves continued inside battles; 1ST's
  music queue read from RAM each frame): see the report's table. S2 B18's second floor plays 0x11 (the first time the real game
  shows that floor with the item), S1 B6 alternates 0x31 / 0x18 across front changes, S2 B28 0x22 / 0x44.

## 28 Nov 2026, textbug: garbage and repeated lines at the end of a message with Message Speed Instant

The user's state of the Synchronology's Gabriel's room (Fey, "You again, Fey...", S3 X5DREAM 0x968): garbage glyphs after the last line and two more
lines, repeated, below the window. Report Work/runs/agents/2026-11-28_textbug.md.
- **Cause**: decomp/s3/x003.c `x003_instant_on` (OPT_MENU_INSTANT_TEXT, options2a) was true after a code 1 or 2 whose button wait had been answered; the stream
  typed on past the page's end through stale ring words (14-wide kanji) until the pool of 255 elements ran out (ENGINE_NOTES, "Instant went on past a page's end").
- **Fix**: `(u32)code > 2` in place of `code != 0` (0, 1, 2 stop). Only Instant builds' bytes change; the switch-off fitcheck stays identical.
- **Not**: Leaders Speak, X003's item text room, FIX_TEXT_CODE_14, PD_TEXT_LAYER_ROWS, FIX_TEXT_STREAMS_WAIT (the line is S3's own, unchanged).

## 28 Nov 2026, one-room-fit: the one Gabriel's room fits with the debug switches off (O176)

decomp/s3/scenes/x1dream.c, `OPT_CAMPAIGN_SELECT` only; no change in behaviour (the same C, called instead of inlined).
- **Problem**: the room's main function 0x0605E714 (slot 7,360 bytes) did not fit with CAMPAIGN_SELECT on and STRIP_DEBUG off (Retail debug
  mode): `--pack-keep` refused it ("would stay the original's code but carries build option code").
- **The measurement was short**: tools/decomp/codespace.py built the switch without `-DCAMPSEL_FILE` (the builder gives the disc file's id), so
  `if (CAMPSEL_FILE)` was `if (0)` and the Begin -> list code (CAMPSEL_OPEN, the X033 reload) was left out: 7,736 bytes measured, about 100 more in a real
  build (7,400 alone, 7,376 with DEBUG_PAD1 and FIX_CARRY_ITEM_SHIFT, after the helper below). `flags()` now adds `-DCAMPSEL_FILE=1190` with the switch.
  The 1356-byte hole list was right; the first helper alone (7,324 measured with the file 0) would not have fitted a real build.
- **Fix**: S2's import is one HELPER, `dream_s2_import(lines)` at 0x06060FA4 (`HELPER(0x06060FA4)`, in the dead tail of the library function 0x06060C28:
  its C is 892 of 1,424 bytes, 532 free): `lines` 0 is S2's earlier-game prompt (files counted, window, yes / no, file menu) and the carry walk
  (was `static dream_carry_s2`, inlined once) with CAMPSEL_IMPORT set, returning 0 no import / 1 imported / -1 ask again (the room: `r = ...;
  if (r < 0) continue; started = r; break;`); `lines` 1 the nine lines after a carried record, as a loop over the three runs (say runs of 1, 3,
  2 starting at +16, +18, +22, each followed by a window at the run's id + its count: +17, +21, +24). The carry's reads of the gold and the two
  count tables come after the file menu, as before.
- **Sizes** (real flags, CAMPSEL_FILE set): main 7,400 -> 7,316 alone, 7,296 with DEBUG_PAD1 + FIX_CARRY_ITEM_SHIFT (slot 7,360); with the whole
  all-in-one flag set (fitcheck ALL + retail-debug-mode) 7,296; the helper 532 of 532.

## 29 Nov 2026, click2: FIX_SND_SLOT_LRU (O177)

decomp/drv68k/lv3.c `midi_note_on` / `midi_note_off`, switch `FIX_SND_SLOT_LRU` (Core, Definitive preset, catalog snd-slot-lru-fix); the user's answers CK1-CK3.
- **Fix**: note-off stamps +0x3E of a freed slot with the note counter; note-on's free-slot choice takes the free slot released longest ago, not the
  lowest-numbered one (the old choice cut the release tails, the clicks of 0x26 / 0x31 and most busy songs).
- **Checks**: switch off byte-identical to before; rtest lv3 switch off all same; tick bench (snd_fix_test.py, new tools/drv68k/slot_lru_test.py) with effects on
  players 2-7: effects start as often, slot occupancy the same; Beetle 0x26 39 -> 0, 0x31 83 -> 8 click events in 60 s (ENGINE_NOTES, "Slot choice cuts release tails").
- **Not changed**: program 2's hard attack (CK3), the priority order when no slot is free, S1's driver 2.08 (no C).
## Combat scene loads measured, LD4 not built (combat1, 30 Nov 2026, branch combat-load-1)

- Read-only diagnosis: `emu/combat_probe.py` (a battle state, units AI-led, per-V-blank CD record, optional RAM snapshots and pokes) and `emu/combat_windows.py`
  (black windows split into combat entry / exit with reads, seek, transfer and the remainder). The user's RetroArch states load in the Beetle harness only with the 4 MB
  cartridge option (saved with it; without it `retro_unserialize` fails).
- Result and ENGINE_NOTES "Combat load anatomy": a combat is about 4.1 s of black on every image (original included); the all-in-one adds at most 0.15 s.
- LD4 (cache ITEM_CG.DAT, CBW00.CHP, the repeated `_SxX017`): not built. No free RAM (8 snapshots, no zero page in all), and the poke test shows the ITEM_CG read is off the
  exit's critical path (same window with the read moved under the lit map). `_SxX017`'s second read is in `banks.c` (another branch). The in-cartridge form is the
  "4MB only" variation proposed in the report. No engine or catalog change in this commit; no jobs queued (nothing to build).
- 30 Nov 2026, layer-room: the scenario layer had 16 B left in the all-in-one with the Synchronology and no RAM range could be proved unused in all scenarios, so the scene-set wrappers of a set without a bank file (260 B each: PD in every build but the PD Standalone, S1 / S2 in the builds without them) became aliases of one 4-byte trap: 15,584 -> 15,324 of 15,600 B (`decomp/s3/banks.c`, ENGINE_NOTES "The scenario layer's room").
- 30 Nov 2026, wide ids phase 3 (46a): `docs/PC_SIZES.md` (new, docs only): 29 limits surveyed for the PC build (X005 pool 80 -> 256, X006 window up to 16 x 16, matrix stack 128 levels, effect slots, face table 65,536 rows, id-indexed tables at the caps), `PC_SZ_*` map in 0x24000000-0x24EFFFFF (7.9 MB used), work lists for phases 4 and 5; pointer from EXTENSION_LIMITS.md. No code, no jobs.
## 29 Nov 2026, sync7: the Imperial district meeting from Medion's side only, and the fountain that stood still

The user's round 55 (DECISIONS): "the fountain in central Saraband is not flowing" and "The transition to Medion after Synbios encounters the guards in the Imperial district is akward, it fades out mid conversation".
- **Fountain, cause**: S1's and S2's map files keep the texture animation table (header word 6) in 16-bit words; S3's X006 (`x006_texanim_init` 0x06044688, `x006_texanim_frame` 0x0604473C), which both scenarios run on, reads 32-bit words, so none of the 221 ported maps animated. Fix: build switch FIX_MAP_ANIMS (catalog `map-animations-fix`, Bug fixes, in the Definitive preset): `tools/port/mpd_anims.py widen_anims` writes the table in 32-bit words in the header area's free space and repoints word 6; `banks_build.py map_anims` applies it to the scenario's map files. No C. ENGINE_NOTES "Map texture animations in 16-bit words".
- **Meeting**: S1's X1SARA3 `f_0605E17C` leaves at the cutscene's start (flag 0x432, move 43 -> 6.1); S2's X1SAR_W `f_0605E180` plays the whole meeting and, with `sync_m` (bank_cut_in), S1's party beats and S1's soldiers' lines (7 lines appended to X5SAR_W by `tools/text/sync_lines.py`, `data/text/sync_lines.csv`). S1_MEETING cut now: next 0x96B, first 0x9B9. `emu/sync_run.py` gained --via, --scene-shot, --msg-shot-delay.
- **Switch off**: bank_cut_* is 0 and the new steps return nothing without their switches (check: the fitcheck jobs sy7_*).

## 29 Nov 2026, sync8: the meeting's tail, the party leader's lines, the port fix in Core, the proof's boot

The user's round 57 answers (DECISIONS): SY1 A, SY2 A, SY3 A, SY4 B, MA1.
- **SY1 (tail)**: X1SAR_W `f_0605E180`, with `sync_m`, after S2's own ending (Synbios's reply 0x945 is S2's; S1's silent 0x85C is filled from it by Leaders Speak, so it is not shown twice): the party (actors 0-3) stands where S1 has it, Dantares's line (S1's X5SARA3 0x85D, appended to X5SAR_W as 0x9F3 by `tools/text/sync_lines.py`, ids only in `data/text/sync_lines.csv`) and S1's walk (1, 3, 2 into 0, then 0 away to 0x4F00000.0x1F00000). The exit into B1 stays the switch table's (S1's X1SARA3 leaves before the meeting, flag 0x432, move 43 -> 6.1).
- **SY2/SY3 (A)**: nothing changed (S2's camera after the party's beats, no timing tuning).
- **SY4 (B)**: S2's five silent party-leader lines (`x022_say_face(0,0x80,0)`: 0x92C, 0x935, 0x93C, 0x941, 0x944) show, with `sync_m`, appended copies of S1's lines (0x843, 0x84C, 0x853, 0x858, 0x85B; ports ids 0x9EE-0x9F2), whatever Leaders Speak is: the message counter (0x06023B04) is set to the copy and, after the call, to the saved value + 1. The step runs in every Synchronology build (banks_build.py `sync_lines_banks`), so its switch is the Synchronology's own.
- **MA1**: `map-animations-fix` moved to Core > Port fixes (`tools/builder/catalog/core/port-fixes/`, a new Core subsection, locked like the rest of Core): a fix of the port, not of the original games; on in every template that has ported maps (Core is on in every template but Base). Wording in wording.xlsx (`folder.core.port-fixes.*`, the item's description), BUILDER_GUIDE's Core list.
- **Proof harness**: `emu/sync_run.py` boots as `emu/one_room_play.py` case sync does (power-on, Start, S1's wake-up lines, the menu, Begin, the Campaign select's Synchronology 0x30, S2's told lines, the three names, the farewell, the fade into scene 0x2E.1); `--old-boot` keeps the old way for earlier images.

## 29 Nov 2026, spconv: sprite portraits in conversation (rounds 55 and 57, SP2 "B)")

decomp/include/sprite_portrait.h, decomp/s3/x022.c, x017.c (call only); OPT_SPRITE_PORTRAITS only, off byte-identical.
- **Look**: in X022's message window a sprite portrait is the sprite at its own size (1x), centred in a 48 x 48 window (63 x 63 with the frame), the
  top-left x, y unchanged, shrunk to fit if larger than 48. X017's pages keep 1.5x and 64 x 64; real faces keep the 64 x 64 window.
- **Code**: `sp_compose(..., box, st0)`: box 64 or 48, st0 the first step (0xAAAB the pages, 0x10000 conversation); the 64-wide stride and the 64 x 64
  clear stay. `x022_sp_make` writes a 48 x 48 header; `x022_portrait_open_face` opens `x003_window(x, y, SP_BOX(face), SP_BOX(face), kind)`;
  `x022_portrait_show` puts the face command at SP_BOX/2 (the window's centre; the face command's +8/+10 were 32, 32). The face's word 26 size is 48 wide / 6.
- **Checked**: see Work/runs/agents/2026-11-29_spconv_handover.md (queued jobs spc_*). The `build_modules --pack` of X017 / X022 with the preset fails on
  main as well (no room by that tool alone); the builder's own relink is the check.
- 30 Nov 2026, wide ids phase 1 (47a): SGL's two caps are PLATFORM_PC variables (sgl_cap_points, sgl_cap_polys; sf3.h) read by sgl_screen_init (1st_sgl5.c, GBR+136's two halves) and 1ST's combat reset of GBR+136 (1st.c); Saturn code untouched, proof w1_fit/w1_fit_sync (ident covers 1ST.BIN).

- **30 Nov 2026, x007-room (O178): X007 10 bytes over with Retail debug mode in the all-in-one with the Synchronology**: retail debug turns STRIP_DEBUG off (332 bytes back
  in X007). `x007_cb_make` (COLOUR_BLIND_PALETTE under CONFIG_PAGE, 248 bytes, the log's own "next candidate" of 27 Nov) now lives in X039 as `x039_cb_make`
  (pin 0x060C6B60, 256 bytes, `layouts: relinked`, config_page.h `CFG_AT_CB_MAKE`, called by address as `x039_fac_pick` is) when OPT_SPLIT_BATTLE is on
  (`CFG_CB_IN_X039`); the code and its `CB_FILL` macro (moved to magic_range.h from x007.c) are unchanged, so every build without the split battles compiles as before.


- **30 Nov 2026, x007-room (O178): X007 10 bytes over with Retail debug mode in the all-in-one with the Synchronology**: retail debug turns STRIP_DEBUG off (332 bytes back in X007).
  The user removed ENEMY_MOVE_SPEED ("it's not worth that size - move speed can remain fixed, the default pace is fine"): x007_ai_turn's speed stores and x007_unit_walk_path's Instant walk
  (the 228 bytes at the switch's top value, more with CONFIG_PAGE where the code for every speed is built), the options page's row (x018.c, config_page_text.h), the catalog item
  and its wording are gone. The game-state byte 0x113's low nibble (CFG_B_B) stays reserved (0), so saves and SF3GLOBAL keep their layout. Not needed, so not done: x007_cb_make to X039
  (tried and reverted: pin 0x060C6B60, 248 bytes; the next candidate if X007 needs room again, with emu/colour_blind_scope_test.py and emu/config_page_play.py).

## 30 Nov 2026: the one Gabriel's room, round 2 (branch room-2; DECISIONS rounds 57 IN9, IN10, IN12 and 58 IN9)
- IN12: `CAMPSEL_LOCK` 60 -> 40 loop waits; a button still held after the lock chooses (as built).
- IN10: `x1dream.c` `named:`: the questionnaire (S3's prompt 0x96E, then 0x96F-0x990) asked for S2 (S1's part, up to the 0x52D question) and
  S3 (both parts) when no complete earlier save was imported, the retail debug gate gone under `OPT_CAMPAIGN_SELECT`; the Synchronology
  and S1 ask nothing. `GS[0x102]` kept for S2; no flag 0x16F / naming prompt for S2 (ENGINE_NOTES "The one Gabriel's room").
  Round 61 RM1: S3's "name everyone?" (0x99E, `f_0605E5D0`) is skipped in the one room (no call under `OPT_CAMPAIGN_SELECT`), S3's gold bonus kept;
  `emu/one_room_play.py` expects 0x99E / 0x9A0-0x9A3 never shown and the S3 farewell 0x9A8, 0x9A9.
- IN9: the Synchronology's farewell is S2's own line (Medion, `{0011}{0015}`; the `{0010}` copy 0x9FF is gone, 49 room lines); Load's
  closing pair (0x9E2 / 0x9E3) takes `{0010}` (the save's leader, `GS[0x100]`) in place of Synbios's `{0011}{0001}` (csv edits).
- Size: main 0x0605E714 7,272 of 7,360 bytes (debug kept), 7,148 stripped. `emu/one_room_play.py`: cases q2, q3, q3imp, the lock and
  Load cases changed (the leader read at the closing line), the Synchronology's farewell names unit 0x14.
- **WM1 (wide-mon-fix, 30 Nov 2026)**: `mon_bank_load` (WIDE_MONSTER_IDS) reads the bank file only when the directory has it and the slot lies inside it (`mon_file_has`): the original S3 disc has no `_MBANK.BIN` and the read never completed (hang at scene 4.1); the scene-start 7-record window found by SF3PC widecheck is cycle timing from the switch's X003 code (ENGINE_NOTES, not a logic difference). Test `tools/decomp/wide_ids_bankfile_test.py`.
- 30 Nov 2026, wide ids phase 6 (shops, the pilot): X023 reads of the shop id's row, town and list through WIDE_SEL(SHOPS, ...) with PLATFORM_PC helpers over PC_IDX_SHOPS planes 0-3; Saturn x023.c object identical to main (cmp of the .o); recipe and site table in docs/WIDE_IDS.md sections 5-6; proof w6_fit/w6_fit_sync.
## The 4MB-only RAM cartridge read cache (cartcache, 30 Nov 2026, branch ramcart-cache on combat-load-1)

- `OPT_RAMCART_CACHE` (options.h; catalog `tweaks/ease-of-use/ramcart-cache.json`, `cart_only: true`, words through `wording.set_text`; BUILDER_GUIDE section "4MB only"): 1ST's CD read queue keeps
  the files it reads into work RAM in the 4 MB RAM cartridge and serves later reads by a copy (64 KB a frame); read-aheads of a cached file are skipped. Cartridge detection and A-bus set-up at
  `s1st_cd_init` from Sega's Technical Bulletin 47 (ID 0x5C at 0x24FFFFFF, 1 written to 0x257EFFFE, ASR0 0x23301FF0, AREF 0x13): unverified on real hardware. ENGINE_NOTES "The RAM cartridge read cache".
- The code sits in `RC_*` macros: the packed build keeps 0x06011B54, 0x06011CA0 and 0x06012238 original for want of room, and `hybrid.py` refuses a kept function whose text names `OPT_`; the
  macros hide it as `DEBUG_ON` does. The packed 1ST with the switch off is byte-identical to combat-load-1's (cmp of 1ST.BIN, `build_modules.py --pack --pack-keep`); with it on the packed
  build refuses (the kept functions carry option code, which banks_build tolerates: the relink builds them).
- Plan: a `cart_only` mod makes the plan need the cartridge and warns on the no-cartridge target (fix: the cartridge target); `tools/builder/test_ramcart_cache.py`.
- Checks queued (rc_*): fitcheck, fitcheck with the switch, the Definitive with it, boot_check with and without the cartridge, combat timing runs with and without the cartridge. Results in the handover.

- 30 Nov 2026, wide ids phase 7: OPT_WIDE_SPELLS (decomp/include/wide_spells.h, WIDE_IDS.md section 6): spell ids are 16 bits on the PC, the high bytes in the SPELLS window's planes; X002, X003, X008, X011/X021, X012, X013, X014/X044, X017, X031/X033, X032 converted (X007 left to its branch); Saturn objects identical (per module, then w7_fit / w7_fit_sync).
- 30 Nov 2026, wide ids phase 2 (47b): the combat defender over 512 polygons: X014's gouraud numbering (x014_gouraud_number 0x0609623C) lets a polygon past 512 take record base + 0x200, which for the far side is record 0x400 = 0x060B8000, the part pool's head (X044 caps one lower and cannot reach it); on PC (`pc_model_polys`, sf3.h; X014 and X044) the records (PC_SZ_GOU_RECS) and shade table (PC_SZ_GOU_SHADE) leave the pools and hold up to 640 a side (VDP1 handles 0xFA00-0xFEFF); Saturn code untouched.
- **X045 room (x045-room, 30 Nov 2026)**: the all-in-one with WIDE_MONSTER_IDS failed (X045: a 76-byte function finds no free part, 60 bytes left). Only `x045_bank_key` grew with the switch (164 -> 188 bytes: `mon_id_of`'s 16-bit read before every compare); its tail re-cut (`BANK_VOICE_CHR` folded into the branches: -1 for 0x70 / 0x9C first, then S1 0x80 -> 0x10035, 0xA7 -> -1; S2 0x80 -> -1; same answer for all 65,536 ids, both discs) is 168 on / 152 off (-12 off, +4 on over the old off). No gameplay change; FIX_BANK_VOICES off and the switches-off build untouched.

- **30 Nov 2026, wide ids phase 9 (classes), branch wide-ids-9**: `OPT_WIDE_CLASSES` (PC only, default 0): `decomp/include/wide_classes.h`, the class byte at record +0x78 with a hi plane, tiers and the first promotion from tables; X002, X013, X024, X031, X033, X007, X008, X017; docs/WIDE_IDS.md section 8. Saturn objects of every changed module byte-identical to main (SH-2 GCC compare).
## 30 Nov 2026, syncb3: S1's battle B3 split at the first boss, the generals' conversation in two halves around it

The user's round 59 (DECISIONS): the camp scene's second half (from the darkening to Crewart leaving the HQ after blushing) after either of S1 B3's two bosses falls, and the rest from Fiderit's "It must be hard for you, Prince Medion" once the second falls. Branch `sync-b3-split` (on sync-opening-7).
- **Map** (workbook S2 56, the HQ's conversation, C counter = id + 0x9A): first half to 0x906 (blackout, C 0x9A0, switch 7 as before); second half 0x907-0x92C, Crewart (actor 0x44) walks off after 0x92C (C 0x9C6); Fiderit's 0x933 = C 0x9CD, the end 0x93B. Arrawnt's 0x92D and Mageron's 0x92E-0x932 are in neither half (the user's two cut points; one line each to move). S1 B3's two bosses: `x012_find_boss`'s unit and unit 0x87.
- **Table**: `tools/sync/switch_table.py` EXTRA['Garzel and Franz leave'] adds S1 8 -> 255 (hold 8.1, `SYNC_CUT_S1_B3`, into S2 56.1 as a set place) and S2 56 -> 255 (hold 56.1, `SYNC_CUT_S2_GENERALS2`, next 0x9C7, first 0x9CD, mark); "both bosses are killed" gets `after_as` (the fallback). 53 -> 55 switches; `sync_cuts.h` and `phase1_switches.json` regenerated (every done index after 7 is +2).
- **Code**: X1BTL103 `f_0605F1D8` (slot 8): exactly one boss down -> fade, `split_arm()`, `bank_cut_move(255, 1)`, return 61 (the waterfall's X1BTL115 slot 8 pattern). X1S2SRM1: `f_0605EA00` skips to 0x9CD on the new mark and sets the end's flags only when `bank_cut_pending()` (banks.h, new) is 0; `f_0605EAF0` keeps a 0x9CD skip through the blackout (and leaves the ticking out), and cuts out at Crewart's walk-off. Switch off: every addition is under BANK_SYNC (or a macro that is 0).
- **Harness**: `emu/sync_run.py --kill-first BANK:ROW:~ID,ID` (every enemy but those; and a row's later forced wins drop every enemy once the first was used).
- **Checked**: both files syntax-check and build (`scenes.py --disc S1 build X1BTL103`, packed, BANK_SYNC / OPT_SPLIT_BATTLE on: `f_0605F1D8` 272 bytes, moved within its file). Queued: fitcheck, the Definitive image, the sync_run proof (handover `Work/runs/agents/2026-11-30_syncb3_handover.md`).
## 30 Nov 2026, night2: load-time and one-room checks in the nightly run

Two aio steps in tools/nightly.py (opt-in, with the other all-in-one steps: `queue --only load_aio,room_aio [--image CUE]`).

- **load_aio** records two runs on the all-in-one with the CD-log core (`emu/cdlog_wrap.py`, the load work's wrap.py moved into the repo:
  the Beetle build with retro_sf3cd_events / retro_sf3cd_counters, a built file outside the repo, SF3_CDLOG_CORE or
  P:/sf3-toolchain/beetle-saturn-cdlog; the step SKIPs without it). Per frame it keeps the scene, the picture's luminance, the drive's seeks
  (target FAD, delta, ms by Beetle's seek model: 80 ms + 26 clocks a sector, +6.6 ms backwards or 150+ sectors forward) and the sectors
  delivered. `emu/load_check.py` cuts the record into transitions: a run of 8+ frames at luminance <= 3, widened back to where the fade
  began and on to the first lit frame; kind in / out for a combat (the attacker word 0x06087E84 holds a unit id during the dark / before and
  not after), else the scene change; key KIND:SCENE>SCENE#N. Measured: dark V-blanks, seek ms, reads, sectors, seeks >= 300 ms. The simulator
  of the load work is not needed (the real core's seeks are exact on a real run). Runs: `story_run.py ... s1 --campsel on` (boot, title,
  Gabriel's room, S1's opening, battle 1, its combats) and `sync_run.py` (the Synchronology's switches). Baselines
  Work/nightly/baseline/load_s1.json, load_sync.json (first run writes them; `nightly.py accept` takes the date's); FAIL when a transition is
  more than 10 % longer in dark V-blanks or seek ms (and more than 6 V-blanks / 100 ms: a small window moves a frame without a cause), faster
  ones are reported in load_<run>.md; fewer than 5 transitions in common fails (the run did not reach the baseline's places).
- **room_aio** runs emu/one_room_play.py cases s1 s2 s3 sync cancel lock load2 load3 instant, one check each (PASS on its last line).
- `queue --image CUE` (plan.json aio_image) points both at an existing image instead of the night's img_aio.
- Next addition (not built): the battle preparation screenshot check with empty cells (its harness is on an unmerged branch).
- 30 Nov 2026, wide ids phase 4 (46b): X005's object pool (pc_objects, PC_SZ_OBJECTS, 256), X006's block window (pc_view_blocks, six PC_SZ_X006_* tables, 8 to 16 blocks across, O99) and the effect slot tables (PC_SZ_FX_SPELL / PC_SZ_FX_SPECIAL filled with the Saturn's wrap) as PLATFORM_PC variables; decomp/include/pc_sizes.h holds the map and the Saturn's constants; x005/x006/x007/x008/x014/x022/x044 Saturn objects cmp-identical (docs/PC_SIZES.md section 6)
## 27 Nov 2026, pd-standalone (the builder's PD recipe, RA6, BPS3)
- **definitive-pd recipe** (tools/builder/recipes.py, banks_run with `pd`): the nightly's img_pd steps (copy, layers S1 + PD, new modules,
  new modules --opt, relink, new PD --opt, banks, image) with the template's switches; no S3 scene files and no keyed cache (the compile cache
  makes a second build 2 minutes). `image_pd` takes `--out` (the builder's prefix). It reads the project's Work folder
  (Work/pdstand/port, base, decomp_build/PD): `ready` stops without SF3_WORK_COPIES=1 (msg.build.pd.needs_work); the discs must be the
  ORIGINAL PD and S3 (pd_base's recipes check the PD files' SHA-1: the user's linked translated PD stops at X044). nightly img_pd now calls
  step_image('definitive-pd') (boot_check --scene 27).
- **RA6 1A** (x007_battle, `PD_LEADER` = RESERVES_ALWAYS && BANK_PD_COMBAT): only game state +0x100's fall loses (the key characters 0, 20, 31,
  7 no longer do: the start check of 31, the after-action chain); its voice line is the key character's own when it is one of them; any other
  leader (round 47, RA6 follow-up 2 "B)"): sound 0x103, the sad jingle of a rejected monster recruit (the recruit routine's "{name} is
  released", ENGINE_NOTES "Monster recruits"; x022_join_force's flag 0x80 jingle); the loss ending lifts the leader to 1 HP like the key
  characters. Ifs, not a ?: chain (the chain made a .rodata table the relink refuses).
- **RA6 2B / follow-up 1 "B)"**: the hero's line by game state +0x102 (0xA93 + 3 (force - 1) + n) is the battle map menu's Advice command (X007
  x007_map_menu command 1 = scene hook 14 in X1BTLP01-P10), not an opening line. The user: it stays said with the hero out of the team, as the
  original does, so nothing changes there (the x022_say filter was dropped).
- **BPS3**: HAJUNOMA.SPR (file 0xB4 of the PD disc, the picture the hub shows) -> _BPREP.BIN through bprep_build.py --scenario PD (first
  224 of its 232 rows: the last 8 are noise), file 1188 (the directory's next id after the layer and the bank file), banks_build `bprep_id`.
  The PD Standalone's BANK_ACTIVE byte reads 0, so X002 passes 3 under BANK_PD_COMBAT (bprep.c shows the picture alone for bank 3, the grid else).


## 30 Nov 2026, pd-standalone rebased on main 4698975c (pdf_*)
- Rebase over 79 main commits: conflicts in bprep_build.py (kept main's S3-disc Yes / No icons and locks, plus the PD picture: `--scenario PD`,
  `--disc PD=`), the battle-preparation catalog entry (main's text, the PD sentence and `applies_to` PD re-added), ENGINEERING_LOG (both sides),
  wording.xlsx (main's file, `msg.build.pd.needs_work` replayed with wording.set_text; wording.txt regenerated).
- X007 re-checked against main: main changed nothing in x007.c since the branch point, so the PD_LEADER / X007_PD_LEADER_CODE guards apply as
  they were (x007_battle start check of 31, the after-action chain, the loss ending's 1 HP lift).
- Queued, pdf_*: fitcheck S1 S2 ALL --off --ident, the PD Standalone image (definitive-pd with RESERVES_ALWAYS + BATTLE_PREP) with boot_check
  --scene 27, and the plays (leader / hero falls, Advice, the bprep picture): results in Work/runs/agents/2026-11-30_pd1_handover.md.
- **Advice blank-window finding (30 Nov, third session): a real fault of the PD Standalone, not the harness.** Cause: X022's face table in the
  PD-made original had 218 wrong records (face 246 = file 0), the Advice's portrait load overran RAM and the CPU stopped on an address error
  in X003's sprite allocator. Fix: tools/decomp/pd_base.py `pd_face_table` (CHOICES-style step after the recipe). Proof: ENGINE_NOTES
  "The PD Standalone's X022 face table"; the old image's table vs the PD's own (218 differ), the live state's PC (1ST 0x06014200 halt),
  free-list head 0x0603C1C0 = 0x301C0009 at the frame the hook's say runs, and the portrait + text appearing with the table poked.
- 1 Dec 2026, BF1 (round 63 A): `FIX_X014_POLY_LIMIT` (X014 `x014_gouraud_number` stops at 0x1FE as X044 does; Core bug fix, Definitive preset, catalog x014-poly-limit-fix); `emu/poly_limit_test.py` pads a battle-1 combat model to 513 / 516 / 600 polygons in RAM (SYNTHETIC) on the plain S3 disc with the original, off and on modules; results in the handover Work/runs/agents/2026-12-01_bf1_handover.md.
- 1 Dec 2026 (bf1, results): FIX_X014_POLY_LIMIT proven on the Saturn: bf1d_run_{orig,off}_{513,600} crash at f480 (pool head rewritten), bf1d_run_on_{513,600} open with the pool head unchanged, bf1d_run_orig_490 opens (control). The padder: scratch at 0x060F0080 (0x060E2800 was the battle's), padding at load step 4 before the colour numbering, the hybrid installed by function slot (earlier runs ran the disc's X014). bf1_fit (off identical) and bf1_fit_on PASS.
- 1 Dec 2026, bank-dir-in-bank (fix 2 of the load audit's row 1): in the all-in-one (BANK_ALL) a bank switch read the root directory (28 sectors), `_BANKn` (3) and the target's directory (33-35). `_BANK0/1/2` now carry their directory's GFS table (head dirtab_at, dirtab_n; tools/decomp/banks_build.py bank_reserve before the layout, bake_dirs after the space passes, BANKS_DIRTAB=0 turns it off); banks.c bank_load_fast reads the bank file through the root's entry (saved at the root, written over the bank file's id in the current table for the one read) and the table straight into GFS's (12-byte entries as fs_dir_record_pack makes them), then fs_dirtab_set; a file with dirtab_n 0 or a failed read takes the old path. Not yet measured: handover Work/runs/agents/2026-12-01_bankdir_handover.md.
- 1 Dec 2026, bank-dir-in-bank (fix 2 of the load audit's row 1): in the all-in-one (BANK_ALL) a bank switch read the root directory (28 sectors), `_BANKn` (3) and the target's directory (33-35). `_BANK0/1/2` now carry their directory's GFS table (head dirtab_at, dirtab_n; tools/decomp/banks_build.py bank_reserve before the layout, bake_dirs after the space passes); banks.c bank_load_block (BANK_ALL) reads the bank file through the root's entry (saved at the root, written over the bank file's id in the current table for the one read) and the table straight into GFS's (12-byte entries as fs_dir_record_pack makes them), then fs_dirtab_set (dirtab_go, shared with bank_directory); a file with dirtab_n 0 is no bank file (no old path in the all-in-one: the first version, a separate bank_load_fast with the fallback, made the layer 15,840 bytes, 240 over its room). Not yet measured: handover Work/runs/agents/2026-12-01_bankdir_handover.md.
- 1 Dec 2026, bank switch hang (ssw): the all-in-one's Synchronology hung black at its first switch (S2 exit 47 -> 48, into S1; sync_run on images with 6543ea0e/cf55609b: 0 of 55 switches, the CD error flag set, the load queue's second record never done). Cause: bank_load_block read the head of _BANKn and, one frame after, the baked table from the same open file; GFS's access state of the handle was still 1, so fs_read_start (0x0601A188) skipped fs_xfer_begin and the handle's FAD range stayed the head's 3 sectors (handle +0x50/+0x54 unchanged, no seek, no sector). From the root the first read ended a frame later and worked (new game, frame 5,938). Proof: the same state with the handle's +4 set to 0 at the frame before: the switch completes (bank 1 scene 38). Fix: slots_forget(0, 0) between the two reads (the file closed and opened again starts from state 0); emu/sync_run.py --save-at FRAME. Note: the nightly's sync_run verdict passes 0 of 55 switches ("first failure: none" and the frame budget): read the switch count.

## 1 Dec 2026, battle-skip: Battle Skip's effect investigated, stopped on room (branch battle-skip)
- Item `menu-battle-skip` (the options row, phase 1 on main): the effect is a skipped combat scene, the action applied from X013's command script and its lines shown in one window on the map (the user's B1 "b)", B2 "b)" with the short fade as an interim, B3). Written and compiled (`docs/prototypes/battle_skip_x007.c`, 2,472 bytes in eight functions), then not put into `x007.c`: no module has a free part that holds it (ENGINE_NOTES "Battle Skip: what the combat scene changes ..."). Off is main's engine: this commit touches docs, the catalog item's "x-open" and the prototype file only.
- Found: the scene changes the game only through ten script commands (3, 9, 23, 27, 28, 40-43, 51-60, 62-64, and the two sides' recompute at the end); the random stream is stepped once a frame by SGL itself, so a scene's draws are its length, not a count (X013's own rolls come before it, so the first action is equal with the skip on and off); X031 (the level-up and weapon-skill code) loads over map data at 0x0604C800, so those actions need a fade-out, the read and `x007_map_return`.
- Next: a host with room (an overlay file as `_BPREP.BIN` is, loaded over X013's place at the skip) or X007 shrunk; then the harness (`Work/tmp/bskip/run/probe_region.py` is the real-play start: the user's Scenario 3 save continued to a battle map, AI-led; an on / off comparison pokes flag byte 0x39 bit 5 in a state saved before an action). Handover Work/runs/agents/2026-12-01_battleskip_handover.md.
- 2 Dec 2026: Extended specials phase 8 (whole-game tests): emu/ext_specials_whole_test.py (prep / play / cart / bootcheck) and banks_s1test.py save --rapier; images on/off and the cartridge steps queued as sp8_* (results in the handover).
- 2 Dec 2026: Extended specials XS1 (branch xs1-attack-anims): the attack animation of a special past 255 from the specials block's animation rows (X014 `x014_attack_anim` -> X003 `x003_spec_anim`): Demon Call {any, 0x90} read from S1's own X014 table, Flame Prison keeps the default as S2 plays it; tools/decomp/ext_specials_anim_test.py, tools/data/special_anims_check.py.
- 1 Dec 2026, core-fixes (branch `core-fixes`, five planned Core items, one commit each; results Work/runs/agents/2026-12-01_corefix_handover.md): FIX_PD_YASHA_RULE (X013 `x013_snapshot`, the PD bank's class 185), FIX_GAROSH_GROWTH (X033 + X031 data byte 0x0C -> 0x79; the Hagane part is moot: every build runs S3's class rows), DIFFICULTY_ALWAYS (X018 `DIFF_SHOWN`; the sound test stays on the save flag), RESERVES_IN_SHOPS (S1's scene library `s1_my_bar_060604E8` mode 1 -> 0; S2, S3 and S1's X023 shops already list the reserve), PD_FRIENDSHIP_RATES (X013 rate table by DATA_AT from `friendship_gen.h`, made at build time from the two discs: `tools/builder/friend_rates.py`, `recipes.with_friend_rates`). `emu/fixbatch_test.py` cases yasha, difficulty_always, garosh, reserves, friendship.
- 2 Dec 2026, scene-reread (fix 3 of the load study): `SCENE_REREAD_SKIP`, 1ST's load queue does not read the leader's field sprite sheet (CBW..CHP, 0x002E8000, 40-45 sectors, the read before the screen lights) when its destination still holds it. Evidence first: `emu/reread_probe.py` (the tracing core's watch on the loader entries 0x06012238 / 0x0601249C / 0x060124BC / 0x060124DC, destination copied at the queue and compared at the end of each read) over the Definitive all-in-one's story runs: S1 42 scene windows, 18,568 sectors read into work RAM, 1,312 onto an unchanged destination (CBW00.CHP 16 of 42 reads, ITEM_CG.DAT 13 of 39); S3 CBW07.CHP 5 of 5, ITEM_CG 2 of 2; maps, town sets, text banks and scene modules never (`Work/tmp/reread/retable.md`). Two findings changed the design: the sheet's callback (`x008_sheet_register` 0x060559D0 -> X005 `x005_dir_register`) relocates the sheet's lists in place once (entry +16 above 0x1FFFFF ends it), so the memory holds the callback's result, not the file (a checksum before the callback never matched; the skip runs the callback again, which only re-enters the slots; the sums are taken after it); and ITEM_CG is read after the fade-in has begun, so skipping it saves no black screen (an early version with both: S1 dark windows 213.0 -> 220.8 V-blanks). Built: `rr_decide` / `rr_done` / `rr_ahead` / `rr_sum` / `rr_touch` in `decomp/s3/1st.c`, hooks in `s1st_load_cb` and `s1st_load_job` (a skipped read is a record marked `rec +28 = 3` that the job completes without GFS, callback included; the file slot's read-ahead is closed; a read-ahead of the same key is not started); 20 bytes of state and 24 of counters at 0x060FC480-0x060FC4B7 (no reader or writer there in 90,000 / 50,000 / 50,000 run calls: `docs/RAM_SLACK.md`); catalog Core > Quality of life "Faster scene changes", Definitive presets, off in Base; off byte-identical (`fitcheck S1 S2 ALL --off --ident`: 35 packed modules equal the nightly baseline; `fitcheck ALL --enable retail-debug-mode --sync` fits). Pitfalls: a cached pass after `CCR = 0x11` read stale lines in Beetle, so read-aheads were skipped for sheets that had changed and the read that followed lost the overlap with `x006_export0` (+17 frames in 26 of 41 S1 windows: the first four versions' dark windows were longer than the control's); reads through 0x20000000 + are right. Checksum cost (engine counters in FRT ticks): a pass over the 86 KB sheet 14.75 ms, the sample 1.47 ms, against a read of 0.3-0.45 s. Result against the control image (the same source, item off): dark V-blanks of the field scene windows S1 213.0 -> 208.9 (15 of 41 windows skip: -12.3 V-blanks, 0.21 s), S2 249.1 -> 244.0 (2 of 7 skip: -20), S3 264.8 -> 261.2 (5 of 5, -3.6); same scenes in the same order, no fault, 17 + 4 + 6 + 2 skipped reads verified against the disc / the last read's result, 0 wrong; with RAMCART_CACHE on (4 MB): 17 + 7 skips, 0 wrong. `emu/rr_wrap.py` (record + probe), `emu/rr_counters.py`, `emu/range_watch.py` (reads and writes of a range by instruction; the free-space register's reader check), `emu/rr_cost.py` (profile-core cycles by range; its first numbers were a wrong lead: the dark-time loss was the read-ahead's overlap, not the passes).
- 1 Dec 2026, Rename characters (branch rename-characters, Core > Framework, the user's 23 Nov decision: a window in the builder): no C. A setting of type `names` ({character id: name}; catalog.SETTING_TYPES, setting_values, plan check `msg.rename.plan_name`), a window `static/js/build/names.js` opened from the item's Options (limits first, live count and width, a name over a limit refused beside its field and not kept; `/api/rename` -> `renames.table`), `tools/text/rename_names.py` (font widths, limits, the check, the bank rewrite) and the build step: `recipes.with_renames` writes the plan's names to a file named by SF3_RENAMES, `banks_build.rename_root` (the all-in-one after `room_lines_root`, the S1 / S2 Standalones, the PD's port bank) and `decomp_image` (S3) put them into string 0x13A + c of X5DREAM. Unchanged names leave the bank untouched (identity by construction: `rename_names.apply` returns the same bytes, `rename_root` replaces nothing). `recipes.switchless_mods` lets an item with a `names` setting through (it has no switch). Proof: test_rename_names.py, the builder window (Work/runs/agents/2026-12-01_rename_shots), the image and its RAM checks in Work/runs/agents/2026-12-01_rename_handover.md.

- 2 Dec 2026, restored-friendships (branch `restored-friendships`, phase 1; Work/runs/agents/2026-12-02_rfriend_handover.md): RESTORED_FRIENDSHIPS (X013 support types 15-24: HP / MP regen, per-element and grouped resistance; data/restored_friendships/*.csv, tools/builder/restored_friends.py, recipes.with_restored_friends); EXP / Gold need no code. Guard, display and the data editor are phase 2.
- 2 Dec 2026, unified save readiness phase 2 (branch `unified-save-ready`; Work/runs/agents/2026-12-02_usave2_handover.md): no engine code changed. The phase-1 failures were test inputs and set-up, not the save code: the real-play drivers still pressed the 24 Nov menu (frame numbers, "Continue", the Campaign select) while the one Gabriel's room since 28 Nov has Begin / Load / Erase / Copy (`usave_real.boot_continue` follows the wake-up lines and uses LEFT to Load); `save_stages_play.sg_file` wrote SF3GLOBAL format 1 (read as no file since 24 Nov; now format 2, 48 bytes); the S2 Standalone's new-game base is a cutscene (church part reported as not reached); the sh2emu sets lacked X033, banks_map.h, the relinked X002 and the Storage/BANK_ALL builds (`emu/save_unified_all.py` builds and runs them; `cont` needs a Synchronology relink).
- 2 Dec 2026, unified save: replace an original save (branch `unified-save-replace`, US3 B; Work/runs/agents/2026-12-02_usave4_handover.md): with the Saturn's memory full the save menu's New file offers to write the unified save over an original save (X032 `x032_replace_find` / `x032_replace_ask`, hooks in `x032_fm_setup` and `x032_fm_dev_pick`, words from wording game.save.replace.* via tools/decomp/gen_save_text.py); proof queued (us4_ jobs), not merged.
- 3 Dec 2026, unified save: the replace offer becomes a list (branch `unified-save-replace-2`, US5 B / US6 B; Work/runs/agents/2026-12-03_us7_handover.md): the game's own file list of the original saves that free enough, the owner's three lines through wording game.save.replace.*, windows sized to the text (36 characters = 238 px, no widening needed); proof queued (us7_ jobs), not merged.
- 3 Dec 2026, unified save US7 B (branch `unified-save-replace-2`): `x032_replace_find` lists EVERY original (SFORCE3<1-3>, at most 8) when the memory's free blocks plus all of theirs reach SU_BLOCKS (326), else none; `x032_fm_dev_pick` loops: ask, delete the pick, re-test the room, list again (re-found) until there is room or the player cancels. S1 + S2 real originals (505 of 510 blocks) now get the offer. Switch-off X032 identical to e35dc6b0 (module compare); emu/usave_real.py --pair case.
- 2 Dec 2026, restored-friendships phase 2 (branch `restored-friendships-2`; Work/runs/agents/2026-12-02_rfriend2_handover.md): Guard (type 13) in X007 (decomp/include/rf_guard.h: a chance at the friend's pair value to swap cells with the attacked party character and become the action's target before the scene is set up, objects swapped behind the fade), the friendship tab's lines for types 15-24 (X017 x017_rf_words: "+value" and the name from types.csv, `rf_name` in restored_friends.h), the PD Standalone's own X013 as the types table's base (recipes.with_restored_friends). emu/restored_friends_test.py: cases guard, tab, pd.

## 2 Dec 2026, battle-skip phase 2: the overlay host and the skip (branch battle-skip)
- Battle Skip's code built: `_BSKIP.BIN` (decomp/s3/bskip.c, tools/decomp/bskip_build.py) read over X013's place by `x007_battle`'s new branch (`x007_skip`, inlined; 216 bytes of its dead tail); the builder places one file per directory like `_BPREP.BIN` (banks_build.py `bskip_file`, recipes.py `build_bskip`, id 1207). SK1-SK3 built as provisional one-line defines (battle_skip.h). Catalog item stays planned / default off. Checks queued (prefix bsk2_): fitcheck x3, image, boot, the same-state Off / On real-play compare, a synthetic level-up and a synthetic defeat. Handover Work/runs/agents/2026-12-02_battleskip2_handover.md.

## 2 Dec 2026, battle-skip phase 3: the first action's records and the X031 return (branch battle-skip)
- The differing records were X013's rolls at another frame (the skip omits the scene's lead-in), not the walker: with the seed frozen per frame in both runs, same / kill / level-up give equal records, game state and gold. Fixed: the level-up path's map return hung (the map file not reloaded: `x002_scene_files(2)` added to `bsk_x031`); the test's defeat poke (monsters' HP 1, a kill) and its record compare (the row's own flag byte excepted). ENGINE_NOTES "Battle Skip" corrected.

## 2 Dec 2026, review tools (branch review-tools): range_readers.py and narrow_lint.py
- `tools/decomp/range_readers.py LO-HI`: every reader/writer of an address range in all C (every spelling, defines, base + offset, macro bodies and uses) and in the original binaries' literal pools, each marked C / kept original; acceptance: finds the 13 scene functions of x006-window-ptrs on 82d0bea6 (and the 33 files of review A, all in C slots). `tools/decomp/narrow_lint.py` (4 s): the narrow forms of the widened ids against `narrow_lint_allow.json` (151 entries, 107 "fix pending: wide-ids-fixes"); both in nightly `fast` (`wide_tools_test.py`). Procedure and the record-mover checklist: docs/WIDE_IDS.md "Before moving or widening anything".

## 2 Dec 2026, X006 window pointers in the scenes (branch x006-window-ptrs)
- Scene functions that draw X006's block window themselves (S3 lib_scn02/06, lib_scnpipe, lib_xdisc; S1 lib_scnpipe_s1; S2 lib_scnpipe_s2, x1hnsn01, x1tank00: 13 functions) read the places/models through X006's pointers (0x06048960 / 0x060489B8, X006_WIN_PLACES / X006_WIN_MODELS in pc_sizes.h) and walk X006_N, as x006.c does; on the Saturn the macros are the old constants 0x0604AD00 / 0x0604AF80 and 64, so its objects are unchanged. Fixes the PC ship deck / battle ground blocks that were not drawn since wide ids phase 4.

## 3 Dec 2026, PD text picker (branch pd-text-picker)
- pd-text (translation | japanese) was already shown and checked in the plan (17 Nov); the plan now lists the Japanese text banks' sizes (catalog.text_bank_sizes: X5*.BIN of the PD track 1, 46,900-59,864 bytes) next to the 4 MB cartridge warning; tools/builder/test_pd_text.py. The build honouring the pick stays phase 6.

## 3 Dec 2026, the PC compile check in fitcheck and nightly (branch pc-compile-check)
- One private repo holds both platforms' game C (DECISIONS 3 Dec, S5 a); our condition is a PLATFORM_PC compile before merges. `tools/decomp/fitcheck.py` has a `pc_compile` result: SF3PC's `tools/pc_check.py --src <this checkout> --changed-since <merge-base with main> --jobs 2`, once a branch, in the plain run only (not `--enable`, not `--sync`), as a thread beside the Saturn builds; a failed unit is one line and fails fitcheck like narrow_lint; "skipped (no SF3PC)" when the script is missing. `tools/nightly.py` has a step `pc_compile` (2 slots, all units, after fixbatch and before ident, in the default run): 1 min warm, 13-18 min cold. SF3PC is only read.

## 3 Dec 2026, combat exit: the map's read-ahead from cmd 9's message wait (branch combat-exit-read-2)
- The dropped combat-exit-read hooked after cmd 9's level-up (4-5 frames before the tail). X031's read ends inside the gold / EXP messages (+11 or +28 frames after cmd 9 starts) and the tail's request comes at +24..+90; no other read between in 9 of 9 traced EXP exits. Under COMBAT_FAST_LOAD `x014_wait_ahead` (the messages' wait) runs `x014_map_try` (flush + `x002_prefetch_map`) once nothing loads; a likely level-up starts it in `x014_levelup`; `x014_scene`'s tail skips its flush and prefetch while the map's slot has sectors left. exr_cmp gate D per OFF pair, no sound gate. ENGINE_NOTES "Combat exit: the map's read-ahead from cmd 9's message wait"; handover Work/runs/agents/2026-12-03_ex2_handover.md.
## 2 Dec 2026, S1 targeting vs S3 targeting (branch s1-targeting)
- The original games' first target: the cursor starts on the first of X012's candidate list (scan order of the reach diamond, caster last) in all four; only heals differ (S2/S3/PD sort the wounded first, S1 does not). MENU_SMART_TARGET rebuilt as that choice (X012 x012_spell_mark; default On = S3), the weakest-first rule dropped. emu/s1_targeting_test.py PASS. ENGINE_NOTES "S1 targeting vs S3 targeting".
## 3 Dec 2026, the compact-film key (branch film-cache-key)
- `films.tools_stamp()` (the key of the compact copies in `<build cache>/films_compact`) hashed tools/video/cinepak.py alone; it now hashes cinepak.py and every project module it imports (tools/cachestamp.py closure), so moving the FILM classes to another file (bprep-film-3: cinepak_lite.py) changes the key. The bpf_fit_off failure (`Film` has no `pack`) was not a cache fault: that branch moved `Film` without `pack`; the copy is a plain file, never a pickle.
- 2 Dec 2026: Battle Skip phase 4 (branch battle-skip-4): BSKIP_ONE_WINDOW build choice, the action's lines in one scrolling three-line window with X003 exports 8 and 9 (the cutscene window's own scroll); overlay 2,649 bytes; checks queued (bsk5_).
- 3 Dec 2026: Battle Skip phase 5 (branch battle-skip-5): SK2 each line waits the scene's own Message Speed wait (X014 table {45,30,20,10}, a button sooner); SK3 no fade for a level-up / skill rise: X031 read into X013's place behind the overlay and exchanged word by word with the map's data at 0x0604C800 for an instant (interrupts masked), no map rebuild, the level-up lines in the same window(s); x007_map_return back to the original's signature. Checks queued (bs5_).
- 3 Dec 2026: Battle Skip phase 5b (branch battle-skip-5b): the X031 exchange now waits for the slave SH-2 (1ST's own queue-empty wait, GBR+68 = GBR+72, after the mask and before the swap) since X006's block points/attributes (0x0604B480-0x060530C0) lie in the exchanged range and the slave reads them for its object commands; SK3 stays without a fade; tools/decomp/range_readers.py: scope_starts for Python files.
- 2 Dec 2026, restored-friendships phase 3 (branch `restored-friendships-2`; Work/runs/agents/2026-12-02_rfriend3_handover.md): the Guard's two functions are HELPERs in `x007_player_turn`'s dead tail (0x060581D0, 0x06058380) instead of inline code (X007 was 30 bytes over in S2 with retail-debug-mode); emu/restored_friends_test.py writes its files in `with` blocks (PyPy did not flush: the guard case's wrapper was empty).
- 2 Dec 2026, restored-friendships phase 4 (branch `restored-friendships-2`; Work/runs/agents/2026-12-02_rfriend4_handover.md): X007 made room for RESTORED_FRIENDSHIPS with retail-debug-mode: with RESTORED_FRIENDSHIPS on, the loops over the characters 0-59 and the monsters 0x80-0xBB that the original wrote twice are one loop (`ALL_UNITS`, `X007_TIGHT`, 8 places, about 380 bytes), the guard's helper takes the whole attack test (ACTION[0], the target) so x007_battle only calls it; the guard case's wrapper file is written in a `with` block (the phase 3 fix had missed it: the real cause of `KeyError: 'test_pick'`).
- 2 Dec 2026, x007room (branch `restored-friendships-2`; Work/runs/agents/2026-12-02_x007room_handover.md): X007_TIGHT applies with Restored Friendships, Battle Skip or Smart Target on, plus -180 bytes of shared code (sheet tables as one run, unit object free/replace, action_subject searches, the face turn and map set-up as HELPERs in x007_player_turn's dead tail); fitchecks for all three features with retail-debug-mode queued (x7r_ jobs).
- 2 Dec 2026, restored-friendships phase 5 (branch `restored-friendships-2`; Work/runs/agents/2026-12-02_rfriend5_handover.md): review B's findings. (1) the Guard needs no +0x99 test: a character with HP above 0 and the front's group always has +0x99 = 1 (only deaths and scene clears of monsters / of +0x98 too write 0; docs/ENGINE_NOTES.md "Record +0x99"); (2) free-space evidence for the five HELPERs in x007_player_turn's dead tail: no word of any module, scene or X5 file of the four discs, no branch or literal of the S3 X007, names 0x06057F60-0x06058524 (X008, X1BTL99 and S1 / PD X007 are other layouts), `emu/rf5_tail_reads.py` on the original disc's battle states; (3) `emu/restored_friends_test.py glue` runs the compiled x007_rf_guard / x007_rf_guard_sprites (a built X007 with the switch on) in sh2emu on the real battle state (SYNTHETIC friendship points): 14 checks.
- 2 Dec 2026, restored-friendships phase 6 (branch `restored-friendships-2`; Work/runs/agents/2026-12-02_rfriend6_handover.md): the friendship tab for a Guard pair. A pair of Guard (type 13) and no restored type already shows the game's own text 0x18A + 13 = 0x197 "Chance to Divert Enemy Attack" (S2, S3, PD; S1's own table has it at 0x194), so review B's finding 4 is not a bug; a Guard beside a restored type was hidden, now `x017_rf_words` draws "+value Guard" for it too (test: 13 / 15, 17 / 13).
- 2 Dec 2026, restored-friendships phase 7 (branch `restored-friendships-2`; Work/runs/agents/2026-12-02_rfriend7_handover.md): the user's round 81 answers. Guard: the message "{0012} is guarding {0012}!" before the scene (RF4; a project line at the shared id 0x892, the unused weapon-type name, put in every bank by the item text step: `tools/text/shared_lines.py`, `data/text/shared_lines.csv`), no counter and no EXP for the friend (RF5; a mark in word 8 of the action buffer read by `x013_counter_roll`), no guard from a friend asleep, paralysed, charmed, berserk or with frozen feet (RF6), attacks of kind 0 only with their weapon specials (RF7, checked in the code: specials are rolled inside the attack); regeneration 1/2/4/6 (RF1). Tests: guard, counter (`x013_action` end to end) and glue cases of `emu/restored_friends_test.py`; X007 grew about 88 bytes of C with the Guard.
## 3 Dec 2026, PD Standalone Special Battle stage (branch pd-special-stage)
- x014_stage_of (BANK_PD_COMBAT) tested the PD's map id 0x16A and the PD's battle numbers 0x79-0x7B; the Standalone's rows carry the port's map file (0x227) and the moved numbers 0x26-0x28, so every Special Battle took the fallback stage record. Fixed by BANK_PD_STAGE_MAP (banks_build flag from the plan's ids) and pd_base.PD_BATTLE_MOVES; X014 object compare: S3 off and PD flag-absent identical to main, PD with the flag differs in one 2-byte constant. PD_STANDALONE.md 9.7; emu/pd_stage_test.py, test_pd_stage.py; PD_BASE_DIR gives a branch its own PD base.
- 2 Dec 2026, battle preparation film backgrounds (branch `bprep-film`, Work/runs/agents/2026-12-02_bpfilm_handover.md): without the Scenario 1 disc `_BPREP.BIN` holds stills of the scenario's own intro film (S1 16 frames, S2 19, S3 5; ids only in `bprep_build.FILM_FRAMES`) cut at build time from the player's F3.CPK / F32OP.CPK / F33OP.CPK (the PD's F31OP / F32OP / F33OP when the scenario's disc is not linked) by `tools/decomp/bprep_film.py` (standard library only, `python -I`, `tools/video/cinepak_lite.py`, decoded from the nearest key frame; about 9 s for the three scenarios; byte-equal to the earlier numpy cut), each whole 320 x 224 frame under the Lookover round frame (the user's look), 77,312 bytes a picture, 77,824 on the disc. Table version 3 (`film_n`); the overlay reads the one frame the battle's number selects (battle id modulo the count: provisional BP20 A / BP21 A, `BPREP_FILM_WHEN` / `BPREP_FILM_PICK` in battle_prep.h). The cut pictures equal the 40 reference PNGs byte for byte. The Saturn build is unchanged with BATTLE_PREP off.
- 2 Dec 2026, battle preparation film backgrounds, BP20 B (branch `bprep-film-3`, Work/runs/agents/2026-12-02_bpfilm3_handover.md): `tools/decomp/bprep_film.py` now makes the user's pipeline (frame squeezed to the 224 x 224 view, scope mask in the view, Lookover widening); same sizes/table/overlay. 40 pictures in Work/reference/battle_prep_fmv/pipelineB, flip page flip3.html there.
- 3 Dec 2026: Extended specials XS1 round 2 (branch xs1-attack-anims-2, main merged): X003's room with retail-debug-mode + EXTENDED_SPECIALS (x003_spec_anim a leaf, the default passed from x014_attack_anim), the whole test fixed (monster records base, S2 base after its first battle, Demon Call 0x26 in a Standalone / 0x101 unified); handover Work/runs/agents/2026-12-03_xs2_handover.md

## 2 Dec 2026, Premium Disc specials (branch pd-specials)
- PD_SPECIALS (Core > Unification, Definitive preset, the user's CM1 answer "it's considered a correction"): Cursed Siren (0xFE) and Dazzle Curse (0xFF) take the PD's X013 data: table rows 254/255 trigger 0 -> 1 (0x06087110), 0xFE on the antimagic list (0x060871B1), 0xFF on the slow list (0x06087168). 10 data bytes in `decomp/s3/x013.c`, no code, no disc read; only the PD's Iom of Special Battle 8 carry them. Off: byte-identical.
## 3 Dec 2026, Enemy Criticals (branch enemy-criticals)
- ENEMY_CRITICALS (options.h): monster records with four blank specials get Critical Hit in +0x28; data only. S3 by x019.c + x019_crit.h (97 DATA_AT lines, tools/decomp/enemy_criticals_gen.py), S1/S2/PD by banks_build.py over their records (101/119/89), bank rows by monsters.bank_rows(criticals=). Map objects (+0x36 = 1) stay blank. Off: X019 build identical to main's. Test: tools/decomp/enemy_criticals_test.py.
## 3 Dec 2026, Haggle chance (branch haggle-chance)
- HAGGLE_SIXTEENTHS (options.h, valued 2-16, 0 off): X023 x023_offer 0x0607A004 offers the rare item when s1st_random(16) < N (original < 2). Setting 12.5/25/50/75/100 -> off/4/8/12/16. Compile: off X023 identical to main's build; N=12 changes one byte (X023 +0x201D, cmp/eq #1 -> #11). Refusal-into-deals not built (DECISIONS round 37).
## 4 Dec 2026, Room for the debug menu (branch debug-room, dbr)
- DEBUG_ROOM (options.h, set by the Tweak Retail debug mode beside DEBUG_PAD1; off = the original's code token for token): X003's debug menu (x003_debug_menu 0x0603ACC8) keeps its dispatch; its window, names and cursor loop (632 bytes of X003) are `x018_dbg_pick` in X018, inlined in export 3 (x018_promote(pick, *row): X003 passes (1, &row) after s1st_load_wait (x008_field only queues X018's load) and takes the picked row back, -1 = cancel; the Prm tool itself is called with (0, 0)). X007: x007_debug_kills is the one ALL_UNITS loop with DEBUG_ROOM, and X007_TIGHT is on with WIDE_MONSTER_IDS + DEBUG_ROOM (18 bytes over in the all-in-one before). Fit with the mode: WIDE_MONSTER_IDS S1 S2 ALL, EXTENDED_SPECIALS (xs2's branch + these commits) S1 S2 ALL. Test: emu/x018_room_test.py's steps on the Definitive with the mode (the list detection patched), every tool opens from the menu and returns.
## 3 Dec 2026, Single Weapon phase 1 (branch single-weapon)
- OPT_SINGLE_WEAPON=<seed> in x002_can_equip (X002 0x0602BC84): weapons (item type 10-99) of a character (0-59) are allowed only for the type the seed draws from the record's four own weapon types (+0x5A-0x5D; +0x5E-0x61 are accessory types). Off: X002 identical to main's pack build; on: 144 bytes more (948 of 1,092 free). tools/builder/single_weapon.py draws the same type (and works out the start kit); seed settings now map to valued switches (catalog setting_switches {"switch", "seed": true}). emu/single_weapon_test.py: 15,517 can-equip answers match the Python draw.

## 3 Dec 2026, Single Weapon phase 2 (branch single-weapon)
- The seed is drawn per build: the builder store draws a random number the first time the item is on (catalog setting flag "draw": true on the seed setting; store.js drawSeeds), kept with the choice, shown in the item's options, New seed re-draws. A caller with no value (the CLI) still gets the default 1.
- The blacksmith is X027 (not X008): x027_choose 0x0607BC98 tests the member's own types and the worn weapons' kinds; under OPT_SINGLE_WEAPON the member's weapon types shrink to the drawn one (same hash in a static x027_single_type), so a row of another type is never picked and "CAN NOT 2" no longer comes from a locked-out type. 240 bytes more, 1,268 -> 1,028 free; off identical to main. emu/single_weapon_forge_test.py.
- The start kit is written at build time: hybrid.py start_kit() after the module build (X033 0x54E6 and its X031 copy 0x54AA, S3 layout: S3, and the PD-made base), banks_build per-bank X033 for S1 and S2 (native ids, then item_word). All four item words of a start row are checked. Item tables: single_weapon.NATIVE_ITEMS (the registry's addresses: S1 X002 base is 0x06028800, S2 table 0x0602CE9C, PD 0x0602D5FC); proved against all four discs' own start weapons (tools/builder/test_single_weapon.py).
- (3 Dec 2026, branch single-weapon-3) Single Weapon SW2 B: the start weapon's skill entry follows the new weapon's type (swap of points, single_weapon.skill_follow, write_kit); sw4's own-class-row lookup reverted (builds run S3's class rows; a built S2 bank's Julian is row id 7). test_single_weapon.py proves both.
- (3 Dec 2026, branch single-weapon-3, r85 SW3) Single Weapon: the new weapon's skill entry gets the highest points among the character's weapon-type entries (no swap; skill_follow, test_single_weapon.py, builder text).
## 3 Dec 2026, Growth Randomizer party part (branch growth-randomizer)
- `tools/builder/growth_randomizer.py` (seeded builder-time pass, no C): budget or shuffle over the class rows' curves, promotion bonuses re-dealt, caps 7 per level / 15 per promotion stat; hooked in `hybrid.py` `growth_pass` (X033/X031/X046); catalog switches GROWTH_RANDOMIZER/METHOD/LEVEL_CAP/PROMO_CAP; `test_growth_randomizer.py`. Open questions in Work/runs/agents/2026-12-03_grz_handover.md.
- 3 Dec 2026, gr3 (round 84): GR1 B budget pools hp/attack/defence/agility per character, MP out of the pool (and its promotion bonus kept); GR2 each tier's last bracket keeps its growth (budget and shuffle); GR3 setting `shuffle_scope` (GROWTH_SCOPE 1 per growth bracket, 2 whole curves per tier). `test_growth_randomizer.py` updated; no C, no image.
- (3 Dec 2026, branch growth-randomizer, r85 GR4/GR6) Growth Randomizer: GR4 A needs no change (level cap 3-10 default 7 and promotion cap choices 10-30 default 15 were already the catalog's lists); GR6 B: per promotion tier the MP promotion bonuses of the rows that have MP are one total, dealt again at random over those rows (growth_randomizer.randomize, MP_PROMO_DEAL; test_growth_randomizer.py).
## 3 Dec 2026, Unbroken Music: Continues in towns (branch unbroken-music-towns)
- (um2, 3 Dec, round 84 TM1-TM4) places by the song the scene starts (0x1D Smithy, 0x1E Pub, 0x1C HQ, 0x13 Church; all four discs and the banks), a game loaded in a church plays the town song when Church is on (x002_town_song); emu/towns_music_test.py 4 discs, 0 differences. - Four valued switches OPT_UNBROKEN_MUSIC_HQ / _BLACKSMITH / _PUB / _CHURCH (0 not built, 1 off by default, 2 on): X002 x002_main skips the arrival's music request when x002_town_keep (HELPER 0x0602AF60, 188 bytes) says so; four rows on options page 3 (X018, +0x118's high nibble XOR the build default). Off: X002, X018 identical (cmp). Free: X002 1092 -> 884, X018 1580 -> 1036 with the page. emu/towns_music_test.py: the helper against a model for 169 scenes x 3 songs x 16 nibbles, three builds, 0 differences. Real-play scene change and the Blacksmith / Pub lists: handover 2026-12-03_umt_handover.md.
- (um3, 3 Dec, round 84 TM1 / TM3 follow-up) script starts of the place songs (0x1C/0x1D/0x1E/0x13: S1 X1MY_RM, X1RINOIN, X1RINO, X1YAKA3, X1EKI, X1BTL115/26/117, S2 X1B_ROYA, X1EV210, S3 X1FNKA01/6) follow the settings: 1ST s1st_sound gates the request (s1st_town_keep, no battle running); a church load skips exit scenes that start a place song (Foothill -> X1MAYA2). emu/towns_music_script_test.py, emu/towns_music_test.py.
- (3 Dec 2026, branch unbroken-music-towns-2, r85 TM5) Unbroken Music, towns: S3's event scenes X1FNKA01, X1FNKA6 (one village map, scripted HQ / Church songs) and X1KANSHO (the viewer) are no town buildings and keep their own song (CFG_TOWN_EXEMPT by the scene row's file id, x002_town_song and s1st_town_keep); towns_music tests model it.
- (x2s, 4 Dec 2026, branch merge-sw) X002 room with the Synchronology (fitcheck ALL --sync: X002 over by 24 bytes; BANK_SYNC and SPLIT_BATTLE add 48-80 bytes to X002): Unbroken Music's x002_town_song (324 bytes, the places' rule) moved to X039 as x039_town_song (HELPER at 0x060C4E94, pin in tools/decomp/x039_map.json, body in decomp/include/town_song.h; X002's x002_main calls it by address CFG_AT_TOWN_SONG, the PC build inline). emu/towns_music_test.py compiles the header's body as a probe.
## 3 Dec 2026, Cleave and Pierce phase 1 (branch cleave-pierce)
- ATTACK_AREA (with NEW_ATTACK_TARGETING): weapon areas Cleave 3x1 / Pierce 1x2 / 1x3 as an item modifier kind 23, scene mode A (one scene with the aimed unit, the others as area-spell lines): X012 (reach on straight lines, the AI's attack cell, the area list through export 18 with spell -1), X007 (the cursor lights the area), X013 (the units hit after the aimed unit's scene, EXP summed within 49, only the aimed unit counters). Mode B (a scene per unit) is phase 2. Catalog: Friendly Fire, XP Cap Removed, AI Enhancements (planned). Test emu/cleave_pierce_test.py (synthetic).

## 3 Dec 2026, Cleave and Pierce phase 2 (branch cleave-pierce-2)
- ATTACK_AREA=2 (mode B, one combat scene per unit hit): X007 repeats its scene part for each unit of the area, X013 works each as a whole attack (own critical and special; only the aimed unit counters; EXP 49 / points 5 over the scenes); the counter kill credit goes to the aimed unit (A and B); items table column `area` (CP1). Tests: emu/cleave_pierce_test.py modeb killcredit (synthetic). Sizes and jobs: Work/runs/agents/2026-12-03_cleave2_handover.md.

## 3 Dec 2026, Cleave and Pierce phase 3 (branch cleave-pierce-3)
- ATTACK_AREA=2 (mode B): the battle file's after-action hook 7 runs once, after the last scene of the chain (x007_battle `more`, X007_AREA_PEEK); the map file read-back (x002_scene_files(2), ~1.4 s) happens only after the last scene. X007 +36 bytes in the B layout; areas off and mode A byte-identical to phase 2.

## 3 Dec 2026, Cleave and Pierce phase 4 (branch cleave-pierce-4)
- ATTACK_AREA=1 (mode A, now the default of the setting) is the owner's CP7 flow: the combat scene shows the aimed unit alone; each other unit hit is worked out in X013 (plain hit, no critical, can miss, no counter) into a side script at the action's +0x20, its damage taken off after the results (x013_area_apply) and a notice "{unit} took {damage} {Cleave / Pierce} damage from {attacker}!" shown on the battle map (X012 x012_area_notes by export 18 with spell -2; X003 x003_open takes a message as an address; words game.area.* through wording.xlsx and gen_area_text.py); a miss gets the unit's own blocks / dodges line (CP4 B); the aimed unit's counter stops the effect (CP7); the height gap is the aimed unit's (CP6 A, as built). Mode B and areas off unchanged. Tests: emu/cleave_pierce_test.py action counter notes12 apply raw (SYNTHETIC). docs/ENGINE_NOTES.md "scene mode A as the owner's CP7 flow".
- 4 Dec 2026 (cl7, branch cleave-pierce-4): Cleave / Pierce CP9 / CP10: the other units' hits earn no EXP or weapon skill points (X013 x013_area_hits), the map shows their notices and a gold line only, each window closing after the Message Speed wait or a button (X012 x012_area_lines, x012_area_gold), the map level-up path removed, hook 7's early end still credits the gold (X007_AREA_GOLD). Off and mode B byte-identical. emu/cleave_pierce_test.py RESULT PASS. docs/ENGINE_NOTES.md "CP9 / CP10".
## 3 Dec 2026, control Tweaks per character (branch control-tweaks)
- Round 84 DK1: one Tweak per character. Domaric, his Guards, Rogan and Melinda existed (26 Nov); added Control Donhort (`CONTROL_DONHORT`, S2 battles 14-20, character 32) and Control Kahn (`CONTROL_KAHN`, S1 battle 11, character 10) in X007 `x007_guest_control` (u < 0x80, side 0, BANK_BATTLE_S2 / BANK_BATTLE_S1 + game state +0x18 == 11); catalog items control-donhort / control-kahn (were planned tp-*). A mod naming a guest in `guest_characters` now conflicts with its Tweak (catalog.py `guest_blocks`; no `GUEST_CHAR_*` set by any build). emu/char_control_play.py, tools/builder/test_guest_characters.py; ENGINE_NOTES "Sides and control".
- 3 Dec 2026 (pc2): aaa5713a had removed round 37's mod exception; DK1 only ADDS the conflict. Restored: catalog.py `guest_switches` / `guest_clashes` (GUEST_CHARACTERS = guest: (Tweak, switch), + donhort, kahn; the switch is set whenever a mod naming the guest is on), kept `guest_blocks`; options.h OPT_GUEST_CHAR_DONHORT / _KAHN, X007 x007_guest_control tests them; wording key msg.plan.guest_character_clash back, the five Tweak descriptions say the mod's character is a full member.
- (3 Dec 2026, branch control-tweaks, r85 CT1) Control Tweaks: a monster a controlled guest defeats drops its item to the guest (x013_ko takes the killer as a character via x007_guest_control, shared in decomp/include/guest_control.h; X007's x007_items_receive gives it, a full bag takes the force member's route); the six Tweak descriptions say so. Switch-off X007 / X013 byte-identical.
- **4 Dec 2026 (us13, US1 A): S3 importing an S1 save.** `x002_carry_over`'s F310 branch (OPT_SAVE_UNIFIED, S3's word, not the PD's import) sets the two flags S1 and S2 both write, 0x406 and 0x46F, to S3's assumed Scenario 2 value (set) after the file's flags are copied; every other S1 outcome flag and characters 0-19 come from the file as before. `emu/us13_import_play.py` (real play on the unified all-in-one with the user's S1 COMPLETE save; `--file synth` clears the two flags in a labelled synthetic copy). `docs/SAVE_FORMAT.md` 11.2.
- 4 Dec 2026 (wx, branch changing-weather): Changing Weather, first build (switch CHANGING_WEATHER, in no preset): the weather rolls when a battle ends into a no-battle scene (X002 x002_weather), lives in event flag byte 0x3E, tints the combat lighting per weather and starts the snowfall in snow (X014 x014_weather), moves fire / ice / spark resistances (X013 x013_wx_resist) and turns Snow Freeze's check on in snow; no settlement roll, no town look yet; emu/changing_weather_test.py.
- (elv, 4 Dec 2026, branch enemy-levelling) Enemy Levelling, basic (the owner's 4 Dec sample video): switch ENEMY_LEVELLING (no preset), X013 `x013_enemy_level` at the action start, +1 level and +10 % (at least 1) base attack / defence / agility, boss 15 %, the game's level-up line 0x91F; `emu/enemy_levelling_test.py`; ENGINE_NOTES "Enemy Levelling, basic".
## 4 Dec 2026, Blacksmith mod phase 1 (branch blacksmith-mod)
- (4 Dec 2026, bsm) The Blacksmith mod's menu, Craft, Reforge and Request (switch BLACKSMITH, catalog `blacksmith`): X027 `x027_blacksmith` opens X021's icon menu with the shop's four icons (the images are already in X027 at 0x0607800C: the same 1,960 bytes as X023's 0x06078024); Craft is the old flow, Reforge takes a crafted weapon as the material (`x027_bs_crafted`, the reverse lookup of MATERIALS; price = the row's crafting price + 1/4 of the material's purchase price), Request lists every craftable item the member can equip (`x027_bs_request` / `x027_bs_pick`, price + 1/2 of the material's) and hands it over at once; Temper's icon is left out. The new code sits in the dead picker's slots (stubs under the switch), the labels are shared lines 0x81D-0x820. Real play (emu/blacksmith_play.py, the owner's Sc3 Ch4 save, X1BEERIN's smith): every choice to its end, prices and the Request list against models; emu/blacksmith_test.py (sh2emu).
- (cart1, 6 Dec 2026, branch cart-map) The cartridge map `decomp/include/cart_map.h` (GFS_DIR, SPECIALS, SPELL_ROWS, SKILL_STATE, SKILL_TABLE, BATTLE, CODE, RC, free tail; the older users' constants asserted against it) and the code block (`OPT_CART_CODE`: `_CART.BIN` file 1208 by `tools/decomp/cart_build.py`, loaded by `x002_main` to 0x22424000, called through its jump table by `CART_CALL`, the PC's the plain function; test item `cart-code-test`, `OPT_CART_CODE_TEST` in `x013_turn_end`); `emu/cart_watch.py` (cart-watch core: who reads, writes and runs each cartridge range), `emu/cart_play.py`, `emu/cart_code_test.py`, `emu/cart_code_sh2test.py`. ENGINE_NOTES "The cartridge map".
- (fu4, 8 Dec 2026, branch bprep-step5) Battle preparation step 5, BP6-BP11: switch BATTLE_PREP_PARTS (final / skip / none), BPREP_FINAL and BPREP_DUNGEON ranges in battle_prep.h, x002_bprep_wanted, one screen per placement table with a bench front (bprep.c FR), pick records in X012, the PD grid; driver emu/bprep_step5_play.py; proofs queued (fu4_p_*), see the handover.

- 8 Dec 2026 (fu5, branch blacksmith-5): Blacksmith Gamble (`x027_bs_gamble`, X027 0x0607B14C in the dead promo panel's slot; shared lines 0x822-0x823; the six S3 smith scenes' handlers test the leader's facing against the smith's placed angle, `BS_BACK_OF`; flag 0x2D8 once a visit; the pool by chapter: flag 0x4C2, corrected 9 Dec to 0x3E6). S1 / S2 smith scenes not built (their forge is kept-original scene code with its own text layout: see Work/runs/agents/2026-12-08_fu5_handover.md). `emu/blacksmith_play3.py`. ENGINE_NOTES "Blacksmith Gamble, round 97".
- 9 Dec 2026 (bsg2, blacksmith-5): Gamble draw = every craftable item of the block equally likely (round 99 BS21 B; no material step); the chapter flags were wrong: X007 sets 0x380 + the battle id and S3's id is the number - 220 (0x51 = battle 301), so battle 322 is flag 0x3E6 (not 0x4C2 = 0x380 + 322), `BS_WON()` in blacksmith.h; Request lists Orichalcum rows only from S3 chapter 5 on (BS3; flag 0x3E1, battle 317 won). `emu/blacksmith_share_test.py` counts the draws.
- (fu3, 9 Dec 2026) Bestiary Trackers (branch bestiary-trackers 34cd3b03 + docs): four counters per monster type in the cartridge, noted in X013's x013_snap_hp_add, saved as unified-save block 5, drawn on the Bestiary's right half; the all-in-one's save is over X032's buffer (26,266 > 25,368), so the builder refuses it there. docs/BESTIARY.md. The Debug Hotkeys page (branch debug-hotkeys): docs/DEBUG_FUNCTIONS.md section 8.
- (fx4, 8 Dec 2026, branch fx-shared-hook) A shared colour hook for the effects: `OPT_FX_SHARED_HOOK`, `fxh_cram` in the cartridge code block (decomp/s3/effect/fx_hook.h, 640 C bytes) called from 1ST's `s1st_cram_queue` while an effect with a look runs (X014 sets the state word), against fx1's per-block hooks (about 520 bytes each); `emu/fx_hook_sh2test.py`, `emu/fx_hook_compare.py`; developer item fx-shared-hook. ENGINE_NOTES "The shared colour hook"; the per-block reach table in Work/runs/agents/2026-12-08_fx4_blocks_reach.md.
- (fu1, 8 Dec 2026, branch followups-1; Work/runs/agents/2026-12-08_fu1_handover.md) Follow-ups from the audit: the usave-monsters proof report run over its 28 jobs (222 of 244 real battle saves rebuilt exactly, 22 with listed gaps; 122 of 172 played rows clean, the rest without a set-up); catalog `menu-smart-target` available (merged s1-targeting), other "planned" items checked and left with the reason in their x-built; OPEN_ISSUES O89 fixed, O150 (`build.py --disable` of a locked item is an error), O173 (`fitcheck.scene_line` counts a made relink as built), O118 (`emu/alltest_build.py --layout`); DECISIONS round 97: LMA8 "A)".
- (xs5, 8 Dec 2026, branch xs1-attack-anims-2) Demon Call 0x101 from the Dark Rapier on the all-in-one: the cause of the xs4_play2 failure is data, not the k > 255 code. `banks_build.item_rows` copied each appended item's 24-byte row raw from its source disc's X002, so the bank's Dark Rapier (unified 0x12D, S1 0x07D) kept modifier 4 = {18, 0x26}: S1's Demon Call number, which in the unified table every bank's engine reads is Das Ende. `specials_block.item_modifier` (kind 22, row of the block's weapon table) was never called. Fix: `banks_build.wide_weapon_special` maps a kind-18 value through `specials_block.disc_special_map` (specials.csv's disc column; only S1 0x26, S2 0xC4/0xC5 differ) and, past 255 with EXTENDED_SPECIALS on, writes {22, 0}; off keeps the disc's row. Measured first: a main Definitive image (D:/SF3Sync/img/spv1) holds the row `... 13 05 12 26 00 00` once.
- (xs8, 8 Dec 2026, branch xs1-attack-anims-2) X003 fit with EXTENDED_SPECIALS in ALL/S1/S2: the pinned helper `x003_spec_anim` (0x06038830, xs2) left the layout 40 bytes short (15,368 to place, 15,328 free; main without it: 176 free); `spec_anim` is now inline in `x014_attack_anim` (X014 has 3,688 spare), X003 has no helper again. Same bytes of behaviour: the block's rows, the default r.
- 2 Dec 2026, branch usave-monsters (usmon, phase 1 of rebuilt monster records in the unified save): `emu/usmon_proof.py` runs a battle's own set-up in Beetle (the state of `emu/scene_states.py`, the user's save's flags written in, the table read at `x012_battle_deploy`'s return) and compares it with the user's 247 battle saves and the AI-played rows of S1, S2, S3, PD; `emu/usmon_report.py` tabulates. 11 real saves by hand: every byte the battle does not write equals the set-up's (stale slots aside); the 41 coder fields + item words, +0x00-+0x08, +0x54-+0x59 cover the rest. Design in SAVE_FORMAT.md 11.9 (block 3,300 bytes, save 11,620 bytes / 202 blocks; the wait place is the open point). The sweep is queued (um_sv_*, um_rw_*). Handover Work/runs/agents/2026-12-02_usmon_handover.md.
- (drp1, 9 Dec 2026, branch dark-rapier-special, XS10) The Dark Rapier's special in every build. Survey of kind-18 weapon specials on all four discs' X002 rows against `specials.csv`: the only weapon whose disc number is another special in the unified table is S1's Dark Rapier (S1 0x26 Demon Call, unified 0x101; unified 0x26 is Das Ende). The renumbered S2 0xC4/0xC5 are on no item; Force Edge / Destruction (S1/S2 weapons 0x2E, 0x8C) differ in power only, decided "S3's values" (UNIFICATION.md 13 Nov). The on-case was fixed by xs5 (`wide_weapon_special`: {22, row of 0x101}); with the Extension off the row kept {18, 0x26} silently. `banks_build.wide_weapon_special` now stops an S1 build with the switch off (Demon Call has no id below 256; campaign-s1 needs the Extension, so every builder build of S1 has it on) and notes it in other scenarios' builds, where the row is unreachable.
- (flow2, 13 Dec 2026, branch r4-flow2) The Synchronology's first half from the owner's revised table (`Work/runs/sync_flow_2026-12-13_rev3.tsv`, answers SY1-SY9): `tools/sync/switch_table.py` reads its Time column (columns by the header) and "SYNC BATTLE" rows up to "Grantack: Well, there is little time"; 53 switches (55 before). The B3 split dropped (SY1 A); new switches S1 53 -> 52 (SY5), S1 58 -> 255 with X1BALSA's fade after Obright joins (SY4, `SYNC_CUT_S1_OBRIGHT`, hold 58.2; +84 bytes with BANK_SYNC, X1BALSA's relink had 484 free) and S2 8 -> 62 (S2 B2's after-battle scene); the Railhead and mountain-pass switches gone (SY2, SY8 A). The stores' merge takes its done bit from the table's size (the fixed 56 was the retry's arming bit). SYNC_FALL_FIRST..LAST now 23..29 (two done bytes): X1BTL115's and X1BTL210's defeat hooks +12 bytes, X1EV210 +12, all relinked with room. SYNC_BATTLES.md "The switch table"; handover Work/runs/agents/2026-12-13_flow2.md.
- (the lead, 13 Dec 2026, b134765a) The Earth resistance icon's stand-in (the owner: "the brown Mithril is good as an Earth standin for now", candidate C1): `tools/text/earth_icon.py` `mithril_icon` reads S3 X011.BIN's item icon table (0x3AAC + 4 x 101) for the Mithril's ITEM_CG.DAT offset, unpacks its 24 x 24 word-LZSS picture, drops the shadow colour 208, maps its greys by their brightest channel to X003's stone browns (240+ -> 7, 190+ -> 137, 150+ -> 138, 68+ -> 139, else 140) and centres a 15 x 16 box in the 16 x 16 glyph with the outline colour 75; `make()` uses it unless a tile is given (the 24 Nov E1 route, O61). The item-text block needs no added CRAM colours now. Checked against the picture on both S3 discs (256 of 256 bytes equal).
- (ag2a, 16 Dec 2026, branch r7-dbgkeys-diff, the owner's AG2 A) debug-hotkeys (fu3/dhk2, 9 Dec) merged onto main 44d68b07 for R7. Its settings had been built in event-flag bytes 0x3B-0x3F; main has since given 0x3D / 0x3F to HQ selling's waiting total (hq_sell.h) and 0x3E to Changing Weather (weather.h), an overlap git could not show (different files). The page now uses 0x3B (the master row, Animation Cut, Cutscene Skip), 0x3C (rows 1-4), 0x2F (rows 5-8) and 0x2E's high nibble (the forgiving window's count, stopping at 8; only count >= 8 is read), all in the engine range the scenario layer never swaps, so shared by every bank like the other option rows. The proof (every constant flag call in all C, every index and address of the flag array, tools, scene lists, the Synchronology's shared list, fl_census's 6,319 states and 595 saves, the 38 unmerged branches, SF3PC) is in Work/runs/agents/2026-12-16_ag2a_handover.md. difficulty-config (its five bytes the same 0x3B-0x3F) was not merged: with the hotkeys in place the shared range has about 24 scattered bits left for its 37, and a story-flag home is per bank in the Synchronology or needs a layer change (the lead's decision).
- (ag2a, 16 Dec 2026, the same branch, the proofs) Beetle on R7 needed three driver fixes, none in the game: (1) x018_cfg is no longer at 0x06089D50 once layout_fit relinks X018 (0x0608AEC0 in the plan's image): debug_hotkeys_play.find_cfg finds it through the literal word that points at the four page counts; (2) in the Definitive, Difficulty Always Available (DIFFICULTY_ALWAYS) shows page 2's Difficulty row for every save, so the master row is the row before the last; DOWN past Difficulty opens the sound test; (3) the "row Off" / "master Off" battle trials had started from states saved after the options closed, where the driver's confirm taps open a unit's status page and no hotkey acts, so "nothing fell" proved nothing: every trial now starts from the same move phase, the Off bytes poked (SYNTHETIC, the values the menu wrote). Findings: page 2 has 12 rows with Debug menu + Sky Tint + Tint Strength and the 12th (Difficulty) runs past the window's bottom edge (11 fit; the lead's question). dhk2's cartridge developer set (RAMCART_CACHE, CART_CODE, CART_CODE_TEST, SPECIALS_CART=1, EXTENDED_SPELLS, SKILL_TREE) fails ALL on main 3b2910d0 too: 1ST by RAMCART_CACHE (+2,088 bytes; 1,950 spare), X003 by EXTENDED_SPELLS (+72) with CART_CODE (+36), X039 by SKILL_TREE (+544), X002 by 20 bytes; with Debug menu (+108 bytes of X008) X008 is 4 over too, from EXTENDED_SPELLS (+96): when Extended spells becomes available, the hotkeys' X008 tests go to the cartridge code block (RAM tiers).
- (sm1, 16 Dec 2026, branch options-and-trackers, the owner's BT1: "Make trackers PC exclusive for now, so where ever works.") Bestiary Trackers offered on the PC's cards only: the catalog item is `available` with a new mod field `pc_only` (catalog.py FIELDS, check_manifest; the load check asks for its reason `item.<id>.pc_only_why`). `catalog.plan` lists a pc_only mod as unavailable, with that reason, only when the env's `platform` is `'saturn'`; `server.make_plan` says `'saturn'` (the page's Saturn cards, build.py, fitcheck) except inside a PC hook (`server.pc_call` around pcapp's plan, names and /api/pc/ routes: pcapp's make_plan before an install), where it says `'pc'`; pcapp's own `catalog.plan` calls name no platform, so the item is offered there with no SF3PC change. On a PC plan the Trackers' 4,750-byte block is not held to X032's save buffer (no `msg.plan.trackers_buffer`, and the storage warning counts the save without it). Proof: tools/builder/test_pc_only.py; SF3PC's real pcapp, read only, no install (WorkingFiles\decomp\sm1\pc_plan_check.py): the page's PC plan and pcapp's own plan of a Definitive with HQ Bestiary + Bestiary Trackers take the Trackers (BESTIARY_TRACKERS, CART_CODE) with the same reasons as without them, no issue about them and no code-space estimate (the Saturn's verdicts kept aside under `saturn`); the Saturn's plan lists them as unavailable. What the PC runtime needs (CART_BT 0x227F0800 mapped, where the save goes) is PC Native's.
- (sm1, 16 Dec 2026, BT1 follow-up, PC Native's option B, the lead's choice) The PC's game save leaves the Bestiary Trackers' block out: save_unified.h's SU_BT_* are 0 and su_bt_body is not compiled under PLATFORM_PC, and X039's HELPER su_bt (0x060C5B30) is not compiled there either (`&& !defined(PLATFORM_PC)`, as x039.c's battle-preparation helper), so the PC's save stays the size without the Trackers (21,528 bytes in the all-in-one; a Saturn image's file still) and the counters, which stay in CART_BT, go in the .sf3sav container's wide key (SF3PC savewide.cpp "bt_records": PC Native's). The Saturn build is unchanged. catalog.plan counts the block in the save only on a Saturn plan. A PC card's image needs nothing of the Trackers: their C is X013's x013_snap_hp_add and X002's x002_new_game (runtime switches in functions the image has anyway), the cartridge functions bt_hit / bt_rec (on the PC a plain call of the inlined body, cart_map.h), and bestiary.c's tracker_page (a static function called directly, no data of its own; the overlay's data block bst_block is the same with or without the switch), so the program's runtime switch alone turns them on.
- (dfc1, 16 Dec 2026, branch difficulty-config-2, the owner's DFC1 "A)": "A short phase after R7: five flag bytes no scenario uses, kept shared by the Synchronology and reachable by the options page; Difficulty Config's settings stay with the save (DC1 A).") Difficulty Config brought up to main on flag bytes 0x1FB-0x1FF. The proof that no scenario uses them (C, every disc's scene drafts, object scripts, every flag table the engine reads, the maps' flag groups, the battle slots and statics, X023's deals, X025's bookcase, 6,494 states and 1,165 saves) and the finding that flag 0xFFF is every disc's warp "no guard" flag are in ENGINE_NOTES ("The Difficulty page's flag bytes 0x1FB-0x1FF"). The page's rows reach the bytes as flag bytes 0x7B-0x7F + 0x180 (x018.c op_byte, `CFG_FAR`); X012's `x012_dcfg` is inlined into x012_deploy_monsters (no new function); the scenario layer's swap stops five bytes short with the item (`BANK_KEEP_TAIL`), so the Synchronology keeps one value for every scenario. All Stats' knob field moved from bits 6-7 to bits 4-5 of 0x1FF (never stored either way) so that no field of the page touches flag 0xFFF. With the item off every unit, the scenario layer at levels 0-2 included, compiles byte for byte as main (objcmp). emu/sync_run.py now checks the five bytes as shared on an image with the item; emu/dcfg_play.py is the real-play test (the owner's S3 save: set, saved, reloaded; the Synchronology: kept across a switch).
- (sm1, 16 Dec 2026, branch options-page4-row, the owner's DH2 "A)") The Debug Hotkeys master row moved from page 2 (before the Difficulty row) to the top of page 4, in every build: x018.c's x018_cfg rows and text (OPR_DKM / OPX_DKM before OPR_DK_WIN), config_page.h CFG_ROWS_2 without CFG_HAS_DK and CFG_ROWS_4 11, config_text.py's order (config_page_text.h regenerated: CFGT_DKM's line moved, its words unchanged). Its byte (0x3B bits 0-1), label, help line and values are unchanged; no X018 function changes, only the table's order and page counts. Page 2 now has 11 rows at most (Sky Tint + Tint Strength + Debug menu: 11, the window's room; ag2a found 12 with the 12th cut), page 4 has 11. The Debug menu item's description says "at the top of that page". emu/debug_hotkeys_pages.py (page 4's 11 rows, every page inside the window) and debug_hotkeys_play.py (the ten rows from page 4's row 2, the master on page 4's row 1; find_cfg takes 10 or 11) follow. Main b30d8f1e (dfc1's Difficulty Config: a fifth page, the last) merged in on 17 Dec: the Debug Hotkeys page stays page 4 (x018_cfg's pages 1, 2, 3, the hotkeys, the Difficulty page; L from page 1 opens the last page), with Difficulty Config page 2 has no Difficulty row (10 rows at most); the drivers reach page 4 with R. Not merged: the owner sees the new page 4's picture first.
- (in5, 18 Dec 2026, branch begin-import-check, IN5r A: the owner's 28 Nov words "'Begin' should check for a COMPLETE save from S1/2/3 and ask if the player wants to continue", the reading A of 16 Dec) decomp/s3/scenes/x1dream.c, OPT_CAMPAIGN_SELECT only: one previous-adventure check at Begin, before the Campaign select opens. With a complete Scenario 1 or 2 record in the memory, S3's own 0x96D and yes / no; yes: X032's file menu mode 9, a Scenario 1 record -> Scenario 2's import (the new game again with the choice 0x12, S2's word, the carry again from X032's save buffer, S2's walk and lines), a Scenario 2 record -> Scenario 3's (S3's carry walk and lines); no list. No: the list, and no campaign asks again. A complete Scenario 3 record is not counted (its restart in S1 is not built) and, picked from the list, asks again. The helper 0x06060FA4 is dream_import (dispatch / lines / carry + walk). ENGINE_NOTES "The one Gabriel's room": "The previous-adventure check at Begin". Proofs: Work/runs/agents/2026-12-18_in5_handover.md.
- (in5, 18 Dec 2026 13:01, branch begin-import-check) the check at Begin proven on images built the owner's way (build.py definitive --developer, the owner's plan): fitcheck S1, S2 and ALL --sync FIT (X1DREAM's main 7,356 of 7,360 in ALL); boot to the title; Beetle on the owner's real saves (Work/saves): begin1, begin2, begin3, beginno2, beginno3, s2, s3 and cancel all pass. Against the per-campaign route on main a3a996d8 (s2imp, q3imp2) at the first frame of the campaign's first scene: game state, flags, depot and every carried record the same byte for byte; only the new game's random level-up stats of members not carried differ (ENGINE_NOTES "The previous-adventure check at Begin"). emu/one_room_play.py: the begin cases also take the question with its yes / no up. Jobs in5_img, in5_fit, in5_emu, in5_bimg, in5_bemu, in5_cmp (Work/jobq).
