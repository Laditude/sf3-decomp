"""Scenario 3 importing a Scenario 1 save (US1 A, 3 Dec 2026; decomp/s3/x002.c x002_carry_over's F310 branch under OPT_SAVE_UNIFIED), in
real play on an all-in-one image built with the unified save (build.py definitive --enable unified-save): power-on, the title, Gabriel's
room, Begin, the Campaign select (Scenario 3), the earlier-game prompt Yes, the file picked in X032's list, the import's lines, the
room left. Then the logic in RAM against the S1 file's own bytes and the rule:

    python -I emu/us13_import_play.py IMAGE.cue OUT --file real|synth [--frames 14000]

  real    the user's real Scenario 1 COMPLETE save (Work/saves/mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr, SFORCE31_01, word 0xF310),
          byte for byte in the internal memory. Its flags 0x406 and 0x46F are both set (they stay set: S3's assumed value).
  synth   SYNTHETIC: the same file with flags 0x406 and 0x46F CLEARED (sum corrected), to see the rule act: the real file cannot (both
          set). Labelled in the report. Everything else of the file is the user's.

Checked: (1) every flag of 0x380-0x7FF, but 0x406, 0x46F, the scratch 0x600-0x6FF (X1DREAM's carry table writes the gold flags there) and the
carry table's item-count fields (S3's own walk after the copy: they hold the walk's counts, as on the original disc),
equals the file's; (2) 0x406 and 0x46F are set in RAM (the rule); (3) the flags in the shared range written by S2 only (0x3B2) equal the file's
(clear: the assumed value); (4) the force nibbles and records of characters 0-19 but 7 (X002 puts 7 in force 3), the names and the heal's
bytes (+0x82, +0x97) equal the file's; (5) flag 0x160 set (the import), the S1 guesses of X033 export 6 NOT applied (0x412 etc. keep the file's value).
Writes OUT/report.txt and screenshots; exit 0 when every check passes."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import config_page_play as C
import one_room_play as R
import save_unified as U
import save_stages_play as P

FLAGS, CHARS, GS = 0x06030FA0, 0x06033BE0, 0x06030C50
SHARED = (0x406, 0x46F)
SCRATCH = range(0x600, 0x700)
SRC = os.path.join(C.WORK, 'saves', 'mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr')


def bit(b, f): return (b[f >> 3] >> (f & 7)) & 1


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--file', required=True, choices=('real', 'synth'))
    ap.add_argument('--frames', type=int, default=14000)
    a = ap.parse_args()
    a.cue, a.out = os.path.abspath(a.cue), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    C.OUT = a.out; C.checks[:] = []; C.lines[:] = []
    f = [x for x in U.bram_files(open(SRC, 'rb').read()) if x['name'] == 'SFORCE31_01'][0]
    d = bytearray(f['data'])
    assert struct.unpack_from('>I', d, 8)[0] & 0xFFF0 == 0xF310 and len(d) == 12904
    if a.file == 'synth':
        for fl in SHARED:
            d[0x1AC + (fl >> 3)] &= ~(1 << (fl & 7)) & 0xFF
        struct.pack_into('>I', d, 4, sum(d[8:]))
        raw = P.bram_image([(f['name'].encode(), f['comment'], f['date'], bytes(d))])
        C.say('SYNTHETIC: the user\'s S1 COMPLETE file with flags 0x406 and 0x46F cleared (sum corrected), everything else the file\'s')
    else:
        raw = open(SRC, 'rb').read()
        C.say(f'the user\'s real S1 COMPLETE save, byte for byte: SFORCE31_01, {len(d)} bytes, word {struct.unpack_from(">I", d, 8)[0]:#x}')
    fl_f = bytes(d[0x1AC:0x1AC + 0x200])
    C.say(f'the file: 0x406 {bit(fl_f, 0x406)}, 0x46F {bit(fl_f, 0x46F)}, 0x160 {bit(fl_f, 0x160)}, 0x3B2 {bit(fl_f, 0x3B2)}')
    p = R.Play(a, 'us13', raw=raw)
    if p.boot_to_room() is None: return fin(a, C.check(False, 'the room'))
    R.to_menu(p)
    if R.begin_to_list(p) is None: return fin(a, C.check(False, 'Begin opens the Campaign select'))
    p.run(170)
    p.tap('DOWN', 12); p.tap('DOWN', 12); p.run(10); p.r.shot('list_s3'); p.tap('B', 4)
    for t in range(a.frames):
        p.step(('B',) if t % 40 in range(20, 24) else ())
        if 0x9B2 in p.ids_seen() and t > 100 and not p.in_room(): break
    p.run(120); p.r.shot('after')
    ids = sorted({m for m in p.ids_seen() if m not in R.WAKE})
    C.check(0x96D in ids and all(m in ids for m in range(0x9AA, 0x9B3)), f'the import ran: the earlier-game prompt 0x96D and the import lines 0x9AA-0x9B2 shown ({[hex(m) for m in ids][:6]}...)')
    w = p.where()
    C.check(not p.in_room(), f'the room left for scene {w[1]:#x}.{w[2]} table {w[0]:08X}')
    h = p.h
    fl = h.read(FLAGS, 0x200)
    C.check(bit(fl, 0x160) == 1, 'flag 0x160 (an S1 game imported) set')
    for sh in SHARED:
        C.check(bit(fl, sh) == 1, f'shared flag {sh:#x}: RAM {bit(fl, sh)} (the file {bit(fl_f, sh)}; the rule: S3\'s assumed Scenario 2 value, set)')
    # S3's own import walk (X1DREAM 0x06060584 kind 1, after the copy): each carried item's count (the file's depot +0x3AC and deals
    # +0x4AC, a byte per item id) at most the row's limit into the flag field the carry table {item, flag bit, limit} names (4 bits under
    # 16, else 8; 0x06061D94 + 0x26: S3's X1DREAM.BIN, loaded at 0x0605E000, read from Work as the disc has it; at this check the scene
    # is no longer in RAM). The original disc does the same (4 Dec 2026, emu/us13_orig_import.py on the Japanese S3 disc with this file:
    # its 19 flags = this walk reading byte k - 1; our image's 20 = the walk reading byte k: FIX_CARRY_ITEM_SHIFT, in the image's
    # switches). Those fields take the walk's values, not the file's
    import json, glob
    man = glob.glob(os.path.join(os.path.dirname(a.cue), '*.sf3sync.json'))
    fix = bool(man) and 'FIX_CARRY_ITEM_SHIFT' in json.load(open(man[0], encoding='utf-8')).get('switches', [])
    x1 = open(os.path.join(C.WORK, 'S3', 'X1', 'X1DREAM.BIN'), 'rb').read()
    tab = x1[0x06061D94 + 0x26 - 0x0605E000:][:6 * 256]
    walk, fields, nrow = {}, set(), 0
    for i in range(256):
        it, fb, lim = struct.unpack_from('>hhh', tab, 6 * i)
        if it == -1: break
        nrow += 1; k = it if fix else it - 1
        use = min(d[0x3AC + k] + d[0x4AC + k], lim) if 0 <= k < 256 else 0
        for j in range(4 if lim < 16 else 8):
            walk[fb + j] = (use >> j) & 1; fields.add(fb + j)
    C.say(f'the carry walk ({"FIX_CARRY_ITEM_SHIFT: byte k" if fix else "the original: byte k - 1"}; {nrow} table rows): sets '
          + ' '.join(hex(x) for x in sorted(x for x, v in walk.items() if v and 0x380 <= x < 0x800)))
    bw = [hex(x) for x in sorted(fields) if 0x380 <= x < 0x800 and x not in SCRATCH and bit(fl, x) != walk[x]]
    C.check(fields and not bw, f'the carry table\'s flag fields hold the walk\'s counts: differ {bw}')
    bad = [x for x in range(0x380, 0x800) if x not in SHARED and x not in SCRATCH and x not in fields and bit(fl, x) != bit(fl_f, x)]
    C.say('other flags of 0x380-0x7FF (0x600-0x6FF aside) not the file\'s (file > RAM): ' + ' '.join(f'{x:#x}:{bit(fl_f, x)}>{bit(fl, x)}' for x in bad))
    json.dump({hex(x): [bit(fl_f, x), bit(fl, x)] for x in range(0x380, 0x800) if x not in SCRATCH and bit(fl, x) != bit(fl_f, x)},
              open(os.path.join(a.out, 'flags.json'), 'w', encoding='utf-8'), indent=1)
    C.check(not bad, f'every other flag of 0x380-0x7FF (scratch 0x600-0x6FF and the carry fields aside) equals the file\'s: {len(bad)} differ {[hex(x) for x in bad[:12]]}')
    C.check(bit(fl, 0x3B2) == bit(fl_f, 0x3B2) == 0, 'S2\'s own won flag 0x3B2 (written by S2 only): the file\'s, clear')
    guesses = [0x412, 0x420, 0x421, 0x422, 0x423, 0x424, 0x425, 0x426, 0x427, 0x42A, 0x45E, 0x463, 0x46D, 0x489, 0x518, 0x52D, 0x405]
    bg = [hex(x) for x in guesses if bit(fl, x) != bit(fl_f, x)]
    C.check(not bg, f'X033 export 6\'s S1 guesses not applied (they keep the file\'s values): differ {bg}')
    nb = [c for c in range(20) if c != 7 and (fl[c >> 1] >> (4 * (c & 1))) & 15 != (fl_f[c >> 1] >> (4 * (c & 1))) & 15]
    C.check(not nb, f'the force nibbles of characters 0-19 but 7 equal the file\'s: differ {nb}')
    C.say(f'force of 7 in RAM {(fl[3] >> 4) & 15} (X002 puts 7, 31, 32 in force 3); the file\'s {(fl_f[3] >> 4) & 15}')
    badc = {}
    for c in range(20):
        if c == 7: continue
        got = h.read(CHARS + 0xB0 * c, 0xB0)
        want = bytes(d[0x23F8 + 0xB0 * c:0x23F8 + 0xB0 * (c + 1)])
        dif = [o for o in range(0xB0) if got[o] != want[o] and not (o < 14 and c in (0, 0x14)) and o not in (0x82, 0x83, 0x97)]
        if dif: badc[c] = dif
    C.check(not badc, f'records 0-19 but 7 equal the file\'s (names of 0 and 20, +0x82/+0x83 and +0x97 aside: the heal): differ {({c: [hex(o) for o in v[:8]] for c, v in badc.items()})}')
    return fin(a, all(C.checks))


def fin(a, ok):
    C.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(C.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
