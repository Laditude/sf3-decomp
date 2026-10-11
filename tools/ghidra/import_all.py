"""Import one prepared disc (prepare.py) into a Ghidra project, headless.

    python import_all.py WORK TAG PROJECT_DIR [--ghidra DIR] [--java DIR]

Every module becomes a program in folder /TAG of the project "SF3" in PROJECT_DIR, loaded at its
real address with resident code mapped, function entries created and names applied
(SF3Setup.java), then auto-analysed. One Ghidra run per disc.
"""
import os, sys, subprocess, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
TOOLCHAIN = r'P:\Projects\Modding - SF3 Project\Toolchain'
LANG = 'SuperH:BE:32:SH-2'


def find(prefix):
    for d in sorted(os.listdir(TOOLCHAIN)):
        if d.lower().startswith(prefix): return os.path.join(TOOLCHAIN, d)
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('tag'); ap.add_argument('project_dir')
    ap.add_argument('--ghidra', default=find('ghidra')); ap.add_argument('--java', default=find('jdk'))
    ap.add_argument('--no-analysis', action='store_true')
    o = ap.parse_args()
    src = os.path.abspath(os.path.join(o.work, o.tag))
    files = sorted(os.path.join(src, f) for f in os.listdir(src) if f.upper().endswith('.BIN'))
    os.makedirs(o.project_dir, exist_ok=True)
    env = dict(os.environ, JAVA_HOME=o.java, PATH=os.path.join(o.java, 'bin') + os.pathsep + os.environ['PATH'])
    cmd = [os.path.join(o.ghidra, 'support', 'analyzeHeadless.bat'), os.path.abspath(o.project_dir), 'SF3/' + o.tag]
    for f in files: cmd += ['-import', f]
    cmd += ['-processor', LANG, '-loader', 'BinaryLoader', '-overwrite',
            '-scriptPath', HERE, '-preScript', 'SF3Setup.java', src]
    if o.no_analysis: cmd.append('-noanalysis')
    print(f'{len(files)} modules -> {o.project_dir} /{o.tag}')
    # stdin closed: the .bat ends with "pause" on errors and would wait for a key
    sys.exit(subprocess.run(cmd, env=env, stdin=subprocess.DEVNULL).returncode)


if __name__ == '__main__':
    main()
