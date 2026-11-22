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
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))

# switch -> (disc tag, kind, the disc's file names). Kinds: opening (the title's film), logo (the Sega logo film before
# it), ending (the ending scene's films). S2 has no ending film; S2's SEGALOGO.CPK is byte for byte S3's (ENGINE_NOTES)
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


def chosen(switches, kind):
    """the film switches of KIND that are on, in ORDER (switches: names, or {name: value})"""
    on = {s.split('=')[0] for s in switches if not s.endswith('=0')} if not isinstance(switches, dict) else \
        {k for k, v in switches.items() if str(v) not in ('0', '')}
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


def placement(switches, out_dir, discs=None):
    """the title's films as files: ({S3 name: path} replaced in S3's places, {image name: path} added at their own ids,
    [report lines]). With no opening (or no logo) chosen nothing replaces S3's file: X002's pick plays none"""
    replace, add, rep = {}, {}, []
    for kind in ('opening', 'logo'):
        ch = chosen(switches, kind)
        if not ch:
            rep.append(f'films: no {kind} chosen: none plays (OPT_FILM_PICK)'); continue
        tag, _, names = FILMS[ch[0]]
        if not (tag == 'S3' and PLACE[kind][0] == names[0]):
            replace[PLACE[kind][0]] = write(tag, names[0], out_dir, discs=discs)
        rep.append(f'films: {kind} {ch[0]} ({tag} {names[0]}) in S3\'s place {PLACE[kind][0]} (file {PLACE[kind][1]:#x})')
    for name, s, kind in extras(switches):
        tag, _, names = FILMS[s]
        add[name] = write(tag, names[0], out_dir, f'{tag}_{names[0]}', discs)
        rep.append(f'films: {kind} {s} ({tag} {names[0]}) as {name}')
    if pick_needed(switches): rep.append('films: X002 picks at random: ' + ' '.join(pick_flags(switches)[1:]))
    return replace, add, rep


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
