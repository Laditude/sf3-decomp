/* Named build options (docs/STRUCTURE.md, "Options"): each changes the engine's behaviour from the original's (a fix,
 * a quality-of-life change, a capacity change). All are off here: that is the Reference build. A build profile
 * (decomp/profiles/<name>.txt, one option a line) turns some on: tools/decomp/hybrid.py --profile FILE or --opt NAME
 * compiles with -DOPT_<NAME>=1, and refuses a name this file doesn't define. Code tests an option as a plain C
 * constant, if (OPT_NAME) ..., so with it off the compiler drops the new branch and the Reference build keeps the
 * original's code byte for byte.
 *
 * Each option: the module and function it changes, the BUGS_AND_FIXES row it implements, where it came from. */
#ifndef OPTIONS_H
#define OPTIONS_H

/* X013 0x06082268 (damage EXP): the attacker's effective level by S3's tiers, +10 above class 31 and 20 more above
 * 71, as X002's effective level (0x0602A7F8) and the kill EXP everywhere else; the original adds the second 10 above
 * 63, S1/S2's boundary, so S3's first-promotion classes 64-71 count as second promotions and those get +20 in all.
 * BUGS_AND_FIXES §1 "Kill EXP uses S1/S2's tier boundary"; SF3X build 42's two constants. Definitive */
#ifndef OPT_FIX_EXP_TIERS
#define OPT_FIX_EXP_TIERS 0
#endif

#endif
