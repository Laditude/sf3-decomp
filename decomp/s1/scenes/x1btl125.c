/* X1BTL125.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E5B4 ((s32 (*)())0x0605E5B4)
#define f_06060644 ((s32 (*)())0x06060644)
#define f_060606A0 ((s32 (*)())0x060606A0)
undefined1 f_0605E258(int param_1);
undefined4 f_0605E2C0(void);
undefined4 f_0605E3CC(void);
undefined4 f_0605E498(void);
undefined4 f_0605E4AC(void);
undefined4 f_0605EE18(void);
undefined1 f_0605EEBC(void);
undefined4 f_0605EF38(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
int f_0605F0A8(void);
undefined4 f_0605F0C0(void);
undefined4 f_0605F150(int param_1,int param_2,int param_3);

ORIG(0x0605E258) undefined1 f_0605E258(int param_1)
{
  word wVar2;
  int iVar1;
  int iVar3;
  
  if ((int)*(short *)(param_1 + 0x6a) << 0x10 < *(int *)(param_1 + 0x14)) {
    *(dword *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) - 0x40000;
    wVar2 = 0x8000;
  }
  else {
    iVar3 = *(int *)(param_1 + 0xc);
    iVar1 = (int)*(short *)(param_1 + 0x68) << 0x10;
    if (iVar1 <= iVar3) {
      if (iVar1 < iVar3) {
        *(dword *)(param_1 + 0xc) = iVar3 - 0x40000;
        *(word *)(param_1 + 8) = 0xc000;
        return 1;
      }
      return 0;
    }
    *(dword *)(param_1 + 0xc) = iVar3 + 0x40000;
    wVar2 = 0x4000;
  }
  *(word *)(param_1 + 8) = wVar2;
  return 1;
}

ORIG(0x0605E2C0) undefined4 f_0605E2C0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x559);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6060894,0x2d0000);
    x022_cutscene_start(0x060607EC);
    f_0605E5B4();
    x002_flag_set(0x559);
    (*(code *)0x2431250)(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar1 = x002_flag_test(0x131);
    if (iVar1 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

ORIG(0x0605E3CC) undefined4 f_0605E3CC(void)
{
  s1st_debug_print(0x605e3bc,0,10);
  s1st_debug_print_dec
            ((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),0,0xb);
  f_06060644();
  f_060606A0();
  return 0;
}

ORIG(0x0605E498) undefined4 f_0605E498(void)
{
  x002_force_set(0x12,0);
  return 0;
}

ORIG(0x0605E4AC) undefined4 f_0605E4AC(void)
{
  x002_force_set(0x12,0);
  x002_force_nibble_set(0x48,0);
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605EE18) undefined4 f_0605EE18(void)
{
  u32 pipe_frame[45];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int a0;
  
  ((short *)((u8 *)pipe_frame + 0x94))[0] = 0;
  a0 = 3;
  do {
    iVar1 = x012_AI(a0,(int)((ushort *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)),0,0);
    if ((((short)iVar1 == 1) || (iVar1 = x002_flag_test(a0 + 0x200), iVar1 != 0)) &&
       (iVar1 = 0, 0 < ((short *)((u8 *)pipe_frame + 0x94))[0])) {
      do {
        if (((ushort *)((u8 *)pipe_frame + 0x0))[iVar1] < 2) {
          return 1;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
    }
    a0 = (int)(short)((short)a0 + 1);
  } while (a0 < 6);
  return 0;
}

ORIG(0x0605EEBC) undefined1 f_0605EEBC(void)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  ((short *)((u8 *)pipe_frame + 0x94))[0] = 0;
  iVar1 = x012_AI(2,(int)((ushort *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)),0,0);
  if (((short)iVar1 != 1) && (iVar1 = x002_flag_test(0x202), iVar1 == 0)) {
    return 0;
  }
  iVar1 = 0;
  if (0 < ((short *)((u8 *)pipe_frame + 0x94))[0]) {
    do {
      if (1 < ((ushort *)((u8 *)pipe_frame + 0x0))[iVar1]) {
        return 1;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
  }
  return 0;
}

ORIG(0x0605EF38) undefined4 f_0605EF38(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  int iVar1;
  short sVar2;
  int iVar3;
  bool bVar4;
  
  iVar3 = (int)param_1;
  switch(iVar3) {
  case 0x8a:
  case 0x8b:
    iVar1 = x012_e41(iVar3);
    if ((short)iVar1 != 0) {
      return 0;
    }
    sVar2 = f_0605EEBC();
    bVar4 = sVar2 == 1;
    if (!bVar4) {
LAB_0605efcc:
      *param_4 = 99;
      param_4[1] = 0;
      param_4[2] = 0;
      param_4[3] = 0;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
    break;
  case 0x8c:
  case 0x8d:
    iVar1 = x012_e41(iVar3);
    if ((short)iVar1 != 0) {
      return 0;
    }
    sVar2 = f_0605EE18();
    bVar4 = sVar2 == 1;
    if (!bVar4) {
      iVar3 = x002_get_unit_record(0x12);
      if (*(char *)(iVar3 + 0x98) == '\x01') {
        return 0;
      }
      if (4 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
        return 0;
      }
      goto LAB_0605efcc;
    }
    break;
  default:
    return 0;
  }
  x012_unit_set_trigger_mask(iVar3,((s32)(bVar4)));
  return 0;
}

ORIG(0x0605F0A8) int f_0605F0A8(void)
{
  int iVar1;
  
  iVar1 = x002_force_party_resize(0xb);
  return iVar1;
}

ORIG(0x0605F0C0) undefined4 f_0605F0C0(void)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  short sVar3;
  int iVar2;
  undefined1 uVar4;
  int iVar5;
  
  sVar3 = (*(code *)0x2431270)(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar5 = 0;
  if (0 < sVar3) {
    do {
      iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar5]);
      sVar1 = ((short *)((u8 *)pipe_frame + 0x0))[iVar5];
      if (sVar1 == 0) {
        uVar4 = 0x1f;
LAB_0605f108:
        *(undefined1 *)(iVar2 + 0x7c) = uVar4;
        *(undefined1 *)(iVar2 + 0x7e) = 0x29;
      }
      else {
        if (sVar1 == 1) {
          uVar4 = 0x20;
          goto LAB_0605f108;
        }
        *(undefined1 *)(iVar2 + 0x98) = 0;
      }
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < sVar3);
  }
  return 1;
}

ORIG(0x0605F150) undefined4 f_0605F150(int param_1,int param_2,int param_3)
{
  u32 pipe_frame[48];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  short sVar4;
  undefined2 *puVar3;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = 0;
  (*(int *)((u8 *)pipe_frame + 0x94)) = param_3;
  iVar2 = x002_flag_test(0x114);
  if (iVar2 == 0) {
    x002_flag_clear(0x295);
  }
  iVar2 = x002_flag_test(0x290);
  if (iVar2 == 0) {
    iVar2 = x012_AI(8,0,0,0,0);
    if ((short)iVar2 == 1) {
      x002_flag_set(0x290);
    }
  }
  else {
    iVar6 = 0x291;
    iVar2 = x002_flag_test(0x291);
    if (((iVar2 != 0) || (iVar2 = x002_flag_test(0x114), iVar2 == 0)) ||
       (iVar2 = x002_flag_test(0x295), iVar2 != 0)) {
      iVar6 = 0x292;
      iVar2 = x002_flag_test(0x292);
      if (((iVar2 != 0) || (iVar2 = x002_flag_test(0x114), iVar2 == 0)) ||
         (iVar2 = x002_flag_test(0x295), iVar2 != 0)) {
        iVar6 = 0x293;
        iVar2 = x002_flag_test(0x293);
        if (((iVar2 != 0) || (iVar2 = x002_flag_test(0x114), iVar2 == 0)) ||
           (iVar2 = x002_flag_test(0x295), iVar2 != 0)) {
          iVar6 = 0x294;
          iVar2 = x002_flag_test(0x294);
          if (((iVar2 != 0) || (iVar2 = x002_flag_test(0x114), iVar2 == 0)) ||
             (iVar2 = x002_flag_test(0x295), iVar2 != 0)) {
            iVar2 = x002_flag_test(0x280);
            if (iVar2 != 0) {
              return 0;
            }
            iVar2 = x002_flag_test(0x114);
            if (iVar2 == 0) {
              return 0;
            }
            iVar2 = x002_flag_test(0x294);
            if (iVar2 == 0) {
              return 0;
            }
            iVar2 = x002_flag_test(0x295);
            if (iVar2 != 0) {
              return 0;
            }
            sVar4 = (*(code *)0x2431270)(1,((short *)((u8 *)pipe_frame + 0x0)));
            iVar2 = 0;
            iVar6 = 3;
            if (0 < sVar4) {
              do {
                iVar5 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar2];
                if ((iVar5 != 0) && (iVar5 != 1)) {
                  iVar5 = x002_get_unit_record(iVar5);
                  *(undefined1 *)(iVar5 + 0x98) = 1;
                  sVar1 = ((short *)((u8 *)pipe_frame + 0x0))[iVar2];
                  if (sVar1 == 2) {
                    *(char *)(iVar5 + 0x7c) = (char)(*(volatile s16 *)0x06061EB4);
                    puVar3 = (undefined2 *)0x6061eb6;
LAB_0605f322:
                    *(char *)(iVar5 + 0x7d) = (char)*puVar3;
                  }
                  else {
                    if (sVar1 == 3) {
                      puVar3 = (undefined2 *)0x6061eb2;
                      *(char *)(iVar5 + 0x7c) = (char)(*(volatile s16 *)0x06061EB0);
                      goto LAB_0605f322;
                    }
                    *(char *)(iVar5 + 0x7c) = (char)*(undefined2 *)(iVar6 * 4 + 0x6061eac);
                    *(char *)(iVar5 + 0x7d) = (char)(&(*(volatile s16 *)0x06061EAE))[iVar6 * 2];
                    iVar6 = (int)(short)((short)iVar6 + 1);
                  }
                  *(short *)(param_1 + iVar7 * 2) = ((short *)((u8 *)pipe_frame + 0x0))[iVar2];
                  iVar7 = (int)(short)((short)iVar7 + 1);
                }
                iVar2 = (int)(short)((short)iVar2 + 1);
              } while (iVar2 < sVar4);
            }
            x012_unit_place(0x12,param_2,(*(int *)((u8 *)pipe_frame + 0x94)),0);
            iVar2 = x002_get_unit_record(0x12);
            *(char *)(iVar2 + 0x7c) = (char)(*(volatile s16 *)0x06061EAC);
            *(char *)(iVar2 + 0x7d) = (char)(*(volatile s16 *)0x06061EAE);
            *(undefined2 *)(param_1 + iVar7 * 2) = 0x12;
            x002_flag_set(0x280);
            *(undefined2 *)(param_1 + (short)((short)iVar7 + 1) * 2) = 0xffff;
            return 1;
          }
        }
      }
    }
    x002_flag_set(iVar6);
    x002_flag_set(0x295);
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E4E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E4E0) undefined4 f_0605E4E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x281);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a2;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a3;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

