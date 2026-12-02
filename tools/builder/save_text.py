"""The save menu's in-game words for replacing an original save (decomp/s3/x032.c, OPT_SAVE_UNIFIED, x032_replace_ask;
tools/decomp/gen_save_text.py writes them into decomp/include/save_text.h): three lines from tools/builder/text/wording.xlsx
(keys game.save.replace.*). Kept here so that `wording.py check` sees the keys used. (US3 B, 2 Dec 2026.)"""
import wording

def all_lines():
    """[(the C's name in save_text.h SRT_<name>, key, text)]"""
    return [('FULL', 'game.save.replace.full', wording.t('game.save.replace.full')),
            ('ASK', 'game.save.replace.ask', wording.t('game.save.replace.ask')),
            ('LOST', 'game.save.replace.lost', wording.t('game.save.replace.lost'))]
