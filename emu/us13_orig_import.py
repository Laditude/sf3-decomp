"""us13's reference (4 Dec 2026, run log 896): the ORIGINAL Scenario 3 disc (read only) importing the user's real Scenario 1 COMPLETE save
(Work/saves/mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr, SFORCE31_01), to tell S3's own scripts from a copy gap: after the import the
flags 0x380-0x7FF that differ from the file's, at each scene the game enters, and at scene 0x2B entry 4 (where emu/us13_import_play.py
compares our image) on arrival and later. Boot as emu/s2_import_play.py (confirm taps, Start on the title): the new game, the earlier-game
question Yes, the only file, the import.

    python -I emu/us13_orig_import.py DISC.cue OUT [--frames 30000] [--hold 1500]

Writes OUT/report.txt (and OUT/flags.json: the differing flags with their values at each point) and screenshots."""
import os, sys, json, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from paths import WORK
import save_unified as U
import banks_s1test as T

FLAGS = 0x06030FA0
SCRATCH = range(0x600, 0x700)


def bit(b, f): return (b[f >> 3] >> (f & 7)) & 1


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--ours', help='emu/us13_import_play.py OUT/flags.json of our image: compared with the models too')
    ap.add_argument('--hold', type=int, default=1500, help='frames kept at scene 0x2B.4 (dumps on arrival, +120, +600, at the end)')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, PAD, POKE_CORE
    lines, dumps = [], {}
    def say(t):
        lines.append(t); print(t, flush=True)
    raw = open(os.path.join(WORK, 'saves', 'mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr'), 'rb').read()
    f = [x for x in U.bram_files(raw) if x['name'] == 'SFORCE31_01'][0]
    fl_f = bytes(f['data'][0x1AC:0x1AC + 0x200])
    say(f'the ORIGINAL disc {os.path.basename(a.image)}; the user\'s real SFORCE31_01 ({len(f["data"])} bytes) in the internal memory as it is')
    saves = tempfile.mkdtemp(prefix='bram_', dir=a.out)
    open(os.path.join(saves, os.path.splitext(os.path.basename(a.image))[0] + '.bkr'), 'wb').write(raw)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=saves)
    h.load_game(a.image)
    def run(n, b=()):
        for _ in range(n): h.buttons = {PAD[x] for x in b}; h.run(1)
    def diff(tag):
        fl = h.read(FLAGS, 0x200)
        d = {hex(x): [bit(fl_f, x), bit(fl, x)] for x in range(0x380, 0x800) if x not in SCRATCH and bit(fl, x) != bit(fl_f, x)}
        dumps[tag] = d
        say(f'{tag}: 0x160 {bit(fl, 0x160)}; {len(d)} flags of 0x380-0x7FF (0x600-0x6FF aside) differ from the file (file > RAM): '
            + ' '.join(f'{k}:{v[0]}>{v[1]}' for k, v in d.items()))
        return d
    last, imported, at, n_pic, snap = None, False, None, 0, None
    for fr in range(a.frames):
        b = ('B',) if fr % 20 in range(0, 3) and at is None else ()
        if fr >= 900 and fr % 120 in range(60, 63) and at is None: b = ('START',)
        run(1, b)
        w = T.where(h)
        if not imported and bit(h.read(FLAGS, 0x200), 0x160):
            # the walk of X1DREAM 0x06060584 kind 1 has run (the carried record's item counts, the depot MEM32(0x0602A390) and the
            # deals MEM32(0x0602A39C), a byte per item id, cleared as it goes): its carry table {item, flag, limit} at 0x06061D94 + 0x26
            # (X1DREAM still loaded) and the counts from the file (+0x3AC depot, +0x4AC deals), to model which flags it sets with and
            # without FIX_CARRY_ITEM_SHIFT
            fd = f['data']
            snap = (fd[0x3AC:0x4AC], fd[0x4AC:0x5AC], h.read(0x06061D94 + 0x26, 6 * 256))
            imported = True; say(f'frame {fr}: flag 0x160 set (the import ran) at {w}; depot {h.r32(0x0602A390):#x} deals {h.r32(0x0602A39C):#x}'); diff(f'import f{fr}')
        if w and w != last:
            last = w
            say(f'frame {fr}: table {w[0]:08X} scene {w[1]:#x} entry {w[2]}')
            if imported: diff(f'scene {w[1]:#x}.{w[2]} f{fr}')
            try: h.screenshot(os.path.join(a.out, f'{n_pic:02d}_scene_{w[1]:02X}_{w[2]}.png')); n_pic += 1
            except Exception: pass
        if w and w[1] == 0x2B and w[2] == 4 and imported and at is None:
            at = fr
        if at is not None:
            k = fr - at
            if k in (120, 600):
                diff(f'0x2B.4 +{k}')
                try: h.screenshot(os.path.join(a.out, f'2B4_plus{k}.png'))
                except Exception: pass
            if k >= a.hold or (w and (w[1], w[2]) != (0x2B, 4)):
                diff(f'0x2B.4 end +{k} (now {w})'); break
    if at is None: say('scene 0x2B.4 not reached after an import' if imported else 'the import never ran (0x160 never set)')
    if snap:
        A, B, tab = snap
        rows = []
        for i in range(256):
            it, fl_, lim = struct.unpack_from('>hhh', tab, 6 * i)
            if it == -1: break
            rows.append((it, fl_, lim))
        def model(shift):
            """flag bits set by the walk: item k's count = depot + deals of byte k (fixed) or k - 1 (the original), at most the limit,
            into nibble `flag` (limit < 16, export 22) or flag byte `flag` (export 17)"""
            bits = set()
            for it, fl_, lim in rows:
                k = it - 1 if shift else it
                if not 0 <= k < 256: continue
                use = min(A[k] + B[k], lim)
                width, base = (4 if lim < 16 else 8), fl_      # the field starts at flag bit `flag` (0x4A0 for item 48)
                bits |= {base + j for j in range(width) if (use >> j) & 1}
            return bits
        got = {int(k, 16) for k, v in dumps.get('0x2B.4 +120', {}).items() if v[1] and not v[0]}
        for shift, nm in ((True, 'the original (byte k - 1)'), (False, 'FIX_CARRY_ITEM_SHIFT (byte k)')):
            m = {x for x in model(shift) if 0x380 <= x < 0x800 and x not in SCRATCH and not bit(fl_f, x)}
            say(f'model, {nm}: the walk sets {len(m)} flags clear in the file: {" ".join(hex(x) for x in sorted(m))}; '
                + ('EQUALS this disc\'s' if m == got else f'this disc\'s differ: {" ".join(hex(x) for x in sorted(m ^ got))}'))
            if a.ours:
                o = {int(k, 16) for k, v in json.load(open(a.ours, encoding='utf-8')).items() if v[1] and not v[0]}
                say(f'  vs our image ({a.ours}, {len(o)} flags): ' + ('EQUAL' if m == o else f'differ: {" ".join(hex(x) for x in sorted(m ^ o))}'))
        json.dump({'rows': rows, 'depot': list(A), 'deals': list(B)}, open(os.path.join(a.out, 'carry.json'), 'w', encoding='utf-8'))
    open(os.path.join(a.out, 'flags.json'), 'w', encoding='utf-8', newline='\n').write(json.dumps(dumps, indent=1))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    h.close()
    return 0 if at is not None else 1


if __name__ == '__main__':
    sys.exit(main())
