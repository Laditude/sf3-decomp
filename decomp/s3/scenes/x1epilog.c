/* X1EPILOG.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())0x06005544)
#define s1st_load_at ((s32 (*)())0x06012510)
void f_0605E06C(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5, int param_6,ushort param_7);
void f_0605E130(int param_1,int param_2);
void f_0605E144(void);
void f_0605E328(void);
void f_0605E418(void);
void f_0605E480(void);
void f_0605E4E8(void);

ORIG(0x0605E06C) void f_0605E06C(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5, int param_6,ushort param_7)
{
  short sVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  *param_1 = 2;
  param_1[1] = 0;
  param_1[2] = param_7 | 0xa8;
  param_1[3] = 0;
  if (param_6 < 0) {
    param_6 = param_6 + 7;
  }
  param_1[4] = (short)(param_6 >> 3);
  uVar2 = param_4;
  if ((int)param_4 < 0) {
    uVar2 = param_4 + 7;
  }
  param_1[5] = (ushort)(((int)uVar2 >> 3) << 8) | (ushort)param_5;
  sVar3 = (short)((int)(param_4 + ((param_4 & 0x80000000) != 0)) >> 1);
  sVar4 = param_2 - sVar3;
  param_1[6] = sVar4;
  sVar1 = (short)((int)(param_5 + ((param_5 & 0x80000000) != 0)) >> 1);
  sVar5 = param_3 - sVar1;
  param_1[7] = sVar5;
  sVar3 = sVar3 + param_2;
  param_1[8] = sVar3;
  param_1[9] = sVar5;
  param_1[10] = sVar3;
  param_3 = param_3 + sVar1;
  param_1[0xb] = param_3;
  param_1[0xc] = sVar4;
  param_1[0xd] = param_3;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  return;
}

ORIG(0x0605E130) void f_0605E130(int param_1,int param_2)
{
  if (param_2 < 0) {
    param_2 = param_2 + 7;
  }
  *(short *)(param_1 + 8) = (short)(param_2 >> 3);
  return;
}

ORIG(0x0605E144) void f_0605E144(void)
{
  if ((*(volatile u32 *)0x0605FFE4) != 0) {
    s1st_05544(0x605ff4c,(*(volatile u32 *)0x06023A18) + 0xa0000);
  }
  return;
}

ORIG(0x0605E328) void f_0605E328(void)
{
  (*(volatile u32 *)0x0605FFEC) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0605FFE0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x0605FFEC),0x140,0xe0,1,0,0x40);
  (*(volatile u32 *)0x0605FFE8) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0605FFF0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x0605FFE8),0x140,0xe0,1,0,0x40);
  if ((*(volatile u32 *)0x0605FFE0) == 0) {
    s1st_debug_print(0x605e314,10,0xb);
  }
  else {
    s1st_load_at(0xc1,(*(volatile u32 *)0x0605FFE0),0,0x46000);
  }
  (*(volatile u32 *)0x0605FFE4) = 0;
  f_0605E06C(0x605ff4c,0,0,0x140,0xe0,(*(volatile u32 *)0x0605FFE0),0);
  s1st_task_add(0x605e144,0x100);
  return;
}

ORIG(0x0605E418) void f_0605E418(void)
{
  int iVar1;
  
  s1st_set_sys_byte(-7,0x1f);
  iVar1 = 0;
  f_0605E130(0x605ff4c,(*(volatile u32 *)0x0605FFE0));
  (*(volatile u32 *)0x0605FFE4) = 1;
  s1st_wait_frames(1);
  do {
    s1st_set_sys_byte(-7,0x1fU - iVar1 & 0xffff);
    s1st_wait_frames(2);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x18);
  return;
}

ORIG(0x0605E480) void f_0605E480(void)
{
  int iVar1;
  
  s1st_set_sys_byte(-7,0x1f);
  iVar1 = 0;
  f_0605E130(0x605ff4c,(*(volatile u32 *)0x0605FFF0));
  (*(volatile u32 *)0x0605FFE4) = 1;
  s1st_wait_frames(1);
  do {
    s1st_set_sys_byte(-7,0x1fU - iVar1 & 0xffff);
    s1st_wait_frames(2);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x18);
  return;
}

ORIG(0x0605E4E8) void f_0605E4E8(void)
{
  int iVar1;
  
  iVar1 = 0;
  do {
    s1st_set_sys_byte(-7,iVar1 + 8U & 0xffff);
    s1st_wait_frames(2);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x18);
  (*(volatile u32 *)0x0605FFE4) = 0;
  return;
}

