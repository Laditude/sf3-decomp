"""The load study's per-frame record (cdlog_wrap.py) and the re-read probe (reread_probe.py) in one run (scene-reread, 1 Dec 2026).

    python -I emu/rr_wrap.py REC.jsonl PROBE.jsonl SCRIPT.py ARGS...

REC.jsonl is what cdlog_wrap.py writes (the CD-log core: seeks, sectors, luminance, scene a frame), PROBE.jsonl what reread_probe.py writes (every read
into work RAM: whether its destination held the file's bytes; with SCENE_REREAD_SKIP images every skipped read compared with the disc image's file).
The script runs unchanged otherwise."""
import sys, os, runpy

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)


def main():
    import reread_probe, cdlog_wrap
    rec, probe, script = sys.argv[1], sys.argv[2], sys.argv[3]
    out = reread_probe.install(probe, sys.argv[4:])
    sys.argv = [sys.argv[0], rec, script] + sys.argv[4:]
    try:
        cdlog_wrap.main()                                   # its run() wraps the probe's: the record is written after the probe's frame
    finally:
        out.close()


if __name__ == '__main__':
    main()
