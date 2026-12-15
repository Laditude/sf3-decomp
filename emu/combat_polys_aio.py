"""The combat polygon raise (OPT_COMBAT_POLYS_552; 15 Dec 2026, the owner's sheet answer WP1 A "A), if stable") in real play on an
all-in-one Definitive image built with it (tools/builder/build.py definitive --enable combat-polys-552): S1's, S2's, S3's and the
PD's combats all run S3's X014, so each scenario's battles are played.

    python -I emu/combat_polys_aio.py IMAGE.cue OUT (--save SAVES.bin --name SFORCE31_09 [--scenario 1] | --state MAP.state) [--layout 552|orig]
                                      [--pad N --pad-side 0|1] [--scenes 6] [--battle 30000] [--vdp1-every 30] [--cart none|4mb]

One of the owner's real saves that lies inside a battle is the only file in the internal memory; power-on, the title, Start,
Gabriel's room, Load, the file (emu/usave_real.py boot_continue / after_load, as emu/grown_battles_play.py): the battle resumes.
Aids (as grown_battles_play): every 30 frames each force member on the field gets the AI flag (emu/cart_play.py ai_force), confirm
tapped. --pad N: SYNTHETIC: in each combat scene, side --pad-side's model padded at X014's load step 4 to N polygons
(emu/poly_limit_test.py pad_pre: zero-area copies of its first polygon, tables in scratch work RAM: --scratch when it is zero,
else the first zero run above X014's combat area; checked unchanged at the scene's end, then zeroed again), so that S1's, S2's and the PD's combats get a model over 512 (their own models are all under).
Per combat scene (X013's first bytes no longer its code until they are again): its frames, attacker and target; X014's layout
words (shade, records, parts, sprite effects, the stage ramp) against --layout; each side's ramp (+76) and first record (+78);
each model as its load ended (unit, model id, polygons of all variants, distinct colour records numbered); every --vdp1-every
frames a state whose VDP1 command list gives the gouraud handles drawn (inside the layout's records and ramps; -1 when the list
had no end) and the master CPU's PC against the image's exception handlers (emu/crash_handlers.py). A scene longer than 6,000
frames is a problem (a hang). OUT/report.txt: the lines and VERDICT PASS / FAIL (exit 0 / 1)."""
import os, sys, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import options_play as O                                        # noqa: E402
import cart_play as CP                                          # noqa: E402
import usave_real as US                                         # noqa: E402
import crash_handlers                                           # noqa: E402
from paths import WORK                                          # noqa: E402
import combat_polys_watch as W                                  # noqa: E402
from poly_limit_test import pad_pre, pad_changes, pad_need, PAD_TABLES, disc_module    # noqa: E402

LONG = 6000


class Run(O.Run):
    """options_play.Run with the cartridge the image's build target needs (the .sf3sync.json beside it: target "cart" = the 4 MB
    cartridge, as emu/tfx_play.py on the tfx1 image)"""
    def __init__(self, cue, out, tag, raw, cart):
        from libretro_host import Host, POKE_CORE
        self.cue, self.out, self.tag = cue, out, tag
        self.saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
        self.bkr = os.path.join(self.saves, os.path.splitext(os.path.basename(cue))[0] + '.bkr')
        open(self.bkr, 'wb').write(raw)
        self.h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)' if cart == '4mb' else 'None'}, saves=self.saves)
        self.h.load_game(cue)
        self.frame, self.k = 0, 0


def zero_run(h, need, avoid=(), lo=0x060C0100, hi=0x06100000):
    """the first 256-aligned address in high work RAM above X014's combat area with need + 512 zero bytes around it (256 before,
    256 after), or None. Zero at the pad is no proof the game leaves it alone: the scene's end checks the tables unchanged"""
    ram = h.read(lo, hi - lo)
    run = 0
    for i in range(0, len(ram), 4):
        run = run + 4 if not ram[i] | ram[i + 1] | ram[i + 2] | ram[i + 3] else 0
        if run >= need + 512:
            start = lo + i + 4 - run + 256
            start = (start + 0xFF) & ~0xFF
            if start + need + 256 <= lo + i + 4 and not any(start < b and a < start + need for a, b in avoid): return start
    return None


CART_TAIL = 0x227F0000      # cart_map.h CART_FREE_ADDR: the cartridge's free tail, 64 KB
# (15 Dec 2026, job cp552_aio_smoke6) the pad's tables start past cart_setup()'s probe (cart_map.h: 0x12345678 written and read
# back at 0x227F0000, 0x9ABCDEF0 at 0x227FFFFC; the tfx1 image runs it) and end before its last word
PAD_AT, PAD_ROOM = CART_TAIL + 0x100, 0x10000 - 0x200


class CartHost:
    """(15 Dec 2026, 17:4x; job cp552_s1p: "227F0000 is not work RAM") the host with the 4 MB cartridge (bus 0x22400000-0x227FFFFF)
    readable and writable, for the SYNTHETIC pad's tables in its free tail; everything else is the host's. Host.read and Host.write
    map work RAM only. Writes: the poke core's retro_sf3trace_poke (mednafen ss.cpp CheatMemWrite through the fast map, where
    cart/extram.c maps the cartridge writable, the CPUs' caches updated). Reads: from the state (mednafen state.c SubWrite: section
    "CART_EXTRAM", entries "LO" for 0x22400000-0x225FFFFF and "HI" for 0x22600000-0x227FFFFF, each a length byte, the name, a
    32-bit little-endian size 0x200000 and the uint16 words as stored, little-endian here: bus byte k at k ^ 1)"""
    def __init__(self, h):
        self.h = h
        if getattr(h, '_poke', None) is None: raise RuntimeError('CartHost needs the poke core (libretro_host.POKE_CORE)')

    def __getattr__(self, k):
        return getattr(self.h, k)

    @staticmethod
    def cart(addr):
        return 0x02400000 <= (addr & 0x0FFFFFFF) < 0x02800000

    def _half(self, blob, name):
        i = blob.find(b'CART_EXTRAM')
        if i < 0: raise RuntimeError('no CART_EXTRAM section in the state (no cartridge?)')
        tag = bytes([len(name)]) + name + struct.pack('<I', 0x200000)
        j = blob.find(tag, i)
        if j < 0: raise RuntimeError(f'no {name!r} entry in the state\'s CART_EXTRAM')
        return j + len(tag)

    def read(self, addr, n):
        if not self.cart(addr): return self.h.read(addr, n)
        a = addr & 0x0FFFFFFF
        if not self.cart(a + n - 1): raise ValueError(f'{addr:08X}+{n} leaves the cartridge')
        blob = self.h.state_bytes()
        out = bytearray(n)
        for half, lo in ((b'LO', 0x02400000), (b'HI', 0x02600000)):
            if a + n <= lo or a >= lo + 0x200000: continue
            d = self._half(blob, half)
            for k in range(max(a, lo), min(a + n, lo + 0x200000)):
                out[k - a] = blob[d + ((k - lo) ^ 1)]
        return bytes(out)

    def write(self, addr, data):
        if not self.cart(addr): return self.h.write(addr, data)
        self.h._poke(addr & 0x0FFFFFFF, bytes(data), len(data))

    def r32(self, addr):
        return struct.unpack('>I', self.read(addr, 4))[0] if self.cart(addr) else self.h.r32(addr)

    def r16(self, addr):
        return struct.unpack('>H', self.read(addr, 2))[0] if self.cart(addr) else self.h.r16(addr)


def target_cart(cue):
    import json
    p = os.path.splitext(cue)[0] + '.sf3sync.json'
    try: return '4mb' if json.load(open(p, encoding='utf-8')).get('target') == 'cart' else 'none'
    except (OSError, ValueError): return 'none'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--save'); ap.add_argument('--name')
    ap.add_argument('--state', help='start from this battle-map state instead of loading a save (the PD Standalone: emu/pd_stage_test.py '
                    'map.state, its battle entered on IMAGE from power-on, so X014 is the image\'s)')
    ap.add_argument('--saves-dir', default=os.path.join(WORK, 'saves'))
    ap.add_argument('--scenario', type=int, default=1)
    ap.add_argument('--layout', choices=('orig', '552'), default='552')
    ap.add_argument('--pad', type=int, default=0); ap.add_argument('--pad-side', type=int, default=1)
    ap.add_argument('--scratch', type=lambda s: int(s, 0), default=0x060F0100)
    ap.add_argument('--scenes', type=int, default=6); ap.add_argument('--battle', type=int, default=30000)
    ap.add_argument('--vdp1-every', type=int, default=30)
    ap.add_argument('--frames', type=int, default=30000)         # (usave_real's limits)
    ap.add_argument('--cart', choices=('none', '4mb'), help='default: the image\'s build target (its .sf3sync.json)')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    lay = W.LAYOUT[a.layout]
    O.say(f'image {a.image}; layout checked: {"COMBAT_POLYS_552" if a.layout == "552" else "the original"}' +
          (f'; SYNTHETIC: side {a.pad_side}\'s model padded to {a.pad} polygons in every scene' if a.pad else ''))
    cart = a.cart or target_cart(a.image)
    O.say(f'cartridge: {cart}')
    if a.state:
        r = Run(a.image, a.out, 'p', O.P.bram_image([]), cart)
        r.h.load_state(a.state)
        O.say(f'from the state {a.state}')
    else:
        CP.SAVES = os.path.relpath(os.path.join(a.saves_dir, a.save), WORK).replace('\\', '/')
        f = CP.owner_file(a.name)
        want = CP.scene_of(f)
        O.say(f'the owner\'s real save {a.save}: {a.name} scene {want}')
        r = Run(a.image, a.out, 'p', CP.memory(f), cart)
        fr, rows = US.boot_continue(r, a, 'load', 3 if a.scenario == 3 else 1)
        O.check(fr is not None, f'the Load list reached ({rows[:2]})')
        if fr is None: return finish(a)
        sc_ = US.after_load(r, 'load', want, a)
        O.check(sc_ == want, f'{a.name} loaded into its scene ({sc_} vs {want})')
        if sc_ is None: return finish(a)
    h = r.h
    handlers = crash_handlers.fault_ranges(h.read)
    code = h.read(W.X013, 16)
    # (15 Dec 2026, job cp552_aio_smoke2) X014's words mean something only while X014 is in memory: before the battle's preload
    # 0x0609A524 is another module's (a junk "load" opened scene 1 at frame 3571); its first 16 bytes against the image's X014.BIN
    x014_head = disc_module(a.image)[:16]

    def live():
        """X014 in memory AND set up for combat: its code there and its records word one of the two layouts' (x014_models_init sets
        it in the combat's set-up; X014 stays resident on the battle map, its data junk before the first combat: smoke3's 0x0D110D0D)"""
        return h.read(0x06088000, 16) == x014_head and h.r32(0x0609A520) in (0x060B6000, 0x060B5F40)
    snap = os.path.join(a.out, '_vdp1.state')
    r.shot('battle')
    problems, scenes, sc, inside, info = [], 0, None, False, ''

    def close(fr_):
        n = fr_ - sc['start']
        O.say(f'{info}: {n} frames')
        w = sc['words']
        if sc.get('late'):
            O.say('    no frame saw this scene\'s model load (inside one frame, e.g. read from the cache): the words and sides read during the scene')
        if w is None:
            problems.append(f'{info}: X014\'s model load never started')
        else:
            O.say('    words: ' + ', '.join(f'{k} 0x{v:08X}' if k != 'stage ramp' else f'{k} 0x{v:04X}' for k, v in w.items()))
            problems.extend(f'{info}: {k} 0x{v:X}, not 0x{lay[k]:X}' for k, v in w.items() if v != lay[k])
        O.say('    sides as loaded (+76 ramp, +78 first record): ' + ', '.join(f'side {s}: 0x{x:04X} 0x{b:04X}' for s, (x, b) in sorted(sc['sides'].items())))
        if not sc['sides']: problems.append(f'{info}: no model load ended')
        problems.extend(f'{info}: side {s} +76 0x{x:X} +78 0x{b:X}' for s, (x, b) in sc['sides'].items() if x not in lay['ramps'] or b not in lay['firsts'])
        O.say('    models as loaded (side: unit, model id, polygons of all variants, records numbered): ' +
              ', '.join(f'side {s}: {u}, 0x{mid:04X}, {p}, {rc}' for s, (u, mid, p, rc) in sorted(sc['models'].items())))
        if sc['pad']: O.say(f'    SYNTHETIC pad: {sc["pad"]}')
        hs = sc['handles']
        O.say(f'    gouraud handles drawn ({sc["snaps"]} VDP1 snapshots): {W.fmt(hs, 4)}')
        lo, hi = lay['handles']
        odd = {x for x in hs if not (lo <= x < hi or x >= 0xFF00)}
        if odd: problems.append(f'{info}: gouraud handles outside the layout: {W.fmt(odd, 4)}')
        if sc['faults']: problems.append(f'{info}: fault PCs {sc["faults"]}')
        if sc['scratch'] is not None:
            at, need, tabs, was = sc['scratch']
            bad = pad_changes(CartHost(h), was, tabs)
            if bad:
                O.say(f'    NOT VALID: {len(bad)} bytes of the SYNTHETIC pad\'s tables at 0x{at:08X} changed in this scene other than the '
                      f'game\'s own attribute rewrites (a test fault, not counted as a padded scene; the next scenes avoid '
                      f'0x{at:08X}-0x{at + need:08X})')
                # (15 Dec 2026, job cp552_s1r scene 5: 228 bytes for a 228-polygon list) which field of the 12-byte attribute changed
                where = {}
                for addr, w0, w1 in bad:
                    t_ = next(((x, rec) for x, n_, rec, _ in tabs if x <= addr < x + n_), None)
                    key = (f'{"attribute" if t_[1] else "polygon"} +{(addr - t_[0]) % (t_[1] or 20)}' if t_ else f'0x{addr:08X}')
                    where[key] = where.get(key, 0) + 1
                O.say(f'    changed (field of the 12-byte attribute or 20-byte polygon: bytes): {dict(sorted(where.items()))}; first: '
                      + ', '.join(f'0x{a_:08X} {w0:02X}->{w1:02X}' for a_, w0, w1 in bad[:6]))
                burned.append((at, at + need)); sc['pad_ok'] = False
            else:
                O.say(f'    the pad\'s tables 0x{at:08X}-0x{at + need:08X} as written at the scene\'s end, but for the game\'s own '
                      f'attribute rewrites (texture base, mode bits, record numbers)')
                sc['pad_ok'] = True
            CartHost(h).write(at, bytes(need))                  # zero again, as found (the cartridge tail: CartHost)
        if n > LONG: problems.append(f'{info}: {n} frames (longer than {LONG}: a hang?)')
        sc['frames'] = n

    lens, pads, burned = [], 0, []
    # (15 Dec 2026, job cp552_aio_smoke) a scene opens at the first of: X014's model load starting (the near side's load starts a few
    # frames before X013's code is replaced: poly runs f944 against the watch's scene start f950) or X013's first bytes changing; it
    # closes once X013 has changed and is its code again. Every frame of it is sampled (the screenshot no longer skips 150 frames)
    seen = False
    for k in range(a.battle):
        if k % 30 == 0: CP.ai_force(h)
        r.run(1, ('B',) if k % 20 in range(10, 13) else ())
        now = h.read(W.X013, 16) != code
        st0 = h.r16(W.STEP) if live() else 0
        if (now or st0 != 0) and not inside:
            if scenes >= a.scenes: break
            scenes += 1; inside = True; seen = now
            info = (f'scene {scenes} (frame {r.frame}, opened by {"X013" if now else "a model load"}): attacker {h.r32(W.ATTACKER)}, '
                    f'target {h.r32(W.TARGET)}')
            sc = {'start': r.frame, 'words': None, 'sides': {}, 'handles': set(), 'faults': [], 'snaps': 0, 'models': {},
                  'step': 0, 'pad': None, 'scratch': None}
        if inside and now: seen = True
        if inside and seen and not now:
            close(r.frame); lens.append(sc['frames']); inside = False
            pads += 1 if sc.get('pad_ok') else 0
            continue
        if inside and not seen and r.frame - sc['start'] > 1200:
            problems.append(f'{info}: a model load but X013 not replaced within 1,200 frames')
            close(r.frame); inside = False; continue
        if not inside:
            if k % 600 == 0 and k: O.say(f'frame {r.frame}: on the map, where {r.where()}, scenes {scenes}')
            continue
        if scenes <= 3 and r.frame - sc['start'] == 150: r.shot(f'combat_{scenes}')
        st = h.r16(W.STEP) if live() else 0
        if sc['words'] is None and st != 0:
            sc['words'] = {kk: h.r32(ad) for kk, ad in W.WORDS}; sc['words']['stage ramp'] = h.r16(0x0609D2BA)
        # the pad: after the model data's read has ended (its read record's state 0: s1st_load_state, LOAD_REC(handle) + 24) and before
        # step 5 makes its offsets addresses (step 3, 4 or 5 = case 5 not yet run). The Definitive's faster loads can pass step 4
        # inside one frame, so any of the three
        hd = h.r16(0x0609A542)
        if 3 <= st <= 5 and a.pad and sc['pad'] is None and hd <= 15 and h.r32(0x06024400 + hd * 32 + 24) == 0:
            m = h.r32(W.MODEL)
            if (h.r16(m + 78) != 0xFA00) == bool(a.pad_side):
                need = pad_need(h, a.pad) or a.pad * 32 + 64      # (cp552) the tables' real size: list 0 and the added polygons
                # (15 Dec 2026, job cp552_aio_smoke3: a zero run at 0x060D4F00 was the game's in the Definitive, 1,495 bytes rewritten)
                # first the side's own model buffer past its model data: 0x8000 bytes at *0x0609CF94 (0x06070000 / 0x06078000), the
                # data the header's part 2 (size at 0x0609D2C0 + 2 x 16 + 8); nothing but the side's next load writes there
                buf, used_ = h.r32(0x0609CF94), h.r32(0x0609D2E8)
                # (15 Dec 2026, 17:3x) the cartridge's free tail (decomp/include/cart_map.h CART_FREE_ADDR 0x227F0000-0x227FFFFF, 64 KB):
                # work RAM has no room the Definitive leaves alone in a combat. Zero runs (0x060D4F00, smoke3 / smoke4) and the side's
                # model buffer past its data (0x0607D800, cp552_s1p: s1st_heap reuses 0x06070000-0x06087FFF) were both rewritten in
                # the scene. Only with the 4 MB cartridge (the all-in-one's target); none: no pad
                at = PAD_AT if cart == '4mb' and need <= PAD_ROOM and not any(CartHost(h).read(PAD_AT, need)) else None
                if at is None:
                    sc['pad'] = (f'not done: no cartridge, or the cartridge tail 0x{PAD_AT:08X} not zero for {need} bytes'
                                 ); O.say(f'    SYNTHETIC pad {sc["pad"]}')
                else:
                    total = pad_pre(CartHost(h), a.pad, at, O.say)
                    sc['pad'] = (f'side {a.pad_side} model {m:08X} to {total} polygons at step {st}, tables at 0x{at:08X} (the 4 MB cartridge, its free tail)' if total
                                 else f'not done: the buffer was not as expected at step {st}')
                    tabs = list(PAD_TABLES)
                    sc['scratch'] = (at, need, tabs, [(x, CartHost(h).read(x, n)) for x, n, _, _ in tabs]) if total else None
        if st == 0 and sc['step']:
            W.loaded(h, sc['models'], sc['sides'])
        sc['step'] = st
        if (r.frame - sc['start']) % a.vdp1_every == a.vdp1_every - 1:
            # (15 Dec 2026, job cp552_m4 scene 18) a scene whose load no frame saw (inside one frame, from the read cache): the words
            # and both sides read during the scene
            if live() and r.frame - sc['start'] >= 60:
                if sc['words'] is None:
                    sc['words'] = {kk: h.r32(ad) for kk, ad in W.WORDS}; sc['words']['stage ramp'] = h.r16(0x0609D2BA); sc['late'] = True
                if not sc['sides']:
                    W.loaded(h, sc['models'], sc['sides']); sc['late'] = True
            h.save_state(snap)
            used, _, pc = W.vdp1_look(snap)
            sc['handles'] |= used; sc['snaps'] += 1
            if any(lo <= pc < hi for lo, hi in handlers): sc['faults'].append(f'f{r.frame} 0x{pc:08X}')
        if r.frame - sc['start'] > LONG + 600:
            close(r.frame); inside = False; break
    if os.path.exists(snap): os.remove(snap)
    r.shot('end')
    O.say(f'{scenes} combat scenes; frames per scene {lens}; where {r.where()}')
    O.check(scenes >= 1, 'at least one combat scene played')
    if a.pad:
        O.check(pads > 0, f'SYNTHETIC: {pads} scenes had side {a.pad_side}\'s model padded to {a.pad} polygons with the pad\'s tables untouched')
    for p in problems: O.say('PROBLEM: ' + p)
    O.check(not problems, f'no problem in {scenes} scenes')
    h.save_state(os.path.join(a.out, 'end.state'))
    return finish(a)


def finish(a):
    ok = bool(O.checks) and all(O.checks)
    O.say('VERDICT: ' + ('PASS' if ok else 'FAIL'))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
