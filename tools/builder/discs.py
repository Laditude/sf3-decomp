"""The player's discs: what an image is (its identity), finding images in a folder, and the translation's patch folder.

A disc's identity is the Saturn header in its first sector (the system area, IP.BIN): product code (+0x20), version
(+0x2A), release date (+0x30), area codes (+0x40) and title (+0x60). The four discs the project uses (docs/STRUCTURE.md
section 2) and the SF3 Translation Project's images, which carry product code SF3TRANS, the translation's version and
a title naming the scenario (measured 11 Nov 2026 on the V25.1 images: "SHINING FORCE 3 SCENARIO 3  TRANSLATION
VERSION 25.1 ..."). An image the builder wrote has a build record beside its .cue (<name>.sf3sync.json, recipes.py).

    python -I tools/builder/discs.py IMAGE [IMAGE ...]      prints each image's identity
"""
import os, re, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wording

SATURN = b'SEGA SEGASATURN '
SECTOR_RAW, SECTOR_DATA = 2352, 2048
CD80_SECTORS = 360000                     # an 80-minute disc (docs/DISC_BUDGET.md)

SLOTS = wording.names('slot.', ('S1', 'S2', 'S3', 'PD'))        # the discs' names, read live from wording.xlsx
# (product code) -> slot, region, the version the project uses, what the disc is (a wording key, read when used)
ORIGINALS = {
    'MK-81383': ('S1', 'USA', 'V1.001', wording.key('msg.discs.original.mk_81383')),
    'GS-9175': (None, 'Japan', None, wording.key('msg.discs.original.gs_9175')),
    'GS-9188': ('S2', 'Japan', 'V2.000', wording.key('msg.discs.original.gs_9188')),
    'GS-9203': ('S3', 'Japan', 'V1.001', wording.key('msg.discs.original.gs_9203')),
    '6106979': ('PD', 'Japan', 'V1.000', wording.key('msg.discs.original.6106979')),
}
TRANSLATION_CODE = 'SF3TRANS'
TITLE_SLOT = [('SCENARIO 1', 'S1'), ('SCENARIO 2', 'S2'), ('SCENARIO 3', 'S3'), ('PREMIUM DISC', 'PD')]
WHY_NOT = wording.names('msg.discs.why_not.', {'GS-9175': 'gs_9175'})
IMAGE_EXT = ('.cue', '.bin', '.iso', '.img')
UNSUPPORTED_EXT = wording.names('msg.discs.unsupported.', {'.chd': 'chd', '.mdf': 'mdf', '.ccd': 'ccd', '.zip': 'zip', '.7z': '7z'})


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
    r = {'path': path, 'state': 'missing', 'message': wording.t('msg.discs.no_file_chosen')}
    if not path or path == '.': return r
    if not os.path.isfile(path):
        r['message'] = wording.t('msg.discs.file_not_found'); return r
    ext = os.path.splitext(path)[1].lower()
    if ext in UNSUPPORTED_EXT:
        r.update(state='unsupported', message=UNSUPPORTED_EXT[ext]); return r
    key = (path, os.path.getmtime(path), os.path.getsize(path))
    if key in _cache: return dict(_cache[key])
    try:
        if ext == '.cue':
            files = parse_cue(path)
            if not files: raise ValueError(wording.t('msg.discs.this_cue_names_no_data_file'))
            missing = [f for f in files if not os.path.isfile(f)]
            if missing:
                r.update(state='unreadable', message=wording.t('msg.discs.the_cue_names_a_file_that', file=os.path.basename(missing[0])))
                return r
            cue, track1 = path, files[0]
        else:
            cue, track1, files = (cue_for(path) if ext in ('.bin', '.img') else None), path, [path]
            if cue: files = parse_cue(cue)
        data, ss = read_header(track1)
    except (OSError, ValueError) as ex:
        r.update(state='unreadable', message=str(ex)); return r
    if data[:16] != SATURN:
        r.update(state='not-saturn', message=wording.t('msg.discs.this_isn_t_a_sega_saturn')); return r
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
                 game=wording.t('msg.discs.shining_force_iii_slot_english_translation', slot=SLOTS[slot], tv=tv) if slot else wording.t('msg.discs.an_sf3_translation_project_image'),
                 state='ok' if slot else 'unknown',
                 message='' if slot else wording.t('msg.discs.a_translation_image_but_its_title'))
    elif product in ORIGINALS:
        slot, region, want, game = ORIGINALS[product]
        game = wording.t(game)
        r.update(slot=slot, region=region, game=game)
        if slot is None:
            r.update(state='unknown', message=WHY_NOT.get(product, wording.t('msg.discs.the_builder_doesn_t_use_this')))
        elif want and version != want:
            r.update(state='other-version', message=wording.t('msg.discs.this_is_version_version_the_builder', version=version.lstrip("Vv"), want=want.lstrip("Vv")))
        else:
            r.update(state='ok', message='')
    else:
        r.update(message=wording.t('msg.discs.a_saturn_disc_but_not_one', title=title or product))
    rec = os.path.splitext(cue or track1)[0] + '.sf3sync.json'
    if os.path.isfile(rec):
        try:
            r['build'] = json.load(open(rec, encoding='utf-8'))
            r['game'] = wording.t('msg.discs.sf3sync_build_value_from_game', template=r["build"].get("template_name") or r["build"].get("edition_name") or r["build"].get("preset_name") or "?", game=r["game"])
        except (OSError, ValueError):
            pass
    if r['state'] in ('ok', 'other-version') and not cue and ext != '.iso':
        r['message'] = (r['message'] + ' ' if r['message'] else '') + wording.t('msg.discs.no_cue_file_found_beside_it_the')
    _cache[key] = dict(r)
    return r


def summary(r):
    """one line for a player: what the disc is"""
    if r['state'] in ('missing', 'unsupported', 'unreadable', 'not-saturn', 'unknown'): return r['message']
    lang = (wording.t('msg.discs.english_translation_version', version=r["translation_version"]) if r.get('translated')
            else wording.t('msg.discs.english') if r.get('region') == 'USA' else wording.t('msg.discs.japanese'))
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
    if not os.path.isdir(folder): return {'folder': folder, 'images': [], 'error': wording.t('msg.discs.folder_not_found')}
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
    r = {'path': p, 'state': 'missing', 'items': [], 'message': wording.t('msg.discs.no_folder_chosen')}
    if not path: return r
    if not os.path.isdir(p):
        r['message'] = wording.t('msg.discs.folder_not_found'); return r
    if os.path.isdir(os.path.join(p, 'Patches')): p = os.path.join(p, 'Patches'); r['path'] = p
    items = sorted(d for d in os.listdir(p) if os.path.isfile(os.path.join(p, d, 'metadata.json')))
    if not items:
        r.update(state='wrong', message=wording.t('msg.discs.no_patch_items_found_here_choose'))
        return r
    r.update(state='ok', items=items, message=wording.t('msg.discs.count_patch_items_found', count=len(items)))
    return r


if __name__ == '__main__':
    for a in sys.argv[1:]:
        i = identify(a)
        print(f'{a}\n  {i["state"]}: {summary(i)}')
        for k in ('product', 'version', 'date', 'area', 'title', 'slot', 'translated', 'translation_version', 'cue', 'mib', 'minutes'):
            if k in i: print(f'  {k}: {i[k]}')
