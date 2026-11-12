"""A job queue that keeps the machine busy without overloading it: long test and pipeline runs queued with the
processes they use and what they wait for; the runner starts the next ready job whenever there is room, i.e. the
running jobs' slots plus the new one's fit the budget and the whole machine's CPU is under the target (other work,
such as fixer agents' emulators, counts too). Jobs run from the repository root with TMP/TEMP on P: (Work/tmp/main);
each writes its output to Work/jobq/<name>.log.

    python -I tools/jobq.py add NAME [--slots N] [--after NAME[,NAME]] [--after-pid PID[,PID]] [--if-ok] -- COMMAND ARG...
    python -I tools/jobq.py run [--budget 13] [--target 80]     until nothing is queued or running
    python -I tools/jobq.py status

--after: start only once those jobs have ended (with --if-ok: ended with exit status 0, else the job is dropped).
The queue lives in Work/jobq/queue.json (5 Nov 2026: jobs started by hand left the CPU at 30-40% between them).
"""
import os, sys, json, time, argparse, subprocess, ctypes
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from paths import WORK
Q = os.path.join(WORK, 'jobq')
QF = os.path.join(Q, 'queue.json')
TMPDIR = os.path.join(WORK, 'tmp', 'main')


def load():
    return json.load(open(QF)) if os.path.exists(QF) else []


class locked:
    """the queue file's lock (a directory: os.mkdir is atomic): add and the runner's load-change-save take turns
    (5 Nov 2026: jobs added while the runner was between its load and its save were lost)"""
    def __enter__(self):
        os.makedirs(Q, exist_ok=True)
        for _ in range(600):
            try:
                os.mkdir(QF + '.lock'); return self
            except FileExistsError:
                time.sleep(0.1)
        raise SystemExit('the queue stays locked (remove Work/jobq/queue.json.lock if no runner or add is running)')
    def __exit__(self, *exc):
        os.rmdir(QF + '.lock')


def save(jobs):
    """the runner's or add's jobs written back, with any job another writer added meanwhile kept"""
    os.makedirs(Q, exist_ok=True)
    have = {(j['name'], j.get('added')) for j in jobs}
    jobs = jobs + [j for j in load() if (j['name'], j.get('added')) not in have]
    tmp = QF + '.tmp'
    json.dump(jobs, open(tmp, 'w'), indent=1)
    for k in range(100):                              # a reader holding the file open (Windows): retry (12 Nov 2026:
        try:                                          # the runner died twice on it and left the lock)
            os.replace(tmp, QF); return
        except PermissionError:
            if k == 99: raise
            time.sleep(0.1)


class FILETIME(ctypes.Structure):
    _fields_ = [('lo', ctypes.c_uint32), ('hi', ctypes.c_uint32)]


def cpu_times():
    i, k, u = FILETIME(), FILETIME(), FILETIME()
    ctypes.windll.kernel32.GetSystemTimes(ctypes.byref(i), ctypes.byref(k), ctypes.byref(u))
    v = lambda t: t.hi << 32 | t.lo
    return v(i), v(k) + v(u)                       # idle, total (kernel includes idle)


def cpu_percent(interval=3.0):
    i0, t0 = cpu_times(); time.sleep(interval); i1, t1 = cpu_times()
    return 100.0 * (1 - (i1 - i0) / max(1, t1 - t0))


def alive(pid):
    """a process (started outside the queue) still running"""
    k = ctypes.windll.kernel32
    h = k.OpenProcess(0x1000, False, pid)            # PROCESS_QUERY_LIMITED_INFORMATION
    if not h: return False
    code = ctypes.c_ulong()
    k.GetExitCodeProcess(h, ctypes.byref(code)); k.CloseHandle(h)
    return code.value == 259                         # STILL_ACTIVE


def add(a, cmd):
    with locked():
        _add(a, cmd)


def _add(a, cmd):
    jobs = load()
    if any(j['name'] == a.name and j['state'] in ('queued', 'running') for j in jobs):
        sys.exit(f'{a.name} is already queued or running')
    jobs.append(dict(name=a.name, cmd=cmd, slots=a.slots, after=[x for x in (a.after or '').split(',') if x],
                     after_pid=[int(x) for x in (a.after_pid or '').split(',') if x],
                     if_ok=a.if_ok, state='queued', added=time.strftime('%H:%M:%S')))
    save(jobs)
    print(f'queued {a.name} ({a.slots} slots)' + (f' after {a.after}' if a.after else ''))


def run(a):
    procs = {}
    env = dict(os.environ, TMP=TMPDIR, TEMP=TMPDIR)
    adopted = {}                                       # running jobs a previous runner started: watched by PID
    with locked():
        for j in load():
            if j['state'] == 'running' and j.get('pid'): adopted[j['name']] = j['pid']
    while True:
        lk = locked(); lk.__enter__()
        jobs = load()
        byname = {}
        for j in jobs: byname[j['name']] = j          # the latest of a name
        for name, pid in list(adopted.items()):
            if alive(pid): continue
            j = byname.get(name)
            if j: j['state'] = 'done'; j['ended'] = time.strftime('%H:%M:%S'); j['note'] = 'adopted; exit status unknown'
            print(f'{time.strftime("%H:%M:%S")} {name} ended (adopted)', flush=True)
            del adopted[name]
        for name, p in list(procs.items()):
            rc = p.poll()
            if rc is None: continue
            j = byname[name]; j['state'] = 'done' if rc == 0 else 'failed'; j['rc'] = rc; j['ended'] = time.strftime('%H:%M:%S')
            print(f'{j["ended"]} {name} {j["state"]} ({rc})', flush=True)
            del procs[name]
        for j in jobs:                                 # drop jobs whose --if-ok predecessor failed
            if j['state'] == 'queued' and j['if_ok'] and any(byname.get(x, {}).get('state') == 'failed' for x in j['after']):
                j['state'] = 'dropped'; print(f'{j["name"]} dropped: a predecessor failed', flush=True)
        save(jobs)
        ready = [j for j in jobs if j['state'] == 'queued'
                 and all(byname.get(x, {}).get('state') in ('done', 'failed', 'dropped') or x not in byname for x in j['after'])
                 and not any(alive(pid) for pid in j.get('after_pid', []))]
        if not procs and not adopted and not ready and not any(j['state'] == 'queued' for j in jobs):
            save(jobs); lk.__exit__(); print('queue empty', flush=True); return
        used = sum(byname[n]['slots'] for n in procs) + sum(byname[n]['slots'] for n in adopted if n in byname)
        save(jobs); lk.__exit__()
        cpu = cpu_percent()
        lk = locked(); lk.__enter__()
        jobs = load(); byname = {j['name']: j for j in jobs}
        ready = [byname[j['name']] for j in ready if byname.get(j['name'], {}).get('state') == 'queued']
        # a job starts only if the load it adds stays under the target (8 Nov 2026: started whenever the load was
        # under it, a 4-slot job at 66% took the machine to 90%): a slot's share is what the running slots measure
        # (about 10% on this machine, more than 100 / cpu_count), at least 100 / cpu_count
        per = max(100.0 / os.cpu_count(), cpu / used if used else 0.0)
        for j in ready:
            # a job that doesn't fit the slots left lets a smaller one behind it start (9 Nov 2026: a 7-slot test
            # waiting for slots held back a 2-slot rebuild for half an hour); the load target still stops the queue
            if used + j["slots"] > a.budget: continue
            if (procs or adopted) and cpu + per * j['slots'] > a.target: break
            log = open(os.path.join(Q, j['name'] + '.log'), 'w')
            procs[j['name']] = subprocess.Popen(j['cmd'], cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT)
            j['state'] = 'running'; j['started'] = time.strftime('%H:%M:%S'); j['pid'] = procs[j['name']].pid
            used += j['slots']; cpu += per * j['slots']
            print(f'{j["started"]} start {j["name"]} ({j["slots"]} slots, {used}/{a.budget} used, cpu ~{cpu:.0f}%)', flush=True)
        save(jobs); lk.__exit__()
        time.sleep(10)


def status():
    for j in load():
        print(f'{j["state"]:8s} {j["name"]:24s} {j["slots"]} slots  after {",".join(j["after"]) or "-":20s} '
              f'{j.get("started", "")} {j.get("ended", "")}')


def main():
    argv = sys.argv[1:]
    cmd = argv[argv.index('--') + 1:] if '--' in argv else []
    argv = argv[:argv.index('--')] if '--' in argv else argv
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='op', required=True)
    p = sub.add_parser('add'); p.add_argument('name'); p.add_argument('--slots', type=int, default=1)
    p.add_argument('--after'); p.add_argument('--if-ok', action='store_true')
    p.add_argument('--after-pid', help='PID[,PID]: processes started outside the queue to wait for')
    p = sub.add_parser('run'); p.add_argument('--budget', type=int, default=13); p.add_argument('--target', type=float, default=80)
    sub.add_parser('status')
    a = ap.parse_args(argv)
    if a.op == 'add':
        if not cmd: sys.exit('add: the command after --')
        add(a, [sys.executable if cmd[0] == 'python' else cmd[0]] + cmd[1:])
    elif a.op == 'run': run(a)
    else: status()


if __name__ == '__main__':
    main()
