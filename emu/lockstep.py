"""Lockstep test of a hybrid module (tools/decomp/hybrid.py) against the original, in the emulator: the same states
played with the same input, once with each.

    python -I emu/lockstep.py CUE ORIGINAL.BIN HYBRID.BIN BASE STATE... [--frames 4000] [--cart "Extended RAM (4MB)"]
                              [--auto] [--visit | --monkey SEED] [--show]

Verdict (logic): the game-logic memory (character and monster records, game state, event flags) after every frame;
the sequence of its distinct states, in order, must be identical in both runs. Non-matching code takes a different
number of cycles, so interrupts land elsewhere and timing-driven presentation (the combat HUD's counting numbers,
timers in 1ST and SGL's work area) drifts by a frame or so; that changes when the logic moves on, not where to.
When the sequences differ only because a state showed a frame or two early or late in one run (it equals the other
run's state of a neighbouring frame, and the runs agree again: `timing_lag`), the verdict is "identical apart from
timing" with those frames; anything else is DIFFERS. --show prints the bytes that differ on the first frames where
the runs disagree (keeps every frame's logic memory: about 90 MB a run).
Also printed: the first frame where all work RAM (outside the module and the stacks) differs, for information.

The module's replaced code is written into RAM at BASE when the state loads (where the state holds the original
there: a module partly overwritten keeps the other bytes), and the whole module whenever the game reloads it.
--auto: characters on the battlefield get the AI flag every 30 frames and confirm is tapped every 20 (as
emu/autobattle.py), so battles play themselves. --monkey SEED: no AI flag but the same random input in both runs (as
emu/capture.py: a direction held, confirm or cancel tapped), for the player's side (menus, the map) that --auto never
opens (28 Oct 2026). The input follows the game's frame counter (every 4 game frames a new choice, a tap held for 2;
where the counter stops for 8 V-blanks, as in a town's menus, one game frame every 2 V-blanks),
not the emulator's frames: code that takes another number of cycles can end a game frame on another V-blank (one of
X011's took 3 V-blanks in the original and 2 in the C), and input tied to V-blanks then meets the game at another
point. Whether the decompiled functions ran at all: emu/capture.py.
--counter-rng (22 Nov 2026): SGL's random (1ST 0x0600E820) is replaced, in both runs, by a counter generator (x = 5x + 1,
the counter in the function's own bytes, from 0 at the state): the nth call of a run gets the same number whatever frame
it falls in. --freeze-rng holds the seed per frame, so a build that runs a frame faster draws another number at the
same call (stats a point apart, an AI choice swapped); what still differs under --counter-rng is not the seed.
--visit (5 Nov 2026): in a field room the player is put beside each talk target in turn (people, shopkeepers,
priests, examined cells such as bookcases and chests) and talks to it, menus backed out of (emu/npc_visit.py); until
the room idles, and in battles, --auto's confirm taps. With --auto too, the AI flag stays; the buttons are the
visit's. Each run gets its own visit state, so the input follows the game state the runs share. The visits are
summarised after each state's line.
--impact-out PATH (5 Nov 2026; emu/scene_lockstep.py --impact): each state's result as JSON, {state file name:
{lines (what was printed for it), bad (1 if it counts as different logic), secs, ran, ranges, keep, dirty, left}},
written after every state. ran: the module offsets the hybrid's run executed ([start, end) runs; the tracing core's
instruction coverage, which leaves emulation unchanged; None outside work RAM); ranges, keep, dirty: what decided the
writes when the hybrid was installed (install(): where the module differs from the original, the functions kept
original for the stack, where RAM held something other than the original at the state's load); left: the starts left
original. Only the hybrid's run is traced: the original's run doesn't depend on the hybrid.
--calls ADDR=N[,...] (6 Nov 2026): engine entries whose calls are compared too, in order, by their first N argument
registers (the tracing core's call captures). For what the logic memory doesn't hold: the sound commands (1ST
0x060128E8, r4), which a planted fault (S3 X1BTL304 playing sound 0xF1 for 0xF0) changed without changing the logic.
With identical logic the two runs' sequences must be equal; otherwise one must be a subsequence of the other (as
speed_only's values: the faster run gets further). A call difference makes the state count as DIFFERS.
Speed has a limit (9 Nov 2026; in frames since 11 Nov 2026, behind()): where the logic isn't identical, a run that
has stopped changing (frozen(): FREEZE frames still while the other goes on from the same state), or that is more
than a tenth of the window behind (frame_lag(): the frame each run reaches the same whole-logic state, the best-match
offset of the last window that moves; the counts of logic states it replaced misread a C run that was ahead as
behind where the original splits some frames' writes across a V-blank, X1DAIDAI and X1DESUTO) DIFFERS ("falls behind
and stays behind"): a run that hangs had passed as the slower one. A run behind at the window's end gets half the
window again (not with --visit): reaching the original's last states by then, at most LATE_MAX (60) frames after
the original did, is speed ("the hybrid N frames later"); later than that is a difference with its delay (9 Nov
2026: X007's C reached battle 301's states a few hundred frames late, which a player sees). The watched calls keep
their counts (calls_behind()). With identical logic, calls left over in the last 150 frames after one run's calls are the start
of the other's are the cut-off run's, not a difference.
--hybrid-cue IMAGE (9 Nov 2026): the second run plays IMAGE, the build on a disc of its own (tools/decomp/
decomp_image.py), installed by nothing: the game reads it as it reads the original from CUE (a copy of the core DLL
runs it, second_core()). With --request ROW both runs ask for that scene row as each state loads, so from a state
before the file is read (any field state where the field loop takes requests: emu/scene_states.py base.state) the
whole scene runs from its start, set-up included, which a state saved with the file in RAM may have run already.
--spread N (23 Nov 2026; docs/DECISIONS.md "Correctness (parity)": a difference is acceptable when it is within the
original's own timing spread): a state that DIFFERS is played N times more by the original and N times more by the
hybrid, each run with one small timing change (spread_perturbations(), delay_hook(): 250 to 8,000 cycles once a
game frame as a frame callback of 1ST's frame wait, where the scenes' display functions run; after every V-blank in
front of the V-blank-in interrupt; in front of the slave's frame-end job; or once as the run starts, half or a whole
V-blank: the start phase; a V-blank has about 477,000 cycles). The battle AI's choices can follow where the V-blanks
fall in its long computation (1ST's frame synch draws a random number every game frame, X012's move picker waits a
frame every 4th candidate), so the original itself can reach other outcomes with other timing (X1BTL311 sc14 with
--counter-rng: an AI turn at frame 2355 moves with 4,000 cycles a frame). The rule (spread_verdict()):
the difference is within the spread when (a) the original with a delay plays as the hybrid did, as lockstep counts it
(the hybrid's outcome is one of the original's), or (b) the hybrid with a delay plays as the original did (a delay only
slows a run, so a C that is faster is matched by delaying it), or (c) a perturbed original departs from its own
unperturbed course in every way the hybrid does, no more than LATE_MAX frames after the hybrid does (where every small
timing change gives the original another outcome, as stats rolled from the frames' random numbers, no exact match is to
be had, but the hybrid departs where the original itself does). Outside otherwise: no perturbation of SPREAD_ORDER's,
to either run, makes them agree and the original holds its course past the hybrid's departure; a candidate C bug.
Under (a) and (b) a wrong value can't pass (a run that has it can't equal one that hasn't, whatever its timing, unless
the fault only shows at some timings); under (c) a fault that starts after the original's own departure passes.
A state within is not counted as different; its line says "within the original's timing spread" (no DIFFERS), followed
by a line per perturbed run (how it differs from its own unperturbed run, from which frame: onset()). The extra runs
are made only for states that differ, a pair per perturbation (smallest delays first) until one removes the
difference: 2 to 2N runs. A state outside gets one more pair, both runs with the master stack poisoned
(--poison-stack); the line says whether the difference then goes away.
--poison-stack (23 Nov 2026): both runs with the master stack below r15 filled with 0x5A after every frame
(poison_stack(); SYNTHETIC). A difference that goes away travels through values left below the stack pointer: code
reads stack it never wrote, and the C run left other values there (its own frames, or another run of interrupt-time
code). X1BTL311 sc14: X012's move picker reads the score slots of unreachable candidates it never wrote (0x06078462,
0x060784F4); at the AI turn they hold what the V-blank handler's CD queue pass (1ST 0x0601B9xx-0x0601BExx) last left
there, which takes another path in the hybrid, a V-blank behind the original from frame 627; poisoned, both agree in
both RNG modes, while no delay of the original (up to 64,000 cycles a frame, a V-blank or the slave's frame end, start
phases to 2 V-blanks) moves that AI turn (Work/analysis/parity_spread_2026-11-23.md).
"""
import os, re, sys, json, time, hashlib, argparse, collections, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from sf3trace import blob_of
from funcdiff import overflow
import state_patch
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'sh2'))
for _d in ('text', 'disc'): sys.path.insert(0, os.path.join(HERE, '..', 'tools', _d))
from disasm import Module

LOGIC = [(0x06033BE0, 60 * 0xB0), (0x060312A0, 60 * 0xB0), (0x06030C50, 0x350), (0x06030FA0, 0x200)]
SKIP = [(0x060FE000, 0x06100000), (0x06001000, 0x06002000)]   # master and slave stacks (ENGINE_NOTES "Stacks")
STACK = (0x060FE000, 0x060FFC00)          # the master stack, below 1ST's GBR area
RNG_SEED = 0x060FFF3C                     # 1ST's random seed (GBR + 0x33C)
GAME_FRAME = 0x06029A18                   # 1ST's game-frame counter: +1 a game frame (30 a second in battle)
SGL_RAND = 0x0600E820                     # SGL's random (1ST): r0 = a 16-bit number from the seed at RNG_SEED
COUNTER_RNG = False                       # --counter-rng: counter_rng() in both runs (set by main())
# rand16 replaced by a counter generator: x = 5x + 1 on a counter word, r0 = the low 16 bits (the roll then depends on
# the number of calls made before, not on the frame they are made in). Code in the function's own 0x20 bytes, its
# pointer literal at +0x14; the counter in the function's constant pool, 12345 at +0x44 (nothing else reads it; a
# counter inside the code's own cache line gave another result than one outside it)
COUNTER_AT = SGL_RAND + 0x44
COUNTER_STUB = (bytes.fromhex('D104 6012 6203 4008 302C 7001 2102 600D 000B 0009'.replace(' ', ''))
                + COUNTER_AT.to_bytes(4, 'big'))


def counter_rng(h):
    """(--counter-rng, 22 Nov 2026) SGL's random replaced by COUNTER_STUB. --freeze-rng holds the seed per frame, so a
    build that runs a frame faster still draws a different number at a given call (the roll follows the frame, not the
    call): PD X1F3BKUP sc24, S2 X1BTL230_R38, S3 X1BTL313 sc16_complete_load. Both runs get the same sequence per call"""
    h.write(SGL_RAND, COUNTER_STUB)
    h.write(COUNTER_AT, bytes(4))


# --spread (23 Nov 2026): the original's own timing spread. A delay stub makes a run's work happen a set number of cycles
# later, as a C function that takes other cycles moves a frame's work against the V-blank
# (Work/analysis/display_timing_parity_2026-11-22.md, parity_spread_2026-11-23.md)
DELAY_AT = 0x06000040      # the stubs' 0x20 bytes: vectors 16-23, which the SH-2 reserves (each the default 0x0600094A)
# 'frame': a frame callback of 1ST's (20 entries of {function, s16 -1 active, u16 mode} at 0x06024340; the frame wait
# 0x060111C0 calls those of mode 0x1xx at 0x0601129C through 0x06010E00, as it calls the scene's display functions such
# as X1BTL311's sc_sky_ramp): the game frame's work takes K x 4 cycles more, as if a display function did.
# r0 = K; loop: dt r0; bf loop; rts (r0 and T are the caller's to lose); K at +0x0C
FRAME_TASKS = 0x06024340   # the game's add (0x06010C64) fills the first entry with no function; the delay takes the last
DELAY_FRAME_CODE = bytes.fromhex('D002 4010 8BFD 000B 0009 0009'.replace(' ', ''))
# 'once': the same callback, its delay made once (the first frame wait after the state loads) and then zeroed: the start
# phase. A delay near a V-blank (477,000 cycles) starts the run a V-blank later, so every 2-V-blank game frame after it
# falls on the other V-blank (X1BTL311 sc14: the hybrid's run is the original's one V-blank late from frame 627 on).
# r1 = &K; r0 = K; if r0: K = 0, loop: dt r0; bf loop; rts. The pointer at +0x14, K at +0x18
DELAY_ONCE_CODE = bytes.fromhex('D104 6012 2008 8903 E200 2122 4010 8BFD 000B 0009'.replace(' ', ''))
# 'vblank': a stub in front of the master's V-blank-in interrupt (vector 0x40 at 0x06000100, VBR 0x06000000; SGL's stub
# 0x06000840, then 1ST's handler 0x0600407E, which runs the mode-0 callbacks): everything after each V-blank K x 4 cycles
# later. push r0, r1; r1 = sr; r0 = K; loop: dt r0; bf loop; sr = r1 (T as it was); pop r1; r0 = the vector's old
# target; jmp @r0 with r0 popped in the delay slot (the jump takes r0 as it was before the slot). Every register, SR
# and the stack as the interrupt left them. K at +0x18, the target at +0x1C
VBLANK_IN = 0x06000100
DELAY_VBLANK_CODE = bytes.fromhex('2F06 2F16 0102 D004 4010 8BFD 410E 61F6 D002 402B 60F6 0009'.replace(' ', ''))
# 'slave': the same stub in front of the slave CPU's frame-end job: the slave runs the master's draw jobs through a table
# of 32 handlers by job word & 0x7C (0x06015854, its loop at 0x060157F2); sgl_frame_synch posts job 4 (0x0600E984: the
# frame's sorted polygon lists into VDP1's command table) at each game frame's end. Delayed, the frame's drawing ends
# K x 4 cycles later, which decides whether it is shown at the next V-blank or the one after
SLAVE_JOB4, SLAVE_JOB4_FN = 0x06015858, 0x0600E984
VBLANK_CYCLES = 477000                # about one V-blank of the master's cycles (28.6 MHz / 60): the start phases' unit
# --spread N plays the first N of these, a pair (the original, the hybrid) each, in this order until one removes the
# difference: the four kinds in turn, the smaller delays first
SPREAD_ORDER = [('frame', 500), ('vblank', 500), ('once', VBLANK_CYCLES // 2), ('slave', 2000),
                ('frame', 2000), ('vblank', 2000), ('once', VBLANK_CYCLES), ('slave', 8000),
                ('frame', 250), ('vblank', 250), ('frame', 1000), ('vblank', 1000),
                ('frame', 4000), ('vblank', 4000), ('once', VBLANK_CYCLES // 4), ('slave', 500)]


def delay_hook(h, cycles, where='frame'):
    """(--spread) a delay of about CYCLES cycles (K = cycles / 4 iterations of dt/bf): once per game frame in the frame
    wait's callbacks (where 'frame'), once only, in the first frame wait (where 'once': the run's start phase), or after
    every V-blank (where 'vblank'): the stub at DELAY_AT and its callback entry (the last of the table that has no
    function) or vector 0x40 pointing at it (the stub then jumps on to what the vector held). Called as the state loads
    and after every frame: an entry the game clears is put back, a vector it sets again gets the stub in front of the new
    target ('once' arms only at the load: put back, it finds K spent). Raises when vectors 16-23 hold neither the
    reserved vectors' default nor the stub (no room for it: no spread rather than a damaged vector table)"""
    k = max(1, cycles // 4).to_bytes(4, 'big')
    cur = h.read(DELAY_AT, 0x20)
    code = {'frame': DELAY_FRAME_CODE + k, 'vblank': DELAY_VBLANK_CODE + k, 'slave': DELAY_VBLANK_CODE + k,
            'once': DELAY_ONCE_CODE + (DELAY_AT + 0x18).to_bytes(4, 'big')}[where]
    fresh = cur[:len(code)] != code
    if fresh:
        if len({cur[i:i + 4] for i in range(0, 0x20, 4)}) != 1:
            raise RuntimeError(f'vectors 16-23 ({cur.hex()}) are neither the reserved default nor the delay stub')
        h.write(DELAY_AT, code + (k if where == 'once' else b''))
    if where in ('frame', 'once'):
        t = h.read(FRAME_TASKS, 160)
        fn = [int.from_bytes(t[8 * i:8 * i + 4], 'big') for i in range(20)]
        if DELAY_AT in fn and t[8 * fn.index(DELAY_AT) + 4:8 * fn.index(DELAY_AT) + 8] == b'\xff\xff\x01\x00': return
        i = fn.index(DELAY_AT) if DELAY_AT in fn else max((i for i in range(20) if fn[i] == 0), default=None)
        if i is None: raise RuntimeError('no free frame callback entry for the delay')
        h.write(FRAME_TASKS + 8 * i, DELAY_AT.to_bytes(4, 'big') + b'\xff\xff\x01\x00')
        return
    if where == 'slave':
        fn = h.r32(SLAVE_JOB4)
        if fn == DELAY_AT: return
        if fn != SLAVE_JOB4_FN: raise RuntimeError(f'the slave\'s job 4 is {fn:08X}, not {SLAVE_JOB4_FN:08X}')
        h.write(DELAY_AT + 0x1C, fn.to_bytes(4, 'big'))
        h.write(SLAVE_JOB4, DELAY_AT.to_bytes(4, 'big'))
        return
    vec = h.r32(VBLANK_IN)
    if vec == DELAY_AT:
        if fresh: raise RuntimeError(f'the delay stub at {DELAY_AT:08X} was overwritten: {cur.hex()}')
        return
    h.write(DELAY_AT + 0x1C, vec.to_bytes(4, 'big'))
    h.write(VBLANK_IN, DELAY_AT.to_bytes(4, 'big'))


POISON = b'\x5a'                      # --poison-stack's fill byte
POISON_RUNS = False                   # --poison-stack: every run of main() poisoned (set by main())


def master_sp(h):
    """the master SH-2's r15 from the core's save state (its SH2-M section)"""
    import state_patch, struct
    b = h.state_bytes()
    p, _ = state_patch.offsets(b)[('SH2-M', 'R')]
    return struct.unpack_from('<16I', b, p)[15]


def poison_stack(h, fill=POISON):
    """(--poison-stack, 23 Nov 2026) the master stack below its r15, down to STACK[0], filled with FILL: called after
    every frame in both runs, it erases whatever earlier calls (and interrupts) left below the stack pointer. A
    difference that goes away with it travels through such leftovers: code reads stack it never wrote (X1BTL311 sc14:
    X012's move picker, the scores of unreachable candidates). SYNTHETIC: both runs then read the fill where the game
    read leftovers"""
    s = master_sp(h) & 0x1FFFFFFC
    if STACK[0] < s <= STACK[1]: h.write(STACK[0], fill * (s - STACK[0]))


def spread_perturbations(n):
    """the N perturbations of --spread N: (where, cycles) for delay_hook(), the first N of SPREAD_ORDER (a delay once a
    game frame, after every V-blank, once as the run starts, and in front of the slave's frame-end job; 250 to 8,000
    cycles, start phases of half and a whole V-blank)"""
    return SPREAD_ORDER[:max(n, 0)]


def compare_runs(a, b, calls=False, scene=False):
    """(kinds, odd): the kinds of difference lockstep counts between two runs, b judged against a, each a run as
    spread_verdict() takes it, without playing either on (main()'s later looks, lag_resolve and input_phase, only ever
    take a difference away). Kinds: 'values' (speed_only(): logic bytes whose sequences of values are neither part of
    the other's), 'stops' (frozen(): b stops changing), 'behind' (behind(), not frozen), 'calls' (calls_differ(), with
    calls), 'scene' (the scene matrix calls where the logic agrees, with scene). odd: speed_only()'s bytes. No kinds:
    the same as lockstep counts it"""
    la, ta, _, ga, sa = a
    lb, tb, _, gb, sb = b
    ca, cb = changes(la), changes(lb)
    kinds, odd, lag = set(), [], None if ca == cb else timing_lag(la, lb)
    if ca != cb and lag is None:
        odd = speed_only(ta, tb, len(ca), len(cb))
        if odd: kinds.add('values')
        if frozen(la, lb): kinds.add('stops')
        elif behind(la, lb): kinds.add('behind')
    if calls and calls_differ(ga, gb, ca == cb, la, lb): kinds.add('calls')
    if scene and (ca == cb or lag is not None) and calls_differ(sa, sb, True, la, lb): kinds.add('scene')
    return kinds, odd


def first_unplaced(x, y):
    """the index in y of the first value that the greedy match of y as a subsequence of x can't place; None: y is one"""
    p = 0
    for j, v in enumerate(y):
        try: p = x.index(v, p) + 1
        except ValueError: return j
    return None


def value_onset(a, b, odd):
    """the frame from which the two runs' logic values differ as speed_only() counts it: for each byte it found (odd),
    the frame by which both of the byte's sequences have failed to be part of the other's (the later of the two frames
    at which a run's byte takes the first value the other's sequence can't place, first_unplaced(); a value one run
    passes in between and the other doesn't fails one direction only, early, so the later one); a byte found by
    speed_only()'s bit or ever-set rules only: the first change to a value the other run never takes. The earliest
    over the bytes; None without the runs' frames of change (play()'s tframes)"""
    ta, fa, tb, fb = a[1], a[2], b[1], b[2]
    if not fa or not fb: return None
    out = None
    for i, _, _ in odd:
        x, y, fs = ta[i], tb[i], []
        j = first_unplaced(x, y)
        if j is not None: fs.append(fb[i][j])
        j = first_unplaced(y, x)
        if j is not None: fs.append(fa[i][j])
        if len(fs) < 2:
            sx, sy = set(x), set(y)
            fs = ([fb[i][j] for j, v in enumerate(y) if v not in sx][:1] + [fa[i][j] for j, v in enumerate(x) if v not in sy][:1]
                  or fs)
        if fs: out = max(fs) if out is None else min(out, max(fs))
    return out


def onset(a, b, kinds, odd=()):
    """the frame from which run b differs from run a in the kinds given (compare_runs()): 'values' value_onset(),
    'stops' the frame b last changes, 'calls' and 'scene' the frame the calls part (part_frame()); the earliest of
    them. None when none can be placed ('behind' alone: no frame of its own)"""
    fs = []
    if 'values' in kinds: fs.append(value_onset(a, b, odd))
    if 'stops' in kinds: fs.append(max((i for i in range(1, len(b[0])) if b[0][i] != b[0][i - 1]), default=0))
    if 'calls' in kinds: fs.append(part_frame(a[3], b[3]))
    if 'scene' in kinds: fs.append(part_frame(a[4], b[4]))
    fs = [f for f in fs if f is not None]
    return min(fs) if fs else None


def perturbation_words(p):
    """('frame', 500) -> '+500 cycles a frame'"""
    return '+%d cycles %s' % (p[1], {'frame': 'a frame', 'vblank': 'a V-blank', 'once': 'once at the start',
                                     'slave': "at the slave's frame end"}[p[0]])


def spread_verdict(ref, hyb, hkinds, hodd, oruns, hruns, calls=False, scene=False):
    """(--spread) is the hybrid's difference from the original within the original's own timing spread?
    ref, hyb: the original's and the hybrid's runs, each (logic per frame, traj, tframes, watched calls, scene calls)
    from play(); hkinds, hodd: the hybrid's difference as main() found it (hybrid_kinds(), speed_only()'s bytes);
    oruns, hruns: [(perturbation, run)], the original and the hybrid played again with each perturbation
    (spread_perturbations(), delay_hook()).
    Within when a small timing change to one of the two runs removes the difference, as lockstep counts it
    (compare_runs() finds nothing):
      (a) the original with a delay plays as the hybrid did: the hybrid's outcome is one the original itself reaches
          with that timing (the C slower than the original, or as slow elsewhere), or
      (b) the hybrid with a delay plays as the original did: the hybrid reaches the original's own outcome once its
          timing is moved (the C faster than the original: a delay can only slow a run down, so the faster run is
          the one delayed), or
      (c) a perturbed original differs from the unperturbed one in every way the hybrid does (compare_runs()'s kinds)
          and starts to (onset()) no more than LATE_MAX frames after the hybrid does: where the original's outcome
          changes with every small timing change (stats rolled from the random numbers of the frames they fall in:
          PD X1DREAM sc2, every perturbation from frames 354-357, the hybrid from 355) no run lands on another's exact
          outcome, but the hybrid departs where the original itself does.
    Outside otherwise: no perturbation of SPREAD_ORDER's, to either run, makes them agree, and the original holds its
    course past the point where the hybrid departs. Each run's line gives how the perturbed run differs from its
    unperturbed self and from which frame (onset()). Returns (within, words, the lines)"""
    lines, hit, early = [], None, []
    ho = onset(ref, hyb, hkinds, hodd)
    for side, runs, base in (('original', oruns, ref), ('hybrid', hruns, hyb)):
        for p, r in runs:
            k, odd = compare_runs(base, r, calls, scene)
            o = onset(base, r, k, odd) if k else None
            m = not (compare_runs(r, hyb, calls, scene) if side == 'original' else compare_runs(ref, r, calls, scene))[0]
            if m and hit is None: hit = (side, p)
            if (side == 'original' and k and hkinds <= k and o is not None and ho is not None
                    and o <= ho + LATE_MAX): early.append((o, p, sorted(k)))
            lines.append(f'{side} {perturbation_words(p)}: '
                         + (f'{"/".join(sorted(k))} from frame {o}' if k else f'as the {side} unperturbed')
                         + ('; MATCHES the ' + ('hybrid' if side == 'original' else 'original') if m else ''))
    kind = '/'.join(sorted(hkinds))
    if hit and hit[0] == 'original':
        return True, (f'the original with {perturbation_words(hit[1])} plays as the hybrid does (the hybrid: {kind} '
                      f'from frame {ho})'), lines
    if hit:
        return True, (f'the hybrid with {perturbation_words(hit[1])} plays as the original does (the hybrid: {kind} '
                      f'from frame {ho})'), lines
    if early:
        o, p, k = min(early)
        return True, (f'the original with {perturbation_words(p)} departs from its own course ({"/".join(k)}) from '
                      f'frame {o}, the hybrid ({kind}) from frame {ho}'), lines
    return False, (f'the hybrid ({kind} from frame {ho}) matches no perturbed original, no perturbed hybrid matches '
                   f'the original, and no perturbed original departs as the hybrid does by frame '
                   f'{"?" if ho is None else ho + LATE_MAX}'), lines


def hybrid_kinds(odd, stop, call_note, scene_note=None):
    """the kinds (compare_runs()'s words) of main()'s DIFFERS verdict"""
    return (({'values'} if odd else set()) | ({'stops'} if stop and 'stops changing' in stop else {'behind'} if stop else set())
            | ({'calls'} if call_note else set()) | ({'scene'} if scene_note else set()))




def diff_ranges(module, orig):
    """[[start, end)] module offsets where the module differs from the original, gaps under 64 bytes merged"""
    ranges, p = [], None
    for i in range(len(orig)):
        if module[i] != orig[i]:
            if p is not None and i - ranges[-1][1] < 64: ranges[-1][1] = i + 1
            else: ranges.append([i, i + 1])
            p = i
    return ranges


def install_parts(ranges, keep):
    """(the [start, end) parts install() writes when RAM holds the original there: the ranges without the kept
    functions, the offsets of the kept functions a range touched)"""
    out, left = [], []
    for lo, hi in ranges:
        parts = [[lo, hi]]
        for klo, khi in keep:
            if klo < hi and lo < khi: left.append(klo)
            parts = [q for a, b in parts for q in ([a, min(b, klo)], [max(a, khi), b]) if q[0] < q[1]]
        out += parts
    return out, left


def runs(offsets, gap=0):
    """sorted offsets -> [[start, end)] runs of consecutive offsets (gap 1: instruction addresses 2 apart merged too,
    the run then ends 1 past the last one)"""
    out = []
    for o in offsets:
        if out and o <= out[-1][1] + gap: out[-1][1] = max(out[-1][1], o + 1)
        else: out.append([o, o + 1])
    return out


def cpu_live(h):
    """the words of both CPUs' PC, PR and R0-R15 (relink_norm.cpu_words, the save state's SH-2 sections): a function
    one points into was saved inside (a leaf callee keeps its return address in PR only, no stack word). 19 Nov 2026,
    as system_lockstep.install_packed (e4a28c9). Empty for a host without the state (a test double)."""
    if not hasattr(h, 'state_bytes'): return set()
    import relink_norm
    return relink_norm.cpu_words(h)


def keep_original():
    """LOCKSTEP_KEEP_ORIG=ADDR,ADDR (hex): functions that stay the original's code in the hybrid run (22 Nov 2026,
    scene bisection by function: which C function makes a lockstep differ)"""
    return {int(x, 16) & 0x1FFFFFFF for x in os.environ.get('LOCKSTEP_KEEP_ORIG', '').replace(';', ',').split(',') if x.strip()}


def install(h, base, module, orig, plan=None):
    """write the module's replaced code (the ranges where it differs from the original, 64-byte gaps merged) where
    the state holds the original: a module partly overwritten in the state (X013's first 4 KB during combat in
    GS-9203_V1.001.state7, reloaded afterwards) keeps the bytes that aren't its own. A function that a word on the
    master stack, or either CPU's PC, PR or R0-R15, points into stays the original: the state was saved inside it (a message waiting for frames,
    GS-9203_V1.001.state6 inside X013 0x060810B8), and its return addresses only fit the original's code. Only that
    function (from the disassembler's start before the word to the next): a resident module such as X002, almost all
    replaced, is one merged range, and its main loop is on the stack in every state (27 Oct 2026). Returns the
    starts of the functions left out that way (the game runs their original until it reloads the module).
    plan (a dict, --impact-out): gets ranges and keep; a part is written exactly when RAM holds the original over
    it (play() records where it doesn't)."""
    ranges = diff_ranges(module, orig)
    stack = h.read(STACK[0], STACK[1] - STACK[0])
    live = {int.from_bytes(stack[k:k + 4], 'big') for k in range(0, len(stack), 4)}
    live |= cpu_live(h)
    live |= keep_original()
    hits = sorted(w - base for w in live if 0 <= w - base < len(orig))
    keep = []                                      # [start, end) of functions left original, module offsets
    if hits:
        starts = sorted(s - base for s in Module(orig, base).find_functions())
        for w in hits:
            lo = max([s for s in starts if s <= w], default=0)
            hi = min([s for s in starts if s > w], default=len(orig))
            if not keep or keep[-1][1] <= lo: keep.append([lo, hi])
    parts, left = install_parts(ranges, keep)
    if plan is not None: plan.update(ranges=ranges, keep=keep)
    for a, b in parts:
        if h.read(base + a, b - a) == orig[a:b]: h.write(base + a, module[a:b])
    return sorted(set(base + k for k in left))


def packed_funcs(hybrid):
    """a packed hybrid's functions (tools/decomp/hybrid.py --pack, from its report HYBRID.txt): [[start, slot end,
    address of its code, C bytes]] of those in C (one kept original, --pack-keep, left out: the original's code), or
    None when the hybrid isn't packed"""
    try: rep = open(hybrid + '.txt', encoding='utf-8').read().splitlines()
    except OSError: return None
    if not rep or 'moved within the module' not in rep[0]: return None
    out = []
    for ln in rep[1:]:
        f = re.match(r'([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+\S+(?:\s+-> (?:moved ([0-9A-F]{8})|(kept)))?', ln)
        if f and not f.group(5):
            a = int(f.group(1), 16)
            out.append([a, a + int(f.group(2)), int(f.group(4) or f.group(1), 16), int(f.group(3))])
    return out


def slot_ranges(module, orig, base, funcs):
    """install_funcs()'s ranges: [[start, end)] module offsets of the slots that differ from the original"""
    return [[a - base, end - base] for a, end, at, n in sorted(funcs)
            if module[a - base:end - base] != orig[a - base:end - base]]


def install_funcs(h, base, module, orig, funcs, plan=None):
    """install() for a packed hybrid (packed_funcs(); 8 Nov 2026, the scene files), a function's slot at a time: a
    moved function's code sits in another function's slot, so the slots left original are told as install()'s keep
    (each [start, end) of a slot): the functions a master-stack word or either CPU's PC, PR or register points into (the state saved inside: return
    addresses only fit the original's code), those whose slot RAM doesn't hold as the original, and then every
    function whose code is in a slot left original (its slot would jump to the original's code there), until none
    more. The ranges are the slots that differ, each whole (no gaps merged: a merged range could take in a kept
    slot's neighbour). Returns the starts of the functions left original that would have been written."""
    import bisect
    funcs = sorted(funcs)
    starts = [f[0] for f in funcs]
    def holder(x):                               # the function whose slot holds address x
        i = bisect.bisect_right(starts, x) - 1
        return funcs[i][0] if i >= 0 and x < funcs[i][1] else None
    stack = h.read(STACK[0], STACK[1] - STACK[0])
    live = {int.from_bytes(stack[k:k + 4], 'big') for k in range(0, len(stack), 4)}
    live |= cpu_live(h)
    ram = h.read(base, len(orig))
    saved = {holder(w) for w in live} - {None}
    saved |= {holder(w) for w in keep_original()} - {None}
    ok = {a for a, end, at, n in funcs if a not in saved and ram[a - base:end - base] == orig[a - base:end - base]}
    host = {a: holder(at) for a, end, at, n in funcs if at != a}
    while True:
        drop = {a for a in ok if a in host and host[a] not in ok}
        if not drop: break
        ok -= drop
    ranges = slot_ranges(module, orig, base, funcs)
    keep = [[a - base, end - base] for a, end, at, n in funcs if a not in ok]
    parts, left = install_parts(ranges, keep)
    if plan is not None: plan.update(ranges=ranges, keep=keep)
    for a, b in parts:
        if h.read(base + a, b - a) == orig[a:b]: h.write(base + a, module[a:b])
    return sorted(set(base + k for k in left))


LOAD_QUEUE = 0x06024400                          # 1ST's load queue: 16 entries of 32 bytes {file, address, sector offset,
                                                 # bytes, callback, argument, status (2 queued, 1 reading, 0 done), ?}


def loading(h, base, size):
    """a read into [base, base + size) still queued or under way in 1ST's load queue (19 Nov 2026, as
    system_lockstep.loading(): RAM can equal the file while the read still has bytes to write; X012 went in 3 frames
    early and the rest of the read wrote the original over part of the C)"""
    q = h.read(LOAD_QUEUE, 32 * 16)
    for i in range(16):
        e = q[32 * i:32 * i + 32]
        addr = int.from_bytes(e[4:8], 'big') & 0x0FFFFFFF
        n, st = int.from_bytes(e[12:16], 'big'), int.from_bytes(e[24:28], 'big')
        if st and addr and addr < base + size and base < addr + max(n, 1):
            return True
    return False


def play(h, blob, module, orig, base, frames, auto, keep=None, freeze=False, monkey=None, visit=None, cover=None,
         calls=None, got=None, funcs=None, request=None, scene=None, sgot=None, delay=None, tframes=None,
         poison=False):
    """delay (--spread): (where, cycles), a delay_hook() in the run (None: none); poison (--poison-stack): the master
    stack below r15 filled after every frame (poison_stack()); tframes (a list,
    --spread): filled with each logic byte's frames of change, in step with traj (value_onset());
    visit: an npc_visit.Visit (a fresh one per run) that chooses the buttons each frame (--visit); cover (a dict,
    --impact-out): gets dirty (module offsets where RAM isn't the original as the state loaded), install()'s plan,
    and ran, the module offsets executed in this run (None where the tracing core doesn't cover the module's area);
    calls ({entry: argument registers}, --calls): each call of those entries appended to got as (frame, entry, r4..);
    request (--request): that scene row asked for as the state loads, as a scripted scene change asks (the game
    state's +0x10 row, +0x12 entry 0, the field state's +4 999; emu/scene_states.py request());
    scene ((lo, hi, {entry: argument registers}), --scene-calls): those entries' calls made from code in [lo, hi)
    (the return address there) appended to sgot as calls are to got"""
    if visit is not None: import npc_visit
    if scene: calls = {**(calls or {}), **scene[2]}
    h.load_state(host_blob(h, blob))
    if COUNTER_RNG: counter_rng(h)
    if delay: delay_hook(h, delay[1], delay[0])
    if request is not None:
        h.write(h.r32(0x0602A054) + 0x10, request.to_bytes(2, 'big') + b'\0\0')
        h.write(h.r32(0x0602A06C) + 4, (999).to_bytes(4, 'big'))
    seed = h.read(RNG_SEED, 4)
    import random
    mk, held, block, g, raw, stall = random.Random(monkey), set(), -1, 0, h.r32(GAME_FRAME), 0
    if cover is not None:
        ram = h.read(base, len(orig))
        cover.update(ranges=[], keep=[], dirty=runs(i for i in range(len(orig)) if ram[i] != orig[i]))
    left = ([] if module == orig or loading(h, base, len(orig)) else install(h, base, module, orig, cover) if funcs is None
            else install_funcs(h, base, module, orig, funcs, cover))     # funcs: packed_funcs() of a packed hybrid
    mode = 0
    if cover is not None:                         # instruction coverage only (flags bit 1): emulation unchanged
        h.lib.retro_sf3trace_coverage.restype = C.c_void_p
        h.lib.retro_sf3trace_reset(); mode |= 2
    if calls:                                     # call captures (flags bit 2): r4..r7 at each watched entry
        h.lib.retro_sf3trace_captures_ex.restype = C.c_size_t
        if cover is None: h.lib.retro_sf3trace_reset()
        for w in calls: h.lib.retro_sf3trace_watch(w, 1)
        h.lib.retro_sf3trace_captures_ex(None, 0, 1)          # nothing left over from before
        mode |= 4
    if mode: h.lib.retro_sf3trace_set(mode)
    logic, full, traj, prev = [], [], None, None
    for f in range(frames):
        h.buttons = auto_buttons(h, f) if auto else set()
        if monkey is not None:
            d, raw = (h.r32(GAME_FRAME) - raw) & 0xFFFFFFFF, h.r32(GAME_FRAME)
            g += d if d <= 8 else 1              # game frames so far (a reset of the counter counts as one)
            # a screen waiting on the pad without the counter (a town's menus): after 8 V-blanks with no game
            # frame, one every 2 V-blanks, so the input goes on there too (28 Oct 2026)
            stall = 0 if d else stall + 1
            if stall >= 8 and stall % 2 == 0: g += 1
            while block < g // 4:                # the same sequence at the same game frames: a generator per run
                block += 1
                k = mk.random()
                held = ({PAD[mk.choice(('UP', 'DOWN', 'LEFT', 'RIGHT'))]} if k < 0.5 else {PAD['B']} if k < 0.85
                        else {PAD['A']})
            h.buttons = held if (PAD['B'] not in held and PAD['A'] not in held) or g % 4 < 2 else set()
        if visit is not None:
            npc_visit.step(h, f, visit)          # sets h.buttons (and puts the player beside a target)
        if auto and f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        if delay: delay_hook(h, delay[1], delay[0])
        if poison or POISON_RUNS: poison_stack(h)
        if calls:
            n = h.lib.retro_sf3trace_captures_ex(None, 0, 0)
            if n:
                buf = (C.c_uint32 * (14 * n))(); h.lib.retro_sf3trace_captures_ex(buf, n, 1)
                for i in range(n):
                    pc = buf[14 * i] & 0x1FFFFFFF
                    if scene and pc in scene[2]:            # the record: entry, r4-r7, pr, 8 stack words
                        if scene[0] <= buf[14 * i + 5] < scene[1]:
                            sgot.append((f, pc) + tuple(buf[14 * i + 1:14 * i + 1 + scene[2][pc]]))
                        continue
                    got.append((f, pc) + tuple(buf[14 * i + 1:14 * i + 1 + calls.get(pc, 0)]))
        if freeze: h.write(RNG_SEED, seed)
        if module != orig and h.read(base, len(orig)) == orig and not loading(h, base, len(orig)):
            h.write(base, module)                 # reloaded from the disc, the whole read in (loading())
        mem = b''.join(h.read(a, n) for a, n in LOGIC)
        logic.append(hashlib.sha1(mem).digest())
        if keep is not None: keep.append(mem)
        if traj is None:
            traj = [[v] for v in mem]
            if tframes is not None: tframes[:] = [[f] for _ in mem]
        elif mem != prev:
            for i in range(len(mem)):
                if mem[i] != prev[i]:
                    traj[i].append(mem[i])
                    if tframes is not None: tframes[i].append(f)
        prev = mem
        ram = h.read(0x06000000, 0x100000); parts, p = [], 0x06000000
        for lo, hi in sorted(SKIP + [(base, base + len(orig))]):
            parts.append(ram[p - 0x06000000:lo - 0x06000000]); p = hi
        parts.append(ram[p - 0x06000000:])
        full.append(hashlib.sha1(b''.join(parts)).digest())
    if calls and cover is None:
        h.lib.retro_sf3trace_set(0); h.lib.retro_sf3trace_reset()
        for w in calls: h.lib.retro_sf3trace_watch(w, 0)
    if cover is not None:
        cov = C.string_at(h.lib.retro_sf3trace_coverage(), 0x20000)     # a bit per halfword: H-WRAM, then L-WRAM
        h.lib.retro_sf3trace_set(0); h.lib.retro_sf3trace_reset()
        for w in calls or (): h.lib.retro_sf3trace_watch(w, 0)
        area = next(((r, lo) for r, lo in ((0, 0x06000000), (0x10000, 0x00200000))
                     if lo <= base and base + len(orig) <= lo + 0x100000), None)
        if area is None: cover['ran'] = None
        else:
            r, lo = area
            ran = []
            for i in range((base - lo) // 16, (base + len(orig) - lo + 15) // 16):
                v = cov[r + i]
                if v:
                    ran += [o for bit in range(8) if v >> bit & 1
                            for o in (lo + i * 16 + bit * 2 - base,) if 0 <= o < len(orig)]
            cover['ran'] = runs(ran, 1)
    return logic, full, left, traj


def changes(s):
    return [x for i, x in enumerate(s) if i == 0 or s[i - 1] != x]


def timing_lag(la, lb, k=3):
    """When the two sequences of states differ: the frames where the runs disagree, if at each one either run's
    state is the other's of up to k frames before or after and the runs agree again by the end; else None. A C
    function taking more cycles can move a write across a frame boundary, so an intermediate state shows a frame
    late or merges with the next (X013 on battle 85: flag 0x246 cleared a frame later, 27 Oct 2026). A wrong value
    wouldn't match the other run's state of a neighbouring frame."""
    n = min(len(la), len(lb))
    off = [f for f in range(n) if la[f] != lb[f]]
    if not off or la[n - 1] != lb[n - 1]: return None
    near = lambda s, f, v: v in s[max(0, f - k):f + k + 1]
    if all(near(la, f, lb[f]) or near(lb, f, la[f]) for f in off):    # (a merged state appears in one run only)
        return ', '.join(str(f) for f in off[:8]) + (' ...' if len(off) > 8 else '')
    return None


def speed_only(ta, tb, na=None, nb=None):
    """When even timing_lag can't match the runs: the logic bytes whose sequences of values (consecutive repeats merged)
    don't agree, where neither run's sequence is part of the other's (a subsequence). A faster hybrid shifts a battle
    by whole turns over thousands of frames (X002 in C: fewer CPU-bound frames; it was a turn ahead by frame 151 on
    GS-9203_V1.001.state4, 27 Oct 2026), so frame-sampled states stop lining up, and each run shows intermediate
    values that the other passes between frames; but a wrong value appears in one run's sequence only. It can't see a
    wrong value that is written and then corrected (funcdiff compares those writes). Returns [(index, a, b)].
    na, nb: the runs' numbers of logic states (changes()). Given, an event flag still set at the end of the run that is
    behind must have been set at some point in the run that is ahead (with neither clearly ahead, either way): "never
    set" is a subsequence of "set", so a flag one run sets for good and the other never sets was excused (5 Nov 2026:
    a test change setting flag 0x112 instead of 0x111 passed as speed). A short pulse, set and cleared again, stays
    excused (sampled frames can miss one)."""
    def sub(x, y):
        it = iter(y)
        return all(v in it for v in x)
    def bits(s, k):                     # an event-flag byte bit by bit: short-lived flags (set and cleared within a few
        b = [v >> k & 1 for v in s]     # frames) show up as different byte values when two bits' pulses interleave
        return [v for j, v in enumerate(b) if j == 0 or b[j - 1] != v]
    flags = sum(n for _, n in LOGIC[:3])
    def agree(i, x, y):
        if sub(x, y) or sub(y, x): return True
        return i >= flags and all(sub(bits(x, k), bits(y, k)) or sub(bits(y, k), bits(x, k)) for k in range(8))
    out = [(i, x, y) for i, (x, y) in enumerate(zip(ta, tb)) if x != y and not agree(i, x, y)]
    if na is None or nb is None: return out
    lo = flags + LOGIC[3][1] if len(LOGIC) > 3 else flags     # the event flags: LOGIC[3]
    ahead = 'a' if na > nb * 1.05 else 'b' if nb > na * 1.05 else None
    seen = {i for i, _, _ in out}
    for i in range(flags, min(lo, len(ta))):
        x, y = ta[i], tb[i]
        if i in seen or x == y: continue
        for k in range(8):
            ever_a, ever_b = any(v >> k & 1 for v in x), any(v >> k & 1 for v in y)
            end_a, end_b = x[-1] >> k & 1, y[-1] >> k & 1
            # a bit kept set at the end by the run behind (or by either, when level) that the other never set
            if (end_a and not ever_b and ahead != 'a') or (end_b and not ever_a and ahead != 'b'):
                out.append((i, x, y)); break
    return out


def calls_differ(ga, gb, identical, la=None, lb=None):
    """None when the runs' watched calls agree (--calls: equal in order with identical logic, else one a subsequence
    of the other, or parting only once the logic has: below), else where they part: 'call K of A/B: frame F ...'.
    la, lb (the runs' logic per frame): with logic that isn't identical, calls that part where the logic already
    went its own way follow from that (the speed rule's business), so they count only when the logic agreed on at
    least 99% of the frames before the frame they part at (6 Nov 2026: X1BTL304's sc7_s0194 and sc7_synboost, battles
    the AI's timing takes apart, 2,225 and 2,568 of 3,000 frames equal, parted on their calls with the clean build;
    the planted sound and flag faults parted at frames 1015 and 1075 of sc7_s0203, whose logic agreed on all but 3)"""
    sa, sb = [x[1:] for x in ga], [x[1:] for x in gb]
    if sa == sb: return None
    if la is not None and calls_in_time(ga, gb, len(la)): return None
    # identical logic, one run's calls the start of the other's, the rest in the last 150 frames: the run that is
    # behind is cut off before them (9 Nov 2026: a sound command at frame 2960-2996, S1 X1BOCHIM, S2 X1BTL214, PD
    # X1OPPREM, whose other calls lie further apart in time than calls_in_time's pairing allows)
    if identical and la is not None and calls_prefix(ga, gb):
        n = min(len(ga), len(gb))
        if all(x[0] >= len(la) - 150 for x in ga[n:] + gb[n:]): return None
    if not identical:
        def sub(x, y):
            it = iter(y)
            return all(v in it for v in x)
        if sub(sa, sb) or sub(sb, sa): return None
        if la is not None and lb is not None:
            f = part_frame(ga, gb)
            if f and sum(x == y for x, y in zip(la[:f], lb[:f])) < 0.99 * f: return None
            g = lasting_part(la, lb)
            # calls parting with the logic (within 2 frames of where it parts for good) are that same divergence:
            # X1BTL304 sc7_synboost's AI parted both at frame 2562 on the clean build. A planted left-out flag_set
            # (frame 1075) does the same and passes here; the function tests catch it
            if f is not None and g is not None and f >= g - 2: return None
    return calls_part(ga, gb)


def stalled(na, nb, ka=None, kb=None, ratio=0.9, slack=3):
    """where the logic isn't identical: one run far behind the other at the end, in logic states (changes()) or in
    watched calls: under RATIO of the other's and more than SLACK fewer. Speed (the faster run a turn ahead) leaves
    them within a few percent; a run that hangs, or waits where the other goes on, doesn't (9 Nov 2026: relinked
    files whose run stopped ~250 frames in, 5 of 1,400 states, and S2's packed temple scenes, 5 of 48, had passed as
    speed: "never reached" is a subsequence of anything). Returns the words for the log, or None.
    One-sided: the hybrid's run (b) behind the original's (a). The original behind is the other run's timing (9 Nov
    2026: S1 X1BTL119 with only sc_wave_scroll in C, the original's instructions and addresses, so nothing but its
    cycles: the original waits at state 198 under the scripted taps, the hybrid goes on to 498); reported, not
    counted (ahead())."""
    far = lambda o, h: h < ratio * o and o - h > slack
    out = ([f'{na}/{nb} logic states'] if far(na, nb) else []) + ([f'{ka}/{kb} calls'] if ka is not None and far(ka, kb) else [])
    return ', '.join(out) or None


def bytes_behind(ta, tb, ratio=0.9, slack=3, active=20):
    """the logic bytes the hybrid's run (b) is behind on, from the runs' per-byte sequences of values (play()'s traj):
    bytes the original changes at least ACTIVE times whose sequence in b has under RATIO of a's values and more than
    SLACK fewer. [(index, values in a, values in b)]. No verdict uses it since 11 Nov 2026 (behind() judges in frames;
    this too counted values the original passes in between, X1DAIDAI); kept for scripts that call it"""
    return [(i, len(x), len(y)) for i, (x, y) in enumerate(zip(ta, tb))
            if len(x) >= active and len(y) < ratio * len(x) and len(x) - len(y) > slack]


def _best_offsets(a, b, starts, win, span):
    """for each window of a (starts: its first frames, win frames long): (the offset d at which b[f + d] equals a[f] on
    most frames of the window, the share of the window's frames that match there); the smallest |d| among the best.
    None where the window never matches within SPAN"""
    pos = collections.defaultdict(list)
    for g, x in enumerate(b): pos[x].append(g)
    out = []
    for s0 in starts:
        cnt = collections.Counter()
        for f in range(s0, min(s0 + win, len(a))):
            for g in pos.get(a[f], ()):
                if abs(g - f) <= span: cnt[g - f] += 1
        if not cnt: out.append((s0, None, 0.0)); continue
        top = max(cnt.values())
        d = min((d for d, c in cnt.items() if c == top), key=abs)
        out.append((s0, d, top / min(win, len(a) - s0)))
    return out


def frame_lag(la, lb, win=200, span=600, minshare=0.3):
    """how many frames the second run is behind the first (negative: ahead), judged by the frame each reaches the
    same whole-logic state (11 Nov 2026; the per-frame logic hashes, not their counts: X1DAIDAI's original splits
    some frames' writes across a V-blank, so it has more in-between states, and a C run that reaches every state sooner
    counted fewer states and read as 250 frames behind, while it was 2-7 ahead; X1DESUTO likewise). The last window
    of la that changes (200 frames, at least two states) is looked for in lb: its best-match offset, when at least
    MINSHARE of its frames match there; else the last window of lb that changes looked for in la (a run that has not
    got as far as la's end: its last window is la's, earlier). None when neither window matches. Windows where a run
    only waits are no evidence, and states shared by every offset (a long wait) do not move the best offset: the ties
    go to the smallest |d|."""
    def last(x):
        ws = [s0 for s0 in range(0, len(x), win) if len(set(x[s0:s0 + win])) >= 2]
        return ws[-1:] if ws else []
    for w in last(la):
        s0, d, r = _best_offsets(la, lb, [w], win, span)[0]
        if d is not None and r >= minshare: return d
    for w in last(lb):
        s0, d, r = _best_offsets(lb, la, [w], win, span)[0]
        if d is not None and r >= minshare: return -d
    return None


FREEZE = 150       # frames a run may sit still while the other still moves (a load or a wait) before it counts as stopped


def frozen(la, lb, span=600):
    """words for the log when the second run has stopped changing for good (11 Nov 2026; the strict stall check, which
    does not depend on how the runs' states are counted): it last changed at frame gl, at least FREEZE frames before
    the end, and the original (a) does not just reach where it stopped. Two ways to know: (1) la is in the second
    run's last state at some point within SPAN of gl and leaves it at least FREEZE frames after gl (a run that is
    merely ahead and waits in its last state for the other to get there has la arrive and stay; a lagging run is
    still changing); (2) the values part ways (the combined state never occurs in la: S1 X1RYUTA's relinked run,
    75 states to 1,384, stopped at frame 381 with no state in common after frame 235), and la still makes at least 10
    changes more than SPAN + FREEZE frames after gl, which a run that is ahead by less than SPAN frames doesn't leave
    to the original. None otherwise"""
    gl = max((i for i in range(1, len(lb)) if lb[i] != lb[i - 1]), default=0)
    if len(lb) - 1 - gl < FREEZE: return None
    s = lb[-1]
    f0 = next((f for f in range(len(la)) if la[f] == s and gl - span <= f <= gl + span), None)
    if f0 is not None:
        f1 = next((f for f in range(max(f0, gl + FREEZE), len(la)) if la[f] != s), None)
        return f'stops changing at frame {gl}, the original goes on from frame {f1}' if f1 is not None else None
    if not any(la[f] == s for f in range(len(la))):
        n = sum(1 for f in range(gl + span + FREEZE + 1, len(la)) if la[f] != la[f - 1])
        if n >= 10: return f'stops changing at frame {gl}, the original makes {n} more changes after frame {gl + span + FREEZE}'
    return None


def behind(la, lb, ratio=0.1):
    """where the logic isn't identical: words for the log when the second run (the hybrid's) is behind for good
    (11 Nov 2026, in frames: it replaces stalled()'s and bytes_behind()'s counts of logic states): it has stopped
    changing (frozen()), or it is more than RATIO of the window (300 of 3,000 frames) behind (frame_lag()). None
    otherwise: equal, ahead, or up to RATIO of the window later (the caller then plays the run on, below)"""
    w = frozen(la, lb)
    if w: return w
    # (13 Dec 2026, review) the offsets looked at reach past the limit: with frame_lag's 600, a 12,000-frame window (limit 1,200) could
    # never be found behind
    d = frame_lag(la, lb, span=max(600, int(2 * ratio * len(la))))
    return f'{d} frames behind at the end' if d is not None and d > ratio * len(la) else None


def lag_resolve(la, ext):
    """(shifted, late, stop): a run found behind (behind()) played half the window again (ext): still frozen, or
    never reaching the original's last window: stop (the words); reaching it LATE_MAX frames after the original did at
    most: shifted (that many frames, 0 if not later); later: late (frames, the frame it got there). The caller sets
    stop None when shifted is not None"""
    w = frozen(la, ext)
    if w: return None, None, w
    d = frame_lag(la, ext)
    if d is None: return None, None, "never reaches the original's last states"
    if d <= LATE_MAX: return max(d, 0), None, None
    return None, (d, len(la) - 1 + d), f'{d} frames behind'


def calls_behind(ka, kb, ratio=0.9, slack=3):
    """the second run's watched calls far fewer than the first's (as stalled(), for the calls): words, or None"""
    return f'{ka}/{kb} calls' if kb < ratio * ka and ka - kb > slack else None


def ahead_words(la, lb, ka=None, kb=None):
    """the second run far ahead of the first (frame_lag() negative by more than 2 frames; the calls' counts as before):
    words for the log, or None"""
    d = frame_lag(la, lb)
    out = ([f'{-d} frames ahead'] if d is not None and d < -2 else []) + (
        [f'{ka}/{kb} calls'] if ka is not None and stalled(kb, ka) else [])
    return ', '.join(out) or None


LATE_MAX = 60      # frames a run may lag the other at the same logic and still count as speed (9 Nov 2026, the user:
                   # a few hundred frames later is very noticeable to a player and points to an issue)


def reach(l, n):
    """the frame at which per-frame logic list l has shown n distinct states in turn (changes()), or None (11 Nov
    2026: no verdict uses it any more, frame_lag() does)"""
    k, prev = 0, object()
    for f, x in enumerate(l):
        if x != prev:
            k += 1; prev = x
        if k >= n: return f
    return None


PRESS = 3          # the auto input holds B this many frames in every 20 (from frame 10)
PRESS_LONG = 6     # input_phase()'s second look
# 'hold' (10 Nov 2026, the user's suggestion): B held for as long as one of X003's text windows is open (typing or
# waiting for a button: X003 types every frame while a button is held and turns a waiting window 20 frames after it
# began to wait, 0x060379D8), else the taps of 'taps'. A tapped window turns at the first press after it waits, so a
# run a few frames faster or slower met each window at another point of the 20-frame rhythm and the differences
# added up over a cutscene's windows to hundreds of frames that were the test's, not the game's (X007 9 Nov, X1BARRIE
# and X1DESUTO 10 Nov). Held, a window's timing depends on the game alone. 'taps': the old input everywhere
INPUT = 'hold'


def auto_buttons(h, f):
    """the auto input for frame f (see INPUT)"""
    if INPUT == 'hold':
        import npc_visit
        if npc_visit.text_state(h): return {PAD['B']}
    return {PAD['B']} if f % 20 in range(10, 10 + PRESS) else set()


def input_phase(play_orig, play_hyb, frames):
    """a run later than LATE_MAX under the auto input's 3-frame presses, played again (both runs) with B held
    PRESS_LONG frames in 20: the hybrid's lag then (frames), when it reaches the original's count of logic states within
    LATE_MAX and the values agree (speed_only), else None. play_orig(n) and play_hyb(n) play n frames (play()'s
    result). 9 Nov 2026: X007's C was 120 frames later through battle 301's level-up text, which reads the pad less
    often than every 3 frames, so the frame's phase (the C one frame earlier from frame 339) decided which presses
    counted; with presses of 4 or 6 frames the C and the original stayed within a frame over all 291 states they share,
    and the original misses short presses too at other phases."""
    global PRESS
    PRESS = PRESS_LONG
    try:
        la, _, _, ta = play_orig(frames)[:4]
        lb, _, _, tb = play_hyb(frames * 3 // 2)[:4]
    finally:
        PRESS = 3
    ca, cb = changes(la), changes(lb)
    if speed_only(ta, tb, len(ca), len(cb)) or frozen(la, lb): return None
    d = frame_lag(la, lb)
    return max(d, 0) if d is not None and d <= LATE_MAX else None


_GFS, STATE_PATH = {}, [None]


def host_blob(h, blob):
    """the state a run starts from: for the --hybrid-cue host (h.gfs_image, the image's Track 1) the state with its cached GFS
    directory pointed at that image (state_patch.gfs_dir_writes), as every state saved on another disc build needs (dcp10b,
    8 Dec 2026): a scene file the image holds larger than the saved directory says (relink.py GROW: X1BTL91, S1 X1BTL101 /
    103 / 107 / 109, S2 X1BTL209) was otherwise read only up to the old size, its grown code and the variables' new places
    cut off, and the hybrid stopped about 200 frames in: a test artifact, the game on the disc reads its own directory"""
    img = getattr(h, 'gfs_image', None)
    if not img: return blob
    k = (id(blob), img)
    if k not in _GFS:
        mb = blob if blob[:8] == b'MDFNSVST' else state_patch.load_blob(STATE_PATH[0])   # (a RASTATE holds the core's own)
        _GFS[k] = (blob, state_patch.patch(mb, state_patch.gfs_dir_writes(mb, img)[1]))
    return _GFS[k][1]


def second_core(core):
    """a copy of the core DLL under another name, so that a second Host (--hybrid-cue: another disc) runs beside the
    first in this process (Windows loads it as a module of its own, with its own state)"""
    import shutil, paths
    s = os.stat(core)
    d = os.path.join(paths.WORK, 'tmp', 'cores'); os.makedirs(d, exist_ok=True)
    out = os.path.join(d, f'{os.path.splitext(os.path.basename(core))[0]}_b_{s.st_size}_{int(s.st_mtime)}.dll')
    if not os.path.exists(out):
        tmp = f'{out}.{os.getpid()}'; shutil.copy2(core, tmp)
        try: os.replace(tmp, out)
        except OSError: os.remove(tmp)            # another process made it first and has it loaded
    return out


def calls_in_time(ga, gb, frames, slack=4, tail=150):
    """the runs' watched calls the same apart from timing: each call pairs with the same call (entry and arguments) of
    the other run within `slack` frames, and a call left over falls in the last `tail` frames, where the run is cut
    off (6 Nov 2026, the safe-flag lockstep: a sound command at frame 2864-2963 that the slower run reaches after
    frame 3000, S1 X1BOCHIM, PD X1OPMOV/X1OPPREM; a sound and a flag clear two frames apart in the other order, S1
    X1BTL120)"""
    used, j0, left = [False] * len(gb), 0, []
    for fa, *ka in ga:
        hit = None
        for j in range(j0, len(gb)):
            fb = gb[j][0]
            if fb > fa + slack: break
            if not used[j] and fb >= fa - slack and list(gb[j][1:]) == ka: hit = j; break
        if hit is None: left.append(fa)
        else:
            used[hit] = True
            while j0 < len(gb) and used[j0]: j0 += 1
    left += [gb[j][0] for j in range(len(gb)) if not used[j]]
    return all(f >= frames - tail for f in left)


def lasting_part(la, lb, run=30):
    """the first frame from which the runs' logic differs on `run` frames in a row (where they part for good), or
    None: scattered frames a timing lag or speed shows don't count"""
    n, start = 0, None
    for i, (x, y) in enumerate(zip(la, lb)):
        if x != y:
            if n == 0: start = i
            n += 1
            if n >= run: return start
        else:
            n = 0
    return None


def call_words(ga, gb, note, frames=None):
    """the log's words on the watched calls"""
    if note: return f'DIFFER: {note}'
    sa, sb = [x[1:] for x in ga], [x[1:] for x in gb]
    if sa == sb: return f'the same ({len(ga)}/{len(gb)})'
    if frames and calls_in_time(ga, gb, frames): return f'the same apart from timing ({len(ga)}/{len(gb)})'
    def sub(x, y):
        it = iter(y)
        return all(v in it for v in x)
    if sub(sa, sb) or sub(sb, sa):
        return (f'the same as a subsequence ({len(ga)}/{len(gb)}; prefix '
                + ('yes' if calls_prefix(ga, gb) else f'NO: {calls_part(ga, gb)}') + ')')
    return f'part after the logic did, as speed ({calls_part(ga, gb)})'


def part_frame(ga, gb):
    """the frame the runs' watched calls part at (the earlier of the two calls there)"""
    sa, sb = [x[1:] for x in ga], [x[1:] for x in gb]
    k = next((i for i, (x, y) in enumerate(zip(sa, sb)) if x != y), min(len(sa), len(sb)))
    fs = [g[k][0] for g in (ga, gb) if k < len(g)]
    return min(fs) if fs else None


def calls_part(ga, gb):
    """where two runs' watched calls part: 'call K of A/B: frame F ENTRY ARGS / frame F ENTRY ARGS'"""
    sa, sb = [x[1:] for x in ga], [x[1:] for x in gb]
    k = next((i for i, (x, y) in enumerate(zip(sa, sb)) if x != y), min(len(sa), len(sb)))
    show = lambda g, s: (f'frame {g[k][0]} ' + ' '.join(f'{v:X}' for v in s[k])) if k < len(s) else 'none'
    return f'call {k} of {len(sa)}/{len(sb)}: {show(ga, sa)} / {show(gb, sb)}'


def calls_prefix(ga, gb):
    """the stricter rule, reported only (6 Nov 2026, being measured): the shorter run's calls the start of the
    longer's. A planted fault leaving out a flag_set passed as speed with its calls a subsequence (one call fewer)"""
    sa, sb = [x[1:] for x in ga], [x[1:] for x in gb]
    n = min(len(sa), len(sb))
    return sa[:n] == sb[:n]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('original'); ap.add_argument('hybrid')
    ap.add_argument('base', type=lambda v: int(v, 16)); ap.add_argument('states', nargs='+')
    ap.add_argument('--frames', type=int, default=4000); ap.add_argument('--cart', default='Extended RAM (4MB)')
    ap.add_argument('--auto', action='store_true'); ap.add_argument('--show', action='store_true')
    ap.add_argument('--input', choices=['hold', 'taps'], default='hold', help='INPUT: the auto input (B held while a text window is open, or taps only)')
    ap.add_argument('--monkey', type=int, help='the same random input in both runs from this seed')
    ap.add_argument('--visit', action='store_true', help="field rooms: every talk target talked to in turn "
                    "(emu/npc_visit.py); else --auto's confirm taps")
    ap.add_argument('--freeze-rng', action='store_true')
    ap.add_argument('--counter-rng', action='store_true', help="SGL's random (0x0600E820) a counter generator in both "
                    'runs: the same number at the same call, whatever frame it is made in (counter_rng())')
    ap.add_argument('--impact-out', help="each state's result, the hybrid run's coverage and install plan as JSON "
                    '(emu/scene_lockstep.py --impact)')
    ap.add_argument('--watch', default='', help='LO-HI[,...] (hex, inclusive): more memory compared as logic (scene '
                    "files: X005's object pool 060FA000-060FC43F and the current message 06023B04-06023B05)")
    ap.add_argument('--calls', default='', help='ADDR=N[,...]: engine entries whose calls (first N argument '
                    'registers) are compared in order (the sound commands: 060128E8=1)')
    ap.add_argument('--hybrid-cue', help='the second run plays this disc image (the build on the disc, read by the '
                    'game itself) instead of CUE with HYBRID installed; HYBRID then names the file as that image has it')
    ap.add_argument('--request', type=lambda v: int(v, 0), help='a scene row asked for in both runs as each state '
                    'loads (a state before that scene file is read: with --hybrid-cue, the game loads it from each disc)')
    ap.add_argument('--scene-calls', default='', help='LO-HI:ADDR=N[,...] (hex): calls of those entries made from '
                    'code in [LO, HI) compared as --calls are, where the logic is the same (the scene\'s own matrix '
                    'calls: 0605E000-06068000:06009A64=1,06009ADC=1,06009B54=1,060055BC=3,060156F0=3)')
    ap.add_argument('--spread', type=int, default=0, metavar='N', help="a state that differs: the original and the "
                    "hybrid each played up to N times more with a small timing change (spread_perturbations(): delays "
                    "once a game frame, after every V-blank, at the slave's frame end, or once at the start), and the "
                    "difference counted only when no such change to either run removes it (spread_verdict())")
    ap.add_argument('--poison-stack', action='store_true', help="both runs with the master stack below r15 filled after "
                    "every frame (poison_stack(): SYNTHETIC; a difference that goes away comes from values the C leaves "
                    "below the stack pointer, which code reads)")
    a = ap.parse_args()
    global COUNTER_RNG, POISON_RUNS
    COUNTER_RNG = a.counter_rng
    POISON_RUNS = a.poison_stack
    global INPUT
    INPUT = a.input
    scene = None
    if a.scene_calls:
        rng, ents = a.scene_calls.split(':', 1)
        lo, hi = (int(x, 16) for x in rng.split('-'))
        scene = (lo, hi, {int(k, 16) & 0x1FFFFFFF: int(v) for k, v in (x.split('=') for x in filter(None, ents.split(',')))})
    calls = {int(k, 16) & 0x1FFFFFFF: int(v) for k, v in (x.split('=') for x in filter(None, a.calls.split(',')))}
    if a.visit and a.monkey is not None: ap.error('--visit and --monkey both choose the buttons')
    if a.visit: import npc_visit
    for r in filter(None, a.watch.split(',')):          # appended: speed_only's flag bytes stay the first three
        lo, hi = (int(x, 16) for x in r.split('-'))
        LOGIC.append((lo, hi - lo + 1))
    orig = open(a.original, 'rb').read(); hyb = open(a.hybrid, 'rb').read()
    ovl = overflow(a.hybrid)                      # the hybrid's overflow code, written into both runs' states
    funcs = packed_funcs(a.hybrid)                # packed (no overflow): installed a function's slot at a time
    from libretro_host import POKE_CORE
    core = POKE_CORE                              # writes the CPUs see (installs, the frozen seed): Host.write
    h = Host(core=core, options={'beetle_saturn_cart': a.cart})
    h.load_game(a.cue)
    hb = h
    if a.hybrid_cue:                                # the build on its own disc: nothing installed, the game loads it
        hb = Host(core=second_core(core), options={'beetle_saturn_cart': a.cart})
        hb.load_game(a.hybrid_cue)
        import x5lib
        hb.gfs_image = x5lib.track1(a.hybrid_cue)
        hyb, ovl, funcs = orig, None, None
    bad, rec, said, nwithin = 0, {}, [], 0
    def say(s):
        print(s, flush=True); said.append(s)
    for st in a.states:
        t0, said[:] = time.time(), []
        blob = blob_of(st)
        STATE_PATH[0] = st
        if ovl:                                     # cartridge RAM: Host.write can't reach it
            if blob[:7] == b'RASTATE': blob = state_patch.load_blob(st)   # the core's own state inside
            blob = state_patch.patch(blob, ovl)
        ka, kb = ([], []) if a.show else (None, None)
        va, vb = (npc_visit.Visit(), npc_visit.Visit()) if a.visit else (None, None)
        ga, gb, sa, sb = [], [], [], []
        fra, frb = ([], []) if a.spread else (None, None)      # each logic byte's frames of change (--spread)
        la, fa, _, ta = play(h, blob, orig, orig, a.base, a.frames, a.auto, ka, a.freeze_rng, a.monkey, va,
                             None, calls, ga, request=a.request, scene=scene, sgot=sa, tframes=fra)
        cv = {} if a.impact_out else None
        lb, fb, left, tb = play(hb, blob, hyb, orig, a.base, a.frames, a.auto, kb, a.freeze_rng, a.monkey, vb, cv,
                                calls, gb, funcs, request=a.request, scene=scene, sgot=sb, tframes=frb)
        ca, cb = changes(la), changes(lb)
        same_frames = sum(x == y for x, y in zip(la, lb))
        drift = next((f for f, (x, y) in enumerate(zip(fa, fb)) if x != y), None)
        ok = ca == cb
        lag = None if ok else timing_lag(la, lb)
        odd = None if ok or lag is not None else speed_only(ta, tb, len(ca), len(cb))
        stop = None if ok or lag is not None else behind(la, lb)           # in frames (11 Nov 2026), not states
        if not (ok or lag is not None) and calls and calls_behind(len(ga), len(gb)):
            stop = ', '.join(x for x in (stop, calls_behind(len(ga), len(gb))) if x)
        shifted = late = None
        if stop and not odd and not a.visit:
            # behind at the window's end, or only later? (9 Nov 2026: X007's C in battle 301 did the same turns a few
            # hundred frames later, so fewer fitted in 3,000 frames.) The hybrid gets half the window again: if it
            # reaches the original's count of logic states (and calls) by then, it is a time shift, not a stall
            ext = play(hb, blob, hyb, orig, a.base, a.frames * 3 // 2, a.auto, None, a.freeze_rng, a.monkey, None, None,
                       calls, [] if calls else None, funcs, request=a.request, scene=scene, sgot=[] if scene else None)[0]
            shifted, late, why = lag_resolve(la, ext)
            if shifted is not None:
                if not (calls and calls_behind(len(ga), len(gb))): stop = None
            elif why: stop = why
        phase = None
        if stop and not odd and not a.visit and a.auto and a.monkey is None:   # the auto input's short presses
                                                                               # missed by the frame's phase?
            sub = lambda: [] if calls else None
            d6 = input_phase(
                lambda n: play(h, blob, orig, orig, a.base, n, a.auto, None, a.freeze_rng, None, None, None, calls,
                               sub(), request=a.request, scene=scene, sgot=[] if scene else None),
                lambda n: play(hb, blob, hyb, orig, a.base, n, a.auto, None, a.freeze_rng, None, None, None, calls,
                               sub(), funcs, request=a.request, scene=scene, sgot=[] if scene else None), a.frames)
            if d6 is not None: phase, stop, late = (f'{late[0]} frames later' if late else 'behind', d6), None, None
        far = None if ok or lag is not None else ahead_words(la, lb, *((len(ga), len(gb)) if calls else ()))
        call_note = calls_differ(ga, gb, ok, la, lb) if calls else None
        # the scene's own matrix calls (what it draws where, turned how): counted where the logic is the same (9 Nov
        # 2026: X1D_SAN's ship rolled over and over with identical logic); where the logic went apart, only reported
        scene_note = calls_differ(sa, sb, True, la, lb) if scene and (ok or lag is not None) else None
        differs = (not ok and lag is None and (bool(odd) or bool(stop))) or bool(call_note) or bool(scene_note)
        within = None
        if differs and a.spread:                    # the original's own timing spread: spread_verdict()
            oruns, hruns = [], []
            for p in spread_perturbations(a.spread):     # until a delay removes the difference
                for host, module, dst in ((h, orig, oruns), (hb, hyb, hruns)):
                    g2, s2, f2 = [], [], []
                    r = play(host, blob, module, orig, a.base, a.frames, a.auto, None, a.freeze_rng, a.monkey,
                             npc_visit.Visit() if a.visit else None, None, calls, g2,
                             funcs if module is hyb and hyb is not orig else None, request=a.request, scene=scene,
                             sgot=s2, delay=p, tframes=f2)
                    dst.append((p, (r[0], r[3], f2, g2, s2)))
                within, why, spread_lines = spread_verdict((la, ta, fra, ga, sa), (lb, tb, frb, gb, sb),
                                                           hybrid_kinds(odd, stop, call_note, scene_note), odd or [],
                                                           oruns, hruns, bool(calls), bool(scene))
                if within: break
            if not within and not POISON_RUNS:      # outside: is it what the C leaves below the stack pointer?
                pr = []
                for host, module in ((h, orig), (hb, hyb)):
                    g2, s2 = [], []
                    r = play(host, blob, module, orig, a.base, a.frames, a.auto, None, a.freeze_rng, a.monkey,
                             npc_visit.Visit() if a.visit else None, None, calls, g2,
                             funcs if module is hyb and hyb is not orig else None, request=a.request, scene=scene,
                             sgot=s2, poison=True)
                    pr.append((r[0], r[3], None, g2, s2))
                k = compare_runs(pr[0], pr[1], bool(calls), bool(scene))[0]
                why += ('; with the master stack below r15 poisoned after every frame in both runs they agree: the '
                        'difference travels through values left below the stack pointer, which code reads without '
                        'having written them (--poison-stack)' if not k else
                        f'; with the master stack poisoned in both runs they still differ ({"/".join(sorted(k))})')
            if within: differs, nwithin = False, nwithin + 1
        bad += differs
        k = next((i for i, (x, y) in enumerate(zip(ca, cb)) if x != y), min(len(ca), len(cb)))
        addrs = [x for lo, n in LOGIC for x in range(lo, lo + n)]
        moved = sum(x != y for x, y in zip(ta, tb))
        verdict = ('identical' if ok else
                   f'identical apart from timing (frames {lag}: one run shows the other\'s state of a frame or two before '
                   f'or after)' if lag is not None else
                   (f'DIFFERS ({len(odd)} logic bytes take values the other run never does: '
                    + ' '.join(f'{addrs[i]:08X} {bytes(x[:6]).hex()}/{bytes(y[:6]).hex()}' for i, x, y in odd[:6]) + ')')
                   if odd else
                   f'DIFFERS (the hybrid {late[0]} frames later: it reaches the original\'s last states at frame '
                   f'{late[1]})' if stop and late else
                   f'DIFFERS (the hybrid falls behind and stays behind: {stop})' if stop else
                   f'the same values apart from speed (for each of the {moved} logic bytes whose values differ in time, '
                   f'one run\'s sequence of values is part of the other\'s'
                   + (f'; the hybrid far ahead: {far}' if far else '')
                   + (f'; the hybrid {shifted} frames later' if shifted else '')
                   + (f'; input phase: the hybrid {phase[0]} with B held {PRESS} frames in 20, {phase[1]} frames later '
                      f'with {PRESS_LONG} (a screen reading the pad less often misses short presses by the frame\'s '
                      f'phase)' if phase else '') + ')')
        if within:
            verdict = f'within the original\'s timing spread ({why}; against the reference alone: ' + verdict.replace(
                'DIFFERS', 'differs', 1) + ')'
        elif within is not None: verdict += f'; outside the original\'s timing spread ({why})'
        say(f'{os.path.basename(st)}: logic {verdict} ({len(ca)} states in order'
              + ('' if ok else f'; first difference at change {k} of {len(ca)}/{len(cb)}') + f'; equal on '
              f'{same_frames}/{a.frames} frames); all RAM ' + ('identical' if drift is None else f'drifts from frame {drift}')
              + (f'; saved inside, so left original: {" ".join(f"{x:08X}" for x in left)}' if left else '')
              + (f'; calls ' + call_words(ga, gb, call_note, len(la)) if calls else '')
              + (f'; scene matrix calls ' + call_words(sa, sb, scene_note, len(la))
                 + ('' if ok or lag is not None else ' (logic apart: not counted)') if scene else ''))
        if within is not None:
            say(f'    spread (of {a.spread} perturbations, those played by the original and the hybrid until one removes the difference): ' + '; '.join(spread_lines))
        if a.visit:
            same = [x[1:3] for x in va.log] == [x[1:3] for x in vb.log]      # the same targets, spots and outcomes
            say(f'    visit: original {va.summary()}; hybrid ' + ('the same' if same else vb.summary()))
        if a.show and not ok:
            addrs = [x for lo, n in LOGIC for x in range(lo, lo + n)]
            for f in [f for f in range(min(len(la), len(lb))) if la[f] != lb[f]][:5]:
                d = [(addrs[i], ka[f][i], kb[f][i]) for i in range(len(ka[f])) if ka[f][i] != kb[f][i]]
                say(f'    frame {f}: {len(d)} bytes (address original/hybrid): '
                    + ' '.join(f'{x:08X} {u:02X}/{v:02X}' for x, u, v in d[:16]))
        if a.impact_out:                            # after every state: a run cut short keeps the states it finished
            rec[os.path.basename(st)] = dict(lines=list(said), bad=int(differs), secs=round(time.time() - t0, 1),
                                             left=[x - a.base for x in left], **cv)
            json.dump(rec, open(a.impact_out + '.tmp', 'w'))
            os.replace(a.impact_out + '.tmp', a.impact_out)
    print(f'{len(a.states)} states, {bad} with different logic'
          + (f' ({nwithin} more within the original\'s timing spread)' if nwithin else ''))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
