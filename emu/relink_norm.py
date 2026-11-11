"""Normally linked (relinked) engine modules in the lockstep tools (tools/decomp/relink_modules.py, 11 Nov 2026).

A relinked module's functions sit at other addresses than the original's, so two things the slotted builds never
needed:
- **installing it under a running game** (emu/system_lockstep.py): only the whole file, and only when nothing runs
  inside its code: no word of either CPU's live stack (from its r15 up, read from the save state's SH-2 registers),
  nor PC, PR or a register, points into the code region. Pointers elsewhere in RAM naming one of its function starts
  (a task, an object's callback, a vector, a load callback) are moved to the new address, as if the relinked code had
  registered them; words naming the middle of its code are counted (data that happens to look so, or a saved PC).
- **comparing the logic memory**: the code pointers in it (X005's objects' +0x58 and +0x70, CODE_FIELDS; the watched
  range) differ by the new layout alone, so in the relinked run those words naming a relinked function's new start
  are read as its old one before hashing (normalize()), for the modules resident at that frame (resident(): the
  relinked file's own bytes in RAM); nothing else is mapped.
"""
import os, json, struct

MASTER_STACK_TOP, SLAVE_STACK = 0x060FFC00, (0x06001000, 0x06002000)


class Relinked:
    """one relinked module from relink_modules.py's manifest entry (with its original and relinked bytes)"""

    def __init__(self, entry, orig, hyb):
        self.name, self.base = entry['module'], entry['base']
        self.lo, self.hi = entry['lo'], entry['hi']
        self.orig, self.hyb = orig, hyb
        self.end = self.base + len(orig)
        self.new = {o: a for o, a, _ in entry['map'] if o != a}          # old start -> new start
        self.starts = {o for o, a, _ in entry['map']}
        self.back = {a: o for o, a in self.new.items()}
        diff = [i for i in range(min(len(orig), len(hyb))) if orig[i] != hyb[i]]
        step = max(1, len(diff) // 8)
        self.sig = [(i, hyb[i]) for i in diff[::step][:8]]               # where the relinked file shows itself
        # the code region less its islands (data between the functions, which the game may write): the bytes that
        # must be the original's for an install
        cur, self.code = self.lo, []
        for s, e in sorted(entry['islands']):
            if s > cur: self.code.append((cur, s))
            cur = max(cur, e)
        if cur < self.hi: self.code.append((cur, self.hi))

    def code_original(self, h):
        """RAM holds the original's code (the code region but its islands)"""
        ram = h.read(self.lo, self.hi - self.lo)
        return all(ram[s - self.lo:e - self.lo] == self.orig[s - self.base:e - self.base] for s, e in self.code)

    def resident(self, h):
        return bool(self.sig) and all(h.read(self.base + i, 1)[0] == b for i, b in self.sig)


def load(folder, leave=()):
    """[Relinked] of a relink_modules.py output folder's manifest (relinked entries only)"""
    from paths import WORK
    out = []
    for m in json.load(open(os.path.join(folder, 'manifest.json'))):
        if not m.get('relinked') or m['module'] in leave: continue
        orig = open(os.path.join(WORK, 'S3', m['module'] + '.BIN'), 'rb').read()
        hyb = open(os.path.join(folder, m['module'] + '.BIN'), 'rb').read()
        out.append(Relinked(m, orig, hyb))
    return out


def cpu_words(h):
    """the words both CPUs are running on: each one's R0-R15, PC, PR and live stack (r15 up to the stack's top),
    from the save state's SH-2 sections"""
    import state_patch
    blob = h.state_bytes()
    offs = state_patch.offsets(blob)
    out = set()
    for cpu, top in (('SH2-M', MASTER_STACK_TOP), ('SH2-S', SLAVE_STACK[1])):
        p, _ = offs[(cpu, 'R')]
        regs = struct.unpack_from('<16I', blob, p)
        p, _ = offs[(cpu, 'PC')]
        pc = struct.unpack_from('<I', blob, p)[0]
        p, _ = offs[(cpu, 'SysRegs')]
        pr = struct.unpack_from('<3I', blob, p)[2]
        out |= set(regs) | {pc, pr}
        sp = regs[15] & ~3
        if top - 0x4000 <= sp < top:
            st = h.read(sp, top - sp)
            out |= set(struct.unpack('>%dI' % (len(st) // 4), st[:len(st) // 4 * 4]))
    return out


RAM_AREAS = [(0x06000000, 0x100000), (0x00200000, 0x100000)]
# code that is no runtime state: 1ST's code region, and the scene area (0x0605E000, the largest file 39,060 bytes;
# the scan found no scene word naming a relinked module's moved function). The resident modules' code regions are
# added by the caller (skip_ranges()). A literal there can equal a moved function's start by chance: X002's
# 0x0602D30C holds 0x06037000, X009's load address, which is X003's first function (the first trial, 11 Nov 2026)
FIXED_CODE = [(0x06004030, 0x060213AC), (0x0605E000, 0x0605E000 + 39060)]


def skip_ranges(h, mods):
    """the code regions in RAM now (literal pools, not runtime state): FIXED_CODE and every module of mods whose code
    is resident, as the original or relinked"""
    return FIXED_CODE + [(m.lo, m.hi) for m in mods if m.resident(h) or m.code_original(h)]


def install(h, m, skip=()):
    """the whole relinked module written over the original in RAM; returns (True, note) or (False, why not).
    Written: the bytes where the relinked file differs from the original and RAM still holds the original's (a
    variable in the file the game has changed keeps its value); RAM must hold the original's code (code_original())."""
    lo, hi = m.lo, m.hi
    if not m.code_original(h): return False, 'not the original\'s code in RAM'
    live = cpu_words(h)
    running = sorted(w for w in live if lo <= w < hi)
    if running: return False, f'running ({running[0]:08X})'
    moved, middle = [], 0
    for a0, n in RAM_AREAS:
        ram = h.read(a0, n)
        words = struct.unpack('>%dI' % (n // 4), ram)
        for k, w in enumerate(words):
            if not lo <= w < hi: continue
            at = a0 + 4 * k
            if m.base <= at < m.end: continue               # the file's own words: from the file
            if any(s <= at < e for s, e in skip): continue  # code (a literal), not state
            if w in m.new: moved.append((at, m.new[w]))
            elif w not in m.starts: middle += 1
    ram = h.read(m.base, len(m.orig))
    i, n = 0, len(m.orig)
    while i < n:                                            # runs of differing bytes, where RAM is the original's
        if m.hyb[i] != m.orig[i] and ram[i] == m.orig[i]:
            j = i
            while j < n and m.hyb[j] != m.orig[j] and ram[j] == m.orig[j]: j += 1
            h.write(m.base + i, m.hyb[i:j]); i = j
        else: i += 1
    for at, v in moved: h.write(at, struct.pack('>I', v))
    return True, f'{len(moved)} pointers moved' + (f', {middle} words into its code left' if middle else '')


# the code pointers the hashed logic memory holds: X005's objects (80 x 0x74 bytes at 0x060FA000, lockstep's watched
# range), +0x58 (a kind-5 object's draw function: X007 0x06055934; else its model) and +0x70 (the callback the VM runs
# each frame: X007 0x06055468, 0x06056070). Only these words are mapped: elsewhere a value can equal a new function
# start by chance (a unit record's 0x06040000, X005's 0x0604041C moved there: the first trial, 11 Nov 2026)
CODE_FIELDS = [0x060FA000 + 0x74 * k + off for k in range(80) for off in (0x58, 0x70)]
_offsets = {}


def field_offsets(ranges):
    """the offsets of CODE_FIELDS in the concatenated memory of ranges [(address, size)]"""
    key = tuple(ranges)
    if key not in _offsets:
        out, pos = [], 0
        for lo, n in ranges:
            out += [pos + a - lo for a in CODE_FIELDS if lo <= a and a + 4 <= lo + n]
            pos += n
        _offsets[key] = out
    return _offsets[key]


def normalize(mem, mods, ranges):
    """the logic memory the lockstep tools hash (ranges [(address, size)] concatenated: lockstep.LOGIC and the watched
    ranges) as the original layout would hold it, for the relinked modules resident at that frame (mods). Only the
    code pointers in X005's objects (CODE_FIELDS) are read: a word equal to one of the modules' functions' NEW start
    is read as that function's old start, so a callback compares equal when it names the same function and still
    differs when it names another; a word equal to the OLD start of a moved function that is no new start (a pointer
    the relinked run should never hold: stale, or left by code still original) is marked (top bit flipped), so it
    differs from the original run's word. Nothing else changes: other words, other memory, and the original run's
    memory are read as they are."""
    back, stale = {}, set()
    for m in mods:
        back.update(m.back)
        stale |= m.new.keys()
    stale -= back.keys()
    if not back: return mem
    out = None
    for o in field_offsets(ranges):
        w = struct.unpack_from('>I', mem, o)[0]
        v = back.get(w, w ^ 0x80000000 if w in stale else None)
        if v is not None:
            if out is None: out = bytearray(mem)
            struct.pack_into('>I', out, o, v)
    return bytes(out) if out is not None else mem
