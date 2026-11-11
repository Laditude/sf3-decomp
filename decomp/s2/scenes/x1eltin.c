/* X1ELTIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EF04 ((s32 (*)())FN(0x0605EF04))
#define f_0605FF38 ((s32 (*)())FN(0x0605FF38))
#define f_0605FFD0 ((s32 (*)())FN(0x0605FFD0))
#define f_06060048 ((s32 (*)())FN(0x06060048))
#define f_0606035C ((s32 (*)())FN(0x0606035C))
void f_0605E06C(void);
void f_0605E0FC(void);
void f_0605E1E0(void);
void f_0605E2CC(void);
void f_0605E3E4(void);
void f_0605E478(void);
void f_0605E594(void);
void f_0605E610(void);
void f_0605E690(void);
void f_0605E760(void);
int f_0605E7DC(void);
int f_0605E858(void);
void f_0605EA98(void);
void f_0605EBA0(void);
void f_0605EC24(void);
undefined4 f_0605ECA8(void);
void f_0605ED0C(void);
void f_0605EDA4(void);
void f_06061314(int param_1,dword param_2);
void f_060613CC(uint param_1,short param_2,short param_3);
void f_060615B8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_060616B8(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  word wVar1;
  int iVar2;
  code *pcVar3;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar2 = x002_flagbyte_get(0x8b0);
  if (iVar2 == 0) {
    x022_actor_turn_toward(0x3d,0x14);
    (*(volatile u32 *)0x06023B04) = 0x976;
    x022_say(0x3d,0x80);
    wVar1 = 0xc000;
    pcVar3 = (code *)0x6070210;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x977;
    wVar1 = 0x80;
    pcVar3 = (code *)0x60700e4;
  }
  (*pcVar3)(0x3d,(int)(short)wVar1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0FC) void f_0605E0FC(void)
{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x88c);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x88d), iVar1 == 1)) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
  }
  else {
    iVar1 = x002_flag_test(0x88c);
    if (iVar1 == 1) {
      x022_actor_turn_toward(0x3e,0x14);
      (*(volatile u32 *)0x06023B04) = 0x97b;
      x022_say(0x3e,0x80);
      uVar3 = 0xffff8000;
      pcVar2 = (code *)0x6070210;
      goto LAB_0605e194;
    }
    iVar1 = x002_flag_test(0x88d);
    if (iVar1 == 1) {
      x022_actor_turn_toward(0x3e,0x14);
      (*(volatile u32 *)0x06023B04) = 0x97d;
      x022_say(0x3e,0x80);
      uVar3 = 0xffff8000;
      pcVar2 = (code *)0x6070210;
      goto LAB_0605e194;
    }
    x022_actor_turn_toward(0x3e,0x14);
    (*(volatile u32 *)0x06023B04) = 0x978;
  }
  uVar3 = 0x80;
  pcVar2 = (code *)0x60700e4;
LAB_0605e194:
  (*pcVar2)(0x3e,uVar3);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E0) void f_0605E1E0(void)
{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x88a);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x88b), iVar1 == 1)) {
    x022_actor_turn_toward(0x3f,0x14);
    (*(volatile u32 *)0x06023B04) = 0x989;
    x022_say(0x3f,0x80);
    uVar3 = 0x3000;
    pcVar2 = (code *)0x6070210;
  }
  else {
    iVar1 = x002_flag_test(0x88a);
    if (iVar1 == 1) {
      x022_actor_turn_toward(0x3f,0x14);
      (*(volatile u32 *)0x06023B04) = 0x983;
      x022_say(0x3f,0x80);
      uVar3 = 0x3000;
      pcVar2 = (code *)0x6070210;
    }
    else {
      iVar1 = x002_flag_test(0x88b);
      if (iVar1 == 1) {
        x022_actor_turn_toward(0x3f,0x14);
        (*(volatile u32 *)0x06023B04) = 0x988;
      }
      else {
        x022_actor_turn_toward(0x3f,0x14);
        (*(volatile u32 *)0x06023B04) = 0x981;
      }
      uVar3 = 0x80;
      pcVar2 = (code *)0x60700e4;
    }
  }
  (*pcVar2)(0x3f,uVar3);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2CC) void f_0605E2CC(void)
{
  word wVar1;
  int iVar2;
  code *pcVar3;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar2 = x002_flag_test(0x88a);
  if ((((iVar2 == 0) && (iVar2 = x002_flag_test(0x88c), iVar2 == 0)) &&
      (iVar2 = x002_flag_test(0x88d), iVar2 == 0)) &&
     ((iVar2 = x002_flag_test(0x88e), iVar2 == 0 && (iVar2 = x002_flagbyte_get(0x8b0), iVar2 == 0)))
     ) {
    x022_actor_turn_toward(0x42,0x14);
    (*(volatile u32 *)0x06023B04) = 0x98e;
    wVar1 = 0x80;
    pcVar3 = (code *)0x60700e4;
  }
  else {
    iVar2 = x002_flag_test(0x88a);
    if ((((iVar2 == 1) &&
         ((iVar2 = x002_flag_test(0x88c), iVar2 == 1 && (iVar2 = x002_flag_test(0x88d), iVar2 == 1))
         )) && (iVar2 = x002_flag_test(0x88e), iVar2 == 1)) &&
       (iVar2 = x002_flagbyte_get(0x8b0), iVar2 != 0)) {
      x022_actor_turn_toward(0x42,0x14);
      (*(volatile u32 *)0x06023B04) = 0x990;
    }
    else {
      x022_actor_turn_toward(0x42,0x14);
      (*(volatile u32 *)0x06023B04) = 0x98f;
    }
    x022_say(0x42,0x80);
    wVar1 = 0x4000;
    pcVar3 = (code *)0x6070210;
  }
  (*pcVar3)(0x42,wVar1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3E4) void f_0605E3E4(void)
{
  word wVar1;
  int iVar2;
  code *pcVar3;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar2 = x002_flag_test(0x88e);
  if (iVar2 == 0) {
    x022_actor_turn_toward(0x43,0x14);
    (*(volatile u32 *)0x06023B04) = 0x991;
    wVar1 = 0x80;
    pcVar3 = (code *)0x60700e4;
  }
  else {
    x022_actor_turn_toward(0x43,0x14);
    (*(volatile u32 *)0x06023B04) = 0x992;
    x022_say(0x43,0x80);
    wVar1 = 0xc000;
    pcVar3 = (code *)0x6070210;
  }
  (*pcVar3)(0x43,(int)(short)wVar1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E478) void f_0605E478(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,0x14);
  iVar1 = x002_flag_test(0x88f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
    x022_say(0x48,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 == 0) {
      x022_say(0x48,0x80);
      iVar1 = x022_give_item_force(0xf1,0);
      x002_flag_set(0x88f);
      if (iVar1 == -1) {
        (*(volatile u32 *)0x06023B04) = 0x995;
        x022_say(-1,0x80);
        s1st_sound_cmd(0x108);
        x022_say(0x48,0x80);
        x002_depot_add(0xf1);
      }
      (*(volatile u32 *)0x06023B04) = 0x973;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x974;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x48,0x80);
  x022_actor_turn_to(0x48,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E594) void f_0605E594(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x88d);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x97e;
  }
  else {
    x022_actor_turn_toward(0x49,0x14);
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  x022_say(0x49,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E610) void f_0605E610(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x88c);
  if (iVar1 == 1) {
    x022_actor_turn_toward(0x4a,0x14);
    (*(volatile u32 *)0x06023B04) = 0x97c;
  }
  else {
    x022_actor_turn_toward(0x4a,0x14);
    (*(volatile u32 *)0x06023B04) = 0x97a;
  }
  x022_say(0x4a,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E690) void f_0605E690(void)
{
  word wVar1;
  int iVar2;
  code *pcVar3;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar2 = x002_flag_test(0x88b);
  if (iVar2 == 1) {
    x022_actor_turn_toward(0x4b,0x14);
    iVar2 = x002_flag_test(0x8a1);
    if (iVar2 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x985;
      x022_say(0x4b,0x80);
      iVar2 = x022_give_item_force(0x5d,0);
      if (iVar2 == -1) {
        return;
      }
      x002_flag_set(0x8a1);
    }
    (*(volatile u32 *)0x06023B04) = 0x987;
    wVar1 = 0x80;
    pcVar3 = (code *)0x60700e4;
  }
  else {
    x022_actor_turn_toward(0x4b,0x14);
    (*(volatile u32 *)0x06023B04) = 0x980;
    x022_say(0x4b,0x80);
    wVar1 = 0x8000;
    pcVar3 = (code *)0x6070210;
  }
  (*pcVar3)(0x4b,(int)(short)wVar1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E760) void f_0605E760(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4c,0x14);
  iVar1 = x002_flag_test(0x88a);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x984;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  x022_say(0x4c,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7DC) int f_0605E7DC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x45,8, 0x9a0, 0x997);
  x022_actor_turn_to(0x45,-0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E858) int f_0605E858(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x44,0x6c, 0x9cd, 0x997);
  x022_actor_turn_to(0x44,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EA98) void f_0605EA98(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFD0(0x157,0x6062a44);
    f_06060048(0x157);
    iVar1 = f_0605FF38(0x157);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605EBA0) void f_0605EBA0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFD0(0x158,0x6062a44);
    f_06060048(0x158);
    iVar1 = f_0605FF38(0x158);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605EC24) void f_0605EC24(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFD0(0x155,0x6062a44);
    f_06060048(0x155);
    iVar1 = f_0605FF38(0x155);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x201);
  }
  return;
}

ORIG(0x0605ECA8) undefined4 f_0605ECA8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3b8);
  if (iVar1 == 1) {
    x022_cutscene_start(0x6061904);
    x022_set_talk(0x6061c64);
    f_0605ED0C();
  }
  f_0605EDA4();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605ED0C) void f_0605ED0C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x88c);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x88d), iVar1 == 0)) {
    x022_actor_run_script(0x3e,0x6061f24);
    x022_actor_run_script(0x49,0x6061f34);
    x022_actor_run_script(0x4a,0x6061f24);
  }
  else {
    iVar1 = x002_flag_test(0x88c);
    if (iVar1 == 1) {
      x022_actor_run_script(0x3e,0x6061f24);
      x022_actor_run_script(0x4a,0x6061f24);
    }
    else {
      iVar1 = x002_flag_test(0x88d);
      if (iVar1 == 1) {
        x022_actor_run_script(0x3e,0x6061f24);
        x022_actor_run_script(0x49,0x6061f24);
      }
      else {
        x022_actor_run_script(0x3e,0x6061f24);
      }
    }
  }
  return;
}

ORIG(0x0605EDA4) void f_0605EDA4(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    iVar1 = x022_actor_get(0x40);
    *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  }
  else {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x3b8);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x3b8);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x3b8);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x3b8);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
      x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    }
  }
  iVar1 = x002_flag_test(0x3b8);
  if (iVar1 == 1) {
    f_0605EF04();
  }
  return;
}

ORIG(0x06061314) void f_06061314(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9fd;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

ORIG(0x060613CC) void f_060613CC(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9fc,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9fb,0xa0,0x90,1);
  }
  return;
}

ORIG(0x060615B8) void f_060615B8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9fd;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06061F1C) = 0;
  s1st_task_add(FN(0x060603D8),0x100);
  (*(volatile u32 *)0x06062D48) = param_2;
  (*(volatile u32 *)0x06062D4C) = param_3;
  (*(volatile u32 *)0x06062D50) = param_4;
  f_0606035C(0x6062d48);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06062D4C) = param_4;
  (*(volatile u32 *)0x06062D50) = param_3;
  f_0606035C(0x6062d48);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x060603D8));
  return;
}

ORIG(0x060616B8) int f_060616B8(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6062d5c) + 0x9fb;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605EF04
void f_0605EF04(void);

ORIG(0x0605EF04) void f_0605EF04(void)
{
  int iVar2;

  ((s32 (*)())s1st_debug_print_hex)((int)*(short *)((*(volatile u32 *)0x0602A054) + 0x12),0,0x12);
  switch (*(short *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    iVar2 = x022_actor_get(0x40);
    *(char *)(iVar2 + 0x61) |= 4;
    break;
  case 4:
    if (x002_flagbyte_get(0x8b0) != 0) {
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
    }
    break;
  case 5:
    if (x002_flag_test(0x88c) == 1) {
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
    }
    if (x002_flag_test(0x88d) == 1) {
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    }
    break;
  case 6:
    if (x002_flag_test(0x88a) == 1) {
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    }
    if (x002_flag_test(0x88b) == 1) {
      x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    }
    break;
  }
}

