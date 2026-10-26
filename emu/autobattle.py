"""Autobattle on the tracing core: a battle state played with both sides AI-controlled and chosen spell loadouts,
traced like emu/sf3trace.py (calls and coverage per module).

    python -I emu/autobattle.py OUT.json CUE STATE... --scenario s3 [--cart "Extended RAM (4MB)"] [--frames 20000]
                                [--spells "2:4,6:4,17:4;3:4,28:3,13:2;..."] [--hp-scale 4] [--jobs N]
                                [--specials "25,81,27;86,23,43;..."] [--special-rate 100] [--levelup]
                                [--effect-remap 1,8,9,18 [--remap-period 400]] [--statuses 40]

--specials: sets of three special ids (SPECIALS.md); each character on the field gets one set in all four weapon
slots (+0x38..+0x43) and weapon level 3 in its claimed weapon entries (+0x62 + 4i: {type, level, exp}), so all
three are available. --special-rate P: X013's trigger table (0x060871DC attack, 0x060871E4 counter, 8 bytes each,
SPECIALS.md table C) set to P while X013 is loaded. --levelup: EXP (+0x95) set to 99 every 30 frames, so the next
EXP gain levels the character up during combat (X031). --monster-spells SETS: like --spells, for monsters on the
field that already have a spell (their AI casts), with full MP: status, support and monster-only spells, which
the player side's AI never casts. --effect-remap SLOTS: every spell's and special's animation is the next EFFECT.BIN
slot of the list, changed every --remap-period frames (starting at a different one per state): the unified build's
spell slot table on the cartridge (cart/spells.c SPELL_FX, 0x0258C400, 256 x s16) and X014's special-type table
(0x0609B164, 37 x s16, written only while X014 is loaded; the cartridge isn't in the core's memory map, so its
table is patched into a saved state that is loaded again at once), so the casts the AI does make run animation code it never
picks (monster-only breaths, the player-side status spells' shared slot, item animations). Coverage only: the
animation shown doesn't match the spell. --statuses P: every 300 frames each unit on the field, either side, gets a
random status with P % chance (record +0x9E sleep, +0x9F confusion, +0xA0, +0xA1 silence, +0xA2 paralysis, +0xA3
poison, +0xA4, +0xA8, +0xA9: 1-3 turns; +0xA6 bit 0), so status ticks, cures, AI choices and the HUD's status icons
run (the owner: edit the saves to inflict statuses).

Every 30 frames each character on the battlefield (record 0x06033BE0 + 0xB0 * id, +0x99 set, side +0x97 = 0)
gets the AI flag (+0x96, as S3's side-0 guests), full MP (+0x84 = +0x12) and, once, the next spell set from
--spells (three {id, level} pairs at +0x24; sets cycle over the units in id order, shifted per state so many
states cover different sets). Monsters' current and max HP are multiplied by --hp-scale once (cap 999), so
battles last long enough for many casts. Confirm is tapped every 20 frames for dialogue. The output adds
'casts': the EFFECT.BIN sections and X3 overlays that ran (spell and special animations).
"""
import sys, os, re, glob, json, struct, multiprocessing as mp
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import sf3trace as T
import state_patch
from libretro_host import PAD

CHARS, CHAR_REC = 0x06033BE0, 0xB0
MONS = 0x0602BAA0 + 0xB0 * 0x80                # monster 0x80's record; 0x80..0xBB
G = {}


def loadouts(spec):
    sets = []
    for s in filter(None, spec.split(';')):
        pairs = [tuple(int(x, 0) for x in p.split(':')) for p in s.split(',') if p]
        sets.append((pairs + [(0, 0)] * 3)[:3])
    return sets


TRIGGER, TRIGGER_LEN = 0x060871DC, 16
SPELL_FX, X014_TYPES = 0x0258C400, 0x0609B164
STATUS = [0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA6, 0xA8, 0xA9]


class Auto(T.Tracer):
    def run_auto(self, blob, frames, sets, shift, hp_scale, specials=(), rate=0, levelup=False, msets=(), remap=(),
                 period=400, statuses=0):
        L, h = self.L, self.h
        h.load_state(blob)
        L.retro_sf3trace_reset(); L.retro_sf3trace_set(3)
        res = self.resident(); given = {}; spec_given = {}; mgiven = {}
        for i in range(0x3C):                                  # monsters: longer battles, casters' loadouts
            r = MONS + 0xB0 * i
            if not (h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] != 0): continue
            if hp_scale > 1:
                mx = min(999, h.r16(r + 0x10) * hp_scale)
                h.write(r + 0x10, struct.pack('>H', mx)); h.write(r + 0x82, struct.pack('>H', mx))
            if msets and any(h.read(r + 0x24, 6)[0::2]):
                s = msets[(shift + len(mgiven)) % len(msets)]; mgiven[0x80 + i] = s
                h.write(r + 0x24, bytes(b for p in s for b in p))
        cur = None; rnd = __import__('random').Random(shift)
        for f in range(frames):
            if statuses and f % 300 == 150:
                for r in [CHARS + CHAR_REC * c for c in range(60)] + [MONS + 0xB0 * i for i in range(0x3C)]:
                    if not (h.read(r + 0x99, 1)[0] and h.r16(r + 0x82)) or rnd.randrange(100) >= statuses: continue
                    o = rnd.choice(STATUS)
                    h.write(r + o, bytes([h.read(r + o, 1)[0] | 1 if o == 0xA6 else rnd.randint(1, 3)]))
            h.buttons = {PAD['B']} if f % 20 in range(10, 13) else set()
            if remap:
                slot = remap[(f // period + shift) % len(remap)]
                w = struct.pack('>h', slot)
                if slot != cur:
                    cur = slot
                    h.load_state(state_patch.patch(h.state_bytes(), [(SPELL_FX, w * 256)]))
                if f % 30 == 0 and 'X014.BIN' in res: h.write(X014_TYPES, w * 37)
            if f % 30 == 0:
                k = 0
                for cid in range(60):
                    r = CHARS + CHAR_REC * cid
                    if not (h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82)): continue
                    if cid not in given and sets:
                        s = sets[(shift + len(given)) % len(sets)]; given[cid] = s
                        h.write(r + 0x24, bytes(b for p in s for b in p))
                    if cid not in spec_given and specials:
                        s = specials[(shift + len(spec_given)) % len(specials)]; spec_given[cid] = s
                        h.write(r + 0x38, bytes(s) * 4)
                        for i in range(4):
                            if h.read(r + 0x62 + 4 * i, 1)[0]: h.write(r + 0x63 + 4 * i, b'\x03')
                    if levelup: h.write(r + 0x95, bytes([99]))
                    h.write(r + 0x96, b'\x01')
                    h.write(r + 0x84, h.read(r + 0x12, 1))
                    k += 1
                for m in mgiven:                               # casters keep their MP
                    r = MONS + 0xB0 * (m - 0x80)
                    h.write(r + 0x84, bytes([max(h.read(r + 0x12, 1)[0], 60)]))
            h.run(1)
            now = self.resident()
            if now != res: self.flush(res); res = now
            if rate and 'X013.BIN' in now and h.read(TRIGGER, 1)[0] != rate:
                h.write(TRIGGER, bytes([rate]) * TRIGGER_LEN)
        self.flush(res); L.retro_sf3trace_set(0)
        return dict(spells={f'{c:#x}': [list(p) for p in s] for c, s in given.items()},
                    specials={f'{c:#x}': list(s) for c, s in spec_given.items()},
                    monster_spells={f'{c:#x}': [list(p) for p in s] for c, s in mgiven.items()})


def init(cue, image, scen, cart, spec, hp_scale, frames, specials, rate, levelup, mspec, remap, period, statuses):
    G['t'] = Auto(cue, T.modules(image, scen), cart)
    G['sets'], G['hp'], G['frames'] = loadouts(spec), hp_scale, frames
    G['specials'] = [[int(x, 0) for x in s.split(',')][:3] for s in filter(None, specials.split(';'))]
    G['rate'], G['levelup'], G['msets'] = rate, levelup, loadouts(mspec)
    G['remap'], G['period'], G['statuses'] = [int(x, 0) for x in remap.split(',') if x], period, statuses


def work(args):
    path, k = args
    t = G['t']; t.out = {}
    try:
        given = t.run_auto(T.blob_of(path), G['frames'], G['sets'], 3 * k, G['hp'], G['specials'], G['rate'],
                           G['levelup'], G['msets'], G['remap'], G['period'], G['statuses'])
    except Exception as ex:
        return path, None, None, f'{type(ex).__name__}: {ex}'
    mods = {n: dict(base=m['base'], size=m['size'], entries=m['entries'],
                    edges=[[k_[0], k_[1], k_[2], k_[3], c] for k_, c in m['edges'].items()],
                    cov=sorted(m['cov'])) for n, m in t.out.items()}
    return path, mods, given, None


def main():
    argv, opt = [], {'--scenario': 's3', '--frames': '20000', '--jobs': str(max(1, (os.cpu_count() or 2) - 2)),
                     '--cart': 'Extended RAM (4MB)', '--spells': '', '--hp-scale': '4', '--specials': '',
                     '--special-rate': '0', '--monster-spells': '', '--effect-remap': '', '--remap-period': '400',
                     '--statuses': '0'}
    levelup = '--levelup' in sys.argv
    it = iter(a for a in sys.argv[1:] if a != '--levelup')
    for a in it:
        if a in opt: opt[a] = next(it)
        else: argv.append(a)
    out, cue, pats = argv[0], argv[1], argv[2:]
    image = next(os.path.join(os.path.dirname(cue), l.split('"')[1]) for l in open(cue, encoding='latin1')
                 if l.strip().upper().startswith('FILE'))
    paths = sorted({f for p in pats for f in (glob.glob(glob.escape(p[:-1]) + '*') if p.endswith('*') else [p])
                    if re.search(r'\.state\d*$', f) and os.path.isfile(f)})
    acc, states, casts, errors = {}, [], {}, []
    with mp.Pool(int(opt['--jobs']), initializer=init,
                 initargs=(cue, image, opt['--scenario'], opt['--cart'], opt['--spells'], int(opt['--hp-scale']),
                           int(opt['--frames']), opt['--specials'], int(opt['--special-rate']), levelup,
                           opt['--monster-spells'], opt['--effect-remap'], int(opt['--remap-period']),
                           int(opt['--statuses']))) as pool:
        for path, mods, given, err in pool.imap_unordered(work, [(p, k) for k, p in enumerate(paths)]):
            name = os.path.basename(path)
            if err: errors.append([name, err]); print('error', name, err, flush=True); continue
            T.merge_into(acc, mods); states.append(name)
            casts[name] = dict(given, effects=sorted(n for n in mods if '#' in n or n.startswith('X3')))
            print(name, 'effects', casts[name]['effects'], flush=True)
    T.write(out, acc, states)
    R = json.load(open(out, encoding='utf-8')); R['casts'] = casts; R['errors'] = errors
    json.dump(R, open(out, 'w', encoding='utf-8', newline='\n'), separators=(',', ':'))
    print(f'done: {len(states)} states, {len(errors)} errors -> {out}')


if __name__ == '__main__':
    main()
