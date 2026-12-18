"""The snow ground's build step (16 Dec 2026; the owner's SNW1-SNW9 and SDM1, docs/DECISIONS.md rounds 107-110 and 113):
the snow sets of the listed outdoor maps of the player's linked discs, made at build time by tools/data/snow_ground.py (the
look, the rules and the list are there; nothing from a disc is in the repository).

make(job, discs, out): for every linked disc of S1, S2, S3 and PD (the Scenario 3 disc is needed: the snow colour is
measured on it) and every map data/snow_ground_maps.csv lists with a snow set (category tiles or models), OUT/<disc>/<MAP>.snw
(the set: write_set below), OUT/inventory_maps.csv, OUT/inventory_textures.csv and OUT/summary.json (snow_ground.run's
inventory: per map the textures converted, left (grass, SNW9) and kept, the frames, the plane, the file's size as a snow twin
against the room). Kept in the build cache (<data folder>/banks_cache/snow_ground/<key>) under a key of the tools, the data
files and the listed maps' own bytes: the same discs make the same sets, so a later build reuses them.

twin_file(sets, tag, name, data): a map file (the build's final bytes: ported, edited) with its snow set in place: the
snow twin of engine plan A (Work/runs/agents/2026-12-16_snow5_handover.md, the lead's SN3 A). Since 16 Dec 2026 (snow6) the
all-in-one Definitive's recipe (recipes._definitive_run) calls make() with Changing Weather or Select Weather on, turning a
SnowError into its Failed message (msg.build.snow_ground_failed), and banks_build.py's image step (snow_ground_files) makes
the twins from the build's final maps into each scenario's container, which 1ST reads on a snow day
(decomp/include/snow_ground.h). Since 18 Dec 2026 (PSN1 A) the PC installer's data-only run makes them too (SNOW_PC=1: recipes,
banks_build snow_pc; the table as snow_ground/snow_table.bin). Not yet: the Standalones, the S3 base; the System date item (SDM1)."""
import os, sys, json, struct, hashlib, shutil, time
HERE = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.join(HERE, '..', 'data')
for p in (HERE, DATA):
    if p not in sys.path: sys.path.insert(0, p)
import app_paths, common, snow_ground as SG                        # noqa: E402

REPO = os.path.abspath(os.path.join(HERE, '..', '..'))
TOOLS = ('tools/data/snow_ground.py', 'tools/data/mpd.py', 'tools/data/common.py', 'tools/data/lzss.py', 'tools/data/sprites.py',
         'tools/data/pngio.py', 'tools/builder/snow_sets.py', 'data/snow_ground_maps.csv', 'data/snow_ground_roles.json')
MAGIC = b'SNW2'


class SnowError(Exception):
    """the snow sets could not be made (the reason, in plain words)"""


# ------------------------------------------------------------------------------------------------ the set file
def write_set(path, sset):
    """a map's snow set: 'SNW2', u16 textures, u16 frames, u16 1 when it has the plane's palette, the 32-byte Snow Freeze list
    (SN2 A: the tile textures at least half snow, snow_ground.freeze_bits); each texture: u8 chunk, u8 0, u16 id, u32 texels,
    the 16-bit words; each frame: u16 number, u16 0, u32 texels, the words; then the 256 palette words (15-bit colours, bit 15
    clear). Big-endian, as the Saturn reads it"""
    b = bytearray(MAGIC) + struct.pack('>HHH', len(sset['textures']), len(sset['frames']), 1 if sset.get('plane') else 0)
    b += SG.freeze_bits(sset.get('freeze') or ())
    for (c, k), w in sorted(sset['textures'].items()):
        b += struct.pack('>BBHI', c, 0, k, len(w)) + struct.pack('>%dH' % len(w), *w)
    for n, w in sorted(sset['frames'].items()):
        b += struct.pack('>HHI', n, 0, len(w)) + struct.pack('>%dH' % len(w), *w)
    if sset.get('plane'):
        b += struct.pack('>256H', *[(SG.q5(bl) << 10) | (SG.q5(g) << 5) | SG.q5(r) for r, g, bl in sset['plane']])
    with open(path, 'wb') as f: f.write(b)
    return len(b)


def read_set(path):
    b = open(path, 'rb').read()
    if b[:4] != MAGIC: raise SnowError(f'{os.path.basename(path)} is not a snow set')
    nt, nf, np_ = struct.unpack_from('>HHH', b, 4)
    o, out = 42, dict(textures={}, frames={}, plane=None, freeze={k for k in range(256) if b[10 + (k >> 3)] >> (k & 7) & 1})
    for _ in range(nt):
        c, _z, k, n = struct.unpack_from('>BBHI', b, o); o += 8
        out['textures'][(c, k)] = list(struct.unpack_from('>%dH' % n, b, o)); o += 2 * n
    for _ in range(nf):
        k, _z, n = struct.unpack_from('>HHI', b, o); o += 8
        out['frames'][k] = list(struct.unpack_from('>%dH' % n, b, o)); o += 2 * n
    if np_:
        w = struct.unpack_from('>256H', b, o)
        out['plane'] = [(SG.E5[v & 31], SG.E5[v >> 5 & 31], SG.E5[v >> 10 & 31]) for v in w]
    return out


# ------------------------------------------------------------------------------------------------ the step
def open_discs(discs):
    """{tag: common.Disc} of the linked discs (ctx['discs'] entries with a track1, or {tag: image path})"""
    out = {}
    for t in SG.TAGS:
        d = (discs or {}).get(t)
        p = d.get('track1') if isinstance(d, dict) else d
        if p and os.path.isfile(p): out[t] = common.Disc(t, p)
    return out


def cache_key(dd):
    """the tools' and data files' contents and the listed maps' bytes on these discs"""
    h = hashlib.sha1(b'snow_ground %d\0' % SG.VERSION)
    for rel in TOOLS:
        h.update(rel.encode() + b'\0' + open(os.path.join(REPO, rel), 'rb').read() + b'\0')
    for (tag, m), row in sorted(SG.map_list().items()):
        if tag in dd and row['category'] in ('tiles', 'models') and dd[tag].has(m + '.MPD'):
            h.update(f'{tag}:{m}\0'.encode() + hashlib.sha1(dd[tag].read(m + '.MPD')).digest())
    for m in ('LEMON', 'LEMONC'):                      # the ramp's maps (Scenario 3's snow)
        if 'S3' in dd and dd['S3'].has(m + '.MPD'): h.update(hashlib.sha1(dd['S3'].read(m + '.MPD')).digest())
    return h.hexdigest()


def make(job, discs, out, say=None, scratch=None, log=None):
    """the snow sets of the linked discs into OUT (emptied first); -> the summary. SAY: progress lines (job.say); LOG: a line per map"""
    import wording
    say = say or (job.say if job is not None else print)
    dd = open_discs(discs)
    if 'S3' not in dd: raise SnowError('the Scenario 3 disc is not linked: the snow colour is measured on it')
    key = cache_key(dd)
    root = os.path.join(app_paths.DATA_DIR, 'banks_cache', 'snow_ground')
    keep = os.path.join(root, key)
    if os.path.isfile(os.path.join(keep, '.done')) and os.environ.get('SF3_BUILD_FRESH') != '1':
        if os.path.isdir(out): shutil.rmtree(out)
        shutil.copytree(keep, out, ignore=shutil.ignore_patterns('.done'))
        say(wording.t('msg.build.snow_ground_cached'))
        return json.load(open(os.path.join(out, 'summary.json'), encoding='utf-8'))['summary']
    say(wording.t('msg.build.making_the_snow_ground', discs=', '.join(t for t in SG.TAGS if t in dd)))
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    def keep_set(tag, m, sset):
        os.makedirs(os.path.join(out, tag), exist_ok=True)
        write_set(os.path.join(out, tag, m + '.snw'), sset)
    try:
        summ = SG.run(dd, out, scratch=scratch or os.path.join(out, '_scratch'), log=log or (lambda *a: None), on_set=keep_set)
    except (OSError, ValueError, KeyError) as e:
        raise SnowError(str(e))
    _keep(out, keep, root, key)
    return summ


def twin_file(sets, tag, name, data, scratch):
    """the snow twin of a map file: DATA (the build's own bytes of map NAME) with the set SETS/<tag>/<MAP>.snw in place;
    None when the map has no set"""
    p = os.path.join(sets, tag, name[:-4] + '.snw')
    if not os.path.isfile(p): return None
    return SG.twin(tag, name, data, read_set(p), scratch)


def _keep(out, keep, root, key):
    """a copy kept for later builds (only a speed-up: a failure here never fails the build; SF3_BUILD_FRESH=1: not kept)"""
    if os.environ.get('SF3_BUILD_FRESH') == '1': return
    tmp = '%s.tmp%d' % (keep, os.getpid())
    try:
        os.makedirs(root, exist_ok=True)
        if os.path.isdir(tmp): shutil.rmtree(tmp)
        shutil.copytree(out, tmp)
        with open(os.path.join(tmp, '.done'), 'w') as f: f.write(time.strftime('%Y-%m-%d %H:%M:%S') + ' ' + key)
        if os.path.isfile(os.path.join(keep, '.done')): shutil.rmtree(tmp)
        else:
            if os.path.isdir(keep): shutil.rmtree(keep)
            os.rename(tmp, keep)
        old = sorted((os.path.getmtime(os.path.join(root, k, '.done')), k) for k in os.listdir(root)
                     if os.path.isfile(os.path.join(root, k, '.done')))
        for _, k in old[:-2]: shutil.rmtree(os.path.join(root, k), ignore_errors=True)
    except OSError:
        shutil.rmtree(tmp, ignore_errors=True)
