/* X1FNJIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define f_0605E3A4 ((s32 (*)())FN(0x0605E3A4))
#define f_0605E600 ((s32 (*)())FN(0x0605E600))
#define f_0605F3F8 ((s32 (*)())FN(0x0605F3F8))
#define f_0605F490 ((s32 (*)())FN(0x0605F490))
#define f_0605F508 ((s32 (*)())FN(0x0605F508))
#define f_0605F9B0 ((s32 (*)())FN(0x0605F9B0))
#define f_0605FC28 ((s32 (*)())FN(0x0605FC28))
int f_0605E074(void);
undefined4 f_0605E138(void);
void f_0605E1A4(void);
void f_0605E3CC(undefined4 param_1,undefined4 param_2,char param_3,int param_4,int param_5, short param_6,undefined2 param_7);
int f_0605E504(void);
int f_0605E57C(void);

ORIG(0x0605E074) int f_0605E074(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0x14);
  iVar1 = f_0605FC28(0x3d,0x995);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06060C04);
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E138) undefined4 f_0605E138(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06062528) = 0;
    s1st_task_add(FN(0x0605E674),0x100);
  }
  x022_set_talk(0x6060e98);
  f_0605E3A4((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
  f_0605F9B0(0x6060c68);
  return 0;
}

ORIG(0x0605E1A4) void f_0605E1A4(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6062478;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  (*(volatile u8 *)0x06062486) = 1;
  (*(volatile s16 *)0x06062474) = 4;
  (*(volatile s16 *)0x06062470) = 4;
  (*(volatile s16 *)0x06062476) = -1;
  (*(volatile s16 *)0x06062472) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6062478);
      if (*pcVar4 == '\0') {
        cVar3 = -0x24;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06062470)) {
          (*(volatile s16 *)0x06062470) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06062472) < iVar7) {
          (*(volatile s16 *)0x06062472) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06062474)) {
          (*(volatile s16 *)0x06062474) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06062476) < iVar5) {
          (*(volatile s16 *)0x06062476) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06062470) == 4) {
    (*(volatile s16 *)0x06062474) = 0;
    (*(volatile s16 *)0x06062470) = 0;
    (*(volatile s16 *)0x06062476) = 0x800;
    (*(volatile s16 *)0x06062472) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06062470) = (*(volatile s16 *)0x06062470) * 0x200;
    (*(volatile s16 *)0x06062472) = ((*(volatile s16 *)0x06062472) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06062476);
    (*(volatile s16 *)0x06062476) = (4 - (*(volatile s16 *)0x06062474)) * 0x200;
    (*(volatile s16 *)0x06062474) = sVar1 * 0x200;
    s1st_0CE84(0x6062478);
  }
  return;
}

ORIG(0x0605E3CC) void f_0605E3CC(undefined4 param_1,undefined4 param_2,char param_3,int param_4,int param_5, short param_6,undefined2 param_7)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  f_0605F490(param_1,param_2);
  f_0605F508(param_1);
  iVar2 = f_0605F3F8(param_1);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605E34C));
  f_0605E3A4((s8)((int)param_3));
  x022_actor_set_pos(0x14,param_4 << 0x10,param_5 << 0x10);
  x022_actor_turn_to(0x14,(s16)((int)param_6));
  f_0605E600();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = param_7;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E504) int f_0605E504(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_wait(10);
  x022_camera_wait();
  (*(volatile u32 *)0x06023AF4) = 0xf;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E57C) int f_0605E57C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20a);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605E3CC)(0x100,0x6062138,1,0x6f0,0x96,0xffff8000,0xffff8000);
  }
  return iVar1;
}

