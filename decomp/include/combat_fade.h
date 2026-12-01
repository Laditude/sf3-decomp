/* combat_fade.h: OPT_COMBAT_FADE_PCT (options.h; catalog tweaks/ease-of-use/combat-fade-length), the four combat fades'
 * step counts scaled to a percentage. Included by x007.c (x007_battle's entry and exit fade-outs, x007_map_return's fade-in
 * after a combat) and x014.c (x014_scene's entry fade-in). A header of its own (not options.h) so option_index.py counts the
 * uses below as uses of the switch. Off (0 or 100) every COMBAT_FADE(n, m) is n: the object code is the original's. */
#ifndef COMBAT_FADE_H
#define COMBAT_FADE_H

#define COMBAT_FADE_ON (OPT_COMBAT_FADE_PCT != 0 && OPT_COMBAT_FADE_PCT != 100)
/* a combat fade of n steps at the chosen length, at least m */
#define COMBAT_FADE(n, m) (COMBAT_FADE_ON ? (((n) * OPT_COMBAT_FADE_PCT + 50) / 100 < (m) ? (m) : ((n) * OPT_COMBAT_FADE_PCT + 50) / 100) : (n))

#endif
