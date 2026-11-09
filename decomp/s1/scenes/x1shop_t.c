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
  (*(code *)0x2431260)(0x15d,0x6078000);
  x033_set_class(0x3d,0xc, 0x99a, 0x991);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E128) int f_0605E128(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(code *)0x2431260)(0x15d,0x6078000);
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
  (*(code *)0x2431260)(0x15d,0x6078000);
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
  (*(code *)0x2431260)(0x15f,0x6078000);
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
      iVar1 = (*(code *)0x2431270)(2,0);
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

