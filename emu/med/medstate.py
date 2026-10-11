"""Read a Mednafen (gzip) or Beetle state: sections, CPU registers, memory."""
import gzip, struct
def load(path):
    d = open(path, 'rb').read()
    if d[:2] == b'\x1f\x8b': d = gzip.decompress(d)
    if d[:7] == b'RASTATE': d = d[16:16 + struct.unpack('<I', d[12:16])[0]]
    p = 32; prev = struct.unpack('<I', d[24:28])[0] * struct.unpack('<I', d[28:32])[0] * 3
    p += prev
    secs = {}
    while p + 36 <= len(d):
        name = d[p:p + 32].split(b'\0')[0].decode('latin1'); ln = struct.unpack('<I', d[p + 32:p + 36])[0]
        body = d[p + 36:p + 36 + ln]; p += 36 + ln
        v = {}; q = 0
        while q < len(body):
            nl = body[q]; vn = body[q + 1:q + 1 + nl].decode('latin1'); vs = struct.unpack('<I', body[q + 1 + nl:q + 5 + nl])[0]
            v[vn] = body[q + 5 + nl:q + 5 + nl + vs]; q += 5 + nl + vs
        secs[name] = v
    return secs
def swap16(b):
    a = bytearray(b); a[0::2], a[1::2] = b[1::2], b[0::2]; return bytes(a)
class State:
    def __init__(self, path):
        self.s = load(path)
        self.h = swap16(self.s['MAIN']['WorkRAMH']); self.l = swap16(self.s['MAIN']['WorkRAML'])
    def cpu(self, which='SH2-M'):
        c = self.s[which]
        r = list(struct.unpack('<16I', c['R'][:64])); pc = struct.unpack('<I', c['PC'])[0]
        ctrl = struct.unpack('<3I', c['CtrlRegs']); sysr = struct.unpack('<3I', c['SysRegs'])
        return r, pc, ctrl, sysr
    def rl(self, a):
        a &= 0x0FFFFFFF
        if 0x06000000 <= a < 0x06100000: o = a - 0x06000000; return struct.unpack('>I', self.h[o:o + 4])[0]
        if 0x00200000 <= a < 0x00300000: o = a - 0x00200000; return struct.unpack('>I', self.l[o:o + 4])[0]
        raise ValueError(hex(a))
