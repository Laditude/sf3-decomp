"""The text bank's area under a write watch (Extended spells phase 1, xsp1, 5 Dec 2026; docs/EXTENDED_SPELLS.md "Phase 1
proofs"): is the X5 bank at 0x00200000 loaded and intact wherever a spell's row, name or description is read, does anything
read the spare header words hdr[10] / hdr[11] (0x00200028-0x0020002F), and who writes 0x00200000-0x0020FFFF at all.

    python -I emu/xsp_bank_watch.py OUT [--battles 4,6,15] [--fields 12,22] [--boot] [--frames 9000] [--field-frames 3000]
                                        [--boot-frames 9000] [--cue IMAGE.cue] [--boot-cue IMAGE.cue] [--state-dir DIR]

The S3 disc's own engine (x5lib TEST_DISC: the image the user's real-play states were made on) on the tracing core's write-log
build (emu/x018_ext_watch.py's Run; tools/tracecore), from the state's first frame to its last:
- every write into 0x00200000-0x00210000 (CPU, DMA, DSP), grouped per frame and writer;
- the calls of x002_spell_row (0x0602C3C0, r4 the spell) and of X003's two message readers' open functions (0x060392F0 and
  0x06039494, r4 the message id: names 0x4D2-0x51B and descriptions 0x35C-0x3A5 are spells'), by the core's argument capture;
- at a frame with such a call (at most one check in 10 frames), the bank in RAM compared byte for byte with the X5 file of the
  disc it equals (found by its bytes): "intact" when 0x00200000 + the file's size holds the file;
- the master's data reads of 0x00200024-0x00200030 (hdr[9], read by X003, and hdr[10] / hdr[11]) by the read log, and every
  master, slave or DMA read of 0x00200028-0x0020002F by the read bitmaps.
Runs:
- --battles: battle states, SYNTHETIC driving as emu/split_tmp_watch.py (every 30 frames each force member on the field gets
  the AI flag, record +0x96, so both sides act: moves, attacks, spells, combat scenes); confirm tapped every 20 frames;
- --fields: field states; the field menu opened and its MAGIC page walked (Saturn A, Left, A, A, Down ..., Saturn B back) in a
  loop with a walk between: the magic list's names, descriptions, icons and the spell rows;
- --boot: power-on of --boot-cue (default the same disc) with the internal backup RAM holding the user's S3 file (the host's
  GS-9203_V1.001.bkr, copied to OUT): the logos, the opening film (scene 0, OPMOVIE, if it plays), the title, Start, the File
  screen (scene 1, its file list by X032), the file loaded (scene 53); the inputs are BOOT_PADS (the S3 disc only).
Each state's cached GFS directory is pointed at the disc first (state_patch.gfs_dir_writes). Writes OUT/xsp_bank_watch.txt
and OUT/xsp_bank_watch.json; exit 0 when every check found the bank intact and nothing read 0x00200028-0x0020002F."""
import os, sys, json, glob, shutil, hashlib, argparse, collections, ctypes as C
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc')]
import x018_ext_watch as W
from libretro_host import Host, PAD
import x5lib

LO, HI = 0x00200000, 0x00210000
HDR_LO, HDR_HI = 0x00200024, 0x00200030           # hdr[9] (X003's block table pointer), hdr[10], hdr[11]
SPARE_LO, SPARE_HI = 0x00200028, 0x00200030
SPELL_ROW, OPEN_A, OPEN_B = 0x0602C3C0, 0x060392F0, 0x06039494
GS_PTR, CHARS = 0x0602A054, 0x06033BE0
FLAGS = 2 | 4 | 8 | 16 | 32 | 64
SAVES_SRC = 'P:/Projects/Modding - SF3 Project/Toolchain/libretro/saves/GS-9203_V1.001.bkr'
lines = []
# the boot's inputs on the S3 disc (found by screenshots, 5 Dec 2026): Start at the title (2400) and again (2800) into the
# File screen's scene (1, 1, the wizard and Fey); the libretro A (Saturn's C) through its lines until the menu (Continue) at
# about 6000; the libretro B (Saturn's A) at 6100 opens the file list (X032: the file's leader, level, scene, member faces),
# at 6500 loads the file (scene 53, Destonia HQ)
BOOT_PADS = {}
for _f, _b in [(2400, 'START'), (2800, 'START')] + [(_x, 'A') for _x in range(3200, 6000, 150)] + [(6100, 'B'), (6500, 'B')]:
    for _k in range(4): BOOT_PADS[_f + _k] = (_b,)


def say(t):
    lines.append(t); print(t, flush=True)


def is_spell_msg(i):
    return 0x4D2 <= i <= 0x51B or 0x35C <= i <= 0x3A5


class Watch:
    """the core's marks, logs and captures over one run (a Host given)"""
    def __init__(self, h):
        self.h, L = h, h.lib
        self.L = L
        L.retro_sf3trace_set.argtypes = [C.c_uint]
        L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
        L.retro_sf3trace_writelog.restype = C.c_size_t
        L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
        L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
        L.retro_sf3trace_readlog.restype = C.c_size_t
        L.retro_sf3trace_readlog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
        L.retro_sf3trace_readlog_window.argtypes = [C.c_uint32, C.c_uint32]
        L.retro_sf3trace_watch.argtypes = [C.c_uint32, C.c_uint]
        L.retro_sf3trace_captures.restype = C.c_size_t
        L.retro_sf3trace_captures.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
        self.wbuf = (C.c_uint32 * (5 * (1 << 16)))()
        self.rbuf = (C.c_uint32 * (3 * (1 << 16)))()
        self.cbuf = (C.c_uint32 * (6 * (1 << 14)))()

    def start(self):
        L = self.L
        L.retro_sf3trace_reset()
        L.retro_sf3trace_writelog_window(LO, HI)
        L.retro_sf3trace_readlog_window(HDR_LO, HDR_HI)
        for a in (SPELL_ROW, OPEN_A, OPEN_B): L.retro_sf3trace_watch(a, 1)
        L.retro_sf3trace_set(FLAGS)
        self.drain()

    def drain(self):
        L = self.L
        n = L.retro_sf3trace_writelog(C.addressof(self.wbuf), 1 << 16, 1)
        b = self.wbuf
        writes = [tuple(b[5 * i:5 * i + 5]) for i in range(min(n, 1 << 16))]
        n = L.retro_sf3trace_readlog(C.addressof(self.rbuf), 1 << 16, 1)
        b = self.rbuf
        reads = [tuple(b[3 * i:3 * i + 3]) for i in range(min(n, 1 << 16))]
        n = L.retro_sf3trace_captures(C.addressof(self.cbuf), 1 << 14, 1)
        b = self.cbuf
        caps = [tuple(b[6 * i:6 * i + 6]) for i in range(min(n, 1 << 14))]
        return writes, reads, caps

    def spare_marks(self):
        """{who: [addresses of 0x00200028-0x0020002F read]} from the read bitmaps (L-WRAM after the 0x20000 H-WRAM bytes)"""
        out = {}
        for i, k in enumerate(('master', 'slave', 'DMA', 'block copy')):
            bm = C.string_at(self.L.retro_sf3trace_reads(i), 0x40000)
            base = 0x20000                                  # L-WRAM's part: byte (addr - 0x00200000) >> 3 after H-WRAM's
            out[k] = [a for a in range(SPARE_LO, SPARE_HI) if bm[base + ((a - LO) >> 3)] >> ((a - LO) & 7) & 1]
        return out

    def stop(self):
        self.L.retro_sf3trace_set(0)


class Banks:
    """the disc's X5 files, to name the bank RAM holds"""
    def __init__(self, cue):
        self.files = {}
        for name, _, data in x5lib.iter_x5(x5lib.track1(cue)):
            self.files[name] = data
        self.by_head = collections.defaultdict(list)
        for n, d in self.files.items(): self.by_head[d[:64]].append(n)

    def which(self, ram):
        """(name, intact): the file whose bytes RAM holds, or the nearest by header with the first differing offset"""
        cands = self.by_head.get(ram[:64], [])
        for n in cands:
            d = self.files[n]
            if ram[:len(d)] == d: return n, True, None
        for n in cands:
            d = self.files[n]
            off = next(i for i in range(len(d)) if ram[i] != d[i])
            return n, False, off
        return None, False, None


def scene(h):
    gs = h.r32(GS_PTR)
    if not 0x06000000 <= gs < 0x06100000: return None
    return h.r16(gs + 0x10), h.r16(gs + 0x12)


def ai_force(h):
    for i in range(60):
        rec = CHARS + 0xB0 * i
        if h.read(rec, 1)[0] and h.read(rec + 0x99, 1)[0] and h.read(rec + 0x97, 1)[0] == 0:
            h.write(rec + 0x96, b'\x01')


MAGIC_CYCLE = ([('B', 4), ((), 40), ('LEFT', 6), ((), 20), ('B', 4), ((), 50), ('B', 4), ((), 60)] +
               [('DOWN', 4), ((), 45)] * 4 + [('A', 4), ((), 30)] * 4 + [('RIGHT', 30), ((), 30)])


def drive(kind, f):
    """the buttons of frame f of a run of that kind"""
    if kind == 'battle':
        return ('B',) if f % 20 in range(10, 13) else ()
    if kind == 'field':
        steps, t = [], 0
        for b, n in MAGIC_CYCLE:
            steps.append((t, t + n, b)); t += n
        k = f % t
        for s, e, b in steps:
            if s <= k < e: return (b,) if isinstance(b, str) else ()
    return ()


def run_one(h, banks, kind, frames, tag, out, boot=False):
    w = Watch(h)
    w.start()
    per = collections.defaultdict(lambda: collections.Counter())       # frame -> (who, pc) -> count, plus ranges
    rng = {}
    hdr_reads = collections.Counter()
    calls = collections.Counter()
    checks, bad, seen_banks = 0, [], collections.Counter()
    last_check = -99
    scenes, last_sc = [], None
    for f in range(frames):
        if kind == 'battle' and f % 30 == 0: ai_force(h)
        if boot:
            b = BOOT_PADS.get(f, ())
        else:
            b = drive(kind, f)
        h.buttons = {PAD[x] for x in b}
        h.run(1)
        writes, reads, caps = w.drain()
        for who, pc, addr, val, pr in writes:
            key = (who & 0xFF, pc if (who & 0xFF) in (0, 1) else 0)
            per[f][key] += 1
            a = addr & 0x0FFFFFFF
            lo, hi = rng.get((f, key), (a, a))
            rng[(f, key)] = (min(lo, a), max(hi, a))
        for pc, addr, n in reads: hdr_reads[(pc, addr & 0x0FFFFFFF)] += 1
        spell_now = []
        for pc, r4, r5, r6, r7, pr in caps:
            if pc == SPELL_ROW: calls['x002_spell_row'] += 1; spell_now.append(('row', r4 & 0xFFFF))
            elif pc in (OPEN_A, OPEN_B):
                i = r4 & 0xFFFF
                if is_spell_msg(i): calls['name' if i >= 0x4D2 else 'description'] += 1; spell_now.append(('msg', i))
                else: calls['other message'] += 1
        sc = scene(h)
        if sc != last_sc:
            scenes.append((f, sc)); last_sc = sc
        if spell_now and f - last_check >= 10:
            last_check = f
            ram = h.read(LO, HI - LO)
            name, ok, off = banks.which(ram)
            checks += 1
            seen_banks[(name, ok)] += 1
            if not ok: bad.append((f, sc, spell_now[:3], name, off))
    spare = w.spare_marks()
    w.stop()
    try: h.screenshot(os.path.join(out, f'{tag.replace(" ", "_")}.png'))
    except Exception: pass
    # the writes, in bursts: consecutive frames of the same writer
    bursts = []
    for f in sorted(per):
        for key, n in per[f].items():
            lo, hi = rng[(f, key)]
            if bursts and bursts[-1]['key'] == key and bursts[-1]['last'] >= f - 3:
                bb = bursts[-1]; bb['last'] = f; bb['n'] += n; bb['lo'] = min(bb['lo'], lo); bb['hi'] = max(bb['hi'], hi)
            else:
                bursts.append(dict(key=key, first=f, last=f, n=n, lo=lo, hi=hi))
    say(f'== {tag}: {frames} frames; scenes ' + ', '.join(f'{fr}:{s[0]}.{s[1]}' if s else f'{fr}:-' for fr, s in scenes[:20]))
    say(f'   spell reads: ' + ', '.join(f'{k} {v}' for k, v in sorted(calls.items())) +
        f'; bank checks at those frames {checks}, intact {checks - len(bad)}; banks ' +
        ', '.join(f'{n or "?"}{"" if ok else " (NOT INTACT)"} x{c}' for (n, ok), c in seen_banks.most_common(8)))
    for b in bad[:8]: say(f'   NOT INTACT at frame {b[0]} scene {b[1]}: {b[2]} bank {b[3]} first difference +0x{b[4] or 0:X}')
    who = {0: 'master', 1: 'slave', 2: 'SH-2 DMA', 4: 'SCU DMA', 5: 'DSP'}
    say(f'   writes into {LO:08X}-{HI:08X}: {sum(b["n"] for b in bursts)} in {len(bursts)} bursts')
    for b in bursts[:40]:
        sc_at = next((s for fr, s in reversed(scenes) if fr <= b['first']), None)
        say(f'     frames {b["first"]}-{b["last"]} (scene {sc_at}): {who.get(b["key"][0], b["key"][0])}'
            + (f' pc {b["key"][1]:08X}' if b['key'][1] else '') + f', {b["n"]} writes, {b["lo"]:08X}-{b["hi"]:08X}')
    say('   master reads of 0x00200024-0x0020002F (read log): ' +
        (', '.join(f'{a:08X} by {pc:08X} x{n}' for (pc, a), n in sorted(hdr_reads.items())) or 'none'))
    say('   reads of hdr[10] / hdr[11] (0x00200028-0x0020002F, read bitmaps): ' +
        ', '.join(f'{k} {len(v)}' for k, v in spare.items()))
    spare_read = any(spare.values()) or any(SPARE_LO <= a < SPARE_HI for (pc, a) in hdr_reads)
    return dict(tag=tag, frames=frames, scenes=scenes, calls=dict(calls), checks=checks, bad=bad,
                banks={f'{n}|{ok}': c for (n, ok), c in seen_banks.items()},
                bursts=[dict(b, key=list(b['key'])) for b in bursts], hdr_reads=[[pc, a, n] for (pc, a), n in hdr_reads.items()],
                spare=spare), (not bad) and not spare_read


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--battles', default='4,6,15')
    ap.add_argument('--fields', default='12,22')
    ap.add_argument('--boot', action='store_true')
    ap.add_argument('--frames', type=int, default=9000)
    ap.add_argument('--field-frames', type=int, default=3000)
    ap.add_argument('--boot-frames', type=int, default=9000)
    ap.add_argument('--cue')
    ap.add_argument('--boot-cue')
    ap.add_argument('--boot-cart', default='None')
    ap.add_argument('--state-dir', default=W.STATE_DIR)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    cue = a.cue or x5lib.cue(x5lib.TEST_DISC)
    say(f'disc {cue}')
    banks = Banks(cue)
    say(f'{len(banks.files)} X5 files on the disc')
    res, ok = [], True
    runs = [(int(n), 'battle') for n in a.battles.split(',') if n.strip()] + [(int(n), 'field') for n in a.fields.split(',') if n.strip()]
    for n, kind in runs:
        state = os.path.join(a.state_dir, f'GS-9203_V1.001.state{n}')
        tag = f'state {n} ' + ('battle (AI-led force, SYNTHETIC driving)' if kind == 'battle' else 'field (the MAGIC page)')
        if not os.path.isfile(state): say(f'{tag}: no state {state}'); ok = False; continue
        r = W.Run(cue, state)
        r.run(2)
        out, good = run_one(r.h, banks, kind, a.frames if kind == 'battle' else a.field_frames, tag, a.out)
        r.close()
        res.append(out); ok &= good
    if a.boot:
        bc = a.boot_cue or cue
        saves = os.path.join(a.out, 'saves')
        os.makedirs(saves, exist_ok=True)
        shutil.copy(SAVES_SRC, os.path.join(saves, os.path.splitext(os.path.basename(bc))[0] + '.bkr'))
        h = Host(core=W.CORE, options={'beetle_saturn_cart': a.boot_cart}, saves=saves)
        h.load_game(bc)
        bb = banks if bc == cue else Banks(bc)
        out, good = run_one(h, bb, 'boot', a.boot_frames, f'power-on of {os.path.basename(bc)} (film, title, File screen, Continue)',
                            a.out, boot=True)
        h.close()
        res.append(out); ok &= good
    say('PASS: the bank intact at every spell read checked, nothing read hdr[10] / hdr[11]' if ok else 'FAIL (see above)')
    open(os.path.join(a.out, 'xsp_bank_watch.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    json.dump(res, open(os.path.join(a.out, 'xsp_bank_watch.json'), 'w'), default=str)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
