/* X1SHOP_T.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FDC8 ((s32 (*)())FN(0x0605FDC8))
void f_0605E080(void);
int f_0605E0DC(void);
int f_0605E128(void);
void f_0605E174(void);
void f_0605E210(void);
void f_0605F03C(int param_1,int param_2);
int f_06061EF4(int param_1,int param_2);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0xc);
  *(undefined2 *)(iVar1 + 0x82) = 0;
  iVar1 = x002_get_unit_record(0xd);
  *(undefined2 *)(iVar1 + 0x82) = 0;
  iVar1 = x002_get_unit_record(0xb);
  *(undefined2 *)(iVar1 + 0x82) = 0;
  x002_cutscene_begin();
  f_0605FDC8(1,0xa22);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0DC) int f_0605E0DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  bank_s1_file_load_wait(0x15d,0x6078000);
  x033_set_class(0x3d,0xc, 0x99a, 0x991);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E128) int f_0605E128(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  bank_s1_file_load_wait(0x15d,0x6078000);
  x033_level_to(0x3e,0x65, 0x9c7, 0x991);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E174) void f_0605E174(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_get_unit_record(0);
  if (*(short *)(iVar1 + 0x2e) != 0) {
    iVar1 = x002_get_unit_record(0);
    *(ushort *)(iVar1 + 0x2e) = *(ushort *)(iVar1 + 0x2e) | 0x4000;
  }
  iVar1 = x002_get_unit_record(2);
  if (*(short *)(iVar1 + 0x2e) != 0) {
    iVar1 = x002_get_unit_record(2);
    *(ushort *)(iVar1 + 0x2e) = *(ushort *)(iVar1 + 0x2e) | 0x4000;
  }
  bank_s1_file_load_wait(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x40,0x71, 0x9f5, 0x991);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E210) void f_0605E210(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = f_06061EF4(2,0xa4c);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0xa50;
    x022_say(0,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F03C) void f_0605F03C(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06062BBC) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06062BBC));
    (*(volatile u32 *)0x06062BBC) = 0;
  }
  (*(volatile u32 *)0x06062BBC) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x994,(*(volatile u32 *)0x06062BBC),0,-1);
  x003_print_msg(0x995,(*(volatile u32 *)0x06062BBC),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06062BBC),8,0xf);
  return;
}

ORIG(0x06061EF4) int f_06061EF4(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s1_file_load_wait(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(0x6061eec,10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_weapon_exp(param_2 + 1, 0xa45);
      break;
    case 2:
      x033_level_to(param_2 + 6,0xa45);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s1_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F010 ((s32 (*)())FN(0x0605F010))
#define f_0605F0E8 ((s32 (*)())FN(0x0605F0E8))
int f_0605F518(int param_1);

ORIG(0x0605F518) int f_0605F518(int param_1)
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
  (*(code *)0x28c048)(0x991,0x991);
  iVar5 = bank_s1_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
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
  f_0605F0E8(1);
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
        x003_msg_window((*(volatile u32 *)0x060632D4) + 4,(int)(*(volatile s16 *)0x06062BB8),0x14,0x81);
        x003_msg_arg_set((u8)(a0),2);
        x003_msg_window((*(volatile u32 *)0x060632D4) + 5,(int)(*(volatile s16 *)0x06062BB8),0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),a1 & 0xff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x060632D4) + 6,(int)(*(volatile s16 *)0x06062BB8),0x14,0x81);
            x003_windows_close_all();
            goto LAB_0605e97a;
          }
          sVar2 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar2);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          bank_s1_x008_tex_free();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar2,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_0605F010(-pipe_frame[31]);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  uVar10 = 0;
  s1st_sound_cmd(0x101);
  f_0605F03C(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x060632D4) + 3,0x5a,0x14,0x81);
LAB_0605e97a:
  if (pipe_frame[33] == 0) {
    x002_flag_clear(0x22e);
  }
  return uVar10;
}

