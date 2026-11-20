"""The scene files' tables (docs/DATA_TABLES.md §9c): the data inside every X1*.BIN of the four discs, and X002's scene
table, as data tables like the others (tools/data/common.py: per disc, raw values, the round trip; tools/data/extract.py
writes them, tools/data/merge.py stacks them). The battle placement tables are tools/data/battles.py, the shops
tools/data/shops.py.

A scene file is SH-2 code with its tables (loaded at 0x0605E000; S1 0x0605F000; X1BTL99, the debug battle, at
0x06060000). Its header is a row of 12-byte slots, each a jump stub (D001402B 00090009 target) or a data word:
  field (S2, S3, PD):  0 init, 1 talk table, 2 warps, 3 actors, 4 entry points, 5 start event, 6-7 objects, 8 places
  field (S1):          0 init, 1 talk table, 2 actors, 3 entry points, 4 start event, 5-6 objects (warps: X002)
  battle (S2, S3, PD): 0 init, 1 talk table, 2 warps, 3 P (placement tables), 4.. hooks
  battle (S1, X1BTL99): 0 init, 1 talk table, 2 P, 3.. hooks
More talk tables and actor lists are passed in code: to X022 export 10 (set_talk: the talk table by story stage),
export 8 (cutscene_start: a cast) and export 9 (actors_add), the same slots on every disc. They are found by the
scene code's calls (tools/randomizer/scenario.call_sites, tools/text/x5refs.scan_scene; a helper that hands its own
r4 on is followed to its callers), and each must be well formed to count.

Every table keeps its place in its file (the decomp's builds keep the data in place too). The writers put each table
back where it is: a list may shrink (zeros after its end mark) but not grow past the bytes it has. Where a table is
and how much room it has is in the file's manifest (Work/data/<disc>/scenes/manifests/<FILE>.json, written when the
tables are read; tools/data/manifest.py); the writers read it and take the values from the CSV alone."""
import os, sys, struct, collections
from fractions import Fraction
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Field, Layout, Table, ArrayTable, Patch, info, number, TagOnly, WORK_DATA, TAGS   # noqa: E402
import manifest                                                                                          # noqa: E402

STUB = 0xD001402B
BASE = dict(S1=0x0605F000, S2=0x0605E000, S3=0x0605E000, PD=0x0605E000)
BTL99 = 'X1BTL99.BIN'                     # the debug battle: S1's battle header, loaded at 0x06060000 (all three discs)
BTL99_BASE = 0x06060000
FIELD_SLOTS = dict(S1=dict(talk=1, actors=2, entries=3),
                   S3=dict(talk=1, warps=2, actors=3, entries=4, places=8))
BATTLE_SLOTS = dict(S1=dict(talk=1, p=2), S3=dict(talk=1, warps=2, p=3))
MAP_OBJECTS = 32                          # S2, S3, PD battles: four words by front, each 0 or an actor list (X007)
X002_BASE = dict(S1=0x06028800, S2=0x0602A000, S3=0x0602A000, PD=0x0602A000)
SCENE_TABLE = dict(S1=(0x0602CFA4, 173), S2=(0x0602EBD8, 206), S3=(0x0602F7D0, 169), PD=(0x0602F8BC, 30))
FRONTS = dict(S1=(0x0602DA78, 8), S2=(0x0602F8BC, 11), S3=(0x06030264, 9))   # X002 0x0602CDC0's table (none on the PD)
S1_WARPS = 0x0602DBB8                     # S1: one warp table in X002 (S3 keeps one per scene file, header slot 2)
X022_LISTS = {0x06070060: 'cutscene_start', 0x0607006C: 'actors_add', 0x06070078: 'set_talk'}
TALK_END = b'\xFF\xFF\x00\x00' + bytes(8)
ACTOR_END = b'\xFF\xFF'
ENTRY_END = b'\xFF\xFF' + bytes(14)
PLACE_END = b'\xFF\xFF\xFF\xFF' + bytes(8)
WARP_END = 0x1FF

u32 = lambda x, o: struct.unpack_from('>I', x, o)[0]
s16 = lambda x, o: struct.unpack_from('>h', x, o)[0]
s32 = lambda x, o: struct.unpack_from('>i', x, o)[0]
u16 = lambda x, o: struct.unpack_from('>H', x, o)[0]


def layout_tag(tag): return 'S1' if tag == 'S1' else 'S3'


# ----------------------------------------------------------------------------------------------- columns
class Fix(Col):
    """a 16.16 fixed-point position, written as an exact decimal (816, 816.5); the bytes keep every bit"""
    fixed = True

    def __init__(self, name, desc='', where=''):
        super().__init__(name, 's', 4, desc=desc, where=where)

    def fmt_value(self, v):
        if v is None or v == '': return ''
        f = Fraction(v, 65536)
        if f.denominator == 1: return str(f.numerator)
        s = f'{abs(v) / 65536:.16f}'.rstrip('0')
        return ('-' if v < 0 else '') + s

    def parse(self, s):
        s = (s or '').strip()
        if not s: return None
        f = Fraction(s) * 65536
        if f.denominator != 1: raise ValueError(f'{self.name}: {s} is not a multiple of 1/65536')
        return int(f)


def X(name, size=2, desc='', where='', width=None): return Col(name, 'x', size, desc=desc, where=where, width=width)
def S(name, size=2, desc='', where=''): return Col(name, 's', size, desc=desc, where=where)
def U(name, size=1, desc='', where=''): return Col(name, 'u', size, desc=desc, where=where)
def hx(v, w=8): return f'0x{v:0{w}X}'


# ----------------------------------------------------------------------------------------------- finding the tables
def header(x, base):
    """the header's slots: 'S' a jump stub, 'D' a data word pointing into the file"""
    sig = ''
    for k in range(64):
        if 12 * k + 12 > len(x): break
        w = u32(x, 12 * k)
        if w == STUB: sig += 'S'
        elif base <= w < base + len(x): sig += 'D'
        else: break
    return sig


def talk_size(x, o):
    """bytes of a well-formed talk table at file offset o (records {u32 key, u16 condition, u16 0, u32 action} then
    the end record), or None"""
    n = o
    while 0 <= n and n + 12 <= len(x):
        if x[n:n + 12] == TALK_END: return n + 12 - o
        if u32(x, n) == 0xFFFF0000 or u16(x, n + 6): return None
        n += 12
    return None


def actor_size(x, o):
    """bytes of a well-formed actor list at o (24-byte records ended by code -1), or None"""
    n = o
    while 0 <= n and n + 2 <= len(x):
        c = s16(x, n)
        if c == -1: return n + 2 - o
        if n + 24 > len(x) or c < 0: return None
        f, sc = s16(x, n + 2), u32(x, n + 4)
        if f != -1 and not 0 <= f < 0x2000: return None
        if sc and not 0x00200000 <= sc < 0x06100000: return None
        n += 24
    return None


def fixed_size(x, o, rec, end, mark):
    """bytes of a list of rec-byte records ended by the record `end` (its first `mark` bytes what the engine tests),
    or None"""
    n = o
    while 0 <= n and n + len(end) <= len(x):
        if x[n:n + len(end)] == end: return n + len(end) - o
        if x[n:n + mark] == end[:mark]: return None
        n += rec
    return None


def warp_words(x, o):
    """the words of a warp table at o up to its end (a word with the exit bits clear and the scene 0x1FF), or None"""
    out = []
    while 0 <= o + 4 * len(out) and o + 4 * len(out) + 4 <= len(x):
        w = u32(x, o + 4 * len(out)); out.append(w)
        if w & 0x1FF == 0x1FF: return out              # 0x1FF (S2 X12BAL_2: 0xFFFFFFFF, which ends it for the resolver)
    return None


def tool_paths():
    for p in ('port', 'sh2', 'text', 'randomizer'):
        q = os.path.join(HERE, '..', p)
        if q not in sys.path: sys.path.insert(0, q)


_CALLS = {}


def call_sites(d, name, base):
    """tools/randomizer/scenario.call_sites of a scene file (every jsr through a literal, with r0-r14 at the call),
    once per file"""
    if (d.tag, name) not in _CALLS:
        tool_paths()
        import scenario
        try: _CALLS[d.tag, name] = scenario.call_sites(d.read(name), base, name)
        except Exception: _CALLS[d.tag, name] = []
    return _CALLS[d.tag, name]


def code_lists(d, x, base, name, unresolved=None):
    """{(kind, address)} of the talk tables and actor lists the scene's code passes to X022 exports 8-10; the calls
    whose r4 is neither resolved nor handed on go to `unresolved` ([(kind, pc)])"""
    tool_paths()
    import x5refs
    found = set()
    calls = call_sites(d, name, base)
    try: scans = x5refs.scan_scene(x, base, base, base + len(x), 0)
    except Exception: scans = []
    for s in scans:
        if s['use'] == 'arg r4' and s['target'] in X022_LISTS: found.add((X022_LISTS[s['target']], s['value']))
    pool = x5refs.pool_words(x, base)

    def passes_r4(fn, pc):
        """r4 at pc is the function's own argument: nothing writes it and nothing is called between its start and pc"""
        for p in range(pc - 2, fn - base - 2, -2):
            if p in pool: continue
            w = u16(x, p)
            if 4 in x5refs.written_regs(w) or w >> 12 == 0xB or w & 0xF0FF in (0x400B, 0x0003, 0x0023): return False
        return True

    kinds = dict(X022_LISTS)
    for _ in range(3):                                    # helpers that pass their r4 on, up to three deep
        new = {}
        for c in calls:
            k = kinds.get(c['target'])
            if not k: continue
            r4 = c['regs'].get('r4')
            if isinstance(r4, int): found.add((k, r4))
            elif c['fn'] not in kinds and passes_r4(c['fn'], c['pc'] - base): new[c['fn']] = k
        if not new: break
        kinds.update(new)
    # a cast copied to the stack first (the library's cutscene openers: a block move (r4 = r15, r5 = the template, r6
    # its size) and then cutscene_start(r15)): the template is the list
    r15_r4 = lambda pc: any(u16(x, q - base) == 0x64F3 for q in (pc + 2, pc - 2))      # mov r15,r4 (delay slot, before)
    copied = set()
    for c in calls:
        k = kinds.get(c['target'])
        if not k or isinstance(c['regs'].get('r4'), int) or not r15_r4(c['pc']): continue
        prev = [p for p in calls if p['fn'] == c['fn'] and p['pc'] < c['pc'] and r15_r4(p['pc'])
                and isinstance(p['regs'].get('r5'), int) and base <= p['regs']['r5'] < base + len(x)]
        if prev:
            found.add((k + ' (copied)', prev[-1]['regs']['r5'])); copied.add(c['pc'])
    if unresolved is not None:
        loads = [(s['pc'], s['target']) for s in scans if s['use'] == 'arg r4' and s['target'] in X022_LISTS]
        for c in calls:
            k = kinds.get(c['target'])
            if not k or isinstance(c['regs'].get('r4'), int) or c['fn'] in kinds or c['pc'] in copied: continue
            if any(c['fn'] <= p < c['pc'] and t == c['target'] for p, t in loads): continue   # (found along a branch)
            unresolved.append((k, c['pc']))
    return found


class SceneScan:
    """one disc's scene files: each file's kind, base and tables (address, bytes, how it was found)"""
    def __init__(self, d):
        self.d, self.tag = d, d.tag
        self.files = {}
        self.problems, self.unresolved = [], []
        names = sorted(n for n in d.files if n.startswith('X1') and n.endswith('.BIN'))
        for n in names: self.files[n] = self.scan(n)
        os.makedirs(mdir(d.tag), exist_ok=True)
        with open(os.path.join(mdir(d.tag), 'problems.txt'), 'w', encoding='utf-8', newline='\n') as fo:
            fo.write(f'{d.tag}: {len(names)} scene files; the scan\'s problems ({len(self.problems)}) and the X022 export 8-10 '
                     f'calls whose table it did not find ({len(self.unresolved)})\n')
            fo.write(''.join(p + '\n' for p in self.problems + self.unresolved))

    def scan(self, name):
        d, tag = self.d, self.tag
        x = d.read(name)
        base = BTL99_BASE if name == BTL99 else BASE[tag]
        lt = 'S1' if name == BTL99 else layout_tag(tag)
        sig = header(x, base)
        fs, bs = FIELD_SLOTS[lt], BATTLE_SLOTS[lt]
        f = dict(name=name, base=base, layout=lt, kind='other', talk=[], actors=[])
        word = lambda k: u32(x, 12 * k) - base
        if sig.startswith('SDDDSSS' if lt == 'S1' else 'SDDDDSSSD'): f['kind'] = 'field'
        elif sig.startswith('SDDS' if lt == 'S1' else 'SDDDS'): f['kind'] = 'battle'
        else: return f
        slots = fs if f['kind'] == 'field' else bs
        t = word(slots['talk'])
        n = talk_size(x, t)
        if n is None: self.problems.append(f'{name}: header slot {slots["talk"]} is no talk table')
        else: f['talk'].append(dict(at=base + t, size=n, source='header'))
        if 'warps' in slots:
            ws = warp_words(x, word(slots['warps']))
            if ws is None: self.problems.append(f'{name}: header slot 2 is no warp table')
            else: f['warps'] = dict(at=base + word(slots['warps']), size=4 * len(ws), end=ws[-1])
        if f['kind'] == 'field':
            a = word(slots['actors']); n = actor_size(x, a)
            if n is None: self.problems.append(f'{name}: header slot {slots["actors"]} is no actor list')
            else: f['actors'].append(dict(at=base + a, size=n, source='header'))
            e = word(slots['entries']); n = fixed_size(x, e, 16, ENTRY_END, 2)
            if n is None: self.problems.append(f'{name}: header slot {slots["entries"]} is no entry list')
            else: f['entries'] = dict(at=base + e, size=n)
            if 'places' in slots:
                p = word(slots['places']); n = fixed_size(x, p, 12, PLACE_END, 4)
                if n is None: self.problems.append(f'{name}: header slot 8 is no place list')
                else: f['places'] = dict(at=base + p, size=n)
        else:
            f['p'] = base + word(slots['p'])
            if lt == 'S3' and len(sig) > MAP_OBJECTS and sig[MAP_OBJECTS] == 'D':     # the map objects by front
                fronts = collections.defaultdict(list)
                for k in range(4):
                    v = u32(x, word(MAP_OBJECTS) + 4 * k)
                    if v: fronts[v].append(str(k + 1))
                for v, fr in fronts.items():
                    n = actor_size(x, v - base) if base <= v < base + len(x) else None
                    if n is None: self.problems.append(f'{name}: header slot 32 gives {v:#010x}, which is no actor list')
                    else: f['actors'].append(dict(at=v, size=n, source=f'map objects (slot 32, front {", ".join(fr)})'))
        have ={('talk', t['at']) for t in f['talk']} | {('actors', a['at']) for a in f['actors']}
        un = []
        lists = code_lists(d, x, base, name, un)
        for k, pc in un:
            self.unresolved.append(f'{name}: {k} called at {pc:#010x} with an r4 the scan does not resolve'
                                   + (' (a battle file: possibly X012\'s export, no table)' if f['kind'] == 'battle' else ''))
        for k, v in sorted(lists):
            kind = 'talk' if k.startswith('set_talk') else 'actors'
            if (kind, v) in have or not base <= v < base + len(x): continue
            o = v - base
            n = talk_size(x, o) if kind == 'talk' else actor_size(x, o)
            if n is None:
                self.problems.append(f'{name}: {k} gets {v:#010x}, which is no {"talk table" if kind == "talk" else "actor list"}')
                continue
            inside = [t for t in f[kind] if t['at'] < v < t['at'] + t['size']]
            if inside:
                self.problems.append(f'{name}: {k} gets {v:#010x}, inside the list at {inside[0]["at"]:#010x} (kept as that one)')
                continue
            f[kind].append(dict(at=v, size=n, source=k)); have.add((kind, v))
        for kind in ('talk', 'actors'): f[kind].sort(key=lambda t: (t['source'] != 'header', t['at']))
        return f

    def kind_files(self, kind):
        return [f for f in self.files.values() if f['kind'] == kind]


_SCANS = {}


def scan(d):
    if d.tag not in _SCANS:
        _SCANS[d.tag] = SceneScan(d)
        save_manifests(d, _SCANS[d.tag])
    return _SCANS[d.tag]


def mdir(tag): return os.path.join(WORK_DATA, tag, 'scenes')


def save_manifests(d, sc):
    """one manifest per scene file: where its tables are and the room each has; with the CSV the writers need nothing
    else (and the original file to patch). S1's warps: X002.BIN's"""
    ms = {n: {k: v for k, v in f.items() if k != 'name'} for n, f in sc.files.items()}
    if d.tag == 'S1':
        ws = warp_words(d.read('X002.BIN'), S1_WARPS - X002_BASE['S1'])
        ms['X002.BIN'] = dict(base=X002_BASE['S1'], kind='warps', warps=dict(at=S1_WARPS, size=4 * len(ws), end=ws[-1]))
    for n, m in ms.items():
        p = manifest.path(mdir(d.tag), n)
        if os.path.exists(p):                        # what battles.py keeps there (the leftover bytes) stays
            try: prev = manifest.read(p)
            except ValueError: prev = {}
            if 'battle' in prev: m['battle'] = prev['battle']
        manifest.write(p, m)
    _MAN.pop(d.tag, None)


_MAN = {}


def manifests(tag):
    """{file: manifest} of a disc's scene files (and S1's X002)"""
    if tag not in _MAN:
        _MAN[tag] = manifest.all_in(mdir(tag))
        if not _MAN[tag]: raise ValueError(f'{mdir(tag)}: no manifests (read the scene tables first)')
    return _MAN[tag]


def update_manifest(tag, name, key, value):
    p = manifest.path(mdir(tag), name)
    m = manifest.read(p)
    m[key] = value
    manifest.write(p, m)
    if tag in _MAN: _MAN[tag][name] = m


def write_list(name, base, place, data, what):
    """the patch putting a list back at its place: refused when it outgrows the bytes it has; zeros after a shorter one"""
    if len(data) > place['size']:
        raise ValueError(f'{name} {what} at {place["at"]:#010x}: {len(data)} bytes, the file has room for {place["size"]}')
    return Patch(name, place['at'] - base, data + bytes(place['size'] - len(data)))


def by_file(rows, keys=('file',)):
    out = collections.OrderedDict()
    for r in rows: out.setdefault(tuple(str(r[k]).strip() for k in keys), []).append(r)
    return out


def ordered(rows, col):
    """rows in their CSV order, checked to number 0, 1, 2 ... in `col`"""
    for i, r in enumerate(rows):
        if number(r[col]) != i: raise ValueError(f'{r.get("file", "")}: {col} {r[col]} out of order (expected {i})')
    return rows


# ----------------------------------------------------------------------------------------------- generic list table
class SceneList(Table):
    """records of one Layout per list in the scene files (several lists a file: `list` = its address)"""
    merge = 'stack'
    end = b''
    kind = ''                       # the scan's key
    many = False                    # several lists a file (a `list` column)

    def layout(self, tag): raise NotImplementedError
    def info_cols(self): return []
    def info(self, d, f, place, i, rec): return {}

    def lead(self):
        out = [Col('file', 'text', 0, desc='the scene file (X1*.BIN)')]
        if self.many: out.append(X('list', 4, desc='the list\'s address (in the scene\'s memory: file offset + its base)', width=8))
        return out + [U('index', 2, desc='the record\'s place in the list (0 first)')]

    def columns(self, tag=None):
        lay = self.layout(tag or 'S3')
        after = collections.defaultdict(list)
        for a, c in self.info_cols(): after[a].append(c)
        out = self.lead() + after.get(None, [])
        for c in lay.cols():
            out.append(c); out += after.get(c.name, [])
        return out

    def places(self, f):
        v = f.get(self.kind)
        return v if isinstance(v, list) else [v] if v else []

    def available(self, d): return any(self.places(f) for f in scan(d).files.values())

    def read(self, d):
        rows, lay = [], self.layout(d.tag)
        for name, f in scan(d).files.items():
            x = d.read(name)
            for place in self.places(f):
                o, k = place['at'] - f['base'], 0
                while o + lay.size <= place['at'] - f['base'] + place['size'] - len(self.end):
                    rec = x[o:o + lay.size]
                    r = dict(file=name, index=k)
                    if self.many: r['list'] = hx(place['at'])
                    r.update(lay.unpack(rec)); r.update(self.info(d, f, place, k, rec))
                    rows.append(r); o += lay.size; k += 1
        return rows

    def write(self, d, rows):
        lay, out = self.layout(d.tag), []
        groups = by_file(rows, ('file', 'list') if self.many else ('file',))
        groups = {(k[0], hx(number(k[1]))) if self.many else k: v for k, v in groups.items()}
        for name, f in manifests(d.tag).items():
            for place in self.places(f):
                key = (name, hx(place['at'])) if self.many else (name,)
                rs = groups.pop(key, [])
                data = b''.join(lay.pack(r) for r in ordered(rs, 'index')) + self.end
                out.append(write_list(name, f['base'], place, data, self.name))
        if groups: raise ValueError(f'{self.name}: no such list: {", ".join("/".join(k) for k in list(groups)[:4])}')
        return out


# ----------------------------------------------------------------------------------------------- the tables
TW = 'scene header slot 1 (+0x0C; X008 0x06023AB0 the current one), X022 export 10 set_talk'


class Talk(SceneList):
    name = 'talk'
    kind = 'talk'
    many = True
    end = TALK_END
    doc = 'what talking to an actor or examining a cell does (the scene\'s talk tables)'

    def layout(self, tag):
        return Layout(12, [
            Field(X('kind', 2, 'the event kind in the low nibble (X008 0x06056418): 0 talking to the actor `who`, 1 an '
                    'item used on it, 3 a chest (0x13 with its map cell), 8-11 cells examined; 0x0101 an HQ member '
                    '(S1, S2 HQs)', TW + ' +0', 4), 0),
            Field(X('who', 2, 'low byte: the actor id (61 on the scene\'s people, 0-59 characters) or the cell\'s or '
                    'chest\'s id; bit 11: only while the leader faces within 0x17FF of bits 12-15 (x 0x1000)', TW + ' +2', 4), 2),
            Field(X('condition', 2, 'the event flag the row waits on: 0xFFFF always, 0x1000 | f while flag f is set, f '
                    'while it is clear (X008 0x060563E4; the first row that holds is used)', TW + ' +4', 4), 4),
            Field(X('unused', 2, '0 on every disc (nothing reads it)', TW + ' +6', 4), 6),
            Field(X('action', 4, 'a message id (0x100-0xFFFF: said by the actor), a handler in the scene (0x06xxxxxx: '
                    'its code), 0x01000000 | item (a chest: 0x02000000 | gold; | 0x00010000 locked)', TW + ' +8', 8), 8)]).check()

    def info_cols(self):
        return [(None, info('source', 'how the table is found: header (slot 1), set_talk (passed to X022 export 10)')),
                ('action', info('action_kind', 'message, handler, item, gold, value'))]

    def info(self, d, f, place, i, rec):
        k, a = u32(rec, 0), u32(rec, 8)
        kind = ('handler' if 0x06000000 <= a < 0x06100000 else 'gold' if a >> 24 == 2 else 'item' if a >> 24 == 1
                else 'message' if k < 0x10000 and 0x100 <= a < 0x10000 else 'value')
        return dict(source=place['source'], action_kind=kind)


AW = 'scene header slot 3 (S1 slot 2), X022 exports 8 and 9 cutscene_start / actors_add; X008 export 2 0x06055FE8'


class Actors(SceneList):
    name = 'actors'
    kind = 'actors'
    many = True
    end = ACTOR_END
    doc = 'the scene\'s people (the header\'s list) and the casts its events place'

    def layout(self, tag):
        return Layout(24, [
            Field(X('code', 2, 'who: 0-59 that character (the force member), else a sprite id (the NPC\'s sprite set); '
                    'codes up to 0x2705 take the next actor id (61, 62 ...), higher ones keep the one before', AW + ' +0', 4), 0),
            Field(X('condition', 2, 'shown while: 0xFFFF always, 0x1000 | f flag f set, f flag f clear', AW + ' +2', 4), 2),
            Field(X('script', 4, 'its object script (an address in the scene; 0 none)', AW + ' +4', 8), 4),
            Field(Fix('x', 'position (map units, 16.16 fixed)', AW + ' +8'), 8),
            Field(Fix('y', 'height', AW + ' +12'), 12),
            Field(Fix('z', 'position', AW + ' +16'), 16),
            Field(X('angle', 2, 'facing (0x10000 a full turn)', AW + ' +20', 4), 20),
            Field(X('unused', 2, 'not read by X008 (nonzero in some files)', AW + ' +22', 4), 22)]).check()

    def info_cols(self):
        return [(None, info('source', 'header (the scene\'s people), cutscene_start (a cast that replaces them), actors_add; "(copied)": a template the code copies to the stack first; '
                                 'map objects: a battle\'s header slot 32 by front (battle_objects; X007 0x0605B67C places them)')),
                ('code', info('actor', 'the actor id it takes (S3\'s numbering: every NPC record takes one, shown or not; '
                              'S1 numbers only the ones shown; map objects take ids from the first free one: blank)'))]

    def info(self, d, f, place, i, rec):
        x = d.read(f['name'])
        aid, nxt = None, 61
        o = place['at'] - f['base']
        for k in range(i + 1):
            c = u16(x, o + 24 * k)
            if c <= 59: aid = c
            elif c <= 0x2705: aid = nxt; nxt += 1
        if place['source'].startswith('map objects') and u16(x, o + 24 * i) > 59: aid = None   # (ids from the first free)
        return dict(source=place['source'], actor=str(aid) if aid is not None else '')


EW = 'scene header slot 4 (+0x30; S1 slot 3), X008 0x06055A74 scene_enter'


class Entries(SceneList):
    name = 'entries'
    kind = 'entries'
    end = ENTRY_END
    doc = 'where the leader stands when the scene is entered by each entry number'

    def layout(self, tag):
        return Layout(16, [
            Field(U('entry', 2, 'the entry number a warp gives (game state +0x12); the first row that matches and whose '
                    'flag is set is used, else the list\'s first', EW + ' +0'), 0),
            Field(X('flag', 2, 'the event flag it needs (0xFFFF none)', EW + ' +2', 4), 2),
            Field(S('x', 2, 'position (map units)', EW + ' +4'), 4),
            Field(S('y', 2, 'height', EW + ' +6'), 6),
            Field(S('z', 2, 'position', EW + ' +8'), 8),
            Field(X('angle', 2, 'the leader\'s facing (game state +0x28)', EW + ' +10', 4), 10),
            Field(X('camera', 2, 'the camera\'s angle from the leader\'s (game state +0x116 = angle + this)', EW + ' +12', 4), 12),
            Field(X('camera_b', 2, 'to game state +0x114 (the camera)', EW + ' +14', 4), 14)]).check()

    def info_cols(self): return [(None, info('rows', 'the scene table rows that use the file'))]
    def info(self, d, f, place, i, rec): return dict(rows=rows_of(d).get(f['name'], ''))


PW = 'scene header slot 8 (+0x60), X008 0x06055BB4 the guide'


class Places(SceneList):
    name = 'place_names'
    kind = 'places'
    end = PLACE_END
    doc = 'the guide\'s places (the button that names the buildings and points at them)'

    def layout(self, tag):
        return Layout(12, [
            Field(X('message', 4, 'the place\'s name (a message id); 0xFFFFFFFE a row passed over', PW + ' +0', 8), 0),
            Field(X('flag', 2, 'passed over while this flag is set (0xFFFF never)', PW + ' +4', 4), 4),
            Field(X('map_id', 2, 'the event map id whose cells\' centre it is (0xFFFF: x and z below)', PW + ' +6', 4), 6),
            Field(S('x', 2, 'position when no map id', PW + ' +8'), 8),
            Field(S('z', 2, 'position when no map id', PW + ' +10'), 10)]).check()


# ----------------------------------------------------------------------------------------------- warps
WW = 'scene header slot 2 (+0x18; S1: X002 0x0602DBB8), X002 export 2 0x0602C6F8'


class Warps(Table):
    name = 'warps'
    merge = 'stack'
    doc = 'where each way out of a scene leads: sections by the scene being left, words {entry, guard, exit, scene}'

    def columns(self, tag=None):
        return [Col('file', 'text', 0, desc='the scene file (S1: X002.BIN, one table for every scene)'),
                U('index', 2, desc='the warp\'s place in its file\'s table (0 first; the section words not counted)'),
                U('section', 2, desc='the section\'s place in the table (0 first): a new value starts a section'),
                U('from_scene', 2, desc='the scene (row) the section is for: its words are used when leaving that row (the '
                  'first section for the row counts)', where=WW),
                U('exit', 1, desc='the way out (1-62; 63 any; the field\'s exits, the scenes\' prefetch_exit and exit '
                  'requests; a battle: 1 won, 2 lost, 62 egress)', where=WW + ' bits 9-14'),
                U('scene', 2, desc='the scene (row) it leads to', where=WW + ' bits 0-8'),
                U('entry', 1, desc='the entry number there (entries.entry)', where=WW + ' bits 27-31'),
                X('guard', 2, desc='skipped while this event flag is set (0x7FF and 0xFFF: never); the first word of the '
                  'exit that isn\'t skipped is taken', where=WW + ' bits 15-26', width=3),
                info('scene_file', 'the X1 file of the row it leads to')]

    def places(self, d):
        return [(n, dict(f['warps'], base=f['base'])) for n, f in manifests(d.tag).items() if f.get('warps')]

    def available(self, d):
        scan(d)
        return bool(self.places(d))

    def read(self, d):
        scan(d)
        rows, tab = [], scene_rows(d)
        for name, p in self.places(d):
            x = d.read(name); o = p['at'] - p['base']
            sec, k, ns, empty = None, 0, -1, False
            for w in [u32(x, o + 4 * i) for i in range(p['size'] // 4 - 1)] + [None]:
                if w is None or w & 0x7E00 == 0:
                    if empty:            # a section without warps: a row with the warp columns blank
                        rows.append(dict(file=name, index=k, section=ns, from_scene=sec)); k += 1
                    if w is None: break
                    if w >> 9: raise ValueError(f'{name}: section word {w:#x} has more bits set')
                    sec, ns, empty = w, ns + 1, True; continue
                sc, empty = w & 0x1FF, False
                rows.append(dict(file=name, index=k, section=ns, from_scene=sec, exit=(w >> 9) & 0x3F, scene=sc,
                                 entry=w >> 27, guard=f'0x{(w >> 15) & 0xFFF:03X}',
                                 scene_file=d.by_index.get(tab[sc]['x1'], '') if sc < len(tab) else ''))
                k += 1
        return rows

    def write(self, d, rows):
        out, groups = [], by_file(rows)
        for name, p in self.places(d):
            ws, sec = [], None
            for r in ordered(groups.pop((name,), []), 'index'):
                s = number(r['section'])
                if s != sec: ws.append(number(r['from_scene'])); sec = s
                if not str(r.get('exit', '')).strip(): continue            # an empty section
                e, ex, sc, g = number(r['entry']), number(r['exit']), number(r['scene']), number(r['guard'])
                if not (0 <= e < 32 and 0 < ex < 64 and 0 <= sc < 0x1FF and 0 <= g < 0x1000):
                    raise ValueError(f'{name} warp {r["index"]}: a value out of range')
                ws.append(e << 27 | g << 15 | ex << 9 | sc)
            data = b''.join(struct.pack('>I', w) for w in ws + [p['end']])
            out.append(write_list(name, p['base'], p, data, 'warps'))
        if groups: raise ValueError(f'warps: no warp table in {", ".join(k[0] for k in groups)}')
        return out


# ----------------------------------------------------------------------------------------------- X002's tables
STW = 'X002 scene table (S3 0x0602F7D0, S2 0x0602EBD8, S1 0x0602CFA4, PD 0x0602F8BC), read at 0x0602CB2C / 0x0602CE78'


def scene_rows(d):
    a, n = SCENE_TABLE[d.tag]
    x = d.read('X002.BIN'); o = a - X002_BASE[d.tag]
    names = ('location', 'x1', 'battle', 'x5', 'music', 'mpd', 'mode', 'chr')
    return [dict(zip(names, struct.unpack_from('>8H', x, o + 16 * i))) for i in range(n)]


_ROWS = {}


def rows_of(d):
    """{scene file name: 'row row ...'}"""
    if d.tag not in _ROWS:
        out = collections.defaultdict(list)
        for i, r in enumerate(scene_rows(d)): out[d.by_index.get(r['x1'], '')].append(str(i))
        _ROWS[d.tag] = {k: ' '.join(v) for k, v in out.items()}
    return _ROWS[d.tag]


PLACE_TEXT = dict(S1=0x593, S2=0x1E5, S3=0x20A, PD=0x20B)    # the place names (text + location - 1)
from place_fix import PLACE_FIX                           # the places the text names wrong (20 Nov 2026)


class Scenes(ArrayTable):
    name = 'scenes'
    key = ('row',)
    merge = 'stack'
    doc = 'every scene (room, town, battle, cutscene): its files, music and battle'
    id_col = U('row', 2, desc='the scene number (game state +0x10; the warps\' scene)')

    def layout(self, d):
        f = lambda n, o, desc, fmt='x': Field(Col(n, fmt, 2, desc=desc, where=STW + f' +{o}', width=4), o)
        return Layout(16, [
            f('location', 0, 'the place (the save files\' and the guide\'s name: text PLACE + location - 1; 0 none)', 'u'),
            f('x1', 2, 'the scene file (X1*.BIN) by file id'),
            f('battle', 4, 'the battle id (0: not a battle; flag 0x380 + id when won); to game state +0x18'),
            f('x5', 6, 'the dialogue bank (X5*.BIN) by file id'),
            f('music', 8, 'the music id'),
            f('mpd', 10, 'the map (*.MPD) by file id; to game state +0x1A'),
            f('mode', 12, 'to game state +0x103: 1-3 the fronts a battle switches between (scene_fronts), 4 the monster '
              'sets of header slot 42 loaded beside the sheet', 'u'),
            f('chr', 14, 'the sprite sheet (*.CHR) by file id')]).check()

    def where(self, d):
        a, n = SCENE_TABLE[d.tag]
        return [('X002.BIN', a - X002_BASE[d.tag])], n

    def info_cols(self):
        return [('location', info('place')), ('x1', info('x1_name')), ('x5', info('x5_name')),
                ('mpd', info('mpd_name')), ('chr', info('chr_name'))]

    def info(self, d, i, rec):
        loc, x1, b, x5, mu, mpd, mode, ch = struct.unpack('>8H', rec)
        nm = lambda v: d.by_index.get(v, '') if v else ''
        place = d.text(PLACE_TEXT[d.tag] + loc - 1) if loc else ''
        return dict(place=PLACE_FIX.get((d.tag, nm(x1)), place), x1_name=nm(x1), x5_name=nm(x5),
                    mpd_name=nm(mpd), chr_name=nm(ch))


FW = 'X002 per-front table (S3 0x06030264, S2 0x0602F8BC, S1 0x0602DA78; x002_front_row 0x0602CDC0)'


class SceneFronts(ArrayTable):
    name = 'scene_fronts'
    key = ('entry',)
    merge = 'stack'
    doc = 'a battle row\'s map, music and sprite sheet by the active front (S1, S2, S3)'
    id_col = U('entry', 1, desc='the entry\'s place in the table')

    def layout(self, d):
        fl = [Field(U('scene', 4, 'the scene (row) it is for', FW + ' +0'), 0)]
        fl += [Field(X(f'music{k}', 1, f'front {k}\'s music (0 keeps the row\'s; an unset front takes front 1\'s)', FW + f' +{3 + k}'), 3 + k)
               for k in range(1, 5)]
        fl += [Field(X(f'map{k}', 4, f'front {k}\'s map (MPD file id; 0 keeps)', FW + f' +{4 + 4 * k}', 4), 4 + 4 * k) for k in range(1, 5)]
        fl += [Field(X(f'chr{k}', 4, f'front {k}\'s sprite sheet (CHR file id; 0 keeps)', FW + f' +{20 + 4 * k}', 4), 20 + 4 * k)
               for k in range(1, 5)]
        return Layout(40, fl).check()

    def where(self, d):
        if d.tag not in FRONTS: return None
        a, n = FRONTS[d.tag]
        return [('X002.BIN', a - X002_BASE[d.tag])], n


TABLES = [Scenes(), SceneFronts(), Warps(), Entries(), Places(), Actors(), Talk()]


# ----------------------------------------------------------------------------------------------- merged copies
def stacked(m, tables, natural):
    """merged = every disc's rows (each disc's own files and ids); sf3sync_id = '<disc>/<key>', the disc's own key in
    its <disc>_id column (blank on the others)"""
    out = {}
    for t in tables:
        key = natural[t.name]
        head = ['sf3sync_id', 'scenario'] + [f'{g}_id' for g in TAGS] + list(key) + [c for c in t.header('S3') if c not in key]
        rows = []
        for tag in m.tags:
            for r in m.rows(tag, t.name) or []:
                k = '/'.join(r[c] for c in key)
                rows.append(dict(r, scenario=tag, sf3sync_id=f'{tag}/{k}', **{f'{tag}_id': k}))
        out[t.name] = (head, rows)
    return out


NATURAL = dict(scenes=('row',), scene_fronts=('entry',), warps=('file', 'index'), entries=('file', 'index'),
               place_names=('file', 'index'), actors=('file', 'list', 'index'), talk=('file', 'list', 'index'))


for _t in TABLES:                      # each table's key (the merged sf3sync_id) and its line in DATA_TABLES.md §11
    _t.key = NATURAL[_t.name]
    type(_t).__doc__ = _t.doc


def merged(m): return stacked(m, TABLES, NATURAL)


if __name__ == '__main__':
    from common import disc, round_trip
    for tag in (sys.argv[1:] or TAGS):
        d = disc(tag)
        for t in TABLES:
            if not t.available(d): print(tag, t.name, 'not on this disc'); continue
            rows = t.read(d)
            ok, msg = round_trip(t, d, rows)
            print(tag, t.name, len(rows), 'OK' if ok else 'FAILS', msg)
        for p in scan(d).problems: print('  ', p)
