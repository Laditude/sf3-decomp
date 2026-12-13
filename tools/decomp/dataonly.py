"""The data-only build (27 Nov 2026, SF3PC request 37): every step of the all-in-one Definitive build that produces data
(the directories, the file ids, the bank files, the Campaign select's block, the ported scene sets, the item rows and tables the
bank step writes into the engine modules ...) runs as in a normal build, and every step that COMPILES code (the SH-2
toolchain, Toolchain/sh-gcc-14.2.0, and the C sources) is replaced by a stand-in. For the PC, which supplies its own code,
the compiled code is thrown away anyway; a player's PC has no toolchain.

    SF3_DATA_ONLY=1             the stand-ins are on (banks_build.py, hybrid.py, campsel_build.py ... check on())
    SF3_LAYOUT=FILE.json        the layout record (below); data-only runs need one

A stand-in file is the file the compile started from (a module's or scene file's original bytes), or for an overlay that holds a
data block (the Campaign select, the Bestiary) zeros with the block where the recorded link map puts it. The code is NOT in it
and nothing of a data-only build may be run on a Saturn or in an emulator.

The LAYOUT RECORD is what the code's layout means for the data: the link maps of the engine modules (each function's
old and new address, the region the code fills, where it ends: the bank step puts the items' rows, S1's battle functions and
the stage lists in the free part), the layer's entry-point map (banks_map.h) and the overlays' symbols. They are addresses and
names of this project's own code, no game data. A normal build's folder gives one (`capture`); it holds for the same switches
and the same decomp/ (the record carries both: `check`):

    python -I tools/decomp/dataonly.py capture BANKS_DIR OUT.json --switches A,B --decomp SHA1     after a normal build
    python -I tools/decomp/dataonly.py show OUT.json
"""
import os, sys, json, gzip, re, shutil

ENV, LAYOUT = 'SF3_DATA_ONLY', 'SF3_LAYOUT'
FORMAT = 1
# the text files of a build's folder (BANKS) the stand-ins read: maps, manifests, the layer's headers (relative paths)
KEEP = re.compile(r'^(?:new_opt/relinked/[^/]+\.map|new_opt/relinked/manifest\.json|new_opt/modules_high/[^/]+\.map|'
                  r'new_opt/modules_high/manifest\.json|new_opt/modules_cart/[^/]+\.map|new_opt/modules_cart/manifest\.json|'
                  r'layer/(?:ALL/)?(?:banks_map\.h|layer\.map|layer\.txt)|'
                  r'campsel/campsel\.map|campsel/campsel\.txt|[^/]+/bestiary/bestiary\.map|[^/]+/bestiary/bestiary\.txt|'
                  r'bankfiles[^/]*/bestiary/bestiary\.map|bestiary_s3/bestiary\.map|bestiary_s3/bestiary\.txt|'
                  r'bankfiles[^/]*/bprep/bprep\.map|bprep_s3/bprep\.map|bankfiles[^/]*/emblem/emblem\.map|emblem_s3/emblem\.map)$')
# (9 Dec 2026, SF3PC's pin check: banks_build's bestiary_s3 (825aeae5) wasn't kept, so every data-only Definitive stopped at
#  bestiary_build's record_text; modules_cart for the cart target's 1ST, which code_build counts as relinked as modules_high)


def on():
    return os.environ.get(ENV) == '1'


def load(path=None):
    p = path or os.environ.get(LAYOUT)
    if not p or not os.path.isfile(p): sys.exit(f'data-only: no layout record ({LAYOUT} names {p!r})')
    op = gzip.open if p.endswith('.gz') else open
    with op(p, 'rt', encoding='utf-8') as f: rec = json.load(f)
    if rec.get('format') != FORMAT: sys.exit(f'{p}: layout record format {rec.get("format")}, not {FORMAT}')
    return rec


def capture(banks, out, switches, decomp_sha1=None):
    """the layout record of a normal build's folder BANKS -> OUT (.json or .json.gz)"""
    files = {}
    for dp, dn, fn in os.walk(banks):
        for f in fn:
            rel = os.path.relpath(os.path.join(dp, f), banks).replace(os.sep, '/')
            if KEEP.match(rel):
                with open(os.path.join(dp, f), encoding='utf-8', errors='replace', newline='') as fh: files[rel] = fh.read()
    rec = dict(format=FORMAT, switches=sorted(switches), decomp_sha1=decomp_sha1, files=files)
    op = gzip.open if out.endswith('.gz') else open
    with op(out, 'wt', encoding='utf-8', newline='\n') as f: json.dump(rec, f, indent=0, sort_keys=True)
    return rec


def unpack(banks, rec):
    """the record's files into the build's folder (before any step reads them)"""
    for rel, text in rec['files'].items():
        p = os.path.join(banks, *rel.split('/'))
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w', encoding='utf-8', newline='') as f: f.write(text)


def check(rec, switches, decomp_sha1=None):
    """why the record doesn't hold for this build (None: it does)"""
    if sorted(switches) != rec['switches']:
        a, b = set(switches), set(rec['switches'])
        return f'the record was made with other switches (only here: {sorted(a - b)}; only in it: {sorted(b - a)})'
    if decomp_sha1 and rec.get('decomp_sha1') and decomp_sha1 != rec['decomp_sha1']:
        return 'the record was made from another decomp/ (capture it again from a normal build)'
    return None


# ---- the stand-ins ---------------------------------------------------------------------------------------------------
def stand_in_hybrid(original, out, report=None):
    """hybrid.build's result with no compiler: the original's bytes; the report says so (build_modules reads its first line)"""
    shutil.copyfile(original, out)
    if os.path.exists(out + '.ovl'): os.remove(out + '.ovl')
    if report:
        with open(report, 'w', encoding='utf-8', newline='\n') as f:
            f.write('data-only stand-in: the original, 0 bytes of the slots free (the largest part 0)\n')


def map_symbols(text):
    """{symbol: address} of an `nm -n` map (ADDRESS TYPE NAME)"""
    return {p[2]: int(p[0], 16) for p in (ln.split() for ln in text.splitlines()) if len(p) == 3}


def overlay_file(map_text, base, block, block_sym, end_sym, code_bytes=None):
    """a linked overlay as a stand-in: zeros (the code), its data block at the symbol BLOCK_SYM, to END_SYM; CODE_BYTES: the
    code part padded to this size (whole sectors) before whatever the caller appends"""
    syms = map_symbols(map_text)
    data = bytearray(syms[end_sym] - base)
    if block is not None:
        at = syms[block_sym] - base
        data[at:at + len(block)] = block
    return bytes(data)


def main(a):
    if len(a) >= 3 and a[0] == 'capture':
        sw, sha = [], None
        i = 3
        while i < len(a):
            if a[i] == '--switches': sw = [s for s in a[i + 1].split(',') if s]; i += 2
            elif a[i] == '--decomp': sha = a[i + 1]; i += 2
            else: sys.exit(__doc__)
        rec = capture(a[1], a[2], sw, sha)
        print(f'{len(rec["files"])} files, {sum(len(v) for v in rec["files"].values())} bytes -> {a[2]}')
        return 0
    if len(a) == 2 and a[0] == 'show':
        rec = load(a[1])
        print(f'format {rec["format"]}, {len(rec["switches"])} switches, decomp {rec.get("decomp_sha1")}, {len(rec["files"])} files')
        for k in sorted(rec['files']): print(f'  {k} ({len(rec["files"][k])})')
        return 0
    print(__doc__)
    return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
