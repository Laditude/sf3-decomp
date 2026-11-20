"""Screenplay workbooks (12 Nov 2026): every scene of the four discs as rows a writer can read and edit in Excel, in
story order, with the machine columns the builder needs to re-stitch scenes. docs/SCREENPLAY.md has the schema.

    python tools/text/screenplay_sheet.py sample        Work/script/screenplay/sample_chrono_ch1.xlsx (the first chrono chapter)
    python tools/text/screenplay_sheet.py disc S2       Work/script/screenplay/S2_screenplay.xlsx (S1, S2, S3, PD)
    python tools/text/screenplay_sheet.py chrono        Work/script/screenplay/chrono_screenplay.xlsx
    python tools/text/screenplay_sheet.py system        Work/script/screenplay/system_text.xlsx
    python tools/text/screenplay_sheet.py all           all of the above
    (plain `python`: it needs openpyxl)

Where it reads from (all from the player's own translated discs and the decomp, nothing hand-typed):
  - the scene table and the scene files' tables: Work/data/<disc>/scenes.csv, warps, entries, actors, talk
    (tools/data/scenefiles.py);
  - each scene file's code: its whole C as the scene build compiles it (Work/decomp_build/<disc>/scenes/src/<X1>.c:
    the file's own functions and the library copies, each at its ORIG address), read statement by statement, so
    branches become condition rows with indented blocks; calls into the file's own functions are read in place (as
    tools/text/dialogue_sheet.py's walk() does), so a helper that says the current message gets each caller's;
  - the text: each scene's X5 bank from the disc (readable(): name codes as {Name}, codes kept as tokens);
  - S1, S2, PD: their scene C is the code of the port's files (the original logic retargeted to S3's engine);
    Bridge maps its addresses, message ids and renumbered ids back to the disc's own and checks every line's text.
A call the reader has no wording for is still a row: the engine call's name and arguments, its function's address.
The text in the workbooks is the player's own (a working view in Work only); the machine columns name the bank and
message id, so the builder can ship only the lines the user wrote or changed.
"""
import os, re, sys, csv, json, struct, bisect, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for d_ in ('tools/editor', 'tools/scenes', 'tools/text', 'tools/disc', 'emu'):
    sys.path.insert(0, os.path.join(ROOT, d_))
import x5lib                                                          # noqa: E402
from iso import Iso                                                   # noqa: E402
from paths import WORK                                                # noqa: E402

OUT_DIR = os.path.join(WORK, 'script', 'screenplay')
SRC_DIR = os.path.join(WORK, 'decomp_build', '{tag}', 'scenes', 'src')
TAGS = ('S1', 'S2', 'S3', 'PD')
BANKNO = {'S3': 0, 'S1': 1, 'S2': 2, 'PD': 3}                         # server.py's bank numbers (NPC names)
SCENARIO = {'S1': 'Scenario 1', 'S2': 'Scenario 2', 'S3': 'Scenario 3', 'PD': 'Premium Disc'}
LEADER = {'S1': 'Synbios', 'S2': 'Medion', 'S3': 'Julian', 'PD': 'Leader'}
BASE = {'S1': 0x0605F000, 'S2': 0x0605E000, 'S3': 0x0605E000, 'PD': 0x0605E000}
# text bank tables (docs/TEXT_BANKS.md): character names, places (+ scene-table row; S3 the scene's own bank, the
# others their first bank), monster names, item names
NAMES_AT = {'S1': 0x137, 'S2': 0x13A, 'S3': 0x13A, 'PD': 0x13A}
PLACES_AT = {'S1': 0x593, 'S2': 0x1E5, 'S3': 0x20A, 'PD': 0x20B}
import importlib.util as _ilu                                         # noqa: E402
_sp = _ilu.spec_from_file_location('place_fix', os.path.join(ROOT, 'tools', 'data', 'place_fix.py'))
PLACE_FIX = _ilu.module_from_spec(_sp); _sp.loader.exec_module(PLACE_FIX); PLACE_FIX = PLACE_FIX.PLACE_FIX
MONSTERS_AT = {'S1': 0x44A, 'S2': 0x5FB, 'S3': 0x648, 'PD': 0x539}
ITEMS_AT = {'S1': 0x34A, 'S2': 0x4FB, 'S3': 0x51C, 'PD': 0x40D}
NOTE_NO_C = "(this scene file's code is not read: the decomp has no C for it (the port did not carry it: a bank with its own layout); the scene's lines follow in text-bank order)"
DSTART = {'S1': (0x831, 0x850), 'S2': (0x8CC, 0x8E6), 'S3': (0x966, 0x985), 'PD': (0x857, 0x78E)}  # TEXT_BANKS.md
CURMSG = {'S1': 0x06022144, 'S2': 0x06023984, 'S3': 0x06023B04, 'PD': 0x06023AD4}   # x5refs.CURMSG
START = {'S1': (0x26, 1), 'S2': (0x2E, 1), 'S3': (0x2B, 4), 'PD': None}   # X002 slot 10, a new game (ENGINE_NOTES)
# header slots: field start event; battle hooks (S1's battle header has no warp slot: each hook one lower)
FIELD_START = {'S1': 4}
BATTLE_HOOKS = {4: 'Battle init', 5: 'Battle start', 6: 'Before a unit\'s turn', 8: 'After every action',
                9: 'Victory', 10: 'Defeat', 11: 'Egress', 17: 'When reinforcements arrive', 26: 'Before deployment',
                27: 'After deployment'}           # 17: X007 calls it with x012_reinforce's count; non-zero: they walk in
GS, FS, MSG, FADE_FRAMES, CAMV = 0x0602A054, 0x0602A06C, 0x06023B04, 0x06023AF4, 0x0603CA80
STUBS = 0x06070000                                                    # X022 (field) / X012 (battle) export stubs
DIRS8 = ['N', 'NE', 'E', 'SE', 'S', 'SW', 'W', 'NW']
EMOTES = {0: '!', 1: 'sword', 2: 'shield', 3: 'flag', 4: 'heart', 5: '...', 6: 'idea', 7: '?', 8: 'sweat',
          9: 'anger', 10: 'angry', 11: 'blush'}
SAY = {'say', 'say_keep', 'say_face', 'say_face_keep', 'say_at', 'say_at_keep'}
COND_WORDS = {'flag', 'is', 'set', 'clear', 'and', 'or', 'not', 'arriving', 'by', 'entry', 'the', 'scene', 'Yes', 'No'}
# calls that are plumbing, not staging: no row (counted as omitted)
QUIET = {'slDivFX', 'slMulFX', 'sprite_get_entry', 'sprite_register_sheet', 'unit_obj_slot', 'unit_record',
         'request_refresh', 'promotion_tier', 'cutscene_begin', 'cutscene_end', 'load_char_sprites', 'load_wait', 'portrait_preload', 'face_prefetch',
         'face_load', 'scene_load_files', 'prefetch_exit', 'prefetch_mpd', 'camera_obj', 'actor_get', 'face_status',
         'debug_print', 'debug_print_hex', 'debug_print_dec', 'print_hex', 'debug_mark', 'sound_pump', 'load_flush',
         'file_load_wait', 'task_add', 'task_remove', 'task_off', 'task_on', 'tex_addr', 'vdp1_slot_alloc',
         'vdp1_slot_find_free', 'set_sys_byte', 'callbacks_reset', 'hook_reset', 'dsp_job_chain', 'dsp_job_new',
         'dsp_release', 'rand16', 'rand_n', 'cos', 'sin', 'isqrt', 'sqrtfx', 'mulfx_', 'divfx_', '__sdivsi3',
         'memcpy', 'memset', 'dma_copy', 'get_unit_record', 'unit_obj', 'item_data', 'spell_data', 'camrig_hold',
         'camrig_release', 'portraits_reset', 'force_nibble_get', 'flagbyte_get', 'force_list', 'scenario',
         'msg_args_clear', 'text_style_reset', 'invalidate_stream', 'rebuild_blocks', 'texts_free', 'decompress',
         'file_load', 'chapter_file_id', 'unit_has_held_triggers', 'jingle_wait'}
CKEY = {'if', 'else', 'while', 'for', 'do', 'switch', 'case', 'default', 'return', 'break', 'continue', 'goto',
        'sizeof', 'MEM8', 'MEM16', 'MEM32', 'MEMS8', 'MEMS16', 'MEMS32', 'FN', 'FN1ST', 'CALLF', 'ORIG', 'LIB',
        'LIBSYM', '__attribute__', 'CONCAT44', 'GH_CONCAT44', 'SUB41', 'SUB42', 'ZEXT14', 'SEXT14'}
TYPEW = re.compile(r'^(?:[su](?:8|16|32|64)|int|uint|short|ushort|char|uchar|long|ulong|void|bool|code|dword|word|'
                   r'byte|float|double|unsigned|signed|volatile|const|undefined\d*|gh_\w+|longlong|ulonglong|'
                   r'u_\w+|Obj|SceneList|\w+_t)$')

# ----------------------------------------------------------------------------------------------- the discs
def _csv(tag, name):
    p = os.path.join(WORK, 'data', tag, name + '.csv')
    return list(csv.DictReader(open(p, encoding='utf-8'))) if os.path.exists(p) else []


def _int(v, d=None):
    try: return int(str(v), 0)
    except (TypeError, ValueError): return d


def clean(text, names):
    """dialogue_sheet.clean (names in, layout codes out); kept here so this tool needs no editor server"""
    t = text
    t = re.sub(r'\{0011\}\{([0-9A-F]{4})\}', lambda m: names.get(int(m.group(1), 16) - 1, f'[character {int(m.group(1), 16) - 1}]'), t)
    t = t.replace('{0010}', '[leader]').replace('{0012}', '[unit]').replace('{0013}', '[class]')
    t = t.replace('{0014}', '[item]').replace('{0015}', '[spell]').replace('{0016}', '[number]')
    t = t.replace('{0017}', '[place]').replace('{0018}', '[special]').replace('{0019}', '[friendship]')
    t = re.sub(r'\{001C\}\{[0-9A-F]{4}\}\{[0-9A-F]{4}\}', '[number]', t)
    t = re.sub(r'\{(0008|0009|000A|000B|000C|000F)\}\{[0-9A-F]{4}\}', '', t)
    t = t.replace('{0003}\n', '\n').replace('{0003}', '\n').replace('{0001}', '\n\n')
    t = re.sub(r'\{[0-9A-F]{4}\}', '', t)
    t = re.sub(r'[ \t]+\n', '\n', t)
    return re.sub(r'\n{3,}', '\n\n', t).strip()


TEXT_MODE = 'codes'           # 'codes': {Name}, {Leader}, {item}... and format codes kept as tokens; 'plain': clean()


def readable(text, names):
    """the message for writing: a name code as {Name} (follows the builder's renames, keyed to the character id),
    the leader's as {Leader}, values braced ({item}, {number}...), format and layout codes as short tokens (their
    meaning is not documented: TEXT_BANKS.md "Control codes"), lines and pages as line breaks"""
    # read code by code, each control code with its parameter words (x5lib.CTRL_PARAMS), so a parameter is never
    # taken for a code of its own ({0008}{0010}: format 08 with 0x0010, not the leader's name)
    toks = re.findall(r'\{[0-9A-F]{4}\}\n?|[^{]+|\{', text)
    out, i = [], 0
    words = {0x12: 'unit', 0x13: 'class', 0x14: 'item', 0x15: 'spell', 0x16: 'number', 0x17: 'place', 0x18: 'special',
             0x19: 'friendship'}
    while i < len(toks):
        t = toks[i]; i += 1
        m = re.match(r'\{([0-9A-F]{4})\}', t)
        if not m: out.append(t); continue
        c = int(m.group(1), 16)
        n = x5lib.CTRL_PARAMS.get(c, 0)
        ps = [x[1:5] for x in toks[i:i + n] if re.match(r'\{[0-9A-F]{4}\}', x)]
        if len(ps) < n: ps = []
        i += len(ps)
        if c == 0x11 and ps: out.append('{' + names.get(int(ps[0], 16) - 1, f'character {int(ps[0], 16) - 1}') + '}')
        elif c == 0x10: out.append('{Leader}')
        elif c in words: out.append('{' + words[c] + '}')
        elif c == 0x1C and ps: out.append('{number ' + ':'.join(ps) + '}')
        elif n and ps: out.append(f'{{fmt {c:02X}:' + ':'.join(ps) + '}')
        elif c == 0x05: out.append('{pause}')
        elif c in (0x06, 0x07): out.append(f'{{lay {c:02X}}}')
        elif c == 0x03: out.append('\n')
        elif c == 0x01: out.append('\n\n')
        elif c in (0x00, 0x02, 0x1E): pass
        else: out.append(f'{{code {c:04X}}}')
    t = ''.join(out)
    t = re.sub(r'[ \t]+\n', '\n', t)
    return re.sub(r'\n{3,}', '\n\n', t).strip()


def literal_names(text, names):
    """character names written as letters (not codes) in a readable line"""
    plain = re.sub(r'\{[^{}]*\}', ' ', text or '')
    return ', '.join(sorted({n for n in names.values() if len(n) > 2 and re.search(r'\b' + re.escape(n) + r'\b', plain)}))


class Disc:
    """a disc's scenes, every file read from the player's own disc (port=True, the old reading of the port's output,
    is kept only as an option); S1/S2/PD's C is mapped to them by Bridge. The scene table's rows, places, entry
    points and exits come from the data tables."""
    def __init__(self, tag):
        self.tag = tag
        self.port = False                                 # every disc read from its own files (no port output)
        self.act_slot, self.start_slot = (2, 4) if tag == 'S1' else (3, 5)   # field header (scenefiles.FIELD_SLOTS)
        self.iso = Iso(x5lib.DISCS[tag])
        self.files = {f['name']: f for f in self.iso.walk()}
        self.cache = {}
        self.S = None
        if self.port:
            import server
            self.S = server.DISC; self.S.load()
        self.rows = _csv(tag, 'scenes')
        for r in self.rows:
            r['row'] = int(r['row']); r['battle'] = _int(r['battle'], 0); r['music'] = _int(r['music'], 0)
        self.byfile = collections.defaultdict(list)
        for r in self.rows: self.byfile[r['x1_name']].append(r['row'])
        self.warps = collections.defaultdict(list)       # from_scene row -> warps
        for w in _csv(tag, 'warps'):
            self.warps[_int(w['from_scene'])].append(w)
        self.entries = collections.defaultdict(list)     # file -> entry points
        for e in _csv(tag, 'entries'): self.entries[e['file']].append(e)
        self.talk = collections.defaultdict(list)        # file -> talk rows
        for t in _csv(tag, 'talk'): self.talk[t['file']].append(t)
        self.actors = collections.defaultdict(list)      # (file, list address) -> actor rows
        self.header_actors = {}
        for a in _csv(tag, 'actors'):
            self.actors[(a['file'], _int(a['list']))].append(a)
            if a['source'] == 'header': self.header_actors.setdefault(a['file'], _int(a['list']))
        first = sorted(n for n in self.files if n.startswith('X5') and n.endswith('.BIN'))
        self.place_bank = None
        if tag != 'S3':
            name, _, data = next(x5lib.iter_x5(tag))
            self.place_bank = x5lib.X5(data, name).strings
        self.npc = {}
        try:
            import server
            self.npc = dict(server.npc_names(0)) if tag == 'PD' else {}
            self.npc.update(server.npc_names(BANKNO[tag]))
        except Exception as e:                            # names are a convenience: sprite codes otherwise
            print(f'{tag}: NPC names not available ({type(e).__name__}: {e})', flush=True)
        self.bridge = None
        if tag != 'S3':
            try: self.bridge = Bridge(self)
            except (OSError, KeyError, ValueError) as e:  # no port output: the scenes are listed without code
                print(f'{tag}: the decomp C is not read (no port output to map it: {type(e).__name__}: {e})', flush=True)
        self.music = {}
        if tag == 'S3':
            for m in csv.DictReader(open(os.path.join(ROOT, 'docs', 'MUSIC_IDS.csv'), encoding='utf-8')):
                t = (m.get('your title') or '').strip() or (m.get('notes') or '').split(';')[0].strip()
                if t: self.music[_int(m['id'])] = t

    def read(self, name):
        if name not in self.cache:
            f = self.files.get(name)
            self.cache[name] = self.iso.read(f['lba'], f['size']) if f else None
        return self.cache[name]

    def x1(self, row):
        """the scene file's bytes (the port's for S1/S2/PD)"""
        if not self.port: return self.read(self.rows[row]['x1_name'])
        key = ('x1', row)
        if key not in self.cache:
            b = BANKNO[self.tag]
            self.cache[key] = self.S.file(self.S.row(row, b)['x1'], b)[1]
        return self.cache[key]

    def x5(self, row):
        """the row's text bank: message strings (the port's, in S3's layout, for S1/S2/PD)"""
        if self.port:
            b = BANKNO[self.tag]
            key = ('x5', self.S.row(row, b)['x5'])
            if key not in self.cache:
                name, d = self.S.file(key[1], b)
                self.cache[key] = x5lib.X5(d, name).strings if d else []
            return self.cache[key]
        name = self.rows[row]['x5_name']
        key = ('x5', name)
        if key not in self.cache:
            d = self.read(name)
            self.cache[key] = x5lib.X5(d, name).strings if d else []
        return self.cache[key]

    def names(self, row=None):
        """{character id: name}: the 60-name table (the same in every bank of a disc; S3's layout in the ports)"""
        key = ('names',)
        if key not in self.cache:
            if row is None: row = collections.Counter(r['x5_name'] for r in self.rows).most_common(1)[0][0]
            if isinstance(row, str): row = next(r['row'] for r in self.rows if r['x5_name'] == row)
            s = self.x5(row); out = {}
            at = 0x13A if self.port else NAMES_AT[self.tag]
            for i in range(60):
                k = at + i
                if k < len(s):
                    t = re.sub(r'\{[0-9A-F]{4}\}', '', x5lib.codes_to_text(s[k])).strip()
                    if t: out[i] = t
            self.cache[key] = out
        return self.cache[key]

    def text(self, row, msg):
        s = self.x5(row)
        if msg is None or not 0 <= msg < len(s): return None
        return (readable if TEXT_MODE == 'codes' else clean)(x5lib.codes_to_text(s[msg]), self.names())

    def encoded(self, row, msg):
        s = self.x5(row)
        return x5lib.codes_to_text(s[msg]) if msg is not None and 0 <= msg < len(s) else ''

    def table_at(self, kind):
        return {'monsters': 0x648, 'items': 0x51C}[kind] if self.port else {'monsters': MONSTERS_AT, 'items': ITEMS_AT}[kind][self.tag]

    def place(self, row):
        r = self.rows[row] if row is not None and 0 <= row < len(self.rows) else None
        if r is None: return f'scene {row}'
        key = ('place', row)
        if key in self.cache: return self.cache[key]
        fix = PLACE_FIX.get((self.tag, r.get('x1_name')))          # the user's names by the maps (20 Nov 2026)
        if fix:
            self.cache[key] = fix
            return fix
        s = self.place_bank if self.place_bank is not None else self.x5(row)
        i = PLACES_AT[self.tag] + row
        out = None
        if s and 0 <= i < len(s):
            t = clean(x5lib.codes_to_text(s[i]), {})
            if t and len(t) < 40 and '\n' not in t: out = t
        self.cache[key] = out or r.get('place') or f'scene {row}'
        return self.cache[key]

    def named(self, kind, i, row):
        s = self.x5(row); k = self.table_at(kind) + i
        if 0 <= k < len(s):
            t = clean(x5lib.codes_to_text(s[k]), {})
            if t and '\n' not in t: return t
        return None

    # the scene file's own tables (read from its bytes: the ports move them)
    def base(self, row):
        return 0x06060000 if self.rows[row]['x1_name'] == 'X1BTL99.BIN' else BASE[self.tag]

    def actor_list(self, row, addr):
        """[(code, cond, x, z, angle)] of the 24-byte actor records at addr (ended by code -1)"""
        d = self.x1(row) or b''; B = self.base(row); out = []
        if addr is None: return out
        a = addr - B
        while 0 <= a <= len(d) - 24 and len(out) < 64:
            code, cond, script, x, y, z, ang = struct.unpack_from('>hHIiiiH', d, a)
            if code == -1: break
            out.append((code, cond, x, z, ang)); a += 24
        return out

    def header_slot(self, row, k):
        d = self.x1(row) or b''
        if 12 * k + 4 > len(d): return None
        w = struct.unpack_from('>I', d, 12 * k)[0]
        return w if self.base(row) <= w < self.base(row) + len(d) else None

    def talk_list(self, row, addr):
        """[(key, cond, action)] of the 12-byte talk records at addr (ended by 0xFFFF0000)"""
        d = self.x1(row) or b''; B = self.base(row); out = []
        if addr is None: return out
        a = addr - B
        while 0 <= a <= len(d) - 12 and len(out) < 200:
            key, cond, _, act = struct.unpack_from('>IHHI', d, a)
            if key == 0xFFFF0000: break
            out.append((key, cond, act)); a += 12
        return out

    # S1/S2/PD: the decomp C's addresses and ids <-> this disc's own (Bridge)
    def cport(self, x1, a):
        """an address in the disc's own scene file -> the same place in the file the C is the code of"""
        return self.bridge.to_port(x1, a) if self.bridge is not None and a is not None else a

    def corig(self, x1, a):
        return self.bridge.to_orig(x1, a) if self.bridge is not None and a is not None else a


class Bridge:
    """S1, S2 and the PD: the decomp's scene C (Work/decomp_build/<disc>/scenes/src) is the code of the port's files
    (Work/decomp_build/<disc>/originals: tools/port/port_scenes.py's output, each original scene's logic retargeted
    mechanically to S3's engine). That code gives the scene's logic (order, directions, conditions, speakers, which
    message each call shows); everything shown comes from the disc itself. The port changed only these, which are
    mapped back here (the port's output is the bridge, never a source of text or tables):
      - addresses: S1's files are laid out again (tools/port/s1layout.py: S3's longer header, warps and stubs, then the
        body, moved by -0x1000 + the size difference); S2's and the PD's keep their addresses (a few words appended);
      - message ids: each bank's dialogue moved to S3's family start (0x966 field, 0x985 battle: id + shift), the
        shared-range ids the scenes use moved to S3's id of the same text or past the dialogue (the port's report.txt);
        every line is checked by comparing the port bank's text with the disc's (names resolved on both sides);
      - character ids (S2: Julian 0x1F -> 7, Gracia 0x28 -> 0x1F, port_scenes SOURCES charmap) and item ids
        (report.txt "items: ... remapped");
      - SF3X's code patches (CODE_PATCHES below): the disc's own code is read instead, with a Note row."""
    def __init__(self, D):
        self.D, self.tag = D, D.tag
        b = os.path.join(WORK, 'port', D.tag + 'bank')
        org = os.path.join(WORK, 'decomp_build', D.tag, 'originals')
        self.files = {k: v for k, v in json.load(open(os.path.join(org, 'index.json'), encoding='utf-8')).items()
                      if '_R' not in k}                    # X1<name>_R<row>: the port's per-row copies (data only)
        self.org = org
        self.delta, self.cache = {}, {}
        ids, self.banks, self.items, self.patches = {}, {}, {}, []
        self.transplants = {}                             # cartridge copy -> (module, the disc's engine address)
        for ln in open(os.path.join(b, 'report.txt'), encoding='utf-8'):
            m = re.match(r'file (\d+) (\S+) \d+', ln)
            if m: ids[int(m.group(1))] = m.group(2); continue
            m = re.match(r'(X5\w+\.BIN): (field|battle) bank, dialogue 0x([0-9A-F]+)\.\. shift ([+-]\d+); shared-range ids'
                         r' (.*?) \(\d+ appended\)', ln)
            if m:
                inv = {int(y, 16): int(x, 16) for x, y in re.findall(r'([0-9A-F]+)->([0-9A-F]+)', m.group(5))}
                self.banks[m.group(1)] = dict(kind=m.group(2), start=int(m.group(3), 16), shift=int(m.group(4)), inv=inv)
                continue
            m = re.match(r'items: \d+ \w+ ids remapped: (.*)', ln)
            if m:
                self.items = {int(y, 16): int(x, 16) for x, y in re.findall(r'(0x[0-9a-f]+)->(0x[0-9a-f]+)', m.group(1))}
                continue
            m = re.match(r'  (X1\w+\.BIN): ([0-9A-F]{8}) (.+)$', ln.rstrip('\n'))
            if m: self.patches.append((m.group(1), int(m.group(2), 16), m.group(3)))
            m = re.match(r'\w+ (X\d{3}) ([0-9A-F]{8}) -> ([0-9A-F]{8}) \(\d+ bytes\)', ln)
            if m: self.transplants[int(m.group(3), 16)] = (m.group(1), int(m.group(2), 16))
        self.port_x5 = {}                                 # the disc's bank name -> the port bank's file
        for bk in json.load(open(os.path.join(b, 'scenes.json'), encoding='utf-8'))['banks'].values():
            for k, r in enumerate(bk['rows']):
                if k < len(D.rows) and r.get('x5') in ids and re.search(r'\((X1\w+\.BIN)\)', r.get('note', '')):
                    self.port_x5.setdefault(D.rows[k]['x5_name'], os.path.join(b, 'mod', ids[r['x5']]))
        self.chars = {7: 0x1F, 0x1F: 0x28} if D.tag == 'S2' else {}     # the port's charmap, back
        self.mcache = {}
        self.unmapped = {}                                # (x1, port id) -> (row, reason, the id used)

    def has(self, x1): return x1 in self.files

    def _delta(self, x1):
        if x1 not in self.delta:
            d = 0
            if self.tag == 'S1':
                o = self.D.read(x1) or b''
                p = os.path.join(self.org, x1)
                d = -0x1000 + os.path.getsize(p) - len(o) if os.path.exists(p) else 0
            self.delta[x1] = d
        return self.delta[x1]

    def to_port(self, x1, a):
        """S1: the scene's region (0x0605F000 up to 0x06068000, its work memory included) moves with the body"""
        return a + self._delta(x1) if self.tag == 'S1' and 0x0605F000 <= a < 0x06068000 else a

    def to_orig(self, x1, p):
        return p - self._delta(x1) if self.tag == 'S1' and 0x0605E000 <= p < 0x06068000 else p

    def char(self, c):
        return self.chars.get(c, c)

    def item(self, i):
        return self.items.get(i, i)

    def strings(self, key):
        if key not in self.cache:
            try: self.cache[key] = x5lib.X5(open(key, 'rb').read(), os.path.basename(key)).strings
            except OSError: self.cache[key] = None
        return self.cache[key]

    def first_bank(self, x1):
        """the bank the port renumbered the file's ids for: its first ported row's"""
        for r in sorted(self.files.get(x1, {}).get('rows', [])):
            if r < len(self.D.rows) and self.D.rows[r]['x1_name'] == x1 and self.D.rows[r]['x5_name'] in self.banks:
                return self.D.rows[r]['x5_name'], r
        for r in self.D.byfile.get(x1, []):
            if self.D.rows[r]['x5_name'] in self.banks: return self.D.rows[r]['x5_name'], r
        return None, None

    @staticmethod
    def norm(s, names):
        """a message's text with its name codes as the names (the port writes some names out as letters)"""
        t = x5lib.codes_to_text(s)
        return re.sub(r'\{0011\}\{([0-9A-F]{4})\}', lambda m: names.get(int(m.group(1), 16) - 1, '#' + m.group(1)), t).rstrip('\x00')

    def port_text(self, bank, p):
        key = ('pt', bank)
        if key not in self.cache:
            ps = self.strings(self.port_x5.get(bank, '')) or []
            pn = {}
            for i in range(60):                           # the port bank's names: S3's table (its shared part)
                if 0x13A + i < len(ps): pn[i] = re.sub(r'\{[0-9A-F]{4}\}', '', x5lib.codes_to_text(ps[0x13A + i])).strip()
            self.cache[key] = (ps, pn)
        ps, pn = self.cache[key]
        return self.norm(ps[p], pn) if 0 <= p < len(ps) else None

    def disc_texts(self, bank, row):
        key = ('dt', bank)
        if key not in self.cache:
            dn = self.D.names()
            self.cache[key] = [self.norm(s, dn) for s in self.D.x5(row)]
        return self.cache[key]

    def msg(self, x1, row, p):
        """the C's message id (the port bank's) -> (the disc's own id, how it was found): 'checked' (the texts agree),
        'by text' (found by its text), 'kept' (a shared-range id the port left as it was: the disc's own message,
        its text not comparable), 'not mapped'"""
        key = (x1, p)
        if key in self.mcache: return self.mcache[key]
        bank, r0 = self.first_bank(x1)
        out = (p, 'not mapped')
        info = self.banks.get(bank)
        if info is not None:
            fam = x5port_family(info['kind'])
            if p in info['inv']: o = info['inv'][p]
            elif p >= fam: o = p - info['shift']
            else: o = p
            pt, dl = self.port_text(bank, p), self.disc_texts(bank, r0)
            if pt is None:
                out = (o, 'not mapped')
            else:
                if 0 <= o < len(dl) and dl[o] == pt: out = (o, 'checked')
                elif p < fam and p not in info['inv']: out = (o, 'kept')
                else:
                    hits = [i for i, t in enumerate(dl) if t == pt]
                    out = (hits[0], 'by text') if len(hits) == 1 else (o, 'not mapped')
        self.mcache[key] = out
        if out[1] in ('not mapped', 'kept'): self.unmapped[key] = (row, out[1], out[0])
        return out


def x5port_family(kind):
    return {'field': 0x966, 'battle': 0x985}[kind]          # tools/text/x5port.S3_FAMILY


# SF3X's code patches (tools/port/port_scenes.py SOURCES[...]['code_patches']) in the C of the port's files: the
# disc's own code is read instead (the C as the original bytes compile), with a Note row saying what SF3X changes.
# (regular expression on the C, replacement, note); the marker call screenplay_note(k) becomes the Note row
CODE_PATCHES = {
    ('S1', 'X1DREAM.BIN'): [(
        r'(\w+) = \(\*\(code \*\)0x243132c\)\(0x606096c\);(\s*)if \(\1 == 0\) \{',
        r'screenplay_note(K); x032_save_game();\2{',
        'SF3X\'s code patch (X1DREAM 0x0605F456/0x0605F45C/0x0605F620, "complete_ask") turns the save menu into a '
        'question: go on to Scenario 2 now? Yes leaves at once, No goes on to the closing lines. The disc\'s own code '
        '(shown): the save menu, then the closing lines and the end.')],
    ('S2', 'X1BTL229.BIN'): [(
        r'if \(\(\(ushort\)(\w+) & 7\) == 1\) \{',
        r'screenplay_note(K); if (((ushort)\1 & 0xf) == 9) {',
        'SF3X\'s code patch (X1BTL229 0x06061876) takes battle 69\'s guests from force 1 whether active or benched '
        '(SF3X\'s unified roster). The disc\'s own code (shown): only members whose force value is 9 (force 1, '
        'benched: S2 imported S1\'s force as reserves).')],
}
PATCH_NOTES = [n for v in CODE_PATCHES.values() for _, _, n in v]


# ----------------------------------------------------------------------------------------------- C reading
TOK = re.compile(r'(0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*)|([A-Za-z_]\w*)|("(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\')'
                 r'|(->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|[^\s])')
WS = re.compile(r'\s+')


class Tok:
    __slots__ = ('t', 'k', 'o')                          # text, kind (n number, i identifier, s string, p punct), offset

    def __init__(self, t, k, o): self.t, self.k, self.o = t, k, o

    def __repr__(self): return self.t


def num(t):
    return int(re.sub(r'[uUlL]+$', '', t), 0) if t else None


def tokenize(text, pos, end=None):
    out, n = [], len(text) if end is None else end
    while pos < n:
        m = WS.match(text, pos)
        if m: pos = m.end(); continue
        m = TOK.match(text, pos)
        if not m: pos += 1; continue
        k = 'n' if m.group(1) else 'i' if m.group(2) else 's' if m.group(3) else 'p'
        out.append(Tok(m.group(0), k, pos)); pos = m.end()
    return out


class Func:
    def __init__(self, name, addr, params, body, line, path):
        self.name, self.addr, self.params, self.body, self.line, self.path = name, addr, params, body, line, path
        self.interesting = None


class CSrc:
    """a scene file's whole C (the build's source): functions by address and name, macros, call addresses"""
    DEF = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)(\([^)]*\))?[ \t]*(.*)$', re.M)
    ADDR = re.compile(r'(?:CALLF\s*\(\s*|\(\s*\*\s*\)\s*\(\s*\)\s*\)\s*(?:FN1ST|FN)?\s*\(?\s*)(0x[0-9A-Fa-f]+)')

    def __init__(self, path, scene_h=None, patches=()):
        self.path = path
        raw = open(path, encoding='utf-8', errors='replace').read()
        self.undone = []                                  # CODE_PATCHES applied: (note index, matches)
        for pat, rep, note in patches:
            k = PATCH_NOTES.index(note)
            raw, n = re.subn(pat, rep.replace('screenplay_note(K)', f'screenplay_note({k})'), raw)
            self.undone.append((PATCH_NOTES.index(note), n))
        text = re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), raw, flags=re.S)
        self.nl = [m.start() for m in re.finditer('\n', text)]
        self.macros, self.fmacros, self.addr = {}, {}, dict(scene_h or {})
        for m in self.DEF.finditer(text):
            name, params, body = m.group(1), m.group(2), m.group(3).strip()
            a = self.ADDR.search(body)
            if a and ('(*)' in body.replace(' ', '') or 'CALLF' in body):
                self.addr[name] = int(a.group(1), 16); continue
            if params is None and body:
                self.macros[name] = tokenize(body, 0)
            elif params is not None and body:
                self.fmacros[name] = ([x.strip() for x in params[1:-1].split(',') if x.strip()], tokenize(body, 0))
        text = re.sub(r'^[ \t]*#[^\n]*', lambda m: ' ' * len(m.group(0)), text, flags=re.M)
        self.funcs, self.by_name = {}, {}
        for m in re.finditer(r'\bORIG(?:_KEPT)?\(\s*(0x[0-9A-Fa-f]+)\s*\)', text):
            addr = int(m.group(1), 16)
            p = text.find('(', m.end())
            hdr = text[m.end():p]
            nm = re.findall(r'\w+', hdr)
            if not nm: continue
            name = nm[-1]
            q, depth = p, 0
            while q < len(text):
                c = text[q]
                if c == '(': depth += 1
                elif c == ')':
                    depth -= 1
                    if depth == 0: break
                q += 1
            params = []
            for part in text[p + 1:q].split(','):
                w = re.findall(r'\w+', part)
                if w and w[-1] != 'void': params.append(w[-1])
            b = text.find('{', q)
            if b < 0 or text[q + 1:b].strip() not in ('',): continue
            toks, depth, i = [], 0, b
            while i < len(text):
                mm = WS.match(text, i)
                if mm: i = mm.end(); continue
                mm = TOK.match(text, i)
                if not mm: i += 1; continue
                k = 'n' if mm.group(1) else 'i' if mm.group(2) else 's' if mm.group(3) else 'p'
                t = Tok(mm.group(0), k, i); i = mm.end()
                if t.t == '{': depth += 1
                elif t.t == '}':
                    depth -= 1
                    if depth == 0: break
                toks.append(t)
            toks = self.expand(toks[1:])
            try:
                body = Parser(toks).block_body()
            except Exception as e:
                body = [('expr', [Tok(f'/* not parsed: {e} */', 'i', b)], b)]
            f = Func(name, addr, params, body, self.line(m.start()), path)
            self.funcs[addr] = f; self.by_name[name] = f

    def line(self, off): return bisect.bisect_right(self.nl, off) + 1

    def expand(self, toks, depth=0):
        if depth > 6 or not any(t.k == 'i' and (t.t in self.macros or t.t in self.fmacros) for t in toks): return toks
        out, i = [], 0
        while i < len(toks):
            t = toks[i]
            if t.k == 'i' and t.t in self.macros:
                rep = [Tok(x.t, x.k, t.o) for x in self.macros[t.t]]
                if len(rep) > 1: rep = [Tok('(', 'p', t.o)] + rep + [Tok(')', 'p', t.o)]
                out.extend(rep)
            elif t.k == 'i' and t.t in self.fmacros and i + 1 < len(toks) and toks[i + 1].t == '(':
                params, body = self.fmacros[t.t]
                j, d = i + 1, 0
                while j < len(toks):
                    if toks[j].t == '(': d += 1
                    elif toks[j].t == ')':
                        d -= 1
                        if d == 0: break
                    j += 1
                args = split_args(toks[i + 2:j])
                bind = {p_: a for p_, a in zip(params, args)}
                rep = []
                for x in body:
                    if x.k == 'i' and x.t in bind: rep += [Tok('(', 'p', t.o)] + bind[x.t] + [Tok(')', 'p', t.o)]
                    else: rep.append(Tok(x.t, x.k, t.o))
                out.extend(rep); i = j + 1; continue
            else:
                out.append(t)
            i += 1
        return self.expand(out, depth + 1)


class Parser:
    """C statements into a tree: ('if', cond, then, else, off), ('loop', kind, cond, body, off), ('switch', e, body,
    off), ('case', toks, off), ('return', toks, off), ('expr', toks, off), ('label'/'goto'/'break'..., off)"""
    def __init__(self, toks): self.t, self.i = toks, 0

    def peek(self, k=0):
        j = self.i + k
        return self.t[j].t if j < len(self.t) else None

    def take(self):
        t = self.t[self.i]; self.i += 1; return t

    def group(self):
        """the tokens inside the ( ... ) at the cursor"""
        assert self.peek() == '(', f'( expected, got {self.peek()}'
        self.i += 1; depth, out = 1, []
        while self.i < len(self.t):
            t = self.take()
            if t.t == '(': depth += 1
            elif t.t == ')':
                depth -= 1
                if depth == 0: return out
            out.append(t)
        return out

    def block_body(self):
        out = []
        while self.i < len(self.t) and self.peek() != '}':
            s = self.stmt()
            if s is not None: out.append(s)
        return out

    def stmt(self):
        t = self.t[self.i]; w = t.t
        if w == '{':
            self.i += 1; b = self.block_body()
            if self.peek() == '}': self.i += 1
            return ('block', b, t.o)
        if w == 'if':
            self.i += 1; c = self.group(); th = self.stmt(); el = None
            if self.peek() == 'else': self.i += 1; el = self.stmt()
            return ('if', c, th, el, t.o)
        if w == 'while':
            self.i += 1; c = self.group(); return ('loop', 'while', c, self.stmt(), t.o)
        if w == 'do':
            self.i += 1; b = self.stmt()
            if self.peek() == 'while': self.i += 1; c = self.group()
            else: c = []
            if self.peek() == ';': self.i += 1
            return ('loop', 'do', c, b, t.o)
        if w == 'for':
            self.i += 1; g = self.group()
            parts, cur, depth = [], [], 0
            for x in g:
                if x.t == '(': depth += 1
                elif x.t == ')': depth -= 1
                if x.t == ';' and depth == 0: parts.append(cur); cur = []
                else: cur.append(x)
            parts.append(cur)
            while len(parts) < 3: parts.append([])
            body = self.stmt()
            return ('loop', 'for', parts[1], ('block', [('expr', parts[0], t.o), body, ('expr', parts[2], t.o)], t.o), t.o)
        if w == 'switch':
            self.i += 1; e = self.group(); return ('switch', e, self.stmt(), t.o)
        if w in ('case', 'default'):
            self.i += 1; out = []
            while self.i < len(self.t) and self.peek() != ':': out.append(self.take())
            self.i += 1
            return ('case', out if w == 'case' else None, t.o)
        if w in ('break', 'continue'):
            self.i += 1
            if self.peek() == ';': self.i += 1
            return (w, t.o)
        if w == 'goto':
            self.i += 2
            if self.peek() == ';': self.i += 1
            return ('goto', self.t[self.i - 2].t if self.i - 2 < len(self.t) else '', t.o)
        if t.k == 'i' and self.peek(1) == ':' and self.peek(2) != ':':
            self.i += 2; return ('label', w, t.o)
        out, depth = [], 0
        while self.i < len(self.t):
            x = self.take()
            if x.t in '([': depth += 1
            elif x.t in ')]': depth -= 1
            elif x.t == ';' and depth <= 0: break
            elif x.t == '}' and depth <= 0: self.i -= 1; break
            out.append(x)
        if not out: return None
        if w == 'return': return ('return', out[1:], t.o)
        return ('expr', out, t.o)


def split_args(toks):
    out, cur, depth = [], [], 0
    for t in toks:
        if t.t in '([': depth += 1
        elif t.t in ')]': depth -= 1
        if t.t == ',' and depth == 0: out.append(cur); cur = []
        else: cur.append(t)
    if cur or out: out.append(cur)
    return out


def calls_in(toks):
    """[(name, [arg tokens], index)] for every call in an expression, inner calls first"""
    out = []
    i = 0
    while i < len(toks):
        t = toks[i]
        if t.k == 'i' and i + 1 < len(toks) and toks[i + 1].t == '(' and t.t not in CKEY and not TYPEW.match(t.t):
            depth, j = 0, i + 1
            while j < len(toks):
                if toks[j].t == '(': depth += 1
                elif toks[j].t == ')':
                    depth -= 1
                    if depth == 0: break
                j += 1
            inner = toks[i + 2:j]
            args = split_args(inner)
            for a in args: out.extend(calls_in(a))
            out.append((t.t, args, i))
            i = j + 1; continue
        if t.t == '(' and i + 2 < len(toks) and toks[i + 1].t == '*' and not TYPEW.match(toks[i + 2].t) \
                and toks[i + 2].t != ')':
            # (*pcVar)(...) / (*(code *)0x...)(...): a computed call
            depth, j = 0, i
            while j < len(toks):
                if toks[j].t == '(': depth += 1
                elif toks[j].t == ')':
                    depth -= 1
                    if depth == 0: break
                j += 1
            if j + 1 < len(toks) and toks[j + 1].t == '(':
                inner = toks[i + 2:j]
                k, d2 = j + 1, 0
                while k < len(toks):
                    if toks[k].t == '(': d2 += 1
                    elif toks[k].t == ')':
                        d2 -= 1
                        if d2 == 0: break
                    k += 1
                out.append(('(computed)', [toks[i + 1:j]] + split_args(toks[j + 2:k]), i))
                i = k + 1; continue
        i += 1
    return out


def text_of(toks):
    s = ''
    for t in toks:
        if s and (t.k in 'in' and (s[-1].isalnum() or s[-1] == '_') or t.t in ('==', '!=', '&&', '||', '=', '<', '>',
                                                                              '<=', '>=', '+', '-', '|', '?', ':')
                  and s[-1] != '('):
            s += ' '
        s += t.t
        if t.t in (',', '==', '!=', '&&', '||', '=', '<=', '>=', '?', ':'): s += ' '
    return re.sub(r' +', ' ', s).strip()


class Eval:
    """constant folding over tokens: numbers, names bound in env, casts skipped; None when not constant"""
    BIN = [('||',), ('&&',), ('|',), ('^',), ('&',), ('==', '!='), ('<', '>', '<=', '>='), ('<<', '>>'), ('+', '-'),
           ('*', '/', '%')]

    def __init__(self, toks, env):
        self.t, self.i, self.env = toks, 0, env

    def run(self):
        try:
            v = self.expr(0)
            return v if self.i == len(self.t) else None
        except Exception:
            return None

    def peek(self): return self.t[self.i].t if self.i < len(self.t) else None

    def expr(self, lv):
        if lv >= len(self.BIN): return self.unary()
        v = self.expr(lv + 1)
        while self.peek() in self.BIN[lv]:
            op = self.t[self.i].t; self.i += 1
            w = self.expr(lv + 1)
            if v is None or w is None: v = None; continue
            v = {'||': lambda: int(bool(v or w)), '&&': lambda: int(bool(v and w)), '|': lambda: v | w,
                 '^': lambda: v ^ w, '&': lambda: v & w, '==': lambda: int(v == w), '!=': lambda: int(v != w),
                 '<': lambda: int(v < w), '>': lambda: int(v > w), '<=': lambda: int(v <= w), '>=': lambda: int(v >= w),
                 '<<': lambda: v << w, '>>': lambda: v >> w, '+': lambda: v + w, '-': lambda: v - w,
                 '*': lambda: v * w, '/': lambda: int(v / w) if w else None, '%': lambda: v % w if w else None}[op]()
        return v

    def unary(self):
        p = self.peek()
        if p == '-': self.i += 1; v = self.unary(); return None if v is None else -v
        if p == '~': self.i += 1; v = self.unary(); return None if v is None else ~v
        if p == '!': self.i += 1; v = self.unary(); return None if v is None else int(not v)
        if p == '+': self.i += 1; return self.unary()
        if p in ('*', '&'): self.i += 1; self.unary(); return None
        if p == '(':
            j, depth = self.i, 0
            while j < len(self.t):
                if self.t[j].t == '(': depth += 1
                elif self.t[j].t == ')':
                    depth -= 1
                    if depth == 0: break
                j += 1
            inner = self.t[self.i + 1:j]
            if inner and all(x.k == 'i' or x.t == '*' for x in inner) and TYPEW.match(inner[0].t):
                self.i = j + 1; return self.unary()            # a cast
            self.i += 1; v = self.expr(0)
            if self.peek() == ')': self.i += 1
            return self.post(v)
        t = self.t[self.i]; self.i += 1
        if t.k == 'n': return self.post(num(t.t))
        if t.k == 'i':
            if self.peek() == '(' and t.t in ('FN', 'FN1ST'):     # a function's address
                j, depth = self.i, 0
                while j < len(self.t):
                    if self.t[j].t == '(': depth += 1
                    elif self.t[j].t == ')':
                        depth -= 1
                        if depth == 0: break
                    j += 1
                v = Eval(self.t[self.i + 1:j], self.env).run(); self.i = j + 1
                return self.post(v)
            if self.peek() == '(':                              # a call or MEM(): not constant
                depth = 0
                while self.i < len(self.t):
                    if self.t[self.i].t == '(': depth += 1
                    elif self.t[self.i].t == ')':
                        depth -= 1
                        if depth == 0: self.i += 1; break
                    self.i += 1
                return self.post(None)
            return self.post(self.env.get(t.t))
        return None

    def post(self, v):
        while self.peek() in ('[', '->', '.'):
            if self.peek() == '[':
                depth = 0
                while self.i < len(self.t):
                    if self.t[self.i].t == '[': depth += 1
                    elif self.t[self.i].t == ']':
                        depth -= 1
                        if depth == 0: self.i += 1; break
                    self.i += 1
            else:
                self.i += 2
            v = None
        return v


def loop_count(s, env):
    """how many times a counted loop runs: `v < N` (<=, >, >=, !=; N on either side) with v's value before the loop
    known and the body stepping v by a constant; else None"""
    toks = s[2]
    if len(toks) != 3 or toks[1].t not in ('<', '<=', '>', '>=', '!='): return None
    a, op, b = toks
    if a.k == 'i' and b.k == 'n': var, n = a.t, num(b.t)
    elif b.k == 'i' and a.k == 'n':
        var, n = b.t, num(a.t); op = Tok({'<': '>', '<=': '>=', '>': '<', '>=': '<=', '!=': '!='}[op.t], 'p', 0)
    else: return None
    v0 = env.get(var)
    if v0 is None: return None
    body = _flat(s[3]); step = None
    for i in range(len(body) - 1):
        t = body[i]
        if t.t != var: continue
        nx = body[i + 1].t
        if nx == '++': step = 1
        elif nx == '--': step = -1
        elif nx in ('+=', '-=') and i + 2 < len(body) and body[i + 2].k == 'n':
            step = num(body[i + 2].t) * (1 if nx == '+=' else -1)
        elif nx == '=' and i + 4 < len(body) and body[i + 2].t == var and body[i + 3].t in '+-' and body[i + 4].k == 'n':
            step = num(body[i + 4].t) * (1 if body[i + 3].t == '+' else -1)
        if step: break
    if not step: return None
    o = op.t
    if step > 0 and o in ('<', '!='): c = -(-(n - v0) // step)
    elif step > 0 and o == '<=': c = (n - v0) // step + 1
    elif step < 0 and o in ('>', '!='): c = -(-(v0 - n) // -step)
    elif step < 0 and o == '>=': c = (v0 - n) // -step + 1
    else: return None
    return c if 0 < c < 100000 else None


def sval(v):
    """a 32-bit value as the code means it: signed"""
    if v is None: return None
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v >= 0x80000000 else v


def hx(x):
    return '?' if x is None else (f'-0x{-x:X}' if x < -9 else f'0x{x:X}' if x > 9 else str(x))


def const(toks, env=None):
    if len(toks) == 1 and toks[0].k == 'n': return num(toks[0].t)
    return Eval(toks, env or {}).run()


def scene_h_addresses():
    out = {}
    p = os.path.join(ROOT, 'decomp', 's3', 'scenes', 'scene.h')
    for m in re.finditer(r'#define\s+(\w+)\s+\(\(s32 \(\*\)\(\)\)(?:FN1ST\()?(0x[0-9A-Fa-f]+)', open(p).read()):
        out[m.group(1)] = int(m.group(2), 16)
    return out


SCENE_H = None
REV = {}


def x022_names():
    global SCENE_H
    if SCENE_H is None: SCENE_H = scene_h_addresses()
    return {a: n[5:] for n, a in SCENE_H.items() if n.startswith('x022_')}


# ----------------------------------------------------------------------------------------------- rows
class Row(dict):
    """one workbook row: type, depth, who, text and the machine fields"""


def fx_cell(v):
    """16.16 map units -> a cell (32 units; the centre of a cell is a whole number, as the .sfs scripts write it)"""
    if v is None: return '?'
    c = v / 65536 / 32 - 0.5
    return f'{c:g}' if abs(c - round(c * 2) / 2) < 1e-6 else f'{c:.2f}'


def facing(a):
    if a is None: return '?'
    a &= 0xFFFF
    if a % 0x2000 == 0: return DIRS8[a // 0x2000]
    return f'{a * 360 / 0x10000:.0f} deg'


def deg(v):
    return '?' if v is None else f'{v / 65536:g} deg'


class SceneReader:
    """the rows of one scene file, read from its C"""
    def __init__(self, disc, row, csrc, battle):
        self.D, self.row, self.c, self.battle = disc, row, csrc, battle
        r = disc.rows[row]
        self.r, self.x1, self.x5 = r, r['x1_name'], r['x5_name']
        self.rows, self.targets = [], []                  # rows; scripted scene changes (scene, entry) in order
        self.stats = collections.Counter()
        self.x022 = x022_names()
        self.cast = {}                                    # actor id -> (sprite code, name)
        self.names = disc.names()
        self.room = {}
        self.dups = set()                                 # NPC names two actors of one list share (labels)
        if not battle:
            k = 0
            recs = disc.actor_list(row, disc.header_slot(row, disc.act_slot))
            for (code, cond, x, z, ang), nm in zip(recs, self.labels([c for c, *_ in recs])):
                aid = code if code <= 59 else 61 + k
                if code > 59: k += 1
                self.room[aid] = (code, nm)
        self.monsters = []
        self.talk_sets = []                               # set_talk tables the code names
        self.exits = []                                   # scene changes asked for in the event being read
        self.seen_msgs = collections.Counter()
        self.event = ''
        self.fade = None

    # names
    def npc_name(self, code):
        if code is None: return '?'
        if 0 <= code <= 59: return self.names.get(code, f'character {code}')
        return self.D.npc.get(code) or f'NPC (sprite 0x{code:X})'

    def oa(self, p):
        """an address in the C (the port's file for S1/S2/PD) -> the disc's own file"""
        return self.D.corig(self.x1, p)

    def who(self, a, disc=False):
        """an actor id from the C (disc=False: S2's port renumbered two characters, Bridge.char) or the disc's tables"""
        if a is None: return 'someone'
        a &= 0xFFFFFFFF
        if a == 0xFFFFFFFF: return '(no one)'
        a &= 0xFFF
        if a & 0x800:                                     # a portrait id: character + 60 x class tier (X002 export 67)
            n = a & 0x7FF
            return self.names.get(n, f'portrait {n}') if n <= 59 else f'portrait {n}'
        if a <= 59 and not disc and self.D.bridge is not None: a = self.D.bridge.char(a)
        if a <= 59: return self.names.get(a, f'character {a}')
        # 60: the active group's adviser (X002 export 67 picks its portrait by the group), not the leader: S1's actor-60
        # lines are Benetram's (battle 15's ambush: "What...?", answered "Enough with your speeches, Benetram"), S2's
        # and S3's address the leader ("What should we do, Prince {Medion}?", "{Julian}, thieves are after ...")
        if a == 60: return 'Benetram' if self.D.tag == 'S1' else 'Adviser (actor 60)'
        if a >= 0x80 and self.battle:
            k = a - 0x80
            mid = self.monsters[k] if k < len(self.monsters) else None
            nm = self.D.named('monsters', mid, self.row) if mid is not None else None
            return nm or f'enemy unit {k}'
        if a in self.cast: return self.cast[a][1]
        if a in self.room: return self.room[a][1]
        return f'actor {a}'

    def labels(self, codes):
        """the names of a list's actors (sprite codes, in list order). NPCs sharing a name get a letter in list order
        (the k-th "Young Man" of any list of the scene is "Young Man" + the k-th letter): written as a placeholder,
        resolved when the scene's rows are done (resolve), so a name that is shared in any list of the scene has its
        letter everywhere in the scene"""
        seen = collections.Counter(); out = []
        for code in codes:
            nm = self.npc_name(code)
            if code is None or 0 <= code <= 59: out.append(nm); continue
            k = seen[nm]; seen[nm] += 1
            if k: self.dups.add(nm)
            out.append(f'\x01{nm}\x02{k}\x03')
        return out

    def resolve(self, rows):
        """the placeholders of labels() -> names (with a letter where the scene has two of that name)"""
        def one(s):
            if not isinstance(s, str) or '\x01' not in s: return s
            return re.sub(r'\x01(.*?)\x02(\d+)\x03', lambda m: m.group(1) + (
                ' ' + (chr(65 + int(m.group(2))) if int(m.group(2)) < 26 else m.group(2)) if m.group(1) in self.dups else ''), s)
        for r in rows:
            for k in ('text', 'who', 'event'):
                if k in r: r[k] = one(r[k])
        return rows

    def item(self, i, disc=False):
        if i is None: return 'an item'
        if not disc and self.D.bridge is not None: i = self.D.bridge.item(i)
        return self.D.named('items', i & 0x1FF, self.row) or f'item {i}'

    def place_of(self, scene):
        return self.D.place(scene) if scene is not None else '?'

    # emitting
    def emit(self, typ, text, depth, func=None, off=None, **kw):
        r = Row(type=typ, text=text, depth=depth, event=self.event, disc=self.D.tag, scene=self.row,
                x1=self.x1, x5=self.x5)
        if func is not None:                              # the function's address in the disc's own file
            r['fn'] = self.oa(func.addr); r['src'] = f'{os.path.basename(func.path)}:{self.c.line(off) if off is not None else func.line}'
        elif kw.get('fn') is not None:
            r['src'] = f'{self.x1} (binary, read straight through)'
        r.update(kw)
        self.rows.append(r)
        return r

    # function walking
    def interesting(self, f, stack=()):
        if f.interesting is not None: return f.interesting
        if f.addr in stack: return False
        f.interesting = False
        found = [False]

        def visit(s):
            if found[0] or s is None: return
            k = s[0]
            toks = []
            if k in ('expr', 'return'): toks = s[1]
            elif k == 'if': toks = s[1]; visit(s[2]); visit(s[3])
            elif k == 'loop': toks = s[2]; visit(s[3])
            elif k == 'switch': toks = s[1]; visit(s[2])
            elif k == 'block':
                for x in s[1]: visit(x)
            txt = ' '.join(t.t for t in toks)
            if '0x06023B04' in txt or '0x0602A054' in txt or '0x0602A06C' in txt:
                found[0] = True; return
            for name, args, _ in calls_in(toks):
                base = self.canon(name)
                if base in SAY or base in DIRECTIONS or base in ('ask_yes_no', 'msg_set', 'flag_set', 'flag_clear') \
                        or name == 'screenplay_note':
                    found[0] = True; return
                g = self.c.by_name.get(name) or (self.c.funcs.get(self.c.addr.get(name)) if name in self.c.addr else None)
                if g is not None and g is not f and self.interesting(g, stack + (f.addr,)):
                    found[0] = True; return
        for s in f.body: visit(s)
        f.interesting = found[0]
        return f.interesting

    def canon(self, name, x022ctx=True):
        """the engine call's short name: X022's by its stub address (battle scenes reach X022 through X012's names
        in their cutscenes, SCENE_API.md "X012" section 1), else the name without its module prefix"""
        a = self.c.addr.get(name, SCENE_H.get(name) if SCENE_H else None)
        m = re.fullmatch(r'FUN_([0-9A-Fa-f]{8})', name)
        if a is None and m: a = int(m.group(1), 16)
        if a is not None and a not in self.x022 and a in REV and m: name = REV[a]
        if a is not None and STUBS <= a < STUBS + 12 * 107 and (a - STUBS) % 12 == 0 and (not self.battle or x022ctx):
            n = self.x022.get(a)
            if n: return n
        m = re.match(r'(?:x0\d\d|s1st|x012|x022|x002|sc)_(\w+)$', name)
        return m.group(1) if m else name

    def walk_func(self, f, args, depth, stack, msg, x022ctx=True):
        if f.addr in stack or len(stack) > 10:
            self.emit('Direction', f'(calls {f.name} again: a loop back, not followed)', depth, f, None, raw=True)
            return msg
        env = {}
        for i, p in enumerate(f.params):
            if i < len(args) and args[i] is not None: env[p] = args[i]
        ctx = dict(env=env, alias={}, res={}, ptrs={}, msg=msg, func=f, stack=stack + (f.addr,), scene=None, entry=None,
                   x022=x022ctx or self.battle and self.has_cutscene(f))
        self.block(f.body, depth, ctx)
        return ctx['msg']

    def has_cutscene(self, f):
        txt = ' '.join(t.t for s in f.body for t in _flat(s))
        return 'cutscene_begin' in txt or 'x012_e19' in txt or 'x022_' in txt

    def block(self, stmts, depth, ctx):
        for s in stmts: self.stmt(s, depth, ctx)

    def stmt(self, s, depth, ctx):
        if s is None: return
        k = s[0]; f = ctx['func']
        if k == 'block': self.block(s[1], depth, ctx); return
        if k == 'expr': self.expr(s[1], depth, ctx, s[2]); return
        if k == 'return':
            if s[1]: self.expr(s[1], depth, ctx, s[2])
            return
        if k == 'if':
            ids = [t for t in s[1] if t.k == 'i' and not TYPEW.match(t.t)]
            if ids and all(t.t in f.params and ctx['env'].get(t.t) is not None for t in ids):
                v = const(s[1], ctx['env'])
                if v is not None:
                    self.stmt(s[2] if v else s[3], depth, ctx); return
            self.expr_calls(s[1], depth, ctx, s[4], cond=True)
            text, flags, kind = self.cond(s[1], ctx)
            m0 = ctx['msg']                               # each branch starts from the message before the test
            if kind == 'choice':
                yes_first = 'Yes' in text
                r = self.emit('Choice', 'Player chooses:', depth, f, s[4], flags=flags)
                self.emit('Choice', 'Yes:' if yes_first else 'No:', depth + 1, f, s[4], flags=flags)
                self.stmt(s[2], depth + 2, ctx)
                if s[3] is not None:
                    m1 = ctx['msg']; ctx['msg'] = m0
                    self.emit('Choice', 'No:' if yes_first else 'Yes:', depth + 1, f, s[4], flags=flags)
                    self.stmt(s[3], depth + 2, ctx)
                    if ctx['msg'] == m0: ctx['msg'] = m1
                return
            n0 = len(self.rows)
            self.emit('Condition', f'If {text}:', depth, f, s[4], flags=flags, raw=kind == 'raw', args=text_of(s[1]))
            self.stmt(s[2], depth + 1, ctx)
            n1 = len(self.rows)
            el = s[3]
            if el is not None:
                m1 = ctx['msg']; ctx['msg'] = m0
                self.emit('Condition', 'Otherwise:', depth, f, s[4])
                self.stmt(el, depth + 1, ctx)
                if ctx['msg'] == m0: ctx['msg'] = m1           # the otherwise said nothing: go on from the if's
                if len(self.rows) == n1 + 1: self.rows.pop()      # an empty otherwise
            if len(self.rows) == n0 + 1: self.rows.pop()          # nothing to show inside: no condition row
            elif n1 == n0 + 1 and len(self.rows) > n1:            # only the otherwise shows something: say it so
                r = self.rows.pop(n1)
                self.rows[n0]['text'] = f'Unless {text}:'
            return
        if k == 'loop':
            n0 = len(self.rows)
            n = loop_count(s, ctx['env'])
            if n is not None:
                self.emit('Condition', f'Repeat {n} times:', depth, f, s[4], args=text_of(s[2]))
            else:
                endless = not s[2] or const(s[2], {}) not in (None, 0)
                text, flags, kind = self.cond(s[2], ctx) if not endless else ('', '', 'ok')
                if kind == 'raw': text = 'a condition the code tests'
                self.emit('Condition', 'Repeat until it is done:' if endless else f'Repeat while {text}:'
                          if s[1] != 'do' else f'Repeat (while {text}):', depth, f,
                          s[4], flags=flags, raw=kind == 'raw', args=text_of(s[2]))
            self.stmt(s[3], depth + 1, ctx)
            if len(self.rows) == n0 + 1: self.rows.pop()
            return
        if k == 'switch':
            n0 = len(self.rows)
            self.expr_calls(s[1], depth, ctx, s[3])
            e = self.subst(s[1], ctx)
            names = [self.canon(n, ctx['x022']).replace('_', ' ') for n, _, _ in calls_in(s[1])]
            self.emit('Condition', 'Depending on a value in the code' + (f' ({", ".join(dict.fromkeys(names))})' if names
                      else '') + ':', depth, f, s[3], raw=True, args=e)
            body = s[2][1] if s[2] and s[2][0] == 'block' else [s[2]]
            for x in body:
                if x and x[0] == 'case':
                    v = const(x[1], ctx['env']) if x[1] is not None else None
                    self.emit('Condition', f'Case {v if v is not None else text_of(x[1] or [])}:' if x[1] is not None
                              else 'Otherwise:', depth, f, x[2])
                elif x and x[0] == 'break':
                    continue
                else:
                    self.stmt(x, depth + 1, ctx)
            if len(self.rows) == n0 + 1: self.rows.pop()
            return
        # labels, gotos, breaks: nothing to show

    def subst(self, toks, ctx):
        """the expression with call results put back in for the locals that hold them (constants stay names: a
        loop's counter is not its first value)"""
        out = []
        for t in toks:
            if t.k == 'i' and t.t in ctx['res']:
                out.append(ctx['res'][t.t])
            elif t.k == 'i' and t.t in ctx['func'].params and ctx['env'].get(t.t) is not None:
                v = ctx['env'][t.t]; out.append(f'0x{v & 0xFFFFFFFF:X}' if abs(v) > 9 else str(v))
            else:
                out.append(t.t)
        return text_of([Tok(x, 'i' if re.match(r'\w', x) else 'p', 0) for x in out])

    def cond(self, toks, ctx):
        """(readable condition, flag ids, 'ok' | 'raw' | 'choice')"""
        txt = text_of(toks)
        # (v = call(...), v != 0): the call's result tested in place
        txt = re.sub(r'\((\w+) = (\w+\([^()]*\)), \1 (==|!=) (\w+)\)', r'(\2 \3 \4)', txt)
        if any(t.k == 'i' and (t.t in ctx['res'] or t.t in ctx['func'].params) for t in toks):
            txt = self.subst(tokenize(txt, 0), ctx)
        flags = re.findall(r'flag_test\((0x[0-9A-Fa-f]+|\d+)\)', txt)
        t = txt
        if 'ask_yes_no' in t or 'yes_no' in t:
            if re.search(r'yes_no\([^)]*\)\s*(==\s*0\b|$)|!\s*\w*yes_no', t): return 'Yes', '', 'choice'
            return 'No', '', 'choice'
        t = re.sub(r'\bx00\d_flag_test\((0x[0-9A-Fa-f]+|\d+)\)', lambda m: f'FLAG[{int(m.group(1), 0):X}]', t)
        t = re.sub(r'!\s*\(?FLAG\[(\w+)\]\)?', r'flag 0x\1 is clear', t)
        t = re.sub(r'FLAG\[(\w+)\]\s*==\s*0\b', r'flag 0x\1 is clear', t)
        t = re.sub(r'FLAG\[(\w+)\]\s*!=\s*0\b', r'flag 0x\1 is set', t)
        t = re.sub(r'FLAG\[(\w+)\]\s*==\s*1\b', r'flag 0x\1 is set', t)
        t = re.sub(r'FLAG\[(\w+)\]', r'flag 0x\1 is set', t)
        gs = r'\(?\*?\(?[\w ]*\*?\)?\(?\(?\*?\(?volatile u32 \*\)?\s*0x0602A054\)?\s*\+\s*'
        gsf = r'\*\(\w+\s*\*\)\s*\(\(\*\(volatile\s*u32\s*\*\)\s*0x0602A054\)\s*\+\s*'
        t = re.sub(gsf + r'0x12\)\s*==\s*(\w+)', r'arriving by entry \1', t)
        t = re.sub(gsf + r'0x12\)\s*!=\s*(\w+)', r'not arriving by entry \1', t)
        t = re.sub(gsf + r'0x10\)\s*==\s*(\w+)', r'the scene is \1', t)
        t = re.sub(r'MEM\w+\(MEM32\(0x0602A054\) \+ 0x12\)\s*==\s*(\w+)', r'arriving by entry \1', t)
        t = t.replace(' && ', ' and ').replace(' || ', ' or ')
        if t.startswith('(') and t.endswith(')') and t.count('(') == 1: t = t[1:-1]
        # readable only when every word is the wording's own (no C names, casts or memory left)
        words = set(re.findall(r'(?<![0-9])\b[A-Za-z_]\w*', t))
        raw = bool(words - COND_WORDS) or bool(re.search(r'[*\[\]]', t))
        if raw:                                           # the C stays on the right (Arguments); here what it asks
            names = []
            for name, _, _ in calls_in(toks):
                n = self.canon(name, ctx['x022']).replace('_', ' ')
                if n not in names: names.append(n)
            fl = re.findall(r'flag 0x\w+ is (?:set|clear)', t)
            t = 'a test in the code' + (f' ({"; ".join(fl + names)})' if fl or names else '')
        return t, ', '.join(f'0x{int(x, 0):X}' for x in flags), 'raw' if raw else 'ok'

    def expr_calls(self, toks, depth, ctx, off, cond=False):
        """the calls inside a condition or a switch expression (they run before it is tested)"""
        for name, args, _ in calls_in(toks):
            base = self.canon(name, ctx['x022'])
            if base in ('flag_test', 'ask_yes_no', 'yes_no') or base in QUIET: continue
            self.call(name, args, depth, ctx, off, toks)

    def expr(self, toks, depth, ctx, off):
        f = ctx['func']
        # an assignment: the target and its value
        lhs, rhs = None, toks
        d0 = 0
        for i, t in enumerate(toks):
            if t.t in '([': d0 += 1
            elif t.t in ')]': d0 -= 1
            elif d0 == 0 and t.t in ('=', '+=', '-=', '|=', '&=', '^=', '<<=', '>>='):
                lhs, rhs, op = toks[:i], toks[i + 1:], t.t
                break
        if lhs is not None and lhs and all(x.k == 'i' or x.t == '*' for x in lhs[:-1]) and lhs[-1].k == 'i' \
                and len(lhs) > 1 and TYPEW.match(lhs[0].t):
            lhs = lhs[-1:]                                # a declaration with a value
        # calls in the value (or the whole statement) first
        cs = calls_in(rhs)
        last = None
        for name, args, idx in cs:
            last = self.call(name, args, depth, ctx, off, rhs)
        if lhs is None: return
        lt = ' '.join(x.t for x in lhs)
        nums = [num(x.t) for x in lhs if x.k == 'n']
        var = lhs[0].t if len(lhs) == 1 and lhs[0].k == 'i' else None
        val = const(rhs, ctx['env'])
        for v_ in [x.t for x in lhs if x.k == 'i' and x.t in ctx['alias']]:
            nums.append(ctx['alias'][v_])
        if var is not None:                               # a local: remember a constant, an alias or a call result
            ctx['env'][var] = val if op == '=' else None
            if op == '=' and val is not None and 0x06000000 <= val < 0x06100000:
                ctx['ptrs'].setdefault(var, []).append(val)
            ctx['alias'].pop(var, None); ctx['res'].pop(var, None)
            rn = [num(x.t) for x in rhs if x.k == 'n']
            if op == '=' and not cs and len(rn) == 1 and rn[0] in (GS, FS, CAMV) and '+' not in [x.t for x in rhs]:
                ctx['alias'][var] = rn[0]
            if op == '=' and cs and len(cs) == 1 and cs[0][2] == 0:
                name, args, _ = cs[0]
                ctx['res'][var] = f'{name}(' + ', '.join(text_of(a) for a in args) + ')'
            return
        if MSG in nums and op == '=':
            ctx['msg'] = val; return
        comp = re.sub(r'\s+', '', lt)
        if GS in nums and op == '=':
            hit = False
            if re.search(r'\+(0x10|16)\)', comp): ctx['scene'] = val; hit = True
            elif re.search(r'\+(0x12|18)\)', comp): ctx['entry'] = val; hit = True
            p = ctx.get('pending')
            if hit and p is not None:
                self.fill_transition(p, ctx['scene'], ctx['entry'])
                if ctx['scene'] is not None and ctx['entry'] is not None:
                    self.targets.append((ctx['scene'], ctx['entry'])); ctx['pending'] = None
            if hit: return
        if FS in nums and op == '=' and re.search(r'\+4\)', comp):
            self.transition(sval(val), depth, ctx, off); return
        if FADE_FRAMES in nums and op == '=':
            self.fade = val; return
        if CAMV in nums:
            self.camera_view(lhs, comp, sval(val), op, depth, ctx, off, rhs)
            return
        self.stats['memory writes omitted'] += 1

    def camera_view(self, lhs, comp, val, op, depth, ctx, off, rhs):
        """a write to the camera's view block (X005 data slot 32, SCENE_API.md "Camera"): +0 tilt, +2 turn (angles),
        +4 the distance (16.16, negative); consecutive writes make one row"""
        f = ctx['func']
        size = lambda t: 1 if re.match(r'(u8|s8|byte|char|undefined1|uchar)$', t) else 4 if re.match(
            r'(u32|s32|dword|int|uint|undefined4|long)$', t) else 2
        psize = lambda v: 1 if v.startswith(('pb', 'pc')) else 4 if v.startswith(('pi', 'pu', 'pd')) and not v.startswith('puVar') else 2
        alias = next((x.t for x in lhs if x.k == 'i' and ctx['alias'].get(x.t) == CAMV), None)
        o = None
        for pat, fn in ((r'\*\((?:volatile)?\w+\*\)\(+\*\(volatile\w+\*\)0x0603CA80\)+\+\(*(\w+)\)*$', lambda m: num(m.group(1))),
                        (r'\(u8\*\)\w+\)?\+(\w+)\)$', lambda m: num(m.group(1))),
                        (r'MEM\d+\(+MEM32\(0x0603CA80\)\)*(?:\+(\w+))?\)+$', lambda m: num(m.group(1)) if m.group(1) else 0),
                        (r'\(\*\((\w+)\*volatile\*\)0x0603CA80\)\[(\w+)\]$', lambda m: size(m.group(1)) * num(m.group(2))),
                        (r'\(\*\((\w+)\*volatile\*\)0x0603CA80\)\+(\w+)\)$', lambda m: size(m.group(1)) * num(m.group(2))),
                        (r'^\*\(\*\((\w+)\*volatile\*\)0x0603CA80\)$', lambda m: 0)):
            m = re.search(pat, comp)
            if m:
                try: o = fn(m)
                except Exception: o = None
                break
        if o is None and alias:
            m = re.search(re.escape(alias) + r'\[(\w+)\]$', comp)
            if m: o = psize(alias) * num(m.group(1))
            elif re.fullmatch(r'\*' + re.escape(alias), comp): o = 0
            else:
                m = re.search(r'\(' + re.escape(alias) + r'\+(\w+)\)$', comp)
                if m: o = psize(alias) * num(m.group(1))
        if val is None or op != '=':
            # v = v + k (or v += k): a step; anything else: changed by a computation
            k = None
            rt = [x.t for x in rhs]
            if op in ('+=', '-=') and len(rhs) == 1 and rhs[0].k == 'n': k = num(rhs[0].t) * (1 if op == '+=' else -1)
            elif len(rhs) >= 3 and rhs[-2].t in '+-' and rhs[-1].k == 'n' and text_of(rhs[:-2]).replace(' ', '') == text_of(lhs).replace(' ', ''):
                k = num(rhs[-1].t) * (1 if rhs[-2].t == '+' else -1)
            nm = {0: 'tilt', 2: 'turn', 4: 'distance'}.get(o)
            if k is not None and o in (0, 2):
                part, ok = f'{nm}s by {k * 360 / 0x10000:+.2f} deg', True
            elif k is not None and o == 4:
                part, ok = f'distance changes by {k / 65536:+g}', True
            else:
                part, ok = (f'{nm} changes (computed)' if nm else f'field +0x{o:X} changes (computed)' if o is not None
                            else 'changes (computed)'), o in (0, 2, 4)
        elif o in (0, 2):
            a = ((val & 0xFFFF) ^ 0x8000) - 0x8000
            part, ok = f'{"tilt" if o == 0 else "turn"} {a * 360 / 0x10000:.0f} deg', True
        elif o == 4:
            part, ok = f'distance {abs(val) / 65536:g}', True
        else:
            part, ok = (f'field +0x{o:X} = 0x{val & 0xFFFFFFFF:X}' if o is not None else f'a field = 0x{val & 0xFFFFFFFF:X}'), False
        last = self.rows[-1] if self.rows else None
        if last is not None and last.get('call') == '(camera view)' and last.get('fn') == self.oa(f.addr) and last['depth'] == depth:
            last['text'] += f', {part}'; last['args'] += f'; {text_of(lhs)} = {text_of(rhs)}'
            last['raw'] = last['raw'] or not ok
            return
        self.emit('Direction', f'Camera view: {part}', depth, f, off, raw=not ok, call='(camera view)',
                  args=f'{text_of(lhs)} = {text_of(rhs)}')

    def fill_transition(self, r, sc, en):
        r['text'] = f'(next scene set: {self.place_of(sc) if sc is not None else "?"}, scene {sc}, entry {en})'
        r['args'] = f'scene {sc}, entry {en}, exit 999'; r['target'] = f'{sc}.{en}'
        r['raw'] = sc is None

    def transition(self, val, depth, ctx, off):
        """the scene asks for a change (field state +4): it happens when the event has ended and the field loop
        runs again (ENGINE_NOTES "Scene changes"), so here a small direction, and the change at the event's end"""
        f = ctx['func']
        if val == 999:
            sc, en = ctx['scene'], ctx['entry']
            r = self.emit('Direction', '', depth, f, off, call='(scene change: exit 999)')
            info = dict(row=r, depth=depth, f=f, off=off, sc=sc, en=en, exit=999)
            self.exits.append(info)
            self.fill_transition(r, sc, en)
            if sc is not None and en is not None: self.targets.append((sc, en))
            else: ctx['pending'] = r                      # the scene and entry are written after the exit
            r['info'] = info
            return
        if val == 0x309:
            r = self.emit('Direction', '(next: the title screen)', depth, f, off, call='(scene change)', args='exit 0x309')
            self.exits.append(dict(row=r, depth=depth, f=f, off=off, text='-> the title screen', target='', args='exit 0x309'))
            return
        ws = [w for w in self.D.warps.get(self.row, []) if _int(w['exit']) in (val, 63)]
        if ws:
            tg = []
            for w in ws:
                sc, en, g = _int(w['scene']), _int(w['entry']), _int(w['guard'], 0xFFF)
                self.targets.append((sc, en))
                tg.append(f'{self.place_of(sc)} (scene {sc}, entry {en})' + ('' if g == 0xFFF else f' unless flag 0x{g:X} is set'))
            text = f'-> exit {val}: ' + '; or '.join(tg)
            target = ', '.join(f'{_int(w["scene"])}.{_int(w["entry"])}' for w in ws)
        else:
            text = f'-> exit {val}' if val is not None else '-> an exit (computed)'; target = ''
        r = self.emit('Direction', f'(next scene set: exit {val})', depth, f, off, call='(scene change)',
                      args=f'exit {val}', target=target, raw=val is None)
        self.exits.append(dict(row=r, depth=depth, f=f, off=off, text=text, target=target, args=f'exit {val}'))

    def walk_bin(self, addr, depth, stack=()):
        """no C (S1, S2, PD: the decomp's C is of the port's files): the scene file's own code read straight
        through by tools/scenes/outline.py (both sides of a branch one after the other, no conditions), with this
        disc's load address and current-message global; calls into the file's own functions read in place"""
        import outline
        D = self.D; d = D.x1(self.row) or b''; B = D.base(self.row)
        if addr in stack or len(stack) > 6 or not B <= addr < B + len(d): return
        said = []

        def actor_name(who):
            fl = sys._getframe(1).f_locals
            said.append((fl['msg'], list(fl['args']), fl['nm']))
            return f'@@{len(said) - 1}@@'
        outline.B, outline.MSG = B, CURMSG[D.tag]
        try:
            lines, calls, _ = outline.function(d, addr, None, actor_name, ovl_ctx={'record': {}})
        except Exception as e:
            self.emit('Direction', f'(not read: {type(e).__name__})', depth, None, None, raw=True, fn=addr); return
        for l in lines:
            m = re.match(r'call sub_([0-9A-F]{8})', l)
            if m:
                self.walk_bin(int(m.group(1), 16), depth, stack + (addr,)); continue
            m = re.match(r'(.*): \(message (0x[0-9A-F]+|\?)\)$', l)
            if m:
                k = re.match(r'@@(\d+)@@', m.group(1))
                msg, args, nm = said[int(k.group(1))] if k else (None, [], 'say')
                if msg is None and m.group(2) != '?': msg = int(m.group(2), 16)
                who = args[0] if args else None
                text = D.text(self.row, msg) if msg is not None else None
                self.emit('Line', text if text is not None else '(message not known: computed)', depth, None, None,
                          who=self.who(who) if who is not None else '?', call=nm, bank=self.x5,
                          msg=f'0x{msg:X}' if msg is not None else '', fn=addr,
                          args=', '.join(hx(sval(x)) for x in args), raw=text is None)
                continue
            if l.startswith('MSG = ') or l.startswith(('nothing here', 'no engine calls')): continue
            m = re.match(r'([A-Za-z_][\w.]*|0x[0-9A-F]+)\((.*)\)', l)
            if not m:
                self.emit('Direction', l, depth, None, None, raw=True, fn=addr); continue
            name, a = m.group(1), [x.strip() for x in m.group(2).split(',')] if m.group(2) else []
            base = re.sub(r'^(?:x0\d\d|s1st|sc)_', '', name)
            if base in QUIET: self.stats['plumbing calls omitted'] += 1; continue
            if base in ('cutscene_start', 'actors_add'):
                v = _int(a[0]) if a else None
                rows = self.D.actor_list(self.row, v)
                nxt = 61 if base == 'cutscene_start' else max([61] + [i + 1 for i in list(self.cast) + list(self.room) if 61 <= i < 0x80])
                if base == 'cutscene_start': self.cast = {}
                for code, cond, x, z, ang in rows:
                    if code <= 59: aid = code
                    else: aid = nxt; nxt += 1
                    self.cast[aid] = (code, self.npc_name(code))
                self.emit('Direction', ('Cast: ' if base == 'cutscene_start' else 'Also present: ') +
                          '; '.join(people_text(self, rows)) if rows else f'{name}({", ".join(a)})', depth, None, None,
                          raw=not rows, call=name, args=', '.join(a), fn=addr)
                continue
            v = []
            for x in a:
                if x == '?': v.append(None)
                elif '.' in x:
                    try: v.append(int(round(float(x) * 65536)))
                    except ValueError: v.append(None)
                else: v.append(sval(_int(x)))
            fmt = DIRECTIONS.get(base)
            text = None
            if fmt is not None:
                try: text = fmt(self, v + [None] * 5)
                except Exception: text = None
            if text == '': continue
            self.emit('Direction', text if text else l, depth, None, None, raw=not text, call=name, args=', '.join(a),
                      fn=addr)

    def flush_exits(self, depth):
        """the scene changes the event asked for, as Transition rows where the event ends"""
        for e in self.exits:
            r = e['row']
            if e.get('exit') == 999:
                target, args = r.get('target', ''), r.get('args', '')
                sc = _int(target.split('.')[0]) if target else None
                text = f'-> {self.place_of(sc) if sc is not None else "?"} (scene {target.replace(".", ", entry ")})'
            else:
                text, target, args = e['text'], e['target'], e['args']
            cond = '' if e['depth'] <= depth else ' (when the branch above set it)'
            self.emit('Transition', f'When this ends {text}{cond}', depth, e['f'], e['off'], call='(scene change)',
                      args=args, target=target, raw=r.get('raw'))
        self.exits = []

    def argv(self, args, ctx):
        return [sval(const(a, ctx['env'])) for a in args]

    def call(self, name, args, depth, ctx, off, stmt_toks):
        f = ctx['func']
        v = self.argv(args, ctx)
        # the scene's own function (or one the file links in): read in place
        g = self.c.by_name.get(name)
        if g is None and name in self.c.addr and self.c.addr[name] in self.c.funcs: g = self.c.funcs[self.c.addr[name]]
        if name == '(computed)':
            e = args[0][1:] if args and args[0] and args[0][0].t == '*' else (args[0] if args else [])
            var = e[0].t if len(e) == 1 and e[0].k == 'i' else None
            cands = ctx['ptrs'].get(var, []) if var else []
            if len(set(cands)) > 1:                       # set in branches above: each one, as the branches chose
                for t in dict.fromkeys(cands):
                    g = self.c.funcs.get(t)
                    nm = g.name if g else REV.get(t, f'0x{t:08X}')
                    if g is None and self.canon(nm) in QUIET: continue
                    self.emit('Condition', f'Then, where {nm} was chosen above:', depth, f, off, call='(computed call)',
                              args=f'0x{t:08X}')
                    if g is not None and self.interesting(g):
                        ctx['msg'] = self.walk_func(g, [], depth + 1, ctx['stack'], ctx['msg'], ctx['x022'])
                    elif g is None:
                        self.call(nm, [], depth + 1, ctx, off, stmt_toks)
                return None
            t = const(e, ctx['env']) if e else None
            if t is not None and t in REV and t not in self.c.funcs:
                return self.call(REV[t], args[1:], depth, ctx, off, stmt_toks)
            g = self.c.funcs.get(t) if t is not None else None
            if g is None and t is not None and 0x02431200 <= t < 0x02431300:
                self.stats['plumbing calls omitted'] += 1; return None     # a ported scene's file load (SF3X thunk)
            tp = self.D.bridge.transplants.get(t) if g is None and t is not None and self.D.bridge is not None else None
            if tp:                                        # an S1 engine function the port copied to the cartridge:
                v = self.argv(args[1:], ctx)              # named by the disc's own module and address
                nm = f'{tp[0].lower()}_{tp[1]:08X}'
                self.emit('Direction', f'{nm}({", ".join(hx(x) if x is not None else "?" for x in v)})', depth, f, off,
                          raw=True, call=f'{tp[0]} 0x{tp[1]:08X} (the disc\'s engine)', addr=f'0x{tp[1]:08X}',
                          args=', '.join(hx(x) if x is not None else text_of(args[1:][i]) for i, x in enumerate(v)))
                return None
            if g is None:
                self.emit('Direction', f'(calls code through a pointer: {text_of(e) if e else "?"})', depth, f,
                          off, raw=True, call='(computed call)')
                return None
            v = self.argv(args[1:], ctx)
        if g is not None:
            if not self.interesting(g):
                self.stats['plain helpers not shown'] += 1; return None
            ctx['msg'] = self.walk_func(g, v, depth, ctx['stack'], ctx['msg'], ctx['x022'])
            return None
        if name == 'screenplay_note' and v and v[0] is not None:     # an SF3X code patch undone (CODE_PATCHES)
            self.emit('Note', PATCH_NOTES[v[0]], depth, f, off, call='(SF3X code patch: the disc\'s own code shown)')
            return None
        base = self.canon(name, ctx['x022'])
        if base in QUIET or re.search(r'(?i)file_load', base):     # (bank_s1_file_load, DM_FILE_LOAD: loads)
            self.stats['plumbing calls omitted'] += 1; return None
        if base == 'msg_set':
            ctx['msg'] = v[0] if v else None; return None
        if base in SAY:
            return self.say(base, name, v, depth, ctx, off)
        if base in ('msg_window', 'print_msg') and v and v[0] is not None and 0x100 <= self.dmsg(v[0])[0] < len(self.D.x5(self.row)):
            saved = ctx['msg']; ctx['msg'] = v[0]
            self.say('window', name, [-1] + v[1:], depth, ctx, off)
            ctx['msg'] = saved
            return None
        if base in ('cutscene_start', 'actors_add'):
            return self.cast_table(base, self.oa(v[0]) if v and v[0] is not None else None, depth, ctx, off, name)
        if base == 'set_talk' and v and v[0] is not None:   # its people go in the town block (Book.town)
            self.talk_sets.append(self.oa(v[0]))
        if base in ('flag_test', 'yes_no', 'ask_yes_no'):
            return None
        a = self.c.addr.get(name, SCENE_H.get(name))
        fmt = DIRECTIONS.get(base)
        text = None
        if fmt is not None:
            try: text = fmt(self, v)
            except Exception: text = None
        argt = ', '.join(hx(x) if x is not None else text_of(args[i]) for i, x in enumerate(v))
        flags = ''
        if base in ('flag_set', 'flag_clear') and v and v[0] is not None: flags = f'0x{v[0]:X}'
        if text is None:
            short = ', '.join(hx(x) if x is not None else '?' for x in v)    # C expressions only on the right
            self.emit('Direction', f'{name}({short})', depth, f, off, raw=True, call=name, args=argt,
                      addr=f'0x{a:08X}' if a else '', flags=flags)
        elif text:
            self.emit('Direction', text, depth, f, off, call=name, args=argt, addr=f'0x{a:08X}' if a else '', flags=flags)
        return None

    def say(self, base, name, v, depth, ctx, off):
        f = ctx['func']
        msg = ctx['msg']
        if msg is not None and msg < 0: msg = None        # a placeholder value: the real one is set at run time
        who = v[0] if v else None
        face = ''
        if base.startswith('say_face') and len(v) > 2: face = v[2]
        if base.startswith('say_at'): face = v[0]
        if base.startswith('say_at'): who_s = f'portrait {v[0]}' if v[0] is not None else '?'
        elif who is not None and (who & 0xFFFFFFFF) == 0xFFFFFFFF and face != '' and face is not None:
            who_s = f'portrait {face}'
        else:
            who_s = self.who(who)
        om, how = self.dmsg(msg) if msg is not None else (None, '')
        text = self.D.text(self.row, om) if om is not None else None
        n = self.seen_msgs[om]; self.seen_msgs[om] += 1
        self.emit('Line', text if text is not None else '(message not known: computed)', depth, f, off, who=who_s,
                  call=name, bank=self.x5, msg=f'0x{om:X}' if om is not None else '', repeat=n,
                  face=f'{face if face != "" else ""}' + (f' pflags 0x{v[1]:X}' if len(v) > 1 and v[1] is not None else ''),
                  args=', '.join(hx(x) for x in v) + (f'; C message 0x{msg:X}: {how}' if how else ''), mapped=how,
                  cmsg=msg, raw=text is None)
        if msg is not None: ctx['msg'] = msg + 1
        return None

    def dmsg(self, p):
        """the C's message id -> (the disc's own id, how it was mapped): S3's are its own; S1/S2/PD's C has the port
        bank's ids (Bridge.msg)"""
        if self.D.bridge is None or self.c is None: return p, ''
        return self.D.bridge.msg(self.x1, self.row, p)

    def cast_table(self, base, addr, depth, ctx, off, name):
        f = ctx['func']
        rows = self.D.actor_list(self.row, addr)
        if base == 'cutscene_start': self.cast = {}; nxt = 61
        else: nxt = max([61] + [i + 1 for i in list(self.cast) + list(self.room) if 61 <= i < 0x80])
        people, ids = [], []
        for (code, cond, x, z, ang), nm in zip(rows, self.labels([c for c, *_ in rows])):
            if code <= 59: aid = code
            else: aid = nxt; nxt += 1
            self.cast[aid] = (code, nm)
            ids.append(f'{aid}=0x{code & 0xFFFF:X}')
            if off_map(x, z): where = f'at ({fx_cell(x)},{fx_cell(z)}) (off-map until moved)'
            else: where = f'({fx_cell(x)},{fx_cell(z)}) faces {facing(ang)}'
            people.append(f'{nm} {where}' + cond_text(cond))
        verb = 'Cast' if base == 'cutscene_start' else 'Also present'
        text = f'{verb}: ' + ('; '.join(people) if people else f'(actor list 0x{addr:08X} not in the tables)' if addr
                              else '(actor list computed)')
        self.emit('Direction', text, depth, f, off, call=name, raw=not people,
                  args=(f'0x{addr:08X}' if addr else '?') + (f'; actor id=sprite: {", ".join(ids)}' if ids else ''))
        return None


def _flat(s):
    out = []
    if s is None: return out
    k = s[0]
    if k in ('expr', 'return'): out += s[1]
    elif k == 'if': out += s[1] + _flat(s[2]) + _flat(s[3])
    elif k == 'loop': out += s[2] + _flat(s[3])
    elif k == 'switch': out += s[1] + _flat(s[2])
    elif k == 'block':
        for x in s[1]: out += _flat(x)
    return out


# ----------------------------------------------------------------------------------------------- the wording
def _pos(sr, x, z): return f'({fx_cell(x)},{fx_cell(z)})'


def _set_pos(sr, v):
    if v[1] is not None and v[1] >= 0x10000000 or v[2] is not None and v[2] >= 0x10000000:
        return f'{sr.who(v[0])} leaves the shot (off the map)'
    return f'{sr.who(v[0])} stands at {_pos(sr, v[1], v[2])}'


def _speed(sr, v):
    s = v[1]
    if s is None: return f'{sr.who(v[0])} speed set'
    return f'{sr.who(v[0])} moves {"fast" if s >= 0x40000 else "slowly" if s < 0x20000 else "at walking pace"} ({s / 65536:g})'


def _anim(sr, v):
    """SCENE_API.md slot 36: 1 the idle (stepping in place), 2 walking, 3 a nod, 4 a head shake, 0 a still pose,
    5-9 the sprite sheet's own poses"""
    n = v[1]
    w = {0: 'holds still', 1: 'idles', 2: 'walk animation', 3: 'nods', 4: 'shakes head'}.get(n & 0x7F if n is not None else None)
    return f'{sr.who(v[0])} {w}' if w else f'{sr.who(v[0])} pose {n}'


def _sound(sr, v):
    n = v[0]
    if n is None: return 'Sound (computed)'
    if n == 0: return 'Music stops'
    if n == 0xF0: return 'Music fades out'
    if n <= 0xFF:
        t = sr.D.music.get(n)
        return f'Music: 0x{n:02X}' + (f' ({t})' if t else '')
    if n < 0x200: return f'Jingle 0x{n:X}'
    return f'Sound 0x{n:X}'


def _fade(kind):
    def f(sr, v):
        n = sr.fade
        return f'{kind}' + (f', {n}f' if n not in (None, 30) else '')
    return f


def _cam_move(sr, v):
    x, y, z, g = (v + [None] * 4)[:4]
    parts = []
    if x is not None and x != -1 and z is not None and z != -1: parts.append(f'to {_pos(sr, x, z)}')
    if y is not None and y != -1: parts.append(f'height {y / 65536:g}')
    return f'Camera {"glides" if g else "cuts"} ' + (' '.join(parts) or '(keeps its place)')


def _obj_move_frames(sr, v):
    x, y, z, n = (v + [None] * 5)[1:5]
    return f'Camera/object moves to {_pos(sr, x, z)}' + (f', {n}f' if n is not None else '')


def _give(sr, v): return f'The force receives the {sr.item(v[0])}'


def _give_to(sr, v): return f'{sr.who(v[2]) if len(v) > 2 else "someone"} receives the {sr.item(v[0])}'


DIRECTIONS = {
    'wait': lambda sr, v: f'Pause {v[0]}f',
    'wait_frames': lambda sr, v: f'Pause {v[0]}f',
    'actor_set_speed': _speed,
    'actor_walk_to': lambda sr, v: f'{sr.who(v[0])} -> {_pos(sr, v[1], v[2])}',
    'actor_wait_move': lambda sr, v: f'(waits for {sr.who(v[0])} to arrive)',
    'actor_set_pos': _set_pos,
    'actor_set_anim': _anim,
    'actor_wait_anim': lambda sr, v: f'(waits for {sr.who(v[0])}\'s gesture)',
    'actor_wait_anim_id': lambda sr, v: f'(waits for {sr.who(v[0])}\'s gesture {v[1]})',
    'actor_wait_script': lambda sr, v: f'(waits for {sr.who(v[0])}\'s move)',
    'actor_run_script': lambda sr, v: f'{sr.who(v[0])} performs move script 0x{v[1]:08X}',
    'actor_run_script_arg': lambda sr, v: f'{sr.who(v[0])} performs move script 0x{v[2]:08X} ({facing(v[1])})',
    'actor_run_script_tgt': lambda sr, v: f'{sr.who(v[0])} follows {sr.who((v[1] or 0) & 0xFF)} (script 0x{v[2]:08X})',
    'actor_stop': lambda sr, v: f'{sr.who(v[0])} stops',
    'actor_hop': lambda sr, v: f'{sr.who(v[0])} hops' + (f' ({v[1]})' if v[1] not in (None, 1) else ''),
    'actor_boing': lambda sr, v: f'{sr.who(v[0])} reacts (bounce x{v[1]})',
    'actor_turn_toward': lambda sr, v: f'{sr.who(v[0])} turns to {sr.who(v[1])}',
    'actors_face_each_other': lambda sr, v: f'{sr.who(v[0])} and {sr.who(v[1])} face each other',
    'actor_turn_to': lambda sr, v: f'{sr.who(v[0])} faces {facing(v[1])}',
    'actor_emote': lambda sr, v: f'{sr.who(v[0])}: balloon "{EMOTES.get(v[1], v[1])}"',
    'actor_balloon': lambda sr, v: f'{sr.who(v[0])}: balloon "{EMOTES.get(v[1], v[1])}"',
    'balloon': lambda sr, v: f'Balloon "{EMOTES.get(v[1], v[1]) if len(v) > 1 else "?"}"',
    'actor_vanish_fx': lambda sr, v: f'{sr.who(v[0])} vanishes (puff)',
    'actor_sprite_mode': lambda sr, v: f'{sr.who(v[0])} sprite mode {v[1]}',
    'actor_tint': lambda sr, v: f'{sr.who(v[0])} tinted' if not v[1] else f'{sr.who(v[0])} tint off',
    'tint_begin': lambda sr, v: 'Sprite tints on',
    'tint_end': lambda sr, v: 'Sprite tints off',
    'camera_follow': lambda sr, v: f'Camera {"follows" if v[1] else "snaps to"} {sr.who(v[0])}',
    'camera_move': _cam_move,
    'camera_wait': lambda sr, v: '(waits for the camera)',
    'camera_wait_rotate': lambda sr, v: '(waits for the camera to turn)',
    'camera_set_speed': lambda sr, v: f'Camera speed {v[0] / 65536:g}' if v[0] is not None else 'Camera speed set',
    'camera_reset_speed': lambda sr, v: 'Camera speed back to normal',
    'camera_rotate': lambda sr, v: f'Camera turns {deg(v[1])} (tilt {deg(v[0])}), {v[2]}f',
    'camera_yaw_to': lambda sr, v: f'Camera turns to {deg(v[0])}, {v[1]}f',
    'camrig_start': lambda sr, v: 'Camera rig on',
    'camrig_stop': lambda sr, v: 'Camera rig off',
    'camrig_bind': lambda sr, v: 'Camera rig set up',
    'obj_move_frames': _obj_move_frames,
    'obj_wait_move': lambda sr, v: '(waits for the camera/object)',
    'obj_set_pos3': lambda sr, v: f'Camera/object placed at {_pos(sr, v[1], v[3])}',
    'fade_color': lambda sr, v: f'Screen tint ({v[0]},{v[1]},{v[2]})' if any(v) else 'Screen tint off',
    'fade_color_ex': lambda sr, v: f'Screen tint ({v[2]},{v[3]},{v[4]}), {v[1]}f',
    'set_color_base': lambda sr, v: f'Fade-in colour ({v[0]},{v[1]},{v[2]})',
    'flash': lambda sr, v: 'Screen flash',
    'flash_wait': lambda sr, v: '(waits for the flash)',
    'fade_in': _fade('Fade in'),
    'fade_to_black': _fade('Fade to black'),
    'fade_white': _fade('Fade to white'),
    'fade_wait': lambda sr, v: '',
    'sound_cmd': _sound,
    'play_scene_music': lambda sr, v: 'Music: the scene\'s own',
    'flag_set': lambda sr, v: f'Flag 0x{v[0]:X} set',
    'flag_clear': lambda sr, v: f'Flag 0x{v[0]:X} cleared',
    'join_force': lambda sr, v: f'{sr.who(v[0])} joins the force',
    'force_join': lambda sr, v: f'{sr.who(v[0])} joins the force (quietly)',
    'give_item_force': _give,
    'give_item_to': _give_to,
    'give_item': lambda sr, v: f'{sr.who(v[0])} gets the {sr.item(v[1])} (quietly)',
    'remove_item': lambda sr, v: f'{sr.who(v[0])} loses an item',
    'force_heal': lambda sr, v: 'The force is healed',
    'set_talk': lambda sr, v: f'Townspeople\'s lines switch to talk table 0x{sr.oa(v[0]):08X}',
    'save_game': lambda sr, v: 'The save menu',
    'camera_shake': lambda sr, v: 'Screen shakes',
    'shake': lambda sr, v: 'Screen shakes',
    'portrait_open': lambda sr, v: f'{sr.who(v[0])}\'s portrait opens',
    'portrait_close': lambda sr, v: f'{sr.who(v[0])}\'s portrait closes',
    'portrait_forget': lambda sr, v: '',
    'windows_close_all': lambda sr, v: 'Windows close',
    'spotlight': lambda sr, v: 'Spotlight',
    'depot_add': lambda sr, v: f'The {sr.item(v[0])} goes to storage',
    'opening': lambda sr, v: 'Opening sequence',
    'new_game': lambda sr, v: 'New game set-up',
    'obj_move_to': lambda sr, v: f'Object moves to {_pos(sr, v[1], v[3])}',
    'obj_set_script': lambda sr, v: f'Object runs script 0x{v[1]:08X}',
    'obj_wait_script': lambda sr, v: '(waits for the object\'s script)',
    'obj_stop': lambda sr, v: 'Object stops',
    'msg_arg_set': lambda sr, v: f'(the next message\'s value {v[0]} = {hx(v[1])})',
    'set_class': lambda sr, v: f'{sr.who(v[0])}: class set to {hx(v[1])}',
    'level_to': lambda sr, v: f'{sr.who(v[0])} raised to level {v[1]}',
    'apply_pending_exp': lambda sr, v: '(experience applied)',
    'force_party_resize': lambda sr, v: '(the force\'s list updated)',
    'force_nibble_set': lambda sr, v: f'{sr.who(v[0])} moves to force group {v[1]}',
    'flagbyte_set': lambda sr, v: f'Story counter {hx(v[0])} = {v[1]}',
    'church_menu': lambda sr, v: 'The church menu opens',
    'church_close': lambda sr, v: '(the church closes)',
    'gold_win_open': lambda sr, v: 'The gold window opens',
    'force_unbench': lambda sr, v: f'{sr.who(v[0])} back in the active force',
    'force_bench': lambda sr, v: f'{sr.who(v[0])} benched',
    'force_set': lambda sr, v: f'{sr.who(v[0])} set in the force',
    'search_nothing': None, 'search_gold': None,
}
DIRECTIONS = {k: v for k, v in DIRECTIONS.items() if v is not None}


# ----------------------------------------------------------------------------------------------- a scene's rows
class Book:
    """every scene of one disc: its rows, its scripted scene changes, its talk blocks"""
    def __init__(self, tag):
        global SCENE_H
        if SCENE_H is None: SCENE_H = scene_h_addresses()
        if not REV: REV.update({a: n for n, a in SCENE_H.items() if not n.startswith('x012_')})
        self.tag = tag
        self.D = Disc(tag)
        self.src = {}
        self.stats = collections.Counter()
        self.talk_named = {}                              # X1 -> talk tables its code passes to set_talk

    def csrc(self, x1):
        """the scene file's C: S3's own; S1/S2/PD's is the port's files' (Bridge maps it to the disc's own)"""
        if self.tag != 'S3' and (self.D.bridge is None or not self.D.bridge.has(x1)): return None
        if x1 not in self.src:
            p = os.path.join(SRC_DIR.format(tag=self.tag), x1.replace('.BIN', '.c'))
            pt = CODE_PATCHES.get((self.tag, x1), ())
            self.src[x1] = CSrc(p, SCENE_H, pt) if os.path.exists(p) else None
            if self.src[x1] is not None:
                for k, n in self.src[x1].undone:
                    if n != 1: print(f'{self.tag} {x1}: code patch {k} matched {n} times in the C (expected once)', flush=True)
        return self.src[x1]

    def header(self, row):
        d = self.D.x1(row) or b''
        B = self.D.base(row)
        out, k = [], 0
        while 12 * k + 12 <= len(d):
            w = struct.unpack_from('>III', d, 12 * k)
            if w[0] == 0xD001402B: out.append((k, 'code', w[2]))
            elif B <= w[0] < B + len(d): out.append((k, 'data', w[0]))
            else: break
            k += 1
        return out

    def scene(self, row, first_of=None):
        """(rows, scripted targets) for scene-table row `row`"""
        D = self.D; r = D.rows[row]; x1 = r['x1_name']
        battle = bool(r['battle'])
        place = D.place(row)
        start = Row(type='Battle' if battle else 'Scene', depth=0, disc=self.tag, scene=row, x1=x1, x5=r['x5_name'],
                    event='', who='')
        mus = r['music']
        mt = D.music.get(mus)
        ents = D.entries.get(x1, [])
        present = []
        if not battle:
            for c, cond, x, z, ang in D.actor_list(row, D.header_slot(row, D.act_slot)):
                if c <= 59: present.append(D.names().get(c, f'character {c}') + f' ({fx_cell(x)},{fx_cell(z)})'
                                           + (' (off-map until moved)' if off_map(x, z) else '') + cond_text(cond))
        mine = [e for e in ents if str(row) in re.findall(r'\d+', e['rows'] or '')]
        st = START[self.tag]
        if st and st[0] == row: mine = [e for e in mine if _int(e['entry']) == st[1]] or mine
        lead = '' if battle else (f'  |  leader: {LEADER[self.tag]}' + (' at ' + '; '.join(
            f'entry {e["entry"]} ({_int(e["x"], 0) / 32 - 0.5:g},{_int(e["z"], 0) / 32 - 0.5:g}) faces {facing(_int(e["angle"], 0))}'
            for e in mine[:3]) + (f' (+{len(mine) - 3} more entries)' if len(mine) > 3 else '') if mine else ''))
        start['text'] = (f'{"BATTLE" if battle else "SCENE"} {row}: {place}' + f'  |  map {r["mpd_name"]}'
                         + f'  |  music 0x{mus:02X}' + (f' ({mt})' if mt else '') + lead
                         + (f'  |  characters placed: {", ".join(present)}' if present else ''))
        start['files'] = f'{x1} / {r["x5_name"]} / {r["mpd_name"]} / {r["chr_name"]}'
        start['entry'] = '; '.join(f'{e["entry"]}: ({_int(e["x"], 0) / 32 - 0.5:g},{_int(e["z"], 0) / 32 - 0.5:g}) '
                                   f'{facing(_int(e["angle"], 0))}' + ('' if e['flag'] == '0xFFFF' else f' flag {e["flag"]}')
                                   for e in ents if str(row) in re.findall(r'\d+', e['rows'] or ''))
        start['args'] = f'location {r["location"]}, battle 0x{r["battle"]:X}, mode {r["mode"]}'
        start['place'] = place
        rows = [start]
        if first_of is not None:
            start['text'] += f'  |  same code and text as scene {first_of} (its rows are there)'
            return rows, [], None
        c = self.csrc(x1)
        sr = SceneReader(D, row, c, battle)
        if battle:
            try:
                import server
                tabs = server.battle_info_tables(D.x1(row), None if self.tag == 'S3' else self.tag)
                sr.monsters = [s['id'] for s in (tabs[0]['slots'] if tabs else []) if s['id'] >= 0]
            except Exception:
                sr.monsters = []
        hdr = self.header(row)
        hooks = BATTLE_HOOKS if battle else {D.start_slot: 'On entering'}
        shift = 1 if (x1 == 'X1BTL99.BIN' or self.tag == 'S1') and battle else 0
        for k, kind, a in hdr:
            title = hooks.get(k + shift)
            if kind != 'code' or title is None: continue
            if c is None: continue                        # no C for this scene file (below)
            f = c.funcs.get(D.cport(x1, a))
            if f is None:
                sr.emit('Event', f'{title}: its code at 0x{a:08X} is not in the decomp C yet (not read; its lines are '
                        f'among the bank\'s other lines)', 1, None, None, raw=True, args=f'0x{a:08X}')
                sr.stats['events whose code is not in C'] += 1
                continue
            if not sr.interesting(f): continue
            sr.event = title
            sr.emit('Event', title + ':', 1, f, None, call=f.name, addr=f'0x{a:08X}')
            n0 = len(sr.rows)
            sr.walk_func(f, [], 2, (), None, x022ctx=not battle)
            sr.flush_exits(2)
            if len(sr.rows) == n0: sr.rows.pop()
        # step-on, examine and door events (the header's talk table entries with code)
        for key, cond, act in ([] if battle else D.talk_list(row, D.header_slot(row, 1))):
            kind = (key >> 16) & 0xF
            if kind not in (1, 2, 3, 0xB): continue
            if c is None:
                if not D.base(row) <= act < D.base(row) + len(D.x1(row) or b''): continue
                what = {1: 'using door', 2: 'stepping on cell', 3: 'examining spot', 0xB: 'event'}[kind]
                sr.emit('Event', f'When {what} {key & 0xFFFF}' + cond_text(cond) + ': its code at 0x' + f'{act:08X}',
                        1, None, None, flags=cond_flag(cond), args=f'0x{act:08X}', raw=True)
                continue
            f = c.funcs.get(D.cport(x1, act))
            if f is None or not sr.interesting(f): continue
            what = {1: 'using door', 2: 'stepping on cell', 3: 'examining spot', 0xB: 'event'}[kind]
            sr.event = f'{what} {key & 0xFFFF}'
            sr.emit('Event', f'When {what} {key & 0xFFFF}' + cond_text(cond) + ':', 1, f, None,
                    flags=cond_flag(cond), call=f.name, addr=f'0x{act:08X}')
            sr.walk_func(f, [], 2, (), None)
            sr.flush_exits(2)
        if c is None:
            sr.rows.insert(0, Row(type='Direction', depth=1, text=NOTE_NO_C, raw=True, disc=self.tag, scene=row, x1=x1,
                                  x5=r['x5_name'], event=''))
        rows += sr.resolve(sr.rows)
        # the walkable exits
        ws = D.warps.get(row, [])
        if ws:
            rows.append(Row(type='Event', depth=1, text='Exits:', disc=self.tag, scene=row, x1=x1, event='exits'))
            for w in ws:
                sc, en, g = _int(w['scene']), _int(w['entry']), _int(w['guard'], 0xFFF)
                rows.append(Row(type='Transition', depth=2, disc=self.tag, scene=row, x1=x1, event='exits',
                                text=f'Exit {w["exit"]} -> {D.place(sc)} (scene {sc}, entry {en})'
                                     + ('' if g == 0xFFF else f', unless flag 0x{g:X} is set'),
                                call='(warp)', args=f'warp {w["index"]}, section {w["section"]}', target=f'{sc}.{en}',
                                flags='' if g == 0xFFF else f'0x{g:X}'))
        self.stats.update(sr.stats)
        for a in sr.talk_sets: self.talk_named.setdefault(x1, []).append(a)
        return rows, sr.targets, sr

    def town(self, row):
        """the talk block of a scene file: each talk table (the header's, those events set), per person, in order"""
        D = self.D; r = D.rows[row]; x1 = r['x1_name']
        c = self.csrc(x1)
        sr = SceneReader(D, row, c, False)
        d = D.x1(row) or b''; B = D.base(row); ns = len(D.x5(row))
        hdr = D.header_slot(row, 1)
        lists = [(hdr, 'when the scene loads', D.talk_list(row, hdr))] if hdr else []
        try:
            import dialogue_sheet
            import outline
            outline.B = B
            for a, recs in dialogue_sheet.find_talk_tables(d, ns):
                if hdr is None or a != hdr:
                    lists.append((a, 'chosen by an event or the story stage', recs))
        except Exception as e:
            print(f'{self.tag} {x1}: talk tables not scanned ({e})', flush=True)
        for a in dict.fromkeys(self.talk_named.get(x1, [])):  # the tables the scene's code switches to (set_talk)
            if a not in [l for l, _, _ in lists]:
                recs = D.talk_list(row, a)
                if recs: lists.append((a, 'set by the scene\'s code: "Townspeople\'s lines switch to ..." above', recs))
        out = []
        for lst, src, recs in lists:
            people = [(k, cd, ac) for k, cd, ac in recs if (k >> 16) & 0xFFF in (0, 0x13)]
            if not people: continue
            sr.rows = []
            sr.emit('Talk', f'Townspeople ({src}; table 0x{lst:08X})', 1, None, None, call='(talk table)', args=f'0x{lst:08X}')
            for key, cond, act in people:
                who = key & 0xFFFF; cnd = cond_text(cond)
                if (key >> 16) & 0xFFF == 0x13:
                    what = f'{act & 0xFFFF} gold' if act >> 24 == 2 else f'the {sr.item(act & 0xFFFF, disc=True)}'
                    sr.emit('Talk', f'Chest {who}: {what}' + cnd, 2, None, None, flags=cond_flag(cond), call='(chest)',
                            args=f'0x{act:08X}')
                    continue
                name = sr.who(who, disc=True)
                sr.event = f'talk to {name}'
                if B <= act < B + len(d):
                    f = c.funcs.get(D.cport(x1, act)) if c is not None else None
                    sr.emit('Talk', f'{name}{cnd}:', 2, f, None, flags=cond_flag(cond), call=f.name if f else '',
                            args=f'0x{act:08X}')
                    if c is None:
                        sr.emit('Direction', f'(talk handler code at 0x{act:08X}: not read on this disc; its lines are '
                                f'in the text-bank list)', 3, None, None, raw=True); continue
                    if f is not None: sr.walk_func(f, [], 3, (), None); sr.flush_exits(3)
                    else: sr.emit('Direction', f'(talk handler 0x{act:08X}: no C)', 3, None, None, raw=True)
                elif 0x100 <= act < ns:
                    sr.emit('Talk', f'{name}{cnd}:', 2, None, None, flags=cond_flag(cond), args=f'0x{act:X}')
                    sr.emit('Line', D.text(row, act) or '?', 3, None, None, who=name, bank=r['x5_name'], msg=f'0x{act:X}',
                            call='(talk table message)', repeat=sr.seen_msgs[act])
                    sr.seen_msgs[act] += 1
            out += sr.rows
        self.stats.update(sr.stats)
        return sr.resolve(out)


def off_map(x, z):
    """a placement outside the map (scenes park actors there until a cutscene moves them in)"""
    return x < 0 or z < 0 or x >= 0x8000000 or z >= 0x8000000


def people_text(sr, rows):
    out = []
    for code, cond, x, z, ang in rows:
        where = (f'at ({fx_cell(x)},{fx_cell(z)}) (off-map until moved)' if off_map(x, z)
                 else f'({fx_cell(x)},{fx_cell(z)}) faces {facing(ang)}')
        out.append(f'{sr.npc_name(code)} {where}' + cond_text(cond))
    return out


def cond_text(c):
    c = _int(c, 0xFFFF)
    if c == 0xFFFF: return ''
    return f' (while flag 0x{c & 0xFFF:X} is set)' if c & 0x1000 else f' (while flag 0x{c:X} is clear)'


def cond_flag(c):
    c = _int(c, 0xFFFF)
    return '' if c == 0xFFFF else f'0x{c & 0xFFF:X}'


SPEAKER_HEAD = re.compile(r'^(?:\{000[89ABCF]\}\{[0-9A-F]{4}\})*(?:\{0011\}\{([0-9A-F]{4})\}|(\{0010\})|([A-Za-z][^{}:\n]{0,23})):'
                          r'\{0007\}')


def speaker_in_text(enc, names):
    """S2's (and S1's) lines name their speaker in a heading ({fmt 09:0004}{fmt 08:0006}{Name}:{lay 07}, at each
    change of speaker): the name, or None"""
    m = SPEAKER_HEAD.match(enc or '')
    if not m: return None
    if m.group(1): c = int(m.group(1), 16) - 1; return names.get(c, f'character {c}')
    if m.group(2): return '{Leader}'
    return m.group(3).strip()


def unknown_speaker(w):
    """no speaker, or only a number for one: the line's own heading may name it"""
    return (not w or w in ('?', 'someone', '(no one)') or re.match(r'(actor|portrait|character) \d+$', w) is not None
            or re.match(r'NPC \(sprite 0x[0-9A-F]+\)( [A-Z])?$', w) is not None)


# ----------------------------------------------------------------------------------------------- story order
def is_debug(D, row):
    p = D.place(row); r = D.rows[row]
    return (p.startswith('(') or p in ('?', 'COMPLETE') or 'Test' in p or r['x1_name'] in ('X1SAMPLE.BIN', 'X1SHOP_T.BIN',
                                                                                         'X1BTL99.BIN'))


def battles_of(D):
    return [r['row'] for r in D.rows if r['battle'] and not is_debug(D, r['row'])]


def story_order(book, targets):
    """the scene rows in the order the story first reaches them: from the new game's start, scripted scene changes
    first, then the walkable exits, depth first; battles only in their table order (each the next one), so the
    places behind a battle come after it. Rows it never reaches come last (boot, debug, unused)."""
    D = book.D
    bl = battles_of(D)
    if START[book.tag] is None:
        return [r['row'] for r in D.rows if not is_debug(D, r['row'])], [r['row'] for r in D.rows if is_debug(D, r['row'])]
    order, seen = [], set()
    k = 0

    def edges(row):
        out = [s for s, _ in targets.get(row, []) if s is not None]
        out += [_int(w['scene']) for w in D.warps.get(row, [])]
        return [s for s in out if s is not None and 0 <= s < len(D.rows)]

    pending = []
    def dfs(row):
        nonlocal k
        stack = [row]
        while stack:
            x = stack.pop()
            if x in seen: continue
            if D.rows[x]['battle'] and x in bl:
                i = bl.index(x)
                if i > k: pending.append(x); continue
                if i == k: k += 1
            seen.add(x); order.append(x)
            stack.extend(reversed([s for s in edges(x) if s not in seen]))
    dfs(START[book.tag][0])
    while k < len(bl):
        b = bl[k]
        if b in seen: k += 1; continue
        dfs(b)
        for p in list(pending):                          # a battle reached early, now its turn
            if p not in seen and bl.index(p) <= k:
                pending.remove(p); dfs(p)
    rest = [r['row'] for r in D.rows if r['row'] not in seen]
    # rows sharing a file with a placed row go with it
    out_rest = []
    for x in rest:
        same = [y for y in order if D.rows[y]['x1_name'] == D.rows[x]['x1_name']]
        if same and not is_debug(D, x): order.insert(order.index(same[-1]) + 1, x)
        else: out_rest.append(x)
    return order, out_rest


# ----------------------------------------------------------------------------------------------- workbook
COLS = [  # (header, width, machine)
    ('Scene', 18, False), ('Type', 11, False), ('Who', 16, False), ('Text / direction', 80, False), ('Notes', 24, False),
    ('Literal names', 14, False),
    ('Row id', 22, True), ('Disc', 5, True), ('Scene row', 6, True), ('Event', 18, True), ('Call', 22, True),
    ('Arguments', 28, True), ('Bank', 13, True), ('Msg', 7, True), ('Encoded', 40, True), ('Portrait', 12, True), ('Flags', 9, True),
    ('Target', 10, True), ('Files', 30, True), ('Entry points', 30, True), ('Function', 11, True), ('Depth', 5, True),
    ('Source', 22, True)]
FILLS = {'Section': '1F2937', 'Scene': 'DCE6F2', 'Battle': 'F4CCCC', 'Event': 'EDEDED', 'Line': None,
         'Direction': 'F7F7F7', 'Condition': 'FFF2CC', 'Choice': 'FCE4D6', 'Transition': 'E2EFDA', 'Talk': 'E4DFEC',
         'Hand-over': 'F8CBAD', 'Step': 'BDD7EE', 'Note': 'FFFFFF'}
# a column's row key (the plan sheet's extra columns use their header in lower case: 'Plays' -> r['plays'])
COL_KEYS = {'Scene': 'place', 'Type': 'type', 'Who': 'who', 'Text / direction': 'text', 'Notes': 'notes',
            'Literal names': 'literal', 'Row id': 'rowid', 'Disc': 'disc', 'Scene row': 'scene', 'Event': 'event',
            'Call': 'call', 'Arguments': 'args', 'Bank': 'bank', 'Msg': 'msg', 'Encoded': 'encoded', 'Portrait': 'face',
            'Flags': 'flags', 'Target': 'target', 'Files': 'files', 'Entry points': 'entry', 'Function': 'fn',
            'Depth': 'depth', 'Source': 'src'}
WRAP = {'Scene', 'Who', 'Notes', 'Literal names', 'Plays'}


def cell_value(h, r):
    k = COL_KEYS.get(h, h.lower())
    if k == 'bank': return (r.get('bank') or '').replace('.BIN', '')
    if k == 'fn': return f'0x{r["fn"]:08X}' if r.get('fn') is not None else ''
    return r.get(k, '')


class Sheet:
    """rows for one tab, with stable ids"""
    def __init__(self):
        self.rows, self.ids = [], collections.Counter()
        self.cov = collections.Counter()
        self.disc = collections.Counter()                 # (disc, what) -> count: the per-disc coverage
        self.fn_n = collections.Counter()

    def add(self, r, place=''):
        typ = r.get('type')
        if typ == 'Line':
            rid = f'{r.get("disc")}:{(r.get("bank") or "").replace(".BIN", "")}:{r.get("msg") or "?"}'
        elif typ in ('Scene', 'Battle'):
            rid = f'{r.get("disc")}:scene{r.get("scene")}'
        elif r.get('fn') is not None:                    # the function and the row's place among its rows
            key = (r.get('disc'), r.get('scene'), r['fn'])
            self.fn_n[key] += 1
            rid = f'{r.get("disc")}:{(r.get("x1") or "").replace(".BIN", "")}:{r["fn"] & 0xFFFFF:05X}.{self.fn_n[key]}'
        else:
            rid = f'{r.get("disc", "")}:{(r.get("x1") or "").replace(".BIN", "")}:{typ}'
        self.ids[rid] += 1
        if self.ids[rid] > 1: rid += f'~{self.ids[rid]}'
        r['rowid'] = rid
        r.setdefault('place', place)
        self.rows.append(r)
        d = r.get('disc') or ''
        if typ == 'Line':
            self.cov['lines'] += 1; self.cov['lines unknown'] += bool(r.get('raw'))
            self.disc[(d, 'lines')] += 1
            if r.get('mapped'):
                self.cov['lines mapped ' + r['mapped']] += 1
                if r['mapped'] in ('kept', 'not mapped'): self.disc[(d, 'lines ' + r['mapped'])] += 1
            if r.get('who_from'): self.cov['speakers from the text'] += 1
        elif typ == 'Direction':
            self.cov['directions'] += 1; self.cov['directions raw' if r.get('raw') else 'directions readable'] += 1
            self.disc[(d, 'directions raw' if r.get('raw') else 'directions readable')] += 1
        elif typ == 'Condition':
            self.cov['conditions'] += 1; self.cov['conditions raw' if r.get('raw') else 'conditions readable'] += 1
        elif typ in ('Scene', 'Battle'): self.cov['scenes'] += 1


def write_book(path, title, tabs, about, coverage, cols=None, fills=None):
    """the workbook; `cols` (default COLS) and `fills` (default FILLS) let the plan sheet add its columns and row
    types. A row whose 'plays' is 'skip' is struck through in grey, '?' (not decided) in orange italics"""
    from openpyxl import Workbook
    from openpyxl.styles import Font, Alignment, PatternFill, Border, Side
    from openpyxl.utils import get_column_letter
    cols = cols or COLS
    fill_map = fills or FILLS
    jtext = [h for h, _, _ in cols].index('Text / direction') + 1
    wb = Workbook()
    A = wb.active; A.title = 'About'
    for name, sheet in tabs:
        ws = wb.create_sheet(name)
        nread = sum(1 for _, _, m in cols if not m)
        for j, (h, w, m) in enumerate(cols, start=1):
            c = ws.cell(1, j, h)
            c.font = Font(name='Arial', bold=True, color='FFFFFF', size=10)
            c.fill = PatternFill('solid', start_color='595959' if m else '1F4E79')
            c.alignment = Alignment(vertical='center', wrap_text=True)
            ws.column_dimensions[get_column_letter(j)].width = w
        thick = Side(style='medium', color='1F4E79')
        ws.column_dimensions.group(get_column_letter(nread + 1), get_column_letter(len(cols)), outline_level=1, hidden=False)
        ws.sheet_properties.outlinePr.summaryRight = False
        fonts = {}
        fills = {k: PatternFill('solid', start_color=v) for k, v in fill_map.items() if v}
        mfont = Font(name='Arial', size=8, color='595959')
        for i, r in enumerate(sheet.rows, start=2):
            typ = r.get('type', '')
            for j, (h, _, _) in enumerate(cols, start=1):
                v = cell_value(h, r)
                if v is None: v = ''
                if isinstance(v, str) and v.startswith('='): v = "'" + v
                ws.cell(i, j, v)
            plays = r.get('plays') or ''
            key = (typ, bool(r.get('raw')), plays)
            if key not in fonts:
                if typ in ('Scene', 'Battle', 'Hand-over', 'Step', 'Chapter end'): f = dict(size=10, bold=True)
                elif typ == 'Section': f = dict(size=12, bold=True, color='FFFFFF')
                elif typ == 'Direction': f = dict(size=9, italic=True, color='A0522D' if r.get('raw') else '7F7F7F')
                elif typ in ('Condition', 'Choice', 'Event'): f = dict(size=10, italic=typ == 'Event',
                                                                       color='7F6000' if typ == 'Condition' else '000000')
                elif typ == 'Transition': f = dict(size=10, color='375623')
                else: f = dict(size=10)
                if plays == 'skip': f.update(color='A6A6A6', strike=True, bold=False)
                elif plays == '?': f.update(color='C55A11', italic=True)
                fonts[key] = Font(name='Arial', **f)
            fnt = fonts[key]
            fill = fills.get(typ) if plays != 'skip' else None
            ind = min(int(r.get('depth') or 0), 15)
            for j, (h, _, _) in enumerate(cols, start=1):
                c = ws.cell(i, j)
                c.font = fnt if j <= nread else mfont
                if fill is not None and (j <= nread or typ in ('Section',)): c.fill = fill
                if j == jtext: c.alignment = Alignment(wrap_text=True, vertical='top', indent=ind)
                elif h in WRAP: c.alignment = Alignment(wrap_text=True, vertical='top')
                else: c.alignment = Alignment(vertical='top')
                if j == nread + 1: c.border = Border(left=thick)
        ws.freeze_panes = f'{get_column_letter(jtext + 1)}2'
        ws.auto_filter.ref = f'A1:{get_column_letter(len(cols))}{max(2, ws.max_row)}'
        ws.cell(1, nread + 1).border = Border(left=thick)
    A['A1'] = title; A['A1'].font = Font(name='Arial', bold=True, size=14)
    i = 3
    for k, v in about:
        A.cell(i, 1, k).font = Font(name='Arial', bold=True); A.cell(i, 2, v).font = Font(name='Arial')
        A.cell(i, 2).alignment = Alignment(wrap_text=True, vertical='top'); A.cell(i, 1).alignment = Alignment(vertical='top')
        i += 1
    i += 1
    A.cell(i, 1, 'Coverage').font = Font(name='Arial', bold=True, size=12); i += 1
    for k, v in coverage:
        A.cell(i, 1, k).font = Font(name='Arial'); A.cell(i, 2, v).font = Font(name='Arial'); i += 1
    A.cell(i + 1, 1, 'Row colours').font = Font(name='Arial', bold=True, size=12)
    for j, (k, v) in enumerate(fill_map.items(), start=i + 2):
        c = A.cell(j, 1, k); c.font = Font(name='Arial', color='FFFFFF' if k == 'Section' else '000000')
        if v: c.fill = PatternFill('solid', start_color=v)
    A.column_dimensions['A'].width = 26; A.column_dimensions['B'].width = 120
    os.makedirs(os.path.dirname(path), exist_ok=True)
    try:
        wb.save(path)
    except PermissionError:                               # open in Excel: beside it
        path = path[:-5] + '_new.xlsx'; wb.save(path)
    print('wrote', path, flush=True)


ABOUT = [
    ('What', 'Every scene in story order as rows: a scene or battle starts (place, map, music, files), dialogue lines '
             '(who says what), stage directions (muted rows, minimal wording), conditions and choices (the rows under '
             'them indented), scene changes, battles with their in-battle events, and each town\'s people (what they say '
             'per story stage). Generated from the player\'s own discs and the scene C by tools/text/screenplay_sheet.py '
             '(docs/SCREENPLAY.md). Regenerate it rather than editing the machine columns.'),
    ('Read from', 'The player\'s own translated discs, raw (x5lib.DISCS: S1 MK-81383_V1.001, S2 GS-9188_V2.000, S3 '
                  'GS-9203_V1.001, PD 6106979_V1.000): each scene file (X1) and text bank (X5) in its disc\'s own layout; '
                  'the scene table, entry points and exits from the data tables (Work/data/<disc>, read from the same discs); '
                  'the scene logic from the decomp\'s scene C (Work/decomp_build/<disc>/scenes/src). S1, S2 and PD\'s C '
                  'is the original scenes\' logic retargeted to S3\'s engine (the code of the port\'s files): its '
                  'addresses and message ids are mapped back to the disc\'s own, every line checked by comparing the '
                  'texts (Arguments: "C message ...: checked"); SF3X\'s code patches are undone (a Note row says what '
                  'SF3X changes). Text, names and tables are never taken from the port. docs/SCREENPLAY.md has the '
                  'details.'),
    ('Names in the text', '{Medion}: a name code, it follows the builder\'s renames (keyed to the character id); '
                          '{Leader}: the force leader\'s name. A name in plain letters is fixed text: Literal names lists '
                          'them per line, to turn into codes if they should follow renames. {item}, {number}, {place}... '
                          'are values the game fills in; {fmt 09:0004}, {lay 07}, {pause} are the bank\'s format, layout '
                          'and pause codes, kept so a line round-trips. Encoded (right) is the exact message as stored.'),
    ('Place names', 'Each scene\'s place is the disc\'s own place-name text (S1 0x593, S2 0x1E5, S3 0x20A, PD 0x20B + the '
                    'scene row; S3 its scene\'s bank): S1\'s list is the one its debug scene select shows. A "*" is part '
                    'of that text, not added here: S1 writes it after the names of its movie, logo, ending and opening '
                    'cutscenes ("Opening 2*") and before its shrines and ruins ("*Blue Ruins"); the game does not say '
                    'what it marks.'),
    ('Actors with one name', 'People the game gives the same name (two "Young Man" NPCs) get a letter in the order of '
                             'the scene\'s actor lists: the first "Young Man" of a list is "Young Man A" everywhere in '
                             'that scene, the second "Young Man B" (in Who, directions and the Cast rows). The actor ids '
                             'stay in the machine columns (Arguments; a Cast row lists actor id=sprite).'),
    ('Readable columns', 'Scene (place), Type, Who, Text / direction, Notes (yours), Literal names. The text is indented by depth: rows '
                         'under a condition or choice are one step in.'),
    ('Machine columns', 'Grouped (the [-] above column G collapses them). Row id: stable (disc:bank:message for lines, '
                        'disc:file:function:line for the rest), to diff an edited copy against the generated one. '
                        'Scene row (the scene table\'s), Event (the header slot or talk entry the row belongs to), Call (the '
                        'engine call, SCENE_API.md names) and its Arguments, Bank + Msg (the text bank and message id: what '
                        'the builder ships), Portrait (face id, portrait flags), Flags (flag ids tested, set or cleared), '
                        'Target (scene.entry a change goes to), Files and Entry points (on scene rows), Function (the C '
                        'function\'s address), Depth, Source (the build\'s C file and line).'),
    ('Directions', 'Positions are map cells (x,z), as the .sfs scripts write them; facing N/E/S/W (N is +z, up the map). '
                   '"->" is a walk. A row in brown italics is a call the generator has no wording for: the engine call and '
                   'its arguments as they are.'),
    ('Branches', 'A scene appears once, at its first visit, with every branch: the conditions say which part plays when '
                 '(flags, the entry it is arrived by, a Yes/No answer). Calls into the scene\'s own functions are read in '
                 'place.'),
    ('Limits', 'Only what the code shows: per-frame tasks and object scripts are named, not described; speakers of '
               'computed actor ids show as "actor N"; a message chosen at run time shows as "(message not known)".'),
]


# ----------------------------------------------------------------------------------------------- whole discs
class DiscRun:
    def __init__(self, tag):
        self.book = Book(tag)
        self.D = self.book.D
        self.scene_rows, self.targets, self.town_rows = {}, {}, {}
        firsts = {}
        for r in self.D.rows:
            key = (r['x1_name'], r['x5_name'])
            first = firsts.setdefault(key, r['row'])
            try:
                rows, tg, _ = self.book.scene(r['row'], None if first == r['row'] else first)
            except Exception as e:
                print(f'{tag} scene {r["row"]}: {type(e).__name__}: {e}', flush=True)
                rows, tg = [Row(type='Scene', depth=0, disc=tag, scene=r['row'], x1=r['x1_name'],
                                text=f'SCENE {r["row"]}: {self.D.place(r["row"])} (not read: {type(e).__name__}: {e})')], []
            self.scene_rows[r['row']] = rows
            self.targets[r['row']] = tg
            if first == r['row'] and not r['battle']:
                try:
                    self.town_rows[r['row']] = self.book.town(r['row'])
                except Exception as e:
                    print(f'{tag} town {r["row"]}: {type(e).__name__}: {e}', flush=True)
                    self.town_rows[r['row']] = []
        self.order, self.rest = story_order(self.book, self.targets)
        self.extra = self.bank_rest()
        names = self.D.names()
        for rows in list(self.scene_rows.values()) + list(self.town_rows.values()) + list(self.extra.values()):
            for r in rows:
                if r.get('type') == 'Line' and r.get('msg') and r.get('scene') is not None:
                    try: r['encoded'] = self.D.encoded(r['scene'], int(r['msg'], 16))
                    except ValueError: continue
                    r['literal'] = literal_names(r.get('text'), names)
                    if unknown_speaker(r.get('who')):        # S2 (and S1) lines name their speaker
                        w = speaker_in_text(r['encoded'], names)
                        if w: r['who'] = w; r['who_from'] = 'text'

    def bank_key(self, row):
        D = self.D
        return D.S.row(row, BANKNO[D.tag])['x5'] if D.port else D.rows[row]['x5_name']

    def bank_rest(self):
        """{first row using a bank: [Line rows]}: the bank's dialogue no scene's code reached (shops' and the
        church's blocks, messages chosen at run time, lines no event uses), in id order"""
        D = self.D
        reached = collections.defaultdict(set)
        for rows in list(self.scene_rows.values()) + list(self.town_rows.values()):
            for r in rows:
                if r.get('type') == 'Line' and r.get('msg') and r.get('scene') is not None:
                    try: reached[self.bank_key(r['scene'])].add(int(r['msg'], 16))
                    except ValueError: pass
        out, done = {}, set()
        try:
            import dialogue_sheet
        except Exception:
            dialogue_sheet = None
        with_c = {self.bank_key(r['row']) for r in D.rows if self.book.csrc(r['x1_name']) is not None}
        for r in D.rows:
            row = r['row']; key = self.bank_key(row)
            if key in done: continue
            done.add(key)
            s = D.x5(row)
            if D.tag != 'S3' or dialogue_sheet is None: ds = min(DSTART[D.tag][1 if r['battle'] else 0], len(s))
            else: ds = dialogue_sheet.x5_dialogue_start(0, r['x5_name'], type('X', (), {'strings': s})(), bool(r['battle']))
            rows = []
            for i in range(ds, len(s)):
                if i in reached[key]: continue
                t = D.text(row, i)
                if not t: continue
                rows.append(Row(type='Line', depth=2, disc=D.tag, scene=row, x1=r['x1_name'], x5=r['x5_name'], who='',
                                text=t, bank=r['x5_name'], msg=f'0x{i:X}', event='bank lines not reached',
                                call='(text bank)'))
            if rows:
                rows.insert(0, Row(type='Event', depth=1, disc=D.tag, scene=row, x1=r['x1_name'], event='bank lines not reached',
                                   text=(f'Other lines of the text bank {r["x5_name"]} (no code read reaches them: shop and '
                                         f'church blocks, messages chosen at run time, unused lines):') if key in with_c else
                                   f'The lines of the text bank {r["x5_name"]} in id order (the talk-table lines above '
                                   f'left out; speakers as the text names them):'))
                out[row] = rows
        return out

    def town_after(self, order):
        """{row: [rows whose talk block goes after it]}: a scene's people after the scene, or after the battle its
        own code goes to when that battle comes later (the player has control there only after it)"""
        pos = {x: i for i, x in enumerate(order)}
        out = collections.defaultdict(list)
        for x in order:
            if not self.town_rows.get(x): continue
            at = x
            for s, _ in self.targets.get(x, []):
                if s in pos and self.D.rows[s]['battle'] and pos[s] > pos[at]: at = s; break
            out[at].append(x)
        return out

    def emit_scene(self, sheet, x):
        place = self.D.place(x)
        for r in self.scene_rows.get(x, []): sheet.add(r, place)
        for r in self.extra.get(x, []): sheet.add(r, place)

    def emit_town(self, sheet, x):
        rows = self.town_rows.get(x) or []
        if not rows: return
        place = self.D.place(x)
        sheet.add(Row(type='Talk', depth=0, disc=self.D.tag, scene=x, x1=self.D.rows[x]['x1_name'],
                      text=f'TOWN: the people of {place} (scene {x})'), place)
        for r in rows: sheet.add(r, place)


def unmapped_about(sh):
    """About rows: every line of the sheet whose message id (the C's, S1/S2/PD) was not checked against the disc's
    text (Bridge.msg): 'not mapped' and 'kept' (a shared-range id the port left as it was)"""
    bad = [r for r in sh.rows if r.get('type') == 'Line' and r.get('mapped') in ('not mapped', 'kept')]
    if not bad: return [('Message ids', 'Every line read from the S1/S2/PD scene C maps to its disc\'s own message, '
                                        'checked by comparing the texts.')] if any(r.get('mapped') for r in sh.rows) else []
    out = [('Message ids not mapped', f'{len(bad)} lines read from the C whose message id is not checked by text (below). '
                                      '"kept": a shared-range id the port left as it was, so the code\'s id is the disc\'s '
                                      'own message (shown); the port bank has S3\'s message there, so the texts cannot be '
                                      'compared. "not mapped": the id by the bank\'s shift shows a different text and the '
                                      'port\'s text is not in the disc\'s bank once; the line is shown with that id.')]
    for r in bad:
        out.append((f'  {r.get("disc")} scene {r.get("scene")}', f'{r.get("x1")} {r.get("event")}: C message '
                    f'0x{r["cmsg"]:X} -> {(r.get("bank") or "").replace(".BIN", "")} {r.get("msg")} ({r["mapped"]}): '
                    + (r.get('text') or '').replace('\n', ' ')[:80]))
    return out


def disc_book(tag, path=None):
    run = DiscRun(tag)
    sh = Sheet()
    D = run.D
    sh.add(Row(type='Section', depth=0, disc=tag, text=f'{SCENARIO[tag]}: story order from the new game\'s start'))
    ta = run.town_after(run.order)
    for x in run.order:
        run.emit_scene(sh, x)
        for t in ta.get(x, []): run.emit_town(sh, t)
    sh.add(Row(type='Section', depth=0, disc=tag, text='Not reached from the new game (boot, title, debug and unused scenes)'))
    for x in run.rest:
        run.emit_scene(sh, x)
        run.emit_town(sh, x)
    cov = coverage(sh, run.book.stats)
    path = path or os.path.join(OUT_DIR, f'{tag}_screenplay.xlsx')
    write_book(path, f'Shining Force III, {SCENARIO[tag]}: the screenplay', [(f'{tag} screenplay', sh)],
               ABOUT + [('Order', 'From the new game\'s start, each scene where the story first reaches it (its scripted '
                                  'scene changes first, then its exits, depth first); battles in their scene-table order, '
                                  'each the next one, so what lies behind a battle follows it. A town\'s people follow the '
                                  'scene, or the battle the scene\'s own code goes to. Approximate: re-sort by Scene row if '
                                  'needed. The last section: scenes a new game never reaches.')] + unmapped_about(sh), cov)
    return run, sh


def coverage(sh, stats):
    c = sh.cov
    out = [('Scenes and battles', c['scenes']), ('Dialogue lines', c['lines']),
           ('  of which the message is not known', c['lines unknown'])]
    if any(k.startswith('lines mapped') for k in c):     # S1/S2/PD lines read from the C (Bridge.msg)
        out += [('  read from the C, message id checked by text', c['lines mapped checked']),
                ('  read from the C, message id found by its text', c['lines mapped by text']),
                ('  read from the C, shared-range id kept (not comparable)', c['lines mapped kept']),
                ('  read from the C, message id not mapped', c['lines mapped not mapped'])]
    if c['speakers from the text']: out.append(('  speaker named by the line\'s own heading', c['speakers from the text']))
    out += [
           ('Directions', c['directions']), ('  readable', c['directions readable']), ('  raw (call as is)', c['directions raw']),
           ('Conditions', c['conditions']), ('  readable', c['conditions readable']), ('  raw C', c['conditions raw'])]
    for d in sorted({d for d, _ in sh.disc if d}):
        g = lambda k: sh.disc[(d, k)]
        out.append((f'{d}', f'{g("lines")} lines ({g("lines not mapped")} message not mapped, {g("lines kept")} shared-range '
                            f'id kept); directions {g("directions readable")} readable, {g("directions raw")} raw'))
    for k, v in sorted(stats.items()): out.append((k + ' (not rows; the whole run)', v))
    return out


# ----------------------------------------------------------------------------------------------- the chrono cut
CHRONO = os.path.join(WORK, 'incoming', 'chrono_2026-11-11', 'chrono cut.xlsx')
TEMPLATE = os.path.join(WORK, 'incoming', 'chrono_2026-11-11', 'chrono_cut_template.xlsx')
# hand-overs whose cut is known (docs/CAMPAIGN.md "Hand-overs", SF3X build 41): (scenario left, scene its next part
# starts at) by chrono marker text start
KNOWN_CUTS = {'<Medion leaves Saraband Docks<': ('S2', 48), '>Synbios enters Imperial district>': ('S1', 43),
              '<Medion approaches soldiers': ('S2', 49), '>Synbios leaves Saraband Bridge>': ('S1', 8),
              '<Medion leaves Saraband Imperial District>': ('S2', 49), '>Synbios leaves Balsamo through the well>': ('S1', 9)}
STOP = {'explore', 'return', 'leave', 'leaves', 'scene', 'with', 'after', 'from', 'enters', 'village', 'town', 'district',
        'the', 'and', 'at', 'dawn', 'conversation', 'between'}


def chrono_steps():
    from openpyxl import load_workbook
    ws = load_workbook(CHRONO, read_only=True).worksheets[0]
    out = []
    for i, r in enumerate(ws.iter_rows(min_row=3, values_only=True), start=3):
        r = list(r) + [None] * 4
        dest = r[0]
        for j, tag in ((1, 'S1'), (2, 'S2'), (3, 'S3')):
            v = r[j]
            if v is None: continue
            v = str(v).strip()
            if v[:1] in '<>':
                out.append(dict(kind='handover', text=v, to=f'S{dest}' if isinstance(dest, int) else None, line=i))
            elif re.fullmatch(r'B\d+|BX', v) or (len(v.split()) <= 5 and not v.endswith('.')):
                out.append(dict(kind='step', tag=tag, text=v, sync=dest == 'SYNC BATTLE', line=i))
            else:
                out.append(dict(kind='note', text=v, tag=tag, line=i))
    return out


def chrono_book(runs, steps, path, upto=None, title=None):
    """the chrono cut's order: each scenario's story order cut into the chrono steps (battles by number, Intro at the
    start, places by name, hand-overs at their known scenes), each piece where its step is"""
    sh = Sheet()
    pos = {t: 0 for t in runs}
    orders = {t: runs[t].order for t in runs}
    idx = {t: {x: i for i, x in enumerate(orders[t])} for t in runs}
    bl = {t: battles_of(runs[t].D) for t in runs}
    placed = {t: set() for t in runs}
    town_done = {t: set() for t in runs}

    def anchor(st, frm):
        t = st['tag']; o = orders[t]; v = st['text']
        if v == 'Intro': return 0
        m = re.fullmatch(r'B(\d+)', v)
        if m:
            n = int(m.group(1)) - 1
            return idx[t].get(bl[t][n]) if n < len(bl[t]) else None
        if v == 'Ending':
            for i in range(frm, len(o)):
                if runs[t].D.place(o[i]).lower().startswith('ending'): return i
            return None
        words = [w for w in re.findall(r'[A-Za-z]+', v.lower()) if len(w) >= 4 and w not in STOP]
        for i in range(frm, len(o)):
            p = runs[t].D.place(o[i]).lower()
            if any(w in p for w in words): return i
        return None

    # each step's start index (its anchor), then the end of its piece: the next anchor of its scenario or a known cut
    anchors = []
    last = {t: 0 for t in runs}
    for k, st in enumerate(steps):
        if st['kind'] != 'step' or st['tag'] not in runs: anchors.append(None); continue
        a = anchor(st, last[st['tag']])
        if a is not None and a >= last[st['tag']]: last[st['tag']] = a
        else: a = None
        anchors.append(a)
    cut = {}                                              # step index -> end index (exclusive) in its scenario's order
    for k, st in enumerate(steps):
        if st['kind'] != 'step' or st['tag'] not in runs: continue
        t = st['tag']; end = None
        for k2 in range(k + 1, len(steps)):
            s2 = steps[k2]
            if s2['kind'] == 'handover':
                for pre, (ct, sc) in KNOWN_CUTS.items():
                    if s2['text'].startswith(pre) and ct == t and sc in idx[t]:
                        end = idx[t][sc]; break
                if end is not None: break
            if s2['kind'] == 'step' and s2['tag'] == t and anchors[k2] is not None:
                end = anchors[k2]; break
        cut[k] = end
    tw = {t: runs[t].town_after(orders[t]) for t in runs}
    n_steps = 0
    cur = None
    for k, st in enumerate(steps):
        if upto is not None and k >= upto: break
        if st['kind'] == 'handover':
            to = st.get('to')
            if to is None and cur:                        # no number: '<' goes to the scenario on the left, '>' right
                n = int(cur[1]) + (-1 if st['text'].startswith('<') else 1)
                to = f'S{n}' if 1 <= n <= 3 else None
            sh.add(Row(type='Hand-over', depth=0, disc=to or '', text=f'HAND-OVER to {SCENARIO.get(to, "?")}: '
                       f'{st["text"]}', src=f'chrono cut.xlsx row {st["line"]}'))
            continue
        if st['kind'] == 'step': cur = st['tag']
        if st['kind'] == 'note':
            sh.add(Row(type='Note', depth=0, disc=st['tag'], text=st['text'], src=f'chrono cut.xlsx row {st["line"]}'))
            continue
        t = st['tag']
        if t not in runs: continue
        n_steps += 1
        sh.add(Row(type='Step', depth=0, disc=t, text=f'{SCENARIO[t]} ({LEADER[t]}): {st["text"]}'
                   + ('  [sync battle]' if st.get('sync') else ''), src=f'chrono cut.xlsx row {st["line"]}'))
        o = orders[t]
        a = anchors[k]
        end = cut.get(k)
        hi = max(pos[t], (a + 1) if a is not None else pos[t])
        if end is not None and end > hi: hi = end
        if a is None and end is None: hi = pos[t]
        for x in o[pos[t]:hi]:
            if x in placed[t]: continue
            placed[t].add(x)
            runs[t].emit_scene(sh, x)
            for y in tw[t].get(x, []):
                if y not in town_done[t]: town_done[t].add(y); runs[t].emit_town(sh, y)
        pos[t] = max(pos[t], hi)
    if upto is None:
        for t in runs:                                    # what the steps never reached, by scenario
            left = [x for x in orders[t] if x not in placed[t]]
            if left:
                sh.add(Row(type='Section', depth=0, disc=t, text=f'{SCENARIO[t]}: scenes after the last chrono step '
                                                                 f'that names them (story order)'))
                for x in left:
                    runs[t].emit_scene(sh, x)
                    for y in tw[t].get(x, []):
                        if y not in town_done[t]: town_done[t].add(y); runs[t].emit_town(sh, y)
        for t in runs:
            if runs[t].rest:
                sh.add(Row(type='Section', depth=0, disc=t, text=f'{SCENARIO[t]}: not reached from a new game (boot, '
                                                                 f'title, debug, unused)'))
                for x in runs[t].rest:
                    runs[t].emit_scene(sh, x); runs[t].emit_town(sh, x)
    stats = collections.Counter()
    for t in runs: stats.update(runs[t].book.stats)
    write_book(path, title or 'Shining Force III, the chronological cut: the screenplay', [('Chrono screenplay', sh)],
               ABOUT + [('Order', 'The chrono cut\'s order (Work/incoming/chrono_2026-11-11/chrono cut.xlsx): each step '
                                  '(dark blue), its scenario\'s scenes from the last step to this one in that scenario\'s '
                                  'story order (as in the S1-S3 workbooks), hand-overs (orange) where they are. A battle '
                                  'step takes its battle and what follows it up to the next step or hand-over of its '
                                  'scenario; a place step starts at the first scene of that name. Scenes the list does not '
                                  'name come where they are first reachable. A town\'s people come after the last scene on '
                                  'its map before the player first has control there (after the battle its own code goes '
                                  'to, when there is one).')] + unmapped_about(sh), coverage(sh, stats))
    return sh


# ----------------------------------------------------------------------------------------------- system text
def system_book(path):
    """item and spell names and descriptions, character and class names, menus and system messages, per disc"""
    sys_tables = {
        'S3': [('System and menus', 0, 0x13A), ('Character names', 0x13A, 0x176), ('Class names', 0x19F, 0x20A),
               ('Spell descriptions', 0x35C, 0x3A6), ('Item descriptions', 0x3A6, 0x4D2), ('Spell names', 0x4D2, 0x51C),
               ('Item names', 0x51C, 0x648), ('Monster names', 0x648, 0x71B), ('Special names', 0x71B, 0x81B),
               ('Weapon types', 0x81B, 0x89D), ('Field and battle messages', 0x89D, 0x966)],
        'S2': [('System and menus', 0, 0x13A), ('Character names', 0x13A, 0x176), ('Class names', 0x19F, 0x1E5),
               ('Spell descriptions', 0x381, 0x3BE), ('Item descriptions', 0x3BE, 0x4BE), ('Spell names', 0x4BE, 0x4FB),
               ('Item names', 0x4FB, 0x5FB), ('Monster names', 0x5FB, 0x6B9), ('Special names', 0x6B9, 0x782),
               ('Weapon types', 0x782, 0x804), ('Field and battle messages', 0x804, 0x8CC)],
        'S1': [('System and menus', 0, 0x137), ('Character names', 0x137, 0x173), ('Class names', 0x19C, 0x1E2),
               ('Spell descriptions', 0x1E2, 0x216), ('Item descriptions', 0x216, 0x316), ('Spell names', 0x316, 0x34A),
               ('Item names', 0x34A, 0x44A), ('Monster names', 0x44A, 0x4D7), ('Special names', 0x4D7, 0x593),
               ('Weapon types', 0x6ED, 0x770), ('Field and battle messages', 0x770, 0x831)],
        'PD': [('System and menus', 0, 0x13A), ('Character names', 0x13A, 0x176), ('Class names', 0x19F, 0x20B),
               ('Spell descriptions', 0x247, 0x294), ('Item descriptions', 0x294, 0x3C0), ('Spell names', 0x3C0, 0x40D),
               ('Item names', 0x40D, 0x539), ('Monster names', 0x539, 0x60C), ('Special names', 0x60C, 0x70C),
               ('Weapon types', 0x70C, 0x78E), ('Field and battle messages', 0x78E, 0x857)],
    }
    tabs = []
    for tag in TAGS:
        D = Disc(tag)
        # the bank most scenes use (every bank carries the same system tables)
        cnt = collections.Counter(r['x5_name'] for r in D.rows)
        x5n = cnt.most_common(1)[0][0]
        s = x5lib.X5(D.read(x5n), x5n).strings             # the original disc's own bank and layout
        names = {}
        for i in range(60):
            k = NAMES_AT[tag] + i
            if k < len(s):
                t = re.sub(r'\{[0-9A-F]{4}\}', '', x5lib.codes_to_text(s[k])).strip()
                if t: names[i] = t
        sh = Sheet()
        for title, a, b in sys_tables[tag]:
            sh.add(Row(type='Section', depth=0, disc=tag, text=f'{title} (messages 0x{a:X}-0x{b - 1:X})'))
            for i in range(a, min(b, len(s))):
                t = clean(x5lib.codes_to_text(s[i]), names)
                if not t: continue
                sh.add(Row(type='Line', depth=1, disc=tag, text=t, bank=x5n, msg=f'0x{i:X}', who=title.split(' ')[0]))
        tabs.append((f'{tag} system text', sh))
    write_book(path, 'Shining Force III: system text (menus, names, descriptions, system messages)', tabs,
               [('What', 'Each disc\'s shared text tables, from the bank most of its scenes use (every bank carries them; '
                         'docs/TEXT_BANKS.md "The same tables in S1/S2/PD"). Bank + Msg name each line for the builder.'),
                ('Columns', 'As the screenplay workbooks: readable left, machine right (grouped).')],
               [('Lines', sum(t.cov['lines'] for _, t in tabs))])


# ----------------------------------------------------------------------------------------------- main
def main(argv):
    global TEXT_MODE
    if '--plain-names' in argv: TEXT_MODE = 'plain'; argv = [a for a in argv if a != '--plain-names']
    what = argv[0] if argv else 'sample'
    os.makedirs(OUT_DIR, exist_ok=True)
    if what == 'sample':
        runs = {t: DiscRun(t) for t in ('S1', 'S2')}
        steps = chrono_steps()
        k = next(i for i, s in enumerate(steps) if s['kind'] == 'step' and s['tag'] == 'S1' and s['text'] == 'B5')
        chrono_book(runs, steps, os.path.join(OUT_DIR, 'sample_chrono_ch1.xlsx'), upto=k + 1,
                    title='Shining Force III, the chronological cut: up to the end of S1 chapter 1 (sample)')
    elif what == 'disc':
        for t in argv[1:] or TAGS: disc_book(t)
    elif what == 'chrono':
        runs = {t: DiscRun(t) for t in ('S1', 'S2', 'S3')}
        chrono_book(runs, chrono_steps(), os.path.join(OUT_DIR, 'chrono_screenplay.xlsx'))
    elif what == 'system':
        system_book(os.path.join(OUT_DIR, 'system_text.xlsx'))
    elif what == 'all':
        runs = {}
        for t in TAGS:
            runs[t], _ = disc_book(t)
        chrono_book({t: runs[t] for t in ('S1', 'S2', 'S3')}, chrono_steps(),
                    os.path.join(OUT_DIR, 'chrono_screenplay.xlsx'))
        system_book(os.path.join(OUT_DIR, 'system_text.xlsx'))
    else:
        print(__doc__); return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
