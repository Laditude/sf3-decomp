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

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CB1C ((s32 (*)())0x0600CB1C)
#define s1st_CB28 ((s32 (*)())0x0600CB28)
void f_0605E178(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E178) void f_0605E178(int param_1,int param_2,int param_3,int param_4)
{
  uint uVar1;
  dword *pdVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  int iVar9 = param_4;
  
  pdVar2 = (dword *)0x605fb8c;
  iVar4 = 0;
  do {
    *pdVar2 = 0x2800000;
    iVar4 = iVar4 + 1;
    pdVar2 = pdVar2 + 1;
  } while (iVar4 < 0xf0);
  uVar1 = s1st_rand16();
  iVar4 = 0x78 - param_1;
  uVar1 = uVar1 & 0xff;
  if (iVar4 < 0) {
    iVar8 = -iVar4;
    iVar4 = 0;
  }
  else {
    iVar8 = 0;
  }
  iVar7 = param_1 * 2;
  if (0xf0 < param_1 * 2) {
    iVar7 = 0xf0;
  }
  iVar5 = 0;
  psVar6 = (short *)(iVar4 * 4 + 0x605fb8c);
  if (0 < iVar7) {
    do {
      iVar4 = s1st___sdivsi3((iVar5 + iVar8) * 0x80,param_1);
      iVar4 = *(short *)(iVar4 * 2 + 0x605f954) * param_1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x3f;
      }
      iVar4 = iVar4 >> 6;
      if (0x140 < iVar4) {
        iVar4 = 0x140;
      }
      uVar3 = uVar1 + 2;
      iVar9 = 0x140 - (*(byte *)((uVar1 & 0xff) + 0x605f854) >> 4);
      *psVar6 = iVar9 - (short)iVar4;
      uVar1 = uVar1 + 4;
      psVar6[1] = (*(byte *)((uVar3 & 0xff) + 0x605f854) >> 4) + 0x140 + (short)iVar4;
      iVar5 = iVar5 + 1;
      psVar6 = psVar6 + 2;
    } while (iVar5 < iVar7);
  }
  s1st_CB1C(0xa5e57c00,(0 < iVar7) ? param_1 : param_2,uVar1,iVar9);
  s1st_CB28(1,3);
  s1st_dma_copy(0x25e57c00,0x605fb8c,0x3c0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E2A4(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E2A4) void f_0605E2A4(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  
  (*(volatile u32 *)0x0605FB58) = (*(volatile u32 *)0x0605FB58) ^ 1;
  (*(volatile u16 *)0x25F80108) = (ushort)((*(volatile u32 *)0x0605FB58) == 0);
  iVar1 = (*(volatile u32 *)0x0605FB5C);
  if ((*(volatile u32 *)0x0605FB5C) < 0) {
    iVar1 = (*(volatile u32 *)0x0605FB5C) + 3;
  }
  f_0605E178(iVar1 >> 2,param_2,param_3,param_4);
  (*(volatile u32 *)0x0605FB5C) = (*(volatile u32 *)0x0605FB5C) + (*(volatile u32 *)0x0605FB60);
  if (0xfe < (*(volatile u32 *)0x0605FB5C) - 1U) {
    (*(volatile u32 *)0x0605FB60) = 0;
  }
  s1st_debug_print_dec((*(volatile u32 *)0x0605FB5C),10,10);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define f_0605F230 ((s32 (*)())0x0605F230)
#define f_0605F2B0 ((s32 (*)())0x0605F2B0)
void f_0605E85C(void);

ORIG(0x0605E85C) void f_0605E85C(void)
{
  
  (*(u8 *volatile *)0x06060014) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((((int)(char)*(*(u8 *volatile *)0x06060014) & 2U) == 0) || (((int)(char)*(*(u8 *volatile *)0x06060014) & 0x80U) != 0)) {
    (*(volatile u32 *)0x0606000C) = 0x29210c;
    (*(volatile u16 *)0x06060000) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x0606000C) = 0x60a000c;
    (*(volatile u16 *)0x06060000) = (*(volatile u16 *)0x060A0008);
  }
  f_0605F230();
  f_0605F2B0(0x605fb78);
  *(*(u8 *volatile *)0x06060014) = *(*(u8 *volatile *)0x06060014) & 0xf7;
  s1st_DEC0(1);
  s1st_0A234(0,0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())0x06009D0C)
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())0x0600CD5C)
#define s1st_E580 ((s32 (*)())0x0600E580)
#define s1st_E590 ((s32 (*)())0x0600E590)
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
undefined4 f_0605E594(void);

ORIG(0x0605E594) undefined4 f_0605E594(void)
{
  int iVar1;
  
  s1st_wait_frames(1);
  s1st_callbacks_reset();
  s1st_wait_frames(1);
  s1st_file_load(0xc1,0);
  x022_wait(0x96);
  s1st_DEC0(1);
  s1st_DEC0(0x10);
  s1st_09D0C(1,2);
  s1st_09D0C(5,0);
  s1st_CD5C(0);
  s1st_09D0C(-7,2);
  s1st_09D0C(-5,1);
  s1st_09D0C(-6,2);
  s1st_E580(0,2,s1st_09D0C,s1st_09D0C);
  s1st_E590(0x53);
  s1st_09D0C(0,0);
  s1st_A234(0,0);
  s1st_task_add(0x605e52c,0x100);
  s1st_task_add(0x605e2a4,0);
  x002_cutscene_begin();
  x002_flag_set(0x10f);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  f_0605E328();
  x022_wait(0x96);
  s1st_sound_cmd(0xf2);
  f_0605E418();
  (*(code *)0x60c0100)(0x1c0,0,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0x4e);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E480();
  (*(code *)0x60c0100)(0x1c0,0x27,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0x59);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E418();
  (*(code *)0x60c0100)(0x1c0,0x52,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0x32);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E480();
  x022_wait(0x3c);
  f_0605E4E8();
  f_0605E418();
  (*(code *)0x60c0100)(0x1c0,0x6f,s1st_sound_cmd,x022_wait);
  (*(code *)0x60c0118)();
  (*(code *)0x60c0100)(0x1c0,0xc6,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(100);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E480();
  (*(code *)0x60c0100)(0x1c0,0xf5,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0xa7);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E418();
  (*(code *)0x60c0100)(0x1c0,0x13c,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0x111);
  x022_wait(0x1e);
  s1st_sound_cmd(0xf3);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  x022_wait(0x5a);
  (*(volatile u32 *)0x0605FB60) = 0xffffffff;
  x022_wait(0x3c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0xf0);
  x022_wait(0x1e);
  x002_flag_clear(0x10f);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  s1st_callbacks_reset();
  iVar1 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0;
  *(undefined2 *)(iVar1 + 0x12) = 1;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  s1st_09D0C(0,4);
  s1st_CB28(1,0);
  return 0;
}

