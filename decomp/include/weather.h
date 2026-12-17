/* Changing Weather (OPT_CHANGING_WEATHER, 4 Dec 2026; catalog tweaks/graphics/changing-weather.json). One value in the save:
 * event flag byte 0x3E (flags 0x1F0-0x1F7, inside the 0x1C0-0x1FF range every bank shares; free: the options pages took bytes
 * 0x38-0x3A, the debug hotkeys 0x3B-0x3C (R7), HQ selling 0x3D and 0x3F), kept whole by every save layout:
 *   bits 0-1  the weather: 0 clear, 1 rain, 2 storm, 3 snow (a new game, or a save from before the switch, reads 0 = clear)
 *   bit 2     the battle now loading is an indoor one (the project's list, data/first_person_indoor.csv: first_person.h fp_kind),
 *             weather off for it; written by X002 at every battle's load (wx_set 1), meaningless in a room
 * The roll (wx_set 0) is X002 x002_main's, once a battle is over and the next scene is no battle. A reader takes the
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

#define WX_AT_SET       0x060C6204              /* X039's x039_weather (tools/decomp/x039_map.json holds it) */

/* WX_CART (17 Dec 2026, snow7; the lead's G1 A under the owner's 10 Dec rule: a Tweak's code goes into the cartridge code block when
 * its module is full): with the cartridge code block in the build (OPT_CART_CODE: the builder brings it with Changing Weather in the
 * Definitive all-in-one, catalog "cart_in"), the bodies of X039's x039_weather (wx_set), X013's x013_wx_resist and the cell part of
 * X013's x013_snow_target with x013_snow_tex (the snow ground's list, snow_ground.h snow_tex_of) are the block's (cart_code.c, table
 * entries 27-29: wx_cart_set, wx_cart_resist, wx_snow_cell); X039 and X013 keep hooks that call them. In this build 1ST's boot loads the
 * block (cart_map.h RC_START; x002_main's CART_CODE_LOAD is empty: X002 had no room for it), so every caller runs after the load, and a
 * build with OPT_CART_CODE goes back to the system menu without the 4 MB cartridge (1st.c CART_ONLY_USERS), so
 * the hooks call the block without a test. Off (no code block, or the PC), the code stays in its modules as before. x013.c and x039.c spell
 * the condition out (OPT_CHANGING_WEATHER && OPT_CART_CODE && !defined(PLATFORM_PC)): the PC's switch rewrite reads the names in a module's
 * conditionals, and a derived name there made X013 fail the PC check */
#if OPT_CHANGING_WEATHER && OPT_CART_CODE && !defined(PLATFORM_PC)
#define WX_CART         1
#else
#define WX_CART         0
#endif

/* the weather's change to a resistance to element e (1 fire, 2 ice, 3 spark) in percent: the cartridge block's wx_cart_resist (WX_CART).
 * The same statements as X013's x013_wx_resist, which keeps its own copy: inlined from here it compiled 4 bytes shorter, which would
 * change X013's object in every build without the block */
static inline __attribute__((always_inline, unused)) s32 wx_resist_of(s32 e)
{
    s32 w = WX_NOW;
    if (w == WX_STORM) return (u32)(e - 1) < 2 ? WX_STORM_FIRE : 0;
    if (w != WX_RAIN) return 0;
    return e == 1 ? WX_RAIN_FIRE : e == 2 ? WX_RAIN_ICE : e == 3 ? WX_RAIN_SPARK : 0;
}
#ifdef WX_DEFINE_SET
/* (X002's x002_weather on the PC, X039's x039_weather on the Saturn.) at 1: a battle's load. Else the row of the
 * scene that ended, the next one's being SCENE_ROW's: the roll, once a battle is over and the next scene is no battle: one random number of 0-9 (1ST 0x060137BC), 0-6 clear, 7 rain, 8 storm, 9 snow, into the weather bits of event flag byte 0x3E;
 * at 1: bit 2 of the byte set when the battle is an indoor one, else cleared: the readers then see no weather there.
 * SELECT_WEATHER: the chosen weather set at each battle's load, no roll. Indoor = the project's list of indoor battles
 * (data/first_person_indoor.csv -> first_person.h fp_kind(battle id GS +0x18) == 1: S1's train hold, mansion, castle, catacombs and
 * shrines, S2's caves, prison and ruins, S3's Bulzome hall and the Ruins of the Wise; none of the Premium Disc's); the engine has
 * no indoor flag of its own (the scenery record's kind +12 is 0 on 44 of S3's 45 maps) */
static inline __attribute__((always_inline)) void wx_set(s32 at)
{
    u32 gs = MEM32(0x0602A054);
    u8 b = WX_BYTE;
    if (OPT(SELECT_WEATHER))
        b = (b & 4) | (OPT(SELECT_WEATHER) - 1);
    if (at != 1) {
        s32 r;
        if (OPT(SELECT_WEATHER) || !MEMS16(at + 4) || MEMS16(MEM32(0x06030260) + MEMS16(gs + 16) * 16 + 4)) return;
        r = CALLF(FN1ST(0x060137BC), s32, (s32))(WX_ROLL_N);
        WX_BYTE = (b & 4) | (r < WX_ROLL_CLEAR ? 0 : r - (WX_ROLL_CLEAR - 1));
    } else {
        WX_BYTE = (b & 3) | (fp_kind(MEMS16(gs + 0x18)) == 1 ? 4 : 0);
    }
}
#endif

#endif
