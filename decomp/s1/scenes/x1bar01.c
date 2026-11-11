/* X1BAR01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EDDC ((s32 (*)())FN(0x0605EDDC))
#define f_0605EE5C ((s32 (*)())FN(0x0605EE5C))
void f_0605E07C(void);
int f_0605E108(void);
int f_0605E188(void);
undefined4 f_0605E208(void);
void f_0605E300(void);

ORIG(0x0605E07C) void f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96f;
    x022_say(0x46,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x971;
    }
    x022_say(0x46,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x993;
    x022_say(0x46,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) int f_0605E108(void)
{
  word wVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0);
  iVar2 = x002_flag_test(0x382);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96e;
    x022_say(0x45,0x80);
    wVar1 = 0x4000;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x992;
    x022_say(0x45,0x80);
    wVar1 = 0x8000;
  }
  x022_actor_turn_to(0x45,(int)(short)wVar1);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E188) int f_0605E188(void)
{
  word wVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0);
  iVar2 = x002_flag_test(0x382);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
    x022_say(0x44,0x80);
    wVar1 = 0xa000;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x991;
    x022_say(0x44,0x80);
    wVar1 = 0x4000;
  }
  x022_actor_turn_to(0x44,(int)(short)wVar1);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E208) undefined4 f_0605E208(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x46);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  x022_actor_set_anim(0x45,2);
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    x022_actor_set_anim(0x3d,2);
    x022_actor_set_anim(0x3e,2);
    x022_actor_set_anim(0x3f,2);
  }
  else {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x4ec0000,0x10f0000);
    x022_actor_set_pos(0x44,0x3cc0000,0xcf0000);
    x022_actor_set_pos(0x46,0x3cc0000,0x14f0000);
    x022_actor_turn_to(0x45,-0x8000);
    x022_actor_turn_to(0x44,0x4000);
    x022_actor_run_script(0x44,0x605ffe8);
    x022_actor_run_script(0x45,0x605ffe8);
  }
  return 0;
}

ORIG(0x0605E300) void f_0605E300(void)
{
  undefined4 pipe_r0;
  
  (*(byte *volatile *)0x060630F0) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x060630F0) & 2) == 0) {
    (*(volatile u32 *)0x060630EC) = 0x29210c;
    (*(volatile u16 *)0x060630E8) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060630EC) = 0x60a000c;
    (*(volatile u16 *)0x060630E8) = (*(volatile s16 *)0x060A0008);
  }
  f_0605EDDC();
  f_0605EE5C(0x605ffb0);
  pipe_r0 = ((s32 (*)())s1st_0CE84)(0x605ffc4);
  return;
}

