/* X1LEMO1J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())0x06011F7C)
#define f_0605ED8C ((s32 (*)())0x0605ED8C)
undefined4 f_0605E06C(int param_1);
undefined4 f_0605E10C(int param_1);
undefined4 f_0605E130(int param_1);
void f_0605E180(void);
void f_0605E260(void);
void f_0605E2E8(void);
undefined4 f_0605EB10(void);
int f_0605EF34(int param_1,int param_2);
void f_06060A10(int param_1,int param_2);

ORIG(0x0605E06C) undefined4 f_0605E06C(int param_1)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  if (-1 < *(int *)(param_1 + 0x10)) {
    uVar1 = s1st_rand16();
    *(uint *)(param_1 + 0x2c) =
         (-10 - (((int)uVar1 >> 4) +
                (((int)uVar1 >> 4) / 10 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0))
                * -10)) * 0x10000;
    iVar2 = s1st_rand_n(0x120);
    iVar3 = s1st_rand_n(0xa0);
    x005_obj_move_to(param_1,(iVar2 + 0x30) * 0x10000,*(int *)(param_1 + 0x10),
                     (0xd0 - iVar3) * 0x10000);
    s1st_sound_cmd(0x247);
  }
  *(short *)(param_1 + 4) = *(short *)(param_1 + 4) + 2;
  return 1;
}

ORIG(0x0605E10C) undefined4 f_0605E10C(int param_1)
{
  x005_obj_move_to(param_1,(int)*(short *)(param_1 + 0x68) << 0x10,*(int *)(param_1 + 0x10),
                   (int)*(short *)(param_1 + 0x6a) << 0x10);
  return 0;
}

ORIG(0x0605E130) undefined4 f_0605E130(int param_1)
{
  short sVar1;
  word wVar2;
  
  *(int *)(param_1 + 0xc) = (int)*(short *)(param_1 + 0x68) << 0x10;
  *(int *)(param_1 + 0x14) = (int)*(short *)(param_1 + 0x6a) << 0x10;
  *(byte *)(param_1 + 0x62) = *(byte *)(param_1 + 0x62) & 0xfe;
  sVar1 = *(short *)(param_1 + 8);
  wVar2 = 0x8000 - sVar1;
  if (wVar2 != 0) {
    if ((short)0x1000 < (short)wVar2) {
      wVar2 = 0x1000;
    }
    if ((short)wVar2 < (short)0xf000) {
      wVar2 = 0xf000;
    }
    *(short *)(param_1 + 8) = wVar2 + sVar1;
    return 1;
  }
  return 0;
}

ORIG(0x0605E180) void f_0605E180(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9db;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    s1st_file_load(0x300,0x200000);
    s1st_file_load(0x1da,0x6078000);
    s1st_load_wait();
    x033_new_game();
    x002_scene_load_files(0x5d);
    s1st_load_wait();
  }
  else {
    s1st_load_flush();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E260) void f_0605E260(void)
{
  int a1;
  
  a1 = 7;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    a1 = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    a1 = 0x14;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actors_face_each_other(0x3e,a1);
  s1st_sound_cmd(0x243);
  x022_say(0x3e,0x80);
  x022_wait(5);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2E8) void f_0605E2E8(void)
{
  int a1;
  
  a1 = 7;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    a1 = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    a1 = 0x14;
  }
  x002_cutscene_begin();
  x022_actors_face_each_other(0xe,a1);
  s1st_sound_cmd(0x24d);
  (*(volatile u32 *)0x06023B04) = 0x977;
  x022_say(0xe,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB10) undefined4 f_0605EB10(void)
{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int a0;
  dword a0_00;
  
  (*(volatile u32 *)0x060629C0) = 0;
  x002_cutscene_begin();
  x002_flag_set(0x201);
  iVar2 = x002_flag_test(0x3ed);
  if (iVar2 == 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
      x002_flag_set(0x280);
      x002_flag_set(0x281);
      uVar3 = x002_force_nibble_get(0x38);
      if ((uVar3 & 7) != 0) {
        x002_flag_clear(0x280);
        uVar3 = x002_force_nibble_get(0x98);
        if ((uVar3 & 7) != 0) {
          x002_flag_clear(0x281);
        }
      }
      x022_load_char_sprites(0x6062ea4,0x268000);
      s1st_file_load_wait(0x48f,0x240000);
      x005_sprite_register_sheet(0x240000);
      x022_actors_add(0x60628b4);
      iVar2 = x002_flag_test(0xcaf);
      if (iVar2 == 0) {
        x022_actor_set_pos(0x3f,0x10000000,0x10000000);
        x022_actor_set_pos(0x40,0x10000000,0x10000000);
        x022_actor_set_pos(0x41,0x10000000,0x10000000);
        x022_actor_set_pos(0x42,0x10000000,0x10000000);
        x022_actor_set_pos(0x43,0x10000000,0x10000000);
        x022_actor_set_pos(0x44,0x10000000,0x10000000);
        x022_actor_set_pos(0x45,0x10000000,0x10000000);
        x022_actor_set_pos(0x46,0x10000000,0x10000000);
      }
    }
    else {
      f_0605ED8C(0x6062530,1);
      a0 = 1;
LAB_0605ec0e:
      x022_actor_set_pos(a0,0x10000000,0x10000000);
    }
  }
  else {
    iVar2 = x002_flag_test(0x45e);
    a0 = 0x3e;
    if (iVar2 == 1) goto LAB_0605ec0e;
  }
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (bVar1 == 2) {
    a0_00 = 0x6062b8c;
    (*(volatile u32 *)0x06062470) = 0x14;
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) goto LAB_0605ecc2;
    a0_00 = 0x6062a00;
    (*(volatile u32 *)0x06062470) = 0;
  }
  else {
    if (bVar1 != 3) goto LAB_0605ecc2;
    (*(volatile u32 *)0x06062470) = 7;
    a0_00 = 0x6062d24;
  }
  x022_set_talk(a0_00);
LAB_0605ecc2:
  (*(volatile u32 *)0x060629BC) = 0x9c8;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EF34) int f_0605EF34(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  s1st_file_load_wait(0x1db,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9bf);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = x002_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x12,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

ORIG(0x06060A10) void f_06060A10(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9fe;
  x022_say(param_1,0x80);
  return;
}

