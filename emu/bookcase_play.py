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
  - (r6bc, 15 Dec 2026) every page: the list's and the record text's glyph elements against the characters X003 draws (see drawn_chars: no
    element for a space, a code 0-30 or the text JSON's line break), each element a sprite in the walked VDP1 command list; on a page with no
    element free, the glyphs read back from their VDP1 textures and the lost letters named.
  - (bkx2) the tab labels in the text cells: the sections window's glyph elements (X003's pool, type 1) read back as characters (each texture in
    VDP1 VRAM matched against the loaded font's bits) give data/text/shared_lines.csv's bc_sections, one label a tab, each placed where
    x025_section_labels centres it (28 k + 10 - w / 2, w the font's advances), and each glyph is a sprite in the walked VDP1 command list;
  - (bkx2) the tab cursor at every tab: its record (0x0603C870, the window's box) 22 x 16 at SECTION x 28 - 1, and in VDP1 its box polygon 6
    wider than high (22 + 2d by 16 + 2d, whatever the pulse d) centred on the tab's label.
  - (bc7, 15 Dec 2026) with FIX_BOOKCASE_POOL (found in RAM: the text window's first element lies in X025's table area, the frame parts'
    records) the table area holds the records and their map: the table is checked past them (0x06078C24 + 2,848 on) and the copy rule runs on
    bookcase_sections.py's table; every page: each window's frame parts are records (8 a window), no lent element on the free list, the
    elements lent (in a window) and those left to lend; "spare" = the free list plus those left (the pool ran out when it is 0). Every
    image: per page the walked VDP1 command list's hash (its raw 32-byte commands in walk order), the hash without the polygons (the cursors'
    pulse), the hash of the 16 x 16 sprites' textures, and the whole list's hash after each of the frames from the Down tap on (pagecmp:
    emu/bookcase_cmp.py compares two runs); the free list's elements (pool indices) before the bookcase opened and after it closed.
Pictures OUT/NN_<tag>_tabKK.png: each section's first page (Right steps through them; KK = SECTION read from RAM), and the page with the fewest
free elements."""
import os, re, sys, csv, json, struct, argparse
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
POOL_PTR, AREA, AREA_N = 0x0603AF7C, 0x06078C24, 40        # (bc7) X003's pool; FIX_BOOKCASE_POOL's records (40 x 52 bytes), then the map (768)
WINS = (0x0607AA74, 0x0607AA78, 0x0607AA7C, 0x0607AA80, 0x0607AA84)
CHAR_REC = lambda u: 0x06033BE0 + u * 0xB0
CODE = re.compile(r'\{([0-9A-F]{4})\}')
FLAGS = 0x06030FA0
# (bkx2) the labels and the tab cursor (decomp/s3/x025.c, x003.c)
WIN_TITLE, SECTION_V, CURSORS, FONT_PTR = 0x0607AA84, 0x0607988C, 0x0603C870, 0x00200000
REPO = os.path.normpath(os.path.join(HERE, '..'))


def vdp1_cmds(h):
    """the walked VDP1 command list now (as battle_prep_play.vdp1_sprites, every drawing command): [dict(cmd, tex, w, h, v=(xa, ya, .. yd))]"""
    import battle_prep_play as BP
    import beetle
    vram = beetle.be16_words(BP.state_sections(h.state_bytes())['VDP1']['VRAM'])
    out, a, seen, stack = [], 0, set(), []
    while a not in seen and len(seen) < 4000 and a + 32 <= len(vram):
        seen.add(a)
        w = struct.unpack_from('>16H', vram, a)
        if w[0] & 0x8000: break
        jp, cmd = (w[0] >> 12) & 7, w[0] & 0xF
        if jp < 4 and cmd <= 7:
            out.append(dict(cmd=cmd, tex=w[4] * 8, w=((w[5] >> 8) & 0x3F) * 8, h=w[5] & 0xFF,
                            v=struct.unpack('>8h', struct.pack('>8H', *w[6:14]))))
        nxt = a + 32
        if jp in (1, 5): nxt = w[1] * 8
        elif jp in (2, 6): stack.append(a + 32); nxt = w[1] * 8
        elif jp in (3, 7): nxt = stack.pop() if stack else a + 32
        a = nxt
    return out, vram


def vdp1_hashes(h):
    """(bc7) the walked VDP1 command list now, as vdp1_cmds walks it: (its commands, sha1 of their raw 32 bytes in walk order, the same without the
    polygons (command 4, the cursors' pulse), sha1 of the 128-byte textures of its 16 x 16 sprites in order)"""
    import hashlib
    import battle_prep_play as BP
    import beetle
    vram = beetle.be16_words(BP.state_sections(h.state_bytes())['VDP1']['VRAM'])
    a, seen, stack, raw = 0, set(), [], []
    while a not in seen and len(seen) < 4000 and a + 32 <= len(vram):
        seen.add(a)
        w = struct.unpack_from('>16H', vram, a)
        if w[0] & 0x8000: break
        jp, cmd = (w[0] >> 12) & 7, w[0] & 0xF
        if jp < 4 and cmd <= 7: raw.append((cmd, bytes(vram[a:a + 32]), w))
        nxt = a + 32
        if jp in (1, 5): nxt = w[1] * 8
        elif jp in (2, 6): stack.append(a + 32); nxt = w[1] * 8
        elif jp in (3, 7): nxt = stack.pop() if stack else a + 32
        a = nxt
    sh = lambda bs: hashlib.sha1(b''.join(bs)).hexdigest()[:16]
    tex = [bytes(vram[w[4] * 8:w[4] * 8 + 128]) for c, _, w in raw if c <= 2 and w[5] == 0x0210]
    return len(raw), sh(r for _, r, _ in raw), sh(r for c, r, _ in raw if c != 4), sh(tex)


def pool_state(h):
    """(bc7) X003's pool with FIX_BOOKCASE_POOL: dict(fix, free, frames (records at each window's head), lent_free (lent elements on the free list),
    lent (in a window), left (of the 40: on no list, type 0), spare (free + left)); without the fix (no record at the text window's head) only free"""
    pool = h.r32(POOL_PTR)
    free, e, n = [], h.r32(FREE_HEAD), 0
    while e and n < 300:
        free.append(e); e = h.r32(e); n += 1
    first = h.r32(h.r32(WINS[0])) if h.r32(WINS[0]) else 0
    if not AREA <= first < AREA + AREA_N * 52:
        return dict(fix=False, free=len(free))
    elems = [h.r32(AREA + 52 * k + 48) for k in range(AREA_N)]
    mp = h.read(AREA + AREA_N * 52, 768)
    mark = lambda x: 0 <= x - pool < 0x3000 and mp[(x - pool) >> 4]
    frames, inwin = [], set()
    for wa in WINS:
        w = h.r32(wa)
        if not w: frames.append(None); continue
        e, k, n, head = h.r32(w), 0, 0, True
        while e and n < 300:
            if head and AREA <= e < AREA + AREA_N * 52: k += 1
            else:
                head = False
                if mark(e): inwin.add(e)
            e = h.r32(e); n += 1
        frames.append(k)
    lf = [x for x in free if mark(x)]
    left = [x for x in elems if x not in inwin and x not in lf and h.r16(x + 4) == 0]
    return dict(fix=True, free=len(free), frames=frames, lent_free=len(lf), lent=len(inwin), left=len(left), spare=len(free) + len(left),
                marked=sum(1 for b in mp if b), elems=len(set(elems)))


def free_list(h):
    """(bc7) the free list as pool indices"""
    pool, out, e = h.r32(POOL_PTR), [], h.r32(FREE_HEAD)
    while e and len(out) < 300:
        out.append((e - pool) // 48); e = h.r32(e)
    return out


def font(h):
    """{code: (advance, frozenset of the glyph's set pixels (row, col) as x003_char lays them: row 0 empty, rows 1-12 the font's)}"""
    base, out = h.r32(FONT_PTR), {}
    for c in range(33, 127):
        r = struct.unpack('>13H', h.read(base + (c - 32) * 26, 26))
        out[c] = (r[0], frozenset((y + 1, x) for y in range(12) for x in range(16) if r[1 + y] >> (15 - x) & 1))
    return out


def glyph_of(tex, fnt):
    """the characters whose bits are exactly one colour's pixels of a 16 x 16 4-bit texture (shifted up to 2 down / right; plain or bold)"""
    px = {}
    for y in range(16):
        for x in range(16):
            b = tex[y * 8 + x // 2]
            v = (b >> 4) if x % 2 == 0 else b & 15
            if v == 15: break          # the end code (x003_glyph ends a row with 0xFFFF; the word after it keeps stale pixels)
            if v: px.setdefault(v, set()).add((y, x))
    sets = [frozenset(s) for s in px.values()]
    hits = []
    for c, (_, m) in fnt.items():
        if not m: continue
        for dy in range(3):
            for dx in range(3):
                s = frozenset((y + dy, x + dx) for y, x in m)
                b = s | frozenset((y, x + 1) for y, x in s)
                if s in sets or b in sets: hits.append(chr(c)); break
            else: continue
            break
    return hits


def expected_labels():
    for r in csv.DictReader(open(os.path.join(REPO, 'data', 'text', 'shared_lines.csv'), encoding='utf-8', newline='')):
        if r['key'] == 'bc_sections': return r['text'].split('{0003}')
    return []


def window_glyphs(h, win):
    """the window's glyph elements (type 1) in its list: [(x, y, texture offset in VDP1 VRAM)]"""
    out, e, n = [], h.r32(win), 0
    while e and n < 300:
        if h.r16(e + 4) == 1:
            x, y = (v - 0x10000 if v & 0x8000 else v for v in (h.r16(e + 8), h.r16(e + 10)))
            out.append((x, y, h.r16(e + 24) * 8))
        e, n = h.r32(e), n + 1
    return out


def s32(b): return struct.unpack('>i', b)[0]


def reading_order(gl):
    """glyph elements [(x, y, tex)] in reading order: rows by y (a dakuten sits 2 higher than its line: x003_char's dy), each by x"""
    rows = []
    for g in sorted(gl, key=lambda g: (g[1], g[0])):
        if rows and g[1] - rows[-1][0][1] <= 4: rows[-1].append(g)
        else: rows.append([g])
    return [g for r in rows for g in sorted(r)]


def lost_letters(want, gl, vram, fnt):
    """(r6bc) which of the characters WANT the window's glyph elements GL lack: each element's texture read as characters
    (glyph_of), matched to WANT in order by the longest common subsequence (a character outside the loaded font, a kana
    byte, matches an element read as none). Returns (the indices in WANT with no element, the elements matched to none)"""
    rd = [glyph_of(vram[t:t + 128], fnt) for _, _, t in reading_order(gl)]
    ok = lambda c, g: (c in g) if ord(c) in fnt else not g
    n, m = len(want), len(rd)
    L = [[0] * (m + 1) for _ in range(n + 1)]
    for a in range(n - 1, -1, -1):
        for b in range(m - 1, -1, -1):
            L[a][b] = L[a + 1][b + 1] + 1 if ok(want[a], rd[b]) else max(L[a + 1][b], L[a][b + 1])
    lost, extra, a, b = [], 0, 0, 0
    while a < n and b < m:
        if ok(want[a], rd[b]) and L[a][b] == L[a + 1][b + 1] + 1: a += 1; b += 1
        elif L[a + 1][b] >= L[a][b + 1]: lost.append(a); a += 1
        else: extra += 1; b += 1
    return lost + list(range(a, n)), extra + m - b


def where(want, k):
    """the characters of WANT (spaces left out) around index k, the lost one in [ ]"""
    s = ''.join(want)
    return s[max(0, k - 8):k] + '[' + s[k] + ']' + s[k + 1:k + 9]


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


def s16v(v): return v - 0x10000 if v & 0x8000 else v


def labels_check(R):
    """(bkx2) the sections window's labels read from the text cells and VDP1 (see the module's doc)"""
    h = R.h
    win, fnt, want = h.r32(WIN_TITLE), font(h), expected_labels()
    cmds, vram = vdp1_cmds(h)
    gl = sorted(window_glyphs(h, win))
    exp = []
    for k, lab in enumerate(want):
        w = sum(fnt[ord(ch)][0] for ch in lab)
        x = 28 * k + 10 - (w >> 1)
        for ch in lab:
            exp.append((k, ch, x)); x += fnt[ord(ch)][0]
    read = [(x, y, tex, glyph_of(vram[tex:tex + 128], fnt)) for x, y, tex in gl]
    base = h.r32(FONT_PTR)
    json.dump({'font_base': base, 'font': {ch: h.read(base + (ord(ch) - 32) * 26, 26).hex() for ch in sorted(set(''.join(want)))},
               'glyphs': [[x, y, tex, vram[tex:tex + 128].hex()] for x, y, tex in gl],
               'sprites': [c for c in cmds if c['cmd'] <= 2 and c['tex'] in {g[2] for g in gl}]},
              open(os.path.join(R.a.out, 'labels_dump.json'), 'w'), indent=0)
    shown = ''.join(c[0] if len(c) == 1 else ('[' + ''.join(c) + ']' if c else '#') for _, _, _, c in read)
    R.say(f'labels: {len(gl)} glyph elements in the sections window, read "{shown}"; want {"/".join(want)} ({len(exp)} characters)')
    R.check(len(read) == len(exp) and all(e[1] in r[3] for e, r in zip(exp, read)),
            'the labels in the text cells are bc_sections\' (' + ' '.join(
                f'{lab}:{"".join(r[3][0] if r[3] else "#" for (k_, _, _), r in zip(exp, read) if k_ == k)}' for k, lab in enumerate(want)) + ')')
    offs = sorted({r[0] - e[2] for e, r in zip(exp, read)})
    R.check(len(read) == len(exp) and len(offs) == 1,
            f'each label centred on its tab as x025_section_labels places it (28 k + 10 - w / 2; element x - that: {offs}); widths ' +
            ', '.join(f'{lab} {sum(fnt[ord(c)][0] for c in lab)}' for lab in want))
    spr = {c['tex']: c for c in cmds if c['cmd'] <= 2}
    drawn = [r for r in read if r[2] in spr]
    doffs = sorted({spr[r[2]]['v'][0] - r[0] for r in drawn})
    R.check(len(drawn) == len(read) and len(doffs) == 1,
            f'VDP1: every label glyph is a sprite in the walked command list ({len(drawn)} of {len(read)}; sprite x - element x {doffs})')
    return shown


def cursor_check(R, sec):
    """(bkx2) the tab cursor at SECTION sec: its record and its VDP1 box (see the module's doc)"""
    h = R.h
    win = h.r32(WIN_TITLE)
    recs = [CURSORS + 32 * i for i in range(4) if h.r32(CURSORS + 32 * i) == win and h.r16(CURSORS + 32 * i + 26) == 0]
    if not recs:
        R.check(False, f'tab {sec}: no box cursor on the sections window'); return
    r = recs[0]
    cw, ch, tx, cx = (s16v(h.r16(r + o)) for o in (16, 18, 8, 4))
    wcx, wcy, ww, wh = (s16v(h.r16(win + o)) for o in (12, 14, 8, 10))
    left, top = wcx - ww // 2, wcy - wh // 2
    R.check((cw, ch) == (22, 16) and tx == cx == 28 * sec - 1,
            f'tab {sec}: the cursor record {cw} x {ch} at x {cx} (target {tx}; want 22 x 16 at {28 * sec - 1})')
    cmds, _ = vdp1_cmds(h)
    row = []
    for c in cmds:
        if c['cmd'] != 4: continue
        xa, ya, xb, yb, xc, yc, xd, yd = c['v']
        if abs((ya + yc) / 2 + 120 - (top + 7.5)) > 2: continue
        row.append((xb - xa + 1, yc - ya + 1, (xa + xb) / 2 + 160))
    want_c = left + 28 * sec + 10
    box = [b for b in row if b[0] - b[1] == 6 and abs(b[2] - want_c) <= 1]
    R.check(len(box) == 1 and not [b for b in row if b[0] == b[1]],
            f'tab {sec}: VDP1 the cursor box {box[0][0] if box else "-"} x {box[0][1] if box else "-"} centred at {box[0][2] if box else "-"} '
            f'(the label\'s centre {want_c}); the title row\'s polygons {row}')


def disp(s):
    """(bkx2) a name for the report: a record's name bytes (latin1 here) read as Shift-JIS (half-width kana where the record holds them)"""
    return s.encode('latin1', 'replace').decode('cp932', 'replace')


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
    ap.add_argument('--steps', action='store_true', help='(bc7) the VDP1 command list\'s hash after each frame of each Down tap (slower)')
    a = ap.parse_args()
    sys.stdout.reconfigure(encoding='utf-8', errors='replace')     # (bkx2) record names in kana
    if os.path.isfile(os.path.join(a.out, 'skip')):                 # (bkx2) a queued run made redundant: left out
        print(f'{a.out}/skip: this run is left out ({open(os.path.join(a.out, "skip"), encoding="utf-8").read().strip()})')
        return 0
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
    flist0 = free_list(h)
    # (bkx2) nothing written there: X025's words are read until they change (another overlay may be resident at 0x06078000 in the field)
    old = (h.read(COUNT, 4), h.r32(WIN_MAIN))
    talk, back = NV.buttons(h)
    R.tap(talk, 100)
    up = False
    for k in range(60):
        if (h.read(COUNT, 4), h.r32(WIN_MAIN)) != old and 0 < s32(h.read(COUNT, 4)) <= 198 and h.r32(WIN_MAIN):
            up = True; break
        R.tap(talk, 36)
    R.run(90)
    R.check(up, f'the bookcase opened (COUNT {s32(h.read(COUNT, 4))}, WIN_MAIN {h.r32(WIN_MAIN):#x})')
    if not up: R.shot(tag + '_not_open'); return done()
    # ---- the table and the entries --------------------------------------------------------------------------------------
    disc = open(a.x025, 'rb').read()
    want = BC.table(disc)
    ram = h.read(TABLE, 198 * 16)
    ps0 = pool_state(h)
    if ps0['fix']:
        # (bc7) FIX_BOOKCASE_POOL: the table's first 2,848 bytes hold the frame parts' records and their map once the windows are open
        used = AREA_N * 52 + 768
        R.say(f'FIX_BOOKCASE_POOL: the frame parts are records over the table (windows\' heads {ps0["frames"]}; {ps0["marked"]} map bytes set, '
              f'{ps0["elems"]} elements)')
        R.check(ps0['frames'] == [8] * 5 and ps0['marked'] == AREA_N and ps0['elems'] == AREA_N,
                'the 40 frame parts (8 a window) are records, each element marked in the map once')
        R.check(ram[used:] == want[used:], f'the table in RAM past the records and the map ({used} bytes on) is bookcase_sections.py\'s from '
                                          f'{os.path.basename(a.x025)} (the sections\' order)')
        ram = want
    else:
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
        lists.setdefault(k_, []).append(f'{disp(name(e))} [{rec}]')
        if sec_of_rec.get(rec) != k_: wrong.append((i, rec, k_, sec_of_rec.get(rec)))
    R.check(not wrong, f'every shown entry in its record\'s section of data/bookcase_sections.csv ({len(wrong)} not: {wrong[:6]})')
    left = sum(k for s_, _, k, _ in BC.order() if s_ is None)     # (rows left out: a section row each, after the 11th; none since BK2)
    R.check(len(starts) == 11 + left and starts[11:] == [n] * left,
            f'11 sections, then the {left} rows left out as empty sections at the count ({starts})')
    by = {}
    for i, e in enumerate(ent): by.setdefault(game_sec(i), []).append(name(e))
    if ordered:
        R.check(all([fold(x) for x in v] == sorted(fold(x) for x in v) for v in by.values()), 'BOOKCASE_ORDERED: each section in name order')
    else:
        R.check([strip(e) for e in ent] == [strip(e) for e, _ in exp], 'each section in the table\'s order (the sheet\'s)')
    for k_ in sorted(lists): R.say(f'  section {k_}: ' + ', '.join(lists[k_]))
    # ---- (bkx2) the labels, then each section's first page (Right) with its cursor, then back (Left), then every entry (Down) ---
    R.run(30)
    labels_read = labels_check(R)
    visited, tabs = [], {}
    for k_ in range(13):
        sec = s32(h.read(SECTION_V, 4))
        if visited and sec == visited[-1]: break
        visited.append(sec)
        idx = s32(h.read(0x06079884, 4)) + s32(h.read(0x06079888, 4))
        tabs[sec] = disp(name(ent[idx])) if 0 <= idx < n else '?'
        R.shot(f'{tag}_tab{sec:02d}')
        cursor_check(R, sec)
        R.tap('RIGHT', 60)
    st_ = starts + [n] * 12                    # (a switch-off image has 11 starts and no rows past them)
    nonempty = [k_ for k_ in range(11) if st_[k_] < st_[k_ + 1]]
    R.say(f'tabs reached with Right: {visited} (first entries {tabs}); sections with entries: {nonempty}')
    R.check(visited == nonempty, 'Right steps through every section with entries, in order (one picture each)')
    for k_ in range(13): R.tap('LEFT', 30)
    low, low_at = 999, -1
    pages = []                                 # (bkx2) each page: free elements, the list's and the text's glyphs (drawn, wanted)
    fnt = font(h)

    def drawn_chars(t):
        """(r6bc) the characters of a text that X003 makes glyph elements for, in order. R.label expands {0011} n (17: unit n - 1's
        name, x003_expand) and drops every other {XXXX} code: x003_print_codes makes an element only for a code above 30
        (x003_char); 0-30 are its control codes (3 the line feed, 7 the style reset, 8-10 colour/style/size with a value, ...),
        and the record texts (X5JINMEI 0x42B on) hold no code above 30 written as {XXXX}. Not drawn either: a space (32:
        x003_char frees its element and returns the advance), and the line break after each {0003} in the text JSON, which is
        x5lib.codes_to_text's layout, no code (text_to_codes ignores it). Counting that '\\n' as a glyph made every record's
        text 3-5 'short' (one a line)."""
        return [c for c in R.label(t or '') if c not in ' \n']
    unspr, pool_out, steps = [0, 0], [], []
    for i in range(n):
        R.run(16)
        f = R.free_elements()
        ps = pool_state(h)
        vh = vdp1_hashes(h)
        if ps['fix']: f = ps['spare']          # (bc7) the free list plus the elements left to lend
        top = s32(h.read(0x06079884, 4))
        at = top + s32(h.read(0x06079888, 4))  # (r6bc) the entry the cursor is on, read from RAM (the walk's i, unless a page was skipped)
        if f < low: low, low_at = f, at
        lwant = [c for j in range(top, min(top + 4, n)) if ent[j][2] != -1
                 for c in drawn_chars(R.recname(ent[j][0] & 0xFFF) if ent[j][2] == 0x1000 else text.get((ent[j][2] + 0x4E6) & 0xFFF))]
        mwant = drawn_chars(text.get((ent[at][7] + 0x42B) & 0xFFFF)) if 0 <= at < n else []
        lgl, mgl = window_glyphs(h, h.r32(0x0607AA7C)), window_glyphs(h, h.r32(WIN_MAIN))
        ig = len(window_glyphs(h, h.r32(0x0607AA80)))
        tg = len(window_glyphs(h, h.r32(WIN_TITLE)))
        cmds, vram = vdp1_cmds(h)             # (r6bc) VDP1: each list and text glyph element a sprite in the walked command list
        spr = {c['tex'] for c in cmds if c['cmd'] <= 2}
        ns = sum(1 for g in lgl + mgl if g[2] in spr)
        unspr[0] += ns; unspr[1] += len(lgl) + len(mgl)
        p = dict(i=i, at=at, name=disp(name(ent[at])) if 0 <= at < n else '?', free=f, list=[len(lgl), len(lwant)],
                 text=[len(mgl), len(mwant)], info=ig, title=tg, sprites=[ns, len(lgl) + len(mgl)], pool=ps, vdp1=vh, steps=steps)
        if f == 0 or len(lgl) < len(lwant) or len(mgl) < len(mwant):
            # (r6bc) a page that used the pool up: its list and text glyphs read back from their VDP1 textures, the lost ones named
            ll, le = lost_letters(lwant, lgl, vram, fnt)
            ml, me = lost_letters(mwant, mgl, vram, fnt)
            p.update(list_lost=[where(lwant, k) for k in ll], text_lost=[where(mwant, k) for k in ml], unmatched=[le, me])
            pool_out.append(p)
        pages.append(p)
        steps = []
        if i < n - 1:                          # (bc7) R.tap('DOWN', 24), the command list's hash after each frame
            for t in range(27):
                R.run(1, ('DOWN',) if t < 3 else ())
                steps.append(vdp1_hashes(h)[1] if a.steps else '')
    short = [p for p in pages if p['list'][0] < p['list'][1] or p['text'][0] < p['text'][1]]
    R.say(f'the fewest free elements of 256 on a page: {low} (entry {low_at}, {disp(name(ent[low_at]))}); {free0} free before the bookcase opened; '
          f'{sum(1 for p in pages if p["free"] == 0)} of {n} pages with none free')
    if [p for p in pages if p['at'] != p['i']]:
        R.say(f'  the cursor\'s entry is not the walk\'s on {sum(1 for p in pages if p["at"] != p["i"])} pages (the page is the cursor\'s)')
    for p in short: R.say(f'  page {p["i"]} {p["name"]}: free {p["free"]}, list glyphs {p["list"][0]} of {p["list"][1]}, text glyphs '
                          f'{p["text"][0]} of {p["text"][1]}, details {p["info"]}, labels {p["title"]}')
    for p in pool_out: R.say(f'  pool used up: page {p["i"]} {p["name"]}: list {p["list"][0]} of {p["list"][1]} lost {p["list_lost"] or "none"}, '
                             f'text {p["text"][0]} of {p["text"][1]} lost {p["text_lost"] or "none"} (glyphs read as no wanted letter: '
                             f'{p["unmatched"]}), details {p["info"]}, labels {p["title"]}; VDP1 sprites {p["sprites"][0]} of {p["sprites"][1]}')
    R.check(unspr[0] == unspr[1], f'VDP1: every list and text glyph element on every page is a sprite in the walked command list '
                                  f'({unspr[0]} of {unspr[1]})')
    R.check(not short, f'every page drew all its list and text glyphs ({len(short)} short)')
    fixp = [p for p in pages if p['pool']['fix']]
    if fixp:
        R.say(f'FIX_BOOKCASE_POOL: the fewest spare (free list + left to lend) {min(p["pool"]["spare"] for p in fixp)}; elements lent on '
              f'{sum(1 for p in fixp if p["pool"]["lent"])} pages (at most {max(p["pool"]["lent"] for p in fixp)}); the free list at its fewest '
              f'{min(p["pool"]["free"] for p in fixp)}')
        R.check(all(p['pool']['frames'] == [8] * 5 for p in fixp), 'every page: each window\'s 8 frame parts are records')
        R.check(all(p['pool']['lent_free'] == 0 for p in fixp), 'every page: no lent element on the free list')
        R.check(all(p['pool']['lent'] + p['pool']['left'] == AREA_N for p in fixp), 'every page: each of the 40 elements lent (in a window) or left to lend')
    R.check(low > 0, 'X003\'s element pool never ran out on a page')
    for i in range(n - 1 - low_at): R.tap('UP', 24)
    R.run(30); R.shot(f'{tag}_fewest_free')
    for k_ in range(6):
        if not h.r32(WIN_MAIN): break
        R.tap(back, 60)
    R.run(120)
    free1 = R.free_elements()
    flist1 = free_list(h)
    R.check(not h.r32(WIN_MAIN) and free1 == free0, f'the bookcase closed (WIN_MAIN {h.r32(WIN_MAIN):#x}); free elements {free1} after, {free0} before')
    R.shot(tag + '_closed')
    json.dump({'count': n, 'sections': secs, 'ordered': ordered, 'lists': {str(k): v for k, v in lists.items()}, 'fewest_free': [low, low_at],
               'free_before_after': [free0, free1], 'free_list': [flist0, flist1], 'labels_read': labels_read, 'tabs': {str(k): v for k, v in tabs.items()}, 'pages': pages},
              open(os.path.join(a.out, f'{tag}.json'), 'w'), indent=1)
    return done()


if __name__ == '__main__':
    sys.exit(main())
