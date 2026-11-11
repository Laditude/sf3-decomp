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

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F18C ((s32 (*)())FN(0x0605F18C))
#define f_0605F264 ((s32 (*)())FN(0x0605F264))
int f_0605F694(int param_1);

ORIG(0x0605F694) int f_0605F694(int param_1)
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
  (*(code *)0x28c048)(0x9a6,0x9a6);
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
  f_0605F264(1);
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
        x003_msg_window((*(volatile u32 *)0x06060F60) + 4,(int)(*(volatile s16 *)0x06060CB0),0x14,0x81);
        x003_msg_arg_set((u8)(a0),2);
        x003_msg_window((*(volatile u32 *)0x06060F60) + 5,(int)(*(volatile s16 *)0x06060CB0),0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),a1 & 0xff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06060F60) + 6,(int)(*(volatile s16 *)0x06060CB0),0x14,0x81);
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
      f_0605F18C(-pipe_frame[31]);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  uVar10 = 0;
  s1st_sound_cmd(0x101);
  f_0605F1B8(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06060F60) + 3,0x5a,0x14,0x81);
LAB_0605e97a:
  if (pipe_frame[33] == 0) {
    x002_flag_clear(0x22e);
  }
  return uVar10;
}

