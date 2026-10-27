"""Item randomizer for the four discs (S1, S2, S3, PD, with or without the translation; checked in game on
S3 only): items are replaced only by items of the same pool (a CSV you edit), and the result is a
patch-wizard mod folder like s3_swap.py's (docs/RANDOMIZER.md, "Items").

    python -I s3_items.py pools IMAGE.bin OUT.csv
        every item with a default pool (rules below); edit the pool column, add pools as you like
    python -I s3_items.py list IMAGE.bin POOLS.csv OUT.csv
        every item placement on the disc: kind, file, where, item, pool
    python -I s3_items.py make IMAGE.bin POOLS.csv OUT_DIR [--seed N] [--mode shuffle|random]
                               [--sources chest,locked,barrel,held,drop,shop,deal,haggle] [--title T]
        the mod folder (OUT_DIR/T) and OUT_DIR/spoiler.csv

Placements (scenario.py has the tables of each disc; item_catalog.py lists them for reading):
  chest, locked   every X1 scene's talk table (header +0x0C, 12-byte rows {u32 key, u16 flag, u16 0,
                  u16 action, u16 item}; action 0x100 a chest, 0x101 a locked chest that only enemies
                  (the ruins' thieves) open; ended by 0xFFFF). Rows that share a flag are one pickup (a
                  battle and a room on one map, a spot seen from several sides) and always get the same
                  item. Gold rows (0x200) are left alone.
  barrel, held    battle placement slots (docs/BATTLE_TABLES.md): +6 the item a barrel (monster 0x5F)
                  holds, or any other enemy holds and drops.
  drop            X019 monster records: +58, the item a defeated monster drops.
  shop            X023's shop lists (u32 items, 0 ends).
  deal            X023's deal lists (S3 and PD: a u32 game flag first; then u32 items, 0 ends).
  haggle          X023's haggle prizes ({u32 item, u32 flag} pairs, item 0 ends; list 0 points at shop
                  list 0 and is left alone).
Not touched: items story scripts hand over in code, monsters' own weapons and items, and the
characters' starting kit (the character randomizer's CSV holds those).

Modes: shuffle (default) deals the found items (chest, locked, barrel, held, drop) of each pool out
again, so every pool keeps its counts; random draws each found item from its pool's members. Shop,
deal and haggle lists always draw from the pool's members, without repeats inside one list.
"""
import os, sys, csv, struct, random, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'text'))
from s3_swap import Disc, Mod
import scenario
from scenario import Game, FOUND, STORE, Placement

FIXED = 'Fixed'
MAP_NAMES = ('Map',)                    # the ruin maps: story battles check the force carries them

u16 = lambda d, o: struct.unpack_from('>H', d, o)[0]
u32 = lambda d, o: struct.unpack_from('>I', d, o)[0]


def game_of(disc):
    return disc if isinstance(disc, Game) else Game(disc)


# ---- items ----------------------------------------------------------------------------------------
def item_table(disc):
    """[{id, name, type, type_name, price, flags}] of the disc's items (S3: 300)"""
    return game_of(disc).items()


def default_pool(it):
    t, p, f = it['type'], it['price'], it['flags']
    if it['id'] == 0 or t == 0 or p == 0 or f & 0x28 or it['name'].endswith(MAP_NAMES):
        return FIXED                     # placeholders, story/quest items (0x20), cursed-on items (0x08), maps
    if t == 1:
        if f & 0x04: return 'Healing' if p < 500 or it['name'] in ('Potion', 'Goddess Tear', 'Healing Rain', 'Light of Hope')             else 'Booster'
        return 'Mithril' if f & 0x80 else FIXED
    if 0x0A <= t <= 0x5A:
        return 'Weapon T1' if p < 1000 else 'Weapon T2' if p < 5000 else 'Weapon T3' if p < 15000 else 'Weapon T4'
    return 'Accessory T1' if p < 3000 else 'Accessory T2'


def write_pools(items, path):
    with open(path, 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f)
        w.writerow(['id', 'name', 'type', 'price', 'flags', 'pool'])
        for it in items:
            w.writerow([f'0x{it["id"]:03X}', it['name'], it['type_name'], it['price'], f'0x{it["flags"]:02X}', default_pool(it)])


def read_pools(path, n_items=512):
    """{item id: pool}; an empty pool or "Fixed" keeps the item where it is and out of every draw"""
    out = {}
    for row in csv.DictReader(open(path, encoding='utf-8-sig')):
        i = int(row['id'], 0)
        if not 0 <= i < n_items: raise SystemExit(f'{path}: item id {row["id"]} out of range')
        out[i] = (row.get('pool') or '').strip() or FIXED
    return out


# ---- placements -----------------------------------------------------------------------------------
def placements(disc):
    """every item placement the randomizer can move (scenario.placements, without gold)"""
    return scenario.placements(game_of(disc))


# ---- randomizing ----------------------------------------------------------------------------------
def randomize(pls, pool_of, seed, mode='shuffle', sources=FOUND + STORE):
    """{(file, off): new item} and the spoiler rows"""
    rng = random.Random(seed)
    members = collections.defaultdict(list)
    for i, pool in sorted(pool_of.items()):
        if pool != FIXED: members[pool].append(i)
    movable = [pl for pl in pls if pl.kind in sources and pool_of.get(pl.item, FIXED) != FIXED]
    new, log = {}, []

    groups = collections.OrderedDict()          # found items: one draw per group
    for pl in movable:
        if pl.kind in FOUND: groups.setdefault(pl.group, []).append(pl)
    by_pool = collections.defaultdict(list)
    for g, lst in groups.items(): by_pool[pool_of[lst[0].item]].append(g)
    for pool, gs in sorted(by_pool.items()):
        if mode == 'shuffle':
            deck = [groups[g][0].item for g in gs]; rng.shuffle(deck)
        else:
            deck = [rng.choice(members[pool]) for _ in gs]
        for g, item in zip(gs, deck):
            for pl in groups[g]: new[(pl.file, pl.off)] = item

    lists = collections.OrderedDict()           # store lists: no repeats inside one list
    for pl in movable:
        if pl.kind in STORE: lists.setdefault(pl.where.rsplit(' item ', 1)[0], []).append(pl)
    for key, lst in lists.items():
        taken = {pl.item for pl in pls if pl.where.startswith(key + ' ') and pool_of.get(pl.item, FIXED) == FIXED}
        for pl in lst:
            choices = [i for i in members[pool_of[pl.item]] if i not in taken] or members[pool_of[pl.item]]
            item = rng.choice(choices); taken.add(item); new[(pl.file, pl.off)] = item

    for pl in pls:
        if (pl.file, pl.off) in new:
            log.append((pl.kind, pl.file, pl.where, pl.item, new[(pl.file, pl.off)], pool_of.get(pl.item, FIXED)))
    return new, log


def apply(disc, pls, new, mod=None):
    disc = disc.disc if isinstance(disc, Game) else disc
    mod = mod or Mod(disc)
    for pl in pls:
        if (pl.file, pl.off) not in new: continue
        d = disc.read(pl.file); item = new[(pl.file, pl.off)]
        if pl.size == 2:
            mod.put(pl.file, pl.off, struct.pack('>H', (u16(d, pl.off) & ~0x1FF) | item))
        else:
            mod.put(pl.file, pl.off, struct.pack('>I', (u32(d, pl.off) & ~0x1FF) | item))
    return mod


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    a1 = sub.add_parser('pools'); a1.add_argument('image'); a1.add_argument('out')
    a2 = sub.add_parser('list'); a2.add_argument('image'); a2.add_argument('pools'); a2.add_argument('out')
    a3 = sub.add_parser('make'); a3.add_argument('image'); a3.add_argument('pools'); a3.add_argument('out')
    a3.add_argument('--seed', type=int, default=1); a3.add_argument('--mode', choices=['shuffle', 'random'], default='shuffle')
    a3.add_argument('--sources', default=','.join(FOUND + STORE)); a3.add_argument('--title', default=None)
    a = ap.parse_args()
    disc = Game(Disc(a.image))
    items = item_table(disc)
    nm = lambda i: f'{i:#05x} {items[i]["name"]}'
    if a.cmd == 'pools':
        write_pools(items, a.out)
        c = collections.Counter(default_pool(it) for it in items)
        print(f'{len(items)} items -> {a.out}; pools:', ', '.join(f'{k} {v}' for k, v in sorted(c.items())))
        return
    pool_of = read_pools(a.pools, len(items))
    pls = placements(disc)
    if a.cmd == 'list':
        with open(a.out, 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f); w.writerow(['kind', 'file', 'where', 'item', 'pool'])
            for pl in pls: w.writerow([pl.kind, pl.file, pl.where, nm(pl.item), pool_of.get(pl.item, FIXED)])
        c = collections.Counter(pl.kind for pl in pls)
        print(f'{len(pls)} placements -> {a.out}:', ', '.join(f'{k} {v}' for k, v in c.items()))
        return
    sources = tuple(s.strip() for s in a.sources.split(',') if s.strip())
    bad = [s for s in sources if s not in FOUND + STORE]
    if bad: raise SystemExit(f'unknown sources {bad}; choose from {FOUND + STORE}')
    new, log = randomize(pls, pool_of, a.seed, a.mode, sources)
    mod = apply(disc.disc, pls, new)
    title = a.title or f'{disc.tag} item randomizer seed {a.seed}'
    mod.write(a.out, title, f'Items replaced within pools ({a.mode}, seed {a.seed}; {", ".join(sources)}).', disc.c['product'])
    with open(os.path.join(a.out, 'spoiler.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f); w.writerow(['kind', 'file', 'where', 'was', 'now', 'pool'])
        for kind, fn, where, old, newi, pool in log: w.writerow([kind, fn, where, nm(old), nm(newi), pool])
    changed = sum(1 for r in log if r[3] != r[4])
    print(f'{len(log)} placements in play, {changed} changed; mod: {os.path.join(a.out, title)}; spoiler: {os.path.join(a.out, "spoiler.csv")}')
    print('\n'.join(mod.rep))


if __name__ == '__main__':
    main()
