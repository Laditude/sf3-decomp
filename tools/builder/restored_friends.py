"""Restored Friendships (switch RESTORED_FRIENDSHIPS, 2 Dec 2026): the friendship types the original game never gave anyone, and the
two extra support columns per character. The data are the user's own tables, edited here:

    data/restored_friendships/types.csv        type (15-24), name (a placeholder, free text), kind (what the engine does: fixed per
                                                type), level1..level4 (the bonus at friendship levels 1-4; level 0 is 0)
    data/restored_friendships/characters.csv   id (0-59), restored_support1, restored_support2 (a type, blank: none), note

The engine reads the values from decomp/include/restored_friends.h (comparisons only: the hybrid linker has no data sections), and a
character's two support types from X013's table 0x06087278 (2 signed bytes a character): a restored column that is set takes the
place of the original's in its slot, the originals stay where the column is blank (X013 DATA_AT, decomp/s3/x013.c). The originals are
game data, read from the player's Scenario 3 disc at build time (restored_types_gen.h, never committed); no restored column set: no table.

    python -I tools/builder/restored_friends.py [--check] [--types-from X013.BIN]      the header from the CSVs; --types-from also writes
                                                                                        decomp/include/restored_types_gen.h (developers)
    restored_friends.values_header(types) / merged_types(original, chars)               (the builder: recipes.with_restored_friends)
Set RESTORED_FRIENDS_DATA to a folder to read the two CSVs from there (a test's own assignments: synthetic)."""
import os, sys, csv, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
DATA = os.path.join(REPO, 'data', 'restored_friendships')
INC = os.path.join(REPO, 'decomp', 'include')
OUT_VALUES, OUT_TYPES = os.path.join(INC, 'restored_friends.h'), os.path.join(INC, 'restored_types_gen.h')
GEN_VALUES, GEN_TYPES = 'restored_friends_gen.h', 'restored_types_gen.h'
BASE, TYPES_AT, N_CHARS = 0x06080000, 0x06087278, 60
GUARD_NAME = 'Guard'                            # type 13's line on the tab when its pair has a restored type (a pair of Guard alone shows the game's own text, 0x197)
NAME_MAX = 16                                   # a type's name on the friendship tab: 4 words of the code (rf_name_word)
# what the engine does with each type (decomp/s3/x013.c): fixed by the id, only names and values are the user's
KINDS = {15: 'regen_hp', 16: 'regen_mp', 17: 'resist_fire', 18: 'resist_ice', 19: 'resist_spark', 20: 'resist_wind', 21: 'resist_light',
         22: 'resist_dark', 23: 'resist_group_a', 24: 'resist_group_b'}


def data_dir(): return os.environ.get('RESTORED_FRIENDS_DATA') or DATA


def read_types(folder=None):
    out = {}
    with open(os.path.join(folder or data_dir(), 'types.csv'), encoding='utf-8', newline='') as f:
        for r in csv.DictReader(f):
            t = int(r['type'], 0)
            if KINDS.get(t) != r['kind']: raise ValueError(f'types.csv: type {t} is {KINDS.get(t)!r} in the engine, not {r["kind"]!r}')
            lv = [int(r[f'level{k}'], 0) for k in (1, 2, 3, 4)]
            if any(not -128 <= v <= 127 for v in lv): raise ValueError(f'types.csv: type {t} levels {lv} (signed bytes)')
            if t in out: raise ValueError(f'types.csv: type {t} twice')
            nm = r['name'].strip()
            if not nm.isascii() or not nm.isprintable() or not 1 <= len(nm) <= NAME_MAX:
                raise ValueError(f'types.csv: type {t} name {nm!r} (1-{NAME_MAX} plain ASCII characters: the friendship tab draws it as text)')
            out[t] = dict(name=nm, levels=lv)
    if sorted(out) != sorted(KINDS): raise ValueError(f'types.csv: types {sorted(out)}, the engine has {sorted(KINDS)}')
    return out


def read_chars(folder=None):
    """{id: (support1 or 0, support2 or 0)} for the characters with a restored column set"""
    out = {}
    with open(os.path.join(folder or data_dir(), 'characters.csv'), encoding='utf-8', newline='') as f:
        for r in csv.DictReader(f):
            if not (r.get('id') or '').strip(): continue
            c = int(r['id'], 0)
            if not 0 <= c < N_CHARS: raise ValueError(f'characters.csv: id {c} (0-{N_CHARS - 1})')
            s = tuple(int(r[k], 0) if (r.get(k) or '').strip() else 0 for k in ('restored_support1', 'restored_support2'))
            if any(not (0 <= v <= 24) for v in s): raise ValueError(f'characters.csv: id {c} supports {s} (0-24)')
            if c in out: raise ValueError(f'characters.csv: id {c} twice')
            if any(s): out[c] = s
    return out


def _name_words(name):
    b = name.encode('ascii').ljust(NAME_MAX, bytes(1))
    return [int.from_bytes(b[i:i + 4], 'big') for i in range(0, NAME_MAX, 4)]


def _packed(levels): return sum((v & 0xFF) << (8 * i) for i, v in enumerate(levels))


def values_header(types):
    """decomp/include/restored_friends.h: rf_levels(type), the four levels packed (level 1 in the low byte), by comparisons"""
    runs = []                                       # consecutive types with the same levels share one test
    for t in sorted(types):
        w = _packed(types[t]['levels'])
        if runs and runs[-1][2] == w and runs[-1][1] == t - 1: runs[-1][1] = t
        else: runs.append([t, t, w])
    L = ['/* restored_friends.h: generated by tools/builder/restored_friends.py from data/restored_friendships/types.csv; edit the CSV, not this file.',
         ' * OPT_RESTORED_FRIENDSHIPS (X013): the bonus of the friendship types 15-24 at levels 1-4 (4 signed bytes, level 1 lowest). Comparisons',
         ' * only: the hybrid linker has no data sections. */', '#ifndef RESTORED_FRIENDS_H', '#define RESTORED_FRIENDS_H', '',
         '#include "sf3.h"', '', 'static inline __attribute__((always_inline)) u32 rf_levels(s32 t)', '{']
    for lo, hi, w in runs:
        names = ', '.join(types[t]['name'] for t in range(lo, hi + 1))
        cond = f't == {lo}' if lo == hi else f't >= {lo} && t <= {hi}'
        L.append(f'    if ({cond}) return {w:#010x}u;   /* {names} */')
    L += ['    return 0;', '}', '']
    L += ['/* a type\'s name (types.csv, up to 16 ASCII characters) as the friendship tab draws it: the nonzero words of its text (the first character',
          ' * in the top byte) stored into nm[0..3], which the caller has cleared; nothing for a type above 24. Stores, not a table: no data sections */',
          'static inline __attribute__((always_inline)) void rf_name(s32 t, u32 *nm)', '{']
    for t in sorted(types):
        w = _name_words(types[t]['name'])
        body = ' '.join(f'nm[{k}] = {v:#010x}u;' for k, v in enumerate(w) if v)
        L.append(f'    if (t == {t}) {{ {body} return; }}   /* {types[t]["name"]} */')
    w = _name_words(GUARD_NAME)                  # type 13 (Guard, an original type: its value row is the game's own) in a pair with a restored type
    L.append('    if (t == 13) { ' + ' '.join(f'nm[{k}] = {v:#010x}u;' for k, v in enumerate(w) if v) + f' return; }}   /* {GUARD_NAME} */')
    L += ['}', '', '#endif', '']
    return '\n'.join(L)


ROGAN_ID, ROGAN_TYPE = 41, 1            # ROGAN_JOINS: Rogan's first support byte is Attack (x013.c x013_rogan_support, the owner 9 Dec 2026)


def merged_types(original, chars, switches=()):
    """X013's 120 bytes (2 a character): a restored column that is set takes its slot, else the original's; None when no restored column is set.
    `switches` are the build's: with ROGAN_JOINS, Rogan's first byte is Attack (1) unless a restored column sets it (x013.c's own byte is
    left out of the build when this table is in it; review rev3 P11)"""
    if not chars: return None
    if len(original) < 2 * N_CHARS: raise ValueError('the original support types: 120 bytes')
    out = bytearray(original[:2 * N_CHARS])
    if 'ROGAN_JOINS' in switches: out[2 * ROGAN_ID] = ROGAN_TYPE
    for c, s in chars.items():
        for k in (0, 1):
            if s[k]: out[2 * c + k] = s[k]
    return bytes(out)


def types_header(data):
    L = ['/* generated by tools/builder/restored_friends.py: X013\'s support types (0x06087278) with the restored columns in place of the originals\' */']
    for i in range(0, len(data), 16): L.append(', '.join(str(b) for b in data[i:i + 16]) + ',')
    return '\n'.join(L) + '\n'


def original_types(x013):
    at = TYPES_AT - BASE
    if len(x013) < at + 2 * N_CHARS: raise ValueError('X013: no room for the support types')
    return bytes(x013[at:at + 2 * N_CHARS])


def write(path, text):
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='\n') as f: f.write(text)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--check', action='store_true', help='exit 1 when restored_friends.h differs from what would be written')
    ap.add_argument('--types-from', metavar='X013.BIN', help='also write restored_types_gen.h from this Scenario 3 X013 module')
    a = ap.parse_args()
    types, chars = read_types(), read_chars()
    text = values_header(types)
    if a.check:
        cur = open(OUT_VALUES, encoding='utf-8', newline='').read() if os.path.exists(OUT_VALUES) else None
        sys.exit(0 if cur == text else 1)
    write(OUT_VALUES, text)
    print(f'wrote {OUT_VALUES} ({len(types)} types)')
    if a.types_from:
        m = merged_types(original_types(open(a.types_from, 'rb').read()), chars)
        if m is None:
            if os.path.exists(OUT_TYPES): os.remove(OUT_TYPES)
            print('no character has a restored column: no types file')
        else:
            write(OUT_TYPES, types_header(m)); print(f'wrote {OUT_TYPES} ({len(chars)} characters)')


if __name__ == '__main__':
    main()
