/* X1BEERCH.BIN: the church at the beer town (its church service and header slot 5 in lib_scn01.c, shared with
 * X1DLMA_C). */
#include "scene.h"

#define BCH_SAY_ID          MEM32(0x06023B04)       /* the message X022 19 says */
#define BCH_FADE_LAYERS     MEM32(0x06023AF0)
#define BCH_FADE_FRAMES     MEM32(0x06023AF4)
#define BCH_ACTORS          0x060621A4              /* the cutscene's actors */
#define BCH_SCRIPT          0x060625C4              /* actor 67's walk script */
#define BCH_SPEAKER         67                      /* the actor (and portrait) who greets */

/* the greeting (flag 0xC1F on entry 2): the church's actors, the leader (actor 7) at (0x5B0, 0x50C), the
 * fade in, actor 67 says 0x96E, the leader's anim 3, then actor 67 walks (a script toward actor 7) */
ORIG(0x0605E1A4) s32 bch_greeting(void)
{
    x002_cutscene_begin();
    s1st_load_wait();
    x022_actors_add(BCH_ACTORS);
    x002_cutscene_begin();
    x022_actor_set_pos(7, 0x05B00000, 0x050C0000);
    s1st_fade_in(BCH_FADE_LAYERS, BCH_FADE_FRAMES);
    s1st_fade_wait();
    BCH_SAY_ID = 0x96E;
    x022_say(BCH_SPEAKER, 0x80);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_run_script_tgt(BCH_SPEAKER, 7, BCH_SCRIPT);
    x022_actor_set_speed(BCH_SPEAKER, 0x80000, 0x40000);
    return x002_cutscene_end();
}
