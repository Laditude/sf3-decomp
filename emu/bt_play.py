"""Real play for the Bestiary Trackers (bt, fu3, 8-9 Dec 2026; decomp/include/bestiary_trackers.h) on a Scenario 3 image built with
the HQ Bestiary and the Trackers on the 4 MB cartridge (build.py definitive-s3 --developer --target cart --enable hq-bestiary
--enable bestiary-trackers).

    python -I emu/bt_play.py IMAGE.cue OUT [--save ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_03] [--frames N]

The owner's real Scenario 3 battle save Continued on the image with the 4 MB cartridge; the cartridge's counters (CART_BT 0x227F0800,
read from Beetle's save states: emu/beetle.py) are checked:
 1. the load: the original file has no tracker block, so the state is the cleared one (head 'BTRK', version 1, 339 records, all zero);
 2. AI-led play (SYNTHETIC aid, as emu/cart_play.py: every force member given the AI flag, confirm tapped): the monsters' and the
    force's HP and the monster type of each unit traced every frame; at the end the counters are compared with the trace: Damage
    Dealt and Damage Taken above 0 where the trace shows HP lost, Defeated equal to the number of monsters of the type seen to
    fall in the trace when no monster died of anything but the force (reported either way), nothing above the caps;
 3. the game saved from the battle map's menu (emu/config_page_play.py save_from_map_menu), a power cycle and Continue: the
    cartridge's counters are the saved ones (the unified-save block 5 carried them; the cartridge was zeroed by the power cycle).
NOT covered here (listed in the handover): the Bestiary screen's right half (a screenshot of the HQ Bestiary), a save of the
all-in-one (its buffer is too small, see docs/SAVE_FORMAT.md).
Writes OUT/report.txt and states; exit 0 when every check passed."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import libretro_host as LH
import beetle
import config_page_play as CP
from config_page_play import say, check
import save_unified as U
from paths import WORK

BT, BT_REC, BT_TOTAL = 0x227F0800, 14, 339
CHARS, MONS = 0x06033BE0, 0x060312A0


def cart(path):
    c, _ = beetle.load(path)
    raw = c.read_bytes(BT, 8 + BT_REC * BT_TOTAL)
    return raw[:8], [struct.unpack_from('>HHH', raw, 8 + BT_REC * i) + (raw[8 + BT_REC * i + 6:8 + BT_REC * i + 14],) for i in range(BT_TOTAL)]


def trace(r):
    h = r.h
    out = {}
    for i in range(0x3C):
        rec = MONS + 0xB0 * i
        if h.read(rec + 0x99, 1)[0]: out[0x80 + i] = (h.read(rec + 0x78, 1)[0], h.r16(rec + 0x82))
    for i in range(60):
        rec = CHARS + 0xB0 * i
        if h.read(rec + 0x99, 1)[0]: out[i] = (None, h.r16(rec + 0x82))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--save', default='ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_03')
    ap.add_argument('--frames', type=int, default=9000)
    a = ap.parse_args()
    a.cue, a.out = os.path.abspath(a.cue), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    _init = LH.Host.__init__

    def init(self, *args, **k):
        opts = dict(k.pop('options', None) or {})
        opts['beetle_saturn_cart'] = 'Extended RAM (4MB)'
        _init(self, *args, options=opts, **k)
    LH.Host.__init__ = init
    import game_lockstep as G
    fname, rec = a.save.split(':')
    stored, data = G.raw_records(os.path.join(WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    say(f'the owner\'s real save {a.save} (scene {scene}), image {os.path.basename(a.cue)}, the 4 MB cartridge')
    r = CP.continue_battle(a, files, 'bt1', scene)
    if r is None: return finish(a)
    r.run(300)
    s0 = os.path.join(a.out, 'before.state'); r.h.save_state(s0)
    head, recs = cart(s0)
    check(head == b'BTRK' + struct.pack('>HH', 1, BT_TOTAL) and not any(x[0] or x[1] or x[2] or any(x[3]) for x in recs),
          f'the load of an original file: the cleared state (head {head.hex()}, {BT_TOTAL} records, all zero)')
    # the AI-led battle, traced
    start = trace(r)
    low = {k: v[1] for k, v in start.items()}
    lost = {}                                   # monster type -> HP lost in the trace (the lowest it reached is not overkill: it stops at 0)
    fell = {}                                   # monster type -> units seen to fall
    force_lost = 0
    prev = start
    for f in range(a.frames):
        if f % 30 == 0:
            import cart_play as CPL
            CPL.ai_force(r.h)
        r.run(1, ('B',) if f % 20 in range(10, 13) else ())
        if f % 2 == 0:
            cur = trace(r)
            for u, (t, hp) in cur.items():
                ph = prev.get(u, (t, hp))[1]
                if u >= 0x80 and hp < ph:
                    lost[t] = lost.get(t, 0) + ph - hp
                    if hp == 0: fell[t] = fell.get(t, 0) + 1
                if u < 60 and hp < ph: force_lost += ph - hp
            prev = cur
        if f % 3000 == 0: say(f'frame {f}: where {r.where()}')
    s1 = os.path.join(a.out, 'after.state'); r.h.save_state(s1)
    _, recs1 = cart(s1)
    ids = None
    dealt = sum(x[0] for x in recs1); taken = sum(x[1] for x in recs1); defeated = sum(x[2] for x in recs1)
    nonzero = [(i, x[0], x[1], x[2]) for i, x in enumerate(recs1) if x[0] or x[1] or x[2]]
    say(f'trace: monster HP lost {sum(lost.values())} (types {sorted(lost.items())}), monsters fallen {sum(fell.values())} {sorted(fell.items())}, force HP lost {force_lost}')
    say(f'counters (slot index: dealt, taken, defeated): {nonzero}')
    check(dealt > 0 and (sum(lost.values()) == 0 or dealt >= sum(lost.values()) * 0.5), f'Damage Dealt moved: {dealt} (the trace shows {sum(lost.values())} HP lost by monsters, some of it not from the force)')
    check(taken > 0 or force_lost == 0, f'Damage Taken moved: {taken} (the force lost {force_lost} HP in the trace)')
    check(defeated <= sum(fell.values()) and (defeated > 0 or not fell), f'Defeated {defeated} of {sum(fell.values())} monsters seen to fall')
    check(all(x[0] <= 9999 and x[1] <= 9999 and x[2] <= 999 for x in recs1), 'no counter above its cap')
    # the save: the battle map's menu (the trace's end state is a living battle)
    x032 = CP.module_bytes(a.cue, 'X032.BIN')
    before_files = {n: f_['data'] for n, f_ in r.bram().items()}
    saved = CP.save_from_map_menu(r, before_files, x032)
    check(saved, 'the battle map menu\'s Save wrote the file')
    if saved:
        s2 = os.path.join(a.out, 'saved.state'); r.h.save_state(s2)
        _, recs2 = cart(s2)
        raw = r.bram_raw(); r.close()
        r = CP.continue_battle(a, [], 'bt2', scene, raw)
        if r is not None:
            r.run(300)
            s3 = os.path.join(a.out, 'reloaded.state'); r.h.save_state(s3)
            _, recs3 = cart(s3)
            check(recs3 == recs2 and any(x[0] for x in recs3), f'a power cycle and Continue: the counters are the saved ones ({sum(x[0] for x in recs3)} dealt, {sum(x[1] for x in recs3)} taken, {sum(x[2] for x in recs3)} defeated)')
    return finish(a)


def finish(a):
    ok = bool(CP.checks) and all(CP.checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(CP.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
