"""The manifest of a data-only build (27 Nov 2026, SF3PC request 37; tools/decomp/dataonly.py): <image>.dataonly.json, beside
the image and its build record (<image>.sf3sync.json, recipes.write_record).

    {"format": 1, "kind": "sf3sync-data-only",
     "image": "NAME.cue", "record": "NAME.sf3sync.json",         the image (not for a Saturn or an emulator: its code files are
                                                                  stand-ins) and the builder's record, whose build.files /
                                                                  build.stages tell how each code file would be built
     "template": ..., "switches": [...],
     "layout_record": {"sha1": ..., "switches": N},            the layout record the stand-ins were laid out by
     "ids": {"BANK_FILE_S3": N, ...},                          the install's ids (the record's stages' -D flags, the
                                                                  names tools/installer/banks.py ID_FLAGS lists)
     "code_files": {PATH ON THE IMAGE: {"stage", "layout", "stand_in"[, "alias_of"]}},   (a bank's directory lists S3's files
                                                                  again, the same extents: those names say alias_of)
         stand_in: "original"  the bytes the compile started from (an engine module's, a scene file's, S3's SOUND.ENV);
                   "overlay"   a linked overlay (the Campaign select, a Bestiary): zeros for its code, its data block (and
                               banner art) real, at the place the layout record's link map gives (`map` in the build record);
                   "layer"     the scenario layer (_BANKL.BIN): its magic and zeros
     "data_files": {PATH: {"size", "sha1"}}                    every other file of the image: made by the data tools, equal in a
                                                                  normal build of the same inputs (the proof's comparison)
     "known_differences": {PATH: why}}                         data files that are NOT the normal build's, and why (S1's VOICE.DAT is
                                                                  not trimmed)

Everything in "code_files" is code the PC replaces with its own units; nothing in it is to be run. A file not in "code_files"
is data (the bank files, the Campaign select's block, text, models, maps, the ported scenes' data ...), the same bytes a normal
build writes, except the files that name a relinked function's address (the bank step's S1 battle functions, an engine module's
data words): those are listed under "layout_dependent" (the layout record makes them equal too, which the proof checks)."""
import os, sys, json, hashlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
EXT = '.dataonly.json'
ID_FLAGS = ('BANK_FILE_S3', 'BANK_FILE_S1', 'BANK_FILE_S2', 'BANK_FILE_PD', 'CAMPSEL_FILE', 'SPEC_BLOCK_FILE',
            'MON_BANK_FILE', 'FILM_OPEN_N', 'FILM_OPEN_ID0', 'FILM_OPEN_ID1', 'FILM_OPEN_ID2', 'FILM_LOGO_N',
            'FILM_LOGO_ID0', 'FILM_LOGO_ID1', 'FILM_LOGO_ID2', 'BPREP_FILE', 'EMBLEM_FILE')


KNOWN = {'voice': "S1's VOICE.DAT whole (4.6 MiB): a normal build trims it to the nine clips the five Saraband scene files' tables name "
                  "(space_share.voice_census reads those compiled scene functions, which a data-only build doesn't have); the whole file "
                  "is what S1's original scene files, which the PC uses, address"}


def stand_in_kind(stage, layout):
    if stage in ('campsel', 'bestiary_s3', 'bprep_s3', 'emblem_s3') or stage.endswith(('/bestiary', '/bprep', '/emblem')): return 'overlay'
    if stage.startswith('layer'): return 'layer'
    return 'original'


def write(prefix, layout_path, say=print):
    import re
    rec = json.load(open(prefix + '.sf3sync.json', encoding='utf-8'))
    b = rec['build']
    ids = {}
    for st in b['stages'].values():
        for f in st.get('flags', []):
            m = re.match(r'-D(\w+)=(\S+)$', f)
            if m and m.group(1) in ID_FLAGS: ids[m.group(1)] = int(m.group(2), 0)
    code = {n: dict(stage=e['stage'], layout=e['layout'], stand_in=stand_in_kind(e['stage'], e['layout']))
            for n, e in sorted(b['files'].items())}
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import iso
    img = iso.Iso(prefix + ' (Track 1).bin')
    ents = [e for e in img.walk() if not (e.get('dir') or e['name'].endswith('/'))]
    ext = {e['lba']: e['name'] for e in ents if e['name'] in code}            # (a bank's directory lists S3's files again: the same extents)
    for e in ents:
        if e['name'] not in code and e['lba'] in ext:
            code[e['name']] = dict(code[ext[e['lba']]], alias_of=ext[e['lba']])
    # (10 Dec 2026, swg3) Copies of a code file that sit in extents of their own are code too: the bank step writes the S1 directory's
    # copies of the engine modules it edits (S1/X011 ... S1/X045: the same bytes as X011 ... in this image) and a copy of the relinked
    # X022 with the table words written (X022.BIN; its twins _S1X022 / _S2X022 are in the record, a size-equal file). By lba alone they
    # were taken for data files, and a normal build's relinked code then made the compare list them as differences.
    by_base = {}
    for n in code: by_base.setdefault(n.rsplit('/', 1)[-1], n)
    for e in ents:
        n = e['name']
        if n in code or n.endswith('/'): continue
        base = n.rsplit('/', 1)[-1]
        twin = by_base.get(base)
        if twin is not None and code[twin].get('stand_in') == 'original':
            tl = next((x for x in ents if x['name'] == twin), None)
            if tl and tl['size'] == e['size'] and img.read(tl['lba'], tl['size']) == img.read(e['lba'], e['size']):
                code[n] = dict(code[twin], alias_of=twin); continue
        for pre in ('_S1', '_S2'):
            twin = by_base.get(pre + base)
            if twin is not None and re.match(r'X\d{3}\.BIN$', base):
                tl = next((x for x in ents if x['name'] == twin), None)
                if tl and tl['size'] == e['size']: code[n] = dict(code[twin], alias_of=twin); break
    code = dict(sorted(code.items()))
    data = {}
    for e in ents:
        if e['name'] in code: continue
        d = img.read(e['lba'], e['size'])
        data[e['name']] = dict(size=e['size'], sha1=hashlib.sha1(d).hexdigest())
    known = {n: KNOWN['voice'] for n in data if n.endswith('_SF0145.DAT')}
    lay = open(layout_path, 'rb').read()
    out = {'format': 1, 'kind': 'sf3sync-data-only', 'image': os.path.basename(prefix) + '.cue',
           'record': os.path.basename(prefix) + '.sf3sync.json', 'template': rec.get('template'),
           'switches': rec.get('switches'),
           'layout_record': {'sha1': hashlib.sha1(lay).hexdigest(), 'file': os.path.basename(layout_path)},
           'ids': dict(sorted(ids.items())), 'code_files': code, 'data_files': data,
           'known_differences': known}
    with open(prefix + EXT, 'w', encoding='utf-8', newline='\n') as f: json.dump(out, f, indent=0)
    say(f'data-only manifest: {len(code)} code files (stand-ins), {len(data)} data files -> {os.path.basename(prefix)}{EXT}')


if __name__ == '__main__':
    write(sys.argv[1], sys.argv[2])
