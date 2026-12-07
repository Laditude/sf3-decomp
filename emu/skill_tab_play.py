"""The Skill Tree's SKILL tab in real play (st3, 7 Dec 2026; decomp/include/skill_tab.h), on an image built with the Skill Tree
(build.py definitive --developer --enable skill-tree) and the 4 MB cartridge: the owner's real Scenario 3 save (SFORCE33_03 in
ExternalBackupRAM-Sc3-Ch4.bin) continued in the field (blacksmith_play's boot), the field menu opened with the pad's menu button, the
status window opened for a member, the tab bar's last tab selected (right from the status page; four times), pictures and RAM reads
for each member shown. The tab's content is checked against the state (cartridge 0x22421000) and the data (data/skills/characters.csv),
not against a picture.

    python -I emu/skill_tab_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME load            -> OUT/loaded.state (the field after the load)
    python -I emu/skill_tab_play.py IMAGE.cue OUT --state OUT/loaded.state keys A,w30,DOWN,...   one tap a name (wN waits N frames, sNAME a picture)

SYNTHETIC aids are named where used (a bought step written into the cartridge's state to see a drawn gem: the game cannot buy yet)."""
import os, sys, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import libretro_host as LH
import beetle
import struct

SK = 0x22421000
PAGE_MODE = 0x0608F250
SKT_STATE = SK + 0x280


POOL_HEAD, POOL_LO, POOL_HI = 0x0603C1C0, 0x060C9000, 0x060CC000       # X003's sprite-command pool: 48-byte nodes, the free list's head


def pool_free(h):
    """the free nodes of X003's command pool (walked from the head; a node's first word is the next), or -1 when the list is broken"""
    n, p = 0, h.r32(POOL_HEAD)
    while p and n < 400:
        if not POOL_LO <= p < POOL_HI: return -1
        n += 1; p = h.r32(p)
    return n


def walk(path):
    """the state's VDP1 command list as the chip walks it: [(command words)] up to the end command (jumps and calls followed)"""
    s = beetle.sections(path)
    vram = beetle.be16_words(s['VDP1']['VRAM'])
    out, a, seen, stack = [], 0, set(), []
    while a not in seen and len(seen) < 4000 and a + 32 <= len(vram):
        seen.add(a)
        w = struct.unpack_from('>16H', vram, a)
        out.append(w)
        if w[0] & 0x8000: break
        jp = (w[0] >> 12) & 7
        nxt = a + 32
        if jp in (1, 5): nxt = w[1] * 8
        elif jp in (2, 6): stack.append(a + 32); nxt = w[1] * 8
        elif jp in (3, 7): nxt = stack.pop() if stack else a + 32
        a = nxt
    cart = s.get('CART_EXTRAM')
    return out, s


def sprites(cmds):
    """the drawing commands with a texture: (kind, srca byte address, w, h, xa, ya, the zoom words)"""
    out = []
    for w in cmds:
        if w[0] & 0x8000 or (w[0] & 0xF) > 2: continue
        v = struct.unpack('>8h', struct.pack('>8H', *w[6:14]))
        out.append((w[0] & 0xF, w[4] * 8, ((w[5] >> 8) & 0x3F) * 8, w[5] & 0xFF, v[0], v[1], v[2:8]))
    return out


def patch_cart(h, addr, data):
    """SYNTHETIC: bytes written into the 4 MB cartridge's RAM (addr 0x22xxxxxx / 0x02xxxxxx) by changing the state and loading it again
    (Host.write reaches work RAM only; the state stores the cartridge as 16-bit words in host order: byte o at o ^ 1)"""
    d = bytearray(h.state_bytes())
    p = 32
    while p + 36 <= len(d):
        name = bytes(d[p:p + 32]).rstrip(bytes(1)).decode('latin1'); ln = struct.unpack_from('<I', d, p + 32)[0]
        q, end = p + 36, p + 36 + ln
        if name == 'CART_EXTRAM':
            while q < end:
                nl = d[q]; vn = bytes(d[q + 1:q + 1 + nl]).decode('latin1')
                vs = struct.unpack_from('<I', d, q + 1 + nl)[0]; base = q + 5 + nl
                if vn == 'LO':
                    for i, b in enumerate(data): d[base + ((addr & 0x1FFFFF) + i ^ 1)] = b
                    h.load_state(bytes(d)); return
                q = base + vs
        p = end
    raise RuntimeError('no cartridge RAM in the state')


def cart_bytes(path, addr, n):
    c, _ = beetle.load(path)
    return c.read_bytes(addr, n)


def cart(a):
    _init = LH.Host.__init__

    def init(self, *args, **k):
        opts = dict(k.pop('options', None) or {})
        opts['beetle_saturn_cart'] = 'Extended RAM (4MB)'
        _init(self, *args, options=opts, **k)
    LH.Host.__init__ = init


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram'); ap.add_argument('--file'); ap.add_argument('--state')
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--cart', default='4mb')
    ap.add_argument('--keep', action='store_true', help='keep the NN_name.state files')
    ap.add_argument('op')
    ap.add_argument('seq', nargs='?', default='')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    if a.cart == '4mb': cart(a)
    if a.op == 'load':
        import blacksmith_play as B
        a.hq = a.stand_ins = None; a.join = ''; a.level = ''; a.scene = None; a.case = ''; a.gold = None
        r = B.BS(a)
        if not r.boot(): sys.exit(1)
        r.settle(6000)
        r.shot('loaded')
        open(os.path.join(a.out, 'loaded.state'), 'wb').write(r.h.state_bytes())
        r.buttons_known()
        r.say(f'talk {r.talk}, cancel {r.back}; menu button: GS +0x108 = {r.h.r16(r.gs() + 0x108):#x}')
        open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(r.lines) + '\n')
        return 0
    import blacksmith_play as B
    a.hq = a.stand_ins = None; a.join = ''; a.level = ''; a.scene = None; a.case = ''; a.gold = None
    r = B.BS(a)
    h = r.h
    h.load_state(open(a.state, 'rb').read())
    r.run(30)
    r.buttons_known()
    n = 0
    for tok in a.seq.split(','):
        if not tok: continue
        if tok.startswith('w'): r.run(int(tok[1:]))
        elif tok.startswith('s'):
            n += 1; nm = f'{n:02d}_{tok[1:]}'; r.shot(nm)
            st = os.path.join(a.out, nm + '.state'); h.save_state(st)
            cmds, _ = walk(st); sp = sprites(cmds)
            tab = cart_bytes(st, SKT_STATE, 16)
            r.say(f'{nm}: PAGE_MODE {h.read(PAGE_MODE, 1)[0]}; VDP1 {len(cmds)} commands, {len(sp)} textured; X003 pool free nodes {pool_free(h)}; '
                  f'tab state (shown, 3 handles) {struct.unpack(">4I", tab)}')
            icons = [q for q in sp if (q[2], q[3]) in ((24, 24), (16, 8))]
            r.say(f'   24x24 / 16x8 sprites (the tab frames and gems): {len(icons)}')
            for q in icons: r.say(f'     src {q[1]:#07x} {q[2]}x{q[3]} corners {q[4]},{q[5]} {q[6][0]},{q[6][1]} {q[6][2]},{q[6][3]} {q[6][4]},{q[6][5]}')
            open(os.path.join(a.out, nm + '.vdp1.txt'), 'w').write(chr(10).join(
                f'{k:3d} kind {q[0]} src {q[1]:#07x} {q[2]}x{q[3]} at ({q[4]},{q[5]}) {q[6]}' for k, q in enumerate(sp)) + chr(10))
            os.remove(st) if not a.keep else None
        elif tok == 'cartbin':                          # a newer _CART.BIN (env CARTBIN) written over the cartridge's code block in the state (a quick look at a changed block without a new image; the image's own is replaced only by a build)
            patch_cart(h, 0x22424000, open(os.environ['CARTBIN'], 'rb').read()); r.run(2)
        elif tok.startswith('p'):                       # pC:S:V: SYNTHETIC: a bought step written into the state (p<char>:<slot>:<nibble>)
            c, s_, v = (int(x) for x in tok[1:].split(':'))
            o = SK + 4 + 9 * c + (s_ >> 1)
            tmp = os.path.join(a.out, 'tmp_patch.state'); h.save_state(tmp)
            b = cart_bytes(tmp, o, 1)[0]; os.remove(tmp)
            b = (b & 0x0F) | v << 4 if not s_ & 1 else (b & 0xF0) | v
            patch_cart(h, o, bytes([b])); r.run(2)
            r.say(f'SYNTHETIC: character {c} slot {s_} set to {v}')
        else:
            r.tap({'MENU': 'B', 'OK': 'R', 'BACK': 'A'}.get(tok, tok), 10)
    open(os.path.join(a.out, 'report.txt'), 'a').write(chr(10).join(r.lines) + chr(10))
    return 0


if __name__ == '__main__':
    sys.exit(main())
