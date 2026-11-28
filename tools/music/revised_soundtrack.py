"""Revised Soundtrack (28 Nov 2026; catalog item revised-soundtrack, build switch REVISED_SOUNDTRACK): the battle map music of
data/music/battle_music.csv's `revised` column put into a build's tables. The study and the columns: data/music/README.md.

    python -I tools/music/revised_soundtrack.py [check]       the CSV's changes per scenario, and the check against the Work copies

The values come from the CSV only (no id is written here). What it changes, and where the engine reads it:
  source = row    the scene table row's music halfword (+8): X002's main loop starts it (S1/S2/PD: the bank's rows,
                  bank['rows'][scene]['music']; S3: X002.BIN's table 0x0602F7D0, 16 bytes a row)
  source = front  the front table's music[front - 1] (S1/S2/PD: bank['fronts']; S3: X002's table 0x06030264, 40 bytes an
                  entry: u32 scene, u8 music[4]); x002_front_row copies it into the row's +8 at the battle's start and at each
                  front change, which the engine then plays. A front whose byte is 0 takes front 1's (and then the row's own)
  source = code   S2 X1BTL228's song inside the tank after Mad Garvin arrives: the C reads it from the build switch
                  RS_GARVIN_SONG (garvin_switch(); 0, no switch, is the original's 0x09)
Only rows whose revised song differs from the original's are written, so the item with every row at its original builds the
original's tables. Each target is checked first: the CSV's `original` must be what the table holds, else the build stops (the
data isn't the one the CSV was made for). A revised id must be one the build has (IDS)."""
import csv, os, struct, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
CSV = os.path.join(ROOT, 'data', 'music', 'battle_music.csv')
SWITCH, GARVIN = 'REVISED_SOUNDTRACK', 'RS_GARVIN_SONG'
GARVIN_ORIGINAL = 9
IDS = range(0x01, 0x48)             # the songs S3's sound data has (docs/MUSIC_IDS.csv: 0x01-0x47)
S3_BASE, S3_ROWS, S3_FRONTS, S3_NFRONTS = 0x0602A000, 0x0602F7D0, 0x06030264, 9     # X002: the scene table, the front table


class Refused(Exception):
    """the data can't take the CSV (a changed table, an id the build lacks)"""


def _id(s, row, col):
    try:
        v = int(str(s).strip(), 16)
    except ValueError:
        raise Refused(f'{os.path.basename(CSV)}: {row["scenario"]} battle {row["battle"]} ({row["area"]}): {col} "{s}" is not a song id')
    return v


def rows(path=None):
    """the CSV's rows, the ids as numbers: original, revised, scene_row, front (0 for none), battle"""
    out = []
    with open(path or CSV, encoding='utf-8', newline='') as f:
        for r in csv.DictReader(f):
            r = dict(r)
            r['original'], r['revised'] = _id(r['original'], r, 'original'), _id(r['revised'], r, 'revised')
            r['scene_row'], r['front'] = int(r['scene_row']), int(r['front'] or 0)
            if r['revised'] not in IDS:
                raise Refused(f'{r["scenario"]} battle {r["battle"]} ({r["area"]}): the revised song {r["revised"]:#04x} is not one this '
                              f'build has (0x01-0x47)')
            out.append(r)
    return out


def garvin_switch(path=None):
    """'RS_GARVIN_SONG=N' when the CSV's code row (S2 battle 28, inside the tank after Mad Garvin arrives) names another song than the
    original's, else None (the C's own 0x09)"""
    for r in rows(path):
        if r['source'] == 'code' and r['scenario'] == 'S2' and r['battle'] == '28':
            return f'{GARVIN}={r["revised"]}' if r['revised'] != GARVIN_ORIGINAL else None
    return None


def changes(scen, path=None):
    """[(row, kind, front, original, revised)] of SCEN's CSV rows that change a table: kind 'row' or 'front'"""
    return [(r['scene_row'], r['source'], r['front'], r['original'], r['revised']) for r in rows(path)
            if r['scenario'] == scen and r['source'] in ('row', 'front') and r['revised'] != r['original']]


def _effective(m, front):
    """the song a front shows from its entry's music bytes M (0: front 1's, then none)"""
    return m[front - 1] or m[0]


def apply(scen, get_row, set_row, get_front, set_front, path=None):
    """SCEN's changes through the accessors: get_row(r) / set_row(r, v) the scene table row r's +8; get_front(scene) -> the 4
    music bytes of the scene's front entry (None: no entry) / set_front(scene, [4 bytes]). -> report lines. Refused when a target
    isn't what the CSV's `original` says"""
    rep, by_scene = [], {}
    for r in rows(path):
        if r['scenario'] == scen: by_scene.setdefault((r['scene_row'], r['source']), []).append(r)
    n_row = n_front = 0
    for (row, source), rs in sorted(by_scene.items()):
        if source == 'row':
            for r in rs:
                cur = get_row(row)
                if cur != r['original']:
                    raise Refused(f'{scen} battle {r["battle"]} (scene {row}): the table holds {cur:#04x}, the CSV says {r["original"]:#04x}')
                if r['revised'] != cur:
                    set_row(row, r['revised']); n_row += 1
                    rep.append(f'{scen} battle {r["battle"]} {r["place"]}: {cur:#04x} -> {r["revised"]:#04x}')
        elif source == 'front':
            m = get_front(row)
            if m is None:
                raise Refused(f'{scen} battle {rs[0]["battle"]} (scene {row}): no front table entry for the CSV\'s front rows')
            for r in rs:
                cur = _effective(m, r['front'])
                if cur != r['original']:
                    raise Refused(f'{scen} battle {r["battle"]} ({r["area"]}, front {r["front"]}): the front table holds {cur:#04x}, '
                                  f'the CSV says {r["original"]:#04x}')
            if any(r['revised'] != r['original'] for r in rs):
                new = list(m)
                for r in rs: new[r['front'] - 1] = r['revised']        # (explicit, so a 0 that took front 1's no longer drifts)
                set_front(row, new); n_front += 1
                rep.append(f'{scen} battle {rs[0]["battle"]} {rs[0]["place"]}: fronts ' + ', '.join(
                    f'{r["front"]} {r["original"]:#04x} -> {r["revised"]:#04x}' for r in rs if r['revised'] != r['original']))
    rep.insert(0, f'Revised Soundtrack ({scen}): {n_row} scene rows and {n_front} front entries changed (data/music/battle_music.csv)')
    return rep


def apply_bank(scen, bank, path=None):
    """a port bank (scenes.json banks[n]: 'rows' with 'music' as '0x1F', 'fronts' with 'music' lists) in place -> report lines"""
    fronts = {e['scene']: e for e in bank.get('fronts', [])}

    def set_row(r, v): bank['rows'][r]['music'] = f'0x{v:X}'

    def set_front(s, m): fronts[s]['music'] = list(m)
    return apply(scen, lambda r: int(bank['rows'][r]['music'], 16), set_row,
                 lambda s: list(fronts[s]['music']) if s in fronts else None, set_front, path)


def apply_s3(x2, path=None):
    """S3's X002.BIN (a bytearray, loaded at 0x0602A000) in place -> report lines: the scene table's rows and the front table's entries"""
    def at(a): return a - S3_BASE
    scenes = {struct.unpack_from('>I', x2, at(S3_FRONTS) + 40 * k)[0]: at(S3_FRONTS) + 40 * k for k in range(S3_NFRONTS)}

    def set_row(r, v): struct.pack_into('>h', x2, at(S3_ROWS) + 16 * r + 8, v)

    def set_front(s, m): x2[scenes[s] + 4:scenes[s] + 8] = bytes(m)
    return apply('S3', lambda r: struct.unpack_from('>h', x2, at(S3_ROWS) + 16 * r + 8)[0], set_row,
                 lambda s: list(x2[scenes[s] + 4:scenes[s] + 8]) if s in scenes else None, set_front, path)


def main(argv):
    work = os.environ.get('SF3_WORK') or os.path.join(os.path.dirname(ROOT), '..', 'Work')
    import json
    rs = rows()
    print(f'{len(rs)} rows; changes: ' + ', '.join(f'{s} {len(changes(s))}' for s in ('S1', 'S2', 'S3', 'PD')) + f'; Garvin switch {garvin_switch()}')
    if argv[:1] == ['check']:
        x2 = bytearray(open(os.path.join(work, 'S3', 'X002.BIN'), 'rb').read())
        print('\n'.join(apply_s3(x2)))
        for s, d in (('S1', 'S1bank'), ('S2', 'S2bank'), ('PD', 'PDbank')):
            j = json.load(open(os.path.join(work, 'port', d, 'scenes.json'), encoding='utf-8'))
            print('\n'.join(apply_bank(s, list(j['banks'].values())[0])))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
