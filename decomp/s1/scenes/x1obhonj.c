/* X1OBHONJ.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E8EC ((s32 (*)())FN(0x0605E8EC))
#define f_0605F914 ((s32 (*)())FN(0x0605F914))
int f_0605E088(void);
int f_0605E0F0(void);
int f_0605E19C(void);
undefined4 f_0605E200(void);
int f_0605E260(void);
int f_0605E2C4(void);
int f_0605E328(void);
int f_0605E38C(void);
int f_0605E3F0(void);
int f_0605E454(void);
int f_0605E4B8(void);
int f_0605E51C(void);
int f_0605E580(void);
int f_0605E5E4(void);
int f_0605E648(void);
int f_0605E6AC(void);
int f_0605E718(void);
int f_0605E77C(void);
int f_0605E7E0(void);
undefined4 f_0605E844(void);
int f_0605EA34(int param_1,int param_2);

ORIG(0x0605E088) int f_0605E088(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x9a4;
  x022_actor_turn_toward(0x3e,0);
  s1st_sound_cmd(0x243);
  x022_say(0x3e,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0F0) int f_0605E0F0(void)
{
  int iVar1;
  undefined1 uVar2;
  dword dVar3;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  uVar2 = iVar1 == 0;
  if (!(bool)uVar2) {
    uVar2 = 0x3d;
  }
  x022_actor_turn_toward((int)uVar2,0);
  iVar1 = x002_flag_test(0x396);
  uVar2 = 0x3d;
  if (iVar1 == 0) {
    dVar3 = 0x9c0;
    uVar2 = iVar1 == 0;
  }
  else {
    dVar3 = 0x9ae;
  }
  iVar1 = f_0605EA34(uVar2,dVar3);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x396);
    uVar2 = 0x3d;
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x984;
      uVar2 = iVar1 == 0;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x993;
    }
    x022_say((int)uVar2,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E19C) int f_0605E19C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x984;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x993;
  }
  x022_actor_turn_toward(0x3d,0);
  x022_say(0x3d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E200) undefined4 f_0605E200(void)
{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    pcVar3 = (code *)FN(0x0605E0F0);
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x994;
    x022_actor_turn_toward(1,0);
    x022_say(1,0x80);
    pcVar3 = (code *)0x602a33c;
  }
  uVar2 = (*pcVar3)();
  return uVar2;
}

ORIG(0x0605E260) int f_0605E260(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x985;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x995;
  }
  x022_actor_turn_toward(2,0);
  x022_say(2,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2C4) int f_0605E2C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x986;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x996;
  }
  x022_actor_turn_toward(3,0);
  x022_say(3,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E328) int f_0605E328(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x987;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x997;
  }
  x022_actor_turn_toward(4,0);
  x022_say(4,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E38C) int f_0605E38C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x988;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x998;
  }
  x022_actor_turn_toward(5,0);
  x022_say(5,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3F0) int f_0605E3F0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x989;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x999;
  }
  x022_actor_turn_toward(6,0);
  x022_say(6,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E454) int f_0605E454(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98a;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99a;
  }
  x022_actor_turn_toward(8,0);
  x022_say(8,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E4B8) int f_0605E4B8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98b;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99b;
  }
  x022_actor_turn_toward(9,0);
  x022_say(9,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E51C) int f_0605E51C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99c;
  }
  x022_actor_turn_toward(10,0);
  x022_say(10,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E580) int f_0605E580(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99d;
  }
  x022_actor_turn_toward(0xb,0);
  x022_say(0xb,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E5E4) int f_0605E5E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99e;
  }
  x022_actor_turn_toward(0xc,0);
  x022_say(0xc,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E648) int f_0605E648(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99f;
  }
  x022_actor_turn_toward(0xd,0);
  x022_say(0xd,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E6AC) int f_0605E6AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0xe,0);
  f_0605F914(0xffffffff);
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
  }
  x022_say(0xe,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E718) int f_0605E718(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x991;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a1;
  }
  x022_actor_turn_toward(0xf,0);
  x022_say(0xf,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E77C) int f_0605E77C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a2;
  }
  x022_actor_turn_toward(0x10,0);
  x022_say(0x10,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E7E0) int f_0605E7E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x993;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a3;
  }
  x022_actor_turn_toward(0x11,0);
  x022_say(0x11,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E844) undefined4 f_0605E844(void)
{
  int iVar1;
  uint uVar2;
  
  f_0605E8EC(0x605fb78);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  }
  uVar2 = x002_force_nibble_get(0x38);
  if ((uVar2 & 7) != 0) {
    x022_actor_set_anim(0xe,2);
    x022_actor_run_script(0xe,0x605fa98);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EA34) int f_0605EA34(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  (*(code *)0x2431260)(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(0x605ea2c,10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x9a7);
      break;
    case 2:
      (*(code *)0x27191d4)(param_2 + 6,0x9a7);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = (*(code *)0x2431270)(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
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

