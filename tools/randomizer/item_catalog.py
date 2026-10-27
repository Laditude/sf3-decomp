"""Every item placement of the four discs in one CSV for people to read: chests, locked chests, gold,
barrels, items enemies hold, monster drops, shops, deals and haggle prizes, with the item's name, type
and price, the place, map file, scene file and battle (docs/RANDOMIZER.md, "All-scenario item list").

    python -I item_catalog.py OUT.csv [IMAGE ...]

IMAGEs default to the four translated discs (tools/text/x5lib.py DISCS: S1, S2, S3, PD); each one's
scenario is told by its battle files. The CSV is game data: keep it out of the repository.

Columns: scenario; kind; item_id, item, item_type, price (gold rows: the amount); location (the scene's
place names; for drops the battles the monster fights in, for shops the towns that open the list); map
(MPD files of the scene's rows); scene (X1 file); battle; detail; monster; flag (the game flag that marks
it taken, opened or offered); file and offset (the bytes that hold it).
"""
import os, sys, csv, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'text'))
import x5lib
from s3_swap import Disc
from scenario import Game, placements, ORDER, s16

KIND_ORDER = ('chest', 'locked', 'gold', 'barrel', 'held', 'drop', 'shop', 'deal', 'haggle')
COLUMNS = ('scenario', 'kind', 'item_id', 'item', 'item_type', 'price', 'location', 'map', 'scene', 'battle',
           'detail', 'monster', 'flag', 'file', 'offset')


def battle_no(x1):
    return x1[5:-4] if x1 and x1.startswith('X1BTL') else ''


def rows_for(game):
    items = game.items()
    fights = collections.defaultdict(list)          # monster -> battles it is placed in
    for x1 in game.battles():
        d = game.read(x1)
        for t, i, s in game.slots(x1, d):
            m = s16(d, s)
            if m >= 0 and s16(d, s + 2) != -1 and battle_no(x1) not in fights[m]: fights[m].append(battle_no(x1))
    towns = game.shop_towns()
    out = []
    for pl in placements(game, gold=True):
        it = items[pl.item] if pl.kind != 'gold' and pl.item < len(items) else None
        place = mpd = ''
        if pl.scene:
            place, mpd = game.where(pl.scene)
            if not game.rows_of(pl.scene): place = '(no scene table row: unused file)'
        mon = f'{pl.monster:#04x} {game.monster_name(pl.monster)}' if pl.monster is not None else ''
        if pl.kind in ('chest', 'locked', 'gold'):
            typ, n = pl.list
            detail = f'spot {n} (object {typ:#x})' + (', opened only by enemies' if pl.kind == 'locked' else '')
        elif pl.kind in ('barrel', 'held'):
            detail = pl.where.split(' ', 1)[1]
        elif pl.kind == 'drop':
            detail = 'dropped when defeated'
            place = ', '.join(f'Battle {b}' for b in fights.get(pl.monster, [])) or 'not placed in any battle'
        else:
            k = pl.list
            opened = towns.get(k, [])
            opened = opened or towns.get(k + 20, []) if pl.kind != 'shop' else opened
            label = ', '.join(f'{kind} {sid} in {x1}' for kind, sid, x1 in opened)
            nth = int(pl.where.split(' item ')[1].split(' ')[0]) + 1
            detail = f'{pl.kind} list {k}, entry {nth}' + (f'; opened as {label}' if label else '; no scene opens it')
            place = game.town_of(k) or (game.town_of(k + 20) if pl.kind != 'shop' else '')
        out.append(dict(scenario=game.tag, kind=pl.kind, item_id=f'{pl.item:#05x}' if it else '',
                        item=it['name'] if it else f'{pl.item} gold', item_type=it['type_name'] if it else 'Gold',
                        price=it['price'] if it else '', location=place, map=mpd, scene=pl.scene or '',
                        battle=battle_no(pl.scene), detail=detail, monster=mon,
                        flag=f'{pl.flag:#05x}' if pl.flag is not None else '', file=pl.file, offset=f'{pl.off:#x}'))
    out.sort(key=lambda r: (KIND_ORDER.index(r['kind']), r['scene'] or r['file'], int(r['offset'], 16)))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('out'); ap.add_argument('images', nargs='*')
    a = ap.parse_args()
    images = a.images or [x5lib.DISCS[t] for t in ORDER]
    games = sorted((Game(Disc(p)) for p in images), key=lambda g: ORDER.index(g.tag))
    with open(a.out, 'w', newline='', encoding='utf-8-sig') as f:
        w = csv.DictWriter(f, COLUMNS); w.writeheader()
        for g in games:
            rows = rows_for(g)
            w.writerows(rows)
            c = collections.Counter(r['kind'] for r in rows)
            print(f'{g.tag}: {len(rows)} rows (' + ', '.join(f'{k} {c[k]}' for k in KIND_ORDER if c[k]) + ')')
    print('->', a.out)


if __name__ == '__main__':
    main()
