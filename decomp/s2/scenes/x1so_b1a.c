/* X1SO_B1A.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x008_unit_obj ((s32 (*)())0x0605450C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605EDF0 ((s32 (*)())FN(0x0605EDF0))
#define f_0605F198 ((s32 (*)())FN(0x0605F198))
#define f_0605F1C4 ((s32 (*)())FN(0x0605F1C4))
#define f_0605FE94 ((s32 (*)())FN(0x0605FE94))
#define f_0605FF2C ((s32 (*)())FN(0x0605FF2C))
#define f_0605FFA4 ((s32 (*)())FN(0x0605FFA4))
void f_0605E264(void);
void f_0605E434(int param_1);
void f_0605E470(void);
void f_0605E56C(void);
void f_0605E61C(void);
undefined4 f_0605E6A0(void);
void f_0605E7AC(void);
void f_0605EA78(void);

ORIG(0x0605E264) void f_0605E264(void)
{
  int iVar1;
  int obj;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  obj = x008_unit_obj(0x14);
  iVar3 = 0;
  iVar4 = (int)(short)((uint)*(undefined4 *)((*(volatile u32 *)0x060630F8) + 0xc) >> 0x10);
  iVar5 = (int)(short)((uint)*(undefined4 *)((*(volatile u32 *)0x060630F8) + 0x14) >> 0x10);
  do {
    if ((*(volatile u32 *)0x060630F8) == *(int *)(iVar3 * 4 + 0x6063100)) break;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 2);
  sVar2 = (short)((s32)(*(short *)((*(volatile u32 *)0x060630F8) + 8)) >> 12);   /* the original calls SHC's shift helper 0x06020DF4 (>> 12) */
  if (sVar2 == 4) {
    iVar4 = (short)((uint)*(undefined4 *)(obj + 0xc) >> 0x10) + -0x20;
  }
  else if (sVar2 == -8) {
    iVar5 = (short)((uint)*(undefined4 *)(obj + 0x14) >> 0x10) + 0x20;
  }
  else if (sVar2 == -4) {
    iVar4 = (short)((uint)*(undefined4 *)(obj + 0xc) >> 0x10) + 0x20;
  }
  else if (sVar2 == 0) {
    iVar5 = (short)((uint)*(undefined4 *)(obj + 0x14) >> 0x10) + -0x20;
  }
  iVar3 = iVar3 + 0x3d;
  x002_cutscene_begin();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_stop(iVar3);
  x022_actor_set_anim(iVar3,0);
  x022_actor_balloon(iVar3,0);
  x022_wait(0x14);
  x022_actor_balloon(0x14,8);
  x022_wait(0x14);
  iVar1 = x022_actor_get(iVar3);
  *(undefined4 *)(iVar1 + 0x6c) = 0x3333;
  x022_actor_turn_toward(iVar3,0x14);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(iVar3,0x80);
  x022_actor_set_speed(iVar3,0x20000,0x10000);
  x022_actor_set_anim(iVar3,2);
  x022_actor_walk_to(iVar3,iVar4 << 0x10,iVar5 << 0x10);
  x022_actor_wait_move(iVar3);
  x022_actor_set_anim(iVar3,1);
  x022_actors_face_each_other(iVar3,0x14);
  x022_say(iVar3,0x80);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x002_flag_clear(0x8d8);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x14;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E434) void f_0605E434(int param_1)
{
  x022_actor_run_script(param_1,0x6061524);
  x022_actor_wait_script(param_1);
  x022_actor_run_script(param_1,0x6061500);
  x022_actor_wait_script(param_1);
  return;
}

ORIG(0x0605E470) void f_0605E470(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x925);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x99a;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(9);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_0605FF2C(0xa7,0x6062e08);
    f_0605FFA4(0xa7);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x2700000,0x6d00000);
    x022_wait(10);
    s1st_sound_cmd(0x20c);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E56C) void f_0605E56C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x002_flag_test(0x3bd);
    if (iVar1 == 0) {
      f_0605FF2C(0xcb,0x6062e08);
      f_0605FFA4(0xcb);
      iVar1 = f_0605FE94(0xcb);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      x002_flag_set(0x202);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x99a;
      x022_say(-1,0x80);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E61C) void f_0605E61C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ec;
  x022_say(-1,0x80);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1100000,0x6d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6A0) undefined4 f_0605E6A0(void)
{
  int iVar1;
  int iVar2;
  code *pcVar3;
  dword dVar4;
  
  iVar1 = x002_flag_test(0x3bd);
  if (iVar1 == 0) {
    iVar1 = 0x3d;
    f_0605EDF0();
    do {
      iVar2 = x008_unit_obj(iVar1);
      if (iVar2 != 0) {
        f_0605F198(iVar2);
        *(int *)(iVar1 * 4 + 0x606300c) = iVar2;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 0x3f);
    x002_cutscene_begin();
    iVar1 = x002_flag_test(0x8d7);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      goto LAB_0605e72e;
    }
    iVar1 = x022_actor_get(0x3f);
    f_0605F198(iVar1);
    x022_actor_run_script(0x3f,0x6061500);
    pcVar3 = (code *)0x6070180;
    dVar4 = 0x3f;
  }
  else {
    x002_cutscene_begin();
    dVar4 = 0x606169c;
    pcVar3 = (code *)0x6070060;
  }
  (*pcVar3)(dVar4);
LAB_0605e72e:
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E7AC) void f_0605E7AC(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x969;
  x022_camera_yaw_to(0x5a0000,0x1e);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1900000,0x4d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_balloon(0x14,8);
  x022_wait(0x14);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_follow(0x3f,1);
  x022_camera_yaw_to(0xff1f0000,0x3c);
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_balloon(0x3f,7);
  x022_wait(0x14);
  x022_actor_turn_to(0x3f,-0x4000);
  x022_wait(10);
  f_0605E434(0x3f);
  x022_actor_turn_to(0x3f,0x4000);
  x022_wait(10);
  f_0605E434(0x3f);
  x022_actor_turn_to(0x3f,0);
  x022_wait(10);
  f_0605E434(0x3f);
  iVar1 = x022_actor_get(0x3f);
  f_0605F1C4(iVar1);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,3);
  x022_wait(0x14);
  x022_actor_turn_to(0x3f,0x4000);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_set_speed(0x3f,0x30000,0x10000);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x71c;
  *(word *)(iVar1 + 2) = 0x7000;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x2900000,0x4300000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x2900000,0x3100000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_wait(10);
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x32);
  x022_actor_boing(0x14,2);
  x022_wait(0x14);
  x022_actor_balloon(0x14,8);
  x022_wait(0x14);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x002_flag_set(0x8d7);
  return;
}

ORIG(0x0605EA78) void f_0605EA78(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  
  iVar4 = 0;
  puVar2 = (undefined1 *)0x6063110;
  do {
    *puVar2 = 0;
    iVar4 = iVar4 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar4 < 0x10);
  s1st_debug_print(0x605ea68,0,0xf);
  s1st_debug_print_hex((int)*(short *)((*(volatile u32 *)0x0602A054) + 0x12),0,0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
  case 2:
  case 4:
  case 9:
    (*(volatile u8 *)0x06063110) = 1;
    (*(volatile u8 *)0x06063111) = 1;
    (*(volatile u8 *)0x06063114) = 1;
    (*(volatile u8 *)0x06063115) = 1;
    (*(volatile u8 *)0x06063118) = 1;
    (*(volatile u8 *)0x06063119) = 1;
    (*(volatile u8 *)0x0606311C) = 1;
    (*(volatile u8 *)0x0606311D) = 1;
    break;
  case 3:
    (*(volatile u8 *)0x06063116) = 1;
    (*(volatile u8 *)0x06063117) = 1;
    (*(volatile u8 *)0x0606311A) = 1;
    (*(volatile u8 *)0x0606311B) = 1;
    (*(volatile u8 *)0x0606311E) = 1;
    (*(volatile u8 *)0x0606311F) = 1;
    break;
  case 5:
  case 6:
  case 7:
  case 8:
    (*(volatile u8 *)0x06063112) = 1;
    (*(volatile u8 *)0x06063113) = 1;
    break;
  default:
    iVar4 = 0;
    puVar2 = (undefined1 *)0x6063110;
    do {
      *puVar2 = 1;
      iVar4 = iVar4 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar4 < 0x10);
  }
  (*(volatile s16 *)0x0606310C) = 4;
  (*(volatile s16 *)0x06063108) = 4;
  (*(volatile s16 *)0x0606310E) = -1;
  (*(volatile s16 *)0x0606310A) = -1;
  iVar4 = 0;
  do {
    iVar6 = 0;
    do {
      iVar5 = iVar4 * 4 + iVar6;
      pcVar7 = (char *)(iVar5 + 0x6063110);
      if (*pcVar7 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar6 < (*(volatile s16 *)0x06063108)) {
          (*(volatile s16 *)0x06063108) = (short)iVar6;
        }
        if ((short)(*(volatile s16 *)0x0606310A) < iVar6) {
          (*(volatile s16 *)0x0606310A) = (short)iVar6;
        }
        if (iVar4 < (*(volatile s16 *)0x0606310C)) {
          (*(volatile s16 *)0x0606310C) = (short)iVar4;
        }
        if ((short)(*(volatile s16 *)0x0606310E) < iVar4) {
          (*(volatile s16 *)0x0606310E) = (short)iVar4;
        }
        cVar3 = (char)iVar5 * '\x04' + -0x40;
      }
      iVar6 = iVar6 + 1;
      *pcVar7 = cVar3;
    } while (iVar6 < 4);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 4);
  if ((*(volatile s16 *)0x06063108) == 4) {
    (*(volatile s16 *)0x0606310C) = 0;
    (*(volatile s16 *)0x06063108) = 0;
    (*(volatile s16 *)0x0606310E) = 0x800;
    (*(volatile s16 *)0x0606310A) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06063108) = (*(volatile s16 *)0x06063108) * 0x200;
    (*(volatile s16 *)0x0606310A) = ((*(volatile s16 *)0x0606310A) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x0606310E);
    (*(volatile s16 *)0x0606310E) = (4 - (*(volatile s16 *)0x0606310C)) * 0x200;
    (*(volatile s16 *)0x0606310C) = sVar1 * 0x200;
    s1st_0CE84(0x6063110);
  }
  return;
}

