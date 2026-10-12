/* test_recruit: an NPC who asks to join (event compiler test). */
#include "sf3.h"
#include "scene_gen.h"          /* ACTOR_* and MSG_* from scene.json and text.txt */

#define RECRUIT   0x30          /* the character who joins (Leon: not yet in the force in the test save) */
#define F_JOINED  0xF80         /* SF3Sync event flags start at 0xF80 (S3 uses up to 0xF11) */

void talk_veteran(void)
{
    cutscene_begin();
    actor_turn_toward(ACTOR_VETERAN, LEADER);
    if (flag_test(F_JOINED)) {
        say_lines(ACTOR_VETERAN, MSG_again, 1);
    } else {
        say_lines(ACTOR_VETERAN, MSG_greet, 1);
        if (ask_yes_no(ACTOR_VETERAN)) {
            say_lines(ACTOR_VETERAN, MSG_yes, 1);
            join_force(RECRUIT);
            flag_set(F_JOINED);
        } else {
            say_lines(ACTOR_VETERAN, MSG_no, 1);
        }
    }
    cutscene_end();
}

/* test hook (scene.json on_enter): the veteran speaks up as soon as the scene starts */
void enter_test(void)
{
    if (flag_test(F_JOINED)) return;
    fade_in();                  /* scene-start events run before the engine fades the scene in */
    talk_veteran();
}
