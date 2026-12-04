/* First-person view in the field (options.h OPT_FIRST_PERSON_VIEW; phase 1 prototype, 4 Dec 2026; catalog first-person-view).
 *
 * Two bytes of spare work RAM (docs/RAM_SLACK.md, 0x060FC442-0x060FC443): not part of any save, kept across rooms, doors and
 * battles; the boot's logo copy (1ST s1st_fb_copy, 0x060FC000-0x060FCAAF) writes over both at every power-on or reset, so a
 * game loaded after a reset starts with the view off.
 *   FPV_STATE   the player's wish: FPV_ON when the cancel button held (GS +0x106, B) + the view-reset button pressed (GS +0x10C,
 *               Y) turned it on (x005_fp_input), anything else off
 *   FPV_ACTIVE  1 while the view is in force this frame (the wish, outside a battle, the camera following an object, no story
 *               cutscene or scripted camera): written by x005_fp_input each frame before the camera's, read by x005_fp_view
 *               and X006's x006_view_window
 * FPV_EYE: the eye's height above the followed object's feet, in map units (the leader's sprite: see ENGINE_NOTES "First-person
 * view in the field"). */
#ifndef FIRST_PERSON_VIEW_H
#define FIRST_PERSON_VIEW_H

#define FPV_STATE           0x060FC442
#define FPV_ACTIVE          0x060FC443
#define FPV_ON              0x5A
#define FPV_EYE             32

#endif
