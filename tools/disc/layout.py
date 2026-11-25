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

and ORDER (a list of those names, per build) says how the blocks follow each other. Only the order of extents changes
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
TYPES = 'CFHKMSTV'
PORT_CORE = re.compile(r'^(_S\dX[0-9A-F]{3}|_BANK.|_SPBK|_CAMPSEL|_PAD\d+)\.')
SCENE_RE = {'S1': re.compile(r'^(_S[%s][0-9A-F]{4}|_S1\w+)\.' % TYPES), 'S2': re.compile(r'^(_2[%s][0-9A-F]{4}|_S2\w+)\.' % TYPES)}
S3_SCENE = re.compile(r'^(X1\w*\.BIN|X5\w*\.BIN|\w+\.CHR|\w+\.MPD)$')
TAIL = re.compile(r'^(X\dPC\w*\.BIN|X\dST\w*\.BIN|EFFECT\.BIN|MGCIRCLE\.BIN)$')
CORE2 = re.compile(r'^(CB[FPW]\d+\.CHP|ENEMY\w*\.CHP|ITEM_CG\.DAT)$')


def role_of(name, base):
    """(role, group) of one disc name; BASE: the file is on the base disc"""
    n = name.upper().split(';')[0].rsplit('/', 1)[-1]
    if base:
        if TAIL.match(n): return 'tail', None
        if S3_SCENE.match(n) and n != 'FIELD.MPD': return 'S3', None
        return ('core2' if CORE2.match(n) else 'core'), None
    if PORT_CORE.match(n): return 'pcore', None
    for g, rx in SCENE_RE.items():
        if rx.match(n): return g, None
    return 'rest', None


# ---- the plan ----------------------------------------------------------------------------------------------------------
class Entry:
    __slots__ = ('ext', 'nsec', 'names', 'base', 'role', 'key')

    def __init__(self, ext, nsec, names, base):
        self.ext, self.nsec, self.names, self.base = ext, nsec, names, base
        rs = [role_of(n, base is not None) for n in names]
        # an extent several names share: the first role that is not 'rest'
        self.role = next((r for r, _ in rs if r != 'rest'), 'rest')
        self.key = (base if base is not None else 1 << 40, min(names))


# One scenario beside the base's own (a Standalone S1 / S2: S3's scene data is unused): the combat models, the modules, the
# scenario's data, then the CB*.CHP it reads with every scene, S3's data last. Both ports (the all-in-one, S3 live):
# S3's data, S2, S1, CB*.CHP, the modules, the combat models. Chosen on the loadtime read logs (Work/tmp/p13/sim*.py:
# the seek time of the logged reads on each candidate order, S1 / S2 / S3 Standalone and the all-in-one's sync run).
ORDER_ONE = ['pre', 'tail', 'core', 'scenes', 'core2', 'S3', 'rest']
ORDER_ALL = ['pre', 'S3', 'S2', 'S1', 'core2', 'core', 'tail', 'rest']
DEFAULT_ORDER = ORDER_ONE


def plan(entries, scenarios, order=None):
    """the entries in disc order. SCENARIOS: the scenario groups with entries (S1, S2). None of them (a build of the
    base's own scenario): the base order, the port's files after the module run. Else ORDER (default DEFAULT_ORDER:
    pre, core, the port's core after the module run, core2, the scenarios' blocks, tail, S3's data, the rest)."""
    first = min((e.base for e in entries if e.base is not None and '1ST.BIN' in [n.upper() for n in e.names]), default=0)
    for e in entries:
        if e.base is not None and e.base < first: e.role = 'pre'
    by = collections.defaultdict(list)
    for e in entries: by[e.role].append(e)
    srt = lambda l: sorted(l, key=lambda e: e.key)
    if not [g for g in ('S1', 'S2') if g in scenarios]:
        return _after_modules(srt([e for e in entries if e.base is not None]), srt([e for e in entries if e.base is None]))
    out = []
    for tok in order or DEFAULT_ORDER:
        if tok == 'core': out += _after_modules(srt(by['core']), srt(by['pcore']))
        elif tok == 'scenes': out += [e for g in ('S1', 'S2') for e in srt(by[g])]
        elif tok == 'combat': out += srt(by['core2']) + srt(by['tail'])
        else: out += srt(by[tok])
    return out


MODULE_RE = re.compile(r'^(X\d{3}|X9EFFDAT|X4\w+)\.BIN$')


def _after_modules(core, added):
    """ADDED (the port's per-scenario modules, banks, _CAMPSEL, and whatever has no base place) after the base's module run"""
    at = max((i for i, e in enumerate(core) if e.base is not None and any(MODULE_RE.match(n.upper()) for n in e.names)),
             default=-1)
    return core[:at + 1] + added + core[at + 1:]
