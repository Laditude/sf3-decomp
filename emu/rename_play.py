"""Rename characters (the builder item) in real play on an all-in-one Definitive image built with names: from power-on, the title,
Start, S3's Gabriel's room, Begin, the Campaign select's chosen campaign, the three name entries (each finished at once with
Start, as a player who likes the name offered would), the farewell and the fade into the campaign, as emu/one_room_play.py plays it,
and what the names do read from RAM:

    python -I emu/rename_play.py IMAGE.cue OUT --names 0=Mikael,1=Danto [--case s1|s2|s3] [--frames N] [--stop-at-scene]

  the records   every unit 0-59's name (0x06033BE0 + 176 u, 14 bytes) against the image's own X5DREAM string 0x13A + u, with the
                renames applied: the names the new game copied (checked as soon as the first name entry is up and again at the end)
  the entries   units 0, 20 and 7 reach X032's name entry (export 0); each entry's work area (ENTRY_OLD, 0x0609F9B0 in the
                relinked X032) holds the record's name, the renamed hero's included: the entry offers the name from the table
  the lines     the room's three 'is this name okay?' prompts: the code buffer X003 expanded for each (0x0603C660, u16 codes) holds
                the unit's name from the record, the new name for a renamed unit
  the scene     the campaign's first scene is reached, the records unchanged

The run is real play (no state is set); the names come from a new game. Writes OUT/report.txt and screenshots; exit 0 when every
check passes. A state is kept at the campaign's first scene (OUT/state_first.state) for the menu checks (emu/rename_menu.py)."""
import os, sys, re, argparse, struct
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import config_page_play as C                       # noqa: E402
import one_room_play as O                          # noqa: E402
from campsel_nav import list_open, CHOICE          # noqa: E402
from campsel_shots import block                    # noqa: E402

REC, REC_LEN, TEXT_BUF = 0x06033BE0, 0xB0, 0x0603C660


def bank_names(cue):
    """({unit: codes} of the image's X5DREAM string 0x13A + u, the strings)"""
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'text'))
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'disc'))
    import x5lib
    from iso import Iso
    iso = Iso(x5lib.track1(cue))
    f = [e for e in iso.walk() if e['name'] == 'X5DREAM.BIN' and '/' not in e['name']][0]
    x = x5lib.X5(iso.read(f['lba'], f['size']), 'X5DREAM')
    out = {}
    for u in range(60):
        s = list(x.strings[0x13A + u]); out[u] = s[:s.index(0)] if 0 in s else s
    return out


def rec_name(h, u):
    b = h.read(REC + REC_LEN * u, 14)
    return list(b[:b.index(0)] if 0 in b else b)


def text_codes(h, n=160):
    """the code buffer's u16 codes up to the first 0"""
    d = h.read(TEXT_BUF, 2 * n)
    out = []
    for i in range(n):
        c = struct.unpack_from('>H', d, 2 * i)[0]
        if c == 0: break
        out.append(c)
    return out


def has(seq, sub):
    return any(seq[i:i + len(sub)] == sub for i in range(len(seq) - len(sub) + 1))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--names', default='', help='U=NAME,U=NAME: the names the image was built with (ASCII)')
    ap.add_argument('--case', default='s3', choices=('s1', 's2', 's3'))
    ap.add_argument('--frames', type=int, default=30000)
    a = ap.parse_args()
    a.instant = False
    os.makedirs(a.out, exist_ok=True)
    ren = {int(k): [ord(c) for c in v] for k, _, v in (x.partition('=') for x in a.names.split(',') if x)}
    case = a.case
    want, last_scene, table = O.EXPECT[case]
    base = bank_names(a.cue)
    expect = {u: ren.get(u, base[u]) for u in range(60)}
    C.say(f'{case}: names the image carries: ' + ', '.join(f'{u}={bytes(v).decode("latin1")}' for u, v in sorted(ren.items())))
    C.check(all(base[u] == v for u, v in ren.items()), f'{case}: the image\'s own X5DREAM string 0x13A + u holds the renamed names (renamed units: {sorted(ren)})')
    p = O.Play(a, case)
    h = p.h
    f = p.boot_to_room()
    C.check(f is not None, f'{case}: the room at frame {f}')
    if f is None: return finish(a)
    p.run(30)
    f = O.to_menu(p)
    C.check(f is not None, f'{case}: the wake-up lines, then the menu')
    p.run(60)
    f = O.begin_to_list(p)
    C.check(f is not None, f'{case}: Begin opens the Campaign select')
    if f is None: return finish(a)
    p.run(170)
    blk = os.path.join(a.out, '_CAMPSEL.BIN')
    from iso import Iso
    import x5lib
    iso = Iso(x5lib.track1(a.cue))
    fl = {e['name']: e for e in iso.walk()}
    open(blk, 'wb').write(iso.read(fl['_CAMPSEL.BIN']['lba'], fl['_CAMPSEL.BIN']['size']))
    entries = block(blk)[0]
    names = [e[3] for e in entries]
    first = next(i for i, e in enumerate(entries) if e[0] and 0x10 <= e[1] < 0x20)
    target = {'s1': 'Scenario 1', 's2': 'Scenario 2', 's3': 'Scenario 3'}[case]
    d = names.index(target) - first
    for _ in range(abs(d)): p.tap('DOWN' if d > 0 else 'UP', 12)
    p.tap('B', 4)
    p.run(8)

    asks = [want[8], want[10], want[12]]            # the three 'is this name okay?' lines
    ask_units = [0, 20, 7]
    seen_ask = {}
    entry_old = {}                                   # unit -> the name the entry held (read from the work area)
    started = False
    pending = None
    pat = {u: re.compile(re.escape(bytes(expect[u])) + rb' {1,12}') for u in (0, 20, 7)}
    done_entries = []
    for t in range(a.frames):
        m = p.msg()
        if m is not None and m in want[7:]: started = True
        b = ()
        if t % 40 in range(20, 24): b = ('B',)
        lastq = next((m_ for _, m_ in reversed(p.seq) if m_ >= 0x100), None)
        if lastq in asks and len(done_entries) <= asks.index(lastq):          # the question's label 0x77 = Yes is up: RIGHT; 0x78 = No: B
            cur = p.msg()
            b = (('RIGHT',) if cur == 0x77 else ('B',) if cur == 0x78 else ('B',) if t % 40 in range(20, 24) else ()) if t % 10 in range(0, 3) or cur not in (0x77, 0x78) else ()
        wait_no = case in ('s2', 's3') and 0x96E in p.ids_seen() and not any(0x96F <= m_ <= 0x990 or m_ in want[13:] for m_ in p.ids_seen())
        if wait_no and t % 40 in range(10, 14): b = ('RIGHT',)
        if started and not wait_no and t % 240 in range(160, 164): b = ('START',)
        p.step(b)
        if False: C.say(f'  t={t} frame {p.r.frame} msg {p.msg() and hex(p.msg())} lastq {lastq and hex(lastq)} entries {len(done_entries)} b {b} ent {h.read(0x0609F980, 16).hex()}')
        if t % 60 == 0 and started: C.say(f'  t={t} frame {p.r.frame} msg {p.msg() and hex(p.msg())} lastq {lastq and hex(lastq)} entries {len(done_entries)} buttons {b}')
        # the prompt shown: what X003 expanded for it
        m = p.msg()
        if m in asks and m not in seen_ask:
            p.run(20)
            seen_ask[m] = text_codes(h)
        # a name entry up: the unit's own name sits in its work area (found by the name, padded with blanks)
        if started and t % 3 == 0 and len(done_entries) < 3:
            u = ask_units[len(done_entries)]
            mm = pat[u].search(h.read(0x06080000, 0x30000))
            if mm and any(lastq == asks[k] for k in range(len(done_entries) + 1)):
                entry_old[u] = mm.group(0).rstrip(b' ')
                if len(done_entries) == 0: p.r.shot('entry0')
                done_entries.append((p.r.frame, u))
                p.run(30); p.tap('START', 30)
        if want[-1] in p.ids_seen() and t > 100 and not p.in_room() and p.where()[1] == last_scene: break
    p.run(60); p.r.shot('after')
    C.say(f'{case}: scenes {[(f_, hex(w[1])) for f_, w in p.scenes]}')
    # the entries
    C.check([u for _, u in done_entries] == ask_units, f'{case}: the entries reached, in order: {[u for _, u in done_entries]} (want {ask_units})')
    for u in ask_units:
        C.check(u in entry_old and list(entry_old[u]) == expect[u], f'{case}: the entry for unit {u} offered "{bytes(entry_old.get(u, b"")).decode("latin1")}" '
                f'(want "{bytes(expect[u]).decode("latin1")}")')
    # the prompts
    for m, u in zip(asks, ask_units):
        codes = seen_ask.get(m)
        C.check(codes is not None and has(codes, expect[u]), f'{case}: the prompt 0x{m:X} for unit {u} was expanded with the name "{bytes(expect[u]).decode("latin1")}": '
                f'{bytes(c for c in (codes or []) if 0x20 <= c < 0x7F).decode("latin1")!r}')
    # the records
    got = {u: rec_name(h, u) for u in range(60)}
    bad = [u for u in range(60) if got[u] != expect[u]]
    C.check(not bad, f'{case}: the records 0-59 hold the image\'s names (renamed {sorted(ren)}); differing units: {bad[:10]}')
    for u in sorted(ren): C.say(f'{case}: record {u}: "{bytes(got[u]).decode("latin1")}"')
    w = p.where()
    C.check(w and w[1] == last_scene, f'{case}: the campaign\'s first scene {w[1] if w else None:#x} (want {last_scene:#x})')
    h.save_state(os.path.join(a.out, 'state_first.state'))
    return finish(a)


def finish(a):
    ok = all(c for c in C.checks)
    C.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(C.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
