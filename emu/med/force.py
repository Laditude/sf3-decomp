"""Change the force in a state with the game's own X002 functions (run in the Python SH-2 emulator)."""
import gzip, struct
from prof import machine
from medstate import load, swap16
from medrun import poke
def set_force(raw, bench=(), activate=()):
    tmp = '/tmp/claude-0/samp/_force.gz'; open(tmp, 'wb').write(gzip.compress(raw, 1))
    c, s = machine(tmp); c.r[15] = 0x060FF000
    regions = {r.base: bytes(r.b) for r in c.regions if r.base in (0x06000000, 0x00200000, 0x02400000, 0x02600000)}
    for i in bench: c.call(0x0602A12C, i)
    for i in activate: c.call(0x0602A120, i)
    writes = {}
    for r in c.regions:
        if r.base not in regions: continue
        old = regions[r.base]; new = bytes(r.b); i = 0
        while i < len(new):
            if new[i] != old[i]:
                j = i
                while j < len(new) and new[j] != old[j]: j += 1
                writes[r.base + i] = new[i:j]; i = j
            else: i += 1
    return poke(raw, writes), writes
