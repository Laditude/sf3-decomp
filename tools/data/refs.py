"""The tables that point at the portraits, sprite sheets and combat models (docs/DATA_TABLES.md "Faces, sprites and
models"): which file and where each face, portrait slot, sprite set and model comes from. Per disc, raw ids, as the
other tables (tools/data/common.py: stored and info columns, the round trip).

    python -I tools/data/refs.py [--discs S1,S2,S3,PD] [--out DIR]     # CSV + round trip of every table

  faces              X022's dialogue face table: face -> KAO file, offset, size
  npc_faces          X002's NPC face list: a room sprite's key -> its face
  portrait_slots     X017's 64 x 64 portrait offsets [FACE64 file][character][tier] (copies in X008, X025 / X032)
  monster_portraits  X017's FACE64M groups: the monster classes each FACE64M slot is for (copy in X008, X032)
  party_sprites      X007's battle sprite rows (CBPnn.CHP): per tier the map set and the HUD figure
  field_sprites      X022's field sprite rows (CBFnn.CHP): per tier the small and the full set
  leader_sprites     X008's field-walk rows of the leaders (CBWnn.CHP)
  monster_figures    X007's HUD figure sets (ENEMY.CHP) by monster sprite index
  monster_sprites    X007's map sprite sets (ENEMYS.CHP) by monster sprite index
  model_packs        X014's character model packs (S3, PD): character -> X8PCnnX file, entry size, entries present
  model_sets         X014's character model sets (S2): character -> first X8PCnnA-H file, a sub-model per slot
  model_files        X014's model file list (S1): model -> X8PC file (characters 8 a character, then the monsters)
  monster_models     X014's monster -> model exceptions (S2, S3, PD; S1 keeps them in code)

DIR/<disc>/<table>.csv (DIR = Work/data; never into the repository) and DIR/refs_report.txt."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import (Col, Field, Layout, Table, ArrayTable, ListTable, Patch, info, disc, number, round_trip,  # noqa
                    write_csv, WORK_DATA, TAGS, hexid)

# ------------------------------------------------------------------------------------------------ places (file offsets)
# X022's face table: the module's last N x 12 bytes
FACES_N = dict(S1=256, S2=256, S3=300, PD=300)
# X002 NPC face list (x002_portrait 0x0602B918 on S3; S1's literal at X002 +0x1480): (offset, entry size)
NPC_FACES = dict(S1=(0x2A0C, 4), S2=(0x2D14, 4), S3=(0x33B0, 6), PD=(0x3460, 6))
# X017 portrait offsets [4][64][4] u32 (FACE_OFF 0x0608D8C8 on S3) and the copies (X008 FACE_ADDR, X025 / X032)
PORTRAITS = dict(S1=[('X017.BIN', 0x5680), ('X008.BIN', 0x6B74), ('X032.BIN', 0x7F78)],
                 S2=[('X017.BIN', 0x58B0), ('X008.BIN', 0x6DCC), ('X025.BIN', 0x149C)],
                 S3=[('X017.BIN', 0x58C8), ('X008.BIN', 0x6E74), ('X025.BIN', 0x1894)],
                 PD=[('X017.BIN', 0x58D0), ('X008.BIN', 0x6E7C), ('X025.BIN', 0x1894)])
# X017 NPC_FACES (0x0608E8C8 on S3): s16 classes, groups split by 999, -1 ended; copies
MONSTER_PORTRAITS = dict(S1=[('X017.BIN', 0x6680), ('X008.BIN', 0x7B74), ('X032.BIN', 0x8F78)],
                         S2=[('X017.BIN', 0x68B0), ('X008.BIN', 0x7DCC)],
                         S3=[('X017.BIN', 0x68C8), ('X008.BIN', 0x7E74)],
                         PD=[('X017.BIN', 0x68D0), ('X008.BIN', 0x7E7C)])
# sprite rows, 28 bytes: (file, offset, rows); S2 keeps rows only for its own characters
PARTY = dict(S2=('X007.BIN', 0x7EAC, 38), S3=('X007.BIN', 0x8150, 60), PD=('X007.BIN', 0x8110, 60))
FIELD = dict(S2=('X022.BIN', 0x54E4, 20), S3=('X022.BIN', 0x5EE0, 60), PD=('X022.BIN', 0x5EE0, 60))
LEADERS = dict(S2=('X008.BIN', 0x6B84), S3=('X008.BIN', 0x6BF4), PD=('X008.BIN', 0x6BFC))
# monster sprite set tables (192 x {sector, size / 16})
FIGURES = dict(S2=('X007.BIN', 0x82D4), S3=('X007.BIN', 0x87E0), PD=('X007.BIN', 0x87A0))
MSPRITES = dict(S2=('X007.BIN', 0x85D4), S3=('X007.BIN', 0x8AE0), PD=('X007.BIN', 0x8AA0))
MONSTER_SETS = 192
# combat models (X014)
PACKS = dict(S3=('X014.BIN', 0x12A00, 59), PD=('X014.BIN', 0x12AB4, 60))      # S3's row 59 would be the next table
SETS_S2 = ('X014.BIN', 0x125C4, 40)
FILES_S1 = ('X014.BIN', 0xF5A8, 21 * 8 + 145)
MONSTER_MODELS = dict(S2=('X014.BIN', 0x12528, 4), S3=('X014.BIN', 0x14ED0, 2), PD=('X014.BIN', 0x14F78, 2))


def fname(d, f):
    return d.by_index.get(f, '') if f not in (0xFFFF, 0xFFFFFFFF) else ''


def cname(d, c):
    return d.name('characters', c) if 0 <= c < 60 else ''


def tier_of_face(tag, face):
    """(character, tier) of a character face id (c + 60 x tier; S1 and S2 one promotion), or None"""
    tiers = 3 if tag in ('S3', 'PD') else 2
    return divmod(face, 60)[::-1] if face < 60 * tiers else None


# ------------------------------------------------------------------------------------------------ faces
FW = 'X022 face table (the module\'s last 300 x 12 bytes on S3 and the PD, 256 x 12 on S1 and S2; X022 0x060765B0 on S3)'


class Faces(ArrayTable):
    name = 'faces'
    id_col = Col('face', 'x', 2, desc='face id: a character\'s c + 60 x tier (S1, S2: one promotion), NPCs above',
                 where='X022 say_face / X002 export 67 portrait_id', width=3)

    def layout(self, d):
        c = lambda *a, **k: Col(*a, **k)
        return Layout(12, [Field(c('file', 'x', 4, desc='the KAO file (directory index; 0xFFFFFFFF none)', where=FW + ' +0',
                                   width=3), 0),
                           Field(c('offset', 'x', 4, desc='the face\'s block: byte offset in the file', where=FW + ' +4',
                                   width=4), 4),
                           Field(c('size', 'x', 4, desc='bytes read (the block\'s slot)', where=FW + ' +8', width=4), 8)]).check()

    def where(self, d):
        x = d.read('X022.BIN'); n = FACES_N[d.tag]
        return [('X022.BIN', len(x) - 12 * n)], n

    def info_cols(self):
        return [('file', info('file_name', 'the KAO file\'s name')),
                (None, info('character', 'the character (for faces c + 60 x tier)')),
                (None, info('tier')), (None, info('character_name'))]

    def info(self, d, i, rec):
        f = struct.unpack_from('>I', rec)[0]
        ct = tier_of_face(d.tag, i)
        return dict(file_name=fname(d, f), character=str(ct[0]) if ct else '', tier=str(ct[1]) if ct else '',
                    character_name=cname(d, ct[0]) if ct else '')


# ------------------------------------------------------------------------------------------------ NPC faces
NW = 'X002 NPC face list (x002_portrait 0x0602B918: 0x0602D3B0 on S3, -1 ended)'


class NpcFaces(ListTable):
    name = 'npc_faces'
    key = ('key',)
    end = b'\xFF\xFF'

    def layout(self, d):
        c = lambda *a, **k: Col(*a, **k)
        w = 1 if d.tag in ('S1', 'S2') else 2
        return Layout(2 + 2 * w, [
            Field(c('key', 'x', 2, desc='the sprite\'s key: its sprite data +0x22 (a room sprite code, a battle sprite '
                    '0xC8 + n, ...)', where=NW + ' +0', width=3), 0),
            Field(c('face', 'x', w, desc='its face (faces table)', where=NW + ' +2', ref='faces', width=3), 2),
            Field(c('face_b', 'x', w, desc='a second face (S3\'s portrait code reads only the first; on the discs the '
                    'two are equal or 0)', where=NW + f' +{2 + w}', width=3), 2 + w)]).check()

    def where(self, d): return [('X002.BIN', NPC_FACES[d.tag][0])]


# ------------------------------------------------------------------------------------------------ portrait slots
PW = 'X017 FACE_OFF 0x0608D8C8 (S3) [file][character][tier] u32; x017_face_draw 0x0608D690'
F64 = ('FACE64A', 'FACE64B', 'FACE64C', 'FACE64D')


class PortraitSlots(ArrayTable):
    name = 'portrait_slots'
    id_col = Col('row', 'x', 2, desc='file x 64 + character: the portrait of character c is row (c / 20, at most 3) '
                 'x 64 + c (FACE64D for 60 and up)', width=3)

    def layout(self, d):
        return Layout(16, [Field(Col(f'tier{t}', 'x', 4, desc=f'promotion tier {t}: the byte offset in the FACE64 file '
                                     '(0x2000 a slot; 0xFFFFFFFF none)', where=PW + f' +{4 * t}', width=4), 4 * t)
                           for t in range(4)]).check()

    def where(self, d): return PORTRAITS[d.tag], 256

    def info_cols(self):
        return [(None, info('file', 'the FACE64 file (by c / 20)')), (None, info('character')),
                (None, info('character_name')), ('tier3', info('slots', 'the four offsets as slot numbers (/ 0x2000)'))]

    def info(self, d, i, rec):
        f, c = divmod(i, 64)
        offs = struct.unpack('>4I', rec)
        return dict(file=F64[f], character=str(c), character_name=cname(d, c),
                    slots=' '.join('-' if o == 0xFFFFFFFF else str(o // 0x2000) if o % 0x2000 == 0 else hex(o) for o in offs))


# ------------------------------------------------------------------------------------------------ monster portraits
MW = 'X017 NPC_FACES 0x0608E8C8 (S3; s16 classes, a group per FACE64M slot split by 999, -1 ended); x017_npc_face'


class MonsterPortraits(Table):
    name = 'monster_portraits'
    key = ('slot',)

    def columns(self, tag=None):
        return [Col('slot', 'u', 1, desc='the FACE64M slot (portrait 0x80 | slot)', where=MW),
                Col('classes', 'x', 2, desc='the monster classes (record +0x78) shown with it, space-separated hex',
                    where=MW + ': the group\'s ids'),
                info('class_names')]

    def available(self, d): return d.tag in MONSTER_PORTRAITS

    def values(self, d):
        f, o = MONSTER_PORTRAITS[d.tag][0]; x = d.read(f); out = []
        while True:
            v = struct.unpack_from('>h', x, o)[0]; o += 2; out.append(v)
            if v == -1: return out

    def read(self, d):
        vals = self.values(d)[:-1]; groups = [[]]
        for v in vals:
            if v == 999: groups.append([])
            else: groups[-1].append(v)
        return [dict(slot=str(k), classes=' '.join(f'0x{v:02X}' for v in g),
                     class_names=', '.join(d.name('classes', v) for v in g)) for k, g in enumerate(groups)]

    def write(self, d, rows):
        by = {number(r['slot']): r for r in rows}
        if sorted(by) != list(range(len(by))): raise ValueError('monster_portraits: slots must run 0..n-1')
        vals = []
        for k in range(len(by)):
            if k: vals.append(999)
            vals += [number(v) for v in by[k]['classes'].split()]
        data = struct.pack(f'>{len(vals) + 1}h', *vals, -1)
        old = 2 * len(self.values(d))
        if len(data) > old: raise ValueError(f'monster_portraits: {len(data)} bytes, the disc has room for {old}')
        return [Patch(f, o, data) for f, o in MONSTER_PORTRAITS[d.tag]]


# ------------------------------------------------------------------------------------------------ sprite rows
def sprite_layout(where, sets):
    """28 bytes: s16 character, u16 file, then per tier 0-2 two sets {u16 sector, u16 size / 16}"""
    c = lambda *a, **k: Col(*a, **k)
    f = [Field(c('character', 's', 2, desc='the character id the row is for (rows are searched by it)', where=where + ' +0',
                 ref='characters'), 0),
         Field(c('file', 'x', 2, desc='the sprite file (directory index)', where=where + ' +2', width=3), 2)]
    for t in range(3):
        for k, (s, desc) in enumerate(sets):
            o = 4 + 8 * t + 4 * k
            f += [Field(c(f't{t}_{s}_sector', 'u', 2, desc=f'tier {t}: the {desc}: its first sector in the file (x 0x800)',
                          where=where + f' +{o}'), o),
                  Field(c(f't{t}_{s}_size', 'u', 2, desc=f'tier {t}: the {desc}: its size / 16', where=where + f' +{o + 2}'), o + 2)]
    return Layout(28, f).check()


class SpriteRows(ArrayTable):
    id_col = Col('row', 'u', 1, desc='the row\'s position in the table')
    sets = ()
    places = {}
    wdesc = ''

    def layout(self, d): return sprite_layout(self.wdesc, self.sets)

    def where(self, d):
        if d.tag not in self.places: return None
        f, o, n = self.places[d.tag]
        return [(f, o)], n

    def info_cols(self):
        return [('character', info('character_name')), ('file', info('file_name'))]

    def info(self, d, i, rec):
        c, f = struct.unpack_from('>hH', rec)
        return dict(character_name=cname(d, c), file_name=fname(d, f))


class PartySprites(SpriteRows):
    name = 'party_sprites'
    sets = (('map', 'battle map sprite set (x007_sheets_load)'), ('hud', 'HUD figure set (x007_unit_sheet_load)'))
    places = PARTY
    wdesc = 'X007 party sprite rows (0x0605C650 on S3)'


class FieldSprites(SpriteRows):
    name = 'field_sprites'
    sets = (('small', 'small set (variant 0)'), ('full', 'full set (variant 1)'))
    places = FIELD
    wdesc = 'X022 field sprite rows (0x06075EE0 on S3; x022_load_char_sprites)'


class LeaderSprites(ListTable):
    name = 'leader_sprites'
    key = ('character',)
    end = b'\xFF\xFF'

    def layout(self, d):
        return sprite_layout('X008 leader sprite rows (0x0605B0F4 on S3; x008_char_sprite reads the second set)',
                             (('small', 'first set'), ('walk', 'field-walk set (x008_char_sprite)')))

    def where(self, d): return [LEADERS[d.tag]] if d.tag in LEADERS else None

    def info_cols(self):
        return [('character', info('character_name')), ('file', info('file_name'))]

    def info(self, d, rec):
        c, f = struct.unpack_from('>hH', rec)
        return dict(character_name=cname(d, c), file_name=fname(d, f))


class MonsterSets(ArrayTable):
    id_col = Col('sprite', 'x', 1, desc='the monster sprite index (X005 export 39 of the class)', width=2)
    places = {}
    wdesc = ''

    def layout(self, d):
        return Layout(4, [Field(Col('sector', 'u', 2, desc='first sector in the file (x 0x800)', where=self.wdesc + ' +0'), 0),
                          Field(Col('size', 'u', 2, desc='size / 16', where=self.wdesc + ' +2'), 2)]).check()

    def where(self, d):
        if d.tag not in self.places: return None
        f, o = self.places[d.tag]
        return [(f, o)], MONSTER_SETS


class MonsterFigures(MonsterSets):
    name = 'monster_figures'
    places = FIGURES
    wdesc = 'X007 HUD figures in ENEMY.CHP (0x0605CCE0 on S3; x007_unit_sheet_load)'


class MonsterSprites(MonsterSets):
    name = 'monster_sprites'
    places = MSPRITES
    wdesc = 'X007 map sprite sets in ENEMYS.CHP / ENEMYS2.CHP (0x0605CFE0 on S3; x007_sheets_load)'


# ------------------------------------------------------------------------------------------------ combat models
KW = 'X014 model packs (0x0609AA00 on S3; x014_pack 0x06098C24)'


class ModelPacks(ArrayTable):
    name = 'model_packs'
    id_col = Col('character', 'x', 1, desc='the character (model id / 16; model id = c x 16 + tier x 4 + X002 export 64)',
                 ref='characters', width=2)

    def layout(self, d):
        c = lambda *a, **k: Col(*a, **k)
        return Layout(12, [Field(c('file', 'x', 4, desc='the X8PCnnX file (directory index)', where=KW + ' +0', width=3), 0),
                           Field(c('entry_size', 'x', 4, desc='bytes a sub-model takes in the file', where=KW + ' +4',
                                   width=4), 4),
                           Field(c('mask', 'x', 4, desc='the sub-models present, a bit per entry (tier x 4 + slot); 0 '
                                   'sends the character to row 0', where=KW + ' +8', width=4), 8)]).check()

    def where(self, d):
        if d.tag not in PACKS: return None
        f, o, n = PACKS[d.tag]
        return [(f, o)], n

    def info_cols(self): return [(None, info('character_name')), ('file', info('file_name'))]

    def info(self, d, i, rec):
        return dict(character_name=cname(d, i), file_name=fname(d, struct.unpack_from('>I', rec)[0]))


class ModelSets(ArrayTable):
    name = 'model_sets'
    id_col = Col('character', 'x', 1, desc='the character (S2: model id = c x 8 + tier x 4 + slot)', ref='characters',
                 width=2)
    W = 'X014 S2 model sets (0x0609A5C4; read by 0x06097E94)'

    def layout(self, d):
        c = lambda *a, **k: Col(*a, **k)
        return Layout(8, [Field(c('first_file', 'x', 4, desc='the first of its X8PCnnA-H files (directory index)',
                                  where=self.W + ' +0', width=3), 0)] +
                      [Field(c(f'slot{k}', 'x', 0.5, desc=f'model tier {k // 4} slot {k % 4}: the file first_file + '
                               'this (15 none); the u32 at +4 holds slot k in bits 4k-4k+3',
                               where=self.W + f' +{7 - k // 2}'), 7 - k // 2, 'lo' if k % 2 == 0 else 'hi')
                       for k in range(8)]).check()

    def where(self, d): return ([(SETS_S2[0], SETS_S2[1])], SETS_S2[2]) if d.tag == 'S2' else None

    def info_cols(self): return [(None, info('character_name')), ('first_file', info('file_name'))]

    def info(self, d, i, rec):
        return dict(character_name=cname(d, i), file_name=fname(d, struct.unpack_from('>I', rec)[0]))


class ModelFiles(ArrayTable):
    name = 'model_files'
    id_col = Col('model', 'x', 2, desc='the model: a character c\'s c x 8 + tier x 4 + slot (0-167), then the monster '
                 'models from 168 (0x2000 | m reads entry 168 + m)', width=3)
    W = 'X014 S1 model files (0x060975A8; read at 0x06092144)'

    def layout(self, d):
        return Layout(4, [Field(Col('file', 'x', 4, desc='the X8PC file (directory index; 0xFFFFFFFF none)',
                                    where=self.W + ' +0', width=3), 0)]).check()

    def where(self, d): return ([(FILES_S1[0], FILES_S1[1])], FILES_S1[2]) if d.tag == 'S1' else None

    def info_cols(self): return [('file', info('file_name')), (None, info('who'))]

    def info(self, d, i, rec):
        who = f'{cname(d, i // 8)} tier {i % 8 // 4} slot {i % 4}' if i < 168 else f'monster model {i - 168}'
        return dict(file_name=fname(d, struct.unpack_from('>I', rec)[0]), who=who)


class MonsterModels(ListTable):
    name = 'monster_models'
    key = ('monster',)
    W = 'X014 monster model pairs (0x0609CED0 on S3; x014_monster_model 0x06099DE0); not listed: the monster\'s own id'

    def layout(self, d):
        w = 2 if d.tag == 'S2' else 1
        return Layout(2 * w, [Field(Col('monster', 'x', w, desc='the monster id (record +0x78)', where=self.W + ' +0',
                                        ref='monsters', width=2), 0),
                              Field(Col('model', 'x', w, desc='its model: X8PC(700 + model)', where=self.W + f' +{w}',
                                        width=2), w)]).check()

    def where(self, d): return [MONSTER_MODELS[d.tag][:2]] if d.tag in MONSTER_MODELS else None

    def records(self, d):
        self.end = b'\xFF\xFF' if d.tag == 'S2' else b'\xFF'
        return super().records(d)

    def room(self, d):
        self.end = b'\xFF\xFF' if d.tag == 'S2' else b'\xFF'
        return super().room(d)

    def write(self, d, rows):
        self.end = b'\xFF\xFF' if d.tag == 'S2' else b'\xFF'
        return super().write(d, rows)

    def info_cols(self): return [('monster', info('monster_name'))]

    def info(self, d, rec):
        return dict(monster_name=d.name('monsters', rec[1] if d.tag == 'S2' else rec[0]))


ALL = [Faces(), NpcFaces(), PortraitSlots(), MonsterPortraits(), PartySprites(), FieldSprites(), LeaderSprites(),
       MonsterFigures(), MonsterSprites(), ModelPacks(), ModelSets(), ModelFiles(), MonsterModels()]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(TAGS))
    ap.add_argument('--out', default=WORK_DATA)
    a = ap.parse_args()
    lines, bad = [], 0
    for tag in a.discs.split(','):
        d = disc(tag)
        for t in ALL:
            if not t.available(d):
                lines.append(f'{t.name:18} {tag}  not on this disc'); continue
            rows = t.read(d)
            write_csv(os.path.join(a.out, tag, t.name + '.csv'), t.header(tag), rows)
            ok, msg = round_trip(t, d, rows)
            bad += not ok
            lines.append(f'{t.name:18} {tag}  {len(rows):4} rows  {"OK" if ok else "FAILS"} {msg}')
    print('\n'.join(lines))
    with open(os.path.join(a.out, 'refs_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('Face, sprite and model reference tables: CSV -> binary, compared with the disc (tools/data/refs.py)\n\n'
                + '\n'.join(lines) + f'\n\nround trips failing: {bad}\n')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
