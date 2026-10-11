"""Convert a Beetle Saturn (RetroArch) state into a Mednafen 1.29 save state slot (gzip MDFNSVST).
Fixes: version field, CDB variable names that Beetle saves under '(vs).'"""
import gzip, struct, sys
def sections(s):
    p = 32
    while p < len(s):
        name = s[p:p + 32].split(b'\0')[0]; ln = struct.unpack('<I', s[p + 32:p + 36])[0]
        yield name, s[p:p + 32], s[p + 36:p + 36 + ln]; p += 36 + ln
def variables(d):
    q = 0
    while q < len(d):
        n = d[q]; vn = d[q + 1:q + 1 + n]; sz = struct.unpack('<I', d[q + 1 + n:q + 5 + n])[0]
        yield vn, d[q + 5 + n:q + 5 + n + sz]; q += 5 + n + sz
def convert(src):
    u = open(src, 'rb').read()
    s = u[16:16 + struct.unpack('<I', u[12:16])[0]] if u[:7] == b'RASTATE' else u
    out = bytearray(s[:32]); out[16:20] = struct.pack('<I', 0x00102900)
    for name, raw, d in sections(s):
        if name == b'CDB':
            nd = bytearray()
            for vn, v in variables(d):
                if vn == b'(vs).fad_be': vn = b'(*FileInfo).fad_be' if len(v) == 1024 else b'(RootDirInfo).fad_be'
                if vn == b'(vs).size_be': vn = b'(*FileInfo).size_be' if len(v) == 1024 else b'(RootDirInfo).size_be'
                nd += bytes([len(vn)]) + vn + struct.pack('<I', len(v)) + v
            d = bytes(nd)
        out += raw + struct.pack('<I', len(d)) + d
    struct.pack_into('<I', out, 20, len(out))
    return bytes(out)
if __name__ == '__main__':
    open(sys.argv[2], 'wb').write(gzip.compress(convert(sys.argv[1])))
