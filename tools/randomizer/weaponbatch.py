"""generated weapon recipes from the class rules (data/weapon_models/batch_rules.json) -> data/weapon_models/batch.json:
    python weaponbatch.py [--rules R] [--out O]
then build them with weaponanim.py (python weaponanim.py OUT --recipes .../batch.json [--no-packs]).

The owner's rules (29 Nov 2026, docs/WEAPON_MODELS.md 'Generated recipes'):
  - a class's types share its motions: a character with a type of a class gets the class's other types by a weapon
    swap on its own model of that class (the class's "source" type when it has it: Knife for swords, Spear for
    lances, Tomahawk for axes; else its first type of the class);
  - a staff user (no sword, lance or axe of its own) gets every type of those classes on its staff model (Rod when
    it has one), as Marky's Blade on her Rod;
  - (15 Dec 2026, the owner's A) a gauntlet wearer (the rules' 'fist': Robby's Anchor) gets every type of those
    classes held in its gauntlet's fist (weapon_align 'fist': weaponanim.hold_weapon), its own animations kept;
  - (15 Dec 2026, the owner's A + A) a character with a converted animation (the rules' 'convert': Turk, the
    Minotaur's Attack close on his skeleton) gets the rule's types on its own model with that animation converted,
    the weapon in its mount (Turk's right claw) scaled to its height; the donors are every holder of the type,
    nearest in height first, whose weapon leaves the model within 552 polygons (the build takes the first that
    also fits the mesh buffer);
  - the weapon itself comes from the holder of that type nearest the character in height (Ratchet's anchor, from a
    much taller model, came out oversized on Harold);
  - recipes written by hand (recipes.json) win: their character and weapon are left out here;
  - only the rule's families (humanoid; centaurs have their own rule), and only slots with a weapon part of
    their own (80 of S3's character slots hold the weapon as a body part).
A recipe here is built like a hand-written one (weaponanim.build): base {own: slot}, weapon_from 'Name:{t}:slot'."""
import os, sys, json, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.join(HERE, '..', '..', 'data', 'weapon_models')
WORK = r'P:/Projects/Modding - SF3 Project/Work'


def generate(R, rules, hand=()):
    """rigs.json entries, the rules, hand-written recipes -> [recipe]"""
    chars = {}
    for k, e in R.items():
        if e['kind'] != 'character': continue
        # only slots with a weapon part of their own (part list 1): Edmund's knife and mace, Spiriel's halberd and
        # mace, Kate's bow are body parts, so nothing to swap in or take out
        if not any(p['role'] == 'weapon' for p in e['rig']['parts']): continue
        chars.setdefault(e['name'], {}).setdefault(e['tier'], {})[e['weapon_name']] = (e['slot'], e)
    done = {(r['name'], r['weapon']) for r in hand}
    height = lambda n: next(ts[t][w][1]['rig']['height'] for ts in [chars[n]] for t in sorted(ts, key=lambda x: abs(x - 1))
                            for w in ts[t])
    holders = {}
    for n, ts in chars.items():
        for t, ws in ts.items():
            for w, (slot, e) in ws.items(): holders.setdefault(w, {})[n] = slot

    def donor(w, n):
        c = [h for h in holders.get(w, {}) if h != n]
        if not c: return None
        h = min(c, key=lambda h: (abs(height(h) - height(n)), h))
        return f'{h}:{{t}}:{holders[w][h]}'

    def own_slot(ts, w):
        """its slot of type w, the same at every stage it has (else None)"""
        s = {ws[w][0] for ws in ts.values() if w in ws}
        return s.pop() if len(s) == 1 and all(w in ws for ws in ts.values()) else None

    out = []
    for n, ts in sorted(chars.items()):
        fam = next(iter(next(iter(ts.values())).values()))[1]['rig']['family']
        if fam not in rules['families']: continue
        have = set().union(*[set(ws) for ws in ts.values()])
        mine = [c for c, cl in rules['classes'].items() if have & set(cl['types'])]
        plan = []
        for c in mine:
            cl = rules['classes'][c]
            src = cl['source'] if cl['source'] in have else next(w for w in cl['types'] if w in have)
            plan += [(w, src, c) for w in cl['types'] if w not in have]
        st = rules['staff']
        if not mine and have & set(st['types']):
            src = st['prefer'] if st['prefer'] in have else next(w for w in st['types'] if w in have)
            plan += [(w, src, 'staff') for c in st['gets'] for w in rules['classes'][c]['types']]
        fs = rules.get('fist', {})
        if fs.get('characters', {}).get(n) in have:
            plan += [(w, fs['characters'][n], 'fist') for c in fs['gets'] for w in rules['classes'][c]['types']]
        for w, src, why in plan:
            if (n, w) in done: continue
            slot, dn = own_slot(ts, src), donor(w, n)
            if slot is None or dn is None: continue
            r = dict(name=n, weapon=w, batch=True, base={'own': slot}, weapon_from=dn, status='generated',
                     notes=f'{why} rule: its {src} model ({slot}) with {dn.split(":")[0]}\'s {w}')
            if why == 'fist': r['weapon_align'] = 'fist'; r['notes'] += ' in its fist'
            out.append(r)
    out += converted(R, rules, done, holders, height)
    out += centaurs(chars, rules, done, donor, own_slot)
    return out


def converted(R, rules, done, holders, height):
    """the convert rule: each type on the character's own slot with the rule's animations converted (weaponanim.build
    'convert'), the weapon from a list of candidates (every holder, nearest in height first, within 552 polygons by
    the rigs' weapon parts) scaled to the character's height"""
    C = rules.get('convert')
    if not C: return []
    wpoly = lambda e: sum(p['polygons'] for p in e['rig']['parts'] if p['role'] == 'weapon')
    out = []
    for n, spec in C['characters'].items():
        mine = [e for e in R.values() if e['kind'] == 'character' and e['name'] == n and e['slot'] == spec['slot']]
        if not mine: continue
        h, room = mine[0]['rig']['height'], 552 - max(e['rig']['polygons'] for e in mine)
        for w in C['types']:
            if (n, w) in done: continue
            cands = [f'{d}:{{t}}:{holders[w][d]}' for d in sorted((d for d in holders.get(w, {}) if d != n),
                                                                 key=lambda d: (abs(height(d) - h), d))
                     if all(wpoly(e) <= room for e in R.values() if e['kind'] == 'character' and e['name'] == d
                            and e['slot'] == holders[w][d])]
            if not cands: continue
            out.append(dict(name=n, weapon=w, batch=True, base={'own': spec['slot']}, convert=spec['anims'],
                            weapon_from=cands, weapon_scale='height', status='generated',
                            notes=f'convert rule: its own model ({spec["slot"]}) with '
                                  + ', '.join(f'{a} from {x["from"]}' for a, x in spec['anims'].items())
                                  + f'; the first of {len(cands)} {w}s that fits, scaled to its height'))
    return out


def centaurs(chars, rules, done, donor, own_slot):
    """the centaur rule: each new type's motions from a source drawn at random from its pool (fixed per character and
    weapon: random.Random('name|weapon')). A knight source's model of that type (its Lance model for a sword or an
    axe), the character's body fitted onto it as the knights share one skeleton; the weapon swapped in when the
    source's model holds another. The character itself drawn: its own model, as the humanoid rule. A monster source:
    pending (its weapon a body part, no Item or Magic)"""
    import random
    C = rules.get('centaurs')
    if not C: return []
    melee = [w for c in rules['classes'].values() for w in c['types']]
    out = []
    for n in C['characters']:
        ts = chars.get(n)
        if not ts: continue
        have = set().union(*[set(ws) for ws in ts.values()])
        for w in [x for x in melee + C['ranged'] if x not in have]:
            if (n, w) in done: continue
            pool = C['ranged_pool'] if w in C['ranged'] else C['melee_pool']
            src = random.Random(f'{n}|{w}').choice(pool)
            base = dict(name=n, weapon=w, batch=True, source=src)
            if src in C['monsters']:
                out.append(dict(base, base={'rig': C['monsters'][src]}, status='pending',
                                notes=f'centaur rule: {src}\'s motions (monster: its weapon a body part, no Item or '
                                      'Magic; waits for the converter)'))
                continue
            sts = chars.get(src, {})
            sh = set().union(*[set(ws) for ws in sts.values()]) if sts else set()
            st = w if w in sh else next((x for x in ('Lance', 'Spear', 'Halberd', 'Arrow') if x in sh), None)
            slot = own_slot(sts, st) if st else None
            if slot is None: continue
            r = dict(base, base={'own': slot} if src == n else {'rig': f'{src}:{{t}}:{slot}'}, status='generated',
                     notes=f'centaur rule: {src}\'s {st} model ({slot})')
            if st != w:
                dn = donor(w, n)
                if dn is None: continue
                r['weapon_from'] = dn; r['notes'] += f' with {dn.split(":")[0]}\'s {w}'
            out.append(r)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--rules', default=os.path.join(DATA, 'batch_rules.json'))
    ap.add_argument('--out', default=os.path.join(DATA, 'batch.json'))
    a = ap.parse_args()
    R = json.load(open(os.path.join(WORK, 'rigs', 'rigs.json'), encoding='utf-8'))
    rules = json.load(open(a.rules, encoding='utf-8'))
    hand = json.load(open(os.path.join(DATA, 'recipes.json'), encoding='utf-8'))['recipes']
    rec = generate(R, rules, hand)
    json.dump(dict(about='Generated by tools/randomizer/weaponbatch.py from batch_rules.json; do not edit by hand '
                         '(write a recipe in recipes.json instead: it wins).', recipes=rec),
              open(a.out, 'w', encoding='utf-8', newline='\n'), indent=1)
    by = {}
    for r in rec: by[r['notes'].split(' rule')[0]] = by.get(r['notes'].split(' rule')[0], 0) + 1
    print(len(rec), 'recipes', by)


if __name__ == '__main__':
    main()
