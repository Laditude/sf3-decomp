"""The specials block (docs/EXTENDED_SPECIALS.md 3.4, 3.5; decomp/include/registry_specials.h, OPT_EXTENDED_SPECIALS): the
static data of the specials past 255 that x002_main loads at boot to 0x060F7600, the disc builder's _SPBK.BIN.

    python -I tools/data/specials_block.py OUT.BIN [--merged DIR]     the block from the merged tables (Work/data/merged)
    python -I tools/data/specials_block.py --show FILE                 what a block holds

Layout (version 1, SPEC_BLOCK_BYTES = 0xE00 bytes, the whole file, so 1ST's part load of that many bytes reads it all):
  +0      u32 'SPBK', u16 version 1, u16 W (the specials 0x100 .. 0x100 + W - 1 have a row)
  +8      u16 offsets / counts of the parts phases 3-5 add (names, attack animations, weapon specials): 0 here
  +24     8 zero bytes: the row of an id past 255 without one
  +32     the rows, 8 bytes each: u8 kinds (table A's byte 0, the trigger: 1 critical, 2 counter), s8 power1-3 (table A's
          bytes 1-3), u16 status flags (bit i: the status list LISTS[i] of specials.py holds it), u16 effect descriptor
          (table E's; 0xFFFF none). The flags and the descriptor are written now and read from phase 4
  +0xC80  the class specials' high bits, 3 bytes a character id 0-0x7F: class special k (k = 3 x (weapon slot - 1) +
          (special - 1), the record's +0x38 + k) has bits 8-9 in byte k / 4, bits 2 x (k % 4) and up
Problems (the builder refuses the block): a class special past 255 whose low byte is 0 (it would read as "not learnt"), a
character whose class rows disagree on a special (SAVE_FORMAT.md 9), an id from 0x3DD to 0x3E5 (X045's voice codes), an
id past 1023, a special past 255 a class uses without a row, more rows than the block holds.
"""
import os, sys, csv, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import WORK_DATA
from specials import LISTS

MAGIC, VERSION, BYTES = b'SPBK', 1, 0x0E00            # registry_specials.h SPEC_BLOCK_MAGIC, _VERSION, _BYTES
NO_ROW, ROWS, ROW_BYTES = 24, 32, 8                     # SPB_NO_ROW, SPB_ROWS, SPEC_ROW_BYTES
CHARS = 0x80                                            # SPEC_CHAR_UNITS
CHAR_HI = BYTES - 3 * CHARS                             # SPB_CHAR_HI = 0xC80
ROWS_MAX = (CHAR_HI - ROWS) // ROW_BYTES                # SPEC_ROWS_MAX = 396
FIRST_WIDE, LAST = 0x100, 0x3FF                         # SPEC_FIRST_WIDE, SPEC_COUNT_WIDE - 1
VOICE_CODES = range(0x3DD, 0x3E6)                       # SPEC_VOICE_CODE_FIRST .. _LAST: never a special
SLOT_COLS = [f'slot{j}_special{i}' for j in range(1, 5) for i in range(1, 4)]   # k = 0-11


def num(v, default=0):
    v = (v or '').strip()
    return int(v, 0) if v else default


def block_bytes(rows, char_specials):
    """rows {id: (kinds, power1, power2, power3, flags, descriptor)} for ids 0x100 and up; char_specials {character id:
    [12 ids]} -> (the block, [problems])"""
    out, bad = bytearray(BYTES), []
    wide = sorted(i for i in rows if i >= FIRST_WIDE)
    w = wide[-1] - FIRST_WIDE + 1 if wide else 0
    if w > ROWS_MAX: bad.append(f'{w} rows: the block holds {ROWS_MAX}')
    for i in wide:
        if i > LAST: bad.append(f'special {i:#x}: past {LAST:#x}')
        if i in VOICE_CODES: bad.append(f'special {i:#x}: ids {VOICE_CODES[0]:#x}-{VOICE_CODES[-1]:#x} are X045\'s voice codes')
    for i in range(FIRST_WIDE, FIRST_WIDE + w):
        if i not in rows: bad.append(f'special {i:#x}: no row (the ids past 255 are dense from 0x100)'); continue
        if i > LAST or ROWS + (i - FIRST_WIDE + 1) * ROW_BYTES > CHAR_HI: continue
        k, p1, p2, p3, flags, desc = rows[i]
        struct.pack_into('>BbbbHH', out, ROWS + (i - FIRST_WIDE) * ROW_BYTES, k, p1, p2, p3, flags, desc)
    for c, ids in sorted(char_specials.items()):
        if not 0 <= c < CHARS: bad.append(f'character {c}: past the {CHARS} the block holds'); continue
        for k, i in enumerate(ids):
            if i >= FIRST_WIDE:
                if not i & 0xFF: bad.append(f'character {c} special {k + 1}: {i:#x} has a low byte of 0 (reads as not learnt)')
                if i not in rows: bad.append(f'character {c} special {k + 1}: {i:#x} has no row')
                if i > LAST or i in VOICE_CODES: bad.append(f'character {c} special {k + 1}: {i:#x} is not a special id')
            out[CHAR_HI + 3 * c + k // 4] |= ((i >> 8) & 3) << (2 * (k % 4))
    out[0:4] = MAGIC
    struct.pack_into('>HH', out, 4, VERSION, w)
    return bytes(out), bad


def from_merged(merged=None):
    """the rows and the characters' class specials of the merged tables (specials.csv, special_effects.csv,
    character_classes.csv) -> (rows, char_specials, [problems])"""
    merged = merged or os.path.join(WORK_DATA, 'merged')
    rd = lambda n: list(csv.DictReader(open(os.path.join(merged, n), encoding='utf-8-sig', newline='')))
    desc = {num(r['key']): num(r['descriptor'], 0xFFFF) for r in rd('special_effects.csv')}
    rows = {}
    for r in rd('specials.csv'):
        i = num(r['sf3sync_id'])
        if i < FIRST_WIDE: continue
        flags = sum(1 << b for b, (name, _) in enumerate(LISTS) if num(r.get(name)))
        rows[i] = (num(r['trigger']), num(r['power1']), num(r['power2']), num(r['power3']), flags, desc.get(i, 0xFFFF))
    chars, bad = {}, []
    for r in rd('character_classes.csv'):
        c, ids = num(r['character']), [num(r[k]) for k in SLOT_COLS]
        if c in chars and chars[c] != ids:
            bad.append(f'character {c}: class {r["class"]} carries other specials than its other classes')
        chars.setdefault(c, ids)
    return rows, chars, bad


def show(data):
    if data[:4] != MAGIC: return f'not a specials block (magic {data[:4]!r})'
    ver, w = struct.unpack_from('>HH', data, 4)
    lines = [f'version {ver}, {w} rows (0x100-{0x100 + w - 1:#x})' if w else f'version {ver}, no rows']
    for k in range(w):
        kinds, p1, p2, p3, flags, desc = struct.unpack_from('>BbbbHH', data, ROWS + k * ROW_BYTES)
        st = ', '.join(n for b, (n, _) in enumerate(LISTS) if flags >> b & 1) or '-'
        lines.append(f'  {0x100 + k:#05x}: kinds {kinds:#04x}, power {p1} {p2} {p3}, status {st}, descriptor {desc:#06x}')
    for c in range(CHARS):
        hi = [(data[CHAR_HI + 3 * c + k // 4] >> (2 * (k % 4))) & 3 for k in range(12)]
        if any(hi): lines.append(f'  character {c}: class specials\' high bits {hi}')
    return '\n'.join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('out', nargs='?')
    ap.add_argument('--merged')
    ap.add_argument('--show')
    a = ap.parse_args()
    if a.show:
        print(show(open(a.show, 'rb').read()))
        return
    if not a.out: ap.error('OUT.BIN or --show FILE')
    rows, chars, bad = from_merged(a.merged)
    data, bad2 = block_bytes(rows, chars)
    for b in bad + bad2: print('problem:', b)
    if bad + bad2: sys.exit(1)
    open(a.out, 'wb').write(data)
    print(f'{a.out}: {len(data)} bytes')
    print(show(data))


if __name__ == '__main__':
    main()
