/* X1LEMO_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_142A8 ((s32 (*)())FN1ST(0x060142A8))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define x022_obj_place_xz ((s32 (*)())0x06070450)
#define x022_spotlight ((s32 (*)())0x06070408)
#define f_06060A0C ((s32 (*)())FN(0x06060A0C))
#define f_06060A84 ((s32 (*)())FN(0x06060A84))
#define f_0606283C ((s32 (*)())FN(0x0606283C))
#define f_06062BE8 ((s32 (*)())FN(0x06062BE8))
void f_0605F280(void);
void f_0605F304(void);
undefined4 f_0605F4C0(void);
void f_0605F598(void);
undefined4 f_06062698(int param_1);

ORIG(0x0605F280) void f_0605F280(void)
{
  char cVar1;
  int a1;
  
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
  a1 = 7;
  if (cVar1 == '\x01') {
    a1 = 0;
  }
  if (cVar1 == '\x02') {
    a1 = 0x14;
  }
  if (cVar1 == '\x03') {
    a1 = 7;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,a1);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F304) void f_0605F304(void)
{
  char cVar1;
  int a0;
  
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
  a0 = 7;
  if (cVar1 == '\x01') {
    a0 = 0;
  }
  if (cVar1 == '\x02') {
    a0 = 0x14;
  }
  if (cVar1 == '\x03') {
    a0 = 7;
  }
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_06060A0C(0x2c,0x6062f54);
  f_06060A0C(0x2d,0x6062f30);
  f_06060A84(0x2c);
  x022_actor_set_speed(a0,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x6a00000,0x5200000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F4C0) undefined4 f_0605F4C0(void)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    (*(volatile u32 *)0x06064278) = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    (*(volatile u32 *)0x06064278) = 0x14;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    (*(volatile u32 *)0x06064278) = 7;
  }
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xca7);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xca8);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0xca9);
      if (iVar1 == 0) {
        if ((*(volatile u32 *)0x06064278) == 0) {
          x002_flag_set(0xca7);
        }
        if ((*(volatile u32 *)0x06064278) == 0x14) {
          x002_flag_set(0xca8);
        }
        if ((*(volatile u32 *)0x06064278) == 7) {
          x002_flag_set(0xca9);
        }
        f_0605F598();
      }
    }
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F598) void f_0605F598(void)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  (*(volatile u32 *)0x06023B04) = 0x96f;
  x022_camera_follow((*(volatile u32 *)0x06064278),1);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x3000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x06064278),0x30000,0x10000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xd000;
  x022_actor_set_anim((*(volatile u32 *)0x06064278),2);
  x022_actor_walk_to((*(volatile u32 *)0x06064278),0x5f00000,0x5200000);
  x022_actor_wait_move((*(volatile u32 *)0x06064278));
  x022_actor_set_anim((*(volatile u32 *)0x06064278),1);
  x022_actor_turn_toward(0x3e,(*(volatile u32 *)0x06064278));
  x022_actor_turn_toward(0x3f,(*(volatile u32 *)0x06064278));
  x022_actor_turn_toward(0x40,(*(volatile u32 *)0x06064278));
  x022_actor_turn_toward(0x41,(*(volatile u32 *)0x06064278));
  x022_actor_turn_toward(0x42,(*(volatile u32 *)0x06064278));
  x022_actor_turn_toward(0x43,(*(volatile u32 *)0x06064278));
  x022_actor_turn_toward(0x44,(*(volatile u32 *)0x06064278));
  x022_wait(10);
  x022_actor_boing(0x3d,3);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing((*(volatile u32 *)0x06064278),2);
  x022_wait(10);
  x022_say_keep(0x3d,0x80);
  iVar2 = x022_ask_yes_no((*(volatile u32 *)0x06064278),0);
  if (iVar2 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  x022_say(0x3d,0x80);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x973;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x5f00000,0x5080000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x5f00000,0x5380000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_to(0x3e,0);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_wait(10);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5500000,0x4d00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5900000,0x4b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5b00000,0x4f00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5d00000,0x5200000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x3d,(*(volatile u32 *)0x06064278));
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x006_light_tint(-8,-8,-8);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_sprite_mode(0x3d,1);
  s1st_sound_cmd(0x25a);
  s1st_wait_frames(10);
  s1st_sound_cmd(0x25c);
  iVar2 = x022_spotlight(0x192);
  iVar3 = x022_actor_get(0x3d);
  uVar4 = *(undefined4 *)(iVar3 + 0x14);
  iVar3 = x022_actor_get(0x3d);
  x022_obj_place_xz(iVar2,(int)(short)((uint)*(undefined4 *)(iVar3 + 0xc) >> 0x10) << 0x10,
                    (int)(short)((uint)uVar4 >> 0x10) << 0x10);
  *(undefined1 *)(iVar2 + 0x5c) = 6;
  *(dword *)(iVar2 + 0x1c) = 0x20000;
  iVar3 = x022_actor_get(0x3d);
  f_06062698(iVar3);
  x022_wait(0x78);
  s1st_sound_cmd(0x21d);
  s1st_sound_cmd(0xfb);
  f_0606283C();
  x022_actor_sprite_mode(0x3d,0);
  x022_wait(0x14);
  s1st_sound_cmd(0x24b);
  (*(volatile u32 *)0x06023AF4) = 10;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),10);
  s1st_fade_wait();
  x006_light_tint(8,8,8);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_sprite_mode((*(volatile u32 *)0x06064278),1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5c00000,0x5200000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_sprite_mode((*(volatile u32 *)0x06064278),0);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,3);
  x022_actor_boing(0x3f,3);
  x022_wait(10);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x3e,0x5e00000,0x4e20000);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x5e00000,0x55c0000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  x022_actor_boing(0x3d,3);
  x022_wait(10);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5b00000,0x4f00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5900000,0x4b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5500000,0x4d00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5500000,0x5200000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x3d,(*(volatile u32 *)0x06064278));
  x022_wait(10);
  x022_actor_boing(0x3d,3);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3e,-0x4000);
  x022_actor_turn_to(0x3f,-0x4000);
  x022_actor_turn_to(0x40,-0x4000);
  x022_actor_turn_to(0x41,-0x4000);
  x022_actor_turn_to(0x42,-0x4000);
  x022_actor_turn_to(0x43,-0x4000);
  x022_actor_turn_to(0x44,-0x4000);
  x022_wait(10);
  return;
}

ORIG(0x06062698) undefined4 f_06062698(int param_1)
{
  short sVar1;
  int iVar2;
  
  sVar1 = 0;
  (*(volatile u32 *)0x06064250) = 0;
  (*(volatile u8 *)0x06064254) = 0;
  (*(volatile u16 *)0x0606405C) = 0;
  (*(volatile u8 *)0x0606405E) = 0;
  (*(volatile u16 *)0x060641C8) = 0;
  (*(volatile u32 *)0x060641E0) = *(undefined4 *)(param_1 + 0xc);
  (*(volatile u32 *)0x060641E4) = *(int *)(param_1 + 0x10) - 0x280000;
  (*(volatile u32 *)0x060641E8) = *(undefined4 *)(param_1 + 0x14);
  (*(volatile u32 *)0x06064064) = 0x500000;
  (*(volatile u32 *)0x06064070) = 0x500000;
  (*(volatile u32 *)0x0606407C) = 0;
  (*(volatile u32 *)0x06064088) = 0;
  (*(volatile u32 *)0x060641D0) = 0;
  (*(volatile u32 *)0x060641D4) = 0;
  (*(volatile u32 *)0x060641D8) = 0;
  iVar2 = 0;
  do {
    *(undefined4 *)(iVar2 + 0x60641f0) = 0;
    *(undefined4 *)(iVar2 + 0x60641f4) = 0;
    *(dword *)(iVar2 + 0x60641f8) = 0x10000;
    sVar1 = sVar1 + 1;
    iVar2 = sVar1 * 0xc;
  } while (sVar1 < 10);
  (*(volatile u16 *)0x06064188) = 0;
  (*(volatile u16 *)0x0606418A) = 0;
  (*(volatile u16 *)0x060641B8) = 0x4000;
  (*(volatile u16 *)0x0606418C) = 0x4000;
  (*(volatile u16 *)0x0606418E) = 0;
  (*(volatile u16 *)0x06064190) = 0;
  (*(volatile u16 *)0x060641BA) = 0xc000;
  (*(volatile u16 *)0x06064192) = 0xc000;
  (*(volatile u16 *)0x06064194) = 0;
  (*(volatile u16 *)0x06064196) = 0x2000;
  (*(volatile u16 *)0x060641BC) = 0x31c7;
  (*(volatile u16 *)0x06064198) = 0x31c7;
  (*(volatile u16 *)0x0606419A) = 0;
  (*(volatile u16 *)0x0606419C) = 0x2000;
  (*(volatile u16 *)0x060641BE) = 0xce39;
  (*(volatile u16 *)0x0606419E) = 0xce39;
  (*(volatile u16 *)0x060641A0) = 0;
  (*(volatile u16 *)0x060641A2) = 0xe000;
  (*(volatile u16 *)0x060641C0) = 0x238e;
  (*(volatile u16 *)0x060641A4) = 0x238e;
  (*(volatile u16 *)0x060641A6) = 0;
  (*(volatile u16 *)0x060641A8) = 0xe000;
  (*(volatile u16 *)0x060641C2) = 0xdc72;
  (*(volatile u16 *)0x060641AA) = 0xdc72;
  (*(volatile u16 *)0x060641AC) = 0;
  (*(volatile u16 *)0x060641AE) = 0x4000;
  (*(volatile u16 *)0x060641C4) = 0x1555;
  (*(volatile u16 *)0x060641B0) = 0x1555;
  (*(volatile u16 *)0x060641B2) = 0;
  (*(volatile u16 *)0x060641B4) = 0x4000;
  (*(volatile u16 *)0x060641C6) = 0xeaab;
  (*(volatile u16 *)0x060641B6) = 0xeaab;
  f_06062BE8();
  s1st_task_add(FN(0x060628CC),0x100);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605F3EC(void);

ORIG(0x0605F3EC) int f_0605F3EC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if (((*(volatile u32 *)0x06064278) == 0) && (iVar1 = x002_flag_test(0xca7), iVar1 == 1)) {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  else if (((*(volatile u32 *)0x06064278) == 0x14) && (iVar1 = x002_flag_test(0xca8), iVar1 == 1)) {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  else if (((*(volatile u32 *)0x06064278) == 7) && (iVar1 = x002_flag_test(0xca9), iVar1 == 1)) {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x968;
  }
  x022_actors_face_each_other(0x3e,(*(volatile u32 *)0x06064278));
  x022_wait(5);
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,-0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

