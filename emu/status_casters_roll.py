"""Does a monster's status cast LAND? (5 Dec 2026, msc3.) The same cast replayed with different random seeds.

    python -I emu/status_casters_roll.py IMAGE.cue OUT --state START.state --request ROW [--force-kind5] [--seeds N] [--cart none|4mb]

Plays the battle of scene row ROW from START.state like emu/status_casters_play.py (AI vs AI; the SYNTHETIC entry of that script) until a
monster's action record names a status spell (Slow 8, Dispel 0xC, Confuse 0xD, Sleep 0xE, Charm 0xF) after the turn's own reset: the plan
is made, the cast not yet resolved. Then the emulator state is saved and the turn replayed N times from it, each time with a different
value written to 1ST's random seed (RNG_SEED 0x060FFF3C, as emu/lockstep.py holds it; the first replay keeps the seed as it was). Per
replay: the caster's MP, every change of X013's resisted flag (0x06087EA2), hit count (0x06087EB8) and the targets' status bytes
(+0x9D Slow, +0x9E Sleep, +0x9F Confuse, +0xA0 Illusion = Confuse at level 1, +0xA1 Silence, +0xA4 Charm) until the turn ends. The game's own roll (X013 x013_confuse /
x013_status_54 / x013_status_60: a roll of 1-100 above the chance for the target's luck level resists) then shows as resisted in some
replays and landed in others, in the share the luck tables give. --force-kind5 is play.py's SYNTHETIC aid (kind-5 monsters' six slots
set to 5). OUT/report.txt; OUT/landed_<seed>.png for the first replay that landed."""
import os, sys, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import status_casters_play as P

RNG_SEED, EA2, HITS = 0x060FFF3C, 0x06087EA2, 0x06087EB8


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--state', required=True); ap.add_argument('--request', type=int, required=True)
    ap.add_argument('--force-kind5', action='store_true')
    ap.add_argument('--aid-mp', action='store_true', help="SYNTHETIC aid: the status-knowing non-kind-5 monsters' (status_casters_play.OTHER) MP (+0x84) held at 99, "
                    "so a Masked Mage that cast its two damage spells has MP left for a status cast (their natural MP is 16)")
    ap.add_argument('--seeds', type=int, default=12)
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, POKE_CORE
    import lockstep
    import banks_s1test as T
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': T.CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    h.load_state(open(a.state, 'rb').read()); h.run(1)
    T.request(h, a.request); h.run(3)
    say(f'image {a.cue}; row {a.request}: SYNTHETIC entry (a scene request from {a.state}); force-kind5 {a.force_kind5}, aid-mp {a.aid_mp} (SYNTHETIC aids)')
    rec = P.rec
    cur0 = h.r32(P.CUR_UNIT)
    cur, reset, found = cur0, False, None
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = P.CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        if a.aid_mp and f % 30 == 0:
            for m in range(0x80, 0xC0):
                if h.read(rec(m) + 0x78, 1)[0] in P.OTHER and h.read(rec(m) + 0x99, 1)[0]: h.write(rec(m) + 0x84, bytes([99]))
        if a.force_kind5 and f % 30 == 0:
            for m in range(0x80, 0xC0):
                if h.read(rec(m) + 0x78, 1)[0] in P.KIND5 and h.read(rec(m) + 0x99, 1)[0]: h.write(rec(m) + 0x54, bytes([5] * 6))
        h.run(1)
        u = h.r32(P.CUR_UNIT)
        if u != cur:
            cur, reset = u, False
        if not (0x80 <= u < 0xC0 and u != cur0): continue
        ra = h.read(P.ACTION, 24)
        k = struct.unpack('>h', ra[:2])[0]
        if k in (99, -32768): reset = True
        elif reset:
            kind, sp, lv, n = struct.unpack('>hhhh', ra[:8])
            if kind == 1 and sp in P.STATUS:
                tg = [x for x in struct.unpack('>8h', ra[8:24]) if x >= 0][:max(n, 0)]
                found = (f, u, sp, lv, tg); break
    if not found:
        say(f'no monster status cast planned within {a.frames} frames'); open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n'); return 1
    f0, u, sp, lv, tg = found
    mid = h.read(rec(u) + 0x78, 1)[0]
    say(f'frame {f0}: unit {u:#x} (monster id {mid:#04x}) planned {P.STATUS[sp]} level {lv} on {[hex(x) for x in tg]}')
    blob = h.state_bytes()
    seed0 = h.read(RNG_SEED, 4)
    def units():
        return [x for x in list(range(60)) + list(range(0x80, 0xBC)) if h.read(rec(x) + 0x99, 1)[0]]
    def sbytes(x):
        return [h.read(rec(x) + o, 1)[0] for _, o in P.SBYTES]
    landed = 0
    for i in range(a.seeds):
        h.load_state(blob); h.run(1)
        seed = seed0 if i == 0 else struct.pack('>I', (struct.unpack('>I', seed0)[0] + 0x9E3779B1 * i) & 0xFFFFFFFF)
        h.write(RNG_SEED, seed)
        us = units()
        before = {x: sbytes(x) for x in us}
        mp0 = h.read(rec(u) + 0x84, 1)[0]
        ev, last, tgs = [], None, []
        for g in range(1500):
            h.buttons = lockstep.auto_buttons(h, f0 + g)
            h.run(1)
            if h.r32(P.CUR_UNIT) != u and g > 30: break
            ra = h.read(P.ACTION, 24)
            kind, sp_, lv_, n_ = struct.unpack('>hhhh', ra[:8])
            if kind == 1 and sp_ == sp and n_ > 0: tgs = [x for x in struct.unpack('>8h', ra[8:24]) if x >= 0][:n_]
            if h.r16(0x06087E8A) == sp and h.r32(0x06087E84) == u:
                st = (h.read(EA2, 1)[0], h.r16(HITS))
                if st != last: last = st; ev.append((g, st))
        after = {x: sbytes(x) for x in us}
        mp1 = h.read(rec(u) + 0x84, 1)[0]
        ch = [x for x in us if after[x] != before[x]]
        ok = any(after[x] != before[x] and any(after[x][k] > before[x][k] for k in range(len(before[x]))) for x in ch)
        landed += ok
        say(f'replay {i} seed {seed.hex()}: turn {g} frames; caster MP {mp0} -> {mp1}; targets {[hex(x) for x in tgs]}; X013 (resisted flag, hits) {ev}; '
            f'units whose status bytes (slow/sleep/confuse/illusion/silence/charm) changed: ' + ('; '.join(f'{x:#x} {before[x]} -> {after[x]}' for x in ch) or 'none')
            + ('  ** LANDED' if ok else ''))
        if ok and landed == 1:
            try: h.screenshot(os.path.join(a.out, f'landed_{i}.png'))
            except Exception: pass
    say(f'== {landed} of {a.seeds} replays landed the status; the rest resisted (X013 flag 1)')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
