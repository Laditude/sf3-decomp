/* X1MAYA_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0605E144 ((s32 (*)())FN(0x0605E144))
#define f_0605FFC8 ((s32 (*)())FN(0x0605FFC8))
void f_0605E098(int param_1,int param_2);
undefined4 f_0605E56C(int param_1);
undefined4 f_0605F36C(void);

ORIG(0x0605E098) void f_0605E098(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06062028) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06062028));
    (*(volatile u32 *)0x06062028) = 0;
  }
  (*(volatile u32 *)0x06062028) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9f8,(*(volatile u32 *)0x06062028),0,-1);
  x003_print_msg(0x9f9,(*(volatile u32 *)0x06062028),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06062028),8,0xf);
  return;
}

ORIG(0x0605E56C) undefined4 f_0605E56C(int param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar4 = false;
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0x9f5,0x9f5);
  iVar5 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar4 = true;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_0605E144(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)0x060631C4) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x060631C4) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605E06C(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x060631C4) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x060631C4) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x060631C4) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return 0xffffffff;
          }
          sVar3 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar3);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          x008_texts_free();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar3,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_0605E06C(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E098(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x060631C4) + 3,0x57,0x14,0x81);
  return 0;
}

ORIG(0x0605F36C) undefined4 f_0605F36C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x3e2);
  if (iVar1 == 0) {
    iVar1 = 0;
    x002_cutscene_begin();
    do {
      x022_actor_set_pos(iVar1 + 0x3e,0x10000000,0x10000000);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
    x006_light_tint(-10,-10,-7);
    f_0605FFC8(1,0x28,2,8);
    f_0605FFC8(1,0x27,2,8);
    f_0605FFC8(1,0x26,2,8);
    f_0605FFC8(1,0x25,2,8);
    x002_cutscene_end();
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F028 ((s32 (*)())FN(0x0605F028))
int f_0605F280(void);

ORIG(0x0605F280) int f_0605F280(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F028(0x3d,0x9fe);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

