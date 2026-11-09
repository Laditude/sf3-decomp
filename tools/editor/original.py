"""Original discs (9 Nov 2026): the battle editor on the player's own disc, as it is, for that disc's own engine (no
SF3Sync engine changes). A project per disc, original/<DISC>/battles.json: {"battles": {row: {"battle": {...}}}}, the
scene editor's battle schema (docs/SCENE_EDITOR.md "Battle events", "The Battle tab"; tools/scenes/build_scenes.py
build_battle): "enemies" {base monster id: monster}, "slots" {"table:slot": {monster, x, y, facing, remove, reserve,
ally, ai, still, until_flag, favours, revenge}}, "add" [{table, monster, x, y, like, item, facing, ai, ...} or
{table, force: true, x, y, facing}]. Monsters are the disc's own ("S3:0xA8"): their sprites, models and records are on
it. A battle's tables keep their size (0x1022 bytes, 52 slots), so its scene file keeps its size and the build
patches it into a copy of the player's image in place (tools/disc/quick_patch.py): Work/original/<DISC>/<DISC>
edited.cue. S3 first; the PD, S1 (72-slot tables) and S2 next.

The same edits as build_battle makes for a mixed bank's battle, without the bank: the base battle's own monsters stay
as they are, a swap names another monster of the disc by its own id.
"""
import os, re, sys, json, shutil, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for d in ('tools/scenes', 'tools/disc', 'tools/text', 'emu'): sys.path.insert(0, os.path.join(ROOT, d))
import build_scenes, x5lib
from build_scenes import battle_tables, apply_ai, apply_ai_extras, facing_bits, TOKENS, RESERVE_OFF, BARREL
from paths import WORK

PROJ = os.path.join(ROOT, 'original')
DISCS = ('S3',)                             # the discs this version builds for (the PD, S1, S2 to come)
# a state of each disc for Run in game: the row is asked for from it (a town with the player in control)
STATES = {'S3': os.path.join(WORK, 'runs', 'scenes', 'sc56_end.state')}


def check_disc(disc):
    if disc not in DISCS: raise ValueError(f'{disc}: not an original disc this version builds for ({", ".join(DISCS)})')
    return disc


def project_path(disc): return os.path.join(PROJ, check_disc(disc), 'battles.json')


def load(disc):
    p = project_path(disc)
    return json.load(open(p, encoding='utf-8')) if os.path.exists(p) else {'battles': {}}


def save_battle(disc, row, battle):
    """a battle's edits (an empty one drops the battle from the project)"""
    pj = load(disc)
    if battle and any(battle.get(k) for k in ('enemies', 'slots', 'add')): pj['battles'][str(int(row))] = {'battle': battle}
    else: pj['battles'].pop(str(int(row)), None)
    os.makedirs(os.path.dirname(project_path(disc)), exist_ok=True)
    with open(project_path(disc), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(pj, f, indent=2, ensure_ascii=False); f.write('\n')
    return pj['battles'].get(str(int(row)), {}).get('battle', {})


class Source:
    """the disc's files and scene table (build_scenes.S3Source over the player's image)"""
    def __init__(self, disc):
        from iso import Iso
        self.disc = check_disc(disc)
        self.iso = Iso(x5lib.DISCS[disc])
        self.files = list(self.iso.walk())
        self.by = {e['dirindex']: e for e in self.files}
        x = next(e for e in self.files if e['name'] == 'X002.BIN')
        self.src = build_scenes.S3Source(self.iso, self.by, self.iso.read(x['lba'], x['size']))

    def battles(self):
        out = []
        for n in range(self.src.nrows()):
            r = self.src.row(n)
            if r['chp'] and r['x1'] in self.by:
                out.append({'row': n, 'x1': self.by[r['x1']]['name'], 'battle_id': r['chp']})
        return out

    def x1(self, row):
        r = self.src.row(int(row))
        if not r['chp']: raise ValueError(f'{self.disc} row {row} is not a battle')
        return self.by[r['x1']]['name'], self.src.read(r['x1'])


def apply_battle(x1, bt, disc, where):
    """the edits of one battle on its scene file: (new bytes, log lines)"""
    x1, log = bytearray(x1), []
    def own(spec, what):
        m = re.fullmatch(r'(\w+):(0x[0-9a-fA-F]+|\d+)', str(spec).strip())
        if not m: raise ValueError(f'{where}: {what}: monster "{spec}" (expected {disc}:0x..)')
        if m.group(1) != disc: raise ValueError(f'{where}: {what}: {spec} is not a {disc} monster (an original disc has its own only)')
        return int(m.group(2), 0)
    num = lambda v: int(str(v), 0)
    swap = {num(k): own(v, f'"enemies" {k}') for k, v in bt.get('enemies', {}).items()}
    slots = {}
    for k, v in bt.get('slots', {}).items():
        t_, s_ = str(k).split(':')
        slots[(int(t_), int(s_))] = v if isinstance(v, dict) else {'monster': v}
    tabs = dict(battle_tables(x1))
    for k, a in enumerate(bt.get('add', [])):           # after each table's slots, in order (unit numbers follow)
        t = num(a.get('table', next(iter(tabs))))
        if t not in tabs: raise ValueError(f'{where}: "add" {k}: the battle has no table {t}')
        off = tabs[t]; n = struct.unpack_from('>h', x1, off)[0]
        if n >= 52: raise ValueError(f'{where}: "add" {k}: table {t} has 52 slots already')
        so = off + 0x0A + 0x34 * n
        sl = lambda i: struct.unpack_from('>h', x1, off + 0x0A + 0x34 * i)[0]
        if a.get('force'):                               # a force place: a copy of the table's first one
            src = next((off + 0x0A + 0x34 * i for i in range(n) if sl(i) == -1), None)
            if src is None: raise ValueError(f'{where}: "add" {k}: table {t} has no force place to copy')
            x1[so:so + 0x34] = x1[src:src + 0x34]
            struct.pack_into('>hh', x1, so + 2, num(a['x']), num(a['y']))
            if 'facing' in a: x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(a['facing'], f'{where}: "add" {k}')
            struct.pack_into('>h', x1, off, n + 1); log.append(f'{t}:{n} force place added'); continue
        if a.get('like'):
            lt, ls = (int(x) for x in str(a['like']).split(':')); src = tabs[lt] + 0x0A + 0x34 * ls
        else:
            src = next((off + 0x0A + 0x34 * i for i in range(n) if sl(i) >= 0 and sl(i) not in TOKENS), None)
            if src is None: raise ValueError(f'{where}: "add" {k}: table {t} has no monster slot to copy (give "like")')
        mid = own(a['monster'], f'"add" {k}')
        if mid == BARREL: raise ValueError(f'{where}: "add" {k}: barrels need battle code, not built for original discs yet')
        x1[so:so + 0x34] = x1[src:src + 0x34]
        struct.pack_into('>hhh', x1, so, mid, num(a['x']), num(a['y']))
        if 'item' in a: struct.pack_into('>hh', x1, so + 6, num(a['item']), 1)    # held, dropped when it falls
        if 'ai' in a: apply_ai(x1, off, so, a['ai'], f'{where}: "add" {k}')
        if any(q in a for q in ('still', 'until_flag', 'favours', 'revenge')): apply_ai_extras(x1, so, a, f'{where}: "add" {k}')
        if a.get('reserve'): x1[so + 13] = (x1[so + 13] & 0x80) | 2
        if a.get('ally'): x1[so + 17] = 0
        if 'facing' in a: x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(a['facing'], f'{where}: "add" {k}')
        struct.pack_into('>h', x1, off, n + 1); log.append(f'{t}:{n} added {mid:#x}')
    done = set()
    for t, off in battle_tables(x1):
        for i in range(struct.unpack_from('>h', x1, off)[0]):
            so = off + 0x0A + 0x34 * i
            m = struct.unpack_from('>h', x1, so)[0]
            v = slots.get((t, i))
            if v is not None:
                done.add((t, i))
                if v.get('remove') and m == -1:          # a force place taken away: X012 skips x = -1
                    struct.pack_into('>h', x1, so + 2, -1); log.append(f'{t}:{i} force place taken away')
                elif v.get('remove'):
                    if m < 0 or m in TOKENS: raise ValueError(f'{where}: "slots" {t}:{i}: only monster slots and force places can be removed')
                    x1[so + 13] = (x1[so + 13] & 0x80) | RESERVE_OFF; x1[so + 15] = (x1[so + 15] & 0xF0) | 0xF
                    log.append(f'{t}:{i} kept off the field')
                else:
                    struct.pack_into('>hh', x1, so + 2, num(v.get('x', struct.unpack_from('>h', x1, so + 2)[0])),
                                     num(v.get('y', struct.unpack_from('>h', x1, so + 4)[0])))
                if 'ai' in v: apply_ai(x1, off, so, v['ai'], f'{where}: "slots" {t}:{i}'); log.append(f'{t}:{i} AI')
                if any(q in v for q in ('still', 'until_flag', 'favours', 'revenge')):
                    log.append(f'{t}:{i} ' + ', '.join(apply_ai_extras(x1, so, v, f'{where}: "slots" {t}:{i}')))
                if v.get('reserve'): x1[so + 13] = (x1[so + 13] & 0x80) | 2; log.append(f'{t}:{i} reserve')
                if v.get('ally'): x1[so + 17] = 0; log.append(f'{t}:{i} ally')
                if 'facing' in v:
                    x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(v['facing'], f'{where}: "slots" {t}:{i}'); log.append(f'{t}:{i} facing')
            if m < 0 or m in TOKENS: continue
            new = own(v['monster'], f'"slots" {t}:{i}') if v and v.get('monster') else swap.get(m)
            if new is not None and new != m:
                if new == BARREL: raise ValueError(f'{where}: {t}:{i}: barrels need battle code, not built for original discs yet')
                struct.pack_into('>h', x1, so, new); log.append(f'{t}:{i} {m:#x}->{new:#x}')
    for k in set(slots) - done: raise ValueError(f'{where}: "slots" {k[0]}:{k[1]}: no slot there')
    return bytes(x1), log


def image_prefix(disc): return os.path.join(WORK, 'original', disc, f'{disc} edited')


def build(disc):
    """a fresh copy of the player's image with every edited battle patched in: {ok, output, image}"""
    import quick_patch
    src, pj, out = Source(disc), load(disc), []
    files = {}
    for row, b in sorted(pj['battles'].items(), key=lambda kv: int(kv[0])):
        name, x1 = src.x1(int(row))
        x1 = files.get(name, x1)                          # rows sharing a scene file: their edits in turn
        new, log = apply_battle(x1, b['battle'], disc, f'{disc} row {row} ({name})')
        files[name] = new
        out.append(f'row {row} {name}: ' + (', '.join(log) or 'no change'))
    pre = image_prefix(disc)
    os.makedirs(os.path.dirname(pre), exist_ok=True)
    bin_src = x5lib.DISCS[disc]; cue_src = os.path.splitext(bin_src)[0] + '.cue'
    shutil.copyfile(bin_src, pre + '.bin')                # always from the player's disc: no edits left over
    cue = open(cue_src, encoding='utf-8', errors='replace').read()
    cue = re.sub(r'FILE "[^"]+"', f'FILE "{os.path.basename(pre)}.bin"', cue, count=1)
    open(pre + '.cue', 'w', encoding='utf-8', newline='\n').write(cue)
    if files and not quick_patch.quick_patch(pre + '.cue', files, log=out.append):
        return {'ok': False, 'output': '\n'.join(out + ['a file no longer fits its sectors']), 'image': None}
    out.append(f'image: {pre}.cue ({len(files)} file(s) patched)')
    return {'ok': True, 'output': '\n'.join(out), 'image': pre}
