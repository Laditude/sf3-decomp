"""The builder's side of "Rename characters" (1 Dec 2026): the window's table and limits, the plan's check of the names, and the
file the build's tools read (SF3_RENAMES). The engine side (where a name lives, what a bank takes) is tools/text/rename_names.py.

The names and the font come from the player's linked Scenario 3 image (its X5DREAM bank: the translation's English names, or the
original's half-width katakana), the playable force of each scenario the build holds from that scenario's own character tables
(tools/randomizer/cast.py: the characters with a starting row and a stats row). Nothing of them is stored: it is read when the
window opens and when a build starts.
"""
import os, sys, json, threading
import app_paths, wording

# the texts of the refusals tools/text/rename_names.py raises (Bad.key), said by problems() and, for the window's own check, names.js
REFUSALS = ('msg.rename.empty', 'msg.rename.no_such_character', 'msg.rename.too_long', 'msg.rename.too_wide', 'msg.rename.cannot_type',
            'msg.rename.no_glyph', 'msg.rename.mark_first')
ITEM = 'rename-characters'
SETTING = 'names'
_lock = threading.Lock()
_memo = {}


def _tools():
    """the project's tools (the builder runs from the repo or from an export that carries them)"""
    r = app_paths.REPO
    if not r: return False
    for d in ('text', 'disc', 'randomizer'):
        p = os.path.join(r, 'tools', d)
        if p not in sys.path: sys.path.insert(0, p)
    return True


def _key(path):
    try: return (path, os.path.getmtime(path), os.path.getsize(path))
    except OSError: return None


def _image(d):
    """the track-1 file of a disc report (None when the disc isn't there)"""
    return (d or {}).get('track1') or None


def info(discs):
    """(rename_names.Info of the linked S3 image's X5DREAM, None) or (None, why key)"""
    if not _tools(): return None, 'msg.rename.no_tools'
    s3 = _image((discs or {}).get('S3'))
    if not s3 or not os.path.isfile(s3): return None, 'msg.rename.no_disc'
    k = ('info', _key(s3))
    with _lock:
        if k not in _memo:
            import rename_names
            try: _memo[k] = (rename_names.Info(rename_names._x5dream(s3)), None)
            except Exception: _memo[k] = (None, 'msg.rename.no_bank')
        return _memo[k]


def casts(discs, scenarios):
    """{id: [scenario tags]}: the characters of each scenario's force (cast.Tables.cast(), S2's Julian 31 as 7) from its linked image"""
    _tools()
    import s3_swap, cast
    out = {}
    for tag in scenarios:
        p = _image((discs or {}).get(tag))
        if not p or not os.path.isfile(p): continue
        k = ('cast', tag, _key(p))
        with _lock:
            if k not in _memo:
                t = cast.Tables(s3_swap.Disc(p))
                _memo[k] = sorted({t.canon(c) for c in t.cast()})
            ids = _memo[k]
        for c in ids: out.setdefault(c, []).append(tag)
    return out


CAMPAIGNS = (('S1', 'campaign-s1'), ('S2', 'campaign-s2'), ('S3', 'campaign-s3'), ('PD', 'pd-content'))
BY_RECIPE = {'definitive-s1': ['S1'], 'definitive-s2': ['S2'], 'definitive-pd': ['PD'], 'definitive-s3': ['S3'], 's3-base': ['S3'], 'complete-s3': ['S3']}


def scenarios(plan):
    """the scenarios the build holds, in the order S1, S2, S3, PD: its campaigns, else the template's own scenario"""
    on = set(plan.get('on') or [])
    got = [t for t, i in CAMPAIGNS if i in on]
    return got or BY_RECIPE.get(plan.get('recipe'), ['S3'])


def table(plan, discs):
    """the window's data for a plan: {ok, why, limits, rows: [{id, name, px, scenarios, hero}], scenarios}; why is a wording key when not ok"""
    inf, why = info(discs)
    scen = scenarios(plan)
    if inf is None: return {'ok': False, 'why': wording.t(why), 'scenarios': scen, 'rows': []}
    c = casts(discs, scen)
    p = inf.public()
    cur, px = p.pop('current'), p.pop('current_px')
    rows = [{'id': i, 'name': cur[i], 'px': px[i], 'scenarios': c[i], 'hero': i in p['heroes']} for i in sorted(c) if i < len(cur)]
    return {'ok': True, 'why': '', 'limits': p, 'rows': rows, 'scenarios': scen}


def problems(names, discs):
    """[(id, text)] of the names the build would refuse (the window refuses them first): the plan lists them and the build stops"""
    inf, why = info(discs)
    if inf is None: return [(None, wording.t(why))] if names else []
    import rename_names
    _ok, bad = rename_names.check_all(names, inf)
    out = []
    for c, e in sorted(bad.items()):
        out.append((c, wording.t(e.key, **e.params)))
    return out


def clean(value):
    """the setting's value as a dict {id string: name text}: a JSON string (the command line's --setting) or a dict; anything else {}"""
    if isinstance(value, str):
        try: value = json.loads(value) if value.strip() else {}
        except ValueError: return {}
    if not isinstance(value, dict): return {}
    out = {}
    for k, v in value.items():
        try: i = int(k)
        except (TypeError, ValueError): continue
        if isinstance(v, str) and v.strip(): out[str(i)] = v.strip(' ')
    return dict(sorted(out.items(), key=lambda kv: int(kv[0])))


def plan_names(plan):
    """the names a plan carries ({id string: text}); {} when the item is off"""
    if ITEM not in (plan.get('on') or []): return {}
    return clean(((plan.get('settings') or {}).get(ITEM) or {}).get(SETTING))


def write_file(plan, folder):
    """the file the build's tools read (SF3_RENAMES): {"names": {...}} in FOLDER; None when the plan has no names"""
    names = plan_names(plan)
    if not names: return None
    os.makedirs(folder, exist_ok=True)
    p = os.path.join(folder, 'renames.json')
    with open(p, 'w', encoding='utf-8', newline='\n') as f: json.dump({'names': names}, f, indent=1, ensure_ascii=False)
    return p
