/* test_joins: the join message for S3 and extension characters (event compiler test) */
#include "sf3.h"
#include "scene_gen.h"          /* MSG_* from text.txt */

void enter_test(void)
{
    fade_in();                  /* scene-start events run before the engine fades the scene in */
    cutscene_begin();
    say_lines(LEADER, MSG_intro, 1);
    /* the test save may hold records an older build created: make them again from this build's roster */
    create_char(61, 5); create_char(77, 5); create_char(90, 5); create_char(103, 5); create_char(125, 5);
    recruit(0x30, 5);           /* Leon: an S3 character */
    recruit(61, 5);             /* Garvin: extension, a base character's look */
    recruit(77, 5);             /* Piper: extension, a monster look (masked monk) */
    recruit(90, 5);             /* Yasha 1 of 3 */
    recruit(103, 5);            /* Varlant */
    recruit(125, 5);            /* Dongo */
    cutscene_end();
}
