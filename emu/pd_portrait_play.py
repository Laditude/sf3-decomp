"""PD_PORTRAITS in Beetle (core-pd, 1 Dec 2026): the status portrait of a force member the Premium Disc redraws, read from VDP1.

    python -I emu/pd_portrait_play.py IMAGE.cue STATE OUT --char 7 [--class 0x48] [--expect FACE64A.DAT]

A battle state of the translated Scenario 3 (the user's Beetle states, e.g. battle 305), IMAGE a disc made from the same S3
image with tools/data/pd_art.py's files in it (the same file system as the state's). Run to a force member's turn, SYNTHETIC:
character CHAR's class byte (record +0x78) set to CLASS, a final-tier class the game gives at level 20 or more (the state's
force has no final-tier member), then the free cursor (Saturn B) onto the character with the summary key and the next-unit
key (as qol-ui's qoltest.py spm), the summary opened: X017's portrait record FACE_REC (0x0608EFA0), its VDP1 command and the
64 x 64 texture in VRAM, against the slot of the status portrait file the image holds (and against the original file's slot,
which must differ). VIEW_FACE (0x0608D8A8) must be CHAR. Writes OUT/report.json, OUT/summary.png (screenshot), OUT/texture.png."""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'data')); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from libretro_host import Host, POKE_CORE
import beetle, pd_art, portraits

SAT = [(0x400, 'B'), (0x100, 'A'), (0x200, 'R'), (0x40, 'Y'), (0x20, 'X'), (0x10, 'L'), (0x800, 'START'), (0x80, 'R2'), (0x08, 'L2')]


def btn(h, gs, off):
    m = h.r16(gs + off)
    return next(r for bit, r in SAT if m & bit)


def rec(i): return 0x06033BE0 + 0xB0 * i if i <= 59 else 0x0602BAA0 + 0xB0 * i


def turn_unit(h, gs):
    i = h.r16(gs + 0x2A)
    return h.r16(gs + 0x2C + 2 * i) if i < 64 else 0xFFFF


def to_player_turn(h, gs, limit=30000):
    conf = btn(h, gs, 0x108)
    for f in range(0, limit, 10):
        u = turn_unit(h, gs)
        r = h.read(0x060B9000, 4096)
        if u <= 59 and sum(1 for v in r if v == 1) > 0:
            h.run(60)
            return f, u
        if f % 60 == 0: h.hold(conf, 4, 6)
        else: h.run(10)
    return None, None


def vdp1_commands(vram):
    out = []
    for off in range(0, 0x20000, 32):
        ctrl = vram[off] << 8 | vram[off + 1]
        if ctrl & 0x8000 or (ctrl & 0xF) > 2: continue
        f = struct.unpack('>8H', bytes(vram[off:off + 16]))
        out.append((off, dict(ctrl=f[0], pmod=f[2], colr=f[3], srca=f[4], size=f[5])))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--char', type=int, required=True); ap.add_argument('--class', dest='cls', type=lambda s: int(s, 0), default=0)
    ap.add_argument('--tier', type=int, default=2)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    res = dict(cue=a.cue, state=a.state, char=a.char, notes=[])
    h = Host(core=POKE_CORE)
    h.load_game(a.cue); h.load_state(a.state)
    gs = h.r32(0x0602A054)
    f, u = to_player_turn(h, gs)
    res['turn'] = dict(frames=f, unit=u)
    front = h.read(gs + 0x101, 1)[0]
    if a.cls:
        h.write(rec(a.char) + 0x78, bytes([a.cls]))
        res['notes'].append(f'SYNTHETIC: character {a.char}\'s class byte set to {a.cls:#x} (a final-tier class)')
    lst = [i for i in list(range(60)) + list(range(0x80, 0xBC))
           if h.read(rec(i) + 0x98, 1)[0] == front and struct.unpack('>h', h.read(rec(i) + 0x82, 2))[0] > 0
           and (i <= 59 or h.read(rec(i) + 0x97, 1)[0] != 9)]
    res['units'] = [hex(i) for i in lst]
    k = lst.index(u); steps = (lst.index(a.char) - k) % len(lst)
    bB, nxt, pick, cancel = 'A', btn(h, gs, 0x10E), btn(h, gs, 0x108), btn(h, gs, 0x106)
    h.hold(bB, 4, 60)
    for _ in range(steps):
        h.hold(nxt, 4, 90); h.hold(pick, 4, 60)
    h.write(0x0608D8A8, b'\xAA\xAA\xAA\xAA')
    h.hold(pick, 4, 200)
    face = struct.unpack('>i', h.read(0x0608D8A8, 4))[0]
    res['view_face'] = face
    h.run(60)
    h.screenshot(os.path.join(a.out, 'summary.png'))
    sp = os.path.join(a.out, 'summary.state'); h.save_state(sp)
    h.close()
    if face != a.char: res['error'] = f'VIEW_FACE {face}, not {a.char}'; json.dump(res, open(os.path.join(a.out, 'report.json'), 'w'), indent=1); print(json.dumps(res)); sys.exit(1)
    s = beetle.sections(sp); vram = beetle.be16_words(s['VDP1']['VRAM'])
    mem = beetle.be16_words(s['MAIN']['WorkRAMH'])
    recw = [struct.unpack('>I', mem[0x0608EFA0 - 0x06000000 + 4 * j:0x0608EFA0 - 0x06000000 + 4 * j + 4])[0] for j in range(7)]
    off = recw[2] & 0x7FFFF
    cmds = [(o, c) for o, c in vdp1_commands(vram) if c['srca'] == (off >> 3) & 0xFFFF and c['size'] == 0x0840]
    res['face_rec'] = [hex(v) for v in recw]
    res['vdp1_commands'] = [dict(at=hex(o), pmod=hex(c['pmod']), colr=hex(c['colr']), srca=hex(c['srca']), size=hex(c['size'])) for o, c in cmds]
    tex = [vram[off + 2 * i] << 8 | vram[off + 2 * i + 1] for i in range(4096)]
    # the expected slot: X017's table of the image, the file of the image / of the original
    s3 = pd_art.Disc('S3'); tab = pd_art.x017_slots(s3)
    row = (a.char // 20) * 64 + a.char; v = tab[row][a.tier]; fname = 'FACE64' + 'ABC'[row // 64] + '.DAT'
    import x5lib
    iso, files = x5lib.disc_files(x5lib.track1(a.cue)); ent = {f['name']: f for f in files}[fname]
    new = iso.read(ent['lba'], ent['size'])[v:v + 0x2000]
    old = s3.read(fname)[v:v + 0x2000]
    newp, oldp = portraits.words_of(new), portraits.words_of(old)
    res['slot'] = dict(file=fname, offset=v, slot=v // 0x2000)
    res['texture_equals_image_slot'] = tex == newp
    res['texture_equals_original_slot'] = tex == oldp
    res['pixels_differing_from_original'] = sum(1 for x, y in zip(newp, oldp) if x != y)
    from PIL import Image
    im = Image.new('RGB', (64, 64)); px = im.load()
    for i, c in enumerate(tex): px[i % 64, i // 64] = portraits.to_rgb(c)
    im.resize((256, 256), Image.NEAREST).save(os.path.join(a.out, 'texture.png'))
    res['pass'] = bool(res['texture_equals_image_slot'] and not res['texture_equals_original_slot'])
    json.dump(res, open(os.path.join(a.out, 'report.json'), 'w'), indent=1)
    print(json.dumps(res)); sys.exit(0 if res['pass'] else 1)


if __name__ == '__main__':
    main()
