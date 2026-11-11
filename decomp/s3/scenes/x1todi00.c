/* X1TODI00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_FAE8 ((s32 (*)())FN1ST(0x0600FAE8))
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define f_0605FCF8 ((s32 (*)())FN(0x0605FCF8))
#define f_0605FDD0 ((s32 (*)())FN(0x0605FDD0))
#define f_0605FE10 ((s32 (*)())FN(0x0605FE10))
#define f_06060774 ((s32 (*)())FN(0x06060774))
#define f_060609A4 ((s32 (*)())FN(0x060609A4))
int f_0605FEEC(void);

ORIG(0x0605FEEC) int f_0605FEEC(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  word wVar1;
  short sVar2;
  undefined2 uVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  int pipe_r0;
  code *pcVar7;
  uint uVar8;
  short *psVar9;
  int *piVar10;
  dword dVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  uint uVar14;
  undefined4 uVar15;
  
  iVar5 = x002_flag_test(0x13e);
  if (iVar5 == 1) {
    iVar5 = x002_flag_test(0x110);
    if (iVar5 == 0) {
      f_06060774();
      iVar5 = s1st_task_add(FN(0x06060940),0);
      return iVar5;
    }
    iVar5 = f_060609A4();
    return iVar5;
  }
  iVar5 = x002_flag_test(0x110);
  if (iVar5 == 0) {
    return 0;
  }
  if (((*(volatile u16 *)0x060214BA) & 0x800) != 0) {
    iVar6 = x002_flag_test(0x280);
    piVar10 = (*(u16 *volatile *)0x06063810);
    iVar5 = (*(volatile u32 *)0x06062428);
    if (iVar6 == 1) {
      *(undefined2 *)((*(u16 *volatile *)0x06063810) + 8) = **(undefined2 **)((*(volatile u32 *)0x06062428) + 8);
      *(undefined2 *)((int)piVar10 + 0x22) = *(undefined2 *)(*(int *)(iVar5 + 8) + 2);
    }
    else {
      (*(volatile u16 *)0x06063800) = (*(volatile u16 *)0x060637F8);
      (*(volatile u16 *)0x06063802) = (*(volatile u16 *)0x060637FA);
    }
  }
  iVar5 = x002_flag_test(0x112);
  if (iVar5 != 0) {
    iVar5 = x002_flag_test(0x280);
    if (iVar5 == 1) {
      iVar5 = x002_flag_test(0x2ff);
      if (iVar5 == 0) {
        iVar5 = 0;
        do {
          *(undefined2 *)(iVar5 * 2 + 0x6063a30) =
               *(undefined2 *)(*(int *)((*(volatile u32 *)0x06062428) + 4) + iVar5 * 2);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
        iVar5 = 0;
        do {
          *(undefined2 *)(*(int *)((*(volatile u32 *)0x06062428) + 4) + iVar5 * 2) =
               *(undefined2 *)(iVar5 * 8 + 0x60636c0);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
        iVar5 = 0;
        do {
          *(undefined2 *)((int)(*(u16 *volatile *)0x06063810) + iVar5 * 2 + 0x26) =
               *(undefined2 *)(iVar5 * 2 + *(int *)((*(volatile u32 *)0x06062428) + 4));
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
        pcVar7 = (code *)0x602a09c;
LAB_06060262:
        (*pcVar7)(0x2ff);
      }
    }
    else {
      iVar5 = x002_flag_test(0x2ff);
      if (iVar5 == 1) {
        uVar14 = 0;
        do {
          uVar8 = uVar14;
          if ((int)uVar14 < 0) {
            uVar8 = uVar14 + 3;
          }
          *(undefined2 *)(uVar14 * 2 + 0x60636c0) =
               *(undefined2 *)(*(int *)((*(volatile u32 *)0x06062428) + 4) + (short)((uVar8 & 0x3ffff) >> 2) * 2);
          uVar14 = (uint)(short)((short)uVar14 + 1);
        } while ((int)uVar14 < 0x80);
        iVar5 = 0;
        do {
          *(undefined2 *)(*(int *)((*(volatile u32 *)0x06062428) + 4) + iVar5 * 2) =
               *(undefined2 *)(iVar5 * 2 + 0x6063a30);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
        pcVar7 = (code *)0x602a0a8;
        goto LAB_06060262;
      }
    }
    if ((*(volatile s16 *)0x0606235E) != -1) {
      *(short *)((int)(*(u16 *volatile *)0x06063810) + (*(volatile u16 *)0x0606235C) * 2 + 0x26) = (*(volatile u16 *)0x0606235E);
    }
    if (((*(volatile u16 *)0x060214BA) & 0x800) != 0) {
      iVar5 = 0;
      if (((*(volatile u16 *)0x060214BA) & 8) == 0) {
        *(undefined2 *)((int)(*(u16 *volatile *)0x06063810) + (*(volatile u16 *)0x0606235C) * 2 + 0x26) =
             *(undefined2 *)(*(int *)((*(volatile u32 *)0x06062428) + 4) + (*(volatile u16 *)0x0606235C) * 2);
      }
      else {
        do {
          *(undefined2 *)((int)(*(u16 *volatile *)0x06063810) + iVar5 * 2 + 0x26) =
               *(undefined2 *)(iVar5 * 2 + *(int *)((*(volatile u32 *)0x06062428) + 4));
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
      }
    }
    uVar15 = 0;
    if (((*(volatile u16 *)0x06062358) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
      uVar13 = 0;
      uVar12 = 0;
      if (((*(volatile u16 *)0x060214BA) & 0x40) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x400) != 0) {
          uVar15 = 0xffffffff;
        }
      }
      else {
        uVar15 = 1;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x20) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x100) != 0) {
          uVar13 = 0xffffffff;
        }
      }
      else {
        uVar13 = 1;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x10) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x200) != 0) {
          uVar12 = 0xffffffff;
        }
      }
      else {
        uVar12 = 1;
      }
      if ((*(volatile u16 *)0x060214BA) != 0) {
        (*(volatile u16 *)0x06062358) = 3;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x2000) == 0) {
        if ((((*(volatile u16 *)0x060214BA) & 0x1000) != 0) && ((*(volatile u16 *)0x0606235C) = (*(volatile u16 *)0x0606235C) + -1, (*(volatile s16 *)0x0606235C) < 0))
        {
          (*(volatile u16 *)0x0606235C) = 0;
        }
      }
      else {
        (*(volatile u16 *)0x0606235C) = (*(volatile u16 *)0x0606235C) + 1;
        if (0x1f < (*(volatile s16 *)0x0606235C)) {
          (*(volatile u16 *)0x0606235C) = 0x1f;
        }
      }
      iVar5 = 0;
      if (((*(volatile u16 *)0x060214BA) & 8) == 0) {
        f_0605FE10(uVar15,uVar13,uVar12,(int)(*(u16 *volatile *)0x06063810) + (*(volatile u16 *)0x0606235C) * 2 + 0x26);
      }
      else {
        do {
          f_0605FE10(uVar15,uVar13,uVar12,(int)(*(u16 *volatile *)0x06063810) + iVar5 * 2 + 0x26);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
      }
    }
    (*(volatile u16 *)0x0606235E) = -1;
    if (((*(volatile u16 *)0x060214BA) & 0x4000) != 0) {
      psVar9 = (short *)((int)(*(u16 *volatile *)0x06063810) + (*(volatile u16 *)0x0606235C) * 2 + 0x26);
      (*(volatile u16 *)0x0606235E) = *psVar9;
      *psVar9 = 0x1f;
    }
    iVar5 = 0;
    f_0605FDD0();
    s1st_debug_print(0x605febc,0x1c,0xd);
    do {
      if ((((*(volatile u16 *)0x0606235C) == 0) && (iVar5 == 0)) || (((*(volatile u16 *)0x0606235C) == 0x1f && (iVar5 == 2)))) {
        iVar6 = 0;
        do {
          s1st_debug_print(0x605fecc,iVar6 + 0x1c,iVar5 + 0xe);
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < 0xd);
      }
      else {
        iVar6 = iVar5 + 0xe;
        uVar3 = *(undefined2 *)((int)(*(u16 *volatile *)0x06063810) + ((*(volatile u16 *)0x0606235C) + iVar5) * 2 + 0x24);
        s1st_debug_print_dec(0,0x20,iVar6);
        s1st_debug_print_dec(0,0x1d,iVar6);
        s1st_debug_print_dec((uint)uVar3 & 0x1f,0x1a,iVar6);
        s1st_debug_print_dec((int)(*(volatile u16 *)0x0606235C) + iVar5 + -1,0x16,iVar6);
        if (iVar5 == 1) {
          s1st_debug_print(0x605fed0,0x1a,0xf);
        }
      }
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < 3);
    goto LAB_06060534;
  }
  if (((*(volatile u16 *)0x060214BA) & 0x1000) == 0) {
    if (((*(volatile u16 *)0x060214BA) & 0x2000) != 0) {
      iVar5 = x002_flag_test(0x280);
      if (iVar5 != 1) {
        wVar1 = 0xfd28;
        goto LAB_0606001a;
      }
      piVar10 = (*(u16 *volatile *)0x06063810) + 8;
      sVar2 = *(short *)piVar10;
      wVar1 = 0xfd28;
      goto LAB_0605ffd4;
    }
  }
  else {
    iVar5 = x002_flag_test(0x280);
    if (iVar5 == 1) {
      piVar10 = (*(u16 *volatile *)0x06063810) + 8;
      wVar1 = 0x2d8;
      sVar2 = *(short *)piVar10;
LAB_0605ffd4:
      *(word *)piVar10 = sVar2 + wVar1;
    }
    else {
      wVar1 = 0x2d8;
LAB_0606001a:
      (*(volatile u16 *)0x06063800) = (*(volatile u16 *)0x06063800) + wVar1;
    }
  }
  if (((*(volatile u16 *)0x060214BA) & 0x4000) == 0) {
    if (((int)(short)(*(volatile u16 *)0x060214BA) & 0x8000U) != 0) {
      iVar5 = x002_flag_test(0x280);
      if (iVar5 != 1) {
        wVar1 = 0xfd28;
        goto LAB_06060074;
      }
      psVar9 = (short *)((int)(*(u16 *volatile *)0x06063810) + 0x22);
      sVar2 = *psVar9;
      wVar1 = 0xfd28;
      goto LAB_06060068;
    }
  }
  else {
    iVar5 = x002_flag_test(0x280);
    if (iVar5 == 1) {
      psVar9 = (short *)((int)(*(u16 *volatile *)0x06063810) + 0x22);
      wVar1 = 0x2d8;
      sVar2 = *psVar9;
LAB_06060068:
      *psVar9 = sVar2 + wVar1;
    }
    else {
      wVar1 = 0x2d8;
LAB_06060074:
      (*(volatile u16 *)0x06063802) = (*(volatile u16 *)0x06063802) + wVar1;
    }
  }
  bVar4 = false;
  if (((*(volatile u16 *)0x06062358) != 0) && ((*(volatile u16 *)0x0606235A) != 0xc)) goto LAB_06060534;
  if (((*(volatile u16 *)0x060214BA) & 0x40) == 0) {
    if (((*(volatile u16 *)0x060214BA) & 0x400) != 0) {
      iVar5 = *(*(u16 *volatile *)0x06063810);
      dVar11 = 0xfff80000;
      goto LAB_060600b4;
    }
  }
  else {
    dVar11 = 0x80000;
    iVar5 = *(*(u16 *volatile *)0x06063810);
LAB_060600b4:
    *(*(u16 *volatile *)0x06063810) = iVar5 + dVar11;
    bVar4 = true;
  }
  if (((*(volatile u16 *)0x060214BA) & 0x10) == 0) {
    bVar4 = !bVar4;
    if (((*(volatile u16 *)0x060214BA) & 0x200) != 0) {
      iVar5 = (*(u16 *volatile *)0x06063810)[2];
      dVar11 = 0xfff80000;
      goto LAB_060600e2;
    }
  }
  else {
    dVar11 = 0x80000;
    iVar5 = (*(u16 *volatile *)0x06063810)[2];
LAB_060600e2:
    (*(u16 *volatile *)0x06063810)[2] = iVar5 + dVar11;
    bVar4 = false;
  }
  if (bVar4) {
    (*(volatile u16 *)0x0606235A) = 0;
    (*(volatile u16 *)0x06062358) = 0;
  }
  else {
    (*(volatile u16 *)0x0606235A) = (*(volatile u16 *)0x0606235A) + 4;
    if (0xc < (*(volatile s16 *)0x0606235A)) {
      (*(volatile u16 *)0x0606235A) = 0xc;
    }
    (*(volatile u16 *)0x06062358) = 4;
  }
LAB_06060534:
  if (0 < (*(volatile s16 *)0x06062358)) {
    (*(volatile u16 *)0x06062358) = (*(volatile u16 *)0x06062358) + -1;
  }
  (*(volatile u32 *)0x06062408) = 0x3c0000;
  (*(volatile u32 *)0x0606240C) = 0x100000;
  (*(volatile u32 *)0x06062410) = 0xf00000;
  s1st_CC60((int)((*(u16 *volatile *)0x06063810) + 0x1a));
  s1st_FAE8();
  s1st_slCalcPoint((*(volatile u32 *)0x06062408),(*(volatile u32 *)0x0606240C),(*(volatile u32 *)0x06062410),(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  s1st_CC60((int)((*(u16 *volatile *)0x06063810) + 0x1a));
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  iVar5 = x002_flag_test(0x280);
  if (iVar5 == 1) {
    f_0605FCF8(0x6062344,((undefined1 *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),(*(u16 *volatile *)0x06063810) + 8);
    s1st_debug_print_hex((int)*(short *)((*(u16 *volatile *)0x06063810) + 8),0x20,0x16);
    s1st_debug_print_hex((int)*(short *)((int)(*(u16 *volatile *)0x06063810) + 0x22),0x20,0x17);
  }
  else {
    f_0605FCF8(0x6062344,((undefined1 *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),0x6063800);
    s1st_debug_print_hex((int)(*(volatile u16 *)0x06063800),0x20,0x16);
    s1st_debug_print_hex((int)(*(volatile u16 *)0x06063802),0x20,0x17);
  }
  x006_light_set_vector(*(*(u16 *volatile *)0x06063810),(*(u16 *volatile *)0x06063810)[1],(*(u16 *volatile *)0x06063810)[2]);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFC76),0x20,2);
  s1st_debug_print(0x605fed4,0x1e,2);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFC74),0x20,3);
  s1st_debug_print(0x605fedc,0x1e,3);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFCA4),0x20,4);
  s1st_debug_print(0x605fee4,0x1e,4);
  iVar5 = s1st_text_cell_addr(0x1d,0x19);
  s1st_SGL(*(*(u16 *volatile *)0x06063810),iVar5);
  iVar5 = s1st_text_cell_addr(0x1d,0x1a);
  pipe_r0 = ((s32 (*)())s1st_SGL)((*(u16 *volatile *)0x06063810)[2],iVar5);
  return pipe_r0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605EB60 ((s32 (*)())FN(0x0605EB60))
#define f_0605EBE0 ((s32 (*)())FN(0x0605EBE0))
#define f_0605F224 ((s32 (*)())FN(0x0605F224))
#define f_0605F9EC ((s32 (*)())FN(0x0605F9EC))
#define f_0605FEA0 ((s32 (*)())FN(0x0605FEA0))
dword * f_0605E070(void);

ORIG(0x0605E070) dword * f_0605E070(void)
{
  dword *pdVar1;
  
  (*(char * volatile *)0x06062428) = (char *)**(u32 **)0x00290000;
  if ((((int)**(volatile char * volatile *)0x06062428 & 2U) == 0) || (((int)**(volatile char * volatile *)0x06062428 & 0x80U) != 0)) {
    (*(volatile u32 *)0x06062424) = 0x29210c;
    (*(volatile u16 *)0x06062420) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062424) = 0x60a000c;
    (*(volatile u16 *)0x06062420) = (*(volatile u16 *)0x060A0008);
  }
  f_0605EB60();
  f_0605EBE0(0x606147c);
  f_0605F224((int)(char)*(short *)((*(int * volatile *)0x06062428)[3] + 0xc));
  f_0605FEA0();
  x006_set_hooks(0x60614a4);
  f_0605F9EC();
  s1st_CD5C(0x10);
  s1st_DEC0(0x10);
  pdVar1 = (dword *)x006_light_get();
  *(undefined2 *)(pdVar1 + 3) = 0xffd8;
  pdVar1[2] = 0x2000000;
  pdVar1[1] = 0xff900000;
  *pdVar1 = 0xff5c0000;
  return pdVar1;
}

