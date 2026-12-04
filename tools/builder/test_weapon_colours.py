"""weapon_colours.py (WEAPON_COLOURS data, 4 Dec 2026): python -I tools/builder/test_weapon_colours.py

  - the item rows: every item's row decoded as the C does (weapon_colours.h wc_apply: id and mask from the first two bytes, blade / guard /
    grip, then the colours the mask names) gives, for each role code, the colour weaponcolour.colour_of() gives that role
  - role blobs: run-length round trip, polygon counts kept
  - the header: the counts it declares are the arrays' lengths, equal blobs are shared
  - (with the S3 disc: its Sword models' hash is stable and a changed point changes it)"""
import os, sys, struct, unittest
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import weapon_colours as W

wc = W._wc()


def c_decode(rows, item, pal):
    """the C's reading of the item table: {code: palette word} for the item, or None (a loop of wc_apply)"""
    i = 0
    while rows[i] | rows[i + 1]:
        mask = rows[i + 1] >> 1
        n = bin(mask).count('1')
        if rows[i] | (rows[i + 1] & 1) << 8 == item:
            o = i + 5
            opt = []
            for j in range(6):
                if mask & 1: opt.append(pal[rows[o]]); o += 1
                else: opt.append(0)
                mask >>= 1
            col = [0] * 11
            col[1] = pal[rows[i + 2]]
            col[2] = opt[0] or col[1]
            col[3] = opt[1] or col[1]
            col[4] = opt[1] or col[2]
            col[5] = opt[2] or col[1]
            col[6] = pal[rows[i + 4]]
            col[7] = pal[rows[i + 3]]
            col[8] = opt[3] or col[7]
            col[9] = opt[4] or col[7]
            col[10] = opt[5] or col[1]
            return col
        i += 5 + n
    return None


class Items(unittest.TestCase):
    def test_every_item_every_role(self):
        pal, rows = W.item_tables()
        specs = wc.specs()
        self.assertEqual(rows[-2:], b'\0\0')
        n = 0
        for key, s in specs.items():
            col = c_decode(rows, W.game_id(int(key, 16), s.get('name')), pal)
            self.assertIsNotNone(col, key)
            for code in range(1, 11):
                self.assertEqual(col[code], wc.word(W.resolve(s, code)), f'{key} {s["name"]} code {code}')
                n += 1
        self.assertEqual(n, 10 * len(specs))

    def test_resolve_is_colour_of(self):
        """the codes are weaponcolour.colour_of's roles (and its upper flag)"""
        for s in wc.specs().values():
            self.assertEqual(W.resolve(s, 1), wc.colour_of(s, 'blade'))
            self.assertEqual(W.resolve(s, 2), wc.colour_of(s, 'blade', True))
            self.assertEqual(W.resolve(s, 3), wc.colour_of(s, 'tip'))
            self.assertEqual(W.resolve(s, 4), wc.colour_of(s, 'tip', True))
            self.assertEqual(W.resolve(s, 5), wc.colour_of(s, 'middle'))
            self.assertEqual(W.resolve(s, 6), wc.colour_of(s, 'grip'))
            self.assertEqual(W.resolve(s, 7), wc.colour_of(s, 'guard'))
            self.assertEqual(W.resolve(s, 8), wc.colour_of(s, 'jewel'))
            self.assertEqual(W.resolve(s, 9), wc.colour_of(s, 'pommel'))
            self.assertEqual(W.resolve(s, 10), s.get('inner') or wc.colour_of(s, 'inner'))

    def test_s1_items_use_the_registry_ids(self):
        """Gladius, Dark Rapier, Pulsar Shot, Negate Cane, Spark Blade are 0x12C-0x131 in the engine, not SF3X's 0x1D0-0x1D5"""
        pal, rows = W.item_tables()
        for sf3x, reg in ((0x1D0, 0x12C), (0x1D1, 0x12D), (0x1D2, 0x12E), (0x1D4, 0x130), (0x1D5, 0x131)):
            self.assertEqual(W.game_id(sf3x, {0x12C: 'Gladius', 0x12D: 'Dark Rapier', 0x12E: 'Pulsar Shot', 0x130: 'Negate Cane', 0x131: 'Spark Blade'}[reg]), reg)
            self.assertIsNotNone(c_decode(rows, reg, pal), hex(reg))
            self.assertIsNone(c_decode(rows, sf3x, pal), hex(sf3x))
        self.assertEqual(W.game_id(0x0AB), 0x0AB)

    def test_unknown_item_is_absent(self):
        pal, rows = W.item_tables()
        self.assertIsNone(c_decode(rows, 0x1FF, pal))
        self.assertIsNone(c_decode(rows, 0x000, pal))


class Blobs(unittest.TestCase):
    def test_round_trip(self):
        for codes in ([0], [1] * 40, [1, 2, 3, 3, 3, 0, 0, 10] * 7, [7] * 16, [7] * 17, list(range(11)) * 3):
            b = W.blob(codes)
            self.assertEqual(b[0], len(codes))
            self.assertEqual(W.unblob(b), (codes, []))
        b = W.blob([1, 1, 6], [(0x01, 200), (0x3A, 7)])
        self.assertEqual(W.unblob(b), ([1, 1, 6], [(0x01, 200), (0x3A, 7)]))

    def test_header_counts_and_sharing(self):
        pal, rows = W.item_tables()
        m = {0x11110001: dict(blob=W.blob([1, 1, 6]), t0=0), 0x22220002: dict(blob=W.blob([1, 1, 6]), t0=0), 0x33330003: dict(blob=W.blob([7, 7]), t0=0)}
        hs, idx, blobs, offs, roles = W.layout(m)
        self.assertEqual(len(blobs), 2)
        self.assertEqual(idx[0], idx[1])
        text = W.header_text(pal, rows, m)
        self.assertIn('#define WC_MODELS 3', text)
        self.assertEqual(text.count('0x1111'), 1)
        self.assertEqual(sum(1 for ln in text.splitlines() if ln.startswith('#define WC_ITEMS_INIT')), 1)


class Hash(unittest.TestCase):
    def test_hash_reacts_to_points_polygons_and_attributes(self):
        # one record: 3 points, 1 polygon (a triangle), 1 attribute
        m = bytearray(256)
        pt, pl, at = 64, 128, 192
        struct.pack_into('>6I', m, 0, pt, 3, pl, 1, at, 0)
        for i in range(9): struct.pack_into('>i', m, pt + 4 * i, 65536 * (i + 1))
        struct.pack_into('>4H', m, pl + 12, 0, 1, 2, 2)
        struct.pack_into('>HHHHHH', m, at, 0, 5, 0x04C4, 0x8123, 0, 0x0004)
        h0 = W.record_hash(bytes(m), 0)
        self.assertEqual(h0, W.record_hash(bytes(m), 0))
        for where, v in ((pt, 7), (pl + 12, 9), (at + 6, 0x77), (at + 10, 2), (at + 2, 3)):
            n = bytearray(m); n[where] ^= v
            self.assertNotEqual(W.record_hash(bytes(n), 0), h0, where)
        n = bytearray(m); n[at + 8] ^= 0xFF                      # the Gouraud table word (+8) is not in the hash
        self.assertEqual(W.record_hash(bytes(n), 0), h0)
        n = bytearray(m); n[at + 4] ^= 0x10                      # nor the draw mode (+4: x014_list_fix sets a bit)
        self.assertEqual(W.record_hash(bytes(n), 0), h0)


if __name__ == '__main__':
    unittest.main()
