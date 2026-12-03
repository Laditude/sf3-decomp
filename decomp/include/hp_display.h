/* hp_display.h: OPT_SHOW_HIGH_HP and OPT_HIDDEN_HP (options.h; catalog tweaks/ease-of-use/show-high-hp, tweaks/difficulty/hidden-hp), the numbers every window prints for a unit's HP.
 * Included by x011.c (the battle menus' status windows), x015.c (the combat HUD) and x017.c (the summary and the in-depth page). A header
 * of its own (not options.h) so option_index.py counts the uses as uses of the switch. Off every macro gives the original's value: the object
 * code is the original's. */
#ifndef HP_DISPLAY_H
#define HP_DISPLAY_H

/* the highest HP printed: above it the windows print ??? (the original: 599). x003_number_str prints digits + 1 characters, so the windows'
 * numbers of 3 digits (4 characters) already hold 9,999; X017's page (digits 2) is the one that gets a character more */
#define HPD_MAX             (OPT_SHOW_HIGH_HP ? 9999 : 599)

/* X017's summary (x017_unit_stats): its maximums (and the MP maximum under it) start 8 pixels right, so a thousands digit does not meet the slash at 81 */
#define HPD_SUM_DX          (OPT_SHOW_HIGH_HP ? 8 : 0)
/* X017's page (STAT_HPMP): the HP pair has 4 digits (digits 3, 4 characters: the current value at 28-60, the slash at 60, the maximum at 68-100);
 * the page never had a ??? limit and has none now */
#define HPD_PAGE_DIG        (OPT_SHOW_HIGH_HP ? 3 : 2)
#define HPD_PAGE_CX         (OPT_SHOW_HIGH_HP ? 28 : 36)

/* Hidden HP: an enemy (the record's side +0x97 1-5; the argument is used once, it may be a call) */
#define HPD_ENEMY(rec)      (OPT_HIDDEN_HP && (u8)((rec)[0x97] - 1) < 5)

#endif
