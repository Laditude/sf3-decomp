"""The player's discs: what an image is (its identity), finding images in a folder, and the translation's patch folder.

A disc's identity is the Saturn header in its first sector (the system area, IP.BIN): product code (+0x20), version
(+0x2A), release date (+0x30), area codes (+0x40) and title (+0x60). The four discs the project uses (docs/STRUCTURE.md
section 2) and the SF3 Translation Project's images, which carry product code SF3TRANS, the translation's version and
a title naming the scenario (measured 11 Nov 2026 on the V25.1 images: "SHINING FORCE 3 SCENARIO 3  TRANSLATION
VERSION 25.1 ..."). An image the builder wrote has a build record beside its .cue (<name>.sf3sync.json, recipes.py).

    python -I tools/builder/discs.py IMAGE [IMAGE ...]      prints each image's identity
"""
import os, re, sys, json

SATURN = b'SEGA SEGASATURN '
SECTOR_RAW, SECTOR_DATA = 2352, 2048
CD80_SECTORS = 360000                     # an 80-minute disc (docs/DISC_BUDGET.md)

SLOTS = {
    'S1': 'Scenario 1', 'S2': 'Scenario 2', 'S3': 'Scenario 3', 'PD': 'Premium Disc',
}
# (product code) -> slot, region, the version the project uses, what the disc is
ORIGINALS = {
    'MK-81383': ('S1', 'USA', 'V1.001', 'Shining Force III Scenario 1 (USA)'),
    'GS-9175': (None, 'Japan', None, 'Shining Force III Scenario 1 (Japan)'),
    'GS-9188': ('S2', 'Japan', 'V2.000', 'Shining Force III Scenario 2 (Japan)'),
    'GS-9203': ('S3', 'Japan', 'V1.001', 'Shining Force III Scenario 3 (Japan)'),
    '6106979': ('PD', 'Japan', 'V1.000', 'Shining Force III Premium Disc (Japan)'),
}
TRANSLATION_CODE = 'SF3TRANS'
TITLE_SLOT = [('SCENARIO 1', 'S1'), ('SCENARIO 2', 'S2'), ('SCENARIO 3', 'S3'), ('PREMIUM DISC', 'PD')]
WHY_NOT = {
    'GS-9175': 'This is the Japanese Scenario 1. The builder uses the US release of Scenario 1 (MK-81383).',
}
IMAGE_EXT = ('.cue', '.bin', '.iso', '.img')
UNSUPPORTED_EXT = {'.chd': 'Compressed .chd images can\'t be read yet. Turn it back into .cue and .bin first '
                           '(for example with chdman\'s extractcd).',
                   '.mdf': 'Use the .cue/.bin version of this disc.', '.ccd': 'Use the .cue/.bin version of this disc.',
                   '.zip': 'Unzip the disc image first.', '.7z': 'Unpack the disc image first.'}


def parse_cue(path):
    """the data files a .cue names, in order (absolute paths)"""
    out, base = [], os.path.dirname(os.path.abspath(path))
    with open(path, encoding='utf-8', errors='replace') as f:
        for ln in f:
            m = re.match(r'\s*FILE\s+"([^"]+)"', ln) or re.match(r'\s*FILE\s+(\S+)', ln)
            if m: out.append(os.path.join(base, m.group(1)))
    return out


def cue_for(bin_path):
    """the .cue beside a .bin that names it, if any"""
    d, n = os.path.split(os.path.abspath(bin_path))
    same = os.path.splitext(bin_path)[0] + '.cue'
    if os.path.isfile(same) and any(os.path.normcase(p) == os.path.normcase(os.path.abspath(bin_path)) for p in parse_cue(same)):
        return same
    try:
        for c in os.listdir(d):
            if c.lower().endswith('.cue'):
                cp = os.path.join(d, c)
                if any(os.path.normcase(p) == os.path.normcase(os.path.abspath(bin_path)) for p in parse_cue(cp)):
                    return cp
    except OSError:
        pass
    return None


def read_header(path):
    """(the first sector's 2048 data bytes, bytes per sector) of a track image"""
    with open(path, 'rb') as f:
        head = f.read(SECTOR_RAW)
    if head[:12] == b'\x00' + b'\xff' * 10 + b'\x00':
        return head[16:16 + SECTOR_DATA], SECTOR_RAW
    return head[:SECTOR_DATA], SECTOR_DATA


def _text(b):
    return re.sub(r'\s+', ' ', b.decode('ascii', 'replace')).strip()


_cache = {}


def identify(path):
    """what the image at PATH is. Keys: path, state (ok, missing, unsupported, unreadable, not-saturn, unknown), message,
    and for a Saturn disc: cue, track1, product, version, date, area, title, slot, game, region, translated,
    translation_version, base_version_ok, sectors, mib, minutes, build (the builder's record, if it wrote it)"""
    path = os.path.normpath(os.path.expanduser((path or '').strip().strip('"')))
    r = {'path': path, 'state': 'missing', 'message': 'No file chosen.'}
    if not path or path == '.': return r
    if not os.path.isfile(path):
        r['message'] = 'File not found.'; return r
    ext = os.path.splitext(path)[1].lower()
    if ext in UNSUPPORTED_EXT:
        r.update(state='unsupported', message=UNSUPPORTED_EXT[ext]); return r
    key = (path, os.path.getmtime(path), os.path.getsize(path))
    if key in _cache: return dict(_cache[key])
    try:
        if ext == '.cue':
            files = parse_cue(path)
            if not files: raise ValueError('This .cue names no data file.')
            missing = [f for f in files if not os.path.isfile(f)]
            if missing:
                r.update(state='unreadable', message=f'The .cue names a file that isn\'t there: {os.path.basename(missing[0])}')
                return r
            cue, track1 = path, files[0]
        else:
            cue, track1, files = (cue_for(path) if ext in ('.bin', '.img') else None), path, [path]
            if cue: files = parse_cue(cue)
        data, ss = read_header(track1)
    except (OSError, ValueError) as ex:
        r.update(state='unreadable', message=str(ex)); return r
    if data[:16] != SATURN:
        r.update(state='not-saturn', message='This isn\'t a Sega Saturn disc image.'); return r
    product, version = _text(data[0x20:0x2A]), _text(data[0x2A:0x30])
    title = _text(data[0x60:0xD0])
    total = sum(os.path.getsize(f) for f in files if os.path.isfile(f))
    sectors = total // ss
    r.update(state='unknown', cue=cue, track1=track1, product=product, version=version, date=_text(data[0x30:0x38]),
             area=_text(data[0x40:0x50]), title=title, slot=None, game=None, region=None, translated=False,
             translation_version=None, sectors=sectors, mib=round(sectors * SECTOR_DATA / 2 ** 20, 1),
             minutes=round(sectors / 75 / 60, 1), build=None)
    if product == TRANSLATION_CODE:
        slot = next((s for t, s in TITLE_SLOT if t in title.upper()), None)
        tv = version.lstrip('Vv') or None
        r.update(slot=slot, translated=True, translation_version=tv, region='Japan' if slot != 'S1' else 'USA',
                 game=f'Shining Force III {SLOTS[slot]}, English translation {tv}' if slot else 'An SF3 Translation Project image',
                 state='ok' if slot else 'unknown',
                 message='' if slot else 'A translation image, but its title doesn\'t say which scenario it is.')
    elif product in ORIGINALS:
        slot, region, want, game = ORIGINALS[product]
        r.update(slot=slot, region=region, game=game)
        if slot is None:
            r.update(state='unknown', message=WHY_NOT.get(product, 'The builder doesn\'t use this disc.'))
        elif want and version != want:
            r.update(state='other-version', message=f'This is version {version.lstrip("Vv")}; the builder expects '
                                                    f'{want.lstrip("Vv")}.')
        else:
            r.update(state='ok', message='')
    else:
        r.update(message=f'A Saturn disc, but not one of Shining Force III\'s ({title or product}).')
    rec = os.path.splitext(cue or track1)[0] + '.sf3sync.json'
    if os.path.isfile(rec):
        try:
            r['build'] = json.load(open(rec, encoding='utf-8'))
            r['game'] = f'SF3Sync build: {(r["build"].get("template_name") or r["build"].get("edition_name") or r["build"].get("preset_name") or "?")} (from {r["game"]})'
        except (OSError, ValueError):
            pass
    if r['state'] in ('ok', 'other-version') and not cue and ext != '.iso':
        r['message'] = (r['message'] + ' ' if r['message'] else '') + 'No .cue file found beside it: the build needs one.'
    _cache[key] = dict(r)
    return r


def summary(r):
    """one line for a player: what the disc is"""
    if r['state'] in ('missing', 'unsupported', 'unreadable', 'not-saturn', 'unknown'): return r['message']
    lang = (f'English translation {r["translation_version"]}' if r.get('translated')
            else 'English' if r.get('region') == 'USA' else 'Japanese')
    s = r.get('game') or r.get('title')
    return f'{s} ({r["product"]} {r["version"]}, {lang})' if not r.get('translated') else f'{s}'


def form(r):
    """'translated', 'original' or None"""
    if r.get('state') not in ('ok', 'other-version'): return None
    return 'translated' if r.get('translated') else 'original'


def scan(folder, depth=2, limit=400):
    """identities of the disc images in FOLDER (and DEPTH levels of subfolders): .cue files, and .bin/.iso files no
    .cue there names. Returns {folder, images: [...], truncated}"""
    folder = os.path.abspath(os.path.expanduser((folder or '').strip().strip('"')))
    out, seen, n = [], set(), 0
    if not os.path.isdir(folder): return {'folder': folder, 'images': [], 'error': 'Folder not found.'}
    for root, dirs, files in os.walk(folder):
        if root[len(folder):].count(os.sep) >= depth: dirs[:] = []
        dirs[:] = [d for d in dirs if not d.startswith('.')]
        cues = [f for f in files if f.lower().endswith('.cue')]
        for c in sorted(cues):
            p = os.path.join(root, c)
            try: seen.update(os.path.normcase(x) for x in parse_cue(p))
            except OSError: pass
        for f in sorted(files):
            ext = os.path.splitext(f)[1].lower()
            p = os.path.join(root, f)
            if ext not in IMAGE_EXT and ext not in UNSUPPORTED_EXT: continue
            if ext in ('.bin', '.img') and os.path.normcase(p) in seen: continue
            if ext in UNSUPPORTED_EXT and ext not in ('.chd',): continue
            n += 1
            if n > limit: return {'folder': folder, 'images': out, 'truncated': True}
            r = identify(p)
            if r['state'] == 'not-saturn' or (r['state'] == 'unreadable' and ext != '.cue'): continue
            out.append(r)
    return {'folder': folder, 'images': out, 'truncated': False}


def patch_folder(path):
    """the SF3 Translation Project's patch folder: {path, state, items: [folder names with a metadata.json], message}.
    PATH may be the Patches folder or the folder above it. Only folder names are read here."""
    p = os.path.normpath(os.path.expanduser((path or '').strip().strip('"')))
    r = {'path': p, 'state': 'missing', 'items': [], 'message': 'No folder chosen.'}
    if not path: return r
    if not os.path.isdir(p):
        r['message'] = 'Folder not found.'; return r
    if os.path.isdir(os.path.join(p, 'Patches')): p = os.path.join(p, 'Patches'); r['path'] = p
    items = sorted(d for d in os.listdir(p) if os.path.isfile(os.path.join(p, d, 'metadata.json')))
    if not items:
        r.update(state='wrong', message='No patch items found here. Choose the "Patches" folder of the SF3 '
                                         'Translation Project\'s patcher.')
        return r
    r.update(state='ok', items=items, message=f'{len(items)} patch items found.')
    return r


if __name__ == '__main__':
    for a in sys.argv[1:]:
        i = identify(a)
        print(f'{a}\n  {i["state"]}: {summary(i)}')
        for k in ('product', 'version', 'date', 'area', 'title', 'slot', 'translated', 'translation_version', 'cue', 'mib', 'minutes'):
            if k in i: print(f'  {k}: {i[k]}')
