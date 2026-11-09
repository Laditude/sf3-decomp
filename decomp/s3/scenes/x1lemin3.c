/* X1LEMIN3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E1A4 ((s32 (*)())FN(0x0605E1A4))
#define f_060601C8 ((s32 (*)())FN(0x060601C8))
#define f_06061A3C ((s32 (*)())FN(0x06061A3C))
undefined4 f_0605E0FC(void);
undefined4 f_0605E114(void);
int f_0605E238(void);
void f_0605FA2C(void);
void f_0605FAC8(void);
undefined4 f_0605FBFC(void);

ORIG(0x0605E0FC) undefined4 f_0605E0FC(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06061A3C(0x998);
  return uVar1;
}

ORIG(0x0605E114) undefined4 f_0605E114(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06061A3C(0x999);
  return uVar1;
}

ORIG(0x0605E238) int f_0605E238(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x991;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FA2C) void f_0605FA2C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x96f;
  x022_actors_face_each_other(0x46,(*(volatile u32 *)0x06065790));
  x022_wait(5);
  x022_say(0x46,0x80);
  iVar1 = x022_ask_yes_no((*(volatile u32 *)0x06065790),0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  x022_say(0x46,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FAC8) void f_0605FAC8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97c;
  x022_actors_face_each_other(0x51,(*(volatile u32 *)0x06065790));
  x022_wait(5);
  x022_say(0x51,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x51,-0x8000);
  x022_wait(10);
  s1st_sound_cmd(0x271);
  x022_wait(0x14);
  s1st_sound_cmd(0x271);
  x022_wait(0x14);
  x022_actor_turn_toward(0x51,(*(volatile u32 *)0x06065790));
  x022_wait(5);
  x022_say(0x51,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FBFC) undefined4 f_0605FBFC(void)
{
  x002_cutscene_begin();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    (*(volatile u32 *)0x06065794) = x022_actor_get(0);
    (*(volatile u32 *)0x06065790) = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    (*(volatile u32 *)0x06065794) = x022_actor_get(0x14);
    (*(volatile u32 *)0x06065790) = 0x14;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    (*(volatile u32 *)0x06065794) = x022_actor_get(7);
  }
  (*(volatile u32 *)0x06065790) = 7;
  f_060601C8((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
  s1st_task_add(FN(0x0605FCC4),0x100);
  f_0605E1A4();
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605FFB8(char param_1);

ORIG(0x0605FFB8) void f_0605FFB8(char param_1)
{
  int iVar1;
  int iVar3;
  int lo;
  int hi;

  iVar3 = 0;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x6063af8));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x18);
  if (0xd < (int)param_1 - 1U) return;
  switch(param_1) {
  case 1:
    iVar3 = x022_actor_get(*(int *)0x6063af8);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  case 6: lo = 1; hi = 6; goto range;
  case 7: lo = 7; hi = 11; goto range;
  case 8: lo = 12; hi = 13; goto range;
  case 9: lo = 14; hi = 15; goto range;
  case 10: lo = 16; hi = 17; goto range;
  case 11: lo = 18; hi = 19; goto range;
  case 12: lo = 20; hi = 21; goto range;
  case 13:
    iVar3 = x022_actor_get(*(int *)0x6063b50);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  case 14:
    iVar3 = x022_actor_get(*(int *)0x6063b54);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  default:
    break;
  }
  return;
range:
  iVar3 = lo;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x6063af8));
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 <= hi);
}

