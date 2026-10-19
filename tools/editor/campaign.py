"""The campaign map for the scene editor (tools/editor/server.py /campaign): every scene of every bank and
how the game moves between them, from the data the game itself uses.

- Moves: each scene's section of its scene file's warp table (header slot 2; X002 0x0602C6F8 resolves
  an exit id through it, docs/ENGINE_NOTES.md): doors and event exits of rooms, a battle's exits 1
  (victory), 2 (defeat) and 62 (retreat). A word applies while its guard flag is clear (0xFFF: none);
  the resolver takes the first that applies, so later words for the same exit are what happens once
  the earlier guards are set. Scene changes a scene makes by writing the scene number itself (exit 999)
  are not in the tables and not shown.
- campaign.json: portals (the new-game starts), hand-overs between banks, detours within one.
- Compiled scenes (scenes/): their rows, their room's doors, their `go to scene` directions.
- Bridging scenes: a new compiled scene on a move A -> B, reached through a detour (fires once).
"""
import os, re, json, struct

B = 0x0605E000
BATTLE_EXITS = {1: 'victory', 2: 'defeat', 62: 'retreat'}
PLACE_BASE = {1: 0x593, 2: 0x1E5, 3: 0x20B}          # place names in each source disc's dialogue banks
START = {0: 0x2B, 1: 0x26, 2: 0x2E, 3: 0x0E}         # the new game's first scene (campaign.json portals)


def warp_sections(x1):
    """{section scene: [(exit, scene, entry, guard)]} of a scene file, or {}"""
    if len(x1) < 0x40 or struct.unpack_from('>I', x1, 0)[0] != 0xD001402B: return {}
    p = struct.unpack_from('>I', x1, 0x18)[0]
    if not B <= p < B + len(x1): return {}
    a, out, cur = p - B, {}, None
    while a + 4 <= len(x1):
        w = struct.unpack_from('>I', x1, a)[0]; a += 4
        if w == 0x1FF: break
        if w & 0xFFFFFE00 == 0: cur = w; out.setdefault(cur, []); continue
        out.setdefault(cur, []).append(((w >> 9) & 0x3F, w & 0x1FF, w >> 27, (w >> 15) & 0xFFF))
    return out


def place_names(disc, x5lib, bank):
    """{scene: place name} for a bank: S3's from its dialogue bank (0x20A + scene), the ported scenarios'
    from their own discs (as SF3X's bank data carries them)"""
    def clean(codes): return re.sub(r'\{[^}]*\}', '', x5lib.codes_to_text(codes)).strip()
    try:
        if bank == 0:
            name, data = disc.file(disc.row(78)['x5'])
            x5, base = x5lib.X5(data, name), 0x20A
        else:
            tag = {1: 'S1', 2: 'S2', 3: 'PD'}[bank]
            from iso import Iso
            iso = Iso(x5lib.DISCS[tag])
            e = next(e for e in iso.walk() if e['name'].startswith('X5') and e['size'] > 20000)
            x5, base = x5lib.X5(iso.read(e['lba'], e['size']), e['name']), PLACE_BASE[bank]
        return {n: clean(x5.strings[base + n]) for n in range(0, max(0, len(x5.strings) - base)) if n < 0x1C0}
    except Exception:
        return {}


def survey(disc, x5lib, scenes, campaign, parse_script):
    """the whole map: banks with nodes and moves, hand-overs, compiled scenes"""
    banks = []
    for info in disc.banks():
        b = info['bank']
        if info.get('mixed'):                   # a mixed monster bank: its compiled scenes are all its rows
            banks.append({'bank': b, 'name': info['name'], 'start': info.get('start'), 'nodes': [], 'edges': [], 'first_new': 0, 'mixed': True})
            continue
        s = disc.source(b)
        places = place_names(disc, x5lib, b)
        battle_ids = {}
        nodes, edges = [], []
        cache = {}
        for n in range(s.nrows()):
            name = disc.room_name(n, b)
            note = disc.notes[b][n] if b else ''
            if not name or 'not ported' in note or 'padding' in note: continue
            r = s.row(n)
            kind = 'battle' if 'BTL' in name and r['chp'] else 'field'
            if kind == 'battle': battle_ids[r['chp']] = n
            nodes.append({'id': n, 'name': name.replace('.BIN', ''), 'place': places.get(n, ''), 'kind': kind,
                          'location': r['location'], 'battle': r['chp'] if kind == 'battle' else None})
            if r['x1'] not in cache:
                try: cache[r['x1']] = warp_sections(s.read(r['x1']))
                except Exception: cache[r['x1']] = {}
            seen = set()
            for ex, to, en, guard in cache[r['x1']].get(n, []):
                if (ex, to, en, guard) in seen: continue
                seen.add((ex, to, en, guard))
                label = BATTLE_EXITS.get(ex, f'exit {ex}') if kind == 'battle' else ('any exit' if ex == 63 else f'exit {ex}')
                edges.append({'from': n, 'to': to, 'entry': en, 'exit': ex, 'guard': None if guard == 0xFFF else guard,
                              'kind': BATTLE_EXITS.get(ex, 'exit') if kind == 'battle' else 'exit', 'label': label})
        # guard flags 0x380 + battle id: "until battle ... is won" (S3's and the ports' battle-won flags)
        for e in edges:
            g = e['guard']
            if g is not None and 0x380 <= g < 0x400 and (g - 0x380) in battle_ids:
                e['guard_note'] = f'until {nodes_by(nodes, battle_ids[g - 0x380])} is won'
        banks.append({'bank': b, 'name': info['name'], 'start': START.get(b), 'nodes': nodes, 'edges': edges,
                      'first_new': info['first_new']})
    # compiled scenes: nodes in their banks, with their room's doors and their go-to directions
    for sc in scenes:
        bk = next((x for x in banks if x['bank'] == sc['bank']), None)
        if not bk or sc['scene'] is None: continue
        n = int(sc['scene'])
        base = sc['base']
        bk['nodes'] = [x for x in bk['nodes'] if x['id'] != n]
        on = next((x['place'] or x['name'] for x in bk['nodes'] if x['id'] == base), base)
        if bk.get('mixed'): on = f'{("S3", "S1", "S2", "PD")[sc.get("room_bank", 0)]} {"battle" if sc.get("battle") else "room"} {base}'
        bk['nodes'].append({'id': n, 'name': sc['name'], 'place': f'{sc["name"]} (on {on})',
                            'kind': 'battle' if sc.get('battle') else 'compiled', 'scene_folder': sc['name'], 'base': base})
        if sc.get('links') is not None:          # its own doors (a scene on any map)
            for l in sc['links']:
                bk['edges'].append({'from': n, 'to': int(str(l['to'][0]), 0), 'entry': int(str(l['to'][1]), 0),
                                    'exit': int(str(l['door']), 0), 'guard': int(str(l['until']), 0) if l.get('until') else None, 'kind': 'exit', 'label': f'exit {l["door"]}'})
        else:
            for e in [e for e in bk['edges'] if e['from'] == base and e['kind'] == 'exit']:
                bk['edges'].append(dict(e, **{'from': n}))
        for to, en in parse_script(sc['name']):
            bk['edges'].append({'from': n, 'to': to, 'entry': en, 'exit': None, 'guard': None, 'kind': 'goto',
                                'label': 'go to'})
    # campaign.json: hand-overs (across banks) and detours (within one)
    links = []
    for k, h in enumerate(campaign.get('handovers', [])):
        num = lambda v: int(v, 0) if isinstance(v, str) else int(v)
        d = {'index': k, 'bank': num(h['bank']), 'from': num(h['from']), 'to': num(h['to']), 'note': h.get('note', ''),
             'flag': h.get('flag'), 'test': bool(h.get('test'))}
        if 'go' in h: d.update(go_bank=num(h['go']['bank']), go_scene=num(h['go']['scene']), go_entry=num(h['go'].get('entry', 0)))
        else: d.update(resume=num(h['resume']))
        links.append(d)
    return {'banks': banks, 'handovers': links}


def nodes_by(nodes, n):
    x = next((x for x in nodes if x['id'] == n), None)
    return (x['place'] or x['name']) if x else f'scene {n}'


def _handovers(s):
    """(objects [(start, end)], list end) of campaign.json's hand-over list, by bracket matching (the file
    has hand-formatted sections elsewhere, so it is edited as text, never rewritten whole)"""
    i = s.index('"handovers": [')
    depth, j, objs, start = 0, i + len('"handovers": '), [], None
    while True:
        c = s[j]
        if c in '[{':
            depth += 1
            if c == '{' and depth == 2: start = j
        elif c in ']}':
            depth -= 1
            if c == '}' and depth == 1: objs.append((start, j + 1))
            if depth == 0: break
        elif c == '"':                           # skip strings
            j += 1
            while s[j] != '"': j += 2 if s[j] == '\\' else 1
        j += 1
    return objs, j


def set_detour_test(path, bank, scene, test):
    """a detour into a compiled scene follows the scene's "test" (test-only scenes' detours only in test builds)"""
    s = open(path, encoding='utf-8').read()
    nl = '\r\n' if '\r\n' in s else '\n'
    objs, _ = _handovers(s)
    changed = False
    for a, b in reversed(objs):
        h = json.loads(s[a:b])
        go = h.get('go') or {}
        if int(str(go.get('bank', -1)), 0) != bank or int(str(go.get('scene', -1)), 0) != scene: continue
        if bool(h.get('test')) == bool(test): continue
        if test: h['test'] = True
        else: h.pop('test', None)
        s = s[:a] + json.dumps(h, indent=2, ensure_ascii=False).replace('\n', nl + '    ') + s[b:]
        changed = True
    if changed:
        json.loads(s)
        open(path, 'w', encoding='utf-8', newline='').write(s)


def add_detour(path, bank, frm, to, go_scene, go_entry, flag=None, note='', test=False):
    """append a detour to campaign.json's hand-overs (the file's own formatting kept)"""
    s = open(path, encoding='utf-8').read()
    _, j = _handovers(s)
    entry = {'bank': bank, 'from': frm, 'to': to, 'go': {'bank': bank, 'scene': go_scene, 'entry': go_entry}}
    if flag is not None: entry['flag'] = flag
    if test: entry['test'] = True
    entry['note'] = note
    nl = '\r\n' if '\r\n' in s else '\n'
    text = json.dumps(entry, indent=2, ensure_ascii=False).replace('\n', nl + '    ')
    k = j - 1
    while s[k] in ' \r\n': k -= 1                # the last element's end
    sep = ',' if s[k] != '[' else ''
    s = s[:k + 1] + sep + nl + '    ' + text + nl + '  ' + s[j:]
    json.loads(s)                                # still valid JSON
    open(path, 'w', encoding='utf-8', newline='').write(s)


def remove_detours(path, bank, scene):
    """drop campaign.json's hand-overs that go to (bank, scene) (a deleted compiled scene's detours);
    returns how many"""
    s = open(path, encoding='utf-8').read()
    objs, _ = _handovers(s)
    n = 0
    for a, b in reversed(objs):
        go = json.loads(s[a:b]).get('go') or {}
        if int(str(go.get('bank', -1)), 0) != bank or int(str(go.get('scene', -1)), 0) != scene: continue
        k = a - 1
        while s[k] in ' \r\n\t': k -= 1
        if s[k] == ',': s = s[:k] + s[b:]                     # ", {...}": from the comma before it
        else:                                                 # the first: up to the next element
            m = b
            while s[m] in ' \r\n\t': m += 1
            s = s[:a] + (s[m + 1:].lstrip(' \r\n\t') if s[m] == ',' else s[b:])
        n += 1
    if n:
        json.loads(s)
        open(path, 'w', encoding='utf-8', newline='').write(s)
    return n
