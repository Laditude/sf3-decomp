"""Synthetic test states: variants of a scene's load states, written beside them, so that scene_lockstep.py,
scene_cover.py and the function tests reach code the plain states don't (5 Nov 2026: lockstep ran 34.6% of S3's
distinct scene C). The rule (the user's): only what the game itself could produce, so that a difference found in
one is one a player could meet. Each variant is named sc<N>[_<base>]_syn<kind>_load.state, `syn` marking it
synthetic: a fault of the *original* in one is noise, not a finding, and "identical in real play" stays the headline.

    python -I emu/state_variants.py KIND [ROW|FILE ...] [--disc S1|S2|PD] [--list]

KIND
  boost   battles: the player's deployed units (on the field, side 0) get max HP and HP 400, attack, defence and
          agility 200 and move 9, in the bases (+0x10, +0x14-+0x17; X002's recompute rebuilds the current stats from
          them at every turn end) and the current values (+0x82, +0x85-+0x88), as levels and stat items could; message
          speed Fastest (the options menu's, game state +0xFC = 3). The AI plays both sides (lockstep --auto), so a
          battle reaches its end, its boss's death and its aftermath within a longer run. Rows whose load state has
          no deployed unit (field scenes) are skipped.
  story   (S3) story points the plain states never reach: most of the untested scene C is story events a scene runs
          by the entry it is entered at (game state +0x12: after a battle, on a first arrival), some under story
          flags. Each point of emu/story_points.json is one of the user's chapter saves just before the event
          (Work/incoming/saves_2026-11-02), what the game does between that save and the event applied to its data
          ('end': X007's battle end, won or egress; 'set': the flags the story sets in between, from the scenes' own
          flag_set calls in story order, the next real save checked; 'hp'), then the row entered as scene_states.py
          enters it (the debug scene select) at that entry (the select's entry column). The table says why for each.
          Made from the saves, not from load states: sc<row>_s<minute>_synstory<k>_load.state, a screenshot 600
          frames on (confirm tapped) in Work/runs/synstory/.
Without ROW/FILE: every row of the disc with a load state (story: every point of the table).
"""
import os, re, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from libretro_host import Host
from sf3trace import blob_of
import scene_states, x5lib

CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'
RECORDS, STRIDE = 0x06033BE0, 0xB0
GS_PTR = 0x0602A054


def boost(h):
    """True when the state has deployed player units (then changed)"""
    n = 0
    for cid in range(60):
        r = RECORDS + STRIDE * cid
        if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0:
            h.write(r + 0x10, (400).to_bytes(2, 'big'))          # max HP
            h.write(r + 0x82, (400).to_bytes(2, 'big'))          # HP
            h.write(r + 0x14, bytes([200, 200, 200, 9]))          # attack, defence, agility, move (bases)
            h.write(r + 0x85, bytes([200, 200, 200, 9]))          # and current
            n += 1
    if n:
        gs = h.r32(GS_PTR)
        h.write(gs + 0xFC, b'\x03')                               # message speed: Fastest
    return n


KINDS = {'boost': boost, 'story': None}
POINTS = os.path.join(HERE, 'story_points.json')
SAVES = os.path.join(scene_states.WORK, 'incoming', 'saves_2026-11-02')


def read_save(spec):
    """FILE:RECORD of the saves folder -> the game's save data (bytearray). The chapter-7 image's first header copy is
    damaged (bytes 0x10-0x1F; story_states.py never read it): the second copy, which is whole, stands in for it"""
    path, rec = spec.rsplit(':', 1)
    path = os.path.join(SAVES, path)
    try:
        recs = dict(scene_states.save_records(path))
    except (SystemExit, Exception):
        sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
        import bram, sf3save
        d = open(path, 'rb').read()
        img = bytearray(d[1::2])
        if img[:8] != b'BackUpRa' or img[16:32] != b'BackUpRam Format':
            sys.exit(f'{spec}: not a backup RAM image')
        img[:16] = img[16:32]
        recs = {r['name']: sf3save.decode(r['data'])[0] for r in bram.files(bytes(img), 512 if len(img) > 0x10000 else 64)
                if r['name'].startswith('SFORCE33')}
    if rec not in recs: sys.exit(f'{spec}: no such S3 save')
    return bytearray(recs[rec])


def story_data(p):
    """a point's save data with what the game does before the event applied, and a summary"""
    buf = read_save(p['save'])
    G = 12                                                # the game state (0x1A0 bytes) in the save data
    F = 0x1AC                                             # the event flags (0x200 bytes)
    def flag(n, on):
        if on: buf[F + (n >> 3)] |= 1 << (n & 7)
        else: buf[F + (n >> 3)] &= ~(1 << (n & 7)) & 0xFF
    note = []
    battle = struct.unpack_from('>h', buf, G + 0x18)[0] & 127
    if p.get('end') == 'won':                            # X007 0x0605A1D0's end, result 1
        buf[G + 0x120 + battle] = buf[G + 0x11F]
        flag(0x380 + battle, 1)
        buf[G + 0x101] = buf[G + 0x102]
        note.append(f'battle {battle:#x} won (flag {0x380 + battle:#x})')
    elif p.get('end') == 'egress':                       # result 62
        buf[G + 0x101] = buf[G + 0x102]
        note.append(f'battle {battle:#x} left by Egress')
    for x in p.get('set', []): flag(int(x, 16), 1)
    for x in p.get('clear', []): flag(int(x, 16), 0)
    if p.get('set'): note.append('set ' + ' '.join(p['set']))
    if p.get('clear'): note.append('clear ' + ' '.join(p['clear']))
    for cid, hp in p.get('hp', {}).items():              # a character record's current HP (+0x82)
        struct.pack_into('>h', buf, 0x35D8 + 0xB0 * int(cid) + 0x82, hp)
        note.append(f'character {cid} HP {hp}')
    return bytes(buf), ', '.join(note)


def story(a):
    """the story points of story_points.json (rows/files of a.rows, or all) made from their saves"""
    if a.disc.upper() != 'S3': sys.exit('story: S3 only (the saves are S3 saves)')
    from libretro_host import PAD
    pts = json.load(open(POINTS, encoding='utf-8'))['points']
    rows = scene_states.scene_files()
    want = set()
    for x in a.rows:
        if x.isdigit(): want.add(int(x))
        else:
            f = x.upper() if x.upper().endswith('.BIN') else x.upper() + '.BIN'
            want |= {n for n, g in rows.items() if g == f}
    pts = [p for p in pts if not want or p['row'] in want]
    out = os.path.join(scene_states.WORK, 'runs', 'scenes')
    shots = os.path.join(scene_states.WORK, 'runs', 'synstory')
    os.makedirs(shots, exist_ok=True)
    jobs = []
    for p in pts:
        buf = read_save(p['save'])
        minute = struct.unpack_from('>I', buf, 12 + 4)[0] // 3600
        jobs.append((p, f'sc{p["row"]}_s{minute:04d}_synstory{p.get("k", p["entry"])}_load.state'))
    if a.list:
        for p, name in jobs: print(name, rows.get(p['row']), p['event'])
        return
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue')
    start = blob_of(scene_states.START)
    made = 0
    for p, name in jobs:
        n, entry = p['row'], p['entry']
        data, note = story_data(p)
        fdata = open(os.path.join(scene_states.WORK, 'S3', 'scenes', rows[n]), 'rb').read()
        h.load_state(start)
        scene_states.apply_save(h, data)
        gs = h.r32(GS_PTR)
        h.write(gs + 16, n.to_bytes(2, 'big')); h.write(gs + 18, b'\0\0')
        loaded, f = None, 0
        for f in range(6000):                              # scene_states.py's select, its entry column = entry
            tap = f in range(30, 36) or f in range(126, 132)
            hold = f >= 200
            h.buttons = {PAD['B']} if tap else ({PAD['A']} if hold else set())
            h.run(1)
            reg = h.r32(0x0602A06C)                      # X002's region words: +4 the exit word (999: a request)
            if 0x06000000 <= reg < 0x06100000 and h.r32(reg + 4) == 999 and h.r16(gs + 16) == n:
                h.write(gs + 18, entry.to_bytes(2, 'big'))
            if f > 100 and h.read(0x0605E000, 0x6C) == fdata[:0x6C] and (
                    sum(x == y for x, y in zip(h.read(0x0605E000, len(fdata)), fdata)) > 0.9 * len(fdata)):
                loaded = f
                break
        if loaded is None:
            print(f'{name}: FAILED, {rows[n]} never loaded', flush=True)
            continue
        got = h.r16(gs + 18)
        h.save_state(os.path.join(out, name))
        for g in range(600):                               # a look at what it starts (confirm tapped)
            h.buttons = {PAD['B']} if g % 40 in (0, 1, 2) else set()
            h.run(1)
        h.screenshot(os.path.join(shots, name.replace('_load.state', '.png')))
        made += 1
        print(f'{name} {rows[n]} entry {got}' + (' (NOT the entry asked)' if got != entry else '')
              + f': {note or "the save as it is"}; loaded at frame {loaded}', flush=True)
    print(f'{made} story states made of {len(jobs)} points')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('kind', choices=sorted(KINDS))
    ap.add_argument('rows', nargs='*')
    ap.add_argument('--disc', default='S3')
    ap.add_argument('--list', action='store_true', help='only list what would be made')
    a = ap.parse_args()
    if a.kind == 'story': return story(a)
    disc = a.disc.upper()
    if disc == 'S3':
        rows, states = scene_states.scene_files(), os.path.join(scene_states.WORK, 'runs', 'scenes')
        cue = os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
    else:
        s = scene_states.disc_setup(disc)
        rows, states, cue = s['rows'], s['states'], s['cue']
    want = set()
    for x in a.rows:
        if x.isdigit(): want.add(int(x))
        else:
            f = x.upper() if x.upper().endswith('.BIN') else x.upper() + '.BIN'
            want |= {n for n, g in rows.items() if g == f}
    bases = []
    for fn in sorted(os.listdir(states)):
        mo = re.fullmatch(r'sc(\d+)((?:_\w+?)?)_load\.state', fn)
        if not mo or '_syn' in fn or (want and int(mo.group(1)) not in want): continue
        bases.append((int(mo.group(1)), mo.group(2), fn))
    if a.list:
        for n, tag, fn in bases: print(n, rows.get(n), fn)
        return
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(cue)
    made = 0
    for n, tag, fn in bases:
        h.load_state(blob_of(os.path.join(states, fn)))
        k = KINDS[a.kind](h)
        out = f'sc{n}{tag}_syn{a.kind}_load.state'
        if not k:
            continue
        h.save_state(os.path.join(states, out))
        made += 1
        print(f'{fn} -> {out} ({k} units)' if a.kind == 'boost' else f'{fn} -> {out}', flush=True)
    print(f'{made} {a.kind} states made from {len(bases)} load states')


if __name__ == '__main__':
    main()
