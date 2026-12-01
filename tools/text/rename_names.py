"""Rename characters (1 Dec 2026; the builder item "Rename characters", Core > Framework): the names a build gives the characters.

Where a character's name lives (docs/ENGINE_NOTES.md, "Where a character's name lives"):
  * the text bank loaded when a new game starts (S3's X5DREAM, Gabriel's room; the Definitive's one room for every campaign) holds
    each character's name as string 0x13A + c, c = 0-59, a string of one-byte font codes ended by 0;
  * X033's new-game routine (0x0607807C) copies string 0x13A + c into the character's record (+0x00, 14 bytes, +0x0E = 0), for
    all 60; the three heroes (0 Synbios, 20 Medion, 7 Julian) are then offered in the name entry (X032 0x0608974C) with that name;
  * dialogue (message code 0x10-0x12), the menus, status pages and shops print the record's name; the save keeps the record.
So a rename is a change of those strings in the one bank; no dialogue line is edited (the ported and translated banks name the
force only through the codes; the few lines that spell a name out are listed by `tools/text/rename_names.py literals`).

    python -I tools/text/rename_names.py info [DISC.cue|.bin]      the limits and the names of a disc's X5DREAM
    python -I tools/text/rename_names.py literals [DISC]           lines of the disc's banks that spell a character's name out
    python -I tools/text/rename_names.py apply NAMES.json IN OUT   a bank with the names written (NAMES: {"names": {"0": "Nick"}})

A build takes its names from the file named by SF3_RENAMES (the builder writes it: {"names": {"id": "text"}}): the text form is
what the player typed; `to_codes` checks it against the font of the bank it is written into, so an image can't carry a name the
font can't draw. A name equal to the current one is dropped, and with none left nothing is touched (an unchanged build is
byte-identical to one without the item).
"""
import os, sys, re, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'disc')]
import x5lib                                    # noqa: E402

NAME_BASE = 0x13A                # string 0x13A + c of S3's X5DREAM (S3's numbering: also the port's banks and the PD's)
BANK = 'X5DREAM.BIN'
CHARACTERS = 60                  # ids 0-59 are named by the bank; 60 and up are monsters or the extended roster (not here)
RECORD_MAX = 14                  # X033 copies 14 bytes into the record; x003_expand copies 15 (the 15th is the end byte)
HEROES = (0, 20, 7)              # the name entry (X032 export 1) offers these three at a new game
ENTRY_TYPED = 6                  # characters the name entry lets the player type (X032 0x06089414: ENTRY_NAME[13] <= 5)
MARKS = (0xDE, 0xDF)             # dakuten / handakuten: they sit over the character before and have no advance of their own
ENV = 'SF3_RENAMES'


class Bad(ValueError):
    """a name that can't be used: .key is the wording key (msg.rename.*), .params its values"""
    def __init__(self, key, **params):
        super().__init__(key)
        self.key, self.params = key, params


def widths(font_base):
    """{code: advance in pixels} of the glyphs the base font draws (0x20-0xFF); a code with no pixels is left out (space: its width)"""
    out = {}
    for k in range(x5lib.BASE_GLYPHS):
        g = font_base[k * x5lib.BASE_GLYPH_SIZE:(k + 1) * x5lib.BASE_GLYPH_SIZE]
        if len(g) < x5lib.BASE_GLYPH_SIZE: break
        c, w = 0x20 + k, struct.unpack('>H', g[:2])[0]
        if c == 0x20 or any(g[2:]): out[c] = w
    return out


def show(codes):
    """a name's codes as the text the page shows and takes back: ASCII as it is, 0xA1-0xDF as half-width katakana (the marks
    0xDE, 0xDF as U+FF9E, U+FF9F), any other code as {XX}"""
    out = []
    for c in codes:
        if c == 0: break
        if 0x20 <= c <= 0x7E and c not in (0x7B, 0x7D): out.append(chr(c))
        elif 0xA1 <= c <= 0xDF: out.append(chr(0xFF61 + c - 0xA1))
        else: out.append('{%02X}' % c)
    return ''.join(out)


def parse(text):
    """the codes of a typed name (the inverse of show): ASCII, half-width katakana, {XX} for a code the font has"""
    out, i = [], 0
    while i < len(text):
        ch = text[i]
        m = re.match(r'\{([0-9A-Fa-f]{2})\}', text[i:])
        if m: out.append(int(m.group(1), 16)); i += m.end(); continue
        o = ord(ch)
        if 0x20 <= o <= 0x7E and ch not in '{}': out.append(o)
        elif 0xFF61 <= o <= 0xFF9F: out.append(0xA1 + o - 0xFF61)
        else: raise Bad('msg.rename.cannot_type', char=ch)
        i += 1
    return out


class Info:
    """the limits of one text bank (its font and its 60 names)"""
    def __init__(self, data, name=BANK):
        self.x5 = x5lib.X5(data, name)
        if len(self.x5.strings) <= NAME_BASE + CHARACTERS: raise ValueError(f'{name}: no name table at string {NAME_BASE:#x}')
        self.w = widths(self.x5.font_base)
        self.names = {c: self._codes(c) for c in range(CHARACTERS)}
        self.px = {c: self.width(v) for c, v in self.names.items()}
        self.max_px = max(self.px.values())                  # the widest name the game's own windows already hold
        self.max_chars = max(len(v) for v in self.names.values())

    def _codes(self, c):
        s = self.x5.strings[NAME_BASE + c]
        return list(s[:s.index(0)] if 0 in s else s)

    def width(self, codes):
        return sum(self.w.get(c, 0) for c in codes if c not in MARKS)

    def typeable(self):
        """the characters a player may type: ASCII 0x21-0x7E except braces, and the font's half-width katakana (and a space inside a name)"""
        out = {}
        for c in sorted(self.w):
            if c == 0x20 or (0x21 <= c <= 0x7E and c not in (0x7B, 0x7D)) or 0xA1 <= c <= 0xDF:
                out[show([c])] = self.w[c]
        return out

    def to_codes(self, text, c=None):
        """the codes of the name TEXT for character c (the hero rules when c is a hero) or Bad"""
        text = text.strip(' ')
        if not text: raise Bad('msg.rename.empty')
        codes = parse(text)
        for k in codes:
            if k < 0x20 or k > 0xFF or k not in self.w: raise Bad('msg.rename.no_glyph', char=show([k]))
        if codes[0] in MARKS: raise Bad('msg.rename.mark_first')
        n = len([k for k in codes if k not in MARKS])
        if len(codes) > RECORD_MAX: raise Bad('msg.rename.too_long', chars=len(codes), max=RECORD_MAX)
        px = self.width(codes)
        if px > self.max_px: raise Bad('msg.rename.too_wide', px=px, max=self.max_px, chars=n)
        return codes

    def public(self):
        """what the page needs: the limits, the characters and their widths, the current names (the page's live check)"""
        return {'record_max': RECORD_MAX, 'entry_typed': ENTRY_TYPED, 'heroes': list(HEROES), 'max_px': self.max_px,
                'widest': [show(self.names[c]) for c in sorted(self.px, key=lambda k: (-self.px[k], k))[:3]],
                'widths': self.typeable(), 'codes': {'%02X' % c: w for c, w in sorted(self.w.items()) if c >= 0x20},
                'current': {c: show(v) for c, v in self.names.items()},
                'current_px': self.px}


def check_all(names, info):
    """{id: codes} for the names TEXT {id: text} (ids as int or str), unchanged ones left out; Bad names -> {id: Bad}"""
    ok, bad = {}, {}
    for k, text in (names or {}).items():
        c = int(k)
        try:
            if not 0 <= c < CHARACTERS: raise Bad('msg.rename.no_such_character', id=c)
            codes = info.to_codes(text, c)
            if codes != info.names[c]: ok[c] = codes
        except Bad as e:
            bad[c] = e
    return ok, bad


def apply(data, names, limit=None, name=BANK):
    """the bank DATA with the names ({id: text}) written -> (new bytes, [report lines]). Unchanged names: nothing is touched and
    the bytes come back as they are. LIMIT: the bank's largest size (bytes; None: only the 64 KB area), laid out tight when longer"""
    info = Info(data, name)
    ok, bad = check_all(names, info)
    if bad:
        sys.exit('rename: ' + '; '.join(f'character {c}: {e.key} {e.params}' for c, e in sorted(bad.items())))
    if not ok: return bytes(data), []
    x = info.x5
    strings = [list(s) for s in x.strings]
    for c, codes in ok.items(): strings[NAME_BASE + c] = codes + [0]
    out = x5lib.encode(strings, x.font_base, x.font_kanji)
    strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
    y = x5lib.X5(out, name)
    if [strip(s) for s in y.strings] != [strip(s) for s in strings]:
        sys.exit(f'rename: {name} with the names does not decode as written')
    a = lambda t: t.encode('ascii', 'backslashreplace').decode()          # (the build's console may be cp1252: katakana names are written as \uXXXX)
    line = ', '.join(f'{c} "{a(show(info.names[c]))}" -> "{a(show(v))}"' for c, v in sorted(ok.items()))
    rep = [f'rename: {len(ok)} names in {name} ({line}): {len(data)} -> {len(out)} bytes']
    if limit is not None and x5lib.RAM + len(out) > limit:
        out, kept = x5lib.compact(out, name)
        rep.append(f'  laid out tight (x5lib.compact: {kept} of 256 context entries) -> {len(out)} bytes')
    if len(out) > x5lib.X5_RAM_LIMIT:
        sys.exit(f'rename: {name} is {len(out)} bytes with the names, past the X5 area ({x5lib.X5_RAM_LIMIT})')
    if limit is not None and x5lib.RAM + len(out) > limit:
        sys.exit(f'rename: {name} is {len(out)} bytes with the names, past the directory table\'s place (0x{limit:X})')
    return out, rep


def env_names():
    """the build's names ({id: text}) from the file SF3_RENAMES names (the builder wrote it), else {}"""
    p = os.environ.get(ENV)
    if not p: return {}
    return {int(k): v for k, v in json.load(open(p, encoding='utf-8')).get('names', {}).items()}


def _x5dream(path):
    iso, ents = x5lib.disc_files(x5lib.track1(path))
    e = next(e for e in ents if e['name'].split(';')[0].upper() == BANK)
    return iso.read(e['lba'], e['size'])


def literals(data_by_name, names):
    """[(bank, string id, text)] of the strings (the dialogue, from 0x850 on) that spell one of the 60 names out in words, the
    names of 4 letters or more as whole words: what a rename leaves as written ("the Julian army")"""
    pats = [(c, re.compile(r'(?<![A-Za-z])' + re.escape(n) + r'(?![A-Za-z])')) for c, n in names.items() if len(n) >= 4]
    out = []
    for name, d in data_by_name.items():
        try: b = x5lib.X5(d, name)
        except Exception: continue
        for k, s in enumerate(b.strings):
            if k < 0x850: continue                  # the tables (names, items, spells, places, monsters): dialogue starts at 0x850
            t = x5lib.codes_to_text(s)
            if any(p.search(t) for _c, p in pats): out.append((name, k, t[:120]))
    return out


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('what', choices=('info', 'literals', 'apply'))
    ap.add_argument('args', nargs='*')
    a = ap.parse_args()
    if a.what == 'apply':
        spec, src, dst = a.args
        names = json.load(open(spec, encoding='utf-8')).get('names', {})
        new, rep = apply(open(src, 'rb').read(), names)
        open(dst, 'wb').write(new)
        print('\n'.join(rep) or 'no change')
        return
    disc = a.args[0] if a.args else x5lib.DISCS['S3']
    if a.what == 'info':
        i = Info(_x5dream(disc))
        p = i.public()
        print(f'record {p["record_max"]} characters, name entry {p["entry_typed"]}, window width {p["max_px"]} px (widest: {", ".join(p["widest"])})')
        print('characters:', ''.join(p['widths']))
        for c in range(CHARACTERS): print(c, p['current'][c], p['current_px'][c])
    else:
        iso, ents = x5lib.disc_files(x5lib.track1(disc))
        banks = {e['name'].split(';')[0]: iso.read(e['lba'], e['size']) for e in ents if e['name'].split(';')[0].startswith('X5')}
        names = {c: show(v) for c, v in Info(banks[BANK]).names.items()}
        for b, k, t in literals(banks, names): print(b, hex(k), t)


if __name__ == '__main__':
    main()
