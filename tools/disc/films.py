"""The films (20 Nov 2026; docs/DECISIONS.md "Campaigns, titles and films"; the builder's Films section, catalog
core/films/): each scenario's opening film, Sega logo film and ending film(s), read from the player's discs at build
time (nothing ships), and where a build puts them.

The title routine (X002 export 71, decomp/s3/x002.c x002_opening) plays file 0x1AD (SEGALOGO.CPK, the Sega logo; not on
the first run after power-on) and then file 0xC8 (F33OP.CPK, the opening film), then loads file 0x191 (LOGO.SPR, the
title's logo picture). S1's and S2's own X002 do the same with their own files (docs/ENGINE_NOTES.md, "S1's and S2's
boot, new game, title return and title routine"). So a build places:
- the first opening chosen (S1, S2, S3 order) in S3's place 0xC8 and the first logo chosen in 0x1AD: with one of each,
  the engine plays them as it is (no code changed);
- any further openings and logos at their own file ids (FIRST_ID ...: the Definitive Standalones' ids after the
  monster bank's), and X002 is built with OPT_FILM_PICK: one opening and one logo picked at random each time
  (FILM_OPEN_ID0.., FILM_LOGO_ID0..); none chosen, none played.
LOGO.SPR is not a film: a Definitive Standalone S1 / S2 always takes its own (its title is its own: banks_build image).
The ending films are played by the scenario's ending scene, not the title (FILM_END_S1: S1's X1ENDING plays END01-END33;
FILM_END_S3: S3's ending plays F33ED.CPK); in the Synchronology only S3's ending film plays (the user, 20 Nov 2026).

    python -I tools/disc/films.py list [--disc TAG]...   the films each disc has (name, file id, bytes)
"""
import os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))

# switch -> (disc tag, kind, the disc's file names). Kinds: opening (the title's film), logo (the Sega logo film before
# it), ending (the ending scene's films). S2's ending film (EDCPK.DAT, file 0x78 on its own disc) is on no build: banks_build.end_table_cut_s2 cuts its table; S2's SEGALOGO.CPK is byte for byte S3's (ENGINE_NOTES)
FILMS = {
    'FILM_OPEN_S1': ('S1', 'opening', ('F3.CPK',)),
    'FILM_OPEN_S2': ('S2', 'opening', ('F32OP.CPK',)),
    'FILM_OPEN_S3': ('S3', 'opening', ('F33OP.CPK',)),
    'FILM_LOGO_S1': ('S1', 'logo', ('SEGALOGO.CPK',)),
    'FILM_LOGO_S2': ('S2', 'logo', ('SEGALOGO.CPK',)),
    'FILM_LOGO_S3': ('S3', 'logo', ('SEGALOGO.CPK',)),
    'FILM_END_S1': ('S1', 'ending', tuple(f'END{k:02d}.CPK' for k in range(1, 34))),
    'FILM_END_S3': ('S3', 'ending', ('F33ED.CPK',)),
}
ORDER = ('S1', 'S2', 'S3')                         # the first chosen of a kind takes S3's place
PLACE = {'opening': ('F33OP.CPK', 0xC8), 'logo': ('SEGALOGO.CPK', 0x1AD)}   # S3's files the title routine plays
TITLE_LOGO = ('LOGO.SPR', 0x191)                   # the title's logo picture (not a film)
EXTRA = {'opening': '_FOPEN%d.CPK', 'logo': '_FLOGO%d.CPK'}     # the further ones' names on the image (k = 2, 3)
FIRST_ID = 1202                                    # their ids on a Definitive Standalone S1 / S2: after the specials
                                                   # block's (1200) and the monster bank's (1201), banks_build.FILM_ID
SWITCHES = tuple(FILMS)

# Compact films and No FMV (26 Nov 2026; docs/DECISIONS.md round 35: "b - compact versions used only if no disc space. A
# 'No FMV' option can be ticked. These should be automated but overridable"). A film switch's value is its form: FILM_OPEN_S3
# (or =1) the disc's own film, FILM_OPEN_S3=2 a compact copy tools/video/cinepak.py re-encodes from it at build time (same
# container, frame times, audio chunks and strip layout, so the player decodes it unchanged: smaller blocks, more skips).
# FILM_NONE (the item "No FMV") drops every film: nothing is placed, X002's pick plays none (OPT_FILM_PICK, none chosen), and
# S3's three files are tiny placeholder clips (tools/video/film.py) for the builds that don't take the pick (the Scenario 3
# recipes), the ending's clips close together (the X1ENDING offsets, options.h FILM_END_OFS1..7).
NONE_SWITCH = 'FILM_NONE'
FORM_COMPACT = 2
# original sizes (bytes; ENGINE_NOTES, read from the discs 20 Nov 2026) and what the compact encode measured (26 Nov 2026,
# lam 90, key frames every 15: docs/ENGINEERING_LOG.md); S1's ending is 32 clips
SIZES = {'FILM_OPEN_S1': 27426580, 'FILM_OPEN_S2': 24029784, 'FILM_OPEN_S3': 27917508, 'FILM_LOGO_S1': 1424496,
         'FILM_LOGO_S2': 623320, 'FILM_LOGO_S3': 623320, 'FILM_END_S1': 61167372, 'FILM_END_S3': 170921984}
COMPACT_SIZES = {'FILM_OPEN_S1': 15548416, 'FILM_OPEN_S2': 15144960, 'FILM_OPEN_S3': 13584384, 'FILM_END_S3': 49006592, 'FILM_END_S1': 20127744}     # measured
COMPACT_RATIO = {'FILM_OPEN_S1': 0.50, 'FILM_OPEN_S2': 0.50, 'FILM_END_S1': 0.40}   # until measured
LAM, KEY = 90.0, 15                                # the encoder's settings (tools/video/cinepak.py Params)


def size_of(name, compact=False):
    """bytes of film switch NAME's file(s) on the disc, or what its compact copy comes to (a measured figure, else a ratio);
    logos are not compacted (under 1.5 MB)"""
    if not compact or name.startswith('FILM_LOGO'): return SIZES[name]
    return COMPACT_SIZES.get(name) or int(SIZES[name] * COMPACT_RATIO[name])


def _on(switches):
    return {s.split('=')[0] for s in switches if not s.endswith('=0')} if not isinstance(switches, dict) else \
        {k for k, v in switches.items() if str(v) not in ('0', '')}


def form_of(switches, name):
    """1 original or 2 compact for film switch NAME among SWITCHES (names, or {name: value})"""
    if isinstance(switches, dict): v = str(switches.get(name, '1'))
    else: v = next((x.split('=')[1] for x in switches if x.split('=')[0] == name and '=' in x), '1')
    return FORM_COMPACT if v == str(FORM_COMPACT) else 1


def no_fmv(switches):
    """the No FMV item is on"""
    return NONE_SWITCH in _on(switches)


def chosen(switches, kind):
    """the film switches of KIND that are on, in ORDER (switches: names, or {name: value})"""
    if no_fmv(switches): return []
    on = _on(switches)
    return [s for d in ORDER for s, (tag, k, _) in FILMS.items() if k == kind and tag == d and s in on]


def extras(switches):
    """[(image name, switch, kind)] of the openings and logos past the first of each (their own file ids, FIRST_ID on)"""
    out = []
    for kind in ('opening', 'logo'):
        for k, s in enumerate(chosen(switches, kind)[1:], 2):
            out.append((EXTRA[kind] % k, s, kind))
    return out


def pick_needed(switches):
    """X002 needs OPT_FILM_PICK: the openings or the logos chosen are not exactly one each"""
    return len(chosen(switches, 'opening')) != 1 or len(chosen(switches, 'logo')) != 1


def pick_flags(switches, first_id=FIRST_ID):
    """the compiler flags X002's random pick takes (none when the engine's own choice works): OPT_FILM_PICK and the ids,
    the first of a kind in S3's place, the others at FIRST_ID on in extras() order"""
    if not pick_needed(switches): return []
    ids = {name: first_id + k for k, (name, _, _) in enumerate(extras(switches))}
    out = ['-DOPT_FILM_PICK=1']
    for kind, tag in (('opening', 'OPEN'), ('logo', 'LOGO')):
        ch = chosen(switches, kind)
        lst = ([PLACE[kind][1]] if ch else []) + [ids[EXTRA[kind] % k] for k in range(2, len(ch) + 1)]
        out += [f'-DFILM_{tag}_N={len(lst)}'] + [f'-DFILM_{tag}_ID{k}={lst[k] if k < len(lst) else 0}' for k in range(3)]
    return out


# S1's ending (23 Nov 2026): X1ENDING plays the clips END01-END33.CPK (S1 file ids 0x78-0x98) in a table of 32 (file id,
# parameter) pairs ended by -1 (END23, 0x8E, is in no pair: S1 never plays it). The Standalone puts the 32 played on the
# image under their own names (END_AT) and its bank file's map names them by S1's ids (END_ID0 + n - 1)
END_ID0 = 0x78
END_PLAYED = tuple(n for n in range(1, 34) if n != 23)
END_AT = '_FEND%02d.CPK'


def end_names():
    """[(S1 file name, image name)] of the ending clips a Standalone S1 carries with FILM_END_S1"""
    return [(f'END{n:02d}.CPK', END_AT % n) for n in END_PLAYED]


def end_table(data):
    """(offset, [(file id, parameter)]) of the clip table in X1ENDING's data: 32 pairs ended by an id of -1, the ids all
    S1's (0x78-0x98: the disc's file) or all one word (the port's file, which has one placeholder id in every pair)"""
    import struct
    n = len(END_PLAYED)
    for o in range(0, len(data) - 8 * n - 4, 4):
        if struct.unpack_from('>i', data, o + 8 * n)[0] != -1: continue
        ids = [struct.unpack_from('>I', data, o + 8 * k)[0] for k in range(n)]
        if (all(END_ID0 <= v < END_ID0 + 33 for v in ids) and len(set(ids)) == n) or (len(set(ids)) == 1 and ids[0] > 0x100):
            return o, [struct.unpack_from('>II', data, o + 8 * k) for k in range(n)]
    return None


def disc_file(tag, name, discs=None):
    """the bytes of NAME on the player's disc TAG (DISCS {tag: image path}, else x5lib's: SF3_DISCS when the builder
    runs it)"""
    import x5lib
    src = (discs or {}).get(tag) or tag
    if src.lower().endswith('.cue'): src = x5lib.track1(src)
    iso, files = x5lib.disc_files(src)
    f = next((f for f in files if f['name'] == name), None)
    if f is None: raise SystemExit(f'{name}: not on the {tag} disc ({x5lib.DISCS.get(src, src)})')
    return iso.read(f['lba'], f['size'])


def write(tag, name, out_dir, as_name=None, discs=None):
    """NAME from disc TAG written to OUT_DIR/<AS_NAME or tag_NAME>; returns the path"""
    os.makedirs(out_dir, exist_ok=True)
    p = os.path.join(out_dir, as_name or f'{tag}_{name}')
    data = disc_file(tag, name, discs)
    if not (os.path.isfile(p) and os.path.getsize(p) == len(data)):
        open(p, 'wb').write(data)
    return p


def tools_stamp():
    """what the compact copies depend on: the encoder's code and settings (a cached copy is reused while they are the same).
    The code is tools/video/cinepak.py AND every project module it imports (tools/cachestamp.py's closure): the FILM container
    classes may move to another file, as tools/video/cinepak_lite.py does on bprep-film-3, and the copy then changes with a
    file cinepak.py's own text doesn't show (3 Dec 2026: the key held cinepak.py alone). Contents, not history"""
    import hashlib
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    try:
        import cachestamp
        files = cachestamp.closure(['tools/video/cinepak.py'])
    except Exception: files = ['tools/video/cinepak.py']
    h = hashlib.sha1()
    for f in sorted(set(files) | {'tools/video/cinepak.py'}):
        h.update(f.encode()); h.update(open(os.path.join(ROOT, f), 'rb').read().replace(b'\r\n', b'\n'))
    h.update(f'{LAM}/{KEY}'.encode())
    return h.hexdigest()[:12]


def clip_offsets(raw):
    """the sector offsets of the FILM clips in a file (the ending's clips are joined on sector boundaries)"""
    import struct
    out, o = [], 0
    while o < len(raw):
        if raw[o:o + 4] != b'FILM':
            o += 2048; continue
        out.append(o // 2048)
        hl = struct.unpack_from('>I', raw, o + 4)[0]
        n = struct.unpack_from('>I', raw, o + 16 + 32 + 12)[0]
        ent = [struct.unpack_from('>II', raw, o + 16 + 32 + 16 + 16 * i) for i in range(n)]
        o += (max(a + b for a, b in ent) + hl + 2047) // 2048 * 2048
    return out


CACHE_ROOT = None     # a folder for the compact copies kept between builds (the builder sets it: recipes.films_mod); else SF3_BUILD_CACHE


def compact_cache(out_dir):
    """where the compact copies are kept: <the build cache folder>/films_compact (30 Nov 2026: shared by every build; before,
    <the build's own banks folder>/films_compact, which each build deleted with its work folder and so compacted again, 4-5
    minutes of CPU and the disc's 163 MiB written twice), else beside OUT_DIR's parent when there is no cache (off, or a
    timing run: SF3_BUILD_FRESH=1)"""
    v = (CACHE_ROOT or os.environ.get('SF3_BUILD_CACHE', '')).strip()
    if os.environ.get('SF3_BUILD_FRESH') == '1' or v.lower() in ('off', '0', 'no', 'none'): v = ''
    return os.path.join(v, 'films_compact') if v else os.path.join(os.path.dirname(os.path.abspath(out_dir)), 'films_compact')


def compact_file(tag, name, out_dir, as_name=None, discs=None, log=print):
    """the compact copy of NAME from disc TAG, kept in compact_cache(OUT_DIR) under a name made of the source file's SHA-1
    and the encoder's stamp (so it is reused while the source and the encoder are the same, whatever build asks); returns the
    path. Runs tools/video/cinepak.py in its own Python (numpy is a user-site package: not under -I). The source is read
    once and written out only when the copy has to be made (it was written beside the copy every time)"""
    import subprocess, hashlib
    d = compact_cache(out_dir); os.makedirs(d, exist_ok=True)
    data = disc_file(tag, name, discs)
    key = hashlib.sha1(data).hexdigest()[:16] + '-' + tools_stamp()
    dst = os.path.join(d, f'{tag}_{name}.{key}')
    if os.path.isfile(dst) and os.path.getsize(dst) > 0:
        os.utime(dst); return dst
    log(f'films: compacting {tag} {name} ({len(data) / 2**20:,.1f} MiB; tools/video/cinepak.py)')
    tmp = f'{dst}.{os.getpid()}'
    with open(tmp + '.src', 'wb') as f: f.write(data)
    del data
    try:
        # (21 Dec 2026, sat1) imported, not run as a script: a Python with a ._pth file (the embeddable package SF3PC's setup
        # ships) puts no script's own folder on sys.path, and cinepak.py imports cinepak_lite from beside it. Its folder goes
        # first and its main() runs (the encoder's files and the film cache's key are unchanged)
        boot = 'import sys; sys.path.insert(0, sys.argv.pop(1)); import cinepak; cinepak.main()'
        r = subprocess.run([sys.executable, '-c', boot, os.path.join(ROOT, 'tools', 'video'), 'compact', tmp + '.src', tmp + '.part',
                            '--lam', str(LAM), '--key', str(KEY), '--workers', str(min(4, os.cpu_count() or 1))],
                           capture_output=True, text=True)
        if r.returncode: raise SystemExit(f'compact films: the encoder failed on {name} (needs numpy: pip install numpy): {r.stderr[-400:]}')
        os.replace(tmp + '.part', dst)
    finally:
        for x in (tmp + '.src', tmp + '.part'):
            if os.path.exists(x): os.remove(x)
    for x in os.listdir(d):                         # an older copy of the same file (another source or encoder) goes, unless a
        q = os.path.join(d, x)                      # build running now may still use it (touched in the last day)
        if x.startswith(f'{tag}_{name}.') and q != dst and x.count('.') == 2 and time.time() - os.path.getmtime(q) > 86400:
            try: os.remove(q)
            except OSError: pass
    return dst


def placeholder(kind):
    """a tiny black clip file of KIND ('opening', 'logo', 'ending' (S3's, 8 clips), 'clip' (S1's ending clips)) ->
    (bytes, sector offsets of its clips); tools/video/film.py (generated: nothing from a disc)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'video'))
    import film
    if kind == 'ending': return film.concat([film.film(240, 112, 2997, 0.1, 0) for _ in range(8)])
    if kind == 'clip': return film.film(160, 112, 2997, 0.1, 0), [0]
    return film.film(320, 224, 600, 0.1, 0), [0]


END_SCENE = 'X1ENDING'          # S3's scene file that plays the ending's clips at FILM_END_OFS1..7


def end_rebuilt(switches):
    """True when S3's ending file isn't the disc's (the compact copy, or No FMV's placeholder): its scene file END_SCENE
    must then be rebuilt with end_flags. (26 Nov 2026) No C tests these switches, so option_index doesn't list X1ENDING
    under them: the builders add it themselves (recipes.switch_scenes, banks_build.all_s3_scenes); before, every image
    kept the option-off X1ENDING with the disc's offsets (films_end_compact5: clips 2-3 opened inside other clips' data,
    4-7 past the file's end, where the player plays the file's first clip again)"""
    return no_fmv(switches) or ('FILM_END_S3' in _on(switches) and form_of(switches, 'FILM_END_S3') == FORM_COMPACT)


def end_offsets(switches, out_dir, discs=None):
    """the sector offsets (8 clips) S3's ending plays at when its file isn't the disc's: the compact copy's, or the
    placeholder's under No FMV; None when the ending is the disc's own (or isn't S3's)"""
    if not end_rebuilt(switches): return None
    if no_fmv(switches): return placeholder('ending')[1]
    return clip_offsets(open(compact_file('S3', 'F33ED.CPK', out_dir, discs=discs), 'rb').read())


def end_flags(switches, out_dir, discs=None):
    """the compiler flags X1ENDING needs for those offsets (-DFILM_END_OFS1..7; none for the disc's own ending)"""
    offs = end_offsets(switches, out_dir, discs)
    return [] if offs is None else [f'-DFILM_END_OFS{k}={offs[k]}' for k in range(1, 8)]


def placement(switches, out_dir, discs=None):
    """the title's films as files: ({S3 name: path} replaced in S3's places, {image name: path} added at their own ids,
    [report lines]). With no opening (or no logo) chosen nothing replaces S3's file: X002's pick plays none. A film
    switched to the compact form (FILM_x=2) is the re-encoded copy; No FMV puts S3's three files as tiny placeholders
    (the ending's offsets: end_flags)"""
    replace, add, rep = {}, {}, []
    if no_fmv(switches):
        d = os.path.join(out_dir, 'placeholders'); os.makedirs(d, exist_ok=True)
        for name, kind in (('F33OP.CPK', 'opening'), ('SEGALOGO.CPK', 'logo'), ('F33ED.CPK', 'ending')):
            p = os.path.join(d, name); open(p, 'wb').write(placeholder(kind)[0]); replace[name] = p
        rep.append("films: No FMV: no film is placed; S3's opening, Sega logo and ending files are tiny black placeholder clips "
                   "(X002 plays none where it picks; where it doesn't, they end in a tenth of a second)")
        return replace, add, rep
    cp = lambda sw: form_of(switches, sw) == FORM_COMPACT and not sw.startswith('FILM_LOGO')
    def put(tag, name, as_name, sw):
        return compact_file(tag, name, out_dir, as_name, discs) if cp(sw) else write(tag, name, out_dir, as_name, discs)
    for kind in ('opening', 'logo'):
        ch = chosen(switches, kind)
        if not ch:
            rep.append(f'films: no {kind} chosen: none plays (OPT_FILM_PICK)'); continue
        tag, _, names = FILMS[ch[0]]
        if not (tag == 'S3' and PLACE[kind][0] == names[0] and not cp(ch[0])):
            replace[PLACE[kind][0]] = put(tag, names[0], PLACE[kind][0] if cp(ch[0]) else None, ch[0])
        rep.append(f'films: {kind} {ch[0]} ({tag} {names[0]}{", compact" if cp(ch[0]) else ""}) '
                   f"in S3's place {PLACE[kind][0]} (file {PLACE[kind][1]:#x})")
    for name, s, kind in extras(switches):
        tag, _, names = FILMS[s]
        add[name] = put(tag, names[0], name if cp(s) else f'{tag}_{names[0]}', s)
        rep.append(f'films: {kind} {s} ({tag} {names[0]}{", compact" if cp(s) else ""}) as {name}')
    if pick_needed(switches): rep.append('films: X002 picks at random: ' + ' '.join(pick_flags(switches)[1:]))
    if 'FILM_END_S3' in _on(switches) and cp('FILM_END_S3'):
        replace['F33ED.CPK'] = compact_file('S3', 'F33ED.CPK', out_dir, discs=discs)
        rep.append(f"films: S3's ending F33ED.CPK compact ({os.path.getsize(replace['F33ED.CPK']) / 2**20:,.1f} MiB, clips at "
                   f'sectors {end_offsets(switches, out_dir, discs)}: X1ENDING built with them)')
    return replace, add, rep


def end_clip(switches, tag, name, out_dir, as_name, discs=None):
    """S1's ending clip NAME (one of END01-END33.CPK) as the build places it: the disc's, the compact copy, or No FMV's
    placeholder"""
    if no_fmv(switches):
        p = os.path.join(out_dir, as_name); os.makedirs(out_dir, exist_ok=True); open(p, 'wb').write(placeholder('clip')[0]); return p
    if form_of(switches, 'FILM_END_S1') == FORM_COMPACT: return compact_file(tag, name, out_dir, as_name, discs)
    return write(tag, name, out_dir, as_name, discs)


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['list'])
    ap.add_argument('--disc', action='append', default=[])
    a = ap.parse_args()
    import x5lib
    for tag in a.disc or ['S1', 'S2', 'S3', 'PD']:
        iso, files = x5lib.disc_files(tag)
        print(tag, ', '.join(f'{f["name"]} {f["dirindex"]:#x} {f["size"]}' for f in files
                             if f['name'].endswith('.CPK') or f['name'] == TITLE_LOGO[0]))


if __name__ == '__main__':
    main()
