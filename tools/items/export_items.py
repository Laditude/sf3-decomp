"""Every item as an Excel workbook, for planning: the merged SF3 item table and Shining the Holy Ark's
items, with icons. The workbook holds game text and icons read from the player's discs, so write it
to the Work folder, never into the repository.

    python export_items.py OUT.xlsx [--work WORK] [--stha DISC.bin] [--sf3tools RESOURCES_DIR]

Sheets:
  SF3 items   the table SF3X builds (patches/sf3x/build_sf3x.py): S3's 300 rows, items_ext.json and the
              ported scenarios' own items (WORK/port/*bank/scenes.json "items"); every row field decoded
              (docs/WEAPON_TYPES_AUDIT.md 2.1), the S1/S2 ids of items with the same name.
  StHA items  Shining the Holy Ark's 210 items: icon, name and its type/effect line (the map text banks,
              strings 0x48D + n and 0x3BB + n; icon n of X07's table A), and the SF3 items with an
              identical icon.
  Codes       the code lists used.

Sources: S3 X002 rows 0x0602D54C (24 bytes), X5SAMPLE names 0x51C + id, descriptions 0x3A6 + id, weapon
type names 0x81B + type; icons: ITEM_CG.DAT at X011's offsets (300), palette X003 +0x4780, word-LZSS
24x24 8 bpp. Spell, special and weapon-spell names come from SF3Tools' lists when --sf3tools is given
(else ids). StHA: X07 icons (table A), X09 +0x64 palette, M101.MDX's text bank (chunk 0)."""
import os, sys, io, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.join(HERE, '..')
for d in ('disc', 'text', 'port'): sys.path.insert(0, os.path.join(TOOLS, d))
import x5lib, wlzss
from iso import Iso

S3_ROWS, ROW, OLD = 0x0602D54C, 24, 300
S3_NAMES, S3_DESCS, S3_TYPES = 0x51C, 0x3A6, 0x81B
ITEM_CG_TABLE = 0x0606BAAC - 0x06068000            # X011: 300 u32 icon offsets into ITEM_CG.DAT
STHA_NAMES, STHA_DESCS, STHA_ITEMS = 0x48D, 0x3BB, 210
STHA_BASE = 0x00218000                              # .MES / MDX text banks load here

STAT = {0x00: '', 0x01: 'Attack', 0x02: 'Defense', 0x03: 'Agility', 0x04: 'Move', 0x05: 'Luck',
        0x06: 'Turns', 0x07: 'HP regen', 0x08: 'MP regen', 0x09: 'Earth res?', 0x0A: 'Fire res',
        0x0B: 'Ice res', 0x0C: 'Spark res', 0x0D: 'Wind res', 0x0E: 'Light res', 0x0F: 'Dark res',
        0x10: 'Unknown res', 0x11: 'Weapon spell', 0x12: 'Special', 0x13: 'Critical', 0x14: 'Counter',
        0x15: 'Curse res'}
EFFECTIVE = {0: '', 1: 'Sword (beats axe/mace)', 2: 'Lance (beats sword)', 3: 'Axe/Mace (beats lance)',
             4: 'Bow (vs flying)', 5: 'Magic/Rod (vs listed classes)', 6: 'Holy/Ankh (vs listed classes)',
             7: 'Demon/Wand (vs listed classes)', 8: 'Vandal (vs listed classes)'}
FLAGS = [(0x01, 'Cursed'), (0x02, 'Can crack'), (0x04, 'Healing item'), (0x08, 'Cannot unequip'),
         (0x10, 'Rare'), (0x20, 'Rare message only'), (0x40, 'Healing item (higher tier)'), (0x80, 'Flag 0x80')]
REQS = [(0x01, 'Promoted'), (0x02, '2nd promotion'), (0x04, 'Hero'), (0x08, 'Male'), (0x10, 'Female'),
        (0x20, 'Req 0x20'), (0x40, 'Req 0x40'), (0x80, 'Req 0x80')]


def bits(v, names): return ', '.join(n for b, n in names if v & b)


def category(t):
    if t == 0: return 'none'
    if t == 1: return 'consumable'
    if t < 10: return 'not equippable'
    if t < 100: return 'weapon'
    return 'accessory (anyone)' if t == 0x81 else 'accessory'


def xml_names(path):
    import xml.etree.ElementTree as ET
    if not path or not os.path.exists(path): return {}
    return {int(e.get('value'), 0): e.get('name').strip() for e in ET.parse(path).getroot()}


def icon_png(words, pal, scale=2):
    from PIL import Image
    px = [b for v in words for b in (v >> 8, v & 255)][:576]
    rgb = [((c & 31) * 255 // 31, (c >> 5 & 31) * 255 // 31, (c >> 10 & 31) * 255 // 31) for c in pal]
    im = Image.new('RGBA', (24, 24))
    im.putdata([(0, 0, 0, 0) if p == 0 else rgb[p] + (255,) for p in px])
    im = im.resize((24 * scale, 24 * scale), Image.NEAREST)
    b = io.BytesIO(); im.save(b, 'PNG'); return b.getvalue()


def text(codes): return x5lib.codes_to_text(codes).replace('\n', ' ').strip()


class Mes(x5lib.X5):
    """A StHA text bank: 3-word header {font, context table, block table}; blocks run to the next one"""
    def __init__(self, data, name=''):
        self.d = d = bytes(data); self.name = name
        w = struct.unpack('>3I', d[:12])
        self.layout = 'StHA'; self.hdr = list(w); self.kanji_off = None
        self.font_off, self.ctx_off, self.blocks_off = (x - STHA_BASE for x in w)
        self.ctx_ptrs = []
        for c in range(256):
            lp, tp = struct.unpack_from('>II', d, self.ctx_off + 8 * c)
            self.ctx_ptrs.append((lp - STHA_BASE, tp - STHA_BASE) if tp else None)
        self.huff_start = min(min(p) for p in self.ctx_ptrs if p)
        nb = (len(d) - self.blocks_off) // 4
        self.blocks = [v - STHA_BASE for v in struct.unpack_from('>%dI' % nb, d, self.blocks_off)]
        self.strings = []
        for off, end in zip(self.blocks, self.blocks[1:] + [self.ctx_off]):
            while off < end and d[off]:
                self.strings.append(self.string_at(off)[0]); off += 1 + d[off]


def sf3_items(work, tools):
    s3 = Iso(x5lib.DISCS['S3']); fs = {e['name']: e for e in s3.walk()}
    rd = lambda n: s3.read(fs[n]['lba'], fs[n]['size'])
    x002 = rd('X002.BIN'); base = 0x0602A000
    rows = {i: x002[S3_ROWS - base + ROW * i:S3_ROWS - base + ROW * (i + 1)] for i in range(OLD)}
    x5 = x5lib.X5(rd('X5SAMPLE.BIN'), 'X5SAMPLE.BIN')
    names = {i: text(x5.strings[S3_NAMES + i]) for i in range(OLD)}
    descs = {i: text(x5.strings[S3_DESCS + i]) for i in range(OLD)}
    tnames = {t: text(x5.strings[S3_TYPES + t]) for t in range(0x82)}
    pal = struct.unpack_from('>256H', rd('X003.BIN'), 0x4780)
    cg = rd('ITEM_CG.DAT'); offs = struct.unpack_from('>300I', rd('X011.BIN'), ITEM_CG_TABLE)
    icons = {i: wlzss.decompress(cg, offs[i], 4096)[0] for i in range(OLD)}
    source = {i: 'S3' for i in range(OLD)}; note = {}
    cfg = json.load(open(os.path.join(TOOLS, '..', 'patches', 'sf3x', 'items_ext.json'), encoding='utf-8'))
    ext = [dict(it, _src='SF3X test') for it in cfg.get('items', [])]
    for b, tag in (('S1bank', 'S1'), ('S2bank', 'S2'), ('PDbank', 'PD')):
        p = os.path.join(work, 'port', b, 'scenes.json')
        if os.path.exists(p):
            ext += [dict(it, _src=tag) for it in json.load(open(p, encoding='utf-8')).get('items', [])]
    for it in ext:
        i = int(str(it['id']), 0)
        if 'clone' in it: rows[i] = rows[int(str(it['clone']), 0)]
        if 'row' in it: rows[i] = bytes.fromhex(it['row'])
        r = bytearray(rows[i])
        for k, v in it.get('set', {}).items():
            o, sz = {'price': (0, 2), 'attack': (6, 1), 'defense': (7, 1)}.get(k, (None, None))
            if o is not None: r[o:o + sz] = v.to_bytes(sz, 'big', signed=v < 0)
        rows[i] = bytes(r)
        names[i] = it.get('name', names.get(int(str(it.get('clone', 0)), 0), ''))
        descs[i] = (it.get('desc') or '').replace('{0003}', ' ')
        src = it.get('icon_from', it.get('clone'))
        icons[i] = icons[int(str(src), 0)] if src is not None else icons[0]
        source[i] = it['_src'] + (f' (its id {it["src"]:#x})' if 'src' in it else '')
        note[i] = (f'icon of S3 item {int(str(src), 0):#x}; ' if src is not None else '') + (
            f'row as on the {it["_src"]} disc (its spell/special numbers)' if 'row' in it else it.get('_note', ''))
    return rows, names, descs, tnames, icons, pal, source, note


def other_ids(tag, n, names_at, bank=None):
    """{name: id} of a source disc's items (port_scenes SOURCES: S1 names in X5ASPI_1 at 0x34A, S2 0x4FB)"""
    import x5port
    banks = x5port.disc_banks(tag)
    b = banks[bank] if bank else max(banks.values(), key=lambda x: len(x.strings))
    out = {}
    for i in range(1, n):
        nm = text(b.strings[names_at + i])
        if nm and nm != '???': out.setdefault(nm, i)
    return out


def stha_items(disc):
    d = Iso(disc); fs = {e['name']: e for e in d.walk()}
    rd = lambda n: d.read(fs[n]['lba'], fs[n]['size'])
    x7, B = rd('X07.BIN'), 0x0609D000
    t = struct.unpack_from('>I', x7, 0)[0] - B
    icons = [wlzss.decompress(x7, struct.unpack_from('>I', x7, t + 4 * i)[0] - B, 4096)[0] for i in range(STHA_ITEMS + 1)]
    pal = struct.unpack_from('>256H', rd('X09.BIN'), 0x64)
    mdx = rd('M101.MDX'); o, n = struct.unpack_from('>II', mdx, 0)
    m = Mes(mdx[o:o + n], 'M101.MDX')
    items = [(text(m.strings[STHA_NAMES + i]), text(m.strings[STHA_DESCS + i])) for i in range(STHA_ITEMS)]
    return items, icons, pal


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--work', default=x5lib.PROJECT + 'Work')
    ap.add_argument('--stha', default=x5lib.PROJECT + 'SF3Sync/Shining the Holy Ark (USA).bin')
    ap.add_argument('--sf3tools', default=x5lib.PROJECT + 'Rika/SF3Tools_v2024-11-10/Resources')
    a = ap.parse_args()
    from openpyxl import Workbook
    from openpyxl.drawing.image import Image as XLImage
    from openpyxl.styles import Font, Alignment, PatternFill
    from openpyxl.utils import get_column_letter
    R = a.sf3tools
    spells = xml_names(os.path.join(R, 'S3', 'Spells.xml')); specials = xml_names(os.path.join(R, 'S3', 'Specials.xml'))
    wspells = xml_names(os.path.join(R, 'S3', 'WeaponSpells.xml')); wtypes = xml_names(os.path.join(R, 'WeaponTypes.xml'))
    rows, names, descs, tnames, icons, pal, source, note = sf3_items(a.work, R)
    s1 = other_ids('S1', 256, 0x34A, 'X5ASPI_1.BIN'); s2 = other_ids('S2', 256, 0x4FB)
    wb = Workbook(); ws = wb.active; ws.title = 'SF3 items'
    head = ['ID', 'Hex', 'Icon', 'Name', 'Description', 'Source', 'S1 id', 'S2 id', 'Price', 'Type', 'Type name',
            'Category', 'Flags', 'Requirements', 'Range', 'Attack', 'Defense', 'Attack rank', 'Spell rank',
            'Effective 1', 'Power 1', 'Effective 2', 'Power 2']
    for k in range(1, 5): head += [f'Modifier {k}', f'Value {k}']
    head += ['Use: spell', 'Use: level', 'Notes', 'Row (hex)', 'Your notes']
    ws.append(head)
    for i in sorted(rows):
        r = rows[i]
        if i == 0: continue
        t = r[2]
        tn = tnames.get(t, '')
        tn = 'Item' if t == 1 else tn if tn and tn != '?' else wtypes.get(t, '')   # S3's text for 1 reads "Regular Weapon"
        rng = f'{r[5] & 15}-{r[5] >> 4}' if r[5] else ''
        line = [i, f'0x{i:03X}', None, names.get(i, ''), descs.get(i, ''), source.get(i, ''),
                f'0x{s1[names[i]]:02X}' if names.get(i) in s1 else '', f'0x{s2[names[i]]:02X}' if names.get(i) in s2 else '',
                struct.unpack_from('>H', r, 0)[0], f'0x{t:02X}', tn, category(t), bits(r[3], FLAGS),
                bits(r[4], REQS), rng, r[6], r[7], r[8], r[9],
                EFFECTIVE.get(r[10], f'0x{r[10]:02X}'), r[11] or '', EFFECTIVE.get(r[12], f'0x{r[12]:02X}'), r[13] or '']
        for k in range(4):
            st, v = r[14 + 2 * k], r[15 + 2 * k]
            if not st: line += ['', '']; continue
            if st == 0x11: val = wspells.get(v, f'0x{v:02X}')
            elif st == 0x12: val = specials.get(v, f'0x{v:02X}')
            else: val = v - 256 if v > 127 else v
            line += [STAT.get(st, f'0x{st:02X}'), val]
        line += [spells.get(r[22], f'0x{r[22]:02X}') if r[22] else '', r[23] if r[22] else '', note.get(i, ''), r.hex()]
        ws.append(line)
        img = XLImage(io.BytesIO(icon_png(icons[i], pal))); img.width = img.height = 48
        ws.add_image(img, f'C{ws.max_row}'); ws.row_dimensions[ws.max_row].height = 38
    # StHA
    st, sticons, stpal = stha_items(a.stha)
    sf3_by_icon = {}
    for i in sorted(icons):
        if i: sf3_by_icon.setdefault(tuple(icons[i]), []).append(i)
    ws2 = wb.create_sheet('StHA items')
    ws2.append(['#', 'Icon', 'Name', 'Type / effect (StHA text)', 'Same icon as SF3 item', 'Use in SF3Sync? / your notes'])
    for n, (nm, ds) in enumerate(st):
        same = ', '.join(f'0x{k:03X} {names[k]}' for k in sf3_by_icon.get(tuple(sticons[n]), []))
        ws2.append([n, None, nm, ds, same])
        img = XLImage(io.BytesIO(icon_png(sticons[n], stpal))); img.width = img.height = 48
        ws2.add_image(img, f'B{ws2.max_row}'); ws2.row_dimensions[ws2.max_row].height = 38
    # codes
    ws3 = wb.create_sheet('Codes')
    ws3.append(['List', 'Code', 'Meaning'])
    for c, n in STAT.items(): ws3.append(['Modifier (item +0x0E..+0x15)', f'0x{c:02X}', n or '(none)'])
    for c, n in EFFECTIVE.items(): ws3.append(['Effective type (+0x0A, +0x0C)', c, n or '(none)'])
    for b, n in FLAGS: ws3.append(['Flags (+0x03)', f'0x{b:02X}', n])
    for b, n in REQS: ws3.append(['Requirements (+0x04)', f'0x{b:02X}', n])
    for t in range(0x82):
        tn = tnames.get(t, '')
        if t == 1: tn = 'Item'
        if tn and tn != '?' or t in wtypes: ws3.append(['Weapon/item type (+0x02)', f'0x{t:02X}', tn if tn and tn != '?' else wtypes[t]])
    ws3.append(['Range (+0x05)', 'lo-hi', 'min-max distance (low nibble min, high nibble max)'])
    ws3.append(['Category', 'type', 'type/10 decides the slot: 1 consumable, 2..9 not equippable, 10..99 weapon, 100+ accessory, 0x81 anyone'])
    # layout
    for sh in (ws, ws2, ws3):
        for c in sh[1]: c.font = Font(bold=True, color='FFFFFF'); c.fill = PatternFill('solid', fgColor='404858')
        sh.freeze_panes = 'C2' if sh is not ws3 else 'A2'
        sh.auto_filter.ref = sh.dimensions
        for col in sh.columns:
            w = max(len(str(c.value)) if c.value is not None else 0 for c in col[:400])
            sh.column_dimensions[get_column_letter(col[0].column)].width = min(max(8, w + 2), 60)
            for c in col[1:]: c.alignment = Alignment(vertical='center', wrap_text=False)
    ws.column_dimensions['C'].width = 8; ws2.column_dimensions['B'].width = 8
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    wb.save(a.out)
    print(f'{ws.max_row - 1} SF3 items, {len(st)} StHA items -> {a.out}')


if __name__ == '__main__':
    main()
