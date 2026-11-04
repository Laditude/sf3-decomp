/* X1FNKA6.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E06C ((s32 (*)())0x0605E06C)
#define f_0605E3E0 ((s32 (*)())0x0605E3E0)
#define f_0605F904 ((s32 (*)())0x0605F904)
#define f_0605FACC ((s32 (*)())0x0605FACC)
#define f_0606002C ((s32 (*)())0x0606002C)
#define f_06060104 ((s32 (*)())0x06060104)
#define f_060612D0 ((s32 (*)())0x060612D0)
#define f_06062560 ((s32 (*)())0x06062560)
#define f_06062864 ((s32 (*)())0x06062864)
#define f_0606288C ((s32 (*)())0x0606288C)
#define f_060629A0 ((s32 (*)())0x060629A0)
undefined4 f_0605E0F0(void);
undefined4 f_0605E3C8(void);
void f_0605E418(void);
void f_0605E490(void);
void f_0605E508(void);
void f_0605E590(void);
void f_0605E608(void);
void f_0605E68C(void);
void f_0605E708(void);
void f_0605E788(void);
void f_0605E814(void);
void f_0605E894(void);
void f_0605E90C(void);
void f_06060058(int param_1,int param_2);
undefined4 f_0606052C(int param_1);

ORIG(0x0605E0F0) undefined4 f_0605E0F0(void)
{
  short sVar1;
  int iVar2;
  uint uVar3;
  
  x002_cutscene_begin();
  f_0605FACC(0xfa,0x10000000,0x10000000);
  iVar2 = f_0605F904(0xfa);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x002_flag_clear(0x201);
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if ((sVar1 == 0xc) || (sVar1 == 0xe)) {
    x002_flag_set(0x280);
    f_0605E06C(0);
    s1st_sound_cmd(0x1c);
    x002_flag_set(0x301);
    f_060612D0(0x6062f3c,*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102));
    uVar3 = x002_force_nibble_get(0xe4);
    if ((uVar3 & 7) == 0) {
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
    }
    x022_actor_run_script(0x37,0x6062b5c);
  }
  else {
    if ((sVar1 == 1) || (6 < sVar1)) {
      f_0605E06C(1);
    }
    (*(volatile u8 *)0x060B81DA) = 0x2b;
    f_060629A0();
    iVar2 = f_0605F904(3);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
  }
  f_06062864((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    s1st_sound_cmd(0x13);
  }
  if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xc) || (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xe)) {
    iVar2 = x022_actor_get(0x1f);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E3C8) undefined4 f_0605E3C8(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062560(0x987);
  return uVar1;
}

ORIG(0x0605E418) void f_0605E418(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x32);
  f_0605E3E0(0xa2);
  x022_actor_run_script(7,0x6062aec);
  x022_actor_wait_script(7);
  f_0606288C(4);
  f_0605E06C(0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E490) void f_0605E490(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x10e0000,0x32);
  f_0605E3E0(0xa3);
  x022_actor_run_script(7,0x6062ab4);
  x022_actor_wait_script(7);
  f_0606288C(6);
  f_0605E06C(0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E508) void f_0605E508(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x5a0000,0x32);
  f_0605E3E0(0xa4);
  s1st_sound_cmd(0);
  x022_actor_run_script(7,0x6062a7c);
  x022_actor_wait_script(7);
  s1st_sound_cmd(0x13);
  f_0606288C(3);
  f_0605E06C(0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E590) void f_0605E590(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x10e0000,0x32);
  f_0605E3E0(0xda);
  x022_actor_run_script(7,0x6062ab4);
  x022_actor_wait_script(7);
  f_0606288C(5);
  f_0605E06C(0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E608) void f_0605E608(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0,0x32);
  f_0605E3E0(0xa5);
  x022_actor_run_script(7,0x6062b24);
  x022_actor_wait_script(7);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E68C) void f_0605E68C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0,0x32);
  x022_actor_run_script(7,0x6062b24);
  x022_actor_wait_script(7);
  f_0606288C(8);
  f_0605E06C(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E708) void f_0605E708(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x5a0000,0x32);
  x022_actor_run_script(7,0x6062a7c);
  x022_actor_wait_script(7);
  f_0606288C(10);
  f_0605E06C(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E788) void f_0605E788(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x10e0000,0x32);
  x022_actor_run_script(7,0x6062ab4);
  x022_actor_wait_script(7);
  f_0606288C(7);
  x002_play_scene_music();
  f_0605E06C(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E814) void f_0605E814(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x5a0000,0x32);
  x022_actor_run_script(7,0x6062a7c);
  x022_actor_wait_script(7);
  f_0606288C(9);
  f_0605E06C(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E894) void f_0605E894(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0xb40000,0x32);
  x022_actor_run_script(7,0x6062aec);
  x022_actor_wait_script(7);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E90C) void f_0605E90C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x5a0000,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3700000,0xf00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3700000,0x1100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3600000,0x1300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3900000,0x1300000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x022_wait(0x14);
  x002_cutscene_end();
  return;
}

ORIG(0x06060058) void f_06060058(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x0606446C) != 0) {
    x003_window_close_se((*(volatile u32 *)0x0606446C));
    (*(volatile u32 *)0x0606446C) = 0;
  }
  (*(volatile u32 *)0x0606446C) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0xa1c,(*(volatile u32 *)0x0606446C),0,-1);
  x003_print_msg(0xa1d,(*(volatile u32 *)0x0606446C),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606446C),8,0xf);
  return;
}

ORIG(0x0606052C) undefined4 f_0606052C(int param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar4 = false;
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0xa19,0xa19);
  iVar5 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar4 = true;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_06060104(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)0x06066700) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x06066700) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0606002C(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06066700) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x06066700) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06066700) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return 0xffffffff;
          }
          sVar3 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar3);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          x008_texts_free();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar3,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_0606002C(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_06060058(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06066700) + 3,0x57,0x14,0x81);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060FE8 ((s32 (*)())0x06060FE8)
#define f_06061478 ((s32 (*)())0x06061478)
int f_0605E330(void);
int f_0605EA24(void);

ORIG(0x0605E330) int f_0605E330(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060FE8(0x3d,0xa22);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EA24) int f_0605EA24(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x46,7);
  iVar1 = f_06061478(0x46,0x9f8);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_say(0x46,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E250(void);

ORIG(0x0605E250) int f_0605E250(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_level_to(0x44,0x70,0x9c1,0x98b);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E2C0(void);

ORIG(0x0605E2C0) int f_0605E2C0(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_set_class(0x45,0xc,0x994,0x98b);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

