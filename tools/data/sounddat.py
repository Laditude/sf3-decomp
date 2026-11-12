"""SOUND.DAT (S2, S3, PD): split by SOUND.ENV's area map into its tone bank, its sequence banks and the DSP program;
the tone and sequence banks go through tones.py and songs.py like any TON or SEQ file, the DSP program stays a machine
blob; the writer rebuilds SOUND.DAT byte for byte (docs/DATA_FORMATS.md §6g).

    python -I tools/data/sounddat.py [--discs S2,S3,PD] [--out DIR]       # the manifest + round trip
    python -I tools/data/sounddat.py --build DIR/<disc>/sound OUTDIR       # rebuild SOUND.DAT

The file: boot loads it whole to sound RAM 0x25A4E040 (docs/MUSIC_AUDIT.md 1.3), and it ends at 0x25A6A800. The 68000
driver finds its parts through the area map at SOUND.ENV +0x7E00: 8-byte entries {kind << 4 | bank, u24 sound-RAM
address, 0, u24 size}, 0xFF ends. Kind 0 is a tone bank, 1 a sequence bank, 2 the DSP program (effect microcode for the
SCSP's DSP, named DELAY.EXB inside); the areas that fall inside SOUND.DAT tile it with no gap:
  S3, PD  DSP 0x4E040 (1,344), tone bank 1 0x4E580 (80,064), SEQ 0 0x61E40 (14,400), SEQ 1 0x65680 (5,440),
          SEQ 2 0x66BC0 (15,424)
  S2      DSP 0x4E040 (1,344), tone bank 1 0x4E580 (78,976), SEQ 0 0x61A00 (5,440), SEQ 1 0x62F40 (13,504),
          SEQ 2 0x66400 (17,408)
S1 has no SOUND.DAT (its banks are separate TON and SEQ files).

The editable form, DIR/<disc>/sound/ (beside the TON and SEQ files' form):
  tones/SOUND.DAT.TONE1/<n>.wav, the rows with file SOUND.DAT.TONE1 in tone_voices/layers/tables.csv  (tones.py)
  songs/SOUND.DAT.SEQ<n>.csv, the rows with file SOUND.DAT.SEQ<n> in songs.csv, song_tempos.csv       (songs.py)
  manifests/SOUND.DAT.json   the machine file: the load address, the areas (name, kind, bank, address, size, from
                             SOUND.ENV) in address order, the DSP program's bytes
An area's bytes past its bank (the zero fill) are the part's tail in the tone or song manifest, as for a whole file.
The writer places every part at its area: a part shorter than its area is filled with zeros, a longer one is refused
(the areas are SOUND.ENV's map: growing one means changing the map and the areas after it, not done here)."""
import os, sys, struct, argparse, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, manifest                                             # noqa: E402
from mpd import b64, unb64                                          # noqa: E402

LOAD_AT = 0x4E040            # SOUND.DAT's sound-RAM address (the boot loader; MUSIC_AUDIT.md 1.3)
AREA_MAP = 0x7E00            # the area map's place in SOUND.ENV
KINDS = {0: 'TONE', 1: 'SEQ', 2: 'DSP'}
NAME = 'SOUND.DAT'


def area_map(env):
    """SOUND.ENV's area map: [dict(kind, bank, addr, size)] in the map's order"""
    out, o = [], AREA_MAP
    while env[o] != 0xFF:
        out.append(dict(kind=env[o] >> 4, bank=env[o] & 15, addr=int.from_bytes(env[o + 1:o + 4], 'big'),
                        size=int.from_bytes(env[o + 5:o + 8], 'big')))
        o += 8
    return out


def split(dat, env):
    """the areas inside SOUND.DAT in address order, each with its name and bytes; they must tile the file"""
    areas = sorted((a for a in area_map(env) if LOAD_AT <= a['addr'] < LOAD_AT + len(dat)), key=lambda a: a['addr'])
    pos = LOAD_AT
    for a in areas:
        if a['addr'] != pos: raise ValueError(f'{NAME}: area at {a["addr"]:#x}, expected {pos:#x}')
        if a['kind'] not in KINDS: raise ValueError(f'{NAME}: area kind {a["kind"]} at {a["addr"]:#x}')
        a['name'] = f'{NAME}.{KINDS[a["kind"]]}{a["bank"]}'
        a['bytes'] = dat[pos - LOAD_AT:pos - LOAD_AT + a['size']]
        pos += a['size']
    if pos != LOAD_AT + len(dat): raise ValueError(f'{NAME}: the areas end at {pos:#x}, the file at {LOAD_AT + len(dat):#x}')
    return areas


def parts(d, kind):
    """{part name: bytes} of a disc's SOUND.DAT areas of one kind (0 tone banks, 1 sequence banks); {} without it"""
    if not d.has(NAME): return {}
    return {a['name']: a['bytes'] for a in split(d.read(NAME), d.read('SOUND.ENV')) if a['kind'] == kind}


# ------------------------------------------------------------------------------------------------ writing
def build(srcdir):
    """SOUND.DAT from its manifest and the tone and song form of its parts (None when the disc has none)"""
    import tones, songs
    p = manifest.path(srcdir, NAME)
    if not os.path.exists(p): return None
    m = manifest.read(p)
    names = {a['name'] for a in m['areas']}
    built = {**tones.build(srcdir, names), **songs.build(srcdir, names)}
    out = bytearray()
    for a in m['areas']:
        if a['addr'] != m['load_address'] + len(out): raise ValueError(f'{a["name"]}: area at {a["addr"]:#x}, the file is at {m["load_address"] + len(out):#x}')
        if 'z' in a: body = unb64(a['z'])
        elif a['name'] in built: body = built[a['name']]
        else: raise ValueError(f'{a["name"]}: no manifest in tones/ or songs/ (run tones.py and songs.py)')
        if len(body) > a['size']:
            raise ValueError(f'{a["name"]}: {len(body):,} bytes, its area in SOUND.ENV holds {a["size"]:,}')
        out += body + bytes(a['size'] - len(body))
    return bytes(out)


# ------------------------------------------------------------------------------------------------ the run
def extract(tag, root):
    d = common.disc(tag)
    if not d.has(NAME): return [f'{tag} {NAME}: none on this disc'], True
    outdir = os.path.join(root, tag, 'sound')
    b = d.read(NAME)
    areas = split(b, d.read('SOUND.ENV'))
    m = dict(format='sound_dat', file=NAME, size=len(b), sha1=hashlib.sha1(b).hexdigest(), load_address=LOAD_AT,
             areas=[])
    for a in areas:
        e = dict(name=a['name'], kind=a['kind'], bank=a['bank'], addr=a['addr'], size=a['size'])
        if a['kind'] == 2: e['z'] = b64(a['bytes'])
        m['areas'].append(e)
    manifest.write(manifest.path(outdir, NAME), m)
    got = build(outdir)
    ok = got == b
    lines = [f'{tag} {NAME}: {len(b):,} bytes, {len(areas)} areas '
             + ', '.join(f'{a["name"][len(NAME) + 1:]} {a["addr"]:#x} ({a["size"]:,})' for a in areas)
             + (': rebuilt byte-identical' if ok else ': DIFFERENT')]
    return lines, ok


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'))
    a = ap.parse_args()
    if a.build:
        b = build(a.build[0])
        if b is None: sys.exit(f'{a.build[0]}: no {NAME} manifest')
        os.makedirs(a.build[1], exist_ok=True)
        with open(os.path.join(a.build[1], NAME), 'wb') as f: f.write(b)
        print(NAME, len(b), hashlib.sha1(b).hexdigest())
        return
    report, ok = [], True
    for tag in a.discs.split(','):
        lines, good = extract(tag, a.out); ok &= good
        print('\n'.join(lines), flush=True); report += lines
    if a.discs == ','.join(common.TAGS):
        with open(os.path.join(a.out, 'sounddat_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('SOUND.DAT: its parts (tones.py, songs.py) + the DSP program -> the file, compared with the disc '
                    '(tools/data/sounddat.py)\n\n' + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
