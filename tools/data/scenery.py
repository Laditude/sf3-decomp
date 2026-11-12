"""Combat scenery (docs/DATA_TABLES.md §9b): which stage (X2ST, the 3D ground) and background (BTLENKEI.DAT entry, S1's
X4EN file) each battle map and terrain uses. Data tables like the others (tools/data/common.py: per disc, raw ids, the
round trip into X014; tools/data/extract.py writes them, tools/data/merge.py stacks them). The stages and backgrounds
themselves: tools/data/stages.py.

S2, S3, PD (X014 0x06090468 finds a record by the battle map's file id, game state +0x1A, or returns the first; the PD
keys its own battles 4401-4410 by 0x0608FFC0): 16-byte records {u32 map file id, u32 stage, u16 background, u16 mode
(1-3: how x014_backdrop draws the picture), u16 flag, u16 -1} ended by -1; a stage above 0x05FFFFFF is the address
of 8 X2ST file ids, one per terrain (terrain_stages). S1 (X014 0x0609216C): pairs {u32 map file id, u32 scenery}
ended by -1; GDI.MPD picks its scenery by terrain (16 u32); maps not listed take 0x200 | terrain; scenery n < 0x100
-> X2STnnn (30 entries), 0x1nn -> the 100 series (12), 0x2nn -> X2ST9nn (15); its background X4ENnnn.BIN (0x1nn: n
+ 100)."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Field, Layout, Table, ListTable, ArrayTable, Patch, info, number, TagOnly    # noqa: E402

X14 = 0x06088000
RECORDS = dict(S2=0x060999A0, S3=0x06099EDC, PD=0x0609A110)
S1_PAIRS, S1_GDI = 0x06097A8C, 0x06097B70
S1_STAGES = ((0x06097BB0, 30, 0x000), (0x06097C64, 12, 0x100), (0x06097C28, 15, 0x200))
W = 'X014 battle scenery records (S3 0x06099EDC, S2 0x060999A0, PD 0x0609A110); x014_stage_of 0x06090468'
LIST = 0x05FFFFFF


def fname(d, i): return d.by_index.get(i, '') if i < 0x10000 else ''


class BattleScenery(ListTable):
    name = 'battle_scenery'
    key = ('map',)
    end = b'\xFF\xFF\xFF\xFF'
    doc = 'which stage and background each battle map uses (S2, S3, PD)'

    def layout(self, d):
        c = Col
        return Layout(16, [
            Field(c('map', 'x', 4, desc='the battle map\'s file id (its MPD; the PD\'s battles 4401-4410 their own keys)', where=W + ' +0', width=4), 0),
            Field(c('stage', 'x', 4, desc='the stage: an X2ST file id, or the address of a per-terrain list (terrain_stages)', where=W + ' +4', width=4), 4),
            Field(c('background', 'u', 2, desc='the background: BTLENKEI.DAT entry', where=W + ' +8'), 8),
            Field(c('mode', 'u', 2, desc='how the background is drawn (x014_backdrop: 1 the first bank, 2 the second, 3 both; 0 none)', where=W + ' +10'), 10),
            Field(c('flag', 'x', 2, desc='a flag word (0-3 on the discs)', where=W + ' +12'), 12),
            Field(c('end', 'x', 2, desc='0xFFFF on every record', where=W + ' +14', width=4), 14)]).check()

    def where(self, d): return [('X014.BIN', RECORDS[d.tag] - X14)] if d.tag in RECORDS else None

    def info_cols(self):
        return [('map', info('map_name', 'the map file')), ('stage', info('stage_name', 'the X2ST file, or "terrain list"')),
                ('background', info('background_asset', 'the picture (tools/data/stages.py)'))]

    def info(self, d, rec):
        m, s, bg = struct.unpack_from('>IIH', rec)
        return dict(map_name=fname(d, m), stage_name='terrain list' if s > LIST else fname(d, s),
                    background_asset=f'BTLENKEI.DAT:{bg}')


class TerrainStages(Table):
    """the per-terrain stage lists the records point at: 8 X2ST file ids each"""
    name = 'terrain_stages'
    key = ('list', 'terrain')
    doc = 'the per-terrain stage lists battle_scenery points at (S2, S3)'

    def columns(self, tag=None):
        return [Col('list', 'x', 4, desc='the list\'s address (battle_scenery.stage)', width=8),
                Col('terrain', 'u', 1, desc='the terrain type (0-7)'),
                Col('stage', 'x', 4, desc='the X2ST file id for that terrain', where='X014', width=4),
                info('stage_name', 'the X2ST file')]

    def lists(self, d):
        o = RECORDS[d.tag] - X14; x = d.read('X014.BIN'); out = set()
        while struct.unpack_from('>I', x, o)[0] != 0xFFFFFFFF:
            s = struct.unpack_from('>I', x, o + 4)[0]
            if s > LIST: out.add(s)
            o += 16
        return sorted(out)

    def available(self, d): return d.tag in RECORDS and bool(self.lists(d))

    def read(self, d):
        x = d.read('X014.BIN'); rows = []
        for a in self.lists(d):
            for t, s in enumerate(struct.unpack_from('>8I', x, a - X14)):
                rows.append(dict(list=f'0x{a:08X}', terrain=t, stage=f'0x{s:04X}', stage_name=fname(d, s)))
        return rows

    def write(self, d, rows):
        by = {}
        for r in rows: by.setdefault(number(r['list']), {})[number(r['terrain'])] = number(r['stage'])
        out = []
        for a in self.lists(d):
            v = by.get(a, {})
            if sorted(v) != list(range(8)): raise ValueError(f'terrain_stages: list {a:#x} needs terrains 0-7')
            out.append(Patch('X014.BIN', a - X14, struct.pack('>8I', *[v[t] for t in range(8)])))
        return out


def s1_stage(d, n):
    """S1's scenery n -> its X2ST file id (or None)"""
    x = d.read('X014.BIN')
    for at, cnt, hi in S1_STAGES:
        if n & 0x300 == hi and (n & 0xFF) < cnt: return struct.unpack_from('>I', x, at - X14 + 4 * (n & 0xFF))[0]
    return None


def s1_bg(n): return f'X4EN{n if n < 0x100 else 100 + (n & 0xFF):03d}.BIN' if n < 0x200 else ''


class S1BattleScenery(ListTable):
    name = 's1_battle_scenery'
    key = ('map',)
    end = b'\xFF\xFF\xFF\xFF'
    doc = 'S1: which scenery (stage and background) each battle map uses'
    WS = 'X014 S1 0x06097A8C pairs; 0x0609216C'

    def layout(self, d):
        return Layout(8, [Field(Col('map', 'x', 4, desc='the battle map\'s file id', where=self.WS + ' +0', width=4), 0),
                          Field(Col('scenery', 'x', 4, desc='its scenery number (s1_scenery_stages; background X4ENnnn)',
                                    where=self.WS + ' +4', width=4), 4)]).check()

    def where(self, d): return [('X014.BIN', S1_PAIRS - X14)] if d.tag == 'S1' else None

    def info_cols(self):
        return [('map', info('map_name')), ('scenery', info('stage_name')), ('scenery', info('background_name'))]

    def info(self, d, rec):
        m, n = struct.unpack('>II', rec)
        s = s1_stage(d, n)
        return dict(map_name=fname(d, m), stage_name=fname(d, s) if s is not None else '', background_name=s1_bg(n))


class S1SceneryStages(Table):
    name = 's1_scenery_stages'
    key = ('scenery',)
    doc = 'S1: each scenery number\'s stage (X2ST file id; -1 none)'

    def columns(self, tag=None):
        return [Col('scenery', 'x', 2, desc='the scenery number: n, 0x100 + n (the 100 series), 0x200 + terrain'),
                Col('stage', 'x', 4, desc='its X2ST file id (0xFFFFFFFF none)', where='X014 S1 0x06097BB0 / 0x06097C64 / 0x06097C28', width=4),
                info('stage_name'), info('background_name', 'the X4EN file of that scenery (0x2nn: none)')]

    def available(self, d): return d.tag == 'S1'

    def read(self, d):
        x = d.read('X014.BIN'); rows = []
        for at, cnt, hi in S1_STAGES:
            for k in range(cnt):
                s = struct.unpack_from('>I', x, at - X14 + 4 * k)[0]
                rows.append(dict(scenery=f'0x{hi | k:03X}', stage=f'0x{s:04X}' if s != 0xFFFFFFFF else '0xFFFFFFFF',
                                 stage_name=fname(d, s), background_name=s1_bg(hi | k)))
        return rows

    def write(self, d, rows):
        by = {number(r['scenery']): number(r['stage']) for r in rows}
        out = []
        for at, cnt, hi in S1_STAGES:
            if any((hi | k) not in by for k in range(cnt)): raise ValueError('s1_scenery_stages: a scenery row is missing')
            out.append(Patch('X014.BIN', at - X14, struct.pack(f'>{cnt}I', *[by[hi | k] for k in range(cnt)])))
        return out


class S1GdiTerrain(ArrayTable):
    name = 's1_gdi_terrain'
    key = ('terrain',)
    doc = 'S1: GDI.MPD\'s scenery by terrain type'
    id_col = Col('terrain', 'u', 1, desc='the terrain type')

    def layout(self, d):
        return Layout(4, [Field(Col('scenery', 'x', 4, desc='the scenery number for that terrain on GDI.MPD',
                                    where='X014 S1 0x06097B70 (16 u32)', width=4), 0)]).check()

    def where(self, d): return ([('X014.BIN', S1_GDI - X14)], 16) if d.tag == 'S1' else None


TABLES = [BattleScenery(), TerrainStages(), S1BattleScenery(), S1SceneryStages(), S1GdiTerrain()]


def stacked(m, tables):
    """merged = every disc's rows with a 'scenario' column (the ids are each disc's own: file ids differ); the
    project id is '<disc>/<key>'"""
    out = {}
    for t in tables:
        head = ['sf3sync_id', 'scenario'] + t.header('S3' if t.name[:2] != 's1' else 'S1')
        rows = []
        for tag in m.tags:
            for r in m.rows(tag, t.name) or []:
                rows.append(dict(r, scenario=tag, sf3sync_id='/'.join([tag] + [r[k] for k in t.key])))
        out[t.name] = (head, rows)
    return out


def merged(m): return stacked(m, TABLES)
