"""Tests for the randomizer tools (docs/RANDOMIZER.md): the character swap, the item randomizer, the
item catalogue and the importer's checks. The disc tests need a translated S3 image (SF3_S3_IMAGE,
default the one next to the repository) and are skipped without it; the all-scenario tests use the
other discs of tools/text/x5lib.py DISCS where they exist.

    python -I test_randomizer.py [-v]
"""
import os, sys, json, struct, random, tempfile, unittest, collections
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
            open(p, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
                                + chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b''))
        return p

    def item(self, ident):
        return next(it for it in charspec.items(self.m['meta']) if it['id'] == ident)

    def problem(self, ident, value):
        self.m['files'][ident] = value
        return importer.check_entry(self.item(ident), value, self.m, self.dir)

    def test_sizes(self):
        self.png('U/portrait/portrait.png', 64, 64); self.png('U/portrait/bad.png', 60, 64)
        self.assertEqual(self.problem('U/portrait/portrait', 'U/portrait/portrait.png'), '')
        self.assertIn('expected 64 x 64', self.problem('U/portrait/portrait', 'U/portrait/bad.png'))
        self.png('U/sprite/walking.png', 160, 160); self.png('U/sprite/w3.png', 120, 160); self.png('U/sprite/idle.png', 120, 120)
        self.assertEqual(self.problem('U/sprite/walking', 'U/sprite/walking.png'), '', '4 walking frames are fine')
        self.assertNotEqual(self.problem('U/sprite/walking', 'U/sprite/w3.png'), '')
        self.assertNotEqual(self.problem('U/sprite/idle', 'U/sprite/idle.png'), '')

    def test_frames_and_values(self):
        self.png('U/portrait/eyes_1.png', 32, 12); self.png('U/portrait/eyes_2.png', 32, 10)
        self.m['files']['U/portrait/eyes_1'] = 'U/portrait/eyes_1.png'
        self.assertIn('same size', self.problem('U/portrait/eyes_2', 'U/portrait/eyes_2.png'))
        self.assertEqual(self.problem('U/portrait/eyes_xy', '10,20'), '')
        self.assertNotEqual(self.problem('U/portrait/eyes_xy', '70,1'), '')
        self.assertNotEqual(self.problem('U/portrait/eyes_xy', 'ten'), '')
        self.assertIn('no file', self.problem('U/model1/anim/special_1', {'same_as': 'attack_close'}))
        self.m['files']['U/model1/anim/attack_close'] = {'in_model': True}
        self.assertEqual(importer.check_entry(self.item('U/model1/anim/special_1'), {'same_as': 'attack_close'}, self.m, self.dir), '')

    def test_required_follow_options(self):
        req = lambda: {it['id'] for it in charspec.items(self.m['meta']) if it['required']}
        self.assertNotIn('U/sprite/flying', req())
        self.m['meta']['options']['flies'] = True
        self.assertIn('U/sprite/flying', req())

    def test_autofill_save_load(self):
        self.png('U/portrait/portrait.png', 64, 64)
        os.makedirs(os.path.join(self.dir, 'U', 'model1', 'anim'))
        open(os.path.join(self.dir, 'U', 'model1', 'model.glb'), 'wb').write(b'x')
        open(os.path.join(self.dir, 'U', 'model1', 'anim', 'idle.FBX'), 'wb').write(b'x')
        self.assertEqual(importer.autofill(self.m, self.dir, self.dir), 3)
        self.assertEqual(self.m['files']['U/model1/anim/idle'], 'U/model1/anim/idle.FBX')
        p = os.path.join(self.dir, 'character.json'); importer.save(self.m, p)
        m2 = importer.load(p)
        self.assertEqual(m2['files'], self.m['files'])
        ok, text = importer.report(m2, self.dir)
        self.assertFalse(ok)                      # most required entries are still empty

    def test_sheet_replaces_strips(self):
        req = lambda: {it['id'] for it in charspec.items(self.m['meta'], self.m['files']) if it['required']}
        self.assertIn('U/sprite/idle', req())
        self.m['files']['U/sprite/sheet_png'] = 'a.png'
        self.assertIn('U/sprite/idle', req())
        self.assertIn('both', importer.check_entry(self.item('U/sprite/sheet_png'), 'a.png', self.m, self.dir))
        self.m['files']['U/sprite/sheet_def'] = 'a.SF3Sprite'
        self.assertNotIn('U/sprite/idle', req())

    def test_rebase(self):
        p = self.png('U/portrait/portrait.png', 64, 64)
        self.m['files'].update({'U/portrait/portrait': p, 'P2/portrait/eyes_xy': '20,18'})
        importer.rebase(self.m, None, self.dir)
        self.assertEqual(self.m['files']['U/portrait/portrait'], 'U/portrait/portrait.png')
        self.assertEqual(self.m['files']['P2/portrait/eyes_xy'], '20,18')
        other = tempfile.mkdtemp()
        importer.rebase(self.m, self.dir, other)
        self.assertTrue(os.path.isabs(self.m['files']['U/portrait/portrait']))
        self.assertEqual(self.m['files']['P2/portrait/eyes_xy'], '20,18')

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

    def test_frames_need_position(self):
        self.png('U/portrait/eyes_1.png', 32, 12)
        self.m['files']['U/portrait/eyes_1'] = 'U/portrait/eyes_1.png'
        self.assertIn('needed', importer.check_entry(self.item('U/portrait/eyes_xy'), None, self.m, self.dir))
        self.assertIn('run past', self.problem('U/portrait/eyes_xy', '50,60'))
        self.assertEqual(self.problem('U/portrait/eyes_xy', '16,20'), '')

    def test_bad_frame_size(self):
        self.png('U/sprite/idle.png', 120, 160)
        self.m['meta']['frame_size'] = [0, 40]
        self.assertNotEqual(self.problem('U/sprite/idle', 'U/sprite/idle.png'), '')
        self.assertTrue(importer.check_all(self.m, self.dir)[1])

    def test_name_rule(self):
        self.m['meta']['name'] = 'A' * 15
        self.assertTrue(any('14' in x for x in importer.check_all(self.m, self.dir)[1]))

    def test_checklist(self):
        out = os.path.join(self.dir, 'list.csv'); importer.checklist(self.m, out)
        rows = open(out, encoding='utf-8').read().splitlines()
        self.assertEqual(len(rows) - 1, len(charspec.items(self.m['meta'])))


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


if __name__ == '__main__':
    unittest.main()
