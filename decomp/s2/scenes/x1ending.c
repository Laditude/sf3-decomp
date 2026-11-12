/* X1ENDING.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_9CF8 ((s32 (*)())FN1ST(0x06009CF8))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_CF84 ((s32 (*)())FN1ST(0x0600CF84))
#define s1st_D108 ((s32 (*)())FN1ST(0x0600D108))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_E580 ((s32 (*)())FN1ST(0x0600E580))
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define s1st_E5A8 ((s32 (*)())FN1ST(0x0600E5A8))
#define s1st_E5BC ((s32 (*)())FN1ST(0x0600E5BC))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_vdp_queue ((s32 (*)())FN1ST(0x0601700C))
#define FUN_06020df6 ((s32 (*)())0x06020DF6)
#define f_0605EFF0 ((s32 (*)())FN(0x0605EFF0))
#define f_0605F968 ((s32 (*)())FN(0x0605F968))
#define f_0606026C ((s32 (*)())FN(0x0606026C))
void f_0605EDE4(void);
void f_0605EECC(uint param_1);
int f_0605EF04(short param_1,short param_2,char param_3);
void f_0605F0D4(short param_1,int param_2);
void f_0605F218(void);
void f_0605F27C(void);
undefined4 f_0605F2B8(void);
void f_0605F8A4(void);
void f_060602EC(int *param_1);

ORIG(0x0605EDE4) void f_0605EDE4(void)
{
  int iVar1;

  int iVar2;
  dword a1;
  uint uVar3;
  uint uVar4;
  
  uVar3 = 0;
  a1 = 0x60b0000;
  /* the play time (frames) in minutes: the original divides by 3600 as a multiply by 0x91A2B3C5, SHC's shift
     helper 0x06020DF6 (>> 11) and the dividend's sign bit; Ghidra lost the shift (the minutes came out 2048 times
     too big) and read the sign from a placeholder */
  uVar4 = *(int *)((*(volatile u32 *)0x0602A054) + 4) / 3600;
  s1st_decompress(0x6061610,a1);
  iVar2 = 0;
  do {
    iVar1 = x002_flag_test(iVar2 + 0x300);
    if (iVar1 != 0) {
      uVar3 = uVar3 + 1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x100);
  (*(volatile u32 *)0x06062D20) = (int)(((uVar3 & 0x80000000) != 0) + uVar3) >> 1;
  (*(volatile u32 *)0x06062D24) = (int)uVar4 / 0x3c + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0);
  (*(volatile u32 *)0x06062D28) = uVar4 + (*(volatile u32 *)0x06062D24) * -0x3c + 100;
  if (99 < (*(volatile u32 *)0x06062D24)) {
    (*(volatile u32 *)0x06062D24) = 99;
  }
  (*(volatile u32 *)0x06062D30) = 0;
  s1st_vdp_queue(0x6062b36,0x25f00400,0x200);
  return;
}

ORIG(0x0605EECC) void f_0605EECC(uint param_1)
{
  short sVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)((param_1 & 0xff) * 0x200 + 0x25e60000);
  sVar1 = 0;
  do {
    *puVar2 = 0;
    sVar1 = sVar1 + 1;
    puVar2 = (undefined4 *)((uint)(puVar2 + 1) & 0x1ffff | 0x25e60000);
  } while (sVar1 < (short)0x480);
  return;
}

ORIG(0x0605EF04) int f_0605EF04(short param_1,short param_2,char param_3)
{
  char cVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = (int)param_1;
  if ((byte)(param_3 - 0x21U) < 0x5f) {
    iVar2 = 0;
    if (param_3 == 'A') {
      iVar4 = (int)(short)(param_1 + -1);
      iVar2 = -1;
      if (((*(volatile u8 *)0x06061494) == 'Y') || ((*(volatile u8 *)0x06061494) == 'T')) {
        iVar4 = (int)(short)(param_1 + -2);
        iVar2 = -2;
      }
    }
    iVar5 = 0;
    (*(volatile u8 *)0x06061494) = param_3;
    do {
      sVar3 = 0;
      iVar6 = 0;
      do {
        cVar1 = *(char *)((uint)(byte)(param_3 - 0x20) * 0x100 + 0x60b0000 + iVar5 + iVar6 * 0x10);
        if (cVar1 != '\0') {
          *(char *)(iVar6 * 0x200 + param_2 * 0x200 + iVar4 + 0x25e60000U + iVar5 & 0x1ffff |
                   0x25e60000) = cVar1;
          sVar3 = sVar3 + 1;
        }
        iVar6 = (int)(short)((short)iVar6 + 1);
      } while (iVar6 < 0x10);
      if (sVar3 == 0) {
        return iVar2;
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < 0x10);
  }
  else {
    iVar2 = 10;
  }
  return iVar2;
}

ORIG(0x0605F0D4) void f_0605F0D4(short param_1,int param_2)
{
  short sVar1;
  char *pcVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  
  iVar5 = 0x10;
  iVar6 = param_1 * 4;
  pcVar2 = *(char **)(iVar6 + 0x6060884U);
  uVar7 = param_2 - 0x11U & 0xff;
  if (*pcVar2 == '*') {
    s1st_task_remove(FN(0x0605F218));
    (*(volatile u16 *)0x06062D2C) = 1;
  }
  else {
    iVar4 = 0;
    if (*pcVar2 == '%') {
      iVar4 = 4;
      (*(volatile u32 *)0x06061488) = (pcVar2[1] + -0x30) * 100 + (pcVar2[2] + -0x30) * 10 + -0x30 + (int)pcVar2[3];
    }
    f_0605EECC(uVar7 - 0xf0);
    cVar3 = *(char *)(iVar4 + *(int *)(iVar6 + 0x6060884U));
    while (cVar3 != '\0') {
      cVar3 = *(char *)(iVar4 + *(int *)(iVar6 + 0x6060884));
      if (cVar3 == '#') {
        pcVar2 = (char *)f_0605EFF0(*(undefined4 *)((*(volatile u32 *)0x06062D30) * 4 + 0x6062d20));
        if ((*(volatile u32 *)0x06062D30) == 2) {
          pcVar2 = pcVar2 + 1;
        }
        cVar3 = *pcVar2;
        while (cVar3 != '\0') {
          sVar1 = f_0605EF04(iVar5,(u8)(uVar7),cVar3);
          pcVar2 = pcVar2 + 1;
          iVar5 = (int)(short)(sVar1 + (short)iVar5);
          cVar3 = *pcVar2;
        }
        (*(volatile u32 *)0x06062D30) = (*(volatile u32 *)0x06062D30) + 1;
      }
      else {
        if (cVar3 == '^') {
          sVar1 = (short)iVar5 + -0x20;
        }
        else {
          sVar1 = f_0605EF04((s16)(iVar5),(u8)(uVar7),cVar3);
          sVar1 = sVar1 + (short)iVar5;
        }
        iVar5 = (int)sVar1;
      }
      iVar4 = (int)(short)((short)iVar4 + 1);
      cVar3 = *(char *)(iVar4 + *(int *)(iVar6 + 0x6060884));
    }
  }
  return;
}

ORIG(0x0605F218) void f_0605F218(void)
{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)0x6061488;
  iVar1 = (*(volatile u32 *)0x06061488) + -1;
  if ((*(volatile u32 *)0x06061488) == 0) {
    (*(volatile u32 *)0x06061478) = (*(volatile u32 *)0x06061478) + 0x4000;
    s1st_A234((*(volatile u32 *)0x06061474),(*(volatile u32 *)0x06061478));
    if (((*(volatile u32 *)0x06061478) & 0xffff) != 0) {
      return;
    }
    if ((*(volatile u32 *)0x06061484) + 1 != 9) {
      (*(volatile u32 *)0x06061484) = (*(volatile u32 *)0x06061484) + 1;
      return;
    }
    (*(volatile u32 *)0x06061484) = 0;
    piVar2 = (int *)0x6061480;
    iVar1 = (*(volatile u32 *)0x06061480) + 1;
  }
  *piVar2 = iVar1;
  return;
}

ORIG(0x0605F27C) void f_0605F27C(void)
{
  if ((*(volatile u32 *)0x06061480) != 0) {
    (*(volatile u32 *)0x06061480) = (*(volatile u32 *)0x06061480) + -1;
    f_0605F0D4((s16)((int)(short)(*(volatile u32 *)0x0606148C)),(s16)((int)(short)((short)(*(volatile u32 *)0x0606148C) * 9)));
    (*(volatile u32 *)0x0606148C) = (*(volatile u32 *)0x0606148C) + 1;
  }
  return;
}

ORIG(0x0605F2B8) undefined4 f_0605F2B8(void)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  
  puVar5 = (uint *)0x6024340;
  x002_cutscene_begin();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  iVar4 = 0;
  do {
    uVar3 = *puVar5 & 0xffff0000;
    if (((int)0x6043cff < (int)uVar3) && ((int)uVar3 < (int)0x6049000)) {
      s1st_task_remove(*puVar5);
    }
    iVar4 = iVar4 + 1;
    puVar5 = puVar5 + 2;
  } while (0x13 >= iVar4);
  s1st_DEC0((uint)(0x13 < iVar4));
  s1st_DEC0(0x10);
  s1st_09D0C(1,2);
  s1st_09D0C(5,0);
  s1st_CD5C(0);
  s1st_D108(1,0);
  s1st_A234(0,0);
  s1st_09D0C(5,0);
  s1st_09D0C(1,6);
  s1st_set_sys_byte(1,2);
  s1st_CF84(0x10,2,0x25e60000);
  s1st_9CF8(1,2);
  iVar4 = 0;
  s1st_E580(0x151);
  s1st_E590(0x51);
  s1st_E5A8(1);
  f_0605EDE4();
  do {
    f_0605EECC((s16)((int)(short)iVar4));
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x100);
  s1st_fade_in(0x73,0x1e);
  (*(volatile s16 *)0x06062D2C) = 0;
  s1st_task_add(FN(0x0605F218),0);
  s1st_task_add(FN(0x0605F27C),0x100);
  bank_s2_file_load_wait(0x17f,0x6048d00);
  s1st_wait_frames(300);
  iVar4 = *(int *)((*(volatile u32 *)0x06061490) * 8 + 0x6061498);
  while (iVar4 != -1) {
    iVar4 = s1st_vdp1_slot_find_free();
    iVar1 = s1st_rand_n(0xa0);
    iVar2 = s1st_rand_n(0x78);
    (*(code *)0x6048d00)
              (0x78,*(undefined4 *)((*(volatile u32 *)0x06061490) * 8 + 0x6061498),iVar4,iVar1 + -0x4b,iVar2 + -0x37,
               *(undefined4 *)(((u8 *)0x0606149C) + (*(volatile u32 *)0x06061490) * 8));
    (*(volatile u32 *)0x06061490) = (*(volatile u32 *)0x06061490) + 1;
    iVar4 = *(int *)((*(volatile u32 *)0x06061490) * 8 + 0x6061498);
  }
  while ((*(volatile s16 *)0x06062D2C) == 0) {
    s1st_wait_frames(1);
  }
  s1st_wait_frames(0x3c);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0);
  s1st_E580(0x30);
  s1st_E5BC(0);
  s1st_E5A8(2);
  s1st_E590(0x52);
  s1st_fade_in(0x73,1);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  s1st_09D0C(1,0);
  bank_s2_file_load_wait(0x16b,0x6080000);
  bank_s2_file_load_wait(0x16f,0x6088000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  x002_flag_set(0x11a);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F8A4) void f_0605F8A4(void)
{
  undefined4 uVar1;
  
  (*(byte *volatile *)0x06063150) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06063150) & 2) == 0) {
    (*(volatile u32 *)0x06062D44) = 0x29210c;
    (*(volatile u16 *)0x06062D40) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062D44) = 0x6048d0c;
    (*(volatile u16 *)0x06062D40) = (*(volatile s16 *)0x060A0008);
  }
  f_0606026C();
  uVar1 = ((s32 (*)())f_060602EC)(0x60615f4);
  return;
}

ORIG(0x060602EC) void f_060602EC(int *param_1)
{
  undefined2 *puVar1;
  int iVar2;
  
  (*(volatile u8 *)0x06063768) = 0;
  if ((((int)*(*(s8 *volatile *)0x06063150) & 2U) == 0) || (((int)*(*(s8 *volatile *)0x06063150) & 0x80U) != 0)) {
    (*(volatile u32 *)0x0606376C) = 0x6048d0c;
    puVar1 = (undefined2 *)0x60a0008;
  }
  else {
    (*(volatile u32 *)0x0606376C) = 0x29210c;
    puVar1 = (undefined2 *)&(*(volatile u8 *)0x00292108);
  }
  (*(volatile u16 *)0x06063766) = *puVar1;
  iVar2 = *param_1;
  (*(volatile u32 *)0x06063760) = param_1;
  while (iVar2 != 0) {
    f_0605F968(*param_1,param_1[1],param_1[2],param_1[3],param_1[4]);
    param_1 = param_1 + 5;
    iVar2 = *param_1;
  }
  return;
}

