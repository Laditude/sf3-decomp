"""The options pages' in-game words (decomp/s3/x018.c, OPT_CONFIG_PAGE; tools/decomp/gen_config_page.py writes them into
decomp/include/config_page_text.h): the three pages' titles and, for each row, its label, its help line and the name of
each value (none for a row shown as a number), from tools/builder/text/wording.xlsx (keys game.options.title.<page>,
game.options.<row>.label / .help / .value.<n>). Kept here so that `wording.py check` sees the keys used.
(options1, 26 Nov 2026: the user's three pages of 24 Nov 2026; the second page's keys game.config2.* became these. options2a,
27 Nov 2026: Text Pause, page 1 after Message Speed.)"""
import wording

# every row in page order: (key, the C's name in config_page_text.h CFGT_<name>, the values' names: 0 for a number);
# the order is x018.c's (x018_cfg: page 1, page 2, page 3, page 4: the debug hotkeys, the master row first since DH2 A)
ITEMS = (('speed', 'SPEED', 4), ('text_pause', 'TEXTPAUSE', 3), ('shadow', 'SHADOW', 2), ('colour', 'COLOUR', 0), ('brightness', 'BRIGHT', 0),
         ('transparency', 'TRANS', 0), ('guide', 'GUIDE', 2), ('message', 'MESSAGE', 2), ('skip', 'SKIP', 2),
         ('smart', 'SMART', 2),
         ('sky_tint', 'SKY', 0), ('strength', 'STRENGTH', 0), ('sound', 'SOUND', 2), ('battle_sounds', 'BSOUNDS', 2),
         ('menu_sounds', 'MSOUNDS', 2), ('map_sounds', 'MAPSOUNDS', 2), ('voices', 'VOICES', 2), ('zoom', 'ZOOM', 3),
         ('camera', 'CAMERA', 2), ('orientate', 'ORIENTATE', 2), ('difficulty', 'DIFFICULTY', 4),
         ('cursor', 'CURSOR', 2), ('palette', 'PALETTE', 4), ('walcuray', 'WALCURAY', 5),
         ('tints', 'TINTS', 2), ('friend', 'FRIEND', 3),
         ('town_hq', 'TOWN_HQ', 2), ('town_smith', 'TOWN_SMITH', 2), ('town_pub', 'TOWN_PUB', 2), ('town_church', 'TOWN_CHURCH', 2),
         ('dk_master', 'DKM', 2), ('dk_win', 'DK_WIN', 2), ('dk_defeat', 'DK_DEFEAT', 2), ('dk_target', 'DK_TARGET', 2), ('dk_active', 'DK_ACTIVE', 2),
         ('dk_walk', 'DK_WALK', 2), ('dk_control', 'DK_CONTROL', 2), ('dk_menu', 'DK_MENU', 2), ('dk_pause', 'DK_PAUSE', 2),
         ('dk_cut', 'DK_CUT', 2), ('dk_skip', 'DK_SKIP', 2),
         # the Difficulty page (OPT_DIFFICULTY_CONFIG; difficulty-config 3 Dec 2026, dfc1 16 Dec 2026): the options' last page
         ('dc_ai', 'DC_AI', 5), ('dc_all', 'DC_ALL', 3), ('dc_hp', 'DC_HP', 16), ('dc_mp', 'DC_MP', 16), ('dc_atk', 'DC_ATK', 16),
         ('dc_def', 'DC_DEF', 16), ('dc_agi', 'DC_AGI', 16), ('dc_luck', 'DC_LUCK', 11), ('dc_move', 'DC_MOVE', 11),
         ('dc_hpreg', 'DC_HPREG', 6), ('dc_mpreg', 'DC_MPREG', 6))
# a value a separate item adds at the end of a row's names: (row key, the C's name, the value's number)
EXTRA = (('speed', 'SPEED_INSTANT', 4), ('sound', 'SOUND_MUTE', 2))
PAGES = 3
TITLE4 = 'game.options.title.4'                       # (fu3) the debug hotkeys' page: built with the item (OPT_DEBUG_HOTKEYS)
TITLE_DC = 'game.options.title.difficulty'          # (dfc1) the Difficulty page: built with the item (OPT_DIFFICULTY_CONFIG)


def title(page):
    return wording.t(f'game.options.title.{page}')


def item_text(item, values):
    """{label, help, values: [name of each value]} of one row (plain-ASCII strings: the engine's font)"""
    return {'label': wording.t(f'game.options.{item}.label'),
            'help': wording.t(f'game.options.{item}.help'),
            'values': [wording.t(f'game.options.{item}.value.{n}') for n in range(values)]}


def extra_text(item, n):
    return wording.t(f'game.options.{item}.value.{n}')
