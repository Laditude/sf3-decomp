"""The Base build's step: tools/decomp/decomp_image.py run unchanged, on the Scenario 3 image the player chose.

    python -I tools/builder/run_decomp_image.py --s3-cue CUE [decomp_image.py's arguments, e.g. --out PREFIX]

decomp_image.py takes its base image from tools/text/x5lib.py DISCS['S3'] (the .bin; it reads the .cue of the same
name). This sets that entry to CUE's name before running the tool in this process, so the tool reads the player's
image and nothing in it changes.
"""
import os, sys, runpy

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
TOOL = os.path.join(REPO, 'tools', 'decomp', 'decomp_image.py')


def main():
    args = sys.argv[1:]
    if len(args) < 2 or args[0] != '--s3-cue': sys.exit(__doc__)
    cue, rest = os.path.abspath(args[1]), args[2:]
    if not os.path.isfile(cue): sys.exit(f'{cue}: not found')
    sys.path.insert(0, os.path.join(REPO, 'tools', 'text'))
    import x5lib
    # decomp_image.py reads the original disc's tag (x5lib.original('S3') = 'S3JP' since 12 Nov 2026), so both point
    # at the player's image
    x5lib.DISCS['S3'] = x5lib.DISCS[x5lib.original('S3')] = os.path.splitext(cue)[0] + '.bin'
    sys.argv = [TOOL] + rest
    runpy.run_path(TOOL, run_name='__main__')


if __name__ == '__main__':
    main()
