"""Off-against-on runs of the 22 Nov 2026 scenario cases (round 19): FIX_BANK_VOICES (X045 x045_voice_id 0x060A024C through x045_bank_key,
X014 x014_model_of_unit 0x06098AC8); only that case is run here (the others read tasks' state). The on build is made with SCENARIO_BANKS (banks_map.h copied into decomp/include for the build):
    python -I tools/decomp/build_modules.py --opt FIX_BANK_VOICES,PD_MODEL_CASES,SCENARIO_BANKS --out $TMP/u_on X014 X045
    python -I tools/decomp/build_modules.py --preset decomp/presets/base.txt --out $TMP/u_head X014 X045
    FIX_OFF=u_head FIX_ON=u_on pypy3 -I emu/bank_voices_test.py
The bank is planted as the battle block's flags (0x0605C400: magic 'BTLB', flags +6: S1 1, S2 4; none: S3 and the PD).
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, be, word, SCR, F          # noqa: E402

REC = SCR + 0x100                                         # a unit record with its legacy monster id at +0x78


def block(c, flags):
    if flags is None: return
    c.plant(0x0605C400, be(0x42544C42) + be(1, 2) + be(flags, 2))


def voice():
    """x045_action (0x060A02A0; x045_special takes the same key) for a monster unit: *a is -1 with no clip. Off against on,
    per scenario: S3 and the PD the same as off; S2 Produn the same, its other three and 0x54 -1; S1 Spiriel (0x80, and 0x54
    since 23 Nov 2026) her own clip (character
    0x35's row, not Edmund's), the others -1"""
    bad = 0
    spiriel = None
    # (23 Nov 2026) S1's 0x54, Spiriel's level-18 entry, speaks as 0x80 does (the same clip); S2's 0x54 has no voice
    for name, flags, same, silent in (('S3', None, (0x70, 0x80, 0x9C, 0xA7, 0x55, 0x54), ()),
                                      ('PD', None, (0x70, 0x80, 0x9C, 0xA7, 0x55, 0x54), ()),
                                      ('S2', 4, (0xA7, 0x55), (0x70, 0x80, 0x9C, 0x54)), ('S1', 1, (0x55,), (0x70, 0x9C, 0xA7)),
                                      ('S1', 1, (), ())):
        for mid in same + silent + ((0x80, 0x54) if name == 'S1' and not same else ()):
            c = Case('X045', 0x060A0000)
            c.stub(0x0602A084, [REC])                      # x002_record(unit)
            c.stub(0x0608836C, [0x2123])                   # x014_model(unit)
            c.plant(REC + 0x78, bytes([mid]))
            block(c, flags)
            ro, rh = c.run(0x060A02A0, (0x83, 1, 0x80, SCR, SCR + 4))
            a = lambda r: word(r[1][0], SCR)
            ao, an = a(ro), a(rh)
            sgn = lambda v: None if v is None else (v if v < 1 << 31 else v - (1 << 32))
            ao, an = sgn(ao), sgn(an)
            if mid in silent: ok = an == -1
            elif name == 'S1' and mid == 0x80: ok = an != ao; spiriel = an   # Spiriel: not Edmund's clip
            elif name == 'S1' and mid == 0x54: ok = an == spiriel and an is not None and an != -1   # her other entry: hers
            else: ok = an == ao
            bad += not ok
            print(f'[action {name} monster {mid:#x}] off a={ao} on a={an}', 'ok' if ok else 'WRONG')
    return bad


if __name__ == '__main__':
    sys.exit(1 if voice() else 0)
