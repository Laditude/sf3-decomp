"""Per-scenario disc zones of the all-in-one (30 Nov 2026; DECISIONS.md round 58 LD1: "load time savings are far more valuable than
disc space"; docs/SCENARIO_BANKS.md 16.8, docs/DISC_BUDGET.md).

Why: a scene change of S1 or S2 reads about a dozen files, five of them the base's small shared files (the modules X012 and X021,
the song data, the portraits, ITEM_CG.DAT, CBW*.CHP ...) that lie in S3's block, 100,000-170,000 sectors from the scenario's own data
(a seek is 390-480 ms there, 80-100 ms beside). Each scenario gets a zone: its modules (layout.ORDER_ALL_ZONES), its directory, copies of
the base's small files it reads (HOT) and then its scene data in one run. The copies are second extents of the same bytes, named by
the scenario's own directory records; the root directory (S3) names the originals, so S3 reads exactly what it read. No file's bytes, no
record's size or id changes (the engine finds a file by id in the bank's directory: 1ST's file table and the banks' directory keys
are untouched), only the extent a scenario directory's record names.

space_share.write() calls pick() and the helpers below while it lays the track out; its proof (prove()) then reads every record of
every directory (the copies too) and compares the bytes with the old image's.

The hot lists (zone_hot.json, file names only, no disc content) come from play logs: tools/disc/zone_hot.py regenerates them.
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', '..', 'patches', 'sf3x'))
import build_disc as bd
import layout as LY

HOT = os.path.join(HERE, 'zone_hot.json')
SCENARIOS = ('S1',)       # S2's list stays in zone_hot.json; S2 has no zone (3rd round: its zone cost 1.03 s of seeks in select -> scene 46, see the handover)


def load_hot(path=None):
    """{scenario: [file names]} of the checked-in list (upper case names, as the directories write them)"""
    d = json.load(open(path or HOT, encoding='utf-8'))
    return {k: [n.upper() for n in d[k]] for k in SCENARIOS if k in d}


def name_of(r): return bd.rec_name(r).split(b';')[0].decode('latin1').upper()


def is_data(r): return not (r[25] & 2) and bd.is_file(r) and name_of(r) != 'CDDA2'


MAXSEC = 300


def pick(dirs, hot, resolve, log=print):
    """the files each scenario copies: {scenario: {extent a record names: (source key, sectors)}}. DIRS {key: records}, HOT
    {scenario: names}, RESOLVE(extent) -> (the seg key whose bytes the record reads, its sectors) or None for an extent that is not
    copied (a module whose tables the passes rewrote, a file a rewritten table range lives in, a host of another file). A listed name
    the directory does not hold, or more than MAXSEC sectors (the list is for small files), is skipped and logged."""
    out = {}
    for k, names in hot.items():
        if k not in dirs: continue
        want, got = set(names), {}
        for r in dirs[k][2:]:
            if not is_data(r) or name_of(r) not in want: continue
            e = bd.rec_extent(r)
            g = resolve(e)
            if g is None or g[1] > MAXSEC or (e in got and got[e] != g): continue
            got[e] = g
        found = {name_of(r) for r in dirs[k][2:] if is_data(r) and bd.rec_extent(r) in got}
        if want - found: log(f'  zone {k}: {len(want - found)} listed names not copied (not in its directory, rebuilt by the passes, or too big): ' + ' '.join(sorted(want - found)))
        out[k] = got
    return out


def anchors(recs, k):
    """(first module extent, first scene-data extent) of scenario K from its directory's records (None where it has none)"""
    pc = sc = None
    es = []
    for r in recs[2:]:
        if not is_data(r): continue
        role = LY.role_of(name_of(r), False)[0]
        e = bd.rec_extent(r)
        if role == 'pcore' and name_of(r).startswith('_' + k + 'X'): pc = e if pc is None else min(pc, e)
        elif role == k: es.append(e)
    # a scene record that names a file lying in the base's block (a file the scenario shares with S3, e.g. S2's _2C04CF.CHR at 85,715)
    # is not the start of the scenario's data: with the zone's modules known, only extents after the first module count
    es = [e for e in es if pc is None or e > pc]
    sc = min(es) if es else None
    return pc, sc


def copy_key(k, e): return ('z', k, e)


def insert(seg, k, extents, dir_item, pc, sc):
    """SEG (a list of [lba, sectors, content]) with the scenario's directory item DIR_ITEM put in front of its first module (PC, or
    of its first scene file when it has no module of its own) and the copies of EXTENTS in front of its first scene file (SC).
    -> the sectors the copies add"""
    def at(lba): return next(i for i, x in enumerate(seg) if x[0] == lba)
    i = at(sc if sc is not None else pc) if (sc is not None or pc is not None) else len(seg)
    seg[i:i] = [[copy_key(k, e), n, ('copy', g)] for e, (g, n) in sorted(extents.items())]
    if dir_item is not None:
        j = at(pc) if pc is not None else i
        seg.insert(j, dir_item)
    return sum(n for g, n in extents.values())
