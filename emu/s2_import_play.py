"""O15: the S2 Standalone's Begin on the user's real, completed S1 save (the original SFORCE31_01 of Work/saves/mednafen_
InternalBackupRAM - Sc1 COMPLETE.bkr, put in the internal backup RAM as it is), after the P4 fix (bank_new_game does not run
X033 again in a Standalone). Boot: the title input of emu/save_stages_play.py (confirm / Start), the file menu's Begin, the
carry-over question, the S1 file, the import, the names, until the first S2 field takes a scene request. Then the records of
characters 0-19 (0x06033BE0 + 0xB0 k) are compared with the save's (+0x23F8 + 0xB0 k): the import (X002 0x0602B28C) copies
them, S2's X1DREAM changes the items (carry table) and Julian (7) is S2's; characters 20-39 are S2's start rows.

    python -I emu/s2_import_play.py IMAGE.cue OUT [--frames 40000]"""
import os, sys, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from paths import WORK
import save_unified as U

REC0, REC = 0x06033BE0, 0xB0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=40000)
    ap.add_argument('--save', default='mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr')
    ap.add_argument('--sg', action='store_true', help='SF3GLOBAL (SYNTHETIC, the options of emu/save_stages_play.py: options 3, 0, 17, 11, 5 ...) in the memory too: '
                    'the options at the first S2 field must be those of the file (stage i)')
    ap.add_argument('--unified', action='store_true', help='SYNTHETIC: the S1 save as SF3DEF1_01 in the unified layout instead of the original '
                    'file (as the S1 Standalone writes it): the save slot at the first S2 field must be SF3DEF1_01 (stage e), no character compare')
    ap.add_argument('--win', metavar='C,B,T', help='(PWC2, 11 Dec 2026) WC3 B check: the imported file\'s window colour +0xF5, brightness +0xF6 and transparency +0xF9 are '
                    'those of the file at the first S2 field (not the S2 start values of the build). With this option the S1 file\'s three bytes are SYNTHETIC values C,B,T '
                    '(the real save has the usual 12 / 8 ...); without it they are the real save\'s own')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, PAD, POKE_CORE
    import banks_s1test as T
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    raw = open(os.path.join(WORK, 'saves', a.save), 'rb').read()
    fs = U.bram_files(raw)
    orig = [f for f in fs if f['name'].startswith('SFORCE31')][0]
    d = orig['data']
    say(f'backup RAM: the user\'s real {a.save} as it is (files {[f["name"] for f in fs]}); SFORCE31 {orig["name"]}: {len(d)} bytes, '
        f'COMPLETE byte {d[12 + 0x10B]}')
    if a.win:
        import save_stages_play as P0
        wv = [int(x) for x in a.win.split(',')]
        d = bytearray(d)
        for o, v in zip((0xF5, 0xF6, 0xF9), wv): d[12 + o] = v
        d = bytes(d)
        say(f'SYNTHETIC: the S1 file\'s +0xF5 / +0xF6 / +0xF9 written {wv} (the real save: {[orig["data"][12 + o] for o in (0xF5, 0xF6, 0xF9)]})')
        raw = P0.bram_image([(orig['name'].encode(), orig['comment'], orig['date'], d)])
    if a.sg or a.unified:
        import save_stages_play as P
        files = [(orig['name'].encode(), orig['comment'], orig['date'], d)]
        if a.unified:
            u1, sc1, pl1 = P.s1_complete_unified()
            files = [(b'SF3DEF1_01', b'Synbios', 0x0113C60C, u1)]
            say(f'SYNTHETIC: SF3DEF1_01 (the S1 save in the unified layout, {len(u1)} bytes)')
        if a.sg: files.append((b'SF3GLOBAL', b'SF3GLOBAL', 0x0113C60D, P.sg_file())); say(f'SYNTHETIC: SF3GLOBAL (options {P.SG_VALS})')
        raw = P.bram_image(files)
    saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    open(os.path.join(saves, os.path.splitext(os.path.basename(a.image))[0] + '.bkr'), 'wb').write(raw)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=saves)
    h.load_game(a.image)
    def run(n, b=()):
        for _ in range(n): h.buttons = {PAD[x] for x in b}; h.run(1)
    base, last = None, None
    for f in range(a.frames):
        b = ('B',) if f % 20 in range(0, 3) else ()
        if f >= 900 and f % 120 in range(60, 63): b = ('START',)
        run(1, b)
        w = T.where(h)
        if w and w != last:
            last = w; say(f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}')
        if w and w[1] not in (0, 1, 2, 3, 4, 43) and f % 40 == 0 and f > 3000:
            cand = h.state_bytes()
            T.request(h, 54, 0); run(3)
            ok = T.taken(h)
            h.load_state(cand)
            if ok: base = f; break
    if base is None:
        say('NO field reached'); open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n'); return 1
    run(120)
    try: h.screenshot(os.path.join(a.out, 'field.png'))
    except Exception: pass
    word = h.r32(h.r32(0x0602A054))
    say(f'the first S2 field at frame {base}: version word {word:#x}')
    bad = 0
    g = h.r32(0x0602A054)
    if a.sg:
        import save_stages_play as P
        opts = [h.read(g + o, 1)[0] for o in P.OPT]
        fl = h.read(0x06030FA0 + 0x23, 2)
        ok = opts == P.SG_VALS and fl[0] & 0x30 == P.SG_DIFF and bool(fl[1] & 0x20)
        mine = [d[12 + o] for o in P.OPT]                 # the S1 save's own options (the import's settings carry, as in the original)
        carried = opts == mine
        say(f'options at the first S2 field {opts}; SF3GLOBAL {P.SG_VALS}, the own of the S1 save {mine}: ' +
            ('SF3GLOBAL' if ok else 'the import (X002 0x0602B28C copies the settings of the S1 file after the new game took SF3GLOBAL: OPEN_ISSUES O55)' if carried else 'NEITHER'))
        bad += not (ok or carried)
    win = [h.read(g + o, 1)[0] for o in (0xF5, 0xF6, 0xF9)]
    want = [d[12 + o] for o in (0xF5, 0xF6, 0xF9)]
    say(f'window colour / brightness / transparency (+0xF5 / +0xF6 / +0xF9) at the first S2 field {win}; the S1 file\'s own {want}: ' + ('KEPT (WC3 B)' if win == want else 'NOT the file\'s'))
    bad += win != want
    slot = h.read(0x0602D38C, 13)
    say(f'the save slot {slot[:11].split(bytes(1))[0]!r} device {slot[12]}')
    if a.unified:
        ok = slot[:10] == b'SF3DEF1_01'
        say('stage e (the import keeps the slot) ' + ('OK' if ok else 'DIFFERENT')); bad += not ok
    for k in range(0 if a.unified else 40):
        m = h.read(REC0 + REC * k, REC)
        s = d[U.ORIG_CHARS + REC * k:U.ORIG_CHARS + REC * (k + 1)] if k < 21 else None
        if k >= 20 or s is None:
            say(f'char {k}: S2\'s own (name {m[:12].split(bytes(1))[0]!r}, {m[0x13]} class {m[0x78]})') if k in (20, 21) else None
            continue
        diff = [o for o in range(REC) if m[o] != s[o]]
        same = not diff
        say(f'char {k:2d} {m[:14].split(bytes(1))[0].decode("latin1"):12s} level {m[0x13]:3d} (save {s[0x13]:3d}) class {m[0x78]:3d} (save {s[0x78]:3d}) '
            f'differing bytes {len(diff)}: {" ".join("%02X:%02X>%02X" % (o, s[o], m[o]) for o in diff[:14])}')
        lvl_ok = m[0x13] == s[0x13] and m[0x78] == s[0x78]
        if not lvl_ok and k != 7: bad += 1
    say(f'RESULT: characters 0-19 with a level or class different from the S1 save (Julian 7 aside): {bad}: ' + ('PASS' if not bad else 'FAIL'))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    h.close()
    return 0 if not bad else 1


if __name__ == '__main__':
    sys.exit(main())
