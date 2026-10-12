/* test_force: switch to a temporary force and back (SF3X force context) */
#include "sf3.h"
#include "scene_gen.h"

#define LEON 0x30
#define F_OK_SWITCH 0xF90       /* inside the episode: leader, force and an empty purse */
#define F_OK_RESTORE 0xF91      /* afterwards: leader, force, gold and Leon's force value back */
#define F_OK_KEEP 0xF92         /* the episode's purse kept for next time */

void force_test(void)
{
    u8 *gs = GAME_STATE;
    int leader = gs[0x100], force = gs[0x102];
    s32 gold = GOLD;
    u32 leon = ((u32 (*)(u32))0x0602A0FC)(LEON * 4);
    if (flag_test(F_OK_RESTORE)) return;
    fade_in();
    if (ctx_push() < 0) return;
    store_bind(5, 5);
    ctx_join(LEON, 5);
    ctx_set(5, LEON);
    if (gs[0x100] == LEON && gs[0x102] == 5 && GOLD == 0) flag_set(F_OK_SWITCH);
    GOLD = 777;                                  /* the episode earns something */
    cutscene_begin();
    say_lines(NOBODY, MSG_episode, 1);
    cutscene_end();
    ctx_pop();
    if (gs[0x100] == leader && gs[0x102] == force && GOLD == gold
        && ((u32 (*)(u32))0x0602A0FC)(LEON * 4) == leon) flag_set(F_OK_RESTORE);
    ctx_push(); store_bind(5, 5); ctx_set(5, LEON);
    if (GOLD == 777) flag_set(F_OK_KEEP);
    ctx_pop();
    cutscene_begin();
    say_lines(NOBODY, MSG_back, 1);
    cutscene_end();
}
