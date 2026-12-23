"""The unified Definitive save layout (docs/SAVE_FORMAT.md section 11, 23 Nov 2026, rounds 21-23): one layout for every
Definitive save (S1 0xF310, S2 0xF321, S3 0xF331, the PD's Special Battle games 0xF332), compacted: S3's first 0x35D8
bytes as they are (the head, game state, flags, depot, deals, friendship, the 60 monster records), then each of the 60
characters' kept and battle bytes and sex (94 of the 176-byte record), the mark, the heroes' names and the build's
blocks. Every field that is static disc data (the names of all but the heroes, specials, the class row's block, the zero
fields) and every field the stat recompute writes are left out and rebuilt on load; sex is kept (a bank's X033 build
holds only its scenario's start rows). The C is decomp/include/save_unified.h
(X032's save and load, OPT_SAVE_UNIFIED); this is its model, the census against the user's saves and the sizes the
builder's save bar shows.

    python -I tools/save_unified.py census [BRAM ...]   each S3 save's characters packed and rebuilt with S3's X033 (default:
                                                        the user's saves in Work/incoming/saves_2026-11-02 and Work/saves)
    python -I tools/save_unified.py sizes               the bytes and internal-memory blocks of each build's save

Library: pack(s3) -> unified bytes; unpack(u) -> (s3 layout with the left-out bytes 0, mark, leader name, hero names);
rebuild(s3, x033, heroes) fills the left-out bytes but the recompute's; size(blocks) the file's bytes."""
import os, sys, struct, glob, hashlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

# ---- the layout (keep equal to decomp/include/save_unified.h) -------------------------------------------------------
S3_BYTES = 0x5F18           # the original S3 layout (the size the unified layout replaces)
CHARS_AT = 0x35D8           # the character records (S3's place); everything before is S3's layout as it is
CHAR_N = 60
REC = 0xB0
# the record's kept and battle bytes, in record order (SAVE_FORMAT.md section 2: kept 66 + battle 27)
RUNS = ((0x0F, 10),          # sex (kept: a bank's X033 holds only its scenario's start rows), max HP .. luck
        (0x24, 6),           # 3 spells (+0x19-+0x23, set-class's, are rebuilt from the row: round 23's rule)
        (0x2C, 12),          # weapon, accessory, 4 items
        (0x45, 1),           # AI and movement flags (battle)
        (0x47, 1),           # escort / reinforcement byte (S2's guest)
        (0x62, 16),          # weapon skills
        (0x74, 4),           # AI word (battle)
        (0x78, 7),           # class, times defeated, kills, cell x, height, y
        (0x80, 5),           # facing, HP, MP
        (0x95, 5),           # EXP, AI-controlled, side, battle group, on the field
        (0x9B, 11),          # statuses, poison, charm, turn skipped
        (0xA7, 3),           # regen turns, berserk, +0xA9
        (0xAC, 1),           # regen HP
        (0xAF, 1))           # the last to hit it
CREC = sum(n for _, n in RUNS)                  # 83
C_LEVEL, C_CLASS = 0x13 - 0x0F, 16 + 12 + 1 + 1 + 16 + 4   # the file menu's reads: level 4, class 50
MARK_AT = CHARS_AT + CHAR_N * CREC              # 0x494C
MARK = b'SF3D'
MARK_BYTES = 32                                 # "SF3D", format, layout, bank, bits, 8 steps, 16 content bytes
NAME = 14                                       # a name's bytes (X033's new game writes 14 at most, +14 always 0)
HEROES = (0, 7, 20)                             # the renameable characters (x032_names_new_game)
LEADER_AT = MARK_AT + MARK_BYTES                # the leader's name (the file menu's row and the directory comment)
HERO_AT = LEADER_AT + NAME
PLACE_AT = HERO_AT + NAME * len(HEROES)         # 0x49A4: the place's name (24 bytes, ASCII, 0-ended; format 2)
PLACE = 24
BLOCKS_AT = PLACE_AT + PLACE                    # 0x49BC: the build's blocks, each {id, version, u16 size} + data
FORMAT, LAYOUT = 2, 1                           # the mark's format (2: the place's name) and layout (1: the unified
                                                # layout, 60 characters)
# X033 (S3's layout, also the banks' and the PD Standalone's builds): the class rows
X033_ROWS, ROW = 0x1030, 123

# the blocks a build may write (SAVE_FORMAT.md 11.1), with their 4-byte head: the builder's save bar adds them
BLOCKS = {'campaign': 2636 + 4, 'campaign_n1': 2300 + 4, 'campaign_n2': 2684 + 4, 'gaiden_n1': 408, 'gaiden_n2': 536,
          'continuation': 1600 + 1600 + 4, 'storage_all': 4 + 3435,
          'skill_tree': 4 + 540, 'bestiary_trackers': 4 + 4746,     # (storage_all: the Storage Extension's every group, stage h)
          'extended_items_sync': 196, 'extended_items': 68}         # (xit3's Extended Items layout A, branch extended-items-3)
# (22 Dec 2026, wfw1: the owner's WX3 A) 'continuation' holds the waiting battle's record and the waterfall's restart copy (block
# version 2; version 1, 1,604 bytes, the record only, is still read). The most a file can be: X032's buffer (S3_BYTES) or, for a
# larger file, ROOM_LARGE with the file menu's lists moved (save_unified.h SU_BIG, SU_ROOM; SAVE_FORMAT.md 11.5.4)
ROOM_LARGE = 0x06096E98 - 0x0609075C


def size(blocks=()):
    """the file's bytes with these blocks (names of BLOCKS, or byte counts)"""
    return BLOCKS_AT + sum(BLOCKS[b] if isinstance(b, str) else b for b in blocks)


def internal_blocks(n):
    """internal memory's 64-byte blocks for a file of n bytes (a 30-byte entry, a 2-byte block number per block)"""
    return -(-(n + 30) // 58)


def pack(s3, place=b''):
    """an S3-layout save (24,344 bytes, as X002's x002_save makes it) -> the unified layout (no blocks). The mark: the
    word's scenario digit, and bit 0 a battle save (flag 0x103 in the save's flags); PLACE the scene's place name (the
    game writes its text's or its bank's, save_unified.h su_place; none here unless given)"""
    s3 = bytes(s3)
    scen = (struct.unpack_from('>I', s3, 8)[0] >> 4) & 15
    battle = s3[0x1AC + (0x103 >> 3)] >> (0x103 & 7) & 1
    out = bytearray(s3[:CHARS_AT])
    names = {}
    for c in range(CHAR_N):
        r = s3[CHARS_AT + REC * c:CHARS_AT + REC * (c + 1)]
        for o, n in RUNS: out += r[o:o + n]
        names[c] = r[:NAME]
    lead = s3[12 + 0x100]
    out += MARK + bytes([FORMAT, LAYOUT, scen, battle]) + bytes(24)
    out += names.get(lead, bytes(NAME)) + b''.join(names[h] for h in HEROES)
    out += bytes(place[:PLACE - 1]) + bytes(PLACE - len(place[:PLACE - 1]))
    assert len(out) == BLOCKS_AT
    struct.pack_into('>I', out, 0, len(out) - 8)
    struct.pack_into('>I', out, 4, sum(out[8:]))
    return bytes(out)


def is_unified(u):
    return len(u) > MARK_AT + 6 and u[MARK_AT:MARK_AT + 4] == MARK and u[MARK_AT + 5] == LAYOUT


def unpack(u):
    """the unified layout -> (S3 layout, its left-out bytes 0; the mark; the leader's name; the heroes' names)"""
    out = bytearray(u[:CHARS_AT]) + bytes(REC * CHAR_N)
    p = CHARS_AT
    for c in range(CHAR_N):
        base = CHARS_AT + REC * c
        for o, n in RUNS:
            out[base + o:base + o + n] = u[p:p + n]; p += n
    heroes = {h: u[HERO_AT + NAME * k:HERO_AT + NAME * (k + 1)] for k, h in enumerate(HEROES)}
    return out, u[MARK_AT:MARK_AT + MARK_BYTES], u[LEADER_AT:LEADER_AT + NAME], heroes


def class_row(x033, c, cls):
    p = X033_ROWS
    while x033[p] != 0xFF:
        if x033[p] == c and x033[p + 1] == cls: return x033[p:p + ROW]
        p += ROW
    return None


def rebuild(s3, x033, heroes, names=None, keep_class_stats=False):
    """the left-out bytes of each character but the recompute's (+0x2A, +0x2B, +0x85-+0x94, +0xA6, +0xAA, +0xAB, +0xAE):
    the name (a hero's saved one; else NAMES[c], the text's, when given), the class row's
    block +0x4E-+0x61 (and +0x19-+0x23 unless kept), the specials from the row and the weapon skills' levels"""
    s3 = bytearray(s3)
    for c in range(CHAR_N):
        b = CHARS_AT + REC * c
        r = s3[b:b + REC]
        if c in heroes: r[0:NAME] = heroes[c]
        elif names is not None: r[0:NAME] = names[c]
        r[14] = 0
        w = class_row(x033, c, r[0x78])
        if w is not None:
            r[0x4E:0x62] = w[0x67:0x7B]
            if not keep_class_stats: r[0x19:0x24] = w[0x5C:0x67]
            for k in range(4):
                t, lv = r[0x62 + 4 * k], r[0x63 + 4 * k]
                for j in range(4):
                    if w[0x73 + j] == t: break
                else:
                    continue
                for l in range(min(lv, 3)):
                    r[0x38 + 3 * j + l] = w[0x4E + 3 * j + l]
        s3[b:b + REC] = r
    return bytes(s3)


RECOMPUTE = set([0x2A, 0x2B, 0xA6, 0xAA, 0xAB, 0xAE]) | set(range(0x85, 0x95))


# ---- the Storage Extension (stage h; save_unified.h SU_KEEP, the user's decisions of 23 Nov 2026) --------------------
# the field groups the floor leaves out that a build may keep instead: (id, bit, [(record offset, bytes)], characters).
# Keep equal to save_unified.h SU_KEEP_RUNS and the catalog's storage-extension (tools/builder/catalog.py KEEP_FIELDS)
KEEP_GROUPS = [('names', 1, [(0x00, 15)], 'non-heroes'), ('specials', 2, [(0x38, 12)], 'all'),
               ('turns_regen', 4, [(0x19, 3)], 'all'), ('resistances', 8, [(0x1C, 8)], 'all'),
               ('element', 16, [(0x50, 1)], 'all'), ('weapon_types', 32, [(0x5A, 4)], 'all'),
               ('accessory_types', 64, [(0x5E, 4)], 'all'), ('class_rest', 128, [(0x4E, 2), (0x51, 9)], 'all')]
STORAGE_HEAD = 4                                # the block's {id 1, version 1, u16 its data's bytes}


def keep_chars(who):
    return [c for c in range(CHAR_N) if who == 'all' or c not in HEROES]


def keep_bytes(groups):
    """the storage block's data bytes for GROUPS (a bit mask or ids)"""
    bits = groups if isinstance(groups, int) else sum(b for i, b, _, _ in KEEP_GROUPS if i in groups)
    return sum(sum(n for _, n in runs) * len(keep_chars(who)) for _, b, runs, who in KEEP_GROUPS if bits & b)


def storage_block(s3, bits):
    """the storage block of an S3-layout save's records (save_unified.h su_store, su_keep): head, then each group's runs
    in bit order, each run every character's bytes in turn"""
    out = bytearray([1, 1]) + struct.pack('>H', keep_bytes(bits))
    for _, b, runs, who in KEEP_GROUPS:
        if not bits & b: continue
        for o, n in runs:
            for c in keep_chars(who):
                out += s3[CHARS_AT + REC * c + o:CHARS_AT + REC * c + o + n]
    return bytes(out)


# ---- original S1 and S2 files widened into S3's layout (stage c; save_unified.h su_widen, SAVE_FORMAT.md 11.3, 3) ----
ORIG_CHARS = 0x23F8                             # their 21 or 40 records, after 34 monster records at +0xC98
ORIG_SIZE = {1: 0x3268, 2: 0x3F78, 3: S3_BYTES} # by the word's digit (su_refused: another size is refused)
ITEM_FIRST, ITEM_ROWS_N = 300, 18               # banks.h BANK_ITEM_FIRST, BANK_ITEM_ROWS_N (own items' bytes from 255 down)
REGISTRY = os.path.join(HERE, '..', 'data', 'registry', 'items.json')


def own_items():
    """{(digit, the disc's id): the merged id} of S1's and S2's own items (data/registry/items.json, "from" S1 / S2)"""
    import json
    reg = json.load(open(REGISTRY, encoding='utf-8'))
    return {(int(it['from'][1]), int(it['record'], 16)): int(it['id'], 16) for it in reg['items'] if it['from'] in ('S1', 'S2')}


def item_id(k, digit, own):
    return own.get((digit, k), k)


def rare_index(x002):
    """X002's rare-item index (x002_rare_init, 0x0602C0B4): a byte from 150 for each of items 0-299 with row flag 0x80"""
    out, nxt = [0] * 300, 150
    for i in range(300):
        if x002[0x0602D54C - 0x0602A000 + 24 * i + 3] & 0x80: out[i] = nxt; nxt += 1
    return out


def count_set(t, k, v, rare):
    """X002's x002_count_set (0x0602C1A0) with the scenario banks: the build's counts table"""
    k &= 0x1FF
    if k > 299:
        if k >= ITEM_FIRST + ITEM_ROWS_N: return
        t[255 + ITEM_FIRST - k] = min(v, 9); return
    if rare[k]: t[rare[k]] = min(v, 99); return
    v = min(v, 9)
    t[k // 2] = (t[k // 2] & 0xF0) | v if k & 1 else (t[k // 2] & 0x0F) | (v << 4)


def widen(orig, chars, rare, own=None):
    """an original S1 or S2 file -> S3's layout as su_widen leaves it (before X002's load): the records moved, monsters
    34-59 cleared, characters past the file's from CHARS (the game's, 60 x 176 bytes), the own items' ids, the depot and
    deals (a byte per id in S1 and S2) into the build's counts; an S2 file's Julian from 31 to 7 (31 CHARS's)"""
    own = own_items() if own is None else own
    digit = (orig[11] >> 4) & 15
    n = 40 if digit == 2 else 21
    out = bytearray(orig[:0xC98 + 34 * REC]) + bytes(S3_BYTES - (0xC98 + 34 * REC))
    out[CHARS_AT:CHARS_AT + n * REC] = orig[ORIG_CHARS:ORIG_CHARS + n * REC]
    out[CHARS_AT + n * REC:CHARS_AT + CHAR_N * REC] = chars[n * REC:CHAR_N * REC]
    for base in [CHARS_AT + REC * c for c in range(n)] + [0xC98 + REC * m for m in range(34)]:
        for o in range(0x2C, 0x38, 2):
            w = struct.unpack_from('>H', out, base + o)[0]
            if w: struct.pack_into('>H', out, base + o, (w & ~0x1FF) | item_id(w & 0x1FF, digit, own))
    if digit == 2:
        # (dfx1, 22 Dec 2026) S2's Julian from its 31 to 7, where the unified game keeps him (su_widen's su_julian): his record,
        # force nibble (the high halves of flag bytes 3 and 15) and friendships with the others (pair lo < hi at
        # 0x5AC + (hi - 1) hi / 2 + lo); 31 the game's (CHARS), its nibble and friendships 0; pair (7, 31) as it is
        pair = lambda a, b: 0x5AC + (max(a, b) - 1) * max(a, b) // 2 + min(a, b)
        out[CHARS_AT + 7 * REC:CHARS_AT + 8 * REC] = out[CHARS_AT + 31 * REC:CHARS_AT + 32 * REC]
        out[CHARS_AT + 31 * REC:CHARS_AT + 32 * REC] = chars[31 * REC:32 * REC]
        out[0x1AC + 3] = (out[0x1AC + 3] & 0x0F) | (out[0x1AC + 15] & 0xF0)
        out[0x1AC + 15] &= 0x0F
        for c in range(60):
            if c in (7, 31): continue
            out[pair(7, c)], out[pair(31, c)] = out[pair(31, c)], 0
    for t in (0x3AC, 0x4AC):
        src, tab = orig[t:t + 0x100], bytearray(0x100)
        for k in range(1, 0x100):
            if src[k]: count_set(tab, item_id(k, digit, own), src[k], rare)
        out[t:t + 0x100] = tab
    return bytes(out)


def bram_files(img):
    """the files of a backup-RAM image: raw (Beetle .bkr, 64-byte blocks), byte-interleaved (the odd bytes hold the data:
    an internal 64 KB dump, 64-byte blocks; an external 1 MB one, 512-byte blocks), or a plain save file (none)"""
    from bram import files
    if img[1:8:2] == b'BcUR' or img[1:16:2] == b'BackUpRam Forma'[:8]: img = img[1::2]
    if img[:8] != b'BackUpRa': return []
    for bs in ((64, 512) if len(img) <= 0x8000 else (512, 64)):
        try:
            fs = files(img, bs)
        except Exception:
            continue
        if fs: return fs
    return []


def census(paths):
    W = os.environ.get('SF3_WORK', os.path.normpath(os.path.join(HERE, '..', '..', '..', 'Work')))
    x033 = open(os.path.join(W, 'S3', 'X033.BIN'), 'rb').read()
    if not paths:
        paths = sorted(glob.glob(os.path.join(W, 'incoming', 'saves_2026-11-02', '*')) + glob.glob(os.path.join(W, 'saves', '*')))
    seen, saves, recs, diffs, names_from = set(), 0, 0, {}, {}
    for p in paths:
        try: fs = bram_files(open(p, 'rb').read())
        except Exception: continue
        for f in fs:
            d = f['data']
            if not f['name'].startswith('SFORCE33') or len(d) != S3_BYTES or struct.unpack_from('>I', d, 8)[0] & 0xFFF0 != 0xF330: continue
            h = hashlib.sha1(d).digest()
            if h in seen: continue
            seen.add(h); saves += 1
            u = pack(d)
            assert len(u) == size() and is_unified(u)
            back, mark, lead, heroes = unpack(u)
            # non-hero names come from the text on load; the census takes them from the save itself, so the name check
            # is the heroes' and the leader's (the text is the same file for every S3 save)
            nm = {c: d[CHARS_AT + REC * c:CHARS_AT + REC * c + NAME] for c in range(CHAR_N)}
            out = rebuild(back, x033, heroes, nm)
            assert out[8:CHARS_AT] == d[8:CHARS_AT]      # (+0 and +4: the size and sum of the unified file)
            for c in range(CHAR_N):
                a, b = d[CHARS_AT + REC * c:CHARS_AT + REC * (c + 1)], out[CHARS_AT + REC * c:CHARS_AT + REC * (c + 1)]
                recs += 1
                bad = [o for o in range(REC) if a[o] != b[o] and o not in RECOMPUTE]
                if bad:
                    key = (c, tuple(bad))
                    diffs.setdefault(key, []).append(os.path.basename(p) + ':' + f['name'])
            if lead != d[CHARS_AT + REC * d[12 + 0x100]:CHARS_AT + REC * d[12 + 0x100] + NAME]:
                diffs.setdefault(('leader name',), []).append(os.path.basename(p) + ':' + f['name'])
    print(f'{saves} distinct S3 saves, {recs} character records: packed ({size()} bytes each, {internal_blocks(size())} '
          f'blocks; the original {S3_BYTES}, {internal_blocks(S3_BYTES)}), unpacked and rebuilt with S3\'s X033')
    # expected: +0x52, the AI class, which every battle zeroes and the rebuild takes from the class row (its one reader
    # forces class 0 for characters: SAVE_FORMAT.md section 2); the debug-edited class saves (classes the character has
    # no row for, which set-class refuses: SAVE_FORMAT.md section 9)
    debug = ('Sc3-class1', 'Sc3-class2', 'Sc3-class3')
    exp = {k: v for k, v in diffs.items() if len(k) == 2 and (k[1] == (0x52,) or all(any(d in x for d in debug) for x in v))}
    unexp = {k: v for k, v in diffs.items() if k not in exp}
    n52 = sum(len(v) for k, v in exp.items() if k[1] == (0x52,))
    print(f'records whose bytes (the recompute\'s aside) differ from the save: {sum(len(v) for v in diffs.values())}; '
          f'expected {sum(len(v) for v in exp.values())} (+0x52, the AI class after a battle: {n52}; the debug-edited class '
          f'saves: {sum(len(v) for v in exp.values()) - n52}), unexpected {sum(len(v) for v in unexp.values())}')
    for k, v in sorted(unexp.items(), key=lambda kv: -len(kv[1]))[:20]:
        print(f'  {k}: {len(v)} ({", ".join(v[:4])})')
    return 0 if not unexp else 1


def sizes():
    rows = [('a Standalone (S1, S2, S3, the PD\'s Special Battle games)', ()),
            ('the Synchronology, battle numbering off', ('campaign',)),
            ('  with the continuation record', ('campaign', 'continuation')),
            ('the Synchronology, numbering 1 and a Gaiden bank', ('campaign_n1', 'gaiden_n1')),
            ('  with the continuation record', ('campaign_n1', 'gaiden_n1', 'continuation')),
            ('the Synchronology, numbering 2 and a Gaiden bank', ('campaign_n2', 'gaiden_n2')),
            ('  with the continuation record', ('campaign_n2', 'gaiden_n2', 'continuation')),
            ('a Standalone, every storage group (stage h)', ('storage_all',)),
            ('the Synchronology, numbering off, every storage group', ('campaign', 'storage_all')),
            ('the Synchronology, numbering 2, Gaiden, record, every group', ('campaign_n2', 'gaiden_n2', 'continuation', 'storage_all')),
            ('the Synchronology as the owner\'s plan (campaign 2,652 with colours)', (2652, 'continuation')),
            ('  with the Skill Tree', (2652, 'continuation', 'skill_tree')),
            ('  with Extended Items (xit3, layout A)', (2652, 'continuation', 'extended_items_sync')),
            ('  with the Skill Tree and Extended Items', (2652, 'continuation', 'skill_tree', 'extended_items_sync')),
            ('a Standalone with the Skill Tree and Extended Items', ('skill_tree', 'extended_items'))]
    print(f'X032\'s buffer: {S3_BYTES} bytes; with the file menu\'s lists moved (a larger file): {ROOM_LARGE}. The unified layout: '
          f'{BLOCKS_AT} bytes before any block.')
    for t, b in rows:
        n = size(b)
        room = S3_BYTES if n <= S3_BYTES else ROOM_LARGE
        print(f'{t:62s} {n:6,d} bytes {internal_blocks(n):4d} blocks; room {room:,d} ({"the buffer" if room == S3_BYTES else "lists moved"}) '
              f'{room - n:+6,d}{"" if n <= ROOM_LARGE else "  DOES NOT FIT"}')


if __name__ == '__main__':
    if len(sys.argv) > 1 and sys.argv[1] == 'census': sys.exit(census(sys.argv[2:]))
    if len(sys.argv) > 1 and sys.argv[1] == 'sizes': sys.exit(sizes())
    print(__doc__)
