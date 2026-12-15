"""The overnight regression run (17 Nov 2026): long tests on the user's own CPU through scripts, one summary to read.

    python -I tools/nightly.py queue [--date YYYY-MM-DD] [--quick] [--only STEP,..] [--skip STEP,..]
    python -I tools/jobq.py run                       (the job queue starts the jobs as the CPU allows; --budget, --target)
    python -I tools/nightly.py summary [--date D]     -> Work/nightly/<date>/SUMMARY.md (also printed)

`queue` adds one job a step to tools/jobq.py (Work/jobq; each job's log Work/jobq/nt-<step>.log) and writes
Work/nightly/<date>/plan.json. Each job is `python -I tools/nightly.py step --date D STEP`: it runs the step's checks and
writes Work/nightly/<date>/<step>/result.json, the checks' logs beside it (<check>.log). Everything a job builds or writes
is inside Work/nightly/<date>/ (TMP too: tmp/<step>), never in a folder other work uses (Work/banks, Work/decomp_build ...);
only the tools' own content-keyed caches are shared. `summary` reads the results (and the queue, for a job that was
dropped or never ended) and writes SUMMARY.md: the verdict line, a table of every check with PASS / FAIL / SKIP / NOT RUN
and a one-line reason, then the failures' last log lines. `queue --quick` is the short run (fast, planted, wide, prison,
fixbatch: about 30 minutes); `accept` makes the last run's switch-off module hashes the baseline of `ident`.

Steps (slots: what the job gives the queue's CPU budget):
  fast      1  build_tools_test, builder test_codespace, catalog --check, wording check, codespace --check,
               map_check (self-test; S3's maps), check_templates --structure (Work/templates' columns against their target files, the example rows);
               (2 Dec 2026) the builder's plan tests of the late merges: test_upkeep_items (the 1-2 Dec items' catalog entries, OPT_ names, the
               switches each template plans), test_framework, test_scene_reread_skip, test_rename_names, test_retail_debug_sync, tools/disc/
               test_layout.py (S2_NEAR / ORDER_ALL_NEAR's layout), tools/data/test_pd_art.py (PD_PORTRAITS, FIX_SPRITES; the player's discs);
               narrow_lint (2 Dec 2026: the narrow forms of the widened ids against tools/decomp/narrow_lint_allow.json), wide_tools_test (its and range_readers' tests)
  ext       1  build_modules.py --pack --pack-keep X002 X003 X013 X017 X031 X033 off and with EXTENDED_SPECIALS; ext_specials_probe,
               _class, _names, _recompute, _tables tests (docs/EXTENDED_SPECIALS.md section 6); ext_specials_battle_test
               (lockstep, the switch-on modules against the originals on the user's battle states 4, 6, 9, 4,000 frames)
  wide      1  X012 / X019 / X003 / the look modules built off and with WIDE_MONSTER_IDS (and FIX_KRAKEN_SLOW,
               EXTENDED_SPECIALS, SCENARIO_BANKS as each test's docstring names); wide_ids_writer, bank, look, name tests;
               the battle tests on a test disc of the step's own (wide/bankdisc: the original S3 disc copied, battle 81's
               monster bank in VOICEEG.DAT, file 448) with the seven look modules built with MON_BANK_FILE 448:
               wide_ids_battle_test (X012) and wide_ids_look_battle_test (all seven), S3 battle 301 from its load, 600
               frames; PASS when the logic is the original's and the monsters' +0x72 is set in the switch-on run
  prison    1  S2's X1BTL221 built off and with FIX_PRISON_GLITCH (scenes.py); prison_stash_test the original's way and --fix
  fixbatch  1  the 14 modules of emu/fixbatch_test.py built off and with the Definitive preset (+ the batch B switches);
               its cases poison snapshot guests queue hud
  mods      1  (2 Dec 2026) the 1-2 Dec merges' own tests (docs/ENGINEERING_LOG.md 2 Dec): friend_rates.py (the PD_FRIENDSHIP_RATES header),
               X013 X018 X031 X033 off and with DIFFICULTY_ALWAYS + FIX_GAROSH_GROWTH, X013 with PD_FRIENDSHIP_RATES, S1's X1RINOIN scene off and
               with RESERVES_IN_SHOPS; fixbatch_test cases difficulty_always garosh friendship reserves (golden, as fixbatch's); X012 off and with
               NEW_ATTACK_TARGETING: emu/new_attack_targeting_test.py (every range byte's cells against the plan's diamond; PASS on RESULT PASS);
               X013 off and with RESTORED_FRIENDSHIPS (test types): emu/restored_friends_test.py cases (RESULT PASS); X007 X014 off and with
               COMBAT_FADE_PCT=50, X017 off and with ENEMY_STATUS, X002 X013 X014 X007 with COMBAT_FAST_LOAD (builds
               only: 0 problems). Not covered here: FIX_PD_YASHA_RULE (its case needs X013 relinked in an image: the Definitive's story/own-start
               runs play it, `fixbatch_test.py yasha` by hand), the rename window, PD_PORTRAITS / FIX_SPRITES / JANE_PD_DATA (test_pd_art in fast)
  fit_opt   2  (2 Dec 2026) tools/decomp/fitcheck.py with the switches no template turns on: COMBAT_FADE_PCT=50, NEW_ATTACK_TARGETING,
               RESTORED_FRIENDSHIPS added (S1 S2 ALL --off --ident; ALL --enable retail-debug-mode; ALL --sync): the engine still fits with them on,
               the switch-off modules equal the ident baseline
  pc_compile 2  (3 Dec 2026) SF3PC's tools/pc_check.py --src <this checkout> --jobs 2 on ALL units (no --changed-since): the
               PLATFORM_PC compile of the shared game C (DECISIONS 3 Dec, S5 a); FAIL lists the failed units, one line each. 1 min
               warm, 13-18 min cold (after any decomp/include or tools/decomp change). SKIP when SF3PC is missing. After fixbatch,
               before ident (the C-only checks; fitcheck runs the changed units only, once a branch)
  branches  3  every unmerged branch with a worktree under Work/tmp/*/wt: commits behind main, merge conflicts y/n (git merge-tree), and
               on a clean merge that changes engine code, tools/decomp/fitcheck.py (S2, all-in-one) in a temporary worktree of the merge
  ident     1  the 35 modules packed (--pack --pack-keep) with no switch on, and (24 Nov 2026) the engine laid out from
               scratch over them as the images carry it (relink_modules.py build --relax: engine/): each file's hash against
               the baseline (Work/nightly/baseline/ident.json, `nightly.py accept`); the first run writes it. Not the originals'
               bytes (the C is a rewrite, not a match): a change of the switch-off build shows as a differing module
  lockstep  3  emu/base_lockstep.py: the Base build (ident's relinked switch-off engine) against the original disc on the user's
               real-play states (battles 4, 6, 9, 15, towns 11, 13, 22; 12,000 frames each, --auto, the seed frozen),
               the logic compared frame by frame: "same logic and results, timing may differ" (after ident, waiting only);
               a state that differs is played 8 times more by both runs with small delays (--spread 8, 23 Nov 2026:
               parity is the original's own timing spread) and fails only when no delay removes the difference
  img_s1    3  tools/builder/build.py definitive-s1 --force into Work/nightly/<date>/img_s1, then boot_check --cart none
  img_s2    3  the same for definitive-s2
  img_s3    3  emu/alltest_build.py definitive (the Definitive preset's switches the builder's S3 recipe would apply; the
               recipe itself refuses while the template lists items it can't build yet), then boot_check
  img_pd    3  tools/builder/build.py definitive-pd --force (27 Nov 2026: the Definitive Standalone: Premium Disc, the recipe
               running banks_build.py's copy, layer, new modules, new modules --opt, relink, new PD --opt, banks, image with the
               template's switches), then boot_check --scene 27 --cart none
  play_s1   1  emu/standalone_battle.py: S1's image from power-on to its field, battle 1's row requested there (synthetic:
               S1's new game starts in a field), AI-led to the end                                    (after img_s1)
  play_s2   1  the same for S2 (battle 201)                                                                (after img_s2)
  bank_battles  1  per-bank battle numbering (OPT_BANK_BATTLES): the scenario layer built off / 1 / 2 for S1 and S2, off
               byte-identical to the night's images' layers; the S2 image with the layer at 2: battle 201 from power-on,
               its win recorded (won flag, rounds); emu/bank_battles_test.py (sh2emu, SYNTHETIC banks S1 and S2 sharing a
               battle id) on each layer                                                               (after img_s2)
  story_s3  1  emu/story_run.py on the S3 image, 60,000 frames                                             (after img_s3)
  story_s1, story_s2  1  emu/story_run.py --standalone on the S1 / S2 Standalone image, 300,000 frames: power-on, the new
               game straight into the scenario's first scene, its story battles followed (AI-led, forced wins, forced
               moves); "story battles reached N of M, faults, stalls"; PASS without a fault        (after img_s1 / img_s2)
  all_build_on, all_build_off   3  emu/alltest_build.py all / base --own-start: the all-switches and the no-switch S3 images
               from HEAD, then each image's own start state (emu/own_start.py: power-on, new game, battle 301 AI-led,
               the field after it where a scene request is taken; about 40,000 frames), check "own start state"
  all_on_k, all_off_k (k 0-2)   1  emu/alldrive.py over a third of the S3 battle rows on each image (12,000 frames a row),
               from the image's own start (--request: the resident 1ST, X001-X006 are the image's, so FIX_CD_STALL,
               X006's MAGIC_RANGE_DISPLAY part and the X002/X003/X005 fixes run); when it couldn't be made, from the
               original disc's debug-menu state Work/runs/x018/dbg_0.state as before (the result line says which)
  all_report 1  emu/alltest_summary.py: new problem rows (crash, stall >= 900 frames, driver error) in the all-on run
               that the no-switch run doesn't have
  pc        2  (26 Nov 2026; NOT in the default run: `queue --only pc`, or `step --date D pc`; 3-9 minutes) the SF3PC project's
               tools/nightly_pc.py on one commit: the PC program built from that commit's C (PLATFORM_PC), booted headless, its
               lockstep log against the Beetle reference, the funcdiff quick set. PASS on exit 0; the head and tail of its
               summary.txt are the check's reason (Work/pc_tests/nightly/<date>/summary.txt, copied to the step's folder).
               The commit: --ref (`queue --pc-ref`, `step --ref`), else this checkout's HEAD when it has the PLATFORM_PC
               alternatives (decomp/include/sf3.h), else the branch pc-compat-2 (until that is on main). SKIP when the
               SF3PC folder or its tools/nightly_pc.py is missing. SF3PC is only run, never pulled, fetched or pushed
               (another session works there); the script serialises itself; the step gives it --jobs 4.
  The all-in-one (26 Nov 2026; NOT in the default run: `queue --only img_aio,story_aio,sync_aio,all_build_aio,all_aio,all_report`
  or the steps queued one by one):
  img_aio   7  tools/builder/build.py definitive --force: the all-in-one Definitive with the builder's defaults (the
               Synchronology is Core: always on; img_aio_nosync, dropped 27 Nov 2026, built the same image);
               then boot_check (the cartridge as the build record says)
  story_aio_s1..s3   1  emu/story_run.py on that image: the Campaign select in Gabriel's room
               takes the scenario (story_run --campsel, auto from the build record), then S3 as story_s3 (60,000 frames),
               S1 / S2 as story_s1 / story_s2 (300,000 frames)                                   (after img_aio)
  sync_aio  1  emu/sync_run.py on img_aio: the Synchronology's scripted run from power-on (SYNC_FRAMES); PASS when no check
               failed and no fault (the switches done, and why it stopped, are the reason). With phase 2's SYNTHETIC
               steps (sync_run's DEFAULT_EVENTS, SYNC_KILL_FIRST): a line cut runs only from its scene's own event   (after img_aio)
  all_build_aio  1  emu/own_start.py on img_aio (no build): its own start state for the sweep, check "own start state"
  all_aio_k (k 0-2)  1  emu/alldrive.py over a third of the S3 battle rows on img_aio from that start, as all_on_k
  load_aio  1  (30 Nov 2026) emu/load_check.py: the load times of about 20 transitions, from two recorded runs on the all-in-one with the
               CD-log core (emu/cdlog_wrap.py: the V-blanks dark, the CD reads and the seek time of each fade-out / fade-in window):
               story_run S1 (boot to the title, Gabriel's room, S1's first scenes, the field, battle 1's start and end, its combats)
               and sync_run (the Synchronology's first switches). Each window against Work/nightly/baseline/load_s1.json /
               load_sync.json (the first run writes them; `nightly.py accept` after an intended change): FAIL when a transition's
               dark V-blanks or seek time is more than 10 % (and 6 V-blanks / 100 ms) longer; faster ones are reported. SKIP without
               the CD-log core (SF3_CDLOG_CORE, P:/sf3-toolchain/beetle-saturn-cdlog). The image: `queue --image CUE`, else
               img_aio's; the table is load_aio/load_<run>.md                                                     (after img_aio)
  room_aio  1  (30 Nov 2026) emu/one_room_play.py cases s1 s2 s3 sync cancel lock load2 load3 instant on the all-in-one: the one Gabriel's
               room's play (each campaign's opening lines in order, cancel, the held confirm, Load of the real saves, Message Speed
               Instant); each case a check, PASS when it prints PASS                                                (after img_aio)
  all_report also compares the aio rows (when there are any) with the off rows; with no off rows of the date's own it
               takes the latest earlier date's (the switch-off build is ident's, byte for byte) and says which

A step's checks run one after another; a step whose image build fails drops its dependants (jobq --if-ok), which the summary
lists as NOT RUN. Rerunning `queue` for the same date adds the steps again (a finished step's results are overwritten).
Not included: the scene-file identity of the scenario builds (banks_build.py compare: the switch-off packed scene builds
of S1, S2 and the PD, about an hour of builds, against a frozen reference copy that has to be refreshed by hand after
every intended change; not cheap enough yet: an ident-style hash baseline of `banks_build.py new S1|S2|PD` would do it).
Added 18 Nov 2026: story_s1, story_s2, lockstep, img_pd, the ext / wide battle tests, the sweep's own start states."""
import os, sys, re, json, time, hashlib, argparse, subprocess, traceback

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from paths import WORK

PY = sys.executable
NIGHTLY = os.path.join(WORK, 'nightly')
DEC, BLD = 'tools/decomp/', 'tools/builder/'
BUILD_MODULES = DEC + 'build_modules.py'
B_EXTRA = 'FIX_BATTLE_START_QUEUE,FIX_TURN_LIST_SIZE,FIX_HUD_FACE_CURSOR,FIX_DEAD_GUESTS_LIST,FIX_PARTY_STATUS_NIBBLES,FIX_POISON_FLOOR'
FIX_MODULES = 'X002 X003 X005 X006 X007 X008 X013 X014 X022 X023 X024 X027 X032 X045'.split()
FIX_CASES = ['poison', 'snapshot', 'guests', 'queue', 'hud']
STATES = 'E:/RetroArch-Win64/states/Beetle Saturn/GS-9203_V1.001.state'
START_STATE = os.path.join(WORK, 'runs', 'x018', 'dbg_0.state')       # alldrive's start: the original disc's battle debug menu
DRIVE_PARTS, DRIVE_FRAMES, STORY_FRAMES = 3, 12000, 60000
STANDALONE_STORY_FRAMES = 300000         # story_s1 / story_s2: about 50 minutes each at the emulator's ~100 frames a second
LOCKSTEP_STATES, LOCKSTEP_FRAMES = '4,6,9,15,11,13,22', 12000      # the user's battle (4, 6, 9, 15) and town (11, 13, 22) states
LOCKSTEP_SPREAD = 8                      # base_lockstep --spread: runs of the perturbed original for a state that differs
EXT_BATTLE_STATES = [STATES + n for n in ('4', '6', '9')]           # docs/EXTENDED_SPECIALS.md section 6's battle states
WIDE_STATE = os.path.join(WORK, 'runs', 'scenes', 'sc4_load.state')  # S3 battle 301 (battle number 81) from its load
WIDE_BANK_FILE, WIDE_BATTLE = 448, '81=X1BTL301.BIN'               # the bank in VOICEEG.DAT (file 448, unused in that battle)
WIDE_BANK_MODULES = 'X005 X007 X008 X012 X013 X014 X017'.split()
# (26 Nov 2026) build.py definitive's extra options. (27 Nov 2026) img_aio_nosync dropped: the Synchronology
# (chronological-cut) is a locked Core item, so `--disable chronological-cut` changed nothing and the image equalled img_aio
AIO = {'img_aio': []}
LOAD_S1_FRAMES, LOAD_SYNC_FRAMES = 90000, 60000    # load_aio's two recorded runs (story_run reaches battle 1's end at about 55,000 frames)
ROOM_CASES = 's1 s2 s3 sync cancel lock load2 load3 instant'.split()
SYNC_SHORT = 3                           # (2 Dec 2026) sync_aio fails this many switches below the baseline's count (sync_switches.json)
SYNC_FRAMES = 300000                    # sync_aio: as long as a Standalone story run (about 50 minutes)
# sync_aio's SYNTHETIC steps (26 Nov 2026, syncreg): phase 2's proof run's (s2p_run3, SYNC_BATTLES "Phase 2"). A line cut
# switch is made by the leaving scene's own C at its cut line (S1's meeting: X1SARA3 f_0605E17C, from cell 2's event), so the
# guide's forced move 43 -> 6 skips the cut and its checks fail: the meeting's cell (and the exits the guide would force)
# are stepped on as the leader's walk sets them; B3's two leaders fall first, the rest by the game's own rules (switch 8)
# (27 Nov 2026, sync3a) the switching point's two cuts run from their scenes' own entries (S2 83.1, 83.2): no step. Switch
# 33's trigger (the user, round 42: Synbios leaving Lookover Tower for the Great Wall) is Lookover Tower's exit 3 (S1 134):
# stepped on, so the switch fires by the scene's own exit instead of the guide's forced move
# (15 Dec 2026, r6sync) sync_run takes its own DEFAULT_EVENTS when given no --event: the steps for the 53-switch table (13 Dec
# 2026), this list's included. The list kept here (the 47 / 55-switch tables') lacked switch 6's command building and switch 10's
# Balsamo chain (S1_OBRIGHT): empty, so the nightly runs what a plain sync_run runs
SYNC_EVENTS = []
# (1 Dec 2026) B3 is split at the first boss's fall (the generals' cut-in): only 0x87 falls first (b3g_proofA's option); the
# old '1:8:0x80,0x87' dropped both bosses at once, the game's both-down rule ended the battle and the cut-in never ran
SYNC_KILL_FIRST = ['1:8:0x87']
# (27 Nov 2026) S2's battle B5 (row 11) restarted itself at any end until fix-fake-fns (O140: X1BTL205's warp table had
# been compiled as a fake function); the run's forced wins then set the victory's exit 83.2. Not needed since: empty.
SYNC_BATTLE_EXIT = []
# (27 Nov 2026, sync4: the Synchronology's phase 3) the waterfall's split battles cut where the battles reach their trigger
# points (S1 B15's ambush, its bridge, S2 B10's end of the map): --split-aids (SYNTHETIC, like the forced wins) takes the
# AI-led forces there, and no forced win ends those battles before their cut
SYNC_SPLIT_AIDS = ['--split-aids']
# (27 Nov 2026, sync5) the AI-led force lost S1 B15's third part three times in run1 (each a retry of switches 24-27):
# early forced wins in that battle once 27 switches are done (SYNTHETIC, like the forced wins) take the run on
SYNC_QUICK_WIN = ['1:20:27']

# step: (slots, after, in the quick run)
STEPS = {
    'fast': (1, [], True), 'ext': (1, [], True), 'wide': (1, [], True), 'prison': (1, [], True), 'fixbatch': (1, [], True), 'mods': (1, [], False), 'fit_opt': (2, [], False), 'pc_compile': (2, [], False),
    'ident': (1, [], False), 'lockstep': (3, [], False),
    'img_s1': (3, [], False), 'img_s2': (3, [], False), 'img_s3': (3, [], False), 'img_pd': (3, [], False),
    'orig_check': (1, ['img_s1', 'img_s2'], False),
    'play_s1': (1, ['img_s1'], False), 'play_s2': (1, ['img_s2'], False), 'story_s3': (1, ['img_s3'], False),
    'bank_battles': (1, ['img_s2'], False),
    'story_s1': (1, ['img_s1'], False), 'story_s2': (1, ['img_s2'], False),
    'all_build_on': (3, [], False), 'all_build_off': (3, [], False),
    'all_report': (1, [], False),
    'branches': (3, [], False), 'pc': (2, [], False),
}
for _k in range(DRIVE_PARTS):
    STEPS[f'all_on_{_k}'] = (1, ['all_build_on'], False)
    STEPS[f'all_off_{_k}'] = (1, ['all_build_off'], False)
    STEPS[f'all_aio_{_k}'] = (1, ['all_build_aio'], False)
for _i in AIO:                           # (26 Nov 2026) the all-in-one
    STEPS[_i] = (7, [], False)
    for _s in ('s1', 's2', 's3'): STEPS[f'story_{_i[4:]}_{_s}'] = (1, [_i], False)
STEPS['sync_aio'] = (1, ['img_aio'], False)
STEPS['load_aio'] = (1, ['img_aio'], False)
STEPS['room_aio'] = (1, ['img_aio'], False)
STEPS['all_build_aio'] = (1, ['img_aio'], False)
STEPS['all_report'] = (1, [f'all_{t}_{k}' for t in ('on', 'off', 'aio') for k in range(DRIVE_PARTS)], False)
# builds that share a work folder run one after another (the first night, 17 Nov 2026: img_s1 and img_s2 raced on the
# builder's banks_cache entry for S3, and all_build_on and img_s3 on decomp_build/S3/scenes/image); waiting only, so
# one failing doesn't drop the next (no --if-ok)
# img_pd waits for img_s2 (the scenario layer's builds share the builder's analysis cache); lockstep for ident, whose
# switch-off modules it plays (waiting only: an ident FAIL is a baseline difference, the modules are still there)
SERIAL = {'img_s2': ['img_s1'], 'img_pd': ['img_s2'], 'all_build_off': ['img_s3'], 'all_build_on': ['all_build_off'],
          'lockstep': ['ident'], 'img_aio': ['img_pd']}
AIO_STEPS = list(AIO) + [f'story_{i[4:]}_{s}' for i in AIO for s in ('s3', 's1', 's2')] + ['sync_aio', 'load_aio', 'room_aio', 'all_build_aio']
ORDER = ['branches', 'img_s1', 'img_s2', 'img_s3', 'img_pd', 'orig_check'] + AIO_STEPS[:len(AIO)] + ['all_build_on', 'all_build_off', 'fast', 'ext', 'wide', 'prison', 'fixbatch', 'mods', 'fit_opt', 'pc_compile',
         'ident', 'lockstep', 'play_s1', 'play_s2', 'bank_battles', 'story_s3', 'story_s1', 'story_s2'] + AIO_STEPS[len(AIO):] + \
        [f'all_{t}_{k}' for k in range(DRIVE_PARTS) for t in ('on', 'off', 'aio')] + ['all_report', 'pc']
# steps a default `queue` leaves out (`queue --only pc` runs them): the PC check needs the SF3PC project; the all-in-one's
# (26 Nov 2026) are two more 7-slot builds and six long story runs
OPT_IN = {'pc'} | set(AIO_STEPS) | {f'all_aio_{k}' for k in range(DRIVE_PARTS)}


# ---------------------------------------------------------------- running a step

class Step:
    """one step's folder, environment and the checks it records"""
    def __init__(self, date, name):
        self.date, self.name = date, name
        self.dir = os.path.join(NIGHTLY, date, name)
        self.tmp = os.path.join(NIGHTLY, date, 'tmp', name)
        os.makedirs(self.dir, exist_ok=True); os.makedirs(self.tmp, exist_ok=True)
        self.root = os.path.join(NIGHTLY, date)
        self.checks = []
        self.env = dict(os.environ, TMP=self.tmp, TEMP=self.tmp, TMPDIR=self.tmp, PYTHONIOENCODING='utf-8', PYTHONUNBUFFERED='1',
                        SF3_CDCACHE=os.environ.get('SF3_CDCACHE', '1'))
        # (1 Dec 2026) every emulator run reads its image from memory: the core's CD read thread froze lockstep state 15 and
        # the sweep's all_off_0 / all_off_2 rows in the 30 Nov night (STALL inside retro_run, exit 75); story_run / sync_run
        # already default to it, SF3_CDCACHE=0 opts out

    def log(self, name):
        return os.path.join(self.dir, re.sub(r'[^A-Za-z0-9_.-]+', '_', name) + '.log')

    def run(self, name, cmd, env=None, ok=None, timeout=4 * 3600, cwd=ROOT):
        """one check: cmd run from the repository, its output in <name>.log; PASS when it exits 0 (and ok(output), a
        (bool, reason) function, agrees), else FAIL; the reason is the last line that says something"""
        t = time.time()
        e = dict(self.env); e.update(env or {})
        try:
            r = subprocess.run([str(c) for c in cmd], cwd=cwd, env=e, capture_output=True, text=True, errors='replace', timeout=timeout)
            out, rc = r.stdout + (('\n' + r.stderr) if r.stderr.strip() else ''), r.returncode
        except subprocess.TimeoutExpired as ex:
            out, rc = (ex.stdout or '') if isinstance(ex.stdout, str) else '', -1
            out += f'\nTIMEOUT after {timeout} s'
        with open(self.log(name), 'w', encoding='utf-8', newline='\n') as f:
            f.write('$ ' + ' '.join(str(c) for c in cmd) + '\n' + out)
        why = last_line(out)
        good = rc == 0
        if good and ok:
            good, why2 = ok(out)
            why = why2 or why
        if not good and rc != 0 and not why: why = f'exit {rc}'
        why = re.sub(r' -> \S.*$', '', why) if re.match(r'\d+ modules built', why) else why
        return self.add(name, 'PASS' if good else 'FAIL', why, time.time() - t, out)

    def add(self, name, status, why, secs=0.0, out=''):
        self.checks.append(dict(name=name, status=status, reason=why[:240], seconds=round(secs), log=os.path.basename(self.log(name)),
                                tail=out.strip().splitlines()[-14:] if status == 'FAIL' else []))
        print(f'{status:4s} {name}: {why[:200]}', flush=True)
        return status == 'PASS'

    def skip(self, name, why):
        self.add(name, 'SKIP', why)
        return False

    def build(self, name, args, env=None, pack=False):
        """build_modules.py into <step dir>/<name>"""
        out = os.path.join(self.dir, name)
        ok = self.run('build ' + name, [PY, '-I', BUILD_MODULES, '--out', out] + (['--pack', '--pack-keep'] if pack else []) + list(args), env=env,
                      ok=lambda o: (' 0 problems' in o, ''))
        return out if ok else None


def last_line(out):
    for ln in reversed(out.strip().splitlines()):
        ln = ln.strip()
        if ln and not ln.startswith('info '): return ln
    return ''


def read_json(p, default=None):
    try: return json.load(open(p, encoding='utf-8'))
    except (OSError, ValueError): return default


def need(s, name, *dirs):
    """True when every build folder exists; else the check is skipped (its build failed)"""
    if all(dirs): return True
    return s.skip(name, 'a build it needs failed')


def py(path, *args): return [PY, '-I', path] + [str(a) for a in args]


# ---------------------------------------------------------------- the steps

def step_fast(s):
    s.run('build_tools_test', py(DEC + 'build_tools_test.py'), ok=lambda o: (last_line(o) == 'ok', ''))
    s.run('builder test_codespace', py(BLD + 'test_codespace.py'), ok=lambda o: ('OK' in o, ''))
    s.run('catalog --check', py(BLD + 'catalog.py', '--check'))
    s.run('wording check', py(BLD + 'wording.py', 'check'))
    s.run('codespace --check', py(DEC + 'codespace.py', '--check'))
    s.run('map_check self-test', py('tools/data/map_check.py', '--self-test'))
    s.run('map_check S3 maps', py('tools/data/map_check.py', '--disc', 'S3', '--skip', 'AS_OKU.MPD'))   # AS_OKU: S1's leftover, scene row 77, unreachable
    s.run('check_templates --structure', py('tools/data/check_templates.py', '--structure'))
    # (2 Dec 2026) the late merges' plan tests, each printing OK (test_layout: ok); no emulator
    for t, word in ((BLD + 'test_upkeep_items.py', 'OK'), (BLD + 'test_framework.py', 'OK'), (BLD + 'test_scene_reread_skip.py', 'OK'),
                    (BLD + 'test_rename_names.py', 'OK'), (BLD + 'test_retail_debug_sync.py', 'OK'), ('tools/disc/test_layout.py', 'ok')):
        s.run(os.path.basename(t)[:-3], py(t), ok=lambda o, word=word: (last_line(o) == word, ''))
    s.run('test_pd_art', py('tools/data/test_pd_art.py', os.path.join(s.tmp, 'pd_art')), timeout=3600)
    s.run('narrow_lint', py(DEC + 'narrow_lint.py'))        # a new narrow-form site of a widened id fails (tools/decomp/narrow_lint_allow.json; docs/WIDE_IDS.md)
    s.run('wide_tools_test', py(DEC + 'wide_tools_test.py'), ok=lambda o: (last_line(o) == 'ok', ''))   # range_readers + narrow_lint


def step_ext(s):
    s.run('ext_specials_probe', py(DEC + 'ext_specials_probe.py'))
    off = s.build('ext_off', 'X002 X003 X013 X031 X033'.split(), pack=True)
    on = s.build('ext_on', ['--opt', 'EXTENDED_SPECIALS'] + 'X002 X003 X013 X017 X031 X033'.split(), pack=True)
    if need(s, 'ext_specials_class_test', on, off):
        s.run('ext_specials_class_test', py(DEC + 'ext_specials_class_test.py', on, off))
    if need(s, 'ext_specials_names_test', on):
        s.run('ext_specials_names_test', py(DEC + 'ext_specials_names_test.py', on))
    if need(s, 'ext_specials_recompute_test', on, off):
        s.run('ext_specials_recompute_test', py(DEC + 'ext_specials_recompute_test.py', on, off))
    if need(s, 'ext_specials_tables_test', on):
        s.run('ext_specials_tables_test', py(DEC + 'ext_specials_tables_test.py', on))
    # the lockstep in real play: the switch-on modules against the originals on the user's battle states 4, 6, 9
    # (--auto --freeze-rng, 4,000 frames): no character has a special past 255, so the logic must be the original's
    if need(s, 'ext_specials_battle_test', on):
        s.run('ext_specials_battle_test', py(DEC + 'ext_specials_battle_test.py', on, *EXT_BATTLE_STATES, '--frames', 4000),
              ok=lambda o: lockstep_ok(o))


def lockstep_ok(o):
    """emu/lockstep.py's last line "N states, K with different logic": PASS when K is 0"""
    m = re.findall(r'(\d+) states?, (\d+) with different logic', o)
    if not m: return False, 'no lockstep verdict line'
    n, k = m[-1]
    return k == '0', f'{n} states, {k} with different logic'


def step_wide(s):
    off = s.build('wide_off', ['X012'])
    w = s.build('wide_w', ['--opt', 'WIDE_MONSTER_IDS', 'X012'])
    full = s.build('wide_on', ['--opt', 'WIDE_MONSTER_IDS,FIX_KRAKEN_SLOW,EXTENDED_SPECIALS', 'X012'])
    only = s.build('wide_only', ['--opt', 'WIDE_MONSTER_IDS,FIX_KRAKEN_SLOW', 'X012'])
    kraken = s.build('wide_kraken', ['--opt', 'FIX_KRAKEN_SLOW', 'X019'])
    look = s.build('wide_look', ['--opt', 'WIDE_MONSTER_IDS'] + 'X005 X007 X008 X013 X014 X017'.split())
    name = s.build('wide_name', ['--opt', 'WIDE_MONSTER_IDS', 'X003'])
    items = None
    lay = os.path.join(WORK, 'banks', 'layer', 'banks_map.h')
    if os.path.isfile(lay):                  # the item marks need a decl-only banks_map.h on the include path: a copy of the
        inc = os.path.join(s.dir, 'inc')     # layer's, in a path without spaces (HYBRID_EXTRA_CFLAGS is split at them)
        os.makedirs(inc, exist_ok=True)
        open(os.path.join(inc, 'banks_map.h'), 'wb').write(open(lay, 'rb').read())
        items = s.build('wide_items', ['--opt', 'SCENARIO_BANKS,WIDE_MONSTER_IDS', 'X003'],
                        env={'HYBRID_EXTRA_CFLAGS': '-I ' + os.path.relpath(inc, ROOT).replace('\\', '/')})
    else:
        s.skip('build wide_items', 'Work/banks/layer/banks_map.h is missing (the scenario layer was never built)')
    if need(s, 'wide_ids_writer_test', off, w):
        s.run('wide_ids_writer_test', py(DEC + 'wide_ids_writer_test.py', off, w))
    if need(s, 'wide_ids_bank_test', off, full, kraken, only):
        s.run('wide_ids_bank_test', py(DEC + 'wide_ids_bank_test.py', off, full, kraken, '--wide-only', only))
    if need(s, 'wide_ids_look_test', look):
        s.run('wide_ids_look_test', py(DEC + 'wide_ids_look_test.py', look))
    if need(s, 'wide_ids_name_test', name, items):
        s.run('wide_ids_name_test', py(DEC + 'wide_ids_name_test.py', name, items))
    # the battle tests (docs/WIDE_MONSTER_IDS.md section 5): S3 battle 301 from its load, the bank on a test disc of the
    # step's own (the original S3 disc with VOICEEG.DAT, file 448, unused there, holding the bank file: as
    # Work/tmp/widemon5/bankdisc.cue was made), the seven look modules built with MON_BANK_FILE 448 for it
    cue = bank_disc(s)
    bank = s.build('wide_bank', ['--opt', 'WIDE_MONSTER_IDS'] + WIDE_BANK_MODULES,
                   env={'HYBRID_EXTRA_CFLAGS': f'-DMON_BANK_FILE={WIDE_BANK_FILE}'})
    def marked(o):
        m = re.search(r'table 060312A0: units with \+0x72 set, run 1 max (\d+), run 2 max (\d+)', o)
        good, why = lockstep_ok(o)
        if not m: return False, why + '; no +0x72 count'
        return good and int(m.group(2)) > 0, why + f'; monsters with +0x72 set: off {m.group(1)}, on {m.group(2)}'
    for test, args in (('wide_ids_battle_test', [os.path.join(WORK, 'S3', 'X012.BIN'), os.path.join(bank or '', 'X012.BIN')]),
                       ('wide_ids_look_battle_test', [bank])):
        if not cue: s.skip(test, 'the bank test disc was not made'); continue
        if need(s, test, bank):
            s.run(test, py(DEC + test + '.py', *args, WIDE_STATE, '--frames', 600), env={'SF3_CUE': cue}, ok=marked)


def bank_disc(s):
    """the step's test disc: a copy of the original S3 disc (paths.DISC, one .bin with both tracks) with the monster bank
    of battle 81 (tools/data/monsters.py bank) in VOICEEG.DAT's sectors (tools/disc/quick_patch.py); its .cue or None"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    from paths import DISC
    from quick_patch import quick_patch
    d = os.path.join(s.dir, 'bankdisc'); os.makedirs(d, exist_ok=True)
    bank = os.path.join(d, 'bank.bin')
    if not s.run('monster bank', py('tools/data/monsters.py', 'bank', bank, WIDE_BATTLE)): return None
    data = open(bank, 'rb').read()
    try:
        src_cue = os.path.splitext(DISC)[0] + '.cue'
        text = open(src_cue, encoding='utf-8', errors='replace').read()
        if text.count('FILE "') != 1:
            s.add('bank test disc', 'FAIL', f'{src_cue}: not one .bin'); return None
        import shutil
        shutil.copyfile(DISC, os.path.join(d, 'bankdisc.bin'))
        cue = os.path.join(d, 'bankdisc.cue')
        open(cue, 'w', encoding='utf-8', newline='\n').write(re.sub(r'FILE "[^"]+"', 'FILE "bankdisc.bin"', text))
        room = 870400 // 0x2000 * 0x2000                   # VOICEEG.DAT's 425 sectors: whole slots only (106, battle 81's in)
        lines = []
        ok = quick_patch(cue, {'VOICEEG.DAT': data[:room]}, log=lines.append)
    except Exception as ex:
        s.add('bank test disc', 'FAIL', f'{type(ex).__name__}: {ex}'); return None
    s.add('bank test disc', 'PASS' if ok else 'FAIL', f'{len(data[:room])} bytes of the bank in VOICEEG.DAT (file {WIDE_BANK_FILE}): '
          + ('; '.join(lines)[:120] or 'written'))
    return cue if ok else None


def step_mods(s):
    """(2 Dec 2026) the tests the 1-2 Dec branches wrote, on this checkout's C: the three fixbatch_test cases of the core-fixes that need only
    module builds (garosh, difficulty_always, friendship) and the reserves scene, NEW_ATTACK_TARGETING's and RESTORED_FRIENDSHIPS' own
    tests, and compile-only builds of the other switches (COMBAT_FADE_PCT, ENEMY_STATUS, COMBAT_FAST_LOAD; SCENE_REREAD_SKIP only in images: see below)"""
    # fixbatch_test's core-fixes cases read $TMP/b/off, b/on, b/fr_on, scn_off, scn_on (their folders are fixed in the cases)
    # (3 Dec) the generated header (game data, git-ignored) goes again after the builds when this step made it: left in the checkout,
    # codespace's inputs of X013 include it and `codespace --check` reports X013 out of date (upk_fast2)
    gen = os.path.join(ROOT, 'decomp', 'include', 'friendship_gen.h')
    had = os.path.exists(gen)
    s.run('friend_rates (friendship_gen.h)', py(BLD + 'friend_rates.py'))
    try:
        off = s.build('b/off', 'X013 X018 X031 X033'.split())
        on = s.build('b/on', ['--opt', 'DIFFICULTY_ALWAYS,FIX_GAROSH_GROWTH', 'X018', 'X031', 'X033'])
        fr = s.build('b/fr_on', ['--opt', 'PD_FRIENDSHIP_RATES', 'X013'])
    finally:
        if not had:
            try: os.remove(gen)
            except OSError: pass
    scn = {}
    for tag, flags in (('off', ''), ('on', '-DOPT_RESERVES_IN_SHOPS=1')):
        d = os.path.join(s.dir, 'scn_' + tag)
        ok = s.run('build scn_' + tag, py(DEC + 'scenes.py', '--disc', 'S1', 'build', 'X1RINOIN.BIN'),
                   env={'SCENES_OUT': d, 'SCENES_PACK': '1', 'HYBRID_EXTRA_CFLAGS': flags}, ok=lambda o: (True, ''))
        scn[tag] = ok and os.path.isfile(os.path.join(d, 'X1RINOIN.BIN'))
    fb = dict(TMP=s.dir, TEMP=s.dir, TMPDIR=s.dir)
    for case, have in (('difficulty_always', off and on), ('garosh', off and on), ('friendship', off and fr), ('reserves', scn['off'] and scn['on'])):
        if not have: s.skip('fixbatch_test ' + case, 'a build it needs failed'); continue
        s.run('fixbatch_test ' + case, py('emu/fixbatch_test.py', case), env=fb,
              ok=lambda o, case=case: (not re.search(r'Traceback', o)) and golden(s, 'fixbatch_' + case, o) or (False, 'a traceback'))
    # NEW_ATTACK_TARGETING: X012 packed off and on, every range byte's marked cells against the plan's diamonds
    noff = s.build('nat_off', ['X012'], pack=True)
    non = s.build('nat_on', ['--opt', 'NEW_ATTACK_TARGETING', 'X012'], pack=True)
    if need(s, 'new_attack_targeting_test', noff, non):
        s.run('new_attack_targeting_test', py('emu/new_attack_targeting_test.py'),
              env=dict(fb, FIX_OFF='nat_off', FIX_ON='nat_on'), ok=lambda o: ('RESULT PASS' in o, ''))
    # RESTORED_FRIENDSHIPS: its own builds (test characters' types, SYNTHETIC) and the five cases on the real Battle 2 state
    rfo = os.path.join(s.dir, 'rfr')
    if s.run('restored_friends_test build', py('emu/restored_friends_test.py', 'build'), env=dict(RFR_OUT=rfo), ok=lambda o: ('RESULT PASS' in o, '')):
        s.run('restored_friends_test', py('emu/restored_friends_test.py'), env=dict(RFR_OUT=rfo), ok=lambda o: ('RESULT PASS' in o, ''))
    else:
        s.skip('restored_friends_test', 'its builds failed')
    # compile-only: the switches whose behaviour the images' own runs play (the Definitive's) or a person plays (COMBAT_FADE_PCT)
    s.build('fade_on', ['--opt', 'COMBAT_FADE_PCT=50', 'X007', 'X014'])
    s.build('estat_on', ['--opt', 'ENEMY_STATUS', 'X017'])
    s.build('cfl_on', ['--opt', 'COMBAT_FAST_LOAD', 'X002', 'X007', 'X013', 'X014'])
    # (3 Dec) no rrs_on: 1ST with SCENE_REREAD_SKIP links only in the relinked 1ST of an image build (build_modules unpacked: the
    # .orig 0x06004440 slot holds no jump; --pack --pack-keep: 0x06011CA0 keeps the original and loses the option). The Definitive
    # turns it on, so its image builds, fitcheck and the images' own runs are its checks


def step_fit_opt(s):
    """(2 Dec 2026) fitcheck with the switches no template turns on, in the three forms the pre-merge rule asks for"""
    more = 'COMBAT_FADE_PCT=50,NEW_ATTACK_TARGETING,RESTORED_FRIENDSHIPS'
    ok = lambda o: ('fitcheck passed' in o, '')
    out = lambda n: os.path.join(s.dir, n)
    s.run('fitcheck S1 S2 ALL --off --ident', py(DEC + 'fitcheck.py', 'S1', 'S2', 'ALL', '--off', '--ident', '--with', more, '--out', out('a')), ok=ok)
    s.run('fitcheck ALL retail-debug-mode', py(DEC + 'fitcheck.py', 'ALL', '--enable', 'retail-debug-mode', '--with', more, '--out', out('b')), ok=ok)
    s.run('fitcheck ALL --sync', py(DEC + 'fitcheck.py', 'ALL', '--sync', '--with', more, '--out', out('c')), ok=ok)


def step_prison(s):
    s.run('prison_stash_test (the original)', py(DEC + 'prison_stash_test.py'))
    outs = {}
    for tag, flags in (('off', ''), ('on', '-DOPT_FIX_PRISON_GLITCH=1')):
        d = os.path.join(s.dir, 'scene_' + tag)
        ok = s.run('build scene ' + tag, py(DEC + 'scenes.py', '--disc', 'S2', 'build', 'X1BTL221.BIN'),
                   env={'SCENES_OUT': d, 'HYBRID_EXTRA_CFLAGS': flags}, ok=lambda o: (True, ''))
        f = os.path.join(d, 'X1BTL221.BIN')
        outs[tag] = f if ok and os.path.isfile(f) else None
    if outs['off'] and outs['on']:
        s.run('prison_stash_test --fix', py(DEC + 'prison_stash_test.py', '--fix', outs['off'], outs['on']),
              ok=lambda o: ('FAIL ' not in o, ''))
    else:
        s.skip('prison_stash_test --fix', 'a scene build it needs failed')


def step_fixbatch(s):
    off = s.build('fixoff', FIX_MODULES)
    on = s.build('fixon', ['--preset', 'decomp/presets/definitive.txt', '--opt', B_EXTRA] + FIX_MODULES)
    if not need(s, 'fixbatch_test', off, on): return
    # emu/fixbatch_test.py reads $TMP/fixoff and $TMP/fixon: the step's folder is its TMP for the cases
    for case in FIX_CASES:
        s.run('fixbatch_test ' + case, py('emu/fixbatch_test.py', case), env={'TMP': s.dir, 'TEMP': s.dir, 'TMPDIR': s.dir},
              ok=lambda o, case=case: (not re.search(r'Traceback', o)) and golden(s, 'fixbatch_' + case, o) or (False, 'a traceback'))


def golden(s, key, out):
    """a test that prints what differs between off and on without a verdict of its own: this run's output against the
    baseline of the last accepted run (Work/nightly/baseline/<key>.txt; the first run writes it; `nightly.py accept`)"""
    text = '\n'.join(l.rstrip() for l in out.strip().splitlines()) + '\n'
    open(os.path.join(s.dir, f'golden_{key}.txt'), 'w', encoding='utf-8', newline='\n').write(text)
    bp = os.path.join(NIGHTLY, 'baseline', key + '.txt')
    if not os.path.isfile(bp):
        os.makedirs(os.path.dirname(bp), exist_ok=True)
        open(bp, 'w', encoding='utf-8', newline='\n').write(text)
        return True, f'baseline written, nothing compared: {last_line(out)[:120]}'
    old = open(bp, encoding='utf-8').read()
    if old == text: return True, f'same as the baseline: {last_line(out)[:110]}'
    a, b = old.splitlines(), text.splitlines()
    i = next((k for k in range(min(len(a), len(b))) if a[k] != b[k]), min(len(a), len(b)))
    return False, f'differs from the baseline at line {i + 1}: now "{(b[i] if i < len(b) else "-")[:110]}" (was "{(a[i] if i < len(a) else "-")[:60]}")'


def hashes(d):
    return {f: hashlib.sha1(open(os.path.join(d, f), 'rb').read()).hexdigest() for f in sorted(os.listdir(d)) if f.endswith(('.BIN', '.ovl'))}


def step_branches(s):
    """every unmerged branch with a worktree under Work/tmp/*/wt (25 Nov 2026, O73): would it still rebase onto main, and does
    the engine still fit then? Read-only: `git merge-tree --write-tree` (no file, ref or worktree is touched) and, for a
    branch that changes engine code and merges cleanly, a temporary detached worktree of the merge result (a commit object
    made with commit-tree, no ref) that tools/decomp/fitcheck.py runs in (S2 and the all-in-one) and that is removed after.
    One check a branch: commits behind main, conflicts y/n (the files), fit y/n (X003's spare bytes or the overflow)"""
    wl = git('worktree', 'list', '--porcelain')
    branches, cur = [], {}
    for ln in wl.splitlines() + ['']:
        if not ln.strip():
            if cur.get('branch'): branches.append(cur)
            cur = {}
        elif ln.startswith('worktree '): cur['path'] = ln[9:]
        elif ln.startswith('branch refs/heads/'): cur['branch'] = ln[18:]
    tmp_root = os.path.normcase(os.path.join(WORK, 'tmp'))
    only = [x for x in os.environ.get('NIGHTLY_BRANCHES', '').split(',') if x]      # (a test: just these branches)
    n = 0
    for b in branches:
        name, path = b['branch'], os.path.normcase(os.path.normpath(b['path']))
        if name == 'main' or not (path.startswith(tmp_root) and path.endswith('wt')): continue
        if only and name not in only: continue
        ahead = int(git('rev-list', '--count', 'main..' + name) or 0)
        if not ahead: continue                                    # merged (or empty)
        n += 1
        behind = int(git('rev-list', '--count', name + '..main') or 0)
        r = subprocess.run(['git', 'merge-tree', '--write-tree', '--name-only', 'main', name], cwd=ROOT, capture_output=True, text=True)
        out = r.stdout.split('\n\n')[0].strip().splitlines()          # (the tree, then the conflicted files: --name-only)
        if r.returncode not in (0, 1) or not out:
            s.add('branch ' + name, 'FAIL', f'{ahead} ahead, {behind} behind; merge-tree failed: {(r.stderr or "").strip()[:120]}')
            continue
        tree, conflicts = out[0], out[1:]
        head = f'{ahead} ahead, {behind} behind main; conflicts '
        if r.returncode == 1:
            s.add('branch ' + name, 'FAIL', head + f'YES ({len(conflicts)} files: {", ".join(conflicts[:4])}); fit not checked')
            continue
        head += 'no; fit '
        changed = git('diff', '--name-only', 'main...' + name).splitlines()
        if os.environ.get('NIGHTLY_BRANCHES_FIT') == '0':
            s.add('branch ' + name, 'PASS', head + 'not run (NIGHTLY_BRANCHES_FIT=0)'); continue
        if not any(re.match(r'(decomp/|tools/decomp/|tools/builder/(data/|recipes)|tools/data/)', f) for f in changed):
            s.add('branch ' + name, 'PASS', head + 'unchanged (no engine, tool or data change)')
            continue
        commit = git('commit-tree', tree, '-p', 'main', '-p', name, '-m', 'nightly branches check')
        wt = os.path.join(WORK, 'tmp', 'nightly_branches', re.sub(r'[^A-Za-z0-9_-]+', '_', name))
        if os.path.isdir(wt): subprocess.run(['git', 'worktree', 'remove', '--force', wt], cwd=ROOT, capture_output=True)
        os.makedirs(os.path.dirname(wt), exist_ok=True)
        if subprocess.run(['git', 'worktree', 'add', '--detach', wt, commit], cwd=ROOT, capture_output=True).returncode:
            s.add('branch ' + name, 'FAIL', head + 'n/a: no temporary worktree'); continue
        try:
            fc = os.path.join(wt, 'tools', 'decomp', 'fitcheck.py')
            if not os.path.isfile(fc): s.add('branch ' + name, 'SKIP', head + 'n/a: main has no fitcheck.py yet'); continue
            e = dict(s.env, SF3_WORK=WORK)
            res = subprocess.run([PY, '-I', fc, 'S2', 'ALL', '--out', os.path.join(s.tmp, 'fit_' + name)], cwd=wt, env=e,
                                 capture_output=True, text=True, errors='replace')
            txt = res.stdout + res.stderr
            open(s.log('fit ' + name), 'w', encoding='utf-8', newline='\n').write(txt)
            bad = re.findall(r'^\s+((?:X\w+|1ST): (?:OVER|NOT LAID OUT)[^\n]*)', txt, re.M)
            spare = re.findall(r'^\s+X003: (\d+) bytes spare', txt, re.M)
            fit = ('YES' + (f', X003 {min(map(int, spare))} bytes spare' if spare else '')) if res.returncode == 0 else 'NO: ' + '; '.join(bad[:2])
            fit = (head + fit)[:230]
            s.add('branch ' + name, 'PASS' if res.returncode == 0 else 'FAIL', fit, 0, txt)
        finally:
            subprocess.run(['git', 'worktree', 'remove', '--force', wt], cwd=ROOT, capture_output=True)
    if not n: s.add('unmerged branches', 'PASS', 'none with a worktree under Work/tmp/*/wt')


def step_ident(s):
    out = s.build('modules', [], pack=True)
    if not out: return
    h = hashes(out)
    # (24 Nov 2026) the switch-off engine as the images now carry it: 1ST and the 34 modules laid out from scratch over
    # that packed build (relink_modules.py, relaxed: the builder's relink_engine), hashed as engine/<file>; the lockstep
    # step plays these
    eng = os.path.join(s.dir, 'engine')
    if s.run('relink engine', py('tools/decomp/relink_modules.py', 'build', '--relax', '--packed', out, '--out', eng),
             ok=lambda o: (os.path.isfile(os.path.join(eng, 'manifest.json')) and ' 0 not' in o, last_line(o)[:160])):
        h.update({'engine/' + f: v for f, v in hashes(eng).items()})
    json.dump(h, open(os.path.join(s.dir, 'hashes.json'), 'w'), indent=1)
    base_p = os.path.join(NIGHTLY, 'baseline', 'ident.json')
    base = read_json(base_p)
    if base is None:
        os.makedirs(os.path.dirname(base_p), exist_ok=True)
        json.dump(h, open(base_p, 'w'), indent=1)
        s.add('switch-off identity', 'PASS', f'no baseline yet: this run\'s {len(h)} files written as the baseline (nothing compared)')
        return
    diff = sorted(f for f in set(h) | set(base) if h.get(f) != base.get(f))
    if diff:
        s.add('switch-off identity', 'FAIL', f'{len(diff)} of {len(h)} files differ from the baseline: ' + ', '.join(diff[:12])
              + ' (if intended: python -I tools/nightly.py accept)')
    else:
        s.add('switch-off identity', 'PASS', f'{len(h)} packed switch-off files equal the baseline')


def step_orig_check(s):
    """(8 Dec 2026, dcp9) the "all from C" check (tools/decomp/orig_check.py) on the night's Standalone images (their build records name
    every built file; the S3 image of the night is made without per-file records): the original code the shipped files still
    carry, all of it in the allow list tools/decomp/orig_check_allow.json. The summary line goes into the run summary"""
    ran = 0
    for step in ('img_s1', 'img_s2'):
        cue = image_of(s.date, step)
        if not cue:
            s.skip('orig_check ' + step, 'no image from that step'); continue
        ran += 1
        s.run('orig_check ' + step, py('tools/decomp/orig_check.py', cue, '--tmp', os.path.join(s.tmp, step), '--csv', os.path.join(s.dir, step + '.csv')),
              ok=lambda o: (' NOT allowed' not in o.strip().splitlines()[-1] and 'all allowed' in o.strip().splitlines()[-1], last_line(o)))
    if not ran: s.add('orig_check', 'FAIL', 'no image to check')


def find_cue(d):
    for r, _, fs in os.walk(d):
        if 'build_work' in r: continue
        for f in fs:
            if f.endswith('.cue'): return os.path.join(r, f)


def step_image(s, template, extra=()):
    out = s.dir
    if template == 'definitive-s3':
        ok = s.run('build ' + template, py('emu/alltest_build.py', 'definitive', out))
        cue = os.path.join(out, 'alltest_definitive.cue')
    else:
        ok = s.run(' '.join(['build', template, *extra]), py(BLD + 'build.py', template, *extra, '--out', out, '--replace', '--force'),
                   ok=lambda o: (find_cue(out) is not None and 'done after' in o, ''))
        cue = find_cue(out)
    if not ok or not cue or not os.path.isfile(cue):
        if ok: s.add('boot_check', 'FAIL', 'no image was written')
        else: s.skip('boot_check', 'the build failed')
        return
    json.dump({'cue': cue}, open(os.path.join(s.dir, 'image.json'), 'w'))
    cart, label = [], 'boot_check'
    if template != 'definitive-s3':       # no cartridge, unless the build record says the image needs it (GFS's table on it)
        rec = read_json(os.path.splitext(cue)[0] + '.sf3sync.json', {})
        if rec.get('needs_cart') is False: cart = ['--cart', 'none']; label = 'boot_check --cart none'
        else: cart = ['--cart', '4mb']; label = 'boot_check --cart 4mb (the image needs the cartridge)'
    if template == 'definitive-pd': cart += ['--scene', 27]; label += ' --scene 27'     # the PD boots by itself to its Mode Select
    if template in ('definitive-s1', 'definitive-s2') and os.environ.get('BANKS_OWN_TITLE', '1') != '0':
        cart += ['--scene', 2]; label += ' --scene 2'    # the own title (2.1), the default since 22 Nov 2026; BANKS_OWN_TITLE=0: S3's title, scene 0
    s.run(label, py(BLD + 'boot_check.py', cue, *cart), ok=lambda o: ('PASS' in o.splitlines()[-1] if o.strip() else False, ''))


def image_of(date, step):
    j = read_json(os.path.join(NIGHTLY, date, step, 'image.json'))
    return j['cue'] if j and os.path.isfile(j['cue']) else None


def image_switches(date, step):
    """the switches a night's Standalone image was built with (its build log's 'N switches: A,B=1,...' line)"""
    import glob
    for f in glob.glob(os.path.join(NIGHTLY, date, step, 'build_*.log')):
        for ln in open(f, encoding='utf-8', errors='replace'):
            m = re.search(r'\d+ switches: (\S+)', ln)
            if m: return m.group(1).split(',')
    return []


def step_play(s, scen, img):
    cue = image_of(s.date, img)
    if not cue: return s.skip('standalone_battle', f'no image from {img}')
    s.run('standalone_battle ' + scen, py('emu/standalone_battle.py', cue, scen, os.path.join(s.dir, 'run')),
          ok=lambda o: (last_line(o).startswith('PASS'), ''))


def step_story(s, scen, img=None):
    """emu/story_run.py on the scenario's image: S3 the Definitive S3 image's (--vanilla: no scenario question), S1 / S2
    the Definitive Standalones (--standalone: the new game straight into the scenario's first scene; the cartridge as
    the build record says). IMG (26 Nov 2026, img_aio / img_aio_nosync): the all-in-one, whose Campaign select in Gabriel's
    room takes the scenario (story_run --campsel auto, from its build record; S3 then as --vanilla, S1 / S2 as
    --standalone), the cartridge as its record says. PASS when no step faulted; stalls (a battle that didn't end, no exit
    moving the game on: a forced move followed) are counted, not failed"""
    img = img or 'img_' + scen
    cue = aio_cue(s) if img == 'img_aio' else image_of(s.date, img)    # (1 Dec 2026) the plan's aio_image, as load_aio / room_aio
    if not cue: return s.skip('story_run ' + scen, 'no image from ' + img)
    out = os.path.join(s.dir, 'run')
    frames = STORY_FRAMES if scen == 's3' else STANDALONE_STORY_FRAMES
    rec = read_json(os.path.splitext(cue)[0] + '.sf3sync.json', {})
    cart = ['--cart', 'none' if rec.get('needs_cart') is False else '4mb']
    if img in AIO:
        if not (rec.get('image_has') or {}).get('campaign_select'): return s.skip('story_run ' + scen, 'the image\'s record lists no Campaign select')
        extra = ['--campsel', 'on'] + cart
    elif scen == 's3': extra = ['--vanilla']
    else: extra = ['--standalone'] + cart

    def verdict(o):
        md = os.path.join(out, f'story_{scen}.md')
        if not os.path.isfile(md): return False, f'no story_{scen}.md written: ' + last_line(o)[:160]
        t = open(md, encoding='utf-8').read()
        faults = len(re.findall(r'\|[^|\n]*fault[^|\n]*\|\s*$', t, re.I | re.M))
        stalls = len(re.findall(r'\| (?:battle did not end|stuck, no exit moved the game on)[^|\n]*\|\s*$', t, re.M))
        m = re.search(r'Story battles reached: (\d+) of (\d+)', t)
        steps = len(re.findall(r'^\| \d+ \|', t, re.M))
        return faults == 0, (f'{frames} frames, {steps} scenes, story battles reached {m.group(1) + " of " + m.group(2) if m else "?"}, '
                             f'{faults} faults, {stalls} stalls')
    s.run('story_run ' + scen, py('emu/story_run.py', os.path.splitext(cue)[0], scen, out, '--frames', frames, '--work', WORK, *extra),
          ok=verdict)


def step_sync(s):
    """(26 Nov 2026) emu/sync_run.py on img_aio (the Synchronology on, the builder's default): power-on, the Campaign
    select's Synchronology, its scripted run (SYNC_FRAMES); PASS when no check failed and no fault, a run that stops
    waiting for a switch (--give-up) or at the frame budget included: the switches done and why it stopped are the reason"""
    import glob
    cue = image_of(s.date, 'img_aio')
    if not cue: return s.skip('sync_run', 'no image from img_aio')
    rec = read_json(os.path.splitext(cue)[0] + '.sf3sync.json', {})
    if not (rec.get('image_has') or {}).get('synchronology'): return s.skip('sync_run', 'the image\'s record says it has no Synchronology')
    lm = glob.glob(os.path.join(os.path.dirname(cue), 'build_work', '*', 'banks', 'layer', 'ALL', 'banks_map.h'))
    if not lm: return s.skip('sync_run', 'no layer map (build_work/*/banks/layer/ALL/banks_map.h) beside the image')
    out = os.path.join(s.dir, 'run')

    bp = os.path.join(NIGHTLY, 'baseline', 'sync_switches.json')
    best = (read_json(bp) or {}).get('done')

    def verdict(o):
        md = os.path.join(out, 'sync_run.md')
        if not os.path.isfile(md): return False, 'no sync_run.md written: ' + last_line(o)[:160]
        head = next((l for l in open(md, encoding='utf-8').read().splitlines() if ' switches in ' in l), '')
        # a stop for want of a switch (--give-up) is the guide's stall, counted as story_run counts its stalls; a fault, a
        # failed check, a bank change without a switch, a done bit past the table or a switch due in another bank fail
        good = 'first failure: none' in head and ('the frame budget ran out' in head or 'stopped: no switch for' in head)
        # (2 Dec 2026) the frame budget alone passed a run that hung on a black screen at its first switch (0 of 55, the
        # bank-dir-in-bank hang): no switch at all, or SYNC_SHORT fewer than the baseline's count, fails
        m = re.match(r'\s*(\d+) of (\d+) switches', head)
        done = int(m.group(1)) if m else 0
        if m: json.dump({'done': done, 'of': int(m.group(2))}, open(os.path.join(s.dir, 'sync_switches.json'), 'w'), indent=0)
        if good and done == 0: return False, 'no switch made: ' + head.strip()[:200]
        if good and best is not None and done < best - SYNC_SHORT:
            return False, f'{done} switches against the baseline\'s {best} (accept if intended): ' + head.strip()[:160]
        return good, head.strip()[:230]
    s.run('sync_run', py('emu/sync_run.py', os.path.splitext(cue)[0], out, '--layer-map', lm[0], '--frames', SYNC_FRAMES,
                         '--cart', 'none' if rec.get('needs_cart') is False else '4mb',
                         *[x for e in SYNC_EVENTS for x in ('--event', e)],
                         *[x for k in SYNC_KILL_FIRST for x in ('--kill-first', k)],
                         *[x for k in SYNC_BATTLE_EXIT for x in ('--battle-exit', k)], *SYNC_SPLIT_AIDS,
                         *[x for k in SYNC_QUICK_WIN for x in ('--quick-win', k)]), ok=verdict)
    v = verdict(open(s.log('sync_run'), encoding='utf-8', errors='replace').read())   # (its exit status is 1 for any stop: the md decides)
    s.checks[-1]['status'], s.checks[-1]['reason'] = ('PASS' if v[0] else 'FAIL'), v[1]
    got = read_json(os.path.join(s.dir, 'sync_switches.json'))
    if v[0] and got and (best is None or got['done'] > best):       # the first count, or a better one, is the new baseline
        os.makedirs(os.path.dirname(bp), exist_ok=True); json.dump(got, open(bp, 'w'), indent=0)


def aio_cue(s):
    """the all-in-one image of load_aio / room_aio: the plan's (`queue --image CUE`), else the night's img_aio"""
    plan = read_json(os.path.join(NIGHTLY, s.date, 'plan.json'), {})
    if plan.get('aio_image'): return plan['aio_image'] if os.path.isfile(plan['aio_image']) else None
    return image_of(s.date, 'img_aio')


def step_load(s):
    """(30 Nov 2026) the load-time check: story_run S1 and sync_run recorded with emu/cdlog_wrap.py (the CD-log core), the
    transitions of each (emu/load_check.py) against Work/nightly/baseline/load_<run>.json; the first run writes the baseline"""
    import glob
    sys.path.insert(0, os.path.join(ROOT, 'emu'))
    import cdlog_wrap, load_check
    cue = aio_cue(s)
    if not cue: return s.skip('load times', 'no all-in-one image (img_aio, or queue --image)')
    if not cdlog_wrap.core_path(): return s.skip('load times', 'the CD-log core is missing (SF3_CDLOG_CORE, P:/sf3-toolchain/beetle-saturn-cdlog)')
    rec = read_json(os.path.splitext(cue)[0] + '.sf3sync.json', {})
    cart = ['--cart', 'none' if rec.get('needs_cart') is False else '4mb']
    pre = os.path.splitext(cue)[0]
    runs = [('s1', py('emu/cdlog_wrap.py', os.path.join(s.dir, 'rec_s1.jsonl'), 'emu/story_run.py', pre, 's1', os.path.join(s.dir, 'run_s1'),
                      '--frames', LOAD_S1_FRAMES, '--work', WORK, '--campsel', 'on', *cart))]
    lm = glob.glob(os.path.join(os.path.dirname(cue), 'build_work', '*', 'banks', 'layer', 'ALL', 'banks_map.h'))
    if (rec.get('image_has') or {}).get('synchronology') and lm:
        runs.append(('sync', py('emu/cdlog_wrap.py', os.path.join(s.dir, 'rec_sync.jsonl'), 'emu/sync_run.py', pre, os.path.join(s.dir, 'run_sync'),
                                '--layer-map', lm[0], '--frames', LOAD_SYNC_FRAMES, *cart,
                                *[x for e in SYNC_EVENTS for x in ('--event', e)], *[x for k in SYNC_KILL_FIRST for x in ('--kill-first', k)])))
    else: s.skip('load times sync', 'the image has no Synchronology, or no layer map (build_work/*/banks/layer/ALL/banks_map.h) beside it')
    for name, cmd in runs:
        recf = os.path.join(s.dir, f'rec_{name}.jsonl')
        # story_run and sync_run end with exit 1 at a stop they report themselves: the record decides
        # (1 Dec 2026) the image in memory (SF3_CDCACHE: no CD read thread in the core, whose freezes stopped long runs during
        # CD loading; the drive's seek timing is the CD block's, unchanged), and one more go after a freeze (exit 75)
        for _ in range(2):
            s.run('record ' + name, cmd, env={'SF3_CDCACHE': '1'}, timeout=3 * 3600, ok=lambda o: (True, ''))
            if 'STALL inside retro_run' not in open(s.log('record ' + name), encoding='utf-8', errors='replace').read(): break
        try: rows = [json.loads(l) for l in open(recf, encoding='utf-8')]
        except OSError: rows = []
        if len(rows) < 5000:
            s.add('load times ' + name, 'FAIL', f'no record of the run ({len(rows)} frames): ' + last_line(open(s.log('record ' + name), encoding='utf-8').read())[:160]); continue
        tail = open(s.log('record ' + name), encoding='utf-8', errors='replace').read()
        if 'not reached' in tail or 'no new game' in tail.lower():       # the harness stopped before the story's places: nothing to compare
            s.add('load times ' + name, 'FAIL', 'the run stopped early: ' + last_line(tail)[:160], 0, tail[-1500:]); continue
        # (2 Dec 2026) a sync record with no switch compared "0 slower" while the game hung black at its first switch
        if name == 'sync' and re.search(r'\b0 of \d+ switches', tail):
            s.add('load times sync', 'FAIL', 'the run made no switch (a hang at the first switch?): ' + last_line(tail)[:150], 0, tail[-1500:]); continue
        w = load_check.windows(rows)
        json.dump(w, open(os.path.join(s.dir, f'load_{name}.json'), 'w'), indent=0)
        bp = os.path.join(NIGHTLY, 'baseline', f'load_{name}.json'); base = read_json(bp)
        if base is None and len(w) < 8:
            s.add('load times ' + name, 'FAIL', f'only {len(w)} transitions in {len(rows)} frames: too few for a baseline'); continue
        if base is None:
            os.makedirs(os.path.dirname(bp), exist_ok=True); json.dump(w, open(bp, 'w'), indent=0)
            s.add('load times ' + name, 'PASS', f'no baseline yet: this run\'s {len(w)} transitions ({len(rows)} frames) written as the baseline')
            continue
        fail, head, table = load_check.report(w, base)
        open(os.path.join(s.dir, f'load_{name}.md'), 'w', encoding='utf-8', newline='\n').write(f'# {name}: {head}\n\n' + '\n'.join(table) + '\n')
        s.add('load times ' + name, 'FAIL' if fail else 'PASS', head + (' (if intended: python -I tools/nightly.py accept)' if fail else ''), 0,
              '\n'.join(table))
    for f in os.listdir(s.dir):
        if f.startswith('rec_') and f.endswith('.jsonl'): os.remove(os.path.join(s.dir, f))      # tens of MB each; the windows are kept


def step_room(s):
    """(30 Nov 2026) emu/one_room_play.py's cases on the all-in-one, one check each"""
    cue = aio_cue(s)
    if not cue: return s.skip('one_room_play', 'no all-in-one image (img_aio, or queue --image)')
    for case in ROOM_CASES:
        s.run('one_room_play ' + case, py('emu/one_room_play.py', cue, os.path.join(s.dir, case), '--case', case),
              ok=lambda o: ('PASS' in o.strip().splitlines()[-1] if o.strip() else False, ''), timeout=2 * 3600)


def step_lockstep(s):
    """emu/base_lockstep.py: the Base build (ident's switch-off packed modules) against the original disc on the user's
    real-play states, the logic compared frame by frame (timing may differ)"""
    mods = os.path.join(NIGHTLY, s.date, 'ident', 'engine')           # (24 Nov 2026: the relinked engine the images carry;
    if not os.path.isfile(os.path.join(mods, 'manifest.json')):       # the packed build when ident made none)
        mods = os.path.join(NIGHTLY, s.date, 'ident', 'modules')
    if not os.path.isfile(os.path.join(mods, 'manifest.json')): return s.skip('base lockstep', 'no switch-off modules from ident')
    def verdict(o):
        n = re.findall(r'^(state\d+) \((\w+)\): \S+: logic (.*?) \(\d+/\d+ states', o, re.M)
        bad = [x for x in n if x[2].startswith('DIFFERS')]
        failed = re.findall(r'^(state\d+) FAILED', o, re.M)
        spread = [x for x in n if x[2].startswith('within the original')]
        timing = sum(1 for x in n if x not in spread and x not in bad and ('timing' in x[2] or 'speed' in x[2]))
        return not bad and not failed and len(n) == len(LOCKSTEP_STATES.split(',')), (
            f'{len(n)} states, {len(bad)} with different logic' + (f' ({", ".join(x[0] for x in bad)})' if bad else '')
            + (f', {len(failed)} failed ({", ".join(failed)})' if failed else '')
            + f'; {len(n) - len(bad) - timing - len(spread)} identical, {timing} the same apart from timing or speed'
            + (f', {len(spread)} within the original\'s timing spread ({", ".join(x[0] for x in spread)})' if spread else '')
            + f' ({LOCKSTEP_FRAMES} frames each)')
    s.run('base lockstep', py('emu/base_lockstep.py', mods, os.path.join(s.dir, 'logs'), '--states', LOCKSTEP_STATES,
                              '--frames', LOCKSTEP_FRAMES, '--jobs', 3, '--spread', LOCKSTEP_SPREAD), ok=verdict)


def step_pd(s):
    """the Definitive Standalone: Premium Disc through the builder's recipe (27 Nov 2026, definitive-pd: banks_build.py's
    steps with the template's switches; docs/PD_STANDALONE.md 9.4), then boot_check --scene 27 --cart none (the PD boots by
    itself to its Mode Select)"""
    step_image(s, 'definitive-pd')


def battle_rows():
    """the S3 scene rows that are battles (alldrive's own rule)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5ranges
    return sorted(k for k, loc, x1, x5 in x5ranges.scene_table('S3') if x1.upper().startswith('X1BTL'))


def step_all_build(s, mode):
    """the image, then its own start state for the sweep (alltest_build --own-start: emu/own_start.py, a field of the
    image's new game after battle 301 taking a scene request), so the battles run on the image's resident code (1ST,
    X001-X006); when it can't be made the sweep starts from the original disc's debug-menu state (START_STATE) as before"""
    out = s.dir
    if mode == 'aio':                 # (26 Nov 2026) no build: img_aio's all-in-one, its own start made here (own_start.py
        cue = image_of(s.date, 'img_aio')     # chooses Scenario 3 in its Campaign select through story_run --campsel)
        if not cue: return s.skip('own start state', 'no image from img_aio')
        json.dump({'cue': cue}, open(os.path.join(s.dir, 'image.json'), 'w'))
        st = os.path.join(out, 'start', 'start.state')
        if os.path.isfile(st): os.remove(st)
        return s.run('own start state', py('emu/own_start.py', cue, os.path.join(out, 'start'), '--frames', 42000),   # (1 Dec 2026) battle 301 came at 28,145 (was 25,825): its field needs ~7,000 more
                     ok=lambda o: (os.path.isfile(st), last_line(o)))
    cue = os.path.join(out, 'alltest_%s.cue' % ('on' if mode == 'all' else 'off'))
    ok = s.run('build ' + mode, py('emu/alltest_build.py', mode, out, '--own-start'),
               ok=lambda o: (os.path.isfile(cue), 'image written: ' + os.path.basename(cue)))
    if not ok: return s.skip('own start state', 'the build failed')
    st = os.path.join(out, 'start', 'start.state')
    line = next((l for l in reversed(open(s.log('build ' + mode), encoding='utf-8').read().splitlines()) if l.startswith('own start:')), '')
    s.add('own start state', 'PASS' if os.path.isfile(st) else 'FAIL',
          line[len('own start: '):] + ('' if os.path.isfile(st) else ' (the sweep starts from the original disc\'s debug-menu state)'))


def start_of(date, tag):
    """(start state, alldrive options): the image's own (all_build_<tag>/start/start.state, --request) or START_STATE"""
    own = os.path.join(NIGHTLY, date, 'all_build_' + tag, 'start', 'start.state')
    return (own, ['--request']) if os.path.isfile(own) else (START_STATE, [])


def step_all_drive(s, tag, k):
    cue = image_of(s.date, 'all_build_' + tag) or os.path.join(NIGHTLY, s.date, 'all_build_' + tag, f'alltest_{tag}.cue')
    plan = read_json(os.path.join(NIGHTLY, s.date, 'plan.json'), {})
    rows = plan.get('drive_rows', [])[k::DRIVE_PARTS]
    if not os.path.isfile(cue): return s.skip('alldrive', 'no image from all_build_' + tag)
    if not rows: return s.skip('alldrive', 'no battle rows in the plan')
    res = os.path.join(NIGHTLY, s.date, 'all_runs')
    os.makedirs(res, exist_ok=True)
    start, opts = start_of(s.date, tag)
    if not os.path.isfile(start): return s.skip('alldrive', 'start state ' + start + ' is missing')
    if tag == 'aio' and not opts:     # (the original disc's state reads its own directory: not the all-in-one's places)
        return s.skip('alldrive', 'no own start state of the all-in-one (all_build_aio)')
    how = 'the image\'s own start, rows requested from its field' if opts else 'the original disc\'s debug-menu start'
    # a rerun of the step plays its rows again: alldrive skips a row whose JSON is there, so a queued rerun would only
    # re-read the old rows (17 Nov 2026); this part's old results and pictures go first
    old = [f for f in os.listdir(res) if any(f == f'{tag}_r{r}.json' or f.startswith(f'{tag}_r{r}_') for r in rows)]
    for f in old: os.remove(os.path.join(res, f))

    def done(o):
        n = sum(os.path.isfile(os.path.join(res, f'{tag}_r{r}.json')) for r in rows)
        return n == len(rows), f'{n} of {len(rows)} rows have a result (rows {rows[0]}-{rows[-1]}, {DRIVE_FRAMES} frames each; {how})'
    # alldrive exits 1 when a row crashed: that is a finding for all_report, not a failure of the run
    r = s.run('alldrive ' + tag, py('emu/alldrive.py', cue, tag, res, ','.join(map(str, rows)), '--start', start, *opts, '--frames', DRIVE_FRAMES),
              ok=None)
    s.checks[-1]['status'], s.checks[-1]['reason'] = ('PASS' if done('')[0] else 'FAIL'), done('')[1]


# (24 Nov 2026) S2's AI-led force starts at level 1 now (SAVE_UNIFIED's bank_new_game runs X033 once) and loses battle 41 at
# frame ~14,700 (3 of 4 units up, 5 of 13 enemies left): the enemies are put at 0 HP from this frame (SYNTHETIC, in the line)
BB_FORCE_AFTER = '8000'


def step_bank_battles(s):
    """per-bank battle numbering (OPT_BANK_BATTLES, docs/SCENARIO_BANKS.md section 15): the scenario layer built with the
    switch off, at 1 and at 2 for S1 and S2 (banks_build.py layer, the step's own BANKS_DIR); off byte-identical to the
    night's Standalone images' layers; the night's S2 image with the layer at 2 (build_disc.py --replace _BANKL.BIN):
    standalone_battle.py S2 from power-on (battle 41 AI-led, the win forced after frame 8000, SYNTHETIC), its win recorded (won flag 0x380 + its id and
    the rounds at game state +0x120 + id); bank_battles_test.py (sh2emu, SYNTHETIC banks S1 and S2 with one battle id)
    on each S2 layer in that run's end state"""
    img2 = image_of(s.date, 'img_s2')
    if not img2: return s.skip('bank battles', 'no image from img_s2')
    import glob, shutil
    layers = {}
    for v in ('off', '1', '2'):
        env = {'BANKS_DIR': os.path.join(s.dir, 'banks_' + v), 'BANKS_REF': ROOT, 'BANKS_NEW': os.path.join(s.tmp, 'no_copy'),
               'BANKS_TMP': s.tmp}
        for scen in ('S1', 'S2'):
            # (24 Nov 2026) the night's image's own switches, BANK_BATTLES aside: the layer reads SAVE_UNIFIED (the boot
            # word), the relaxation and more, so an empty list built a different layer from the image's
            sw = [x for x in image_switches(s.date, 'img_' + scen.lower()) if x.split('=')[0] != 'BANK_BATTLES']
            if v != 'off': sw.append('BANK_BATTLES=' + v)
            if not s.run(f'layer {scen} {v}', py(DEC + 'banks_build.py', 'layer', '--scenario', scen, '--switches',
                                                 ','.join(sw)), env=env): return False
        layers[v] = os.path.join(s.dir, 'banks_' + v, 'layer')
    for scen, sub in (('s1', ''), ('s2', 'S2')):
        night = glob.glob(os.path.join(NIGHTLY, s.date, 'img_' + scen, 'build_work', '*', 'banks', 'layer', sub, '_BANKL.BIN'))
        mine = os.path.join(layers['off'], sub, '_BANKL.BIN')
        if not night: s.skip(f'layer {scen.upper()} off identity', 'no layer in the night\'s img_' + scen); continue
        same = open(night[0], 'rb').read() == open(mine, 'rb').read()
        s.add(f'layer {scen.upper()} off identity', 'PASS' if same else 'FAIL',
              'byte-identical to the image\'s layer' if same else 'differs from the image\'s layer ' + night[0])
    prefix = os.path.join(s.tmp, 'img_s2bb', 'S2 bank battles')
    os.makedirs(os.path.dirname(prefix), exist_ok=True)
    if not s.run('image S2 with BANK_BATTLES=2', py('tools/disc/build_disc.py', img2, prefix, '--replace',
                                                    '_BANKL.BIN=' + os.path.join(layers['2'], 'S2', '_BANKL.BIN'), '--no-repack')):
        return False
    run = os.path.join(s.dir, 'run_s2')
    shutil.rmtree(run, ignore_errors=True)
    s.run('standalone_battle S2 (BANK_BATTLES=2)', py('emu/standalone_battle.py', prefix + '.cue', 'S2', run, '--cart', 'none', '--force-after', BB_FORCE_AFTER),
          ok=lambda o: (last_line(o).startswith('PASS'), ''))
    end, start = os.path.join(run, 'battle_end.state'), os.path.join(run, 'boot', 'boot_end.state')
    if not os.path.isfile(end) or not os.path.isfile(start): return s.skip('the win recorded', 'no boot_end / battle_end state')
    sys.path.insert(0, os.path.join(ROOT, 'emu'))
    import state_patch as SP
    b = SP.load_blob(start)                    # in the battle: its id (+0x18; 0 again once back in the field)
    bid = int.from_bytes(SP.read(b, int.from_bytes(SP.read(b, 0x0602A054, 4), 'big') + 0x18, 2), 'big') & 0x7F
    b = SP.load_blob(end)
    gs = int.from_bytes(SP.read(b, 0x0602A054, 4), 'big')
    won = SP.read(b, 0x06030FA0 + ((0x380 + bid) >> 3), 1)[0] >> (bid & 7) & 1
    rounds = SP.read(b, gs + 0x120 + bid, 1)[0]
    s.add('the win recorded', 'PASS' if won and rounds else 'FAIL',
          f'battle {bid}: won flag 0x{0x380 + bid:X} {won}, rounds table {rounds} (from power-on; the enemies at 0 HP from frame ' + BB_FORCE_AFTER + ' of the battle: SYNTHETIC forced win)')
    for v in ('off', '1', '2'):
        s.run(f'bank_battles_test {v}', py('emu/bank_battles_test.py', os.path.join(layers[v], 'S2'), end, '--expect', v),
              ok=lambda o: (last_line(o).startswith('PASS'), ''))


def step_all_report(s):
    sys.path.insert(0, os.path.join(ROOT, 'emu'))
    import alltest_summary
    res = os.path.join(NIGHTLY, s.date, 'all_runs')
    plan = read_json(os.path.join(NIGHTLY, s.date, 'plan.json'), {})
    have = lambda d, t: os.path.isdir(d) and any(f.startswith(t + '_r') and f.endswith('.json') for f in os.listdir(d))
    off, note = res, ''
    if not have(res, 'off'):       # (26 Nov 2026) no switch-off rows tonight: the latest earlier date's (ident keeps that
        days = sorted((d for d in os.listdir(NIGHTLY) if d < s.date and have(os.path.join(NIGHTLY, d, 'all_runs'), 'off')),  # build
                      key=lambda d: os.path.getmtime(os.path.join(NIGHTLY, d, 'all_runs')))                                 # byte-equal)
        if days:
            off = os.path.join(s.tmp, 'off_rows')
            os.makedirs(off, exist_ok=True)
            src = os.path.join(NIGHTLY, days[-1], 'all_runs')
            for f in os.listdir(src):
                if f.startswith('off_r') and f.endswith('.json'): open(os.path.join(off, f), 'wb').write(open(os.path.join(src, f), 'rb').read())
            note = f'; the off rows are {days[-1]}\'s'
    for tag, name, table_md in (('on', 'all-switches battle sweep', 'table.md'), ('aio', 'all-in-one battle sweep', 'table_aio.md')):
        if tag == 'aio' and not have(res, 'aio'): continue
        if tag == 'on' and not have(res, 'on') and have(res, 'aio'): continue
        if off != res:              # alltest_summary reads both tags from one folder
            for f in os.listdir(res):
                if f.startswith(tag + '_r') and f.endswith('.json'): open(os.path.join(off, f), 'wb').write(open(os.path.join(res, f), 'rb').read())
        ok, why, table = alltest_summary.verdict(off if off != res else res, tags=(tag, 'off'), expect=plan.get('drive_rows'))
        open(os.path.join(s.dir, table_md), 'w', encoding='utf-8', newline='\n').write(table + '\n')
        s.add(name, 'PASS' if ok else 'FAIL', why + note + f' ({table_md})')


def step_pc_compile(s):
    """SF3PC's pc_check.py on every unit of this checkout (3 Dec 2026; read only there: it caches under Work)"""
    script = os.path.normpath(os.path.join(WORK, '..', 'SF3PC', 'tools', 'pc_check.py'))
    if not os.path.isfile(script): return s.skip('pc_compile', 'SF3PC/tools/pc_check.py not found')
    s.run('pc_compile', py(script, '--src', ROOT, '--jobs', 2, '--out', r'D:\SF3Sync\pc_check'), timeout=2 * 3600)


def step_pc(s, ref=None):
    """the SF3PC project's nightly check of one commit (tools/nightly_pc.py there, run as it is: no pull, fetch or push)"""
    pcdir = os.path.normpath(os.path.join(WORK, '..', 'SF3PC'))
    script = os.path.join(pcdir, 'tools', 'nightly_pc.py')
    if not os.path.isfile(script): return s.skip('pc nightly', 'SF3PC/tools/nightly_pc.py not found (' + pcdir + ')')
    if not ref:
        has = subprocess.run(['git', 'grep', '-q', 'PLATFORM_PC', 'HEAD', '--', 'decomp/include/sf3.h'], cwd=ROOT).returncode == 0
        ref = git('rev-parse', 'HEAD') if has else 'pc-compat-2'
    out = os.path.join(WORK, 'pc_tests', 'nightly', s.date)
    def verdict(o):
        try: lines = [l.strip() for l in open(os.path.join(out, 'summary.txt'), encoding='utf-8', errors='replace').read().splitlines() if l.strip()]
        except OSError: return False, 'no summary.txt in ' + out
        open(os.path.join(s.dir, 'summary.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
        return True, ('ref ' + ref + ': ' + ' | '.join(lines[:1] + lines[-2:]))[:230]
    s.run('pc nightly', py(script, out, '--ref', ref, '--jobs', 4), ok=verdict, timeout=2 * 3600)


def run_step(date, name, ref=None):
    s = Step(date, name)
    t = time.time()
    try:
        if name == 'fast': step_fast(s)
        elif name == 'ext': step_ext(s)
        elif name == 'wide': step_wide(s)
        elif name == 'prison': step_prison(s)
        elif name == 'fixbatch': step_fixbatch(s)
        elif name == 'mods': step_mods(s)
        elif name == 'fit_opt': step_fit_opt(s)
        elif name == 'ident': step_ident(s)
        elif name == 'branches': step_branches(s)
        elif name == 'lockstep': step_lockstep(s)
        elif name in ('img_s1', 'img_s2', 'img_s3'): step_image(s, 'definitive-' + name[-2:])
        elif name == 'img_pd': step_pd(s)
        elif name == 'orig_check': step_orig_check(s)
        elif name in ('play_s1', 'play_s2'): step_play(s, name[-2:].upper(), 'img_' + name[-2:])
        elif name == 'bank_battles': step_bank_battles(s)
        elif name in ('story_s1', 'story_s2', 'story_s3'): step_story(s, name[-2:])
        elif name in AIO: step_image(s, 'definitive', AIO[name])
        elif name.startswith('story_aio'): step_story(s, name[-2:], 'img_' + name[len('story_'):-3])
        elif name == 'sync_aio': step_sync(s)
        elif name == 'load_aio': step_load(s)
        elif name == 'room_aio': step_room(s)
        elif name.startswith('all_build_'): step_all_build(s, {'on': 'all', 'off': 'base', 'aio': 'aio'}[name[len('all_build_'):]])
        elif name == 'all_report': step_all_report(s)
        elif name == 'pc': step_pc(s, ref)
        elif name == 'pc_compile': step_pc_compile(s)
        elif name.startswith('all_on_') or name.startswith('all_off_') or name.startswith('all_aio_'):
            _, tag, k = name.split('_'); step_all_drive(s, tag, int(k))
        else: raise SystemExit('no step ' + name)
    except Exception:
        s.add('step crashed', 'FAIL', traceback.format_exc().strip().splitlines()[-1], 0, traceback.format_exc())
    bad = any(c['status'] == 'FAIL' for c in s.checks)
    json.dump(dict(step=name, status='FAIL' if bad else 'PASS', seconds=round(time.time() - t), finished=time.strftime('%Y-%m-%d %H:%M:%S'),
                   checks=s.checks), open(os.path.join(s.dir, 'result.json'), 'w'), indent=1)
    return 1 if bad else 0


# ---------------------------------------------------------------- queue, summary

def queue(a):
    date = a.date or time.strftime('%Y-%m-%d')
    pick = [k for k in ORDER if STEPS[k][2]] if a.quick else [k for k in ORDER if k not in OPT_IN]
    if a.only:
        want = [x.strip() for x in a.only.split(',') if x.strip()]
        pick = [k for k in ORDER if any(k == w or k.startswith(w + '_') for w in want)]
    if a.skip:
        no = [x.strip() for x in a.skip.split(',') if x.strip()]
        pick = [k for k in pick if not any(k == w or k.startswith(w + '_') for w in no)]
    bad = [k for k in pick if k not in STEPS]
    if bad or not pick: sys.exit(f'no such step(s) {bad}; steps: {", ".join(ORDER)}')
    nd = os.path.join(NIGHTLY, date)
    os.makedirs(nd, exist_ok=True)
    plan = read_json(os.path.join(nd, 'plan.json'), {}) if not a.fresh else {}
    plan['date'] = date
    if a.image: plan['aio_image'] = os.path.abspath(a.image)
    plan['steps'] = sorted(set(plan.get('steps', [])) | set(pick), key=ORDER.index)
    if any(k.startswith('all_') for k in pick):
        plan['drive_rows'] = battle_rows()
    for k in pick:                                  # a rerun of a step: its old result goes
        try: os.remove(os.path.join(nd, k, 'result.json'))
        except OSError: pass
    json.dump(plan, open(os.path.join(nd, 'plan.json'), 'w'), indent=1)
    jobq = os.path.join(HERE, 'jobq.py')
    for k in pick:
        slots, after, _ = STEPS[k]
        after = [x for x in after if x in pick]
        # priority -1 (27 Nov 2026): proofs and merge gates queued at the default 0 start before the regression run's jobs
        cmd = [PY, '-I', jobq, 'add', 'nt-' + k, '--slots', str(slots), '--priority', '-1']
        # weight 1.5 (28 Nov 2026, emuspeed): a one-slot step is mostly one Beetle run, measured at ~1.45 cores (its VDP2
        # renderer runs in a worker thread), so the CPU gate counts it as such
        if slots == 1: cmd += ['--weight', '1.5']
        if after: cmd += ['--after', ','.join('nt-' + x for x in after)] + ([] if k == 'all_report' else ['--if-ok'])
        elif [x for x in SERIAL.get(k, []) if x in pick]:
            cmd += ['--after', ','.join('nt-' + x for x in SERIAL[k] if x in pick)]
        cmd += ['--', 'python', '-I', 'tools/nightly.py', 'step', '--date', date, k] + (['--ref', a.pc_ref] if k == 'pc' and a.pc_ref else [])
        subprocess.run(cmd, cwd=ROOT)
    print(f'\n{len(pick)} jobs queued for {date}. Next: python -I tools/jobq.py run   then   python -I tools/nightly.py summary --date {date}')


def jobq_states():
    return {j['name']: j for j in (read_json(os.path.join(WORK, 'jobq', 'queue.json'), []) or [])}


def git(*args):
    r = subprocess.run(['git'] + list(args), cwd=ROOT, capture_output=True, text=True)
    return r.stdout.strip()


def summary(a):
    date = a.date
    if not date:
        days = sorted(d for d in os.listdir(NIGHTLY) if os.path.isfile(os.path.join(NIGHTLY, d, 'plan.json'))) if os.path.isdir(NIGHTLY) else []
        if not days: sys.exit('no nightly run queued (Work/nightly/<date>/plan.json)')
        date = days[-1]
    nd = os.path.join(NIGHTLY, date)
    plan = read_json(os.path.join(nd, 'plan.json'), {})
    jq = jobq_states()
    rows, details, counts = [], [], dict(PASS=0, FAIL=0, SKIP=0, **{'NOT RUN': 0})
    total = 0
    for k in plan.get('steps', []):
        res = read_json(os.path.join(nd, k, 'result.json'))
        if not res:
            j = jq.get('nt-' + k, {})
            why = {'dropped': 'dropped: a step it depends on failed', 'failed': 'the job failed before its result (Work/jobq/nt-%s.log)' % k,
                   'running': 'still running', 'queued': 'still queued'}.get(j.get('state'), 'no result (job not queued or not finished)')
            if j.get('state') == 'done': why = 'the job ended without a result (Work/jobq/nt-%s.log)' % k
            rows.append((k, 'NOT RUN', why)); counts['NOT RUN'] += 1
            continue
        total += res['seconds']
        for c in res['checks']:
            rows.append((f'{k}: {c["name"]}', c['status'], c['reason'])); counts[c['status']] += 1
            if c['status'] == 'FAIL':
                details.append(f'### {k}: {c["name"]}\n\nLog: `{k}/{c["log"]}`\n\n```\n' + '\n'.join(c.get('tail', [])) + '\n```\n')
    head = git('rev-parse', '--short', 'HEAD')
    dirty = [l for l in git('status', '--porcelain', '-uno').splitlines()]
    verdict = ('ALL PASS' if not counts['FAIL'] and not counts['NOT RUN'] else
               f'{counts["FAIL"]} FAIL' + (f', {counts["NOT RUN"]} NOT RUN' if counts['NOT RUN'] else ''))
    out = [f'# Nightly {date}: {verdict}', '',
           f'{counts["PASS"]} PASS, {counts["FAIL"]} FAIL, {counts["SKIP"]} SKIP, {counts["NOT RUN"]} NOT RUN. '
           f'HEAD {head}, {len(dirty)} tracked files modified in the working tree (tested as they were). '
           f'Steps ran {total // 60} minutes in all (jobs overlap).', '',
           '| check | result | why |', '|---|---|---|']
    for name, st, why in rows:
        out.append(f'| {name} | **{st}** | {why.replace("|", "/")} |')
    if details:
        out += ['', '## Failures', ''] + details
    out += ['', '## Files', '', f'Work/nightly/{date}/<step>/result.json and <check>.log; the queue log of a job: Work/jobq/nt-<step>.log; '
            'the battle sweep\'s table: all_report/table.md.', '']
    text = '\n'.join(out)
    open(os.path.join(nd, 'SUMMARY.md'), 'w', encoding='utf-8', newline='\n').write(text)
    print(text)
    print(f'-> {os.path.join(nd, "SUMMARY.md")}')
    return 1 if counts['FAIL'] else 0


def accept(a):
    """the date's (default: the latest run's) switch-off hashes and the fixbatch outputs become the baselines"""
    n = 0
    for step, pat, mk in (('ident', 'hashes.json', lambda f: 'ident.json'), ('fixbatch', 'golden_', lambda f: f[len('golden_'):]),
                          ('load_aio', 'load_', lambda f: f if f.endswith('.json') else None),
                          ('sync_aio', 'sync_switches.json', lambda f: 'sync_switches.json')):
        days = sorted(d for d in os.listdir(NIGHTLY) if os.path.isdir(os.path.join(NIGHTLY, d, step)))
        days = [d for d in days if any(f.startswith(pat) or f == pat for f in os.listdir(os.path.join(NIGHTLY, d, step)))]
        if a.date: days = [d for d in days if d == a.date]
        if not days: continue
        d = os.path.join(NIGHTLY, days[-1], step)
        for f in os.listdir(d):
            if (f.startswith(pat) or f == pat) and mk(f):
                dst = os.path.join(NIGHTLY, 'baseline', mk(f))
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                open(dst, 'wb').write(open(os.path.join(d, f), 'rb').read()); n += 1
                print(f'baseline {os.path.basename(dst)} <- {os.path.join(d, f)}')
    if not n: sys.exit('no ident or fixbatch run to take baselines from')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='op', required=True)
    p = sub.add_parser('queue'); p.add_argument('--date'); p.add_argument('--quick', action='store_true', help='fast, planted, wide, prison, fixbatch')
    p.add_argument('--only'); p.add_argument('--skip'); p.add_argument('--fresh', action='store_true', help='forget the date\'s earlier plan')
    p.add_argument('--image', help='load_aio / room_aio: an existing all-in-one image (.cue) instead of the night\'s img_aio')
    p.add_argument('--pc-ref', help='the pc step\'s commit (default: HEAD when it has PLATFORM_PC, else pc-compat-2)')
    p = sub.add_parser('step'); p.add_argument('--date', required=True); p.add_argument('--ref', help='the pc step\'s commit'); p.add_argument('name')
    p = sub.add_parser('summary'); p.add_argument('--date')
    p = sub.add_parser('accept'); p.add_argument('--date')
    a = ap.parse_args()
    if a.op == 'queue': queue(a)
    elif a.op == 'step': sys.exit(run_step(a.date, a.name, a.ref))
    elif a.op == 'summary': sys.exit(summary(a))
    else: accept(a)


if __name__ == '__main__':
    main()
