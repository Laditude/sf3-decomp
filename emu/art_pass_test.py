"""The art pass in play (26 Nov 2026, tools/decomp/art_pass.py; the all-in-one, or a Definitive Standalone S1 / S2 from
27 Nov, its scenario's files in the root): in battles of one bank requested from a field
of the image (a SYNTHETIC entry, as emu/combat_models_test.py: the force AI-led with 999 HP and attack 250), what the
game draws for the pass's models, status portraits and dialogue faces, and the names in the battle's text.

    python -I emu/art_pass_test.py IMAGE.cue BASE.state OUT_DIR --scenario S1|S2|S3 --battle 0x3A[,0x3F,...]
                                   [--frames 30000] [--cart none|4mb]

--battle: the bank's battle ids (the scene table's +4): S1's battle 1nn is nn (126 = 0x1A), S2's 2nn is 0x28 + nn (218 =
0x3A), S3's battle n is 0x50 + n (battle 5 = 0x55); --frames: the most each battle runs.

BASE.state: a field of the image in that scenario's bank (emu/own_start.py --scenario s1|s2|s3). Each battle is requested
from it in turn; a battle ends when its frames run out or every target it can show was seen. What the run looks for
(the bank's tables and files read from the image, nothing from the discs):
- names (art_pass.NAMES): the text bank in work RAM-L (the battle's X5 file at 0x00200000) gives message 0x648 + id the
  new name; checked once a battle has run 60 frames.
- models (art_pass.OWN_MODELS): each combat scene (X014's model load leaving 0) whose side shows a watched monster: its
  model id (X014 SIDE0 / SIDE1 +0x46) is the bank's own model the battle block (banks.h BankBattle at 0x0605C400) pairs it
  with; a state at +120 frames, whose VDP1 commands that draw an RGB texture are looked up in the decoded textures
  (tools/recolour/x8.py) of the bank's file of that model and of S3's file of the monster's S3 model.
- portraits (art_pass.F64M): the 8 KB of S3's FACE64M slot (the image root's FACE64M.DAT) or the old slot (the scenario
  disc's, when x5lib finds the disc) in work RAM (the portrait buffer before the copy to VDP1, x008_portrait /
  x017_unit_view); 8 frames later a state: where VDP1 VRAM holds the slot and the command that draws it. Every 300 frames
  a state's VDP1 VRAM is searched too (an asset decoded straight into VRAM).
- faces (art_pass.FACES): the decoded face pixels (its first 24 rows) of S3's KAO file the bank's face table now names
  (S3's face of the key; the table checked to name it), found the same way (the old face is not looked for: the static
  check, the face table, covers it).
OUT_DIR/result.txt: one line per check: SEEN (S3's or the kept look drawn), OLD (the replaced asset drawn: a failure) or
NOT REACHED; exit status 1 when a check failed (an OLD, a wrong name, a wrong model or texture), else 0."""
import os, sys, struct, argparse, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
for p in ('decomp', 'disc', 'text', 'data', 'recolour'): sys.path.insert(0, os.path.join(ROOT, 'tools', p))
import banks_s1test as T
import crash_handlers, lockstep
from pd_combat_test import vdp1_commands
from combat_models_test import battle_row, master_pc, X014_BASE, X014_STATE, SIDE0, SIDE1, REC
import art_pass, x5lib, lzss, x8, build_disc
from iso import Iso

BATTLE_ADDR = 0x0605C400                 # banks.h BankBattle (the bank's build of X007)
DIRS = {'S1': 'S1/', 'S2': 'S2/', 'S3': ''}


class Img:
    def __init__(self, cue):
        self.iso = Iso(build_disc.parse_cue(cue)[0]['file'])
        self.ents = list(self.iso.walk())
        self.by_name = {e['name']: e for e in self.ents}
        self.all = any(n.startswith('S1/') for n in self.by_name)    # (the all-in-one; else a Standalone: the root)

    def file(self, name):
        e = self.by_name[name]
        return self.iso.read(e['lba'], e['size'])

    def by_id(self, scen, i):
        pre = DIRS[scen] if self.all else ''
        e = next((e for e in self.ents if e['dirindex'] == i and (e['name'].startswith(pre) if pre else '/' not in e['name'])), None)
        return e and (e['name'], self.iso.read(e['lba'], e['size']))


def kao_face(d):
    """a KAO file's first face: (w, h, its 8-bit pixels)"""
    words, _ = lzss.decode(d, 0)
    w, h = words[0], words[1]
    px = struct.pack(f'>{len(words) - 273}H', *words[273:])
    return w, h, px[:w * h]


def textures(d):
    ents, words, _ = x8.textures(d)
    out = set()
    for w, h, off, size in ents:
        t = struct.pack(f'>{w * h}H', *words[off * 4:off * 4 + w * h]) if off * 4 + w * h <= len(words) else None
        if t: out.add(t)
    return out


def vram(state):
    import beetle
    return beetle.be16_words(beetle.sections(state)['VDP1']['VRAM'])


def drawn(state, needle):
    """(VRAM offset of NEEDLE or -1, [command indices whose source is that offset])"""
    v = vram(state)
    o = v.find(needle)
    if o < 0: return -1, []
    return o, [k for k, c in enumerate(vdp1_commands(state)) if not c[0] & 0x8000 and (c[0] & 0xF) <= 2 and c[4] * 8 == o]


def tex_hits(state, own, s3):
    """the RGB-textured commands of a state: (looked at, own's textures, S3's, both)"""
    v = vram(state); n = a = b = c = 0
    for ctl, link, pmod, colr, srca, size, xa, ya in vdp1_commands(state):
        if ctl & 0x8000 or (ctl & 0xF) > 2 or (pmod >> 3) & 7 != 5: continue
        w, h = (size >> 8) * 8, size & 0xFF
        t = bytes(v[srca * 8:srca * 8 + w * h * 2]); n += 1
        i, j = t in own, t in s3
        a += i and not j; b += j and not i; c += i and j
    return n, a, b, c


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue'); ap.add_argument('base'); ap.add_argument('out')
    ap.add_argument('--scenario', required=True, choices=('S1', 'S2', 'S3'))
    ap.add_argument('--battle', required=True); ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--cart', default='none', choices=sorted(T.CARTS))
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    log = open(os.path.join(a.out, 'run.txt'), 'w', encoding='utf-8', newline='\n')
    res = []

    def say(t):
        print(t, flush=True); log.write(t + '\n'); log.flush()

    def result(kind, what, verdict, detail):
        res.append((kind, what, verdict, detail)); say(f'{verdict}: {kind} {what}: {detail}')
    img, sc = Img(a.cue), a.scenario
    pre = DIRS[sc] if img.all else ''
    # the bank's files (its directory's records named by the bank's swaps are the images' names: _S1F64M.DAT, ...)
    targets = {}                                     # label -> (needle, old needle or None)
    if art_pass.F64M.get(sc):
        s3f = img.file('FACE64M.DAT')
        own = img.file(pre + ('_S1F64M.DAT' if sc == 'S1' else '_S2F64M.DAT'))
        try: disc = art_pass.disc_file(sc, 'FACE64M.DAT')
        except SystemExit: disc = None
        for slot, s3slot in sorted(art_pass.F64M[sc].items()):
            new = s3f[s3slot * 0x2000:(s3slot + 1) * 0x2000]
            if own[slot * 0x2000:(slot + 1) * 0x2000] != new: result('portrait', f'slot {slot}', 'FAIL', 'the image\'s file lacks S3\'s slot')
            old = disc[slot * 0x2000:(slot + 1) * 0x2000] if disc else None
            targets[f'portrait slot {slot} (S3 slot {s3slot})'] = (new, old if old != new else None)
    faces_ = {}
    if art_pass.FACES.get(sc):
        x22 = img.file(pre + ('_S1X022.BIN' if sc == 'S1' else '_S2X022.BIN'))
        tab = [struct.unpack_from('>III', x22, 0x060765B0 - 0x06070000 + 12 * k) for k in range(300)]
        from paths import WORK
        s3t, s3npc = art_pass.s3_faces(WORK)          # S3's face and NPC tables (the work folder's S3 modules, as the build)
        for key in art_pass.FACES[sc]:
            f3 = s3t[s3npc[key][0]]
            if tuple(f3) not in [tuple(t) for t in tab]:
                result('face', f'key {key:#x}', 'FAIL', f'the bank\'s face table names no S3 face {f3}')
            e = img.by_id('S3', f3[0])
            w, h, px = kao_face(e[1][f3[1]:])
            faces_[key] = e[0]
            targets[f'face key {key:#x} ({e[0]})'] = (px[:w * min(h, 24)], None)
    banks5 = [(e['name'], img.iso.read(e['lba'], e['size'])) for e in img.ents         # the image's text banks of the bank
              if (e['name'].startswith(pre) if pre else '/' not in e['name'])
              and e['name'][len(pre):].startswith(('X5', '_ST', '_2T')) and e['size'] <= 0x10000]
    h = T.host(a.cue, a.cart)
    base = open(a.base, 'rb').read()
    s3x14, seen_m = {}, set()                        # (seen_m: the kept looks a combat scene showed, any battle)
    for bt in [int(x, 0) for x in a.battle.split(',')]:
        h.load_state(base)
        row = battle_row(h, bt)
        if row is None: result('battle', f'{bt:#x}', 'FAIL', 'no row in the scene table'); continue
        T.request(h, row); h.buttons = set(); h.run(3)
        if not T.taken(h): result('battle', f'{bt:#x}', 'FAIL', f'the request for row {row} was not taken'); continue
        say(f'battle {bt} (row {row}) requested from {os.path.basename(a.base)}: SYNTHETIC entry')
        handlers = list(T.CRASH) + crash_handlers.handler_ranges(h.read)
        head = img.file('X014.BIN')[:16]
        in_c, idle, start, cur, pend, named, fault = False, 0, None, None, {}, False, None
        watch = set(art_pass.OWN_MODELS.get(sc, {}))
        for f in range(a.frames):
            h.buttons = lockstep.auto_buttons(h, f)
            if f % 30 == 0:
                for cid in range(60):
                    r = REC(cid)
                    if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                        h.write(r + 0x96, b'\x01')
                        h.write(r + 0x10, struct.pack('>H', 999)); h.write(r + 0x82, struct.pack('>H', 999))
                        h.write(r + 0x14, bytes([250])); h.write(r + 0x85, bytes([250]))
            h.run(1)
            if f == 60 and not named and art_pass.NAMES.get(sc):
                named = True
                ram5 = h.read(0x00200000, 0x10000)
                nm5 = next((n for n, d in banks5 if ram5[:len(d)] == d), None)   # the image's bank the battle loaded
                if nm5 is None: result('name', f'battle {bt}', 'FAIL', 'work RAM-L holds none of the image\'s text banks')
                else:
                    x = x5lib.X5(dict(banks5)[nm5], nm5)
                    for m, (old, new) in sorted(art_pass.NAMES[sc].items()):
                        have = x5lib.codes_to_text(x.strings[art_pass.MONSTER_NAMES + m])
                        result('name', f'{m:#x} in battle {bt}', 'SEEN' if have == new else 'FAIL',
                               f'the battle\'s text bank in work RAM-L is the image\'s {nm5}, byte for byte; its message '
                               f'{art_pass.MONSTER_NAMES + m:#x} is "{have}" (want "{new}")')
                h.save_state(os.path.join(a.out, f'b{bt}_names.state'))
            if f % 10 == 0 and targets:
                ram = h.read(0x06000000, 0x100000) + h.read(0x00200000, 0x100000)
                for lab, (new, old) in targets.items():
                    if lab in pend: continue
                    if new in ram: pend[lab] = (f + 8, 'new')
                    elif old and old in ram: pend[lab] = (f + 8, 'old')
            if f % 300 == 150 and any(lab not in pend for lab in targets):   # (an asset decoded straight into VRAM: a state)
                p = os.path.join(a.out, '_scan.state'); h.save_state(p); v = vram(p)
                for lab, (new, old) in targets.items():
                    if lab in pend: continue
                    if new in v: pend[lab] = (f + 1, 'new')
                    elif old and old in v: pend[lab] = (f + 1, 'old')
            for lab, (at, which) in list(pend.items()):
                if at != f: continue
                p = os.path.join(a.out, f'b{bt}_{lab.split(" (")[0].replace(" ", "_")}.state')
                h.save_state(p)
                new, old = targets.pop(lab)
                o, cmds = drawn(p, new if which == 'new' else old)
                if which == 'old': result(lab.split(' ')[0], lab, 'OLD', f'battle {bt} frame {f}: the replaced asset loaded ({os.path.basename(p)})')
                else: result(lab.split(' ')[0], lab, 'SEEN' if o >= 0 and cmds else 'RAM ONLY',
                             f'battle {bt} frame {f}: S3\'s loaded, VDP1 VRAM {o:#x}, drawn by commands {cmds[:4]} ({os.path.basename(p)})')
            x014 = h.read(X014_BASE, 16) == head
            st = h.r32(X014_STATE) if x014 else None
            c = st is not None and st != 0 and st < 0x01000000 and not st & 0xFFFF
            idle = 0 if c else idle + 1
            if in_c and not c and idle < 60: c = True
            if c and not in_c: start, cur = f, {}
            if c and cur is not None and f - start == 60 and watch:
                m0, m1 = h.r32(SIDE0), h.r32(SIDE1)
                units = [h.r16(m + 0x44) if m else 0xFFFF for m in (m0, m1)]
                models = [h.r16(m + 0x46) if m else 0xFFFF for m in (m0, m1)]
                ids = [h.read(REC(u) + 0x78, 1)[0] if 0x80 <= u < 0xBC else None for u in units]
                cur['w'] = [(s, ids[s], models[s]) for s in (0, 1) if ids[s] in watch]
            if cur and cur.get('w') and f - start == 120:
                p = os.path.join(a.out, f'b{bt}_combat{f}.state')
                h.save_state(p)
                first, cnt = h.r16(BATTLE_ADDR + 10), h.r16(BATTLE_ADDR + 12)
                files_at, pairs_at = h.r32(BATTLE_ADDR + 28), h.r32(BATTLE_ADDR + 24)
                for s, mid, model in cur['w']:
                    k = model - 0x2000
                    pairs = h.read(pairs_at, 512); want = next((pairs[j + 1] for j in range(0, 510, 2) if pairs[j] == mid), mid)
                    if not first <= k < first + cnt or k != want:
                        result('model', f'{mid:#x}', 'FAIL', f'battle {bt} frame {f}: model {model:#x}, the block pairs it with {want:#x} (own {first:#x}+{cnt})'); continue
                    fid = h.r16(files_at + 2 * (k - first))
                    name, d = img.by_id(sc, fid)
                    s3name = art_pass.OWN_MODELS[sc][mid][1]          # S3's file of the same number (S3's look)
                    if s3name not in s3x14: s3x14[s3name] = textures(img.file(s3name))
                    n, own, s3, both = tex_hits(p, textures(d), s3x14[s3name])
                    result('model', f'{mid:#x}', 'SEEN' if own and not s3 else 'FAIL',
                           f'battle {bt} frame {f} side {s}: model {model:#x} = {name} ({len(d)} bytes, sha1 '
                           f'{hashlib.sha1(d).hexdigest()[:12]}); VDP1: {n} RGB-textured commands, {own} with its textures, {s3} with '
                           f'S3\'s {s3name}\'s only, {both} with both ({os.path.basename(p)})')
                    watch.discard(mid); seen_m.add(mid)
                cur['w'] = None
            in_c = c
            if f % 600 == 599:
                pc = master_pc(h, os.path.join(a.out, '_pc.state'))
                if any(lo <= pc <= hi for lo, hi in handlers) or not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000):
                    fault = (f, pc); result('fault', f'battle {bt}', 'FAIL', f'frame {f} pc {pc:08X}'); break
            if named and not targets and not watch: break
        h.save_state(os.path.join(a.out, f'b{bt}_end.state')); h.screenshot(os.path.join(a.out, f'b{bt}_end.png'))
        say(f'battle {bt}: {f + 1} frames' + (f'; not reached: {", ".join(targets)}' if targets else ''))
    for lab in targets: result(lab.split(' ')[0], lab, 'NOT REACHED', 'no battle of the run loaded it')
    for mid in sorted(set(art_pass.OWN_MODELS.get(sc, {})) - seen_m):    # (26 Nov, art2: these were left unreported)
        result('model', f'{mid:#x}', 'NOT REACHED', 'no combat scene of the run showed it')
    bad = [r for r in res if r[2] in ('FAIL', 'OLD')]
    line = (f'{"FAIL" if bad else "PASS"} art pass {sc}, battles {a.battle} (SYNTHETIC entries): '
            + ', '.join(f'{k} {sum(1 for r in res if r[2] == k)}' for k in ('SEEN', 'RAM ONLY', 'NOT REACHED', 'OLD', 'FAIL')))
    say(line)
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write(
        line + '\n' + ''.join(f'{v}: {k} {w}: {d}\n' for k, w, v, d in res))
    h.close()
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
