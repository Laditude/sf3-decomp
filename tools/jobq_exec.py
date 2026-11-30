"""jobq_exec.py RCFILE -- COMMAND ARG...: run a queue job's command and leave its exit code in RCFILE (26 Nov 2026).

The queue runner starts every job through this wrapper. A runner that restarts adopts the jobs still running by their
pid, but it can't read an adopted process's exit code; this file lets it tell a job that finished from one that died
(before, three finished builds were marked "process died" after a runner restart and their dependents were dropped)."""
import os, subprocess, sys


def main():
    argv = sys.argv[1:]
    if len(argv) < 3 or argv[1] != '--':
        sys.exit('usage: jobq_exec.py RCFILE -- COMMAND ARG...')
    rcfile, cmd = argv[0], argv[2:]
    try:
        os.remove(rcfile)
    except OSError:
        pass
    try:
        rc = subprocess.call(cmd, stdin=subprocess.DEVNULL)    # (30 Nov 2026) an inherited open stdin pipe: runs that read it
                                                              # waited forever with no CPU (emulator runs hung without < /dev/null)
    except OSError as e:
        print(f'jobq_exec: cannot start {cmd[0]}: {e}', flush=True)
        rc = 127
    tmp = rcfile + '.tmp'
    with open(tmp, 'w') as f:
        f.write(str(rc))
    os.replace(tmp, rcfile)
    sys.exit(rc)


if __name__ == '__main__':
    main()
