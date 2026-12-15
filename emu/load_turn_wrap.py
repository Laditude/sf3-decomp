"""(load_turn_wrap, 2 Dec 2026: cdlog_wrap with the loader's state and 1ST/GFS call order in every record; load-turnaround study.)

Run one of the project's emulator scripts with the CD-log core and a per-frame record of every Host.run(1)
(30 Nov 2026, from the load-time work's wrap.py; the nightly load check's recorder).

    python -I emu/cdlog_wrap.py OUT.jsonl SCRIPT.py ARGS...

Host's core is replaced by the CD-log core: Beetle Saturn with two exports (retro_sf3cd_events: the drive's seeks, each with
the target FAD, the FAD delta from where the head was and the seek time in 1/44100 s, Beetle's own model; retro_sf3cd_counters:
sectors delivered to the CD buffer, stalls, last FAD). The core is a built file outside the repository: SF3_CDLOG_CORE, else
P:/sf3-toolchain/beetle-saturn-cdlog/mednafen_saturn_cdlog_libretro.dll (core_path() is None when it is missing).
After each single-frame run one record is appended to OUT.jsonl: f (runs so far), sc / en (game state scene, entry), lum (the
picture's mean luminance), seeks [(fad, delta, ms)], sec (sectors), stall, fad, att (the attacker word 0x06087E84: a unit id
below 0x200 during a combat), gf (the game-frame counter). A load_state adds a {"jump": f} marker. The script runs unchanged
otherwise (story_run.py, sync_run.py ...)."""
import sys, os, json, runpy, ctypes as C

HERE = os.path.dirname(os.path.abspath(__file__))
GS = 0x0602A054
DEFAULT_CORE = 'P:/sf3-toolchain/beetle-saturn-cdlog/mednafen_saturn_cdlog_libretro.dll'


def core_path():
    p = os.environ.get('SF3_CDLOG_CORE', DEFAULT_CORE)
    return p if os.path.isfile(p) else None


def main():
    sys.path.insert(0, HERE)
    import libretro_host as LH
    core = core_path()
    if not core: sys.exit('the CD-log core is missing (SF3_CDLOG_CORE / ' + DEFAULT_CORE + ')')
    out = open(sys.argv[1], 'w', encoding='utf-8')
    script = os.path.abspath(sys.argv[2])
    sys.argv = [script] + sys.argv[3:]

    _init = LH.Host.__init__
    def init(self, *a, **k):
        k.pop('core', None); a = a[1:] if a else a          # the first argument is the core: ours replaces it
        _init(self, core, *a, **k)
        self._cd_ready = False; self._cd_f = 0; self._cd_prev = [0, 0, 0]
    LH.Host.__init__ = init

    WATCH = {0x06011CA0: 'job', 0x0601A188: 'gread', 0x06012238: 'cb', 0x0601A3B0: 'gstat', 0x0601A51C: 'gserve', 0x0601B2D0: 'gstate', 0x06011F7C: 'flush', 0x060120D8: 'wait'}
    _run = LH.Host.run
    def run(self, frames=1):
        if frames != 1: return _run(self, frames)
        L = self.lib
        if not getattr(self, '_lt_armed', False):
            L.retro_sf3trace_captures_ex.restype = C.c_size_t
            [L.retro_sf3trace_watch(a, 1) for a in WATCH]; L.retro_sf3trace_set(4); self._lt_armed = True
        _run(self, 1)
        if not self._cd_ready:
            L.retro_sf3cd_events.argtypes = [C.c_void_p, C.c_size_t]; L.retro_sf3cd_events.restype = C.c_size_t
            L.retro_sf3cd_counters.argtypes = [C.c_void_p]
            self._cd_ev = (C.c_uint32 * 4096)(); self._cd_cnt = (C.c_uint32 * 4)()
            L.retro_sf3cd_events(self._cd_ev, 1024); L.retro_sf3cd_counters(self._cd_cnt)
            self._cd_prev = list(self._cd_cnt[:3]); self._cd_ready = True
            return
        ev, cnt = self._cd_ev, self._cd_cnt
        n = L.retro_sf3cd_events(ev, 1024)
        seeks = [(ev[4 * i + 1], C.c_int32(ev[4 * i + 2]).value, round(ev[4 * i + 3] / 44.1, 1)) for i in range(n)]
        L.retro_sf3cd_counters(cnt); cur = list(cnt[:3])
        fr = getattr(self, 'frame', None); lum = None
        if fr:
            d = fr[0]; idx = range(0, len(d), 4099); lum = sum(d[i] for i in idx) // max(1, len(idx))
        gs = self.r32(GS)
        scene = self.r16(gs + 0x10) if 0x06000000 <= gs < 0x06100000 else None
        ent = self.r16(gs + 0x12) if scene is not None else None
        calls = []
        nc = L.retro_sf3trace_captures_ex(None, 0, 0)
        if nc:
            buf = (C.c_uint32 * (14 * nc))(); L.retro_sf3trace_captures_ex(buf, nc, 1)
            calls = [WATCH.get(buf[14 * i] & 0x1FFFFFFF, '?') for i in range(nc)]
        li = self.r32(0x06028310); rcs = self.r32(0x06024400 + (li & 15) * 32 + 24)
        rec = dict(calls=calls, li=li, rs=rcs, lb=self.r32(0x06021548), ls=self.r32(0x0602154C), lf=self.r32(0x06021554),
                   q=sum(1 for j in range(16) if self.r32(0x06024400 + j * 32 + 24)), f=self._cd_f, sc=scene, en=ent, lum=lum, seeks=seeks, sec=(cur[0] - self._cd_prev[0]) & 0xFFFFFFFF,
                   stall=(cur[1] - self._cd_prev[1]) & 0xFFFFFFFF, fad=cur[2], att=self.r32(0x06087E84), gf=self.r32(0x06029A18))
        self._cd_prev = cur; self._cd_f += 1
        out.write(json.dumps(rec) + '\n')
        if self._cd_f % 2000 == 0: out.flush()
    LH.Host.run = run

    _ls = LH.Host.load_state
    def load_state(self, *a, **k):
        r = _ls(self, *a, **k)
        out.write(json.dumps(dict(jump=self._cd_f)) + '\n')
        self._cd_ready = False
        return r
    LH.Host.load_state = load_state

    # every finished read without a callback: what its destination holds against the file's bytes on the image (the disc), counted
    import reread_probe as RP
    rd = RP.disc_reader(sys.argv[1:])
    chk = dict(n=0, same=0, bad=[], skipped=0)
    _run2 = LH.Host.run
    def run2(self, frames=1):
        if frames != 1: return _run2(self, frames)
        pre = getattr(self, '_lt_pre', None)
        if pre is None: pre = self._lt_pre = [0] * 16
        _run2(self, 1)
        if rd is None: return
        for j in range(16):
            r = 0x06024400 + j * 32; st = self.r32(r + 24)
            if pre[j] == 1 and st == 0:
                to, ln, cb = self.r32(r + 4), self.r32(r + 12), self.r32(r + 16)
                tab = self.r32(RP.DIR_PTR); rid = C.c_int32(self.r32(r)).value
                if to and not cb and 0 < ln <= 0x100000 and RP.in_wram(to, ln) and (0x06000000 <= tab < 0x06100000 or 0x00200000 <= tab < 0x00300000):
                    w0 = self.r32(tab + rid * 12); off = self.r32(r + 8)
                    try: raw = rd(w0, off, ln)
                    except Exception: chk['skipped'] += 1; continue
                    now = self.read(to, ln); chk['n'] += 1
                    if now == raw: chk['same'] += 1
                    else: chk['bad'].append((self._cd_f, rid, to, ln, sum(1 for a, b in zip(now, raw) if a != b)))
                else: chk['skipped'] += 1
            pre[j] = st
    LH.Host.run = run2

    sys.path.insert(0, os.path.dirname(script))
    try:
        runpy.run_path(script, run_name='__main__')
    finally:
        out.close()
        json.dump(chk, open(sys.argv[0] and os.path.splitext(out.name)[0] + '.bytes.json', 'w'))


if __name__ == '__main__':
    main()
