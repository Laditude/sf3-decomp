import struct, sys
def files(img, bs=64):
    out = []
    for b in range(2, len(img)//bs):
        blk = img[b*bs:(b+1)*bs]
        if struct.unpack('>I', blk[:4])[0] != 0x80000000: continue
        name = blk[4:15].rstrip(b'\0').decode('latin1'); lang = blk[15]
        comment = blk[16:26]; date = struct.unpack('>I', blk[26:30])[0]; size = struct.unpack('>I', blk[30:34])[0]
        # block list then data, spanning continuation blocks
        stream = bytearray(blk[34:]); blocks = [b]; lst = []; pos = 0; nxt = None
        # read list of 2-byte block numbers until 0
        def take(n):
            nonlocal stream
            while len(stream) < n:
                bn = lst[len(blocks)-1] if len(blocks)-1 < len(lst) else None
                if bn is None: raise ValueError('ran out')
                blocks.append(bn); stream += img[bn*bs+4:(bn+1)*bs]
            r = bytes(stream[:n]); del stream[:n]; return r
        while True:
            v = struct.unpack('>H', take(2))[0]
            if v == 0: break
            lst.append(v)
        data = take(size)
        out.append(dict(name=name, lang=lang, comment=comment, date=date, size=size, blocks=[b]+lst, data=data))
    return out
if __name__ == '__main__':
    img = open(sys.argv[1], 'rb').read()
    for f in files(img):
        print(f['name'], f['lang'], f['comment'], hex(f['size']), len(f['blocks']))
        open(sys.argv[2] + '/' + f['name'] + '.bin', 'wb').write(f['data'])
