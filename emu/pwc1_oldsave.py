"""PWC1 (10 Dec 2026): a save made before the change loads, and keeps its own window colour. The user's real Scenario 3 save
(Work/incoming/saves_2026-11-02, as emu/config_page_play.py's battle phase: SFORCE33_07, an original-format save) on the Definitive built with
OPT_SCENARIO_COLOURS: Continue (the title, the Campaign select's Scenario 3), the battle loads, and the game state's +0xF5 is the save's own
(bank_after_load: a save without a campaign block takes its colour for every scenario; the S3 start colour is NOT put over it).

    python -I emu/pwc1_oldsave.py IMAGE.cue OUT [--save FILE:RECORD]"""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import config_page_play as C
import game_lockstep as G
import save_unified as U


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--save', default='ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_07')
    a = ap.parse_args()
    a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out); os.makedirs(a.out, exist_ok=True)
    fname, rec = a.save.split(':')
    stored, data = G.raw_records(os.path.join(C.WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    own = save['data'][0xC + 0xF5]
    C.say(f'SYNTHETIC-free: the user\'s {fname} {rec}: scene {scene}, its own window colour (+0xF5) {own}')
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    r = C.continue_battle(a, files, 'old', scene)
    if r is not None:
        g = r.gsb()
        c = r.h.read(g + 0xF5, 1)[0]
        C.check(c == own, f'the loaded game\'s window colour {c} is the save\'s own {own} (not the scenario\'s start colour)')
        r.run(600); r.shot('later')
        C.check(r.h.read(r.gsb() + 0xF5, 1)[0] == own, 'still the save\'s own 600 frames on')
        r.close()
    C.say('PASS' if C.checks and all(C.checks) else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(C.lines) + '\n')
    sys.exit(0 if C.checks and all(C.checks) else 1)


if __name__ == '__main__':
    main()
