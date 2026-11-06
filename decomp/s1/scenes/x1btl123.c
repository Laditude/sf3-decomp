/* X1BTL123.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_print_hex ((s32 (*)())0x0600D2B4)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E680 ((s32 (*)())0x0605E680)
#define f_06060534 ((s32 (*)())0x06060534)
#define f_06061C70 ((s32 (*)())0x06061C70)
void f_0605E258(int param_1);
undefined4 f_0605E268(void);
undefined4 f_0605E468(void);
undefined4 f_0605E4E4(void);
undefined4 f_0605F528(void);
int f_0605F564(short param_1);
int f_0605F670(undefined4 param_1,undefined4 param_2,int param_3);
int f_06061A14(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7);

ORIG(0x0605E258) void f_0605E258(int param_1)
{
  *(short *)(param_1 + 6) = *(short *)(param_1 + 6) - 0x38e;
  return;
}

ORIG(0x0605E268) undefined4 f_0605E268(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x547);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6062058,0x2d0000);
    (*(code *)0x2431260)(0x43d,0x210000);
    x005_sprite_register_sheet(0x210000);
    x002_flag_set(0x131);
    x022_cutscene_start(0x6061fc8);   /* the cutscene's actor table (r4) */
    ((s32 (*)())f_0605E680)();
    x002_flag_set(0x547);
    (*(code *)0x2431250)(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar1 = x002_flag_test(0x131);
    if (iVar1 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

ORIG(0x0605E468) undefined4 f_0605E468(void)
{
  x002_flag_clear(0x502);
  return 0;
}

ORIG(0x0605E4E4) undefined4 f_0605E4E4(void)
{
  f_06060534(0xb3,0x19100000,0x19100000);
  return 0;
}

ORIG(0x0605F528) undefined4 f_0605F528(void)
{
  x002_flag_clear(0x24a);
  x002_flag_clear(0x24b);
  x002_flag_clear(0x24c);
  x002_flag_clear(0x24d);
  return 1;
}

ORIG(0x0605F564) int f_0605F564(short param_1)
{
  byte bVar1;
  int iVar2;
  undefined2 uVar3;
  short sVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  int in_stack_00000008;
  undefined4 in_stack_0000000c;
  
  if (param_1 != 0x80) {
    f_06061C70(0,0);
LAB_0605f658:
    return -1;
  }
  iVar2 = x002_get_unit_record(0x80);
  uVar3 = f_06061C70(1,0);
  switch(uVar3) {
  case 1:
  case 2:
    uVar8 = 5;
    iVar7 = (int)(short)(*(byte *)(iVar2 + 0x7e) - 4);
    uVar6 = (uint)(short)(*(byte *)(iVar2 + 0x7c) - 2);
    uVar5 = 9;
    goto LAB_0605f636;
  case 3:
    uVar8 = 5;
    iVar7 = (int)(short)(*(byte *)(iVar2 + 0x7e) - 4);
    uVar6 = (uint)(short)(*(byte *)(iVar2 + 0x7c) - 2);
    uVar5 = 9;
    goto LAB_0605f636;
  case 4:
    bVar1 = *(byte *)(iVar2 + 0x7e);
    uVar6 = (uint)(short)(*(byte *)(iVar2 + 0x7c) - 1);
    break;
  case 5:
    bVar1 = *(byte *)(iVar2 + 0x7e);
    uVar6 = (uint)*(byte *)(iVar2 + 0x7c);
    break;
  default:
    goto LAB_0605f658;
  }
  uVar8 = 3;
  iVar7 = (int)(short)(bVar1 - 0x1a);
  uVar5 = 0x19;
LAB_0605f636:
  sVar4 = f_06061A14(0x80,uVar6,iVar7,uVar8,uVar5,in_stack_00000008,in_stack_0000000c);
  *(undefined2 *)(in_stack_00000008 + sVar4 * 2) = 0xffff;
  return (int)sVar4;
}

ORIG(0x0605F670) int f_0605F670(undefined4 param_1,undefined4 param_2,int param_3)
{
  int iVar1;
  undefined2 uVar2;
  short sVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  
  iVar1 = x002_get_unit_record(0x80);
  uVar2 = f_06061C70(1,0);
  switch(uVar2) {
  case 1:
  case 2:
    uVar7 = 5;
    iVar6 = (int)(short)(*(byte *)(iVar1 + 0x7e) - 4);
    uVar5 = (uint)(short)(*(byte *)(iVar1 + 0x7c) - 2);
    uVar4 = 9;
    goto LAB_0605f734;
  case 3:
    iVar6 = (int)(short)(*(byte *)(iVar1 + 0x7e) - 0x1a);
    uVar5 = (uint)(short)(*(byte *)(iVar1 + 0x7c) - 2);
    break;
  case 4:
    iVar6 = (int)(short)(*(byte *)(iVar1 + 0x7e) - 0x1a);
    uVar5 = (uint)(short)(*(byte *)(iVar1 + 0x7c) - 1);
    break;
  case 5:
    iVar6 = (int)(short)(*(byte *)(iVar1 + 0x7e) - 0x1a);
    uVar5 = (uint)*(byte *)(iVar1 + 0x7c);
    break;
  default:
    return -1;
  }
  uVar7 = 3;
  uVar4 = 0x19;
LAB_0605f734:
  sVar3 = f_06061A14(0x80,uVar5,iVar6,uVar7,uVar4,param_3,0);
  *(undefined2 *)(param_3 + sVar3 * 2) = 0xffff;
  f_06061C70(0,0);
  return (int)sVar3;
}

ORIG(0x06061A14) int f_06061A14(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7)
{
  int iVar1;
  word pipe_r0;
  int iVar2;
  int a0;
  int a0_00;
  int a0_01;
  int iVar3;
  
  iVar2 = (int)param_2;
  iVar3 = (int)param_3;
  a0_01 = 0;
  if (param_7 != 0) {
    x012_range_clear(param_7);
  }
  x012_occ_clear();
  x012_occ_build((int)param_1,3);
  a0_00 = iVar2;
  if (iVar2 < param_4 + iVar2) {
    do {
      a0 = iVar3;
      if (iVar3 < iVar3 + param_5) {
        do {
          iVar1 = x002_flag_test(0x11e);
          if (iVar1 != 0) {
            iVar1 = s1st_text_cell_addr(10,10);
            s1st_print_hex(a0_00,iVar1);
            s1st_wait_frames(0);
          }
          iVar1 = x002_flag_test(0x11e);
          if (iVar1 != 0) {
            iVar1 = s1st_text_cell_addr(10,0xb);
            s1st_print_hex(a0,iVar1);
            pipe_r0 = ((s32 (*)())s1st_wait_frames)(10);
          }
          iVar1 = x012_occ_get(a0_00,a0);
          pipe_r0 = (word)iVar1;
          if ((pipe_r0 != 0xff) && (pipe_r0 != 0x80)) {
            *(word *)(a0_01 * 2 + param_6) = pipe_r0;
            a0_01 = (int)(short)((short)a0_01 + 1);
          }
          if (param_7 != 0) {
            x012_range_cell_set(param_7,a0_00,a0);
          }
          a0 = (int)(short)((short)a0 + 1);
        } while (a0 < iVar3 + param_5);
      }
      a0_00 = (int)(short)((short)a0_00 + 1);
    } while (a0_00 < iVar2 + param_4);
  }
  x012_occ_clear();
  iVar2 = x002_flag_test(0x11e);
  if (iVar2 != 0) {
    iVar2 = s1st_text_cell_addr(10,0xc);
    s1st_print_hex(a0_01,iVar2);
    s1st_wait_frames(10);
  }
  return a0_01;
}

