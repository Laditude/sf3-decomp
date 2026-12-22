"""The scenario layer's builds (docs/SCENARIO_BANKS.md, 11-12 Nov 2026): the byte-identity checks of the option-off
builds, the layer itself, the bank files and the "Complete S1" test image. Alongside tools/decomp/link_game.py, whose
private copy and outputs it leaves alone.

    python -I tools/decomp/banks_build.py ref WHAT      the reference build from HEAD (a frozen copy)
    python -I tools/decomp/banks_build.py copy          the new copy refreshed from the repository's decomp/
    python -I tools/decomp/banks_build.py new WHAT [--opt] [--files A,B]   the same build from the new copy (--files,
                                                        26 Nov 2026: only those scene files, into <WHAT>_files)
    python -I tools/decomp/banks_build.py compare WHAT  ref against new (option off), byte for byte
      WHAT: modules (the packed build of the 35 modules, build_modules.py --pack --pack-keep) or S3, S1, S2, PD (the
      packed scene build, scenes.py build, SCENES_PACK=1)
    python -I tools/decomp/banks_build.py layer         the layer linked at BANK_LAYER_ADDR: Work/banks/layer/
                                                        _BANKL.BIN and banks_map.h (also into the new copy)
    python -I tools/decomp/banks_build.py banks         the bank files and the per-bank module builds for Complete S1
    python -I tools/decomp/banks_build.py cart1st       1ST with the option and BANK_DIR_ON_CART (GFS's directory
                                                        table on the RAM cartridge): Work/banks/new_opt/modules_cart
    python -I tools/decomp/banks_build.py high1st       1ST with the option and BANK_DIR_HIGH (the table from
                                                        0x0020B800, 1,536 entries): Work/banks/new_opt/modules_high
    python -I tools/decomp/banks_build.py image         the Complete S1 image: Work/banks/images/s1/SF3 Complete S1.cue
      --base original (the default since 12 Nov 2026): on the original S3 disc, S3JP; --base translated: on the fan
      translation's S3 image. The directory table's place follows the disc's text banks (text_room): work RAM-L when
      every bank ends before 0x0020B400 (the translation's); else (17 Nov 2026) the port's long banks laid out tight
      (text_tight, x5lib.compact) and the table from 0x0020B800 when every bank then ends by it and the disc's files fit
      (Definitive S2 from the translation: high1st's 1ST); else the RAM cartridge (the originals': the image then needs
      the cartridge, and takes cart1st's 1ST)
      --scenario S2 (layer, banks, image): Complete S2 (12 Nov 2026: S2's opening fields; its own battle builds not yet):
      Work/banks/layer/S2, Work/banks/bankfiles_S2, Work/banks/images/s2/SF3 Complete S2.cue
      --scenario PD (16 Nov 2026): the Definitive Standalone: Premium Disc, on the PD disc alone (docs/PD_STANDALONE.md):
      `copy`, `layer`, `new modules --opt` (1ST over Work/pdstand/base), `relink`, `new PD --opt`, `banks`, `image`, each
      with --scenario PD; the switch-on builds in Work/banks/new_opt_pd, Work/banks/layer/PD, Work/banks/bankfiles_PD,
      Work/banks/images/pd/SF3 Definitive Standalone PD.cue (--base original: PDJP; translated: the fan translation's)

Copies (beside the repository, as the tools find Work two levels up from their own place):
- SF3Sync/sf3sync_banks_ref: `git archive HEAD` of decomp/, tools/, emu/ as it was when the work began (the reference
  and the frozen build tools: other sessions change scenes.py's analysis meanwhile);
- SF3Sync/sf3sync_banks_new: the same tools with the repository's decomp/ (`copy`) and the layer's banks_map.h.
Both use their own analysis cache, Work/banks/cache (scenes.py's VERSION of HEAD). Outputs: Work/banks/ref/<WHAT>,
Work/banks/new/<WHAT> (--opt: Work/banks/new_opt/<WHAT>, compiled with OPT_SCENARIO_BANKS and the layer's map).

**Complete S1's disc** (the prototype, 12 Nov 2026). GFS's directory table (moved to work RAM-L by the option, 1,621
entries) holds S3's 1,184 files and S1's: S1's port files (Work/port/S1bank/mod, port_scenes.py's output from the
player's S1 disc: X5 text, maps, sprites, faces, models; their scene files replaced by the decomp's S1 builds) take
the places of S3's scene files that only S3's own scene rows load (not the title, Gabriel's room and the attract),
then follow S3's files; the layer (file 1186), the S3 and S1 bank files and S1's builds of X033 and X022 come first
after S3's files. The S1 bank file is built from the S1 disc and the port's numbers (scenes.json, the port's bank data
_SB0000.BIN: rows, file map, per-front maps, NPC, leader and actor faces, the new game, the face table, X033's start
rows); none of SF3X's code.

**The specials block** (EXTENDED_SPECIALS, 16 Nov 2026): with the switch, `banks` writes `_SPBK.BIN`
(tools/data/specials_block.py, the names from the player's discs) and `image` puts it at file SPBK_ID (1200, the same in
S1 and S2); every stage is built with -DSPEC_BLOCK_FILE=1200 (in the run's flags and stamps), which x002_main loads.
**The monster bank** (WIDE_MONSTER_IDS, 17 Nov 2026): with the switch, `banks` writes `_MBANK.BIN` (the scenario's battles'
banks, keyed by their files' own monster ids: mbank_file) and `image` puts it at file MBANK_ID (1201, the same in S1 and
S2); every stage is built with -DMON_BANK_FILE=1201 (registry_monsters.h's default, 1186, is the layer in these images).
A build whose switches add files (the Bestiary's, the block) gives S1's files S3's own-row text places too (reuse_more),
so the directory keeps room; a build whose switches add no file keeps its layout.

**The builder's runs** (16 Nov 2026, tools/builder/recipes.py, the Definitive Standalone S1 / S2 recipes): the same steps
with every folder and disc of the run its own, set by the environment (unset, everything is as above):
- BANKS_DIR: the folder in place of Work/banks (the layer, the option-off and switch-on builds, the bank files, the
  images' reports, s1link / s2link, effect_*, sound_*, and the analysis cache unless BANKS_CACHE names one);
- BANKS_NEW: the copy (an absolute path; the builder's is in its work folder, its tools then find Work by SF3_WORK);
  BANKS_REF: where `copy` takes the tools from (the builder: the repository itself); BANKS_COPY_DIRS: the folders it
  copies (default tools,emu,patches; the builder: tools,emu);
- BANKS_TMP: the temporary folder of the steps (default Work/tmp/main);
- SF3_DISCS (tools/text/x5lib.py): the player's discs, {tag: .cue}; every disc read of the steps and the tools they run
  (S3's directory and base image, ENEMY.CHP, FACE64M.DAT, the items' names and icons, the specials block's names, the
  sound driver's SOUND.ENV) is then the player's, and a disc not given stops the step instead of reading the
  developer's; --base then only names the image given;
- SF3_SNOW_SETS (16 Dec 2026, snow6): the snow sets the builder's recipe made (tools/builder/snow_sets.py) for the all-in-one's snow
  ground (Changing Weather; snow_ground_files); unset, the image step makes them from SF3_DISCS into BANKS/snow_sets;
- `image --out PREFIX`: the image's files PREFIX.cue / PREFIX (Track N).bin in place of Work/banks/images/<name>/SF3
  Complete <S>.* (image.txt stays in IMAGES/<name>).
"""
import os, re, sys, csv, json, glob, time, struct, shutil, argparse, subprocess, filecmp, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from paths import WORK
# the art pass (26 Nov 2026: tools/decomp/art_pass.py; the all-in-one's and, from 27 Nov, the Definitive Standalones S1 /
# S2's: DECISIONS round 43, "they should all be drawing from the same pool"), loaded by its path: never put HERE on sys.path at the
# top. The relink's workers (parjobs, spawn) run this file's top again and then import relink_modules by name, which must
# be the new copy's (`relink`: NEW/tools/decomp first; its banks_map.h): HERE first gave them this folder's, whose
# decomp/include has no banks_map.h (every module "NOT RELINKED", art1-fit/art1-img 26 Nov)
import importlib.util
_spec = importlib.util.spec_from_file_location('art_pass', os.path.join(HERE, 'art_pass.py'))
art_pass = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(art_pass)
_spec = importlib.util.spec_from_file_location('dataonly', os.path.join(HERE, 'dataonly.py'))   # (27 Nov 2026) the data-only
dataonly = importlib.util.module_from_spec(_spec)                                                  # build's stand-ins (SF3_DATA_ONLY=1)
_spec.loader.exec_module(dataonly)
ART_FILES, ART_REP = {}, []                        # the art pass's files of the scenario's directory {name: path}, report

BANKS = os.environ.get('BANKS_DIR') or os.path.join(WORK, 'banks')      # (BANKS_DIR: the builder's run, above)
TMP_MAIN = os.environ.get('BANKS_TMP') or os.path.join(WORK, 'tmp', 'main')
COPY_DIRS = tuple(d for d in os.environ.get('BANKS_COPY_DIRS', 'tools,emu,patches').split(',') if d)
# (12 Nov 2026: BANKS_REF, BANKS_CACHE, BANKS_REFOUT, BANKS_NEWOUT name another frozen copy, cache and output folders:
# sf3sync_banks_ref2 = HEAD 476038f, scenes.py VERSION 6, cache Work/banks/cache6, outputs ref6 / new6)
REF = os.environ.get('BANKS_REF') or os.path.normpath(os.path.join(ROOT, '..', 'sf3sync_banks_ref'))
NEW = os.environ.get('BANKS_NEW') or os.path.normpath(os.path.join(ROOT, '..', 'sf3sync_banks_new'))
CACHE = os.environ.get('BANKS_CACHE') or os.path.join(BANKS, 'cache')
REFOUT, NEWOUT = os.environ.get('BANKS_REFOUT', 'ref'), os.environ.get('BANKS_NEWOUT', 'new')
LAYER = os.path.join(BANKS, 'layer')              # the layer's link: _BANKL.BIN, banks_map.h
PORT = os.path.join(WORK, 'port', 'S1bank')
OUT_BANKS = os.path.join(BANKS, 'bankfiles')
IMAGES = os.path.join(BANKS, 'images')

# the files after S3's own (banks.h BANK_LAYER_FILE = 1186; banks.c BANK_FILE_*); append only
FIRST_NEW = 1186
NEW_FILES = ['_BANKL.BIN', '_BANK0.BIN', '_BANK1.BIN', '_S1X033.BIN', '_S1X022.BIN', '_S1X008.BIN',
             # 12 Nov 2026: the monster bank (S1's builds of the battle modules) and S1's monster portraits
             '_S1X019.BIN', '_S1X007.BIN', '_S1X013.BIN', '_S1X014.BIN', '_S1X017.BIN', '_S1F64M.DAT', '_S1X023.BIN',
             '_S1ENEMY.CHP']
# the scenario a Complete image carries (`--scenario`, 12 Nov 2026): its port folder and bank data, bank number (banks.h
# BANK_S1 ..; the map's source too), its files' prefix, its X033's new-game version and gold words (export 0: mov.l and
# mov.w pool words), the first entry's leader, scenario, force and front mode (its X033 and X002 new game, S3's
# numbering), the kinds of S3 places its files reuse (S3's own rows' X1 scene files, then their X5 text files: places
# no row of the boot names), its bank-file folder, its own battle builds (`battle_builds`: x017 = its monster portrait
# list in its own X017, own_code = S1's engine functions its battles name (S1 only), rules = its BANK_BT_* rule flag)
SCENARIOS = {
    # reuse_more (16 Nov 2026): the kinds of S3 places its files also take when the switches add files (added_files):
    # S1 the X5 text places, as S2 always does (the directory's room, SCENARIO_BANKS.md 13.9)
    # title (20 Nov 2026, the own title: SCENARIO_BANKS.md 13.3): the disc's X002 base and the pool word of x002_main's
    # boot scene (S1 0x0602A848, S2 0x0602C308: 2, X1OPMOV), read into the relinked X002 as BANK_TITLE_SCENE (as the PD's)
    'S1': dict(port='S1bank', bd='_SB0000.BIN', bank=1, pre='_S1', ver_at=0x06078308, gold_at=0x060782B0,
               first=(0, 1, 1, 0), reuse=(1,), reuse_more=(3,), reuse_all=(3, 7), out='bankfiles', new_files=NEW_FILES,
               battles=dict(x017=0x0608E680, own_code=True, rules=1), title=(0x06028800, 0x0602A848)),
    # 12 Nov 2026 (session 6): S2's battle builds (X019, X007 with its HUD and sprite-set tables and the battle block,
    # X014, X017, X023; S2's own ENEMY.CHP, ENEMYS.CHP, ENEMYS2.CHP, FACE64M.DAT, BTLENKEI.DAT by swaps). Its rules flag
    # (BANK_BT_S2_RULES): no S3 boss barrier by class id (X013), and S2's special cases of battles 68-77 (0fdae9a, battle
    # 69 in d569ac8; docs/S2_BATTLE_RULES.md)
    # reuse 7 (17 Nov 2026): S3's own-row sprite sheets (the row's +14, X*.CHR: 101 places) too, so S2's 1,508 files fit
    # the directory table after its tight text bank (image: DIR_HIGH, 1,536 entries; SCENARIO_BANKS.md 14)
    'S2': dict(port='S2bank', bd='_2B0000.BIN', bank=2, pre='_S2', ver_at=0x06078348, gold_at=0x060782EC,
               first=(20, 2, 2, 0), reuse=(1, 3, 7), out='bankfiles_S2',
               new_files=['_BANKL.BIN', '_BANK0.BIN', '_BANK2.BIN', '_S2X033.BIN', '_S2X022.BIN',
                          '_S2X019.BIN', '_S2X007.BIN', '_S2X014.BIN', '_S2X017.BIN', '_S2F64M.DAT', '_S2X023.BIN'],
               battles=dict(x017=0x0608E8B0, own_code=False, rules=4 | 8), title=(0x0602A000, 0x0602C308)),
    # 16 Nov 2026: the Definitive Standalone: Premium Disc (docs/PD_STANDALONE.md, phase 1), an image of the PD disc alone:
    # no S3 file. `standalone`: the S3-layout originals made from the PD (pd_base.py make; BUILD_ORIGINALS of the 1ST and
    # relink builds), the switch-on builds' own folder under Work/banks (they are built over other originals than S1's and
    # S2's), the port (port_scenes.py --standalone, Work/pdstand/port); the layer boots into bank 3 (banks.c BANK_BOOT) and
    # has no S3 bank file. Its X033 export 0 (PD disc): mov.l @(0x06078378),r1 (0xF332) at 0x060781E6, mov.w
    # @(0x06078318),r1 (500) at 0x060781F2. `first` (leader 0, scenario 3, force 3, front mode 0, as X1F3BKUP's backup
    # party) is provisional and unused in phase 1: no portal leads to the bank's new game (the PD's X1BTLPRE runs X033's
    # itself). No per-bank swaps: every engine module is already made from the PD's own (X033's start rows, X022's
    # face table ...); the PD's battle builds wait for phase 4
    'PD': dict(port='PDstand', bd='_PB0000.BIN', bank=3, pre='_PD', ver_at=0x06078378, gold_at=0x06078318,
               first=(0, 3, 3, 0), out='bankfiles_PD', new_files=['_BANKL.BIN', '_BANK3.BIN'],
               standalone=dict(base=os.environ.get('PD_BASE_DIR') or os.path.join(WORK, 'pdstand', 'base'), port=os.path.join(WORK, 'pdstand', 'port'),
                               opt='new_opt_pd', placeholder='_PDNONE.BIN',
                               # X002's start scenes (banks.h BANK_TITLE_SCENE, BANK_NEW_GAME_SCENE): the PD X002's
                               # pool words of x002_main's boot (0x0602C79C: 27, S3 0) and export 10 (0x0602BBB4: 14,
                               # S3 0x2B), read from the player's disc into the relinked X002
                               scenes={'BANK_TITLE_SCENE': 0x0602C964, 'BANK_NEW_GAME_SCENE': 0x0602BBFC}),
               # the PD's behaviour the user chose for its content (20 Nov 2026, banks.h): differences 1 and 7; the
               # place names from 0x20B as the PD's text has them (pd_base.TEXT_OWN)
               defines=['-DBANK_PD_MUSIC_PAUSE=1', '-DBANK_PD_IMPORT=1', '-DBANK_PD_COMBAT=1',
                         '-DBANK_PLACE_MSG=0x20B']),
}
SCEN, SC = 'S1', SCENARIOS['S1']
# The all-in-one Definitive (23 Nov 2026, BANKS_ALL=1; docs/SCENARIO_BANKS.md section 17): S1's and S2's banks on one disc
# with S3's own game. Every step runs as for a Standalone of S1 or S2 (--scenario S1 / S2: the same switch-on engine, each
# scenario's scene files, bank files and per-bank builds), with these differences:
# - no own title (S3's title, the Campaign select, Gabriel's room: the S3 bank file's portals start the chosen bank);
# - one layer for the disc (Work/banks/layer/ALL: BANK_ALL, the three bank files' ids), whose map every build names;
# - each scenario's directory is its own: a subdirectory of the root (ALL_ROOT's 'S1', 'S2'), laid out as the
#   scenario's Standalone root (S3's records, the scenario's files in the places of S3's own-row files, then its own),
#   its bank file's `dir` naming it; S1's files take S3's sprite-sheet places too (`reuse_all`), so both directories fit
#   the directory table after S2's tight text bank (DIR_HIGH, 1,536 entries);
# - the root is S3's: its 1,184 files with S3's own scene files (the build's), then ALL_ROOT, then the fixed ids (the
#   specials block 1200, the films from 1202), the gaps padded with records of the S3 bank file (ALL_PAD);
# - `image` (image_all) composes it: the Campaign select's overlay (campsel_build.py) at CAMPSEL_ID, S3's scene files
#   that test a switch (X1OPMOV with OPT_CAMPAIGN_SELECT and -DCAMPSEL_FILE, X1DREAM ...) rebuilt with them, every file of
#   the three directories written once (build_disc --dedupe), then the directories (build_disc.write_dirs)
ALL = os.environ.get('BANKS_ALL') == '1'
# The Synchronology's phase 1 (23 Nov 2026, BANKS_SYNC=1 with BANKS_ALL; docs/SYNC_BATTLES.md "Phase 1"): the switch table
# data/sync/phase1_switches.json (tools/sync/switch_table.py, from the chronological screenplay) as each bank file's
# transitions, the story flags the scenarios share as each bank file's shared list, S3's bank file with S3's first entry
# (its game-state bytes and new game) and the portal that starts the cut; -DBANK_SYNC=1 in every stage's flags (the
# layer's switch code, X002's new game following the Campaign select's Synchronology entry, which the overlay opens).
# The builder passes it with `--sync` (the plan has the catalog item chronological-cut on) or `--no-sync` (25 Nov 2026:
# main() sets SYNC and the environment of its child processes from it, so a stray BANKS_SYNC in the caller's environment
# does nothing there); the tests (emu/sync_*.py) still set BANKS_SYNC=1 before they import this module
SYNC = ALL and os.environ.get('BANKS_SYNC') == '1'
SYNC_TABLE = os.path.join(ROOT, 'data', 'sync', 'phase1_switches.json')
ALL_SCENARIOS = ('S1', 'S2')
ALL_ROOT = ['_BANKL.BIN', '_BANK0.BIN', '_BANK1.BIN', '_BANK2.BIN', '_CAMPSEL.BIN', 'S1', 'S2']   # from 1186 (FIRST_NEW)
ALL_DIR = {s: 1186 + ALL_ROOT.index(s) for s in ALL_SCENARIOS}        # the subdirectories' ids in the root
ALL_BANK_FILE = {b: 1186 + ALL_ROOT.index(f'_BANK{b}.BIN') for b in (0, 1, 2)}   # the layer's BANK_FILE_S3, _S1, _S2
CAMPSEL_ID = 1186 + ALL_ROOT.index('_CAMPSEL.BIN')                   # X1OPMOV's -DCAMPSEL_FILE
ALL_PAD = '_PAD%02d.BIN'                                              # the root's padding records (the S3 bank file's)
# The specials block (OPT_EXTENDED_SPECIALS, docs/EXTENDED_SPECIALS.md 3.5, phase 7; 16 Nov 2026): tools/data/
# specials_block.py's _SPBK.BIN on the disc, which x002_main loads at each start by its file id (-DSPEC_BLOCK_FILE, added
# to the run's flags with the switch). One id in S1's and S2's images, right after S1's NEW_FILES (S2's 1197-1199 stay
# port files), so both keep one set of switch-on builds (the relinked X002 names it); the PD Standalone doesn't carry it
SPBK = '_SPBK.BIN'
SPBK_ID = FIRST_NEW + max(len(SCENARIOS[s]['new_files']) for s in ('S1', 'S2'))      # 1200
# The Extended monster list's bank file (OPT_WIDE_MONSTER_IDS, docs/WIDE_MONSTER_IDS.md; 17 Nov 2026): registry_monsters.h
# reads a battle's slot of file MON_BANK_FILE, by default 1186 (the S3 builder's appended _MBANK.BIN), which in these images
# is the layer's _BANKL.BIN: its magic never matched, so the switch loaded nothing. With the switch the S1 and S2 images
# carry the scenario's bank (mbank_file) as _MBANK.BIN at MBANK_ID, the id after the specials block's (the same in both
# images, so both keep one set of switch-on builds), and every stage is built with -DMON_BANK_FILE=MBANK_ID (in the run's
# flags and stamps). The PD Standalone doesn't carry it yet
MBANK = '_MBANK.BIN'
MBANK_ID = SPBK_ID + 1                                                               # 1201
# The films (20 Nov 2026, the builder's Films section; tools/disc/films.py): the first opening and logo chosen go in S3's
# places (F33OP.CPK, SEGALOGO.CPK), any further ones at the ids from FILM_ID (the same in both images), which X002's
# random pick (OPT_FILM_PICK, its ids in the flags) names
sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
import films
FILM_ID = MBANK_ID + 1                                                               # 1202 (films.FIRST_ID)
assert FILM_ID == films.FIRST_ID
# The battle preparation screen (OPT_BATTLE_PREP, 27 Nov 2026; decomp/include/battle_prep.h): tools/decomp/bprep_build.py's
# _BPREP.BIN (the overlay and the scenario's picture, made from the player's S1 disc) at one id in every directory, after
# the films' (at most two more openings and two more logos: FILM_ID-FILM_ID + 3), which X002 is built with (-DBPREP_FILE).
# Each directory carries its own scenario's picture (the all-in-one's root S3's). The PD Standalone carries none yet
BPREP = '_BPREP.BIN'
BPREP_ID = FILM_ID + len(films.EXTRA) * (len(films.ORDER) - 1)                       # 1206
# Battle Skip (the Options row, MENU_BATTLE_SKIP, 2 Dec 2026; decomp/include/battle_skip.h): tools/decomp/bskip_build.py's _BSKIP.BIN
# (its overlay, read over X013's place; no picture, so the same file in every directory but for each build's flags) at the id after
# the battle preparation screen's, which X007 is built with (-DBSKIP_FILE)
BSKIP = '_BSKIP.BIN'
BSKIP_ID = BPREP_ID + 1                                                              # 1207
# The cartridge code block (OPT_CART_CODE, 6 Dec 2026; decomp/include/cart_map.h "the code block"): tools/decomp/cart_build.py's
# _CART.BIN (the code x002_main loads into the 4 MB cartridge at each start; the same code in every directory but for each build's
# flags) at the id after Battle Skip's, which X002 is built with (-DCART_CODE_FILE)
CART = '_CART.BIN'
CART_ID = BSKIP_ID + 1                                                               # 1208
# The Synchronology's switch emblem (OPT_SYNC_EMBLEM, 13 Dec 2026; decomp/include/sync_emblem.h): tools/decomp/emblem_build.py's
# _EMBLEM.BIN (its overlay, the three emblems and the tune, made from the player's S1 and S3 discs; the same file in every
# directory, the root's) at the id after the cartridge code block's, which X002 is built with (-DEMBLEM_FILE). The all-in-one
# with the Synchronology only (SYNC; 16 Dec 2026: with the emblem's switch or without it, for the chapter screens, the four
# chapter cards and the summaries the file also holds: decomp/include/sync_chapters.h)
EMBLEM = '_EMBLEM.BIN'
EMBLEM_ID = CART_ID + 1                                                              # 1209
# The snow ground (16 Dec 2026, snow6; decomp/include/snow_ground.h, the lead's SN3 A and SN4 A): with Changing Weather (or Select
# Weather) in the all-in-one, each scenario's snow twins in one container file (snow_ground_files): S3's in the root at SNOW_ID,
# S1's and S2's in their directories at the next free id, named as their scenario's map files (type M, the last of the block:
# tools/disc/layout.py puts them beside the maps). 1ST's table (SNOW_TAB_AT) names each bank's container and twins
SNOW3 = '_SNOW3.BIN'
SNOW_ID = EMBLEM_ID + 1                                                              # 1210
SNOW_DIR = {'S1': '_SMFFFF.BIN', 'S2': '_2MFFFF.BIN'}
# Extended items' block (OPT_EXTENDED_ITEMS, 22 Dec 2026, xit2: decomp/include/item_block.h): tools/data/items_block.py's _XITEMS.BIN (the
# rows of the item ids past the resident ones; the same file in every directory, the root's, as the cartridge code block) at the id after
# the snow ground's, which X002 is built with (-DITEM_BLOCK_FILE); x002_main reads it into the 4 MB cartridge at each start. The PD
# Standalone: the next free id after its other added files. Not `_ITEMS.BIN`: an added file named `_?T...` is a text bank to
# text_room (22 Dec 2026, xit2's first image stopped there)
ITEMS = '_XITEMS.BIN'
ITEMS_ID = SNOW_ID + 1                                                               # 1211
# S3's places never given by `reuse_more`: X5KANSHO (0x301), which X046's combat-scene test (X001's B start, a debug
# path) loads by number (x046.c), and the text banks the boot loads (`never` in plan)
REUSE_MORE_NEVER = ('X5KANSHO.BIN',)
# the switch-on builds' folder under Work/banks (the PD: its own); BANKS_OPT_OUT (16 Nov 2026): a run's own folder, so a
# run with other switches leaves the shared new_opt as it is (with BANKS_FILES, BANKS_NEW and `image --name`)
OPT_OUT = os.environ.get('BANKS_OPT_OUT') or 'new_opt'


def use_scenario(name):
    global SCEN, SC, PORT, OUT_BANKS, NEW_FILES, LAYER, OPT_OUT
    SCEN, SC = name, SCENARIOS[name]
    PORT = SC['standalone']['port'] if 'standalone' in SC else os.path.join(WORK, 'port', SC['port'])
    OUT_BANKS = os.environ.get('BANKS_FILES') or os.path.join(BANKS, SC['out'])   # (BANKS_FILES: a test's own folder)
    NEW_FILES = SC['new_files']
    LAYER = os.path.join(BANKS, 'layer', *([] if name == 'S1' else [name]))   # its bank file's id (BANK_FILE_<S>)
    if ALL: LAYER = os.path.join(BANKS, 'layer', 'ALL')       # (the all-in-one: one layer for every scenario's steps)
    OPT_OUT = SC['standalone']['opt'] if 'standalone' in SC else os.environ.get('BANKS_OPT_OUT') or 'new_opt'
BATTLE_ADDR, BATTLE_END = 0x0605C400, 0x0605C608     # banks.h BANK_BATTLE_ADDR; X007's code region ends there
# The room the relinked battle modules must leave for S1's code (16 Nov 2026): S1's battle functions (2,168 bytes at 16 Nov)
# go after X007's code, before the battle block at BATTLE_ADDR, and S1's AI search (1,920 bytes) after X013's code, so the
# relink (relink_modules.ROOM) ends their code that many bytes before the region's end, whatever the switches add. Both
# scenarios share the relinked set, so S2 gives the room up too. `banks` still checks the real sizes (put_in_region)
S1_X007_ROOM = 2168                                  # before BATTLE_ADDR (S1's blob is exactly 2,168 bytes: 30 Nov 2026 measured with
                                                     # transplant.build; it was 2,176, 8 bytes spare, until Retail debug mode in the Synchronology
                                                     # build was 6 over; `banks` put_in_region still checks the real size)
S1_X013_ROOM = 1920                                  # before the region's end
# (4 Dec 2026, x14t) X014: Scenario 2's stage lists (10 lists of 64 bytes: 41 maps; Scenario 1's fit S3's scenery table) go after
# X014's code in its region (battle_builds), so the relink leaves them the region's end. Without it layout_fit filled the region
# to its end (CHANGING_WEATHER's helper tipped it) and the all-in-one's `banks` step stopped, which no fit check could see
S2_X014_ROOM = 640                                   # `banks` put_in_region still checks the real size (64 bytes a list)
BT_S1_RULES, BT_NO_SETS, BT_S2_RULES, BT_SLOTS_40 = 1, 2, 4, 8   # banks.h BANK_BT_*
STUB = bytes.fromhex('d001402b00090009')           # a scene file's slot: mov.l @(pc),r0; jmp @r0; nop; nop; .long target
# S1's engine functions its battles use that S3 lacks (tools/port/transplant.py, the port's choice of them): S1's own
# code from the player's S1 disc, its engine references translated to S3's and to the relinked modules' addresses.
# The battle headers' terrain rules (slots 37-40, with their tables), X007 slot 20 (a unit's map sprite refreshed,
# X1BTL102), X012 slot 20 (a spell's area, X1BTL111/112) with its inner routine, into S1's X007 build; X012 slot 47
# (the battle AI's search, 1,920 bytes: X1BTL114/115) into S1's X013 build. SF3X's port put them in cartridge RAM at
# 0x02718000+; those addresses in the built scene files name them (cart_words, link_s1)
S1_TERRAIN = {37: 0x06070F4C, 38: 0x06070FF4, 39: 0x06071048, 40: 0x060710A8}
S1_TERRAIN_DATA = ('X012', 0x0607B65C, 0x0607B91C)
S1_X007_EXTRA = [('X012', e) for e in S1_TERRAIN.values()] + [('X007', 0x060566C4), ('X012', 0x0607230C)]
S1_X013_EXTRA = [('X012', 0x0607997C)]
S1_FORCE_COPY = {0x060724C4}                          # X012 slot 20's inner routine (the port's force_copy)
# SF3X's cartridge addresses of those (the port's report: S1 data at 0x02718F14, functions from 0x02718000) -> source
S1_CART_FN = {0x027181E8: 0x06070F4C, 0x02718290: 0x06070FF4, 0x027182E4: 0x06071048, 0x02718344: 0x060710A8,
              0x02718184: 0x060566C4, 0x027183D4: 0x0607230C, 0x02718480: 0x0607997C}
# ... and the field ones the layer has in C (banks.h), and SF3X's loader thunks for S1 (source 1: routine r at
# 0x02431240 + 8 r), for the original code the packed files keep
S1_CART_LAYER = {0x02718000: 'bank_s1_x008_stat_pair', 0x02718098: 'bank_s1_x008_tex_free',
                 0x027180E0: 'bank_s1_x022_join', 0x02718428: 'bank_s1_x022_obj_lit', 0x027191D4: 'bank_s1_zero',
                 **{0x02431240 + 8 * r: n if n.startswith('bank_') else f'bank_s1_{n}' for r, n in enumerate(
                     ('file_load_cb', 'file_load_whole_cb', 'file_load', 'file_load_part', 'file_load_wait',
                      'file_load_part_wait', 'bank_force_list', 'voice_play'))}}
# (12 Nov 2026, evening: the port's scene files carry no SF3X code patches any more - tools/port/port_scenes.py - so the
# image step's PORT_REVERTS, which took S2 X1DREAM's out again, is gone; S1's and S2's X1DREAM call X032 slot 9 as their
# own discs do)
RELINKED_BATTLE = ('X001', 'X002', 'X003', 'X005', 'X006', 'X007', 'X011', 'X012', 'X013', 'X014')
# the scenarios' own items (12 Nov 2026; data/registry/items.json, docs/REGISTRY.md 1.3): the port's data holds SF3X's
# ids for S1's 12 (0x1D0-0x1DB, tools/port/items.py NEW_BASE, in S1's record order, as the registry's 0x12C-0x137);
# the builder gives them the registry's ids (the X019, X033 and X023 builds, the scene files' treasure rows) and puts
# the rows of ids 0x12C-0x13D (the source discs' own) at the end of X002's code region (banks.h BANK_ITEM_ROWS)
ITEM_REMAP = {**{0x1D0 + k: 0x12C + k for k in range(12)}, **{0x1E0 + k: 0x138 + k for k in range(6)}}   # S1's, S2's
ITEM_FIRST, ITEM_ROWS_N, ITEM_ROWS_END = 300, 18, 0x0602D38C       # banks.h BANK_ITEM_FIRST, _ROWS_N, X002's region end
# S1 item sites in original code a packed scene file keeps (the 12 sites' C, BANK_ITEM_S1, is compiled elsewhere): the
# pool word's address (X1BTL107's ruin-map test, x1btl107.c:66, the mov.w at 0x0605E692)
S1_KEPT_ITEM_SITES = {'X1BTL107.BIN': [0x0605E814]}


def item_word(w):
    """an item word with SF3X's id of an S1 item -> the registry's (the high bits kept)"""
    return (w & ~0x1FF) | ITEM_REMAP[w & 0x1FF] if w not in (0, 0xFFFF) and (w & 0x1FF) in ITEM_REMAP else w


def table_pass():
    """tools/data/table_pass.py (16 Dec 2026, the data editor's edit sets: their table changes in the build)"""
    d = os.path.join(ROOT, 'tools', 'data')
    if d not in sys.path: sys.path.insert(0, d)
    import table_pass as TP
    return TP


def item_rows(rep=None):
    """the rows of ids 300-317 (0x12C-0x13D) from their discs' X002 (the registry's records), 24 bytes each; (16 Dec 2026)
    with the ticked edit sets' changes (SF3_TABLE_SETS: table_pass.bank_rows, on the discs' own values), REP their lines"""
    reg = json.load(open(os.path.join(ROOT, 'data', 'registry', 'items.json'), encoding='utf-8'))
    raw = bytearray(24 * ITEM_ROWS_N)
    src_of = {}
    for it in reg['items']:
        i = int(it['id'], 16)
        if not ITEM_FIRST <= i < ITEM_FIRST + ITEM_ROWS_N: continue
        src = reg['sources'][it['from']]['rows']
        x = open(os.path.join(WORK, it['from'], src['file']), 'rb').read()
        o = int(src['addr'], 16) - int(src['base'], 16) + 24 * int(it['record'], 16)
        raw[24 * (i - ITEM_FIRST):24 * (i - ITEM_FIRST) + 24] = x[o:o + 24]
        src_of[i] = it['from']
    TP = table_pass()
    try:
        raw, lines = TP.bank_rows(raw, TP.sets_setting())
    except TP.Problem as e:
        sys.exit(str(e))
    if rep is not None: rep.extend(lines)
    out = bytearray(24 * ITEM_ROWS_N)
    for i, disc in src_of.items():
        k = 24 * (i - ITEM_FIRST)
        out[k:k + 24] = wide_weapon_special(raw[k:k + 24], disc)
    return bytes(out)


def wide_weapon_special(row, disc):
    """(8 Dec 2026, xs5) the row's weapon special (modifier kind 18) in the unified numbering. The row is the source disc's own, so
    its value is that disc's special id: S1's Dark Rapier holds 0x26 (S1's Demon Call), which in the unified table (the engine's
    numbering in every bank) is Das Ende; the unified Demon Call is 0x101, past a byte. With the Extension on a special past 255
    is item modifier kind 22 with its row of the specials block's weapon table (EXTENDED_SPECIALS.md 3.3, specials_block.item_modifier);
    a renumbered special below 256 is written as its unified id. With the Extension off the row is the disc's own (no id for 0x101): refused in an S1 build, noted elsewhere (drp1)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
    import specials_block as sb
    row = bytearray(row)
    umap = sb.disc_special_map(disc)
    for k in range(4):
        if row[14 + 2 * k] != sb.KIND_WEAPON: continue
        u = umap.get(row[15 + 2 * k], row[15 + 2 * k])
        if u >= sb.FIRST_WIDE:
            if 'EXTENDED_SPECIALS' not in on_switches():
                # (9 Dec 2026, drp1, XS10) never leave the disc's number silently: unified 0x26 is Das Ende, and Demon Call has no id
                # below 256, so S1's Dark Rapier needs the Extension wherever S1's content is in the build (the catalog's campaign-s1
                # needs it, so every builder build of S1 has it on); other scenarios' builds carry the row, unreachable
                msg = (f'the item row with {disc} weapon special {row[15 + 2 * k]:#x} (unified {u:#x}, past a byte) is built with '
                       f'EXTENDED_SPECIALS off: it would give unified {row[15 + 2 * k]:#x}, another special')
                if SCEN == 'S1': sys.exit(msg + '. Turn EXTENDED_SPECIALS on (the Extended specials list; campaign-s1 needs it)')
                print('note: ' + msg + ' (unreachable: no S1 content in this build)', file=sys.stderr)
                continue
            row[14 + 2 * k], row[15 + 2 * k] = sb.item_modifier(sb.KIND_WEAPON, u, sb.weapon_specials())
        else:
            row[15 + 2 * k] = u
    return bytes(row)


# their text and icons (12 Nov 2026; banks.h BANK_ITEM_TEXT_AT, BANK_X026_*): each from its source disc (the registry's
# sources: the names and descriptions of its X5SAMPLE.BIN, its ITEM_CG.DAT through its X011's offset table)
ITEM_TEXT_AT, ITEM_TEXT_ROOM = 0x0603ACA4 - 0x6A0, 0x6A0        # banks.h BANK_ITEM_TEXT_AT: before X003's island (27 Nov 2026:
# 0x620 -> 0x6A0, 1,696 bytes: with the original US S1 disc linked the texts take 1,600; the translated S1, 1,544)
CG_ROOM = 0x002E8000 - 0x002D0000                  # ITEM_CG.DAT at 0x002D0000; the leader's field sprites at 0x002E8000
# ITEM_CG.DAT's offset tables: (module base, the spells' table, the items' table, the code region's end; how the code
# finds them: the data words 4 and 5 (+0x30, +0x3C), or its C (banks.h BANK_X026_*))
ICON_TABLES = {'X011': (0x06068000, 0x0606B980, 0x0606BAAC, 'words'), 'X021': (0x06068000, 0x06069FF8, 0x0606A124, 'words'),
               'X026': (0x06078000, 0x0607D62C, 0x0607D758, 'c')}


def disc_file(disc, name):
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    iso, files = x5lib.disc_files(disc)
    f = next(f for f in files if f['name'] == name)
    return iso.read(f['lba'], f['size'])


def appended_items():
    reg = json.load(open(os.path.join(ROOT, 'data', 'registry', 'items.json'), encoding='utf-8'))
    its = sorted((int(it['id'], 16), it) for it in reg['items'] if ITEM_FIRST <= int(it['id'], 16) < ITEM_FIRST + ITEM_ROWS_N)
    if [i for i, _ in its] != list(range(ITEM_FIRST, ITEM_FIRST + ITEM_ROWS_N)): sys.exit('the registry lacks some of ids 300-317')
    return reg, [it for _, it in its]


def item_text_table():
    """X003's table of the appended items' text (banks.h BANK_ITEM_TEXT_AT): u16 offsets of the 18 names, the 18
    descriptions and an empty text, then each text's codes (as the source disc's bank holds them, 0-ended)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    reg, its = appended_items()
    banks_, names, descs = {}, [], []
    for it in its:
        t = reg['sources'][it['from']]['text']
        if it['from'] not in banks_: banks_[it['from']] = x5lib.X5(disc_file(it['from'], t['bank']), t['bank'])
        x, r = banks_[it['from']], int(it['record'], 16)
        names.append(x.strings[int(t['names'], 16) + r]); descs.append(x.strings[int(t['descs'], 16) + r])
    texts = names + descs + [[0]]
    out = bytearray(2 * len(texts) + (2 * len(texts)) % 4)
    for k, s in enumerate(texts):
        s = list(s[:s.index(0)] if 0 in s else s) + [0]
        struct.pack_into('>H', out, 2 * k, len(out))
        out += b''.join(struct.pack('>H', c) for c in s)
    out += bytes(-len(out) % 4)
    if len(out) > ITEM_TEXT_ROOM: sys.exit(f'the items\' text is {len(out)} bytes, X003\'s room {ITEM_TEXT_ROOM}')
    return bytes(out), [x5lib.codes_to_text(s) for s in names]


def item_text_hole():
    """the hole X003's layout keeps for the items' text (relink_modules.HOLE): the text's own length (4-aligned) when the
    source discs' banks read, else ITEM_TEXT_ROOM. The room is 1,696 bytes for any disc, the text 1,544 (the translated
    S1) to 1,600 (the original US S1): the rest is code room. Retail debug mode (30 Nov 2026, O178: X003's debug menu
    kept, about 24 bytes over)"""
    try:
        return max(4, min(ITEM_TEXT_ROOM, len(item_text_table()[0])))
    except (Exception, SystemExit):
        return ITEM_TEXT_ROOM


def snow_tab(flags=None, need_flag=True):
    """(16 Dec 2026, snow6) SNOW_GROUND on (flags, else HYBRID_EXTRA_CFLAGS): (SNOW_TAB_AT, its bytes, the table's end) from the source's
    snow_ground.h, the room 1ST's relinked layout keeps for the snow ground's table (filled by `image`); else None. NEED_FLAG False
    (snow_pc): the sizes whatever the flags"""
    fl = (os.environ.get('HYBRID_EXTRA_CFLAGS', '') if flags is None else flags).split()
    if need_flag and '-DSNOW_GROUND=1' not in fl: return None
    h = open(os.path.join(NEW, 'decomp', 'include', 'snow_ground.h'), encoding='utf-8').read()
    v = {k: re.search(r'#define\s+%s\s+(0x[0-9A-Fa-f]+|\d+)' % k, h) for k in ('SNOW_TAB_END', 'SNOW_TAB_N', 'SNOW_TAB_HEAD', 'SNOW_TAB_ENTRY')}
    if not all(v.values()): sys.exit('snow_ground.h: SNOW_TAB_END / SNOW_TAB_N / SNOW_TAB_HEAD / SNOW_TAB_ENTRY not found')
    end, n, head, ent = (int(m.group(1), 0) for m in v.values())
    if (end - head - ent * n) & 3: sys.exit('snow_ground.h: SNOW_TAB_AT is not 4-aligned')
    return (end - head - ent * n, head + ent * n, end)


def first_hole(flags=None):
    """1ST's reservation in its relinked layout (relink_modules.HOLE['1ST'], one a module: zero-filled): the spell slots' extension
    (spell_slots_ext), the snow ground's table (snow_tab) right below it, or both as one; None for neither"""
    ss, sn = spell_slots_ext(flags), snow_tab(flags)
    if not sn: return ss
    if not ss: return (sn[0], sn[1], 0)
    if sn[2] != ss[0]: sys.exit(f'snow_ground.h SNOW_TAB_END {sn[2]:08X} is not spell_slots.h SS_EXT_AT {ss[0]:08X}: one reservation needs both')
    return (sn[0], sn[1] + ss[1], 0)


def spell_slots_ext(flags=None):
    """(5 Dec 2026) OPT_SPELL_SLOTS on (flags, else HYBRID_EXTRA_CFLAGS) without the cartridge code block: (SS_EXT_AT, SS_EXT_BYTES, 0) from
    the source's spell_slots.h, the RAM 1ST's relinked layout reserves (relink_modules.HOLE, zero-filled); else None"""
    fl = (os.environ.get('HYBRID_EXTRA_CFLAGS', '') if flags is None else flags).split()
    if '-DOPT_SPELL_SLOTS=1' not in fl: return None
    # (8 Dec 2026, ssr2) with the cartridge code block in the build the extension is on the cartridge (spell_slots.h SS_EXT_ON_CART: OPT_CART_CODE,
    # which options.h also sets for the Extended Spells, the Skill Tree and the code block's test): no reservation in 1ST
    if any(f'-DOPT_{n}=1' in fl for n in ('CART_CODE', 'CART_CODE_TEST', 'EXTENDED_SPELLS', 'SKILL_TREE')): return None
    if any(f.startswith('-DOPT_EXTENDED_CHARS=') and f != '-DOPT_EXTENDED_CHARS=0' for f in fl): return None      # (cex2: the step 1-4 brings the code block)
    if any(f.startswith('-DOPT_EXTENDED_ITEMS=') and f != '-DOPT_EXTENDED_ITEMS=0' for f in fl): return None      # (xit2: the step brings it too)
    h = open(os.path.join(NEW, 'decomp', 'include', 'spell_slots.h'), encoding='utf-8').read()
    at = re.search(r'#define\s+SS_EXT_AT\s+(0x[0-9A-Fa-f]+)', h)
    n = re.search(r'#define\s+SS_EXT_BYTES\s+(\d+)', h)
    if not (at and n): sys.exit('spell_slots.h: SS_EXT_AT / SS_EXT_BYTES not found')
    return (int(at.group(1), 16), int(n.group(1)), 0)


def item_icons():
    """(the image's ITEM_CG.DAT, [ITEM_CG offset of ids 300-317]): each appended item's icon from its source disc's
    ITEM_CG.DAT (the bytes from its offset to the next one in that disc's X011 table); where S3's ITEM_CG.DAT holds
    an icon with the same bytes, its offset, else the icon appended (2-aligned, as S3's offsets are)"""
    reg, its = appended_items()
    s3cg = open(os.path.join(WORK, 'S3', 'ITEM_CG.DAT'), 'rb').read()
    def table(disc, n):
        src = reg['sources'][disc]['icons']
        x = open(os.path.join(WORK, disc, src['offsets']['file']), 'rb').read() if disc != 'S3' else None
        x = x or open(os.path.join(WORK, 'S3', 'X011.BIN'), 'rb').read()
        return list(struct.unpack_from(f'>{n}I', x, int(src['offsets']['at'], 16)))
    s3t = table('S3', 300)
    ends3 = sorted(set(s3t)) + [0x12A48]                   # S3's spells' icons from 0x12A48 (X011's readers add it)
    have = {}
    for o in s3t: have.setdefault(s3cg[o:next(v for v in ends3 if v > o)], o)
    cg, offs, srcs = bytearray(s3cg), [], {}
    for it in its:
        d = it['from']
        if d not in srcs: srcs[d] = (table(d, 256), disc_file(d, reg['sources'][d]['icons']['file']))
        t, dcg = srcs[d]
        o = t[int(it['record'], 16)]
        nxt = [v for v in t if v > o]
        if not nxt: sys.exit(f'{it["key"]}: its icon is the last of {d}\'s table (its end not known)')
        b = dcg[o:min(nxt)]
        if b not in have:
            cg += bytes(len(cg) & 1)
            have[b] = len(cg)
            cg += b
        offs.append(have[b])
    if len(cg) > CG_ROOM: sys.exit(f'ITEM_CG.DAT with the appended icons is {len(cg)} bytes: past 0x002E8000')
    return bytes(cg), offs


def icon_tables(mod, name, offs, lo, hi, end):
    """the module's ITEM_CG offset tables with ids 300-317: the spells' table to its code region's end, the items'
    table (318 entries) ending where it ended (banks.h)"""
    base, sp, itm, how = ICON_TABLES[name]
    spells, items = bytes(mod[sp - base:sp - base + 300]), bytes(mod[itm - base:itm - base + 1200])
    s3 = open(os.path.join(WORK, 'S3', name + '.BIN'), 'rb').read()
    if spells != s3[sp - base:sp - base + 300] or items != s3[itm - base:itm - base + 1200]:
        sys.exit(f'{name}: no icon tables at {sp:08X} / {itm:08X}')
    nsp, nitm = hi - 300, itm - 4 * len(offs)        # the items' table into the spells' old place's last 72 bytes
    if nsp & 3 or itm != sp + 300: sys.exit(f'{name}: the spells\' table is not right before the items\'')
    put_in_region(mod, base, lo, hi, end, spells, nsp, f'{name}\'s spells\' icon table')
    mod[nitm - base:itm - base + 1200] = items + b''.join(struct.pack('>I', o) for o in offs)
    if how == 'words':
        if struct.unpack_from('>I', mod, 0x30)[0] != sp or struct.unpack_from('>I', mod, 0x3C)[0] != itm:
            sys.exit(f'{name}: its data words 4 and 5 don\'t name the tables')
        struct.pack_into('>I', mod, 0x30, nsp)
        struct.pack_into('>I', mod, 0x3C, nitm)
    elif (nsp, nitm) != (0x0607D5E4 - 300, 0x0607D758 - 72):        # banks.h BANK_X026_SPELL_ICONS, BANK_X026_ITEM_ICONS
        sys.exit(f'{name}: the tables\' places are not those banks.h names')
    return nsp, nitm
S1_PARTS, S1_PARTS_N = 0x0605AC58, 21                # banks.h BANK_S1_X008_PARTS: S1's characters 0-20
LAYER_ID, BANK_S3_ID, BANK_S1_ID = 1186, 1187, 1188
# the switch-on builds: the layer (OPT_SCENARIO_BANKS) and the build's switches. One source (13 Nov 2026): the flags come
# from the build, not a constant here. In order: BANKS_OPT_FLAGS (the raw -D flags; the tests' override); --switches
# NAME,NAME (--options, the old name; the builder passes the player's choices; the scenario's layer flag is added); neither:
# the scenario's Complete template's own switches, its locked mods and defaults in the catalog (the bug fixes), as the builder would
# have them before anything is changed. set_opt_flags() settles it once the arguments are read.
OPT_FLAGS = os.environ.get('BANKS_OPT_FLAGS', '')


def catalog_options(scenario):
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
    import catalog
    return catalog.template_switches(catalog.load(), 'definitive-' + scenario.lower())


def set_opt_flags(options, scenario):
    """OPT_FLAGS for the run: BANKS_OPT_FLAGS if set, else OPTIONS (names; None: the Complete template's defaults)"""
    global OPT_FLAGS
    if not os.environ.get('BANKS_OPT_FLAGS'):
        names = catalog_options(scenario) if options is None else [o for o in options if o]
        OPT_FLAGS = ' '.join(['-DOPT_SCENARIO_BANKS=1'] + [f'-DOPT_{o}' if '=' in o else f'-DOPT_{o}=1' for o in sorted(set(names)) if o != 'SCENARIO_BANKS'])
    # the specials block's file id with the Extension (SPBK_ID): in the flags, so every stage's stamp carries it
    if spbk_on() and '-DSPEC_BLOCK_FILE=' not in OPT_FLAGS:
        if 'standalone' in SCENARIOS[scenario]:
            sys.exit('EXTENDED_SPECIALS: the PD Standalone carries no specials block yet (S1 and S2 do: SPBK_ID)')
        OPT_FLAGS += f' -DSPEC_BLOCK_FILE={SPBK_ID}'
    # the monster bank's file id with the Extended monster list (MBANK_ID): in the flags as well
    if wide_on() and '-DMON_BANK_FILE=' not in OPT_FLAGS:
        if 'standalone' in SCENARIOS[scenario]:
            sys.exit('WIDE_MONSTER_IDS: the PD Standalone carries no monster bank file yet (S1 and S2 do: MBANK_ID); its '
                     'file 1186, the default MON_BANK_FILE, is the layer')
        OPT_FLAGS += f' -DMON_BANK_FILE={MBANK_ID}'
    # the battle preparation screen's file id (bprep_id: BPREP_ID, the PD Standalone's the next free after its bank file): in
    # the flags as well
    if bprep_on(scenario) and '-DBPREP_FILE=' not in OPT_FLAGS:
        OPT_FLAGS += f' -DBPREP_FILE={bprep_id(scenario)}'
    # Battle Skip's file id (bskip_id: BSKIP_ID, the PD Standalone's the next free after the bank file's and the screen's)
    if bskip_on(scenario) and '-DBSKIP_FILE=' not in OPT_FLAGS:
        OPT_FLAGS += f' -DBSKIP_FILE={bskip_id(scenario)}'
    # the cartridge code block's file id (cart_id: CART_ID, the PD Standalone's the next free after the others)
    if cart_on(scenario) and '-DCART_CODE_FILE=' not in OPT_FLAGS:
        OPT_FLAGS += f' -DCART_CODE_FILE={cart_id(scenario)}'
    # (xit2) Extended items' block's file id (items_id: ITEMS_ID, the PD Standalone's the next free after the others)
    if items_on() and '-DITEM_BLOCK_FILE=' not in OPT_FLAGS:
        OPT_FLAGS += f' -DITEM_BLOCK_FILE={items_id(scenario)}'
    # the switch emblem's file id (EMBLEM_ID: the all-in-one with the Synchronology only)
    if emblem_on() and '-DEMBLEM_FILE=' not in OPT_FLAGS:
        OPT_FLAGS += f' -DEMBLEM_FILE={EMBLEM_ID}'
    # (16 Dec 2026, snow6) the snow ground: Changing Weather's snow in the all-in-one (not in a data-only run: no compiler, no 1ST
    # relinked), in the flags so every stage's stamp carries it (snow_ground.h SNOW_GROUND; 1ST's table reserved by first_hole)
    if ALL and not dataonly.on() and {'CHANGING_WEATHER', 'SELECT_WEATHER'} & set(on_switches()) \
            and '-DSNOW_GROUND=1' not in OPT_FLAGS.split():
        OPT_FLAGS += ' -DSNOW_GROUND=1'
    # the films (20 Nov 2026): X002's random pick when the openings or logos chosen aren't exactly one each (films.py),
    # its ids in the flags so every stage's stamp carries them. The PD Standalone places no films yet
    OPT_FLAGS = ' '.join([OPT_FLAGS] + [f for f in SCENARIOS[scenario].get('defines', []) if f not in OPT_FLAGS.split()])
    # the PD Standalone's Special Battles' map (BANK_PD_STAGE_MAP, banks.h): the image's id of the port's _PM016A.MPD (the scene
    # rows' map file; x014_stage_of tests it where the PD tests its own file 0x16A), in the flags so every stamp carries it
    if 'standalone' in SCENARIOS[scenario] and '-DBANK_PD_STAGE_MAP=' not in OPT_FLAGS:
        OPT_FLAGS += f' -DBANK_PD_STAGE_MAP={pd_stage_map(scenario)}'
    if 'standalone' not in SCENARIOS[scenario] and '-DOPT_FILM_PICK=' not in OPT_FLAGS:
        OPT_FLAGS = ' '.join([OPT_FLAGS] + films.pick_flags(on_switches(), FILM_ID))
        OPT_FLAGS = ' '.join([OPT_FLAGS] + films.end_flags(on_switches(), os.path.join(BANKS, 'films_' + scenario.lower())))   # compact / No FMV ending: X1ENDING's offsets
    # the own title (the default since 22 Nov 2026, BANKS_OWN_TITLE=0 turns it off: SCENARIO_BANKS.md 13.3): in the
    # flags, so every stage's stamp says which boot it was built for
    if own_title_wanted(scenario) and '-DBANK_OWN_TITLE=1' not in OPT_FLAGS:
        OPT_FLAGS += ' -DBANK_OWN_TITLE=1'
    # the all-in-one (BANKS_ALL): the Campaign select, S3's title opening it (X1OPMOV, the overlay's file id) and X002's
    # new game following its choice (x002.c BANK_CHOICE_SCENE); BANK_ALL: the debug scene select's scenario row (x018.c,
    # with the retail debug code), in every stage's flags and stamps
    if ALL and '-DOPT_CAMPAIGN_SELECT=1' not in OPT_FLAGS.split():
        OPT_FLAGS += f' -DOPT_CAMPAIGN_SELECT=1 -DCAMPSEL_FILE={CAMPSEL_ID} -DBANK_ALL=1'
    if SYNC and '-DBANK_SYNC=1' not in OPT_FLAGS.split():       # (the Synchronology's phase 1: SYNC above)
        OPT_FLAGS += ' -DBANK_SYNC=1'
    # (27 Nov 2026, phase 3) the split battles: X007's continuation record (split.h; its home X039's reservation, saved
    # by SAVE_UNIFIED's su_cont) with the Synchronology's switches
    if SYNC and '-DOPT_SPLIT_BATTLE=1' not in OPT_FLAGS.split():
        OPT_FLAGS += ' -DOPT_SPLIT_BATTLE=1'


def own_title_wanted(scenario):
    """S1 / S2 boot to their own title (2.1) on their bank (the layer's BANK_BOOT, X002's BANK_TITLE_SCENE, the bank's
    own portals, the scenario's LOGO.SPR): the user's 14 Nov 2026 decision, the default since 22 Nov 2026 once both
    flows passed on rebuilt images (S1: 2b6528b loads X006 at S3's 0x06043D00 in X1OPMOV; S2: 032c69c loads the chapter
    file through the bank's loader, so X003's window tables are valid; checks: title 2.1, file menu 4.1, new game 43.4,
    then S1 38.1 / S2 46.1). BANKS_OWN_TITLE=0 goes back to S3's title, Gabriel's room and file menu (13.3)"""
    return os.environ.get('BANKS_OWN_TITLE', '1') != '0' and bool(SCENARIOS[scenario].get('title')) and not ALL


def own_title():
    return '-DBANK_OWN_TITLE=1' in OPT_FLAGS.split()


def spbk_on():
    """the specials block goes on the disc: the Extension's switch is on (S1, S2)"""
    return 'EXTENDED_SPECIALS' in on_switches()


def wide_on():
    """the monster bank file goes on the disc: the Extended monster list's switch is on (S1, S2)"""
    return 'WIDE_MONSTER_IDS' in on_switches()


def bprep_on(scenario=None):
    """the battle preparation screen's file goes on the disc: its switch is on"""
    return 'BATTLE_PREP' in on_switches()


def pd_stage_map(scenario):
    """the PD Standalone's image id of the Special Battles' map file, the port's _PM016A.MPD (the PD's file 0x16A, PD_MAP.MPD,
    which the scene rows X1BTLP01-10 name): standalone_plan's ids, the places the image gives the port's files (3 Dec 2026:
    0x227; x014_stage_of tested 0x16A, which no scene ever sets in the Standalone, so every Special Battle took the fallback
    stage record, S3's battle 8 backdrop)"""
    keep = SCEN
    if SCEN != scenario: use_scenario(scenario)
    try:
        ids = standalone_plan('original')[0]
    finally:
        if keep != scenario: use_scenario(keep)
    return ids['_PM016A.MPD']


def bprep_id(scenario=None):
    """its file's id: BPREP_ID, or in the PD Standalone (whose directory ends after the layer and its bank file) the next
    one (27 Nov 2026, BPS3)"""
    sc = SCENARIOS.get(scenario or SCEN)          # (1 Dec 2026) S3 has no row here: the all-in-one's S3 copy is file BPREP_ID
    return FIRST_NEW + len(sc['new_files']) if sc and 'standalone' in sc else BPREP_ID


def bskip_on(scenario=None):
    """Battle Skip's file goes on the disc: its switch is on"""
    return 'MENU_BATTLE_SKIP' in on_switches()


def bskip_id(scenario=None):
    """its file's id: BSKIP_ID, or in the PD Standalone the next free one after the bank file and the screen's"""
    sc = SCENARIOS.get(scenario or SCEN)
    return FIRST_NEW + len(sc['new_files']) + (1 if bprep_on() else 0) if sc and 'standalone' in sc else BSKIP_ID


def cart_on(scenario=None):
    """the cartridge code block's file goes on the disc: OPT_CART_CODE is on (its users bring it: CART_CODE_TEST, options.h), or
    RAMCART_CACHE (rcc2, 16 Dec 2026: the read cache's code is the block's, which 1ST's boot loads for it: cart_map.h RC_START), or
    EXTENDED_ITEMS (xit2, 22 Dec 2026: it brings CART_CODE; the item block's read is the block's, item_block.h)"""
    return bool({'CART_CODE', 'CART_CODE_TEST', 'RAMCART_CACHE', 'EXTENDED_ITEMS'} & set(on_switches()))


def cart_id(scenario=None):
    """its file's id: CART_ID, or in the PD Standalone the next free one after the bank file, the screen's and Battle Skip's"""
    sc = SCENARIOS.get(scenario or SCEN)
    return FIRST_NEW + len(sc['new_files']) + (1 if bprep_on() else 0) + (1 if bskip_on() else 0) \
        if sc and 'standalone' in sc else CART_ID


def items_on(scenario=None):
    """(xit2, 22 Dec 2026) Extended items' block goes on the disc: its switch is on (decomp/include/item_block.h)"""
    return 'EXTENDED_ITEMS' in on_switches()


def items_id(scenario=None):
    """its file's id: ITEMS_ID, or in the PD Standalone the next free one after the bank file, the screen's, Battle Skip's and the
    cartridge code block's"""
    sc = SCENARIOS.get(scenario or SCEN)
    return FIRST_NEW + len(sc['new_files']) + (1 if bprep_on() else 0) + (1 if bskip_on() else 0) + (1 if cart_on() else 0) \
        if sc and 'standalone' in sc else ITEMS_ID


def emblem_on(scenario=None):
    """the switch emblem's file goes on the disc: in the all-in-one with the Synchronology (16 Dec 2026: with its switch or
    without it, as the Synchronology's chapter screens are in it too: decomp/include/sync_chapters.h; the emblem itself shows
    only with OPT_SYNC_EMBLEM)"""
    return bool(SYNC)


def shop_inventories():
    """(14 Dec 2026, the Extended shop lists) the owner's shop inventories workbook the build was given (the builder's setting
    shop_inventories: SF3_SHOP_INVENTORIES, tools/builder/recipes.py), else None: every X023 as before. Never searched for"""
    d = os.path.join(ROOT, 'tools', 'data')
    if d not in sys.path: sys.path.insert(0, d)
    import shop_inventory
    return shop_inventory.setting()


def shop_lists_given():
    """(16 Dec 2026) whether the build was given shop lists: the workbook (shop_inventories) or edit sets (SF3_SHOP_SETS)"""
    if shop_inventories(): return True
    import shop_inventory
    return bool(shop_inventory.sets_setting())


def shop_lists_x023(x23, scen, rep):
    """X023's bytes (a build with SCEN's own lists, deals and rare items) with the workbook's lists for SCEN, then the ticked
    edit sets' (16 Dec 2026, the data editor: SF3_SHOP_SETS in load order, a later list replacing an earlier one), laid out
    anew (tools/data/shop_inventory.py: the disc's place, then after X023's variables, the file made longer only then); their
    problems stop the build. Without the workbook and the sets, or when they name no SCEN list, X23 as it is"""
    path = shop_inventories()
    import shop_inventory as SI
    sets = SI.sets_setting()
    if not path and not sets: return bytes(x23)
    given = ', '.join(([os.path.basename(path)] if path else []) + [SI._set_name(q) for q in sets])
    try:
        lists, notes = SI.load_all(path, sets, scen)
        if not lists:
            rep.append(f'X023: {scen}: the shop lists given ({given}) have no {scen} lists: kept')
            return bytes(x23)
        new, lines = SI.apply(bytes(x23), scen, lists, f'X023 ({scen})')
    except SI.Problem as e:
        sys.exit(str(e))
    rep.extend(lines + [f'X023 ({scen}): {n}' for n in notes])
    return new


def added_files():
    """the files the switches add after the scenario's own (the HQ Bestiary's, the specials block, the monster bank, the
    films past the first opening and logo, the battle preparation screen's, Battle Skip's, the cartridge code block, the
    switch emblem's)"""
    return ([BESTIARY_FILE[SCEN]] if bestiary_on() else []) + ([SPBK] if spbk_on() else []) + ([MBANK] if wide_on() else []) \
        + [n for n, _, _ in film_extras()] + end_files() + ([BPREP] if bprep_on() else []) + ([BSKIP] if bskip_on() else []) \
        + ([CART] if cart_on() else []) + ([EMBLEM] if emblem_on() else []) + ([ITEMS] if items_on() else []) \
        + (S2_BOOK_FILES if s2_book_on() else [])


def end_files():
    """the image names of S1's ending clips (films.end_names) when FILM_END_S1 is on, S1 only: files the build adds, after the
    port's own (X1ENDING's clip table names them by their ids on the image: end_table_link)"""
    return [n for _, n in films.end_names()] if SCEN == 'S1' and 'FILM_END_S1' in on_switches() else []


def film_extras():
    """[(image name, switch, kind)] of the openings and logos past the first of each (films.extras), S1 and S2 only"""
    return [] if 'standalone' in SC else films.extras(on_switches())
# OPT_FIX_KRAKEN_SLOW (decomp/include/options.h; the user's decision, 12 Nov 2026): the Kraken parts whose Slow and
# Support (records +0x3E, +0x3F) are 0 and 0 on their disc take 20 and 20, by scenario: S3's by x019.c's DATA_AT (the
# relinked X019 build), S2's and the PD's here, in their X019 builds (battle_builds); S1 has no Kraken
KRAKEN_SLOW = {'S3': (0xA4, 0xCA), 'S2': (0xA4, 0xA5), 'PD': (0xA4, 0x49), 'S1': ()}
KRAKEN_SLOW_AT, KRAKEN_SLOW_TO = 0x3E, bytes([20, 20])


def kraken_slow_on():
    return '-DOPT_FIX_KRAKEN_SLOW=1' in OPT_FLAGS.split()


def criticals_on():
    """OPT_ENEMY_CRITICALS (options.h): blank special columns get Critical Hit (monsters.enemy_criticals)"""
    return '-DOPT_ENEMY_CRITICALS=1' in OPT_FLAGS.split()


def poison_on():
    """OPT_POISON_ELEMENT (options.h; the owner's SPL9): Poison resistance 0 -> the average of Dark, Wind and Ice (tools/data/poison_res.py)"""
    return '-DOPT_POISON_ELEMENT=1' in OPT_FLAGS.split()


def poison_res():
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
    import poison_res as pr
    return pr


def poison_modules(folder, rep=None):
    """(OPT_POISON_ELEMENT) the formula on FOLDER's class and monster modules (X033, X031, X046, X044, X019; S3's layout: the relinked
    modules, the PD's own) in place; the lines said (and added to REP). The relink starts from the originals, so hybrid.poison_pass
    (on the packed build) does not reach them"""
    if not poison_on(): return
    pr = poison_res()
    for n in sorted(set(pr.CLASS_PLACES) | set(pr.MONSTER_PLACE)):
        p = os.path.join(folder, n)
        if not os.path.isfile(p): continue
        data = bytearray(open(p, 'rb').read())
        line = pr.module(n, data)
        open(p, 'wb').write(data)
        print(line, flush=True)
        if rep is not None: rep.append(line)


def rogan_on():
    """OPT_ROGAN_JOINS: Rogan's growth curves from other characters' class rows (tools/data/rogan_curves.py, data/rogan_curves.csv)"""
    return '-DOPT_ROGAN_JOINS=1' in OPT_FLAGS.split()


def rogan_modules(folder, rep=None):
    """(OPT_ROGAN_JOINS) the curve copy on FOLDER's X033, X031, X046 in place (the relink starts from the originals, as for poison_modules)"""
    if not rogan_on(): return
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
    import rogan_curves
    for n in sorted(rogan_curves.PLACES):
        p = os.path.join(folder, n)
        if not os.path.isfile(p): continue
        data = bytearray(open(p, 'rb').read())
        line = rogan_curves.module(n, data)
        open(p, 'wb').write(data)
        print(line, flush=True)
        if rep is not None: rep.append(line)


def relink_data_passes(folder, src, growth=True):
    """(9 Dec 2026, swg1) hybrid.build's post-build data passes on FOLDER's relinked X033, X031, X046, in its order (Single Weapon's start
    kit, the Growth Randomizer's class rows; OPT_POISON_ELEMENT follows in poison_modules): the same functions (hybrid.start_kit,
    hybrid.growth_pass), so the packed build and the relinked one can't drift. The relink starts from the originals, so the passes on
    the packed build never reached these modules (the Definitive's S3 had neither the start kit nor the growth rows). SRC: the folder
    of the originals (X002.BIN beside them holds the item rows the kit reads). GROWTH False = the data-only build: no growth rows
    there (SF3PC's installer applies them itself, tools/installer/profdata.py -> growth_randomizer.apply_to_module on the install's
    X033, X031, X046, and expects the data-only output without them)"""
    opts = OPT_FLAGS.split()
    if not any(re.match(r'-DOPT_(SINGLE_WEAPON|GROWTH_RANDOMIZER)=[1-9]\d*$', o) for o in opts): return
    import hybrid
    for n in ('X033.BIN', 'X031.BIN', 'X046.BIN'):
        out, orig = os.path.join(folder, n), os.path.join(src, n)
        if not os.path.isfile(out): continue
        hybrid.start_kit(orig, out, opts, data_only_too=True)
        if growth: hybrid.growth_pass(orig, out, opts)


def flag_set():
    return sorted(OPT_FLAGS.split())


def stamp(folder):
    """the flags a stage was built with, beside its output (`image` refuses a stage built with other flags)"""
    os.makedirs(folder, exist_ok=True)
    open(os.path.join(folder, 'flags.txt'), 'w', encoding='utf-8', newline='\n').write(' '.join(flag_set()) + '\n')


def clear_stamp(folder):
    """removes FOLDER's flags stamp before its stage is rebuilt: a rebuild that fails half way must not leave the old
    stamp over a mix of old and new files (15 Nov 2026 review)"""
    for n in ('flags.txt', 'cflags.txt'):
        p = os.path.join(folder, n)
        if os.path.exists(p): os.remove(p)


def write_cflags(folder, flags):
    """(26 Nov 2026, the build record: SF3PC's request 21) the flags a stage compiled with on top of hybrid.py's own
    (hybrid.CFLAGS without HYBRID_EXTRA_CFLAGS), beside its output, where they are more than its flags.txt (the switches):
    the relink's start scenes, a 1ST's directory place, the layer's ids, the Bestiary's places. image_files lists them"""
    os.makedirs(folder, exist_ok=True)
    open(os.path.join(folder, 'cflags.txt'), 'w', encoding='utf-8', newline='\n').write(' '.join(flags) + '\n')


def check_stamp(folder, what, rep):
    """exit when FOLDER's stage was built with other flags than this run's; no stamp (built before 15 Nov 2026): said"""
    p = os.path.join(folder, 'flags.txt')
    if not os.path.exists(p):
        rep.append(f'{what}: no flags.txt (built before the switch check); its switches are unchecked')
        return
    got = open(p, encoding='utf-8').read().split()
    if sorted(got) != flag_set():
        sys.exit(f'{what} ({folder}) was built with other switches than this run: '
                 f'only in it: {sorted(set(got) - set(flag_set()))}, only here: {sorted(set(flag_set()) - set(got))}. '
                 'Run its step again with the same --switches')


def on_switches():
    """{NAME: value} of the build's switches that are on (valued ones at 0 are off), OPT_SCENARIO_BANKS aside"""
    out = {}
    for f in OPT_FLAGS.split():
        m = re.fullmatch(r'-DOPT_(\w+?)(?:=(\S*))?', f)
        if m and m.group(1) != 'SCENARIO_BANKS' and m.group(2) not in ('0', ''): out[m.group(1)] = m.group(2) or '1'
    return out


def text_switches():
    """on_switches() for the text steps' project lines (added_lines.csv, shared_lines.csv), with the switches SF3_TEXT_ALSO names (a comma
    list) taken as on (12 Dec 2026, for the PC: its install is made once and a profile's mods are run-time switches, so the install
    holds the lines of the mods a player may tick later; a line's id is one the game never shows with its mod off)"""
    out = on_switches()
    for n in os.environ.get('SF3_TEXT_ALSO', '').split(','):
        if n.strip(): out.setdefault(n.strip(), '1')
    return out


def kraken_slow(recs, scen):
    """monster records (76 bytes each, record 0 first) with OPT_FIX_KRAKEN_SLOW's values for the scenario's Kraken parts
    (each must be 0 and 0, as on the disc)"""
    out = bytearray(recs)
    for m in KRAKEN_SLOW[scen]:
        o = 76 * m + KRAKEN_SLOW_AT
        if out[o:o + 2] != b'\0\0': sys.exit(f'{scen} monster {m:#x}: Slow/Support {out[o:o + 2].hex()}, not 0 and 0')
        out[o:o + 2] = KRAKEN_SLOW_TO
    return bytes(out)
LAYER_ADDR, LAYER_BYTES = 0x06024620, 0x3CF0
BUFFER_BYTES = 3 * 2048                           # Complete S1's largest resident part (S1's), whole sectors
BOOT_ROWS = (0, 1, 2, 3, 0x2B)                    # S3's rows the boot, title, Gabriel's room and the attract use


def env(extra=None):
    e = dict(os.environ)
    tmp = TMP_MAIN
    os.makedirs(tmp, exist_ok=True)
    e.update(TMP=tmp, TEMP=tmp, TMPDIR=tmp)
    e.update(extra or {})
    return e


def run(cmd, log, extra=None, cwd=None):
    if dataonly.on() and len(cmd) > 2 and os.path.basename(cmd[2]) == 'relink.py':     # (data-only: no relinked scene files)
        print('data-only: no scene relink:', ' '.join(os.path.basename(c) if os.path.isabs(c) else c for c in cmd[2:]), flush=True)
        return 0
    print('running', ' '.join(os.path.basename(c) if os.path.isabs(c) else c for c in cmd), flush=True)
    r = subprocess.run(cmd, capture_output=True, text=True, env=env(extra), cwd=cwd)
    os.makedirs(os.path.dirname(log), exist_ok=True)
    open(log, 'w', encoding='utf-8').write(r.stdout + r.stderr)
    print('\n'.join((r.stdout + r.stderr).strip().splitlines()[-4:]), flush=True)
    return r.returncode


def stubs_match(a, b):
    """two layer maps name the same entry points (their stubs); the campaign block's place is the layer's own"""
    if not (os.path.exists(a) and os.path.exists(b)): return False
    f = lambda p: [ln for ln in open(p).read().splitlines() if 'BANKSYM_bank_campaign ' not in ln]
    return f(a) == f(b)


def sync_map(copy):
    """the copy's banks_map.h is the scenario's own layer map (23 Nov 2026): BANK_ACTIVE reads bank_campaign + 1, and the
    PD Standalone's layer (BANK_BOOT's code) has the campaign block 44 bytes after the S1 layer's; the other scenarios'
    maps are the S1 one. A build before any `layer` run of the scenario keeps the copy's map"""
    own = os.path.join(LAYER, 'banks_map.h')
    dst = os.path.join(copy, 'decomp', 'include', 'banks_map.h')
    if os.path.exists(own) and os.path.exists(dst) and open(own).read() != open(dst).read():
        if not stubs_match(os.path.join(BANKS, 'layer', 'banks_map.h'), own):
            sys.exit(f"{SCEN}'s layer map names entry points elsewhere than the S1 layer's: build the layers again")
        shutil.copy2(own, dst)


def fresh_new():
    """the new copy: the frozen tools, the repository's decomp/ now (and the layer's map, when there is one)"""
    for d in COPY_DIRS:
        if not os.path.exists(os.path.join(NEW, d)):
            shutil.copytree(os.path.join(REF, d), os.path.join(NEW, d), ignore=shutil.ignore_patterns('__pycache__'))
    # the module build chain at its current version (15 Nov 2026): the frozen copy's hybrid.py and relink_modules.py predated
    # DATA_AT, so a switch whose data is a DATA_AT patch (FIX_ACID_BREATH_ELEMENT, FIX_KRAKEN_SLOW) was silently left out of
    # the relinked modules. Their changes are additive (the scene tools import hybrid and keep working); the scene analysis
    # (scenes.py) stays frozen. The three files' own sibling imports are refreshed with them (classify_check, which
    # relink_modules imports; disasm and paths come from other folders); a new import of any other tools/decomp file
    # must be added here (15 Nov 2026 review). option_index.py: hybrid.py loads it by path since 4ebea8d (16 Nov 2026: a
    # copy without it stopped every scene and module build); sh_noalign.py: relink_modules imports it (23 Nov 2026)
    for f in ('hybrid.py', 'relink_modules.py', 'build_modules.py', 'classify_check.py', 'option_index.py', 'sh_noalign.py', 'parjobs.py'):
        shutil.copy2(os.path.join(ROOT, 'tools', 'decomp', f), os.path.join(NEW, 'tools', 'decomp', f))
    # (6 Dec 2026) hybrid.py's poison_pass loads tools/data/poison_res.py (OPT_POISON_ELEMENT's Poison resistance)
    os.makedirs(os.path.join(NEW, 'tools', 'data'), exist_ok=True)
    shutil.copy2(os.path.join(ROOT, 'tools', 'data', 'poison_res.py'), os.path.join(NEW, 'tools', 'data', 'poison_res.py'))
    shutil.copy2(os.path.join(ROOT, 'tools', 'data', 'rogan_curves.py'), os.path.join(NEW, 'tools', 'data', 'rogan_curves.py'))   # (rogan_pass)
    os.makedirs(os.path.join(NEW, 'data'), exist_ok=True)
    shutil.copy2(os.path.join(ROOT, 'data', 'rogan_curves.csv'), os.path.join(NEW, 'data', 'rogan_curves.csv'))
    # (9 Dec 2026) hybrid.py's start_kit and growth_pass load tools/builder/single_weapon.py and growth_randomizer.py (relink_data_passes)
    os.makedirs(os.path.join(NEW, 'tools', 'builder'), exist_ok=True)
    for f in ('single_weapon.py', 'growth_randomizer.py'):
        shutil.copy2(os.path.join(ROOT, 'tools', 'builder', f), os.path.join(NEW, 'tools', 'builder', f))
    dst = os.path.join(NEW, 'decomp')
    if os.path.exists(dst): shutil.rmtree(dst)
    shutil.copytree(os.path.join(ROOT, 'decomp'), dst, ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
    # (24 Nov 2026) the options menu's second page's words (CONFIG_PAGE) from the wording in force, which the player may have
    # edited since the committed header was made (tools/decomp/gen_config_page.py)
    sys.path.insert(0, HERE)
    import gen_config_page
    gen_config_page.write(os.path.join(dst, 'include', 'config_page_text.h'))
    import gen_save_text                                       # (2 Dec 2026) the save menu's offer to replace an original save
    gen_save_text.write(os.path.join(dst, 'include', 'save_text.h'))
    import gen_area_text      # (3 Dec 2026, CP7) the Cleave / Pierce notice's sentence, the same way
    gen_area_text.write(os.path.join(dst, 'include', 'area_text.h'))
    main_map = os.path.join(BANKS, 'layer', 'banks_map.h')    # (every layer's stubs are where it says: `layer`)
    own_map = os.path.join(LAYER, 'banks_map.h')              # the scenario's own (23 Nov 2026: the PD's layer has the
    if os.path.exists(own_map) and stubs_match(main_map, own_map):    # campaign block 44 bytes later: BANK_ACTIVE)
        shutil.copy2(own_map, os.path.join(dst, 'include', 'banks_map.h'))
    elif os.path.exists(main_map):
        shutil.copy2(main_map, os.path.join(dst, 'include', 'banks_map.h'))


AGAIN_MAX = 4      # (scenes_again) more files than this failing for another reason: none is built again (no one-off fault)


def scenes_again(cmd, out, extra, log, since, rc):
    """(15 Dec 2026, linkfix) the safety net of a scene build in the worker pool (CMD, scenes.py build [--disc D], into OUT
    with EXTRA since SINCE, its log LOG, its exit code RC): a file it wrote C for (src/NAME.c) but made no report of failed
    for another reason than the packer's refusal (which writes its report) or its C's problems (no C is written), as S2
    X1SARA23 did on 15 Dec 2026 (ld's 'overlaps section' in the pool; built fine on its own): each such file is built once
    more on its own (CMD NAME, one worker; its log again_NAME.log), and LOG says so. -> RC, 0 when every file not built is
    built now"""
    src = os.path.join(out, 'src')
    rep = lambda n: os.path.join(out, n + '.txt')
    names = sorted(os.path.basename(c)[:-2] + '.BIN' for c in glob.glob(os.path.join(src, '*.c'))
                   if os.path.getmtime(c) >= since)
    failed = [n for n in names if not (os.path.isfile(rep(n)) and os.path.getmtime(rep(n)) >= since)]
    if not failed: return rc
    text = open(log, encoding='utf-8', errors='replace').read()
    notes = []
    if len(failed) > AGAIN_MAX:
        notes.append(f'(banks_build) {len(failed)} files failed for another reason than the packer\'s refusal (no report): '
                     f'more than {AGAIN_MAX}, none is built again on its own: {", ".join(failed)}')
    else:
        built = []
        for n in failed:
            again = os.path.join(out, 'again_' + n + '.log')
            r = run(cmd + [n], again, {**extra, 'SF3_BUILD_JOBS': '1'})
            ok = not r and os.path.isfile(rep(n)) and os.path.getmtime(rep(n)) >= since
            notes.append(f'(banks_build) {n}: not built in the worker pool, for another reason than the packer\'s refusal (no '
                         f'report); built again on its own: {"built" if ok else "not built again"} ({os.path.basename(again)})')
            if ok: built.append((n, open(again, encoding='utf-8', errors='replace').read()))
        # the summary and the count of files not built, as they now stand (the builder shows the last "files built" line;
        # build() reads the last "files not built" one)
        pat = r'^(\d+) files built, (\d+) functions in C, (\d+) moved within their file, (\d+) kept original'
        last = re.findall(pat, text, re.M)
        adds = [re.findall(pat, t, re.M) for _, t in built]
        if built and last and all(adds):
            s = [int(x) + sum(int(a[-1][i]) for a in adds) for i, x in enumerate(last[-1])]
            notes.append(f'{s[0]} files built, {s[1]} functions in C, {s[2]} moved within their file, {s[3]} kept original '
                         f'(with the {len(built)} built again on {"its" if len(built) == 1 else "their"} own)')
        nb = re.findall(r'^(\d+) files not built', text, re.M)
        if built and nb:
            left = int(nb[-1]) - len(built)
            if left: notes.append(f'{left} files not built (with the {len(built)} built again on {"its" if len(built) == 1 else "their"} own)')
            elif rc and len(built) == len(failed): rc = 0
    open(log, 'a', encoding='utf-8').write(('' if text.endswith('\n') else '\n') + '\n'.join(notes) + '\n')
    print('\n'.join(notes), flush=True)
    return rc


def build(copy, what, out, opt=False, files=None):
    """WHAT's build into OUT (modules, or a disc's scene files). FILES (26 Nov 2026, `new <disc> --files`, fitcheck's
    scene check): only those scene files (NAME.BIN), each relinked as the whole disc's would be; the folder is not
    stamped (it is no complete build)"""
    clear_stamp(out)
    if opt and os.path.exists(os.path.join(copy, 'decomp', 'include', 'banks_map.h')): sync_map(copy)
    extra = {'SCENES_CACHE': CACHE}
    if opt:
        if not os.path.exists(os.path.join(copy, 'decomp', 'include', 'banks_map.h')):
            sys.exit('no banks_map.h in the copy: run the layer step (then copy) first')
        extra['HYBRID_EXTRA_CFLAGS'] = OPT_FLAGS
    if what == 'modules':
        cmd = [sys.executable, '-I', os.path.join(copy, 'tools', 'decomp', 'build_modules.py'), '--pack', '--pack-keep',
               '--out', out]
        if opt and 'standalone' in SC:               # the PD Standalone: 1ST over the PD-made originals (the image
            extra['BUILD_ORIGINALS'] = SC['standalone']['base']   # takes only 1ST from this build; relink the rest)
            cmd.append('1ST')
        rc = run(cmd, os.path.join(out, 'build.log'), extra)
        if opt and rc:                    # a module whose switch code outgrows its packed place fails here (x002, x013 with
            log = open(os.path.join(out, 'build.log'), encoding='utf-8', errors='replace').read()   # their switches): the
            # (17 Nov 2026) or whose HELPER's host the packing kept original (X012 with SCENARIO_BANKS and the Definitive
            # set until 23 Nov 2026: x012_reinforcements, host of x012_spell_ring then, carries the S2 rules; hybrid.py
            # names the helper first)
            fails = re.findall(r'^(\S+): FAILED .*(?:carries build option code|HELPER\(0x\w+\): (?:its host \w+|it) stays '
                               r'original \(kept\))', log, re.M)                                        # relink step takes
            if fails and len(fails) == len(re.findall(r'^\S+: FAILED', log, re.M)):                 # those, the packed ones
                print(f'{", ".join(fails)}: not packable with the switches (relink builds them); the others built')   # are 1ST's
                rc = 0
        if opt and not rc: stamp(out)
        return rc
    extra.update(SCENES_OUT=out, SCENES_PACK='1')
    cmd = [sys.executable, '-I', os.path.join(copy, 'tools', 'decomp', 'scenes.py'), 'build'] + \
          ([] if what == 'S3' else ['--disc', what])
    since = time.time() - 1                          # (a file's time is coarser than the clock's)
    rc = run(cmd + list(files or []), os.path.join(out, 'build.log'), extra)
    if rc: rc = scenes_again(cmd, out, extra, os.path.join(out, 'build.log'), since, rc)   # (15 Dec 2026, linkfix)
    # (8 Dec 2026, dcp10) S3 relinks like the other discs: every file that relinks, whatever the packing kept (before: only
    # the files whose packed build kept functions original, so the Definitive's S3 files carried the 68-byte block-move TAIL
    # and X1DREAM's 268 bytes of dead original code). A file the relink refuses stays the packed build. S1, S2 and PD only
    # with the switches (`--opt`: the option-off builds are the nightly's packed ones)
    if (opt or what == 'S3') and files:              # the given files relinked one by one (a failure as --all's: listed
        for f in files:                              # in its log, the packed build stays)
            run([sys.executable, '-I', os.path.join(copy, 'tools', 'decomp', 'relink.py'), f, '--disc', what],
                os.path.join(out, 'relink_' + f + '.log'), extra)
    elif opt or what == 'S3':                        # and the relinked files (relink.py --all), as the images take
        cmd = [sys.executable, '-I', os.path.join(copy, 'tools', 'decomp', 'relink.py'), '--all', '--disc', what]
        rr = run(cmd, os.path.join(out, 'relink.log'), extra)
        # (sync4b, 27 Nov 2026) files whose packed build refused because a function carrying switch code found no place
        # (scenes.py leaves their report: S1 X1BTL115 with the Synchronology's cut) are fine when the relink made them: the
        # image takes the relinked file (s1_scene_files); the packed one, which would lose the switch's code, is not written
        if rc and not rr:
            log = open(os.path.join(out, 'build.log'), encoding='utf-8', errors='replace').read()
            # (sync5, 27 Nov 2026) hybrid.py lists every refused function: "0605EB38, 0605F7C8 would stay ..." (S2 X1EV210)
            ref = sorted({m.upper() + '.BIN' for m in re.findall(r'[\\/]src[\\/](\w+)\.c: --pack-keep: [\w, ]+ would stay the '
                                                                 r"original's code but carries build option code", log)})
            nb = ([None] + list(re.finditer(r'^(\d+) files not built', log, re.M)))[-1]   # (the last: scenes_again)
            rl = re.search(rf'^{what}: \d+ fully-C files, \d+ relinked: (.*)$',
                           open(os.path.join(out, 'relink.log'), encoding='utf-8', errors='replace').read(), re.M)
            if ref and nb and int(nb.group(1)) == len(ref) and rl and set(ref) <= set(rl.group(1).split()):
                print(f'{", ".join(ref)}: not packable with the switches (relink builds them); the others built', flush=True)
                rc = 0
        rc = rr or rc
    if what == 'S3' and not rc:                      # (24 Nov 2026, O17) S3's files whose packed build keeps functions
        for n in kept_files(out):                    # original must be relinked (s3_scene()); the --all above did it
            if not os.path.isfile(os.path.join(out, 'relink', n)): print(f'{n}: kept functions original, not relinked')
    if opt and not rc and not files: stamp(out)
    return rc


def kept_files(out):
    """the X1 files (NAME.BIN) of the packed scene build in OUT whose report says a function stays the original's code
    ("kept original (no place)")"""
    return sorted(os.path.basename(t)[:-4] for t in glob.glob(os.path.join(out, 'X1*.BIN.txt'))
                  if 'kept original (no place)' in open(t, encoding='utf-8', errors='replace').read())


def s3_scene(n):
    """S3's scene file N for an image: the option-off build (Work/banks/new/S3), relinked where its packed build kept
    functions original (24 Nov 2026, O17: `new S3` relinks those, grown past their end where their C needs it)"""
    r = os.path.join(BANKS, NEWOUT, 'S3', 'relink', n)
    return r if os.path.exists(r) else os.path.join(BANKS, NEWOUT, 'S3', n)


def compare(what):
    a, b = os.path.join(BANKS, REFOUT, what), os.path.join(BANKS, NEWOUT, what)
    names = sorted(os.path.basename(p) for p in glob.glob(os.path.join(a, '*.BIN')))
    other = sorted(os.path.basename(p) for p in glob.glob(os.path.join(b, '*.BIN')))
    if names != other: print(f'file lists differ: only ref {sorted(set(names) - set(other))}, only new '
                             f'{sorted(set(other) - set(names))}')
    same = [n for n in names if os.path.exists(os.path.join(b, n)) and filecmp.cmp(os.path.join(a, n), os.path.join(b, n), False)]
    diff = [n for n in names if n not in same]
    extra = []
    if what == 'modules':
        for n in ('manifest.json',):
            if json.load(open(os.path.join(a, n))) != json.load(open(os.path.join(b, n))): extra.append(n)
    print(f'{what}: {len(same)} of {len(names)} files byte-identical' + (f'; differ: {" ".join(diff)}' if diff else '')
          + (f'; {" ".join(extra)} differs' if extra else ''))
    return 0 if not diff and not extra and names == other else 1


# ---- the layer -----------------------------------------------------------------------------------------------------
# the layer's entry points, in a fixed order: each a 12-byte stub (mov.l, jmp, nop, the address; as the modules' export
# stubs) right after the head, so the address the other builds name each by (banks_map.h) stays the same whatever the
# layer's code becomes. Append only; a retired entry point keeps its slot as a bare return (RETIRED; banks_map.h
# leaves it out)
STUBS = ['bank_reset', 'bank_scene_request', 'bank_new_game_arm', 'bank_before_save', 'bank_after_load', 'bank_fronts',
         'bank_npc_faces', 'bank_leader_face', 'bank_actor_face', 'bank_force_list'] + \
        [f'bank_{s}_{r}' for s in ('s1', 's2', 'pd') for r in ('file_load_cb', 'file_load_whole_cb', 'file_load',
                                                                'file_load_part', 'file_load_wait', 'file_load_part_wait',
                                                                'voice_play')] + \
        ['bank_s1_x008_stat_pair', 'bank_s1_x008_tex_free', 'bank_s1_x022_join', 'bank_s1_x022_obj_lit', 'bank_s1_zero',
         'bank_s1_numbering', 'bank_s1_leave_out', 'bank_s1_left_out',
         'bank_s1_complete_save',                     # 12 Nov 2026: S1's ending's COMPLETE save (link_s1)
         'bank_sound_pairs', 'bank_extra_monster', 'bank_sheet_members', 'bank_key_record',   # X007's battle reads
         'bank_cd_stall']                             # 1ST's load job while its queue is paused (the stall watch)
RETIRED = {'bank_cd_stall',                           # 12 Nov 2026: 1ST's FIX_CD_STALL does it (216 bytes freed)
           'bank_s1_complete_save'}                   # 12 Nov 2026 (evening): S1's X1DREAM calls X032 slot 9 itself again
                                                      # (the port's SF3X patch, scene API 9, which it replaced, is gone)


def layer(a):
    """banks.c compiled as the modules are (hybrid.py's flags) with the option, linked at BANK_LAYER_ADDR (its .head
    first: the magic, then the stubs), .bss written out as zeros (the file's load is the reset); banks_map.h: each entry
    point's stub, and the campaign block's address"""
    sys.path.insert(0, os.path.join(REF, 'tools', 'decomp'))
    import hybrid
    os.makedirs(LAYER, exist_ok=True)
    os.makedirs(TMP_MAIN, exist_ok=True)
    work = tempfile.mkdtemp(prefix='banklayer_', dir=TMP_MAIN)
    try:
        obj, elf, ld, so, s = (os.path.join(work, n) for n in ('banks.o', 'banks.elf', 'banks.ld', 'stubs.o', 'stubs.s'))
        flags = [f for f in hybrid.CFLAGS if f not in os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()]
        # the bank files' ids: S3's and the scenario's (1187, 1188); the PD Standalone: no S3 bank file, its own at 1187
        # (NEW_FILES' order), the layer booting into it (banks.c BANK_BOOT)
        own = FIRST_NEW + NEW_FILES.index('_BANK%d.BIN' % SC['bank'])
        # S1 and S2 (18 Nov 2026): a save with S3's version word (theirs since new_game_values) reads into their bank
        # S1 and S2 with the own title (BANKS_OWN_TITLE, 20 Nov 2026: SCENARIO_BANKS.md 13.3): the layer boots into their
        # bank too, so X002's boot scene (BANK_TITLE_SCENE, relink) is their own title
        ids = ([f'-DBANK_FILE_{SCEN}={own}', '-DBANK_BOOT=%d' % SC['bank']] if 'standalone' in SC else
               [f'-DBANK_FILE_S3={BANK_S3_ID}', f'-DBANK_FILE_{SCEN}={BANK_S1_ID}', '-DBANK_SAVES=%d' % SC['bank']]
               + (['-DBANK_BOOT=%d' % SC['bank']] if own_title() else []))
        if ALL:                                     # (the all-in-one: the root's bank files, S3's boot and saves; a save's
            ids = [f'-DBANK_FILE_{s}={ALL_BANK_FILE[b]}' for s, b in (('S3', 0), ('S1', 1), ('S2', 2))] + ['-DBANK_ALL=1']
            ids += [f for f in OPT_FLAGS.split() if f.startswith('-DOPT_SAVE_UNIFIED=')]   # bank by its word or scenario)
            ids += [f for f in OPT_FLAGS.split() if f == '-DBANK_SYNC=1']      # (the Synchronology's switches: SYNC)
            # (22 Dec 2026, wfp6: phase 5's W1 fix, sync_fast.h SYNC_W1_ON) the switch emblem built: at W1 the layer leaves X002's
            # read-ahead to the emblem's overlay (banks.c bank_transition)
            ids += [f for f in OPT_FLAGS.split() if f.startswith(('-DOPT_SYNC_EMBLEM=', '-DEMBLEM_FILE='))]
        # the switches the layer itself reads (19 Nov 2026: per-bank battle numbering, OPT_BANK_BATTLES); none else
        ids += [f for f in OPT_FLAGS.split() if f.startswith('-DOPT_BANK_BATTLES=')]
        # (15 Dec 2026, P21) the Campaign select (banks.c bank_new_game: its Scenario 2's force nibbles and 0x46F, round 52's carried
        # Scenario 1 record): the layer was built without it, so the carry of 28 Nov 2026 was in the PC's layer only
        ids += [f for f in OPT_FLAGS.split() if f.startswith('-DOPT_CAMPAIGN_SELECT=')]
        # (PWC1, 10 Dec 2026) per-scenario window colours: the switch and the scenarios' start settings (banks.h BANK_START_WIN: the System ones too, the Premium Disc's)
        ids += [f for f in OPT_FLAGS.split() if f.startswith(('-DOPT_SCENARIO_COLOURS=', '-DOPT_CFG_START_WIN_'))]
        ids += [f for f in OPT_FLAGS.split() if f.startswith('-DOPT_BANK_READ_SKIP=')]     # (2 Dec 2026) the boot's two block reads
        # (dfc1, 16 Dec 2026) Difficulty Config: the switches keep its five flag bytes 0x1FB-0x1FF shared (banks.c BANK_KEEP_TAIL)
        ids += [f for f in OPT_FLAGS.split() if f.startswith('-DOPT_DIFFICULTY_CONFIG=')]
        # (23 Nov 2026, SAVE_UNIFIED) S1 and S2 booting into their bank: the boot's game state gets the bank's own version
        # word (banks.c bank_reset), which X032's file menus take the scenario digit from (S3's X033 ran the boot's new game)
        if own_title() and 'standalone' not in SC and 'SAVE_UNIFIED' in on_switches():
            ids.append('-DBANK_BOOT_WORD=0x%X' % new_game_values()[0])
        relax = layer_relax_on()
        if dataonly.on():                           # (data-only) no compile: the layer file is zeros after its head, the map the record's
            write_cflags(LAYER, (['-mrelax'] if relax else []) + ['-DOPT_SCENARIO_BANKS=1', *ids, f'-DBANK_BUFFER_BYTES={BUFFER_BYTES}'])
            n = int(re.match(r'layer: (\d+) bytes', open(os.path.join(LAYER, 'layer.txt'), encoding='utf-8').read()).group(1))
            open(os.path.join(LAYER, '_BANKL.BIN'), 'wb').write(struct.pack('>I', 0x424E4B4C) + bytes(n - 4))
            if os.path.exists(os.path.join(NEW, 'decomp', 'include')):
                shutil.copy2(os.path.join(LAYER, 'banks_map.h'), os.path.join(NEW, 'decomp', 'include', 'banks_map.h'))
            print(f'layer: {n} bytes (data-only stand-in: the head and zeros; the map is the one recorded)')
            return
        hybrid.run([hybrid.tool('gcc'), *flags, *(['-mrelax'] if relax else []), '-DOPT_SCENARIO_BANKS=1', *ids,
                    f'-DBANK_BUFFER_BYTES={BUFFER_BYTES}',
                    '-I', os.path.join(ROOT, 'decomp', 'include'), '-c', os.path.join(ROOT, 'decomp', 's3', 'banks.c'),
                    '-o', obj])
        asm = ['\t.section .stubs,"ax"', '\t.align 2']
        for n in STUBS:
            asm += [f'\t.global _stub_{n}', f'_stub_{n}:'] + \
                   (['\trts', '\tnop', '\t.long\t0', '\t.long\t0'] if n in RETIRED else
                    ['\tmov.l\t1f,r0', '\tjmp\t@r0', '\tnop', '\t.align 2', f'1:\t.long\t_{n}'])
        open(s, 'w').write('\n'.join(asm) + '\n')
        hybrid.run([hybrid.tool('as'), '-big', '-o', so, s])
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        lds += ['SECTIONS {', f'  . = 0x{LAYER_ADDR:08X};', '  .head : { KEEP(*(.head)) }', '  .stubs : { KEEP(*(.stubs)) }',
                '  .text : { *(.text*) }', '  .rodata : { *(.rodata*) }', '  .data : { *(.data*) }',
                '  .bss : { *(.bss*) *(COMMON) }', '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w').write('\n'.join(lds) + '\n')
        if relax:                                   # the relinked modules' guards (sh_noalign): no load alignment, no
            sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp'))        # relaxing in a function with a switch table
            import sh_noalign
            sh_noalign.relax_safe(obj)
        hybrid.run([hybrid.tool('ld'), '-EB', *(['--relax'] if relax else []), '-T', ld, '-o', elf, so, obj])
        und = re.findall(r'^\s+U\s+(\S+)$', hybrid.run([hybrid.tool('nm'), elf]), re.M)
        if und: sys.exit(f'the layer names undefined symbols: {und}')
        out = os.path.join(LAYER, '_BANKL.BIN')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '--set-section-flags', '.bss=alloc,load,contents', elf, out])
        heads = hybrid.run([hybrid.tool('objdump'), '-h', elf])
        sizes = {n: int(sz, 16) for n, sz in re.findall(r'^\s*\d+\s+(\.\w+)\s+([0-9a-f]+)', heads, re.M)}
        syms = {}
        nm = hybrid.run([hybrid.tool('nm'), '-n', elf])
        open(os.path.join(LAYER, 'layer.map'), 'w', encoding='utf-8').write(nm)
        m = re.search(r'^[0-9a-f]+ ([0-9a-f]+) [bBdD] _bank_campaign$', hybrid.run([hybrid.tool('nm'), '-S', elf]), re.M)
        campaign = int(m.group(1), 16) if m else 0
        for ln in nm.splitlines():
            p = ln.split()
            if len(p) == 3 and p[1] in 'TDBR' and p[2].startswith('_'): syms[p[2][1:]] = int(p[0], 16)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    data = open(out, 'rb').read()
    if struct.unpack_from('>I', data, 0)[0] != 0x424E4B4C: sys.exit('the layer does not start with its magic')
    if len(data) > LAYER_BYTES: sys.exit(f'the layer is {len(data)} bytes: more than its {LAYER_BYTES}')
    if syms.get('stub_' + STUBS[0]) != LAYER_ADDR + 8: sys.exit('the stubs are not right after the head')
    with open(os.path.join(LAYER, 'banks_map.h'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('/* written by tools/decomp/banks_build.py layer: the scenario layer\'s entry points (their stubs, at fixed '
                'places after its head) and its state (banks.h) */\n')
        for n in STUBS:
            if n not in RETIRED: f.write(f'#define BANKSYM_{n} 0x{syms["stub_" + n]:08X}\n')
        f.write(f'#define BANKSYM_bank_campaign 0x{syms["bank_campaign"]:08X}\n')
    main_map = os.path.join(BANKS, 'layer', 'banks_map.h')
    # the entry points (the stubs) must be where the main map says; the campaign block's place is the layer's own (no
    # other build names it: the PD Standalone's layer, with BANK_BOOT's code, has it elsewhere): the main map stays
    stubs_of = lambda p: [ln for ln in open(p).read().splitlines() if 'BANKSYM_bank_campaign ' not in ln]
    if LAYER != os.path.dirname(main_map) and (not os.path.exists(main_map) or
                                               stubs_of(main_map) != stubs_of(os.path.join(LAYER, 'banks_map.h'))):
        sys.exit(f'{SCEN}\'s layer names its entry points elsewhere than {main_map}: build the S1 layer first (the '
                 'other builds name them by one map)')
    if os.path.exists(os.path.join(NEW, 'decomp', 'include')):      # (the scenario's own map, whatever its campaign block's place)
        shutil.copy2(os.path.join(LAYER, 'banks_map.h'), os.path.join(NEW, 'decomp', 'include', 'banks_map.h'))
    code = sum(v for k, v in sizes.items() if k != '.bss')
    rep = (f'layer: {len(data)} bytes at {LAYER_ADDR:08X}-{LAYER_ADDR + len(data):08X} (of {LAYER_BYTES}): '
           + ', '.join(f'{k} {v}' for k, v in sizes.items()) + f'; code and constants {code}, state {sizes.get(".bss", 0)}'
           + f' (the buffer {BUFFER_BYTES}, the campaign block {campaign})')
    open(os.path.join(LAYER, 'layer.txt'), 'w', encoding='utf-8', newline='\n').write(rep + '\n')
    write_cflags(LAYER, (['-mrelax'] if relax else []) + ['-DOPT_SCENARIO_BANKS=1', *ids, f'-DBANK_BUFFER_BYTES={BUFFER_BYTES}'])
    print(rep)


# ---- the modules linked normally, with the option ------------------------------------------------------------------
def relax_on():
    """the relink relaxes (relink_modules.RELAX): unless BANKS_RELAX=0"""
    return os.environ.get('BANKS_RELAX', '1') != '0'


def layer_relax_on():
    """the layer relaxes too (23 Nov 2026): BANKS_RELAX=0 links it unrelaxed (as the relinked modules); BANKS_LAYER_RELAX=0
    for the layer alone"""
    return relax_on() and os.environ.get('BANKS_LAYER_RELAX', '1') != '0'


def ext_room(m):
    """a relink manifest entry's extension bytes (relink_modules.EXT, when its code needed it), 0 without"""
    return m['ext'][1] - m['ext'][0] if m.get('ext') else 0


def relax_line():
    """the image report's line on the relinked modules' relaxation (their manifest)"""
    man = json.load(open(os.path.join(BANKS, OPT_OUT, 'relinked', 'manifest.json')))
    rel = [m for m in man if m.get('relaxed')]
    if not rel: return 'the relinked modules: linked unrelaxed'
    return (f'the relinked modules: {len(rel)} of {len(man)} linked relaxed (-mrelax, --relax), '
            f'{sum(m["unrelaxed"] for m in rel) - sum(m["hi"] - m["lo"] + ext_room(m) - m["free"] - sum(e - s for s, e in m["islands"]) for m in rel):,} '
            'bytes of code fewer than unrelaxed')


# (26 Nov 2026, SF3PC's request 23) words outside the relinked code that relink_modules lists in a manifest entry's
# `middle` (a word naming the middle of a C function: a stale call it can't fix) but that are data the original reads as
# such, not addresses: they stay as they are (as the relink leaves them), and the manifest names them `data_words`
# with their reader instead. Each checked against the original's code: no call, jump or pointer reaches them
DATA_WORDS = {
    ('1ST', 0x0600AC64): "sgl_atan2's halfword table at 0x0600A7A4 (entries 608, 609: 0x0602, 0x0604, the arctangent's "
                         "steps), read by `*(s16 *)(0x0600A7A4 + q)` (1st_sgl2.c); not 1ST's 0x06020604",
    ('X013', 0x06086D14): "x013_weapon_table's bytes at 0x06086D04 (5 a row; row 3: 0, 6, 8, 12, 16), read a byte at a "
                          "time (x013.c export 9, 0x06081A54); not X013's 0x06080C10",
}


def data_words(man):
    """MAN (relink_modules' manifest entries) with DATA_WORDS moved from `middle` to `data_words` [address, word, reader]"""
    for m in man:
        mid = m.get('middle') or []
        dw = [[a, v, DATA_WORDS[(m['module'], a)]] for a, v in mid if (m['module'], a) in DATA_WORDS]
        if dw:
            m['middle'] = [[a, v] for a, v in mid if (m['module'], a) not in DATA_WORDS]
            m['data_words'] = dw
    return man


def dataonly_modules(packed, out, names=None):
    """(data-only) PACKED's stand-in modules copied to OUT as the relinked ones: each with the link map the layout record
    holds (OUT/<M>.BIN.map, unpacked there already) and the record's manifest.json; the modules NAMES (default: every one with a
    map in OUT) -> how many"""
    os.makedirs(out, exist_ok=True)
    names = names or sorted(f[:-8] for f in os.listdir(out) if f.endswith('.BIN.map'))
    if not names: sys.exit(f'data-only: the layout record has no module maps for {out}')
    for m in names:
        src = os.path.join(packed, m + '.BIN')
        if not os.path.isfile(src): sys.exit(f'data-only: {src} is missing')
        shutil.copyfile(src, os.path.join(out, m + '.BIN'))
    return len(names)


def relink(a):
    """the 34 modules linked normally (tools/decomp/relink_modules.py, as Work/decomp_build/S3/modules_relinked) from the
    new copy's C with the option, following the option-off packed build (Work/banks/new/modules: the same functions);
    the packed build can't take X002's hooks (x002_load, x002_new_game ... outgrow their slots) -> new_opt/relinked"""
    os.environ['HYBRID_EXTRA_CFLAGS'] = OPT_FLAGS
    if 'standalone' in SC:                           # the PD Standalone: over the PD-made originals (the same functions
        os.environ['BUILD_ORIGINALS'] = SC['standalone']['base']   # as the packed build's report: the same C)
        x2 = open(os.path.join(WORK, SCEN, 'X002.BIN'), 'rb').read()   # and X002's start scenes, the PD's own
        sv = {k: struct.unpack_from('>I', x2, at - 0x0602A000)[0] for k, at in SC['standalone']['scenes'].items()}
        if not all(0 < v < 64 for v in sv.values()): sys.exit(f'{SCEN} X002: unexpected start scenes {sv}')
        os.environ['HYBRID_EXTRA_CFLAGS'] += ''.join(f' -D{k}={v}' for k, v in sorted(sv.items()))
        print(f'{SCEN} X002 start scenes: {sv}')
    elif SC.get('title') and own_title():            # S1, S2 (BANKS_OWN_TITLE): X002 boots to their own title, the boot
        base, at = SC['title']                       # scene of their disc's X002 (2: X1OPMOV), the layer booting into
        x2 = open(os.path.join(WORK, SCEN, 'X002.BIN'), 'rb').read()      # their bank (BANK_BOOT). Their new game
        t = struct.unpack_from('>I', x2, at - base)[0]                    # stays X002's 0x2B entry 4, which the bank's
        if not 0 < t < 64: sys.exit(f'{SCEN} X002: unexpected boot scene {t}')   # portal turns into theirs (`banks`)
        os.environ['HYBRID_EXTRA_CFLAGS'] += f' -DBANK_TITLE_SCENE={t}'
        print(f'{SCEN} X002 boot scene: {t}')
    sync_map(NEW)
    if dataonly.on():                                # (data-only) the packed stand-ins as the relinked modules, the record's maps
        if spell_slots_ext(): sys.exit('data-only: OPT_SPELL_SLOTS needs 1ST relinked (its reservation is code in the packed 1ST)')
        out = os.path.join(BANKS, OPT_OUT, 'relinked')
        clear_stamp(out)
        n = dataonly_modules(os.path.join(BANKS, NEWOUT, 'modules'), out)
        # the start kit yes, growth NO (SF3PC's request, 9 Dec 2026): the PC installer applies the Growth Randomizer's rows itself
        # (tools/installer/profdata.py calls growth_randomizer.apply_to_module on the install's X033/X031/X046), so this output must
        # come without them (a second pass would draw the curves from curves already drawn); the packed stand-ins are the originals
        sys.path.insert(0, os.path.join(NEW, 'tools', 'decomp'))
        relink_data_passes(out, os.path.join(BANKS, NEWOUT, 'modules'), growth=False)
        poison_modules(out)
        rogan_modules(out)
        stamp(out)
        write_cflags(out, os.environ['HYBRID_EXTRA_CFLAGS'].split())
        print(f'{n} relinked, 0 not: [] (data-only stand-ins)')
        return
    sys.path.insert(0, os.path.join(NEW, 'tools', 'decomp'))
    import relink_modules, build_modules
    packed = os.path.join(BANKS, NEWOUT, 'modules')
    relink_modules.PACKED = packed
    # linker relaxation (23 Nov 2026, relink_modules.RELAX; the user, round 22: "minor timing differences are acceptable
    # and fall within parity"): on in these switch-on builds; BANKS_RELAX=0 links them unrelaxed (a bisect)
    relink_modules.RELAX = relax_on()
    print(f'linker relaxation: {"on" if relink_modules.RELAX else "off (BANKS_RELAX=0)"}')
    ms = relink_modules.mods(packed)
    # X003: the items' text (`banks`, ITEM_TEXT_AT) is a hole in the layout (relink_modules.HOLE): 0x6A0 bytes at
    # 0x0603A604 (0x620 at 0x0603A684 until 27 Nov 2026) the code goes around, as it goes around the island at 0x0603ACA4 (16 Nov 2026: with FIRST_PERSON the
    # original's order ended the code at 0x0603A6E0, past 0x0603A684, and `banks` stopped; 25 Nov 2026 (O73): the text
    # once ended the code, so the 692 free bytes after the island at 0x0603ACA4 (to the region's end 0x0603AF7C) were
    # lost, and the item-text work of 24 Nov had X003 about 420 bytes over)
    # X002: the items' rows (`banks`, ITEM_ROWS_N x 24 bytes) end its region, so its code ends before them (16 Nov 2026:
    # with EXTENDED_SPECIALS and the block's id x002_main grew and the original's order ended the code at 0x0602D1E8,
    # past the rows' 0x0602D1DC; a layout that fitted before is the same)
    # X011, X021, X026: the spells' icon table (`banks`, icon_tables: 300 bytes) ends each region (banks.h
    # BANK_X026_SPELL_ICONS), so their code ends before it (26 Nov 2026: with RESERVES_ALWAYS and the Definitive set
    # X026's layout_fit filled its region to 0x0607D5E4 and `banks` stopped; the fit check, which runs no `banks`, passed)
    x3 = ms['X003']
    relink_modules.ROOM = ({} if 'standalone' in SC else      # (no S1 code goes into the PD Standalone's X007/X013,
                           {'X007': S1_X007_ROOM + BATTLE_END - BATTLE_ADDR, 'X013': S1_X013_ROOM, 'X014': S2_X014_ROOM,   # no items' text)
                            'X002': 24 * ITEM_ROWS_N, 'X008': S1_PARTS_N * 52,       # (X008: S1's field sprite parts, S1_PARTS;
                            **{m: 300 for m in ICON_TABLES}})     # 12 Dec 2026, DOOR_B's code ran past them and `banks` stopped)
    relink_modules.HOLE = {} if 'standalone' in SC else {'X003': (ITEM_TEXT_AT, item_text_hole())}
    # OPT_SPELL_SLOTS (5 Dec 2026, decomp/include/spell_slots.h): the record's extension (the spell slots 5-7 of the 60
    # characters) is RAM reserved in 1ST's relinked room, SS_EXT_AT for SS_EXT_BYTES: kept out of 1ST's layout and zero-filled
    # (a third element). The packed 1ST has code there, so 1ST must relink (checked below)
    ss_ext = first_hole()                            # (16 Dec 2026, snow6: with the snow ground's table below it, first_hole)
    if ss_ext: relink_modules.HOLE['1ST'] = ss_ext
    out = os.path.join(BANKS, OPT_OUT, 'relinked')
    clear_stamp(out)
    # the PINs from a scan of this copy's C over this packed build (its own, beside the relinked modules: S3's
    # Work/decomp_build/S3/modules_relinked/scan.json follows another packed build), scanned again when older (scan_pins)
    pins = relink_modules.scan_pins(out)
    for f in glob.glob(os.path.join(out, '*.BIN*')): os.remove(f)      # (a module that fails below keeps no older build)
    # (1ST too since 24 Nov 2026: its pins keep their addresses, a jump where its C doesn't fit there; OPEN_ISSUES O17)
    man, bad = relink_modules.relink_all(sorted(build_modules.MODULES), out, pins)
    if ss_ext and '1ST' in bad:
        sys.exit(f'OPT_SPELL_SLOTS / SNOW_GROUND: 1ST did not relink, so the reservation at {ss_ext[0]:08X} is code in the packed 1ST')
    json.dump(data_words(man), open(os.path.join(out, 'manifest.json'), 'w'), indent=0)
    relink_data_passes(out, build_modules.originals())    # (Single Weapon's start kit, Growth Randomizer: hybrid.build's passes, in its order)
    poison_modules(out)                              # (OPT_POISON_ELEMENT: the class rows' and monster records' Poison resistance)
    rogan_modules(out)                               # (OPT_ROGAN_JOINS: Rogan's growth curves)
    stamp(out)
    write_cflags(out, os.environ['HYBRID_EXTRA_CFLAGS'].split())     # (with the start scenes: the build record)
    print(f'{len(man)} relinked, {len(bad)} not: {sorted(bad)}')
    if 'standalone' in SC:                           # the PD's own engine modules (17 Nov 2026: decomp/pd X026, X044,
        sys.path.insert(0, HERE)                     # X032 over the PD's own files, pd_base.py own), which the image
        import pd_base                               # takes in place of S3's relinked ones: their screens and saves
        pd_base.own(list(pd_base.OWN), os.path.join(BANKS, OPT_OUT, 'pd_own'),   # are the PD's
                    includes=[os.path.join(NEW, 'decomp', 'include')], c_dir=os.path.join(NEW, 'decomp', 'pd'))
        poison_modules(os.path.join(BANKS, OPT_OUT, 'pd_own'))      # (the PD's own X044 holds class rows: 0x2AC8)
        write_cflags(os.path.join(BANKS, OPT_OUT, 'pd_own'), os.environ['HYBRID_EXTRA_CFLAGS'].split())


# ---- the disc's plan -----------------------------------------------------------------------------------------------
def s3_files():
    """S3's root directory: [(id, name)] (ids 2-1185), from the player's original disc (S3JP; the translated image has
    the same names and ids, checked 12 Nov 2026)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib, iso
    return [(f['dirindex'], f['name']) for f in iso.Iso(x5lib.DISCS[x5lib.original('S3')]).walk()]


def base_cue(which):
    """the S3 image a Complete image is built on: 'original' (the default since 12 Nov 2026), the original disc S3JP
    (x5lib.original); 'translated', the fan translation's image x5lib.DISCS['S3']. (12 Nov 2026: images on S3JP, s1p
    and s2h, stopped at their first scene change: the original's text banks, 0xB5xx to 0xFFD0 bytes, overwrote GFS's
    directory table in work RAM-L; the table now goes to the RAM cartridge for such a disc: text_room,
    SCENARIO_BANKS.md 13.11)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    # (16 Nov 2026: x5lib.cue for both, so an image given in SF3_DISCS by its .cue is found whatever its tracks' names)
    return x5lib.cue(x5lib.DISCS['S3']) if which == 'translated' else x5lib.cue(x5lib.original('S3'))


def base_bin(which):
    """the S3 base's data track (what its files' sizes and bytes are read from). (9 Dec 2026) With the translation's Patches folder
    linked and an original S3 disc, x5lib.DISCS['S3'] is the folder of the disc's English files (tools/disc/patch_view.py): the base
    for text is that folder, the disc itself stays the base image (base_cue: its audio tracks, its layout)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    if which != 'translated' and x5lib.is_folder(x5lib.DISCS['S3']) and not x5lib.is_folder(x5lib.DISCS[x5lib.original('S3')]):
        return x5lib.DISCS['S3']
    return x5lib.DISCS['S3'] if which == 'translated' else x5lib.DISCS[x5lib.original('S3')]


def english_base(replace, tag='S3', rep=None):
    """(9 Dec 2026) the base image is the original disc; when the translation's Patches folder is linked, x5lib.DISCS[tag] is the folder of
    the disc's English files: the files the translation changes (patch_view.patched_files) join REPLACE (the build's own files stay),
    so the image holds the English text banks and modules the translated image would have given"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import x5lib, patch_view
    v = x5lib.DISCS.get(tag)
    if not (v and x5lib.is_folder(v) and not x5lib.is_folder(x5lib.DISCS[x5lib.original(tag)])): return 0
    ov = {n: p for n, p in patch_view.patched_files(v).items() if n not in replace}
    replace.update(ov)
    if rep is not None: rep.append(f"{tag}: {len(ov)} English files from the translation's Patches folder added to the original base ({v})")
    return len(ov)


def jp_font_banks(rep, tag, base, *maps):
    """(10 Dec 2026, jf1; tools/builder/jpfont.py) the Japanese English text font (the item text-font, setting japanese_english: the builder
    makes the player's JP block as a file named by SF3_JP_FONT): every English text bank among the MAPS ({disc file name: path}, changed in
    place) gets its base font block replaced, the same size (the shapes and, in the block's first u16 of each glyph, the widths the engine
    reads from the bank at *0x00200000), written to this scenario's own folder. The first map also gets the text banks of BASE (the build's base
    image: a track or a folder; None: not read) it doesn't replace, so a base that already holds the English banks is covered like one the
    Patches folder fills. Nothing without SF3_JP_FONT: the image is as without the item"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
    import jpfont
    block = jpfont.load_block()
    if block is None: return 0
    out = os.path.join(BANKS, 'jpfont_' + tag.lower())
    total = 0
    for i, m in enumerate(maps):
        n, lines = jpfont.apply_to_files(m, os.path.join(out, 'm%d' % i), block, base if i == 0 else None)
        total += n
        rep += lines
    return total


def item_text_banks(files, base):
    """the text step (tools/text/item_text.py, 24 Nov 2026: WEAPON_TEXT's descriptions, the element icon block with it
    or RESISTANCE_ICONS) on the image's port banks among FILES -> ({name: path}, [report lines]); nothing without the
    switches. The banks come out laid out tight, so text_room's place follows them"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import item_text
    spec = item_text.switch_spec([f'{k}={v}' for k, v in text_switches().items()])
    if not spec: return {}, []
    limit = item_text.place_limit(files, DIR_RAML - TEXT_AT, DIR_HIGH - TEXT_AT)   # (the table's place kept)
    return item_text.banks_files(files, spec, base_cue(base), os.path.join(BANKS, 'itemtext_' + SCEN.lower()),
                                 limit=limit)


def leaders_speak_banks(files):
    """Leaders Speak (LEADERS_SPEAK, 25 Nov 2026; tools/text/leaders_speak.py): the scenario's own hero's silent lines in the
    conversations the heroes share filled from the other scenarios' versions, in the port's banks among FILES (after the
    item text step) -> ({name: path}, [report lines]); nothing without the switch. Each bank stays within the directory
    table's place as the item text step keeps it (item_text.place_limit: work RAM-L's 0xB400 when every bank fits it,
    else 0xB800); a fill that would pass it is left out and reported"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import leaders_speak
    if leaders_speak.SWITCH not in on_switches(): return {}, []
    if not any(r['scenario'] == SCEN and r['status'] == 'fill' for r in leaders_speak.table()):
        return {}, [f'Leaders Speak: no line of {SCEN} to fill']
    import item_text
    limit = item_text.place_limit(files, DIR_RAML - TEXT_AT, DIR_HIGH - TEXT_AT)
    return leaders_speak.banks(SCEN, on_switches(), files, os.path.join(BANKS, 'leaders_' + SCEN.lower()), limit=limit)


def sync_lines_banks(files):
    """(28 Nov 2026, sync7; tools/text/sync_lines.py) the lines the Synchronology's scenes show that the scenario's own bank
    lacks (S2's X1SAR_W: the guards' and Synbios's party's lines of S1's version of the Imperial district meeting), appended
    to the port's banks among FILES after the other text steps -> ({name: path}, [report lines]); only in a Synchronology
    build, with Leaders Speak or without, within the directory table's place as they keep it"""
    if not SYNC: return {}, []
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import sync_lines, item_text
    if not any(r['scenario'] == SCEN for r in sync_lines.table()): return {}, []
    limit = item_text.place_limit(files, DIR_RAML - TEXT_AT, DIR_HIGH - TEXT_AT)
    return sync_lines.banks(SCEN, files, os.path.join(BANKS, 'synclines_' + SCEN.lower()), limit=limit)


def place_names_banks(files):
    """(16 Dec 2026, pn1; the owner's answer PN 1 "A": tools/text/place_names.py) the scenario's own place names at 0x20A + row
    (X003's code 23: the location banner, the debug Scn's place) in the port's text banks among FILES, from the port's bank
    data's place block (the translated discs' S1 0x593 + row, S2 0x1E5 + row; the block place_block gives the file menu),
    after the other text steps (EXTENDED_SPELLS' names from 0x2D1 are in by then: S2's rows 199-205 are left out with it) and
    before the S2 bookcase's bank is made from one of them -> ({name: path}, [report lines]). Each bank stays within the
    directory table's place as those steps keep it (item_text.place_limit), so text_room's place is the same as without
    the step. No engine code; S3's own banks keep S3's text"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import place_names, item_text
    j, ids, bd, offs = port()
    limit = item_text.place_limit(files, DIR_RAML - TEXT_AT, DIR_HIGH - TEXT_AT)
    own = place_names.own_rows(j['banks'][str(SC['bank'])]['rows'], ids)
    taken = place_names.shared_targets(open(os.path.join(PORT, 'report.txt'), encoding='utf-8').read())
    return place_names.banks(SCEN, files, place_names.block_names(bd, offs['places']), os.path.join(BANKS, 'places_' + SCEN.lower()),
                             ext='EXTENDED_SPELLS' in on_switches(), limit=limit, own=own, taken=taken)


def map_anims(files):
    """(FIX_MAP_ANIMS, 28 Nov 2026; tools/port/mpd_anims.py widen_anims) the scenario's map files among FILES with their texture
    animation table in 32-bit words, the form S3's X006 reads (the ports keep S1's and S2's 16-bit one, so no ported map
    animated: the fountain of Central Saraband stood still) -> ({name: path}, [report lines]); nothing without the switch,
    for S3 or for the Premium Disc (their maps are S3's already)"""
    if 'FIX_MAP_ANIMS' not in on_switches() or SCEN not in ('S1', 'S2'): return {}, []
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'port'))
    import mpd_anims
    out_dir = os.path.join(BANKS, 'mapanims_' + SCEN.lower())
    os.makedirs(out_dir, exist_ok=True)
    res, n, runs = {}, 0, 0
    for name in sorted(files):
        if not name.upper().endswith('.MPD'): continue
        n += 1
        d = open(files[name], 'rb').read()
        new, changed = mpd_anims.widen_anims(d)
        if not changed: continue
        p = os.path.join(out_dir, name)
        open(p, 'wb').write(new)
        res[name] = p
    return res, [f'Map animations (FIX_MAP_ANIMS): {SCEN}: the texture animation table in 32-bit words in {len(res)} of {n} map files']


TEXT_AT, DIR_RAML, DIR_CART = 0x00200000, 0x0020B400, 0x22400000   # banks.h BANK_DIR_RAML, BANK_DIR_CART
DIR_HIGH = 0x0020B800                                                 # banks.h BANK_DIR_RAML with BANK_DIR_HIGH (17 Nov 2026)
DIR_END = 0x00210000                                                  # the sprite sheet's load (X002); the table ends there
X5_HEADS = (TEXT_AT + 0x30, TEXT_AT + 0x24)                           # an X5 file's first word (x5lib.X5: S3's, S1's)
# the 1ST builds for the table's other places (banks.h): the step, its folder under OPT_OUT, its flag
DIR_1ST = {'cart1st': ('modules_cart', '-DBANK_DIR_ON_CART=1'), 'high1st': ('modules_high', '-DBANK_DIR_HIGH=1')}


def dir_entries(at):
    """the directory table's entries from AT (banks.h BANK_DIR_ENTRIES: on the cartridge as from DIR_RAML)"""
    return (DIR_END - (DIR_RAML if at == DIR_CART else at)) // 12


def text_tight(add, rep):
    """the port's text banks that end past DIR_RAML laid out tight (17 Nov 2026, x5lib.compact: the context table ends at
    its last used context; every string decodes the same) into BANKS/text_tight_<scenario> (its own folder: text_<scenario>
    holds the project's added lines, tools/text/added_lines.py, which may be the input here): {name: path}"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    out = os.path.join(BANKS, 'text_tight_' + SCEN.lower())
    if os.path.isdir(out): shutil.rmtree(out)
    tight = {}
    for n, p in sorted(add.items()):
        if not (n[:1] == '_' and n[2:3] == 'T') or TEXT_AT + os.path.getsize(p) <= DIR_RAML: continue
        d = open(p, 'rb').read()
        if struct.unpack('>I', d[:4])[0] != TEXT_AT + 0x30: continue          # (layout S2 only)
        c, kept = x5lib.compact(d, n)
        os.makedirs(out, exist_ok=True)
        tight[n] = os.path.join(out, n)
        open(tight[n], 'wb').write(c)
        rep.append(f'{n}: laid out tight (x5lib.compact: the context table to its last used context, {kept} of 256 '
                   f'entries), {len(d):,} -> {len(c):,} bytes, ends at 0x{TEXT_AT + len(c):08X}; every string decodes the same')
    return tight


def text_room(which, add, limit=DIR_RAML):
    """whether GFS's directory table fits in work RAM-L after the disc's text banks, every one ending by LIMIT (the
    table's place: DIR_RAML, or DIR_HIGH): (True or False, the largest bank's size,
    its name). Text banks are the only files loaded into 0x00200000-0x0020FFFF (banks.h): S3's X5 files on the base
    disc (every one counted, also those whose places the scenario's files take) and the added text files (the port's
    banks: port_scenes.py KIND 'T', `_<scenario>T...`, with an X5 header; two of S2's CHP files start with the same
    word). The translation's banks end by 0xB35C, the originals' reach 0xFFD0
    (12 Nov 2026: no 19 KB elsewhere in RAM is free in every state, SCENARIO_BANKS.md 13.11): the table then goes to
    the RAM cartridge"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import iso
    sizes = [(f['size'], f['name']) for f in iso.Iso(base_bin(which)).walk() if f['name'].startswith('X5')]
    for n, p in add.items():
        if not (n.startswith('X5') or (n[:1] == '_' and n[2:3] == 'T')): continue
        with open(p, 'rb') as f:
            head = f.read(4)
        if len(head) < 4 or struct.unpack('>I', head)[0] not in X5_HEADS: sys.exit(f'{n}: a text file without an X5 header')
        sizes.append((os.path.getsize(p), n))
    size, name = max(sizes)
    return TEXT_AT + size <= limit, size, name


def revised_soundtrack(bank, x2=None):
    """Revised Soundtrack (REVISED_SOUNDTRACK, 28 Nov 2026; tools/music/revised_soundtrack.py): the CSV's revised battle songs put in
    this scenario's BANK (its rows' music and fronts, in place) or, with X2 (S3's X002.BIN), in S3's own scene and front tables ->
    report lines; nothing without the switch. A table that isn't what the CSV was made for stops the build"""
    if 'REVISED_SOUNDTRACK' not in on_switches(): return []
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'music'))
    import revised_soundtrack as rs
    try:
        return rs.apply_s3(x2) if x2 is not None else rs.apply_bank(SCEN, bank)
    except rs.Refused as e:
        sys.exit(f'Revised Soundtrack: {e}')


def s3_rows():
    x2 = open(os.path.join(WORK, 'S3', 'X002.BIN'), 'rb').read()
    return [struct.unpack_from('>8h', x2, 0x0602F7D0 - 0x0602A000 + 16 * k) for k in range(169)]


def port():
    """the scenario's port's numbers: scenes.json, the bank data, its file ids -> names"""
    j = json.load(open(os.path.join(PORT, 'scenes.json'), encoding='utf-8'))
    names = {int(i): n for i, n in re.findall(r'^file (\d+) (\S+) \d+', open(os.path.join(PORT, 'report.txt'),
                                                                                encoding='utf-8').read(), re.M)}
    bd = open(os.path.join(PORT, 'mod', SC['bd']), 'rb').read()
    if bd[:4] != b'SF3B' or struct.unpack_from('>I', bd, 4)[0] != 11: sys.exit('the port\'s bank data is not version 11')
    offs = dict(zip('face npc lead act scen models mfiles shops ng places'.split(), struct.unpack_from('>10I', bd, 40)))
    return j, names, bd, offs


def plan():
    """{name: id} of every file of the Complete disc past S3's own and in the places of S3's files it reuses (S3's
    own rows' scene files, for S2 also their text files and sprite sheets: SC['reuse']; with files the switches add,
    SC['reuse_more'] too);
    the reused S3 ids; the port's file names"""
    s3 = dict(s3_files())
    rows = s3_rows()
    j, names, bd, offs = port()
    # (16 Nov 2026) a build whose switches add files (the Bestiary's, the specials block) gives the scenario's files the
    # places of reuse_more's kinds too, after the others, so the directory keeps room: S1 the X5 text places (66 of S3's
    # 67 own-row text banks; X5KANSHO kept, REUSE_MORE_NEVER). A build whose switches add no file keeps its layout
    more = [k for k in SC.get('reuse_more', ()) if k not in SC['reuse']] if added_files() else []
    # (the all-in-one, BANKS_ALL) the scenario's directory fits the table after S2's tight text bank (DIR_HIGH): S1's files
    # take S3's text and sprite-sheet places too, as S2's always do
    more += [k for k in SC.get('reuse_all', ()) if ALL and k not in SC['reuse'] and k not in more]
    kinds = list(SC['reuse']) + more
    keep = {rows[r][1] for r in BOOT_ROWS}                    # the boot's scene files
    for r in BOOT_ROWS: keep |= {rows[r][k] for k in kinds}
    s1_s3 = {v for v in j['file_maps'][SCEN] if v < FIRST_NEW}   # S3 files the scenario's map shares
    reuse = []
    never = {i for i, n in s3.items() if n in ('X5SAMPLE.BIN', 'X5SHOP_T.BIN')}   # (the sample and debug shop texts)
    never_more = never | {i for i, n in s3.items() if n in REUSE_MORE_NEVER}
    for k in kinds:                                               # the row's X1 (1), X5 (3), sprite sheet (7)
        reuse += sorted({r[k] for r in rows if 0 < r[k] < FIRST_NEW} - keep - s1_s3 - set(reuse)
                        - (never_more if k in more else never))
    for i in reuse:
        if not (s3[i].startswith(('X1', 'X5')) or (s3[i][:1] == 'X' and s3[i].endswith('.CHR'))):
            sys.exit(f'{i} {s3[i]}: not a scene, text or sprite-sheet file')
    s1 = [n for i, n in sorted(names.items()) if n != SC['bd']]
    s1 = sorted(s1, key=lambda n: (not n.startswith('_SS'), n))   # the scene files into S3's scene files' places
    s1 += end_files()                                             # S1's ending clips (FILM_END_S1) after the port's files
    s1 += sorted(art_pass.model_names(SCEN))                      # (the art pass) the kept looks' model files
    ids = {n: FIRST_NEW + k for k, n in enumerate(NEW_FILES)}
    nxt = FIRST_NEW + len(NEW_FILES)
    # the specials block and the monster bank at their one ids (SPBK_ID, MBANK_ID: the switch-on builds name them)
    fixed = {n: i for n, i, on in ((SPBK, SPBK_ID, spbk_on()), (MBANK, MBANK_ID, wide_on()), (BPREP, BPREP_ID, bprep_on()), (BSKIP, BSKIP_ID, bskip_on()), (CART, CART_ID, cart_on()), (EMBLEM, EMBLEM_ID, emblem_on()), (ITEMS, ITEMS_ID, items_on())) if on}
    fixed.update({n: FILM_ID + k for k, (n, _, _) in enumerate(film_extras())})     # the films past the first (films.py)
    if len(set(fixed.values())) != len(fixed): sys.exit(f'{SCEN}: two added files at one id: {fixed}')
    for n, i in fixed.items():
        if nxt > i: sys.exit(f'{SCEN}: {len(NEW_FILES)} files after S3\'s run past {n}\'s id {i}')
        ids[n] = i
    for k, n in enumerate(s1):
        if k < len(reuse): ids[n] = reuse[k]
        else:
            while nxt in fixed.values(): nxt += 1
            ids[n] = nxt; nxt += 1
    if fixed and nxt <= max(fixed.values()):
        sys.exit(f'{SCEN}: the port\'s files end at {nxt - 1}, before the id {max(fixed.values())} of '
                 f'{", ".join(fixed)}: the directory would have a hole')
    if bestiary_on(): ids[BESTIARY_FILE[SCEN]] = nxt; nxt += 1     # after every other file: the switch moves no id
    if s2_book_on():                                              # (FIX_S2_BOOKCASE: after those too)
        for n in S2_BOOK_FILES: ids[n] = nxt; nxt += 1
    return ids, reuse, s1, nxt


# ---- the HQ Bestiary (switch HQ_BESTIARY, docs/BESTIARY.md; 16 Nov 2026) --------------------------------------------
# Definitive S2's own Bestiary: the overlay with S2's chapters (tools/data/bestiary.py --scenario S2, then
# tools/decomp/bestiary_build.py with the relinked modules' places) as a file of its own after the port's, which its bank
# swaps in for file 0x1C7 (X004.BIN, S3's carrier), and S2's HQ map (the port's copy) with the bookcase's back showing
# books. Definitive S1 the same (16 Nov 2026, the user: S3's bookcase in S1's HQ at the same cells): its HQ map is the
# port's HONJIN.MPD with S3's bookcase put in from the S3 disc (bestiary.py s1_hq_map), whose cells X008 opens the
# Bestiary for from behind (hq_bestiary.h HQB_CELL_TYPE: S1's talk tables have no bookcase entry). The PD has no HQ
# (the user's design call): nothing is built for it
BESTIARY_FILE = {'S1': '_S1X004.BIN', 'S2': '_S2X004.BIN'}
BESTIARY_HQ = {'S1': 'HONJIN.MPD', 'S2': 'S2HONJ.MPD'}


def bestiary_on():
    return 'HQ_BESTIARY' in on_switches() and SCEN in BESTIARY_FILE


def hq_port_map(j, names):
    """the port's file name of the scenario's HQ map (BESTIARY_HQ: HONJIN.MPD, S2HONJ.MPD)"""
    hq = BESTIARY_HQ[SCEN]
    rows_ = list(csv.DictReader(open(os.path.join(WORK, 'data', SCEN, 'scenes.csv'), encoding='utf-8')))
    src = {int(r['mpd'], 16) for r in rows_ if r['mpd_name'] == hq}
    if len(src) != 1: sys.exit(f'{SCEN}: {hq} is not one file of its scene table ({src})')
    port_id = j['file_maps'][SCEN][src.pop()]
    if port_id < FIRST_NEW or port_id not in names: sys.exit(f'{SCEN}: {hq} is not a port file of its own ({port_id})')
    return names[port_id]


def bestiary_files(j, names, rep):
    """the scenario's Bestiary file (OUT_BANKS/<BESTIARY_FILE>) and its HQ map: {port file name: the patched map}"""
    out = os.path.join(OUT_BANKS, 'bestiary')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    hq = BESTIARY_HQ[SCEN]
    mpd = hq_port_map(j, names)
    data = os.path.join(ROOT, 'tools', 'data', 'bestiary.py')
    ex = {'HYBRID_EXTRA_CFLAGS': ' '.join(f for f in OPT_FLAGS.split() if 'SCENARIO_BANKS' not in f)}
    for cmd, log in (([data, '--scenario', SCEN, '--out', out], 'data.log'),
                     ([data, 'mpd', '--scenario', SCEN, '--src', os.path.join(PORT, 'mod', mpd), '--out', out], 'mpd.log'),
                     ([os.path.join(ROOT, 'tools', 'decomp', 'bestiary_build.py'), '--data', os.path.join(out, 'bestiary_data.bin'),
                       '--out', out, '--modules', os.path.join(BANKS, OPT_OUT, 'relinked')], 'overlay.log')):
        if run([sys.executable, '-I'] + cmd, os.path.join(out, log), ex, cwd=ROOT): sys.exit(f'the Bestiary: {os.path.join(out, log)}')
    shutil.copyfile(os.path.join(out, 'X004.BIN'), os.path.join(OUT_BANKS, BESTIARY_FILE[SCEN]))
    rep.append(f'HQ_BESTIARY: {BESTIARY_FILE[SCEN]} ({open(os.path.join(out, "bestiary.txt"), encoding="utf-8").read().strip()}), '
               f'swapped for X004.BIN; {mpd} ({hq}) with ' + ('S3\'s bookcase put in, its back showing books '
               '(bestiary/mpd.log)' if SCEN == 'S1' else 'the bookcase\'s back showing books'))
    return {mpd: os.path.join(out, hq)}


# ---- the Scenario 1 HQ bookcase (switch S1_HQ_BOOKCASE; 24 Nov 2026) ---------------------------------------------------
# S3's bookcase in S1's HQ where S2 and S3 have it (bestiary.py s1_hq_map with bestiary False: S3's model and textures in
# place of the two crates, its back and the two cells as S3 and S1 have them). With HQ_BESTIARY the Bestiary's own map
# (above) has the bookcase already. Catalog scenario-1-hq-bookcase
def hq_bookcase_on():
    return SCEN == 'S1' and 'S1_HQ_BOOKCASE' in on_switches() and not bestiary_on()


# ---- the Scenario 1 Town Guide (switch S1_TOWN_GUIDE; 12 Dec 2026, the owner) -------------------------------------------
# The engine's guide (X008 x008_guide_task: the button GS +0x10E names the scene's next place, an arrow points at it) reads
# the scene file's places table (header word 0x0605E060: 12-byte rows {s32 message, s16 flag (-1 always), s16 event map id
# (-1: the point x, z), s16 x, s16 z}, -1 ends). Every S1 scene's table is empty; data/s1_town_guide.csv gives the towns'
# places (the port banks' shared field names 0x960 Headquarters, 0x961 Church, 0x962 Weapon Shop, 0x963 Item Shop) at the
# point in front of each door: the town entry the interior's way back out leads to (tools: the lead's derivation from
# Work/data/S1 warps.csv, shop_calls.csv, actors.csv and the scenes' entry lists). The table is appended to the scene
# file (4-byte aligned) and the header word pointed at it; the file stays within GUIDE_FILE_MAX, the size of S2's
# largest town file on the same engine (X1SAR_W5, 25,112 bytes), so the load reaches no memory an S2 town's doesn't
GUIDE_CSV = os.path.join(ROOT, 'data', 's1_town_guide.csv')
GUIDE_FILE_MAX = 25112


def guide_rows():
    """{original X1 name: [(message, x, z)]} from data/s1_town_guide.csv"""
    out = {}
    for r in csv.DictReader(open(GUIDE_CSV, encoding='utf-8')):
        out.setdefault(r['file'], []).append((int(r['message'], 16), int(r['x']), int(r['z'])))
    return out


def guide_append(d, rows, name):
    """the scene file d (bytearray) with its places table appended and header word 0x60 pointed at it"""
    at = struct.unpack_from('>I', d, 0x60)[0] - 0x0605E000
    if not 0 <= at < len(d) - 3 or struct.unpack_from('>i', d, at)[0] != -1:
        sys.exit(f'S1_TOWN_GUIDE {name}: header word 0x60 is not an empty places table ({at + 0x0605E000:08X})')
    d = bytearray(d) + bytes(-len(d) % 4)
    top = 0x0605E000 + len(d)
    for m, x, z in rows:
        d += struct.pack('>ihhhh', m, -1, -1, x, z)
    d += struct.pack('>i', -1)
    if len(d) > GUIDE_FILE_MAX:
        sys.exit(f'S1_TOWN_GUIDE {name}: {len(d)} bytes with the places, above {GUIDE_FILE_MAX}')
    struct.pack_into('>I', d, 0x60, top)
    return d


def hq_bookcase_files(j, names, rep):
    """S1's HQ map with S3's bookcase alone: {port file name: the map}"""
    out = os.path.join(OUT_BANKS, 'hq_bookcase')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    mpd = hq_port_map(j, names)
    cmd = [os.path.join(ROOT, 'tools', 'data', 'bestiary.py'), 'mpd', '--scenario', SCEN, '--plain', '--src',
           os.path.join(PORT, 'mod', mpd), '--out', out]
    if run([sys.executable, '-I'] + cmd, os.path.join(out, 'mpd.log'), cwd=ROOT): sys.exit(f'the HQ bookcase: {os.path.join(out, "mpd.log")}')
    rep.append(f'S1_HQ_BOOKCASE: {mpd} ({BESTIARY_HQ[SCEN]}) with S3\'s bookcase put in (hq_bookcase/mpd.log)')
    return {mpd: os.path.join(out, BESTIARY_HQ[SCEN])}


# ---- Scenario 2's HQ bookcase (switch FIX_S2_BOOKCASE, 6 Dec 2026, bks2; decomp/include/options.h, docs/ENGINE_NOTES.md
# "Scenario 2's HQ bookcase") ---------------------------------------------------------------------------------------------
# S2's records handlers (its HQ scenes' C: decomp/s2/scenes, bank_s2_file_load) load S2's file 0x2EA (X5JINMEI, the records'
# text) to the text bank's place and 0x176 (X025) to 0x06078000, then call X025's export 0. The bank maps 0x2EA to the
# port's field bank of X5JINMEI (made for S2's Gabriel, title and ending scenes: S3's shared strings to the family start, S2's
# dialogue after; S2's records are not in it) and 0x176 to the engine's X025 (S3's table, S3's message bases): the tabs,
# labels and records showed item names and descriptions. With the switch, from the player's S2 disc at build time:
#   _S2X025.BIN  the image's X025 with S2's 137 rows at S3's table (0x06078C24; its characters in the unified roster's
#                ids, port_scenes.py's charmap) and -1 rows to the 198th (the copy stops there: x025.c), and S2's NPC
#                portrait offsets at FACE_OFFS2 (0x0607A5C4; S2's own at 0x0607A2BC, 256 words; the rest -1);
#   _2TBOOK.BIN  the port's bank as the text steps leave it, 0x425-0x728 (S3's X025 messages) blank, then S2's records'
#                strings at S3's X025 ids (S2's 0x47C-0x481 at 0x425-0x42A, its text / list / title / details at S3's
#                bases + S2's own n), their name codes for the unified roster (charmap.name_codes, as the port's
#                dialogue); with BOOKCASE_SECTIONS the tabs' message (0x426) one character a line (x025_section_labels
#                draws a line a tab: S2's own sections keep its own digits). Made after the text steps (`image`,
#                all_dirs: s2_book_text), so the item text step never reads the records as item descriptions;
#   _S2F64J.DAT  S2's FACE64J.DAT (its NPC portraits, file 0x8C).
# The bank maps S2's 0x2EA to _2TBOOK.BIN and 0x176 to _S2X025.BIN (only the records' handlers load them: the rows keep the
# port's bank) and swaps S3's FACE64J.DAT (0xD1, which only X025 reads) for _S2F64J.DAT. Catalog s2-bookcase-fix
S2_BOOK_X025, S2_BOOK_TEXT, S2_BOOK_FACE = '_S2X025.BIN', '_2TBOOK.BIN', '_S2F64J.DAT'
S2_BOOK_FILES = [S2_BOOK_X025, S2_BOOK_TEXT, S2_BOOK_FACE]
S2_BOOK_SRC_TEXT, S2_BOOK_SRC_X025 = 0x2EA, 0x176             # S2's ids of X5JINMEI.BIN and X025.BIN
S2_BOOK_TABLE, S2_BOOK_ROWS = 0x06078BFC, 137                 # S2's X025: its table (0x88 its last row: x025 0x0607813E)
S3_BOOK_TABLE, S3_BOOK_ROWS = 0x06078C24, 198                 # the engine's X025 (x025.c SRC)
S2_BOOK_FACES, S3_BOOK_FACES = (0x0607A2BC, 256), (0x0607A5C4, 300)   # FACE_OFFS2: S2's, the engine's (words)
# S2's X025 messages -> the engine's (x025.c E_*): (S2's first, the engine's first, how many); the details' n is S2's own
S2_BOOK_MSGS = ((0x47C, 0x425, 6), (0x482, 0x42B, 0x500 - 0x482), (0x500, 0x4E6, 0x53A - 0x500), (0x53A, 0x535, 0x5B8 - 0x53A),
                (0x5B8, 0x5F0, 0x5FF - 0x5B8), (0x5FF, 0x64E, 0x640 - 0x5FF), (0x640, 0x6AD, None))
S3_BOOK_MSGS = (0x425, 0x729)                                 # the engine's X025 messages (0x6AD + 0x7B, S3's last)


def s2_book_on():
    return SCEN == 'S2' and 'FIX_S2_BOOKCASE' in on_switches()


def s2_book_charmap():
    """port_scenes.py's S2 charmap ({S2 id: the unified roster's}) and the names banks (S2's, S3's X5JINMEI) as charmap.names"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'port')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import port_scenes, charmap, x5lib
    src = port_scenes.SOURCES['S2']
    nb, nbase = src.get('names_bank', ('X5JINMEI.BIN', charmap.NAME_BASE))
    s2 = x5lib.X5(disc_file('S2', nb), nb)
    s3 = x5lib.X5(disc_file('S3', 'X5JINMEI.BIN'), 'X5JINMEI.BIN')
    return src['charmap'], charmap.names(s2, nbase), charmap.names(s3)


def s2_book_files(ids, rep):
    """_S2X025.BIN and _S2F64J.DAT into OUT_BANKS (above); the swap (S3's FACE64J.DAT, the face file's id)"""
    x25 = disc_file('S2', 'X025.BIN')
    if (struct.unpack_from('>I', x25, 0x148)[0], struct.unpack_from('>H', x25, 0x13E)[0]) != (S2_BOOK_TABLE, S2_BOOK_ROWS - 1) \
            or S2_BOOK_FACES[0] not in [struct.unpack_from('>I', x25, o)[0] for o in range(0xA00, 0xC00, 4)]:
        sys.exit('FIX_S2_BOOKCASE: the S2 disc\'s X025.BIN is not the one this step reads (its table 0x06078BFC, 137 rows, '
                 'FACE_OFFS2 0x0607A2BC)')
    cmap, n2, n3 = s2_book_charmap()
    rows, moved = [], set()
    at = S2_BOOK_TABLE - 0x06078000
    for k in range(S2_BOOK_ROWS):
        r = list(struct.unpack_from('>8h', x25, at + 16 * k))
        if r[0] != 0x7FFF:
            chars = ([0] if not r[0] & 0x1000 else []) + ([4] if r[4] != -1 and r[4] & 0x1000 else [])
            for f in chars:
                c = r[f] & 0xFFF
                d = cmap.get(c, c)
                if c >= 60 or n2[c] != n3[d]:
                    sys.exit(f'FIX_S2_BOOKCASE: row {k}\'s character {c:#x} is not one of the unified roster')
                if d != c: r[f] = (r[f] & 0x1000) | d; moved.add(f'{c:#x}->{d:#x}')
        rows.append(struct.pack('>8h', *r))
    if 'BOOKCASE_SECTIONS' in on_switches(): rows = s2_book_sections(rows, rep)
    tab = b''.join(rows) + b'\xFF' * 16 * (S3_BOOK_ROWS - len(rows))
    m = bytearray(open(module_of('X025.BIN'), 'rb').read())
    s3x25 = open(os.path.join(WORK, 'S3', 'X025.BIN'), 'rb').read()
    fo, fn = S3_BOOK_FACES[0] - 0x06078000, S3_BOOK_FACES[1]
    if m[fo:fo + 4 * fn] != s3x25[fo:fo + 4 * fn]: sys.exit('FIX_S2_BOOKCASE: X025\'s build has no FACE_OFFS2 at 0x0607A5C4')
    if S3_BOOK_TABLE + 16 * S3_BOOK_ROWS > 0x06079884: sys.exit('FIX_S2_BOOKCASE: the table passes X025\'s TOP')
    t3 = S3_BOOK_TABLE - 0x06078000
    m[t3:t3 + len(tab)] = tab
    f64 = disc_file('S2', 'FACE64J.DAT')
    faces = [struct.unpack_from('>I', x25, S2_BOOK_FACES[0] - 0x06078000 + 4 * k)[0] for k in range(S2_BOOK_FACES[1])]
    used = sorted({struct.unpack_from('>H', r)[0] & 0xFFF for r in rows if struct.unpack_from('>H', r)[0] & 0x1000}
                  - {0xFFF})                         # (the NPC portraits the rows name: S2's own 0x7A-0xFA)
    bad = [k for k in used if k >= len(faces) or faces[k] == 0xFFFFFFFF or faces[k] + 0x2000 > len(f64)]
    if bad: sys.exit(f'FIX_S2_BOOKCASE: S2\'s NPC portraits {bad[:6]} are not in its FACE64J.DAT ({len(f64)} bytes)')
    faces += [0xFFFFFFFF] * (fn - len(faces))
    m[fo:fo + 4 * fn] = b''.join(struct.pack('>I', o) for o in faces)
    open(os.path.join(OUT_BANKS, S2_BOOK_X025), 'wb').write(m)
    open(os.path.join(OUT_BANKS, S2_BOOK_FACE), 'wb').write(f64)
    shown = sum(1 for r in rows if struct.unpack_from('>h', r)[0] != 0x7FFF)
    rep.append(f'FIX_S2_BOOKCASE: {S2_BOOK_X025} (file {ids[S2_BOOK_X025]}): the engine\'s X025 with S2\'s {S2_BOOK_ROWS} rows '
               f'({shown} records, {S2_BOOK_ROWS - shown} section rows; characters {", ".join(sorted(moved)) or "as they are"}) '
               f'and {S3_BOOK_ROWS - len(rows)} -1 rows at {S3_BOOK_TABLE:08X}, S2\'s {S2_BOOK_FACES[1]} NPC portrait offsets at '
               f'{S3_BOOK_FACES[0]:08X}; {S2_BOOK_FACE} (file {ids[S2_BOOK_FACE]}): S2\'s FACE64J.DAT ({len(f64)} bytes)')


# With BOOKCASE_SECTIONS (the owner's BK10 1B, round 95): S2's records in the owner's 11 sections, each at the place of the same
# person's S3 record in data/bookcase_sections.csv; data/bookcase_sections_s2.csv names each S2 record (its first row in S2's
# table, its rows) and that S3 record (its first row; '-' none). A record with no S3 match, or whose match is left out, goes to
# the end of Others (the owner's 8th section).
S2_BOOK_SECTIONS_CSV = os.path.join(ROOT, 'data', 'bookcase_sections_s2.csv')
S2_BOOK_OTHERS = 7


def s2_book_sections(rows, rep):
    """S2's table rows (packed, the roster's ids already) -> the same rows in the owner's sections (above)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
    import bookcase_sections
    place = {}
    for pos, (sec, first, n, name) in enumerate(bookcase_sections.order()):
        place[first] = (sec, pos, name)
    nsec = 1 + max(s for s, _, _ in place.values() if s is not None)
    por = [struct.unpack_from('>h', r)[0] for r in rows]
    marks = [k for k, p in enumerate(por) if p == 0x7FFF]
    if not marks or marks[0] != 0: sys.exit(f'FIX_S2_BOOKCASE: S2\'s table does not start with a section row ({marks[:3]})')
    with open(S2_BOOK_SECTIONS_CSV, encoding='utf-8', newline='') as f:
        recs = [(int(r['s2_row']), int(r['rows']), r['record'], r['s3_row'].strip()) for r in csv.DictReader(f)]
    seen, keyed, others = set(), [], []
    for first, n, name, m in recs:
        rs = range(first, first + n)
        if first + n > len(rows) or any(por[i] != por[first] or por[i] == 0x7FFF for i in rs) \
                or (first > 0 and por[first - 1] == por[first]) or (first + n < len(rows) and por[first + n] == por[first]):
            sys.exit(f'FIX_S2_BOOKCASE: {S2_BOOK_SECTIONS_CSV}: {name}\'s rows {first}-{first + n - 1} are not one record of S2\'s table')
        if seen & set(rs): sys.exit(f'FIX_S2_BOOKCASE: {S2_BOOK_SECTIONS_CSV}: {name}\'s rows placed twice')
        seen |= set(rs)
        if m != '-' and int(m) not in place:
            sys.exit(f'FIX_S2_BOOKCASE: {S2_BOOK_SECTIONS_CSV}: {name}\'s S3 row {m} starts no record of data/bookcase_sections.csv')
        sec, pos, _ = place[int(m)] if m != '-' else (None, None, None)
        if sec is None:
            sec, pos = S2_BOOK_OTHERS, len(place) + first; others.append(name)
        keyed.append(((sec, pos, first), rs))
    missing = [k for k, p in enumerate(por) if p != 0x7FFF and k not in seen]
    if missing: sys.exit(f'FIX_S2_BOOKCASE: {S2_BOOK_SECTIONS_CSV} places no record at S2\'s rows {missing[:8]}')
    keyed.sort()
    out, count = [], []
    for s in range(nsec):
        out.append(rows[marks[0]])
        here = [rs for (sec, _, _), rs in keyed if sec == s]
        out += [rows[i] for rs in here for i in rs]
        count.append(len(here))
    if len(out) > S3_BOOK_ROWS: sys.exit(f'FIX_S2_BOOKCASE: {len(out)} rows in the sections, past the engine\'s {S3_BOOK_ROWS}')
    rep.append(f'FIX_S2_BOOKCASE with BOOKCASE_SECTIONS: S2\'s {len(recs)} records in the owner\'s {nsec} sections '
               f'({", ".join(map(str, count))} records), each at its S3 match\'s place; with no place (Others\' end): '
               f'{", ".join(others) or "none"}')
    return out


def s2_book_map(fm, ids, names, s3, rep):
    """the bank's file map (S2's ids -> the port's numbering, `banks`' map_runs) with S2's 0x2EA and 0x176 naming the bookcase's
    text bank and X025 (map_runs takes a name as its id on the disc)"""
    fm = list(fm)
    want = (names.get(fm[S2_BOOK_SRC_TEXT]), fm[S2_BOOK_SRC_X025])
    if not (want[0] or '').startswith('_2T') or want[1] != s3['X025.BIN']:
        sys.exit(f'FIX_S2_BOOKCASE: the port maps S2\'s 0x2EA to {want[0]} and 0x176 to {want[1]}: not its text bank and the '
                 f'engine\'s X025 ({s3["X025.BIN"]})')
    fm[S2_BOOK_SRC_TEXT], fm[S2_BOOK_SRC_X025] = S2_BOOK_TEXT, S2_BOOK_X025
    rep.append(f'FIX_S2_BOOKCASE: the map: S2\'s 0x2EA -> {S2_BOOK_TEXT} (file {ids[S2_BOOK_TEXT]}; the rows keep {want[0]}), '
               f'0x176 -> {S2_BOOK_X025} (file {ids[S2_BOOK_X025]})')
    return fm


def s2_book_text(files, rep):
    """the bookcase's text bank (above) from the port's bank among FILES as the text steps leave it -> {S2_BOOK_TEXT: path};
    within the directory table's place as those steps keep it (item_text.place_limit): past it, 0x3A6-0x424 (the items'
    descriptions 0-126, which S3's own HQ bank has blank too) are blanked as well; still past it, the build stops"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'port')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib, x5port, charmap, item_text
    j, names, _, _ = port()
    src = names[j['file_maps']['S2'][S2_BOOK_SRC_TEXT]]
    base = open(files[src], 'rb').read()
    t = x5lib.X5(base, src)
    s2 = x5lib.X5(disc_file('S2', 'X5JINMEI.BIN'), 'X5JINMEI.BIN')
    cmap, n2, n3 = s2_book_charmap()
    if len(t.strings) < S3_BOOK_MSGS[1] or len(s2.strings) <= 0x640:
        sys.exit(f'FIX_S2_BOOKCASE: {src} ({len(t.strings)} strings) or S2\'s X5JINMEI.BIN ({len(s2.strings)}) is short')
    limit = item_text.place_limit(files, DIR_RAML - TEXT_AT, DIR_HIGH - TEXT_AT)
    st = [list(x) for x in t.strings]
    org = [t] * len(st)
    for k in range(*S3_BOOK_MSGS): st[k], org[k] = [0], None
    names_ = 0
    for a, d, n in S2_BOOK_MSGS:
        for i in range(n if n is not None else len(s2.strings) - a):
            if d + i >= S3_BOOK_MSGS[1]: sys.exit(f'FIX_S2_BOOKCASE: S2\'s message {a + i:#x} past the engine\'s X025 messages')
            st[d + i], c = charmap.name_codes(list(s2.strings[a + i]), n2, n3, cmap)
            org[d + i] = s2
            names_ += c
    if 'BOOKCASE_SECTIONS' in on_switches():        # (BK10 1B: the owner's sections, so their tab labels: shared_lines' bc_sections,
        import shared_lines                         #  put where the bank has the original's digits, as in S3's banks)
        st, put, _ = shared_lines.put(st, ['bc_sections'])
        if put != ['bc_sections']: sys.exit(f'FIX_S2_BOOKCASE: the tab labels (bc_sections) not put at 0x426 (S2\'s 0x47D)')
        org[0x426] = None
    blank = ''
    for left in (False, True):
        if left:
            for k in range(0x3A6, S3_BOOK_MSGS[0]): st[k], org[k] = [0], None
            blank = '; 0x3A6-0x424 blanked too (the bank passed 0x%X bytes)' % limit
        s_, kanji = x5port.merge_kanji(st, org)
        out, _ = x5lib.compact(x5lib.encode(s_, t.font_base, kanji, check=False), S2_BOOK_TEXT)
        if len(out) <= limit: break
    if len(out) > limit: sys.exit(f'FIX_S2_BOOKCASE: {S2_BOOK_TEXT} is {len(out)} bytes, past the text bank\'s place (0x{limit:X})')
    strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
    if [strip(s) for s in x5lib.X5(out, S2_BOOK_TEXT).strings] != [strip(s) for s in s_]:
        sys.exit(f'FIX_S2_BOOKCASE: {S2_BOOK_TEXT} does not decode as written')
    d_ = os.path.join(BANKS, 's2book')
    os.makedirs(d_, exist_ok=True)
    p = os.path.join(d_, S2_BOOK_TEXT)
    open(p, 'wb').write(out)
    rep.append(f'FIX_S2_BOOKCASE: {S2_BOOK_TEXT}: {src} as the text steps leave it ({len(base):,} bytes) with S2\'s records\' '
               f'{sum(n or len(s2.strings) - a for a, _, n in S2_BOOK_MSGS)} messages at the engine\'s X025 ids ({names_} name '
               f'codes for the unified roster' + ('; the tabs a line each (BOOKCASE_SECTIONS)' if 'BOOKCASE_SECTIONS' in
                                                   on_switches() else '') + f'): {len(out):,} bytes (within 0x{limit:X}){blank}')
    return {S2_BOOK_TEXT: p}


def spbk_file(ids, rep):
    """the specials block (EXTENDED_SPECIALS: docs/EXTENDED_SPECIALS.md 3.5, 3.6) -> OUT_BANKS/_SPBK.BIN:
    tools/data/specials_block.py from the merged tables, the names from the player's discs (--names discs); the image
    puts it at SPBK_ID, the id the switch-on builds load (-DSPEC_BLOCK_FILE). Without the switch an older one is removed"""
    out = os.path.join(OUT_BANKS, SPBK)
    if not spbk_on():
        if os.path.exists(out): os.remove(out)
        return
    if ids.get(SPBK) != SPBK_ID or f'-DSPEC_BLOCK_FILE={SPBK_ID}' not in OPT_FLAGS.split():
        sys.exit(f'the specials block: file {ids.get(SPBK)}, the flags {[f for f in OPT_FLAGS.split() if "SPEC_BLOCK" in f]}: '
                 f'not {SPBK_ID}')
    log = os.path.join(OUT_BANKS, 'spbk.log')
    # the names from the player's discs: the builder's (SF3_DISCS) passed on as --disc, so the tool reads only those
    given = json.loads(os.environ.get('SF3_DISCS') or '{}')
    discs = [f'--disc={t}={p}' for t, p in sorted(given.items()) if p]
    step = on_switches().get('SPECIALS_CART', '0')         # the cartridge steps (OPT_SPECIALS_CART 1-3): a larger block
    ram = on_switches().get('SPECIALS_RAM', '0')            # the 16-named RAM blocks (OPT_SPECIALS_RAM 1-2)
    table = ['--table'] if on_switches().get('SPECIALS_TABLE', '0') != '0' else []     # the full weapon table reserved
    if run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'data', 'specials_block.py'), out, '--names', 'discs', '--step', step,
            '--ram', ram] + table + discs,
           log, cwd=ROOT) or not os.path.isfile(out):
        sys.exit(f'the specials block was not written: {log}')
    shown = [ln.strip() for ln in open(log, encoding='utf-8').read().splitlines()
             if ln.startswith(('version', '  0x', '  character'))]
    rep.append(f'EXTENDED_SPECIALS: {SPBK} at file {SPBK_ID} (-DSPEC_BLOCK_FILE), {os.path.getsize(out)} bytes: ' + '; '.join(shown))
    if step != '0':
        rep.append(f'EXTENDED_SPECIALS step {step}: the specials block is loaded to the RAM CARTRIDGE (0x22410000): the image needs it')


def bprep_build(scen, out, rep):
    """tools/decomp/bprep_build.py for scenario SCEN's picture into OUT (the build's switches, the relinked engine's 1ST
    for its pins, the player's S1 disc from SF3_DISCS) -> the file's path. Without OPT_SCENARIO_BANKS (banks.h's layer
    symbols are not linked into the overlay), but with BPREP_BANK_ITEMS: the scenarios' own items (ids 300-317) are in
    these builds' depot lists (step 4's storage bar, as X026's withdraw)"""
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    ex = {'HYBRID_EXTRA_CFLAGS': ' '.join([f for f in OPT_FLAGS.split() if 'SCENARIO_BANKS' not in f] + ['-DBPREP_BANK_ITEMS=1'])}
    if run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'bprep_build.py'), '--scenario', scen, '--out', out,
            '--modules', os.path.dirname(module_of('1ST.BIN')) if 'standalone' in SC else os.path.join(BANKS, OPT_OUT, 'relinked')],
           os.path.join(out, 'bprep.log'), ex, cwd=ROOT):
        sys.exit(f'the battle preparation screen: {os.path.join(out, "bprep.log")}')
    rep.append(f'BATTLE_PREP ({scen}): {BPREP} at file {bprep_id(scen)} (-DBPREP_FILE): '
               + '; '.join(open(os.path.join(out, 'bprep.txt'), encoding='utf-8').read().split('\n')).strip('; '))
    return os.path.join(out, BPREP)


def bprep_file(ids, rep):
    """the battle preparation screen (BATTLE_PREP: decomp/include/battle_prep.h) -> OUT_BANKS/_BPREP.BIN, the overlay and
    the scenario's picture; the image puts it at BPREP_ID, which the switch-on builds load (-DBPREP_FILE). Without the
    switch an older one is removed"""
    out = os.path.join(OUT_BANKS, BPREP)
    if not bprep_on():
        if os.path.exists(out): os.remove(out)
        return
    if ids.get(BPREP) != bprep_id() or f'-DBPREP_FILE={bprep_id()}' not in OPT_FLAGS.split():
        sys.exit(f'the battle preparation screen: file {ids.get(BPREP)}, the flags '
                 f'{[f for f in OPT_FLAGS.split() if "BPREP" in f]}: not {bprep_id()}')
    shutil.copyfile(bprep_build(SCEN, os.path.join(OUT_BANKS, 'bprep'), rep), out)


def bskip_build(scen, out, rep):
    """tools/decomp/bskip_build.py into OUT (the build's switches, the relinked engine's 1ST for its pins) -> the file's path"""
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    ex = {'HYBRID_EXTRA_CFLAGS': ' '.join(f for f in OPT_FLAGS.split() if 'SCENARIO_BANKS' not in f)}
    if run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'bskip_build.py'), '--scenario', scen, '--out', out,
            '--modules', os.path.dirname(module_of('1ST.BIN')) if 'standalone' in SC else os.path.join(BANKS, OPT_OUT, 'relinked')],
           os.path.join(out, 'bskip.log'), ex, cwd=ROOT):
        sys.exit(f'Battle Skip: {os.path.join(out, "bskip.log")}')
    rep.append(f'MENU_BATTLE_SKIP ({scen}): {BSKIP} at file {bskip_id(scen)} (-DBSKIP_FILE): '
               + '; '.join(open(os.path.join(out, 'bskip.txt'), encoding='utf-8').read().split('\n')).strip('; '))
    return os.path.join(out, BSKIP)


def bskip_file(ids, rep):
    """Battle Skip (MENU_BATTLE_SKIP: decomp/include/battle_skip.h) -> OUT_BANKS/_BSKIP.BIN, the overlay; the image puts it at BSKIP_ID,
    which the switch-on builds load (-DBSKIP_FILE). Without the switch an older one is removed"""
    out = os.path.join(OUT_BANKS, BSKIP)
    if not bskip_on():
        if os.path.exists(out): os.remove(out)
        return
    if ids.get(BSKIP) != bskip_id() or f'-DBSKIP_FILE={bskip_id()}' not in OPT_FLAGS.split():
        sys.exit(f'Battle Skip: file {ids.get(BSKIP)}, the flags '
                 f'{[f for f in OPT_FLAGS.split() if "BSKIP" in f]}: not {bskip_id()}')
    shutil.copyfile(bskip_build(SCEN, os.path.join(OUT_BANKS, 'bskip'), rep), out)


def cart_build(scen, out, rep):
    """tools/decomp/cart_build.py into OUT (the build's switches, the relinked engine's 1ST for its pins) -> the file's path"""
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    ex = {'HYBRID_EXTRA_CFLAGS': ' '.join(f for f in OPT_FLAGS.split() if 'SCENARIO_BANKS' not in f)}
    sp = []
    if 'EXTENDED_SPELLS' in on_switches():           # the Extended Spells' rows ride in the file after the code (docs/EXTENDED_SPELLS.md phase 3)
        spl = os.path.join(out, 'spells.bin')
        if run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'data', 'spells_block.py'), spl], os.path.join(out, 'spells.log'), None, cwd=ROOT):
            sys.exit(f"the Extended Spells' block: {os.path.join(out, 'spells.log')}")
        sp = ['--spells', spl] + (['--spell-icons', os.path.join(out, 'spells.pics')] if os.path.isfile(os.path.join(out, 'spells.pics')) else [])
    if run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'cart_build.py'), '--out', out,
            '--modules', os.path.dirname(module_of('1ST.BIN')) if 'standalone' in SC else os.path.join(BANKS, OPT_OUT, 'relinked')] + sp,
           os.path.join(out, 'cart.log'), ex, cwd=ROOT):
        sys.exit(f'the cartridge code block: {os.path.join(out, "cart.log")}')
    rep.append(f'CART_CODE ({scen}): {CART} at file {cart_id(scen)} (-DCART_CODE_FILE): '
               + '; '.join(open(os.path.join(out, 'cart.txt'), encoding='utf-8').read().split('\n')).strip('; ')
               + ': x002_main loads it into the RAM CARTRIDGE (0x22424000): the image needs it')
    return os.path.join(out, CART)


def cart_file(ids, rep):
    """the cartridge code block (OPT_CART_CODE: decomp/include/cart_map.h) -> OUT_BANKS/_CART.BIN; the image puts it at CART_ID,
    which the switch-on builds load (-DCART_CODE_FILE). Without the switch an older one is removed"""
    out = os.path.join(OUT_BANKS, CART)
    if not cart_on():
        if os.path.exists(out): os.remove(out)
        return
    if ids.get(CART) != cart_id() or f'-DCART_CODE_FILE={cart_id()}' not in OPT_FLAGS.split():
        sys.exit(f'the cartridge code block: file {ids.get(CART)}, the flags '
                 f'{[f for f in OPT_FLAGS.split() if "CART_CODE_FILE" in f]}: not {cart_id()}')
    shutil.copyfile(cart_build(SCEN, os.path.join(OUT_BANKS, 'cart'), rep), out)


def emblem_build(scen, out, rep, root=False):
    """tools/decomp/emblem_build.py into OUT (the build's switches, the relinked engine's 1ST for its pins, the player's discs
    from SF3_DISCS) -> the file's path. Without OPT_SCENARIO_BANKS (the overlay names no layer symbol). EMBLEM_PC=1 in the
    environment (SF3PC's installer) also writes OUT/emblem_4x.bin, the PC's large pictures (never on the disc), for the
    ROOT's build only (BANKS/emblem_s3, which the image keeps in every directory)"""
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    ex = {'HYBRID_EXTRA_CFLAGS': ' '.join(f for f in OPT_FLAGS.split() if 'SCENARIO_BANKS' not in f),
          'EMBLEM_PC': os.environ.get('EMBLEM_PC', '') if root else ''}
    if run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'emblem_build.py'), '--out', out,
            '--modules', os.path.join(BANKS, OPT_OUT, 'relinked')], os.path.join(out, 'emblem.log'), ex, cwd=ROOT):
        sys.exit(f'the switch emblem: {os.path.join(out, "emblem.log")}')
    rep.append(f'SYNC_EMBLEM and the chapters ({scen}): {EMBLEM} at file {EMBLEM_ID} (-DEMBLEM_FILE): '
               + '; '.join(open(os.path.join(out, 'emblem.txt'), encoding='utf-8').read().split('\n')).strip('; '))
    return os.path.join(out, EMBLEM)


def emblem_file(ids, rep):
    """the switch emblem (OPT_SYNC_EMBLEM: decomp/include/sync_emblem.h) and the Synchronology's chapter screens
    (decomp/include/sync_chapters.h, 16 Dec 2026) -> OUT_BANKS/_EMBLEM.BIN; the image puts it at EMBLEM_ID (the root's copy in
    every directory), which the Synchronology's builds load (-DEMBLEM_FILE). Without the Synchronology an older one is
    removed"""
    out = os.path.join(OUT_BANKS, EMBLEM)
    if not emblem_on():
        if os.path.exists(out): os.remove(out)
        return
    if ids.get(EMBLEM) != EMBLEM_ID or f'-DEMBLEM_FILE={EMBLEM_ID}' not in OPT_FLAGS.split():
        sys.exit(f'the switch emblem: file {ids.get(EMBLEM)}, the flags '
                 f'{[f for f in OPT_FLAGS.split() if "EMBLEM_FILE" in f]}: not {EMBLEM_ID}')
    shutil.copyfile(emblem_build(SCEN, os.path.join(OUT_BANKS, 'emblem'), rep), out)


def items_build(out, rep, x002=None):
    """(xit2, 22 Dec 2026) Extended items' block (tools/data/items_block.py) into OUT -> the file's path: the rows of ids 318-511 (every
    build here has the scenario layer, whose X002 keeps 300-317); empty rows, or with EXTENDED_ITEMS_TEST the SYNTHETIC test rows (S3's
    rows 1-194 from X002, the image's relinked build)"""
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    test = 'EXTENDED_ITEMS_TEST' in on_switches()
    cmd = [sys.executable, '-I', os.path.join(ROOT, 'tools', 'data', 'items_block.py'), os.path.join(out, ITEMS), '--first', '318']
    if test: cmd += ['--test-rows', x002 or module_of('X002.BIN')]
    if run(cmd, os.path.join(out, 'items.log'), None, cwd=ROOT):
        sys.exit(f"Extended items' block: {os.path.join(out, 'items.log')}")
    rep.append(f'EXTENDED_ITEMS: ' + open(os.path.join(out, 'items.log'), encoding='utf-8').read().strip().split('\n')[-1]
               + ': x002_main reads it into the RAM CARTRIDGE (0x227F2000): the image needs it')
    return os.path.join(out, ITEMS)


def items_file(ids, rep):
    """(xit2) Extended items' block (OPT_EXTENDED_ITEMS: decomp/include/item_block.h) -> OUT_BANKS/_XITEMS.BIN; the image puts it at
    items_id(), which the switch-on builds read (-DITEM_BLOCK_FILE). Without the switch an older one is removed"""
    out = os.path.join(OUT_BANKS, ITEMS)
    if not items_on():
        if os.path.exists(out): os.remove(out)
        return
    if ids.get(ITEMS) != items_id() or f'-DITEM_BLOCK_FILE={items_id()}' not in OPT_FLAGS.split():
        sys.exit(f"Extended items' block: file {ids.get(ITEMS)}, the flags "
                 f'{[f for f in OPT_FLAGS.split() if "ITEM_BLOCK_FILE" in f]}: not {items_id()}')
    shutil.copyfile(items_build(os.path.join(OUT_BANKS, 'items'), rep), out)


def mbank_file(ids, j, rep):
    """the monster bank (WIDE_MONSTER_IDS: docs/WIDE_MONSTER_IDS.md phases 4-6) -> OUT_BANKS/_MBANK.BIN: tools/data/monsters.py's
    bank file, one slot per battle number, for the scenario's battle rows (scenes.json: the row's third column the battle,
    its note the battle file). A battle's types are the monster ids its battle file places (the merged tables'
    battle_units.csv), for S2's battles 71-76 (X1BTL230's rows) also the two monsters S2's X012 swaps in by battle id
    (port_scenes.py SOURCES monster_swaps, read from the player's S2 disc). The scenario's battle files keep their disc's
    ids in their placements, so each row's key (and legacy byte) is that id; its base id is the type's (the master
    table's), which the look and name blocks are read by. A battle whose file the merged tables don't list gets no slot
    (zeros: no magic, so X019's own rows and the original tables answer, as without the switch). The image puts it at
    MBANK_ID, the id the switch-on builds read (-DMON_BANK_FILE). Without the switch an older one is removed"""
    out = os.path.join(OUT_BANKS, MBANK)
    if not wide_on():
        if os.path.exists(out): os.remove(out)
        return
    if ids.get(MBANK) != MBANK_ID or f'-DMON_BANK_FILE={MBANK_ID}' not in OPT_FLAGS.split():
        sys.exit(f'the monster bank: file {ids.get(MBANK)}, the flags {[f for f in OPT_FLAGS.split() if "MON_BANK" in f]}: '
                 f'not {MBANK_ID}')
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
    import monsters
    from common import read_csv
    master = monsters.master_types()
    by_disc = {i: t for t, r in master.items() for i in monsters.disc_ids(r, SCEN)}
    _, units = read_csv(os.path.join(monsters.WORK_DATA, 'merged', 'battle_units.csv'))
    units = [r for r in units if r['scenario'] == SCEN]
    listed = {r['file'] for r in units}
    swaps = None
    if SCEN == 'S2':
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'port'))
        import port_scenes
        lo, hi, tabs = port_scenes.SOURCES['S2']['monster_swaps']
        x12 = disc_file('S2', 'X012.BIN')
        swaps = (lo, hi, [(m, x12, t - 0x06070000) for m, t in tabs])
    battles, without = {}, []
    for r in j['banks'][str(SC['bank'])]['rows']:
        bid, m = int(r['chp'], 16), re.search(r'\((X1\w+\.BIN)\)', r.get('note', ''))
        if not bid or not m: continue
        f = m.group(1)
        if f not in listed:
            without.append(f'{bid} {f}'); continue
        got = battles.setdefault(bid, [])
        for p in monsters.battle_types(units, f):
            if p < 0x8000 and p not in got: got.append(p)       # (0xFFFE, 0xFFFD: a guest's, an override's slot)
        if swaps and swaps[0] <= bid <= swaps[1]:                 # S2 X012 0x06075354's swaps (port_scenes.py)
            for p in [x[o + bid] for _, x, o in swaps[2]]:
                if p not in got: got.append(p)
    # (17 Nov 2026) S1's and S2's monsters look as they do without the switch: the map sprite and HUD figure (the bank
    # data's alias pairs), the combat model (its model pairs) and the battle music (its sound pairs), each by the row's own
    # id, the pairs the bank's battle block gives X005, X007 and X014 (battle_builds). The master table's look columns
    # follow S3's and the PD's tables, and an S1/S2-only type has none, so its fallbacks read those pairs by the base
    # id (> 255: no pair): Definitive S1's and S2's first monster turn loaded a HUD figure from past the table and faulted
    # in X005. The miss kind and the scale are left unset: X014 works them out from the model, as without the switch
    own = None
    if SCEN in ('S1', 'S2'):
        bd = open(os.path.join(PORT, 'mod', SC['bd']), 'rb').read()
        _, _, _, mo, ao, _, _ = struct.unpack_from('>7I', bd, 4)
        mdl = struct.unpack_from('>7I', bd, 0x28)[5]

        def first(o):                                           # the first pair of each id, as the engine's search
            got = {}
            while bd[o] != 0xFF:
                got.setdefault(bd[o], bd[o + 1]); o += 2
            return got
        own = dict(alias=first(ao), sound=first(mo), model=first(mdl))
    banks, shown = {}, []
    for bid, ps in sorted(battles.items()):
        if not 0 <= bid < monsters.BANK_BATTLES: sys.exit(f'{SCEN} battle {bid}: past the bank file\'s {monsters.BANK_BATTLES} slots')
        bad = [p for p in ps if p not in by_disc]
        if bad: sys.exit(f'{SCEN} battle {bid}: monster ids {[hex(p) for p in bad]} are no type of the master table')
        rows = []
        for p in ps:
            row = monsters.bank_rows([by_disc[p]], master, SCEN, kraken_slow_on(), criticals=criticals_on(), poison=poison_on())[0]
            row.update(type_id=p, legacy_id=p)                  # the battle file's own id (its placement) as the key
            if own:
                lk = {k: v for k, v in row.get('look', {}).items() if k not in ('miss_kind', 'scale')}
                a = own['alias'].get(p, p)                      # (x005_monster_alias: the id itself without a pair)
                lk.update(sprite_sheet=a, hud_figure=a, model=own['model'].get(p, p), sound=own['sound'].get(p, 5))
                row['look'] = lk
            rows.append(row)
        banks[bid] = monsters.bank_bytes(rows)
        shown.append(f'{bid}:{len(rows)}')
    open(out, 'wb').write(monsters.bank_file(banks))
    rep.append(f'WIDE_MONSTER_IDS: {MBANK} at file {MBANK_ID} (-DMON_BANK_FILE), {os.path.getsize(out)} bytes: '
               f'{len(banks)} battles with a slot (battle:types {" ".join(shown)})'
               + (f'; none for {len(without)} battle rows whose file the merged tables don\'t list ({", ".join(without)}): '
                  'X019\'s own rows there' if without else ''))


def unified_to_image(ids, names):
    """an id of the port's numbering (S3's below 1186, S1's port files 2032-) -> this disc's"""
    def f(v):
        if v in (0, 0xFFFF, 0xFFFFFFFF, None): return v
        if v < FIRST_NEW: return v
        if v not in names or names[v] not in ids: sys.exit(f'port file {v}: not on Complete S1\'s disc')
        return ids[names[v]]
    return f


# ---- the bank files and the per-bank module builds -----------------------------------------------------------------
def module_of(name):
    """the image's build of an engine module: the relinked one with the option (`relink`; 1ST too since 24 Nov 2026, when
    it was the option-on packed build)"""
    p = os.path.join(BANKS, OPT_OUT, 'relinked', name)
    if not os.path.exists(p): sys.exit(f'{p}: run `new modules --opt` and `relink` first')
    return p


def relinked_maps(names=RELINKED_BATTLE):
    """{module: (region lo, region hi, code end, {old function start: new})} of the image's relinked modules"""
    out = {}
    for m in names:
        lines = open(module_of(m + '.BIN') + '.map', encoding='utf-8').read().splitlines()
        lo, hi = (int(x, 16) for x in re.search(r'the region ([0-9A-F]{8})-([0-9A-F]{8})', lines[0]).groups())
        end = int(re.search(r'the code ends at ([0-9A-F]{8})', lines[0]).group(1), 16)
        mv = {}
        for ln in lines[1:]:
            g = re.match(r'^([0-9A-F]{8}) -> ([0-9A-F]{8})\s', ln)
            if g: mv[int(g.group(1), 16)] = int(g.group(2), 16)
        out[m] = (lo, hi, end, mv)
    return out


def relinked_islands(m):
    """[(start, end)] of the islands a relinked module keeps at their addresses (its map's second line)"""
    lines = open(module_of(m + '.BIN') + '.map', encoding='utf-8').read().splitlines()
    isl = next((ln for ln in lines[1:3] if ln.startswith('islands: ')), 'islands: ')
    return [(int(a, 16), int(b, 16)) for a, b in re.findall(r'([0-9A-F]{8})-([0-9A-F]{8})', isl)]


def s1_transplant(wanted, at, data=()):
    """S1's functions (tools/port/transplant.py) linked at `at`: their S3 references through the relinked modules'
    maps (in a battle, X007 and X012 hold the addresses X008 and X022 share with them). -> (blob, {source: new})"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'port')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
    import transplant
    # (24 Nov 2026) 1ST is relinked too (its functions named from outside keep their addresses, the others move): S1's
    # code names S3's 1ST through its map like the modules'; an address in an island (data, SGL's hand-written code) stays
    maps = relinked_maps(RELINKED_BATTLE + ('1ST',))
    isl = {m: relinked_islands(m) for m in maps}
    bad = []
    def remap(v):
        for m, (lo, hi, end, mv) in maps.items():
            if v in mv: return mv[v]
            if lo <= v < hi and not any(s <= v < e for s, e in isl[m]): bad.append(f'{v:08X} ({m})')
        return v
    blob, new, rep = transplant.build(WORK, 'S1', wanted, at, data=data, force=S1_FORCE_COPY, remap=remap)
    if bad: sys.exit(f'transplant at {at:08X}: S3 addresses inside a relinked module\'s code that are no function\'s '
                     f'start: {sorted(set(bad))}')
    un = [ln for ln in rep if 'unresolved' in ln]
    if un: sys.exit('transplant: ' + '; '.join(un))
    for m_, lo_, hi_ in data:                      # no word still naming the tables where S1 has them (moved: checked)
        for o in range(new[lo_] - at, new[lo_] - at + hi_ - lo_ - 3, 4):
            v = struct.unpack_from('>I', blob, o)[0]
            if lo_ <= v < hi_: sys.exit(f'transplant: the tables at {new[lo_]:08X} still name {v:08X}')
    return blob, new, rep


def x002_bank(x02, map_text, lo02, hi02, end02, rep):
    """(17 Dec 2026, from the build step, for tools/builder/test_table_pass.py) every bank's X002: the relinked module X02
    (its map MAP_TEXT; its code region LO02-HI02, the code to END02) with the rows of the scenarios' own items at the region's
    end (item_rows: the ticked edit sets' changes in them), the sets' changes to S3's table's rows (table_pass, the table's
    place from the map), then Revised Soundtrack's songs -> (bytearray, the rows' address); REP takes the report lines"""
    x02 = bytearray(x02)
    rows_at = ITEM_ROWS_END - 24 * ITEM_ROWS_N
    if hi02 != ITEM_ROWS_END: sys.exit(f'X002\'s code region ends at {hi02:08X}, not {ITEM_ROWS_END:08X} (banks.h)')
    put_in_region(x02, 0x0602A000, lo02, hi02, end02, item_rows(rep), rows_at, 'the items\' rows in X002')
    TP = table_pass()                                           # (16 Dec 2026) the edit sets' item changes: S3's table's rows
    try:
        x02, lines = TP.apply_x002(x02, map_text, TP.sets_setting())
    except TP.Problem as e:
        sys.exit(str(e))
    x02 = bytearray(x02); rep += lines
    rep += revised_soundtrack(None, x02)                        # (Revised Soundtrack: S3's scene table and front table)
    return x02, rows_at


def put_in_region(mod, base, lo, hi, end, blob, at, what):
    """blob into a relinked module's code region at `at` (after its code, 4-aligned, within the region, on free bytes:
    the relink's nops)"""
    if at < end or at + len(blob) > hi or at & 3:
        sys.exit(f'{what}: {len(blob)} bytes at {at:08X} don\'t fit after the code ({end:08X}) in the region (to {hi:08X})')
    if not dataonly.on() and mod[at - base:at - base + len(blob)] != b'\x00\x09' * (len(blob) // 2) + b'\x00' * (len(blob) & 1):
        sys.exit(f'{what}: the region at {at:08X} is not free')       # (data-only: the stand-in holds the original's code there)
    mod[at - base:at - base + len(blob)] = blob


def pairs(bd, off):
    """byte pairs ending in 0xFF (the end byte and a pad byte kept)"""
    o = off
    while bd[o] != 0xFF: o += 2
    return bytes(bd[off:o + 2])


def battle_builds(bd, img, rep, ids=None, names=None):
    """the scenario's builds of the battle modules (the monster bank, MONSTER_BANKS.md; SCENARIO_BANKS.md 13.8, 13.9):
    X019 with its stats, X007 with its HUD table (S2: and its sprite-set table), its battle block (S1: and S1's battle
    functions), X013 with S1's AI search (S1 only), X014 with its combat scenery, X017 with its monster portrait list,
    X023 with its shop lists. -> ({engine module name: build path}, BTLENKEI's file, [(engine file name, image id)]:
    the files swapped whole)"""
    out, files = {}, []
    cfg, pre = SC['battles'], SC['pre']
    ver, nmon, so, mo, ao, ho, sto = struct.unpack_from('>7I', bd, 4)
    fe, fes, fes2, fhud = struct.unpack_from('>4H', bd, 0x20)
    face, npc, lead, act, scen, models, mfiles = struct.unpack_from('>7I', bd, 0x28)
    # X019: the scenario's stat records (S1 142, S2 191) where S3's 212 are (X019 +0 points at them; X012 0x0607534C
    # reads them)
    x19 = bytearray(open(module_of('X019.BIN'), 'rb').read())
    s3x19 = open(os.path.join(WORK, 'S3', 'X019.BIN'), 'rb').read()
    at19 = 0x060A0EB0 - 0x060A0000
    s3recs = s3x19[at19:at19 + 76 * 212]
    if kraken_slow_on() and not wide_on():      # the relinked X019 with the option (x019.c DATA_AT; with WIDE_MONSTER_IDS
        s3recs = kraken_slow(s3recs, 'S3')      # the fix is in the monster bank's rows instead, and x019.c leaves it out)
    if poison_on():                             # (the relink step's pass: poison_modules)
        s3recs = poison_res().monster_table(s3recs)[0]
    if struct.unpack_from('>I', x19, 0)[0] != 0x060A0EB0 or nmon > 212 or (not dataonly.on() and x19[at19:at19 + 76 * 212] != s3recs):   # (data-only: the stand-in's records are the original's)
        sys.exit('X019\'s build has no stats table of 212 records at 0x060A0EB0 (as S3\'s, with the build\'s options)')
    recs = bd[so:so + 76 * nmon]                    # the port's bank data: the scenario disc's records as they are
    if kraken_slow_on():
        recs = kraken_slow(recs, SCEN)
        if KRAKEN_SLOW[SCEN]: rep.append(f'X019: OPT_FIX_KRAKEN_SLOW: {SCEN}\'s records '
                                         + ', '.join(f'{m:#x}' for m in KRAKEN_SLOW[SCEN]) + ' Slow/Support 20/20')
    if criticals_on():
        import monsters
        was = recs
        recs = monsters.enemy_criticals_table(recs)
        rep.append(f'X019: OPT_ENEMY_CRITICALS: {sum(was[o:o + 76] != recs[o:o + 76] for o in range(0, len(recs), 76))} of {nmon} records get Critical Hit')
    if poison_on():                                  # (OPT_POISON_ELEMENT, the owner's SPL9: tools/data/poison_res.py)
        recs, n = poison_res().monster_table(recs)
        rep.append(f'X019: OPT_POISON_ELEMENT: {n} of {nmon} of {SCEN}\'s records get Poison resistance = the average of Dark, Wind and Ice')
    x19[at19:at19 + 76 * nmon] = recs
    nit = 0                                          # S1's own items in the records (weapon, accessory, items, drop)
    for m in range(nmon):
        for f in (28, 30, 32, 34, 36, 38, 58):
            o = at19 + 76 * m + f
            w = struct.unpack_from('>H', x19, o)[0]
            if item_word(w) != w: struct.pack_into('>H', x19, o, item_word(w)); nit += 1
    rep.append(f'X019: {nit} item words of {SCEN}\'s own items to the registry\'s ids')
    out['X019.BIN'] = os.path.join(OUT_BANKS, pre + 'X019.BIN'); open(out['X019.BIN'], 'wb').write(x19)
    # X007: the scenario's HUD figure table in place (192 x 4 at 0x0605CCE0, the same size), S2's sprite-set table too
    # (192 x 4 at 0x0605CFE0); S1's battle functions after the code; the battle block (banks.h BankBattle) at the
    # region's end
    B07 = 0x06054500
    lo, hi, end, _ = relinked_maps(('X007',))['X007']
    if hi != BATTLE_END: sys.exit(f'X007\'s code region ends at {hi:08X}, not {BATTLE_END:08X} (banks.h)')
    x07 = bytearray(open(module_of('X007.BIN'), 'rb').read())
    s3x07 = open(os.path.join(WORK, 'S3', 'X007.BIN'), 'rb').read()
    h = 0x0605CCE0 - B07
    if not ho or x07[h:h + 768] != s3x07[h:h + 768]: sys.exit('X007\'s build has no HUD table at 0x0605CCE0')
    hud = bytearray(bd[ho:ho + 768])
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    own = 0
    if fe:
        # the scenario's own ENEMY.CHP (S2's, with S2's table: the same format, S2's sectors) swapped for S3's (file
        # 0xC3, which X007 0x06054CE0 reads the figures from)
        if any(struct.unpack_from('>H', hud, 4 * k)[0] & 0x8000 for k in range(192)) or fhud:
            sys.exit(f'{SCEN}: HUD figures of its own figure file besides its ENEMY.CHP')
        files.append(('ENEMY.CHP', img(fe)))
        hrep = f'its ENEMY.CHP (file {img(fe)})'
    else:
        # S1's own figures (the port's figure file, entries with sector bit 15) appended to S1's ENEMY.CHP build (S3's,
        # file 0xC3), their entries rebased: no code for them
        iso3, files3 = x5lib.disc_files('S3')
        en = next(f for f in files3 if f['name'] == 'ENEMY.CHP')
        enemy = bytearray(iso3.read(en['lba'], en['size']))
        enemy += bytes(-len(enemy) % 2048)
        base_sec = len(enemy) // 2048
        for k in range(192):
            sec = struct.unpack_from('>H', hud, 4 * k)[0]
            if sec & 0x8000:
                struct.pack_into('>H', hud, 4 * k, base_sec + (sec & 0x7FFF)); own += 1
        if own:
            pnames = {int(i): n for i, n in re.findall(r'^file (\d+) (\S+) \d+', open(os.path.join(PORT, 'report.txt'),
                                                                                         encoding='utf-8').read(), re.M)}
            enemy += open(os.path.join(PORT, 'mod', pnames[fhud]), 'rb').read()
        open(os.path.join(OUT_BANKS, pre + 'ENEMY.CHP'), 'wb').write(enemy)
        files.append(('ENEMY.CHP', pre + 'ENEMY.CHP'))
        hrep = f'ENEMY.CHP with {SCEN}\'s {own} own figures from sector {base_sec}'
    x07[h:h + 768] = hud
    if sto:
        # the sprite sets of the monsters a script adds (X007 0x06054A30): the scenario's table (S2 X007 0x0605CDD4) in
        # S3's place, its ENEMYS.CHP and ENEMYS2.CHP (files 0xC4 / 0xC5, read in turn) swapped for S3's
        st = 0x0605CFE0 - B07
        if x07[st:st + 768] != s3x07[st:st + 768] or not (fes and fes2):
            sys.exit('X007\'s build has no sprite-set table at 0x0605CFE0, or the bank data names no set files')
        x07[st:st + 768] = bd[sto:sto + 768]
        files += [('ENEMYS.CHP', img(fes)), ('ENEMYS2.CHP', img(fes2))]
        hrep += f', the sprite-set table, its ENEMYS.CHP / ENEMYS2.CHP (files {img(fes)}, {img(fes2)})'
    if art_pass.SPRITES.get(SCEN):                   # (the art pass: S3's entries in the bank's own files)
        if not (fe and sto and fes and fes2): sys.exit(f'art pass: {SCEN} has no ENEMY.CHP / ENEMYS.CHP / ENEMYS2.CHP of its own')
        tabs = [('ENEMY.CHP', bytes(hud), names[fe], s3x07[h:h + 768], 'ENEMY.CHP')] + \
               [(n_, bd[sto:sto + 768], names[f_], s3x07[0x0605CFE0 - B07:0x0605CFE0 - B07 + 768], n_)
                for n_, f_ in (('ENEMYS.CHP', fes), ('ENEMYS2.CHP', fes2))]
        new_, srep = art_pass.sprite_patch(SCEN, [(f'{t[2]} ({t[0]})', t[1], open(os.path.join(PORT, 'mod', t[2]), 'rb').read(),
                                                   t[3], t[4]) for t in tabs])
        for t, d_ in zip(tabs, new_):
            p_ = os.path.join(OUT_BANKS, 'art', t[2])
            os.makedirs(os.path.dirname(p_), exist_ok=True)
            open(p_, 'wb').write(d_)
            ART_FILES[t[2]] = p_
        ART_REP.append('art pass, sprite entries: ' + '; '.join(srep))
    blob, new07, at = b'', {}, (end + 3) & ~3
    if cfg['own_code']:
        blob, new07, trep = s1_transplant(S1_X007_EXTRA, at, data=[S1_TERRAIN_DATA])
        put_in_region(x07, B07, lo, BATTLE_ADDR, end, blob, at, 'S1\'s battle functions in X007')
    al, so_, mo_ = pairs(bd, ao), pairs(bd, mo), pairs(bd, models)
    first, cnt = struct.unpack_from('>HH', bd, mfiles)
    mids = [img(struct.unpack_from('>H', bd, mfiles + 4 + 2 * k)[0]) for k in range(cnt)]
    if art_pass.OWN_MODELS.get(SCEN):               # (the art pass: the kept looks as the bank's own models)
        mo_, mids, mrep = art_pass.model_pairs(SCEN, mo_, first, mids, ids)
        cnt = len(mids)
        ART_REP.append('art pass, combat models: ' + '; '.join(mrep))
    mf = b''.join(struct.pack('>H', i) for i in mids)
    body, offs = b'', []
    for b in (al, so_, mo_, mf):
        b += bytes(-len(b) % 4)
        offs.append(BATTLE_ADDR + 32 + len(body)); body += b
    flags = cfg['rules'] | (BT_NO_SETS if not sto and not fes else 0)
    blk = struct.pack('>IHHHHHHIIII', 0x42544C42, SC['bank'], flags, 0, first, cnt, 0, *offs) + body
    if BATTLE_ADDR + len(blk) > BATTLE_END: sys.exit(f'{SCEN}\'s battle block is {len(blk)} bytes: more than its room')
    put_in_region(x07, B07, lo, BATTLE_END, end, blk, BATTLE_ADDR, f'{SCEN}\'s battle block in X007')
    out['X007.BIN'] = os.path.join(OUT_BANKS, pre + 'X007.BIN'); open(out['X007.BIN'], 'wb').write(x07)
    # X013: S1's AI search (X012 slot 47) after its code
    new13, blob13, at13 = {}, b'', 0
    if cfg['own_code']:
        B13 = 0x06080000
        lo13, hi13, end13, _ = relinked_maps(('X013',))['X013']
        x13 = bytearray(open(module_of('X013.BIN'), 'rb').read())
        at13 = (end13 + 3) & ~3
        blob13, new13, trep13 = s1_transplant(S1_X013_EXTRA, at13)
        put_in_region(x13, B13, lo13, hi13, end13, blob13, at13, 'S1\'s AI search in X013')
        out['X013.BIN'] = os.path.join(OUT_BANKS, pre + 'X013.BIN'); open(out['X013.BIN'], 'wb').write(x13)
    # X014: the scenario's combat scenery in place of S3's table (0x06099EDC: 46 records of 16 bytes with the end one),
    # its per-terrain stage lists after its records; file ids to this disc's (the stage-list pointers were the port's
    # cartridge copies 0x22700000 + 0x10000 bank + offset); BTLENKEI.DAT is the scenario's (a swap)
    cart = 0x22700000 + 0x10000 * SC['bank']
    B14 = 0x06088000
    x14 = bytearray(open(module_of('X014.BIN'), 'rb').read())
    s3x14 = open(os.path.join(WORK, 'S3', 'X014.BIN'), 'rb').read()
    t14, room = 0x06099EDC - B14, 0x0609A1BC - 0x06099EDC
    if x14[t14:t14 + room] != s3x14[t14:t14 + room]: sys.exit('X014\'s build has no scenery table at 0x06099EDC')
    n, bgf = struct.unpack_from('>HH', bd, scen)
    if n & 0x8000: sys.exit(f'{SCEN}\'s scenery is keyed by battle')
    # the stage lists after the records where they fit (S1), else after X014's code in its region (S2: 41 maps with 10
    # lists, 1,312 bytes for S3's 736; X014 stays in memory through a combat, which reads them)
    nl = sum(1 for k in range(n) if struct.unpack_from('>I', bd, scen + 8 + 16 * k)[0] > 0x5FFFFFF)
    lat, lists_out = 0x06099EDC + 16 * (n + 1), None
    if 16 * (n + 1) + 64 * nl > room:
        lo14, hi14, end14, _ = relinked_maps(('X014',))['X014']
        lat = lists_out = (end14 + 3) & ~3
    recs, lists = [], b''
    for k in range(n + 1):
        r = bytearray(bd[scen + 4 + 16 * k:scen + 20 + 16 * k])
        key, stage = struct.unpack_from('>iI', r, 0)
        if key == -1: recs.append(bytes(r)); continue
        struct.pack_into('>I', r, 0, img(key))
        if stage > 0x5FFFFFF:
            src = stage - cart
            if not 0 < src < len(bd): sys.exit(f'{SCEN} scenery: stage list {stage:08X}')
            struct.pack_into('>I', r, 4, lat + len(lists))
            lists += b''.join(struct.pack('>I', img(struct.unpack_from('>I', bd, src + 4 * j)[0])) for j in range(8))
            # S3's X014 picks a stage by terrain 0-15 (x014_stage_file; S3's default list at 0x06099E9C has 16), S1's
            # lists have 8 (S2's too): terrains 8-15 take S3's own stages (its default list), as the graphics fallback
            # rule does (12 Nov 2026: X1BTL103's combat on terrain 12 read past the list, file 0x65, a sprite file, as a
            # stage: address error in x014_bounds_add). Provisional (SCENARIO_BANKS.md 13.8.6)
            lists += s3x14[0x06099E9C - B14 + 32:0x06099E9C - B14 + 64]
        else:
            struct.pack_into('>I', r, 4, img(stage))
        recs.append(bytes(r))
    if struct.unpack_from('>i', recs[-1], 0)[0] != -1: sys.exit(f'{SCEN} scenery: no end record')
    if len(lists) != 64 * nl: sys.exit(f'{SCEN} scenery: {len(lists) // 64} stage lists, {nl} counted')
    tab = b''.join(recs)
    if lists_out:
        put_in_region(x14, B14, lo14, hi14, end14, lists, lists_out, f'{SCEN}\'s stage lists in X014')
    else:
        tab += lists
    if len(tab) > room: sys.exit(f'{SCEN}\'s scenery ({len(tab)} bytes) doesn\'t fit S3\'s table ({room})')
    x14[t14:t14 + len(tab)] = tab
    out['X014.BIN'] = os.path.join(OUT_BANKS, pre + 'X014.BIN'); open(out['X014.BIN'], 'wb').write(x14)
    # X017: the scenario's monster portrait list (classes by FACE64M portrait, groups ended by 999, -1 last; S1 X017
    # 0x0608E680, S2 X017 0x0608E8B0) in S3's place (0x0608E8C8, to 0x0608E998); FACE64M.DAT is the scenario's (a swap)
    x17 = bytearray(open(module_of('X017.BIN'), 'rb').read())
    s1x17 = open(os.path.join(WORK, SCEN, 'X017.BIN'), 'rb').read()
    o, lst = cfg['x017'] - 0x06088000, b''
    while True:
        v = s1x17[o:o + 2]; lst += v; o += 2
        if v == b'\xff\xff': break
    if len(lst) > 0x0608E998 - 0x0608E8C8: sys.exit(f'{SCEN}\'s portrait list doesn\'t fit S3\'s')
    t17 = 0x0608E8C8 - 0x06088000
    x17[t17:t17 + len(lst)] = lst
    out['X017.BIN'] = os.path.join(OUT_BANKS, pre + 'X017.BIN'); open(out['X017.BIN'], 'wb').write(x17)
    # X023: the scenario's 41 shop lists (u32 items, 0 ended; the port's block: 41 pointers, then the lists) in S3's place (lists
    # 0x0607CED8-0x0607D718, the pointer table 0x0607D718 that X023's literal 0x0607AF70 names)
    shops = struct.unpack_from('>I', bd, 0x28 + 4 * 7)[0]
    x23 = bytearray(open(module_of('X023.BIN'), 'rb').read())
    s3x23 = open(os.path.join(WORK, 'S3', 'X023.BIN'), 'rb').read()
    B23, L23, T23 = 0x06078000, 0x0607CED8, 0x0607D718
    if struct.unpack_from('>I', x23, 0x0607AF70 - B23)[0] != T23 or x23[L23 - B23:T23 + 164 - B23] != s3x23[L23 - B23:T23 + 164 - B23]:
        sys.exit('X023\'s build has no shop lists at 0x0607CED8 / 0x0607D718')
    lists23, tab23 = b'', b''
    for k in range(41):
        v = struct.unpack_from('>I', bd, shops + 4 * k)[0]
        if not v: tab23 += bytes(4); continue
        o = v - cart
        if not 0 < o < len(bd): sys.exit(f'{SCEN} shop list {k}: {v:08X}')
        tab23 += struct.pack('>I', L23 + len(lists23))
        while True:
            w = struct.unpack_from('>I', bd, o)[0]; o += 4
            lists23 += struct.pack('>I', item_word(w) if w < 0x10000 else w)
            if not w: break
    if L23 + len(lists23) > T23: sys.exit(f'{SCEN}\'s shop lists ({len(lists23)} bytes) don\'t fit S3\'s place')
    x23[L23 - B23:L23 - B23 + len(lists23)] = lists23
    x23[T23 - B23:T23 - B23 + 164] = tab23
    # (13 Dec 2026, the owner: Saraband's shop had four deals at the start) S3's deal lists (0x0607D300-0x0607D3E0) and rare-item
    # lists (0x0607D3E0-0x0607D530) lie inside that place, and X023 still names them through its two tables, DEAL_LISTS 0x0607D7BC
    # ({u32 flag, items..., 0}) and HAGGLE_LISTS 0x0607D7F8 ({u32 item, u32 flag} pairs, 0 ended), 15 entries each: they read the
    # scenario's shop lists (in S1's town 1, list 1 as {flag 0x54, items 0x55-0x5A}: four healing items, and story flags 0x54 and
    # 0x5A set). The scenario's own lists (its X023's tables, named by the literals below: {item, flag} pairs, 0 ended, for both)
    # go after its shop lists and both tables name them. Its rare list 0 names a shop list there too (no town 0 shop): left empty
    own23 = open(os.path.join(WORK, SCEN, 'X023.BIN'), 'rb').read()
    lit23 = {'S1': (0x0F68, 0x1024), 'S2': (0x0F80, 0x103C)}.get(SCEN)
    if not lit23: sys.exit(f'{SCEN}: no deal-list literals known for X023')
    o23 = lambda a: struct.unpack_from('>I', own23, a - B23)[0] if B23 <= a <= B23 + len(own23) - 4 else 0
    iw23 = lambda w: struct.pack('>I', item_word(w) if w < 0x10000 else w)
    tdeal, thag = o23(B23 + lit23[0]), o23(B23 + lit23[1])
    if not (B23 <= tdeal < thag < B23 + len(own23)): sys.exit(f'{SCEN}\'s X023 deal tables: {tdeal:08X} / {thag:08X}')
    base23, blk23 = L23 + len(lists23), bytearray(8)              # blk23[0:8]: the shared empty list ({0, 0}: S3's own lists 0, 1)
    nlists = {'deal': 0, 'rare': 0}
    for tab_own, tab_s3, deal, room23 in ((tdeal, 0x0607D7BC, True, (thag - tdeal) // 4), (thag, 0x0607D7F8, False, 15)):
        stop = False
        for k in range(15):
            p23 = o23(tab_own + 4 * k) if k < room23 and not stop else 0
            if not p23: stop = True                                 # (the table's end: the rest empty)
            prs = []
            while (deal or k) and B23 <= p23 < B23 + len(own23) - 8 and o23(p23):
                prs.append((o23(p23), o23(p23 + 4))); p23 += 8
            if deal and len({f for _, f in prs}) > 1: sys.exit(f'{SCEN}\'s deal list {k}: two flags')
            b = b''
            if prs and deal: b = struct.pack('>I', prs[0][1]) + b''.join(iw23(i) for i, _ in prs) + bytes(4)
            elif prs: b = b''.join(iw23(i) + struct.pack('>I', f) for i, f in prs) + bytes(8)
            struct.pack_into('>I', x23, tab_s3 + 4 * k - B23, base23 + len(blk23) if b else base23)
            if b: nlists['deal' if deal else 'rare'] += 1
            blk23 += b
    if base23 + len(blk23) > T23: sys.exit(f'{SCEN}\'s deal and rare-item lists ({len(blk23)} bytes) don\'t fit after its shop lists')
    x23[base23 - B23:base23 - B23 + len(blk23)] = blk23
    x23 = shop_lists_x023(x23, SCEN, rep)          # (14 Dec 2026, the Extended shop lists: the owner's workbook, when given)
    out['X023.BIN'] = os.path.join(OUT_BANKS, pre + 'X023.BIN'); open(out['X023.BIN'], 'wb').write(x23)
    rep.append(f'X023: {SCEN}\'s shop lists ({sum(1 for k in range(0, 164, 4) if tab23[k:k + 4] != bytes(4))} lists, '
               f'{len(lists23)} bytes); its deal lists ({nlists["deal"]}) and rare-item lists ({nlists["rare"]}), {len(blk23)} bytes')
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    iso, dfiles = x5lib.disc_files(SCEN)
    f64 = next(f for f in dfiles if f['name'] == 'FACE64M.DAT')
    f64d = iso.read(f64['lba'], f64['size'])
    if art_pass.F64M.get(SCEN):                      # (the art pass: S3's status portraits in the bank's slots)
        f64d, prep = art_pass.f64m(SCEN, f64d)
        ART_REP.append('art pass, FACE64M.DAT: ' + '; '.join(prep))
    open(os.path.join(OUT_BANKS, pre + 'F64M.DAT'), 'wb').write(f64d)
    files.append(('FACE64M.DAT', pre + 'F64M.DAT'))
    fns = {**{a: new07[s] for a, s in S1_CART_FN.items() if s in new07}, **{a: new13[s] for a, s in S1_CART_FN.items()
                                                                              if s in new13}}
    rep.append(f'monster bank ({SCEN}\'s builds): X019 {nmon} stat records; X007 the HUD table'
               + (f', S1\'s battle functions {at:08X}-{at + len(blob):08X} ({len(blob)} bytes: '
                  + ', '.join(f'{s:08X} -> {d:08X}' for s, d in new07.items()) + ')' if blob else '')
               + f', the battle block {BATTLE_ADDR:08X} ({len(blk)} bytes: flags {flags}, alias {len(al) // 2 - 1} pairs, '
               f'sounds {len(so_) // 2 - 1}, models {len(mo_) // 2 - 1}, own models {first:#x}+{cnt}, HUD file -); {hrep}'
               + (f'; X013 S1\'s AI search at {at13:08X} ({len(blob13)} bytes)' if blob13 else '') + f'; X014 {n} '
               f'scenery records + {len(lists) // 64} stage lists (16 terrains) ({len(tab)} of {room} bytes); X017 {SCEN}\'s '
               f'portrait list ({len(lst)} bytes); FACE64M.DAT {SCEN}\'s ({f64["size"]} bytes)')
    if cfg['own_code']:
        json.dump({f'{a:08X}': d for a, d in fns.items()}, open(os.path.join(OUT_BANKS, 's1_functions.json'), 'w'), indent=0)
    return out, img(bgf), files


S3_VERSION = 0xF331          # S3's game-state version word (its X033 export 0, x033.c): the save's layout and name


def new_game_values():
    """the scenario's own new game (its X033 export 0, read from the player's disc): the version word and the gold
    (S1: mov.l @(0x06078308),r1 at 0x060781CE, mov.w @(0x060782B0),r1 at 0x060781DA; S2: 0x060781F2, 0x060781FE).
    The Definitive Standalones S1 and S2 write S3's version word (18 Nov 2026; the templates' x-decided of 14 Nov: a
    single-scenario edition uses S3's save layout and version word): the disc's own is still read and checked, the game
    gets S3_VERSION, so X002 saves S3's layout (60 characters) as SFORCE33, and the layer reads such a save back into the
    image's own bank (banks.c BANK_SAVES). The PD Standalone keeps its own (0xF332, a Special Battle game's word; no
    portal leads to its bank's new game)"""
    x33 = open(os.path.join(WORK, SCEN, 'X033.BIN'), 'rb').read()
    ver = struct.unpack_from('>I', x33, SC['ver_at'] - 0x06078000)[0]
    gold = struct.unpack_from('>H', x33, SC['gold_at'] - 0x06078000)[0]
    if ver >> 4 != 0xF30 + SC['bank'] or not 0 < gold < 100000:
        sys.exit(f'{SCEN} X033: unexpected new-game values {ver:#x} {gold}')
    # (23 Nov 2026, SAVE_UNIFIED: every Definitive save in the unified layout keeps its scenario's own word, rounds 21-22;
    # X002 then saves S3's layout for 0xF31x and 0xF32x too, and X032 names the file by the word, SF3DEF1/2_nn)
    return (ver if 'standalone' in SC or 'SAVE_UNIFIED' in on_switches() else S3_VERSION), gold


def map_runs(m, img):
    """the bank's file map as runs (banks.h BankFile.map_at): {u16 runs, u16 0, runs x {u16 first, u16 id}}; a run's
    files first.. are this disc's id, id + 1, ..; 0xFFFF: not on this disc; the last run past the map's end"""
    out, prev = [], None
    for k, v in enumerate(m):
        d = 0xFFFF if v == 0xFFFF else img(v)
        if d == 0xFFFF:
            if prev is None or prev[1] != 0xFFFF: out.append((k, 0xFFFF))
        elif prev is None or prev[1] == 0xFFFF or d != prev[1] + k - prev[0]:
            out.append((k, d))
        prev = out[-1]
    if out[-1][1] != 0xFFFF: out.append((len(m), 0xFFFF))
    for k, v in enumerate(m):                                   # checked: each id back through the runs
        r = max(x for x in out if x[0] <= k)
        if (0xFFFF if v == 0xFFFF else img(v)) != (0xFFFF if r[1] == 0xFFFF else r[1] + k - r[0]):
            sys.exit(f'map_runs: id {k}')
    return struct.pack('>HH', len(out), 0) + b''.join(struct.pack('>HH', a, b) for a, b in out)


HEAD = 84                                         # sizeof(BankFile), banks.h


def pad_to(n):
    """a bank file's size: whole sectors, at least the buffer's (the layer reads BANK_BUFFER_BYTES from its start, and
    a read past a file's end would wait for sectors that never come)"""
    return max((n + 2047) & ~2047, BUFFER_BYTES)


X033_PLACES = 0x6000                              # save_unified.h SU_X033_PLACES


def place_block(bd, off):
    """the place-name block of a bank's X033 build (save_unified.h su_place) from the port's bank data's (version 11:
    {u16 count, u16 offset per row from the block, 0 none}, then 0-ended big-endian code strings): 'PLC1', the same table
    (its offsets from the new block), the names as ASCII (each code's low byte; the translated discs' place names are
    ASCII), 23 characters at most"""
    n = struct.unpack_from('>H', bd, off)[0]
    table, names = [], b''
    for k in range(n):
        o = struct.unpack_from('>H', bd, off + 2 + 2 * k)[0]
        if not o:
            table.append(0); continue
        s = b''
        while len(s) < 23:
            c = struct.unpack_from('>H', bd, off + o + 2 * len(s))[0]
            if not c: break
            s += bytes([c & 0xFF if 0x20 <= c & 0xFF < 0x7F else 0x3F])
        table.append(6 + 2 * n + len(names))
        names += s + b'\0'
    return b'PLC1' + struct.pack(f'>H{n}H', n, *table) + names


def bank_head(bank, source, first, resident, n_rows, n_transitions, n_portals, n_swaps, n_shared=0, dir=0, dirtab=(0, 0), **at):
    """BankFile (banks.h): magic, version 1, bank, source, the first entry's game-state bytes, resident, the counts,
    the blocks' offsets (rows map swaps fronts npc lead transitions portals shared ng places act)"""
    keys = 'rows map swaps fronts npc lead transitions portals shared ng places act'.split()
    if set(at) - set(keys): sys.exit(f'bank_head: {set(at) - set(keys)}')
    h = struct.pack('>IHBB4BI6H14I', 0x42414E4B, 1, bank, source, *first, resident, n_rows, n_transitions, n_portals,
                    n_swaps, n_shared, dir, *(at.get(k, 0) for k in keys), *dirtab)
    assert len(h) == HEAD
    return h


def banks(a):
    if 'standalone' in SC: return banks_pd(a)
    os.makedirs(OUT_BANKS, exist_ok=True)
    clear_stamp(OUT_BANKS)
    ids, reuse, s1, nxt = plan()
    j, names, bd, offs = port()
    img = unified_to_image(ids, names)
    s3 = {n: i for i, n in s3_files()}
    rep = [f'Complete {SCEN}: {nxt} directory entries (S3 2-1185, {len(reuse)} of S3\'s scene and text files\' places reused, '
           f'{nxt - FIRST_NEW} after S3\'s; the table holds {(0x00210000 - 0x0020B400) // 12})'
           + (f'; the switches add {", ".join(added_files())}' if added_files() else '')]
    if nxt > (0x00210000 - 0x0020B400) // 12: sys.exit(rep[0] + ': too many')
    # per-bank builds: X033 with S1's start rows, X022 with S1's face table
    x33 = bytearray(open(module_of('X033.BIN'), 'rb').read())
    s3x33 = open(os.path.join(WORK, 'S3', 'X033.BIN'), 'rb').read()
    at = 0x0607D4E6 - 0x06078000
    if x33[at:at + 4] != s3x33[at:at + 4]: sys.exit('X033\'s build has no start rows at 0x0607D4E6')   # (the item words may be Single Weapon's)
    ng = offs['ng']
    sc, en, nj = struct.unpack_from('>HHB', bd, ng)
    joins = list(bd[ng + 8:ng + 8 + nj])
    p = ng + 8 + ((nj + 3) & ~3)
    rows33 = b''
    while bd[p] != 0xFF: rows33 += bd[p:p + 32]; p += 32
    rows33 = bytearray(rows33)
    # their item words (+4-+0xB) with the registry's ids
    for k in range(0, len(rows33), 32):
        for f in range(4, 12, 2):
            struct.pack_into('>H', rows33, k + f, item_word(struct.unpack_from('>H', rows33, k + f)[0]))
    if 'SINGLE_WEAPON' in on_switches():             # (3 Dec 2026, Single Weapon; 10 Dec swg2: after the item words' ids, the port's rows hold SF3X's 0x1D0+ that the native table lacks) start weapons of another type than the drawn one, in the disc's own ids
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
        import single_weapon
        kit = single_weapon.apply_to_rows(rows33, int(on_switches()['SINGLE_WEAPON']), SCEN, open(os.path.join(WORK, SCEN, 'X002.BIN'), 'rb').read(), bytes(x33), 0x1030,
                                         extra_items=item_rows(), extra_first=ITEM_FIRST)
        rep.append(f"Single Weapon: {len(kit)} of {SCEN}'s start weapons replaced by the cheapest of the character's drawn type (class rows of S3's X033)")
    rows33 = bytes(rows33)
    old = s3x33[at:]
    room = next(k for k in range(0, 60 * 32 + 1, 32) if old[k] == 0xFF)
    if len(rows33) > room: sys.exit(f'S1\'s {len(rows33) // 32} start rows don\'t fit X033\'s {room // 32}')
    x33[at:at + len(rows33) + 1] = rows33 + b'\xFF'
    # (24 Nov 2026, SAVE_UNIFIED's place names: save_unified.h su_place) the scenario's place-name block after X033's
    # code and data, at X033_PLACES (on a sector): {'PLC1', u16 count, u16 offset per row from the block (0 none)}, then
    # 0-ended ASCII names (the port's bank data's, message places + row of the translated disc: S1 0x593, S2 0x1E5); a
    # save reads it through X033's swap (file 0x1DF is the bank's build); padded so a two-sector read of any name stays in
    # the file. X033's load at a new game takes the block too: it stays inside the 0x06078000 overlay's 32 KB
    if 'SAVE_UNIFIED' in on_switches():
        plc = place_block(bd, offs['places'])
        # (18 Dec 2026) su_place reads the block in one read of its first two sectors (SU_PLACE_READ: a second read of the
        # file right after the first can never end, ENGINE_NOTES "Two reads of one file in a row")
        if len(plc) > 4096: sys.exit(f'{SCEN}\'s place-name block is {len(plc)} bytes: past su_place\'s one read of 4096 (save_unified.h SU_PLACE_READ)')
        if len(x33) > X033_PLACES: sys.exit(f'X033\'s build is {len(x33)} bytes: past its place-name block at {X033_PLACES:#x}')
        x33 += bytes(X033_PLACES - len(x33)) + plc
        x33 += bytes(-len(x33) % 2048 + 2048)
        if len(x33) > 0x8000: sys.exit(f'X033 with its place names is {len(x33)} bytes: past the overlay\'s 32 KB')
        rep.append(f'{SCEN} place names in its X033: {sum(1 for k in range(struct.unpack_from(">H", plc, 4)[0]) if struct.unpack_from(">H", plc, 6 + 2 * k)[0])} '
                   f'of {struct.unpack_from(">H", plc, 4)[0]} rows, {len(plc)} bytes at {X033_PLACES:#x}')
    open(os.path.join(OUT_BANKS, SC['pre'] + 'X033.BIN'), 'wb').write(x33)
    x22 = bytearray(open(module_of('X022.BIN'), 'rb').read())
    s3x22 = open(os.path.join(WORK, 'S3', 'X022.BIN'), 'rb').read()
    at22 = 0x060765B0 - 0x06070000
    if x22[at22:at22 + 3600] != s3x22[at22:at22 + 3600]: sys.exit('X022\'s build has no face table at 0x060765B0')
    ftab = [struct.unpack_from('>III', bd, offs['face'] + 12 * k) for k in range(300)]
    ART_FILES.clear()
    # (the art pass: S3's dialogue faces of art_pass.FACES, the kept looks' model files; the all-in-one and the Standalones)
    o, npc_ = offs['npc'], []
    while struct.unpack_from('>h', bd, o)[0] != -1: npc_.append(struct.unpack_from('>hHH', bd, o)); o += 6
    ftab, frep, freed = art_pass.faces(SCEN, ftab, npc_, WORK, {i: n for n, i in s3.items()}, set(reuse))
    mfiles, mrep = art_pass.model_files(SCEN, os.path.join(OUT_BANKS, 'art'))
    ART_FILES.update(mfiles)
    ART_REP[:] = ([f'art pass, dialogue faces: {"; ".join(frep)}' + (f'; no face names the port\'s '
                   + ', '.join(names.get(i, str(i)) for i in freed) + ' any more (kept on the disc: their numbers '
                   'still map there)' if freed else '')] if frep else []) + [f'art pass, model files: {"; ".join(mrep)}']
    faces = b''
    for k in range(300):
        f, o, z = ftab[k]
        faces += struct.pack('>III', img(f), o, z)
    x22[at22:at22 + 3600] = faces
    open(os.path.join(OUT_BANKS, SC['pre'] + 'X022.BIN'), 'wb').write(x22)
    # X008 with S1's X008 slot 10 data (the force members' field sprite parts, S1 disc 0x0605C250, 52 bytes a
    # character) for characters 0-20, ending where X008's code region ends (the original's layout: 0x0605B09C)
    x08 = bytearray(open(module_of('X008.BIN'), 'rb').read())
    if SCEN != 'S1': x08 = None                      # (S2's scene C reads no X008 data of its own disc)
    head08 = open(module_of('X008.BIN') + '.map', encoding='utf-8').readline()
    lo08, hi08 = (int(x, 16) for x in re.search(r'the region ([0-9A-F]{8})-([0-9A-F]{8})', head08).groups())
    end08 = int(re.search(r'the code ends at ([0-9A-F]{8})', head08).group(1), 16)
    size08 = S1_PARTS_N * 52
    if x08 is not None and (S1_PARTS + size08 != hi08 or end08 > S1_PARTS or
                            (not dataonly.on() and x08[S1_PARTS - 0x06054500:hi08 - 0x06054500] != b'\x00\x09' * (size08 // 2))):   # the nops
        sys.exit(f'X008\'s code region ({lo08:08X}-{hi08:08X}, code to {end08:08X}) has no room at {S1_PARTS:08X}')
    if x08 is not None:
        s1x08 = open(os.path.join(WORK, 'S1', 'X008.BIN'), 'rb').read()
        src08 = 0x0605C250 - 0x06056000
        x08[S1_PARTS - 0x06054500:S1_PARTS - 0x06054500 + size08] = s1x08[src08:src08 + size08]
        open(os.path.join(OUT_BANKS, '_S1X008.BIN'), 'wb').write(x08)
    # X002 (the engine's, every bank) with the rows of the scenarios' own items at its code region's end
    lo02, hi02, end02, _ = relinked_maps(('X002',))['X002']
    x02, rows_at = x002_bank(open(module_of('X002.BIN'), 'rb').read(), open(module_of('X002.BIN') + '.map', encoding='utf-8').read(),
                             lo02, hi02, end02, rep)
    open(os.path.join(OUT_BANKS, 'X002.BIN'), 'wb').write(x02)
    rep.append(f'X002: the rows of ids {ITEM_FIRST:#x}-{ITEM_FIRST + ITEM_ROWS_N - 1:#x} at {rows_at:08X} (its code ends at '
               f'{end02:08X})')
    # X003 with their text, X011, X021 and X026 with their icons' offsets, ITEM_CG.DAT with their icons (every bank)
    maps = relinked_maps(('X003', 'X011', 'X021', 'X026'))
    x03 = bytearray(open(module_of('X003.BIN'), 'rb').read())
    lo, hi, end, _ = maps['X003']
    if ITEM_TEXT_AT + ITEM_TEXT_ROOM > hi: sys.exit(f'X003\'s code region ends at {hi:08X}, before the items\' text')
    txt, shown = item_text_table()
    put_in_region(x03, 0x06036800, lo, hi, end if 'standalone' in SC else 0, txt, ITEM_TEXT_AT, 'the items\' text in X003')   # (a hole in the layout: the code may go on after it)
    open(os.path.join(OUT_BANKS, 'X003.BIN'), 'wb').write(x03)
    rep.append(f'X003: the text of ids {ITEM_FIRST:#x}-{ITEM_FIRST + ITEM_ROWS_N - 1:#x} at {ITEM_TEXT_AT:08X} ({len(txt)} '
               f'bytes; its code ends at {end:08X}): ' + ', '.join(shown))
    cg, icon_offs = item_icons()
    open(os.path.join(OUT_BANKS, 'ITEM_CG.DAT'), 'wb').write(cg)
    for m in ('X011', 'X021', 'X026'):
        mod = bytearray(open(module_of(m + '.BIN'), 'rb').read())
        lo, hi, end, _ = maps[m]
        nsp, nitm = icon_tables(mod, m, icon_offs, lo, hi, end)
        open(os.path.join(OUT_BANKS, m + '.BIN'), 'wb').write(mod)
        rep.append(f'{m}: the spells\' icon table at {nsp:08X}, the items\' (318) at {nitm:08X} (its code ends at {end:08X})')
    rep.append(f'ITEM_CG.DAT: {len(cg)} bytes ({len(cg) - 96380} appended); ids {ITEM_FIRST:#x}-: offsets '
               + ' '.join(f'{o:#x}' for o in icon_offs))
    rep.append(f'per-bank builds: X033 with {SCEN}\'s {len(rows33) // 32} start rows (of {room // 32}), X022 with its face '
               f'table (300 faces)' + (f', X008 with S1\'s field sprite parts (characters 0-{S1_PARTS_N - 1} at '
               f'{S1_PARTS:08X}; its code ends at {end08:08X})' if x08 is not None else ''))
    # the scenario's bank file
    ver, gold = new_game_values()
    bank = j['banks'][str(SC['bank'])]
    rep += revised_soundtrack(bank)                          # (Revised Soundtrack: this scenario's songs in its bank's rows and fronts)
    rowsb = b''
    for r in bank['rows']:
        rowsb += struct.pack('>8H', int(r['location'], 16), img(r['x1']), int(r['chp'], 16), img(r['x5']),
                             int(r['music'], 16), img(r['mpd']), int(r['unknown'], 16), img(r['chr']))
    fmap = s2_book_map(j['file_maps'][SCEN], ids, names, s3, rep) if s2_book_on() else j['file_maps'][SCEN]
    mapb = map_runs(fmap, lambda v: ids[v] if isinstance(v, str) else img(v))   # (a name: a file the bank step adds)
    pre = SC['pre']
    sw = [(s3['X033.BIN'], ids[pre + 'X033.BIN']), (s3['X022.BIN'], ids[pre + 'X022.BIN'])]
    if x08 is not None: sw.append((s3['X008.BIN'], ids['_S1X008.BIN']))
    if SC.get('battles'):
        battle, bgf, whole = battle_builds(bd, img, rep, ids, names)
        sw += [(s3[m], ids[pre + m]) for m in ('X019.BIN', 'X007.BIN', 'X013.BIN', 'X014.BIN', 'X017.BIN', 'X023.BIN')
               if m in battle]
        sw.append((s3['BTLENKEI.DAT'], bgf))
        sw += [(s3[n], ids[v] if isinstance(v, str) else v) for n, v in sorted(whole, key=lambda x: x[0] != 'FACE64M.DAT')]
    spbk_file(ids, rep)                              # the specials block (EXTENDED_SPECIALS)
    mbank_file(ids, j, rep)                          # the monster bank (WIDE_MONSTER_IDS)
    bprep_file(ids, rep)                             # the battle preparation screen (BATTLE_PREP)
    bskip_file(ids, rep)                             # Battle Skip's overlay (MENU_BATTLE_SKIP)
    cart_file(ids, rep)                              # the cartridge code block (CART_CODE)
    emblem_file(ids, rep)                            # the switch emblem (SYNC_EMBLEM, the Synchronology)
    items_file(ids, rep)                             # (xit2) Extended items' block (EXTENDED_ITEMS)
    port_files = {}                                  # port files the image takes from elsewhere (the HQ map: the Bestiary's or the bookcase's)
    if bestiary_on():
        port_files = bestiary_files(j, names, rep)
        sw.append((s3['X004.BIN'], ids[BESTIARY_FILE[SCEN]]))
    elif 'HQ_BESTIARY' in on_switches():
        rep.append(f'HQ_BESTIARY: nothing for {SCEN} (no HQ: the user\'s design call, docs/BESTIARY.md)')
    if hq_bookcase_on():
        port_files = hq_bookcase_files(j, names, rep)
    if s2_book_on():                                 # Scenario 2's HQ bookcase (FIX_S2_BOOKCASE)
        s2_book_files(ids, rep)
        sw.append((s3['FACE64J.DAT'], ids[S2_BOOK_FACE]))
    if len(sw) > 16: sys.exit(f'{SCEN}: {len(sw)} swaps, more than the layer keeps (banks.h BANK_SWAPS_MAX 16)')
    swaps = b''.join(struct.pack('>HH', a, b) for a, b in sw)
    fr = bank['fronts']
    frb = struct.pack('>HH', len(fr), 0)
    for e in fr:
        frb += struct.pack('>I', e['scene']) + bytes(e['music']) + b''.join(struct.pack('>I', img(v)) for v in e['mpd']) \
               + b''.join(struct.pack('>I', img(v)) for v in e['chr'])
    def until(off, step, end):
        out, o = b'', off
        while True:
            out += bd[o:o + step]
            if bd[o:o + len(end)] == end: return out
            o += step
    npc = until(offs['npc'], 6, b'\xFF\xFF')
    npc += bytes(-len(npc) % 4)
    lead = until(offs['lead'], 4, b'\xFF\xFF')
    act = until(offs['act'], 4, b'\xFF\xFF')
    newg = struct.pack('>HHIIHB', sc, en, gold, ver, s3['X033.BIN'], len(joins)) + bytes(joins)
    newg += bytes(-len(newg) % 4)
    # the return to the title (the engine's warp 0x309: scene 1 entry 2, S1's debug shop X1SHOP_T here, which no S1
    # scene requests) goes back to S3's title flow in bank 0, Gabriel's room (provisional: S1's own engine goes to
    # its X1DREAM, scene 4 entry 2; Complete S1 starts from S3's title)
    ptl = struct.pack('>HBBHH', 1, 0, 0, 1, 2)                 # BankPortal: number 1 -> bank 0, scene 1 entry 2
    # S2's ending (X1DREAM after the COMPLETE save and its closing lines) goes to scene 2.1, S2's title (X1OPMOV with
    # its own X5JINMEI, rows 2-3), which the port did not take (its rows name the files of row 62): S2's scenes 2 and 3
    # lead to S3's title flow as the title return does (provisional, SCENARIO_BANKS.md 13.9.2, 21; 12 Nov 2026)
    if SCEN == 'S2':
        ptl += struct.pack('>HBBHH', 2, 0, 0, 1, 2) + struct.pack('>HBBHH', 3, 0, 0, 1, 2)
    # BANKS_OWN_TITLE (20 Nov 2026, SCENARIO_BANKS.md 13.3; not the default yet): the layer boots into this bank and
    # X002 into its title (2.1), so the bank's own portals instead: X002's new game (0x2B entry 4, armed) -> the bank's
    # new game (S1 38.1, S2 46.1), and the title return (warp 0x309: 1.2, the debug shop X1SHOP_T in S1 and S2, which no
    # scene requests) -> 4.2, X1DREAM's leaving lines and end logo, then its title, as the scenario's own X002 does (S1
    # 0x0602A65A, S2 0x0602C0AC); S2's scenes 2 and 3 (its title, ported 18 Nov) no longer lead to bank 0
    if own_title():
        ptl = struct.pack('>HBBHH', 0x2B, SC['bank'], 1, sc, en) + struct.pack('>HBBHH', 1, SC['bank'], 0, 4, 2)
    # the all-in-one (the user, 23 Nov 2026: each scenario's own Gabriel scene after the Campaign select, quitting back to
    # the title): the bank is entered at its own X1DREAM (ALL_ROOM, the S3 bank file's portal), whose Begin runs X002's
    # new game, which goes to ALL_CHOICE_SCENE + bank with the list's choice (x002.c) -> the bank's new game here (armed;
    # the bank's own X033 build already ran: no clearing); the title return (warp 0x309: 1.2) -> its own X1DREAM's
    # leaving lines (4.2), which go on to its title (2.1: also the end of its ending and of its file menu) -> the
    # Definitive's title (bank 0, S3's 0.1); S2's scene 3 (its title's second row) the same
    if ALL:
        b = SC['bank']
        ptl = (struct.pack('>HBBHH', 1, b, 0, ALL_ROOM[0], 2) + struct.pack('>HBBHH', 2, 0, 0, 0, 1)
               + (struct.pack('>HBBHH', 3, 0, 0, 0, 1) if SCEN == 'S2' else b'')
               + struct.pack('>HBBHH', ALL_CHOICE_SCENE + b, b, 1, sc, en))
    blocks = [('rows', rowsb), ('map', mapb), ('swaps', swaps), ('fronts', frb), ('npc', npc), ('lead', lead),
              ('act', act), ('portals', ptl)]
    # (the Synchronology, SYNC) the bank's switches of the cut and the shared story flags, resident with the rest
    trb, ntr, shb, nsh = sync_blocks(SC['bank']) if SYNC else (b'', 0, b'', 0)
    if SYNC: blocks += [('transitions', trb), ('shared', shb)]
    o, at_ = HEAD, {}
    for n, b in blocks:
        at_[n] = o; o += len(b) + (-len(b) % 4)
    resident = o
    if resident > BUFFER_BYTES: sys.exit(f'{SCEN}\'s resident part is {resident} bytes: more than the buffer\'s {BUFFER_BYTES}')
    # the new game right after the resident part, inside the buffer's read (banks.c bank_new_game reads it there)
    if o + len(newg) > BUFFER_BYTES: sys.exit(f'{SCEN}\'s new game ends past the buffer ({o + len(newg)})')
    at_['ng'] = o
    # first entry: S1 leader 0 (Synbios), scenario 1, force 1; S2 leader 20 (Medion), scenario 2, force 2; front mode 0
    head = bank_head(SC['bank'], SC['bank'], SC['first'], resident, len(bank['rows']), ntr, len(ptl) // 8, len(sw),
                     nsh, dir=ALL_DIR[SCEN] if ALL else 0, rows=at_['rows'], map=at_['map'],
                     swaps=at_['swaps'], fronts=at_['fronts'], npc=at_['npc'], lead=at_['lead'], ng=at_['ng'],
                     act=at_['act'], portals=at_['portals'],
                     **(dict(transitions=at_['transitions'], shared=at_['shared']) if SYNC else {}))
    f = bytearray(head)
    for n, b in blocks:
        f += bytes(at_[n] - len(f)) + b
    f += bytes(at_['ng'] - len(f)) + newg
    f += bytes(pad_to(len(f)) - len(f))
    open(os.path.join(OUT_BANKS, f'_BANK{SC["bank"]}.BIN'), 'wb').write(f)
    rep.append(f'{SCEN} bank file: {len(f)} bytes, resident {resident} (head {HEAD}, ' + ', '.join(f'{n} {len(b)}' for n, b in blocks)
               + f'); new game to {at_["ng"] + len(newg)} of the buffer\'s {BUFFER_BYTES}: scene {sc} entry {en}, joins {joins}, '
                 f'gold {gold}, version {ver:#x}, X033 file {s3["X033.BIN"]}; swaps ' + ', '.join(f'{a} -> {b}' for a, b in sw))
    # the S3 bank file: no tables of its own; one portal, Complete S1's start: S3's opening (0x2B) after a new game
    # (BANKS_OWN_TITLE: unused, the layer booting into the scenario's bank; kept, so the file ids stay)
    portal = struct.pack('>HBBHH', 0x2B, SC['bank'], 1, sc, en)  # BankPortal: number, the bank, BANK_PORTAL_NEW_GAME
    head = bank_head(0, 0, (0, 0, 0, 0), HEAD + len(portal), 0, 0, 1, 0, portals=HEAD)
    open(os.path.join(OUT_BANKS, '_BANK0.BIN'), 'wb').write(head + portal + bytes(pad_to(HEAD + len(portal)) - HEAD - len(portal)))
    rep.append(f'S3 bank file: {HEAD + len(portal)} bytes: S3\'s own tables; portal 0x2B (after a new game) -> bank '
               f'{SC["bank"]} scene {sc} entry {en} with its new game (provisional: Complete {SCEN} has no opening menu)')
    if ALL:                                          # (the all-in-one: image_all writes the S3 bank file of the disc)
        rep.append(f"{SCEN}'s directory: the root's file {ALL_DIR[SCEN]} (the bank file's dir); the all-in-one's S3 bank "
                   f"file is written by `image`")
    rep += ART_REP
    if sorted(n for n in art_pass.model_names(SCEN) if n not in ART_FILES):
        sys.exit(f'art pass: model files planned but not written: {sorted(set(art_pass.model_names(SCEN)) - set(ART_FILES))}')
    json.dump(dict(ids=ids, reuse=reuse, entries=nxt, new_game=[sc, en], **({'port_files': port_files} if port_files else {}),
                   **({'art_files': dict(ART_FILES)} if ART_FILES else {})),
              open(os.path.join(OUT_BANKS, 'plan.json'), 'w'), indent=0)
    open(os.path.join(OUT_BANKS, 'banks.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    stamp(OUT_BANKS)
    print('\n'.join(rep))


# ---- the Premium Disc Standalone (docs/PD_STANDALONE.md, phase 1; 16 Nov 2026) ----------------------------------------
# An image of the PD disc alone. The engine names files by S3's ids, so the root directory keeps S3's order (names only,
# data/pd_standalone/s3_files.json) with the PD's file of each name; the places of S3's names the PD lacks take the
# port's files (S3's scene files' places, then its text files') or a placeholder; the layer and the PD's bank file follow
# S3's 1,184. Nothing of the S3 disc is read: the port's data (port_scenes.py --standalone), the builds over the PD-made
# originals (pd_base.py make; `new modules --opt`, `relink` with --scenario PD)
S3_NAMES = os.path.join(ROOT, 'data', 'pd_standalone', 's3_files.json')
PD_KEEP_PLACEHOLDER = {'X5JINMEI.BIN'}              # S3-only places the engine loads by id (X025-X027): not a port file


def pd_disc(which):
    """the PD disc the image is built on: 'original' (PDJP, the default) or 'translated' (x5lib.DISCS['PD'])"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    return 'PD' if which == 'translated' else x5lib.original('PD')


def pd_cue(which):
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    return x5lib.cue(pd_disc(which)) if which != 'translated' else os.path.splitext(x5lib.DISCS['PD'])[0] + '.cue'


def stage_files(which):
    """{directory name: (id, the PD disc's file record)} of the PD's combat stage files X2ST401-410 (phase 3): they have
    no S3 name, so they take S3-only places (pd_base.stage_places, which the PD-made X014's stage table names) under the
    name _PG<PD id>.BIN"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    sys.path.insert(0, HERE)                          # pd_base (python -I: the script's folder isn't on the path)
    import x5lib, pd_base
    t = json.load(open(S3_NAMES, encoding='utf-8'))
    s3 = {t['first_id'] + k: n for k, n in enumerate(t['names'])}
    fl = {f['name']: f for f in x5lib.disc_files(pd_disc(which))[1]}
    places = pd_base.stage_places(s3, set(fl))
    return {f'_PG{fl[n]["dirindex"]:04X}.BIN': (i, fl[n]) for n, i in zip(pd_base.STAGE_FILES, places)}


def standalone_plan(which):
    """({name: id} of every file the image holds that isn't the PD's own under one of S3's names: the port's files (but
    its bank data) in S3-only places, the layer and the bank file after them; [the S3-only ids reused]; {S3-only id:
    S3's name} of the placeholder places; S3's names {id: name}; the PD disc's names; the next id)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    t = json.load(open(S3_NAMES, encoding='utf-8'))
    s3 = {t['first_id'] + k: n for k, n in enumerate(t['names'])}
    pd = {f['name'] for f in x5lib.disc_files(pd_disc(which))[1]}
    only = [i for i, n in sorted(s3.items()) if n not in pd]
    j, names, bd, offs = port()
    files = sorted((n for n in names.values() if n != SC['bd']), key=lambda n: (not n.startswith('_PS'), n))
    places = [i for i in only if s3[i].startswith('X1')] + \
             [i for i in only if s3[i].startswith('X5') and s3[i] not in PD_KEEP_PLACEHOLDER]
    stage = stage_files(which)                       # the PD's combat stages: the last 10 places (pd_base.stage_places)
    places = [i for i in places if i not in {v[0] for v in stage.values()}]
    if len(files) > len(places): sys.exit(f'{len(files)} port files, {len(places)} S3-only scene and text places')
    ids = {n: FIRST_NEW + k for k, n in enumerate(NEW_FILES)}
    ids.update(zip(files, places))
    files = files + sorted(stage)
    places = places[:len(files) - len(stage)] + [stage[n][0] for n in sorted(stage)]
    ids.update({n: stage[n][0] for n in stage})
    reuse = places[:len(files)]
    holes = {i: s3[i] for i in only if i not in reuse}
    nxt = FIRST_NEW + len(NEW_FILES)
    if bprep_on():                                   # the battle preparation screen's file after the bank file (BPS3)
        ids[BPREP] = nxt
        nxt += 1
    if bskip_on():                                   # Battle Skip's overlay after it
        ids[BSKIP] = nxt
        nxt += 1
    if cart_on():                                    # the cartridge code block after that
        ids[CART] = nxt
        nxt += 1
    if items_on():                                   # (xit2) Extended items' block after that
        ids[ITEMS] = nxt
        nxt += 1
    return ids, reuse, holes, s3, pd, nxt


def banks_pd(a):
    """the PD Standalone's bank file (_BANK3.BIN): the port's rows (64), its file map, the new game (unused in phase 1:
    no portal leads to it); no swaps, fronts, NPC, leader or actor faces of its own (the engine modules are made from
    the PD's own, which hold the PD's tables), no portals (provisional: the PD's scenes stay in its bank, as on the PD)"""
    os.makedirs(OUT_BANKS, exist_ok=True)
    clear_stamp(OUT_BANKS)
    ids, reuse, holes, s3, pd, nxt = standalone_plan(a.base)
    j, names, bd, offs = port()
    img = unified_to_image(ids, names)
    if nxt > (0x00210000 - 0x0020B400) // 12: sys.exit(f'{nxt} directory entries: more than the table holds')
    rep = [f'{SCEN} Standalone: {nxt} directory entries: S3\'s names 2-1185 ({len(s3) - len(holes) - len(reuse)} the PD\'s '
           f'files, {len(reuse)} S3-only places with the port\'s files, {len(holes)} placeholders), the layer and the bank '
           f'file at {FIRST_NEW}-{nxt - 1}']
    ver, gold = new_game_values()
    bank = j['banks'][str(SC['bank'])]
    rep += revised_soundtrack(bank)                          # (Revised Soundtrack: this scenario's songs in its bank's rows and fronts)
    rowsb = b''
    for r in bank['rows']:
        rowsb += struct.pack('>8H', int(r['location'], 16), img(r['x1']), int(r['chp'], 16), img(r['x5']),
                             int(r['music'], 16), img(r['mpd']), int(r['unknown'], 16), img(r['chr']))
    mapb = map_runs(j['file_maps'][SCEN], img)
    ng = offs['ng']
    sc, en, nj = struct.unpack_from('>HHB', bd, ng)
    joins = list(bd[ng + 8:ng + 8 + nj])
    x33 = {n: i for i, n in s3.items()}['X033.BIN']
    newg = struct.pack('>HHIIHB', sc, en, gold, ver, x33, len(joins)) + bytes(joins)
    newg += bytes(-len(newg) % 4)
    blocks = [('rows', rowsb), ('map', mapb)]
    o, at_ = HEAD, {}
    for n, b in blocks:
        at_[n] = o; o += len(b) + (-len(b) % 4)
    resident = o
    if resident > BUFFER_BYTES: sys.exit(f'{SCEN}\'s resident part is {resident} bytes: more than the buffer\'s {BUFFER_BYTES}')
    if o + len(newg) > BUFFER_BYTES: sys.exit(f'{SCEN}\'s new game ends past the buffer ({o + len(newg)})')
    at_['ng'] = o
    head = bank_head(SC['bank'], SC['bank'], SC['first'], resident, len(bank['rows']), 0, 0, 0, rows=at_['rows'],
                     map=at_['map'], ng=at_['ng'])
    f = bytearray(head)
    for n, b in blocks:
        f += bytes(at_[n] - len(f)) + b
    f += bytes(at_['ng'] - len(f)) + newg
    f += bytes(pad_to(len(f)) - len(f))
    open(os.path.join(OUT_BANKS, f'_BANK{SC["bank"]}.BIN'), 'wb').write(f)
    open(os.path.join(OUT_BANKS, SC['standalone']['placeholder']), 'wb').write(bytes(2048))
    bprep_file(ids, rep)                             # the battle preparation screen (BATTLE_PREP), its picture the PD's (BPS3)
    bskip_file(ids, rep)                             # Battle Skip's overlay (MENU_BATTLE_SKIP)
    cart_file(ids, rep)                              # the cartridge code block (CART_CODE)
    items_file(ids, rep)                             # (xit2) Extended items' block (EXTENDED_ITEMS)
    rep.append(f'{SCEN} bank file: {len(f)} bytes, resident {resident} (head {HEAD}, '
               + ', '.join(f'{n} {len(b)}' for n, b in blocks) + f'); the layer boots into it (BANK_BOOT {SC["bank"]}); '
               f'new game (unused): scene {sc} entry {en}, joins {joins}, gold {gold}, version {ver:#x}, X033 file {x33}; '
               'no swaps, no portals')
    rep.append(f'placeholder {SC["standalone"]["placeholder"]} (2,048 zero bytes) under S3\'s names in {len(holes)} places')
    json.dump(dict(ids=ids, reuse=reuse, holes={str(k): v for k, v in holes.items()}, entries=nxt),
              open(os.path.join(OUT_BANKS, 'plan.json'), 'w'), indent=0)
    open(os.path.join(OUT_BANKS, 'banks.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    stamp(OUT_BANKS)
    print('\n'.join(rep))


def _relw(p):
    """P as a path under the Work folder for a report line; the absolute path when it is on another drive (outputs on D:, Work on P:: os.path.relpath raises ValueError across drives)"""
    try: return os.path.relpath(p, WORK)
    except ValueError: return os.path.abspath(p)


def image_pd(a):
    """the PD Standalone's image on the PD disc's cue (its system area): the engine (1ST, the relinked modules) and the
    PD's text banks of S3's names (the port's, in S3's numbering) replaced; the port's files, the scene builds, the layer,
    the bank file and the placeholder added; the root in S3's order (order_root_pd); image.txt lists each record's source"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import build_disc, x5lib, collections
    pl = json.load(open(os.path.join(OUT_BANKS, 'plan.json')))
    ids, holes = pl['ids'], {int(k): v for k, v in pl['holes'].items()}
    t = json.load(open(S3_NAMES, encoding='utf-8'))
    s3 = {t['first_id'] + k: n for k, n in enumerate(t['names'])}
    j, names, bd, offs = port()
    rep = []
    for what, folder in (('the packed 1ST', os.path.join(BANKS, OPT_OUT, 'modules')),
                         ('the relinked modules', os.path.join(BANKS, OPT_OUT, 'relinked')),
                         (f'the {SCEN} scene files', os.path.join(BANKS, OPT_OUT, SCEN)), ('the bank files', OUT_BANKS)):
        check_stamp(folder, what, rep)
    rep.append(relax_line())
    cue = pd_cue(a.base)
    pdf = {f['name']: f for f in x5lib.disc_files(pd_disc(a.base))[1]}
    src = {}                                         # each record's source: image.txt
    replace = {}
    for p in sorted(glob.glob(os.path.join(BANKS, OPT_OUT, 'relinked', '*.BIN'))) + ['1ST.BIN']:
        n = os.path.basename(p)
        if n in pdf: replace[n] = module_of(n); src[n] = 'our build (' + _relw(replace[n]) + ')'
    for p in sorted(glob.glob(os.path.join(BANKS, OPT_OUT, 'pd_own', 'X*.BIN'))):   # the PD's own (relink, 17 Nov 2026)
        n = os.path.basename(p); replace[n] = p; src[n] = 'our build (' + _relw(p) + ')'
    # EFFECT.BIN: the PD's 72 blocks with 1ST's addresses and a file id re-pointed (tools/decomp/pd_effects.py; the effect
    # C is S3's code at S3's block layouts, so no switch rebuilds a block here: 9 of the blocks have changed code)
    sys.path.insert(0, HERE)
    import pd_effects
    eff = os.path.join(BANKS, 'effect_pd')
    os.makedirs(eff, exist_ok=True)
    data = pd_effects.make(os.path.join(eff, 'EFFECT.BIN'))
    replace['EFFECT.BIN'] = os.path.join(eff, 'EFFECT.BIN')
    src['EFFECT.BIN'] = 'our build (the PD blocks, ' + str(len(data) // pd_effects.BLOCK) + ', re-pointed: tools/decomp/pd_effects.py)'
    if 'FIX_SPRITES' in on_switches(): pd_art_files(replace, rep, 'PD')      # (core-pd: Rogan's two sprite files, the PD's own, id 41)
    for n in ('CBP41.CHP', 'CBF41.CHP'):
        if n in replace: src[n] = 'the PD disc (' + n + ', Rogan: sprite id set to 41: tools/data/pd_art.py)'
    # the text banks under S3's names: the port's (S3's numbering; the PD's own are in the PD's), by the PD file id in
    # the port file's name (_PT<id>); 1ST loads X5SAMPLE at boot, X001's combat test X5BTL99
    by_id = {f['dirindex']: n for n, f in pdf.items()}
    for n in names.values():
        if n.startswith('_PT') and int(n[3:7], 16) in by_id:
            x5 = by_id[int(n[3:7], 16)]
            if x5 in s3.values():
                replace[x5] = os.path.join(PORT, 'mod', n); src[x5] = f'generated (the port\'s {n})'
    left = sorted(n for n in s3.values() if n.startswith('X5') and n in pdf and n not in replace)
    if left: sys.exit(f'text banks of S3\'s names left in the PD\'s numbering: {left}')
    rename_root(a, replace, rep, DIR_RAML, 'pd')            # (Rename characters: the port's room text with the player's names)
    if 'rename_pd' in str(replace.get('X5DREAM.BIN', '')): src['X5DREAM.BIN'] = "generated (the port's, with the names the build gives the characters)"
    add = {'_BANKL.BIN': os.path.join(LAYER, '_BANKL.BIN'), SC['standalone']['placeholder']:
           os.path.join(OUT_BANKS, SC['standalone']['placeholder'])}
    for n in NEW_FILES[1:]: add[n] = os.path.join(OUT_BANKS, n)
    scenes, missing = scene_files()
    built = dict(scenes)                                   # (each scene file's build, before the link step: image_files)
    scenes.update(link_scenes(scenes, rep))
    stage = stage_files(a.base)
    iso_pd = x5lib.disc_files(pd_disc(a.base))[0]
    os.makedirs(os.path.join(BANKS, 'pd_stage'), exist_ok=True)
    for n, (i, f) in stage.items():                  # the PD's combat stages (PD_STANDALONE.md 9.7), out of the PD disc
        p = os.path.join(BANKS, 'pd_stage', n)
        open(p, 'wb').write(iso_pd.read(f['lba'], f['size']))
        add[n] = p; src[n] = 'the PD disc (' + f['name'] + ')'
    if BPREP in ids: add[BPREP] = os.path.join(OUT_BANKS, BPREP)
    if BSKIP in ids: add[BSKIP] = os.path.join(OUT_BANKS, BSKIP)
    if CART in ids: add[CART] = os.path.join(OUT_BANKS, CART)
    if EMBLEM in ids: add[EMBLEM] = os.path.join(OUT_BANKS, EMBLEM)
    if ITEMS in ids: add[ITEMS] = os.path.join(OUT_BANKS, ITEMS)
    for n in ids:
        if n in add: continue
        add[n] = scenes.get(n) or os.path.join(PORT, 'mod', n)
    for n, p in add.items():
        if n in stage: continue
        if n == BPREP: src[n] = 'our build (the battle preparation screen, HAJUNOMA.SPR of the PD disc as its picture)'; continue
        if n == BSKIP: src[n] = 'our build (Battle Skip\'s overlay)'; continue
        if n == CART: src[n] = 'our build (the cartridge code block)'; continue
        if n == EMBLEM: src[n] = 'our build (the switch emblem)'; continue
        if n == ITEMS: src[n] = 'our build (Extended items\' block)'; continue
        src[n] = ('our build (' + _relw(p) + ')' if n in scenes or n in NEW_FILES else
                  'generated (the port\'s)' if p.startswith(PORT) else 'our build (placeholder)')
    big = max((os.path.getsize(p), n) for n, p in list(replace.items()) + list(add.items())
              if n.startswith('X5') or (n[:1] == '_' and n[2:3] == 'T'))
    if TEXT_AT + big[0] > DIR_RAML: sys.exit(f'{big[1]} ({big[0]} bytes) reaches GFS\'s directory table: cart1st needed')
    rep.append(f'GFS\'s directory table: work RAM-L 0x{DIR_RAML:08X} (the largest text bank, {big[1]}, ends at '
               f'0x{TEXT_AT + big[0]:08X})')
    cart = {n: w for n, w in ((n, cart_words(p)) for n, p in add.items() if n.startswith(SC['pre'][:2] + 'S')) if w}
    if cart: sys.exit('scene files still naming cartridge RAM (SF3X): ' + ', '.join(sorted(cart)))
    rep.append(f'{SCEN} scene files: {len(scenes)} built ({sum(1 for p in scenes.values() if os.sep + "relink" + os.sep in p)} '
               f'relinked), not built (the port\'s, their loads linked to the layer): {missing or "none"}')
    out_dir = os.path.join(IMAGES, a.name or 'pd')
    os.makedirs(out_dir, exist_ok=True)
    tmp = a.out or os.path.join(out_dir, 'SF3 Definitive Standalone PD')      # (--out: the builder's PREFIX, as the S1 / S2 images)
    os.makedirs(os.path.dirname(os.path.abspath(tmp)), exist_ok=True)
    english_base(replace, 'PD', rep)
    jp_font_banks(rep, 'pd', x5lib.DISCS[pd_disc(a.base)], replace, add)       # (Japanese English text font)
    build_disc.build(cue, tmp, replace, add, repack=False)
    rep.append(f'base: {cue}')
    order_root_pd(tmp + ' (Track 1).bin', tmp + ' (Track 2).bin', ids, holes, s3, SC['standalone']['placeholder'])
    rep.append(f'image: {tmp}.cue ({len(replace)} PD files replaced, {len(add)} added)')
    at_id = {i: n for n, i in ids.items()}
    recs = []
    for i in range(2, max(at_id) + 1):
        n = at_id.get(i) or s3[i]
        recs.append((i, n, f'our build (placeholder; S3-only name)' if i in holes else src.get(n) or 'the PD disc'))
    kinds = collections.Counter(s.split(' (')[0] for i, n, s in recs)
    rep.append('provenance (every record; no S3 file read, no S3 byte): ' + ', '.join(f'{k} {v}' for k, v in sorted(kinds.items())))
    rep.append(image_files_line(out_dir, {**replace, **add}, built, image=tmp))
    rep += [f'  {i} {n}: {s}' for i, n, s in recs]
    open(os.path.join(out_dir, 'image.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(r for r in rep if not r.startswith('  ')))


def order_root_pd(track1, track2, ids, holes, s3, placeholder):
    """the root directory in S3's order (as order_root): the PD's record of S3's name, the port's file, the layer or the
    bank file at their ids, a record of S3's name on the placeholder's sectors in the other places. Written at the end of
    Track 1 when it outgrows the base's root (the volume size, the path tables and CDDA2's extent follow)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import build_disc
    raw = bytearray(open(track1, 'rb').read())
    t1 = build_disc.Track1.__new__(build_disc.Track1); t1.raw = raw
    pvd = bytearray(t1.user(16))
    root = pvd[156:190]
    lba, size = build_disc.rec_extent(root), build_disc.rec_size(root)
    recs = build_disc.records(t1, lba, size)
    by = {build_disc.rec_name(r).split(b';')[0].decode('latin1'): r for r in recs[2:]}
    at_id = {i: n for n, i in ids.items()}
    ph = by[placeholder]
    out = recs[:2]
    for i in range(2, max(at_id) + 1):
        if i in at_id: out.append(by[at_id[i]])
        elif i in holes: out.append(build_disc.make_record(ph, build_disc.iso_name(s3[i]), build_disc.rec_extent(ph),
                                                           build_disc.rec_size(ph)))
        else: out.append(by[s3[i]])
    have = (size + 2047) // 2048
    secs = build_disc.pack_dir(out)
    if len(secs) > have:                              # at the end of Track 1
        lba, have = t1.nsect(), len(secs)
    dsize = len(secs) * 2048
    out[0] = build_disc.set_extent_size(out[0], lba, dsize)
    out[1] = build_disc.set_extent_size(out[1], lba, dsize)
    t1_secs = max(t1.nsect(), lba + len(secs))
    for k, r in enumerate(out):                       # CDDA2 -> Track 2's first audio sector (after its pregap)
        if build_disc.rec_name(r).split(b';')[0] == b'CDDA2':
            out[k] = build_disc.set_extent_size(r, t1_secs + build_disc.PREGAP, build_disc.rec_size(r))
    secs = build_disc.pack_dir(out)
    for k in range(have):
        t1.write(lba + k, secs[k] if k < len(secs) else b'')
    pvd[156:190] = build_disc.set_extent_size(root, lba, dsize)
    vol = t1.nsect() + os.path.getsize(track2) // build_disc.SECTOR
    pvd[80:88] = struct.pack('<I', vol) + struct.pack('>I', vol)
    t1.write(16, bytes(pvd))
    lpt = struct.unpack('<I', pvd[140:144])[0]; mpt = struct.unpack('>I', pvd[148:152])[0]
    pl_ = bytearray(t1.user(lpt)); pl_[2:6] = struct.pack('<I', lba); t1.write(lpt, bytes(pl_))
    pm = bytearray(t1.user(mpt)); pm[2:6] = struct.pack('>I', lba); t1.write(mpt, bytes(pm))
    open(track1, 'wb').write(t1.raw)
    print(f'root directory in S3\'s order: {len(out)} records ({len(holes)} placeholders), {len(secs)} sectors at {lba}')


# ---- the image -----------------------------------------------------------------------------------------------------
def scene_files():
    """{port file name: the S1 build to put on the disc}: the relinked build where relink.py made one, else the packed
    hybrid (Work/banks/new_opt/S1), else the port's own file (listed: its loads go to SF3X's cartridge thunks)"""
    idx = json.load(open(os.path.join(WORK, 'decomp_build', SCEN, 'originals', 'index.json')))
    b = os.path.join(BANKS, OPT_OUT, SCEN)
    out, missing = {}, []
    for x1, v in idx.items():
        pn = os.path.basename(v['file'])
        r, p = os.path.join(b, 'relink', x1), os.path.join(b, x1)
        if os.path.exists(r): out[pn] = r
        elif os.path.exists(p): out[pn] = p
        else: missing.append(x1)
    return out, missing


def cart_words(path):
    """4-aligned words naming SF3X's code in cartridge RAM: the thunks and scene API (0x02431200-0x024313BF), S1's
    transplanted engine functions and data (0x02718000-0x027191DF). (Other words in that range are coordinates and
    such: 0x02700000 is 39.0 in 16.16)"""
    d = open(path, 'rb').read()
    return [(0x0605E000 + o, v) for o in range(0, len(d) - 3, 4)
            for v in [struct.unpack_from('>I', d, o)[0]] if 0x02431200 <= v < 0x024313C0 or 0x02718000 <= v < 0x027191E0]


def end_table_link(scenes, ids, rep):
    """S1's X1ENDING clip table (23 Nov 2026): the port's file has one placeholder id in every pair (the ending's clip of
    the old unified disc); with FILM_END_S1 each pair names its clip's file on this image (the disc's order: S1's file n
    is END<n - 0x77>.CPK, put at ids[films.END_AT]), else the first pair ends the table (-1): the loop plays nothing and
    the ending goes on to its credits. SCENES gets a copy (Work/banks/s1link) of the file"""
    idx = json.load(open(os.path.join(WORK, 'decomp_build', SCEN, 'originals', 'index.json')))
    n = next((os.path.basename(v['file']) for x, v in idx.items() if x == 'X1ENDING.BIN'), None)
    if n not in scenes: sys.exit('S1 X1ENDING.BIN is not among the scene files')
    d = bytearray(open(scenes[n], 'rb').read())
    got, orig = films.end_table(bytes(d)), films.end_table(films.disc_file('S1', 'X1ENDING.BIN'))
    if not got or not orig:
        sys.exit(f'S1 X1ENDING: the clip table was not found as expected (port file {got and hex(got[0])}, disc {orig and hex(orig[0])})')
    if [p for _, p in got[1]] != [p for _, p in orig[1]]: sys.exit("S1 X1ENDING: the port's clip table differs from the disc's")
    on = 'FILM_END_S1' in on_switches()
    for k, (i, _) in enumerate(orig[1]):
        struct.pack_into('>I', d, got[0] + 8 * k, ids[films.END_AT % (i - films.END_ID0 + 1)] if on else
                         0xFFFFFFFF if k == 0 else got[1][k][0])
    d_out = os.path.join(BANKS, SCEN.lower() + 'link')
    os.makedirs(d_out, exist_ok=True)
    scenes[n] = os.path.join(d_out, n)
    open(scenes[n], 'wb').write(d)
    rep.append(f"S1 X1ENDING: the clip table at {0x0605E000 + got[0]:08X} " +
               (f"names the clips' files on this image ({ids[films.END_AT % 1]}-{ids[films.END_AT % 33]})" if on else
                "has its first pair -1: no clip plays (FILM_END_S1 off)"))


def end_table_cut_s2(scenes, rep):
    """S2's X1ENDING clip table cut (4 Dec 2026, s2end): the scene's calls to the movie player (X049, S2's code at 0x0605F0xx)
    name file id 0x78 itself (S2's EDCPK.DAT) and take a (start sector, end mark) pair per clip from the table at 0x06061498
    until a start of -1. No build carries EDCPK.DAT (no plan names it), so on the all-in-one 0x78 is S1/S2's CBP16.CHP (a
    battle chip file: garbage blocks beside the credits, syn2) and on S2's Standalone it is an S3 file. The first pair takes -1:
    the loop plays nothing and the ending goes on to its credits (the owner, 20 Nov: only S3's ending film plays in the
    Synchronology). SCENES gets a copy (Work/banks/s2link) of the file"""
    idx = json.load(open(os.path.join(WORK, 'decomp_build', SCEN, 'originals', 'index.json')))
    n = next((os.path.basename(v['file']) for x, v in idx.items() if x == 'X1ENDING.BIN'), None)
    if n not in scenes: sys.exit('S2 X1ENDING.BIN is not among the scene files')
    d = bytearray(open(scenes[n], 'rb').read())
    at = 0x06061498 - 0x0605E000
    pairs = [struct.unpack_from('>II', d, at + 8 * k) for k in range(40)]
    ends = [k for k, (a, _) in enumerate(pairs) if a == 0xFFFFFFFF]
    if not ends or pairs[0][0] != 0x42C or pairs[0][1] != 0x82:
        sys.exit(f'S2 X1ENDING: the clip table at 06061498 is not as expected (first pair {pairs[0][0]:#x}/{pairs[0][1]:#x}, ends {ends})')
    struct.pack_into('>I', d, at, 0xFFFFFFFF)
    d_out = os.path.join(BANKS, SCEN.lower() + 'link')
    os.makedirs(d_out, exist_ok=True)
    scenes[n] = os.path.join(d_out, n)
    open(scenes[n], 'wb').write(d)
    rep.append(f"S2 X1ENDING: the clip table at 06061498 has its first pair -1 (its {ends[0]} clips of EDCPK.DAT, file 0x78, "
               "which no build carries): no clip plays")


def link_scenes(scenes, rep):
    """the words naming SF3X's cartridge code in the built S1 scene files, linked to what replaces it (12 Nov 2026):
    the battle headers' terrain slots 37-40 and the three S1 battle functions the scenes call to S1's own code in S1's
    X007 and X013 builds (`banks`: s1_functions.json); SF3X's loader thunks and the field functions the layer has in C,
    where original code the packed files keep still names them (X1BTL101, X1BTL103), to the layer's entry points
    (banks_map.h). A copy of each file changed: Work/banks/s1link. {port file name: path}"""
    syms = {m.group(1): int(m.group(2), 16) for m in re.finditer(r'#define BANKSYM_(\w+) 0x([0-9A-F]{8})',
                                                                  open(os.path.join(LAYER, 'banks_map.h')).read())}
    if SCEN == 'S1':
        fns = {int(k, 16): v for k, v in json.load(open(os.path.join(OUT_BANKS, 's1_functions.json'))).items()}
        to = {**fns, **{a: syms[n] for a, n in S1_CART_LAYER.items()}}
    else:                                          # SF3X's loader thunks for S2 (source 0, banks.h BANK_THUNK_S2), the PD
        src, set_ = (2, 'pd') if SCEN == 'PD' else (0, 's2')   # (source 2, BANK_THUNK_PD; 16 Nov 2026)
        to = {0x02431200 + 8 * (8 * src + r): syms[n if n.startswith('bank_') else f'bank_{set_}_{n}'] for r, n in enumerate(
            ('file_load_cb', 'file_load_whole_cb', 'file_load', 'file_load_part', 'file_load_wait',
             'file_load_part_wait', 'bank_force_list', 'voice_play'))}
    d_out = os.path.join(BANKS, SCEN.lower() + 'link')
    os.makedirs(d_out, exist_ok=True)
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'port'))
    import items as port_items
    idx = json.load(open(os.path.join(WORK, 'decomp_build', SCEN, 'originals', 'index.json')))
    x1_of = {os.path.basename(v['file']): x1 for x1, v in idx.items()}
    out, count, treasure = {}, {}, {}
    # the battle files' slots (12 bytes each from 0x0605E000) as the battle block's BANK_BT_SLOTS_40 says: S3's engine
    # calls slots up to 44; with the flag every battle file of the bank ends them at 40, without it every one has 41-44
    rows_ = json.load(open(os.path.join(PORT, 'scenes.json'), encoding='utf-8'))['banks'][str(SC['bank'])]['rows']
    short = bool(SC.get('battles') and SC['battles']['rules'] & BT_SLOTS_40)
    for x1, v in idx.items():
        if not any(int(rows_[r]['chp'], 16) for r in v['rows']): continue
        p = scenes.get(os.path.basename(v['file']))
        d = open(p, 'rb').read(0x220) if p else b''
        has = [d[12 * k:12 * k + 8] == STUB for k in (40, 41, 42, 43, 44)]
        if p and (not has[0] or any(has[1:]) != (not short) or len(set(has[1:])) != 1):
            sys.exit(f'{x1}: battle file slots 40-44 {has}, the battle block says ' + ('40 the last' if short else 'all'))
    sys.path.insert(0, HERE)
    import hdrfix
    hdr_n, hdr_files, hdr_left = 0, 0, []
    guide = guide_rows() if SCEN == 'S1' and 'S1_TOWN_GUIDE' in on_switches() else {}
    guided = []
    for n, p in scenes.items():
        relinked = os.sep + 'relink' + os.sep in p
        kept = S1_KEPT_ITEM_SITES.get(x1_of.get(n), ()) if SCEN == 'S1' and not relinked else ()
        if kept:                                   # S1 item ids in original code a packed file keeps (its C's
            d = bytearray(open(p, 'rb').read())    # BANK_ITEM_S1 isn't compiled there): the pool word, checked
            for at in kept:
                o = at - 0x0605E000
                v = struct.unpack_from('>H', d, o)[0]
                refs = [k for k in range(0, len(d) - 1, 2) if struct.unpack_from('>H', d, k)[0] >> 12 == 9
                        and k + 4 + 2 * (struct.unpack_from('>H', d, k)[0] & 0xFF) == o]
                if v not in ITEM_REMAP or len(refs) != 1:
                    sys.exit(f'{x1_of[n]} {at:08X}: {v:#x}, {len(refs)} mov.w: not the S1 item site expected')
                struct.pack_into('>H', d, o, ITEM_REMAP[v])
            p = os.path.join(d_out, n)
            open(p, 'wb').write(d)
            out[n] = p
        d = bytearray(open(p, 'rb').read())
        fixed = ()
        if not relinked and SCEN in ('S1', 'S2'):    # (wtr1, 10 Dec 2026) the light vector's reads in original code a packed file keeps
            d2, fixed, left = hdrfix.patch(bytes(d))   # (the S2-layout +0x44/46/48; the C names the converted maps' +8: map_header.h)
            if fixed: d, hdr_n, hdr_files = bytearray(d2), hdr_n + len(fixed), hdr_files + 1
            hdr_left += [f'{x1_of.get(n, n)} {a:08X}' for a in left]
        w = cart_words(p)
        for o, v in w:
            if v in to:
                struct.pack_into('>I', d, o - 0x0605E000, to[v]); count[v] = count.get(v, 0) + 1
        # the treasure rows' S1 items (the event table, header +0x0C) with the registry's ids
        k = port_items.remap_treasure(d, 0x0605E000, {a: b for a, b in ITEM_REMAP.items()})
        if k: treasure[n] = k
        g = guide.get(x1_of.get(n))
        if g:
            d = guide_append(d, g, x1_of[n])
            guided.append(f'{x1_of[n]} {len(g)}')
        if not any(v in to for o, v in w) and not k and not kept and not fixed and not g: continue
        q = os.path.join(d_out, n)
        open(q, 'wb').write(d)
        out[n] = q
    if guide:
        miss = sorted(set(guide) - {g.split()[0] for g in guided})
        if miss: sys.exit(f'S1_TOWN_GUIDE: no scene file for {miss}')
        rep.append(f'S1_TOWN_GUIDE: places appended to {len(guided)} S1 town files ({", ".join(guided)})')
    if hdr_n or hdr_left:
        rep.append(f'{SCEN} scene files: {hdr_n} map-header light reads in original code moved to the converted maps offsets, '
                   f'{hdr_files} files (hdrfix.py)' + (f'; reads of the old offsets in a form it does not patch: {hdr_left}' if hdr_left else ''))
    rep.append(f'{SCEN} scene files linked: {len(out)} files, ' + ', '.join(f'{v:08X} -> {to[v]:08X} x{c}'
                                                                      for v, c in sorted(count.items()))
               + f'; treasure rows with {SCEN}\'s own items to the registry\'s ids: {treasure}')
    return out


IMAGE_FILES = 'image_files.json'
CODE_NAME = re.compile(r'(?:_S[12]|_PD)?(1ST|X\d{3})\.BIN$')     # an engine module, or a scenario's own build of one


def _under(p):
    """P relative to BANKS ('/'-separated), None when it is elsewhere (the port, the disc's own files)"""
    try: r = os.path.relpath(os.path.abspath(p), os.path.abspath(BANKS))
    except ValueError: return None
    return None if r.startswith('..') else r.replace(os.sep, '/')


def _stage_flags(folder):
    """a stage's flags on top of hybrid.py's: its cflags.txt (write_cflags), else its stamp (the switch-on scene builds:
    their HYBRID_EXTRA_CFLAGS are the stamp's flags), else none (the option-off builds)"""
    for n in ('cflags.txt', 'flags.txt'):
        p = os.path.join(BANKS, folder, n)
        if os.path.exists(p): return open(p, encoding='utf-8').read().split(), n
    return [], None


def code_build(name, path):
    """(the stage's folder, how the file is laid out, its map) of a file the image takes from a build, else None: 'relinked'
    (the functions laid out afresh: the map gives each one's address), 'packed' (every function at the original's address),
    'linked' (an overlay linked normally: its link map), 'driver' (SOUND.ENV from decomp/drv68k)"""
    r = _under(path)
    if r is None: return None
    parts, base = r.split('/'), os.path.basename(r)
    if r == 'layer/_BANKL.BIN' or (len(parts) == 3 and parts[0] == 'layer' and base == '_BANKL.BIN'):
        return os.path.dirname(r), 'linked', os.path.dirname(r) + '/layer.map'
    if parts[0] == 'campsel' and base == '_CAMPSEL.BIN': return 'campsel', 'linked', 'campsel/campsel.map'
    if base == BPREP:                                             # (the battle preparation screen: each directory's own, its picture in it)
        st = parts[0] if parts[0] == 'bprep_s3' else parts[0] + '/bprep'
        return st, 'linked', st + '/bprep.map'
    if base == EMBLEM:                                            # (the switch emblem: the root's, emblem_s3)
        st = parts[0] if parts[0] == 'emblem_s3' else parts[0] + '/emblem'
        return st, 'linked', st + '/emblem.map'
    if parts[0] == 'bestiary_s3' and base == 'X004.BIN': return 'bestiary_s3', 'linked', 'bestiary_s3/bestiary.map'   # (S3's own overlay: bestiary_s3)
    if parts[0] == 'effect_pd' and base == 'EFFECT.BIN': return parts[0], 'disc', None   # (the PD's own blocks re-pointed:
    if parts[0].startswith('effect_') and base == 'EFFECT.BIN': return parts[0], 'packed', None   # pd_effects.py, no C)
    if parts[0].startswith('sound_') and base == 'SOUND.ENV': return parts[0], 'driver', None
    if len(parts) >= 3 and parts[0] in (OPT_OUT, NEWOUT):
        if parts[1] in ('relinked', 'modules_cart', 'modules_high'): return '/'.join(parts[:2]), 'relinked', r + '.map'
        if parts[1] == 'pd_own': return '/'.join(parts[:2]), 'packed', None
        if parts[2] == 'relink': return '/'.join(parts[:2]), 'relinked', r + '.map'
        if base.startswith('X1'): return '/'.join(parts[:2]), 'packed', None
    if len(parts) >= 2 and parts[0] in {s['out'] for s in SCENARIOS.values()}:
        if parts[1] == 'bestiary' or base in BESTIARY_FILE.values():
            return parts[0] + '/bestiary', 'linked', parts[0] + '/bestiary/bestiary.map'
    return None


def image_files(out_dir, files, built=None, scenario=None, image=None, image_step=None):
    """(26 Nov 2026, the build record: SF3PC's request 21) OUT_DIR/image_files.json, which the builder's record
    (<image>.sf3sync.json, recipes.write_record) carries: for every file of FILES {name on the image: its path} that a
    build made, the stage (its folder under BANKS, its flags on top of hybrid.py's own: _stage_flags), how it is laid out
    (code_build) with its map's path and SHA-1, the file's SHA-1, and one digest of the flags and the map. A file the bank
    or link step changed after its build (the scenarios' own module builds and X002's item rows: `banks`; S1's
    cartridge words, the treasure rows: link_scenes) names that build (BUILT {name: the build's path}, else a module of
    the bank files folder is the relinked module's). The port's data files and the disc's own are not listed.
    (26 Nov 2026, SF3PC's request 26) IMAGE (the image's path without " (Track 1).bin"): the SHA-1 is of the file's bytes
    on the image. A step on the image after its files were written (IMAGE_STEP names it: the space step, which rewrites
    the voice table of S1's five HQ scene files) leaves other bytes than PATH's; such a file's image bytes are kept as
    OUT_DIR/after_image_step/<name>, `changed_after` names that copy and `image_step` the step"""
    import hashlib
    sha = lambda p: hashlib.sha1(open(p, 'rb').read()).hexdigest()
    on_image = None
    if image:
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
        import iso
        disc = iso.Iso(image + ' (Track 1).bin')
        ents = {e['name']: e for e in disc.walk()}
        on_image = lambda n: (disc.read(ents[n]['lba'], ents[n]['size']) if n in ents else None)
    extra = os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()
    try:
        sys.path.insert(0, HERE)
        import hybrid
        base_cflags = [f for f in hybrid.CFLAGS if f not in extra]
    except Exception:
        base_cflags = None
    stages, out = {}, {}
    for n, p in sorted(files.items()):
        src = (built or {}).get(n) or p
        r = _under(src)
        m = CODE_NAME.match(os.path.basename(src))
        if r and m and r.split('/')[0] in {s['out'] for s in SCENARIOS.values()} and os.path.basename(src) not in BESTIARY_FILE.values():
            src = os.path.join(BANKS, OPT_OUT, 'relinked', m.group(1) + '.BIN')     # (the bank step's copy of a module)
        cb = code_build(n, src)
        if not cb: continue
        folder, kind, mp = cb
        if folder not in stages:
            fl, how = _stage_flags(folder)
            stages[folder] = {'flags': fl, 'from': how}
        e = {'stage': folder, 'layout': kind, 'build': _under(src), 'sha1': sha(p)}
        if os.path.normcase(os.path.abspath(src)) != os.path.normcase(os.path.abspath(p)):
            e['changed_after'] = _under(p) or os.path.basename(p)
        x = on_image(n) if image else None
        if x is not None and hashlib.sha1(x).hexdigest() != e['sha1']:
            keep = os.path.join(out_dir, 'after_image_step', *n.split('/'))
            os.makedirs(os.path.dirname(keep), exist_ok=True)
            open(keep, 'wb').write(x)
            e['sha1'] = hashlib.sha1(x).hexdigest()
            e['changed_after'] = _under(keep) or keep.replace(os.sep, '/')
            e['image_step'] = image_step or 'a step on the image'
        if mp and os.path.exists(os.path.join(BANKS, mp)):
            e['map'], e['map_sha1'] = mp, sha(os.path.join(BANKS, mp))
        e['digest'] = hashlib.sha1((' '.join(stages[folder]['flags']) + '|' + kind + '|' + e.get('map_sha1', '')).encode()).hexdigest()
        out[n] = e
    rec = {'format': 1, 'banks': os.path.abspath(BANKS), 'scenario': scenario or SCEN,
           'base_cflags': base_cflags, 'stages': stages, 'files': out}
    os.makedirs(out_dir, exist_ok=True)
    with open(os.path.join(out_dir, IMAGE_FILES), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(rec, f, indent=1)
    return rec


def image_files_line(*args, **kw):
    """image_files, its line for image.txt; a failure there is said, not fatal (the image is written already)"""
    try:
        fr = image_files(*args, **kw)
        later = sorted(n for n, e in fr['files'].items() if e.get('image_step'))
        return (f'{IMAGE_FILES}: {len(fr["files"])} built files, {len(fr["stages"])} stages' +
                (f'; {len(later)} changed on the image after it was written ({", ".join(later)}): their image bytes kept '
                 f'in after_image_step/' if later else ''))
    except Exception as e:
        return f'{IMAGE_FILES}: NOT WRITTEN ({type(e).__name__}: {e})'


def image(a):
    if 'standalone' in SC: return image_pd(a)
    if ALL: return image_all(a)
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib, build_disc
    pl = json.load(open(os.path.join(OUT_BANKS, 'plan.json')))
    ids, reuse = pl['ids'], set(pl['reuse'])
    s3 = dict(s3_files())
    rep = []
    replace = {}
    # the stages' switches (15 Nov 2026): each stage the image takes was built with this run's flags, or the image stops
    for what, folder in (('the packed modules', os.path.join(BANKS, OPT_OUT, 'modules')),
                         ('the relinked modules', os.path.join(BANKS, OPT_OUT, 'relinked')),
                         (f'the {SCEN} scene files', os.path.join(BANKS, OPT_OUT, SCEN)), ('the bank files', OUT_BANKS)):
        check_stamp(folder, what, rep)
    rep.append(relax_line())
    # every engine module a switch that is on tests must be in the relinked set (1ST: the packed build): a module that
    # stays the disc's would silently lack the switch
    sys.path.insert(0, HERE)
    import option_index
    done = {m['module'] for m in json.load(open(os.path.join(BANKS, OPT_OUT, 'relinked', 'manifest.json')))} | {'1ST'}
    idx_ = option_index.index()
    lack = {n: sorted(set(idx_.get(n, {}).get('modules', [])) - done) for n in on_switches()}
    lack = {n: m for n, m in lack.items() if m}
    if lack: sys.exit('modules not relinked with their switches (the image would lack them): ' +
                      '; '.join(f'{n}: {" ".join(m)}' for n, m in sorted(lack.items())) +
                      '. See new_opt/relinked build log (relink: "NOT RELINKED")')
    for p in sorted(glob.glob(os.path.join(BANKS, OPT_OUT, 'relinked', '*.BIN'))) + ['1ST.BIN']:
        n = os.path.basename(p)
        if n in s3.values(): replace[n] = module_of(n)
    for n in ('X002.BIN', 'X003.BIN', 'X011.BIN', 'X021.BIN', 'X026.BIN', 'ITEM_CG.DAT'):   # with the scenarios' own
        if os.path.exists(os.path.join(OUT_BANKS, n)): replace[n] = os.path.join(OUT_BANKS, n)  # items (`banks`)
    s3sc = os.path.join(BANKS, NEWOUT, 'S3')                    # S3's scene files (option off: the same as on)
    for i, n in s3.items():
        if n.startswith('X1') and i not in reuse and os.path.exists(os.path.join(s3sc, n)): replace[n] = s3_scene(n)
    add = {'_BANKL.BIN': os.path.join(LAYER, '_BANKL.BIN')}
    for n in NEW_FILES[1:]: add[n] = os.path.join(OUT_BANKS, n)
    if SCEN in BESTIARY_FILE and BESTIARY_FILE[SCEN] in ids:    # the HQ Bestiary (`banks` with the switch)
        add[BESTIARY_FILE[SCEN]] = os.path.join(OUT_BANKS, BESTIARY_FILE[SCEN])
    for n in (S2_BOOK_X025, S2_BOOK_FACE):                      # Scenario 2's HQ bookcase (`banks` with FIX_S2_BOOKCASE)
        if n in ids: add[n] = os.path.join(OUT_BANKS, n)
    if SPBK in ids:                                             # the specials block (`banks` with EXTENDED_SPECIALS)
        add[SPBK] = os.path.join(OUT_BANKS, SPBK)
        rep.append(f'{SPBK}: the specials block at file {ids[SPBK]} (x002_main loads it: -DSPEC_BLOCK_FILE={SPBK_ID})')
    if MBANK in ids:                                            # the monster bank (`banks` with WIDE_MONSTER_IDS)
        add[MBANK] = os.path.join(OUT_BANKS, MBANK)
        rep.append(f'{MBANK}: the monster bank at file {ids[MBANK]} (x012_battle_deploy reads a battle\'s slot of it: '
                   f'-DMON_BANK_FILE={MBANK_ID})')
    if BPREP in ids:                                            # the battle preparation screen (`banks` with BATTLE_PREP)
        add[BPREP] = os.path.join(OUT_BANKS, BPREP)
        rep.append(f'{BPREP}: the battle preparation screen at file {ids[BPREP]} (x002_main loads it: -DBPREP_FILE={BPREP_ID})')
    if BSKIP in ids:                                            # Battle Skip (`banks` with MENU_BATTLE_SKIP)
        add[BSKIP] = os.path.join(OUT_BANKS, BSKIP)
        rep.append(f'{BSKIP}: Battle Skip\'s overlay at file {ids[BSKIP]} (x007_battle reads it: -DBSKIP_FILE={BSKIP_ID})')
    if CART in ids:                                             # the cartridge code block (`banks` with CART_CODE)
        add[CART] = os.path.join(OUT_BANKS, CART)
        rep.append(f'{CART}: the cartridge code block at file {ids[CART]} (x002_main loads it: -DCART_CODE_FILE={CART_ID})')
    if EMBLEM in ids:                                           # the switch emblem (`banks` with SYNC_EMBLEM)
        add[EMBLEM] = os.path.join(OUT_BANKS, EMBLEM)
        rep.append(f'{EMBLEM}: the switch emblem at file {ids[EMBLEM]} (x002_main loads it: -DEMBLEM_FILE={EMBLEM_ID})')
    if ITEMS in ids:                                            # (xit2) Extended items' block (`banks` with EXTENDED_ITEMS)
        add[ITEMS] = os.path.join(OUT_BANKS, ITEMS)
        rep.append(f'{ITEMS}: Extended items\' block at file {ids[ITEMS]} (x002_main reads it: -DITEM_BLOCK_FILE={ITEMS_ID})')
    add.update(pl.get('port_files', {}))
    # the own title (BANKS_OWN_TITLE, 20 Nov 2026): the scenario's own LOGO.SPR in S3's place (its title code draws it); the films
    # chosen (films.py: the first opening and logo in S3's places, the others at their ids, plan's `fixed`), all from
    # the player's discs
    fdir = os.path.join(BANKS, 'films_' + SCEN.lower())
    if own_title():                                  # (S3's title code draws S3's own)
        replace['LOGO.SPR'] = films.write(SCEN, films.TITLE_LOGO[0], fdir)
        rep.append(f'the title\'s logo: {SCEN}\'s {films.TITLE_LOGO[0]} in S3\'s place (file {films.TITLE_LOGO[1]:#x})')
    f_rep, f_add, f_lines = films.placement(on_switches(), fdir)
    for n in f_add:
        if ids.get(n) != FILM_ID + [x for x, _, _ in film_extras()].index(n):
            sys.exit(f'films: {n} is file {ids.get(n)} in the plan, not the id X002 was built with (run `banks` again)')
    replace.update(f_rep); add.update(f_add); rep += f_lines
    for src, n in films.end_names() if end_files() else ():      # S1's ending clips (FILM_END_S1): each at its own id
        if n not in ids: sys.exit(f'films: {n} is not in the plan (run `banks` again)')
        add[n] = films.end_clip(on_switches(), 'S1', src, fdir, n)
    if end_files():
        rep.append(f"films: S1's ending: {len(end_files())} clips ({sum(os.path.getsize(add[n]) for n in end_files()) / 2**20:,.1f} MiB) "
                   f"as {end_files()[0]}-{end_files()[-1]}, files {ids[end_files()[0]]}-{ids[end_files()[-1]]}")
    scenes, missing = scene_files()
    built = dict(scenes)                                   # (each scene file's build, before the link step: image_files)
    scenes.update(link_scenes(scenes, rep))
    if SCEN == 'S1': end_table_link(scenes, ids, rep)
    if SCEN == 'S2': end_table_cut_s2(scenes, rep)
    for n in ids:
        if n in add or n == S2_BOOK_TEXT: continue                # (the bookcase's text bank: after the text steps)
        add[n] = scenes.get(n) or os.path.join(PORT, 'mod', n)
    art = pl.get('art_files', {})                          # (the art pass, 27 Nov 2026: the kept looks' models, S3's sprite
    lack = sorted(n for n in art if n not in ids)          # entries; as the all-in-one's all_dirs)
    if lack: sys.exit(f'{SCEN}: the art pass\'s files {lack} have no id in the plan')
    add.update(art)
    import added_lines                                     # the project's lines of the switches on (data/text, 17 Nov 2026)
    lines, lrep = added_lines.banks(SCEN, text_switches(), add, os.path.join(BANKS, 'text_' + SCEN.lower()))
    add.update(lines); rep += lrep
    tb, trep = item_text_banks(add, a.base)
    add.update(tb); rep += trep
    lb, lrep = leaders_speak_banks(add)                    # (after the item text: its room kept first)
    add.update(lb); rep += lrep
    sl_, slrep = sync_lines_banks(add)                     # (the Synchronology's own lines, after the other text steps)
    add.update(sl_); rep += slrep
    mb_, mrep = map_anims(add)                             # (the map files' texture animations: S1's and S2's)
    add.update(mb_); rep += mrep
    nb, nrep = art_names(add, SCEN, os.path.join(BANKS, 'artnames_' + SCEN.lower()))   # (the art pass's names, within the
    add.update(nb); rep += nrep                                                        # table's place as the steps above)
    pb, prep = place_names_banks(add)                      # (the scenario's own place names at 0x20A + row, after the text steps)
    add.update(pb); rep += prep
    if S2_BOOK_TEXT in ids: add.update(s2_book_text(add, rep))   # (Scenario 2's HQ bookcase: from the bank the steps leave)
    # GFS's directory table (banks.h): work RAM-L from DIR_RAML when every text bank ends before it; else, the port's
    # long banks laid out tight (17 Nov 2026), from DIR_HIGH when every bank then ends by it and the disc's files fit its
    # entries (Definitive S2 from the translation); else the cartridge, the banks as they are
    entries = max(ids.values()) + 1                       # the root's records: '.', '..' and ids 2 ... (order_root)
    room, size, big = text_room(a.base, add)
    at, step = DIR_RAML, None
    if not room:
        trep = []
        tight = text_tight(add, trep)
        high, hsize, hbig = text_room(a.base, {**add, **tight}, DIR_HIGH)
        if tight and high and entries <= dir_entries(DIR_HIGH):
            add.update(tight)
            rep += trep
            at, step, size, big = DIR_HIGH, 'high1st', hsize, hbig
        else:
            at, step = DIR_CART, 'cart1st'
            if tight: rep.append(f'the tight text banks leave the table no room in work RAM-L (the largest, {hbig}, ends at '
                                 f'0x{TEXT_AT + hsize:08X}; {entries} entries, {dir_entries(DIR_HIGH)} after 0x{DIR_HIGH:08X})')
    if step:
        p = os.path.join(BANKS, OPT_OUT, DIR_1ST[step][0], '1ST.BIN')
        if not os.path.exists(p): sys.exit(f'{p}: the text banks leave no room before 0x{DIR_RAML:08X}: run `{step}` first')
        # (16 Nov 2026: cart1st had no stamp, so S1's and S2's images took a 1ST of 14 Nov whatever the run's switches)
        check_stamp(os.path.dirname(p), f'the 1ST for the table\'s place ({step})', rep)
        replace['1ST.BIN'] = p
    if entries > dir_entries(at): sys.exit(f'the disc has {entries} files counting the root\'s two, GFS\'s directory '
                                           f'table at 0x{at:08X} holds {dir_entries(at)}')
    rep.append(f'GFS\'s directory table: ' + (f'the RAM CARTRIDGE 0x{DIR_CART:08X} (the largest text bank, {big}, ends at '
                                              f'0x{TEXT_AT + size:08X}, past 0x{DIR_RAML:08X}): the image needs the '
                                              f'cartridge (1ST built with BANK_DIR_ON_CART)' if at == DIR_CART else
                                              f'work RAM-L 0x{at:08X} (the largest text bank, {big}, ends at '
                                              f'0x{TEXT_AT + size:08X}' + ('; 1ST built with BANK_DIR_HIGH)' if step else ')'))
               + f', {entries} entries of {dir_entries(at)}')
    extra_files(a, replace, rep)
    rename_root(a, replace, rep, None if at == DIR_CART else at)   # (Rename characters: S3's room text with the player's names)
    cart = {n: cart_words(p) for n, p in scenes.items()}
    cart = {n: w for n, w in cart.items() if w}
    rep.append(f'{SCEN} scene files: {len(scenes)} built ({sum(1 for p in scenes.values() if os.sep + "relink" + os.sep in p)} '
               f'relinked), not built (the port\'s own, SF3X\'s calls): {missing or "none"}')
    rep.append(f'built {SCEN} scene files with words naming cartridge RAM: {len(cart)}' +
               ''.join(f'\n  {n}: ' + ' '.join(f'{o:08X}={v:08X}' for o, v in w[:6]) + (' ...' if len(w) > 6 else '')
                       for n, w in sorted(cart.items())))
    out_dir = os.path.join(IMAGES, a.name or SCEN.lower())
    os.makedirs(out_dir, exist_ok=True)
    tmp = a.out or os.path.join(out_dir, f'SF3 Complete {SCEN}')      # (--out: the builder's image, 16 Nov 2026)
    english_base(replace, 'S3', rep)
    jp_font_banks(rep, SCEN, base_bin(a.base), replace, add)       # (Japanese English text font)
    build_disc.build(base_cue(a.base), tmp, replace, add, repack=False, layout=True)     # (P13) files where their reads happen
    rep.append(f'base: {base_cue(a.base)}')
    order_root(tmp + ' (Track 1).bin', ids, reuse, s3)
    rep.append(f'image: {tmp}.cue ({len(replace)} S3 files replaced, {len(add)} added)')
    if SCEN == 'S1':                       # (26 Nov 2026, space-2) S1's voice file trimmed to its nine clips: a fixed step
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
        import space_share
        before = os.path.getsize(tmp + ' (Track 1).bin') // 2352
        space_share.run(tmp, only=('voice',), log=lambda t: (print(t), rep.append('space: ' + t) if not t.startswith('  ') else None))
        after = os.path.getsize(tmp + ' (Track 1).bin') // 2352
        rep.append(f'space step (the voice file): Track 1 {before} -> {after} sectors ({(before - after) * 2048 / 2**20:,.1f} MiB less)')
    rep.append(image_files_line(out_dir, {**replace, **add}, built, image=tmp,
                                image_step='the space step (tools/disc/space_share.py: the voice table of S1\'s HQ scenes)'))
    open(os.path.join(out_dir, 'image.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(rep))


# ---- the all-in-one Definitive's image (BANKS_ALL, 23 Nov 2026; docs/SCENARIO_BANKS.md section 17) ----------------------
def all_dirs(rep, base='original'):
    """each scenario's directory: {scen: dict(ids {name: id}, reuse {S3 ids}, new_game (scene, entry), files {name: path}
    of every name past S3's own records)}, as `image` gathers a Standalone's files (the scene files linked, the port's,
    the bank step's, the project's added lines)"""
    import added_lines
    out = {}
    for scen in ALL_SCENARIOS:
        use_scenario(scen)
        pl = json.load(open(os.path.join(OUT_BANKS, 'plan.json')))
        if 'new_game' not in pl: sys.exit(f'{OUT_BANKS}: a plan of before the all-in-one (run `banks` again)')
        for what, folder in ((f'the {scen} scene files', os.path.join(BANKS, OPT_OUT, scen)), (f'the {scen} bank files', OUT_BANKS)):
            check_stamp(folder, what, rep)
        ids = pl['ids']
        files = {'_BANKL.BIN': os.path.join(LAYER, '_BANKL.BIN')}
        for n in NEW_FILES[1:]: files[n] = os.path.join(OUT_BANKS, n)
        if SCEN in BESTIARY_FILE and BESTIARY_FILE[SCEN] in ids:
            files[BESTIARY_FILE[SCEN]] = os.path.join(OUT_BANKS, BESTIARY_FILE[SCEN])
        for n in (S2_BOOK_X025, S2_BOOK_FACE):         # (Scenario 2's HQ bookcase: FIX_S2_BOOKCASE)
            if n in ids: files[n] = os.path.join(OUT_BANKS, n)
        if SPBK in ids: files[SPBK] = os.path.join(OUT_BANKS, SPBK)
        if BPREP in ids: files[BPREP] = os.path.join(OUT_BANKS, BPREP)     # (each directory its own scenario's picture)
        if BSKIP in ids: files[BSKIP] = os.path.join(OUT_BANKS, BSKIP)     # (each directory its own build of the overlay)
        if CART in ids: files[CART] = os.path.join(OUT_BANKS, CART)        # (replaced by the root's below: one block resident)
        if EMBLEM in ids: files[EMBLEM] = os.path.join(OUT_BANKS, EMBLEM)  # (replaced by the root's below: one file)
        if ITEMS in ids: files[ITEMS] = os.path.join(OUT_BANKS, ITEMS)     # (xit2: replaced by the root's below: one block)
        if MBANK in ids: sys.exit('WIDE_MONSTER_IDS: the all-in-one carries no monster bank files yet (one per directory)')
        files.update(pl.get('port_files', {}))
        fdir = os.path.join(BANKS, 'films_all')
        files.update(films.placement(on_switches(), fdir)[1])          # (the root's film files, by the same names)
        for src, n in films.end_names() if end_files() else ():
            files[n] = films.write('S1', src, fdir, n)
        scenes, missing = scene_files()
        built = dict(scenes)                               # (each scene file's build, before the link step: image_files)
        scenes.update(link_scenes(scenes, rep))
        if SCEN == 'S1': end_table_link(scenes, ids, rep)
        if SCEN == 'S2': end_table_cut_s2(scenes, rep)
        for n in ids:
            if n not in files and n != S2_BOOK_TEXT: files[n] = scenes.get(n) or os.path.join(PORT, 'mod', n)
        art = pl.get('art_files', {})                  # (the art pass: the kept looks' models, S3's sprite entries)
        lack = sorted(n for n in art if n not in ids)
        if lack: sys.exit(f'{SCEN}: the art pass\'s files {lack} have no id in the plan')
        files.update(art)
        lines, lrep = added_lines.banks(SCEN, text_switches(), files, os.path.join(BANKS, 'text_' + SCEN.lower()))
        files.update(lines); rep += lrep
        tb, trep = item_text_banks(files, base)
        files.update(tb); rep += trep
        lb, lrep = leaders_speak_banks(files)
        files.update(lb); rep += lrep
        sl_, slrep = sync_lines_banks(files)
        files.update(sl_); rep += slrep
        mb_, mrep = map_anims(files)
        pre_anims = {n: files[n] for n in mb_}         # (the snow ground: a twin is made from the map before its table was widened)
        files.update(mb_); rep += mrep
        nb, nrep = art_names(files, SCEN, os.path.join(BANKS, 'artnames_' + SCEN.lower()))
        files.update(nb); rep += nrep
        pb, prep = place_names_banks(files)            # (the scenario's own place names at 0x20A + row, after the text steps)
        files.update(pb); rep += prep
        if S2_BOOK_TEXT in ids: files.update(s2_book_text(files, rep))   # (the bookcase's text bank, after the text steps)
        rep.append(f'{SCEN} scene files: {len(scenes)} built ({sum(1 for p in scenes.values() if os.sep + "relink" + os.sep in p)} '
                   f'relinked), not built: {missing or "none"}')
        out[scen] = dict(ids=ids, reuse=set(pl['reuse']), new_game=pl['new_game'], files=files, built=built, pre_anims=pre_anims)
    use_scenario(ALL_SCENARIOS[0])
    return out


def art_names(files, scen, out, room=True, at=None):
    """(the art pass, tools/decomp/art_pass.py NAMES; the all-in-one and the Standalones) every text bank among FILES {name: path} with SCEN's
    renamed monsters -> ({name: new path}, [report lines]). A bank is encoded again (x5lib.encode: a new Huffman tree)
    and laid out tight (x5lib.compact), so shorter names can still give a few bytes more (26 Nov: S1's _ST02B2.BIN
    37,592 -> 37,608). ROOM (the port's banks): each bank stays within the directory table's place as the item text step
    keeps it (item_text.place_limit, as Leaders Speak; image_all's text_room then sees the banks as written). ROOM
    False (S3's own X5 files, replaced after text_room counted the base disc's sizes): never longer, or, with AT (the most a
    bank may take, as the table's place leaves it: 3 Dec 2026, S3's banks went through the text step first), within AT"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import item_text
    ren = art_pass.NAMES.get(scen)
    if not ren: return {}, []
    limit = item_text.place_limit(files, DIR_RAML - TEXT_AT, DIR_HIGH - TEXT_AT) if room else at
    res, done, left, saved, grew = {}, {}, {}, 0, []
    for name, path in sorted(files.items()):
        d = open(path, 'rb').read()
        if not item_text.is_bank(d): continue
        new, dn, lf = art_pass.rename_bank(d, ren, name)
        for m, have in lf: left.setdefault((m, have), []).append(name)
        if new is None: continue
        if len(new) > len(d) and (limit is None or len(new) > limit):
            sys.exit(f'art pass: {name} grows from {len(d)} to {len(new)} bytes with the renamed monsters'
                     + (f' (past the directory table\'s place: 0x{limit:X})' if limit else ''))
        if len(new) > len(d): grew.append(f'{name} {len(d)} -> {len(new)}')
        for m, o, n in dn: done[(m, o, n)] = done.get((m, o, n), 0) + 1
        os.makedirs(out, exist_ok=True)
        p = os.path.join(out, name)
        open(p, 'wb').write(new)
        res[name] = p; saved += len(d) - len(new)
    line = (f'art pass, monster names ({scen}): ' + ('; '.join(f'{m:#x} "{o}" -> "{n}" in {k} banks' for (m, o, n), k in sorted(done.items()))
                                                  or 'none renamed')
            + (f'; {saved} bytes less in all' if res else '')
            + (f'; longer (within 0x{limit:X}): {", ".join(grew)}' if grew else '')
            + ''.join(f'; {m:#x} kept "{h}" ({len(v)} banks: not the old name)' for (m, h), v in sorted(left.items())))
    return res, [line]


def art_names_root(a, replace, rep, limit=None):
    """S3's own text banks (the root's X5 files, from the base image) as replacements: first the text step of the switches
    (item_text_banks' rule: WEAPON_TEXT's descriptions, the icon block, the shared lines such as Restored Friendships' Guard
    line at 0x892; 3 Dec 2026, rf9: the all-in-one wrote S3's own banks without it, only the ports' got it), then the art
    pass's S3 renamed monsters. LIMIT: where the text banks must end (the directory table's place minus TEXT_AT; None: the
    cartridge, the X5 area's limit)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import iso as iso_
    img_ = iso_.Iso(base_bin(a.base))
    src = os.path.join(BANKS, 'artnames_s3', 'in')
    os.makedirs(src, exist_ok=True)
    files = {}
    for e in img_.walk():
        if '/' in e['name'] or not e['name'].startswith('X5') or e['name'] in replace: continue
        p = os.path.join(src, e['name'])
        open(p, 'wb').write(img_.read(e['lba'], e['size']))
        files[e['name']] = p
    import item_text
    spec = item_text.switch_spec([f'{k}={v}' for k, v in text_switches().items()])
    if spec:
        tb, trep = item_text.banks_files(files, spec, base_cue(a.base), os.path.join(BANKS, 'itemtext_s3'), limit=limit)
        files.update(tb); replace.update(tb); rep += trep
    nb, nrep = art_names(files, 'S3', os.path.join(BANKS, 'artnames_s3'), room=False, at=limit)
    replace.update(nb); rep += nrep


def room_lines_root(a, replace, rep, limit):
    """(28 Nov 2026, round 52: the one Gabriel's room) S3's room text bank (X5DREAM: the root's, as the art pass left it, else
    the base image's) with the lines of S1's and S2's rooms the room plays for their campaigns, read from the player's S1 and
    S2 discs (tools/text/room_lines.py, data/text/room_lines.csv: ids and sources, no disc text), as a replacement. LIMIT:
    where the text banks must end (the directory table's place; None: the cartridge, the X5 area's 64 KB)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import room_lines
    if room_lines.TARGET in replace:
        data = open(replace[room_lines.TARGET], 'rb').read()
    else:
        import iso as iso_
        img_ = iso_.Iso(base_bin(a.base))
        e = [f for f in img_.walk() if f['name'] == room_lines.TARGET and '/' not in f['name']]
        if len(e) != 1: sys.exit(f'{room_lines.TARGET} is not on the base disc')
        data = img_.read(e[0]['lba'], e[0]['size'])
    new, lines = room_lines.build(data, limit)
    out = os.path.join(BANKS, 'roomlines_s3')
    os.makedirs(out, exist_ok=True)
    open(os.path.join(out, room_lines.TARGET), 'wb').write(new)
    replace[room_lines.TARGET] = os.path.join(out, room_lines.TARGET)
    rep += lines


def rename_root(a, replace, rep, limit=None, scen=None):
    """(1 Dec 2026, Rename characters; tools/text/rename_names.py) the names the build gives the characters (SF3_RENAMES, the file the
    builder writes) in S3's room text bank (X5DREAM: the root's, as the steps above left it in REPLACE, else the base image's; in the
    PD Standalone the port's) as a replacement: each record's name is string 0x13A + c of that bank, which X033's new game copies into
    the record. LIMIT: where the text banks must end (the directory table's place; None: the cartridge, the X5 area's 64 KB). Nothing
    without names, or with only the current ones: the image is as without the item"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import rename_names
    names = rename_names.env_names()
    if not names: return
    if rename_names.BANK in replace:
        data = open(replace[rename_names.BANK], 'rb').read()
    else:
        import iso as iso_
        img_ = iso_.Iso(base_bin(a.base))
        e = [f for f in img_.walk() if f['name'] == rename_names.BANK and '/' not in f['name']]
        if len(e) != 1: sys.exit(f'{rename_names.BANK} is not on the base disc')
        data = img_.read(e[0]['lba'], e[0]['size'])
    new, lines = rename_names.apply(data, names, limit)
    rep += lines
    if new == data: return
    out = os.path.join(BANKS, 'rename_' + (scen or SCEN).lower())
    os.makedirs(out, exist_ok=True)
    open(os.path.join(out, rename_names.BANK), 'wb').write(new)
    replace[rename_names.BANK] = os.path.join(out, rename_names.BANK)


ALL_CHOICE_SCENE = 0x1F0                             # x002.c BANK_CHOICE_SCENE: a chosen bank b's new game goes to 0x1F0 + b
ALL_ROOM_SCENE = 0x1E0                               # campsel.h CAMPSEL_ROOM_SCENE: the list's way into bank b's own room
ALL_ROOM = (4, 1)                                    # S1's and S2's X1DREAM, their file menu (their title's Start goes there)


def sync_table():
    """the Synchronology's phase-1 switch table (data/sync/phase1_switches.json, tools/sync/switch_table.py)"""
    j = json.load(open(SYNC_TABLE, encoding='utf-8'))
    if j.get('format') != 1: sys.exit(f'{SYNC_TABLE}: not format 1')
    if len(j['switches']) > 128: sys.exit(f'{SYNC_TABLE}: {len(j["switches"])} switches, more than the layer\'s 128 done bits')
    if any(r['after'] > 128 for r in j.get('retry', [])): sys.exit(f'{SYNC_TABLE}: a retry switch past the layer\'s 128 done bits')
    # (22 Dec 2026, wfp1) the waterfall's ends (out of the chain, as the retry: done bit seq, armed by the bit after - 1)
    if any(r['after'] > 128 or r['seq'] >= 128 for r in j.get('ends', [])): sys.exit(f'{SYNC_TABLE}: an end past the layer\'s 128 done bits')
    return j


TR_RESUME, TR_NEW_GAME, TR_ANY = 0x80, 0x40, 0xFFFF     # banks.h BANK_TR_RESUME, BANK_TR_NEW_GAME, BANK_TR_ANY
TR_HOLD = 0x20                                          # banks.h BANK_TR_HOLD (phase 3): the leaving bank resumes at scene.entry


TR_BYTES = 12                                           # banks.h sizeof(BankSyncTransition)


def sync_blocks(bank):
    """bank's switches as BankSyncTransition records (banks.h, 12 bytes: from, to, scene, entry, target bank | RESUME |
    NEW_GAME | HOLD, done (the switch's place in the order), merge (BANK_STORE_MERGE_ALL's force, 0 none: each force keeps
    its own store), after (the switch before it + 1)) and the shared story flags (u16 ids): (transitions, count, shared,
    count). (22 Dec 2026, wfi1) 12 bytes, not BankTransition's 16: the table has no flag condition and no other store
    action, and S2's resident part with the waterfall's ends and alternation no longer left its new game room in the
    buffer (BUFFER_BYTES)"""
    j = sync_table()
    tr = b''
    # (27 Nov 2026) the retry switches after the chain's (out of it: done bit seq, armed by the bit after - 1 a scene sets)
    # (22 Dec 2026, wfp1) and the waterfall's ends (E1 / E1' share one done bit: the first that fires disarms the other)
    # (22 Dec 2026, wfp2) and its alternation (a move to 255 at a round's end, X007 x007_split_alt; held at the battle)
    for s in j['switches'] + j.get('retry', []) + j.get('ends', []) + j.get('alternation', []):
        if s['bank_out'] != bank: continue
        new = s['target'] == 'new game'
        # (26 Nov 2026, phase 2) target "scene": that scene and entry, not the bank's resume point (a line cut's other half)
        sc, en = (s['at'] if s['target'] in ('new game', 'scene') else (0, 0))
        how = TR_NEW_GAME if new else 0 if s['target'] == 'scene' else TR_RESUME
        if s.get('hold'):                    # (27 Nov 2026, phase 3) a RESUME switch whose leaving bank comes back at `hold`
            if how != TR_RESUME: sys.exit(f'switch {s["seq"] + 1}: "hold" needs the target "resume"')
            sc, en = s['hold']
            how |= TR_HOLD
        tr += struct.pack('>HHHHBBBB', s['from'], TR_ANY if s['to'] == 'any' else s['to'], sc, en,
                          s['bank_into'] | how, s['seq'], 0, s['after'])
    # (4 Dec 2026, SY4) the stores' merge: a detour in the bank (its own bank, no RESUME) that keeps the move's scene and
    # entry (entry 0xFFFF, banks.h BANK_TR_KEEP) and merges every other force's store into force `force`'s (BANK_STORE_MERGE_ALL)
    for m in j.get('merges', []):
        if m['bank_out'] != bank: continue
        if m['entry'] != 'keep' or m['action'] != 'merge_all': sys.exit(f'{SYNC_TABLE}: merge {m["seq"]}: only keep / merge_all')
        if not 1 <= m['force'] <= 255: sys.exit(f'{SYNC_TABLE}: merge {m["seq"]}: force {m["force"]}')
        tr += struct.pack('>HHHHBBBB', m['from'], m['to'], 0, 0xFFFF, bank, m['seq'], m['force'], m['after'])
    sh = b''.join(struct.pack('>H', int(f, 16)) for f in j['shared_flags'])
    return tr, len(tr) // TR_BYTES, sh + bytes(-len(sh) % 4), len(j['shared_flags'])


# S3's first entry in the cut (BANK_TR_NEW_GAME into bank 0; its X033 export 0, x033.c x033_new_game): leader 7 (Julian),
# scenario 3, force 3; characters 7, 31, 32, 40 and 42 join; gold 500; the version word 0xF331. S3's own X033 runs again
# (its file id, root directory) for the characters in no force: since main's playtest fix P4 (banks.c bank_new_game
# `other`) the cut's first new game clears every record before the first bank's X033, so S3's start records from X002's
# new game in S3's room are gone by then
S3_FIRST = (7, 3, 3, 0)
S3_NEW_GAME = dict(scene=43, entry=4, gold=500, version=0xF331, joins=(7, 31, 32, 40, 42))


def all_s3_bank(dirs):
    """the all-in-one's S3 bank file (BANKS/bankfiles_all/_BANK0.BIN): S3's own tables (no rows, no map) and its portals:
    ALL_ROOM_SCENE + bank -> that bank's own Gabriel scene (ALL_ROOM; the Campaign select in S3's Gabriel's room leaves
    there when Scenario 1 or 2 is chosen: the user's flow of 23 Nov 2026), and the new-game portals of the first
    all-in-one (X002's new game goes to ALL_CHOICE_SCENE + bank with the list's choice, x002.c: since the new game runs in
    the bank's own room, the bank's own file has that portal; these stay for a new game begun in S3's room with such a
    choice, which the list no longer leaves). Scenario 3 chosen: S3's room goes on, 0x2B, S3's own opening, no portal.
    With the Synchronology (SYNC): the portal ALL_CHOICE_SCENE + 4 (X002's new game in S3's room, where the list's
    Synchronology entry leaves, campsel.h CAMPSEL_ACT_SYNC) into the cut's first bank's new game in the cut's mode
    (BANK_PORTAL_CUT), S3's first entry's game-state bytes and new game (S3_FIRST, S3_NEW_GAME), S3's switches and the
    shared flags"""
    ptl = b''.join(struct.pack('>HBBHH', ALL_ROOM_SCENE + SCENARIOS[s]['bank'], SCENARIOS[s]['bank'], 0, *ALL_ROOM)
                   for s in ALL_SCENARIOS)
    ptl += b''.join(struct.pack('>HBBHH', ALL_CHOICE_SCENE + SCENARIOS[s]['bank'], SCENARIOS[s]['bank'], 1, *dirs[s]['new_game'])
                    for s in ALL_SCENARIOS)
    first, extra, rep = (0, 0, 0, 0), {}, ''
    trb = shb = b''
    ntr = nsh = 0
    body = ptl
    if SYNC:
        j = sync_table()
        st = j['start']
        ptl += struct.pack('>HBBHH', ALL_CHOICE_SCENE + 4, st['bank'], 1 | 2, st['scene'], st['entry'])
        trb, ntr, shb, nsh = sync_blocks(0)
        g = S3_NEW_GAME
        x33 = {n: i for i, n in s3_files()}['X033.BIN']
        newg = struct.pack('>HHIIHB', g['scene'], g['entry'], g['gold'], g['version'], x33, len(g['joins'])) + bytes(g['joins'])
        newg += bytes(-len(newg) % 4)
        o = HEAD + len(ptl)
        extra = dict(transitions=o, shared=o + len(trb), ng=o + len(trb) + len(shb))
        body = ptl + trb + shb + newg
        first = S3_FIRST
        rep = (f'; the Synchronology: portal {ALL_CHOICE_SCENE + 4:#x} -> bank {st["bank"]} scene {st["scene"]} entry '
               f'{st["entry"]} (the cut\'s new game), {ntr} switches out of S3, {nsh} shared flags, S3\'s first entry '
               f'{first} with its new game (scene {g["scene"]} entry {g["entry"]}, joins {list(g["joins"])}, gold {g["gold"]}, '
               f'X033 {x33})')
    head = bank_head(0, 0, first, HEAD + len(ptl) + len(trb) + len(shb), 0, ntr, len(ptl) // 8, 0, nsh, portals=HEAD,
                     **extra)
    p = os.path.join(BANKS, 'bankfiles_all', '_BANK0.BIN')
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'wb').write(head + body + bytes(pad_to(HEAD + len(body)) - HEAD - len(body)))
    return p, ', '.join([f'{ALL_ROOM_SCENE + SCENARIOS[s]["bank"]:#x} ({s} chosen) -> bank {SCENARIOS[s]["bank"]} scene '
                         f'{ALL_ROOM[0]} entry {ALL_ROOM[1]} (its Gabriel scene)' for s in ALL_SCENARIOS]
                        + [f'{ALL_CHOICE_SCENE + SCENARIOS[s]["bank"]:#x} -> bank {SCENARIOS[s]["bank"]} scene '
                           f'{dirs[s]["new_game"][0]} entry {dirs[s]["new_game"][1]} (its new game)' for s in ALL_SCENARIOS]) + rep


def title_logo_root(a, replace, rep):
    """(15 Dec 2026, R6 P27; FIX_TITLE_COLUMN, a build step's: tools/disc/title_logo.py) S3's title picture LOGO.SPR (file 0x191) in the root
    with each row's dot 0 taken from dot 1, as a replacement, made from the root's own file as the image would hold it: REPLACE's, else the
    English one the translation's Patches folder gives (english_base's rule), else the base image's. Its path, which the Campaign select's
    Scenario 3 banner reads (all_campsel); None with the switch off (the image's file is the disc's)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import title_logo
    if title_logo.SWITCH not in on_switches(): return None
    n = title_logo.NAME
    src = replace.get(n)
    if src is None:
        import x5lib, patch_view
        v = x5lib.DISCS.get('S3')
        if v and x5lib.is_folder(v) and not x5lib.is_folder(x5lib.DISCS[x5lib.original('S3')]):
            src = patch_view.patched_files(v).get(n)
    if src is not None:
        data = open(src, 'rb').read()
    else:
        import iso as iso_
        img_ = iso_.Iso(base_bin(a.base))
        e = [f for f in img_.walk() if f['name'] == n and '/' not in f['name']]
        if len(e) != 1: sys.exit(f'{n} is not on the base disc')
        data = img_.read(e[0]['lba'], e[0]['size'])
    try:
        p, line = title_logo.write(data, os.path.join(BANKS, 'titlelogo_s3'))
    except ValueError as ex:
        sys.exit(f'the title column fix: {ex}')
    replace[n] = p
    rep.append(line)
    return p


def all_campsel(rep, logo_s3=None):
    """the Campaign select's overlay (tools/decomp/campsel_build.py) with Scenario 1, 2 and 3 open; the build's switches in
    its flags (OPT_SAVE_UNIFIED: the chosen scenario's save word, campsel.c). LOGO_S3: the root's LOGO.SPR when a step changed
    it (title_logo_root), which the Scenario 3 banner is made from in place of the disc's"""
    out = os.path.join(BANKS, 'campsel')
    if os.path.isdir(out): shutil.rmtree(out)
    flags = ' '.join(f for f in OPT_FLAGS.split() if 'SCENARIO_BANKS' not in f)
    if run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'campsel_build.py'), '--open',
            ','.join(['scenario' + s[1:] for s in ALL_SCENARIOS + ('S3',)]
                     + (['options'] if '-DOPT_SAVE_UNIFIED=1' in flags.split() else [])     # (O25: Options with SF3GLOBAL)
                     + (['synchronology'] if SYNC else [])), '--out', out]
           + (['--logo', 'S3=' + logo_s3] if logo_s3 else []),
           os.path.join(BANKS, 'campsel.log'), {'HYBRID_EXTRA_CFLAGS': flags}, cwd=ROOT) \
            or not os.path.isfile(os.path.join(out, '_CAMPSEL.BIN')):
        sys.exit(f'the Campaign select was not built: {os.path.join(BANKS, "campsel.log")}')
    write_cflags(out, flags.split())                 # (campsel_build.py adds its own defines for --open: campsel.txt)
    # (campsel.txt's first line: the banners' sources follow it)
    rep.append(open(os.path.join(out, 'campsel.txt'), encoding='utf-8').readline().strip() + f'; file {CAMPSEL_ID}')
    return os.path.join(out, '_CAMPSEL.BIN')


def sync_s3_scenes():
    """(17 Dec 2026, sycl2) S3's scene files whose own C tests the Synchronology (banks.h bank_sync_on: the games' own chapter
    start cards it leaves out, the owner's SYC8 "A)"), by name as the .BIN (no extension). BANK_SYNC is no OPT_ switch:
    option_index lists such a file under SCENARIO_BANKS, which on_switches leaves out, so all_s3_scenes adds these with SYNC"""
    sys.path.insert(0, HERE)
    import option_index
    out = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'decomp', 's3', 'scenes', 'x1*.c'))):
        if re.search(r'(?<![A-Za-z0-9_])bank_sync_on\s*\(', option_index.COMMENT_RE.sub(' ', open(p, encoding='utf-8').read())):
            out.append(os.path.basename(p)[:-2].upper())
    return out


def all_s3_scenes(rep):
    """S3's scene files whose C tests a switch that is on, or the Campaign select (X1OPMOV), rebuilt with them (the S3
    recipe's packed build; the others are the option-off build, as each Standalone's title flow): {name: path}"""
    sys.path.insert(0, HERE)
    import option_index
    idx = option_index.index()
    sw = list(on_switches()) + ['CAMPAIGN_SELECT']
    names = sorted({n for o in sw for n in (idx.get(o) or {}).get('scenes', {}).get('S3', [])}
                   | ({films.END_SCENE} if films.end_rebuilt(on_switches()) else set())   # (26 Nov 2026: OPT_FLAGS has its offsets)
                   | (set(sync_s3_scenes()) if SYNC else set()))
    out = os.path.join(BANKS, OPT_OUT, 'S3sw')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    flags = OPT_FLAGS                                # (with the Campaign select's switch and file id: set_opt_flags)
    log = os.path.join(out, 'build.log')
    cmd = [sys.executable, '-I', os.path.join(NEW, 'tools', 'decomp', 'scenes.py'), 'build', '--disc', 'S3']
    xs = {'SCENES_OUT': out, 'SCENES_PACK': '1', 'SCENES_CACHE': CACHE, 'HYBRID_EXTRA_CFLAGS': flags}
    since = time.time() - 1
    rc = run(cmd + [n + '.BIN' for n in names], log, xs)
    if rc: rc = scenes_again(cmd, out, xs, log, since, rc)          # (15 Dec 2026, linkfix)
    text = open(log, encoding='utf-8', errors='replace').read() if os.path.isfile(log) else ''
    # (17 Dec 2026, sycl2) files whose packed build refused because a function carrying switch code would stay the
    # original's (hybrid.py --pack-keep; S3 X1DST_J 0x0605E2B8, X1HNEND2 0x0605E32C, X1MAYA 0x0605E3F0 with the
    # Synchronology's start-card gates, 4-24 bytes over their slots): the relink below builds them, as run_build's relink
    # does for the other discs (sync4b, 27 Nov 2026); each of them must relink (no packed build to fall back on)
    must = set()
    if rc:
        ref = sorted({m.upper() + '.BIN' for m in re.findall(r'[\\/]src[\\/](\w+)\.c: --pack-keep: [\w, ]+ would stay the '
                                                             r"original's code but carries build option code", text)})
        nb = ([None] + list(re.finditer(r'^(\d+) files not built', text, re.M)))[-1]
        if ref and nb and int(nb.group(1)) == len(ref) and all(os.path.isfile(os.path.join(out, 'src', f[:-4] + '.c')) for f in ref):
            must, rc = set(ref), 0
            print(f'{", ".join(ref)}: not packable with the switches (the relink builds them); the others built', flush=True)
    if rc: sys.exit(f'S3\'s scene files with the switches did not build: {log}')
    done = re.findall(r'^(\d+) files built, \d+ functions in C, \d+ moved within their file, (\d+) kept original', text, re.M)
    if not done: sys.exit(f'S3\'s scene files with the switches did not build: {log}')
    # (26 Nov 2026) a file the packing keeps functions of original (S3 X1HNEND2's 0x0605E32C, with every switch off too):
    # relinked from the same build, as `new S3` and the switch-off images take such files (O17); one that can't be stops
    got = {n + '.BIN': os.path.join(out, n + '.BIN') for n in names}
    # (8 Dec 2026, dcp10) every file relinked as `new S3` does (the packed build keeps the block-move TAIL and X1DREAM's dead 268
    # bytes); the packed build stays only where the relink refuses and the packing kept no function original
    keep = set(kept_files(out))
    for f in sorted(got):
        r = os.path.join(out, 'relink', f)
        rc = run([sys.executable, '-I', os.path.join(NEW, 'tools', 'decomp', 'relink.py'), f, '--out', r],
                 os.path.join(out, 'relink_' + f + '.log'), {'SCENES_OUT': out, 'SCENES_PACK': '1', 'SCENES_CACHE': CACHE,
                                                             'HYBRID_EXTRA_CFLAGS': flags})
        if rc or not os.path.isfile(r):
            if f in keep:
                sys.exit(f"S3's scene file {f} with the switches keeps original code (no room) and was not relinked: {out}")
            if f in must:
                sys.exit(f"S3's scene file {f} with the switches was not packable and the relink refused it: {out}")
            print(f'{f}: with the switches not relinked, the packed build ships', flush=True)
            continue
        got[f] = r
    lack = [n for n, p in got.items() if not os.path.isfile(p)]
    if lack: sys.exit(f'S3\'s scene files not built: {lack} ({log})')
    write_cflags(out, flags.split())
    rep.append(f'S3 scene files with the switches: {", ".join(names)} ({", ".join(sorted({o for o in sw for n in names if n in (idx.get(o) or {}).get("scenes", {}).get("S3", [])}))}; '
               f'X1OPMOV opens the Campaign select, file {CAMPSEL_ID})')
    return got


def baked_dirs():
    """the bank files carry their directory's table (always: the all-in-one's layer has no other way to its directory)"""
    return True


def gfs_entry(r):
    """one ISO record of a directory as GFS parses it into a 12-byte table entry (1ST fs_dir_record_read 0x0601CD40 and
    fs_dir_record_pack 0x0601D0B0: fad = extent + 150, size, unit, gap, file number, attributes; a record longer than its
    name carries the extended attributes: attribute byte & 0xF8 and the file number, else 0x80 for a directory)"""
    n = r[32]
    used = 33 + n + (1 if (n + 1) & 1 else 0)
    fileno, attr = 0, 0x80 if r[25] & 2 else 0
    if used < r[0]:
        attr, fileno = r[used + 4] & 0xF8, r[used + 8]
    return struct.pack('>IIBBBB', struct.unpack('<I', r[2:6])[0] + 150, struct.unpack('<I', r[10:14])[0], r[26], r[27],
                       fileno, attr)


def gfs_table(recs):
    """a directory's records (the '.' and '..' first) -> the table GFS holds: 12-byte entries, the last one's attribute
    bit 0 set (fs_dir_read_short 0x0601C97C)"""
    t = bytearray(b''.join(gfs_entry(r) for r in recs))
    t[-1] |= 1
    return bytes(t)


def bank_reserve(path, n, out):
    """(1 Dec 2026, bank-dir-in-bank) a bank file of the all-in-one with room for its directory's table, baked in after
    the layout (bake_dirs): dirtab_at = the file's end, whole sectors; dirtab_n 0 until baked (the layer then reads the
    directory itself)"""
    f = bytearray(open(path, 'rb').read())
    assert len(f) % 2048 == 0
    at = len(f)
    f[HEAD - 8:HEAD] = struct.pack('>II', at, 0)
    f += bytes(((n * 12 + 2047) & ~2047))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, 'wb').write(f)
    return out


def s2_near_names(dirs, rename, bank_file, rep):
    """(2 Dec 2026, loadlay) the disc names (upper case) of the S2 files its battle scenes read, for layout.S2_NEAR: the scene table's rows
    with a battle id (column 2, 39 on S2) name their script (X1), text (X5), map (MPD) and sprite sheet (CHR) by directory id, in the bank
    file (banks.h BankFile: n_rows u16 at 16, the rows' offset u32 at 28, rows of 8 u16: location, x1, chp, x5, music, mpd, unknown,
    chr), and S2's K file (_2K0000.DAT, read at every battle start). An id of S3's own files (a reused place) is not S2's and stays."""
    b = open(bank_file, 'rb').read()
    h = struct.unpack_from('>IHBB4BI6H14I', b, 0)
    if h[0] != 0x42414E4B or h[2] != SCENARIOS['S2']['bank']: sys.exit(f'{bank_file}: not the bank file of S2')
    n_rows, rows_at = h[9], h[15]
    ids, reuse = dirs['S2']['ids'], dirs['S2']['reuse']
    at_id = {i: n for n, i in ids.items()}
    got = set()
    for i in range(n_rows):
        row = struct.unpack_from('>8H', b, rows_at + 16 * i)
        if not row[2]: continue
        for k in (1, 3, 5, 7):
            f = row[k]
            if f and f in at_id and (f >= FIRST_NEW or f in reuse) and ('S2', at_id[f]) in rename: got.add(at_id[f])
    got |= {n for n in ids if re.match(r'^_2K[0-9A-F]{4}\.', n)}
    names = {rename[('S2', n)].upper() for n in got if ('S2', n) in rename}
    rep.append(f'layout: the files of the battle scenes of S2 go beside the modules ({len(names)} names; {n_rows} scene rows, those with a battle id)')
    return names


def bank_prefill(t1, img, ids, head0, rep):
    """(2 Dec 2026, BANK_READ_SKIP) the layer's file (_BANKL.BIN; its .bss is zeros in the file) gets S3's bank file's resident part (the
    head, whole sectors, its table's count baked in) in the place of the layer's bank_buffer, so the boot's block load (banks.c bank_reset)
    finds it there and does not read it. Nothing else of the file changes; without the switch the file is as the layer step wrote it"""
    if 'BANK_READ_SKIP' not in on_switches() or dataonly.on(): return
    m = re.search(r'^([0-9a-f]+) [bB] _bank_buffer$', open(os.path.join(LAYER, 'layer.map'), encoding='utf-8').read(), re.M)
    if not m: sys.exit('layer.map: no bank_buffer')
    off = int(m.group(1), 16) - LAYER_ADDR
    import build_disc
    r = img.dirs[None][ids['_BANKL.BIN']]
    lba, size = build_disc.rec_extent(r), build_disc.rec_size(r)
    if off < 4 or off + BUFFER_BYTES > size or len(head0) != BUFFER_BYTES:
        sys.exit(f'_BANKL.BIN: the bank buffer (at {off}, {BUFFER_BYTES} bytes) does not lie inside the file ({size})')
    sec = bytearray(img.read(lba, (size + 2047) // 2048 * 2048))
    if sec[off:off + BUFFER_BYTES] != bytes(BUFFER_BYTES): sys.exit('_BANKL.BIN: the bank buffer is not zeros in the file')
    sec[off:off + BUFFER_BYTES] = head0
    for k in range(off // 2048, (off + BUFFER_BYTES - 1) // 2048 + 1):
        t1.write(lba + k, bytes(sec[2048 * k:2048 * k + 2048]))
    rep.append(f"_BANKL.BIN: S3's bank file's resident part ({BUFFER_BYTES} bytes) in the layer's buffer (at +0x{off:X}): the boot reads neither it nor the root table again (BANK_READ_SKIP)")


def bake_dirs(tmp, rep):
    """each bank file of the all-in-one gets its directory's table (the root's, S1's, S2's records as the image has them
    after the space passes) in the room bank_reserve left, and dirtab_n set: banks.c bank_load_block reads it instead of
    the root directory and the bank's directory (the audit's row 1: two directories of 28 and 33-35 sectors a switch)"""
    import space_share, build_disc
    img = space_share.Image(tmp)
    t1 = build_disc.Track1.__new__(build_disc.Track1)
    t1.raw, t1.dirty = img.raw, set()
    ids = img.ids(None)
    for b, key in ((0, None), (1, 'S1'), (2, 'S2')):
        r = img.dirs[None][ids[f'_BANK{b}.BIN']]
        lba, size = build_disc.rec_extent(r), build_disc.rec_size(r)
        head = bytearray(img.read(lba, 2048))
        at, n0 = struct.unpack_from('>II', head, HEAD - 8)
        tab = gfs_table(img.dirs[key])
        if not at or n0 or at + len(tab) > size:
            sys.exit(f'_BANK{b}.BIN: no room for its directory table ({at}, {n0}, {len(tab)}, {size})')
        struct.pack_into('>I', head, HEAD - 4, len(tab) // 12)
        body = bytes(head) + img.read(lba + 1, at - 2048) + tab
        for k in range(0, len(body), 2048):
            t1.write(lba + k // 2048, body[k:k + 2048])
        rep.append(f"_BANK{b}.BIN: {key or 'the root'}'s directory table baked in ({len(tab) // 12} entries at {at})")
        if b == 0: head0 = body[:BUFFER_BYTES]
    bank_prefill(t1, img, ids, head0, rep)
    open(f'{tmp} (Track 1).bin', 'wb').write(t1.raw)


def snow_pc():
    """(18 Dec 2026, PSN1 A) the PC installer's all-in-one run (SNOW_PC=1, set by SF3PC's tools/installer/banks.py in its data-only
    builder run): the containers made whatever the switches (the PC turns Changing Weather on at launch), and 1ST's table written as a
    file of its own, BANKS/snow_ground/snow_table.bin, which the PC writes to its own place (snow_ground.h); 1ST is left as it is (the
    PC runs 1ST's C; a data-only run's 1ST has no reservation). A Saturn build never sets it"""
    return ALL and os.environ.get('SNOW_PC') == '1'


def snow_on():
    """the snow ground goes on the disc: SNOW_GROUND in the run's flags (set_opt_flags: Changing Weather in the all-in-one), or
    the PC installer's run (snow_pc)"""
    return '-DSNOW_GROUND=1' in OPT_FLAGS.split() or snow_pc()


def snow_reserve(dirs, root_files, fixed):
    """(16 Dec 2026, snow6) the snow ground's containers given their names and ids before the directories are counted: S3's in the root
    at SNOW_ID, S1's and S2's in their directories at the next free id (empty files, which snow_ground_files fills)"""
    out = os.path.join(BANKS, 'snow_ground')
    if os.path.isdir(out): shutil.rmtree(out)
    paths = {None: os.path.join(out, SNOW3), **{s: os.path.join(out, s, SNOW_DIR[s]) for s in ALL_SCENARIOS}}
    for p in paths.values():
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'wb').close()
    if SNOW_ID in fixed: sys.exit(f'the snow ground: the root\'s id {SNOW_ID} is {fixed[SNOW_ID]}\'s')
    fixed[SNOW_ID] = SNOW3; root_files[SNOW3] = paths[None]
    for s in ALL_SCENARIOS:
        n = SNOW_DIR[s]
        if n in dirs[s]['files'] or n in dirs[s]['ids']: sys.exit(f'the snow ground: {s}\'s directory already has a {n}')
        dirs[s]['ids'][n] = max(dirs[s]['ids'].values()) + 1
        dirs[s]['files'][n] = paths[s]
    return paths


def snow_modules():
    """(snow_sets, mpd_anims): two tool folders have a module named mpd (tools/data's map writer, which snow_sets' snow_ground reads maps
    with; tools/port's, which mpd_anims widens tables with), so each is imported with its own and tools/port's is left in sys.modules"""
    import importlib
    def load(name, folders, mpd_from):
        if name in sys.modules: return sys.modules[name]
        m = sys.modules.get('mpd')
        if m is not None and os.path.normcase(os.path.dirname(os.path.abspath(m.__file__))) != os.path.normcase(os.path.join(ROOT, *mpd_from)):
            sys.modules.pop('mpd')
        else: m = None
        ds = [os.path.join(ROOT, *f) for f in folders]
        for d in reversed(ds): sys.path.insert(0, d)
        try:
            return importlib.import_module(name)
        finally:
            for d in ds: sys.path.remove(d)
            if m is not None: sys.modules['mpd'] = m
    anims = load('mpd_anims', [('tools', 'port')], ('tools', 'port'))
    keep = sys.modules.get('mpd')
    try:
        sets = load('snow_sets', [('tools', 'data'), ('tools', 'builder'), ('tools', 'text')], ('tools', 'data'))
    finally:
        if keep is not None: sys.modules['mpd'] = keep
    return sets, anims


def snow_sets_dir():
    """the snow sets (tools/builder/snow_sets.py): the builder's, made by its recipe before this step (SF3_SNOW_SETS), else made here
    from the player's discs (SF3_DISCS, x5lib.DISCS) into BANKS/snow_sets"""
    p = os.environ.get('SF3_SNOW_SETS')
    if p and os.path.isdir(p): return p
    snow_sets, _ = snow_modules()
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    out = os.path.join(BANKS, 'snow_sets')
    try:
        snow_sets.make(None, {t: x5lib.DISCS[x5lib.original(t)] for t in ('S1', 'S2', 'S3', 'PD')}, out, say=print)
    except snow_sets.SnowError as e:
        sys.exit(f'the snow ground: {e}')
    return out


def snow_ground_files(a, dirs, replace, s3, paths, root_built, rep):
    """(16 Dec 2026, snow6; decomp/include/snow_ground.h, the lead's SN3 A / SN4 A) every listed map's snow twin (snow_sets.twin_file: the
    map's final bytes with its set in place), each scenario's in its container (PATHS, snow_reserve) a twin a sector run (2,048-byte
    aligned: 1ST reads a twin as a part of the container), and 1ST's table (SNOW_TAB_AT, the reservation first_hole kept) filled in a
    copy of the 1ST the image takes. S3's maps are the root's (REPLACE's, else the base disc's); S1's and S2's are their ports
    (_SMnnnn.MPD, _2Mnnnn.MPD: nnnn the map's file id on the scenario's disc), made from the bytes before FIX_MAP_ANIMS widened their
    animation table and widened the same way after (the twin is read as the map's own disc's: tools/port/mpd.py to_s3 and the twin
    commute, snow5's check)"""
    snow_sets, mpd_anims = snow_modules()
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib
    tab = snow_tab(OPT_FLAGS, need_flag=not snow_pc())
    if not tab: sys.exit('the snow ground: SNOW_GROUND without its table (snow_tab)')
    sets = snow_sets_dir()
    scratch = os.path.join(BANKS, 'snow_ground', '_scratch')
    s3id = {n: i for i, n in s3.items()}
    biso, bfiles = x5lib.disc_files(x5lib.original('S3'))
    bfiles = {f['name']: f for f in bfiles}
    v = x5lib.DISCS.get('S3')                         # (the translation's English files, as english_base adds them after this step)
    if v and x5lib.is_folder(v) and not x5lib.is_folder(x5lib.DISCS[x5lib.original('S3')]):
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
        import patch_view
        pv = patch_view.patched_files(v)
    else:
        pv = {}
    entries, lines, skipped = [], [], []
    for bank, scen in ((0, None), (1, 'S1'), (2, 'S2')):
        tag = scen or 'S3'
        todo = []                                     # (the map's id in the bank's directory, its set's name, its bytes, widen after)
        if scen is None:
            for f in sorted(glob.glob(os.path.join(sets, 'S3', '*.snw'))):
                n = os.path.basename(f)[:-4] + '.MPD'
                if n not in s3id: skipped.append(f'S3 {n}: not on the base disc'); continue
                p = replace.get(n) or pv.get(n)
                todo.append((s3id[n], n, open(p, 'rb').read() if p else biso.read(bfiles[n]['lba'], bfiles[n]['size']), False))
        else:
            _, files = x5lib.disc_files(x5lib.original(scen))
            by_index = {f['dirindex']: f['name'] for f in files}
            pre = dirs[scen].get('pre_anims') or {}
            pfx = '_SM' if scen == 'S1' else '_2M'
            for n, p in sorted(dirs[scen]['files'].items()):
                m = re.fullmatch(re.escape(pfx) + r'([0-9A-F]{4})\.MPD', n.upper())
                if not m: continue
                src = by_index.get(int(m.group(1), 16))
                if not src or not os.path.isfile(os.path.join(sets, scen, src[:-4] + '.snw')): continue
                todo.append((dirs[scen]['ids'][n], src, open(pre.get(n, p), 'rb').read(), n in pre))
        blob, n_ok, grew = bytearray(), 0, 0
        for fid, name, data, widen in todo:
            try:
                t = snow_sets.twin_file(sets, tag, name, data, scratch)
            except (ValueError, KeyError, OSError) as e:
                skipped.append(f'{tag} {name}: {e}'); continue
            if t is None: continue
            if widen:
                # (17 Dec 2026, snow7) the twin's Snow Freeze list holds the header area's last 32 bytes (snow_ground.with_freeze,
                # FREEZE_AT 0x1FE0), so widen_anims, which writes after the area's last non-zero byte, found no room (the Definitive's
                # image, FIX_MAP_ANIMS on: "no free room ... at 0x1ff0", Work/jobq/snow7_img2.log). The table is widened on the twin
                # without its list, where the map's own table went, and the list put back; a twin that still has no room is left out
                sg = snow_sets.SG
                ids = sg.freeze_of(t)
                try:
                    t, ch = mpd_anims.widen_anims(sg.without_freeze(t))
                    if ch and ids: t = sg.with_freeze(t, ids)
                except ValueError as e:
                    skipped.append(f'{tag} {name}: its animation table found no room ({e})'); continue
                if not ch: skipped.append(f'{tag} {name}: its animation table did not widen as the map\'s did'); continue
            if len(t) > 0x70000: skipped.append(f'{tag} {name}: the twin is {len(t):,} bytes, past 0x70000'); continue
            if len(blob) // 2048 >= 1 << 13 or len(t) >= 1 << 19:      # (snow_ground.h: the entry's sector << 19 | bytes)
                sys.exit(f'the snow ground: {tag}\'s container past 8,192 sectors or a twin of 0x80000 bytes or more ({name})')
            entries.append((bank, fid, len(blob) // 2048 << 19 | len(t)))
            grew += len(t) - len(data)
            blob += t + bytes(-len(t) % 2048)
            n_ok += 1
        p = paths[scen]
        open(p, 'wb').write(blob)
        lines.append(f'{tag} {n_ok} twins, {len(blob) // 2048:,} sectors ({os.path.basename(p)}; the twins {grew:+,} bytes against their maps)')
    shutil.rmtree(scratch, ignore_errors=True)
    at, size, _ = tab
    head, ent = 20, 6                                 # (snow_ground.h SNOW_TAB_HEAD, SNOW_TAB_ENTRY)
    if len(entries) > (size - head) // ent: sys.exit(f'the snow ground: {len(entries)} twins, 1ST\'s table holds {(size - head) // ent} (snow_ground.h SNOW_TAB_N)')
    ids = [0, 0, 0, 0]
    ids[0] = SNOW_ID
    for b, s in ((1, 'S1'), (2, 'S2')): ids[b] = dirs[s]['ids'][SNOW_DIR[s]]
    counts = [sum(1 for e in entries if e[0] == b) for b in range(4)]
    if max(counts) > 255 or [e[0] for e in entries] != sorted(e[0] for e in entries): sys.exit('the snow ground: the entries are not grouped by bank, or a bank has over 255')
    t = struct.pack('>I4H4BI', 0x534E4F57, *ids, *counts, 0) + b''.join(struct.pack('>HI', fid, v) for _, fid, v in entries)
    if snow_pc():                                    # (PSN1 A) the PC's table: a file of the table's size (the PC installer copies it)
        open(os.path.join(BANKS, 'snow_ground', 'snow_table.bin'), 'wb').write(t + bytes(size - len(t)))
    if '-DSNOW_GROUND=1' not in OPT_FLAGS.split():   # (the PC's run: 1ST untouched)
        rep.append('the snow ground (the PC, SNOW_PC): ' + '; '.join(lines) + f'; the table -> snow_ground/snow_table.bin: {len(entries)} '
                   f'twins of {(size - head) // ent} (S3 {counts[0]}, S1 {counts[1]}, S2 {counts[2]})' + (f'; no twin for {len(skipped)}: ' + ' | '.join(skipped) if skipped else ''))
        return
    src = replace.get('1ST.BIN') or module_of('1ST.BIN')
    first = bytearray(open(src, 'rb').read())
    o = at - 0x06004000
    if not (0 < o and o + size <= len(first)): sys.exit(f'the snow ground: 1ST ({src}) ends before the table at {at:08X}')
    if any(first[o:o + size]): sys.exit(f'the snow ground: 1ST ({src}) has bytes in the table\'s room {at:08X}-{at + size:08X} (no reservation)')
    first[o:o + len(t)] = t
    out = os.path.join(BANKS, 'snow_ground', '1ST.BIN')
    open(out, 'wb').write(first)
    root_built['1ST.BIN'] = src; replace['1ST.BIN'] = out
    rep.append('the snow ground (Changing Weather, SNOW_GROUND): ' + '; '.join(lines) + f'; 1ST\'s table at {at:08X}: {len(entries)} '
               f'twins of {(size - head) // ent} (S3 {counts[0]}, S1 {counts[1]}, S2 {counts[2]})' + (f'; no twin for {len(skipped)}: ' + ' | '.join(skipped) if skipped else ''))


def image_all(a):
    """the all-in-one Definitive's image: S3's root with ALL_ROOT, a directory a scenario (section 17's layout)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import build_disc, hashlib
    s3 = dict(s3_files())
    rep = ['the all-in-one Definitive: S3, ' + ', '.join(ALL_SCENARIOS) + ' (BANKS_ALL)']
    for what, folder in (('the packed modules', os.path.join(BANKS, OPT_OUT, 'modules')),
                         ('the relinked modules', os.path.join(BANKS, OPT_OUT, 'relinked'))):
        check_stamp(folder, what, rep)
    rep.append(relax_line())
    sys.path.insert(0, HERE)
    import option_index
    done = {m['module'] for m in json.load(open(os.path.join(BANKS, OPT_OUT, 'relinked', 'manifest.json')))} | {'1ST'}
    idx_ = option_index.index()
    lack = {n: sorted(set(idx_.get(n, {}).get('modules', [])) - done) for n in on_switches()}
    lack = {n: m for n, m in lack.items() if m}
    if lack: sys.exit('modules not relinked with their switches (the image would lack them): ' +
                      '; '.join(f'{n}: {" ".join(m)}' for n, m in sorted(lack.items())))
    dirs = all_dirs(rep, a.base)
    # the root: S3's files, the engine's builds (every directory's: the subdirectories name them by S3's ids)
    replace = {}
    for p in sorted(glob.glob(os.path.join(BANKS, OPT_OUT, 'relinked', '*.BIN'))) + ['1ST.BIN']:
        n = os.path.basename(p)
        if n in s3.values(): replace[n] = module_of(n)
    for n in ('X002.BIN', 'X003.BIN', 'X011.BIN', 'X021.BIN', 'X026.BIN', 'ITEM_CG.DAT'):     # the scenarios' own items
        got = {s: os.path.join(BANKS, SCENARIOS[s]['out'], n) for s in ALL_SCENARIOS}
        have = [p for p in got.values() if os.path.exists(p)]
        if not have: continue
        if len({open(p, 'rb').read() for p in have}) != 1: sys.exit(f'{n}: the scenarios\' bank steps wrote other bytes ({have})')
        replace[n] = have[0]
    root_built = {}                                  # (the build record: a root file the image step changed after its build)
    if shop_lists_given() and 'X023.BIN' in replace:  # (14 Dec 2026, the Extended shop lists) S3's own lists from the workbook (and the edit sets)
        x23 = open(replace['X023.BIN'], 'rb').read()
        new = shop_lists_x023(x23, 'S3', rep)
        if new != x23:
            p = os.path.join(BANKS, 'shops', 'X023.BIN')
            os.makedirs(os.path.dirname(p), exist_ok=True)
            open(p, 'wb').write(new)
            root_built['X023.BIN'] = replace['X023.BIN']; replace['X023.BIN'] = p
    s3sc = os.path.join(BANKS, NEWOUT, 'S3')
    for i, n in s3.items():
        if n.startswith('X1') and os.path.exists(os.path.join(s3sc, n)): replace[n] = s3_scene(n)
    f_rep, f_add, f_lines = films.placement(on_switches(), os.path.join(BANKS, 'films_all'))
    replace.update(f_rep); rep += f_lines
    bank0, bank0_txt = all_s3_bank(dirs)
    rep.append('S3 bank file: portals ' + bank0_txt)
    root_files = {'_BANKL.BIN': os.path.join(LAYER, '_BANKL.BIN'), '_BANK0.BIN': bank0,
                  '_BANK1.BIN': dirs['S1']['files']['_BANK1.BIN'], '_BANK2.BIN': dirs['S2']['files']['_BANK2.BIN']}
    fixed = {}                                       # the ids the switch-on builds name: the same in every directory
    if spbk_on(): fixed[SPBK_ID] = SPBK; root_files[SPBK] = dirs['S1']['files'][SPBK]
    for k, (n, _, _) in enumerate(film_extras()): fixed[FILM_ID + k] = n; root_files[n] = f_add[n]
    if bprep_on():                                   # the root's own: S3's picture (the directories keep theirs)
        fixed[BPREP_ID] = BPREP; root_files[BPREP] = bprep_build('S3', os.path.join(BANKS, 'bprep_s3'), rep)
    if bskip_on():                                   # (the same for Battle Skip's overlay)
        fixed[BSKIP_ID] = BSKIP; root_files[BSKIP] = bskip_build('S3', os.path.join(BANKS, 'bskip_s3'), rep)
    if cart_on():                                    # the cartridge code block: the root's, in every directory too (the boot
        fixed[CART_ID] = CART; root_files[CART] = cart_build('S3', os.path.join(BANKS, 'cart_s3'), rep)   # loads it there)
    if emblem_on():                                  # the switch emblem: the root's, in every directory too (X002 reads it in
        fixed[EMBLEM_ID] = EMBLEM; root_files[EMBLEM] = emblem_build('S3', os.path.join(BANKS, 'emblem_s3'), rep, root=True)   # the bank's)
    if items_on():                                   # (xit2) Extended items' block: the root's, in every directory too (x002_main
        fixed[ITEMS_ID] = ITEMS; root_files[ITEMS] = items_build(os.path.join(BANKS, 'items_s3'), rep)   # reads it in the bank's)
    for s in ALL_SCENARIOS:                          # the subdirectories' copies of the root's files are the root's
        for n in ('_BANKL.BIN', '_BANK0.BIN', SPBK, CART, EMBLEM, ITEMS) + tuple(f_add):
            if n in dirs[s]['files']: dirs[s]['files'][n] = root_files.get(n, dirs[s]['files'][n])
    snow = snow_reserve(dirs, root_files, fixed) if snow_on() else None   # (16 Dec 2026, snow6: filled below, before the files are hashed)
    # the directory table's place: every text bank of the disc (S3's X5 files, both scenarios' banks) ends before
    # DIR_RAML; else the long ones laid out tight and DIR_HIGH; else the cartridge
    texts = {n: p for s in ALL_SCENARIOS for n, p in dirs[s]['files'].items()}
    room, size, big = text_room(a.base, texts)
    at, step = DIR_RAML, None
    root_n = 1186 + len(ALL_ROOT)
    root_n = max([root_n] + [i + 1 for i in fixed])
    entries = {None: root_n, **{s: max(dirs[s]['ids'].values()) + 1 for s in ALL_SCENARIOS}}
    if not room:
        trep, tight = [], {}
        for s in ALL_SCENARIOS:
            use_scenario(s)
            t = text_tight(dirs[s]['files'], trep)
            dirs[s]['files'].update(t); tight.update(t)
        use_scenario(ALL_SCENARIOS[0])
        high, hsize, hbig = text_room(a.base, {**texts, **tight}, DIR_HIGH)
        if tight and high and max(entries.values()) <= dir_entries(DIR_HIGH):
            rep += trep
            at, step, size, big = DIR_HIGH, 'high1st', hsize, hbig
        else:
            at, step = DIR_CART, 'cart1st'
    if step:
        p = os.path.join(BANKS, OPT_OUT, DIR_1ST[step][0], '1ST.BIN')
        if not os.path.exists(p): sys.exit(f'{p}: the text banks leave no room before 0x{DIR_RAML:08X}: run `{step}` first')
        check_stamp(os.path.dirname(p), f'the 1ST for the table\'s place ({step})', rep)
        replace['1ST.BIN'] = p
    over = {k or 'the root': n for k, n in entries.items() if n > dir_entries(at)}
    if over: sys.exit(f'directories with more entries than GFS\'s table at 0x{at:08X} holds ({dir_entries(at)}): {over}')
    if baked_dirs():                                 # (1 Dec 2026) room for each bank file's directory table (bake_dirs after the layout)
        for b, key in ((0, None), (1, 'S1'), (2, 'S2')):
            n = f'_BANK{b}.BIN'
            res = bank_reserve(root_files[n], entries[key], os.path.join(BANKS, 'bankfiles_all', 'dirtab', n))
            root_files[n] = res
            for s in ALL_SCENARIOS:
                if n in dirs[s]['files']: dirs[s]['files'][n] = res
    rep.append('GFS\'s directory table: ' + (f'the RAM CARTRIDGE 0x{DIR_CART:08X} (the largest text bank, {big}, ends at '
                                             f'0x{TEXT_AT + size:08X}): the image needs the cartridge' if at == DIR_CART else
                                             f'work RAM-L 0x{at:08X} (the largest text bank, {big}, ends at 0x{TEXT_AT + size:08X}'
                                             + ('; 1ST built with BANK_DIR_HIGH)' if step else ')'))
               + f'; entries: the root {entries[None]}, ' + ', '.join(f'{s} {entries[s]}' for s in ALL_SCENARIOS)
               + f' of {dir_entries(at)}')
    replace.update(all_s3_scenes(rep))               # (after the 1ST check: `image` runs again after high1st)
    logo_s3 = title_logo_root(a, replace, rep)      # (R6 P27, FIX_TITLE_COLUMN: S3's title picture; the S3 banner is made from it)
    root_files['_CAMPSEL.BIN'] = all_campsel(rep, logo_s3)
    extra_files(a, replace, rep)
    bestiary_s3(a, replace, rep)                     # (9 Dec 2026: S3's own Bestiary overlay and map; S1's and S2's are swapped in by their banks)
    pd_art_files(replace, rep)                       # (core-pd: the Premium Disc's faces, the sprite fixes, from the player's discs)
    art_names_root(a, replace, rep, None if at == DIR_CART else at - TEXT_AT)                  # (the art pass: S3's renamed monsters in its own text banks)
    room_lines_root(a, replace, rep, None if at == DIR_CART else at)    # (round 52: S1's and S2's room lines in S3's room text)
    rename_root(a, replace, rep, None if at == DIR_CART else at, 'all')  # (Rename characters: the names a build gives the cast)
    jp_font_banks(rep, 'all', None, root_files, *[dirs[s]['files'] for s in ALL_SCENARIOS])     # (Japanese English text font: before the files are hashed once each)
    if snow: snow_ground_files(a, dirs, replace, s3, snow, root_built, rep)    # (the maps final: the twins, the containers, 1ST's table)
    # every file once on the disc: the root's added files and each directory's own under one name each (a name two
    # directories hold with other bytes gets a disc name of its own, its records the directory's name)
    disc, by_hash, rename = dict(root_files), {}, {}
    sha = lambda p: hashlib.sha1(open(p, 'rb').read()).hexdigest()
    for n, p in disc.items(): by_hash[(n, sha(p))] = n
    k = 0
    for s in ALL_SCENARIOS:
        for n, p in sorted(dirs[s]['files'].items()):
            h = sha(p)
            if (n, h) in by_hash: rename[(s, n)] = by_hash[(n, h)]; continue
            dn = n
            if n in disc or n in s3.values():
                k += 1; dn = f'_DUP{k:04d}.BIN'
            disc[dn] = p; by_hash[(n, h)] = dn; rename[(s, n)] = dn
    out_dir = os.path.join(IMAGES, a.name or 'all')
    os.makedirs(out_dir, exist_ok=True)
    tmp = a.out or os.path.join(out_dir, 'SF3 Definitive')
    # (30 Nov 2026, DECISIONS round 58 LD1) zones: S1's and S2's modules, directories and copies of the base's small files they read
    # in front of their scene data (tools/disc/zones.py; layout.ORDER_ALL_ZONES); --no-zones / BANKS_ZONES=0: the 29 Nov order
    import layout as LY
    zones_on = os.environ.get('BANKS_ZONES', '1') != '0'
    # (2 Dec 2026, loadlay) S2's battle scenes' files beside the modules (layout.ORDER_ALL_NEAR; BANKS_NEAR=0: the 30 Nov order)
    near_on = zones_on and os.environ.get('BANKS_NEAR', '1') != '0'
    LY.S2_NEAR = s2_near_names(dirs, rename, root_files['_BANK2.BIN'], rep) if near_on else set()
    english_base(replace, 'S3', rep)
    jp_font_banks(rep, 'all_s3', base_bin(a.base), replace)       # (Japanese English text font: S3's own banks)
    try:
        build_disc.build(base_cue(a.base), tmp, replace, disc, repack=True, dedupe_files=True,
                         layout=(LY.ORDER_ALL_NEAR if near_on else LY.ORDER_ALL_ZONES) if zones_on else True, hold=True)
    finally:
        LY.S2_NEAR = set()
    rep.append(f'base: {base_cue(a.base)}; {len(replace)} S3 files replaced, {len(disc)} files added (every directory\'s), '
               f'identical files kept once (--dedupe)')
    recs = build_disc.built_records(tmp)
    rec = lambda dn, n=None: recs[dn] if n is None or n == dn else build_disc.rename_record(recs[dn], n)
    root = [rec(s3[i]) for i in range(2, FIRST_NEW)] + [x if x in ALL_SCENARIOS else rec(x) for x in ALL_ROOT]
    for i in range(FIRST_NEW + len(ALL_ROOT), root_n):
        root.append(rec(fixed[i]) if i in fixed else rec('_BANK0.BIN', ALL_PAD % (i - FIRST_NEW - len(ALL_ROOT))))
    subs = {}
    for s in ALL_SCENARIOS:
        at_id = {i: n for n, i in dirs[s]['ids'].items()}
        lst = []
        for i in range(2, entries[s]):
            if i < FIRST_NEW and (i not in dirs[s]['reuse'] or i not in at_id): lst.append(rec(s3[i]))
            else: lst.append(rec(rename[(s, at_id[i])], at_id[i]))
        subs[s] = lst
    place = build_disc.write_dirs(tmp, root, subs)
    # (26 Nov 2026, DECISIONS.md rounds 35-36: the data-only space passes, a fixed step of the all-in-one) sprite sheets
    # kept once through the tables that read them (tools/disc/space_share.py; SCENARIO_BANKS.md 16.6;
    # it proves every table entry and every other file reads the same bytes, or stops)
    import space_share
    before = len(build_disc.held(tmp + ' (Track 1).bin') or b'') // 2352 or os.path.getsize(tmp + ' (Track 1).bin') // 2352
    # (space-2) plus S1's voice file trimmed to its nine clips and S1/S2's own sprite sets nothing can read cut to their first
    # sector: each proved by its census inside the step (the loader addresses are this layer's banks_map.h)
    import zones as ZN
    try:
        space_share.run(tmp, log=lambda t: (print(t), rep.append('space: ' + t) if not t.startswith('  ') else None),
                        loaders=space_share.loaders_from_map(os.path.join(LAYER, 'banks_map.h')),
                        zones=ZN.load_hot() if zones_on else None)
    finally:
        build_disc.flush(tmp + ' (Track 1).bin')                 # (Track 1 was held in memory since build(): written once, here or by the passes)
    after = os.path.getsize(tmp + ' (Track 1).bin') // 2352
    if baked_dirs(): bake_dirs(tmp, rep)
    place = {k: (l, (n + 2047) // 2048) for k, (l, n) in space_share.Image(tmp).dir_at.items()}
    rep.append(f'space passes: Track 1 {before} -> {after} sectors ({(before - after) * 2048 / 2**20:,.1f} MiB less)')
    sz = os.path.getsize(tmp + ' (Track 1).bin') // 2352
    rep.append('directories: ' + ', '.join(f'{k or "root"} at {l} ({n} sectors)' for k, (l, n) in place.items())
               + f'; Track 1 {sz} sectors ({sz * 2048 / 2**20:,.1f} MiB of data; a 74-minute CD holds 333,000)')
    rep.append(f'image: {tmp}.cue')
    # (the build record) the root's files by name, each scenario directory's as <S>/<name>
    files = {**replace, **root_files, **{f'{s}/{n}': p for s in ALL_SCENARIOS for n, p in dirs[s]['files'].items()}}
    rep.append(image_files_line(out_dir, files, {**root_built, **{f'{s}/{n}': p for s in ALL_SCENARIOS for n, p in dirs[s]['built'].items()}}, 'ALL',
                                image=tmp, image_step='the space passes (tools/disc/space_share.py)'))
    open(os.path.join(out_dir, 'image.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(rep))


def pd_art_files(replace, rep, scen='S3'):
    """(1 Dec 2026, core-pd; PD_PORTRAITS, FIX_SPRITES: tools/data/pd_art.py) the art files the switches change, read from the
    player's discs into BANKS/pd_art_<scen> and put in REPLACE (the S3 root's, or for the PD Standalone Rogan's two sprite files);
    the table words X022 needs written into REPLACE's X022 (a copy: the relinked module stays as it is)"""
    sw = on_switches()
    pp, fs = 'PD_PORTRAITS' in sw and scen == 'S3', 'FIX_SPRITES' in sw
    if not (pp or fs): return
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
    import pd_art
    out = os.path.join(BANKS, 'pd_art_' + scen.lower())
    if os.path.isdir(out): shutil.rmtree(out)
    plan = pd_art.build(out, pp, fs, scen)
    for n, p in list(plan['files'].items()) + list(plan['bigger'].items()): replace[n] = p
    for mod in plan['patches']:
        if mod not in replace: sys.exit(f'pd_art: {mod} is not among the files this image replaces')
        dst = os.path.join(out, mod)
        pd_art.patch_module(plan, mod, replace[mod], dst)
        replace[mod] = dst
    rep += [f'art ({scen}): {line}' for line in plan['report']]


def bestiary_s3(a, replace, rep):
    """(9 Dec 2026, bsty1) the all-in-one's S3 root carries S3's own Bestiary: with HQ_BESTIARY the overlay (S3's chapters) in
    X004.BIN's place and S3HONJ.MPD with the bookcase's back showing books, as the S3 builder does (recipes.build_bestiary;
    docs/BESTIARY.md). S1's and S2's banks swap file 0x1C7 for their own overlays (BESTIARY_FILE), but S3 has no bank file
    swap: until now the root kept the original X004.BIN, whose entry the S3 HQ scenes' HQB_OPEN called at 0x06078000 (its
    literal 0x060481B0 is not code): an undefined-instruction halt, the room blank. The overlay is built for the relinked
    modules' places (bestiary_build.py --modules) as S1's and S2's are"""
    if 'HQ_BESTIARY' not in on_switches(): return
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import build_disc
    out = os.path.join(BANKS, 'bestiary_s3')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    data = os.path.join(ROOT, 'tools', 'data', 'bestiary.py')
    ex = {'HYBRID_EXTRA_CFLAGS': ' '.join(f for f in OPT_FLAGS.split() if 'SCENARIO_BANKS' not in f)}
    img = build_disc.parse_cue(base_cue(a.base))[0]['file']
    for cmd, log in (([data, '--scenario', 'S3', '--out', out], 'data.log'),
                     ([data, 'mpd', '--scenario', 'S3', '--image', img, '--out', out], 'mpd.log'),
                     ([os.path.join(ROOT, 'tools', 'decomp', 'bestiary_build.py'), '--data', os.path.join(out, 'bestiary_data.bin'),
                       '--out', out, '--modules', os.path.join(BANKS, OPT_OUT, 'relinked')], 'overlay.log')):
        if run([sys.executable, '-I'] + cmd, os.path.join(out, log), ex, cwd=ROOT): sys.exit(f'the S3 Bestiary: {os.path.join(out, log)}')
    replace['X004.BIN'] = os.path.join(out, 'X004.BIN')
    replace['S3HONJ.MPD'] = os.path.join(out, 'S3HONJ.MPD')
    rep.append('HQ_BESTIARY (S3): X004.BIN is the overlay (' + open(os.path.join(out, 'bestiary.txt'), encoding='utf-8').read().strip()
               + '), S3HONJ.MPD with the bookcase back showing books')


def extra_files(a, replace, rep):
    """the files the switches rebuild besides the modules and scenes, as the builder does for S3 (15 Nov 2026):
    EFFECT.BIN with the blocks whose C tests a switch that is on (tools/decomp/effects.py), SOUND.ENV from decomp/drv68k
    with the FIX_SND_* switches (decomp_image.sound_driver). Both keep their size and replace the base disc's"""
    sw = on_switches()
    sys.path.insert(0, HERE)
    import option_index
    idx = option_index.index()
    import effects_all
    blocks = effects_all.blocks(list(sw), idx)         # (8 Dec 2026) every block with EFFECTS_FROM_C
    if blocks:
        out = os.path.join(BANKS, 'effect_' + SCEN.lower())
        if os.path.isdir(out): shutil.rmtree(out)
        os.makedirs(out)
        flags = ' '.join(f for f in OPT_FLAGS.split() if 'SCENARIO_BANKS' not in f)
        ex = {'EFFECT_OUT': out, 'HYBRID_EXTRA_CFLAGS': flags}
        tool = os.path.join(ROOT, 'tools', 'decomp', 'effects.py')
        if run([sys.executable, '-I', tool, 'build'] + blocks, os.path.join(out, 'build.log'), ex, cwd=ROOT):
            sys.exit('the effect blocks did not build: ' + os.path.join(out, 'build.log'))
        if run([sys.executable, '-I', tool, 'image', '--out', os.path.join(out, 'EFFECT.BIN')] + blocks,
               os.path.join(out, 'image.log'), ex, cwd=ROOT) or not os.path.isfile(os.path.join(out, 'EFFECT.BIN')):
            sys.exit('EFFECT.BIN was not written: ' + os.path.join(out, 'image.log'))
        replace['EFFECT.BIN'] = os.path.join(out, 'EFFECT.BIN')
        write_cflags(out, flags.split())
        open(os.path.join(out, 'blocks.txt'), 'w', encoding='utf-8', newline='\n').write(' '.join(blocks) + '\n')
        rep.append('EFFECT.BIN: blocks ' + ', '.join(blocks) + ' rebuilt with '
                   + ', '.join(sorted(n for n in sw if (idx.get(n) or {}).get('effects') or n == effects_all.SWITCH)))
    snd = sorted(n for n in sw if n.startswith('FIX_SND_'))
    if snd:
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
        import build_disc, decomp_image
        replace['SOUND.ENV'] = decomp_image.sound_driver(build_disc.parse_cue(base_cue(a.base))[0]['file'], snd,
                                                         os.path.join(BANKS, 'sound_' + SCEN.lower()))
        write_cflags(os.path.join(BANKS, 'sound_' + SCEN.lower()), [f'-DOPT_{n}=1' for n in snd])   # (build_driver.py's)
        rep.append('SOUND.ENV: the driver built from its C with ' + ', '.join(snd))


def order_root(track1, ids, reuse, s3):
    """the root directory in Complete S1's order: S3's records, the reused places' records the S1 files', then the
    files after S3's by id (GFS reads the records in order: a file's id is its place)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import build_disc
    from iso_patch import build_sector
    raw = bytearray(open(track1, 'rb').read())
    t1 = build_disc.Track1.__new__(build_disc.Track1); t1.raw = raw
    pvd = bytearray(t1.user(16))
    root = pvd[156:190]
    lba, size = build_disc.rec_extent(root), build_disc.rec_size(root)
    recs = build_disc.records(t1, lba, size)
    by = {build_disc.rec_name(r).split(b';')[0].decode('latin1'): r for r in recs[2:]}
    at_id = {i: n for n, i in ids.items()}
    out = recs[:2]
    for i in range(2, max(at_id) + 1):
        if i < FIRST_NEW and i not in reuse:
            out.append(by[s3[i]])
        else:
            out.append(by[at_id[i]])
    secs = build_disc.pack_dir(out)
    have = (size + 2047) // 2048
    if len(secs) > have: sys.exit(f'the ordered root needs {len(secs)} sectors, it has {have}')
    dsize = len(secs) * 2048
    out[0] = build_disc.set_extent_size(out[0], lba, dsize)
    out[1] = build_disc.set_extent_size(out[1], lba, dsize)
    secs = build_disc.pack_dir(out)
    for k in range(have):
        t1.write(lba + k, secs[k] if k < len(secs) else b'')
    pvd[156:190] = build_disc.set_extent_size(root, lba, dsize)
    t1.write(16, bytes(pvd))
    open(track1, 'wb').write(t1.raw)
    print(f'root directory ordered: {len(out)} records ({len(reuse)} S3 scene files\' places reused), {len(secs)} sectors')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('step', choices=['ref', 'copy', 'new', 'compare', 'layer', 'relink', 'banks', 'image'] + sorted(DIR_1ST))
    ap.add_argument('what', nargs='?')
    ap.add_argument('--opt', action='store_true', help='new: with OPT_SCENARIO_BANKS (and the layer\'s map)')
    ap.add_argument('--files', help='new S3|S1|S2|PD: only these scene files (NAME[,NAME]), each relinked as the whole '
                    'disc\'s would be, into <WHAT>_files beside the disc\'s folder (fitcheck: the files a switch changes)')
    ap.add_argument('--name', help='image: the folder under Work/banks/images (default s1)')
    ap.add_argument('--out', help='image (S1, S2, PD): the image\'s files PREFIX.cue, PREFIX (Track N).bin in place of '
                    '<images>/<name>/SF3 Complete <S> (the builder\'s output); image.txt stays in <images>/<name>')
    ap.add_argument('--copy', dest='copy_dir', help='the new copy\'s folder name beside the repository (default '
                    'sf3sync_banks_new): another one while builds run from the first')
    ap.add_argument('--ref-copy', help='the frozen reference copy (folder name beside the repository; BANKS_REF)')
    ap.add_argument('--cache', help='the analysis cache folder under Work/banks (BANKS_CACHE)')
    ap.add_argument('--refout', help='the ref builds: folder under Work/banks (default ref)')
    ap.add_argument('--newout', help='the option-off new builds: folder under Work/banks (default new)')
    ap.add_argument('--base', default='original', choices=('original', 'translated'),
                    help='image: the S3 disc the image is built on: the original, S3JP (default; its text banks put GFS\'s '
                    'directory table on the RAM cartridge: text_room), or the fan translation\'s image')
    ap.add_argument('--switches', '--options', dest='options', help='the build switches on, NAME,NAME (the builder passes the player '
                    'choices; default: the scenario Complete template locked mods and defaults; BANKS_OPT_FLAGS overrides both; '
                    '--options is the old name)')
    ap.add_argument('--scenario', default='S1', choices=sorted(SCENARIOS),
                    help='layer, banks, image: the scenario the Complete image carries (default S1)')
    ap.add_argument('--sync', dest='sync', action='store_true', default=None,
                    help='the all-in-one with the Synchronology (phase 1; -DBANK_SYNC=1; the builder: chronological-cut on)')
    ap.add_argument('--no-sync', dest='sync', action='store_false', help='the all-in-one without it (overrides BANKS_SYNC)')
    ap.add_argument('--no-zones', action='store_true', help='image ALL: no per-scenario zones (the 29 Nov layout; BANKS_ZONES=0)')
    a = ap.parse_args()
    if a.no_zones: os.environ['BANKS_ZONES'] = '0'
    if a.sync is not None:                       # (explicit: the environment's BANKS_SYNC is replaced for this run's children too)
        global SYNC
        SYNC = ALL and a.sync
        os.environ['BANKS_SYNC'] = '1' if a.sync else '0'
    if a.step != 'ref' and a.scenario in ('S1', 'S2'):
        sys.path.insert(0, os.path.join(ROOT, 'tools'))
        import cachestamp                   # a build on the dev's Work folder: its port and tables must be as new as the tools
        cachestamp.require(WORK, 'port', a.scenario)
        cachestamp.require(WORK, 'data')
    if a.scenario == 'PD' and a.step in ('new', 'relink', 'layer', 'banks', 'image'):
        sys.path.insert(0, HERE)                # the PD's originals (Work/pdstand/base) as pd_base.py makes them now
        import pd_base
        bad = pd_base.stale(SCENARIOS['PD']['standalone']['base'])
        if bad:
            sys.exit(f'STALE pdstand base: {", ".join(bad)} differ from what tools/decomp/pd_base.py makes now '
                     f'(a table fix since it was made): python -I tools/decomp/pd_base.py make')
    use_scenario(a.scenario)
    set_opt_flags(None if a.options is None else a.options.split(','), a.scenario)
    if dataonly.on() and a.step != 'ref':           # (27 Nov 2026) the data-only build: the layout record's maps first
        rec = dataonly.load()
        why = dataonly.check(rec, a.options.split(',') if a.options is not None else [])
        if why: sys.exit('data-only: ' + why)
        dataonly.unpack(BANKS, rec)
    global NEW, REF, CACHE, REFOUT, NEWOUT
    if a.copy_dir: NEW = os.path.normpath(os.path.join(ROOT, '..', a.copy_dir))
    if a.ref_copy: REF = os.path.normpath(os.path.join(ROOT, '..', a.ref_copy))
    if a.cache: CACHE = os.path.join(BANKS, a.cache)
    if a.refout: REFOUT = a.refout
    if a.newout: NEWOUT = a.newout
    if a.step == 'ref':
        sys.exit(build(REF, a.what, os.path.join(BANKS, REFOUT, a.what)))
    if a.step == 'copy':                          # the new copy refreshed (before queueing `new` builds)
        fresh_new(); return
    if a.step == 'new':
        if not os.path.exists(os.path.join(NEW, 'decomp')): sys.exit('no new copy: run the copy step first')
        if a.files:                                 # (26 Nov 2026) only these scene files, into <WHAT>_files (emptied first)
            if a.what == 'modules': sys.exit('--files: scene files only (WHAT S3, S1, S2, PD)')
            files = [f.strip().upper() + ('' if f.strip().upper().endswith('.BIN') else '.BIN') for f in a.files.split(',') if f.strip()]
            out = os.path.join(BANKS, OPT_OUT if a.opt else NEWOUT, a.what + '_files')
            if os.path.isdir(out): shutil.rmtree(out)
            sys.exit(build(NEW, a.what, out, a.opt, files))
        sys.exit(build(NEW, a.what, os.path.join(BANKS, OPT_OUT if a.opt else NEWOUT, a.what), a.opt))
    if a.step == 'compare':
        sys.exit(compare(a.what))
    if a.step in DIR_1ST:                         # 1ST with the directory table on the RAM cartridge (cart1st) or from
        # DIR_HIGH in work RAM-L (high1st, 17 Nov 2026): the place `image` chose (text_room, text_tight)
        if not os.path.exists(os.path.join(NEW, 'decomp', 'include', 'banks_map.h')): sys.exit('no new copy with the map')
        folder, flag = DIR_1ST[a.step]
        sync_map(NEW)
        out = os.path.join(BANKS, OPT_OUT, folder)
        # (24 Nov 2026) 1ST relinked as `relink` links it (relink_modules.py over the option-off packed build, relaxed
        # unless BANKS_RELAX=0), not packed: no function kept as the original's code (OPEN_ISSUES O17)
        cmd = [sys.executable, '-I', os.path.join(NEW, 'tools', 'decomp', 'relink_modules.py'), 'build', '1ST',
               '--packed', os.path.join(BANKS, NEWOUT, 'modules'), '--out', out] + (['--relax'] if relax_on() else [])
        ss_ext = first_hole(OPT_FLAGS)            # (5 Dec 2026) the spell slots' reservation, as `relink` keeps it (and the snow table's)
        if ss_ext: cmd += ['--hole', f'1ST:{ss_ext[0]:#x}:{ss_ext[1]}:zero']
        clear_stamp(out)                          # (16 Nov 2026: stamped as the other stages; `image` checks it when it
        if dataonly.on():                         # (data-only) the packed 1ST as the relinked one, the record's map and manifest
            if ss_ext: sys.exit('data-only: OPT_SPELL_SLOTS needs 1ST relinked (its reservation is code in the packed 1ST)')
            os.makedirs(out, exist_ok=True)
            shutil.copyfile(os.path.join(BANKS, NEWOUT, 'modules', '1ST.BIN'), os.path.join(out, '1ST.BIN'))
            if not os.path.isfile(os.path.join(out, '1ST.BIN.map')): sys.exit(f'data-only: the layout record has no {out}/1ST.BIN.map')
            stamp(out); write_cflags(out, (OPT_FLAGS + ' ' + flag).split())
            print('1 relinked, 0 not: [] (data-only stand-in)')
            sys.exit(0)
        rc = run(cmd, os.path.join(out, 'build.log'),            # takes this 1ST)
                 {'SCENES_CACHE': CACHE, 'HYBRID_EXTRA_CFLAGS': OPT_FLAGS + ' ' + flag,
                  **({'BUILD_ORIGINALS': SC['standalone']['base']} if 'standalone' in SC else {})})
        if not rc and not os.path.isfile(os.path.join(out, '1ST.BIN')): rc = 1      # (relink_modules: NOT RELINKED)
        if not rc:
            stamp(out); write_cflags(out, (OPT_FLAGS + ' ' + flag).split())
            mp = os.path.join(out, 'manifest.json')
            if os.path.isfile(mp): json.dump(data_words(json.load(open(mp))), open(mp, 'w'), indent=0)
        sys.exit(rc)
    dict(layer=layer, relink=relink, banks=banks, image=image)[a.step](a)


if __name__ == '__main__':
    main()
