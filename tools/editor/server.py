"""SF3Sync scene editor: a local web app for the compiled scenes under scenes/ (docs/SCENE_EDITOR.md).

    python tools/editor/server.py [--port 8723] [--work WORK]

then open http://localhost:8723. The editor reads and writes the scene folders the build uses
(scene.json, script.sfs), reads base rooms from your Scenario 3 disc (tools/text/x5lib.py DISCS), and
keeps map renders and preview images under WORK/editor_cache (game data never goes in the repo).
"Run in game" rebuilds the test image (tools/build_unified.py --steps scenes,sf3x,image) and plays the
scene in the headless emulator (emu/libretro_host.py), streaming frames to the page.
"""
import os, sys, json, re, struct, threading, time, io, subprocess, traceback, argparse, shutil
from http.server import ThreadingHTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, parse_qs

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
for p in ('tools/scenes', 'tools/disc', 'tools/text', 'tools/mpd', 'tools/port', 'emu'):
    sys.path.insert(0, os.path.join(ROOT, p))
import screenplay, build_scenes, x5lib
from iso import Iso

SCENES = os.path.join(ROOT, 'scenes')
STATIC = os.path.join(HERE, 'static')
WORK = 'P:/Projects/Modding - SF3 Project/Work'
WIZARD = 'P:/Projects/Modding - SF3 Project/Translator/SF3Translation/SF3PatchWizardV25.1'
FIRST_NEW_SCENE = 190            # 170-189 are taken (test scenes, the HQ prison rows)
NAME_RE = re.compile(r'[a-z][a-z0-9_]{0,40}')
B = 0x0605E000


def cache_dir(*p):
    d = os.path.join(WORK, 'editor_cache', *p)
    os.makedirs(d, exist_ok=True)
    return d


# ---------------------------------------------------------------------------------------------------
# the S3 disc: scene table rows, base rooms (their actors, arrival points, map)

PORT_DIRS = {1: 'S1bank', 2: 'S2bank', 3: 'PDbank'}     # WORK/port/<dir>: tools/port/port_scenes.py output
BANK_NAMES = {0: 'Scenario 3', 1: 'Scenario 1', 2: 'Scenario 2', 3: 'Premium Disc'}
BANK_LEADERS = {0: 7, 1: 0, 2: 20, 3: 0}                  # who leads in each bank's preview (banks.c bank_state)
TAG_BANK = {'S3': 0, 'S1': 1, 'S2': 2, 'PD': 3}
BANK_TAG = {v: k for k, v in TAG_BANK.items()}


def mixed_banks():
    """{bank: {'file', 'name', 'defn'}}: the mixed monster banks (scenes/banks/*.json, tools/monsters/mixbank.py)"""
    d, out = os.path.join(SCENES, 'banks'), {}
    if not os.path.isdir(d): return out
    for f in sorted(os.listdir(d)):
        if not f.endswith('.json'): continue
        defn = json.load(open(os.path.join(d, f), encoding='utf-8'))
        b = int(str(defn.get('bank', 0)), 0)
        out[b] = {'file': f, 'name': defn.get('name') or f[:-5], 'defn': defn}
    return out


def bank_name(b):
    if b in BANK_NAMES: return BANK_NAMES[b]
    m = mixed_banks().get(b)
    return f'bank {b} ({m["name"]})' if m else f'bank {b}'


def room_bank(cfg):
    """the bank of a scene's base room: its own, or for a mixed bank's scene its 'from'"""
    b = int(str(cfg.get('bank', 0)), 0)
    if b < 4: return b
    f = cfg.get('from', 0)
    return TAG_BANK[f] if isinstance(f, str) and f in TAG_BANK else int(str(f), 0)


class Disc:
    """the rooms of every bank: Scenario 3's from the player's S3 disc, S1/S2/PD's from the ports'
    output (build_scenes.S3Source / PortSource, as the build reads them)"""
    def __init__(self):
        self.lock = threading.Lock()
        self.iso = None

    def load(self):
        with self.lock:
            if self.iso: return
            self.iso = Iso(x5lib.DISCS['S3'])
            self.files = list(self.iso.walk())
            self.by = {e['dirindex']: e for e in self.files}
            x = next(e for e in self.files if e['name'] == 'X002.BIN')
            self.x002 = self.iso.read(x['lba'], x['size'])
            self.base_cache, self.names_cache = {}, {}
            self.src = {0: build_scenes.S3Source(self.iso, self.by, self.x002)}
            self.notes, self.bank_data = {}, {}
            for b, d in PORT_DIRS.items():
                pj = os.path.join(WORK, 'port', d, 'scenes.json')
                if not os.path.exists(pj): continue
                bk = json.load(open(pj, encoding='utf-8')).get('banks', {}).get(str(b))
                if not bk: continue
                self.src[b] = build_scenes.PortSource(b, bk['rows'], os.path.dirname(pj), self.src[0])
                self.notes[b] = [r.get('note', '') for r in bk['rows']]
                if bk.get('data') is not None: self.bank_data[b] = int(bk['data'])   # the bank data file's id

    def banks(self):
        self.load()
        out = [{'bank': b, 'name': BANK_NAMES[b], 'rows': self.src[b].nrows(), 'leader': BANK_LEADERS[b],
                'first_new': FIRST_NEW_SCENE if b == 0 else self.src[b].nrows()} for b in sorted(self.src, key=lambda b: SCENARIO_ORDER.get(b, b))]
        for b, m in sorted(mixed_banks().items()):   # mixed banks: rows of compiled scenes only, from 0
            out.append({'bank': b, 'name': m['name'], 'rows': 0, 'leader': int(str(m['defn'].get('leader', 7)), 0),
                        'first_new': 0, 'mixed': True, 'file': m['file'],
                        'start': int(str(((m['defn'].get('new_game') or {}).get('start') or [None])[0] or 0), 0)})
        return out

    def source(self, bank):
        self.load()
        if bank not in self.src: raise ValueError(f'bank {bank}: no port output (build the test image once)')
        return self.src[bank]

    def file(self, dirindex, bank=0):
        s = self.source(bank)
        return s.name(dirindex), s.read(dirindex)

    def row(self, n, bank=0):
        return self.source(bank).row(n)

    def room_name(self, n, bank):
        """X1 file name of a row: S3's directly, a port's from its row note ('S1 scene 59 (X1BAL_1.BIN)')"""
        if bank == 0:
            r = self.row(n); return self.by[r['x1']]['name'] if r['x1'] in self.by else None
        m = re.search(r'\((X1\w+\.BIN)\)', self.notes[bank][n] if n < len(self.notes[bank]) else '')
        return m.group(1) if m else None

    def rows(self, bank=0):
        self.load()
        s = self.source(bank); out = []
        for n in range(s.nrows()):
            r = s.row(n)
            x1 = self.room_name(n, bank)
            mpd = s.name(r['mpd']) if bank == 0 else None
            out.append({'row': n, 'x1': x1, 'mpd': mpd, 'music': r['music'], 'location': r['location'],
                        'note': self.notes[bank][n] if bank else ''})
        return out

    def names(self, x5_id, bank=0):
        """{lower-case character name: id} as the build resolves screenplay speakers"""
        self.load()
        key = (bank, x5_id)
        if key not in self.names_cache:
            name, data = self.file(x5_id, bank)
            self.names_cache[key] = build_scenes.character_names(x5lib.X5(data, name))
        return self.names_cache[key]

    def base(self, n, bank=0):
        """a base room: its files, actors (with the ids the build gives them), arrival points"""
        self.load()
        if (bank, n) in self.base_cache: return self.base_cache[(bank, n)]
        s = self.source(bank)
        r = self.row(n, bank)
        x1name, x1 = self.file(r['x1'], bank)
        rl = lambda a: struct.unpack_from('>I', x1, a - B)[0]
        info = {'bank': bank, 'row': n, 'x1': self.room_name(n, bank) or x1name, 'mpd': s.name(r['mpd']),
                'x5': r['x5'], 'actors': [], 'entries': [], 'field': len(x1) > 0x40 and rl(B) == 0xD001402B and not r['chp'],
                'battle': bool(r['chp']), 'leader': BANK_LEADERS.get(bank, 7)}   # a battle: no room people or arrival points
        if info['field']:
            names = {v: k for k, v in self.names(r['x5'], bank).items()}
            npcn = npc_names(bank)
            a, k = rl(B + 0x24), 0
            while struct.unpack_from('>h', x1, a - B)[0] != -1:
                code, cond, script, x, y, z, ang = struct.unpack_from('>hHIiiiH', x1, a - B)
                aid = code if code <= 59 else 61 + k
                if code > 59: k += 1
                info['actors'].append({'id': aid, 'code': code, 'cond': cond, 'x': x / 65536 / 32 - 0.5,
                                       'y': y / 65536, 'z': z / 65536 / 32 - 0.5, 'angle': ang,
                                       'label': names.get(code, '').title() if code <= 59 else npcn.get(code) or f'NPC {aid} (sprite 0x{code:X})'})
                a += 24
            info['next_actor'] = 61 + k
            npc = PORTRAITS.npc_faces(bank)                # the bank's own NPC table and numbering
            for a_ in info['actors']:                   # the dialogue face the game gives each person
                a_['face'] = a_['code'] if a_['code'] <= 59 else npc.get(a_['code'])
            # room for characters' sprite sets after the room's sheet (build_scenes.char_sprites)
            info['char_space'] = build_scenes.SPRITE_LIMIT - ((build_scenes.SHEET + s.size(r['chr']) + 0x7FF) & ~0x7FF)
            p = rl(B + 0x30)
            if B <= p < B + len(x1):
                a = p
                while struct.unpack_from('>h', x1, a - B)[0] != -1 and a - B + 16 <= len(x1):
                    eid, flag, x, y, z, ang, cam, cam2 = struct.unpack_from('>hhhhhHhh', x1, a - B)
                    info['entries'].append({'id': eid, 'flag': flag, 'x': x / 32 - 0.5, 'y': y, 'z': z / 32 - 0.5,
                                            'angle': ang, 'cam': cam, 'cam2': cam2})   # cam: the view's yaw offset
                    a += 16
        # the base map's chests (talk entries 0x0013nnnn: tools/scenes/build_scenes.py plan_chests); their cells
        # are the map's event-grid cells 0x30 | id
        info['chests'] = []
        if len(x1) > 0x40 and rl(B) == 0xD001402B and B <= rl(B + 0x0C) < B + len(x1):
            a = rl(B + 0x0C)
            while a - B + 12 <= len(x1) and rl(a) != 0xFFFF0000:
                k, cond, act = rl(a), struct.unpack_from('>H', x1, a - B + 4)[0], rl(a + 8)
                if (k >> 16) & 0xFFF == build_scenes.CHEST_KIND:
                    c = {'id': k & 0xFFFF, 'facing': k >> 30, 'flag': cond, 'locked': bool(act & 0x000F0000)}
                    if act >> 24 == 2: c['gold'] = act & 0xFFFF
                    else: c['item'] = act & 0xFFFF
                    info['chests'].append(c)
                a += 12
        self.base_cache[(bank, n)] = info
        return info

    def map(self, n, bank=0, fid=None):
        """the map render of a base room (or of merged file `fid`: a scene's row "mpd" override)"""
        if fid is None:
            info = self.base(n, bank)
            if not info['mpd']: return None
            fid = self.row(n, bank)['mpd']
        m = MAPS.by_fid(fid)
        return MAPS.render(m['key']) if m else {'available': False, 'reason': f'map file {fid} is not known'}

    def resolve_mpd(self, v):
        """a row "mpd" value: a merged file id or 'bankN:row' (that row's map)"""
        if isinstance(v, str) and v.startswith('bank'):
            b_, r_ = v[4:].split(':')
            return self.row(int(r_), int(b_))['mpd']
        return int(str(v), 0)

    def map_by_ref(self, v):
        """the render of a row "mpd" value: a map by name ('S1:TURI00.MPD'), 'bankN:row' or a file id"""
        if isinstance(v, str) and re.fullmatch(r'(S1|S2|S3|PD):\S+\.MPD', v):
            tag, name = v.split(':', 1)
            return MAPS.render(name.replace('.', '_') if tag == 'S3' else f'{tag}_{name.replace(".", "_")}')
        return self.map(0, 0, self.resolve_mpd(v))


DISC = Disc()


# ---------------------------------------------------------------------------------------------------
# every map (MPD) of the four discs: the merged disc's file id (S3's own ids; the ports' file maps for
# S1/S2/PD, tools/port/port_scenes.py), the rows that use it, renders and thumbnails

class Maps:
    TAGS = (('S3', 0), ('S1', 1), ('S2', 2), ('PD', 3))

    def __init__(self):
        self.lock = threading.Lock()
        self.items = None

    def load(self):
        with self.lock:
            if self.items is not None: return
            DISC.load()
            items, by_fid = [], {}
            for tag, b in self.TAGS:
                if tag == 'S3':
                    files = [(e['dirindex'], e['name']) for e in DISC.files if e['name'].endswith('.MPD')]
                    merged = {i: i for i, _ in files}
                else:
                    fj = os.path.join(WORK, tag, 'files.json')
                    sj = os.path.join(WORK, 'port', PORT_DIRS[b], 'scenes.json')
                    if not (os.path.exists(fj) and os.path.exists(sj)): continue
                    files = [(e['dirindex'], e['name']) for e in json.load(open(fj, encoding='utf-8')) if e['name'].endswith('.MPD')]
                    fm = json.load(open(sj, encoding='utf-8')).get('file_maps', {}).get(tag, [])
                    merged = {i: (fm[i] if i < len(fm) and fm[i] != 65535 else None) for i, _ in files}
                for i, name in files:
                    key = name.replace('.', '_') if tag == 'S3' else f'{tag}_{name.replace(".", "_")}'
                    m = {'key': key, 'tag': tag, 'bank': b, 'name': name, 'src': i, 'fid': merged[i], 'rows': []}
                    items.append(m)
                    if merged[i] is not None: by_fid.setdefault(merged[i], m)
            for b in sorted(DISC.src):
                s_ = DISC.source(b)
                for n in range(s_.nrows()):
                    nm = DISC.room_name(n, b)
                    note = DISC.notes[b][n] if b else ''
                    if not nm or 'not ported' in note or 'padding' in note: continue
                    r = s_.row(n)
                    m = by_fid.get(r['mpd'])
                    if m: m['rows'].append({'bank': b, 'row': n, 'x1': nm, 'battle': bool('BTL' in nm and r['chp'])})
            self.items, self.fids = items, by_fid
            self.keys = {m['key']: m for m in items}

    def by_fid(self, fid):
        self.load(); return self.fids.get(fid)

    def get(self, key):
        self.load(); return self.keys.get(key)

    def read(self, m):
        """the map's bytes: as the merged disc has it (the port's file), else from its source disc"""
        if m['fid'] is not None:
            return DISC.source(m['bank'] if m['tag'] != 'S3' else 0).read(m['fid'])
        from iso import Iso
        iso = Iso(x5lib.DISCS[m['tag']])
        e = next(e for e in iso.walk() if e['name'] == m['name'])
        return iso.read(e['lba'], e['size'])

    def render(self, key):
        """tools/mpd/mpd_render.py output for the page (cached under WORK/editor_cache/maps/<key>)"""
        m = self.get(key)
        if not m: return {'available': False, 'reason': 'no such map'}
        d = cache_dir('maps', key)
        gj = os.path.join(d, 'grids.json')
        if not os.path.exists(gj):
            try:
                import mpd_render
            except ImportError:
                return {'available': False, 'reason': 'tools/mpd/mpd_render.py is not there yet'}
            src = os.path.join(d, m['name'])
            if not os.path.exists(src): open(src, 'wb').write(self.read(m))
            try:
                mpd_render.render(src, d)
            except Exception as ex:
                return {'available': False, 'reason': f'render failed: {ex}'}
        g = json.load(open(gj, encoding='utf-8'))
        # world (map units) -> image pixel for the page: px = s x, py = (2048 - z) s (mpd_render: z up the image)
        w2p = g.setdefault('world_to_pixel', {})
        if 'matrix' not in w2p:
            sc = g.get('px_per_cell', 16) / 32
            w2p['matrix'] = [sc, 0, 0, 0, -sc, 2048 * sc]
        base = f'/cache/maps/{key}/'
        imgs = {k: base + k + '.png' for k in ('ground', 'models', 'composite')
                if os.path.exists(os.path.join(d, k + '.png'))}
        return {'available': True, 'images': imgs, 'grids': g, 'key': key, 'fid': m['fid']}

    def textures(self, key):
        """the texture painter's palette (build 79): an atlas of the textures a surface tile may use (the map loads
        them, as RGB16; not the header's +0x38 / +0x48 ids: tools/mpd/mpd_edit.py info), 32 x 32 each, 16 a row"""
        m = self.get(key)
        if not m: return {'available': False, 'reason': 'no such map'}
        d = cache_dir('maps', key)
        tj = os.path.join(d, 'textures.json')
        if not os.path.exists(tj):
            import mpd_render, mpd_edit
            import numpy as np
            from PIL import Image
            src = os.path.join(d, m['name'])
            if not os.path.exists(src): open(src, 'wb').write(self.read(m))
            data = open(src, 'rb').read(); inf = mpd_edit.info(data)
            out = dict(inf, ids=[], cols=16, size=32)
            if inf['surface']:
                mp = mpd_render.MPD(src)
                ids = [i for i in range(inf['textures']) if i not in set(inf['not_on_tiles'])]
                tex = mp.textures(mp.primary_texture_chunks(), rgb16_ids=set(ids))
                ids = [i for i in ids if i in tex]
                atlas = np.zeros((32 * ((len(ids) + 15) // 16 or 1), 32 * 16, 4), np.uint8)
                for k, i in enumerate(ids):
                    img = tex[i][0]; th, tw = img.shape[:2]
                    cell = img[(np.arange(32) * th // 32)][:, (np.arange(32) * tw // 32)]
                    atlas[32 * (k // 16):32 * (k // 16) + 32, 32 * (k % 16):32 * (k % 16) + 32] = cell
                Image.fromarray(atlas, 'RGBA').save(os.path.join(d, 'textures.png'))
                out['ids'] = ids
            json.dump(out, open(tj, 'w', encoding='utf-8'))
        out = json.load(open(tj, encoding='utf-8'))
        if not out.get('ids'):
            return dict(out, available=False, reason='this map has no surface tiles (nothing to paint textures on)')
        return dict(out, available=True, atlas=f'/cache/maps/{key}/textures.png')

    def thumb(self, key):
        """a 320-pixel PNG of the map's drawn part (its bounding box), or None"""
        d = cache_dir('maps', key)
        t = os.path.join(d, 'thumb.png')
        if not os.path.exists(t):
            r = self.render(key)
            if not r.get('available'): return None
            from PIL import Image
            im = Image.open(os.path.join(d, 'composite.png')).convert('RGB')
            bb = im.point(lambda v: 255 if v > 6 else 0).convert('L').getbbox() or (0, 0) + im.size
            pad = 24
            bb = (max(0, bb[0] - pad), max(0, bb[1] - pad), min(im.width, bb[2] + pad), min(im.height, bb[3] + pad))
            im = im.crop(bb); im.thumbnail((320, 320))
            im.save(t)
            json.dump({'bbox': bb}, open(os.path.join(d, 'thumb.json'), 'w', encoding='utf-8'))
        return t

    def listing(self):
        self.load()
        names = {}
        for b in sorted(DISC.src):                # place names of the rows (the campaign map's)
            try: names[b] = campaign_place_names(b)
            except Exception: names[b] = {}
        out = []
        for m in self.items:
            rows = [dict(r, place=names.get(r['bank'], {}).get(r['row'], '')) for r in m['rows']]
            out.append({k: m[k] for k in ('key', 'tag', 'bank', 'name', 'fid')} | {'rows': rows,
                        'rooms': sum(1 for r in rows if not r['battle']), 'battles': sum(1 for r in rows if r['battle']),
                        'thumb': f'/maps/thumb/{m["key"]}.png'})
        return out


MAPS = Maps()


def campaign_place_names(bank):
    import campaign
    if bank not in _PLACES: _PLACES[bank] = campaign.place_names(DISC, x5lib, bank)
    return _PLACES[bank]


_PLACES = {}


# ---------------------------------------------------------------------------------------------------
# portraits: the 64 x 64 status portraits (FACE64A/B/C: characters 0-19 / 20-39 / 40-59, 0x2000-byte
# slots of RGB555; three "not yet" slots, then three tiers a character, X017's table 0x0608D8C8;
# FACE64M: NPC portraits), for the cast palette, the message window and the map

class Portraits:
    def __init__(self):
        self.lock = threading.Lock()
        self.files = None

    def load(self):
        with self.lock:
            if self.files is not None: return
            DISC.load()
            self.files = {}
            for k in 'ABCM':
                e = next(e for e in DISC.files if e['name'] == f'FACE64{k}.DAT')
                self.files[k] = DISC.iso.read(e['lba'], e['size'])
            self.read_ext()

    EXT = os.path.join(ROOT, 'patches', 'sf3x', 'characters_ext.json')

    def read_ext(self):
        self.mtime = int(os.path.getmtime(self.EXT))
        self.ext = {int(str(c['id']), 0): c for c in json.load(open(self.EXT, encoding='utf-8'))['characters']}

    def fresh(self):
        """characters_ext.json changed: read it again and drop the roster's cached portraits"""
        self.load()
        if int(os.path.getmtime(self.EXT)) == self.mtime: return
        with self.lock:
            self.read_ext()
            d = cache_dir('portraits')
            for f in os.listdir(d):
                m = re.fullmatch(r'(\d+)_\d\.png', f)
                if m and int(m.group(1)) > 59: os.remove(os.path.join(d, f))

    def slot(self, c, tier):
        """(file, offset) of character c's portrait at a tier, or None"""
        self.load()
        if c <= 59:
            k, o = 'ABC'[c // 20], 0x6000 + (c % 20) * 0x6000 + tier * 0x2000
            return (k, o) if o + 0x2000 <= len(self.files[k]) else (k, 0x6000 + (c % 20) * 0x6000)
        # a roster character's, in the build's order (patches/sf3x/build_sf3x.py build_datafile; src/sf3x.c
        # sf3x_face_select): its `portrait` (the tier's, else the character's: FACE64M entry M<n>, or a party
        # character's), else its `face` (a party character's), else its look monster's status portrait (S3's X017
        # list), else one made from that monster's battle figure, else (no look monster) its base character's
        ch = self.ext.get(c)
        if not ch: return None
        lk = lambda v: None if v in (None, 'base') else int(str(v), 0)
        tiers = [t if isinstance(t, dict) else {} for t in (ch.get('tiers') or [])]
        look = lk(tiers[0]['look']) if tiers and 'look' in tiers[0] else lk(ch.get('look_monster'))
        t = tiers[tier] if tier < len(tiers) else {}
        if tier and 'look' in t: look = lk(t['look'])             # a later tier keeps tier 0's look unless it has one
        party = lambda v: (int(str(v), 0) if re.fullmatch(r'0x[0-9a-fA-F]+|\d+', str(v))
                           else DISC.names(DISC.row(78)['x5']).get(str(v).lower()))
        spec = t.get('portrait', ch.get('portrait'))
        if spec is None and ch.get('face', 'auto') != 'auto': spec = ch['face']
        if spec is not None:
            if re.fullmatch(r'[Mm]\d+', str(spec)): return 'M', int(str(spec)[1:]) * 0x2000
            cid = party(spec)
            return self.slot(cid, 0) if cid is not None and 0 <= cid <= 59 else None
        if look is not None:
            k = MONSTERS.portrait_index('S3', look)
            return ('M', k * 0x2000) if k is not None else ('made', look)
        cid = party(ch.get('base', 0))
        return self.slot(cid, 0) if cid is not None and 0 <= cid <= 59 else None

    def png(self, c, tier):
        """cached PNG path of a portrait (WORK/editor_cache/portraits), or None"""
        if c > 59: self.fresh()
        path = os.path.join(cache_dir('portraits'), f'{c}_{tier}.png')
        if os.path.exists(path): return path
        s = self.slot(c, tier)
        if not s: return None
        if s[0] == 'made':                               # made from the look monster's figure, as the game does
            f = MONSTERS.portrait_png('S3', s[1])
            if f: shutil.copyfile(f, path)
            return path if f else None
        from PIL import Image
        d = self.files[s[0]][s[1]:s[1] + 0x2000]
        px = struct.unpack('>4096H', d)
        im = Image.new('RGB', (64, 64))
        im.putdata([((v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3) for v in px])
        im.save(path)
        return path

    def npc_faces(self, bank=0):
        """{sprite code: dialogue face} for room people: X002's NPC face table 0x0602D3B0 (6-byte
        entries {s16 key, u16 face, u16 face}; the key is the sprite's code). The S1 and S2 banks have their
        own, in their numbering (bank data header +0x2C, tools/port/port_scenes.py); other banks have none"""
        DISC.load()
        cache = self.__dict__.setdefault('_npc', {})
        if bank not in cache:
            d, o = DISC.x002, 0x0602D3B0 - 0x0602A000
            if bank:
                d, o = b'', 0
                if bank in DISC.bank_data and bank in DISC.src:
                    d = DISC.file(DISC.bank_data[bank], bank)[1]
                    o = struct.unpack_from('>I', d, 0x2C)[0] if d[:4] == b'SF3B' else 0
            out = {}
            while o and o + 6 <= len(d):
                k, f, _ = struct.unpack_from('>hHH', d, o)
                if k == -1: break
                out[k] = f; o += 6
            cache[bank] = out
        return cache[bank]

    def face_table(self, bank=0):
        """[(file id, offset, size) or None] x 300: the dialogue faces of a bank. S3's X022 table (0x060765B0);
        a ported bank with its own (banks 1, 2: its bank data, tools/port/port_scenes.py, header +0x28; file ids
        are the merged disc's, PORT_S2.md section 13); the Premium Disc's bank and mixed banks use S3's"""
        tabs = self.__dict__.setdefault('_tabs', {})
        if bank in tabs: return tabs[bank]
        DISC.load()
        if bank:
            raw = None
            if bank in DISC.bank_data and bank in DISC.src:
                d = DISC.file(DISC.bank_data[bank], bank)[1]
                fo = struct.unpack_from('>I', d, 0x28)[0] if d[:4] == b'SF3B' and len(d) > 0x2C else 0
                if fo: raw = d[fo:fo + 3600]
            if raw is None:
                tabs[bank] = self.face_table(0); return tabs[bank]
        else:
            if not hasattr(self, '_x022'):
                e = next(e for e in DISC.files if e['name'] == 'X022.BIN')
                self._x022 = DISC.iso.read(e['lba'], e['size'])
            raw = self._x022[0x060765B0 - 0x06070000:0x060765B0 - 0x06070000 + 3600]
        tabs[bank] = [None if e[0] == 0xFFFFFFFF else e for e in (struct.unpack_from('>III', raw, 12 * k) for k in range(300))]
        return tabs[bank]

    def face_png(self, face, bank=0):
        """a dialogue face (KAO file) of a bank's numbering as a cached PNG, or None. X022's face table
        0x060765B0: 300 x {u32 file, u32 offset, u32 size} (a ported bank has its own: face_table); a block is
        one word-LZSS stream (tools/port/wlzss.py) of: 17 header words (width, height, frame offsets and
        rects), 256 RGB555 colours, the width x height 8-bit image, then the eye and mouth frames
        (ENGINE_NOTES "KAO dialogue portraits")"""
        if not 0 <= face < 300: return None
        tab = self.face_table(bank)
        own = bank != 0 and tab is not self.face_table(0)
        path = os.path.join(cache_dir('faces'), f'b{bank}_{face}.png' if own else f'{face}.png')
        if os.path.exists(path): return path
        e = tab[face]
        if e is None: return None
        fid, off, size = e
        try:
            _, data = DISC.file(fid, bank if own else 0)
        except (KeyError, ValueError, OSError):
            return None
        blk = data[off:off + size]
        try:
            import wlzss
            words, _ = wlzss.decompress(blk, 0, maxw=0x8000)    # the whole block is one stream
            w, h = words[0], words[1]
            if not (16 <= w <= 128 and 16 <= h <= 128) or len(words) < 273 + w * h // 2: return None
            px = b''.join(struct.pack('>H', v) for v in words[273:273 + w * h // 2])
            pal = [((v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3) for v in words[17:273]]
            from PIL import Image
            im = Image.new('RGB', (w, h)); im.putdata([pal[b] for b in px])
            im.save(path)
            return path
        except Exception:
            return None

    def sprite_sizes(self):
        """{character: (small set, full set)} bytes: X022's field sprite table (build_scenes.char_sprites)"""
        e = next(e for e in DISC.files if e['name'] == 'X022.BIN')
        x = DISC.iso.read(e['lba'], e['size'])
        out = {}
        for i in range(60):
            o = build_scenes.CHAR_SPRITES + 28 * i
            c = struct.unpack_from('>H', x, o)[0]
            parts = [(struct.unpack_from('>HH', x, o + 4 + 4 * k)[1] * 16 + 0x7FF) & ~0x7FF for k in range(6)]
            out[c] = (max(parts[0::2]), max(parts[1::2]))
        return out

    def cast(self):
        """the palette: S3's characters 0-59 and the roster's, with names and tiers"""
        self.fresh()
        sizes = self.sprite_sizes()
        names = {v: k for k, v in DISC.names(DISC.row(78)['x5']).items()}
        out = []
        for c in range(60):
            if c in names:
                tiers = 2 if c == 59 else 3                 # Jane's last tier has no portrait of its own
                grp = ('Scenario 1', 'Scenario 2', 'Scenario 3')[c // 20]   # the forces: Synbios's, Medion's, Julian's
                out.append({'id': c, 'name': names[c].title(), 'group': grp, 'tiers': tiers,
                            'face': [c + 60 * t for t in range(tiers)], 'talk': True, 'sprites': sizes.get(c),
                            'talkimg': [f'/face/{c + 60 * t}.png' for t in range(tiers)]})
        for c, ch in sorted(self.ext.items()):
            out.append({'id': c, 'name': ch['name'], 'group': 'Roster', 'tiers': max(1, len(ch.get('tiers') or [])),
                        'face': [300 + 66 * t + c - 61 for t in range(3)],
                        'talk': any(f is not None for f in ch.get('dialogue_faces') or []),   # a dialogue portrait (build 31)
                        'talkimg': [face_url(f) for f in (ch.get('dialogue_faces') or [])]})
        groups = cast_groups()
        for e in out:
            e['groups'] = [g for g in CAST_GROUPS if e['id'] in groups.get(g, ())]
            v = f'79-{self.mtime}' if e['id'] > 59 else '79'      # v: renewed when characters_ext.json changes
            e['img'] = [f'/portrait/{e["id"]}/{t}.png?v={v}' for t in range(e['tiers'])]
        return out


PORTRAITS = Portraits()


# the cast's filter groups (scenes/cast_groups.json): forces, monsters, factions
CAST_GROUPS = ['S1', 'S2', 'S3', 'Mon', 'Rep', 'Imp', 'Blz', 'Ind']
CAST_GROUPS_JSON = os.path.join(SCENES, 'cast_groups.json')


def cast_groups():
    if not os.path.exists(CAST_GROUPS_JSON): return {}
    return json.load(open(CAST_GROUPS_JSON, encoding='utf-8'))


def set_cast_group(cid, group, on):
    """put character `cid` in a group or take it out; the file keeps its comment and its one-line lists"""
    if group not in CAST_GROUPS: raise ValueError(f'no group {group}')
    cid = int(cid)
    if not 0 <= cid <= 126: raise ValueError('a character id is 0..126')
    d = cast_groups()
    ids = set(d.get(group, []))
    if on: ids.add(cid)
    else: ids.discard(cid)
    d[group] = sorted(ids)
    out = {'_comment': d.get('_comment', '')}
    out.update({g: d.get(g, []) for g in CAST_GROUPS})
    text = json.dumps(out, indent=1)
    for g in CAST_GROUPS:                                   # one line a group
        text = text.replace(f'"{g}": ' + json.dumps(out[g], indent=1).replace('\n', '\n '), f'"{g}": ' + json.dumps(out[g]))
    open(CAST_GROUPS_JSON, 'w', encoding='utf-8', newline='\n').write(text + '\n')
    return [g for g in CAST_GROUPS if cid in out[g]]


def emote_list():
    """the emote balloons captured from the game (tools/editor/emote_icons.py): {n: {w, h}}, or {}"""
    p = os.path.join(WORK, 'editor_cache', 'emotes', 'emotes.json')
    return json.load(open(p, encoding='utf-8')).get('emotes', {}) if os.path.exists(p) else {}


def face_url(f):
    """a characters_ext.json dialogue face (S3's number, or "S1:n" / "S2:n": a ported bank's) -> its picture's URL"""
    if f is None: return None
    m = re.fullmatch(r'(S[123]):(\d+)', str(f))
    if m: return f'/face/{ {"S3": 0, "S1": 1, "S2": 2}[m.group(1)]}/{m.group(2)}.png'
    return f'/face/{int(str(f), 0)}.png'


NPC_NAMES = os.path.join(ROOT, 'scenes', 'npc_names.json')
NPC_PROPOSED = os.path.join(ROOT, 'scenes', 'npc_names_proposed.json')


def npc_proposed(bank=0):
    """{sprite code: (name, basis)}: scenes/npc_names_proposed.json, names worked out from the game's speaker tags,
    dialogue faces and the sprites' looks (townspeople the player only talks to have none)"""
    if not os.path.exists(NPC_PROPOSED): return {}
    return {int(str(e['code']), 0): (e['name'], e.get('basis', ''))
            for e in json.load(open(NPC_PROPOSED, encoding='utf-8')).get('names', []) if int(e.get('bank', 0)) == bank}


def npc_names(bank=0, source=None):
    """{sprite code: name} for a bank's people and the actors its cutscenes place (ids 61 and up): a name set in the
    editor (scenes/npc_names.json: {"names": [{"bank": 0, "code": "0x50", "name": "Bresby"}]}), else the roster
    character whose dialogue face is the sprite's face in the bank's NPC face table (characters_ext.json
    dialogue_faces: S3's numbers, or "S1:n" / "S2:n" for those banks), else a proposed name (npc_proposed).
    source: a dict that gets {code: basis} for the proposed names used"""
    PORTRAITS.fresh()
    faces, want = PORTRAITS.npc_faces(bank), {1: 'S1', 2: 'S2'}.get(bank, 'S3')
    by_face = {}
    for c, ch in sorted(PORTRAITS.ext.items()):
        for f in ch.get('dialogue_faces') or []:
            if f is None: continue
            m = re.fullmatch(r'(S[123]):(\d+)', str(f))
            fb, fn = (m.group(1), int(m.group(2))) if m else ('S3', int(str(f), 0))
            if fb == want: by_face.setdefault(fn, ch['name'])
    out = {code: by_face[f] for code, f in faces.items() if f in by_face}
    for code, (name, basis) in npc_proposed(bank).items():
        if code not in out:
            out[code] = name
            if source is not None: source[code] = basis
    if os.path.exists(NPC_NAMES):
        for e in json.load(open(NPC_NAMES, encoding='utf-8')).get('names', []):
            if int(e.get('bank', 0)) == bank and e.get('name'):
                out[int(str(e['code']), 0)] = e['name']
                if source is not None: source.pop(int(str(e['code']), 0), None)
    return out


def set_npc_name(bank, code, name):
    """scenes/npc_names.json: the name of sprite code `code` in `bank` (an empty name removes it)"""
    rows = json.load(open(NPC_NAMES, encoding='utf-8')).get('names', []) if os.path.exists(NPC_NAMES) else []
    rows = [e for e in rows if not (int(e.get('bank', 0)) == bank and int(str(e['code']), 0) == code)]
    name = (name or '').strip()
    if name: rows.append({'bank': bank, 'code': f'0x{code:X}', 'name': name})
    rows.sort(key=lambda e: (int(e.get('bank', 0)), int(str(e['code']), 0)))
    with open(NPC_NAMES, 'w', encoding='utf-8', newline='\n') as fh:
        json.dump({'_comment': 'Names of the people the game shows by sprite (room people, cutscene actors), set in the '
                               'scene editor: they replace "NPC 65 (sprite 0x50)" / "actor 61" in labels and the Read tab.',
                   'names': rows}, fh, indent=1, ensure_ascii=False)
        fh.write('\n')
    DISC.base_cache.clear()
    return npc_info(bank)


def npc_info(bank=0):
    """{code: {face, name, proposed}} for the editor: every sprite code with a face or a name in the bank; proposed:
    the reason for a proposed name (npc_proposed), shown until a name is set"""
    src = {}
    faces, names = PORTRAITS.npc_faces(bank), npc_names(bank, src)
    return {str(c): {'face': faces.get(c), 'name': names.get(c), 'proposed': src.get(c)} for c in sorted(set(faces) | set(names))}


SCENARIO_ORDER = {1: 0, 2: 1, 0: 2, 3: 3}         # lists show Scenario 1, 2, 3, the Premium Disc, then mixed banks


# ---------------------------------------------------------------------------------------------------
# monsters: the catalogue of all four scenarios (tools/monsters/monsters.py), the mixed banks' monsters

class Monsters:
    def __init__(self):
        self.lock = threading.Lock()
        self.cat = None

    def load(self):
        with self.lock:
            if self.cat is not None: return
            sys.path.insert(0, os.path.join(ROOT, 'tools', 'monsters')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'port'))
            import monsters as monlib, mixbank
            self.monlib, self.mixbank = monlib, mixbank
            self.w = monlib.Work(WORK)
            self.cat = monlib.catalogue(self.w)

    EFFECTIVE = {1: 'Sword', 2: 'Lance', 3: 'Axe', 4: 'Bow', 5: 'Magic', 6: 'Holy', 7: 'Demon', 8: 'Vandal'}
    ELEMENTS = ('Earth', 'Fire', 'Ice', 'Spark', 'Wind', 'Light', 'Dark')
    MOVES = ['Unknown', 'Normal', 'Centaur', 'Beast', 'Tank', 'Flying', 'Floating', 'Aquatic', 'Archer', 'Bowknight',
             'Elf', 'Mage', 'Healer', 'type 13']

    def traits(self):
        """(item effective types {item: {type}}, item names, spell names, S3's four X013 creature lists {type: ids})"""
        if getattr(self, '_traits', None): return self._traits
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'items')); import export_items, ast
        rows, inames = export_items.sf3_items(WORK, None)[:2]
        eff = {i: {r[0x0A], r[0x0C]} - {0} for i, r in rows.items()}
        src = open(os.path.join(ROOT, 'patches', 'sf3x', 'build_sf3x.py'), encoding='utf-8').read()
        node = next(n for n in ast.parse(src).body if isinstance(n, ast.Assign) and getattr(n.targets[0], 'id', '') == 'GAME_SPELLS')
        spells = dict(enumerate(ast.literal_eval(node.value)))
        sx = os.path.join(ROOT, 'patches', 'sf3x', 'spells_ext.json')
        if os.path.exists(sx):
            for e in json.load(open(sx, encoding='utf-8')).get('spells', []):
                if e.get('name'): spells[int(str(e['id']), 0)] = e['name']
        cats = dict(zip((6, 7, 8, 5), self.mixbank.s3_categories(self.w)))   # X013_CATS order: Holy, Demon, Vandal, Magic
        self._traits = (eff, inames, spells, cats)
        return self._traits

    def listing(self):
        """[monster] of every scenario (each with its tag) without the stat bytes: stats, resistances, spells, held
        items, movement type; what it is weak to as SF3Sync's engine decides (patches: docs/WEAPON_TYPES_AUDIT.md 1.3:
        the weapon triangle from the effective types of the items it holds, bows against flyers, rods / ankhs / wands /
        vandal weapons against the ids in X013's four lists, which every bank keys on the monster's own id) and the
        bonus its own weapon gives"""
        self.load()
        eff, inames, spells, cats = self.traits()
        keys = ('id', 'name', 'level', 'hp', 'mp', 'sprite', 'model', 'music', 's3_special')
        beats = {1: 'Lance', 2: 'Axe', 3: 'Sword'}          # carrying a sword (type 1) makes it a lance's target...
        out = []
        for tag, ms in self.cat.items():
            for m in ms:
                r = bytes.fromhex(m['stats'])
                items = [i for i in struct.unpack_from('>4H', r, 0x1C) if i]
                own = set().union(*(eff.get(i, set()) for i in items)) if items else set()
                weak = [beats[t] for t in sorted(own) if t in beats]
                if r[0x41] in (5, 6): weak.append('Bow')
                weak += [self.EFFECTIVE[t] for t in (5, 6, 7, 8) if m['id'] in cats[t]]
                sp = [(r[0x14 + 2 * k], r[0x15 + 2 * k]) for k in range(3) if r[0x14 + 2 * k]]
                out.append(dict({k: m.get(k) for k in keys}, tag=tag, map=bool('set' in m and m['set']['size'] > 32 or m['sheets']),
                                hud='hud' in m, carried='fid' in (m.get('model_file') or {}),
                                portrait='own' if self.portrait_index(tag, m['id']) is not None else 'made' if 'hud' in m else None,
                                attack=r[4], defense=r[5], agility=r[6], move=r[7], luck=r[8],
                                res=[b - 256 if b > 127 else b for b in r[0x0C:0x13]],
                                spells=[[i, lv, spells.get(i, f'spell {i:#x}')] for i, lv in sp],
                                items=[[i, inames.get(i) or f'item {i:#x}'] for i in items],
                                movement=self.MOVES[r[0x41]] if r[0x41] < len(self.MOVES) else str(r[0x41]),
                                weak=weak, bonus=[self.EFFECTIVE[t] for t in sorted(own) if t in self.EFFECTIVE],
                                key=m['stats']))
        return out

    def png(self, tag, i, kind):
        """a monster's map sprite (kind 'map') or HUD figure ('hud'), first frame, as a cached PNG"""
        self.load()
        f = os.path.join(cache_dir('monsters'), f'{tag}_{i:02X}_{kind}.png')
        if os.path.exists(f): return f
        ms = self.cat.get(tag, [])
        if not 0 <= i < len(ms): return None
        m, ml = ms[i], self.monlib
        try:
            if kind == 'hud':
                fr = ml.first_frame(ml.part_bytes(self.w, m['hud'])) if 'hud' in m else None
            elif 'set' in m and m['set']['size'] > 32: fr = ml.first_frame(ml.part_bytes(self.w, m['set']))
            elif m['sheets']: fr = ml.first_frame(ml.sheet_bytes(self.w, ml.BANK_OF[tag], m['sheets'][0]), ml.SPRITE_ID + m['sprite'])
            else: fr = None
        except Exception:
            fr = None
        if not fr: return None
        ml.png(f, fr)
        return f

    def portrait_index(self, tag, i):
        """the monster's status portrait in its scenario (FACE64M entry, through that scenario's X017 list), or None"""
        self.load()
        pg = self.__dict__.setdefault('_pg', {})
        if tag not in pg: pg[tag] = {m: k for k, g in enumerate(self.monlib.portrait_groups(self.w, tag)) for m in g}
        return pg[tag].get(i)

    def portrait_png(self, tag, i):
        """the monster's status portrait as a cached PNG: its own (FACE64M), else one made from its battle figure
        as SF3X makes it (cart/facegen.c: a 32 x 32 window over the top of the figure, doubled, on a backdrop)"""
        self.load()
        f = os.path.join(cache_dir('monsters'), f'{tag}_{i:02X}_portrait.png')
        if os.path.exists(f): return f
        from PIL import Image
        k = self.portrait_index(tag, i)
        if k is not None:
            d = self.monlib.portrait_face(self.w, tag, k)
            if d:
                px = struct.unpack('>4096H', d)
                im = Image.new('RGB', (64, 64))
                im.putdata([((v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3) for v in px])
                im.save(f); return f
        h = self.png(tag, i, 'hud')
        if not h: return None
        fig = Image.open(h).convert('RGBA'); box = fig.getbbox()
        if not box: return None
        x0 = (box[0] + box[2]) // 2 - 16; y0 = box[1]
        win = Image.new('RGBA', (32, 32)); win.paste(fig.crop((x0, y0, x0 + 32, y0 + 32)), (0, 0))
        bg = Image.new('RGBA', (64, 64))
        bg.putdata([(24 + y // 4, 32 + y // 3, 72 + y, 255) for y in range(64) for _ in range(64)])
        bg.alpha_composite(win.resize((64, 64), Image.NEAREST))
        bg.convert('RGB').save(f); return f

    def bank_report(self, bank):
        """a mixed bank's monsters with the ids and sprite indices the build gives them, or the build's error"""
        self.load()
        m = mixed_banks().get(bank)
        if not m: raise ValueError(f'no mixed bank {bank}')
        try:
            mb = self.mixbank.MixBank(m['defn'], self.w, self.cat, m['file'])
        except SystemExit as x:
            return {'bank': bank, 'error': str(x), 'monsters': []}
        out = []
        for i, (tag, mm, spec) in sorted(mb.by_id.items()):
            out.append({'id': i, 'tag': tag, 'src': mm['id'], 'name': mm['name'], 'spec': spec, 'sprite': mb.sprite(i),
                        's3_look': mb.look_of[i][0] == 'S3' and tag != 'S3', 'moved': i != mm['id']})
        return {'bank': bank, 'monsters': out, 'count': mb.n}

    def save_bank(self, bank, defn):
        """write a mixed bank's definition (checked by building its monster table first)"""
        self.load()
        m = mixed_banks().get(bank)
        name = m['file'] if m else f'bank{bank}.json'
        if int(str(defn.get('bank', bank)), 0) != bank or bank not in (4, 5): raise ValueError('mixed banks are 4 and 5')
        try:
            self.mixbank.MixBank(defn, self.w, self.cat, name)
        except SystemExit as x:
            raise ValueError(str(x))
        d = os.path.join(SCENES, 'banks'); os.makedirs(d, exist_ok=True)
        open(os.path.join(d, name), 'w', encoding='utf-8', newline='\n').write(json.dumps(defn, indent=2, ensure_ascii=False) + '\n')
        return self.bank_report(bank)


MONSTERS = Monsters()


# ---------------------------------------------------------------------------------------------------
# scene folders

def scene_dir(name):
    if not NAME_RE.fullmatch(name): raise ValueError(f'bad scene name {name!r}')
    return os.path.join(SCENES, name)


_ITEMS = []
def item_list():
    """the merged item table's names (tools/items/export_items.py sf3_items), for chests and held items"""
    if not _ITEMS:
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'items')); import export_items
        names = export_items.sf3_items(WORK, None)[1]
        _ITEMS.extend({'id': i, 'name': n} for i, n in sorted(names.items()) if n)
    return _ITEMS


def bank_flags(bank):
    """the chest and barrel flags the bank's scenes use (scene.json "chests", battle "add" "flag") and the next
    free one in 0xE00-0xEFF (free in S3; tools/scenes/build_scenes.py): free of every use in the bank
    (tools/scenes/flagindex.py: scripts, C sources, chests, barrels, named flags) and of the shared flags"""
    import flagindex
    taken = {e['flag'] for e in flagindex.report()['flags'] if e['bank'] == bank and (e['uses'] or e['name'])}
    taken |= {f for a, z in flagindex.shared() for f in range(a, z + 1) if 0xE00 <= f <= 0xEFF}
    used = {}
    for d in sorted(os.listdir(SCENES)):
        p = os.path.join(SCENES, d, 'scene.json')
        if not os.path.exists(p): continue
        cfg = json.load(open(p, encoding='utf-8'))
        if int(str(cfg.get('bank', 0)), 0) != bank: continue
        for c in cfg.get('chests', []):
            if 'flag' in c: used.setdefault(int(str(c['flag']), 0), []).append(d)
        for a_ in (cfg.get('battle') or {}).get('add', []):
            if 'flag' in a_: used.setdefault(int(str(a_['flag']), 0), []).append(d)
    nxt = next((f for f in range(0xE00, 0xF00) if f not in used and f not in taken), None)
    return {'used': {f'0x{f:X}': v for f, v in sorted(used.items())}, 'next': nxt}


def search_scenes(q, limit=300):
    """every line of the scenes' files (script, text, C sources, scene.json) that holds `q` (case-insensitive; a
    number also matches its other spellings: 0xE00 / 3584)"""
    q = (q or '').strip()
    if not q: return []
    alts = {q.lower()}
    try:
        v = int(q, 0); alts |= {f'0x{v:x}', f'0x{v:03x}', f'0x{v:04x}', str(v)}
    except ValueError: pass
    out = []
    for d in sorted(os.listdir(SCENES)):
        sd = os.path.join(SCENES, d)
        if not os.path.exists(os.path.join(sd, 'scene.json')): continue
        for fn in sorted(os.listdir(sd)):
            if not fn.endswith(('.sfs', '.txt', '.c', '.h', '.json')): continue
            for n, line in enumerate(open(os.path.join(sd, fn), encoding='utf-8', errors='replace').read().splitlines(), 1):
                low = line.lower()
                if any(a in low for a in alts):
                    out.append({'scene': d, 'file': fn, 'line': n, 'text': line.strip()[:160]})
                    if len(out) >= limit: return out
    return out


def room_start_lines(x1):
    """(message lines, flags it tests) of a room's start event (header slot 5) and the functions it calls"""
    import outline
    evs = outline.outline(x1)
    by = {e['title']: e for e in evs}
    start = next((e for e in evs if 'header slot 5' in e['title']), None)
    seen, todo, n, flags = set(), [start] if start else [], 0, []
    while todo:
        e = todo.pop()
        if e['title'] in seen: continue
        seen.add(e['title'])
        for l in map(str, e['lines']):
            if re.search(r'\(message 0x|msg_window', l): n += 1
            if e is start:
                flags += [int(x, 16) for x in re.findall(r'flag_test\(0x([0-9A-Fa-f]+)\)', l)]
            for m in re.finditer(r'call (sub_[0-9A-Fa-f]+)', l):
                if m.group(1) in by: todo.append(by[m.group(1)])
    return n, flags


def project_check():
    """problems across every scene (the editor's "Check all"): [{level, scene, line, message}]. Rules: script errors and
    warnings; links and go-to targets that don't exist; mixed-bank scenes nothing leads to; flags a scene tests but nothing
    sets; a character joining in two scenes of a bank; enemies, chests and barrels on no-entry cells or the map edge;
    chests on another event cell"""
    import flagindex
    out = []
    def add(level, scene, msg, line=None, fix=None):
        out.append(dict({'level': level, 'scene': scene, 'line': line, 'message': msg}, **({'fix': fix} if fix else {})))
    cam = json.load(open(CAMPAIGN_JSON, encoding='utf-8')) if os.path.exists(CAMPAIGN_JSON) else {}
    portals = cam.get('portals', [])
    scenes, compiled = {}, {}
    for d in sorted(os.listdir(SCENES)):
        p_ = os.path.join(SCENES, d, 'scene.json')
        if not os.path.exists(p_): continue
        try:
            cfg = json.load(open(p_, encoding='utf-8'))
            b = int(str(cfg.get('bank', 0)), 0)
            nos = [int(str(r['scene']), 0) for r in cfg.get('rows', [])] or ([int(str(cfg['scene']), 0)] if 'scene' in cfg else [])
        except Exception as ex:
            add('error', d, f'scene.json could not be read: {ex}'); continue
        for n in nos: compiled[(b, n)] = d
        scenes[d] = (cfg, b)
    nrows = {}
    def exists(b, sc):
        if sc >= 0x1C0: return sc - 0x1C0 < len(portals)
        if (b, sc) in compiled: return True
        if b >= 4: return False
        if b not in nrows:
            try: nrows[b] = len(DISC.rows(b))
            except Exception: nrows[b] = 0x1C0
        return sc < nrows[b]
    refs = {}                                        # (bank, scene) -> who leads there
    def lead(b, sc, who): refs.setdefault((b, sc), []).append(who)
    joins = {}
    def links_and_script(d, cfg, b):
        for l in cfg.get('links') or []:
            t = l.get('to') or [None]
            sc = int(str(t[0]), 0) if t[0] is not None else None
            if sc is None: continue
            lead(b, sc, d)
            if not exists(b, sc): add('error', d, f'door {l.get("door")} leads to scene {sc} of bank {b}, which doesn\'t exist')
        for r in cfg.get('rows') or []:
            for l in r.get('links', []):
                sc = int(str(l['to'][0]), 0); lead(b, sc, d)
                if not exists(b, sc): add('error', d, f'row {r.get("scene")} door {l.get("door")} leads to scene {sc}, which doesn\'t exist')
        sp = os.path.join(SCENES, d, cfg.get('script', 'script.sfs'))
        if os.path.exists(sp):
            try:
                j = parse(d, cfg, open(sp, encoding='utf-8').read())
            except Exception as ex:
                add('error', d, f'the script could not be read: {ex}'); return
            for e in j.get('errors', []): add('error', d, e['message'], e['line'])
            for w in j.get('warnings', []): add('warning', d, w['message'], w['line'])
            def walk(steps):
                for s in steps:
                    if s.get('op') == 'goto' and s.get('scene') is not None:
                        lead(b, s['scene'], d)
                        if not exists(b, s['scene']): add('error', d, f'goes to scene {s["scene"]} of bank {b}, which doesn\'t exist', s.get('line'))
                    if s.get('op') == 'join' and s.get('a'):
                        a = s['a']; key = a.get('value') if isinstance(a, dict) else None
                        if key is not None: joins.setdefault((b, key), []).append((d, a.get('name'), s.get('line')))
                    for k in ('then', 'else', 'yes', 'no', 'steps'):
                        if k in s: walk(s[k])
            for ev in j.get('events', []): walk(ev.get('body', []))
    for d, (cfg, b) in scenes.items():
        try: links_and_script(d, cfg, b)
        except Exception as ex: add('error', d, f'its settings could not be checked: {ex}')
    for k, pt in enumerate(portals):
        if pt.get('bank') is not None and pt.get('scene') is not None: lead(int(str(pt['bank']), 0), int(str(pt['scene']), 0), f'portal 0x{0x1C0 + k:X}')
    for h in cam.get('handovers', []):
        if 'go' in h: lead(int(str(h['go']['bank']), 0), int(str(h['go']['scene']), 0), 'campaign hand-over')
    for b_, m in mixed_banks().items():
        ng = (m['defn'].get('new_game') or {}).get('start')
        if ng: lead(b_, int(str(ng[0]), 0), f'bank {b_} new game')
    for (b, sc), d in sorted(compiled.items()):
        if b >= 4 and not [w for w in refs.get((b, sc), []) if w != d]:
            add('warning', d, f'nothing leads to bank {b} scene {sc} (no door, go to, portal or new game)')
    for (b, ch), us in sorted(joins.items()):
        if len({u[0] for u in us}) > 1:
            add('warning', us[0][0], f'{us[0][1]} joins in more than one scene of bank {b}: ' + ', '.join(sorted({u[0] for u in us})))
    for e in flagindex.report()['flags']:
        ws = [u['where'] for u in e['uses']]
        tested = [u for u in e['uses'] if 'tests it' in u['where'] or 'shown while' in u['where'] or 'needs it' in u['where'] or 'waits for it' in u['where']]
        sets = [u for u in e['uses'] if 'sets it' in u['where'] or 'clears it' in u['where'] or u['where'].startswith(('chest', 'barrel', 'carried'))]
        kind = (flagindex.range_of(e['flag']) or (0, 0, ''))[2]
        ours = kind in ('free', 'chests', 'events') or (e['bank'] >= 4 and kind not in ('engine', 'temporary', 'location', 'battle'))
        if tested and not sets and ours and not e['shared']:
            add('warning', tested[0]['scene'], f'flag 0x{e["flag"]:X} (bank {e["bank"]}) is tested but no scene sets it')
        for w in e['warnings']: add('warning', (e['uses'] or [{'scene': 'flags'}])[0]['scene'], f'flag 0x{e["flag"]:X}: {w}')
    for d, (cfg, b) in scenes.items():         # a mixed bank's battle: every base monster it keeps must be in the bank
        if cfg.get('battle') is None or b < 4: continue
        try:
            info = battle_info(int(str(cfg['base']), 0), room_bank(cfg)); rep = MONSTERS.bank_report(b)
        except Exception as ex:
            add('error', d, f'its battle could not be read: {ex}'); continue
        if rep.get('error'):
            add('error', d, f'bank {b}\'s monsters don\'t build: {rep["error"]}'); continue
        have = {(m['tag'], m['src']) for m in rep.get('monsters', [])}
        names = {m['id']: m['name'] for m in MONSTERS.listing() if m['tag'] == info['tag']}
        by_name = {v.lower(): k for k, v in names.items()}
        bt = cfg['battle']; swap = set()
        for k in (bt.get('enemies') or {}):           # a base monster by number or by name (build_battle base_id)
            if re.fullmatch(r'0x[0-9a-fA-F]+|\d+', str(k)): swap.add(int(str(k), 0))
            elif str(k).lower() in by_name: swap.add(by_name[str(k).lower()])
            else: add('error', d, f'"enemies": no {info["tag"]} monster named {k}')
        slots = {str(k) for k, v in (bt.get('slots') or {}).items()     # slots the build gives another monster or keeps off
                 if not isinstance(v, dict) or v.get('monster') or v.get('remove')}
        miss = {}
        for t in info['tables']:
            for sl in t['slots']:
                if sl['id'] < 0 or sl['id'] in (0x5B, 0xB7, 0xBC): continue
                if f'{t["table"]}:{sl["slot"]}' in slots or sl['id'] in swap: continue
                if (info['tag'], sl['id']) not in have: miss.setdefault(sl['id'], []).append(f'{t["table"]}:{sl["slot"]}')
        for mid, where in sorted(miss.items()):
            nm = names.get(mid, '?')
            same = next((m for m in rep.get('monsters', []) if m['name'].lower() == nm.lower()), None)
            if same:                                  # the bank has it from another scenario (S3's barrel...): use that one
                fix = {'kind': 'enemies_map', 'scene': d, 'from': f'0x{mid:X}', 'to': same['spec'],
                       'label': f'use the bank\'s {same["name"]} ({same["spec"]})'}
            else:
                fix = {'kind': 'bank_add', 'bank': b, 'spec': f'{info["tag"]}:0x{mid:X}', 'label': f'add {nm} to bank {b}'}
            add('error', d, f'the build stops: {info["tag"]} monster 0x{mid:X} ({nm}) in slots {", ".join(where)} is not in bank {b}: '
                            'add it to the bank (Monsters) or replace it on the slots', fix=fix)
    starts = {}                                 # rooms whose own start event shows lines: a cutscene before the scene's
    for d, (cfg, b) in scenes.items():
        if cfg.get('battle') is not None or cfg.get('base_start') is False or 'base' not in cfg or cfg.get('rows'): continue
        try:
            rb = room_bank(cfg); key = (rb, int(str(cfg['base']), 0))
            if key not in starts:
                _, bx1 = DISC.file(DISC.row(key[1], rb)['x1'], rb)
                starts[key] = room_start_lines(bx1)
            n, flags = starts[key]
            if n:
                add('warning', d, f"the room's own start event shows {n} line(s){' while flag ' + ', '.join(f'0x{f:X}' for f in flags) + ' is clear' if flags else ''}: "
                                  "a cutscene before this scene's own (Settings: untick \"the room's own start event first\" to leave it out)")
        except Exception:
            pass
    for d, (cfg, b) in scenes.items():         # objects on cells the game blocks
        bt, ch = cfg.get('battle') or {}, cfg.get('chests') or []
        cells = [(int(str(a['x']), 0), int(str(a['y']), 0), f'added enemy {k} ({a.get("monster")})') for k, a in enumerate(bt.get('add', []))]
        cells += [(int(str(v['x']), 0), int(str(v['y']), 0), f'slot {k}') for k, v in (bt.get('slots') or {}).items()
                  if isinstance(v, dict) and 'x' in v and 'y' in v and not v.get('remove')]
        cells += [(int(str(c['x']), 0), int(str(c['z']), 0), f'chest {k}') for k, c in enumerate(ch) if 'x' in c and 'z' in c and not c.get('remove')]
        if not cells: continue
        try:
            mp = DISC.map_by_ref((cfg.get('row') or {})['mpd']) if (cfg.get('row') or {}).get('mpd') else DISC.map(int(str(cfg['base']), 0), room_bank(cfg))
            g = mp['grids'] if mp and mp.get('available') else None
        except Exception:
            g = None
        for x, z, what in cells:
            if not (0 < x < 63 and 0 < z < 63): add('error', d, f'{what} at {x},{z} is on the map edge (no entry)')
        if not g: continue
        try:
            ter = dict(((x, z), v) for z, row in enumerate(g.get('terrain') or []) for x, v in enumerate(row))
            ev = [list(r) for r in (g.get('field_event') or g.get('event') or [])]
            for (x, z), v in ((tuple(map(int, k.split(','))), int(str(t), 0)) for k, t in ((cfg.get('map') or {}).get('terrain') or {}).items()):
                ter[(x, z)] = v
            for (x, z), v in ((tuple(map(int, k.split(','))), int(str(t), 0)) for k, t in ((cfg.get('map') or {}).get('events') or {}).items()):
                if ev: ev[z][x] = v
            base_ids = {int(str(c['base']), 0): c for c in ch if 'base' in c}
            for x, z, what in cells:
                if not (0 < x < 63 and 0 < z < 63): continue
                if cfg.get('battle') is not None and ter and ter.get((x, z)) == 0 and not what.startswith('chest'):
                    add('warning', d, f'{what} stands on a no-entry cell ({x},{z}: terrain 0)')
                if what.startswith('chest') and ev and ev[z][x]:
                    k = int(what.split()[1]); c = ch[k]
                    own = ev[z][x] >> 4 == 3 and ('base' in c and int(str(c['base']), 0) == ev[z][x] & 15
                                                   or (ev[z][x] & 15) in base_ids and (base_ids[ev[z][x] & 15].get('remove') or 'x' in base_ids[ev[z][x] & 15]))
                    if not own:
                        add('error', d, f'{what} at {x},{z} is on an event cell of the map (byte 0x{ev[z][x]:02X}): the build stops; move it')
        except Exception as ex:
            add('error', d, f'its map cells could not be checked: {ex}')
    return out


def list_scenes():
    out = []
    for d in sorted(os.listdir(SCENES)):
        p = os.path.join(SCENES, d, 'scene.json')
        if not os.path.exists(p): continue
        cfg = json.load(open(p, encoding='utf-8'))
        out.append({'name': d, 'scene': cfg.get('scene', (cfg.get('rows') or [{}])[0].get('scene')),
                    'base': cfg.get('base'), 'bank': int(str(cfg.get('bank', 0)), 0), 'room_bank': room_bank(cfg),
                    'battle': cfg.get('battle') is not None, 'links': cfg.get('links'), 'note': cfg.get('note', ''), 'test': bool(cfg.get('test')),
                    'script': os.path.exists(os.path.join(SCENES, d, cfg.get('script', 'script.sfs')))})
    return out


FILE_RE = re.compile(r'[A-Za-z0-9_][A-Za-z0-9_.-]*')


def scene_files(cfg):
    """check a scene.json's file names ("script", "text", "sources"): plain names in the scene's folder"""
    names = [cfg.get('script', 'script.sfs')] + ([cfg['text']] if cfg.get('text') else []) + list(cfg.get('sources') or [])
    for f in names:
        if not isinstance(f, str) or not FILE_RE.fullmatch(f) or '..' in f:
            raise ValueError(f'{f!r}: a scene file is a plain name in its folder (letters, digits, _ . -)')
    if not isinstance(cfg.get('sources', []), list): raise ValueError('"sources" is a list of file names')


def read_scene(name):
    d = scene_dir(name)
    cfg = json.load(open(os.path.join(d, 'scene.json'), encoding='utf-8'))
    scene_files(cfg)
    rd = lambda f: open(os.path.join(d, f), encoding='utf-8').read() if os.path.exists(os.path.join(d, f)) else None
    srcs = {s: rd(s) for s in cfg.get('sources', [])}
    return {'name': name, 'config': cfg, 'script': rd(cfg.get('script', 'script.sfs')),
            'text': rd(cfg.get('text', 'text.txt')) if cfg.get('text', 'text.txt') else None, 'sources': srcs}


def write_scene(name, cfg, script):
    d = scene_dir(name)
    if not isinstance(cfg, dict): raise ValueError('the scene settings are an object')
    scene_files(cfg)
    os.makedirs(d, exist_ok=True)
    try:                                         # a detour into this scene is test-only while the scene is
        import campaign
        campaign.set_detour_test(CAMPAIGN_JSON, int(str(cfg.get('bank', 0)), 0), int(str(cfg.get('scene', -1)), 0), bool(cfg.get('test')))
    except (ValueError, KeyError):
        pass
    open(os.path.join(d, 'scene.json'), 'w', encoding='utf-8', newline='\n').write(json.dumps(cfg, indent=2) + '\n')
    if script is not None:
        open(os.path.join(d, cfg.get('script', 'script.sfs')), 'w', encoding='utf-8', newline='\n').write(script)


TEMPLATE = """# {name}: a new scene on S3 row {base} ({x1}).
# Messages: 'Name: text' (indented lines continue it; a blank line starts a page).
# Directions: [Name walks to X,Z], [Name turns to Leader], [camera pans to X,Z], [wait 30] ...
# Double-click the map to put a cell's X,Z at the cursor.

on enter:
  Leader: ...
"""


def free_scene(bank):
    used = {s['scene'] for s in list_scenes() if s['bank'] == bank}
    num = next(b['first_new'] for b in DISC.banks() if b['bank'] == bank)
    while num in used: num += 1
    return num


def new_scene(name, base, bank=0, room=None):
    """a new scene on a room of bank `room` (default: the scene's own bank; a mixed bank's scenes take any)"""
    if os.path.exists(scene_dir(name)): raise ValueError(f'{name} already exists')
    room = bank if room is None or bank < 4 else room
    num = free_scene(bank)
    info = DISC.base(base, room)
    if not info['field']: raise ValueError(f'row {base} ({info["x1"]}) is not a field scene')
    cfg = {'note': f'(editor) a new scene on {BANK_NAMES[room]} row {base} ({info["x1"]}).', 'scene': num,
           'base': base, 'test': True, 'actors': []}
    if bank: cfg = dict(bank=bank, **cfg)
    if bank >= 4: cfg = dict(cfg, **{'from': BANK_TAG[room], 'place': info['x1'].replace('.BIN', '')})
    write_scene(name, cfg, TEMPLATE.format(name=name, base=base, x1=info['x1']))
    return read_scene(name)


def new_battle(name, base, bank, room):
    """a new battle of a mixed bank on a battle of bank `room`: its enemies as they are until replaced"""
    if os.path.exists(scene_dir(name)): raise ValueError(f'{name} already exists')
    if bank < 4: raise ValueError('battles are made in a mixed monster bank (4, 5)')
    r = DISC.row(base, room)
    if not r['chp']: raise ValueError(f'{BANK_NAMES[room]} row {base} is not a battle')
    cfg = {'note': f'(editor) a battle on {BANK_NAMES[room]} row {base} ({DISC.room_name(base, room)}).', 'bank': bank,
           'scene': free_scene(bank), 'from': BANK_TAG[room], 'base': base, 'test': True,
           'place': (DISC.room_name(base, room) or '').replace('.BIN', ''), 'battle': {'enemies': {}, 'slots': {}},
           'links': [{'door': 1, 'to': [0, 0]}, {'door': 2, 'to': [0, 0]}, {'door': 62, 'to': [0, 0]}]}
    write_scene(name, cfg, None)
    return read_scene(name)


def battle_info(base, room, orig=None):
    """a battle row's placement tables: [{table, slots: [{slot, id, x, y, side, group, flags, facing}]}], the
    room's scenario tag (monster ids are that scenario's). orig (disc, Source): the original disc's own file and
    battle id (the editor's banks hold the port's files, which S2 changed in places: X1BTL230's rows, X1BTL213)"""
    if orig:
        disc, osrc = orig
        name, x1 = osrc.x1(base); r = osrc.src.row(base)
        info = battle_info_tables(x1, disc)
        return {'tag': disc, 'battle_id': r['chp'], 'tables': info, 'x1': name, 'terrain_costs': terrain_costs(x1)}
    r = DISC.row(base, room)
    if not r['chp']: raise ValueError(f'{BANK_NAMES[room]} row {base} is not a battle')
    _, x1 = DISC.file(r['x1'], room)
    return {'tag': BANK_TAG[room], 'battle_id': r['chp'], 'tables': battle_info_tables(x1), 'x1': DISC.room_name(base, room),
            'terrain_costs': terrain_costs(x1)}


def battle_info_tables(x1, disc=None):
    """the placement tables of a battle file (battle_info); disc: an original disc's own layout (S1: 72-slot tables)"""
    R = original.layout(disc)['regions'] if disc else 0xA9A
    tabs = []
    for t, off in (original.disc_tables(disc, x1) if disc else build_scenes.battle_tables(x1)):
        n = struct.unpack_from('>h', x1, off)[0]; slots = []
        for i in range(n):
            so = off + 0x0A + 0x34 * i
            m, x, y = struct.unpack_from('>hhh', x1, so)
            slots.append({'slot': i, 'id': m, 'x': x, 'y': y, 'group': x1[so + 13] & 0x7F, 'side': x1[so + 17],
                          'facing': x1[so + 16] >> 5, 'flags': struct.unpack_from('>H', x1, so + 48)[0],
                          # held item (+6; X002 gives it, unit +0x4A) and +8 (unit +0x4C: 1 = dropped when it falls,
                          # as S3's barrels and the slots it adds), the guest's character id (+12) for 0x5B / -3 slots
                          'item': struct.unpack_from('>h', x1, so + 6)[0], 'drop': struct.unpack_from('>h', x1, so + 8)[0],
                          'char': x1[so + 12],
                          # AI (docs/BATTLE_TABLES.md "AI orders"): mode, orders [target, p1, p2] for modes 0-3,
                          # triggers [region byte, flags, param, mode], boss bit
                          'ai': {'mode': x1[so + 15] & 15, 'orders': [list(x1[so + 35 + 3 * k: so + 38 + 3 * k]) for k in range(4)],
                                 'triggers': [list(x1[so + 19 + 4 * k: so + 23 + 4 * k]) for k in range(4)],
                                 'boss': bool(x1[so + 16] & 0x10), 'unit50': struct.unpack_from('>h', x1, so + 50)[0]}})
        nreg, npt, npath = struct.unpack_from('>hhh', x1, off + 2)
        regions = [[list(struct.unpack_from('>8h', x1, off + R + 18 * k + 2)), x1[off + R + 18 * k]] for k in range(min(nreg, 16))]
        points = [list(struct.unpack_from('>hh', x1, off + R + 0x120 + 4 * k)) for k in range(min(npt, 32))]
        paths = []
        for k in range(min(npath, 32)):
            q = off + R + 0x1A0 + 22 * k; c = min(4, max(0, struct.unpack_from('>h', x1, q + 4)[0]))
            paths.append([list(struct.unpack_from('>hh', x1, q + 6 + 4 * j)) for j in range(c)])
        tabs.append({'table': t, 'slots': slots, 'regions': regions, 'points': points, 'paths': paths})
    return tabs


def terrain_costs(x1):
    """the battle's movement table (header slot 37 reads it, docs/ENGINE_NOTES.md "Chests, barrels and map
    painting"): 14 movement types (unit +0x51) x 16 terrain bytes, low nibble x 32 = cost (2 = one move point),
    high nibble land effect (1 = 15 %, 2 = 30 %), 0xFF impassable; the first table literal of slot 37's code
    (X1BTL301: 0x06063B10). None for a battle without slot 37 (S1's keep theirs in X012)"""
    if len(x1) < 37 * 12 + 12 or x1[37 * 12:37 * 12 + 4] != bytes.fromhex('d001402b'): return None
    f = struct.unpack_from('>I', x1, 37 * 12 + 8)[0] - B
    for k in range(64):
        if not 0 <= f + 2 * k < len(x1) - 1: break
        w = struct.unpack_from('>H', x1, f + 2 * k)[0]
        if w >> 12 == 0xD:                      # mov.l @(disp, pc), Rn
            a = ((B + f + 2 * k + 4) & ~3) + (w & 0xFF) * 4 - B
            if 0 <= a <= len(x1) - 4:
                v = struct.unpack_from('>I', x1, a)[0] - B
                if 0 <= v and v + 224 <= len(x1): return [list(x1[v + 16 * t:v + 16 * t + 16]) for t in range(14)]
    return None


def template_info(row, bank):
    """a game scene to read as a template (the editor's "Game scenes"): its files, exits and an outline of its
    events (tools/scenes/outline.py) as screenplay comments, its dialogue lines as text"""
    import outline
    r = DISC.row(row, bank)
    x1n, x1 = DISC.file(r['x1'], bank); x5n, x5d = DISC.file(r['x5'], bank)
    x5 = x5lib.X5(x5d, x5n)
    x1n = DISC.room_name(row, bank) or x1n                # a ported scene by its own scenario's file name
    def clean(codes):
        t = x5lib.codes_to_text(codes)
        return re.sub(r'\{0002\}|\{0005\}', '', t.replace('{0003}\n', ' / ').replace('{0003}', ' / ')).replace('\n', ' / ').strip(' /')
    strings = [clean(s) for s in x5.strings]
    names = {v: k.title() for k, v in DISC.names(r['x5'], bank).items()}
    base = DISC.base(row, bank)
    labels = {a['id']: a['label'] for a in base['actors']}
    def who(a):
        if a == -1: return 'Narrator'
        # 61 and up: the room's people, until a cutscene places its own (the Read tab names them by actor_tables)
        if a is not None and a > 60: return f'actor {a}'
        return names.get(a) or labels.get(a) or f'actor {a}'
    battle = bool(r['chp'])
    rl = lambda o: struct.unpack_from('>I', x1, o)[0]
    exits = []
    if len(x1) > 0x1C and B <= rl(0x18) < B + len(x1):
        a, cur = rl(0x18) - B, None
        while a + 4 <= len(x1):
            w = rl(a); a += 4
            if w & 0xFFFFFE00 == 0:
                if w == 0x1FF: break
                cur = w; continue
            if cur == row:
                g = (w >> 15) & 0xFFF
                exits.append({'exit': (w >> 9) & 0x3F, 'scene': w & 0x1FF, 'entry': w >> 27, 'flag': None if g == 0xFFF else g})
    evs = outline.outline(x1, strings, who, battle=battle, bank=bank)
    tag = BANK_TAG.get(bank, f'bank {bank}')
    out = [f'# {tag} scene {row}: {x1n} (text {x5n}), {"a battle (id 0x%X)" % r["chp"] if battle else "a room"}. Read only: a',
           '# template to read. "New scene from this" starts a scene of your own on it.',
           '# The events below are an outline read from the scene\'s code: its engine calls in order, with their',
           '# constant arguments, and its lines as text; branches are not followed (both sides of an if follow',
           '# each other). docs/SCENE_API.md explains the calls.', '#']
    for e in exits:
        out.append(f'# exit {e["exit"]} -> scene {e["scene"]} entry {e["entry"]}' + (f' (while flag 0x{e["flag"]:X})' if e['flag'] is not None else ''))
    def hints(ev):                               # the screenplay's way of doing what the event does
        h, face = [], None
        for l in ev['lines']:
            m = re.match(r'portrait_open_face\((0x[0-9A-F]+|\d+)', l)
            if m: face = m.group(1)
            m = re.match(r'(weapon|item)_shop\((0x[0-9A-F]+|\d+), (0x[0-9A-F]+|\d+)', l)
            if m: h.append(f'[Keeper opens the {m.group(1)} shop {int(m.group(3), 0)}] (the keeper here: {who(int(m.group(2), 0))})')
            if l.startswith('blacksmith('): h.append('[Smith opens the forge' + (f', face {face}' if face else '') + ']')
        m = re.match(r'(examine spot|stepping on cell id|talk to actor) (\d+)', ev['title'])
        if m and not battle:
            k = {'examine spot': 'examine', 'stepping on cell id': 'step', 'talk to actor': 'talk'}[m.group(1)]
            h.append(f'[room event {k} {m.group(2) if k != "talk" else hex(int(m.group(2)))}] (from a scene on this room)')
        return [f'#    -> in a script: {x}' for x in h]
    for ev in evs:
        out += ['#', f'# == {ev["title"]}  ({ev["address"]:08X})'] + [f'#    {l}' for l in ev['lines']] + (['#    (nothing the outline can read)'] if not ev['lines'] else []) + hints(ev)
    # the actor tables the events place (cutscene_start, actors_add: 24-byte records {s16 code (-1 ends), s16 cond,
    # u32 script, fix x, y, z, s16 angle}); a code above 59 becomes actor 61, 62 ... (the Read tab names them)
    tables, places = {}, {}
    for ev in evs:
        for l in ev['lines']:
            m = re.match(r'(?:cutscene_start|actors_add)\((0x[0-9A-F]+)\)', l)
            if not m: continue
            a = int(m.group(1), 16) - B
            codes, pl = [], []
            while 0 <= a <= len(x1) - 24 and len(codes) < 40:
                code, _, _, x, y, z = struct.unpack_from('>hhIiii', x1, a)
                if code == -1: break
                codes.append(code); a += 24
                pl.append({'code': code, 'x': x / 65536 / 32 - 0.5, 'z': z / 65536 / 32 - 0.5})   # cells, as base()
            tables[m.group(1)] = codes; places[m.group(1)] = pl
    # the texts of the messages the outline's events pick (MSG = id, and the next ones: each say takes the next),
    # and of the shops' and the forge's lines: the Town tab shows a person's every line by story state
    want = set()
    for ev in evs:
        for l in ev['lines']:
            m = re.match(r'MSG = 0x([0-9A-F]+)$', l)
            if m: want.update(range(int(m.group(1), 16), int(m.group(1), 16) + 12))
            m = re.match(r'(?:weapon_shop|item_shop)\((.*)\)$', l)
            if m: want.update(int(v, 0) for v in m.group(1).split(', ')[2:4] if re.fullmatch(r'0x[0-9A-F]+|\d+', v))
            m = re.match(r'(?:blacksmith|church_set_msgs)\((0x[0-9A-F]+)', l)
            if m: want.add(int(m.group(1), 16))
    # the talk tables (ENGINE_NOTES "Field scene header"): the header's (slot 1) and each one an event switches to
    # (set_talk; inns, bars and HQs keep one per story stage). 12-byte rows {u32 key, u16 condition, u16 0, u32 action}
    # to key 0xFFFF0000; an actor key (< 0x10000) gives a message id (a townsperson's line) or a handler. The first row
    # whose condition holds is taken (X008 0x060563E4: -1 always, 0x1000 | f while flag f is set, f while it's clear)
    talk, seen_t = [], set()
    def talk_table(a, source):
        if a in seen_t or not (B <= a < B + len(x1)): return
        seen_t.add(a)
        rows, start = [], a
        while a - B + 12 <= len(x1) and len(rows) < 300:
            key, cond, act = struct.unpack_from('>IH2xI', x1, a - B)
            if key == 0xFFFF0000: break
            a += 12
            if key >= 0x10000: continue
            row = {'actor': key, 'cond': cond}
            if 0x100 <= act <= 0xFFFF: row['msg'] = act; want.add(act)
            elif B <= act < B + len(x1): row['handler'] = f'{act:08X}'
            else: continue
            rows.append(row)
        talk.append({'addr': f'0x{start:08X}', 'source': source, 'rows': rows})
    if len(x1) > 0x10 and not battle: talk_table(rl(0x0C), 'header')
    for ev in evs:
        for l in ev['lines']:
            m = re.match(r'set_talk\((0x[0-9A-F]+)\)', l)
            if m: talk_table(int(m.group(1), 16), 'set_talk')
    messages = {str(i): strings[i] for i in sorted(want) if 0 <= i < len(strings)}
    return {'row': row, 'bank': bank, 'x1': x1n, 'x5': x5n, 'battle': battle, 'script': '\n'.join(out) + '\n',
            'exits': exits, 'events': len(evs), 'location': r['location'], 'actor_tables': tables,
            'actor_places': places, 'talk_tables': talk, 'messages': messages, 'npc': npc_info(bank)}


def npc_sprite_png(bank, row, code):
    """the first frame of sprite `code` in a room's own sheet (row CHR: entries of 0x18 bytes, tools/port/chpset.py) as
    a cached PNG (WORK/editor_cache/npcsprites), or None. Codes from 0xC8 up are each sheet's own, so it is the room's
    sheet that counts"""
    fid = DISC.row(row, bank).get('chr')
    if not fid: return None
    path = os.path.join(cache_dir('npcsprites'), f'b{bank}_s{fid}_{code:X}.png')
    if os.path.exists(path): return path
    import chpset
    try:
        sheet = DISC.file(fid, bank)[1]
        e = next((x for x in chpset.entries(sheet) if x['id'] == code), None)
        offs = chpset.offsets(sheet, e['ft']) if e else []
        if not offs: return None
        px, _ = chpset.decode(sheet, offs[0])
        w, h = e['w'], e['h']
        if not (0 < w <= 256 and 0 < h <= 256) or len(px) < w * h: return None
        from PIL import Image
        im = Image.new('RGBA', (w, h))
        im.putdata([(0, 0, 0, 0) if v == 0 else ((v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3, 255) for v in px[:w * h]])
        im.save(path)
        return path
    except Exception:
        return None


def music_list():
    """[{id, label}] from docs/MUSIC_IDS.csv (your title, else notes, else the scene rows that use it)"""
    import csv
    out = []
    for r in csv.DictReader(open(os.path.join(ROOT, 'docs', 'MUSIC_IDS.csv'), encoding='utf-8')):
        try: i = int(r['id'], 0)
        except ValueError: continue
        what = r.get('your title') or r.get('notes') or r.get('used by scene rows') or r.get('source (file #song)', '')
        out.append({'id': i, 'kind': r.get('kind', ''), 'label': f'0x{i:02X} {what}'[:90]})
    return out


CAMPAIGN_JSON = os.path.join(ROOT, 'patches', 'sf3x', 'campaign.json')
_CAMPAIGN = {}


def campaign_map(refresh=False):
    """tools/editor/campaign.py survey (cached: it reads every scene file of every bank)"""
    import campaign
    key = os.path.getmtime(CAMPAIGN_JSON), tuple((s['name'], s['scene'], s['base'], s['bank']) for s in list_scenes())
    if refresh or _CAMPAIGN.get('key') != key:
        def gotos(name):                         # a compiled scene's go-to directions
            try:
                sc = read_scene(name)
                if not sc['script']: return []
                pj = parse(name, sc['config'], sc['script'])
                out = []
                def walk(steps):
                    for st in steps:
                        if st['op'] == 'goto': out.append((st['scene'], st['entry']))
                        for k in ('then', 'else', 'yes', 'no', 'steps'):
                            if k in st: walk(st[k])
                for e in pj['events']: walk(e['body'])
                return out
            except Exception:
                return []
        _CAMPAIGN['data'] = campaign.survey(DISC, x5lib, list_scenes(), json.load(open(CAMPAIGN_JSON, encoding='utf-8')), gotos)
        try:                                     # compiled scenes' story flags: what they test and set, and who sets them
            import flagindex
            per, setters = {}, {}
            for e in flagindex.report()['flags']:
                for u in e['uses']:
                    w = u.get('where', '')
                    kind = 'tests' if w.startswith('tests') else 'sets' if w.startswith(('sets', 'clears')) else 'counter' if w.startswith('counter') else None
                    if not kind: continue
                    d = per.setdefault(u['scene'], {}).setdefault(e['flag'], {'flag': e['flag'], 'name': e.get('name') or '', 'tests': False, 'sets': False, 'counter': False})
                    d[kind] = True
                    if kind == 'sets': setters.setdefault((e['bank'], e['flag']), set()).add(u['scene'])
            for bk in _CAMPAIGN['data']['banks']:
                for nd in bk['nodes']:
                    fl = per.get(nd.get('scene_folder'))
                    if not fl: continue
                    nd['flags'] = [dict(d, set_by=sorted(setters.get((bk['bank'], f), set()) - {nd['scene_folder']}))
                                   for f, d in sorted(fl.items()) if not d['counter']]
        except Exception as ex:
            print('campaign flags:', ex)
        _CAMPAIGN['key'] = key
    return _CAMPAIGN['data']


BRIDGE_TEMPLATE = """# {name}: a bridging scene on the way from {frm} to {to} ({bank} bank). It plays once, when the
# game first makes that move (campaign.json detour{cond}), in {room}, then carries on to where the move went.

on enter:
  [fade in]
  Leader: ...
  [fade out]
  [go to scene {to_scene} entry {to_entry}]
"""


def new_bridge(b):
    """a compiled scene on the move from -> to of a bank, reached through a campaign.json detour"""
    import campaign
    name, bank = b['name'], int(b['bank'])
    frm, to, entry = int(b['from']), int(b['to']), int(b['entry'])
    room = int(b.get('room', to))
    if os.path.exists(scene_dir(name)): raise ValueError(f'{name} already exists')
    info = DISC.base(room, bank)
    if not info['field']: raise ValueError(f'row {room} ({info["x1"]}) is not a room the scene can start from')
    arrive = entry if any(e['id'] == entry for e in info['entries']) else (info['entries'][0]['id'] if info['entries'] else 0)
    sc = new_scene(name, room, bank)
    cfg = sc['config']
    flag = b.get('flag') or None
    names = {n['id']: (n['place'] or n['name']) for bk in campaign_map()['banks'] if bk['bank'] == bank for n in bk['nodes']}
    cfg['note'] = (f'(editor) bridging scene on {BANK_NAMES[bank]} {names.get(frm, frm)} ({frm}) -> {names.get(to, to)} ({to}) '
                   f'entry {entry}, on row {room} ({info["x1"]}); campaign.json detour' + (f' while flag {flag} is set' if flag else ''))
    script = BRIDGE_TEMPLATE.format(name=name, frm=names.get(frm, frm), to=names.get(to, to), bank=BANK_NAMES[bank],
                                    cond=f' while flag {flag} is set' if flag else '', room=info['x1'],
                                    to_scene=to, to_entry=entry)
    write_scene(name, cfg, script)
    campaign.add_detour(CAMPAIGN_JSON, bank, frm, to, int(cfg['scene']), arrive, flag,
                        f'Detour (scene editor): {names.get(frm, frm)} -> {names.get(to, to)} plays scenes/{name} '
                        f'({BANK_NAMES[bank]} scene {cfg["scene"]}) once, which then goes on to scene {to} entry {entry}',
                        test=bool(cfg.get('test')))
    return read_scene(name)


EMPTY_ROOM = 79                                   # S3's X1A_RM02: no start event, people, talk entries or doors


def new_on_map(name, key):
    """a Scenario 3 scene on any map: S3's empty room with the map in its row (scene.json row "mpd"), one
    arrival point in the middle of the map's drawn part (scene.json "entries"), no doors yet ("links")"""
    m = MAPS.get(key)
    if not m: raise ValueError(f'{key}: no such map')
    r = MAPS.render(key)
    if not r.get('available'): raise ValueError(f'{key}: {r.get("reason")}')
    MAPS.thumb(key)
    g = r['grids']
    # the arrival point: the walkable cell nearest the middle of the map's ground (terrain types other than
    # 0 no entry, 1 air, 10 can't stay), at its height
    t = g.get('terrain') or []
    walk = [(x, z) for z in range(len(t)) for x in range(len(t[z])) if t[z][x] not in (0, 1, 10)]
    if walk:
        mx, mz = sum(x for x, _ in walk) / len(walk), sum(z for _, z in walk) / len(walk)
        cx, cz = min(walk, key=lambda p_: (p_[0] - mx) ** 2 + (p_[1] - mz) ** 2)
    else:
        cx = cz = 32
    hgt = 0
    try: hgt = int(g['height'][cz][cx])
    except Exception: pass
    sc = new_scene(name, EMPTY_ROOM, 0)
    cfg = sc['config']
    place = next((rw.get('place') for rw in MAPS.listing() if rw['key'] == key for rw in rw['rows'] if rw.get('place')), '')
    cfg['note'] = f'(editor) a new scene on the map {m["name"]} ({m["tag"]} disc{", " + place if place else ""}), on S3\'s empty room X1A_RM02.'
    cfg['row'] = {'mpd': f'{m["tag"]}:{m["name"]}'}     # by name: stable when ports are rebuilt
    cfg['entries'] = [{'id': 1, 'x': cx * 32 + 16, 'y': hgt, 'z': cz * 32 + 16, 'angle': '0x8000'}]
    cfg['links'] = []
    write_scene(name, cfg, TEMPLATE.format(name=name, base=EMPTY_ROOM, x1='X1A_RM02.BIN on ' + m['name']))
    return read_scene(name)


def delete_scene(name):
    """move a scene folder to WORK/editor_cache/trash (not deleted) and drop the detours that go to it"""
    import campaign
    sc = read_scene(name)
    cfg = sc['config']
    n = campaign.remove_detours(CAMPAIGN_JSON, int(str(cfg.get('bank', 0)), 0), int(str(cfg.get('scene', -1)), 0))
    dest = os.path.join(cache_dir('trash'), f'{name}-{time.strftime("%Y%m%d-%H%M%S")}')
    shutil.move(scene_dir(name), dest)
    return {'ok': True, 'trash': dest, 'detours': n}


def parse(name, cfg, script):
    base, bank = cfg.get('base'), room_bank(cfg)
    chars = DISC.names(DISC.row(int(base), bank)['x5'], bank) if base is not None else {}
    sprites = {}
    for a in cfg.get('actors', []):
        try: sprites[a['name']] = int(str(a.get('sprite', '0')), 0)
        except ValueError: sprites[a['name']] = None
    import flagindex
    items = {e['name'].lower(): e['id'] for e in item_list()} if screenplay.needs_items(script) else None
    sc = screenplay.parse(script or '', sprites, chars, names=flagindex.names_for(int(str(cfg.get('bank', 0)), 0)), items=items)
    j = screenplay.to_json(sc)
    try:
        msgs, src = screenplay.c_source(sc)
        j['c'], j['messages'] = src, [{'label': l, 'lines': t} for l, t in msgs if not isinstance(t, dict)]   # not the shop lines
    except Exception as ex:
        j['c'], j['messages'] = f'/* {ex} */', []
    j['characters'] = {k: v for k, v in sorted(chars.items(), key=lambda kv: kv[1])}
    try:                                         # the base room's own events ([room event ...]: build_scenes.room_events)
        _, bx1 = DISC.file(DISC.row(int(str(base), 0), bank)['x1'], bank)
        j['room_events'] = [{'kind': k, 'id': i, 'says': (re.search(r'say_lines\(\d+, (0x[0-9A-F]+)', c) or [None, None])[1]}
                            for (k, i), c in sorted(build_scenes.room_events(bx1).items())]
    except Exception:
        j['room_events'] = []
    return j


def check_build(name):
    """compile the scene alone (build_scenes.py --only): compiler errors, sizes"""
    out = cache_dir('check', name)
    ports = [x for d in PORT_DIRS.values() for x in ('--port', os.path.join(WORK, 'port', d, 'scenes.json'))
             if os.path.exists(os.path.join(WORK, 'port', d, 'scenes.json'))]
    r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'scenes', 'build_scenes.py'), out,
                        '--only', name] + ports, capture_output=True, text=True, cwd=ROOT)
    return {'ok': r.returncode == 0, 'output': (r.stdout + r.stderr).strip()}


# ---------------------------------------------------------------------------------------------------
# run in game: rebuild the test image, play the scene headlessly, stream frames

class Preview:
    def __init__(self):
        self.lock = threading.Lock()
        self.thread = None
        self.status, self.log, self.frame, self.seq = 'idle', [], None, 0
        self.units = []                           # a battle's units on the field, every 60 frames (field_units)
        self.cmd, self.speed, self.auto = [], 2, True
        self.watch, self.watched = {}, {}         # the page's flags and counters, sampled while the game runs
        self.stop_req = False

    def state(self):
        return {'status': self.status, 'log': self.log[-40:], 'seq': self.seq, 'speed': self.speed, 'auto': self.auto,
                'watched': self.watched}

    def say(self, m):
        self.log.append(m)

    def start(self, name, entry, rebuild, setup=None, watch=None, orig=None):
        """orig (original discs, tools/editor/original.py): {'image': PREFIX, 'state': a state of that disc, 'row'}:
        that image as it is (no build, no SF3X state upgrade), the row asked for from the state"""
        if self.thread and self.thread.is_alive():
            self.stop_req = True; self.thread.join(5)
        self.stop_req, self.log, self.status = False, [], 'starting'
        self.watch, self.watched = watch or {}, {}
        self.thread = threading.Thread(target=self.run, args=(name, entry, rebuild, setup, orig), daemon=True)
        self.thread.start()

    # the story flags (flag f: bit f & 7 of byte f >> 3) and X002's other data from the game state (S3 and the unified build 0x06030C50; the Premium Disc's X002 has it 0x920
    # lower, 0x06030330, with everything after it): the flags, the characters' and the monsters' records
    @staticmethod
    def flags_at(gs): return gs + 0x350
    @staticmethod
    def record_at(gs, u): return gs + (0x2F90 if u < 0x80 else -0x51B0) + 0xB0 * u

    def apply_setup(self, h, gs, setup):
        """the page's assume box before the warp: flags, counters, force and reserve membership (the character's
        nibble at flags 4 x id: bits 0-2 the force, bit 3 the reserve), items carried (record +0x30 bag)"""
        FLAGS = self.flags_at(gs)
        def bit(f, on):
            a = FLAGS + (f >> 3); b = h.read(a, 1)[0]; m = 1 << (f & 7)
            h.write(a, bytes([b | m if on else b & ~m & 0xFF]))
        def nib(c, fn):
            a, sh = FLAGS + (4 * c >> 3), 4 * c & 7
            b = h.read(a, 1)[0]; n = fn(b >> sh & 15) & 15
            h.write(a, bytes([b & ~(15 << sh) & 0xFF | n << sh]))
        leader, force = h.read(gs + 0x100, 1)[0], h.read(gs + 0x102, 1)[0] & 7 or 3
        who = lambda w: leader if str(w).upper() == 'LEADER' else int(str(w), 0)
        done = []
        for f, on in (setup.get('flags') or {}).items(): bit(int(f), on); done.append(f'flag 0x{int(f):X} {"set" if on else "clear"}')
        for f, v in (setup.get('counters') or {}).items():
            h.write(FLAGS + (int(f) >> 3), bytes([int(v) & 0xFF])); done.append(f'counter 0x{int(f):X} = {int(v) & 0xFF}')
        for w, on in (setup.get('force') or {}).items():
            c = who(w)
            if 0 <= c < 60: nib(c, lambda n: (n & 8 | force) if on else 0); done.append(f'{c} {"in" if on else "out of"} the force')
        for w, on in (setup.get('reserve') or {}).items():
            c = who(w)
            if 0 <= c < 60: nib(c, lambda n: (n | 8 | (n & 7 or force)) if on else n & 7); done.append(f'{c} {"in" if on else "not in"} the reserve')
        for key, on in (setup.get('items') or {}).items():
            w, it = key.rsplit(':', 1); c, it = who(w), int(it, 0)
            if not 0 <= c < 60: continue
            r = self.record_at(gs, c)
            bag = [h.r16(r + 0x30 + 2 * i) for i in range(4)]
            has = any(x & 0x1FF == it for x in bag) or any(h.r16(r + o) & 0x1FF == it for o in (0x2C, 0x2E))
            if on and not has and 0 in bag: h.write(r + 0x30 + 2 * bag.index(0), struct.pack('>H', it))
            if not on:
                left = [x for x in bag if x & 0x1FF != it]
                h.write(r + 0x30, b''.join(struct.pack('>H', x) for x in left + [0] * (4 - len(left))))
            done.append(f'{c} {"has" if on else "has no"} item 0x{it:X}')
        party = [who(w) for w in setup.get('party') or []]
        party = [c for c in dict.fromkeys(party) if 0 <= c < 60]
        if party:                                # the chosen force: these in the active force (12 at most in the
            for c in range(60):                  # battle party, the rest in its reserve), the force's others out
                k = party.index(c) if c in party else -1
                nib(c, lambda n: (force | (8 if k >= 12 else 0)) if k >= 0 else (0 if n & 7 == force else n))
            done.append('the force: ' + ', '.join(map(str, party)))
        if done: self.say('assumed: ' + ', '.join(done))

    def run(self, name, entry, rebuild, setup=None, orig=None):
        try:
            if orig: return self.run_orig(orig, entry, setup)
            cfg = read_scene(name)['config']
            scene = int(cfg['scene'])
            img = os.path.join(WORK, 'images', 'editor')
            if rebuild or not os.path.exists(img + '.cue'):
                self.status = 'building'
                # quick: compile the scenes, and when the scene table is as the image's, patch the scene
                # files into the image in place (seconds); else the whole image (scenes, sf3x, image)
                full = not os.path.exists(img + '.cue') or not os.path.exists(self.SNAP)
                if not full:
                    self.say('compiling the scenes ...')
                    if not self.build_steps(img, 'scenes'): return
                    full = self.snapshot() != json.load(open(self.SNAP, encoding='utf-8'))
                    if full: self.say('the scene table changed: the whole image is rebuilt')
                    else:
                        mod = os.path.join(WORK, 'scenes', 'mod')
                        files = {f.upper(): open(os.path.join(mod, f), 'rb').read() for f in os.listdir(mod)
                                 if not f.upper().endswith('.DFR')}    # scene files, their own maps, sprites
                                                                       # (.DFR: edits of game files, not files)
                        import quick_patch
                        if quick_patch.quick_patch(img + '.cue', files, log=self.say): self.say('image patched in place')
                        else: full = True; self.say('rebuilding the whole image ...')
                if full:
                    self.say('building the test image (scenes, sf3x, image; about 2.5 minutes) ...')
                    if not self.build_steps(img, 'scenes,sf3x,image'): return
                    json.dump(self.snapshot(), open(self.SNAP, 'w', encoding='utf-8'))
            self.status = 'booting'
            self.say(f'playing scene {scene} entry {entry} ...')
            from libretro_host import Host
            from state_patch import load_blob, upgrade
            state = os.path.join(WORK, 'states', 'GS-9203_V1.001 b10.state4')
            blob = upgrade(load_blob(state), os.path.join(WORK, 'build', 'sf3x'), debug=True,
                           image=img + ' (Track 1).bin', verbose=False)
            h = Host(); h.load_game(img + '.cue'); h.load_state(blob); h.run(2)
            gs = h.r32(0x0602A054)
            def go(sc, en):
                h.write(gs + 0x10, struct.pack('>HH', sc, en)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
            bank = int(str(cfg.get('bank', 0)), 0)
            if bank:                             # into the bank first: its test portal (campaign.json), then a warp
                ports = json.load(open(os.path.join(ROOT, 'patches', 'sf3x', 'campaign.json'), encoding='utf-8'))['portals']
                cands = [i for i, pt in enumerate(ports) if pt.get('test') and pt['bank'] == bank and not pt.get('new_game')]
                cands.sort(key=lambda i: 'quiet' not in ports[i].get('note', ''))   # a room without a start event
                if not cands: raise ValueError(f'campaign.json has no test portal into bank {bank}')
                self.say(f'into the {bank_name(bank)} bank through test portal 0x{0x1C0 + cands[0]:X} ...')
                go(0x1C0 + cands[0], 0); h.run(900)
            self.play(h, gs, go, scene, entry, setup)
        except Exception:
            self.status = 'error'
            self.say(traceback.format_exc())

    def run_orig(self, orig, entry, setup):
        """an original disc's image as it is, from a state of that disc: the row asked for, then play"""
        try:
            from libretro_host import Host
            from state_patch import load_blob
            self.status = 'booting'
            self.say(f'playing row {orig["row"]} of {os.path.basename(orig["image"])} from {os.path.basename(orig["state"])} ...')
            blob = load_blob(orig['state'])
            t1 = orig['image'] + ' (Track 1).bin'
            if os.path.exists(t1):          # a rebuilt image (files moved): GFS's cached directory re-pointed at it
                import state_patch
                blob = state_patch.patch(blob, state_patch.gfs_dir_writes(blob, t1)[1])
            h = Host(); h.load_game(orig['image'] + '.cue'); h.load_state(blob); h.run(2)
            disc = orig.get('disc', 'S3')
            for row, data in (orig.get('rows') or {}).items():      # new battles' rows: X002 is in RAM since boot
                h.write(h.r32(original.TABLE_PTR[disc]) + 16 * int(row), data)
            gs, fp = h.r32(original.gs_ptr(disc)), original.field_ptr(disc)
            if disc in original.SWITCH:     # (PD, S1) the game's own next scene change made the row's
                if setup: self.apply_setup(h, gs, setup)
                if not original.enter_switch(h, disc, int(orig['row']), entry or 1): self.say(f'the {disc} did not change scenes')
                return self.play(h, gs, None, int(orig['row']), entry, None, fp)
            def go(sc, en):
                h.write(gs + 0x10, struct.pack('>HH', sc, en)); h.write(h.r32(fp) + 4, struct.pack('>I', 999))
            self.play(h, gs, go, int(orig['row']), entry, setup, fp)
        except Exception:
            self.status = 'error'
            self.say(traceback.format_exc())

    def play(self, h, gs, go, scene, entry, setup, field=0x0602A06C):
        """the page's assume box, the scene asked for until the field loop takes it (go None: the caller took the
        game there), then the game until stopped"""
        if setup: self.apply_setup(h, gs, setup)
        req = lambda: h.r32(h.r32(field) + 4)
        for tries in range(6 if go else 0):  # the field loop takes the request when no event holds it
            go(scene, entry)
            for _ in range(300):
                h.run(2)
                if req() != 999: break
            if req() != 999: break
            h.hold('B', 4, 4)                # an event is running: tap through it and ask again
        else:
            if go: self.say('the warp was not taken (an event kept the room busy)')
        self.status = 'running'
        f, last_cap, tap = 0, 0.0, 0
        while not self.stop_req:
            t0 = time.time()
            with self.lock:
                cmds, self.cmd = self.cmd, []
            for c in cmds:                          # buttons from the page
                h.hold(c, 4, 4); f += 8
            if self.auto and f % 40 == 0:           # auto-advance messages during cutscenes
                if h.read(self.flags_at(gs) + (0x116 >> 3), 1)[0] >> (0x116 & 7) & 1:   # flag 0x116: in a cutscene
                    h.hold('B', 4, 4); f += 8
            h.run(1); f += 1
            if self.watch and f % 15 == 0:         # the page's flags (0/1) and counters (a byte), live
                w = {}
                for fid in self.watch.get('flags', []):
                    w[f'flag:{fid}'] = h.read(self.flags_at(gs) + (int(fid) >> 3), 1)[0] >> (int(fid) & 7) & 1
                for fid in self.watch.get('counters', []):
                    w[f'counter:{fid}'] = h.read(self.flags_at(gs) + (int(fid) >> 3), 1)[0]
                self.watched = w
            if f % 60 == 0: self.units = self.field_units(h, gs)
            now = time.time()
            if now - last_cap > 1 / 20 and h.frame:  # ~20 frames a second to the page
                self.frame = self.encode(h); self.seq += 1; last_cap = now
            if self.speed < 99:                     # real-time multiple (60 fps x speed)
                dt = 1 / (60 * self.speed) - (time.time() - t0)
                if dt > 0: time.sleep(dt)
            if f % 600 == 0: self.say(f'frame {f}: scene {h.r16(gs + 0x10)} entry {h.r16(gs + 0x12)}')
        self.status = 'stopped'
        h.close()

    @classmethod
    def field_units(cls, h, gs):
        """the battle's units on the field (record +0x99 set): characters 0-59 at 0x06033BE0 + 0xB0 id, monsters
        0x80-0xBB at 0x0602BAA0 + 0xB0 id on S3 (record_at: from the game state; docs/ENGINE_NOTES.md "Unit records"); the cell as bytes +0x7C / +0x7E (X012
        0x06074CD0 writes the slot's x, y there), angle +0x80 (the slot's facing n as n x 0x2000), table +0x98, side
        +0x97, HP +0x82"""
        out = []
        for u in list(range(60)) + list(range(0x80, 0xBC)):
            r = cls.record_at(gs, u)
            d = h.read(r + 0x7C, 0x20)
            if not d[0x99 - 0x7C]: continue
            out.append({'unit': u, 'x': d[0], 'y': d[2],
                        'angle': struct.unpack_from('>H', d, 4)[0], 'side': d[0x97 - 0x7C], 'table': d[0x98 - 0x7C],
                        'hp': struct.unpack_from('>h', d, 6)[0]})
        return out

    SNAP = property(lambda self: os.path.join(cache_dir(), 'editor_image_scenes.json'))

    def snapshot(self):
        """what the image's SF3X build took from the compiled scenes: the rows and the DFR edits"""
        out = os.path.join(WORK, 'scenes')
        mod = os.path.join(out, 'mod')
        dfr = {f: open(os.path.join(mod, f), encoding='utf-8').read() for f in sorted(os.listdir(mod)) if f.upper().endswith('.DFR')}
        return {'rows': json.load(open(os.path.join(out, 'scenes.json'), encoding='utf-8')), 'dfr': dfr,
                'campaign': open(CAMPAIGN_JSON, encoding='utf-8').read()}

    def build_steps(self, img, steps):
        """tools/build_unified.py with these steps; its output to the log. False when it failed or stopped"""
        cmd = [sys.executable, '-I', os.path.join(ROOT, 'tools', 'build_unified.py'), WORK, img, '--test-roster',
               '--debug-patch', os.path.join(WIZARD, 'Patches', 'Enable Debug Mode', 'GS-9203'), '--steps', steps]
        p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, cwd=ROOT,
                             encoding='utf-8', errors='replace')
        for line in p.stdout:
            line = line.rstrip()
            if line: self.say(line[:300])
            if self.stop_req: p.kill(); self.status = 'stopped'; return False
        if p.wait():
            self.status = 'build failed'; return False
        return True

    def encode(self, h):
        from PIL import Image
        data, w, hh, pitch = h.frame
        if h.pixfmt == 1:
            im = Image.frombuffer('RGB', (w, hh), data, 'raw', 'BGRX', pitch, 1)
        else:
            im = Image.frombuffer('RGB', (w, hh), data, 'raw', 'BGR;16' if h.pixfmt == 2 else 'BGR;15', pitch, 1)
        b = io.BytesIO(); im.save(b, 'JPEG', quality=85)
        return b.getvalue()


PREVIEW = Preview()


# ---------------------------------------------------------------------------------------------------
# HTTP

TYPES = {'.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8', '.css': 'text/css; charset=utf-8',
         '.png': 'image/png', '.json': 'application/json', '.jpg': 'image/jpeg', '.svg': 'image/svg+xml', '.wav': 'audio/wav'}

# the audio editor (/audio, tools/editor/audio_api.py): made on first use, with the --work folder
sys.path.insert(0, HERE)
import audio_api
import looks_api
# original discs (/?orig=S3, tools/editor/original.py): each disc's files read once
import original
_ORIG = {}
def orig_source(disc):
    if disc not in _ORIG: _ORIG[disc] = original.Source(disc)
    return _ORIG[disc]
def orig_battles(disc):
    """the disc's battles, then the project's new ones ("new": the new battle's settings)"""
    pj, src = original.load(disc), orig_source(disc)
    names = src.place_names()
    by_file = {}
    for b in src.battles(): by_file.setdefault(b['x1'], []).append(b['row'])
    out = [dict(b, key=str(b['row']), edited=str(b['row']) in pj['battles'], place=names.get(b['row'], ''),
                shared=[r for r in by_file[b['x1']] if r != b['row']]) for b in src.battles()]
    for key, nb in sorted(pj.get('new', {}).items(), key=lambda kv: original.split_key(kv[0])):
        row, entry = original.split_key(key)
        out.append({'row': row, 'key': key, 'entry': entry, 'x1': src.file(nb['base'])[0], 'battle_id': nb['battle_id'],
                    'new': nb, 'edited': key in pj['battles'], 'place': names.get(nb['from']['scene'], '')})
    return out
def orig_new_info(disc, base):
    """what a new battle like row `base` can take (the Premium Disc's): free rows, rows that hold battles of this base
    already (another can share one: its map and sprite sheet), ids, the scenes to lead in from, the base's hooks, the
    memory its file leaves"""
    if disc not in original.NEW_DISCS: raise ValueError(f'new battles are made on the Premium Disc only; {disc}\'s own battles are edited')
    src, pj = orig_source(disc), original.load(disc)
    names = src.place_names()
    scenes = [{'row': n, 'file': src.file(n)[0], 'place': names.get(n, ''), 'way_in': original.way_in(disc, n)}
              for n in range(src.src.nrows()) if n not in original.FREE_ROWS.get(disc, ()) and src.file(n)[0]]
    into = next(({'scene': s['row'], 'exit': w[0]} for s in scenes for w in src.words(s['row'])
                 if w[1] == base and s['row'] != base), None)        # the way into the base battle: the default
    fronts = len([t for t, _ in original.battle_tables(src.file(base)[1]) if 1 <= t <= 4])
    share = []
    for key, nb in pj.get('new', {}).items():
        row, entry = original.split_key(key)
        if entry != 1 or nb['base'] != base: continue
        try: f = original.fit(disc, src, key)
        except ValueError as e: f = {'memory': {'free': None}, 'problems': [str(e)]}
        share.append({'row': row, 'battles': len(original.row_battles(pj, row)), 'free': f['memory']['free'],
                      'battle': f['memory'].get('battle'), 'problems': f['problems'][:1]})
    x1 = src.file(base)[1]
    low = max(original.data_top(x1), original.SCENE_BASE + len(x1))
    ids = original.free_ids(disc, pj)
    cols = original.new_row(src, base, {'base': base, 'battle_id': ids[0] if ids else src.src.row(base)['chp'], 'keep': []})[0]
    sp = {k: v for k, v in original.sprite_report(src, disc, cols['chr'], cols['unknown'], x1, x1).items() if k != 'monsters'}
    per = sum(0x0A + 0x34 * struct.unpack_from('>h', x1, off)[0] for _, off in original.disc_tables(disc, x1)) + 0x40
    return {'into': into, 'fronts': fronts,
            'free': [{'row': r, 'file': src.file(r)[0], 'place': names.get(r, '')} for r in original.free_rows(disc, pj)],
            'share': share, 'room': original.SCENE_END - low - original.VAR_MARGIN, 'battle': per, 'sprites': sp,
            'map': src.by.get(cols['mpd'], {}).get('name'), 'ids_all': len(original.IDS[disc]),
            'ids': ids, 'scenes': scenes,
            'hooks': original.hooks_of(src, base), 'story_hooks': list(original.STORY_HOOKS)}
def orig_exits(disc, scene):
    """a scene's warp words, with where each goes"""
    src = orig_source(disc); names = src.place_names()
    return [{'exit': e, 'scene': s, 'entry': en, 'guard': g, 'file': src.file(s)[0] if s < src.src.nrows() else None,
             'place': names.get(s, '')} for e, s, en, g in src.words(scene)]
_AUDIO = []


def audio():
    if not _AUDIO: _AUDIO.append(audio_api.Audio(WORK))
    return _AUDIO[0]


# the spell look viewer (/looks, tools/editor/looks_api.py): made on first use; its emulator process starts with the first clip
_LOOKS = []


def looks():
    if not _LOOKS: _LOOKS.append(looks_api.Looks(WORK))
    return _LOOKS[0]


# the weapon models page (/weapons, tools/editor/weapons_api.py): made on first use
import weapons_api
_WEAPONS = []
def weapons():
    if not _WEAPONS: _WEAPONS.append(weapons_api.Weapons(WORK))
    return _WEAPONS[0]


# the data editor (the editors program's table tabs, tools/editor/data_api.py, docs/DATA_EDITOR.md): made on first use
import data_api
_DATA = []
def data():
    if not _DATA: _DATA.append(data_api.Data(WORK))
    return _DATA[0]


class Handler(BaseHTTPRequestHandler):
    def log_message(self, fmt, *a): pass

    def send(self, code, body, ctype='application/json'):
        if isinstance(body, (dict, list)): body = json.dumps(body).encode()
        elif isinstance(body, str): body = body.encode()
        self.send_response(code)
        self.send_header('Content-Type', ctype); self.send_header('Content-Length', str(len(body)))
        cacheable = self.path.startswith(('/portrait/', '/face/', '/cache/maps/', '/maps/thumb/')) and code == 200
        self.send_header('Cache-Control', 'max-age=86400' if cacheable else 'no-store')
        self.end_headers(); self.wfile.write(body)

    def body(self):
        n = int(self.headers.get('Content-Length') or 0)
        return json.loads(self.rfile.read(n) or b'{}')

    def file(self, path):
        if not os.path.isfile(path): return self.send(404, {'error': 'not found'})
        self.send(200, open(path, 'rb').read(), TYPES.get(os.path.splitext(path)[1], 'application/octet-stream'))

    def local(self, post=False):
        """the request comes from the editor's own pages: Host is this machine (no DNS rebinding); a POST also
        has no other site's Origin and a JSON body (a page elsewhere can't send one without asking first)"""
        port = self.server.server_address[1]
        hosts = {f'{h}:{port}' for h in ('localhost', '127.0.0.1', '[::1]')}
        if self.headers.get('Host', '') not in hosts: return False
        if not post: return True
        o = self.headers.get('Origin')
        if o is not None and o not in {f'http://{h}' for h in hosts}: return False
        return (self.headers.get('Content-Type') or '').split(';')[0].strip().lower() == 'application/json'

    def do_GET(self):
        u = urlparse(self.path); p = u.path; q = parse_qs(u.query)
        if not self.local(): return self.send(403, {'error': 'the editor answers its own pages only (open it as http://localhost)'})
        try:
            if p == '/': return self.file(os.path.join(STATIC, 'index.html'))
            if p in ('/editors', '/editors/'): return self.file(os.path.join(STATIC, 'editors.html'))
            if p == '/campaign': return self.file(os.path.join(STATIC, 'campaign.html'))
            if p == '/maps': return self.file(os.path.join(STATIC, 'maps.html'))
            if p == '/api/maps': return self.send(200, MAPS.listing())
            m = re.fullmatch(r'/maps/thumb/([A-Za-z0-9_]+)\.png', p)
            if m:
                f = MAPS.thumb(m.group(1))
                return self.file(f) if f else self.send(404, {'error': 'no render'})
            m = re.fullmatch(r'/api/maptex/([A-Za-z0-9_]+)', p)
            if m: return self.send(200, MAPS.textures(m.group(1)))
            m = re.fullmatch(r'/api/mapkey/([A-Za-z0-9_]+)', p)
            if m: return self.send(200, MAPS.render(m.group(1)))
            if p == '/api/mapref':                 # a scene's row "mpd" override (file id or 'bankN:row')
                return self.send(200, DISC.map_by_ref(q['ref'][0]))
            if p == '/api/campaign': return self.send(200, campaign_map('refresh' in q))
            if p.startswith('/static/'):
                f = os.path.normpath(os.path.join(STATIC, p[8:]))
                if not f.startswith(STATIC): return self.send(403, {})
                return self.file(f)
            if p.startswith('/cache/'):
                base = os.path.normpath(os.path.join(WORK, 'editor_cache'))
                f = os.path.normpath(os.path.join(base, p[7:]))
                if not f.startswith(base): return self.send(403, {})
                return self.file(f)
            if p == '/api/scenes': return self.send(200, list_scenes())
            if p == '/api/cast': return self.send(200, PORTRAITS.cast())
            if p == '/api/emotes': return self.send(200, emote_list())
            m = re.fullmatch(r'/face/(?:(\d)/)?(\d+)\.png', p)       # /face/<bank>/<n>.png: a bank's numbering
            if m:
                f = PORTRAITS.face_png(int(m.group(2)), int(m.group(1) or 0))
                return self.file(f) if f else self.send(404, {'error': 'no face'})
            m = re.fullmatch(r'/npcsprite/(\d)/(\d+)/([0-9A-Fa-f]+)\.png', p)   # a room person's sprite, its sheet's
            if m:
                f = npc_sprite_png(int(m.group(1)), int(m.group(2)), int(m.group(3), 16))
                return self.file(f) if f else self.send(404, {'error': 'no sprite'})
            m = re.fullmatch(r'/portrait/(\d+)/(\d)\.png', p)
            if m:
                f = PORTRAITS.png(int(m.group(1)), int(m.group(2)))
                return self.file(f) if f else self.send(404, {'error': 'no portrait'})
            if p == '/api/rows': return self.send(200, DISC.rows(int(q.get('bank', ['0'])[0])))
            if p == '/api/banks': return self.send(200, DISC.banks())
            if p == '/monsters': return self.file(os.path.join(STATIC, 'monsters.html'))
            if p == '/api/monsters': return self.send(200, MONSTERS.listing())
            if p == '/api/mixbanks': return self.send(200, {str(b): m for b, m in mixed_banks().items()})
            if p == '/api/portals':                # campaign.json portals: scene number 0x1C0 + k in every bank
                ps = json.load(open(CAMPAIGN_JSON, encoding='utf-8')).get('portals', [])
                return self.send(200, [dict(pt, number=0x1C0 + k) for k, pt in enumerate(ps)])
            m = re.fullmatch(r'/api/mixbank/(\d)/report', p)
            if m: return self.send(200, MONSTERS.bank_report(int(m.group(1))))
            m = re.fullmatch(r'/monster/(S1|S2|S3|PD)/(\d+)_(map|hud|portrait)\.png', p)
            if m:
                f = (MONSTERS.portrait_png(m.group(1), int(m.group(2))) if m.group(3) == 'portrait'
                     else MONSTERS.png(m.group(1), int(m.group(2)), m.group(3)))
                return self.file(f) if f else self.send(404, {'error': 'no picture'})
            m = re.fullmatch(r'/api/battle/(\d)/(\d+)', p)
            if m: return self.send(200, battle_info(int(m.group(2)), int(m.group(1))))
            m = re.fullmatch(r'/api/orig/(\w+)/battles', p)                 # an original disc's battles
            if m: return self.send(200, orig_battles(m.group(1)))
            m = re.fullmatch(r'/api/orig/(\w+)/battle/(\d+(?:\.\d+)?)', p)  # a battle's edits in the disc's project
            if m: return self.send(200, original.load(m.group(1))['battles'].get(original.norm_key(m.group(2)), {}).get('battle', {}))
            m = re.fullmatch(r'/api/orig/(\w+)/map/(\d+(?:\.\d+)?)', p)      # a battle's row's map edits (the painter)
            if m: return self.send(200, original.load_map(m.group(1), m.group(2)))
            m = re.fullmatch(r'/api/orig/(\w+)/battleinfo/(\d+)', p)        # a battle's tables from the disc's own file
            if m: return self.send(200, battle_info(int(m.group(2)), None, (m.group(1), orig_source(m.group(1)))))
            m = re.fullmatch(r'/api/orig/(\w+)/script/(\d+(?:\.\d+)?)', p)  # a new battle's script (its own story)
            if m: return self.send(200, {'script': original.load(m.group(1))['battles'].get(original.norm_key(m.group(2)), {}).get('script', ''),
                                         'events': m.group(1) in original.EVENT_DISCS})
            m = re.fullmatch(r'/api/orig/(\w+)/newinfo/(\d+)', p)           # what a new battle like this row can take
            if m: return self.send(200, orig_new_info(m.group(1), int(m.group(2))))
            m = re.fullmatch(r'/api/orig/(\w+)/exits/(\d+)', p)             # a scene's warps (a new battle's way in)
            if m: return self.send(200, orig_exits(m.group(1), int(m.group(2))))
            if p == '/api/music': return self.send(200, music_list())
            if p == '/api/items': return self.send(200, item_list())
            if p == '/api/search': return self.send(200, search_scenes(q.get('q', [''])[0]))
            if p == '/api/check_all': return self.send(200, project_check())
            if p == '/api/flagindex':                # every story flag the project uses, with names (flagindex.py)
                import flagindex
                return self.send(200, flagindex.report())
            m = re.fullmatch(r'/api/template/(\d)/(\d+)', p)
            if m: return self.send(200, template_info(int(m.group(2)), int(m.group(1))))
            m = re.fullmatch(r'/api/flags/(\d)', p)
            if m: return self.send(200, bank_flags(int(m.group(1))))
            m = re.fullmatch(r'/api/scene/([a-z0-9_]+)', p)
            if m: return self.send(200, read_scene(m.group(1)))
            m = re.fullmatch(r'/api/base/(?:(\d)/)?(\d+)', p)
            if m: return self.send(200, DISC.base(int(m.group(2)), int(m.group(1) or 0)))
            m = re.fullmatch(r'/api/map/(?:(\d)/)?(\d+)', p)
            if m: return self.send(200, DISC.map(int(m.group(2)), int(m.group(1) or 0)) or {'available': False, 'reason': 'no map'})
            if p == '/api/run/state': return self.send(200, PREVIEW.state())
            if p == '/api/run/units': return self.send(200, PREVIEW.units)   # where the battle's units stand, live
            if p == '/api/run/frame':
                if not PREVIEW.frame: return self.send(204, b'', 'image/jpeg')
                return self.send(200, PREVIEW.frame, 'image/jpeg')
            if (p == '/audio' or p.startswith('/api/audio/')) and audio_api.routes_get(self, p, q, audio()): return
            if (p == '/looks' or p.startswith('/api/looks/')) and looks_api.routes_get(self, p, q, looks()): return
            if (p == '/weapons' or p.startswith('/api/weapons/')) and weapons_api.routes_get(self, p, q, weapons()): return
            if p.startswith('/api/data/') and data_api.routes_get(self, p, q, data()): return
            return self.send(404, {'error': 'not found'})
        except Exception as ex:
            traceback.print_exc()
            return self.send(500, {'error': str(ex)})

    def do_POST(self):
        p = urlparse(self.path).path
        if not self.local(post=True): return self.send(403, {'error': 'the editor takes changes from its own pages only'})
        try:
            b = self.body()
            if p.startswith('/api/audio/') and audio_api.routes_post(self, p, b, audio()): return
            if p.startswith('/api/looks/') and looks_api.routes_post(self, p, b, looks()): return
            if p.startswith('/api/weapons/') and weapons_api.routes_post(self, p, b, weapons()): return
            if p.startswith('/api/data/') and data_api.routes_post(self, p, b, data()): return
            if p == '/api/parse': return self.send(200, parse(b.get('name'), b.get('config', {}), b.get('script', '')))
            if p == '/api/castgroups':               # scenes/cast_groups.json from the cast's right-click menu
                return self.send(200, {'id': int(b['id']), 'groups': set_cast_group(b['id'], b['group'], bool(b.get('on')))})
            if p == '/api/flagnames':                # scenes/flags.json from the Flags list
                import flagindex
                flagindex.save_registry(b.get('flags', []))
                return self.send(200, flagindex.report())
            if p == '/api/npcname':                  # scenes/npc_names.json from the Read tab
                return self.send(200, set_npc_name(int(b.get('bank', 0)), int(str(b['code']), 0), b.get('name', '')))
            if p == '/api/new': return self.send(200, new_scene(b['name'], int(b['base']), int(b.get('bank', 0)),
                                                              None if b.get('room') is None else int(b['room'])))
            if p == '/api/newbattle': return self.send(200, new_battle(b['name'], int(b['base']), int(b['bank']), int(b['room'])))
            if p == '/api/mixbank':
                return self.send(200, MONSTERS.save_bank(int(b['bank']), b['defn']))
            if p == '/api/bridge': return self.send(200, new_bridge(b))
            if p == '/api/newonmap': return self.send(200, new_on_map(b['name'], b['key']))
            m = re.fullmatch(r'/api/delete/([a-z0-9_]+)', p)
            if m: return self.send(200, delete_scene(m.group(1)))
            m = re.fullmatch(r'/api/scene/([a-z0-9_]+)', p)
            if m:
                write_scene(m.group(1), b['config'], b.get('script'))
                return self.send(200, {'ok': True})
            m = re.fullmatch(r'/api/check/([a-z0-9_]+)', p)
            if m: return self.send(200, check_build(m.group(1)))
            m = re.fullmatch(r'/api/orig/(\w+)/battle/(\d+(?:\.\d+)?)', p)  # save a battle's edits
            if m: return self.send(200, original.save_battle(m.group(1), m.group(2), b.get('battle') or {}, b.get('script'), b.get('map')))
            m = re.fullmatch(r'/api/orig/(\w+)/fit/(\d+(?:\.\d+)?)', p)     # what fits: the page's battle, unsaved
            if m: return self.send(200, original.fit(m.group(1), orig_source(m.group(1)), m.group(2), b.get('battle'), b.get('script'), b.get('map')))
            m = re.fullmatch(r'/api/orig/(\w+)/new', p)                     # a new battle in a free row, or sharing one
            if m:
                return self.send(200, original.create_new(m.group(1), orig_source(m.group(1)), b['row'], b.get('base', 0), b))
            m = re.fullmatch(r'/api/orig/(\w+)/new/(\d+(?:\.\d+)?)', p)     # its settings changed, or the battle deleted
            if m:
                if b.get('delete'): original.delete_new(m.group(1), m.group(2)); return self.send(200, {'ok': True})
                return self.send(200, original.update_new(m.group(1), orig_source(m.group(1)), m.group(2), b))
            m = re.fullmatch(r'/api/orig/(\w+)/build', p)                   # a patched copy of the player's image
            if m: return self.send(200, original.build(m.group(1)))
            m = re.fullmatch(r'/api/orig/(\w+)/run/(\d+(?:\.\d+)?)', p)     # build, then play the battle on it
            if m:
                disc, (row, entry) = m.group(1), original.split_key(m.group(2))
                if PREVIEW.thread and PREVIEW.thread.is_alive():   # the running game lets go of the image first
                    PREVIEW.stop_req = True; PREVIEW.thread.join(5)
                r = original.build(disc)
                if not r['ok']: return self.send(200, r)
                # a row's later battles by their entry number (the first's: as the page asks, 0 by default)
                PREVIEW.start(None, entry if entry > 1 else int(b.get('entry', 0)), False, b.get('setup') or None, b.get('watch'),
                              orig={'image': r['image'], 'state': original.STATES[disc], 'row': row, 'disc': disc,
                                    'rows': r['rows']})
                return self.send(200, {'ok': True, 'output': r['output']})
            if p == '/api/run/stop': PREVIEW.stop_req = True; return self.send(200, {'ok': True})
            if p == '/api/run/control':
                if 'speed' in b: PREVIEW.speed = float(b['speed'])
                if 'auto' in b: PREVIEW.auto = bool(b['auto'])
                if b.get('button'):
                    with PREVIEW.lock: PREVIEW.cmd.append(b['button'])
                return self.send(200, PREVIEW.state())
            m = re.fullmatch(r'/api/run/([a-z0-9_]+)', p)         # after stop / control: a scene's name
            if m:
                PREVIEW.start(m.group(1), int(b.get('entry', 1)), bool(b.get('rebuild', True)), b.get('setup'), b.get('watch'))
                return self.send(200, {'ok': True})
            return self.send(404, {'error': 'not found'})
        except Exception as ex:
            traceback.print_exc()
            return self.send(400, {'error': str(ex)})


class Server(ThreadingHTTPServer):
    # Windows: SO_REUSEADDR (http.server's default) lets a second editor bind the same port; refuse instead
    allow_reuse_address = os.name != 'nt'
    daemon_threads = True


def main():
    global WORK
    ap = argparse.ArgumentParser()
    ap.add_argument('--port', type=int, default=8723); ap.add_argument('--work', default=WORK)
    ap.add_argument('--no-browser', action='store_true', help="don't open the page in the browser")
    ap.add_argument('--index', action='store_true', help='open the editors page (the list of every editor) instead of the scene editor: the standalone editors program')
    a = ap.parse_args()
    WORK = a.work
    url = f'http://localhost:{a.port}'
    import webbrowser, urllib.request
    try:
        srv = Server(('127.0.0.1', a.port), Handler)
    except OSError:
        try:                                     # already running (another window): just open it
            urllib.request.urlopen(url + '/api/scenes', timeout=3).read()
            print(f'The scene editor is already running: {url}')
            if not a.no_browser: webbrowser.open(url + ('/editors' if a.index else ''))
            return
        except Exception:
            raise SystemExit(f'Port {a.port} is taken by another program: try --port {a.port + 1}')
    try:                                         # IPv6 loopback too: "localhost" tries ::1 first (0.2 s a request)
        import socket
        class Server6(Server): address_family = socket.AF_INET6
        threading.Thread(target=Server6(('::1', a.port), Handler).serve_forever, daemon=True).start()
    except OSError:
        pass
    print(f'SF3Sync scene editor: {url}  (keep this window open; Ctrl+C or closing it stops the editor)')
    if not a.no_browser: threading.Timer(0.8, webbrowser.open, (f'http://127.0.0.1:{a.port}' + ('/editors' if a.index else ''),)).start()
    srv.serve_forever()


if __name__ == '__main__':
    main()
