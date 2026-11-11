/* X1BTLP01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605EBB4 ((s32 (*)())FN(0x0605EBB4))
#define f_0605FAE4 ((s32 (*)())FN(0x0605FAE4))
#define f_060604C4 ((s32 (*)())FN(0x060604C4))
#define f_06060804 ((s32 (*)())FN(0x06060804))
#define f_06060B68 ((s32 (*)())FN(0x06060B68))
#define f_06060C18 ((s32 (*)())FN(0x06060C18))
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E418(void);

ORIG(0x0605E418) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E418(void)
{
  /* funcdiff: --steps 2000000 --stub 06070468=0,06070060=0,060701A4=0,06070210=0,06070294=0x060E0000,06070150=0x060E0000,0607024C=0,06070000=0,06070354=0,0607015C=0,060701B0=0,0607018C=0,06070198=0,060111C0=0,06014090=0,0602A330=0,0602A33C=0,0602A30C=0 --nargs 06070060=1,060701A4=3,06070210=2,06070294=2,06070150=1,0607024C=2,06070000=1,06070354=3,0607015C=3,060701B0=2,0607018C=3,06070198=1,060111C0=1,06014090=0,0602A330=0,0602A33C=0,0602A30C=1 */
  /* a battle cutscene of wait loops (frame waits, fades, X012 exports on a battle state's junk): stubbed they return at once so both versions run the whole sequence; their calls and arguments stay compared; the counts are the exports' real arities */
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  u16 *cam;
  int iVar7;
  volatile u16 *b;
  u16 v;
  int a0;
  
  a0 = 0;
  iVar2 = s1st_rand_n(100);
  iVar4 = 0x19;
  if (0x31 < iVar2) {
    iVar4 = 0x25;
  }
  s1st_sound_cmd(iVar4);
  iVar2 = x002_flagbyte_get(0xce0);
  switch(iVar2) {
  case 1:
    iVar2 = 2;
    break;
  case 2:
    iVar2 = 3;
    break;
  case 3:
    iVar2 = 4;
    break;
  case 4:
    iVar2 = 5;
    break;
  case 5:
    iVar2 = 6;
    break;
  case 6:
    iVar2 = 7;
    break;
  case 7:
    iVar2 = 8;
    break;
  case 8:
    iVar2 = 9;
    break;
  case 9:
    iVar2 = 10;
    break;
  case 10:
    iVar2 = 0;
    break;
  default:
    goto switchD_0605e45c_default;
  }
  x002_flagbyte_set(0xce0,iVar2);
switchD_0605e45c_default:
  (*(code *)0x2431290)(0x19a,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (bVar1 == 2) {
    a0 = 0x14;
    f_0605EBB4(0x14);
    x012_battle_deploy(0x6061e24);
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) goto LAB_0605e574;
    a0 = 0;
    f_0605EBB4(0);
    x012_battle_deploy(0x6061df4);
  }
  else {
    if (bVar1 != 3) goto LAB_0605e574;
    a0 = 7;
    f_0605EBB4(7);
    x012_battle_deploy(0x6061e54);
  }
LAB_0605e574:
  x012_ai_strategy_item(a0,0x1300000,0x1b00000);
  x012_unit_slot_param(a0,0);
  iVar2 = x012_occ_build(a0,0);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_unit_path_to(a0);
  cam = (*(u16 *volatile *)0x0603CA80);
  cam[1] = 0x7a2e;
  *(*(u16 *volatile *)0x0603CA20) = *cam;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x012_ai_strategy_magic(a0,0);
  iVar2 = x012_unit_path_to(a0);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = f_0605FAE4(0x2000);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0x221);
  (*(volatile u32 *)0x06023AF4) = 3;
  x012_unit_clear_status(0xff,0xff,0xff);
  s1st_fade_wait();
  f_060604C4(0x28,0x2e,8,0x2e,3,4);
  f_06060B68(0x28,0x2e,8,0x2e,3,4);
  f_06060804(0x28,0x2e,8,0x2e,3,4);
  f_06060C18(0x6061e84);
  s1st_wait_frames(3);
  (*(volatile u32 *)0x06023AF4) = 10;
  x012_unit_clear_status(0,0,0);
  b = (volatile u16 *)0x06061E84;
  iVar7 = 1;
  do {
    uVar3 = 0x1fU - iVar7 & 0x1f;
    v = (ushort)(uVar3 << 10) | (ushort)(uVar3 << 5) | (ushort)uVar3;
    b[2] = v;
    b[3] = v;
    b[4] = v;
    b[5] = v;
    b[8] = v;
    b[9] = v;
    b[10] = v;
    b[11] = v;
    b[14] = v;
    b[15] = v;
    b[16] = v;
    b[17] = v;
    b[20] = v;
    b[21] = v;
    b[22] = v;
    b[23] = v;
    b[26] = v;
    b[27] = v;
    b[28] = v;
    b[29] = v;
    b[32] = v;
    b[33] = v;
    b[34] = v;
    b[35] = v;
    b[38] = v;
    b[39] = v;
    b[40] = v;
    b[41] = v;
    b[44] = v;
    b[45] = v;
    b[46] = v;
    b[47] = v;
    b[50] = v;
    b[51] = v;
    b[52] = v;
    b[53] = v;
    b[56] = v;
    b[57] = v;
    b[58] = v;
    b[59] = v;
    b[62] = v;
    b[63] = v;
    b[64] = v;
    b[65] = v;
    b[68] = v;
    b[69] = v;
    b[70] = v;
    b[71] = v;
    f_06060C18(0x6061e84);
    s1st_wait_frames(2);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0xe);
  cam = (*(u16 *volatile *)0x0603CA80);
  cam[10] = 0xc00;
  cam[1] = 0;
  x012_cost_fill(0x28);
  x012_unit_path_to_partial(a0,0x20000,0x10000);
  x012_e36(a0,2);
  x012_AI(a0,0x1300000,0x2900000);
  x012_unit_slot_flags(a0);
  x012_e36(a0,1);
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0x28;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x28);
  s1st_fade_wait();
  x002_cutscene_end();
  x002_force_heal(-1);
  return 0;
}

