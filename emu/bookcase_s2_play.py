"""Scenario 2's HQ bookcase in real play (6 Dec 2026, bks2; FIX_S2_BOOKCASE): one of the owner's real Scenario 2 saves continued, an S2 HQ
scene asked for (SYNTHETIC: a scene request, as bookcase_play), the leader placed in front of the bookcase facing it (SYNTHETIC placement:
x 944, z 910, facing 0, the HQ's talk entry), C, yes; every result read from RAM, a picture of each tab.

    python -I emu/bookcase_s2_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--row 182] [--tag T] [--original]

IMAGE: a Definitive image (the S2 bank: S3's engine, its X025 at S3's addresses; the boot through Gabriel's room's Load, as
blacksmith_play), or with --original the player's Scenario 2 disc itself (its own X025 at its own addresses: the table 0x06078BFC, 137
rows; the boot through its title's Continue, as save_original_play; the leader through S2's X008 unit table 0x0605C7F0).
--row: the scene row asked for, Scenario 2's own numbering (182 X1STJI, 171 X1SWA_JI, ...: Work/port/S2bank/scenes.json).

Written: OUT/report_<tag>.txt, OUT/<tag>.json (the table in RAM, the sections, each shown entry with its strings resolved through the
text bank in RAM: the list label, the title, the three details, the text, as X025 draws them; names and classes as placeholders), the
pictures OUT/NN_<tag>_*.png (the front, each tab's first page, the bookcase closed). The bank in RAM (0x00200000) is identified by
matching its first 4 KB to the image's files, then decoded with x5lib. Exit 1 when the bookcase did not open.
(bc7, 15 Dec 2026) With FIX_BOOKCASE_POOL (the text window's first element in the table's area: the frame parts' records) the table is
read from the image's X025 file whose code and table tail are RAM's (the records and their map are over the table's first 2,848 bytes).
--walk: every entry visited with Down after the tabs (as emu/bookcase_play.py), X003's pool read on each page (bookcase_play.pool_state:
the free list, and with the fix the elements lent and left); the pool ran out on a page when nothing is spare (free list + left to lend:
x003_elem_alloc then finds no element and a letter is lost). Exit 1 when it ran out on a page."""
import os, re, sys, json, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
for d_ in (HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc')):
    if d_ not in sys.path: sys.path.insert(0, d_)
import reserves_play as RP                                 # noqa: E402
import blacksmith_play as BSP                              # noqa: E402
import npc_visit as NV                                     # noqa: E402
import banks_s1test as T                                   # noqa: E402
import x5lib                                               # noqa: E402

GSP = 0x0602A054
# X025's places and message bases: S3's engine build (the Definitive) and Scenario 2's own module (its disc)
LAYOUT = {
    'engine': dict(table=0x06078C24, rows=198, entries=0x0607AA8C, count=0x0607B6EC, sections=0x0607B6F4, win_main=0x0607AA74,
                   units=0x0605C5B0, name=0x425, secs=0x426, labels=0x427, text=0x42B, list=0x4E6, title=0x535, info1=0x5F0,
                   info2=0x64E, info3=0x6AD),
    'original': dict(table=0x06078BFC, rows=137, entries=0x0607A6D4, count=0x0607AF64, sections=0x0607AF6C, win_main=0x0607A6BC,
                     units=0x0605C7F0, name=0x47C, secs=0x47D, labels=0x47E, text=0x482, list=0x500, title=0x53A, info1=0x5B8,
                     info2=0x5FF, info3=0x640),
}
CODE = re.compile(r'\{([0-9A-F]{4})\}')


def s32(b): return struct.unpack('>i', b)[0]


class Orig(RP.Run):
    """the player's own disc: its title (scene 2), Start every 120 frames from frame 900, then the Saturn's A 4 frames in 40 (Continue,
    the file), as save_original_play"""
    def boot(self, at_load=None):
        h = self.h
        scene = struct.unpack_from('>h', self.save, 12 + 0x10)[0]
        title, left = False, False
        for fr in range(self.a.frames):
            w = T.where(h)
            sc = w[1] if w else None
            if sc == 2: title = True
            if title and sc not in (0, 2, None): left = True
            if not left: b = ('START',) if sc == 2 and fr >= 900 and fr % 120 in range(60, 64) else ()
            else: b = ('B',) if fr % 40 in range(20, 24) else ()
            self.run(1, b)
            w = T.where(h)
            if w and left and w[1] == scene:
                self.say(f'frame {fr}: the file\'s scene {scene} (entry {w[2]})'); self.run(300); return True
            if w and left and w[1] == 43:
                self.say('a new game began (scene 43): the file was not continued'); break
        self.say(f'NOT LOADED: scene {scene} not reached'); self.shot('not_loaded')
        return False

    def settle(self, frames=600):
        self.run(frames)


class Def(BSP.BS):
    """the Definitive: blacksmith_play's boot (Gabriel's room, the menu's Load, the file), with the menu's cursor moved to Load first:
    it starts on Begin when the memory holds no Scenario 3 save (one_room_play's load2)"""
    def boot(self, at_load=None):
        p = self.p
        if p.boot_to_room() is None: self.say('NOT LOADED: no Gabriel room'); return False
        BSP.OR.to_menu(p); p.run(60)
        p.run(2, ('LEFT',)); p.run(40)
        p.r.shot('menu_load')
        p.tap('B', 60)
        p.r.shot('files')
        for t in range(self.a.frames_):
            p.step(('B',) if t % 40 in range(20, 24) else ())
            w = p.where()
            if w and w[1] == self.scene and not p.in_room() and t > 200:
                self.say(f'frame {t}: the file\'s scene {self.scene} (entry {w[2]})'); p.run(300); return True
        self.say(f'NOT LOADED: scene {self.scene} not reached'); self.shot('not_loaded')
        return False


def image_bank(cue, ram):
    """(name, bytes) of the image's text bank whose first 4 KB are RAM's"""
    from iso import Iso
    disc = Iso(x5lib.track1(cue))
    for e in disc.walk():
        if e['size'] < 4096 or not e['name'].upper().endswith('.BIN'): continue
        d = disc.read(e['lba'], 4096)
        if d == ram[:4096]:
            return e['name'], disc.read(e['lba'], e['size'])
    return None, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--row', type=int, default=182, help='the S2 HQ scene row asked for (S2\'s numbering: 182 X1STJI)')
    ap.add_argument('--tag', default='s2bc'); ap.add_argument('--original', action='store_true')
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    ap.add_argument('--walk', action='store_true', help='(bc7) every entry visited with Down, X003\'s pool read on each page')
    ap.add_argument('--expect-table', help='FILE[@ADDR:ROWS]: an X025 module file (base 0x06078000) whose table the RAM table must '
                    'equal (default the layout\'s address and rows): e.g. Scenario 3\'s own X025 for its bookcase unchanged')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    L = LAYOUT['original' if a.original else 'engine']
    R = Orig(a) if a.original else Def(a)
    h, tag = R.h, a.tag

    def done(rc=None):
        open(os.path.join(a.out, f'report_{tag}.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
        h.close()
        return rc if rc is not None else (1 if R.fails else 0)
    R.say(f'image: {a.image} ({"the player\'s own disc: its own X025" if a.original else "Definitive: the engine\'s X025 in the S2 bank"})')
    if not R.boot(None): R.fails += 1; return done()
    R.settle(); R.shot(tag + '_loaded')
    at = R.request(a.row, 0)
    R.say(f'SYNTHETIC: scene row {a.row} asked for from the field (now {at})')
    R.settle()
    gs = h.r32(GSP)
    lead = h.r32(L['units'] + 4 * h.read(gs + 0x100, 1)[0])
    R.say(f'the leader (unit {h.read(gs + 0x100, 1)[0]}, object {lead:08X}) at ({s32(h.read(lead + 12, 4)) / 65536:g}, '
          f'{s32(h.read(lead + 20, 4)) / 65536:g}) facing {h.r16(lead + 8):#x}')
    h.write(lead + 12, struct.pack('>i', 944 << 16)); h.write(lead + 20, struct.pack('>i', 910 << 16)); h.write(lead + 8, struct.pack('>H', 0))
    R.say('SYNTHETIC: the leader placed in front of the bookcase (944, 910), facing 0')
    R.run(10); R.shot(tag + '_front')
    h.write(L['count'], bytes(4)); h.write(L['win_main'], bytes(4))
    talk, back = NV.buttons(h)
    R.tap(talk, 100)
    up = False
    for k in range(60):
        if s32(h.read(L['count'], 4)) > 0 and h.r32(L['win_main']):
            up = True; break
        R.tap(talk, 36)
    R.run(90)
    R.check(up, f'the bookcase opened (COUNT {s32(h.read(L["count"], 4))}, WIN_MAIN {h.r32(L["win_main"]):#x})')
    if not up: R.shot(tag + '_not_open'); return done(1)
    # ---- the table, the entries, the bank ---------------------------------------------------------------------------------------
    rows = [struct.unpack('>8h', h.read(L['table'] + 16 * i, 16)) for i in range(L['rows'])]
    import bookcase_play as BP_
    ps0 = BP_.pool_state(h) if not a.original else dict(fix=False)
    if ps0['fix']:
        # (bc7) FIX_BOOKCASE_POOL: the table's first 2,848 bytes hold the records and the map; the rows from the image's X025 file
        from iso import Iso
        code, tail = h.read(0x06078000, 0xC24), h.read(L['table'] + 2848, L['rows'] * 16 - 2848)
        disc, fx = Iso(x5lib.track1(a.image)), None
        for e_ in disc.walk():
            if e_['size'] >= 0xC24 + L['rows'] * 16 and e_['name'].upper().endswith('.BIN'):
                d_ = disc.read(e_['lba'], 0xC24 + L['rows'] * 16)
                if d_[:0xC24] == code and d_[0xC24 + 2848:0xC24 + L['rows'] * 16] == tail: fx = (e_['name'], d_); break
        R.check(fx is not None and ps0['frames'] == [8] * 5, f'FIX_BOOKCASE_POOL: the frame parts are records (windows\' heads {ps0["frames"]}); '
                                                             f'the table read from the image\'s {fx[0] if fx else "(no X025 file matches RAM)"}')
        if fx: rows = [struct.unpack_from('>8h', fx[1], 0xC24 + 16 * i) for i in range(L['rows'])]
    end = next((i for i, r in enumerate(rows) if r[0] == -1), len(rows))
    n = s32(h.read(L['count'], 4))
    ent = [struct.unpack('>8h', h.read(L['entries'] + 16 * i, 16)) for i in range(n)]
    secs = [s32(h.read(L['sections'] + 4 * i, 4)) for i in range(16)]
    marks = [i for i, r in enumerate(rows[:end]) if r[0] == 0x7FFF]
    R.say(f'the table in RAM: {end} rows before the first -1 row ({len(rows) - end} -1 rows), section rows at {marks}; '
          f'{n} entries shown, sections {secs}')
    if a.expect_table:
        f_, _, spec = a.expect_table.partition('@')
        at_, nr_ = (int(spec.split(':')[0], 16), int(spec.split(':')[1])) if spec else (L['table'], L['rows'])
        d_ = open(f_, 'rb').read()
        want = [struct.unpack_from('>8h', d_, at_ - 0x06078000 + 16 * i) for i in range(nr_)]
        bad = [i for i in range(nr_) if rows[i] != want[i]]
        R.check(not bad, f'the table in RAM is {os.path.basename(f_)}\'s ({nr_} rows at {at_:08X}; rows differing: {bad[:10]})')
    ram = h.read(0x00200000, 0x10000)
    bname, bdata = image_bank(a.image, ram)
    R.check(bdata is not None, f'the text bank in RAM is the image\'s {bname}')
    if bdata is None: return done(1)
    x = x5lib.X5(bdata, bname)
    S = x.strings

    def text(i):
        if i is None or i < 0 or i >= len(S): return f'<no message {i:#x}>' if i is not None else ''
        t = x5lib.codes_to_text(S[i])
        return CODE.sub(lambda m: {'0003': ' / ', '0012': '<name>'}.get(m.group(1), '{' + m.group(1) + '}'), t).replace('\n', '')
    starts = [v for v in secs if v != -1]

    def sec_of(i):
        s_ = 0
        for k_, v in enumerate(starts):
            if i >= v: s_ = k_
        return s_
    out = []
    for i, e in enumerate(ent):
        lst = f'<name {e[0] & 0xFFF}>' if e[2] == 0x1000 else text((e[2] + L['list']) & 0xFFF)
        i1 = '' if e[4] == -1 else f'<name {e[4] & 0xFFF}>' if e[4] & 0x1000 else text((e[4] & 0xFFF) + L['info1'])
        i2 = '' if e[5] == -1 else f'<class of {e[0] & 63}>' if e[5] == 0x1000 else text(e[5] + L['info2'])
        i3 = '' if e[6] == -1 else text(e[6] + L['info3'])
        out.append(dict(section=sec_of(i), portrait=e[0] & 0xFFFF, list=lst, title=text(e[3] + L['title']), info1=i1, info2=i2,
                        info3=i3, text=text(e[7] + L['text'])))
    labels = [text(L['labels'] + k) for k in range(4)]
    R.say(f'the tabs\' message {L["secs"]:#x}: {text(L["secs"])!r}; the details\' labels: {labels}; the name message {L["name"]:#x}: '
          f'{text(L["name"])!r}')
    for k_ in sorted(set(o['section'] for o in out)):
        R.say(f'  section {k_}: ' + ', '.join(o['list'] for o in out if o['section'] == k_))
    for o in out[:6]:
        R.say(f'  e.g. {o["list"]!r}: {o["title"]!r} | {o["info1"]!r} | {o["info2"]!r} | {o["info3"]!r} | {o["text"][:70]!r}')
    # ---- pictures: each tab's first page (Right), then the bookcase closed ----------------------------------------------------------
    R.run(30)
    for k_ in range(len(starts)):
        R.shot(f'{tag}_tab{k_:02d}')
        R.tap('RIGHT', 40)
    pages = []
    if a.walk and not a.original:              # (bc7) every entry with Down from the first, X003's pool on each page
        for k_ in range(len(starts) + 2): R.tap('LEFT', 30)
        for i in range(n):
            R.run(16)
            ps = BP_.pool_state(h)
            at_ = s32(h.read(0x06079884, 4)) + s32(h.read(0x06079888, 4))
            ps.update(i=i, at=at_, list=out[at_]['list'] if 0 <= at_ < n else '?',
                      glyphs=[len(BP_.window_glyphs(h, h.r32(w_))) for w_ in BP_.WINS])
            pages.append(ps)
            if i < n - 1: R.tap('DOWN', 24)
        sp = [p_.get('spare', p_['free']) for p_ in pages]
        low = min(sp) if sp else -1
        at_low = pages[sp.index(low)] if pages else {}
        R.say(f'walk: {len(pages)} pages; the fewest spare elements {low} (page {at_low.get("at")} {at_low.get("list")!r}: free list '
              f'{at_low.get("free")}, lent {at_low.get("lent", "-")}, glyphs a window (text, portrait, list, details, tabs) {at_low.get("glyphs")}); '
              f'{sum(1 for v in sp if v == 0)} pages with none spare')
        if ps0['fix']:
            R.check(all(p_['frames'] == [8] * 5 and p_['lent_free'] == 0 for p_ in pages), 'every page: the frame parts are records, no lent element on the free list')
        R.check(low > 0, 'X003\'s element pool never ran out on a page (every letter drawn)')
    for k_ in range(6):
        if not h.r32(L['win_main']): break
        R.tap(back, 60)
    R.run(120)
    R.check(not h.r32(L['win_main']), f'the bookcase closed (WIN_MAIN {h.r32(L["win_main"]):#x})')
    R.shot(tag + '_closed')
    json.dump({'image': a.image, 'original': a.original, 'bank': bname, 'rows': end, 'section_rows': marks, 'count': n, 'sections': secs,
               'tabs': text(L['secs']), 'labels': labels, 'entries': out,
               'table': [list(r) for r in rows[:end]], 'pages': pages}, open(os.path.join(a.out, f'{tag}.json'), 'w', encoding='utf-8'), indent=1)
    return done()


if __name__ == '__main__':
    sys.exit(main())
