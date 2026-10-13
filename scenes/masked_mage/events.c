/* masked_mage: the Masked Mage (Piper, id 77) joins after S3 battle 2.
 * Battle 2's join rule (characters_ext.json, announce_flag) has created Piper's record and set flag
 * 0xFA0 without joining; the campaign.json detour brings the move to the harbour here instead. The
 * message and the join happen in this one cutscene, before the player has control, and the scene
 * then goes on to X1HARBOR entry 5 (S3's own after-battle talk). */
#include "sf3.h"
#include "scene_gen.h"          /* MSG_* from text.txt */

#define PIPER          77
#define F_PIPER_JOIN   0xFA0    /* set by the join rule: created, not yet announced */
#define HARBOR         49       /* X1HARBOR: where battle 2 goes */
#define HARBOR_AFTER   5        /* its after-battle entry */

void enter_masked_mage(void)
{
    if (flag_test(F_PIPER_JOIN)) {
        fade_in();              /* scene-start events run before the engine fades the scene in */
        cutscene_begin();
        /* @mage, @mage2: Piper isn't on the map; the window is centred, with Piper's portrait once
         * characters_ext.json gives Piper a dialogue face (none yet: the name heads the text) */
        say_face_lines(NOBODY, EXT_FACE(PIPER, 0), MSG_mage, 2);
        say_lines(LEADER, MSG_leader, 1);
        recruit(PIPER, 1);      /* the record exists (the join rule made it at the boss's level) */
        flag_clear(F_PIPER_JOIN);
        cutscene_end();
        fade_out();
    }
    goto_scene(HARBOR, HARBOR_AFTER);
}
