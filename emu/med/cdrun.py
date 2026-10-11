import sys, time, struct
from medrun import *
from disc import Disc
U = '/root/.claude/uploads/44555794-dd55-5421-bd23-1280366313c5/'
BIN = open('/home/claude/sf3/emu/med/cdtest/cdtest.bin', 'rb').read()
def be(*w): return b''.join(struct.pack('>I', x & 0xFFFFFFFF) for x in w)
def run(mode, reqs, tag, secs=12, raw=None):
    raw = raw or raw_state(U + '104c1785-GS-9203_V1.001.state2')
    cfg = be(mode, len(reqs), *[x for r in reqs for x in r])
    raw = poke(raw, {0x02780000: BIN, 0x02790000: b'\0' * 0x100, 0x02790800: cfg, 0x060FFFCC: be(0x02780000)})
    put_state(raw); time.sleep(secs)
    s = save(f'/tmp/claude-0/samp/cd_{tag}.gz')
    shot(f'/tmp/claude-0/cd_{tag}.png')
    d = Disc(); res = [s.rl(0x02790000 + 4 * i) if False else None for i in range(0)]
    import medstate
    st = medstate.load(f'/tmp/claude-0/samp/cd_{tag}.gz')
    hi = medstate.swap16(st['CART_EXTRAM']['HI'])
    R = lambda i: struct.unpack('>I', hi[0x190000 + 4 * i:0x190000 + 4 * i + 4])[0]
    print(tag, 'status', hex(R(0)), 'done', R(1))
    for i, (f, off, size) in enumerate(reqs):
        name = {0xC4: 'ENEMYS.CHP', 0xC5: 'ENEMYS2.CHP', 0xC3: 'ENEMY.CHP'}[f]
        sm = 0
        for b in d.read(name, off, size): sm = (sm * 31 + b) & 0xFFFFFFFF
        ok = sm == R(7 + 4 * i)
        print(f'  {i}: file {f:X} off {off:#x} handle-before {R(4+4*i):#x} waited {R(5+4*i)} mark {R(6+4*i):#x} data {"OK" if ok else "BAD"}')
    q = [[s.rl(0x06024400 + 32 * k + 4 * j) for j in (0, 2, 3, 6)] for k in range(16)]
    print('  queue busy:', [(k, hex(e[0]), hex(e[1])) for k, e in enumerate(q) if e[3]])
SEQ = [(0xC4, 0x64000, 0x3bb0), (0xC4, 0x30800, 0x30c0), (0xC4, 0x30800, 0x30c0), (0xC4, 0x1E2000, 0x3680)]
if __name__ == '__main__':
    which = sys.argv[1]
    if which == 'A': run(0, SEQ, 'A')
    if which == 'B': run(1, SEQ, 'B')
    if which == 'C9':        # the build-9 cartridge's own cd_load_sync, in the HQ state with the build-9 data file
        from build9state import state2_build9
        a = [int(l.split()[0], 16) for l in open('/home/claude/sf3/patches/sf3x/bin/cart_symbols.txt') if l.split()[2] == '_cd_load_sync'][0]
        import random; random.seed(11)
        reqs = SEQ + [(random.choice([0xC4, 0xC5, 0xC3]), random.randrange(0, 0xF0000, 0x800), random.choice([0x20, 0x800, 0x30c0, 0x5000])) for k in range(16)]
        run(a, reqs, 'C9', secs=20, raw=state2_build9())
    if which in ('S0', 'S1'):
        import random; random.seed(7)
        reqs = []
        for k in range(30):
            f = random.choice([0xC4, 0xC4, 0xC5, 0xC3])
            size = random.choice([0x20, 0x7ff, 0x800, 0x801, 0x30c0, 0x3680, 0x4ae0, 0x5000])
            off = random.randrange(0, 0x2E0000 if f != 0xC3 else 0x100000, 0x800)
            reqs.append((f, off, size))
        run(int(which[1]), reqs, which, secs=25)
