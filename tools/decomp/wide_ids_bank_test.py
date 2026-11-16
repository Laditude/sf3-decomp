"""Phase 4 unit test of OPT_WIDE_MONSTER_IDS (docs/WIDE_MONSTER_IDS.md section 5): the per-battle stats bank, whole records;
with OPT_EXTENDED_SPECIALS phase 3 (docs/EXTENDED_SPECIALS.md 3.2) the bank's specials column (the record's +0x7F).

    python -I tools/decomp/wide_ids_bank_test.py DIR_OFF DIR_ON [DIR_OFF_KRAKEN] [--wide-only DIR]

DIR_OFF / DIR_ON: build_modules.py outputs (X012.BIN + .ovl) built without and with --opt WIDE_MONSTER_IDS (ON also with
FIX_KRAKEN_SLOW, as the bank writer's --kraken-slow below, and with EXTENDED_SPECIALS: the specials' high bits).
DIR_OFF_KRAKEN: an output of X019 built with FIX_KRAKEN_SLOW (its rows carry the fix), for the S3 Kraken check.
--wide-only DIR: X012 built with WIDE_MONSTER_IDS (and FIX_KRAKEN_SLOW) but not EXTENDED_SPECIALS: it must leave +0x7F 0.

For each disc (S3, PD, S2, S1) and each monster id of its X019: the ORIGINAL module's x012_monster_init (0x0607534C) runs
on a fake X019 holding the disc's own rows, and the switch-on module's on a bank written by tools/data/monsters.py from
the master table (the types the disc's ids name, the disc's ids as legacy bytes); the unit record (all 0xB0 bytes) is
compared. The switch-on record differs from the original's in +0x72/+0x73 only (the base type id, = the type's id), plus
the rows the master table holds in the project's reference numbering (S2's spells, S1's weapon words: listed, not
failures; a row the master table cannot pack into the record's bytes is listed too). Also: a bank row read by binary search
for every type (the index), a type the bank lacks leaves its stats 0, id 300 and 1000 get their rows and the neutral
legacy byte, and S3's Kraken parts with OPT_FIX_KRAKEN_SLOW.
The specials past 255 (EXTENDED_SPECIALS phase 3): a record whose bytes differ from the original's only in its four
specials and +0x7F is equal when its full specials (the low byte | bits 2k, 2k + 1 of +0x7F) are the disc's own, read
through the unified specials table (specials.csv's <disc>_id: S2's Tybalt, 0xC4 on the disc, is Flame Prison 0x100 in
the master). Also: planted specials 0x100, 0x201, 0x3FF, 0x03C in one row, a bank whose rows are 104 bytes (no column:
+0x7F 0), and the --wide-only build (the column ignored).
"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
from sh2emu import SH2
import monsters
from common import disc, read_csv, number, WORK_DATA

FUNC, BASE, REC, ROWS = 0x0607534C, 0x06070000, 0x06200000, 0x060A0EB0


def machine(dirname):
    cpu = SH2()
    bin_ = open(os.path.join(dirname, 'X012.BIN'), 'rb').read()
    cpu.map(BASE, (len(bin_) + 0xFFF) & ~0xFFF, bin_)
    ovl = open(os.path.join(dirname, 'X012.BIN.ovl'), 'rb').read()
    oaddr = struct.unpack('>I', ovl[4:8])[0]
    cpu.map(oaddr & 0xFFFFF000, 0x4000)
    for i, b in enumerate(ovl[8:]): cpu.wb(oaddr + i, b)
    cpu.map(0x0602A000, 0x1000)
    for i, b in enumerate(struct.pack('>HHHHI', 0xD001, 0x000B, 0x0009, 0x0009, REC)): cpu.wb(0x0602A084 + i, b)
    cpu.map(0x060A0000, 0x20000)                       # X019's place: the pointer word, then its rows (or the bank)
    cpu.wl(0x060A0000, ROWS)
    cpu.map(REC, 0x1000)
    cpu.map(0x060FF000, 0x1000)
    return cpu


def put(cpu, data):
    for i, b in enumerate(data): cpu.wb(ROWS + i, b)
    for i in range(len(data), 0x4000): cpu.wb(ROWS + i, 0)


def run(cpu, mid):
    for i in range(0xB0): cpu.wb(REC + i, 0xEE)
    cpu.call(FUNC, 0x80, mid, sp=0x060FFFF0)
    return bytes(cpu.rb(REC + i) for i in range(0xB0))


def unified_specials():
    """{disc tag: {the disc's special id: the unified id}} (specials.csv)"""
    _, rows = read_csv(os.path.join(WORK_DATA, 'merged', 'specials.csv'))
    out = {t: {} for t in ('S1', 'S2', 'S3', 'PD')}
    for r in rows:
        for t in out:
            if (r.get(t + '_id') or '').strip(): out[t].setdefault(number(r[t + '_id']), number(r['sf3sync_id']))
    return out


def full_specials(rec):
    """a monster record's four specials, the full ids (registry_specials.h spec_of: the low byte | +0x7F's bits 2k, 2k + 1)"""
    return [rec[0x38 + k] | ((rec[0x7F] >> (2 * k)) & 3) << 8 for k in range(4)]


def narrow(bank):
    """the same bank with 104-byte rows (no specials column: a bank written before EXTENDED_SPECIALS phase 3)"""
    n, rsz, ix, ro = struct.unpack_from('>HHHH', bank, 6)
    assert rsz == 108 and not struct.unpack_from('>H', bank, 14)[0]
    out = bytearray(bank[:ro])
    struct.pack_into('>H', out, 8, 104)
    for k in range(n): out += bank[ro + k * rsz:ro + k * rsz + 104]
    return bytes(out)


def main():
    args = sys.argv[1:]
    wide_only = None
    if '--wide-only' in args:
        i = args.index('--wide-only'); wide_only = args[i + 1]; del args[i:i + 2]
    off, on = args[0], args[1]
    kdir = args[2] if len(args) > 2 else None
    co, cn = machine(off), machine(on)
    master = monsters.master_types()
    uni = unified_specials()
    bad = 0
    for tag in ('S3', 'PD', 'S2', 'S1'):
        d = disc(tag)
        o, n = monsters.RECORDS[tag]
        raw = d.read('X019.BIN')[o:o + 76 * n]
        by = {i: t for t, r in master.items() for i in monsters.disc_ids(r, tag)}
        put(co, raw)
        same = diffs = unpack = ambiguous = wide = 0
        notes = []
        for mid in range(n):
            t = by[mid]
            try:
                rows = monsters.bank_rows([t], master, tag)
            except ValueError as e:
                unpack += 1; notes.append(f'{mid:#04x} {e}'); continue
            put(cn, monsters.bank_bytes(rows))
            a, b = run(co, mid), run(cn, t)
            b = bytearray(b)
            ok = b[0x72:0x74] == bytes((t >> 8, t & 255)) and b[0x78] == rows[0]['legacy_id']
            b[0x72:0x74] = b'\0\0'
            if rows[0]['ambiguous']: ambiguous += 1; b[0x78] = a[0x78]       # another id of the same type
            spec = [k for k in range(0xB0) if a[k] != b[k]]
            if not ok:
                bad += 1; notes.append(f'{mid:#04x} wrong +0x72/+0x78')
            elif bytes(b) == a: same += 1
            elif set(spec) <= {0x38, 0x39, 0x3A, 0x3B, 0x7F}:      # the specials only: equal if the full ids are the disc's
                mine, disc_ = full_specials(b), [uni[tag].get(a[0x38 + k], a[0x38 + k]) for k in range(4)]
                if mine == disc_ and a[0x7F] == 0:
                    same += 1; wide += 1
                    notes.append(f'{mid:#04x} {master[t]["name"]}: equal by the full specials {[hex(x) for x in mine]} '
                                 f'(the disc: {[hex(a[0x38 + k]) for k in range(4)]}; +0x7F {b[0x7F]:#04x})')
                else:
                    bad += 1; notes.append(f'{mid:#04x} {master[t]["name"]}: specials {[hex(x) for x in mine]}, the disc '
                                           f'unified {[hex(x) for x in disc_]}: WRONG')
            else:
                diffs += 1
                notes.append(f'{mid:#04x} {master[t]["name"]}: bytes ' + ','.join(f'{k:#x}' for k in range(0xB0) if a[k] != b[k]))
        print(f'{tag}: {n} ids, {same} records equal in all 0xB0 bytes (+0x72 aside; {wide} of them by their full specials, a '
              f'special past 255), {diffs} differ in reference-numbered fields, {unpack} not packable, {ambiguous} ids of a '
              f'type that has several on the disc (legacy byte aside)')
        for s in notes: print('   ', s)
        if tag in ('S3', 'PD'): bad += diffs + unpack          # the S3 and PD rows are the master's own: none may differ
    # a type the bank lacks, wide ids, the index
    put(cn, monsters.bank_bytes(monsters.bank_rows([5, 7], master)))
    z = run(cn, 9)
    print('type not in the bank: stats 0, +0x78', hex(z[0x78]), 'ok' if z[0x10:0x5B] == bytes(0x4B) and z[0x78] == 9 else 'WRONG')
    bad += not (z[0x10:0x5B] == bytes(0x4B) and z[0x78] == 9)
    # no bank at all (mon_bank_load found no 'MBNK' slot and left X019's rows where they were; 15 Nov 2026 review): the original's row
    # for ids below 212, stats 0 for a wide id, the id and legacy byte as the writer sets them
    d3 = disc('S3')
    raw3 = d3.read('X019.BIN')[monsters.RECORDS['S3'][0]:monsters.RECORDS['S3'][0] + 76 * 212]
    put(cn, raw3); put(co, raw3)
    ok = all(bytes(run(co, m)[0x10:0x5B]) == bytes(run(cn, m)[0x10:0x5B]) and run(cn, m)[0x78] == m for m in (0, 5, 0x51, 211))
    w = run(cn, 300)
    ok = ok and w[0x10:0x5B] == bytes(0x4B) and (w[0x72] << 8 | w[0x73]) == 300
    print('no bank loaded: the original rows are read for ids below 212, a wide id gets stats 0:', 'ok' if ok else 'WRONG')
    bad += not ok
    for wide in (300, 1000, 0xFFFF):
        row = dict(master[0x51])
        st = monsters.LAYOUT.pack(row)
        put(cn, monsters.bank_bytes([dict(type_id=wide, legacy_id=0xFE, flags=0, base_id=wide, stats=st)]))
        r = run(cn, wide)
        ok = (r[0x72] << 8 | r[0x73]) == wide and r[0x78] == 0xFE and r[0x10:0x5B] == st[:0x4B] and r[0] == 6 and r[0xAF] == 0xFF
        print(f'wide id {wide}: +0x72 {r[0x72] << 8 | r[0x73]:#06x} +0x78 {r[0x78]:#04x} stats of Masked Monk', 'ok' if ok else 'WRONG')
        bad += not ok
    # the specials column (EXTENDED_SPECIALS phase 3): planted ids past 255 in one row, a bank without the column, the build
    # without the Extension
    row = dict(master[0x51], special1='0x100', special2='0x201', special3='0x3FF', special4='0x3C')
    rows = monsters.bank_rows([0x51], {**master, 0x51: row})
    put(cn, monsters.bank_bytes(rows))
    r = run(cn, 0x51)
    ok = full_specials(r) == [0x100, 0x201, 0x3FF, 0x3C] and r[0x7F] == 0x39 and bytes(r[0x38:0x3C]) == bytes((0, 1, 0xFF, 0x3C))
    print(f'planted specials 0x100 0x201 0x3FF 0x3C: bytes {bytes(r[0x38:0x3C]).hex()} +0x7F {r[0x7F]:#04x}, full '
          f'{[hex(x) for x in full_specials(r)]}', 'ok' if ok else 'WRONG')
    bad += not ok
    put(cn, narrow(monsters.bank_bytes(rows)))
    r = run(cn, 0x51)
    ok = r[0x7F] == 0 and bytes(r[0x38:0x3C]) == bytes((0, 1, 0xFF, 0x3C)) and (r[0x72] << 8 | r[0x73]) == 0x51
    print('a bank of 104-byte rows (no specials column): +0x7F', hex(r[0x7F]), 'ok' if ok else 'WRONG')
    bad += not ok
    if wide_only:
        cw = machine(wide_only)
        put(cw, monsters.bank_bytes(rows))
        r = run(cw, 0x51)
        ok = r[0x7F] == 0 and bytes(r[0x38:0x3C]) == bytes((0, 1, 0xFF, 0x3C))
        print('WIDE_MONSTER_IDS without EXTENDED_SPECIALS: the column ignored, +0x7F', hex(r[0x7F]), 'ok' if ok else 'WRONG')
        bad += not ok
    big = monsters.bank_rows(list(master)[:monsters.BANK_ROWS_MAX], master)
    put(cn, monsters.bank_bytes(big))
    ok = all((run(cn, r['type_id'])[0x72] << 8 | run(cn, r['type_id'])[0x73]) == r['type_id'] for r in big[:: 7])
    print(f'a bank of {len(big)} rows (the slot\'s limit), every 7th found by the binary search:', 'ok' if ok else 'WRONG')
    bad += not ok
    if kdir:
        kraw = open(os.path.join(kdir, 'X019.BIN'), 'rb').read()[0xEB0:0xEB0 + 76 * 212]
        put(co, kraw)
        for mid in range(212):
            rows = monsters.bank_rows([mid], master, 'S3', kraken_slow=True)
            put(cn, monsters.bank_bytes(rows))
            a, b = bytearray(run(co, mid)), bytearray(run(cn, mid))
            b[0x72:0x74] = b'\0\0'
            if a != b: bad += 1; print('Kraken row', hex(mid), 'differs')
        print('S3 with OPT_FIX_KRAKEN_SLOW: 212 records, rows from the patched X019 vs the bank with --kraken-slow:',
              'all equal' if not bad else 'see above')
    print('WRONG:' if bad else 'all as expected', bad)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
