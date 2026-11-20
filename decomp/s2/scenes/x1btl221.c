/* X1BTL221.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x002_record_load ((s32 (*)())0x0602A1A4)
#define f_0605E1EC ((s32 (*)())FN(0x0605E1EC))
#define f_0605F370 ((s32 (*)())FN(0x0605F370))
#define f_0606012C ((s32 (*)())FN(0x0606012C))
#define f_060601C4 ((s32 (*)())FN(0x060601C4))
#define f_0606023C ((s32 (*)())FN(0x0606023C))
#define f_06061438 ((s32 (*)())FN(0x06061438))
#define f_06062F64 ((s32 (*)())0x06062F64)
undefined4 f_0605E22C(void);
void f_0605E268(ushort param_1,short param_2,int param_3,int param_4);
void f_0605E414(void);
void f_0605E42C(void);
void f_0605E444(void);
void f_0605E45C(void);
void f_0605E474(void);
void f_0605E48C(void);
void f_0605E4A4(void);
void f_0605E4BC(void);
void f_0605E4D4(void);
uint f_0605E50C(short param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E830(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) undefined4 f_0605E8D4(int param_1);
undefined4 f_0605E9FC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605EA7C(void);
undefined4 f_0605EB14(void);
undefined4 f_0605EB3C(void);
undefined4 f_0605EB6C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605EBAC(void);
void f_0605F0E8(void);
void f_0605F1CC(void);
void f_0605F22C(ushort param_1);
undefined4 f_0606105C(short param_1);
bool f_060610C4(short param_1);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) bool f_06061168(undefined2 param_1,short param_2,short param_3);
undefined4 f_06061204(void);

ORIG(0x0605E22C) undefined4 f_0605E22C(void)
{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = (int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
  uVar1 = 0xffffffff;
  if (iVar2 < 0x28) {
    iVar2 = f_0605E1EC(iVar2,0xe5);
    uVar1 = 1;
    if (iVar2 == -1) {
      uVar1 = 0;
    }
  }
  return uVar1;
}

ORIG(0x0605E268) void f_0605E268(ushort param_1,short param_2,int param_3,int param_4)
{
  int iVar1;
  undefined1 *puVar2;
  
  iVar1 = f_0605E22C();
  if (iVar1 == 0) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x012_e19(-1,0x80,param_3,param_4);
    x002_cutscene_end();
    return;
  }
  if (iVar1 != 1) {
    return;
  }
  x002_cutscene_begin();
  x003_msg_arg_set((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),1);
  x003_msg_arg_set(0xe5,2);
  (*(volatile u32 *)0x06023B04) = 0x9a2;
  x012_e19(-1,0x80,param_3,param_4);
  f_060601C4((s16)((int)param_2),0x60619b8);
  f_0606023C((s16)((int)param_2));
  x002_cutscene_end();
  switch(param_1) {
  case 2:
    (*(volatile u8 *)0x060B73A3) = 2;
    puVar2 = (undefined1 *)0x60b89d1;
    break;
  case 3:
    (*(volatile u8 *)0x060B75A3) = 2;
    puVar2 = (undefined1 *)0x60b8ad1;
    break;
  case 4:
    (*(volatile u8 *)0x060B77A3) = 2;
    puVar2 = (undefined1 *)0x60b8bd1;
    break;
  case 5:
    (*(volatile u8 *)0x060B72B1) = 2;
    puVar2 = (undefined1 *)0x60b8958;
    break;
  case 6:
    (*(volatile u8 *)0x060B74B1) = 2;
    puVar2 = (undefined1 *)0x60b8a58;
    break;
  case 7:
    (*(volatile u8 *)0x060B76B1) = 2;
    puVar2 = (undefined1 *)0x60b8b58;
    break;
  case 8:
    (*(volatile u8 *)0x060B78B1) = 2;
    puVar2 = (undefined1 *)0x60b8c58;
    break;
  case 9:
    (*(volatile u8 *)0x060B79BD) = 2;
    puVar2 = (undefined1 *)0x60b8cde;
    break;
  case 10:
    (*(volatile u8 *)0x060B79C5) = 2;
    puVar2 = (undefined1 *)0x60b8ce2;
    break;
  default:
    goto switchD_0605e2f8_default;
  }
  *puVar2 = 0;
switchD_0605e2f8_default:
  x002_flag_set(param_1 + 0x28e);
  return;
}

ORIG(0x0605E414) void f_0605E414(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(2,0xa5);
  return;
}

ORIG(0x0605E42C) void f_0605E42C(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(3,0xa4);
  return;
}

ORIG(0x0605E444) void f_0605E444(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(4,0xa3);
  return;
}

ORIG(0x0605E45C) void f_0605E45C(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(5,0xa8);
  return;
}

ORIG(0x0605E474) void f_0605E474(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(6,0xa7);
  return;
}

ORIG(0x0605E48C) void f_0605E48C(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(7,0xa6);
  return;
}

ORIG(0x0605E4A4) void f_0605E4A4(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(8,0xa9);
  return;
}

ORIG(0x0605E4BC) void f_0605E4BC(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(9,0xaa);
  return;
}

ORIG(0x0605E4D4) void f_0605E4D4(void)
{
  undefined4 uVar1;
  
  ((s32 (*)())f_0605E268)(10,0xab);
  return;
}

ORIG(0x0605E50C) uint f_0605E50C(short param_1,undefined4 param_2,int param_3,int param_4)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  word wVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  short sVar7;
  word *pwVar6;
  word *pwVar8;
  undefined2 *puVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  
  pwVar6 = ((word *)((u8 *)pipe_frame + 0x0));
  pwVar8 = ((word *)((u8 *)pipe_frame + 0x0));
  (*(int *)((u8 *)pipe_frame + 0x8)) = (int)param_1;
  (*(int *)((u8 *)pipe_frame + 0xC)) = 0;
  sVar7 = 0;
  uVar12 = 0;
  do {
    iVar4 = x002_flag_test((uVar12 & 0xffff) + 0x2a0);
    if (iVar4 == 1) {
      sVar7 = sVar7 + 1;
    }
    uVar12 = uVar12 + 1;
    uVar15 = 0;
  } while ((int)uVar12 < 0xd);
  do {
    if (*(short *)(uVar15 * 2 + 0x6061944) == (*(int *)((u8 *)pipe_frame + 0x8))) break;
    uVar15 = (uint)(short)((short)uVar15 + 1);
  } while ((int)uVar15 < 0xd);
  if ((int)uVar15 < 0xd) {
    iVar4 = x002_flag_test((uVar15 & 0xffff) + 0x2a0);
    if (iVar4 == 0) {
      iVar4 = x002_get_unit_record((int)*(short *)(uVar15 * 2 + 0x6061960));
      iVar5 = x002_get_unit_record((int)*(short *)(uVar15 * 2 + 0x6061944));
      sVar7 = *(short *)(iVar4 + 0x2c);
      if (sVar7 != 0) {
        sVar1 = *(short *)(iVar5 + 0x2c);
        if (sVar1 != 0) {
          *(short *)(iVar5 + 0x2c) = 0;
          iVar11 = 0;
          iVar10 = iVar5;
          do {
            if (*(short *)(iVar10 + 0x30) == 0) {
              *(short *)(iVar10 + 0x30) = sVar1;
              s1st_debug_print(0x605e4ec,0x18,0x17);
              break;
            }
            iVar11 = iVar11 + 1;
            iVar10 = iVar10 + 2;
          } while (iVar11 < 4);
          if (3 < iVar11) {
            *(short *)(iVar4 + 0x38) = sVar1;
            s1st_debug_print(0x605e4f8,0x18,0x17);
          }
        }
        *(short *)(iVar5 + 0x2c) = sVar7;
      }
      sVar7 = *(short *)(iVar4 + 0x2e);
      if (sVar7 != 0) {
        sVar1 = *(short *)(iVar5 + 0x2e);
        if (sVar1 != 0) {
          *(short *)(iVar5 + 0x2e) = 0;
          iVar11 = 0;
          iVar10 = iVar5;
          do {
            if (*(short *)(iVar10 + 0x30) == 0) {
              *(short *)(iVar10 + 0x30) = sVar1;
              break;
            }
            iVar11 = iVar11 + 1;
            iVar10 = iVar10 + 2;
          } while (iVar11 < 4);
          if (3 < iVar11) {
            *(short *)(iVar4 + 0x3a) = sVar1;
          }
        }
        *(short *)(iVar5 + 0x2e) = sVar7;
      }
      iVar11 = 0;
      iVar13 = 0;
      iVar10 = iVar4;
      do {
        if (*(short *)(iVar10 + 0x30) != 0) {
          iVar11 = iVar11 + 1;
        }
        iVar13 = iVar13 + 1;
        iVar10 = iVar10 + 2;
      } while (iVar13 < 4);
      iVar13 = 0;
      iVar14 = 0;
      iVar10 = iVar5;
      do {
        if (*(short *)(iVar10 + 0x30) != 0) {
          iVar13 = iVar13 + 1;
        }
        iVar14 = iVar14 + 1;
        iVar10 = iVar10 + 2;
      } while (iVar14 < 4);
      iVar10 = 0;
      iVar14 = 0;
      do {
        *pwVar6 = 0;
        iVar14 = iVar14 + 1;
        pwVar6 = pwVar6 + 1;
      } while (iVar14 < 4);
      iVar14 = 0;
      do {
        if (iVar11 + -4 + iVar13 <= iVar10) break;
        wVar2 = *(word *)(iVar5 + 0x30);
        if (wVar2 != 0) {
          if (wVar2 == 0xe5) {
            (*(int *)((u8 *)pipe_frame + 0xC)) = (int)(short)((short)(*(int *)((u8 *)pipe_frame + 0xC)) + 1);
          }
          else {
            *(word *)(iVar5 + 0x30) = 0;
            ((word *)((u8 *)pipe_frame + 0x0))[iVar14] = wVar2;
            iVar10 = iVar10 + 1;
          }
        }
        iVar14 = iVar14 + 1;
        iVar5 = iVar5 + 2;
      } while (iVar14 < 4);
      x002_unit_recalc((*(int *)((u8 *)pipe_frame + 0x8)));
      iVar11 = 0;
      iVar10 = 0;
      iVar5 = iVar4;
      do {
        if ((*(int *)((u8 *)pipe_frame + 0xC)) + iVar11 < 4) {
          if (*(short *)(iVar5 + 0x30) != 0) {
            x002_give_item((*(int *)((u8 *)pipe_frame + 0x8)),(int)*(short *)(iVar5 + 0x30));
            iVar11 = (int)(short)((short)iVar11 + 1);
          }
        }
        else {
          iVar13 = 0;
          pwVar6 = ((word *)((u8 *)pipe_frame + 0x0));
          do {
            iVar13 = iVar13 + 1;
            if (*pwVar6 == 0) {
              *pwVar6 = *(short *)(iVar5 + 0x30);
              s1st_debug_print(0x605e504,0x18,0x18);
              break;
            }
            pwVar6 = pwVar6 + 1;
          } while (iVar13 < 4);
        }
        iVar10 = iVar10 + 1;
        iVar5 = iVar5 + 2;
      } while (iVar10 < 4);
      s1st_debug_print_dec((*(int *)((u8 *)pipe_frame + 0xC)),0x18,0x14);
      s1st_debug_print_dec((s16)(iVar11),0x18,0x15);
      puVar9 = (undefined2 *)(iVar4 + 0x3c);
      iVar4 = 0;
      do {
        uVar3 = *pwVar8;
        pwVar8 = pwVar8 + 1;
        iVar4 = iVar4 + 1;
        *puVar9 = uVar3;
        puVar9 = puVar9 + 1;
      } while (iVar4 < 4);
      x002_unit_recalc((*(int *)((u8 *)pipe_frame + 0x8)));
      x002_unit_recalc((int)*(short *)(uVar15 * 2 + 0x6061960));
    }
    else {
      iVar4 = x002_get_unit_record(0x8a);
      uVar15 = 0xffffffff;
      if (*(short *)(iVar4 + 0x82) != 0) {
        x002_cutscene_begin();
        if (sVar7 < 0xd) {
          (*(volatile u32 *)0x06023B04) = 0x9a3;
        }
        else {
          (*(volatile u32 *)0x06023B04) = 0x9a4;
        }
        x012_e19(-1,0x80,param_3,param_4);
        x002_cutscene_end();
        uVar15 = 0xffffffff;
      }
    }
  }
  else {
    uVar15 = 0xffffffff;
  }
  return uVar15;
}

ORIG(0x0605E830) void f_0605E830(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  ushort uVar1;
  int a0;
  
  a0 = (int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
  uVar1 = ((s32 (*)())f_0605E50C)(a0);
  if (uVar1 != 0xffff) {
    x002_flag_set(uVar1 + 0x2a0);
    x002_cutscene_begin();
    s1st_sound_cmd(0x108);
    x003_msg_arg_set(a0,1);
    x003_msg_arg_set(0xe5,2);
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    x012_e19(-1,0x80,param_3,param_4);
    s1st_jingle_wait();
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E8D4) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) undefined4 f_0605E8D4(int param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined2 *puVar5;
  uint uVar6;
  short *psVar7;
  int iVar8;
  
  if (param_1 == 0) {
    uVar6 = 0;
    psVar7 = (short *)0x6061944;
    iVar8 = 0;
    do {
      if (*psVar7 == -1) break;
      x002_record_backup((int)*psVar7);
      x002_record_load((int)*(short *)(iVar8 + 0x6061960U));
      iVar2 = x002_get_unit_record((int)*(short *)(iVar8 + 0x6061960U));
      puVar5 = (undefined2 *)(iVar2 + 0x38);
      iVar2 = 0;
      do {
        *puVar5 = 0;
        iVar2 = iVar2 + 1;
        puVar5 = puVar5 + 1;
      } while (iVar2 < 6);
      sVar1 = *psVar7;
      if (((sVar1 == 0x14) || (sVar1 == 0x16)) || (sVar1 == 0x23)) {
        x002_flag_set((uVar6 & 0xffff) + 0x2a0);
      }
      iVar2 = x002_force_nibble_get((int)*psVar7 << 2);
      if (iVar2 == 0) {
        x002_flag_set((uVar6 & 0xffff) + 0x2a0);
      }
      psVar7 = psVar7 + 1;
      uVar6 = uVar6 + 1;
      iVar8 = iVar8 + 2;
    } while ((int)uVar6 < 0xd);
    iVar8 = 0;
    psVar7 = (short *)0x606197c;
    do {
      if (*psVar7 == -1) {
        return 0;
      }
      iVar3 = x002_get_unit_record((int)*psVar7);
      iVar4 = 0;
      iVar2 = iVar3;
      do {
        *(undefined2 *)(iVar2 + 0x30) = 0;
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + 2;
      } while (iVar4 < 4);
      iVar4 = 0;
      iVar2 = iVar3;
      do {
        *(undefined2 *)(iVar2 + 0x2c) = 0;
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + 2;
      } while (iVar4 < 2);
      if (*(short *)(iVar3 + 0x82) < 1) {
        *(short *)(iVar3 + 0x82) = 1;
      }
      sVar1 = *psVar7;
      psVar7 = psVar7 + 1;
      x002_unit_recalc((int)sVar1);
      iVar8 = iVar8 + 1;
    } while (iVar8 < 10);
  }
  return 0;
}

ORIG(0x0605E9FC) undefined4 f_0605E9FC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int unaff_r9;
  int in_pr;
  
  f_0605F370();
  iVar1 = x002_get_unit_record(0x8a);
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x8a), *(char *)(iVar1 + 0x99) != '\0')) {
    x002_cutscene_begin();
    x012_ai_strategy_magic(0x8a,1,param_3,param_4);
    (*(volatile u32 *)0x06023B04) = 0x99f;
    x012_e19(0x8a,0x80,param_3,param_4);
    x002_cutscene_end();
  }
  return 0;
}

#if OPT_FIX_PRISON_GLITCH
/* option FIX_PRISON_GLITCH: the Saraband Key (found on a guard), and the message shown when items go to HQ (the user,
 * 17 Nov 2026: "a message to clarify"): its text is the project's line "prison_hq" (data/text/added_lines.csv, the
 * user's wording), which tools/text/added_lines.py appends to the battle's text bank (S2's X5BTL211, the port's _2T02CA) at
 * this id in a build with the switch. A system window as X007's defeat message, typed, closed by a button (code 2) */
#define PRISON_KEY      0xe5
#define PRISON_HQ_MSG   0x9b0
#define prison_hq_say() x003_msg_window(PRISON_HQ_MSG, 0xa0, 0x58, 1)

/* victory (slot 9): as the original, the things given back to every prisoner still in the force (f_0605F1CC), then
 * the stash of the prisoners whose flag 0x2A0+index is set sent to HQ; the message when HQ took any of it */
ORIG(0x0605EA7C) __attribute__((optimize("no-bit-tests"))) undefined4 f_0605EA7C(void)
{
  short id;
  short *st;
  int i;
  int k;
  int hq;

  f_0605F1CC();
  hq = 0;
  for (i = 0; i < 0xd; i++) {
    id = ((short *)0x6061944)[i];
    if (id == -1) break;
    if ((id == 0x14) || (id == 0x16) || (id == 0x23) || (x002_flag_test(i + 0x2a0) == 0)) continue;
    st = (short *)(x002_get_unit_record(((short *)0x6061960)[i]) + 0x38);
    for (k = 0; k < 6; k++) {
      if ((st[k] != 0) && (x002_depot_add(st[k]) == 0)) hq++;
    }
  }
  if (hq != 0) prison_hq_say();
  return 0;
}
#else
ORIG(0x0605EA7C) undefined4 f_0605EA7C(void)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  uint uVar5;
  
  uVar5 = 0;
  f_0605F1CC();
  do {
    sVar1 = *(short *)(uVar5 * 2 + 0x6061944);
    if (sVar1 == -1) {
      return 0;
    }
    if ((((sVar1 != 0x14) && (sVar1 != 0x16)) && (sVar1 != 0x23)) &&
       (iVar2 = x002_flag_test((uVar5 & 0xffff) + 0x2a0), iVar2 != 0)) {
      iVar3 = 0;
      iVar2 = x002_get_unit_record((int)*(short *)(uVar5 * 2 + 0x6061960));
      psVar4 = (short *)(iVar2 + 0x38);
      do {
        if (*psVar4 != 0) {
          x002_depot_add((int)*psVar4);
        }
        iVar3 = iVar3 + 1;
        psVar4 = psVar4 + 1;
      } while (iVar3 < 6);
    }
    uVar5 = uVar5 + 1;
  } while ((int)uVar5 < 0xd);
  return 0;
}
#endif

ORIG(0x0605EB14) undefined4 f_0605EB14(void)
{
  f_0605F0E8();
  x002_force_bench(0x23);
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605EB3C) undefined4 f_0605EB3C(void)
{
  f_0605F0E8();
  x002_force_bench(0x23);
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605EB6C) undefined4 f_0605EB6C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ab;
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EBAC) undefined4 f_0605EBAC(void)
{
  int iVar1;
  
  iVar1 = 2;
  do {
    f_0605F22C((s16)((int)(short)iVar1));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0xb);
  return 0;
}

#if OPT_FIX_PRISON_GLITCH
/* option FIX_PRISON_GLITCH (options.h), the user, 16 Nov 2026: Egress (slot 11) and defeat (slot 10) merge instead of
 * copying the init's backup over the 13 (list A 0x06061944, their backups list B 0x06061960, whose +0x38-+0x43 is the
 * reclaim's stash: weapon, accessory, 4 items that didn't fit when f_0605E50C gave the things back).
 * - The prisoners still in the force are parked (nibble 3), as the original does.
 * - Medion, 22 and 35 were never stripped: they keep what they hold.
 * - A prisoner whose things were not given back (flag 0x2A0+index clear; or force nibble 0, whose flag the init set)
 *   gets the backup's weapon, accessory and four items back in their places. What he found and held there is set
 *   aside: the pack's items, and a found weapon or accessory where the backup has one (as the reclaim moves it).
 * - A prisoner whose things were given back keeps his record (a used booster stays used); his stash is set aside.
 * - What is set aside goes into his free item slots. Beyond what they hold, HQ (the depot, where the victory slot
 *   sends the stash) takes the rest; an item HQ refuses (its count full) takes a free slot first, else it is left
 *   out. The backup's own things never make way for a found one (one corner: the reclaim stashes one of the backup's
 *   items when the Saraband Key holds a slot; key still held, bag full and HQ refusing it, that item is left out;
 *   the user, 17 Nov 2026: "leave it").
 * - Set aside in the order weapon, accessory, then the bag's (the user, 17 Nov 2026: "keep that order").
 * - The Saraband Key held by a prisoner whose things were not given back stays in his bag (the user, 17 Nov 2026:
 *   "held key should stay in bag"): his things come back around it, and when his own four fill the bag the last of
 *   them is set aside in its place (to HQ), as the reclaim (f_0605E50C) stashes it.
 * - When HQ took anything, the message (prison_hq_say; the user, 17 Nov 2026: "a message to clarify"). */
ORIG(0x0605F0E8) __attribute__((optimize("no-bit-tests"))) void f_0605F0E8(void)
{
  short id;
  short *live;
  short *bk;
  short found[6];
  int i;
  int k;
  int n;
  int nfree;
  int keys;
  int hq;

  for (i = 0; i < 10; i++) {
    id = ((short *)0x606197c)[i];
    if (id == -1) break;
    k = x002_force_nibble_get(id << 2);
    if (((short)k == 2) || ((short)k == 10)) {
      x002_force_nibble_set(id << 2,3);
    }
  }
  hq = 0;
  for (i = 0; i < 0xd; i++) {
    id = ((short *)0x6061944)[i];
    if (id == -1) break;
    if ((id == 0x14) || (id == 0x16) || (id == 0x23)) continue;
    live = (short *)(x002_get_unit_record(id) + 0x2c);                         /* +0x2C, +0x2E worn; +0x30.. items */
    bk = (short *)(x002_get_unit_record(((short *)0x6061960)[i]) + 0x2c);      /* the backup; +0x38.. the stash */
    n = 0;
    if ((x002_flag_test(i + 0x2a0) == 0) || (x002_force_nibble_get(id << 2) == 0)) {
      keys = 0;
      for (k = 0; k < 6; k++) {
        if ((k >= 2) || (bk[k] != 0)) {
          if (live[k] == PRISON_KEY) keys++;
          else if (live[k] != 0) found[n++] = live[k];
          live[k] = bk[k];
        }
      }
      for (; keys > 0; keys--) {                                               /* the key back in the bag */
        if (x002_give_item(id, PRISON_KEY) < 0) {                              /* full: his last own item set aside */
          found[n++] = live[5];
          live[5] = PRISON_KEY;
        }
      }
    }
    else {
      for (k = 6; k < 12; k++) {
        if (bk[k] != 0) found[n++] = bk[k];
        bk[k] = 0;
      }
    }
    nfree = 0;
    for (k = 2; k < 6; k++) {
      if (live[k] == 0) nfree++;
    }
    for (k = 0; k < n; k++) {
      if ((n - k > nfree) && (x002_depot_add(found[k]) == 0)) {               /* more than the free slots: HQ */
        hq++;
        continue;
      }
      if (x002_give_item(id, found[k]) >= 0) nfree--;                         /* a free slot; else left out */
    }
    x002_unit_recalc(id);
  }
  if (hq != 0) prison_hq_say();
}
#else
ORIG(0x0605F0E8) void f_0605F0E8(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  int iVar9;
  
  iVar9 = 0;
  do {
    psVar8 = (short *)(iVar9 * 2 + 0x606197c);
    iVar3 = (int)*psVar8;
    if (iVar3 == -1) break;
    iVar3 = x002_force_nibble_get(iVar3 << 2);
    if (((short)iVar3 == 2) || ((short)iVar3 == 10)) {
      x002_force_nibble_set((int)*psVar8 << 2,3);
    }
    iVar9 = iVar9 + 1;
  } while (iVar9 < 10);
  iVar9 = 0;
  do {
    psVar8 = (short *)(iVar9 * 2 + 0x6061944);
    if (*psVar8 == -1) {
      return;
    }
    iVar1 = x002_get_unit_record((int)*(short *)(iVar9 * 2 + 0x6061960));
    iVar2 = x002_get_unit_record((int)*psVar8);
    iVar6 = 0;
    iVar3 = iVar2;
    iVar7 = iVar1;
    do {
      puVar4 = (undefined2 *)(iVar3 + 0x30);
      puVar5 = (undefined2 *)(iVar7 + 0x30);
      iVar7 = iVar7 + 2;
      iVar3 = iVar3 + 2;
      iVar6 = iVar6 + 1;
      *puVar4 = *puVar5;
    } while (iVar6 < 4);
    iVar3 = 0;
    do {
      puVar4 = (undefined2 *)(iVar2 + 0x2c);
      puVar5 = (undefined2 *)(iVar1 + 0x2c);
      iVar1 = iVar1 + 2;
      iVar2 = iVar2 + 2;
      iVar3 = iVar3 + 1;
      *puVar4 = *puVar5;
    } while (iVar3 < 2);
    iVar3 = iVar9 * 2;
    iVar9 = iVar9 + 1;
    x002_unit_recalc((int)*(short *)(iVar3 + 0x6061944));
  } while (iVar9 < 0xd);
  return;
}
#endif

ORIG(0x0605F1CC) void f_0605F1CC(void)
{
  int iVar1;
  int iVar2;
  short *psVar3;
  
  iVar2 = 0;
  do {
    psVar3 = (short *)(iVar2 * 2 + 0x6061944);
    iVar1 = (int)*psVar3;
    if (iVar1 == -1) break;
    iVar1 = x002_force_nibble_get(iVar1 << 2);
    if (((short)iVar1 == 2) || ((short)iVar1 == 10)) {
#if OPT_FIX_PRISON_GLITCH
      /* option FIX_PRISON_GLITCH, the user, 16 Nov 2026 ("Overflow to HQ also"): a prisoner whose things come back only
       * here (flag 0x2A0+index clear) is marked as the field's reclaim marks one (f_0605E830), so the victory slot
       * (f_0605EA7C) sends what didn't fit his bag (the reclaim's stash) to HQ as it does for the others; the original
       * left it in the backup record, lost */
      iVar1 = ((s32 (*)())f_0605E50C)((int)*psVar3);
      if ((ushort)iVar1 != 0xffff) {
        x002_flag_set(iVar1 + 0x2a0);
      }
#else
      ((s32 (*)())f_0605E50C)((int)*psVar3);
#endif
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xd);
  x002_force_party_resize(0xc);
  return;
}

ORIG(0x0605F22C) void f_0605F22C(ushort param_1)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(param_1 + 0x28e);
  if (iVar1 != 0) {
    switch(param_1) {
    case 2:
      (*(volatile u8 *)0x060B73A3) = 2;
      uVar2 = 0xa5;
      (*(volatile u8 *)0x060B89D1) = 0;
      break;
    case 3:
      (*(volatile u8 *)0x060B75A3) = 2;
      uVar2 = 0xa4;
      (*(volatile u8 *)0x060B8AD1) = 0;
      break;
    case 4:
      (*(volatile u8 *)0x060B77A3) = 2;
      uVar2 = 0xa3;
      (*(volatile u8 *)0x060B8BD1) = 0;
      break;
    case 5:
      (*(volatile u8 *)0x060B72B1) = 2;
      uVar2 = 0xa8;
      (*(volatile u8 *)0x060B8958) = 0;
      break;
    case 6:
      (*(volatile u8 *)0x060B74B1) = 2;
      uVar2 = 0xa7;
      (*(volatile u8 *)0x060B8A58) = 0;
      break;
    case 7:
      (*(volatile u8 *)0x060B76B1) = 2;
      uVar2 = 0xa6;
      (*(volatile u8 *)0x060B8B58) = 0;
      break;
    case 8:
      (*(volatile u8 *)0x060B78B1) = 2;
      uVar2 = 0xa9;
      (*(volatile u8 *)0x060B8C58) = 0;
      break;
    case 9:
      (*(volatile u8 *)0x060B79BD) = 2;
      uVar2 = 0xaa;
      (*(volatile u8 *)0x060B8CDE) = 0;
      break;
    case 10:
      (*(volatile u8 *)0x060B79C5) = 2;
      (*(volatile u8 *)0x060B8CE2) = 0;
      uVar2 = 0xab;
      break;
    default:
      goto switchD_0605f254_default;
    }
    iVar1 = f_0606012C(uVar2);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
switchD_0605f254_default:
  return;
}

ORIG(0x0606105C) undefined4 f_0606105C(short param_1)
{
  int iVar1;
  
  if (((int)param_1 - 0x8aU & 0xffff) < 5) {
    iVar1 = x002_get_unit_record(0x87);
    if (((*(short *)(iVar1 + 0x82) < 1) &&
        (iVar1 = x002_get_unit_record(0x88), *(short *)(iVar1 + 0x82) < 1)) &&
       (iVar1 = x002_get_unit_record(0x89), *(short *)(iVar1 + 0x82) < 1)) {
      x012_unit_set_ai_mode((s16)((int)param_1),1);
    }
  }
  return 0;
}

ORIG(0x060610C4) bool f_060610C4(short param_1)
{
  int iVar1;
  bool bVar2;
  bool bVar3;
  
  iVar1 = x002_get_unit_record((s16)((int)param_1));
  if (*(byte *)(iVar1 + 0x98) < 0x80) {
switchD_060610f0_default:
    bVar2 = false;
  }
  else {
    switch((int)param_1) {
    case 0x81:
    case 0x82:
      bVar3 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x01';
      break;
    case 0x83:
    case 0x84:
      bVar3 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x02';
      break;
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
    case 0x8a:
    case 0x8b:
    case 0x8c:
    case 0x8d:
      bVar3 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x03';
      break;
    case 0x8e:
    case 0x8f:
    case 0x90:
      bVar3 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x05';
      break;
    default:
      goto switchD_060610f0_default;
    }
    bVar2 = false;
    if (bVar3 != false) {
      bVar2 = bVar3;
    }
  }
  return bVar2;
}

ORIG(0x06061168) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) bool f_06061168(undefined2 param_1,short param_2,short param_3)
{
  short sVar1;
  undefined4 uVar2;
  
  switch(param_1) {
  case 0x81:
  case 0x82:
  case 0x85:
  case 0x86:
  case 0x8e:
  case 0x8f:
  case 0x90:
    uVar2 = 0;
    break;
  case 0x83:
  case 0x84:
  case 0x87:
  case 0x88:
  case 0x89:
  case 0x8a:
  case 0x8b:
  case 0x8c:
  case 0x8d:
    uVar2 = 1;
    break;
  default:
    return true;
  }
  sVar1 = f_06061438(uVar2,(int)param_2,(int)param_3);
  return sVar1 != 0;
}

ORIG(0x06061204) undefined4 f_06061204(void)
{
  u32 pipe_frame[47];   /* the stack locals at Ghidra's offsets */
  short sVar3;
  int iVar1;
  uint uVar2;
  undefined1 uVar4;
  undefined2 *puVar5;
  int iVar6;
  int iVar7;
  
  sVar3 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar6 = 0;
  iVar7 = 6;
  if (0 < sVar3) {
    do {
      iVar1 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar6]);
      *(undefined1 *)(iVar1 + 0x98) = 2;
      switch(((short *)((u8 *)pipe_frame + 0x0))[iVar6]) {
      case 0x14:
        *(char *)(iVar1 + 0x7c) = (char)(*(volatile s16 *)0x06062F54);
        uVar4 = (undefined1)(*(volatile s16 *)0x06062F56);
        goto LAB_06061290;
      case 0x15:
        puVar5 = (undefined2 *)0x6062f60;
        break;
      case 0x16:
        *(char *)(iVar1 + 0x7c) = (char)(*(volatile s16 *)0x06062F58);
        uVar4 = (undefined1)(*(volatile s16 *)0x06062F5A);
LAB_06061290:
        *(undefined1 *)(iVar1 + 0x7e) = uVar4;
        goto LAB_060612d2;
      case 0x17:
        puVar5 = (undefined2 *)0x6062f5c;
        break;
      default:
        *(char *)(iVar1 + 0x7c) = (char)*(undefined2 *)(iVar7 * 4 + 0x6062f54);
        *(char *)(iVar1 + 0x7e) = (char)(&(*(volatile s16 *)0x06062F56))[iVar7 * 2];
        iVar7 = (int)(short)((short)iVar7 + 1);
        goto LAB_060612d2;
      case 0x1d:
        puVar5 = (undefined2 *)0x6062f64;
      }
      *(char *)(iVar1 + 0x7c) = (char)*puVar5;
      *(char *)(iVar1 + 0x7e) = (char)puVar5[1];
LAB_060612d2:
      iVar6 = (int)(short)((short)iVar6 + 1);
    } while (iVar6 < sVar3);
  }
  uVar2 = x002_force_nibble_get(0x8c);
  if ((uVar2 & 7) != 0) {
    iVar6 = x002_get_unit_record(0x23);
    *(char *)(iVar6 + 0x7c) = (char)(*(volatile s16 *)0x06062F68);   /* 15 Nov 2026: the original reads the halfword at 0x06062F68 (0x060612F8); the C stored the function macro's low byte */
    *(char *)(iVar6 + 0x7e) = (char)(*(volatile s16 *)0x06062F6A);
    *(undefined1 *)(iVar6 + 0x7d) = 0;
    *(undefined4 *)(iVar6 + 0x74) = 0xf;
    *(undefined1 *)(iVar6 + 0x52) = 0;
    *(undefined1 *)(iVar6 + 0x98) = 2;
    *(undefined1 *)(iVar6 + 0x99) = 1;
    *(undefined1 *)(iVar6 + 0x97) = 0;
    *(undefined1 *)(iVar6 + 0xa5) = 0;
    *(undefined2 *)(iVar6 + 0x80) = 0;
    *(undefined2 *)(iVar6 + 0x82) = *(undefined2 *)(iVar6 + 0x10);
    x002_force_party_resize(0xd);
    uVar2 = x002_force_nibble_get(0x8c);
    x002_force_nibble_set(0x8c,uVar2 & 7);
  }
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06072C3C)
#define FUN_06070480 ((s32 (*)())0x06070480)
undefined4 f_0605EBD4(int param_1);
undefined4 f_0605EF7C(int param_1);

ORIG(0x0605EBD4) undefined4 f_0605EBD4(int param_1)
{
  /* funcdiff: --stub 06070474=0,060701E0=0,06070150=0x060E0000,060701B0=0,060701A4=0,0607015C=0,06070210=0,06070198=0,06070180=0,0607018C=0,0607024C=0,0607027C=0,06070288=0,060700E4=0,06070000=0,06070060=0,06070084=0,060368A8=0,06036914=0,06070480=0 --nargs 06070474=2,060701E0=2,06070150=1,060701B0=2,060701A4=3,0607015C=3,06070210=2,06070198=1,06070180=1,0607018C=3,0607024C=2,0607027C=4,06070288=0,060700E4=2,06070000=1,06070480=1,06036914=2,060368A8=4 --stub-captured */
  /* scene cutscene: x022 exports stubbed, nargs are the real counts */
  int unit;
  int rec;
  int actor;
  int n;
  int flag;
  short *list;

  flag = 0;
  list = (short *)0x60c8000;
  if (param_1 == 1) {
    n = 0;
    x002_cutscene_begin();
    while (1) {
      unit = *list++;
      if (unit == -1) break;
      (*(u16 **)0x0603CA80)[1] = 0x3333;
      x022_camera_move(0x36c0000, -1, 0x3ec0000, 1);
      n = n + 1;
      x022_camera_wait();
      rec = x002_get_unit_record(unit);
      *(u8 *)(rec + 0x99) = 1;
      *(u8 *)(rec + 0x98) = 2;
      actor = x022_actor_get(unit);
      *(u8 *)(actor + 0x61) = 0;
      x022_actor_set_speed(unit, 0x80000, 0x40000);
      s1st_sound_cmd(0x22e);
      x022_actor_set_pos(unit, 0x38c0000, 0x3ec0000);
      x022_actor_turn_to(unit, -0x4000);
      x022_wait(0x10);
      x022_actor_set_anim(unit, 2);
      x022_actor_walk_to(unit, 0x36c0000, 0x3ec0000);
      x022_actor_wait_move(unit);
      x022_actor_set_anim(unit, 1);
      x022_actor_set_anim(unit, 2);
      x022_actor_walk_to(unit, ((uint)*(u8 *)(rec + 0x7c) * 0x20 + 0x10) * 0x10000,
                         ((uint)*(u8 *)(rec + 0x7e) * 0x20 + 0x10) * 0x10000);
      x022_actor_wait_move(unit);
      x022_actor_set_anim(unit, 1);
      x022_actor_turn_to(unit, -0x4000);
      FUN_06070480(unit);
      x003_msg_arg_set(unit, 1);
      x003_msg_window(0x97c, 0xa0, 0x90, 1);
      if (n > 0x1f) break;
    }
  }
  else {
    if (param_1 != 2) {
      return 0;
    }
    n = 0;
    x002_cutscene_begin();
    while (1) {
      unit = *list++;
      if (unit == -1) break;
      s1st_debug_print_dec(unit, 0x18, 0x18);
      if (unit == 0x8a) {
        flag = 1;
      }
      (*(u16 **)0x0603CA80)[1] = 0xcccd;
      x022_camera_move(0x4ac0000, -1, 0x56c0000, 1);
      n = n + 1;
      x022_camera_wait();
      rec = x002_get_unit_record(unit);
      *(u8 *)(rec + 0x99) = 1;
      *(u8 *)(rec + 0x98) = 2;
      actor = x022_actor_get(unit);
      *(u8 *)(actor + 0x61) = 0;
      x022_actor_set_speed(unit, 0x80000, 0x40000);
      s1st_sound_cmd(0x22e);
      x022_actor_set_pos(unit, 0x48c0000, 0x56c0000);
      x022_actor_turn_to(unit, 0x4000);
      x022_wait(0x10);
      x022_actor_set_anim(unit, 2);
      x022_actor_walk_to(unit, 0x4ac0000, 0x56c0000);
      x022_actor_wait_move(unit);
      x022_actor_set_anim(unit, 1);
      x022_actor_set_anim(unit, 2);
      x022_actor_walk_to(unit, ((uint)*(u8 *)(rec + 0x7c) * 0x20 + 0x10) * 0x10000,
                         ((uint)*(u8 *)(rec + 0x7e) * 0x20 + 0x10) * 0x10000);
      x022_actor_wait_move(unit);
      x022_actor_set_anim(unit, 1);
      x022_actor_turn_to(unit, 0x4000);
      FUN_06070480(unit);
      x003_msg_arg_set(unit, 1);
      x003_msg_window(0x97c, 0xa0, 0x90, 1);
      if (n > 0x1f) break;
    }
    x022_wait(0x10);
    if (flag != 0) {
      x022_camera_follow(0x8a, 1);
      x022_wait(0x10);
      x022_actor_balloon(0x8a, 0);
      x022_wait(0x1e);
      (*(volatile u32 *)0x06023B04) = 0x99d;
      x022_say(0x8a, 0x80);
      x022_actor_boing(0x8a, 1);
      x022_actor_wait_script(0x8a);
      x022_say(0x8a, 0x80);
    }
  }
  x002_cutscene_end();
  return 1;
}

ORIG(0x0605EF7C) undefined4 f_0605EF7C(int param_1)
{
  u32 pipe_frame[81];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  int iVar2;
  uint uVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  int iVar8;
  short *psVar9;
  
  psVar9 = ((short *)((u8 *)pipe_frame + 0x0));
  if (param_1 == 0) {
    iVar8 = 0;
    do {
      psVar7 = (short *)(iVar8 * 2 + 0x606197c);
      iVar2 = (int)*psVar7;
      if (iVar2 == -1) break;
      iVar2 = x002_force_nibble_get(iVar2 << 2);
      if (iVar2 == 3) {
        x002_force_nibble_set((int)*psVar7 << 2,2);
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 < 10);
  }
  uVar3 = x002_force_nibble_get(0x8c);
  if ((uVar3 & 7) != 0) {
    x002_force_bench(0x23);
  }
  sVar4 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar8 = 0;
  iVar2 = 0;
  if (0 < sVar4) {
    do {
      bVar1 = false;
      iVar5 = 0;
      do {
        if (*psVar9 == *(short *)(iVar5 * 2 + 0x6061aac)) {
          bVar1 = true;
          break;
        }
        iVar5 = (int)(short)((short)iVar5 + 1);
      } while (iVar5 < 5);
      if (!bVar1) {
        ((short *)((u8 *)pipe_frame + 0x92))[iVar2 + 1] = *psVar9;
        iVar2 = (int)(short)((short)iVar2 + 1);
      }
      iVar8 = iVar8 + 1;
      psVar9 = psVar9 + 1;
    } while (iVar8 < sVar4);
  }
  iVar8 = 0;
  psVar9 = (short *)0x6061aac;
  do {
    bVar1 = false;
    sVar4 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
    iVar6 = (int)sVar4;
    iVar5 = 0;
    if (0 < iVar6) {
      do {
        if (((short *)((u8 *)pipe_frame + 0x0))[iVar5] == *psVar9) {
          bVar1 = true;
        }
        iVar5 = (int)(short)((short)iVar5 + 1);
      } while (iVar5 < iVar6);
    }
    if ((!bVar1) && (0 < iVar2)) {
      if (0xb < iVar6) {
        x002_force_bench((int)((short *)((u8 *)pipe_frame + 0x92))[iVar2]);
        iVar2 = (int)(short)((short)iVar2 + -1);
      }
      x002_force_nibble_set((int)*psVar9 << 2,(u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102)));
    }
    iVar8 = iVar8 + 1;
    psVar9 = psVar9 + 1;
  } while (iVar8 < 5);
  return 0;
}

