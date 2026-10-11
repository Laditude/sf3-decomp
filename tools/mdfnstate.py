import struct, sys
def parse(path):
    d = open(path,'rb').read()
    assert d[:8] == b'RASTATE\x01'
    p = 8; chunks = {}
    while p + 8 <= len(d):
        tag = d[p:p+4]; ln = struct.unpack('<I', d[p+4:p+8])[0]
        chunks[tag] = d[p+8:p+8+ln]; p += 8 + ((ln+7)&~7)
    m = chunks[b'MEM ']
    assert m[:8] == b'MDFNSVST'
    p = 32; secs = {}
    while p + 36 <= len(m):
        name = m[p:p+32].rstrip(b'\0').decode('latin1'); ln = struct.unpack('<I', m[p+32:p+36])[0]
        body = m[p+36:p+36+ln]; p += 36 + ln
        vars_ = {}; q = 0
        while q < len(body):
            nl = body[q]; vn = body[q+1:q+1+nl].decode('latin1'); vs = struct.unpack('<I', body[q+1+nl:q+5+nl])[0]
            vars_[vn] = body[q+5+nl:q+5+nl+vs]; q += 5 + nl + vs
        secs[name] = vars_
    return chunks, secs
if __name__ == '__main__':
    c, s = parse(sys.argv[1])
    print({k: len(v) for k, v in c.items()})
    for n, v in s.items():
        big = [(k, len(x)) for k, x in v.items() if len(x) >= 0x1000]
        print(n, len(v), big)
