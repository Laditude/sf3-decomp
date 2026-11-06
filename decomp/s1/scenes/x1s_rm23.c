/* X1S_RM23.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E080(void);
int f_0605E164(void);
undefined4 f_0605E254(void);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    x022_actor_turn_toward(0x3f,0);
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    iVar1 = x002_flag_test(0x436);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x975;
      x022_say(0x3f,0x80);
      x022_wait(10);
      iVar1 = x022_ask_yes_no(0,0);
      if (iVar1 == 0) {
        iVar1 = x022_give_item_force(0x4a,0x978);
        if (iVar1 != -1) {
          x002_flag_set(0x436);
          goto LAB_0605e116;
        }
        (*(volatile u32 *)0x06023B04) = 0x976;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x977;
      }
      x022_say(0x3f,0x80);
      goto LAB_0605e116;
    }
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  x022_say(0x3f,0x80);
LAB_0605e116:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E164) int f_0605E164(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0);
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,-0x8000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E254) undefined4 f_0605E254(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    iVar1 = x022_actor_get(0x40);
    *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  }
  else {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    x022_actor_run_script(0x3f,0x605faa0);
  }
  return 0;
}

