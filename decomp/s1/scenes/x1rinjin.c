/* X1RINJIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605ED60 ((s32 (*)())0x0605ED60)
int f_0605E080(void);
int f_0605E13C(void);
undefined4 f_0605E190(void);
int f_0605EBE8(int param_1,int param_2,int *param_3,int param_4);
int f_0605EC74(int param_1,dword param_2,int param_3,undefined4 param_4,undefined4 param_5);
int f_0605EEA8(int param_1,int param_2);

ORIG(0x0605E080) int f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(1,0);
  iVar1 = f_0605EEA8(1,0x9b9);
  if (iVar1 == 0) {
    x002_flag_test(0x394);
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06060590);
    x022_say(1,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E13C) int f_0605E13C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3e,0);
  s1st_sound_cmd(0x243);
  (*(volatile u32 *)0x06023B04) = 0x99f;
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E190) undefined4 f_0605E190(void)
{
  int iVar1;
  uint uVar2;
  code *pcVar3;
  
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x52a);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x52b), iVar1 != 0)) {
    x002_cutscene_begin();
    f_0605ED60(0x6060398);
    (*(volatile u32 *)0x06023AA4) = 0x6060398;
    iVar1 = x002_flag_test(0x394);
    if (iVar1 == 0) {
      x022_set_talk(0x60605a4);
      (*(volatile u32 *)0x06060590) = 0x966;
      uVar2 = x002_force_nibble_get(0x38);
      if ((uVar2 & 7) != 0) {
        x022_actor_run_script(0xe,0x60602b8);
      }
    }
    else {
      x022_set_talk(0x606067c);
      (*(volatile u32 *)0x06060590) = 0x990;
    }
    pcVar3 = (code *)0x602a33c;
  }
  else {
    pcVar3 = (code *)0x605e274;
  }
  (*pcVar3)();
  return 0;
}

ORIG(0x0605EBE8) int f_0605EBE8(int param_1,int param_2,int *param_3,int param_4)
{
  u32 pipe_frame[41];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int a0;
  
  iVar1 = x002_give_item(param_2,param_1);
  if (iVar1 < 0) {
    if (param_3 == (int *)0x0) {
      param_4 = (*(code *)0x2431270)(0,((int *)((u8 *)pipe_frame + 0x0)));
      param_3 = ((int *)((u8 *)pipe_frame + 0x0));
    }
    iVar1 = 0;
    param_2 = -1;
    if (0 < param_4) {
      do {
        a0 = *param_3;
        param_3 = param_3 + 1;
        iVar2 = x002_force_nibble_get(a0 << 2);
        if ((iVar2 != 0) && (iVar2 = x002_give_item(a0,param_1), -1 < iVar2)) {
          return a0;
        }
        iVar1 = iVar1 + 1;
        param_2 = -1;
      } while (iVar1 < param_4);
    }
  }
  return param_2;
}

ORIG(0x0605EC74) int f_0605EC74(int param_1,dword param_2,int param_3,undefined4 param_4,undefined4 param_5)
{
  int a0;
  
  a0 = f_0605EBE8(param_1,param_3,param_4,param_5);
  if (a0 < 0) {
    return -1;
  }
  if (param_2 == 0) {
    x003_msg_arg_set(param_3,1);
    x003_msg_arg_set(param_1,2);
    param_2 = 0x9cb;
  }
  else if (param_2 == 0xffffffff) goto LAB_0605ecc6;
  x003_msg_window(param_2,0xa0,0x78,1);
LAB_0605ecc6:
  s1st_sound_cmd(0x108);
  s1st_jingle_wait();
  x003_windows_close_all();
  if (a0 != param_3) {
    x003_msg_arg_set(param_1,2);
    x003_msg_arg_set(param_3,1);
    x003_msg_arg_set(a0,1);
    x003_msg_window(0x98f,0xa0,0x78,1);
  }
  return param_3;
}

ORIG(0x0605EEA8) int f_0605EEA8(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  (*(code *)0x2431260)(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(0x605eea0,10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x9a0);
      break;
    case 2:
      (*(code *)0x27191d4)(param_2 + 6,0x9a0);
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

