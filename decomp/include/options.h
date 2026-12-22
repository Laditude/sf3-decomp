/* Named build switches (the OPT_ macros; docs/STRUCTURE.md, "Options"): each changes the engine's behaviour from the
 * original's (a fix, a quality-of-life change, a capacity change). The prefix stays OPT_; the builder's term is "switch"
 * (a mod's own Options are its `settings`). All are off here: that is the Base build (called Reference until 13 Nov
 * 2026). A preset (decomp/presets/<name>.txt, one switch a line) turns some on: tools/decomp/hybrid.py --preset FILE or
 * --opt NAME compiles with -DOPT_<NAME>=1, and refuses a name this file doesn't define. Code tests a switch as a plain C
 * constant, if (OPT_NAME) ..., so with it off the compiler drops the new branch and the Base build keeps the
 * original's code byte for byte.
 *
 * Each switch: the module and function it changes, the BUGS_AND_FIXES row it implements, where it came from. */
#ifndef OPTIONS_H
#define OPTIONS_H

/* OPT(X): a switch as an expression, if (OPT(FIX_EXP_TIERS)) ... (25 Nov 2026; docs/BUILDING.md "PLATFORM_PC and OPT()").
 * On the Saturn it is the constant OPT_X below (every switch has a 0 or a value: a valued one is OPT_X=N), so GCC drops an
 * `if (0)` branch and the build stays byte-identical to the same code under #if. Under PLATFORM_PC every switch is a
 * runtime flag: SF3PC defines `extern s32 sf3_opt_<NAME>;` for each switch (sf3pc's generated switches header, filled
 * from the mod's settings) and OPT(X) reads it. Code written with OPT() needs no #if on either platform; the switch's
 * -DOPT_X=1 still works on the Saturn. Use it for new code: OPT(NAME) without the OPT_ prefix. */
#ifdef PLATFORM_PC
#define OPT(X) (sf3_opt_##X)
#else
#define OPT(X) (OPT_##X)
#endif

/* X013 0x06082268 (damage EXP): the attacker's effective level by S3's tiers, +10 above class 31 and 20 more above
 * 71, as X002's effective level (0x0602A7F8) and the kill EXP everywhere else; the original adds the second 10 above
 * 63, S1/S2's boundary, so S3's first-promotion classes 64-71 count as second promotions and those get +20 in all.
 * BUGS_AND_FIXES §1 "Kill EXP uses S1/S2's tier boundary"; SF3X build 42's two constants. Definitive */
#ifndef OPT_FIX_EXP_TIERS
#define OPT_FIX_EXP_TIERS 0
#endif

/* X013 0x0608030C (the combat snapshot) and 0x06083AAC (the special a side shows): the bosses' rules (classes 86, 106,
 * 164: Abdark, Colossus, Kraken Head) only for enemy units (id bit 0x80); the original also applies them to party
 * units with those class ids (David's Commando 0x56, Unoma's Hermit 0x6A). BUGS_AND_FIXES §1 "Boss rules"; SF3X
 * build 42. Definitive */
#ifndef OPT_FIX_BOSS_RULES
#define OPT_FIX_BOSS_RULES 0
#endif

/* X013 0x0608030C (the combat snapshot): the boss barrier of class 185 (S3's Fortress Gate, id 0xB9) not given in the Premium
 * Disc's bank: the PD's Yasha in Special Battle 2 (X1BTLP02, battle 122) has the same id and got the rule by mistake; the
 * PD's own X013 has no rule for 185. Classes 145, 162, 164, 166, 187 and S3's own 185 unchanged. Needs OPT_SCENARIO_BANKS
 * (the bank test); BUGS_AND_FIXES "PD Yasha"; the user, 15 Nov 2026. Definitive */
#ifndef OPT_FIX_PD_YASHA_RULE
#define OPT_FIX_PD_YASHA_RULE 0
#endif

/* X012 0x06077EB4 (x012_ai_action_slots) and a helper at 0x06075218 (x012_ai_status): a monster's action slot of kind 5
 * (status spells) calls the battle scene's stub 34, which no S2 or S3 battle supplies (the default answers 0), so S3's
 * kind-5 monsters (Chimera, Zai Ninja, Rainblood Bishop, High Shinobi; battles 313-333) never cast Sleep or Confuse.
 * With the switch, where the stub is that default, S1's rule runs instead (the PD's P02 copy the reference: the highest
 * level the MP pays for, Slow / Dispel / Confuse / Sleep / Charm in spell order, the first hostile unit in reach not
 * already under it); a scene that supplies its own (the PD's P02 / P03) keeps it. The owner, round 90 XS6 (5 Dec 2026):
 * a bug fix. Definitive */
#ifndef OPT_FIX_STATUS_CASTERS
#define OPT_FIX_STATUS_CASTERS 0
#endif

/* The same rule for the monsters that know a status spell (Slow 8, Dispel 0xC, Confuse 0xD, Sleep 0xE, Charm 0xF) but were
 * given no status-spell action (kind 5): Masked Mage 0x9F / 0xA1, Master Mage 0x38, Skull Mage 0x39, Produn 0xA7, S1's
 * Aspinia Mage 0x79, the PD's 0x7F. The monster's LAST damage-magic slot (kind 1) tries the rule first, and when it finds
 * no target in reach goes on as damage magic as before, so no damage cast is lost. Needs FIX_STATUS_CASTERS (the rule).
 * The owner, round 92 XS6b (5 Dec 2026): "yes, all enemies that have status magic have it for a reason and should be able
 * to cast it. This will affect balancing but that's acceptable". Definitive */
#ifndef OPT_FIX_STATUS_CASTERS_ALL
#define OPT_FIX_STATUS_CASTERS_ALL 0
#endif
#if OPT_FIX_STATUS_CASTERS_ALL && !OPT_FIX_STATUS_CASTERS
#undef OPT_FIX_STATUS_CASTERS            /* the rule it runs comes with FIX_STATUS_CASTERS (so a build, or the codespace */
#define OPT_FIX_STATUS_CASTERS 1         /* measurement, with this switch alone compiles) */
#endif

/* X033 0x0607C965 and X031 0x06051129 (data, the two copies of the class rows the level-up reads): Garosh's second-promotion
 * (class 0x4C) HP curve entry 6, the level-30 value, 0x0C (12) on the disc (the curve is 61 71 81 91 101 12 161: he lost
 * HP from level 20 to 29), becomes 0x79 (121). A data byte, no function. BUGS_AND_FIXES "Garosh"; Work/analysis/
 * growth_variations.md; the user, 13 Nov 2026. Definitive */
#ifndef OPT_FIX_GAROSH_GROWTH
#define OPT_FIX_GAROSH_GROWTH 0
#endif

/* Growth Randomizer, party part (catalog growth-randomizer; the user, 12-13 Nov 2026). A builder-time pass over the class rows' growth
 * curves and promotion bonuses (tools/builder/growth_randomizer.py, run by tools/decomp/hybrid.py growth_pass after X033 / X031 / X046 are
 * built): no C tests these. GROWTH_RANDOMIZER=seed (1 - 2147483647, 0 off); GROWTH_METHOD 1 random within each character's own totals, 2
 * shuffled between the characters of a promotion tier; GROWTH_LEVEL_CAP the most a stat gains per level (default 7), GROWTH_PROMO_CAP the
 * most a promotion adds to a stat (default 15); GROWTH_SCOPE (method 2) 1 swaps each growth bracket on its own among the characters of a tier, 2 swaps whole curves;
 * 0 = the default. Randomizers */
#ifndef OPT_GROWTH_RANDOMIZER
#define OPT_GROWTH_RANDOMIZER 0
#endif
#ifndef OPT_GROWTH_METHOD
#define OPT_GROWTH_METHOD 0
#endif
#ifndef OPT_GROWTH_LEVEL_CAP
#define OPT_GROWTH_LEVEL_CAP 0
#endif
#ifndef OPT_GROWTH_PROMO_CAP
#define OPT_GROWTH_PROMO_CAP 0
#endif
#ifndef OPT_GROWTH_SCOPE
#define OPT_GROWTH_SCOPE 0
#endif

/* The level label (round 92 BS14, the owner: "some incongruity between the usage of Lv and L to denote level ... unified to be L
 * everywhere as a bugfix"): the engine's own ASCII strings read "L" (X007 / X008 item info, X011 unit window, X017 summary),
 * "LV" (X008 member list, X015, X017 pages and lists, X035) or "Lv" (X026 HQ, X032 file menu) or "Level" (X018 member table);
 * with the option the nine places that drew "LV" / "Lv" / "Level" draw "L": X017 and X008 point at their own existing "L"
 * string (no new bytes), X015 / X018 / X026 / X032 / X035 build a two-byte "L" on the stack (LVL_L_DECL, LVL_L_SET, as
 * x032_scen_label builds "Sync."; the strings sit inside each module's code region, which DATA_AT refuses to patch), and the
 * Bestiary's and the battle preparation's own text say "L". The translation's text ("Level" in level-up and spell lines, S1's
 * message 1905 "LV") is not touched.
 * (10 Dec 2026, aud2; the owner, D16: "If there's room for LV in all spaces that show L ... otherwise keep all 'Level' and change all
 * LV to L") "LV" does not fit where the disc draws "L": X007 / X008's item info (fixed advance 8: V touches a two-digit level), X011's
 * unit window and X017's summary (V over a one-digit level's digit), so the leftovers also read "L": X046's debug effect level
 * ("lv"), X048's debug header, the SKILL tab's head (skill_tab.h) and X017's class page weapon-skill heading (x003_string of X017's
 * "L" at its place, instead of message 0xB0). X018's "Level" column stays. Definitive */
#ifndef OPT_FIX_LEVEL_LABEL
#define OPT_FIX_LEVEL_LABEL 0
#endif
/* declared in every build (unused and dropped by the compiler when the fix is off): on the PC the switch is a runtime value
 * and the #if OPT_FIX_LEVEL_LABEL blocks become if blocks, so the buffer can't be declared inside one */
#define LVL_L_DECL  u8 lvl_l_[4] __attribute__((unused))
#define LVL_L_SET() (lvl_l_[0] = 'L', lvl_l_[1] = 0)
#define LVL_L_STR   ((u32)lvl_l_)

/* X013 0x06085D00 (status 0x40): movement types 5 and 6 (both flyers) immune; the original spares type 6 only. The
 * PD's change; BUGS_AND_FIXES §1 "Blizzard / status 0x40 hit movement type 5 flyers"; SF3X build 52. Definitive */
#ifndef OPT_PD_FLYERS_STATUS40
#define OPT_PD_FLYERS_STATUS40 0
#endif

/* X013 0x0608443C (a spell's hit): spell 68's status 0x40 through the check (0x06085D00 with no terrain test), so
 * flyers and units already affected are spared; the original sets it unconditionally. The PD's change; SF3X build
 * 52. Definitive */
#ifndef OPT_PD_SPELL68_CHECK
#define OPT_PD_SPELL68_CHECK 0
#endif

/* X013 0x06085458 (the Confuse family): the level tests "above 0" instead of "== 1", so levels 3 and 4 act as level 2
 * (the original takes them as level 1). The PD's change; BUGS_AND_FIXES §1 "Confuse-family level index"; SF3X
 * build 52. Definitive */
#ifndef OPT_PD_CONFUSE_LEVELS
#define OPT_PD_CONFUSE_LEVELS 0
#endif

/* X014 0x060907B0 (a model's weapon kind, the hit sparks): item types 60-63 by one range test, so the Elbesem Staff
 * (63) gets the staves' sparks instead of the swords'. BUGS_AND_FIXES §1 "Elbesem Staff shows sword hit sparks";
 * SF3X build 42. Definitive */
#ifndef OPT_FIX_STAFF_SPARKS
#define OPT_FIX_STAFF_SPARKS 0
#endif

/* The scenario layer (decomp/s3/banks.c, include/banks.h; docs/SCENARIO_BANKS.md): one engine running the S3, S1, S2
 * and Premium Disc scene sets, each in its own bank (scene table, file map, story flags, monsters, portraits, shops,
 * new game), switched at New Game and at the chronological cut's transitions; the S1/S2/PD scene C's file loads and
 * force lists go through it instead of SF3X's cartridge thunks (0x02431200 + 8 x (8 x source + routine)), so the
 * scene sets run without the RAM cartridge. A prototype (11 Nov 2026): no module calls it yet and no scene C names it,
 * so it is off in every profile. Definitive (once wired in) */
#ifndef OPT_SCENARIO_BANKS
#define OPT_SCENARIO_BANKS 0
#endif

/* Per-bank battle numbering (the Extension, docs/SCENARIO_BANKS.md section 15; with OPT_SCENARIO_BANKS): each bank keeps
 * its own battle-won flags (0x380-0x3FF) and, at 2, its own rounds table (game state +0x120, 128 bytes), as it keeps its
 * story flags, so a battle id need only be unique within its bank. The active bank's are the live ones (every reader and
 * writer unchanged: X007's battle end, the scene C's flag tests, the Bestiary, X002); the scenario layer (banks.c
 * slot_switch) swaps them at a bank switch with the story flags, in one slot per inactive bank (the active bank's
 * story slot dropped; the game-state bytes +0x100..+0x103 in the slot too). 1: won flags per bank, the rounds table
 * shared (a slot 404 bytes: the layer's state 336 bytes smaller); 2: both per bank (a slot 532 bytes: 48 bytes larger;
 * too large for the PD Standalone's layer). Only the layer's build reads it. An Extension: in no
 * preset */
#ifndef OPT_BANK_BATTLES
#define OPT_BANK_BATTLES 0
#endif

/* Split battles (the user, 20 Nov 2026: a general mechanic, not the waterfall's alone; docs/SYNC_BATTLES.md "The
 * continuation record"): a battle that stops partway keeps its state in a compact record (decomp/s3/splitbtl.c, about
 * 1 KB for a 30-monster battle) and, entered again from its set-up, takes it back. X007's battle: at the cut (result
 * 61, the record armed) the record is written; after a fresh set-up (no flag 0x109) a record present is applied and
 * flag 0x109 set, so the loop resumes as the engine's own resume does. Off: no code, X007 as the base build's. In no
 * preset (22 Nov 2026) */
#ifndef OPT_SPLIT_BATTLE
#define OPT_SPLIT_BATTLE 0
#endif

/* The Synchronology's switch emblem (decomp/include/sync_emblem.h; the owner's design and answers EM1-EM10, 13 Dec 2026):
 * X002 x002_main, right after the scene's tasks are off, at every move into another bank in the Synchronology's mode (the
 * switches of any table, the waterfall's held cuts, its retry, and the portal that starts the cut from Gabriel's room:
 * EM5 A), reads the first 4 KB of _EMBLEM.BIN (EMBLEM_FILE, the builder's: tools/decomp/emblem_build.py) to 0x06078000 and
 * calls it with the bank switched to. The overlay (decomp/s3/emblem.c) shows the emblem of that scenario's force (S1 the
 * Republic's clover coin, S2 the Imperial triangle shield, S3 Julian's three orbs: frames of S1's opening film, 256
 * colours, 320 x 224 on black) as VDP2 NBG0 between fades (0.25 s in, lit to 2.0 s, 0.5 s out; any button from 0.25 s
 * ends it: EM4 A), and plays its 'dong' (the first 4 s of S3's opening film, 11,025 Hz 8-bit, its own tone bank and
 * one-note song on music slot 0, the leaving music faded and stopped first; it rings on over the next scene's load: EM1,
 * EM2 A, EM9 C). A chapter's end card comes before it and a chapter banner after it (EM3 A). On the PC the window draws
 * the install's 1280 x 896 picture over it (EM10 B). Nothing when the move is not into another bank (a detour, the SY4
 * merge), on a save's load (the bank is set before) or outside the Synchronology; the PC takes the file's id from the
 * install. Needs BANK_SYNC (the all-in-one with the Synchronology). Catalog sync-emblem (Synchronology), planned */
#ifndef OPT_SYNC_EMBLEM
#define OPT_SYNC_EMBLEM 0
#endif

/* X005 0x0603E2C8 (x005_vm_task, the object's shadow): on the Premium Disc's own map (its scenario bank, PD_MAP.MPD) a
 * map tile of terrain 9 (water) also hides the object's shadow (+92 bit 6), as the PD's own X005 does; S3 hides it on
 * terrain 1 and 14 only and keeps that everywhere else. Needs OPT_SCENARIO_BANKS to tell the bank. PD difference 11, the
 * user, 22 Nov 2026 (round 19): "1a - agreed". Definitive */
#ifndef OPT_PD_WATER_SHADOW
#define OPT_PD_WATER_SHADOW 0
#endif

/* X014 0x06094A10 (x014_model_step) and 0x06097DBC (x014_fall_start), PD difference 34 (the user, 22 Nov 2026, round 19):
 * the Fortress Gate's cases (model 0x20B9: no shadow flag +0x103, no fall) apply to S3's own scenario only, as the PD's
 * slot 0xB9 is Yasha, who keeps a shadow and falls; on the PD's own scenario the models 0x20A4 (Dark Kraken), 0x2049
 * and 0x204A (the Kraken Leg and Arm) are raised by size (+0x10D = 1), as the PD's X014 does; S2's Kraken is unchanged.
 * Jane's aura stays S3's. Needs OPT_SCENARIO_BANKS to tell the scenario. Definitive */
#ifndef OPT_PD_MODEL_CASES
#define OPT_PD_MODEL_CASES 0
#endif

/* X033 0x0607807C (x033_new_game), PD difference 43 follow-up (the user, 22 Nov 2026, round 20: "Use the default
 * promotion path / Jane level 10 also / As a switch"): in the Premium Disc's own scenario (the active bank is the PD's)
 * every start row of the new game's force is set to the character's second promotion at level 10 instead of the
 * row's class and level: the default path is the character's class row at class 0x48 or more (the PD has one a
 * character), Jane (row 59, class 0x6B, level 14) included. Needs OPT_SCENARIO_BANKS to tell the scenario. On by
 * default where the Premium Disc is (catalog item pd-start-promoted; docs/PD_STANDALONE.md section 9.8) */
#ifndef OPT_PD_START_PROMOTED
#define OPT_PD_START_PROMOTED 0
#endif

/* X014 0x060900F8 (x014_ramp) and 0x060901BC (x014_scenery_init), PD difference 31 (the user, 22 Nov 2026, round 20: "If we can
 * retain all S3 visuals then build the tint list as described. Have tints as an option for PD."): a colour-tint list
 * keyed by scenario and battle (X014 x014_tint_rows: bank, kind battle id or map, id, red / green / blue factors) applied to
 * the combat lighting's two colour ramps; S3's SD_30 rule (map 0x1AC, red and blue halved), which x014_ramp did, is its first
 * row, so S3 looks the same with the list on. Needs OPT_SCENARIO_BANKS to tell the scenario (S3 alone without it). Definitive */
#ifndef OPT_BATTLE_TINTS
#define OPT_BATTLE_TINTS 0
#endif
/* with OPT_BATTLE_TINTS: the Premium Disc's ten per-battle tints (its X014 table 0x0609A258, keys 401-410) as rows for the PD's
 * own battles (their maps 0x1131-0x113A); the PD's own game never applied them (its lookup got 4401-4410). An option for the
 * PD; the user: "Have tints as an option for PD" */
#ifndef OPT_PD_BATTLE_TINTS
#define OPT_PD_BATTLE_TINTS 0
#endif

/* Combat voices and party-model swaps by scenario (with OPT_SCENARIO_BANKS; docs/SCENARIO_BANKS.md section 16.1): X045
 * 0x060A024C (x045_voice_id) maps the monster ids 0x70, 0x80, 0x9C and 0xA7 to the voice table ids 0x2070, 0x2080, 0x209C
 * and 0x20A7 (S3's White Dragon, Edmund, Marky and Produn), and X014 0x06098AC8 (x014_model_of_unit) draws their models as
 * characters 0x2F, 0x2A, 0x38 and 0x32's party models. In S1's and S2's battles those ids are other monsters, so the list
 * is the bank's (banks.h bank_monster_chr): S3 and the Premium Disc the four; S2 Produn (0xA7) only; S1 Spiriel (0x80; 0x54 too
 * since 23 Nov 2026) speaking as character 0x35; S1's and S2's other three: no voice, no swap. With WIDE_MONSTER_IDS the list keys on the
 * 16-bit id. The user, 22 Nov 2026 (round 19). Definitive, on by default (a bug fix) */
#ifndef OPT_FIX_BANK_VOICES
#define OPT_FIX_BANK_VOICES 0
#endif

/* X002 0x0602AB00 (x002_recompute): item trait 20 (counter bonus) adds its value to record +0xAB, as trait 19 does to
 * +0xAA (critical). The original has no case for trait 20, so every "Counter +N" item (44 in S3, S1's Spark Blade and
 * Pulsar Shot) does nothing; the counter roll (X013 0x06082DDC) reads +0xAB. No item value changes. BUGS_AND_FIXES §1
 * "Item counter bonuses do nothing" (found 11 Nov 2026). Definitive, on by default (a bug fix) */
#ifndef OPT_FIX_ITEM_COUNTER
#define OPT_FIX_ITEM_COUNTER 0
#endif

/* 1ST 0x06011CA0 (s1st_load_job, the CD load queue's frame job): a read paused for 30 frames with the buffer full
 * (the CD block's 200 sectors held by other open files' read-ahead) is freed: the open load slots no queued read
 * uses are stopped and closed (their next reads open them again) and the pause lifted. The original only lifts the
 * pause on a new request, so a combat scene that queues its models and stage and then only polls waits for ever (a
 * black picture). BUGS_AND_FIXES §1 "S1 battle 1: Dantares's attack never loads"; SF3X build 55's watchdog
 * (cart/boot.c cd_queue_tick). The paused frames are counted in the high half of the read's frame count (0x06021554),
 * which only this job uses. Definitive, on by default (a bug fix).
 * Also (13 Nov 2026): X014's and X044's file-size check (x014_file_size, x044_file_size: open, size, close) holds the
 * loader busy (0x06021548) as 1ST's own load calls do, so the job, which the frame interrupt runs, keeps out of the
 * file system meanwhile. The original lets it in: coming between a CD command slot's "queued" mark and its values
 * (1ST 0x0601E848), it drives the slot's old request until the file system's time-out, which marks every CD buffer
 * partition free while files hold them; two files then share one and a read never ends ("CD READ ERROR!"). BUGS_AND_
 * FIXES §1 "The file system entered from the frame interrupt" */
#ifndef OPT_FIX_CD_STALL
#define OPT_FIX_CD_STALL 0
#endif

/* RAMCART_CACHE ("4MB only"; the user, DECISIONS rounds 59-60: load times first, "a '4MB only' variation of mods that would make
 * use of the extra RAM"): 1ST's CD read queue (s1st_load_cb 0x06012238, s1st_load_job 0x06011CA0, s1st_load_flush,
 * s1st_load_drop) keeps each file it reads into work RAM in the 4 MB RAM cartridge (A-bus CS0, 0x22440000-0x227EFFFF, a ring
 * of 3.5 MB: first in, first out, no file over 512 KB) and serves later reads of the same bytes by a copy from there, 64 KB a
 * frame: the battle map each combat exit re-reads (159-192 sectors, 1.6-1.8 s), the combat entry's stage, pack and X045.BIN,
 * the scene starts' repeats (CBW00.CHP, ITEM_CG.DAT). A read-ahead (a queued read with no address) of a cached file is skipped.
 * The cartridge is set up at the boot (s1st_cd_init: ID byte 0x5C at 0x24FFFFFF, 1 written as a word to 0x257EFFFE, SCU A-bus
 * set register 0x25FE00B0 = 0x23301FF0, refresh 0x25FE00B8 = 0x13: Sega's Saturn Technical Bulletin 47, "Extended RAM
 * cartridge"); without a 4 MB cartridge (any other ID byte) the build reads that byte and plays as without the option. NOT
 * VERIFIED ON REAL HARDWARE: the set-up and the copy speed (Beetle needs no set-up and gives the cartridge no wait states).
 * Key: the file's directory entry (disc address and size), byte offset and bytes asked, so a scenario bank's directory
 * switch needs no flush. A hit's copy writes the destination at its CACHED address (7 Dec 2026, rcx1): through the cache-through mirror it left the
 * SH-2's data-cache lines of the destination stale (a combat's model header parsed from an older read of the buffer: "CD READ ERROR").
 * docs/ENGINE_NOTES.md "The RAM cartridge read cache"; catalog tweaks/ease-of-use/ramcart-cache.json.
 * (rcc2, 16 Dec 2026) The code is in the cartridge code block (decomp/include/ramcart_cache.h, _CART.BIN's entries 16-26), 1ST keeps the
 * hooks and the start (about 630 bytes; 2,088 before, which the all-in-one's 1ST with the owner's plan had no room for): 1ST's boot
 * loads the block (without OPT_CART_CODE too: this switch does not bring it) and starts the cache before its first read (cart_map.h
 * RC_START), so the same reads are served as before. Without the 4 MB cartridge still nothing is read or loaded and the game plays as
 * without the option. Off, 1ST is byte-identical */
#ifndef OPT_RAMCART_CACHE
#define OPT_RAMCART_CACHE 0
#endif

/* COMBAT_FAST_LOAD (the user's load-time priority, 30 Nov 2026; Work/runs/agents/2026-12-01_entryprof.md): X013's x013_action 0x06080B5C
 * (two) and x013_cast 0x06083D7C (one) leave out their s1st_frame_wait(1) calls (2 V each at 30 fps), which pace the command script's
 * building in the dark before X014's first command. Nothing runs in them but 1ST's frame jobs (the scene tasks are off, X013 queues no
 * read, no sound call); no fade length, song command or file read changes. A combat entry is 4-10 V shorter.
 * Exit (3 Dec 2026, branch combat-exit-read-2): X014's cmd 9 (EXP, gold) starts X002 export 4 (the battle map and ITEM_CG into the CD buffer)
 * from the message wait, as soon as X031's read has ended and nothing else loads (x014_message / x014_wait_ahead / x014_map_try), not after the
 * script; a likely level-up (its animation read) starts it in x014_levelup before its last fade. The tail of x014_scene skips its own flush
 * and prefetch while the map's load slot still has sectors left. Same reads, same files, same order, sooner; not on the PC.
 * Off, X013 and X014 are byte-identical.
 * 2 Dec 2026 (Work/runs/agents/2026-12-02_cexit_handover.md): also X006's Gouraud build x006_gouraud_build 0x0604716C (the map init after
 * a combat: every cell's four corner colours) and x006_asin_dot 0x0604661C: the same bytes, a third to a half of the instructions
 * (corners read only for the points the cache lacks, no -1 fill, the integer root of 1ST's sqrtfx done in line for 0-0x10000). Off, X006 is byte-identical.
 * Second part (2 Dec 2026, branch combat-entry-cpu, Work/runs/agents/2026-12-02_centry_handover.md): the scene set-up's CPU time (stretch C), the same
 * bytes made faster in four 1ST routines: sgl_recip_table 0x0600DFEC (x014_vdp2_init's 32,768 words; 13,483 of the 16,382 divisions replaced by a
 * carried remainder, exact), fs_cpu_copy 0x0601D7D0 (the loader's copy, four words a pass), s1st_tex_alloc 0x060138C4's walk along the occupied
 * map (four entries a test; with FIX_SLOWDOWN) and s1st_decompress 0x06012FF8's back references (an offset of 1 read once, else long reads of the output).
 * Off, 1ST is byte-identical. Needs the relinked 1ST (the four functions' C is longer than their slots)
 * Catalog core/quality-of-life/combat-fast-load.json, preset definitive */
#ifndef OPT_COMBAT_FAST_LOAD
#define OPT_COMBAT_FAST_LOAD 0
#endif

/* HAGGLE_SIXTEENTHS (the user, 12 Nov 2026, item sheet row 4; catalog tweaks/ease-of-use/haggle-75-chance): X023 x023_offer 0x0607A004
 * offers the rare item on leaving when s1st_random(16) < 2 (2 in 16, 12.5 %: the original). With N (2 to 16) it offers when the roll
 * is below N: 4 is 25 %, 8 is 50 %, 12 is 75 %, 16 is 100 % (every visit that has a rare item left; the item and its price are
 * unchanged, the flag set as before). 0 is off (12.5 %, the original's code). The offer's refusal still goes to the deals, as the game
 * does (DECISIONS round 37, 26 Nov: not built here). Off, X023 is byte-identical */
#ifndef OPT_HAGGLE_SIXTEENTHS
#define OPT_HAGGLE_SIXTEENTHS 0
#endif
#if OPT_HAGGLE_SIXTEENTHS != 0 && (OPT_HAGGLE_SIXTEENTHS < 2 || OPT_HAGGLE_SIXTEENTHS > 16)
#error "OPT_HAGGLE_SIXTEENTHS is 0 (off) or 2 to 16 (offers in 16 visits)"
#endif

/* COMBAT_FADE_PCT (the user's choice, sheet LT1, 1 Dec 2026; Work/runs/agents/2026-12-01_entryprof.md): the four combat fades' step
 * counts scaled to this percentage (0 or 100 = off, 50-100 = on; the builder's setting length p50..p100). Entry: X007 x007_battle's
 * s1st_fade_black / s1st_fade_white (115, 30) and X014 x014_scene's s1st_fade_in(115, 20); exit: x007_battle's fade out (115, 20) and
 * the fade-in in x007_map_return (115, 20) when it comes from a combat. Steps = round(n * pct / 100), at least 1 and, for the exit's
 * fade-out, at least 8: its four sound commands (0xF2, 0xFB, 0xFC, 0xFD) wait 2 frames each. A fade step is one frame
 * (1ST s1st_fade_step), the last step reaches the target colour at any length. No sound call or read moves; the map's song only
 * comes back sooner. Off, X007 and X014 are byte-identical. Catalog tweaks/ease-of-use/combat-fade-length */
#ifndef OPT_COMBAT_FADE_PCT
#define OPT_COMBAT_FADE_PCT 0
#endif
#if OPT_COMBAT_FADE_PCT != 0 && (OPT_COMBAT_FADE_PCT < 50 || OPT_COMBAT_FADE_PCT > 100)
#error "OPT_COMBAT_FADE_PCT is 0 (off) or 50 to 100 (percent of the original fade length)"
#endif
/* COMBAT_FADE_ON and COMBAT_FADE(n, m): combat_fade.h (a header of their own so tools/decomp/option_index.py counts their uses
 * in x007.c and x014.c as uses of the switch; it skips options.h's own macros) */

/* ENEMY_LEVELLING (catalog tweaks/immersion/enemy-levelling.json; the user, 13 Nov and 4 Dec 2026, basic form): a monster gains a level whenever
 * it has taken a combat action (X013 x013_action -> the helper x013_enemy_level, after the results; the scene is X014 command 65), on ELV_STD_PCT in 100 of its actions, a boss on ELV_BOSS_PCT; its base attack, defence and agility
 * rise by ELV_PCT % each level (at least 1); level 99 and the stat caps (250) are the engine's. Off, X013 is byte-identical. docs/ENGINE_NOTES.md
 * "Enemy Levelling" */
#ifndef OPT_ENEMY_LEVELLING
#define OPT_ENEMY_LEVELLING 0
#endif
#ifndef ELV_PCT
#define ELV_PCT 10
#endif
#ifndef ELV_STD_PCT
#define ELV_STD_PCT 5
#endif
#ifndef ELV_BOSS_PCT
#define ELV_BOSS_PCT 15
#endif

/* ENEMY_STATUS (catalog core/quality-of-life/enemy-status.json; the user, 13 Nov 2026): an enemy's or boss's summary from the free-look cursor
 * (X007 x007_map_look 0x06058EB8 -> X017 x017_unit_pages 0x06088C4C) gets the in-depth pages a force member has, opened by confirm (A or C):
 * the statuses and stats (current values), the spells and resistances, the class page. x017_unit_pages no longer refuses a monster or a unit
 * of another side; it sets ES_FLAG (0x0608D899, an unused data byte of X017: 1 an enemy, 2 an enemy with no portrait) around x017_status_page
 * (0x0608AA88), which then has three tabs (x017_page_input, x017_page_part 4), no member before / after, a portrait window only when the
 * summary has a face (a FACE64M group, or a sprite portrait with SPRITE_PORTRAITS), a blank class line for a monster (x017_page_head), its
 * specials without a weapon skill (x017_page_class). With it on, the RESISTANCE_ICONS helper x017_ri_rows moves from 0x0608B440 to 0x06089340
 * (status_page's tail is used). Tweaks it follows, each a single #if on the other item's future switch (not built yet; nothing changes until
 * they are): HIDDEN_STATS removes the pages again (x017_unit_pages), HIDDEN_HP prints ??? for the page's HP and MP (STAT_VALUES),
 * ENEMY_FRIENDSHIP would add the fourth tab. Off, X017 is byte-identical. docs/ENGINE_NOTES.md "An enemy's in-depth status pages"; preset
 * definitive */
#ifndef OPT_ENEMY_STATUS
#define OPT_ENEMY_STATUS 0
#endif

/* SHOW_HIGH_HP (catalog tweaks/ease-of-use/show-high-hp; the user, 12-13 Nov 2026: everywhere enemy HP shows, windows widened for 4-digit HP): every
 * window that prints a unit's HP prints up to 9,999 (above it ???, as the original does above 599): the battle menus' status windows (X011
 * x011_readout), the combat HUD (X015 x015_side_text), X017's summary (x017_unit_stats) and its in-depth page's HP pair (STAT_HPMP).
 * x003_number_str prints digits + 1 characters, so the windows' numbers of 3 digits (4 characters) already hold 4 digits: only their ???
 * limit moves; the summary's maximums start 8 pixels right (a thousands digit would meet the slash at 81) and the page's HP pair has
 * 3 digits (4 characters) for both numbers. The gauge (phase 2): bands per 100 HP up to 999 (pink, blue, green, yellow after today's six, colour RAM 19-22 and
 * 24-31) and the full gauge above 999 in an old band (HPD_OVER_999_GREY in hp_display.h). Code is in hp_display.h. Off, every module is byte-identical. docs/ENGINE_NOTES.md "Show High HP" */
#ifndef OPT_SHOW_HIGH_HP
#define OPT_SHOW_HIGH_HP 0
#endif

/* WEAPON_COLOURS (catalog tweaks/ease-of-use/weapon-colours; the owner, 4 Dec 2026: "bring in the coloured weapon models as a QoL mod"; phase 1,
 * colours only: no polygon and no shape changes): each weapon part in combat is drawn in the colours of the item the unit wears (blade, guard,
 * grip, and where the item has them tip, fuller, jewel, pommel, bevel tone), by X014's model step (x014_model_step state 8, weapon_colours.h
 * wc_apply): the weapon part's polygon colour words rewritten in RAM after the model is loaded, by each polygon's role (a role table per
 * weapon model, found by a hash of the part's own data). No disc read, no load time. Flat polygons only (textured weapons and body weapons:
 * phase 2); an item with no spec, a model the table does not know, a monster keep their own colours. The item and role data are
 * generated from item_colours.json and the player's discs at build time (tools/builder/weapon_colours.py: weapon_colours_gen.h, not in the
 * repository); without that file the switch changes nothing. Off, every module is byte-identical. docs/ENGINE_NOTES.md "Weapon colours" */
#ifndef OPT_WEAPON_COLOURS
#define OPT_WEAPON_COLOURS 0
#endif

/* HIDDEN_HP (catalog tweaks/difficulty/hidden-hp; the user, 12 Nov 2026: keep the bar, hide only the numbers; bosses and ordinary enemies; the
 * combat-scene HUD too; allies and guests shown normally): an enemy's HP and MP numbers print ??? in every window that shows them: the battle
 * menus' status windows (X011), the combat HUD (X015), X017's summary and in-depth page. The bars stay. An enemy is a unit of sides 1-5 (the
 * record's +0x97; 0 the player, 6 allied, 7 and 8 allies, 9 guests and barrels), monsters included: hp_display.h HPD_ENEMY. Conflicts with
 * SHOW_HIGH_HP. Off, every module is byte-identical. docs/ENGINE_NOTES.md "Hidden HP" */
#ifndef OPT_HIDDEN_HP
#define OPT_HIDDEN_HP 0
#endif
#if OPT_SHOW_HIGH_HP && OPT_HIDDEN_HP
#error "SHOW_HIGH_HP and HIDDEN_HP conflict (the catalog's conflicts)"
#endif

/* SCENE_REREAD_SKIP (the user, 1 Dec 2026: load times first; the load study `Work/runs/agents/2026-12-01_loadbase.md` 4 and 6 fix 3): a
 * field scene change reads the leader's field sprite sheet (CBW..CHP, 40-45 sectors into 0x002E8000, before the screen lights) again although
 * the destination often still holds it (S1: 16 of 42, S3: 5 of 5). 1ST's load queue (s1st_load_cb 0x06012238, s1st_load_job 0x06011CA0) keeps
 * the key of the last sheet read into that destination (the file's directory entry words, the byte offset and the bytes) and two checksums of
 * all its bytes, taken when that read had finished, after its callback (X008's sheet register 0x060559D0 relocates the sheet in place once; run
 * again on its result it only enters the sheet's slots again): 20 bytes at 0x060FC48C, docs/RAM_SLACK.md. A read of the same key is not made when
 * no queued read touches the destination or the file and the destination still gives a sample sum (the first 512 bytes and every 16th longword, 1 ms)
 * and then the checksums of every longword (about 15 ms; both through the uncached mirror); any other read queued over the place
 * (0x002E8000-0x002FFFFF) ends the entry, and only a read with that callback is kept, so a combat's packs cost no pass. Its record completes in the
 * job without a file system call, callback included; a read-ahead of that key (no address) is not started either (by the sample), and one already
 * under way for the read is closed. On any doubt the file is read. The passes' cost is counted in the engine's own FRT ticks (RR_CNT). With
 * RAMCART_CACHE on the check comes first (a skipped read makes no cache entry, its virtual read-ahead is dropped). docs/ENGINE_NOTES.md
 * "Scene re-reads skipped". Off, 1ST is byte-identical. Catalog core/quality-of-life/scene-reread-skip.json */
#ifndef OPT_SCENE_REREAD_SKIP
#define OPT_SCENE_REREAD_SKIP 0
#endif

/* BANK_READ_SKIP (the user, 1 Dec 2026: load times first; Work/runs/agents/2026-12-02_reads_brief.md task 1): the scenario layer's boot
 * (bank_reset, the all-in-one) read the S3 bank file twice, its head (the resident part, 3 sectors into the layer's buffer) and then its
 * directory table (8 sectors into GFS's table), and 1ST's table already held that very table (the root's records, which the table baked
 * into the file is made from). With the switch the layer's own file (_BANKL.BIN, whose .bss the file carries as zeros) has the head in the
 * place of the buffer (the builder, tools/decomp/banks_build.py bank_prefill, after the bank file's table is baked) and bank_reset's block
 * load (a) does not read the head when the buffer holds this bank's block, (b) does not read the table when GFS holds the root's and the bank's
 * is the root's (bank_dir_now 0, the bank's dir 0): two reads fewer at every power-on and title return (about 20 V-blanks). Any other load
 * (a switch into a bank, a save read) reads as before. Only the layer's build reads it. docs/ENGINE_NOTES.md "Boot reads of the all-in-one".
 * Off, the layer is byte-identical. Catalog core/bug-fixes/bank-read-skip.json */
#ifndef OPT_BANK_READ_SKIP
#define OPT_BANK_READ_SKIP 0
#endif

/* NEW_ATTACK_TARGETING (the user, 23 Nov 2026, Core > Framework; phase 1 = Artillery ranges 4 and 5; Work/runs/agents/2026-12-01_natgt_plan.md):
 * X012's reach diamonds (0x0607B97C: radius 0-3 of 1/5/13/29 squares; entry 4 empty, 5+ other data) gain radius 4 (41 squares) and
 * radius 5 (61), the plain |dx| + |dy| shape (the "chequered" pattern of radius 1 and 2), not radius 3's rounded one (29: it adds the
 * four (+-2, +-2) corners); a radius above 5 has no squares. Every reach through DIAMOND / DIAMOND_N (x012_collect, x012_best_attack_cell,
 * x012_mark_shape, x012_weapon_reach_ring, the spell ring) takes them, so a weapon's range byte (item +5: high nibble 4 or 5, low
 * nibble 0-5) or a spell level's (+4 + 4 (level - 1)) reaches that far for the player's cursor, the overlay and the AI alike. The new
 * squares' height tolerances extend the table's own rule (38 + 9 (R - distance)). Off, X012 is byte-identical. Catalog core/framework */
#ifndef OPT_NEW_ATTACK_TARGETING
#define OPT_NEW_ATTACK_TARGETING 0
#endif

/* ATTACK_AREA (with NEW_ATTACK_TARGETING; the user's round-82 answers NA1-NA8, 2 Dec 2026; Work/runs/agents/2026-12-02_cleave_plan.md):
 * the weapon areas Cleave 3x1 and Pierce 1x2 / 1x3, and the setting's value: 0 off (no area: a weapon hits its one target), 1 mode A
 * (one combat scene with the aimed unit alone; round 84 CP7, 3 Dec 2026: back on the battle map each other unit hit gets a notice "{unit}
 * took {damage} {Cleave / Pierce} damage from {attacker}!", one after another, its block / dodge line for a miss (CP4 B), no notice at all
 * when the aimed unit counters; x013_area_hits's side script at the action's +0x20, x012_area_notes; X003 reads the sentence given as an
 * address, area_text.h from the wording), 2 mode B (one combat scene per unit hit, the aimed
 * unit's first: X007 runs x007_battle's scene part again for each other unit, X013 works each out as a plain hit; 3 Dec 2026, phase 2). A weapon has an area when one of its four item-row modifiers {kind, value} (row +14..+21) is kind 23:
 * value 1 Cleave (the aimed unit and the two beside it across the line), 2 Pierce 1x2, 3 Pierce 1x3 (the aimed unit and the one / two
 * behind it). Cleave aims at an orthogonally adjacent unit, Pierce along the four straight lines (also the AI's); only the attacker's
 * enemies are hit; only the aimed unit counters; each unit hit gives its EXP, added, within the action's 49. Off: X007, X012 and X013
 * are byte-identical to NEW_ATTACK_TARGETING alone */
#ifndef OPT_ATTACK_AREA
#define OPT_ATTACK_AREA 0
#endif
#if OPT_ATTACK_AREA > 2
#error "ATTACK_AREA: 0 off, 1 mode A, 2 mode B"
#endif

/* X019's monster records (0x060A0EB0, 76 bytes each): +0x3E Slow and +0x3F Support (the chance, in %) are 0 and 0 for
 * some of the Kraken's parts, so those spells never work on them, where the other limbs have 25 and 25. With the
 * option they are 20 and 20 (the user's decision, 12 Nov 2026; the patch wizard's community fix uses 25): S3's 0xA4
 * Dark Kraken and 0xCA Tentacle Arm (S3 places neither; a battle that does gets the fix), written by x019.c's DATA_AT
 * (sf3.h); S2's 0xA4 Dark Kraken and 0xA5 Kraken Arm (S2 battle 215) and the PD's 0xA4 Dark Kraken and 0x49 Kraken Leg
 * (PD battle 1), written into those scenarios' X019 builds by tools/decomp/banks_build.py (KRAKEN_SLOW). No other
 * monster changes (other 0/0 monsters stay). BUGS_AND_FIXES §1 "Kraken parts ignore Slow and Support"; catalog
 * bug-fixes/kraken-support-and-slow-fix.json. Definitive, on by default (a bug fix) */
#ifndef OPT_FIX_KRAKEN_SLOW
#define OPT_FIX_KRAKEN_SLOW 0
#endif

/* Enemy Criticals (the user, 12-13 Nov 2026; catalog packages/enemy-upgrades/enemy-criticals.json): every monster record whose
 * four specials (+0x28..+0x2B) are all blank gets Critical Hit (special 1) in the first, so X013's chance by the number of
 * specials applies to it (enemies, bosses and monsters on the player's side alike). Map objects (+0x36 = 1) stay blank. Data
 * only, no code: S3's X019 by x019.c's DATA_AT (decomp/s3/x019_crit.h: the record ids, made by tools/decomp/enemy_criticals_gen.py),
 * S1's, S2's and the PD's records and the monster bank's rows by tools/data/monsters.py enemy_criticals, called from
 * tools/decomp/banks_build.py. Off, every byte is the original's. Not in a preset: a mod */
#ifndef OPT_ENEMY_CRITICALS
#define OPT_ENEMY_CRITICALS 0
#endif

/* X013 0x0608443C (x013_spell_hit): Blaze (spell 1) thaws a target's frozen feet (record +0xA9 cleared, message 0x904
 * "'s frozen feet thaw!"). S1 (X013 0x06084644) and S2 (0x06084808) do it for Blaze at every level, on every target
 * the spell hits, whether it goes down or not, with no chance roll; S3 dropped it and has Keppyoudo (68) freeze feet
 * instead (S1/S2's Freeze (2) froze them on terrain 10). No other spell or fire attack thaws. The user's request,
 * 12 Nov 2026. BUGS_AND_FIXES §1 "Blaze no longer thaws frozen feet"; catalog bug-fixes/blaze-thaw.json. Not in any
 * preset or template yet (the user decides) */
#ifndef OPT_FIX_BLAZE_THAW
#define OPT_FIX_BLAZE_THAW 0
#endif

/* X031 0x0604D038 and its twin X033 0x06078874 (x031_growth, an unpromoted class's stat gain): a gain that would pass the
 * cap (HP 999, the others 250) is cut to what is left, cap - cur, as the promoted class's rule (0x0604CEE0) does, so the
 * stat stops at the cap. The original answers the excess, cur + gain - cap, which the level-up adds to the stat: it ends
 * at 2 cur + gain - cap, a sharp drop near the cap or a value over it. Unreachable in S3 (unpromoted classes stop at
 * level 20); it matters for raised growth. BUGS_AND_FIXES §1 "An unpromoted class's stat gain that would pass the
 * cap"; catalog bug-fixes/stat-cap-fix.json (the user, 13 Nov 2026). Definitive, on by default (a bug fix) */
#ifndef OPT_FIX_STAT_CAP
#define OPT_FIX_STAT_CAP 0
#endif

/* S1 X1BTL114 0x0605F554 (battle 14, Barrand North Highlands: Julian leaves the force): his 4 bag items (record +0x30) and
 * 2 worn ones (+0x2C, +0x2E) are put in the depot (x002_depot_add) but stay in his record, so each exists twice. With
 * the option each slot is emptied as its item goes to the depot. BUGS_AND_FIXES §1 "Julian's items are duplicated";
 * catalog bug-fixes/julian-items-duplicated-fix.json (the user, 13 Nov 2026). Scene C: S1's scene builds (scenes.py
 * --disc S1) take it from HYBRID_EXTRA_CFLAGS. Definitive, on by default (a bug fix) */
#ifndef OPT_FIX_JULIAN_ITEMS
#define OPT_FIX_JULIAN_ITEMS 0
#endif

/* S1 X1RINJIN 0x0605E274 (the Duke returns the Elbesem Orb): the hand-over (0x0605EC74: Kahn, else characters 5, 8, 9 in
 * the force) fails when all four bags are full, and the original then shows the Duke's "I'll keep this with your
 * deposits" lines and puts the bound Orb (S1's 0xE5, ITEM_S1_ELBESEM_ORB_BOUND) in the depot, where it doesn't work.
 * With the option Kahn's last bag slot (+0x36) goes to the depot and the hand-over runs again as with a free slot. The
 * user's decision, 12 Nov 2026 ("method 3"). BUGS_AND_FIXES §1 "Elbesem Orb non-functional if Kahn's inventory full";
 * catalog bug-fixes/elbesem-orb-fix.json. Scene C (S1's scene builds take it from HYBRID_EXTRA_CFLAGS). Definitive, on
 * by default (a bug fix) */
#ifndef OPT_FIX_ELBESEM_ORB
#define OPT_FIX_ELBESEM_ORB 0
#endif

/* S1 X1STRI_H 0x0605E224 (the Storich HQ's entry): the Chicken (actor 62, sprite 0x59) is sent off the map while flag
 * 0x45E is clear, but the original does that before a visit with flag 0x390 set starts its cutscene cast (0x0605F9F4),
 * which replaces the room's people with its own and puts the Chicken back, so it shows in the HQ unearned. With the
 * option the cast is started first, then the Chicken hidden, as X1JIN01's and X1OBAJIN's entries order them. The user's
 * decision, 12 Nov 2026 (the Chicken is only there once earned). BUGS_AND_FIXES §1 "Storich HQ chicken appears
 * unearned"; catalog bug-fixes/storich-chicken-fix.json. Scene C. Definitive, on by default (a bug fix) */
#ifndef OPT_FIX_STORICH_CHICKEN
#define OPT_FIX_STORICH_CHICKEN 0
#endif

/* S2 X1BTL229 0x06061668 (battle 69, Aspia Castle Gate; the after-deployment hook): S1's characters who fight as guests
 * (the list in flag bytes 0x280/0x288) have their record's current HP and stats (+0x82..+0x94) set from their base
 * stats by 0x060617A8, with no weapon or accessory, and keep them until their first turn recomputes them. With the
 * option each is recomputed (X002 unit_recalc) right after, so they start the battle with their equipment (the fixed
 * weapon the scene puts on them at battle start, until the Consistent Equipment tweak replaces it, and the accessory).
 * The user, 12 Nov 2026 (question 41b). BUGS_AND_FIXES §1 "Final battle: S1 characters' stats ignore equipment until
 * first turn"; catalog bug-fixes/sc1-character-stats-in-sc2-fix.json. Scene C (S2's scene builds take it from
 * HYBRID_EXTRA_CFLAGS). Definitive, in the presets */
#ifndef OPT_FIX_S1_STATS_IN_S2
#define OPT_FIX_S1_STATS_IN_S2 0
#endif

/* S2 X1SAR_E5 0x0605FBCC (the Saraband arrest, chapter 5): the call that clears the party sends every member of the
 * current group except Medion (0x14), Syntesis (0x16) and Arthur (0x23) to group 3, active or in the reserve. Syntesis
 * is left as he is, so when he was in the reserve (force nibble 10) he stays out of the party. With the option he is made
 * active (2), so he is in the main party, with the Secret Key (item 0xF2, the "Saraband Key" of the item's title) that 0x0605F9BC has put in his bag, from the
 * arrest on. The user, 12 Nov 2026 (question 41d). BUGS_AND_FIXES §1 "Syntesis can be in reserve at the arrest";
 * catalog bug-fixes/sc2-syntesis-with-saraband-key-fix.json. Scene C (S2's scene builds take it from
 * HYBRID_EXTRA_CFLAGS). Definitive, in the presets */
#ifndef OPT_FIX_SYNTESIS_KEY
#define OPT_FIX_SYNTESIS_KEY 0
#endif

/* S2 X1BTL227 (battle 27): the table-2 barrels (slots 33 and 34) and the ruins front's table-4 barrels (slots 33 and 34)
 * carry the same "broken" flags, 0x92D and 0x92E. X012 deploys a barrel dead when its flag is set (0x060752BE), and the
 * battle's header hook sets it for every dead barrel, so breaking one in one table makes its twin in the other vanish
 * once the battle is loaded from a save. With the option the table-4 barrels take flags of their own, 0x927 (slot 33)
 * and 0x918 (slot 34): numbers no S2 scene, table or code uses (the gaps in the barrel block 0x910-0x931). DATA_AT
 * writes the two s16 fields (X1BTL227 0x0606365A and 0x0606368E). The user, 12 Nov 2026 (question 41c). BUGS_AND_FIXES
 * §1 "Battle 27 barrels vanish on reload"; catalog bug-fixes/sc2-battle-27-barrel-fix.json. Scene data. Definitive,
 * in the presets */
#ifndef OPT_FIX_BATTLE27_BARRELS
#define OPT_FIX_BATTLE27_BARRELS 0
#endif

/* Elbesem's Light (a bug fix for photosensitivity): the Elbesem Orb's flash (the *Orb spell, 44, whose effect is EFFECT.BIN block 34,
 * the only spell on it) has its colour offset peak, 0x80 on each lit frame, cut to ELBESEMS_LIGHT_PERCENT of that (20: about 80 %
 * softer, 0x19); which frames are lit is unchanged. Every use of the Orb in every scenario; other flashing effects are left alone for
 * now. The user's decision, 13 Nov 2026; catalog quality-of-life/elbesems-light.json. Lives in an effect block (decomp/s3/effect/e34.c,
 * built by tools/decomp/effects.py with HYBRID_EXTRA_CFLAGS=-DOPT_FIX_ELBESEMS_LIGHT=1): the builder doesn't rebuild effect blocks yet */
#ifndef OPT_FIX_ELBESEMS_LIGHT
#define OPT_FIX_ELBESEMS_LIGHT 0
#endif
#ifndef ELBESEMS_LIGHT_PERCENT
#define ELBESEMS_LIGHT_PERCENT 20
#endif

/* Fire Thaw (a quality-of-life item): a unit with frozen feet (record +0xA9) is thawed, message 0x904 "'s frozen feet thaw!",
 * when any fire spell (spell row element byte 2 == 1: Blaze, Inferno, Fire Breath, Acid Breath, Phoenix, Hell Dragon, Penn;
 * X013 x013_spell_hit) or fire special (a fixed-damage row of 0x06086D18, element 1, that did damage: Heat Wave, After Burner,
 * Dragon Breath, Lord Rush, Giga Wheel, Vortex, Sky Dance, Heavenly Fire, Dragon Snipe; x013_special_status) hits it, always,
 * whether or not Snow Freeze is on. Independent of FIX_BLAZE_THAW (the Blaze-only rule of Scenarios 1 and 2): Blaze is fire,
 * so with both on a Blaze thaws once (one message); Fire Thaw alone also thaws on the other fire hits. The user's decision,
 * 14 Nov 2026; catalog quality-of-life/fire-thaw.json. In the Definitive preset */
#ifndef OPT_FIRE_THAW
#define OPT_FIRE_THAW 0
#endif

/* Snow Freeze (a tweak): a non-flying unit standing on a snow cell gets frozen feet (record +0xA9, move budget 0, the
 * game's own: commands 64, 36 and message 0x8F3 through X013 0x06085D00, the state and duration Keppyoudo gives) when
 * Freeze or any ice damage spell (spell row element byte 2 == 2; Keppyoudo already freezes everything) or an ice special
 * (a fixed-damage special row with element 2) hits it. No chance roll. Snow cells are surface tiles with a snow or ice
 * texture on a battle map (data/snow_textures.csv -> decomp/include/snow_textures.h by tools/decomp/gen_snow.py; S3's
 * PARIN, SNRK00, LEMON, KUNIEI, BTLA8 and REMOTE); weather does not count. X013 x013_spell_hit and x013_special_status.
 * The user's decision, 13 Nov 2026; catalog tweaks/snow-freeze.json. A tweak: in no preset */
#ifndef OPT_SNOW_FREEZE
#define OPT_SNOW_FREEZE 0
#endif

/* Changing Weather (a world item, 4 Dec 2026; weather.h, catalog tweaks/graphics/changing-weather.json): the weather (clear, rain,
 * storm, snow: 70 / 10 / 10 / 10 %) is rolled when a battle is over and the next scene is no battle (X002 x002_main), kept in
 * event flag byte 0x3E, and in an outdoor battle (not on the first-person camera's indoor list) tints the combat scenes' lighting (X014 x014_tint),
 * changes every unit's resistances (storm: fire and ice -15; rain: fire +15, spark and ice -10; X013 x013_wx_resist, the spell
 * and special power formulas), lets snow weather turn on Snow Freeze's check (cells with snow textures only) and starts the
 * combat snowfall on any map in snow. In the all-in-one (16 Dec 2026, snow6: snow_ground.h, SNOW_GROUND) snow weather also loads each
 * outdoor map's snow twin, and Snow Freeze then counts every cell whose texture is at least half snow (SN2 A). (17 Dec 2026, snow7) With
 * the cartridge code block in the build (OPT_CART_CODE: the builder brings it with this item in the Definitive, catalog "cart_in"), X039's
 * and X013's code for it is the block's (weather.h WX_CART). In no preset */
#ifndef OPT_CHANGING_WEATHER
#define OPT_CHANGING_WEATHER 0
#endif

/* Select Weather (12 Dec 2026, the owner's Config sheet: "Manually select the active weather conditions. May require a change of scene for
 * the new weather to take effect."): 0 off, else the weather + 1 (1 clear, 2 rain, 3 storm, 4 snow), set as each battle loads (X002
 * x002_weather) in place of Changing Weather's roll; all that the weather does is Changing Weather's code, which it brings. Catalog
 * tweaks/graphics/select-weather.json */
#ifndef OPT_SELECT_WEATHER
#define OPT_SELECT_WEATHER 0
#endif
#if OPT_SELECT_WEATHER && !OPT_CHANGING_WEATHER
#undef OPT_CHANGING_WEATHER
#define OPT_CHANGING_WEATHER 1
#endif

/* Polygon Defeat (a graphics tweak, 6 Dec 2026, the owner's GT1; the builder's Death Fade, 12 Dec 2026: polygon_defeat.h, catalog
 * features/quality-of-life/death-fade.json): a defeated model in a combat scene breaks into its parts at the killing blow, as Jubei's
 * Instant Kill breaks its target (EFFECT.BIN block 17), in place of its fall and vanishing (X014 x014_fall_start, x014_hit,
 * x014_fall_step, x014_pd_*). 1 the enemies' models, 2 everyone's, 3 everyone's and only when the blow leaves the HP at half the
 * maximum or more below 0 (Overkill). In no preset */
#ifndef OPT_POLYGON_DEFEAT
#define OPT_POLYGON_DEFEAT 0
#endif

/* Extended monster list (the Extension, docs/WIDE_MONSTER_IDS.md): monster ids past 255 (the user's size: 1024). The unit
 * record's free halfword +0x72 holds the monster's base type id and +0x78 stays the legacy id every class rule, special
 * case and scene compare reads; the stats rows, names, looks, sounds, portraits and categories are read by type through a
 * per-battle bank. Phase 1 (14 Nov 2026) is the header and its accessors only (registry_monsters.h: MON_ID, MON_LEGACY,
 * MON_WIDE, MON_COUNT): with the switch off every accessor is `r[0x78]`, the build byte-identical. Phase 4 (15 Nov 2026): the
 * stats rows are a per-battle bank (registry_monsters.h, tools/data/monsters.py bank): X012's battle deployment loads the
 * battle's slot of the bank file (MON_BANK_FILE) over X019's rows and x012_monster_init reads the row, the base type id and
 * the legacy byte from it; the Kraken Slow data patches move into the bank (x019.c leaves them out with this switch on).
 * An Extension: in no preset */
#ifndef OPT_WIDE_MONSTER_IDS
#define OPT_WIDE_MONSTER_IDS 0
#endif

/* Wide ids on the PC (docs/WIDE_IDS.md; decomp/include/wide_ids.h has the accessors and the sidecar addresses): one switch
 * per id kind, each widening that kind's id past the Saturn's width where the layout allows (16 bits, 0xFFFF the end mark;
 * characters 1,024). A PC-only capacity change: every one stays 0 on the Saturn, and with any of them 1 the build refuses
 * to compile without PLATFORM_PC (the #error below). Phase 0 (30 Nov 2026) is the switches and the header only: no site
 * is converted yet, so on or off nothing changes. Extensions of SF3PC: in no preset, no catalog item */
#ifndef OPT_WIDE_ITEMS
#define OPT_WIDE_ITEMS 0        /* items: the 9-bit word, the depot and deals nibbles */
#endif
#ifndef OPT_WIDE_SPELLS
#define OPT_WIDE_SPELLS 0       /* spells: the byte slots, text code 0x7F */
#endif
#ifndef OPT_WIDE_CLASSES
#define OPT_WIDE_CLASSES 0      /* classes: the byte at record +0x78, tiers from a table */
#endif
#ifndef OPT_WIDE_CHARS
#define OPT_WIDE_CHARS 0        /* characters: 1,024 (the Saturn's 60, engine maximum 126) */
#endif
#ifndef OPT_WIDE_BATTLES
#define OPT_WIDE_BATTLES 0      /* battles: `id & 0x7F`, the won flags and rounds table */
#endif
#ifndef OPT_WIDE_FACES
#define OPT_WIDE_FACES 0        /* faces and portraits: the 300-row face table, the 0x80 monster slot flag */
#endif
#ifndef OPT_WIDE_SHOPS
#define OPT_WIDE_SHOPS 0        /* shops: X023's 41 lists */
#endif
#ifndef PLATFORM_PC
#if OPT_WIDE_ITEMS || OPT_WIDE_SPELLS || OPT_WIDE_CLASSES || OPT_WIDE_CHARS || OPT_WIDE_BATTLES || OPT_WIDE_FACES || OPT_WIDE_SHOPS
#error "OPT_WIDE_ITEMS/SPELLS/CLASSES/CHARS/BATTLES/FACES/SHOPS are PC-only (PLATFORM_PC): the Saturn build keeps the original widths"
#endif
#endif

/* The 14 engine bug fixes of 14 Nov 2026 (the user's decision on the bug sheet: Core bug fixes, on in every template but
 * Base; docs/BUGS_AND_FIXES.md, Work/analysis/bug_fix_assessment.md for the sites and why). Each is a few tokens in an
 * engine module (decomp/s3), switch off byte-identical, in the presets other than base. Catalog core/bug-fixes/<item>.json. */

/* X014 0x06094A10 (x014_model_step, case 4): a model's texture total above 0x1C000 bytes was copied in two parts, the
 * second from the start of the unpacked buffer (0x290000) instead of from 0x290000 + 0x1C000. Catalog model-texture-copy-fix */
#ifndef OPT_FIX_MODEL_TEXTURE_COPY
#define OPT_FIX_MODEL_TEXTURE_COPY 0
#endif

/* X014 0x06090630 (x014_horizon): the screen point of the horizon is left unwritten by 0x0600C9F4 when it lies behind
 * the near plane (a battle scene's first frame, the camera not yet set), and the original reads its stack leftovers into
 * the line-scroll table. With the option the point is 0, 0 first: a defined value (the first frame differs from the
 * original's arbitrary one). Catalog horizon-scroll-fix */
#ifndef OPT_FIX_HORIZON_SCROLL
#define OPT_FIX_HORIZON_SCROLL 0
#endif

/* (28 Nov 2026) No C: a build step (tools/decomp/banks_build.py `map_anims`, tools/port/mpd_anims.py widen_anims). The map files
 * of Scenarios 1 and 2 keep their texture animation table (header word 6: water, fountains, flames) in 16-bit words;
 * S3's X006 (x006_texanim_init 0x06044688, x006_texanim_frame 0x0604473C), which both scenarios run on, reads 32-bit
 * words, so all 221 ported maps had no animation at all (the fountain of Central Saraband stood still). With the option
 * the table is written in 32-bit words in the header area's free space and the header's word 6 points at it. Catalog
 * map-animations-fix (Core > Port fixes). BUILD_STEP_SWITCHES (tools/builder/catalog.py) */
#ifndef OPT_FIX_MAP_ANIMS
#define OPT_FIX_MAP_ANIMS 0
#endif

/* (1 Dec 2026, core-pd) No C: build steps (tools/data/pd_art.py; banks_build.py `pd_art_files`, tools/builder/recipes.py `pd_art_step`);
 * the files and table words come from the player's own Scenario 3 and Premium Disc images when the build runs. Off: the files are the disc's.
 * PD_PORTRAITS: S3's dialogue faces (KAOnnn.DAT, one block per tier) that the Premium Disc draws otherwise take the PD's blocks, in S3's own
 * slots, and get the status (FACE64A-D) and menu (FACE32A-D) versions made from them. Catalog bug-fixes/tp-pd-portraits.
 * FIX_SPRITES: Rogan's sprite sets (CBP41, CBF41) register under his own id 41, not 0x36, and Dantares' final-tier field sheets (CBF01 sheets 4, 5)
 * are the PD's. Catalog bug-fixes/tp-dantares-paladin-sprite-fix.
 * JANE_PD_DATA: Jane keeps her Premium Disc support type 3, element row 75, combat model pack row and sprites: in the Premium Disc Standalone it is
 * the PD's own data (tools/decomp/pd_base.py: the made X013, X014, X007, X022, X008 and the disc's files; the checks of `make`); a marker, no step
 * of its own. Catalog unification/jane-pd-data. BUILD_STEP_SWITCHES (tools/builder/catalog.py) */
#ifndef OPT_PD_PORTRAITS
#define OPT_PD_PORTRAITS 0
#endif
#ifndef OPT_FIX_SPRITES
#define OPT_FIX_SPRITES 0
#endif
#ifndef OPT_JANE_PD_DATA
#define OPT_JANE_PD_DATA 0
#endif

/* X003 0x060379D8 (x003_task): text code 14 (a position) read x twice and left y (rec[2]); with the option the second
 * value is y. No shipped message uses it. Catalog text-code-14-fix */
#ifndef OPT_FIX_TEXT_CODE_14
#define OPT_FIX_TEXT_CODE_14 0
#endif

/* X003 0x060379D8 (x003_task): a stream that waits (its window opening or closing, or the speed-0 half frames) made the
 * loop `continue` without moving to the next record, so the streams after it waited too; with the option it goes on to
 * the next record. Differs only with two or three streams typing at once. Catalog text-streams-wait-fix */
#ifndef OPT_FIX_TEXT_STREAMS_WAIT
#define OPT_FIX_TEXT_STREAMS_WAIT 0
#endif

/* X003 0x06038E80 (x003_outline): the top row of a glyph looked at p[-17], 17 bytes before the glyph's pixel buffer
 * (the stack), and drew an outline pixel by what was there; with the option the top row skips that test. Catalog
 * glyph-outline-fix */
#ifndef OPT_FIX_GLYPH_OUTLINE
#define OPT_FIX_GLYPH_OUTLINE 0
#endif

/* X008 0x060586B0 (x008_item_equip, use of a worn item): the use event was looked up with `slot` (-1 until a carried
 * item was picked) instead of the worn item's `k`; with the option it is k, as the call after it. Catalog
 * equip-use-item-fix */
#ifndef OPT_FIX_EQUIP_USE_ITEM
#define OPT_FIX_EQUIP_USE_ITEM 0
#endif

/* X008 0x060586B0 (same branch): the event ran with the message speed 3 the menu sets (GS[0xFC] = GS[0xFC]); with the
 * option the player's saved speed, as the carried-item path does. Catalog equip-use-speed-fix */
#ifndef OPT_FIX_EQUIP_USE_SPEED
#define OPT_FIX_EQUIP_USE_SPEED 0
#endif

/* X005 0x0603D4A4 (x005_sheet_unload_vram): the directory slot freed was the first entry's each time round the loop;
 * with the option each entry's own. Catalog sprite-unload-slot-fix */
#ifndef OPT_FIX_SPRITE_UNLOAD_SLOT
#define OPT_FIX_SPRITE_UNLOAD_SLOT 0
#endif

/* X005 0x0603CCCC (x005_instance_draw): a sprite instance's VDP1 command keeps the texture address and size its first
 * sprite was given (x005_instance_new); export 7 (x005_obj_set_sprite) to a sprite of another size lays the frames out
 * in a new texture slot (1ST 0x06013A80 frees the old one and takes the first free run that is big enough), whose
 * address the original drops: the command goes on drawing the freed place at the old size. On the original S1 disc
 * Edmund's fall in battle 15 (X1BTL115 f_0605ED78: 0x12E, 40 x 40, to 0x138, 48 x 40) shows his last standing frame
 * instead of the fall's 12 frames; with sprite portraits the speaker's portrait takes the freed place and the command
 * draws its 8-bit pixels as 15-bit colour (the owner's report of 21 Dec 2026, R8). With the option each compressed
 * frame's upload puts the slot's address and the instance's size into the command. Catalog sprite-resize-fix */
#ifndef OPT_FIX_SPRITE_RESIZE
#define OPT_FIX_SPRITE_RESIZE 0
#endif

/* X006 0x06047EF8 (x006_quads_build): a raised tile with a flip bit wrote its flags at QUAD_ATTRS + cell * 48 + 10, far
 * past the table, and was drawn unflipped; with the option at quad n's attributes, so it is drawn flipped (S3's LEMON
 * and BARRIE hold such tiles). Catalog raised-tile-flips-fix */
#ifndef OPT_FIX_RAISED_TILE_FLIPS
#define OPT_FIX_RAISED_TILE_FLIPS 0
#endif

/* X022 0x06071610, 0x06072764, 0x06072A44, 0x06072B94 (actor_set_pos, obj_place, sobj_place, obj_place_xz): a teleport
 * cleared the move target's +60 twice and kept +68 (z); with the option +68 is cleared, so a wait on that actor does not
 * run out its time. Catalog teleport-move-target-fix */
#ifndef OPT_FIX_TELEPORT_MOVE_TARGET
#define OPT_FIX_TELEPORT_MOVE_TARGET 0
#endif

/* X022 0x06071B80 (x022_actor_tint): a 33rd tinted actor wrote past the 32-entry table; with the option the call
 * prints "full" and returns. Catalog actor-tint-fix */
#ifndef OPT_FIX_ACTOR_TINT
#define OPT_FIX_ACTOR_TINT 0
#endif

/* X032 0x0608ACDC (x032_fm_members): the save list's fifth column took the class tier from members 5 and 9 (m[j * 4 + 4])
 * for the 13th and 14th members' faces; with the option from their own (m[12 + j]). Catalog save-list-faces-fix */
#ifndef OPT_FIX_SAVE_LIST_FACES
#define OPT_FIX_SAVE_LIST_FACES 0
#endif

/* X032 0x06088544 (x032_list; the PD's x032.c the same): the file list asked the backup library's directory read for 99
 * entries of 36 bytes, but only 720 bytes follow DIR (0x06096BBC; the PD's 0x06096C6C) before NEW_NAME, FM_RECS and the
 * chapter sector, so a device with more than 20 matching files wrote over them (and over FM_FORCE / FACES from about 90);
 * the library returns minus the count when the table is short, and the loop then read every counted entry, past the
 * table. With the option the read asks for 20 (the room there is) and the loop takes 20 at most. Catalog save-dir-room-fix */
#ifndef OPT_FIX_SAVE_DIR_ROOM
#define OPT_FIX_SAVE_DIR_ROOM 0
#endif

/* The carried item counts of an imported game (the original's, found 23 Nov 2026; S2's X1DREAM 0x0605F84C, S3's and the
 * PD's X1DREAM 0x06060584): the routine takes the two tables (X002's words 0x0602A390 and 0x0602A39C: the depot and
 * the deals, a byte per item id in an S1 or S2 save) at byte 0 for item 1 and advances both one byte per item to id
 * 254, so item k took byte k - 1: every carried count landed on the next item id (flags of the carry table's items
 * and the sale's gold from the wrong items). With the option the tables start at byte 1, so item k reads byte k (ids
 * 1-254, as the original's loop); byte 0 (item 0, unused) is still cleared. Catalog carry-item-shift-fix */
#ifndef OPT_FIX_CARRY_ITEM_SHIFT
#define OPT_FIX_CARRY_ITEM_SHIFT 0
#endif
/* Gabriel's room's picture (S3's X1DREAM, the room every campaign starts in; the owner, 13 Dec 2026: "3 black dots on one of
 * the books ..."): RBG0, a 512 x 256 8-bit bitmap in palette 4, whose artwork uses colour code 0 as a colour (palette 4's entry
 * 0, 0x0448, the dark brown round it) at 64 dots (the disc's lower right edge, a book at the far left, the floor at Gabriel's
 * staff); the scene sets every layer's code 0 transparent (SGL 0x0600CD5C(0): BGON's high byte), so they show the black back
 * screen, on the Saturn too (Beetle). With the option the byte is 0x10: RBG0's code 0 drawn in its palette colour (the room's
 * other layers as before), set back to 0 at the scene's exits once the screen is black (the picture after the ending,
 * JIJIJANE.DAT, already gets 0 from the scene's own call). Catalog dream-room-dots-fix */
#ifndef OPT_FIX_DREAM_ROOM_DOTS
#define OPT_FIX_DREAM_ROOM_DOTS 0
#endif
/* The "Press Start" title's picture (the owner, R5 P27: "there's a purple line down the left side"): X002 0x0602D1D0
 * (x002_opening, export 71) loads file 0x191, S3's LOGO.SPR (320 x 224 dots of 16-bit RGB, 143,360 bytes), to VDP1 memory
 * 0x25C30000 (a row 640 bytes), which X002's command list 0x060303E0 draws as one sprite over the whole screen. The picture's
 * column 0 is a pale mauve on all 224 rows (its own data: about 2.8 times its neighbour's red), so it shows as a one-dot line
 * on the Saturn too (in a CRT's overscan) and plainly on the PC. (15 Dec 2026) A build step (tools/disc/title_logo.py;
 * banks_build.py `title_logo_root`, decomp_image.py --title-column from tools/builder/recipes.py s3_base_run) writes the
 * image's S3 LOGO.SPR with each row's dot 0 as dot 1, from the player's own file when the build runs (nothing of the picture
 * is in the repository), and the all-in-one's Campaign select makes its Scenario 3 banner from that copy. S1's and S2's own
 * LOGO.SPR (their Standalones' own titles) have no such column and stay as they are. (15 Dec 2026, tcol7) The C as well:
 * a second line, the original's own (on its disc too, dark blue): x002_opening's clear of VDP2 RAM 0x25E40000-0x25E5FFFF
 * zeroes NBG1's line window table (W0, LWTA0, 0x25E57C00; NBG1, the menu panel's layer at priority 4 over the picture's
 * 2, shows only inside W0), so every line's span is [0,0], one dot at column 0, which shows the panel's edge once the
 * title scene X1OPMOV's x003_text_graphics_load has filled NBG1. With the switch S3's X1OPMOV (decomp/s3/scenes/
 * x1opmov.c, f_0605E194) writes X003's "no window" span (0x02F00000, x003_task2's) to the table's 240 lines right before
 * that call (+20 bytes in the scene; not in x002_opening, where it would cost X002 24 of its few spare bytes in the
 * Definitive build; OPT(): the PC too). The build step stays (the picture's own column): BUILD_DATA_SWITCHES (tools/
 * builder/catalog.py). (16 Dec 2026, tdot) The Standalones' own titles the same (the same opening clear, the same NBG1
 * load): S1's X1OPMOV (decomp/s1/scenes/x1opmov.c, f_0605E1A4), S2's X1OPMOV (decomp/s2/scenes/x1opmov.c, f_0605E194) and
 * the PD's Mode Select X1OPPREM (decomp/pd/scenes/x1opprem.c, f_0605E1F0; the PD has no title) write the same span right
 * before their x003_text_graphics_load call; the item applies to S1, S2, S3 and the PD. Catalog title-column-fix */
#ifndef OPT_FIX_TITLE_COLUMN
#define OPT_FIX_TITLE_COLUMN 0
#endif

/* The unified Definitive save (docs/SAVE_FORMAT.md section 11; decomp/include/save_unified.h; the user, 23 Nov 2026, rounds
 * 21-23): every Definitive save in one layout, each scenario keeping its word, compacted: S3's first 0x35D8 bytes, each
 * character's kept and battle bytes and sex but +0x19-+0x23 (83 of 176), a mark and the heroes' names; 18,852 bytes; names by game (SF3DEF<n>_nn) and the scenarios' own words in the Standalones (stage c). X002 0x0602B1D4
 * (x002_save_data) takes S3's layout for 0xF31x and 0xF32x too; X032 (S3's and the PD's) packs after X002's save
 * (su_save, a HELPER), unpacks and rebuilds the left-out bytes on load (su_load), lists the file's leader and members
 * from it, writes it at its size. An original S1 or S2 file of its word's size is widened into S3's layout before X002
 * reads it (stage c, 23 Nov 2026: su_load -> su_prepare -> su_widen, X039; X032 lists it from its own +0x23F8); one of
 * another size is refused (su_refused: SF3X's compressed saves). Catalog unified-save (SAVE_FORMAT 11.7 stages b-i) */
#ifndef OPT_SAVE_UNIFIED
#define OPT_SAVE_UNIFIED 0
#endif

/* The Storage Extension (the user, 23 Nov 2026: "we might as well add an Extension for Storage ... Certain mods which
 * affect those 'removed' areas of character storage would necessitate bringing them back"; then "We need to spit out
 * resistances, and elemental damage bonuses, and weapon type also"; SAVE_FORMAT.md 11, stage h): with OPT_SAVE_UNIFIED,
 * a field group the unified save leaves out and rebuilds, kept in the save for every character instead (save_unified.h
 * SU_KEEP, the storage block), one switch a group. Catalog storage-extension: on by content, each group by the chosen
 * mods that change it (their "keeps_fields") */
#ifndef OPT_SAVE_KEEP_NAMES          /* 1: the non-heroes' names +0x00-+0x0E (15 bytes a character, 57 characters) */
#define OPT_SAVE_KEEP_NAMES 0
#endif
#ifndef OPT_SAVE_KEEP_SPECIALS          /* 2: the specials +0x38-+0x43 (12) */
#define OPT_SAVE_KEEP_SPECIALS 0
#endif
#ifndef OPT_SAVE_KEEP_TURNS_REGEN          /* 4: turns, HP and MP regeneration +0x19-+0x1B (3) */
#define OPT_SAVE_KEEP_TURNS_REGEN 0
#endif
#ifndef OPT_SAVE_KEEP_RESISTANCES          /* 8: the 8 resistances +0x1C-+0x23 (8) */
#define OPT_SAVE_KEEP_RESISTANCES 0
#endif
#ifndef OPT_SAVE_KEEP_ELEMENT          /* 16: the elemental damage bonus, the element row +0x50 (1) */
#define OPT_SAVE_KEEP_ELEMENT 0
#endif
#ifndef OPT_SAVE_KEEP_WEAPON_TYPES          /* 32: the weapon types +0x5A-+0x5D (4) */
#define OPT_SAVE_KEEP_WEAPON_TYPES 0
#endif
#ifndef OPT_SAVE_KEEP_ACCESSORY_TYPES          /* 64: the accessory types +0x5E-+0x61 (4) */
#define OPT_SAVE_KEEP_ACCESSORY_TYPES 0
#endif
#ifndef OPT_SAVE_KEEP_CLASS_REST          /* 128: the rest of the class row's block: slow % and boost % +0x4E-+0x4F, movement type, AI class, weight and slots +0x51-+0x59 (11) */
#define OPT_SAVE_KEEP_CLASS_REST 0
#endif

/* X008 0x0605A1F0 (x008_list_cursor) and its copies X023 0x06078AB0, X024 0x0028C32C, X027 0x06078A98: the four-icon
 * cursor reset the icon records by the cursor's k, not the loop's i (the icon under the cursor three times, the others
 * never); with the option each other icon. No caller on the discs. Catalog four-icon-cursor-fix */
#ifndef OPT_FIX_FOUR_ICON_CURSOR
#define OPT_FIX_FOUR_ICON_CURSOR 0
#endif
/* X023 0x0607BC80 (x023_item_info) and its copy in X027 (the blacksmith's item info): the price line draws the label at x 70,
 * an 8-character number field at x 72 (blanks in front: 5 dots each in the font, digits 8) and "G" at 0x90; the English
 * label "PRICE" ends at x 104, so a price of three digits or more ran into it (a five-digit one from x 87). With the option the
 * field is 6 characters at x 99 (prices are 16-bit: five digits at most, after the sign's blank), its digits run 104-144, up to
 * the "G" as before. Two immediates: no code grows. (13 Dec 2026, the owner: Saraband's deals' prices overlapped "Price".)
 * Catalog price-field-fix */
#ifndef OPT_FIX_PRICE_FIELD
#define OPT_FIX_PRICE_FIELD 0
#endif
/* X012 0x06072EA0 (x012_hurt_first): a heal's target list puts the wounded first, lowest HP first, by the HP left as a
 * number, so a unit with 20 of 100 HP comes after one with 15 of 20. With the option the force's members (ids below 0x80)
 * are ordered by the part of their max HP left (thousandths, 1ST's divide); monsters' heals keep the number, so the
 * enemies' healers choose as on the discs. Only with S3's targeting (Smart Target On, the default; Off has no ordering).
 * (13 Dec 2026, the owner playing R4: "Heal targets the lowest HP as a number ... it should pick by percentage.")
 * Catalog heal-target-percent-fix */
#ifndef OPT_FIX_HEAL_TARGET_PERCENT
#define OPT_FIX_HEAL_TARGET_PERCENT 0
#endif
/* X003 x003_expand (0x060398B4) and x003_msg_window (0x06039E04): a character's name heading (the scripts' own "{name}:", style
 * reset, line feed; R4 231) left out once that character's heading has been shown in the playthrough (13 Dec 2026, the owner:
 * "Keep only the chronologically first"). Marks: flags 0xD80-0xDFF, in the save (a coded name by unit id, a written-out one by
 * intro_once_names.h, tools/text/gen_intro_once.py); with the scenario banks a mark counts in any bank (the layer's per-bank
 * copies read by X003; no layer change). decomp/include/intro_once.h. Catalog intro-once (planned until built and checked in a
 * run) */
#ifndef OPT_INTRO_ONCE
#define OPT_INTRO_ONCE 0
#endif

/* DOUBLE_PRESS_SELECT (the owner, 13 Dec 2026: "when a user is on a 4-part menu (eg shop, priest, hq, etc), pressing the same direction twice
 * within a short window will select that menu option"; window "1/3 is good", scope "yes, all 4-part menus"): in the four-icon menus' icon
 * pick (mode 0; not the spell level picker) a fresh press of a direction (1ST's pad edge word 0x060214B0, so holding never selects) that is
 * the same direction as the previous fresh press, within 20 V-blanks (one third of a second; 1ST's V-blank count 0x060214CC) of it, while
 * the cursor is on that icon, confirms as the confirm button does (sound 0x201, the icon returned). The first press moves the cursor as
 * before. The menu loops: X021 x021_icon_menu (the town menus), X011 x011_icon_menu (the battle menus), X032 x032_menu_run (the save and
 * file menus; S3's and the Premium Disc's). double_press.h; docs/ENGINE_NOTES.md "The icon menu". Off, the four modules are byte-identical.
 * Catalog tweaks/ease-of-use/double-press-select */
#ifndef OPT_DOUBLE_PRESS_SELECT
#define OPT_DOUBLE_PRESS_SELECT 0
#endif

/* X045 0x060A01B0 (x045_model_208D): a combat voice's second number (the scene hold) was read from the next clip's row
 * for the "other poses" case (models 0x208D and 0x208F: Dark Priest, +5 and +17 frames of hold); with the option from
 * its own row. Catalog voice-timing-fix */
#ifndef OPT_FIX_VOICE_TIMING
#define OPT_FIX_VOICE_TIMING 0
#endif

/* The Premium Disc's fixes of 14 Nov 2026 (the user's decision on the bug sheet: the PD's own fix as a Core bug fix,
 * on in every template but Base; each copies what the PD's module does, found by the S3-against-PD function diff,
 * docs/pd_changes/battle.md, Work/analysis/x013_s3_vs_pd.md). Engine modules X002, X007, X013 (decomp/s3); switch
 * off byte-identical. Catalog core/bug-fixes/pd-*.json. */

/* X007 0x0605A1D0 (x007_battle): after the stage is set up (overlay 62, 63) the read queue is waited out (1ST
 * 0x060120D8, as the PD's 0x0605A1AA) before the battle's files are queued: the original starts the battle while the
 * sprite preload's reads are still running. Catalog pd-battle-start-queue */
#ifndef OPT_FIX_BATTLE_START_QUEUE
#define OPT_FIX_BATTLE_START_QUEUE 0
#endif

/* X007 0x0605A1D0 (x007_battle): the turn list's stack buffer 128 halfwords, not 78 (the PD's frame 0x108): the force
 * list (up to 60) + the units in enemy slots (up to 60) + the end mark overran it. Catalog pd-turn-list-overflow */
#ifndef OPT_FIX_TURN_LIST_SIZE
#define OPT_FIX_TURN_LIST_SIZE 0
#endif

/* X007 0x0605A1D0 (x007_battle, the action menu cancelled into map-cursor mode): the unit's sprite is restored (0x06054E14,
 * then X005's animation 1 on its object) before the cursor mode and its sheet loaded again (0x06054CE0) after it,
 * as the PD does; the original leaves the last hovered unit's face in the HUD. Catalog pd-hud-face-cursor */
#ifndef OPT_FIX_HUD_FACE_CURSOR
#define OPT_FIX_HUD_FACE_CURSOR 0
#endif

/* X002 0x0602A958 (x002_side0_monsters, export 81, the unit list of command 0x61): a unit with no HP left (+0x82 not
 * above 0) is skipped, as the PD does; the original lists dead allied guests. Catalog pd-dead-guests-list */
#ifndef OPT_FIX_DEAD_GUESTS_LIST
#define OPT_FIX_DEAD_GUESTS_LIST 0
#endif

/* X002 0x0602BC84 (x002_can_equip, export 42; every equip, give-and-equip, shop and equip-picker test calls it): a character
 * (id 0-59) may equip only the one weapon type the build's seed draws for them out of their own (record +0x5A-0x5D); 0 off,
 * else the seed (1 - 2147483647, the catalog's valued switch SINGLE_WEAPON from the item's "seed" setting). A function, not
 * save data (the user, 12 Nov 2026). The draw is decomp/include/single_weapon.h's; the Saturn build runs it in X039 (x039_single_refuses, 0x060C0510), X002 has no room (4 Dec 2026). Catalog single-weapon */
#ifndef OPT_SINGLE_WEAPON
#define OPT_SINGLE_WEAPON 0
#endif

/* X027 0x0607B608 (x027_blacksmith, the one export the blacksmith rooms call) with the dead picker's slots (x027_icons4_*, x027_pick, x027_icons_row,
 * x027_price_digits, x027_deals_list, x027_list: stubs) holding the new x027_bs_* helpers: the Blacksmith mod (the user's spec, 27 Nov 2026; built
 * 4 Dec 2026, phase 1). The talk opens an icon menu (the shop's X021 menu and images) of Craft (the old order flow), Reforge (a crafted weapon is
 * the material: the crafting price + 1/4 of the material's purchase price), Request (a craftable item the member can equip, bought at once for its
 * purchase price + 1/2 of its material's) and Temper (the owner's round 88 BS5 shortcut, 4 Dec 2026: a weapon S3's shops sell, attack rank 1-3,
 * for 3/4 of its purchase price: blacksmith.h's mark, item word bit 12, makes X002's recompute take it one attack rank up;
 * X002's unused rank-S row of the attack bonus becomes {0, 6, 12, 21}; every screen that draws an item icon from its word lays the Confuse spell
 * icon's sparkle over a tempered one's (1ST's HELPER s1st_bs_sparkle 0x06018DB0, round 93 BS16; names in the default colour), in gold (round 85 XI5); X023's repair keeps
 * the mark; X014's and X044's metal tests mask the kind). The labels are the shared lines
 * data/text/shared_lines.csv puts at ids 0x81D-0x820 of every text bank. S3's blacksmith scenes only; S1 and S2 keep their own forge code. Catalog blacksmith */
#ifndef OPT_BLACKSMITH
#define OPT_BLACKSMITH 0
#endif

/* 1ST 0x060146C4 (s1st_debug_mark, called by X013, X014, X027, X044, X046 and X048): the debug text layer's clear (a
 * fill of VDP2 0x25E58000 with the zero word at 0x06021974) covers 32 rows (0x1000 bytes), as the Premium Disc's 0x06014698
 * does, not 28 (0xE00): the layer's last four rows are cleared too. Catalog pd-text-layer-rows */
#ifndef OPT_FIX_TEXT_LAYER_ROWS
#define OPT_FIX_TEXT_LAYER_ROWS 0
#endif

/* X013 0x0608030C (x013_snapshot): a party unit's record +0x9A (the barrier / status modifier byte) is cleared at
 * every snapshot and takes no boss rule, as the PD does (units with an id up to 127); the original never resets it.
 * Catalog pd-party-status-nibbles */
#ifndef OPT_FIX_PARTY_STATUS_NIBBLES
#define OPT_FIX_PARTY_STATUS_NIBBLES 0
#endif

/* X013 0x060810B8 (x013_poison_tick): the poison damage goes through X002's hp_add (export 55, kept within 0..max),
 * as the PD's does; the original subtracts directly and HP can go below 0. Catalog pd-poison-below-zero */
#ifndef OPT_FIX_POISON_FLOOR
#define OPT_FIX_POISON_FLOOR 0
#endif

/* The 68000 sound driver's bug fixes of 14 Nov 2026 (decomp/drv68k, C; the user's decision on the bug sheet: Core bug
 * fixes, on in every template but Base). The driver reaches a disc only through tools/drv68k/build_driver.py (a build
 * with any of these on uses the C-built driver; with all off the disc keeps its own). Driver 2.2.0: S2, S3, the PD.
 * Catalog core/bug-fixes/snd-*-fix.json. Switch off: the driver build is byte-identical. */

/* drv68k lv3.c cmd_10 (0x1ECC, command 10): the fifth switch read its byte through the A0 that the mixer-level load
 * (0x1802) leaves past its table (the byte after the 16 levels, 0x888E); with the option the returned A0 is dropped
 * (bugs snd-command-10 and snd-mixer-a0). The shipped sends leave it the same. Catalog snd-command-10-fix */
#ifndef OPT_FIX_SND_COMMAND_10
#define OPT_FIX_SND_COMMAND_10 0
#endif

/* drv68k lv0_a.c pending_event_add (0x5014): the SR is saved before it masks interrupts (0x2700) and restored on both
 * returns, not left masked for the rest of the tick. Catalog snd-event-irq-fix */
#ifndef OPT_FIX_SND_EVENT_IRQ
#define OPT_FIX_SND_EVENT_IRQ 0
#endif

/* drv68k lv3.c cmd_06 (0x1DE4, command 06): the channel records are reset from the work area (0x7000), not from the
 * 0x9C00 that 0x1FD4 leaves in A6 (the stack page was cleared). No sender on the discs. Catalog snd-command-06-fix */
#ifndef OPT_FIX_SND_COMMAND_06
#define OPT_FIX_SND_COMMAND_06 0
#endif

/* drv68k lv3.c midi_note_on (0x3086): the 33rd layer matching a key is refused before it is stored (the original
 * stored it past the 32-entry list, then checked). No tone has more than 5. Catalog snd-33rd-layer-fix */
#ifndef OPT_FIX_SND_33RD_LAYER
#define OPT_FIX_SND_33RD_LAYER 0
#endif

/* drv68k lv3.c midi_pan (0x2D72): the player is read before the slot loop on every path (the mono and override
 * paths compared against the channel record's offset). Catalog snd-pan-controller-fix */
#ifndef OPT_FIX_SND_PAN_CONTROLLER
#define OPT_FIX_SND_PAN_CONTROLLER 0
#endif

/* drv68k lv3.c midi_hold_pedal (0x2DFA, controller 64): at pedal-up the slots are matched against the player, not
 * against D6 (which the loop overwrote with each slot's +0x34 byte), so every held note of the channel is released, not
 * the first. AUDIBLE: Dragon Graveyard (C34.SEQ song 1, channel 6). Catalog snd-hold-pedal-fix */
#ifndef OPT_FIX_SND_HOLD_PEDAL
#define OPT_FIX_SND_HOLD_PEDAL 0
#endif

/* drv68k lv3.c midi_note_on (0x3086) and midi_note_off (0x37A8): a new note takes the free slot released longest ago,
 * not the lowest-numbered free slot (which is usually one released a moment ago, so its release tail was cut: the clicks
 * of songs 0x26 and 0x31 and most busy songs). Note-off stamps the slot's +0x3E with the note counter. Which slots are
 * free and the priority order without a free slot are unchanged. AUDIBLE. Catalog snd-slot-lru-fix */
#ifndef OPT_FIX_SND_SLOT_LRU
#define OPT_FIX_SND_SLOT_LRU 0
#endif

/* 1ST 0x060128E8 (s1st_sound): the window sound (effect 0x203, which X003 queues as each window opens and closes,
 * x003_window_open_se 0x06036FBC / x003_window_close_se 0x06037324) is not queued again while one is already waiting in the
 * effect queue (the 8-entry ring 0x060238A0, read 0x06023878, write 0x0602387C; the pump 0x0601293C starts one entry on
 * every odd frame). Leaving a status page closes 6 windows and reopens 6: 12 window sounds, of which the original played 4,
 * 33 ms apart (the reopening's 6 overran the ring and were lost with the 2 still waiting), each restarting the sample: the
 * owner's R5 P18, "the sound repeats a few times". Other ids queue as before (the narrowest rule: a burst of the same effect
 * is the window code's alone; elsewhere a repeat may be meant). Catalog window-sound-repeat-fix */
#ifndef OPT_FIX_WINDOW_SOUND_REPEAT
#define OPT_FIX_WINDOW_SOUND_REPEAT 0
#endif

/* The 15 Nov 2026 batch of Core bug fixes (the user's decisions on the bug sheet and the 14 Nov answers; docs/BUGS_AND_FIXES.md;
 * each a few tokens in an engine module, default off, in the Definitive preset, off byte-identical). */

/* A monster that falls on its own turn to a counter drops its item, and the Ruins of the Wise gift reaches a character
 * (the user's rule, 14 Nov: the last attacker; their bag full -> the force leader; the leader's full -> HQ). X013
 * 0x0608009C (x013_ko): after a counter kill a tag entry (0x7F00 + the counter's character) goes into the drop list and the
 * item roll is made for that character (+0x96 test, drop-rate support) as for any kill; X007 0x0605BF1C
 * (x007_items_receive): the list's items go to the tagged character, then the leader, then HQ; X022 0x06070B14
 * (x022_give_item_to, the gift's only caller): a non-character receiver (the dead boss, a beast) becomes the tagged character,
 * else the leader, and a full bag falls to the leader. The game keeps no record of who last damaged a monster
 * (record +0xAF is the last hitter of party units only), so a boss that falls on its own turn with no counter (poison)
 * sends the gift to the leader. Catalog fix-counter-item-loss, tp-ruins-of-the-wise-reward-fix */
#ifndef OPT_FIX_COUNTER_ITEMS
#define OPT_FIX_COUNTER_ITEMS 0
#endif

/* X018 0x060895C8 (x018_options): the difficulty's two flags are written the other way round from how the game reads
 * them (X012 reads flag 0x11D as 1 and 0x11C as 2: the attack and defence boost, the AI's score rule); the menu's second
 * entry set 0x11C (the game's 2) and the third 0x11D (the game's 1). With the option entry 1 sets 0x11D and entry 2 sets
 * 0x11C, and the menu reads them back the same way, so each name gets its intended difficulty. Catalog tp-difficulty-fix */
#ifndef OPT_FIX_DIFFICULTY_ORDER
#define OPT_FIX_DIFFICULTY_ORDER 0
#endif

/* X018 0x060895C8 (x018_options) and the config page's page 2 (config_page.h, MENU_DIFFICULTY): the Difficulty row is offered
 * with no finished save in storage (the original: only while 0x060214D1, set by X032 for a COMPLETE save, is set). The flag
 * itself stays as it is, so the sound test (Down past the last row, which the same flag opens) is not offered by this. The
 * difficulty's own mechanics are the original's. Catalog tp-difficulty-options-and-sound-test ("Difficulty Always Available"),
 * the user, 13 Nov 2026. Definitive */
#ifndef OPT_DIFFICULTY_ALWAYS
#define OPT_DIFFICULTY_ALWAYS 0
#endif

/* S1's scene library (decomp/s1/scenes/lib_scnpipe_s1.c s1_my_bar_060604E8, the same function in X1MY_BAR, X1MY_RM, X1MY_RM2, X1RINOIN
 * and X1SHOP_T: S1's shop and blacksmith window start): the member list called with mode 0 (the force with its reserve) always;
 * the original asks for mode 1 (the active party only) unless game flag 0x22E is set (the HQ's). S1's other shops run S3's X023
 * (mode 0), S2's shop and blacksmith code asks for mode 0 as it is, S3's X023 and X027 too. Catalog tp-reserves-available-in-shops;
 * the user, 26 Nov 2026 ("all scenarios should have 'reserves in shops' behaviour with the switch on"). Definitive */
#ifndef OPT_RESERVES_IN_SHOPS
#define OPT_RESERVES_IN_SHOPS 0
#endif

/* X013 0x0608736C (data, the friendship rate table: 1,770 signed bytes, one per pair of characters 0-59; x013_pair_rate 0x06085FDC reads
 * it): every pair takes the higher of Scenario 3's rate and the Premium Disc's (196 pairs rise; the PD lowers 621 pairs, which this
 * does not follow). The values are game data, read from the player's discs at build time into friendship_gen.h
 * (tools/builder/friend_rates.py; the builder writes it with the translation values); without the file (no Premium Disc linked) the
 * table is S3's. Catalog pd-friendship-rates; the user, 15 Nov 2026. Definitive */
#ifndef OPT_PD_FRIENDSHIP_RATES
#define OPT_PD_FRIENDSHIP_RATES 0
#endif

/* X013 data, specials 0xFE (Cursed Siren) and 0xFF (Dazzle Curse): Scenario 3's rows 254 and 255 of the special table (0x06086D18, 4 bytes a
 * row: trigger mask, three power bytes) are all zero, so neither can ever be picked (trigger 0), and neither is on a status list. The Premium
 * Disc sets the trigger byte to 1 (attack; power 0 / 0 / 0, nothing added to the damage), puts 0xFE on the antimagic list (0x060871AC, status
 * 57) and 0xFF on the slow list (0x06087160, status 53): 10 bytes of data, no code (the PD's X013 code for them is S3's). Only the PD's Iom of
 * Special Battle 8 (monster ids 0x7C and 0x7D, four such specials each) carries them. Catalog pd-specials; the user's answer CM1, 14 Nov 2026
 * ("it's considered a correction"): on in every Definitive build. Definitive */
#ifndef OPT_PD_SPECIALS
#define OPT_PD_SPECIALS 0
#endif

/* X013 data, special 0xC1 (Penguin Flash, Scenario 2's weapon special) on the Illusion list 0x0608719C (status: confuse level 0, the
 * Illusion): S2's engine made Penguin Flash cause Illusion; Scenario 3's list has 0xC3 (Plasma Shell) and not 0xC1 (docs/BUGS_AND_FIXES.md,
 * "Illusion on Penguin Flash"). The user, 11 Nov 2026 (docs/UNIFICATION.md): "Both cause Illusion, same chance and duration" (S3's: the
 * list's own chance and Illusion duration). 16 bytes of data over the list (14 ids, then its two zero bytes: 0xC1 takes the first, the
 * second stays the terminator, the next list, antimagic, starts at 0x060871AC), no code. Catalog tp-sc2-special-illusion-fix. Definitive */
#ifndef OPT_FIX_PENGUIN_ILLUSION
#define OPT_FIX_PENGUIN_ILLUSION 0
#endif

/* X013 (support types 15-24 and their effects; Restored Friendships, phase 1): the friendship types the original never gave anyone, as the
 * user asked (12-13 Nov 2026): HP and MP regeneration (types 15, 16: 1 / 2 / 4 / 6 at friendship level 1-4, at the unit's turn end, within
 * what is missing), a resistance to one element (17-22: fire, ice, spark, wind, light, dark; 8 / 15 / 25 / 40) and to the groups fire +
 * spark + light (23) and ice + wind + dark (24; 4 / 8 / 12 / 20), added to the target's resistance in every elemental spell and special.
 * The support types an original character gives come from X013's table 0x06087278; the data table's two extra columns per character
 * (data/restored_friendships/characters.csv) take the place of the original's in their slot. EXP and Gold (types 4, 5) need no code (X013's
 * results already use them): characters are given them in the same columns. Values and names: data/restored_friendships/types.csv
 * (tools/builder/restored_friends.py). Catalog restored-friendships */
#ifndef OPT_RESTORED_FRIENDSHIPS
#define OPT_RESTORED_FRIENDSHIPS 0
#endif

/* X007 0x06056698 (x007_unit_sound): a character of the first tier (class 31 or below) plays S2's unpromoted track in
 * a force that has one (nibble 0 and 1: 0x01, 2: 0x03; Julian's force has none) instead of the promoted one the
 * party table gives it, unless a table edit already gave the tiers different tracks. Those two songs (STAFF.SEQ #0, #1) are
 * not resident on S3's sound layout, so 1ST makes them resident with the switch (P12, 25 Nov 2026): s1st_sound_init loads
 * them as SEQ bank 4 to sound RAM 0xA500 and s1st_sound_pump starts them from there, with no CD read and the battle
 * map's group kept. Catalog tp-sc3-unpromoted-music-fix */
#ifndef OPT_FIX_UNPROMOTED_MUSIC
#define OPT_FIX_UNPROMOTED_MUSIC 0
#endif

/* X007's combat sequence (x007_battle, around X013's x013_combat and X014's scene) and 1ST s1st_sound_pump (0x0601293C):
 * Unbroken Music (the user, 12 Nov 2026: "Just the battle map across combat scenes ... Restarting at the bar is acceptable,
 * come back in as fade"; 26 Nov 2026, rounds 37-38). The original saves the map's music id, lowers it to 3/4 (0xF2) and
 * starts the combat song on song player 0 in its place, then brings the map's id back from its start (0xF9). With the
 * switch X007 brackets the scene with UM_BEGIN and UM_END (or UM_OVER when the combat ended the battle), and the pump
 * pauses the map's song on player 0 (command 03, its sequence position kept) and plays the combat song on player 1;
 * at UM_END player 1 stops and player 0 goes on from where it stopped, faded in from level 1 to its volume as 0xF1 fades
 * a song in. A combat song from a group that isn't loaded is read into SEQ bank 3 (and its TON) as the original reads it;
 * the paused player keeps its place, and at UM_END the map's group (and TON) are read back to the same addresses before
 * it goes on. Catalog unbroken-music (Quality of life, on by default) */
#ifndef OPT_UNBROKEN_MUSIC
#define OPT_UNBROKEN_MUSIC 0
#endif

/* Unbroken Music's component "Continues through battle" (the user, 26 Nov 2026, round 37: "a) but the map music plays at
 * the same volume during the battle scene as it does outside of it"; round 38: off by default): between UM_BEGIN and
 * UM_END the pump drops every music id (the combat song) and the volume commands 0xF2 / 0xF3, and a stop (0x00) stops
 * player 1 only, so the map's song plays on through the scene at its own volume under the effects and voices (a
 * jingle still holds it while it plays, as everywhere). Catalog unbroken-music-battle */
#ifndef OPT_UNBROKEN_MUSIC_BATTLE
#define OPT_UNBROKEN_MUSIC_BATTLE 0
#endif
/* Unbroken Music's settings "Continues in towns" (the user, 23 Nov 2026, the mods sheet: one setting for each of the HQ, the
 * Blacksmith, the Pub and the Church, bunched in one entry; 24 Nov 2026, round 28: "Default off for all 4"). Four VALUED
 * switches, one a place: 0 the place is not built, 1 built and off by default, 2 built and on by default. The options page's
 * four rows (config_page.h CFG_TOWNS_*; page 3) hold the player's choice, as a bit of game state +0x118's high nibble that
 * differs from the build's default. In effect, X002's scene loop (x002_main) does not send the scene's own music request
 * on arriving at a scene of that place (town_song.h, X039's x039_town_song: by the song the scene starts) while another song plays, so the town's song
 * goes on through the HQ, the smithy, the pub and the church, and on the way back the town's own request equals the song
 * playing and is dropped by 1ST's s1st_sound as ever. A scene script's own music call (x002_play_scene_music) and a
 * jingle are untouched. Catalog unbroken-music (settings hq, blacksmith, pub, church) */
#ifndef OPT_UNBROKEN_MUSIC_HQ
#define OPT_UNBROKEN_MUSIC_HQ 0
#endif
#ifndef OPT_UNBROKEN_MUSIC_BLACKSMITH
#define OPT_UNBROKEN_MUSIC_BLACKSMITH 0
#endif
#ifndef OPT_UNBROKEN_MUSIC_PUB
#define OPT_UNBROKEN_MUSIC_PUB 0
#endif
#ifndef OPT_UNBROKEN_MUSIC_CHURCH
#define OPT_UNBROKEN_MUSIC_CHURCH 0
#endif
/* the requests X007 sends with either switch (music ids the id map has no entry for: 0x48-0xEF are free) */
#define UM_BEGIN            0xEE            /* a combat scene starts (before the map's id is saved) */
#define UM_END              0xEF            /* it is over: the map's music goes on (sent before 0xF9) */
#define UM_OVER             0xED            /* it is over and ended the battle: the combat song plays on until the next music */

/* Revised Soundtrack (the user, 12 Nov 2026; the song list 27 Nov 2026, rounds 43, 47-50; catalog revised-soundtrack): each
 * battle's map music follows data/music/battle_music.csv's `revised` column. The data go in at build time, not in C
 * (tools/music/revised_soundtrack.py): the scene table rows' music halfword (+8) and the front table's music bytes
 * (S1/S2/PD: the bank's rows and fronts, banks_build.py `banks`; S3: X002's table 0x0602F7D0 and 0x06030264, patched in
 * the built X002.BIN), so the engine's own start (X002 main loop) and front changes (x007_front_change -> export 5, export 3)
 * play them. The C is the scene code that asks for an area's song by a literal id (RS_SONG in scene.h): with the switch it
 * asks for the current row's music, which export 5 has set to the current front's song: S1 X1BTL128 0x0605E8B0, S2 X1BTL226
 * 0x0605F79C and X1BTL228 0x0605E684 / 0x0605EB5C, S3 X1BTL328 0x0605EB14 and its cannon cuts, X1BTL329 0x0605EC5C. Off: the
 * scene files are byte-identical. Catalog revised-soundtrack */
#ifndef OPT_REVISED_SOUNDTRACK
#define OPT_REVISED_SOUNDTRACK 0
#endif

/* The one song the data can't hold in a table: S2 X1BTL228's inside-the-tank song after Mad Garvin arrives (CSV area "inside the
 * tank after Mad Garvin arrives", source code: 0x0605EB5C's request and the front 4 branch of 0x0605E684). 0 is the original's
 * 0x09; the builder gives `RS_GARVIN_SONG=N` (catalog.soundtrack_switches) when the CSV's value is another. Only with REVISED_SOUNDTRACK */
#ifndef OPT_RS_GARVIN_SONG
#define OPT_RS_GARVIN_SONG 0
#endif

/* X013 0x060825CC (x013_is_healer_class): Irene's final class 0x4E and Jane's class 0x6B (Premium Disc, learns Aura) are
 * on the healer list, so they earn healer EXP for healing. Catalog healer-xp (Ratchet's part is S3's own list) */
#ifndef OPT_FIX_HEALER_CLASSES
#define OPT_FIX_HEALER_CLASSES 0
#endif

/* X007 0x06059820 (x007_unit_walk_path) and 0x06058528 (x007_ai_turn): how fast an enemy (record +0x97 none of 0, 3, 6, 7, 8, 9: not a
 * guest or the player's own) walks on the battle map. A VALUED switch (0 off, the original's pace; the builder bakes it from the item's
 * setting, the tools take NAME=N): 1 is 1x (no change), 2 is 1.5x (the unit object's speed +52 0xC0000, acceleration +56 0x60000; the
 * game's 0x80000 / 0x40000), 3 is 2x (0x100000 / 0x80000, the game's own walk-back values), 4 is 3x (0x180000 / 0xC0000), 5 is Instant
 * (the per-cell record updates kept, the object put on the last cell, still, facing the last step). BUILD-TIME ONLY since 30 Nov 2026
 * (round 62 follow-up: the options page's row went, "it's not worth that size"; "it could still be allowed as a build-time mod"):
 * CONFIG_PAGE does not read it, the game state's nibble (0x113 low) stays reserved. Catalog enemy-movement-speed (setting speed) */
#ifndef OPT_ENEMY_MOVE_SPEED
#define OPT_ENEMY_MOVE_SPEED 0
#endif
#if OPT_ENEMY_MOVE_SPEED < 0 || OPT_ENEMY_MOVE_SPEED > 5
#error "OPT_ENEMY_MOVE_SPEED is 0 (off), 1 (1x) to 5 (Instant)"
#endif

/* X007 0x0605A1D0 (x007_battle, the turn-start flight of the cursor to the next unit: twice the speed, faster ramps, the camera
 * rig with it) and 0x06058804 (x007_target_pick, the AI's target cursor: the marker at twice the speed, 5 frames' pause at
 * each candidate, not 10). With CONFIG_PAGE, normal or fast is the game state's (config_page.h CFG_CURSOR; normal the default since 10 Dec 2026).
 * Catalog faster-auto-cursor */
#ifndef OPT_FAST_AUTO_CURSOR
#define OPT_FAST_AUTO_CURSOR 0
#endif

/* X018 0x060895C8 (x018_options): the options menu's second page (the user, 24 Nov 2026, round 29: "If so, they would go on
 * a secondary config window accessible by pressing L or R on the standard config window"). L or R on the options opens it,
 * L or R goes back, B leaves as on the first page. It lists the settings of the items built in that can change safely during
 * play (decomp/include/config_page.h; Work/analysis/runtime_settings_2026-11-24.md): FAST_AUTO_CURSOR (normal / fast),
 * COLOUR_BLIND_PALETTE (the three palettes), QUIET_WALCURAY (0 %, 25 %, 50 %, 75 %, 100 %) and,
 * with PD_BATTLE_TINTS, the tint list's added rows (off / on); with this switch each of those reads its value from the game
 * state where it acts (X007, 1ST, X014), its own switch's value the default. The values are game-state bytes, so each save
 * keeps its own; with SAVE_UNIFIED, SF3GLOBAL's options block carries them as the main menu's defaults for new games.
 * The page's words: tools/builder/text/wording.xlsx, game.options.* (decomp/include/config_page_text.h, generated).
 * (options1, 26 Nov 2026) The switch now makes the options menu the user's three pages (DECISIONS 24 Nov 2026, "the options
 * pages"): page 1 and 2 the user's rows, page 3 the rows above; R the next page, L the one before. Each row is there only
 * with its item's switch (the MENU_* below, Core > Menu; page 3's the items' own); the rows' values and where they live:
 * config_page.h. Catalog config-page (Core > Framework: on when an item on the pages is) */
#ifndef OPT_CONFIG_PAGE
#define OPT_CONFIG_PAGE 0
#endif

/* (options1, 26 Nov 2026) the options pages' rows (CONFIG_PAGE, X018 x018_options; decomp/include/config_page.h CFG_HAS_*):
 * each switch puts its row on its page, nothing else (the row's item in Core > Menu: the user, round 33, 24 Nov 2026,
 * "these items should become Core/Menu mods"; a row whose item isn't built is not on the pages). The original's rows,
 * each with its own game-state byte and effect as the original menu: */
#ifndef OPT_MENU_MESSAGE_SPEED          /* page 1: Message Speed (+0xFC: Slow, Normal, Fast, Fastest). menu-message-speed */
#define OPT_MENU_MESSAGE_SPEED 0
#endif
#ifndef OPT_MENU_MESSAGE_SHADOW         /* page 1: Message Shadow (+0xF8; the labels redrawn). menu-message-shadow */
#define OPT_MENU_MESSAGE_SHADOW 0
#endif
#ifndef OPT_MENU_WINDOW_COLOUR          /* page 1: Window Colour (+0xF5, 0-23; the windows' palette). menu-window-colour */
#define OPT_MENU_WINDOW_COLOUR 0
#endif
#ifndef OPT_MENU_WINDOW_BRIGHTNESS      /* page 1: Window Brightness (+0xF6, 0-15). menu-window-brightness */
#define OPT_MENU_WINDOW_BRIGHTNESS 0
#endif
#ifndef OPT_MENU_WINDOW_TRANSPARENCY    /* page 1: Window Transparency (+0xF9, 0-15; 1ST 0x0600E59C). menu-window-transparency */
#define OPT_MENU_WINDOW_TRANSPARENCY 0
#endif
#ifndef OPT_MENU_BATTLE_GUIDE           /* page 1: Battle Guide (+0x11D). menu-battle-guide */
#define OPT_MENU_BATTLE_GUIDE 0
#endif
#ifndef OPT_MENU_BATTLE_MESSAGE         /* page 1: Battle Message (+0xFB; X014 leaves the routine lines out at 0). menu-battle-message */
#define OPT_MENU_BATTLE_MESSAGE 0
#endif
#ifndef OPT_MENU_SOUND_CHANNEL          /* page 2: Sound Channel (+0xFD: Mono, Stereo; command 0xF5 / 0xF4). menu-sound-channel */
#define OPT_MENU_SOUND_CHANNEL 0
#endif
#ifndef OPT_MENU_BATTLE_VOICES          /* page 2: Battle Voices (the original's Voice, +0xFA). menu-battle-voices */
#define OPT_MENU_BATTLE_VOICES 0
#endif
#ifndef OPT_MENU_AUTO_CAMERA            /* page 2: Auto Camera Angle (+0x11B; off sets flag 0x125). menu-auto-camera */
#define OPT_MENU_AUTO_CAMERA 0
#endif
#ifndef OPT_DIFFICULTY_CONFIG           /* the Difficulty page (the options' last page, CONFIG_PAGE): the AI row (Standard, Hard, Hardest, Insane, Custom)
                                         * and, with Custom, the enemies' modifiers (HP, MP, Attack, Defence, Agility as a per cent, Luck and Move
                                         * and the two regen rows in points) applied to each monster at its set-up (x012_deploy_monsters). Takes
                                         * page 2's Difficulty row's place. Its values: flag bytes 0x1FB-0x1FF, which the scenario layer then keeps
                                         * shared (banks.c BANK_KEEP_TAIL). difficulty-config (3 Dec 2026; dfc1 16 Dec 2026) */
#define OPT_DIFFICULTY_CONFIG 0
#endif
#ifndef OPT_MENU_DIFFICULTY             /* page 2: Difficulty (flags 0x11C / 0x11D, FIX_DIFFICULTY_ORDER's order; shown while
                                         * 0x060214D1 is set, and Down past it the sound test, as the original's). menu-difficulty */
#define OPT_MENU_DIFFICULTY 0
#endif
/* the user's new rows (24 Nov 2026 layout; rounds 33, 37, 38): phase 1 built the row and its stored value (config_page.h
 * CFG_F_*); phase 2a (options2a, 27 Nov 2026) the effects of the rows below marked "(2a)", each read where it acts with the
 * switch (the others: stored only, their items planned): */
#ifndef OPT_MENU_INSTANT_TEXT           /* (2a) page 1: Message Speed's fifth value, Instant (+0xFC 4): X003 x003_task draws a
                                         * window's text whole at once (no stop a character, a space or a line: x003_instant_on;
                                         * it waits at codes 1 / 2 for your button as before), X008 x008_lv_message and X014 x014_message
                                         * wait Fastest's frames (10; +0xFC & 3 would read 4 as Slow's 45). Part of
                                         * menu-message-speed's item (round 39: "they should be options on the same slider/row") */
#define OPT_MENU_INSTANT_TEXT 0
#endif
#ifndef OPT_MENU_TEXT_PAUSE             /* (2a) page 1: Text Pause (round 40 I1: "Off/Story/On, with 'On' being default and
                                         * 'Story' being cutscenes only"; config_page.h CFG_TEXT_PAUSE, game state +0x118 low
                                         * nibble): the writers' pauses in a message (codes 4: 60 frames, 5 / 6: up to 15 / 60
                                         * or a button) wait always (On, the original), only in a story cutscene (Story: flag
                                         * 0x116, x022_begin to x022_end) or never (Off): X003 x003_expand leaves
                                         * the codes out of the message's buffer. menu-text-pause */
#define OPT_MENU_TEXT_PAUSE 0
#endif
#ifndef OPT_MENU_BATTLE_SKIP            /* page 1: Battle Skip (CFG_F_BATTLE_SKIP). menu-battle-skip */
#define OPT_MENU_BATTLE_SKIP 0
#endif
#ifndef OPT_MENU_SMART_TARGET           /* page 1: Smart Target (CFG_F_SMART_TARGET). menu-smart-target */
#define OPT_MENU_SMART_TARGET 0
#endif
#ifndef OPT_MENU_SKY_TINT               /* (2a) page 2: Sky Tint 0-10 (CFG_F_SKY_TINT; with BATTLE_TINTS, the tint list): X014
                                         * x014_tint at each combat scene's start: 0 the battle's own row of the list (none: no
                                         * tint), 1-10 one of the PD's ten factor rows on every battle (the Ruins of the Wise's
                                         * too: Sky Tint wins, round 40 K1). menu-sky-tint */
#define OPT_MENU_SKY_TINT 0
#endif
#ifndef OPT_MENU_TINT_STRENGTH          /* (2a) page 2: Tint Strength 0-15 (CFG_F_STRENGTH; with BATTLE_TINTS): the factor
                                         * applied, f' = 0x8000 + (f - 0x8000) x s / 10 (0 none, 10 the disc's, 15 150 %), each
                                         * channel held to 0-31, the Ruins of the Wise's green too (round 38). menu-tint-strength */
#define OPT_MENU_TINT_STRENGTH 0
#endif
#ifndef OPT_MENU_SOUND_MUTE             /* (2a) page 2: Sound Channel's third value, Mute (+0xFD 2; the six readers send 0xF4,
                                         * stereo): 1ST s1st_sound_pump's 0xF4 / 0xF5 set the driver's master volume (command
                                         * 0x82, the sound chip's MVOL) to 0 for Mute, 15 otherwise; the films stay heard (round
                                         * 40 Mu1: the sound library's 0x06018230, the movie players' stream start, sends 15 and
                                         * the stream stop 0x06018424 0 again) and the sound test (X018 x018_options runs it
                                         * with +0xFD 1 and the sound rows' byte 0). Part of menu-sound-channel's item (round 39) */
#define OPT_MENU_SOUND_MUTE 0
#endif
#ifndef OPT_MENU_BATTLE_SOUNDS          /* (2a) page 2: Battle Sounds (CFG_F_BATTLE_SOUNDS): Off drops every effect (0x200 up)
                                         * asked for while a combat scene runs (1ST 0x0601621C set: X014's scene set-up to its
                                         * end); 1ST s1st_sound. menu-battle-sounds */
#define OPT_MENU_BATTLE_SOUNDS 0
#endif
#ifndef OPT_MENU_MENU_SOUNDS            /* (2a) page 2: Menu Sounds (CFG_F_MENU_SOUNDS): Off drops the four interface effects
                                         * (0x200 cursor, 0x201 choose / advance, 0x202 refused, 0x203 window) outside a combat
                                         * scene; 1ST s1st_sound. menu-menu-sounds */
#define OPT_MENU_MENU_SOUNDS 0
#endif
#ifndef OPT_MENU_MAP_SOUNDS             /* (2a) page 2: Battle Map Sounds (CFG_F_MAP_SOUNDS): Off drops the jingles (0x100-0x1FF;
                                         * round 40 S2 "B)") and, in a battle (flag 0x103) outside a combat scene, every other
                                         * effect (0x204 up: footsteps, the map's spell and item effects, numbers, defeats; S1
                                         * "A)"); 1ST s1st_sound. menu-battle-map-sounds */
#define OPT_MENU_MAP_SOUNDS 0
#endif
#ifndef OPT_MENU_AUTO_ZOOM              /* (2a) page 2: Auto Zoom (CFG_F_AUTO_ZOOM): the battle map's camera mode (GS +0x11E: Close
                                         * 1, Normal 0, the original's, Far 2) set once as the map opens (X007 x007_battle, after
                                         * the opening scene; round 40 Z1 "a)"); X keeps stepping it. menu-auto-zoom */
#define OPT_MENU_AUTO_ZOOM 0
#endif
#ifndef OPT_MENU_AUTO_ORIENTATE         /* (2a) page 2: Auto Orientate Angle (CFG_F_ORIENTATE; round 37 Q13 "A)"): On, the
                                         * view turns to the Y button's angle (GS +0x114) on arriving in a new area (X008
                                         * x008_map_enter with flag 0x12F: X002's x002_area sets it when the scene row's area,
                                         * +0, changes: an outdoor field into a town or back out, and the field after a battle;
                                         * not a door between a town's own maps) and at a battle's start or a front's change
                                         * (X007 x007_map_return without flag 0x137); never at a cutscene or conversation, nor
                                         * after a combat scene (AO1 "A)", 13 Dec 2026). Off, and On elsewhere, keeps your
                                         * angle: camera memory's yaw after a combat scene (with or without CAMERA_MEMORY), the
                                         * yaw from before a cutscene put back at its end (kept in GS +0x116 by x022_begin); a
                                         * door's load as the original. menu-auto-orientate */
#define OPT_MENU_AUTO_ORIENTATE 0
#endif

/* X002 0x0602F43E (the spell table 0x0602F16C + 20 x 36 + 2, x002.c DATA_AT): Acid Breath's element byte 6 (Dark), not 1 (fire).
 * The Fire Thaw switch and the resistances read the byte, so it no longer thaws and fire resistance stops applying.
 * Catalog acid-breath-element-fix */
#ifndef OPT_FIX_ACID_BREATH_ELEMENT
#define OPT_FIX_ACID_BREATH_ELEMENT 0
#endif

/* The Poison element, element 7 (the spell pack; the owner, 24 Nov 2026: "leaving room for the 8th which I think would be a Poison
 * element as part of the spell pack mod"; Book2, 6 Dec 2026). The data already has it and nothing read it: a spell row's element
 * byte 7, the class rows' and monster records' eighth resistance (record +0x23 -> current +0x94, x002_recompute's eight), the
 * element table's eighth column (X013 0x06086A40 + 8 x row + 7, x013_element_mod). X013's damage path takes 7 as it is
 * (x013_power_0 / 1 / 2, x013_power_heal: element_mod's column 7, U_RESIST's +0x94; no clamp to 0-6). The switch adds:
 *  - X002 data (decomp/include/poison_element.h, generated from data/spells/poison_element.csv): the element byte of the owner's
 *    Poison spells among the game's ids (Charm 0x0F, Antidote 0x14, Acid Breath 0x24, Demon King 0x3F); Acid Breath's is
 *    FIX_ACID_BREATH_ELEMENT's byte, which the switch takes over;
 *  - X017 x017_ri_rows (with RESISTANCE_ICONS): the eighth column, the Poison icon over record +0x94 ("Psn" when the bank's icon
 *    block has no Poison icon);
 *  - X003 x003_char: a ninth icon code, ICON_POISON (text_icons.h), its LUT row in the icon block's +7;
 *  - the text step (tools/text/item_text.py): the Poison icon in the icon block (tools/text/poison_icon.py; the owner's round 95,
 *    1A: the game's Poison status skull, S3's status icon 6, recoloured to greens and centred in the element icons' 16 x 16
 *    square, made at build time from the player's S3 disc);
 *  - the HQ Bestiary (decomp/s3/bestiary.c, with HQ_BESTIARY; round 95, 2A): the main screen's resistance row has eight columns
 *    of 38 from x 8, Poison last (X019 row +0x13) under its icon (psn_head: "Psn" without it); the record's MAGIC tab an eighth
 *    word "Psn" after "Drk" (the gaps shrink from 5 only if the eight would pass the page);
 *  - the build's data pass (tools/data/poison_res.py; hybrid.py poison_pass, banks_build.py poison_modules / battle_builds / the
 *    monster bank's rows): every class row and monster record whose Poison resistance is 0 (all, on the four discs) gets the
 *    average of its own Dark, Wind and Ice, rounded to the nearest percent (the owner's SPL9, 6 Dec 2026), from the player's disc;
 *  - X002 x002_load / x002_carry_over (x002_poison_fill): a loaded or carried game's characters whose base Poison (+0x23) is 0
 *    get the same average of their base Dark, Wind and Ice, then their stats recomputed (a game saved before the switch).
 * Poison resistance changes Poison damage only, as each element's does (the owner's SPL10 A; it does not lower the chance of the
 * poison status). Cartridge-only (round 93: the spell expansion needs the RAM cartridge). Catalog poison-element */
#ifndef OPT_POISON_ELEMENT
#define OPT_POISON_ELEMENT 0
#endif

/* X006 0x06046F44 (x006_shade_tiles, the map block's tile shading), X002 0x0602A9AC (x002_members, a force's unit list scan), X012
 * 0x060747EC (x012_side_units, the units of a side) and 0x06070AD8 (x012_cost_fill, the move-range flood fill): the same results
 * (the same bytes written, the same values returned) by cheaper code: fewer and wider stores, the shading's tile classes and
 * counts kept in registers, the unit list read without a call a field, the flood fill's step cost and bucket queue inline with their
 * tables' addresses hoisted. No work is skipped or spread over frames, so nothing drawn changes; the CPU-bound hitches of the battle
 * maps (a camera crossing a block, a unit's move range) get shorter. Second pass (15 Nov 2026): X012 0x06074554 (x012_unblock_all: the 4,096
 * attribute halfwords cleared as words, not 4,096 calls), X006 0x060477D0 (x006_block_places: the points' heights written and their range
 * taken in one pass), X002 0x0602A9AC (x002_members: the mode tested outside the loop, two characters a byte) and 1ST 0x060138C4
 * (s1st_tex_alloc: the first-fit search by pointer; its C is longer than its slot, so a packed build gives it the original's code unless
 * this switch's shorter search lets it be placed). Catalog remove-slowdown (measured 15 Nov 2026) */
#ifndef OPT_FIX_SLOWDOWN
#define OPT_FIX_SLOWDOWN 0
#endif

/* X014 0x06098A24 (x014_item_add) and its X044 copy 0x0607CA74, and x014_parts_parse 0x060946D4 / X044 0x06078AB0: when the 146-record
 * pool of model parts is full the item add returns 0 without storing through the null record (the original wrote the part's old list
 * head to address 8 and cleared the part's list), and a 0xFD node under a part that could not be made reads nothing through it.
 * Catalog model-parts-pool-fix */
#ifndef OPT_FIX_PARTS_POOL
#define OPT_FIX_PARTS_POOL 0
#endif

/* X014 0x0609623C (x014_gouraud_number): the numbering of a combat model's shaded polygons stops at 0x1FE as X044's twin 0x0607A0F0 does (the
 * original stops at 0x1FF, one too many): a model over 512 polygons no longer writes colour record 0x200 for polygon 513 on, which for the far
 * side is 0x060B8000, the head of the part pool (the combat crashes as it opens). Polygons past the limit share the last record and may shade
 * wrongly. The discs' models are all under 512. Catalog x014-poly-limit-fix */
#ifndef OPT_FIX_X014_POLY_LIMIT
#define OPT_FIX_X014_POLY_LIMIT 0
#endif

/* X014 0x06094184 (x014_models_init), 0x060948CC (x014_model_load), 0x0608FE10 (x014_vdp2_init), 0x0609623C (x014_gouraud_number):
 * combat models of up to 552 polygons a side, the Saturn (the original 512; past 552 a polygon shares the side's last colour record,
 * as FIX_X014_POLY_LIMIT does past 512). Within the work RAM X014 owns in a combat scene (0x060B0000-0x060BFFFF): the shade table
 * moves to 0x060B5B40 (line-scroll rows 240-255, never written), the records to 0x060B5F40 (2 x 552), the part pool to 0x060B81C0 and
 * the sprite effects to 0x060BC838 (up to 0x060C0000); the colour records take VDP1 handles 0xFA00-0xFE4F and the three colour ramps
 * move to 0xFE50 / 0xFE70 / 0xFE90 (decomp/include/combat_polys.h, docs/RAM_SLACK.md). The owner, 15 Dec 2026 (sheet WP1 A). SF3PC
 * keeps 512. Catalog combat-polys-552 */
#ifndef OPT_COMBAT_POLYS_552
#define OPT_COMBAT_POLYS_552 0
#endif

/* X039 0x060C35CC (pcm_service): the two error exits (no work area, 0x702 and 0x703) return the error code; the original returns an unset
 * stack slot. Catalog pcm-error-return-fix */
#ifndef OPT_FIX_PCM_RETURN
#define OPT_FIX_PCM_RETURN 0
#endif

/* X006 0x06046920 (x006_map_colours): a VALUED switch (0 off: the original colours; 1 blue / orange, 2 white / red, 3 white / dark): the
 * move range's glow (the 10 shade colours 0-9, grey; red with story flag 0x158, which this replaces too) and the attack reach's glow
 * (10-19, blue-green) in the palette's colours, each channel's peak offset from the Gouraud neutral scaled by the pulse level (values
 * from the mock-ups, Work/analysis/mockups_2026-11-15). Only the colour data changes: x006_shade_tiles (and its FIX_SLOWDOWN lane
 * version) and x006_view_attrs are untouched. Scope (23 Nov 2026, the user, playtest P5): only the range of a unit picked with the
 * free cursor (X007 0x06058EB8 x007_map_look's C display) takes the palette; the turn unit's own ranges keep the original colours
 * (X007 makes the palette's colours, CB_RGB, with the mark CB_STATE; X006 0x060463B8 x006_request_refresh and 0x06046E84
 * x006_stream_init keep the mark, x006_map_colours reads the colours only while it is set; decomp/include/magic_range.h).
 * Catalog colour-blind-colours (setting palette; on by default, blue / orange) */
#ifndef OPT_COLOUR_BLIND_PALETTE
#define OPT_COLOUR_BLIND_PALETTE 0
#endif

/* X005 0x0603E2C8 (x005_vm_task, around its call of the camera's frame 0x06040BFC, which stays the original's) and X006 0x0604775C
 * (x006_view_window), 0x06044E44 (x006_frame); helpers in X005, X006 and X003 (x003_task's tail): a first-person camera in battle. Y pressed while B is held (the view-reset
 * and cancel buttons of the game's own masks; X, Y and Z together until 12 Dec 2026) turns it on or off (camera mode GS +0x11E = 3; mode 0 again outside a battle); the eye at the unit or cursor the camera follows, 32 units up,
 * looking 256 ahead and 16 down the way the camera faces, so L and R turn it as before and the pad moves as before; X (the zoom)
 * doesn't step the camera mode then. The map's 8 x 8 drawn blocks centred 448 units ahead, not 704, so the ground at the unit's
 * feet is drawn. X011's unit status and land effect windows moved off screen while it is on (the menus stay). Above the
 * horizon, on the back screen (one colour a line in 1ST's back-colour slot 0x25E59E00, put back to its one black colour when
 * first person is off), by battle id (data/first_person_indoor.csv, data/first_person_night.csv -> decomp/include/
 * first_person.h): indoors a dim grey vault under a ceiling of the floor's own blocks, flattened, 80 units above the eye, those
 * within 768 units ahead; at night a dark navy sky; every other battle a day sky, deep blue to pale at the horizon (a map's
 * scrolling plane, header byte 0 bit 3, is a ground: the sea, mist). Story cutscenes (flag 0x116) and scripted cameras (flags
 * 0x10C, 0x10D) keep their own view. Catalog first-person-camera */
#ifndef OPT_FIRST_PERSON
#define OPT_FIRST_PERSON 0
#endif

/* Free Zoom (12 Dec 2026, the owner's Config sheet: "Zoom levels no longer locked to 3 near/normal/far. Hold down X and press L or R to
 * incrementally adjust the zoom to your preference."): X005 x005_free_zoom, before the camera's frame. While the zoom button (GS +0x10A, X)
 * is held, L moves the camera out and R in, between the original's nearest (384 units) and farthest (768); the view doesn't turn meanwhile.
 * The button on its own steps the three levels as before, when it is let go (it can't know before then that no L or R follows).
 * The distance is the camera mode byte itself (GS +0x11E, saved with the game): FZ_MODE + steps of 8 units. Catalog free-zoom (Quality
 * of life) */
#ifndef OPT_FREE_ZOOM
#define OPT_FREE_ZOOM 0
#endif

/* First-person view in the field (a Quality of life switch, phase 1 prototype, 4 Dec 2026; catalog first-person-view, status
 * planned, in no preset). X005 0x0603E2C8 (x005_vm_task) with FIRST_PERSON's two HELPERs (x005_fp_input before the camera's
 * frame, x005_fp_view after it) and X006 0x0604775C (x006_view_window). Outside a battle the cancel button held (GS +0x106, B)
 * and the view-reset button pressed (GS +0x10C, Y; its yaw reset is held off while B is down) toggle it: the wish kept in RAM
 * (FPV_STATE 0x060FC442, docs/RAM_SLACK.md; not in the save, overwritten by the boot's logo copy), in force (FPV_ACTIVE
 * 0x060FC443) only while the camera follows an object and no battle (flag 0x103), story cutscene (0x116) or scripted camera
 * (0x10C, 0x10D) has it. Then: the eye at the followed object (the leader), FPV_EYE units up and 4 behind its centre, with SGL's near limit at 8 units while in force (FPV_ZSHIFT; the field's own
 * 128 hid everyone the leader could talk to, the owner's R4 report, 13 Dec 2026), the
 * leader not drawn (x005_draw_task), looking along the camera's yaw 256 ahead and 16 down; a soft reset clears the wish (1ST
 * s1st_frame_irq); the leader's facing = the yaw (so stepping sideways doesn't turn it from what is talked to); the zoom
 * button doesn't step the camera mode; the drawn 8 x 8 blocks 448 units ahead (as FIRST_PERSON's mode 3). The walk and L / R
 * are the game's own (camera-relative). */
#ifndef OPT_FIRST_PERSON_VIEW
#define OPT_FIRST_PERSON_VIEW 0
#endif

/* Spell slots, phase 1 (SS13, 5 Dec 2026; decomp/include/spell_slots.h; catalog spell-slots, status planned, in no preset): eight
 * spell slots a unit, read through one accessor. Slots 0-2 the personal spells and 3 the weapon spell (record +0x24-+0x2B, as
 * today), 4 the class spell (a table by class: data/spell_slots_class.csv), 5 the accessory spell (x002_recompute: an
 * accessory's item modifier 17), 6 the Merchant slot and 7 the Skill slot (kept). Slots 5-7 of a character live in the
 * record's extension, 6 bytes a character in a reservation of 1ST's relinked room (SS_EXT_AT, docs/RAM_SLACK.md). 1ST's two
 * HELPERs s1st_ss_slot (0x06018090) and s1st_ss_list (0x06018108, the 8-entry list) answer every reader: X007, X008, X011,
 * X014, X017, X021, X026, the battle skip's overlay and the PD's X026. With only today's four slots filled the game plays as
 * without it; the menus show the eight boxes in phase 2 */
#ifndef OPT_SPELL_SLOTS
#define OPT_SPELL_SLOTS 0
#endif

/* The spell pack's changes to the game's own spells (6 Dec 2026, the owner's Spells sheet Book2; plan phase P2; catalog spell-pack,
 * 4MB only, in no preset; a component of the planned Extended Spells). Data and one small hook, no new rule:
 * (1) X002's spell table (0x0602F16C + 20 x id, read through x002_spell_row 0x0602C3C0) takes the owner's values where the sheet
 * differs from the game: new levels 3-4 (Confuse L3; Soul Steal, Chaos Gate, Inferno, Thunder Breath, Acid Breath L3-4; Fire
 * Breath and Blizzard Breath L4; Drain L3-4), Soul Steal's levels 1-2, Aura's level-4 MP, and six elements (Berserk Fire, Resist Earth,
 * Attack Fire, Sleep Ice, Dispel Light, Support Lightning). x002.c DATA_AT from decomp/s3/x002_spell_pack.h, made by
 * tools/data/spell_pack.py from data/spells/spell_pack_changes.csv (the owner's values only). One row serves the party and the
 * monsters, so a monster's cast of these spells changes too. (2) X013 0x06086978 (x013_fx_code): a new level shows an existing
 * level's animation (decomp/include/spell_pack.h spell_pack_fx_level, the CSV's anim_level: the spell's highest level the game
 * animates; Drain's L3 L1's, L4 L2's), so the effect block never sees a level code it was not written for. (3) X013
 * x013_spell_hit / x013_spell_attack: Drain's level 3 takes HP as level 1, level 4 MP as level 2 (the owner's SPL8 A, 6 Dec 2026).
 * The Poison element changes (Charm, Demon King, Antidote, Acid Breath) are POISON_ELEMENT's. Off byte-identical */
#ifndef OPT_SPELL_PACK
#define OPT_SPELL_PACK 0
#endif

/* 1ST 0x06009BF8 (sgl_look_at), 0x06009CC8 (sgl_cmd_origin, SGL's light) and 0x06013374 (sgl_gour_draw, the real-time
 * gouraud's light); X014 0x06095C40 (x014_model_render), X044 (its copy) and EFFECT.BIN block 17 (the light of light
 * table 2): widescreen B (the user, 26 Nov 2026: "The Widescreen, B is acceptable but if C can be done this would
 * be ideal."). Every camera the game builds goes through sgl_look_at (the battle map and towns X006/X005, combat X014,
 * cutscenes and the scene libraries, the spell effects, X008, X022, X044): with this on, the camera's x is scaled by 3/4
 * before its roll, so the 3D is drawn with 4/3 the horizontal field of view (16:9 from 4:3), stored squeezed
 * (anamorphic) for a TV or emulator set to 16:9. The lights given to SGL and to the real-time gouraud, which the game
 * makes through that camera, are scaled back (their x by 16/9), so models are lit as in the original; the one light the
 * game gives as it stands (combat models' light table 2) gets the camera's 3/4 first, so it comes out right too. The 2D layer
 * (windows, text, portraits, the map's unit sprites, the VDP2 backdrops) is unchanged, so it shows 4/3 as wide on a
 * 16:9 screen (C narrows it: OPT_WIDESCREEN_2D, to come). Nothing under PLATFORM_PC (SF3PC renders wide itself):
 * decomp/include/widescreen.h. Catalog widescreen (Tweaks, Graphics), off by default */
#ifndef OPT_WIDESCREEN_3D
#define OPT_WIDESCREEN_3D 0
#endif

/* X003 0x060379D8 (x003_task, the windows' drawing) and 0x06039F7C (x003_task2, the shading behind them): widescreen C,
 * phase 1 (the user, 26 Nov 2026: "Narrowed windows should be shrunk towards the centre."). Every window part, character
 * and image (portraits, icons, the combat HUD's windows) X003 places gets its corners' x at 3/4 about the screen's
 * centre (x = 160 + round((x - 160) * 3/4), y unchanged), and the windows' VDP2 shading spans the same. With
 * WIDESCREEN_3D (the builder sets this one only with it: the widescreen item's setting "windows") the picture stored
 * squeezed shows the windows at the original's shape on a 16:9 screen. Not yet narrowed (phase 2): the cursors
 * (x003_cursors' box and hand), the map's unit sprites, combat numbers and particles, the scenes' own 2D, the VDP2
 * backdrop. Nothing under PLATFORM_PC: decomp/include/widescreen.h. Off by default */
#ifndef OPT_WIDESCREEN_2D
#define OPT_WIDESCREEN_2D 0
#endif

/* 1ST 0x06010758 (s1st_hw_init: SGL's mode), 0x06010844 (s1st_display_init: the window, VDP2 W0), 0x06011740 / 0x06011878
 * (s1st_fb_copy, s1st_fb_copy_start: VDP1's frame-buffer store), X006 0x06044040 (x006_map_init: the window), X003
 * 0x06039F7C (x003_task2: the shading spans), the scenes S3 x1daidai / x1hnend2, S2 x1hnend, PD x1illust (their windows,
 * PD's picture viewer's modes): widescreen at 352 pixels, phase 1 (the user, 26 Nov 2026, after the 352 study: "1: Can we
 * do both A and B as options? 2. Recentered looks good 3. Sit beside, not replace"). A valued switch: 0 off (320; B and C
 * as their switches say), 1 (a) the 352 x 240 mode with the 3D at the original scale, its centre at 176 (16 pixels more
 * of the scene each side), 2 (b) the same mode with the camera's x at 0.825 (WIDESCREEN_3D's path with WIDE_X 0xD333: in
 * proportion on a 16:9 screen, B's view). SGL sizes the rest from the mode (the 28.6 MHz clock, TVMD, the clips, the
 * clear sprite, RBG0's centre, GBR+128 for X014's and X044's windows); the 2D is re-centred (VDP1's parts follow the
 * local origin, the VDP2 shading + 16); VDP1's frame-buffer store moves to x 352-511. With it on, WIDESCREEN_3D and
 * WIDESCREEN_2D are decided by this switch (2D: never at 352). Nothing under PLATFORM_PC: decomp/include/widescreen.h.
 * Off by default; phase 2: timing parity under the faster clock, the scene sweep */
#ifndef OPT_WIDESCREEN_352
#define OPT_WIDESCREEN_352 0
#endif

/* X007 0x06058EB8 (x007_map_look, the free-look cursor), which calls HELPERs in the dead tails of X012's AI functions (x012_ts_head,
 * x012_ts_table, x012_ts_open, x012_ts_show, x012_ts_step, x012_ts_select; decomp/include/turn_strip.h): the Turn order strip. While
 * the free cursor is up (B in a player's turn), a window at the bottom of the screen shows this round's turn order from start to
 * finish (GS +44, the entries the battle loop plays) as the units' heads (the head-and-shoulders crop of each unit's first sprite
 * frame: round 6's rule, or data/turn_order_offsets.csv -> turn_strip_offsets.h), 13 at most, 23 pixels apart, the window shorter
 * and centred for a shorter round. Units that have acted are at half brightness, the turn unit has the game's corner arrows (VDP1
 * 0x0C700), a selected unit X003's box in the free cursor's green (0xAE44); the strip keeps the selected unit (else the turn unit)
 * in the fourth cell. C on a unit selects its next turn; Z steps to the next unit in the turn order (not id order) and X, while a
 * unit is selected, to the one before, round the round's ends, each showing its move and attack range at once; the selection
 * ends (the strip back on the turn unit) when the range display closes. X's camera-mode step is held off while a unit is
 * selected (its mask GS +0x10A is 0 for X005 then). The strip closes for the menus and status pages the cursor opens. Catalog
 * turn-order-strip (Ease of use: off by default) */
#ifndef OPT_TURN_ORDER_STRIP
#define OPT_TURN_ORDER_STRIP 0
#endif

/* X026 0x06078348 (x026_lists), Sort HQ by Level: X on the HQ's party screen steps the order of its lists: the order the characters
 * joined, highest level first, lowest level first (the owner, 12 Dec 2026, CS9). The HQ's party screen lists its party (12 cells) and its reserve (9 cells) in
 * the order of the lists X002 export 20 gives, the character id order; with the switch both lists are put in level order
 * (the effective level X002's force fit uses: the record's level, +10 above class 31, +30 above class 71; equal levels in
 * id order). The order is kept with the game (config_page.h CFG_SORT: game state +0xF7's high nibble, stored + 1; 0 there is the
 * order they joined). Needs RESERVES_ALWAYS (its page turn's code redraws the lists). The user, 26 Nov 2026 (round 41, R6): "add a new QoL, 'Sort HQ by
 * Level' which applies the highest>lowest level order or the lowest to highest. If this choice can be added as an ingame
 * switch when the mod is enabled, that's ideal". Catalog sort-hq-by-level (Quality of life) */
#ifndef OPT_SORT_HQ_BY_LEVEL
#define OPT_SORT_HQ_BY_LEVEL 0
#endif

/* X039 x039_ts_marks, X007 x007_map_look: the turn order strip's animation. The strip's selection box is pulsed as X003's box
 * cursor (the transfer select icon of the HQ's party screen, x003_cursors: an 11-frame cycle through the table 0x0603B5D8) and
 * the corner arrows on the turn unit's cell flash at the rate of the arrows round a unit's tile on the map. The user, 26 Nov
 * 2026 (round 41, R11); 10 Dec 2026 (play notes, row 24): "This shouldn't be a separate mod, it should just be part of the Turn
 * Strip item. Not even an option of it": it is part of TURN_ORDER_STRIP (there was a switch TURN_STRIP_ANIM until then) */

/* X007 0x06058EB8 (x007_map_look), X006 0x060463B8 (x006_request_refresh), 0x06046E84 (x006_stream_init), 0x06046920
 * (x006_map_colours), 0x0604796C (x006_view_attrs), and five HELPERs in dead tails of X012's slots (x012_spell_ring 0x06077790,
 * x012_ring_mark 0x06078660, x012_ring_colours 0x06078A70, x012_ring_shade 0x060793B0, x012_ring_counts 0x06079848;
 * decomp/include/magic_range.h): the Magic Range Display. In the free cursor's C display (the move range and attack reach of a
 * unit), the reach of the unit's damage spells (spell kind 0, the levels its MP pays for, the farthest of them, at most 3 as
 * weapons) round every move cell, on the cells the move and attack range leave free, in a third colour: orange (peak +14 / +10 / +7
 * of 31), brown (+5 / -2 / -9) with COLOUR_BLIND_PALETTE; the same pulse, fade and edges as the attack glow (shades 20-29, each tile
 * in its own kind's shades). The cells are a bitmap beside the range map, never a value 3 in it, shown from the C display's refresh
 * until the next range is drawn; while shown, the tile shading's steps are X012's (x006_shade_tiles with a third kind), so
 * x006_shade_tiles and its FIX_SLOWDOWN lane version are unchanged. Catalog magic-range-display (Quality of life: on by default) */
#ifndef OPT_MAGIC_RANGE_DISPLAY
#define OPT_MAGIC_RANGE_DISPLAY 0
#endif

/* Extended specials list (the Extension, docs/EXTENDED_SPECIALS.md): special ids past 255 (1024 proposed). The unit record
 * keeps each special's low byte where it is (+0x38-+0x43, +0xAE) and its high bits in the record's free byte +0x7F (a
 * monster's four specials, a character's weapon special); the tables, names and animations of the ids past 255 come from
 * one resident block. Phase 1 (16 Nov 2026) is the header and its accessors only (registry_specials.h: SPEC_OF,
 * SPEC_WEAPON, SPEC_SET, SPEC_SET_WEAPON, SPEC_NAME_MSG, SPEC_COUNT): with the switch off every accessor is the original's
 * expression, the build byte-identical. Nothing else tests it yet. An Extension: in no preset */
#ifndef OPT_EXTENDED_SPECIALS
#define OPT_EXTENDED_SPECIALS 0
#endif

/* The Extended specials list's cartridge steps (docs/EXTENDED_SPECIALS.md 3.8; the Extension's step setting, 22 Nov 2026): with
 * OPT_EXTENDED_SPECIALS, 0 keeps the block in work RAM-H (0x060FC740, 75 named specials past 255, no cartridge); 1, 2, 3 put the
 * block on the 4 MB RAM cartridge (0x22410000, registry_specials.h) with room for 124 / 319 / 514 named specials (6, 14 and 22 KB:
 * 3, 7 and 11 sectors), the same layout and the same readers. Those builds need the cartridge. Off byte-identical */
#ifndef OPT_SPECIALS_CART
#define OPT_SPECIALS_CART 0
#endif

/* The Extended specials list's small RAM steps (docs/EXTENDED_SPECIALS.md 3.9; 8 Dec 2026, the user's round 34: "Basic step of 16
 * sounds good"): with OPT_EXTENDED_SPECIALS and no cartridge step (OPT_SPECIALS_CART 0), 0 keeps the 3,584 B block (the 63 / 75
 * named steps); 1 is the block of 1,088 B (16 named, no reserve for the weapon table), 2 the block of 1,600 B (16 named, the full
 * weapon table of 256 rows reserved). The same layout and readers, in work RAM-H at the same address; the bytes after the block
 * stay free. Off byte-identical */
#ifndef OPT_SPECIALS_RAM
#define OPT_SPECIALS_RAM 0
#endif

/* The Extended specials list's full weapon table (docs/EXTENDED_SPECIALS.md 3.9): 1 when the step reserves the item modifier's 256
 * weapon rows (512 B) in its block, which tools/data/specials_block.py writes (--table: the weapon part takes the full room, the
 * attack animations follow it, the rows are checked with it). The engine reads the block through its offsets either way, so no C
 * tests it: a build step's own switch (BUILD_STEP_SWITCHES in tools/builder/catalog.py) */
#ifndef OPT_SPECIALS_TABLE
#define OPT_SPECIALS_TABLE 0
#endif

/* Spell looks (plan F8 / P13, 6 Dec 2026; a component of the planned Extended Spells item, cartridge-only by round 93): an
 * EFFECT.BIN block draws other looks of its own effect, recoloured (a gradient by brightness, swapped channels, a rainbow,
 * inverted, brighter), rescaled, mirrored or moved, picked by bits 12-14 of the effect code (0: the block's own look; a
 * build without the switch ignores them). The engine and the rows: decomp/s3/effect/fx_look.h and fx_looks.h; the hooks in
 * the blocks that have looks (e01.c, e27.c, e46.c so far). Lives only in effect blocks (tools/decomp/effects.py builds them with
 * HYBRID_EXTRA_CFLAGS=-DOPT_SPELL_LOOKS=1): off, EFFECT.BIN is the disc's. Nothing sets the bits yet (Extended Spells phase 4's
 * fx pair map will); docs/ENGINE_NOTES.md "Spell looks" */
#ifndef OPT_SPELL_LOOKS
#define OPT_SPELL_LOOKS 0
#endif

/* The cartridge code block (cart1, 6 Dec 2026; decomp/include/cart_map.h "the code block", docs/ENGINE_NOTES.md "The cartridge
 * map"): code with no room in its module, built into one file, _CART.BIN (decomp/s3/cart_code.c, tools/decomp/cart_build.py),
 * which x002_main (X002 0x0602C7E4) loads at each start into the 4 MB RAM cartridge at 0x22424000 (CART_CODE_LOAD: the
 * cartridge's ID byte read first; no cartridge, nothing loaded and CART_CODE_READY() false); modules call its functions through
 * its jump table (CART_CALL). The framework only: on with any user (CART_CODE_TEST below; the Extended Spells and the Skill
 * Tree from their phase 2). Cartridge-only. NOT VERIFIED ON REAL HARDWARE. Off byte-identical */
#ifndef OPT_CART_CODE
#define OPT_CART_CODE 0
#endif

/* CART_CODE_TEST (test only, cart1): the code block's proof. X013's x013_turn_end (0x06080F20) calls the block's test function
 * (cart_test.h: a sum of the turn unit's first 64 record bytes) at each turn's end from the cartridge's cached mirror, its
 * cache-through mirror and a copy on the stack (work RAM-H), CART_TEST_LOOPS calls each, timed by the free-running timer, and
 * logs the sums and the ticks in the block's header (CART_LOG; emu/cart_code_test.py reads them). No game change (the sums are
 * only logged); the turn end takes longer. Brings OPT_CART_CODE. In no preset: the catalog's developer item cart-code-test */
#ifndef OPT_CART_CODE_TEST
#define OPT_CART_CODE_TEST 0
#endif
#if OPT_CART_CODE_TEST && !OPT_CART_CODE
#undef OPT_CART_CODE                  /* the block the test calls (so a build, or the codespace measurement, with this */
#define OPT_CART_CODE 1               /* switch alone has it) */
#endif

/* FX_SHARED_HOOK (fx4, 8 Dec 2026; the owner's FX1 follow-up: one hook, not one per block): the spell looks' colour labels applied
 * to every palette an effect block queues to colour RAM by ONE function in the cartridge code block (decomp/s3/effect/fx_hook.h,
 * table entry 15, fxh_cram), called from s1st_cram_queue (1ST 0x060145B4) while an effect with a look runs (X014 sets and clears
 * the state word, the code block's header +60). The blocks stay the disc's bytes (OPT_SPELL_LOOKS 0: none of the per-block
 * hooks); the look number is still bits 12-14 of the effect code, the rows fx_looks.h's (palette sites only). Cartridge-only,
 * brings OPT_CART_CODE. A measurement switch (docs/ENGINE_NOTES.md "The shared colour hook"). Off byte-identical. (ag2b, R7 merge: after
 * CART_CODE's default, as the other switches that bring it: the PC check reads an implication before the default as an error) */
#ifndef OPT_FX_SHARED_HOOK
#define OPT_FX_SHARED_HOOK 0
#endif
#if OPT_FX_SHARED_HOOK && !OPT_CART_CODE
#undef OPT_CART_CODE
#define OPT_CART_CODE 1
#endif

/* Extended spells (the Extension, docs/EXTENDED_SPELLS.md; phase 2, 6 Dec 2026, xs3): spell ids past the game's 74 (the PD's
 * 74-76, new ones 77-127). The rows of ids 74-127 are one block on the 4 MB RAM cartridge, the cartridge map's SPELL_ROWS range
 * (0x22420000, decomp/include/registry_spells.h; a builder file loaded at boot from phase 3); X002 x002_spell_row (0x0602C3C0,
 * export 39) answers those ids from it, and the accessors SPELL_ROW, SPELL_EXTRA, SPELL_BEH, SPELL_ANIM, SPELL_ANIM_LV,
 * SPELL_SPLIT, SPELL_AFTER, SPELL_NAME_MSG and SPELL_DESC_MSG are the layer the later phases' sites read. Cartridge-only (the
 * owner, round 93): the catalog item extended-spells is "4MB only". Off byte-identical (every accessor is the original's
 * expression). Phase 2 has no data: with no block every id past 73 does nothing. In no preset */
#ifndef OPT_EXTENDED_SPELLS
#define OPT_EXTENDED_SPELLS 0
#endif
#if OPT_EXTENDED_SPELLS && !OPT_CART_CODE      /* (cart-all, 6 Dec 2026) the cartridge's set-up and ID check, as SKILL_TREE */
#undef OPT_CART_CODE
#define OPT_CART_CODE 1
#endif
/* Extended characters (the Extension, docs/EXTENDED_CHARACTERS.md; phase 1, cex2, 9 Dec 2026): characters past S3's 60 (ids 61 up; 60
 * stays the leader alias and the battle turn list's end mark). The value is the step: 1 80, 2 100, 3 120, 4 126 characters (the owner's
 * steps, the catalog item extended-characters; registry_chars.h CHAR_COUNT). Phase 1 is the storage: the records of ids 61 to CHAR_COUNT
 * live on the 4 MB cartridge in cart_map.h's CART_CHARS range (char_ext.h; the last 80 KB of the read cache's room), and X002 x002_record
 * (0x0602A3F8, export 11) answers those ids from it; a new game and a bank switch clear them. Nothing selects an id above 59 yet (the
 * later phases), so a build with the switch plays as the one without. Cartridge-only (EC1, the coordinator's assumption until the
 * owner answers: the same rule as the Extended spells and the Skill Tree, round 93). Brings OPT_CART_CODE. Off byte-identical. In no preset */
#ifndef OPT_EXTENDED_CHARS
#define OPT_EXTENDED_CHARS 0
#endif
#if OPT_EXTENDED_CHARS && !OPT_CART_CODE
#undef OPT_CART_CODE
#define OPT_CART_CODE 1
#endif
/* Extended items (the Extension, the catalog's core/extensions/extended-items; the owner's XI1-XI6, rounds 84-86, and R9's order,
 * AG3 "A)": the 512 step first): item ids past the merged 318, 0x13E-0x1FF (194 new items), with the item word as it is (the id in
 * its low 9 bits, registry_items.h ITEM_ID_MASK). The value is the step: 1 the 512 step. Step 1 of the build plan (xit1, 21 Dec 2026;
 * Work/runs/agents/2026-12-21_xit1_handover.md, after Work/runs/agents/2026-12-03_xit_survey.md section 6) is the count alone:
 * banks.h BANK_ITEM_COUNT and the C's item-id masks named ITEM_ID_MASK. Step 2 (xit2, 22 Dec 2026) the rows: the ids 318-511 (300-511
 * without the scenario layer) in the item block on the 4 MB cartridge (item_block.h, cart_map.h CART_ITEMS), a file x002_main reads
 * whole at its start (the cartridge code block's cart_item_block: the read and the header's check), and X002's row look-up
 * (x002_item_row) answering them from it. Cartridge-only (XI1): a build with it does not start without one (1st.c CART_ONLY_USERS).
 * Brings OPT_CART_CODE. The depot and deals counts, the text, the icons and the list buffers (steps 3-6) are not
 * built: the new ids have rows and no count (the lists stop at banks.h BANK_ITEM_LAST as before), the empty text and the bytes past
 * the icon tables. Only the planned test item tweaks/debug/extended-items-test turns it on (a developer build). Off byte-identical.
 * In no preset */
#ifndef OPT_EXTENDED_ITEMS
#define OPT_EXTENDED_ITEMS 0
#endif
#if OPT_EXTENDED_ITEMS && !OPT_CART_CODE
#undef OPT_CART_CODE
#define OPT_CART_CODE 1
#endif
/* (xit2) EXTENDED_ITEMS_TEST: the builder's data only (no C reads it): the item block's rows of ids 318-511 are copies of S3's rows
 * 1-194 (id 318 + k gets row 1 + k), SYNTHETIC test rows for the play proofs (emu/items_block_play.py). With the switch off the new ids'
 * rows are empty. The planned test item tweaks/debug/extended-items-test only */
#ifndef OPT_EXTENDED_ITEMS_TEST
#define OPT_EXTENDED_ITEMS_TEST 0
#endif
/* SKILL_TREE (Skill Tree phase 2, st2, 6 Dec 2026; the owner's rounds 85-93, docs/DECISIONS.md; skill tree spec v2 section 10,
 * Work/runs/agents/2026-12-04_skill_tree_spec_v2.md): the characters' skill points and the state of their skill trees: 15 steps
 * a character (nibbles: a levelled step's level 0-4, a choice step's bit a option), the unspent points, kept in the 4 MB RAM
 * cartridge's SKILL_STATE range (cart_map.h 0x22421000, skill_state.h) and in the unified save as block 4 (+ content bit 1).
 * One point for each level a character gains through EXP (x031_exp_check, x033_exp_check); a character who joins above level 1,
 * or a game saved before the skill tree, gets level - 1 in the class + 9 at the first promotion + 19 at the second (SK3). The
 * tab that spends them and the effects are later phases. Cartridge-only (round 93): the builder offers it with the cartridge
 * target only. Brings OPT_CART_CODE (the cartridge's set-up and ID check). Off byte-identical. NOT VERIFIED ON REAL HARDWARE. */
#ifndef OPT_SKILL_TREE
#define OPT_SKILL_TREE 0
#endif
#if OPT_SKILL_TREE && !OPT_CART_CODE
#undef OPT_CART_CODE
#define OPT_CART_CODE 1
#endif
/* SKILL_JOIN_RANDOM (SK3, round 91: the join setting, Random by default): with it, the points a late joiner or an old save starts
 * with are spent at random (one levelled step filled to level 4 first, then the rest over the open steps); without, they wait
 * unassigned. Phase 2 only keeps the setting (no steps can be bought before the tab, phase 4): both read as Unassigned. */
#ifndef OPT_SKILL_JOIN_RANDOM
#define OPT_SKILL_JOIN_RANDOM 1
#endif
/* SKILL_TREE_ALL_VISIBLE (Skill Tree phase 3, st3, 7 Dec 2026; ST2, SK7 B): the SKILL tab's "all visible" option, off by default.
 * Off, a step is drawn only once it is open (spec v2 section 4); on, every step the character can still reach is drawn from the
 * start, a step not open yet in the locked look (its frame small and no gems; the final look is phase 5's art). Read only by the
 * tab's code in the cartridge block (skill_tab.h): no module changes, only _CART.BIN. A view option: no save content. */
#ifndef OPT_SKILL_TREE_ALL_VISIBLE
#define OPT_SKILL_TREE_ALL_VISIBLE 0
#endif

/* BESTIARY_TRACKERS (fu3, 8 Dec 2026; the owner's rounds 37 and 40, docs/DECISIONS.md BT1-BT5; decomp/include/bestiary_trackers.h): the HQ
 * Bestiary's four counters a monster type, per scenario and per save: Damage Dealt (by the player's force), Damage Taken (from the type),
 * Defeated, and Losses (the force members it defeated), noted in X013's x013_snap_hp_add, kept in the 4 MB RAM cartridge's CART_BT range
 * and in the unified save as block 5, shown on the right half of the record's STATUS page (bestiary.c). Cartridge-only (the work RAM
 * has no range for 4,754 bytes: docs/RAM_SLACK.md). Needs HQ_BESTIARY and SAVE_UNIFIED; brings CART_CODE. Off byte-identical. */
#ifndef OPT_BESTIARY_TRACKERS
#define OPT_BESTIARY_TRACKERS 0
#endif
#if OPT_BESTIARY_TRACKERS && !OPT_CART_CODE
#undef OPT_CART_CODE
#define OPT_CART_CODE 1
#endif

/* X007 0x06055E20 (x007_partners_mark), which calls a HELPER in the dead tail of x007_target_pick's slot (x007_cf_marker,
 * 0x06058CE8), and X013 0x06086470 (x013_band_6_13): Coloured Friendships. The support markers the battle map puts on a turn
 * unit's partners keep their icon (the sword for support types 1-6, the shield for 7-13, the heart at level 4); at friendship
 * levels 1-3 the balloon gets a 2-texel border round the outside, no fill: level 1 purple (15-bit 20 / 4 / 31; yellow before 12 Dec 2026), level 2 hot pink
 * (31 / 13 / 22), level 3 red (31 / 2 / 2). Made at run time from the game's own marker frame in a 24 x 20 slot (the sheet's
 * directory entry, X005 sprite 0x187, is 24 x 20 while the marker is made); the heart is unchanged. A support type with no icon
 * (above 13, or none of 1-13), which made no marker, shows the shield as a placeholder. COLOUR_BLIND_PALETTE leaves the colours
 * as they are (no friendship palette decided). Catalog coloured-friendships (Quality of life: on by default) */
#ifndef OPT_COLOURED_FRIENDSHIPS
#define OPT_COLOURED_FRIENDSHIPS 0
#endif

/* X013 0x06082CE4 (x013_crit_roll): the original never rolls a special on a target whose record +0x46 is 1 (the objects:
 * barrels, statues); with the switch a barrel (monster 0x5F) takes the roll as any other target, so a special (Jubei's
 * Lethal Strike and the rest) can be performed on it. Statues and other objects as before. The owner, 12 Dec 2026: "allow
 * specials to be performed on barrels". Catalog barrel-specials (Quality of life). OPT(): a runtime flag on the PC */
#ifndef OPT_BARREL_SPECIALS
#define OPT_BARREL_SPECIALS 0
#endif

/* B Enters Doors (the owner, 12 Dec 2026: "when within 1 tile of a doorway in exploration mode, press 'B' to enter the
 * doorway instead of having to align. In case of multiple doors, just default to the resulting room with the lower
 * ID"): X008 x008_door_go: B (the cancel mask, unused in the field) with an exit cell among the 8 around the leader's, or
 * a door (a step-on cell whose event is walked against, as towns' and houses' doors are) there or under the leader: the
 * leader walks to the lowest such id, onto the exit or into line with the door and against it, so its event runs as
 * ever; nothing while A would talk to someone. Catalog b-enters-doors (Quality of life). OPT(): a runtime flag on the PC */
#ifndef OPT_DOOR_B
#define OPT_DOOR_B 0
#endif

/* Damage Estimate (the owner, 12 Dec 2026: the target's HP bar shows the expected damage of a plain attack, no variance,
 * after land effect, friendship, magic resistance and the rest, as a red section pulsing in and out at about 88 ticks;
 * heals on allies in the name band's green): X007 x007_target_pick (the player's pick only) works the amount out with
 * X013's exports 1 and 2 and X011 x011_gauge paints side 1's HP bar; decomp/include/damage_estimate.h. Catalog
 * damage-estimate (Quality of life), off by default. OPT(): a runtime flag on the PC */
#ifndef OPT_DAMAGE_ESTIMATE
#define OPT_DAMAGE_ESTIMATE 0
#endif

/* The HQ Bestiary (docs/BESTIARY.md): the 13 HQ scenes on S3HONJ.MPD (X1ASPI_H, X1BEERJI, X1DLMA2J, X1DLMA_J, X1DST_J,
 * X1FUTT_J, X1GL_J, X1HOW_J, X1LEMO1J, X1LEMO2J, X1LEMO3J, X1MAYA_J, X1OHRA_J) take the bookcase's talk entry without
 * its facing check (DATA_AT on each talk table's first entry) and sort the facing in its handler (hq_bestiary.h
 * HQ_BOOK_SIDE): the front asks the records question as before, the back opens the Bestiary (the overlay
 * decomp/s3/bestiary.c, built by tools/decomp/bestiary_build.py with the data tool's block, on the disc in place of the
 * dead X004.BIN and loaded at 0x06078000), a side opens the field menu as when nothing is found. The builder also puts
 * the map with the bookcase's back showing the front's books (tools/data/bestiary.py mpd) on the image. The Bestiary
 * lists each chapter's monsters (the title cards) in level order, those of no battle won yet as "?????"; a page per
 * monster (portrait or sprite portrait, the walking sprite, stats, magic, equipment and the drop, resistances) and its
 * record (STATUS / MAGIC / ITEM). "Met" is a battle won that places the monster (the save's battle-won flags): nothing
 * new is saved. Catalog hq-bestiary (a Tweak: off by default) */
#ifndef OPT_HQ_BESTIARY
#define OPT_HQ_BESTIARY 0
#endif

/* The Campaign select (22 Nov 2026; user, 14-20 Nov: "Start game leads to a StHA-style campaign list ... then Gabriel's
 * room", "Its own entry, at the top", "yes, as it is currently"; decomp/include/campsel.h, decomp/s3/campsel.c): the
 * Definitive's title opens the list of campaigns when Start is pressed. The title scene (X1OPMOV) loads the overlay from
 * the disc file CAMPSEL_FILE and calls it. Catalog core/campaigns/new-opening-menu (planned) */
#ifndef OPT_CAMPAIGN_SELECT
#define OPT_CAMPAIGN_SELECT 0
#endif

/* S2 X1BTL221 (battle 21, the Saraband Prison) 0x0605F0E8 (Egress and defeat): the battle's init copies the 13 force
 * members' records to the monster-pool records 149-161 and strips the 10 prisoners; Egress and defeat copy each backup's
 * weapon, accessory and four pack words back over the live record. A prisoner who had his things returned in the prison
 * (0x0605E50C, flag 0x2A0+index) and used a stat booster got the booster back with the boost kept, and Medion, 22 and 35
 * (never stripped) the same, and whatever a prisoner had found in the prison was lost. With the option Egress and defeat
 * merge: Medion, 22, 35 and a prisoner who got his things back keep their record (a used booster stays used); a
 * prisoner who did not (flag clear, or force nibble 0, whose flag the init set) gets the backup's weapon, accessory and
 * four items back in their places, and what he found and held there is set aside (a found weapon or accessory where
 * the backup has one, as the reclaim moves it), as is the stash of one who got his back (+0x38-+0x43 of the backup:
 * what didn't fit at the reclaim). What is set aside goes into free item slots, the rest to HQ (x002_depot_add, as the
 * victory slot sends the stash); an item HQ refuses (its count full) takes a free slot first, else it is left out: the
 * backup's own things never make way for a found one. One corner is left: the reclaim keeps the Saraband Key (0xE5) in
 * the bag and stashes one of the backup's items instead; held key, full bag and HQ refusing that item, it is left out.
 * Victory (0x0605F1CC, before the slot's depot sends): a prisoner whose things come back only there gets flag
 * 0x2A0+index as the field's reclaim gives it, so the slot sends what didn't fit his bag (the stash) to HQ, where the
 * original lost it. The Saraband Key stays as the reclaim keeps it. The user, 16 Nov 2026 ("Merge with any overflow going
 * to HQ, and if that's not possible then their originally-held items take priority"; "1. Keep the key, it's required to
 * access the prison again if egressing. 2. Overflow to HQ also."). The user, 17 Nov 2026: the corner stays ("1 - leave
 * it"); the order weapon, accessory, the bag's ("3 - keep that order"); on Egress and defeat the key held by a prisoner
 * who never got his things back stays in his bag, his last own item going to HQ when his own four fill it ("4 - held key
 * should stay in bag"); and when HQ takes anything on Egress, defeat or victory, a message ("2 - a message to
 * clarify"): the project's line prison_hq (data/text/added_lines.csv, a draft; tools/text/added_lines.py adds it to
 * the battle's bank in a build with the switch). BUGS_AND_FIXES; catalog bug-fixes/prison-glitch-fix.json. Scene C.
 * Definitive, in the presets */
#ifndef OPT_FIX_PRISON_GLITCH
#define OPT_FIX_PRISON_GLITCH 0
#endif

/* The retail debug code left out (the user, 23 Nov 2026, round 22: "strip debug by default, but it would be a Tweak the
 * user can enable if desired"; docs/DEBUG_FUNCTIONS.md). Every read of the debug byte 0x06023A1E (sf3.h DEBUG_ONLY) is 0,
 * so what its tests guard is not compiled: 1ST's load display, debug prints, frame-step pause and CD error lines, the
 * modules' debug prints and beeps, the button functions (X007 x007_debug_kills, X008's walk through walls, X014's
 * "Sousa" toggle and animation cut, X022's cutscene skip), the field's and the battle's way into the debug menu (X008
 * x008_field, X007 x007_map_look) with X018's tools, the debug camera (X044), the effects' debug line; X003's debug
 * menu (x003_debug_menu 0x0603ACC8, export 40) is an empty function; X013's action editor (X048's load, the override
 * words 0x06087F40-0x06087F48) is not compiled; and the task of the pad 2 code B + X + Z in Gabriel's room that sets the
 * byte (lib_xdisc.c sc_dream_0605E3D8) is not registered (each copy's file: S3, S1, S2 and the PD X1DREAM, PD X1BTLPRE,
 * X1F3BKUP; a scene library itself is not rebuilt for a switch by the S3 recipe), so nothing in play sets the byte and
 * play is the byte-0 play it was. The debug modules X046 and X048 stay on the disc, loaded by nothing that
 * remains. The builder sets it in every template that takes mods unless the Tweak "Retail debug mode" (catalog
 * tweaks/retail-debug-mode.json, its "off_switches") is on. Off: the original's code, token for token */
#ifndef OPT_STRIP_DEBUG
#define OPT_STRIP_DEBUG 0
#endif

/* The retail debug code's pad 2 code B + X + Z in Gabriel's room also read on pad 1 (the user, 23 Nov 2026, the mods sheet,
 * Retail debug mode: "Have the controller combination work for controller 1 since it's an enabled option so the controller 2
 * barrier is unneccessary"). The builder sets it with the Tweak (catalog tweaks/ease-of-use/retail-debug-mode.json "switches"),
 * which also leaves STRIP_DEBUG off. The task (lib_xdisc.c sc_dream_0605E3D8's copy: X1DREAM of S3 0x0605E3D8, S1 0x0605E3E0,
 * S2 0x0605E3D8, PD 0x0605E3D8; PD X1BTLPRE 0x0605E280, X1F3BKUP 0x0605E3B0) is replaced by the scene C's function that tests
 * pad 1's held word 0x060214AC for 0x150 as well. The task is registered without the Secret File flag 0x06023A10 too (X032's file list
 * sets it when it finds the "Secret File"; the user, 24 Nov 2026, round 28: "Yes, A"): with this switch the pad code works from pad 1 or pad 2 on any save.
 * (dbg7, the owner, 15 Dec 2026: "ideally can selecting it simply enable it instead of locking behind a code?") 1ST's s1st_main (0x0601019C)
 * sets the debug byte 0x06023A1E and the load display 0x06023AC2 to 1 where the original clears them (after the BSS clear; the soft reset
 * comes through it too), as the pad code sets them but without its SGL call 0x06009D0C(3, 6) and sound 0x246: debug mode is on from power-on
 * with no code entered, and the pad code finds the byte set and does nothing. Off: the library's function and 1ST's clear, token for token */
#ifndef OPT_DEBUG_PAD1
#define OPT_DEBUG_PAD1 0
#endif

/* (dbr, 4 Dec 2026) Room for the retail debug code beside the bigger switches (Wide monster ids, Extended specials: X003 had 15,396 bytes to place
 * against 15,400 free, X007 18 bytes over in the all-in-one). The builder sets it with the Tweak Retail debug mode (its "switches"), with STRIP_DEBUG
 * off. X003's debug menu (x003_debug_menu 0x0603ACC8) keeps its dispatch; its window and cursor loop (632 bytes) is X018's x018_dbg_pick, reached
 * through export 3 (x018_promote(pick, row): X003 passes (1, row) and takes the picked row back, the Prm tool itself is called with (0, 0)).
 * X007's x007_debug_kills is the one loop over the characters and the monsters (X007_TIGHT's shape), and X007_TIGHT is on with Wide monster ids.
 * The menu works the same. Off (the Base, no Tweak): the original's code, token for token.
 * (dbg8, 15 Dec 2026) Without the cartridge code block (CART_CODE off: every builder build of the Tweak) X003 still had no room for the menu's
 * dispatch (352 bytes; fitcheck S1, S2 and the all-in-one --sync with the owner's Definitive set: X003 200 bytes over), so X003's x003_debug_menu
 * is a call (12 bytes; X003 is then 8 bytes bigger than with the Tweak off): X018's export 3 with pick 2 shows the window and runs X018's own
 * tools (Scn, Flg, Prm, Itm, Snd, 12P, Cfg) in a loop, and the part that must outlive X018 (Sav and Lod load X032 over it at 0x06088000) is
 * 1ST's s1st_debug_menu (debug_room.h dbg_menu_resident; a HELPER at 0x06018330 in the dead tail of the sound library's sl_cmd85). With
 * CART_CODE the menu is the cartridge's (x03r, unchanged) */
#ifndef OPT_DEBUG_ROOM
#define OPT_DEBUG_ROOM 0
#endif

/* The debug hotkeys' page (9 Dec 2026, fu3; the user, round 37: "a debug menu window in the config covering all the hotkeys ... turned on/off
 * individually ... a single override in the main config menu"; round 40 H1 a: the three-button press (X + Y + Z, the pause today, the first-person
 * camera later) belongs to that press alone and the single-button hotkeys (Z, Y, X) fire only when exactly one of the three is held, with a
 * forgiving window; H2 a: no master code, debug is modded in or not, the override is in the config). With the retail debug code (STRIP_DEBUG off)
 * and OPT_CONFIG_PAGE: page 4 "Debug Hotkeys:" one row per hotkey (debug_hotkeys.h), page 2's master row. The builder sets it with the item
 * debug-menu (catalog tweaks/debug/debug-menu.json). Off: the retail debug code as it is, token for token */
#ifndef OPT_DEBUG_HOTKEYS
#define OPT_DEBUG_HOTKEYS 0
#endif

/* 1ST 0x0601293C (s1st_sound_pump, the effect branch): Quiet Walcuray. Walcuray's hum is sound effect 0x284 (song 0x84 of
 * the effect bank on song player 2: SND_EFSLOT), which S3's X1BTL304 (battle 4), X1BTL328 (battle 28) and the cutscenes
 * X1DESUTO and X1DESU02 start and nothing else plays. A valued switch, 0 off (the original's 100 %); otherwise 1 + the
 * volume in quarters: 1 0 % (mute), 2 25 %, 3 50 % (the default), 4 75 %, 5 100 % (the user, 26 Nov 2026, round 39 "a)":
 * "Walcuray's setting becomes 0/25/50/75/100, default 50"; until then 1 + tenths, 4 30 %). Before an effect starts on
 * player 2 its level
 * (the 68000 driver's player word +0x48, sound RAM 0x9A08: 127 as s1st_sound_init sets players 2-7 at start-up, each step
 * one total-level step of the chip, 0.375 dB) is set by command 0x05 (sl_seq_volume, no fade) when it differs: 127 less the
 * volume's attenuation (20 log10(100 / volume) / 0.375 steps: 50 % is 16 steps, -6 dB) for 0x284 in S3's own scenes (the
 * active bank S3), back to 127 for any other effect; mute stops player 2 instead of starting 0x284. Nothing else in the
 * game changes the effect players' level after the start-up (only players 0 and 1, the music and jingles, take volume
 * commands), so every other sound plays as before. The user, 11-13 Nov 2026 (the item sheet): "a volume setting with mute, 30 % by default". Catalog
 * tp-walcuray-be-quiet (Quality of life: on by default) */
#ifndef OPT_QUIET_WALCURAY
#define OPT_QUIET_WALCURAY 0
#endif

/* X003 0x060379D8 (x003_task, the writer: a message's wait for the button, codes 1 and 2): the click (effect 0x201) when the
 * button moves a message on to its next window is left out; every other 0x201 (choosing in a menu) plays as before. The
 * owner, 12 Dec 2026: "A mod for silencing the dialogue window progression sound specifically (the click on changing
 * windows, not anything else)". Catalog quiet-text-click (Quality of life, Menu / Audio). OPT(): a runtime flag on the PC.
 * 1 silent; 2 (the owner, 12 Dec 2026: "or replaces it with the 'swish' sound") effect 0x203, a window opening or closing */
#ifndef OPT_QUIET_TEXT_CLICK
#define OPT_QUIET_TEXT_CLICK 0
#endif

/* X003 0x060379D8 (x003_task, the writer: a message's wait for the button, codes 1 and 2): with a button held (0x060214AC &
 * 0xFF8) a finished page moves on in the first call that finds it complete. The original counts the stream's rec[4] up
 * while the button is held and moves on only past 19 (20 calls of the task, which runs every other V-blank: 38-40 V-blanks a
 * page, measured on the original Japanese S3, R6's Saturn image and the R5/R6 PC programs, P30); a tap moves it on at once
 * (no button: rec[4] = 20, so the next call with the button passes), unchanged. Yes/No questions, the writers' pauses
 * (codes 4-6) and every other wait unchanged. The owner, 15 Dec 2026, sheet P30: "B) - and don't have these ticked in
 * base." Catalog text-hold-advance (Quality of life; not ticked in the Base edition). OPT(): a runtime flag on the PC */
#ifndef OPT_TEXT_HOLD_ADVANCE
#define OPT_TEXT_HOLD_ADVANCE 0
#endif
#if OPT_QUIET_WALCURAY < 0 || OPT_QUIET_WALCURAY > 5
#error "OPT_QUIET_WALCURAY is 0 (off) or 1 + the volume in quarters: 1 0 %, 2 25 %, 3 50 %, 4 75 %, 5 100 %"
#endif

/* The Scenario 1 HQ bookcase (the user, 23 Nov 2026, the mods sheet: "Adds a bookcase to Synbios' HQ in the same place as later
 * scenarios"): S1's HQ map (the port's HONJIN.MPD) with S3's bookcase, read from the S3 disc's S3HONJ.MPD, in place of the two
 * crates at cells (28, 29) and (29, 29), where S2 and S3 have it (tools/data/bestiary.py mpd --plain, s1_hq_map with bestiary
 * False: S3's model and textures 30-32, its back as S3 has it). The S1 build's banks step puts the map on the image
 * (tools/decomp/banks_build.py hq_bookcase_files); with HQ_BESTIARY the Bestiary's map has the bookcase already. Since 24 Nov
 * 2026 (the user, round 29: "Yes, for now open up S3's records as placeholder. They likely won't populate properly due to
 * differing flags, but that's fine for now.") the two cells take the event type HQB_CELL_TYPE in both maps, and X008
 * (x008_search, x008_examine; OPT_SCENARIO_BANKS builds) opens S3's records when the leader examines them from the front:
 * S3's text of the records (X5JINMEI, file 0x300) at 0x00200000 and X025 (file 0x1DA) at 0x06078000, its export 0 run
 * (sorted with BOOKCASE_ORDERED), then the scene's own files loaded again (X002 export 1), as S3's HQ scenes do after their
 * question, which has no text in S1's banks; the back opens the Bestiary with HQ_BESTIARY, else finds nothing
 * (hq_bestiary.h HQB_RECORDS). Catalog scenario-1-hq-bookcase (Quality of life: on by default) */
#ifndef OPT_S1_HQ_BOOKCASE
#define OPT_S1_HQ_BOOKCASE 0
#endif

/* The Scenario 1 Town Guide (the owner, 12 Dec 2026: the markers S2 and S3 show on a button in towns, "a Unification mod, on
 * by default"): no C. The engine's guide (X008 x008_guide_task) reads each scene file's places table, empty in every S1
 * scene; the S1 build's scene link (tools/decomp/banks_build.py guide_append) appends the towns' places from
 * data/s1_town_guide.csv (16 town files: Headquarters, Church, Weapon Shop and Item Shop, the port banks' shared names
 * 0x960-0x963, each at the point in front of its door) and points header word 0x0605E060 at them. Catalog s1-town-guide
 * (Unification) */
#ifndef OPT_S1_TOWN_GUIDE
#define OPT_S1_TOWN_GUIDE 0
#endif

/* X017 0x06088248 (x017_member_list, export 0), 0x06088850 (x017_unit_view, export 2) and 0x0608AA88 (x017_status_page,
 * export 1): Reserves in town. Out of battle the field menu's member list, the status pages' paging and their friendship
 * list take X002 export 20's mode 0 (the force: the party and its reserve), as the HQ does under flag 0x22E, instead of
 * mode 1 (the active party alone); in battle (flag 0x103) mode 3 as before. Every bank's X017 build. Catalog
 * tp-reserves-available-in-town (Quality of life: on by default) */
#ifndef OPT_RESERVES_IN_TOWN
#define OPT_RESERVES_IN_TOWN 0
#endif

/* Reserves always accessible (the user, 26 Nov 2026, in chat and round 41: docs/DECISIONS.md; a Framework item, on with any
 * character mod). The active force is kept to the deployment limit of the next battle the story's flags lead to, 12 when
 * none is known (R2 a): reserve_limits.h's table per bank (the force's own table's usable "force member" slots of the
 * scenario's battles whose limit is below 12, in story order; the first whose won flag 0x380 + id is clear is the next),
 * read by X002 export 26 (x002_force_fit_export 0x0602A7B4: 12 asked = that limit; 0x100 + n = exactly n; 0x200 = the
 * limit returned, nothing moved), export 23 (x002_force_join 0x0602A6D0: a joiner goes to the reserve at the limit) and
 * export 24 (x002_reserve_leave 0x0602A730). Over the limit the lowest effective levels go to the reserve, never the
 * leader (game state +0x100) or Gracia (31); under it the reserve's highest levels come in (x002_force_fit, R3, R4, R5).
 * X012 x012_battle_deploy (0x06074BF8) brings a controlled force (+0x102) over its table's usable slots down to them by
 * that rule before deploying, so the level rule holds when the HQ wasn't visited (never fills: the HQ does, as now). S3's X026 (the HQ's Reserves screen) scrolls the reserve a row of
 * three at a time (R11 B): x026_cursor_move past the bottom / top row, arrows on the reserve window, the whole reserve
 * listed in SORT_TMP (the depot's merge buffer). The PD's X026 (Battle Mode) opens with the force fitted the same way
 * (its chosen members kept, the rest filled by level, R10 B). Order stays the id order (R6). Catalog
 * reserves-always-accessible (Core > Framework) */
#ifndef OPT_RESERVES_ALWAYS
#define OPT_RESERVES_ALWAYS 0
#endif

/* X002 x002_main (0x0602C7E4): the battle preparation screen (the user, 26 Nov 2026, and round 42's answers BP1-BP22,
 * docs/DECISIONS.md; decomp/include/battle_prep.h). In a battle's load, after a field scene and for a fresh battle (flag
 * 0x109 clear), unless Start is held, X002 loads the first part of the builder's file _BPREP.BIN (its id BPREP_FILE) into
 * the field's overlay slot and calls it: the overlay (decomp/s3/bprep.c) shows the scenario's widened Lookover tower
 * view, made at build time from the player's S1 disc, with the force's portraits over it (step 2, 27 Nov 2026): the
 * members the battle's own limit allows are chosen (the game's deployment to start with, the leader and Gracia locked),
 * "Are you ready for battle?" leaves it, the force is written (X002 export 22) and X012 x012_deploy_members (0x06074CD0)
 * deploys the picks in the order chosen (BP22, battle_prep.h BPREP_PICKS); the VDP2 registers and colours it changed
 * are put back (not the random seed: round 45, BPS2 b). Step 3 (27 Nov 2026): the member window under the grid (X026's
 * x026_info_draw in the mockup's places: max HP / MP dropped, ITEM and the bag's icons from ITEM_CG.DAT, which the screen
 * reads to X014's backdrop scratch 0x002E0000), the item cursor on the menu button (A), a bag item put on by the game's
 * equip rules (x008_equip_ask: X002 exports 42, 45, 66, the worn piece's item row +3 bits 0 and 3), and BP17's stat
 * flicker (X003 colours 19 and 20 added, put back). Round 47 (27 Nov 2026): always the user's buttons (BPS4: C, B, A,
 * Start; not the game's button settings), X021's own Yes / No question under "Are you ready for battle?" (BPS5 B: its
 * icons copied from the player's S3 disc into the file), every window 16 lines lower (BPS5), members without HP greyed
 * (BPS7: palette 3's greys, refused), the story's locks per battle from the file's table (BPS8 A: S1 25 and 28, S2 47,
 * 51, 54-58, 61 no screen, 63, 68). Rounds 48-49 (28 Nov 2026): the grid 2 rows of 8 scrolled a row at a time (BPS15),
 * the screen laid out as the 2 x 8 mockup inside the shown lines 8-231 (grid frame 14-92, member window 93-173, room
 * for the storage bar), ITEM the bank's message 0x9B (BPS14 B), S2 47's Zero a guest (BPREP_LOCK_GUEST: the battle's
 * own code places him off the table, so one over the table's limit and written last). Step 4 (28 Nov 2026): the storage
 * bar under the member window (round 49 A: lines 174-209; the depot's kinds as X026's withdraw lists them, 10 a page, a
 * count above 1 in X003's small digits, none for 1), two-press swaps (BPS9: pick, then the second place; marked by a box
 * or, with no X003 cursor free, a blink) by the game's rules (x008_equip_ask, x026_deposit / x026_depot_full; BPS10: a worn
 * piece to an empty bag slot or the bar's empty cell), L / R and the bar's ends turn its pages (BP16), passing to another
 * member (BP19: Up from the items to the portraits, A or C drops it in their bag or, full, opens theirs for an exchange
 * as x008_item_give); the file's first 0x4000 bytes (was 0x3000). Round 50 (28 Nov 2026): Left / Right past a
 * row's ends go on to the previous row's last member or the next row's first (BPS19 B); the member window's text and
 * icons 3 lines higher, MAGIC / EQUIP / ITEM centred over their icons; BPS17 A (the story's kept-out refused, the
 * battle's own fill after the screen kept). Step 5 (the cases) follows.
 * 13 Dec 2026 (the owner, R4: the screens "should come right before the battle transition itself, after every scene before it
 * is done"): X002 x002_main only arms the screen at the battle's load (BPREP_ARMED in BPREP_PICKS's first word: after a field
 * scene, or a chain's second part unless BATTLE_PREP_PARTS is 1); X007 x007_battle opens it after the battle's opening (header
 * slot 4, the pre-fight talk) and before the deployment and the map's fade-in: a fresh battle, not a held split battle's
 * continuation, Start not held at that moment, the force outnumbering the slots (counted after the opening). As it leaves, the
 * overlay reads X013-X015 back, redoes X014's backdrop (exports 62-64: VDP2 B1, palette 5) and reads the map again when it
 * reaches into 0x002E0000; X007 reads X012 back. With the switch on, X007's tight rewrites apply (X007_TIGHT). First-turn
 * lines (header slot 6: S1 108, S3 310, 328) stay after the screen.
 * Catalog battle-preparation (Quality of life) */
#ifndef OPT_BATTLE_PREP
#define OPT_BATTLE_PREP 0
#endif

/* X002 x002_main (battle_prep.h BPREP_FINAL / BPREP_DUNGEON, x002_bprep_wanted), Battle preparation's setting for the two-part
 * battles (the user, 27 Nov 2026, round 42, BP7: "Skip the ruins/trials dungeons, they only have it at the start. Have one
 * version that skips the two part battles you've listed, another that skips none, and the default that skips just the final
 * battle ones."), a VALUED switch used with BATTLE_PREP: 0 the default (the screen also opens before the second part of the
 * two-part battles, which a battle's end leads into with no scene between, except in the final battles, BP6: S1 28-29, S2
 * 68-69, S3 108-109), 1 the second parts have none (the screen opens only after a scene); the final battles never open it (round 99 BPR2 B). (Round 100 BPR6 A: the third choice, "none skipped", equal to 0 since BPR2, is gone.) 2 "Always" (the user, 12 Dec 2026): before every battle with no exceptions (battle_prep.h BPREP_ALWAYS). The dungeons' floors after the first never have it (all three). Catalog battle-preparation's setting "parts" */
#ifndef OPT_BATTLE_PREP_PARTS
#define OPT_BATTLE_PREP_PARTS 0
#endif

/* X017 0x0608BED8 (x017_page_friends, parts 0, 1 and 3): Friendship Counter, a VALUED switch: 0 off, else the mode the
 * build gives by default, 1 the points beside every name, 2 the selected pair's beside the level name. The mode in effect
 * is read at run time (qol_runtime.h: game state +0xF7 bits 0-1, the in-game config page's; 0 there is this default).
 * Mode 1: the status pages' Friendship page lists the other members; beside each name, the pair's friendship points (X002
 * export 28, the triangle at 0x060304E0: 0-100 in play, level thresholds 0/10/20/30/45) as three characters at the fixed
 * advance 8, right-aligned at x 200-224 of the page window (the list's names start at 0x87; the widest S3 name, Murasame,
 * ends at 197). Mode 2 (the 12 Nov mock-up): only the selected pair's points, right-aligned in the level name's window
 * ("Ally   2"); a name and number that would meet (Soulmate, 52 px, beside two digits) put the name at x 0. Every mode:
 * the level name in its level's colour, white (7), teal (text_icons.h TI_TEAL, 17), the default blue (5), hot pink (3)
 * and Soulmate the colour the battle message gives it (23, the shade task's cycle): the level name's own colour codes
 * replaced (export 29 expands it, export 15 prints it). The user, 24 Nov 2026 (round 28): "it just shows the friendship
 * number next to the name on the friendship list in status"; round 29: "can we have both as mutually exclusive?",
 * "order from lvl0 - white, teal, default blue, hot pink, multicolour scrolling for Soulmate (same effect as is used when
 * the Soulmate status is attained in the battle message window)". Every bank's X017 build; X003's extra colours
 * (text_icons.h TI_COLOURS). Catalog friendship-counter (Quality of life: on by default; setting place) */
#ifndef OPT_FRIENDSHIP_COUNTER
#define OPT_FRIENDSHIP_COUNTER 0
#endif

/* X025 0x06078058 (x025_bookcase, export 0): Bookcase ordered. Once the shown entries are copied (their conditions
 * checked, versions left out), each section's entries are sorted by their list names as the list draws them: a
 * character's name from its record (so a name the builder changes sorts by the new name), a label's message as X003
 * expands it (export 30); A-Z folded to a-z, 15 characters, stable (equal names keep the table's order). The names are
 * kept in the module's 8 KB portrait buffer (0x060BA000) until the first page clears it. The sections stay (the leaders
 * first: Julian, Medion, Synbios; then the Japanese kana rows, 10 tabs). The user (12-13 Nov 2026, the item sheet):
 * alphabetical by the translated names, sorted within each section, the current sections for now; 24 Nov 2026 (round
 * 28): "build now". Every build of X025 (S3's; the scenario builds' HQs load the engine's X025). Catalog
 * tp-bookcase-ordered (Quality of life: on by default) */
#ifndef OPT_BOOKCASE_ORDERED
#define OPT_BOOKCASE_ORDERED 0
#endif

/* X025 (the HQ bookcase; 15 Dec 2026, bc7, the owner's standing decision: all bug fixes): every letter of a page drawn. The five
 * bookcase windows' frames take 40 of X003's 256 elements (one a letter, a frame part or an icon), and a long page needs more
 * than the 216 left: x003_elem_alloc found none and the page's last letters were lost (measured with the owner's save
 * SFORCE33_03, emu/bookcase_play.py: Synbios's text its last '.', Rainbloods's list "ds"; 2 of 103 pages with the expanded
 * bookcase, 4 without). With the switch X025 lends (bcp_lend, its own code since 15 Dec 2026, hqs9; X039's x039_bcp_lend until
 * then) and calls two functions in X039 (x039_bcp_clear / _restore, resident wherever X025 runs; X025's own room could not hold
 * them) that move the frame parts' records out of the pool, over X025's source table
 * (dead once copied), while the bookcase is open; their 40 elements are lent by X003's own empty-list fallback only where a
 * letter would have been lost, and put back before the windows close, so every other letter, and the free list after the
 * bookcase, is the original's (decomp/s3/x025.c, "Bookcase pool fix"). X003 unchanged. docs/ENGINE_NOTES.md "X003's pool".
 * Off, X025 and X039 are byte-identical. Catalog core/bug-fixes/bookcase-pool-fix.json */
#ifndef OPT_FIX_BOOKCASE_POOL
#define OPT_FIX_BOOKCASE_POOL 0
#endif

/* X025 (the HQ bookcase): Bookcase sections, the expanded bookcase's new sections (the owner's bookcase.xlsx, 6 Dec 2026:
 * Heroes, Nobility, Synbios Army, Republican Army, Medion Army, Imperial Army, Julian Army, Others, Beasts, Vandals,
 * Unknown). The table's rows (0x06078C24, 198 x 16 bytes) in the sections' order, written over X025's own as data
 * (bookcase_sections_gen.h, tools/builder/bookcase_sections.py from the player's disc and data/bookcase_sections.csv:
 * game data, made for each build); x025_section_labels (a HELPER at 0x06078560) draws the sections' labels from
 * message 0x426 one line a section (data/text/shared_lines.csv bc_sections), each centred in its 28-pixel tab, and the
 * tab cursor is 22 wide to hold them. The copy, the conditions and the versions are the original's. With BOOKCASE_ORDERED each new section is sorted
 * by name; without it the sheet's order stays. Catalog bookcase-sections (Quality of life) */
#ifndef OPT_BOOKCASE_SECTIONS
#define OPT_BOOKCASE_SECTIONS 0
#endif

/* (6 Dec 2026, bks2) Scenario 2's HQ bookcase: its own records with its own text, as the original S2 shows them. S2's HQ scenes load
 * S2's records text (its file 0x2EA, X5JINMEI) and S2's X025 (0x176), which the bank maps to the port's _2T02EA (S2's X5JINMEI made a
 * field bank of S3's layout for S2's Gabriel, title and ending scenes: its 0x425 on are S3's shared item strings, S2's records are
 * not in it) and to the engine's X025 (S3's table and message bases): the tabs, labels and records read item names and descriptions.
 * With the option the S2 bank's build step (tools/decomp/banks_build.py `s2_bookcase_files`, from the player's S2 disc) makes
 * _S2X025.BIN: the image's X025 with S2's 137 rows (its characters in the unified roster's ids, charmap.py) and -1 rows to the
 * 198th, and S2's NPC portrait offsets (FACE_OFFS2, 0x0607A5C4); _S2JINM.BIN: the _2T02EA bank's strings to 0x424 and S2's
 * records' strings at S3's X025 ids (0x425 the name, 0x426 the tabs, 0x427-0x42A the labels, 0x42B / 0x4E6 / 0x535 / 0x5F0 /
 * 0x64E / 0x6AD + n), S2's own n kept; _S2F64J.DAT: S2's FACE64J.DAT (its NPC portraits). The bank swaps X025 and FACE64J.DAT
 * (S3's 0xD1, which only X025 reads) for them and maps S2's 0x2EA to _S2JINM.BIN (only the records' handlers load it). In C: the
 * copy (x025_bookcase) ends at a row whose portrait is -1. Catalog s2-bookcase-fix (Core > Port fixes) */
#ifndef OPT_FIX_S2_BOOKCASE
#define OPT_FIX_S2_BOOKCASE 0
#endif

/* X003 0x060392F0 (x003_open) and 0x060398B4 (x003_expand), and the description sites (banks.h BANK_ITEM_DESC_MSG: X011,
 * X017, X021, X023, X026, X027, X032 and the PD's X032): Weapon rank. A weapon's description (its item row, X002 export
 * 41: type 10-99) shows the weapon's attack rank (+8) and spell rank (+9) as letters, "(A/B)": rank 1 C, 2 B, 3 A, 4 S
 * (no item has it; shown if one ever does), 0 "-", put in before the description's first space or at its end, so
 * after the weapon type it starts with ("Rod (A/C) - Dispel L1", "Knife (C/-)"); accessories and other items as before.
 * The sites name a description by its mark (0x6200 + id, as the scenario banks do) with the switch; x003_open resolves
 * it to S3's message (0x3A6 + id) or the bank's text and keeps the ranks in its open flag 0x0603B6D8; x003_expand puts
 * the letters into the code buffer, so the windows that measure the descriptions (X003 exports 29 / 30) size them with
 * the ranks. The user (12-13 Nov 2026, the item sheet): the weapon's own attack and spell ranks, in its description
 * text only, as letters, S displayable, nothing for accessories; 13 Nov a spell rank of 0 as "-"; 24 Nov 2026 (round
 * 28): C / B / A confirmed, attack rank 0 a dash too. Catalog weapon-rank (Quality of life: on by default) */
#ifndef OPT_WEAPON_RANK
#define OPT_WEAPON_RANK 0
#endif

/* The item descriptions shortened (the builder's Item descriptions; the user, 24 Nov 2026, round 29), a
 * VALUED switch: 0 off; 1 shortened, a cursed item's curse as the curse icon after the description's "- "; 2 shortened,
 * a cursed item's name in purple. A build step (tools/text/item_text.py, from decomp_image.py and banks_build.py image):
 * every text bank's item descriptions (0x3A6 + item) with Critical -> Crit, Counter -> Cntr, Attack -> Atk (not the
 * spell), Defense -> Def, Agility -> Agi, the element names of a resistance as their icons, "Cursed" taken out (2: the
 * name 0x51C + item in colour 18), the bank's icon block added and its context table laid out tight (x5lib.compact: the
 * bank grows 80 bytes at most, within its sectors and work RAM-L's 0x0020B400). In X003: the extra colours and the icon
 * codes (text_icons.h). The user: "If we can substitue the names of Elements for Elemental icons, and reword all
 * descriptions with Critical as Crit and Counter as Cntr, Attack/Defence/Agility as Atk, Def, and Agi, that would also
 * help. For Cursed weapons, if we remove 'Cursed' from the description and instead 1) try the cursed status icon
 * appearing after the "- " (dash and space) in the description, 2) try with the weapon name being coloured purple." The
 * element icons are Scenario 1's (the user, 24 Nov 2026: "these are from the Scn1 status window - can we use these as
 * default elemental icons for the purpose of unit resistance displays and item descriptions?"), read from the player's
 * S1 disc. Catalog item-descriptions (Weapon Rank's setting until 12 Dec 2026) */
#ifndef OPT_WEAPON_TEXT
#define OPT_WEAPON_TEXT 0
#endif

/* X017 0x0608B9CC (x017_page_magic, part 0): Resistance Icons. The spells page's resistance rows ("MAGIC" and the six
 * element names, "DEF" and their values) become a row of the element icons (text_icons.h: Fire, Ice, Spark, Wind, Earth,
 * Light, Dark; Earth's icon is a stand-in made at build time from S3's Mithril item icon (tools/text/earth_icon.py); without the S3 art "Erth") and the values below them, eight columns of 27 pixels from x 4
 * (the eighth left free for a later element), the values from record +0x8E-+0x93 and Earth's +0x8D (the resistances
 * the Bestiary shows, in its order). A bank without the icon block (the Japanese text, no S1 disc linked) keeps the
 * original rows. The user, 24 Nov 2026: "replace the 'Magic Resistance' text line with an icon line, leaving more room
 * for the values for all 7 elements on the lower line (and leaving room for the 8th which I think would be a Poison
 * element as part of the spell pack mod, but that's down the line)". Every bank's X017 build; the text step adds the
 * icon block (tools/text/item_text.py). Catalog resistance-icons (Quality of life) */
#ifndef OPT_RESISTANCE_ICONS
#define OPT_RESISTANCE_ICONS 0
#endif

/* X017 0x0608BDA0 (x017_page_class, part 0): Weapon XP. The status pages' ITEM page shows the weapon skill's points
 * (the skill entry's u16 at +2, X002 export 53) with its level under LV as "points/level", numbers only, no cap: the
 * user's 12 Nov 2026 mock-up (Work/mockups/weapon_xp_mockup*.png: "126/1", right-aligned, its last digit 3 px right of
 * where the level stood), chosen 26 Nov 2026 (round 37: "A)", build as mocked up). The user, 11 Nov 2026: "Don't show
 * cap, just [current value/current level]. Numbers only. Nothing on HQ screen or members list, just status." Every
 * bank's X017 build. Catalog weapon-xp (Quality of life) */
#ifndef OPT_WEAPON_XP
#define OPT_WEAPON_XP 0
#endif

/* X017 0x0608D640 (x017_npc_face), 0x0608D690 (x017_face_draw); X022 0x0607387C (x022_portrait_open_face), 0x06074C44
 * (x022_face_status); X002 0x0602B918 (x002_portrait, export 67): Sprite Portraits. A unit with no portrait gets its
 * sprite portrait wherever the game draws a unit's portrait: X017's battle summary (the free-look cursor on a monster
 * or boss), member list and status pages, and the message window when a monster, boss or guest speaks (an actor that
 * is a battle unit, ids 128-191, or one drawn with a battle unit's sprite; townspeople's sprites keep none). Made at
 * run time from the unit's map sprite (sprite_portrait.h): the still pose facing east-south-east, its drawn pixels
 * enlarged 1.5 times and centred in the 64 x 64 portrait on the window's background, the colours as a 15-bit picture
 * (X017) or a still 8-bit face (X022); nothing read from the disc, no file added. The user, 11 Nov 2026 (item 25):
 * "Sprite portraits are sprites slightly enlarged on a background, facing East/South East East. Only units with no
 * portrait. All screens where a portrait would be used."; 26 Nov 2026 (round 37, "A)"): "Everywhere the game draws a
 * portrait for a unit, dialogue included: a monster, boss or guest who speaks gets its sprite portrait in the message
 * window (townspeople excepted)." Every bank's X002, X017 and X022 build. Catalog sprite-portraits (Quality of life) */
#ifndef OPT_SPRITE_PORTRAITS
#define OPT_SPRITE_PORTRAITS 0
#endif

/* Leaders Speak (the user, 25 Nov 2026, round 35, playtest P9: "this should be a QoL patch: Leaders Speak, which uses
 * the known text (seen when playing from other perspective) and fills in the ..... when you're controlling their leader.
 * Prioritise Scn3>2>1 in case of conflicts."). A build step: tools/text/leaders_speak.py (from
 * tools/decomp/banks_build.py `image` and the all-in-one's all_dirs, after the item text step) fills each silent
 * ". . . . . . ." line of the scenario's own hero in a conversation two heroes share with that hero's line from another
 * scenario's version of it (data/text/leaders_speak.csv, message ids only: S3's version first, then S2's, then S1's),
 * read from the player's discs. Round 39 (26 Nov 2026, "a)": "Synbios says Scenario 2's line that matches your
 * answer"): three of Synbios's silences follow a Yes/No; the line takes S2's Yes line and the step appends S2's No line
 * to the bank, which S1's scene C shows for a No (x1btl115.c, x1twn108.c, x1twn08b.c: LS_NO_MSG*). Catalog
 * leaders-speak (Quality of life) */
#ifndef OPT_LEADERS_SPEAK
#define OPT_LEADERS_SPEAK 0
#endif

/* X007 0x060568B0 (x007_map_return) and X022 0x060706A8 (x022_end): Battle camera memory. Before a combat scene x007_battle
 * keeps the battle map camera's yaw (X005's CAMERA_ANGLES + 2) in game state +0x116 less 0x800; after it x007_map_return set
 * the yaw to that + 0x400, so every combat scene turned the view 0x400 (5.6 degrees) off the player's; the zoom (camera mode
 * GS +0x11E, the X button's 0-2) is kept there (x007_battle sets flag 0x137, so X005 export 31 leaves it). With the switch the
 * yaw is put back as it was (+ 0x800). A cutscene's end (x022_end) calls export 31 without flag 0x137, which set the zoom to
 * 0: in a battle (flag 0x103) a zoom of 0-2 is kept. A cutscene still leaves the yaw where its script turned the camera;
 * the first-person view (OPT_FIRST_PERSON, mode 3) ends at a cutscene as before. Catalog camera-memory (Quality of life: on
 * by default) */
#ifndef OPT_CAMERA_MEMORY
#define OPT_CAMERA_MEMORY 0
#endif

/* Items retain value (a Tweak; the user, 26 Nov 2026, round 37: "the setting is the part of the price you lose when
 * selling: 25 % as the original (3/4 back), down to 0 % (the full price back), in 5 % steps; buying prices unchanged"):
 * the share of an item's price (item row +0) a sale pays, in %. 0 is the original's 3/4 (rounded down), the builder's
 * default 25; 80, 85, 90, 95 and 100 the settings 20 to 0 % lost (rounded down, as the original). Every place a selling
 * price is worked out: X023's selling (x023_sell 0x060795A4: the offer +15 / +18 and the gold), the old piece offered back
 * when a bought one goes on (x023_sell_old 0x06079ED4: +41 and the gold) and the item window's price in the sell mode
 * (x023_item_info 0x0607BC80, mode 1). X027's copy of the item window is never called in that mode (the blacksmith passes
 * 0 and 4), the depot (X026) neither buys nor sells (but HQ_SELL's sale, below, pays this share too), and S1's and S2's
 * shops run S3's X023 (their bank builds), so nothing else pays for an item. Catalog tweaks/ease-of-use/items-retain-value
 * (setting loss) */
#ifndef OPT_SELL_RETURN
#define OPT_SELL_RETURN 0
#endif
#if OPT_SELL_RETURN != 0 && (OPT_SELL_RETURN < 75 || OPT_SELL_RETURN > 100)
#error "OPT_SELL_RETURN is 0 (the original's 3/4) or the % of the price a sale pays, 75 to 100"
#endif

/* X026 x026_depot_pick (0x0607CE58) and x026_withdraw (0x0607A70C, export 2): Sell from HQ storage (Features > Quality of life since
 * the owner's round 94 HQS1, on by default as that folder's items; the owner's Skills sheet, 6 Dec 2026: "New QoL feature - HQ can
 * sell items if selecting with X."; plan K16, its own item, independent of the Skill Tree). In the depot's item list (the withdraw's: the HQ menu's
 * Take) the X button (raw pad bit 0x40, tested after confirm and cancel) offers the item under the cursor for sale: the
 * shared line hq_sell asks with the item's name and the price a shop pays (3/4 of item row +0, or SELL_RETURN's share; capped
 * at 999,999); Yes takes one copy out of the depot (X002 export 75), puts a rare item (row +3 bit 4) into the deals as a shop sale does
 * (export 50) and adds the price to a pending total with the shop's sale sound 0x276; No changes nothing. The total is paid into the gold
 * (0-999,999) at the next scene change, with a window "Items sold: (n) gold." (round 94 HQS1, round 96 HQS2 A: decomp/include/hq_sell.h,
 * X002 x002_main, X039's pin x039_hq_leave; the add inline in X026 since 15 Dec 2026, hqs9). An item worth nothing (a
 * price of 0: key items, the Unicorn Horns ...) is refused with the shared line hq_no_sale. The deposit's lists (a member's
 * hands and bag) don't take X. Catalog features/quality-of-life/hq-sell */
#ifndef OPT_HQ_SELL
#define OPT_HQ_SELL 0
#endif

/* Control Domaric, his Guards, Rogan and Melinda (four Tweaks; the user, 26 Nov 2026, round 37: "A), unless the character
 * (Domaric/Melinda/Rogan) has been added by a mod, in which case they're treated as a full party member for their
 * temporary stint"; A: "Control only: you choose their moves, attacks and spells; they earn no EXP, don't level up and
 * can't trade items with the force; nothing carries past the battle"). The guests are monster units the game moves itself:
 * S2's AI allies of side 6 (record +0x97) in its battles 22-26 (X1BTL222-226 on S3's engine: banks.h BANK_BATTLE_S2) -
 * Domaric (S2 monster 0x59, 0x73), Rogan (0xB2, 0xB9) and the Royal Guards (0x0B, 0x83) - and Melinda (S3 monster 0x76),
 * a side-0 ally with the AI flag (+0x96) in S3's battles 9-13 (not in an S1 or S2 battle, where 0x76 is the Masked Monk).
 * With the switch, x007_battle's control test (0x0605A792: side 0 or 7, no AI flag, no confusion +0x9F, +0xA4, +0xA8)
 * also gives that unit to the player: x007_player_turn instead of x007_ai_turn, as the debug "control monsters" flag 0x12E
 * does for every unit. A status that takes the control away (+0x9F, +0xA4, +0xA8) still does. A monster unit never earns
 * EXP or weapon EXP (X013 x013_is_character: ids 0-59), can't give or equip items (x007_player_turn refuses ids above 59)
 * and is no receiver of a gift (X012 x012_list_adjacent lists ids up to 127), and its record is set up afresh at each
 * deployment: nothing more is needed for A. Catalog tweaks/ease-of-use/control-domaric, control-domarics-guards,
 * control-rogan, control-melinda */
#ifndef OPT_CONTROL_DOMARIC
#define OPT_CONTROL_DOMARIC 0
#endif
#ifndef OPT_CONTROL_GUARDS
#define OPT_CONTROL_GUARDS 0
#endif
#ifndef OPT_CONTROL_ROGAN
#define OPT_CONTROL_ROGAN 0
#endif
#ifndef OPT_CONTROL_MELINDA
#define OPT_CONTROL_MELINDA 0
#endif
/* (3 Dec 2026, the user, round 84, DK1: "There should be an individual tweak for all of the mentioned characters. If the
 * player also installs the relevant character mod, that mod would need to prevent its related Tweak switch from turning
 * on.") Two Tweaks more, for guests that are CHARACTERS of the game (not monsters): Donhort (character 32), the AI ally
 * of S2's battles 54-60 (X1BTL214-220: a guest slot, code 0x5B, side 0, which X012 x012_deploy_monsters gives the AI flag
 * +0x96) and Kahn (character 10), the guest of S1's battle 11 (X1BTL111, the graveyard: the same slot kind). The control
 * test gives the unit to the player as for the monsters above; as a character he earns EXP, levels and uses items as the
 * game lets a guest of his kind (X013 x013_is_character, ids 0-59, takes no note of the AI flag), so nothing else is
 * touched. A mod that adds one of these characters for the guest (manifest "guest_characters") makes that character a full
 * member for the stint (OPT_GUEST_CHAR_* below, round 37) and prevents the Tweak: the builder refuses the pair (catalog.py
 * guest_blocks, round 84 DK1).
 * Catalog tweaks/ease-of-use/donhort-control-in-sc2, kahn-control-in-graveyard */
#ifndef OPT_CONTROL_DONHORT
#define OPT_CONTROL_DONHORT 0
#endif
#ifndef OPT_CONTROL_KAHN
#define OPT_CONTROL_KAHN 0
#endif
/* ... and the mod exception: 1 + the engine id of the character a mod adds for that guest (its manifest's
 * "guest_characters", docs/BUILDER_MODS.md; the builder sets it whenever such a mod is on, its Tweak then being blocked), 0 none. That
 * character is a full member of the force when the game deploys it as a computer-controlled guest (a side-0 guest slot,
 * code 0x5B, gives it the AI flag +0x96, X012 x012_deploy_monsters): the control test gives it to the player, and its own
 * record earns EXP, levels up and trades items as any member's (X013, x007_player_turn), all kept. Putting the
 * character in the guest's place (the battle's placement and its scene's checks of the guest's unit) is the mod's data */
#ifndef OPT_GUEST_CHAR_DOMARIC
#define OPT_GUEST_CHAR_DOMARIC 0
#endif
#ifndef OPT_GUEST_CHAR_ROGAN
#define OPT_GUEST_CHAR_ROGAN 0
#endif
#ifndef OPT_GUEST_CHAR_MELINDA
#define OPT_GUEST_CHAR_MELINDA 0
#endif
#ifndef OPT_GUEST_CHAR_DONHORT
#define OPT_GUEST_CHAR_DONHORT 0
#endif
#ifndef OPT_GUEST_CHAR_KAHN
#define OPT_GUEST_CHAR_KAHN 0
#endif

/* Rogan joins Medion's force (the user, 9 Dec 2026, docs/DECISIONS.md "Rogan joins"; catalog characters/rogan-joins-medion).
 * Scenario 2, chapter 5, the departure from Saraband (X1BTL63, scene 160, entry 5), saved branch only (event flag 0x518,
 * set by S1's ship key): Domaric and Rogan speak the project's two lines (data/text/added_lines.csv rogan_domaric,
 * rogan_reply), Rogan nods, joins ("{Rogan} the {General} joins the force!", X022 11), Domaric nods; Domaric and Fiderit
 * move as before and Rogan stays where he is, turned to Medion. His record is made first (rogan_joins.h: id 41, class
 * 0x5E, level 5, the guest's numbers, support Attack, weapon experience from one data row) and the joined flag
 * ROGAN_JOINED_FLAG (0xFBD) set: it hides him as flag 0x518 clear does in the Airo pub (X1AIROIN), the Swampland throne
 * room (X1SUWAN) and the Storich office (X1ST2IN2), and clears his guest slot in battles 23-26 (X1BTL223-226: he deploys
 * from the force). Off: every scene builds byte-identical. Builder: the mod names guest_characters {"rogan": 41}, so
 * Control Rogan is refused with it */
#ifndef OPT_ROGAN_JOINS
#define OPT_ROGAN_JOINS 0
#endif

/* The films (the builder's Films section, below Bug fixes; the user, 20 Nov 2026: "we will need to have the FMVs as
 * their own section underneath Bugfixes in the builder, all optional ..., with the opening randomly choosing from any
 * opening FMV that have been selected. Ending FMVs would also be optional. Only S3 ending FMV would be played during
 * Synchronology campaign."). Each FILM_* switch is one film of one disc, read from the player's disc at build time;
 * no C tests them: the image step places the files (tools/disc/films.py, tools/decomp/banks_build.py image). Catalog
 * core/films/. OPT_FILM_PICK is set by the build itself (never a catalog item) when the openings or the logos chosen are
 * not exactly one each: X002's opening (x002_opening) then picks one of FILM_OPEN_ID0.. / FILM_LOGO_ID0.. (FILM_OPEN_N,
 * FILM_LOGO_N of them, up to 3; 0: none played) at random */
#ifndef OPT_FILM_OPEN_S1
#define OPT_FILM_OPEN_S1 0
#endif
#ifndef OPT_FILM_OPEN_S2
#define OPT_FILM_OPEN_S2 0
#endif
#ifndef OPT_FILM_OPEN_S3
#define OPT_FILM_OPEN_S3 0
#endif
#ifndef OPT_FILM_LOGO_S1
#define OPT_FILM_LOGO_S1 0
#endif
#ifndef OPT_FILM_LOGO_S2
#define OPT_FILM_LOGO_S2 0
#endif
#ifndef OPT_FILM_LOGO_S3
#define OPT_FILM_LOGO_S3 0
#endif
#ifndef OPT_FILM_END_S1
#define OPT_FILM_END_S1 0
#endif
#ifndef OPT_FILM_END_S3
#define OPT_FILM_END_S3 0
#endif
#ifndef OPT_FILM_NONE
#define OPT_FILM_NONE 0
#endif
#ifndef OPT_FILM_PICK
#define OPT_FILM_PICK 0
#endif
#ifndef FILM_OPEN_N
#define FILM_OPEN_N 1
#endif
#ifndef FILM_OPEN_ID0
#define FILM_OPEN_ID0 0xC8
#endif
#ifndef FILM_OPEN_ID1
#define FILM_OPEN_ID1 0xC8
#endif
#ifndef FILM_OPEN_ID2
#define FILM_OPEN_ID2 0xC8
#endif
#ifndef FILM_LOGO_N
#define FILM_LOGO_N 1
#endif
#ifndef FILM_LOGO_ID0
#define FILM_LOGO_ID0 0x1AD
#endif
#ifndef FILM_LOGO_ID1
#define FILM_LOGO_ID1 0x1AD
#endif
#ifndef FILM_LOGO_ID2
#define FILM_LOGO_ID2 0x1AD
#endif

/* S3's ending film F33ED.CPK holds 8 clips joined on sector boundaries; X1ENDING plays them at these sector offsets (clip 1
 * at 0). The compact or No-FMV ending (tools/disc/films.py, 26 Nov 2026) is a smaller file with the clips closer together:
 * the build passes -DFILM_END_OFS1.. with its offsets (FILM_END_OFS7 the flag 0xCF1 clear, FILM_END_OFS8 set). The defaults
 * are the disc's, so the code is the same without them */
#ifndef FILM_END_OFS1
#define FILM_END_OFS1 0x2343
#endif
#ifndef FILM_END_OFS2
#define FILM_END_OFS2 0x5AA6
#endif
#ifndef FILM_END_OFS3
#define FILM_END_OFS3 0x7E00
#endif
#ifndef FILM_END_OFS4
#define FILM_END_OFS4 0xAFD8
#endif
#ifndef FILM_END_OFS5
#define FILM_END_OFS5 0xD16E
#endif
#ifndef FILM_END_OFS6
#define FILM_END_OFS6 0x10962
#endif
#ifndef FILM_END_OFS7
#define FILM_END_OFS7 0x12912
#endif

/* Soft Reset Reload (the user, 10 Dec 2026: "if you hold down Start after resetting on S2/3/PD, it reloads the last save you made
 * ..., but in S1 this shortcut is absent."). X002 0x0602C7E4 (x002_main): after a soft reset (A+B+C+Start, 1ST 0x06010EDC) with Start
 * still held, the newest save is loaded (X032 export 17, then export 25) and the game goes on at its scene; with no save, or one that
 * does not read, the reset goes on to the title. The original S2, S3 and PD have this; the original S1 has not (its X002 has no such
 * branch). On: every scenario of the build reloads (the engine is S3's). Off: S1 keeps its original behaviour: the S1 Standalone's
 * reset goes on to the title, and in the Definitive a newest save that is S1's (version word 0xF31x) is not loaded; S2, S3 and the
 * PD reload either way. Catalog soft-reset-reload (Unification) */
#ifndef OPT_SOFT_RESET_RELOAD
#define OPT_SOFT_RESET_RELOAD 0
#endif

/* EFFECTS_FROM_C (8 Dec 2026, dcp1; a build-step switch, no C tests it): EFFECT.BIN's 69 blocks are all built from C (tools/decomp/effects.py
 * build + image, the build's switches applied to the blocks) instead of only the blocks whose C tests a switch that is on; the developer item
 * effects-from-c. tools/decomp/effects_all.py reads it (and holds the default flip). */
#ifndef OPT_EFFECTS_FROM_C
#define OPT_EFFECTS_FROM_C 0
#endif

/* (CF1, 10 Dec 2026, the owner: "the values you choose on the Config page become the image's starting values") the options a NEW GAME
 * starts with, one valued switch for each Saturn row of the Config page that is a game option (config_rows.json kind menu; the
 * builder's plan carries CFG_START_<ROW>=v for a value other than the default, from the selection's config_values; Base = the
 * original's, Definitive = the rows' agreed defaults, Custom = the player's). The default of each is the original's value, so a
 * build with no choice is byte-identical. X033 x033_new_game writes them where the original writes its constants (the game state's
 * bytes +0xF5-+0xFD, +0x11B, +0x11D) and, for the options pages' new rows, into their fields (config_page.h CFG_F_*, +0x118) only
 * when the start differs from the row's default. The player still changes every one in play; a main menu's saved SF3GLOBAL
 * options (SAVE_UNIFIED, sg_apply) still replace them in a new campaign. The value is the row's own: a list's choice number, a
 * toggle's 0 / 1, a slider's number. Written only when the row's item (Core > Menu) is on. */
#ifndef OPT_CFG_START_MSG_SPEED          /* Message Speed, GS +0xFC: 0 Slow, 1 Normal, 2 Fast (the original), 3 Fastest, 4 Instant (with MENU_INSTANT_TEXT) */
#define OPT_CFG_START_MSG_SPEED 2
#endif
#ifndef OPT_CFG_START_MSG_SHADOW         /* Message Shadow, +0xF8: 0 off, 1 on */
#define OPT_CFG_START_MSG_SHADOW 1
#endif
#ifndef OPT_CFG_START_WIN_COLOUR         /* Window Colour, +0xF5, 0-23 */
#define OPT_CFG_START_WIN_COLOUR 12
#endif
#ifndef OPT_CFG_START_WIN_BRIGHT         /* Window Brightness, +0xF6, 0-15 */
#define OPT_CFG_START_WIN_BRIGHT 8
#endif
#ifndef OPT_CFG_START_WIN_TRANS          /* Window Transparency, +0xF9, 0-15 */
#define OPT_CFG_START_WIN_TRANS 8
#endif
#ifndef OPT_CFG_START_BTL_GUIDE          /* Battle Guide, +0x11D: 0 off, 1 on */
#define OPT_CFG_START_BTL_GUIDE 1
#endif
#ifndef OPT_CFG_START_BTL_MSG            /* Battle Message, +0xFB: 0 off (routine lines left out), 1 on */
#define OPT_CFG_START_BTL_MSG 1
#endif
#ifndef OPT_CFG_START_DIFFICULTY         /* Difficulty, flags 0x11C / 0x11D: 0 Standard (the original), 1 Hard, 2 Hardest, 3 Insane, the options menu's own numbers (12 Dec 2026) */
#define OPT_CFG_START_DIFFICULTY 0
#endif
#ifndef OPT_CFG_START_SND_VOICE          /* Battle Voices, +0xFA: 0 off, 1 on */
#define OPT_CFG_START_SND_VOICE 1
#endif
#ifndef OPT_CFG_START_AUTO_ANGLE         /* Auto Camera Angle, +0x11B: 0 off (also sets flag 0x125, X018's rule), 1 on */
#define OPT_CFG_START_AUTO_ANGLE 1
#endif
#ifndef OPT_CFG_START_SND_CHANNEL        /* Sound Channel, +0xFD: 0 the Saturn's own setting (the original), else 1 Mono, 2 Stereo, 3 Mute (the row's choice + 1) */
#define OPT_CFG_START_SND_CHANNEL 0
#endif
#ifndef OPT_CFG_START_TEXT_PAUSE         /* Text Pause (+0x118 low nibble): 0 Off, 1 Story, 2 On (the original) */
#define OPT_CFG_START_TEXT_PAUSE 2
#endif
#ifndef OPT_CFG_START_BTL_SKIP           /* Battle Skip (flag field CFG_F_BATTLE_SKIP): 0 off (the original), 1 on */
#define OPT_CFG_START_BTL_SKIP 0
#endif
#ifndef OPT_CFG_START_SMART_TARGET       /* Smart Target (CFG_F_SMART_TARGET): 0 S1's targeting, 1 S3's (the original) */
#define OPT_CFG_START_SMART_TARGET 1
#endif
#ifndef OPT_CFG_START_AUTO_ZOOM          /* Auto Zoom (CFG_F_AUTO_ZOOM): 0 Close, 1 Normal (the original), 2 Far */
#define OPT_CFG_START_AUTO_ZOOM 1
#endif
#ifndef OPT_CFG_START_AUTO_ORIENT        /* Auto Orientate Angle (CFG_F_ORIENTATE): 0 off (the original), 1 on */
#define OPT_CFG_START_AUTO_ORIENT 0
#endif
#ifndef OPT_CFG_START_SKY_TINT           /* Sky Tint (CFG_F_SKY_TINT), 0-10: 0 each battle's own (the original) */
#define OPT_CFG_START_SKY_TINT 0
#endif
#ifndef OPT_CFG_START_TINT_STR           /* Tint Strength (CFG_F_STRENGTH), 0-15: 10 the disc's (the original) */
#define OPT_CFG_START_TINT_STR 10
#endif
#ifndef OPT_CFG_START_SND_BATTLE         /* Battle Sounds (CFG_F_BATTLE_SOUNDS): 0 off, 1 on (the original) */
#define OPT_CFG_START_SND_BATTLE 1
#endif
#ifndef OPT_CFG_START_SND_MENU           /* Menu Sounds (CFG_F_MENU_SOUNDS): 0 off, 1 on (the original) */
#define OPT_CFG_START_SND_MENU 1
#endif
#ifndef OPT_CFG_START_SND_MAP            /* Battle Map Sounds (CFG_F_MAP_SOUNDS): 0 off, 1 on (the original) */
#define OPT_CFG_START_SND_MAP 1
#endif

/* (PWC1, 10 Dec 2026, the owner: WC1 "A) - for good unless changed in the standard config - each config for each scenario perspective will
 * need to be specific to that scenario", WC2 "A": in the Synchronology the colour follows the scenario) per-scenario window colours (with
 * OPT_SCENARIO_BANKS, decomp/s3/banks.c). Each scenario keeps its own Window Colour (the game state's +0xF5, 0-23): the layer stores the
 * leaving scenario's at a bank switch (BankCampaign.win[]: colour, brightness and transparency) and puts the entering one's in (its start colour on its first entry), and
 * the windows' palette is made again. The in-game Window Colour row writes +0xF5 as ever, so it changes only the scenario it is used in.
 * Off (the default) the code is gone and every scenario shares the one colour, as in the original. */
#ifndef OPT_SCENARIO_COLOURS
#define OPT_SCENARIO_COLOURS 0
#endif
/* the start settings of each scenario's new game (X033 x033_new_game, banks.h BANK_START_WIN; the builder's Scenario Colours rows colour_s1,
 * bright_s1, trans_s1 .. _s3 through CFG_START_*): colour 0-23, brightness and transparency 0-15; the original's 12, 8 and 8 on every disc.
 * Used only with OPT_SCENARIO_COLOURS. The Premium Disc starts with the System ones (OPT_CFG_START_WIN_COLOUR, _BRIGHT, _TRANS) */
#ifndef OPT_CFG_START_WIN_COLOUR_S1
#define OPT_CFG_START_WIN_COLOUR_S1 12
#endif
#ifndef OPT_CFG_START_WIN_COLOUR_S2
#define OPT_CFG_START_WIN_COLOUR_S2 12
#endif
#ifndef OPT_CFG_START_WIN_COLOUR_S3
#define OPT_CFG_START_WIN_COLOUR_S3 12
#endif
#ifndef OPT_CFG_START_WIN_BRIGHT_S1
#define OPT_CFG_START_WIN_BRIGHT_S1 8
#endif
#ifndef OPT_CFG_START_WIN_BRIGHT_S2
#define OPT_CFG_START_WIN_BRIGHT_S2 8
#endif
#ifndef OPT_CFG_START_WIN_BRIGHT_S3
#define OPT_CFG_START_WIN_BRIGHT_S3 8
#endif
#ifndef OPT_CFG_START_WIN_TRANS_S1
#define OPT_CFG_START_WIN_TRANS_S1 8
#endif
#ifndef OPT_CFG_START_WIN_TRANS_S2
#define OPT_CFG_START_WIN_TRANS_S2 8
#endif
#ifndef OPT_CFG_START_WIN_TRANS_S3
#define OPT_CFG_START_WIN_TRANS_S3 8
#endif

#endif
