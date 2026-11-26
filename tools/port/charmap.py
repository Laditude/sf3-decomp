"""Character ids in ported scene files: rewrite a source scenario's character ids to the unified ones
(docs/PORT_S2.md §10, docs/ENGINE_NOTES.md). S2 uses 0x1F for Julian and 0x28 for Gracia, where S3
(whose ids the unified game keeps) has Julian 7 and Gracia 0x1F.

Where a scene names a character (S3 engine, after retarget.py; slots from docs/SCENE_API.md):
  - arguments: `mov #id,r4` (r5 for the second actor of some calls) feeding a call to an X022 (field
    and cutscene library) or X002 (game state) export that takes an actor or character id, or a face
    id (faces 0-59 are the characters' portraits: S2 KAO040.DAT is S3 KAO031.DAT, Gracia);
  - actor placement lists (24-byte records, s16 code <= 59 = that character) passed to X022 8/9 and,
    in field scenes, the header's list (slot 3);
  - character sprite lists ({s16 character, s16 variant} pairs ended by -1) passed to X022 4
    (load_char_sprites): the set loaded must be the one of the character the placement lists name (24 Nov
    2026, docs/OPEN_ISSUES.md O60: S2's epilogue X1HNEND loaded character 31's set, S3's Gracia, for the
    actor list's 0x1F that had become 7, Julian, who then had no sprite);
  - talk table keys (keys < 0x10000 are actor ids): header slot 1's table, or the tables the caller
    names (port_scenes.talk_tables: also those the scene switches in through X022 slot 10);
  - battle placement slots (0x5B guest and -3 override slots: character id at slot +12).
Every site is changed once, with the map applied simultaneously ({0x1F: 7, 0x28: 0x1F} never chains).
remap(data, kind, cmap) -> (new bytes, counts, sites)."""
import struct

B = 0x0605E000
X022, X002 = 0x06070000, 0x0602A000
X022_R4 = {11, 12, 16, 18, 19, 20, 21, 22, 23, 24, 25, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
           41, 42, 43, 44, 45, 47, 49, 83, 84, 93, 95, 96}
X022_FACE_R4 = {26, 27, 98, 99, 100, 101}           # face id (character c's portrait: c + 60 x tier)
X022_R5 = {42, 43}                                  # second actor (turn toward, face each other)
X022_R6 = {24, 25}                                  # face id (say_face)
X022_TABLES = {8, 9}                               # r4 = actor placement list
X022_SPRITES = {4}                                 # r4 = character sprite list (load_char_sprites)
X002_R4 = {11, 23, 24, 25, 27, 64, 67,             # character id in r4: the record, force ops, and every
           34, 35, 36, 37, 42, 43, 45, 46, 47, 48,  # export that passes r4 to the record getter 0x0602A3F8
           53, 55, 56, 57, 58, 59, 60, 61, 62, 63, 78, 81}   # (items, equipment, class, stats)
X002_R4X4 = {21, 22}                               # 4 x character id (first force-value flag)
CALLS = (0x400B, 0x402B)                           # jsr @rn, jmp @rn (tail call)


def _w(d, k): return d[k] << 8 | d[k + 1]


def _writes(w, reg):
    """does instruction word w write register `reg`? (SH-2; errs towards yes)"""
    t, n, lo = w >> 12, (w >> 8) & 15, w & 15
    if n != reg: return False
    if t in (0x3, 0x5, 0x6, 0x7, 0x9, 0xD, 0xE): return True
    if t == 0x2: return lo in (0x4, 0x5, 0x6, 0x9, 0xA, 0xB, 0xD)   # mov.x Rm,@-Rn; and/xor/or; xtrct
    if t == 0x4: return w & 0xF0FF not in CALLS
    if t == 0x0: return lo in (0x2, 0x9, 0xA, 0xC, 0xD, 0xE)       # stc/movt/sts/mov.x @(r0,Rm),Rn
    return False


def _is_call(w): return w & 0xF0FF in CALLS or w >> 12 == 0xB or w & 0xF0FF == 0x0003   # jsr/jmp/bsr/bsrf


def _arg_site(d, i, reg):
    """offset of the `mov #imm,reg` that sets `reg` for the call at i, or None if unsure"""
    ds = _w(d, i + 2)                               # the delay slot runs before the call
    if ds >> 8 == 0xE0 | reg: return i + 2
    if _writes(ds, reg): return None
    for j in range(i - 2, max(-2, i - 40), -2):
        w = _w(d, j)
        if j >= 2 and _is_call(_w(d, j - 2)): return None   # j is another call's delay slot
        if w >> 8 == 0xE0 | reg: return j
        if _writes(w, reg) or _is_call(w) or w in (0x000B, 0x002B) or w >> 12 == 0xA: return None
    return None


def _call_target(d, i):
    """the address a `jsr @rn` at i calls, when rn (r0-r7) comes from a `mov.l @(disp,PC),rn` just before"""
    n = (_w(d, i) >> 8) & 15
    for j in range(i - 2, max(-2, i - 40), -2):
        x = _w(d, j)
        if x >> 12 == 0xD and (x >> 8) & 15 == n:
            a = ((j + 4) & ~3) + 4 * (x & 0xFF)
            return struct.unpack_from('>I', d, a)[0] if a + 4 <= len(d) else None
        if _writes(x, n) or (j != i - 2 and _is_call(x)): return None
    return None


def _saved_reg_targets(d):
    """{offset of `jsr @rn`: address} for calls through r8-r14, which scenes load with a function address
    once at the start of a function and keep across calls. A forward pass: a PC-relative load sets the
    register, any other write forgets it, and a push (`mov.l rn,@-r15`, the next function's prologue)
    forgets it; pops (early-return epilogues) keep it, since code after them is the same function.
    Literal pool words are skipped (a message id such as 0x08CC would read as a write to r8)."""
    known, out, pool = {}, {}, set()
    for j in range(0, len(d) - 1, 2):              # literal pools are data: words PC-relative loads read
        x = _w(d, j)
        if x >> 12 == 0x9: pool.add(j + 4 + 2 * (x & 0xFF))
        elif x >> 12 == 0xD: a = ((j + 4) & ~3) + 4 * (x & 0xFF); pool |= {a, a + 2}
    for j in range(0, len(d) - 1, 2):
        if j in pool: continue
        x = _w(d, j); n = (x >> 8) & 15
        if x & 0xF0FF == 0x400B and n in known: out[j] = known[n]; continue
        if x >> 12 == 0xD and n >= 8:
            a = ((j + 4) & ~3) + 4 * (x & 0xFF)
            if a + 4 <= len(d): known[n] = struct.unpack_from('>I', d, a)[0]
            continue
        if x & 0xF00F == 0x2006 and n == 15: known.pop((x >> 4) & 15, None); continue   # push rm
        if x & 0xF00F == 0x6006 and (x >> 4) & 15 == 15: continue                        # pop rn
        if n >= 8 and _writes(x, n): known.pop(n, None)
    return out


def _pc_literal(d, j, reg):
    """the value a `mov.l @(disp,PC),reg` at j loads, or None"""
    x = _w(d, j)
    if x >> 8 != 0xD0 | reg: return None
    a = ((j + 4) & ~3) + 4 * (x & 0xFF)
    return struct.unpack_from('>I', d, a)[0] if a + 4 <= len(d) else None


def r4_literal(d, i):
    """the pointer a call at i takes in r4 when a `mov.l @(disp,PC),r4` sets it nearby (its delay slot first), or None"""
    for j in [i + 2] + list(range(i - 2, max(-2, i - 40), -2)):
        v = _pc_literal(d, j, 4)
        if v is not None: return v
        if _writes(_w(d, j), 4): return None
    return None


def face_map(cmap):
    """character faces at both of S2's tiers: c and c + 60"""
    return {**cmap, **{k + 60: v + 60 for k, v in cmap.items()}}


def talk_entries(d, t, base=B):
    """A talk table's entries [(offset, key, action)] from address t (12-byte entries {u32 key, u16
    condition, u16 0, u32 action}), or None when the end key 0xFFFF0000 doesn't come before the
    file's end (not a talk table)."""
    out, o = [], t - base
    while 0 <= o and o + 12 <= len(d):
        key = struct.unpack_from('>I', d, o)[0]
        if key == 0xFFFF0000: return out
        out.append((o, key, struct.unpack_from('>I', d, o + 8)[0])); o += 12
    return None


def remap(data, kind, cmap, talk=None):
    d = bytearray(data); cnt = {'args': 0, 'actors': 0, 'sprites': 0, 'talk': 0, 'battle': 0}; sites = []; done = set()
    if not cmap: return bytes(d), cnt, sites
    x4 = {4 * k: 4 * v for k, v in cmap.items()}
    fmap = face_map(cmap)

    def put8(o, m, what):
        if o in done or d[o] not in m: return
        sites.append((o, what, d[o], m[d[o]])); d[o] = m[d[o]]; done.add(o); cnt[what.split()[0]] += 1

    def put16(o, what):
        v = struct.unpack_from('>h', d, o)[0]
        if o in done or v not in cmap: return
        sites.append((o, what, v, cmap[v])); struct.pack_into('>h', d, o, cmap[v]); done.add(o); cnt[what.split()[0]] += 1

    tables = set(); sprite_lists = set(); saved = _saved_reg_targets(d)
    for i in range(0, len(d) - 3, 2):
        if _w(d, i) & 0xF0FF not in CALLS: continue
        t = saved.get(i) or _call_target(d, i)
        if t is None: continue
        regs = []
        if X022 <= t < X022 + 12 * 110 and (t - X022) % 12 == 0:
            s, lib = (t - X022) // 12, 'X022'
            if s in X022_R4: regs.append((4, cmap))
            if s in X022_FACE_R4: regs.append((4, fmap))
            if s in X022_R5: regs.append((5, cmap))
            if s in X022_R6: regs.append((6, fmap))
            if s in X022_TABLES | X022_SPRITES:     # the list pointer: a literal loaded into r4 nearby
                v = r4_literal(d, i)
                if v is not None: (tables if s in X022_TABLES else sprite_lists).add(v)
        elif X002 <= t < X002 + 12 * 90 and (t - X002) % 12 == 0:
            s, lib = (t - X002) // 12, 'X002'
            if s in X002_R4: regs.append((4, cmap))
            if s in X002_R4X4: regs.append((4, x4))
        else:
            continue
        for reg, m in regs:
            j = _arg_site(d, i, reg)
            if j is not None: put8(j + 1, m, f'args {lib}.{s} r{reg}')
    header = len(d) >= 0x6C and struct.unpack_from('>I', d, 0)[0] == 0xD001402B
    if kind == 'field' and header:
        tables.add(struct.unpack_from('>I', d, 0x24)[0])
    for t in sorted(tables):
        o = t - B
        while 0 <= o and o + 24 <= len(d):
            code = struct.unpack_from('>h', d, o)[0]
            if code == -1: break
            put16(o, f'actors list {t:08X}')
            o += 24
    for t in sorted(sprite_lists):                  # {s16 character, s16 variant} pairs, -1 ends
        o = t - B
        while 0 <= o and o + 4 <= len(d):
            if struct.unpack_from('>h', d, o)[0] == -1: break
            put16(o, f'sprites list {t:08X}')
            o += 4
    if kind == 'field' and header:                  # talk table keys
        for t in (talk if talk is not None else [struct.unpack_from('>I', d, 0x0C)[0]]):
            for o, key, act in talk_entries(d, t) or []:
                if key < 0x10000: put16(o + 2, 'talk key')
    if kind == 'battle' and header:                 # placement slots naming a character
        rl = lambda a: struct.unpack_from('>I', d, a - B)[0] if B <= a <= B + len(d) - 4 else 0
        q = rl(rl(B + 0x24))
        for ti in range(5):
            t = rl(q + 4 * ti) if q else 0
            if not t or not B <= t < B + len(d) - 0x0A: continue
            n = struct.unpack_from('>h', d, t - B)[0]
            if not 0 < n or t - B + 0x0A + 0x34 * n > len(d): continue
            for k in range(n):
                s = t - B + 0x0A + 0x34 * k
                sid = struct.unpack_from('>h', d, s)[0]
                if sid == 0x5B or (sid == -3 and d[s + 12] <= 59): put8(s + 12, cmap, f'battle table {ti} slot {k}')
    return bytes(d), cnt, sites


NAME_CODE = 0x11                                    # dialogue: name of character P - 1, from its record
NAME_BASE = 0x13A                                   # X5JINMEI: character names from id 0


def names(bank, base=NAME_BASE):
    """character names 0-59 of a disc's name bank (x5lib.X5; S2/S3 X5JINMEI at 0x13A, S1 every bank at
    0x137) as code tuples"""
    return [tuple(c for c in bank.strings[base + i] if c) for i in range(60)]


S1_POSSESSIVE = 0x1C        # S1's dialogue code 28: the possessive (see possessive())
LEADER_CODE = 0x10          # dialogue: the force leader's name (game state +0x100: S1's story is Synbios's, character 0)
UNIT_ARG_CODE = 0x12        # dialogue: the name of a unit the script passes as an argument (a runtime name)
RUNTIME = -1                # possessive(): a name only known when the line is shown


def possessive(codes, src_names, code=S1_POSSESSIVE):
    """S1's possessive code written out as text (25 Nov 2026, playtest P10; US original's forms 26 Nov, request 29).
    S1's X003 expands code 28 (0x060376B8, jump-table case 28 at 0x06037972) to "'" followed by "s" unless the last code
    its expansion put (0x06039450, set by 0x06037A3C for every expanded name or number) is 's' or 'S': "Prince
    {Medion}{28} army" = "Prince Medion's army", "{Synbios}{28} lead" = "Synbios' lead". It takes no parameter. S3's
    code 28 is another code with two parameters (x003_expand: a name of a length), so in S3's engine S1's line read
    the two text codes after it as a character and a length ("Prince MedionGraciarmy": 0x20 ' ' -> character 31,
    Gracia). The code follows a name code, three forms:
      0x11 P   a named character: the name is known here (the source's, which name_codes keeps or writes out), so
               the original's own choice is made ("Medion's", "Synbios'"); a P outside 1-60 is a runtime name
      0x10     the force leader (x003_expand code 16 reads game state +0x100, which S1's story keeps at 0 = Synbios,
               the first name): the original's "Synbios'"
      0x12     a unit the script passes (a character or a monster, only known when the line is shown): "'s", as
               S3's own text writes it ("{0012}'s hands are full"; the original's "Synbios'" for a unit named
               ...s can't be told here and S3's engine has no such rule)
    The US original uses all three (the translation's lines, which read 0x11 P only, never reached the others);
    anything else stops the port. -> (codes, possessives written out)"""
    import x5lib
    params = dict(x5lib.CTRL_PARAMS); params.pop(code, None)
    out, k, n, last = [], 0, 0, None
    while k < len(codes):
        c = codes[k]
        if c == 0:
            out += codes[k:]; break
        if c == code:
            if last is None:
                raise ValueError(f'S1 possessive code {code:#x} not right after a name code: {codes}')
            out += [0x27] + ([] if last in (0x73, 0x53) else [0x73])
            n += 1; k += 1; last = None; continue
        p = params.get(c, 0) if c < 0x20 else 0
        if c == NAME_CODE and k + 1 < len(codes):
            last = src_names[codes[k + 1] - 1][-1] if 0 < codes[k + 1] <= 60 else RUNTIME
        elif c == LEADER_CODE:
            last = src_names[0][-1]
        elif c == UNIT_ARG_CODE:
            last = RUNTIME
        else:
            last = None
        out += codes[k:k + 1 + p]; k += 1 + p
    return out, n


def name_codes(codes, src_names, dst_names, cmap):
    """A dialogue string's character-name codes (0x11, id + 1) for the unified roster, whose records
    are S3's: the same name at the same id is kept; a remapped character gets its new id; any other
    name (S2's story characters at ids S3 gives to party members) is written out as text.
    -> (codes, names changed)"""
    import x5lib
    out, k, n = [], 0, 0
    while k < len(codes):
        c = codes[k]
        if c == 0:
            out += codes[k:]; break
        if c == NAME_CODE and k + 1 < len(codes):
            i = codes[k + 1] - 1
            if 0 <= i < 60 and src_names[i] != dst_names[i]:
                j = cmap.get(i)
                out += [NAME_CODE, j + 1] if j is not None and dst_names[j] == src_names[i] else list(src_names[i])
                n += 1; k += 2; continue
        p = x5lib.CTRL_PARAMS.get(c, 0) if c < 0x20 else 0
        out += codes[k:k + 1 + p]; k += 1 + p
    return out, n
