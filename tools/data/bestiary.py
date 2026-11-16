"""The HQ Bestiary's build-time data (docs/BESTIARY.md; switch OPT_HQ_BESTIARY): which monsters each chapter lists, in
level order, and the battles each is placed in (its "met" test: the battle-won flags 0x380 + id). Made from the player's
disc data (Work/data, tools/data/extract.py): nothing of the disc's goes into the repository.

    python -I tools/data/bestiary.py [--out DIR]          the data block (bestiary_data.bin) and its listing
    python -I tools/data/bestiary.py mpd [--out DIR] [--image BIN]   S3HONJ.MPD with the bookcase's back showing the
                                                          front's books (texture 30, vertex order 6 5 4 7)

Inputs: Work/data/merged/battle_units.csv and battle_extra_sets.csv (the placement tables and the battles' extra
monster sets: every table and front, reinforcements included), Work/data/S3/scenes.csv (each battle file's battle id),
monsters.csv (levels, for the order), warps.csv (which battle leads into a title card's scene), the player's scene
files (Work/S3/scenes: the copies of the title-card function) and the scene C (decomp/s3/scenes: the cards' numbers).

The block (big-endian; decomp/include/bestiary.h reads it):
  +0 u32 magic 'BSTY'; +4 u8 version 1, u8 chapters, u16 entries
  +8 u8 count[chapters], then (to an even offset) the entries, chapter by chapter:
     u8 monster id, u8 n, u8 battle ids[n] (0x380 + id is the battle's won flag)
The rules (the user's, 15-16 Nov 2026): every monster placed on a battlefield (a battle with an id) that has stats (a
row with HP: not the Ally Dragon's empty one) except barrels (0x5F); same-named monsters with other ids are rows of their own; a chapter lists the monsters first met in its battles
(story order = battle number), by level, then by first appearance (battle, table, slot)."""
import os, sys, re, csv, glob, json, struct, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
PROJECT = os.path.normpath(os.path.join(REPO, '..', '..'))
WORK = os.path.join(PROJECT, 'Work')
DATA = os.path.join(WORK, 'data')
OUT = os.path.join(WORK, 'decomp_build', 'S3', 'bestiary')
SCENE_C = os.path.join(REPO, 'decomp', 's3', 'scenes')

MAGIC = 0x42535459                      # 'BSTY'
VERSION = 1
BARREL = 0x5F
CARD_MODEL = ('X1BARRIE.BIN', 0x06060D28)   # sc_title_card (lib_town3.c): the copy the others are found by
SCENE_BASE = 0x0605E000
# an end card whose scene no battle warps into: the battle it follows in the story (X1Z_AS, chapter 3's end: entered
# from Aspia's scenes; the story order (tools/text/screenplay_sheet.py) has it after battle 310, and chapter 4's card
# (X1S3C4OP) leads on to battle 311)
END_FALLBACK = {'X1Z_AS.BIN': 0x5A}


def rows(*p):
    with open(os.path.join(DATA, *p), encoding='utf-8') as f:
        return list(csv.DictReader(f))


def title_cards():
    """{scene file: (n, end)} of the title-card calls: the function's copies found in the player's scene files by its
    first 48 bytes, each copy's call (two numbers) read from the file's C"""
    sd = os.path.join(WORK, 'S3', 'scenes')
    model = open(os.path.join(sd, CARD_MODEL[0]), 'rb').read()
    sig = model[CARD_MODEL[1] - SCENE_BASE:CARD_MODEL[1] - SCENE_BASE + 48]
    out = {}
    for path in sorted(glob.glob(os.path.join(sd, 'X1*.BIN'))):
        name = os.path.basename(path)
        d = open(path, 'rb').read()
        at = d.find(sig)
        if at < 0: continue
        addr = '%08X' % (SCENE_BASE + at)
        cfile = os.path.join(SCENE_C, name[:-4].lower() + '.c')
        if not os.path.isfile(cfile): continue
        text = open(cfile, encoding='utf-8').read()
        names = {m.group(1) for m in re.finditer(r'#define\s+(\w+)\s+\(\(s32 \(\*\)\(\)\)FN\(0x' + addr + r'\)\)', text, re.I)}
        names |= {m.group(1) for m in re.finditer(r'(?:ORIG|LIB)\([^)]*0x' + addr + r'\)[^(]*?\b(\w+)\s*\(', text, re.I)}
        if name == CARD_MODEL[0]: names.add('sc_title_card')
        pat = r'(?:FN\(0x' + addr + r'\)\)|\b(?:' + '|'.join(map(re.escape, names or {'@'})) + r'))\s*\(\s*(\d+)\s*,\s*(\d+)\s*\)'
        calls = {(int(a), int(b)) for a, b in re.findall(pat, text, re.I)}
        for c in calls: out.setdefault(name, set()).add(c)
    return out


def chapter_ends(cards, scene_rows, warps, battle_of_file):
    """[the battle id each chapter 1-6 ends after], from the end cards: the battle whose win warps into the card's
    scene (the latest when several do), else END_FALLBACK"""
    ends = {}
    for f, calls in cards.items():
        for n, end in calls:
            if not end: continue
            rows_of = {r['row'] for r in scene_rows if r['x1_name'] == f}
            into = [battle_of_file[w['file']] for w in warps if w['scene'] in rows_of and w['file'] in battle_of_file]
            b = max(into) if into else END_FALLBACK.get(f)
            if b is None: sys.exit(f'chapter {n}: its end card ({f}) follows no battle')
            ends[n] = b
    want = list(range(1, max(ends) + 1))
    if sorted(ends) != want: sys.exit(f'end cards for chapters {sorted(ends)}, not {want}')
    out = [ends[n] for n in want]
    if out != sorted(out): sys.exit(f'chapter ends out of order: {out}')
    return out


def build():
    scene_rows = rows('S3', 'scenes.csv')
    battle_of_file = {r['x1_name']: int(r['battle'], 16) for r in scene_rows if int(r['battle'], 16)}
    mons = {int(r['id'], 16): r for r in rows('S3', 'monsters.csv')}
    units = [r for r in rows('merged', 'battle_units.csv') if r['scenario'] == 'S3']
    extra = [r for r in rows('merged', 'battle_extra_sets.csv') if r['scenario'] == 'S3']
    warps = rows('S3', 'warps.csv')
    cards = title_cards()
    ends = chapter_ends(cards, scene_rows, warps, battle_of_file)

    seen = {}                       # monster -> {battles}, and its first (battle, table, slot)
    first = {}
    for r in units:
        b = battle_of_file.get(r['file'])
        u = int(r['unit'], 16)
        if b is None or u >= 0xFF00 or u in (0x5B, BARREL) or int(r['x']) == -1: continue
        if u not in mons or u > 0xFF or not int(mons[u]['max_hp']): continue      # no stats (the Ally Dragon's row)
        seen.setdefault(u, set()).add(b)
        key = (b, int(r['table']), int(r['slot']))
        if u not in first or key < first[u]: first[u] = key
    for r in extra:
        b = battle_of_file.get(r['file'])
        v = int(r['value'], 16)
        u = v & 0xFFF
        if b is None or not (v & 0x1000) or u == BARREL or u not in mons or u > 0xFF or not int(mons[u]['max_hp']):
            continue
        seen.setdefault(u, set()).add(b)
        if u not in first: first[u] = (b, 99, 0)
    chapter = lambda b: 1 + sum(1 for e in ends if b > e)
    nch = len(ends) + 1
    lists = [[] for _ in range(nch)]
    for u, bs in seen.items():
        lists[chapter(first[u][0]) - 1].append(u)
    for k in range(nch):
        lists[k].sort(key=lambda u: (int(mons[u]['level']), first[u], u))
    for k, l in enumerate(lists):
        if len(l) > 255: sys.exit(f'chapter {k + 1}: {len(l)} entries (255 at most)')
    blob = bytearray(struct.pack('>IBBH', MAGIC, VERSION, nch, sum(map(len, lists))))
    blob += bytes(len(l) for l in lists)
    if len(blob) & 1: blob += b'\0'
    for l in lists:
        for u in l:
            bs = sorted(seen[u])
            if any(b > 0x7F for b in bs): sys.exit(f'monster {u:#x}: a battle id past 127')
            blob += bytes([u, len(bs)] + bs)
    if len(blob) & 1: blob += b'\0'
    report = {'chapter_ends': ['%d (0x%02X)' % (300 + e - 0x50, e) for e in ends],
              'title_cards': {f: sorted(c) for f, c in sorted(cards.items())},
              'chapters': [[{'id': '0x%02X' % u, 'name': mons[u]['name'], 'level': int(mons[u]['level']),
                             'battles': ['%d' % (300 + b - 0x50) for b in sorted(seen[u])]} for u in l] for l in lists],
              'bytes': len(blob)}
    return bytes(blob), report


def write_listing(path, report):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('The HQ Bestiary\'s chapters (tools/data/bestiary.py): %d bytes; chapters end after battles %s\n'
                % (report['bytes'], ', '.join(report['chapter_ends'])))
        for k, l in enumerate(report['chapters']):
            f.write('\nChapter %d: %d entries\n' % (k + 1, len(l)))
            for e in l:
                f.write('  %-5s Lv %2d  %-22s battles %s\n' % (e['id'], e['level'], e['name'], ' '.join(e['battles'])))


# ---------------------------------------------------------------------------------------------- the bookcase's back
MPD_BASE = 0x00290000                   # where the map file is read (X002 export 41 mode 2: the whole file, in place)


def bookcase_patch(mpd):
    """[(file offset, bytes)]: the HQ bookcase's back polygon (the model of 5 polygons whose textures are 30, 31, 32,
    31, 31; polygon 1, normal -z, vertices 4 5 6 7) with the vertex order 6 5 4 7 and texture 30 in each of the model's
    eight attribute sets (one per Gouraud table: its PDATA records share the points and polygons)"""
    u32 = lambda o: struct.unpack_from('>I', mpd, o)[0]
    found = {}
    for o in range(0, len(mpd) - 20, 4):
        if u32(o + 12) != 5: continue
        pp, qp, ap = u32(o), u32(o + 8), u32(o + 16)
        if not all(MPD_BASE <= p < MPD_BASE + len(mpd) for p in (pp, qp, ap)): continue
        texs = [struct.unpack_from('>H', mpd, ap - MPD_BASE + 12 * k + 2)[0] for k in range(5)]
        if texs != [30, 31, 32, 31, 31]: continue
        found.setdefault(qp, []).append(ap)
    if len(found) != 1: sys.exit(f'S3HONJ.MPD: {len(found)} bookcase models found, not 1')
    (qp, aps), = found.items()
    verts = qp - MPD_BASE + 20 * 1 + 12
    if mpd[verts:verts + 8] != bytes.fromhex('0004000500060007'):
        sys.exit('S3HONJ.MPD: the bookcase\'s back is not vertices 4 5 6 7')
    if struct.unpack_from('>i', mpd, qp - MPD_BASE + 20 + 8)[0] >= 0:
        sys.exit('S3HONJ.MPD: polygon 1 does not face -z')
    out = [(verts, bytes.fromhex('0006000500040007'))]
    out += [(ap - MPD_BASE + 12 + 2, b'\x00\x1e') for ap in sorted(set(aps))]
    return out


def mpd_main(out, image=None):
    """S3HONJ.MPD read from the player's Scenario 3 image (IMAGE: its Track 1 .bin; default the original disc the data
    tables read, tools/data/common.py), patched, written to OUT"""
    sys.path.insert(0, HERE)
    import common
    b = bytearray(common.Disc('S3', image).read('S3HONJ.MPD'))
    patch = bookcase_patch(bytes(b))
    for o, v in patch: b[o:o + len(v)] = v
    os.makedirs(out, exist_ok=True)
    p = os.path.join(out, 'S3HONJ.MPD')
    open(p, 'wb').write(bytes(b))
    print('%s: %d bytes changed in %d places (%s)' % (p, sum(len(v) for _, v in patch), len(patch),
                                                      ', '.join('0x%X' % o for o, _ in patch)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', nargs='?', default='data', choices=('data', 'mpd'))
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--image', help='mpd: the Scenario 3 image (Track 1 .bin) to read the map from')
    o = ap.parse_args()
    if o.what == 'mpd':
        return mpd_main(o.out, o.image)
    blob, report = build()
    os.makedirs(o.out, exist_ok=True)
    open(os.path.join(o.out, 'bestiary_data.bin'), 'wb').write(blob)
    with open(os.path.join(o.out, 'bestiary_data.json'), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(report, f, indent=1)
    write_listing(os.path.join(o.out, 'bestiary_lists.txt'), report)
    print('bestiary data: %d bytes, %d chapters (%s entries), chapters end after battles %s'
          % (len(blob), len(report['chapters']), '/'.join(str(len(l)) for l in report['chapters']),
             ', '.join(report['chapter_ends'])))


if __name__ == '__main__':
    main()
