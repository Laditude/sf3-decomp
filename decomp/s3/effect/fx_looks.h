/* The spell looks' rows (OPT_SPELL_LOOKS; the mechanism and the columns: fx_look.h). Included by fx_look.h's fxl_get_body with
 * FXL_ROW defined; a block compiles only its own rows (EFFECT_BLOCK). One row per look; the look number is bits 12-14 of the
 * effect code (code = the base spell's code | look << 12: the base look is the code's own level, bits 8-11). The rows are
 * our values for the owner's "Animation Description" column (Book2, 6 Dec 2026), one recommended reading each; the names in
 * the comments are the owner's rows. Colours FXL_RGB(r, g, b), 0-31 each; stops from the dark end to the bright end.
 *
 *      block look sites                             mode         flags scale bright  stop 0 (dark)        stop 1               stop 2               stop 3 (bright)       dx dy dz */

/* block 46 (Soul Steal, codes 0x0005 / 0x0105). Sites: A the glow (CRAM 0x200, purple: the "floor effect" behind and under
 * the units), B the ribbon rings' colours (CRAM 0x180, blue), RAMPS the far side's colour ramps (ef_ramps_fn), LIGHT the
 * stage's tint (0.3, 0.3, 0.6) */
FXL_ROW(46,   1,   FXL_PAL_A | FXL_LIGHT,            FXL_SWAP,    0,    0,    0,      FXL_SRC(FXL_G, FXL_B, FXL_G), 0,  0,                   0,                    0, 0, 0)  /* Miasma, Bubonic Rot: "green floor effect instead of purple" (the purple's blue made green) */
FXL_ROW(46,   2,   FXL_PAL_A | FXL_LIGHT,            FXL_GRAD,    0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(0, 4, 1),    FXL_RGB(2, 10, 3),   FXL_RGB(5, 16, 6),    0, 0, 0)  /* Doom: "dark green and black - instead of purple - floor effect" */
FXL_ROW(46,   3,   FXL_PAL_A | FXL_PAL_B | FXL_LIGHT, FXL_GRAD,   0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(10, 14, 24), FXL_RGB(31, 24, 8),  FXL_RGB(31, 31, 31),  0, 0, 0)  /* Raise, Resurrection: "white instead of purple floor effect ... Gold/White/Blue background" */
FXL_ROW(46,   4,   FXL_PAL_A | FXL_LIGHT,            FXL_GRAD,    0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(6, 6, 6),    FXL_RGB(14, 14, 14), FXL_RGB(22, 22, 22),  0, 0, 0)  /* Reanimate: "a grey instead of purple floor effect" */

/* block 1 (the status spells: Attack 0x000B variant 1, Support 0x010B, Slow 0x020B, Resist 0x030B variant 4). Sites: A the glow
 * (CRAM 0x200), B the second ramp (CRAM 0x180: the trails, rings and the far side's skin) */
FXL_ROW(1,    1,   FXL_PAL_A | FXL_PAL_B,            FXL_GRAD,    0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(22, 2, 0),   FXL_RGB(31, 20, 0),  FXL_RGB(31, 31, 8),   0, 0, 0)  /* Berserk (on Attack's code): "Red, Yellow, and Black" */
FXL_ROW(1,    2,   FXL_PAL_A | FXL_PAL_B,            FXL_GRAD,    0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(24, 10, 16), FXL_RGB(31, 24, 6),  FXL_RGB(31, 31, 31),  0, 0, 0)  /* Endure! (on Attack's code): "Gold, White, and Pink" */
FXL_ROW(1,    3,   FXL_PAL_A | FXL_PAL_B,            FXL_GRAD,    0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(12, 6, 2),   FXL_RGB(16, 6, 20),  FXL_RGB(12, 28, 8),   0, 0, 0)  /* Barrier (on Resist's code): "Brown, Green, and Purple" */
FXL_ROW(1,    4,   FXL_PAL_A | FXL_PAL_B,            FXL_GRAD,    0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(4, 18, 6),   FXL_RGB(28, 22, 6),  FXL_RGB(31, 31, 31),  0, 0, 0)  /* Meditation (on Resist's code): "White, Green, and Gold": the stops dark to bright as every ramp in the game runs (FX5, 10 Dec 2026): green, gold, white */

/* block 27 (the breaths: Fire Breath 0x001E variant 1). Sites: A the breath's colours (CRAM 0x180), RAMPS the far side's
 * colour ramps (and the near side's with variant 1), LIGHT the stage's tint. "Default Breath animation with colour
 * corresponding to element" for all four: on Fire Breath's level 1 code */
FXL_ROW(27,   1,   FXL_PAL_A | FXL_RAMPS | FXL_LIGHT, FXL_GRAD,   0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(12, 7, 2),   FXL_RGB(26, 20, 9),  FXL_RGB(31, 29, 20),  0, 0, 0)  /* Sand Blast (Earth): sand and brown */
FXL_ROW(27,   2,   FXL_PAL_A | FXL_RAMPS | FXL_LIGHT, FXL_GRAD,   0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(3, 13, 6),   FXL_RGB(14, 26, 14), FXL_RGB(28, 31, 28),  0, 0, 0)  /* Storm Breath (Wind): pale green and white */
FXL_ROW(27,   3,   FXL_PAL_A | FXL_RAMPS | FXL_LIGHT, FXL_GRAD,   0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(6, 0, 8),    FXL_RGB(13, 3, 18),  FXL_RGB(24, 16, 30),  0, 0, 0)  /* Evil Breath (Dark): black and violet */
FXL_ROW(27,   4,   FXL_PAL_A | FXL_RAMPS | FXL_LIGHT, FXL_GRAD,   0,    0,    0,      FXL_RGB(0, 0, 0),    FXL_RGB(18, 14, 4),  FXL_RGB(31, 28, 14), FXL_RGB(31, 31, 31),  0, 0, 0)  /* Bright Breath (Light): gold and white */
