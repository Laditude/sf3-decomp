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
 * not drawn while FPV_ACTIVE (X005 x005_draw_task), so its sprite, now 8 units ahead of the eye, never shows.
 * The owner's FP1-FP5 (round 89, 4 Dec 2026):
 *   FP1  towns and outdoor maps only: first_person_view_scenes.h fpv_outdoor (generated, tools/decomp/gen_first_person_view.py);
 *        indoors B + Y does nothing and the view is suspended, the wish kept, so it comes back outdoors
 *   FP2  the battle first person's sky (X003 x003_fp_sky) behind the map outdoors (X006 x006_fp_ceiling)
 *   FP3  a talk (the region word +20 set, X008 x008_field, and flag 0x137, X008 x008_talk's message talk) keeps the view:
 *        FPV_ACTIVE = FPV_TALK, the yaw held at FPV_YAW, the actors turned by the talk; a talk that runs a scene function
 *        (a story event) has no 0x137 and suspends the view as a cutscene does
 *   FP4  off by default, in no preset;  FP5  eye height 32
 * Round 92 (5 Dec 2026): FP6 examining a spot keeps the view as a talk does (x005_fp_input: the region word +24 set, no scripted camera);
 *   FP8 a night sky list (first_person_view_night.h from data/first_person_view_night.csv): FPV_ACTIVE bit 2 (FPV_NIGHT) while the
 *   scene is on the list and its flag clear; X003 x003_sky_set draws the night sky (kind 2) then, else the day sky. FPV_ACTIVE
 *   = 1 | 2 (talk) with FPV_NIGHT ORed in: compare with & 3 */
#ifndef FIRST_PERSON_VIEW_H
#define FIRST_PERSON_VIEW_H

#define FPV_STATE           0x060FC442
#define FPV_ACTIVE          0x060FC443
#define FPV_ON              0x5A
#define FPV_EYE             32
#define FPV_BACK_SHIFT      5
#define FPV_TALK            2           /* FPV_ACTIVE during a talk or an examining (FP3, FP6) */
#define FPV_NIGHT           4           /* FPV_ACTIVE bit 2: the scene is on the night list (FP8, first_person_view_night.h) */
#define FPV_YAW             0x060FC4FE  /* u16: the view's yaw, held through a talk (docs/RAM_SLACK.md) */
#define FPV_REGIONS         0x0602A06C  /* X002's pointer to the leader's region words (+20: a talk under way, X008) */

#endif
