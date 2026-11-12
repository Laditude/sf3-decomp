"""SF3X-ERA TOOL (tools/build_unified.py's `fixes` step for the deprecated SF3X images): no SF3Sync build uses it, and
nothing of it may go into one (12 Nov 2026, the user: nothing from SF3X or the translation patcher; fixes are the
engine's own options and builder items, docs/BUGS_AND_FIXES.md). Kept for reading only.

SF3Sync's own versions of the fixes and options it carries from other patch sets (README: SF3Sync is
applied on its own). Writes one patch-wizard mod folder for the Scenario 3 disc: whole files and DFR
edits, all made here from the player's discs (no game data in the repository).

    python -I build_fixes.py OUT_DIR [--s3 S3.bin] [--pd PD.bin] [--wizard PATCHES_DIR]

OUT_DIR gets GS-9203/ (the mod folder: files and *.DFR) and report.txt. Each fix below is a function
that adds files or DFR records; docs/BUGS_AND_FIXES.md lists them.

PD portraits (`pd_portraits`): the Premium Disc's redrawn portraits for the final promotions of
Synbios, Dantares, Irene, Julian, Medion and Edmund, and Jane's three portraits, as the SF3Translation
wizard's "PD Portraits" option (its files are the PD's own). Taken from the PD disc: FACE32A/C/D,
FACE64A/B/C/D/M and the KAO files of those characters (and KAO131). Beyond the file swap:
  - X022's dialogue face table (300 x {file, offset, size} at file 0x65B0): the entries that point
    into a replaced KAO file take the PD's offset and size (Jane's three portraits moved, Irene's and
    Edmund's final ones are smaller);
  - the status / HQ / encyclopedia portrait tables (X017 0x0608D8C8, X008, X025: per file, character
    and tier, the offset of a 64x64 slot): S3 shows Jane's final promotion from FACE64C slot 2 (another
    character's) and FACE64D slot 2; the PD has slots 62 and 182 for it.
"""
import os, sys, json, struct, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'disc')); sys.path.insert(0, os.path.join(HERE, '..', 'text'))
from iso import Iso
import x5lib


class Disc:
    def __init__(self, path):
        self.iso = Iso(path); self.files = {e['name']: e for e in self.iso.walk()}
    def read(self, name):
        e = self.files[name]; return self.iso.read(e['lba'], e['size'])


class Out:
    def __init__(self, s3):
        self.s3, self.whole, self.dfr, self.rep = s3, {}, collections.defaultdict(list), []
    def file(self, name, data, why):
        self.whole[name] = data; self.rep.append(f'{name}: whole file ({len(data)} bytes; S3 {self.s3.files[name]["size"]}) - {why}')
    def edit(self, name, off, new, why):
        old = self.s3.read(name)[off:off + len(new)]
        if old == new: return
        self.dfr[name].append((off, old, new, why))
    def write(self, out):
        g = os.path.join(out, 'GS-9203'); os.makedirs(g, exist_ok=True)
        for f in os.listdir(g): os.remove(os.path.join(g, f))
        for name, data in self.whole.items(): open(os.path.join(g, name), 'wb').write(data)
        for name, recs in self.dfr.items():
            recs.sort()
            for (a, o1, n1, _), (b, *_r) in zip(recs, recs[1:]):
                if a + len(n1) > b: raise SystemExit(f'{name}: overlapping edits at 0x{a:X} and 0x{b:X}')
            open(os.path.join(g, name + '.DFR'), 'w', encoding='utf-8', newline='\r\n').write(
                ''.join(f'{o:X},{a.hex().upper()},{b.hex().upper()} ;{w}\n' for o, a, b, w in recs))
            self.rep.append(f'{name}.DFR: {len(recs)} edits ({", ".join(sorted(set(w.split(":")[0] for *_x, w in recs)))})')
        open(os.path.join(out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(self.rep) + '\n')


# ---- PD portraits ------------------------------------------------------------------------------
PORTRAIT_FILES = ['FACE32A.DAT', 'FACE32C.DAT', 'FACE32D.DAT', 'FACE64A.DAT', 'FACE64B.DAT', 'FACE64C.DAT',
                  'FACE64D.DAT', 'FACE64M.DAT', 'KAO000.DAT', 'KAO001.DAT', 'KAO006.DAT', 'KAO007.DAT',
                  'KAO020.DAT', 'KAO042.DAT', 'KAO059.DAT', 'KAO131.DAT']
X022_FACES = 0x65B0                     # X022.BIN file offset of the dialogue face table (300 x 12)
SLOT = 0x2000                           # one 64x64 16-bit portrait in a FACE64 file
JANE_RUNS = ((60, 61), (180, 181))      # Jane's tiers 0 and 1 in FACE64C / FACE64D (S3 and PD agree)


def pd_portraits(s3, pd, out):
    why = 'PD portraits'
    for n in PORTRAIT_FILES:
        out.file(n, pd.read(n), why)
    # dialogue faces: entries pointing into a replaced KAO file take the PD's offset and size
    x3, xp = s3.read('X022.BIN'), pd.read('X022.BIN')
    kao3 = {s3.files[n]['dirindex']: n for n in PORTRAIT_FILES if n.startswith('KAO')}
    kaop = {pd.files[n]['dirindex']: n for n in PORTRAIT_FILES if n.startswith('KAO')}
    for f in range(300):
        o = X022_FACES + 12 * f
        fid3, off3, sz3 = struct.unpack_from('>III', x3, o)
        fidp, offp, szp = struct.unpack_from('>III', xp, o)
        if fid3 in kao3 and kaop.get(fidp) == kao3[fid3] and (off3, sz3) != (offp, szp):
            out.edit('X022.BIN', o + 4, struct.pack('>II', offp, szp), f'{why}: face {f} ({kao3[fid3]})')
    # status / HQ / encyclopedia portrait slots: Jane's final promotion as the PD's
    x17p = pd.read('X017.BIN')
    for name in ('X008.BIN', 'X017.BIN', 'X025.BIN'):
        x = s3.read(name)
        for a, b in JANE_RUNS:
            run = struct.pack('>II', a * SLOT, b * SLOT)
            i = x.find(run + struct.pack('>I', 2 * SLOT))
            if i < 0: raise SystemExit(f'{name}: Jane portrait run {a},{b} not found')
            j = x17p.find(run)
            new = struct.unpack_from('>I', x17p, j + 8)[0] if j >= 0 else None
            if new is None or new // SLOT not in (62, 182): raise SystemExit(f'PD X017: no slot after {a},{b}')
            out.edit(name, i + 8, struct.pack('>I', new), f'{why}: Jane final promotion -> slot {new // SLOT}')


# ---- difficulty options and sound test without clearing the game --------------------------------
# X018 (options) offers them only while 0x060214D1 is set (X032 sets it on finding a cleared save;
# nothing else reads it). Its five reads become mov #1,r1 (as the wizard's "Difficulty Options and
# Sound Test"). Each site is checked: mov.b @rN,r1 with rN last loaded from the flag's address.
X018_BASE, CLEARED = 0x06088000, 0x060214D1
X018_UNLOCK = (0x158C, 0x15EC, 0x174C, 0x1C48, 0x1DBE)


def options_unlocked(s3, out):
    x = s3.read('X018.BIN')
    for o in X018_UNLOCK:
        w = struct.unpack_from('>H', x, o)[0]
        if w & 0xFF0F != 0x6100: raise SystemExit(f'X018 +{o:X}: {w:04X} is not mov.b @rN,r1')
        n = w >> 4 & 15
        for j in range(o - 2, max(o - 0x200, 0), -2):          # the last mov.l @(disp,PC),rN before it
            v = struct.unpack_from('>H', x, j)[0]
            if v >> 8 == 0xD0 | n:
                lit = ((X018_BASE + j + 4) & ~3) + 4 * (v & 0xFF)
                if struct.unpack_from('>I', x, lit - X018_BASE)[0] != CLEARED:
                    raise SystemExit(f'X018 +{o:X}: r{n} is not the cleared flag')
                break
        else: raise SystemExit(f'X018 +{o:X}: no load of r{n} found')
        out.edit('X018.BIN', o, bytes([0xE1, 0x01]), 'difficulty options and sound test: always offered')


# ---- small engine and data fixes (the wizard's S3 bug fixes, done here from S3's own bytes) -------
def difficulty_order(s3, out):
    """X012 0x06075126/0x06075128: the two difficulty flags the enemy-stat scaling tests come in the
    wrong order (0x11D, 0x11C), so the third and second settings are swapped (wizard: Difficulty Fix)."""
    x = s3.read('X012.BIN')
    if x[0x5126:0x512A] != bytes.fromhex('011D011C'): raise SystemExit('X012: difficulty flag words not found')
    out.edit('X012.BIN', 0x5126, bytes.fromhex('011C011D'), 'difficulty order: flags 0x11C, 0x11D')


def garosh_growth(s3, out):
    """Garosh's stats row (character 36, class 0x4C; X033 row 119, copies in X031 and X046): its growth
    curve's last point is 0x0C where the curve goes on to 0x79, so his stats drop at levels 20-29 after
    the final promotion (wizard: Garosh Leveling Fix)."""
    for name, base in (('X033.BIN', 0x1030), ('X031.BIN', 0x0FF4), ('X046.BIN', None)):
        x = s3.read(name)
        if base is None:                                   # X046: a copy of the rows elsewhere
            ref = s3.read('X033.BIN')[0x1030 + 119 * 0x7B:0x1030 + 120 * 0x7B]
            o = x.find(ref[:0x20])
        else:
            o = base + 119 * 0x7B
        if o < 0 or x[o] != 36 or x[o + 1] != 0x4C or x[o + 8] != 0x0C:
            raise SystemExit(f'{name}: Garosh row not as expected')
        out.edit(name, o + 8, b'\x79', 'Garosh growth curve point 0x0C -> 0x79')


STATS_ROW, START_ROW, JANE = 0x7B, 32, 59
def stats_rows(d, at):
    """offsets of the stats rows (0x7B bytes) from `at` to the 0xFF that ends them"""
    out = []
    while d[at] != 0xFF: out.append(at); at += STATS_ROW
    return out, at


def pd_jane(s3, pd, out):
    """Jane (character 59, the owner 20 Oct 2026: she joins the merged game). S3 has her name, sprites, portraits
    and a second-promotion row (X024: 59, 0x42 -> 0x6B), but no stats row and no starting row. The PD adds
    one of each (its X033): stats row (59, class 0x6B, its 108th class) and starting row (class 0x6B,
    level 14, weapon 0x12B, item 0x69 Royal Tiara; docs/pd_changes/misc.md). S3 left room for exactly
    one more of each: its stats tables (X033 file 0x1030, X031 0x0FF4, X046's copy) end with 0xFF and
    0x7B zero bytes, and the starting rows (X033 0x54E6) with 0xFF and 32 zero bytes before the end of
    the file. Item 0x12B (the PD's Thunder Wand; S3's slot is empty) comes from the PD bank's port
    (tools/port/items.py filled_slots)."""
    s33, p33 = s3.read('X033.BIN'), pd.read('X033.BIN')
    p_rows, _ = stats_rows(p33, p33.find(s33[0x1030:0x1030 + 0x40]))
    jane = [r for r in p_rows if p33[r] == JANE]
    if len(jane) != 1: raise SystemExit(f'PD X033: {len(jane)} stats rows for Jane')
    row = p33[jane[0]:jane[0] + STATS_ROW]
    for name, base in (('X033.BIN', 0x1030), ('X031.BIN', 0x0FF4), ('X046.BIN', None)):
        x = s3.read(name)
        rows, end = stats_rows(x, base if base is not None else x.find(s33[0x1030:0x1030 + 0x40]))
        if any(x[r] == JANE for r in rows): raise SystemExit(f'{name}: already has a stats row for Jane')
        if x[end + 1:end + 1 + STATS_ROW] != bytes(STATS_ROW):
            raise SystemExit(f'{name}: no free row after the stats rows at 0x{end:X}')
        out.edit(name, end, row + b'\xff', "Jane: the PD's stats row (59, class 0x6B)")
    t = 0x54E6
    while s33[t] != 0xFF: t += START_ROW
    if (t - 0x54E6) // START_ROW != JANE or s33[t + 1:t + 1 + START_ROW] != bytes(START_ROW):
        raise SystemExit('X033: the starting rows are not 0..58 with room for one more')
    pk = p33.find(s33[0x54E6:0x54E6 + START_ROW])
    start = p33[pk + START_ROW * JANE:pk + START_ROW * (JANE + 1)]
    if start[0] != JANE or start[1] != 0x6B: raise SystemExit(f'PD X033: starting row 59 is {start[:2].hex()}')
    out.edit('X033.BIN', t, start + b'\xff', "Jane: the PD's starting row (class 0x6B, level 14)")


def unpromoted_music(s3, out):
    """X007 0x0605D714: battle music for party units, per force (nibble & 3) x promotion tier. S3 gives
    the unpromoted tier the promoted track; S2's own table plays 0x01 (Synbios's force) and 0x03
    (Medion's) there (wizard: Sc3 Unpromoted Music Fix; Julian's 0x07 has no unpromoted version)."""
    x = s3.read('X007.BIN')
    if x[0x9214:0x9220] != bytes.fromhex('02020A02020A04040A07070A'): raise SystemExit('X007: party music table')
    for o, v in ((0x9214, 0x01), (0x9217, 0x01), (0x921A, 0x03)):
        out.edit('X007.BIN', o, bytes([v]), 'unpromoted battle music')


def rogan_sprite(s3, out):
    """CBPnn.CHP (character nn's battle-map sprite sets) start each set with the character id; Rogan's
    CBP41 says 0x36 in all six sets (wizard: Rogan Sprite Fix)."""
    x = s3.read('CBP41.CHP')
    sets = [o for o in range(0, len(x), 0x800) if x[o:o + 6] == bytes.fromhex('003600280028')]
    if len(sets) != 6: raise SystemExit(f'CBP41: {len(sets)} sprite sets found')
    for o in sets: out.edit('CBP41.CHP', o, b'\x00\x29', "Rogan's sprite sets: character id 41")


def pd_sprites(s3, pd, out):
    """Dantares's Paladin field sprite (CBP01.CHP) and Jane's sprites and combat model (CBF59.CHP,
    CBP59.CHP, X8PC59X.BIN; S3's X8PC59X is a 2-byte stub): the PD's files (wizard: Dantares Paladin
    Sprite Fix, Jane Sprite Fix; theirs are the PD's)."""
    for n in ('CBP01.CHP', 'CBF59.CHP', 'CBP59.CHP', 'X8PC59X.BIN'):
        out.file(n, pd.read(n), 'PD sprites (Dantares Paladin, Jane)')


# ---- Thanatos's combat animation (PD change 7, docs/pd_changes/README.md) ------------------------
EFFECT_SLOT = 0x8000                    # EFFECT.BIN: 32 KB overlays, loaded to 0x06048D00 and run (docs/SPECIALS.md)
OVERLAY = (0x06048D00, 0x06048D00 + EFFECT_SLOT)
THANATOS = (22, 69)                     # X014's spell table: spell 0x29 -> S3 slot 22 (no other spell or
                                        # effect type uses it), PD slot 69 (a variant of its slot 22)
OVERLAY_FILE_IDS = (0x77C, 0x79C)       # slot 22's file-id words (MGCIRCLE.BIN: S3 0x19C, PD 0x160)


def outside(s):
    """work-RAM addresses an overlay's aligned words point at outside the overlay itself"""
    return {v for v in struct.unpack(f'>{EFFECT_SLOT // 4}I', s)
            if 0x06000000 <= v < 0x06100000 and not OVERLAY[0] <= v < OVERLAY[1]}


def thanatos_pd(s3, pd, out):
    """The PD's Thanatos animation (the owner: PD version): the PD's EFFECT.BIN slot 69 replaces S3's slot
    22. The PD links its overlays to its own 1ST addresses; slot 22 is on both discs, linked to each,
    so the aligned words where the two differ map the PD's addresses (and MGCIRCLE.BIN's file id) to
    S3's. Slot 69 is relinked with that map, and every outside address it then uses must be one S3's
    slot 22 already uses (SystemExit otherwise)."""
    e3, ep = s3.read('EFFECT.BIN'), pd.read('EFFECT.BIN')
    sl = lambda e, k: e[k * EFFECT_SLOT:(k + 1) * EFFECT_SLOT]
    a, b, c = sl(e3, THANATOS[0]), sl(ep, THANATOS[0]), bytearray(sl(ep, THANATOS[1]))
    remap, other = {}, []
    for o in range(0, EFFECT_SLOT, 4):
        va, vb = struct.unpack_from('>I', a, o)[0], struct.unpack_from('>I', b, o)[0]
        if va == vb: continue
        if 0x06000000 <= vb < 0x06100000:
            if remap.setdefault(vb, va) != va: raise SystemExit(f'EFFECT.BIN slot 22: PD {vb:08X} maps to two S3 addresses')
        else: other.append(o)
    if other != list(OVERLAY_FILE_IDS):
        raise SystemExit(f'EFFECT.BIN slot 22: unexpected differences between the discs at {[hex(o) for o in other]}')
    n = 0
    for o in range(0, EFFECT_SLOT, 4):
        v = struct.unpack_from('>I', c, o)[0]
        if v in remap: struct.pack_into('>I', c, o, remap[v]); n += 1
    for o in OVERLAY_FILE_IDS:
        if c[o:o + 4] != b[o:o + 4]: raise SystemExit(f'EFFECT.BIN slot 69 +{o:X}: not the file id slot 22 has')
        c[o:o + 4] = a[o:o + 4]
    extra = outside(bytes(c)) - outside(a)
    if extra: raise SystemExit(f'EFFECT.BIN slot 69 uses addresses S3 slot 22 does not: {sorted(hex(x) for x in extra)}')
    base, k, runs = THANATOS[0] * EFFECT_SLOT, 0, 0
    while k < EFFECT_SLOT:                 # DFR records for the differing runs (gaps under 8 bytes merged)
        if c[k] == a[k]: k += 1; continue
        j = k
        while j < EFFECT_SLOT and (c[j] != a[j] or any(c[x] != a[x] for x in range(j, min(j + 8, EFFECT_SLOT)))): j += 1
        out.edit('EFFECT.BIN', base + k, bytes(c[k:j]), "Thanatos: the PD's animation (its slot 69, relinked to S3)")
        runs += 1; k = j
    out.rep.append(f'EFFECT.BIN: Thanatos slot 22 <- PD slot 69 ({n} address words relinked, {len(OVERLAY_FILE_IDS)} '
                   f'file ids; {runs} runs)')


# ---- the wizard's own patches, taken as they are where they work with SF3Sync unchanged -----------
WIZARD = r'P:\Projects\Modding - SF3 Project\Translator\SF3Translation\SF3PatchWizardV25.1\Patches'
# patch folder -> files: Edmund's redemption scene (S3 battle 12's before-turn handler: the ending's
# trigger and cleared flags, and a win once the masked monk boss is gone, so Edmund can survive). It
# uses battle 12's own flags (0xC49: the escape, set when the force carries the Mountain Map); the
# Stella condition the wizard names comes from S2's outcome flags (shared, docs/CAMPAIGN.md).
WIZARD_AS_IS = {'Edmund Redemption Scene': ['X1BTL312.BIN']}


def wizard_as_is(s3, wiz, out):
    for patch, files in WIZARD_AS_IS.items():
        for f in files:
            p = os.path.join(wiz, patch, 'GS-9203', f + '.DFR')
            if not os.path.exists(p):
                out.rep.append(f'{patch}: not found in {wiz} (skipped)'); continue
            for line in open(p, encoding='utf-8-sig'):
                r = line.split(';')[0].strip().split(',')
                if len(r) != 3 or not r[0]: continue
                o, old, new = int(r[0], 16), bytes.fromhex(r[1]), bytes.fromhex(r[2])
                if s3.read(f)[o:o + len(old)] != old: raise SystemExit(f'{patch} {f} +{o:X}: old bytes differ')
                out.edit(f, o, new, f'{patch} (wizard patch, as is)')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--s3', default=x5lib.DISCS['S3']); ap.add_argument('--pd', default=x5lib.DISCS['PD'])
    ap.add_argument('--wizard', default=WIZARD, help="the SF3Translation patch wizard's Patches folder")
    a = ap.parse_args()
    s3, pd = Disc(a.s3), Disc(a.pd)
    out = Out(s3)
    pd_portraits(s3, pd, out)
    pd_sprites(s3, pd, out)
    options_unlocked(s3, out)
    difficulty_order(s3, out)
    garosh_growth(s3, out)
    pd_jane(s3, pd, out)
    unpromoted_music(s3, out)
    rogan_sprite(s3, out)
    thanatos_pd(s3, pd, out)
    wizard_as_is(s3, a.wizard, out)
    out.write(a.out)
    print('\n'.join(out.rep))


if __name__ == '__main__':
    main()
