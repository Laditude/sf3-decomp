"""The HQ Bestiary's build-time data (docs/BESTIARY.md; switch OPT_HQ_BESTIARY): which monsters each chapter lists, in
level or name order, and the battles each is placed in (its "met" test: the battle-won flags 0x380 + id). Made from the
player's disc data (Work/data, tools/data/extract.py): nothing of the disc's goes into the repository.

    python -I tools/data/bestiary.py [--scenario S] [--out DIR] [--order level|name]
                                                                          the data block (bestiary_data.bin) and its
                                                                          listing
    python -I tools/data/bestiary.py mpd [--scenario S] [--out DIR] [--image BIN | --src FILE] [--donor BIN] [--plain]
                                                                          the HQ map (S3HONJ.MPD, S2's S2HONJ.MPD)
                                                                          with the bookcase's back showing the
                                                                          front's books (texture 30, vertex order
                                                                          6 5 4 7); S1's HONJIN.MPD with S3's bookcase
                                                                          put in (from the S3 disc, or DONOR's
                                                                          Track 1 .bin): s1_hq_map()

S: S3 (the default), S2, S1 or PD: each scenario's own battles, monsters and title cards (its own numbers: the
monster ids of its bank, its battle ids, which the Definitive editions keep, SCENARIO_BANKS.md 2). DIR defaults to
Work/decomp_build/<S>/bestiary. --order: a chapter's entries alphabetically by the name the Bestiary shows (every
scenario's default: the user, 16 Nov 2026 for S1, "Chapter lists should be ordered alphabetically", and 17 Nov 2026 for
S3, S2 and the PD, "Move to alphabetical") or by level.

Inputs: Work/data/merged/battle_units.csv and battle_extra_sets.csv (the placement tables and the battles' extra
monster sets: every table and front, reinforcements included), Work/data/<S>/scenes.csv (each battle file's battle ids:
S2's Ruins floors share a file, so a file may have several), monsters.csv (levels, for the order), warps.csv (which
battle leads into a title card's scene), the player's scene files (S3: Work/S3/scenes; the others:
Work/decomp_build/<S>/originals: the copies of the title-card function), the scene C (decomp/<s>/scenes: the cards'
numbers) and, for S2, its X012 (Work/S2/X012.BIN: the Ruins' per-floor monster swaps, monster_swaps()).

The block (big-endian; decomp/include/bestiary.h reads it):
  +0 u32 magic 'BSTY'; +4 u8 version 1, u8 chapters, u16 entries
  +8 u8 count[chapters], then (to an even offset) the entries, chapter by chapter:
     u8 monster id, u8 n, u8 battle ids[n] (0x380 + id is the battle's won flag)
The rules (the user's, 15-16 Nov 2026): every monster placed on a battlefield (a battle with an id) that has stats (a
row with HP: not the Ally Dragon's empty one) except barrels (0x5F); same-named monsters with other ids are rows of their own; a chapter lists the monsters first met in its battles
(story order = battle number), by level, then by first appearance (battle, table, slot); in name order by the name
(case ignored), then as the level order. A monster no battle places is not listed (S1: 35 of its 142 rows, 30 of them
level 0; docs/BESTIARY.md "S1"). No scene's code makes a monster outside the placement tables (WIDE_MONSTER_IDS.md: the
monster init has no scene caller; S1's scene C writes no monster id), and S1's engine swaps none by battle (S2's does:
monster_swaps)."""
import os, sys, re, csv, glob, json, struct, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
PROJECT = os.path.normpath(os.path.join(REPO, '..', '..'))
WORK = os.environ.get('SF3_WORK') or os.path.join(PROJECT, 'Work')       # (SF3_WORK: the builder's runs, 22 Nov 2026)
DATA = os.path.join(WORK, 'data')

MAGIC = 0x42535459                      # 'BSTY'
VERSION = 1
BARREL = 0x5F
SCENE_BASE = 0x0605E000
# per scenario: the title-card function's copy the others are found by (S3: sc_title_card, lib_town3.c; S2, S1, the
# PD: the scene library's copy that loads the cards' file in 0xD800-byte parts), the battle ids' main range and its
# first battle's number (S3 0x51 = 301 ... the ids' order is the story's), an end card whose scene no battle warps into
# (the battle it follows in the story), the HQ map, and the order of a chapter's entries (ORDERS, 'name' when not given;
# --order overrides): every scenario's lists in name order (the user, 16 Nov 2026 for S1: "Chapter lists should be
# ordered alphabetically"; 17 Nov 2026 for S3, S2 and the PD: "Move to alphabetical")
SCENARIOS = {
    # X1Z_AS: chapter 3's end, entered from Aspia's scenes; the story order (tools/text/screenplay_sheet.py) has it
    # after battle 310, and chapter 4's card (X1S3C4OP) leads on to battle 311
    'S3': dict(card=('X1BARRIE.BIN', 0x06060D28), first=0x51, last=0x77, number=301, fallback={'X1Z_AS.BIN': 0x5A},
               hq='S3HONJ.MPD'),
    'S2': dict(card=('X1BTL215.BIN', 0x060633A8), first=0x29, last=0x4F, number=201, fallback={}, hq='S2HONJ.MPD'),
    # S1's HQ map has no bookcase: S3's is put in (s1_hq_map; the user, 16 Nov 2026)
    'S1': dict(card=('X1ASPI_H.BIN', 0x0605F044), first=0x01, last=0x21, number=101, fallback={}, hq='HONJIN.MPD'),
    'PD': dict(card=('X1OPMOV.BIN', 0x0605F3AC), first=None, last=None, number=None, fallback={}, hq=None),
}
ORDERS = ('level', 'name')              # a chapter's entries: by level, or by the name shown (then as by level)


def out_dir(scen):
    return os.path.join(WORK, 'decomp_build', scen, 'bestiary')


def rows(*p):
    with open(os.path.join(DATA, *p), encoding='utf-8') as f:
        return list(csv.DictReader(f))


def label(scen, b):
    """a battle id as the player knows it: S3's 0x51 is battle 301; an id outside the main range (S1's 0x79-0x7B, the
    PD's) as its id"""
    sc = SCENARIOS[scen]
    if sc['first'] is not None and sc['first'] <= b <= sc['last']: return '%d' % (sc['number'] + b - sc['first'])
    return 'id 0x%02X' % b


def scene_dir(scen):
    return os.path.join(WORK, 'S3', 'scenes') if scen == 'S3' else os.path.join(WORK, 'decomp_build', scen, 'originals')


def title_cards(scen):
    """{scene file: (n, end)} of the title-card calls: the function's copies found in the player's scene files by its
    first 48 bytes, each copy's call (two numbers) read from the file's C"""
    sd, model_at = scene_dir(scen), SCENARIOS[scen]['card']
    scene_c = os.path.join(REPO, 'decomp', scen.lower(), 'scenes')
    model = open(os.path.join(sd, model_at[0]), 'rb').read()
    sig = model[model_at[1] - SCENE_BASE:model_at[1] - SCENE_BASE + 48]
    out = {}
    for path in sorted(glob.glob(os.path.join(sd, 'X1*.BIN'))):
        name = os.path.basename(path)
        d = open(path, 'rb').read()
        at = d.find(sig)
        if at < 0: continue
        addr = '%08X' % (SCENE_BASE + at)
        cfile = os.path.join(scene_c, name[:-4].lower() + '.c')
        if not os.path.isfile(cfile): continue
        text = open(cfile, encoding='utf-8').read()
        names = {m.group(1) for m in re.finditer(r'#define\s+(\w+)\s+\(\(s32 \(\*\)\(\)\)FN\(0x' + addr + r'\)\)', text, re.I)}
        names |= {m.group(1) for m in re.finditer(r'(?:ORIG|LIB)\([^)]*0x' + addr + r'\)[^(]*?\b(\w+)\s*\(', text, re.I)}
        if name == model_at[0] and scen == 'S3': names.add('sc_title_card')
        pat = r'(?:FN\(0x' + addr + r'\)\)|\b(?:' + '|'.join(map(re.escape, names or {'@'})) + r'))\s*\(\s*(\d+)\s*,\s*(\d+)\s*\)'
        calls = {(int(a), int(b)) for a, b in re.findall(pat, text, re.I)}
        for c in calls: out.setdefault(name, set()).add(c)
    return out


def card_battle(scen, f, scene_rows, warps, battles_of_file):
    """the battle an end card (in scene file F) follows: F's own battle when F is a battle file (S1 105 and 124, S2
    215 show it in the battle's file); else the battle whose win warps into the card's scene (the latest when several
    do: S3); else the scenario's fallback; else the latest of the nearest battles going back through the warps into
    scenes without one (S2's chapter 4 card: X1UMI <- X1HNSN01 <- battle 220; a warp's source is its file or, for
    X002's warp table, S1's, its from_scene row)"""
    if f in battles_of_file: return max(battles_of_file[f])
    rows_of = {r['row'] for r in scene_rows if r['x1_name'] == f}
    into = [max(battles_of_file[w['file']]) for w in warps if w['scene'] in rows_of and w['file'] in battles_of_file]
    if into: return max(into)
    if f in SCENARIOS[scen]['fallback']: return SCENARIOS[scen]['fallback'][f]
    by_row = {r['row']: r for r in scene_rows}
    seen, front = set(rows_of), set(rows_of)
    while front:
        found, nxt = [], set()
        for w in warps:
            if w['scene'] not in front: continue
            src = {w['from_scene']} if w['from_scene'] in by_row else set()
            if w['file'] != 'X002.BIN': src |= {r['row'] for r in scene_rows if r['x1_name'] == w['file']}
            for s in src:
                b = int(by_row[s]['battle'], 16)
                if b: found.append(b)
                elif s not in seen: seen.add(s); nxt.add(s)
        if found: return max(found)
        front = nxt
    return None


def chapter_ends(scen, cards, scene_rows, warps, battles_of_file):
    """[the battle id each chapter 1-(n-1) ends after], from the end cards (card_battle)"""
    ends = {}
    for f, calls in cards.items():
        for n, end in calls:
            if not end: continue
            b = card_battle(scen, f, scene_rows, warps, battles_of_file)
            if b is None: sys.exit(f'chapter {n}: its end card ({f}) follows no battle')
            ends[n] = b
    if not ends: return []
    want = list(range(1, max(ends) + 1))
    if sorted(ends) != want: sys.exit(f'end cards for chapters {sorted(ends)}, not {want}')
    out = [ends[n] for n in want]
    if out != sorted(out): sys.exit(f'chapter ends out of order: {out}')
    return out


def monster_swaps(scen):
    """{battle id: {placed monster: the monster the battle gets}}: the scenario's engine swaps monsters by battle id. S2's
    X012 0x06075354 (a monster record's init; S2_BATTLE_RULES.md case A): in battles 71-76, the Ruins' floors that share
    X1BTL230 with battle 70, monsters 23 and 19 become the entries of two byte tables indexed by the battle id. The port
    gives those scene rows copies of the file with the swaps applied (tools/port/port_scenes.py, the same definition,
    SOURCES' monster_swaps), so Definitive S2 places them as the S2 disc does; read here from the scenario's own X012
    (Work/<S>/X012.BIN, the player's disc)"""
    sys.path.insert(0, os.path.join(REPO, 'tools', 'port'))
    import port_scenes
    sw = port_scenes.SOURCES.get(scen, {}).get('monster_swaps')
    if not sw: return {}
    lo, hi, tabs = sw
    p = os.path.join(WORK, scen, 'X012.BIN')
    x = open(p, 'rb').read()
    base = int(open(p + '.setup').read().split()[1], 16)
    return {b: {m: x[t - base + b] for m, t in tabs} for b in range(lo, hi + 1)}


def build(scen='S3', order=None):
    order = order or SCENARIOS[scen].get('order', 'name')
    if order not in ORDERS: sys.exit(f'--order {order}: one of {", ".join(ORDERS)}')
    scene_rows = rows(scen, 'scenes.csv')
    battles_of_file = {}                    # a battle file's ids (S2's Ruins: one file, seven floors)
    for r in scene_rows:
        if int(r['battle'], 16): battles_of_file.setdefault(r['x1_name'], set()).add(int(r['battle'], 16))
    battles_of_file = {f: sorted(v) for f, v in battles_of_file.items()}
    mons = {int(r['id'], 16): r for r in rows(scen, 'monsters.csv')}
    units = [r for r in rows('merged', 'battle_units.csv') if r['scenario'] == scen]
    extra = [r for r in rows('merged', 'battle_extra_sets.csv') if r['scenario'] == scen]
    warps = rows(scen, 'warps.csv')
    cards = title_cards(scen)
    ends = chapter_ends(scen, cards, scene_rows, warps, battles_of_file)
    swaps = monster_swaps(scen)             # S2's Ruins: each floor's own monsters (the file's are battle 70's)
    stats = lambda u: u in mons and u <= 0xFF and int(mons[u]['max_hp'])     # no stats: the Ally Dragon's row

    seen = {}                       # monster -> {battles}, and its first (battle, table, slot)
    first = {}
    for r in units:
        bs = battles_of_file.get(r['file'])
        u0 = int(r['unit'], 16)
        if bs is None or u0 >= 0xFF00 or u0 in (0x5B, BARREL) or int(r['x']) == -1: continue
        for b in bs:
            u = swaps.get(b, {}).get(u0, u0)
            if u == BARREL or not stats(u): continue
            seen.setdefault(u, set()).add(b)
            key = (b, int(r['table']), int(r['slot']))
            if u not in first or key < first[u]: first[u] = key
    for r in extra:
        bs = battles_of_file.get(r['file'])
        v = int(r['value'], 16)
        if bs is None or not (v & 0x1000): continue
        for b in bs:
            u = swaps.get(b, {}).get(v & 0xFFF, v & 0xFFF)
            if u == BARREL or not stats(u): continue
            seen.setdefault(u, set()).add(b)
            key = (b, 99, 0)                    # (13 Dec 2026, review) the earliest battle, as the placements' loop keeps
            if u not in first or key < first[u]: first[u] = key
    chapter = lambda b: 1 + sum(1 for e in ends if b > e)
    nch = len(ends) + 1
    lists = [[] for _ in range(nch)]
    for u, bs in seen.items():
        lists[chapter(first[u][0]) - 1].append(u)
    by_level = lambda u: (int(mons[u]['level']), first[u], u)
    for k in range(nch):
        # the name: the shared bank's (monsters.csv, message monsters + id of the scenario's disc), the text the overlay
        # draws (message 0x648 + id of the bank the port made from the same disc)
        lists[k].sort(key=(lambda u: (mons[u]['name'].casefold(),) + by_level(u)) if order == 'name' else by_level)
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
    report = {'scenario': scen, 'chapter_ends': ['%s (0x%02X)' % (label(scen, e), e) for e in ends],
              'title_cards': {f: sorted(c) for f, c in sorted(cards.items())},
              'chapters': [[{'id': '0x%02X' % u, 'name': mons[u]['name'], 'level': int(mons[u]['level']),
                             'battles': [label(scen, b) for b in sorted(seen[u])]} for u in l] for l in lists],
              'bytes': len(blob)}
    if order != 'level': report['order'] = order        # (the level order's listings as before)
    if scen == 'S3': del report['scenario']             # (S3's listing as before)
    return bytes(blob), report


def write_listing(path, report):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('The HQ Bestiary\'s chapters (tools/data/bestiary.py%s): %d bytes; chapters end after battles %s%s\n'
                % (' --scenario ' + report['scenario'] if 'scenario' in report else '', report['bytes'],
                   ', '.join(report['chapter_ends']) or '(no end cards)',
                   '; entries in %s order' % report['order'] if 'order' in report else ''))
        for k, l in enumerate(report['chapters']):
            f.write('\nChapter %d: %d entries\n' % (k + 1, len(l)))
            for e in l:
                f.write('  %-5s Lv %2d  %-22s battles %s\n' % (e['id'], e['level'], e['name'], ' '.join(e['battles'])))


# ---------------------------------------------------------------------------------------------- the bookcase's back
MPD_BASE = 0x00290000                   # where the map file is read (X002 export 41 mode 2: the whole file, in place)


def bookcase_find(mpd, name='S3HONJ.MPD'):
    """the HQ bookcase's model (5 polygons whose textures are 30, 31, 32, 31, 31): (its polygons' pointer, [(PDATA
    record offset, its attribute list's pointer)], one per attribute set, by offset)"""
    u32 = lambda o: struct.unpack_from('>I', mpd, o)[0]
    found = {}
    for o in range(0, len(mpd) - 20, 4):
        if u32(o + 12) != 5: continue
        pp, qp, ap = u32(o), u32(o + 8), u32(o + 16)
        if not all(MPD_BASE <= p < MPD_BASE + len(mpd) for p in (pp, qp, ap)): continue
        texs = [struct.unpack_from('>H', mpd, ap - MPD_BASE + 12 * k + 2)[0] for k in range(5)]
        if texs != [30, 31, 32, 31, 31]: continue
        found.setdefault(qp, []).append((o, ap))
    if len(found) != 1: sys.exit(f'{name}: {len(found)} bookcase models found, not 1')
    (qp, recs), = found.items()
    return qp, recs


def bookcase_patch(mpd, name='S3HONJ.MPD'):
    """[(file offset, bytes)]: the HQ bookcase's back polygon (the model of 5 polygons whose textures are 30, 31, 32,
    31, 31; polygon 1, normal -z, vertices 4 5 6 7) with the vertex order 6 5 4 7 and texture 30 in each of the model's
    eight attribute sets (one per Gouraud table: its PDATA records share the points and polygons). S2's HQ map has the
    same bookcase (16 Nov 2026)"""
    qp, recs = bookcase_find(mpd, name)
    aps = [ap for _, ap in recs]
    verts = qp - MPD_BASE + 20 * 1 + 12
    if mpd[verts:verts + 8] != bytes.fromhex('0004000500060007'):
        sys.exit(f'{name}: the bookcase\'s back is not vertices 4 5 6 7')
    if struct.unpack_from('>i', mpd, qp - MPD_BASE + 20 + 8)[0] >= 0:
        sys.exit(f'{name}: polygon 1 does not face -z')
    out = [(verts, bytes.fromhex('0006000500040007'))]
    out += [(ap - MPD_BASE + 12 + 2, b'\x00\x1e') for ap in sorted(set(aps))]
    return out


# S1's HQ (the user, 16 Nov 2026: "place a bookcase with bestiary on the back in the same place as it is in S3"):
# HONJIN.MPD is S3's HQ room without the bookcase (the same walls, exits and floor; S2HONJ.MPD is S1's map with it
# added). Where S3's bookcase stands (cells (28, 29) and (29, 29), S3's model instance at x 928, z 944 between them)
# S1 has two crates (instances at x 944 and 912, z 944: S3 replaced the same two), inside the same walls. S3's bookcase
# goes in their place, read from the S3 disc's S3HONJ.MPD (every Definitive build has it) with its back showing the
# books (bookcase_patch): its three textures (30-32, S2's equal) after S1's in chunk 7 (S1's ids end at 29, as S2's
# chunk 7 before its three: chunks 8-10 then start at 33, as S2's), its model (8 PDATA records, points, polygons, 8
# attribute sets) after the file's last chunk (read in place at 0x00290000 like chunk 1's own), the first crate's
# instance turned into the bookcase (S3's position, turn, scale) and the second hidden (its first PDATA pointer's top
# bit: X006 x006_scenery_draw skips it), so no instance moves (scenes may name map models by number), and the two
# cells HQB_CELL: S1's talk tables have no bookcase entry, so the cells take an event type of their own that X008
# opens the Bestiary for from the back (decomp/include/hq_bestiary.h HQB_CELL_TYPE; scenario builds)
S1_HQ_CELLS = ((28, 29), (29, 29))
HQB_CELL = 0xCF                         # event type 12 (unused on the four discs' maps), id 15


def _texture_chunk(words):
    """a texture chunk's words -> (first id, [(w, h, bytes)])"""
    t = struct.pack('>%dH' % len(words), *words)
    n, first = struct.unpack_from('>HH', t, 0)
    offs = [struct.unpack_from('>BBH', t, 4 + 4 * k) for k in range(n)]
    out = []
    for k, (w, h, o) in enumerate(offs):
        end = offs[k + 1][2] if k + 1 < n else len(t)
        out.append((w, h, t[o:end]))
    return first, out


def _texture_words(first, texs):
    head = struct.pack('>HH', len(texs), first)
    o = 4 + 4 * len(texs)
    for w, h, b in texs:
        head += struct.pack('>BBH', w, h, o); o += len(b)
    t = head + b''.join(b for _, _, b in texs)
    if len(t) > 0x10000 or len(t) & 1: sys.exit(f'a texture chunk of {len(t)} bytes (u16 offsets, words)')
    return list(struct.unpack('>%dH' % (len(t) // 2), t))


def s1_hq_map(s1, s3, bestiary=True):
    """S1's HQ map (S1 the port's HONJIN.MPD, in S3's layout; S3 the S3 disc's S3HONJ.MPD) with S3's bookcase in place
    of the two crates (the block note above) -> (bytes, report lines). bestiary False (the Scenario 1 HQ bookcase alone,
    switch S1_HQ_BOOKCASE, 24 Nov 2026): S3's bookcase as S3 has it (its back not showing the front's books); the two
    cells HQB_CELL in both (since 24 Nov 2026 evening: X008 opens S3's records from the front)"""
    sys.path.insert(0, os.path.join(REPO, 'tools', 'mpd')); sys.path.insert(0, os.path.join(REPO, 'tools', 'port'))
    import mpd_edit, wlzss
    B, u32 = MPD_BASE, lambda d, o: struct.unpack_from('>I', d, o)[0]
    rep = []
    # S3's model (found before its back is patched: the patch changes a texture) and the instance that shows it
    qp, recs = bookcase_find(bytes(s3))
    s3 = bytearray(s3)
    if bestiary:
        for o, v in bookcase_patch(bytes(s3), 'S3HONJ.MPD'): s3[o:o + len(v)] = v
    s3 = bytes(s3)
    c3, _ = mpd_edit.chunk(s3, 1)
    insts = lambda d, c: [c + 12 + 0x3C * k for k in range(struct.unpack_from('>H', d, c + 8)[0])]
    rec_set = {B + o for o, _ in recs}
    own = [i for i in insts(s3, c3) if set(struct.unpack_from('>8I', s3, i)) <= rec_set]
    if len(own) != 1: sys.exit(f'S3HONJ.MPD: {len(own)} instances of the bookcase, not 1')
    ptrs3 = struct.unpack_from('>8I', s3, own[0])
    place = s3[own[0] + 0x20:own[0] + 0x3C]                 # position, turn, scale, tag, flags
    x, y, z = struct.unpack_from('>3h', place, 0)
    if (-x // 32, -z // 32) != (29, 29) or -x % 32 or y:
        sys.exit(f'S3HONJ.MPD: the bookcase at ({-x}, {-y}, {-z}), not on the line between cells (28, 29) and (29, 29)')
    vp, vn, pp, pn, _ = struct.unpack_from('>5I', s3, ptrs3[0] - B)
    for p in ptrs3:
        if struct.unpack_from('>4I', s3, p - B) != (vp, vn, pp, pn): sys.exit('S3HONJ.MPD: the bookcase\'s sets differ')
    # S1: the two crates on the cells, nothing else there
    d = bytes(s1)
    c1, _ = mpd_edit.chunk(d, 1)
    crates = []
    for i in insts(d, c1):
        cx, cy, cz = struct.unpack_from('>3h', d, i + 0x20)
        if (-cx // 32, -cz // 32) in S1_HQ_CELLS: crates.append(i)
    if len(crates) != 2 or u32(d, crates[0]) != u32(d, crates[1]):
        sys.exit(f'HONJIN.MPD: {len(crates)} models on the bookcase\'s cells, not the two crates')
    s5 = mpd_edit.read_chunk5(d)
    busy = [(cx, cz, s5[0x6000 + cz * 64 + cx]) for cx, cz in S1_HQ_CELLS if s5[0x6000 + cz * 64 + cx]]
    if busy: sys.exit(f'HONJIN.MPD: the bookcase\'s cells hold events already: {busy}')
    # the cells: the Bestiary's and S3's records' way in (24 Nov 2026: the bookcase alone too, X008 opens the records
    # from the front: hq_bestiary.h HQB_RECORDS)
    d, notes = mpd_edit.apply(d, {'events': {f'{cx},{cz}': HQB_CELL for cx, cz in S1_HQ_CELLS}})
    rep.append('cells %s: event 0x%02X' % (' '.join('(%d, %d)' % c for c in S1_HQ_CELLS), HQB_CELL))
    # the textures: S3's 30-32 after S1's in chunk 7
    def tex_chunk(m, k):
        o, s = mpd_edit.chunk(m, k)
        return _texture_chunk(wlzss.decompress(m[o:o + s])[0])
    src = None
    for k in range(6, 11):
        f3, t3 = tex_chunk(s3, k)
        if f3 <= 30 and f3 + len(t3) >= 33: src = t3[30 - f3:33 - f3]
    if not src: sys.exit('S3HONJ.MPD: textures 30-32 not found')
    for w, h, b in src:
        if len(b) != 2 * w * h: sys.exit(f'S3HONJ.MPD: a bookcase texture of {len(b)} bytes, not {w} x {h} RGB')
    f7, t7 = tex_chunk(d, 7)
    if f7 + len(t7) != 30: sys.exit(f'HONJIN.MPD: chunk 7 holds textures {f7}-{f7 + len(t7) - 1}, not up to 29')
    for k in (8, 9, 10):
        fk, tk = tex_chunk(d, k)
        if tk or fk != 30: sys.exit(f'HONJIN.MPD: chunk {k} is not empty from id 30')
    size0 = len(d)
    d = mpd_edit.put_chunk(d, 7, mpd_edit.encode(_texture_words(f7, t7 + src)))
    for k in (8, 9, 10):
        d = mpd_edit.put_chunk(d, k, mpd_edit.encode(_texture_words(33, [])))
    rep.append(f'textures 30-32 ({", ".join("%d x %d" % (w, h) for w, h, _ in src)}) after chunk 7\'s 21-29; '
               f'chunks 8-10 from id 33 ({len(d) - size0:+d} bytes)')
    # the model after the last chunk
    d = bytearray(d)
    d += bytes(-len(d) % 4)
    at = len(d)
    order = sorted(set(ptrs3))
    p_recs = at
    p_pts = p_recs + 20 * len(order)
    p_pol = p_pts + 12 * vn
    p_att = p_pol + 20 * pn
    blk = bytearray()
    new_of = {}
    for k, p in enumerate(order):
        new_of[p] = B + p_recs + 20 * k
        blk += struct.pack('>5I', B + p_pts, vn, B + p_pol, pn, B + p_att + 12 * pn * k)
    blk += s3[vp - B:vp - B + 12 * vn] + s3[pp - B:pp - B + 20 * pn]
    for p in order:
        ap = u32(s3, p - B + 16)
        blk += s3[ap - B:ap - B + 12 * pn]
    d += blk
    rep.append(f'the bookcase\'s model ({len(order)} PDATA records, {vn} points, {pn} polygons, {len(order)} attribute '
               f'sets: {len(blk)} bytes) at 0x{B + at:08X}')
    # the crates: the first the bookcase, the second hidden
    a, b = crates
    struct.pack_into('>8I', d, a, *[new_of[p] for p in ptrs3])
    d[a + 0x20:a + 0x3C] = place
    struct.pack_into('>I', d, b, u32(d, b) | 0x80000000)
    k = lambda i: (i - c1 - 12) // 0x3C
    rep.append(f'model {k(a)} (a crate) the bookcase at ({-x}, {-y}, {-z}); model {k(b)} (the other crate) hidden')
    if len(d) > mpd_edit.MAX_FILE: sys.exit(f'HONJIN.MPD: {len(d)} bytes, more than {mpd_edit.MAX_FILE}')
    if B + len(d) > 0x002D0000: sys.exit(f'HONJIN.MPD: ends at 0x{B + len(d):08X}, over ITEM_CG.DAT (0x002D0000)')
    rep.append(f'{len(s1)} -> {len(d)} bytes (to 0x{B + len(d):08X})')
    return bytes(d), rep


def mpd_main(scen, out, image=None, src=None, donor=None, plain=False):
    """the scenario's HQ map read from the player's image (IMAGE: its Track 1 .bin; default the original disc the data
    tables read, tools/data/common.py) or from the file SRC (Definitive S2 and S1: the port's copy, banks_build.py),
    patched (S1: s1_hq_map, S3's bookcase from DONOR or the S3 disc), written to OUT under the map's own name. plain
    (S1 only): the bookcase alone, without the Bestiary's back and cells (switch S1_HQ_BOOKCASE)"""
    name = SCENARIOS[scen]['hq']
    if not name: sys.exit(f'{scen}: no HQ bookcase (docs/BESTIARY.md)')
    sys.path.insert(0, HERE)
    import common
    b = bytearray(open(src, 'rb').read() if src else common.Disc(scen, image).read(name))
    os.makedirs(out, exist_ok=True)
    p = os.path.join(out, name)
    if scen == 'S1':
        m, rep = s1_hq_map(bytes(b), common.Disc('S3', donor).read(SCENARIOS['S3']['hq']), bestiary=not plain)
        open(p, 'wb').write(m)
        print('%s: S3\'s bookcase put in%s: %s' % (p, ' (alone)' if plain else '', '; '.join(rep)))
        return
    if plain: sys.exit(f'{scen}: --plain is for S1 (the other HQs have their bookcase)')
    patch = bookcase_patch(bytes(b), name)
    for o, v in patch: b[o:o + len(v)] = v
    open(p, 'wb').write(bytes(b))
    print('%s: %d bytes changed in %d places (%s)' % (p, sum(len(v) for _, v in patch), len(patch),
                                                      ', '.join('0x%X' % o for o, _ in patch)))


# ---------------------------------------------------------------------------------------------- the Bestiary Trackers' ids
IDS_FILE = os.path.join(REPO, 'decomp', 'include', 'bestiary_ids.h')
BSL, NL = chr(92), chr(10)
IDS_ORDER = (('S3', 's3'), ('S1', 's1'), ('S2', 's2'))      # the cartridge state's regions, in this order (bestiary_trackers.h)


def ids_header():
    """decomp/include/bestiary_ids.h: each scenario's listed monster ids (the entries of the data block, whatever the order),
    ascending: the slots of the Bestiary Trackers' counters (OPT_BESTIARY_TRACKERS). Ids only: nothing of the disc's text"""
    out = ["/* GENERATED by `python -I tools/data/bestiary.py ids` (docs/BESTIARY.md \"Bestiary Trackers\"): the monster ids each scenario's",
           " * Bestiary lists (the data block's entries), ascending. The Bestiary Trackers' counters have one slot a listed id, in this",
           " * order, S3 then S1 then S2. Ids only. `ids --check` compares this file with the data. */",
           '#ifndef BESTIARY_IDS_H', '#define BESTIARY_IDS_H', '']
    for scen, low in IDS_ORDER:
        _, rep = build(scen)
        ids = sorted(int(e['id'], 16) for ch in rep['chapters'] for e in ch)
        assert len(ids) == len(set(ids)), scen + ': an id listed twice'
        out.append('#define BT_N_%s %d' % (scen, len(ids)))
        out.append('#define BT_IDS_%s %s' % (scen, BSL))
        rows_ = [', '.join('0x%02X' % i for i in ids[k:k + 16]) for k in range(0, len(ids), 16)]
        out.append((', ' + BSL + NL).join('    ' + r for r in rows_))
        out.append('')
    out.append('#endif')
    return NL.join(out) + NL


def ids_main(check):
    text = ids_header()
    if check:
        old = open(IDS_FILE, encoding='utf-8', newline='').read() if os.path.exists(IDS_FILE) else ''
        print('bestiary_ids.h: ' + ('the same as the data' if old == text else 'DIFFERS from the data'))
        sys.exit(0 if old == text else 1)
    with open(IDS_FILE, 'w', encoding='utf-8', newline=NL) as f:
        f.write(text)
    print('wrote', IDS_FILE)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', nargs='?', default='data', choices=('data', 'mpd', 'ids'))
    ap.add_argument('--scenario', default='S3', choices=sorted(SCENARIOS))
    ap.add_argument('--out')
    ap.add_argument('--image', help='mpd: the scenario\'s image (Track 1 .bin) to read the map from')
    ap.add_argument('--src', help='mpd: the map file to patch (in place of reading it from the image)')
    ap.add_argument('--donor', help='mpd --scenario S1: the S3 image (Track 1 .bin) S3\'s bookcase is read from '
                                    '(default the original S3 disc)')
    ap.add_argument('--plain', action='store_true', help='mpd --scenario S1: S3\'s bookcase alone, as S3 has it (no '
                                                         'Bestiary: its back and cells unchanged; switch S1_HQ_BOOKCASE)')
    ap.add_argument('--order', choices=ORDERS, help='a chapter\'s entries by level or by name (default: name, every '
                                                    'scenario)')
    ap.add_argument('--check', action='store_true', help='ids: only compare the header with the data (exit 1 if it differs)')
    o = ap.parse_args()
    if o.what == 'ids':
        return ids_main(o.check)
    out = o.out or out_dir(o.scenario)
    if o.what == 'mpd':
        return mpd_main(o.scenario, out, o.image, o.src, o.donor, o.plain)
    blob, report = build(o.scenario, o.order)
    os.makedirs(out, exist_ok=True)
    open(os.path.join(out, 'bestiary_data.bin'), 'wb').write(blob)
    with open(os.path.join(out, 'bestiary_data.json'), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(report, f, indent=1)
    write_listing(os.path.join(out, 'bestiary_lists.txt'), report)
    print('bestiary data%s: %d bytes, %d chapters (%s entries), chapters end after battles %s'
          % ('' if o.scenario == 'S3' else ' (' + o.scenario + ')', len(blob), len(report['chapters']),
             '/'.join(str(len(l)) for l in report['chapters']), ', '.join(report['chapter_ends'])))


if __name__ == '__main__':
    main()
