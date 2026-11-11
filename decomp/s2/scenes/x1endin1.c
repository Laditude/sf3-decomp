/* X1ENDIN1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_debug_mark ((s32 (*)())FN1ST(0x060146C4))
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x008_unit_obj_slot ((s32 (*)())0x0605453C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E06C(int param_1);
void f_0605E0B4(void);
undefined4 f_0605F4C8(void);

ORIG(0x0605E06C) void f_0605E06C(int param_1)
{
  short *psVar1;
  uint uVar2;
  
  uVar2 = 0;
  psVar1 = (short *)0x6060900;
  do {
    if (*psVar1 != param_1) {
      x022_actor_turn_toward((int)*psVar1,param_1);
    }
    uVar2 = uVar2 + 1;
    psVar1 = psVar1 + 1;
  } while (uVar2 < 0x13);
  return;
}

ORIG(0x0605E0B4) void f_0605E0B4(void)
{
  short sVar1;
  dword dVar2;
  word *pwVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  short *psVar8;
  uint uVar9;
  short *psVar10;
  
  s1st_debug_print(0x605e0a8,10,5);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_set_pos(0x14,0x4c00000,0x5200000);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_set_anim(0x14,1);
  x022_camera_move(0x4b00000,-1,0x4e00000,0);
  pwVar3 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x4800;
  *pwVar3 = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = 0xf000;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  iVar4 = x022_actor_get(0x1b);
  *(undefined1 *)(iVar4 + 0x5d) = 0x15;
  iVar4 = x022_actor_get(0x1b);
  *(dword *)(iVar4 + 0x50) = 0x80000;
  iVar5 = x022_actor_get(0x1b);
  iVar6 = s1st_rand16();
  iVar4 = iVar6;
  if (iVar6 < 0) {
    iVar4 = iVar6 + 0x1f;
  }
  *(int *)(iVar5 + 0x48) = iVar6 + (iVar4 >> 5) * -0x20;
  f_0605E06C(0x14);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x3c);
  x022_wait(0xf);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  x022_wait(0x2d);
  x022_wait(0x14);
  x022_say(0x1d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_wait(0x14);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x44);
  x022_wait(0x14);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x44,-0x8000);
  x022_wait(0x14);
  x022_actor_set_anim(0x44,4);
  x022_actor_wait_anim(0x44);
  x022_wait(0x19);
  x022_say_keep(0x44,0x80);
  f_0605E06C(0x14);
  dVar2 = (*(volatile u32 *)0x06023B04);
  iVar4 = x022_ask_yes_no(0x14,0);
  if (iVar4 == 0) {
    (*(volatile u32 *)0x06023B04) = dVar2;
    x022_wait(0x19);
    iVar4 = 3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = dVar2 + 1;
    x022_wait(0x19);
    iVar4 = 4;
  }
  x022_actor_set_anim(0x16,iVar4);
  x022_actor_wait_anim(0x16);
  x022_wait(0x14);
  x022_say(0x16,0x80);
  (*(volatile u32 *)0x06023B04) = dVar2 + 2;
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x16);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x19);
  x022_actor_turn_toward(0x14,0x1d);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_wait(0x19);
  x022_say(0x1d,0x80);
  x022_wait(10);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    if (*psVar10 != 0x1d) {
      x022_actor_balloon((int)*psVar10,0);
    }
    uVar9 = uVar9 + 1;
    psVar10 = psVar10 + 1;
  } while (uVar9 < 0x13);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x14,0x44);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x44,0x1d);
  x022_say(0x44,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0xf);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_wait(0x19);
  x022_actors_face_each_other(0x14,0x44);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x44,0x1d);
  x022_wait(0x14);
  x022_actor_boing(0x17,2);
  x022_actor_wait_script(0x17);
  x022_wait(0x14);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1d,0x17);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_wait(1);
  f_0605E06C(0x1d);
  x022_say(0x1d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x44,4);
  x022_actor_wait_anim(0x44);
  f_0605E06C(0x44);
  x022_say(0x44,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(0x19);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(1);
  f_0605E06C(0x1d);
  x022_say(0x1d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x44,4);
  x022_actor_wait_anim(0x44);
  x022_wait(0x19);
  x022_actor_boing(0x16,2);
  x022_actor_wait_script(0x16);
  x022_wait(1);
  f_0605E06C(0x16);
  x022_say(0x16,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_wait(1);
  f_0605E06C(0x17);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x44,2);
  x022_actor_wait_script(0x44);
  x022_wait(1);
  f_0605E06C(0x44);
  x022_say(0x44,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x16,0x17);
  x022_actors_face_each_other(0x15,0x44);
  x022_actors_face_each_other(0x14,0x1d);
  x022_wait(0x19);
  x022_actor_set_anim(0x44,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_wait(0x19);
  x022_actor_set_pos(0x3d,0x4c00000,0x6300000);
  x022_actor_set_pos(0x3e,0x4e00000,0x6400000);
  x022_actor_set_pos(0x3f,0x4c00000,0x6700000);
  x022_actor_set_pos(0x40,0x4900000,0x6900000);
  x022_actor_set_pos(0x41,0x4b00000,0x6900000);
  x022_actor_set_pos(0x42,0x4d00000,0x6900000);
  x022_actor_set_pos(0x43,0x4f00000,0x6900000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_turn_to(0x40,-0x8000);
  x022_actor_turn_to(0x41,-0x8000);
  x022_actor_turn_to(0x42,-0x8000);
  x022_actor_turn_to(0x43,-0x8000);
  x022_say(0x3d,0x80);
  x022_wait(10);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    sVar1 = *psVar10;
    psVar10 = psVar10 + 1;
    x022_actor_boing((int)sVar1,2);
    uVar9 = uVar9 + 1;
  } while (uVar9 < 0x13);
  x022_actor_wait_script(0x14);
  x022_wait(0xf);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    sVar1 = *psVar10;
    psVar10 = psVar10 + 1;
    x022_actor_balloon((int)sVar1,8);
    uVar9 = uVar9 + 1;
  } while (uVar9 < 0x13);
  x022_wait(10);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    sVar1 = *psVar10;
    psVar10 = psVar10 + 1;
    x022_actor_turn_to((int)sVar1,0);
    uVar9 = uVar9 + 1;
  } while (0x12 >= uVar9);
  x022_camera_move(0x4d00000,-1,0x5400000,((s32)(0x12 < uVar9)));
  pwVar3 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 64000;
  *pwVar3 = 0xee00;
  *(dword *)(pwVar3 + 2) = 0xfdc00000;
  x022_wait(0x28);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4c00000,0x5900000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4e00000,0x5a00000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4c00000,0x5d00000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4900000,0x5f00000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x4b00000,0x5f00000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x4d00000,0x5f00000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x4f00000,0x5f00000);
  x022_actor_wait_move(0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4c00000,0x5500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x19);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0x14);
  x022_actor_balloon(0x1d,9);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x1d);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0xf);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_turn_toward(0x44,0x1d);
  x022_wait(0xf);
  x022_actor_set_anim(0x44,4);
  x022_actor_wait_anim(0x44);
  x022_wait(0x19);
  x022_actor_balloon(0x1d,5);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x44,0x3d);
  x022_wait(0xf);
  x022_say(0x44,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x1d);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x19);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(1);
  f_0605E06C(0x3d);
  x022_say(0x3d,0x80);
  s1st_sound_cmd(0xf0);
  x022_wait(0xf);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    sVar1 = *psVar10;
    psVar10 = psVar10 + 1;
    x022_actor_boing((int)sVar1,2);
    uVar9 = uVar9 + 1;
  } while (uVar9 < 0x13);
  x022_actor_wait_script(0x14);
  x022_wait(0xf);
  f_0605E06C(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x19);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    sVar1 = *psVar10;
    psVar10 = psVar10 + 1;
    x022_actor_balloon((int)sVar1,0);
    uVar9 = uVar9 + 1;
  } while (uVar9 < 0x13);
  x022_wait(0x28);
  x022_actors_face_each_other(0x17,0x16);
  x022_wait(0x19);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_wait(0x19);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_turn_toward(0x16,0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_wait(0x14);
  x022_say(0x16,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x44,0x15);
  x022_actors_face_each_other(0x14,0x1d);
  x022_wait(0x14);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    if (*psVar10 != 0x16) {
      x022_actor_balloon((int)*psVar10,8);
    }
    uVar9 = uVar9 + 1;
    psVar10 = psVar10 + 1;
  } while (uVar9 < 0x13);
  x022_wait(0x1e);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    sVar1 = *psVar10;
    psVar10 = psVar10 + 1;
    x022_actor_turn_toward((int)sVar1,0x3d);
    uVar9 = uVar9 + 1;
  } while (uVar9 < 0x13);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(1);
  f_0605E06C(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(0x19);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x19);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x44,4);
  x022_actor_wait_anim(0x44);
  x022_wait(0x19);
  x022_say(0x44,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x19);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0xf);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_wait(0xf);
  x022_actor_balloon(0x1d,9);
  x022_say(0x1d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x19);
  s1st_sound_cmd(0x24);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x17,2);
  x022_actor_wait_script(0x17);
  x022_wait(0x14);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x3d,0x3e);
  x022_wait(0x19);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(0xf);
  x022_actor_boing(0x16,2);
  x022_actor_wait_script(0x16);
  x022_wait(0x14);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_wait(0x14);
  x022_say_keep(0x16,0x80);
  x022_wait(10);
  iVar4 = (*(volatile u32 *)0x06023B04);
  iVar5 = x022_ask_yes_no(0x14,0);
  if (iVar5 == 0) {
    (*(volatile u32 *)0x06023B04) = iVar4;
    x022_actor_set_anim(0x1d,3);
    x022_actor_wait_anim(0x1d);
    iVar5 = 0x19;
  }
  else {
    (*(volatile u32 *)0x06023B04) = iVar4 + 1;
    x022_actor_boing(0x1d,2);
    x022_actor_wait_script(0x1d);
    iVar5 = 0x14;
  }
  x022_wait(iVar5);
  x022_say(0x1d,0x80);
  (*(volatile u32 *)0x06023B04) = iVar4 + 2;
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x19);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x19);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,3);
  x022_wait(0x19);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x15,2);
  x022_actor_wait_script(0x15);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x19);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x14,2);
  x022_actor_wait_script(0x14);
  x022_wait(0x14);
  x022_actor_boing(0x44,2);
  x022_actor_wait_script(0x44);
  x022_wait(0x14);
  x022_actor_balloon(0x44,8);
  x022_wait(0x1e);
  x022_actor_set_anim(0x44,4);
  x022_actor_wait_anim(0x44);
  x022_wait(0x19);
  x022_say(0x44,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x19);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(0x19);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    if (*psVar10 != 0x15) {
      x022_actor_boing((int)*psVar10,2);
    }
    uVar9 = uVar9 + 1;
    psVar10 = psVar10 + 1;
  } while (uVar9 < 0x13);
  x022_actor_wait_script(0x14);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x19);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x19);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x1d,0x14);
  x022_actors_face_each_other(0x15,0x44);
  x022_actors_face_each_other(0x17,0x16);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(1);
  f_0605E06C(0x3d);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x44,0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    sVar1 = *psVar10;
    psVar10 = psVar10 + 1;
    x022_actor_balloon((int)sVar1,8);
    uVar9 = uVar9 + 1;
  } while (uVar9 < 0x13);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x19);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_wait(0x19);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x16,2);
  x022_actor_wait_script(0x16);
  x022_wait(0x14);
  x022_actor_balloon(0x16,8);
  x022_wait(0x1e);
  x022_say(0x16,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x17,2);
  x022_actor_boing(0x16,2);
  x022_actor_wait_script(0x16);
  x022_wait(0x14);
  x022_actor_turn_toward(0x17,0x3d);
  x022_actor_turn_toward(0x16,0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x19);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_wait(0x19);
  x022_say_keep(0x1d,0x80);
  x022_wait(5);
  x022_actor_turn_toward(0x14,0x1d);
  iVar4 = (*(volatile u32 *)0x06023B04);
  iVar5 = x022_ask_yes_no(0x14,0);
  (*(volatile u32 *)0x06023B04) = iVar4;
  if (iVar5 != 0) {
    (*(volatile u32 *)0x06023B04) = iVar4 + 1;
  }
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_wait(0x19);
  x022_say(0x1d,0x80);
  (*(volatile u32 *)0x06023B04) = iVar4 + 2;
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_wait(5);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(0xf);
  x022_actor_turn_to(0x3d,0);
  x022_wait(5);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4f00000,0x5d00000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4900000,0x6100000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x4900000,0x5f00000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x4f00000,0x5f00000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x4f00000,0x6100000);
  x022_actor_wait_move(0x3f);
  x022_actor_turn_to(0x3f,-0x4000);
  x022_actor_turn_to(0x40,0x4000);
  x022_actor_turn_to(0x41,0x4000);
  x022_actor_turn_to(0x42,-0x4000);
  x022_actor_turn_to(0x43,-0x4000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4c00000,0x6b00000);
  x022_wait(10);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4c00000,0x5a00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4c00000,0x6700000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_turn_to(0x3e,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4c00000,0x6b00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4d00000,0x5d00000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4b00000,0x6100000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x4b00000,0x5f00000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x4d00000,0x5f00000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x4d00000,0x6100000);
  x022_actor_wait_move(0x3f);
  x022_wait(5);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4d00000,0x7300000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4b00000,0x7700000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x4b00000,0x7500000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x4d00000,0x7500000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x4d00000,0x7700000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_wait(0x14);
  x022_actors_face_each_other(0x15,0x44);
  x022_wait(0x28);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x44,0x14);
  x022_wait(0x14);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0x14);
  x022_actor_balloon(0x1d,8);
  x022_wait(0x1e);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_wait(0x19);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(0x14);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x16,2);
  x022_actor_wait_script(0x16);
  x022_wait(0x14);
  x022_actor_turn_toward(0x16,0x17);
  x022_wait(0x14);
  x022_say(0x16,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x44,3);
  x022_actor_wait_anim(0x44);
  x022_wait(1);
  f_0605E06C(0x44);
  x022_say(0x44,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x19);
  x022_actor_turn_toward(0x15,0x1d);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_balloon(0x1d,0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x4c00000,0x5100000);
  x022_actor_turn_toward(0x1d,0x15);
  x022_wait(1);
  f_0605E06C(0x1d);
  x022_say(0x1d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x19);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_wait(0xf);
  x022_say(0x1d,0x80);
  x022_wait(0xf);
  uVar9 = 0;
  psVar10 = (short *)0x6060926;
  do {
    if (*psVar10 != 0x1d) {
      x022_actor_set_anim((int)*psVar10,3);
    }
    uVar9 = uVar9 + 1;
    psVar10 = psVar10 + 1;
  } while (uVar9 < 6);
  x022_actor_wait_anim(0x14);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x44,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x44,3);
  x022_actor_wait_anim(0x44);
  x022_wait(0x19);
  x022_say_keep(0x44,0x80);
  f_0605E06C(0x14);
  iVar4 = (*(volatile u32 *)0x06023B04);
  while (iVar5 = x022_ask_yes_no(0x14,0), iVar5 == 1) {
    (*(volatile u32 *)0x06023B04) = iVar4;
    x022_wait(5);
    uVar9 = 0;
    psVar10 = (short *)0x6060900;
    do {
      if (*psVar10 != 0x14) {
        x022_actor_boing((int)*psVar10,2);
      }
      uVar9 = uVar9 + 1;
      psVar10 = psVar10 + 1;
    } while (uVar9 < 0x13);
    x022_actor_wait_script(0x14);
    x022_wait(0x1e);
    x022_say(0x17,0x80);
    x022_wait(0xf);
    x022_say(0x16,0x80);
    x022_wait(0xf);
    x022_say(0x1d,0x80);
    x022_wait(0xf);
    x022_say(0x15,0x80);
    x022_wait(0xf);
    x022_say_keep(0x44,0x80);
    x022_wait(0xf);
  }
  x022_wait(0x1e);
  uVar9 = 0;
  psVar10 = (short *)0x6060926;
  do {
    if (*psVar10 != 0x14) {
      x022_actor_set_anim((int)*psVar10,3);
    }
    uVar9 = uVar9 + 1;
    psVar10 = psVar10 + 1;
  } while (uVar9 < 6);
  x022_actor_wait_anim(0x15);
  x022_wait(0x1e);
  x022_actor_run_script(0x1d,0x6060934);
  x022_wait(10);
  x022_actor_run_script(0x16,0x6060934);
  x022_wait(10);
  x022_actor_run_script(0x17,0x6060934);
  x022_wait(10);
  uVar9 = 0;
  psVar10 = (short *)0x6060900;
  do {
    uVar7 = 0;
    psVar8 = (short *)0x6060926;
    do {
      if ((int)*psVar10 == (int)*psVar8) break;
      uVar7 = uVar7 + 1;
      psVar8 = psVar8 + 1;
    } while (uVar7 < 6);
    if (uVar7 == 6) {
      x022_actor_run_script((int)*psVar10,0x6060934);
      iVar4 = x002_force_nibble_get((int)*psVar10 << 2);
      if (iVar4 != 0) {
        x022_wait(5);
      }
    }
    uVar9 = uVar9 + 1;
    psVar10 = psVar10 + 1;
    if (0x12 < uVar9) {
      x022_actor_wait_move(0x1b);
      x022_wait(0x14);
      x022_actor_turn_to(0x14,0);
      x022_wait(10);
      x022_actor_set_anim(0x14,2);
      x022_actor_walk_to(0x14,0x4c00000,0x6b00000);
      x022_wait(5);
      x022_actor_set_anim(0x44,2);
      x022_actor_walk_to(0x44,0x4a00000,0x6b00000);
      x022_actor_set_anim(0x15,2);
      x022_actor_walk_to(0x15,0x4e00000,0x6b00000);
      x022_wait(0x32);
      (*(volatile u32 *)0x06023AF4) = 0x1e;
      s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x1e);
      x022_wait(0x1e);
      if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
      }
      x002_cutscene_end();
      return;
    }
  } while( true );
}

ORIG(0x0605F4C8) undefined4 f_0605F4C8(void)
{
  int iVar1;
  undefined4 *puVar2;
  int a0;
  int iVar3;
  int a0_00;
  
  s1st_debug_mark();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    iVar3 = 0;
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
      a0_00 = 0x50;
      do {
        a0 = iVar3 + 0x14;
        if ((((((a0 != 0x14) && (a0 != 0x15)) && (a0 != 0x16)) && ((a0 != 0x17 && (a0 != 0x1d)))) &&
            ((a0 != 0x1b && ((a0 != 0x20 && (a0 != 0x1f)))))) &&
           (iVar1 = x002_force_nibble_get(a0_00), iVar1 == 0)) {
          iVar1 = x022_actor_get(a0);
          x005_obj_free(iVar1);
          puVar2 = (undefined4 *)x008_unit_obj_slot(a0);
          *puVar2 = 0;
        }
        iVar3 = iVar3 + 1;
        a0_00 = a0_00 + 4;
      } while (iVar3 < 0x14);
    }
    f_0605E0B4();
  }
  return 0;
}

