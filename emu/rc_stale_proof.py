"""rcx1: proof that the read cache's copy leaves the SH-2's data cache stale. Loads a kept cast state of the failing run
(emu/rc_cast_probe.py's cast.state, the frame the combat's model-load is about to run), and compares for the model header
the cache serves (file id 880, 0x800 bytes at 0x060A0000):
  - the bytes in work RAM after the cache's copy,
  - the words X014 parsed (the parts table 0x0609D2C0, 16 bytes a part: offset, -, size),
  - the cartridge bytes of the read that EARLIER filled the same destination (file 700's 0x1000 bytes at 0x060A0000, the
    cache entry {dir 0x2CE71, offset 0x9800, asked 0x1000}), whose first words are what the CPU still held in its cache.

    python -I emu/rc_stale_proof.py IMAGE.cue OUT BRAM FILE [--state cast.state]"""
import os, sys, struct, argparse, types
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rc_cast_probe as P
S, lockstep = P.S, P.lockstep


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out'); ap.add_argument('bram'); ap.add_argument('file'); ap.add_argument('--state')
    x = ap.parse_args()
    os.makedirs(x.out, exist_ok=True)
    a = types.SimpleNamespace(image=x.image, out=x.out, bram=x.bram, file=x.file, cart='4mb', frames=20000, enemy=True)
    r = S.boot(a, os.path.join(x.out, 'boot'))
    h = r.h
    blob = open(x.state, 'rb').read() if x.state else S.find_cast(r, a, print)
    h.load_state(blob)
    out = []
    for f in range(1, 60):
        h.buttons = lockstep.auto_buttons(h, f - 1)
        h.run(1)
        if h.r16(0x0609A524) == 3:
            cart = P.Cart(h, keep=True)
            hdr = h.read(0x060A0000, 0x40)
            tab = h.read(0x0609D2C0, 0x40)
            out.append(f'frame {f}: X014 step 3 reached')
            out.append('RAM header 060A0000      : ' + ' '.join('%08X' % w for w in struct.unpack('>4I', hdr[:16])))
            out.append('parts table 0609D2C0 (CPU): ' + ' '.join('%08X' % w for w in struct.unpack('>4I', tab[:16])))
            for i in range(128):
                e = struct.unpack('>8I', cart.read(P.ENT + i * 32, 32))
                if e[6] and e[0] == 0x2CE71 and e[2] == 0x9800 and e[3] == 0x1000:
                    d = cart.read(e[5], 16)
                    out.append('cart ent%d file 700 @0x9800 (dest 060A0000, earlier): ' % i + ' '.join('%08X' % w for w in struct.unpack('>4I', d)))
            pat = struct.pack('>3I', 0x14, 3, 0x2400)
            for i in range(128):
                e = struct.unpack('>8I', cart.read(P.ENT + i * 32, 32))
                if e[6]:
                    d = cart.read(e[5], (e[4] + 3) & ~3)
                    for o in range(0, len(d) - 11, 16):
                        if d[o:o + 12] == pat:
                            out.append('stale words found in cache ent%d dir %X/%X off %X asked %X at +%X (a 16-byte line of the read, dest +%X)' % (i, e[0], e[1], e[2], e[3], o, o))
            break
    open(os.path.join(x.out, 'proof.txt'), 'w').write('\n'.join(out))
    print('\n'.join(out))


if __name__ == '__main__':
    main()
