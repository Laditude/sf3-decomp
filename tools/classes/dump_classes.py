"""Scenario 3 class data -> CSV, read from the user's disc image (with the translation and their
patches). Layouts follow Synival's SF3Lib (SF3Tools: Models/Structs/Shared/Stats.cs and
InitialInfo.cs, X033 addresses for Scenario 3); class names from the game's text (string 0x19F +
class id, the English translation's X5 table); tiers from X002 0x0602A1BC (<0x20, <0x48, rest);
second promotions from X024's table (0x0028E1F4)."""
import csv, json, os, struct, sys, xml.etree.ElementTree as ET
sys.path.insert(0, '/home/claude/sf3/emu/med'); sys.path.insert(0, '/home/claude/sf3/patches/sf3x')
from disc import Disc
from build_sf3x import NAMES
OUT = sys.argv[1] if len(sys.argv) > 1 else '/home/claude/sf3/out_classes'
os.makedirs(OUT, exist_ok=True)
R = '/home/claude/sf3/sf3tools/SF3Lib/Resources/'
def xmlmap(p):
    return {int(e.get('value'), 16): e.get('name') for e in ET.parse(p).getroot()}
SPELL = xmlmap(R + 'S3/Spells.xml'); SPECIAL = xmlmap(R + 'S3/Specials.xml'); WTYPE = xmlmap(R + 'WeaponTypes.xml')
MBONUS = xmlmap(R + 'S3/MagicBonus.xml'); ITEM = xmlmap(R + 'S3/Items.xml'); CHARLIST = xmlmap(R + 'S3/ClassEquip.xml')
MOVE = {0: 'Unknown0x0', 1: 'Normal', 2: 'Centaur', 3: 'Beast', 4: 'Tank', 5: 'Flying', 6: 'Floating', 7: 'Aquatic',
        8: 'Archer', 9: 'Bowknight', 10: 'Elf', 11: 'Mage', 12: 'Healer'}
T = json.load(open('/home/claude/sf3/import_en/s3.json'))['X5ASBRK3.BIN']
def cname(c): e = T[0x19F + c]; return e['en']
def corig(c): e = T[0x19F + c]; return e['orig']
def tier(c): return 0 if c < 0x20 else 1 if c < 0x48 else 2
def chname(i): return NAMES[i] if i < len(NAMES) else f'0x{i:02X}'
d = Disc()
x033 = d.read('X033.BIN'); x024 = d.read('X024.BIN')
rows = []; t = 0x1030
while x033[t] != 0xFF: rows.append(x033[t:t + 123]); t += 123

# ---- per (character, class) rows --------------------------------------------------------------
STATS = ['HP', 'MP', 'ATK', 'DEF', 'AGI']
CURVE = ['Promote', 'Lv1', 'Lv5', 'Lv10', 'Lv12/15', 'Lv14/20', 'Lv17/30', 'Lv30/99']
hdr = ['character_id', 'character', 'class_id', 'class', 'tier']
for s in STATS: hdr += [f'{s}_{c}' for c in CURVE]
for k in range(1, 13): hdr += [f'spell{k}_char_lv', f'spell{k}_id', f'spell{k}', f'spell{k}_spell_lv']
for w in range(1, 5): hdr += [f'weapon{w}_special{k}' for k in range(1, 4)]
hdr += ['luck', 'mov', 'turns', 'hp_regen', 'mp_regen', 'res_earth', 'res_fire', 'res_ice', 'res_spark', 'res_wind',
        'res_light', 'res_dark', 'res_unknown', 'slow_plus', 'support_plus', 'magic_bonus_id', 'magic_bonus',
        'movement_type_id', 'movement_type'] + [f'unknown_0x{o:02X}' for o in range(0x6B, 0x73)]
hdr += [f'weapon_equip{k}' for k in range(1, 5)] + [f'accessory_equip{k}' for k in range(1, 5)]
with open(f'{OUT}/class_rows.csv', 'w', newline='', encoding='utf-8') as f:
    w = csv.writer(f); w.writerow(hdr)
    for r in rows:
        out = [r[0], chname(r[0]), f'0x{r[1]:02X}', cname(r[1]), tier(r[1])]
        out += list(r[2:0x2A])
        for k in range(12):
            lv, sp, slv = r[0x2A + 3 * k:0x2D + 3 * k]
            out += [lv, f'0x{sp:02X}', SPELL.get(sp, '') if sp else '', slv]
        out += [SPECIAL.get(v, f'0x{v:02X}') if v else '' for v in r[0x4E:0x5A]]
        out += list(r[0x5A:0x5F]) + [struct.unpack('b', bytes([v]))[0] for v in r[0x5F:0x67]]
        out += [r[0x67], r[0x68], r[0x69], MBONUS.get(r[0x69], ''), r[0x6A], MOVE.get(r[0x6A], '')]
        out += [f'0x{v:02X}' for v in r[0x6B:0x73]]
        out += [WTYPE.get(v, f'0x{v:02X}') if v else '' for v in r[0x73:0x77]]
        out += [WTYPE.get(v, f'0x{v:02X}') if v else '' for v in r[0x77:0x7B]]
        w.writerow(out)

# ---- second promotions (X024) ----------------------------------------------------------------
promo = []; o = 0x0028E1F4 - 0x0028C000
while x024[o] != 0xFF: promo.append(tuple(x024[o:o + 3])); o += 4
with open(f'{OUT}/second_promotions.csv', 'w', newline='', encoding='utf-8') as f:
    w = csv.writer(f); w.writerow(['character_id', 'character', 'from_class_id', 'from_class', 'to_class_id', 'to_class'])
    for ch, a, b in promo: w.writerow([ch, chname(ch), f'0x{a:02X}', cname(a), f'0x{b:02X}', cname(b)])

# ---- per class ------------------------------------------------------------------------------------
used = {}
for r in rows: used.setdefault(r[1], []).append(chname(r[0]))
with open(f'{OUT}/classes.csv', 'w', newline='', encoding='utf-8') as f:
    w = csv.writer(f)
    w.writerow(['class_id', 'tier', 'name', 'japanese_label', 'reserved_in_japanese_s3', 'name_string_id',
                's3_characters_with_rows', 'first_promotion_to (id+0x20)', 'second_promotions_to (X024)',
                'promoted_from', 'movement_types_seen', 'mov_seen', 'weapon_types_seen'])
    for c in range(0x6B):
        rs = [r for r in rows if r[1] == c]
        fp = f'0x{c + 0x20:02X} {cname(c + 0x20)}' if c < 0x20 else ''
        sp = sorted({f'0x{b:02X} {cname(b)} ({chname(ch)})' for ch, a, b in promo if a == c})
        pf = sorted({f'0x{a:02X} {cname(a)}' for ch, a, b in promo if b == c} |
                    ({f'0x{c - 0x20:02X} {cname(c - 0x20)}'} if 0x20 <= c < 0x40 else set()))
        w.writerow([f'0x{c:02X}', tier(c), cname(c), corig(c), 'yes' if corig(c) == 'Reserve' else '', f'0x{0x19F + c:03X}',
                    '; '.join(used.get(c, [])), fp, '; '.join(sp), '; '.join(pf),
                    '; '.join(sorted({MOVE.get(r[0x6A], str(r[0x6A])) for r in rs})),
                    '; '.join(sorted({str(r[0x5B]) for r in rs})),
                    '; '.join(sorted({WTYPE.get(v, hex(v)) for r in rs for v in r[0x73:0x77] if v}))])

# ---- initial info (per character) ----------------------------------------------------------------
with open(f'{OUT}/initial_info.csv', 'w', newline='', encoding='utf-8') as f:
    w = csv.writer(f)
    w.writerow(['entry', 'character_id', 'character', 'class_id', 'class', 'level', 'sex', 'weapon', 'accessory',
                'item1', 'item2', 'item3', 'item4'] + [x for k in range(1, 5) for x in (f'weapon{k}_type', f'weapon{k}_exp')])
    o = 0x54E6
    for i in range(len(CHARLIST)):
        e = x033[o:o + 0x20]; o += 0x20
        if len(e) < 0x20: break
        it = struct.unpack('>6H', e[4:16]); wt = struct.unpack('>8H', e[16:32])
        w.writerow([i, e[0], chname(e[0]), f'0x{e[1]:02X}', cname(e[1]) if e[1] < 0x6B else '', e[2], e[3]] +
                   [ITEM.get(v & 0x1FF, f'0x{v:03X}') if v else '' for v in it] +
                   [x for k in range(4) for x in (WTYPE.get(wt[2 * k] >> 8, f'0x{wt[2 * k] >> 8:02X}') if wt[2 * k] else '', wt[2 * k + 1])])
print(len(rows), 'rows;', len(promo), 'second promotions;', 'written to', OUT)
