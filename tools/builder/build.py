"""The builder from the command line (16 Nov 2026): one build, the same plan and recipe the page's Build button runs
(server.make_plan, recipes.RECIPES[...]['run']), its log printed as it comes.

    python -I tools/builder/build.py fitcheck [S1 S2 ALL PD] [--off] [--ident] [--enable ITEM]   the engine's room check, no image (tools/decomp/fitcheck.py)
    python -I tools/builder/build.py TEMPLATE [--disc SLOT=IMAGE ...] [--out FOLDER] [--enable ID ...] [--disable ID ...]
                                     [--replace] [--force] [--data-only --layout FILE.json[.gz]] [--record-layout FILE.json[.gz]]
    python -I tools/builder/build.py TEMPLATE --check [--with-port] [the same --disc / --enable / --disable]

TEMPLATE: a template id (definitive-s1, definitive-s2, base ...). The discs are the player's linked ones (the Discs tab's
settings, else the defaults) unless --disc gives a slot's image (S1, S2, S3, PD; a .cue). --out: the folder for the image
(default: the settings' output folder). --enable / --disable: mods on or off beside the template's defaults.
--force (for development): build although the plan lists problems (a planned template, planned items, an item's missing
requirement): they are printed and passed over; what the recipe itself needs before it can start (its 'ready' check:
the project's files, the discs it reads) still stops it. Exit code 0 when the image was written.

--check (30 Nov 2026, SF3PC request 43; templates definitive, definitive-s1, definitive-s2): no image. The checks a build would stop
at after minutes, run first (tools/builder/checkrun.py says which and what they need): the discs and the plan, the drives' room,
X003's room for the scenarios' own items' text, the tables the Extended specials block reads (read and merged from the discs, seconds)
and the block made from them. The problems are printed in plain words and the exit code is 1; none: 0. --with-port also makes the port (the build's first ten minutes, kept
for the build) so the text banks' 64 KB, the maps and sprites are checked too, else they are listed as not checked.

--data-only (27 Nov 2026, SF3PC request 37; recipe definitive, the all-in-one): no code is compiled and no SH-2 toolchain is needed;
the image's code files are stand-ins (not for a Saturn or an emulator) and everything else is what a normal build writes. It needs
a layout record (--layout, tools/decomp/dataonly.py): the link maps of a normal build with the same switches, made by
--record-layout on that build. It writes NAME.dataonly.json beside the image: which files are code stand-ins, the ids, every data
file's size and SHA-1 (tools/builder/dataonly_manifest.py).
"""
import os, sys, time, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths, discs, recipes, server, wording
from jobs import Runner


def check(a, plan, s):
    """--check (checkrun.py): the plan's own problems, then the checks; the exit code 1 with the problems when any"""
    import checkrun
    if plan.get('recipe') not in ('definitive', 'definitive-s1', 'definitive-s2'):
        sys.exit(f'--check: only the Definitive templates (definitive, definitive-s1, definitive-s2), not {a.template}')
    import tempfile
    out = plan.get('output_dir') or os.path.join(tempfile.gettempdir(), 'sf3sync_check')
    ctx = {'discs': server.disc_report(s), 'output_dir': out, 'prefix': '', 'catalog': server.get_catalog()}
    if not plan['can_build']:                            # (the plan's own: a disc missing or not recognised, a mod's requirement)
        print('the plan says a build would refuse: ' + ' / '.join(plan['reasons']), flush=True)
    runner = Runner()
    job = runner.start('check', lambda job: checkrun.run(job, plan, ctx, with_port=a.with_port))
    n = 0
    while True:
        snap = job.snapshot(n)
        for t, kind, text in snap['lines']:
            print(f'[{t:7.1f}] {"   " if kind == "out" else kind.upper()[:3]} {text}', flush=True)
        n = snap['n']
        if snap['status'] != 'running' and not snap['lines']: break
        time.sleep(0.5)
    refused = not plan['can_build'] and not a.force       # (--force: the plan's own problems are passed over, as a build does)
    ok = snap['status'] == 'done' and not refused
    print(f'check {"passed" if ok else "FOUND PROBLEMS"} after {snap["elapsed"]} s' +
          (' (the plan lists problems: a build would refuse; --force passes them over)' if refused and snap['status'] == 'done' else ''),
          flush=True)
    return 0 if ok else 1


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'fitcheck':       # (25 Nov 2026, O73: tools/decomp/fitcheck.py)
        sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'decomp'))
        import fitcheck
        return fitcheck.main(sys.argv[2:])
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('template')
    ap.add_argument('--disc', action='append', default=[], metavar='SLOT=IMAGE')
    ap.add_argument('--out')
    ap.add_argument('--enable', action='append', default=[])
    ap.add_argument('--disable', action='append', default=[])
    ap.add_argument('--setting', action='append', default=[], metavar='ITEM.SETTING=VALUE', help='a setting of an item (22 Nov 2026; e.g. battle-numbering.step=1)')
    ap.add_argument('--config', action='append', default=[], metavar='ROW=VALUE', help="a Config page row's value (CF1, 10 Dec 2026; e.g. msg_speed=4, btl_msg=false): the menu rows' starting values, which the plan turns into CFG_START_* switches")
    ap.add_argument('--target', choices=('none', 'cart', 'emulator'), help="the page's Target box (6 Dec 2026): the 4 MB cartridge items are refused on 'none', the template's default")
    ap.add_argument('--replace', action='store_true', help='write over an image of the same name')
    ap.add_argument('--force', action='store_true', help='build although the plan lists problems (development)')
    ap.add_argument('--developer', action='store_true', help="as the page's Developer Template box: the build may include planned items (listed as a warning)")
    ap.add_argument('--check', action='store_true', help='no image: the cheap checks of the build, the problems in plain words (checkrun.py)')
    ap.add_argument('--with-port', action='store_true', help='--check: make the port too (about ten minutes the first time)')
    ap.add_argument('--data-only', action='store_true', help='no compile, stand-ins for the code (needs --layout; recipe definitive)')
    ap.add_argument('--layout', help='the layout record a data-only build lays the stand-ins out by (dataonly.py)')
    ap.add_argument('--record-layout', help='after a normal build: write its layout record here (for later --data-only builds)')
    a = ap.parse_args()
    # (3 Dec 2026, rf8) "--enable a,b" was one unknown id that the plan dropped silently (rf7's image had neither switch): split commas, refuse unknown ids
    a.enable = [x for v in a.enable for x in v.split(',') if x]
    a.disable = [x for v in a.disable for x in v.split(',') if x]
    s = app_paths.load_settings()
    if a.developer: s['show_developer'] = True        # (4 Dec 2026) this run only; the settings file is not written
    s['discs'] = dict(s.get('discs') or {})
    for d in a.disc:
        slot, _, path = d.partition('=')
        if slot not in ('S1', 'S2', 'S3', 'PD') or not path: ap.error(f'--disc {d}: SLOT=IMAGE')
        s['discs'][slot] = os.path.abspath(path)
    if a.out: s['output_dir'] = os.path.abspath(a.out)
    # the template's defaults (its "defaults": the Films, 20 Nov 2026), as the page starts a template with them
    tm = server.get_catalog().items.get(a.template) or {}
    enabled = [i for i in list(tm.get('defaults') or []) + a.enable if i not in a.disable]
    unknown = [i for i in a.enable + a.disable if i not in server.get_catalog().items]
    if unknown: ap.error('no such item id: ' + ', '.join(unknown))
    sel = {'template': a.template, 'enabled': list(dict.fromkeys(enabled)), 'disabled': a.disable}
    if a.target: sel['target'] = a.target
    for c in a.config:
        k, _, v = c.partition('=')
        if not k or not v: ap.error(f'--config {c}: ROW=VALUE')
        sel.setdefault('config_values', {})[k] = True if v == 'true' else False if v == 'false' else int(v)
    for st in a.setting:
        k, _, v = st.partition('=')
        item, _, sid = k.partition('.')
        if not sid or not v: ap.error(f'--setting {st}: ITEM.SETTING=VALUE')
        sel.setdefault('settings', {}).setdefault(item, {})[sid] = v
    plan = server.make_plan(sel, s)
    if plan.get('template') != a.template: sys.exit(f'{a.template}: no such template')
    # (8 Dec 2026, O150) --disable only removes an item from the template's defaults: a locked item (Core, the template's own
    # includes, an Extension or Framework item a chosen item needs) is put back by the plan, so it used to build the same image
    # with no message. Now an error that names the item and the reason.
    kept = [i for i in a.disable if i in (plan.get('locked') or [])]
    if kept:
        cat = server.get_catalog()
        sys.exit('--disable ' + ', '.join(kept) + f': locked on in the {a.template} template (Core items, the template\'s own items and the '
                 'Extensions or Framework items a chosen item needs cannot be switched off). To build without ' + ', '.join(f'{cat.items[i]["name"]} ({i})' for i in kept)
                 + ' use a template that does not include it, or leave out the item that needs it.')
    print(f'template {plan["template"]} (recipe {plan.get("recipe")}), {len(plan["switches"])} switches: {",".join(plan["switches"])}')
    for d in plan['discs']:
        print(f'  disc {d["slot"]}: {d.get("path")} ({d.get("have")}){"" if d["ok"] else " - " + d["why"]}')
    r = recipes.RECIPES.get(plan.get('recipe'))
    if not r: sys.exit(f'no recipe for {a.template}: {plan["reasons"]}')
    if a.check:
        return check(a, plan, s)
    if not plan['can_build']:
        if not a.force: sys.exit('the plan says it can\'t be built:\n  ' + '\n  '.join(plan['reasons']))
        print('--force: building although the plan lists:\n  ' + '\n  '.join(plan['reasons']))
        ready = (r.get('ready') or r['check'])(plan)
        if ready: sys.exit('the recipe can\'t start:\n  ' + '\n  '.join(ready))
    if not plan.get('output_prefix'): sys.exit('no output folder')
    if plan.get('output_exists') and not a.replace: sys.exit(f'{plan["output_prefix"]}.cue exists (--replace)')
    ctx = {'discs': server.disc_report(s), 'output_dir': plan['output_dir'], 'prefix': plan['output_prefix'],
           'catalog': server.get_catalog(),
           'no_fast': bool(a.record_layout)}      # (--record-layout reads the whole work folder afterwards: not on the fast disk)
    if a.data_only:
        if plan.get('recipe') != 'definitive': sys.exit('--data-only: only the all-in-one Definitive (recipe definitive) so far')
        if not a.layout or not os.path.isfile(a.layout): sys.exit('--data-only needs --layout FILE (a layout record: --record-layout of a normal build)')
        ctx['data_only'] = {'layout': os.path.abspath(a.layout)}
    runner = Runner()
    job = runner.start(wording.t('msg.server.building_output_name', output_name=plan['output_name']), lambda job: r['run'](job, plan, ctx))
    n = 0
    while True:
        snap = job.snapshot(n)
        for t, kind, text in snap['lines']:
            print(f'[{t:7.1f}] {"   " if kind == "out" else kind.upper()[:3]} {text}', flush=True)
        n = snap['n']
        if snap['status'] != 'running' and not snap['lines']: break
        time.sleep(0.5)
    print(f'{snap["status"]} after {snap["elapsed"]} s: {job.result or ""}')
    if a.record_layout and snap['status'] == 'done' and not a.data_only:
        import json
        sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'decomp'))
        import dataonly
        rec = json.load(open(plan['output_prefix'] + '.sf3sync.json', encoding='utf-8'))
        banks = os.path.join(os.path.dirname(plan['output_prefix']), rec['build']['banks_rel'])
        dataonly.capture(banks, os.path.abspath(a.record_layout), rec['switches'], rec['build'].get('decomp_sha1'))
        print(f'layout record: {a.record_layout}')
    return 0 if snap['status'] == 'done' else 1


if __name__ == '__main__':
    sys.exit(main())
