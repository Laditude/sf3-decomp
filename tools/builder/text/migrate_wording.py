"""ONE-OFF (15 Nov 2026): builds tools/builder/text/wording.xlsx from the words that were written in the builder's code and in
tools/builder/catalog/**.json, and takes the display text out of the catalog JSON. It ran once, together with the edit that
replaced the literals in the JS and Python code with keys; it cannot run again (the words are no longer in the code). Kept as
the record of how each key was made. New text goes in with wording.set_text(key, where, text) or straight into the xlsx.

    python tools/builder/text/migrate_wording.py JS_ROWS.json PY_ROWS.json     (the rows the two code conversions produced)
"""
import os, sys, json, re

HERE = os.path.dirname(os.path.abspath(__file__))
BUILDER = os.path.dirname(HERE)
sys.path.insert(0, BUILDER)
import wording

CATALOG = os.path.join(BUILDER, 'catalog')

NAV = [  # the fixed text of index.html
    ('ui.nav.title', 'SF3Sync Builder'), ('ui.nav.brand', 'SF3Sync'), ('ui.nav.brand_sub', 'Builder'), ('ui.nav.sections', 'Sections'),
    ('ui.nav.build', 'Build'), ('ui.nav.randomizer', 'Randomizer'), ('ui.nav.editors', 'Editors'), ('ui.nav.discs', 'Discs'),
    ('ui.nav.patch', 'Patch an image'), ('ui.nav.settings', 'Settings'), ('ui.nav.theme', 'Theme'),
]

# text that lived in tables at the top of a module, and text written by hand in the conversion: (key, where, text)
MANUAL = json.load(open(os.path.join(HERE, 'manual_rows.json'), encoding='utf-8')) if os.path.isfile(os.path.join(HERE, 'manual_rows.json')) else []


def lines_of(v):
    return '\n'.join(v) if isinstance(v, list) else v


def folder_names(d):
    """the display names of the folders from the catalog root to D"""
    rel = os.path.relpath(d, CATALOG)
    if rel == '.': return []
    out, cur = [], CATALOG
    for part in rel.split(os.sep):
        cur = os.path.join(cur, part)
        meta = {}
        p = os.path.join(cur, 'folder.json')
        if os.path.isfile(p): meta = json.load(open(p, encoding='utf-8'))
        out.append(meta.get('name') or ('Templates' if part == 'editions' else part.replace('-', ' ').capitalize()))
    return out


def dump_json(path, m):
    open(path, 'w', encoding='utf-8', newline='\n').write(json.dumps(m, indent=2, ensure_ascii=False) + '\n')


def catalog_rows():
    rows = []
    for d, dirs, files in os.walk(CATALOG):
        dirs.sort()
        names = folder_names(d)
        where_dir = ' > '.join(names)
        for f in sorted(files):
            if not f.endswith('.json'): continue
            path = os.path.join(d, f)
            m = json.load(open(path, encoding='utf-8'))
            if f == 'folder.json':
                rel = os.path.relpath(d, CATALOG).replace(os.sep, '.')
                if rel == '.': continue
                where = 'Catalog folder: ' + where_dir
                for k in ('name', 'description'):
                    if k in m:
                        if str(m[k]).strip(): rows.append((f'folder.{rel}.{k}', where, lines_of(m[k]), ''))
                        del m[k]
                dump_json(path, m)
                continue
            i = m['id']
            where = 'Catalog: ' + (where_dir + ' > ' if where_dir else '') + (m.get('name') or i)
            def add(key, text, note=''):
                if isinstance(text, str) and text.strip(): rows.append((f'item.{i}.{key}', where, text, note))
            for k in ('name', 'summary', 'description', 'notes'):
                if k in m:
                    add(k, lines_of(m[k]) if k != 'description' or not isinstance(m[k], list) else '\n\n'.join(m[k]))
                    del m[k]
            for k in ('changes', 'known_issues'):
                if k in m:
                    add(k, '\n'.join(m[k]), 'One line per entry.')
                    del m[k]
            if 'target_notes' in m:
                for t, text in m['target_notes'].items(): add(f'target_notes.{t}', text)
                del m['target_notes']
            if isinstance(m.get('auto'), dict) and 'when' in m['auto']:
                add('auto_when', m['auto'].pop('when'))
            for s in m.get('settings') or []:
                for k in ('label', 'help'):
                    if k in s: add(f'setting.{s["id"]}.{k}', s.pop(k))
                for c in s.get('choices') or []:
                    if 'label' in c: add(f'setting.{s["id"]}.choice.{c["value"]}', c.pop('label'))
            for lim in m.get('limits') or []:
                for k in ('label', 'note', 'text'):
                    if k in lim: add(f'limit.{lim["id"]}.{k}', lim.pop(k))
            dump_json(path, m)
    return rows


def note_for(key, text):
    names = list(dict.fromkeys(re.findall(r'\{(\w+)\}', text)))
    out = []
    if names: out.append('Fills in: ' + ', '.join('{' + n + '}' for n in names) + '. Keep the braces.')
    if key.endswith('_one'): out.append('Used instead of the key without _one when the number is 1.')
    return ' '.join(out)


def main():
    js = json.load(open(sys.argv[1], encoding='utf-8'))
    py = json.load(open(sys.argv[2], encoding='utf-8'))
    rows = []
    for k, w, t, n in js: rows.append((k, w, t, n))
    for k, t in NAV: rows.append((k, 'Every page: the top bar', t, ''))
    for k, w, t in py: rows.append((k, w, t, ''))
    for k, w, t in MANUAL: rows.append((k, w, t, ''))
    rows += catalog_rows()
    seen = {}
    out = []
    for k, w, t, n in rows:
        if k in seen: raise SystemExit('duplicate key ' + k)
        seen[k] = 1
        out.append((k, w, t, n or note_for(k, t)))
    wording._write_rows(out)
    print(wording.dump(), 'keys written')


if __name__ == '__main__':
    main()
