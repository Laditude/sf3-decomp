"""S2's identity table (30 Nov 2026, O179): which project row each of Scenario 2's records is, by the record's own id and
not by its name. The same as s1_identity.py, for the Japanese S2 disc.

    python -I tools/data/s2_identity.py MERGED_DIR      write data/registry/s2_identity.json from a merged-tables folder
                                                        made with the translated trio (the S2_id columns)

The merge matched S2's specials, spells, classes and characters to S3's by NAME. The original Japanese S2 and S3 discs name
them unlike the translations do, so a name match gave S1-only class rows other specials than S2's (the specials block's
"character 3: class 0x71 carries other specials than its other classes"). Ids are the engine's: this table says, for each S2
id, the project id the name match gives on the translated disc; merge.py takes S2's rows by it, whatever the disc's names.
The table holds ids only, no text.
"""
import os, sys, csv, json
HERE = os.path.dirname(os.path.abspath(__file__))
REGISTRY = os.path.join(HERE, '..', '..', 'data', 'registry', 's2_identity.json')
TABLES = ('spells', 'specials', 'classes')      # merged table -> idmap's name (characters keep S2's CANON map, items the registry)


def make(merged, out=REGISTRY):
    res = {}
    for t in TABLES:
        d = {}
        for r in csv.DictReader(open(os.path.join(merged, t + '.csv'), encoding='utf-8-sig', newline='')):
            for x in (r.get('S2_id') or '').split():
                d[int(x, 0)] = int(r['sf3sync_id'], 0)
        res[t] = d
    json.dump({t: {f'{k:#x}': f'{v:#x}' for k, v in sorted(d.items())} for t, d in res.items()},
              open(out, 'w', newline='\n'), indent=0)
    return res


def load():
    """{table: {S2 id: project id}}"""
    p = os.path.normpath(REGISTRY)
    if not os.path.exists(p): return {}
    return {t: {int(k, 0): int(v, 0) for k, v in d.items()} for t, d in json.load(open(p)).items()}


if __name__ == '__main__':
    print({t: len(d) for t, d in make(sys.argv[1]).items()})
