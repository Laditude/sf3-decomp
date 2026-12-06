"""Expanded Bookcase (OPT_BOOKCASE_SECTIONS, 6 Dec 2026) in real play: an image built with the switch, in Beetle; one of the owner's real Scenario 3
saves continued (emu/blacksmith_play.py's boot: Gabriel's room, Load, the file), an HQ scene asked for (SYNTHETIC: a scene request, as reserves_play
--hq), the leader placed in front of the bookcase facing it (SYNTHETIC placement: x 944, z 910, facing 0, as the HQ's talk entry 0 takes it), C, yes;
every result read from RAM (not from pictures).

    python -I emu/bookcase_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--row 59] [--tag T] [--x025 DISC_X025.BIN] [--ordered auto|yes|no]

Checks (exit 1 when one fails):
  - the table in RAM (X025 0x06078C24, 198 rows) is the one tools/builder/bookcase_sections.py makes from the disc's X025 (--x025, default
    Work/S3/X025.BIN): the sections' order of data/bookcase_sections.csv;
  - the shown entries (ENTRIES 0x0607AA8C, COUNT 0x0607B6EC) are the copy rule's over that table with the save's flags and force (the same set);
  - each shown entry sits in the section data/bookcase_sections.csv gives its record (SECTIONS 0x0607B6F4);
  - with BOOKCASE_ORDERED (the condition word +2 holds the section: --ordered auto reads it) each section is in name order, else in the table's order;
  - X003's element pool (256): the fewest free elements on any page (every entry visited with Down), and the same count after the bookcase closes
    as before it opened.
Pictures OUT/NN_<tag>_secKK.png: each section's first page (Right steps through them), and the page with the fewest free elements."""
import os, re, sys, json, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'builder'))
import blacksmith_play as BSP                              # noqa: E402
import npc_visit as NV                                     # noqa: E402
import bookcase_sections as BC                             # noqa: E402

W = os.environ['SF3_WORK']
ENTRIES, COUNT, SECTIONS, WIN_MAIN, TABLE = 0x0607AA8C, 0x0607B6EC, 0x0607B6F4, 0x0607AA74, 0x06078C24
FREE_HEAD = 0x0603C1C0
CHAR_REC = lambda u: 0x06033BE0 + u * 0xB0
CODE = re.compile(r'\{([0-9A-F]{4})\}')
FLAGS = 0x06030FA0


def s32(b): return struct.unpack('>i', b)[0]


class Bookcase(BSP.BS):
    def recname(self, unit):
        return self.h.read(CHAR_REC(unit), 15).split(bytes(1))[0].decode('latin1')

    def label(self, t):
        out, i = '', 0
        t = t or ''
        while i < len(t):
            m = CODE.match(t, i)
            if m:
                i = m.end()
                if int(m.group(1), 16) == 0x11:
                    m2 = CODE.match(t, i)
                    out += self.recname(int(m2.group(1), 16) - 1)
                    i = m2.end()
                continue
            out += t[i]; i += 1
        return out

    def free_elements(self):
        h, n, e = self.h, 0, self.h.r32(FREE_HEAD)
        while e and n < 300:
            n += 1; e = h.r32(e)
        return n

    def shown(self, table):
        """the copy rule (x025_bookcase) on TABLE with the save's flags and force: [(entry, table section)]"""
        h = self.h
        fl = h.read(FLAGS, 0x200)
        flag = lambda f: (fl[f >> 3] >> (f & 7)) & 1
        nib = lambda c: (fl[c >> 1] >> 4) if c & 1 else (fl[c >> 1] & 15)
        tier = lambda c: (lambda cl: 2 if cl > 71 else 1 if cl > 31 else 0)(h.read(CHAR_REC(c) + 0x78, 1)[0])
        out, last, sec = [], None, -1
        for e in table:
            if e[0] == 0x7FFF:
                sec += 1; continue
            if not flag(0x170):
                if e[0] == last: continue
                cid, c = e[0] & 0xFFF, (e[1] & 0xFFFF) >> 12
                if c == 1 and not nib(cid) & 7: continue
                if c == 2 and not flag(e[1] & 0xFFF): continue
                if c == 3 and flag(e[1] & 0xFFF): continue
                if c == 5 and (not nib(cid) & 7 or tier(cid) <= 1): continue
            out.append((e, sec)); last = e[0]
        return out


def fold(s): return ''.join(chr(ord(c) + 32) if 'A' <= c <= 'Z' else c for c in s)[:15]


def strip(e): return (e[0],) + tuple(e[2:])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--row', type=int, default=59, help='the HQ scene row asked for (S3: 59 X1FUTT_J)')
    ap.add_argument('--tag', default='bc'); ap.add_argument('--x025', default=os.path.join(W, 'S3', 'X025.BIN'))
    ap.add_argument('--ordered', default='auto', choices=('auto', 'yes', 'no'))
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    R = Bookcase(a)
    h, tag = R.h, a.tag

    def done():
        open(os.path.join(a.out, f'report_{tag}.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
        h.close()
        return 1 if R.fails else 0
    if not R.boot(None): R.fails += 1; return done()
    R.settle(); R.shot(tag + '_loaded')
    at = R.request(a.row, 0)
    R.say(f'SYNTHETIC: scene row {a.row} asked for from the field (now {at})')
    R.settle()
    gs = R.gs()
    lead = h.r32(0x0605C5B0 + 4 * h.read(gs + 0x100, 1)[0])
    h.write(lead + 12, struct.pack('>i', 944 << 16)); h.write(lead + 20, struct.pack('>i', 910 << 16)); h.write(lead + 8, struct.pack('>H', 0))
    R.say('SYNTHETIC: the leader placed in front of the bookcase (944, 910), facing 0')
    R.run(10); R.shot(tag + '_front')
    free0 = R.free_elements()
    h.write(COUNT, bytes(4)); h.write(WIN_MAIN, bytes(4))
    talk, back = NV.buttons(h)
    R.tap(talk, 100)
    up = False
    for k in range(60):
        if s32(h.read(COUNT, 4)) > 0 and h.r32(WIN_MAIN):
            up = True; break
        R.tap(talk, 36)
    R.run(90)
    R.check(up, f'the bookcase opened (COUNT {s32(h.read(COUNT, 4))}, WIN_MAIN {h.r32(WIN_MAIN):#x})')
    if not up: R.shot(tag + '_not_open'); return done()
    # ---- the table and the entries --------------------------------------------------------------------------------------
    disc = open(a.x025, 'rb').read()
    want = BC.table(disc)
    ram = h.read(TABLE, 198 * 16)
    R.check(ram == want, f'the table in RAM is bookcase_sections.py\'s from {os.path.basename(a.x025)} (the sections\' order)')
    rec_of, sec_of_rec = {}, {}
    src = BC.rows_of(disc)
    for sec, first, n, name in BC.order():
        for i in range(first, first + n): rec_of[strip(struct.unpack('>8h', src[i]))] = name
        sec_of_rec[name] = sec
    table = [struct.unpack('>8h', ram[16 * i:16 * i + 16]) for i in range(198)]
    n = s32(h.read(COUNT, 4))
    ent = [struct.unpack('>8h', h.read(ENTRIES + 16 * i, 16)) for i in range(n)]
    secs = [s32(h.read(SECTIONS + 4 * i, 4)) for i in range(16)]
    exp = R.shown(table)
    starts = [v for v in secs if v != -1]

    def game_sec(i):
        s_ = 0
        for k_, v in enumerate(starts):
            if i >= v: s_ = k_
        return s_
    # with BOOKCASE_ORDERED the copy writes the section count so far (the section's index + 1) into each entry's +2 (BOOKCASE_MARK)
    ordered = a.ordered == 'yes' or (a.ordered == 'auto' and n > 0 and all(e[1] == game_sec(i) + 1 for i, e in enumerate(ent)))
    R.say(f'{n} entries shown, sections {secs}; BOOKCASE_ORDERED {"on" if ordered else "off"} ({a.ordered})')
    R.check(sorted(strip(e) for e in ent) == sorted(strip(e) for e, _ in exp), f'the shown entries are the copy rule\'s on the table ({n} vs {len(exp)})')
    text = {int(s['id'], 16): s['text'] for s in json.load(open(os.path.join(W, 'text', 'S3', 'json', 'X5JINMEI.json'), encoding='utf-8'))['strings']}
    name = lambda e: R.recname(e[0] & 0xFFF) if e[2] == 0x1000 else R.label(text.get((e[2] + 0x4E6) & 0xFFF))
    lists, wrong = {}, []
    for i, e in enumerate(ent):
        rec = rec_of.get(strip(e), '?')
        k_ = game_sec(i)
        lists.setdefault(k_, []).append(f'{name(e)} [{rec}]')
        if sec_of_rec.get(rec) != k_: wrong.append((i, rec, k_, sec_of_rec.get(rec)))
    R.check(not wrong, f'every shown entry in its record\'s section of data/bookcase_sections.csv ({len(wrong)} not: {wrong[:6]})')
    R.check(len(starts) == 11 + 3 and starts[11:] == [n] * 3, f'11 sections, then the 3 rows left out (Yasha) as empty sections at the count ({starts})')
    by = {}
    for i, e in enumerate(ent): by.setdefault(game_sec(i), []).append(name(e))
    if ordered:
        R.check(all([fold(x) for x in v] == sorted(fold(x) for x in v) for v in by.values()), 'BOOKCASE_ORDERED: each section in name order')
    else:
        R.check([strip(e) for e in ent] == [strip(e) for e, _ in exp], 'each section in the table\'s order (the sheet\'s)')
    for k_ in sorted(lists): R.say(f'  section {k_}: ' + ', '.join(lists[k_]))
    # ---- pictures: each section's first page (Right), then back (Left), then every entry (Down) ----------------------------
    R.run(30)
    for k_ in range(11):
        R.shot(f'{tag}_sec{k_:02d}')
        R.tap('RIGHT', 40)
    for k_ in range(12): R.tap('LEFT', 30)
    low, low_at = 999, -1
    for i in range(n):
        f = R.free_elements()
        if f < low: low, low_at = f, i
        if i < n - 1: R.tap('DOWN', 24)
    R.say(f'the fewest free elements of 256 on a page: {low} (entry {low_at}, {name(ent[low_at])}); {free0} free before the bookcase opened')
    R.check(low > 0, 'X003\'s element pool never ran out on a page')
    for i in range(n - 1 - low_at): R.tap('UP', 24)
    R.run(30); R.shot(f'{tag}_fewest_free')
    for k_ in range(6):
        if not h.r32(WIN_MAIN): break
        R.tap(back, 60)
    R.run(120)
    free1 = R.free_elements()
    R.check(not h.r32(WIN_MAIN) and free1 == free0, f'the bookcase closed (WIN_MAIN {h.r32(WIN_MAIN):#x}); free elements {free1} after, {free0} before')
    R.shot(tag + '_closed')
    json.dump({'count': n, 'sections': secs, 'ordered': ordered, 'lists': {str(k): v for k, v in lists.items()}, 'fewest_free': [low, low_at],
               'free_before_after': [free0, free1]}, open(os.path.join(a.out, f'{tag}.json'), 'w'), indent=1)
    return done()


if __name__ == '__main__':
    sys.exit(main())
