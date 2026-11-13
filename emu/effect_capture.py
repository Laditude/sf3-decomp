"""Real calls of an EFFECT.BIN block's functions (tools/decomp/effects.py), for emu/funcdiff.py: each of the block's
effects fired by X046's effect test (X014's debug viewer, ENGINE_NOTES "The combat-scene test, X046") and played on
the tracing core, which records r4..r7, the 8 stack words and the return address at every function start of the
block; the state at the start of each frame with a kept call is saved (gzip).

    python -I emu/effect_capture.py BLOCK [--fire N:L[,N:L...]] [--play 1500] [--max 40] [--max-frame 2]
                                    [--state STATE] [--out DIR] [--shots]

BLOCK: the slot (6, E06). --fire: the effect numbers and levels fired, one after another, each from the viewer state:
N a spell (X014's spell table, 0x0609B0D0) at level L (0-based, the test's "Eff Lv" less one), or tT:V a special's
effect type T with variant V (X014's id 0x8000 | V << 8 | T, which the test's Eff Lv row can't reach: the level
word written 0x80 + V, so these are labelled synthetic), or xCODE an effect code exactly as a battle gives it (xB969:
number 0x69, level word 0xB9). Default: every spell whose slot is BLOCK at each of its levels,
and every effect type whose slot is BLOCK with each variant S3's special list uses (Work/data/S3/*.csv).
--state: the viewer state (default Work/runs/x046/p1_f500.state: Medion and the Assassin, X014's debug viewer open
after a combat test on the player's S3 disc). How a fire is made: the test's values written (0x0604798C: number,
level; its row 0x06048498 = 0), Saturn A held to open the effect test, released, held again: the test fires the
effect (x046_effect_fire) and closes. The effect then plays for --play frames (its tasks keep running in the viewer:
X014 ends an effect when its script goes on), then Saturn A opens the effect test again, which ends the running effect
(x014_effect_end: the block's stub 2, its clean-up), and Saturn B closes it; 300 frames more are captured.
A call is kept only while the block's code (each function's bytes, literal pools included) is in RAM at the frame's
start and end, so a call at the same address in another block (every block has the library at the same addresses)
is never taken for this block's.
Output (default Work/runs/effect/cap/E<nn>): captures.json ([{pc, args, stack, pr, frame, state, fire}], appended
per fire, at most --max per function and fire, --max-frame per function and frame), the states
<fire>_f<frame>.state.gz, fires.json (per fire: frames played, calls kept per function, block resident or not), and
with --shots a screenshot every 150 frames of each fire.
"""
import os, sys, csv, gzip, json, struct, argparse, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
from libretro_host import Host, PAD
from sf3trace import blob_of
from paths import WORK, DISC

CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'
VIEWER = os.path.join(WORK, 'runs', 'x046', 'p1_f500.state')
EFF_VALUES, EFF_ROW = 0x0604798C, 0x06048498         # X046's effect test: number, level (s16); its cursor row
BASE = 0x06048D00
TAIL = 300                                           # frames captured after the effect is ended


def default_fires(slot):
    """[(tag, number, level word)] of every spell and effect type whose EFFECT.BIN slot is `slot`"""
    d = os.path.join(WORK, 'data', 'S3')
    out = []
    for r in csv.DictReader(open(os.path.join(d, 'spells.csv'), encoding='utf-8')):
        if int(r['effect_slot']) == slot:
            n = int(r['id'], 0)
            for lv in range(max(1, int(r['levels']))):
                out.append((f's{n:02d}l{lv}', n, lv))
    types = {int(r['type']): int(r['slot']) for r in csv.DictReader(open(os.path.join(d, 'effect_types.csv')))}
    variants = {}
    for r in csv.DictReader(open(os.path.join(d, 'special_effects.csv'), encoding='utf-8')):
        t = int(r['effect_type'])
        variants.setdefault(t, set()).add(int(r['variant']))
    for t, s in sorted(types.items()):
        if s == slot:
            for v in sorted(variants.get(t, {0})):
                out.append((f't{t:02d}v{v}syn', t, 0x80 + v))
    return out


def parse_fires(spec):
    out = []
    for x in filter(None, spec.split(',')):
        if x.startswith('x'):                         # xCODE: X014's effect code as a battle has it (0xB969)
            c = int(x[1:], 16)
            out.append((f'x{c:04X}' + ('syn' if c & 0x8000 else ''), c & 0xFF, c >> 8))
            continue
        n, lv = x.split(':')
        if n.startswith('t'):
            t, v = int(n[1:]), int(lv)
            out.append((f't{t:02d}v{v}syn', t, 0x80 + v))
        else:
            out.append((f's{int(n):02d}l{int(lv)}', int(n), int(lv)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('block'); ap.add_argument('--fire', default='')
    ap.add_argument('--play', type=int, default=1500); ap.add_argument('--max', type=int, default=40)
    ap.add_argument('--max-frame', type=int, default=2); ap.add_argument('--state', default=VIEWER)
    ap.add_argument('--out'); ap.add_argument('--shots', action='store_true')
    ap.add_argument('--remap', default='', help='N[,N...]: spells whose slot in X014 table (0x0609B0D0) is written as this block before each fire '
                    '(a block no spell or type uses: a SYNTHETIC fire, the tag gets "map")')
    ap.add_argument('--cue', default=DISC[:-4] + '.cue')
    a = ap.parse_args()
    import effects
    blk = effects.bname(a.block)
    slot = int(blk[1:])
    bl = effects.Blocks()
    orig = bl.data[blk]
    funcs = bl.funcs[blk]
    spans = sorted((s, f['end']) for s, f in funcs.items())
    want = b''.join(orig[s - BASE:e - BASE] for s, e in spans)
    out = a.out or os.path.join(WORK, 'runs', 'effect', 'cap', blk)
    os.makedirs(out, exist_ok=True)
    remap = [int(x, 0) for x in a.remap.split(',') if x]
    fires = parse_fires(a.fire) if a.fire else default_fires(slot)
    if remap: fires = [(tag + 'map', n, lv) for tag, n, lv in fires]
    if not fires: sys.exit(f'{blk}: no spell or effect type uses slot {slot}: give --fire')
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    L = h.lib; L.retro_sf3trace_captures_ex.restype = C.c_size_t
    h.load_game(a.cue)
    viewer = blob_of(a.state)
    cj = os.path.join(out, 'captures.json')
    caps = json.load(open(cj)) if os.path.exists(cj) else []
    fj = os.path.join(out, 'fires.json')
    log = json.load(open(fj)) if os.path.exists(fj) else {}

    def resident():
        return b''.join(h.read(s, e - s) for s, e in spans) == want
    for tag, n, lv in fires:
        caps = [c for c in caps if c.get('fire') != tag]          # a fire captured again replaces its old calls
        h.load_state(viewer); h.run(2)
        for r_ in remap: h.write(0x0609B0D0 + 2 * r_, struct.pack('>h', slot))
        h.write(EFF_VALUES, struct.pack('>hh', n, lv)); h.write(EFF_ROW, bytes(4))
        h.buttons = {PAD['B']}; h.run(20); h.buttons = set(); h.run(20)        # Saturn A: the effect test opens
        L.retro_sf3trace_set(0)
        for w in sorted(funcs): L.retro_sf3trace_watch(w, 1)
        L.retro_sf3trace_set(4)
        k = L.retro_sf3trace_captures_ex(None, 0, 0)               # nothing left over from the last fire
        if k: L.retro_sf3trace_captures_ex((C.c_uint32 * (14 * k))(), k, 1)
        h.buttons = {PAD['B']}
        per, kept_frames, f, res_frames = {}, 0, 0, 0
        for f in range(a.play + TAIL):
            if f == 6: h.buttons = set()                          # held 6 frames: the effect fires
            if f == a.play: h.buttons = {PAD['B']}                # Saturn A: the test again, the effect ended
            if f == a.play + 20: h.buttons = set()
            if f == a.play + 80: h.buttons = {PAD['A']}           # Saturn B: the test closed
            if f == a.play + 86: h.buttons = set()
            start = h.state_bytes()
            r0 = resident()
            h.run(1)
            n_ = L.retro_sf3trace_captures_ex(None, 0, 0)
            buf = (C.c_uint32 * (14 * max(n_, 1)))()
            if n_: L.retro_sf3trace_captures_ex(buf, n_, 1)
            r1 = resident()
            res_frames += r0 and r1
            if a.shots and f % 150 == 0: h.screenshot(os.path.join(out, f'{tag}_f{f}.png'))
            if n_ and r0 and r1:
                this, keep = {}, False
                for i in range(n_):
                    pc, r4, r5, r6, r7, pr = buf[14 * i:14 * i + 6]; pc &= 0x1FFFFFFF
                    if pc not in funcs: continue
                    if per.get(pc, 0) >= a.max or this.get(pc, 0) >= a.max_frame: continue
                    per[pc] = per.get(pc, 0) + 1; this[pc] = this.get(pc, 0) + 1; keep = True
                    caps.append(dict(pc=f'{pc:08X}', args=[r4, r5, r6, r7], stack=list(buf[14 * i + 6:14 * i + 14]),
                                     pr=f'{pr:08X}', frame=f, state=f'{tag}_f{f}.state.gz', fire=tag))
                if keep:
                    with gzip.open(os.path.join(out, f'{tag}_f{f}.state.gz'), 'wb', compresslevel=1) as g: g.write(start)
                    kept_frames += 1
        L.retro_sf3trace_set(0)
        log[tag] = dict(number=n, level=lv, frames=f + 1, resident_frames=res_frames, states=kept_frames,
                        calls={f'{k:08X}': v for k, v in sorted(per.items())})
        json.dump(caps, open(cj, 'w', encoding='utf-8'), indent=0)
        json.dump(log, open(fj, 'w', encoding='utf-8'), indent=1)
        print(f'{blk} {tag}: {f + 1} frames, block resident on {res_frames}, {sum(per.values())} calls of {len(per)} '
              f'of {len(funcs)} functions kept, {kept_frames} states', flush=True)
    reached = {c['pc'] for c in caps}
    print(f'{blk}: {len(caps)} calls captured, {len(reached)} of {len(funcs)} functions reached; not: '
          + ' '.join(f'{s:08X}' for s in sorted(funcs) if f'{s:08X}' not in reached))


if __name__ == '__main__':
    main()
