"""Sprite sets: cut one out of a sheet (.CHR battle and room sheets, ENEMYS.CHP / ENEMY.CHP sets) and put
sets together into a sheet, under any sprite id.

A sheet starts with its entries (0x18 bytes each, ended by id 0xFFFF): u16 sprite id, u16 w, u16 h, u8
directions, 7 bytes (no offsets; +0x0C looks like a 16.16 scale), u32 frame table, u32 animation table
(offsets from the sheet's start: X005's register turns them into pointers in place). An animation table
lists u32 script offsets (0 ends); a script is u16 (frame, time) pairs up to a command pair (first half
>= 0xF0: 0xF2 loop, 0xFE hold, 0xFF end); a frame table lists u32 frame offsets (0 ends); a frame is
tools/port/chpset.py's run-length picture. Scripts hold no offsets, so a set moves by rewriting its
tables. A set's sprite id is the id the engine looks it up by: a battle's units draw with 0xC8 + their
monster's sprite index (X007 0x06054E86), so a set taken from another sheet gets its new index's id.
"""
import struct
import chpset

rd16 = lambda d, o: struct.unpack_from('>H', d, o)[0]
rd32 = lambda d, o: struct.unpack_from('>I', d, o)[0]


def _script_end(s, o):
    while o + 4 <= len(s):
        c = rd16(s, o); o += 4
        if c >= 0xF0: return o
    raise ValueError('script runs off the sheet')


def cut(sheet, sprite_id=None):
    """the set for sprite_id (default: the sheet's first) as a stand-alone set: {'entry': 0x18 bytes (offsets
    cleared), 'scripts': [bytes], 'frames': [bytes], 'frame_of': frame table as indices}"""
    es = chpset.entries(sheet)
    e = es[0] if sprite_id is None else next((x for x in es if x['id'] == sprite_id), None)
    if e is None: raise KeyError(f'no sprite {sprite_id:#x} in the sheet')
    scripts = [sheet[o:_script_end(sheet, o)] for o in chpset.offsets(sheet, e['at_'])]
    fo = chpset.offsets(sheet, e['ft'])
    uniq = list(dict.fromkeys(fo))
    frames = []
    for f in uniq:
        _, n = chpset.decode(sheet, f)
        frames.append(bytes(sheet[f:f + n]))
    entry = bytearray(sheet[e['at']:e['at'] + 0x18]); struct.pack_into('>II', entry, 0x10, 0, 0)
    return {'entry': bytes(entry), 'scripts': scripts, 'frames': frames, 'frame_of': [uniq.index(f) for f in fo]}


def size(st):
    return 0x18 + sum(len(x) for x in st['scripts']) + 4 * (len(st['scripts']) + 1) + 4 * (len(st['frame_of']) + 1) \
        + sum(len(f) + (-len(f) % 4) for f in st['frames']) + 8


def compose(sets):
    """a sheet of [(sprite id, set)] in that order (the entries, then each set's scripts, tables, frames)"""
    n = len(sets)
    out = bytearray(0x18 * (n + 1))
    struct.pack_into('>H', out, 0x18 * n, 0xFFFF)
    for k, (sid, st) in enumerate(sets):
        sc_at = []
        for x in st['scripts']: sc_at.append(len(out)); out += x
        out += bytes(-len(out) % 4)
        at = len(out); out += b''.join(struct.pack('>I', o) for o in sc_at) + bytes(4)
        ft = len(out); out += bytes(4 * len(st['frame_of']) + 4)
        fr_at = []
        for f in st['frames']: fr_at.append(len(out)); out += f + bytes(-len(f) % 4)
        for i, j in enumerate(st['frame_of']): struct.pack_into('>I', out, ft + 4 * i, fr_at[j])
        e = bytearray(st['entry']); struct.pack_into('>H', e, 0, sid); struct.pack_into('>II', e, 0x10, ft, at)
        out[0x18 * k:0x18 * k + 0x18] = e
    out += bytes(-len(out) % 16)
    return bytes(out)


def same(a, b):
    """two sets show the same thing (scripts, frames by their pictures, the entry past its id)"""
    if a['entry'][2:0x10] != b['entry'][2:0x10] or a['scripts'] != b['scripts'] or len(a['frame_of']) != len(b['frame_of']):
        return False
    pa = [chpset.decode(f, 0)[0] for f in a['frames']]
    pb = [chpset.decode(f, 0)[0] for f in b['frames']]
    return all(pa[i] == pb[j] for i, j in zip(a['frame_of'], b['frame_of']))


def check(sheet, sets):
    """every set of a composed sheet reads back as it went in"""
    for sid, st in sets:
        if not same(cut(sheet, sid), st): raise SystemExit(f'composed sheet: set {sid:#x} differs')
