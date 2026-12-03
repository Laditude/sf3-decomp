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
/* THE GAUGE (phase 2, 3 Dec 2026; the user's decision: a band per 100 HP up to 999, four new ones, pink, blue, green, yellow, after today's six;
 * above 999 the gauge is full in one old band). The original's gauge (X011 x011_snapshot / x011_gauge_colors / x011_gauge, X015 x015_gauge_start /
 * HP_SIDE / HP_CLAMP / HP_UPDATE / x015_side_sprites / x015_gauge_draw) has the band (the hundreds, at most 5) and the rest below 100 (above 599: 99
 * in band 5). A band is three colours (full) and the band below's three (empty), as indices into the name-plate image's 64-byte table (X011
 * 0x0606EBD0, unpacked to 0x060BE480 and, by X015, 0x0609FEC0, whose end is the variables from 0x0609FF00): the table has no room, so the new bands'
 * indices 0x40-0x4B are not in it: HPD_PIX gives their pixel directly, the colour RAM entries 19-22 and 24-31 (black and unused; measured in battle
 * states, docs/ENGINE_NOTES.md "Show High HP: the gauge"), which hpd_cram fills before a gauge is drawn. Off every macro gives the original's value. */
#define HPD_CAP             (OPT_SHOW_HIGH_HP ? 999 : 599)      /* the highest HP with a band of its own: above it the gauge is full */
/* above HPD_CAP: HPD_OVER_999_GREY 1 = band 5 (measured: the grey-blue ramp CRAM 0x22, 0x25, 0x3B, what the original shows above 599), 0 = band 4
 * (the brown ramp 0x26, 0x29, 0x2B). The owner (13 Nov; picture confirmed 3 Dec, round 85 HP2): above 999 full grey. */
#ifndef HPD_OVER_999_GREY
#define HPD_OVER_999_GREY   1
#endif
#define HPD_OVER_TIER       (HPD_OVER_999_GREY ? 9 : 4)
/* the highest band, and the band of a unit with `hp` whose hundreds are `t`: the original's min(t, 5); above HPD_CAP the over band */
#define HPD_TMAX            (OPT_SHOW_HIGH_HP ? 9 : 5)
#define HPD_TIER(hp, t)     (OPT_SHOW_HIGH_HP ? ((hp) > HPD_CAP ? HPD_OVER_TIER : ((t) > 9 ? 9 : (t))) : ((t) > 5 ? 5 : (t)))
/* a table index as a pixel: 0-0x3F the image's byte, 0x40-0x4B (j = index - 0x40) the colour RAM entry 19 + j, from j = 4 on 20 + j */
#define HPD_PIX(img, i)     (OPT_SHOW_HIGH_HP ? ((i) < 0x40 ? (img)[i] : (u8)((i) - 45 + ((i) >= 0x44))) : (img)[i])
/* the shown HP before it is replaced was over HPD_CAP (a fall to a band then runs the gauge down); 0 off (the word is not read) */
#define HPD_WAS_OVER(shown) (OPT_SHOW_HIGH_HP ? MEMS16(shown) > HPD_CAP : 0)

#if OPT_SHOW_HIGH_HP
/* the new bands' colours (light, main, dark of each; the empty part is the band below's): orange 19-21, purple 22 24 25, teal 26-28, white 29-31 (band 9 grey = the original band 5's own colours).
 * 15-bit (B << 10 | G << 5 | R), the 8-bit values in the comments; the shades are mine (the owner decided only the hues): see the handover */
static __attribute__((always_inline, unused)) inline void hpd_cram(void)
{
#define HPD_C(n, w) (*(volatile u16 *)(0x25F00000 + 2 * (n)) = (w))
    HPD_C(19, 0x26FF);  /* orange (248, 184, 72) */
    HPD_C(20, 0x021F);  /* (248, 128, 0) */
    HPD_C(21, 0x0156);  /* (176, 80, 0) */
    HPD_C(22, 0x7E9B);  /* purple (216, 160, 248) */
    HPD_C(24, 0x7133);  /* (152, 72, 224) */
    HPD_C(25, 0x4C6B);  /* (88, 24, 152) */
    HPD_C(26, 0x73B1);  /* teal (136, 232, 224) */
    HPD_C(27, 0x5AE3);  /* (24, 184, 176) */
    HPD_C(28, 0x39C0);  /* (0, 112, 112) */
    HPD_C(29, 0x7FFF);  /* white (248, 248, 248) */
    HPD_C(30, 0x735A);  /* (208, 208, 224) */
    HPD_C(31, 0x5231);  /* (136, 136, 160) */
#undef HPD_C
}
#define HPD_CRAM()          hpd_cram()
/* X011 only: its unpacked image (0x060BE480, a buffer much larger than the 64 bytes) gets the 12 pixels after the original's table, so its gauge code reads
 * the new indices 0x40-0x4B like any other (x011_gauge unchanged) */
#define HPD_X011_TABLE(img) do { s32 j_; for (j_ = 0; j_ < 12; j_++) (img)[0x40 + j_] = 19 + j_ + (j_ >= 4); } while (0)
#else
#define HPD_CRAM()          ((void)0)
#define HPD_X011_TABLE(img) ((void)0)
#endif

#endif
