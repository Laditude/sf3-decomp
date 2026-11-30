"""Regenerate the zones' hot lists (tools/disc/zone_hot.json) from read logs: python -I tools/disc/zone_hot.py OUT.json --log SPEC [--log SPEC ...]

SPEC = SCENARIO,LOG.jsonl,IMAGE.cue[,FROM-TO]
  SCENARIO  S1 or S2: the zone the reads count for
  LOG       a CD read log of the emulator run (Work/tmp/load1/run/wrap.py: one JSON record per frame, "f" the frame, "seeks" the
            reads [[fad, distance, ms], ...] of that frame)
  IMAGE     the image the log was recorded on (its directories give the extent a read's address lies in and the names there)
  FROM-TO   only the frames of the log from FROM to TO (a synchronised run that plays S1 and then S2)
A file is listed for a scenario when a read lands in it, the file is in the scenario's directory under a name of the
base disc (the root names the same extent: S3's own file the scenario shares), is not the scenario's own data or module, and is at
most MAXSEC sectors (default 200; the big combat models, the sound and the field data stay where they are: a copy costs its size and
a big file's seek is paid once). The output holds file names only (no disc content); the build (zones.py) copies each listed file
that its scenario directory names.

When the list goes stale: it is a statement of what the scenes read on the images the logs were recorded on. A change that makes a scene
read another small shared file (a new portrait file, a changed scene table, the battle preparation screen's files) leaves that file out of
the zone: the read still works (the original is where it was), it just seeks as before. A listed name the disc no longer has is skipped
with a line in the build log. To refresh: record the story run (S1 from the title to battle 1's victory and the first field scenes) and the
synchronised run (S2's part) on the current all-in-one with Work/tmp/load1/run/wrap.py, then run this tool on the logs and copy the output over
tools/disc/zone_hot.json.
"""
import os, sys, json, collections, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', '..', 'patches', 'sf3x'))
import build_disc as bd
import layout as LY
import zones as ZN

SECTOR, DATA = 2352, 2048


class Dirs:
    """the directories of an image, read from its Track 1 file without loading it"""
    def __init__(self, cue):
        p = os.path.splitext(cue)[0] + ' (Track 1).bin'
        self.f = open(p if os.path.exists(p) else os.path.splitext(cue)[0] + '.bin', 'rb')
        root = self.user(16)[156:190]
        self.recs = {None: bd.records(self, bd.rec_extent(root), bd.rec_size(root))}
        for r in self.recs[None][2:]:
            if r[25] & 2:
                self.recs[ZN.name_of(r)] = bd.records(self, bd.rec_extent(r), bd.rec_size(r))
        self.at = {}                                    # extent -> {dir key: (name, size)}
        for k, rs in self.recs.items():
            for r in rs[2:]:
                if ZN.is_data(r) and bd.rec_size(r): self.at.setdefault(bd.rec_extent(r), {})[k] = (ZN.name_of(r), bd.rec_size(r))
        self.starts = sorted(self.at)
        self.span = {e: max((s + DATA - 1) // DATA for _, s in v.values()) for e, v in self.at.items()}

    def user(self, lba):
        self.f.seek(lba * SECTOR + 16); return self.f.read(DATA)

    def extent_of(self, fad):
        import bisect
        lba = fad - 150
        i = bisect.bisect_right(self.starts, lba) - 1
        if i >= 0 and lba < self.starts[i] + self.span[self.starts[i]]: return self.starts[i]
        return None


def hot(specs, maxsec=200):
    """{scenario: sorted names}"""
    out = collections.defaultdict(collections.Counter)
    for scen, log, cue, rng in specs:
        d = Dirs(cue)
        lo, hi = rng
        for line in open(log, encoding='utf-8'):
            r = json.loads(line)
            if 'jump' in r or not lo <= r['f'] <= hi: continue
            for s in r['seeks']:
                e = d.extent_of(s[0])
                if e is None or scen not in d.at[e]: continue
                n, size = d.at[e][scen]
                root = d.at[e].get(None)
                if root is None or root[0] != n: continue                  # not a name of the base disc
                if LY.role_of(n, False)[0] in ('pcore', 'S1', 'S2') or d.span[e] > maxsec: continue
                out[scen][n] += 1
    return {k: sorted(v) for k, v in out.items()}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('out'); ap.add_argument('--log', action='append', required=True)
    ap.add_argument('--max-sectors', type=int, default=200)
    a = ap.parse_args()
    specs = []
    for s in a.log:
        p = s.split(',')
        rng = tuple(int(x) for x in p[3].split('-')) if len(p) > 3 else (0, 1 << 60)
        specs.append((p[0], p[1], p[2], rng))
    h = hot(specs, a.max_sectors)
    json.dump({'about': 'file names (no disc content) the S1 / S2 zones copy; regenerate with tools/disc/zone_hot.py (see its docstring)',
               **h}, open(a.out, 'w', encoding='utf-8', newline='\n'), indent=0)
    for k, v in sorted(h.items()): print(k, len(v), 'files')


if __name__ == '__main__':
    main()
