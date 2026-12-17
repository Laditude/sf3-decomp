"""rcx1: the RAM cartridge read cache and the enemy-target cast's "CD READ ERROR" (7 Dec 2026). Plays the cast as
fx1's probe_cd.py does (boots the owner's save, finds the cast, loads its state) and, instead of screenshots, logs the load
queue every frame it changes: the 16 read records (0x06024400, 32 bytes: id, to, offset, bytes, callback, arg, state, cache
mark), the 8 load slots (0x060237E4), the cache's header (0x22440000) and its virtual read-aheads (0x22441200). When the
loader's frame count (0x06021554) passes ARM the full state is dumped, with the cache's entries.

    python -I emu/rc_cast_probe.py IMAGE.cue OUT BRAM FILE [--frames 900] [--arm 200] [--cart 4mb]

Needs fx1's spell_looks_play.py (boot, find_cast: the save booted and the cast found); SPL names its folder."""
import os, sys, types, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
SPL = os.environ.get('SPL_EMU', 'D:/SF3Sync/wt/fx1/emu')
sys.path.insert(1, SPL)
import spell_looks_play as S
import lockstep

REC, SLOT, HDR, VS, ENT = 0x06024400, 0x060237E4, 0x22440000, 0x22441200, 0x22440100
LF = 0x06021554


class Cart:
    """the 4 MB cartridge's bytes, read from a serialized state (the core offers no memory id for it): found once by the cache's
    magic 'RCC1' at 0x22440000 (stored as 16-bit little-endian words, so 'CR1C', or straight), then a window read per call"""
    def __init__(self, h, keep=False):
        d = h.state_bytes()
        self.d = d if keep else None
        self.h = h
        # (rcc2, 16 Dec 2026) the first 'RCC1' is not always the header: since the read cache's code is the cartridge code block's
        # (ramcart_cache.h) the block holds the magic as a constant, at 0x22424000 up, before the header, and 1ST and X002 may hold it in
        # work RAM; rcc2_img_on2's counters came from the block's constants. A candidate must have its next-data word inside the ring
        # (0x22442000 up, as char_ext_play.Cart's), and with the code block in the cartridge (its magic 'CRTC' at 0x22424000) the block too
        first = None
        for pat, swap in ((b'RCC1', False), (b'CR1C', True)):
            i = d.find(pat)
            while i >= 0:
                self.swap, self.base = swap, i - 0x40000
                if self.base >= 0 and self.base + 0x400000 <= len(d):
                    w = struct.unpack('>I', self.read(HDR + 4, 4, d))[0]
                    if 0x22442000 <= w < 0x22800000:
                        if self.read(0x22424000, 4, d) == b'CRTC':
                            return
                        if first is None: first = (swap, self.base)
                i = d.find(pat, i + 1)
        if first is None:
            raise LookupError('the cache magic is not in the state: cache not set up')
        self.swap, self.base = first

    def read(self, addr, n, d=None):
        d = d or self.d or self.h.state_bytes()
        o = self.base + (addr & 0x3FFFFF)
        if not self.swap:
            return d[o:o + n]
        a = o & ~1
        raw = bytearray(d[a:o + n + 1 & ~1 if (o + n) & 1 else o + n])
        raw[0::2], raw[1::2] = raw[1::2], raw[0::2]
        return bytes(raw[o - a:o - a + n])


def snap(h, cart=None):
    return (h.read(REC, 16 * 32), h.read(SLOT, 8 * 12), cart.read(HDR, 0xC0) if cart else b'', cart.read(VS, 0x100) if cart else b'',
            h.r32(0x06028310), h.r32(0x06024604), h.r32(0x060237D8), h.r32(0x06021548), h.r32(0x0602154C), h.read(0x0609D2C0, 64),
            h.r16(0x0609A524), h.r32(0x0609A548))


def fmt(h, s, out):
    rec, slot, hdr, vs, idx, wr, cur, busy, stop, tp, xs, xf = s
    out.append('  x014 model state %d file %d parts ' % (xs, xf) + ' '.join('%X/%X/%X' % struct.unpack('>3I', tp[i * 16:i * 16 + 12]) for i in range(4)))
    out.append(f'  idx {idx} wr {wr} file {cur:08X} busy {busy} stop {stop}')
    for i in range(16):
        w = struct.unpack('>8I', rec[i * 32:i * 32 + 32])
        if w[6]:
            out.append(f'  rec{i:2d} id {w[0]:4d} to {w[1]:08X} off {w[2]:08X} len {w[3]:08X} cb {w[4]:08X} arg {w[5]:08X} st {w[6]} mark {w[7]:08X}')
    for i in range(8):
        w = struct.unpack('>3I', slot[i * 12:i * 12 + 12])
        if w[0] or w[1]:
            out.append(f'  slot{i} id {w[0]:4d} sectors {w[1]:5d} h {w[2]:08X}')
    if not hdr:
        return
    w = struct.unpack('>12I', hdr[:48])
    out.append('  hdr wp %08X ent %d cur %08X src %08X dst %08X left %X tot %X hits %d fills %d' % (w[1], w[2], w[3], w[4], w[5], w[6], w[7], w[8], w[9]))
    pf = struct.unpack('>24I', hdr[0x60:0xC0])
    out.append('  pf ' + ' '.join('%X/%X/%X' % tuple(pf[i * 3:i * 3 + 3]) for i in range(8) if any(pf[i * 3:i * 3 + 3])))
    for i in range(16):
        v = struct.unpack('>4I', vs[i * 16:i * 16 + 16])
        if v[0]:
            out.append(f'  vs{i} id+1 {v[0]} pos {v[1]:X} left {v[2]:X} dir {v[3]:08X}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out'); ap.add_argument('bram'); ap.add_argument('file')
    ap.add_argument('--frames', type=int, default=900); ap.add_argument('--arm', type=int, default=200); ap.add_argument('--cart', default='4mb')
    ap.add_argument('--state', help='a kept cast state to load instead of finding the cast')
    x = ap.parse_args()
    os.makedirs(x.out, exist_ok=True)
    a = types.SimpleNamespace(image=x.image, out=x.out, bram=x.bram, file=x.file, cart=x.cart, frames=20000, enemy=True)
    r = S.boot(a, os.path.join(x.out, 'boot'))
    h = r.h
    st = x.state
    blob = open(st, 'rb').read() if st else S.find_cast(r, a, print)
    if not st and blob:
        open(os.path.join(x.out, 'cast.state'), 'wb').write(blob)
    print('cast state', len(blob) if blob else None, flush=True)
    h.load_state(blob)
    try:
        cart = Cart(h)
    except LookupError:
        cart = None                      # an image without the cache: the queue only
    log, last, lastram, dumped, hdump = [], None, None, False, False
    for f in range(1, x.frames + 1):
        h.buttons = lockstep.auto_buttons(h, f - 1)
        h.run(1)
        ram = (h.read(REC, 512), h.read(SLOT, 96), h.r32(0x06028310), h.r32(0x060237D8))
        if ram != lastram or (h.r32(LF) & 0xFFFF) in (x.arm, 1):
            lastram = ram
            s = snap(h, cart)
        else:
            s = last
        if s != last:
            log.append(f'frame {f} loadframes {h.r32(LF):08X} EF {h.r16(S.EF_CODE):X} x014 {h.r32(S.X014_STATE):X}')
            fmt(h, s, log)
            last = s
        if h.r16(0x0609A524) == 3 and not hdump:
            hdump = True
            log.append(f'=== model header at frame {f}: file {h.r32(0x0609A548)}')
            hb = h.read(0x060A0000, 0x60)
            log.append('  RAM  ' + hb.hex())
            if cart:
                for i in range(128):
                    e = struct.unpack('>8I', cart.read(ENT + i * 32, 32))
                    if e[6] and e[2] == 0 and e[3] == 0x800 and e[4] == 0x800:
                        log.append(f'  ent{i} dir {e[0]:X}/{e[1]:X} cart ' + cart.read(e[5], 0x60).hex())
        if (h.r32(LF) & 0xFFFF) >= x.arm and not dumped:
            dumped = True
            log.append(f'=== ARMED frame {f}')
            fmt(h, s, log)
            for i in range(128 if cart else 0):
                e = struct.unpack('>8I', cart.read(ENT + i * 32, 32))
                if e[6]:
                    log.append(f'  ent{i:3d} dir {e[0]:08X} {e[1]:08X} off {e[2]:08X} asked {e[3]:08X} len {e[4]:X} at {e[5]:08X}')
            h.save_state(os.path.join(x.out, 'armed.state'))
        if f % 60 == 0:
            h.screenshot(os.path.join(x.out, f'f{f:04d}.png'))
    open(os.path.join(x.out, 'queue.log'), 'w').write('\n'.join(log))
    print('done; log lines', len(log))


if __name__ == '__main__':
    main()
