"""Re-read probe (scene-reread, 1 Dec 2026): run one of the project's emulator scripts with the tracing core's function-entry watch on
1ST's loader entry s1st_load_cb (0x06012238: r4 id, r5 to, r6 byte offset, r7 bytes) and, for every read into work RAM, compare what the
destination held when the read was queued with what it held when the read had finished. One JSON line a read.

    python -I emu/reread_probe.py OUT.jsonl SCRIPT.py ARGS...        (the same arguments as the script itself)
Line: {f: run(1) call number, sc/en: game state scene and entry, id, to, off, bytes, len (the record's bytes), w0/w1: the file's directory
entry words, same: 1 when the destination was byte for byte what the read brought, nd: bytes that differ, fr: the first differing offset,
fr_len: frames the read took (queued to done), n: reads of this file so far}. Lines with "ahead": 1 are read-aheads (to = 0), "unseen": 1 reads
whose record was not found after the frame (done already), "other": 1 reads outside work RAM.
SCENE_REREAD_SKIP images: a frame in which the engine's skip counter (RR_CNT) rose and a read into one of its destinations has no record is a
skipped read: the destination is compared with the file as the disc image has it (the image: the script's argument that is a .cue or has one beside it)
and a line {"skip": 1, "ok": 1 or 0, ...} is written. "ok": 0 is a skip that left other bytes than the file's.
The snapshot is taken at the end of the frame in which the read was queued: a read that has started to deliver in that same frame can show
"same" for bytes it already wrote (a small error on the "same" side, none on the "differs" side)."""
import sys, os, json, runpy, ctypes as C

HERE = os.path.dirname(os.path.abspath(__file__))
CORE = os.environ.get('SF3_CDLOG_CORE', 'P:/sf3-toolchain/beetle-saturn-cdlog/mednafen_saturn_cdlog_libretro.dll')
GS = 0x0602A054
LOAD_CB = 0x06012238
ENTRIES = {0x06012238: 'cb', 0x0601249C: 'file', 0x060124BC: 'queue', 0x060124DC: 'part'}   # 1ST's loader entries (some are not calls of s1st_load_cb)
RECS = 0x06024400
DIR_PTR = 0x06024618
RR_CNT = 0x060FC4A0                                     # SCENE_REREAD_SKIP's counters: four halfwords (skipped reads, skipped read-aheads, changed regions, reads kept)
RR_DESTS = (0x002D0000, 0x002E8000)
WRAM = ((0x00200000, 0x00300000), (0x06000000, 0x06100000))


def disc_reader(argv):
    """a function (fad, offset, length) -> the file's bytes from the image among the script's arguments, else None"""
    for a in argv:
        c = a if a.endswith('.cue') else a + '.cue'
        if os.path.isfile(c):
            sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'disc'))
            from iso import Iso
            d = os.path.dirname(os.path.abspath(c))
            t1 = next(ln.split('"')[1] for ln in open(c, encoding='utf-8') if ln.startswith('FILE'))
            iso = Iso(os.path.join(d, t1))
            def rd(fad, off, n):
                lba = fad - 150 + off // 2048
                return iso.read(lba, off % 2048 + n)[off % 2048:off % 2048 + n]
            return rd
    return None


def in_wram(a, n):
    return any(lo <= a and a + n <= hi for lo, hi in WRAM)


def install(outp, script_args):
    """the probe put on Host (init and run patched); the open output file (the caller closes it). script_args: the script's arguments, which name the image"""
    sys.path.insert(0, HERE)
    import libretro_host as LH
    out = open(outp, 'w', encoding='utf-8')
    rd = disc_reader(script_args)
    _init = LH.Host.__init__

    def init(self, *a, **k):
        k.pop('core', None); a = a[1:] if a else a
        _init(self, CORE, *a, **k)
        self._rrcnt = 0; self._rrskips = 0; self._rrlast = {}; self._rrpost = {}; self._f = 0; self._armed = False; self._rrp = {}; self._rrc = {}
    LH.Host.__init__ = init
    _run = LH.Host.run

    def run(self, frames=1):
        if frames != 1: return _run(self, frames)
        L = self.lib
        if not self._armed:
            L.retro_sf3trace_captures_ex.restype = C.c_size_t
            [L.retro_sf3trace_watch(a, 1) for a in ENTRIES]; L.retro_sf3trace_set(4); self._armed = True
        _run(self, 1)
        f = self._f; self._f += 1
        gs = self.r32(GS)
        sc = self.r16(gs + 0x10) if 0x06000000 <= gs < 0x06100000 else None
        en = self.r16(gs + 0x12) if sc is not None else None
        # reads that have ended (their record is idle again, or taken by another read)
        for rec in list(self._rrp):
            p = self._rrp[rec]
            if self.r32(rec + 24) == 0 or self.r32(rec) != p['id'] or self.r32(rec + 4) != p['to'] or f - p['f0'] > 2000:
                del self._rrp[rec]
                new = self.read(p['to'], p['len'])
                if p['to'] in RR_DESTS: self._rrpost[(p['w0'], p['off'], p['len'])] = new       # what a read of this key leaves behind (its callback's result too)
                old = p['snap']
                nd = sum(1 for a, b in zip(old, new) if a != b) if old != new else 0
                fr = next((i for i, (a, b) in enumerate(zip(old, new)) if a != b), -1) if nd else -1
                out.write(json.dumps(dict(f=p['f0'], sc=p['sc'], en=p['en'], id=p['id'], to=p['to'], off=p['off'], bytes=p['bytes'], len=p['len'],
                                          w0=p['w0'], w1=p['w1'], same=int(nd == 0), nd=nd, fr=fr, fr_len=f - p['f0'], n=p['n'])) + '\n')
        cand = []
        n = L.retro_sf3trace_captures_ex(None, 0, 0)
        if n:
            buf = (C.c_uint32 * (14 * n))(); L.retro_sf3trace_captures_ex(buf, n, 1)
            for i in range(n):
                pc, rid, to, off, nb = buf[14 * i:14 * i + 5]
                kind = ENTRIES.get(pc & 0x1FFFFFFF)
                if kind is None or sc is None: continue
                rid = C.c_int32(rid).value
                if kind == 'file': off, nb = 0, 0x01000000       # (id, to, callback, argument)
                elif kind == 'queue': off, nb = 0, 0x01000000    # (id, to)
                off = C.c_int32(off).value; nb = C.c_int32(nb).value
                tab = self.r32(DIR_PTR); w0 = w1 = None
                if 0x06000000 <= tab < 0x06100000 or 0x00200000 <= tab < 0x00300000:
                    w0 = self.r32(tab + rid * 12); w1 = self.r32(tab + rid * 12 + 4)
                cnt = self._rrc.get((w0, w1), 0) + (1 if to else 0)
                self._rrc[(w0, w1)] = cnt
                if to in RR_DESTS: self._rrlast[to] = (f, rid, off, nb, w0, w1)
                if not to:
                    out.write(json.dumps(dict(f=f, sc=sc, en=en, id=rid, to=0, off=off, bytes=nb, w0=w0, w1=w1, ahead=1)) + '\n')
                    continue
                rec = None
                for j in range(16):
                    r = RECS + j * 32
                    if self.r32(r + 24) in (1, 2) and C.c_int32(self.r32(r)).value == rid and self.r32(r + 4) == to:
                        rec = r
                if rec is None:
                    out.write(json.dumps(dict(f=f, sc=sc, en=en, id=rid, to=to, off=off, bytes=nb, w0=w0, w1=w1, unseen=1)) + '\n')
                    continue
                ln = self.r32(rec + 12)
                if not ln or not in_wram(to, ln):
                    out.write(json.dumps(dict(f=f, sc=sc, en=en, id=rid, to=to, off=off, bytes=nb, len=ln, w0=w0, w1=w1, other=1)) + '\n')
                    continue
                self._rrp[rec] = dict(f0=f, sc=sc, en=en, id=rid, to=to, off=off, bytes=nb, len=ln, w0=w0, w1=w1, n=cnt, snap=self.read(to, ln))
        c16 = self.r16(RR_CNT)
        if ((c16 - self._rrcnt) & 0xFFFF) and rd is not None:     # the engine's counter rose: a read was skipped; the last read asked of that destination is it
            for to, (f0, rid, off, nb, w0, w1) in list(self._rrlast.items()):
                if f - f0 > 4: continue
                ln = w1 if nb > 0xFFFFF else nb                  # a whole file: the directory's size
                now = self.read(to, ln); raw = rd(w0, off, ln)
                post = self._rrpost.get((w0, off, ln))
                nd_raw = sum(1 for a, b in zip(now, raw) if a != b)             # bytes the callback changed (a sheet's relocated lists)
                ok = int(now == raw or (post is not None and now == post))      # the file's bytes, or what the last read of this key left (callback applied)
                out.write(json.dumps(dict(f=f, sc=sc, en=en, id=rid, to=to, off=off, bytes=nb, len=ln, w0=w0, w1=w1, skip=1, ok=ok, nd_raw=nd_raw, vs_last=int(post is not None and now == post), n=(c16 - self._rrcnt) & 0xFFFF)) + chr(10))
        self._rrcnt = c16
        if self._f % 2000 == 0: out.flush(); print('frame', self._f, flush=True)
    LH.Host.run = run
    return out


def main():
    script = os.path.abspath(sys.argv[2])
    out = install(sys.argv[1], sys.argv[3:])
    sys.argv = [script] + sys.argv[3:]
    sys.path.insert(0, os.path.dirname(script))
    try:
        runpy.run_path(script, run_name='__main__')
    finally:
        out.close()


if __name__ == '__main__':
    main()
