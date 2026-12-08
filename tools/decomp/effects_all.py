"""EFFECT.BIN from C, in whole (8 Dec 2026, dcp1; decomp/README.md EFFECT.BIN row). Which EFFECT.BIN blocks a build rebuilds
from our C (tools/decomp/effects.py build + image): the blocks whose C tests a switch that is on (E17 WIDESCREEN_3D, E34
FIX_ELBESEMS_LIGHT), or EVERY block when the build switch EFFECTS_FROM_C is on (the developer item effects-from-c) or when
EFFECTS_FROM_C_DEFAULT below is True. No imports and no state: the builder (tools/builder/recipes.py build_effects) and the
Definitive's step (banks_build.py extra_files) both read it, and no cache key hashes this file.
"""
SWITCH = 'EFFECTS_FROM_C'
# THE DEFAULT FLIP (owner question DC6 on the sheet): True makes every build that builds EFFECT.BIN's blocks (the single-scenario
# S3 recipes, the Definitive, the base builds) take all 69 from C without the item. Nothing else needs to change.
EFFECTS_FROM_C_DEFAULT = False
NBLOCKS = 69


def all_blocks():
    return ['E%02d' % i for i in range(NBLOCKS)]


def whole(names):
    """True when the build takes every block from C: the switch NAMES (an iterable of switch names, valued ones as NAME) has
    EFFECTS_FROM_C, or the default is on"""
    return EFFECTS_FROM_C_DEFAULT or SWITCH in set(names)


def blocks(names, idx):
    """the sorted EFFECT.BIN blocks to rebuild: all 69 when whole(names), else those whose C tests one of the switches NAMES
    (IDX: option_index.index())"""
    if whole(names): return all_blocks()
    return sorted({b for o in names for b in (idx.get(o) or {}).get('effects', [])})
