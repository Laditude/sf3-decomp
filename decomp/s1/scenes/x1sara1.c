/* X1SARA1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E0A4(word param_1);
void f_0605E108(void);
void f_0605E1AC(void);
void f_0605E218(void);
int f_0605E404(void);
int f_0605E890(void);
undefined4 f_0605E990(void);

ORIG(0x0605E0A4) void f_0605E0A4(word param_1)
{
  if (param_1 == 0xde) {
    x002_cutscene_begin();
    x022_actor_turn_toward(0x43,0);
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_say(0x43,0x80);
    x022_actor_turn_to(0x43,0x6000);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0);
  (*(volatile u32 *)0x06023B04) = 0x967;
  x022_say(0x3e,0x80);
  x022_actor_run_script(0x3e,0x60606fc);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x969;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96a;
  }
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1AC) void f_0605E1AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0);
  (*(volatile u32 *)0x06023B04) = 0x96f;
  x022_say(0x43,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  x022_say(0x43,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E218) void f_0605E218(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0);
  (*(volatile u32 *)0x06023B04) = 0x973;
  x022_say(0x44,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E404) int f_0605E404(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9b8;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E890) int f_0605E890(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9b8;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E990) undefined4 f_0605E990(void)
{
  x022_actor_set_anim(0x3f,2);
  x022_actor_set_anim(0x40,2);
  x022_actor_set_anim(0x41,2);
  x022_actor_set_anim(0x46,2);
  return 0;
}

