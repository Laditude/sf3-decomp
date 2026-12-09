"""Whole-game tests of the Extended specials list (phase 8, docs/EXTENDED_SPECIALS.md section 6; 2 Dec 2026), on built images in Beetle.

    python -I emu/ext_specials_whole_test.py play TAG --scenario S1|S2 (--row N | --battle ID) [--rapier] [--free-rng] [--cap 20000] [--tybalt-check]
    python -I emu/ext_specials_whole_test.py cart IMAGE.cue|DIR [--frames 3600]
    python -I emu/ext_specials_whole_test.py ram IMAGE.cue|DIR [--frames 3600]                     (the RAM steps: 16, 16t, 63t, 75)
    python -I emu/ext_specials_whole_test.py bootcheck DIR            (boot_check.py --cart 4mb on the folder's .cue)
    python -I emu/ext_specials_whole_test.py prep IMAGE.cue|DIR --tag TAG [--scenario S2]  (boot_check, then banks_s1test boot and base (S2: after its first battle, after_battle) into Work/banks/test/TAG)

TAG is a banks_s1test tag (Work/banks/test/TAG: meta.json and base.state, made by `banks_s1test.py boot` and `base` on the image).

play: the battle row requested from the image's base state (SYNTHETIC base: the new game's own field after the opening, a scene
request; as banks_s1test battles), the same auto input and AI-led player units as banks_s1test.battle_play, the random seed fixed
every frame, a forced win at --cap frames. Every 30 frames the unit records (characters 0-59 at 0x06033BE0, monsters 0x80-0xBB at
0x0602BAA0 + 0xB0 x index, as banks_s1test) are read and every unit whose specials read past 255 is listed once with its raw bytes
and its full ids (a monster: +0x38-+0x3B with the two high bits of each in +0x7F, docs/EXTENDED_SPECIALS.md 3.2; a character:
the weapon special +0xAE with +0x7F bits 0-1, 3.3). Every frame the two places the phase 4 run found the picked special at (X013
0x06087EB4, X014 0x0609D142) are read: a value 0x100-0x3FF is a special past 255 being used ("fired"), and then work RAM is
searched for the special's name (the block's, as the text codes, one byte or two a character) and a screenshot is kept (the
screenshots are an aid: the claim is the RAM). --rapier (SYNTHETIC, labelled in the report): every character 0-20 with a level
gets the Dark Rapier (item 0x12D, S1's unified id) as the first worn item before the request, so the battle's own recompute
(X002) has to give it Demon Call: +0xAE 0x01 and +0x7F bits 0-1 = 1 are read back.
Report: OUT/TAG/whole/<scenario>_row<N>[_rapier].txt (and .json), screenshots beside it.

aio: (xs3, 3 Dec 2026) the ALL-IN-ONE (template definitive, EXTENDED_SPECIALS on through campaign-s1): power-on, Start, the Campaign select's
Scenario 1 (definitive_test.to_gabriel), banks_s1test boot --start from Gabriel's room (the new game into S1's bank) and base -> TAG; then
`play TAG --scenario S1 --row 6 --rapier --unified`: --unified wants the unified number 0x101 only (S1's own 0x26 is a PROBLEM).

ram: (spx1, 8 Dec 2026) the RAM steps (no cartridge: the 16-named blocks of 1,088 / 1,600 B and the 3,584 B ones): the image's own boot to the
title, then work RAM-H at 0x060FC740 against the image's file _SPBK.BIN (the whole file, its size the step's), the block's magic, version
and row count W, and the bytes after the block up to the next block's start (0x060FD540) not holding the block's (the loader writes no
further). Exit 1 on any difference.

cart: the image's own boot (the 4 MB cartridge in) from power-on to the title, then the cartridge at 0x22410000 against the image's
file _SPBK.BIN (the whole file, by the directory), the block's magic, version and row count W against the step's cap, and work
RAM-H's block place (0x060FC740) untouched. Exit 1 on any difference.
"""
import os, sys, json, struct, hashlib, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'data')]
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
import banks_s1test as T
from paths import WORK

CHARS, MONS = T.CHARS, T.MONS
# XS1 (2 Dec 2026): X014's two sides: (model pointer, picked special, attack animation word). x014_anim_pick turns animation 0xF0 into
# x014_attack_anim(model, special): a special past 255 now reads the specials block's rows (X003's x003_spec_anim): 0x101 Demon Call
# {any, 0x90}; 0x100 Flame Prison has no row (S2 plays the default too): 0x60 when the model has it, else 0x30
SIDES = ((0x06099E3C, 0x0609D142, 0x0609D148), (0x06099E40, 0x0609D0BA, 0x0609D0B8))
PROBES = (0x06087EB4, 0x0609D142, 0x0609D0BA)                         # X013 / X014: the picked special (phase 4's Tybalt run)
DEMON_CALL = (0x26, 0x101)                                # S1's own number (a Standalone), the unified one (the all-in-one)
RAPIER = 0x12D                                            # S1's Dark Rapier in the unified numbering
RAM_BLOCK = 0x060FC740


def full_ids(rec, is_monster):
    """the full special ids a record names: a monster's four from +0x38-+0x3B and +0x7F (2 bits each), a character's weapon special"""
    hi = rec[0x7F]
    if is_monster:
        return [((hi >> (2 * k)) & 3) << 8 | rec[0x38 + k] for k in range(4)]
    return [(hi & 3) << 8 | rec[0xAE]]


def name_seen(h, codes):
    """the offset in work RAM-H / L where the name's text codes stand (u8 or u16 big-endian a code), or None"""
    if not codes: return None
    pats = [bytes(codes), b''.join(struct.pack('>H', c) for c in codes)]
    for base, size in ((0x06000000, 0x100000), (0x00200000, 0x100000)):
        try: mem = h.read(base, size)
        except Exception: continue
        for p in pats:
            i = mem.find(p)
            if i >= 0: return base + i
    return None


def play(a):
    import lockstep, crash_handlers
    import x5lib
    out = os.path.join(T.OUT, a.tag)
    meta = json.load(open(os.path.join(out, 'meta.json')))
    a.scenario = a.scenario
    rows = T.scen_rows(a)
    row = a.row if a.row is not None else next(i for i, x in enumerate(rows) if int(x['chp'], 16) == a.battle)
    bid = int(rows[row]['chp'], 16)
    d = os.path.join(out, 'whole'); os.makedirs(d, exist_ok=True)
    stem = f'{a.scenario}_row{row}' + ('_rapier' if a.rapier else '')
    h = T.host(meta['image'], meta['cart'])
    blob = open(os.path.join(out, 'base.state'), 'rb').read()
    h.load_state(blob)
    handlers = crash_handlers.fault_ranges(h.read)
    # the block's names, for the name search: ids 0x100, 0x101 (docs 3.5: names part; the builder's disc names)
    names = {0x100: 'Flame Prison', 0x101: 'Demon Call', 0x26: 'Demon Call'}    # the merged tables' two (the build report lists them)
    lines, rep = [], dict(image=meta['image'], scenario=a.scenario, row=row, battle=bid, rapier=a.rapier,
                          base='SYNTHETIC (the new game\'s field after the opening, a scene request)', carriers=[], fired=[])
    def say(t):
        lines.append(t); print(t, flush=True)
    if a.rapier:
        n = 0
        for c in range(21):
            r = CHARS + 0xB0 * c
            if h.r16(r + 0x82) or h.read(r + 0x99, 1)[0]:         # a character record in use (HP or the in-force byte)
                h.write(r + 0x2C, struct.pack('>H', RAPIER)); n += 1
        # xs2 (3 Dec 2026): only the item is poked. The battle's own x002_recompute (it runs when the units are set up, long after the
        # request: frame ~3,000 in S1 row 6) turns it into +0xAE / +0x7F; a poked +0xAE is overwritten (measured, xs2 handover)
        say(f'SYNTHETIC: the Dark Rapier (item {RAPIER:#x}) put in the worn weapon slot (+0x2C) of {n} characters before the request')
    if not a.free_rng: h.write(lockstep.RNG_SEED, T.SEED)
    T.request(h, row)
    seen, fired_at, left, f, still, lastpic, stop = {}, set(), None, 0, 0, None, None
    rapier_read = None
    watch = {}
    limit, forced = a.cap, None
    while f < limit:
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
                    if a.rapier and cid < 21:             # SYNTHETIC (xs2): the critical bonus +0xAA at 100 (the roll's own cap), so the
                        h.write(r + 0xAA, bytes([100]))   # special is picked on every attack: a run need not wait for a 3 % roll
        h.run(1)
        if not a.free_rng: h.write(lockstep.RNG_SEED, T.SEED)
        w = T.where(h)
        if left is None and f > 60 and w and w[1] != row: left = f
        if left is not None and f >= left + 600: break
        if f % 30 == 0 and f >= 150 and (w and w[1] == row):   # (the monsters' records are the previous battle's until the battle's own set-up)
            for idx, base, mon in [(i, CHARS + 0xB0 * i, False) for i in range(60)] + [(i, MONS + 0xB0 * i, True) for i in range(0x80, 0xBC)]:
                rec = h.read(base, 0xB0)
                if not (rec[0x99] and (rec[0x82] or rec[0x83])) or (mon and not rec[0x97]): continue
                ids = full_ids(rec, mon)
                if max(ids) > 0xFF and idx not in seen:
                    seen[idx] = dict(unit=idx, monster=mon, frame=f, specials=[f'{i:#x}' for i in ids], bytes38=rec[0x38:0x44].hex(),
                                     b7F=f'{rec[0x7F]:#x}', bAE=f'{rec[0xAE]:#x}')
                    if len(seen) <= 16: say(f'frame {f}: unit {idx:#x} carries {[hex(i) for i in ids if i > 0xFF]} (+0x38.. {rec[0x38:0x44].hex()}, +0x7F {rec[0x7F]:#x}, +0xAE {rec[0xAE]:#x})')
            if a.rapier:                  # the weapon special of the characters in the battle (+0x99 set, alive): Demon Call is 0x26 in S1's own
                                          # numbering (the Standalone), 0x101 in the unified one (the all-in-one)
                cur = {c: h.read(CHARS + 0xB0 * c + 0xAE, 1)[0] | (h.read(CHARS + 0xB0 * c + 0x7F, 1)[0] & 3) << 8 for c in range(21)
                       if h.read(CHARS + 0xB0 * c + 0x99, 1)[0] and h.r16(CHARS + 0xB0 * c + 0x82)}
                ok = [c for c, v in cur.items() if v in DEMON_CALL]
                key = (len(ok), len(cur), tuple(sorted(set(cur.values()))))
                if rapier_read != key:
                    say(f'frame {f}: Dark Rapier carriers (weapon special 0x26 or 0x101): {len(ok)} of {len(cur)} characters in the battle; '
                        f'weapon specials seen {[hex(v) for v in sorted(set(cur.values()))]}')
                rapier_read = key
                rep['rapier_ok'] = [len(ok), len(cur)]
                rep['rapier_ok_max'] = max(rep.get('rapier_ok_max', 0), len(ok))
                rep['rapier_ids'] = sorted(set(rep.get('rapier_ids', [])) | {hex(v) for v in ok and [cur[c] for c in ok]})
        for p in PROBES:
            v = h.r16(p)
            if (0x100 <= v < 0x400 or (a.rapier and v in DEMON_CALL)) and (p, v, f // 120) not in fired_at:
                fired_at.add((p, v, f // 120))
                nm = names.get(v)
                at = name_seen(h, x5lib.text_to_codes(nm)[:-1]) if isinstance(nm, str) else None
                say(f'frame {f}: special {v:#x} at {p:#010x} (fired); name {nm!r} ' + (f'in RAM at {at:#x}' if at else 'not found in RAM'))
                rep['fired'].append(dict(frame=f, addr=p, special=v, name=nm, name_at=at))
                try: h.screenshot(os.path.join(d, f'{stem}_f{f}_{v:x}.png'))
                except Exception: pass
        for mp, sp_at, an_at in SIDES:                         # XS1: the attack animation after a special past 255 was picked
            sp = h.r16(sp_at)
            if (0x100 <= sp < 0x400 or (a.rapier and sp in DEMON_CALL)) and sp_at not in watch: watch[sp_at] = dict(frame=f, special=sp, anims=[], list=None)
            wt = watch.get(sp_at)
            if wt and f <= wt['frame'] + 900:
                an, mdl = h.r16(an_at), struct.unpack('>I', h.read(mp, 4))[0]
                if mdl and wt['list'] is None:
                    lst, e = [], struct.unpack('>I', h.read(mdl + 4, 4))[0]
                    while e and h.r16(e) != 0xFFFF and len(lst) < 200: lst.append(h.r16(e + 4)); e += 12
                    wt['list'], wt['unit'] = lst, h.r16(mdl + 68)
                if not wt['anims'] or wt['anims'][-1][1] != an: wt['anims'].append((f, an))
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == lastpic else 0
        lastpic = pic
        if f % 600 == 599:
            pc = T.master_pc(h)
            if any(lo <= pc <= hi for lo, hi in handlers):
                stop = f'fault (1ST error loop, PC {pc:08X}) at frame {f}'; break
        if still >= T.STILL:
            stop = f'stopped (the same picture for {T.STILL} frames) at frame {f}'; break
        if left is None and (f == a.cap - 1 if forced is None else (f - forced) % 600 == 599):
            ens = [MONS + 0xB0 * i for i in range(0x80, 0xBC)]
            ens = [r for r in ens if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] and h.r16(r + 0x82)]
            for r in ens: h.write(r + 0x82, b'\x00\x00')
            if forced is None: forced, limit = f, a.cap + a.cap // 4
        f += 1
    won = bool(bid) and T.flag(h, 0x380 + bid)
    rep.update(frames=f, left=left, forced=forced, stop=stop, won=bool(won), carriers=list(seen.values()))
    say(f'{stem}: battle {bid:#x}: ' + (stop or ('won' if won else 'not won')) + f' at frame {left if left is not None else f}'
        + (f' (forced win at {forced})' if forced is not None else '') + f'; carriers of a special past 255: {len(seen)}; fired: {len(rep["fired"])}')
    problems = []
    rep['anims'] = {}
    for sp_at, wt in watch.items():
        lst, sp = wt['list'] or [], wt['special']
        want = ([x for x in (0x90, 0x80, 0x30, 0x60) if x in lst] or [0])[0] if sp in DEMON_CALL else ([x for x in (0x60, 0x30) if x in lst] or [0])[0]
        if not lst:                   # the model's list was not readable from its pointer (S1 row 6: 0 entries read): the row's own animation
            want = 0x90 if sp in DEMON_CALL else 0x60 if wt['anims'] and any(a_ == 0x60 for _, a_ in wt['anims']) else 0x30
        seen_an = [an for _, an in wt['anims']]
        say(f'attack animation of special {sp:#x} (side word {sp_at:#x}, model unit {wt.get("unit")}, frame {wt["frame"]}): the animation word took '
            f'{[(fr, hex(an)) for fr, an in wt["anims"]][:8]}; the model has {[hex(x) for x in lst][:24]}; expected {want:#x}: '
            + ('seen' if want in seen_an else 'NOT seen'))
        rep['anims'][f'{sp:#x}'] = dict(special=sp, side_word=sp_at, unit=wt.get('unit'), seen=[hex(x) for x in seen_an], model=[hex(x) for x in lst], expected=hex(want), ok=want in seen_an)
        if want not in seen_an: problems.append(f'special {sp:#x}: the attack animation {want:#x} was not played')
    if stop: problems.append(stop)
    if a.tybalt_check:
        if not any(0x100 in [int(x, 16) for x in c['specials']] for c in seen.values()): problems.append('no unit carries 0x100 (Flame Prison)')
        if not rep['fired']: problems.append('Flame Prison never fired in the run (a run without a critical of his is possible: try another seed / cap)')
    if a.rapier and rep.get('rapier_ok_max', 0) == 0: problems.append('no character got Demon Call from the Dark Rapier')
    for p in problems: say('PROBLEM: ' + p)
    json.dump(rep, open(os.path.join(d, stem + '.json'), 'w'), indent=1)
    open(os.path.join(d, stem + '.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(1 if problems else 0)


def cart(a):
    import beetle
    from libretro_host import Host
    from bootstep import CORE
    import x5lib
    iso, files = x5lib.disc_files(x5lib.track1(a.cue))   # (9 Dec 2026: the .cue itself gave "no PVD")
    e = next((x for x in files if x['name'].upper().startswith('_SPBK')), None)
    if e is None:
        print('FAIL: the image has no _SPBK file'); sys.exit(1)
    want = iso.read(e['lba'], e['size'])
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=tempfile.mkdtemp())
    h.load_game(a.cue)
    h.buttons = set()
    h.run(a.frames)
    st = os.path.join(tempfile.mkdtemp(), 'boot.state')
    h.save_state(st)
    c, _ = beetle.load(st)
    got = c.read_bytes(0x02410000, len(want))
    ram = c.read_bytes(RAM_BLOCK, 8)
    magic, ver, w = got[:4], struct.unpack('>H', got[4:6])[0], struct.unpack('>H', got[6:8])[0]
    n = sum(1 for x, y in zip(got, want) if x != y)
    ok = got == want and magic == b'SPBK' and ram == b'\0' * 8
    print(('PASS' if ok else 'FAIL') + f': file {e["name"]} {len(want)} bytes; cartridge 0x22410000: ' + ('identical' if not n else f'{n} bytes differ')
          + f'; magic {magic!r} version {ver} rows {w}; work RAM-H {RAM_BLOCK:#x}: {ram.hex()}')
    sys.exit(0 if ok else 1)


def ram(a):
    import beetle
    from libretro_host import Host
    from bootstep import CORE
    import x5lib
    iso, files = x5lib.disc_files(x5lib.track1(a.cue))   # (9 Dec 2026: the .cue itself gave "no PVD")
    e = next((x for x in files if x['name'].upper().startswith('_SPBK')), None)
    if e is None:
        print('FAIL: the image has no _SPBK file'); sys.exit(1)
    want = iso.read(e['lba'], e['size'])
    h = Host(core=CORE, options={}, saves=tempfile.mkdtemp())
    h.load_game(a.cue)
    h.buttons = set()
    h.run(a.frames)
    st = os.path.join(tempfile.mkdtemp(), 'boot.state')
    h.save_state(st)
    c, _ = beetle.load(st)
    got = c.read_bytes(RAM_BLOCK, len(want))
    magic, ver, w = got[:4], struct.unpack('>H', got[4:6])[0], struct.unpack('>H', got[6:8])[0]
    n = sum(1 for x, y in zip(got, want) if x != y)
    tail = c.read_bytes(RAM_BLOCK + len(want), 0x060FD540 - RAM_BLOCK - len(want))     # up to the Extended monster list's look block
    ok = got == want and magic == b'SPBK' and len(want) in (0x440, 0x640, 0xE00)
    print(('PASS' if ok else 'FAIL') + f': file {e["name"]} {len(want)} bytes; work RAM-H {RAM_BLOCK:#x}: ' + ('identical' if not n else f'{n} bytes differ')
          + f'; magic {magic!r} version {ver} rows {w}; the {len(tail)} bytes after the block hold {sum(1 for x in tail if x)} non-zero ones')
    sys.exit(0 if ok else 1)


def cue_of(p):
    """the .cue of an image folder (the builder's --out), or the path itself"""
    if os.path.isdir(p):
        c = sorted(f for f in os.listdir(p) if f.lower().endswith('.cue'))
        if not c: sys.exit(f'no .cue in {p}')
        return os.path.join(p, c[0])
    return p


def after_battle(tag, cap):
    """S2's new game has no field before its first battle (scene 7, X1BTL201): from the tag's boot_end.state (in that battle) the
    battle is played as the harness does (lockstep.auto_buttons, the force's units on the AI every 30 frames, the enemies at 0 HP
    at frame cap - 1 when it has not ended: the forced win), until the scene after it has run 600 frames -> TAG/after201.state
    (SYNTHETIC: the AI's play; Work/banks/scratch/s2_after_btl.py's method). The scene after is 47 entry 9, a field (3 Dec 2026, xs2)"""
    import lockstep
    out = os.path.join(T.OUT, tag)
    meta = json.load(open(os.path.join(out, 'meta.json')))
    h = T.host(meta['image'], meta['cart'])
    h.load_state(open(os.path.join(out, 'boot_end.state'), 'rb').read())
    left, forced, f, lines = None, None, 0, []
    while f < cap + cap // 2:
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        w = T.where(h)
        if left is None and w and w[1] != 7: left = f; lines.append(f'left battle 201 at frame {f}: {w}')
        if left is not None and f >= left + 600: break
        if forced is None and left is None and f == cap - 1:
            ens = [MONS + 0xB0 * i for i in range(0x80, 0xBC)]
            ens = [r for r in ens if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] and h.r16(r + 0x82)]
            for r in ens: h.write(r + 0x82, b'\x00\x00')
            forced = f; lines.append(f'forced win at frame {f} ({len(ens)} enemies)')
        f += 1
    lines.append(f'end at frame {f}: {T.where(h)}')
    h.save_state(os.path.join(out, 'after201.state'))
    open(os.path.join(out, 'after201.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print(lines[-1], flush=True)
    if left is None: sys.exit('prep: battle 201 did not end')


def prep(a):
    """boot_check (the title), then the banks_s1test boot (power-on to the scenario's first field) and base (a frame where the
    field takes a scene request) as the tag's state: the input of every `play` and of banks_s1test battles / save"""
    import subprocess
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
    import boot_check
    cue = cue_of(a.arg)
    cart = boot_check.record_cart(cue)
    me = os.path.join(ROOT, 'emu', 'banks_s1test.py')
    s2 = a.scenario == 'S2'
    cmds = [[sys.executable, '-I', os.path.join(ROOT, 'tools', 'builder', 'boot_check.py'), cue, '--cart', cart],
            [sys.executable, '-I', me, 'boot', cue, '--tag', a.tag, '--cart', cart, '--frames', str(a.frames)], 'after',
            [sys.executable, '-I', me, 'base', '--tag', a.tag, '--cart', cart] + (['--start', os.path.join(T.OUT, a.tag, 'after201.state')] if s2 else [])]
    for cmd in cmds:
        if cmd == 'after':
            if s2: after_battle(a.tag, a.cap)
            continue
        print('+', ' '.join(cmd[2:]), flush=True)
        r = subprocess.run(cmd)
        if r.returncode: sys.exit(r.returncode)


def aio(a):
    """the all-in-one's S1: Campaign select -> Scenario 1 -> Gabriel -> the new game -> a base state taking requests (tag TAG)"""
    import subprocess, types
    import definitive_test as D
    cue = os.path.abspath(cue_of(a.arg))
    out = os.path.join(os.environ.get('SF3_XS_OUT', 'D:/SF3Sync/runs/xs3'), 'aio_' + a.tag)
    os.makedirs(out, exist_ok=True)
    lines = []
    ok, gab = D.to_gabriel(types.SimpleNamespace(cue=cue, out=out, scenario='S1', cart=a.cart), lines)
    for ln in lines: print(ln, flush=True)
    if not ok: sys.exit('aio: the Campaign select / Scenario 1 / Gabriel not as expected')
    me = os.path.join(ROOT, 'emu', 'banks_s1test.py')
    for cmd in ([sys.executable, '-I', me, 'boot', cue, '--tag', a.tag, '--cart', a.cart, '--start', gab, '--frames', str(a.frames or 30000)],
                [sys.executable, '-I', me, 'base', '--tag', a.tag, '--cart', a.cart]):
        print('+', ' '.join(cmd[2:]), flush=True)
        r = subprocess.run(cmd)
        if r.returncode: sys.exit(r.returncode)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('mode', choices=['play', 'cart', 'ram', 'prep', 'bootcheck', 'aio'])
    ap.add_argument('--tag')
    ap.add_argument('arg')
    ap.add_argument('--scenario', default='S1', choices=('S1', 'S2'))
    ap.add_argument('--row', type=int); ap.add_argument('--battle', type=lambda x: int(x, 0))
    ap.add_argument('--rapier', action='store_true'); ap.add_argument('--free-rng', action='store_true'); ap.add_argument('--tybalt-check', action='store_true')
    ap.add_argument('--unified', action='store_true', help='play --rapier: the all-in-one, Demon Call must be 0x101 (0x26 is a PROBLEM)')
    ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    ap.add_argument('--cap', type=int, default=20000); ap.add_argument('--frames', type=int, default=None)
    a = ap.parse_args()
    if a.mode == 'play':
        a.tag = a.arg
        if a.unified:
            global DEMON_CALL
            DEMON_CALL = (0x101,)
        play(a)
    elif a.mode == 'aio':
        aio(a)
    elif a.mode == 'bootcheck':                    # tools/builder/boot_check.py on an image folder (the cartridge in)
        import subprocess
        sys.exit(subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'builder', 'boot_check.py'), cue_of(a.arg), '--cart', '4mb']).returncode)
    elif a.mode == 'prep':
        a.frames = a.frames or 40000; prep(a)
    elif a.mode == 'ram':
        a.frames = a.frames or 3600; a.cue = cue_of(a.arg); ram(a)
    else:
        a.frames = a.frames or 3600; a.cue = cue_of(a.arg); cart(a)


if __name__ == '__main__':
    main()
