"""English game files from an original disc plus the translation's Patches folder (9 Dec 2026).

    python -I tools/disc/patch_view.py make SOURCE PATCHES OUT      # SOURCE: an original disc (.cue / track 1 / installed folder)
    python -I tools/disc/patch_view.py prove [--out DIR] [TAG ...]  # the proof: made folders against the translated images

What the SF3 Translation Project's patcher (wizard V25.1) does to a disc is replayed here on the player's own original: only the
two items that are the translation's text and code (nothing else of the patcher: no mods, no fixes, and not its artwork items
English Artwork Sc1-Sc3 / PD, which the project's translated images do not hold either; ART_ITEMS, art=True):

    English Translation Sc1        (priority 001)
    English Translation Sc2-PD     (priority 002)

Each item holds a folder per product code (MK-81383, GS-9188, GS-9203, 6106979) and, inside it, folders per disc version (V1.003,
V2.000, V1.005); the disc's own header decides (sector 0: product code at 0x20, version at 0x2A). The files of the product folder
apply to every version, the version folder's files only to that version. Per item a file is either a whole-file replacement (NAME) or
byte edits (NAME.DFR: a text file, one `OFFSET,OLD,NEW` per line in hex, `;` starts a comment; the wizard's records, as
tools/fixes/build_fixes.py writes them). Whole files go in first, then the edits. Every edit's OLD bytes are checked against the file
as it is at that point: a mismatch stops the run naming the file (a wrong disc version, or a disc this patch is not for).

The result is an installed disc folder (tools/disc/iso.py FolderIso: the files by name, `_disc/system.bin`, `layout.txt`) that
reads like the translated image's data track: x5lib.py hands it to the pipeline where it would take the translated image. The
directory in system.bin is the original's with the patched files' sizes. A file that grew past its extent moves to the end of the data
track (LBAs are not the patcher's: it repacks the disc; every tool finds files by name). Audio tracks are not part of a folder;
CDDA2 (the audio track's directory entry, past the data track) is made an empty file at the end, as the patcher's images have it.

Nothing of the Patches folder or of the discs is written to the repository: OUT is a work folder.

For a caller (SF3PC's quick install, the builder): importing this module does nothing.
    make_folder(original, patches, tag, out, log=print) -> out
        ORIGINAL: the original disc (.cue, track 1 or installed folder); PATCHES: the Patches folder (or the one above it);
        TAG: 'S1' | 'S2' | 'S3' | 'PD', the scenario the caller means (the disc's product code must be that scenario's:
        a PatchError otherwise); OUT: the folder to make (replaced if it is there). Returns OUT, an installed disc folder
        (tools/disc/iso.py FolderIso reads it). PatchError: no patches for the disc, a wrong disc version (an edit's old
        bytes differ, the file named), a Patches folder that is not the translation's.
    view_for(source, patches, root) -> folder or None: the same, kept in ROOT by what it is made from and made once."""
import os, re, struct, sys, hashlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from iso import Iso, FolderIso

# the translation itself, in the patcher's priority order (the other items of the Patches folder are never read)
ITEMS = ('English Translation Sc1', 'English Translation Sc2-PD')
# the artwork items (loading, title and menu pictures) are not part of the project's translated images (proved 9 Dec 2026: with
# them the made files differ from the images in exactly the 17 files they replace, and those files in the images are the
# originals'), and the owner's 13 Nov decision takes no artwork from the patcher. Available with art=True; no caller uses it.
ART_ITEMS = ('English Artwork Sc1-Sc3', 'English Artwork PD')
CHUNK = 2048 * 2048                       # 4 MiB reads of a file


class PatchError(Exception):
    pass


def header(iso):
    """(product code, version) of a disc: sector 0 of its data track"""
    s = iso.sector(0)
    return s[0x20:0x2A].decode('ascii', 'replace').strip(), s[0x2A:0x30].decode('ascii', 'replace').strip()


def open_source(path):
    """an original disc: a folder, a .cue (its first track) or a track 1 image"""
    if os.path.isdir(path): return FolderIso(path)
    if path.lower().endswith('.cue'):
        base = os.path.dirname(os.path.abspath(path))
        for ln in open(path, encoding='utf-8', errors='replace'):
            m = re.match(r'\s*FILE\s+"([^"]+)"', ln) or re.match(r'\s*FILE\s+(\S+)', ln)
            if m: path = os.path.join(base, m.group(1)); break
    return Iso(path)


def patches_folder(path):
    """the Patches folder, given it or the folder above it"""
    p = os.path.normpath(path)
    if os.path.isdir(os.path.join(p, 'Patches')): p = os.path.join(p, 'Patches')
    if not os.path.isdir(os.path.join(p, ITEMS[0])): raise PatchError(f'{path}: no "{ITEMS[0]}" folder: not the translation\'s Patches folder')
    return p


def plan(patches, product, version, art=False):
    """the steps for one disc: [(item, name, kind, path)] in apply order; kind 'whole' or 'dfr'. Only the translation's items,
    only the folders of PRODUCT and of PRODUCT's VERSION. Empty when the translation has nothing for the product."""
    steps = []
    for item in ITEMS + (ART_ITEMS if art else ()):
        root = os.path.join(patches, item, product)
        if not os.path.isdir(root): continue
        found = []
        for d, label in ((root, ''), (os.path.join(root, version), version)):
            if label and not os.path.isdir(d): continue
            for f in sorted(os.listdir(d)):
                p = os.path.join(d, f)
                if os.path.isdir(p):
                    if label == '' and re.fullmatch(r'V\d+\.\d+', f): continue       # another version's folder
                    raise PatchError(f'{p}: a folder the patch format does not have')
                found.append((f, p))
        # per item: whole files first, then the edits
        for f, p in found:
            if not f.upper().endswith('.DFR'): steps.append((item, f, 'whole', p))
        for f, p in found:
            if f.upper().endswith('.DFR'): steps.append((item, f[:-4], 'dfr', p))
    return steps


def parse_dfr(path):
    """[(offset, old bytes, new bytes)] of a .DFR file"""
    out = []
    for n, ln in enumerate(open(path, encoding='utf-8', errors='replace').read().splitlines(), 1):
        ln = ln.split(';', 1)[0].strip()
        if not ln: continue
        try:
            off, old, new = (x.strip() for x in ln.split(','))
            rec = (int(off, 16), bytes.fromhex(old), bytes.fromhex(new))
        except ValueError:
            raise PatchError(f'{path}, line {n}: not an OFFSET,OLD,NEW record: {ln!r}')
        if len(rec[1]) != len(rec[2]): raise PatchError(f'{path}, line {n}: old and new bytes differ in length')
        out.append(rec)
    return out


def apply_steps(steps, read, names):
    """the patched files {name: bytearray}. READ(name) -> the disc's bytes; NAMES: the disc's file names (checked upper-case)"""
    up = {n.upper(): n for n in names}
    data, report = {}, []
    for item, name, kind, path in steps:
        real = up.get(name.upper())
        if real is None: raise PatchError(f'{path}: the disc has no file {name}')
        if kind == 'whole':
            data[real] = bytearray(open(path, 'rb').read()); report.append(f'{item}: {real} replaced ({len(data[real])} bytes)')
            continue
        if real not in data: data[real] = bytearray(read(real))
        b = data[real]
        recs = parse_dfr(path)
        for off, old, new in recs:
            if off + len(old) > len(b) or bytes(b[off:off + len(old)]) != old:
                raise PatchError(f'{real}: edit at 0x{off:X} of {item} expects {old.hex().upper()} but the disc has '
                                 f'{bytes(b[off:off + len(old)]).hex().upper()}: not the disc version this patch is for ({path})')
            b[off:off + len(new)] = new
        report.append(f'{item}: {real} {len(recs)} edits')
    return data, report


def _dir_entries(system, dlba, dsize):
    """{name: offset of its directory record in SYSTEM} (flat directory only)"""
    out, i = {}, dlba * 2048
    end = i + dsize
    while i < end:
        ln = system[i]
        if ln == 0: i = (i // 2048 + 1) * 2048; continue
        nl = system[i + 32]
        name = system[i + 33:i + 33 + nl]
        if name not in (b'\x00', b'\x01'):
            if system[i + 25] & 2: raise PatchError('a subdirectory: not a disc folder layout')
            out[name.decode('ascii', 'replace').split(';')[0]] = i
        i += ln
    return out


def make(source, patches, out, log=print):
    """the installed folder OUT made from SOURCE (an original disc) and the translation's PATCHES folder. Returns a report dict:
    {product, version, steps: [...], patched: [names], moved: [names], files: n}"""
    iso = open_source(source)
    product, version = header(iso)
    patches = patches_folder(patches)
    steps = plan(patches, product, version)
    if not steps: raise PatchError(f'{source}: {product} {version}: the translation has no patches for this disc')
    files = list(iso.walk())
    if any('/' in f['name'] for f in files): raise PatchError(f'{source}: has subdirectories')
    byname = {f['name']: f for f in files}
    data, rep = apply_steps(steps, lambda n: iso.read(byname[n]['lba'], byname[n]['size']), byname)
    log(f'{product} {version}: {len(steps)} patch files, {len(data)} files changed')
    if isinstance(iso, FolderIso): system, nsect = bytearray(iso.system), iso.nsect
    else:
        sys_n = min(f['lba'] for f in files if f['size'])
        system, nsect = bytearray(iso.sector(0, sys_n)), iso.nsect
    root, _, pvd = iso.pvd()
    dlba, dsize = struct.unpack('<I', root[2:6])[0], struct.unpack('<I', root[10:14])[0]
    ents = _dir_entries(system, dlba, dsize)
    # directory: the patched files' sizes; a file past its extent moves to the end of the data track
    cursor, moved, lbas = nsect, [], {}
    for name, b in data.items():
        f = byname[name]
        sec = lambda n: (n + 2047) // 2048
        lba = f['lba']
        if sec(len(b)) > sec(f['size']):
            lba, cursor = cursor, cursor + sec(len(b)); moved.append(name)
        lbas[name] = lba
        o = ents[name]
        system[o + 2:o + 6] = struct.pack('<I', lba); system[o + 6:o + 10] = struct.pack('>I', lba)
        system[o + 10:o + 14] = struct.pack('<I', len(b)); system[o + 14:o + 18] = struct.pack('>I', len(b))
    total = cursor
    for f in files:                       # the audio track's entry (CDDA2): empty at the end of the data track, as the patcher's images have it
        if f['lba'] >= nsect and f['size']:
            o = ents[f['name']]
            system[o + 2:o + 6] = struct.pack('<I', total); system[o + 6:o + 10] = struct.pack('>I', total)
            system[o + 10:o + 18] = bytes(8)
    vs = 16 * 2048 + 80
    system[vs:vs + 4] = struct.pack('<I', total); system[vs + 4:vs + 8] = struct.pack('>I', total)
    os.makedirs(os.path.join(out, '_disc'), exist_ok=True)
    with open(os.path.join(out, '_disc', 'system.bin'), 'wb') as fh: fh.write(system)
    with open(os.path.join(out, 'layout.txt'), 'w', encoding='ascii', newline='\n') as fh:
        fh.write(f'SF3PC-DISC 1\nDATA 1 MODE1/2352 0 {total}\nSYSTEM {len(system) // 2048} _disc/system.bin\nLEADOUT {total}\n')
    with open(os.path.join(out, 'patched.txt'), 'w', encoding='ascii', newline='\n') as fh: fh.write(''.join(n + '\n' for n in sorted(data)))
    n = 0
    for f in sorted(files, key=lambda f: f['lba']):                 # in disc order: one pass over the source
        if f['lba'] >= nsect: continue                              # CDDA2: the audio track's entry, no data here
        dst = os.path.join(out, f['name'])
        if f['name'] in data:
            with open(dst, 'wb') as fh: fh.write(data[f['name']])
        elif isinstance(iso, FolderIso) and _link(os.path.join(iso.path, f['name']), dst): pass
        else:
            with open(dst, 'wb') as fh:
                for o in range(0, f['size'], CHUNK):
                    fh.write(iso.read(f['lba'] + o // 2048, min(CHUNK, f['size'] - o)))
        n += 1
    return {'product': product, 'version': version, 'steps': rep, 'patched': sorted(data), 'moved': moved, 'files': n}


TRANSLATION_CODE = 'SF3TRANS'            # the product code the patcher stamps into a disc it made (not an original)
VERSION = 3                              # of this tool's output: a view made by another is made again


def patch_sig(patches, product, version):
    """a short fingerprint of the patch files that apply to a disc (names, sizes, times): a view is made again when they change"""
    h = hashlib.sha1(f'{VERSION} {product} {version}\n'.encode())
    for item, name, kind, path in plan(patches_folder(patches), product, version):
        st = os.stat(path)
        h.update(f'{item}|{name}|{kind}|{st.st_size}|{st.st_mtime_ns}\n'.encode())
    return h.hexdigest()


def sig_for(source, patches):
    """'' when SOURCE gets no English view from PATCHES (a disc the patcher made, a disc or version of no patches, no patches
    folder), else the fingerprint of the patch files that apply to it: for a cache key that must change with them (tools/builder/workdisc.py)"""
    iso = open_source(source)
    try: product, version = header(iso)
    finally:
        if hasattr(iso.f, 'close'): iso.f.close()
    if product == TRANSLATION_CODE: return ''
    try:
        if not plan(patches_folder(patches), product, version): return ''
        return patch_sig(patches, product, version)
    except PatchError: return ''


def view_for(source, patches, root, log=None):
    """the folder of the English files of the original disc SOURCE (.cue, track 1 or installed folder) made with the translation's
    PATCHES folder, kept in ROOT by what it is made from (made when it is not there; two processes asking at once make it once).
    None when SOURCE is not an original the translation has patches for (a disc the patcher made, or another disc/version of no
    patches): the caller keeps SOURCE as it is."""
    iso = open_source(source)
    product, version = header(iso)
    if product == TRANSLATION_CODE: return None
    try: sig = patch_sig(patches, product, version)
    except PatchError: return None
    if not plan(patches_folder(patches), product, version): return None
    if isinstance(iso, FolderIso): ident = f'{iso.path}|{hashlib.sha1(iso.system).hexdigest()}'
    else:
        st = os.stat(iso.path); ident = f'{os.path.normcase(os.path.abspath(iso.path))}|{st.st_size}|{int(st.st_mtime)}'
    key = hashlib.sha1((ident + sig).encode()).hexdigest()[:20]
    iso.f.close()
    d = os.path.join(root, key)
    if os.path.isfile(os.path.join(d, '.done')): return d
    os.makedirs(root, exist_ok=True)
    lock = d + '.lock'
    import time, shutil
    while True:
        try: os.mkdir(lock); break
        except FileExistsError:
            if os.path.isfile(os.path.join(d, '.done')): return d
            if time.time() - os.path.getmtime(lock) > 3 * 3600: shutil.rmtree(lock, ignore_errors=True)   # a dead maker's
            time.sleep(2)
    try:
        if os.path.isfile(os.path.join(d, '.done')): return d
        tmp = d + '.tmp'
        if os.path.isdir(tmp): shutil.rmtree(tmp)
        make(source, patches, tmp, log=log or (lambda *a: None))
        open(os.path.join(tmp, 'source.txt'), 'w', encoding='utf-8').write(ident.split('|')[0] + '\n')
        open(os.path.join(tmp, '.done'), 'w').close()
        for n in os.listdir(root):                                  # the same source's older views
            p = os.path.join(root, n)
            if os.path.isdir(p) and p != tmp and not n.endswith('.lock') and n != key:
                try:
                    if open(os.path.join(p, 'source.txt'), encoding='utf-8').read().strip() == ident.split('|')[0]: shutil.rmtree(p, ignore_errors=True)
                except OSError: pass
        if os.path.isdir(d): shutil.rmtree(d)
        os.rename(tmp, d)
    finally:
        shutil.rmtree(lock, ignore_errors=True)
    return d


PRODUCTS = {'S1': ('MK-81383',), 'S2': ('GS-9188',), 'S3': ('GS-9203',), 'PD': ('6106979',)}


def make_folder(original, patches, tag, out, log=print):
    """see the module's text: the English files of the original disc ORIGINAL for scenario TAG, made into OUT; returns OUT"""
    product = header(open_source(original))[0]
    if tag not in PRODUCTS: raise PatchError(f'{tag}: not a scenario tag (S1, S2, S3, PD)')
    if product not in PRODUCTS[tag]: raise PatchError(f'{original}: {product} is not the disc of {tag} (expected {PRODUCTS[tag][0]})')
    import shutil
    if os.path.isdir(out): shutil.rmtree(out)
    make(original, patches, out, log=log)
    return out


def patched_files(folder):
    """{name: path} of the files a made folder holds that differ from the original disc's (patched.txt): what a build whose base is
    the original disc must add to it to have the English files (tools/decomp/decomp_image.py). Empty for a folder of another kind"""
    try: names = open(os.path.join(folder, 'patched.txt'), encoding='ascii').read().split()
    except OSError: return {}
    return {n: os.path.join(folder, n) for n in names}


def _link(src, dst):
    try: os.link(src, dst); return True
    except OSError: return False


def _same(a_iso, f, path):
    """True when the image's file F equals the file at PATH"""
    if os.path.getsize(path) != f['size']: return False
    with open(path, 'rb') as fh:
        for o in range(0, f['size'], CHUNK):
            n = min(CHUNK, f['size'] - o)
            if fh.read(n) != a_iso.read(f['lba'] + o // 2048, n): return False
    return True


def compare(folder, image):
    """(names compared, [(name, why)]) of the made FOLDER against the translated IMAGE: every file of the image's walk"""
    fol, img = FolderIso(folder), Iso(image)
    fi = {f['name']: f for f in fol.walk()}
    diffs, n = [], 0
    for f in sorted(img.walk(), key=lambda f: f['lba']):
        if f['name'] not in fi: diffs.append((f['name'], 'not in the made folder')); continue
        if f['lba'] >= img.nsect:
            if f['size']: diffs.append((f['name'], 'image entry past its data track'))
            continue
        if fi[f['name']]['lba'] >= fol.nsect and fi[f['name']]['size']: diffs.append((f['name'], 'made entry past its data track')); continue
        n += 1
        if not _same(img, f, os.path.join(folder, f['name'])): diffs.append((f['name'], 'bytes differ' if os.path.getsize(os.path.join(folder, f['name'])) == f['size'] else f'size {os.path.getsize(os.path.join(folder, f["name"]))} against {f["size"]}'))
    extra = set(fi) - {f['name'] for f in img.walk()}
    diffs += [(x, 'only in the made folder') for x in sorted(extra)]
    return n, diffs


def sysdiff(folder, image):
    """the system sectors (0..15, the disc header and IP.BIN) that differ between the made folder and the translated image"""
    fol, img = FolderIso(folder), Iso(image)
    out = []
    for s in range(16):
        a, b = fol.sector(s), img.sector(s)
        if a != b: out.append((s, [i for i in range(2048) if a[i] != b[i]]))
    return out


def main(argv):
    if len(argv) >= 5 and argv[1] == 'make':
        r = make(argv[2], argv[3], argv[4])
        print(f"{r['product']} {r['version']}: {r['files']} files written, {len(r['patched'])} patched, {len(r['moved'])} moved to the end")
        return 0
    if len(argv) >= 2 and argv[1] == 'prove':
        sys.path.insert(0, os.path.join(HERE, '..', 'text'))
        import x5lib
        args = argv[2:]
        sys.path.append(os.path.join(HERE, '..'))
        import build_paths, tempfile
        out = (os.environ.get('SF3_TPF_OUT') or build_paths.dev_scratch('tpf1_prove')
               or os.path.join(tempfile.gettempdir(), 'tpf1_prove'))
        if '--out' in args: i = args.index('--out'); out = args[i + 1]; del args[i:i + 2]
        tags = args or ['S1', 'S2', 'S3', 'PD']
        pf = os.environ.get('SF3_PATCH_FOLDER') or (x5lib.PROJECT + 'Translator/SF3Translation/SF3PatchWizardV25.1/Patches')
        bad = 0
        for t in tags:
            o = f'{out}/{t}'
            if os.path.isdir(o):
                import shutil; shutil.rmtree(o)
            r = make(x5lib.DISCS[x5lib.ORIGINALS[t]], pf, o)
            n, diffs = compare(o, x5lib.DISCS[t])
            sd = sysdiff(o, x5lib.DISCS[t])
            print(f"{t} ({r['product']} {r['version']}): {n} files compared, {len(diffs)} differ" + ''.join(f'\n   {a}: {b}' for a, b in diffs))
            print('   system sectors that differ (the patcher stamps the disc header): ' + (', '.join(f'{s}: {len(b)} bytes' for s, b in sd) or 'none'))
            bad += len(diffs)
        print('prove: ' + ('IDENTICAL' if not bad else f'{bad} FILES DIFFER'))
        return 1 if bad else 0
    print(__doc__); return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv))
