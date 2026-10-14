/* scenario_select: where a new game starts (build 53, docs/NEW_GAME.md). Each story in turn with
 * Yes/No; Scenario 1, 2 and the Premium Disc start through their new-game portals (campaign.json:
 * the bank's own characters and opening), Scenario 3 goes on to S3's opening as the game's reset would. */
#include "sf3.h"
#include "scene_gen.h"          /* MSG_* from text.txt */

#define PORTAL_S1      0x1CB    /* campaign.json portals: bank 1 scene 0x26 entry 1, new game */
#define PORTAL_S2      0x1CC    /* bank 2 scene 0x2E entry 1, new game */
#define PORTAL_PD      0x1CD    /* bank 3 scene 0x0E entry 4, new game */
#define S3_OPENING     0x2B     /* S3's first new-game scene: X1HNSNOP, entry 4 (where S3's reset starts) */

static int ask(u32 msg)
{
    say_lines(NOBODY, msg, 1);
    return ask_yes_no(NOBODY);
}

void enter_select(void)
{
    fade_in();                  /* scene-start events run before the engine fades the scene in */
    cutscene_begin();
    say_lines(NOBODY, MSG_welcome, 1);
    for (;;) {
        if (ask(MSG_s1)) { cutscene_end(); goto_scene(PORTAL_S1, 0); return; }
        if (ask(MSG_s2)) { cutscene_end(); goto_scene(PORTAL_S2, 0); return; }
        if (ask(MSG_s3)) { cutscene_end(); goto_scene(S3_OPENING, 4); return; }
        if (ask(MSG_pd)) { cutscene_end(); goto_scene(PORTAL_PD, 0); return; }
        say_lines(NOBODY, MSG_again, 1);
    }
}
