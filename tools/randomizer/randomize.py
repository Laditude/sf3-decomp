"""The SF3 randomizer, v1 (docs/RANDOMIZER.md "v1"): characters, items and enemies replaced within pools you edit
as CSV files, written as a patched copy of your own disc (unmodded, or translated with any patch-wizard options).

    python -I randomize.py init DISC.cue OUT_DIR
        writes the pool files for that disc into OUT_DIR: characters.csv, classes.csv, items.csv, enemies.csv
    python -I randomize.py make DISC.cue OUT_PREFIX [--seed N] [--mode random|class|scenario]
                                [--pools DIR] [--draw POOL,...] [--no-items] [--no-enemies] [--no-names]
        writes "OUT_PREFIX (Track 1).bin", "(Track 2).bin", OUT_PREFIX.cue and OUT_PREFIX_spoiler/ (what went
        where); the pool files from --pools (default: the init ones beside OUT_PREFIX, else the defaults)

Characters: every slot of the disc's story (a character with a starting row) gets a character drawn from the
enabled characters of the drawn pools (characters.csv `pool`; --draw, default all), each character once, and the
newcomer plays the slot's part everywhere (cast.py). Modes: random (anyone), class (the newcomer's base class is
in the same class pool as the slot's character's, classes.csv), scenario (the newcomer comes from the same
scenario). Classes and promotion paths don't change: a newcomer brings their own. A slot no draw can fill keeps
its character.

Characters from outside this disc (another scenario's disc, Shining the Holy Ark, SF1, SF2 ...) come in
characters.csv with `art` naming their art pack (docs/RANDOMIZER.md "Character importer"): listed and pooled, not
yet placed.
"""
import os, sys, csv, random, argparse, tempfile, shutil, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
from s3_swap import Disc, Mod
import cast as castlib
import scenario

ORIGIN = 'Shining Force III'
CLASS_NAMES = {'S1': 0x19C, 'S2': 0x19F, 'S3': 0x19F, 'PD': 0x19F}   # class k's name: string base + k


def track1(cue):
    if cue.lower().endswith('.bin'): return cue
    d = os.path.dirname(os.path.abspath(cue))
    return os.path.join(d, next(ln.split('"')[1] for ln in open(cue, encoding='utf-8') if ln.startswith('FILE')))


def force(c):
    """the scenario a character comes from (their force): S3 holds Julian (7), Gracia (31) and Donhort (32)"""
    if c in (7, 31, 32): return 'S3'
    return 'S1' if c < 20 else 'S2' if c < 40 else 'PD' if c == 59 else 'S3'


def tier(cls): return 2 if cls > 71 else 1 if cls > 31 else 0


class Catalogue:
    """the disc's characters and classes as pool rows"""
    def __init__(self, disc):
        self.disc, self.t, self.game = disc, castlib.Tables(disc), scenario.Game(disc)

    def base_class(self, c):
        return min(r[1] for r in self.t.stats(c))

    def class_name(self, cls):
        return self.game.text(CLASS_NAMES[self.t.tag] + cls)

    def key(self, c):
        """a character's key in the pool files: S3's id (S2's Julian is 31 on its disc, SF3:7)"""
        return f'SF3:{self.t.canon(c)}'

    def disc_id(self, key):
        c = int(key.split(':')[1], 0)
        return next((d for d, k in self.t.c['canon'].items() if k == c), c)

    def name(self, c):
        return self.game.text(self.t.c['name_base'] + c)

    def characters(self):
        out = []
        for c in self.t.cast():
            b = self.base_class(c)
            out.append(dict(key=self.key(c), name=self.name(c), origin=ORIGIN, scenario=force(self.t.canon(c)),
                            cls=f'{b:#04x}', class_name=self.class_name(b), pool=ORIGIN, enabled='yes', art='disc',
                            notes=''))
        return out

    def classes(self):
        seen = sorted({r[1] for c in self.t.cast() for r in self.t.stats(c)})
        return [dict(cls=f'{k:#04x}', name=self.class_name(k), tier=tier(k),
                     pool=self.class_name(k) if tier(k) == 0 else '') for k in seen]


CHAR_COLS = ['key', 'name', 'origin', 'scenario', 'cls', 'class_name', 'pool', 'enabled', 'art', 'notes']
CLASS_COLS = ['cls', 'name', 'tier', 'pool']


def write_csv(path, cols, rows, head=None):
    with open(path, 'w', newline='', encoding='utf-8') as f:
        w = csv.DictWriter(f, fieldnames=cols); w.writeheader(); w.writerows(rows)


def read_csv(path):
    with open(path, newline='', encoding='utf-8-sig') as f: return list(csv.DictReader(f))


def num(v): return int(str(v).strip(), 0)


def plan_characters(cat, chars, classes, mode, draw, rng):
    """{slot: character id} (this disc's characters; others are listed, not placed yet) and a log"""
    slots = cat.t.cast()
    pool_of_class = {num(r['cls']): (r.get('pool') or '').strip() for r in classes}
    rows = {r['key']: r for r in chars}
    log = []
    cands = []
    for r in chars:
        if r.get('enabled', 'yes').strip().lower() not in ('yes', 'y', '1', 'true'): continue
        if draw and r['pool'].strip() not in draw: continue
        if r['key'].startswith('SF3:') and (r.get('art') or 'disc').strip() == 'disc':
            c = cat.disc_id(r['key'])
            if c in slots: cands.append(c); continue
        log.append(f'{r["key"]} {r["name"]}: not placed (characters from outside this disc come with their art packs: not yet)')
    slot_row = {c: rows.get(cat.key(c), {}) for c in slots}
    cand_row = {c: rows[cat.key(c)] for c in cands}

    def fits(slot, c):
        if not cat.t.can_take(slot, c): return False   # the newcomer has every sprite the slot shows on this disc
        if mode == 'random': return True
        if mode == 'scenario':
            return cand_row[c]['scenario'].strip() == (slot_row[slot].get('scenario') or force(cat.t.canon(slot))).strip()
        a = pool_of_class.get(num(cand_row[c]['cls']), '') or cand_row[c]['class_name']
        b = pool_of_class.get(cat.base_class(slot), '') or cat.class_name(cat.base_class(slot))
        return a == b
    # a random maximum matching (Kuhn's algorithm on shuffled lists): every slot that can be filled is
    order = list(slots); rng.shuffle(order)
    adj = {s: [c for c in cands if fits(s, c)] for s in order}
    for s in order: rng.shuffle(adj[s])
    owner = {}

    def augment(s, seen):
        for c in adj[s]:
            if c in seen: continue
            seen.add(c)
            if c not in owner or augment(owner[c], seen): owner[c] = s; return True
        return False
    for s in order: augment(s, set())
    new_of = {s: c for c, s in owner.items()}
    empty = [s for s in slots if s not in new_of]
    free = [c for c in slots if c not in owner]          # this disc's characters placed nowhere
    for s in list(empty):                                # a slot nobody fits keeps its character when it's free
        if s in free:
            new_of[s] = s; empty.remove(s); free.remove(s); log.append(f'slot {s}: no character fits ({mode}); keeps its own')
    # its character went elsewhere: one of those left over who has its sprites (a second matching, any mode)
    rng.shuffle(free)
    adj.update({s: [c for c in free if cat.t.can_take(s, c)] for s in empty})
    owner = {}
    for s in empty: augment(s, set())
    for c, s in owner.items():
        new_of[s] = c; log.append(f'slot {s}: no character fits ({mode}); gets {c}, left over')
    if len(new_of) != len(slots):
        raise SystemExit(f'no placement fills slots {sorted(set(slots) - set(new_of))}: their sprites only their own have')
    return new_of, log


def write_image(cue, mod, out_prefix):
    sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
    import build_disc
    tmp = tempfile.mkdtemp(prefix='sf3rando_')
    try:
        files = {n: bytes(b) for n, b in mod.new.items()}
        files.update({n: bytes(b) for n, b in mod.whole.items()})
        rep = {}
        for n, data in files.items():
            if data == mod.disc.read(n): continue
            p = os.path.join(tmp, n); open(p, 'wb').write(data); rep[n] = p
        os.makedirs(os.path.dirname(os.path.abspath(out_prefix)) or '.', exist_ok=True)
        build_disc.build(cue, out_prefix, rep, {})
        return sorted(rep)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def cmd_init(a):
    disc = Disc(track1(a.disc)); cat = Catalogue(disc)
    os.makedirs(a.out, exist_ok=True)
    write_csv(os.path.join(a.out, 'characters.csv'), CHAR_COLS, cat.characters())
    write_csv(os.path.join(a.out, 'classes.csv'), CLASS_COLS, cat.classes())
    import s3_items, s3_enemies
    s3_items.write_pools(s3_items.item_table(cat.game), os.path.join(a.out, 'items.csv'))
    if cat.game.tag == 'S3':
        s3_enemies.write_pools(s3_enemies.Monsters(cat.game), os.path.join(a.out, 'enemies.csv'))
    print(f'{cat.game.tag}: pool files in {a.out}: characters.csv ({len(cat.t.cast())} characters), classes.csv, items.csv'
          + (', enemies.csv' if cat.game.tag == 'S3' else ''))


def cmd_make(a):
    disc = Disc(track1(a.disc)); cat = Catalogue(disc); game = cat.game
    pools = a.pools or os.path.dirname(os.path.abspath(a.out))
    path = lambda n: os.path.join(pools, n)
    chars = read_csv(path('characters.csv')) if os.path.exists(path('characters.csv')) else cat.characters()
    classes = read_csv(path('classes.csv')) if os.path.exists(path('classes.csv')) else cat.classes()
    rng = random.Random(a.seed)
    draw = {x.strip() for x in a.draw.split(',')} if a.draw else None
    new_of, log = plan_characters(cat, chars, classes, a.mode, draw, rng)
    mod = Mod(disc)
    names = {cat.disc_id(r['key']): r['name'] for r in chars if r['key'].startswith('SF3:')}
    spoil = os.path.abspath(a.out) + '_spoiler'; os.makedirs(spoil, exist_ok=True)
    with open(os.path.join(spoil, 'characters.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f); w.writerow(['slot', 'was', 'now'])
        for p in sorted(new_of): w.writerow([p, names.get(p, p), names.get(new_of[p], new_of[p])])
    if not a.no_items:
        import s3_items
        items = s3_items.item_table(game)
        pool_of = s3_items.read_pools(path('items.csv'), len(items)) if os.path.exists(path('items.csv')) else \
            {i: s3_items.default_pool(it) for i, it in enumerate(items)}
        pls = s3_items.placements(game)
        new, ilog = s3_items.randomize(pls, pool_of, a.seed, 'shuffle', s3_items.FOUND + s3_items.STORE)
        s3_items.apply(disc, pls, new, mod)
        with open(os.path.join(spoil, 'items.csv'), 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f); w.writerow(['kind', 'file', 'where', 'was', 'now', 'pool'])
            for kind, fn, where, old, newi, pool in ilog:
                w.writerow([kind, fn, where, items[old]['name'], items[newi]['name'], pool])
    if not a.no_enemies and game.tag == 'S3':
        import s3_enemies
        mons = s3_enemies.Monsters(game)
        epools = s3_enemies.read_pools(path('enemies.csv'), mons) if os.path.exists(path('enemies.csv')) else \
            {m: s3_enemies.default_pool(mons, m) for m in range(mons.n)}
        for m, (c, _) in castlib.enemy_versions(disc, cat.t).items():   # they follow the character randomizer
            if new_of.get(c, c) != c: epools[m] = (s3_enemies.FIXED, s3_enemies.BATTLE)
        plan = s3_enemies.Plan(game, mons, epools, a.seed).run()
        s3_enemies.apply(game, plan, mod)
        with open(os.path.join(spoil, 'enemies.csv'), 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f); w.writerow(['battle', 'was', 'units', 'now', 'pool', 'scope'])
            w.writerows(s3_enemies.spoiler(game, plan))
    # characters last: their sheet edits go on the sheets the enemy randomizer rebuilt
    castlib.place(disc, cat.t, new_of, names=a.names, mod=mod)
    open(os.path.join(spoil, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(log + mod.rep) + '\n')
    files = write_image(a.disc, mod, a.out)
    moved = sum(1 for p, s in new_of.items() if p != s)
    print(f'seed {a.seed}, mode {a.mode}: {moved} of {len(new_of)} slots have a new character; {len(files)} files '
          f'changed; spoiler: {spoil}')
    for line in log: print(' ', line)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    i = sub.add_parser('init'); i.add_argument('disc'); i.add_argument('out')
    m = sub.add_parser('make'); m.add_argument('disc'); m.add_argument('out')
    m.add_argument('--seed', type=int, default=1); m.add_argument('--mode', choices=['random', 'class', 'scenario'], default='random')
    m.add_argument('--pools'); m.add_argument('--draw')
    m.add_argument('--no-items', action='store_true'); m.add_argument('--no-enemies', action='store_true')
    m.add_argument('--no-names', dest='names', action='store_false')
    a = ap.parse_args()
    {'init': cmd_init, 'make': cmd_make}[a.cmd](a)


if __name__ == '__main__':
    main()
