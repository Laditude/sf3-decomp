"""Load a RetroArch Beetle Saturn (or Mednafen) save state into tools/sh2emu.SH2.

    from beetle import load
    cpu, st = load(path)            # master SH-2 with work RAM, cartridge, VDP memory and registers

Maps (addresses as sh2emu sees them; it folds the 0x2xxxxxxx cache-through mirrors):
work RAM-H 0x06000000, work RAM-L 0x00200000, 4 MB RAM cartridge 0x02400000 (LO) + 0x02600000 (HI),
VDP1 VRAM 0x05C00000, VDP2 VRAM 0x05E00000, VDP2 CRAM 0x05F00000, the backup RAM 0x00180000 (its 32 KB on the odd
addresses, 0xFF on the even ones, as the Saturn wires the 8-bit chip; X032's backup library reads it, 30 Oct 2026).
"""
import os, sys, struct, gzip, zlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
from sh2emu import SH2


def rzip(d):
    """RetroArch's compressed state: "#RZIPv" 1 "#", u32 chunk size, u64 total, then {u32 size, zlib data}"""
    p, out = 20, bytearray()
    while p + 4 <= len(d):
        n = struct.unpack_from('<I', d, p)[0]; p += 4
        out += zlib.decompress(d[p:p + n]); p += n
    return bytes(out)


def sections(path):
    d = open(path, 'rb').read()
    if d[:2] == b'\x1f\x8b': d = gzip.decompress(d)
    if d[:8] == b'#RZIPv\x01#': d = rzip(d)
    if d[:7] == b'RASTATE':
        p = 8
        while p + 8 <= len(d):
            tag, ln = d[p:p + 4], struct.unpack('<I', d[p + 4:p + 8])[0]
            if tag == b'MEM ': d = d[p + 8:p + 8 + ln]; break
            p += 8 + ((ln + 7) & ~7)
    assert d[:8] == b'MDFNSVST', 'not a Mednafen/Beetle state'
    p, secs = 32, {}
    while p + 36 <= len(d):
        name = d[p:p + 32].rstrip(b'\0').decode('latin1'); ln = struct.unpack('<I', d[p + 32:p + 36])[0]
        body = d[p + 36:p + 36 + ln]; p += 36 + ln; v = {}; q = 0
        while q < len(body):
            nl = body[q]; vn = body[q + 1:q + 1 + nl].decode('latin1')
            vs = struct.unpack('<I', body[q + 1 + nl:q + 5 + nl])[0]
            v[vn] = body[q + 5 + nl:q + 5 + nl + vs]; q += 5 + nl + vs
        secs[name] = v
    return secs


def be16_words(raw):
    """Mednafen stores 16-bit RAM arrays in host (little-endian) order: swap to Saturn byte order."""
    a = bytearray(raw)
    a[0::2], a[1::2] = raw[1::2], raw[0::2]
    return bytes(a)


def load(path, cpu_name='SH2-M'):
    s = sections(path)
    c = SH2()
    m = s['MAIN']
    c.map(0x06000000, 0x100000, be16_words(m['WorkRAMH']))
    c.map(0x00200000, 0x100000, be16_words(m['WorkRAML']))
    cart = s.get('CART_EXTRAM')
    if cart:
        c.map(0x02400000, 0x200000, be16_words(cart['LO']))
        c.map(0x02600000, 0x200000, be16_words(cart['HI']))
    if 'BackupRAM' in m:
        bram = bytearray(b'\xff' * 0x10000); bram[1::2] = m['BackupRAM']
        c.map(0x00180000, 0x10000, bram)
    v1, v2 = s['VDP1'], s['VDP2']
    c.map(0x05C00000, 0x80000, be16_words(v1['VRAM']))
    c.map(0x05E00000, 0x80000, be16_words(v2['VRAM']))
    c.map(0x05F00000, 0x1000, be16_words(v2['CRAM']))
    cpu = s[cpu_name]
    regs = struct.unpack('<' + 'I' * (len(cpu['R']) // 4), cpu['R'])
    c.r[:16] = list(regs[:16])
    c.pc = struct.unpack('<I', cpu['PC'][:4])[0]
    if 'Pipe_ID' in cpu:                 # PC is the fetch address: the decode stage holds PC - 4
        if struct.unpack('<I', cpu['Pipe_ID'])[0] & 0xFFFF == c.rw(c.pc - 4): c.pc -= 4
    if 'CtrlRegs' in cpu: c.sr, c.gbr, c.vbr = struct.unpack('<3I', cpu['CtrlRegs'])
    if 'SysRegs' in cpu: c.mach, c.macl, c.pr = struct.unpack('<3I', cpu['SysRegs'])
    return c, s


if __name__ == '__main__':
    c, s = load(sys.argv[1])
    print('PC', hex(c.pc), 'regs', ' '.join(f'{x:08X}' for x in c.r))
    print('sections', sorted(s))
