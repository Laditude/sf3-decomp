/* X1FUTTIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x006_texanim_pause ((s32 (*)())0x06043DE4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605E548 ((s32 (*)())FN(0x0605E548))
#define f_06060FC4 ((s32 (*)())FN(0x06060FC4))
#define f_0606103C ((s32 (*)())FN(0x0606103C))
#define f_06061500 ((s32 (*)())FN(0x06061500))
#define f_06061BA8 ((s32 (*)())FN(0x06061BA8))
#define f_06061BD0 ((s32 (*)())FN(0x06061BD0))
int f_0605E0A8(void);
void f_0605E110(void);
void f_0605E1D4(void);
undefined4 f_0605E5C0(void);
void f_0605E808(void);
undefined4 f_0605E8B4(void);
void f_0605E904(void);
void f_0605E9A8(void);
void f_0605F204(void);
void f_0605FDAC(int param_1);
void f_0605FE74(void);
ushort * f_060600E0(void);
int f_06060240(void);

ORIG(0x0605E0A8) int f_0605E0A8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06061BD0(0xb);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E110) void f_0605E110(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06061BD0(5);
  iVar1 = x022_actor_get(0x44);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x44);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1D4) void f_0605E1D4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_boing(0x44,2);
  x022_actor_wait_script(0x44);
  (*(volatile u32 *)0x06023B04) = 0x9a6;
  x022_say(0x44,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a8;
  }
  x022_actor_boing(0x44,2);
  x022_actor_wait_script(0x44);
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5C0) undefined4 f_0605E5C0(void)
{
  int iVar1;
  uint uVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  f_0605E904();
  iVar1 = x002_flag_test(0xc1a);
  if (iVar1 == 0) {
    f_0605E548(1);
    f_06061BA8((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  else {
    x022_cutscene_start(0x606382c);
    x022_set_talk(0x6063b44);
    f_0605E548(2);
    f_06061BA8((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
    iVar1 = x022_actor_get(0x44);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x44);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    uVar2 = x002_force_nibble_get(0xbc);
    if ((uVar2 & 7) == 0) {
      iVar1 = x022_actor_get(0x2f);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      iVar1 = x022_actor_get(0x2f);
      *(dword *)(iVar1 + 0x10) = 0xffe00000;
    }
    else {
      iVar1 = x022_actor_get(0x2f);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xd) {
    iVar1 = x002_flag_test(0xc1a);
    if (iVar1 == 0) {
      uVar2 = x002_force_nibble_get(0xbc);
      if ((uVar2 & 7) == 3) {
        pcVar3 = (code *)FN(0x0605E9A8);
      }
      else {
        pcVar3 = (code *)FN(0x0605F204);
      }
      (*pcVar3)();
      x002_flag_set(0xc1a);
    }
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E808) void f_0605E808(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load_wait(0x1dc,0x6078000);
  x022_actor_turn_toward(0x46,7);
  x022_face_load(0x118);
  x022_portrait_open_face(0x118,0x2a,0x34,1,0x880);
  s1st_load_wait();
  x027_blacksmith(0xA22);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8B4) undefined4 f_0605E8B4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06061500(*(uint *)((*(volatile u32 *)0x0602A06C) + 0x18) & 0xf,0xffffffff);
  return uVar1;
}

ORIG(0x0605E904) void f_0605E904(void)
{
  (*(volatile u8 *)0x060B8894) = 0x2b;
  (*(volatile u8 *)0x060B8287) = 0x2c;
  (*(volatile u8 *)0x060B8357) = 0x2d;
  (*(volatile u8 *)0x060B8017) = 0x2e;
  (*(volatile u8 *)0x060B8587) = 0x31;
  (*(volatile u8 *)0x060B85D7) = 0x32;
  (*(volatile u8 *)0x060B81C8) = 0x33;
  (*(volatile u8 *)0x060B8D9A) = 0xb1;
  (*(volatile u8 *)0x060B8D5A) = 0xb1;
  (*(volatile u8 *)0x060B8985) = 0xb2;
  (*(volatile u8 *)0x060B89C5) = 0xb2;
  (*(volatile u8 *)0x060B8E5A) = 0xbe;
  (*(volatile u8 *)0x060B8E1A) = 0xbe;
  (*(volatile u8 *)0x060B8917) = 0xbf;
  (*(volatile u8 *)0x060B8918) = 0xbf;
  (*(volatile u8 *)0x060B8D8A) = 0x81;
  (*(volatile u8 *)0x060B8DCA) = 0x81;
  return;
}

ORIG(0x0605E9A8) void f_0605E9A8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_cutscene_start(0x6063df4);
  (*(volatile u32 *)0x06023B04) = 0x976;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(7,0);
  x022_wait(6);
  x022_actor_turn_to(7,-0x4000);
  x022_wait(1);
  x022_actor_turn_to(7,-0x8000);
  x022_wait(6);
  x022_actor_turn_to(7,-0x4000);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_turn_toward(0x41,0x3d);
  x022_actor_turn_toward(0x42,0x3d);
  x022_actor_turn_toward(0x43,0x3d);
  x022_actor_turn_toward(0x44,0x3d);
  x022_actor_turn_toward(0x45,0x3d);
  x022_actor_turn_toward(0x46,0x3d);
  x022_actor_turn_toward(0x47,0x3d);
  x022_actor_turn_toward(0x48,0x3d);
  x022_actor_turn_toward(0x49,0x3d);
  x022_actor_turn_toward(0x4a,0x3d);
  x022_actor_turn_toward(0x4b,0x3d);
  x022_wait(10);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x6500000,0x1100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_say(0x3d,0x80);
  x022_camera_rotate(0x50000,0xff4c0000,0x32,0);
  x022_camera_move(0x4b00000,0x200000,0xf00000,1);
  x022_camera_wait();
  x022_wait(0x28);
  x022_camera_rotate(0xfffb0000,0,0x14,0);
  x022_camera_move(0x5900000,0xffe00000,0x1100000,1);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x49,2);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x49);
  x022_actor_turn_toward(0x49,0x3f);
  x022_actor_turn_toward(0x40,0x3e);
  x022_actor_turn_toward(0x3e,0x40);
  x022_wait(1);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_turn_toward(0x49,0x3d);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_hop(0x40,3);
  x022_wait(0x14);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_hop(0x41,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_balloon(0x3e,8);
  x022_actor_boing(0x3e,3);
  x022_actor_turn_toward(0x44,0x45);
  x022_actor_turn_toward(0x45,0x44);
  x022_actor_boing(0x44,3);
  x022_actor_boing(0x45,3);
  x022_actor_turn_toward(0x4b,0x3e);
  x022_actor_turn_toward(0x3e,0x46);
  x022_actor_boing(0x3e,3);
  x022_actor_boing(0x46,3);
  x022_actor_turn_toward(0x43,0x4a);
  x022_actor_turn_toward(0x4a,0x43);
  x022_actor_boing(0x43,3);
  x022_actor_boing(0x4a,3);
  x022_actor_balloon(0x41,7);
  x022_actor_run_script(0x41,0x60634c0);
  x022_actor_turn_toward(0x40,0x48);
  x022_actor_turn_toward(0x48,0x40);
  x022_actor_boing(0x40,3);
  x022_actor_boing(0x48,3);
  x022_actor_turn_toward(0x3f,0x49);
  x022_actor_turn_toward(0x42,0x49);
  x022_actor_turn_toward(0x46,0x49);
  x022_actor_turn_toward(0x47,0x49);
  x022_actor_balloon(0x3d,9);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x41,2);
  x022_actor_boing(0x42,2);
  x022_actor_boing(0x43,2);
  x022_actor_boing(0x44,2);
  x022_actor_boing(0x45,2);
  x022_actor_boing(0x46,2);
  x022_actor_boing(0x47,2);
  x022_actor_boing(0x48,2);
  x022_actor_boing(0x49,2);
  x022_actor_boing(0x4a,2);
  x022_actor_boing(0x4b,2);
  x022_wait(1);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_turn_toward(0x41,0x3d);
  x022_actor_turn_toward(0x42,0x3d);
  x022_actor_turn_toward(0x43,0x3d);
  x022_actor_turn_toward(0x44,0x3d);
  x022_actor_turn_toward(0x45,0x3d);
  x022_actor_turn_toward(0x46,0x3d);
  x022_actor_turn_toward(0x47,0x3d);
  x022_actor_turn_toward(0x48,0x3d);
  x022_actor_turn_toward(0x49,0x3d);
  x022_actor_turn_toward(0x4a,0x3d);
  x022_actor_turn_toward(0x4b,0x3d);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_actor_boing(0x44,1);
  x022_actor_boing(0x45,1);
  x022_actor_boing(0x46,1);
  x022_actor_boing(0x47,1);
  x022_actor_boing(0x48,1);
  x022_actor_boing(0x49,1);
  x022_actor_boing(0x4a,1);
  x022_actor_boing(0x4b,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x6300000,0x1b00000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x6300000,0x1b00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x6300000,0x1b00000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x6300000,0x1b00000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x6300000,0x1b00000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x6300000,0x1b00000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x6300000,0x1b00000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x6300000,0x700000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x6300000,0x700000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x6300000,0x700000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x6300000,0x700000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x6300000,0x700000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x6300000,0x700000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x6300000,0x700000);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x6b00000,0x700000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x6b00000,0x700000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x6b00000,0x700000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x6b00000,0x700000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x6b00000,0x700000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x6b00000,0x700000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x6b00000,0x700000);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x7500000,0x1100000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x7500000,0x1100000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x7500000,0x1100000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x7500000,0x1100000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x7500000,0x1100000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x7500000,0x1100000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x7500000,0x1100000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x7500000,0x1100000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x7500000,0x1100000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x7500000,0x1100000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x7500000,0x1100000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x7500000,0x1100000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x7500000,0x1100000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x7500000,0x1100000);
  x022_wait(0x14);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_pos(0x46,0x10000000,0x10000000);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F204) void f_0605F204(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_cutscene_start(0x6064494);
  (*(volatile u32 *)0x06023B04) = 0x982;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(7,0);
  x022_wait(6);
  x022_actor_turn_to(7,-0x4000);
  x022_wait(1);
  x022_actor_turn_to(7,-0x8000);
  x022_wait(6);
  x022_actor_turn_to(7,-0x4000);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_turn_toward(0x41,0x3d);
  x022_actor_turn_toward(0x42,0x3d);
  x022_actor_turn_toward(0x43,0x3d);
  x022_actor_turn_toward(0x44,0x3d);
  x022_actor_turn_toward(0x45,0x3d);
  x022_actor_turn_toward(0x46,0x3d);
  x022_actor_turn_toward(0x47,0x3d);
  x022_actor_turn_toward(0x48,0x3d);
  x022_actor_turn_toward(0x49,0x3d);
  x022_actor_turn_toward(0x4a,0x3d);
  x022_actor_turn_toward(0x4b,0x3d);
  x022_wait(10);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x6500000,0x1100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_say(0x3d,0x80);
  x022_camera_rotate(0x50000,0xff4c0000,0x32,0);
  x022_camera_move(0x4b00000,0x200000,0xf00000,1);
  x022_camera_wait();
  x022_wait(0x28);
  x022_camera_rotate(0xfffb0000,0,0x14,0);
  x022_camera_move(0x5900000,0xffe00000,0x1100000,1);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x49,2);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x49);
  x022_actor_turn_toward(0x49,0x3f);
  x022_actor_turn_toward(0x40,0x3e);
  x022_actor_turn_toward(0x3e,0x40);
  x022_wait(1);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_turn_toward(0x49,0x3d);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_hop(0x40,3);
  x022_wait(0x14);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_hop(0x41,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  f_06060FC4(0x10b,0x6063f74);
  f_0606103C(0x10b);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_camera_rotate(0x50000,0,10,0);
  x022_camera_move(0x4b00000,0x200000,0xf00000,1);
  x022_camera_wait();
  x022_wait(0x14);
  f_06060FC4(0x10b,0x6063fa8);
  f_0606103C(0x10b);
  s1st_sound_cmd(0x21a);
  x022_actor_set_pos(0x2f,0x4f00000,0x1100000);
  x022_actor_run_script(0x2f,0x6063ffc);
  x022_wait(0x18);
  s1st_sound_cmd(0xfb);
  x022_wait(0x14);
  x022_camera_rotate(0xfffb0000,0,10,0);
  x022_camera_move(0x5900000,0xffe00000,0x1100000,1);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_balloon(0x3e,8);
  x022_actor_boing(0x3e,3);
  x022_actor_turn_toward(0x44,0x45);
  x022_actor_turn_toward(0x45,0x44);
  x022_actor_boing(0x44,3);
  x022_actor_boing(0x45,3);
  x022_actor_turn_toward(0x4b,0x3e);
  x022_actor_turn_toward(0x3e,0x46);
  x022_actor_boing(0x3e,3);
  x022_actor_boing(0x46,3);
  x022_actor_turn_toward(0x43,0x4a);
  x022_actor_turn_toward(0x4a,0x43);
  x022_actor_boing(0x43,3);
  x022_actor_boing(0x4a,3);
  x022_actor_balloon(0x41,7);
  x022_actor_run_script(0x41,0x60634c0);
  x022_actor_turn_toward(0x40,0x48);
  x022_actor_turn_toward(0x48,0x40);
  x022_actor_boing(0x40,3);
  x022_actor_boing(0x48,3);
  x022_actor_turn_toward(0x3f,0x49);
  x022_actor_turn_toward(0x42,0x49);
  x022_actor_turn_toward(0x46,0x49);
  x022_actor_turn_toward(0x47,0x49);
  x022_wait(1);
  x022_actor_balloon(0x3d,9);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x41,2);
  x022_actor_boing(0x42,2);
  x022_actor_boing(0x43,2);
  x022_actor_boing(0x44,2);
  x022_actor_boing(0x45,2);
  x022_actor_boing(0x46,2);
  x022_actor_boing(0x47,2);
  x022_actor_boing(0x48,2);
  x022_actor_boing(0x49,2);
  x022_actor_boing(0x4a,2);
  x022_actor_boing(0x4b,2);
  x022_wait(1);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_turn_toward(0x41,0x3d);
  x022_actor_turn_toward(0x42,0x3d);
  x022_actor_turn_toward(0x43,0x3d);
  x022_actor_turn_toward(0x44,0x3d);
  x022_actor_turn_toward(0x45,0x3d);
  x022_actor_turn_toward(0x46,0x3d);
  x022_actor_turn_toward(0x47,0x3d);
  x022_actor_turn_toward(0x48,0x3d);
  x022_actor_turn_toward(0x49,0x3d);
  x022_actor_turn_toward(0x4a,0x3d);
  x022_actor_turn_toward(0x4b,0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_actor_boing(0x44,1);
  x022_actor_boing(0x45,1);
  x022_actor_boing(0x46,1);
  x022_actor_boing(0x47,1);
  x022_actor_boing(0x48,1);
  x022_actor_boing(0x49,1);
  x022_actor_boing(0x4a,1);
  x022_actor_boing(0x4b,1);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_run_script_arg(0x3d,-0x4000,0x6063660);
  x022_wait(0xe);
  x022_actor_balloon(0x3d,0);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  s1st_sound_cmd(0x21a);
  x022_actor_run_script(0x2f,0x60641cc);
  x022_wait(0x14);
  s1st_sound_cmd(0xfb);
  x022_actor_run_script(0x2f,0x60634c0);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_walk_to(0x3d,0x5500000,0x1100000);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x41,2);
  x022_actor_boing(0x42,2);
  x022_actor_boing(0x43,2);
  x022_actor_boing(0x44,2);
  x022_actor_boing(0x45,2);
  x022_actor_boing(0x46,2);
  x022_actor_boing(0x47,2);
  x022_actor_boing(0x48,2);
  x022_actor_boing(0x49,2);
  x022_actor_boing(0x4a,2);
  x022_actor_boing(0x4b,2);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_actor_boing(0x44,1);
  x022_actor_boing(0x45,1);
  x022_actor_boing(0x46,1);
  x022_actor_boing(0x47,1);
  x022_actor_boing(0x48,1);
  x022_actor_boing(0x49,1);
  x022_actor_boing(0x4a,1);
  x022_actor_boing(0x4b,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x6300000,0x1b00000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x6300000,0x1b00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x6300000,0x1b00000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x6300000,0x1b00000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x6300000,0x1b00000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x6300000,0x1b00000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x6300000,0x1b00000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x6300000,0x700000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x6300000,0x700000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x6300000,0x700000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x6300000,0x700000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x6300000,0x700000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x6300000,0x700000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x6300000,0x700000);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x6b00000,0x1b00000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x6b00000,0x700000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x6b00000,0x700000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x6b00000,0x700000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x6b00000,0x700000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x6b00000,0x700000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x6b00000,0x700000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x6b00000,0x700000);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x7500000,0x1100000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x7500000,0x1100000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x7500000,0x1100000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x7500000,0x1100000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x7500000,0x1100000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x7500000,0x1100000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x7500000,0x1100000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x7500000,0x1100000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x7500000,0x1100000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x7500000,0x1100000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x7500000,0x1100000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x7500000,0x1100000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x7500000,0x1100000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x7500000,0x1100000);
  x022_wait(0x14);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_pos(0x46,0x10000000,0x10000000);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FDAC) void f_0605FDAC(int param_1)
{
  int iVar1;
  uint uVar2;
  int a1;
  short sVar3;
  
  uVar2 = *(int *)(param_1 + 0x10) + 0x400000;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  sVar3 = (short)*(int *)(param_1 + 0x6c);
  a1 = (int)uVar2 / 0x60 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0);
  iVar1 = s1st_cos((int)sVar3);
  iVar1 = s1st_slMulFX(iVar1 + 0x10000,a1);
  *(dword *)(param_1 + 0xc) = iVar1 * 8 + 0x4f00000;
  iVar1 = s1st_sin((int)sVar3);
  iVar1 = s1st_slMulFX(iVar1 + *(short *)(param_1 + 0x68) * 0x10000,a1);
  *(int *)(param_1 + 0x14) = *(short *)(param_1 + 0x6a) * 0x10000 + iVar1 * 8;
  *(int *)(param_1 + 0x6c) = (int)(short)(sVar3 + 0x2d8);
  iVar1 = s1st_slMulFX(a1,0x8000);
  *(int *)(param_1 + 0x20) = iVar1 + 0x3333;
  *(int *)(param_1 + 0x24) = iVar1 + 0x3333;
  return;
}

ORIG(0x0605FE74) void f_0605FE74(void)
{
  int iVar1;
  
  iVar1 = (int)(short)(*(volatile u16 *)0x06064D42);
  if (((*(volatile u16 *)0x06064D42) & 0xf) == 0) {
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xf;
    }
    x006_texanim_pause((int)*(short *)((short)(iVar1 >> 4) * 2 + 0x606480c),0);
    iVar1 = (int)(short)(*(volatile u16 *)0x06064D42);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xf;
    }
    if ((short)(iVar1 >> 4) == 5) {
      s1st_task_remove(FN(0x0605FE74));
    }
  }
  (*(volatile u16 *)0x06064D42) = (*(volatile u16 *)0x06064D42) + 1;
  return;
}

ORIG(0x060600E0) ushort * f_060600E0(void)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  int a1;
  uint uVar4;
  ushort uVar5;
  int iVar6;
  ushort uVar7;
  ushort *puVar8;
  int iVar9;
  int iVar10;
  ushort *puStack_24;
  
  puStack_24 = (ushort *)x002_flag_test(0x110);
  if (puStack_24 == (ushort *)0x0) {
    uVar1 = s1st_cos((int)(*(volatile u16 *)0x06064A08));
    a1 = ((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1) + 0x18000;
    (*(volatile u16 *)0x06064A08) = (*(volatile u16 *)0x06064A08) + 0x2d8;
    iVar2 = x006_light_get();
    iVar9 = 0;
    puStack_24 = (ushort *)&(*(volatile u8 *)0x06064D56);
    puVar8 = (ushort *)0x6064d50;
    iVar10 = 0;
    do {
      uVar5 = *(ushort *)(iVar9 * 2 + iVar2 + 0x26);
      iVar6 = iVar9 >> 1;
      iVar3 = s1st_slMulFX((((int)(short)uVar5 & 5U) + iVar6) * 0x10000,a1);
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0xffff;
      }
      uVar7 = (ushort)((uint)iVar3 >> 0x10);
      if (0x1f < (short)uVar7) {
        uVar7 = 0x1f;
      }
      iVar3 = s1st_slMulFX(((uVar5 >> 5 & 5) + iVar6) * 0x10000,a1);
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0xffff;
      }
      uVar1 = (uint)(short)((uint)iVar3 >> 0x10);
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      iVar3 = s1st_slMulFX(((uVar5 >> 10 & 5) + iVar6) * 0x10000,a1);
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0xffff;
      }
      uVar4 = (uint)(short)((uint)iVar3 >> 0x10);
      if (0x1f < (int)uVar4) {
        uVar4 = 0x1f;
      }
      uVar5 = (ushort)((uVar4 & 0x1f) << 10) | (ushort)((uVar1 & 0x1f) << 5) | uVar7 & 0x1f;
      *puVar8 = uVar5;
      *(ushort *)(iVar10 + 0x6064d52) = uVar5;
      *(ushort *)(iVar10 + 0x6064d54) = *puVar8;
      iVar9 = iVar9 + 1;
      *puStack_24 = *puVar8;
      puStack_24 = puStack_24 + 4;
      puVar8 = puVar8 + 4;
      iVar10 = iVar10 + 8;
    } while (iVar9 < 0x20);
  }
  return puStack_24;
}

ORIG(0x06060240) int f_06060240(void)
{
  int iVar1;
  int pipe_r0;
  
  iVar1 = x002_flag_test(0x110);
  if ((iVar1 == 0) && (iVar1 = 1, (*(volatile u8 *)0x060FFC13) != '\x01')) {
    pipe_r0 = ((s32 (*)())s1st_dma_copy)(0x25c7ff00,0x6064d50,0x100);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06061680 ((s32 (*)())FN(0x06061680))
#undef f_0605E548
int f_0605E0DC(void);
int f_0605E168(void);
int f_0605E19C(void);
int f_0605E270(void);
int f_0605E2F0(void);
int f_0605E364(void);
int f_0605E3E4(void);
int f_0605E464(void);
int f_0605E4E4(void);
void f_0605E548(int param_1);
undefined4 f_0605E898(void);

ORIG(0x0605E0DC) int f_0605E0DC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06061BD0(0xc);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E168) int f_0605E168(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06061BD0(9);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E19C) int f_0605E19C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(u32 *volatile *)0x0602A06C)[1] = *(*(u32 *volatile *)0x0602A06C) & 0xf;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E270) int f_0605E270(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b7;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a9;
  }
  x022_say(0x47,0x80);
  x022_actor_turn_to(0x47,-0x8000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E2F0) int f_0605E2F0(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b4;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
  }
  x022_say(0x3e,0x80);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E364) int f_0605E364(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b5;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a1;
  }
  x022_say(0x3f,0x80);
  x022_actor_turn_to(0x3f,0x4000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E3E4) int f_0605E3E4(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b6;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a4;
  }
  x022_say(0x42,0x80);
  x022_actor_turn_to(0x42,0x2000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E464) int f_0605E464(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b8;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ad;
  }
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,-0x4000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E4E4) int f_0605E4E4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,7);
  (*(volatile u32 *)0x06023B04) = 0x9ab;
  x022_say_face(0x46,0x80,0x118);
  x022_actor_turn_to(0x46,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E548) void f_0605E548(int param_1)
{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  cVar1 = (*(volatile u8 *)0x06063D94);
  cVar2 = (*(volatile u8 *)0x06063DA0);
  if (param_1 == 1) {
    while (cVar1 != -1) {
      iVar4 = (int)(char)((char)iVar3 + '\x01');
      *(undefined1 *)(iVar3 + 0x6063d78) = *(undefined1 *)(iVar3 + 0x6063d94);
      iVar3 = iVar4;
      cVar1 = *(char *)(iVar4 + 0x6063d94);
    }
  }
  else {
    while (cVar2 != -1) {
      iVar4 = (int)(char)((char)iVar3 + '\x01');
      *(undefined1 *)(iVar3 + 0x6063d78) = *(undefined1 *)(iVar3 + 0x6063da0);
      iVar3 = iVar4;
      cVar2 = *(char *)(iVar4 + 0x6063da0);
    }
  }
  *(undefined1 *)(iVar3 + 0x6063d78) = 0xff;
  return;
}

ORIG(0x0605E898) undefined4 f_0605E898(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06061680(1,500,0xf8e);
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_texanim_set_frame ((s32 (*)())0x06043DF0)
#define f_06060B98 ((s32 (*)())FN(0x06060B98))
#define f_06060C18 ((s32 (*)())FN(0x06060C18))
#define f_06060F2C ((s32 (*)())FN(0x06060F2C))
#define f_0606125C ((s32 (*)())FN(0x0606125C))
#define f_06061F68 ((s32 (*)())FN(0x06061F68))
int f_0605E710(void);
int f_0605E78C(void);
void f_0605FEE4(void);

ORIG(0x0605E710) int f_0605E710(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load(0x1d8,0x6078000);
  x022_actor_turn_toward(0x48,7);
  s1st_load_wait();
  x033_level_to(0x48,0x68,0x9f4,0x9be);
  x022_actor_turn_to(0x48,-0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E78C) int f_0605E78C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load(0x1d8,0x6078000);
  x022_actor_turn_toward(0x47,7);
  s1st_load_wait();
  x033_set_class(0x47,4,0x9c7,0x9be);
  x022_actor_turn_to(0x47,-0x8000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FEE4) void f_0605FEE4(void)
{
  uint uVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  
  (*(u8 *volatile *)0x06065100) = (u8 *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(u8 *volatile *)0x06065100) & 2U) == 0) || (((int)*(*(u8 *volatile *)0x06065100) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06064E50) = 0x29210c;
    (*(volatile u16 *)0x06064D40) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06064E50) = 0x60a000c;
    (*(volatile u16 *)0x06064D40) = (*(volatile u16 *)0x060A0008);
  }
  iVar3 = 0;
  f_06060B98();
  f_06060C18(0x60648f0);
  f_0606125C((int)(char)*(undefined2 *)(*(int *)((*(u8 *volatile *)0x06065100) + 0xc) + 0xc));
  f_06061F68();
  do {
    psVar2 = (short *)(iVar3 * 2 + 0x606480c);
    x006_texanim_set_frame((int)*psVar2,8);
    x006_texanim_pause((int)*psVar2,1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 6);
  iVar3 = f_06060F2C(0x10b);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 3) {
    s1st_task_add(FN(0x060600E0),0x100);
    s1st_task_add(FN(0x06060240),0);
  }
  else {
    iVar3 = f_06060F2C(0x10b);
    *(undefined1 *)(iVar3 + 0x5c) = 3;
    x002_flag_set(0x280);
    iVar3 = x002_flag_test(0xc1a);
    iVar4 = 0;
    if (iVar3 == 0) {
      sVar5 = 0;
      do {
        psVar2 = (short *)(iVar4 * 2 + 0x60647f4);
        iVar3 = f_06060F2C((int)*psVar2);
        *(short *)(iVar3 + 0x66) = sVar5;
        f_06060FC4((int)*psVar2,0x606462c);
        iVar4 = iVar4 + 1;
        sVar5 = sVar5 + 0x10;
      } while (iVar4 < 6);
      iVar3 = 0;
      sVar5 = 0;
      do {
        psVar2 = (short *)(iVar3 * 2 + 0x6064800);
        iVar4 = f_06060F2C((int)*psVar2);
        *(short *)(iVar4 + 0x66) = sVar5;
        f_06060FC4((int)*psVar2,0x60646f0);
        iVar3 = iVar3 + 1;
        sVar5 = sVar5 + 0x10;
      } while (iVar3 < 6);
      (*(volatile u16 *)0x06064D42) = 0;
      s1st_task_add(FN(0x0605FE74),0x100);
    }
  }
  return;
}

