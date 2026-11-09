/* X1BTLP01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define f_0606000C ((s32 (*)())FN(0x0606000C))
#define f_060611FC ((s32 (*)())FN(0x060611FC))
#define f_06061274 ((s32 (*)())FN(0x06061274))
undefined4 f_0605E21C(void);
undefined4 f_0605E284(undefined4 param_1);
undefined4 f_0605E910(void);
undefined4 f_0605E9EC(void);
undefined4 f_06060E2C(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5);
undefined4 f_060610DC(void);
void f_06061144(short param_1,undefined4 param_2,short param_3);

ORIG(0x0605E21C) undefined4 f_0605E21C(void)
{
  x002_flag_clear(0x116);
  x002_force_heal(-1);
  return 0;
}

ORIG(0x0605E284) undefined4 f_0605E284(undefined4 param_1)
{
  int iVar1;
  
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
  iVar1 = x007_unit_obj(0x83);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x83);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x83);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x84);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x84);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x84);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x85);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x85);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x85);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x86);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x86);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x86);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x87);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x87);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x87);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x88);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x88);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x88);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  f_0606000C(param_1);
  return 0;
}

ORIG(0x0605E910) undefined4 f_0605E910(void)
{
  x002_flagbyte_set(0xce0,0);
  x002_force_heal(-1);
  s1st_debug_print(0x605e904,0x13,10);
  s1st_debug_print_dec((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100),0x13,0xb);
  return 0;
}

ORIG(0x0605E9EC) undefined4 f_0605E9EC(void)
{
  int iVar1;
  
  s1st_DEC0(0x100000);
  x006_light_tint(-8,-5,-4);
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
  iVar1 = x007_unit_obj(0x83);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x83);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x83);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x84);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x84);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x84);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x85);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x85);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x85);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x86);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x86);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x86);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x87);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x87);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x87);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = x007_unit_obj(0x88);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x88);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x88);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  return 0;
}

ORIG(0x06060E2C) undefined4 f_06060E2C(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  u32 pipe_frame[50];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined1 uVar4;
  int iVar5;
  
  iVar5 = (int)param_1;
  (*(int *)((u8 *)pipe_frame + 0x98)) = param_3;
  if (iVar5 == 0x80) {
    x002_get_unit_record(0x80);
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    iVar5 = x002_get_unit_record(0x80);
    uVar3 = (uint)*(byte *)(iVar5 + 2);
    if (-1 < (int)uVar3) {
      if (uVar3 < 2) {
        iVar5 = x012_AI(2,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)),0,0);
        if ((short)iVar5 == 1) {
          if (((short *)((u8 *)pipe_frame + 0x94))[0] == 1) {
            *param_4 = 1;
            param_4[1] = 0x38;
            param_4[2] = 1;
            param_4[3] = 1;
            param_4[4] = ((short *)((u8 *)pipe_frame + 0x0))[0];
            param_4[5] = 0xffff;
            uVar3 = uVar3 + 1 & 0xff;
          }
          else {
            if (((short *)((u8 *)pipe_frame + 0x94))[0] < 2) {
              return 0;
            }
            *param_4 = 1;
            param_4[1] = 0x38;
            param_4[2] = 1;
            param_4[3] = 1;
            iVar5 = s1st_rand_n((int)((short *)((u8 *)pipe_frame + 0x94))[0]);
            param_4[4] = ((short *)((u8 *)pipe_frame + 0x0))[iVar5];
            param_4[5] = 0xffff;
            uVar3 = uVar3 + 1 & 0xff;
          }
          goto LAB_0606101e;
        }
      }
      else {
        if (uVar3 != 2) {
          return 0;
        }
        (*(short * *)((u8 *)pipe_frame + 0x9C)) = ((short *)((u8 *)pipe_frame + 0x94));
        iVar5 = x012_AI(2,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)(*(short * *)((u8 *)pipe_frame + 0x9C)),0,0);
        if ((short)iVar5 == 1) {
          if (*(*(short * *)((u8 *)pipe_frame + 0x9C)) == 1) {
            *param_4 = 1;
            param_4[1] = 0x39;
            param_4[2] = 1;
          }
          else {
            if (*(*(short * *)((u8 *)pipe_frame + 0x9C)) < 2) {
              return 0;
            }
            *param_4 = 1;
            param_4[1] = 0x39;
            param_4[2] = 1;
            iVar5 = s1st_rand_n((int)*(*(short * *)((u8 *)pipe_frame + 0x9C)));
            ((short *)((u8 *)pipe_frame + 0x0))[0] = ((short *)((u8 *)pipe_frame + 0x0))[iVar5];
          }
          iVar5 = x012_list_spell_targets((int)((short *)((u8 *)pipe_frame + 0x0))[0],0x39,1,(int)(param_4 + 4),(*(int *)((u8 *)pipe_frame + 0x98)));
          param_4[3] = (short)iVar5;
          uVar3 = 3;
LAB_0606101e:
          uVar4 = (undefined1)uVar3;
          if (2 < uVar3) {
            uVar4 = 0;
          }
          iVar5 = x002_get_unit_record(0x80);
          *(undefined1 *)(iVar5 + 2) = uVar4;
          return 1;
        }
      }
    }
  }
  else if ((0x7f < iVar5) && (iVar5 < 0x89)) {
    if (iVar5 < 0x87) {
      return 0;
    }
    iVar2 = 5;
    do {
      iVar1 = x002_get_unit_record(iVar2 + 0x80);
      if (*(short *)(iVar1 + 0x82) != *(short *)(iVar1 + 0x10)) {
        x012_unit_set_ai_mode(iVar5,1);
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 9);
  }
  return 0;
}

ORIG(0x060610DC) undefined4 f_060610DC(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0x80);
  *(undefined1 *)(iVar1 + 0x45) = 4;
  return 1;
}

ORIG(0x06061144) void f_06061144(short param_1,undefined4 param_2,short param_3)
{
  int iVar1;
  
  if ((ushort)(param_1 - 0x81U) < 2) {
    iVar1 = x002_flag_test(0x248);
    if (iVar1 != 0) {
      if (param_3 == 0) {
        f_060611FC(param_2,0,0,0x40,0x40);
      }
      else {
        f_06061274(param_2,0,0,0x40,0x40);
        f_060611FC(param_2,0,0xe,0x12,5);
      }
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_06061100(word param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);

ORIG(0x06061100) int f_06061100(word param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
  short local;

  if (param_1 == 0x80) {
    local = 0;
    x012_AI(2,param_7,(int)&local,0,0);
    return local;
  }
  return -1;
}

