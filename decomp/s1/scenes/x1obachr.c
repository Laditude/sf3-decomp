/* X1OBACHR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FF44 ((s32 (*)())FN(0x0605FF44))
#define f_06060148 ((s32 (*)())FN(0x06060148))
void f_0605E080(void);
undefined4 f_0605E1DC(void);
void f_0605F1B8(int param_1,int param_2);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  undefined4 uVar2;
  dword dVar3;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x38c);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x446), iVar1 != 0)) {
    iVar1 = x002_flag_test(0x38c);
    if (iVar1 != 0) {
      x022_actor_turn_toward(0x3d,0);
      x022_wait(10);
      f_06060148(0x3d,0x97e,0x97f);
      goto LAB_0605e0f4;
    }
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    dVar3 = 0x97f;
    uVar2 = 0x3d;
  }
  else {
    x022_actor_turn_toward(0x3e,0);
    x022_wait(10);
    dVar3 = 0xa37;
    uVar2 = 0x3e;
  }
  f_0605FF44(uVar2,dVar3);
LAB_0605e0f4:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1DC) undefined4 f_0605E1DC(void)
{
  int iVar1;
  int a0;
  
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 99) = 0;
  iVar1 = x002_flag_test(0x38c);
  if (iVar1 == 0) {
    x022_set_color_base(-0x40,-0x40,-0x40);
    (*(code *)0x2718428)(0x3d,1);
  }
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 0x5d) = 8;
  iVar1 = x022_actor_get(0x3d);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  x022_actor_run_script(0x3d,0x60602d4);
  iVar1 = x002_flag_test(0x38c);
  if (iVar1 != 0) {
    iVar1 = x002_flag_test(0x446);
    a0 = 0x3d;
    if (iVar1 == 0) goto LAB_0605e264;
  }
  a0 = 0x3e;
LAB_0605e264:
  x022_actor_set_pos(a0,0x10000000,0x10000000);
  return 0;
}

ORIG(0x0605F1B8) void f_0605F1B8(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060CB4) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060CB4));
    (*(volatile u32 *)0x06060CB4) = 0;
  }
  (*(volatile u32 *)0x06060CB4) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9a9,(*(volatile u32 *)0x06060CB4),0,-1);
  x003_print_msg(0x9aa,(*(volatile u32 *)0x06060CB4),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060CB4),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F298 ((s32 (*)())FN(0x0605F298))
#define f_0605F328 ((s32 (*)())FN(0x0605F328))
#undef f_06060148
void f_06060148(int param_1,int param_2,int param_3);

ORIG(0x06060148) void f_06060148(int param_1,int param_2,int param_3)
{
  int iVar1;
  int iVar2;
  code *pcVar3;
  
  (*(volatile u32 *)0x06060F48) = param_3 + 1;
  (*(volatile u32 *)0x06060F4C) = param_3 + 7;
  (*(volatile u32 *)0x06060F54) = param_3 + 9;
  (*(volatile u32 *)0x06060F50) = param_3 + 0xd;
  (*(volatile u32 *)0x06060F60) = param_3 + 0x11;
  (*(volatile u32 *)0x06060F5C) = param_3 + 0x18;
  (*(volatile u32 *)0x06060F58) = (*(volatile u32 *)0x06060F44);
  (*(volatile u32 *)0x06060F44) = param_1;
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  f_0605F298();
  iVar1 = x002_flag_test(0x128);
  if (iVar1 != 0) {
    iVar1 = x002_get_unit_record(0xc);
    *(undefined2 *)(iVar1 + 0x82) = 0;
    iVar1 = x002_get_unit_record(0xe);
    *(undefined2 *)(iVar1 + 0x82) = 0;
  }
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = (*(code *)0x28c000)();
    x003_windows_close_all();
    switch(iVar1) {
    case 0:
      pcVar3 = (code *)FN(0x0605F454);
      break;
    case 1:
      pcVar3 = (code *)FN(0x0605F9D0);
      break;
    case 2:
      pcVar3 = (code *)FN(0x0605FCE4);
      break;
    case 3:
      iVar2 = f_0605F328();
      x003_windows_close_all();
      if (iVar2 != -1) goto switchD_060601f0_default;
      goto LAB_06060258;
    case -1:
      x003_windows_close_all();
      x003_msg_window((*(volatile u32 *)0x06060F48) + 5,0x5a,0x14,0x81);
LAB_06060258:
      s1st_load_wait();
      x022_portrait_close((*(volatile u32 *)0x06060F44));
      return;
    default:
      goto switchD_060601f0_default;
    }
    (*pcVar3)();
switchD_060601f0_default:
    x003_msg_window((*(volatile u32 *)0x06060F48) + 4,0x5a,0x14,0x81);
    if (iVar1 == 3) {
      s1st_load_wait();
    }
  } while( true );
}

