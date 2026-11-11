/* X1STAIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define f_0605F178 ((s32 (*)())FN(0x0605F178))
#define f_06060BF0 ((s32 (*)())FN(0x06060BF0))
#define f_06060C4C ((s32 (*)())FN(0x06060C4C))
#define f_06060C88 ((s32 (*)())FN(0x06060C88))
#define f_06060D00 ((s32 (*)())FN(0x06060D00))
#define f_06060D38 ((s32 (*)())FN(0x06060D38))
#define f_06060D80 ((s32 (*)())FN(0x06060D80))
#define f_06060DB8 ((s32 (*)())FN(0x06060DB8))
#define f_06061014 ((s32 (*)())FN(0x06061014))
#define f_0606214C ((s32 (*)())FN(0x0606214C))
void f_0605E06C(void);
int f_0605E0C8(void);
int f_0605E144(void);
undefined4 f_0605E1C0(void);
undefined4 f_0605E1D8(void);
undefined4 f_0605E1F0(void);
undefined4 f_0605E208(void);
undefined4 f_0605E220(void);
undefined4 f_0605E238(void);
void f_0605E344(void);
void f_0605E3CC(void);
void f_0605E494(void);
void f_0605E510(void);
void f_0605E594(void);
void f_0605E618(void);
void f_0605E69C(void);
void f_0605E720(void);
void f_0605E7A4(void);
void f_0605E828(void);
void f_0605E8AC(void);
void f_0605E930(void);
void f_0605E9B4(void);
void f_0605EABC(void);
void f_0605EBC4(void);
void f_0605ECCC(void);
void f_0605EDD4(void);
void f_0605EEDC(void);
void f_0605F008(void);
void f_0605F1B8(void);
undefined4 f_0605F228(void);
void f_0605F29C(undefined1 param_1);
void f_0605F464(undefined1 param_1);
void f_0605F604(char param_1);
int f_0605F634(void);
void f_0605F864(void);
void f_0605F8E0(void);
void f_0605F97C(void);
void f_0605FA20(void);
void f_0605FAC4(void);
void f_0605FB68(void);
void f_0605FC0C(void);
void f_0605FCA8(void);
void f_0605FD4C(void);
void f_0605FDE8(void);
void f_06061FCC(int param_1,dword param_2);
void f_06062084(uint param_1,short param_2,short param_3);
void f_06062270(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_06062370(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4c,0x14);
  (*(volatile u32 *)0x06023B04) = 0x97b;
  x022_say(0x4c,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0C8) int f_0605E0C8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x3e,6, 0x991, 0x988);
  x022_actor_turn_to(0x3e,-0x8000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E144) int f_0605E144(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x3d,0x6a, 0x9be, 0x988);
  x022_actor_turn_to(0x3d,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1C0) undefined4 f_0605E1C0(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062370(0x980);
  return uVar1;
}

ORIG(0x0605E1D8) undefined4 f_0605E1D8(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062370(0x981);
  return uVar1;
}

ORIG(0x0605E1F0) undefined4 f_0605E1F0(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062370(0x982);
  return uVar1;
}

ORIG(0x0605E208) undefined4 f_0605E208(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062370(0x983);
  return uVar1;
}

ORIG(0x0605E220) undefined4 f_0605E220(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062370(0x984);
  return uVar1;
}

ORIG(0x0605E238) undefined4 f_0605E238(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062370(0x985);
  return uVar1;
}

ORIG(0x0605E344) void f_0605E344(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0606214C(3,0xfa,0xb92);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3CC) void f_0605E3CC(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0606214C(5,0xfa,0xb93);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E494) void f_0605E494(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x4e,0x6063980);
    f_06060D00(0x4e);
    iVar1 = f_06060BF0(0x4e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E510) void f_0605E510(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x20c,0x60639e0);
    f_06060D00(0x20c);
    iVar1 = f_06060BF0(0x20c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E594) void f_0605E594(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x11f,0x60639e0);
    f_06060D00(0x11f);
    iVar1 = f_06060BF0(0x11f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E618) void f_0605E618(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x120,0x60639e0);
    f_06060D00(0x120);
    iVar1 = f_06060BF0(0x120);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E69C) void f_0605E69C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x148,0x6063980);
    f_06060D00(0x148);
    iVar1 = f_06060BF0(0x148);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x205);
  }
  return;
}

ORIG(0x0605E720) void f_0605E720(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x1f8,0x60639e0);
    f_06060D00(0x1f8);
    iVar1 = f_06060BF0(0x1f8);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x206);
  }
  return;
}

ORIG(0x0605E7A4) void f_0605E7A4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x1f9,0x6063980);
    f_06060D00(0x1f9);
    iVar1 = f_06060BF0(0x1f9);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x207);
  }
  return;
}

ORIG(0x0605E828) void f_0605E828(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x1b9,0x6063980);
    f_06060D00(0x1b9);
    iVar1 = f_06060BF0(0x1b9);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x208);
  }
  return;
}

ORIG(0x0605E8AC) void f_0605E8AC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x1ba,0x6063980);
    f_06060D00(0x1ba);
    iVar1 = f_06060BF0(0x1ba);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x209);
  }
  return;
}

ORIG(0x0605E930) void f_0605E930(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20a);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060C88(0x1bb,0x6063980);
    f_06060D00(0x1bb);
    iVar1 = f_06060BF0(0x1bb);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x20a);
  }
  return;
}

ORIG(0x0605E9B4) void f_0605E9B4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F5AC));
  f_0605F604(0xc);
  x022_actor_set_pos(0x14,0x6900000,0x7c00000);
  x022_actor_turn_to(0x14,0x4000);
  f_0605F1B8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EABC) void f_0605EABC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F5AC));
  f_0605F604(9);
  x022_actor_set_pos(0x14,0x5f00000,0x5c00000);
  x022_actor_turn_to(0x14,-0x4000);
  f_0605F1B8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EBC4) void f_0605EBC4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F5AC));
  f_0605F604(6);
  x022_actor_set_pos(0x14,0x3900000,0x5d00000);
  x022_actor_turn_to(0x14,0x4000);
  f_0605F1B8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECCC) void f_0605ECCC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F5AC));
  f_0605F604(5);
  x022_actor_set_pos(0x14,0x3100000,0x7d00000);
  x022_actor_turn_to(0x14,-0x4000);
  f_0605F1B8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EDD4) void f_0605EDD4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F5AC));
  f_0605F604(8);
  x022_actor_set_pos(0x14,0x2b00000,0x3d00000);
  x022_actor_turn_to(0x14,0x4000);
  f_0605F1B8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EEDC) void f_0605EEDC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F5AC));
  f_0605F604(6);
  x022_actor_set_pos(0x14,0x2300000,0x5d00000);
  x022_actor_turn_to(0x14,-0x4000);
  f_0605F1B8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x1c) = 0x10000;
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x20) = 0x10000;
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x24) = 0x10000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605F008) void f_0605F008(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023AF4) = 0xf;
  x022_actor_run_script(0x14,0x6062408);
  x022_wait(0x14);
  s1st_sound_cmd(0x20c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F5AC));
  f_0605F604(6);
  x022_actor_set_pos(0x14,0x2300000,0x4900000);
  x022_actor_turn_to(0x14,0);
  f_0605F1B8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x1c) = 0x10000;
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x20) = 0x10000;
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x24) = 0x10000;
  iVar2 = x022_actor_get(0x14);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x10) = 0xff9c0000;
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x40) = 0xff9c0000;
  iVar2 = x022_actor_get(0x14);
  *(undefined1 *)(iVar2 + 0x5d) = 3;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605F1B8) void f_0605F1B8(void)
{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  do {
    iVar4 = iVar3 * 4;
    puVar2 = (undefined4 *)(iVar4 + 0x60627e8);
    iVar1 = f_06060BF0(*puVar2);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(iVar3 * 2 + 0x6064770);
    iVar1 = f_06060BF0(*puVar2);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar3 = iVar3 + 1;
    x002_flag_clear(*(int *)(iVar4 + 0x6062810));
  } while (iVar3 < 10);
  return;
}

ORIG(0x0605F228) undefined4 f_0605F228(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F178();
  f_0605F604((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
  s1st_task_add(FN(0x0605F634),0x100);
  iVar1 = f_06060BF0(0x25e);
  *(dword *)(iVar1 + 0x18) = 0x150000;
  iVar1 = f_06060BF0(0x25f);
  *(dword *)(iVar1 + 0x18) = 0x150000;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F29C) void f_0605F29C(undefined1 param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  
  iVar2 = 0;
  puVar4 = (undefined1 *)0x60646c0;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 1:
    (*(volatile u8 *)0x060646C4) = 1;
    uVar7 = 1;
    break;
  case 2:
    (*(volatile u8 *)0x060646C8) = 1;
    uVar7 = 2;
    break;
  case 3:
  case 4:
    (*(volatile u8 *)0x060646CC) = 1;
    uVar7 = 3;
    break;
  case 5:
    (*(volatile u8 *)0x060646C1) = 1;
    uVar7 = 5;
    break;
  case 6:
  case 7:
    (*(volatile u8 *)0x060646C5) = 1;
    uVar7 = 6;
    break;
  case 8:
    (*(volatile u8 *)0x060646C9) = 1;
    uVar7 = 8;
    break;
  case 9:
  case 10:
    (*(volatile u8 *)0x060646C6) = 1;
    (*(volatile u8 *)0x060646C7) = 1;
    uVar7 = 9;
    break;
  case 0xb:
    (*(volatile u8 *)0x060646C0) = 1;
    uVar7 = 0xb;
    break;
  case 0xc:
    (*(volatile u8 *)0x060646C2) = 1;
    (*(volatile u8 *)0x060646C3) = 1;
    uVar7 = 0xc;
    break;
  default:
    goto switchD_0605f2c8_default;
  }
  f_0605F464(uVar7);
switchD_0605f2c8_default:
  (*(volatile s16 *)0x060646BC) = 4;
  (*(volatile s16 *)0x060646B8) = 4;
  (*(volatile s16 *)0x060646BE) = -1;
  (*(volatile s16 *)0x060646BA) = -1;
  iVar2 = 0;
  do {
    iVar8 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar8;
      pcVar6 = (char *)(iVar3 + 0x60646c0);
      if (*pcVar6 == '\0') {
        cVar5 = -0xc;
      }
      else {
        if (iVar8 < (*(volatile s16 *)0x060646B8)) {
          (*(volatile s16 *)0x060646B8) = (short)iVar8;
        }
        if ((short)(*(volatile s16 *)0x060646BA) < iVar8) {
          (*(volatile s16 *)0x060646BA) = (short)iVar8;
        }
        if (iVar2 < (*(volatile s16 *)0x060646BC)) {
          (*(volatile s16 *)0x060646BC) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x060646BE) < iVar2) {
          (*(volatile s16 *)0x060646BE) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar8 = iVar8 + 1;
      *pcVar6 = cVar5;
    } while (iVar8 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x060646B8) == 4) {
    (*(volatile s16 *)0x060646BC) = 0;
    (*(volatile s16 *)0x060646B8) = 0;
    (*(volatile s16 *)0x060646BE) = 0x800;
    (*(volatile s16 *)0x060646BA) = 0x800;
  }
  else {
    (*(volatile s16 *)0x060646B8) = (*(volatile s16 *)0x060646B8) * 0x200;
    (*(volatile s16 *)0x060646BA) = ((*(volatile s16 *)0x060646BA) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x060646BE);
    (*(volatile s16 *)0x060646BE) = (4 - (*(volatile s16 *)0x060646BC)) * 0x200;
    (*(volatile s16 *)0x060646BC) = sVar1 * 0x200;
    s1st_0CE84(0x60646c0);
  }
  return;
}

ORIG(0x0605F464) void f_0605F464(undefined1 param_1)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  x002_cutscene_begin();
  iVar3 = 0;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x6062c34));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x14);
  switch(param_1) {
  case 1:
    piVar2 = (int *)0x6062c34;
    goto LAB_0605f4cc;
  case 2:
    piVar2 = (int *)0x6062c38;
LAB_0605f4cc:
    iVar3 = x022_actor_get(*piVar2);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  case 3:
  case 4:
    iVar3 = 2;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x6062c34));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < 8);
    break;
  case 5:
    iVar3 = x022_actor_get((*(volatile u32 *)0x06062C54));
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = (*(volatile u32 *)0x06062C58);
    goto LAB_0605f54a;
  case 6:
  case 7:
    iVar3 = x022_actor_get((*(volatile u32 *)0x06062C5C));
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = (*(volatile u32 *)0x06062C60);
    goto LAB_0605f54a;
  case 8:
    iVar3 = x022_actor_get((*(volatile u32 *)0x06062C64));
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = x022_actor_get((*(volatile u32 *)0x06062C68));
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = (*(volatile u32 *)0x06062C6C);
LAB_0605f54a:
    iVar3 = x022_actor_get(iVar3);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  case 9:
  case 10:
    iVar3 = 0xf;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x6062c34));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < 0x14);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F604) void f_0605F604(char param_1)
{
  f_0605F29C((s8)((int)param_1));
  s1st_task_add(FN(0x0605F5AC),0x100);
  f_0605F864();
  return;
}

ORIG(0x0605F634) int f_0605F634(void)
{
  int iVar1;
  int pipe_r0;
  int a0;
  
  iVar1 = x022_actor_get(0x14);
  if ((*(int *)(iVar1 + 0xc) + 0xfcbfffffU < 0x1fffff) &&
     (*(int *)(iVar1 + 0x14) + 0xf83fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x10;
  }
  else if ((*(int *)(iVar1 + 0xc) + 0xfcbfffffU < 0x1fffff) &&
          (*(int *)(iVar1 + 0x14) + 0xfa3fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x11;
  }
  else if ((*(int *)(iVar1 + 0xc) + 0xfd9fffffU < 0x1fffff) &&
          (*(int *)(iVar1 + 0x14) + 0xfa3fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x12;
  }
  else if ((*(int *)(iVar1 + 0xc) + 0xfd9fffffU < 0x1fffff) &&
          (*(int *)(iVar1 + 0x14) + 0xfc3fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x13;
  }
  else if ((*(int *)(iVar1 + 0xc) + 0xf9bfffffU < 0x1fffff) &&
          (*(int *)(iVar1 + 0x14) + 0xfa5fffffU < 0x3fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x14;
  }
  else if ((*(int *)(iVar1 + 0xc) + 0xf9bfffffU < 0x1fffff) &&
          (*(int *)(iVar1 + 0x14) + 0xf85fffffU < 0x3fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x15;
  }
  else if ((*(int *)(iVar1 + 0xc) + 0xfddfffffU < 0x1fffff) &&
          (*(int *)(iVar1 + 0x14) + 0xfd7fffffU < 0x17ffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x16;
  }
  else if (((*(int *)(iVar1 + 0xc) + 0xfddfffffU < 0x1fffff) &&
           (a0 = 0x17, *(int *)(iVar1 + 0x14) + 0xfb1fffffU < 0x1fffff)) ||
          ((((((*(int *)(iVar1 + 0xc) + 0xfdbfffffU < 0x1fffff &&
               (a0 = 0x18, *(int *)(iVar1 + 0x14) + 0xfb1fffffU < 0x1fffff)) ||
              ((*(int *)(iVar1 + 0xc) + 0xfd9fffffU < 0x1fffff &&
               (a0 = 0x19, *(int *)(iVar1 + 0x14) + 0xfb1fffffU < 0x1fffff)))) ||
             ((*(int *)(iVar1 + 0xc) + 0xfd7fffffU < 0x1fffff &&
              (a0 = 0x1a, *(int *)(iVar1 + 0x14) + 0xfb1fffffU < 0x1fffff)))) ||
            ((*(int *)(iVar1 + 0xc) + 0xfddfffffU < 0x1fffff &&
             (a0 = 0x1b, *(int *)(iVar1 + 0x14) + 0xfb3fffffU < 0x1fffff)))) ||
           (((*(int *)(iVar1 + 0xc) + 0xfddfffffU < 0x1fffff &&
             (a0 = 0x1c, *(int *)(iVar1 + 0x14) + 0xfb5fffffU < 0x1fffff)) ||
            ((*(int *)(iVar1 + 0xc) + 0xfddfffffU < 0x1fffff &&
             (a0 = 0x1d, *(int *)(iVar1 + 0x14) + 0xfd5fffffU < 0x1fffff)))))))) {
    *(*(u32 *volatile *)0x0602A06C) = a0;
    pipe_r0 = ((s32 (*)())s1st_debug_print_dec)(a0,0,10);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

ORIG(0x0605F864) void f_0605F864(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = 0;
    do {
      *(undefined1 *)(iVar2 * 3 + 0x60646d0U + iVar1) = 0;
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 3);
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 3);
  (*(volatile u8 *)0x060646D5) = 1;
  (*(volatile u8 *)0x060646D9) = 1;
  f_06060DB8(0x25e,0x2700000,0x4f00000);
  f_06060DB8(0x25f,0x2300000,0x2900000);
  return;
}

ORIG(0x0605F8E0) void f_0605F8E0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D0) == '\x01') {
    f_06060C4C(0x25e,0x20000,0x10000);
    f_06060D38(0x25e,0x2300000,0x5300000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25e);
    (*(volatile s8 *)0x060646D0) = '\0';
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F97C) void f_0605F97C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D3) == '\x01') {
    f_06060C4C(0x25e,0x20000,0x10000);
    f_06060D38(0x25e,0x2300000,0x5100000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25e);
    (*(volatile s8 *)0x060646D3) = '\0';
    (*(volatile u8 *)0x060646D0) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FA20) void f_0605FA20(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D4) == '\x01') {
    f_06060C4C(0x25e,0x20000,0x10000);
    f_06060D38(0x25e,0x2300000,0x4f00000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25e);
    (*(volatile s8 *)0x060646D4) = '\0';
    (*(volatile u8 *)0x060646D3) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FAC4) void f_0605FAC4(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D4) == '\x01') {
    f_06060C4C(0x25e,0x20000,0x10000);
    f_06060D38(0x25e,0x2700000,0x4f00000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25e);
    (*(volatile s8 *)0x060646D4) = '\0';
    (*(volatile u8 *)0x060646D5) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FB68) void f_0605FB68(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D5) == '\x01') {
    f_06060C4C(0x25e,0x20000,0x10000);
    f_06060D38(0x25e,0x2500000,0x4f00000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25e);
    (*(volatile s8 *)0x060646D5) = '\0';
    (*(volatile u8 *)0x060646D4) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FC0C) void f_0605FC0C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D5) == '\x01') {
    f_06060C4C(0x25e,0x20000,0x10000);
    f_06060D38(0x25e,0x2900000,0x4f00000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25e);
    (*(volatile s8 *)0x060646D5) = '\0';
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FCA8) void f_0605FCA8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D6) == '\x01') {
    f_06060C4C(0x25e,0x20000,0x10000);
    f_06060D38(0x25e,0x2300000,0x4f00000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25e);
    (*(volatile s8 *)0x060646D6) = '\0';
    (*(volatile u8 *)0x060646D3) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FD4C) void f_0605FD4C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D6) == '\x01') {
    f_06060C4C(0x25e,0x20000,0x10000);
    f_06060D38(0x25e,0x2300000,0x4b00000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25e);
    (*(volatile s8 *)0x060646D6) = '\0';
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FDE8) void f_0605FDE8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if ((*(volatile s8 *)0x060646D9) == '\x01') {
    f_06060C4C(0x25f,0x20000,0x10000);
    f_06060D38(0x25f,0x2300000,0x2700000);
    s1st_sound_cmd(0x21f);
    s1st_sound_cmd(0x220);
    f_06060D80(0x25f);
    (*(volatile s8 *)0x060646D9) = '\0';
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06061FCC) void f_06061FCC(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa3f;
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

ORIG(0x06062084) void f_06062084(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa3e,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa3d,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06062270) void f_06062270(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa3f;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06062E58) = 0;
  s1st_task_add(FN(0x06061090),0x100);
  (*(volatile u32 *)0x06063C84) = param_2;
  (*(volatile u32 *)0x06063C88) = param_3;
  (*(volatile u32 *)0x06063C8C) = param_4;
  f_06061014(0x6063c84);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06063C88) = param_4;
  (*(volatile u32 *)0x06063C8C) = param_3;
  f_06061014(0x6063c84);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x06061090));
  return;
}

ORIG(0x06062370) int f_06062370(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6063c98) + 0xa3d;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

