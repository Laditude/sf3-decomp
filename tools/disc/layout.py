"""Disc layout: where every file's sectors go (P13, 25 Nov 2026; docs/SCENARIO_BANKS.md "Disc layout").

build_disc.build() used to leave a grown or replaced file's new sectors, and every added file, at the end of Track 1. A
scene change then seeked ~150,000 sectors each way (the modules and the common data at 111k, the scene's files past
215k): 4.4 s of seeks per S2 battle start against 2.2 s on the original disc (Work/runs/agents/2026-11-25_loadtime.md).
This module orders the track again so the files read together lie together. It changes no file's bytes, no record's
size and no file id (the directory order stays; only extents change), so a build that lays out is the same game.

The unit is an *extent*: the sectors one or more directory records name (identical files kept once, build_disc
dedupe()). Each extent gets a role from its names and its place on the base disc:

  pre    base files before 1ST.BIN (the videos, logos, the voice data)           kept first, base order
  core   everything every scenario reads: the base's modules (X0xx), faces, KAO, sound data, BTLENKEI, the CB*.CHP,
         ENEMY*.CHP, ITEM_CG, ... (the base files that are not scene data), plus the port's per-scenario modules
         (_S1X017 ...), banks (_BANK*), _SPBK, _CAMPSEL      base order; the added ones after the module run
  tail   combat models and stages (X8PC*, X2ST*), EFFECT.BIN, MGCIRCLE.BIN: one read per combat, kept as one block
  S3     the base's own scene data (X1*, X5*, *.CHR, *.MPD)
  S1,S2  the port's scene data of a scenario (_S<type>nnnn, _2<type>nnnn: type S script, T text, C chr, M mpd, F field
         and combat data, K, V, H)  by name inside the scenario (type blocks like the retail disc)
  rest   everything else (added movies, unknown names)

and ORDER (a list of those names, per build) says how the blocks follow each other (ORDER_ONE for a Standalone, ORDER_ALL
for the all-in-one: there S3's files keep the base's order with nothing between them, 26 Nov 2026). Only the order of extents changes
(never a sector's content), so everything is deterministic: a block keeps its entries' base order (base files) or name
order (added files). A track made of one scenario only (the base's own, S3) keeps the base order exactly, a grown file
staying in its place with its neighbours shifted by the extra sectors.
The sectors are copied with the new address in their header (shift_sector(): the EDC and ECC of a Mode 1 sector are
linear, so moving a sector is an XOR with a table entry per address change, no recomputation).
"""
import re, struct, sys, os, collections

SECTOR, DATA = 2352, 2048
SYNC = bytes([0] + [0xFF] * 10 + [0])

# ---- moving a sector to another address (no EDC/ECC recomputation) -----------------------------------------------------
_basis = []


def _code(d):
    """the EDC and P/Q parity bytes of a sector whose only non-zero bytes are the header address bytes D (as an int)"""
    from iso_patch import edc, ecc_pq
    s = bytearray(SECTOR)
    s[12:15] = d
    s[0x810:0x814] = struct.pack('<I', edc(s[0:0x810]))
    ecc_pq(s, 86, 24, 2, 86, 0x81C)
    ecc_pq(s, 52, 43, 86, 88, 0x8C8)
    return int.from_bytes(s, 'little')


def _bcd(v): return (v // 10) << 4 | v % 10


def _header(lba):
    m, rem = divmod(lba + 150, 75 * 60)
    s, f = divmod(rem, 75)
    return bytes([_bcd(m), _bcd(s), _bcd(f)])


def shift_sector(sec, old, new):
    """the raw 2352-byte Mode 1 sector SEC (valid at address OLD) as it must be at address NEW: the header carries the
    address, and the EDC (a CRC with no preset and no final XOR) and the P/Q parities (sums in GF(2^8)) are linear in the
    bytes they cover, so the new sector is the old one XOR the code of a sector whose only non-zero bytes are the
    header's address difference; that code is the XOR of the codes of the difference's 24 bits (a table of 24, made
    once). -> bytes"""
    if old == new: return sec
    if not _basis:
        for k in range(24):
            d = bytearray(3); d[k // 8] = 1 << (k % 8)
            _basis.append(_code(bytes(d)))
    t = 0
    x = int.from_bytes(bytes(a ^ b for a, b in zip(_header(old), _header(new))), 'little')
    k = 0
    while x:
        if x & 1: t ^= _basis[(k // 8) * 8 + k % 8]
        x >>= 1; k += 1
    return (int.from_bytes(sec, 'little') ^ t).to_bytes(SECTOR, 'little')


# ---- roles -------------------------------------------------------------------------------------------------------------
TYPES = 'ACFHKMSTV'   # A: the 8-file battle-start group (_2A0816, _2A0872-8; S1 has _SA0816), 264 sectors: it was 'rest', at the disc's start (4th round zones)
PORT_CORE = re.compile(r'^(_S\dX[0-9A-F]{3}|_BANK.|_SPBK|_CAMPSEL|_PAD\d+)\.')
SCENE_RE = {'S1': re.compile(r'^(_S[%s][0-9A-F]{4}|_S1\w+)\.' % TYPES), 'S2': re.compile(r'^(_2[%s][0-9A-F]{4}|_S2\w+)\.' % TYPES)}
S3_SCENE = re.compile(r'^(X1\w*\.BIN|X5\w*\.BIN|\w+\.CHR|\w+\.MPD)$')
TAIL = re.compile(r'^(X\dPC\w*\.BIN|X\dST\w*\.BIN|EFFECT\.BIN|MGCIRCLE\.BIN)$')
CORE2 = re.compile(r'^(CB[FPW]\d+\.CHP|ENEMY\w*\.CHP|ITEM_CG\.DAT)$')
# (16 Dec 2026, snow6) S3's snow twins (banks_build.SNOW3, Changing Weather's snow ground): an added file of S3's own, placed right
# after the last of the base's .MPD files (plan), so a snow day's map read seeks within S3's zone as the map's own read does.
# (S1's and S2's containers, _SMFFFF / _2MFFFF, are scene files of type M and sort at the end of their scenario's M block.)
SNOW3 = '_SNOW3.BIN'


def role_of(name, base):
    """(role, group) of one disc name; BASE: the file is on the base disc"""
    n = name.upper().split(';')[0].rsplit('/', 1)[-1]
    if base:
        if TAIL.match(n): return 'tail', None
        if S3_SCENE.match(n) and n != 'FIELD.MPD': return 'S3', None
        return ('core2' if CORE2.match(n) else 'core'), None
    if PORT_CORE.match(n): return 'pcore', None
    if n == SNOW3: return 'S3', None
    for g, rx in SCENE_RE.items():
        if rx.match(n): return g, None
    return 'rest', None


# (2 Dec 2026, loadlay) the disc names (upper case) of S2's files its battle scenes read: the script, text, sprite sheet and map of every
# scene row with a battle id, and S2's K file. banks_build.image_all sets it (banks_build.s2_near_names) before the layout runs and
# clears it after. Empty (or an order without the 'S2near' token): the files stay S2's own ('S2'), the layout of before.
S2_NEAR = set()

# ---- the plan ----------------------------------------------------------------------------------------------------------
class Entry:
    __slots__ = ('ext', 'nsec', 'names', 'base', 'role', 'key')

    def __init__(self, ext, nsec, names, base):
        self.ext, self.nsec, self.names, self.base = ext, nsec, names, base
        rs = [role_of(n, base is not None) for n in sorted(names)]   # sorted: a file both scenarios name (_2A0816 = _SA0816) goes with S2, whose data lies nearer the base block
        # an extent several names share: the first role that is not 'rest'
        self.role = next((r for r, _ in rs if r != 'rest'), 'rest')
        # (2 Dec 2026, loadlay) S2's battle scenes' own files lie beside the base's modules, see S2_NEAR
        if base is None and S2_NEAR and self.role == 'S2' and all(r == 'S2' for r, _ in rs) and any(n.upper() in S2_NEAR for n in names):
            self.role = 'S2near'
        self.key = (base if base is not None else 1 << 40, min(names))


# One scenario beside the base's own (a Standalone S1 / S2: S3's scene data is unused): the combat models, the modules, the
# scenario's data, then the CB*.CHP it reads with every scene, S3's data last. Chosen on the loadtime read logs
# (Work/tmp/p13/sim*.py: the seek time of the logged reads on each candidate order, S1 / S2 / S3 Standalone).
ORDER_ONE = ['pre', 'tail', 'core', 'scenes', 'core2', 'S3', 'rest']
# Both ports (the all-in-one: S3's game is live, 26 Nov 2026 p13d): S3's files keep the base disc's order with nothing
# between them ('base': its modules, scene data, sound, maps, CB*.CHP, combat models; 'pre' before it), so no S3 read
# seeks farther than on the base disc. The first all-in-one order (pre S3 S2 S1 core2 core tail) put S1's and S2's data
# between S3's scene files and its modules: S3 scenes got slower (Gabriel's room 3.43 -> 4.92 s). The ports follow on
# the side of the combat models (S2 and S1 read them in every combat): S2's per-scenario modules, the banks (_BANK*,
# _CAMPSEL, _SPBK), S1's F files (field data, read with S3's portraits in S1's dialogue), S2 (types F K M S T C), S1's
# modules, the rest of S1; the films and unknown names ('rest') go first, so the base's block, its places relative to the
# system area aside, moves as one. Chosen on the read logs of the all-in-one's story and sync runs and the S3
# Standalone's (Work/tmp/p13d: every transition's seek time no longer than before the layout step: 0 of 97 windows
# slower, the first order 31).
# 29 Nov 2026 (load2): the port's per-scenario modules, the banks and _CAMPSEL (386 sectors in all) go right after the base's module
# run ('basem': an inserted run so short it moves nothing of S3's by more than 1 ms), and write_dirs' directories follow them
# (space_share.dirs_anchor): the modules, the banks and the directories are read at every scene and bank change, and a battle's
# victory -> field change seeked to S1's modules (FAD 227k, beside S1's data) four times from the base's 77k. Measured on the
# read logs with the p13d simulator (docs/SCENARIO_BANKS.md 16.8).
ORDER_ALL = ['rest', 'pre', 'basem', 'S1:F', 'S2:FKMSTC', 'S1:KMSTC']
# 30 Nov 2026 (zones, DECISIONS round 58 LD1): each scenario is a zone: its modules, then (tools/disc/zones.py, in the space step) its
# directory and the copies of the base's small files it reads, then its scene data in one run; the banks stay in the base's module run.
# The first token 'basemb' is 'basem' with the banks only (the scenarios' own modules go to their zones).
# S and T (scene scripts and text, 3.0k sectors in S1 and 3.6k in S2) come first in each zone: every scene reads them, and with F K M in front they lay 19k (S1) and 27k (S2) sectors from the zone (S2: 28160-sector seek to its first S file).
# 30 Nov 2026, third round: S2 has no zone (measured: its select -> scene 46 seeks 3.27 s unzoned, 4.30 s zoned; zones.py SCENARIOS). S2 keeps the 29 Nov
# layout: its modules after the base's ('basem2': the banks and S2's modules), its data right behind the base block and in front of S1's zone, so
# S1's zone lies about 30k sectors farther out than in the second round (its directory is in the base's run, see space_share.write).
ORDER_ALL_ZONES = ['rest', 'pre', 'basem2', 'S2:FKMSTC', 'pcore:S1', 'S1:STFKMC']
ORDER_ALL_P13D = ['rest', 'pre', 'base', 'pcore:S2', 'pcore:banks', 'S1:F', 'S2:FKMSTC', 'pcore:S1', 'S1:KMSTC']
# 2 Dec 2026 (loadlay, DECISIONS: load time first): S2's battle start was +0.9 s over the original disc: its scenes' files lay 120,000
# sectors (0.35-0.4 s a seek) from the modules and the shared files, the original's all within 30,000. 'S2near' (S2_NEAR: the files of the
# 39 battle scenes, 115 extents, 8,675 sectors, moved not copied: no disc space, no byte changes) goes between the films and
# VOICEEG.DAT ('pre1' / 'pre2': the files before 1ST.BIN split at VOICEEG.DAT), 13,000 sectors in front of the modules; the base
# block, its order and the files in it do not move relative to each other, only 8,675 sectors later (S3's reads of VOICE.DAT keep their
# distance to the modules: with the block in front of 1ST.BIN each of its 2 reads a combat cost +21 ms). Seek simulator on the
# loadbase read logs (Work/tmp/loadlay/run/lsim.py): S2 battle start -0.70 s, combat exit -0.26 s, combat entry -0.1 s, battle end
# -0.37 s, scene change -0.05 s; S3 unchanged but the boot (+0.13 s of seeks: the opening's reads cross the block once).
ORDER_ALL_NEAR = ['rest', 'pre1', 'S2near', 'pre2', 'basem2', 'S2:FKMSTC', 'pcore:S1', 'S1:STFKMC']
DEFAULT_ORDER = ORDER_ONE
NEAR_TYPES = 'KSTCM'     # the order of S2near's type blocks (K S T C M: the seek simulator's best of nine orders by a few percent)
TYPE_RE = re.compile(r'^_(?:S|2)([A-Z])[0-9A-F]{4}\.')


def scene_type(e):
    """the type letter of a port scene file (_S<type>nnnn / _2<type>nnnn: C chr, F field, K, M mpd, S script, T text,
    V, H), '~' for the others (_S1ENEMY, _S2F64M ...)"""
    m = TYPE_RE.match(min(e.names).upper())
    return m.group(1) if m else '~'


def pcore_group(e):
    """'S1' / 'S2' for a scenario's own modules (_S1Xnnn / _S2Xnnn), 'banks' for the rest of the port's core"""
    n = min(e.names).upper()
    return 'S1' if n.startswith('_S1X') else 'S2' if n.startswith('_S2X') else 'banks'


def plan(entries, scenarios, order=None):
    """the entries in disc order. SCENARIOS: the scenario groups with entries (S1, S2). None of them (a build of the
    base's own scenario): the base order, the port's files after the module run. Else ORDER (default DEFAULT_ORDER), a
    list of roles and: 'core' (the port's core after the base's module run), 'scenes' (S1, S2), 'combat' (core2, tail),
    'base' (every base file after 'pre' in base order: core, core2, S3, tail), 'pcore:S1' / 'pcore:S2' / 'pcore:banks'
    (pcore_group), 'S1:TYPES' / 'S2:TYPES' (the scenario's files of those types (scene_type), types in that order, each
    by name; the files of other types are left for a later token of the scenario, and the scenario's last token takes
    them, by name after its types)."""
    first = min((e.base for e in entries if e.base is not None and '1ST.BIN' in [n.upper() for n in e.names]), default=0)
    for e in entries:
        if e.base is not None and e.base < first: e.role = 'pre'
    mpd = max((e.base for e in entries if e.base is not None and any(n.upper().split(';')[0].endswith('.MPD') for n in e.names)),
              default=None)
    for e in entries:                            # S3's snow twins: right after the base's last map (SNOW3)
        if e.base is None and e.role == 'S3' and mpd is not None: e.key = (mpd, '\uffff')
    order = order or DEFAULT_ORDER
    if 'S2near' not in order:
        for e in entries:
            if e.role == 'S2near': e.role = 'S2'
    by = collections.defaultdict(list)
    for e in entries: by[e.role].append(e)
    srt = lambda l: sorted(l, key=lambda e: e.key)
    split = min((e.base for e in by['pre'] if any(n.upper() == 'VOICEEG.DAT' for n in e.names)), default=1 << 40)   # 'pre1' / 'pre2'
    if not [g for g in ('S1', 'S2') if g in scenarios]:
        return _after_modules(srt([e for e in entries if e.base is not None]), srt([e for e in entries if e.base is None]))
    last = {}
    for i, tok in enumerate(order):
        if ':' in tok and tok.split(':')[0] in ('S1', 'S2'): last[tok.split(':')[0]] = i
    out, done = [], set()
    for i, tok in enumerate(order):
        if tok == 'core': out += _after_modules(srt(by['core']), srt(by['pcore']))
        elif tok == 'pre1': out += srt([e for e in by['pre'] if e.base < split])
        elif tok == 'pre2': out += srt([e for e in by['pre'] if e.base >= split])
        elif tok == 'S2near': out += sorted(by['S2near'], key=lambda e: (NEAR_TYPES.find(scene_type(e)) % 10, e.key))
        elif tok == 'scenes': out += [e for g in ('S1', 'S2') for e in srt(by[g])]
        elif tok == 'combat': out += srt(by['core2']) + srt(by['tail'])
        elif tok == 'base': out += srt(by['core'] + by['core2'] + by['S3'] + by['tail'])
        elif tok == 'basem': out += _after_modules(srt(by['core'] + by['core2'] + by['S3'] + by['tail']), srt(by['pcore']))
        elif tok == 'basemb': out += _after_modules(srt(by['core'] + by['core2'] + by['S3'] + by['tail']), srt([e for e in by['pcore'] if pcore_group(e) == 'banks']))
        elif tok == 'basem2': out += _after_modules(srt(by['core'] + by['core2'] + by['S3'] + by['tail']), srt([e for e in by['pcore'] if pcore_group(e) != 'S1']))
        elif tok == 'bnt': out += _after_modules(srt(by['core'] + by['core2'] + by['S3']), srt(by['pcore']))
        elif tok.startswith('pcore:'): out += srt([e for e in by['pcore'] if pcore_group(e) == tok[6:]])
        elif ':' in tok:
            g, types = tok.split(':')
            rank = lambda e: types.index(scene_type(e)) if scene_type(e) in types else len(types)
            take = [e for e in by[g] if id(e) not in done and (scene_type(e) in types or last[g] == i)]
            take.sort(key=lambda e: (rank(e), e.key))
            done |= {id(e) for e in take}; out += take
        else: out += srt(by[tok])
    return out


MODULE_RE = re.compile(r'^(X\d{3}|X9EFFDAT|X4\w+)\.BIN$')


def _after_modules(core, added):
    """ADDED (the port's per-scenario modules, banks, _CAMPSEL, and whatever has no base place) after the base's module run"""
    at = max((i for i, e in enumerate(core) if e.base is not None and any(MODULE_RE.match(n.upper()) for n in e.names)),
             default=-1)
    return core[:at + 1] + added + core[at + 1:]
