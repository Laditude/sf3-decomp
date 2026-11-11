/* X1STACH.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define f_0605FD60 ((s32 (*)())FN(0x0605FD60))
undefined4 f_0605E160(void);
void f_0605E218(int param_1,int param_2);

ORIG(0x0605E160) undefined4 f_0605E160(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xb) {
    x002_cutscene_begin();
    x022_cutscene_start(0x606141c);
    x022_set_talk(0x60614b8);
    x002_cutscene_end();
    x006_light_tint(-10,-10,-7);
    f_0605FD60(1,0x28,2,8);
    f_0605FD60(1,0x27,2,8);
    f_0605FD60(1,0x26,2,8);
    f_0605FD60(1,0x25,2,8);
  }
  return 0;
}

ORIG(0x0605E218) void f_0605E218(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x060614F4) != 0) {
    x003_window_close_se((*(volatile u32 *)0x060614F4));
    (*(volatile u32 *)0x060614F4) = 0;
  }
  (*(volatile u32 *)0x060614F4) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x98b,(*(volatile u32 *)0x060614F4),0,-1);
  x003_print_msg(0x98c,(*(volatile u32 *)0x060614F4),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x060614F4),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E1EC ((s32 (*)())FN(0x0605E1EC))
#define f_0605E2C4 ((s32 (*)())FN(0x0605E2C4))
#define f_0605EFA0 ((s32 (*)())FN(0x0605EFA0))
int f_0605E074(void);
int f_0605E6EC(int param_1);

ORIG(0x0605E074) int f_0605E074(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,0605EFA0=0 --nargs 0602A330=0,0602A33C=0,0605EFA0=2 */  /* wait-loop cutscene: the child dialogue function is stubbed (its own C is tested on its own), so the call and its arguments are compared */
  int iVar1;
  
  x002_cutscene_begin();
  f_0605EFA0(0x3d,0xa19);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E6EC) int f_0605E6EC(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0,0601276C=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2,0601276C=0 */  /* X024 church menu is not loaded in the test state; answers -1 (cancel) */
  u32 pipe_frame[34];   /* the stack locals at Ghidra's offsets */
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
  (*(code *)0x28c048)(0x988,0x988);
  iVar5 = (*(code *)0x2431230)(0,((short *)((u8 *)pipe_frame + 0x0)));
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
  f_0605E2C4(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = a1 & 0x1ff;
    puVar7 = (ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)0x06062428) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x06062428) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605E1EC(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06062428) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x06062428) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,a1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06062428) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return -1;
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
      f_0605E1EC(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E218(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06062428) + 3,0x57,0x14,0x81);
  return 0;
}

