/* X1TANK00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_memset ((s32 (*)())0x06020EB4)
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x006_4851C ((s32 (*)())0x06043E8C)
#define x006_gouraud_build ((s32 (*)())0x06043D84)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x006_map_get_block ((s32 (*)())0x06043D90)
#define x006_rebuild_attrs ((s32 (*)())0x06043E38)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define x006_stream_busy ((s32 (*)())0x06043DA8)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define FUN_06020dda ((s32 (*)())0x06020DDA)
#define f_0605F280 ((s32 (*)())FN(0x0605F280))
#define f_060601F0 ((s32 (*)())FN(0x060601F0))
#define f_06060270 ((s32 (*)())FN(0x06060270))
undefined4 f_0605E0E4(void);
void f_0605E130(void);
void f_0605EC54(int param_1,ushort param_2,short param_3);
undefined4 f_0605ECA8(void);
undefined4 f_0605ECD0(void);
void f_0605ECF8(void);
void f_0605ED64(ushort *param_1);
void f_0605EE68(void);
void f_0605EF0C(void);
void f_0605F0BC(void);
void f_0605F108(void);
void f_0605F2E8(void);
void f_0605F528(void);
void f_0605F640(void);
void f_0605F7C0(void);

ORIG(0x0605E0E4) undefined4 f_0605E0E4(void)
{
  s1st_DEC0(1);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 9) {
    f_0605E130();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  }
  s1st_task_add(FN(0x0605EE68),0x100);
  return 0;
}

ORIG(0x0605E130) void f_0605E130(void)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  word *pwVar1;
  word *pwVar2;
  int iVar3;
  word *pwVar4;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x1d;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  iVar3 = x002_flag_test(0x960);
  if (iVar3 == 1) {
    iVar3 = 1;
  }
  else {
    x002_flag_set(0x960);
    x002_cutscene_begin();
    x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x278000);
    s1st_load_wait();
    x022_cutscene_start(0x6060e50);
    x022_camera_move(0x1d00000,-1,0x5900000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar4 = 0x8889;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    iVar3 = x022_camera_obj();
    *(undefined1 *)(iVar3 + 0x5d) = 0;
    iVar3 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    x022_actor_set_anim(0x40,2);
    x022_actor_set_anim(0x41,2);
    x022_actor_set_anim(0x42,2);
    x022_actor_set_anim(0x43,2);
    x022_actor_set_anim(0x44,0);
    x022_actor_set_anim(0x45,0);
    iVar3 = x022_actor_get(0x44);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x45);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    x002_flag_set(0x13c);
    iVar3 = x022_actor_get(0x3e);
    *(dword *)(iVar3 + 0x54) = 0x60621b0;
    iVar3 = x022_actor_get(0x3f);
    *(dword *)(iVar3 + 0x54) = 0x60621b0;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x006_invalidate_stream();
    x006_rebuild_blocks();
    x022_wait(0x38);
    (*(volatile u32 *)0x06023B04) = 0x9b8;
    x022_camera_set_speed(0x20000,0x10000);
    x022_camera_move(0x1900000,0xff200000,0x3d00000,1);
    x022_camera_rotate(0,0x13e0000,0x104,0);
    x022_camera_wait();
    x022_camera_wait_rotate();
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x1d00000,0x3d00000);
    x022_actor_wait_move(0x3f);
    x022_actor_set_anim(0x3f,1);
    x022_actor_turn_toward(0x3f,0x3e);
    x022_say(0x3f,0x80);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_camera_rotate(0x180000,0xff760000,0x5a,0);
    x022_wait(0x18);
    x022_actor_turn_to(0x3f,0);
    x022_camera_wait_rotate();
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x3f,1);
    x022_actor_wait_script(0x3f);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_actor_turn_toward(0x3e,0x3f);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_actor_turn_to(0x3e,0);
    x022_say(0x3e,0x80);
    x022_wait(0x20);
    x022_actor_boing(0x3f,1);
    x022_actor_wait_script(0x3f);
    x022_actor_set_anim(0x3f,4);
    x022_actor_wait_anim(0x3f);
    x022_actor_turn_toward(0x3f,0x3e);
    x022_say(0x3f,0x80);
    x022_wait(0x18);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_wait(0x18);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_say(0x3e,0x80);
    x022_wait(0x10);
    x022_say(0x814,0x80);
    x022_actor_run_script(0x3e,0x6060c64);
    x022_actor_run_script(0x3f,0x6060c64);
    x022_wait(0x40);
    x022_actor_run_script(0x3e,0x60611b8);
    x022_actor_run_script(0x3f,0x60611b8);
    x022_actor_turn_to(0x3e,-0x2000);
    x022_actor_turn_to(0x3f,-0x2000);
    x022_actor_balloon(0x3e,0);
    x022_actor_balloon(0x3f,0);
    x022_wait(0x30);
    (*(volatile u32 *)0x06061E18) = 0;
    x022_camera_move(0x4900000,0,0x5b00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0xf778;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4900000,0x5b00000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_turn_to(0x14,-0x8000);
    iVar3 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x4700000,0x5b00000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_wait(0x20);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_wait(0x10);
    (*(volatile u32 *)0x06061E18) = 0xfffe0000;
    x022_camera_move(0x1900000,0xff200000,0x3d00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0x6aaa;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_say(0x3e,0x80);
    x022_camera_set_speed(0x40000,0x20000);
    x022_camera_move(0x1100000,0,0x2300000,1);
    x022_camera_yaw_to(0xc0000,100);
    x022_wait(0x50);
    x022_actor_set_speed(0x1d,0x80000,0x40000);
    x022_actor_set_anim(0x1d,2);
    x022_actor_walk_to(0x1d,0xf00000,0x2100000);
    x022_actor_wait_move(0x1d);
    x022_actor_turn_to(0x1d,0);
    x022_camera_wait();
    x022_camera_wait_rotate();
    x022_say(0x14,0x80);
    x022_actor_turn_to(0x1d,0);
    x022_wait(0x10);
    x022_actor_walk_to(0x1d,0x1100000,0x2300000);
    x022_actor_wait_move(0x1d);
    x022_actor_turn_to(0x1d,0);
    x022_say(0x3e,0x80);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x1d,3);
    x022_actor_wait_anim(0x1d);
    x022_actor_set_speed(0x1d,0x40000,0x20000);
    x022_actor_set_anim(0x1d,2);
    x022_actor_walk_to(0x1d,0x1100000,0x2700000);
    x022_actor_wait_move(0x1d);
    x022_actor_set_anim(0x1d,1);
    x022_actor_turn_to(0x1d,0x4000);
    x022_actor_set_speed(0x1d,0x20000,0x10000);
    s1st_sound_cmd(0x22e);
    x022_actor_hop(0x1d,2);
    x022_camera_follow(0x1d,1);
    x022_actor_walk_to(0x1d,0x1300000,0x2700000);
    x022_actor_wait_move(0x1d);
    x022_wait(0x10);
    s1st_sound_cmd(0x22e);
    x022_actor_hop(0x1d,2);
    iVar3 = x022_actor_get(0x1d);
    *(dword *)(iVar3 + 0x54) = 0x60621b0;
    x022_actor_walk_to(0x1d,0x1500000,0x2700000);
    x022_actor_wait_move(0x1d);
    x022_wait(0x10);
    x022_actor_turn_to(0x1d,0);
    iVar3 = x022_actor_get(0x1d);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x002_promotion_tier(0x1d);
    if (iVar3 == 0) {
      iVar3 = x022_actor_get(0x44);
      *(undefined1 *)(iVar3 + 0x5c) = 1;
      x022_actor_set_anim(0x44,2);
      x022_wait(0x48);
      iVar3 = x022_actor_get(0x44);
      *(undefined1 *)(iVar3 + 0x5c) = 0;
    }
    else {
      iVar3 = x022_actor_get(0x45);
      *(undefined1 *)(iVar3 + 0x5c) = 1;
      x022_actor_set_anim(0x45,2);
      x022_wait(0x48);
      iVar3 = x022_actor_get(0x45);
      *(undefined1 *)(iVar3 + 0x5c) = 0;
    }
    iVar3 = x022_actor_get(0x1d);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    x022_actor_boing(0x1d,1);
    x022_actor_wait_script(0x1d);
    x022_wait(0x1e);
    x022_actor_set_speed(0x1d,0x80000,0x40000);
    x022_actor_set_anim(0x1d,2);
    x022_actor_walk_to(0x1d,0x1d00000,0x2700000);
    x022_actor_wait_move(0x1d);
    x022_actor_set_anim(0x1d,1);
    x022_actor_turn_to(0x1d,0);
    x022_wait(0x30);
    (*(volatile u32 *)0x06061E18) = 0;
    x022_camera_move(0x4900000,0,0x5b00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0xf778;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_wait(0x10);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x3d,1);
    x022_actor_wait_script(0x3d);
    x022_actors_face_each_other(0x14,0x3d);
    x022_wait(0x10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x14,-0x8000);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_say(0x3d,0x80);
    x022_say(0x3e,0x80);
    x022_actors_face_each_other(0x14,0x3d);
    x022_wait(0x10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x14,-0x8000);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_wait(0x18);
    (*(volatile u32 *)0x06061E18) = 0xfffe0000;
    x022_camera_move(0x1900000,0xff200000,0x3d00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0x6aaa;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3f,3);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_actor_set_anim(0x3f,1);
    x022_actor_run_script(0x3e,0x6060c7c);
    x022_wait(0x1e);
    x022_actor_run_script(0x3f,0x6060d20);
    x022_actor_wait_script(0x3f);
    x022_camera_set_speed(0x40000,0x20000);
    x022_camera_move(0x1d00000,0xff800000,0x2700000,1);
    x022_camera_yaw_to(0x120000,0x48);
    x022_camera_wait();
    x022_camera_wait_rotate();
    x022_actor_set_anim(0x1d,3);
    x022_actor_wait_anim(0x1d);
    x022_say(0x1d,0x80);
    f_0605ECF8();
    x022_wait(0x10);
    x022_actor_boing(0x1d,1);
    x022_actor_wait_script(0x1d);
    iVar3 = x022_actor_get(0x1d);
    *(undefined1 *)(iVar3 + 0x5d) = 0;
    x022_actor_set_anim(0x1d,2);
    x022_actor_walk_to(0x1d,0x1d00000,0x2900000);
    x022_actor_wait_move(0x1d);
    x022_actor_set_anim(0x1d,1);
    x022_actor_set_pos(0x1d,0x10000000,0x10000000);
    x022_wait(0x18);
    (*(volatile u32 *)0x06061E18) = 0;
    x022_camera_move(0x4900000,0,0x5b00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0xf778;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_turn_toward(0x3d,0x14);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    iVar3 = x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EC54) void f_0605EC54(int param_1,ushort param_2,short param_3)
{
  int iVar1;
  uint *puVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  puVar2 = (uint *)((*(volatile u32 *)0x06061E14) + param_1 * 0x3c);
  do {
    iVar4 = *(int *)((*puVar2 & 0x7fffffff) + 0xc);
    iVar5 = 0;
    if (0 < iVar4) {
      puVar3 = (ushort *)(*(int *)((*puVar2 & 0x7fffffff) + 0x10) + 2);
      do {
        if ((uint)*puVar3 == (int)param_3) {
          *puVar3 = param_2;
        }
        iVar5 = iVar5 + 1;
        puVar3 = puVar3 + 6;
      } while (iVar5 < iVar4);
    }
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar1 < 8);
  return;
}

ORIG(0x0605ECA8) undefined4 f_0605ECA8(void)
{
  s1st_sound_cmd(0x237);
  f_0605EC54(0x21,0xa0,0xe);
  return 0;
}

ORIG(0x0605ECD0) undefined4 f_0605ECD0(void)
{
  s1st_sound_cmd(0x235);
  f_0605EC54(0x21,0xe,0xa0);
  return 0;
}

ORIG(0x0605ECF8) void f_0605ECF8(void)
{
  u32 pipe_frame[9];   /* the stack locals at Ghidra's offsets */
  
  ((word *)((u8 *)pipe_frame + 0x0))[0] = 0x9e;
  ((word *)((u8 *)pipe_frame + 0x0))[1] = 0xe;
  ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x2a;
  ((word *)((u8 *)pipe_frame + 0x0))[3] = 0x9f;
  ((word *)((u8 *)pipe_frame + 0x0))[4] = 0xe;
  ((word *)((u8 *)pipe_frame + 0x0))[5] = 0x2b;
  s1st_memset((int)(((word *)((u8 *)pipe_frame + 0x0)) + 6),0,6);
  ((word *)((u8 *)pipe_frame + 0x0))[6] = 0xffff;
  s1st_sound_cmd(0x24c);
  f_0605ED64(((word *)((u8 *)pipe_frame + 0x0)));
  return;
}

ORIG(0x0605ED64) void f_0605ED64(ushort *param_1)
{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  ushort *puVar6;
  int iVar7;
  int iVar8;
  ushort *puVar9;
  ushort *puVar10;
  dword dVar11;
  
  if ((*(*(u8 *volatile *)0x06061E1C) & 2) != 0) {
    dVar11 = (*(volatile u32 *)0x00292010);
    if ((*(*(u8 *volatile *)0x06061E1C) & 0xc0) == 0x80) {
      dVar11 = 0x60a0000;
    }
    iVar7 = 0;
    puVar10 = param_1 + 1;
    puVar9 = param_1 + 2;
    do {
      if (*param_1 == 0xffff) break;
      iVar2 = -(int)(short)*puVar9;
      uVar5 = iVar2 + 0x3f;
      uVar3 = uVar5;
      if ((int)uVar5 < 0) {
        uVar3 = iVar2 + 0x42;
      }
      iVar8 = (int)(short)*puVar10;
      if (iVar8 < 0) {
        iVar8 = iVar8 + 3;
      }
      uVar4 = uVar5;
      if ((int)uVar5 < 0) {
        uVar4 = iVar2 + 0x42;
      }
      puVar6 = (ushort *)
               (((((int)uVar3 >> 2) * 0x10 + (iVar8 >> 2)) * 0x10 +
                (uVar5 - (uVar4 & 0xfffffffc)) * 4 + (int)((short)*puVar10 % 4)) * 2 + dVar11);
      puVar10 = puVar10 + 3;
      uVar1 = *puVar6;
      puVar9 = puVar9 + 3;
      *puVar6 = uVar1 & 0xff00;
      iVar7 = iVar7 + 1;
      *puVar6 = uVar1 & 0xff00 | *param_1 & 0xff;
      param_1 = param_1 + 3;
    } while (iVar7 < 0x1000);
    iVar7 = 0;
    do {
      *(undefined1 *)(iVar7 + 0x60b9000) = 0xff;
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x1000);
    x006_rebuild_attrs();
    x006_invalidate_stream();
  }
  return;
}

ORIG(0x0605EE68) void f_0605EE68(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x100);
  if (iVar1 == 0) {
    if ((*(volatile s8 *)0x06060F78) == '\x01') {
      x005_debug_camera_end();
      s1st_task_remove(FN(0x0605EF0C));
      (*(volatile s8 *)0x06060F78) = '\0';
    }
  }
  else if ((*(volatile s8 *)0x06060F78) == '\0') {
    x005_debug_camera_begin();
    s1st_task_add(FN(0x0605EF0C),0x100);
    (*(volatile s8 *)0x06060F78) = '\x01';
  }
  return;
}

ORIG(0x0605EF0C) void f_0605EF0C(void)
{
  word *pwVar1;
  int iVar2;
  
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  if (((*(volatile s16 *)0x060214BA) & 0x40) != 0) {
    (*(volatile s16 *)0x06060F70) = (*(volatile s16 *)0x06060F70) + 0xb6;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x20) != 0) {
    (*(volatile s16 *)0x06060F70) = 0xec00;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x10) != 0) {
    (*(volatile s16 *)0x06060F70) = (*(volatile s16 *)0x06060F70) - 0xb6;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x80) != 0) {
    (*(volatile s16 *)0x06060F72) = (*(volatile s16 *)0x06060F72) + 0xb6;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x800) != 0) {
    (*(volatile s16 *)0x06060F72) = 0;
  }
  if (((*(volatile s16 *)0x060214BA) & 8) != 0) {
    (*(volatile s16 *)0x06060F72) = (*(volatile s16 *)0x06060F72) - 0xb6;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x400) != 0) {
    (*(volatile u32 *)0x06060F74) = (*(volatile u32 *)0x06060F74) + -2;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x100) != 0) {
    (*(volatile u32 *)0x06060F74) = 0x200;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x200) != 0) {
    (*(volatile u32 *)0x06060F74) = (*(volatile u32 *)0x06060F74) + 2;
  }
  *(*(s16 *volatile *)0x0603CA80) = (*(volatile s16 *)0x06060F70);
  pwVar1[1] = (*(volatile s16 *)0x06060F72);
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = (*(volatile u32 *)0x06060F74) * -0x10000;
  *(int *)(pwVar1 + 2) = iVar2;
  *(*(u32 *volatile *)0x0603CA2C) = iVar2;
  if ((short)(*(volatile s16 *)0x06060F70) < 0) {
    s1st_debug_print(0x605eed4,0x1d,0x12);
    iVar2 = -(int)(short)(*(volatile s16 *)0x06060F70);
  }
  else {
    s1st_debug_print(0x605eee0,0x1d,0x12);
    iVar2 = (int)(short)(*(volatile s16 *)0x06060F70);
  }
  s1st_debug_print_hex(iVar2,0x1d,0x13);
  if ((short)(*(volatile s16 *)0x06060F72) < 0) {
    s1st_debug_print(0x605eeec,0x1d,0x15);
    iVar2 = -(int)(short)(*(volatile s16 *)0x06060F72);
  }
  else {
    s1st_debug_print(0x605eef8,0x1d,0x15);
    iVar2 = (int)(short)(*(volatile s16 *)0x06060F72);
  }
  s1st_debug_print_hex(iVar2,0x1d,0x16);
  s1st_debug_print(0x605ef04,0x1d,0x18);
  s1st_debug_print_dec((*(volatile u32 *)0x06060F74),0x1d,0x19);
  return;
}

ORIG(0x0605F0BC) void f_0605F0BC(void)
{
  x006_light_set_vector
            ((int)*(short *)((*(volatile u32 *)0x06061E1C) + MAPHDR_S12(0x44)) << 0x10,
             (int)*(short *)((*(volatile u32 *)0x06061E1C) + MAPHDR_S12(0x46)) << 0x10,(*(volatile u32 *)0x0606117C));
  (*(volatile u32 *)0x0606117C) = (*(volatile u32 *)0x0606117C) + (*(volatile u32 *)0x06061E18);
  if ((*(volatile u32 *)0x0606117C) == 0xfe000000) {
    (*(volatile u32 *)0x0606117C) = 0;
  }
  return;
}

ORIG(0x0605F108) void f_0605F108(void)
{
  undefined4 pipe_r0;
  
  (*(char *volatile *)0x06061E1C) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06061E1C) & 2U) == 0) || (((int)*(*(char *volatile *)0x06061E1C) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06061E14) = 0x29210c;
    (*(volatile u16 *)0x06061E10) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06061E14) = 0x60a000c;
    (*(volatile u16 *)0x06061E10) = (*(volatile s16 *)0x060A0008);
  }
  f_060601F0();
  f_06060270(0x60610a0);
  x006_set_hooks(0x6061180);
  (*(volatile u32 *)0x06061E18) = 0xfffe0000;
  (*(volatile u16 *)0x06062210) = 0x122;
  (*(volatile u16 *)0x060621A0) = 0x278;
  pipe_r0 = ((s32 (*)())s1st_sound_cmd)(0x27e);
  return;
}

ORIG(0x0605F2E8) void f_0605F2E8(void)
{
  u32 pipe_frame[23];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  dword a0;
  int *piVar5;
  ushort *puVar6;
  int *piVar7;
  int *piVar8;
  short *psVar9;
  
  if ((*(*(s8 *volatile *)0x06061E1C) & 2) == 0) {
    f_0605F7C0();
  }
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(s8 *volatile *)0x06061E1C) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  s1st_15620();
  s1st_09ADC((int)*(short *)((*(s8 *volatile *)0x06061E1C) + 0x30));
  piVar5 = (*(volatile u32 *)0x06061E14);
  if ((*(volatile u32 *)0x06061E14) < 0x6000000) {
    piVar5 = (int *)((uint)(*(volatile u32 *)0x06061E14) | 0x20000000);
  }
  iVar1 = (int)(*(volatile s16 *)0x06061E10);
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x24)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (ushort *)((int)piVar5 + 0x3a);
    (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) = (undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x2C)) = piVar5 + 10;
    (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) = (undefined2 *)((int)piVar5 + 0x26);
    psVar9 = (short *)((int)piVar5 + 0x22);
    piVar8 = piVar5 + 9;
    piVar7 = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar7 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar9 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar8 << 0x10;
      if (0 < *piVar5) {
        (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x30));
        *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x2C));
        (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x28));
        if (((*(int *)((u8 *)pipe_frame + 0x0)) < (*(volatile s16 *)0x06062210) * -0x10000) && ((*(volatile s16 *)0x060621A0) * -0x10000 < (*(int *)((u8 *)pipe_frame + 0x0)))) {
          a0 = 0x60621b0;
        }
        else {
          a0 = 0x60621e0;
        }
        s1st_CC60(a0);
        s1st_09ADC((int)*(short *)((*(s8 *volatile *)0x06061E1C) + 0x30));
        iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(*(short * *)((u8 *)pipe_frame + 0x24)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          f_0605F280(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(undefined2 *)((u8 *)pipe_frame + 0xC)));
          FUN_06020dda();
          if (7 < iVar2) {
            iVar2 = 7;
          }
          if ((((int)(short)*puVar6 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar6 & 7] != '\0')) {
            s1st_slPutPolygon(piVar5[iVar2]);
          }
        }
      }
      iVar1 = iVar1 + -1;
      puVar6 = puVar6 + 0x1e;
      psVar9 = psVar9 + 0x1e;
      piVar8 = piVar8 + 0xf;
      piVar7 = piVar7 + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) + 0x1e;
      piVar5 = piVar5 + 0xf;
      (*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) + 0x1e;
    } while (iVar1 != 0);
  }
  s1st_15650();
  return;
}

ORIG(0x0605F528) void f_0605F528(void)
{
  u32 pipe_frame[19];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  dword a0;
  short *psVar3;
  dword a0_00;
  
  f_0605F7C0();
  iVar1 = x002_flag_test(0x111);
  if (iVar1 == 1) {
    x006_gouraud_build();
  }
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar1 = 0;
  a0_00 = X006_WIN_MODELS;
  psVar3 = (short *)X006_WIN_PLACES;
  do {
    if (-1 < *psVar3) {
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)psVar3[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      if (((int)(*(volatile s16 *)0x06062210) << 0x10 < ((int *)((u8 *)pipe_frame + 0x0))[0]) && (((int *)((u8 *)pipe_frame + 0x0))[0] < (int)(*(volatile s16 *)0x060621A0) << 0x10))
      {
        a0 = 0x60621b0;
      }
      else {
        a0 = 0x60621e0;
      }
      (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      s1st_CC60(a0);
      iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000);
      if (-1 < iVar2) {
        f_0605F280(((int *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
    a0_00 = a0_00 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
  } while (iVar1 < X006_N);
  return;
}

ORIG(0x0605F640) void f_0605F640(void)
{
  u32 pipe_frame[17];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  dword a0;
  int iVar3;
  short *psVar4;
  dword dVar5;
  dword a0_00;
  int iVar6;
  
  x006_4851C();
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar6 = 0;
  a0_00 = 0x2beee0;
  dVar5 = 0x2be7d8;
  psVar4 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar4) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar4[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar4[2] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)psVar4[3] << 0x10;
      if (((int)(*(volatile s16 *)0x06062210) << 0x10 < (*(int *)((u8 *)pipe_frame + 0x0))) && ((*(int *)((u8 *)pipe_frame + 0x0)) < (int)(*(volatile s16 *)0x060621A0) << 0x10)) {
        a0 = 0x60621b0;
      }
      else {
        a0 = 0x60621e0;
      }
      s1st_CC60(a0);
      iVar1 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
      iVar2 = x006_stream_busy();
      if (iVar2 != 0) {
        iVar2 = (int)psVar4[3];
        if (iVar2 < 0) {
          iVar2 = iVar2 + 0x1f;
        }
        iVar3 = (int)psVar4[1];
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x1f;
        }
        iVar2 = x006_map_get_block((s16)((int)(short)(iVar3 >> 5)),(int)(short)(iVar2 >> 5));
        if (iVar2 == 0) goto LAB_0605f75a;
        *(undefined2 *)(dVar5 + 8) = *(undefined2 *)(iVar2 + 8);
        *(undefined2 *)(dVar5 + 4) = *(undefined2 *)(iVar2 + 4);
        *(undefined2 *)(dVar5 + 2) = *(undefined2 *)(iVar2 + 2);
      }
      if ((-1 < iVar1) && (*(short *)(dVar5 + 2) != 0xff)) {
        f_0605F280(&(*(int *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
LAB_0605f75a:
    a0_00 = a0_00 + 0x14;
    dVar5 = dVar5 + 0xc;
    iVar6 = iVar6 + 1;
    psVar4 = psVar4 + 4;
    if (0x95 < iVar6) {
      return;
    }
  } while( true );
}

ORIG(0x0605F7C0) void f_0605F7C0(void)
{
  int x;
  dword a1;
  int iVar1;
  
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  x = (int)(*(volatile u32 *)0x060611AC);
  iVar1 = ((s32)((int)(((longlong)x * 0x7e07e07f) >> 0x20)) >> 6);   /* the original calls SHC's shift helper 0x06020E00 (>> 6) */
  a1 = 0x6666;
  if ((uint)(x - (iVar1 + (int)((uint)x >> 31)) * 0x82 - 0x7a) < 7) {
    a1 = 0x19999;
  }
  iVar1 = s1st_sin((int)(*(volatile s16 *)0x060611A8));
  iVar1 = s1st_slMulFX(iVar1,a1);
  s1st_slTranslate(0,iVar1,0);
  s1st_0A274(0x60621b0);
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_0A274(0x60621e0);
  s1st_15650();
  (*(volatile s16 *)0x060611A8) = (*(volatile s16 *)0x060611A8) + 0x2000;
  (*(volatile s16 *)0x060611AA) = (*(volatile s16 *)0x060611AA) + 0x2d8;
  (*(volatile u32 *)0x060611AC) = (*(volatile u32 *)0x060611AC) + 1;
  return;
}

