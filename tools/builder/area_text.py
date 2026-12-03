"""The battle map's notice for the other units a Cleave or Pierce weapon hits (decomp/s3/x007.c x007_area_notes, OPT_ATTACK_AREA mode A;
tools/decomp/gen_area_text.py writes it into decomp/include/area_text.h): one sentence from tools/builder/text/wording.xlsx (keys
game.area.took, game.area.cleave, game.area.pierce). Kept here so that `wording.py check` sees the keys used. (CP7, 3 Dec 2026.)

The sentence's tokens: {unit} the unit hit, {damage} the damage, {kind} the weapon's area (the words of game.area.cleave / .pierce),
{attacker} the unit that struck. The owner's words: "{extra target name} took x {cleave/pierce} damage from {attacker}!"."""
import wording

TOKENS = ('{unit}', '{damage}', '{kind}', '{attacker}')


def lines():
    """[(the C's name in area_text.h ART_<name>, the sentence with {kind} filled in)]"""
    took = wording.t('game.area.took', unit='{unit}', damage='{damage}', kind='{kind}', attacker='{attacker}')   # (the tokens stay: the generator turns them into codes)
    return [('CLEAVE', took.replace('{kind}', wording.t('game.area.cleave'))),
            ('PIERCE', took.replace('{kind}', wording.t('game.area.pierce')))]
