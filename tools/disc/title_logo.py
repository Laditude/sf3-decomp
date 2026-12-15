"""(15 Dec 2026, R6 P27; the build switch FIX_TITLE_COLUMN, catalog core/bug-fixes/title-column-fix; this build step, and since tcol7
(15 Dec 2026) S3's title scene X1OPMOV too, for NBG1's line window: catalog.py BUILD_DATA_SWITCHES)
S3's title picture LOGO.SPR (file 0x191: 320 x 224 dots of 16-bit RGB, 143,360 bytes, a row 640 bytes; X002's opening loads it to
VDP1 memory 0x25C30000 and its task draws it over the whole screen) has a pale mauve column 0 on all 224 rows: the owner's "purple
line down the left side". With the switch the build writes a copy of the image's own file in which each row's dot 0 is dot 1:
tools/decomp/banks_build.py `title_logo_root` for the all-in-one Definitive (the Campaign select's Scenario 3 banner reads the
copy too), tools/decomp/decomp_image.py --title-column for the Scenario 3 builds (tools/builder/recipes.py s3_base_run). Nothing
of the disc is in the repository: the bytes are the player's, read when the build runs. S1's and S2's own LOGO.SPR (their
Standalones' own titles) have no such column and are left as they are."""
import os

NAME, FILE_ID, SWITCH = 'LOGO.SPR', 0x191, 'FIX_TITLE_COLUMN'
W, H = 320, 224
ROW = W * 2
SIZE = ROW * H                                      # 143,360 bytes


def fixed(data):
    """DATA (a LOGO.SPR) with each row's dot 0 taken from dot 1; ValueError for a file of another size (not the title's picture)"""
    if len(data) != SIZE: raise ValueError(f'{NAME} is {len(data):,} bytes, not the 320 x 224 picture ({SIZE:,} bytes)')
    b = bytearray(data)
    for at in range(0, SIZE, ROW): b[at:at + 2] = b[at + 2:at + 4]
    return bytes(b)


def write(data, out_dir):
    """fixed(DATA) as OUT_DIR/LOGO.SPR -> (its path, a report line)"""
    new = fixed(data)
    os.makedirs(out_dir, exist_ok=True)
    p = os.path.join(out_dir, NAME)
    with open(p, 'wb') as f: f.write(new)
    rows = sum(1 for at in range(0, SIZE, ROW) if data[at:at + 2] != new[at:at + 2])
    return p, f"the title's picture ({SWITCH}): {NAME} (file {FILE_ID:#x}) with each row's dot 0 as dot 1, {rows} of {H} rows changed"
