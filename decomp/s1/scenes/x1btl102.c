/* X1BTL102.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x006_light_set_level ((s32 (*)())0x06043D9C)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E258 ((s32 (*)())FN(0x0605E258))
#define f_0605E470 ((s32 (*)())FN(0x0605E470))
#define f_06060450 ((s32 (*)())FN(0x06060450))
#define f_06061EAC ((s32 (*)())FN(0x06061EAC))
undefined1 f_0605E344(int param_1);
undefined4 f_0605E360(int param_1);
void f_0605E714(void);
void f_0605E76C(void);
void f_0605E7A4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E8D0(void);
void f_0605E9B4(void);
undefined4 f_0605EB34(void);
undefined4 f_0605F86C(undefined4 param_1);
undefined4 f_0605FC5C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_06060310(void);
undefined4 f_06060360(void);
undefined4 f_060603B8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_06060504(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_060606F0(int param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_060608F0(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
int f_06061C9C(int param_1);
void f_06061D4C(int param_1,undefined2 *param_2,undefined2 param_3);

ORIG(0x0605E344) undefined1 f_0605E344(int param_1)
{
  if ((int)0xffe7ffff < *(int *)(param_1 + 0x10)) {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -0x4000;
    return 1;
  }
  return 0;
}

ORIG(0x0605E360) undefined4 f_0605E360(int param_1)
{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x10) + 0xa000;
  *(int *)(param_1 + 0x10) = iVar1;
  if (iVar1 < (int)0xffff0001) {
    return 1;
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  return 0;
}

ORIG(0x0605E714) void f_0605E714(void)
{
  if ((*(volatile s32 *)0x06065674) < (int)0x9800) {
    (*(volatile s32 *)0x06065674) = (*(volatile s32 *)0x06065674) + 0x480;
    (*(volatile u32 *)0x0606567C) = (*(volatile u32 *)0x0606567C) + 0x480;
  }
  (*(volatile s32 *)0x06065678) = (*(volatile s32 *)0x06065678) + 0x400;
  if ((int)0xffff < (*(volatile s32 *)0x06065678)) {
    s1st_task_remove(FN(0x0605E714));
  }
  return;
}

ORIG(0x0605E76C) void f_0605E76C(void)
{
  (*(volatile s32 *)0x06065678) = (*(volatile s32 *)0x06065678) + -0xc00;
  if ((*(volatile s32 *)0x06065678) < 1) {
    s1st_task_remove(FN(0x0605E76C));
    s1st_task_remove(FN(0x0605E5E8));
  }
  return;
}

ORIG(0x0605E7A4) void f_0605E7A4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int a1;
  int unaff_r12;
  int in_pr;
  
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF0) = 0x5f;
  a1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_white(0x5f,(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x006_light_set_level(0x10000);
  x002_flag_set(0x111);
  x012_cost_fill(1,a1,param_3,param_4);
  x002_flag_clear(0x111);
  *(undefined1 *)((*(volatile u32 *)0x06065660) + 0x5c) = 0;
  s1st_task_remove(FN(0x0605E3DC));
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_task_add(FN(0x0605E76C),0x100);
  return;
}

ORIG(0x0605E8D0) void f_0605E8D0(void)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  do {
    iVar2 = uVar3 * 0xc;
    *(dword *)(iVar2 + 0x6065684) = 0x4000000;
    iVar1 = (uVar3 + 1) * -0x50000;
    *(int *)(iVar2 + 0x6065688) = iVar1;
    *(dword *)(iVar2 + 0x606568c) = 0x2040000;
    *(dword *)(iVar2 + 0x6065564) = 0xc000;
    *(dword *)(iVar2 + 0x6065568) = 0x10000;
    *(dword *)(iVar2 + 0x606556c) = 0xc000;
    *(dword *)(iVar2 + 0x60656fc) = 0x3f00000;
    *(int *)(iVar2 + 0x6065700) = iVar1;
    *(dword *)(iVar2 + 0x6065704) = 0x1e40000;
    *(dword *)(iVar2 + 0x60655dc) = 0xc000;
    *(dword *)(iVar2 + 0x60655e0) = 0x10000;
    uVar3 = uVar3 + 1 & 0xff;
    *(dword *)(iVar2 + 0x60655e4) = 0xc000;
  } while (uVar3 < 10);
  (*(volatile u32 *)0x06065558) = f_06061C9C(0x606284c);
  s1st_task_add(FN(0x0605E860),0x100);
  (*(volatile u8 *)0x06065670) = 0;
  s1st_task_add(FN(0x0605E9B4),0x100);
  return;
}

ORIG(0x0605E9B4) void f_0605E9B4(void)
{
  dword *pdVar1;
  bool bVar2;
  dword *pdVar3;
  int iVar4;
  uint uVar5;
  
  bVar2 = false;
  uVar5 = 0;
  do {
    iVar4 = uVar5 * 0xc;
    pdVar3 = (dword *)(iVar4 + 0x6065684);
    if (*pdVar3 != 0x10000000) {
      s1st_15620();
      s1st_slTranslate(*pdVar3,*(int *)(iVar4 + 0x6065688),*(int *)(iVar4 + 0x606568c));
      s1st_slScale(*(int *)(iVar4 + 0x6065564),*(int *)(iVar4 + 0x6065568),
                   *(int *)(iVar4 + 0x606556c));
      s1st_slPutPolygon(0x606284c);
      s1st_15650();
      bVar2 = true;
    }
    if (*(dword *)(iVar4 + 0x6065688) != 0x10000000) {
      s1st_15620();
      s1st_slTranslate(*(int *)(iVar4 + 0x60656fc),*(int *)(iVar4 + 0x6065700),
                       *(int *)(iVar4 + 0x6065704));
      s1st_slScale(*(int *)(iVar4 + 0x60655dc),*(int *)(iVar4 + 0x60655e0),
                   *(int *)(iVar4 + 0x60655e4));
      s1st_slPutPolygon(0x606284c);
      s1st_15650();
      bVar2 = true;
    }
    pdVar1 = (dword *)(iVar4 + 0x6065700);
    *(dword *)(iVar4 + 0x6065688) = *(int *)(iVar4 + 0x6065688) + 0x10000;
    *pdVar1 = *pdVar1 + 0x10000;
    if ((*(volatile u8 *)0x06065670) < 0x2d) {
      if ((int)0xfffeffff < *(int *)(iVar4 + 0x6065688)) {
        *(dword *)(iVar4 + 0x6065688) = 0xffce0000;
      }
      if ((int)0xfffeffff < (int)*pdVar1) {
        *pdVar1 = 0xffce0000;
      }
    }
    else {
      if ((int)0xfffeffff < *(int *)(iVar4 + 0x6065688)) {
        *pdVar3 = 0x10000000;
        *(dword *)(iVar4 + 0x6065688) = 0xfffe0000;
        *(dword *)(iVar4 + 0x606568c) = 0x10000000;
      }
      if ((int)0xfffeffff < (int)*pdVar1) {
        *(dword *)(iVar4 + 0x60656fc) = 0x10000000;
        *pdVar1 = 0xfffe0000;
        *(dword *)(iVar4 + 0x6065704) = 0x10000000;
      }
    }
    if (uVar5 == 0) {
      (*(volatile u8 *)0x06065670) = (*(volatile u8 *)0x06065670) + 1;
    }
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 10);
  if (!bVar2) {
    s1st_task_remove(FN(0x0605E860));
    s1st_task_remove(FN(0x0605E9B4));
  }
  return;
}

/* The battle's opening cutscene (once: flag 0x411). Written again from the disassembly (6 Nov 2026): Ghidra's draft
 * dropped the arguments the original sets for X022's calls (cutscene_start's actor table: r4 held 1, a table read at
 * address 1 set event flag 2 and the battle stalled; boing's count, turn_to's angle, the port thunk's r5), and named
 * them as X012's exports (X022 shares 0x06070000). */
ORIG(0x0605EB34) undefined4 f_0605EB34(void)
{
  u8 *o;
  s16 *cam;
  s32 ang;    /* the camera's first angle as the cutscene starts (the original keeps it on the stack) */
  s16 back;   /* that angle - 0xAAA (r13) */

  if (x002_flag_test(0x411) == 0) {
    o = (u8 *)x002_get_unit_record(4);
    o[0x96] = 0;
    o[0x97] = 5;
    x007_map_reset(0);
    x022_load_char_sprites(0x6062aa0, 0x2d0000);
    ((s32 (*)())0x2431260)(0x437, 0x210000);
    x005_sprite_register_sheet(0x210000);
    x002_flag_set(0x131);
    x022_cutscene_start(0x6062860);   /* the cutscene's actor table (r4) */
    cam = (*(s16 *volatile *)0x0603CA80);
    cam[1] = 0;
    (*(s16 *volatile *)0x0603CA20)[1] = 0;
    ang = cam[0];
    cam[1] = 0x1555;
    (*(s16 *volatile *)0x0603CA20)[0] = cam[0];
    (*(s16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_camera_move(0x4000000, -1, 0x5900000, 0);
    x022_actor_set_anim(4, 7);
    x022_actor_set_anim(0x46, 5);
    x022_actor_set_anim(0x41, 0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
    x022_portrait_preload(1);
    x022_portrait_preload(0x3d);
    x022_portrait_preload(4);
    x022_actor_set_anim(0, 2);
    x022_actor_walk_to(0, 0x4000000, 0x5900000);
    x022_actor_set_anim(0x3d, 2);
    x022_actor_walk_to(0x3d, 0x3e00000, 0x5b00000);
    x022_actor_set_anim(1, 2);
    x022_actor_walk_to(1, 0x4200000, 0x5b00000);
    x022_actor_wait_move(1);
    x022_actor_set_anim(1, 1);
    x022_actor_set_anim(0, 1);
    x022_actor_set_anim(0x3d, 1);
    x022_actor_set_anim(1, 1);
    x022_wait(0xf);
    (*(volatile u32 *)0x06023B04) = 0x985;
    x022_say(-1, 0x80);
    x022_wait(10);
    x022_actor_boing(0, 1);
    x022_actor_boing(0x3d, 1);
    x022_actor_boing(1, 1);
    x022_wait(0xf);
    cam = (*(s16 *volatile *)0x0603CA80);
    *(s32 *)((u8 *)cam + 8) = 2;
    *(s32 *)((u8 *)cam + 12) = 2;
    cam[10] = 0x7fff;
    x022_camera_set_speed(0x20000, 0x10000);
    back = (s16)(ang - 0xaaa);
    cam = (*(s16 *volatile *)0x0603CA80);
    cam[0] = back;
    cam[1] = 0x6000;
    x022_camera_move(0x4020000, -1, 0x5080000, 1);
    x022_camera_wait();
    cam = (*(s16 *volatile *)0x0603CA80);
    *(s32 *)((u8 *)cam + 16) = 0xf;
    *(s32 *)((u8 *)cam + 4) = 0xfe800000;
    x022_camera_move(0x4020000, -1, 0x4880000, 1);
    x022_camera_wait();
    x022_wait(0x3c);
    x022_camera_set_speed(0x120000, 0x90000);
    cam = (*(s16 *volatile *)0x0603CA80);
    *(s32 *)((u8 *)cam + 16) = 3;
    *(s32 *)((u8 *)cam + 4) = 0xfe000000;
    cam[0] = (s16)ang;
    cam[1] = 0x1000;
    x022_camera_move(0x4000000, -1, 0x5700000, 1);
    x022_camera_wait();
    x022_wait(5);
    x022_actors_face_each_other(0x3d, 1);
    x022_wait(10);
    x022_actor_turn_to(0x3d, -0x8000);
    x022_actor_turn_to(1, -0x8000);
    x022_wait(10);
    x022_actor_turn_toward(1, 0);
    x022_wait(5);
    (*(volatile u32 *)0x06023B04) = 0x986;
    x022_say(1, 0x80);
    x022_wait(10);
    x022_actor_turn_to(1, -0x8000);
    x022_wait(10);
    x022_actor_set_anim(0x3d, 4);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x987;
    x022_say(0x3d, 0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d, 4);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    cam = (*(s16 *volatile *)0x0603CA80);
    cam[0] = back;
    cam[1] = 0x6000;
    x022_camera_move(0x4140000, -1, 0x55e0000, 1);
    x022_camera_wait();
    x022_camera_set_speed(0x20000, 0x10000);
    x022_camera_move(0x4000000, -1, 0x4100000, 1);
    f_06060450(0x3e, 0x420, 0x490);
    f_06060450(0x3f, 0x3f0, 0x450);
    f_06060450(0x40, 0x410, 0x410);
    x022_camera_wait();
    x022_camera_set_speed(0xa0000, 0x50000);
    x022_wait(0x1e);
    x022_actor_boing(4, 1);
    x022_wait(0x14);
    x022_actor_boing(4, 3);
    x022_wait(0x1e);
    x022_actor_set_anim(4, 5);
    x022_actor_wait_anim(4);
    x022_wait(0x1e);
    x022_actor_turn_toward(4, 0x3d);
    x022_wait(0x28);
    (*(volatile u32 *)0x06023B04) = 0x988;
    x022_say(4, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(4, 0x44);
    x022_wait(10);
    FUN_06070474(4, 0);               /* X022 95 actor_emote */
    x022_wait(10);
    x022_actor_boing(4, 2);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x989;
    x022_say(4, 0x80);
    x022_wait(10);
    x022_camera_set_speed(0x3c0000, 0x1e0000);
    o = (u8 *)x022_camera_obj();
    o[0x5d] = 0;
    cam = (*(s16 *volatile *)0x0603CA80);
    cam[0] = (s16)ang;
    cam[1] = 0x3111;
    x022_camera_follow(0x44, 1);
    x022_camera_wait();
    x022_wait(0x19);
    x022_actor_set_anim(4, 1);
    x022_actor_set_anim(0x45, 3);
    x022_actor_wait_anim(0x45);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x98a;
    x022_say(0x45, 0x80);
    x022_actor_walk_to(0x44, 0x4000000, 0x2500000);
    x022_actor_wait_move(0x44);
    x022_wait(5);
    o = (u8 *)x022_actor_get(0x42);
    o[0x62] = 0;
    x022_actor_walk_to(0x42, 0x4000000, 0x1f00000);
    x022_actor_wait_move(0x42);
    x022_wait(0x14);
    o = (u8 *)x022_actor_get(0x43);
    o[0x62] = 0;
    x022_actor_walk_to(0x43, 0x3f00000, 0x2100000);
    x022_actor_wait_move(0x43);
    x022_wait(5);
    x022_actor_turn_to(0x44, -0x6aab);
    x022_wait(10);
    x022_actor_boing(0x43, 2);
    x022_wait(0x14);
    x022_actor_walk_to(0x43, 0x3f00000, 0x2000000);
    x022_actor_wait_move(0x43);
    x022_wait(0x14);
    x022_actor_walk_to(0x43, 0x3f00000, 0x1f80000);
    x022_actor_wait_move(0x43);
    x022_wait(0x14);
    x022_actor_walk_to(0x43, 0x3f00000, 0x1f00000);
    x022_actor_wait_move(0x43);
    x022_wait(0x14);
    x022_actor_walk_to(0x43, 0x3f00000, 0x1e80000);
    x022_actor_wait_move(0x43);
    x022_wait(0x14);
    x022_actor_walk_to(0x43, 0x3f00000, 0x1e00000);
    x022_actor_wait_move(0x43);
    x022_wait(0x2d);
    x022_actor_boing(0x42, 2);
    x022_wait(10);
    x022_actor_turn_toward(0x44, 0x42);
    x022_wait(0xf);
    x022_actor_walk_to(0x42, 0x4000000, 0x2000000);
    x022_actor_wait_move(0x42);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x98b;
    x022_say(0x42, 0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x46, 6);
    x022_actor_wait_anim(0x46);
    x022_wait(10);
    x022_actor_turn_toward(0x45, 0x44);
    x022_wait(10);
    x022_actor_turn_toward(0x44, 0x45);
    x022_wait(0x14);
    x022_actor_set_anim(0x44, 3);
    x022_actor_wait_anim(0x44);
    x022_wait(0xf);
    x022_actor_set_anim(0x45, 3);
    x022_actor_wait_anim(0x45);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(0x45, 0x80);
    x022_wait(10);
    x022_actor_turn_to(0x45, -0x8000);
    x022_actor_turn_to(0x44, -0x8000);
    x022_wait(10);
    x022_actor_set_anim(0x45, 5);
    x005_obj_set_script((*(volatile u32 *)0x06065554), 0x60620a4);
    ((s32 (*)())f_0605E470)();
    x022_actor_run_script(0x45, 0x60621e8);
    x022_actor_wait_script(0x45);
    ((s32 (*)())0x2718428)(0x45, 1);
    x005_obj_set_script((*(volatile u32 *)0x06065554), 0x606215c);
    x022_actor_run_script(0x45, 0x60621fc);
    x022_wait(10);
    x022_actor_boing(0x46, 1);
    x022_wait(10);
    x022_actor_set_anim(0x46, 6);
    x022_actor_wait_anim(0x46);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x98d;
    x022_say(0x46, 0x80);
    x022_wait(10);
    FUN_06070474(0x45, 0);            /* X022 95 actor_emote */
    x022_actor_boing(0x45, 1);
    x022_actor_set_anim(0x45, 1);
    x022_wait(0xf);
    x022_actor_run_script(0x45, 0x60621fc);
    x022_actor_turn_toward(0x45, 0x46);
    x022_wait(0x1e);
    (*(volatile u32 *)0x06023B04) = 0x98e;
    x022_say(0x45, 0x80);
    x022_wait(0x1e);
    x022_actor_turn_to(0x45, -0x8000);
    x022_wait(5);
    (*(volatile u32 *)0x06023B04) = 0x98f;
    x022_say(0x45, 0x80);
    x022_wait(0x32);
    (*(volatile u32 *)0x06023B04) = 0x990;
    x022_say(0x41, 0x80);
    x022_wait(10);
    x022_actor_boing(0x42, 1);
    x022_wait(0x1e);
    (*(volatile u32 *)0x06023B04) = 0x991;
    x022_say(0x42, 0x80);
    x022_wait(0xf);
    x022_actors_face_each_other(0x44, 0x45);
    x022_wait(10);
    x022_actor_turn_toward(0x45, 0x41);
    x022_actor_turn_toward(0x44, 0x41);
    x022_wait(5);
    x022_camera_follow(0x41, 1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_set_anim(0x41, 2);
    x022_actor_turn_toward(4, 0x41);
    x022_wait(10);
    x022_actor_boing(0x41, 2);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x992;
    x022_say(0x41, 0x80);
    x022_actor_turn_to(0x45, -0x8000);
    x022_actor_turn_to(0x44, -0x8000);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x993;
    x022_say(0x45, 0x80);
    x022_wait(10);
    x022_actor_set_anim(0x45, 5);
    x022_actor_wait_anim(0x45);
    f_0605E8D0();
    x022_camera_follow(0x44, 1);
    ((s32 (*)())0x2718428)(0x42, 1);
    ((s32 (*)())0x2718428)(0x43, 1);
    s1st_sound_cmd(0x246);
    x022_wait(3);
    s1st_sound_cmd(0x246);
    x022_camera_wait();
    x022_wait(0xf);
    x022_actor_run_script(0x42, 0x6061fb4);
    x022_actor_run_script(0x43, 0x6061fb4);
    (*(volatile u32 *)0x06023B04) = 0x994;
    x022_say(0x42, 0x80);
    x022_actor_wait_script(0x43);
    x022_actor_set_pos(0x42, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x43, 0x10000000, 0x10000000);
    ((s32 (*)())0x2718428)(0x45, 0);
    x005_obj_set_script((*(volatile u32 *)0x06065554), 0x6062180);
    ((s32 (*)())f_0605E7A4)();
    x022_actor_run_script(0x45, 0x6062294);
    x022_actor_wait_script(0x45);
    x022_actor_set_anim(0x45, 1);
    (*(volatile u32 *)0x06023B04) = 0x995;
    x022_say(0x41, 0x80);
    x022_portrait_preload(0x44);
    (*(volatile u32 *)0x06023B04) = 0x996;
    x022_say(0x3d, 0x80);
    x022_wait(0xf);
    x022_actor_boing(0x44, 1);
    x022_actor_boing(0x45, 1);
    x022_wait(10);
    x022_actor_turn_toward(0x44, 0x45);
    x022_actor_turn_toward(0x45, 0x44);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x997;
    x022_say(0x44, 0x80);
    x022_wait(10);
    x022_actor_set_anim(0x45, 3);
    x022_actor_wait_anim(0x45);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x998;
    x022_say(0x45, 0x80);
    x022_actor_turn_to(0x44, 0);
    x022_actor_turn_to(0x45, 0);
    x022_wait(0x1e);
    x022_actor_set_anim(0x44, 4);
    x022_actor_wait_anim(0x44);
    (*(volatile u32 *)0x06023B04) = 0x999;
    x022_say(0x44, 0x80);
    x022_wait(0x1e);
    (*(volatile u32 *)0x06023B04) = 0x99a;
    x022_say(4, 0x80);
    x022_actor_turn_toward(4, 0x44);
    x022_wait(0x14);
    x022_actor_boing(0x44, 1);
    x022_actor_boing(0x45, 1);
    x022_wait(10);
    x022_camera_follow(4, 1);
    x022_camera_wait();
    x022_wait(5);
    (*(volatile u32 *)0x06023B04) = 0x99b;
    x022_say(4, 0x80);
    x022_wait(0x14);
    x022_camera_follow(0x44, 1);
    x022_camera_wait();
    x022_wait(0xf);
    x022_actor_turn_toward(0x44, 0x45);
    x022_actor_turn_toward(0x45, 0x44);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x99c;
    x022_say(0x44, 0x80);
    x022_actor_set_anim(0x45, 3);
    x022_actor_wait_anim(0x45);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x99d;
    x022_say(0x45, 0x80);
    x022_wait(0xf);
    x022_actor_set_anim(0x44, 3);
    x022_actor_wait_anim(0x44);
    x022_actor_set_anim(0x45, 3);
    x022_actor_wait_anim(0x45);
    x022_wait(10);
    x022_actor_turn_to(0x44, 0);
    x022_actor_turn_to(0x45, 0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x99e;
    x022_say(0x3d, 0x80);
    x022_actor_turn_toward(0, 0x3d);
    x022_actor_turn_toward(1, 0x3d);
    x022_wait(10);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1555;
    x022_camera_move(0x4000000, -1, 0x5500000, 1);
    x022_camera_wait();
    x022_wait(0xf);
    x022_actor_set_anim(0x3d, 4);
    x022_actor_wait_anim(0x3d);
    x022_portrait_preload(1);
    (*(volatile u32 *)0x06023B04) = 0x99f;
    x022_say(0x3d, 0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d, 2);
    x022_actor_walk_to(0x3d, 0x3e00000, 0x5700000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d, 1);
    x022_wait(0xf);
    x022_actor_boing(0x3d, 2);
    x022_wait(0x14);
    x022_actor_boing(0, 1);
    FUN_06070474(0, 0);               /* X022 95 actor_emote */
    x022_actor_boing(1, 1);
    FUN_06070474(1, 0);
    x022_wait(10);
    x022_actors_face_each_other(0, 1);
    x022_wait(0xf);
    x022_actor_turn_toward(1, 0x3d);
    x022_actor_turn_toward(0, 0x3d);
    x022_wait(0x1e);
    x022_actor_set_anim(1, 4);
    x022_actor_wait_anim(1);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x022_say(1, 0x80);
    x022_wait(0x14);
    x022_actor_boing(0x3d, 1);
    x022_wait(0xf);
    x022_actor_turn_toward(0x3d, 0);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    x022_say(0x3d, 0x80);
    ((s32 (*)())0x2431250)(0x153, 0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    if (x002_flag_test(0x131) != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
    x002_flag_set(0x411);
  }
  return 0;
}

ORIG(0x0605F86C) undefined4 f_0605F86C(undefined4 param_1)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int a3;
  int unaff_r14;
  int a1;
  int in_pr;
  
  (*(volatile u32 *)0x06065774) = param_1;
  iVar1 = x002_flag_test(0x416);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x114), iVar1 != 0)) {
    iVar1 = x002_flag_test(0x417);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      iVar1 = 1;
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
      x012_ai_return_home_ex(0x4000000,-1,0x2800000,1);
      x012_occ_clear();
      x012_AI(0x8a,0x4100000,0x1b00000,iVar1);
      x012_AI(0x8c,0x3d00000,0x2700000,iVar1);
      dVar3 = 0x2900000;
      x012_AI(0x8b,0x3d00000,0x2900000,iVar1);
      dVar2 = 0x3f00000;
      x012_AI(0x8d,0x3f00000,0x2900000,iVar1);
      x012_cost_fill(8,dVar2,dVar3,iVar1);
      x012_AI(0x8c,0x3d00000,0x2500000,iVar1);
      x012_AI(0x8b,0x3d00000,0x2700000,iVar1);
      x012_AI(0x8d,0x3d00000,0x2900000,iVar1);
      x012_unit_slot_flags(0x8d);
      x012_AI(0x8c,0x3d00000,0x1f00000,iVar1);
      x012_AI(0x8b,0x3d00000,0x2100000,iVar1);
      x012_AI(0x8d,0x3d00000,0x2300000,iVar1);
      x012_unit_slot_flags(0x8d);
      x012_AI(0x8c,0x3f00000,0x1f00000,iVar1);
      x012_AI(0x8b,0x3d00000,0x1f00000,iVar1);
      x012_AI(0x8d,0x3d00000,0x2100000,iVar1);
      x012_unit_slot_flags(0x8d);
      x012_AI(0x8c,0x4100000,0x1f00000,iVar1);
      x012_AI(0x8b,0x3f00000,0x1f00000,iVar1);
      x012_AI(0x8d,0x3d00000,0x1f00000,iVar1);
      x012_unit_slot_flags(0x8d);
      x012_unit_slot_param(0x8a,-0x8000);
      x012_unit_slot_param(0x8c,-0x8000);
      x012_unit_slot_param(0x8b,-0x8000);
      x012_unit_slot_param(0x8d,-0x8000);
      FUN_06070480(0x8a);
      FUN_06070480(0x8c);
      FUN_06070480(0x8b);
      FUN_06070480(0x8d);
      x002_flag_set(0x417);
      x002_cutscene_end();
    }
    else {
      x002_cutscene_begin();
      dVar2 = 0x2800000;
      a3 = 1;
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
      x012_ai_return_home_ex(0x4000000,-1,0x2800000,1);
      x012_occ_clear();
      iVar1 = 0;
      x012_unit_slot_param(0x8a,0x0);
      x012_cost_fill(10,iVar1,dVar2,a3);
      (*(volatile u32 *)0x06023B04) = 0x9ae;
      a1 = 0x80;
      iVar1 = a1;
      x012_e19(0x8a,0x80,dVar2,a3);
      x012_cost_fill(5,iVar1,dVar2,a3);
      iVar1 = -0x8000;
      x012_unit_slot_param(0x8a,-0x8000);
      x012_cost_fill(10,iVar1,dVar2,a3);
      dVar3 = 0xb00000;
      dVar2 = 0x4100000;
      x012_AI(0x8a,0x4100000,0xb00000,a3);
      x012_cost_fill(0x1e,dVar2,dVar3,a3);
      iVar1 = 0;
      FUN_06070474(0x8b, 0x0);
      x012_cost_fill(0xf,iVar1,dVar3,a3);
      iVar1 = 2;
      x012_unit_has_held_triggers(0x8b, 0x2);
      x012_cost_fill(10,iVar1,dVar3,a3);
      (*(volatile u32 *)0x06023B04) = 0x9af;
      iVar1 = a1;
      x012_e19(0x8b,0x80,dVar3,a3);
      x012_cost_fill(5,iVar1,dVar3,a3);
      iVar1 = 2;
      x012_unit_has_held_triggers(0x8b, 0x2);
      x012_cost_fill(10,iVar1,dVar3,a3);
      iVar1 = 3;
      x012_e36(0x8b,3);
      x012_unit_set_ai_mode(0x8b,iVar1);
      (*(volatile u32 *)0x06023B04) = 0x9b0;
      x012_e19(0x8b,0x80,dVar3,a3);
      x012_cost_fill(0xf,a1,dVar3,a3);
      x012_AI(0x8c,0x4100000,0xb00000,a3);
      x012_AI(0x8b,0x3f00000,0xb00000,a3);
      dVar2 = 0x3d00000;
      dVar3 = 0xb00000;
      x012_AI(0x8d,0x3d00000,0xb00000,a3);
      x012_cost_fill(0x3c,dVar2,dVar3,a3);
      dVar2 = 0x10000000;
      x012_ai_strategy_item(0x8a,0x10000000,0x10000000,a3);
      x012_ai_strategy_item(0x8c,0x10000000,0x10000000,a3);
      x012_ai_strategy_item(0x8b,0x10000000,0x10000000,a3);
      x012_ai_strategy_item(0x8d,0x10000000,0x10000000,a3);
      FUN_06070480(0x8a);
      FUN_06070480(0x8c);
      FUN_06070480(0x8b);
      FUN_06070480(0x8d);
      x007_unit_obj_replace(0x8a,dVar2);
      iVar1 = x002_get_unit_record(0x8a);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x8a);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x007_unit_obj_replace(0x8c,dVar2);
      iVar1 = x002_get_unit_record(0x8c);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x8c);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x007_unit_obj_replace(0x8b,dVar2);
      iVar1 = x002_get_unit_record(0x8b);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x8b);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x007_unit_obj_replace(0x8d,dVar2);
      iVar1 = x002_get_unit_record(0x8d);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x8d);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x002_cutscene_end();
      x002_flag_set(0x416);
    }
  }
  return 0;
}

ORIG(0x0605FC5C) undefined4 f_0605FC5C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int unaff_r9;
  int in_pr;
  
  f_06061EAC();
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x8e);
    if (*(short *)(iVar1 + 0x82) < 1) {
      x002_cutscene_begin();
      x012_ai_strategy_magic(0x8e,1,param_3,param_4);
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x9a2;
      x012_e19(0x8e,0x80,param_3,param_4);
      x002_cutscene_end();
      x002_flag_set(0x412);
    }
  }
  iVar1 = x002_flag_test(0x413);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(4);
    if (*(short *)(iVar1 + 0x82) < 1) {
      x002_cutscene_begin();
      x012_ai_strategy_magic(4,1,param_3,param_4);
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x9a3;
      x012_e19(4,0x80,param_3,param_4);
      x002_cutscene_end();
      x002_flag_set(0x413);
    }
  }
  iVar1 = f_0605E258();
  if (iVar1 != 0) {
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    *(undefined2 *)(iVar1 + 0x82) = 0;
  }
  return 0;
}

ORIG(0x06060310) undefined4 f_06060310(void)
{
  x002_flag_clear(0x412);
  x002_flag_clear(0x413);
  x002_flag_clear(0x414);
  x002_flag_clear(0x415);
  x002_flag_clear(0x416);
  x002_flag_clear(0x417);
  x002_force_set(4,0);
  return 0;
}

ORIG(0x06060360) undefined4 f_06060360(void)
{
  x002_flag_clear(0x412);
  x002_flag_clear(0x413);
  x002_flag_clear(0x414);
  x002_flag_clear(0x415);
  x002_flag_clear(0x416);
  x002_flag_clear(0x417);
  x002_force_set(4,0);
  return 0;
}

ORIG(0x060603B8) undefined4 f_060603B8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x412);
  if (((iVar1 == 0) && (iVar1 = x002_flag_test(0x414), iVar1 == 0)) ||
     ((iVar1 = x002_flag_test(0x413), iVar1 == 0 && (iVar1 = x002_flag_test(0x10), iVar1 == 0)))) {
    iVar1 = x002_flag_test(0x202);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9b9;
      goto LAB_06060404;
    }
  }
  (*(volatile u32 *)0x06023B04) = 0x9ba;
LAB_06060404:
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x06060504) int f_06060504(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword a1;
  int a2;
  int a3;
  int a1_00;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x415);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(4);
    *(undefined1 *)(iVar1 + 0x96) = 1;
    *(undefined1 *)(iVar1 + 0x97) = 0;
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x96) = 1;
    *(undefined1 *)(iVar1 + 0x97) = 0;
    (*(volatile u16 *)0x060654CC) = 4;
    (*(volatile u16 *)0x060654CE) = 1;
    (*(volatile u16 *)0x060654D0) = 0xffff;
    x002_cutscene_begin();
    x012_range_from_cost(0x60654cc,0x2d0000);
    x012_ai_strategy_magic(4,1,param_3,param_4);
    x012_occ_clear();
    a3 = 0;
    a2 = -1;
    x012_ai_return_home_ex(-1,-1,-1,0);
    iVar1 = (*(volatile u32 *)0x06065774);
    x012_unit_set_trigger_mask(4,(*(volatile u32 *)0x06065774));
    x012_cost_fill(0x14,iVar1,a2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9a7;
    a1_00 = 0x80;
    x012_e19(4,0x80,a2,a3);
    a1 = 0x6064484;
    x012_path_dirs(4,0x6064484,a2,a3);
    x012_ai_return_home(4,a1,a2,a3);
    x012_cost_fill(10,a1,a2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9a8;
    iVar1 = a1_00;
    x012_e19(4,0x80,a2,a3);
    x012_cost_fill(5,iVar1,a2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9a9;
    iVar1 = a1_00;
    x012_e19(0x3c,0x80,a2,a3);
    x012_cost_fill(5,iVar1,a2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9aa;
    iVar1 = a1_00;
    x012_e19(4,0x80,a2,a3);
    x012_cost_fill(5,iVar1,a2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9b3;
    iVar1 = a1_00;
    x012_e19(0,0x80,a2,a3);
    x012_cost_fill(10,iVar1,a2,a3);
    s1st_load_wait();
    iVar1 = x012_unit_path_to(4,iVar1,a2,a3);
    x005_obj_set_sprite(iVar1,-1);
    iVar1 = 3;
    x012_e36(4,3);
    x012_unit_set_ai_mode(4,iVar1);
    x012_cost_fill(5,iVar1,a2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9ab;
    x012_e19(4,0x80,a2,a3);
    x012_cost_fill(5,a1_00,a2,a3);
    (*(code *)0x27180e0)(4,1);
    iVar1 = x002_get_unit_record(4);
    *(undefined1 *)(iVar1 + 0x96) = 0;
    (*(volatile u32 *)0x06023B04) = 0x9ad;
    x012_e19(4,0x80,a2,a3);
    (*(code *)0x2718184)(4);
    x002_scene_load_files(99);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x415);
  }
  return iVar1;
}

ORIG(0x060606F0) int f_060606F0(int param_1,undefined4 param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 060120D8=0,0602A330=0,0602A33C=0,06070000=0,06070030=0,060700E4=0,06070150=0x60e0000,0607018C=0,06070198=0,060701B0=0,060701BC=0,060701E0=0,060701F8=0,06070210=0,0607024C=0,0607027C=0,06070288=0,06070480=0 --nargs 060120D8=0,0602A330=0,0602A33C=0,06070000=1,06070030=2,060700E4=2,06070150=1,0607018C=3,06070198=1,060701B0=2,060701BC=1,060701E0=2,060701F8=2,06070210=2,0607024C=2,0607027C=4,06070288=0,06070480=1,060550BC=1,02718184=1 --stub-captured */
  /* scene_test's automatic stubs, with x007_unit_obj_replace (0x060550BC) compared by the unit alone: its object
   * argument is the r5 the original leaves from X022's wait(60), 3 (below), which the stubbed wait can't produce;
   * the port's hook 0x02718184 reads r4 alone (its r5 is that 3 again) */
  int iVar1;
  int a2;
  dword a2_00;
  int a3;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x414);
  if (iVar1 == 0) {
    (*(volatile u16 *)0x060654D4) = (undefined2)param_1;
    (*(volatile u16 *)0x060654D6) = 1;
    (*(volatile u16 *)0x060654D8) = 0xffff;
    x002_cutscene_begin();
    x012_range_from_cost(0x60654d4,0x2d0000);
    x012_ai_strategy_magic(0x8e,1,param_3,param_4);
    x012_occ_clear();
    a3 = 0;
    a2 = -1;
    x012_ai_return_home_ex(-1,-1,-1,0);
    iVar1 = param_1;
    x012_unit_set_trigger_mask(0x8e,param_1);
    x012_cost_fill(0xf,iVar1,a2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    iVar1 = 0x80;
    x012_e19(0x8e,0x80,a2,a3);
    s1st_load_wait();
    iVar1 = x012_unit_path_to(param_1,iVar1,a2,a3);
    x005_obj_set_sprite(iVar1,-1);
    iVar1 = 3;
    x012_e36(param_1,3);
    x012_unit_set_ai_mode(param_1,iVar1);
    iVar1 = 3;
    x012_e36(0x8e,3);
    x012_unit_set_ai_mode(0x8e,iVar1);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = -0x8000;
    x012_unit_slot_param(0x8e,-0x8000);
    x012_cost_fill(10,iVar1,a2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    iVar1 = 0x80;
    x012_e19(0x8e,0x80,a2,a3);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x8e, 0x1);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = param_1;
    x012_unit_set_trigger_mask(0x8e,param_1);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = 3;
    x012_e36(0x8e,3);
    x012_unit_set_ai_mode(0x8e,iVar1);
    (*(volatile u32 *)0x06023B04) = 0x9a6;
    iVar1 = 0x80;
    x012_e19(0x8e,0x80,a2,a3);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = 0;
    x012_unit_slot_param(0x8e,0x0);
    x012_cost_fill(10,iVar1,a2,a3);
    x012_e36(0x8e,2);
    a2_00 = 0x7300000;
    x012_AI(0x8e,0x4000000,0x7300000,a3);
    x012_unit_slot_flags(0x8e);
    iVar1 = 1;
    x012_e36(0x8e,1);
    x012_cost_fill(0x3c,iVar1,a2_00,a3);
    FUN_06070480(0x8e);
    /* the original sets no r5 here: it passes what X022's wait(60) left, which is 1ST's frame wait's 3 (0x0601139E,
     * the delay slot on its path with the debug display off 0x06023AC2; X022 0x0607053C waits unless 0x06023AF8 is
     * set, and it and unit_sync_grid 0x06071A10 with its callees leave r5 alone). The unit is taken off the field
     * right after, so the object is never used (11 Nov 2026: Ghidra's 1, the value r5 had before the wait) */
    x007_unit_obj_replace(0x8e,3);
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x98) = 0;
    (*(code *)0x2718184)(param_1);
    x002_scene_load_files(99);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x414);
  }
  return iVar1;
}

ORIG(0x060608F0) undefined4 f_060608F0(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  switch(param_1) {
  case 0x83:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 2) {
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
    break;
  case 0x84:
  case 0x85:
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\0') goto switchD_06060908_caseD_8a;
    break;
  case 0x8a:
  case 0x8b:
  case 0x8c:
  case 0x8d:
switchD_06060908_caseD_8a:
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    return 1;
  }
  return 0;
}

ORIG(0x06061C9C) int f_06061C9C(int param_1)
{
  short sVar1;
  int iVar2;
  word *pwVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  ushort *puVar7;
  int iVar8;
  
  iVar8 = *(int *)(param_1 + 0xc);
  iVar2 = iVar8;
  if (iVar8 < 0) {
    iVar2 = iVar8 + 7;
  }
  pwVar3 = (word *)0x60b0000;
  iVar4 = 0;
  if (0 < iVar8 << 2) {
    do {
      *pwVar3 = 0x4210;
      iVar4 = iVar4 + 1;
      pwVar3 = pwVar3 + 1;
    } while (iVar4 < iVar8 << 2);
  }
  iVar4 = s1st_vdp1_slot_find_free();
  iVar2 = s1st_vdp1_slot_alloc(iVar4,8,((iVar2 >> 3) + 1) * 8,2,0x60b0000,-1);
  iVar4 = iVar2 + 0xda400000;
  if (iVar4 < 0) {
    iVar4 = iVar2 + -0x25bffff9;
  }
  iVar5 = 0;
  if (0 < iVar8) {
    psVar6 = (short *)(*(int *)(param_1 + 0x10) + 8);
    puVar7 = (ushort *)(*(int *)(param_1 + 0x10) + 4);
    do {
      sVar1 = (short)iVar5;
      iVar5 = iVar5 + 1;
      *puVar7 = *puVar7 | 4;
      *psVar6 = (short)(iVar4 >> 3) + sVar1;
      psVar6 = psVar6 + 6;
      puVar7 = puVar7 + 6;
    } while (iVar5 < iVar8);
  }
  return iVar2;
}

ORIG(0x06061D4C) void f_06061D4C(int param_1,undefined2 *param_2,undefined2 param_3)
{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0xc);
  iVar1 = 0;
  if (0 < iVar2) {
    do {
      *param_2 = param_3;
      iVar1 = iVar1 + 1;
      param_2 = param_2 + 1;
    } while (iVar1 < iVar2);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_06061400 ((s32 (*)())FN(0x06061400))
#define f_06061480 ((s32 (*)())FN(0x06061480))
#define f_06061828 ((s32 (*)())FN(0x06061828))
void f_06060A2C(void);
int f_06061B80(int param_1,int param_2,int param_3);

ORIG(0x06060A2C) void f_06060A2C(void)
{
  (*(byte *volatile *)0x06065790) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06065790) & 2) == 0) {
    (*(volatile u32 *)0x06065788) = 0x29210c;
    (*(volatile u16 *)0x06065784) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06065788) = 0x60a000c;
    (*(volatile u16 *)0x06065784) = (*(volatile s16 *)0x060A0008);
  }
  f_06061400();
  f_06061480(0x6063f5c);
  f_06061828(0xc4,0xc0000);
  x006_set_hooks(0x6063f7c);
  (*(volatile u32 *)0x06065554) = ((s32 (*)())f_06061B80)(0x18,0x18,0x60648a4,(*(volatile u32 *)0x0606578C));
  return;
}

ORIG(0x06061B80) int f_06061B80(int param_1,int param_2,int param_3)
{
  int iVar1;
  int a0;
  word *pwVar2;
  int iVar3;
  undefined2 *puVar4;
  short *psVar5;
  
  pwVar2 = (word *)0x60b0000;
  iVar3 = 0;
  do {
    *pwVar2 = 0x4210;
    iVar3 = iVar3 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar3 < 0x10);
  iVar3 = s1st_vdp1_slot_find_free();
  iVar3 = s1st_vdp1_slot_alloc(iVar3,8,8,2,0x60b0000,-1);
  iVar1 = iVar3 + 0xda400000;
  if (iVar1 < 0) {
    iVar1 = iVar3 + -0x25bffff9;
  }
  s1st_decompress(param_3,0x60b0000);
  iVar3 = 0;
  psVar5 = &(*(volatile u16 *)0x06064058);
  puVar4 = &(*(volatile u16 *)0x06064052);
  do {
    a0 = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(a0,param_1,param_2,1,param_1 * param_2 * iVar3 * 2 + 0x60b0000,0);
    *puVar4 = (short)a0;
    *psVar5 = (short)(iVar1 >> 3) + (short)iVar3;
    psVar5 = psVar5 + 6;
    puVar4 = puVar4 + 6;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 4);
  iVar3 = x005_obj_alloc();
  if (iVar3 != 0) {
    *(dword *)(iVar3 + 0x18) = 0x100000;
    *(undefined1 *)(iVar3 + 0x5c) = 2;
    *(dword *)(iVar3 + 0x58) = 0x6064080;
    x005_obj_set_script(iVar3,0x6064094);
  }
  return iVar3;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x006_map_model_new ((s32 (*)())0x06043D3C)
#define f_06061F68 ((s32 (*)())FN(0x06061F68))
#undef f_0605E470
void f_0605E384(int param_1,int param_2,int param_3,int param_4);
void f_0605E3DC(void);
void f_0605E470(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E5E8(void);
void f_0605E860(void);
undefined4 f_0605FDC4(void);

ORIG(0x0605E384) void f_0605E384(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  uint uVar2;


  
  iVar1 = x012_unit_path_to(0x45,param_2,param_3,param_4);
  uVar2 = s1st_cos((int)(*(volatile s16 *)0x06062564));
  *(dword *)(param_1 + 0x1c) = ((int)(((uVar2 & 0x80000000) != 0) + uVar2) >> 1) + 0x10000;
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(iVar1 + 0xc);
  *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(iVar1 + 0x14);
  (*(volatile s16 *)0x06062564) = (*(volatile s16 *)0x06062564) + 0x888;
  return;
}

ORIG(0x0605E3DC) void f_0605E3DC(void)
{
  int iVar1;
  int lo;
  int hi;
  uint col;

  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060654C6));
  lo = (s16)(iVar1 / 0x2000 + 0x16);
  iVar1 = s1st_sin((int)(*(volatile s16 *)0x060654C6));
  hi = iVar1 / 0x2000 + 0x16;
  col = (hi & 0x1f) << 10;
  col |= 0x3e0;
  col |= lo & 0x1f;
  (*(volatile u16 *)0x060654C4) = col;
  ((s32 (*)())f_06061D4C)(0x6062550,(*(volatile u32 *)0x06065680),col);
  (*(volatile s16 *)0x060654C6) = (*(volatile s16 *)0x060654C6) + 0xb60;
  return;
}

ORIG(0x0605E470) void f_0605E470(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword a1;
  int a2;


  
  (*(volatile u32 *)0x06065664) = 0x3e00000;
  (*(volatile u32 *)0x06065668) = 0xfffa0000;
  (*(volatile u32 *)0x0606566C) = 0x2700000;
  (*(volatile u16 *)0x06065654) = 0;
  (*(volatile u16 *)0x06065656) = 0;
  (*(volatile u16 *)0x06065658) = 0;
  (*(volatile u32 *)0x06065674) = 0;
  (*(volatile u32 *)0x06065678) = 0;
  (*(volatile u32 *)0x0606567C) = 0;
  (*(volatile u32 *)0x0606565C) = 0;
  (*(volatile u32 *)0x06065778) = 0xc;
  (*(volatile u32 *)0x06023AF4) = 8;
  a1 = 8;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),8);
  s1st_fade_wait();
  iVar1 = 0;
  do {
    *(undefined1 *)(iVar1 + 0x60b9000) = 0xff;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1000);
  (*(volatile u32 *)0x06065660) = x006_map_model_new(0x63f8);
  if ((*(volatile u32 *)0x06065660) != 0) {
    a1 = 0x6062568;
    x005_obj_set_script((*(volatile u32 *)0x06065660),0x6062568);
  }
  (*(volatile u32 *)0x06065680) = f_06061C9C(0x6062550);
  x006_light_set_level(0x9999);
  x002_flag_set(0x111);
  x012_cost_fill(1);
  x002_flag_clear(0x111);
  iVar1 = 0x100;
  s1st_task_add(FN(0x0605E3DC),0x100);
  (*(volatile u32 *)0x06023AF4) = 0x10;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x10);
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF0) = 0x70010;
  a2 = -0x80;
  x012_unit_clear_status(-0x80, -0x80, -0x80);
  s1st_fade_wait();
  s1st_task_add(FN(0x0605E5E8),0x100);
  s1st_task_add(FN(0x0605E714),0x100);
  x012_cost_fill(4);
  return;
}

ORIG(0x0605E5E8) void f_0605E5E8(void)
{
  int iVar1;
  int *piVar3;
  int *piVar4;
  int iVar5;

  piVar3 = (int *)0x606565c;
  piVar4 = (int *)0x6065778;
  iVar5 = (*(volatile s32 *)0x0606565C);
  *(volatile s16 *)0x06065656 = (iVar5 << 16) / 360;
  iVar1 = *piVar4;
  if (iVar1 < 100) {
    *piVar3 = iVar5 - iVar1;
    *piVar4 = iVar1 + 1;
    if (iVar1 + 1 < 0xe) goto LAB_0605e646;
    iVar1 = iVar1 + 0x65;
  }
  else {
    *piVar3 = (iVar5 + 100) - iVar1;
    *piVar4 = iVar1 + -1;
    if (0x6e < iVar1 + -1) goto LAB_0605e646;
    iVar1 = iVar1 + -0x65;
  }
  *piVar4 = iVar1;
LAB_0605e646:
  if ((*(volatile s32 *)0x0606565C) < -0x167) {
    (*(volatile s32 *)0x0606565C) = (*(volatile s32 *)0x0606565C) + 0x168;
  }
  s1st_15620();
  s1st_slTranslate((*(volatile u32 *)0x06065664),(*(volatile u32 *)0x06065668),(*(volatile u32 *)0x0606566C));
  if ((*(volatile s16 *)0x06065658) != 0) {
    s1st_09B54((int)(*(volatile s16 *)0x06065658));
  }
  if ((*(volatile s16 *)0x06065656) != 0) {
    s1st_09ADC((int)(*(volatile s16 *)0x06065656));
  }
  if ((*(volatile s16 *)0x06065654) != 0) {
    s1st_09B54((int)(*(volatile s16 *)0x06065654));
  }
  s1st_slScale((*(volatile u32 *)0x06065674),(*(volatile u32 *)0x06065678),(*(volatile u32 *)0x0606567C));
  s1st_15620();
  s1st_slPutPolygon(0x6062550);
  s1st_15650();
  s1st_15650();
  return;
}

ORIG(0x0605E860) void f_0605E860(void)
{
  int iVar1;
  uint uVar2;
  uint uVar3;

  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060654CA));
  uVar2 = iVar1 / 0x2000 + 0x16U & 0x1f;
  uVar3 = (ushort)(uVar2 << 10) | (ushort)(uVar2 << 5) | (ushort)uVar2;
  (*(volatile u16 *)0x060654C8) = uVar3;
  ((s32 (*)())f_06061D4C)(0x6062550,(*(volatile u32 *)0x06065558),uVar3);
  (*(volatile s16 *)0x060654CA) = (*(volatile s16 *)0x060654CA) + 0x1111;
  return;
}

ORIG(0x0605FDC4) undefined4 f_0605FDC4(void)
{
  u32 pipe_frame[28];   /* add #-112,r15: the actor table (0x00..0x5F), the sprite list (0x60..0x69) and the camera pointer (0x6C) */
  /* funcdiff: --steps 2000000 --stub 06070000=0,06070030=0,06070060=0,060700E4=0,06070150=0x60e0000,06070168=0,06070180=0,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701BC=0,060701E0=0,060701F8=0,06070210=0,0607024C=0,0607027C=0,06070288=0,027180E0=0 --nargs 06070000=1,06070030=2,06070060=1,060700E4=2,06070150=1,06070168=2,06070180=1,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701BC=1,060701E0=2,060701F8=2,06070210=2,0607024C=2,0607027C=4,06070288=0,027180E0=2 */
  /* the cutscene exports (X022 in the field, called with their real argument counts) and the overlay call answer 0, the actor lookup answers a scratch record, so the grid runs the whole cutscene to its return and compares every call's arguments */
  s32 z;
  u32 base;

  f_06061F68((u8 *)pipe_frame, 0x605fd64, 8);
  (*(u16 *)((u8 *)pipe_frame + 0x60)) = 0;
  (*(u16 *)((u8 *)pipe_frame + 0x62)) = 1;
  (*(u16 *)((u8 *)pipe_frame + 0x64)) = 1;
  (*(u16 *)((u8 *)pipe_frame + 0x66)) = 1;
  (*(u16 *)((u8 *)pipe_frame + 0x68)) = 0xffff;
  x002_cutscene_begin();
  if (x002_flag_test(0x412) == 0 && x002_flag_test(0x414) == 0) {
    z = *(s32 *)(x022_actor_get(0x8e) + 0x14);
    x022_camera_move(*(s32 *)(x022_actor_get(0x8e) + 0xc), -1, z, 1);
    x022_camera_wait();
    x022_actor_turn_to(0x8e, -0x8000);
    x022_wait(0xf);
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    x022_say(0x8e, 0x80);
    x022_wait(10);
    x022_actor_boing(0x8e, 1);
    x022_wait(10);
    x022_actor_turn_toward(0x8e, 0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x9a6;
    x022_say(0x8e, 0x80);
    x022_wait(10);
    x022_actor_turn_to(0x8e, 0);
    x022_wait(10);
    x022_actor_set_anim(0x8e, 2);
    x022_actor_walk_to(0x8e, 0x4000000, 0x7300000);
    x022_actor_wait_move(0x8e);
    x022_actor_set_anim(0x8e, 1);
  }
  if (x002_flag_test(0x413) == 0 && x002_flag_test(0x415) == 0) {
    x022_camera_follow(4, 1);
    x022_camera_wait();
    x022_actor_turn_toward(4, 0);
    x022_wait(0x14);
    x022_actor_run_script(4, 0x6064484);
    x022_actor_wait_script(4);
    x022_wait(10);
    base = 0x9a8;
    (*(volatile u32 *)0x06023B04) = base;
    x022_say(4, 0x80);
    x022_wait(5);
    (*(volatile u32 *)0x06023B04) = base + 1;
    x022_say(0x3c, 0x80);
    x022_wait(5);
    (*(volatile u32 *)0x06023B04) = base + 2;
    x022_say(4, 0x80);
    x022_wait(5);
    (*(volatile u32 *)0x06023B04) = 0x9b3;
    x022_say(0, 0x80);
    x022_wait(10);
    x022_wait(5);
    (*(volatile u32 *)0x06023B04) = base + 3;
    x022_say(4, 0x80);
    x022_wait(5);
    ((s32 (*)())0x27180e0)(4, 1);
    *(u8 *)(x002_get_unit_record(4) + 0x96) = 0;
    (*(volatile u32 *)0x06023B04) = base + 5;
    x022_say(4, 0x80);
    x002_flag_set(0x415);
  }
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_load_char_sprites((int)((u8 *)pipe_frame + 0x60), 0x2d0000);
  x022_cutscene_start((int)pipe_frame);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  x022_camera_follow(0x3d, 0);
  *(u16 *volatile *)((u8 *)pipe_frame + 0x6C) = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)((u8 *)pipe_frame + 0x6C))[1] = 0x582d;
  (*(u16 *volatile *)0x0603CA20)[0] = (*(u16 *volatile *)((u8 *)pipe_frame + 0x6C))[0];
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_actor_turn_toward(0, 0x3d);
  x022_actor_turn_toward(1, 0x3d);
  x022_wait(10);
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d, 3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  base = 0x9b1;
  (*(volatile u32 *)0x06023B04) = base;
  x022_say(0x3d, 0x80);
  x022_wait(10);
  x022_actor_set_anim(1, 4);
  x022_actor_wait_anim(1);
  x022_wait(5);
  if (x002_flag_test(0x412) == 0) {
    (*(volatile u32 *)0x06023B04) = base + 5;
    x022_say(1, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(0, 1);
    x022_wait(10);
    x022_actor_set_anim(0, 4);
    x022_actor_wait_anim(0);
    (*(volatile u32 *)0x06023B04) = base + 2;
    x022_say(0, 0x80);
    x022_wait(0xf);
    x022_actor_turn_toward(0x3d, 0);
    x022_wait(5);
    x022_actor_turn_toward(0, 0x3d);
    x022_wait(5);
    x022_actor_set_anim(0x3d, 3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = base + 6;
    x022_say(0x3d, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(0, 1);
    x022_actor_turn_toward(0x3d, 0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = base + 7;
  }
  else {
    (*(volatile u32 *)0x06023B04) = base + 1;
    x022_say(1, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(0, 1);
    x022_wait(10);
    x022_actor_set_anim(0, 4);
    x022_actor_wait_anim(0);
    (*(volatile u32 *)0x06023B04) = base + 2;
    x022_say(0, 0x80);
    x022_wait(0xf);
    x022_actor_turn_toward(0x3d, 0);
    x022_wait(5);
    x022_actor_turn_toward(0, 0x3d);
    x022_wait(5);
    x022_actor_set_anim(0x3d, 3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = base + 3;
    x022_say(0x3d, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(0, 1);
    x022_actor_turn_toward(0x3d, 0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = base + 4;
  }
  x022_say(1, 0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d, 0);
  x022_actor_turn_toward(0, 0x3d);
  x022_actor_turn_toward(1, 0x3d);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d, 3);
  x022_actor_set_anim(0, 3);
  x022_actor_wait_anim(0);
  x022_wait(5);
  x022_actor_turn_toward(0x3d, 1);
  x022_actor_turn_toward(0, 1);
  x022_wait(5);
  x022_actor_set_anim(0x3d, 3);
  x022_actor_set_anim(1, 3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d, 2);
  x022_actor_walk_to(0x3d, 0x3e00000, 0x2300000);
  x022_actor_set_anim(1, 2);
  x022_actor_walk_to(1, 0x3e00000, 0x2300000);
  x022_actor_wait_move(1);
  x022_actor_set_pos(0x3d, 0x10000000, 0x10000000);
  x022_actor_set_pos(1, 0x10000000, 0x10000000);
  x002_flag_set(0x417);
  x002_cutscene_end();
  return 0;
}

