/* X1OPPREM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())0x06005544)
void f_0605E164(void);
void f_0605E5A4(void);
void f_0605E5FC(int param_1,uint param_2);

ORIG(0x0605E164) void f_0605E164(void)
{
  if ((*(volatile s32 *)0x06064FE8) != 9999) {
    (*(volatile s32 *)0x06064FE8) = (*(volatile s32 *)0x06064FE8) + -1;
  }
  if ((*(volatile s32 *)0x06064FE8) < 10) {
    s1st_05544(0x6064ff0,(*(volatile u32 *)0x06023A18) + 0x50000);
  }
  if ((*(volatile s32 *)0x06064FE8) == 0) {
    (*(volatile s32 *)0x06064FE8) = 0xf;
  }
  return;
}

ORIG(0x0605E5A4) void f_0605E5A4(void)
{
  s1st_05544(0x60605f0,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060610,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060630,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060650,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060670,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060690,(*(volatile u32 *)0x06023A18));
  return;
}

ORIG(0x0605E5FC) void f_0605E5FC(int param_1,uint param_2)
{
  char cVar1;
  char cVar2;
  int iVar3;
  short sVar4;
  int *piVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  
  iVar3 = param_1 * 2;
  cVar1 = *(char *)(iVar3 + 0x60606c8);
  sVar6 = (short)cVar1;
  sVar7 = 0x20;
  cVar2 = (&(*(volatile s8 *)0x060606C9))[iVar3];
  sVar8 = (short)cVar2;
  sVar4 = 0x20;
  if (param_2 < 7) {
    switch(param_2) {
    case 0:
      sVar4 = 0x30;
      sVar6 = cVar1 + -8;
      sVar7 = 0x30;
      sVar8 = cVar2 + -8;
      break;
    case 1:
      sVar6 = cVar1 + -0x10;
      sVar8 = cVar2 + -0x10;
      sVar4 = 0x40;
      sVar7 = 0x40;
      break;
    case 2:
      sVar6 = cVar1 + -0xf;
      sVar8 = cVar2 + -0xf;
      sVar4 = 0x3e;
      sVar7 = 0x3e;
      break;
    case 3:
      sVar6 = cVar1 + -0xe;
      sVar8 = cVar2 + -0xe;
      sVar4 = 0x3c;
      sVar7 = 0x3c;
      break;
    case 4:
      sVar6 = cVar1 + -0xd;
      sVar8 = cVar2 + -0xd;
      sVar4 = 0x3a;
      sVar7 = 0x3a;
      break;
    case 5:
      sVar6 = cVar1 + -0xc;
      sVar8 = cVar2 + -0xc;
      sVar4 = 0x38;
      sVar7 = 0x38;
      break;
    case 6:
      sVar6 = cVar1 + -0xb;
      sVar8 = cVar2 + -0xb;
      sVar4 = 0x36;
      sVar7 = 0x36;
    }
  }
  piVar5 = (int *)(param_1 * 4 + 0x60606b0);
  *(short *)(*piVar5 + 0xc) = sVar6;
  *(short *)(*piVar5 + 0xe) = sVar8;
  sVar4 = sVar6 + sVar4 + -1;
  *(short *)(*piVar5 + 0x10) = sVar4;
  *(short *)(*piVar5 + 0x12) = sVar8;
  *(short *)(*piVar5 + 0x14) = sVar4;
  sVar4 = sVar8 + sVar7 + -1;
  *(short *)(*piVar5 + 0x16) = sVar4;
  *(short *)(*piVar5 + 0x18) = sVar6;
  *(short *)(*piVar5 + 0x1a) = sVar4;
  return;
}

