"""SF3 X5 dialogue decoder (reverse-engineered here; verify against the translation team's tools).

File layout (pointers are RAM addresses based at 0x00200000):
  hdr[0]  -> base font: 224 glyphs, 26 bytes each (u16 width + 12 rows of u16), char codes 0x20-0xFF
  hdr[3]  -> kanji font: 24 bytes per 12x12 glyph, char codes 0x0100 + n
  hdr[6]  -> 256 context entries (u32 leavesPtr, u32 treePtr). Context = previous decoded byte.
            Tree = preorder bits, MSB first, 1 = leaf; leaves = 1 byte each in preorder.
  hdr[9]  -> block table: pointer to every 256th string, last entry = end of text.
Each string: byte-aligned; 1 raw byte = remaining compressed length in bytes; then Huffman-coded
bytes forming big-endian 16-bit codes, context reset to 0 at string start, terminated by 0x0000.
"""
import struct

KATA = {0xA6+i: ch for i, ch in enumerate("ヲァィゥェォャュョッーアイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワン゛゜")}
KATA[0xA1] = '。'; KATA[0xA2] = '「'; KATA[0xA3] = '」'; KATA[0xA4] = '、'; KATA[0xA5] = '・'
HIRA_OF = {k: chr(ord(v) - 0x60) if 'ァ' <= v <= 'ン' else v for k, v in KATA.items()}
DAKU = str.maketrans("かきくけこさしすせそたちつてとはひふへほカキクケコサシスセソタチツテトハヒフヘホウ",
                     "がぎぐげござじずぜぞだぢづでどばびぶべぼガギグゲゴザジズゼゾダヂヅデドバビブベボヴ")
HANDAKU = str.maketrans("はひふへほハヒフヘホ", "ぱぴぷぺぽパピプペポ")

class X5:
    def __init__(self, data):
        self.d = data
        B = 0x200000
        hdr = struct.unpack('>12I', data[:48])
        if hdr[0] == B + 0x24:      # Scenario 1 layout: font, trees, blocks (no kanji section)
            self.layout = 'S1'
            self.font_a, self.tree_tab, self.blocks_tab = [h - B for h in (hdr[0], hdr[3], hdr[6])]
            self.font_k = None
        else:                        # Scenario 2/3/PD layout
            self.layout = 'S2+'
            self.font_a, self.font_k, self.tree_tab, self.blocks_tab = [h - B for h in (hdr[0], hdr[3], hdr[6], hdr[9])]
        self.trees = [tuple((v - B) if v else None for v in struct.unpack('>II', data[self.tree_tab + c*8:self.tree_tab + c*8 + 8])) for c in range(256)]
        n = (len(data) - self.blocks_tab) // 4
        self.blocks = [v - B for v in struct.unpack('>%dI' % n, data[self.blocks_tab:self.blocks_tab + n*4])]
        self.kanji_count = (min(p for p in (t[0] for t in self.trees) if p) - self.font_k) // 24 if self.font_k is not None else 0

    def _bit(self, pos):
        return (self.d[pos >> 3] >> (7 - (pos & 7))) & 1

    def _sym(self, prev, pos):
        lp, tp = self.trees[prev]
        if tp is None:
            raise ValueError(f'no tree for context {prev:#04x}')
        t = 0; leaf = 0
        while True:
            if (self.d[tp + (t >> 3)] >> (7 - (t & 7))) & 1:
                return self.d[lp + leaf], pos
            t += 1
            if self._bit(pos):
                depth = 1
                while depth:
                    t2 = (self.d[tp + (t >> 3)] >> (7 - (t & 7))) & 1
                    depth += -1 if t2 else 1
                    leaf += t2
                    t += 1
            pos += 1

    def string_at(self, byte_off):
        """Returns (codes, next_byte_off, declared_len_ok)."""
        declared = self.d[byte_off]
        pos = (byte_off + 1) * 8
        prev = 0; codes = []
        while len(codes) < 2000:
            hi, pos = self._sym(prev, pos); lo, pos = self._sym(hi, pos); prev = lo
            c = (hi << 8) | lo
            codes.append(c)
            if c == 0: break
        used = (pos + 7) // 8 - (byte_off + 1)
        return codes, byte_off + 1 + declared, used == declared

    def all_strings(self):
        out = []
        for b in range(len(self.blocks) - 1):
            off = self.blocks[b]; end = self.blocks[b + 1]
            while off < end:
                codes, nxt, ok = self.string_at(off)
                out.append({'block': b, 'offset': off, 'codes': codes, 'lengthOk': ok})
                off = nxt
        return out

    def kanji_glyph(self, n):
        o = self.font_k + n * 24
        return self.d[o:o + 24]

def to_text(codes, kanji_name=lambda n: f'[K{n}]'):
    s = []
    for c in codes:
        if c == 0: break
        hi, lo = c >> 8, c & 0xFF
        if hi == 0:
            if 0x20 <= lo <= 0x7E: s.append(chr(lo))
            elif lo in KATA: s.append(KATA[lo])
            elif 0x86 <= lo <= 0x9F: s.append(HIRA_OF.get(lo + 0x20, f'{{{c:04X}}}'))
            elif 0xE0 <= lo <= 0xFD: s.append(HIRA_OF.get(lo - 0x20, f'{{{c:04X}}}'))
            elif lo == 0x0A: s.append('\n')
            else: s.append(f'{{{c:04X}}}')
        elif 1 <= hi <= 0x0F: s.append(kanji_name(c - 0x100))
        else: s.append(f'{{{c:04X}}}')
    t = ''.join(s)
    out = []
    for ch in t:
        if ch == '゛' and out: out[-1] = out[-1].translate(DAKU) if out[-1].translate(DAKU) != out[-1] else out[-1] + ch
        elif ch == '゜' and out: out[-1] = out[-1].translate(HANDAKU) if out[-1].translate(HANDAKU) != out[-1] else out[-1] + ch
        else: out.append(ch)
    return ''.join(out)
