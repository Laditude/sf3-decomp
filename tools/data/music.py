"""Which songs, tone banks and levels the music and sound ids use (docs/DATA_TABLES.md §9f): 1ST's sound tables and X007's
battle music, as data tables (tools/data/common.py: per disc, raw values, the round trip).

1ST (loaded at 0x06004000; docs/MUSIC_AUDIT.md §1.2), back to back:
  group table   8 bytes a group: {u32 the SEQ file's GFS id (group 0: 0, the resident bank), u32 the tone index (99:
                none)}; S1 0x0601FCF0 (18), S2 0x060214C8 (21), S3 0x06021558 (31), PD 0x0602152C (31)
  tone table    u32 a TON file's GFS id per tone index (the group's); S1 9, S2 12, S3 12, PD 12
  id map        blocks {s16 group, then {s16 id, s16 song} ..., -1}, the last block followed by -1; then zero bytes up to
                the volume table (the room a longer map has)
  volume table  1 byte per music id (S1 0x30, S2 0x3C, S3 and PD 0x48 ids)
  effect table  1 byte per sound effect id from 0x200 (the code adds the id to the table's address - 0x200; S1 104,
                S2 132, S3 and PD 152 entries, to the variables after it)
X007, the unit's music when its turn starts (S3 x007_unit_sound, 0x06056698):
  party table   S2 0x0605D5D0, S3 0x0605D714: 12 bytes, force nibble x 3 + class tier (S1: code; the PD's X007 has no
                party table)
  pairs         S3 0x0605D6D4, PD 0x0605D694: {u8 monster, u8 music id} until 0xFF (the 0xFF and the byte after it kept)
  monster table S1 0x0605E49C (154 bytes, to the next table), S2 0x0605D510 (192): 1 byte per monster id
The music ids reach the pump at 1ST 0x060128E8; GFS ids are the directory index (Work/assets/inventory.csv's dirindex)."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Field, Layout, ArrayTable, Table, Patch, number, TAGS          # noqa: E402

B1ST = 0x06004000
FIRST = '1ST.BIN'
# group table, tone table, id map, volume table, effect table base (+ 0x200 = its start), and the counts
SND = dict(S1=(0x0601FCF0, 18, 0x0601FD80, 9, 0x0601FDA4, 0x0601FE9C, 0x30, 0x0601FCCC, 104),
           S2=(0x060214C8, 21, 0x06021570, 12, 0x060215A0, 0x060216C0, 0x3C, 0x060214FC, 132),
           S3=(0x06021558, 31, 0x06021650, 12, 0x06021680, 0x0602182C, 0x48, 0x06021674, 152),
           PD=(0x0602152C, 31, 0x06021624, 12, 0x06021654, 0x060217FC, 0x48, 0x06021644, 152))
X007_BASE = dict(S1=0x06056000, S2=0x06054800, S3=0x06054500, PD=0x06054500)
PARTY = dict(S2=0x0605D5D0, S3=0x0605D714)
PAIRS = dict(S3=0x0605D6D4, PD=0x0605D694)
MONSTER = dict(S1=(0x0605E49C, 154), S2=(0x0605D510, 192))
W1 = '1ST\'s sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2)'
W7 = 'X007\'s unit music (x007_unit_sound)'


def off(addr): return addr - B1ST


class Groups(ArrayTable):
    name = 'music_groups'
    doc = 'the music groups: the SEQ file each loads into SEQ bank 3 and its tone index'
    id_col = Col('group', 'u', 1, desc='the group (0 the resident songs of SEQ bank 2)')

    def layout(self, d):
        return Layout(8, [Field(Col('seq_file', 'x', 4, desc='the SEQ file\'s GFS id (0 in group 0)', where=W1, width=4), 0),
                          Field(Col('tone', 'u', 4, desc='the tone index (music_tones; 99 none: no tone bank 2)',
                                    where=W1), 4)]).check()

    def where(self, d):
        s = SND.get(d.tag)
        return ([(FIRST, off(s[0]))], s[1]) if s else None


class Tones(ArrayTable):
    name = 'music_tones'
    doc = 'the tone banks a group loads into tone bank 2, by tone index'
    id_col = Col('tone', 'u', 1, desc='the tone index (music_groups.tone)')

    def layout(self, d):
        return Layout(4, [Field(Col('ton_file', 'x', 4, desc='the TON file\'s GFS id', where=W1, width=4), 0)]).check()

    def where(self, d):
        s = SND.get(d.tag)
        return ([(FIRST, off(s[2]))], s[3]) if s else None


class Ids(Table):
    """the id map as rows {group, id, song} in the map's order; a run of rows with one group is a block"""
    name = 'music_ids'
    doc = 'the music ids: which group and which song of its SEQ bank each id plays (searched in this order)'
    COLS = [Col('group', 'u', 2, desc='the group (music_groups); consecutive rows of one group form a block', where=W1),
            Col('id', 'x', 2, desc='the music id (the scene table\'s music column, the scripts\' calls)', where=W1),
            Col('song', 'u', 2, desc='the song of the group\'s SEQ bank', where=W1)]

    def columns(self, tag=None): return self.COLS

    def available(self, d): return d.tag in SND

    def place(self, d):
        s = SND[d.tag]
        return off(s[4]), off(s[5]) - off(s[4])

    def read(self, d):
        o, room = self.place(d)
        x = d.read(FIRST)
        s16 = lambda p: struct.unpack_from('>h', x, p)[0]
        rows, p = [], o
        while True:
            g = s16(p); p += 2
            if g == -1: break
            while True:
                i = s16(p); p += 2
                if i == -1: break
                rows.append(dict(group=str(g), id=f'0x{i:02X}', song=str(s16(p)))); p += 2
        return rows

    def write(self, d, rows):
        o, room = self.place(d)
        out, last = bytearray(), None
        for r in rows:
            g, i, s = (number(r[c]) for c in ('group', 'id', 'song'))
            for name, v in (('group', g), ('id', i), ('song', s)):
                if v is None or not 0 <= v <= 0x7FFF: raise ValueError(f'music_ids: {name} {r.get(name)!r}')
            if g != last:
                if last is not None: out += b'\xFF\xFF'
                out += struct.pack('>h', g); last = g
            out += struct.pack('>hh', i, s)
        if last is not None: out += b'\xFF\xFF'
        out += b'\xFF\xFF'
        if len(out) > room: raise ValueError(f'music_ids: {len(out)} bytes, the disc has room for {room}')
        out += bytes(room - len(out))
        return [Patch(FIRST, o, bytes(out))]


class Volumes(ArrayTable):
    name = 'music_volumes'
    doc = 'the level each music id plays at'
    id_col = Col('id', 'x', 1, desc='the music id')

    def layout(self, d):
        return Layout(1, [Field(Col('volume', 'u', 1, desc='the level (the pump sets it as the song starts)', where=W1), 0)]).check()

    def where(self, d):
        s = SND.get(d.tag)
        return ([(FIRST, off(s[5]))], s[6]) if s else None


class Effects(ArrayTable):
    name = 'effect_slots'
    doc = 'a byte per sound effect id (0x200 + n), read where the pump starts an effect'
    id_col = Col('id', 'x', 2, desc='the sound effect id (0x200 the first)', width=3)

    def layout(self, d):
        return Layout(1, [Field(Col('slot', 'u', 1, desc='the effect\'s byte (1ST 0x06012A34: the slot)', where=W1), 0)]).check()

    def where(self, d):
        s = SND.get(d.tag)
        return ([(FIRST, off(s[7] + 0x200))], s[8]) if s else None

    def read(self, d):
        rows = super().read(d)
        for r in rows: r['id'] = f'0x{number(r["id"]) + 0x200:03X}'
        return rows

    def pack(self, d, rows):
        return super().pack(d, [dict(r, id=str(number(r['id']) - 0x200)) for r in rows])


class Party(ArrayTable):
    name = 'battle_music_party'
    doc = 'the music a force member\'s turn plays: force nibble x 3 + class tier'
    id_col = Col('entry', 'u', 1, desc='force nibble (0-3) x 3 + class tier (0-2)')

    def layout(self, d):
        return Layout(1, [Field(Col('music', 'x', 1, desc='the music id', where=W7), 0)]).check()

    def where(self, d):
        a = PARTY.get(d.tag)
        return ([('X007.BIN', a - X007_BASE[d.tag])], 12) if a else None


class Pairs(Table):
    name = 'battle_music_pairs'
    doc = 'the music a monster\'s turn plays, for the monsters listed (others: 5)'
    COLS = [Col('monster', 'x', 1, desc='the monster id (unit +0x78)', where=W7),
            Col('music', 'x', 1, desc='the music id', where=W7)]

    def columns(self, tag=None): return self.COLS

    def available(self, d): return d.tag in PAIRS

    def read(self, d):
        x = d.read('X007.BIN')
        p, rows = PAIRS[d.tag] - X007_BASE[d.tag], []
        while x[p] != 0xFF:
            rows.append(dict(monster=f'0x{x[p]:02X}', music=f'0x{x[p + 1]:02X}')); p += 2
        return rows

    def write(self, d, rows):
        x = d.read('X007.BIN')
        o = PAIRS[d.tag] - X007_BASE[d.tag]
        n = len(self.read(d))
        out = bytearray()
        for r in rows:
            m, s = number(r['monster']), number(r['music'])
            if m is None or s is None or not 0 <= m < 0xFF or not 0 <= s <= 0xFF:
                raise ValueError(f'battle_music_pairs: monster {r.get("monster")!r} music {r.get("music")!r}')
            out += bytes([m, s])
        if len(rows) > n: raise ValueError(f'battle_music_pairs: {len(rows)} pairs, the disc has room for {n}')
        end = x[o + 2 * n:o + 2 * n + 2]                              # the 0xFF and the byte after it
        out += end + bytes(2 * (n - len(rows)))                        # a shorter list: zeros after its end
        return [Patch('X007.BIN', o, bytes(out))]


class Monsters(ArrayTable):
    name = 'battle_music_monsters'
    doc = 'the music a monster\'s turn plays, by monster id'
    id_col = Col('monster', 'x', 1, desc='the monster id')

    def layout(self, d):
        return Layout(1, [Field(Col('music', 'x', 1, desc='the music id', where=W7), 0)]).check()

    def where(self, d):
        m = MONSTER.get(d.tag)
        return ([('X007.BIN', m[0] - X007_BASE[d.tag])], m[1]) if m else None


TABLES = [Groups(), Tones(), Ids(), Volumes(), Effects(), Party(), Pairs(), Monsters()]
NATURAL = dict(music_groups=('group',), music_tones=('tone',), music_ids=('group', 'id'), music_volumes=('id',),
               effect_slots=('id',), battle_music_party=('entry',), battle_music_pairs=('monster',),
               battle_music_monsters=('monster',))

for _t in TABLES:
    _t.key = NATURAL[_t.name]
    type(_t).__doc__ = _t.doc


def merged(m):
    import scenefiles as sf
    return sf.stacked(m, TABLES, NATURAL)


if __name__ == '__main__':
    from common import disc, round_trip
    for tag in (sys.argv[1:] or TAGS):
        d = disc(tag)
        for t in TABLES:
            if not t.available(d): print(tag, t.name, 'not on this disc'); continue
            rows = t.read(d)
            ok, msg = round_trip(t, d, rows)
            print(tag, t.name, len(rows), 'OK' if ok else 'FAILS', msg)
