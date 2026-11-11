"""Machine files for the data formats (docs/DATA_FORMATS.md §7): one JSON manifest per original file, beside its images,
holding the format's internals (offsets, order, padding, compression choices, the bytes nothing reads). The tools write
and read them; the user edits the images and the mapping tables (CSV), never these.

Assets are named '<FILE>:<n>' (a KAO block, a FACE64 slot, an icon, a sprite sheet, ...): the mapping tables refer to
pictures that way."""
import os, json


def _fmt(o, ind=0):
    """JSON with a line per key and per list item, lists of plain values on one line"""
    sp = ' ' * (ind + 1)
    if isinstance(o, dict):
        if not o: return '{}'
        if all(not isinstance(v, (dict, list)) for v in o.values()) and len(json.dumps(o)) <= 140:
            return json.dumps(o, separators=(', ', ': '))
        return '{\n' + ',\n'.join(f'{sp}{json.dumps(k)}: {_fmt(v, ind + 1)}' for k, v in o.items()) + '\n' + ' ' * ind + '}'
    if isinstance(o, list):
        if all(not isinstance(v, (dict, list)) for v in o) or all(isinstance(v, list) and
                                                                  all(not isinstance(x, (dict, list)) for x in v) for v in o) and len(o) <= 64:
            return json.dumps(o, separators=(',', ':'))
        return '[\n' + ',\n'.join(sp + _fmt(v, ind + 1) for v in o) + '\n' + ' ' * ind + ']'
    return json.dumps(o)


def write(path, obj):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(_fmt(obj) + '\n')


def read(path):
    with open(path, encoding='utf-8') as f:
        return json.load(f)


def path(fmtdir, name):
    """the manifest of the original file `name` in a format's directory (Work/data/<disc>/<format>)"""
    return os.path.join(fmtdir, 'manifests', name + '.json')


def all_in(fmtdir):
    """{original file name: manifest} of a format's directory, in name order"""
    d = os.path.join(fmtdir, 'manifests')
    if not os.path.isdir(d): return {}
    return {n[:-5]: read(os.path.join(d, n)) for n in sorted(os.listdir(d)) if n.endswith('.json')}


def asset(name, n):
    return f'{name}:{n}'


def parse_asset(s):
    """'<FILE>:<n>' -> (FILE, n); '' -> None; '<FILE>' -> (FILE, None)"""
    s = (s or '').strip()
    if not s: return None
    f, _, n = s.rpartition(':')
    if not f: return s, None
    return f, int(n)


def hexbytes(b): return bytes(b).hex()
