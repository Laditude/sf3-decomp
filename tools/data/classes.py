"""classes: one row per class id of a disc. The engine has no class table: a class is its name (text), its tier (from
the id: X002 0x0602B044), its first promotion (id + 0x20) and two code lists (healers, fighting unarmed); everything
else a class has lives in the character's class row (character_classes), keyed by (character, class). So the per-disc
table is read-only (no binary to round-trip); the project's merged table makes tier and promotion explicit columns so
that classes past the discs' ids can say them (docs/DATA_TABLES.md "classes")."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Table, info, disc, number, TEXT, TAGS
import collections
import characters

# code lists (S3 and the PD; decomp/s3/x013.c 0x060825CC, x007 0x06057C0A): engine rules the decomp turns into data
HEALERS = (0x03, 0x06, 0x23, 0x26, 0x34, 0x36, 0x3E, 0x58, 0x5F, 0x67, 0x4B, 0x50)
UNARMED = (0x06, 0x26)


class Classes(Table):
    name = 'classes'
    merge = 'id'

    def columns(self, tag=None):
        return [Col('id', 'x', 1, desc='class id (record +0x78; one byte: the project may use ids to 0xFF)',
                    where='record +0x78; class rows +1'),
                info('name', 'English name (message classes + id)', 'X5 bank 0x19F + id (S1 0x19C)'),
                Col('tier', 'u', 1, desc='0 unpromoted, 1 promoted, 2 second promotion. The engine derives it from the id '
                    '(S3/PD: > 71 -> 2, > 31 -> 1; S1/S2 0x20 / 0x40); the project\'s classes past the discs\' ids say it '
                    'here', where='X002 0x0602B044 and ~20 inline checks (CLASSES_AUDIT.md 3.3)'),
                Col('promotes_to', 'x', 1, desc='first promotion: id + 0x20 by rule (unpromoted classes); the second '
                    'promotion is per character (promotions)', where='church 0x0028D628', ref='classes'),
                Col('healer', 'u', 1, desc='1: heal EXP rules of a healer (S3/PD code list)', where='X013 0x060825CC (code)'),
                Col('unarmed', 'u', 1, desc='1: may fight with no weapon (Monk, Master Monk)', where='X007 0x06057C0A (code)'),
                info('held_by', 'characters with a class row for it'),
                info('used', '1 if any class row uses it')]

    def available(self, d): return True

    def read(self, d):
        first, n = TEXT[d.tag]['classes']
        held = {}
        for r in characters.CLASSES_TABLE.records(d):
            held.setdefault(r[1], []).append(r[0])
        rows = []
        for c in range(n):
            t = characters.tier(d.tag, c)
            code = d.tag in ('S3', 'PD')
            rows.append(dict(id=f'0x{c:02X}', name=d.name('classes', c), tier=str(t),
                             promotes_to=f'0x{c + 0x20:02X}' if t == 0 and c + 0x20 < n else '',
                             healer=('1' if c in HEALERS else '0') if code else '',
                             unarmed=('1' if c in UNARMED else '0') if code else '',
                             held_by=' '.join(d.name('characters', x) for x in held.get(c, [])),
                             used='1' if c in held else '0'))
        return rows

    def write(self, d, rows):
        return []           # text and code only: nothing to write back


TABLE = Classes()
TABLES = [TABLE]


class WeaponTypes(Table):
    """item types (weapon and accessory types): a name each (text). The engine has no type table: the kind follows
    from the id (type / 10: 1-9 weapon, 10+ accessory; 0x81 an accessory anyone may wear), and every rule is keyed by
    the type (items +2, class rows' weapon and accessory types, weapon skills)"""
    name = 'weapon_types'
    merge = 'id'

    def columns(self, tag=None):
        return [Col('id', 'x', 1, desc='type id (items +2; class rows +0x73..+0x7A; weapon skills)', where='item row +2'),
                info('name', 'English name (message types + id)', 'X5 bank 0x81B + id'),
                info('kind', 'by the id: none (0-9), weapon (10-99), accessory (100+), any accessory (0x81)',
                     'X002 0x0602BE40 (type / 10)'),
                info('items', 'items of this type on the disc'),
                info('class_rows', 'class rows that may wear it')]

    def read(self, d):
        import items as it
        rows_i = it.TABLE.read(d)
        n_items = collections.Counter(number(r['type']) for r in rows_i)
        cr = characters.CLASSES_TABLE.records(d)
        held = collections.Counter(t for r in cr for t in set(r[0x73:0x7B]) if t)
        out = []
        for t in range(0x82):
            nm = d.name('types', t)
            if (not nm or nm == '?') and not n_items.get(t) and not held.get(t): continue
            kind = 'none' if t < 10 else 'weapon' if t < 100 else 'any accessory' if t == 0x81 else 'accessory'
            out.append(dict(id=f'0x{t:02X}', name=nm, kind=kind, items=str(n_items.get(t, 0)), class_rows=str(held.get(t, 0))))
        return out

    def write(self, d, rows):
        return []


WEAPON_TYPES = WeaponTypes()
TABLES = [TABLE, WEAPON_TYPES]
