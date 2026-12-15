"""The art pass (26 Nov 2026): the user's monster/NPC art review applied to Scenario 1's and 2's parts of the all-in-one
Definitive, a fixed step of `banks_build.py` with BANKS_ALL, and (27 Nov 2026, DECISIONS round 43: "they should all be
drawing from the same pool of definitive models") of the Definitive Standalones S1 / S2 the same way (their `banks` and
`image`; S3's own names stay the all-in-one's: a Standalone shows no S3 monster).

The decisions: docs/DECISIONS.md "the monster/NPC art review and widescreen" (26 Nov 2026) and the entries after it
(c14c6c53); the sheets Work/reports/monster_npc_art_2026-11-26/. The lists below are those decisions item by item, checked
against what the all-in-one showed before the pass (Work/runs/agents/2026-11-26_art1.md): the port
(tools/port/port_scenes.py) already gives every S1/S2 monster whose model S3 has by the same id and name S3's model, so
the decisions' "S3's models" list needs nothing more, and the models the user kept distinct need their own files back.
Nothing from the discs is here: ids, slot numbers and names only; the bytes come from the player's discs at build time.

- OWN_MODELS: the monsters whose own look is kept (DECISIONS: Braff, S1's look his first-promotion form, S2's kept too;
  the Rainblood, cloaked in S2; Rogan, not mentioned: kept). Each becomes one of the bank's own combat models (banks.h
  BankBattle model_first + n), its file the source disc's. S1's Braff takes S2's X8PC816.BIN: S1's file is the same
  model (chunks 0-3 equal byte for byte) without its three on-demand animation chunks (S1 keeps those clips in X8AN
  files, whose layout is not decoded; S2's file holds them in S3's layout).
- F64M: monster status portraits (FACE64M slots, 0x2000 bytes each): the bank's slot <- S3's slot (group 2: "those portrait
  differences are imperceptible"; group 3: "use S3 for all except the purple/black masked monks", whose slots 15-17 keep
  their own). S2's Produn is S3's slot 54 in S2's slot 25.
- FACES: dialogue faces by sprite key: the bank's face of the key <- S3's face of the same key (S3's KAO file), for the
  keys that are the same character on both discs. Left out (the review's sheet drew one picture for every dialogue face,
  so these cards could not be judged; the faces are other characters): S1 / S2 key 0x13E (a masked monk there, Melinda in
  S3), S2 key 0x0C5 (another bearded man); the masked monks' 0x119 / 0x11A keep their own.
- SPRITES: sprite entries (index = monster sprite index) whose S3 entry replaces the bank's in its ENEMY.CHP (HUD figure),
  ENEMYS.CHP and ENEMYS2.CHP (sets): S2's Hermit Crab ("Hermit Crab s3": group 2, one header byte, the shadow, differs).
- NAMES: monster names (message 0x648 + id of every text bank): White Knight is two monsters, Royal Guard (S3's X8PC711,
  monster 0x0B) and White Lord (the X8PC805 monster, 0x69: S3's translation already calls it so); S3's X8PC904 monster
  (0xCC) is Brute (S3 battle 5's boss), S2's X8PC851 stays Scissor Crab. A name is changed only where the bank has the
  old one (another translation, or the Japanese text, keeps its own: said in the report). Checked against the user's terms
  (DECISIONS round 43: "Royal Guard = Emperor Domaric's guard unit in S2 that never appears as an enemy, and White Lords
  are Spiriel's force unit that appears as an enemy in S1"; Work/reports/art_names_2026-11-27): X8PC711 is S2's 0x0B /
  0x83 Royal Guard (Domaric's guards, side 6 allies in S2 battles 22-26), the same file on S3 and the PD, and S3's 0x0B has
  S2's 0x0B's stats and S2's Royal Guard map sprite (X1BTL63's set); X8PC805 (white armour, red sword) is S1's 0x69,
  Spiriel's troops (S1 battles 13 and 14), the same file on S2, S3 and the PD (the review's "White Lord (right)"); S1's
  0x0B is an unused placeholder (level 0, no battle, a 6-byte model file) whose map sprite (0xD3) is the Royal Guard's
  plumed knight; S3's X8PC904 is S3's X8PC798 byte for byte (0x62 Brute's). The PD Standalone (its `image`, SCEN 'PD'; the
  owner's round 44 "1 - yes / 2 - yes", DECISIONS: "the PD Standalone also calls 0x69 'White Lord'", O132): 0x69 White Lord
  as S1's (its banks are the port's, the monster names at 0x648 + id; no PD battle places 0x69, so the name shows nowhere yet).
"""
import os, sys, struct, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for _p in ('disc', 'text'):
    if os.path.join(ROOT, 'tools', _p) not in sys.path: sys.path.insert(0, os.path.join(ROOT, 'tools', _p))

OWN_MODELS = {
    'S1': {0x74: ('S2', 'X8PC816.BIN')},                                     # Braff
    'S2': {0x74: ('S2', 'X8PC816.BIN'),                                      # Braff
           0xAC: ('S2', 'X8PC872.BIN'), 0xAD: ('S2', 'X8PC873.BIN'),         # Rainblood Bishop, Queen
           0xAE: ('S2', 'X8PC874.BIN'), 0xAF: ('S2', 'X8PC875.BIN'),         # Rainblood King, Pawn
           0xB0: ('S2', 'X8PC876.BIN'), 0xB1: ('S2', 'X8PC877.BIN'),         # Rainblood Knight, Rook
           0xB2: ('S2', 'X8PC878.BIN'), 0xB9: ('S2', 'X8PC878.BIN')},        # Rogan (both of S2's)
}
F64M = {
    'S1': {3: 3, 6: 6, 7: 7, 10: 10, 18: 18, 19: 19},    # Domaric, Arrawnt, Braff, Basanda, Masked Priest, Fiale
    'S2': {24: 24, 25: 54, 33: 33},                       # Stella, Produn, Rainblood King
}
FACES = {
    'S1': (0x0C3,),                                       # the boy of key 0x0C3 (S3 KAO143)
    'S2': (0x163, 0x176, 0x212),                          # Stella (KAO083), the Rainblood King (KAO092), key 0x212 (KAO131)
}
SPRITES = {'S2': (0xAB,)}                                 # Hermit Crab (sprite 0x173)
NAMES = {
    'S3': {0x0B: ('White Knight', 'Royal Guard'), 0xCC: ('Scissor Crab', 'Brute')},
    'S1': {0x0B: ('White Knight', 'Royal Guard'), 0x69: ('White Knight', 'White Lord')},
    'PD': {0x69: ('White Knight', 'White Lord')},
}
MONSTER_NAMES = 0x648
PREFIX = {'S1': '_SA', 'S2': '_2A'}

_DISCS = {}


def disc_file(tag, name):
    """a file of the player's original disc of scenario TAG (x5lib.original: art comes from the originals)"""
    import x5lib
    from iso import Iso
    if tag not in _DISCS:
        iso = Iso(x5lib.DISCS[x5lib.original(tag)])
        _DISCS[tag] = (iso, {e['name']: e for e in iso.walk()})
    iso, ents = _DISCS[tag]
    if name not in ents: sys.exit(f'art pass: {name} is not on the {tag} disc')
    return iso.read(ents[name]['lba'], ents[name]['size'])


def model_names(scen):
    """{file name in the scenario's directory: (disc, model file)}: one file a source model"""
    out = {}
    for m, (tag, f) in sorted(OWN_MODELS.get(scen, {}).items()):
        out.setdefault(f'{PREFIX[scen]}{int(f[4:7]):04d}.BIN', (tag, f))
    return out


def chunks(d):
    out = []
    for k in range(127):
        o, s, r, z = struct.unpack_from('>IIII', d, 16 * k)
        if o in (0, 0xFFFFFFFF): break
        out.append(d[o:o + s])
    return out


def model_files(scen, out_dir):
    """the scenario's own model files written to OUT_DIR -> ({name: path}, [report lines]). S1's Braff: S2's file, checked
    to be S1's model (S1's four chunks equal S2's first four)"""
    res, rep = {}, []
    for name, (tag, f) in model_names(scen).items():
        d = disc_file(tag, f)
        if len(chunks(d)) < 4: sys.exit(f'art pass: {tag} {f} is not a combat model')
        if tag != scen:
            own = disc_file(scen, f)
            if chunks(own)[:4] != chunks(d)[:4]:
                sys.exit(f'art pass: {scen}\'s {f} is not {tag}\'s model (chunks 0-3 differ): no stand-in')
            rep.append(f'{name}: {tag}\'s {f} ({len(d)} bytes; {scen}\'s own file is the same model, chunks 0-3 equal, '
                       f'without its {len(chunks(d)) - 4} on-demand animation chunks)')
        else:
            rep.append(f'{name}: {tag}\'s {f} ({len(d)} bytes, sha1 {hashlib.sha1(d).hexdigest()[:12]})')
        p = os.path.join(out_dir, name)
        os.makedirs(out_dir, exist_ok=True)
        open(p, 'wb').write(d)
        res[name] = p
    return res, rep


def model_pairs(scen, pairs_b, first, file_ids, art_ids):
    """the battle block's monster -> model byte pairs (0xFF ended) and own model files with the kept looks: each source
    model file a model after the bank's own (first + its place) -> (pairs bytes, file ids, [report lines])"""
    pairs, o = [], 0
    while pairs_b[o] != 0xFF: pairs.append((pairs_b[o], pairs_b[o + 1])); o += 2
    tail = pairs_b[o:]
    ids = list(file_ids)
    k_of, rep = {}, []
    for m, (tag, f) in sorted(OWN_MODELS.get(scen, {}).items()):
        name = f'{PREFIX[scen]}{int(f[4:7]):04d}.BIN'
        if name not in k_of:
            k_of[name] = first + len(ids)
            ids.append(art_ids[name])
        k = k_of[name]
        old = next((v for a, v in pairs if a == m), m)
        pairs = [(a, v) for a, v in pairs if a != m] + [(m, k)]
        rep.append(f'monster {m:#x}: model {old:#x} -> {k:#x} ({name}, {tag} {f})')
    if first + len(ids) > 0xFF: sys.exit(f'art pass: {scen}\'s own models reach {first + len(ids):#x} (a model is a byte)')
    pairs.sort()
    return b''.join(bytes(p) for p in pairs) + tail, ids, rep


def f64m(scen, data):
    """the scenario's FACE64M.DAT with S3's portraits in the slots F64M names -> (bytes, [report lines])"""
    s3 = disc_file('S3', 'FACE64M.DAT')
    d = bytearray(data); rep = []
    for slot, s3slot in sorted(F64M.get(scen, {}).items()):
        if (slot + 1) * 0x2000 > len(d) or (s3slot + 1) * 0x2000 > len(s3): sys.exit(f'art pass: FACE64M slot {slot} / {s3slot}')
        new = s3[s3slot * 0x2000:(s3slot + 1) * 0x2000]
        same = d[slot * 0x2000:(slot + 1) * 0x2000] == new
        d[slot * 0x2000:(slot + 1) * 0x2000] = new
        rep.append(f'slot {slot} <- S3 slot {s3slot}' + (' (already equal)' if same else ''))
    return bytes(d), rep


def s3_faces(work):
    """S3's face table (X022 0x060765B0: 300 x {file, offset, size}) and NPC faces (X002 0x0602D3B0: {s16 key, u16, u16},
    -1 ended), from the work folder's S3 modules"""
    return s3_faces_of(open(os.path.join(work, 'S3', 'X022.BIN'), 'rb').read(),
                       open(os.path.join(work, 'S3', 'X002.BIN'), 'rb').read())


def s3_faces_of(x22, x02):
    """s3_faces from S3's X022.BIN and X002.BIN (bases 0x06070000 and 0x0602A000)"""
    tab = [struct.unpack_from('>III', x22, 0x060765B0 - 0x06070000 + 12 * k) for k in range(300)]
    npc, o = {}, 0x0602D3B0 - 0x0602A000
    while struct.unpack_from('>h', x02, o)[0] != -1:
        k, f0, f1 = struct.unpack_from('>hHH', x02, o); npc.setdefault(k, (f0, f1)); o += 6
    return tab, npc


def faces(scen, tab, npc, work, s3names, reuse):
    """TAB (the bank's 300 faces, the port's numbering) with S3's face of each FACES key: the key's face (the NPC table's
    first and second) takes S3's entry when no other key uses it -> (tab, [report lines], [the bank's files no face names
    any more])"""
    tab = list(tab)
    s3t, s3npc = s3_faces(work)
    rep, freed = [], []
    for key in FACES.get(scen, ()):
        fs = sorted({f for k, f0, f1 in npc if k == key for f in (f0, f1)})
        if not fs: sys.exit(f'art pass: {scen} has no NPC face for key {key:#x}')
        if key not in s3npc: sys.exit(f'art pass: S3 has no NPC face for key {key:#x}')
        new = s3t[s3npc[key][0]]
        if new[0] in reuse: sys.exit(f'art pass: S3 file {new[0]} is a place {scen}\'s files reuse')
        for f in fs:
            others = sorted({k for k, f0, f1 in npc if f in (f0, f1)} - {key})
            if others: sys.exit(f'art pass: {scen} face {f} is also keys {[hex(x) for x in others]}: not one character')
            old = tab[f]
            tab[f] = new
            if not any(t[0] == old[0] for t in tab): freed.append(old[0])
            rep.append(f'key {key:#x}: face {f} {old[0]} +{old[1]:#x} {old[2]:#x} -> S3 {s3names.get(new[0], new[0])} '
                       f'(file {new[0]}, {new[2]:#x} bytes)')
    return tab, rep, freed


def sprite_patch(scen, files):
    """FILES [(table name, the bank's table bytes (192 x {u16 sector, u16 size / 16}), file bytes, S3 table bytes, S3 file
    name)] -> ([new file bytes], [report lines]): each SPRITES entry's bytes S3's (the same size, else stop)"""
    out, rep = [], []
    for lab, t, d, t3, f3 in files:
        d = bytearray(d); s3d = disc_file('S3', f3)
        for k in SPRITES.get(scen, ()):
            sec, n = struct.unpack_from('>HH', t, 4 * k); sec3, n3 = struct.unpack_from('>HH', t3, 4 * k)
            if n != n3: sys.exit(f'art pass: {lab} entry {k:#x}: {n * 16} bytes, S3\'s {n3 * 16}')
            a, b = d[sec * 2048:sec * 2048 + n * 16], s3d[sec3 * 2048:sec3 * 2048 + n3 * 16]
            diff = [j for j in range(len(a)) if a[j] != b[j]]
            d[sec * 2048:sec * 2048 + n * 16] = b
            rep.append(f'{lab} entry {k:#x} ({n * 16} bytes at sector {sec}) <- S3 {f3} sector {sec3}: '
                       + (f'{len(diff)} bytes differed (offsets {", ".join(map(str, diff[:6]))})' if diff else 'already equal'))
        out.append(bytes(d))
    return out, rep


def rename_bank(data, renames, name=''):
    """a text bank with RENAMES {monster: (old, new)} at message MONSTER_NAMES + id where the bank has the old name ->
    (new bytes or None when nothing changed, [(id, old, new)], [(id, the bank's name)] left)"""
    import x5lib
    x = x5lib.X5(data, name)
    if x.layout != 'S2': return None, [], [(m, 'not a layout-S2 bank') for m in renames]
    strings = [list(s) for s in x.strings]
    done, left = [], []
    for m, (old, new) in sorted(renames.items()):
        k = MONSTER_NAMES + m
        if k >= len(strings): left.append((m, 'no such message')); continue
        have = x5lib.codes_to_text(strings[k])
        if have != old: left.append((m, have)); continue
        strings[k] = x5lib.text_to_codes(new)
        done.append((m, old, new))
    if not done: return None, done, left
    out = x5lib.encode(strings, x.font_base, x.font_kanji)
    out, _ = x5lib.compact(out, name)
    y = x5lib.X5(out, name)
    strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
    if [strip(s) for s in y.strings] != [strip(s) for s in strings] or y.font_kanji != x.font_kanji:
        sys.exit(f'art pass: {name} renamed does not decode as written')
    return out, done, left
