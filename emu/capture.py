"""Real arguments of chosen functions during play, for emu/funcdiff.py: the tracing core records r4..r7 and the
return address at each watched function's first instruction; the state at the start of each frame with a call is kept.

    python -I emu/capture.py OUT_DIR CUE STATE ADDR[,ADDR...] [--frames 3000] [--cart "Extended RAM (4MB)"] [--auto]
                             [--max 200] [--spells SETS] [--monster-spells SETS] [--statuses P] [--hp-scale N]
                             [--levelup] [--monkey SEED] [--title] [--script "F0-F1:BTN+BTN;..."]
                             [--max-frame N]

OUT_DIR/captures.json: [{pc, args: [r4..r7], stack: [8 words at r15 on entry], pr, frame, state}] (at most --max
per function; stack: the fifth argument on, since 29 Oct 2026), the states as OUT_DIR/f<frame>.state. --auto: the AI flag on the player's units and confirm taps, as emu/lockstep.py.
--monkey SEED: no AI flag; random input from that seed instead, for the player's side (menus, the map, the free
look) that --auto play never opens: every 8 frames a direction held (half the time), confirm or cancel tapped
(28 Oct 2026, for X011's menus).
--spells, --monster-spells, --statuses, --hp-scale: loadouts as emu/autobattle.py's, so the AI casts spells whose
handlers a plain battle never reaches (status spells, levels above 1). The changes are made before each frame's
state is kept, so a captured call runs on the memory it saw.
--levelup (with --auto): the player's units' EXP (+0x95) set to 99 every 30 frames, as autobattle.py's, so every
action gains a level (X031's level-up, 29 Oct 2026).
--title: Start tapped every 120 frames as well (emu/bootstep.py --title's), for X032's menus from a boot state: the
name entry's Done (30 Oct 2026).
--script "F0-F1:BTN+BTN;...": scripted input, RetroPad names held from frame F0 to F1 (a range "F-" lasts to the end),
added to the other options' input (1 Nov 2026, for X044's viewer keys: X / Y / Z, Start's model picker).
--max-frame N: at most N calls of each function kept per frame, so that a function called in a tight loop (X044's
model load step, spun thousands of times a frame while a file loads) is captured over the frames, not used up in one.
"""
import os, sys, json, random, struct, argparse, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from sf3trace import blob_of
from autobattle import loadouts, CHARS, CHAR_REC, MONS, STATUS

CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'


def on_field(h, r): return h.read(r + 0x99, 1)[0] and h.r16(r + 0x82)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('addrs')
    ap.add_argument('--frames', type=int, default=3000); ap.add_argument('--cart', default='Extended RAM (4MB)')
    ap.add_argument('--auto', action='store_true'); ap.add_argument('--max', type=int, default=200)
    ap.add_argument('--spells', default=''); ap.add_argument('--monster-spells', default='')
    ap.add_argument('--statuses', type=int, default=0); ap.add_argument('--hp-scale', type=int, default=1)
    ap.add_argument('--monkey', type=int, help='random input from this seed (no AI flag)')
    ap.add_argument('--levelup', action='store_true', help='EXP 99 on the AI-driven units every 30 frames')
    ap.add_argument('--title', action='store_true', help='Start tapped every 120 frames as well')
    ap.add_argument('--script', default='', help='"F0-F1:BTN+BTN;...": RetroPad buttons held over frame ranges')
    ap.add_argument('--max-frame', type=int, default=0, help='at most N calls of each function kept per frame')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    script = []
    for part in filter(None, a.script.split(';')):
        rng, btn = part.split(':')
        f0, f1 = rng.split('-')
        script.append((int(f0), int(f1) if f1 else 10 ** 9, {PAD[x] for x in btn.split('+') if x}))
    watch = [int(x, 16) for x in a.addrs.split(',')]
    sets, msets = loadouts(a.spells), loadouts(a.monster_spells)
    h = Host(core=CORE, options={'beetle_saturn_cart': a.cart})
    L = h.lib; L.retro_sf3trace_captures_ex.restype = C.c_size_t
    h.load_game(a.cue); h.load_state(blob_of(a.state))
    for w in watch: L.retro_sf3trace_watch(w, 1)
    L.retro_sf3trace_set(4)
    caps, per = [], {w: 0 for w in watch}
    given, mgiven, rnd = {}, {}, random.Random(1)
    for i in range(0x3C):                                  # monsters: longer battles, casters' loadouts
        r = MONS + 0xB0 * i
        if not (h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] != 0): continue
        if a.hp_scale > 1:
            mx = min(999, h.r16(r + 0x10) * a.hp_scale)
            h.write(r + 0x10, struct.pack('>H', mx)); h.write(r + 0x82, struct.pack('>H', mx))
        if msets and any(h.read(r + 0x24, 6)[0::2]):
            s = msets[len(mgiven) % len(msets)]; mgiven[0x80 + i] = s
            h.write(r + 0x24, bytes(b for p in s for b in p))
    mk, held = random.Random(a.monkey), set()
    for f in range(a.frames):
        if a.monkey is not None and f % 8 == 0:              # the next input: a direction held or a button tapped
            k = mk.random()
            held = ({PAD[mk.choice(('UP', 'DOWN', 'LEFT', 'RIGHT'))]} if k < 0.5 else {PAD['B']} if k < 0.85
                    else {PAD['A']})
        if a.statuses and f % 300 == 150:
            for r in [CHARS + CHAR_REC * c for c in range(60)] + [MONS + 0xB0 * i for i in range(0x3C)]:
                if not on_field(h, r) or rnd.randrange(100) >= a.statuses: continue
                o = rnd.choice(STATUS)
                h.write(r + o, bytes([h.read(r + o, 1)[0] | 1 if o == 0xA6 else rnd.randint(1, 3)]))
        if a.auto and f % 30 == 0:
            for cid in range(60):
                r = CHARS + CHAR_REC * cid
                if not (on_field(h, r) and h.read(r + 0x97, 1)[0] == 0): continue
                h.write(r + 0x96, b'\x01')
                if a.levelup: h.write(r + 0x95, bytes([99]))
                if sets:
                    if cid not in given:
                        s = sets[len(given) % len(sets)]; given[cid] = s
                        h.write(r + 0x24, bytes(b for p in s for b in p))
                    h.write(r + 0x84, h.read(r + 0x12, 1))
            for m in mgiven:                               # casters keep their MP
                r = MONS + 0xB0 * (m - 0x80)
                h.write(r + 0x84, bytes([max(h.read(r + 0x12, 1)[0], 60)]))
        start = h.state_bytes()
        h.buttons = {PAD['B']} if a.auto and f % 20 in range(10, 13) else set()
        if a.monkey is not None:
            h.buttons = held if (PAD['B'] not in held and PAD['A'] not in held) or f % 8 < 3 else set()
        if a.title and f % 120 in range(60, 64): h.buttons = h.buttons | {PAD['START']}
        for f0, f1, b in script:
            if f0 <= f <= f1: h.buttons = h.buttons | b
        h.run(1)
        n = L.retro_sf3trace_captures_ex(None, 0, 0)
        if not n: continue
        buf = (C.c_uint32 * (14 * n))(); L.retro_sf3trace_captures_ex(buf, n, 1)
        kept, this = False, {}
        for i in range(n):
            pc, r4, r5, r6, r7, pr = buf[14 * i:14 * i + 6]; pc &= 0x1FFFFFFF
            if per.get(pc, a.max) >= a.max: continue
            if a.max_frame and this.get(pc, 0) >= a.max_frame: continue
            per[pc] += 1; this[pc] = this.get(pc, 0) + 1; kept = True
            caps.append(dict(pc=f'{pc:08X}', args=[r4, r5, r6, r7], stack=list(buf[14 * i + 6:14 * i + 14]),
                             pr=f'{pr:08X}', frame=f, state=f'f{f}.state'))
        if kept:
            open(os.path.join(a.out, f'f{f}.state'), 'wb').write(start)
        if all(v >= a.max for v in per.values()): break
    L.retro_sf3trace_set(0)
    json.dump(caps, open(os.path.join(a.out, 'captures.json'), 'w', encoding='utf-8'), indent=0)
    print(f'{len(caps)} calls captured: ' + ', '.join(f'{w:08X} x{per[w]}' for w in watch))
    if given or mgiven:
        print('loadouts:', {f'{c:#x}': s for c, s in {**given, **mgiven}.items()})


if __name__ == '__main__':
    main()
