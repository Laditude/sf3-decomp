/* X1BTL123.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_print_hex ((s32 (*)())FN1ST(0x0600D2B4))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E680 ((s32 (*)())FN(0x0605E680))
#define f_06060534 ((s32 (*)())FN(0x06060534))
#define f_06061C70 ((s32 (*)())FN(0x06061C70))
void f_0605E258(int param_1);
undefined4 f_0605E268(void);
undefined4 f_0605E468(void);
undefined4 f_0605E4E4(void);
undefined4 f_0605F528(void);
int f_0605F564(short param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,int param_8);
int f_0605F670(undefined4 param_1,undefined4 param_2,int param_3);
int f_06061A14(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7);

ORIG(0x0605E258) void f_0605E258(int param_1)
{
  *(short *)(param_1 + 6) = *(short *)(param_1 + 6) - 0x38e;
  return;
}

ORIG(0x0605E268) undefined4 f_0605E268(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x547);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6062058,0x2d0000);
    (*(code *)0x2431260)(0x43d,0x210000);
    x005_sprite_register_sheet(0x210000);
    x002_flag_set(0x131);
    x022_cutscene_start(0x6061fc8);   /* the cutscene's actor table (r4) */
    ((s32 (*)())f_0605E680)();
    x002_flag_set(0x547);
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

ORIG(0x0605E468) undefined4 f_0605E468(void)
{
  x002_flag_clear(0x502);
  return 0;
}

ORIG(0x0605E4E4) undefined4 f_0605E4E4(void)
{
  f_06060534(0xb3,0x19100000,0x19100000);
  return 0;
}

ORIG(0x0605F528) undefined4 f_0605F528(void)
{
  x002_flag_clear(0x24a);
  x002_flag_clear(0x24b);
  x002_flag_clear(0x24c);
  x002_flag_clear(0x24d);
  return 1;
}

ORIG(0x0605F564) int f_0605F564(short param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,int param_8)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  byte bVar1;
  int iVar2;
  undefined2 uVar3;
  short sVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  
  if (param_1 != 0x80) {
    f_06061C70(0,0);
LAB_0605f658:
    return -1;
  }
  iVar2 = x002_get_unit_record(0x80);
  uVar3 = f_06061C70(1,0);
  switch(uVar3) {
  case 1:
  case 2:
    uVar8 = 5;
    iVar7 = (int)(short)(*(byte *)(iVar2 + 0x7e) - 4);
    uVar6 = (uint)(short)(*(byte *)(iVar2 + 0x7c) - 2);
    uVar5 = 9;
    goto LAB_0605f636;
  case 3:
    uVar8 = 5;
    iVar7 = (int)(short)(*(byte *)(iVar2 + 0x7e) - 4);
    uVar6 = (uint)(short)(*(byte *)(iVar2 + 0x7c) - 2);
    uVar5 = 9;
    goto LAB_0605f636;
  case 4:
    bVar1 = *(byte *)(iVar2 + 0x7e);
    uVar6 = (uint)(short)(*(byte *)(iVar2 + 0x7c) - 1);
    break;
  case 5:
    bVar1 = *(byte *)(iVar2 + 0x7e);
    uVar6 = (uint)*(byte *)(iVar2 + 0x7c);
    break;
  default:
    goto LAB_0605f658;
  }
  uVar8 = 3;
  iVar7 = (int)(short)(bVar1 - 0x1a);
  uVar5 = 0x19;
LAB_0605f636:
  sVar4 = f_06061A14(0x80,uVar6,iVar7,uVar8,uVar5,param_7,param_8);
  *(undefined2 *)(param_7 + sVar4 * 2) = 0xffff;
  return (int)sVar4;
}

ORIG(0x0605F670) int f_0605F670(undefined4 param_1,undefined4 param_2,int param_3)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  int iVar1;
  undefined2 uVar2;
  short sVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  
  iVar1 = x002_get_unit_record(0x80);
  uVar2 = f_06061C70(1,0);
  switch(uVar2) {
  case 1:
  case 2:
    uVar7 = 5;
    iVar6 = (int)(short)(*(byte *)(iVar1 + 0x7e) - 4);
    uVar5 = (uint)(short)(*(byte *)(iVar1 + 0x7c) - 2);
    uVar4 = 9;
    goto LAB_0605f734;
  case 3:
    iVar6 = (int)(short)(*(byte *)(iVar1 + 0x7e) - 0x1a);
    uVar5 = (uint)(short)(*(byte *)(iVar1 + 0x7c) - 2);
    break;
  case 4:
    iVar6 = (int)(short)(*(byte *)(iVar1 + 0x7e) - 0x1a);
    uVar5 = (uint)(short)(*(byte *)(iVar1 + 0x7c) - 1);
    break;
  case 5:
    iVar6 = (int)(short)(*(byte *)(iVar1 + 0x7e) - 0x1a);
    uVar5 = (uint)*(byte *)(iVar1 + 0x7c);
    break;
  default:
    return -1;
  }
  uVar7 = 3;
  uVar4 = 0x19;
LAB_0605f734:
  sVar3 = f_06061A14(0x80,uVar5,iVar6,uVar7,uVar4,param_3,0);
  *(undefined2 *)(param_3 + sVar3 * 2) = 0xffff;
  f_06061C70(0,0);
  return (int)sVar3;
}

ORIG(0x06061A14) int f_06061A14(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  int iVar1;
  word pipe_r0;
  int iVar2;
  int a0;
  int a0_00;
  int a0_01;
  int iVar3;
  
  iVar2 = (int)param_2;
  iVar3 = (int)param_3;
  a0_01 = 0;
  if (param_7 != 0) {
    x012_range_clear(param_7);
  }
  x012_occ_clear();
  x012_occ_build((int)param_1,3);
  a0_00 = iVar2;
  if (iVar2 < param_4 + iVar2) {
    do {
      a0 = iVar3;
      if (iVar3 < iVar3 + param_5) {
        do {
          iVar1 = x002_flag_test(0x11e);
          if (iVar1 != 0) {
            iVar1 = s1st_text_cell_addr(10,10);
            s1st_print_hex(a0_00,iVar1);
            s1st_wait_frames(0);
          }
          iVar1 = x002_flag_test(0x11e);
          if (iVar1 != 0) {
            iVar1 = s1st_text_cell_addr(10,0xb);
            s1st_print_hex(a0,iVar1);
            pipe_r0 = ((s32 (*)())s1st_wait_frames)(10);
          }
          iVar1 = x012_occ_get(a0_00,a0);
          pipe_r0 = (word)iVar1;
          if ((pipe_r0 != 0xff) && (pipe_r0 != 0x80)) {
            *(word *)(a0_01 * 2 + param_6) = pipe_r0;
            a0_01 = (int)(short)((short)a0_01 + 1);
          }
          if (param_7 != 0) {
            x012_range_cell_set(param_7,a0_00,a0);
          }
          a0 = (int)(short)((short)a0 + 1);
        } while (a0 < iVar3 + param_5);
      }
      a0_00 = (int)(short)((short)a0_00 + 1);
    } while (a0_00 < iVar2 + param_4);
  }
  x012_occ_clear();
  iVar2 = x002_flag_test(0x11e);
  if (iVar2 != 0) {
    iVar2 = s1st_text_cell_addr(10,0xc);
    s1st_print_hex(a0_01,iVar2);
    s1st_wait_frames(10);
  }
  return a0_01;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x007_unit_obj_slot ((s32 (*)())0x0605453C)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0606036C ((s32 (*)())FN(0x0606036C))
#define f_060603C8 ((s32 (*)())FN(0x060603C8))
#define f_06060404 ((s32 (*)())FN(0x06060404))
#define f_060604FC ((s32 (*)())FN(0x060604FC))
#define f_06061298 ((s32 (*)())FN(0x06061298))
#define f_06061374 ((s32 (*)())FN(0x06061374))
#define f_060617D4 ((s32 (*)())FN(0x060617D4))
#undef f_0605E680
undefined4 f_0605E3A4(void);
undefined4 f_0605E488(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605E500(int param_1);
void f_0605E680(void);
void f_0605E9F4(void);
void f_0605F0FC(void);
int f_0605F4F4(int param_1, int param_2, int param_3, int param_4, int param_5);
int f_06060CB4(int param_1, int param_2, int param_3, s16 *param_4, s16 *param_5);

ORIG(0x0605E3A4) undefined4 f_0605E3A4(void)
{
  /* funcdiff: --stub 06070000=0,06070030=0,06070060=0,0607006C=0,060700E4=0,06070150=0,0607015C=0,06070168=0,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701BC=0,060701D4=0,060701E0=0,060701F8=0,06070204=0,06070210=0,0607024C=0,06070264=0,0607027C=0,06070288=0,06070294=0,06070354=0,06070468=0,06070474=0 --nargs 06070000=1,06070030=2,06070060=1,0607006C=1,060700E4=2,06070150=1,0607015C=3,06070168=2,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701BC=1,060701D4=2,060701E0=2,060701F8=2,06070204=2,06070210=2,0607024C=2,06070264=2,0607027C=4,06070288=0,06070294=0,06070354=3,06070468=0,06070474=2 */
  /* the test state has X012 at the engine slots; a cutscene runs X022 there, so the X012 code at those slots misreads a cutscene's arguments and faults or hangs: the exports this function calls are answered (0), their argument counts are X022's, and every call is still compared by its arguments */
  int iVar1;
  
  (*(code *)0x2431250)(0x15c,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x012_range_from_cost(0x6062170,0x2d0000);
  (*(code *)0x2431260)(0x43d,0x210000);
  x005_sprite_register_sheet(0x210000);
  x002_flag_set(0x131);
  x012_battle_deploy(0x60620f8);
  ((s32 (*)())f_0605F0FC)();
  iVar1 = x002_get_unit_record(0x12);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E488) undefined4 f_0605E488(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a1;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E500) int f_0605E500(int param_1)
{
  /* funcdiff: --stub 06070000=0,06070030=0,06070060=0,0607006C=0,060700E4=0,06070150=0,0607015C=0,06070168=0,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701BC=0,060701D4=0,060701E0=0,060701F8=0,06070204=0,06070210=0,0607024C=0,06070264=0,0607027C=0,06070288=0,06070294=0,06070354=0,06070468=0,06070474=0 --nargs 06070000=1,06070030=2,06070060=1,0607006C=1,060700E4=2,06070150=1,0607015C=3,06070168=2,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701BC=1,060701D4=2,060701E0=2,060701F8=2,06070204=2,06070210=2,0607024C=2,06070264=2,0607027C=4,06070288=0,06070294=0,06070354=3,06070468=0,06070474=2 */
  /* the test state has X012 at the engine slots; a cutscene runs X022 there, so the X012 code at those slots misreads a cutscene's arguments and faults or hangs: the exports this function calls are answered (0), their argument counts are X022's, and every call is still compared by its arguments */
  s16 pos[2];
  s16 *list = (s16 *)0x060c8000;
  int unit;
  int px;
  int py;
  int iVar2;

  if (param_1 == 1) {
    x002_cutscene_begin();
    (*(code *)0x2431260)(0x43d,0x2d0000);
    x005_sprite_register_sheet(0x2d0000);
    f_0605E9F4();
    x002_scene_load_files(99);
    x002_cutscene_end();
    iVar2 = x002_get_unit_record(0x12);
    *(undefined1 *)(iVar2 + 0x96) = 1;
    return 1;
  }
  if (param_1 == 2) {
    x002_cutscene_begin();
    unit = *list++;
    while (unit != -1) {
      f_060617D4(unit, &pos[0], &pos[1]);
      px = pos[0] * 0x20 + 0x10;
      py = pos[1] * 0x20 + 0x10;
      x012_ai_follow_order(0xa0000, 0x50000);
      px = px << 16;
      py = py << 16;
      x012_ai_return_home_ex(px, -1, py, 1);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
      x012_occ_clear();
      x012_ai_strategy_item(unit, px, py);
      s1st_sound_cmd(0x22d);
      iVar2 = x012_unit_path_to(unit);
      *(undefined4 *)(iVar2 + 0x40) = *(undefined4 *)(iVar2 + 0x10);
      x012_path_dirs(unit, 0x6061edc);
      (*(volatile u32 *)0x06023B04) = 0x9a2;
      x012_e19(-1, 0x80);
      x012_cost_fill(0x14);
      unit = *list++;
    }
    x002_cutscene_end();
    return 1;
  }
  return 0;
}

ORIG(0x0605E680) void f_0605E680(void)
{
  /* funcdiff: --stub 06070000=0,06070030=0,06070060=0,0607006C=0,060700E4=0,06070150=0,0607015C=0,06070168=0,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701BC=0,060701D4=0,060701E0=0,060701F8=0,06070204=0,06070210=0,0607024C=0,06070264=0,0607027C=0,06070288=0,06070294=0,06070354=0,06070468=0,06070474=0 --nargs 06070000=1,06070030=2,06070060=1,0607006C=1,060700E4=2,06070150=1,0607015C=3,06070168=2,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701BC=1,060701D4=2,060701E0=2,060701F8=2,06070204=2,06070210=2,0607024C=2,06070264=2,0607027C=4,06070288=0,06070294=0,06070354=3,06070468=0,06070474=2 */
  /* the test state has X012 at the engine slots; a cutscene runs X022 there, so the X012 code at those slots misreads a cutscene's arguments and faults or hangs: the exports this function calls are answered (0), their argument counts are X022's, and every call is still compared by its arguments */
  undefined2 *puVar1;
  int iVar2;
  dword dVar3;
  int iVar4;
  dword dVar5;
  int a3;




  
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_ai_follow_order(0x60000,0x30000);
  x012_ai_return_home_ex(0x1300000,0xff240000,0x4100000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  dVar5 = 0x2500000;
  dVar3 = 0xff740000;
  iVar2 = 1;
  x012_ai_return_home_ex(0x1300000,0xff740000,0x2500000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  x012_cost_fill(0x1e);
  x012_e36(0,2);
  dVar5 = 0x17c0000;
  dVar3 = 0x1900000;
  x012_AI(0,0x1900000,0x17c0000);
  x012_occ_clear();
  x012_unit_slot_flags(0);
  a3 = 1;
  x012_ai_return_home_ex(0x17c0000,0xff9c0000,0x1680000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  x012_occ_clear();
  x012_unit_slot_flags(0);
  x012_ai_strategy_item(2,0x1900000,0x17c0000);
  x012_ai_strategy_item(3,0x1900000,0x17c0000);
  x012_ai_strategy_item(1,0x1900000,0x17c0000);
  x012_ai_strategy_item(0x3d,0x1900000,0x17c0000);
  iVar2 = x012_unit_path_to(1);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x012_unit_path_to(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x012_unit_path_to(3);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x012_unit_path_to(2);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0,2);
  x012_AI(0,0x1900000,0x1b00000);
  x012_e36(1,2);
  dVar3 = 0x1700000;
  x012_AI(1,0x1700000,0x1900000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x1b00000,0x1900000);
  x012_e36(3,2);
  x012_AI(3,0x1a00000,0x1700000);
  x012_AI(2,0x1800000,0x1700000);
  x012_unit_slot_flags(0);
  x012_unit_slot_flags(1);
  x012_unit_slot_flags(3);
  x012_unit_slot_flags(2);
  x012_unit_slot_flags(0x3d);
  x012_e36(0,1);
  x012_e36(1,1);
  x012_e36(2,1);
  x012_e36(3,1);
  iVar4 = 1;
  x012_e36(0x3d,1);
  x012_cost_fill(5);
  iVar2 = x012_unit_path_to(1);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(3);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(2);
  iVar4 = 1;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_unit_has_held_triggers(2, 0x1);
  x012_cost_fill(5);
  iVar4 = 0x80;
  iVar2 = iVar4;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(3,3);
  x012_unit_set_ai_mode(3);
  x012_cost_fill(5);
  iVar2 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  iVar2 = iVar4;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(5);
  iVar2 = 4;
  x012_e36(3,4);
  x012_unit_set_ai_mode(3);
  x012_cost_fill(5);
  iVar2 = iVar4;
  x012_e19(3,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(5);
  iVar2 = iVar4;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(5);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5);
  iVar2 = iVar4;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar2 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(5);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(5);
  iVar2 = iVar4;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_monster(0,1);
  x012_cost_fill(5);
  iVar2 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  x012_cost_fill(5);
  x012_e19(1,0x80);
  x012_cost_fill(10);
  asm volatile("");
}

ORIG(0x0605E9F4) void f_0605E9F4(void)
{
  /* funcdiff: --stub 06070000=0,06070030=0,06070060=0,0607006C=0,060700E4=0,06070150=0,0607015C=0,06070168=0,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701BC=0,060701D4=0,060701E0=0,060701F8=0,06070204=0,06070210=0,0607024C=0,06070264=0,0607027C=0,06070288=0,06070294=0,06070354=0,06070468=0,06070474=0 --nargs 06070000=1,06070030=2,06070060=1,0607006C=1,060700E4=2,06070150=1,0607015C=3,06070168=2,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701BC=1,060701D4=2,060701E0=2,060701F8=2,06070204=2,06070210=2,0607024C=2,06070264=2,0607027C=4,06070288=0,06070294=0,06070354=3,06070468=0,06070474=2 */
  /* the test state has X012 at the engine slots; a cutscene runs X022 there, so the X012 code at those slots misreads a cutscene's arguments and faults or hangs: the exports this function calls are answered (0), their argument counts are X022's, and every call is still compared by its arguments */
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  dword dVar4;
  int iVar5;
  dword dVar6;

  dword dVar7;


  
  f_060617D4(0x12,0x6063890,0x6063892);
  (*(volatile s16 *)0x06063890) = 0x270;
  (*(volatile s16 *)0x06063892) = 0x670;
  s1st_sound_cmd(2);
  x012_battle_tables_mask(0x6062068);
  (*(volatile u32 *)0x06023B04) = 0x98c;
  dVar4 = 0x10000000;
  x012_ai_strategy_item(0x12,0x10000000,0x10000000);
  iVar2 = 0x80;
  x012_e19(0x12,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_ai_strategy_magic(0,1);
  x012_occ_clear();
  x012_cost_fill(10);
  iVar2 = -0x4000;
  x012_unit_slot_param(0, -0x4000);
  x012_cost_fill(10);
  iVar2 = 0x4000;
  x012_unit_slot_param(0, 0x4000);
  x012_cost_fill(10);
  iVar2 = -0x4000;
  x012_unit_slot_param(0, -0x4000);
  x012_cost_fill(5);
  iVar2 = 0x80;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0x3c,0x80);
  x012_cost_fill(10);
  FUN_06070474(0,0);
  iVar2 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0x3c,0x80);
  x012_cost_fill(10);
  x012_e36(0x40,0);
  iVar2 = 0;
  x012_unit_slot_param(0, 0x0);
  x012_cost_fill(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1800;
  x012_ai_strategy_item
            (0x3e,(int)(short)(*(volatile s16 *)0x06063890) << 0x10,(int)(short)(*(volatile s16 *)0x06063892) << 0x10);
  x012_ai_strategy_item
            (0x3f,(int)(short)(*(volatile s16 *)0x06063890) << 0x10,(int)(short)(*(volatile s16 *)0x06063892) << 0x10);
  iVar5 = (int)(short)(*(volatile s16 *)0x06063892) << 0x10;
  iVar3 = (int)(short)(*(volatile s16 *)0x06063890) << 0x10;
  x012_ai_strategy_item(0x12,iVar3,iVar5);
  iVar2 = x012_unit_path_to(0x3e);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x3f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x12);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = 1;
  x012_ai_strategy_magic(0x12,1);
  x012_cost_fill(0x5a);
  iVar5 = (int)(short)(*(volatile s16 *)0x06063892) << 0x10;
  iVar3 = (int)(short)(*(volatile s16 *)0x06063890) << 0x10;
  x012_ai_strategy_item(0x40,iVar3,iVar5);
  iVar2 = x012_unit_path_to(0x40);
  *(dword *)(iVar2 + 0x1c) = 0x18000;
  iVar2 = x012_unit_path_to(0x40);
  *(dword *)(iVar2 + 0x20) = 0x10000;
  iVar2 = x012_unit_path_to(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(0x40);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  s1st_sound_cmd(0x24b);
  iVar2 = 2;
  x012_e36(0x40,2);
  x012_cost_fill(0x12);
  iVar2 = x012_unit_path_to(0x12);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_unit_slot_param(0x12, 0x0);
  x012_unit_slot_param(0x3e, 0x0);
  iVar3 = 0;
  x012_unit_slot_param(0x3f, 0x0);
  x012_cost_fill(10);
  iVar2 = x012_unit_path_to(0x12);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x3e);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = 5;
  x012_e36(0x3e,5);
  x012_cost_fill(10);
  x012_ai_strategy_item
            (0x41,(int)(short)(*(volatile s16 *)0x06063890) << 0x10,(int)(short)(*(volatile s16 *)0x06063892) << 0x10);
  dVar4 = 0x40000;
  x012_unit_path_to_partial(0x41,0x80000,0x40000);
  x012_ai_approach_attack(0x41,2);
  dVar7 = 0x2700000;
  x012_AI(0x41,0x2700000,0x6f00000);
  x012_unit_slot_flags(0x41);
  dVar6 = 0x6f00000;
  dVar4 = dVar7;
  x012_ai_strategy_item(0x40,0x2700000,0x6f00000);
  iVar2 = x012_unit_path_to(0x40);
  *(dword *)(iVar2 + 0x1c) = 0x18000;
  iVar2 = x012_unit_path_to(0x40);
  *(dword *)(iVar2 + 0x20) = 0x10000;
  x012_e36(0x40,1);
  dVar6 = 0x10000000;
  dVar4 = 0x10000000;
  x012_ai_strategy_item(0x41,0x10000000,0x10000000);
  s1st_sound_cmd(0x223);
  x012_cost_fill(0xf);
  (*(volatile u32 *)0x06023AF4) = 1;
  x012_unit_clear_status(0x1f, 0x18, 0x18);
  s1st_sound_cmd(0x21f);
  iVar5 = 1;
  dVar4 = 0x6f00000;
  x012_ai_return_home_ex(0x2700000,-1,0x6f00000,1);
  iVar2 = 1;
  x005_camera_shake(0xa0000,1);
  x012_cost_fill(1,iVar2);
  (*(volatile u32 *)0x06023AF4) = 0x14;
  iVar3 = 0;
  iVar2 = 0;
  x012_unit_clear_status(0x14, 0x0, 0x0);
  x012_cost_fill(0x28);
  s1st_sound_cmd(0x227);
  (*(volatile u32 *)0x06023AF4) = 1;
  iVar3 = 0x18;
  iVar2 = 0x18;
  x012_unit_clear_status(0x1f, 0x18, 0x18);
  x002_flag_set(0x280);
  x012_cost_fill(1);
  f_06061298(0x606217a);
  f_06061374(0x6062204);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x012_unit_clear_status(0, 0x0, 0x0);
  dVar4 = 0x6f00000;
  x012_ai_strategy_item(0x80,0x2700000,0x6f00000);
  x012_cost_fill(5);
  iVar2 = x012_unit_path_to(0x3f);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  dVar7 = 0x50000;
  dVar4 = 0xa0000;
  x012_unit_path_to_partial(0x3f,0xa0000,0x50000);
  iVar2 = x012_unit_path_to(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x2700000,0x3f00000);
  iVar3 = 1;
  dVar4 = 0x3f00000;
  iVar2 = -1;
  x012_ai_return_home_ex(0x2700000,-1,0x3f00000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x012_cost_fill(0x14);
  iVar2 = 5;
  x005_camera_shake(0,5);
  s1st_sound_cmd(0x220);
  x012_occ_clear();
  x012_unit_slot_flags(0x3f);
  x012_cost_fill(10);
  x012_ai_strategy_item(0x12,0x2700000,0x3f00000);
  x012_unit_slot_param(0x12, 0x0);
  dVar7 = 0x10000000;
  dVar4 = 0x10000000;
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000);
  iVar2 = x012_unit_path_to(0x12);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_cost_fill(10);
  iVar3 = 1;
  dVar4 = 0x6f00000;
  iVar2 = -1;
  x012_ai_return_home_ex(0x2700000,-1,0x6f00000,1);
  x012_occ_clear();
  x012_cost_fill(10);
  iVar2 = 5;
  x012_e36(0x80,5);
  x012_cost_fill(0x1e);
  s1st_sound_cmd(0x254);
  iVar2 = 1;
  x005_camera_shake(0x50000,1);
  x012_cost_fill(1,iVar2);
  iVar2 = 5;
  x005_camera_shake(0,5);
  x012_cost_fill(0x1e,iVar2);
  s1st_sound_cmd(0x254);
  iVar2 = 1;
  x005_camera_shake(0x50000,1);
  x012_cost_fill(1,iVar2);
  iVar2 = 5;
  x005_camera_shake(0,5);
  x012_unit_set_ai_mode(0x80,iVar2);
  x012_cost_fill(5);
  iVar2 = 0;
  x005_camera_shake(0,0);
  x012_cost_fill(0xf,iVar2);
  iVar2 = 6;
  x012_e36(0x80,6);
  x012_cost_fill(10);
  s1st_sound_cmd(0x253);
  x012_cost_fill(10);
  iVar2 = f_0606036C(0xb3);
  *(dword *)(iVar2 + 0x1c) = 0x20000;
  *(dword *)(iVar2 + 0x20) = 0x20000;
  *(dword *)(iVar2 + 0x24) = 0x20000;
  f_06060534(0xb3,0x2700000,0x6f00000);
  dVar7 = 0x40000;
  f_060603C8(0xb3,0x80000, 0x40000);
  dVar4 = 0x6061e2c;
  f_06060404(0xb3, 0x6061e2c);
  x012_cost_fill(0xf,dVar4,dVar7);
  dVar4 = 0x6061e48;
  f_06060404(0xb3, 0x6061e48);
  x012_cost_fill(5);
  s1st_sound_cmd(0x254);
  s1st_sound_cmd(0x252);
  x012_ai_follow_order(0x70000,0x38000);
  x005_camera_shake(0x10000,1);
  dVar4 = 0x3d00000;
  iVar5 = 1;
  iVar2 = -1;
  x012_ai_return_home_ex(0x2700000,-1,0x3d00000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x012_cost_fill(0x5a);
  dVar7 = 0x40000;
  dVar4 = 0x80000;
  x012_unit_path_to_partial(0x12,0x80000,0x40000);
  iVar2 = x012_unit_path_to(0x12);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_ai_approach_attack(0x12,3);
  x012_AI(0x12,0x2100000,0x3f00000);
  f_060604FC(0xb3);
  x005_camera_shake(0x20000,2);
  s1st_sound_cmd(0xfb);
  s1st_sound_cmd(0x223);
  x012_unit_slot_param(0x12, 0x4000);
  dVar4 = 0x3b00000;
  x012_ai_strategy_item(0x40,0x2700000,0x3b00000);
  iVar2 = 1;
  x012_e36(0x40,1);
  x012_cost_fill(5);
  dVar7 = 0x19100000;
  dVar4 = dVar7;
  f_06060534(0xb3, 0x19100000, 0x19100000);
  x012_cost_fill(10,dVar7,dVar4);
  iVar2 = 0;
  x005_camera_shake(0,0);
  x012_cost_fill(10,iVar2);
  iVar3 = 0x80;
  x012_e19(0x3c,0x80);
  x012_cost_fill(10);
  iVar2 = x012_unit_path_to(0x3d);
  x005_obj_free(iVar2);
  puVar1 = (undefined4 *)x007_unit_obj_slot(0x3d);
  *puVar1 = 0;
  iVar2 = x012_unit_path_to(0x3e);
  x005_obj_free(iVar2);
  puVar1 = (undefined4 *)x007_unit_obj_slot(0x3e);
  *puVar1 = 0;
  iVar2 = x012_unit_path_to(0x3f);
  x005_obj_free(iVar2);
  puVar1 = (undefined4 *)x007_unit_obj_slot(0x3f);
  *puVar1 = 0;
  iVar2 = x012_unit_path_to(0x40);
  x005_obj_free(iVar2);
  puVar1 = (undefined4 *)x007_unit_obj_slot(0x40);
  *puVar1 = 0;
  iVar2 = x012_unit_path_to(0x41);
  x005_obj_free(iVar2);
  puVar1 = (undefined4 *)x007_unit_obj_slot(0x41);
  *puVar1 = 0;
  s1st_sound_cmd(0xf0);
  x012_cost_fill(0x3c);
  x002_play_scene_music();
  asm volatile("");
}

ORIG(0x0605F0FC) void f_0605F0FC(void)
{
  /* funcdiff: --stub 06070000=0,06070030=0,06070060=0,0607006C=0,060700E4=0,06070150=0,0607015C=0,06070168=0,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701BC=0,060701D4=0,060701E0=0,060701F8=0,06070204=0,06070210=0,0607024C=0,06070264=0,0607027C=0,06070288=0,06070294=0,06070354=0,06070468=0,06070474=0 --nargs 06070000=1,06070030=2,06070060=1,0607006C=1,060700E4=2,06070150=1,0607015C=3,06070168=2,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701BC=1,060701D4=2,060701E0=2,060701F8=2,06070204=2,06070210=2,0607024C=2,06070264=2,0607027C=4,06070288=0,06070294=0,06070354=3,06070468=0,06070474=2 */
  /* the test state has X012 at the engine slots; a cutscene runs X022 there, so the X012 code at those slots misreads a cutscene's arguments and faults or hangs: the exports this function calls are answered (0), their argument counts are X022's, and every call is still compared by its arguments */
  int iVar1;
  dword dVar2;
  dword dVar3;
  int a3;
  int a1;


  dword a1_00;


  
  (*(volatile u32 *)0x06023B04) = 0x991;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  dVar3 = 0x7500000;
  dVar2 = 0xff560000;
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
  a3 = 1;
  x012_ai_return_home_ex(0x2b00000,0xff560000,0x7500000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  s1st_sound_cmd(0xf0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x25);
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  a1 = 0x80;
  iVar1 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_cost_fill(5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_cost_fill(5);
  x012_e19(0x3d,0x80);
  x012_ai_follow_order(0x50000,0x28000);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfeaaaaab;
  x012_ai_strategy_magic(0,1);
  iVar1 = 3;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0, 0x2);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(10);
  iVar1 = 0x3d;
  x012_monster(0,0x3d);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,0x3e);
  x012_unit_set_trigger_mask(0x3d,0x3e);
  iVar1 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  iVar1 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_cost_fill(5);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(0xf);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x3d,0x3e);
  x012_cost_fill(5);
  x012_e19(0x3d,0x80);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_unit_has_held_triggers(0, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_monster(0,1);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,0x3e);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(1,0x3e);
  x012_cost_fill(5);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(1,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(5);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(5);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_e36(0x3e,3);
  x012_e36(0x3d,3);
  x012_e36(1,3);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_cost_fill(10);
  x012_e36(0x3e,2);
  a1_00 = 0x2700000;
  x012_AI(0x3e,0x2700000,0x6b00000);
  x012_e36(1,2);
  x012_AI(1,0x2700000,0x6b00000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2700000,0x6b00000);
  x012_unit_slot_flags(0x3e);
  dVar3 = 0x10000000;
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  x012_unit_slot_flags(1);
  x012_ai_strategy_item(1,0x10000000,0x10000000);
  x012_unit_slot_flags(0x3d);
  dVar2 = dVar3;
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_cost_fill(10);
  x012_e36(0,2);
  dVar2 = 0x7080000;
  x012_AI(0,0x2700000,0x7080000);
  x012_cost_fill(0x14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  asm volatile("");
}

ORIG(0x0605F4F4) int f_0605F4F4(int param_1, int param_2, int param_3, int param_4, int param_5)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  param_1 = (s16)param_1;
  if (param_1 == 0x80) {
    return (s16)((s32 (*)())f_06060CB4)(param_1, param_2, param_3, param_4, param_5);
  }
  return 0;
}

ORIG(0x06060CB4) int f_06060CB4(int param_1, int param_2, int param_3, s16 *param_4, s16 *param_5)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  s16 arr[72];
  s16 n0, n1, n2;
  s8 lista[4];
  s8 listb[4];
  int x, y;
  s16 *p;
  int unit = (s16)param_1;
  int a, b, i, sel;
  u8 st;
  u32 nx;
  s8 c;
  int rec;

  rec = x002_get_unit_record(unit);
  x = *(u8 *)(rec + 0x7c);
  y = *(u8 *)(rec + 0x7e);
  *param_5 = 0xffff;
  p = param_5 + 1;
  *p = 0xffff;
  st = *(u8 *)(x002_get_unit_record(unit) + 2);
  if (st == 1) {
    *param_4 = 1;
    param_4[1] = 0x31;
    param_4[2] = 2;
    n0 = ((s32 (*)())f_06061A14)(unit, (s16)(x - 2), (s16)(y - 4), 5, 9, param_4 + 4, 0);
    param_4[3] = n0;
    f_06061C70(0, 2);
    param_4[param_4[3] + 4] = 0xffff;
    nx = 2;
    *param_5 = 0xffff;
    *p = 0xffff;
    *(u8 *)(x002_get_unit_record(unit) + 2) = nx;
    return 1;
  }
  if (st < 2) {
    if (st != 0) {
      return 1;
    }
    *param_4 = 1;
    param_4[1] = 0x31;
    param_4[2] = 1;
    n0 = ((s32 (*)())f_06061A14)(unit, (s16)(x - 2), (s16)(y - 4), 5, 9, param_4 + 4, 0);
    param_4[3] = n0;
    f_06061C70(0, 1);
    param_4[param_4[3] + 4] = 0xffff;
    nx = 1;
    *param_5 = 0xffff;
    *p = 0xffff;
    *(u8 *)(x002_get_unit_record(unit) + 2) = nx;
    return 1;
  }
  if (st != 2) {
    return 1;
  }
  a = 0;
  b = 0;
  n0 = ((s32 (*)())f_06061A14)(unit, (s16)(x - 2), (s16)(y - 0x1a), 3, 25, arr, 0);
  if (n0 > 0) {
    lista[0] = 0;
    b = 1;
    if (a < n0) {
      for (i = 0; i < n0; i = (s16)(i + 1)) {
        if (arr[i] < 0x80) {
          a = 1;
          break;
        }
      }
    }
  }
  n1 = ((s32 (*)())f_06061A14)(unit, (s16)(x - 1), (s16)(y - 0x1a), 3, 25, arr, 0);
  if (n1 > 0) {
    lista[b] = 1;
    b = (s16)(b + 1);
    if (0 < n1) {
      for (i = 0; i < n1; i = (s16)(i + 1)) {
        if (arr[i] < 0x80) {
          listb[a] = 1;
          a = (s16)(a + 1);
          break;
        }
      }
    }
  }
  n2 = ((s32 (*)())f_06061A14)(unit, x, (s16)(y - 0x1a), 3, 25, arr, 0);
  if (n2 > 0) {
    lista[b] = 2;
    b = (s16)(b + 1);
    if (0 < n2) {
      for (i = 0; i < n2; i = (s16)(i + 1)) {
        if (arr[i] < 0x80) {
          listb[a] = 2;
          a = (s16)(a + 1);
          break;
        }
      }
    }
  }
  if (b != 0) {
    if (a == 0) {
      sel = (s16)s1st_rand_n(b);
      c = lista[sel];
    } else {
      sel = (s16)s1st_rand_n(a);
      c = listb[sel];
    }
    *param_4 = 1;
    param_4[1] = 0x32;
    param_4[2] = 1;
    if (c == 1) {
      n0 = ((s32 (*)())f_06061A14)(unit, (s16)(x - 1), (s16)(y - 0x1a), 3, 25, param_4 + 4, 0);
      param_4[3] = n0;
      param_4[n0 + 4] = 0xffff;
      *(u8 *)(x002_get_unit_record(unit) + 2) = 0;
      f_06061C70(0, 4);
    } else if (c < 2) {
      if (c != 0) {
        return 1;
      }
      n0 = ((s32 (*)())f_06061A14)(unit, (s16)(x - 2), (s16)(y - 0x1a), 3, 25, param_4 + 4, 0);
      param_4[3] = n0;
      param_4[n0 + 4] = 0xffff;
      *(u8 *)(x002_get_unit_record(unit) + 2) = 0;
      f_06061C70(0, 3);
    } else {
      if (c != 2) {
        return 1;
      }
      n0 = ((s32 (*)())f_06061A14)(unit, x, (s16)(y - 0x1a), 3, 25, param_4 + 4, 0);
      param_4[3] = n0;
      param_4[n0 + 4] = 0xffff;
      *(u8 *)(x002_get_unit_record(unit) + 2) = 0;
      f_06061C70(0, 5);
    }
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    return 1;
  }
  *param_4 = 99;
  param_4[3] = 0;
  param_4[4] = 0xffff;
  param_4[param_4[3] + 4] = 0xffff;
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  *(u8 *)(x002_get_unit_record(unit) + 2) = 0;
  return 1;
}

