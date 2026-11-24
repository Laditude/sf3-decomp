"""emu/funcdiff.py on a relinked module (tools/decomp/relink_modules.py, 11 Nov 2026): the original's function is
called at its own address, the relinked one at the address the relink gave it (the module's map); everything else is
funcdiff's (arguments, captures, comparison: calls out of the module and writes outside it, so the calls between the
module's own functions, which go elsewhere in each, aren't compared, as funcdiff never compares them).

    python -I emu/relink_funcdiff.py RELINKED_DIR MODULE STATE ORIGINAL.BIN RELINKED.BIN BASE [funcdiff options]

--only takes the original's addresses (as the captures name them). funcdiff picks the functions whose bytes differ
between the two files: in a relinked module that is nearly every one, so give --only.
The relinked run's outcome is read at the original's layout (at_old_layout()): a word it writes, its r0 and the
arguments of its calls out that equal a moved function's new start count as that function's old start (X007
0x06056138 stores its callback 0x06056070, relinked at 0x06055DA4, in an object: the same function), and one equal
to an old start that is no new start is marked so that it differs. Only such exact values; nothing else.
Before each relinked run the state's RAM is given the relinked layout (relocated()): words outside the module's file
and outside code naming one of its moved functions' old start hold the new one, as relink_norm.install() does under a
running game (X014 0x0608D4F4's captured call at frame 5802 copies a task entry the original registered earlier).

1ST's file loads (11 Nov 2026): give --stack-fill (0000). sh2emu has no CD block, so a GFS command's reply is never
written and the caller reads its reply buffer, a stack leftover, as the answer: s1st_load_cb 0x06012238 -> the GFS
seek 0x06019CD0 -> fs_stream_seek 0x0601DE64 -> fs_stream_avail -> fs_cdq_step_k2 0x0601F1BC -> CD command 0x51
(0x0601B354, the partition's sector count). The relinked seek pushes one register more (it compiles otherwise), so
its frames sit 4 bytes lower and the leftover read was 3 where the packed build's C read 0 (the original, too, went on
as with none held): the relinked run then asked the CD to drop those sectors and waited for an answer that never
comes (the step limit on the 12 captured calls the original returned from). With the stack filled alike: 12 of
st_town's 13 captured calls the same, the 13th (frame 2301) waiting in the same CD loop in both (its counter
0x06022696 apart at the limit); with FFFF all 13 wait in both.
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import funcdiff


def main():
    folder, name = sys.argv[1], sys.argv[2].upper()
    entry = next(m for m in json.load(open(os.path.join(folder, 'manifest.json'))) if m['module'] == name)
    new = {o: a for o, a, _ in entry['map']}
    hyb_path = sys.argv[5]
    hyb = open(hyb_path, 'rb').read()
    run = funcdiff.Runner.run
    # the relinked run's outcome read at the original's layout: a value equal to a moved function's NEW start (a
    # callback stored, a task handed to 1ST, a function returned) as its old start, one equal to an OLD start that is
    # no new start marked (top bit flipped), so a pointer to another function, or a stale one, still differs. Words in
    # the writes (4-aligned, all four bytes written), r0 and the arguments of calls out; nothing else
    back = {a: o for o, a, _ in entry['map'] if o != a}
    stale = {o for o, a, _ in entry['map'] if o != a} - back.keys()
    fix = lambda v: back.get(v, v ^ 0x80000000 if v in stale else v) if isinstance(v, int) else v

    def at_old_layout(res):
        r0, (mem, io), calls = res
        if r0[0] == 'ret': r0 = ('ret', fix(r0[1]))
        mem = dict(mem)
        for a in [a for a in mem if a % 4 == 0]:
            b = [mem.get(a + k) for k in range(4)]
            if any(not isinstance(x, int) for x in b): continue
            v = int.from_bytes(bytes(b), 'big')
            w = fix(v)
            if w != v:
                for k in range(4): mem[a + k] = (w >> (24 - 8 * k)) & 0xFF
        calls = [(back.get(t, t) if isinstance(t, int) else t, tuple(fix(v) for v in args)) for t, args in calls]
        return r0, (mem, io), calls

    # the state's RAM as the relinked module would have left it: a word naming one of its moved functions' old start
    # (a task in 1ST's list, a load callback, an object's callback, registered by the original before the captured
    # frame) holds the new start, as relink_norm.install() moves them; outside the module's file and outside code
    # (1ST's, the scene area, the other modules' code regions: a literal there can equal a start by chance)
    import struct, relink_norm
    skip = list(relink_norm.FIXED_CODE) + [(m['lo'], m['hi']) for m in json.load(open(os.path.join(folder, 'manifest.json')))
                                           if m.get('relinked') and m['module'] != name]
    # RELINK_FD_KEEP_STACK=1 (24 Nov 2026): the master stack's words stay as captured. A caller's local data can equal a
    # moved function's start by chance: X014 0x0608D940's points share a depth word 0x06094108 (16-byte records at
    # 0x060FF788..) and 0x0609155C's 0x06096C9C, a start of X014's each; moved, the divisor written to DIVU differed
    if os.environ.get('RELINK_FD_KEEP_STACK') == '1': skip.append((0x060F0000, 0x06100000))
    fwd = {o: a for o, a, _ in entry['map'] if o != a}
    lo, end = entry['base'], entry['base'] + entry['size']
    restore = funcdiff.Runner.restore

    def relocated(self):
        restore(self)
        if not getattr(self, 'relinked_run', False): return
        if getattr(self, '_relink_fixes', None) is None:      # once per state (a Runner per state)
            fixes = []
            for ri, r in enumerate(self.c.regions):
                if r.base not in (0x06000000, 0x00200000): continue
                b = bytes(r.b)
                for k, w in enumerate(struct.unpack('>%dI' % (len(b) // 4), b[:len(b) // 4 * 4])):
                    at = r.base + 4 * k
                    if w in fwd and not lo <= at < end and not any(s <= at < e for s, e in skip):
                        fixes.append((ri, 4 * k, struct.pack('>I', fwd[w])))
            self._relink_fixes = fixes
        for ri, off, v in self._relink_fixes: self.c.regions[ri].b[off:off + 4] = v
    funcdiff.Runner.restore = relocated

    def run_relinked(self, module, fn, args, steps=None):
        if module == hyb:                              # the relinked file: its function where the relink put it
            self.relinked_run = True
            # funcdiff's stubs (1ST's frame wait, loader, sound command...) sit at the original's addresses: in a
            # relinked 1ST they are where the relink put those functions (a call recorded at the old address above)
            saved = self.c.stubs
            self.c.stubs = {fwd.get(k, k): v for k, v in saved.items()}
            # (24 Nov 2026) an argument naming one of the module's moved functions (a callback the original caller passed,
            # as the capture recorded it: X014 0x0608DEFC is handed 0x0608E950 and stores it) is that function's new
            # start, as the relinked caller passes it (and as relocated() moves RAM words); at_old_layout maps it back
            args = tuple(fwd.get(v, v) if isinstance(v, int) else v for v in args) if isinstance(args, (tuple, list)) else args
            try:
                return at_old_layout(run(self, module, new.get(fn, fn), args, steps))
            finally:
                self.relinked_run = False
                self.c.stubs = saved
        return run(self, module, fn, args, steps)
    funcdiff.Runner.run = run_relinked

    class Starts(funcdiff.Module):                     # the export table differs too (its words): a start at the base
        def find_functions(self, extra=()):            # so that funcdiff's changed-function list has a function for it
            f = super().find_functions(extra)
            f.setdefault(self.base, dict(code=set(), lits={}, calls=[]))
            return f
    funcdiff.Module = Starts
    sys.argv = [os.path.join(HERE, 'funcdiff.py')] + sys.argv[3:]
    funcdiff.main()


if __name__ == '__main__':
    main()
