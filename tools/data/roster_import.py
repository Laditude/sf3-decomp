"""Import the user's roster sheet (its CSV export) as override rows: the project's own characters, their classes,
growth curves, spells, specials, resistances and starting rows (docs/DATA_TABLES.md "The roster sheet").

    python -I roster_import.py [SHEET.csv] [--merged DIR] [--overrides DIR] [--originals] [--dry-run]

SHEET: default Work/incoming/roster_2026-10-29/sf3xpand roster.csv. Lookups (class, spell, special, item and type
names; element rows) come from the merged tables (Work/data/merged: run tools/data/extract.py first).

The sheet's "Ref" is the character id plan. Imported: rows with a Ref the engine can hold (61-126); Ref 60 (the
reserved leader id) and Refs past 126 are listed, not imported. The 60 disc characters (Ref 0-59) are compared only
(the user's rule: their game values win; a difference is a sheet correction): --originals writes their differences
as overrides too. Every cell that doesn't map (a name with no id, a figure that is no whole gain, a column with no
place in the tables) is listed in the report (Work/data/roster_import_report.txt).

Growth: the sheet's base stats are the unpromoted curve's level-1 values; a promoted curve starts at the unpromoted
level 10 value plus the promotion bonus, an Innovator one at the promoted level 20 value plus its bonus (the user's
silent levelling); each band's figure is a whole gain (tools/randomizer/roster.py gain(): SF3Lib's growth figure)."""
import os, sys, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'randomizer'))
from common import read_csv, write_csv, number, WORK_DATA, OVERRIDES, PROJECT, MOVEMENT, ELEMENTS
import merge
import roster                                   # tools/randomizer/roster.py: the sheet reader and growth figures

SHEET = os.path.join(PROJECT, 'Work', 'incoming', 'roster_2026-10-29', 'sf3xpand roster.csv')
TIERS = roster.TIERS                            # (U, Unpromoted, ''), (P, Promoted, '(P)'), (I, Innovator, '(I)')
STATS = roster.STATS                            # the sheet's names: HP MP Attack Defence Agility
OURS = ('hp', 'mp', 'attack', 'defence', 'agility')
SHEET_ELEMENTS = ('Earth', 'Fire', 'Ice', 'Spark', 'Wind', 'Light', 'Dark')
SPELL_ALIASES = {'antispell': 'dispel', 'divine wind': 'wind storm', 'ice prison': 'keppyoudo', 'gaki-oh': 'demon king',
                 'pen': 'penn'}         # the user's names for S3's spells (memory: roster sheet)
SUPPORT_ALIASES = {'succumb': 'crit evade', 'evade': 'dodge', 'resist': 'magic def'}
NOT_MAPPED = {
    'SF3XID': 'the 16 Oct ids (stale; the Ref replaces them)',
    'Scn1ID': 'the sheet\'s own scenario numbering (100+), not the discs\' ids: the per-disc ids come from the discs',
    'Scn2ID': 'as Scn1ID', 'Scn3ID': 'as Scn1ID', 'MergedID': 'as Scn1ID', 'GaidenID': 'as Scn1ID', 'PDID': 'as Scn1ID',
    'ScenarioInit': 'joins are scene data (the scene compiler), not table data',
    'Joins at': 'as ScenarioInit', 'Sync Join Condition': 'as ScenarioInit', 'Standard Join Condition': 'as ScenarioInit',
    'Complex Join Condition': 'as ScenarioInit',
    'Archetype': 'a design label: no engine field', 'Type': 'a design label (Player, Story, SF1 ...)',
    'Sprite/Model UP': 'art: the asset manifest (character_art, later work)', 'Sprite/Model P1': 'as Sprite/Model UP',
    'Sprite/Model P2': 'as Sprite/Model UP', 'UP Model Notes': 'notes', 'P1 Model Notes': 'notes', 'P2 Model Notes': 'notes',
    'Critical': 'no engine field (the user: zeroed, the engine\'s shared tables decide)', 'Counter': 'as Critical',
    'Promotion': 'derived: the tier of Initial Class (checked)',
    'Initial Spell #1': 'derived: the learn tables up to the join level', 'Initial Spell #2': 'as Initial Spell #1',
    'Initial Spell #3': 'as Initial Spell #1', 'Spell #1': 'derived: the last levels the learn tables reach',
    'Spell #2': 'as Spell #1', 'Spell #3': 'as Spell #1', 'Guide': 'notes', 'Notes': 'notes'}


def norm(s): return merge.norm_name(s)


class Lookups:
    def __init__(self, mdir):
        load = lambda n: read_csv(os.path.join(mdir, n + '.csv'))[1]
        self.classes = {norm(r['name']): r for r in load('classes')}
        self.class_rows = load('classes')
        self.spells = {}
        for r in load('spells'): self.spells.setdefault(norm(r['name']), r)
        self.specials = {}
        for r in load('specials'): self.specials.setdefault(norm(r['name']), r)
        self.items = {}
        for r in load('items'): self.items.setdefault(norm(r['name']), r)
        self.types = {}
        for r in load('weapon_types'):
            for c in [k for k in r if k == 'name' or k.startswith('name@')]:
                nm = norm(r[c]).replace(' accessory', '')
                if nm and nm != '?': self.types.setdefault(nm, number(r['sf3sync_id']))
        self.elements = {tuple(number(r[e]) for e in ELEMENTS): number(r['sf3sync_id']) for r in reversed(load('element_bonus'))}
        self.element_next = max(number(r['sf3sync_id']) for r in load('element_bonus')) + 1
        self.chars = {number(r['sf3sync_id']): r for r in load('characters')}
        self.cc = {(number(r['character']), number(r['class'])): r for r in load('character_classes')}
        self.start_next = max(number(r['start_order']) for r in self.chars.values() if r.get('start_order')) + 1
        self.class_next = max(number(r['sf3sync_id']) for r in self.class_rows) + 1
        self.support = {}                   # the sheet's support name -> type: learned from the 60 originals


def build(sheet, lk, originals=False):
    rows = roster.load(sheet)
    report, out = [], collections.defaultdict(list)
    put = lambda kind, who, col, val, note: report.append([kind, who, col, val, note])
    # support names: the 60 originals' sheet name against the disc's type
    seen = collections.defaultdict(collections.Counter)
    for r in rows:
        if r.get('Type') == 'Player' and r['Ref'].isdigit() and int(r['Ref']) in lk.chars:
            c = lk.chars[int(r['Ref'])]
            for k in (1, 2):
                nm = r.get(f'Support #{k}', '')
                if nm and c.get(f'support{k}'): seen[norm(nm)][number(c[f'support{k}'])] += 1
    for nm, cnt in seen.items():
        t, n = cnt.most_common(1)[0]
        lk.support[nm] = t
        if len(cnt) > 1: put('check', 'all', 'Support #', nm, f'the originals give it several types {dict(cnt)}: {t} used')
    new_classes = {}

    def class_id(name, tier, who):
        k = norm(name)
        if k in lk.classes and number(lk.classes[k]['tier']) == tier: return number(lk.classes[k]['sf3sync_id'])
        cand = [r for r in lk.class_rows if norm(r['name']) == k and number(r['tier']) == tier]
        if cand: return number(cand[0]['sf3sync_id'])
        if (k, tier) not in new_classes:
            new_classes[k, tier] = (lk.class_next, name); lk.class_next += 1
        return new_classes[k, tier][0]

    def item_id(name, who, col):
        if not name or name == '0': return 0
        r = lk.items.get(norm(name))
        if r is None: put('unmapped', who, col, name, 'no item of that name in the merged items'); return 0
        return number(r['sf3sync_id'])

    def type_id(name, who, col):
        if not name or name == '0': return 0
        if norm(name) == 'special': name = 'Staff'                 # the user: "Special" weapon type = Staff
        t = lk.types.get(norm(name))
        if t is None: put('unmapped', who, col, name, 'no weapon or accessory type of that name')
        return t or 0

    ids = collections.Counter(r['Ref'] for r in rows)
    for r in rows:
        who = f'{r.get("Ref")} {r.get("Characters")}'
        ref = int(r['Ref']) if r['Ref'].isdigit() else None
        if ids[r['Ref']] > 1: put('id', who, 'Ref', r['Ref'], 'used by more than one row: not imported'); continue
        if ref is None: put('id', who, 'Ref', r['Ref'], 'not a number: not imported'); continue
        if ref == 60: put('id', who, 'Ref', '60', 'the reserved id (the leader alias, the turn-end mark): not imported'); continue
        if ref > 126: put('id', who, 'Ref', str(ref), 'past the engine\'s 126: not imported (needs an id in 110-126 or '
                                                       'a larger roster)'); continue
        original = ref < 60
        if original and not originals: pass
        line = {}
        for tier, col in enumerate(('Class UP', 'Class P1', 'Class P2')):
            if r.get(col): line[tier] = class_id(r[col], tier, who)
        # curves (silent levelling)
        curves, bad = {}, False
        for si, s in enumerate(STATS):
            cv = []
            for tier, (t, label, mark) in enumerate(TIERS):
                if tier not in line: break
                figs = [roster.number(r.get(f'{t}-{s}Curve{b + 1}', '')) for b in range(6)]
                start = roster.number(r.get(f'{s} (Base)')) if tier == 0 else \
                    (None if roster.number(r.get(f'{s} {mark}')) is None or not cv else cv[-1][2 if tier == 1 else 4] + roster.number(r.get(f'{s} {mark}')))
                if start is None or any(f is None for f in figs):
                    put('unmapped', who, f'{t}-{s}Curve / {s} {mark or "(Base)"}', '', 'blank: the tier has no curve'); bad = True; break
                pts = [int(start)]
                for b, f in enumerate(figs):
                    k = roster.gain(tier > 0, b, f)
                    if k is None:
                        put('unmapped', who, f'{t}-{s}Curve{b + 1}', str(f), 'not a growth figure (no whole gain gives it)')
                        k = 0; bad = True
                    pts.append(pts[-1] + k)
                if max(pts) > 255: put('range', who, f'{t}-{s}Curve', ' '.join(map(str, pts)), 'past 255'); bad = True
                cv.append(pts)
            curves[s] = cv
        cc_rows = []
        for tier, cls in line.items():
            t, label, mark = TIERS[tier]
            o = dict(sf3sync_id=f'0x{ref:02X}/0x{cls:02X}', character=f'0x{ref:02X}', **{'class': f'0x{cls:02X}'})
            for si, s in enumerate(STATS):
                o[f'{OURS[si]}_promo_bonus'] = str(int(roster.number(r.get(f'{s} {mark}')) or 0) if tier else 0)
                pts = curves[s][tier] if tier < len(curves[s]) else [0] * 7
                for k in range(7): o[f'{OURS[si]}_curve{k + 1}'] = str(pts[k])
            learns = []
            for i in range(1, 13):
                m = roster.LEARN.match(r.get(f'Learns {i} ({label})', '') or '')
                if not m: continue
                nm = SPELL_ALIASES.get(norm(m[1]), norm(m[1]))
                sp = lk.spells.get(nm)
                if sp is None: put('unmapped', who, f'Learns {i} ({label})', m[0], 'no spell of that name'); continue
                if int(m[2]) > max(1, number(sp['levels'])):
                    put('check', who, f'Learns {i} ({label})', m[0], f'{sp["name"]} has {sp["levels"]} level(s) in the tables: '
                        'imported (the spell needs the levels: spells overrides)')
                learns.append((int(m[3]), number(sp['sf3sync_id']), int(m[2])))
            for i in range(12):
                lv, sp, sl = learns[i] if i < len(learns) else (0, 0, 0)
                o[f'learn{i + 1}_level'], o[f'learn{i + 1}_spell'], o[f'learn{i + 1}_spell_level'] = str(lv), f'0x{sp:02X}', str(sl)
            if len(learns) > 12: put('range', who, f'Learns ({label})', str(len(learns)), 'more than 12: the rest dropped')
            for j in range(4):
                for k in range(3):
                    v = r.get(f'Weapon {j + 1} Special {k + 1}', '')
                    sid = 0
                    if v and v != '0':
                        s_ = lk.specials.get(norm(v))
                        if s_ is None: put('unmapped', who, f'Weapon {j + 1} Special {k + 1}', v, 'no special of that name')
                        else: sid = number(s_['sf3sync_id'])
                    o[f'slot{j + 1}_special{k + 1}'] = f'0x{sid:03X}' if sid > 0xFF else f'0x{sid:02X}'
            for col, c in (('Luck', 'luck'), ('Move', 'move'), ('Turns', 'turns'), ('HP Regen', 'hp_regen'),
                           ('MP Regen', 'mp_regen'), ('Slow %', 'slow_pct'), ('Boost %', 'boost_pct')):
                o[c] = str(int(roster.number(r.get(col)) or 0))
            for e in SHEET_ELEMENTS:
                o[f'res_{e.lower()}'] = str(int(roster.number(r.get(f'{e} Resistance ({label})')) or 0))
            o['res_unused'] = '0'
            bon = tuple(int(roster.number(r.get(f'{e} Bonus ({label})')) or 0) for e in SHEET_ELEMENTS) + (0,)
            if bon not in lk.elements:
                lk.elements[bon] = lk.element_next
                out['element_bonus'].append(dict(sf3sync_id=str(lk.element_next), **{e: str(v) for e, v in zip(ELEMENTS, bon)},
                                                 note=f'roster: {r.get("Characters")} {label}'))
                lk.element_next += 1
            o['element_row'] = str(lk.elements[bon])
            mv = {v.lower(): k for k, v in MOVEMENT.items()}.get((r.get('Movement Type') or '').lower())
            if mv is None: put('unmapped', who, 'Movement Type', r.get('Movement Type', ''), 'no such movement type: 1 (Normal)'); mv = 1
            o['movement_type'] = str(mv)
            for c in ('ai_class', 'ai_weight') + tuple(f'ai_slot{k}' for k in range(1, 7)): o[c] = '0'
            for k in range(4):
                o[f'weapon_type{k + 1}'] = f'0x{type_id(r.get(f"Weapon #{k + 1}"), who, f"Weapon #{k + 1}"):02X}'
                o[f'accessory_type{k + 1}'] = f'0x{type_id(r.get(f"Accessory #{k + 1}"), who, f"Accessory #{k + 1}"):02X}'
            o['note'] = f'roster 2026-10-29: {r.get("Characters")} {label}'
            cc_rows.append(o)
        # the character: name, start row, supports
        ch = dict(sf3sync_id=f'0x{ref:02X}', name=r.get('Characters', ''))
        init = r.get('Initial Class', '')
        itier = next((t for t, col in enumerate(('Class UP', 'Class P1', 'Class P2')) if r.get(col) == init), None)
        if itier is None: put('unmapped', who, 'Initial Class', init, 'not one of its three classes'); itier = 0
        if r.get('Promotion') and r['Promotion'].lower() != TIERS[itier][1].lower():
            put('check', who, 'Promotion', r['Promotion'], f'Initial Class {init} is tier {TIERS[itier][1]}')
        ch['start_class'] = f'0x{line.get(itier, 0):02X}'
        ch['start_level'] = str(int(roster.number(r.get('Level')) or 1))
        ch['sex'] = {'male': '1', 'female': '2'}.get((r.get('Sex') or '').lower(), '0')
        if ch['sex'] == '0': put('unmapped', who, 'Sex', r.get('Sex', ''), 'not Male or Female: 0')
        ch['weapon'] = f'0x{item_id(r.get("Weapon"), who, "Weapon"):04X}'
        ch['accessory'] = f'0x{item_id(r.get("Accessory"), who, "Accessory"):04X}'
        for k in range(4): ch[f'item{k + 1}'] = f'0x{item_id(r.get(f"Item #{k + 1}"), who, f"Item #{k + 1}"):04X}'
        for k in range(4):
            ch[f'skill{k + 1}_type'] = f'0x{type_id(r.get(f"Weapon #{k + 1}"), who, f"Weapon #{k + 1}"):02X}'
            ch[f'skill{k + 1}_unused'] = '0'
            ch[f'skill{k + 1}_points'] = str(int(roster.number(r.get(f'WXP #{k + 1}')) or 0))
        for k in (1, 2):
            nm = norm(r.get(f'Support #{k}', ''))
            if not nm: ch[f'support{k}'] = '0'; continue
            t = lk.support.get(nm)
            if t is None: put('unmapped', who, f'Support #{k}', r.get(f'Support #{k}'), 'no original gives this support: 0'); t = 0
            ch[f'support{k}'] = str(t)
        ch['note'] = f'roster 2026-10-29: {r.get("Type")}'
        if original:
            # compare with the merged (disc) values; write only with --originals
            diffs = 0
            base = lk.chars.get(ref, {})
            for c, v in ch.items():
                if c in ('sf3sync_id', 'name', 'note') or c.startswith('start_order'): continue
                if base.get(c, '') != '' and merge.norm(base[c]) != merge.norm(v): diffs += 1; put('differs', who, c, v, f'disc {base[c]}')
            for o in cc_rows:
                b = lk.cc.get((ref, number(o['class'])))
                if b is None: put('differs', who, 'class row', o['class'], 'the disc has no row for this class'); continue
                for c, v in o.items():
                    if c in ('sf3sync_id', 'character', 'class', 'note'): continue
                    if merge.norm(b.get(c, '')) != merge.norm(v):
                        diffs += 1; put('differs', who, f'{c} (class {o["class"]})', v, f'disc {b.get(c)}')
            if not originals: continue
            if ch: out['characters'].append({k: v for k, v in ch.items() if k == 'sf3sync_id' or merge.norm(base.get(k, '')) != merge.norm(v)})
            for o in cc_rows:
                b = lk.cc.get((ref, number(o['class'])), {})
                out['character_classes'].append({k: v for k, v in o.items() if k in ('sf3sync_id', 'character', 'class', 'note')
                                                 or merge.norm(b.get(k, '')) != merge.norm(v)})
            continue
        ch['start_order'] = str(lk.start_next); lk.start_next += 1
        out['characters'].append(ch)
        out['character_classes'] += cc_rows
    for (k, tier), (cid, name) in sorted(new_classes.items(), key=lambda x: x[1][0]):
        out['classes'].append(dict(sf3sync_id=f'0x{cid:02X}', name=name, tier=str(tier), promotes_to='', healer='0', unarmed='0',
                                   note='roster 2026-10-29: a class name the discs lack'))
    # promotes_to: a new unpromoted class promotes to the promoted class of the rows that hold it
    up = {}
    for o in out['character_classes']:
        pass
    for r in rows:
        if r['Ref'].isdigit() and 61 <= int(r['Ref']) <= 126 and r.get('Class UP') and r.get('Class P1'):
            u, p = class_id(r['Class UP'], 0, ''), class_id(r['Class P1'], 1, '')
            up.setdefault(u, collections.Counter())[p] += 1
    for c in out['classes']:
        cid = number(c['sf3sync_id'])
        if cid in up: c['promotes_to'] = f'0x{up[cid].most_common(1)[0][0]:02X}'
    for col in NOT_MAPPED:
        put('not mapped', 'all', col, '', NOT_MAPPED[col])
    return out, report


def character_plan(sheet, data=WORK_DATA):
    """the roster's id plan as disc ids only (no names: the repository holds no game text): one row per sheet row,
    its Ref, whether it is imported, and the slot each disc gives a character of that name (a slot with a start or
    class row first). tools/data/merge.py reads it to pair characters across discs by identity"""
    rows = roster.load(sheet)
    slots = {}
    for t in ('S1', 'S2', 'S3', 'PD'):
        p = os.path.join(data, t, 'characters.csv')
        if not os.path.exists(p): continue
        by = collections.defaultdict(list)
        for r in read_csv(p)[1]:
            by[norm(r['name'])].append((0 if r.get('start_order') or r.get('classes') else 1, number(r['id'])))
        slots[t] = by
    refs = collections.Counter(r['Ref'] for r in rows)
    out = []
    for r in rows:
        ref = int(r['Ref']) if r['Ref'].isdigit() else None
        why = ('not a number' if ref is None else 'used by more than one row' if refs[r['Ref']] > 1 else
               'the reserved id 60' if ref == 60 else 'past the engine\'s 126' if ref > 126 else '')
        o = dict(ref=r['Ref'], type=r.get('Type', ''), imported='no' if why else 'yes', reason=why)
        for t, by in slots.items():
            hit = sorted(by.get(norm(r.get('Characters', '')), []))
            if hit and (len(hit) == 1 or hit[0][0] < hit[1][0]): o[f'{t}_id'] = f'0x{hit[0][1]:02X}'
            elif hit: o[f'{t}_id'] = ' '.join(f'0x{x[1]:02X}' for x in hit); o['reason'] = (o['reason'] + '; ' if o['reason'] else '') + f'{t}: several slots of that name'
        out.append(o)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('sheet', nargs='?', default=SHEET)
    ap.add_argument('--merged', default=os.path.join(WORK_DATA, 'merged'))
    ap.add_argument('--overrides', default=OVERRIDES)
    ap.add_argument('--originals', action='store_true')
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('--plan-only', action='store_true', help='write data/registry/character_plan.csv only')
    a = ap.parse_args()
    plan = character_plan(a.sheet)
    if not a.dry_run:
        write_csv(merge.PLAN, ['ref', 'type', 'imported', 'reason'] + [f'{t}_id' for t in ('S1', 'S2', 'S3', 'PD')], plan)
        print('plan:', merge.PLAN, len(plan), 'rows,', sum(1 for r in plan if r['imported'] == 'yes'), 'imported')
    if a.plan_only: return
    out, report = build(a.sheet, Lookups(a.merged), a.originals)
    import diff_overrides
    for t, rows in out.items():
        n = diff_overrides.write_overrides(a.overrides, t, rows, [], a.dry_run)
        print(f'{t}: {n} override rows')
    p = os.path.join(WORK_DATA, 'roster_import_report.csv')
    write_csv(p, ['kind', 'who', 'column', 'value', 'note'], [dict(zip(['kind', 'who', 'column', 'value', 'note'], x)) for x in report])
    c = collections.Counter(x[0] for x in report)
    print('report:', p, dict(c))


if __name__ == '__main__':
    main()
