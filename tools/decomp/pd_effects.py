"""The PD Standalone's EFFECT.BIN: the Premium Disc's 72 spell and special effect blocks, in our engine's addresses
(docs/PD_STANDALONE.md 9.7 step 1, 22 Nov 2026).

The PD's blocks are the same 32 KB effect blocks as S3's (loaded to 0x06048D00 by X014's `x014_effect_load`, three jump
stubs at the start, the effect library, the effect's own code): 60 of the first 69 are S3's code with only the library
addresses and one file id different, the other 9 (2, 10, 27, 33, 44, 56, 60, 63, 65) have changed code of the PD's own,
and 69-71 are PD-only (69 is its Thanatos, which the Standalone doesn't use: difference 36; 70 and 71 are the spells 74
and 77). A block calls the engine at fixed addresses, so the PD's file can't run on our engine as it is. Only two
kinds of word differ from "the same block in our engine's layout", and both are found by value, not by position:

  1ST    every word that is an address in 1ST's range (0x06004000-0x0602A000: functions, variables, the work area) is the
         PD's 1ST address: 1ST is S3's code shifted by 44 and 48 bytes from two places on (data/pd_standalone/
         bases.json's 1ST.BIN segments, the same alignment that makes the PD-made 1ST). The blocks name no address of
         the other engine modules but X014's exports and X013's, which are at the same place on both discs. Block
         addresses (0x06048D00 up, the effect's own functions and variables) stay the PD's: the block is its own
         layout, nothing outside names them but the three stubs.
  files  the library's two loads of MGCIRCLE.BIN name the file by its id (PD 0x160, S3's 0x19C in our directory order,
         which the image keeps: `order_root_pd`).

The result is the PD's blocks, byte for byte, but for those words, in the PD's own layout (even the 60 blocks whose
code is S3's differ from S3's in the effect's own variables, which the PD's link put 16 bytes lower, and in two library
words: the effect C of decomp/s3/effect, built over S3's blocks, doesn't apply to them: a switch that rebuilds an effect
block isn't built for the PD Standalone, banks_build.py extra_files says so).

    python -I tools/decomp/pd_effects.py make OUT_FILE     the player's PD disc -> EFFECT.BIN (72 blocks)
    python -I tools/decomp/pd_effects.py verify            development: the 69 against S3's blocks (Work/S3/EFFECT.BIN)
"""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import pd_base

BLOCK = 0x8000
BASE = 0x06048D00
LO, HI = 0x06004000, 0x0602A000                     # 1ST's file and work area (pd_base.addrs)
FILE_IDS = ('MGCIRCLE.BIN',)                        # the files the blocks load by id (a literal word)


def first_map():
    """PD 1ST address -> S3-layout address: the 1ST recipe's segments [S3 offset, PD offset, length]; past the file's end
    (the work area) the last segment's shift"""
    r = json.load(open(pd_base.RECIPES))['1ST.BIN']
    b = r['base']
    segs = sorted((p, a, n) for a, p, n in r['segments'])
    def f(x):
        off = x - b
        for p, a, n in segs:
            if p <= off < p + n: return b + a + (off - p)
        p, a, n = segs[-1]
        return b + a + (off - p) if off >= p + n else None
    return f


def file_id_map():
    """{PD id: S3's id} of FILE_IDS: the names on the two discs (data/pd_standalone/s3_files.json for ours)"""
    t = json.load(open(pd_base.S3_FILES))
    s3id = {n: t['first_id'] + k for k, n in enumerate(t['names'])}
    _, fp = pd_base.disc('PD')
    return {fp[n]['dirindex']: s3id[n] for n in FILE_IDS}


def relocate(pd):
    """the PD's EFFECT.BIN with the 1ST addresses and the file ids re-pointed; also their counts"""
    f, ids = first_map(), file_id_map()
    out = bytearray(pd)
    n1 = nf = 0
    tg = set()                                   # the pool words: targets of a pc-relative mov.l (per block)
    for k in range(0, len(out) - 1, 2):
        w = struct.unpack_from('>H', out, k)[0]
        if w >> 12 == 0xD: tg.add(((k + 4) & ~3) + 4 * (w & 0xFF) + 0)
        # (a block's opcode scan is by whole file: 0x8000 is a multiple of 4, so a block's pool offsets stay inside it)
    for k in range(0, len(out) - 3, 4):
        v = struct.unpack_from('>I', out, k)[0]
        if LO <= v < HI and (k in tg or v & 3 == 0):     # a pool word, or a pointer in a table (an odd value is data)
            m = f(v)
            if m is None: sys.exit(f'+{k:#x}: the 1ST address {v:#010x} has no counterpart in S3\'s 1ST')
            struct.pack_into('>I', out, k, m); n1 += 1
        elif v in ids:
            struct.pack_into('>I', out, k, ids[v]); nf += 1
    return bytes(out), n1, nf


def make(out_file):
    isop, fp = pd_base.disc('PD')
    pd = pd_base.read(isop, fp['EFFECT.BIN'])
    if len(pd) % BLOCK: sys.exit('the PD EFFECT.BIN is not a whole number of 32 KB blocks')
    out, n1, nf = relocate(pd)
    os.makedirs(os.path.dirname(os.path.abspath(out_file)), exist_ok=True)
    open(out_file, 'wb').write(out)
    print(f'EFFECT.BIN: {len(out) // BLOCK} blocks, {n1} 1ST addresses and {nf} file ids re-pointed -> {out_file}')
    return out


def verify():
    """development: each of the 69 against S3's block: the words that differ outside the block's own addresses"""
    s = open(os.path.join(pd_base.WORK, 'S3', 'EFFECT.BIN'), 'rb').read()
    isop, fp = pd_base.disc('PD')
    out, n1, nf = relocate(pd_base.read(isop, fp['EFFECT.BIN']))
    inb = lambda v: BASE <= v < BASE + 0x9000
    for i in range(69):
        a, b = s[i * BLOCK:(i + 1) * BLOCK], out[i * BLOCK:(i + 1) * BLOCK]
        other = [k for k in range(0, BLOCK, 4)
                 if a[k:k + 4] != b[k:k + 4] and not (inb(struct.unpack_from('>I', a, k)[0]) and inb(struct.unpack_from('>I', b, k)[0]))]
        print(i, len(other), 'words differ' + (' (changed code)' if len(other) > 300 else ''))


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cmd', choices=('make', 'verify')); ap.add_argument('out', nargs='?')
    a = ap.parse_args()
    if a.cmd == 'make':
        if not a.out: sys.exit('make OUT_FILE')
        make(a.out)
    else:
        verify()
