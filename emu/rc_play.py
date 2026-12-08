"""rcx1: a real-play combat entry and exit with the RAM cartridge read cache on (RAMCART_CACHE), from one of the owner's real saves of
any scenario (an original SFORCE31/32/33 file, continued on the all-in-one Definitive as emu/reserves_play.py does), the party AI-led
(record +0x96 as emu/spell_looks_play.py's cast search: an aid standing in for the player's turns, said) and lockstep's auto input.
The load queue is watched every frame for the CD error screen (0x06021550, set by s1st_cd_error) and the loader's frame count
(0x06021554, the error at 300); the scene (banks_s1test.where: table, scene, entry) is logged at every change. At the end the cache's own
counters (header 0x22440000, read from the state: hits +32, fills +36, bytes served +40, bytes filled +44) are printed.
PASS (exit 0) when no CD error showed and the scene changed from the save's battle at least once after it had been entered (the combat ended
and the game went on) within --frames; --need-exit 0 only checks for errors.

    python -I emu/rc_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--frames 30000] [--cart 4mb] [--need-exit 1]"""
import os, sys, struct, argparse, types
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import reserves_play as RP
import banks_s1test as T
import lockstep
import rc_cast_probe as P

CHARS, ERR, LF = 0x06033BE0, 0x06021550, 0x06021554


def boot_any(self, at_load=None):
    """blacksmith_play.BS.boot for any scenario's file: the room's menu starts on Load only when S3's own files exist (x032_load_menu), so for
    an S1 / S2 original (word 0xF31x / 0xF32x) the cursor is moved LEFT to Load first (emu/usave_real.py boot_continue); Load lists every scenario's files"""
    import one_room_play as OR
    p = self.p
    if p.boot_to_room() is None: self.say('NOT LOADED: no Gabriel room'); return False
    OR.to_menu(p); p.run(60); p.run(40)
    if (struct.unpack_from('>I', self.save, 8)[0] >> 4) & 15 != 3:
        p.run(2, ('LEFT',)); p.run(40)
    p.r.shot('menu_load')
    p.tap('B', 60)
    p.r.shot('files')
    for t in range(self.a.frames_):
        p.step(('B',) if t % 40 in range(20, 24) else ())
        w = p.where()
        if w and w[1] == self.scene and not p.in_room() and t > 200:
            self.say(f'frame {t}: the file scene {self.scene} (entry {w[2]})'); p.run(300); return True
    self.say(f'NOT LOADED: scene {self.scene} not reached'); self.shot('not_loaded')
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out'); ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--frames', type=int, default=30000); ap.add_argument('--cart', default='4mb')
    ap.add_argument('--need-exit', type=int, default=1); ap.add_argument('--after', type=int, default=1200, help='frames played after the exit scene shows')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    import blacksmith_play as B
    B.BS.boot = boot_any
    boot_a = types.SimpleNamespace(image=a.image, out=a.out, bram=a.bram, file=a.file, cart=a.cart, frames=20000, enemy=True)
    R = P.S.boot(boot_a, os.path.join(a.out, 'boot'))         # blacksmith_play's boot: the one Gabriel's room, Load, the file
    if not R:
        print('FAIL not loaded'); return 1
    h = R.h
    start = T.where(h)
    R.say(f'loaded: scene {start}')
    scenes, errs, exit_at, f_exit, fought = [start], [], None, None, None
    for f in range(1, a.frames + 1):
        if f % 30 == 1:
            for u in range(60):
                if fought is None and h.read(CHARS + 0xB0 * u + 0x99, 1)[0]:
                    fought = f; R.say(f'frame {f}: units deployed (a combat: record +0x99 of unit {u})')
                    break
            for u in range(60):
                if h.read(CHARS + 0xB0 * u + 0x99, 1)[0] and h.read(CHARS + 0xB0 * u + 0x97, 1)[0] == 0 and h.r16(CHARS + 0xB0 * u + 0x82):
                    h.write(CHARS + 0xB0 * u + 0x96, b'\x01')
        h.buttons = lockstep.auto_buttons(h, f)
        h.run(1)
        if h.read(ERR, 1)[0]:
            if not errs or f - errs[-1] > 60:
                R.say(f'frame {f}: CD READ ERROR screen (0x06021550 = 1; loader frames {h.r32(LF) & 0xFFFF}) at scene {T.where(h)}')
                R.shot('cd_error')
            errs.append(f)
        w = T.where(h)
        if w and w != scenes[-1]:
            scenes.append(w)
            R.say(f'frame {f}: scene {w}')
            if w[1] != start[1] and exit_at is None:
                exit_at = f
        if exit_at and f >= exit_at + a.after:
            break
        if len(errs) > 400:
            break
    R.shot('end')
    try:
        c = P.Cart(h)
        w = struct.unpack('>12I', c.read(P.HDR, 48))
        R.say(f'cache: hits {w[8]} fills {w[9]} served {w[10]} bytes filled {w[11]} bytes, write point {w[1]:08X}')
    except LookupError:
        R.say('cache: not set up in this image')
    R.check(not errs, f'no CD error screen ({len(errs)} frames showed it)')
    R.check(fought is not None, 'a combat was entered (units deployed)')
    if a.need_exit:
        R.check(exit_at is not None, f'the scene went on past the save\'s scene {start[1]} (exit at frame {exit_at})')
    return finish(a, R, R.fails)


def finish(a, R, fails):
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    R.h.close()
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
