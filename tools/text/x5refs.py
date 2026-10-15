"""Find message-id references in scene files (X1*.BIN) - the sites a converter renumbers.

    python -I x5refs.py TAG [TAG ...] [--all] [--out DIR]

How scenes print dialogue (all scenarios): the scene code loads a 32-bit literal (mov.l
@(disp,PC),Rn) holding the FIRST message id of a conversation and stores it into the
"current message" global (S1 0x06022144, S2 0x06023984, S3 0x06023B04, PD 0x06023AD4, usually
written as mov.l Rn,@(20,Rm) with Rm = global - 20), then calls the talk function of X022
(module at 0x06070000; e.g. S3 X022 0x06070FE4: print *global via X003 slot 14, then
*global += 1) once per message. Only the first id of each run appears in the code; the
following messages are reached by the increment, so a dialogue block must move as a whole
(constant shift). Some ids are passed directly in r4..r7 to X003 print functions or to local
helpers. Flag ids share the numeric range (X002 0x0602A090/0x0602A09C take flag numbers in r4),
so ids are classified by use, never by value alone.

Per scene (from the X002 scene table) every literal load whose value lies in [first, count) of
the scene's X5 bank is reported with its use: 'curmsg' (stored to the global), 'arg rN ->
target' (passed to a call), 'other'. With --all, first = 1 (also shared-range ids); default
first = the bank's dialogue start from ranges_TAG.json (run x5ranges.py first).
Writes DIR/msgrefs_TAG.csv.

apply_shift(data, base, sites, delta) adds delta to the literal-pool words of the given sites
(refusing pool words that are also loaded by non-message sites).
"""
import argparse, collections, csv, json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import x5lib

CURMSG = {'S1': 0x06022144, 'S2': 0x06023984, 'S3': 0x06023B04, 'PD': 0x06023AD4}
X1BASE = {'S1': 0x0605F000, 'S2': 0x0605E000, 'S3': 0x0605E000, 'PD': 0x0605E000}
SCENE_TABLE = {'S1': 0x47A4, 'S2': 0x4BD8, 'S3': 0x57D0, 'PD': 0x58BC}


def literal_loads(d, base):
    """Yield (offset, reg, pool_offset, value, size) for every PC-relative literal load."""
    for o in range(0, len(d) - 1, 2):
        w = struct.unpack_from('>H', d, o)[0]
        pc = base + o
        if w >> 12 == 9:
            a = pc + 4 + (w & 0xFF) * 2 - base
            if a + 2 <= len(d):
                yield o, (w >> 8) & 15, a, struct.unpack_from('>H', d, a)[0], 2
        elif w >> 12 == 0xD:
            a = ((pc + 4) & ~3) + (w & 0xFF) * 4 - base
            if 0 <= a and a + 4 <= len(d):
                yield o, (w >> 8) & 15, a, struct.unpack_from('>I', d, a)[0], 4


def written_regs(w):
    """The general registers an SH-2 instruction writes (PR, MAC, T and memory left out). Build 68:
    the scans used a test that knew only some instruction groups, so a register overwritten by e.g.
    mov.l @(disp,Rm),Rn or movt still counted as holding the id it was loaded with."""
    hi, n, m, lo = w >> 12, (w >> 8) & 15, (w >> 4) & 15, w & 15
    if hi == 0:
        if lo in (0xC, 0xD, 0xE): return {n}                       # mov.x @(R0,Rm),Rn
        if lo == 0xF: return {n, m}                                 # mac.l @Rm+,@Rn+
        if lo in (2, 0xA) and m <= 2: return {n}                    # stc sr/gbr/vbr,Rn; sts mach/macl/pr,Rn
        if w & 0xFF == 0x29: return {n}                             # movt Rn
        return set()
    if hi == 2: return {n} if lo in (4, 5, 6, 9, 0xA, 0xB, 0xD) else set()   # mov.x Rm,@-Rn; and xor or xtrct
    if hi == 3: return {n} if lo in (4, 8, 0xA, 0xB, 0xC, 0xE, 0xF) else set()   # div1 sub subc subv add addc addv
    if hi == 4:
        x = w & 0xFF
        if x in (0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x10, 0x18, 0x19, 0x20, 0x21, 0x24, 0x25, 0x28, 0x29):
            return {n}                                              # shifts, rotates, dt
        if x in (0x02, 0x12, 0x22, 0x03, 0x13, 0x23, 0x06, 0x16, 0x26, 0x07, 0x17, 0x27):
            return {n}                                              # sts.l/stc.l ..,@-Rn; lds.l/ldc.l @Rm+,..
        return {n, m} if lo == 0xF else set()                       # mac.w @Rm+,@Rn+
    if hi in (5, 7, 9, 0xD, 0xE): return {n}
    if hi == 6: return {n, m} if lo in (4, 5, 6) else {n}           # mov.x @Rm+,Rn also moves Rm
    if hi == 8: return {0} if n in (4, 5) else set()                # mov.b/w @(disp,Rm),R0
    if hi == 0xC: return {0} if n in (4, 5, 6, 7, 9, 0xA, 0xB) else set()   # @(disp,GBR),R0, mova, and/xor/or #imm
    return set()


_pools = {}


def pool_words(d, base):
    """Offsets of the halfwords PC-relative loads read (literal pools: data, not code), cached per file"""
    key = (bytes(d), base)
    if key not in _pools:
        if len(_pools) > 16: _pools.clear()
        s_ = set()
        for o, n, a, v, s in literal_loads(d, base): s_.update(range(a, a + s, 2))
        _pools[key] = s_
    return _pools[key]


def branch_targets(d, base):
    """Offsets that bt/bf(/s), bra and bsr jump to: places a second path enters. Literal-pool words are
    data, not branches (0x0602A330's low half reads as bra: X1OBHONJ's ids were taken for targets)."""
    pool = pool_words(d, base)
    out = set()
    for q in range(0, len(d) - 1, 2):
        if q in pool: continue
        w = struct.unpack_from('>H', d, q)[0]
        if w >> 8 in (0x89, 0x8B, 0x8D, 0x8F): out.add(q + 4 + 2 * ((w & 0xFF) - (0x100 if w & 0x80 else 0)))
        elif w >> 12 in (0xA, 0xB): out.add(q + 4 + 2 * ((w & 0xFFF) - (0x1000 if w & 0x800 else 0)))
    return out


def literal_at(d, base, q):
    """the literal a mov.l / mov.w @(disp,PC),Rn at offset q loads, or None"""
    w = struct.unpack_from('>H', d, q)[0]
    if w >> 12 == 0xD:
        a = ((base + q + 4) & ~3) + (w & 0xFF) * 4 - base
        return struct.unpack_from('>I', d, a)[0] if 0 <= a and a + 4 <= len(d) else None
    if w >> 12 == 9:
        a = q + 4 + (w & 0xFF) * 2
        return struct.unpack_from('>h', d, a)[0] & 0xFFFFFFFF if 0 <= a and a + 2 <= len(d) else None
    return None


def resolve_back(d, base, q, m, depth=0):
    """Value of register m just before offset q: the last write to it, walking back within the
    function (up to its prologue's sts.l pr,@-r15: every function that calls saves PR; an rts on the
    way can be an early return), when that is a literal load or a copy of a register that resolves; a
    call in between loses r0-r7. Build 68: call targets held in a callee-saved register loaded in the
    prologue (jsr @r9, r9 = X002 flag_test) were unknown, and an id passed to them counted as a
    message."""
    pool = pool_words(d, base)
    for p in range(q - 2, max(q - 0x1000, -2), -2):
        if p in pool: continue                                       # literal-pool data (X1BTL112: 0x2A14)
        w = struct.unpack_from('>H', d, p)[0]
        if w == 0x4F22: return None                                  # the function's prologue
        if m < 8 and (w >> 12 == 0xB or w & 0xF0FF in (0x400B, 0x0003)): return None
        if w & 0xF0FF == 0x60F6: continue                            # mov.l @r15+,Rn: an early return's epilogue
        if m in written_regs(w):
            if w >> 12 in (0xD, 9): return literal_at(d, base, p)
            if w >> 12 == 6 and w & 15 == 3 and depth < 4: return resolve_back(d, base, p, (w >> 4) & 15, depth + 1)
            return None
    return None


def classify(d, base, o, n, regvals, curmsg):
    """Use of register n loaded at offset o: scan forward a few instructions."""
    for k in range(1, 14):
        q = o + 2 * k
        if q + 2 > len(d):
            break
        w = struct.unpack_from('>H', d, q)[0]
        hi = w >> 12
        if hi == 1 and (w >> 4) & 15 == n:                     # mov.l Rn,@(disp,Rm)
            m = (w >> 8) & 15
            if regvals.get((m, q)) is not None and regvals[(m, q)] + (w & 15) * 4 == curmsg:
                return 'curmsg', None
            return 'store', None
        if hi == 2 and w & 15 == 2 and (w >> 4) & 15 == n:     # mov.l Rn,@Rm
            m = (w >> 8) & 15
            if regvals.get((m, q)) == curmsg:
                return 'curmsg', None
            return 'store', None
        if w & 0xF0FF == 0x400B:                               # jsr @Rm (+ delay slot)
            m = (w >> 8) & 15
            ds = struct.unpack_from('>H', d, q + 2)[0] if q + 4 <= len(d) else 0
            # the id stored to the message global in the delay slot, i.e. just before the call runs
            # (S1 X1OP103 0x0605F9D2: jsr @r13; mov.l r1,@(20,r2)); missed until 14 Oct 2026
            if ds >> 12 == 1 and (ds >> 4) & 15 == n:          # mov.l Rn,@(disp,Rm2)
                m2 = (ds >> 8) & 15
                if regvals.get((m2, q + 2)) is not None and regvals[(m2, q + 2)] + (ds & 15) * 4 == curmsg:
                    return 'curmsg', None
            if ds >> 12 == 2 and ds & 15 == 2 and (ds >> 4) & 15 == n and regvals.get(((ds >> 8) & 15, q + 2)) == curmsg:
                return 'curmsg', None                          # mov.l Rn,@Rm2
            reg = n
            if ds >> 12 == 6 and ds & 15 == 3 and (ds >> 4) & 15 == n:   # mov Rn,Rx in delay slot
                reg = (ds >> 8) & 15
            tgt = regvals.get((m, q))
            if tgt is None: tgt = resolve_back(d, base, q, m)
            if 4 <= reg <= 7:
                return 'arg r%d' % reg, tgt
            return 'other', tgt
        if hi == 6 and w & 15 == 3 and (w >> 4) & 15 == n:     # mov Rn,Rx
            n = (w >> 8) & 15
            continue
        if hi == 7 and (w >> 8) & 15 == n: continue           # add #imm,Rid: still the id plus an offset (S1
        if hi == 3 and w & 15 == 0xC and (w >> 8) & 15 == n: continue   # X1S_RM04 0x0605FF82: 0x863 + 60)
        if n in written_regs(w):                               # register overwritten (or the id computed on)
            return 'other', None
        if hi == 0xA or w == 0x000B or w & 0xF0FF in (0x402B, 0x0023):   # bra, rts, jmp, braf: its delay
            ds = struct.unpack_from('>H', d, q + 2)[0] if q + 4 <= len(d) else 0   # slot runs, then follow()
            if ds >> 12 == 1 and (ds >> 4) & 15 == n:          # goes on along the branch (build 68: S1
                m = (ds >> 8) & 15                             # X1OBACHR 0x0605E0AE's id went through bra to
                if regvals.get((m, q + 2)) is not None and regvals[(m, q + 2)] + (ds & 15) * 4 == curmsg:
                    return 'curmsg', None                      # a say helper; the straight-line scan read the
                return 'store', None                           # next block's flag_test as its call)
            if ds >> 12 == 2 and ds & 15 == 2 and (ds >> 4) & 15 == n:
                return ('curmsg' if regvals.get(((ds >> 8) & 15, q + 2)) == curmsg else 'store'), None
            return 'other', None
    return 'other', None


def known_before(d, base, o, regvals, targets=frozenset()):
    """Registers with a literal value at offset o: the last write before o, within 24 instructions,
    no branch and no branch target (build 68: another path can enter with other values), is that
    literal load (reg_values() alone does not check for writes in between)."""
    out = {}
    for m in range(16):
        if regvals.get((m, o)) is None: continue
        for q in range(o - 2, max(o - 50, -2), -2):
            if q + 2 in targets: break
            w = struct.unpack_from('>H', d, q)[0]
            if w == 0x000B or w >> 12 == 0xA or w & 0xF0FF in (0x402B, 0x0023): break   # rts, bra, jmp, braf
            if (w >> 12 == 0xB or w & 0xF0FF in (0x400B, 0x0003)) and m < 8: break  # a call: r0-r7 lost
            if m in written_regs(w):
                if w >> 12 == 0xD:
                    a = ((base + q + 4) & ~3) + (w & 0xFF) * 4 - base
                    if 0 <= a and a + 4 <= len(d): out[m] = struct.unpack_from('>I', d, a)[0]
                break
    return out


SCENE_LO, SCENE_HI = 0x0605E000, 0x06068000       # scene file + its work area (S1 too, once converted)


def follow(d, base, o, n, curmsg, steps=96, seed=None):
    """Second look at a load classify() calls 'other' (build 65): follow register n along the code's
    own paths - through calls while it sits in r8..r14 (callee-saved), through bra (after its delay
    slot), both ways at bt/bf (build 66), through add #imm and add Rid,Rn (an id plus an offset is
    still a message of the same block) and register copies - tracking the literal values other
    registers hold on the way. -> 'curmsg' when it is stored to the current-message global (any base
    + displacement that adds up to it), 'store' when stored as a long into the scene's own memory
    (a talk entry or scene variable the scene reads as a message later), 'arg rN' (with the call's
    target) when passed to a call, else None. S1 X1BTL101 0x0605EC64 (held in r8 over a call, then
    mov.l r8,@(20,r1) with r1 = global - 20) and X1BTL102 0x0605F1F4 (bra, add #8 in the delay slot,
    stored at the branch target) were left alone and showed "?" or wrong text; S2 X1BTL230 0x0605E686
    adds a random 0-2 to its id (add r1,r8) before storing it. seed: registers known before the load
    (known_before; build 66: S1 X1MARO_H 0x0605F136 stores through r9 = global - 16 loaded 24
    instructions earlier, X1GDI4 0x0605E0AC through r3 loaded just before). Build 66 also: S2
    X1AIROJI, X1SWA_JI, X1STJI, X1S_WJI5 write an NPC's line into their talk data (mov.l r1,@r2 in a
    call's delay slot, r2 = 0x0605FDF4 ...); S2 X1B_RM01 picks 0x8DC or 0x96C by a flag (bf). Build 68:
    a register any other instruction writes (written_regs) stops holding the id, and a call's target
    unknown on the path is looked up back to the function's start (resolve_back)."""
    def lit(w, at):
        if w >> 12 == 0xD:
            a = ((base + at + 4) & ~3) + (w & 0xFF) * 4 - base
            return struct.unpack_from('>I', d, a)[0] if 0 <= a and a + 4 <= len(d) else None
        if w >> 12 == 9:
            a = base + at + 4 + (w & 0xFF) * 2 - base
            return struct.unpack_from('>h', d, a)[0] & 0xFFFFFFFF if 0 <= a and a + 2 <= len(d) else None
        return None

    def stored(a):
        if a is None: return 'stop'
        if a == curmsg: return 'curmsg'
        return 'store' if SCENE_LO <= a < SCENE_HI else 'stop'

    def step(w, at, ids, regs):
        """one instruction's effect on ids / regs; -> a result, 'stop', or None (go on)"""
        hi, rn, rm = w >> 12, (w >> 8) & 15, (w >> 4) & 15
        if hi == 1 and rm in ids:                                       # mov.l Rid,@(disp,Rn)
            return stored(None if regs.get(rn) is None else regs[rn] + (w & 15) * 4)
        if hi == 2 and w & 15 == 2 and rm in ids:                       # mov.l Rid,@Rn
            return stored(regs.get(rn))
        if hi in (0xD, 9):
            v = lit(w, at); ids.discard(rn)
            if v is not None: regs[rn] = v
            else: regs.pop(rn, None)
            return None
        if hi == 0xE: ids.discard(rn); regs[rn] = (w & 0xFF) - (0x100 if w & 0x80 else 0); return None
        if hi == 6 and w & 15 == 3:                                     # mov Rm,Rn
            if rm in ids: ids.add(rn)
            else: ids.discard(rn)
            if rm in regs: regs[rn] = regs[rm]
            else: regs.pop(rn, None)
            return None
        if hi == 7:                                                     # add #imm,Rn
            if rn in regs: regs[rn] = (regs[rn] + ((w & 0xFF) - (0x100 if w & 0x80 else 0))) & 0xFFFFFFFF
            return None
        if hi == 3 and w & 15 == 0xC and rm in ids: ids.add(rn); regs.pop(rn, None); return None  # add Rid,Rn
        if hi == 3 and w & 15 == 0xC and rn in ids: regs.pop(rn, None); return None   # add Rm,Rid: id + offset
        for r in written_regs(w):                                       # overwritten or computed on: no id now
            ids.discard(r); regs.pop(r, None)
        return None

    budget = [steps]
    def walk(q, ids, regs, depth):
        while budget[0] > 0:
            budget[0] -= 1
            if q + 2 > len(d) or q < 0: return None
            w = struct.unpack_from('>H', d, q)[0]
            if w == 0x000B or w & 0xF0FF == 0x402B: return None         # rts / jmp
            if w & 0xF0FF == 0x400B or w >> 12 == 0xB:                  # jsr @Rm / bsr: the delay slot runs first
                tgt = None
                if w >> 12 == 4:
                    tgt = regs.get((w >> 8) & 15)
                    if tgt is None: tgt = resolve_back(d, base, q, (w >> 8) & 15)
                ds = struct.unpack_from('>H', d, q + 2)[0] if q + 4 <= len(d) else 9
                r = step(ds, q + 2, ids, regs)
                if r in ('curmsg', 'store'): return r, None
                for k in (4, 5, 6, 7):
                    if k in ids: return 'arg r%d' % k, tgt
                ids.intersection_update({8, 9, 10, 11, 12, 13, 14})    # callee-saved survive the call
                for k in range(8): regs.pop(k, None)
                if not ids: return None
                q += 4; continue
            if w >> 12 == 0xA:                                          # bra: delay slot, then the target
                disp = (w & 0xFFF) - (0x1000 if w & 0x800 else 0)
                r = step(struct.unpack_from('>H', d, q + 2)[0], q + 2, ids, regs)
                if r in ('curmsg', 'store'): return r, None
                if r == 'stop' or not ids: return None
                q = q + 4 + disp * 2; continue
            if w >> 8 in (0x89, 0x8B, 0x8D, 0x8F):                      # bt / bf (/s): both ways
                disp = (w & 0xFF) - (0x100 if w & 0x80 else 0)
                nxt = q + 2
                if w >> 8 in (0x8D, 0x8F):                              # the delay slot runs on both paths
                    r = step(struct.unpack_from('>H', d, q + 2)[0], q + 2, ids, regs)
                    if r in ('curmsg', 'store'): return r, None
                    if r == 'stop' or not ids: return None
                    nxt = q + 4
                if depth < 4:
                    r = walk(q + 4 + disp * 2, set(ids), dict(regs), depth + 1)
                    if r: return r
                q = nxt; continue
            r = step(w, q, ids, regs)
            if r in ('curmsg', 'store'): return r, None
            if r == 'stop' or not ids: return None
            q += 2
        return None

    return walk(o + 2, {n}, {k: v for k, v in (seed or {}).items() if k != n}, 0)


def reg_values(d, base, loads):
    """Very small constant propagation: value of Rm known at offset q if loaded within the
    previous 24 instructions by a literal load and not obviously overwritten."""
    last = {}
    out = {}
    byoff = {o: (n, v) for o, n, a, v, s in loads if s == 4}
    for o in range(0, len(d) - 1, 2):
        for m, (v, at) in list(last.items()):
            if o - at > 48:
                del last[m]
            else:
                out[(m, o)] = v
        if o in byoff:
            n, v = byoff[o]
            last[n] = (v, o)
    return out


def scan_scene(d, base, lo, hi, curmsg):
    loads = list(literal_loads(d, base))
    rv = reg_values(d, base, loads)
    targets = branch_targets(d, base)
    sites = []
    for o, n, a, v, s in loads:
        if lo <= v < hi:
            use, tgt = classify(d, base, o, n, rv, curmsg)
            if use == 'other':                    # build 65: a second look along the code's path
                use, tgt = follow(d, base, o, n, curmsg, seed=known_before(d, base, o, rv, targets)) or (use, tgt)
            sites.append(dict(pc=base + o, pool=base + a, value=v, size=s, use=use, target=tgt))
    return sites


def apply_shift(data, base, sites, delta):
    """Add delta to the pool words of message sites. Refuses a pool word that is shared with
    a load not in `sites` (e.g. the same constant used as a flag number)."""
    d = bytearray(data)
    loads = list(literal_loads(data, base))
    users = collections.defaultdict(set)
    for o, n, a, v, s in loads:
        users[a].add(base + o)
    chosen = {s['pool'] - base: s for s in sites}
    pcs = {s['pc'] for s in sites}
    for a, s in chosen.items():
        if not users[a] <= pcs:
            raise ValueError('pool word %08X also loaded at %s' % (base + a, ', '.join('%08X' % p for p in users[a] - pcs)))
        fmt = '>I' if s['size'] == 4 else '>H'
        struct.pack_into(fmt, d, a, struct.unpack_from(fmt, d, a)[0] + delta)
    return bytes(d)


def scan(tag, all_ids=False, ranges_dir=x5lib.WORK):
    iso, files = x5lib.disc_files(tag)
    byidx = {f['dirindex']: f for f in files}
    byname = {f['name']: f for f in files}
    x002 = byname['X002.BIN']
    d2 = iso.read(x002['lba'], x002['size'])
    pairs = []; o = SCENE_TABLE[tag]
    while o + 16 <= len(d2):
        r = struct.unpack_from('>8H', d2, o); o += 16
        a, b = byidx.get(r[1]), byidx.get(r[3])
        if not (a and b and a['name'].startswith('X1') and b['name'].startswith('X5')):
            break
        if (a['name'], b['name']) not in pairs:
            pairs.append((a['name'], b['name']))
    dstart = {}
    rp = os.path.join(ranges_dir, 'ranges_%s.json' % tag)
    if os.path.exists(rp):
        with open(rp, encoding='utf-8') as f:
            dstart = {k: int(v, 16) for k, v in json.load(f)['dialogue_start'].items()}
    counts = {}
    rows = []
    for x1, x5 in pairs:
        if x5 not in counts:
            f = byname[x5]
            counts[x5] = len(x5lib.X5(iso.read(f['lba'], f['size']), x5).strings)
        lo = 1 if all_ids else dstart.get(x5, 1)
        f = byname[x1]
        d = iso.read(f['lba'], f['size'])
        for s in scan_scene(d, X1BASE[tag], lo, counts[x5], CURMSG[tag]):
            s.update(x1=x1, x5=x5, dialogue=s['value'] >= dstart.get(x5, 1 << 30))
            rows.append(s)
    return rows


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('tags', nargs='+')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--out', default=x5lib.WORK)
    a = ap.parse_args()
    for t in a.tags:
        rows = scan(t, a.all, a.out)
        p = os.path.join(a.out, 'msgrefs_%s.csv' % t)
        with open(p, 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f)
            w.writerow(['x1', 'x5', 'pc', 'pool', 'value', 'size', 'use', 'target', 'in_dialogue_range'])
            for r in rows:
                w.writerow([r['x1'], r['x5'], '%08X' % r['pc'], '%08X' % r['pool'], '%03X' % r['value'], r['size'],
                            r['use'], r['target'] is not None and '%08X' % r['target'] or '', r['dialogue']])
        c = collections.Counter(r['use'] for r in rows)
        tg = collections.Counter('%s -> %08X' % (r['use'], r['target']) for r in rows if r['target'] is not None)
        print('%s: %d sites in %d scenes: %s' % (t, len(rows), len({r['x1'] for r in rows}), dict(c.most_common())))
        print('   top call targets:', ', '.join('%s (%d)' % kv for kv in tg.most_common(8)))
        print('   ->', p)
