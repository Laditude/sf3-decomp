/* First-person view in the field (options.h OPT_FIRST_PERSON_VIEW; phase 1 prototype, 4 Dec 2026; catalog first-person-view).
 *
 * Two bytes of spare work RAM (docs/RAM_SLACK.md, 0x060FC442-0x060FC443): not part of any save, kept across rooms, doors and
 * battles; the boot's logo copy (1ST s1st_fb_copy, 0x060FC000-0x060FCAAF) writes over both at every power-on, so a game loaded
 * after it starts with the view off. A soft reset (A+B+C+Start, 1ST s1st_frame_irq) skips the logo and kept the wish (phase 2,
 * real play: 5A after the reset and the title), so s1st_frame_irq clears FPV_STATE there.
 *   FPV_STATE   the player's wish: FPV_ON when the cancel button held (GS +0x106, B) + the view-reset button pressed (GS +0x10C,
 *               Y) turned it on (x005_fp_input), anything else off
 *   FPV_ACTIVE  1 while the view is in force this frame (the wish, outside a battle, the camera following an object, no story
 *               cutscene or scripted camera): written by x005_fp_input each frame before the camera's, read by x005_fp_view
 *               and X006's x006_view_window
 * FPV_EYE: the eye's height above the followed object's feet, in map units (the leader's sprite: see ENGINE_NOTES "First-person
 * view in the field").
 * FPV_BACK_SHIFT: the eye is put back from the leader's centre, against the way it looks, by the look vector (256 units
 * level) >> FPV_BACK_SHIFT = 8 units: the walk (X008 x008_walk) refuses a step whose point 8 units ahead is within 8 units of
 * a wall, so the leader's centre stays at least 8 from a wall and the eye at least 16 (phase 2, 4 Dec 2026). The leader is
 * not drawn while FPV_ACTIVE (X005 x005_draw_task), so its sprite, now 8 units ahead of the eye, never shows. */
#ifndef FIRST_PERSON_VIEW_H
#define FIRST_PERSON_VIEW_H

#define FPV_STATE           0x060FC442
#define FPV_ACTIVE          0x060FC443
#define FPV_ON              0x5A
#define FPV_EYE             32
#define FPV_BACK_SHIFT      5

#endif
