"""Port S2 scenes to the S3 engine as the S2 scenario bank: files for the merged disc plus the bank's rows.

    python -I port_scenes.py WORK --rows 62-73 [--fallback-row 62] [--out DIR]

WORK as for retarget.py (WORK/S2 from extract.py, WORK/port/S2/<scene>.BIN from retarget.py). --rows:
the S2 scene-table rows to port (S2 X002 +0x4BD8, 16 bytes each), as a list or ranges ("62-73,9").
The scenes keep their S2 scene numbers: SF3X build 23 runs them in scenario bank 2 (docs/BANKS.md),
so warps, scripted scene changes and battles need no renumbering. The bank's table has all 206 S2
rows; a row not ported gets --fallback-row's files (default: the first ported row).

Per row, from the S2 disc (the player's) and the S3 disc:
  scene (X1)  the retargeted file, then
              - message ids: the first id of each conversation, loaded as a literal and stored to the
                current-message global or passed to a call (tools/text/x5refs), moved by the shift of
                the ported bank; loads that feed X002's flag functions are never touched
  text (X5)   the bank rebuilt in S3 layout (tools/text/x5port: S3's shared messages + the bank's
              dialogue at the S3 family start)
              - file loads: every call to a 1ST file loader (and to X039's voice player) goes to an SF3X
                thunk instead (cart/hooks.s port_load, 0x02431200 + 8 * loader), which turns the S2 file
                id in r4 into the merged disc's id through the port map; ids in the scene stay S2's (retarget's module-id
                rewrites are undone), so ids from data tables are covered too
  map (MPD)   header converted to S3 layout (mpd.py); CHR copied unchanged
  battle id   the row's third column (game state +0x18, non-zero = battle): kept; battle ids are one
              numbering across the scenarios (S2 from 41, S3 from 81)
Bank data <prefix>B0000.BIN (the bank's "data"): 'SF3B', version 2, monster count, stats offset, battle
music offset (0 = none), then the source's monster stat records (X019, 0x4C each) and its battle music
by monster as (monster, music) pairs ending in 0xFF; the ported banks carry its monster names (S2 messages
0x5FB + id at S3's 0x648 + id). SF3X loads the file to the cart and points battles at its stats.
File map (scenes.json "file_maps" S2, one merged id per S2 file id): files this port adds; modules and
engine-shared files (X5JINMEI, ITEM_CG.DAT, DEBUG.FNT) by name; S2 files identical to an S3 file
(WORK/S2/files.json, WORK/S3/files.json SHA-1); S2 files the scenes load by literal id and every S2
sprite sheet (.CHP, .SPR), added as _2F<id>; anything else 0xFFFF (the thunk then loads the id unchanged and notes it at 0x02462220).
Each S2 file is written once as _2<kind><S2 file id, 4 hex>.<ext> (kind C chr, M mpd, P chp, S scene,
T text): names sort after every S3 name, so build_disc appends them and their ids are the S3
directory size + their rank in name order (--base-count to override).
Writes DIR/mod/ (the files, a patch-wizard style folder for emu/make_image.py), DIR/scenes.json
(bank 2's rows and the file map, for build_sf3x.py --port) and DIR/report.txt. Not converted yet:
location ids and music ids (S2 values kept), Julian 0x1F -> 7, NPC/battle tables.

--standalone [DIR] (--src PD only; 16 Nov 2026, docs/PD_STANDALONE.md 1c/1d): the port for the Definitive Standalone:
Premium Disc, which reads nothing of the Scenario 3 disc. The text banks' shared part (S3's ids) comes from the PD's own
family bank (tools/decomp/pd_base.py shared_strings, data/pd_standalone/shared_text.json), the base font from the bank
itself, and the bank gets one kanji table: the union of the glyphs its strings use, every kanji code re-indexed
(x5port.merge_kanji; a kanji code indexes its own file's table); the source's shared-range ids map through the same id
map. The engine files the port reads (X002, X014, X022) come from DIR (default Work/pdstand/base: pd_base.py make), S3's
file names and ids from data/pd_standalone/s3_files.json, and every file the image holds under one of S3's names is the
PD's own of that name (its id in S3's order), so the PD's files are matched against the PD's own. The S3 disc is never
opened. Without the option every output is as before.

The output is the source disc's content with mechanical retargeting only (12 Nov 2026, the user: nothing from SF3X or
the translation patcher): no fixes, no code patches, no other values. SF3X's code patches (S1/S2 X1DREAM's "go on to
the next scenario?" question, S2 X1BTL229's guest choice), the community Kraken fix in the monster records and the
Elbesem Orb fix in S1 X1RINJIN were taken out; fixes are the engine's own options and builder items
(docs/BUGS_AND_FIXES.md). Work/runs/sf3x_cleanup_notes.md lists what was removed.
"""
import os, sys, json, struct, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc')); sys.path.insert(0, os.path.join(HERE, '..', 'text'))
sys.path.insert(0, os.path.join(HERE, '..', 'video'))
from iso import Iso
import mpd, x5lib, x5port, x5refs, charmap, transplant, s1layout, chpset, items, film

S3_DISC = x5lib.DISCS['S3']
# per source disc: scene table (X002 offset, rows), current-message global, X003 slot 14 (system window),
# monster names (first message id; S3's are 0x648 + id) and stat records (X019: offset, count), file
# name prefix, scenario bank, loader thunk source index (cart/hooks.s), default fallback row
SOURCES = {
    'S2': dict(table=0x4BD8, rows=206, curmsg=0x06023984, syswin=0x060360A8, names=0x5FB, monsters=191,
               fronts=(0x0602F8BC - 0x0602A000, 11),  # X002's per-front maps (ruins fronts): offset, entries (build 79)
               stats=0x0C, prefix='_2', bank=2, thunk=0, places=0x1E5, fallback=62, music=0x0605D510,
               # build 64: S2's Gabriel (X1DREAM, rows 4 and 5) and ending (X1ENDING, row 6) use the names bank
               # X5JINMEI as their text bank; Gabriel's lines are its block 0x44B-0x47B. 18 Nov 2026: the title
               # (X1OPMOV, rows 2 and 3) too; it shows no message of the bank (no id to renumber)
               text_blocks={'X5JINMEI.BIN': (0x44B, 0x47C, (2, 3, 4, 5, 6))},
               monster_swaps=(71, 76, ((23, 0x0607BA11), (19, 0x0607BA19))),
               charmap={0x1F: 7, 0x28: 0x1F},      # S2's Julian and Gracia -> S3's (charmap.py)
               # new game (bank data version 10, cart/banks.c bank_new_game): X033's initial-info table
               # (32-byte rows, ended by 0xFF; SF3Tools), the start scene and entry, the members S2's
               # X033 slot 0 joins at its end (Medion; the opening's script adds the rest)
               new_game=dict(init=0x2EBE, start=(0x2E, 1), joins=(0x14,)),
               faces=dict(table=0x06075754, n=256, npc=0x0602CD14),   # X022 face files, X002 NPC faces
               # X007 (base 0x06054800): sprite alias, HUD figures, sprite sets; ENEMY*.CHP file ids
               gfx=dict(alias=0x0605D0D4, hud=0x0605CAD4, sets=0x0605CDD4, files=(0x80, 0x81, 0x82)),
               # combat scenery (X014): S2's table of stage and background per battle map, its own X2ST
               # stages and BTLENKEI.DAT backgrounds (entries after a 0x800-byte header) ride along
               # (converted: s2_stage; S2's texture directory has two more words than S3's)
               scenery=dict(table=0x060999A0, bg='BTLENKEI.DAT', bg_skip=0x800, own_stages=True,
                            stage_convert=True),
               # combat models: S2's X014 maps monsters through {s16 monster, s16 model} pairs (0x06097E7C)
               models=dict(pairs=0x0609A528),
               # (23 Nov 2026) S2's monsters that are S3 party characters (as S1's, party_model): Spiriel (0x54, S1's
               # X8PC784 in S3) and Garosh (0x5A, S2's X8PC790); no S2 battle fields either. Produn (0xA7) is the
               # engine's party-model swap already (FIX_BANK_VOICES)
               party_models={0x54: (0x35, 1, 1), 0x5A: (0x24, 1, 0)},
               # (12 Nov 2026: SF3X's code patches - X1BTL229's guest choice, X1DREAM's "go on to Scenario 3?" - and
               # the community Kraken fix in records 0xA4/0xA5 taken out: the port carries S2's own code and records)
               # items (tools/port/items.py): S2's table, names, descriptions, shops; its six ruin maps
               # become items of their own; X1AIRO gives one (X022 slot 13); the story battles test for the
               # maps where a ruins entrance is (a local "does the force carry item r4" over X002 20/11, then
               # an entry handler that also sets flags; build 50, found by the item audit)
               items=dict(table=0x0602CE9C, n=256, names=0x4FB, descs=0x3BE, shops=0x0607D4C4, base=0x0605E000,
                          sites=[('X1AIRO.BIN', 0x0605E152, 0xED),
                                 ('X1BTL202.BIN', 0x0605FB3A, 0xE9), ('X1BTL203.BIN', 0x0605F86C, 0xE9),
                                 ('X1BTL203.BIN', 0x0606142E, 0xE9), ('X1BTL209.BIN', 0x0605FA12, 0xEA),
                                 ('X1BTL209.BIN', 0x06061252, 0xEA), ('X1BTL214.BIN', 0x0605EE1A, 0xEB),
                                 ('X1BTL214.BIN', 0x0606063A, 0xEB), ('X1BTL217.BIN', 0x0605EF8C, 0xEC),
                                 ('X1BTL217.BIN', 0x0606070C, 0xEC), ('X1BTL224.BIN', 0x0605ECB6, 0xED),
                                 ('X1BTL224.BIN', 0x0606052E, 0xED), ('X1BTL227.BIN', 0x0605E264, 0xEE),
                                 ('X1BTL227.BIN', 0x0605E6EC, 0xEE), ('X1BTL227.BIN', 0x06060808, 0xEE)])),
    # S1 (US V1.001): scene files (field and battle) in S3's layout from tools/port/s1layout.py (WORK/S1/X1S3);
    # monster stats in X019 as S2/S3's (142 x 0x4C from +0x0C); character names in every bank at 0x137
    'S1': dict(table=0x47A4, rows=173, curmsg=0x06022144, syswin=0x06034BA8, names=0x44A, monsters=142,
               fronts=(0x0602DA78 - 0x06028800, 8),   # X002 (base 0x06028800): per-front maps, 8 entries (build 79)
               stats=0x0C, prefix='_S', bank=1, thunk=1, places=0x593, fallback=128, layout='X1S3', x002=0x06028800,
               # monster map sprites come from each battle's own sheet under 0xC8 + alias: S1's alias table
               # (X007 0x0605E068); S1 has no ENEMY*.CHP; combat music by monster: X007 0x0605E49C (142 bytes,
               # S1's music ids play the same songs on S3, docs/MUSIC_AUDIT.md)
               gfx=dict(alias=0x0605E068, hud='by name'), music=0x0605E49C, music_n=142,
               lookalikes='s1_lookalikes.json',
               # ending movies: X1ENDING plays END01-END33 (S1 ids 0x78-0x98) from a table of (file id,
               # parameter) pairs; they all become one generated 160x112 placeholder (tools/video/film.py)
               video=dict(scene='X1ENDING.BIN', ids=(0x78, 0x98), size=(160, 112)),
               # items (tools/port/items.py): S1's table (X002), names, descriptions, shops (X023); the
               # bound Elbesem Orb (AI scans in battles 111/112, the advisor hint in 122, X1RINJIN's storage
               # fallback, which deposits it: S1's own behaviour, a known S1 bug left as it is) and the six ruin
               # maps (ruin checks) are code literals
               items=dict(table=0x0602B328, n=256, names=0x34A, descs=0x216, shops=0x0607DA2C, base=0x0605F000,
                          sites=[('X1BTL111.BIN', 0x0605FEF4, 0xE5), ('X1BTL111.BIN', 0x06060100, 0xE5),
                                 ('X1BTL112.BIN', 0x06060730, 0xE5), ('X1BTL112.BIN', 0x06060992, 0xE5),
                                 ('X1BTL122.BIN', 0x0605F940, 0xE5), ('X1RINJIN.BIN', 0x0605F742, 0xE5),
                                 ('X1BTL105.BIN', 0x0605F69A, 0xE9), ('X1BTL107.BIN', 0x0605F5AE, 0xEA),
                                 ('X1BTL114.BIN', 0x0605F49E, 0xEB), ('X1BTL117.BIN', 0x0605F4A6, 0xEC),
                                 ('X1BTL122.BIN', 0x0606089A, 0xED), ('X1BTL122.BIN', 0x06060D84, 0xED),
                                 ('X1BTL127.BIN', 0x0605FC8A, 0xEE)]),
               # combat models: S1's monster -> model compare chain (X014 0x06091ED4) and its X8PC files
               models=dict(chain=(0x06091F4A, 0x06092022)),
               # (23 Nov 2026, DECISIONS.md round 22) S1's monsters that are S3 party characters: S3's party model
               # (character, tier, slot) in place of S1's own (party_model): Spiriel (0x54, 0x80; S1 X8PC784) as
               # character 0x35 tier 1 with the halberd (slot 1: her weapon types 0x0C, 0x16, 0x20), Garosh (0x5A; S1
               # X8PC790) as character 0x24 tier 1 with the bow (slot 0: 0x46, 0x47, 0x48). Tier 1: the tier S3's
               # party has them at when they join
               # (25 Nov 2026, playtest P11) Garosh (0x5A) is NOT here: S1's battle 2 Garosh is his unpromoted form, a model
               # and a map sprite (CBE15.CHP) S3 has no tier for (its party joins promoted: tier 1 = the first promotion), so
               # he keeps S1's own X8PC790 as the port made him before round 22
               party_models={0x54: (0x35, 1, 1), 0x80: (0x35, 1, 1)},
               # battle header slots 37-40 (terrain rules) -> S1's X012 functions with their tables (PORT_S1.md §6)
               terrain=dict(module='X012', slots={37: 0x06070F4C, 38: 0x06070FF4, 39: 0x06071048, 40: 0x060710A8},
                            data=(0x0607B65C, 0x0607B91C)),
               names_bank=('X5ASPI_1.BIN', 0x137), charmap={}, map_tint=False, map_backlight=False,
               possessive=True,                     # dialogue code 28 = S1's possessive (charmap.possessive, playtest P10)
               # new game: S1's reset starts X1OP101 (scene 0x26 entry 1) and joins Synbios (S1 X002
               # 0x06028E70(0), leader 0)
               new_game=dict(init=0x1D80, start=(0x26, 1), joins=(0,)),
               # (12 Nov 2026: SF3X's X1DREAM patches - the COMPLETE save's "go on to Scenario 2?" question through
               # its scene API 9 - taken out: S1's own ending code, X032 slot 9 then the closing lines)
               # S1 engine functions S3 lacks, copied to the bank's cart data (transplant.py); other unmapped
               # calls into S1's libraries go to a stub that returns 0
               transplants=(('X008', 15), ('X008', 18), ('X002', 73), ('X022', 11),
                            ('X007', 20)),         # X007 20: refresh unit c's map sprite (X1BTL102)
               # pairings the address map got wrong (arguments differ): S1's own function instead.
               # X012 20 (unit, spell, level, ...) was paired with S3 X012 15 (unit, spell id, ...): battles
               # 109-111 and 198 ran away (PORT_S1.md §6)
               # X022 36 (unit, on/off: sprite flash) was paired with S3's unexported 0x06071CA8 (unit, on/off,
               # colour) at 0.5 (X1BTL102); X012 47 (battle AI search, 4 + 6 stack arguments: X1BTL115) was
               # paired with the middle of an S3 function
               force_transplants=(('X012', 20), ('X022', 36), ('X012', 47)),
               # ... with its inner routine (S1 0x060724C4 calls the battle header's slot 29 and takes S1's
               # arguments; the address map paired it with S3 0x06072438 at 0.74)
               force_copy=(('X012', 0x060724C4),),
               # S1 exports whose function S3 still has, unexported: S1 X005 5 = S3's internal set-script; S1
               # churches call X024 (loaded at S3's 0x0028C000 by retarget) slots 0-6 as S3's churches do:
               # slot 5 was rewritten for S3 but has the same place in the flow; S1 X008 21 (load character
               # c's field sprite, r5 = 0 at once / 1 into 0x002E8000) = S3 X008 0x060559E4, which S3's
               # scene start uses for the leader (S3 file ids, its own table); S1 X003 10 (a cleared 48-byte
               # display record from a pool) = S3 X003 10 rewritten as a free list (PORT_S1.md §3)
               native={('X005', 5): 0x0603DBD4, ('X024', 5): 0x0028C03C, ('X008', 21): 0x060559E4,
                       ('X003', 10): 0x06036878},
               # S1 engine data scenes read through a library's data slot: copied to the bank's cart data
               # (X008 10: each character's field sprite parts, 60 x 52 bytes, S1 file ids)
               data_slots=(('X008', 10, 60 * 52),),
               # combat scenery: S1's X014 maps a battle map file to a scenery number (pairs at
               # 0x06097A8C, -1 end; 0x1nn = 100 + nn) whose background is X4ENnnn.BIN (palette + 256 x 512
               # 8-bit pixels, uncompressed): converted into BTLENKEI-style entries (word-LZSS); stages:
               # S3's per-terrain ones (S1's X2ST not tried on S3's X014)
               scenery=dict(s1_table=0x06097A8C),
               faces=dict(table=0x060755BC, n=256, npc=0x0602B20C,
                          # S1's cutscenes use actor 0x18 for Benetram (a portrait-only speaker, no record):
                          # in bank 1 that actor's portrait is S1's face 0x18 (KAO024.DAT), not Waltz's
                          actors={0x18: 0x18})),
    'PD': dict(table=0x58BC, rows=30, curmsg=0x06023AD4, syswin=0x060368A8, names=0x539, monsters=212,
               stats=0xEB0, prefix='_P', bank=3, thunk=2, places=0x20B, fallback=0,
               # new game: the PD's reset starts its opening X1HNSNOP (scene 0x0E entry 4); its X033 slot 0
               # joins a 12-member roster at its end, Jane (59) last. Build 81: S3's engine has her stats row
               # (59, class 0x6B, tools/fixes pd_jane) and class 0x6B's name (classes_ext.json)
               new_game=dict(init=0x5734, start=(0x0E, 4), joins=(0, 1, 6, 14, 20, 22, 30, 38, 7, 31, 49, 59)),
               # build 81: the one item the PD adds, in a slot S3 leaves empty: 0x12B Thunder Wand (Jane's weapon;
               # its X002 rows at 0x0602D5FC, names and descriptions in X5SEWIN from 0x40D / 0x294)
               filled_items=dict(table=0x0602D5FC, n=300, bank='X5SEWIN.BIN', names=0x40D, descs=0x294),
               # 22 Nov 2026: the PD's spells 74-76 (Demon Breath, Iom Beam, Poison Blow; S3 has 74), names 0x3C0 + spell
               # in the PD's text: (first, count, S3 id) into every bank, at S3's 0x2D1-0x2D3 (its debug names of scenes
               # 30-32, which the PD's 30 scenes never reach); X013's cast message and X003's text code 21 name them there
               # (banks.h BANK_PD_SPELL_MSG, bank_spell_msg), where 0x4D2 + spell would be the first items' names
               spell_names=(0x3C0 + 74, 3, 0x2D1),
               # battle ids: the PD's battles 1-3 (0x79-0x7B) are S1's too (its second visits); S1 keeps
               # them, the PD's move to free ids. Battle ids key the battle-won flags (0x380 + id, shared by
               # every bank: campaign.json), the rounds table (game state +0x120 + id & 0x7F), SF3X's battle
               # rules and the scenery below. No PD scene names its battle ids in code
               battle_ids={0x79: 0x26, 0x7A: 0x27, 0x7B: 0x28},
               # combat scenery: the PD's ten bonus battles share PD_MAP.MPD (0x16A); its X014 turns the
               # battle id into the key (pairs at 0x0609A0A8): keyed by battle id here. PD stages have S3's
               # layout (X2ST401-410 PD-only); BTLENKEI.DAT 51 entries, no header
               scenery=dict(table=0x0609A110, bg='BTLENKEI.DAT', bg_skip=0, own_stages=True,
                            battle_keys=(0x0609A0A8, 10, 0x16A)),
               # combat models: the PD's X014 has its own monster -> model byte pairs (0x0609CF78, lookup 0x06099FF0)
               models=dict(bytepairs=0x0609CF78)),   # (12 Nov 2026: the community Kraken fix taken out)
}
X1BASE = 0x0605E000
JOIN_TWO = 0x3A                 # shared message: "{name} the {class} and {name} the {class} join the force!" (X022 12)
FLAG_FUNCS = {0x0602A090, 0x0602A09C, 0x0602A0A8}       # X002 slots 12-14 (test/set/clear flag), both discs
KIND = {'chr': 'C', 'mpd': 'M', 'chp': 'P', 'x1': 'S', 'x5': 'T', 'file': 'F'}
S3_LOADERS = [0x06012238, 0x0601249C, 0x060124BC, 0x060124DC, 0x060124F4, 0x06012510]   # the same, S3
PORT_THUNKS = 0x02431200            # cart/hooks.s: + 8 * (8 * source + loader); source 0 = S2; entry 6: force list
ENUM = 0x0602A0F0                   # X002 slot: list force members (mode, out), up to 126 with SF3X
X039_PLAY = 0x060C0100              # X039 0: play a voice clip (r4 file id, r5 sector offset), every disc;
                                    # thunk entry 7 (build 57: S1's five voice scenes streamed S3's file 0x145)
S3_SHARED = {'X5JINMEI.BIN', 'ITEM_CG.DAT', 'DEBUG.FNT'}    # engine-wide data: S3's copy serves every scene
COLS = ('location', 'x1', 'chp', 'x5', 'music', 'mpd', 'unknown', 'chr')
S3_MONSTER_NAMES = 0x648
S3_DEBUG_SCENES, S3_ROWS = 0x2B3, 169                           # X018's debug scene select: 0x2B3 + the scene-table row
S3_MODELS_N = 0xD2          # X014 combat models 0x2000 + m: files 0x353 + m, m < 0x425 - 0x353 (0x06098D3C)
TRANSPLANT_AT = 0x8000              # bank data offset of transplanted engine functions (cart/banks.c: 64 KB a bank)
BANK_DATA = lambda b: 0x02700000 + 0x10000 * b      # cart/banks.c BANK_DATA(b)
S3_FACES = 0x060765B0                # X022: 300 x {file id, offset?, size}; character c = c + 60 x tier
TIER2 = ((256, 44), (226, 16))      # bank face numbers for S3's tier-2 character faces (cart/faces.c)
LEADER_FACES = (0xF6, 0xF0, 0xB4, 0xD9)   # X002 0x0602B918: actor 60 (the leader) by force and battle


def unused_groups(SRC, iremap, kind):
    """[(label, [shared-part ids])]: the shared strings (S3's ids below the family start) the ported scenario cannot read,
    safest first (30 Nov 2026, SF3PC request 40, O171). Today one group:
      - X018's debug scene select names (0x2B3 + a scene-table row, 169 of them: OPMOVIE, DREAM ... TESTRYUTA). The scan of
        S3's 205 engine modules and scene files for a 16-bit or 32-bit literal 0x2B3 (the table's base, 691) finds it in
        X018 alone (the select: the others are other numbers with the same value, X1A_RM01's is an object id), and the
        scenes' own references to ids of the range are kept (shrink_shared). The names are those of S3's scene rows, not
        the ported scenario's, and the select is a developer's menu.
    Measured on the original discs (US S1, JP S2 Rev A, JP S3): X5BAKAIN, X5MAROIN, X5MARO_1 and X5SEGAL are 108-572
    bytes over after the kanji table is cut to the glyphs used, and 0.7-1.2 KB under with this group blank. Not needed on
    those discs, so not taken: the items 256-299 (S3 only) and the monsters 142-210 names
      - (9 Dec 2026, jpk2) the names and descriptions of S3's items 256-299 (0x51C + id, 0x3A6 + id; 88 strings), when the
        scenario's items can't be those ids: its table has 256 rows (ids below 256, every id the port writes into
        treasure rows, monster records, shop lists and code literals is a source id or a value of IREMAP) and no value
        of IREMAP is in 256-299 (S1/S2's new items start at 0x1D0/0x1E0). On the Japanese S2 disc X5SARA24 and X5STOIN
        are 412 and 940 bytes over with the debug names blank, and 976 and 992 bytes under with these 88 strings blank
        (the 20 monster names past S2's 191 would add 96-112 more: not taken). Not scanned: S3 engine code that names
        an item by a literal id of its own (an item the scenario never owns, as the S3-only blacksmith's)"""
    groups = [('the debug scene select names', list(range(S3_DEBUG_SCENES, S3_DEBUG_SCENES + S3_ROWS)))]
    itm = SRC.get('items')
    if itm and itm['n'] <= 256 and not any(256 <= v <= 299 for v in iremap.values()):
        groups.append(('the S3-only items 256-299 names and descriptions',
                       list(range(0x3A6 + 256, 0x4D2)) + list(range(0x51C + 256, 0x648))))
    return groups


def shrink_shared(strings, origin, t, fam_start, m, groups, name):
    """STRINGS (an S3-layout bank over the 64 KB area, not yet merged: string k's kanji codes index origin[k]'s table)
    with the groups' ids, one group at a time, emptied until it fits (an id a scene file uses, the values of M, is kept);
    the kanji table made again from what is left. -> (strings, kanji, data, [what was blanked])
    (9 Dec 2026: it was given the merged strings and merged them again as S3's, so a kanji code of the merged table was
    read as S3's own: the wrong glyph wherever the two differ)"""
    keep = {v for v in m.values() if v < fam_start}
    tables = any(o is not None and o.font_kanji for o in origin)
    gone = []
    s2, kanji = x5port.merge_kanji(strings, origin) if tables else (strings, t.font_kanji)
    data = x5lib.encode(s2, t.font_base, kanji, check=False)
    for label, ids in groups:
        ids = [i for i in ids if i < fam_start and i not in keep and strings[i][:1] not in ([], [0])]
        if not ids: continue
        for i in ids: strings[i] = [0]
        gone.append(f'{label} ({len(ids)})')
        s2, kanji = x5port.merge_kanji(strings, origin) if tables else (strings, t.font_kanji)
        data = x5lib.encode(s2, t.font_base, kanji, check=False)
        if os.environ.get('DBGBANK'): print('  shrink', name, label, len(ids), len(data), flush=True)
        if len(data) <= x5lib.X5_RAM_LIMIT: break
    return s2, kanji, data, gone


def size_report(raw, origin, t, fam_start, m, name, SRC):
    """DBGBANK only (9 Dec 2026, jpk2): what an over-size bank is made of and what each option would save, in bytes of
    the encoded bank: the glyphs (count, bytes), the shared ids below the family start that the scene files do not name
    (blanked all at once, then per 0x100 ids), the debug names, the same for the strings of S3's family start up"""
    def size(strs):
        s2, k2 = x5port.merge_kanji(strs, origin)
        return len(x5lib.encode(s2, t.font_base, k2, check=False)), len(k2) // 24
    keep = {v for v in m.values() if v < fam_start}
    base, nk = size(raw)
    print(f'  REPORT {name}: {base} bytes ({base - x5lib.X5_RAM_LIMIT:+d} vs 64 KB), {nk} glyphs ({nk * 24} bytes), '
          f'{len(keep)} shared ids named by the scenes', flush=True)
    dbg = set(range(S3_DEBUG_SCENES, S3_DEBUG_SCENES + S3_ROWS))
    def blank(ids):
        r = [list(x) for x in raw]
        for i in ids:
            if i < fam_start and i not in keep: r[i] = [0]
        return size(r)
    nz = lambda ids: sum(1 for i in ids if i < fam_start and i not in keep and raw[i][:1] not in ([], [0]))
    allids = range(1, fam_start)
    rest = [i for i in allids if i not in dbg]
    sz, g = blank(list(dbg)); print(f'  REPORT   debug names ({nz(dbg)} text): {sz} ({sz - base:+d}), {g} glyphs', flush=True)
    sz, g = blank(allids); print(f'  REPORT   EVERY shared id the scenes do not name ({nz(allids)} text): {sz} ({sz - base:+d}), {g} glyphs',
                                 flush=True)
    cand = {'S3-only items 256-299 (names + descriptions)': list(range(0x3A6 + 256, 0x4D2)) + list(range(0x51C + 256, 0x648)),
            f'monster names {SRC["monsters"]}-210': list(range(0x648 + SRC['monsters'], 0x71B))}
    for lab, ids in cand.items():
        sz, g = blank(ids); print(f'  REPORT   CANDIDATE {lab} ({nz(ids)} text): {sz - base:+d} bytes, {g - nk:+d} glyphs', flush=True)
    sz, g = blank(sum(cand.values(), [])); print(f'  REPORT   CANDIDATES together: {sz - base:+d} bytes, {g - nk:+d} glyphs', flush=True)
    for lo in range(0, fam_start, 0x80):
        ids = [i for i in range(lo, min(lo + 0x80, fam_start)) if i not in dbg]
        n = nz(ids)
        if not n: continue
        sz, g = blank(ids)
        print(f'  REPORT   ids {lo:#x}-{lo + 0x7F:#x} ({n} text): {sz - base:+d} bytes, {g - nk:+d} glyphs', flush=True)


def rows_arg(s):
    out = []
    for part in s.split(','):
        a, _, b = part.partition('-')
        out += list(range(int(a, 0), int(b or a, 0) + 1))
    return out




def place_names(d):
    """(offset, message id) of the place-name list (header slot +0x60: 12-byte entries, id, flag,
    target, x, z; -1 ends, -2 is skipped; X008 0x06055C42 cycles through it)."""
    p = struct.unpack_from('>I', d, 0x60)[0]
    if not X1BASE <= p < X1BASE + len(d) - 12: return []
    out, o = [], p - X1BASE
    while o + 12 <= len(d):
        v = struct.unpack_from('>I', d, o)[0]
        if v == 0xFFFFFFFF: break
        if v != 0xFFFFFFFE:
            if v >= 0x10000: return []                    # not a place-name list
            out.append((o, v))
        o += 12
    return out


SET_TALK = 0x06070078          # X022 slot 10 on all four discs (the same function): r4 = the talk table


def talk_tables(d, unresolved=None):
    """Addresses of a field scene's talk tables: the header's (slot 1, +0x0C) and every table the scene
    switches in through X022 slot 10 (r4; X008 reads the current one from 0x06023AB0), as HQs, inns
    and bars do by story stage. S1's Saraband HQ (X1JIN01) keeps an empty table in slot 1 and three
    in code: their lines kept S1's ids and showed "?" (Dantares, Masqurin and Grace after battle 1,
    the owner; build 67 port). 38 S1/S2 field scenes switch tables. Tables come from the forward scan
    (every path an in-file address takes into r4 of such a call) and from each call's own r4, looked up
    back; only well-formed ones count (charmap.talk_entries, the u16 at +6 zero). `unresolved` gets the
    calls whose r4 is no such table (build 68: reported, their lines would keep the source's ids)."""
    cand = [struct.unpack_from('>I', d, 0x0C)[0]]
    cand += [s_['value'] for s_ in x5refs.scan_scene(d, X1BASE, X1BASE, X1BASE + len(d), 0)
             if s_['use'] == 'arg r4' and s_['target'] == SET_TALK]
    calls = set_talk_calls(d)
    cand += [t for q, t in calls if t is not None]
    out = []
    for p in cand:
        if p in out or not X1BASE <= p < X1BASE + len(d) - 12: continue
        ents = charmap.talk_entries(d, p, X1BASE)
        if ents is None or (p != cand[0] and any(struct.unpack_from('>H', d, o + 6)[0] for o, k, a in ents)): continue
        out.append(p)
    if unresolved is not None: unresolved += [X1BASE + q for q, t in calls if t not in out]
    return out


def set_talk_calls(d):
    """[(offset, table)] of every jsr to X022 slot 10 in a field scene: the table is r4 at the call (set
    in the delay slot or before it, x5refs.resolve_back), None when it isn't a literal"""
    out = []
    for q in range(0, len(d) - 3, 2):
        w = struct.unpack_from('>H', d, q)[0]
        if w & 0xF0FF != 0x400B or x5refs.resolve_back(d, X1BASE, q, (w >> 8) & 15) != SET_TALK: continue
        ds = struct.unpack_from('>H', d, q + 2)[0]
        if 4 not in x5refs.written_regs(ds): t = x5refs.resolve_back(d, X1BASE, q, 4)
        elif ds >> 12 in (0xD, 9): t = x5refs.literal_at(d, X1BASE, q + 2)
        elif ds >> 12 == 6 and ds & 15 == 3: t = x5refs.resolve_back(d, X1BASE, q, (ds >> 4) & 15)
        else: t = None
        out.append((q, t))
    return out


def talk_ids(d, tables=None):
    """(offset, message id) of the talk tables' message actions (talk_tables, or the tables given).
    Message actions come only with actor keys (< 0x10000) and are 0x100-0xFFFF on all four discs;
    other actions are handlers (0x06xxxxxx), treasure (0x0100xxxx), indices under 0x0101xxxx keys, and
    S1's HQ scenes' small values under actor keys (X1FURAIN, X1HNSN00: 0x34-0x43). Build 54: the port
    shifted code literals only, so plain NPC lines read S3's shared range ("?", "Size")."""
    out = {}
    for p in (talk_tables(d) if tables is None else tables):
        for o, key, act in charmap.talk_entries(d, p, X1BASE) or []:
            if key < 0x10000 and 0x100 <= act < 0x10000: out[o + 8] = act
    return sorted(out.items())


def set_sites(d, sites, f, rep, name):
    """Rewrite the literal-pool words of message sites to f(value). A pool word that another load
    shares (the same constant used as something else) is left alone and reported."""
    users = collections.defaultdict(set)
    for o, n, a_, v, sz in x5refs.literal_loads(bytes(d), X1BASE): users[a_].add(X1BASE + o)
    pcs = {s_['pc'] for s_ in sites}
    for s_ in sites:
        a_ = s_['pool'] - X1BASE
        if not users[a_] <= pcs:
            rep.append(f'  {name}: id 0x{s_["value"]:X} at {s_["pc"]:08X} NOT renumbered: pool word {s_["pool"]:08X} '
                       'also loaded at ' + ', '.join('%08X' % u for u in sorted(users[a_] - pcs)))
            continue
        struct.pack_into('>I' if s_['size'] == 4 else '>H', d, a_, f(s_['value']))


S3_ALIAS, S3_HUD = 0x0603C900 + 0x4F24, 0x0605CCE0   # S3 X005 0x06041824 sprite alias, X007 HUD figures


def alias_pairs(m, base, addr):
    """byte pairs (id, index) ending in 0xFF -> dict"""
    o = addr - base; a = {}
    while m[o] != 0xFF: a[m[o]] = m[o + 1]; o += 2
    return a


def hud_by_name(work, src_alias, src_names, s3_names, n, by_model=None):
    """HUD figure table (ENEMY.CHP, 192 x {u16 sector, u16 size/16}, indexed by sprite alias) for a
    source without HUD figures (S1): S3's table, with each source monster's alias index pointing at
    S3's figure for the monster of the same name, else (by_model: source monster -> S3 monster) of the
    S3 monster whose combat model it shows. -> (bytes, matched, unmatched names)"""
    x5m = open(os.path.join(work, 'S3', 'X005.BIN'), 'rb').read(); x7m = open(os.path.join(work, 'S3', 'X007.BIN'), 'rb').read()
    a3 = alias_pairs(x5m, 0x0603C900, S3_ALIAS)
    hud = bytearray(x7m[S3_HUD - 0x06054500:S3_HUD - 0x06054500 + 0x300])
    s3hud = bytes(hud)
    by3 = {}
    for m3, nm in enumerate(s3_names):
        by3.setdefault(nm, m3)
    done, miss = set(), []
    for m in range(1, n):
        nm = src_names[m]
        if not nm or nm in ('?', '???'): continue
        m3 = m if m < len(s3_names) and s3_names[m] == nm else by3.get(nm)
        if m3 is None: m3 = (by_model or {}).get(m)
        if m3 is None: miss.append(nm); continue
        i1, i3 = src_alias.get(m, m), a3.get(m3, m3)
        if i1 in done or i1 >= 192 or i3 >= 192: continue
        hud[4 * i1:4 * i1 + 4] = s3hud[4 * i3:4 * i3 + 4]; done.add(i1)
    return bytes(hud), len(done), sorted(set(miss))


def redirect_loads(d, retarget_json, rep, name, thunk=0):
    """Point the scene's loader calls at the SF3X thunks and put back the S2 ids that retarget.py
    rewrote to S3 module ids (the thunk maps every id the scene passes)."""
    n = ne = 0
    for o, reg, a_, v, sz in x5refs.literal_loads(bytes(d), X1BASE):
        if sz == 4 and v in S3_LOADERS:
            struct.pack_into('>I', d, a_, PORT_THUNKS + 8 * (8 * thunk + S3_LOADERS.index(v))); n += 1
        elif sz == 4 and v == ENUM:         # force list into a 60-entry stack buffer: the capped list
            struct.pack_into('>I', d, a_, PORT_THUNKS + 8 * (8 * thunk + 6)); ne += 1
        elif sz == 4 and v == X039_PLAY:    # voice clip from the source's VOICE.DAT: its id mapped too
            struct.pack_into('>I', d, a_, PORT_THUNKS + 8 * (8 * thunk + 7)); n += 1
    for f in retarget_json.get('files', []):
        if f.get('status') == 'rewritten' and f.get('lit'):
            a_ = int(f['lit'], 16) - X1BASE
            struct.pack_into('>H' if f['size'] == 2 else '>I', d, a_, f['src_id'])
    rep.append(f'  {name}: {n} loader literals -> port thunks, {ne} force-list calls -> capped list')


def swap_monsters(d, swaps):
    """Battle scene file: replace monster ids in its placement tables (header slot 3 -> P -> up to 5
    table pointers; tables: s16 count, 52-byte slots from +0x0A, id at slot +0; docs/BATTLE_TABLES.md).
    Returns (new bytes, slots changed)."""
    B = 0x0605E000; d = bytearray(d); k = 0
    rl = lambda a: struct.unpack_from('>I', d, a - B)[0] if B <= a <= B + len(d) - 4 else 0
    q = rl(rl(B + 0x24))
    for ti in range(5):
        t = rl(q + 4 * ti) if q else 0
        if not t or not B <= t < B + len(d) - 0x1022: continue
        n = struct.unpack_from('>h', d, t - B)[0]
        if not 0 < n <= 52: continue
        for i in range(n):
            o = t - B + 0x0A + 0x34 * i
            m = struct.unpack_from('>h', d, o)[0]
            if m in swaps: struct.pack_into('>h', d, o, swaps[m]); k += 1
    return bytes(d), k


def s1_background(d):
    """S1 X4ENnnn.BIN (256-colour palette + 0x20000 bytes of 8-bit pixels) -> a 64 KB BTLENKEI.DAT entry
    as S3's (palette, then the pixels word-LZSS compressed). S3's palettes keep colour 0 transparent and
    set bit 15 on the others: pixels using colour 0 move to an unused slot. None -> a black entry."""
    import wlzss
    if d is None: return bytes(0x200) + wlzss.compress([0] * 0x10000) + bytes(0)
    pal = list(struct.unpack('>256H', d[:0x200])); px = bytearray(d[0x200:0x20200])
    use = collections.Counter(px)
    if use[0]:
        free = min(range(1, 256), key=lambda k: (use[k], k))
        if use[free]: raise SystemExit('S1 background: no free palette slot for colour 0')
        pal[free] = pal[0]; px = px.replace(bytes(1), bytes([free]))
    pal[0] = 0
    pal = [p | 0x8000 if k else 0 for k, p in enumerate(pal)]
    data = struct.pack('>256H', *pal) + wlzss.compress(list(struct.unpack('>65536H', bytes(px))))
    if len(data) > 0x10000: raise SystemExit(f'S1 background: {len(data):#x} bytes after compression')
    return data + bytes(0x10000 - len(data))


def model_chain(x014, base, lo, hi):
    """S1's X014 maps a monster to its combat model with a chain of compares (0x06091F4A..0x06092022):
    cmp/eq #imm,r0 (88ii), or mov.w @(disp,PC),r1 (91dd) then cmp/eq r1,r8, each followed by bf and
    mov #imm,r8 (E8ii) or movt r8 (0829: 1). -> [(monster, model)] in order (each applies to the last's result)."""
    out, cur = [], None
    for pc in range(lo, hi, 2):
        op = struct.unpack_from('>H', x014, pc - base)[0]
        if op >> 8 == 0x88: cur = op & 0xFF
        elif op >> 8 == 0x91: cur = struct.unpack_from('>H', x014, pc + 4 + 2 * (op & 0xFF) - base)[0]
        elif op >> 8 == 0xE8 and cur is not None: out.append((cur, op & 0xFF)); cur = None
        elif op == 0x0829 and cur is not None: out.append((cur, 1)); cur = None
    return out


def model_body(d):
    """A combat model file (X8PCnnn.BIN: a 0x800-byte directory of {offset, size, space, 0} chunks): its
    first four chunks. S1's files have four; S2's and S3's may add more and end the directory with -1."""
    if d is None or len(d) <= 0x800: return None
    return b''.join(d[o:o + s] for o, s in (struct.unpack_from('>II', d, 16 * k) for k in range(4)))


def s1_model(d):
    """S1 X8PCnnn.BIN -> S3's layout: -1 after its four directory entries (S1's 795 then equals S3's).
    Chunk 3's animation records ({u16 frames | 0x1000 on demand, u16, u16 id, u16, u32 offset} from +28,
    -1 end): S3 loads each on-demand animation from a directory entry past the fourth (X014 0x06094AC0,
    0x060953AC), which S1's files do not have, and X014 faults decompressing whatever it finds. Those
    records become copies of the first ordinary animation with frames (id kept). -> (bytes, records changed)"""
    d = bytearray(d); struct.pack_into('>I', d, 0x40, 0xFFFFFFFF)
    o, s = struct.unpack_from('>II', d, 48)
    recs, p = [], o + 28
    while p + 12 <= o + s and struct.unpack_from('>h', d, p)[0] != -1: recs.append(p); p += 12
    base = next((r for r in recs if not d[r] & 0x10 and struct.unpack_from('>H', d, r)[0]), None)
    k = 0
    for r in recs:
        if d[r] & 0x10 and base is not None:
            idn = d[r + 4:r + 6]; d[r:r + 12] = d[base:base + 12]; d[r + 4:r + 6] = idn; k += 1
    return bytes(d), k


PACKS = 0x0609AA00                  # S3 X014: party-model pack rows {u32 file, u32 entry size, u32 entries' mask}, row c


def container_at(d, o):
    """the model container at offset o of a file (a 0x800-byte directory of {offset, size, room, 0} chunks, ended by
    -1 or 0): (its bytes up to its last chunk's room, [(offset, size)] of the chunks)"""
    ents = []
    for k in range(127):
        off, size, room, z = struct.unpack_from('>IIII', d, o + 16 * k)
        if off in (0, 0xFFFFFFFF): break
        ents.append((off, size, room))
    if len(ents) < 4: raise ValueError(f'no model container at {o:#x}')
    return d[o:o + max(e[0] + e[2] for e in ents)], [(e[0], e[1]) for e in ents]


def anim_defs(c3):
    """an animation chunk's definitions (from +0x1C, 12 bytes, 0xFFFF ended): [(record offset, start frame, frames, id,
    distance, commands)] (docs/DATA_FORMATS.md 6d; the start's 0x1000, loaded on demand, left out)"""
    out, p = [], 0x1C
    while struct.unpack_from('>H', c3, p)[0] != 0xFFFF:
        s, n, i, dist, co = struct.unpack_from('>HHHHI', c3, p)
        cm, q = [], co
        while struct.unpack_from('>H', c3, q)[0] != 0xFFFF: cm.append(struct.unpack_from('>HH', c3, q)); q += 4
        out.append((p, s & 0xFFF, n, i, dist, tuple(cm)))
        p += 12
    return out


def party_model(x14, s3read, c, t, v, src):
    """(23 Nov 2026, DECISIONS.md round 22: S1/S2 characters take S3's models) S3's party sub-model of character c, tier
    t, slot v (the weapon type's place in the character's list, X002 export 64) as a monster model file: X014's pack row
    c (PACKS) names the file, its entry size and which of the 12 tier x slot sub-models it holds; the entry is the
    container at entry x size, a container on its own as a monster's X8PCnnn file is (X014 loads a monster model's whole
    file, an entry's chunks at the same offsets). x14: S3's X014.BIN (base 0x06088000); s3read(file id): an S3 file.
    SRC: the source's own model file (X8PCnnn) for the animation ids. Where S3 keeps one of the source's clips under
    another id (the same start frame, frames and commands: S3's file kept the source's timeline), that definition takes
    the source's id and distance, so every action plays the clip it played on the source's model (S1's Spiriel: her
    Counter 0x70 is S3's halberd Special 1 0x80, her Special 1 0x80 is S3's Special 3 0xA0); the other definitions stay
    S3's. -> (bytes, S3's file id, entry, [(old id, new id)], [the source's ids S3 has neither under a window of the
    same nor as its own: those actions fall back as x014_anim_pick does])"""
    o = PACKS - 0x06088000 + 12 * c
    fid, size, mask = struct.unpack_from('>III', x14, o)
    k = 4 * t + v
    if not mask & (1 << k): raise SystemExit(f'party model {c:#x} tier {t} slot {v}: not in S3\'s pack (mask {mask:#x})')
    entry = bin(mask & ((1 << k) - 1)).count('1')
    body, ents = container_at(s3read(fid), entry * size)
    body = bytearray(body)
    o3, n3 = ents[3]
    tgt = anim_defs(bytes(body[o3:o3 + n3]))
    sdefs = []
    if src is not None:                                     # (None: the source has no model of its own)
        _, sents = container_at(src, 0)
        so3, sn3 = sents[3]
        sdefs = anim_defs(src[so3:so3 + sn3])
    ren, lost = {}, []
    for _, s, n, i, dist, cm in sdefs:
        same = [x for x in tgt if (x[1], x[2], x[5]) == (s, n, cm)]
        if any(x[3] == i for x in same): continue           # S3 has the clip under the same id
        x = next((x for x in same if x[0] not in ren), None)
        if x is not None: ren[x[0]] = (x[3], i, dist)
        elif not any(x[3] == i for x in tgt): lost.append(i)
    ids = [ren[x[0]][1] if x[0] in ren else x[3] for x in tgt]
    if len(set(ids)) != len(ids):
        raise SystemExit(f'party model {c:#x}: renaming {[(a, b) for a, b, _ in ren.values()]} gives two clips one id')
    for p, (old, new, dist) in ren.items():
        struct.pack_into('>HH', body, o3 + p + 4, new, dist)
    return bytes(body), fid, entry, sorted((a, b) for a, b, _ in ren.values()), lost


def stage_texdir(c):
    """S2/S1 stage chunk 2 -> S3's (S3's header {0x14, count, total bytes, 0, 0}, 8-byte entries, then the
    word-LZSS texture data): S2 and S1 have one more word in front (0x14 + 8 x count, where the data
    starts) and the data's byte length before the data; both dropped. None: not that layout."""
    if len(c) < 12: return None
    w0, w1, n = struct.unpack_from('>III', c, 0)
    if w1 != 0x14 or w0 != 0x14 + 8 * n or len(c) < 4 + w0 + 4: return None
    if struct.unpack_from('>I', c, 4 + w0)[0] != len(c) - 4 - w0 - 4: return None
    return c[4:4 + w0] + c[4 + w0 + 4:]


def stage_file(chunks):
    """an X2ST file: 0x800-byte directory of {offset, size, size rounded to sectors, 0}, chunks on sectors"""
    out = bytearray(0x800); at = 0x800
    for k, c in enumerate(chunks):
        r = -(-len(c) // 0x800) * 0x800
        struct.pack_into('>III', out, 16 * k, at, len(c), r)
        out += c + bytes(r - len(c)); at += r
    return bytes(out)


def s2_stage(d):
    """S2 X2ST stage -> S3's layout: chunk 2 by stage_texdir (8 bytes shorter); chunks 0 (palette + 8-bit
    256 x 128 floor page) and 1 are the same in both. Checked: the 22 S2 stages whose floor equals S3's
    same-numbered stage convert to S3's file byte for byte, padding aside (ENGINE_NOTES.md, combat scenery)."""
    d = bytearray(d)
    o, sz, al, z = struct.unpack_from('>IIII', d, 32)
    c = stage_texdir(bytes(d[o:o + sz]))
    if c is None: return bytes(d)                                          # not S2's layout
    d[o:o + sz] = c + bytes(sz - len(c))
    struct.pack_into('>I', d, 36, len(c))
    return bytes(d)


def s1_stage(d):
    """S1 X2ST stage -> S3's layout. Chunk 0: a 4-byte header, a palette of 128 or 256 colours (bit 15
    clear) and a 512 x 128 8-bit floor page; S3's: 256 colours (colour 0 = 0, bit 15 on the others) and a
    256 x 128 page, stretched over the same floor (S2's own copy of S1's wooden floor, X2ST002, is the
    page halved): halved here, each pixel pair averaged to the nearest colour of the page; pixels of
    colour 0 move to a free slot. Chunk 1 as it is; chunk 2 by stage_texdir. None: not S1's layout."""
    dirs = [struct.unpack_from('>II', d, 16 * k) for k in range(3)]
    c0, c1, c2 = (d[o:o + s_] for o, s_ in dirs)
    pn = (len(c0) - 0x10004) // 2
    t2 = stage_texdir(c2)
    if pn not in (128, 256) or t2 is None: return None
    pal = list(struct.unpack_from(f'>{pn}H', c0, 4)) + [0] * (256 - pn)
    px = c0[4 + 2 * pn:4 + 2 * pn + 0x10000]
    used = sorted(set(px)); rgb = {i: (pal[i] & 31, pal[i] >> 5 & 31, pal[i] >> 10 & 31) for i in used}
    cache, page = {}, bytearray(0x8000)
    for y in range(128):
        for x in range(256):
            a_, b_ = px[512 * y + 2 * x], px[512 * y + 2 * x + 1]
            if a_ != b_:
                k = (min(a_, b_), max(a_, b_))
                if k not in cache:
                    t = [(u + v) / 2 for u, v in zip(rgb[a_], rgb[b_])]
                    cache[k] = min(used, key=lambda i: sum((p - q) ** 2 for p, q in zip(rgb[i], t)))
                a_ = cache[k]
            page[256 * y + x] = a_
    if 0 in page:
        free = next((k for k in range(1, 256) if k not in set(page) and (k >= pn or not pal[k] or k not in used)), None)
        if free is None: raise SystemExit('S1 stage: no free palette slot for colour 0')
        pal[free] = pal[0]; page = page.replace(bytes(1), bytes([free]))
    pal = [0] + [v | 0x8000 for v in pal[1:]]
    return stage_file([struct.pack('>256H', *pal) + bytes(page), c1, t2])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('--rows', required=True); ap.add_argument('--fallback-row', type=lambda v: int(v, 0))
    ap.add_argument('--out'); ap.add_argument('--base-count', type=int)
    ap.add_argument('--src', default='S2', choices=sorted(SOURCES), help='source disc (scenario bank: S2 2, PD 3)')
    ap.add_argument('--standalone', nargs='?', const='', metavar='DIR',
                    help='the Premium Disc Standalone: no S3 file read (the PD\'s own shared text, merged kanji; engine '
                    'files from DIR, default Work/pdstand/base; S3\'s names from data/pd_standalone/s3_files.json)')
    a = ap.parse_args()
    SRC = SOURCES[a.src]; tag = a.src
    SA = None                                       # --standalone: the folder of the S3-layout files made from the PD
    if a.standalone is not None:
        if tag != 'PD': raise SystemExit('--standalone: the Premium Disc only (docs/PD_STANDALONE.md)')
        sys.path.insert(0, os.path.join(HERE, '..', 'decomp'))
        import pd_base
        SA = a.standalone or pd_base.OUT
        if not os.path.exists(os.path.join(SA, 'X002.BIN')): raise SystemExit(f'{SA}: run tools/decomp/pd_base.py make first')
        pd_names = json.load(open(pd_base.S3_FILES, encoding='utf-8'))
        pd_text = json.load(open(pd_base.TEXT_MAP, encoding='utf-8'))
    s3mod = lambda n: os.path.join(SA, n) if SA else os.path.join(a.work, 'S3', n)   # an S3 engine file (or its PD-made one)
    out = a.out or os.path.join(a.work, 'port', 'S2scenes'); mod = os.path.join(out, 'mod')
    os.makedirs(mod, exist_ok=True)
    for n in os.listdir(mod): os.remove(os.path.join(mod, n))      # no stale files from an earlier run
    rows = rows_arg(a.rows)
    s2 = Iso(x5lib.DISCS[tag]); s2f = list(s2.walk()); by = {e['dirindex']: e for e in s2f}
    from xlate import Xlate
    xl = Xlate.load(os.path.join(a.work, 'port', 'xlate_%s_S3.json' % tag))
    SRC_LOADERS = {a_ for a_, v in xl.fn.get('1ST', {}).items() if v[0] in S3_LOADERS}   # the source's 1ST loaders
    s3n = a.base_count or (pd_names['first_id'] + len(pd_names['names']) if SA else
                           max(e['dirindex'] for e in Iso(S3_DISC).walk()) + 1)
    x002 = s2.read(next(e for e in s2f if e['name'] == 'X002.BIN')['lba'], next(e for e in s2f if e['name'] == 'X002.BIN')['size'])
    read = lambda fid: s2.read(by[fid]['lba'], by[fid]['size'])
    banks = x5port.disc_banks(tag); _, fam = x5port.families(banks)
    # text_blocks (build 64): an outlier bank (its own layout, e.g. the names bank X5JINMEI that S2's Gabriel
    # and ending scenes use) ported for the listed rows as a field bank whose dialogue is one block [lo, hi)
    blk_hi = {}
    for x5n_, (lo_, hi_, rows_) in SRC.get('text_blocks', {}).items():
        fam[x5n_] = ('field', lo_, lo_); blk_hi[x5n_] = (hi_, set(rows_))
    sprite_ids = {e['dirindex'] for e in s2f if e['name'].endswith(('.CHP', '.CHR', '.SPR'))}
    s3x5 = {} if SA else {n: d for n, i, d in x5lib.iter_x5('S3')}
    def shared_part(kind):
        """--standalone: the shared part (S3's ids 0 .. the family's start) from the PD's own family bank, that bank"""
        fb = banks[pd_base.TEXT_FAMILIES[kind][2]]
        return pd_base.shared_strings(kind, fb), fb
    files, rep, scene_rows, shifts, done, literal_ids, s2ids = {}, [], [], {}, {}, set(), {}
    flagged = set()
    itm = SRC.get('items'); iremap, inew, ishops = {}, [], None
    if itm:                                         # item ids (tools/port/items.py)
        txt_ = x5lib.codes_to_text
        s3b_ = x5lib.X5(s3x5['X5SAMPLE.BIN'], 'X5SAMPLE.BIN').strings
        nb_ = banks[SRC['names_bank'][0] if 'names_bank' in SRC else max(banks, key=lambda k: len(banks[k].strings))].strings
        x2s = open(os.path.join(a.work, tag, 'X002.BIN'), 'rb').read()
        x2b = int(open(os.path.join(a.work, tag, 'X002.BIN.setup')).read().split()[1], 16)
        x23 = open(s3mod('X002.BIN'), 'rb').read()
        s3rows = items.rows(x23, 0x0602A000, items.S3_ROWS, 300)
        srows = items.rows(x2s, x2b, itm['table'], itm['n'])
        iremap, inew = items.item_map(tag, srows, [txt_(nb_[itm['names'] + i]) for i in range(itm['n'])],
                                      [txt_(nb_[itm['descs'] + i]) for i in range(itm['n'])],
                                      s3rows, [txt_(s3b_[items.S3_NAMES + i]) for i in range(300)])
        s3names_ = {txt_(s3b_[items.S3_NAMES + i]): i for i in range(1, 300)}
        for it in inew:                             # icon: S3's item of the same name (the bound Elbesem Orb),
            r_ = bytes.fromhex(it['row'])           # S3's maps' for the ruin maps, else the nearest weapon
            it['icon_from'] = (s3names_[it['name']] if it['name'] in s3names_ else
                               it['src'] if 0xE9 <= it['src'] <= 0xEE else items.icon_from(r_, s3rows))
        x23s = open(os.path.join(a.work, tag, 'X023.BIN'), 'rb').read()
        ishops = items.shop_lists(x23s, 0x06078000, itm['shops'], iremap)
        rep.append(f'items: {len(iremap)} {tag} ids remapped: ' + ', '.join(
            f'{k:#x}->{v:#x} ({next((n_["name"] for n_ in inew if n_["src"] == k), "S3")})' for k, v in sorted(iremap.items())))

    fi = SRC.get('filled_items')
    if fi:                                          # build 81: items in S3's empty slots keep their id (items.py)
        txt_ = x5lib.codes_to_text
        fb_ = banks[fi['bank']].strings
        x2s = open(os.path.join(a.work, tag, 'X002.BIN'), 'rb').read()
        x2b = int(open(os.path.join(a.work, tag, 'X002.BIN.setup')).read().split()[1], 16)
        x23 = open(s3mod('X002.BIN'), 'rb').read()
        s3rows = items.rows(x23, 0x0602A000, items.S3_ROWS, 300)
        srows = items.rows(x2s, x2b, fi['table'], fi['n'])
        for it in items.filled_slots(srows, s3rows, [txt_(fb_[fi['names'] + i]).rstrip('\x00') for i in range(fi['n'])],
                                     [txt_(fb_[fi['descs'] + i]).rstrip('\x00') for i in range(fi['n'])]):
            it['icon_from'] = items.icon_from(bytes.fromhex(it['row']), s3rows)
            inew.append(it)
            rep.append(f'items: {tag} {it["id"]:#x} {it["name"]} in an empty S3 slot (icon of {it["icon_from"]:#x})')

    def monster_swaps(bid):
        """S2 X012 0x06075354: in battles 71-76 (X1BTL230, shared by 70-76) placed monster 23 and 19
        become entries of two byte tables indexed by battle id (S2 X012 0x0607BA11 / 0x0607BA19)."""
        lo, hi, tabs = SRC['monster_swaps']
        if not lo <= bid <= hi: return None
        e = next(e for e in s2f if e['name'] == 'X012.BIN'); x = s2.read(e['lba'], e['size'])
        return {m: x[t - 0x06070000 + bid] for m, t in tabs}

    def put(kind, fid, data):
        name = SRC['prefix'] + f'{KIND[kind]}{fid:04X}.' + ('BIN' if kind in ('x1', 'x5') else kind.upper())
        if name in files and files[name] != data: raise SystemExit(f'{name}: two different contents')
        files[name] = data
        return name

    def port_map(m):
        """a source map as S3's engine reads it"""
        md, mf = mpd.model_chunk(mpd.to_s3(read(m)))                  # S1 streaming maps: what S1 copies to 0x060A0000
        if SRC.get('map_tint') is False: md = mpd.zero_tint(md)[0]    # S1's engine applies no header tint
        if SRC.get('map_backlight') is False: md = mpd.clear_backlight(md)[0]   # nor the back-light step (S1 battle 1 dark)
        if mf and m not in flagged: flagged.add(m); rep.append(f'{by[m]["name"]}: model table for 0x060A0000, {mf}')
        return md

    # pass 1: rows, their banks and every message id their scene files use
    info, need = [], collections.defaultdict(set)
    for r in rows:
        row = dict(zip(COLS, struct.unpack_from('>8H', x002, SRC['table'] + 16 * r)))
        x1n, x5n = by[row['x1']]['name'], by[row['x5']]['name']
        kind, fstart, _ = fam[x5n]
        if kind == 'outlier' or (x5n in blk_hi and r not in blk_hi[x5n][1]):
            rep.append(f'SKIPPED {tag} scene {r} ({x1n}): {x5n} has its own layout (not ported automatically)')
            continue
        if SRC.get('layout'):                       # S1: scene files converted to S3's layout first
            lp = os.path.join(a.work, tag, SRC['layout'], x1n)
            if not os.path.exists(lp):
                rep.append(f'SKIPPED {tag} scene {r} ({x1n}): not converted (battle scene)'); continue
            orig = open(lp, 'rb').read()
        else:
            orig = read(row['x1'])
        hi = blk_hi[x5n][0] if x5n in blk_hi else len(banks[x5n].strings)
        dia = x5refs.scan_scene(orig, X1BASE, fstart, hi, SRC['curmsg'])
        low = x5refs.scan_scene(orig, X1BASE, 1, fstart, SRC['curmsg'])
        # dialogue range: stored to the message global, passed to a known call (not the flag functions), or
        # stored elsewhere (scene variables holding a conversation's first id; reported). Build 68: the
        # source's own flag functions count too (S1's X002 is at 0x06028800: X1OBACHR's flag_test(0x902)
        # became 0xA37), and an argument to a call whose target the scan can't tell is left alone
        flags_ = FLAG_FUNCS | {SRC.get('x002', 0x0602A000) + 12 * k for k in (12, 13, 14)}
        sites = [s_ for s_ in dia if s_['use'] in ('curmsg', 'store')
                 or (s_['use'].startswith('arg') and s_['target'] is not None and s_['target'] not in flags_)]
        rep += [f'  {x1n}: id 0x{s_["value"]:X} at {s_["pc"]:08X} stored to a variable: renumbered as a message' for s_ in dia if s_['use'] == 'store']
        sites += [s_ for s_ in low if s_['use'] == 'curmsg' or (s_['use'] == 'arg r4' and s_['target'] == SRC['syswin'])]
        for s_ in dia:                              # 'arg rN -> target' (? = the scan couldn't tell): check_text.py
            if s_ not in sites:
                u_ = s_['use'] + ((f' -> {s_["target"]:08X}' if s_['target'] is not None else ' -> ?') if s_['use'].startswith('arg') else '')
                rep.append(f'  {x1n}: id 0x{s_["value"]:X} at {s_["pc"]:08X} ({u_}) left alone')
        names = place_names(orig)
        talks = [] if x1n.startswith('X1BTL') else talk_ids(orig)
        need[x5n] |= {s_['value'] for s_ in sites if s_['value'] < fstart} | {v for o, v in names + talks if v < fstart}
        info.append((r, row, x1n, x5n, sites, names, orig))
    # character names in dialogue (code 0x11): for the unified roster (charmap.name_codes)
    nb, nbase = SRC.get('names_bank', ('X5JINMEI.BIN', charmap.NAME_BASE))
    nm_src = charmap.names(banks[nb], nbase) if 'charmap' in SRC else None
    nm_dst = charmap.names(x5lib.X5(s3x5['X5JINMEI.BIN'], 'X5JINMEI.BIN')) if nm_src else None
    # pass 2: banks (S3 shared part, the bank's dialogue at the S3 family start, then S2 shared-range
    # strings the scenes use that S3's shared part lacks); id maps
    # --standalone: the shared part is the PD's own (pd_base.shared_strings), each string's kanji codes index the table
    # of the file it comes from (origin: the PD's family bank or the bank itself), merged into one table at the end
    idmap = {}
    # --standalone: also the source's banks no row names whose name is one of S3's (X5BTL99: X001's combat test loads
    # it by S3's id): the image holds them under S3's names, so they too are in S3's numbering
    sa_extra = {n_ for n_ in banks if n_ in pd_names['names'] and fam[n_][0] != 'outlier'} if SA else set()
    for x5n in sorted(need.keys() | {i[3] for i in info} | sa_extra):
        kind, fstart, _ = fam[x5n]
        fam_start, tname = x5port.S3_FAMILY[kind]
        src = banks[x5n]
        block = x5n in blk_hi                           # an outlier's dialogue block only, after S3's shared part
        if SA:
            sh_, fb_ = shared_part(kind)
            t = None
            strings = [list(x) for x in sh_[:fam_start]]
            origin = [fb_] * len(strings)
        else:
            t = x5lib.X5(s3x5[tname], tname)
            strings = [list(x) for x in t.strings[:fam_start]]
            origin = [t] * len(strings)
        strings += [list(x) for x in src.strings[fstart:blk_hi[x5n][0] if block else None]]
        origin += [src] * (len(strings) - len(origin))
        for k in range(1, SRC['monsters'] if not block else 1):   # monster names: the source's, as its bank's battles use
            strings[S3_MONSTER_NAMES + k] = list(src.strings[SRC['names'] + k])   # its monster ids and stats
            origin[S3_MONSTER_NAMES + k] = src
        if len(src.strings) > JOIN_TWO and not block:   # X022 12's two-character join: S3 never shows it, and S3's
            strings[JOIN_TWO] = list(src.strings[JOIN_TWO])   # 0x3A names one; S1/S2's names both (Masqurin and Grace)
            origin[JOIN_TWO] = src
        if SRC.get('spell_names') and not block:        # (22 Nov 2026) the source's spells past S3's 74: their names at
            first_, n_, to_ = SRC['spell_names']        # ids of their own (banks.h BANK_PD_SPELL_MSG, bank_spell_msg)
            for k in range(n_):
                strings[to_ + k] = list(src.strings[first_ + k])
                origin[to_ + k] = src
        shift = fam_start - fstart
        m, extra = {}, 0
        if SA:                                          # the source's shared ids -> S3's by the id map itself
            inv = {}
            for i_, n_, j_ in pd_text[kind]['runs']:
                for k_ in range(n_): inv.setdefault(j_ + k_, i_ + k_)
            for k in sorted(need[x5n]):
                if k in inv: m[k] = inv[k]
                else: m[k] = len(strings); strings.append(list(src.strings[k])); origin.append(src); extra += 1
        else:
            # (9 Dec 2026, SF3PC: the Japanese S2 disc) matched by glyphs: a kanji code indexes the table of its own file,
            # so the same codes in S3's and the source's banks can be different characters
            by_text = {}
            for k in range(fam_start - 1, 0, -1): by_text[tuple(x5port.glyphs(t.strings[k], t))] = k
            for k in sorted(need[x5n]):
                key = tuple(x5port.glyphs(src.strings[k], src))
                if key in by_text: m[k] = by_text[key]
                else: m[k] = len(strings); strings.append(list(src.strings[k])); origin.append(src); extra += 1
        nn = npos = 0
        for k in range(fam_start, len(strings) if nm_src else 0):
            if SRC.get('possessive'):               # S1's code 28 (charmap.possessive) before name_codes reads codes S3's way
                strings[k], c_ = charmap.possessive(strings[k], nm_src); npos += c_
            strings[k], c_ = charmap.name_codes(strings[k], nm_src, nm_dst, SRC['charmap']); nn += c_
        if npos: rep.append(f'{x5n}: {npos} S1 possessive codes (28) written out')
        if SA:
            strings, kanji = x5port.merge_kanji(strings, origin)
            data = x5lib.encode(strings, src.font_base, kanji, check=False)
        else:
            kanji = t.font_kanji
            raw, legacy_k = [list(x) for x in strings], []
            if kanji or src.font_kanji:
                # S3's own (Japanese) bank carries its whole kanji table (781 glyphs in X5ASPI_2); the strings of S3's
                # family that the source's dialogue replaces leave glyphs nothing uses, and with the source's English
                # dialogue longer than the Japanese it replaces the bank passed 64 KB (X5ASPI_2: 65,960) on the
                # original discs alone. Only the glyphs the bank's strings use are kept (28 Nov 2026, SF3PC request
                # 40). A translated S3 has no table: this branch does not run and its output is the same as before
                # (9 Dec 2026, SF3PC: the Japanese S2 disc stopped here, "kanji code 0x40d past its file's table") each
                # string's codes index the table of the file it comes from (origin: S3's bank or the source's), not
                # always S3's: the translated S2 has no kanji, so only the Japanese S2 showed it
                if not src.font_kanji:
                    # a source with no kanji table (the US S1: one 224-glyph table) whose string still holds codes of
                    # 0x100 and up: X5DREAM's Japanese debug text (S1 0x831, 'DREAM' of the debug scene select), which
                    # the original reads past its own font. No glyph to carry over; as before (main's port) the codes
                    # index S3's table, so the string keeps being S3's glyphs, not a stop
                    for k_ in range(fam_start, len(strings)):
                        if origin[k_] is src and x5port.has_kanji(strings[k_]): origin[k_] = t; legacy_k.append(k_)
                    if legacy_k: rep.append(f'{x5n}: {len(legacy_k)} strings of {tag} hold kanji codes with no table in its '
                                            f'file (read as S3\'s table, as before): ' + ', '.join(f'{k_:#x}' for k_ in legacy_k[:6]))
                strings, kanji = x5port.merge_kanji(strings, origin)
            data = x5lib.encode(strings, t.font_base, kanji, check=False)
            if len(data) > x5lib.X5_RAM_LIMIT:
                # still over the area (the original S3 is Japanese, its shared part and S1's longer English dialogue: SF3PC
                # request 40, O171): blank the shared strings the scenario's data can't name, a group at a time, as far as
                # it takes (a translated S3's bank never gets here)
                strings, kanji, data, gone = shrink_shared(raw, origin, t, fam_start, m,
                                                           unused_groups(SRC, iremap, kind), x5n)
                if gone: rep.append(f'{x5n}: shared strings {tag} never names blanked to fit 64 KB: ' + ', '.join(gone))
        if len(data) > x5lib.X5_RAM_LIMIT:
            if os.environ.get('DBGBANK'):
                print('OVER', x5n, len(data), flush=True)
                if not SA: size_report(raw, origin, t, fam_start, m, x5n, SRC)
            else: raise SystemExit(f'{x5n}: ported bank too big ({len(data)})')
        if nn: rep.append(f'{x5n}: {nn} character names in dialogue for the unified roster')
        idmap[x5n] = (lambda k, m=m, fstart=fstart, shift=shift: m[k] if k < fstart else k + shift)
        shifts[x5n] = data
        rep.append(f'{x5n}: {kind} bank, dialogue 0x{fstart:X}.. shift {shift:+d}; shared-range ids '
                   + ', '.join(f'{k:X}->{v:X}' for k, v in sorted(m.items())) + f' ({extra} appended); {len(data)} bytes'
                   + (f'; the shared part the PD\'s own ({pd_base.TEXT_FAMILIES[kind][2]}), {len(kanji) // 24} kanji'
                      if SA else ''))
    # engine functions the source has and S3 lacks (transplant.py), and a stub for other unmapped calls
    tblob, tcall, tnoop, tdata, tslots, tforce = b'', {}, None, {}, {}, set()
    tmod = {}                                   # stub address -> source module (X012/X022 slots share addresses)
    if SRC.get('transplants'):
        load = BANK_DATA(SRC['bank']) + TRANSPLANT_AT; wanted = []
        for mname, slot in SRC['transplants']:
            mp = os.path.join(a.work, tag, mname + '.BIN'); md = open(mp, 'rb').read()
            mb = int(open(mp + '.setup').read().split()[1], 16)
            entry = struct.unpack_from('>I', md, 12 * slot + 8)[0]; wanted.append((mname, entry)); tcall[mb + 12 * slot] = entry
            tmod[mb + 12 * slot] = mname
        tz = SRC.get('terrain'); tdat = ()
        if tz:
            wanted += [(tz['module'], e) for e in tz['slots'].values()]; tdat = [(tz['module'],) + tuple(tz['data'])]
        for mname, slot in SRC.get('force_transplants', ()):     # replace the address map's pairing
            mp = os.path.join(a.work, tag, mname + '.BIN'); md = open(mp, 'rb').read()
            mb = int(open(mp + '.setup').read().split()[1], 16)
            entry = struct.unpack_from('>I', md, 12 * slot + 8)[0]; wanted.append((mname, entry))
            tcall[mb + 12 * slot] = entry; tforce.add(mb + 12 * slot); tmod[mb + 12 * slot] = mname
        tblob, tnew, trep = transplant.build(a.work, tag, wanted, load, data=tdat,
                                             force={e for m_, e in SRC.get('force_copy', ())})
        tslots = {k: tnew[e] for k, e in tz['slots'].items()} if tz else {}
        tcall = {stub: tnew[e] for stub, e in tcall.items()}
        for (mname, slot), addr in SRC.get('native', {}).items():
            mp = os.path.join(a.work, tag, mname + '.BIN')
            tcall[int(open(mp + '.setup').read().split()[1], 16) + 12 * slot] = addr
            rep.append(f'{tag} {mname} slot {slot} -> S3 {addr:08X} (the same function, not exported)')
        tblob += bytes(-len(tblob) % 4); tnoop = load + len(tblob); tblob += bytes([0x00, 0x0B, 0xE0, 0x00])   # rts; mov #0,r0
        rep += trep
        for mname, slot, size in SRC.get('data_slots', ()):     # data: a copy and a word pointing at it
            mp = os.path.join(a.work, tag, mname + '.BIN'); md = open(mp, 'rb').read()
            mb = int(open(mp + '.setup').read().split()[1], 16)
            ptr = struct.unpack_from('>I', md, 12 * slot)[0]
            tblob += bytes(-len(tblob) % 4); cell = load + len(tblob)
            tblob += struct.pack('>I', cell + 4) + md[ptr - mb:ptr - mb + size]
            tdata[mb + 12 * slot] = cell
            rep.append(f'{tag} {mname} slot {slot}: {size} bytes of data from {ptr:08X} -> {cell + 4:08X} (slot word {cell:08X})')
    # pass 3: scene files
    for r, row, x1n, x5n, sites, names, orig in info:
        if x1n not in done:
            rp = os.path.join(a.work, 'port', tag, x1n)
            if not os.path.exists(rp): raise SystemExit(f'{rp}: run retarget.py WORK {x1n} first')
            d = bytearray(open(rp, 'rb').read())
            # talk tables as retarget left them (one scan, for the ids and charmap's keys); an action that
            # is also a message site's pool word is renumbered once, by set_sites
            unres = []
            tables = [] if x1n.startswith('X1BTL') else talk_tables(bytes(d), unres)
            pools = {s_['pool'] - X1BASE for s_ in sites}
            talks = [(o, v) for o, v in talk_ids(bytes(d), tables) if o not in pools]
            rep += [f'  {x1n}: X022 slot 10 call at {u:08X}: its talk table not found (lines keep the source ids)' for u in unres]
            set_sites(d, sites, idmap[x5n], rep, x1n)
            for o, v in names: struct.pack_into('>I', d, o, idmap[x5n](v))
            for o, v in talks: struct.pack_into('>I', d, o, idmap[x5n](v))
            if talks: rep.append(f'  {x1n}: {len(talks)} talk-table message ids renumbered')
            rj = json.load(open(rp[:-4] + '.json', encoding='utf-8'))
            redirect_loads(d, rj, rep, x1n, SRC['thunk'])
            if tslots and s1layout.header_slots(bytes(d), X1BASE) == s1layout.S3_BATTLE_SLOTS:   # terrain rules
                for k, addr in tslots.items(): struct.pack_into('>I', d, 12 * k + 8, addr)
                rep.append(f'  {x1n}: battle slots ' + ', '.join(f'{k} -> {v:08X}' for k, v in sorted(tslots.items())))
            if tnoop:                                  # calls retarget could not map: transplants or the stub
                tc = tn = 0
                for ref in rj.get('refs', []):
                    if ref['status'] == 'unmapped' and int(ref['src'], 16) in tdata:     # a data slot: its copy
                        struct.pack_into('>I', d, int(ref['at'], 16) - X1BASE, tdata[int(ref['src'], 16)]); tc += 1; continue
                    v = int(ref['src'], 16)
                    if v in tmod and ref.get('module') != tmod[v]: continue    # the other overlay's slot
                    if ref['where'] == 'code' and v in tforce:   # a mapping the address map got wrong: the source's own
                        struct.pack_into('>I', d, int(ref['at'], 16) - X1BASE, tcall[v]); tc += 1; continue
                    if ref['status'] != 'unmapped' or ref['where'] != 'code' or 'call' not in ref['roles']: continue
                    nv = tcall.get(v, tnoop if ref['kind'] == 'slot' else None)
                    if nv is None: continue
                    struct.pack_into('>I', d, int(ref['at'], 16) - X1BASE, nv)
                    if nv == tnoop: tn += 1; rep.append(f'  {x1n}: call {v:08X} ({ref["module"]} {ref["method"]}) -> stub')
                    else: tc += 1
                if tc or tn: rep.append(f'  {x1n}: {tc} calls -> transplanted functions, {tn} -> stub')
            if SRC.get('charmap'):                    # character ids -> the unified (S3) ids
                nd, cc, cs = charmap.remap(bytes(d), 'battle' if x1n.startswith('X1BTL') else 'field', SRC['charmap'],
                                           talk=tables)
                d = bytearray(nd)
                if cs:
                    rep.append(f'  {x1n}: character ids: ' + ', '.join(f'{k} {v}' for k, v in cc.items() if v)
                               + ' (' + ', '.join(sorted({f'{a_:X}->{b_:X}' for o_, w_, a_, b_ in cs})) + ')')
            literal_ids.update(f_['src_id'] for f_ in rj.get('files', []) if isinstance(f_.get('src_id'), int))
            # ids the flow analysis loses where branches merge before one loader call (HQ: ENEMYS.CHP
            # or ENEMYS2.CHP): a sprite file's id loaded straight into r4 near a loader literal
            ol = list(x5refs.literal_loads(orig, X1BASE))
            lpc = [o_ for o_, r_, a_, v_, z_ in ol if z_ == 4 and v_ in SRC_LOADERS]
            for o_, r_, a_, v_, z_ in ol:
                if r_ == 4 and v_ in sprite_ids and any(abs(o_ - q) < 0x200 for q in lpc): literal_ids.add(v_)
            for s_ in x5refs.scan_scene(orig, X1BASE, 2, len(by) + 2, SRC['curmsg']):
                if s_['use'] == 'arg r4' and (s_['target'] in SRC_LOADERS or s_['target'] == X039_PLAY): literal_ids.add(s_['value'])
            if itm and iremap:                        # item ids (tools/port/items.py)
                nt_ = items.remap_treasure(d, X1BASE, iremap)
                ch_ = items.remap_sites(d, read(row['x1']), itm['base'], itm.get('sites', ()), x1n, iremap)
                if nt_ or ch_:
                    rep.append(f'  {x1n}: items: {nt_} treasure rows' + ''.join(f', literal {a_:08X} {o_:#x}->{n_:#x}' for a_, o_, n_ in ch_))
            done[x1n] = bytes(d)
            rep.append(f'{x1n}: {len(sites)} message ids in code, {len(names)} place names')
        ids = {}
        for c in ('x1', 'x5', 'mpd', 'chr'):          # column 'chp' is the battle id (game state +0x18), not a file
            if row[c]: s2ids[row[c]] = None           # S2 ids the port adds (merged id filled in below)
        ids['x1'] = put('x1', row['x1'], done[x1n])
        swaps = SRC.get('monster_swaps') and monster_swaps(row['chp'])
        if swaps:                                     # S2 X012 swaps monsters by battle id: a copy per row
            name = SRC['prefix'] + f'V{r:04X}.BIN'
            files[name], k = swap_monsters(done[x1n], swaps); ids['x1'] = name
            rep.append(f'{x1n} row {r} (battle {row["chp"]}): own copy {name}, monsters '
                       + ', '.join(f'{a}->{b}' for a, b in swaps.items()) + f' in {k} slots')
        ids['x5'] = put('x5', row['x5'], shifts[x5n])
        ids['mpd'] = put('mpd', row['mpd'], port_map(row['mpd']))
        ids['chr'] = put('chr', row['chr'], read(row['chr']))
        scene_rows.append((r, row, ids))
    for x5n in sorted(sa_extra - {i[3] for i in info}):   # --standalone: the banks no row names (above)
        i_ = next(e['dirindex'] for e in s2f if e['name'] == x5n)
        s2ids[i_] = put('x5', i_, shifts[x5n])
        rep.append(f'{x5n}: no row names it; ported as {s2ids[i_]} (its name is one of S3\'s)')
    # per-front maps (build 79): the source's X002 table of 40-byte entries {u32 scene, u8 music[4], u32 map[4],
    # u32 sheet[4]} by active force (S1's and S2's ruins fronts); S3's engine reads one such table, so
    # cart/banks.c fronts_load gives it each bank's (build_sf3x.py fronts_block). Their maps join the bank's files
    fronts = []
    if SRC.get('fronts'):
        fo, fn = SRC['fronts']
        for k in range(fn):
            e = x002[fo + 40 * k:fo + 40 * k + 40]
            ent = {'scene': struct.unpack_from('>I', e, 0)[0], 'music': list(e[4:8]), 'mpd': [], 'chr': []}
            for m in struct.unpack_from('>4I', e, 8):
                if m: s2ids[m] = put('mpd', m, port_map(m))
                ent['mpd'].append(s2ids[m] if m else 0)
            for c in struct.unpack_from('>4I', e, 24):
                if c: s2ids[c] = put('chr', c, read(c))
                ent['chr'].append(s2ids[c] if c else 0)
            fronts.append(ent)
        rep.append(f'per-front maps: {len(fronts)} entries (' + ', '.join(
            f'scene {f_["scene"]}: ' + '/'.join(by[m]['name'] if m in by else '-' for m in struct.unpack_from('>4I', x002, fo + 40 * k + 8))
            for k, f_ in enumerate(fronts)) + ')')
    # S2 files the scenes load by literal id: modules and engine-shared data by name, S3-identical
    # files by content, others added as _2F<id>
    s2list = json.load(open(os.path.join(a.work, tag, 'files.json'), encoding='utf-8'))
    if SA:                                          # S3's names in id order; under each, the PD's own file of that name
        sha_ = {f_['name']: f_['sha1'] for f_ in s2list}
        s3list = [dict(name=n_, dirindex=pd_names['first_id'] + k_, sha1=sha_[n_])
                  for k_, n_ in enumerate(pd_names['names']) if n_ in sha_]
    else:
        s3list = json.load(open(os.path.join(a.work, 'S3', 'files.json'), encoding='utf-8'))
    s3name = {f_['name']: f_['dirindex'] for f_ in s3list}; s3sha = {f_['sha1']: f_['dirindex'] for f_ in s3list}
    s2meta = {f_['dirindex']: f_ for f_ in s2list}
    def shared(i):
        f_ = s2meta.get(i)
        if not f_: return None
        nm = f_['name']
        if (nm.startswith('X0') and nm.endswith('.BIN')) or nm in S3_SHARED: return s3name.get(nm)
        return s3sha.get(f_['sha1'])
    # every S2 sprite sheet (.CHP, .SPR: 19 MB) rides along: scenes also pick them from data tables
    # (HQ soldiers: CBF*.CHP by table), which no static scan sees
    carry = set(literal_ids) | {i for i, f_ in s2meta.items() if f_['name'].endswith(('.CHP', '.SPR'))}
    for i in sorted(carry):
        if i in s2meta and i not in s2ids and shared(i) is None:
            nm = s2meta[i]['name']
            name = SRC['prefix'] + f'F{i:04X}.' + nm.rsplit('.', 1)[-1]
            files[name] = read(i); s2ids[i] = name
            rep.append(f'added {nm} ({tag} file {i:#x}' + (', loaded by id' if i in literal_ids else '') + f') as {name}')
    # bank data (cart/banks.c, loaded to the cart at boot): S2's monster stats for bank 2's battles
    x019 = read(next(e for e in s2f if e['name'] == 'X019.BIN')['dirindex'])
    stats = x019[SRC['stats']:SRC['stats'] + 0x4C * SRC['monsters']]   # the source's records as they are
    if iremap:
        stats, k_ = items.remap_x019(stats, SRC['monsters'], iremap)
        rep.append(f'items: {k_} item fields of {tag} monster records remapped')
    bdname = SRC['prefix'] + 'B0000.BIN'
    # battle music by monster (S3's X007 reads (monster, music) byte pairs ending in 0xFF, default 5): from
    # the source X007's per-monster table (S2 0x0605D510, 192 bytes), docs/MUSIC_AUDIT.md
    pairs = bytes([0xFF, 0]) if SRC.get('music_default') else b''
    if SRC.get('music'):
        x007 = os.path.join(a.work, tag, 'X007.BIN')
        base7 = int(open(x007 + '.setup').read().split()[1], 16); m = open(x007, 'rb').read()
        t = m[SRC['music'] - base7:SRC['music'] - base7 + SRC.get('music_n', 192)]
        pairs = b''.join(bytes([k, v]) for k, v in enumerate(t) if v != 5 and k < 0xFF) + bytes([0xFF, 0])
    gfx = SRC.get('gfx'); g_own = []; g_models = None; g_hudfile = None
    sm = SRC.get('models')
    if (gfx and gfx.get('hud') == 'by name') or sm:   # combat models (and S1's HUD figures by name below)
        s3b = shared_part('field')[0] if SA else x5lib.X5(s3x5['X5SAMPLE.BIN'], 'X5SAMPLE.BIN').strings
        srcb = banks[SRC['names_bank'][0] if 'names_bank' in SRC else info[0][3]].strings   # monster names: any scene bank
        txt = lambda x: x5lib.codes_to_text(x)
        la = json.load(open(os.path.join(HERE, SRC['lookalikes']), encoding='utf-8')) if SRC.get('lookalikes') else {}
        # combat models (X014: byte pairs monster -> model at 0x0609CED0, others their own id). With
        # SRC['models']: the source's own monster -> model mapping (S1: X014's compare chain; S2: its
        # halfword pairs), then per model file: the same model in S3, else S3's version of the same
        # monster, else S3's monster of the monster's name, else the source's file rides along (a model
        # past S3's, cart/banks.c x014_model_file; S1's converted). A stand-in in the lookalikes file
        # wins; unused monsters (dummy files) go by name. Without it: by name
        src_n = [txt(srcb[SRC['names'] + k]) for k in range(SRC['monsters'])]
        s3_n = [txt(s3b[S3_MONSTER_NAMES + k]) for k in range(212)]
        x14m = open(s3mod('X014.BIN'), 'rb').read(); o_ = 0x0609CED0 - 0x06088000; mp3 = {}
        while x14m[o_] != 0xFF: mp3[x14m[o_]] = x14m[o_ + 1]; o_ += 2
        by3 = {}
        for m3, nm in enumerate(s3_n): by3.setdefault(nm, m3)
        s3iso_ = s2 if SA else Iso(S3_DISC); s3x8 = {}; s3real = set()   # (standalone: the PD's own, under S3's names)
        for e in sorted(s3iso_.walk(), key=lambda e: e['name']):
            if SA and e['name'] not in s3name: continue
            if e['name'][:4] == 'X8PC' and e['name'][4:7].isdigit() and 0 <= int(e['name'][4:7]) - 700 < S3_MODELS_N:
                d_ = s3iso_.read(e['lba'], e['size'])
                if model_body(d_) is None: continue
                s3real.add(int(e['name'][4:7]) - 700)
                s3x8.setdefault(model_body(d_) if sm and sm.get('chain') else d_, int(e['name'][4:7]) - 700)
        def by_name(m):
            nm = la.get(src_n[m], src_n[m])
            if not nm or nm in ('?', '???'): return None
            m3 = m if m < len(s3_n) and s3_n[m] == nm else by3.get(nm)
            return None if m3 is None or mp3.get(m3, m3) not in s3real else mp3.get(m3, m3)
        own = {}; how = collections.Counter()
        if sm:
            x14s = os.path.join(a.work, tag, 'X014.BIN'); x14b = open(x14s, 'rb').read()
            b14 = int(open(x14s + '.setup').read().split()[1], 16)
            if sm.get('chain'): chain = model_chain(x14b, b14, *sm['chain'])
            elif sm.get('pairs'):                   # S2: {s16 monster, s16 model}, -1 end; first match wins
                o_ = sm['pairs'] - b14; chain = []
                while struct.unpack_from('>h', x14b, o_)[0] != -1: chain.append(struct.unpack_from('>hh', x14b, o_)); o_ += 4
            else:                                   # PD: byte pairs as S3's, 0xFF end
                o_ = sm['bytepairs'] - b14; chain = []
                while x14b[o_] != 0xFF: chain.append((x14b[o_], x14b[o_ + 1])); o_ += 2
            srcx8 = {e['name']: e['dirindex'] for e in s2f if e['name'].startswith('X8PC')}
        mp, mm = [], []
        # the monsters that are S3 party characters (SRC['party_models'], 23 Nov 2026): (character, tier, slot) -> [the
        # source's model file id, its monsters]; their models are made after the loop (party_model)
        party = SRC.get('party_models') if sm and not SA else None
        party_src = {}
        for m in range(1, min(SRC['monsters'], 0xFF)):
            k = None
            if sm and src_n[m] not in la:
                md = m
                for c_, v_ in chain:
                    if md == c_:
                        md = v_
                        if not sm.get('chain'): break
                i = srcx8.get(f'X8PC{700 + md:03d}.BIN')
                if party and m in party:
                    party_src.setdefault(party[m], [i, []])[1].append(m)
                    continue
                d_ = read(i) if i is not None else None
                body_ = model_body(d_)
                if body_ is not None:
                    key_ = body_ if sm.get('chain') else d_
                    if key_ in s3x8: k = s3x8[key_]; how['the same model in S3'] += 1
                    elif md < len(s3_n) and md < len(src_n) and s3_n[md] == src_n[md] and mp3.get(md, md) in s3real:
                        k = mp3.get(md, md); how["S3's version"] += 1
                    else:
                        k = by_name(m)
                        if k is None:
                            own.setdefault(md, (len(own), i, src_n[m])); k = S3_MODELS_N + own[md][0]
                            how[f'{tag} model'] += 1
                        else: how['by name'] += 1
            if k is None:
                k = by_name(m)
                if k is None:
                    if src_n[m] and src_n[m] not in ('?', '???'): mm.append(src_n[m])
                    continue
            if k != m: mp.append((m, k))
        if len(own) + len(party_src) > 0xFF - S3_MODELS_N:
            raise SystemExit(f'{len(own) + len(party_src)} {tag} combat models: room for {0xFF - S3_MODELS_N}')
        g_own = []; ondemand = []
        for md, (n_, i, nm) in sorted(own.items(), key=lambda x: x[1][0]):
            name = SRC['prefix'] + f'M{md:04X}.BIN'; g_own.append(name)
            if sm.get('chain'): files[name], k_ = s1_model(read(i))       # S1's layout -> S3's
            else: files[name], k_ = read(i), 0                           # S2's files have S3's layout
            if k_: ondemand.append(f'{nm} {k_}')
        # S3's party models after the carried files: model S3_MODELS_N + len(own) + n, file <prefix>M1<party id>.BIN (the
        # party model id c x 16 + t x 4 + v, X014 x014_model_of_unit), made from the player's S3 disc
        party_rep = []
        if party_src:
            s3by = {e['dirindex']: e for e in s3iso_.walk()}
            s3read = lambda f_: s3iso_.read(s3by[f_]['lba'], s3by[f_]['size'])
            for n_, ((c, t, v), (i, ms)) in enumerate(sorted(party_src.items())):
                src_ = read(i) if i is not None else None
                if model_body(src_) is None: src_ = None      # a dummy file: no clips to keep
                body_, f3, ent, ren, lost = party_model(x14m, s3read, c, t, v, src_)
                name = SRC['prefix'] + f'M{0x1000 | (c * 16 + t * 4 + v):04X}.BIN'; g_own.append(name)
                files[name] = body_
                k = S3_MODELS_N + len(own) + n_
                for m in ms: mp.append((m, k))
                how['S3 party model'] += len(ms)
                party_rep.append(f'{src_n[ms[0]]} ({", ".join(f"{m:#x}" for m in ms)}; {tag} '
                                 f'{by[i]["name"] if i in by else "no file"}) as character {c:#x} tier {t} slot {v}: '
                                 f'{s3by[f3]["name"]} entry {ent} ({len(body_)} bytes) as model {k:#x} {name}'
                                 + (', ids ' + ' '.join(f'{a_:#x}->{b_:#x}' for a_, b_ in ren) if ren else '')
                                 + (f', {tag} clips without an S3 equal: {" ".join(hex(x) for x in lost)}' if lost else ''))
        g_models = b''.join(bytes(x) for x in mp) + bytes([0xFF, 0])
        rep.append(f'combat models: {len(mp)} pairs' + (f' ({", ".join(f"{v} {k}" for k, v in how.items())})' if how else '')
                   + (f'; {tag} model files carried: ' + ', '.join(f'X8PC{700 + md:03d} ({nm}) as model {S3_MODELS_N + n_:#x}' for md, (n_, i, nm) in sorted(own.items(), key=lambda x: x[1][0])) if own else '')
                   + (f' (on-demand animations, which S1 files lack, play the first animation: {", ".join(ondemand)})' if ondemand else '')
                   + (f'; S3 party models: {"; ".join(party_rep)}' if party_rep else '')
                   + (f'; own number (no model found): {", ".join(sorted(set(mm)))}' if mm else ''))
    if gfx:                                         # graphics tables (docs/MONSTER_GRAPHICS_S2.md 4.1)
        x007 = os.path.join(a.work, tag, 'X007.BIN')
        base7 = int(open(x007 + '.setup').read().split()[1], 16); m7 = open(x007, 'rb').read()
        o = gfx['alias'] - base7; e = o
        while m7[e] != 0xFF: e += 2
        g_alias = m7[o:e + 2]
        g_hud = m7[gfx['hud'] - base7:gfx['hud'] - base7 + 0x300] if isinstance(gfx.get('hud'), int) else b''
        if gfx.get('hud') == 'by name':
            # HUD figures: S3's of the monster of the same name, else of the S3 monster whose model the
            # source monster shows
            owner = {}
            for m3, nm in enumerate(s3_n):
                if nm and nm not in ('?', '???'): owner.setdefault(mp3.get(m3, m3), m3)
            kof = dict(mp)
            g_hud, nh, miss = hud_by_name(a.work, alias_pairs(m7, base7, gfx['alias']),
                                          [la.get(n_, n_) for n_ in src_n], s3_n, SRC['monsters'],
                                          {m: owner[kof.get(m, m)] for m in range(1, min(SRC['monsters'], 0xFF))
                                           if kof.get(m, m) in owner and (sm or m in kof)})
            rep.append(f'HUD figures: {nh} alias indices point at the S3 figure of the same monster (or of its model); none for '
                       + ', '.join(miss))
            # figures S3 has nothing for: the source's map sprite set (its battle sheets, id 0xC8 + alias
            # index) made a HUD set (chpset.hud_set), unless S3's figure at that index already holds all its
            # frames (S1's Refugees 0x49 / 0x4D are S3's villagers); in the bank's own figure file, marked in
            # the HUD table by sector bit 15 (cart/banks.c bank_hud_face, bank data +0x26: its file id)
            sa = alias_pairs(m7, base7, gfx['alias']); want = {}
            for m in range(1, SRC['monsters']):
                if src_n[m] in miss and sa.get(m, m) < 192: want.setdefault(0xC8 + sa.get(m, m), src_n[m])
            # (25 Nov 2026, playtest P11) the monsters' own sets first (.CHP: S1's CBEnn.CHP, one entry each, the set its battle
            # loads), then the battle and event sheets (.CHR): S1's Garosh is in CBE15.CHP as the unpromoted figure battle 2
            # shows, and in XB101EV.CHR (an event sheet of battle 1, 48 x 40) as his first promotion, which the HUD took
            sheet_of = {}
            for ext in ('.CHP', '.CHR'):
                for e in s2f:
                    if e['name'].endswith(ext) and len(sheet_of) < len(want):
                        sh = read(e['dirindex'])
                        for x in chpset.entries(sh):
                            if x['id'] in want and x['id'] not in sheet_of and (ext == '.CHR' or x['w'] == x['h'] == 40):
                                sheet_of[x['id']] = (e['name'], sh)
            e3 = next(x for x in s3iso_.walk() if x['name'] == 'ENEMY.CHP'); enemy3 = s3iso_.read(e3['lba'], e3['size'])
            g_hud = bytearray(g_hud); hfile = b''; hrep = []
            for sid, (shn, sh) in sorted(sheet_of.items()):
                hs = chpset.hud_set(sh, sid); i1 = sid - 0xC8
                if hs is None: continue
                sec, sz = struct.unpack_from('>HH', g_hud, 4 * i1)
                if chpset.frame_set(hs) <= chpset.frame_set(enemy3[sec * 0x800:sec * 0x800 + sz * 16]): continue
                struct.pack_into('>HH', g_hud, 4 * i1, 0x8000 | len(hfile) // 0x800, len(hs) // 16)
                hfile += hs + bytes(-len(hs) % 0x800); hrep.append(f'{want[sid]} ({shn})')
            g_hud = bytes(g_hud)
            if hfile:
                g_hudfile = SRC['prefix'] + 'H0000.CHP'; files[g_hudfile] = hfile
                rep.append(f'HUD figures from {tag} map sprites ({g_hudfile}): ' + ', '.join(hrep)
                           + '; none at all: ' + ', '.join(sorted({n_ for i_, n_ in want.items() if i_ not in sheet_of})))
        g_sets = m7[gfx['sets'] - base7:gfx['sets'] - base7 + 0x300] if gfx.get('sets') else b''
        for i in gfx.get('files', ()):                      # S2's ENEMY*.CHP ride along (also as sprite sheets)
            if i not in s2ids and i in s2meta and shared(i) is None:
                nm = s2meta[i]['name']; name = SRC['prefix'] + f'F{i:04X}.' + nm.rsplit('.', 1)[-1]
                files[name] = read(i); s2ids[i] = name
    fz = SRC.get('faces')
    if fz:                                          # portraits (PORT_S2.md §13): the source's face files ride along
        x22s = open(os.path.join(a.work, tag, 'X022.BIN'), 'rb').read()
        s2t = [struct.unpack_from('>III', x22s, fz['table'] - 0x06070000 + 12 * k) for k in range(fz['n'])]
        for i, z_, sz_ in s2t[120:] + [s2t[f] for f in fz.get('actors', {}).values()]:
            if i in s2meta and i not in s2ids and shared(i) is None:
                name = SRC['prefix'] + f'F{i:04X}.' + s2meta[i]['name'].rsplit('.', 1)[-1]
                files[name] = read(i); s2ids[i] = name
    sc = SRC.get('scenery'); scen = None
    if sc and sc.get('s1_table'):                   # S1: map -> scenery number -> X4EN background
        x14 = open(os.path.join(a.work, tag, 'X014.BIN'), 'rb').read(); b14 = 0x06088000
        s3x14 = open(s3mod('X014.BIN'), 'rb').read()
        s3generic = list(struct.unpack_from('>8I', s3x14, 0x06099E9C - b14))
        mpd_of = {row['mpd']: ids['mpd'] for r_, row, ids in scene_rows}
        byname = {f_['name']: i for i, f_ in s2meta.items()}
        o, pairs_ = sc['s1_table'] - b14, []
        while struct.unpack_from('>i', x14, o)[0] != -1: pairs_.append(struct.unpack_from('>II', x14, o)); o += 8
        # entry 0: S1's generic battles (maps its table does not list: 0x200 | terrain) and empty X4EN files
        # get S3's open-sky background (BTLENKEI.DAT entry 7, as S3's own generic battle maps)
        s3iso = Iso(S3_DISC); s3e = {x_['name']: x_ for x_ in s3iso.walk()}
        sky = s3iso.read(s3e['BTLENKEI.DAT']['lba'] + 7 * 32, 0x10000)
        ents, bgi, keep, missing = [sky], {}, [], []
        # S1's stages (X2ST, converted by s1_stage): scenery n < 0x100 -> table 0x06097BB0[n], 0x1nn ->
        # 0x06097C64[nn]; maps the table does not list (0x200 | terrain) -> 0x06097C28[terrain]: the first 8
        # (X2ST900-907) as the record's per-terrain list (S3's has 8)
        st_n, st_1, st_t = (list(struct.unpack_from(f'>{k}I', x14, at - b14)) for at, k in ((0x06097BB0, 30), (0x06097C64, 12), (0x06097C28, 15)))
        stage_bad, stage_done = [], set()
        def s1_stage_name(i):
            name = SRC['prefix'] + f'F{i:04X}.BIN'
            if name not in files:
                cv = s1_stage(read(i)) if i in s2meta else None
                if cv is None: stage_bad.append(s2meta.get(i, {}).get('name', hex(i))); return None
                files[name] = cv
            stage_done.add(name); return name
        gen = [s1_stage_name(i) for i in st_t[:8]]
        if None in gen: gen = s3generic
        keep.append((0, gen, struct.pack('>HHHH', 0, 2, 0, 0xFFFF), True))   # first record: X014's fallback
        for mp, n in pairs_:
            if mp not in mpd_of: continue
            name = f'X4EN{n if n < 0x100 else 100 + (n & 0xFF):03d}.BIN'
            if name not in bgi:
                d_ = read(byname[name]) if name in byname else b''
                if len(d_) >= 0x20200: bgi[name] = len(ents); ents.append(s1_background(d_))
                else: bgi[name] = 0; missing.append(name)
            sid = st_n[n] if n < 0x100 and n < len(st_n) else st_1[n & 0xFF] if n < 0x200 and (n & 0xFF) < len(st_1) else None
            stn = s1_stage_name(sid) if sid not in (None, 0xFFFFFFFF) else None
            tail = struct.pack('>HHHH', bgi[name], 2, 0, 0xFFFF)
            keep.append((mpd_of[mp], [stn], tail, False) if stn else (mpd_of[mp], gen, tail, True))
        bgname = SRC['prefix'] + 'K0000.DAT'; files[bgname] = b''.join(ents)
        scen = (keep, bgname, len(pairs_), False)
        rep.append(f'S1 stages: {len(stage_done)} converted (floor pages halved)'
                   + (f', not converted: {", ".join(stage_bad)}' if stage_bad else ''))
        rep.append(f'S1 backgrounds: {len(ents) - 1} converted' + (f', empty {", ".join(sorted(set(missing)))} (S3 sky)' if missing else '')
                   + f'; battle maps without S1 scenery: {sorted(set(by[m_]["name"] for m_ in mpd_of if m_ not in dict(pairs_) and by[m_]["name"].startswith(("BTL", "SARA")) )) or "none"}')
    elif sc:                                        # combat scenery (ENGINE_NOTES.md: X014 table by map file)
        x14 = open(os.path.join(a.work, tag, 'X014.BIN'), 'rb').read(); b14 = 0x06088000
        recs, o = [], sc['table'] - b14
        while struct.unpack_from('>I', x14, o)[0] != 0xFFFFFFFF: recs.append(x14[o:o + 16]); o += 16
        mpd_of = {row['mpd']: ids['mpd'] for r_, row, ids in scene_rows}
        s3st = None if SA else Iso(S3_DISC)               # (S2's stage_convert only; the standalone opens no S3 disc)
        s3st_e = {x_['name']: x_ for x_ in s3st.walk()} if s3st else {}
        def chunks_(d_):
            return [d_[o_:o_ + z_] for o_, z_ in (struct.unpack_from('>II', d_, 16 * k_) for k_ in range(3))]
        def scen_file(i):                           # the S3 file of the same content, or the source's added
            if shared(i) is not None: return shared(i)
            if not s2ids.get(i):
                nm_ = s2meta[i]['name']; name = SRC['prefix'] + f'F{i:04X}.' + nm_.rsplit('.', 1)[-1]
                data = read(i)
                if sc.get('stage_convert') and nm_.startswith('X2ST'):
                    data = s2_stage(data); e3 = s3st_e.get(nm_)
                    if e3 and len(data) > 0x800 and chunks_(data) == chunks_(s3st.read(e3['lba'], e3['size'])):
                        return s3name[nm_]          # converted, it is S3's stage of the same number
                files[name] = data; s2ids[i] = name
            return s2ids[i]
        # own_stages: the source's X2ST stages (S2's converted, s2_stage); else S3's per-terrain stages
        # (X2ST900-907, S3's default list) with the source's own backgrounds
        s3x14 = open(s3mod('X014.BIN'), 'rb').read()
        s3generic = list(struct.unpack_from('>8I', s3x14, 0x06099E9C - b14))
        keep = []
        bk = sc.get('battle_keys')
        if bk:                                      # keyed by battle id: (battle, record) per pair, then the map's
            at, n, mkey = bk                        # own record for any other battle (key 0xFFFF)
            bpairs = [struct.unpack_from('>hh', x14, at - b14 + 4 * k) for k in range(n)]
            bpairs = [(SRC.get('battle_ids', {}).get(bt, bt), kk) for bt, kk in bpairs]   # moved battle ids
            byk = {struct.unpack_from('>I', r_)[0]: r_ for r_ in recs}
            recs = [struct.pack('>I', bt) + byk[kk][4:] for bt, kk in bpairs if kk in byk]
            if mkey in byk: recs.append(struct.pack('>I', 0xFFFF) + byk[mkey][4:])
            mpd_of = {struct.unpack_from('>I', r_)[0]: struct.unpack_from('>I', r_)[0] for r_ in recs}
        for rec in recs:
            key, stage = struct.unpack_from('>II', rec)
            if key not in mpd_of: continue          # a map no ported scene uses
            if sc.get('own_stages'):
                terr = stage > 0x05FFFFFF
                stages = list(struct.unpack_from('>8I', x14, stage - b14)) if terr else [stage]
                keep.append((mpd_of[key], [scen_file(x) for x in stages], rec[8:16], terr))
            else:
                keep.append((mpd_of[key], s3generic, rec[8:16], True))
        bgi = next(i for i, f_ in s2meta.items() if f_['name'] == sc['bg'])
        bgname = SRC['prefix'] + 'K0000.DAT'; files[bgname] = read(bgi)[sc.get('bg_skip', 0):]
        scen = (keep, bgname, len(recs), bool(bk))
    bdname = SRC['prefix'] + 'B0000.BIN'
    files[bdname] = b''                             # filled in once file ids are known
    vid, vname = SRC.get('video'), None
    if vid and vid['scene'] in done:                # the ending's movies -> one generated placeholder clip
        vname = SRC['prefix'] + 'V0000.CPK'; files[vname] = film.film(*vid['size'], 2997, 1, 0)
    order = sorted(files)
    fid = {n: s3n + k for k, n in enumerate(order)}
    if vname:                                       # its clip table: (u32 file id, u32 parameter) pairs, -1 ends
        xn = next(i_['x1'] for r_, row_, i_ in scene_rows if by[row_['x1']]['name'] == vid['scene'])
        d_, lo, hi, tab_ = bytearray(files[xn]), vid['ids'][0], vid['ids'][1], None
        for o_ in range(0, len(d_) - 8, 4):
            k_ = o_
            while k_ + 8 <= len(d_) and lo <= struct.unpack_from('>I', d_, k_)[0] <= hi: k_ += 8
            if k_ - o_ >= 64 and struct.unpack_from('>i', d_, k_)[0] == -1: tab_ = (o_, (k_ - o_) // 8); break
        if not tab_: raise SystemExit(f'{vid["scene"]}: no movie table ({lo:#x}-{hi:#x})')
        for k_ in range(tab_[1]): struct.pack_into('>I', d_, tab_[0] + 8 * k_, fid[vname])
        files[xn] = bytes(d_)
        rep.append(f'{vid["scene"]}: {tab_[1]} movies at {X1BASE + tab_[0]:08X} -> placeholder {vname} (file {fid[vname]})')
    # bank data: 'SF3B', version 3, monster count, then offsets of stats, music, alias, HUD, sets and the
    # merged ids of ENEMY.CHP, ENEMYS.CHP, ENEMYS2.CHP (cart/banks.c); version 4 adds the offsets of the
    # bank's face table, NPC face table and leader-face pairs (cart/faces.c); version 5 adds actor-face
    # pairs (actors whose portrait is the source's own); version 6 (every bank) adds the combat scenery
    # (X014's stage and background per battle map; cart/banks.c scenery); version 7 the combat-model
    # pairs; version 8 the bank's own model files ({u16 first model, u16 count, u16 file ids})
    head = 0x50; body = stats; offs = [head]    # version 11: header through +0x4C (place names)
    n_music = len(pairs) // 2 - 1 if pairs else 0
    music_off = head + len(body) if pairs else 0; body += pairs
    al = hud = st = 0; fids = (0, 0, 0)
    if gfx:
        al = head + len(body); body += g_alias + bytes(-len(g_alias) % 4)
        if g_hud: hud = head + len(body); body += g_hud
        if g_sets: st = head + len(body); body += g_sets
        fids = tuple(fid.get(s2ids.get(i), 0) if s2ids.get(i) else (shared(i) or 0) for i in gfx.get('files', ())) + (0, 0, 0)
        fids = fids[:3]
    face_off = npc_off = lead_off = act_off = 0; face_rep = ''
    models_off = 0
    if g_models is not None:                        # version 7: combat-model pairs
        models_off = head + len(body); body += g_models + bytes(-len(g_models) % 4)
    mfiles_off = 0
    if g_own:
        mfiles_off = head + len(body)
        body += struct.pack('>HH', S3_MODELS_N, len(g_own)) + b''.join(struct.pack('>H', fid[n_]) for n_ in g_own) + bytes(2 * (len(g_own) & 1))
    if fz:
        x22m = open(s3mod('X022.BIN'), 'rb').read()
        s3t = [struct.unpack_from('>III', x22m, S3_FACES - 0x06070000 + 12 * k) for k in range(300)]
        tab = [None] * 300
        tab[:120] = s3t[:120]                       # characters, tiers 0 and 1 (unified ids)
        for k in range(120, fz['n']):               # the source's NPC faces, at the source's numbers
            i, z_, sz_ = s2t[k]
            if i in s2meta: tab[k] = ((fid[s2ids[i]] if s2ids.get(i) else shared(i)), z_, sz_)
        c = 0
        for base, n in TIER2:                       # S3's tier-2 character faces where the source has none
            for k in range(base, base + n):
                if tab[k] is not None: raise SystemExit(f'face {k} is in use: tier-2 codes overlap')
                tab[k] = s3t[120 + c]; c += 1
        lpairs = []
        for g in LEADER_FACES:                      # the leader's faces, S3 numbers -> the bank's
            k = next((k for k in range(120, 300) if tab[k] and tab[k][0] == s3t[g][0] and tab[k][1:] == s3t[g][1:]), None)
            if k is None:
                k = next(k for k in range(168, 300) if tab[k] is None); tab[k] = s3t[g]
            lpairs.append((g, k))
        apairs = []
        for actor, f in sorted(fz.get('actors', {}).items()):   # actors whose portrait is the source's own
            i, z_, sz_ = s2t[f]
            k = next(k for k in range(168, 300) if tab[k] is None)
            tab[k] = ((fid[s2ids[i]] if s2ids.get(i) else shared(i)), z_, sz_); apairs.append((actor, k))
        # the source's NPC table {s16 sprite key, u8 face, u8 face} (S1/S2), read once
        src_npc = x002[fz['npc'] - SRC.get('x002', 0x0602A000):]
        npc_src, o = [], 0
        while struct.unpack_from('>h', src_npc, o)[0] != -1:
            npc_src.append(struct.unpack_from('>hBB', src_npc, o)); o += 4
        # NPC faces below 120 name a character face, which in the bank is S3's (tab[:120]): an NPC whose
        # source portrait differs gets the source's file in a free slot (S1's Zero showed Waltz, build 67).
        # Allocated here, while tab is still the list (build 68: no closure over it)
        npc_slot = {}
        for f in dict.fromkeys(f_ for k_, f0_, f1_ in npc_src for f_ in (f0_, f1_)):
            if f >= 120 or f >= fz['n']: continue
            ni, nz, nsz = s2t[f]
            own = ((fid[s2ids[ni]] if s2ids.get(ni) else shared(ni)), nz, nsz) if ni in s2meta else None
            if own is None or own[0] is None or own == tab[f]: continue
            k = next((k for k in range(168, 300) if tab[k] == own), None)
            if k is None:
                k = next((k for k in range(168, 300) if tab[k] is None), None)
                if k is None: raise SystemExit(f'{tag}: face table full, no slot for NPC face {f}')
                tab[k] = own
            npc_slot[f] = k
        tab = b''.join(struct.pack('>III', *(e or (0xFFFFFFFF,) * 3)) for e in tab)
        # ... in S3's layout: S3's X002 slot 67 steps 6 bytes and reads u16 faces at +2/+4 (0x0602B9CA,
        # 0x0602BA0E). Build 54: the 4-byte table was copied as it was, so every NPC portrait in banks 1
        # and 2 read a wrong face (nothing showed)
        npc = b''.join(struct.pack('>hHH', k_, npc_slot.get(f0_, f0_), npc_slot.get(f1_, f1_)) for k_, f0_, f1_ in npc_src)
        npc += struct.pack('>hHH', -1, 0, 0)
        npc += bytes(-len(npc) % 4)                     # keep the blocks after it 4-aligned (X014 reads the scenery
                                                        # table with mov.l: an odd entry count faulted S1 battles)
        face_off = head + len(body); body += tab
        npc_off = head + len(body); body += npc
        lead_off = head + len(body); body += b''.join(struct.pack('>HH', g, k) for g, k in lpairs) + bytes([0xFF, 0xFF, 0, 0])
        act_off = head + len(body); body += b''.join(struct.pack('>HH', g, k) for g, k in apairs) + bytes([0xFF, 0xFF, 0, 0])
        face_rep = f', faces: own table (source-only files {sum(1 for i, z_, sz_ in s2t[120:] if s2ids.get(i))}), NPC faces {len(npc_src)}, leader ' + ' '.join(f'{g:X}->{k}' for g, k in lpairs) + (', actor faces ' + ' '.join(f'{g:X}->{k}' for g, k in apairs) if apairs else '') \
                   + (', NPC faces moved ' + ' '.join(f'{f}->{k}' for f, k in sorted(npc_slot.items())) if npc_slot else '')
    scen_off = 0
    if scen:                                        # version 6: {u16 count, u16 background file, records, -1,
        keep, bgname, nsrc, by_battle = scen        # per-terrain stage lists}; pointers cache-through cart.
        scen_off = head + len(body); n = len(keep)  # Keyed by battle id (count | 0x8000): each record has its
        size = 32 if by_battle else 16              # own -1 record after it, and X014 is pointed at that one
        lists_at = 0x22700000 + 0x10000 * SRC['bank'] + scen_off + 4 + size * n + 16
        fidv = lambda v: fid[v] if isinstance(v, str) else v
        recb, lists = b'', b''
        for key_name, stages, tail, terr in keep:
            st_ = lists_at + len(lists) if terr else fidv(stages[0])
            if terr: lists += b''.join(struct.pack('>I', fidv(x)) for x in stages)
            recb += struct.pack('>II', key_name if by_battle or isinstance(key_name, int) else fid[key_name], st_) + tail
            if by_battle: recb += bytes([0xFF] * 4) + bytes(12)
        body += struct.pack('>HH', n | (0x8000 if by_battle else 0), fid[bgname]) + recb + bytes([0xFF] * 4) + bytes(12) + lists
        rep.append(f'combat scenery: {n} of {nsrc} {tag} maps (stage and background per map), backgrounds {bgname}')
    shops_off = 0
    if ishops:                                      # version 9: the bank's shop lists (X023's table, cart/banks.c)
        shops_off = head + len(body)
        body += items.shop_block(ishops, 0x22700000 + 0x10000 * SRC['bank'] + shops_off)
        rep.append(f'shops: {sum(1 for l_ in ishops if l_ is not None)} {tag} shop lists')
    ng_off = 0
    ng = SRC.get('new_game')
    if ng:                                          # version 10: new game ({u16 scene, u16 entry, u8 joins,
        x33 = open(os.path.join(a.work, tag, 'X033.BIN'), 'rb').read()   # 3 x 0, ids padded to 4, rows)
        rows_, skipped, o_ = b'', [], ng['init']
        cm_ = SRC.get('charmap', {})
        while x33[o_] != 0xFF:
            r_ = bytearray(x33[o_:o_ + 0x20]); o_ += 0x20
            c_ = r_[0]
            if c_ in cm_.values() and c_ not in cm_: skipped.append(f'{c_} (an id the merged roster gives another character)'); continue
            if r_[1] >= 0x6B: skipped.append(f'{c_} (class {r_[1]:#x})'); continue
            r_[0] = cm_.get(c_, c_)
            for k_ in range(6):                     # weapon, accessory, four items: the bank's item ids
                w_ = struct.unpack_from('>H', r_, 4 + 2 * k_)[0]
                if w_ and iremap: struct.pack_into('>H', r_, 4 + 2 * k_, items._fix(w_, iremap))
            rows_ += bytes(r_)
        joins_ = bytes(ng['joins']); joins_ += bytes(-len(joins_) % 4)
        ng_off = head + len(body)
        body += struct.pack('>HHBBBB', ng['start'][0], ng['start'][1], len(ng['joins']), 0, 0, 0) + joins_ + rows_ + bytes([0xFF] * 4)
        rep.append(f'new game: start scene {ng["start"][0]} entry {ng["start"][1]}, joins {list(ng["joins"])}, '
                   f'{len(rows_) // 0x20} initial-info rows' + (f'; left out: {", ".join(skipped)}' if skipped else ''))
    if tblob:
        if head + len(body) > TRANSPLANT_AT: raise SystemExit(f'bank data reaches {head + len(body):#x}: transplants at {TRANSPLANT_AT:#x}')
        body += bytes(TRANSPLANT_AT - head - len(body)) + tblob
    # version 11: place names (message places + scene; every text bank of the disc holds them) for the file
    # menu's save slots, which run with S3's messages loaded (cart/save.c, src/sf3x.c bank_place):
    # {u16 count, u16 offset per scene from the block (0 = none)}, then 0-ended code strings
    body += bytes(-(head + len(body)) % 4)
    places_off = head + len(body)
    pb = max(banks.values(), key=lambda x: len(x.strings)).strings
    names_ = [list(pb[SRC['places'] + r]) if SRC['places'] + r < len(pb) else [] for r in range(SRC['rows'])]
    names_ = [n_[:n_.index(0)] if 0 in n_ else n_ for n_ in names_]
    pt, ps = struct.pack('>H', len(names_)), b''
    for n_ in names_:
        at = 2 + 2 * len(names_) + len(ps)
        pt += struct.pack('>H', at if n_ else 0)
        if n_: ps += b''.join(struct.pack('>H', x) for x in n_ + [0])
    body += pt + ps + bytes(-len(pt + ps) % 4)
    rep.append(f'place names: {sum(1 for n_ in names_ if n_)} of {len(names_)} scenes (message {SRC["places"]:#x} + scene)')
    if head + len(body) > 0x10000: raise SystemExit(f'bank data {bdname} larger than 64 KB ({head + len(body)})')
    hdr = struct.pack('>IIIIIII', 11, SRC['monsters'], head, music_off, al, hud, st) + struct.pack('>HHHH', fids[0], fids[1], fids[2], fid[g_hudfile] if g_hudfile else 0)
    hdr += struct.pack('>IIIIIIIIII', face_off, npc_off, lead_off, act_off, scen_off, models_off, mfiles_off, shops_off, ng_off,
                       places_off)
    bad = [n_ for n_, v_ in (('faces', face_off), ('npc faces', npc_off), ('leader faces', lead_off), ('actor faces', act_off),
                              ('scenery', scen_off), ('models', models_off), ('model files', mfiles_off), ('shops', shops_off),
                              ('new game', ng_off)) if v_ % 4]
    if bad: raise SystemExit(f'bank data {bdname}: blocks not 4-aligned (the engine reads them with mov.l): {", ".join(bad)}')
    files[bdname] = b'SF3B' + hdr + body
    rep.append('bank data %s: %d monster stat records (%s X019), %d battle-music pairs, graphics %s, ENEMY files %s%s'
               % (bdname, SRC['monsters'], tag, n_music, 'yes' if gfx else 'no', fids, face_rep))
    added = {}
    for r, row, ids in scene_rows:
        for c, n in ids.items(): added[row[c]] = fid[n]
    for i, n in s2ids.items():
        if n is not None: added[i] = fid[n]
    fmap = []
    for i in range(max(s2meta) + 1):
        v = added.get(i)
        if v is None: v = shared(i)
        fmap.append(0xFFFF if v is None else v)
    rep.append(f'file map: {sum(v != 0xFFFF for v in fmap)} of {len(fmap)} {tag} ids on the merged disc')
    for n in order: open(os.path.join(mod, n), 'wb').write(files[n])
    ported = {}
    for r, row, ids in scene_rows:
        e = {'note': f'{tag} scene {r} ({by[row["x1"]]["name"]})'}
        for c in COLS:
            e[c] = fid[ids[c]] if c in ids else '0x%X' % row[c]
        if row['chp'] in SRC.get('battle_ids', {}):   # the battle id, moved (SOURCES)
            e['chp'] = '0x%X' % SRC['battle_ids'][row['chp']]
            rep.append(f'{tag} scene {r}: battle id {row["chp"]:#x} -> {e["chp"]}')
        ported[r] = e
    if not ported: raise SystemExit('nothing ported')
    fb = a.fallback_row if a.fallback_row in ported else (SRC['fallback'] if SRC['fallback'] in ported else min(ported))
    # at least 64 rows: scene numbers past the source's table (the PD's backup extra jumps to 43) then load
    # the fallback scene instead of reading whatever follows the table
    table = [ported.get(r, dict(ported[fb], note=f'{tag} scene {r}: not ported (files of {fb})')) for r in range(max(SRC['rows'], 64))]
    rep.append('bank %d: %d of %d %s scenes ported, the others use the files of scene %d' % (SRC['bank'], len(ported), SRC['rows'], tag, fb))
    fr = [dict(f_, mpd=[fid[x] if x else 0 for x in f_['mpd']], chr=[fid[x] if x else 0 for x in f_['chr']]) for f_ in fronts]
    json.dump({'banks': {str(SRC['bank']): dict({'rows': table, 'data': fid[bdname]}, **({'fronts': fr} if fr else {}))},
               'file_maps': {tag: fmap}, 'items': inew},
              open(os.path.join(out, 'scenes.json'), 'w', encoding='utf-8'), indent=1)
    rep += [f'file {fid[n]} {n} {len(files[n])}' for n in order]
    open(os.path.join(out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(rep) + '\n')
    print(f'{len(rows)} scenes, {len(files)} files (ids {s3n}-{s3n + len(files) - 1}) -> {out}')


if __name__ == '__main__':
    main()
