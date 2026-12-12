"""Rogan carried into Scenario 3 (OPT_ROGAN_JOINS, RG2 B, rgn6, 10 Dec 2026): X033 export 6 (x033_earlier_force) of a BUILT image, on the Python SH-2.

    python -I emu/rogan_carry_test.py "IMAGE (Track 1).bin" STATE [SAVE.bkr]

What is real: the image's own S3 X033.BIN (put over 0x06078000 of the state), and the event flags of a real Scenario 2 COMPLETE save (default
Work/saves/mednafen_SFORCE32_01.bkr): the flag bytes the carry copies (file +0x1AC: bytes 0-0x13 and 0x20-0x17F, x002_carry_over's F320 branch) are
written into the state's flags at 0x06030FA0, flag 0x161 set (the carry does), game state +0x102 = 3 (X1DREAM). What is SYNTHETIC: the state (the
S2 departure's real play state, any real state serves: the routine reads flags and writes record 41), the call itself (the scene's call, made by
hand) and cases 3 and 4 (the flag changed by hand). The cases:
  1 the save shows he was saved (flag 0x518) and has no Rogan (nibble 41 = flags 0xA4-0xA7 clear, 0xFBD clear): he is made: class 0x35, level 5, the
    weapon skills, the gear of data/rogan_joins.csv (the Bastard Sword), HP full, force nibble 2 (Medion's group), flag 0xFBD set;
  2 the same call again on that game = a save made with the mod (nibble set, carried as it is): x033_earlier_force leaves the record alone (every byte equal);
  5 x002_carry_over (export 32, the image's X002, the real save as the buffer, SYNTHETIC record and nibble) on a record held in his force: exactly the fields the
    carry changes for characters 0-39 change: current HP +0x82-0x83 = max HP (+0x10), byte +0x97 cleared, flag 0xE00 + 41 set if he was down; nibble 0: nothing;
  3 SYNTHETIC: flag 0x518 cleared (a save where he was NOT saved): no Rogan (record untouched, nibble 0, flag 0xFBD clear);
  4 SYNTHETIC: flag 0x161 cleared (a new Scenario 3 with no earlier game): no Rogan.
PASS / FAIL lines; exit 0 when all pass."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(REPO, 'tools')); sys.path.insert(0, os.path.join(REPO, 'tools', 'disc'))
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
from beetle import load
from iso import Iso
import save_unified as su

FLAGS, GSP, REC, ID = 0x06030FA0, 0x0602A054, 0x06033BE0 + 0xB0 * 41, 41
EXPORT6 = 0x06078048
bad = []


def check(ok, what):
    print(('PASS ' if ok else 'FAIL ') + what)
    if not ok: bad.append(what)


def flag(c, f): return (c.rb(FLAGS + (f >> 3)) >> (f & 7)) & 1


def setflag(c, f, v):
    b = c.rb(FLAGS + (f >> 3))
    c.wb(FLAGS + (f >> 3), (b | (1 << (f & 7))) if v else (b & ~(1 << (f & 7)) & 0xFF))


def nibble41(c): return (c.rb(FLAGS + 20) >> 4) & 15


def gs(c): return int.from_bytes(bytes(c.rb(GSP + i) for i in range(4)), 'big')


def main():
    img, state = sys.argv[1], sys.argv[2]
    savef = sys.argv[3] if len(sys.argv) > 3 else os.environ['SF3_WORK'] + '/saves/mednafen_SFORCE32_01.bkr'
    iso = Iso(img)
    mod = None
    for f in iso.walk():
        if f['name'].upper() == 'X033.BIN':
            mod = iso.read(f['lba'], f['size']); break
    check(mod is not None, 'the image holds X033.BIN')
    data = None
    for f in su.bram_files(open(savef, 'rb').read()):
        data = bytes(f['data']); break
    ver = int.from_bytes(data[8:12], 'big') & 0xFFF0
    print(f'save {os.path.basename(savef)}: version {ver:#x}, flag 0x518 {(data[0x1AC + (0x518 >> 3)] >> 0) & 1}, flag 0x160 {data[0x1AC + 0x2C] & 1}')

    def prepared(clear518=False, clear161=False):
        c, _ = load(state)
        c.max_steps = 30_000_000
        c.write_bytes(0x06078000, mod)
        fl = data[0x1AC:0x1AC + 0x180]
        c.write_bytes(FLAGS, fl[:0x14]); c.write_bytes(FLAGS + 0x20, fl[0x20:0x180])      # x002_carry_over's F320 copy
        c.wb(FLAGS + 20, c.rb(FLAGS + 20) & 0x0F)                                          # nibble 41 clear, character 40's kept
        setflag(c, 0xFBD, 0)
        setflag(c, 0x161, 0 if clear161 else 1)
        setflag(c, 0x162, 0)
        if clear518: setflag(c, 0x518, 0)
        g = gs(c); c.wb(g + 0x102, 3)
        c.write_bytes(REC + 16, bytes(0xB0 - 16))                                           # his record as a new S3 game / this state leaves it
        return c

    # case 1
    c = prepared()
    check(flag(c, 0x518) == 1, 'the real save shows the departure was reached (flag 0x518 set)')
    before = c.read_bytes(REC, 0xB0)
    c.call(EXPORT6)
    b = c.read_bytes(REC, 0xB0)
    st = struct.unpack_from('>H', b, 16)[0]
    print(f'case 1: class {b[0x78]:#x} level {b[19]} HP {st} MP {b[18]} atk {b[20]} def {b[21]} agi {b[22]} weapon {struct.unpack_from(">H", b, 44)[0]:#x} '
          f'items {[hex(struct.unpack_from(">H", b, o)[0]) for o in (48, 50, 52, 54)]} skills {[(b[98 + 4 * k], b[99 + 4 * k], struct.unpack_from(">H", b, 100 + 4 * k)[0]) for k in range(3)]} '
          f'specials {bytes(b[56:68]).hex()} nibble {nibble41(c)} flag 0xFBD {flag(c, 0xFBD)} HP now {struct.unpack_from(">H", b, 0x82)[0]}')
    check(b[0x78] == 0x35 and b[19] == 5, 'case 1: Rogan is a level-5 Commander (class 0x35)')
    check(struct.unpack_from('>H', b, 44)[0] == 6 and struct.unpack_from('>H', b, 48)[0] == 0x55, 'case 1: the Bastard Sword (0x0006) and a Healing Drop (0x0055)')
    check(tuple(b[98 + 4 * k] for k in range(3)) == (0x0B, 0x0D, 0x20), 'case 1: the weapon skills Sword, Blade, Mace')
    check(struct.unpack_from('>H', b, 0x82)[0] == st and b[0x84] == b[18], 'case 1: HP and MP full')
    check(nibble41(c) in (2, 10), 'case 1: in Medion\'s force (group 2; +8 only if in the reserve)')
    check(flag(c, 0xFBD) == 1, 'case 1: the joined flag 0xFBD is set')
    # case 2
    c.ww(REC + 0x82, 1); c.wb(REC + 0x84, 0)
    keep = bytes(c.read_bytes(REC, 0xB0))
    c.call(EXPORT6)
    b2 = c.read_bytes(REC, 0xB0)
    check(bytes(b2) == keep and nibble41(c) in (2, 10), 'case 2: x033_earlier_force keeps a record already in his force (all 176 bytes equal), still in force 2; the carry own treatment is case 5')
    # case 5: x002_carry_over (X002 export 32, the game's carry) for a record held in his force (RG2 B: the same per-member treatment as characters 0-39)
    x2 = None
    for f in iso.walk():
        if f['name'].upper() == 'X002.BIN':
            x2 = iso.read(f['lba'], f['size']); break
    check(x2 is not None, 'the image holds X002.BIN')
    for held in (True, False):
        c = prepared()
        c.write_bytes(0x0602A000, x2)                                                    # the image's X002 (SYNTHETIC: over the state's)
        buf = int.from_bytes(bytes(c.rb(0x06097C54 + i) for i in range(4)), 'big')
        c.write_bytes(buf, data)                                                         # the real save, as x032_load leaves it
        c.write_bytes(REC + 16, bytes(range(1, 0xB0 - 16 + 1)))                          # a record with distinct bytes
        c.ww(REC + 0x10, 90); c.ww(REC + 0x82, 0 if held else 0)                         # max HP 90, current HP 0 (down)
        c.wb(REC + 0x97, 5)
        c.wb(FLAGS + 20, (c.rb(FLAGS + 20) & 0x0F) | ((2 << 4) if held else 0))
        setflag(c, 0xE29, 0)
        pre = bytes(c.read_bytes(REC, 0xB0))
        r = c.call(0x0602A180, buf)
        post = bytes(c.read_bytes(REC, 0xB0))
        dif = [i for i in range(0xB0) if pre[i] != post[i]]
        if held:
            check(dif == [0x83, 0x97] and struct.unpack_from('>H', post, 0x82)[0] == 90 and post[0x97] == 0 and flag(c, 0xE29) == 1,
                  f'case 5: x002_carry_over on a record held in his force changes exactly the current HP (+0x82-0x83: 0 to the max HP 90, so only its low byte 0x83), +0x97 (cleared) and sets flag 0xE29 (down mark); differing bytes {[hex(i) for i in dif]}')
        else:
            check(not dif and flag(c, 0xE29) == 0, 'case 5: not in a force (nibble 0): x002_carry_over leaves record 41 and flag 0xE29 alone')
    # case 3
    c = prepared(clear518=True)
    c.call(EXPORT6)
    check(bytes(c.read_bytes(REC + 16, 0xB0 - 16)) == bytes(0xB0 - 16) and nibble41(c) == 0 and flag(c, 0xFBD) == 0,
          'case 3 (SYNTHETIC flag): not saved, no Rogan: record untouched, nibble 0, flag 0xFBD clear')
    # case 4
    c = prepared(clear161=True)
    c.call(EXPORT6)
    check(nibble41(c) == 0 and flag(c, 0xFBD) == 0 and bytes(c.read_bytes(REC + 16, 0xB0 - 16)) == bytes(0xB0 - 16),
          'case 4 (SYNTHETIC flag): no earlier game, no Rogan')
    print(('FAIL: ' + '; '.join(bad)) if bad else 'PASS rogan_carry_test: all cases')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
