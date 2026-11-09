/* X1DAM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF70 ((s32 (*)())FN(0x0605EF70))
#define f_0605EFF0 ((s32 (*)())FN(0x0605EFF0))
undefined4 f_0605E08C(void);
void f_0605E0C0(void);
void f_0605E3C0(void);

ORIG(0x0605E08C) undefined4 f_0605E08C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x39b);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39c), iVar1 == 0)) {
    f_0605E0C0();
  }
  return 0;
}

ORIG(0x0605E0C0) void f_0605E0C0(void)
{
  short sVar1;
  undefined2 *puVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  
  x002_cutscene_begin();
  psVar7 = (short *)0x6060b20;
  (*(code *)0x2431270)(2,0x6060b20);
  iVar4 = 0;
  iVar5 = 0;
  psVar3 = (short *)0x60600a4;
  do {
    sVar1 = *psVar7;
    if ((sVar1 == -1) || (2 < iVar4)) break;
    if (sVar1 != 0x13) {
      *psVar3 = sVar1;
      psVar3 = psVar3 + 2;
      iVar4 = iVar4 + 1;
    }
    iVar5 = iVar5 + 1;
    psVar7 = psVar7 + 1;
  } while (iVar5 < 0x3c);
  *(undefined2 *)(iVar4 * 4 + 0x60600a4) = 0xffff;
  iVar4 = 0;
  if (iVar5 < 0x3c) {
    psVar3 = (short *)(iVar5 * 2 + 0x6060b20);
    psVar7 = (short *)0x60600b6;
    do {
      sVar1 = *psVar3;
      if ((sVar1 == -1) || (4 < iVar4)) break;
      if (sVar1 != 0x13) {
        *psVar7 = sVar1;
        psVar7 = psVar7 + 2;
        iVar4 = iVar4 + 1;
      }
      iVar5 = iVar5 + 1;
      psVar3 = psVar3 + 1;
    } while (iVar5 < 0x3c);
  }
  *(undefined2 *)(iVar4 * 4 + 0x60600b6) = 0xffff;
  iVar5 = 0;
  iVar6 = 0;
  psVar3 = (short *)0x6060b20;
  iVar4 = 0x120;
  do {
    sVar1 = *psVar3;
    if ((sVar1 == -1) || (7 < iVar5)) break;
    if ((sVar1 != 0x13) && (sVar1 < 0x3c)) {
      *(short *)(iVar4 + 0x605fe70) = sVar1;
      iVar4 = iVar4 + 0x18;
      iVar5 = iVar5 + 1;
    }
    iVar6 = iVar6 + 1;
    psVar3 = psVar3 + 1;
  } while (iVar6 < 0x3c);
  x022_load_char_sprites(0x60600a4,0x2d0000);
  x022_load_char_sprites(0x60600b6,0x248000);
  s1st_load_wait();
  x022_cutscene_start(0x605fe70);
  (*(volatile u32 *)0x06023B04) = 0x98d;
  x022_actor_set_pos(0,0x2d00000,0x6500000);
  iVar4 = x022_actor_get(0);
  *(undefined1 *)(iVar4 + 0x5c) = 0;
  x022_camera_follow(0x13,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_set_speed(0xc0000,0x60000);
  iVar4 = x022_actor_get(0x13);
  *(undefined1 *)(iVar4 + 0x5d) = 5;
  iVar4 = x022_actor_get(0x13);
  *(dword *)(iVar4 + 0x10) = *(int *)(iVar4 + 0x10) - 0x140000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_turn_to(0x13,-0x4000);
  x022_wait(0xf);
  x022_actor_turn_to(0x13,-0x8000);
  x022_wait(0xf);
  x022_actor_turn_to(0x13,-0x6000);
  x022_wait(0x1e);
  x022_actor_boing(0x13,2);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  x022_wait(0x1e);
  x022_camera_follow(0x3d,1);
  x022_camera_wait();
  x022_camera_wait();
  x022_camera_wait();
  x022_wait(0xf);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_camera_follow(0x13,1);
  x022_wait(0x1e);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_wait();
  x022_camera_wait();
  x022_camera_wait();
  x022_wait(0xf);
  x022_say(0x13,0x80);
  x022_actor_turn_to(0x13,0x2000);
  x022_say(0x13,0x80);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C0) void f_0605E3C0(void)
{
  int iVar1;
  
  (*(char *volatile *)0x06062CE8) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06062CE8) & 2U) == 0) || (((int)*(*(char *volatile *)0x06062CE8) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06062CE4) = 0x29210c;
    (*(volatile u16 *)0x06062CDC) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062CE4) = 0x60a000c;
    (*(volatile u16 *)0x06062CDC) = (*(volatile s16 *)0x060A0008);
  }
  f_0605EF70();
  f_0605EFF0(0x6060144);
  x002_flag_clear(0x2a0);
  x002_flag_clear(0x2a1);
  x002_flag_clear(0x2a2);
  x002_flag_clear(0x2a3);
  x002_flag_clear(0x2a4);
  x002_flag_clear(0x2a5);
  s1st_wait_frames(1);
  x002_flag_set(0x2a1);
  x002_flag_set(0x2a2);
  x002_flag_set(0x2a3);
  x002_flag_set(0x2a4);
  (*(volatile u32 *)0x06062CE0) = x005_obj_alloc();
  if ((*(volatile u32 *)0x06062CE0) != 0) {
    *(undefined1 *)((*(volatile u32 *)0x06062CE0) + 0x5d) = 3;
    iVar1 = (*(volatile u32 *)0x06062CE0);
    *(dword *)((*(volatile u32 *)0x06062CE0) + 0x18) = 0x100000;
    *(undefined1 *)(iVar1 + 0x5c) = 2;
    iVar1 = (*(volatile u32 *)0x06062CE0);
    *(dword *)((*(volatile u32 *)0x06062CE0) + 0x58) = 0x6060120;
    *(dword *)(iVar1 + 0x1c) = 0x10000;
    *(dword *)(iVar1 + 0x20) = 0x10000;
    *(dword *)(iVar1 + 0x24) = 0x10000;
    *(undefined2 *)(iVar1 + 6) = 0;
    *(undefined2 *)(iVar1 + 8) = 0;
    *(undefined2 *)(iVar1 + 10) = 0;
    x005_obj_set_script(iVar1,0x606016c);
  }
  return;
}

