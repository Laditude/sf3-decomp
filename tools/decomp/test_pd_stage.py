"""The PD Standalone's Special Battle stage choice, build-time part (3 Dec 2026, branch pd-special-stage):
 1. pd_base.PD_BATTLE_MOVES is the port's own battle-number move (port_scenes SOURCES['PD'] battle_ids);
 2. the PD-made X014's pairs {battle number, map} (pd_stage_table) name only the numbers the PD scene rows of the port
    carry (scenes.json of Work/pdstand/port, column 'chp'), each pair's map has a record, and every other pair is the PD's own;
 3. banks_build's flag BANK_PD_STAGE_MAP is the image id of the scene rows' map file (the port's _PM016A.MPD, mpd column
    of the Special Battle rows).
    python -I tools/decomp/test_pd_stage.py            (prints OK as its last line)
Needs the developer's Work folder (the port) and the PD disc."""
import os, sys, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for p in (HERE, os.path.join(ROOT, 'tools', 'port'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'emu'),
          os.path.join(ROOT, 'tools', 'disc')):
    sys.path.insert(0, p)
import pd_base
import port_scenes
from paths import WORK

b14 = 0x06088000
moves = port_scenes.SOURCES['PD']['battle_ids']
assert pd_base.PD_BATTLE_MOVES == moves, (pd_base.PD_BATTLE_MOVES, moves)

isop, fp = pd_base.disc('PD')
pd = pd_base.read(isop, fp['X014.BIN'])
orig = [struct.unpack_from('>HH', pd, pd_base.STAGE_PD_PAIRS - b14 + 4 * k) for k in range(10)]
sys.argv = ['x']
import tempfile
tmp = tempfile.mkdtemp(prefix='pst_')
files = pd_base.make(['X014.BIN'], tmp)
x14 = files['X014.BIN']
new = [struct.unpack_from('>HH', x14, pd_base.STAGE_TABLE + 16 * 12 - b14 + 4 * k) for k in range(10)]
assert [m for _, m in new] == [m for _, m in orig], 'the maps must be the PD\'s own'
for (ob, om), (nb, nm) in zip(orig, new):
    assert nb == moves.get(ob, ob), (ob, nb)
recs = {}
k = pd_base.STAGE_TABLE - b14
while struct.unpack_from('>i', x14, k)[0] != -1:
    recs[struct.unpack_from('>I', x14, k)[0]] = k; k += 16
assert all(m in recs for _, m in new), 'a pair\'s map has no record'
assert 0x16A in recs and recs[0x16A] == pd_base.STAGE_TABLE - b14, 'record 0 is the default for the Special Battles\' map'

rows = json.load(open(os.path.join(WORK, 'pdstand', 'port', 'scenes.json'), encoding='utf-8'))
prow = [r for r in rows['banks']['3']['rows'] if r.get('note', '').startswith('PD scene') and 'X1BTLP' in r['note']]
nums = sorted({int(str(r['chp']), 0) for r in prow})
print('port rows (bank 3) battle numbers:', [hex(n) for n in nums])
assert {nb for nb, _ in new} <= set(nums), ('a pair names a battle number no scene row carries', [hex(nb) for nb, _ in new], [hex(n) for n in nums])

import banks_build as B
B.use_scenario('PD')
ids = B.standalone_plan('original')[0]
B.set_opt_flags([], 'PD')
flag = [f for f in B.OPT_FLAGS.split() if f.startswith('-DBANK_PD_STAGE_MAP=')]
assert flag == ['-DBANK_PD_STAGE_MAP=%d' % ids['_PM016A.MPD']], flag
print('map flag', flag[0])
print('OK')
