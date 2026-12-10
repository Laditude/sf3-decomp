"""Hang diagnosis (3 Dec 2026): with SF3_HANG_DUMP=<folder> set, a process that has run longer than SF3_HANG_DUMP_AFTER seconds
(default 150) writes every thread's Python stack to <folder>/<pid>.txt, again every period, until it exits. No effect without the variable.
Imported by hybrid.py and parjobs.py, so build processes, hybrids and pool workers all arm it."""
import os, sys, time

_d = os.environ.get('SF3_HANG_DUMP')
if _d:
    try:
        import faulthandler
        os.makedirs(_d, exist_ok=True)
        _f = open(os.path.join(_d, f'{os.getpid()}.txt'), 'w')
        _f.write('# ' + ' '.join(sys.argv)[:300] + f' started {time.strftime("%H:%M:%S")}\n'); _f.flush()
        faulthandler.dump_traceback_later(float(os.environ.get('SF3_HANG_DUMP_AFTER', '150')), repeat=True, file=_f)
    except Exception:
        pass
