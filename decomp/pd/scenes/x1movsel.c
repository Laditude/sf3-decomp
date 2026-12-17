/* X1MOVSEL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the PC's widescreen (W2): side bars (WIDE_BARS) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_vdp_queue ((s32 (*)())FN1ST(0x0601700C))
void f_0605E074(void);
void f_0605E0E0(void);
void f_0605E58C(int param_1,uint param_2,int param_3);
void f_0605E620(void);
void f_0605E730(int param_1);

ORIG(0x0605E074) void f_0605E074(void)
{
  if ((*(volatile u32 *)0x06067BF4) != 0) {
    s1st_05544(0x6067bfc,(*(volatile u32 *)0x06023A18));
    s1st_05544(0x6067c1c,(*(volatile u32 *)0x06023A18));
    s1st_05544(0x6067c3c,(*(volatile u32 *)0x06023A18));
    s1st_05544(0x6067c5c,(*(volatile u32 *)0x06023A18));
    s1st_05544(0x6067c7c,(*(volatile u32 *)0x06023A18));
    s1st_05544(0x6067c9c,(*(volatile u32 *)0x06023A18));
    s1st_05544(0x6067cbc,(*(volatile u32 *)0x06023A18));
  }
  return;
}

ORIG(0x0605E0E0) void f_0605E0E0(void)
{
  int a0;
  dword a0_00;
  int iVar1;
  
  iVar1 = 0;
  s1st_vdp_queue(0x605e834,0x25f00400,0x200);
  a0_00 = 0x25c60000;
  do {
    s1st_decompress(*(int *)(iVar1 * 4 + 0x6067bc0),0x60b0000);
    s1st_dma_copy(a0_00,0x60b0000,0x1200);
    iVar1 = iVar1 + 1;
    a0 = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(a0,0x48,0x40,2,a0_00,0x40);
    a0_00 = a0_00 + 0x1200;
  } while (iVar1 < 0xd);
  return;
}

ORIG(0x0605E58C) void f_0605E58C(int param_1,uint param_2,int param_3)
{
  int iVar1;
  short sVar2;
  short sVar3;
  int *piVar4;
  int iVar5;
  char *pcVar6;
  word wVar7;
  
  wVar7 = 0xa0;
  sVar3 = 0;
  iVar5 = (int)(short)((short)param_2 +
                      ((short)((ulonglong)((longlong)(int)param_2 * 0x2aaaaaab) >> 0x20) +
                      (ushort)((param_2 & 0x80000000) != 0)) * -6);
  if (param_3 != 0) {
    if (param_1 == 0) {
      sVar3 = 0x50;
    }
    wVar7 = 0x50;
  }
  piVar4 = (int *)(iVar5 * 4 + 0x605e7d8);
  iVar1 = *piVar4;
  *(short *)(iVar1 + 0x18) = sVar3 + -8;
  *(short *)(iVar1 + 0xc) = sVar3 + -8;
  iVar1 = *piVar4;
  pcVar6 = (char *)(iVar5 + 0x605e810);
  sVar2 = (short)*pcVar6;
  *(short *)(iVar1 + 0x12) = sVar2;
  *(short *)(iVar1 + 0xe) = sVar2;
  iVar5 = *piVar4;
  sVar3 = wVar7 + sVar3 + -9;
  *(short *)(iVar5 + 0x14) = sVar3;
  *(short *)(iVar5 + 0x10) = sVar3;
  iVar5 = *piVar4;
  sVar3 = *pcVar6 + 0x1d;
  *(short *)(iVar5 + 0x1a) = sVar3;
  *(short *)(iVar5 + 0x16) = sVar3;
  return;
}

ORIG(0x0605E620) void f_0605E620(void)
{
  int iVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  
  iVar4 = 0;
  do {
    piVar3 = (int *)(iVar4 * 4 + 0x605e7d8);
    *(undefined2 *)*piVar3 = 4;
    *(undefined2 *)(*piVar3 + 2) = 0;
    *(word *)(*piVar3 + 4) = 0xab;
    *(word *)(*piVar3 + 6) = 0x8822;
    *(undefined2 *)(*piVar3 + 8) = 0;
    *(word *)(*piVar3 + 10) = 0x920;
    iVar1 = *piVar3;
    *(undefined2 *)(iVar1 + 0x18) = 0xfff8;
    *(undefined2 *)(iVar1 + 0xc) = 0xfff8;
    iVar1 = *piVar3;
    *(word *)(iVar1 + 0x14) = 0x97;
    *(word *)(iVar1 + 0x10) = 0x97;
    iVar1 = *piVar3;
    sVar2 = (short)*(char *)(iVar4 + 0x605e810U);
    *(short *)(iVar1 + 0x12) = sVar2;
    *(short *)(iVar1 + 0xe) = sVar2;
    iVar1 = *piVar3;
    sVar2 = *(char *)(iVar4 + 0x605e810U) + 0x1d;
    *(short *)(iVar1 + 0x1a) = sVar2;
    *(short *)(iVar1 + 0x16) = sVar2;
    iVar4 = iVar4 + 1;
    *(undefined2 *)(*piVar3 + 0x1c) = 0;
    *(undefined2 *)(*piVar3 + 0x1e) = 0;
  } while (iVar4 < 6);
  (*(volatile u16 *)0x06067CBC) = 2;
  (*(volatile u16 *)0x06067CBE) = 0;
  (*(volatile u16 *)0x06067CC0) = 0xa0;
  (*(volatile u16 *)0x06067CC2) = 0xa00;
  (*(volatile u16 *)0x06067CC4) = 0xc000;
  (*(volatile u16 *)0x06067CC6) = 0x940;
  (*(volatile u16 *)0x06067CD4) = 0xff88;
  (*(volatile u16 *)0x06067CC8) = 0xff88;
  (*(volatile u16 *)0x06067CCE) = 0xfff8;
  (*(volatile u16 *)0x06067CCA) = 0xfff8;
  (*(volatile u16 *)0x06067CD0) = 0xffd0;
  (*(volatile u16 *)0x06067CCC) = 0xffd0;
  (*(volatile u16 *)0x06067CD6) = 0x38;
  (*(volatile u16 *)0x06067CD2) = 0x38;
  return;
}

ORIG(0x0605E730) void f_0605E730(int param_1)
{
  if (*(char *)(param_1 + 0x605e76c) != -1) {
    (*(volatile u16 *)0x06067CC4) = (short)param_1 * 0x240U + 0xc000;
    return;
  }
  (*(volatile u16 *)0x06067CC4) = 0xdb00;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_11560 ((s32 (*)())FN1ST(0x06011560))
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
int f_0605E1AC(uint param_1);
void f_0605E418(void);
undefined4 f_0605E478(void);

ORIG(0x0605E1AC) int f_0605E1AC(uint param_1)
{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = 1;
  uVar1 = (int)param_1 / 6 + ((int)param_1 >> 0x1f) + (uint)((param_1 & 0x80000000) != 0);
  param_1 = param_1 + uVar1 * -6;
  f_0605E620();
  iVar4 = -1;
  if ((*(volatile s8 *)0x06067CDC) != '\0') {
    bank_pd_file_load_wait(0x162,0x25c30000);
    f_0605E0E0();
    if ((*(volatile u8 *)0x060214D1) == '\0') {
      bank_pd_file_load_wait(0x164,0x25c30000);
      (*(volatile u8 *)0x0605E771) = 0xff;
      (*(volatile u8 *)0x0605E770) = 0xff;
    }
  }
  bank_pd_file_load(0x199,0x6068000);
  bank_pd_file_load(0x19a,0x6070000);
  s1st_fade_in(0x73,0x1e);
  s1st_task_add(FN(0x0605E074),0x100);
  s1st_task_add(FN(0x0605E178),0x100);
  (*(volatile u32 *)0x06067BF4) = 1;
  s1st_11560();
  do {
    uVar3 = param_1;
    if (iVar2 != 0) {
      iVar2 = 0;
      if (iVar4 == -1) {
        iVar4 = 0;
      }
      else {
        s1st_sound_cmd(0x200);
      }
      f_0605E58C(uVar1,iVar4,0);
      if (1 < (int)uVar1) {
        uVar1 = 0;
      }
      if ((int)uVar1 < 0) {
        uVar1 = 1;
      }
      if (5 < (int)param_1) {
        uVar3 = 0;
        uVar1 = (uint)(uVar1 == 0);
      }
      if (0x7fffffff < param_1) {
        uVar3 = 5;
        uVar1 = (uint)(uVar1 == 0);
      }
      iVar4 = uVar1 * 6 + uVar3;
      f_0605E58C(uVar1,iVar4,1);
      f_0605E730(iVar4);
    }
    s1st_wait_frames(1);
    s1st_11560();
    if (((*(volatile s16 *)0x060214AE) & 0x600) != 0) {
      if (*(char *)(iVar4 + 0x605e76c) != -1) {
LAB_0605e2ec:
        s1st_sound_cmd(0x201);
        (*(volatile s8 *)0x06067CDC) = 0;
        s1st_load_wait();
        s1st_fade_to_black(0x73,0x1e);
        s1st_wait_frames(0xf);
        s1st_task_remove(FN(0x0605E178));
        s1st_task_remove(FN(0x0605E074));
        s1st_sound_cmd(0xf0);
        return iVar4;
      }
      s1st_sound_cmd(0x202);
    }
    param_1 = uVar3;
    if (((*(volatile s16 *)0x060214AE) & 0x100) != 0) {
      uVar1 = 1;
      if (iVar4 == 0xb) goto LAB_0605e2ec;
      param_1 = 5;
      iVar2 = iVar2 + 1;
    }
    if (((*(volatile s16 *)0x060214AE) & 0x1000) != 0) {
      param_1 = param_1 - 1;
      iVar2 = iVar2 + 1;
    }
    if (((*(volatile s16 *)0x060214AE) & 0x2000) != 0) {
      param_1 = param_1 + 1;
      iVar2 = iVar2 + 1;
    }
    if (((*(volatile s16 *)0x060214AE) & 0x4000) != 0) {
      uVar1 = uVar1 - 1;
      iVar2 = iVar2 + 1;
    }
    if (((int)(short)(*(volatile s16 *)0x060214AE) & 0x8000U) != 0) {
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 1;
    }
  } while( true );
}

ORIG(0x0605E418) void f_0605E418(void)
{
  int iVar1;
  
  iVar1 = 0;
  (*(volatile u8 *)0x060214D0) = 0;
  s1st_sound_cmd(0xfa);
  WIDE_BARS(1);   /* the PC's widescreen (W2): the movie select's 320 x 224 VDP1 pictures (0x162, 0x164): black side bars (each
                   * film's are mvp_play's, x002_opening sets them again; off: x002_main) */
  do {
    iVar1 = f_0605E1AC(iVar1);
    if (iVar1 == 0xb) {
      return;
    }
    x002_opening();
    s1st_sound_cmd(0xf9);
  } while (iVar1 != 0xb);
  return;
}

ORIG(0x0605E478) undefined4 f_0605E478(void)
{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  
  puVar3 = (uint *)0x6024340;
  iVar2 = 0;
  x002_cutscene_begin();
  bank_pd_file_load(0x162,0);
  do {
    uVar1 = *puVar3 & 0xffff0000;
    if (((int)0x6043cff < (int)uVar1) && ((int)uVar1 < (int)0x6048d00)) {
      s1st_task_remove(*puVar3);
    }
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 2;
  } while (iVar2 < 0x14);
  iVar2 = x022_actor_get((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x100));
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  (*(volatile s8 *)0x06067CDC) = '\x01';
  f_0605E418();
  (*(volatile u8 *)0x060214D0) = 1;
  s1st_fade_to_black(0x73,0x1e);
  if ((*(volatile s8 *)0x06067CDC) == '\0') {
    bank_pd_file_load(0x189,0x6036800);
    bank_pd_file_load(0x18b,0x603c900);
    bank_pd_file_load(0x18c,0x6043d00);
    bank_pd_file_load(0x18e,0x6054500);
  }
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  s1st_callbacks_reset();
  s1st_load_wait();
  return 0;
}

