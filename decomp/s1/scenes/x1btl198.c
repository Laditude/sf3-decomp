/* X1BTL198.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
undefined4 f_0605E4D0(void);
void f_0605F318(int param_1,int param_2,int param_3,int param_4);
undefined4 f_0605F3A4(short param_1);

ORIG(0x0605E4D0) undefined4 f_0605E4D0(void)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int iVar4;
  int iVar5;
  int unaff_r14;
  int a1;
  int in_pr;
  
  iVar1 = x002_flag_test(0x45a);
  if (iVar1 != 1) {
    x007_map_reset();
    dVar3 = 0x2d0000;
    x022_load_char_sprites(0x6061584,0x2d0000);
    x022_cutscene_start(0x060614C4);
    (*(volatile u32 *)0x06023B04) = 0x985;
    iVar1 = x022_camera_obj();
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    dVar3 = 0x2400000;
    dVar2 = 0xff600000;
    iVar4 = 0;
    x012_ai_return_home_ex(0xfe000000,0xff600000,0x2400000,0);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x012_cost_fill(0x1e,dVar2,dVar3,iVar4);
    x012_occ_clear();
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_ai_strategy_magic(0,1,dVar3,iVar4);
    dVar2 = 0x50000;
    x012_ai_follow_order(0xa0000,0x50000,dVar3,iVar4);
    x012_cost_fill(0xa0,dVar2,dVar3,iVar4);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x012_occ_clear();
    x012_cost_fill(0x4a,dVar2,dVar3,iVar4);
    iVar5 = 0x80;
    x012_e19(-1,0x80,dVar3,iVar4);
    x012_unit_set_trigger_mask(1,0);
    x012_unit_set_trigger_mask(0,1);
    x012_unit_set_trigger_mask(9,0x40);
    iVar1 = 9;
    x012_unit_set_trigger_mask(0x40,9);
    x012_cost_fill(0x14,iVar1,dVar3,iVar4);
    a1 = -0x5000;
    x012_unit_slot_param(0, -0x5000);
    x012_unit_slot_param(1, -0x5000);
    x012_unit_slot_param(9, -0x5000);
    iVar1 = a1;
    x012_unit_slot_param(0x40, -0x5000);
    x012_cost_fill(10,iVar1,dVar3,iVar4);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x20,iVar1,dVar3,iVar4);
    iVar1 = iVar5;
    x012_e19(0x3d,0x80,dVar3,iVar4);
    x012_cost_fill(0x20,iVar1,dVar3,iVar4);
    x012_ai_follow_order(0xc0000,0x60000,dVar3,iVar4);
    x012_ai_return_home_ex(0x6e00000,0xff000000,0x1200000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    x012_occ_clear();
    dVar2 = 0x1e00000;
    iVar4 = 1;
    iVar1 = 0;
    x012_ai_return_home_ex(0x3000000,0,0x1e00000,1);
    x012_occ_clear();
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    iVar1 = iVar5;
    x012_e19(-1,0x80,dVar2,iVar4);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4);
    iVar1 = iVar5;
    x012_e19(0x3d,0x80,dVar2,iVar4);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e, 0x1);
    x012_cost_fill(10,iVar1,dVar2,iVar4);
    iVar1 = iVar5;
    x012_e19(-1,0x80,dVar2,iVar4);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4);
    iVar1 = iVar5;
    x012_e19(0,0x80,dVar2,iVar4);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    x012_unit_set_trigger_mask(0x3f,0x3e);
    iVar1 = 0x3f;
    x012_unit_set_trigger_mask(0x3e,0x3f);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    x012_unit_slot_param(0x3f, 0x4000);
    iVar1 = 0x4000;
    x012_unit_slot_param(0x3e, 0x4000);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    x012_e19(-1,0x80,dVar2,iVar4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e, 0x1);
    x012_cost_fill(10,iVar1,dVar2,iVar4);
    x012_e36(0x3e,4);
    iVar1 = 4;
    x012_e36(0x3e,4);
    x012_cost_fill(10,iVar1,dVar2,iVar4);
    iVar1 = iVar5;
    x012_e19(-1,0x80,dVar2,iVar4);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4);
    iVar1 = 1;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x012_ai_strategy_magic(0,1,dVar2,iVar4);
    x012_cost_fill(0x60,iVar1,dVar2,iVar4);
    iVar1 = 0;
    x012_unit_set_trigger_mask(1,0);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4);
    iVar1 = iVar5;
    x012_e19(1,0x80,dVar2,iVar4);
    x012_cost_fill(10,iVar1,dVar2,iVar4);
    iVar1 = 1;
    x012_unit_set_trigger_mask(0,1);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    x012_e36(0,3);
    iVar1 = 3;
    x012_e36(1,3);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    x012_unit_set_trigger_mask(0,0x3d);
    iVar1 = 0;
    x012_unit_set_trigger_mask(0x3d,0);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    x012_e19(0,0x80,dVar2,iVar4);
    x012_cost_fill(0x20,iVar5,dVar2,iVar4);
    x012_unit_slot_param(0, -0x5000);
    x012_unit_slot_param(1, -0x5000);
    iVar1 = 0x40;
    x012_unit_set_trigger_mask(0x3d,0x40);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    x012_e19(0x3d,0x80,dVar2,iVar4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x40, 0x1);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4);
    x012_e36(0x3d,3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x40, 0x1);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4);
    iVar1 = 0x4000;
    x012_unit_slot_param(0x40, 0x4000);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4);
    dVar3 = 0x50000;
    x012_unit_path_to_partial(0x40,0xa0000,0x50000,iVar4);
    x012_e36(0x40,1);
    dVar2 = 0x60612fc;
    x012_path_dirs(0x40,0x60612fc,dVar3,iVar4);
    x012_ai_return_home(0x40,dVar2,dVar3,iVar4);
    x012_path_dirs(0x40,0x6061320,dVar3,iVar4);
    x012_e36(0x40,2);
    dVar2 = 0x1b00000;
    x012_AI(0x40,0x9200000,0x1b00000,iVar4);
    x012_ai_follow_order(0xb0000,0x58000,dVar2,iVar4);
    dVar3 = 0x2600000;
    dVar2 = 0xffa00000;
    iVar5 = 1;
    x012_ai_return_home_ex(0x6600000,0xffa00000,0x2600000,1);
    x012_cost_fill(0x28,dVar2,dVar3,iVar5);
    dVar2 = 0x10000000;
    x012_ai_strategy_item(0x40,0x10000000,0x10000000,iVar5);
    x012_unit_slot_param(0x3d, -0x5000);
    x012_cost_fill(0x14,a1,dVar2,iVar5);
    x012_e36(0x3d,4);
    iVar1 = 4;
    x012_e36(0x3d,4);
    x012_cost_fill(0x20,iVar1,dVar2,iVar5);
    x012_e19(0x3d,0x80,dVar2,iVar5);
    x002_flag_set(0x45a);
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

ORIG(0x0605F318) void f_0605F318(int param_1,int param_2,int param_3,int param_4)
{
  dword dVar1;
  int a1;
  dword dVar2;
  int a2;
  int iVar3;
  int unaff_r14;
  int in_pr;
  
  iVar3 = 0;
  do {
    dVar1 = 0x10000000;
    dVar2 = 0x10000000;
    x012_ai_strategy_item(param_1,0x10000000,0x10000000,param_4);
    x012_cost_fill(1,dVar1,dVar2,param_4);
    a2 = param_3 << 0x10;
    a1 = param_2 << 0x10;
    x012_ai_strategy_item(param_1,a1,a2,param_4);
    x012_cost_fill(1,a1,a2,param_4);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x10);
  s1st_sound_cmd(0x246);
  dVar2 = 0x10000000;
  dVar1 = dVar2;
  x012_ai_strategy_item(param_1,0x10000000,0x10000000,param_4);
  x012_cost_fill(1,dVar2,dVar1,param_4);
  return;
}

ORIG(0x0605F3A4) undefined4 f_0605F3A4(short param_1)
{
  char cVar1;
  int iVar2;
  char *pcVar3;
  byte *pbVar4;
  
  if (param_1 == 0x8a) {
    iVar2 = x002_get_unit_record(0x8a);
    if ((*(byte *)(iVar2 + 0x98) == 0) || (4 < *(byte *)(iVar2 + 0x98))) {
      iVar2 = x012_AI(3,0,0,0,0);
      if ((short)iVar2 == 0) {
        iVar2 = x002_get_unit_record(0x8a);
        *(byte *)(iVar2 + 0x47) = *(byte *)(iVar2 + 0x47) & 0xfc | 1;
        return 9;
      }
    }
    else if (*(short *)(iVar2 + 0x82) < 1) {
      pbVar4 = (byte *)(iVar2 + 0x47);
      if ((*pbVar4 & 3) == 0) {
        return 0;
      }
      pcVar3 = (char *)x002_get_unit_record(0x8a);
      cVar1 = *pcVar3;
      *pcVar3 = cVar1 + -1;
      if ((char)(cVar1 + -1) == '\0') {
        *pbVar4 = *pbVar4 & 0xfc | (*pbVar4 & 3) - 1;
        return 9;
      }
    }
  }
  else {
    if (param_1 != 0x8b) {
      return 0;
    }
    iVar2 = x002_get_unit_record(0x8b);
    if ((*(byte *)(iVar2 + 0x98) == 0) || (4 < *(byte *)(iVar2 + 0x98))) {
      iVar2 = x012_AI(3,0,0,0,0);
      if ((short)iVar2 == 0) {
        iVar2 = x002_get_unit_record(0x8b);
        *(byte *)(iVar2 + 0x47) = *(byte *)(iVar2 + 0x47) & 0xfc | 1;
        return 0xe;
      }
    }
    else if (*(short *)(iVar2 + 0x82) < 1) {
      pbVar4 = (byte *)(iVar2 + 0x47);
      if ((*pbVar4 & 3) == 0) {
        return 0;
      }
      pcVar3 = (char *)x002_get_unit_record(0x8b);
      cVar1 = *pcVar3;
      *pcVar3 = cVar1 + -1;
      if ((char)(cVar1 + -1) == '\0') {
        *pbVar4 = *pbVar4 & 0xfc | (*pbVar4 & 3) - 1;
        return 0xe;
      }
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E988(void);
undefined4 f_0605EB34(void);

ORIG(0x0605E988) undefined4 f_0605E988(void)
{
  /* funcdiff: --stub 0607027C=0,06070294=0x060E0000,06070264=0,060700E4=0,06070000=0,06070060=0,06070084=0 --nargs 0607027C=4,06070294=0,06070264=2,060700E4=2,06070000=1 */
  int iVar1;
  int a3;
  int a0;
  int iVar2;
  int a2;
  uint a0_00;
  int iVar3;
  dword a2_00;
  dword a1;

  undefined4 uVar4;

  
  s1st_debug_print(0x605e978,0,10);
  a0_00 = (uint)(byte)*(undefined2 *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
  s1st_debug_print_dec((u8)(a0_00),0,0xb);
  iVar1 = x002_get_unit_record((u8)(a0_00));
  s1st_debug_print_dec((u8)((uint)*(byte *)(iVar1 + 0x7c)),0,0xc);
  iVar1 = x002_get_unit_record((u8)(a0_00));
  s1st_debug_print_dec((u8)((uint)*(byte *)(iVar1 + 0x7d)),0,0xd);
  iVar1 = x002_get_unit_record((u8)(a0_00));
  a2 = 0xe;
  iVar2 = 0;
  s1st_debug_print_dec((u8)((uint)*(byte *)(iVar1 + 0x7e)),0,0xe);
  iVar1 = x012_find_boss((u8)*(volatile u8 *)((*(volatile u32 *)0x0602A054) + 0x101));
  iVar1 = x002_get_unit_record(iVar1);
  uVar4 = 0;
  if (*(short *)(iVar1 + 0x82) < 1) {
    iVar1 = 0x80;
    iVar3 = 0;
    do {
      a0 = iVar1;
      a3 = x002_get_unit_record(iVar1);
      if ((*(char *)(a3 + 0x98) == *(char *)((*(volatile u32 *)0x0602A054) + 0x101)) && (0 < *(short *)(a3 + 0x82)))
      {
        iVar3 = iVar3 + 1;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0xbc);
    uVar4 = 1;
    if (0 < iVar3) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x993;
      iVar1 = x022_camera_obj();
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      x022_camera_set_speed(0xc0000,0x60000);
      a2_00 = 0x1e00000;
      a1 = 0xff400000;
      x022_camera_move(0xe00000,0xff400000,0x1e00000,0);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
      s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      iVar2 = 1;
      x022_camera_move(0x6800000,0xff400000,0x1e00000,1);
      x022_wait(0x40);
      iVar1 = 0x80;
      x022_say(-1,0x80);
      x022_wait(0x20);
      x002_cutscene_end();
    }
  }
  return uVar4;
}

ORIG(0x0605EB34) undefined4 f_0605EB34(void)
{
  /* funcdiff: --stub 060701E0=0,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,06070198=0,0607018C=0,0607027C=0,06070294=0x060E0000,06070270=0,06070264=0,06070060=0,06070030=0,060700E4=0,06070000=0,06070468=0,06070060=0,06070084=0 --nargs 060701E0=2,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,06070198=1,0607018C=3,0607027C=4,06070294=0,06070270=0,06070264=2,06070060=1,06070030=2,060700E4=2,06070000=1 */
  s16 *cam;
  s32 i = 0, a = 0, b = 0;
  u32 mode = 2;

  if (x002_flag_test(0x45b) != 1) {
    ((s32 (*)())0x02431250)(0x15c, 0);
    s1st_fade_to_black(0x73, 0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    ((s32 (*)())0x06070468)();
    x022_load_char_sprites(0x6061584, 0x2d0000);
    x022_cutscene_start(0x6061594);
    (*(volatile u32 *)0x06023B04) = 0x994;
    cam = (*(s16 *volatile *)0x0603CA80);
    cam[1] = 0xd000;
    (*(s16 *volatile *)0x0603CA20)[0] = cam[0];
    (*(s16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    *((u8 *)x022_camera_obj() + 0x5d) = 0;
    x022_camera_reset_speed();
    x022_camera_set_speed(0x40000, 0x20000);
    x022_camera_move(0x2e00000, 0xff200000, 0x1000000, 1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
    x022_wait(0x20);
    x022_camera_set_speed(0xb0000, 0x58000);
    x022_camera_move(0xe00000, 0xffc00000, 0x1600000, 1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
    x022_wait(0x20);
    x022_actor_set_anim(0x3e, 4);
    x022_wait(0xa);
    x022_actor_set_anim(0x3e, 4);
    x022_wait(0xa);
    x022_actor_set_anim(0x3e, 4);
    x022_wait(0xa);
    x022_actor_set_anim(0x3e, 4);
    x022_actor_set_anim(0x3e, 1);
    x022_wait(0xa);
    x022_actor_boing(0x3e, 3);
    x022_wait(0x14);
    x022_actor_turn_to(0x3e, 0);
    x022_wait(0xa);
    x022_actor_turn_to(0x3e, -0x8000);
    x022_wait(0xa);
    x022_actor_turn_to(0x3e, -0x4000);
    x022_wait(0xa);
    x022_say(-1, 0x80);
    x022_wait(0x14);
    x022_actor_boing(0x3e, 3);
    x022_wait(0x14);
    x022_actor_turn_to(0x3e, -0x4000);
    x022_wait(0xa);
    x022_actor_turn_to(0x3e, 0x4000);
    x022_wait(0xa);
    x022_say(-1, 0x80);
    x022_wait(0xa);
    x022_actor_turn_to(0x3e, -0x4000);
    x022_wait(0xa);
    x022_actor_boing(0x3d, 1);
    x022_wait(0xa);
    x022_say(0x3d, 0x80);
    x022_wait(0x20);
    x022_actor_boing(0x3e, mode);
    x022_wait(0xa);
    x022_actor_turn_toward(0x3e, 0x3d);
    x022_wait(0xa);
    x022_say(-1, 0x80);
    x022_wait(0x20);
    x022_actor_set_anim(0x3d, 3);
    x022_wait(0xa);
    x022_say(0x3d, 0x80);
    x022_wait(0x20);
    x022_actor_set_anim(0x3e, 3);
    x022_actor_set_anim(0x3e, 1);
    x022_wait(0xa);
    x022_say(-1, 0x80);
    x022_wait(0x20);
    x022_actor_set_anim(0x3e, 4);
    x022_actor_set_anim(0x3e, 4);
    x022_actor_set_anim(0x3e, 1);
    x022_wait(0xa);
    x022_say(-1, 0x80);
    x022_wait(0x20);
    x022_actor_turn_toward(0, 1);
    x022_actor_turn_toward(1, 0);
    x022_wait(0xa);
    x022_actor_turn_to(0, 0x7000);
    x022_actor_turn_to(1, 0x1000);
    x022_actor_boing(0x3d, 1);
    x022_wait(0xa);
    x022_say(0x3d, 0x80);
    x022_wait(0x14);
    x022_actor_boing(0x3e, 1);
    x022_actor_set_anim(0x3e, 4);
    x022_actor_set_anim(0x3e, 4);
    x022_actor_set_anim(0x3e, 1);
    x022_wait(0xa);
    x022_say(-1, 0x80);
    x022_wait(0xa);
    x022_actor_boing(0, 1);
    x022_actor_boing(1, 1);
    x022_wait(0xa);
    x022_say(-1, 0x80);
    x022_wait(0x14);
    x022_actor_turn_toward(0, 1);
    x022_actor_turn_toward(1, 0);
    x022_wait(0xa);
    x022_actor_turn_to(0, 0x7000);
    x022_actor_turn_to(1, 0x1000);
    x022_actor_boing(0x3e, 1);
    x022_wait(8);
    x022_actor_boing(0x3e, 1);
    x022_wait(8);
    x022_actor_boing(0x3e, 1);
    x022_wait(8);
    x022_actor_boing(0x3e, 1);
    x022_wait(8);
    x022_actor_boing(0x3e, mode);
    x022_wait(8);
    x022_actor_boing(0x3e, mode);
    x022_wait(8);
    x022_actor_boing(0x3e, mode);
    x022_wait(8);
    x022_actor_boing(0x3e, 3);
    x022_wait(8);
    x022_actor_boing(0x3e, 3);
    x022_wait(8);
    x022_actor_boing(0x3e, 3);
    x022_wait(8);
    x022_actor_boing(0x3e, 3);
    x022_wait(8);
    x022_actor_boing(0x3e, 3);
    x022_wait(8);
    x022_actor_boing(0x3e, 3);
    x022_wait(8);
    x022_actor_boing(0x3e, 3);
    x022_wait(5);
    x022_actor_boing(0x3e, 3);
    x022_wait(5);
    x022_actor_boing(0x3e, 3);
    x022_wait(5);
    x022_actor_boing(0x3e, 3);
    x022_wait(5);
    ((s32 (*)())0x02718428)(0x3e, 1);
    x022_wait(5);
    ((s32 (*)())0x02718428)(0x3e, 1);
    x022_wait(5);
    ((s32 (*)())f_0605F318)(0x3e, 0x110, 0x1d0);
    x022_actor_boing(0x3d, 1);
    x022_wait(0xa);
    x022_actor_turn_toward(0, 1);
    x022_actor_turn_toward(1, 0);
    x022_wait(0xa);
    x022_actor_boing(0x3d, 1);
    x022_wait(0xa);
    x022_actor_set_anim(0, 4);
    x022_actor_set_anim(1, 4);
    x022_wait(0xa);
    x022_actor_set_anim(0, 4);
    x022_actor_set_anim(1, 4);
    x022_wait(0xa);
    x022_actor_turn_to(0, 0x4000);
    x022_actor_turn_to(1, 0x4000);
    x022_wait(0xa);
    x022_say(0, 0x80);
    x022_wait(0x20);
    x022_actor_boing(0x3d, 1);
    x022_wait(0x14);
    x022_actor_turn_toward(0, 1);
    x022_actor_turn_toward(1, 0);
    x022_wait(0xa);
    x022_actor_turn_to(0, 0x4000);
    x022_actor_turn_to(1, 0x4000);
    x022_wait(0xa);
    x022_say(1, 0x80);
    x022_wait(0x20);
    x022_actor_set_anim(0x3d, 4);
    x022_actor_set_anim(0x3d, 4);
    x022_wait(0x14);
    x022_say(0x3d, 0x80);
    x022_wait(0x20);
    x022_actor_set_anim(0x3d, 3);
    x022_wait(0x1e);
    x022_say(0x3d, 0x80);
    x022_wait(0xa);
    x022_actor_turn_toward(0, 1);
    x022_actor_turn_toward(1, 0);
    x022_wait(0xa);
    x022_actor_turn_to(0, 0x4000);
    x022_actor_turn_to(1, 0x4000);
    x022_wait(0xa);
    x022_actor_set_anim(0, 3);
    x022_actor_set_anim(1, 3);
    x022_wait(0xa);
    x022_actor_set_speed(0, 0x80000, 0x40000);
    x022_actor_set_speed(1, 0x50000, 0x20000);
    x022_actor_set_anim(0, mode);
    x022_actor_walk_to(0, 0x1b00000, 0x1900000);
    x022_actor_set_anim(1, mode);
    x022_actor_walk_to(1, 0x1b00000, 0x1b00000);
    x022_camera_move(0xe00000, 0xffe00000, 0x2000000, 1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
    x022_wait(0x60);
    x022_actor_set_anim(0x3d, mode);
    x022_actor_walk_to(0x3d, 0x1100000, 0x1d00000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d, 1);
    x022_wait(0x20);
    x022_actor_turn_to(0x3d, 0);
    x022_wait(0x20);
    x022_actor_turn_to(0x3d, -0x8000);
    x022_wait(0x20);
    x022_actor_turn_to(0x3d, -0x4000);
    x022_wait(0x20);
    x022_actor_set_pos(0, 0x10000000, 0x10000000);
    x022_actor_set_pos(1, 0x10000000, 0x10000000);
    x022_say(0x3d, 0x80);
    x022_wait(0x60);
    for (i = 0; i < 16; i++) {
      if (mode == 1) {
        a = 1;
        b = -0x21;
      } else if (mode < 2) {
        if (mode == 0) {
          a = 0;
          b = -0x21;
        }
      } else if (mode == 2) {
        a = 2;
        b = -0x22;
      }
      x022_camera_move(0xe00000, 0xffe00000, 0x2000000, 1);
      x022_wait(4);
      x022_camera_move((a + 0xe0) << 16, b << 16, 0x2000000, 1);
      x022_wait(4);
      if (i == 5) {
        mode = 1;
        (*(volatile u32 *)0x060646A4) -= 0x100000;
      }
      if (i == 10) {
        mode = 0;
        (*(volatile u32 *)0x060646A4) -= 0x40000;
      }
    }
    (*(volatile u32 *)0x060646A4) -= 0x40000;
    x022_camera_move(0x1200000, 0xffe00000, 0x1a00000, 1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_flag_set(0x45b);
    x002_cutscene_end();
  }
  return 0;
}

