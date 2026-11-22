"""The Campaign select's in-game words (decomp/s3/campsel.c; tools/decomp/campsel_build.py writes them into the overlay's
data block): every entry's name, its description and the line shown while the entry is not open, from
tools/builder/text/wording.xlsx (keys game.campaign.<entry>.name / .info / .info_off). Kept here so that
`wording.py check` sees the keys used."""
import wording

PARTS = ('name', 'info', 'info_off')


def entry_text(entry):
    """{part: text} of one entry (a plain-ASCII string each: the engine's font); None for a part the sheet lacks"""
    return {'name': wording.t(f'game.campaign.{entry}.name'),
            'info': wording.t(f'game.campaign.{entry}.info'),
            'info_off': wording.t(f'game.campaign.{entry}.info_off')}
