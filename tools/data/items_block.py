"""The Extended items' block, _XITEMS.BIN (OPT_EXTENDED_ITEMS, the 512 step; xit2, 22 Dec 2026: step 2 of the build plan,
Work/runs/agents/2026-12-21_xit1_handover.md 4.6; decomp/include/item_block.h). The file x002_main reads whole into the 4 MB
cartridge's free tail (cart_map.h CART_ITEMS, 0x227F2000) at each start; X002's row look-up (x002_item_row) answers the item ids past
the resident ones from its rows.

    python -I tools/data/items_block.py OUT --first 318|300 [--test-rows X002.BIN]

The layout (item_block.h): a 32-byte header (magic 'XIT1', u16 version 1, u16 step 1, u16 the rows' first id, u16 the rows, u32 the
rows' offset 32, zeros), then 24 bytes a row for ids FIRST to 511, padded to whole sectors (2,048 bytes). FIRST: 318 in a build with the
scenario layer (its X002 keeps the rows of ids 300-317), 300 without it (the Definitive S3 single, S3's Base: rows 300-317 empty).
Step 2 has no content that adds items (step 7's data pass fills the rows from the chosen mods' items): every row is empty (all 0:
type 0, not equipment, no flag). --test-rows X002.BIN (the build's own X002, loaded at 0x0602A000: the switch EXTENDED_ITEMS_TEST, the
planned test item tweaks/debug/extended-items-test only): SYNTHETIC test rows, id 318 + k a copy of S3's row 1 + k (k 0-193) from that
X002's table (0x0602D54C + 24 x id), ids 300-317 of a build without the layer still empty. Writes OUT and prints one line."""
import os, sys, struct, argparse

MAGIC, VERSION, STEP = b'XIT1', 1, 1
HEAD, ROW, LIMIT, MERGED, REFERENCE = 32, 24, 0x200, 318, 300
BYTES = 0xD800                                  # cart_map.h CART_ITEMS_BYTES
SECTOR = 2048
X002_AT, ROWS_AT = 0x0602A000, 0x0602D54C       # X002's load address, S3's item rows (registry_items.h ITEM_ROWS_REFERENCE)


def build(first, test_x002=None):
    """the file's bytes: the header and the rows of ids FIRST to 511 (TEST_X002: X002's bytes, the test rows from its S3 table)"""
    if first not in (MERGED, REFERENCE): raise ValueError(f'the first id is {MERGED} (with the scenario layer) or {REFERENCE} (without)')
    n = LIMIT - first
    rows = bytearray(n * ROW)
    if test_x002 is not None:
        for k in range(LIMIT - MERGED):         # ids 318-511: S3's rows 1-194
            src = ROWS_AT - X002_AT + (1 + k) * ROW
            row = test_x002[src:src + ROW]
            if len(row) != ROW: raise ValueError('the X002 given has no S3 item table at 0x0602D54C')
            at = (MERGED + k - first) * ROW
            rows[at:at + ROW] = row
    head = MAGIC + struct.pack('>HHHHI', VERSION, STEP, first, n, HEAD) + bytes(HEAD - 16)
    data = head + bytes(rows)
    data += bytes(-len(data) % SECTOR)
    if len(data) > BYTES: raise ValueError(f'the block is {len(data)} bytes: past CART_ITEMS_BYTES ({BYTES})')
    return data


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('out')
    ap.add_argument('--first', type=int, required=True, choices=(MERGED, REFERENCE))
    ap.add_argument('--test-rows', metavar='X002.BIN', help='SYNTHETIC test rows (EXTENDED_ITEMS_TEST): ids 318-511 copies of S3 rows 1-194')
    a = ap.parse_args()
    x002 = open(a.test_rows, 'rb').read() if a.test_rows else None
    try:
        data = build(a.first, x002)
    except ValueError as e:
        sys.exit(f'items_block: {e}')
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    open(a.out, 'wb').write(data)
    print(f'{os.path.basename(a.out)}: the rows of ids {a.first}-{LIMIT - 1} ({LIMIT - a.first} x {ROW} bytes) after a {HEAD}-byte header, '
          f'{len(data) // SECTOR} sectors ({len(data)} of {BYTES} bytes at 0x227F2000); '
          + ('SYNTHETIC test rows: ids 318-511 S3\'s rows 1-194 (EXTENDED_ITEMS_TEST)' if x002 else 'every row empty (no content adds items)'))


if __name__ == '__main__':
    main()
