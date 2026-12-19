"""Raw CD sectors (Mode 1, 2,352 bytes) for the disc tools: the EDC and the P and Q parity, written from the CD-ROM standard (ECMA-130,
clause 14 and annexes A and B).

    build_sector(lba, data)     the sector at LBA that holds DATA (up to 2,048 bytes; a shorter one is padded with zeros)
    edc(b)                      the error detection code of B (a 32-bit number, stored little-endian at 0x810)
    ecc_pq(s, ...)              one parity field written into the sector S (a bytearray): P or Q

19 Dec 2026, for the public package: the copy of this project on GitHub leaves patches/sf3x out (the owner, 28 Nov 2026), and the disc
tools took these three from there. A checkout that has patches/sf3x still takes its module first (the tools put that folder before this
one); both give the same bytes (test_iso_patch.py compares them)."""
import struct
from operator import itemgetter

SECTOR, DATA = 2352, 2048
SYNC = b'\x00' + b'\xff' * 10 + b'\x00'

# ---- EDC: a CRC over x^32 + x^31 + x^16 + x^15 + x^4 + x^3 + x + 1, least significant bit first (14.3)
_CRC = []
for _n in range(256):
    for _ in range(8): _n = _n >> 1 ^ (0xD8018001 if _n & 1 else 0)
    _CRC.append(_n)


def edc(b):
    t, c = _CRC, 0
    for v in b: c = c >> 8 ^ t[(c ^ v) & 0xFF]
    return c


# ---- P and Q: Reed-Solomon codes over GF(2^8), x^8 + x^4 + x^3 + x^2 + 1 (annex A). A code word's bytes d0..dn-1, p0, p1 fulfil
#      sum(all) = 0 and sum(byte i * a^(n + 1 - i)) = 0, so with A = sum(d) and B = sum(d * a^(n + 1 - i)): p0 = (A + B) / (a + 1), p1 = A + p0
_TWICE = bytes(v << 1 & 0xFF ^ (0x1D if v & 0x80 else 0) for v in range(256))       # v * a
_THIRD = bytearray(256)                                                             # v / (a + 1)
for _n in range(256): _THIRD[_n ^ _TWICE[_n]] = _n
_THIRD = bytes(_THIRD)
_fields = {}


def ecc_pq(s, words, length, word_step, byte_step, at):
    """the parity of one field into S at AT: WORDS code words of LENGTH bytes, read from the header (0x0C) on. The bytes are in pairs: word w
    starts at (w // 2) * WORD_STEP + (w & 1), each next byte is BYTE_STEP on, round the field. P: 86, 24, 2, 86, 0x81C; Q: 52, 43, 86, 88, 0x8C8"""
    key = (words, length, word_step, byte_step)
    if key not in _fields:
        size = words * length
        _fields[key] = [itemgetter(*((w // 2 * word_step + (w & 1) + i * byte_step) % size + 12 for w in range(words))) for i in range(length)]
    a, b = 0, bytes(words)
    for row in _fields[key]:
        d = int.from_bytes(bytes(row(s)), 'big')
        a ^= d
        b = (int.from_bytes(b.translate(_TWICE), 'big') ^ d).to_bytes(words, 'big')
    b = int.from_bytes(b.translate(_TWICE).translate(_TWICE), 'big')
    p0 = (a ^ b).to_bytes(words, 'big').translate(_THIRD)
    s[at:at + words] = p0
    s[at + words:at + 2 * words] = (a ^ int.from_bytes(p0, 'big')).to_bytes(words, 'big')


def _bcd(v): return v // 10 << 4 | v % 10


def build_sector(lba, data):
    if len(data) > DATA: raise ValueError(f'{len(data)} bytes for one sector')
    m, rest = divmod(lba + 150, 75 * 60)
    sec, frame = divmod(rest, 75)
    s = bytearray(SECTOR)
    s[0:12] = SYNC
    s[12:16] = bytes((_bcd(m), _bcd(sec), _bcd(frame), 1))
    s[16:16 + len(data)] = data
    s[0x810:0x814] = struct.pack('<I', edc(s[0:0x810]))
    ecc_pq(s, 86, 24, 2, 86, 0x81C)
    ecc_pq(s, 52, 43, 86, 88, 0x8C8)
    return bytes(s)
