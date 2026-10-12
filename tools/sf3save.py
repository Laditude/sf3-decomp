"""Read Shining Force III Scenario 3 saves from a backup-RAM image (Beetle .bkr/.srm, 32 KB).

    python -I sf3save.py SAVE.bkr [--out DIR]

Lists the save files; for SFORCE33_* (S3) decodes SF3X's compressed format ('SF3Z', zero-run-length,
patches/sf3x/src/zrle.h) or takes a plain save as is, and prints the main save's length plus, with
--out, writes <name>.main.bin (the game's 0x5F18-byte save) and <name>.ext.bin (SF3X's persistent
block, 32 KB) for comparison with memory. Library: decode(data) -> (main, ext or None).
"""
import os, sys, struct, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from bram import files

MAGIC = 0x5346335A          # 'SF3Z'


def zrle_decode(src, n_out):
    out = bytearray(); i = 0
    while i < len(src) and len(out) < n_out:
        t = src[i]; i += 1
        if t & 0x80: out += bytes((t & 0x7F) + 2)
        else: out += src[i:i + t + 1]; i += t + 1
    return bytes(out)


def decode(data):
    if len(data) >= 0x18 and struct.unpack_from('>I', data, 0)[0] == MAGIC:
        main_len, ext_len, n = struct.unpack_from('>III', data, 8)
        raw = zrle_decode(data[0x18:0x18 + n], main_len + ext_len)
        return raw[:main_len], raw[main_len:main_len + ext_len]
    return data, None


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('bkr'); ap.add_argument('--out')
    a = ap.parse_args()
    for f in files(open(a.bkr, 'rb').read()):
        print(f['name'], f['comment'].decode('latin1').strip(), 'size', hex(f['size']))
        if not f['name'].startswith('SFORCE33'): continue
        main_, ext = decode(f['data'])
        print('  main', hex(len(main_)), 'ext', hex(len(ext)) if ext else '-', 'tag', main_[8:12].hex())
        if a.out:
            os.makedirs(a.out, exist_ok=True)
            open(os.path.join(a.out, f['name'] + '.main.bin'), 'wb').write(main_)
            if ext: open(os.path.join(a.out, f['name'] + '.ext.bin'), 'wb').write(ext)


if __name__ == '__main__':
    main()
