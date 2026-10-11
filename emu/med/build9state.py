"""state2 (HQ) with the build-9 data file (cartridge code) poked in."""
import struct
from medrun import raw_state, poke
U = '/root/.claude/uploads/44555794-dd55-5421-bd23-1280366313c5/'
def state2_build9(df_path='/home/claude/sf3/patches/sf3x/out/BIBLIOGR.TXT', src=U + '104c1785-GS-9203_V1.001.state2'):
    from medstate import load, swap16
    raw = raw_state(src)
    st = load(src)
    lo = swap16(st['CART_EXTRAM']['LO'])
    new = bytearray(open(df_path, 'rb').read())
    old = lo[0x31000:0x31000 + 0x40]
    new[0x20:0x28] = old[0x20:0x28]           # keep the disc's build options (test roster)
    meta = struct.unpack('>I', new[0x0C:0x10])[0]
    return poke(raw, {0x02431000: bytes(new), 0x060367EC: struct.pack('>I', 0x02431000 + meta)})
