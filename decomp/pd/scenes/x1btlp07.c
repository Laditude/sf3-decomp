/* X1BTLP07.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_spells.h"    /* SPELL_UGET (the PC's 16-bit spells; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define f_0605F97C ((s32 (*)())FN(0x0605F97C))
#define f_0606035C ((s32 (*)())FN(0x0606035C))
#define f_0606069C ((s32 (*)())FN(0x0606069C))
#define f_06060A00 ((s32 (*)())FN(0x06060A00))
#define f_06061000 ((s32 (*)())FN(0x06061000))
#define f_06061110 ((s32 (*)())FN(0x06061110))
#define f_060612A0 ((s32 (*)())FN(0x060612A0))
undefined4 f_0605E8E0(void);
undefined4 f_06060CC4(short param_1);
int f_06060D50(short param_1,int param_2,int param_3,int param_4,short param_5,int param_6,int param_7,int param_8);
undefined4 f_06060DB0(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5);
undefined4 f_06060EB8(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5);
int f_06061368(short param_1,ushort param_2,int param_3);

ORIG(0x0605E8E0) undefined4 f_0605E8E0(void)
{
  int iVar1;
  
  s1st_DEC0(0x100000);
  iVar1 = f_0605F97C(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x006_light_tint(2,-8,-7);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  iVar1 = x007_unit_obj(0x80);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x80);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x80);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x81);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x81);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x81);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x82);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x82);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x82);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  x002_flag_set(0x300);
  f_0606035C(5,0x31,5,0x32,2,1);
  f_06060A00(5,0x31,5,0x32,2,1);
  f_0606069C(5,0x31,5,0x32,2,1);
  f_0606035C(0xc,0x31,0xc,0x32,2,1);
  f_06060A00(0xc,0x31,0xc,0x32,2,1);
  f_0606069C(0xc,0x31,0xc,0x32,2,1);
  return 0;
}

ORIG(0x06060CC4) undefined4 f_06060CC4(short param_1)
{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = (int)param_1;
  if (iVar3 == 0x80) {
    pcVar1 = (code *)FN(0x06060DB0);
  }
  else {
    if (1 < (iVar3 - 0x81U & 0xffff)) {
      return 0;
    }
    pcVar1 = (code *)FN(0x06060EB8);
  }
  uVar2 = (*pcVar1)(iVar3);
  return uVar2;
}

ORIG(0x06060D50) int f_06060D50(short param_1,int param_2,int param_3,int param_4,short param_5,int param_6,int param_7,int param_8)
{
  code *pcVar1;
  short sVar2;
  int iVar3;
  
  iVar3 = (int)param_1;
  if (((iVar3 - 0x80U & 0xffff) < 2) || (iVar3 == 0x82)) {
    if (param_5 == 1) {
      pcVar1 = (code *)FN(0x06061110);
    }
    else {
      pcVar1 = (code *)FN(0x06061000);
    }
    sVar2 = (*pcVar1)(iVar3,param_7,param_8);
    iVar3 = (int)sVar2;
  }
  else {
    iVar3 = -1;
  }
  return iVar3;
}

ORIG(0x06060DB0) undefined4 f_06060DB0(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  u32 pipe_frame[82];   /* the stack locals at Ghidra's offsets */
  undefined2 uVar1;
  bool bVar2;
  short sVar4;
  short sVar5;
  int iVar3;
  int iVar6;
  
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  sVar4 = f_06061000((int)param_1,((short *)((u8 *)pipe_frame + 0x0)),0);
  sVar5 = f_06061110((int)param_1,((undefined2 *)((u8 *)pipe_frame + 0x94)),0);
  iVar6 = (int)sVar5;
  if ((sVar4 == 0) && (iVar6 == 0)) {
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    return 1;
  }
  if (iVar6 != 0) {
    iVar3 = s1st_rand_n(2);
    bVar2 = false;
    if (iVar3 == 0) goto LAB_06060e22;
  }
  bVar2 = true;
LAB_06060e22:
  if (bVar2) {
    iVar6 = s1st_rand_n((int)sVar4);
    sVar4 = ((short *)((u8 *)pipe_frame + 0x0))[iVar6];
    *param_4 = 1;
    param_4[1] = 0x4a;
    param_4[2] = 3;
    iVar6 = x012_list_spell_targets((int)sVar4,(int)(short)param_4[1],3,(int)(param_4 + 4),param_3);
    param_4[3] = (short)iVar6;
  }
  else {
    iVar6 = s1st_rand_n(iVar6);
    uVar1 = ((undefined2 *)((u8 *)pipe_frame + 0x94))[iVar6];
    *param_4 = 0;
    param_4[3] = 1;
    param_4[4] = uVar1;
    param_4[5] = 0xffff;
  }
  return 1;
}

ORIG(0x06060EB8) undefined4 f_06060EB8(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  u32 pipe_frame[85];   /* the stack locals at Ghidra's offsets */
  byte bVar1;
  undefined2 uVar2;
  bool bVar3;
  short sVar5;
  int iVar4;
  int iVar6;
  int iVar7;
  int a0;
  
  iVar6 = (int)param_1;
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  sVar5 = f_06061000(iVar6,((short *)((u8 *)pipe_frame + 0x0)),0);
  a0 = (int)sVar5;
  sVar5 = f_06061110(iVar6,((undefined2 *)((u8 *)pipe_frame + 0x94)),0);
  iVar7 = (int)sVar5;
  sVar5 = f_060612A0(iVar6,0,((byte *)((u8 *)pipe_frame + 0x128)),1);
  iVar6 = (int)sVar5;
  if (iVar6 == 0) {
    a0 = 0;
  }
  if ((a0 == 0) && (iVar7 == 0)) {
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    return 1;
  }
  if (iVar7 != 0) {
    iVar4 = s1st_rand_n(2);
    bVar3 = false;
    if (iVar4 == 0) goto LAB_06060f44;
  }
  bVar3 = true;
LAB_06060f44:
  if (bVar3) {
    iVar7 = s1st_rand_n(a0);
    sVar5 = ((short *)((u8 *)pipe_frame + 0x0))[iVar7];
    *param_4 = 1;
    iVar7 = 0;
    if (1 < iVar6) {
      iVar6 = s1st_rand_n(iVar6);
      iVar7 = (int)(short)iVar6;
    }
    param_4[1] = (ushort)((byte *)((u8 *)pipe_frame + 0x128))[iVar7 * 2];
    bVar1 = ((byte *)((u8 *)pipe_frame + 0x128))[iVar7 * 2 + 1];
    param_4[2] = (ushort)bVar1;
    iVar6 = x012_list_spell_targets
                      ((int)sVar5,(int)(short)param_4[1],(int)(short)(ushort)bVar1,
                       (int)(param_4 + 4),param_3);
    param_4[3] = (short)iVar6;
  }
  else {
    iVar6 = s1st_rand_n(iVar7);
    uVar2 = ((undefined2 *)((u8 *)pipe_frame + 0x94))[iVar6];
    *param_4 = 0;
    param_4[3] = 1;
    param_4[4] = uVar2;
    param_4[5] = 0xffff;
  }
  return 1;
}

ORIG(0x06061368) int f_06061368(short param_1,ushort param_2,int param_3)
{
  int iVar1;
  short sVar2;
  char *pcVar3;
  int a0;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  
  a0 = (int)param_1;
  iVar1 = x002_get_unit_record(a0);
  if ((*(char *)(iVar1 + 0x97) == '\0') &&
     (iVar1 = x002_get_unit_record(a0), *(char *)(iVar1 + 0xa1) != '\0')) {
    return 0;
  }
  iVar1 = x002_get_unit_record(a0);
  if (((ushort)(*(byte *)(iVar1 + 0x44) - 2) < 2) &&
     (iVar1 = x002_get_unit_record(a0), *(char *)(iVar1 + 0xa1) != '\0')) {
    return 0;
  }
  iVar5 = 0;
  iVar1 = x002_get_unit_record(a0);
  pcVar4 = (char *)(iVar1 + 0x24);
  sVar2 = 0;
  pcVar6 = (char *)(iVar1 + 0x25);
  do {
    if (((*pcVar4 != '\0') && !SPELL_IS_WIDE(pcVar4) &&
        (((iVar1 = x002_spell_data((int)*pcVar4), *(byte *)(iVar1 + 1) == param_2 || (param_2 == 4))
         || ((*pcVar4 == '\x05' && (param_2 == 0)))))) && (*(char *)(iVar1 + 3) == '\0')) {
      pcVar3 = (char *)(iVar5 * 2 + param_3);
      *pcVar3 = *pcVar4;
      pcVar3[1] = *pcVar6;
      iVar5 = (int)(short)((short)iVar5 + 1);
    }
    sVar2 = sVar2 + 1;
    pcVar6 = pcVar6 + 2;
    pcVar4 = pcVar4 + 2;
  } while (sVar2 < 3);
  return iVar5;
}

