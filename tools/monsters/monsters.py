"""Every monster of the four scenarios, and what fielding it on S3's engine takes (docs/MONSTER_BANKS.md):
its stat record, name, map sprite set, HUD figure, combat model and battle music.

    python -I monsters.py WORK [--out DIR] [--png]

WORK as for the ports (WORK/<tag>/ from tools/port/extract.py, WORK/port/<tag>bank/ from
tools/port/port_scenes.py). Writes DIR/catalogue.json (default WORK/monsters) and with --png a first-frame
picture of each monster's map sprite and HUD figure (DIR/png/). Nothing from the discs goes into the repo.

Where each part comes from:
- S3 (bank 0): the player's S3 disc: X019 (stats, +0xEB0), X005 0x06041824 (sprite alias), X007
  0x0605CCE0 / 0x0605CFE0 / 0x0605D6D4 (HUD figures, sprite sets, music by monster), X014 0x0609CED0
  (model pairs), names at message 0x648 + id.
- S1, S2, PD (banks 1-3): the port's bank data file (cart/banks.c: the records and tables those banks'
  battles use on S3's engine), S3's tables for the blocks a bank leaves out; names at 0x648 + id of the
  bank's ported dialogue banks. Sprite and figure bytes from the source disc's own files (the PD's
  ENEMY.CHP / ENEMYS.CHP differ from S3's); S1 has no ENEMY*.CHP: its monsters' map sprites are in its
  battles' sprite sheets (under 0xC8 + sprite index), its HUD figures S3's of the same monster or made
  from those sheets (_SH0000.CHP).
- Map sprites: a battle draws its units from its own sheet (scene row "chr"), sprite id 0xC8 + the
  monster's sprite index (X007 0x06054E86); ENEMYS.CHP holds the same sets for monsters a script adds.
  Every battle sheet of the scenario that holds the set is listed.

A part is {"disc": tag, "file": name, "off": byte offset, "size": bytes} (a source-disc file) or
{"fid": merged-disc file id, ...} (a port's output file).
"""
import os, sys, json, struct, re, argparse, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
for p in ('disc', 'text', 'port', 'scenes'): sys.path.insert(0, os.path.join(HERE, '..', p))
sys.path.insert(0, HERE)
from iso import Iso
import x5lib, chpset

TAGS = {0: 'S3', 1: 'S1', 2: 'S2', 3: 'PD'}
BANK_OF = {v: k for k, v in TAGS.items()}
PORT_DIRS = {1: 'S1bank', 2: 'S2bank', 3: 'PDbank'}
NAMES = 0x648                      # monster names: message 0x648 + id (S3, and every ported bank)
S3_MONSTERS = 212
X019_STATS = 0xEB0                 # X019 (0x060A0000): its first word points at 0x060A0EB0
REC = 0x4C
SPRITES = 192                      # sprite indices (HUD and sprite-set tables: 192 x {u16 sector, u16 size / 16})
SPRITE_ID = 0xC8                   # a monster's sets: sprite id 0xC8 + sprite index
S3_MODELS_N = 0xD2                 # X014: models 0..0xD1 are files 0x353 + m (0x06098D3C)
S3_MODEL_FILE = 0x353
# S3's engine tables (module, address)
X005_ALIAS = ('X005', 0x06041824)
X007_HUD = ('X007', 0x0605CCE0)
X007_SETS = ('X007', 0x0605CFE0)
PD_HUD, PD_SETS = ('X007', 0x0605CCA0), ('X007', 0x0605CFA0)    # the PD's X007 (literals 0x06054D70 / 0x06054C74)
X007_MUSIC = ('X007', 0x0605D6D4)
X014_MODELS = ('X014', 0x0609CED0)
MUSIC_DEFAULT = 5                  # X007: a monster with no pair plays song 5
# ids S3's code treats specially (docs/MONSTER_BANKS.md "Hard-coded ids"; cart/battle.c s3_immune_id)
S3_SPECIAL = {
    0x3F: 'X045', 0x46: 'X013', 0x56: 'X013', 0x57: 'X007', 0x5B: 'placement token', 0x5F: 'scene files (barrel)',
    0x6A: 'X013 (Titan)', 0x6C: 'X013', 0x76: 'X013, scene files', 0x77: 'X007', 0x8D: 'X045', 0x8E: 'X045',
    0x8F: 'X045', 0x90: 'X045', 0x91: 'X013 (effect immunity)', 0x9E: 'X007', 0xA2: 'X013 (effect immunity)',
    0xA3: 'X007', 0xA4: 'X013 (Dark Kraken, effect immunity)', 0xA6: 'X013 (effect immunity)', 0xB5: 'X007, X013',
    0xB7: 'placement token (Ally Dragon)', 0xB9: 'X013 (effect immunity)', 0xBB: 'X007, X013 (effect immunity)',
    0xBC: 'placement token (Monster)'}
# bank data (port_scenes.py, cart/banks.c): header words
BD = dict(version=4, count=8, stats=12, music=16, alias=0x14, hud=0x18, sets=0x1C, models=0x3C, model_files=0x40)

rd16 = lambda d, o: struct.unpack_from('>H', d, o)[0]
rd32 = lambda d, o: struct.unpack_from('>I', d, o)[0]


def byte_pairs(d, o):
    """{a: b} of (a, b) byte pairs ending in 0xFF"""
    out = {}
    while o + 1 < len(d) and d[o] != 0xFF:
        out.setdefault(d[o], d[o + 1]); o += 2
    return out


class Disc:
    """a source disc's files by name, read once"""
    def __init__(self, tag):
        self.tag, self.iso = tag, Iso(x5lib.DISCS[tag])
        self.by_name = {e['name']: e for e in self.iso.walk()}
        self.cache = {}

    def read(self, name):
        if name not in self.cache:
            e = self.by_name[name]; self.cache[name] = self.iso.read(e['lba'], e['size'])
        return self.cache[name]


class Work:
    """the extracted modules (WORK/<tag>/X*.BIN with .setup), the source discs, the ports' outputs"""
    def __init__(self, work):
        self.work = work
        self.discs = {}
        self.ports = {}
        for b, d in PORT_DIRS.items():
            pd = os.path.join(work, 'port', d)
            if not os.path.exists(os.path.join(pd, 'scenes.json')): continue
            files = {int(m.group(1)): m.group(2) for m in
                     re.finditer(r'^file (\d+) (\S+) (\d+)', open(os.path.join(pd, 'report.txt'), encoding='utf-8').read(), re.M)}
            rows = json.load(open(os.path.join(pd, 'scenes.json'), encoding='utf-8'))['banks'][str(b)]['rows']
            self.ports[b] = dict(dir=pd, files=files, by_name={v: k for k, v in files.items()}, rows=rows)

    def disc(self, tag):
        if tag not in self.discs: self.discs[tag] = Disc(tag)
        return self.discs[tag]

    def module(self, tag, name):
        """(bytes, base) of an extracted module"""
        p = os.path.join(self.work, tag, name + '.BIN')
        base = int(open(p + '.setup', encoding='utf-8').readline().split()[1], 16)
        return open(p, 'rb').read(), base

    def table(self, tag, where, n):
        d, base = self.module(tag, where[0])
        return d[where[1] - base:where[1] - base + n]

    def port_file(self, bank, fid):
        """bytes of a merged-disc file a port wrote, or None"""
        p = self.ports.get(bank)
        if not p or fid not in p['files']: return None
        return open(os.path.join(p['dir'], 'mod', p['files'][fid]), 'rb').read()

    def bank_data(self, bank):
        p = self.ports.get(bank)
        if not p: return None
        name = next(n for n in p['by_name'] if re.fullmatch(r'_[S2P]B0000\.BIN', n))
        return open(os.path.join(p['dir'], 'mod', name), 'rb').read()


def names_of(w, bank, n, raw=False):
    """monster names (text, or with raw the codes up to the end code) of a bank, from a dialogue bank with
    the shared messages"""
    def clean(codes):
        if raw: return list(codes[:codes.index(0)] if 0 in codes else codes)
        return re.sub(r'\{[^}]*\}', '', x5lib.codes_to_text(codes)).strip()
    if bank == 0:
        d = w.disc('S3')
        e = max((e for e in d.by_name.values() if e['name'].startswith('X5') and e['name'][2:4] != 'JI'), key=lambda e: e['size'])
        x5 = x5lib.X5(d.read(e['name']), e['name'])
    else:
        p = w.ports[bank]
        nm = max((n_ for n_ in p['by_name'] if re.fullmatch(r'_[S2P]T\w+\.BIN', n_)),
                 key=lambda n_: os.path.getsize(os.path.join(p['dir'], 'mod', n_)))
        x5 = x5lib.X5(open(os.path.join(p['dir'], 'mod', nm), 'rb').read(), nm)
    return [clean(list(x5.strings[NAMES + k])) if NAMES + k < len(x5.strings) else ([] if raw else '') for k in range(n)]


def sheets_of(w, bank):
    """{sprite id: [(merged fid, sheet name)]} over the bank's battle rows' sprite sheets"""
    out = {}
    if bank == 0:
        d = w.disc('S3')
        sheets = [(e['dirindex'], e['name']) for e in d.iso.walk() if re.fullmatch(r'XB\w*\.CHR', e['name'])]
        read = lambda fid, nm: d.read(nm)
    else:
        p = w.ports[bank]
        fids = sorted({int(str(r['chr']), 0) for r in p['rows'] if int(str(r['chp']), 0)})
        sheets = [(f, p['files'].get(f, '?')) for f in fids if f in p['files']]
        read = lambda fid, nm: w.port_file(bank, fid)
    for fid, nm in sheets:
        try: es = chpset.entries(read(fid, nm))
        except Exception: continue
        for e in es: out.setdefault(e['id'], []).append((fid, nm))
    return out


def catalogue(w):
    s3 = {k: w.table('S3', t, 0x600) for k, t in (('alias', X005_ALIAS), ('hud', X007_HUD), ('sets', X007_SETS),
                                                 ('music', X007_MUSIC), ('models', X014_MODELS))}
    x019 = w.disc('S3').read('X019.BIN')
    out = {}
    for bank, tag in TAGS.items():
        if bank and bank not in w.ports: continue
        bd = w.bank_data(bank) if bank else None
        n = rd32(bd, BD['count']) if bd else S3_MONSTERS
        stats = bd[rd32(bd, BD['stats']):] if bd else x019[X019_STATS:]
        blk = lambda k: bd[rd32(bd, BD[k]):] if bd and rd32(bd, BD[k]) else s3[k]
        alias, music, models = byte_pairs(blk('alias'), 0), byte_pairs(blk('music'), 0), byte_pairs(blk('models'), 0)
        own_models = {}
        if bd and rd32(bd, BD['model_files']):
            o = rd32(bd, BD['model_files']); first, cnt = rd16(bd, o), rd16(bd, o + 2)
            own_models = {first + k: rd16(bd, o + 4 + 2 * k) for k in range(cnt)}
        # sprite sets and HUD figures: (table, disc, file) as the source scenario has them
        if tag in ('S3', 'PD'):
            src = w.disc(tag)
            t_hud, t_sets = (w.table(tag, PD_HUD if tag == 'PD' else X007_HUD, 4 * SPRITES),
                             w.table(tag, PD_SETS if tag == 'PD' else X007_SETS, 4 * SPRITES))
            f_hud, f_sets = 'ENEMY.CHP', 'ENEMYS.CHP'
        elif tag == 'S2':
            t_hud, t_sets, f_hud, f_sets = blk('hud')[:4 * SPRITES], blk('sets')[:4 * SPRITES], 'ENEMY.CHP', 'ENEMYS.CHP'
        else:                          # S1: its HUD table names S3's ENEMY.CHP, or (sector bit 15) its own figures
            t_hud, t_sets, f_hud, f_sets = blk('hud')[:4 * SPRITES], None, 'ENEMY.CHP', None
        own_hud = rd16(bd, 0x26) if bd else 0
        sheets = sheets_of(w, bank)
        names = names_of(w, bank, n); codes = names_of(w, bank, n, raw=True)
        mons = []
        for i in range(n):
            rec = stats[REC * i:REC * (i + 1)]
            si = alias.get(i, i)
            m = {'id': i, 'name': names[i], 'name_codes': codes[i], 'level': rec[3], 'hp': rd16(rec, 0), 'mp': rec[2],
                 'stats': rec.hex(), 'sprite': si}
            if si < SPRITES:
                if t_sets is not None:
                    sec, sz = rd16(t_sets, 4 * si), rd16(t_sets, 4 * si + 2) * 16
                    if sz: m['set'] = {'disc': tag, 'file': f_sets, 'off': sec * 0x800, 'size': sz}
                sec, sz = rd16(t_hud, 4 * si), rd16(t_hud, 4 * si + 2) * 16
                if sz:
                    if sec & 0x8000: m['hud'] = {'fid': own_hud, 'bank': bank, 'off': (sec & 0x7FFF) * 0x800, 'size': sz}
                    else: m['hud'] = {'disc': 'S3' if tag == 'S1' else tag, 'file': f_hud, 'off': sec * 0x800, 'size': sz}
            m['sheets'] = [f for f, _ in sheets.get(SPRITE_ID + si, [])]
            mm = models.get(i, i)
            m['model'] = mm
            if mm in own_models: m['model_file'] = {'fid': own_models[mm], 'bank': bank}
            elif mm < S3_MODELS_N: m['model_file'] = {'disc': 'S3', 'file': f'X8PC{700 + mm:03d}.BIN'}
            m['music'] = music.get(i, MUSIC_DEFAULT)
            if i in S3_SPECIAL: m['s3_special'] = S3_SPECIAL[i]
            mons.append(m)
        out[tag] = mons
    return out


# monster portraits (status screen): X017's list of s16 monster ids per portrait, 999 between portraits,
# -1 at the end (portrait k = FACE64M.DAT face k, 0x2000 bytes); X017 0x0608D640 and its counterparts
PORTRAIT_LISTS = {'S3': 0x0608E8C8, 'S2': 0x0608E8B0, 'S1': 0x0608E680, 'PD': 0x0608E8D0}
FACE = 0x2000


def portrait_groups(w, tag):
    """[[monster ids] per portrait] of a scenario, as its own X017 has them"""
    d, b = w.module(tag, 'X017')
    o, out = PORTRAIT_LISTS[tag] - b, [[]]
    while True:
        v = struct.unpack_from('>h', d, o)[0]; o += 2
        if v == -1: break
        if v == 999: out.append([])
        else: out[-1].append(v)
    return out


def portrait_face(w, tag, k):
    """face k of a scenario's FACE64M.DAT (64 x 64, 16-bit colour), or None"""
    f = w.disc(tag).read('FACE64M.DAT')
    return f[FACE * k:FACE * (k + 1)] if FACE * (k + 1) <= len(f) else None


def bank_portraits(w, monsters, limit=60):
    """a bank's status-screen portraits: ([[bank ids] per portrait], faces bytes) for its monsters
    [(bank id, scenario, source id)]: each monster gets the portrait its own scenario's X017 gives its
    source id, the face from that scenario's FACE64M.DAT (one portrait per distinct face)"""
    groups, faces, at = [], [], {}
    lists = {}
    for i, tag, sid in monsters:
        if tag not in lists: lists[tag] = portrait_groups(w, tag)
        k = next((k for k, g in enumerate(lists[tag]) if sid in g), None)
        if k is None: continue
        if (tag, k) not in at:
            face = portrait_face(w, tag, k)
            if face is None: continue
            if len(groups) == limit: raise SystemExit(f'more than {limit} monster portraits in one bank')
            at[(tag, k)] = len(groups); groups.append([]); faces.append(face)
        groups[at[(tag, k)]].append(i)
    return groups, b''.join(faces)


def part_bytes(w, part):
    """the bytes a part names"""
    if 'disc' in part:
        d = w.disc(part['disc']).read(part['file'])
        return d[part.get('off', 0):part.get('off', 0) + part['size']] if 'size' in part else d
    d = w.port_file(part['bank'], part['fid'])
    return d[part.get('off', 0):part.get('off', 0) + part['size']] if 'size' in part else d


def sheet_bytes(w, bank, fid):
    if bank == 0:
        d = w.disc('S3'); e = next(e for e in d.by_name.values() if e['dirindex'] == fid)
        return d.read(e['name'])
    return w.port_file(bank, fid)


def first_frame(s, entry_id=None):
    """(w, h, pixels) of a set's first frame, or None"""
    es = chpset.entries(s)
    e = es[0] if entry_id is None else next((x for x in es if x['id'] == entry_id), None)
    if not e: return None
    fr = chpset.offsets(s, e['ft'])
    if not fr: return None
    px, _ = chpset.decode(s, fr[0])
    return e['w'], e['h'], px


def png(path, frame):
    from PIL import Image
    w_, h_, px = frame
    im = Image.new('RGBA', (w_, h_))
    im.putdata([((v & 31) * 255 // 31, ((v >> 5) & 31) * 255 // 31, ((v >> 10) & 31) * 255 // 31, 255 if v & 0x8000 else 0)
                for v in (px + [0] * (w_ * h_))[:w_ * h_]])
    im.save(path)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('--out'); ap.add_argument('--png', action='store_true')
    a = ap.parse_args()
    out = a.out or os.path.join(a.work, 'monsters')
    os.makedirs(out, exist_ok=True)
    w = Work(a.work)
    cat = catalogue(w)
    json.dump(cat, open(os.path.join(out, 'catalogue.json'), 'w', encoding='utf-8'), indent=1)
    for tag, mons in cat.items():
        print(f'{tag}: {len(mons)} monsters; map sprite set {sum(1 for m in mons if "set" in m)}, in a battle sheet '
              f'{sum(1 for m in mons if m["sheets"])}, HUD figure {sum(1 for m in mons if "hud" in m)}, '
              f'model file {sum(1 for m in mons if "model_file" in m)}')
    if a.png:
        pd = os.path.join(out, 'png'); os.makedirs(pd, exist_ok=True)
        for tag, mons in cat.items():
            bank = BANK_OF[tag]
            for m in mons:
                try:
                    if 'set' in m: fr = first_frame(part_bytes(w, m['set']))
                    elif m['sheets']: fr = first_frame(sheet_bytes(w, bank, m['sheets'][0]), SPRITE_ID + m['sprite'])
                    else: fr = None
                    if fr: png(os.path.join(pd, f'{tag}_{m["id"]:02X}_map.png'), fr)
                    if 'hud' in m:
                        fr = first_frame(part_bytes(w, m['hud']))
                        if fr: png(os.path.join(pd, f'{tag}_{m["id"]:02X}_hud.png'), fr)
                except Exception as x:
                    print(f'{tag} {m["id"]:#x} {m["name"]}: {x}')


if __name__ == '__main__':
    main()
