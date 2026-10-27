"""The owner's roster sheet (its CSV export, Windows-1252, an en dash for empty) for the randomizer: read it and check
it against the disc; later, build a pack newcomer's rows from it (docs/RANDOMIZER.md "Roster").

    python -I roster.py audit ROSTER.csv DISC.cue OUT.csv

audit writes one row per cell to correct: (Kind, Characters, Column, Sheet, Game, Note). For the 60 Player
characters (SF3XID 0-59) every column the stats rows hold is compared with the disc's rows (S3: X033): base stats,
promotion bonuses and growth figures, classes, luck, move, turns, regen, resistances, element bonuses (X013's table),
Slow and Boost %, movement type, weapon and accessory types, and spells learned. Every row's names and figures are
checked against the game's (class, spell, item, weapon type and movement type names; growth figures). Not compared:
the starting rows (the disc's are S3's own joins, the sheet's the merged campaign's), specials (the owner: some differ
from their standard weapons on purpose), supports, Critical and Counter (zeroed, the engine decides) and the
models/sprites columns.

Stats rows (123 bytes; docs/CLASSES_AUDIT.md, SF3Lib's Stats): per stat (HP, MP, Attack, Defence, Agility) a
promotion byte and a curve of 7 points (levels 1, 5, 10, 12, 14, 17, 30 unpromoted; 1, 5, 10, 15, 20, 30, 99 promoted);
12 spells {level, spell, spell level}; 4 x 3 specials; luck, move, turns, HP and MP regen; resistances Earth, Fire,
Ice, Spark, Wind, Light, Dark; Slow %, Boost %, element bonus row, movement type; weapon and accessory types. The
sheet's base stats are the unpromoted curve's level 1; a promoted curve starts at the unpromoted one's level 10
plus the promotion bonus, an Innovator one at the promoted one's level 20 plus its bonus (the owner's silent levelling).

Growth figures (the X033 editor's, SF3Lib GrowthStats): a whole gain k over a band of n levels is a growth value g
(k << 8 scaled by the band's divide, below); the figure is g >> 8 plus the odds that two random numbers 0..0x7F
and g & 0xFF reach 0x100. Every entry of the owner's Rika-editor table (Work/roster/growth_options.csv, 492) is this
figure; the editor's own display wraps the whole part above 14. It is the sheet's notation for a whole gain: the
audit converts both sides through it (the engine's own mean gain differs from it in some bands).
"""
import os, sys, csv, struct, re, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

STATS = ['HP', 'MP', 'Attack', 'Defence', 'Agility']
U_LEVELS, P_LEVELS = [1, 5, 10, 12, 14, 17, 30], [1, 5, 10, 15, 20, 30, 99]
TIERS = [('U', 'Unpromoted', ''), ('P', 'Promoted', '(P)'), ('I', 'Innovator', '(I)')]
ELEMENTS = ['Earth', 'Fire', 'Ice', 'Spark', 'Wind', 'Light', 'Dark']      # the rows' order
MOVES = {0: 'Unknown', 1: 'Normal', 2: 'Centaur', 3: 'Beast', 4: 'Tank', 5: 'Flying', 6: 'Floating', 7: 'Aquatic',
         8: 'Archer', 9: 'Bowknight', 10: 'Elf', 11: 'Mage', 12: 'Healer'}       # tools/classes/dump_classes.py
CLASS_NAMES, SPELL_NAMES, ITEM_NAMES, TYPE_NAMES = 0x19F, 0x4D2, 0x51C, 0x81B     # S3's text: base + id
ELEMENT_BONUS = 0x6A40          # X013 (0x06080000): 8 bytes a row, Earth .. Dark, 0
TOLERANCE = 0.0006              # the sheet's figures: the editor's, to 3 decimals
LEARN = re.compile(r'^(.+?) (\d+) @ L(\d+)$')
BAND_LEVELS = {False: [4, 5, 2, 2, 3, 13], True: [4, 5, 5, 5, 10, 69]}     # levels in each band (U_LEVELS, P_LEVELS)
# pairs (a, b) of 0..0x7F with a + b + i >= 0x100: of 0x4000, the odds of the extra point for g & 0xFF = i
PLUS_ONE = [sum(max(0, min(128, a + i - 0x80)) for a in range(128)) for i in range(256)]     # b >= 0x100 - i - a


def load(path):
    with open(path, encoding='cp1252', newline='') as f:
        rows = list(csv.DictReader(f))
    for r in rows:
        for k, v in r.items():
            v = (v or '').strip()
            r[k] = '' if v in ('–', '—', '-') else v
    return rows


def number(v):
    """a cell as a number: '1.123', '31.44%' (/ 100), or None"""
    v = (v or '').strip().replace(',', '')
    try:
        return float(v[:-1]) / 100 if v.endswith('%') else float(v)
    except ValueError:
        return None


def growth_value(k, levels):
    """a whole gain k over a band of so many levels as the level-up's growth value (8.8 fixed point a level)"""
    x = k << 8
    return {2: x >> 1, 3: x * 0x100 // 0x300, 4: x >> 2, 5: (x * 0x100 // 0x280) >> 1, 10: (x * 0x100 // 0x280) >> 2,
            13: (x * 0x100 // 0x340) >> 2, 69: (x * 0x100 // 0x228) >> 5}.get(levels, x // levels)


def figure(promoted, band, k):
    """the sheet's figure for a whole gain k over band 0-5: the mean gain a level"""
    g = growth_value(k, BAND_LEVELS[promoted][band])
    return (g >> 8) + PLUS_ONE[g & 0xFF] / 0x4000


def gain(promoted, band, fig):
    """the whole gain over the band whose figure the sheet's is (the nearest: 1.000 over 30-99 is +69, not +70),
    or None"""
    k = min(range(256), key=lambda k: abs(figure(promoted, band, k) - fig))
    return k if abs(figure(promoted, band, k) - fig) <= TOLERANCE else None


def fmt(fig):
    return f'{fig:.3f}'


class Game:
    """the disc's names and rows the audit compares with"""
    def __init__(self, disc):
        import cast, scenario
        self.disc, self.t, self.g = disc, cast.Tables(disc), scenario.Game(disc)
        text = lambda base, n: {i: self.g.text(base + i) for i in range(n)}
        self.classes = text(CLASS_NAMES, 0x80)
        self.spells, self.items, self.types = text(SPELL_NAMES, 0x4A), text(ITEM_NAMES, 0x300), text(TYPE_NAMES, 0x81)
        self.x013 = disc.read('X013.BIN')
        lower = lambda d: {v.lower(): k for k, v in d.items() if v and v != '???'}
        self.class_id, self.spell_id, self.item_id, self.type_id = (lower(self.classes), lower(self.spells),
                                                                    lower(self.items), lower(self.types))

    def rows(self, c):
        """{tier: stats row} of character c"""
        import cast
        return {cast.tier_of(r[1]): r for r in self.t.stats(c)}

    def bonus(self, idx):
        return list(struct.unpack_from('>8b', self.x013, ELEMENT_BONUS + 8 * idx))


def audit(rows, game):
    """[(kind, character, column, sheet, game, note)]: kind 'correct' (the sheet differs from the game, or isn't a
    value the game has), 'check' (differs in a way that may be meant: a weapon type the game doesn't give, another
    name for the same class, a name near one of the game's), 'info' (not the sheet's to fix: a name S3 doesn't have,
    which the expansion adds; a game value the sheet's layout can't say)"""
    import difflib
    out = []
    def put(kind, r, col, sheet, want, note=''):
        out.append([kind, r['Characters'], col, sheet, want, note])
    shown = {v.lower(): v for d in (game.classes, game.spells, game.items, game.types) for v in d.values() if v}

    def name_check(r, col, v, ids, what):
        """a name S3 lacks: spaced or pluralised otherwise, the game's; near one, a typo or a new name; else the
        expansion's"""
        key = lambda s: (lambda s: s[:-1] if s.endswith('s') else s)(s.lower().replace(' ', ''))
        same = next((shown[n] for n in ids if key(n) == key(v)), None)
        near = [shown[n] for n in difflib.get_close_matches(v.lower(), list(ids), n=1, cutoff=0.85)]
        if same: put('correct', r, col, v, same, f'the game\'s {what} name is spelt so')
        elif near: put('check', r, col, v, near[0], f'not an S3 {what} name: a typo of {near[0]}, or a new name?')
        else: put('info', r, col, v, '', f'not an S3 {what} name (the expansion\'s?); the randomizer needs an S3 one on S3')

    for r in rows:
        # ---- every row: growth figures, the names the game has
        for t, label, _ in TIERS:
            for s in STATS:
                for b in range(6):
                    col = f'{t}-{s}Curve{b + 1}'
                    v = number(r.get(col, ''))
                    if r.get(col, '') and v is None: put('correct', r, col, r[col], '', 'not a number')
                    elif v is not None and gain(t != 'U', b, v) is None:
                        put('correct', r, col, r[col], '', 'not a growth figure: no whole gain over the band gives it')
        for col in ('Class UP', 'Class P1', 'Class P2', 'Initial Class'):
            if r.get(col) and r[col].lower() not in game.class_id: name_check(r, col, r[col], game.class_id, 'class')
        if r.get('Initial Class') and r['Initial Class'] not in (r.get('Class UP'), r.get('Class P1'), r.get('Class P2')):
            put('correct', r, 'Initial Class', r['Initial Class'], '', 'not one of its three classes')
        for i in range(1, 5):
            for col, ids, what in ((f'Weapon #{i}', game.type_id, 'weapon type'), (f'Accessory #{i}', game.type_id, 'accessory type'),
                                   (f'Item #{i}', game.item_id, 'item')):
                v = r.get(col, '')
                if v and v != '0' and v.lower() not in ids: name_check(r, col, v, ids, what)
        for col in ('Weapon', 'Accessory'):
            v = r.get(col, '')
            if v and v != '0' and v.lower() not in game.item_id: name_check(r, col, v, game.item_id, 'item')
        if r.get('Movement Type') and r['Movement Type'] not in MOVES.values():
            put('correct', r, 'Movement Type', r['Movement Type'], '', 'not a movement type (' + ', '.join(MOVES.values()) + ')')
        for t, label, _ in TIERS:
            for i in range(1, 13):
                col = f'Learns {i} ({label})'
                v = r.get(col, '')
                if not v or v == '0': continue
                m = LEARN.match(v)
                if not m: put('correct', r, col, v, '', 'expected "<spell> <level> @ L<character level>"')
                elif m[1].lower() not in game.spell_id: name_check(r, col, m[1], game.spell_id, 'spell')

        # ---- the Player characters: the disc's rows
        cid = r.get('SF3XID', '')
        if r.get('Type') != 'Player' or not cid.isdigit(): continue
        disc_rows = game.rows(int(cid))
        if not disc_rows: continue
        names = {0: r.get('Class UP'), 1: r.get('Class P1'), 2: r.get('Class P2')}
        for tier, row in disc_rows.items():
            want = game.classes[row[1]]
            if (names[tier] or '').lower() != want.lower():
                put('check', r, ['Class UP', 'Class P1', 'Class P2'][tier], names[tier], want,
                    f'the game\'s class {row[1]:#04x} is named {want}: another name for it?')
        any_row = next(iter(disc_rows.values()))
        for col, off in (('Luck', 0x5A), ('Move', 0x5B), ('Turns', 0x5C), ('HP Regen', 0x5D), ('MP Regen', 0x5E),
                         ('Slow %', 0x67), ('Boost %', 0x68)):
            if number(r.get(col)) != any_row[off]: put('correct', r, col, r.get(col), any_row[off])
        mv = MOVES.get(any_row[0x6A], str(any_row[0x6A]))
        if r.get('Movement Type') != mv: put('correct', r, 'Movement Type', r.get('Movement Type'), mv)
        for i in range(4):
            for col, off in ((f'Weapon #{i + 1}', 0x73), (f'Accessory #{i + 1}', 0x77)):
                v = any_row[off + i]
                want = game.types.get(v, '') if v else ''
                have = r.get(col, '')
                have = '' if have == '0' else have
                if have.lower() == want.lower(): continue
                if not want: put('check', r, col, have, '(none)', 'the game gives no such type: an addition?')
                else: put('correct', r, col, have, want)
        # stats: base, bonuses, figures; the curve each tier's row on the disc has
        for si, s in enumerate(STATS):
            curves = {tier: list(row[3 + 8 * si:10 + 8 * si]) for tier, row in disc_rows.items()}
            promote = {tier: row[2 + 8 * si] for tier, row in disc_rows.items()}
            if 0 in curves and number(r.get(f'{s} (Base)')) != curves[0][0]:
                put('correct', r, f'{s} (Base)', r.get(f'{s} (Base)'), curves[0][0])
            for tier, (t, label, mark) in enumerate(TIERS):
                if tier not in curves: continue
                # a bonus the game uses: only when the tier below has a row (else the character joins promoted
                # and the disc's byte, 0, is never read; the sheet's is for the silent levelling)
                if tier and tier - 1 in curves:
                    if number(r.get(f'{s} {mark}')) != promote[tier]:
                        put('correct', r, f'{s} {mark}', r.get(f'{s} {mark}'), promote[tier])
                    lv = (U_LEVELS if tier == 1 else P_LEVELS).index(10 if tier == 1 else 20)
                    start = curves[tier - 1][lv] + promote[tier]
                    if start != curves[tier][0]:
                        put('info', r, f'{s} {mark}', r.get(f'{s} {mark}'), '',
                            f'the game\'s {label} curve starts at {curves[tier][0]}, not level {(10, 20)[tier - 1]}\'s '
                            f'{curves[tier - 1][lv]} + {promote[tier]}: the sheet\'s columns can\'t say this')
                cv = curves[tier]
                lvls = U_LEVELS if tier == 0 else P_LEVELS
                dips = {b for b in range(6) if cv[b + 1] < cv[b]}
                for b in range(6):
                    col = f'{t}-{s}Curve{b + 1}'
                    k = cv[b + 1] - cv[b]
                    have = number(r.get(col, ''))
                    if b in dips or b - 1 in dips:
                        # a point below the one before (Garosh's Innovator HP at 30): a bug, this band and the next
                        put('info', r, col, r.get(col), '', f'the game gains {k} over levels {lvls[b]}-{lvls[b + 1]}: '
                            f'its curve dips (a known bug: SF3X build 47 fixes it)')
                    elif have is None or abs(have - figure(tier > 0, b, k)) > TOLERANCE:
                        put('correct', r, col, r.get(col), fmt(figure(tier > 0, b, k)),
                            f'the game gains {k} over levels {lvls[b]}-{lvls[b + 1]}')
        # resistances and element bonuses by tier
        for tier, (t, label, _) in enumerate(TIERS):
            if tier not in disc_rows: continue
            row = disc_rows[tier]
            res = list(struct.unpack_from('>7b', row, 0x5F))
            bon = game.bonus(row[0x69])
            for e, el in enumerate(ELEMENTS):
                for col, want in ((f'{el} Resistance ({label})', res[e]), (f'{el} Bonus ({label})', bon[e])):
                    if number(r.get(col)) != want: put('correct', r, col, r.get(col), want)
            # spells learned
            disc_sp = [(row[0x2A + 3 * i], row[0x2B + 3 * i], row[0x2C + 3 * i]) for i in range(12) if row[0x2A + 3 * i]]
            want = [f'{game.spells.get(sp, hex(sp))} {sl} @ L{lv}' for lv, sp, sl in disc_sp]
            for i in range(12):
                col = f'Learns {i + 1} ({label})'
                have = r.get(col, '')
                have = '' if have == '0' else have
                w = want[i] if i < len(want) else ''
                if have.lower() != w.lower(): put('correct', r, col, have, w or '(none)')
    # one finding of a kind a cell (a name check and the row's compare may both find it): the one with the game's value
    merged = {}
    for o in out:
        k = (o[1], o[2], o[0])
        if k not in merged or (merged[k][4] == '' and o[4] != ''): merged[k] = o
    return list(merged.values())


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    a_ = sub.add_parser('audit'); a_.add_argument('roster'); a_.add_argument('disc'); a_.add_argument('out')
    a = ap.parse_args()
    from s3_swap import Disc
    import randomize
    rows = load(a.roster)
    game = Game(Disc(randomize.track1(a.disc)))
    out = audit(rows, game)
    out.sort(key=lambda o: (['correct', 'check', 'info'].index(o[0]), o[1].lower(), o[2]))
    with open(a.out, 'w', encoding='utf-8-sig', newline='') as f:
        w = csv.writer(f); w.writerow(['Kind', 'Characters', 'Column', 'Sheet', 'Game', 'Note']); w.writerows(out)
    for kind in ('correct', 'check', 'info'):
        ks = [o for o in out if o[0] == kind]
        print(f'{kind}: {len(ks)} cells, {len({o[1] for o in ks})} characters')


if __name__ == '__main__':
    main()
