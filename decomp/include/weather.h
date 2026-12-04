/* Changing Weather (OPT_CHANGING_WEATHER, 4 Dec 2026; catalog tweaks/graphics/changing-weather.json). One value in the save:
 * event flag byte 0x3E (flags 0x1F0-0x1F7, inside the 0x1C0-0x1FF range every bank shares; free: the options pages took bytes
 * 0x38-0x3A, Difficulty Config's branch 0x3B-0x3C, nothing names 0x3D-0x3F), kept whole by every save layout:
 *   bits 0-1  the weather: 0 clear, 1 rain, 2 storm, 3 snow (a new game, or a save from before the switch, reads 0 = clear)
 *   bit 2     the battle now loading is an indoor one (the project's list, data/first_person_indoor.csv: first_person.h fp_kind),
 *             weather off for it; written by X002 at every battle's load (x002_weather 1), meaningless in a room
 * The roll (x002_weather 0) is X002 x002_main's, once a battle is over and the next scene is no battle. A reader takes the
 * value as WX_NOW: 1-3 while the weather counts, else 0 (the bit 2 makes it 4-7, which no case matches).
 * Readers: X014 x014_tint (the colour factors), X013 x013_wx_resist (resistances), x013_snow_target (Snow Freeze's gate),
 * X014 x014_scenery_init (the snowfall's switch byte 0x0609D11A) */
#ifndef WEATHER_H
#define WEATHER_H

#define WX_FLAG_BYTE    0x3E                    /* offset in the event flags (0x06030FA0) */
#define WX_BYTE         (*((volatile u8 *)0x06030FA0 + WX_FLAG_BYTE))
#define WX_CLEAR        0
#define WX_RAIN         1
#define WX_STORM        2
#define WX_SNOW         3
#define WX_NOW          (WX_BYTE)               /* 0-3: the weather in force; 4-7: a map with no sky, none */

/* the odds of the roll, out of 10: 0-6 clear (70 %), 7 rain, 8 storm, 9 snow (10 % each) */
#define WX_ROLL_N       10
#define WX_ROLL_CLEAR   7

/* the colour factors of the combat lighting's ramps (1.15; 0x8000 = 1.0; red, green, blue), in X014 x014_weather: rain 0x6000, 0x6A00,
 * 0x7800 (dim, grey-blue), storm 0x4000, 0x4800, 0x5800 (darker), snow 0x8800, 0x8C00, 0x9400 (a cold bright white; the colours
 * held to 31). Mine, not decided: the owner's call */

/* resistance changes in percent (positive resists more; the element byte of a spell row: 1 fire, 2 ice, 3 spark): the owner's
 * 13 Nov list. Storm: ice and fire -15; rain: fire +15, spark and ice -10 */
#define WX_STORM_FIRE   (-15)
#define WX_STORM_ICE    (-15)
#define WX_RAIN_FIRE    15
#define WX_RAIN_SPARK   (-10)
#define WX_RAIN_ICE     (-10)

#endif
