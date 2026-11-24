"""The options menu's second page's in-game words (decomp/s3/x018.c, OPT_CONFIG_PAGE; tools/decomp/gen_config_page.py writes
them into decomp/include/config_page_text.h): the page's title and, for each item, its label, its help line and the name of
each value, from tools/builder/text/wording.xlsx (keys game.config2.title, game.config2.<item>.label / .help /
.value.<n>). Kept here so that `wording.py check` sees the keys used."""
import wording

# the page's items in the page's order: (key, values); the order is the C's (x018.c x018_cfg_rows)
ITEMS = (('cursor', 2), ('enemy_speed', 5), ('palette', 4), ('walcuray', 11), ('tints', 2), ('friend', 3))


def title():
    return wording.t('game.config2.title')


def item_text(item, values):
    """{label, help, values: [name of each value]} of one item (plain-ASCII strings: the engine's font)"""
    return {'label': wording.t(f'game.config2.{item}.label'),
            'help': wording.t(f'game.config2.{item}.help'),
            'values': [wording.t(f'game.config2.{item}.value.{n}') for n in range(values)]}
