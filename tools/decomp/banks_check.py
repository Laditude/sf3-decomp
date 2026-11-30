"""The cheap fit checks of banks_build that need only the player's discs (30 Nov 2026, `build.py definitive --check`,
SF3PC request 43): the same functions the build's steps call, run alone, each in a few seconds.

    SF3_DISCS={tag: .cue} python -I banks_check.py

One line per check on stdout: `ok: ...` or `problem: ...` (plain words). Exit 0 when every check passed, 1 otherwise.

    the items' text    X003's room for the scenarios' own items (ids 300-317: banks.h BANK_ITEM_TEXT_AT, ITEM_TEXT_ROOM): the
                       names and descriptions come from the player's discs and differ in length by edition (the original US S1
                       takes 1,600 bytes of 1,696, the translated S1 1,544: O171's first stop, c77cddca)
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)


def main():
    import banks_build as bb
    bad = 0
    try:
        txt, names = bb.item_text_table()
        print(f'ok: the text of the scenarios\' own items takes {len(txt):,} of X003\'s {bb.ITEM_TEXT_ROOM:,} bytes')
    except SystemExit as e:
        bad += 1
        print(f'problem: the text of the scenarios\' own items does not fit X003: {e}')
    except Exception as e:                                  # a disc that is not the game's (no such bank / string)
        bad += 1
        print(f'problem: the text of the scenarios\' own items could not be read from the discs ({type(e).__name__}: {e})')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
