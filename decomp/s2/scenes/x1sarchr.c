/* X1SARCHR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FEF8 ((s32 (*)())FN(0x0605FEF8))
#define f_0605FF70 ((s32 (*)())FN(0x0605FF70))
void f_0605E0B4(void);
void f_0605E194(int param_1,int param_2);

ORIG(0x0605E0B4) void f_0605E0B4(void)
{
  x002_prefetch_exit(1);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0605FEF8(0x2d,0x60611e4);
  f_0605FEF8(0x2c,0x6061244);
  f_0605FF70(0x2c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6a80000,0x51c0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E194) void f_0605E194(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x0606064C) != 0) {
    x003_window_close_se((*(volatile u32 *)0x0606064C));
    (*(volatile u32 *)0x0606064C) = 0;
  }
  (*(volatile u32 *)0x0606064C) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9ac,(*(volatile u32 *)0x0606064C),0,-1);
  x003_print_msg(0x9ad,(*(volatile u32 *)0x0606064C),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606064C),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E168 ((s32 (*)())FN(0x0605E168))
#define f_0605E240 ((s32 (*)())FN(0x0605E240))
#define f_0605EF1C ((s32 (*)())FN(0x0605EF1C))
int f_0605E06C(void);
void f_0605E668(int param_1);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,060701F8=0,0605EF1C=0 --nargs 060701F8=2,0605EF1C=2 */  /* cutscene begin/end, the actor turn and the cutscene child answer 0; only the calls and their arguments are compared */
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  f_0605EF1C(0x3d,0xa3a);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E668) void f_0605E668(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0 --steps 500 */  /* X024 church menu is not loaded in the test state; answers -1 (cancel); the original never returns here and the two stop at different loop positions at the default limit */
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
  (*(code *)0x28c048)(0x9a9,0x9a9);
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
  f_0605E240(1);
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
          x003_msg_window((*(volatile u32 *)0x0606133C) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x0606133C) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605E168(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x0606133C) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x0606133C) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x0606133C) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return;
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
      f_0605E168(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E194(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x0606133C) + 3,0x57,0x14,0x81);
  return;
}

