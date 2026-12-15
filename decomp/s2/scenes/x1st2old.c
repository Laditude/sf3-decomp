/* X1ST2OLD.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

#if BANK_SYNC && OPT_SCENARIO_BANKS
/* (15 Dec 2026, P21b; the owner chose A: "As the original's Scenario 2 from a Scenario 1 save: there if Scenario 1 hatched him and
 * didn't recruit him") Penn (actor 14) stands in Storich's east district (f_0605EA60 below) while flag 0x46F is set and 0x46D clear.
 * On the S2 disc both come from the Scenario 1 save X1DREAM imports: 0x46F the Large Egg hatched in S1's HQ (X1ASPI_H / X1STRI_H
 * item 0xE1), 0x46D Penn joined Synbios in S1's Storich (X1STRI). S2's own play can set 0x46F as well: Medion's Chicken in the HQs
 * X1S_WJI / X1DUSJI / X1ANAJI (s2_anaji_0605E1A4, talked to) sets it when S1 bought the egg (0x463) and fed its Chicken (0x45E) but
 * neither hatched nor recruited him. In the Synchronology 0x46D is a shared flag (data/sync/phase1_switches.json) but 0x46F is
 * kept per bank (two scenarios write it), so S2's own copy holds only its HQ Chicken's: S1's hatch is read here from S1's kept
 * flags in the campaign block (S1 is never the active bank in an S2 scene; the copy is S1's flags as it last left). Only in the
 * Synchronology's mode (bank_sync_on): the Campaign select's Scenario 2 keeps its own 0x46F (bank_new_game sets it as 0x463) */
static inline __attribute__((always_inline)) u32 st2old_s1_hatched(void)
{
    const u8 *c = (const u8 *)BANKSYM_bank_campaign;
    u32 v = 0;
#if BANK_BB_SLOTS
    u32 s;
#endif
    if (c[2] != BANK_MODE_CUT) return 0;
#if BANK_BB_OLD
    if (!OPT(BANK_BATTLES))                     /* story[b]: each inactive bank's flags 0x400-0xFFF (story_switch) */
        v = c[__builtin_offsetof(BankCampaign, story) + BANK_S1 * BANK_STORY_BYTES + ((0x46F - BANK_STORY_FIRST) >> 3)];
#endif
#if BANK_BB_SLOTS
    if (OPT(BANK_BATTLES))                      /* slot[s] of the bank that owns it: the game-state bytes, then flags 0x380-0xFFF */
        for (s = 0; s < BANK_SLOTS; s++)
            if (c[__builtin_offsetof(BankCampaign, owner) + s] == BANK_S1 + 1)
                v = c[__builtin_offsetof(BankCampaign, slot) + s * BANK_SLOT_BYTES_MAX + BANK_SLOT_GAME
                      + ((0x46F - BANK_WON_FIRST) >> 3)];
#endif
    return v & 0x80;                            /* flag 0x46F: bit 7 of its byte (X002: flag n is bit n & 7) */
}
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F900 ((s32 (*)())FN(0x0605F900))
#define f_0605F978 ((s32 (*)())FN(0x0605F978))
void f_0605E06C(void);
void f_0605E108(void);
void f_0605E28C(void);
void f_0605E340(void);
void f_0605E404(void);
void f_0605E4C8(void);
void f_0605E58C(void);
void f_0605E650(void);
void f_0605E714(void);
void f_0605E7D8(void);
void f_0605E89C(void);
void f_0605E8EC(void);
void f_0605E9C4(void);
undefined4 f_0605EA60(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  iVar1 = x002_flag_test(0x489);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96f;
    x022_say(0x45,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x971;
    }
  }
  x022_say(0x45,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0x14);
  iVar1 = x002_flag_test(0x941);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_camera_yaw_to(0xffa60000,0x3c);
    x022_wait(0x46);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x1f00000,0x5900000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_turn_to(0x14,-0x4000);
    x022_wait(5);
    x022_say(0x46,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 != 1) {
      (*(volatile u32 *)0x06023B04) = 0x973;
    }
    x022_say(0x46,0x80);
    x002_flag_set(0x941);
    x002_flag_set(0x280);
    x022_actor_turn_to(0x46,0x4000);
    x022_wait(10);
    iVar1 = x022_actor_get(0x46);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0x46,2);
    x022_actor_walk_to(0x46,0x1b00000,0x5b00000);
    x022_actor_wait_move(0x46);
    x022_actor_set_anim(0x46,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x46);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x46,0x80);
  x022_actor_turn_to(0x46,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E28C) void f_0605E28C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_actor_boing(0xe,3);
    x022_wait(10);
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
    x022_say(-1,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x998;
    x022_actor_boing(0xe,3);
    x022_wait(10);
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E340) void f_0605E340(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F900(0xc2,0x6061e0c);
  f_0605F978(0xc2);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2f00000,0x6700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E404) void f_0605E404(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F900(0xc5,0x6061e0c);
  f_0605F978(0xc5);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3840000,0x5dc0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4C8) void f_0605E4C8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F900(0xc3,0x6061e0c);
  f_0605F978(0xc3);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x3b00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E58C) void f_0605E58C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F900(0xbe,0x6061e0c);
  f_0605F978(0xbe);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2260000,0x4310000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E650) void f_0605E650(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F900(0xbd,0x6061e0c);
  f_0605F978(0xbd);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1d00000,0x4f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E714) void f_0605E714(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F900(0xc1,0x6061e0c);
  f_0605F978(0xc1);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1f00000,0x6300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7D8) void f_0605E7D8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F900(0xc4,0x6061e0c);
  f_0605F978(0xc4);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3300000,0x4e00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E89C) void f_0605E89C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ae;
  x022_say(-1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8EC) void f_0605E8EC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x280);
  if (iVar1 != 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x002_prefetch_exit(0xb);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_0605F900(200,0x6061e0c);
    f_0605F978(200);
    x022_wait(10);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x1900000,0x5900000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E9C4) void f_0605E9C4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x945);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ac;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ad;
  }
  x022_say(0x8b4,0x80);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3200000,0x2f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA60) undefined4 f_0605EA60(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 1) {
    x022_cutscene_start(0x6060eb8);
  }
  iVar1 = x002_flag_test(0x46f);
#if BANK_SYNC && OPT_SCENARIO_BANKS
  if (iVar1 != 1 && st2old_s1_hatched()) iVar1 = 1;     /* (the Synchronology, P21b) S1's hatch as S2's import carries it */
#endif
  if ((iVar1 != 1) || (iVar1 = x002_flag_test(0x46d), iVar1 != 0)) {
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x941);
  if (iVar1 == 1) {
    x002_flag_set(0x280);
    x022_actor_set_pos(0x46,0x1b00000,0x5b00000);
  }
  x002_cutscene_end();
  return 0;
}

