"""Tests for review rev3's builder fixes (10 Dec 2026): restored_friends.merged_types with ROGAN_JOINS (P11), BUILD_DATA_SWITCHES (P3),
spell-pack requires pd-confuse-levels. python -I tools/builder/test_rvf1.py (prints OK)"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog, restored_friends as rf

orig = bytes(120)
chars = {5: (3, 0)}
m = rf.merged_types(orig, chars, ('ROGAN_JOINS',))
assert m[82] == 1 and m[83] == 0 and m[10] == 3, m
assert rf.merged_types(orig, chars)[82] == 0 and rf.merged_types(orig, chars, ('OTHER',))[82] == 0
m = rf.merged_types(orig, {41: (7, 0)}, ('ROGAN_JOINS',))
assert m[82] == 7, 'a restored column set for Rogan wins'
assert rf.merged_types(orig, {}, ('ROGAN_JOINS',)) is None

assert catalog.BUILD_DATA_SWITCHES == {'BATTLE_PREP', 'POISON_ELEMENT', 'ROGAN_JOINS', 'SPECIALS_RAM', 'SPECIALS_CART', 'SYNC_EMBLEM', 'BOOKCASE_SECTIONS',
                                       'FIX_TITLE_COLUMN'}
cat = catalog.load()
assert not cat.problems, cat.problems
assert cat.items['spell-pack']['requires'] == ['pd-confuse-levels'], cat.items['spell-pack']['requires']
print('OK')
