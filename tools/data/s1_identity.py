"""S1's identity table (28 Nov 2026, SF3PC request 42): which project row each of Scenario 1's records is, by the record's
own id and not by its name.

    python -I tools/data/s1_identity.py MERGED_DIR      write data/registry/s1_identity.json from a merged-tables folder
                                                        made with a translated S1 image (the S1_id columns)

The merge (merge.py) used to match S1's items, spells, specials, classes, characters and enemy types to the other discs' by
NAME. The translated S1 image names them as S2 and S3 do; the original US disc names them its own way (Mesmer Arrow for
Hypno Arrow, Swordsman for Hero, 89 items, 116 enemy records ...), so a name match made new project rows for them (the
specials block's "character 4: class 0x71 carries other specials than its other classes") and dropped S1 items from the
characters' gear. The ids are the engine's: the table says, for each S1 id, the project id the name match gives on the
translated image; merge.py takes S1's rows by it, whatever the disc's names. The table holds ids only, no text.
"""
import os, sys, csv, json
HERE = os.path.dirname(os.path.abspath(__file__))
REGISTRY = os.path.join(HERE, '..', '..', 'data', 'registry', 's1_identity.json')
TABLES = ('items', 'spells', 'specials', 'classes', 'characters', 'monster_types')   # merged table -> idmap's name below
IDMAP = {'monster_types': 'monsters'}


def make(merged, out=REGISTRY):
    res = {}
    for t in TABLES:
        d = {}
        for r in csv.DictReader(open(os.path.join(merged, t + '.csv'), encoding='utf-8-sig', newline='')):
            for x in (r.get('S1_id') or '').split():
                d[int(x, 0)] = int(r['sf3sync_id'], 0)
        res[IDMAP.get(t, t)] = d
    json.dump({t: {f'{k:#x}': f'{v:#x}' for k, v in sorted(d.items())} for t, d in res.items()},
              open(out, 'w', newline='\n'), indent=0)
    return res


def load():
    """{table (as idmap names it): {S1 id: project id}}"""
    p = os.path.normpath(REGISTRY)
    if not os.path.exists(p): return {}
    return {t: {int(k, 0): int(v, 0) for k, v in d.items()} for t, d in json.load(open(p)).items()}


if __name__ == '__main__':
    print({t: len(d) for t, d in make(sys.argv[1]).items()})
