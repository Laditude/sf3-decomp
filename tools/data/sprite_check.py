"""Sprite validator: does every actor a ported field scene places find a sprite on Scenario 3's engine?

    python -I sprite_check.py PORT_DIR --src S1|S2 [--work WORK] [--all]
    python -I sprite_check.py --self-test

PORT_DIR: tools/port/port_scenes.py's output (scenes.json, report.txt, mod/); WORK: the folder it was made from
(WORK/port/<S>/<scene>.BIN, retarget.py's files before port_scenes; default: PORT_DIR's grandparent). One line per
problem the port made, 'S2 scene N NAME: what'; exit 1 when there is any. --all also prints the problems the source
scene has on its own engine (inherited: the port keeps the source's behaviour, not a port fault).

What the engine does (decomp/s3/x005.c, x008.c, x022.c; 24 Nov 2026, docs/OPEN_ISSUES.md O60): a field scene's start
(X008 export 0) resets X005's sprite directory, registers the row's sheet (CHR) at 0x210000 and the leader's field
set, then places the header's actor list (slot 3); the scene's code adds more with X022 8/9 (cutscene_start,
actors_add), X008 2 (statics_place) and X005 2 (obj_create). Each actor is obj_create(0x1000 | code): code <= 59 is a
character, whose sprite id is the character's own; X005 0x0603CB08 makes the sprite instance only when the id is in the
directory (else +88 stays 0, +92 0, and a scene that sets +92 to 1 itself draws a null instance: 1ST's ADDRESS ERROR).
The directory holds the entries ({s16 id, ..., +10 variant}, 24 bytes, -1 ends) of every sheet registered: the row's
CHR, the sheets the scene loads by file id (retarget.py's 'files'), the character sets X022 4 (load_char_sprites,
{s16 character, s16 variant} pairs) and X008 20 (one character, r4) load, and the leader's.

The model, for the source scene on its own engine and for the port on S3's, the same file layout (retarget and the
port only rewrite words): the sprite ids X005 2 treats as markers (kind 4: no sprite) or kind 8 differ (S1/S2's X005:
0xC7 and 0x11E; S3's: 0xC7, 0x11F, 0x166, 0x17D and 0x181; 0x127 kind 8 on all); a sheet's character entry with a
variant byte v registers on S1/S2 when v & (tier ^ 2) and on S3 when tier == v (the same for v = 1, the only value
the discs' sheets use). A problem at a place where the source had one too is inherited; the others are the port's
(character ids the port renumbered in one list and not in another, a marker id that became a sprite).
Not modelled: battle scenes (X007 registers the units' sets), sheets chosen at run time (a file id from a table:
reported as 'dynamic' and the file's characters not checked)."""
import os, sys, json, struct, re

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.normpath(os.path.join(HERE, '..'))
sys.path.insert(0, os.path.join(TOOLS, 'port'))
import charmap

B = 0x0605E000
X005_CREATE = 0x0603C918          # X005 export 2 obj_create(code, x, y, z)
X008_PLACE = 0x06054518           # X008 export 2 statics_place(list, first id)
X008_CHAR = 0x06054590            # X008 export 20 char_sprite(c, async): character c's field set
X022_SPRITES = 0x06070030         # X022 export 4 load_char_sprites(list, dest)
X022_LISTS = (0x06070060, 0x0607006C)      # X022 exports 8 cutscene_start, 9 actors_add
ENGINES = {
    'S3': dict(marker={0xC7, 0x11F, 0x166, 0x17D, 0x181, 0x127}, registers=lambda v, t: t == v),
    'S2': dict(marker={0xC7, 0x11E, 0x127}, registers=lambda v, t: bool(v & (t ^ 2))),
}
ENGINES['S1'] = ENGINES['S2']
LEADER = {'S1': 0x00, 'S2': 0x14}  # the bank's leader (campaign.json banks; X008's field start loads its set)


def sheet(d):
    """a sheet's directory: [(sprite id, variant byte)]"""
    out, o = [], 0
    while o + 24 <= len(d):
        i = struct.unpack_from('>h', d, o)[0]
        if i == -1: break
        out.append((i & 0xFFFF, d[o + 10])); o += 24
    return out


def lists(d, at, size, stop=-1):
    """records of SIZE bytes from address AT to the s16 STOP: [(address, s16 first word)]"""
    out, o = [], at - B
    while 0 <= o and o + size <= len(d):
        c = struct.unpack_from('>h', d, o)[0]
        if c == stop: return out
        out.append((at + o - (at - B), c)); o += size
    return out


def _r4(d, i):
    """r4 at the call at i: a literal (mov #imm, mov.w / mov.l @(disp,PC)) set nearby, or None"""
    for j in [i + 2] + list(range(i - 2, max(-2, i - 40), -2)):
        w = charmap._w(d, j)
        if w >> 8 == 0xE4: return w & 0xFF if w < 0xE480 else (w & 0xFF) - 0x100
        if w >> 8 == 0x94:
            a = j + 4 + 2 * (w & 0xFF)
            return struct.unpack_from('>h', d, a)[0] if a + 2 <= len(d) else None
        v = charmap._pc_literal(d, j, 4)
        if v is not None: return v
        if charmap._writes(w, 4) or (j != i + 2 and charmap._is_call(w)): return None
    return None


def scan(d, field):
    """a scene file's actors and sprite loads: {'refs': [(where, code)], 'chars': {character: where},
    'dynamic': [where]}. Calls are found as charmap does (the S3 engine's export addresses, after retarget)"""
    refs, chars, dyn = [], {}, []
    saved = charmap._saved_reg_targets(d)
    for i in range(0, len(d) - 3, 2):
        if charmap._w(d, i) & 0xF0FF not in charmap.CALLS: continue
        t = saved.get(i) or charmap._call_target(d, i)
        if t in X022_LISTS or t == X008_PLACE:
            p = charmap.r4_literal(d, i)
            if p is not None:
                refs += [(f'list {p:08X} record {k}', c) for k, (a, c) in enumerate(lists(d, p, 24))]
        elif t == X005_CREATE:
            v = _r4(d, i)
            if v is not None and v >> 12 == 1: refs.append((f'obj_create at {B + i:08X}', v & 0xFFF))
        elif t == X022_SPRITES:
            p = charmap.r4_literal(d, i)
            if p is None: dyn.append(f'X022 4 at {B + i:08X} (list not a literal)'); continue
            for a, c in lists(d, p, 4): chars.setdefault(c, f'X022 4 list {p:08X}')
        elif t == X008_CHAR:
            v = _r4(d, i)
            if v is None: dyn.append(f'X008 20 at {B + i:08X} (character not a literal)')
            else: chars.setdefault(v, f'X008 20 at {B + i:08X}')
    if field and len(d) >= 0x30 and struct.unpack_from('>I', d, 0)[0] == 0xD001402B:
        p = struct.unpack_from('>I', d, 0x24)[0]
        refs += [(f'header list {p:08X} record {k}', c) for k, (a, c) in enumerate(lists(d, p, 24))]
    return dict(refs=refs, chars=chars, dynamic=dyn)


def problems(sc, sheets, engine, leader, source=None):
    """[(where, code, why)] of a scan on ENGINE: the sheets' entries [(id, variant)], the leader's character; SOURCE:
    the source's engine (the port's wording)"""
    e = ENGINES[engine]
    ids = {i for i, v in sheets}
    tiers = {i: [t for t in range(3) if v == 0 or e['registers'](v, t)] for i, v in sheets if i <= 59}
    out = []
    for where, code in sc['refs']:
        c = code & 0xFFF
        if code < 0 or (code | 0x1000) >> 12 != 1: continue                          # not a sprite object
        if c in e['marker']:                                                            # no sprite needed here
            if source and c not in ENGINES[source]['marker'] and c in ids:
                out.append((where, code, f'sprite {c:#x}: drawn on {source}\'s engine (its sheet has it), a marker with '
                            f'no sprite on this one (X005 2 makes kind 4 or 8)'))
            continue
        if c <= 59:
            if c == leader or c in sc['chars']: continue
            if c in tiers and tiers[c]: continue
            why = (f'character {c}: its set is in the sheets only for a tier no class reaches on this engine'
                   if c in tiers else f'character {c}: no sprite set loaded (X022 4 / X008 20 load '
                   f'{sorted(sc["chars"]) or "none"}; the sheets hold no entry {c}; the leader is {leader})')
            if sc['dynamic']: why += '; the scene also loads sets chosen at run time: ' + ', '.join(sc['dynamic'])
            out.append((where, code, why))
        elif c not in ids:
            out.append((where, code, f'sprite {c:#x}: in no sheet the scene registers ({len(ids)} ids)'
                        + (f' (a marker, no sprite needed, on {source}\'s engine)'
                           if source and c in ENGINES[source]['marker'] else '')))
    return out


def file_names(port):
    """{merged file id: name} from port_scenes.py's report"""
    out = {}
    for ln in open(os.path.join(port, 'report.txt'), encoding='utf-8'):
        m = re.match(r'file (\d+) (\S+) (\d+)$', ln.strip())
        if m: out[int(m.group(1))] = m.group(2)
    return out


def check_port(port, tag, work, show_all=False):
    """the port's problems -> (new problems, inherited problems, scenes checked)"""
    sys.path.insert(0, os.path.join(TOOLS, 'disc')); sys.path.insert(0, os.path.join(TOOLS, 'text'))
    import x5lib
    from iso import Iso
    import port_scenes
    cmap = port_scenes.SOURCES[tag].get('charmap') or {}
    iso = Iso(x5lib.DISCS[tag]); by = {e['dirindex']: e for e in iso.walk()}
    sj = json.load(open(os.path.join(port, 'scenes.json'), encoding='utf-8'))
    rows = sj['banks'][str(port_scenes.SOURCES[tag]['bank'])]['rows']
    names = file_names(port)
    mod = os.path.join(port, 'mod')
    new, old, n, seen = [], [], 0, set()
    for r, row in enumerate(rows):
        m = re.match(r'%s scene (\d+) \((\S+)\)$' % tag, row.get('note', ''))
        if not m or int(m.group(1)) != r: continue            # not ported (another row's files)
        x1n = m.group(2)
        if int(row['chp'], 16) or x1n.startswith('X1BTL'): continue   # battles: not modelled
        src = os.path.join(work, 'port', tag, x1n)
        if not os.path.exists(src): continue
        n += 1
        d_port = open(os.path.join(mod, names[row['x1']]), 'rb').read()
        d_src = open(src, 'rb').read()
        chr_ = open(os.path.join(mod, names[row['chr']]), 'rb').read()
        sheets = sheet(chr_)
        rj = os.path.join(work, 'port', tag, x1n[:-4] + '.json')
        for f in (json.load(open(rj, encoding='utf-8')).get('files', []) if os.path.exists(rj) else []):
            if f.get('name') and f['name'].endswith(('.CHR', '.CHP')) and f.get('src_id') in by:
                e = by[f['src_id']]
                sheets += sheet(iso.read(e['lba'], min(e['size'], 0x4000)))
        lead = LEADER[tag]
        p_src = problems(scan(d_src, True), sheets, tag, lead)
        p_port = problems(scan(d_port, True), sheets, 'S3', cmap.get(lead, lead), tag)
        at_src = {w for w, c, y in p_src}
        for w, c, y in p_port:
            (old if w in at_src else new).append(f'{tag} scene {r} {x1n}: {w}: {y}')
    return new, old, n


def run(port, tag, work, show_all=False, label=''):
    new, old, n = check_port(port, tag, work)
    for t in new: print(label + t)
    if show_all:
        for t in old: print(label + 'inherited: ' + t)
    print(f'{label}{n} {tag} field scenes checked: {len(new)} problems the port made, {len(old)} the source has itself')
    return len(new)


# ------------------------------------------------------------------------------------------------ self-test

def _scene(header_list=(), calls=(), data=b''):
    """a synthetic field scene: the header (slot 3 -> a list at 0x0605F000), then for each call (export, r4 value):
    mov.l @(disp,PC),r4 / mov.l @(disp,PC),r0 / jsr @r0 / nop from 0x100, a literal pool at 0x400; data from 0x0605F000"""
    d = bytearray(0x3000)
    struct.pack_into('>I', d, 0, 0xD001402B)
    struct.pack_into('>I', d, 0x24, 0x0605F000)
    o, lists_at = 0x100, 0x1000
    for k, c in enumerate(header_list):
        struct.pack_into('>h', d, lists_at + 24 * k, c)
    struct.pack_into('>h', d, lists_at + 24 * len(header_list), -1)
    pool = 0x400
    for t, v in calls:
        d4 = (pool - ((o + 4) & ~3)) // 4; struct.pack_into('>HH', d, o, 0xD400 | d4, 0xD000 | (d4 + 1))
        struct.pack_into('>II', d, pool, v, t)
        struct.pack_into('>HH', d, o + 4, 0x400B, 0x0009)
        o += 8; pool += 8
    for a, blob in data: d[a - B:a - B + len(blob)] = blob
    return bytes(d)


def self_test():
    rec = lambda *codes: b''.join(struct.pack('>h', c) + bytes(22) for c in codes) + b'\xff\xff'
    pairs = lambda *ids: b''.join(struct.pack('>hh', i, 1) for i in ids) + b'\xff\xff'
    # O60: actors_add names 7 (S2's 0x1F renumbered), the sprite list still loads 31 -> 7 has no set on S3
    d = _scene(calls=[(X022_SPRITES, 0x06060000), (X022_LISTS[1], 0x06060100)],
               data=[(0x06060000, pairs(31, 32)), (0x06060100, rec(7, 32))])
    p = problems(scan(d, True), [(0x9E, 0)], 'S3', 0x14)
    assert len(p) == 1 and p[0][1] == 7 and 'no sprite set' in p[0][2], p
    d = _scene(calls=[(X022_SPRITES, 0x06060000), (X022_LISTS[1], 0x06060100)],
               data=[(0x06060000, pairs(7, 32)), (0x06060100, rec(7, 32))])
    assert problems(scan(d, True), [], 'S3', 0x14) == []
    # the header's list: a sprite in the sheet, one not, the leader, a marker on each engine
    d = _scene(header_list=(0x9E, 0x9F, 0x14, 0x11E, 0x166))
    p = problems(scan(d, True), [(0x9E, 0)], 'S3', 0x14)
    assert [c for w, c, y in p] == [0x9F, 0x11E], p
    p = problems(scan(d, True), [(0x9E, 0)], 'S2', 0x14)
    assert [c for w, c, y in p] == [0x9F, 0x166], p
    p = problems(scan(d, True), [(0x9E, 0), (0x9F, 0), (0x11E, 0), (0x166, 0)], 'S3', 0x14, 'S2')
    assert [c for w, c, y in p] == [0x166] and 'a marker' in p[0][2], p     # drawn on S2, no sprite on S3
    # a character carried by the sheet with variant 1: tier 1 on both engines
    d = _scene(header_list=(5,))
    assert problems(scan(d, True), [(5, 1)], 'S3', 0x14) == []
    assert problems(scan(d, True), [(5, 3)], 'S3', 0x14) and not problems(scan(d, True), [(5, 3)], 'S2', 0x14)
    # obj_create with a literal code; X008 20 with a literal character
    d = _scene(calls=[(X005_CREATE, 0x10A1), (X008_CHAR, 9), (X022_LISTS[0], 0x06060100)],
               data=[(0x06060100, rec(9))])
    p = problems(scan(d, True), [], 'S3', 0x14)
    assert [c for w, c, y in p] == [0xA1], p
    print('self-test ok')


def main():
    a = sys.argv[1:]
    if '--self-test' in a: return self_test()
    if len(a) < 3 or a[1] != '--src': sys.exit(__doc__)
    port, tag = a[0], a[2]
    work = a[a.index('--work') + 1] if '--work' in a else os.path.dirname(os.path.dirname(os.path.abspath(port)))
    sys.exit(1 if run(port, tag, work, '--all' in a) else 0)


if __name__ == '__main__':
    main()
