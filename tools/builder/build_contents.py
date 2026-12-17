"""An image's contents for the user (23 Nov 2026, docs/ENGINEERING_LOG.md): every catalog item, on or off, and why, from the
image's build record (<image>.sf3sync.json) and the catalog as it is now.  Since 25 Nov 2026 the campaign items the catalog can't tell (Campaign select, Synchronology, Scenario 1 and 2 campaigns) are read from the image itself.

    python -I tools/builder/build_contents.py IMAGE [--out FILE]

IMAGE: the image's .cue, its .sf3sync.json, or the folder that holds one. Writes CONTENTS.txt beside the image (or
--out). Each item is IN (in the image) or OFF, with the reason:
  IN   Core (always on) / built in (the engine does it) / on by default / enabled for this build / an Extension,
       turned on because ...
  OFF  planned, not built / not available for this template (why) / excluded by the template / off by default (a
       default-off folder) / not in this build though on by default (switched off, or new since) / an Extension
       nothing needs / needs ..., which is off /
       not chosen (off by default)
An item the plan had on that the image still lacks is OFF with its reason: planned (a forced build passes planned items
over), or a switch-only recipe (the Scenario 3 recipe applies only the engine switches). Settings are listed with their
values (the default named). The loading is tools/builder/mods_csv.py's (item_rows)."""
import os, re, sys, json, argparse, datetime
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog, mods_csv

RECORD_EXT = '.sf3sync.json'
SWITCH_ONLY_RECIPES = ('s3-base', 's3-reference', 'definitive-s3', 'complete-s3')   # recipes.py: they apply engine switches only


def record_of(image):
    """(record path, record) for IMAGE: a .cue, a record, or a folder with one record"""
    p = os.path.abspath(image)
    if os.path.isdir(p):
        recs = [f for f in sorted(os.listdir(p)) if f.endswith(RECORD_EXT)]
        if len(recs) != 1: sys.exit(f'{image}: {len(recs)} build records in the folder (one wanted)')
        p = os.path.join(p, recs[0])
    elif p.lower().endswith('.cue'):
        p = p[:-4] + RECORD_EXT
    if not os.path.isfile(p): sys.exit(f'{p}: no build record')
    return p, json.load(open(p, encoding='utf-8'))


def _flag_files(rec_path):
    """the build's flags.txt files (what each stage was compiled with) beside the image: build_work/<name>/banks/**/flags.txt"""
    base = os.path.join(os.path.dirname(rec_path), 'build_work')
    out = []
    if os.path.isdir(base):
        for root, _, files in os.walk(base):
            if 'flags.txt' in files and os.sep + 'banks' + os.sep in root + os.sep: out.append(os.path.join(root, 'flags.txt'))
    return sorted(out)


def _image_report(rec_path):
    """the image step's own report (build_work/*/banks/images/*/image.txt: what it put on the disc), or ''"""
    base = os.path.join(os.path.dirname(rec_path), 'build_work')
    for root, _, files in os.walk(base):
        if 'image.txt' in files and os.sep + 'images' + os.sep in root + os.sep:
            return open(os.path.join(root, 'image.txt'), encoding='utf-8', errors='replace').read()
    return ''


def image_facts(rec_path, rec):
    """(25 Nov 2026) what the image really has, for the items the catalog's labels can't tell: {item id: (True / False, where it
    was seen)}. From the build record's own `image_has` (the recipe writes it), the image step's report (image.txt: the
    Campaign select's overlay and file id, the scenarios' directories) and the build's flags.txt files (-DBANK_SYNC=1); an
    item no source speaks of is left out"""
    out, has, rep = {}, rec.get('image_has') or {}, _image_report(rec_path)
    flags = _flag_files(rec_path)
    if 'synchronology' in has: out['chronological-cut'] = (bool(has['synchronology']), 'the build record')
    elif flags:
        on = any('-DBANK_SYNC=1' in open(f, encoding='utf-8', errors='replace').read().split() for f in flags)
        out['chronological-cut'] = (on, "the build's flags.txt files: -DBANK_SYNC=1 " + ('in them' if on else 'in none'))
    if rep and 'all-in-one' in rep.splitlines()[0]:
        m = re.search(r'^campsel: .*; file (\d+)', rep, re.M)
        out['new-opening-menu'] = (bool(m), f"the image report: the Campaign select's overlay is file {m.group(1)}" if m else
                                   'the image report names no Campaign select overlay')
        for item, sc in (('campaign-s1', 'S1'), ('campaign-s2', 'S2')):
            m = re.search(r'^directories: .*\b%s at (\d+)' % sc, rep, re.M)
            out[item] = (bool(m), f"the image report: {sc}'s directory at sector {m.group(1)}" if m else f'the image report: no {sc} directory')
    elif 'campaign_select' in has:
        out['new-opening-menu'] = (bool(has['campaign_select']), 'the build record')
    return out


def folder_off(cat, item):
    """the display name of the default-off folder ITEM sits in, or None"""
    path = item.get('category') or []
    for k in range(len(path), 0, -1):
        if cat.folders.get(tuple(path[:k]), {}).get('default_off'): return ' > '.join(path[:k])
    return None


def setting_text(item, values):
    out = []
    for s in item.get('settings') or []:
        sid, dflt = s.get('id', ''), s.get('default', '')
        v = values.get(sid, dflt) if isinstance(values, dict) else dflt
        label = s.get('label') or sid
        out.append(f'{label} = {v}' + (' (the default)' if str(v) == str(dflt) else f' (default {dflt})'))
    return '; '.join(out)


def reasons(cat, rec, facts=None):
    """{item id: (True / False in the image, reason)} for every item of the catalog but the templates. FACTS: image_facts'
    (what the image has beats the catalog's label; a disagreement with the plan is a warning, see warnings())"""
    tid = rec.get('template')
    tmpl = cat.items.get(tid)
    if not tmpl: sys.exit(f'the record\'s template {tid} is not in the catalog')
    on = [i for i in rec.get('mods') or [] if i in cat.items]
    onset = set(on)
    default = set(catalog.default_on(cat, tmpl))
    un = catalog.unavailable_for(cat, tmpl)
    ext_why = dict(catalog.auto_extensions(cat, [i for i in on if not cat.items[i]['extension']], un)[0])
    switch_only = tmpl.get('recipe') in SWITCH_ONLY_RECIPES
    optional = catalog.core_for(cat, tmpl, un, set(catalog.LINKS), optional=True)
    unmet = catalog.unmet_optional(cat, list(onset | set(optional)), optional)
    built = {s.split('=')[0] for s in rec.get('switches') or []}
    # (17 Dec 2026, the lead's review) the edit sets (the data editor's player mods) whose table changes the build wrote: the
    # S3 image's recipes write them too (recipes.table_pass_step, shop_lists_step), so they are not switch-only
    sets_built = {x.get('id') for x in (rec.get('table_sets') or []) + (rec.get('shop_sets') or []) if x.get('id')}
    out = {}
    for i, m in cat.items.items():
        if m['kind'] == 'template': continue
        fo = folder_off(cat, m)
        if m['built_in'] and m['kind'] == 'mod':             # never in the plan: the rebuilt engine does it
            if i in un: out[i] = (False, f'not available for this template: {un[i]}')
            else: out[i] = (True, 'built in (the rebuilt engine does this; no switch)')
            continue
        if i in onset:
            if m.get('status') != 'available':
                if m['switches'] and all(s.split('=')[0] in built for s in m['switches']):
                    out[i] = (True, 'its switches are on (the catalog still marks it planned: not finished)')
                else:
                    out[i] = (False, 'planned, not built (the plan had it on; the build passed it over)')
                continue
            if i in sets_built:
                out[i] = (True, 'an edit set: its table changes are built in (the build record\'s table_sets and shop_sets)'); continue
            if m.get('x-edit-set') is not None:
                out[i] = (False, 'an edit set with no table changes: nothing of it to build in'); continue
            if switch_only and m['kind'] == 'mod' and not m['switches'] and not m['off_switches'] and not m.get('setting_switches'):
                out[i] = (False, 'chosen, but this template\'s recipe applies engine switches only: nothing of it is built in '
                                 '(the disc\'s own content stays as it is)')
                continue
            if m['extension']:
                why = ext_why.get(i)
                out[i] = (True, 'an Extension, turned on because ' + (why[1] if why else 'the build\'s items need it')); continue
            if m['core']: out[i] = (True, 'Core (always on)')
            elif i in default: out[i] = (True, 'on by default')
            elif fo: out[i] = (True, f'enabled for this build (its folder, {fo}, is off by default)')
            else: out[i] = (True, 'enabled for this build')
            continue
        if m.get('status') != 'available': out[i] = (False, 'planned, not built')
        elif i in (tmpl.get('excludes') or []): out[i] = (False, f'excluded by the template ({tmpl["name"]})')
        elif i in un: out[i] = (False, f'not available for this template: {un[i]}')
        elif i in default and m.get('needs_linked'):
            out[i] = (False, f'on by default when its input is linked ({m["needs_linked"]}): the build had it not linked')
        elif i in default: out[i] = (False, 'not in this build, though on by default now (switched off, or new in the catalog since)')
        elif m['extension']: out[i] = (False, 'an Extension nothing in this build needs')
        elif i in unmet: out[i] = (False, 'needs ' + ', '.join(cat.items[r]['name'] for r in unmet[i]) + ', which is off')
        elif fo: out[i] = (False, f'off by default (its folder, {fo}, is off by default)')
        else: out[i] = (False, 'not chosen (off by default)')
    for i, (has, where) in (facts or {}).items():
        if i not in out: continue
        note = ''
        if has and m_status(cat, i) != 'available': note = '; the catalog still marks it planned'
        elif not has: note = f'; {out[i][1]}'
        out[i] = (has, f'{"in" if has else "not in"} the image ({where})' + note)
    return out


def m_status(cat, i): return cat.items[i].get('status')


def warnings(cat, rec, facts):
    """lines where the image and the catalog's plan (the record's mods) disagree"""
    out, on = [], set(rec.get('mods') or [])
    for i, (has, where) in sorted((facts or {}).items()):
        if i not in cat.items or (i in on) == has: continue
        out.append(f'WARNING: {cat.items[i]["name"]} ({i}): the plan had it {"on" if i in on else "off"}, the image {"has" if has else "lacks"} it ({where}).')
    return out


def write(rec_path, rec, out_path):
    cat, W, rows = mods_csv.item_rows()
    facts = image_facts(rec_path, rec)
    why = reasons(cat, rec, facts)
    warn = warnings(cat, rec, facts)
    tmpl = cat.items[rec['template']]
    settings = rec.get('settings') or {}
    n_in = sum(1 for v in why.values() if v[0])
    kinds = {}
    for v in why.values():
        k = v[1].split(' (')[0].split(':')[0].split(',')[0]
        kinds.setdefault(('IN ' if v[0] else 'OFF ') + k, 0)
        kinds[('IN ' if v[0] else 'OFF ') + k] += 1
    L = [f'CONTENTS of {rec.get("image", os.path.basename(rec_path))}',
         f'Built {rec.get("built", "?")} by builder {rec.get("builder", "?")}; template {tmpl["name"]} ({rec["template"]}); '
         f'this list written {datetime.datetime.now():%Y-%m-%d %H:%M} from the catalog as it is now.',
         '',
         f'{len(why)} catalog items: {n_in} in the image, {len(why) - n_in} off. {len(rec.get("switches") or [])} engine switches.',
         'Items whose line says "the image" were read from the image or its build (record, image report, flags.txt), not from the catalog: '
         + (', '.join(sorted(facts)) or 'none found') + '.',
         ''] + warn + ([''] if warn else []) + [f'  {n:4d}  {k}' for k, n in sorted(kinds.items(), key=lambda kv: (not kv[0].startswith('IN'), -kv[1]))] + ['']
    cur = None
    for r in rows:
        if r['row'] != 'item': continue
        head = r['category'] + (' > ' + r['subcategory'] if r['subcategory'] else '')
        if head != cur:
            L += ['', head, '-' * len(head)]
            cur = head
        inn, reason = why[r['id']]
        line = f'  {"IN " if inn else "off"}  {r["name"]} ({r["id"]}): {reason}'
        if inn:
            st = setting_text(r['item'], settings.get(r['id']))
            if st: line += f'; {st}'
        L.append(line)
    L += ['', 'Templates', '---------'] + [f'  {"this" if m["id"] == rec["template"] else "    "}  {m["name"]} ({m["id"]}): {m.get("status")}'
                                         for m in sorted((m for m in cat.items.values() if m['kind'] == 'template'), key=lambda m: m['id'])]
    L += ['', 'Engine switches', '---------------'] + [f'  {s}' for s in rec.get('switches') or []]
    open(out_path, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
    return n_in, len(why)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image')
    ap.add_argument('--out')
    a = ap.parse_args()
    p, rec = record_of(a.image)
    out = a.out or os.path.join(os.path.dirname(p), 'CONTENTS.txt')
    n_in, n = write(p, rec, out)
    print(f'{n_in} of {n} catalog items in the image -> {out}')


if __name__ == '__main__':
    main()
