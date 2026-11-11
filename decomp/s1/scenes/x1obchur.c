/* X1OBCHUR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EFB0 ((s32 (*)())FN(0x0605EFB0))
int f_0605E084(void);
undefined4 f_0605E1A0(void);
void f_0605E224(int param_1,int param_2);

ORIG(0x0605E084) int f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,(u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  f_0605EFB0(0x3d,0x9fd);
  (*(code *)0x2431250)(0x158,0x6088000);
  x022_actor_turn_to(0x3d,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1A0) undefined4 f_0605E1A0(void)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 1) {
    x022_set_talk(0x60605c4);
  }
  uVar2 = x002_force_nibble_get(0x38);
  if ((uVar2 & 7) != 0) {
    x022_actor_set_anim(0xe,2);
    x022_actor_run_script(0xe,0x6060400);
  }
  return 0;
}

ORIG(0x0605E224) void f_0605E224(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x0606061C) != 0) {
    x003_window_close_se((*(volatile u32 *)0x0606061C));
    (*(volatile u32 *)0x0606061C) = 0;
  }
  (*(volatile u32 *)0x0606061C) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x96f,(*(volatile u32 *)0x0606061C),0,-1);
  x003_print_msg(0x970,(*(volatile u32 *)0x0606061C),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606061C),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E1F8 ((s32 (*)())FN(0x0605E1F8))
#define f_0605E2D0 ((s32 (*)())FN(0x0605E2D0))
int f_0605E700(int param_1);

ORIG(0x0605E700) int f_0605E700(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0,0601276C=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2,0601276C=0 */  /* X024 church menu is not loaded in the test state (the grid ran its junk bytes); answers -1 (cancel) */
  u32 pipe_frame[35];   /* the stack locals: 124 bytes of member ids, then the shifted price, the full flag, the flag's old state */
  short sVar2;
  int iVar5;
  int iVar6;
  short *psVar8;
  uint a0;
  int iVar9;
  uint a1;
  int uVar10;

  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  pipe_frame[32] = 0;
  pipe_frame[33] = x002_flag_test(0x22e);
  x002_flag_set(0x22e);
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0x96c,0x96c);
  iVar5 = (*(code *)0x2431270)(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        pipe_frame[32] = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_0605E2D0(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    a1 = (uint)*(short *)(iVar9 + iVar5 * 2 + 0x2c);
    a0 = a1 & 0xff;
    pipe_frame[31] = (*(u16 *)x002_item_data((u8)(a0))) >> 2;
    iVar9 = x002_item_data((u8)(a0));
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      uVar10 = x002_give_item(param_1,a1);
      if (uVar10 == -1) {
        if (pipe_frame[32] == 0) {
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06060F38) + 4,(int)(*(volatile s16 *)0x06060618),0x14,0x81);
        x003_msg_arg_set((u8)(a0),2);
        x003_msg_window((*(volatile u32 *)0x06060F38) + 5,(int)(*(volatile s16 *)0x06060618),0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),a1 & 0xff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06060F38) + 6,(int)(*(volatile s16 *)0x06060618),0x14,0x81);
            x003_windows_close_all();
            goto LAB_0605e97a;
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
      f_0605E1F8(-pipe_frame[31]);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  uVar10 = 0;
  s1st_sound_cmd(0x101);
  f_0605E224(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06060F38) + 3,0x5a,0x14,0x81);
LAB_0605e97a:
  if (pipe_frame[33] == 0) {
    x002_flag_clear(0x22e);
  }
  return uVar10;
}

