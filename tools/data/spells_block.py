"""The Extended Spells' block (docs/EXTENDED_SPELLS.md 3.1, 7, 9 phase 3; decomp/include/registry_spells.h, OPT_EXTENDED_SPELLS): the rows of
the spell ids 74-127 as the one block x002_spell_row reads from the 4 MB cartridge's SPELL_ROWS range, and the texts (names and
descriptions) the bank pass puts in every text bank.

    python -I tools/data/spells_block.py OUT.BIN [--csv FILE] [--merged DIR] [--text OUT.json] [--no-icons]   the block (whole sectors) and, with
                                                                           the discs' files, OUT.pics: the pictures of the new icons (phase 5)
    python -I tools/data/spells_block.py --check [--csv FILE] [--merged DIR] [--font S3|BANKFILE]   the CSV's problems and warnings
    python -I tools/data/spells_block.py --show FILE                                              what a block holds
    python -I tools/data/spells_block.py --limits [--csv FILE]                                    the Builder's limits line

Input: data/spells/extended_spells.csv, the owner's rows (Book2.xlsx Spells sheet) one row per id 77-127: the owner's own columns
(Distance as the sheet writes it, 21 = reach 2, nearest 1; Targets 1-4; Damage; Cost) and ours: target, kind, element, formula (the
record's first four bytes), behaves_as / split / after_hit / after_levels (the extra row), anim_spell / anim_levels (the look it
borrows), status (complete: built; anything else: the id is kept and left empty, it waits for the owner's values). Nothing of the
discs is in the CSV. Ids 74-76 (the PD's Demon Breath, Iom Beam, Poison Blow) are not in it: with --merged (default Work/data/merged)
their rows come from the merged spells table (sf3sync ids 0x4A-0x4C: the records, the names) and the extra rows are the plan's
(EXTENDED_SPELLS.md 8: behaves as 34 / 0 / 0, Poison Blow's after-hit strong poison, each its own look); without it they are empty.

Block (registry_spells.h): +0 'SPL1', +6 u16 N (ids 74 .. 73 + N have a row), +16 the records (20 B), +1096 the extra rows (8 B: behaves
as, animation spell, animation levels 4 x 2 bits, flags bit 0 split / bits 1-3 the after-hit status, then +4..+7 the after-hit status
of level 1-4 when it differs by level (0: the flags'). The file is padded to whole sectors (one, 2,048 B) and is at most 4,096 B.
Phase 5 (7 Dec 2026): +4 u16 1 and +1536 the menu icon table, 128 x u32 (tools/data/spell_icons.py: the game's offsets for 0-73, the plan's for
74-127; a new picture's entry is a marker that cart_build.py turns into its address once it has placed the pictures: `relocate`), and
OUT.pics beside the block, the pictures those entries name. Without the S3 files (or with --no-icons) the flag stays 0: the menus keep
the game's table.
After-hit numbering (AFTER, phase 4 confirms it against X013's status routines): 1 weak poison, 2 strong poison, 3 paralysis,
4 slow, 5 confuse, 6 frozen feet.

Problems (the build refuses the block): an id out of 77-127 or twice, a value out of its range, a reach past 3 (the range search table
has 4 entries), a nearest past the reach, an area outside 1-4 on a level that is used, a kind that does not match its behaviour, an
animation spell or level that does not exist, a name with a character the font lacks. Warnings (shown on the row, the build goes on):
a name wider than the magic menu holds (72 px fits, 78 px runs into the MP: 'Underworld', 'Thunder God'), a description wider than
its window (300 px)."""
import os, sys, csv, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'text')]
from common import WORK_DATA

CSV = os.path.join(HERE, '..', '..', 'data', 'spells', 'extended_spells.csv')
MAGIC, SECTOR = b'SPL1', 2048
OFS_ICON_FLAG, OFS_ICONS, N_ICONS = 4, 1536, 128           # registry_spells.h SPL_OFS_ICON_FLAG, SPL_OFS_ICONS, SPL_ICON_N
FIRST, LAST, NEW_FIRST, N_MAX = 74, 127, 77, 54            # registry_spells.h SPELL_EXT_FIRST, SPELL_ID_MAX, SPELL_NEW_FIRST, SPELL_EXT_N
OFS_COUNT, OFS_RECS, OFS_EXTRA, REC, XTRA = 6, 16, 16 + 54 * 20, 20, 8
BLOCK_USED, BLOCK_MAX = OFS_EXTRA + N_MAX * XTRA, 0x1000   # 1528, CART_SPELL_ROWS_BYTES
NAME_FITS, NAME_BAD, DESC_MAX = 72, 78, 300                # the magic menu: 'Underworld' (72) fits, 'Thunder God' (78) runs into the MP
MSG_NAME, MSG_DESC = 0x2D1, 0x307                          # registry_spells.h SPELL_MSG_NAME_EXT, _DESC_EXT
AFTER = {'': 0, 'weak poison': 1, 'poison': 1, 'strong poison': 2, 'paralysis': 3, 'slow': 4, 'confuse': 5, 'frozen feet': 6}
# a behaviour's kind (record byte 1 & 15): x013_cast's handler, EXTENDED_SPELLS.md 2.2 / 5
BEH_KIND = {**{b: 2 for b in (17, 18, 22, 23, 43, 51, 70)}, **{b: 1 for b in (5, 7, 8, 10, 11, 12, 13, 14, 15, 19, 20, 24, 42, 58)},
            **{b: 3 for b in (21, 25, 26, 27, 28, 29)}, **{b: 0 for b in (9, 16, 36, 44, 48, 57, 68)}}
ELEMENTS = 8                                               # earth fire ice spark wind light dark poison
# the PD's rows 74-76 in the merged table, and the plan's extra rows for them (EXTENDED_SPELLS.md 8; phase 4 checks them)
PD_IDS = {74: 0x4A, 75: 0x4B, 76: 0x4C}
PD_EXTRA = {74: (34, 74, 0b11100100, 0), 75: (0, 75, 0b11100100, 0), 76: (0, 76, 0b11100100, 2 << 1)}
EMPTY_REC = bytes([0, 0, 0, 0]) + bytes([0, 1, 0, 0]) * 4   # spell 0's row: nothing, every level unused


def num(v, default=0):
    v = (v or '').strip()
    return int(v, 0) if v else default


def read_csv(path=CSV):
    with open(path, encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


def record(r, bad, who):
    """one CSV row -> the 20-byte record (problems to BAD)"""
    t, k, e, f = (num(r[c]) for c in ('target', 'kind', 'element', 'formula'))
    for c, v, hi in (('target', t, 3), ('kind', k, 3), ('element', e, ELEMENTS - 1), ('formula', f, 2)):
        if not 0 <= v <= hi: bad.append(f'{who}: {c} {v} is not 0-{hi}')
    out = bytearray([t, k, e, f])
    for lv in range(1, 5):
        d, a, dmg, mp = (num(r[f'L{lv}_{c}']) for c in ('distance', 'targets', 'damage', 'cost'))
        rmax, rmin = divmod(d, 10)
        used = bool(d or dmg or mp)
        if not 0 <= d <= 99: bad.append(f'{who}: level {lv} distance {d}'); d = rmax = rmin = 0
        if rmax > 3: bad.append(f'{who}: level {lv} reaches {rmax} cells (the range search holds 3)')
        if rmin > rmax: bad.append(f'{who}: level {lv}: nearest {rmin} is past the reach {rmax}')
        if used and not 1 <= a <= 4: bad.append(f'{who}: level {lv} targets {a} (1 one cell, 2 plus, 3 diamond, 4 everyone)')
        if not used: a = 1
        for c, v in (('damage', dmg), ('cost', mp)):
            if not 0 <= v <= 255: bad.append(f'{who}: level {lv} {c} {v} is not 0-255')
        out += bytes([(min(rmax, 15) << 4 | min(rmin, 15)) & 0xFF, a & 0xFF, mp & 0xFF, dmg & 0xFF])
    return bytes(out)


def extra(r, bad, who, game_levels=None):
    """one CSV row -> the 8-byte extra row"""
    beh, anim = num(r['behaves_as']), num(r['anim_spell'])
    levels = [num(x) for x in (r['anim_levels'] or '1/1/1/1').split('/')]
    if len(levels) != 4 or not all(1 <= x <= 4 for x in levels): bad.append(f'{who}: anim_levels "{r["anim_levels"]}" is four levels 1-4 joined by /'); levels = [1] * 4
    if not 0 <= beh <= 73: bad.append(f'{who}: behaves as {beh} is not a game spell 0-73')
    special = 128 <= anim <= 128 + 36       # 0x80 | a special's effect type (0-36): the spell plays that special's block (FX4 A, registry_spells.h SPX_ANIM_SPECIAL)
    if not 0 <= anim <= 76 and not special: bad.append(f'{who}: animation spell {anim} is not 0-76 (or 128 + a special type 0-36)')
    elif special: pass
    elif game_levels and anim in game_levels and max(levels) > game_levels[anim]:
        bad.append(f'{who}: animation level {max(levels)} but spell {anim} has {game_levels[anim]} (a level the effect block may not handle)')
    k = num(r['kind'])
    if beh in BEH_KIND and BEH_KIND[beh] != k: bad.append(f'{who}: kind {k} does not match behaves as {beh} (its handler is kind {BEH_KIND[beh]})')
    aft = (r['after_hit'] or '').strip().lower()
    if aft not in AFTER: bad.append(f'{who}: after_hit "{aft}" (one of {", ".join(x for x in AFTER if x)})')
    per = [(x or '').strip().lower() for x in (r['after_levels'] or '').split('/')] if r['after_levels'] else []
    if per and (len(per) != 4 or any(x not in AFTER for x in per)): bad.append(f'{who}: after_levels is four statuses joined by /'); per = []
    lvb = sum((x - 1) << (2 * i) for i, x in enumerate(levels))
    flags = (num(r['split']) & 1) | (AFTER.get(aft, 0) << 1)
    return bytes([beh, anim, lvb, flags] + ([AFTER[x] for x in per] if per else [0] * 4))


def pd_rows(merged):
    """{74..76: (record bytes, name)} from the merged spells table, or {} (EXTENDED_SPELLS.md 8)"""
    try:
        rows = list(csv.DictReader(open(os.path.join(merged, 'spells.csv'), encoding='utf-8-sig', newline='')))
    except OSError:
        return {}
    by = {num(r['sf3sync_id']): r for r in rows}
    out = {}
    for i, sid in PD_IDS.items():
        r = by.get(sid)
        if not r: continue
        b = bytearray([num(r['target']), num(r['kind']), num(r['element']), num(r['formula'])])
        for lv in range(1, 5):
            b += bytes([num(r[f'L{lv}_range_max']) << 4 | num(r[f'L{lv}_range_min']), num(r[f'L{lv}_area']), num(r[f'L{lv}_mp']), num(r[f'L{lv}_power'])])
        out[i] = (bytes(b), r['name'])
    return out


def width_fn(font):
    """a width function (text -> pixels) from S3's text bank font (a tag or an X5 file), or None"""
    import x5lib, item_text
    try:
        if os.path.isfile(str(font)): fb = x5lib.X5(open(font, 'rb').read(), 'font').font_base
        else: fb = next(x5lib.X5(d, n) for n, _, d in x5lib.iter_x5(font)).font_base
    except Exception:
        return None
    w = item_text.widths(fb)
    return lambda s: item_text.text_width(x5lib.text_to_codes(s), w)


def build(rows, merged=None, width=None, game_levels=None, icons=None):
    """the CSV's rows -> (block bytes padded to sectors, texts {id: (name, description)}, problems, warnings, summary). ICONS: the 128-entry
    menu icon table (spell_icons.build) or None"""
    bad, warn = [], []
    ids = {}
    for r in rows:
        try: i = num(r['id'])
        except ValueError: bad.append(f'row "{r.get("name")}": id {r["id"]!r}'); continue
        who = f'{i} {r["name"]}'
        if not NEW_FIRST <= i <= LAST: bad.append(f'{who}: the id is not {NEW_FIRST}-{LAST}'); continue
        if i in ids: bad.append(f'{who}: the id is in the file twice'); continue
        ids[i] = r
    pd = pd_rows(merged) if merged else {}
    top = max([i for i in ids if (ids[i]['status'] or '').strip() == 'complete'] + ([max(pd)] if pd else [FIRST - 1]))
    n = top - FIRST + 1
    recs, xtra, texts, built, waiting = {}, {}, {}, [], []
    for i in range(FIRST, top + 1):
        recs[i], xtra[i] = EMPTY_REC, bytes(XTRA)
        if i in pd:
            recs[i] = pd[i][0]; xtra[i] = bytes(PD_EXTRA[i]) + bytes(4)
            texts[i] = (pd[i][1], '')
    for i, r in sorted(ids.items()):
        who = f'{i} {r["name"]}'
        if (r['status'] or '').strip() != 'complete':
            waiting.append(f'{i} {r["name"]}'); continue
        recs[i], xtra[i] = record(r, bad, who), extra(r, bad, who, game_levels)
        name, desc = r['name'].strip(), (r['description'] or '').strip()
        texts[i] = (name, desc)
        if not name or len(name) > 30: bad.append(f'{who}: the name is empty or over 30 characters')
        if any(ord(c) < 32 or ord(c) > 126 for c in name + desc): bad.append(f'{who}: a character past plain ASCII (the Japanese banks\' base font draws ASCII)')
        if width:
            w = width(name)
            if w >= NAME_BAD: warn.append(f'{who}: the name is {w} px, the magic menu holds about {NAME_FITS} ("Thunder God", {NAME_BAD} px, runs into the MP)')
            elif w > NAME_FITS: warn.append(f'{who}: the name is {w} px: between what fits ({NAME_FITS}) and what does not ({NAME_BAD})')
            if desc and width(desc) > DESC_MAX: warn.append(f'{who}: the description is {width(desc)} px, its window holds {DESC_MAX}')
        built.append(i)
    if n > N_MAX: bad.append(f'{n} rows: the block holds {N_MAX}')
    out = bytearray(max(OFS_EXTRA + n * XTRA, OFS_RECS + n * REC, 16))
    out[0:4] = MAGIC
    struct.pack_into('>H', out, OFS_COUNT, max(n, 0))
    for i in range(FIRST, top + 1):
        k = i - FIRST
        if OFS_RECS + (k + 1) * REC <= len(out): out[OFS_RECS + k * REC:OFS_RECS + (k + 1) * REC] = recs[i]
        out[OFS_EXTRA + k * XTRA:OFS_EXTRA + (k + 1) * XTRA] = xtra[i]
    out += bytes(-len(out) % SECTOR)
    if icons is not None:
        if len(icons) != N_ICONS: bad.append(f'the icon table has {len(icons)} entries, not {N_ICONS}')
        else:
            struct.pack_into('>H', out, OFS_ICON_FLAG, 1)
            struct.pack_into(f'>{N_ICONS}I', out, OFS_ICONS, *icons)
    if len(out) > SECTOR: bad.append(f'the block is {len(out)} bytes: _CART.BIN carries one sector ({SECTOR}), the range holds {BLOCK_MAX}')
    summary = dict(built=len(built), ids_used=len(ids), waiting=waiting, top=top, rows=n, bytes=len(out), new_ids=LAST - NEW_FIRST + 1,
                   pd_rows=len(pd))
    return bytes(out), texts, bad, warn, summary


def relocate(block, pics_addr):
    """the block with the icon table's appended-picture markers resolved: the pictures file sits at PICS_ADDR (a cartridge address)"""
    if len(block) < OFS_ICONS + 4 * N_ICONS or struct.unpack_from('>H', block, OFS_ICON_FLAG)[0] != 1: return bytes(block)
    import spell_icons
    t = spell_icons.relocate(list(struct.unpack_from(f'>{N_ICONS}I', block, OFS_ICONS)), pics_addr)
    out = bytearray(block)
    struct.pack_into(f'>{N_ICONS}I', out, OFS_ICONS, *t)
    return bytes(out)


def limits_line(s):
    """the Builder's line (docs/EXTENDED_SPELLS.md 7)"""
    return (f'Extended spells: {s["built"]} of {s["new_ids"]} new ids built (ids {NEW_FIRST}-{LAST}; 74-76 the Premium Disc\'s)'
            + (f', {len(s["waiting"])} kept for your values ({", ".join(s["waiting"])})' if s['waiting'] else '')
            + f'; the block is {s["bytes"]} of {SECTOR} bytes (the range holds {BLOCK_MAX})')


def show(path):
    d = open(path, 'rb').read()
    if d[:4] != MAGIC: print('not a spell block'); return 1
    n = struct.unpack_from('>H', d, OFS_COUNT)[0]
    print(f'{MAGIC.decode()} N {n} ({len(d)} bytes)' + (f', icon table: {struct.unpack_from(">H", d, OFS_ICON_FLAG)[0]}' if len(d) >= OFS_ICONS + 4 * N_ICONS else ''))
    for k in range(n):
        r, x = d[OFS_RECS + k * REC:OFS_RECS + (k + 1) * REC], d[OFS_EXTRA + k * XTRA:OFS_EXTRA + (k + 1) * XTRA]
        print(f'{FIRST + k}: {r.hex()} | {x.hex()}')
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out', nargs='?')
    ap.add_argument('--csv', default=CSV)
    ap.add_argument('--merged', default=os.path.join(WORK_DATA, 'merged'))
    ap.add_argument('--text', help='write {id: [name, description]} here (the bank pass reads it)')
    ap.add_argument('--font', help='S3 or an X5 file: measure the names and descriptions in pixels')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--limits', action='store_true')
    ap.add_argument('--show')
    ap.add_argument('--no-icons', action='store_true', help='no menu icon table (the flag stays 0)')
    ap.add_argument('--work', help='the folder holding S3/ITEM_CG.DAT, X011.BIN, X003.BIN (and PD/ for the Premium Disc icons)')
    a = ap.parse_args()
    if a.show: return show(a.show)
    gl = None
    mg = a.merged if os.path.isdir(a.merged) else None
    if mg:
        try:
            gl = {num(r['sf3sync_id']): num(r['levels']) for r in csv.DictReader(open(os.path.join(mg, 'spells.csv'), encoding='utf-8-sig', newline='')) if num(r['sf3sync_id']) < 74}
        except OSError: gl = None
    table, pics, irep = None, b'', []
    if not a.no_icons:
        import spell_icons
        try:
            s3, pd, src = spell_icons.sources(a.work)
            table, pics, irep, ibad = spell_icons.build(spell_icons.read_plan(), s3, pd, src)
        except OSError as e:
            print(f'note: no menu icon table ({e})')
            ibad = []
        for b in ibad: print('PROBLEM:', b)
        if ibad: return 1
    data, texts, bad, warn, s = build(read_csv(a.csv), mg, width_fn(a.font) if a.font else None, gl, table)
    for w in warn: print('warning:', w)
    if table is not None: print(f'menu icons: the table of {N_ICONS} entries, {sum(1 for e in table if e & 0x80000000)} new pictures ({len(pics)} bytes)')
    for b in bad: print('PROBLEM:', b)
    print(limits_line(s))
    if a.limits or a.check: return 1 if bad else 0
    if bad: return 1
    if a.text: json.dump({str(k): list(v) for k, v in texts.items()}, open(a.text, 'w', encoding='utf-8'), indent=1)
    if a.out:
        open(a.out, 'wb').write(data)
        pp = os.path.splitext(a.out)[0] + '.pics'
        if os.path.exists(pp): os.remove(pp)
        if table is not None and pics: open(pp, 'wb').write(pics)
        if irep:
            with open(os.path.splitext(a.out)[0] + '.icons.txt', 'w', encoding='utf-8', newline='\n') as f: f.write('\n'.join(irep) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
