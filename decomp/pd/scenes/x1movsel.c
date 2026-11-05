/* X1MOVSEL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())0x06005544)
#define s1st_decompress ((s32 (*)())0x06012FF8)
#define s1st_vdp_queue ((s32 (*)())0x0601700C)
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

