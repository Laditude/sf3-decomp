"""The battle preparation screen in play (OPT_BATTLE_PREP, step 1; decomp/include/battle_prep.h), on an all-in-one image, in
Beetle: one of the user's real saves continued into its battle, the screen checked in VDP2 (registers, colours, the bitmap)
against the build's _BPREP.BIN, left at once with Start, the registers, colours and seed checked put back, and the battle
from its deployment onwards recorded for a lockstep against another image's run (`compare`).

    python -I emu/battle_prep_play.py run IMAGE.cue OUT --bram SAVES.bin --file NAME [--bprep DIR] [--hold-start]
                                      [--fresh-battle] [--after N] [--frames N] [--cart none|4mb]
    python -I emu/battle_prep_play.py compare OUT_A OUT_B

run: the boot is emu/reserves_play.py's (the title, the Campaign select's Scenario 3, Gabriel's room's Continue, the file,
which loads in its own bank). The battle's load is watched each frame:
  - load: the first frame the loaded game state shows the save's scene (every mark below counts from it);
  - code: the overlay's table ('BPRP' at 0x06078F00): X002 has read the file's first part (the screen's switch on);
  - shown: SGL's register copy (0x060FFCC0) has NBG0 alone on (BGON 0x0101): the picture is read and set up;
  - up: the fade in is over (colour offset A 0): the screen is fully shown. A state and a screenshot are saved, VDP2's
    registers, CRAM 0x25F00A00-0x25F00BFF and bank B1's 240 rows of 320 checked against the picture of --bprep DIR's
    _BPREP.BIN (its table's picture for the bank), and Start pressed (3 frames): "left at once";
  - left: SGL's register copy equal to the copy the overlay saved as it began (its saved_regs, by DIR's bprep.map), the
    palette's CRAM equal to saved_cram, the seed equal to saved_seed: everything put back;
  - set_in: X015's first bytes (0x0609D800) changed: the battle set, queued after the screen, is in.
  Input: B every 60 frames from the load until the overlay is read or the battle set is in (the file menu's last box), none
  while the screen is up, B every 20 frames from the set or the screen's end (the battle's opening lines), in every run alike;
  - deploy: the characters' +0x99 set (x012_battle_deploy): the deployed list and the logic memory.
--hold-start: Start held from the load to the deployment (BP6: the screen skipped; the overlay's table never read).
--fresh-battle: SYNTHETIC, a save made during a battle (flag 0x109 set: it would resume, no deployment, no screen) started
  over: the flag cleared the moment the game state shows the save's scene (as reserves_play.py --fresh-battle).
From the deployment, AFTER frames (default 3,000) are played with lockstep.py's auto input (B tapped every 20 frames, the
characters on the battlefield given the AI flag every 30) and SGL's seed written to 0x12345678 then and after every frame
(as game_lockstep.py does: the runs' frame counts before the deployment differ, a CD read in particular), and the logic
memory (lockstep.LOGIC: the character and monster records, the game state with its play time (+4) masked, the event
flags) kept each frame: OUT/logic.json (the distinct states in order with their first frames), OUT/report.txt, OUT/marks.json.
compare: the two runs' deployments (the deployed ids, the logic memory at the deployment) and their sequences of distinct
logic states from it: identical, or one run's a prefix of the other's (it was cut off first). Exit 1 on a difference."""
import os, sys, json, struct, argparse, hashlib, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
for d_ in (HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp')):
    if d_ not in sys.path: sys.path.insert(0, d_)

GSP, FLAGS, CHARS = 0x0602A054, 0x06030FA0, 0x06033BE0
TABLE, MAGIC = 0x06078F00, b'BPRP'
X015 = 0x0609D800                                         # the battle set's last module (x002_main queues it last)
VREGS, SEED = 0x060FFCC0, 0x060FFF3C
CRAM_PAL, VRAM_B1 = 0xA00, 0x60000                         # palette 5 in CRAM, bank B1 in VDP2 VRAM (byte offsets)
LOGIC = [(0x06033BE0, 60 * 0xB0), (0x060312A0, 60 * 0xB0), (0x06030C50, 0x350), (0x06030FA0, 0x200)]
MASK = [(0x06030C50 + 4, 4)]                               # the play time (V-blanks)
# compare only: game state +0x1A, the battle map's file id on the image (x002_main writes it from the scene row at every
# scene's start): an image with the screen's file at id 1206 numbers the S1 / S2 port's files after it one higher (as the
# specials block, the monster bank and the films do), so the same map has another id
# and flag 0x246 (bit 0x40 of 0x06030FE8), which x012_block_hostiles (X012 export 74) sets while it works and clears as
# it returns: whether a frame's end falls inside it is the code's timing (the images' X002 lies differently)
MASK_IMAGE = [(0x06030C50 + 0x1A, 2), (0x06030FA0 + (0x246 >> 3), 1, 1 << (0x246 & 7))]
SEED_HELD = 0x12345678
BANK_OF_WORD = {1: 1, 2: 2, 3: 0}


def masked(mem, mask):
    mem = bytearray(mem)
    for a, n, *bits in mask:
        p = 0
        for la, ln in LOGIC:
            if la <= a < la + ln:
                if bits: mem[p + a - la] &= ~bits[0] & 0xFF
                else: mem[p + a - la:p + a - la + n] = bytes(n)
                break
            p += ln
    return bytes(mem)


def logic(h):
    return masked(b''.join(h.read(a, n) for a, n in LOGIC), MASK)


def vdp2(state):
    """(the registers as words by offset, CRAM, VRAM) from a state's bytes"""
    import beetle
    with tempfile.NamedTemporaryFile(delete=False, suffix='.state', dir=os.environ.get('TMP')) as f:
        f.write(state); p = f.name
    try:
        s = beetle.sections(p)['VDP2']
    finally:
        os.remove(p)
    regs = s['RawRegs']
    words = struct.unpack('<%dH' % (len(regs) // 2), regs)
    return words, beetle.be16_words(s['CRAM']), beetle.be16_words(s['VRAM'])


def bprep_file(d):
    """(the file's bytes, {symbol: address} of its overlay) of a bprep_build.py output folder"""
    data = open(os.path.join(d, '_BPREP.BIN'), 'rb').read()
    syms = {}
    for ln in open(os.path.join(d, 'bprep.map'), encoding='utf-8'):
        p = ln.split()
        if len(p) == 3: syms[p[2]] = int(p[0], 16)
    return data, syms


def picture(data, bank):
    """the picture the file's table gives bank BANK: (palette bytes, rows bytes) or None"""
    magic, ver, n, _ = struct.unpack_from('>IHBB', data, 0xF00)
    if magic != 0x42505250: return None
    k = data[0xF08 + (bank & 3)]
    if k >= n: return None
    off, size = struct.unpack_from('>II', data, 0xF10 + 8 * k)
    pic = data[off:off + size]
    return pic[:512], pic[512:]


def run(a):
    import reserves_play as RP
    from libretro_host import PAD
    a.image, a.cart, a.grid = a.image, a.cart, 3
    R = RP.Run(a)
    h = R.h
    marks, pre = {}, {}
    fb = None if not a.bprep else bprep_file(a.bprep)

    class Loaded(Exception): pass

    def at_load(f):
        """the first frame the game state is the save's: the boot's loop left (from here this run's own input)"""
        marks['load'] = 0
        if a.fresh_battle:
            fl = bytearray(h.read(FLAGS, 0x40))
            fl[0x109 >> 3] &= ~(1 << (0x109 & 7)) & 0xFF
            h.write(FLAGS, bytes(fl))
            R.say(f'boot frame {f}: SYNTHETIC: the save\'s battle started over (flag 0x109 cleared as the game state became the save\'s)')
        pre['f109'] = h.read(FLAGS + (0x109 >> 3), 1)[0] >> (0x109 & 7) & 1
        pre['on'] = [i for i in range(60) if h.read(CHARS + 0xB0 * i + 0x99, 1)[0]]
        for i in range(60): h.write(CHARS + 0xB0 * i + 0x99, bytes(1))
        R.say(f'boot frame {f}: the save\'s scene; SYNTHETIC (both runs alike): the characters\' deployed bytes (+0x99: '
              f'{pre["on"]} from the save) cleared so that the deployment shows (it sets them again)')
        raise Loaded()
    try:
        ok = R.boot(at_load)
    except Loaded:
        ok = True
    if not ok or 'load' not in marks: R.fails += 1; return done(R, a, marks)
    t0 = 0
    R.say(f'the save\'s scene: frame 0 from here (flag 0x109 {pre.get("f109")}; bank {R.bank})')
    if pre.get('f109'):
        R.check(False, 'the save resumes its battle (flag 0x109 set): no deployment and no screen; use --fresh-battle')
        return done(R, a, marks)
    gs = R.gs()
    f, pressed, deployed = 0, None, None
    x15 = h.read(X015, 32)
    for k in range(a.frames):
        f += 1
        # B every 60 frames until the overlay is read or the battle set is in (the file menu's last box after the load,
        # as the boot taps it), none while the screen is up, then every 20 (the battle's opening lines)
        tap = (f % 60 in range(30, 33) and 'code' not in marks and 'set_in' not in marks) \
            or (f % 20 in range(10, 13) and ('set_in' in marks or 'left' in marks))
        b = (('START',) if a.hold_start or (pressed is not None and f < pressed + 3) else ()) + (('B',) if tap else ())
        h.buttons = {PAD[x] for x in b}; h.run(1)
        if 'set_in' not in marks and h.read(X015, 32) != x15:
            marks['set_in'] = f; R.say(f'frame {f}: X015 read (0x{X015:08X}): the battle set in, the battle starts')
        if 'code' not in marks and h.read(TABLE, 4) == MAGIC:
            marks['code'] = f; R.say(f'frame {f}: the overlay read (its table at {TABLE:08X})')
        regs = h.read(VREGS, 0x120)
        bgon = struct.unpack_from('>H', regs, 0x20)[0]
        if 'code' in marks and 'shown' not in marks and bgon in (0x0101, 0):
            marks['shown'] = f; R.say(f'frame {f}: NBG0 alone on (BGON {bgon:#06x}): the picture set up')
        if 'shown' in marks and 'up' not in marks and struct.unpack_from('>H', regs, 0x114)[0] == 0:
            marks['up'] = f
            R.say(f'frame {f}: the fade in over in SGL\'s copy: the screen up (the state 2 frames later: VDP2 takes the copy at a '
                  f'due V-blank, every other one in a 30-frame stage)')
            h.buttons = set(); h.run(2); f += 2
            st = h.state_bytes()
            open(os.path.join(a.out, 'screen.state'), 'wb').write(st)
            R.shot('screen')
            words, cram, vram = vdp2(st)
            check_screen(R, words, cram, vram, fb, R.bank)
            pressed = f + 1
            R.say(f'frame {pressed}: Start pressed (3 frames)')
        if 'up' in marks and 'left' not in marks and fb:
            sym = fb[1]
            sr = h.read(sym['_saved_regs'], 0x120)
            if regs == sr:
                marks['left'] = f
                R.say(f'frame {f}: SGL\'s register copy equal to the overlay\'s saved copy: left')
                sc = h.read(sym['_saved_cram'], 0x200)
                cram_now = vdp2(h.state_bytes())[1][CRAM_PAL:CRAM_PAL + 0x200]
                R.check(cram_now == sc, 'the palette\'s CRAM (0x25F00A00, 512 bytes) put back')
                s0, now = h.r32(sym['_saved_seed']), h.r32(SEED)
                steps, s = None, s0
                for n in range(9):                  # (X002's next frame waits may have drawn from it since)
                    if s == now: steps = n; break
                    s = (s * 0x41C64E6D + 0x3039) & 0xFFFFFFFF
                R.check(steps is not None, f'SGL\'s seed put back: {now:#010x} is the saved {s0:#010x}'
                        + (f' drawn {steps} times since (the frames after it left)' if steps else ''))
        on = [i for i in range(60) if h.read(CHARS + 0xB0 * i + 0x99, 1)[0]]
        if on and h.r16(gs + 0x18):
            deployed = f
            break
    if deployed is None:
        R.check(False, 'no deployment seen'); R.shot('no_deployment')
        open(os.path.join(a.out, 'end.state'), 'wb').write(h.state_bytes())
        return done(R, a, marks)
    marks['deploy'] = deployed
    bid = h.r16(R.gs() + 0x18)
    R.say(f'frame {deployed} (+{deployed - t0}): battle {bid:#04x} deployed: {R.names(on)}')
    if a.hold_start: R.check('code' not in marks, 'Start held: the screen skipped (the overlay never read)')
    elif a.bprep: R.check('up' in marks and 'left' in marks, 'the screen shown and left')
    R.shot('deployed')
    open(os.path.join(a.out, 'deploy.state'), 'wb').write(h.state_bytes())
    import lockstep
    h.write(SEED, SEED_HELD.to_bytes(4, 'big'))
    states, prev = [], None
    first = logic(h)
    open(os.path.join(a.out, 'deploy_logic.bin'), 'wb').write(first)
    for k in range(a.after):
        h.buttons = lockstep.auto_buttons(h, k)
        if k % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        h.write(SEED, SEED_HELD.to_bytes(4, 'big'))
        m = logic(h)
        if m != prev:
            states.append([k, hashlib.sha1(m).hexdigest()])
            if len(states) <= 400: open(os.path.join(a.out, 'logic_%03d.bin' % (len(states) - 1)), 'wb').write(m)
            prev = m
    R.shot('after')
    R.say(f'{a.after} frames from the deployment: {len(states)} distinct logic states')
    json.dump({'deployed': on, 'battle': bid, 'deploy_logic': hashlib.sha1(first).hexdigest(), 'states': states},
              open(os.path.join(a.out, 'logic.json'), 'w'))
    return done(R, a, marks)


def check_screen(R, words, cram, vram, fb, bank):
    reg = lambda o: words[o // 2]
    R.say('  VDP2: ' + ' '.join(f'{n} {reg(o):04X}' for n, o in (('TVMD', 0), ('RAMCTL', 0x0E), ('CYCB1L', 0x1C), ('BGON', 0x20),
                                                                   ('CHCTLA', 0x28), ('BMPNA', 0x2C), ('MPOFN', 0x3C), ('SCRCTL', 0x9A),
                                                                   ('PRINA', 0xF8), ('CLOFEN', 0x110), ('COAR', 0x114))))
    R.check(reg(0x20) == 0x0101 and reg(0x28) & 0x7F == 0x12 and reg(0x3C) & 7 == 3 and reg(0x2C) & 7 == 5
            and reg(0xF8) & 7 == 2 and not reg(0x0E) & 0xC0 and reg(0x1C) == 0x44FF and not reg(0x9A) & 0x3F
            and reg(0x114) == 0, 'VDP2\'s registers: NBG0 alone on, a 512 x 256 bitmap of 256 colours at 0x60000 (bank B1) '
            'with palette 5, priority 2, no line scroll, B1 read by NBG0 and not RBG0, the colour offset 0')
    if not fb:
        R.say('  (no --bprep: the colours and bitmap not compared)'); return
    p = picture(fb[0], bank)
    if p is None:
        R.say(f'  the file has no picture for bank {bank}'); return
    pal, rows = p
    R.check(cram[CRAM_PAL:CRAM_PAL + 0x200] == pal, 'CRAM 0x25F00A00-0x25F00BFF = the picture\'s 256 colours')
    got = b''.join(vram[VRAM_B1 + y * 512:VRAM_B1 + y * 512 + 320] for y in range(240))
    R.check(got == rows, 'VDP2 bank B1: 240 rows of 320 = the picture\'s rows (512 bytes apart)')


def done(R, a, marks):
    json.dump(marks, open(os.path.join(a.out, 'marks.json'), 'w'))
    t0 = marks.get('load')
    if t0 is not None and 'deploy' in marks:
        line = f'marks (V-blanks from the load): ' + ', '.join(f'{k} +{v - t0}' for k, v in marks.items() if k != 'load')
        if 'up' in marks and 'left' in marks:
            line += (f'; to show {marks["up"] - t0 - (marks.get("code", t0) - t0)} after the code read '
                     f'({marks.get("shown", 0) - marks.get("code", 0)} the picture, {marks["up"] - marks.get("shown", 0)} the fade in), '
                     f'the press to left {marks["left"] - marks["up"] - 1}')
        R.say(line)
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    R.h.close()
    return 1 if R.fails else 0


def compare(a):
    """the two runs' deployments and distinct logic states, each state as kept (logic_NNN.bin, the first 400) with
    MASK_IMAGE's bytes left out (the map's file id: the images number the port's files differently)"""
    ja, jb = (json.load(open(os.path.join(d, 'logic.json'))) for d in (a.a, a.b))
    ma, mb = (json.load(open(os.path.join(d, 'marks.json'))) for d in (a.a, a.b))
    out, bad = [], 0
    out.append(f'A {a.a}: battle {ja["battle"]:#x}, deployed {ja["deployed"]}, {len(ja["states"])} states; marks {ma}')
    out.append(f'B {a.b}: battle {jb["battle"]:#x}, deployed {jb["deployed"]}, {len(jb["states"])} states; marks {mb}')
    if ja['deployed'] != jb['deployed'] or ja['battle'] != jb['battle']: out.append('FAIL the deployments differ'); bad += 1
    else: out.append('PASS the same battle and the same members deployed')
    la, lb = (open(os.path.join(d, 'deploy_logic.bin'), 'rb').read() for d in (a.a, a.b))
    raw = [where(i) for i in range(len(la)) if la[i] != lb[i]]
    la, lb = masked(la, MASK_IMAGE), masked(lb, MASK_IMAGE)
    diff = [i for i in range(len(la)) if la[i] != lb[i]]
    if diff:
        out.append(f'FAIL the logic memory at the deployment differs: {len(diff)} bytes: ' + ', '.join(where(i) for i in diff[:12])); bad += 1
    else:
        out.append('PASS the logic memory at the deployment is the same (records, game state but the play time, flags)'
                   + (f'; the map\'s file id (game state +0x1A) apart: {", ".join(raw)} (the image\'s numbering)' if raw else ''))

    def seq(d, j):
        """[(frame, hash, bytes)] with MASK_IMAGE applied, consecutive equal states merged"""
        s = []
        for k, (f, h) in enumerate(j['states']):
            p = os.path.join(d, 'logic_%03d.bin' % k)
            m = masked(open(p, 'rb').read(), MASK_IMAGE) if os.path.isfile(p) else None
            hh = hashlib.sha1(m).hexdigest() if m is not None else h
            if not s or s[-1][1] != hh: s.append((f, hh, m))
        return s
    sa, sb = seq(a.a, ja), seq(a.b, jb)
    # lockstep.py's rule for timing: the runs pass the same states in the same order; a state only one run shows at a
    # frame's end, for at most LAG frames between two states both show (a write the other run made within one frame), is
    # timing. Anything else (a state the other never passes that lasts, the order changed) is a difference
    LAG = 2
    ha, hb = {x[1] for x in sa}, {x[1] for x in sb}
    i = j = 0
    extra, part, lag = [], None, []
    while i < len(sa) and j < len(sb):
        if sa[i][1] == sb[j][1]: lag.append(sb[j][0] - sa[i][0]); i += 1; j += 1; continue
        if sa[i][1] not in hb:
            dur = (sa[i + 1][0] if i + 1 < len(sa) else sa[i][0]) - sa[i][0]
            if dur > LAG: part = ('A', i); break
            extra.append(('A', sa[i][0], dur, sa[i][2])); i += 1; continue
        if sb[j][1] not in ha:
            dur = (sb[j + 1][0] if j + 1 < len(sb) else sb[j][0]) - sb[j][0]
            if dur > LAG: part = ('B', j); break
            extra.append(('B', sb[j][0], dur, sb[j][2])); j += 1; continue
        part = ('order', i); break
    n = min(i, j)
    if part is None:
        out.append(f'PASS the logic states from the deployment agree: {len(sa)} / {len(sb)} distinct states, the same ones in the '
                   f'same order to frame {sa[min(i, len(sa)) - 1][0]} / {sb[min(j, len(sb)) - 1][0]} after the deployment'
                   + (f' ({len(sa) - i} / {len(sb) - j} more after, cut off)' if i < len(sa) or j < len(sb) else '')
                   + (f'; {len(extra)} state(s) one run showed at a frame\'s end for at most {LAG} frames (timing: '
                      + '; '.join(f'{r} frame {f}' for r, f, _, _ in extra[:6]) + ')' if extra else ''))
        if lag: out.append(f'  frame offsets B - A of the common states: min {min(lag)}, max {max(lag)}')
    else:
        r, k = part
        s = sa if r != 'B' else sb
        out.append(f'FAIL the logic states part: {r} state {k} at frame {s[k][0]} after the deployment'
                   + (' (the order differs)' if r == 'order' else ' (a state the other run never passes, lasting)'))
        if sa[min(i, len(sa) - 1)][2] and sb[min(j, len(sb) - 1)][2]:
            la, lb = sa[min(i, len(sa) - 1)][2], sb[min(j, len(sb) - 1)][2]
            out.append('  differing bytes: ' + ', '.join(where(x) for x in range(len(la)) if la[x] != lb[x])[:400])
        bad += 1
    print('\n'.join(out))
    open(os.path.join(a.out or a.b, 'compare.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    return 1 if bad else 0


def where(i):
    p = 0
    for la, ln in LOGIC:
        if i < p + ln: return f'{la + i - p:08X}'
        p += ln
    return str(i)


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('image'); r.add_argument('out')
    r.add_argument('--bram', required=True); r.add_argument('--file', required=True)
    r.add_argument('--bprep'); r.add_argument('--hold-start', action='store_true')
    r.add_argument('--fresh-battle', action='store_true')
    r.add_argument("--after", type=int, default=3000); r.add_argument("--frames", type=int, default=20000)
    r.add_argument('--cart', default='none', choices=('none', '4mb'))
    c = sub.add_parser('compare')
    c.add_argument('a'); c.add_argument('b'); c.add_argument('--out')
    a = ap.parse_args()
    if a.cmd == 'run':
        os.makedirs(a.out, exist_ok=True)
        return run(a)
    return compare(a)


if __name__ == '__main__':
    sys.exit(main())
