"""The whole system in lockstep: every S3 engine module's hybrid (tools/decomp/build_modules.py: 1ST's game code and
the 31 modules), and the scene file's own hybrid, all at once, against the pure original. Each module was tested
with the rest of the game original; this tests them together: values one C module leaves for another, overflow
areas (all in cartridge RAM at once), the C's speed everywhere (5 Nov 2026: the first build of all modules together
found three overflow areas shared).

    python -I emu/system_lockstep.py [FILE...] [--jobs 3] [--frames 3000] [--states load|all] [--freeze-rng | --counter-rng]
                                     [--modules DIR] [--no-scene]

Per state: both runs start from the same state with every overflow written into cartridge RAM. The original run
plays it as it is. The system run first installs the hybrid of each module resident in the state (lockstep.install:
a function the saved stack is inside of stays original until the module is reloaded) and the scene's (unless
--no-scene), and after every frame reinstalls any module the game has just loaded again from the disc (found by a
few bytes where hybrid and original differ). Compared as lockstep.py compares: the logic per frame (records, game
state, flags, X005's objects, the current message), timing, speed, and the system run falling behind and staying
behind (lockstep.behind(), 9 Nov 2026: before that a stalled run passed as speed here too). 1ST is left out (--leave): a
packed 1ST installed under a running game hangs it (9 Nov 2026: every file's system run, the 8 Nov one's too, stopped
at 2-3 logic states); bootstep.py tests 1ST from power-on. --auto input (confirm tapped, battles by the AI).
Logs: <S3 build>/system_lockstep/<FILE>.txt, a summary line per file. S3 only (the modules are S3's).
Packed modules (build_modules.py --pack, whose manifest lists each function's slot and code: no overflow area) are
installed function by function (install_packed): a moved function's code sits in another function's slot, so where
a slot stays original (saved inside: a master-stack word or either CPU's PC, PR or register in it; or not the
original in RAM; or named in LOCKSTEP_KEEP_ORIG, lockstep.keep_original(), 23 Nov 2026: a function bisect over the
modules) the functions whose code it holds stay original too ("left original with them"). A module the game loads during the run goes in once the whole load is in (Mod.loaded():
RAM equal to the file, lockstep.py's rule, and no read into its area left in 1ST's load queue; 9 Nov 2026: X014
streams in over 15 frames and went in half-loaded; 19 Nov 2026: X012 equal to its file 3 frames before its read
ended, the rest of the read wrote the original over part of the C, base_lockstep states 17, 18, 20, 21); one
seen loading but never equal to the file is reported ("loaded but never installed").
Relinked modules (tools/decomp/relink_modules.py, 11 Nov 2026: manifest entries with "relinked"; --modules
Work/decomp_build/S3/modules_relinked) go in whole (emu/relink_norm.py install()): their functions sit at other
addresses, so no part of one can stay original. Only when nothing runs inside the code (no word of either CPU's live
stack, PC, PR or register points into it; the registers from the save state's SH-2 sections) and RAM holds the
original's code; pointers elsewhere in RAM naming one of its function starts move to the new address. Tried as the
state loads, after a load from the disc (the whole file in, as above), and while one is refused for running, again
every RETRY frames. The log line lists the relinked modules installed and those refused ("relinked: ..."). In the
system run's logic memory the code pointers of X005's 80 objects (+0x58, +0x70: relink_norm.CODE_FIELDS), and only
those, are read at the original's layout: one naming a resident relinked module's new function start as that
function's old start, one still naming an old start of a moved function marked so that it differs
(relink_norm.normalize()). --log-dir: the logs' folder (default <S3 build>/system_lockstep). --image IMAGE.cue: the
system run plays a disc of its own (a second core, lockstep.second_core()), the modules on it, so a module the game
loads during the run is the build as the game reads it; needed for the relinked modules that run in the frame
their load ends (X019 at a battle's start, X022 for a battle's cutscene), which an install after the load can't
reach (11 Nov 2026). The modules resident as the state loads are installed as without it.
--spread N (23 Nov 2026): as lockstep.py --spread: a state that differs is played N times more by the original and
by the system run, each run with a small delay (once a game frame or after every V-blank), and counts only when no
delay to either run removes the difference (lockstep.spread_verdict); its line then says "within the original's
timing spread" instead of DIFFERS.
"""
import os, re, sys, json, hashlib, argparse, subprocess, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
from paths import WORK

BASE = 0x0605E000
BUILD = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')
ORIGINALS = os.path.join(WORK, 'S3', 'scenes')
STATES = os.path.join(WORK, 'runs', 'scenes')
MODULES = os.path.join(WORK, 'decomp_build', 'S3', 'modules')


LOAD_QUEUE = 0x06024400                          # 1ST's load queue (ENGINE_NOTES "1ST's load queue"): 16 entries of
                                                 # 32 bytes {file, address, sector offset, bytes, callback, argument,
                                                 # status (2 queued, 1 reading, 0 done), ?}


def loading(h, base, size):
    """a read into [base, base + size) still queued or under way in 1ST's load queue (19 Nov 2026, Mod.loaded())"""
    q = h.read(LOAD_QUEUE, 32 * 16)
    for i in range(16):
        e = q[32 * i:32 * i + 32]
        addr = int.from_bytes(e[4:8], 'big') & 0x0FFFFFFF
        n, st = int.from_bytes(e[12:16], 'big'), int.from_bytes(e[24:28], 'big')
        if st and addr and addr < base + size and base < addr + max(n, 1):
            return True
    return False


class Mod:
    def __init__(self, name, base, orig, hyb, funcs=None):
        self.name, self.base, self.orig, self.hyb = name, base, orig, hyb
        self.funcs = funcs                       # packed: [start, slot end, code address, C bytes] per function
        diff = [i for i in range(min(len(orig), len(hyb))) if orig[i] != hyb[i]]
        step = max(1, len(diff) // 6)
        self.probes = [(i, orig[i]) for i in diff[::step][:6]]          # where the original shows itself

    def original_there(self, h):
        return bool(self.probes) and all(h.read(self.base + i, 1)[0] == b for i, b in self.probes)

    def loaded(self, h):
        """a load from the disc finished: the whole module equal to the file (lockstep.py's reload rule) and no read
        into its area left in 1ST's load queue (loading()). The game streams a module in over several frames (9 Nov
        2026: X014 from frame 110 to 124 on X1BTL301's load state, ~2 KB a frame); the six probes matched at frame
        114, and even every byte the install changes matched at 115 (the area held an older copy of X014), so the C
        went in and the rest of the load wrote original code over it: the combat scene hung at its start (frame
        ~818). Written at 124, the run follows the original.
        19 Nov 2026: equal to the file is not enough either: the read may still be running. The user's state 20 (a
        battle, X022 resident at 0x06070000) loads X012 there twice (file 0x1CE, 0xBAD8 bytes; its queue entry
        reading until frames 1220 and 1423). Both times RAM equalled the file 3-4 frames before the read ended (the
        part still to come already held X012's original), the C went in (frames 1217 and 1421), and the rest of the
        read wrote the original over 8,000-10,000 of its bytes: X012 ran half C, half original, and at frame 1477
        the master CPU went to 0x060BA000 (PC and PR: X007's cost map, x012_ai_turn's argument) and stopped in 1ST's
        illegal-instruction screen (0x06010610): base_lockstep's "falls behind and stays behind". Put in once the
        queue has no read into the area (frames 1221 and 1424), X012 alone runs as the original does."""
        return h.read(self.base, len(self.orig)) == self.orig and not loading(h, self.base, len(self.orig))

    def note_installed(self, h):
        """probes for a reload: bytes the install wrote (RAM now the hybrid's, not the original's). 9 Nov 2026: the
        reload check probed any differing bytes, so a function left original (saved inside) looked like a fresh load
        and the whole module was written over it mid-game: every battle froze (X007's main loop is on the stack)"""
        ram = h.read(self.base, len(self.hyb))
        done = [i for i in range(min(len(self.orig), len(self.hyb))) if self.orig[i] != self.hyb[i] and ram[i] == self.hyb[i]]
        step = max(1, len(done) // 6)
        self.inst_probes = [(i, self.orig[i]) for i in done[::step][:6]]

    def reloaded(self, h):
        return bool(getattr(self, 'inst_probes', None)) and all(h.read(self.base + i, 1)[0] == b for i, b in self.inst_probes)


def load_mods(folder, leave=('1ST',)):
    """the manifest's modules but those in leave: 1ST by default (9 Nov 2026: a packed 1ST installed under a running
    game hangs it, the earlier packed 1ST too, so every file's system run stopped at 2-3 logic states, which the old
    verdict passed as speed; without 1ST the same runs are identical. 1ST is tested from power-on: bootstep.py)"""
    from funcdiff import overflow
    import relink_norm
    mods, ovl = [], []
    for m in json.load(open(os.path.join(folder, 'manifest.json'))):
        if m['module'] in leave: continue
        hyb = open(os.path.join(folder, m['module'] + '.BIN'), 'rb').read()
        orig = open(os.path.join(WORK, 'S3', m['module'] + '.BIN'), 'rb').read()
        mods.append(Mod(m['module'], m['base'], orig, hyb, m.get('funcs')))
        if m.get('relinked'): mods[-1].rl = relink_norm.Relinked(m, orig, hyb)     # whole-file install
        ovl += overflow(os.path.join(folder, m['module'] + '.BIN'))
    return mods, ovl


RETRY = 30                                       # frames between tries of a relinked module refused for running


def install_packed(h, m):
    """lockstep.install for a packed module, a function's slot at a time: written where RAM holds the original over
    the whole slot and no master-stack word, nor either CPU's PC, PR or R0-R15 (relink_norm.cpu_words, the save
    state's SH-2 sections), points into it (saved inside: its return addresses only fit the original's code); a moved
    function only when the slot holding its code is written too (else its slot keeps the original's code, not the
    jump). Returns (starts saved inside, starts left original with them).
    19 Nov 2026: the registers too. The user's state 22 (a town) was saved inside 1ST's decompressor (0x060130F0, a
    leaf: its return address only in PR, 0x0603CF1A) called from X005's x005_instance_draw (0x0603CCCC); the stack
    words alone let the C go in under it, the decompressor returned into the C's slot at 0x0603CF1A, a `jsr @r8` there
    (the C's r8 is 0x0600C9F4 from 0x0603CEEC; the original's r8 is the angle, 0x7908), and the master CPU jumped to
    0x7908 and ended in 1ST's illegal-instruction handler at frame 0 (base_lockstep's state 22)."""
    import lockstep, bisect, relink_norm
    base, orig, hyb = m.base, m.orig, m.hyb
    stack = h.read(lockstep.STACK[0], lockstep.STACK[1] - lockstep.STACK[0])
    live = {int.from_bytes(stack[k:k + 4], 'big') for k in range(0, len(stack), 4)}
    if hasattr(h, 'state_bytes'): live |= relink_norm.cpu_words(h)
    ram = h.read(base, len(orig))
    funcs = sorted(m.funcs)
    starts = [f[0] for f in funcs]
    def holder(x):                               # the function whose slot holds address x
        i = bisect.bisect_right(starts, x) - 1
        return funcs[i][0] if i >= 0 and x < funcs[i][1] else None
    saved = {holder(w) for w in live} - {None}
    saved |= {holder(w) for w in lockstep.keep_original()} - {None}     # LOCKSTEP_KEEP_ORIG (23 Nov 2026), as lockstep's
    ok = {a for a, end, at, n in funcs if a not in saved and ram[a - base:end - base] == orig[a - base:end - base]}
    host = {a: holder(at) for a, end, at, n in funcs if at != a}
    first = set(ok)
    while True:
        drop = {a for a in ok if a in host and host[a] not in ok}
        if not drop: break
        ok -= drop
    for a, end, at, n in funcs:
        if a in ok: h.write(a, hyb[a - base:end - base])
    return sorted(saved), sorted(first - ok)


def play(h, blob, frames, freeze, mods, scene, shots=None, delay=None, tframes=None, poison=False):
    """lockstep.play's loop with every module: (logic, full, left, traj, dragged); mods None: the original.
    shots: {frame: png path}, a screenshot after that frame (10 Nov 2026, --shots). delay, tframes (--spread): (where,
    cycles) for lockstep.delay_hook, each logic byte's frames of change (as lockstep.play); poison: the master stack
    below r15 filled after every frame (lockstep.poison_stack)"""
    import lockstep
    from libretro_host import PAD
    import relink_norm
    h.load_state(blob)
    if lockstep.COUNTER_RNG: lockstep.counter_rng(h)
    if delay: lockstep.delay_hook(h, delay[1], delay[0])
    seed = h.read(lockstep.RNG_SEED, 4)
    left, dragged = [], []
    rl_log, fno = {}, [0]                        # relinked modules: name -> what happened (installed, refused)
    def put(m, base):                            # a module's install, by its own rules (the stack's functions kept)
        nonlocal left, dragged
        if getattr(m, 'rl', None) is not None:   # relinked: whole, or not at all (relink_norm.install)
            others = [x.rl for x in mods if getattr(x, 'rl', None) is not None and x is not m]
            ok, note = relink_norm.install(h, m.rl, relink_norm.skip_ranges(h, others))
            m.rl_retry = None if ok or not note.startswith('running') else fno[0] + RETRY
            if ok: m.rl_ever = True
            rl_log.setdefault(m.name, []).append(f'{"in" if ok else "refused"} at frame {fno[0]} ({note})')
            m.note_installed(h)
            return
        if base == BASE:
            left += (lockstep.install(h, BASE, m.hyb, m.orig) if m.funcs is None
                     else lockstep.install_funcs(h, BASE, m.hyb, m.orig, m.funcs))
        elif m.funcs is None: left += lockstep.install(h, m.base, m.hyb, m.orig)
        else:
            s, d = install_packed(h, m)
            left += s; dragged += d
        m.note_installed(h)
    waiting = {}                                 # module -> frame a load was seen that isn't installed yet
    if mods is not None:
        for m in mods:                           # resident as the state loads (its data no longer the file's)
            m.inst_probes = []
            m.rl_retry, m.rl_ever, m.rl_loaded = None, False, False
            if m.original_there(h) and not loading(h, m.base, len(m.orig)):   # saved mid-load: in once it ends
                if getattr(m, 'rl', None) is not None: m.rl_loaded = m.loaded(h)
                put(m, m.base)
            if getattr(m, 'rl', None) is not None: m.rl_res = m.rl.resident(h)
        if scene:
            scene.inst_probes = []
            put(scene, BASE)
    logic, full, traj, prev = [], [], None, None
    for f in range(frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        if delay: lockstep.delay_hook(h, delay[1], delay[0])
        if poison: lockstep.poison_stack(h)
        if shots and f in shots: h.screenshot(shots[f])
        if freeze: h.write(lockstep.RNG_SEED, seed)
        fno[0] = f + 1
        if mods is not None:                      # loaded again from the disc: installed again, by the same rules
            for m in mods + ([scene] if scene else []):   # put in only once the whole load is in (loaded())
                if getattr(m, 'rl', None) is not None:     # relinked: after a whole load, or a retry when it ran
                    if m.rl.resident(h):
                        m.rl_loaded = False; continue
                    if not m.original_there(h):
                        m.rl_loaded, m.rl_retry = False, None; continue  # gone: the next load is tried afresh
                    ld = m.loaded(h)                       # a load from the disc just ended (the whole file in,
                    if (ld and not m.rl_loaded) or (m.rl_retry is not None and f + 1 >= m.rl_retry):   # not before)
                        put(m, m.base)
                        if m.rl.resident(h): waiting.pop(m.name, None)
                    elif not ld and m.rl_retry is None: waiting.setdefault(m.name, f)
                    m.rl_loaded = ld
                    continue
                if m.reloaded(h) or (m is not scene and not getattr(m, 'inst_probes', None) and m.original_there(h)):
                    if m.loaded(h):
                        put(m, BASE if m is scene else m.base); waiting.pop(m.name, None)
                    else: waiting.setdefault(m.name, f)
        mem = b''.join(h.read(a, n) for a, n in lockstep.LOGIC)
        if mods is not None:                      # relinked: their callback pointers read at the old layout's starts
            rls = []
            for m in mods:
                if getattr(m, 'rl', None) is None: continue
                res = m.rl.resident(h)
                if res and not getattr(m, 'rl_res', False) and not rl_log.get(m.name, [''])[-1].startswith(f'in at frame {f + 1} '):
                    rl_log.setdefault(m.name, []).append(f'loaded at frame {f + 1} (--image)')    # the game read it
                m.rl_res = res
                if res: rls.append(m.rl)
            if rls: mem = relink_norm.normalize(mem, rls, lockstep.LOGIC)
        logic.append(hashlib.sha1(mem).digest())
        if traj is None:
            traj = [[v] for v in mem]
            if tframes is not None: tframes[:] = [[f] for _ in mem]
        elif mem != prev:
            for i in range(len(mem)):
                if mem[i] != prev[i]:
                    traj[i].append(mem[i])
                    if tframes is not None: tframes[i].append(f)
        prev = mem
        full.append(hashlib.sha1(h.read(0x06000000, 0x100000)).digest() if f % 8 == 0 else full[-1])
    play.waiting = waiting                       # loads never installed (their data changed before the load ended)
    play.relinked = rl_log
    return logic, full, left, traj, dragged


def one(file, a):
    import lockstep, state_patch, scene_lockstep, scene_states, x5lib
    from libretro_host import Host
    from sf3trace import blob_of
    from funcdiff import overflow
    lockstep.INPUT = a.input
    for r in a.watch.split(','):
        lo, hi = (int(x, 16) for x in r.split('-')); lockstep.LOGIC.append((lo, hi - lo + 1))
    rows = scene_states.scene_files()
    scene_lockstep.STATES = STATES
    sts = scene_lockstep.states_of(file, rows, a.states)
    if a.only_state: sts = [s for s in sts if a.only_state in os.path.basename(s)]
    if not sts: return f'{file:14s} no state'
    mods, ovl = load_mods(a.modules, tuple(x for x in a.leave.upper().split(',') if x))
    scene = None
    if not a.no_scene:
        import lockstep                          # a packed scene (scenes.py --pack): installed a slot at a time
        scene = Mod(file, BASE, open(os.path.join(ORIGINALS, file), 'rb').read(), open(os.path.join(BUILD, file), 'rb').read(),
                    lockstep.packed_funcs(os.path.join(BUILD, file)))
        ovl += overflow(os.path.join(BUILD, file))
    from libretro_host import POKE_CORE          # writes the CPUs see (installs, the frozen seed)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(x5lib.cue(x5lib.TEST_DISC))
    hs = h                                       # the system run's host: --image, a disc of its own (a second core)
    if a.image:
        hs = Host(core=lockstep.second_core(POKE_CORE), options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
        hs.load_game(a.image)
    out, bad, nwithin = [], 0, 0
    for st in sts:
        blob = blob_of(st)
        if blob[:7] == b'RASTATE': blob = state_patch.load_blob(st)
        blob = state_patch.patch(blob, ovl)
        fra, frb = ([], []) if getattr(a, 'spread', 0) else (None, None)   # each logic byte's frames of change (--spread)
        la, fa, _, ta, _ = play(h, blob, a.frames, a.freeze_rng, None, None, tframes=fra)
        lb, fb, left, tb, dragged = play(hs, blob, a.frames, a.freeze_rng, mods, scene, tframes=frb)
        waiting = dict(play.waiting)
        rl_log = dict(play.relinked)
        ca, cb = lockstep.changes(la), lockstep.changes(lb)
        ok = ca == cb
        lag = None if ok else lockstep.timing_lag(la, lb)
        odd = None if ok or lag is not None else lockstep.speed_only(ta, tb, len(ca), len(cb))
        # the system run falling behind and staying behind is a difference, as in lockstep.py (9 Nov 2026: the speed
        # rule alone passed stalled runs; this tool's verdict hadn't the stall rule until then)
        stop = None if ok or lag is not None else lockstep.behind(la, lb)  # in frames (11 Nov 2026), not states
        shifted = late = None
        if stop and not odd:                     # later, not behind? half the window again (lockstep.py's rule)
            ext = play(hs, blob, a.frames * 3 // 2, a.freeze_rng, mods, scene)[0]
            shifted, late, why = lockstep.lag_resolve(la, ext)
            if shifted is not None: stop = None
            elif why: stop = why
        phase = None
        if stop and not odd:                     # the auto input's short presses missed by the frame's phase?
            d6 = lockstep.input_phase(lambda n: play(h, blob, n, a.freeze_rng, None, None),
                                      lambda n: play(hs, blob, n, a.freeze_rng, mods, scene), a.frames)
            if d6 is not None: phase, stop, late = (f'{late[0]} frames later' if late else 'behind', d6), None, None
        far = None if ok or lag is not None else lockstep.ahead_words(la, lb)
        differs = not ok and lag is None and (bool(odd) or bool(stop))
        within = None
        if differs and getattr(a, 'spread', 0):   # the original's own timing spread (lockstep.spread_verdict)
            oruns, hruns = [], []
            for p in lockstep.spread_perturbations(a.spread):     # until a delay removes the difference
                for host, ms, sc, dst in ((h, None, None, oruns), (hs, mods, scene, hruns)):
                    f2 = []
                    r = play(host, blob, a.frames, a.freeze_rng, ms, sc, delay=p, tframes=f2)
                    dst.append((p, (r[0], r[3], f2, [], [])))
                within, why, spread_lines = lockstep.spread_verdict((la, ta, fra, [], []), (lb, tb, frb, [], []),
                                                                    lockstep.hybrid_kinds(odd, stop, None), odd or [],
                                                                    oruns, hruns)
                if within: break
            if not within:                        # outside: through values left below the stack pointer?
                pr = [play(host, blob, a.frames, a.freeze_rng, ms, sc, poison=True)
                      for host, ms, sc in ((h, None, None), (hs, mods, scene))]
                k = lockstep.compare_runs((pr[0][0], pr[0][3], None, [], []), (pr[1][0], pr[1][3], None, [], []))[0]
                why += ('; with the master stack below r15 poisoned after every frame in both runs they agree: the '
                        'difference travels through values left below the stack pointer, which code reads without '
                        'having written them (lockstep.py --poison-stack)' if not k else
                        f'; with the master stack poisoned in both runs they still differ ({"/".join(sorted(k))})')
            if within: differs, nwithin = False, nwithin + 1
        bad += differs
        addrs = [x for lo, n in lockstep.LOGIC for x in range(lo, lo + n)]
        drift = next((f for f, (x, y) in enumerate(zip(fa, fb)) if x != y), None)
        first = next((f for f, (x, y) in enumerate(zip(la, lb)) if x != y), None)
        shot_dir = None
        if a.shots and first is not None:        # both runs pictured around the first logic difference
            shot_dir = os.path.join(a.log_dir, 'shots', file[:-4])
            os.makedirs(shot_dir, exist_ok=True)
            name = os.path.basename(st).replace('.state', '')
            fr = sorted({x for x in ([int(v) for v in a.shot_frames.split(',')] if a.shot_frames else
                                     (first - 30, first + 60, first + 300, first + 900, a.frames - 1)) if 0 <= x < a.frames})
            play(h, blob, a.frames, a.freeze_rng, None, None, {x: os.path.join(shot_dir, f'{name}_f{x:04d}_orig.png') for x in fr})
            play(hs, blob, a.frames, a.freeze_rng, mods, scene, {x: os.path.join(shot_dir, f'{name}_f{x:04d}_system.png') for x in fr})
        verdict = ('identical' if ok else f'identical apart from timing (frames {lag})' if lag is not None else
                   (f'DIFFERS ({len(odd)} logic bytes take values the other run never does: '
                    + ' '.join(f'{addrs[i]:08X} {bytes(x[:6]).hex()}/{bytes(y[:6]).hex()}' for i, x, y in odd[:6]) + ')')
                   if odd else
                   f'DIFFERS (the system run {late[0]} frames later: it reaches the original\'s last states at '
                   f'frame {late[1]})' if stop and late else
                   f'DIFFERS (the system run falls behind and stays behind: {stop})' if stop else
                   'the same values apart from speed' + (f' (the system run far ahead: {far})' if far else '')
                   + (f' (the system run {shifted} frames later)' if shifted else '')
                   + (f' (input phase: the system run {phase[0]} with B held {lockstep.PRESS} frames in 20, '
                      f'{phase[1]} frames later with {lockstep.PRESS_LONG})' if phase else ''))
        if within:
            verdict = (f'within the original\'s timing spread ({why}; against the reference alone: '.replace(
                'hybrid', 'system run') + verdict.replace('DIFFERS', 'differs', 1) + ')')
        elif within is not None: verdict += f'; outside the original\'s timing spread ({why})'.replace('hybrid', 'system run')
        resident = [m.name for m in mods if m.original_there(h) is False]
        out.append(f'{os.path.basename(st)}: logic {verdict} ({len(ca)}/{len(cb)} states; equal on '
                   f'{sum(x == y for x, y in zip(la, lb))}/{a.frames} frames); all RAM '
                   + ('identical' if drift is None else f'drifts from frame ~{drift}')
                   + (f'; first logic difference at frame {first}' if first is not None and not ok else '')
                   + (f'; screenshots in {shot_dir}' if shot_dir else '')
                   + (f'; left original (saved inside): {" ".join(f"{x:08X}" for x in left[:12])}' if left else '')
                   + (f'; left original with them: {" ".join(f"{x:08X}" for x in dragged[:12])}' if dragged else '')
                   + (f'; loaded but never installed (its data changed before the load ended): '
                      + ' '.join(f'{k} (frame {v})' for k, v in sorted(waiting.items())) if waiting else '')
                   + (f'; relinked: ' + '; '.join(f'{k} {v[0]}' + (f' ... {v[-1]}' if len(v) > 1 else '')
                                                  + (f' ({len(v)} tries)' if len(v) > 2 else '')
                                                  for k, v in sorted(rl_log.items())) if rl_log else ''))
        if within is not None:
            out.append(f'    spread (of {a.spread} perturbations, those played by the original and the system run until one removes the difference): '
                       + '; '.join(spread_lines).replace('hybrid', 'system run'))
    out.append(f'{len(sts)} states, {bad} with different logic'
               + (f' ({nwithin} more within the original\'s timing spread)' if nwithin else ''))
    os.makedirs(a.log_dir, exist_ok=True)
    open(os.path.join(a.log_dir, file + '.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    return f'{file:14s} {out[-1]}'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--jobs', type=int, default=3); ap.add_argument('--frames', type=int, default=3000)
    ap.add_argument('--states', default='all', choices=['load', 'all']); ap.add_argument('--freeze-rng', action='store_true')
    ap.add_argument('--counter-rng', action='store_true', help="lockstep.py --counter-rng: SGL's random a counter "
                    'generator in both runs')
    ap.add_argument('--modules', default=MODULES); ap.add_argument('--no-scene', action='store_true')
    ap.add_argument('--leave', default='1ST', help='modules not installed (default 1ST: see load_mods)')
    ap.add_argument('--watch', default='060FA000-060FC43F,06023B04-06023B05')
    ap.add_argument('--worker', action='store_true')
    ap.add_argument('--input', choices=['hold', 'taps'], default='hold', help="lockstep.INPUT (default: B held while "
                    "a text window is open)")
    ap.add_argument('--shots', action='store_true', help='screenshots of both runs around the first logic difference')
    ap.add_argument('--only-state', help='only the states whose file name contains this')
    ap.add_argument('--shot-frames', help='with --shots: these frames (comma-separated) instead of around the difference')
    ap.add_argument('--image', help='the system run plays this disc image (IMAGE.cue: the modules on its disc, so the '
                    'game loads them itself), a second core beside the first')
    ap.add_argument('--log-dir', default=os.path.join(BUILD, 'system_lockstep'), help="the logs' folder")
    ap.add_argument('--spread', type=int, default=0, metavar='N', help="lockstep.py --spread N: a state that differs "
                    "is played N times more by both runs with small delays; counted only when no delay removes it")
    a = ap.parse_args()
    import lockstep
    lockstep.COUNTER_RNG = a.counter_rng
    files = [f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files] or sorted(
        f[:-2].upper() + '.BIN' for f in os.listdir(os.path.join(BUILD, 'src')) if f.endswith('.c'))
    if a.worker:
        print(one(files[0], a)); return
    argv = [x for x in sys.argv[1:] if x.upper() not in files and x.upper() + '.BIN' not in files]
    def sub(f):
        r = subprocess.run([sys.executable, '-I', os.path.abspath(__file__), f, '--worker'] + argv, capture_output=True, text=True)
        return r.stdout.strip() or f'{f:14s} FAILED: ' + r.stderr.strip()[-300:]
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for line in ex.map(sub, files):
            bad += bool(re.search(r', [1-9]\d* with different logic|FAILED', line))
            print(line, flush=True)
    print(f'{len(files)} files, {bad} with different logic or failures')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
