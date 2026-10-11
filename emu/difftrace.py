from harness import *
from collections import defaultdict

def run_trace(state, fn, args, setup=None, stubs=None, max_steps=5_000_000):
    c = load_state(state)
    install_getchar(c)
    c.stubs.update(COMMON_STUBS)
    if stubs: c.stubs.update(stubs)
    if setup: setup(c)
    reads = defaultdict(set)
    cur = {'pc': 0}
    def eh(pc): cur['pc'] = pc
    def rh(a, n, v):
        if 0x060F0000 <= a < 0x06100000: return          # stack/X001 area
        reads[cur['pc']].add(a)
    c.exec_hook = eh; c.read_hook = rh
    c.max_steps = max_steps
    try:
        r = c.call(fn, *args)
    except StopEmu as e:
        r = None; print('  stop:', e)
    return c, reads, r

def diff(ra, rb, ignore=()):
    out = []
    for pc in sorted(set(ra) | set(rb)):
        a = ra.get(pc, set()); b = rb.get(pc, set())
        a2 = {x for x in a if not any(lo <= x < hi for lo, hi in ignore)}
        b2 = {x for x in b if not any(lo <= x < hi for lo, hi in ignore)}
        if a2 != b2:
            out.append((pc, sorted(a2 - b2)[:6], sorted(b2 - a2)[:6]))
    return out
