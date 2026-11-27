"""workdisc.prepare reuses the conversions of a folder made without the Premium Disc when the PD is linked afterwards
(27 Nov 2026, SF3PC request 37: the installer's ports step runs before the PD is linked, the builder's key then differed):
the port folder is copied and only the tables are read again. Fake discs and a fake job: no tool runs.
    python -I tools/builder/test_workdisc_pd.py"""
import os, sys, tempfile, json
HERE = os.path.dirname(os.path.abspath(__file__))
tmp = tempfile.mkdtemp(prefix='wdpd_', dir=os.environ.get('TMP'))
os.environ['SF3SYNC_BUILDER_DATA'] = os.path.join(tmp, 'data')
sys.path.insert(0, HERE)
import workdisc, app_paths

discs = {}
for t in ('S3', 'S1', 'S2', 'PD'):
    p = os.path.join(tmp, t + '.bin')
    open(p, 'wb').write(t.encode() * 100)
    discs[t] = p
nopd = {t: p for t, p in discs.items() if t != 'PD'}


class Job:
    def __init__(self): self.said, self.ran = [], []
    def say(self, m, k=None): self.said.append(m)
    def run(self, cmd, cwd=None, env=None):
        self.ran.append(os.path.basename(cmd[2]))
        w = env['SF3_WORK']
        if cmd[2].endswith('port_for_banks.py'):
            os.makedirs(os.path.join(w, 'port', cmd[4] + 'bank'), exist_ok=True)
            open(os.path.join(w, 'port', cmd[4] + 'bank', 'f'), 'w').write('x')
        else:
            os.makedirs(os.path.join(w, 'data'), exist_ok=True)
            open(os.path.join(w, 'data', 'tables'), 'w').write(env['SF3_DISCS'])
        return 0


fails = []
def check(ok, what):
    print(('ok   ' if ok else 'FAIL ') + what)
    if not ok: fails.append(what)

j1 = Job()
d1, k1 = workdisc.prepare(j1, 'ALL', nopd, tmp)                     # the ports step (no PD)
check(j1.ran == ['port_for_banks.py', 'port_for_banks.py', 'extract.py'], 'without the PD: both ports and the tables run')
j2 = Job()
d2, k2 = workdisc.prepare(j2, 'ALL', discs, tmp)                    # the builder (PD linked since)
check(k1 != k2 and j2.ran == ['extract.py'], 'with the PD: only the tables run (%s)' % j2.ran)
check(os.path.isfile(os.path.join(d2, 'port', 'S1bank', 'f')) and os.path.isfile(os.path.join(d2, '.done')), 'the ports are copied, the folder is done')
check('"PD"' in open(os.path.join(d2, 'data', 'tables')).read(), 'the tables were read with the PD')
check('"PD"' not in open(os.path.join(d1, 'data', 'tables')).read() and os.path.isdir(d1), 'the PD-less folder is as it was')
j3 = Job()
workdisc.prepare(j3, 'ALL', discs, tmp)
check(j3.ran == [], 'again with the PD: nothing runs')
sys.exit(1 if fails else 0)
