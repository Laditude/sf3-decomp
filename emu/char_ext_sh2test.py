"""Extended characters phase 1 in the SH-2 interpreter (cex2, 9 Dec 2026; decomp/include/char_ext.h, OPT_EXTENDED_CHARS; docs/EXTENDED_CHARACTERS.md 4.1):
the engine's own X002 C (x002_record, x002_record_save, x002_record_load: x002.c compiled with the modules' flags, those three functions linked
at their own addresses) and the REAL cartridge code block (_CART.BIN built by tools/decomp/cart_build.py with the switch on), run in
tools/sh2emu.py with the 4 MB cartridge mapped (the interpreter folds the cache-through mirror 0x22400000 onto it), the cartridge's ID byte,
work RAM-H and stubs for the game's debug-print calls.

    python -I emu/char_ext_sh2test.py [--out DIR]

All records and values are SYNTHETIC (a test's own bytes, never the disc's). Checks, for each step 1-4 (80 / 100 / 120 / 126 characters):
 1. x002_record(id): 0-59 the original array (0x06033BE0 + 0xB0 id), 61 to the step's count the cartridge's cache-through addresses
    0x227DC000 + 64 + (id - 61) 0xB0, 60 and (count + 1) .. 126 the original's fall-through (0x06030400), 127 the scratch record
    (0x06030EF0), monsters 0x80-0xBB 0x0602BAA0 + 0xB0 id;
 2. write / read: x002_record_load writes unit 127's copy into id 61, the step's last id and the neighbours stay untouched, x002_record_save
    copies it back byte for byte;
 3. the code block: cart_chx_clear (table entry 8) zeroes records, nibbles and points (all of 0x227DC040-0x227DE0A0, 17,760 bytes), writes the
    header (magic, version and count, step, offsets), and leaves the data part after +17,824 alone; cart_chx_init (entry 7) keeps the state
    when the header is this build's, clears it when it is not (a power-on pattern);
 4. no cartridge (ID byte 0xFF): x002_record(61 .. 126) is the fall-through and no access to the cartridge range is made.
Exit 0 when every check passes. Writes DIR/result.txt (default D:/SF3Sync/tmp/cex2_sh2test)."""
import os, sys, shutil, argparse, tempfile, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp')]
import hybrid
from sh2emu import SH2

CODE_AT = 0x06090000
CHX = 0x227DC000
ID_BYTE = 0x04FFFFFF
FALL = 0x06030400
STEPS = {1: 80, 2: 100, 3: 120, 4: 126}
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def build_x002(work, step):
    """x002.c with the step, the three record functions linked at their own addresses -> (bytes, {name: address})"""
    o, ld, elf, b = (os.path.join(work, n) for n in ('x.o', 'x.ld', 'x.elf', 'x.bin'))
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, f'-DOPT_EXTENDED_CHARS={step}', '-I', os.path.join(ROOT, 'decomp', 'include'),
                '-c', os.path.join(ROOT, 'decomp', 's3', 'x002.c'), '-o', o])
    secs = [(0x0602A3F8, 'x002_record'), (0x0602A46C, 'x002_record_save'), (0x0602A494, 'x002_record_load')]
    open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(
        [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()] + ['SECTIONS {']
        + [f'  .s{i} {"0x%08X" % CODE_AT if i == 0 else "ALIGN(4)"} : {{ *(.orig.0x{x:08X}) }}' for i, (x, _) in enumerate(secs)]
        + ['  /DISCARD/ : { *(.text*) *(.data*) *(.bss*) *(.rodata*) *(.comment) *(.note*) *(.eh_frame*) *(.orig.*) }', '}']) + '\n')
    # (the kept sections are named first, so the later /DISCARD/ pattern for .orig.* leaves them alone)
    hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, o])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', elf, b])
    syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in hybrid.run([hybrid.tool('nm'), elf]).splitlines()) if len(p) == 3}
    return open(b, 'rb').read(), syms


class World:
    def __init__(self, idbyte=0x5C):
        self.cpu = cpu = SH2()
        cpu.map(0x06000000, 0x200000)
        cpu.map(0x02400000, 0x400000)
        idr = cpu.map(0x04FFF000, 0x1000)
        idr.b[0xFFF] = idbyte
        cpu.r[15] = 0x06080000
        self.touch, self.dbg = [], []
        cpu.stubs[0x0601431C] = lambda c: self.dbg.append(('value', c.r[4]))      # 1ST's debug value / print (the fall-through's)
        cpu.stubs[0x060142E8] = lambda c: self.dbg.append(('print', c.r[4]))
        if idbyte != 0x5C:
            cpu.read_hook = cpu.write_hook = lambda ad, n, v: self.touch.append(ad) if 0x02400000 <= (ad & 0x1FFFFFFF) < 0x02800000 else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/tmp/cex2_sh2test')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    for step, count in STEPS.items():
        work = tempfile.mkdtemp(prefix=f's{step}_', dir=a.out)
        try:
            code, syms = build_x002(work, step)
            out = os.path.join(work, 'cart')
            src = f'import sys; sys.path.insert(0, {os.path.join(ROOT, "tools", "decomp")!r}); import cart_build; cart_build.build({out!r})'
            r = subprocess.run([sys.executable, '-I', '-c', src], env=dict(os.environ, HYBRID_EXTRA_CFLAGS=f'-DOPT_EXTENDED_CHARS={step}'),
                               capture_output=True, text=True)
            check(r.returncode == 0, f'step {step} ({count}): _CART.BIN builds with the switch on' + ('' if r.returncode == 0 else ': ' + (r.stdout + r.stderr)[-400:]))
            if r.returncode: continue
            cart = open(os.path.join(out, '_CART.BIN'), 'rb').read()
        finally:
            shutil.rmtree(work, ignore_errors=True)
        f = lambda n: syms['_' + n] if '_' + n in syms else syms[n]
        say(f'step {step}: x002 record functions {len(code)} bytes at {CODE_AT:#x}.. (x002_record {f("x002_record_save") - f("x002_record")} bytes; the original slot holds 116)')
        W = World()
        cpu = W.cpu
        base = CODE_AT
        cpu.write_bytes(base, code)
        rec = lambda i: cpu.call(f('x002_record'), i)
        # 1. addresses
        ok = all(rec(i) == 0x06033BE0 + 0xB0 * i for i in range(60))
        ok &= all(rec(i) == 0x0602BAA0 + 0xB0 * i for i in range(0x80, 0xBC))
        ok &= rec(127) == 0x06030EF0
        check(ok, f'step {step}: ids 0-59, the monsters 0x80-0xBB and 127 are the original addresses')
        ext = {i: rec(i) for i in range(61, count + 1)}
        want = {i: CHX + 64 + (i - 61) * 0xB0 for i in range(61, count + 1)}
        check(ext == want, f'step {step}: ids 61-{count} are 0x227DC040 + (id - 61) x 0xB0 (61 {ext[61]:#x}, {count} {ext[count]:#x}), cache-through')
        W.dbg.clear()
        past = {i: rec(i) for i in [60] + list(range(count + 1, 127))}
        check(all(v == FALL for v in past.values()) and len(W.dbg) == 2 * len(past), f'step {step}: 60' + (f' and {count + 1}-126' if count < 126 else '') + f' are the fall-through {FALL:#x} with its debug print ({len(past)} ids)')
        # 2. write / read
        pat = bytes((0x40 + k * 7) & 0xFF for k in range(0xB0))
        cpu.write_bytes(0x06030EF0, pat)
        end = cpu.call(f('x002_record_load'), count)
        check(cpu.read_bytes(want[count], 0xB0) == pat and end == want[count] + 0xB0, f'step {step}: x002_record_load({count}) writes unit 127\'s copy into the last record ({end:#x} the record\'s end)')
        check(cpu.read_bytes(want[count - 1], 0xB0) == bytes(0xB0), f'step {step}: the record before it is untouched')
        cpu.write_bytes(0x06030EF0, bytes(0xB0))
        cpu.call(f('x002_record_save'), count)
        check(cpu.read_bytes(0x06030EF0, 0xB0) == pat, f'step {step}: x002_record_save({count}) copies it back byte for byte')
        # 3. the code block
        cpu.write_bytes(0x22424000, cart)
        ent = lambda n: int.from_bytes(cart[64 + 4 * n:68 + 4 * n], 'big')
        junk = bytes((0xA5 ^ k) & 0xFF for k in range(0x14000))
        cpu.write_bytes(CHX, junk)
        cpu.call(ent(8))
        st = cpu.read_bytes(CHX, 0x14000)
        hdr = [int.from_bytes(st[4 * i:4 * i + 4], 'big') for i in range(7)]
        check(hdr == [0x43485231, (1 << 16) | count, step, 64, 64 + 66 * 0xB0, 64 + 66 * 0xB0 + 36, 17824],
              f'step {step}: cart_chx_clear writes the header ({", ".join(f"{h:#x}" for h in hdr)})')
        check(st[64:17824] == bytes(17824 - 64), f'step {step}: cart_chx_clear zeroes records, nibbles and points (+64 to +17,823)')
        check(st[17824:] == junk[17824:], f'step {step}: the data part (+17,824 to 80 KB) is left alone')
        st0 = bytearray(st)
        cpu.write_bytes(CHX + 64, bytes([0x77]) * 100)
        cpu.call(ent(7))
        check(cpu.read_bytes(CHX + 64, 100) == bytes([0x77]) * 100 and cpu.read_bytes(CHX, 64) == bytes(st0[:64]),
              f'step {step}: cart_chx_init keeps the state when the header is this build\'s')
        cpu.write_bytes(CHX, junk)
        cpu.call(ent(7))
        st = cpu.read_bytes(CHX, 0x14000)
        check(st[64:17824] == bytes(17824 - 64) and int.from_bytes(st[:4], 'big') == 0x43485231 and st[17824:] == junk[17824:],
              f'step {step}: cart_chx_init on a power-on pattern clears the state and writes the header')
        cpu.write_bytes(CHX + 4, (((1 << 16) | (count + 1)).to_bytes(4, 'big')))
        cpu.write_bytes(CHX + 64, bytes([0x77]) * 16)
        cpu.call(ent(7))
        check(cpu.read_bytes(CHX + 64, 16) == bytes(16), f'step {step}: cart_chx_init on another step\'s header (count {count + 1}) clears the state')
        # 4. no cartridge
        W2 = World(0xFF)
        c2 = W2.cpu
        c2.write_bytes(base, code)
        c2.rb(CHX); c2.wb(CHX, 0)
        check(len(W2.touch) == 2, 'positive control: the access hooks see a read and a write of the cartridge range')
        W2.touch.clear()
        got = {i: c2.call(f('x002_record'), i) for i in range(61, 127)}
        check(all(v == FALL for v in got.values()), f'step {step}: with no cartridge ids 61-126 are the fall-through')
        check(len(W2.touch) == 0, f'step {step}: and nothing of the cartridge is read or written ({len(W2.touch)} accesses; the ID byte is outside the range)')
    ok = all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
