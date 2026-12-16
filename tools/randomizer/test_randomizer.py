"""Tests for the randomizer tools (docs/RANDOMIZER.md): the character swap, the item randomizer, the
item catalogue, the importer's checks and x8view. The disc tests need a translated S3 image (SF3_S3_IMAGE,
default the one next to the repository) and are skipped without it; the all-scenario tests use the
other discs of tools/text/x5lib.py DISCS where they exist.

    python -I test_randomizer.py [-v]
"""
import os, sys, json, csv, struct, random, tempfile, unittest, collections
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(REPO, 'patches', 'sf3x'))
import s3_swap, s3_items, s3_enemies, charspec, importer, scenario, item_catalog
import chpset
sys.path.insert(0, os.path.join(REPO, 'tools', 'text'))
import x5lib
from dfr_apply import dfr_patch

IMAGE = os.environ.get('SF3_S3_IMAGE', os.path.join(REPO, '..', 'GS-9203_V1.001.bin'))
HAVE_DISC = os.path.exists(IMAGE)
_disc = None


def disc():
    global _disc
    if _disc is None: _disc = s3_swap.Disc(IMAGE)
    return _disc


def table_rows(mod, d, name, off, size):
    """the rows of a table ended by 0xFF, as the mod leaves the file"""
    x, out = (bytes(mod.new[name]) if name in mod.new else d.read(name)), []
    while x[off] != 0xFF: out.append(x[off:off + size]); off += size
    return out


class Patched:
    """a disc whose files are read through a mod folder, as the wizard would apply it"""
    def __init__(self, base, folder):
        self.base, self.files, self.by_index, self.new = base, base.files, base.by_index, {}
        for fn in os.listdir(folder):
            p = os.path.join(folder, fn)
            if fn.endswith('.DFR'):
                name = fn[:-4]
                self.new[name] = dfr_patch(base.read(name), open(p, encoding='utf-8-sig').read())
            else:
                self.new[fn] = open(p, 'rb').read()

    def read(self, name):
        return self.new.get(name) or self.base.read(name)


def write_mod(mod, title='t'):
    out = tempfile.mkdtemp(prefix='rando_')
    mod.write(out, title, 'test')
    return Patched(mod.disc, os.path.join(out, title, 'GS-9203'))


class ModRecords(unittest.TestCase):
    """Mod.records: applied to the old file, the records give exactly the new file"""
    class Fake:
        def __init__(self, data): self.data = data
        def read(self, name): return self.data

    def test_random_edits(self):
        rng = random.Random(5)
        for trial in range(200):
            old = bytes(rng.randrange(256) for _ in range(rng.randrange(1, 300)))
            mod = s3_swap.Mod(self.Fake(old))
            new = bytearray(old)
            for _ in range(rng.randrange(0, 12)):
                o = rng.randrange(len(old)); n = rng.randrange(1, 20)
                new[o:o + n] = bytes(rng.randrange(256) for _ in range(len(new[o:o + n])))
            mod.new['F'] = new
            text = ''.join(f'{o:X},{a.hex()},{b.hex()}\n' for o, a, b in mod.records('F'))
            self.assertEqual(dfr_patch(old, text), bytes(new), f'trial {trial}')


@unittest.skipUnless(HAVE_DISC, f'no S3 image at {IMAGE}')
class Swap(unittest.TestCase):
    def check_moved(self, new_of):
        d0 = disc(); mod = s3_swap.swap(d0, new_of, names=True); d1 = write_mod(mod)
        inv = {s: p for p, s in new_of.items()}
        # X033 stats/start rows and X024 promotions: the character byte follows the character
        for name, base, size in (('X033.BIN', s3_swap.STATS, s3_swap.STATS_LEN), ('X033.BIN', s3_swap.START, s3_swap.START_LEN),
                                 ('X024.BIN', s3_swap.PROMO, 4)):
            a, b = s3_swap.rows_by_char(d0.read(name), base, size), s3_swap.rows_by_char(d1.read(name), base, size)
            for s, p in inv.items():
                self.assertEqual(sorted(b.get(p, [])), sorted(a.get(s, [])), f'{name} rows of {s} -> {p}')
        x22a, x22b = d0.read('X022.BIN'), d1.read('X022.BIN')
        for p, s in new_of.items():
            for t in range(3):
                f = s3_swap.FACES
                self.assertEqual(x22b[f + 12 * (p + 60 * t):][:12], x22a[f + 12 * (s + 60 * t):][:12], 'dialogue face')
            for name, base in s3_swap.MODELS.items():
                self.assertEqual(d1.read(name)[base + 12 * p:][:12], d0.read(name)[base + 12 * s:][:12], name)
            for name, base, kind in (('X007.BIN', s3_swap.BATTLE_ROWS, 'CBP'), ('X022.BIN', s3_swap.FIELD_ROWS, 'CBF')):
                row = d1.read(name)[base + 28 * p:][:28]
                self.assertEqual(struct.unpack_from('>H', row)[0], p)
                self.assertEqual(row[2:], d0.read(name)[base + 28 * s + 2:][:26])
                sets = d1.read(f'{kind}{s:02d}.CHP')
                for k in range(6):
                    sec = struct.unpack_from('>H', row, 4 + 4 * k)[0]
                    self.assertEqual(struct.unpack_from('>H', sets, sec * 0x800)[0], p, f'{kind}{s:02d} set at {sec:#x}')
            for t in range(3):
                a = d0.read(f'FACE64{"ABC"[s // 20]}.DAT')[(3 + 3 * (s % 20) + t) * 0x2000:][:0x2000]
                b = d1.read(f'FACE64{"ABC"[p // 20]}.DAT')[(3 + 3 * (p % 20) + t) * 0x2000:][:0x2000]
                self.assertEqual(a, b, f'FACE64 {p} tier {t}')
        names = s3_swap.x5lib.X5(d1.read('X5DREAM.BIN'), '').strings
        old = s3_swap.x5lib.X5(d0.read('X5DREAM.BIN'), '').strings
        for p, s in new_of.items():
            self.assertEqual(names[s3_swap.NAMES + p], old[s3_swap.NAMES + s], 'name')
        self.assertEqual(len(names), len(old))
        return d1

    def test_two_cycle(self):
        self.check_moved({30: 33, 33: 30})

    def test_three_cycle_across_portrait_files(self):
        self.check_moved({30: 33, 33: 40, 40: 30})

    def test_swap_back_restores(self):
        d1 = self.check_moved({40: 43, 43: 40})
        mod2 = s3_swap.swap(d1, {40: 43, 43: 40}, names=False)
        for name, data in mod2.new.items():
            self.assertEqual(bytes(data), disc().read(name), f'{name} after swapping back')

    def test_refuses(self):
        for pairs in (['0=7', '7=0'], ['59=58', '58=59'], ['30=33'], ['30=33', '30=30'], ['x=1']):
            with self.assertRaises(SystemExit):
                sys.argv = ['s3_swap.py', IMAGE, tempfile.mkdtemp(), *pairs]
                s3_swap.main()

    def test_rogan_and_stray_set_ids(self):
        """CBP41/CBF41 register under 0x36 on the disc; the moved sets answer to their new slot"""
        self.check_moved({41: 42, 42: 41})
        self.check_moved({55: 56, 56: 55})

    def face32(self, d, f, c, t):
        offs, _, pal = s3_swap.face32_parts(d.read(f))
        o = offs[4 * c + t]
        return None if o == -1 else (s3_swap.face32_pixels(d.read(f), o), pal)

    def test_face32_rebuild_is_identity(self):
        for f in s3_swap.FACE32:
            d = disc().read(f)
            self.assertEqual(s3_swap.rebuild_face32(d, s3_swap.face32_parts(d)[0], {}), d, f)

    def test_face32_across_files(self):
        new_of = {5: 26, 26: 43, 43: 5, 31: 33, 33: 31}
        d0 = disc(); mod = s3_swap.swap(d0, new_of, names=False); d1 = write_mod(mod)
        self.assertTrue(mod.whole, 'some faces needed re-colouring')
        for f, data in mod.whole.items():
            if f.startswith('FACE32'): self.assertLessEqual(len(data), s3_swap.FACE32_LIMIT, f)
        rgb = lambda pal, px: [pal[i] for i in px]
        for f in s3_swap.FACE32:
            for p, s in new_of.items():
                for t in range(3):
                    before, after = self.face32(d0, f, p, t), self.face32(d1, f, p, t)
                    if before is None:
                        self.assertIsNone(after); continue
                    own = self.face32(d0, f, s, t)
                    want = own if own else self.face32(d0, 'FACE32D.DAT', s, t)
                    if own:
                        self.assertEqual(after[0], own[0], f'{f} {p}<-{s} tier {t}')
                    else:                     # re-coloured: every pixel the nearest colour of the D picture
                        self.assertEqual(after[0], s3_swap.recolour(want[0], want[1], after[1]), f'{f} {p}<-{s} tier {t}')

    def test_many_pairs_title(self):
        out = tempfile.mkdtemp()
        slots = [c for c in range(1, 59) if c not in s3_swap.LEADERS]
        sys.argv = ['s3_swap.py', IMAGE, out, *[f'{p}={s}' for p, s in zip(slots, slots[1:] + slots[:1])], '--no-names']
        s3_swap.main()
        self.assertTrue(any(n.startswith('Character swap (') for n in os.listdir(out)))
        sys.argv = ['s3_swap.py', IMAGE, tempfile.mkdtemp(), '05=06', '06=05', '--no-names']
        s3_swap.main()


@unittest.skipUnless(HAVE_DISC, f'no S3 image at {IMAGE}')
class Items(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.items = s3_items.item_table(disc())
        cls.pool_of = {it['id']: s3_items.default_pool(it) for it in cls.items}
        cls.pls = s3_items.placements(disc())

    def test_table_and_pools(self):
        self.assertEqual(len(self.items), 300)
        self.assertEqual(self.items[0x54]['name'], 'Medical Herb')
        for i in (0xE2, 0xEF, 0xF0, 0x100, 0x101, 0xE9):      # keys, Orb, cursed-on weapons, a ruin map
            self.assertEqual(self.pool_of[i], s3_items.FIXED, self.items[i]['name'])
        self.assertEqual(self.pool_of[0x54], 'Healing')

    def test_placements(self):
        kinds = collections.Counter(pl.kind for pl in self.pls)
        for k in s3_items.FOUND + s3_items.STORE:
            if k != 'held': self.assertGreater(kinds[k], 0, k)      # S3's enemies hold nothing (S2 has one)
        self.assertEqual(len({(pl.file, pl.off) for pl in self.pls}), len(self.pls))
        for pl in self.pls: self.assertTrue(0 < pl.item < 300, pl.where)

    def test_shuffle_keeps_pools_and_counts(self):
        new, log = s3_items.randomize(self.pls, self.pool_of, seed=7)
        for pl in self.pls:
            got = new.get((pl.file, pl.off), pl.item)
            self.assertEqual(self.pool_of.get(got), self.pool_of.get(pl.item), pl.where)
            if self.pool_of[pl.item] == s3_items.FIXED: self.assertEqual(got, pl.item)
        groups = collections.defaultdict(set)
        for pl in self.pls:
            if pl.kind in s3_items.FOUND: groups[pl.group].add(new.get((pl.file, pl.off), pl.item))
        for g, s in groups.items(): self.assertEqual(len(s), 1, f'group {g} got {s}')
        before, after = collections.Counter(), collections.Counter()
        seen = set()
        for pl in self.pls:
            if pl.kind in s3_items.FOUND and pl.group not in seen:
                seen.add(pl.group); before[pl.item] += 1; after[new.get((pl.file, pl.off), pl.item)] += 1
        self.assertEqual(before, after, 'shuffle keeps the found items')

    def test_store_lists_no_repeats(self):
        new, _ = s3_items.randomize(self.pls, self.pool_of, seed=3)
        lists = collections.defaultdict(list)
        for pl in self.pls:
            if pl.kind in s3_items.STORE:
                lists[pl.where.rsplit(' item ', 1)[0]].append(new.get((pl.file, pl.off), pl.item))
        for k, v in lists.items(): self.assertEqual(len(v), len(set(v)), k)

    def test_seed_determines_result(self):
        a, _ = s3_items.randomize(self.pls, self.pool_of, seed=11)
        b, _ = s3_items.randomize(self.pls, self.pool_of, seed=11)
        c, _ = s3_items.randomize(self.pls, self.pool_of, seed=12)
        self.assertEqual(a, b); self.assertNotEqual(a, c)

    def test_sources_and_random_mode(self):
        new, _ = s3_items.randomize(self.pls, self.pool_of, seed=2, mode='random', sources=('chest',))
        kinds = {pl.kind for pl in self.pls if (pl.file, pl.off) in new}
        self.assertEqual(kinds, {'chest'})

    def test_mod_reads_back(self):
        new, _ = s3_items.randomize(self.pls, self.pool_of, seed=9)
        d1 = write_mod(s3_items.apply(disc(), self.pls, new))
        again = {(pl.file, pl.off): pl.item for pl in s3_items.placements(d1)}
        for pl in self.pls:
            self.assertEqual(again[(pl.file, pl.off)], new.get((pl.file, pl.off), pl.item), pl.where)


@unittest.skipUnless(HAVE_DISC, f'no S3 image at {IMAGE}')
class Catalogue(unittest.TestCase):
    """the shared per-scenario tables (scenario.py) and the all-scenario item list"""
    def test_s3_tables(self):
        g = scenario.Game(disc())
        self.assertEqual(g.tag, 'S3')
        self.assertEqual(g.monster_name(0x65), 'Garzel')
        self.assertEqual(g.where('X1BTL301.BIN')[1], 'HNSNOP.MPD')
        self.assertEqual(len(g.battles()), 40)                 # 301-339 and the unused 399
        towns = g.shop_towns()
        self.assertIn(('weapon shop', 6, 'X1BEERIN.BIN'), towns[6])
        self.assertIn(('item shop', 106, 'X1BEERIN.BIN'), towns[26])
        # churches load at the shop module's address and call it with 3 and no lines: only X1DST_I's shop 3 counts
        self.assertEqual(towns[3], [('weapon shop', 3, 'X1DST_I.BIN')])

    def test_rows(self):
        rows = item_catalog.rows_for(scenario.Game(disc()))
        kinds = collections.Counter(r['kind'] for r in rows)
        self.assertEqual((kinds['chest'], kinds['locked'], kinds['barrel'], kinds['drop']), (161, 7, 7, 149))
        for r in rows:
            self.assertTrue(r['item'], r)
            if r['kind'] in ('chest', 'locked', 'barrel') and r['scene'] != 'X1BTL399.BIN':
                self.assertTrue(r['map'] and r['scene'], r)
        chest = next(r for r in rows if r['scene'] == 'X1BTL301.BIN' and r['kind'] == 'chest')
        self.assertEqual((chest['item'], chest['battle']), ('Fairy Powder', '301'))

    def test_other_scenarios(self):
        expect = {'S1': ('MK-81383', 135, 27), 'S2': ('GS-9188', 165, 13), 'PD': ('6106979', 1, 0)}
        found = 0
        for tag, (code, chests, locked) in expect.items():
            if not os.path.exists(x5lib.DISCS[tag]): continue
            found += 1
            g = scenario.Game(s3_swap.Disc(x5lib.DISCS[tag]))
            self.assertEqual((g.tag, g.c['product']), (tag, code))
            kinds = collections.Counter(pl.kind for pl in scenario.placements(g))
            self.assertEqual((kinds['chest'], kinds['locked']), (chests, locked), tag)
            self.assertTrue(all(it['name'] for it in g.items()[1:200]), tag)
        if not found: self.skipTest('no S1, S2 or PD image')


def unit_sprites_missing(game, mons, x1, sheet_data):
    """placed units of a battle whose map set is not on its sheet (barrels, gates and other map objects have none)"""
    ids = {e['id'] for e in chpset.entries(sheet_data)}
    d = game.read(x1); out = []
    for t, i, s in game.slots(x1, d):
        m = scenario.s16(d, s)
        if 0 <= m < mons.n and scenario.s16(d, s + 2) != -1 and mons.set_size(m) > 32 and mons.sprite(m) not in ids:
            out.append((t, i, m))
    return out


@unittest.skipUnless(HAVE_DISC, f'no S3 image at {IMAGE}')
class Enemies(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.game = scenario.Game(disc())
        cls.mons = s3_enemies.Monsters(cls.game)
        cls.pools = {m: s3_enemies.default_pool(cls.mons, m) for m in range(cls.mons.n)}
        cls.plan = s3_enemies.Plan(cls.game, cls.mons, cls.pools, 5).run()
        cls.patched = write_mod(s3_enemies.apply(cls.game, cls.plan))
        cls.pgame = scenario.Game(cls.patched)

    def test_default_pools(self):
        P = self.pools
        for m in (0x5F, 0xB7, 0xBC, 0x6A, 0x47, 0x91, 0xB5):          # barrel, tokens, Titan, thief, Bulzome, cannon
            self.assertEqual(P[m][0], s3_enemies.FIXED, hex(m))
        self.assertEqual(P[0x73], ('Boss 20-29', s3_enemies.STORY))     # Defenda
        self.assertEqual(P[0x0F][1], s3_enemies.BATTLE)                  # Lizardman
        self.assertEqual(P[0x92][0], P[0x98][0], 'the two Goriate records share a look and a pool')

    def test_original_sheets_hold_their_units(self):
        # but two sets the battle preloads from ENEMYS.CHP (X007 0x06054A30, game variables 0x180 + 8k):
        # 324's High Shinobi, 327's Blue Priests
        preloaded = {'X1BTL324.BIN': {0xBD}, 'X1BTL327.BIN': {0x41}}
        for x1, sheet in self.plan.sheet_of.items():
            miss = unit_sprites_missing(self.game, self.mons, x1, self.game.read(sheet))
            self.assertEqual({m for t, i, m in miss}, preloaded.get(x1, set()), x1)

    def test_every_unit_has_its_sprite(self):
        changed = 0
        for x1, sheet in self.plan.sheet_of.items():
            was = set(unit_sprites_missing(self.game, self.mons, x1, self.game.read(sheet)))
            now = set(unit_sprites_missing(self.pgame, self.mons, x1, self.patched.read(sheet)))
            self.assertEqual(now - was, set(), x1)
            self.assertLessEqual(len(self.patched.read(sheet)), self.plan.battle_limit, sheet)
            changed += self.patched.read(x1) != self.game.read(x1)
        self.assertGreater(changed, 30)

    def test_pools_scopes_and_counts(self):
        story = self.plan.story
        for x1, mp in self.plan.maps.items():
            before = s3_enemies.enemy_types(self.game, x1)
            after = s3_enemies.enemy_types(self.pgame, x1)
            for m, slots in before.items():
                new = mp.get(m, m)
                self.assertEqual(self.pools[new][0], self.pools[m][0], (x1, hex(m), hex(new)))
                if self.pools[m][1] == s3_enemies.STORY: self.assertEqual(new, story.get(m, m), (x1, hex(m)))
                self.assertEqual(set(slots) - set(after.get(new, [])), set(), (x1, hex(m)))   # all X became Y
            looks = [self.mons.idx(mp.get(m, m)) for m in before]
            self.assertEqual(len(looks), len(set(looks)), f'{x1}: two types share a look')

    def test_story_is_a_permutation_without_fixed_points(self):
        groups = collections.defaultdict(set)
        for b, r in self.plan.story.items(): groups[self.pools[b][0]].add(self.mons.idx(b))
        for b, r in self.plan.story.items():
            if len(groups[self.pools[b][0]]) > 1: self.assertNotEqual(self.mons.idx(b), self.mons.idx(r), hex(b))
        for pool, idxs in groups.items():
            self.assertEqual({self.mons.idx(r) for b, r in self.plan.story.items() if self.pools[b][0] == pool}, idxs, pool)

    def test_story_looks_and_faces(self):
        """room and cutscene sheets keep their size and every byte outside the old set's block; an id whose new
        look went in shows it with the new portrait, one that could not keeps both"""
        faces = s3_enemies.Monsters(self.pgame).face_of
        old_faces = self.mons.face_of
        looks = {k: v for k, v in self.plan.story_looks().items() if k not in self.plan.unpatched}
        done = 0
        for n, new in self.plan.sheets.items():
            if n in self.plan.groups: continue
            orig = self.game.read(n)
            self.assertEqual(len(new), len(orig), n)
            es = chpset.entries(orig)
            on = self.plan.looks_on(looks, n)
            spans = [sp for e in es if e['id'] in on for sp in s3_enemies.set_spans(orig, e)]
            entries = [(e['at'], e['at'] + 0x18) for e in es if e['id'] in on]
            keep = bytearray(orig); now = bytearray(new)
            for lo, hi in spans + entries: keep[lo:hi] = bytes(hi - lo); now[lo:hi] = bytes(hi - lo)
            self.assertEqual(now, keep, f'{n}: bytes outside the replaced blocks changed')
            for e in es:
                if e['id'] in on:
                    got = s3_enemies.spritesets.cut(new, e['id']); r, st = on[e['id']][1]
                    full = s3_enemies.padded(st, len(got['scripts']), len(got['frame_of']))
                    k = len(got['frames'])                     # fewer poses when the old set's bytes are short
                    want = full if k == len(full['frames']) else s3_enemies.fewer_poses(full, k)
                    self.assertTrue(s3_enemies.spritesets.same(got, want), (n, hex(e['id'])))
                    done += 1
        self.assertGreater(done, 0)
        for b, r in self.plan.story.items():
            k = self.mons.sprite(b)
            if b == r or k not in old_faces: continue
            if any(x in self.plan.unpatched for x in self.plan.keys_of(b)): self.assertEqual(faces.get(k), old_faces[k], hex(b))
            else: self.assertEqual(faces.get(k), self.mons.face(r), hex(b))
        for x1, off, size, f in self.plan.face_patches():         # say_face portraits follow
            self.assertEqual(int.from_bytes(self.patched.read(x1)[off:off + size], 'big'), f, (x1, off))

    def test_seed(self):
        a = s3_enemies.Plan(self.game, self.mons, self.pools, 5)
        b = s3_enemies.Plan(self.game, self.mons, self.pools, 6)
        self.assertEqual(a.story, self.plan.story); self.assertNotEqual(a.story, b.story)


def tiny_x8(codes, mesh_pad=0, attacks=0, loads=(), bodies=()):
    """a minimal X8PC sub-model: one 8 x 1 texture, one textured quad, animations with the given codes; loads: more
    records (code, start, frames) that load (start | 0x1000), bodies: their chunks (after `attacks` empty ones)"""
    tex = struct.pack('>III', 12, 1, 8) + struct.pack('>HHHH', 8, 1, 0, 0)
    words = struct.pack('>H', 0x0080) + struct.pack('>8H', *[0x8000 | (31 << k % 3 * 5) for k in range(8)]) + bytes(2)
    pts = b''.join(struct.pack('>3i', x << 16, y << 16, 0) for x, y in ((-1, -2), (1, -2), (1, 0), (-1, 0)))
    poly = bytes(12) + struct.pack('>4H', 0, 1, 2, 3)
    attr = struct.pack('>BBHHHHH', 0, 0, 0, 0, 0, 0, 2)
    # {?, hierarchy 0x10, part table 0x14, no weapon}, push part pop, one part, points 0x30, polygon 0x60, attributes 0x74
    mesh = (struct.pack('>4I', 0, 0x10, 0x14, 0xFFFFFFFF) + b'\xfd\x00\xfe\x00'
            + struct.pack('>7I', 0x30, 4, 0x60, 1, 0x74, 0x80, 0xFFFFFFFF) + pts + poly + attr + bytes(mesh_pad))
    anim = (bytes(0x1C) + b''.join(struct.pack('>HHHHI', 1, 10, c, 0, 0) for c in codes)
            + b''.join(struct.pack('>HHHHI', 0x1000 | s, n, c, 0, 0) for c, s, n in loads) + b'\xff\xff' + bytes(10))
    chunks = [tex, words, mesh, anim] + [bytes(16)] * attacks + list(bodies)
    head, body, off = bytearray(), bytearray(), 0x800
    for c in chunks:
        room = (len(c) + 0x7FF) & ~0x7FF
        head += struct.pack('>IIII', off, len(c), room, 0); body += c + bytes(room - len(c)); off += room
    return bytes(head + bytes(0x800 - len(head)) + body)


def pack_anim(samples):
    """16-bit samples packed so that X014 0x06099D24 (x8view.unpack_anim) gives them back: each the difference from
    its channel's prediction, zigzag-coded, raw or (two samples after a code below 0x249) in the bit stream"""
    M, raw, bits = 0xFFFFFFFF, [], []
    a = h = m = m2 = 0
    for s in samples:
        dlt = (s - a) & 0xFFFF
        x = 2 * dlt if dlt < 0x8000 else 2 * (0x10000 - dlt) - 1
        if not m:
            raw.append(x)
        else:
            j = base = 0
            while x >= base * 8 + 1: base = base * 8 + 1; j += 1
            bits += [1] * j + [0] + [(x - base) >> (3 * j - 1 - i) & 1 for i in range(3 * j)]
        v = ((x >> 1) ^ (-(x & 1) & M)) + a & M
        t = v * 2 - h & M
        h = (v << 16 | h >> 16) & M
        a = (t << 16 | a >> 16) & M
        m, m2 = m2, x < 0x249
    head = struct.pack(f'>I4x{len(raw)}H', len(samples), *raw)
    head += bytes(-len(head) % 4)
    bits += [0] * (-len(bits) % 32)
    words = [int(''.join(map(str, bits[i:i + 32])), 2) for i in range(0, len(bits), 32)]
    return head[:4] + struct.pack('>I', len(head) - 4) + head[8:] + struct.pack(f'>{len(words)}I', *words)


def anim_chunk(first, last):
    """a loadable animation chunk with one track keying frames first to last (x8view.anim_keys)"""
    keys = sorted(set(range(first, last + 1, 5)) | {last})
    tab = struct.pack(f'>{len(keys)}H', *keys)
    w0 = (4 + len(tab) + 3) & ~3
    u = (struct.pack('>I', w0) + tab + bytes(w0 - 4 - len(tab)) + struct.pack('>6I40x', len(keys), 1, 1, 4, 4, 4)
         + struct.pack('>I60x', 0xFFFFFFFF))
    return pack_anim(list(struct.unpack(f'>{len(u) // 2}H', u)))


class X8Loadable(unittest.TestCase):
    """x8view.fix_loadable: one loadable entry per record that loads, the chunk holding its frames (packs on monster
    rigs, Higins and Jaro, had more such records than chunks: X014 crashed on the first past them)"""
    def test_unpack(self):
        import x8view
        rnd = random.Random(5)
        s = [rnd.randrange(0x10000) for _ in range(50)] + [100 + k for k in range(40)] + [7] * 30
        self.assertEqual(x8view.unpack_anim(pack_anim(s)), s)
        self.assertEqual(x8view.anim_keys(anim_chunk(100, 190)), (100, 190))

    def test_repair(self):
        import x8view, packart
        att, spell = anim_chunk(100, 190), anim_chunk(300, 350)
        # as X014 pairs them: Attack close the attack's chunk, Item (the attack's frames) the spell's, Magic none
        loads = [(0x30, 100, 91), (0x50, 100, 91), (0x40, 300, 51)]
        d = tiny_x8(ALL_CODES[:3] + [0x80, 0x90, 0xA0], loads=loads, bodies=[att, spell])
        m = x8view.Model(d)
        self.assertEqual(m.problems(), [])
        new, note = x8view.fix_loadable(d)
        self.assertEqual([c['off'] for c in x8view.chunks(new)[4:]], [m.chunks[k]['off'] for k in (4, 4, 5)])
        self.assertEqual(new[0x800:], d[0x800:], 'the chunks stay where they are')
        self.assertEqual(x8view.fix_loadable(new), (new, ''))
        good = tiny_x8(ALL_CODES[:3], loads=[(0x30, 100, 91), (0x40, 300, 51)], bodies=[att, spell])
        self.assertEqual(x8view.fix_loadable(good), (good, ''))
        lost = tiny_x8(ALL_CODES[:3], loads=loads + [(0x60, 400, 20)], bodies=[att, spell])
        self.assertIn('frames 400-419', ' '.join(x8view.Model(lost).problems()))
        # packart re-pairs a pack's models as they go in and refuses one it can't mend
        pack = tempfile.mkdtemp(prefix='pack_')
        meta = dict(charspec.default_meta(), stages=['P1'], weapons=['Spear'])
        os.makedirs(os.path.join(pack, 'P1', 'model1'))
        p = os.path.join(pack, 'P1', 'model1', 'model.x8')
        with open(p, 'wb') as f: f.write(d)
        notes = []
        self.assertEqual(packart.pack_models(pack, meta, 0x10, notes)[0][1], new)
        self.assertEqual(len(notes), 1)
        with open(p, 'wb') as f: f.write(lost)
        with self.assertRaises(SystemExit): packart.pack_models(pack, meta, 0x10)


ALL_CODES = [0x00, 0x10, 0x20, 0x30, 0x50, 0x70, 0x80, 0x90, 0xA0]
FIELD_B =[('Walking', 5), ('Idle (Field)', 2), ('Nodding', 2), ('ShakingHead', 2)]   # Arthur's naming
FIELD_A = [('Walking', 4), ('Idle (Field)', 3), ('Nodding', 2), ('ShakingHead', 2)]   # Julian's
BATTLE = [('Walking', 5), ('Idle (Battle)', 3)]


class Importer(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.mkdtemp(prefix='pack_')
        self.m = importer.new_manifest()
        self.m['meta'].update(name='Tester', csv_key='Tester', stages=['U'], weapons=['Sword'])

    def png(self, rel, w, h):
        p = os.path.join(self.dir, *rel.split('/')); os.makedirs(os.path.dirname(p), exist_ok=True)
        try:
            from PIL import Image
            Image.new('RGBA', (w, h)).save(p)
        except ImportError:
            import zlib
            raw = b''.join(b'\0' + bytes(4 * w) for _ in range(h))
            chunk = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)
            with open(p, 'wb') as f:
                f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
                        + chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b''))
        return p

    def frames(self, folder, poses, dirs=4, size=(40, 40), skip=()):
        for p, k in poses:
            for n in range(1, k + 1):
                for d in charspec.DIRECTIONS[dirs]:
                    if f'{p} {n}_{d}' not in skip: self.png(f'{folder}/{p} {n}_{d}.png', *size)
        return folder

    def x8(self, rel, *a, **k):
        p = os.path.join(self.dir, *rel.split('/')); os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f: f.write(tiny_x8(*a, **k))
        return rel

    def item(self, ident):
        return next(it for it in charspec.items(self.m['meta'], self.m['files']) if it['id'] == ident)

    def problem(self, ident, value):
        self.m['files'][ident] = value
        return importer.check_entry(self.item(ident), value, self.m, self.dir)

    def test_portrait_sizes(self):
        self.png('U/portrait/portrait.png', 64, 64); self.png('U/portrait/bad.png', 60, 64)
        self.assertEqual(self.problem('U/portrait/portrait', 'U/portrait/portrait.png'), '')
        self.assertIn('expected 64 x 64', self.problem('U/portrait/portrait', 'U/portrait/bad.png'))
        self.png('U/portrait/face_sheet.png', 384, 128)
        self.assertEqual(self.problem('U/portrait/face_sheet', 'U/portrait/face_sheet.png'), '')

    def test_set_structure(self):
        ok = lambda folder, key='field': self.problem(f'U/sprites/{key}', folder)
        self.assertEqual(ok(self.frames('U/sprites/b', FIELD_B)), '')
        self.assertEqual(ok(self.frames('U/sprites/a', FIELD_A)), '', 'Julian\'s naming')
        self.assertEqual(ok(self.frames('U/sprites/s', [('Walking', 4), ('Idle', 3), ('Nodding', 2)])), '',
                         'layouts vary: no fixed pose list')
        self.assertIn('1 frame missing: Walking 3_ENE', ok(self.frames('U/sprites/gap', FIELD_B, skip={'Walking 3_ENE'})))
        self.assertIn('field6', ok(self.frames('U/sprites/six', FIELD_B, dirs=6)))
        self.assertEqual(ok('U/sprites/six', 'field6'), '')
        self.assertIn('S and N missing', ok('U/sprites/b', 'field6'))
        self.assertIn('no Walking or Flying or Moving poses', ok(self.frames('U/sprites/nod', [('Nodding', 2)])))
        self.assertEqual(ok(self.frames('U/sprites/bat', BATTLE, dirs=6), 'battle'), '')
        self.assertEqual(ok(self.frames('U/sprites/bat4', BATTLE), 'battle'), '', 'the monsters\' 4-direction layout')
        self.assertEqual(ok(self.frames('U/sprites/fly', [('Idle (Battle)', 5)], dirs=6), 'battle'), '', 'a flyer\'s')
        self.assertEqual(ok(self.frames('U/sprites/st', [('Kneeling', 1)]), 'story'), '')
        self.png('U/sprites/empty/readme.png', 40, 40)
        self.assertIn('no frames', ok('U/sprites/empty'))
        self.assertIn('folder', ok('U/sprites/empty/readme.png'))

    def test_set_json(self):
        folder = self.frames('U/sprites/field', FIELD_B)
        names = [f'{p} {n}_{d}' for p, k in FIELD_B for n in range(1, k + 1) for d in charspec.DIRECTIONS[4]]
        def write(j):
            with open(os.path.join(self.dir, 'U', 'sprites', 'field', 'set.json'), 'w', encoding='utf-8') as f: json.dump(j, f)
        write({'host': {'disc': 'S3', 'character': 7, 'tier': 0, 'set': 'field'}, 'frames': names[::-1]})
        self.assertEqual(self.problem('U/sprites/field', folder), '')
        frames = importer.frames_in(os.path.join(self.dir, folder))
        self.assertEqual(importer.set_order(os.path.join(self.dir, folder), frames)[1], names[::-1])
        write({'frames': names[1:]})
        self.assertIn('orders 43 of the folder\'s 44', self.problem('U/sprites/field', folder))
        import makepack                    # a built pack: a third idle pose the host has no place for goes
        self.frames(folder, [('Idle (Field)', 3)])
        write({'frames': names})
        self.assertIn('orders 44 of the folder\'s 48', self.problem('U/sprites/field', folder))
        makepack.drop_unplaced(os.path.join(self.dir, folder))
        self.assertEqual(self.problem('U/sprites/field', folder), '')
        self.assertEqual(len(importer.frames_in(os.path.join(self.dir, folder))), 44)
        write({'frames': names + ['Walking 9_SSE']})
        self.assertIn('lacks: Walking 9_SSE', self.problem('U/sprites/field', folder))

    def test_frame_names(self):
        self.png('U/sprites/x/Idle (Field) 2_sse.png', 40, 40); self.png('U/sprites/x/notes.png', 40, 40)
        self.assertEqual(importer.frames_in(os.path.join(self.dir, 'U', 'sprites', 'x')),
                         {('Idle (Field)', 2, 'SSE'): 'Idle (Field) 2_sse.png'})

    def test_required_follow_options(self):
        req = lambda: {it['id'] for it in charspec.items(self.m['meta'], self.m['files']) if it['required']}
        self.assertNotIn('U/sprites/field6', req())
        self.m['meta']['options'].update(leader=True)
        self.assertIn('U/sprites/field6', req()); self.assertIn('U/sprites/field', req())
        self.m['files']['U/sprites/field6'] = 'U/sprites/field6'
        self.assertNotIn('U/sprites/field', req(), 'a 6-direction field set holds the 4-direction one')

    def test_model_checks(self):
        ok = self.x8('U/model1/model.x8', ALL_CODES)
        self.assertEqual(self.problem('U/model1/model', ok), '')
        lack = self.x8('U/model1/lack.x8', [c for c in ALL_CODES if c != 0x70])
        self.assertIn('Counter (0x70)', self.problem('U/model1/model', lack))
        self.m['meta']['options']['counter'] = False
        self.assertEqual(importer.check_entry(self.item('U/model1/model'), lack, self.m, self.dir), '')
        self.m['meta']['weapons'] = ['Long Bow']                    # attacks follow the weapon type
        self.assertIn('no Attack at range (0x60)', self.problem('U/model1/model', ok))
        ranged = self.x8('U/model1/ranged.x8', [c for c in ALL_CODES if c != 0x30] + [0x60])
        self.assertEqual(self.problem('U/model1/model', ranged), '')
        self.m['meta']['weapons'] = ['Sword']
        big = self.x8('U/model1/big.x8', ALL_CODES, mesh_pad=0x8000)
        self.assertIn('mesh', self.problem('U/model1/model', big))
        many = self.x8('U/model1/many.x8', ALL_CODES, attacks=9)
        self.assertIn('9 attack animations', self.problem('U/model1/model', many))
        with open(os.path.join(self.dir, 'U', 'model1', 'junk.x8'), 'wb') as f: f.write(b'not a model')
        self.assertIn('not an X8PC', self.problem('U/model1/model', 'U/model1/junk.x8'))
        self.assertIn('expected', self.problem('U/model1/model', self.png('U/model1/model.png', 4, 4)))

    def test_tiny_model_renders(self):
        try:
            import PIL
        except ImportError:
            self.skipTest('no Pillow')
        import x8view
        mdl = x8view.Model(tiny_x8(ALL_CODES))
        self.assertEqual((len(mdl.parts), mdl.polygons, len(mdl.textures)), (1, 1, 1))
        im = x8view.render(mdl, size=(40, 40))
        self.assertGreater(len(im.getcolors()), 1)

    def test_autofill_save_load(self):
        self.png('U/portrait/portrait.png', 64, 64)
        self.frames('U/sprites/Field', FIELD_B)
        self.frames('U/sprites/flying', [('Flying', 5)], dirs=6)      # an earlier name for a flyer's battle figure
        self.x8('U/model1/model.X8', ALL_CODES)
        self.assertEqual(importer.autofill(self.m, self.dir, self.dir), 4)
        self.assertEqual(self.m['files']['U/model1/model'], 'U/model1/model.X8')
        self.assertEqual(self.m['files']['U/sprites/field'], 'U/sprites/Field')
        self.assertEqual(self.m['files']['U/sprites/battle'], 'U/sprites/flying')
        p = os.path.join(self.dir, 'character.json'); importer.save(self.m, p)
        m2 = importer.load(p)
        self.assertEqual(m2['files'], self.m['files'])
        ok, text = importer.report(m2, self.dir)
        self.assertTrue(ok, text)

    def test_old_manifest(self):
        p = os.path.join(self.dir, 'old.json')
        with open(p, 'w', encoding='utf-8') as f: json.dump({'format': 'sf3-randomizer-character/1', 'meta': {}, 'files': {}}, f)
        with self.assertRaises(ValueError): importer.load(p)

    def test_rebase(self):
        p = self.png('U/portrait/portrait.png', 64, 64)
        self.m['files'].update({'U/portrait/portrait': p})
        importer.rebase(self.m, None, self.dir)
        self.assertEqual(self.m['files']['U/portrait/portrait'], 'U/portrait/portrait.png')
        other = tempfile.mkdtemp()
        importer.rebase(self.m, self.dir, other)
        self.assertTrue(os.path.isabs(self.m['files']['U/portrait/portrait']))

    def test_transparent_pixels_do_not_count(self):
        try:
            from PIL import Image
        except ImportError:
            self.skipTest('no Pillow')
        im = Image.new('RGBA', (64, 64))
        for i in range(64 * 64):
            x, y = i % 64, i // 64
            im.putpixel((x, y), ((i % 200), 0, 0, 255) if y < 32 else (i % 251, i % 7, 3, 0))
        p = os.path.join(self.dir, 'p.png'); im.save(p)
        self.assertEqual(importer.colours(p), 200)

    def test_frame_sizes(self):
        self.frames('U/sprites/big', FIELD_B, size=(48, 40))
        self.assertEqual(self.problem('U/sprites/field', 'U/sprites/big'), '', 'each set has its own size')
        self.frames('U/sprites/mixed', FIELD_B); self.png('U/sprites/mixed/Walking 1_SSE.png', 48, 40)
        self.assertIn('two sizes', self.problem('U/sprites/field', 'U/sprites/mixed'))
        self.frames('U/sprites/odd', FIELD_B, size=(41, 40))
        self.assertIn('multiple of 8', self.problem('U/sprites/field', 'U/sprites/odd'))
        self.frames('U/sprites/tall', FIELD_B, size=(40, 48))
        self.assertEqual(self.problem('U/sprites/field', 'U/sprites/tall'), '', 'a townsperson\'s size')
        self.frames('U/sprites/cart', [('Moving', 4), ('Idle (Field)', 3)])
        self.assertEqual(self.problem('U/sprites/field', 'U/sprites/cart'), '', 'the cannon carts\' Moving')

    def test_variants_and_stages(self):
        self.m['meta']['variant'] = 'no helmet'
        self.assertTrue(any('variant_of' in x for x in importer.check_all(self.m, self.dir)[1]))
        self.m['meta']['variant_of'] = 'Mae'
        self.assertFalse(any('variant_of' in x for x in importer.check_all(self.m, self.dir)[1]))
        self.assertEqual([charspec.stage_art({'stages': ['U', 'P1']}, s) for s in ('U', 'P1', 'P2')], ['U', 'P1', 'P1'])
        self.assertEqual(charspec.stage_art({'stages': ['P2']}, 'U'), 'P2')

    def test_init_and_status(self):
        packs = tempfile.mkdtemp(prefix='packs_')
        folder = os.path.join(packs, 'Arthur')
        importer.init_pack(folder, 'Arthur', stages=['U', 'P1'], weapons=['Sword'], options=['melee', 'counter', 'leader'])
        self.assertTrue(os.path.isdir(os.path.join(folder, 'P1', 'sprites', 'field6')))
        self.assertTrue(os.path.isdir(os.path.join(folder, 'P1', 'model1')))
        self.assertEqual(importer.load(os.path.join(folder, 'character.json'))['meta']['csv_key'], 'Arthur')
        with self.assertRaises(ValueError): importer.init_pack(folder, 'Arthur')
        with self.assertRaises(ValueError): importer.init_pack(os.path.join(packs, 'X'), 'X', options=['swims'])
        importer.init_pack(os.path.join(packs, 'Mae (no helmet)'), 'Mae', variant_of='Mae', variant='no helmet')
        os.makedirs(os.path.join(packs, 'Loose'))
        self.dir = folder
        self.x8('U/model1/model.x8', ALL_CODES)
        self.frames('P1/sprites/battle', BATTLE, dirs=6, skip={'Walking 2_N'})
        lines = importer.status(packs)
        self.assertEqual(lines[1], 'Loose: no character.json')
        self.assertTrue(lines[0].startswith('Arthur: partial, 1 of 10 required (P2 uses P1); missing portrait (U P1), '
                                            'sprites/field (U P1), '), lines[0])          # empty folders count as missing
        self.assertIn('sprites/battle (U), model1 (P1); problems: P1/sprites/battle: 1 frame missing: Walking 2_N',
                      lines[0])
        self.assertIn('[variant of Mae: no helmet]', lines[2])
        self.assertTrue(lines[-1].startswith('0 complete sprite sets without set.json'), lines[-1])
        self.assertEqual(importer.load(os.path.join(folder, 'character.json'))['files'], {}, 'status saves nothing')

    def test_name_rule(self):
        self.m['meta']['name'] = 'A' * 15
        self.assertTrue(any('14' in x for x in importer.check_all(self.m, self.dir)[1]))

    def test_checklist(self):
        out = os.path.join(self.dir, 'list.csv'); importer.checklist(self.m, out)
        with open(out, encoding='utf-8') as f: rows = list(csv.reader(f))
        self.assertEqual(len(rows) - 1, len(charspec.items(self.m['meta'])))
        self.assertIn(['U/sprites/field/', 'Unpromoted / Map sprites'], [r[:2] for r in rows])
        self.assertIn('U/model1/model.x8', [r[0] for r in rows])


@unittest.skipUnless(HAVE_DISC, 'needs the S3 image')
class X8Models(unittest.TestCase):
    """x8view over every S3 party sub-model: each parses to its part count and none breaks a limit"""
    def test_all_sub_models(self):
        import x8view
        d = disc(); x = d.read('X014.BIN'); n, no_item = 0, set()
        for c in range(60):
            fid, stride, mask = struct.unpack_from('>III', x, 0x12A00 + 12 * c)
            if not stride or fid not in d.by_index: continue
            f = d.read(d.by_index[fid])
            for k in range(bin(mask).count('1')):
                sub = f[k * stride:(k + 1) * stride]
                if len(sub) < 0x800 or len(x8view.chunks(sub)) < 4: continue
                mdl = x8view.Model(sub); n += 1
                self.assertEqual(mdl.problems() + mdl.notes(), [], f'character {c} sub-model {k}')
                self.assertEqual(x8view.fix_loadable(sub)[0], sub, f'character {c} sub-model {k}: its own pairing')
                self.assertEqual(len(mdl.flags), len(mdl.parts), f'character {c} sub-model {k}')
                self.assertTrue({0x00, 0x10, 0x20, 0x80, 0x90} <= set(mdl.codes()), f'character {c} sub-model {k}')
                if 0x50 not in mdl.codes(): no_item.add(c)
        self.assertEqual(n, 384)
        self.assertEqual(no_item, {47, 49})


def write_png(path, w, h, px):
    """15-bit pixels (bit 15 opaque) as an RGBA PNG"""
    import zlib
    rows = b''.join(b'\0' + b''.join(bytes(((v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3,
                                           255 if v & 0x8000 else 0)) for v in px[y * w:(y + 1) * w])
                    for y in range(h))
    ch = lambda k, b: struct.pack('>I', len(b)) + k + b + struct.pack('>I', zlib.crc32(k + b) & 0xFFFFFFFF)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
                + ch(b'IDAT', zlib.compress(rows)) + ch(b'IEND', b''))


@unittest.skipUnless(HAVE_DISC, 'needs the S3 image')
class PackArt(unittest.TestCase):
    """packart.py: a pack's combat models in a slot's model file"""
    def test_models_into_a_slot(self):
        import packart, cast, x8view
        d = disc(); t = cast.Tables(d); mod = s3_swap.Mod(d)
        pack = tempfile.mkdtemp(prefix='pack_')
        meta = dict(charspec.default_meta(), stages=['U', 'P1'], weapons=['Sword', 'Bow'])
        for st, w, pad in (('U', 1, 0), ('U', 2, 0x900), ('P1', 1, 0x100)):
            os.makedirs(os.path.join(pack, st, f'model{w}'))
            with open(os.path.join(pack, st, f'model{w}', 'model.x8'), 'wb') as f: f.write(tiny_x8(ALL_CODES, mesh_pad=pad))
        name, stride, mask, subs = packart.put_models(d, t, mod, 7, pack, meta)
        self.assertEqual((name, mask), ('X8PC07X.BIN', 0xFFF))          # Julian's mask covers the pack's
        self.assertEqual(stride % 0x800, 0)
        where = {b: os.path.relpath(p, pack).replace('\\', '/') for b, _, p in subs}
        self.assertEqual(where[1], 'U/model2/model.x8')
        self.assertEqual(where[5], 'P1/model1/model.x8', 'P1 has no Bow model: its first')
        self.assertEqual(where[9], 'P1/model1/model.x8', 'P2 uses P1')
        data = mod.whole[name]
        self.assertEqual(len(data), 12 * stride)
        for k in range(12): x8view.Model(data[k * stride:(k + 1) * stride])
        for tab, base, size in t.c['models']:
            self.assertEqual(struct.unpack_from('>III', bytes(mod.new[tab]), base + size * 7)[1:], (stride, 0xFFF), tab)

    def test_monster_hosts(self):
        """a monster's map set and HUD figure come out as one-entry sets that rebuild to the same frames"""
        import packart, chpset, chpenc
        small, full = packart.host_sets(disc(), __import__('cast').Tables(disc()), {'disc': 'S3', 'kind': 'monster', 'monster': 4})
        for st, n in ((small, 12), (full, 28)):                       # the Imperial Knight: 4 directions
            e = chpset.entries(st)[0]
            fr = [chpset.decode(st, o)[0][:e['w'] * e['h']] for o in chpset.offsets(st, e['ft'])]
            self.assertEqual((len(fr), st[e['at'] + 6]), (n, 4))
            back = chpenc.rebuild(st, fr); eb = chpset.entries(back)[0]
            self.assertEqual([chpset.decode(back, o)[0][:e['w'] * e['h']] for o in chpset.offsets(back, eb['ft'])], fr)

    def test_sprites_round_trip(self):
        """Julian's own tier-0 frames as a pack (set.json: his sets, frame-table order) come back out of his rows"""
        import packart, cast, chpset, chpenc
        d = disc(); t = cast.Tables(d); mod = s3_swap.Mod(d)
        pack = tempfile.mkdtemp(prefix='pack_')
        # as drawn: 0x7FFF is VDP1's end code (the rest of the line isn't drawn); a PNG frame has none
        frames_of = lambda st: [[0 if v == 0x7FFF else v for v in chpset.decode(st, o)[0][:chpset.entries(st)[0]['w'] * chpset.entries(st)[0]['h']]]
                                for o in chpset.offsets(st, chpset.entries(st)[0]['ft'])]
        orig = {}
        for kind, key in (('P', 'battle'), ('F', 'field')):
            name, fmt, rows = t.sprite[kind][0]
            sets = [d.read(f)[o:o + s] for f, o, s in t.row_sets(name, fmt, rows[7])[:2]]
            orig[kind] = [frames_of(st) for st in sets]
            e = chpset.entries(sets[1])[0]
            folder = os.path.join(pack, 'U', 'sprites', key); os.makedirs(folder)
            names = [f'Walking {i + 1}_SSE' for i in range(len(orig[kind][1]))]
            for nm, px in zip(names, orig[kind][1]): write_png(os.path.join(folder, nm + '.png'), e['w'], e['h'], px)
            with open(os.path.join(folder, 'set.json'), 'w', encoding='utf-8') as f:
                json.dump({'host': {'disc': 'S3', 'kind': 'party', 'character': 7, 'tier': 0, 'set': key}, 'frames': names}, f)
        packart.put_sprites(d, t, mod, 7, pack, dict(charspec.default_meta(), stages=['U']))
        for kind in ('P', 'F'):
            name, fmt, rows = t.sprite[kind][0]
            row = struct.unpack_from('>HH12H', bytes(mod.new[name]), rows[7])
            data = mod.whole[d.by_index[row[1]]]
            for k in (0, 1):
                st = data[row[2 + 2 * k] * 0x800:][:row[3 + 2 * k] * 16]
                self.assertEqual(frames_of(st), orig[kind][k], f'{kind} variant {k}')
                self.assertEqual(chpset.entries(st)[0]['id'], 7)

    def test_tier_filters(self):
        """a set built on a host of another tier keeps the slot's class-tier filter (entry +0x0A): X005 registers
        a character's set only when it is 0 or the class tier, and Max's P1 set on Synbios's tier-2 host never
        showed in Julian's (tier 1) slot (28 Oct 2026)"""
        import packart, cast, chpset
        d = disc(); t = cast.Tables(d)
        name, fmt, rows = t.sprite['P'][0]
        f, o, s = t.row_sets(name, fmt, rows[0])[5]                  # Synbios's tier-2 battle figure
        host = d.read(f)[o:o + s]; e = chpset.entries(host)[0]
        self.assertEqual(host[e['at'] + 0x0A], 2)
        pack = tempfile.mkdtemp(prefix='pack_')
        folder = os.path.join(pack, 'P1', 'sprites', 'battle'); os.makedirs(folder)
        offs = chpset.offsets(host, e['ft'])
        names = [f'Walking {i + 1}_SSE' for i in range(len(offs))]
        for nm, fo in zip(names, offs):
            px = [0 if v == 0x7FFF else v for v in chpset.decode(host, fo)[0][:e['w'] * e['h']]]
            write_png(os.path.join(folder, nm + '.png'), e['w'], e['h'], px)
        with open(os.path.join(folder, 'set.json'), 'w', encoding='utf-8') as fh:
            json.dump({'host': {'disc': 'S3', 'kind': 'party', 'character': 0, 'tier': 2, 'set': 'battle'}, 'frames': names}, fh)
        meta = dict(charspec.default_meta(), stages=['P1'])          # every tier shows the P1 art
        for tier in range(3):
            self.assertEqual(packart.tier_filters(d, t, 'P', tier, 7), (tier, tier))   # Julian's own sets
            built = packart.build_sets(d, t, pack, meta, 'P', tier, 7)
            self.assertEqual([st[chpset.entries(st)[0]['at'] + 0x0A] for st in built], [tier, tier], f'tier {tier}')

    def test_small_set_of_another_size(self):
        """a host whose small set has frames of another size than its full set (Unoma's field sets: 48 x 32, him
        sitting at a bowl; the full set 40 x 40) gets one cut from the full set (cut_small): the slot's own small
        set's shape where it fits, its poses the host's idle (script 1: 4, 0, 1, 0). Morton's pack on Unoma's sets
        stopped packart in slot 7 (9 Nov 2026: 'frame 0: 1600 pixels, expected 48 x 32')"""
        import packart, cast, chpset, setjson
        d = disc(); t = cast.Tables(d)
        host = {'disc': 'S3', 'kind': 'party', 'character': 58, 'tier': 0, 'set': 'field'}
        small, full = packart.host_sets(d, t, host)
        es, e = chpset.entries(small)[0], chpset.entries(full)[0]
        self.assertEqual(((es['w'], es['h']), (e['w'], e['h'])), ((48, 32), (40, 40)))
        pack = tempfile.mkdtemp(prefix='pack_')
        folder = os.path.join(pack, 'U', 'sprites', 'field'); os.makedirs(folder)
        offs = chpset.offsets(full, e['ft'])
        names = [f'Walking {i + 1}_SSE' for i in range(len(offs))]
        frames = [[0 if v == 0x7FFF else v for v in chpset.decode(full, fo)[0][:e['w'] * e['h']]] for fo in offs]
        for nm, px in zip(names, frames): write_png(os.path.join(folder, nm + '.png'), e['w'], e['h'], px)
        with open(os.path.join(folder, 'set.json'), 'w', encoding='utf-8') as fh:
            json.dump({'host': host, 'frames': names}, fh)
        meta = dict(charspec.default_meta(), stages=['U'])
        name, fmt, rows = t.sprite['F'][0]
        for tier in range(3):                                         # Julian's tier 2 small set has 6 directions
            notes = []
            st = packart.build_sets(d, t, pack, meta, 'F', tier, 7, notes)[0]
            en = chpset.entries(st)[0]
            got = [chpset.decode(st, fo)[0][:en['w'] * en['h']] for fo in chpset.offsets(st, en['ft'])]
            self.assertEqual(got, [frames[4 * p + k] for p in (4, 0, 1) for k in range(4)], f'tier {tier}')
            self.assertEqual((en['id'], st[en['at'] + 0x0A], len(notes)), (7, tier, 1))
            if tier == 0:
                own = (lambda f, o, s: d.read(f)[o:o + s])(*t.row_sets(name, fmt, rows[7])[0])
                self.assertEqual(setjson.scripts(st), setjson.scripts(own))

    def test_sheet_keeps_tier_filter(self):
        """sheet sets written over others keep the old ones' class-tier filters, one character listed at two
        tiers included (XASBRK3.CHR has character 14 with filters 0 and 1)"""
        import cast, sets as spritesets
        d = disc(); t = cast.Tables(d)
        name, fmt, rows = t.sprite['P'][0]
        cut = lambda c, k: (lambda f, o, s: spritesets.cut(d.read(f)[o:o + s]))(*t.row_sets(name, fmt, rows[c])[k])
        old0, old1, new = cut(7, 0), cut(7, 2), cut(0, 4)            # Julian's tier-0 and tier-1 map sets, Synbios's tier 2
        self.assertEqual([s['entry'][0x0A] for s in (old0, old1, new)], [0, 1, 2])
        out, failed = s3_enemies.overwrite_sets(spritesets.compose([(7, old0), (7, old1)]), {7: new})
        self.assertEqual((failed, out[0x0A], out[0x18 + 0x0A]), (set(), 0, 1))


@unittest.skipUnless(HAVE_DISC, 'needs the S3 image')
class PackPlan(unittest.TestCase):
    """randomize.py with packs: where a pack's newcomer may go, and cast.place keeping its slot"""
    def test_pack_slots(self):
        import randomize, cast
        cat = randomize.Catalogue(disc())
        row = dict(key='pack:T', name='Tester', origin='Other', scenario='', cls='', class_name='', pool='Other',
                   enabled='yes', art='T', notes='')
        chars, packs = cat.characters() + [row], {'pack:T': ('T', {'name': 'Tester'}, {'P', 'F'})}
        for seed in range(6):
            new_of, log = randomize.plan_characters(cat, chars, cat.classes(), 'random', None, random.Random(seed), packs)
            slot = [p for p, c in new_of.items() if c == 'pack:T']
            self.assertEqual(len(slot), 1)
            self.assertEqual(sorted(new_of), sorted(cat.t.cast()))
        new_of, _ = randomize.plan_characters(cat, chars, cat.classes(), 'class', None, random.Random(1), packs)
        self.assertNotIn('pack:T', new_of.values(), 'no class yet: no class pool')

    def test_kept_slot_and_text_name(self):
        import cast, x5lib
        d = disc(); t = cast.Tables(d)
        new_of = {c: c for c in t.cast()}
        new_of[6] = 5                              # slot 5 keeps its rows for a pack; its character goes to 6
        with self.assertRaises(SystemExit): cast.place(d, t, dict(new_of), sheets=False)
        mod = cast.place(d, t, new_of, sheets=False, keep={5}, extra_names={5: 'Tester'})
        strings = x5lib.X5(mod.whole['X5DREAM.BIN'], 'X5DREAM.BIN').strings
        self.assertEqual(x5lib.codes_to_text(strings[t.c['name_base'] + 5]).rstrip('{0000}'), 'Tester')
        self.assertEqual(strings[t.c['name_base'] + 6], x5lib.X5(d.read('X5DREAM.BIN'), 'X5DREAM.BIN').strings[t.c['name_base'] + 5])
        # the kept slot keeps its rows although its character plays slot 6 too (each copy has both)
        for kind, size in (('stats', 123), ('start', 32), ('promo', 4)):
            orig = {'stats': t.stats(5), 'start': [t.start(5)], 'promo': t.promo(5)}[kind]
            for name, off in t.c[kind]:
                got = table_rows(mod, d, name, off, size)
                self.assertEqual([r for r in got if r[0] == 5], orig, f'{name}: slot 5 keeps its {kind} rows')
                if kind != 'start':
                    self.assertEqual([r[1:] for r in got if r[0] == 6], [r[1:] for r in orig], f'{name}: 5\'s {kind} rows in 6')

    def roster_row(self, d, t, c):
        """a sheet row giving character c's class line on the disc: base 10, +2 a band, bonuses 4 and 6, a spell"""
        import roster
        g = roster.Game(d)
        names = [g.classes[r[1]] for r in sorted(t.stats(c), key=lambda r: r[1])]
        r = {'Characters': 'Tester', 'Type': 'SArk', 'Class UP': names[0], 'Class P1': names[1], 'Class P2': names[2],
             'Luck': '5', 'Move': '6', 'Turns': '1', 'Slow %': '20', 'Boost %': '25', 'Movement Type': 'Normal', 'Sex': 'Female',
             'Weapon #1': g.types[t.stats(c)[0][0x73]], 'Learns 1 (Unpromoted)': 'Blaze 1 @ L1', 'WXP #1': '120'}
        for s in roster.STATS:
            r[f'{s} (Base)'], r[f'{s} (P)'], r[f'{s} (I)'] = '10', '4', '6'
            for tr in 'UPI':
                for b in range(6): r[f'{tr}-{s}Curve{b + 1}'] = roster.fmt(roster.figure(tr != 'U', b, 2))
        return g, r

    def test_roster_rows_in_a_kept_slot(self):
        """a pack newcomer with a roster row: its class line, curves, kit and second promotion in every copy, at
        the slot's level and tier; the story's set_class literals give it its class (Julian's slot, 7)"""
        import cast, randomize, scenario
        d = disc(); t = cast.Tables(d)
        g, row = self.roster_row(d, t, 2)                          # Masqurin's line on a newcomer
        line = sorted(r[1] for r in t.stats(2))
        items = scenario.Game(d).items()
        weapon = next(it for it in items if it['type'] == t.stats(2)[0][0x73] and it['name'] != '???')
        row['Weapon'] = weapon['name']
        for slot in (7, 41):                                       # joins unpromoted / promoted
            own, notes = randomize.roster_own(t, g, items, row, slot)
            self.assertIsNotNone(own, notes)
            tiers = sorted(cast.tier_of(r[1]) for r in t.stats(slot))
            self.assertEqual([r[1] for r in own['stats']], [line[k] for k in tiers])
            self.assertTrue(all(r[0] == slot for k in own for r in own[k]))
            st = own['start'][0]
            self.assertEqual((st[1], st[2], st[3]), (line[cast.tier_of(t.start(slot)[1])], t.start(slot)[2], 2))
            self.assertEqual(struct.unpack_from('>H', st, 4)[0], weapon['id'])
            self.assertEqual(st[16:20], bytes([t.stats(2)[0][0x73], 0, 0, 120]))
            self.assertEqual([r[1:3] for r in own['promo']], [bytes(line[1:3])])
        new_of = {c: c for c in t.cast()}                          # slot 7 kept for the newcomer
        own, _ = randomize.roster_own(t, g, items, row, 7)
        mod = cast.place(d, t, new_of, names=False, sheets=False, keep={7}, own={7: own})
        for name, off in t.c['stats']:
            self.assertEqual([r for r in table_rows(mod, d, name, off, 123) if r[0] == 7], own['stats'], name)
        self.assertEqual([r for r in table_rows(mod, d, *t.c['start'][0], 32) if r[0] == 7], own['start'])
        for name, off in t.c['promo']:
            self.assertEqual([r for r in table_rows(mod, d, name, off, 4) if r[0] == 7], own['promo'], name)
        for x1, off, c, k in cast.set_class_sites(d, t):
            got = mod.buf(x1)[off + 1]
            self.assertEqual(got, line[cast.tier_of(k)] if c == 7 else k, f'{x1}: set_class({c}, {k:#x})')

    def test_rows_below_the_joining_tier_make_room(self):
        """two kept 3-tier slots whose characters play 2-tier (promoted) slots: their unpromoted rows, which
        nothing reads there, leave the stats tables so the rows fit"""
        import cast
        d = disc(); t = cast.Tables(d)
        three = [c for c in t.cast() if len(t.stats(c)) == 3 and cast.tier_of(t.start(c)[1]) == 0]
        two = [c for c in t.cast() if len(t.stats(c)) == 2 and cast.tier_of(t.start(c)[1]) == 1]
        pairs = []
        for p in three:
            q = next((q for q in two if q not in [x for _, x in pairs] and t.can_take(q, p)), None)
            if q is not None: pairs.append((p, q))
            if len(pairs) == 2: break
        self.assertEqual(len(pairs), 2)
        new_of = {c: c for c in t.cast()}
        for p, q in pairs: new_of[q] = p                           # p kept for a pack, its character plays q
        mod = cast.place(d, t, new_of, names=False, sheets=False, keep={p for p, _ in pairs})
        self.assertTrue(any('below their slot\'s joining tier left out' in x for x in mod.rep))
        for name, off in t.c['stats']:
            got = table_rows(mod, d, name, off, 123)
            for p, q in pairs:
                self.assertEqual([r for r in got if r[0] == p], t.stats(p), f'{name}: kept slot {p}')
                self.assertEqual(sorted(r[1] for r in got if r[0] == q), sorted(r[1] for r in t.stats(p) if cast.tier_of(r[1]) >= 1))


@unittest.skipUnless(HAVE_DISC, 'needs the S3 image')
class MakePack(unittest.TestCase):
    """makepack.py: a pack from a disc character, recoloured"""
    def test_models_round_trip(self):
        """every party sub-model rebuilt without rules reads as the original (textures, parts, animations) and
        keeps every chunk but the recompressed textures byte for byte"""
        import makepack, cast, x8view
        d = disc(); t = cast.Tables(d)
        for c in t.cast()[::7]:
            for k in range(3):
                for w, sub in makepack.sub_models(d, t, c, k).items():
                    new = makepack.recolour_model(sub, [])
                    a, b = x8view.Model(sub), x8view.Model(new)
                    self.assertEqual((a.textures, a.parts, a.anims), (b.textures, b.parts, b.anims), (c, k, w))
                    for i, (x, y) in enumerate(zip(x8view.chunks(sub), x8view.chunks(new))):
                        if i != 1: self.assertEqual(sub[x['off']:x['off'] + x['size']], new[y['off']:y['off'] + y['size']])

    def test_mesh_rebuild_and_head_transplant(self):
        """a mesh laid out again with nothing replaced is the original (bar two of S3's 384 that hold a block no
        record names); a transplanted head is the donor's part, its bottom centre on the host head's, its textures
        appended and renumbered, the rest of the host unchanged"""
        import makepack, cast, x8view
        d = disc(); t = cast.Tables(d)
        import scenario
        game = scenario.Game(d)
        kahn = next(c for c in t.cast() if game.text(t.c['name_base'] + c) == 'Kahn')   # part lists past the weapon's
        for c in (0, 7, 21, 40, kahn):
            for k in range(3):
                for w, sub in makepack.sub_models(d, t, c, k).items():
                    cs = x8view.chunks(sub); m = sub[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
                    self.assertEqual(bytes(makepack.rebuild_mesh(m, {})), m, (c, k, w))
        host, donor = makepack.sub_models(d, t, 0, 0)[0], makepack.sub_models(d, t, 20, 0)[0]   # Synbios, Medion
        new, head_tex, hp = makepack.transplant_head(host, donor)
        H, D, N = x8view.Model(host), x8view.Model(donor), x8view.Model(new)
        dp = makepack.head_part(D)
        self.assertEqual(hp, makepack.head_part(H))
        self.assertEqual(len(N.parts[hp][0]), len(D.parts[dp][0]))
        # the host head's own textures are left out, the rest renumbered: every part but the head draws the same
        # pixels as before, the head the donor's
        only_head = {t for _, _, t, _ in H.parts[hp][1]} - {t for i, (_, ps) in enumerate(H.parts) if i != hp
                                                             for _, _, t, _ in ps}
        self.assertEqual(len(N.textures), len(H.textures) - len(only_head) + len(head_tex))
        for i, part in enumerate(H.parts):
            if i == hp: continue
            for (_, d0, t0, _), (_, d1, t1, _) in zip(part[1], N.parts[i][1]):
                if d0 & 0xF == 2: self.assertEqual(H.textures[t0], N.textures[t1], (i, t0, t1))
        for (_, d0, t0, _), (_, d1, t1, _) in zip(D.parts[dp][1], N.parts[hp][1]):
            if d0 & 0xF == 2: self.assertEqual(D.textures[t0], N.textures[t1])
        self.assertLess(len(new), len(host) + 0x1000)
        bottom = lambda pts: ((min(p[0] for p in pts) + max(p[0] for p in pts)) / 2, max(p[1] for p in pts))
        for a, b in zip(bottom(N.parts[hp][0]), bottom(H.parts[hp][0])): self.assertAlmostEqual(a, b, places=3)
        for i, part in enumerate(H.parts):
            if i != hp: self.assertEqual(N.parts[i][0], part[0])
        self.assertEqual(N.anims, H.anims)

    def test_compress_optimal(self):
        """the optimal parse reads back the same words and is never larger than the greedy one"""
        import makepack, cast, x8view, wlzss
        d = disc(); t = cast.Tables(d)
        sub = makepack.sub_models(d, t, 21, 0)[0]                         # Campbell
        words, _ = wlzss.decompress(sub, x8view.chunks(sub)[1]['off'])
        for ws in (list(words), [0] * 3000, [1, 2] * 40 + list(range(50)), []):
            opt = wlzss.compress_optimal(ws)
            self.assertEqual(list(wlzss.decompress(opt)[0]), ws)
            self.assertLessEqual(len(opt), len(wlzss.compress(ws)))

    def test_head_modes(self):
        """Jubei's topmost part is her bun, numbered differently in her two weapon slots: "largest" finds the head
        in both, and drop "group" folds the bun to a point (one polygon kept)"""
        import makepack, cast, x8view
        d = disc(); t = cast.Tables(d)
        subs = makepack.sub_models(d, t, 54, 1)
        heads = [(makepack.head_part(x8view.Model(s)), makepack.head_part(x8view.Model(s), 'largest')) for s in subs.values()]
        self.assertEqual(heads, [(23, 22), (11, 10)])
        self.assertEqual(makepack.head_part(x8view.Model(subs[0]), 7), 7)
        new, _, hp = makepack.transplant_head(subs[1], subs[0], 'largest', 'largest', 'group')
        N = x8view.Model(new)
        self.assertEqual((hp, len(N.parts[11][1])), (10, 1))                    # one polygon kept, folded
        self.assertEqual(len(set(N.parts[11][0])), 1)
        self.assertEqual(len(N.parts[10][1]), 61)
        with self.assertRaises(ValueError): makepack.transplant_head(subs[1], subs[0], 30)

    def test_headgear(self):
        """gear is appended to the head part (points, polygons, flat attributes in its colour, normals), turned
        outward, the other parts as they were; too much of it is refused (the mesh limit)"""
        import makepack, cast, x8view, headgear, struct
        d = disc(); t = cast.Tables(d)
        sub = makepack.sub_models(d, t, 0, 0)[0]                          # Synbios
        gear = [{"type": "band", "y": 0.3, "height": 0.1, "colour": "#d02020"},
                {"type": "cap", "y": 0.6, "dome": 0.4, "front": 0.4, "fit": 0.4, "colour": "#ffffff"},
                {"type": "band", "y": 0.4, "height": 0.4, "flare": 1.5, "back": True, "colour": "#808080"},
                {"type": "brim", "y": 0.3, "colour": "#202020"},
                {"type": "cone", "base": [0.7, 0.2, 0], "tip": [1.4, -0.4, 0], "colour": "#e0e0c0"},
                {"type": "tube", "path": [[0, 0.1, 0.8], [0, 0.6, 1.6]], "radius": [0.3, 0.1], "colour": "#c06020"},
                {"type": "fin", "corners": [[0, 0, -1], [0.2, -0.3, -1], [0.6, -0.6, -1], [0.4, -0.1, -1]], "colour": "#e0b020"}]
        H = x8view.Model(sub); hp = makepack.head_part(H)
        mesh = headgear.build(gear, H.parts[hp][0])
        self.assertTrue(any(not f[2] for f in mesh.faces))                # cones and tubes are single-sided
        N = x8view.Model(headgear.add_gear(sub, gear))
        self.assertEqual(len(N.parts[hp][0]), len(H.parts[hp][0]) + len(mesh.pts))
        self.assertEqual(len(N.parts[hp][1]), len(H.parts[hp][1]) + len(mesh.faces))
        for i, part in enumerate(H.parts):
            if i != hp: self.assertEqual(N.parts[i], part)
        self.assertEqual(N.anims, H.anims)
        box = headgear.head_box(H.parts[hp][0])
        cx, cy, cz = box['cx'], box['top'] + box['h'] / 2, box['cz']
        _, _, pl, _ = headgear.encode(mesh, 0)
        P = mesh.pts
        for k, (idx, col, double, out, _tex, _sort) in enumerate(mesh.faces):
            n = struct.unpack_from('>3i', pl, 20 * k)
            if out is not None and not double:                  # single-sided faces look away from their hint
                c = [sum(P[i][j] for i in idx) / 4 for j in range(3)]
                self.assertGreater(sum(n[j] * (c[j] - out[j]) for j in range(3)), 0, k)
        _, _, _, at = headgear.encode(mesh, 0)
        self.assertEqual(struct.unpack_from('>BBHHHHH', at, 0), (1, 0xC1, 0, headgear.FLAT, headgear.colour('#d02020'), 0, 4))
        # rings hug the head: Medion's hair reaches far behind, and a band about the box's middle stood well out
        # in front of his face; hugging, neither band nor helmet passes the face by more than a little
        Md = x8view.Model(makepack.sub_models(d, t, 20, 0)[0]); mp = Md.parts[makepack.head_part(Md)][0]
        mb = headgear.head_box(mp); y = mb['top'] + 0.3 * mb['h']
        face = min(p[2] for p in mp if abs(p[1] - y) < mb['h'] * 0.12)
        for g in ({"type": "band", "y": 0.3, "height": 0.1, "colour": "#d02020"},
                  {"type": "cap", "y": 0.42, "dome": 0.3, "hug": True, "colour": "#ffffff"}):
            front = min(p[2] for p in headgear.build([g], mp).pts)
            self.assertGreater(front, face - 0.15 * mb['hz'], g['type'])
        old = min(p[2] for p in headgear.build([{"type": "band", "y": 0.3, "size": [0.93, 1.0], "colour": "#000000"}], mp).pts)
        self.assertLess(old, face - 0.4 * mb['hz'])                             # the box ellipse, for comparison
        with self.assertRaises(ValueError):
            headgear.add_gear(sub, [{"type": "tube", "path": [[0, 0, 0], [0, 0, 3]], "radius": 0.2, "segments": 2000,
                                     "colour": "#000000"}])

    def test_new_head(self):
        """a head made from nothing (headmodel.py) has about the disc heads' polygons, its face in textured polygons
        with their own small textures (widths in 8s), every polygon turned outward from the middle; new_head puts it
        in the host head's part (its neck's bottom on the host's), the host head's textures out, the rest as they
        were"""
        import makepack, cast, x8view, headmodel, headgear, struct, math
        spec = {"hair": "#b0582c", "eyes": {}, "brows": {}, "mouth": {}, "ears": "elf",
                "spikes": [{"at": [10, 0.04], "dir": [0.05, -0.32, 0.1]}],
                "locks": [{"from": [-20, 10], "y": 0.1, "tip": [-4, 0.47], "ridge": 0}, {"from": [5, 35], "tip": [18, 0.45]}],
                "curtain": [{"from": 90, "to": -90, "segments": 4, "stripe": "#804020"}],
                "gear": [{"type": "band", "y": 0.3, "height": 0.1, "colour": "#d02020"}]}
        M, textures, neck = headmodel.build(spec)
        textured = [f for f in M.faces if f[4] is not None]
        self.assertTrue(80 <= len(M.faces) <= 130, len(M.faces))
        self.assertTrue(12 <= len(textured) <= 24, len(textured))
        self.assertEqual(sorted(f[4] for f in textured), list(range(len(textures))))
        for w, h, px in textures:
            self.assertEqual((w % 8, len(px)), (0, w * h)); self.assertTrue(8 <= w <= 64 and 1 <= h <= 64)
            self.assertTrue(all(v & 0x8000 for v in px))
        _, _, pl, at = headgear.encode(M, 0)
        mid = headmodel.Head(spec).middle
        for k, (idx, col, double, out, tex, sort) in enumerate(M.faces[:50]):     # the skull: outward
            if double: continue
            n = struct.unpack_from('>3i', pl, 20 * k)
            c = [sum(M.pts[i][j] for i in idx) / 4 for j in range(3)]
            self.assertGreater(sum(n[j] * (c[j] - mid[j]) for j in range(3)), 0, k)
        # the style options (docs/HEAD_STYLE.md): a blade spike, nape, facets, a narrower jaw, shading and a headband
        # painted across the face (red texels in its textures) with flat quads over the hair
        styled = dict(spec, jaw=0.0, facet=0.07, shading=1.0, nape={"width": 100, "segments": 2},
                      headband={"y": 0.3, "height": 0.08, "colour": "#d02424", "tails": 0.5},
                      spikes=[{"at": [65, 0.22], "dir": [0.55, 0.05, 0.6], "width": 0.24, "root": 0.55}])
        M2, tex2, _ = headmodel.build(styled)
        red = headgear.colour('#d02424') & 0x7FFF
        self.assertTrue(any(any(abs((v & 31) - (red & 31)) < 3 and (v >> 5 & 31) < 8 for v in px) for _, _, px in tex2))
        self.assertTrue(any(f[1] == headgear.colour('#d02424') for f in M2.faces))
        jaw = lambda m: max(abs(p[0]) for p in m.pts[:80] if p[1] > 0.8 * headmodel.Head(spec).H)
        self.assertLess(jaw(M2), jaw(M))
        k = M.faces.index(textured[0])
        self.assertEqual(struct.unpack_from('>BBHHHHH', at, 12 * k), (0, 0xC7, textured[0][4], headgear.TEXTURED, 0, 0, 2))
        d = disc(); t = cast.Tables(d)
        sub = makepack.sub_models(d, t, 0, 0)[0]                          # Synbios
        new, head_tex, hp = makepack.new_head(sub, spec)
        H, N = x8view.Model(sub), x8view.Model(new)
        self.assertEqual(hp, makepack.head_part(H))
        self.assertEqual(len(N.parts[hp][1]), len(M.faces))
        self.assertEqual(sorted(N.textures[k][:2] for k in head_tex), sorted((w, h) for w, h, _ in textures))
        only_head = {t for _, _, t, _ in H.parts[hp][1]} - {t for i, (_, ps) in enumerate(H.parts) if i != hp
                                                             for _, _, t, _ in ps}
        self.assertEqual(len(N.textures), len(H.textures) - len(only_head) + len(textures))
        anchor = makepack.chin_anchor(*H.parts[hp])                          # its chin on the host's chin
        self.assertAlmostEqual(min(math.dist(p, anchor) for p in N.parts[hp][0]), 0.0, places=3)
        self.assertAlmostEqual(anchor[1], -20.63, places=2)                   # Synbios's chin, above his neck stub
        P2 = x8view.Model(makepack.sub_models(d, t, 0, 2)[0])               # promoted: his hair swept to one side
        a2 = makepack.chin_anchor(*P2.parts[makepack.head_part(P2)])
        self.assertAlmostEqual(a2[0], 0.0, places=2)                          # on his face's middle, not his hair's
        given = (0.0, -20.0, -1.0)                                            # "chin": where the host hangs a beard
        N2 = x8view.Model(makepack.new_head(sub, spec, chin=given)[0])
        self.assertAlmostEqual(min(math.dist(p, given) for p in N2.parts[hp][0]), 0.0, places=3)
        for i, part in enumerate(H.parts):
            if i != hp: self.assertEqual(N.parts[i][0], part[0])
        self.assertEqual(N.anims, H.anims)

    def test_new_head_hair_sides(self):
        """the 9 Nov fixes (docs/HEAD_STYLE.md, the owner's review): sideburns lie on the face from inside the shell,
        lock and curtain roots start inside it, a human ear has a shaded hollow, "mirror" puts the one-sided parts
        across, and the viewer draws +x (the model's left) on the right as the Saturn does"""
        import headmodel, headgear, math
        hair = headgear.colour('#305070')
        base = {"hair": "#305070", "eyes": {}, "brows": {}, "mouth": {}, "ears": "human", "volume": 1.3}
        M0, _, _ = headmodel.build(base)
        M1, _, _ = headmodel.build(dict(base, sideburns={"from": 64, "to": 94, "y": 0.75}))
        self.assertEqual(len(M1.faces) - len(M0.faces), 4)                     # two quads a side
        h = headmodel.Head(base)
        new = [f for f in M1.faces if f[5] == 0xC1]                           # drawn over the face, by their nearest corner
        self.assertEqual((len(new), {f[1] for f in new}), (4, {hair}))
        top = min(M1.pts[i][1] for f in new for i in f[0])
        p = [M1.pts[i] for f in new for i in f[0] if M1.pts[i][1] == top][0]  # its top inside the shell
        shell = h.surface(math.degrees(math.atan2(p[0], -p[2])), top / h.H, True)
        self.assertLess(math.dist((p[0], p[2]), (0, 0)), math.dist((shell[0], shell[2]), (0, 0)))
        self.assertGreater(max(M1.pts[i][1] for f in new for i in f[0]), 0.7 * h.H)
        # a lock's root inside the shell: nearer the head's axis than the shell at its root
        lk = {"from": [-20, 10], "y": 0.12, "tip": [-4, 0.45], "ridge": 0.2}
        M2, _, _ = headmodel.build(dict(base, locks=[lk]))
        root = [M2.pts[i] for f in M2.faces if f[5] == 0xC1 for i in f[0]]
        g, tk = h.surface(10, 0.12, True), headmodel.tucked(h, 10, 0.12)
        self.assertTrue(any(math.dist(q, tk) < 1e-6 for q in root))
        self.assertLess(math.dist((tk[0], tk[2]), (0, 0)), math.dist((g[0], g[2]), (0, 0)))
        # the ear: two halves, the inner in the shaded skin
        shade = headgear.colour(headmodel.shade('#f8c8a0', 0.82))
        self.assertEqual(sum(f[1] == shade and f[2] for f in M0.faces) - sum(
            f[1] == shade and f[2] for f in headmodel.build(dict(base, ears={"type": "human", "inner": False}))[0].faces), 2)
        # mirrored: a lock and a fin on the model's left go to its right, the spec's other parts kept
        one = dict(base, locks=[lk], gear=[{"type": "fin", "corners": [[0.2, 0, 0.9], [0.9, -0.3, 0.9], [1.6, -0.3, 0.9],
                                                                      [0.9, -0.1, 0.9]], "colour": "#ffffff"}])
        m = headmodel.mirror_spec(dict(one, mirror=True))
        self.assertEqual(m['locks'][0]['from'], [-10, 20]); self.assertEqual(m['locks'][0]['tip'], [4, 0.45])
        self.assertEqual(m['gear'][0]['corners'][0], [-0.9, -0.1, 0.9])         # x across, corners the other way round
        A, _, _ = headmodel.build(one); B, _, _ = headmodel.build(dict(one, mirror=True))
        self.assertEqual(len(A.faces), len(B.faces))
        sx = lambda M: sum(p[0] for p in M.pts) / len(M.pts)
        self.assertAlmostEqual(sx(A), -sx(B), places=3)
        self.assertGreater(abs(sx(A)), 0.03)                                    # one-sided to begin with
        # the viewer: a model's +x on the right of the picture
        import x8view
        mdl = x8view.Model(tiny_x8(ALL_CODES))
        pts = mdl.parts[0][0]
        mdl.parts[0] = ([(abs(x) + 5, y, z) for x, y, z in pts], mdl.parts[0][1])
        mdl.parts.append(([(-5.0, 0.0, 0.0), (-5.0, 0.1, 0.0), (-5.1, 0.1, 0.0), (-5.1, 0.0, 0.0)], []))
        try:
            im = x8view.render(mdl, size=(40, 40), bg=(0, 0, 0))
        except ImportError:
            return
        box = im.getbbox()
        self.assertGreater(box[0], 20, box)                                  # what is drawn sits right of the middle

    def test_transplant_body(self):
        """another character's parts on a base's rig (makepack.transplant_body, 12 Nov: Dantares's armour on the Bow
        Knight): each part's geometry the donor's as it lies, or mirrored, the base's other parts and animations
        kept, dropped parts down to one polygon; the "slots" option picks the base's weapon slots"""
        import makepack, cast, x8view
        d = disc(); t = cast.Tables(d)
        import scenario
        game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        host = makepack.sub_models(d, t, ids['Waltz'], 1)[0]
        donor = makepack.sub_models(d, t, ids['Dantares'], 0)[0]
        out, _ = makepack.transplant_body(host, donor, {"1": 1, "7": "-4"}, drop=[13])
        H, D, N = x8view.Model(host), x8view.Model(donor), x8view.Model(out)
        self.assertEqual(len(N.parts), len(H.parts))
        self.assertEqual(N.parts[1][0], D.parts[1][0])                              # as it lies
        self.assertEqual(N.parts[7][0], [(-x, y, z) for x, y, z in D.parts[4][0]])  # mirrored
        self.assertEqual(len(N.parts[13][1]), 1)
        self.assertEqual(N.parts[2][0], H.parts[2][0])                              # the rest as it was (textures renumbered)
        self.assertEqual(len(N.parts[2][1]), len(H.parts[2][1])); self.assertEqual(N.anims, H.anims)
        subs = makepack.sub_models(d, t, ids['Waltz'], 1)
        self.assertEqual(sorted(subs), [0, 1, 2])                                   # bow, crossbow, shell

    def test_weapon_recipes(self):
        """weaponanim.py (data/weapon_models/recipes.json): a weapon swapped into a character's own model, an animation
        playing another's definition, a fist weapon put in by its tip, a new motion written as an on-demand chunk"""
        import makepack, cast, scenario, weaponanim as wa, x8view, x8model, struct
        d = disc(); t = cast.Tables(d); game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        sub = lambda n, tier, slot: makepack.sub_models(d, t, ids[n], tier)[slot - 1]
        marky, blade = sub('Marky', 1, 1), sub('Medion', 1, 3)
        out, note = wa.swap_weapon(marky, blade)
        self.assertEqual(x8model.mesh_read(wa.chunk(out, 2))['lists'][1][0]['polys'],
                         x8model.mesh_read(wa.chunk(blade, 2))['lists'][1][0]['polys'])
        out, notes = wa.remap(out, {'Special 1': 'Special 2'})
        defs = {df[2]: df for df in x8model.anim_read(wa.chunk(out, 3))['defs']}
        self.assertEqual(defs[0x80][:2], defs[0x90][:2])                       # Double Palm plays Stun Palm's window
        self.assertIsNone(x8view.loadable_pick(x8view.Model(out)))            # the on-demand entries paired
        self.assertLessEqual(x8view.Model(out).polygons, 512)
        rock, _ = wa.swap_weapon(sub('Rock', 1, 3), sub('Kahn', 1, 3), 'tip')    # Kahn's fist at Rock's grip
        mk = wa.markers(rock)
        self.assertEqual(mk[0x11], mk[0x30])
        harold, _ = wa.add_motion(sub('Harold', 1, 3), 0x30, dict(bone=1, frames=40, start=1000,
                                                                   path=[[0, 0, 0, 0], [10, 0, 0, -50], [39, 0, 0, 0]], hits=[10]))
        M = x8view.Model(harold)
        self.assertIsNone(x8view.loadable_pick(M))
        offs = [c['off'] for c in x8view.chunks(harold)]
        self.assertEqual(offs, sorted(offs))           # in header order, as every disc model (out of it: no tank, a hang)
        k = [a for a in M.anims if a['start'] & 0x1000].index(next(a for a in M.anims if a['code'] == 0x30))
        c = M.chunks[4 + k]
        self.assertEqual(x8view.anim_keys(harold[c['off']:c['off'] + c['size']]), (1000, 1039))
        # Kahn's striking arm is his weapon (his cestus: forearm and fist from his elbow): both arms found (two
        # pieces on his left hand lie by his right shoulder at rest), the wrist where the forearm meets the fist.
        # David on Kahn (the owner's way, 27 Nov): Kahn's fist kept, David's right forearm put in above it, his right
        # hand left out
        import rigs, weaponmodel as wm
        kahn = sub('Kahn', 1, 3)
        rk = rigs.survey(kahn, gear=wm.gear_parts(kahn, [sub('Kahn', 1, 1), sub('Kahn', 1, 2)]))
        self.assertTrue({('upper arm', 'left'), ('hand', 'left'), ('upper arm', 'right')}
                        <= {(p['role'], p['side']) for p in rk['parts']})
        self.assertEqual((rk['weapon_forearm']['side'], rk['weapon_forearm']['cut']), ('right', 4.25))
        david = sub('David', 1, 1); rd = rigs.survey(david)
        pl = wm.plan(david, rd, kahn, rk)
        hand = next(p['part'] for p in rd['parts'] if (p['role'], p['side']) == ('hand', 'right'))
        self.assertNotIn(hand, [i for v in pl['assign'].values() for i in v])
        out, rep = wm.build(david, rd, kahn, rk, pl)
        self.assertEqual(rep['problems'], [])
        ys = [v[1] / 65536 for v in x8model.mesh_read(wa.chunk(out, 2))['lists'][1][0]['points']]
        self.assertLess(min(ys), 1.0); self.assertGreater(max(ys), 7.0)      # his forearm from the elbow, the fist
        # Robby (the owner's A, 15 Dec 2026): his gauntlet kept, Medion's sword merged into it with its grip at the
        # gauntlet's fist, the tip marker at the sword's tip; the fist rule gives him every sword, lance and axe type
        robby, sword = sub('Robby', 1, 1), sub('Medion', 1, 1)
        out, note = wa.swap_weapon(robby, sword, 'fist')
        H, S, G = (x8model.mesh_read(wa.chunk(b, 2)) for b in (out, sword, robby))
        self.assertEqual(len(H['lists'][1]), 1)
        self.assertEqual(len(H['lists'][1][0]['polys']), len(G['lists'][1][0]['polys']) + sum(len(p['polys']) for p in S['lists'][1]))
        mount, elbow, fist = wa.gauntlet_fist(robby)
        sm = wa.markers(sword); hm = wa.markers(out)
        for j in range(3):
            self.assertAlmostEqual(hm[0x11][j] / 65536, fist[j] + (sm[0x11][j] - sm[0x30][j]) / 65536, delta=0.001)
        self.assertEqual(x8view.Model(out).polygons, x8view.Model(robby).polygons + sum(len(p['polys']) for p in S['lists'][1]))
        import weaponbatch, json
        B = [r for r in weaponbatch.generate(json.load(open(os.path.join(weaponbatch.WORK, 'rigs', 'rigs.json'), encoding='utf-8')),
                                             json.load(open(os.path.join(weaponbatch.DATA, 'batch_rules.json'), encoding='utf-8')),
                                             json.load(open(os.path.join(weaponbatch.DATA, 'recipes.json'), encoding='utf-8'))['recipes'])
             if r['name'] == 'Robby']
        self.assertEqual(sorted(r['weapon'] for r in B), sorted(['Knife', 'Sword', 'Rapier', 'Blade', 'Katana', 'Lance', 'Spear', 'Halberd', 'Tomahawk', 'Mace']))
        self.assertEqual({r['weapon_align'] for r in B}, {'fist'})

    def test_rig_survey_and_weapon_model(self):
        """the rig survey (rigs.py: skeletons, roles, joints) and a character on another's rig (weaponmodel.py,
        docs/WEAPON_MODELS.md): Medion's parts on Kate's bow rig within the limits, his head centred, her bow kept"""
        import makepack, cast, scenario, rigs, weaponmodel as wm, x8view
        d = disc(); t = cast.Tables(d); game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        med = makepack.sub_models(d, t, ids['Medion'], 0)[0]
        kate = [v for k, v in sorted(makepack.sub_models(d, t, ids['Kate'], 1).items())]
        waltz = makepack.sub_models(d, t, ids['Waltz'], 1)[0]
        gear = wm.gear_parts(kate[0], kate[1:])
        self.assertTrue({10, 11, 12, 13, 14} <= gear)                        # her bow limbs: not in her crossbow slot
        rm, rk, rw = rigs.survey(med), rigs.survey(kate[0], gear=gear), rigs.survey(waltz)
        self.assertEqual((rm['family'], rk['family'], rw['family']), ('humanoid', 'humanoid', 'centaur'))
        self.assertTrue(rm['complete'] and rk['complete'])
        roles = {p['part']: p['role'] for p in rm['parts']}
        self.assertEqual((roles[14], roles[7], roles[0], roles[16]), ('head', 'chest', 'pelvis', 'weapon'))
        self.assertEqual(sorted(p['side'] for p in rm['parts'] if p['role'] == 'thigh'), ['left', 'right'])
        self.assertGreater(rk['measures']['chest over hips z'], 0.8)        # Kate's legs stand forward of her chest
        # Zero's talons (a toe in front, a spur behind, parting at the ankle) are two feet, not a horse's four;
        # Primula's one-piece wing tips reaching the floor behind her aren't hind legs
        self.assertEqual(rigs.survey(makepack.sub_models(d, t, ids['Zero'], 1)[0])['family'], 'humanoid')
        self.assertEqual(rigs.survey(makepack.sub_models(d, t, ids['Primula'], 1)[0])['family'], 'humanoid')
        # Waltz on Donhort's spear: all of the horse taken, Waltz's own bow left out
        wsub = [v for k, v in sorted(makepack.sub_models(d, t, ids['Waltz'], 1).items())]
        don = [v for k, v in sorted(makepack.sub_models(d, t, ids['Donhort'], 1).items())]
        rw = rigs.survey(waltz, gear=rigs.weapon_gear(waltz, wsub[1:]))
        rd = rigs.survey(don[1], gear=rigs.weapon_gear(don[1], [don[0]] + don[2:]))
        self.assertTrue(any(p['role'] == 'gear' for p in rw['parts']))
        pw = wm.plan(waltz, rw, don[1], rd)
        took = {i for v in pw['assign'].values() for i in v}
        self.assertTrue({p['part'] for p in rw['parts'] if p['role'].startswith(('horse', 'thigh', 'shin', 'foot'))} <= took)
        self.assertFalse({p['part'] for p in rw['parts'] if p['role'] == 'gear'} & took)
        # Hayward's four-piece arm: the elbow is the joint nearest the arm's middle (cap, upper arm, forearm, hand)
        hay = [v for k, v in sorted(makepack.sub_models(d, t, ids['Hayward'], 1).items())]
        rh = rigs.survey(hay[0], gear=rigs.weapon_gear(hay[0], hay[1:]))        # his bow left out, as all_rigs does
        self.assertEqual(sorted(p['role'] for p in rh['parts'] if p['side'] == 'left' and p['role'] in wm.ARM),
                         ['forearm', 'hand', 'shoulder', 'upper arm'])
        # Hedva on Hagane's shuriken: her arms against her own chest, not on his wider shoulders
        hed = makepack.sub_models(d, t, ids['Hedva'], 0)[0]
        hag = [v for k, v in sorted(makepack.sub_models(d, t, ids['Hagane'], 1).items())]
        rhd, rhg = rigs.survey(hed), rigs.survey(hag[1], gear=rigs.weapon_gear(hag[1], [hag[0]] + hag[2:]))
        out, rep = wm.build(hed, rhd, hag[1], rhg, wm.plan(hed, rhd, hag[1], rhg))
        N, role = x8view.Model(out), {(p['role'], p['side']): p['part'] for p in rhg['parts']}
        chest_x = max(p[0] for p in N.parts[role[('chest', '')]][0])
        self.assertLess(min(p[0] for p in N.parts[role[('upper arm', 'left')]][0]), chest_x + 0.3)
        # flyers are a family of their own (their class's movement type)
        with self.assertRaises(ValueError): wm.plan(med, dict(rm, flies=True), kate[0], rk, kate[1:])
        pl = wm.plan(med, rm, kate[0], rk, kate[1:])
        out, rep = wm.build(med, rm, kate[0], rk, pl)
        self.assertLessEqual(rep['polygons'], 512); self.assertLessEqual(rep['mesh'], 0x8000)
        self.assertLessEqual(rep['textures'], 0x1C000); self.assertEqual(rep['problems'], [])
        N = x8view.Model(out)
        head = N.parts[rk['head_part']][0]
        self.assertAlmostEqual((min(p[0] for p in head) + max(p[0] for p in head)) / 2, 0.0, places=1)
        with self.assertRaises(ValueError): wm.plan(med, rm, waltz, rw)     # a humanoid on a centaur: not offered

    def test_weapon_forearm_elbow(self):
        """15 Dec 2026: a rig whose forearm and fist are its weapon has its elbow at the mount bone's turning point,
        not at the mount (3.84 down Frank's forearm); a forearm weapon swapped onto it with align='elbow' (Hera's
        Cestus) begins at that elbow, the mount moved there, and the survey of the result cuts it at Hera's wrist"""
        import makepack, cast, scenario, rigs, jointfit, weaponanim, x8view, math
        d = disc(); t = cast.Tables(d); game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        frank = makepack.sub_models(d, t, ids['Frank'], 1)[2]; hera = makepack.sub_models(d, t, ids['Hera'], 1)[2]
        rf = rigs.survey(frank)
        self.assertEqual(rf['weapon_forearm']['side'], 'right')
        out, moved = jointfit.joints(frank, rf)
        el = out['points']['elbow right']
        self.assertLess(abs(el[1] - -17.84), 0.1)                     # at the foot of his upper arm, not the mount (-14.08)
        b, note = weaponanim.swap_weapon(frank, hera, align='elbow')
        self.assertIn('at the elbow', note)
        M = x8view.Model(b)
        self.assertLess(math.dist(M.markers[0x30][:3], el), 0.05)    # the mount moved to his elbow
        rs = rigs.survey(b)
        self.assertEqual(rs['weapon_forearm']['cut'], 3.25)            # Hera's wrist, as on her own
        ys = [p[1] for p in M.parts[M.weapon_part][0]]
        self.assertLess(abs(min(ys) - (el[1] - 0.6)), 0.2)             # the cestus begins 0.6 above the elbow, as on Hera
        # Hera's Cestus goes on another character whole (the owner, 15 Dec): Synbios' right forearm left out, her
        # weapon list as it is; Kahn's is cut at the wrist, the character's forearm above his fist (27 Nov)
        import weaponmodel as wm, x8model
        from weaponanim import chunk
        self.assertEqual((wm.forearm_of({'name': 'Hera'}), wm.forearm_of({'name': 'Kahn'})), ('whole', 'cut'))
        syn = makepack.sub_models(d, t, ids['Synbios'], 0)[0]; rs = rigs.survey(syn, gear=set())
        host, hrig = wm.prepare_rig(hera, rigs.survey(hera))
        pl = wm.plan(syn, rs, host, hrig, forearm='whole')
        out, rep = wm.build(syn, rs, host, hrig, pl)
        self.assertEqual(rep['problems'], [])
        W = lambda b: [len(p['polys']) for p in x8model.mesh_read(chunk(b, 2))['lists'][1]]
        self.assertEqual(W(out), W(hera))
        self.assertNotEqual(W(wm.build(syn, rs, host, hrig, wm.plan(syn, rs, host, hrig, forearm='cut'))[0]), W(hera))

    def test_rig_hands_shield_pelvis(self):
        """15 Dec 2026 (docs/WEAPON_MODELS.md): a fist cut to each weapon's grip is the body's, not weapon gear
        (Synbios' fists, Hayward's right hand: his arm read one joint up); SF3's two-piece hand (the back of the
        hand, the fist inside it) is a hand, the wrist at its top; Synbios' shield is a shield, left out on another
        rig; a rig with no pelvis part (Kate's) gets one on its legs' bone, the character's pelvis on it. A one-piece
        hand on a two-piece hand rig goes on the piece whose bone carries the weapon"""
        import makepack, cast, scenario, rigs, weaponmodel as wm, x8view
        d = disc(); t = cast.Tables(d); game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        def surveyed(name, tier, slot=0):
            subs = [v for k, v in sorted(makepack.sub_models(d, t, ids[name], tier).items())]
            return subs, rigs.survey(subs[slot], gear=rigs.weapon_gear(subs[slot], subs[:slot] + subs[slot + 1:]))
        syn, rs = surveyed('Synbios', 0)
        role = {p['part']: (p['role'], p['side']) for p in rs['parts']}
        # his hands two pieces each: the back of the hand from the wrist (11, 15), the fist inside it (12, 16)
        self.assertEqual([role[i] for i in (11, 12, 15, 16, 17)], [('hand', 'right'), ('hand 2', 'right'), ('hand', 'left'),
                                                                   ('hand 2', 'left'), ('shield', 'left')])
        hay, rh = surveyed('Hayward', 0)
        self.assertEqual([p['role'] for p in rh['parts'] if p['side'] == 'right' and p['role'] in wm.ARM],
                         ['shoulder', 'upper arm', 'forearm', 'hand'])
        kate, rk = surveyed('Kate', 1)
        self.assertEqual(rigs.ammo(kate[0], kate[1:], rk), {3})        # her quiver: her bow slot's store
        for p in rk['parts']:
            if p['part'] == 3: p['ammo'] = True
        host, hrig = wm.prepare_rig(kate[0], rk)
        new = next(p for p in hrig['parts'] if p.get('added'))
        self.assertEqual((new['role'], new['bone']), ('pelvis', rigs.skeleton(host)[2][new['part']]))
        self.assertEqual(len(x8view.Model(host).parts), len(x8view.Model(kate[0]).parts) + 1)
        pl = wm.plan(syn[0], rs, host, hrig, kate[1:])
        self.assertIn(next(p['part'] for p in rs['parts'] if p['role'] == 'pelvis'), pl['assign'][new['part']])
        self.assertNotIn(17, [i for v in pl['assign'].values() for i in v])              # the shield left out
        self.assertIn(3, pl['keep'])                                                     # the quiver kept on him
        out, rep = wm.build(syn[0], rs, host, hrig, pl)
        self.assertEqual(rep['problems'], [])
        # both his hand pieces in Kate's one-piece hand
        kh = {(p['role'], p['side']): p['part'] for p in hrig['parts']}
        self.assertEqual(sorted(pl['assign'][kh[('hand', 'left')]]), [15, 16])
        # Medion's one-piece hand on Julian's two-piece hand: on the piece carrying the sword (right), his forearm to
        # Julian's wrist (the top of the back of his hand)
        med = makepack.sub_models(d, t, ids['Medion'], 0)[0]; rm = rigs.survey(med)
        jul, rj = surveyed('Julian', 2)
        pj = wm.plan(med, rm, jul[0], rj, jul[1:])
        jh = {(p['role'], p['side']): p for p in rj['parts']}
        mh = next(p['part'] for p in rm['parts'] if (p['role'], p['side']) == ('hand', 'right'))
        _, par, own, mount = rigs.skeleton(jul[0])
        on = next(h for h, v in pj['assign'].items() if mh in v)
        self.assertIn(on, (jh[('hand', 'right')]['part'], jh[('hand 2', 'right')]['part']))
        x = mount
        while x is not None and x != own[on]: x = par.get(x)
        self.assertEqual(x, own[on])                                  # its bone carries the sword
        ml = next(p['part'] for p in rm['parts'] if (p['role'], p['side']) == ('hand', 'left'))
        self.assertIn(ml, pj['assign'][jh[('hand', 'left')]['part']])  # the free hand on the back of his hand

    def test_rig_whip_in_arm_chain(self):
        """15 Dec 2026 (docs/WEAPON_MODELS.md): Pappets' whip hangs from his right hand on bones of its own (the handle
        and 11 segments, 40 units ahead); with one weapon slot nothing told it apart, so his right arm was read along
        the whip and every rig placed his arm there. The whip is weapon gear (rigs.whip_tail: 6 or more pieces past
        the last one the other arm mirrors); his hair, centred, is no arm. Both his tiers: his arms mirror each other"""
        import makepack, cast, scenario, rigs
        d = disc(); t = cast.Tables(d); game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        for tier, whip in ((1, set(range(12, 24))), (2, set(range(8, 20)))):
            subs = [v for k, v in sorted(makepack.sub_models(d, t, ids['Pappets'], tier).items())]
            r = rigs.body_survey(subs[0], subs[1:])
            self.assertEqual({p['part'] for p in r['parts'] if p['role'] == 'gear'}, whip)
            for j in ('shoulder', 'elbow', 'wrist'):
                (xl, yl, zl), (xr, yr, zr) = r['points'][f'{j} left'], r['points'][f'{j} right']
                self.assertAlmostEqual(xl, -xr, delta=0.3); self.assertAlmostEqual(yl, yr, delta=0.3)
                self.assertAlmostEqual(zl, zr, delta=0.3)
            self.assertEqual(r['chains']['head'] in r['chains']['arms']['right'], False)
        # no other cast rig has a whip: a hand piece or two past the mirror is no whip (Kate's, Obright's, Frank's)
        for name, tier in (('Kate', 1), ('Obright', 0), ('Frank', 1), ('Dantares', 0)):
            subs = [v for k, v in sorted(makepack.sub_models(d, t, ids[name], tier).items())]
            self.assertEqual(rigs.whip_tail(rigs.body_survey(subs[0], subs[1:])), set())

    def test_rig_centred_arms(self):
        """15 Dec 2026 (the centred-arm review, Work/runs/agents/2026-12-15_centred_arms_review.md): a lone piece on the
        middle is no arm. Gracia's P1 hair was her right arm (her builds put it on the rig's right forearm, her right arm
        in its chest); Robby's back plates were his. Now both right arms mirror the left at the shoulder. The kept rigs
        (rigs.CENTRED_ARMS_KEPT) survey as before (monsters 52, 192, 198). Harold, a vehicle, has no arms by the rule (his
        rear piece was the right hand); his Anchor draft starts from his own model, no survey (15 Dec, answers_111)"""
        import makepack, cast, scenario, rigs
        d = disc(); t = cast.Tables(d); game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        def surveyed(name, tier, kept=False):
            subs = [v for k, v in sorted(makepack.sub_models(d, t, ids[name], tier).items())]
            return rigs.body_survey(subs[0], subs[1:], kept)
        for name in ('Gracia', 'Robby'):
            r = surveyed(name, 1)
            (xl, yl, _), (xr, yr, _) = r['points']['shoulder left'], r['points']['shoulder right']
            self.assertLess(xr, -0.05 * r['height'])                  # on the right, not the middle
            self.assertAlmostEqual(yl, yr, delta=0.05 * r['height'])  # level with the left
        g = surveyed('Gracia', 1)
        self.assertNotIn('hair', [p['role'] for p in g['parts'] if p['side'] == 'right'])
        self.assertIn('hair', [p['role'] for p in g['parts']])
        self.assertNotIn('Harold:1:1', rigs.CENTRED_ARMS_KEPT)
        self.assertEqual(surveyed('Harold', 1, True)['chains']['arms'], {'right': [3]})
        self.assertEqual(surveyed('Harold', 1)['chains']['arms'], {})

    def test_animconvert_turk_swing(self):
        """15 Dec 2026 (animconvert.py, the owner's A for Turk): the Minotaur's Attack close (monster 30) converted onto
        Turk's skeleton, paired by survey roles: 66 frames, the hit at its frame 34; it starts at his rest; the rider (a
        root of its own) rides his head; nothing goes under the floor; his right claw is raised above his head at the
        wind-up (frame 26), as the Minotaur's axe hand. A weapon list is added at his mount (his anchor is body parts).
        The owner's A + A on the look and the weapon size (15 Dec 2026): the generated recipes (the 'convert' rule)
        give him 12 types (no Staff: Gracia's is 54 polygons; no Whip held); his Axe is Rock's in his claw, scaled
        by his height over Rock's, the candidates that do not fit the mesh buffer passed over (his Sword)"""
        import makepack, cast, scenario, rigs, animconvert, jointfit, weaponanim as wa, x8view, x8model, math
        d = disc(); t = cast.Tables(d); game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        turk = makepack.sub_models(d, t, ids['Turk'], 1)[0]
        import weaponanim
        R = json.load(open(os.path.join(weaponanim.WORK, 'rigs', 'rigs.json'), encoding='utf-8'))
        mino = rigs.model_of(d, t, R['monster:30'])
        out, note, hr = animconvert.by_survey(turk, mino, 0x30, head=19, gear=range(20, 37), attach={23: 22, 40: 20})
        self.assertAlmostEqual(hr['height'], 62.37, delta=0.01)
        K = jointfit.Keys(out); KI = jointfit.Keys(turk)
        bones, s, n, _, _ = animconvert.timeline(K, 0x30)
        ib, i0, _, _, _ = animconvert.timeline(KI, 0x00)
        self.assertEqual(n, 66)
        df = next(x for x in K.A['defs'] if x[2] == 0x30)
        self.assertEqual(([f - s for f, c in df[4] if c == 6], df[3]), ([34], 0))
        rest = KI.world(ib, i0, range(len(K.parent)))
        first = K.world(bones, s, range(len(K.parent)))
        for b in (20, 22, 23, 40):
            self.assertLess(math.dist(first[b][0], rest[b][0]), 0.05)
        gap = lambda W: math.dist(W[23][0], W[22][0])
        M = x8view.Model(out)
        for f in range(0, n, 5):
            W = K.world(bones, s + f, range(len(K.parent)))
            self.assertAlmostEqual(gap(W), gap(rest), delta=0.05)
            lo = max(jointfit.apply(W[K.owner[pi]], p)[1] for pi in range(20) for p in M.parts[pi][0])
            self.assertLess(lo, 0.25)
        W = K.world(bones, s + 26, [20, 22])
        self.assertLess(W[20][0][1], W[22][0][1] - 10)
        self.assertEqual(M.polygons, x8view.Model(turk).polygons)
        sword = makepack.sub_models(d, t, ids['Produn'], 1)[0]
        b, _ = wa.swap_weapon(out, sword)
        self.assertEqual([len(L) for L in x8model.mesh_read(wa.chunk(b, 2))['lists']], [37, 1])
        import weaponbatch
        B = {r['weapon']: r for r in weaponbatch.generate(R, json.load(open(os.path.join(weaponbatch.DATA, 'batch_rules.json'), encoding='utf-8')),
                                                          json.load(open(os.path.join(weaponbatch.DATA, 'recipes.json'), encoding='utf-8'))['recipes'])
             if r['name'] == 'Turk'}
        self.assertEqual(sorted(B), sorted(['Knife', 'Sword', 'Rapier', 'Blade', 'Katana', 'Halberd', 'Axe', 'Tomahawk', 'Mace',
                                            'Rod', 'Wand', 'Ankh']))
        self.assertEqual(B['Axe']['weapon_from'][0], 'Rock:{t}:1')
        a, rep = wa.build(d, t, R, B['Axe'], 1)
        self.assertEqual((rep['weapon_from'], rep['polygons']), ('Rock:1:1', 540))
        rock = rigs.model_of(d, t, R['Rock:1:1'])
        k = hr['height'] / R['Rock:1:1']['rig']['height']
        am, rm = wa.markers(a), wa.markers(rock)
        for j in range(3):
            self.assertAlmostEqual((am[0x11][j] - am[0x30][j]) / 65536, (rm[0x11][j] - rm[0x30][j]) / 65536 * k, delta=0.001)
        self.assertEqual(animconvert.timeline(jointfit.Keys(a), 0x30)[2], 66)            # the converted swing kept
        _, rep = wa.build(d, t, R, B['Sword'], 1)
        self.assertEqual(rep['weapon_from'], 'Produn:1:1')
        self.assertTrue(any(x.startswith('passed over') for x in rep['notes']))

    def test_weapon_flat_and_flight(self):
        """16 Dec 2026, the owner's 1A + 2A on Harold and Unoma (answers 114). Harold's P1 Anchor: one of the anchor's
        textures (its most even 16x11) drawn as flat colour brings the textures to 0x1C000 (flatten_textures); P2 needs
        none. Unoma's Anchor: a bone added under his hand (12) carries the anchor (add_bone), drawn where it was in every
        other animation; his Attack at range throws it (add_flight): from his rising hand, up in an arc to Robby's hit
        point at the hit (frame 44, distance 187), caught again, back in his claw hand at the end"""
        import cast, rigs, jointfit, animconvert, weaponanim as wa, x8view, x8model, math
        d = disc(); t = cast.Tables(d)
        R = json.load(open(os.path.join(wa.WORK, 'rigs', 'rigs.json'), encoding='utf-8'))
        H = {r['name']: r for r in json.load(open(wa.RECIPES, encoding='utf-8'))['recipes'] if r['name'] in ('Harold', 'Unoma')}
        h1, r1 = wa.build(d, t, R, H['Harold'], 1)
        self.assertEqual((r1['textures'], [p for p in r1['problems'] if 'textures' in p]), (0x1C000, []))
        self.assertTrue(any(x.startswith('1 weapon texture drawn flat (16x11') for x in r1['notes']))
        flats = lambda m: [a for p in x8model.mesh_read(wa.chunk(m, 2))['lists'][1] for a in p['attrs'] if a[6] & 0xF == 4]
        h0, r0 = wa.build(d, t, R, {k: v for k, v in H['Harold'].items() if k != 'weapon_flat'}, 1)
        self.assertEqual((r0['textures'], len(flats(h1)), r1['polygons']), (0x1C160, len(flats(h0)) + 1, r0['polygons']))
        self.assertTrue(all(a[1] & 0x04 == 0 for a in flats(h1)))     # no texture bit on a flat polygon
        _, r2 = wa.build(d, t, R, H['Harold'], 2)
        self.assertFalse(any('drawn flat' in x for x in r2['notes']))
        draft = {k: v for k, v in H['Unoma'].items() if k != 'flight'}
        a, _ = wa.build(d, t, R, draft, 1)
        b, rep = wa.build(d, t, R, H['Unoma'], 1)
        self.assertEqual((rep['polygons'], rep['problems']), (512, []))
        Ka, Kb = jointfit.Keys(a), jointfit.Keys(b)
        self.assertEqual((len(Kb.parent), Kb.mount, Kb.parent[Kb.mount]), (len(Ka.parent) + 1, 13, 12))
        ta, tb = [v / 65536 for v in wa.markers(a)[0x11]], [v / 65536 for v in wa.markers(b)[0x11]]
        tip = lambda W, q: [W[0][i] + sum(W[1][i][j] * q[j] for j in range(3)) for i in range(3)]
        for aid in [x[2] for x in Kb.A['defs'] if x[2] != 0x60]:
            ba, sa, na, _, _ = animconvert.timeline(Ka, aid); bb, sb, _, _, _ = animconvert.timeline(Kb, aid)
            for f in range(0, na, 7):
                self.assertLess(math.dist(tip(Ka.world(ba, sa + f, [12])[12], ta), tip(Kb.world(bb, sb + f, [13])[13], tb)), 0.01)
        bones, s, n, _, _ = animconvert.timeline(Kb, 0x60)
        df = next(x for x in Kb.A['defs'] if x[2] == 0x60)
        self.assertEqual((n, df[3], df[4]), (75, 187, [(s + 44, 6)]))
        T = {f: tip(Kb.world(bones, s + f, [13])[13], tb) for f in (0, 28, 36, 44, 74)}
        self.assertLess(math.dist(T[44], (-2.4, -17.8, -180.5)), 0.1)
        self.assertLess(T[36][1], T[28][1] - 30)                       # up in an arc (up is -y)
        rest = tip(Ka.world(*animconvert.timeline(Ka, 0x00)[:1], animconvert.timeline(Ka, 0x00)[1], [12])[12], ta)
        self.assertLess(math.dist(T[0], rest), 0.5); self.assertLess(math.dist(T[74], rest), 1.0)

    def test_weapon_rest_places(self):
        """15 Dec 2026 (docs/WEAPON_MODELS.md "placed as at rest", the owner's A): a character piece merged into a rig
        piece while on a bone of its own is placed as at the character's rest (Idle, first frame), not as if on the main
        piece's bone. Frank's tail pieces (3-5, drawn at 0.6 at rest) came off the floor; Gracia's P1 hair strand (6-9)
        moved onto her head. Polygon counts unchanged; rest=False builds as before"""
        import makepack, cast, scenario, rigs, weaponmodel as wm, x8view, math
        d = disc(); t = cast.Tables(d); game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        def surveyed(name, tier):
            subs = [v for k, v in sorted(makepack.sub_models(d, t, ids[name], tier).items())]
            return subs, rigs.body_survey(subs[0], subs[1:])
        leon, rl = surveyed('Leon', 1)
        for name, parts, det, move in (('Frank', (3, 4, 5), 0.216, 15.0), ('Gracia', (6, 7, 8, 9), 1.077, 5.0)):
            me, rm = surveyed(name, 1)
            host, hrig = wm.prepare_rig(leon[0], rl)
            pl = wm.plan(me[0], rm, host, hrig, leon[1:])
            P = wm.rest_places(me[0], rm, pl)
            pts = x8view.Model(me[0]).parts
            for dp in parts:
                A, tt = P[dp]
                self.assertAlmostEqual(wm._det(A), det, delta=0.01)
                self.assertGreater(max(math.dist(q, tuple(a + c for a, c in zip(wm._apply(A, q), tt))) for q in pts[dp][0]), move)
            a, ra = wm.build(me[0], rm, host, hrig, pl)
            b, rb = wm.build(me[0], rm, host, hrig, pl, rest=False)
            self.assertEqual((ra['problems'], x8view.Model(a).polygons), (rb['problems'], x8view.Model(b).polygons))
            self.assertNotEqual(a, b)

    def test_new_head_face(self):
        """a face's shape taken from disc heads (makepack.face_shapes, headmodel.face_ref and Head.fit): the face
        lattice's points on the disc face, symmetric, weighted between two faces; the textured face to the sides"""
        import makepack, cast, headmodel, scenario, math
        d = disc(); t = cast.Tables(d)
        game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        spec = {"eyes": {}, "brows": {}, "mouth": {}, "face_mesh": False}
        one = makepack.face_shapes(d, t, ids, dict(spec, face='Medion'))
        self.assertEqual(len(one['_face']), 1); self.assertGreater(len(one['_face'][0][1]), 20)
        h = headmodel.Head(one)
        tris = h.refs[0][1]
        for r in (4, 5, 6):
            for deg in (0, 30, 60):
                p = h.ring(r, deg)
                self.assertLess(min(math.dist(p, headmodel.closest_on_tri(p, tr)) for tr in tris), 1e-3, (r, deg))  # sides meaned
                q = h.ring(r, -deg)
                self.assertAlmostEqual(p[0], -q[0], places=9); self.assertAlmostEqual(p[1], q[1], places=9)
        two = makepack.face_shapes(d, t, ids, dict(spec, face={'Medion': 1, 'Synbios': 1}))
        syn = headmodel.Head(makepack.face_shapes(d, t, ids, dict(spec, face='Synbios:0')))
        mid = headmodel.Head(two).ring(5, 30)
        for i in range(3): self.assertAlmostEqual(mid[i], (h.ring(5, 30)[i] + syn.ring(5, 30)[i]) / 2, places=9)
        M, textures, chin = headmodel.build(one)
        M0, _, _ = headmodel.build(spec)
        self.assertEqual(chin, h.ring(7, 0))
        self.assertIsNone(M.face_mesh)
        self.assertGreater(sum(f[4] is not None for f in M.faces), sum(f[4] is not None for f in M0.faces))
        self.assertEqual(len(M.faces), len(M0.faces))

    def test_new_head_disc_face(self):
        """the face built on a disc face's own polygons (headmodel.disc_face): its own points, none shared with the
        hair or skin round it, fewer of them than the lattice's; its outline running exactly along the polygons
        round it (no gap); the hairline where the spec puts it; every polygon facing out; a face that does not fit
        (Zero's: its outline pinched) refused for the next one named, or the lattice's"""
        import makepack, cast, headmodel, scenario, math
        from collections import Counter
        d = disc(); t = cast.Tables(d)
        game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        spec = {"eyes": {}, "brows": {}, "mouth": {}, "hairline": {"front": 2, "temple": 3, "side": 4, "back": 7}}
        for face in ('Medion', 'Marky', 'Synbios'):
            s = makepack.face_shapes(d, t, ids, dict(spec, face=face))
            M, textures, _ = headmodel.build(s)
            self.assertEqual(M.face_mesh, 0, (face, M.face_rejects))
            lattice, _, _ = headmodel.build(dict(s, _face_mesh=[]))
            face_polys = [f[0] for f in M.faces if f[4] is not None]
            other = [f[0] for f in M.faces if f[4] is None]
            fv = {i for q in face_polys for i in q}
            self.assertEqual(fv & {i for q in other for i in q}, set(), face)
            self.assertLess(len(fv), len({i for f in lattice.faces if f[4] is not None for i in f[0]}), face)
            self.assertTrue(15 <= len(face_polys) <= 30, (face, len(face_polys)))
            e = Counter(frozenset((a, b)) for q in face_polys for a, b in zip(q, q[1:] + q[:1]) if a != b)
            segs = [(M.pts[a], M.pts[b]) for q in other for a, b in zip(q, q[1:] + q[:1]) if a != b]
            for k, c in e.items():
                if c != 1: continue
                A, B = (M.pts[i] for i in k)
                self.assertTrue(any(headmodel.seg_dist(A, *g) < 1e-6 and headmodel.seg_dist(B, *g) < 1e-6 for g in segs),
                                (face, A, B))
            hd = headmodel.Head(s)                    # the hairline's front point (r2, fitted onto the face)
            top = min(M.pts[i][1] for i in fv)
            self.assertAlmostEqual(top / hd.H, hd.ring(2, 0)[1] / hd.H, delta=0.02)
            for q in face_polys:
                n = headmodel.newell([M.pts[i] for i in q])
                c = [sum(M.pts[i][k] for i in q) / len(q) for k in range(3)]
                self.assertGreater(n[0] * c[0] + n[2] * c[2], 0, face)                  # out from the middle
            for i in fv:                                                                # both sides alike
                p = M.pts[i]
                self.assertLess(min(math.dist((-p[0], p[1], p[2]), M.pts[j]) for j in fv), 1e-6, face)
            for f in M.faces:                     # first three corners bend; a textured triangle doubled at C = D
                if len(set(f[0])) >= 3: self.assertTrue(headmodel.bent(M, f[0]), (face, f[0]))
                if f[4] is not None and len(set(f[0])) == 3: self.assertEqual(f[0][2], f[0][3], face)
        zero = headmodel.build(makepack.face_shapes(d, t, ids, dict(spec, face='Zero')))[0]
        self.assertIsNone(zero.face_mesh); self.assertTrue(zero.face_rejects)
        both = headmodel.build(makepack.face_shapes(d, t, ids, dict(spec, face={'Zero': 1, 'Marky': 1})))[0]
        self.assertEqual(both.face_mesh, 1); self.assertEqual(len(both.face_rejects), 1)
        with self.assertRaises(SystemExit):
            makepack.face_shapes(d, t, ids, dict(spec, face='Marky', face_mesh='Zero'))

    def test_new_head_eyes_in_place(self):
        """the eyes painted where the copied face's own sit: inside its eye polygon (no face polygon's edge across
        the eye, as on the disc; edges across them met in teeth along the lids), their middles about 0.1 of the eye
        line to the chin above that line (the disc's whites sit low in the eye); the head's underside skin, the back
        hair's included (it showed under the chin as a plate of hair, Max's); the nape's segments at most 60
        degrees (wider ones cut through the head and stood out as a flap)"""
        import makepack, cast, headmodel, headgear, scenario, math
        d = disc(); t = cast.Tables(d)
        game = scenario.Game(d)
        ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
        hair = '#c4602c'
        spec = {"eyes": {}, "brows": {}, "mouth": {}, "hair": hair, "face": "Medion",
                "hairline": {"front": 2, "temple": 2, "side": 3, "back": 7},
                "nape": {"width": 110, "segments": 2, "length": 0.36, "y": 0.72}}
        s = makepack.face_shapes(d, t, ids, spec)
        self.assertTrue(-0.2 <= s['_eye_lift'] <= -0.05, s['_eye_lift'])
        M, textures, _ = headmodel.build(s)
        self.assertEqual(M.face_mesh, 0, M.face_rejects)
        h = headmodel.Head(s)
        ex, ey = M.eyes_at
        U = h.H * (1 - headmodel.EYE_Y)
        self.assertTrue(-0.18 <= (ey * h.H - (h.H - U)) / U <= -0.05, ey)          # above the eye line
        self.assertTrue(0.38 <= ex * h.W / 2 / U <= 0.55, ex)
        w, eh = headmodel.EYE_W, headmodel.EYE_H
        box = (ex - w / 2 * 0.95, ey - eh / 2 * 0.95, ex + w / 2 * 0.95, ey + eh / 2 * 0.95)
        for f in M.faces:
            if f[4] is None: continue
            q = [h.face_xy(M.pts[i]) for i in f[0]]
            for a, b in zip(q, q[1:] + q[:1]):
                for k in range(41):
                    x, y = a[0] + (b[0] - a[0]) * k / 40, a[1] + (b[1] - a[1]) * k / 40
                    self.assertFalse(box[0] < x < box[2] and box[1] < y < box[3], (a, b))
        hc = headgear.colour(hair)
        under = [f for f in M.faces if all(M.pts[i][1] > 0.78 * h.H for i in f[0]) and f[4] is None
                 and headmodel.newell([M.pts[i] for i in dict.fromkeys(f[0])])[1] > 0.5 * math.hypot(*headmodel.newell([M.pts[i] for i in dict.fromkeys(f[0])]))]
        self.assertTrue(under)
        self.assertFalse([f for f in under if f[1] == hc and f[5] != 0xC1 and
                          all(abs(M.pts[i][0]) < 0.6 * h.W / 2 for i in f[0])])
        nape = [M.pts[i] for f in M.faces if f[1] == hc for i in f[0] if M.pts[i][1] > 0.95 * h.H]
        self.assertTrue(nape)
        # the nape's base points (on the shell, its tip below the chin): within 60 degrees of the back each side
        base = [p for f in M.faces if f[1] == hc and any(M.pts[i][1] > 0.95 * h.H for i in f[0])
                for p in (M.pts[i] for i in f[0]) if p[1] < 0.9 * h.H]
        self.assertTrue(base)
        for p in base: self.assertGreater(abs(math.degrees(math.atan2(p[0], -p[2]))), 180 - 60 - 1e-6, p)

    def test_new_head_hair_lines(self):
        """"lines": strand lines lying on the hair shell front to back, each point just off the shell's own polygons
        (put on the smooth surface they stood above its flat crown), drawn over it (0xC1); "hair_stripe" shades the
        shell's cells 30-60 and 95-135 degrees each side, mirrored; a lock's "swell" moves its fold along it"""
        import headmodel, headgear, math
        spec = {"hair": "#c4703a", "volume": 1.34, "facet": 0.08, "hairline": {"front": 2, "temple": 2, "side": 3, "back": 7}}
        base, _, _ = headmodel.build(spec)
        M, _, _ = headmodel.build(dict(spec, lines={"count": 5, "colour": "#9a5228"}))
        lc = headgear.colour('#9a5228')
        lines = [f for f in M.faces if f[1] == lc]
        self.assertGreater(len(lines), 20)
        self.assertTrue(all(f[5] == 0xC1 for f in lines))
        h = headmodel.Head(spec); mid = (0.0, 0.5 * h.H, 0.0)
        shell = [tuple(base.pts[i] for i in t) for f in base.faces if f[4] is None
                 for t in ((f[0][0], f[0][1], f[0][2]), (f[0][0], f[0][2], f[0][3])) if len(set(t)) == 3]
        for f in lines:
            for i in f[0]:
                p = M.pts[i]; d = [p[k] - mid[k] for k in range(3)]; L = math.sqrt(sum(v * v for v in d))
                r = max(v for v in (headmodel.ray_tri(mid, [v / L for v in d], t) for t in shell) if v is not None)
                self.assertTrue(1.0 <= L / r <= 1.03, (p, L / r))
        S, _, _ = headmodel.build(dict(spec, hair_stripe="#a4582a"))
        sc = headgear.colour('#a4582a')
        xs = [sum(S.pts[i][0] for i in f[0]) / 4 for f in S.faces if f[1] == sc]
        self.assertTrue(xs); self.assertAlmostEqual(sum(xs), 0.0, delta=1e-6)          # mirrored
        def fold(sw):
            m, _, _ = headmodel.build({"locks": [{"from": [-20, 20], "y": 0.2, "tip": [0, 0.45], "ridge": 0.2, "swell": sw}]})
            q = [f[0] for f in m.faces if f[5] == 0xC1][0]
            return max(m.pts[i][1] for i in q if m.pts[i][1] < max(m.pts[j][1] for j in q))   # the fold's height
        self.assertGreater(fold(0.5), fold(0.2))

    def test_new_head_crest_fringe_paint(self):
        """"crest": a mohawk whose feet lie on the scalp's own polygons (it grows out of the head; a tube over it stood
        off in an arch), its edge out from them; a curtain across the front "near" (0xC1), lifted off the shell, its
        edges' "lengths" (a fringe joined to the hair, swept one side); a fin with "paint" textured with its drawing"""
        import headmodel, headgear, math
        bald = {"hair": "#d4502c", "hairline": {"front": 0, "temple": 0, "side": 0, "back": 0}}
        base, _, _ = headmodel.build(bald)
        M, _, _ = headmodel.build(dict(bald, crest={"segments": 8}))
        hc = headgear.colour('#d4502c')
        crest = [f for f in M.faces if f[1] == hc]
        self.assertGreaterEqual(len(crest), 16)
        h = headmodel.Head(bald); mid = (0.0, 0.5 * h.H, 0.0)
        head = [tuple(base.pts[i] for i in t) for f in base.faces
                for t in ((f[0][0], f[0][1], f[0][2]), (f[0][0], f[0][2], f[0][3])) if len(set(t)) == 3]
        feet = 0
        for i in {i for f in crest for i in f[0]}:
            p = M.pts[i]; d = [p[k] - mid[k] for k in range(3)]; L = math.sqrt(sum(v * v for v in d))
            r = max([v for v in (headmodel.ray_tri(mid, [v / L for v in d], t) for t in head) if v is not None] or [0])
            if abs(L / r - 0.99) < 0.012: feet += 1                  # on the scalp
            else: self.assertGreater(L / r, 1.0, p)                  # or out from it
        self.assertGreaterEqual(feet, 16)
        spec = {"hair": "#5e3820", "hairline": {"front": 2, "temple": 2, "side": 4, "back": 7}}
        cu = {"from": -60, "to": 60, "y": 0.18, "length": 0.3, "segments": 4, "jag": 0.0, "lift": 0.05, "near": True,
              "lengths": [1.0, 0.8, 0.6, 0.4, 0.2], "flare": 1.1}
        F, _, _ = headmodel.build(dict(spec, curtain=[cu]))
        fr = [f for f in F.faces if f[5] == 0xC1 and f[2]]
        self.assertEqual(len(fr), 4)
        lows = sorted((max(F.pts[i][1] for i in f[0]), sum(F.pts[i][0] for i in f[0])) for f in fr)
        self.assertLess(lows[-1][1], 0)             # the longest on the -x side (the lengths run from -60 degrees)
        self.assertGreater(lows[0][1], lows[-1][1])
        P, tex, _ = headmodel.build({"gear": [{"type": "fin", "corners": [[0.2, -0.05, 0.9], [0.9, -0.3, 0.9], [1.6, -0.32, 0.9],
                                                                            [0.9, -0.12, 0.9]], "colour": "#3aa8a0",
                                                "paint": {"kind": "feather"}}]})
        fin = [f for f in P.faces if f[2] and f[4] is not None]
        self.assertEqual(len(fin), 1)
        self.assertGreaterEqual(len(set(tex[fin[0][4]][2])), 3)        # vane, shaft and barbs
        W = headmodel.paint_piece({"colour": "#6a6a7c", "kind": "wing"})
        self.assertGreaterEqual(len(set(W[2])), 3)

    def test_new_head_beard_moustache_nose(self):
        """"beard": flat polygons over the lower face, standing off it, hanging below the chin and closed underneath
        in a darker shade, the face's texture under it painted its colour; "moustache": a strip under the nose off the
        face; "nose_ball": a nose standing out in front of the face; "rim": a helmet's rim the shell's lowest row"""
        import headmodel, headgear, math
        spec = {"hair": "#5a6a80", "hairline": {"front": 2, "temple": 2, "side": 3, "back": 5}, "eyes": {}, "mouth": {}}
        base, _, _ = headmodel.build(spec)
        bc, mc, nc = '#f0ece0', '#141414', '#e05848'
        M, tex, _ = headmodel.build(dict(spec, beard={"colour": bc, "segments": 6, "rows": 3, "length": 0.4},
                                         moustache={"colour": mc}, nose_ball={"colour": nc}))
        h = headmodel.Head(spec)
        of = lambda c: [f for f in M.faces if f[1] == headgear.colour(c)]
        beard, under = of(bc), of(headmodel.shade(bc, 0.7))
        self.assertEqual((len(beard), len(under)), (18, 6))
        self.assertEqual(len(of(mc)), 8); self.assertEqual(len(of(nc)), 12)
        self.assertGreater(max(M.pts[i][1] for f in beard for i in f[0]), h.H * 1.3)    # below the chin
        solid = headmodel.headgear.Mesh(); solid.pts = base.pts
        solid.faces = [f for f in base.faces if not f[2]]           # the head's surface, not the ears beside it
        tris = headmodel.head_tris(solid)
        for f in beard + of(mc):                                    # on the face or off it, never inside
            for i in f[0]:
                p = M.pts[i]
                if p[1] > h.H * 0.95: continue
                o = (0.0, p[1], 0.0); d = [p[k] - o[k] for k in range(3)]; L = math.sqrt(sum(v * v for v in d))
                r = max([v for v in (headmodel.ray_tri(o, [v / L for v in d], t) for t in tris) if v is not None] or [0])
                self.assertGreaterEqual(L, r, p)
        front = min(p[2] for p in base.pts)
        self.assertLess(min(M.pts[i][2] for f in of(nc) for i in f[0]), front - 0.05 * h.H)
        w = headmodel.word(*headmodel.rgb(bc))
        self.assertTrue(any(w in px for _, _, px in tex))           # painted under the beard
        # "rim": a helmet's rim is the shell's own lowest row in each column (a band of quads over it sank into it)
        R, _, _ = headmodel.build(dict(spec, rim='#3c4a5c'))
        rim = [f for f in R.faces if f[1] == headgear.colour('#3c4a5c')]
        shell = lambda m: [f for f in m.faces if f[1] == headgear.colour('#5a6a80')]
        self.assertEqual(len(rim), 10)                              # one a column
        self.assertEqual(len(shell(R)), len(shell(base)) - 10)
        for f in rim:                                               # below the shell's cells of its column
            self.assertGreater(max(R.pts[i][1] for i in f[0]), h.H * 0.2)
        # "flat_top": the crown's rows level at y, the shell's polygons the same, nothing of the hair above it
        F, _, _ = headmodel.build(dict(spec, flat_top={"y": -0.05, "spread": 0.9}))
        top = -0.05 * h.H
        hair = [f for f in F.faces if f[1] == headgear.colour('#5a6a80')]
        self.assertEqual(len(hair), len(shell(base)))
        self.assertEqual(sum(abs(p[1] - top) < 1e-9 for p in F.pts), 11)   # the crown point and row 1's ten
        self.assertAlmostEqual(min(F.pts[i][1] for f in hair for i in f[0]), top)
        # "tonsure": the crown's first rows skin on the skull (not grown), the hair a ring round them
        T, _, _ = headmodel.build(dict(spec, tonsure=2))
        self.assertLessEqual(len(shell(T)), len(shell(base)) - 10)
        self.assertGreater(min(p[1] for p in T.pts), min(p[1] for p in base.pts))   # the top on the skull
        # a "mesh" gear item: polygons as given, in the head's own frame (Stella's hair on Sylvia's head)
        G, _, _ = headmodel.build(dict(spec, gear=[{"type": "mesh", "pts": [[0, -1, 0], [1, -1, 0], [1, -2, 0], [0, -2, 0]],
                                                    "quads": [[0, 1, 2, 3]], "colour": "#123456"}]))
        piece = [f for f in G.faces if f[1] == headgear.colour('#123456')]
        self.assertEqual(len(piece), 1)
        self.assertEqual(sorted(G.pts[i] for i in piece[0][0]), sorted([(0, -1, 0), (1, -1, 0), (1, -2, 0), (0, -2, 0)]))

    def test_new_head_odd_eyes_glasses(self):
        """"iris_right" paints the model's right eye its own colour (Odd-Eye's), the left keeping "iris"; "glasses"
        draws dark rims round each eye where it sits, a bridge across the nose and arms out to the sides"""
        import headmodel
        blue, gold, rim = (58, 102, 200), (200, 154, 42), (38, 32, 30)
        def face(e):
            _, ft, _ = headmodel.paint_face(headmodel.Head({'eyes': e}), 32, 1)
            return ft
        def cols(ft, x0, x1):                    # canvas columns: +x (the model's left) on the canvas's left
            return {c for row in ft.px for c in row[x0:x1] if c is not None}
        ft = face({'iris': '#3a66c8', 'iris_right': '#c89a2a'})
        half = ft.w // 2
        self.assertIn(blue, cols(ft, 0, half)); self.assertNotIn(gold, cols(ft, 0, half))
        self.assertIn(gold, cols(ft, half, ft.w)); self.assertNotIn(blue, cols(ft, half, ft.w))
        plain = face({})
        g = face({'glasses': {'colour': '#26201e'}})
        self.assertNotIn(rim, cols(plain, 0, ft.w))
        # the rim's colour on both sides, in the middle (the bridge) and at the canvas's edges (the arms)
        for x0, x1 in ((0, half), (half, g.w), (half - 2, half + 2), (0, 3), (g.w - 3, g.w)):
            self.assertIn(rim, cols(g, x0, x1), (x0, x1))

    def test_new_head_features(self):
        """mouths and brows: mirrored by default; "corners", "offset" and a brow's "taper" make them the character's
        own (one corner up, off to one side, two strokes with "gap")"""
        import headmodel
        def face(**s):
            base, ft, _ = headmodel.paint_face(headmodel.Head(dict(s)), 32, 1)
            return headmodel.flat(base, ft).px
        bare = face()
        def mirrored(**s):                          # what the mouth painted, mirrored (the nose's shadow is one-sided)
            mark = [[p != q for p, q in zip(r, r0)] for r, r0 in zip(face(**s), bare)]
            self.assertTrue(any(map(any, mark)))
            return all(row == row[::-1] for row in mark)
        self.assertTrue(mirrored(mouth={}))
        self.assertTrue(mirrored(mouth={'gap': 0.3}))
        self.assertFalse(mirrored(mouth={'corners': [0.02, 0.0]}))
        self.assertFalse(mirrored(mouth={'offset': 0.03}))
        self.assertNotEqual(face(mouth={'gap': 0.3}), face(mouth={}))
        plain, tapered = face(eyes={}, brows={}), face(eyes={}, brows={'taper': 0.3})
        self.assertNotEqual(plain, tapered)

    def test_new_head_eyes_lens(self):
        """eyes are lenses by default, as most of the disc's (pointed at both corners, the lid thinning to them): the
        eye fills less of its box than the block eye ("shape": "block"), which fills most of it"""
        import headmodel
        def fill(shape):
            h = headmodel.Head({'eyes': {'shape': shape}})
            base, ft, _ = headmodel.paint_face(h, 32, 1)
            rows = [r for r in range(ft.h) if 0.42 <= headmodel.Y0 + (r + 0.5) / ft.h * (headmodel.Y1 - headmodel.Y0) <= 0.66]
            pts = [(x, y) for y in rows for x in range(ft.w // 2) if ft.px[y][x] is not None]
            xs, ys = [p[0] for p in pts], [p[1] for p in pts]
            return len(pts) / ((max(xs) - min(xs) + 1) * (max(ys) - min(ys) + 1))
        lens, block = fill('lens'), fill('block')
        self.assertLess(lens, 0.55); self.assertGreater(block, lens + 0.1)      # the disc's lenses 0.33 to 0.54

    def test_new_head_texel_grid(self):
        """the features are drawn on the texel grid as the disc's pixel art: a feature texel is the colour drawn at
        its middle, never a blend, so a face of flat skin holds only the painted colours (the averaged faces held
        about 140); the skin's soft shading still blends"""
        import headmodel
        spec = {"eyes": {}, "brows": {}, "mouth": {}}
        _, textures, _ = headmodel.build(spec)
        words = {v for _, _, px in textures for v in px}
        self.assertLessEqual(len(words), 20, len(words))
        _, shaded, _ = headmodel.build(dict(spec, shading=1.0))
        self.assertGreater(len({v for _, _, px in shaded for v in px}), len(words))

    def test_noted_monsters(self):
        import setjson
        self.assertEqual(setjson.noted_monsters('SF1/SF2 draft: U on Dwarf (monster 20); P on Dwarf (monster 20). S1/S2 ...'),
                         {'U': (20, 'Dwarf'), 'P1': (20, 'Dwarf')})
        self.assertEqual(setjson.noted_monsters('Variant of Eric: P1 = P-alt on Pegasus Knight (monster 6); U as Eric.'),
                         {'P1': (6, 'Pegasus Knight')})            # the variant's P-alt is its P1
        self.assertEqual(setjson.noted_monsters('Hazuki\'s models and animations.'), {})

    def test_rules(self):
        import makepack
        blue, skin = makepack.word(0.1, 0.3, 0.7), makepack.word(0.97, 0.65, 0.52)
        sf = makepack.recolourer([{"hue": [0, 60], "smax": 0.5, "to": 120}], 'models')    # skin, not a vivid orange
        self.assertNotEqual(sf(skin), skin); self.assertEqual(sf(makepack.word(0.9, 0.4, 0.0)), makepack.word(0.9, 0.4, 0.0))
        f = makepack.recolourer([{"hue": [180, 240], "to": 50}], 'models')
        r, g, b = makepack.rgb(f(blue)); self.assertTrue(r > b and g > b, 'blue to yellow')
        self.assertEqual(f(skin), skin)
        for v in makepack.KEEP: self.assertEqual(f(v), v)
        only = makepack.recolourer([{"hue": [180, 240], "to": 50, "flat": "only"}], 'models')
        self.assertEqual(only(blue), blue)
        self.assertNotEqual(makepack.recolourer([{"hue": [180, 240], "to": 50, "flat": "only"}], 'models', flat=True)(blue), blue)
        tex = makepack.recolourer([{"hue": [180, 240], "to": 50, "textures": [3]}], 'models', texno=2)
        self.assertEqual(tex(blue), blue)
        swap = makepack.recolourer([{"from": "#1a4db3", "to": "#b31a1a", "tol": 10}], 'sprites')
        r, g, b = makepack.rgb(swap(blue)); self.assertGreater(r, b)
        low = [{"hue": [180, 240], "to": 50, "zone": [0.5, 1.0]}]          # zones: a centaur's horse below its rider
        self.assertNotEqual(makepack.recolourer(low, 'models', zone=0.7)(blue), blue)
        self.assertEqual(makepack.recolourer(low, 'models', zone=0.2)(blue), blue)
        self.assertEqual(makepack.recolourer(low, 'models')(blue), blue)
        frame = makepack.recolour_frame(low, [0, blue, blue, blue, blue, 0], 1, 6)   # opaque rows 1-4
        self.assertEqual(frame[:3], [0, blue, blue]); self.assertNotEqual(frame[4], blue); self.assertEqual(frame[5], 0)

    def test_zone_rules_on_a_centaur(self):
        """Campbell: a horse rule ("zone": [0.5, 1]) recolours the horse's legs (flat, low) and leaves the rider's
        parts and the weapon as they were"""
        import makepack, cast, x8view, struct
        d = disc(); t = cast.Tables(d)
        sub = makepack.sub_models(d, t, 21, 0)[0]
        z = makepack.part_zones(sub)
        M = x8view.Model(sub)
        self.assertIsNone(z[M.weapon_part])
        self.assertLess(z[makepack.head_part(M)], 0.2); self.assertGreater(z[11], 0.85)    # head, a hoof
        new = makepack.recolour_model(sub, [{"hue": [150, 260], "smin": 0.1, "zone": [0.5, 1.0], "to": 0, "sat": 3,
                                             "val": 3, "flat": "only"}])
        def flats(data):
            cs = x8view.chunks(data); m = data[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
            return [[struct.unpack_from('>H', m, at + 12 * q + 6)[0] for q in range(npl)
                     if struct.unpack_from('>H', m, at + 12 * q + 10)[0] & 0xF == 4]
                    for _, (_pt, _n, _pl, npl, at, _vn) in makepack.part_records(m)[0]]
        a, b = flats(sub), flats(new)
        for i in range(len(a)):
            if z[i] is not None and z[i] < 0.45: self.assertEqual(a[i], b[i], i)
        self.assertNotEqual(a[10], b[10])                                      # a front leg

    def test_pack_is_ready(self):
        """a built pack: a model per weapon slot, sets with the importer's frame names and set.json, ready for make"""
        import makepack, cast, randomize, importer
        d = disc(); t = cast.Tables(d)
        recipe = {"name": "Tester", "pool": "Other", "stages": {"U": {"base": "Masqurin", "tier": 0}},
                  "rules": [{"hue": [165, 232], "to": 50}]}
        with tempfile.TemporaryDirectory() as tmp:
            pack, log = makepack.build(d, t, recipe, tmp)
            self.assertTrue(os.path.isfile(os.path.join(pack, 'U', 'model1', 'model.x8')))
            for kind in ('battle', 'field'):
                sf = os.path.join(pack, 'U', 'sprites', kind)
                prob, order = importer.set_order(sf, importer.frames_in(sf))
                self.assertEqual(prob, ''); self.assertTrue(order)
            folder, meta, kinds = randomize.pack_info(t, tmp, {'art': 'Tester'})
            self.assertIsNotNone(folder, kinds); self.assertEqual(kinds, {'P', 'F'})


class ChpEnc(unittest.TestCase):
    """the sprite frame encoder against the decoder (tools/port/chpset.py)"""
    def test_round_trip(self):
        import chpenc
        rnd = random.Random(5)
        cols = [0, 0x8000, 0x7FFF] + [0x8000 | rnd.randrange(0x8000) for _ in range(300)]   # more than the ring holds
        for w, h in ((40, 40), (48, 40), (56, 40)):
            px = []
            while len(px) < w * h: px += [rnd.choice(cols)] * rnd.choice((1, 2, 3, 7, 40, 300))
            px = px[:w * h]
            data = chpenc.encode_frame(px)
            back, n = chpset.decode(data, 0)
            self.assertEqual((back, n), (px, len(data)))

    def test_from_rgba(self):
        try:
            from PIL import Image
        except ImportError:
            self.skipTest('no Pillow')
        import chpenc
        im = Image.new('RGBA', (3, 1))
        im.putdata([(255, 8, 0, 255), (90, 90, 90, 100), (0, 0, 0, 200)])
        self.assertEqual(chpenc.from_rgba(im), [0x8000 | 1 << 5 | 31, 0, 0x8000])

    def test_literal_must_be_opaque(self):
        import chpenc
        with self.assertRaises(ValueError): chpenc.encode_frame([0x1234])

    @unittest.skipUnless(HAVE_DISC, 'needs the S3 image')
    def test_julians_sets(self):
        import chpenc, cast
        d = disc(); t = cast.Tables(d); n = 0
        for kind, tabs in t.sprite.items():
            for name, fmt, rows in tabs:
                if 7 not in rows: continue
                for f, off, size in t.row_sets(name, fmt, rows[7]):
                    s = d.read(f)[off:off + size]
                    e, _, frames = chpenc.layout(s)
                    old = [chpset.decode(s, o)[0][:e['w'] * e['h']] for o in frames]
                    new = chpenc.rebuild(s, old)
                    ne = chpset.entries(new)[0]
                    self.assertEqual([chpset.decode(new, o)[0][:e['w'] * e['h']] for o in chpset.offsets(new, ne['ft'])], old)
                    self.assertLessEqual(len(new), size); n += 1
        self.assertEqual(n, 18)


def check_placed(tc, t, new_of, read):
    """faces, models, every sprite table's rows (and the sets they point at answer to the slot), portraits"""
    d0 = t.disc
    fname, fbase = t.c['faces']
    for p, s in new_of.items():
        if p == s: continue
        for k in range(t.tiers):
            tc.assertEqual(read(fname)[fbase + 12 * (p + 60 * k):][:12], d0.read(fname)[fbase + 12 * (s + 60 * k):][:12])
        for name, base, size in t.c['models']:
            tc.assertEqual(read(name)[base + size * p:][:size], d0.read(name)[base + size * s:][:size], name)
        for k in range(t.tiers):
            for (f, slot), (g, sl2) in zip(t.face64(p, k), t.face64(s, k)):
                if f == g: tc.assertEqual(read(f)[slot * 0x2000:][:0x2000], d0.read(g)[sl2 * 0x2000:][:0x2000], f'{f} {p}')
    for kind, tabs in t.sprite.items():
        for name, fmt, rows in tabs:
            for p, s in new_of.items():
                if p == s or p not in rows: continue
                at = rows[p]
                row = read(name)[at:at + fmt]
                if fmt == 28:
                    tc.assertEqual(struct.unpack_from('>H', row)[0], p)
                    f = d0.by_index[struct.unpack_from('>H', row, 2)[0]]
                    sets = [(a * 0x800, b * 16) for a, b in (struct.unpack_from('>HH', row, 4 + 4 * k) for k in range(6))]
                else:
                    f = d0.by_index[struct.unpack_from('>I', row)[0]]
                    sets = [struct.unpack_from('>II', row, 4 + 8 * k) for k in range(6)]
                # empty slots (a two-tier character's third tier) have no set to answer to anyone
                sets = [o for o, size in sets if size >= 0x30 and struct.unpack_from('>H', d0.read(f), o)[0] != 0xFFFF]
                # the newcomer's own row of this table, or (a walking row they lack) their field row
                srcname, srcat = (name, rows[s]) if s in rows else \
                    next((n2, r[s]) for n2, f2, r in t.sprite['F'] if f2 == fmt and s in r)
                tc.assertEqual(t.row_sets(srcname, fmt, srcat)[0][0], f, f'{name} {kind}: slot {p} shows {s}\'s file')
                for o in sets:
                    tc.assertEqual(struct.unpack_from('>H', read(f), o)[0], p, f'{name} {kind} {p}: {f} set at {o:#x}')


@unittest.skipUnless(HAVE_DISC, 'needs the S3 image')
class CastV1(unittest.TestCase):
    """cast.py / randomize.py (v1): a placement read back table by table, the plan's modes, enemy versions"""
    @classmethod
    def setUpClass(cls):
        import cast, randomize
        cls.cast, cls.rz = cast, randomize
        cls.d = disc(); cls.t = cast.Tables(cls.d); cls.cat = randomize.Catalogue(cls.d)
        cls.new_of, _ = randomize.plan_characters(cls.cat, cls.cat.characters(), cls.cat.classes(), 'random', None,
                                                  random.Random(3))
        cls.mod = cast.place(cls.d, cls.t, cls.new_of)

    def read(self, name):
        m = self.mod
        return m.whole.get(name) or (bytes(m.new[name]) if name in m.new else self.d.read(name))

    def rows(self, name, off, size):
        d, out = self.read(name), []
        while d[off] != 0xFF: out.append(d[off:off + size]); off += size
        return out

    def test_tables_and_cast(self):
        self.assertEqual(len(self.t.cast()), 59)                 # Jane (59) has no rows on S3
        self.assertNotIn(59, self.t.cast())
        self.assertEqual({c for c in self.t.cast() if 'W' in self.t.kinds(c)}, {0, 7, 20})
        self.assertEqual(sorted(self.new_of), sorted(self.t.cast()))
        self.assertEqual(sorted(self.new_of.values()), sorted(self.t.cast()))

    def test_stats_rows_every_copy(self):
        orig = {c: sorted(r[1:] for r in self.t.stats(c)) for c in self.t.cast()}
        for name, off in self.t.c['stats']:
            got = collections.defaultdict(list)
            for r in self.rows(name, off, 123): got[r[0]].append(r[1:])
            for p, s in self.new_of.items():
                self.assertEqual(sorted(got[p]), orig[s], f'{name}: slot {p} has {s}\'s rows')

    def test_starting_rows_slot_level_and_tier(self):
        for name, off in self.t.c['start']:
            rows = {r[0]: r for r in self.rows(name, off, 32)}
            for p, s in self.new_of.items():
                rp, rs = self.t.start(p), self.t.start(s)
                new = rows[p]
                self.assertEqual(new[2], rp[2], f'{name}: slot {p} keeps its level')
                tiers = {self.cast.tier_of(r[1]) for r in self.t.stats(s)}
                want = self.cast.tier_of(rp[1])
                if want in tiers:                   # else the nearest tier s has (the owner, 27 Oct)
                    self.assertEqual(self.cast.tier_of(new[1]), want, f'{name}: slot {p} keeps its tier')
                else:
                    self.assertEqual(abs(self.cast.tier_of(new[1]) - want), min(abs(x - want) for x in tiers))
                self.assertIn(new[1], {r[1] for r in self.t.stats(s)}, f'{name}: {s}\'s own class line')
                self.assertEqual(new[3:], rs[3:], f'{name}: {s}\'s kit')
                self.assertIn((p, new[1]), {(r[0], r[1]) for r in self.rows(*self.t.c['stats'][0], 123)},
                              'the starting class has a stats row')

    def test_sprites_faces_models_names(self):
        check_placed(self, self.t, self.new_of, self.read)
        a, b = x5lib.X5(self.d.read('X5DREAM.BIN'), '').strings, x5lib.X5(self.read('X5DREAM.BIN'), '').strings
        for p, s in self.new_of.items(): self.assertEqual(b[0x13A + p], a[0x13A + s], 'record name')

    def test_leaving_characters(self):
        """a draw without some characters: their rows leave every copy; the tables keep their room"""
        chars = self.cat.characters()
        for r in chars:
            if r['key'] in ('SF3:44', 'SF3:45'): r['enabled'] = 'no'
        chars.append(dict(key='HA:Test', name='Outsider', origin='Shining the Holy Ark', scenario='', cls='0x00',
                          class_name='', pool='Shining Force III', enabled='yes', art='packs/test', notes=''))
        new_of, log = self.rz.plan_characters(self.cat, chars, self.cat.classes(), 'random', None, random.Random(9))
        self.assertTrue(any('HA:Test' in x for x in log))
        mod = self.cast.place(self.d, self.t, new_of, names=False, sheets=False)
        leaving = set(self.t.cast()) - set(new_of.values())
        rd = lambda n: bytes(mod.new[n]) if n in mod.new else self.d.read(n)
        for kind, size in (('stats', 123), ('start', 32), ('promo', 4)):
            for name, off in self.t.c[kind]:
                d, o = rd(name), off
                seen = set()
                while d[o] != 0xFF: seen.add(d[o]); o += size
                self.assertFalse(seen & leaving - set(new_of), f'{name} {kind}: rows of characters who left')
                self.assertEqual(len(d), len(self.d.read(name)))

    def test_modes(self):
        cat, chars, classes = self.cat, self.cat.characters(), self.cat.classes()
        pool = {int(r['cls'], 0): r['pool'] for r in classes}
        for mode in ('class', 'scenario'):
            new_of, log = self.rz.plan_characters(cat, chars, classes, mode, None, random.Random(1))
            self.assertEqual(sorted(new_of.values()), sorted(cat.t.cast()))
            for p, s in new_of.items():
                if mode == 'class': self.assertEqual(pool[cat.base_class(p)], pool[cat.base_class(s)])
                else: self.assertEqual(self.rz.force(p), self.rz.force(s))
        a = self.rz.plan_characters(cat, chars, classes, 'random', None, random.Random(7))[0]
        b = self.rz.plan_characters(cat, chars, classes, 'random', None, random.Random(7))[0]
        self.assertEqual(a, b)

    def test_set_class_literals(self):
        sites = self.cast.set_class_sites(self.d, self.t)
        self.assertEqual(sorted((x, c, k) for x, _, c, k in sites),
                         [('X1BTLAHL.BIN', 7, 0x20), ('X1BTLAHL.BIN', 7, 0x48), ('X1BTLAHL.BIN', 31, 0x58)])
        for x1, off, c, k in sites:
            new = self.read(x1)[off + 1]
            s = self.new_of[c]
            self.assertIn(new, {r[1] for r in self.t.stats(s)})
            self.assertEqual(self.cast.tier_of(new), self.cast.tier_of(k))

    def test_enemy_versions(self):
        ev = self.cast.enemy_versions(self.d, self.t)
        self.assertEqual({m: c for m, (c, _) in ev.items()}, {0x70: 47, 0x80: 42, 0x9C: 56, 0xA7: 50})
        mons = s3_enemies.Monsters(scenario.Game(self.d))
        fname, fbase = self.t.c['faces']
        names = x5lib.X5(self.read('X5SAMPLE.BIN'), '').strings if 'X5SAMPLE.BIN' in self.d.files else None
        for m, (p, tr) in ev.items():
            s = self.new_of[p]
            if s == p: continue
            k = mons.portrait[m]
            self.assertEqual(self.read('FACE64M.DAT')[k * 0x2000:][:0x2000],
                             self.d.read('FACE64D.DAT')[(3 + 3 * s + tr) * 0x2000:][:0x2000], 'portrait')
            self.assertEqual(self.read(fname)[fbase + 12 * (180 + k):][:12],
                             self.d.read(fname)[fbase + 12 * (s + 60 * tr):][:12], 'dialogue face')
            if names: self.assertEqual(names[0x648 + m], names[0x13A + s], 'monster name')

    def test_sheets_keep_size(self):
        for n in self.cast.sheets_of(self.d):
            if n in self.mod.new or n in self.mod.whole:
                self.assertEqual(len(self.read(n)), len(self.d.read(n)), n)
        found = self.cast.sheet_chars(self.d, self.t)
        self.assertIn(('XBORO.CHR', 0x2B), {(n, sid) for n, rows in found.items() for sid, *_ in rows})


class CastOtherDiscs(unittest.TestCase):
    """cast.py on S1, S2 and the PD: the tables load, the casts are the stories', and a placement planned under
    each disc's sprite rules reads back (no sheets, no names: those are the S3 tests')"""
    CASTS = {'S1': 20, 'S2': 39, 'PD': 60}

    def disc(self, tag):
        p = x5lib.DISCS.get(tag)
        if not p or not os.path.exists(p): self.skipTest(f'no {tag} image')
        return s3_swap.Disc(p)

    def test_tables_cast_and_placement(self):
        import cast, randomize
        for tag, n in self.CASTS.items():
            with self.subTest(tag):
                d = self.disc(tag); t = cast.Tables(d); cat = randomize.Catalogue(d)
                self.assertEqual(len(t.cast()), n)
                if tag == 'S2':
                    self.assertNotIn(7, t.cast())            # the unused second Julian
                    self.assertEqual(cat.key(31), 'SF3:7'); self.assertEqual(cat.disc_id('SF3:7'), 31)
                    self.assertFalse(t.can_take(20, 1))      # S1's characters have no field sprites on S2
                    self.assertTrue(t.can_take(1, 21))
                if tag == 'PD': continue      # placing: its FACE32C already passes S3's 0x10000 loader limit (open)
                new_of, log = randomize.plan_characters(cat, cat.characters(), cat.classes(), 'random', None, random.Random(4))
                self.assertEqual(sorted(new_of), sorted(t.cast()))
                self.assertTrue(all(t.can_take(p, s) for p, s in new_of.items()))
                mod = cast.place(d, t, new_of, names=False, sheets=False)
                read = lambda name: bytes(mod.new[name]) if name in mod.new else d.read(name)
                check_placed(self, t, new_of, read)
                for name, off in t.c['stats']:
                    rows, o = [], off
                    while read(name)[o] != 0xFF: rows.append(read(name)[o:o + 123]); o += 123
                    for p, s in new_of.items():
                        self.assertEqual(sorted(r[1:] for r in rows if r[0] == p), sorted(r[1:] for r in t.stats(s)), f'{name} {p}')


class SetJson(unittest.TestCase):
    """setjson.py: a set's frame order from the host's scripts and a definition's named animations"""
    def test_order(self):
        import setjson
        anims = [('Idle (Battle)', [('Idle (Battle) 1', 6), ('Idle (Battle) 2', 4), ('Idle (Battle) 3', 4), ('Idle (Battle) 2', 4)]),
                 ('Walking', [('Walking 1', 5), ('Idle (Field) 1', 5), ('Walking 2', 5), ('Walking 3', 5),
                              ('Idle (Field) 1', 5), ('Walking 4', 5)]),
                 ('StillFrame (Field)', [('Idle (Field) 1', 10)]),
                 ('Idle (Field)', [('Idle (Field) 1', 6), ('Idle (Field) 2', 4), ('Idle (Field) 3', 4), ('Idle (Field) 2', 4)])]
        scripts = [[(2, 10)], [(5, 6), (6, 4), (7, 4), (6, 4)], [(0, 5), (2, 5), (3, 5), (4, 5), (2, 5), (1, 5)]]   # S3 CBP00 tier 0
        have = {'Walking 1', 'Walking 2', 'Walking 3', 'Walking 4', 'Idle (Field) 1',
                'Idle (Battle) 1', 'Idle (Battle) 2', 'Idle (Battle) 3'}           # Idle (Field) 2-3 absent: not that idle
        frames = setjson.order(6, 48, scripts, anims, have)
        self.assertEqual([f.rsplit('_', 1)[0] for f in frames[::6]],
                         ['Walking 1', 'Walking 4', 'Idle (Field) 1', 'Walking 2', 'Walking 3',
                          'Idle (Battle) 1', 'Idle (Battle) 2', 'Idle (Battle) 3'])
        self.assertEqual(frames[:6], [f'Walking 1_{d}' for d in ('SSE', 'ESE', 'ENE', 'NNE', 'S', 'N')])
        with self.assertRaises(ValueError): setjson.order(6, 54, scripts, anims, have)      # pose 8 plays nowhere
        with self.assertRaises(ValueError): setjson.order(6, 48, scripts, anims, have - {'Walking 4'})

    def test_noted_hosts(self):
        import setjson
        names = {'Robby': 34, 'Masqurin': 2, 'Zero': 27}
        self.assertEqual(setjson.noted_hosts('SF1/SF2 draft: U on Masqurin tier 1; P on Zero tier 2. S1/S2 have two stages.', names),
                         {'U': (2, 1), 'P1': (27, 2)})
        self.assertEqual(setjson.noted_hosts('P on Master Mage (monster 56).', names), {})

    @unittest.skipUnless(HAVE_DISC, 'needs the S3 image')
    def test_batch(self):
        """every sprite folder of a packs folder: the noted host when its scripts fit the frames' pose names and
        size, a set.json written; a folder no host fits is reported and left alone"""
        import setjson, cast, packart, chpset
        if not os.path.isdir(setjson.SPRITES): self.skipTest('needs the sprite definitions')
        d = disc(); t = cast.Tables(d)
        small, full = packart.host_sets(d, t, {'disc': 'S3', 'kind': 'party', 'character': 0, 'tier': 0, 'set': 'battle'})
        e = chpset.entries(full)[0]
        nd, nframes, sc = setjson.scripts(full)
        names = setjson.order(nd, nframes, sc, setjson.animations(os.path.join(setjson.SPRITES, 'Synbios (U).SF3Sprite'), nd),
                              {'Walking 1', 'Walking 2', 'Walking 3', 'Walking 4', 'Idle (Field) 1', 'Idle (Battle) 1',
                               'Idle (Battle) 2', 'Idle (Battle) 3'})
        with tempfile.TemporaryDirectory() as tmp:
            packs = os.path.join(tmp, 'packs')
            for pack, frames in (('Tester', set(names)), ('Odd', {n.replace('Walking 4', 'Walking 9') for n in names})):
                os.makedirs(os.path.join(packs, pack, 'U', 'sprites', 'battle'))
                with open(os.path.join(packs, pack, 'character.json'), 'w', encoding='utf-8') as f:
                    json.dump({'meta': {'name': pack, 'stages': ['U'], 'notes': 'U on Synbios tier 0.'}}, f)
                for n in frames:
                    write_png(os.path.join(packs, pack, 'U', 'sprites', 'battle', n + '.png'), e['w'], e['h'], bytes(4 * e['w'] * e['h']))
            rows = {r[0]: r for r in setjson.batch(d, t, packs, write=True)}
            self.assertEqual(rows['Tester'][3:], ('Synbios 0/0', 'the noted host'))
            with open(os.path.join(packs, 'Tester', 'U', 'sprites', 'battle', 'set.json'), encoding='utf-8') as f:
                sj = json.load(f)
            self.assertEqual((sj['host'], sj['frames']), ({'disc': 'S3', 'kind': 'party', 'character': 0, 'tier': 0, 'set': 'battle'}, names))
            self.assertEqual(rows['Odd'][3], '')
            self.assertIn('no party host fits', rows['Odd'][4])
            self.assertFalse(os.path.exists(os.path.join(packs, 'Odd', 'U', 'sprites', 'battle', 'set.json')))
            self.assertEqual(setjson.batch(d, t, packs)[1][4], 'has a set.json')


class Roster(unittest.TestCase):
    """roster.py: growth figures and the audit of a sheet row against a stats row (no disc)"""
    def test_figures(self):
        import roster
        self.assertEqual((roster.PLUS_ONE[2], roster.PLUS_ONE[0x80], roster.PLUS_ONE[0xFF]), (1, 8128, 16383))
        self.assertAlmostEqual(roster.figure(True, 5, 56), 0.9252, places=4)      # Arthur's Innovator HP, 30-99
        self.assertEqual(roster.gain(True, 5, 0.925), 56)
        self.assertEqual(roster.gain(True, 5, 0.667), 41)
        self.assertEqual(roster.gain(True, 5, 1.0), 69)          # +70 shows 1.000 too: the nearest
        self.assertEqual(roster.gain(False, 2, 15.0), 30)        # the editor's display wraps here
        self.assertEqual([round(roster.figure(False, 0, k), 3) for k in range(5)], [0, 0.123, 0.496, 0.873, 1])
        self.assertIsNone(roster.gain(False, 0, 0.25))

    def test_audit(self):
        import roster
        row = bytearray(123); row[1] = 1
        hp, attack = [10, 14, 19, 21, 23, 26, 40], [5, 6, 7, 8, 7, 9, 10]          # Attack dips at level 14
        for si in range(5): row[3 + 8 * si:10 + 8 * si] = bytes(hp if si == 0 else attack if si == 2 else [5] * 7)
        row[0x5A:0x5F] = bytes([2, 5, 1, 0, 0]); row[0x6A] = 1; row[0x73] = 11; row[0x77] = 121
        names = lambda d: {v.lower(): k for k, v in d.items()}
        game = type('G', (), dict(classes={1: 'Swordsman', 2: 'Bow Master'}, spells={1: 'Blaze'}, items={1: 'Short Sword'},
                                  types={11: 'Sword', 121: 'Ring'}, rows=lambda self, c: {0: bytes(row)},
                                  bonus=lambda self, i: [0] * 8))()
        game.class_id, game.spell_id, game.item_id, game.type_id = map(names, (game.classes, game.spells, game.items, game.types))
        sheet = {'Characters': 'Max', 'SF3XID': '0', 'Type': 'Player', 'Class UP': 'Swordsman', 'Class P1': 'Bowmaster',
                 'Initial Class': 'Hero', 'Luck': '2', 'Move': '5', 'Turns': '1', 'HP Regen': '0', 'MP Regen': '0',
                 'Slow %': '0', 'Boost %': '0', 'Movement Type': 'Normal', 'Weapon #1': 'Swords', 'Accessory #1': 'Ring'}
        for si, s in enumerate(roster.STATS):
            cv = hp if si == 0 else attack if si == 2 else [5] * 7
            sheet[f'{s} (Base)'] = str(cv[0])
            for b in range(6): sheet[f'U-{s}Curve{b + 1}'] = roster.fmt(roster.figure(False, b, max(0, cv[b + 1] - cv[b])))
        for el in roster.ELEMENTS: sheet[f'{el} Resistance (Unpromoted)'] = sheet[f'{el} Bonus (Unpromoted)'] = '0'
        sheet['HP (Base)'] = '11'; sheet['U-HPCurve6'] = '1.000'; sheet['U-MPCurve1'] = '0.25'
        got = {(o[0], o[2]): o[4] for o in roster.audit([sheet], game)}
        self.assertEqual(got, {('correct', 'HP (Base)'): 10, ('correct', 'U-HPCurve6'): roster.fmt(roster.figure(False, 5, 14)),
                               ('correct', 'U-MPCurve1'): '0.000', ('correct', 'Weapon #1'): 'Sword',
                               ('correct', 'Class P1'): 'Bow Master', ('info', 'Initial Class'): '',
                               ('correct', 'Initial Class'): '', ('info', 'U-AttackCurve4'): '', ('info', 'U-AttackCurve5'): ''})

    def test_load_repeated_column(self):
        """a column name the sheet repeats reads its first column (1 Nov 2026: a stale second "Class UP")"""
        import roster
        with tempfile.TemporaryDirectory() as tmp:
            p = os.path.join(tmp, 'r.csv')
            with open(p, 'w', encoding='cp1252', newline='') as f:
                csv.writer(f).writerows([['Characters', 'Class UP', 'Luck', 'Class UP'], ['Gatt', 'Warrior', '–', 'Werewolf']])
            rows = roster.load(p)
        self.assertEqual((rows[0]['Class UP'], rows[0]['Luck']), ('Warrior', ''))
        self.assertEqual(roster.load.repeated, ['Class UP'])

    def test_one_look_per_character(self):
        """alternative packs of one character (same name and pool) are one candidate; the seed picks the look"""
        import randomize
        make = lambda: {f'pack:{f}': (f, {'name': n, 'pool': p}, {'P', 'F'}) for f, n, p in
                        (('Kazin', 'Kazin', 'SF2'), ('Kazin (alt)', 'Kazin', 'SF2'), ('Akane', 'Akane', 'StHA'),
                         ('Luke', 'Luke', 'SF2'), ('Luke (Lug)', 'Luke', 'SF1'))}
        seen = set()
        for seed in range(20):
            packs = make(); log = randomize.one_look(packs, seed)
            self.assertEqual(len(packs), 4); self.assertEqual(len(log), 1)
            self.assertIn('pack:Akane', packs); self.assertIn('pack:Luke (Lug)', packs)
            seen |= {k for k in packs if k.startswith('pack:Kazin')}
        self.assertEqual(seen, {'pack:Kazin', 'pack:Kazin (alt)'})

    def test_pack_rows_by_name_and_game(self):
        """a pack's roster row: its folder's name; a name two rows share, or a folder the sheet lacks, by the
        pack's name and game (never another game's character of that name)"""
        import randomize
        rows = [dict(Characters='Luke', Type='SF1'), dict(Characters='Luke', Type='SF2'),
                dict(Characters='Arthur', Type='Player'), dict(Characters='Arthur (stha)', Type='SArk')]
        find = lambda folder, name, pool: randomize.roster_row(rows, os.path.join('packs', folder), {'name': name, 'pool': pool})
        self.assertEqual(find('Luke', 'Luke', 'Shining Force 2'), rows[1])
        self.assertEqual(find('Luke (Lug)', 'Luke', 'Shining Force 1'), rows[0])
        self.assertEqual(find('Arthur (stha)', 'Arthur', 'Shining the Holy Ark'), rows[3])
        self.assertIsNone(find('Arthur (stha) U', 'Arthur', 'Shining the Holy Ark'))
        self.assertEqual(find('Arthur', 'Arthur', 'Shining Force III'), rows[2])
        # 1 Nov sheet: one Luke (SF1); SF2's is "Rude", so the SF2 "Luke" pack has no row (not SF1's)
        rows[:2] = [dict(Characters='Luke', Type='SF1'), dict(Characters='Rude', Type='SF2')]
        self.assertIsNone(find('Luke', 'Luke', 'Shining Force 2'))
        self.assertEqual(find('Luke (Lug)', 'Luke', 'Shining Force 1'), rows[0])

    def test_rows(self):
        """a sheet row's stats rows within the disc: the line by the engine's promotion, curves by the sheet's
        silent levelling, spell levels the disc has, its bonus rows, its names"""
        import roster
        names = lambda d: {v.lower(): k for k, v in d.items()}
        bonus = {i: [0] * 8 for i in range(roster.BONUS_ROWS)}; bonus[7] = [0, 2, 0, 0, 0, 0, 0, 0]
        classes = {0x00: 'Swordsman', 0x05: 'Archer', 0x20: 'Hero', 0x25: 'Sniper', 0x31: 'Gunner', 0x48: 'Champion'}
        game = type('G', (), dict(classes=classes, spells={1: 'Blaze', 0x0E: 'Sleep'}, spell_levels={1: 4, 0x0E: 1},
                                  abilities={1: 'Sonic Wave'}, types={11: 'Sword'}, bonus=lambda self, i: bonus[i]))()
        game.class_ids = {v.lower(): {k} for k, v in classes.items()}
        game.spell_id, game.ability_id, game.type_id = map(names, (game.spells, game.abilities, game.types))
        r = {'Characters': 'Max', 'Class UP': 'Swordsman', 'Class P1': 'Hero', 'Class P2': 'Champion', 'Luck': '3',
             'Move': '5', 'Turns': '1', 'Slow %': '30', 'Boost %': '20', 'Movement Type': 'Normal',
             'Weapon #1': 'Sword', 'Weapon #2': 'Cane', 'Weapon 1 Special 1': 'Sonic Wave',
             'Weapon 1 Special 2': 'Pay Attention', 'Learns 1 (Unpromoted)': 'Blaze 1 @ L1',
             'Learns 2 (Unpromoted)': 'Sleep 2 @ L5', 'Fire Bonus (Unpromoted)': '2', 'Fire Bonus (Promoted)': '3'}
        for si, s in enumerate(roster.STATS):
            r[f'{s} (Base)'], r[f'{s} (P)'], r[f'{s} (I)'] = '10', '4', '6'
            for t in 'UPI':
                for b in range(6): r[f'{t}-{s}Curve{b + 1}'] = roster.fmt(roster.figure(t != 'U', b, 2))
        line, notes = roster.class_line(r, game)
        self.assertEqual((line, notes), ({0: 0x00, 1: 0x20, 2: 0x48}, []))
        line2, notes2 = roster.class_line(dict(r, **{'Class UP': 'Archer', 'Class P1': 'Gunner'}), game)
        self.assertEqual(line2, {0: 0x05, 1: 0x25, 2: 0x48}); self.assertIn('promotes to Sniper', notes2[0])
        rows, notes = roster.stats_rows(r, game, line)
        u, p, i = rows[0], rows[1], rows[2]
        self.assertEqual(list(u[3:10]), [10, 12, 14, 16, 18, 20, 22])
        self.assertEqual(list(p[2:10]), [4, 18, 20, 22, 24, 26, 28, 30])       # U level 10 (14) + 4
        self.assertEqual(list(i[2:10]), [6, 32, 34, 36, 38, 40, 42, 44])       # P level 20 (26) + 6
        self.assertEqual((u[1], p[1], i[1]), (0x00, 0x20, 0x48))
        self.assertEqual(bytes(u[0x2A:0x30]), bytes([1, 1, 1, 0, 0, 0]))       # Sleep 2: the disc has 1 level
        self.assertEqual((u[0x4E], u[0x4F], u[0x73], u[0x74]), (1, 0, 11, 0))
        self.assertEqual((u[0x5A], u[0x5B], u[0x67], u[0x68], u[0x6A]), (3, 5, 30, 20, 1))
        self.assertEqual((u[0x69], p[0x69]), (7, 7))                            # Fire 3: the nearest row, Fire 2
        for part in ('Sleep 2 @ L5 dropped', 'Pay Attention', 'Weapon #2 Cane', 'are no row of the disc'):
            self.assertTrue(any(part in n for n in notes), part)


if __name__ == '__main__':
    unittest.main()
