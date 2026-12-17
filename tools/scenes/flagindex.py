#!/usr/bin/env python3
"""Story flags: the project's flag names (scenes/flags.json) and every use of a flag in the scenes, the campaign
and the mixed banks, per bank (the scene editor's Flags list; the compiler takes the names in scripts).

    python -I tools/scenes/flagindex.py [BANK]        # the index as text

scenes/flags.json: {"flags": [{"bank": 0, "flag": "0xF88", "name": "F_RECRUIT_JOINED", "note": "..."}]}. A name is a
C identifier; a script of that bank can write it wherever a flag number goes (set flag F_RECRUIT_JOINED). Each bank
keeps its own flag array (cart/banks.c), so the same number means different things in different banks; the
shared flags of campaign.json are the same in all.
"""
import json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
SCENES = os.path.join(ROOT, 'scenes')
REGISTRY = os.path.join(SCENES, 'flags.json')
CAMPAIGN = os.path.join(ROOT, 'patches', 'sf3x', 'campaign.json')

# what the engine and the project do with ranges of flag numbers (docs/ENGINE_NOTES.md; research 17 Oct 2026)
RANGES = [
    (0x100, 0x1FF, 'engine', 'engine and system flags (0x109 save menu, 0x111 debug, 0x116 cutscene...): kept across scenes'),
    (0x200, 0x2FF, 'temporary', 'cleared on every scene change'),
    (0x300, 0x37F, 'location', 'location flags: cleared when the location changes or a battle loads'),
    (0x380, 0x3FF, 'battle', 'battle-won flags (one per battle id)'),
    (0xD00, 0xD7F, 'free', 'free in Scenario 3'),
    (0xD80, 0xDFF, 'introonce', 'OPT_INTRO_ONCE marks: a name heading shown (0-63 unit ids, 64-127 decomp/include/intro_once_names.h)'),
    (0xE00, 0xEFF, 'chests', 'compiled scenes\' chests and barrels (free in Scenario 3)'),
    (0xF00, 0xF87, 's3chests', 'Scenario 3\'s own chests (bank 0)'),
    (0xF88, 0xFBF, 'events', 'SF3Sync\'s event flags (free in Scenario 3)'),
    (0xFD8, 0xFFF, 'options', 'the options\' Difficulty page (OPT_DIFFICULTY_CONFIG, config_page.h CFG_FB_DC1-5): shared by every scenario'),
]
NAME = re.compile(r'[A-Za-z_][A-Za-z0-9_]*$')


def range_of(f):
    return next((r for r in RANGES if r[0] <= f <= r[1]), None)


def num(v):
    v = str(v).strip()
    try: return int(v, 0)
    except ValueError: return None


def registry():
    """[{bank, flag, name, note}] from scenes/flags.json"""
    if not os.path.exists(REGISTRY): return []
    out = []
    for e in json.load(open(REGISTRY, encoding='utf-8')).get('flags', []):
        f = num(e.get('flag'))
        if f is None: continue
        out.append({'bank': int(e.get('bank', 0)), 'flag': f, 'name': e.get('name', ''), 'note': e.get('note', '')})
    return out


def bad_name(nm):
    """why a flag name can't be used, or None (it must be a C identifier free in the scene SDK: screenplay.reserved)"""
    if not NAME.match(nm): return f'{nm}: a name is letters, digits and _ (not first a digit)'
    sys.path.insert(0, HERE)
    import screenplay
    return screenplay.reserved(nm)


def names_for(bank):
    """{NAME: flag} of a bank's named flags (a script's predefined names; unusable names left out, report() warns)"""
    return {e['name']: e['flag'] for e in registry() if e['bank'] == bank and e['name'] and not bad_name(e['name'])}


def save_registry(entries):
    """write scenes/flags.json from [{bank, flag, name, note}] (empty names and notes dropped), checked"""
    seen, out = {}, []
    for e in entries:
        f = num(e.get('flag')); b = int(e.get('bank', 0)); nm = (e.get('name') or '').strip(); note = (e.get('note') or '').strip()
        if f is None or not 0 <= f <= 0xFFF: raise ValueError(f'flag {e.get("flag")}: 0..0xFFF')
        if nm and bad_name(nm): raise ValueError(bad_name(nm))
        if nm and (b, nm) in seen and seen[(b, nm)] != f: raise ValueError(f'bank {b}: {nm} names two flags')
        if not nm and not note: continue
        if nm: seen[(b, nm)] = f
        out.append({'bank': b, 'flag': f'0x{f:03X}', 'name': nm, **({'note': note} if note else {})})
    out.sort(key=lambda e: (e['bank'], int(e['flag'], 16)))
    open(REGISTRY, 'w', encoding='utf-8', newline='\n').write(json.dumps({
        '_comment': 'Story flag names per bank (tools/scenes/flagindex.py; the scene editor\'s Flags list). A script of '
                    'the bank can use a name wherever a flag number goes.', 'flags': out}, indent=2) + '\n')


def index():
    """{(bank, flag): {'name', 'note', 'uses': [{'scene', 'where'}]}}: the registry's flags and every use in scenes/
    (script.sfs, C sources, scene.json), campaign.json (shared flags: bank -1; hand-overs) and scenes/banks
    (flags a Gaiden's COMPLETE carries)"""
    out = {}
    def at(b, f): return out.setdefault((b, f), {'name': '', 'note': '', 'uses': []})
    for e in registry():
        x = at(e['bank'], e['flag']); x['name'], x['note'] = e['name'], e['note']
    for d in sorted(os.listdir(SCENES)):
        p = os.path.join(SCENES, d, 'scene.json')
        if not os.path.exists(p): continue
        cfg = json.load(open(p, encoding='utf-8'))
        b = num(cfg.get('bank', 0)) or 0
        known = names_for(b)
        def use(v, where, defs=None):
            f = num(v) if num(v) is not None else (defs or {}).get(str(v).strip(), known.get(str(v).strip()))
            if f is not None and 0 <= f <= 0xFFF: at(b, f)['uses'].append({'scene': d, 'where': where})
        for k, c in enumerate(cfg.get('chests', [])):
            if 'flag' in c: use(c['flag'], f'chest {k} opened' + (f' (base chest {c["base"]})' if 'base' in c else ''))
        for k, a in enumerate((cfg.get('battle') or {}).get('add', [])):
            if 'flag' in a: use(a['flag'], f'barrel broken (battle add {k})')
            if a.get('until_flag'): use(a['until_flag'], f'tests it: added monster {k} waits for it (battle add)')
        for l in cfg.get('links') or []:
            if l.get('until'): use(l['until'], f'tests it: door {l.get("door")} leads to scene {l["to"][0]} until it is set')
        for k, v in ((cfg.get('battle') or {}).get('slots') or {}).items():
            if isinstance(v, dict) and v.get('until_flag'): use(v['until_flag'], f'tests it: monster slot {k} waits for it')
        for e in cfg.get('entries', []):
            if num(e.get('flag', -1)) not in (None, -1, 0xFFFF): use(e['flag'], f'arrival point {e.get("id")} needs it')
        for a in cfg.get('actors', []):
            c = num(a.get('cond', 0xFFFF))
            if c is not None and c != 0xFFFF: use(c & 0xFFF, f'actor {a.get("name")} shown while {"set" if c & 0x1000 else "clear"}')
        sp = os.path.join(SCENES, d, cfg.get('script', 'script.sfs'))
        if os.path.exists(sp):
            defs = {}
            for n, line in enumerate(open(sp, encoding='utf-8').read().splitlines(), 1):
                s = line.strip()
                m = re.match(r'define\s+(\w+)\s*=\s*(\S+)', s, re.I)
                if m and num(m.group(2)) is not None: defs[m.group(1)] = num(m.group(2)); continue
                m = re.match(r'counter\s+(\w+)\s*=\s*(\S+)', s, re.I)    # a counter: the 8 flags from its id
                if m:
                    f0 = num(m.group(2)) if num(m.group(2)) is not None else defs.get(m.group(2), known.get(m.group(2)))
                    if f0 is not None:
                        for f in range(f0, f0 + 8): use(f, f'counter {m.group(1)} (one of its 8 flags, script line {n})')
                    continue
                m = (re.search(r'(?:^|\[)\s*(set|clear)\s+flag\s+([^\]\s]+)', s, re.I)      # directions: [set flag F]
                     or re.match(r'if\s+(not\s+)?flag\s+(\S+?)\s*:', s, re.I)
                     or re.match(r'(?:on\s+step|step\s+on|on\s+examine|examine)\s.*?\sif\s+(not\s+)?flag\s+(\S+?)\s*:', s, re.I))
                if m:
                    verb = m.group(1).strip().lower() if m.group(1) else 'if'
                    use(m.group(2), {'set': 'sets it', 'clear': 'clears it', 'not': 'tests it (not)'}.get(verb, 'tests it') + f' (script line {n})', defs)
        for fn in cfg.get('sources', []) or [x for x in os.listdir(os.path.join(SCENES, d)) if x.endswith('.c')]:
            fp = os.path.join(SCENES, d, fn)
            if not os.path.exists(fp): continue
            src = open(fp, encoding='utf-8', errors='replace').read()
            defs = {m.group(1): num(m.group(2)) for m in re.finditer(r'#define\s+(\w+)\s+(0x[0-9A-Fa-f]+|\d+)', src)}
            for n, line in enumerate(src.splitlines(), 1):
                for m in re.finditer(r'flag_(set|test|clear)\s*\(\s*(\w+)\s*\)', line):
                    use(m.group(2), {'set': 'sets it', 'test': 'tests it', 'clear': 'clears it'}[m.group(1)] + f' ({fn} line {n})', defs)
    if os.path.exists(CAMPAIGN):
        cam = json.load(open(CAMPAIGN, encoding='utf-8'))
        for k, h in enumerate(cam.get('handovers', [])):
            if 'flag' in h and num(h['flag']) is not None:
                at(num(h['bank']), num(h['flag']))['uses'].append({'scene': 'campaign.json', 'where': f'hand-over {k} waits for it'})
    bd = os.path.join(SCENES, 'banks')
    if os.path.isdir(bd):
        for fn in sorted(os.listdir(bd)):
            if not fn.endswith('.json'): continue
            d = json.load(open(os.path.join(bd, fn), encoding='utf-8'))
            for v in (d.get('complete') or {}).get('carry_flags', []):
                a, _, z = str(v).partition('-')
                lo, hi = num(a), num(z or a)
                if lo is None or hi is None or hi - lo > 0x100: continue
                for f in range(lo, hi + 1):
                    at(num(d.get('bank')), f)['uses'].append({'scene': f'banks/{fn}', 'where': 'carried by its COMPLETE save'})
    return out


def shared():
    """[(first, last)] of campaign.json's shared flags (the same in every bank)"""
    out = []
    if os.path.exists(CAMPAIGN):
        for v in json.load(open(CAMPAIGN, encoding='utf-8')).get('shared_flags', []):
            a, _, z = str(v).partition('-')
            if num(a) is not None and num(z or a) is not None: out.append((num(a), num(z or a)))
    return out


def report():
    """{'flags': [{bank, flag, name, note, range, shared, uses, warnings}], 'shared': [[first, last]], 'ranges'}"""
    sh = shared()
    out = []
    for (b, f), x in sorted(index().items(), key=lambda kv: (kv[0][0], kv[0][1])):
        r = range_of(f)
        warn = []
        if r and r[2] in ('engine', 'temporary', 'location', 'battle') and any('sets' in u['where'] or 'chest' in u['where'] or 'barrel' in u['where'] for u in x['uses']):
            warn.append(r[3])
        if r and r[2] == 's3chests' and b == 0 and x['uses']: warn.append('Scenario 3 uses it for one of its chests')
        if sum(1 for u in x['uses'] if u['where'].startswith(('chest', 'barrel'))) > 1: warn.append('more than one chest or barrel keeps it')
        cnt = {u['where'].split(' (')[0] for u in x['uses'] if u['where'].startswith('counter ')}
        if cnt and (len(cnt) > 1 or any(not u['where'].startswith('counter ') for u in x['uses'])):
            warn.append(f'part of {", ".join(sorted(cnt))} (a byte of 8 flags), and used for something else too')
        if x['name'] and bad_name(x['name']): warn.append("the name can't be used in scripts: " + bad_name(x['name']))
        out.append({'bank': b, 'flag': f, 'name': x['name'], 'note': x['note'], 'range': r[3] if r else '',
                    'shared': any(a <= f <= z for a, z in sh), 'uses': x['uses'], 'warnings': warn})
    return {'flags': out, 'shared': sh, 'ranges': [[a, z, k, t] for a, z, k, t in RANGES]}


if __name__ == '__main__':
    want = int(sys.argv[1]) if len(sys.argv) > 1 else None
    rp = report()
    print('shared by every bank: ' + ', '.join(f'0x{a:03X}-0x{z:03X}' for a, z in rp['shared']))
    for e in rp['flags']:
        if want is not None and e['bank'] != want: continue
        print(f'bank {e["bank"]:>2} 0x{e["flag"]:03X} {e["name"] or "-":24} ' + '; '.join(f'{u["scene"]}: {u["where"]}' for u in e['uses'])
              + ''.join(f'  !! {w}' for w in e['warnings']))
