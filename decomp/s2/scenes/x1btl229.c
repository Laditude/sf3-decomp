/* X1BTL229.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_print_hex ((s32 (*)())0x0600D2B4)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define f_0605E858 ((s32 (*)())0x0605E858)
#define f_0605EA3C ((s32 (*)())0x0605EA3C)
#define f_0605EAC0 ((s32 (*)())0x0605EAC0)
#define f_0605EC0C ((s32 (*)())0x0605EC0C)
#define f_0605EC58 ((s32 (*)())0x0605EC58)
#define f_060617A8 ((s32 (*)())0x060617A8)
undefined4 f_0605E1F0(void);
undefined4 f_0605E220(void);
void f_0605E2A0(int param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E300(int param_1);
undefined4 f_0605E4FC(void);
undefined4 f_0605E528(void);
undefined4 f_0605E5C0(void);
undefined1 f_0605E6B8(int param_1);
byte f_0605E6F0(uint param_1);
void f_0605E714(void);
void f_0605E7CC(void);
undefined1 f_0606139C(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
undefined4 f_06061628(void);
void f_06061668(void);
void f_06061850(void);
uint f_06061A10(short param_1);
int f_060646A0(void);

ORIG(0x0605E1F0) undefined4 f_0605E1F0(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0x8b);
  *(undefined1 *)(iVar1 + 0xa5) = 1;
  iVar1 = x002_get_unit_record(0x81);
  *(undefined1 *)(iVar1 + 0xa5) = 1;
  return 0;
}

ORIG(0x0605E220) undefined4 f_0605E220(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2d0);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x210);
    if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x212), iVar1 == 0)) {
      iVar1 = x002_get_unit_record(0x8b);
      *(undefined1 *)(iVar1 + 0xa5) = 1;
      iVar1 = x002_get_unit_record(0x81);
      *(undefined1 *)(iVar1 + 0xa5) = 1;
    }
    else {
      ((s32 (*)())f_0605E858)();
      iVar1 = x002_get_unit_record(0x81);
      *(undefined1 *)(iVar1 + 0xa5) = 0;
      iVar1 = x002_get_unit_record(0x81);
      *(undefined1 *)(iVar1 + 0x97) = 1;
    }
  }
  return 0;
}

ORIG(0x0605E2A0) void f_0605E2A0(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(param_1);
  if ((*(short *)(iVar1 + 0x82) == 0) && (*(char *)(iVar1 + 0x99) != '\0')) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = param_2;
    x012_e19(param_1,0x80,param_3,param_4);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E300) undefined4 f_0605E300(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = x002_get_unit_record(9);
  iVar2 = x002_get_unit_record(0x80);
  if (((param_1 == 9) && (*(char *)(iVar1 + 0x97) != '\0')) &&
     (iVar3 = x002_flag_test(0x970), iVar3 != 0)) {
    iVar3 = (uint)*(byte *)(iVar1 + 0x7c) - (uint)*(byte *)(iVar2 + 0x7c);
    if (iVar3 < 0) {
      iVar3 = (uint)*(byte *)(iVar2 + 0x7c) - (uint)*(byte *)(iVar1 + 0x7c);
    }
    iVar4 = (uint)*(byte *)(iVar1 + 0x7e) - (uint)*(byte *)(iVar2 + 0x7e);
    if (iVar4 < 0) {
      iVar4 = (uint)*(byte *)(iVar2 + 0x7e) - (uint)*(byte *)(iVar1 + 0x7e);
    }
    if (iVar3 + iVar4 == 1) {
      ((s32 (*)())f_0605EA3C)();
      x002_flag_set(0x2d1);
    }
  }
  iVar1 = x002_get_unit_record(9);
  if ((*(short *)(iVar1 + 0x82) == 0) && (*(char *)(iVar1 + 0x99) != '\0')) {
    if (*(char *)(iVar1 + 0x97) == '\0') {
      ((s32 (*)())f_0605EAC0)();
    }
    else {
      ((s32 (*)())f_0605E2A0)(9,0xa98);
    }
  }
  iVar1 = x002_get_unit_record(0x80);
  if ((*(short *)(iVar1 + 0x82) == 0) && (*(char *)(iVar1 + 0x99) != '\0')) {
    *(char *)(iVar1 + 0x99) = '\0';
    iVar1 = x002_get_unit_record(0x13);
    if (*(short *)(iVar1 + 0x82) != 0) {
      ((s32 (*)())f_0605EC0C)();
    }
  }
  iVar1 = x002_get_unit_record(0x13);
  if ((*(short *)(iVar1 + 0x82) == 0) && (*(char *)(iVar1 + 0x99) != '\0')) {
    *(char *)(iVar1 + 0x99) = '\0';
    ((s32 (*)())f_0605EC58)();
  }
  ((s32 (*)())f_0605E2A0)(2,0xa89);
  ((s32 (*)())f_0605E2A0)(3,0xa8a);
  ((s32 (*)())f_0605E2A0)(4,0xa8b);
  ((s32 (*)())f_0605E2A0)(5,0xa8c);
  ((s32 (*)())f_0605E2A0)(6,0xa8d);
  ((s32 (*)())f_0605E2A0)(8,0xa8e);
  ((s32 (*)())f_0605E2A0)(10,0xa8f);
  ((s32 (*)())f_0605E2A0)(0xb,0xa90);
  ((s32 (*)())f_0605E2A0)(0xc,0xa91);
  ((s32 (*)())f_0605E2A0)(0xd,0xa92);
  ((s32 (*)())f_0605E2A0)(0xe,0xa93);
  ((s32 (*)())f_0605E2A0)(0xf,0xa94);
  ((s32 (*)())f_0605E2A0)(0x10,0xa95);
  ((s32 (*)())f_0605E2A0)(0x11,0xa96);
  ((s32 (*)())f_0605E2A0)(0x12,0xa97);
  return 0;
}

ORIG(0x0605E4FC) undefined4 f_0605E4FC(void)
{
  f_0605E7CC();
  x002_flag_clear(0x970);
  x002_flag_clear(0x971);
  return 0;
}

ORIG(0x0605E528) undefined4 f_0605E528(void)
{
  f_0605E7CC();
  x002_flag_clear(0x970);
  x002_flag_clear(0x971);
  return 0;
}

ORIG(0x0605E5C0) undefined4 f_0605E5C0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = x002_get_unit_record(0x80);
  iVar2 = x007_unit_obj(0x80);
  iVar3 = x007_unit_obj(0x3d);
  if ((*(short *)(iVar1 + 0x82) == 0) && (iVar3 != 0)) {
    *(undefined4 *)(iVar3 + 0x28) = 0;
    *(undefined4 *)(iVar3 + 0x2c) = 0;
    *(undefined4 *)(iVar3 + 0x30) = 0;
    *(uint *)(iVar3 + 0xc) = ((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000;
    *(undefined4 *)(iVar3 + 0x10) = 0;
    *(uint *)(iVar3 + 0x14) = ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000;
    *(dword *)(iVar3 + 0x3c) = 0x80000000;
    *(dword *)(iVar3 + 0x40) = 0x80000000;
    *(dword *)(iVar3 + 0x3c) = 0x80000000;
    *(undefined2 *)(iVar3 + 8) = *(undefined2 *)(iVar1 + 0x80);
    if (iVar2 != 0) {
      *(undefined4 *)(iVar2 + 0x28) = 0;
      *(undefined4 *)(iVar2 + 0x2c) = 0;
      *(undefined4 *)(iVar2 + 0x30) = 0;
      *(dword *)(iVar2 + 0xc) = 0x10000000;
      *(undefined4 *)(iVar2 + 0x10) = 0;
      *(dword *)(iVar2 + 0x14) = 0x10000000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
    }
  }
  iVar1 = x002_flag_test(0x2d0);
  if ((iVar1 == 0) && (iVar1 = x007_unit_obj(0x8b), iVar1 != 0)) {
    x005_obj_set_anim(iVar1,2);
  }
  return 0;
}

ORIG(0x0605E6B8) undefined1 f_0605E6B8(int param_1)
{
  int iVar1;
  ushort *puVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 uVar5;
  ushort uVar6;
  
  iVar1 = x002_get_unit_record(param_1);
  puVar4 = (undefined1 *)(iVar1 + 0x62);
  uVar6 = 0;
  uVar5 = 0;
  iVar3 = 0;
  puVar2 = (ushort *)(iVar1 + 100);
  do {
    if (uVar6 < *puVar2) {
      uVar5 = *puVar4;
      uVar6 = *puVar2;
    }
    iVar3 = iVar3 + 1;
    puVar2 = puVar2 + 2;
    puVar4 = puVar4 + 4;
  } while (iVar3 < 4);
  return uVar5;
}

ORIG(0x0605E6F0) byte f_0605E6F0(uint param_1)
{
  byte *pbVar1;
  
  pbVar1 = (byte *)0x606224c;
  while( true ) {
    if (*pbVar1 == 0xff) {
      return 0;
    }
    if (*pbVar1 == param_1) break;
    pbVar1 = pbVar1 + 2;
  }
  return pbVar1[1];
}

ORIG(0x0605E714) void f_0605E714(void)
{
  int iVar1;
  int iVar2;
  int a0;
  int iVar3;
  int iVar4;
  undefined2 uVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = 0;
  iVar1 = x002_get_unit_record(0x99);
  f_06061850();
  iVar2 = x002_flagbyte_get(0x280);
  iVar7 = 0;
  if (0 < iVar2) {
    do {
      a0 = x002_flagbyte_get(iVar7 + 0x288);
      s1st_debug_print_dec(a0,0x14,iVar6 + 10);
      iVar3 = x002_get_unit_record(a0);
      *(undefined2 *)(iVar1 + 0x2c) = *(undefined2 *)(iVar3 + 0x2c);
      iVar4 = f_0605E6B8(a0);
      if (iVar4 != 0) {
        uVar5 = f_0605E6F0(iVar4);
        *(undefined2 *)(iVar3 + 0x2c) = uVar5;
        x002_unit_recalc(a0);
      }
      iVar7 = iVar7 + 8;
      iVar6 = iVar6 + 1;
      iVar1 = iVar1 + 0xb0;
    } while (iVar6 < iVar2);
  }
  return;
}

ORIG(0x0605E7CC) void f_0605E7CC(void)
{
  int iVar1;
  int iVar2;
  int a0;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = 0;
  iVar1 = x002_get_unit_record(0x99);
  f_06061850();
  iVar2 = x002_flagbyte_get(0x280);
  if (0 < iVar2) {
    iVar5 = 0;
    do {
      a0 = x002_flagbyte_get(iVar5 + 0x288);
      iVar3 = x002_get_unit_record(a0);
      *(undefined2 *)(iVar3 + 0x2c) = *(undefined2 *)(iVar1 + 0x2c);
      x002_unit_recalc(a0);
      iVar5 = iVar5 + 8;
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + 0xb0;
    } while (iVar4 < iVar2);
  }
  return;
}

ORIG(0x0606139C) undefined1 f_0606139C(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  u32 pipe_frame[45];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar3;
  int iVar2;
  int iVar4;
  bool bVar5;
  
  iVar4 = (int)param_1;
  if ((iVar4 - 0x80U & 0xffff) < 4) {
    iVar1 = x002_flag_test(0x2d0);
    if (iVar1 == 0) {
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
    if ((iVar4 != 0x80) &&
       ((iVar1 = x002_flag_test(0x971), iVar1 != 0 || (iVar1 = x002_flag_test(0x972), iVar1 != 0))))
    {
      x012_unit_set_ai_mode(iVar4,1);
    }
  }
  sVar3 = f_06061A10(iVar4);
  iVar1 = (int)sVar3;
  if ((iVar4 == 0x84) || (iVar1 == 0x84)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x01';
  }
  else if ((iVar4 == 0x85) || (iVar1 == 0x85)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x02';
  }
  else if ((iVar4 == 0x86) || (iVar1 == 0x86)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x03';
  }
  else if ((iVar4 == 0x87) || (iVar1 == 0x87)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x04';
  }
  else if ((iVar4 == 0x88) || (iVar1 == 0x88)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x05';
  }
  else if ((iVar4 == 0x89) || (iVar1 == 0x89)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x06';
  }
  else {
    if ((iVar4 != 0x8a) && (iVar1 != 0x8a)) goto LAB_060614f8;
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\a';
  }
  if (bVar5 != false) {
    x012_unit_set_ai_mode(iVar4,(uint)bVar5);
  }
LAB_060614f8:
  if ((((iVar4 - 0x86U & 0xffff) < 4) || ((iVar1 - 0x86U & 0xffff) < 4)) &&
     (iVar2 = x012_AI(3,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((undefined1 *)((u8 *)pipe_frame + 0x94)),0,0), (short)iVar2 != 0)) {
    x012_unit_set_ai_mode(iVar4,3);
    iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[0]);
    x012_ai_set_point(1,(u8)((uint)*(byte *)(iVar2 + 0x7c)),(u8)((uint)*(byte *)(iVar2 + 0x7e)));
  }
  if ((((iVar4 - 0x84U & 0xffff) < 7) || ((iVar1 - 0x84U & 0xffff) < 7)) &&
     ((0x13 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) && (iVar1 = x002_flag_test(0x970), iVar1 == 0)))) {
    x012_unit_set_ai_mode(iVar4,0xf);
  }
  if ((iVar4 == 9) && (iVar4 = x002_flag_test(0x970), iVar4 != 0)) {
    x012_unit_set_ai_mode(9,3);
  }
  return 0;
}

ORIG(0x06061628) undefined4 f_06061628(void)
{
  f_06061668();
  f_060646A0();
  return 1;
}

ORIG(0x06061668) void f_06061668(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int a0;
  int iVar4;
  undefined4 local_28;
  
  local_28 = 4;
  iVar1 = x002_flagbyte_get(0x280);
  iVar4 = 1;
  if (1 < (short)iVar1) {
    do {
      a0 = iVar4 * 8 + 0x288;
      iVar2 = x002_flagbyte_get(a0);
      iVar2 = x002_get_unit_record((s16)((int)(short)iVar2));
      iVar3 = x002_get_unit_record(local_28 + 0x80);
      *(undefined1 *)(iVar2 + 0x7c) = *(undefined1 *)(iVar3 + 0x7c);
      *(undefined1 *)(iVar2 + 0x7e) = *(undefined1 *)(iVar3 + 0x7e);
      *(undefined1 *)(iVar2 + 0x7d) = 0;
      *(undefined4 *)(iVar2 + 0x74) = *(undefined4 *)(iVar3 + 0x74);
      *(undefined1 *)(iVar2 + 0x45) = *(undefined1 *)(iVar3 + 0x45);
      *(undefined1 *)(iVar2 + 0x46) = *(undefined1 *)(iVar3 + 0x46);
      *(undefined1 *)(iVar2 + 0x47) = *(undefined1 *)(iVar3 + 0x47);
      *(undefined1 *)(iVar2 + 0x52) = *(undefined1 *)(iVar3 + 0x52);
      *(undefined1 *)(iVar2 + 0x98) = *(undefined1 *)(iVar3 + 0x98);
      *(undefined1 *)(iVar2 + 0x99) = *(undefined1 *)(iVar3 + 0x99);
      *(undefined1 *)(iVar2 + 0x97) = *(undefined1 *)(iVar3 + 0x97);
      *(undefined1 *)(iVar2 + 0xa5) = 0;
      *(undefined2 *)(iVar2 + 0x80) = *(undefined2 *)(iVar3 + 0x80);
      *(undefined1 *)(iVar2 + 0x96) = 1;
      f_060617A8(iVar2);
      iVar2 = x002_flagbyte_get(a0);
      *(char *)(iVar3 + 8) = (char)iVar2;
      *(undefined1 *)(iVar3 + 0x98) = 0;
      *(undefined1 *)(iVar3 + 0x99) = 0;
      local_28 = (int)(short)((short)local_28 + 1);
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < (short)iVar1);
  }
  return;
}

ORIG(0x06061850) void f_06061850(void)
{
  u32 pipe_frame[45];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  short *psVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  iVar5 = 0;
  iVar2 = 0;
  do {
    iVar1 = x002_force_nibble_get(iVar2 << 2);
    if (((ushort)iVar1 & 7) == 1) {
      ((short *)((u8 *)pipe_frame + 0x0))[iVar5] = (short)iVar2;
      iVar5 = (int)(short)((short)iVar5 + 1);
    }
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x14);
  iVar2 = 0;
  if (0 < iVar5) {
    do {
      if (((short *)((u8 *)pipe_frame + 0x0))[iVar2] == 0x13) {
        x002_flagbyte_set(uVar4 * 8 + 0x288,0x13);
        uVar4 = (uint)(short)((short)uVar4 + 1);
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < iVar5);
  }
  iVar2 = 0;
  if (0 < iVar5) {
    do {
      if (((short *)((u8 *)pipe_frame + 0x0))[iVar2] == 9) {
        x002_flag_set(0x972);
        x002_flagbyte_set(uVar4 * 8 + 0x288,9);
        uVar4 = (uint)(short)((short)uVar4 + 1);
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < iVar5);
  }
  iVar2 = 0;
  if (0 < iVar5) {
    do {
      iVar1 = x002_flag_test(0x972);
      if ((iVar1 == 0) || (((short *)((u8 *)pipe_frame + 0x0))[iVar2] != 9)) {
        psVar3 = ((short *)((u8 *)pipe_frame + 0x0)) + iVar2;
        if ((*psVar3 != 0x13) && (*psVar3 != 1)) {
          iVar1 = x002_flag_test(0x11e);
          if (iVar1 != 0) {
            iVar1 = s1st_text_cell_addr(10,10);
            s1st_print_hex((int)*psVar3,iVar1);
            s1st_wait_frames(10);
          }
          x002_flagbyte_set(uVar4 * 8 + 0x288,(u8)((int)*psVar3));
          uVar4 = (uint)(short)((short)uVar4 + 1);
          if (7 < (int)uVar4) break;
        }
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < iVar5);
  }
  x002_flagbyte_set(0x280,uVar4 & 0xff);
  iVar2 = x002_flag_test(0x11e);
  if (iVar2 != 0) {
    iVar2 = s1st_text_cell_addr(10,0xc);
    iVar5 = x002_flagbyte_get(0x280);
    s1st_print_hex(iVar5,iVar2);
    s1st_wait_frames(10);
  }
  return;
}

ORIG(0x06061A10) uint f_06061A10(short param_1)
{
  int iVar1;
  uint a0;
  uint a0_00;
  
  a0_00 = (uint)param_1;
  iVar1 = x002_get_unit_record((s16)(a0_00));
  if ((*(char *)(iVar1 + 0x97) == '\0') || ((int)a0_00 < 0x80)) {
    a0 = 0x84;
    do {
      iVar1 = x002_get_unit_record(a0);
      if ((uint)*(byte *)(iVar1 + 8) == (a0_00 & 0xff)) {
        return a0;
      }
      a0 = (uint)(short)((short)a0 + 1);
    } while ((int)a0 < 0x8b);
  }
  return a0_00;
}

ORIG(0x060646A0) int f_060646A0(void)
{
  int iVar1;
  
  iVar1 = 2;
  do {
    x002_unit_recalc(iVar1);
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 0x13);
  iVar1 = x002_get_unit_record(0x81);
  *(undefined1 *)(iVar1 + 0x97) = 9;
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define FUN_06070480 ((s32 (*)())0x06070480)
#undef f_0605E858
#undef f_0605EAC0
void f_0605E858(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605EAC0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605EAF8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E858) void f_0605E858(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int a1;


  
  a1 = 0x80;
  iVar2 = a1;
  iVar1 = x007_unit_obj(0x80);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0xa5a;
  if (iVar1 != 0) {
    iVar2 = x012_occ_build();
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    param_3 = *(int *)(iVar1 + 0x14);
    iVar2 = *(int *)(iVar1 + 0x10);
    param_4 = 1;
    x012_ai_return_home_ex(*(int *)(iVar1 + 0xc),iVar2,param_3,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6400;
    x012_cost_fill(0x1e);
    x012_occ_clear();
  }
  x012_e19(0x80,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x80, 0x1);
  x012_cost_fill(10);
  iVar2 = 0x8b;
  x012_unit_set_trigger_mask(0x80,0x8b);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_unit_set_trigger_mask(0x8b,0x80);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x8b, 0x2);
  x012_cost_fill(0x14);
  s1st_sound_cmd(0x25b);
  x012_e36(0x8b,1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x8b, 0x1);
  x012_cost_fill(0x1e);
  x012_e19(0x8b,0x80);
  iVar2 = x012_unit_path_to(0x8b);
  if (iVar2 != 0) {
    param_3 = *(int *)(iVar2 + 0x14);
    x012_ai_strategy_item(0x81,*(int *)(iVar2 + 0xc),param_3);
  }
  x007_unit_obj_free(0x8b);
  iVar2 = x002_get_unit_record(0x8b);
  *(undefined1 *)(iVar2 + 0x99) = 0;
  iVar2 = x002_get_unit_record(0x8b);
  *(undefined1 *)(iVar2 + 0x98) = 0;
  FUN_06070480(0x81);
  x012_e19(0x3c,0x80);
  x012_e19(0x14,0x80);
  x012_e19(0x3c,0x80);
  x002_flag_set(0x2d0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAC0) void f_0605EAC0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0xa67;
  x012_e19(9,0x80);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605EAF8) int f_0605EAF8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0xa68;
  x012_e19(0x81,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

