/* X1BTL227.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"

/* option FIX_BATTLE27_BARRELS (options.h): table 4 (the ruins front, 0x06062F6A) has its two
 * barrels (slots 33 and 34, monster 0x5F) on the "broken" flags 0x92D and 0x92E, the flags of table 2's barrels at the
 * same slots; each barrel's flag is the s16 at +50 of its 0x34-byte slot (table + 0x0A + 0x34 * slot). They get flags of
 * their own: 0x927 and 0x918, which nothing else in S2 uses. Only those two s16 are written, here, data and no
 * function's text */
#if OPT_FIX_BATTLE27_BARRELS
DATA_AT(0x0606365A) const u8 x1btl227_t4_barrel33_flag[2] = { 0x09, 0x27 };
DATA_AT(0x0606368E) const u8 x1btl227_t4_barrel34_flag[2] = { 0x09, 0x18 };
#endif
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605E7C0 ((s32 (*)())FN(0x0605E7C0))
#define f_0605E828 ((s32 (*)())FN(0x0605E828))
#define f_0605EAA4 ((s32 (*)())FN(0x0605EAA4))
#define f_0605EB48 ((s32 (*)())FN(0x0605EB48))
#define f_0605EBC8 ((s32 (*)())FN(0x0605EBC8))
#define f_0605EC5C ((s32 (*)())FN(0x0605EC5C))
#define f_0605ED08 ((s32 (*)())FN(0x0605ED08))
#define f_0605EDE4 ((s32 (*)())FN(0x0605EDE4))
#define f_06060460 ((s32 (*)())FN(0x06060460))
#define f_06060838 ((s32 (*)())FN(0x06060838))
#define f_06060E78 ((s32 (*)())FN(0x06060E78))
#define f_06061388 ((s32 (*)())FN(0x06061388))
#define f_06061A58 ((s32 (*)())FN(0x06061A58))
undefined4 f_0605E1F4(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E2FC(int param_1);
undefined4 f_0605E448(void);
undefined4 f_0605E470(void);
int f_0605E4DC(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E548(void);
undefined4 f_06060694(short param_1);
undefined4 f_06060750(short param_1);
undefined4 f_06060804(void);

ORIG(0x0605E1F4) undefined4 f_0605E1F4(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int a0;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x955);
    if (iVar1 != 0) {
      iVar1 = x002_flag_test(0x954);
      if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x302), iVar1 != 0)) {
        x002_cutscene_begin();
        (*(volatile u32 *)0x06023B04) = 0x9b0;
        param_2 = 0x80;
        x012_e19(-1,0x80,param_3,param_4);
        x002_flag_set(0x954);
        ((s32 (*)())f_0605E548)(0);
        x002_cutscene_end();
      }
    }
    iVar1 = x002_flag_test(0x213);
    if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x956), iVar1 == 0)) {
      a0 = BANK_ITEM_S2(ITEM_S2_RUIN_MAP_6);
      iVar1 = f_0605E7C0(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_6));
      if (iVar1 != 0) {
        x002_cutscene_begin();
        iVar1 = x012_occ_build(a0,param_2);
        *(undefined1 *)(iVar1 + 0x5d) = 0;
        f_0605E828();
        x002_cutscene_end();
        x002_flag_set(0x22d);
        x002_flag_set(0x934);
      }
    }
  }
  return 0;
}

ORIG(0x0605E2FC) undefined4 f_0605E2FC(int param_1)
{
  int iVar1;
  undefined1 uVar2;
  
  f_0605EDE4();
  f_06060E78(param_1);
  iVar1 = f_0605EAA4(param_1);
  if (iVar1 != 0) {
    uVar2 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar2 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_unit_move_to_group(param_1,(int)uVar2,iVar1);
    x007_unit_vanish(param_1);
    if (iVar1 == 1) {
      iVar1 = x002_flag_test(0x22d);
      if (iVar1 == 0) {
        s1st_debug_print(0x605e2f0,0x18,0x18);
        x002_flag_set(0x22d);
        x002_flag_set(0x27e);
        x002_flag_set(0x934);
      }
    }
    else {
      s1st_sound_cmd(0x246);
      iVar1 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
  }
  if (((*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') && (iVar1 = x002_flag_test(0x954), iVar1 == 0))
     && (iVar1 = f_0605EB48(), iVar1 == 0)) {
    f_0605EBC8();
    x002_flag_set(0x302);
  }
  f_0605ED08();
  return 0;
}

ORIG(0x0605E448) undefined4 f_0605E448(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x955);
  if (iVar1 != 0) {
    x002_flag_set(0x954);
  }
  return 0;
}

ORIG(0x0605E470) undefined4 f_0605E470(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x955);
  if (iVar1 != 0) {
    x002_flag_set(0x954);
  }
  return 0;
}

ORIG(0x0605E4DC) int f_0605E4DC(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605EAA4();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9b2;
      x012_e19(0x3c,0x80,param_3,param_4);
      x002_cutscene_end();
      iVar2 = iVar1;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

ORIG(0x0605E548) void f_0605E548(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xff;
  ((word *)((u8 *)pipe_frame + 0x0))[1] = 2;
  ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x2f;
  ((word *)((u8 *)pipe_frame + 0x0))[3] = 0xff;
  ((word *)((u8 *)pipe_frame + 0x0))[4] = 2;
  ((word *)((u8 *)pipe_frame + 0x0))[5] = 0x3c;
  ((word *)((u8 *)pipe_frame + 0x0))[6] = 0xffff;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x12)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0x14)) = 0x2f;
  (*(undefined2 *)((u8 *)pipe_frame + 0x16)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0x31;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0xffff;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x955);
    if (iVar1 == 0) {
      (*(volatile u8 *)0x060B6185) = 0;
      (*(volatile u8 *)0x060B80C2) = 0x3a;
    }
    else {
      f_0605EC5C(2,3);
      x002_flag_set(0x934);
      iVar1 = f_06060460(0x118);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      ((word *)((u8 *)pipe_frame + 0x0))[3] = 2;
    }
    f_06061388(((word *)((u8 *)pipe_frame + 0x0)));
    f_06061A58(&(*(undefined2 *)((u8 *)pipe_frame + 0x10)));
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    (*(volatile u8 *)0x060B6151) = 2;
    (*(volatile u8 *)0x060B80A8) = 0x6a;
    (*(volatile u8 *)0x060B87F0) = 0x6e;
    (*(volatile u8 *)0x060B87F5) = 0x6f;
    (*(volatile u8 *)0x060B87F6) = 0x6f;
  }
  return;
}

ORIG(0x06060694) undefined4 f_06060694(short param_1)
{
  int iVar1;
  int a1;
  
  switch((int)param_1) {
  case 0x8e:
    iVar1 = x002_flag_test(0x952);
    a1 = 0xf;
    if (iVar1 != 0) {
LAB_06060718:
      x012_unit_set_ai_mode((s16)((int)param_1),a1);
      return 0;
    }
    break;
  case 0x8f:
    iVar1 = x002_get_unit_record(0x80);
    a1 = 0xf;
    if (*(short *)(iVar1 + 0x82) != *(short *)(iVar1 + 0x10)) goto LAB_06060718;
    break;
  case 0x90:
    iVar1 = x002_get_unit_record(0x80);
    a1 = 1;
    if (*(short *)(iVar1 + 0x82) != *(short *)(iVar1 + 0x10)) goto LAB_06060718;
    break;
  case 0x97:
  case 0x98:
  case 0x99:
    x002_flag_set(0x934);
  }
  return 0;
}

ORIG(0x06060750) undefined4 f_06060750(short param_1)
{
  char cVar1;
  int iVar2;
  char *pcVar3;
  
  if (param_1 == 0x8a) {
    iVar2 = x002_get_unit_record(0x8a);
    if (0x7f < *(byte *)(iVar2 + 0x98)) {
      iVar2 = x002_flag_test(0x952);
      if (iVar2 == 0) {
        return 0;
      }
      return 1;
    }
    iVar2 = x002_get_unit_record(0x8a);
    if (0 < *(short *)(iVar2 + 0x82)) {
      return 0;
    }
    pcVar3 = (char *)x002_get_unit_record(0x8a);
    cVar1 = *pcVar3;
    *pcVar3 = cVar1 + -1;
    if (((char)(cVar1 + -1) == '\0') && ((pcVar3[0x47] & 3U) < 3)) {
      return 1;
    }
  }
  return 0;
}

ORIG(0x06060804) undefined4 f_06060804(void)
{
  f_06060838(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_6),0x9d3);
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E828
undefined4 f_0605E4A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E688(int param_1,int param_2,int param_3,int param_4);
void f_0605E828(void);

ORIG(0x0605E4A0) undefined4 f_0605E4A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  u32 v = 0xa82;

  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = v;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E688) void f_0605E688(int param_1,int param_2,int param_3,int param_4)
{
  u32 pipe_frame[2];   /* 8 bytes: four halfwords */
  s16 *lst = (s16 *)pipe_frame;
  int iVar1;
  u32 v = 0x9b3;
  u32 w = 0x80;
  u32 z = 0;

  lst[0] = 2;
  lst[1] = 2;
  lst[2] = 0x3c;
  lst[3] = -1;
  x002_cutscene_begin();
  iVar1 = x012_occ_build();
  *(u8 *)(iVar1 + 0x5d) = z;
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  x012_cost_fill(0x1e);
  x003_msg_arg_set(param_1,1);
  (*(volatile u32 *)0x06023B04) = v;
  x012_e19(-1,w);
  iVar1 = f_0605E7C0(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_6));
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = v - 4;
    x012_e19(-1,w);
  }
  else {
    f_06061388(lst);
    s1st_sound_cmd(0x222);
    iVar1 = f_06060460(0x118);
    *(u8 *)(iVar1 + 0x5c) = z;
    x012_cost_fill(0x1e);
    iVar1 = x002_flag_test(0x956);
    if (iVar1 == 0) {
      f_0605E828();
    }
    (*(volatile u32 *)0x06023B04) = v - 2;
    x012_e19(0x3c,w);
    x002_flag_set(0x955);
    ((s32 (*)())f_0605E548)(0);
  }
  x002_cutscene_end();
}

ORIG(0x0605E828) void f_0605E828(void)
{
  /* funcdiff: --steps 2000000 --stub 06070000=0 --nargs 06070000=1 --stub 06070150=0x060E0000 --stub 0607027C=0 --nargs 0607027C=4 --stub 06070288=0 --nargs 06070288=0 --stub 060701A4=0 --nargs 060701A4=3 --stub 06070168=0 --nargs 06070168=2 --stub 06070180=0 --nargs 06070180=1 --stub 060701E0=0 --nargs 060701E0=2 --stub 060700E4=0 --nargs 060700E4=2 --stub 060701F8=0 --nargs 060701F8=2 --stub 06070210=0 --nargs 06070210=2 --stub 060701B0=0 --nargs 060701B0=2 --stub 0607018C=0 --nargs 0607018C=3 --stub 06070198=0 --nargs 06070198=1 */
  /* a cutscene: its waits and X012 exports are answered by stubs with each export real argument count, so the grid runs the whole sequence and compares the calls */
  u32 pipe_frame[2];   /* 8 bytes: four halfwords */
  s16 *lst = (s16 *)pipe_frame;
  int iVar2;

  lst[0] = 2;
  lst[1] = 2;
  lst[2] = 0x2f;
  lst[3] = -1;
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  x012_ai_return_home_ex(0xb00000,0xffe00000,0x1b80000,1);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  s1st_sound_cmd(0x22d);
  x012_ai_strategy_item(0x3d,0x7e0000,0x1b00000);
  x012_path_dirs(0x3d,0x6064c80);
  x012_ai_return_home(0x3d);
  x012_cost_fill(0x1e);
  x012_unit_has_held_triggers(0x3d,2);
  x012_ai_return_home(0x3d);
  (*(volatile u32 *)0x06023B04) = 0x9ac;
  x012_e19(0x3d,0x80);
  x012_cost_fill(0x14);
  s1st_sound_cmd(0x22d);
  x012_ai_strategy_item(0x3e,0x7e0000,0x1900000);
  x012_path_dirs(0x3e,0x6064c80);
  x012_ai_return_home(0x3e);
  x012_cost_fill(0x1e);
  x012_unit_set_trigger_mask(0x3e,0x3d);
  x012_e19(0x3e,0x80);
  s1st_sound_cmd(0x22d);
  x012_ai_strategy_item(0x3f,0x7e0000,0x1d00000);
  x012_path_dirs(0x3f,0x6064c80);
  x012_ai_return_home(0x3f);
  x012_cost_fill(0x1e);
  x012_unit_slot_param(0x3f,0);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x3f,2);
  x012_ai_return_home(0x3f);
  x012_e19(0x3f,0x80);
  f_06061388(lst);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x720000,0x2170000);
  x012_unit_slot_flags(0x3f);
  x012_e36(0x3f,1);
  x012_unit_slot_param(0x3f,-0x4000);
  x012_cost_fill(10);
  s1st_sound_cmd(0x222);
  iVar2 = f_06060460(0x117);
  *(u8 *)(iVar2 + 0x5c) = 0;
  x012_cost_fill(0x1e);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x410000,0x2110000);
  x012_unit_slot_flags(0x3f);
  x012_e36(0x3f,1);
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000);
  x012_path_dirs(0x3d,0x6061e28);
  x012_cost_fill(10);
  x012_path_dirs(0x3e,0x6061e28);
  x012_ai_return_home(0x3e);
  s1st_sound_cmd(0x222);
  iVar2 = f_06060460(0x117);
  *(u8 *)(iVar2 + 0x5c) = 3;
  x012_cost_fill(0x1e);
  lst[0] = 0xff;
  f_06061388(lst);
  x002_flag_set(0x956);
  x002_flag_set(0x952);
}

