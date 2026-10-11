from sf3xenv import *
from collections import defaultdict
def traced(state, fn, args, setup, stubs, max_steps=8_000_000):
    c = sf3x_state(state)
    c.stubs.update(stubs)
    setup(c)
    reads = defaultdict(set); cur = {'pc': 0}
    c.exec_hook = lambda pc: cur.__setitem__('pc', pc)
    def rh(a, n, v):
        if 0x060F0000 <= a < 0x06100000: return
        reads[cur['pc']].add(a)
    c.read_hook = rh; c.max_steps = max_steps
    try: r = c.call(fn, *args)
    except StopEmu as e: r = None; print('  stop:', e)
    return c, reads, r
def compare(ra, rb, ignore):
    out = []
    for pc in sorted(set(ra) | set(rb)):
        a = {x for x in ra.get(pc, ()) if not any(l <= x < h for l, h in ignore)}
        b = {x for x in rb.get(pc, ()) if not any(l <= x < h for l, h in ignore)}
        if a != b: out.append((pc, sorted(a - b)[:6], sorted(b - a)[:6]))
    return out
def make_ext(c, src, dst=61, face=None):
    a = c.call(0x0602A084, src); b = c.call(0x0602A084, dst)
    c.write_bytes(b, c.read_bytes(a, 0xB0)); c.write_bytes(b, b'Masked Mage\0')
    gs = c.rl(0x0602A054); c.call(0x0602A678, dst * 4, c.rb(gs + 0x102))
    if face is not None:
        meta = c.rl(0x060367EC) + (dst - 60) * 0x20; c.wb(meta + 3, face)
    return a, b
