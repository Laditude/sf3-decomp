"""Shining Force III X5 text banks: parser, decoder, encoder, text codec.

Format (all scenarios; see docs/TEXT_BANKS.md for the full description and evidence):

  The file is loaded at 0x00200000 (work RAM-L). Header = triplets of u32 (pointer, 0, 0);
  pointers are RAM addresses (file offset + 0x00200000).

  Layout "S2" (S2, S3, PD and the *translated* S1 disc) - 12-word header (0x30 bytes):
    hdr[0]  base font   224 glyphs x 26 bytes (u16 width, 12 rows of u16, MSB = left pixel), codes 0x20..0xFF
    hdr[3]  kanji font  24 bytes per 12x12 glyph (12 rows of u16), code 0x100 + n (fixed 14 px advance)
    hdr[6]  context table: 256 x (u32 leaves ptr, u32 tree ptr); 0/0 = context never used
    hdr[9]  block table: u32 pointer to string 0, 256, 512, ... (no end entry); runs to end of file
  Layout "S1" (original S1 discs, US and JP) - 9-word header (0x24 bytes), no kanji section:
    hdr[0] base font, hdr[3] context table, hdr[6] block table. (S1's engine draws kanji from
    elsewhere.)  The translation patched S1's X003 to the S2 layout, so all translated discs
    use layout "S2".

  Section order in the file: header, base font, kanji font, per-context Huffman data
  (leaves bytes then tree bytes, contexts in ascending order), pad to 16, context table,
  strings, pad to 16, block table. The context table runs to the first string: 256 entries in
  every bank of the discs; compact() (17 Nov 2026) ends it at the last used context.

  Context = previous decoded *byte*; reset to 0 at the start of every string. Messages are
  sequences of big-endian 16-bit codes, so the high byte is coded in the context of the
  previous code's low byte and the low byte in the context of the high byte.
  Tree = preorder bit string (MSB first), 0 = internal node, 1 = leaf; leaves are the leaf
  bytes in preorder. Data bits are read MSB first: 0 = left child, 1 = right child.
  String = 1 length byte (number of Huffman-coded bytes that follow, used only to *skip*
  strings) + the coded bytes, byte aligned; the message ends with code 0x0000.

Engine (S3 GS-9203): X003 0x060392F0 opens message id (block = id >> 8, skip id & 0xFF strings
via the length bytes), 0x0603935C decodes one byte, 0x060392CC returns one 16-bit code. A second,
independent reader with its own state is at 0x06039494 / 0x060394F4 / 0x06039470.
"""
import heapq, json, os, struct, sys

RAM = 0x00200000
BASE_GLYPHS = 224
BASE_GLYPH_SIZE = 26
KANJI_GLYPH_SIZE = 24
X5_RAM_LIMIT = 0x10000          # scene CHR file is loaded at 0x00210000 (X002 0x0602CF9A)
MAX_STRING_BYTES = 255          # length byte


def _project():
    """the project folder (holds SF3Sync/, Work/, Discs/): SF3_PROJECT, else the main checkout's ../.. (emu/paths.py's rule: a
    git worktree counts as its main checkout), with a trailing slash. The discs below are only the developer's defaults: a
    build that is given SF3_DISCS (the builder's, SF3PC's) never reads them."""
    env = os.environ.get('SF3_PROJECT')
    if env: return os.path.normpath(env).replace('\\', '/').rstrip('/') + '/'
    root = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
    try:
        with open(os.path.join(root, '.git'), encoding='utf-8') as f: line = f.read().strip()
        if line.startswith('gitdir:'):
            gd = os.path.normpath(os.path.join(root, line[7:].strip()))
            main = os.path.dirname(os.path.dirname(os.path.dirname(gd)))
            if os.path.basename(os.path.dirname(gd)) == 'worktrees' and os.path.isdir(main): root = main
    except OSError: pass
    return os.path.normpath(os.path.join(root, '..', '..')).replace('\\', '/').rstrip('/') + '/'


PROJECT = _project()
WORK_ROOT = (os.environ.get('SF3_WORK') or (PROJECT + 'Work')).replace('\\', '/').rstrip('/') + '/'      # the Work folder
DISCS = {
    # translated discs (what players supply)
    'S1': PROJECT + 'SF3Sync/MK-81383_V1.001.bin',
    'S2': PROJECT + 'SF3Sync/GS-9188_V2.000.bin',
    'S3': PROJECT + 'SF3Sync/GS-9203_V1.001.bin',
    'PD': PROJECT + 'SF3Sync/6106979_V1.000.bin',
    # originals (reference only)
    'S1US': PROJECT + 'SF3Sync/Shining Force III (USA) (Track 1).bin',
    'S1JP': PROJECT + 'Discs/Backup/Shining Force III - Scenario 1 - Outo no Kyoshin (Japan) (Rev A) (Track 1).bin',
    'S2JP': PROJECT + 'SF3Sync/Shining Force III - Scenario 2 - Nerawareta Miko (Japan) (Rev A) (Track 1).bin',
    'S3JP': PROJECT + 'SF3Sync/Shining Force III - Scenario 3 - Hyouheki no Jashinguu (Japan) (Track 1).bin',
    'PDJP': PROJECT + 'SF3Sync/Shining Force III Premium Disc (Japan) (Track 1).bin',
}
# 12 Nov 2026 (docs/TRANSLATION_CHANGES.md): the base is the raw original discs. 'S1', 'S2', 'S3', 'PD' above are the
# fan translation's patched images: read them for viewing text only (the screenplay workbooks, name labels). Code, data
# values and art come from the original of each, ORIGINALS[tag]; a tool asks for it explicitly (original(tag)).
ORIGINALS = {'S1': 'S1US', 'S2': 'S2JP', 'S3': 'S3JP', 'PD': 'PDJP'}
TRANSLATED = {v: k for k, v in ORIGINALS.items()}
# the image the saved-state test corpus (Work/runs/scenes, Work/states, the scene and module lockstep states) was made
# on: a state holds the file system's directory of its image, so its tests run on that image. The translated S3 until
# the corpus is remade on S3JP (states of the original disc: Work/states/s3jp). SF3_TEST_DISC overrides. emu/scene_test,
# scene_states and scene_lockstep still name DISCS['S3'] (the same image): their code is in verify_cache's keys, so
# they change with the corpus, not before (every cached result would be run again for nothing)
TEST_DISC = os.environ.get('SF3_TEST_DISC', 'S3')
WORK = WORK_ROOT + 'text/'
# SF3_DISCS (16 Nov 2026, the builder's Definitive S1 / S2 recipes, tools/builder/recipes.py): the player's discs, a JSON
# object {scenario tag: the image's .cue (or its first track)}. Each given image stands for both of its scenario's
# entries above (the tag and its original's: a player has one disc of each scenario, translated or not, and every value
# is read from it), so every tool a build runs reads the player's discs. A scenario not given, and the reference-only
# entries, get a path that doesn't exist: a tool that would read the project's disc of it stops, naming SF3_DISCS,
# instead of falling back to the developer's discs. Unset: DISCS as above.
# SF3_PATCH_FOLDER (9 Dec 2026): the translation's Patches folder. A given disc that is an original the translation has patches
# for then gets its English files made (tools/disc/patch_view.py, _translation_view below) as DISCS[tag], the translated entry;
# DISCS[original] stays the disc itself. Not set: the original is read as it is (Japanese stays Japanese).
CUES = {}                       # {normcase(first track): its .cue} of the given images (cue())


def is_folder(path):
    """an installed disc folder (SF3PC docs/INSTALL.md: files, _disc/system.bin, layout.txt), not an image"""
    return os.path.isdir(path)


def track1(path):
    """the first data track of a disc image: a .cue's first FILE, else PATH itself (an installed disc folder: the
    folder, which tools/disc/iso.py's Iso reads in place of a track)"""
    if not path.lower().endswith('.cue'): return path
    import re
    base = os.path.dirname(os.path.abspath(path))
    with open(path, encoding='utf-8', errors='replace') as f:
        for ln in f:
            m = re.match(r'\s*FILE\s+"([^"]+)"', ln) or re.match(r'\s*FILE\s+(\S+)', ln)
            if m: return os.path.join(base, m.group(1))
    raise ValueError(f'{path}: a .cue that names no file')


def _player_discs():
    raw = os.environ.get('SF3_DISCS')
    if not raw: return
    given = {k: v for k, v in json.loads(raw).items() if v}
    for tag in list(DISCS):
        DISCS[tag] = f'<{tag}: no disc given in SF3_DISCS>'
    for tag, orig in ORIGINALS.items():
        p = given.get(tag)
        if not p: continue
        t = os.path.abspath(track1(p))
        if p.lower().endswith('.cue'): CUES[os.path.normcase(t)] = os.path.abspath(p)
        DISCS[tag] = DISCS[orig] = t
        v = _translation_view(t)
        if v: DISCS[tag] = v


def _translation_view(track):
    """9 Dec 2026 (tools/disc/patch_view.py): SF3_PATCH_FOLDER names the translation's Patches folder (or the folder above it) and
    the given disc is an original it has patches for: the folder of that disc's English files (the original with the translation's
    own patches applied: byte-identical to the patcher's image, docs/TRANSLATION_CHANGES.md section 6), made on first use in
    SF3_VIEW_DIR (else SF3_WORK/views, else the temp folder's sf3_views). It stands for the scenario's translated image: DISCS[tag]
    (the text, the artwork) while DISCS[original] stays the original (code, values, the audio tracks). None: no variable, a disc the
    patcher made, or an original the translation has nothing for (a Japanese S1 stays Japanese). A broken patch stops the run."""
    pf = os.environ.get('SF3_PATCH_FOLDER', '').strip().strip('"')
    if not pf: return None
    here = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.join(here, '..', 'disc'))
    import patch_view
    root = os.environ.get('SF3_VIEW_DIR') or (os.path.join(os.environ['SF3_WORK'], 'views') if os.environ.get('SF3_WORK')
                                              else os.path.join(__import__('tempfile').gettempdir(), 'sf3_views'))
    return patch_view.view_for(track, os.path.expanduser(pf), root)


def english(path):
    """a disc path a tool was given by name (a --disc TAG=IMAGE of the builder) as the tool should read its TEXT: the folder of the
    disc's English files when SF3_PATCH_FOLDER makes one for this original disc (_translation_view), else PATH itself"""
    if not os.environ.get('SF3_PATCH_FOLDER', '').strip() or is_folder(path): return path
    return _translation_view(path) or path


_player_discs()


def original(tag):
    """the original disc's tag for a scenario tag ('S3' -> 'S3JP'); an original's tag or a path as it is"""
    return ORIGINALS.get(tag, tag)


def cue(tag_or_path):
    """the .cue of a disc image (a tag or a track 1 .bin): the originals' are named without ' (Track 1)'; an image given
    in SF3_DISCS by its .cue, that .cue"""
    t = DISCS.get(tag_or_path, tag_or_path)
    if is_folder(t):
        raise FileNotFoundError(f'{t}: an installed disc folder has no .cue (audio tracks are not part of it); this step '
                                f'needs a disc image, not a folder')
    if os.path.normcase(os.path.abspath(t)) in CUES: return CUES[os.path.normcase(os.path.abspath(t))]
    p = os.path.splitext(t)[0]
    for c in (p + '.cue', p.replace(' (Track 1)', '') + '.cue'):
        if os.path.exists(c): return c
    raise FileNotFoundError(f'no .cue for {tag_or_path}')


# ----------------------------------------------------------------------------- disc access
def _iso():
    here = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.join(here, '..', 'disc'))
    from iso import Iso
    return Iso


def disc_files(tag_or_path):
    """List of dicts (name, lba, size, dirindex) for every file of a disc image."""
    Iso = _iso()
    iso = Iso(DISCS.get(tag_or_path, tag_or_path))
    return iso, list(iso.walk())


def iter_x5(tag_or_path):
    """Yield (name, dirindex, bytes) for every X5*.BIN on the disc."""
    iso, files = disc_files(tag_or_path)
    for f in files:
        if f['name'].startswith('X5') and f['name'].endswith('.BIN'):
            yield f['name'], f['dirindex'], iso.read(f['lba'], f['size'])


# ----------------------------------------------------------------------------- bit helpers
class BitWriter:
    def __init__(self):
        self.buf = bytearray(); self.n = 0

    def put(self, bit):
        if self.n & 7 == 0:
            self.buf.append(0)
        if bit:
            self.buf[-1] |= 0x80 >> (self.n & 7)
        self.n += 1

    def bytes(self):
        return bytes(self.buf)


# ----------------------------------------------------------------------------- parsing
class X5:
    """Parsed X5 file. Attributes:
    layout ('S2' or 'S1'), hdr (list of u32), font_base (bytes), font_kanji (bytes),
    ctx_ptrs [(leaves_off, tree_off) or None] * 256, blocks [offsets], strings [list of codes],
    str_offsets, str_declared, str_used (coded byte counts), padding info.
    """

    def __init__(self, data, name=''):
        self.d = bytes(data); self.name = name
        d = self.d
        w = struct.unpack('>12I', d[:48])
        if w[0] == RAM + 0x24:
            self.layout = 'S1'
            self.hdr = list(w[:9])
            self.font_off = w[0] - RAM
            self.kanji_off = None
            self.ctx_off = w[3] - RAM
            self.blocks_off = w[6] - RAM
        elif w[0] == RAM + 0x30:
            self.layout = 'S2'
            self.hdr = list(w)
            self.font_off, self.kanji_off, self.ctx_off, self.blocks_off = (w[0] - RAM, w[3] - RAM, w[6] - RAM, w[9] - RAM)
        else:
            raise ValueError('%s: not an X5 file (hdr[0]=%08X)' % (name, w[0]))
        nb = (len(d) - self.blocks_off) // 4
        self.blocks = [v - RAM for v in struct.unpack_from('>%dI' % nb, d, self.blocks_off)]
        # the context table runs to the first string: 256 entries in every bank of the discs and the ports (824 checked,
        # 17 Nov 2026), fewer in a bank laid out tight (compact(): the entries after its last used context left out)
        span = self.blocks[0] - self.ctx_off if self.blocks else 2048
        self.ctx_count = span // 8 if 0 < span < 2048 else 256
        self.ctx_ptrs = []
        for c in range(256):
            lp, tp = struct.unpack_from('>II', d, self.ctx_off + 8 * c) if c < self.ctx_count else (0, 0)
            self.ctx_ptrs.append((lp - RAM, tp - RAM) if tp else None)
        used = [p for p in self.ctx_ptrs if p]
        self.huff_start = min(min(p) for p in used)
        self.huff_end = max(self._tree_end(c) for c in range(256) if self.ctx_ptrs[c])
        if self.kanji_off is not None:
            self.font_base = d[self.font_off:self.font_off + BASE_GLYPHS * BASE_GLYPH_SIZE]
            self.kanji_count = max(0, self.huff_start - self.kanji_off) // KANJI_GLYPH_SIZE
            self.font_kanji = d[self.kanji_off:self.kanji_off + self.kanji_count * KANJI_GLYPH_SIZE]
        else:
            # original S1: one glyph table for every code >= 0x20 (US: 30-byte records = u16 width
            # + 14 rows, 224 glyphs; JP: 28-byte records, kana/kanji included). Not layout-S2 compatible.
            self.font_base = d[self.font_off:self.huff_start]
            self.font_kanji = b''; self.kanji_count = 0
        self._decode_all()

    # -- huffman data
    def _tree_end(self, c):
        """Byte offset just past context c's tree."""
        lp, tp = self.ctx_ptrs[c]
        t = 0; need = 1
        while need:
            bit = (self.d[tp + (t >> 3)] >> (7 - (t & 7))) & 1
            need += -1 if bit else 1
            t += 1
        return tp + (t + 7) // 8

    def tree(self, c):
        """(leaves bytes, tree bits list) of context c, or None."""
        if not self.ctx_ptrs[c]:
            return None
        lp, tp = self.ctx_ptrs[c]
        bits = []; t = 0; need = 1; nleaf = 0
        while need:
            bit = (self.d[tp + (t >> 3)] >> (7 - (t & 7))) & 1
            bits.append(bit); need += -1 if bit else 1; nleaf += bit; t += 1
        return self.d[lp:lp + nleaf], bits

    def _sym(self, ctx, pos):
        p = self.ctx_ptrs[ctx]
        if p is None:
            raise ValueError('no tree for context %02X' % ctx)
        lp, tp = p
        d = self.d
        t = 0; leaf = 0
        while True:
            if (d[tp + (t >> 3)] >> (7 - (t & 7))) & 1:
                return d[lp + leaf], pos
            t += 1
            if (d[pos >> 3] >> (7 - (pos & 7))) & 1:      # right: skip left subtree
                depth = 1
                while depth:
                    b = (d[tp + (t >> 3)] >> (7 - (t & 7))) & 1
                    depth += -1 if b else 1
                    leaf += b
                    t += 1
            pos += 1

    def string_at_slow(self, off, limit=4000):
        """Reference decoder (bit-by-bit tree walk exactly like X003 0x0603935C)."""
        pos = (off + 1) * 8; prev = 0; codes = []
        while len(codes) < limit:
            hi, pos = self._sym(prev, pos)
            lo, pos = self._sym(hi, pos)
            prev = lo
            codes.append(hi << 8 | lo)
            if hi == 0 and lo == 0:
                break
        else:
            raise ValueError('unterminated string at %X' % off)
        return codes, (pos + 7) // 8 - (off + 1)

    def _codebook(self, c):
        """Context c -> (L, table) where table[next L bits] = (symbol, code length); None if
        the context has no tree; L = 0 for a single-leaf tree; falls back (None, None) if L > 16."""
        t = self.tree(c)
        if t is None:
            return None
        leaves, bits = t
        codes = []; stack = []; path = (); li = 0
        # rebuild code paths from the preorder bits
        it = iter(bits)
        def walk(path):
            nonlocal li
            if next(it):
                codes.append((leaves[li], path)); li += 1
            else:
                walk(path + (0,)); walk(path + (1,))
        sys.setrecursionlimit(10000)
        walk(())
        L = max(len(p) for _, p in codes)
        if L > 16:
            return (None, None)
        table = [None] * (1 << L)
        for sym, p in codes:
            v = 0
            for b in p: v = v << 1 | b
            span = 1 << (L - len(p))
            for k in range(v * span, (v + 1) * span):
                table[k] = (sym, len(p))
        return (L, table)

    def string_at(self, off, limit=4000):
        """Decode the string whose length byte is at off -> (codes incl. 0, coded bytes used)."""
        if not hasattr(self, '_books'):
            self._books = [self._codebook(c) for c in range(256)]
            self._dpad = self.d + bytes(4)
        books = self._books; d = self._dpad
        pos = (off + 1) * 8; prev = 0; codes = []
        while len(codes) < limit:
            out = []
            for _ in (0, 1):
                bk = books[prev]
                if bk is None:
                    raise ValueError('no tree for context %02X' % prev)
                L, table = bk
                if L is None:
                    sym, pos = self._sym(prev, pos)
                elif L == 0:
                    sym = table[0][0]
                else:
                    q = pos >> 3
                    v = (d[q] << 16 | d[q + 1] << 8 | d[q + 2]) >> (24 - (pos & 7) - L) & ((1 << L) - 1)
                    sym, ln = table[v]
                    pos += ln
                out.append(sym); prev = sym
            hi, lo = out
            codes.append(hi << 8 | lo)
            if hi == 0 and lo == 0:
                break
        else:
            raise ValueError('unterminated string at %X' % off)
        return codes, (pos + 7) // 8 - (off + 1)

    def _decode_all(self):
        self.strings = []; self.str_offsets = []; self.str_declared = []; self.str_used = []
        d = self.d
        n = len(self.blocks)
        for b in range(n):
            off = self.blocks[b]
            end = self.blocks[b + 1] if b + 1 < n else self.blocks_off
            k = 0
            while off < end:
                if b + 1 == n and not any(d[off:end]):
                    break                                   # trailing padding of the last block
                if k == 256:
                    raise ValueError('%s: block %d holds more than 256 strings' % (self.name, b))
                codes, used = self.string_at(off)
                self.strings.append(codes); self.str_offsets.append(off)
                self.str_declared.append(d[off]); self.str_used.append(used)
                off += 1 + d[off]; k += 1
            if b + 1 < n and (k != 256 or off != end):
                raise ValueError('%s: block %d has %d strings, ends at %X not %X' % (self.name, b, k, off, end))
        self.text_end = off

    # -- checks / info
    def length_errors(self):
        return [i for i, (a, b) in enumerate(zip(self.str_declared, self.str_used)) if a != b]

    def kanji_glyph(self, n):
        return self.font_kanji[n * 24:(n + 1) * 24]

    def summary(self):
        return dict(name=self.name, layout=self.layout, size=len(self.d), strings=len(self.strings),
                    blocks=len(self.blocks), kanji=self.kanji_count,
                    contexts=sum(1 for p in self.ctx_ptrs if p),
                    font_off=self.font_off, kanji_off=self.kanji_off, huff=(self.huff_start, self.huff_end),
                    ctx_off=self.ctx_off, text=(self.blocks[0], self.text_end), blocks_off=self.blocks_off,
                    length_errors=len(self.length_errors()))


# ----------------------------------------------------------------------------- encoder
def _huffman(freq):
    """freq: {symbol: count} -> (leaves bytes, tree bits, {symbol: code bits tuple}).
    Deterministic. A single symbol gives tree '1' (zero-length code)."""
    syms = sorted(freq)
    if len(syms) == 1:
        return bytes(syms), [1], {syms[0]: ()}
    heap = [(freq[s], i, s) for i, s in enumerate(syms)]
    heapq.heapify(heap)
    uid = len(syms)
    while len(heap) > 1:
        f1, i1, a = heapq.heappop(heap)
        f2, i2, b = heapq.heappop(heap)
        heapq.heappush(heap, (f1 + f2, uid, (a, b)))
        uid += 1
    root = heap[0][2]
    leaves = bytearray(); bits = []; codes = {}
    stack = [(root, ())]
    while stack:                                            # preorder, left first
        node, path = stack.pop()
        if isinstance(node, tuple):
            bits.append(0)
            stack.append((node[1], path + (1,)))
            stack.append((node[0], path + (0,)))
        else:
            bits.append(1); leaves.append(node); codes[node] = path
    return bytes(leaves), bits, codes


def _pack_bits(bits):
    w = BitWriter()
    for b in bits:
        w.put(b)
    return w.bytes()


def _align(buf, a=16):
    while len(buf) % a:
        buf.append(0)


def encode(strings, font_base, font_kanji=b'', check=True):
    """Build an X5 file (layout S2) from a list of strings (lists of 16-bit codes).

    A trailing 0x0000 is appended to any string that lacks one. Huffman trees are built per
    context from these strings. Raises ValueError if a string codes to more than 255 bytes
    (the engine skips strings with the 1-byte length), unless it is the last string of the
    bank, and warns (check=True) if the file exceeds the 64 KB X5 area.
    """
    if len(font_base) != BASE_GLYPHS * BASE_GLYPH_SIZE:
        raise ValueError('base font must be %d bytes' % (BASE_GLYPHS * BASE_GLYPH_SIZE))
    if len(font_kanji) % KANJI_GLYPH_SIZE:
        raise ValueError('kanji font size must be a multiple of 24')
    msgs = []
    for s in strings:
        s = [c & 0xFFFF for c in s]
        if 0 in s:
            s = s[:s.index(0) + 1]
        else:
            s = s + [0]
        msgs.append(s)
    # context statistics
    freq = [dict() for _ in range(256)]
    for s in msgs:
        prev = 0
        for c in s:
            hi, lo = c >> 8, c & 0xFF
            freq[prev][hi] = freq[prev].get(hi, 0) + 1
            freq[hi][lo] = freq[hi].get(lo, 0) + 1
            prev = lo
    out = bytearray(48)
    font_off = len(out); out += font_base
    kanji_off = len(out); out += font_kanji
    ctx = [None] * 256; codes = [None] * 256
    for c in range(256):
        if freq[c]:
            leaves, bits, cd = _huffman(freq[c])
            lp = len(out); out += leaves
            tp = len(out); out += _pack_bits(bits)
            ctx[c] = (lp, tp); codes[c] = cd
    _align(out)
    ctx_off = len(out)
    for c in range(256):
        out += struct.pack('>II', ctx[c][0] + RAM, ctx[c][1] + RAM) if ctx[c] else bytes(8)
    blocks = []
    for i, s in enumerate(msgs):
        if i % 256 == 0:
            blocks.append(len(out))
        w = BitWriter(); prev = 0
        for c in s:
            hi, lo = c >> 8, c & 0xFF
            for b in codes[prev][hi]: w.put(b)
            for b in codes[hi][lo]: w.put(b)
            prev = lo
        body = w.bytes()
        if len(body) > MAX_STRING_BYTES:
            if i != len(msgs) - 1 and (i & 0xFF) != 0xFF:
                raise ValueError('string %d (0x%X) codes to %d bytes (> 255)' % (i, i, len(body)))
            out.append(0xFF)            # length byte is never used to skip this one
        else:
            out.append(len(body))
        out += body
    _align(out)
    blocks_off = len(out)
    for b in blocks:
        out += struct.pack('>I', b + RAM)
    struct.pack_into('>12I', out, 0, font_off + RAM, 0, 0, kanji_off + RAM, 0, 0, ctx_off + RAM, 0, 0,
                     blocks_off + RAM, 0, 0)
    if check and len(out) > X5_RAM_LIMIT:
        print('warning: X5 is %d bytes, over the %d-byte area at 0x00200000' % (len(out), X5_RAM_LIMIT),
              file=sys.stderr)
    return bytes(out)


def compact(data, name=''):
    """A layout-S2 bank laid out tight (17 Nov 2026, docs/SCENARIO_BANKS.md 14, Definitive S2 without the cartridge): the
    context table ends at its last used context, the strings and the block table moved up by the entries left out.
    X003's readers (0x0603935C, 0x060394F4) read the entry of the byte decoded before, and every byte a string decodes
    but the end's 0 is followed by another, so every context they read has an entry: a used one, below the cut. The
    header's string block pointer (hdr[9]) and the block pointers follow; the fonts and the trees stay where they are.
    -> (bytes, entries kept). Checked: every string decodes the same, else ValueError. A bank whose table is already
    tight comes back as it is"""
    x = X5(data, name)
    if x.layout != 'S2': raise ValueError('%s: compact() takes layout-S2 banks' % name)
    top = max(c for c in range(256) if x.ctx_ptrs[c]) + 1
    end_table = x.ctx_off + 8 * x.ctx_count
    if top == x.ctx_count: return bytes(data), top
    if x.blocks[0] != end_table or any(x.d[x.text_end:x.blocks_off]):
        raise ValueError('%s: the strings do not follow the context table, or bytes after them' % name)
    cut = 8 * (x.ctx_count - top)
    out = bytearray(x.d[:x.ctx_off + 8 * top]) + x.d[end_table:x.text_end]
    _align(out)
    blocks_off = len(out)
    for b in x.blocks:
        out += struct.pack('>I', b - cut + RAM)
    struct.pack_into('>I', out, 36, blocks_off + RAM)
    y = X5(bytes(out), name)
    if y.ctx_count != top or y.strings != x.strings or y.ctx_ptrs != x.ctx_ptrs:
        raise ValueError('%s: the tight layout does not decode the same' % name)
    return bytes(out), top


# ----------------------------------------------------------------------------- text codec
# Control codes < 0x20 and the number of 16-bit parameter words that follow them (stored as
# value + 1), from the S3 message expander X003 0x060398B4 (jump table 0x0603990C) and the
# text-measure routine X003 0x06039608 (jump table 0x060396F0; it also gives 0x0E two words).
# Meaning (expander): 0x00 end; 0x01/0x02/0x1E end variants (wait/close); 0x03 new line;
# 0x08-0x0C, 0x0F format codes with one parameter; 0x10 force leader's name; 0x11 P = name of
# character P-1 (from the character records); 0x12 unit name from text parameter 1 (character
# id <= 59, else monster name 0x648 + monster id); 0x13 class name 0x19F + param 3; 0x14 item
# name 0x51C + (param 2 & 0x1FF); 0x15 spell name 0x4D2 + (param 4 & 0x7F); 0x16 number
# (param 5); 0x17 location 0x20A + param 6; 0x18 special 0x71B + param 7; 0x19 friendship
# level 0x185 + param 8; 0x1A formatted value; 0x1C P1 P2 formatted number.
CTRL_PARAMS = {0x08: 1, 0x09: 1, 0x0A: 1, 0x0B: 1, 0x0C: 1, 0x0E: 2, 0x0F: 1, 0x11: 1, 0x1C: 2}


def codes_to_text(codes):
    """Readable, loss-free text: printable ASCII as is; every other code, and the parameter
    words of control codes (CTRL_PARAMS), as {XXXX}; the newline code 0x0003 is written as
    {0003} followed by a real line break (ignored on parse)."""
    out = []; params = 0
    for c in codes:
        if c == 0:
            break
        if params:
            out.append('{%04X}' % c); params -= 1
        elif 0x20 <= c <= 0x7E and c not in (0x7B, 0x7D):
            out.append(chr(c))
        else:
            out.append('{%04X}' % c)
            params = CTRL_PARAMS.get(c, 0)
            if c == 3:
                out.append('\n')
    return ''.join(out)


def text_to_codes(text):
    """Inverse of codes_to_text (line breaks are ignored; use {0003}). Adds the 0x0000 end."""
    codes = []; i = 0
    while i < len(text):
        ch = text[i]
        if ch == '{':
            j = text.index('}', i)
            codes.append(int(text[i + 1:j], 16)); i = j + 1
        elif ch in '\r\n':
            i += 1
        else:
            o = ord(ch)
            if o > 0xFF:
                raise ValueError('character %r has no code; use {XXXX}' % ch)
            codes.append(o); i += 1
    return codes + [0]


def dump_json(x, path):
    """Write the strings of an X5 as JSON (list of {id, text}); fonts are not written."""
    rows = [dict(id='%03X' % i, text=codes_to_text(s)) for i, s in enumerate(x.strings)]
    with open(path, 'w', encoding='utf-8') as f:
        json.dump(dict(name=x.name, layout=x.layout, count=len(rows), strings=rows), f, ensure_ascii=False, indent=0)


def load_json(path):
    with open(path, encoding='utf-8') as f:
        j = json.load(f)
    return [text_to_codes(r['text']) for r in j['strings']]
