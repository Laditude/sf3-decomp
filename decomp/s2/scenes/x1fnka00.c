/* X1FNKA00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())0x0600CE84)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605EEA4 ((s32 (*)())FN(0x0605EEA4))
#define f_0605EF9C ((s32 (*)())FN(0x0605EF9C))
#define f_0605FC40 ((s32 (*)())FN(0x0605FC40))
#define f_0605FC80 ((s32 (*)())FN(0x0605FC80))
#define f_0605FD20 ((s32 (*)())FN(0x0605FD20))
#define f_06061E30 ((s32 (*)())FN(0x06061E30))
#define f_06061EC8 ((s32 (*)())FN(0x06061EC8))
#define f_06061F40 ((s32 (*)())FN(0x06061F40))
#define f_060632C4 ((s32 (*)())FN(0x060632C4))
#define f_060638D8 ((s32 (*)())FN(0x060638D8))
void f_0605E06C(void);
undefined4 f_0605E0BC(void);
void f_0605E0EC(void);
void f_0605E298(void);
void f_0605E2EC(void);
void f_0605E324(void);
undefined4 f_0605E340(void);
int f_0605E508(void);
void f_0605ECCC(char param_1);
void f_0605EFC4(undefined4 param_1,char param_2,int param_3,int param_4,short param_5, undefined2 param_6);
void f_0605F13C(undefined4 param_1,char param_2,int param_3,int param_4,short param_5, undefined2 param_6);
int f_0605F27C(void);
int f_0605F2B8(void);
int f_0605F308(void);
int f_0605F348(void);
int f_0605F388(void);
int f_0605F3C8(void);
int f_0605F414(void);
int f_0605F450(void);
void f_0605F490(void);
void f_0605F53C(void);
void f_0605F674(void);
int f_0605F77C(void);
int f_0605F7F8(void);
int f_0605F874(void);
int f_0605F8B0(void);
int f_0605F914(void);
int f_0605F978(void);
int f_0605F9DC(void);
int f_0605FA40(void);
int f_0605FAA4(void);
int f_0605FB08(void);
int f_0605FB60(void);
void f_0605FBC4(void);
int f_0605FCF4(void);
void f_0605FD3C(void);
void f_0606253C(int param_1,int param_2);
void f_060634C8(int param_1,dword param_2);
void f_06063580(uint param_1,short param_2,short param_3);
int f_0606386C(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  iVar1 = f_06061E30(2);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_06061E30(3);
  *(undefined1 *)(iVar1 + 0x5c) = 3;
  f_060634C8(1,0xffffffff);
  iVar1 = f_06061E30(2);
  *(undefined1 *)(iVar1 + 0x5c) = 3;
  iVar1 = f_06061E30(3);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  return;
}

ORIG(0x0605E0BC) undefined4 f_0605E0BC(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060638D8(0x894);
  return uVar1;
}

ORIG(0x0605E0EC) void f_0605E0EC(void)
{
  (*(volatile u32 *)0x060650F0) = 0xd80000;
  (*(volatile u32 *)0x060650F4) = 0xfffa0000;
  (*(volatile u32 *)0x060650F8) = 0x4680000;
  (*(volatile u16 *)0x060650E0) = 0;
  (*(volatile u16 *)0x060650E2) = 0;
  (*(volatile u16 *)0x060650E4) = 0;
  (*(volatile u32 *)0x06065110) = 0;
  (*(volatile u32 *)0x06065114) = 0;
  (*(volatile u32 *)0x06065118) = 0;
  (*(volatile u32 *)0x060650E8) = 0;
  (*(volatile u32 *)0x06065120) = 0xc;
  s1st_task_add(FN(0x0605E16C),0x100);
  s1st_task_add(FN(0x0605E298),0x100);
  return;
}

ORIG(0x0605E298) void f_0605E298(void)
{
  if ((*(volatile s32 *)0x06065110) < (int)0x9800) {
    (*(volatile s32 *)0x06065110) = (*(volatile s32 *)0x06065110) + 0x480;
    (*(volatile u32 *)0x06065118) = (*(volatile u32 *)0x06065118) + 0x480;
  }
  (*(volatile s32 *)0x06065114) = (*(volatile s32 *)0x06065114) + 0x400;
  if (0x7fff < (*(volatile s32 *)0x06065114)) {
    s1st_task_remove(FN(0x0605E298));
  }
  return;
}

ORIG(0x0605E2EC) void f_0605E2EC(void)
{
  (*(volatile s32 *)0x06065114) = (*(volatile s32 *)0x06065114) + -0x800;
  if ((*(volatile s32 *)0x06065114) < 1) {
    s1st_task_remove(FN(0x0605E2EC));
    s1st_task_remove(FN(0x0605E16C));
  }
  return;
}

ORIG(0x0605E324) void f_0605E324(void)
{
  int iVar1;
  
  iVar1 = s1st_task_add(FN(0x0605E2EC),0x100);
  return;
}

ORIG(0x0605E340) undefined4 f_0605E340(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  (*(volatile u32 *)0x0606511C) = 0;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xf) {
    x002_cutscene_begin();
    (*(code *)0x2431220)(0x4c7,0x210000);
    x005_sprite_register_sheet(0x210000);
    x022_load_char_sprites(0x6064198,0x2436fc);
    s1st_load_wait();
    x022_cutscene_start(0x6064078);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_camera_move(0x230000,-1,0x4af0000,0);
    s1st_sound_cmd(0x17);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x1e);
    f_0605FD20();
    x002_cutscene_end();
  }
  else {
    x002_cutscene_begin();
    (*(code *)0x2431220)(0x4c1,0x210000);
    x005_sprite_register_sheet(0x210000);
    x022_cutscene_start(0x6063cec);
    f_0605EF9C((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
    x002_cutscene_end();
    f_0605FC40();
    iVar2 = x002_flag_test(0x81b);
    if (iVar2 != 0) {
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    iVar2 = x002_flag_test(0x8e1);
    if (iVar2 != 0) {
      s1st_task_add(FN(0x060610AC),0x100);
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    }
    (*(volatile u8 *)0x060B81C2) = 0xb1;
    (*(volatile u8 *)0x060B8202) = 0xb1;
    (*(volatile u8 *)0x060B8283) = 0xb2;
    (*(volatile u8 *)0x060B8284) = 0xb2;
  }
  return 0;
}

ORIG(0x0605E508) int f_0605E508(void)
{
  int iVar1;
  short sVar2;
  
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    x002_flag_set(0x8e1);
    x002_cutscene_begin();
    s1st_sound_cmd(0x271);
    x022_load_char_sprites(0x60641b2,0x260504);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3300000,0x700000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_turn_toward(0x14,0x4c);
    s1st_load_wait();
    x022_actors_add(0x60641c0);
    iVar1 = x022_actor_get(0x4c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x4b);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x4c,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_portrait_preload(0x17);
    x022_portrait_preload(0x16);
    x022_portrait_preload(0x4d);
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x15,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x17,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x16,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x4d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0x15);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_walk_to(0x15,0x3200000,0x900000);
    x022_actor_set_anim(0x17,2);
    x022_actor_walk_to(0x17,0x3100000,0x300000);
    x022_actor_set_anim(0x16,2);
    x022_actor_walk_to(0x16,0x3300000,0x300000);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x3000000,0x900000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_anim(0x17,1);
    x022_actor_set_anim(0x16,1);
    x022_actor_turn_to(0x16,-0x8000);
    x022_actor_turn_to(0x17,0);
    x022_wait(10);
    x022_actor_turn_to(0x16,0x4000);
    x022_actor_turn_to(0x17,-0x4000);
    x022_wait(10);
    x022_actor_turn_to(0x16,0);
    x022_actor_turn_to(0x17,-0x8000);
    x022_wait(10);
    x022_actor_turn_toward(0x17,0x14);
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_actor_boing(0x17,1);
    x022_actor_wait_script(0x17);
    x022_say(0x17,0x80);
    x022_actor_set_anim(0x16,3);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    x022_say(0x4c,0x80);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x17,1);
    x022_actor_boing(0x15,1);
    x022_actor_boing(0x4d,1);
    x022_actor_boing(0x16,1);
    x022_actor_wait_script(0x16);
    x022_actor_turn_toward(0x14,0x4c);
    x022_actor_turn_toward(0x15,0x4c);
    x022_actor_turn_toward(0x17,0x4c);
    x022_actor_turn_toward(0x4d,0x4c);
    x022_actor_turn_toward(0x16,0x4c);
    x022_camera_follow(0x4b,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_set_anim(0x4b,2);
    x022_actor_wait_anim(0x4b);
    iVar1 = x022_actor_get(0x4c);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x4b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x022_actor_turn_toward(0x4c,0x14);
    x022_actor_set_anim(0x4c,1);
    x022_actor_boing(0x4d,1);
    x022_say(0x4d,0x80);
    x022_actor_set_anim(0x4c,4);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_actor_boing(0x15,1);
    x022_actor_wait_script(0x15);
    x022_say(0x15,0x80);
    x022_actor_set_anim(0x4c,3);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_actors_face_each_other(0x14,0x15);
    x022_actors_face_each_other(0x17,0x16);
    x022_wait(0x14);
    x022_actor_turn_toward(0x14,0x4c);
    x022_actor_turn_toward(0x15,0x4c);
    x022_actor_turn_toward(0x17,0x4c);
    x022_actor_turn_toward(0x16,0x4c);
    x022_actor_boing(0x4d,1);
    x022_actor_wait_script(0x4d);
    x022_say(0x4d,0x80);
    x022_actor_set_anim(0x4c,3);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_actors_face_each_other(0x17,0x16);
    x022_say(0x17,0x80);
    x022_actor_set_anim(0x16,3);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    x022_actor_boing(0x15,1);
    x022_actor_wait_script(0x15);
    x022_actors_face_each_other(0x14,0x15);
    x022_say(0x15,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_boing(0x4d,1);
    x022_actor_wait_script(0x4d);
    x022_actor_turn_toward(0x14,0x4c);
    x022_actor_turn_toward(0x4d,0x4c);
    x022_say(0x4d,0x80);
    x022_actor_set_anim(0x4c,4);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_actor_boing(0x17,1);
    x022_actor_wait_script(0x17);
    x022_actor_turn_toward(0x17,0x4c);
    x022_say(0x17,0x80);
    x022_actor_set_anim(0x4c,3);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_actor_set_anim(0x16,4);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    x022_actor_boing(0x4c,2);
    s1st_sound_cmd(0xf0);
    x022_say(0x4c,0x80);
    x022_actor_sprite_mode(0x4c,1);
    x006_light_tint(-4,-4,-4);
    x002_flag_set(0x111);
    x022_wait(1);
    x002_flag_clear(0x111);
    s1st_sound_cmd(0x33);
    sVar2 = 0;
    do {
      iVar1 = x022_actor_get(0x4c);
      *(dword *)(iVar1 + 0x18) = *(int *)(iVar1 + 0x18) + 0x10000;
      s1st_wait_frames(1);
      sVar2 = sVar2 + 1;
    } while (0x3f >= sVar2);
    x022_actor_boing(0x14,((s32)(0x3f < sVar2)));
    x022_actor_boing(0x15,1);
    x022_actor_boing(0x16,1);
    x022_actor_wait_script(0x16);
    x022_actor_boing(0x17,1);
    x022_actor_boing(0x4d,1);
    x022_actor_set_anim(0x4c,3);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_wait(10);
    sVar2 = 0;
    do {
      iVar1 = x022_actor_get(0x4c);
      *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) + -0x200;
      iVar1 = x022_actor_get(0x4c);
      *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + -0x200;
      s1st_wait_frames(1);
      sVar2 = sVar2 + 1;
    } while (sVar2 < 0x20);
    sVar2 = 0;
    do {
      iVar1 = x022_actor_get(0x4c);
      *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) + -0x400;
      iVar1 = x022_actor_get(0x4c);
      *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + -0x400;
      s1st_wait_frames(1);
      sVar2 = sVar2 + 1;
    } while (sVar2 < 0x16);
    sVar2 = 0;
    s1st_sound_cmd(0xf0);
    x022_flash(10);
    do {
      iVar1 = x022_actor_get(0x4c);
      *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) + -0x400;
      iVar1 = x022_actor_get(0x4c);
      *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + -0x400;
      s1st_wait_frames(1);
      sVar2 = sVar2 + 1;
    } while (sVar2 < 10);
    iVar1 = x022_actor_get(0x4c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    (*(volatile u32 *)0x06023AF4) = 2;
    x006_light_tint(4,4,4);
    x002_flag_set(0x111);
    x022_wait(1);
    x002_flag_clear(0x111);
    x022_camera_follow(0x14,1);
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x022_wait(0x28);
    x022_actor_boing(0x17,1);
    x022_actor_wait_script(0x17);
    x022_actor_set_anim(0x17,4);
    x022_actor_wait_anim(0x17);
    x022_say(0x17,0x80);
    x022_actor_set_anim(0x16,4);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    s1st_sound_cmd(0x271);
    s1st_task_add(FN(0x060610AC),0x100);
    x022_actor_boing(0x15,1);
    x022_actor_wait_script(0x15);
    x022_actor_turn_toward(0x15,0x14);
    x022_say(0x15,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_turn_toward(0x4d,0x14);
    x022_actor_set_anim(0x4d,3);
    x022_actor_wait_anim(0x4d);
    x022_say(0x4d,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    iVar1 = x022_actor_get(0x15);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_walk_to(0x15,0x3300000,0x700000);
    x022_actor_set_anim(0x4d,2);
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x4d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(0x16,2);
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x16,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(0x17,2);
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x17,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(0x15);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_pos(0x4d,0x10000000,0x10000000);
    x022_actor_set_pos(0x16,0x10000000,0x10000000);
    x022_actor_set_pos(0x17,0x10000000,0x10000000);
    x002_play_scene_music();
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605ECCC) void f_0605ECCC(char param_1)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = (int)param_1;
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6065054;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  s1st_debug_print_hex((s8)(iVar7),0xf,0xf);
  s1st_debug_print(0x605ecc8,10,0xf);
  if (iVar7 != 0xf) {
    if (8 < iVar7) {
      iVar7 = 1;
    }
    if (iVar7 == 2) {
      iVar7 = 5;
    }
  }
  switch(iVar7) {
  case 1:
    (*(volatile u8 *)0x0606505F) = 1;
    puVar2 = &(*(volatile u8 *)0x06065063);
    goto LAB_0605ed84;
  default:
    goto switchD_0605ed26_caseD_2;
  case 3:
    puVar2 = (undefined1 *)0x6065060;
    break;
  case 4:
    puVar2 = (undefined1 *)0x606505c;
    break;
  case 5:
    puVar2 = (undefined1 *)0x606505d;
    break;
  case 6:
    puVar2 = (undefined1 *)0x606505e;
    break;
  case 7:
    puVar2 = (undefined1 *)0x6065061;
    break;
  case 0xf:
    (*(volatile u8 *)0x06065058) = 1;
    puVar2 = &(*(volatile u8 *)0x06065059);
LAB_0605ed84:
    *puVar2 = 1;
    goto switchD_0605ed26_caseD_2;
  }
  *puVar2 = 1;
switchD_0605ed26_caseD_2:
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xf) {
    f_0605EEA4(iVar7);
  }
  (*(volatile s16 *)0x06065050) = 4;
  (*(volatile s16 *)0x0606504C) = 4;
  (*(volatile s16 *)0x06065052) = -1;
  (*(volatile s16 *)0x0606504E) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6065054);
      if (*pcVar4 == '\0') {
        cVar3 = -0x24;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x0606504C)) {
          (*(volatile s16 *)0x0606504C) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x0606504E) < iVar7) {
          (*(volatile s16 *)0x0606504E) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06065050)) {
          (*(volatile s16 *)0x06065050) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06065052) < iVar5) {
          (*(volatile s16 *)0x06065052) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x0606504C) == 4) {
    (*(volatile s16 *)0x06065050) = 0;
    (*(volatile s16 *)0x0606504C) = 0;
    (*(volatile s16 *)0x06065052) = 0x800;
    (*(volatile s16 *)0x0606504E) = 0x800;
  }
  else {
    (*(volatile s16 *)0x0606504C) = (*(volatile s16 *)0x0606504C) * 0x200;
    (*(volatile s16 *)0x0606504E) = ((*(volatile s16 *)0x0606504E) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06065052);
    (*(volatile s16 *)0x06065052) = (4 - (*(volatile s16 *)0x06065050)) * 0x200;
    (*(volatile s16 *)0x06065050) = sVar1 * 0x200;
    s1st_0CE84(0x6065054);
  }
  return;
}

ORIG(0x0605EFC4) void f_0605EFC4(undefined4 param_1,char param_2,int param_3,int param_4,short param_5, undefined2 param_6)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  (*(s16 *volatile *)0x0603CA80)[1] = param_5;
  x022_camera_wait();
  f_06061EC8(param_1,0x6064fb4);
  f_06061F40(param_1);
  iVar2 = f_06061E30(param_1);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EF44));
  f_0605EF9C((s8)((int)param_2));
  x022_actor_set_pos(0x14,param_3 << 0x10,param_4 << 0x10);
  x022_actor_turn_to(0x14,(s16)((int)param_5));
  f_0605FC80();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = param_6;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F13C) void f_0605F13C(undefined4 param_1,char param_2,int param_3,int param_4,short param_5, undefined2 param_6)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  (*(s16 *volatile *)0x0603CA80)[1] = param_5;
  x022_camera_wait();
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EF44));
  f_0605EF9C((s8)((int)param_2));
  x022_actor_set_pos(0x14,param_3 << 0x10,param_4 << 0x10);
  x022_actor_turn_to(0x14,(s16)((int)param_5));
  f_0605FC80();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = param_6;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F27C) int f_0605F27C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605F13C)(0xfc,1,0x6f0,0x96,0,0xffff8000);
  }
  return iVar1;
}

ORIG(0x0605F2B8) int f_0605F2B8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    iVar1 = f_06061E30(3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = ((s32 (*)())f_0605EFC4)(0xfc,3,0x113,0x140,0xffff8000,0);
  }
  return iVar1;
}

ORIG(0x0605F308) int f_0605F308(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605F13C)(0xfc,1,0x68b,0x1b0,0x4000,0xffffc000);
  }
  return iVar1;
}

ORIG(0x0605F348) int f_0605F348(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605EFC4)(0xfd,4,0x113,0x2f6,0xffffc000,0x4000);
  }
  return iVar1;
}

ORIG(0x0605F388) int f_0605F388(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605F13C)(0xfd,1,0x6d7,0x1b0,0xffffc000,0x4000);
  }
  return iVar1;
}

ORIG(0x0605F3C8) int f_0605F3C8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605EFC4)(0xfe,5,0x282,0x2f6,0x4000,0xffffc000);
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12) = 2;
  }
  return iVar1;
}

ORIG(0x0605F414) int f_0605F414(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605F13C)(0xfe,1,0x661,0x306,0xffff8000,0);
  }
  return iVar1;
}

ORIG(0x0605F450) int f_0605F450(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605EFC4)(0xff,6,0x530,0x270,0,0xffff8000);
  }
  return iVar1;
}

ORIG(0x0605F490) void f_0605F490(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_wait(10);
  x022_camera_wait();
  f_06061EC8(0x100,0x6064fb4);
  f_06061F40(0x100);
  iVar1 = f_06061E30(0x100);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x06023AF4) = 0xf;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F53C) void f_0605F53C(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x022_camera_wait();
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EF44));
  f_0605EF9C(0xe);
  s1st_sound_cmd(0x20c);
  x022_actor_set_pos(0x14,0x6b30000,0x2f80000);
  x022_actor_turn_to(0x14,0);
  f_0605FC80();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F674) void f_0605F674(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EF44));
  f_0605EF9C(7);
  s1st_sound_cmd(0x20c);
  x022_actor_set_pos(0x14,0x2a80000,0x1a00000);
  x022_actor_turn_to(0x14,0x4000);
  f_0605FC80();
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

ORIG(0x0605F77C) int f_0605F77C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x40,9, 0x9bd, 0x9b4);
  x022_actor_turn_to(0x40,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F7F8) int f_0605F7F8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x41,0x6d, 0x9ea, 0x9b4);
  x022_actor_turn_to(0x41,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F874) int f_0605F874(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x967;
  x022_say_face(0x3f,0x200,0x1f);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F8B0) int f_0605F8B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0x14);
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96b;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F914) int f_0605F914(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0x14);
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98d;
  }
  x022_say(0x43,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F978) int f_0605F978(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0x14);
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96f;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  x022_say(0x46,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F9DC) int f_0605F9DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0x14);
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x991;
  }
  x022_say(0x47,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FA40) int f_0605FA40(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4a,0x14);
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x994;
  }
  x022_say(0x4a,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FAA4) int f_0605FAA4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0x14);
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98e;
  }
  x022_say(0x44,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FB08) int f_0605FB08(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  x022_say(0x45,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FB60) int f_0605FB60(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,0x14);
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  x022_say(0x48,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FBC4) void f_0605FBC4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x49,0x14);
  iVar1 = x002_flag_test(0x8e1);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x81b);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x973;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x972;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x993;
  }
  x022_say(0x49,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FCF4) int f_0605FCF4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_060632C4(0x3d,0xa45);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FD3C) void f_0605FD3C(void)
{
  int iVar1;
  
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x999;
  x022_say_face(0x40,0x80,0xbb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x800;
  x022_camera_set_speed(0x30000,0x18000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf2e4;
  x022_camera_move(0x1320000,-1,0x4b50000,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(5);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x3e);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(0x3c);
  x022_actor_set_pos(0x3f,0x21e0000,0x4af0000);
  x022_actor_set_pos(0x1b,0x21e0000,0x4af0000);
  x022_say(0x1b,0x80);
  x022_actor_balloon(0x20,0);
  x022_actor_balloon(0x3e,0);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x1d,0);
  x022_wait(10);
  x022_actor_run_script_tgt(0x20,0x1003e,0x606473c);
  x022_actor_run_script_tgt(0x3e,0x10020,0x606473c);
  x022_actor_run_script_tgt(0x3d,0x10014,0x606473c);
  x022_actor_run_script_tgt(0x14,0x1003d,0x606473c);
  x022_actor_run_script_tgt(0x15,0x1001d,0x606473c);
  x022_actor_run_script_tgt(0x1d,0x10015,0x606473c);
  x022_wait(0x14);
  x022_actor_run_script(0x20,0x6064430);
  x022_actor_run_script(0x3e,0x6064430);
  x022_actor_run_script(0x3d,0x6064430);
  x022_actor_run_script(0x14,0x6064430);
  x022_actor_run_script(0x15,0x6064430);
  x022_actor_run_script(0x1d,0x6064430);
  x022_actor_run_script_tgt(0x20,0x1003f,0x606473c);
  x022_actor_run_script_tgt(0x3e,0x1003f,0x606473c);
  x022_actor_run_script_tgt(0x3d,0x1003f,0x606473c);
  x022_actor_run_script_tgt(0x14,0x1003f,0x606473c);
  x022_actor_run_script_tgt(0x15,0x1003f,0x606473c);
  x022_actor_run_script_tgt(0x1d,0x1003f,0x606473c);
  x022_wait(0x14);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x2000;
  x022_camera_set_speed(0x60000,0x30000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  x022_camera_move(0x1840000,-1,0x4a90000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_speed(0x3f,0x20000,0x10000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x1b00000,0x4b00000);
  x022_actor_set_speed(0x1b,0x50000,0x20000);
  x022_actor_set_anim(0x1b,2);
  x022_actor_walk_to(0x1b,0x1b00000,0x4b00000);
  x022_actor_wait_move(0x1b);
  x022_actor_walk_to(0x1b,0x1b00000,0x4d00000);
  x022_actor_wait_move(0x1b);
  x022_actor_set_anim(0x1b,1);
  x022_actor_run_script_tgt(0x1b,0x1003f,0x606473c);
  x022_actor_set_anim(0x3f,1);
  x022_wait(0x3c);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_actor_turn_to(0x3f,-0x2000);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_wait(0x14);
  x022_actor_turn_to(0x3f,-0x6000);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_actor_turn_to(0x3f,-0x4000);
  x022_actor_boing(0x3f,3);
  x022_actor_wait_script(0x3f);
  x022_wait(0x14);
  x022_actor_balloon(0x15,5);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_wait(10);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  x022_actor_walk_to(0x3d,0x1500000,0x4d00000);
  x022_actor_wait_move(0x3d);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x800;
  x022_camera_set_speed(0x30000,0x18000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf2e4;
  x022_camera_move(0x1320000,-1,0x4b50000,1);
  x022_actor_set_speed(0x3f,0x50000,0x20000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0xd00000,0x4b00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_walk_to(0x3d,0x1500000,0x4b00000);
  x022_actor_wait_move(0x3d);
  x022_wait(0x14);
  x022_actor_run_script(0x14,0x6064430);
  x022_actor_run_script(0x3d,0x6064430);
  x022_actor_run_script(0x15,0x6064430);
  x022_actor_run_script(0x16,0x6064430);
  x022_actor_run_script(0x17,0x6064430);
  x022_actor_run_script(0x3e,0x6064430);
  x022_actor_run_script(0x1b,0x6064430);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_wait(10);
  s1st_sound_cmd(0x231);
  x022_wait(0x14);
  f_06061EC8(0x124,0x6064f54);
  f_06061F40(0x124);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0xd00000,0x4500000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_to(0x3f,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1300000,0x4900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x14,0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_to(0x3e,-0x5000);
  x022_actor_set_speed(0x3e,0x60000,0x30000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0xd00000,0x4b00000);
  x022_actor_wait_move(0x3e);
  x022_actor_walk_to(0x3e,0xa00000,0x4b00000);
  x022_actor_wait_move(0x3e);
  x022_actor_walk_to(0x3e,0x500000,0x4d00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_to(0x3e,-0x8000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x2000;
  x022_camera_set_speed(0x60000,0x30000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_camera_move(0x490000,-1,0x4b00000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  x022_actor_boing(0x40,3);
  x022_actor_wait_script(0x40);
  x022_wait(0x14);
  x022_actor_turn_to(0x40,0);
  x022_wait(0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_wait(5);
  x022_actor_set_speed(0x40,0x60000,0x30000);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x500000,0x4c00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x500000,0x4f00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  s1st_sound_cmd(0x222);
  x022_actor_hop(0x3e,3);
  x022_wait(0x1e);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x2000;
  x022_camera_set_speed(0x60000,0x30000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_camera_move(0xdc0000,-1,0x4ac0000,1);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xd00000,0x4b00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_to(0x40,-0x4000);
  x022_wait(5);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_wait(10);
  f_06061EC8(0x124,0x6064fe4);
  f_06061F40(0x124);
  x022_wait(3);
  s1st_sound_cmd(0x16);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x1d,1);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x1b,1);
  x022_actor_wait_script(0x1b);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x20,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x1d,0);
  x022_actor_balloon(0x1b,0);
  x022_wait(3);
  x022_actor_balloon(0x3e,0);
  x022_wait(10);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x900000,0x4b00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_to(0x3e,0x4000);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x800;
  x022_camera_set_speed(0x20000,0x10000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x022_camera_move(0xcf0000,-1,0x4b20000,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_say_face(0x40,0x80,0xbb);
  x022_wait(0x14);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_balloon(0x14,7);
  x022_wait(10);
  x022_actor_balloon(0x15,7);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x40);
  x022_actor_turn_toward(0x15,0x40);
  x022_actor_run_script_tgt(0x14,0x10040,0x606473c);
  x022_actor_run_script_tgt(0x15,0x10040,0x606473c);
  x022_actor_run_script_tgt(0x1d,0x10040,0x606473c);
  x022_actor_run_script_tgt(0x3d,0x10040,0x606473c);
  x022_actor_run_script_tgt(0x1b,0x10040,0x606473c);
  x022_actor_run_script_tgt(0x20,0x10040,0x606473c);
  x022_wait(0x1e);
  x022_actor_set_speed(0x40,0x20000,0x10000);
  x022_actor_turn_to(0x40,-0x8000);
  x022_wait(10);
  x022_actor_set_anim(0x3f,5);
  x022_actor_run_script(0x3f,0x6064830);
  x022_wait(0x5a);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xd00000,0x4900000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(0x14);
  s1st_sound_cmd(0x213);
  x022_actor_sprite_mode(0x40,1);
  x022_wait(0x1e);
  s1st_sound_cmd(0x25c);
  x022_wait(2);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  x022_fade_color(200,0,0);
  s1st_fade_wait();
  x022_wait(0x3c);
  s1st_sound_cmd(0xfb);
  s1st_sound_cmd(0x223);
  x022_actor_vanish_fx(0x3f);
  iVar1 = x022_actor_get(0x3f);
  *(undefined4 *)(iVar1 + 0x1c) = 0x6000;
  iVar1 = x022_actor_get(0x3f);
  *(undefined4 *)(iVar1 + 0x20) = 0x6000;
  iVar1 = x022_actor_get(0x3f);
  *(undefined4 *)(iVar1 + 0x24) = 0x6000;
  iVar1 = x022_actor_get(0x3f);
  *(word *)(iVar1 + 6) = 0x6000;
  x022_actor_set_anim(0x3f,6);
  x022_actor_sprite_mode(0x3f,1);
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_set_pos(0x3f,0xd00000,0x4500000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_actor_sprite_mode(0x40,0);
  x022_wait(10);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xd00000,0x4600000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(0x1e);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_turn_to(0x40,0x2000);
  x022_actor_balloon(0x20,0);
  x022_wait(0x14);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(0x14);
  x022_wait(10);
  x022_say_face(0x40,0x80,0xbb);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  return;
}

ORIG(0x0606253C) void f_0606253C(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06065014) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06065014));
    (*(volatile u32 *)0x06065014) = 0;
  }
  (*(volatile u32 *)0x06065014) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9b7,(*(volatile u32 *)0x06065014),0,-1);
  x003_print_msg(0x9b8,(*(volatile u32 *)0x06065014),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06065014),8,0xf);
  return;
}

ORIG(0x060634C8) void f_060634C8(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa6b;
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

ORIG(0x06063580) void f_06063580(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa6a,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa69,0xa0,0x90,1);
  }
  return;
}

ORIG(0x0606386C) int f_0606386C(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6065040) + 0xa69;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())0x06009B54)
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_06062254 ((s32 (*)())FN(0x06062254))
#define f_06062510 ((s32 (*)())FN(0x06062510))
#define f_060625E8 ((s32 (*)())FN(0x060625E8))
void f_0605E16C(void);
void f_06060950(void);
int f_06062A10(int param_1);
void f_0606376C(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);

ORIG(0x0605E16C) void f_0605E16C(void)
{
  int iVar1;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int t;
  int hi;
  
  piVar3 = (int *)0x60650e8;
  piVar4 = (int *)0x6065120;
  iVar5 = (*(volatile s32 *)0x060650E8);
  t = iVar5 << 16;
  hi = (int)(((long long)t * (int)0xb60b60b7) >> 32);
  /* the original's shift helper at 06020DFC is >> 8 of r4 */
  (*(volatile s16 *)0x060650E2) = (s16)(((hi + t) >> 8) + ((u32)t >> 31));
  iVar1 = *piVar4;
  if (iVar1 < 100) {
    *piVar3 = iVar5 - iVar1;
    *piVar4 = iVar1 + 1;
    if (iVar1 + 1 < 0xe) goto LAB_0605e1ca;
    iVar1 = iVar1 + 0x65;
  }
  else {
    *piVar3 = (iVar5 + 100) - iVar1;
    *piVar4 = iVar1 + -1;
    if (0x6e < iVar1 + -1) goto LAB_0605e1ca;
    iVar1 = iVar1 + -0x65;
  }
  *piVar4 = iVar1;
LAB_0605e1ca:
  if ((*(volatile s32 *)0x060650E8) < -0x167) {
    (*(volatile s32 *)0x060650E8) = (*(volatile s32 *)0x060650E8) + 0x168;
  }
  s1st_15620();
  s1st_slTranslate((*(volatile u32 *)0x060650F0),(*(volatile u32 *)0x060650F4),(*(volatile u32 *)0x060650F8));
  if ((*(volatile s16 *)0x060650E4) != 0) {
    s1st_09B54((int)(*(volatile s16 *)0x060650E4));
  }
  if ((*(volatile s16 *)0x060650E2) != 0) {
    s1st_09ADC((int)(*(volatile s16 *)0x060650E2));
  }
  if ((*(volatile s16 *)0x060650E0) != 0) {
    s1st_09B54((int)(*(volatile s16 *)0x060650E0));
  }
  s1st_slScale((*(volatile u32 *)0x06065110),(*(volatile u32 *)0x06065114),(*(volatile u32 *)0x06065118));
  s1st_15620();
  s1st_slPutPolygon(0x6063b84);
  s1st_15650();
  s1st_15650();
  return;
}

ORIG(0x06060950) void f_06060950(void)
{
  /* funcdiff: --stub 06070474=0,060701E0=0,06070150=0x060E0000,06070168=0,060701B0=0,060701A4=0,0607015C=0,060701EC=0,06070210=0,060701F8=0,060701BC=0,06070198=0,06070180=0,0607018C=0,06070204=0,0607027C=0,06070288=0,06070354=0,060700E4=0,06070000=0 --nargs 06070474=2,060701E0=2,06070150=1,06070168=2,060701B0=2,060701A4=3,0607015C=3,060701EC=2,06070210=2,060701F8=2,060701BC=1,06070198=1,06070180=1,0607018C=3,06070204=2,0607027C=4,06070288=0,06070354=3,060700E4=2,06070000=1 --steps 2000000 */
  /* cutscene: X022 exports stubbed with their real argument counts, so the grid runs the whole sequence */
  int iVar1;
  char cVar2;
  byte bVar3;
  int a0;
  uint a0_00;
  
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  x022_fade_color(-0x28,-0x28,-0x28);
  cVar2 = '\x01';
  s1st_fade_wait();
  x022_actor_sprite_mode(0x40,1);
  x022_actor_sprite_mode(0x41,1);
  a0 = 0xe;
  a0_00 = 1;
  iVar1 = x022_actor_get(0x40);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x41,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  do {
    if (cVar2 == '\x01') {
      iVar1 = x022_actor_get(0x41);
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar1 = x022_actor_get(0x40);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      s1st_wait_frames(a0_00);
      a0 = (a0 - 1) & 0xff;
      a0_00 = a0_00 + 1 & 0xff;
      if (a0_00 == 0xf) {
        x022_actor_sprite_mode(0x41,0);
        s1st_sound_cmd(0xf0);
        x022_fade_color(0,0,0);
        s1st_fade_wait();
        x022_wait(0x1e);
        x022_actor_set_anim(0x41,4);
        x022_actor_wait_anim(0x41);
        x022_say(0x41,0x80);
        x022_wait(10);
        x022_actor_boing(0x3e,1);
        x022_actor_wait_script(0x3e);
        x022_say(0x3e,0x80);
        x022_wait(10);
        x022_actor_boing(0x15,1);
        x022_actor_wait_script(0x15);
        x022_actor_set_anim(0x15,2);
        x022_actor_walk_to(0x15,0x1100000,0x4700000);
        x022_actor_wait_move(0x15);
        x022_actor_set_anim(0x15,1);
        s1st_sound_cmd(0x213);
        f_0605E0EC();
        x022_wait(0x1e);
        s1st_sound_cmd(0x25c);
        x022_actor_balloon(0x15,0);
        *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
        x022_camera_move(0x1220000,-1,0x4ac0000,1);
        x022_camera_wait();
        x022_actor_boing(0x15,2);
        x022_actor_wait_script(0x15);
        x022_wait(10);
        iVar1 = x022_actor_get(0x15);
        *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
        x022_actor_set_anim(0x15,2);
        x022_actor_walk_to(0x15,0x1200000,0x4700000);
        x022_actor_wait_move(0x15);
        x022_actor_set_anim(0x15,1);
        x022_wait(1);
        iVar1 = x022_actor_get(0x15);
        *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
        x022_wait(0x14);
        iVar1 = x022_actor_get(0x15);
        *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
        x022_actor_set_anim(0x15,2);
        x022_actor_walk_to(0x15,0x1300000,0x4700000);
        x022_actor_wait_move(0x15);
        x022_actor_set_anim(0x15,1);
        x022_wait(1);
        iVar1 = x022_actor_get(0x15);
        *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
        x022_wait(0x14);
        x022_actor_balloon(0x15,8);
        x022_wait(0x14);
        x022_actor_set_anim(0x41,4);
        x022_actor_wait_anim(0x41);
        x022_wait(10);
        x022_say(0x41,0x80);
        x022_wait(10);
        x022_actor_boing(0x14,3);
        x022_actor_wait_script(0x14);
        x022_wait(0x14);
        x022_actor_run_script(0x14,0x6064430);
        x022_actor_run_script(0x15,0x6064430);
        x022_actor_run_script(0x1d,0x6064430);
        x022_actor_run_script(0x3d,0x6064430);
        x022_actor_run_script(0x1b,0x6064430);
        x022_actor_run_script(0x20,0x6064430);
        x022_actor_set_anim(0x41,3);
        x022_actor_wait_anim(0x41);
        x022_wait(10);
        x022_say(0x41,0x80);
        x022_actor_balloon(0x1b,0);
        x022_wait(10);
        x022_actor_set_speed(0x1b,0x80000,0x40000);
        x022_actor_set_anim(0x1b,2);
        x022_actor_walk_to(0x1b,0xf00000,0x4d00000);
        x022_actor_wait_move(0x1b);
        x022_actor_set_anim(0x1b,1);
        x022_actor_turn_toward(0x1b,0x41);
        x022_say(0x1b,0x80);
        bVar3 = 0;
        do {
          iVar1 = x022_actor_get(0x41);
          *(dword *)(iVar1 + 0x18) = *(int *)(iVar1 + 0x18) + 0x10000;
          s1st_wait_frames(1);
          bVar3 = bVar3 + 1;
        } while (bVar3 < 0x40);
        x022_say(0x41,0x80);
        x022_wait(0x14);
        x022_actors_face_each_other(0x14,0x15);
        x022_wait(10);
        x022_actor_turn_toward(0x14,0x41);
        x022_actor_turn_toward(0x15,0x41);
        bVar3 = 0;
        do {
          iVar1 = x022_actor_get(0x41);
          *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) + -0x200;
          iVar1 = x022_actor_get(0x41);
          *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + -0x200;
          s1st_wait_frames(1);
          bVar3 = bVar3 + 1;
        } while (bVar3 < 0x20);
        x022_actor_set_anim(0x41,3);
        x022_actor_wait_anim(0x41);
        x022_say(0x41,0x80);
        x022_wait(0x14);
        x022_actors_face_each_other(0x14,0x3d);
        x022_actors_face_each_other(0x15,0x1d);
        x022_wait(10);
        x022_actor_boing(0x20,1);
        x022_actor_wait_script(0x20);
        x022_wait(10);
        x022_say(0x20,0x80);
        bVar3 = 0;
        do {
          iVar1 = x022_actor_get(0x41);
          *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) + -0x200;
          iVar1 = x022_actor_get(0x41);
          *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + -0x200;
          s1st_wait_frames(1);
          bVar3 = bVar3 + 1;
        } while (bVar3 < 0x20);
        x022_say(0x41,0x80);
        x022_actor_boing(0x1d,1);
        x022_actor_wait_script(0x1d);
        x022_actor_set_speed(0x1d,0x80000,0x40000);
        x022_actor_set_anim(0x1d,2);
        x022_actor_walk_to(0x1d,0x1100000,0x4500000);
        x022_actor_wait_move(0x1d);
        x022_actor_set_anim(0x1d,1);
        x022_say(0x1d,0x80);
        bVar3 = 0;
        x022_wait(0x14);
        s1st_sound_cmd(0x25d);
        f_0605E324();
        do {
          iVar1 = x022_actor_get(0x41);
          *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) + -0x400;
          iVar1 = x022_actor_get(0x41);
          *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + -0x400;
          s1st_wait_frames(1);
          bVar3 = bVar3 + 1;
        } while (bVar3 < 0x20);
        iVar1 = x022_actor_get(0x41);
        *(undefined1 *)(iVar1 + 0x5c) = 0;
        x022_say(0x41,0x80);
        s1st_sound_cmd(0x17);
        x022_fade_color(0,0,0);
        s1st_fade_wait();
        x022_wait(0x1e);
        x022_actor_boing(0x1b,1);
        x022_actor_wait_script(0x1b);
        x022_wait(0x14);
        x022_actor_boing(0x1b,2);
        x022_actor_wait_script(0x1b);
        x022_actor_run_script(0x1b,0x6064588);
        x022_actor_turn_toward(0x1b,0x14);
        x022_say(0x1b,0x80);
        x022_actor_boing(0x15,2);
        x022_actor_wait_script(0x15);
        x022_wait(10);
        x022_actor_turn_toward(0x15,0x14);
        x022_say(0x15,0x80);
        x022_actor_set_pos(0x16,0x2040000,0x4b00000);
        x022_actor_set_pos(0x17,0x21e0000,0x4b00000);
        x022_say(0x16,0x80);
        x022_actor_boing(0x14,1);
        x022_actor_wait_script(0x14);
        x022_actor_turn_toward(0x14,0x16);
        iVar1 = (*(volatile u32 *)0x0603CA80);
        *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x6000;
        *(word *)(iVar1 + 2) = 0x680c;
        x022_actor_set_speed(0x16,0x60000,0x30000);
        x022_actor_set_speed(0x17,0x40000,0x20000);
        x022_actor_walk_to(0x17,0x1900000,0x4b00000);
        x022_actor_walk_to(0x16,0x1900000,0x4b00000);
        x022_actor_wait_move(0x16);
        x022_actor_walk_to(0x16,0x1900000,0x4900000);
        x022_actor_wait_move(0x16);
        x022_actor_turn_to(0x16,-0x4000);
        x022_actor_set_anim(0x17,1);
        x022_say(0x17,0x80);
        x022_wait(0x14);
        x022_actor_set_anim(0x14,3);
        x022_actor_wait_anim(0x14);
        x022_wait(10);
        x022_actor_run_script(0x16,0x6064a00);
        x022_actor_wait_script(0x16);
        x022_wait(10);
        x022_say(0x16,0x80);
        x002_prefetch_exit(0xf);
        x022_actor_turn_toward(0x15,0x16);
        x022_actor_turn_toward(0x3d,0x16);
        x022_actor_turn_toward(0x1b,0x16);
        x022_actor_turn_toward(0x20,0x16);
        x022_actor_turn_toward(0x1d,0x16);
        x022_wait(0x3c);
        (*(volatile u32 *)0x06023AF4) = 0xa0;
        s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xa0);
        s1st_fade_wait();
        x002_flag_set(0x11a);
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
        return;
      }
    }
    else {
      iVar1 = x022_actor_get(0x41);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = x022_actor_get(0x40);
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      s1st_wait_frames(a0);
    }
    cVar2 = -cVar2;
  } while( true );
}

ORIG(0x06062A10) int f_06062A10(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,02431230=1 --nargs 0028C00C=1,0028C048=2,02431230=2 */
  /* the church overlay functions (X024 exports at 0028C...) and the party-list call are not mapped in the test state; answered with a one-member list and their real argument counts */
  volatile u32 pipe_frame[34];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  short sVar3;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)pipe_frame);
  pipe_frame[32] = 0;
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0x9b4,0x9b4);
  iVar5 = (*(code *)0x2431230)(0,((short *)pipe_frame));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        pipe_frame[32] = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_060625E8(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (ushort *)x002_item_data(iVar6);
    pipe_frame[31] = (*puVar7) >> 2;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (pipe_frame[32] == 0) {
          x003_msg_window((*(volatile u32 *)0x060665A0) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x060665A0) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_06062510(-pipe_frame[31]);
          break;
        }
        x003_msg_window((*(volatile u32 *)0x060665A0) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x060665A0) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x060665A0) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return -1;
          }
          sVar3 = ((short *)pipe_frame)[iVar9];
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
      f_06062510(-pipe_frame[31]);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0606253C(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x060665A0) + 3,0x57,0x14,0x81);
  return 0;
}

ORIG(0x0606376C) void f_0606376C(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  /* funcdiff: --stub 060700E4=0,06070000=0 --nargs 060700E4=2,06070000=1 */
  /* wait and say of the cutscene engine stubbed with their real argument counts, so the grid runs the whole function */
  int iVar2;
  u32 *p = (u32 *)0x0606502C;
  asm volatile("" : "+r"(p));
  
  if (param_5 == 0xffffffff) {
    iVar2 = s1st_rand16();
    iVar2 = iVar2 - (iVar2 / 0xb) * 0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa6b;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x0606442C) = 0;
  s1st_task_add(FN(0x060622D0),0x100);
  p[0] = param_2;
  p[1] = param_3;
  p[2] = param_4;
  f_06062254((u32)p);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  p[1] = param_4;
  p[2] = param_3;
  f_06062254((u32)p);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x060622D0));
  asm volatile("");
  return;
}

