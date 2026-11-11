/* X1CHUR01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0606017C ((s32 (*)())FN(0x0606017C))
void f_0605E088(void);
void f_0605E180(void);
void f_0605E20C(void);
void f_0605E298(void);
void f_0605E358(void);
undefined4 f_0605E490(void);

ORIG(0x0605E088) void f_0605E088(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,(u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  iVar1 = x022_actor_get(0x3d);
  if (*(short *)(iVar1 + 8) + -0x4000 < 0) {
    iVar1 = x022_actor_get(0x3d);
    iVar1 = 0x4000 - *(short *)(iVar1 + 8);
  }
  else {
    iVar1 = x022_actor_get(0x3d);
    iVar1 = *(short *)(iVar1 + 8) + -0x4000;
  }
  if (iVar1 < 0x2001) {
    f_0606017C(0x3d,0xa08);
  }
  else {
    iVar1 = x002_flag_test(0x382);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x430);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x966;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x96c;
      }
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x971;
    }
    x022_say(0x3d,0x80);
  }
  x022_actor_turn_to(0x3d,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E180) void f_0605E180(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,0);
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x430);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x96a;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x96f;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  x022_say(0x40,0x80);
  x022_actor_turn_to(0x40,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E20C) void f_0605E20C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0);
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x430);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x96b;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x970;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x41,0x80);
  x022_actor_turn_to(0x41,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E298) void f_0605E298(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x430);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x967;
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_boing(0x3e,1);
    x022_actor_turn_toward(0x3e,0);
    x022_wait(10);
    x022_say(0x3e,0x80);
  }
  else {
    x022_actor_turn_toward(0x3e,0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x96d;
    x022_say(0x3e,0x80);
  }
  x022_wait(10);
  x022_actor_turn_to(0x3e,-0x4000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E358) void f_0605E358(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x430);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x969;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3f,-0x4000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E490) undefined4 f_0605E490(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x382);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F3C4 ((s32 (*)())FN(0x0605F3C4))
#define f_0605F3F0 ((s32 (*)())FN(0x0605F3F0))
#define f_0605F49C ((s32 (*)())FN(0x0605F49C))
void f_0605F8CC(int param_1);

ORIG(0x0605F8CC) void f_0605F8CC(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2 */  /* X024 church menu is not loaded in the test state; answers -1 (cancel) */
  u32 pipe_frame[35];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  short sVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  uint a0;
  int iVar9;
  uint a1;
  undefined4 uVar10;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar3 = false;
  iVar4 = x002_flag_test(0x22e);
  x002_flag_set(0x22e);
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0x977,0x977);
  iVar5 = (*(code *)0x2431270)(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar3 = true;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_0605F49C(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    a1 = (uint)*(short *)(iVar9 + iVar5 * 2 + 0x2c);
    a0 = a1 & 0xff;
    puVar7 = (ushort *)x002_item_data((u8)(a0));
    uVar1 = *puVar7;
    iVar9 = x002_item_data((u8)(a0));
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar3) {
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06061018) + 4,(int)(*(volatile s16 *)0x06060D60),0x14,0x81);
        x003_msg_arg_set((u8)(a0),2);
        x003_msg_window((*(volatile u32 *)0x06061018) + 5,(int)(*(volatile s16 *)0x06060D60),0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),a1 & 0xff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06061018) + 6,(int)(*(volatile s16 *)0x06060D60),0x14,0x81);
            x003_windows_close_all();
            uVar10 = 0xffffffff;
            goto LAB_0605fb26;
          }
          sVar2 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar2);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          (*(code *)0x2718098)();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar2,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_0605F3C4(-(uint)(uVar1 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  uVar10 = 0;
  s1st_sound_cmd(0x101);
  f_0605F3F0(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06061018) + 3,0x5a,0x14,0x81);
LAB_0605fb26:
  if (iVar4 == 0) {
    x002_flag_clear(0x22e);
  }
  return;
}

