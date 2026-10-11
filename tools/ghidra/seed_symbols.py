"""Write docs/symbols/s3.csv: names for Scenario 3 (GS-9203 V1.001) code, from SF3X's notes.

    python seed_symbols.py          (overwrites docs/symbols/s3.csv; run once, then edit the CSV)

Columns: module, address, name, comment. The names are this project's own. Functions taken over
by SF3X keep a name for what the original does.
"""
import csv, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, os.path.join(ROOT, 'patches', 'sf3x', 'src'))
from hooklist import HOOKS

# original target -> (module, name, comment), from hooklist.py's cartridge function names
HOOK_NAMES = {
    'x026_lists': 'party_screen_build_lists', 'x026_faces': 'party_screen_load_faces',
    'x026_action': 'party_screen_ab_action', 'x026_panel': 'party_screen_info_panel',
    'x026_move': 'party_screen_cursor_move', 'x007_preload': 'battle_preload_unit_sprites',
    'x007_hud_face': 'battle_hud_face', 'x012_deploy_enum': 'force_member_enum',
    'x013_snapshot': 'combat_snapshot', 'x014_model': 'combat_model_for_unit',
    'x024_promote': 'church_promote', 'x044_model': 'equip_screen_model_for_char',
    'x013_pair_rate': 'friendship_pair_rate', 'x013_bonus_list': 'friendship_support_bonus_list',
    'x014_kind_flag': 'unit_kind_flag', 'x014_tex': 'load_texture', 'x044_tex': 'load_texture',
    'sf3x_hook_write': 'bup_write_wrapper', 'sf3x_hook_read': 'bup_read_wrapper',
    'sf3x_hook_verify': 'bup_verify_wrapper', 'sf3x_hook_unpack': 'save_unpack',
    'sf3x_hook_reset': 'game_state_reset', 'x007_lookup': 'unit_object_lookup',
    'x007_addr_of': 'unit_object_addr_of', 'x007_place': 'battle_place_static_objects',
    'x007_alloc': 'unit_object_alloc', 'x007_clear': 'unit_object_clear', 'face_queue': 'face_queue_read',
}
MODULE_OF = lambda a: ('1ST.BIN' if 0x06004000 <= a < 0x06022600 else 'X002.BIN' if 0x0602A000 <= a < 0x06030400
                       else None)

EXTRA = [  # from build_sf3x.py, ROSTER.md and the SF3X sources
    ('X002.BIN', 0x0602A3F8, 'get_char_record', 'getCharacter (SF3X getchar.s replaces 0x0602A3F8-0x0602A46C)'),
    ('X002.BIN', 0x0602A630, 'force_nibble_get', ''), ('X002.BIN', 0x0602A678, 'force_nibble_set', ''),
    ('X002.BIN', 0x0602A9AC, 'force_member_list', 'member lists stop at 60 ids'),
    ('X002.BIN', 0x0602B074, 'friendship_get', ''), ('X002.BIN', 0x0602B0F0, 'friendship_add', ''),
    ('X002.BIN', 0x0602B14C, 'friendship_set', ''),
    ('X002.BIN', 0x0602D54C, 'item_table', 'items 0-299; SF3X moves it to 0x060F6740 (400 entries)'),
    ('X007.BIN', 0x0605A1D0, 'battle_turn_list', 'export 0; 60 = end-of-round marker'),
    ('X007.BIN', 0x0605B87C, 'cutscene_actors_place', 'clears the object table, places actors from 61'),
    ('X007.BIN', 0x06055114, 'battle_start_objects', 'static objects at battle start'),
    ('X007.BIN', 0x0605DCD0, 'unit_object_table', '192 x u32 object pointers, by unit id'),
    ('X007.BIN', 0x0605D930, 'enemy_sprite_set_slots', '16 slots'),
    ('X007.BIN', 0x0605D840, 'party_sprite_set_slots', 'by character id'),
    ('X007.BIN', 0x0605CCE0, 'figure_table', '192 x (sector, size/16) HUD figures'),
    ('X017.BIN', 0x0608D640, 'face_select', 'SF3X: sf3x_face_select'),
    ('X017.BIN', 0x0608D690, 'face_draw', ''), ('X008.BIN', 0x0605AF48, 'face_draw', ''),
    ('X033.BIN', 0x06079030, 'stats_row_find', 'SF3X stub at 0x06078594'),
    ('X031.BIN', 0x0604D7F4, 'stats_row_find', 'SF3X stub at 0x0604CD58'),
    ('X014.BIN', 0x0608AC48, 'combat_frame_task', 'per-frame combat task; PD drops its debug counter and weather tick'),
    ('X014.BIN', 0x0608FFD4, 'combat_weather_tick', 'S3 weather particles (PARIN, BTLA8, KUNIEI); cut on the PD'),
    ('X014.BIN', 0x06098F28, 'spell_effect_slot', 'spell -> EFFECT.BIN slot table; Thanatos 0x29 = slot 22 (PD 69)'),
    ('1ST.BIN', 0x06014354, 'debug_print_number', 'prints only when debug byte 0x06023A1E is set'),
    ('X014.BIN', 0x0609A1BC, 'combat_shade_ramp_tables', 'S2/S3/PD shading; S1 differs'),
]


def main():
    rows = []
    for name, target, sites in HOOKS:
        if not target: continue
        mod = sites[0][0] if sites and not MODULE_OF(target) else MODULE_OF(target)
        if name in ('x014_tex', 'x044_tex', 'face_queue'): mod = '1ST.BIN'
        if name in ('x012_deploy_enum', 'sf3x_hook_unpack', 'sf3x_hook_reset'): mod = 'X002.BIN'
        rows.append((mod, target, HOOK_NAMES.get(name, name), f'SF3X hook {name}'))
    rows += EXTRA
    seen, out = set(), []
    for r in rows:
        if (r[0], r[1]) in seen: continue
        seen.add((r[0], r[1])); out.append(r)
    out.sort(key=lambda r: (r[0], r[1]))
    path = os.path.join(ROOT, 'docs', 'symbols', 's3.csv')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow(['module', 'address', 'name', 'comment'])
        for m, a, n, c in out: w.writerow([m, f'0x{a:08X}', n, c])
    print(f'{len(out)} symbols -> {path}')


if __name__ == '__main__':
    main()
