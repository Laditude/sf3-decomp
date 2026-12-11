"""Every catalog item (bug fixes, quality of life, tweaks, Extensions, packages, campaigns, films, ...) as one CSV: its
category path, broad tags, status, default, a brief description, and one extra row per setting.

    python -I tools/builder/mods_csv.py [OUT.csv]      (default: Work/reports/mods_<date>.csv)

Names and texts come from wording.xlsx (the builder's own wording); tags are a rough guess from the item's folder, its
x-type and its switches (graphics, sound, gameplay, interface, story, saves, engine, debug), for sorting only."""
import csv, datetime, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog, wording

TAG_RULES = [   # (tag, words looked for in the folder path, x-type and switches)
    ('sound', r'sound|music|voice|snd|pcm|audio'),
    ('graphics', r'graphic|film|tint|palette|colour|color|texture|glyph|shadow|camera|horizon|sprite|model|portrait|light|'
                 r'brightness|widescreen|animation|logo'),
    ('interface', r'menu|cursor|strip|status|icon|window|text(?!ure)|display|hud|list|counter|tracker|bookcase|ease-of-use'),
    ('story', r'campaign|scene|chapter|cutscene|gaiden|sync|jane|story|translation'),
    ('saves', r'save|storage'),
    ('debug', r'debug|instant|walk-through'),
    ('engine', r'extension|numbering|wide|bank|cart|engine|cd_stall|slowdown|queue|irq'),
    ('gameplay', r'battle|difficulty|special|item|weapon|spell|magic|exp|stat|promot|friendship|shop|merchant|blacksmith|'
                 r'monster|enemy|control|haggle|deal|reserve|randomi|class|move|counter|thaw|freeze|poison|boss|heal|challenge'),
]


def tags_of(it, path):
    hay = ' '.join([path, str(it.get('x-type', '')), ' '.join(it.get('switches', []) or []), it['id']]).lower()
    tags = [t for t, rx in TAG_RULES if re.search(rx, hay)]
    return ', '.join(tags) or 'gameplay'


ORDER = {'System': 0, 'Features': 1, 'Tweaks': 2, 'Packages': 3, 'Sync': 4, 'Gaiden': 5, 'Characters': 6}   # the sections' order


def item_rows():
    """(catalog, wording, rows): every catalog item but the templates as a row {category, subcategory, id, name, row
    'item', tags, status, scenarios, switches, description, item (its manifest)}, each followed by its settings' rows
    (row 'setting'), in the sections' order (ORDER), then category, subcategory and name. Also tools/builder/build_contents.py's
    loading (23 Nov 2026)"""
    cat = catalog.load()
    W = wording.load()
    rows = []
    for i, it in cat.items.items():
        if it.get('kind') in ('template',):
            continue
        parts = list(it.get('category') or [])
        cat1 = parts[0] if parts else ''
        sub = ' > '.join(parts[1:])
        rel = '/'.join(parts).lower()
        name = it.get('name') or W.get(f'item.{i}.name', i)
        desc = it.get('summary') or it.get('description') or ''
        rows.append({'category': cat1, 'subcategory': sub, 'id': i, 'name': name, 'row': 'item',
                     'tags': tags_of(it, rel), 'status': it.get('status', ''),
                     'scenarios': ', '.join(it.get('applies_to', []) or []),
                     'switches': ', '.join(it.get('switches', []) or []), 'description': desc, 'item': it})
        for s in it.get('settings', []) or []:
            sid = s.get('id', '')
            label = s.get('label') or sid
            sdesc = s.get('help') or ''
            choices = [(c.get('label') or str(c.get('value'))) if isinstance(c, dict) else str(c) for c in s.get('choices', []) or []]
            extra = (f"choices: {' / '.join(choices)}; " if choices else '') + \
                    (f"range {s.get('min')}-{s.get('max')}; " if 'min' in s or 'max' in s else '')
            rows.append({'category': cat1, 'subcategory': sub, 'id': f'{i}.{sid}', 'name': f'  setting: {label}', 'row': 'setting',
                         'tags': '', 'status': '', 'default': s.get('default', ''), 'scenarios': '', 'switches': '',
                         'description': (extra + sdesc).strip('; '), 'item': it, 'setting': s})
    for r in rows:      # (23 Nov 2026) a component of another item: listed beneath it, named "  component: ..."
        if r['row'] == 'item' and r['item'].get('component_of') in cat.items:
            r['name'] = f'  component: {r["name"]}'
    comp = {}
    for r in rows:
        if r['row'] == 'item' and r['item'].get('component_of') in cat.items:
            comp.setdefault(r['item']['component_of'], []).append(r)
    items = [r for r in rows if r['row'] == 'item' and r['id'] not in {c['id'] for cs in comp.values() for c in cs}]
    items.sort(key=lambda r: (ORDER.get(r['category'], 9), r['category'], r['subcategory'], r['name'].lower()))
    by = {}
    for r in rows:
        if r['row'] == 'setting':
            by.setdefault(r['id'].split('.')[0], []).append(r)
    final = []
    for r in items:
        final.append(r)
        final.extend(by.get(r['id'], []))
        for c in sorted(comp.get(r['id'], []), key=lambda c: c['name'].lower()):
            c['category'], c['subcategory'] = r['category'], r['subcategory']
            final.append(c)
            final.extend(by.get(c['id'], []))
    return cat, W, final


def main():
    work = os.environ.get('SF3_WORK') or os.path.join(HERE, '..', '..', '..', '..', 'Work')
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(work, 'reports', f'mods_{datetime.date.today():%Y-%m-%d}.csv')
    out = os.path.abspath(out)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    cat, W, final = item_rows()
    tmpl = cat.items.get('definitive')
    on = set(catalog.default_on(cat, tmpl)) if tmpl else set()
    for r in final:
        if r['row'] == 'item':
            r['on in the Definitive by default'] = 'yes' if r['id'] in on and r['status'] == 'available' else 'no'
        else:
            r['on in the Definitive by default'] = f"default: {r['default']}"
    items = [r for r in final if r['row'] == 'item']
    cols = ['category', 'subcategory', 'name', 'id', 'row', 'tags', 'status', 'on in the Definitive by default', 'scenarios',
            'switches', 'description']
    with open(out, 'w', encoding='utf-8-sig', newline='') as f:
        w = csv.DictWriter(f, fieldnames=cols, extrasaction='ignore')
        w.writeheader()
        w.writerows(final)
    print(f'{len(items)} items, {len(final) - len(items)} settings -> {out}')


if __name__ == '__main__':
    main()
