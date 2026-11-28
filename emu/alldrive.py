"""All-switches battle test driver (16 Nov 2026; in emu/ 17 Nov 2026, for tools/nightly.py). One emulator process per call.

    python -I alldrive.py IMAGE.cue TAG OUTDIR ROW[,ROW...]|all --start STATE [--request] [--frames N] [--calibrate] [--seed S]

(--start: Work/runs/x018/dbg_0.state.) One JSON a row in OUTDIR (TAG_r<row>.json: crashed, stalls, odd values, the
end) and TAG_log.txt; emu/alltest_summary.py tabulates an on and an off run. Exit status 1 when a row crashed or the
driver failed on it.

Each S3 scene-table row that is a battle is entered through the debug scene select from the start state (one for every
image: Work/runs/x018/dbg_0.state, the original disc's battle debug menu). The modules the battle loads come from the
image (X007, X011-X015, the scene files ...); the ones the state keeps resident stay the start state's, i.e. the original
disc's 1ST, X001, X002, X003, X005 and X006 (measured in a battle of the 17 Nov 2026 sweep): switches that live only there
(FIX_CD_STALL in 1ST, X006's part of MAGIC_RANGE_DISPLAY, ...) are not exercised. Writing an image's own resident code into
the running state (patch_start) does not work: with a rebuilt 1ST, or X002-X006, the debug scene select no longer starts.
--request (18 Nov 2026): the start state is the image's own (emu/own_start.py: a field of its new game after battle 301,
where the game takes a scene request; emu/alltest_build.py --own-start makes it), each row requested there (game state
+0x10 = row, the field state's +4 = 999) with no input until the row's file is in: the resident code is the image's, so
those switches run too. A SYNTHETIC entry, as the debug select's; the force is the new game's, not dbg_0's.
Both sides play themselves (units of side 0 get the AI flag +0x96), confirm tapped every 20 frames, monsters' HP x4, spell
and special loadouts, random statuses, level-ups. Synthetic states: not real play.

A row that ends in a stall with 1ST's CD load queue paused (LOAD_STOP set with a read pending, for the whole stall) while
1ST in memory is not the image's is recorded as `cd_queue_stall`: the original engine's queue deadlock (docs/BUGS_AND_FIXES
"The CD load queue deadlocks in a combat scene"), which the image's FIX_CD_STALL would lift; alltest_summary lists it as
the engine's, not as a new problem (17 Nov 2026, row 30 X1BTL327: Work/analysis/switch_stalls_2026-11-16.md, its last
update; docs/ENGINE_NOTES.md "The queue's stall inside a combat scene").
"""
import sys, os, json, time, struct, ctypes as C, random, hashlib, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..'))
sys.path[:0] = [HERE, REPO + '/tools/disc', REPO + '/tools/text', REPO + '/tools/decomp']
from paths import WORK as W, DISC as ORIG_BIN                  # Work, the original S3 disc's Track 1 (paths.py)
import build_modules                                           # the modules' load addresses
from libretro_host import Host, PAD
from sf3trace import blob_of
import state_patch as SP
from iso import Iso
import crash_handlers

WRITES = os.environ.get('SF3_WRITES_CORE', 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll')
START = W + '/runs/x018/dbg_0.state'
GS_PTR, FIELD_PTR, GAME_FRAME = 0x0602A054, 0x0602A06C, 0x06029A18
MAP_OBJ, UNIT_OBJ = 0x0605DC8C, 0x0605DCD0              # X007's map object (+108 the camera's target) and units' objects
CHARS, MONS, REC = 0x06033BE0, 0x060312A0, 0xB0
X014_BASE, X014_STATE = 0x06088000, 0x0609A524


def _mr_block():
    """the Magic Range Display's block as decomp/include/magic_range.h places it: (bitmap, bitmap size, end). Read from the
    header, not copied: the block moved on 17 Nov 2026 (0x060F8400 -> 0x060FC500) and the probe kept reading the old place"""
    import re
    t = open(os.path.join(REPO, 'decomp', 'include', 'magic_range.h'), encoding='utf-8').read()
    bits = int(re.search(r'#define\s+MR_BITS\s+(0x[0-9A-Fa-f]+)', t).group(1), 16)
    size = int(re.search(r'#define\s+MR_BITS_SIZE\s+(\d+)', t).group(1))
    return bits, size, bits + size + 4 + 8 + 32 + 4          # + MR_STATE, MR_MASKS, MR_RGB, MR_KEY (= MR_END)


MRD_LO, MRD_SIZE, MRD_HI = _mr_block()                  # the bitmap (MRD_SIZE bytes) and the rest of the block: its owner's


def _cb_block():
    """COLOUR_BLIND_PALETTE's scope block (magic_range.h CB_STATE, then CB_RGB, 23 Nov 2026): its owner's writes (X006, X007)"""
    import re
    t = open(os.path.join(REPO, 'decomp', 'include', 'magic_range.h'), encoding='utf-8').read()
    num = lambda n: int(re.search(r'#define\s+' + n + r'\s+(0x[0-9A-Fa-f]+|\d+)', t).group(1), 0)
    return num('CB_STATE'), num('CB_RGB') + 2 * num('CB_COLOURS')


CB_LO, CB_HI = _cb_block()
# the write watch: the switches' resident blocks above X005's object pool (docs/RAM_SLACK.md's register: the free 192 bytes,
# the Magic Range Display, the Extended specials and monster list blocks, to 0x060FE208); the Magic Range Display's writes
# are its owner's, any other write there in an S3 battle is counted (the all-switches image has neither EXTENDED_SPECIALS
# nor WIDE_MONSTER_IDS). Until 17 Nov 2026 this watched 0x060F7000-0x060F9DA8, now the draw-job queue's space
SLACK_LO, SLACK_HI = 0x060FC440, 0x060FE208
CLASSES, MONSTERS = 142, 212
STATUS = [0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA6, 0xA8, 0xA9]
CRASH_FIXED = [(0x0601056C, 0x060105A0), (0x06010610, 0x06010636)]
FALSE_POS = (0x0600A6FC, 0x0600A72A)
SPELL_SETS = ['1:4,2:4,68:3', '2:4,6:4,17:4', '3:4,28:3,13:2', '4:4,10:3,16:2', '5:3,19:3,22:2', '1:4,17:3,28:4']
SPEC_SETS = [(25, 81, 27), (86, 23, 43), (3, 4, 5), (10, 11, 12), (30, 31, 32), (40, 41, 42), (50, 51, 52), (60, 61, 62), (70, 71, 72)]
TRIGGER, TRIGGER_LEN = 0x060871DC, 16
# 1ST's loader (decomp/s3/1st.c): LOAD_STOP, LOAD_INDEX, the read records (+0 file, +24 state) and the load slots (+0 file,
# +4 sectors left, +8 GFS handle); its frame job s1st_load_job (where FIX_CD_STALL's watch is called)
LOAD_STOP, LOAD_INDEX, LOAD_REC, LOAD_SLOTS, LOAD_JOB = 0x0602154C, 0x06028310, 0x06024400, 0x060237E4, 0x06011CA0
IMAGE_1ST = None                                         # the image's 1ST.BIN (main)


def loader_paused(h):
    """1ST's load queue paused with a read pending: (True, the pending read's file, the open files' read-ahead sectors)"""
    rec = LOAD_REC + 32 * (h.r32(LOAD_INDEX) & 15)
    ahead = sum(h.r32(LOAD_SLOTS + 12 * i + 4) for i in range(8) if h.r32(LOAD_SLOTS + 12 * i + 8))
    return bool(h.r32(LOAD_STOP) and h.r32(rec + 24)), h.r32(rec), ahead


def image_1st_resident(h):
    """1ST's load job in memory is the image's (None: the image's 1ST not known)"""
    if not IMAGE_1ST: return None
    o = LOAD_JOB - 0x06004000
    return h.read(LOAD_JOB, 64) == IMAGE_1ST[o:o + 64]


def sets_of(spec):
    return [tuple(tuple(int(x, 0) for x in p.split(':')) for p in s.split(',')) + ((0, 0),) * 3 for s in spec]


def patch_start(image_bin, log, start=None):
    """the start state (START by default) with the image's module bytes written over the original ones where they are
    resident (1ST, X002, X003, X005, X006 ... in the debug menu's state) and GFS's directory pointed at the image. Not used by
    the sweep: with the rebuilt modules written in, the debug scene select no longer starts (17 Nov 2026)"""
    blob = SP.load_blob(start or START)
    oi, mi = Iso(ORIG_BIN), Iso(image_bin)
    of = {e['name']: e for e in oi.walk()}
    mf = {e['name']: e for e in mi.walk()}
    man = [dict(module=k, base=v[0]) for k, v in build_modules.MODULES.items()]
    offs = SP.offsets(blob)
    writes, applied = [], []
    for m in man:
        n = m['module'] + '.BIN'
        if n not in of or n not in mf: continue
        o = oi.read(of[n]['lba'], of[n]['size']); new = mi.read(mf[n]['lba'], mf[n]['size'])
        if o == new or len(o) != len(new): continue
        base = m['base']
        ram = SP.read(blob, base, 0x80, offs)
        if sum(x == y for x, y in zip(o[:0x80], ram)) < 0x80 * 0.9: continue
        i, nd = 0, 0
        while i < len(o):
            if o[i] != new[i]:
                j = i
                while j < len(o) and (o[j] != new[j] or (j + 1 < len(o) and o[j + 1] != new[j + 1])): j += 1
                writes.append((base + i, new[i:j])); nd += j - i; i = j
            else: i += 1
        applied.append(f'{n}:{nd}')
    log('modules patched in the start state: ' + ' '.join(applied))
    gbase, gw, gn = SP.gfs_dir_writes(blob, image_bin, offs)
    writes += gw
    log(f'GFS directory at {gbase:08X}: {len(gw)} writes, {gn} open file handles re-pointed')
    # the sound driver (SOUND.ENV): found in sound RAM by its surroundings (not used: the driver's layout in sound RAM differs)
    if False and 'SOUND.ENV' in of:
        o = oi.read(of['SOUND.ENV']['lba'], of['SOUND.ENV']['size']); new = mi.read(mf['SOUND.ENV']['lba'], mf['SOUND.ENV']['size'])
        if o != new:
            scsp = SP.read(blob, 0x05A00000, 0x80000, offs)
            i, nrun, nmiss = 0, 0, 0
            while i < len(o):
                if o[i] != new[i]:
                    j = i
                    while j < len(o) and (o[j] != new[j] or (j + 1 < len(o) and o[j + 1] != new[j + 1])): j += 1
                    a, b = max(0, i - 24), min(len(o), j + 24)
                    ctx = o[a:b]
                    p = scsp.find(ctx)
                    if p >= 0 and scsp.find(ctx, p + 1) < 0:
                        writes.append((0x05A00000 + p + (i - a), new[i:j])); nrun += 1
                    else: nmiss += 1
                    i = j
                else: i += 1
            log(f'sound driver: {nrun} runs patched in sound RAM, {nmiss} not found')
    return SP.patch(blob, writes), writes


def crash_ranges(first_st_path):
    """1ST's error-handler loops (a branch to itself just before a handler's string pointer)"""
    import re
    d = open(first_st_path, 'rb').read()
    base = 0x06004000
    bras = [m.start() for m in re.finditer(b'\xaf\xfe', d) if m.start() % 2 == 0]
    out = list(CRASH_FIXED)
    for lit in (0x0601055C, 0x060105A4, 0x060105F0, 0x06010648, 0x0601069C):
        pat = lit.to_bytes(4, 'big')
        for m in re.finditer(re.escape(pat), d):
            a = m.start()
            if a % 4: continue
            for b in bras:
                if 0 < a - b <= 0x20:
                    r = (base + b - 0x20, base + b + 2)
                    if r not in out: out.append(r)
    return out


class Run:
    def __init__(self, h, outdir, tag, row, name, frames, seed, crash, head14, trigger_head, x013_head):
        self.h, self.out, self.tag, self.row, self.name = h, outdir, tag, row, name
        self.frames, self.rnd, self.crash = frames, random.Random(seed), crash
        self.head14, self.x013_head = head14, x013_head
        self.f = 0
        self.ev = []                       # events: dicts
        self.agg = dict(w={}, mrd=0, viol=[], nviol=0, overflow=0)
        self.ai = True
        self.tapping = True
        self.given, self.sgiven = {}, {}
        self.combats = 0; self.in_c = False; self.first_combat = None
        self.maxround = 0; self.last_game = None; self.static = 0; self.last_logic = None; self.same = 0
        self.max_static, self.max_same = 0, 0
        self.nop = 0; self.max_nop = 0; self.last_pic = None
        self.odd = {}                      # kind -> [count, first dict]
        self.shots = 0
        self.mrd_active = 0; self.probes = []
        self.thaws = 0; self.freezes = 0; self.prev_a9 = {}
        self.inj_frame = -999
        self.left = None
        self.probing = False
        self.pc_hits = []
        self.qpaused = 0                   # frames 1ST's load queue has stayed paused with a read pending (by 10)

    # ---- helpers
    def ev_add(self, kind, **kw):
        d = dict(kind=kind, frame=self.f, **kw)
        self.ev.append(d)
        return d

    def shot(self, label):
        p = os.path.join(self.out, f'{self.tag}_r{self.row}_{label}.png')
        try: self.h.screenshot(p)
        except Exception as e: pass
        return os.path.basename(p)

    def save(self, label):
        p = os.path.join(self.out, f'{self.tag}_r{self.row}_{label}.state')
        self.h.save_state(p)
        return os.path.basename(p)

    def master_pc(self):
        st = self.h.state_bytes()
        if st[:7] == b'RASTATE':
            p = 8
            while p + 8 <= len(st):
                t_, ln = st[p:p + 4], struct.unpack('<I', st[p + 4:p + 8])[0]
                if t_ == b'MEM ': st = st[p + 8:p + 8 + ln]; break
                p += 8 + ((ln + 7) & ~7)
        o = SP.offsets(st); ad, n = o[('SH2-M', 'PC')]
        return struct.unpack_from('<I', st, ad)[0]

    def odd_add(self, kind, **kw):
        e = self.odd.get(kind)
        if e is None:
            self.odd[kind] = [1, dict(frame=self.f, **kw)]
            self.save(f'odd_{kind}')
        else: e[0] += 1

    # ---- write watch
    def drain(self, L, buf, maxrec):
        n = L.retro_sf3trace_writelog(C.addressof(buf), maxrec, 1)
        if n >= maxrec: self.agg['overflow'] += 1
        for i in range(n):
            who, pc, addr, val, pr = buf[5 * i:5 * i + 5]
            size, who = who >> 8, who & 0xFF
            if SLACK_LO <= addr + size and addr < SLACK_HI:
                if MRD_LO <= addr and addr + size <= MRD_HI:
                    self.agg['mrd'] += 1
                    key = f'MRD owner {who}:{pc:08X}'
                    self.agg['w'][key] = self.agg['w'].get(key, 0) + 1
                elif CB_LO <= addr and addr + size <= CB_HI:    # the colour-blind scope word: its owner's
                    key = f'CB owner {who}:{pc:08X}'
                    self.agg['w'][key] = self.agg['w'].get(key, 0) + 1
                else:
                    self.agg['nviol'] += 1
                    if len(self.agg['viol']) < 40:
                        self.agg['viol'].append(dict(frame=self.f, who=who, pc=f'{pc:08X}', addr=f'{addr:08X}', size=size, val=f'{val:08X}'))

    # ---- one frame
    def buttons(self):
        h = self.h
        f = self.f
        if self.tapping and f % 20 in range(10, 13): return {PAD['B']}
        return set()

    def unit_scan(self):
        h = self.h
        gs = h.r32(GS_PTR)
        recs = []
        for base, n, mon in ((CHARS, 60, False), (MONS, 60, True)):
            blob = h.read(base, n * REC)
            for i in range(n):
                recs.append((base + i * REC, mon, i, blob[i * REC:(i + 1) * REC]))
        return gs, recs

    def scan(self):
        """the periodic AI hook, status injection and the odd-value checks"""
        h = self.h
        f = self.f
        gs, recs = self.unit_scan()
        inj = (f % 300 == 150) and not self.probing
        for addr, mon, i, r in recs:
            on = r[0x99]
            hp = struct.unpack('>H', r[0x82:0x84])[0]; mhp = struct.unpack('>H', r[0x10:0x12])[0]
            sid = 0x80 + i if mon else i
            if on:
                if hp >= 0x8000: self.odd_add('hp_negative', unit=hex(sid), hp=hp, mhp=mhp)
                elif mhp and hp > mhp and not (mon and self.f - self.scale_frame < 90): self.odd_add('hp_above_max', unit=hex(sid), hp=hp, mhp=mhp)
                mp, mmp = r[0x84], r[0x12]
                if mp > mmp and mon: self.odd_add('mp_above_max', unit=hex(sid), mp=mp, mmp=mmp)
                if mhp > 999: self.odd_add('maxhp_over_999', unit=hex(sid), mhp=mhp)
                for o, nm in ((0x14, 'atk'), (0x15, 'def'), (0x16, 'agi'), (0x17, 'mov'), (0x18, 'luck')):
                    if r[o] > 250 and not (nm == 'mov'): self.odd_add('stat_over_cap_' + nm, unit=hex(sid), v=r[o])
                if r[0x13] > 99: self.odd_add('level_over_99', unit=hex(sid), v=r[0x13])
                cls = r[0x78]
                if (mon and cls >= MONSTERS) or (not mon and cls >= CLASSES):
                    self.odd_add('class_or_monster_id_out_of_table', unit=hex(sid), v=cls)
                if r[0x97] > 9: self.odd_add('side_out_of_range', unit=hex(sid), v=r[0x97])
                a9 = r[0xA9]
                pa = self.prev_a9.get(sid, 0)
                if pa and not a9 and f - self.inj_frame > 40: self.thaws += 1
                if a9 and not pa and f - self.inj_frame > 40: self.freezes += 1
                self.prev_a9[sid] = a9
            if not mon and on and r[0x97] == 0 and hp:
                if self.ai:
                    h.write(addr + 0x96, b'\x01')
                h.write(addr + 0x84, bytes([r[0x12]]))                          # full MP
                if i not in self.given:
                    s = self.spells[(self.shift + len(self.given)) % len(self.spells)]; self.given[i] = s
                    h.write(addr + 0x24, bytes(b for p in s[:3] for b in p))
                if i not in self.sgiven:
                    s = SPEC_SETS[(self.shift + len(self.sgiven)) % len(SPEC_SETS)]; self.sgiven[i] = s
                    h.write(addr + 0x38, bytes(s) * 4)
                    for k in range(4):
                        if r[0x62 + 4 * k]: h.write(addr + 0x63 + 4 * k, b'\x03')
                h.write(addr + 0x95, bytes([99]))                              # level-up pending
            if mon and on and r[0x97] != 0 and hp and i not in self.mscaled:
                self.mscaled.add(i)
                mx = min(999, mhp * 4)
                h.write(addr + 0x10, struct.pack('>H', mx)); h.write(addr + 0x82, struct.pack('>H', mx))
                self.scale_frame = f
            if inj and on and hp and self.rnd.randrange(100) < 40:
                o = self.rnd.choice(STATUS)
                if o == 0xA6: h.write(addr + o, bytes([r[o] | 1]))
                else: h.write(addr + o, bytes([self.rnd.randint(1, 3)]))
                self.inj_frame = f
        # turn list
        gs_ok = 0x06000000 <= gs < 0x06100000
        if gs_ok:
            lst = h.read(gs + 0x2C, 256)
            ids = struct.unpack('>128H', lst)
            n = next((k for k, v in enumerate(ids) if v == 0xFFFF), None)
            idx = h.r16(gs + 0x2A)
            if n is None: self.odd_add('turn_list_unterminated_in_128', ids=list(ids[:20]))
            else:
                bad = [v for v in ids[:n] if not (v <= 0x3C or 0x80 <= v <= 0xBB)]
                if bad: self.odd_add('turn_list_bad_unit_id', ids=bad[:8], n=n)
                if n > 78 and False: pass
                if idx > n and idx != 0xFFFF and idx < 0x1000: self.odd_add('turn_index_past_list', idx=idx, n=n)
            self.maxround = max(self.maxround, h.read(gs + 0x11F, 1)[0])
            self.turn = (ids[idx] if idx < 128 else None, n, idx)
        if f % 300 == 0 and self.x013_head and h.read(0x06080000, 16) == self.x013_head:
            h.write(TRIGGER, bytes([100]) * TRIGGER_LEN)

    def step(self, L, buf, maxrec):
        h = self.h
        h.buttons = self.buttons() if not self.script else self.script_buttons()
        h.run(1)
        self.f += 1
        f = self.f
        if f % 10 == 0:
            self.drain(L, buf, maxrec)
            g = h.r32(GAME_FRAME)
            if g == self.last_game: self.static += 10
            else: self.static = 0
            pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
            if g != self.last_game or pic != self.last_pic: self.nop = 0
            else: self.nop += 10
            self.last_game, self.last_pic = g, pic
            self.max_nop = max(self.max_nop, self.nop)
            self.max_static = max(self.max_static, self.static)
            self.qpaused = self.qpaused + 10 if loader_paused(h)[0] else 0
            has14 = h.read(X014_BASE, 16) == self.head14
            st = h.r32(X014_STATE) if has14 else None
            c = st is not None and st != 0 and st < 0x01000000 and not st & 0xFFFF
            if c and not self.in_c:
                self.combats += 1
                if self.first_combat is None: self.first_combat = f
                if self.combats <= 3: self.shot(f'combat{self.combats}')
            self.in_c = c
            bm = h.read(MRD_LO, MRD_SIZE)
            if any(bm[i] for i in range(MRD_SIZE) if (i & 0xFF) >= 4): self.mrd_active += 1     # not 1ST's stack marks (4 bytes every 256)
            gs = h.r32(GS_PTR)
            sc = (h.r16(gs + 0x10), h.r16(gs + 0x12)) if 0x06000000 <= gs < 0x06100000 else (None, None)
            if sc[0] != self.row and self.left is None and f > 400:
                self.left = dict(frame=f, scene=sc[0], entry=sc[1])
        if f % 30 == 0: self.scan()
        if f % 100 == 0 or (self.nop >= 300 and f % 10 == 0 and self.nop % 300 == 0):
            pc = self.master_pc()
            if self.nop >= 300 and self.nop % 300 == 0:
                self.ev_add('no_progress', frames=self.nop, static_game_frame=self.static, pc=f'{pc:08X}', cd_queue_paused=self.qpaused)
            hit = next((r for r in self.crash if r[0] <= pc <= r[1]), None)
            if hit:
                self.ev_add('crash_pc', pc=f'{pc:08X}')
                self.crashed = True
            elif not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000 or 0x00200000 <= pc < 0x00300000):
                self.ev_add('pc_outside_ram', pc=f'{pc:08X}')
                self.crashed = True
        # soft stall: logic unchanged
        if f % 30 == 0:
            lg = hashlib.sha1(h.read(CHARS, 60 * REC) + h.read(MONS, 60 * REC) + h.read(0x06030C50, 0x350)).digest()
            if lg == self.last_logic: self.same += 30
            else: self.same = 0; self.nop = 0
            self.last_logic = lg
            self.max_same = max(self.max_same, self.same)
        if f % 3000 == 0: self.shot(f'f{f}')

    # ---- scripted probe: free cursor, C / Z / X
    script = None

    def script_buttons(self):
        s = self.script
        k = self.f - s['t0']
        if k >= len(s['seq']): self.script = None; return set()
        return s['seq'][k]


def strip_seen(h):
    """the Turn order strip's window frame at the bottom of the picture (calibrated on known frames: a column of pure black
    at x 10-11 and the tan frame at x 312-323, each over >= 25 of the rows 176-213; a status page or a message window gives only one).
    17 Nov 2026: the window is as wide as the units it shows (x 35-297 with 11, 82-250 with 6), and a map's colour offset
    tints it (row 11 X1BTL308: black (4, 6, 3), tan (174, 153, 119)); the fixed columns and exact colours missed the open strip
    in 107 of the nightly's 174 probes. Now: each channel within 8, and a tan frame side in each half of the picture (a
    column tan over >= 25 of the rows 176-213 and over at most 2 of the rows 150-171: no taller window), black beside it"""
    data, w, hh, pitch = h.frame
    if w < 324 or hh < 214: return False
    if h.pixfmt != 1: return False
    # (28 Nov 2026, emu-speed) the same test with one pass over the rows 150-213: per row the pixels near the tan and the black
    # (each channel within 8) as lists, then the columns counted; the old per-pixel near() calls were 1.5% of a sweep row
    near_tan, near_black = {}, {}
    for y in range(150, 214):
        row = data[y * pitch:y * pitch + w * 4]
        B, G, R = row[0::4], row[1::4], row[2::4]
        near_tan[y] = [abs(r - 176) <= 8 and abs(g - 152) <= 8 and abs(b - 120) <= 8 for r, g, b in zip(R, G, B)]
        near_black[y] = [r <= 8 and g <= 8 and b <= 8 for r, g, b in zip(R, G, B)]
    sides = []
    for x in range(1, w - 1):
        if sum(1 for y in range(176, 214) if near_tan[y][x]) >= 25 and sum(1 for y in range(150, 172) if near_tan[y][x]) <= 2:
            if sum(1 for y in range(176, 214) if near_black[y][x - 1] or near_black[y][x + 1]) >= 25: sides.append(x)
    return any(x < w // 2 for x in sides) and any(x >= w // 2 for x in sides)


REQUEST = False                                          # --request: the start state is a field taking a scene request


def enter(h, blob, row, fdata):
    h.load_state(blob)
    gs = h.r32(GS_PTR)
    h.write(gs + 16, row.to_bytes(2, 'big')); h.write(gs + 18, b'\0\0')
    if REQUEST: h.write(h.r32(FIELD_PTR) + 4, (999).to_bytes(4, 'big'))   # the field state's request (banks_s1test.request)
    for f in range(4000):
        tap = f in range(30, 36) or f in range(126, 132)
        hold = f >= 200
        h.buttons = set() if REQUEST else {PAD['B']} if tap else ({PAD['A']} if hold else set())
        h.run(1)
        if f > 100 and h.read(0x0605E000, 0x6C) == fdata[:0x6C] and (
                sum(x == y for x, y in zip(h.read(0x0605E000, len(fdata)), fdata)) > 0.9 * len(fdata)):
            return f
    return None


def turn_of_state(h):
    """the loaded state's leftover turn: [unit id, index, 'player' | 'monster' | 'none'] (O113: a stall in a room without a battle
    clock follows this, so the sweep report compares rows only when the on and off runs started alike)"""
    gs = h.r32(GS_PTR)
    if not 0x06000000 <= gs < 0x06100000: return [None, None, 'none']
    ids = struct.unpack('>128H', h.read(gs + 0x2C, 256)); idx = h.r16(gs + 0x2A)
    u = ids[idx] if idx < 128 else None
    return [u, idx, 'none' if u is None or u == 0xFFFF else 'player' if u <= 0x3C else 'monster']


def run_row(h, blob, outdir, tag, row, name, fdata, frames, seed, crash, head14, x013_head, spells, L, buf, maxrec, pads, log):
    t0 = time.time()
    loaded = enter(h, blob, row, fdata)
    if loaded is None:
        h.screenshot(os.path.join(outdir, f'{tag}_r{row}_noload.png'))
        return dict(row=row, name=name, tag=tag, error='scene file never loaded', frames_run=0)
    crash = crash_handlers.handler_ranges(h.read)          # this image's own handlers, from its vector table (not a fixed range)
    R = Run(h, outdir, tag, row, name, frames, seed, crash, head14, None, x013_head)
    start_turn = turn_of_state(h)
    R.spells = spells; R.shift = seed; R.mscaled = set(); R.scale_frame = -999; R.crashed = False; R.turn = None
    log('crash handlers (vector table): ' + ' '.join(f'{x:08X}-{y:08X}' for x, y in crash))
    L.retro_sf3trace_set(64); L.retro_sf3trace_writelog_window(SLACK_LO, SLACK_HI)
    L.retro_sf3trace_writelog(C.addressof(buf), maxrec, 1)
    probes_done, next_probe, probe_state = 0, 1800, None
    successes = attempts = 0
    end = None
    while R.f < frames:
        # probe state machine (16 Nov 2026, reworked): wait for a player turn, clear the unit's statuses, give every player unit
        # MP and damage spells, open the free cursor with cancel (PAD A; checked by the strip window's frame in the picture,
        # cancel again if the menu or a page came instead), then the C / Z / X steps one at a time, each measured
        if probe_state is None and R.f >= next_probe and successes < 3 and attempts < 7 and R.left is None:
            probe_state = dict(t0=R.f, phase='wait'); R.ai = False; attempts += 1; R.probing = True
            for i in range(60):
                a = CHARS + REC * i
                if h.read(a + 0x99, 1)[0] and h.read(a + 0x97, 1)[0] == 0:
                    h.write(a + 0x96, bytes(1))
                    for o in STATUS: h.write(a + o, bytes(1))
        if probe_state and R.script is None:
            ps = probe_state
            tid = R.turn[0] if R.turn else None
            if ps['phase'] == 'wait':
                cond = False
                if tid is not None and tid < 0x3C:
                    q = h.read(CHARS + REC * tid, REC)
                    cond = (q[0x96] == 0 and q[0x97] in (0, 7) and struct.unpack('>H', q[0x82:0x84])[0] > 0 and q[0x99]
                            and not (q[0x9E] or q[0x9F] or q[0xA2] or q[0xA4] or q[0xA8]))
                # (26 Nov 2026, O113) a turn index left over from the previous battle can point at a player unit while the room
                # never runs a battle clock (the developer rooms, e.g. S3 row 130): the game frame stays put, so no tapping meant
                # no input for the whole probe. No clock for 300 frames: keep tapping; the probe goes on and, if the clock
                # never starts, ends at its 1,800-frame limit with the result 'no battle clock' (the rows that tick keep
                # their old path: static is 0 there, as the 150-frame check below already needs)
                R.tapping = (not cond) or R.in_c or R.static >= 300
                if cond and not R.in_c and R.static == 0:
                    ps['seen'] = ps.get('seen', 0) + 1
                else: ps['seen'] = 0
                if ps['seen'] >= 150:
                    R.tapping = False; ps['phase'] = 'settle'; ps['t1'] = R.f; ps['turn_unit'] = tid
                    R.shot(f'probe{probes_done + 1}_ready'); R.save(f'probe{probes_done + 1}_ready')
                elif R.f - ps['t0'] > 1800:
                    R.ai = True; R.tapping = True; R.probing = False; probe_state = None; probes_done += 1; next_probe = R.f + 900
                    R.probes.append(dict(frame=R.f, result='no battle clock (the game frame never moved: no turn system in this room)' if R.static >= 300
                                         else 'no player turn waiting for input in 1800 frames'))
            elif ps['phase'] == 'settle' and R.f - ps['t1'] >= 20:
                for i in range(60):                                  # every player unit on the field: no statuses, MP, damage spells
                    a = CHARS + REC * i
                    if h.read(a + 0x99, 1)[0] and h.read(a + 0x97, 1)[0] == 0:
                        for o in STATUS: h.write(a + o, bytes(1))
                        h.write(a + 0x12, bytes([60])); h.write(a + 0x84, bytes([60]))
                        h.write(a + 0x24, bytes([1, 4, 2, 4, 68, 3, 0, 0, 0, 0, 0, 0]))
                ps['phase'] = 'open'; ps['opens'] = 0; ps['steps_log'] = []; ps['mrd0'] = R.mrd_active
            elif ps['phase'] == 'open':
                if ps['opens'] and (strip_seen(h) or not tag.startswith('on')):
                    R.shot(f'probe{probes_done + 1}_freecursor')
                    ps['strip_after_open'] = True; ps['cam0'] = h.read(h.r32(GS_PTR) + 0x11E, 1)[0]
                    ps['queue'] = [('X', pads['X']), ('C', pads['C']), ('Z', pads['Z']), ('Z', pads['Z']), ('X', pads['X']), ('X', pads['X']),
                                   ('RIGHT', 'RIGHT'), ('RIGHT', 'RIGHT'), ('DOWN', 'DOWN'), ('C', pads['C']), ('Z', pads['Z']),
                                   ('LEFT', 'LEFT'), ('UP', 'UP'), ('C', pads['C']), ('Z', pads['Z']), ('X', pads['X'])]
                    ps['phase'] = 'steps'; ps['cur'] = None
                elif ps['opens'] >= 4:
                    R.shot(f'probe{probes_done + 1}_notopen')
                    R.probes.append(dict(frame=R.f, turn_unit=hex(ps['turn_unit']), result='free cursor not reached (no strip window after 4 cancels)', strip_seen=False))
                    R.ai = True; R.tapping = True; R.probing = False; probe_state = None; probes_done += 1; next_probe = R.f + 900
                else:
                    ps['opens'] += 1
                    seq = [{PAD['A']}] * 4 + [set()] * 80
                    R.script = dict(t0=R.f, seq=seq)
            elif ps['phase'] == 'steps':
                if ps['cur'] is not None:                              # a step just finished: measure it
                    nm = ps['cur']
                    gs = h.r32(GS_PTR)
                    bm = h.read(MRD_LO, MRD_SIZE)
                    cells = sum(1 for i in range(MRD_SIZE) if bm[i] and (i & 0xFF) >= 4)
                    ps['steps_log'].append(dict(step=nm, mrd_cells=cells, strip=strip_seen(h), camera_mode=h.read(gs + 0x11E, 1)[0],
                                                mask_10A=h.read(gs + 0x10A, 1)[0]))
                    if len(ps['steps_log']) in (1, 2, 3, 6, 10, 11, 14): R.shot(f'probe{probes_done + 1}_s{len(ps["steps_log"])}_{nm}')
                if ps['queue']:
                    nm, b = ps['queue'].pop(0); ps['cur'] = nm
                    seq = [{PAD[b]}] * 4 + [set()] * 70
                    R.script = dict(t0=R.f, seq=seq)
                else:
                    ps['phase'] = 'close'; ps['closes'] = 0
            elif ps['phase'] == 'close':
                # (16 Nov 2026) the cancels a player would press to leave the free cursor: Saturn B (PAD A) while the probed unit's
                # turn is still a player's (+0x96 0) and the camera is not on its object (the free cursor's marker, a range
                # display, a status page or the map menu); without them the after-probe input (Saturn A taps only) opens status
                # pages no A closes, in any build that leaves the probe inside the free cursor (the strip's Z / X steps do)
                tid = R.turn[0] if R.turn else None
                up = False
                if tid is not None and tid == ps['turn_unit'] and tid < 0x3C and h.read(CHARS + REC * tid + 0x96, 1)[0] == 0:
                    up = h.r32(h.r32(MAP_OBJ) + 108) != h.r32(UNIT_OBJ + 4 * tid)
                if up and ps['closes'] < 8:
                    ps['closes'] += 1
                    R.script = dict(t0=R.f, seq=[{PAD['A']}] * 4 + [set()] * 60)
                else:
                    sl = ps['steps_log']
                    ok = any(s['mrd_cells'] > 0 for s in sl) and tag.startswith('on')
                    nstrip = sum(1 for s in sl if s['strip'])
                    successes += ok
                    R.probes.append(dict(frame=R.f, turn_unit=hex(ps['turn_unit']) if ps['turn_unit'] is not None else None,
                                         strip_after_open=True, camera_mode_before=ps.get('cam0'), strip_in_steps=f'{nstrip}/{len(sl)}', mrd_cells_max=max(s['mrd_cells'] for s in sl),
                                         mrd_bitmap_samples_during=R.mrd_active - ps['mrd0'], steps=sl, closing_cancels=ps.get('closes', 0),
                                         result=('baseline: one cancel, steps run (no strip or range bitmap in the baseline)' if not tag.startswith('on') else 'exercised (strip shown, spell reach bitmap drawn)' if ok else 'strip shown; script ran, no spell reach drawn')))
                    R.ai = True; R.tapping = True; R.probing = False; probe_state = None; probes_done += 1; next_probe = R.f + 900
        R.step(L, buf, maxrec)
        if R.crashed: break
        if R.left is not None and R.f - R.left['frame'] > 300:
            end = 'battle left'; break
        if R.max_nop >= 1800: end = 'no progress (game frame, picture, logic) for >= 1800 frames'; break
        if R.max_same >= 4800: end = 'logic unchanged >= 4800'; break
    L.retro_sf3trace_set(0)
    R.shot('end')
    if R.crashed: R.save('crash')
    cdq = None
    if end and end.startswith('no progress'):          # the engine's CD queue deadlock (docstring)
        paused, fid, ahead = loader_paused(h)
        mine = image_1st_resident(h)
        if paused and R.qpaused >= R.nop - 10 and mine is False:
            cdq = dict(frame=R.f, paused_frames=R.qpaused, pending_file=hex(fid), read_ahead_sectors=ahead, image_1st_resident=mine,
                       state=R.save('cd_queue_stall'))
    res = dict(row=row, name=name, tag=tag, frames_run=R.f, load_frame=loaded, rounds_max=R.maxround, combats=R.combats,
               first_combat=R.first_combat, crashed=R.crashed, crash_events=[e for e in R.ev if e['kind'] in ('crash_pc', 'pc_outside_ram')],
               no_progress_events=[e for e in R.ev if e['kind'] == 'no_progress'][:6], max_no_progress=R.max_nop, max_static_game_frame=R.max_static,
               max_logic_unchanged=R.max_same, left=R.left, end=end, cd_queue_stall=cdq, odd={k: v for k, v in R.odd.items()},
               slack_violations=R.agg['viol'], slack_violation_count=R.agg['nviol'], mrd_owner_writes=R.agg['mrd'],
               start_turn=start_turn, mrd_bitmap_samples=R.mrd_active, probe_successes=successes, probe_attempts=attempts, writelog_overflow=R.agg['overflow'], probes=R.probes, pc_false_positive_samples=R.pc_hits[:5],
               thaws_seen=R.thaws, freezes_seen=R.freezes, units_ai=len(R.given), seconds=round(time.time() - t0))
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('tag'); ap.add_argument('out'); ap.add_argument('rows')
    ap.add_argument('--frames', type=int, default=12000)
    ap.add_argument('--calibrate', action='store_true')
    ap.add_argument('--pads', default='R,L,Y')       # RetroPad ids for Saturn C, Z, X (confirmed by --calibrate)
    ap.add_argument('--seed', type=int, default=0); ap.add_argument('--start', required=True)
    ap.add_argument('--request', action='store_true', help='the start state is a field of the image\'s own new game taking '
                    'a scene request (emu/own_start.py): each row requested there, not through the debug scene select')
    a = ap.parse_args()
    global REQUEST
    REQUEST = a.request
    os.makedirs(a.out, exist_ok=True)
    logf = open(os.path.join(a.out, f'{a.tag}_log.txt'), 'a', encoding='utf-8')
    def log(s):
        print(s, flush=True); logf.write(s + '\n'); logf.flush()
    image_bin = os.path.splitext(a.cue)[0] + ' (Track 1).bin'
    iso = Iso(image_bin); files = {e['name']: e for e in iso.walk()}
    import x5ranges
    table = {k: x1 for k, loc, x1, x5 in x5ranges.scene_table('S3')}
    battles = {k: v for k, v in table.items() if v.upper().startswith('X1BTL')}
    if a.rows == 'all': rows = sorted(battles)
    else: rows = [int(x, 0) for x in a.rows.split(',')]
    blob = SP.load_blob(a.start); log('start state: ' + a.start)
    crash = None                                  # per row, from the vector table of the image running (crash_handlers)
    global IMAGE_1ST
    e1 = files['1ST.BIN']; IMAGE_1ST = iso.read(e1['lba'], e1['size'])
    e14 = files['X014.BIN']; head14 = iso.read(e14['lba'], 16)
    e13 = files['X013.BIN']; x13 = iso.read(e13['lba'], 16)
    h = Host(core=WRITES, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    L = h.lib
    L.retro_sf3trace_writelog.restype = C.c_size_t
    L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
    L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
    L.retro_sf3trace_set.argtypes = [C.c_uint]
    maxrec = 1 << 18
    buf = (C.c_uint32 * (5 * maxrec))()
    h.load_game(a.cue)
    pads = dict(zip('CZX', a.pads.split(',')))
    spells = sets_of(SPELL_SETS)
    if a.calibrate:
        row = rows[0]
        fdata = iso.read(files[table[row]]['lba'], files[table[row]]['size'])
        lf = enter(h, blob, row, fdata); log(f'loaded at {lf}')
        for f in range(1500):
            h.buttons = {PAD['B']} if f % 20 in range(10, 13) else set(); h.run(1)
        gs = h.r32(GS_PTR); log(f'scene {h.r16(gs+0x10)} entry {h.r16(gs+0x12)} gameframe {h.r32(GAME_FRAME)} pc? row loaded'); h.screenshot(os.path.join(a.out, 'calib.png')); h.run(30); log(f'gameframe {h.r32(GAME_FRAME)}')
        base = h.read(0x06020000, 0x10000)
        h.buttons = set(); h.run(10); idle = h.read(0x06020000, 0x10000)
        for b in PAD:
            h.buttons = {PAD[b]}; h.run(6)
            cur = h.read(0x06020000, 0x10000)
            diffs = [(0x06020000 + i, cur[i]) for i in range(0, 0x10000) if cur[i] != idle[i]]
            h.buttons = set(); h.run(12)
            idle = h.read(0x06020000, 0x10000)
            log(f'{b}: {len(diffs)} bytes differ: ' + ' '.join(f'{a:08X}={v:02X}' for a, v in diffs[:24]))
        return
    bad = 0
    for row in rows:
        out_json = os.path.join(a.out, f'{a.tag}_r{row}.json')
        if os.path.exists(out_json): log(f'row {row}: done already'); continue
        fn = table[row]
        fdata = iso.read(files[fn]['lba'], files[fn]['size'])
        fr = a.frames if row <= 42 else a.frames // 2
        log(f'row {row} {fn}: {fr} frames')
        try:
            res = run_row(h, blob, a.out, a.tag, row, fn, fdata, fr, a.seed + row, crash, head14, x13, spells, L, buf, maxrec, pads, log)
        except Exception as ex:
            import traceback
            res = dict(row=row, name=fn, tag=a.tag, error=f'driver exception {type(ex).__name__}: {ex}', trace=traceback.format_exc())
        json.dump(res, open(out_json, 'w'), indent=1)
        bad += bool(res.get('crashed') or res.get('error'))
        log(f'  -> {json.dumps({k: res.get(k) for k in ("frames_run", "rounds_max", "combats", "crashed", "left", "end", "odd", "slack_violation_count", "error")}, default=str)[:600]}')
    h.close()
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
